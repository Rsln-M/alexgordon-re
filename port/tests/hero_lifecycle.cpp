#include "alexgordon/level_session.hpp"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
unsigned checks=0;
void check(bool condition,const char* why) {++checks;if(!condition)throw std::runtime_error(why);}
void near(float a,float b,const char* why) {check(std::abs(a-b)<.00001f,why);}
void unit() {
    ag::HeroSimulation hero;ag::HeroVitals vitals;ag::HeroEnvironment env;
    check(hero.damage(vitals,{-10,{2,-3}}),"lethal damage accepted");
    ag::HeroInput input;input.direction=-1;input.jump=true;input.crouch=true;input.vertical=1;
    hero.movement(input,env,vitals);
    near(hero.state().velocity.x,1.8f,"death damps x by double .9");
    near(hero.state().velocity.y,-2.1f,"death stores damped y before adding promoted float .6");
    check(hero.state().animation=="die"&&!hero.state().animation_loop,"grounded death selects nonloop clip");
    check(!hero.state().facing_left&&!hero.state().jumping&&!hero.state().swim_boost,"death ignores input");
    check(!hero.state().death_complete,"newly selected death cannot consume old endpoint");
    for(unsigned n=0;n<4;++n)hero.movement({},env,vitals);
    check(!hero.state().death_complete,"no completion before endpoint");
    env.animation_ended=true;hero.movement({},env,vitals);
    check(hero.state().death_complete,"die endpoint exposes exactly one completion state");
    check(!hero.damage(vitals,{0,{1,1}}),"completed death rejects impulse-only damage");
    const auto ticks=hero.state().tick;hero.respawn({10,300},3);
    check(!hero.state().death_requested&&!hero.state().death_complete&&hero.state().tick==ticks,
        "respawn clears death and retains diagnostic tick");
    check(hero.state().damage_count==1&&hero.state().immunity_ticks==0&&hero.state().velocity.x==0,
        "respawn retains diagnostic damage count and clears velocity/immunity");
    check(hero.state().swimming&&hero.state().animation=="swim_idle","respawn applies stored Y water rule");
    hero.reset({});vitals={};env={};
    for(unsigned n=0;n<8;++n)hero.movement({},env,vitals);
    check(hero.state().airborne,"fixture passes six-tick floor grace");
    check(hero.damage(vitals,{-10,{}}),"airborne lethal damage accepted");
    const auto old_clip=hero.state().animation;env.animation_ended=true;
    hero.movement({},env,vitals);
    check(hero.state().animation==old_clip&&!hero.state().death_complete,"airborne death retains clip despite its endpoint");
    hero.reset({});vitals={};env={};env.animation_ended=true;
    check(hero.damage(vitals,{-10,{}}),"new death accepted after reset");hero.movement({},env,vitals);
    check(!hero.state().death_complete,"endpoint from prior clip does not complete selected die");
    ag::LevelSessionState state;
    check(state.lives==3&&state.phase==ag::SessionPhase::Playing,"fresh normal session defaults to three lives");
}
ag::ObjectScene fixture(const ag::ObjectScene& source,std::size_t checkpoint) {
    auto out=source;
    const auto cp=out.scene.instances.at(checkpoint);
    for(auto& i:out.scene.instances) {
        if(i.type==1001){i.geometry[0]=cp.geometry[0];i.geometry[1]=cp.geometry[1];}
        else if(i.type==1103){i.geometry[0]=cp.geometry[0];i.geometry[1]=cp.geometry[1]-60;}
        else if(i.type==1104 && i.original_index!=checkpoint){i.geometry[0]=6500;i.geometry[1]=-1400;}
    }
    return out;
}
void wait_for_notice(ag::LevelSession& s) {
    for(unsigned n=0;n<2000 && (s.state().phase==ag::SessionPhase::Playing || s.state().phase==ag::SessionPhase::Dying);++n)s.tick({});
    check(s.state().phase==ag::SessionPhase::AwaitingRetry||s.state().phase==ag::SessionPhase::GameOver,
        "death reaches life-lost or game-over notice within bounded fixture");
}
std::vector<std::string> columns(const std::string& row) {
    std::vector<std::string> out;std::istringstream in(row);std::string value;
    while(std::getline(in,value,'\t'))out.push_back(value);
    return out;
}
void same_actors(const ag::LevelSession& a,const ag::LevelSession& b) {
    const auto x=columns(a.trace_row()),y=columns(b.trace_row());
    check(x.at(23)==y.at(23),"retry leaves pickup lifecycle/animation identical to same-tick control");
    check(x.at(29)==y.at(29),"retry leaves checkpoint activation/animation identical to same-tick control");
    check(x.at(30)==y.at(30),"retry leaves checkpoint RNG identical to same-tick control");
    check(a.registration_order()==b.registration_order(),"retry preserves same-tick spatial registration order");
}
std::string corpus(const char* root) {
    ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));
    const auto objects=ag::decode_object_scene(map);
    ag::HeroAnimationSet clips(assets);const auto& die=clips.clip("die");
    check(die.frames==9&&die.duration_ticks==100&&die.sprite_x==-87&&die.sprite_y==-135,"real die definition fields");
    check(die.image&&die.frame_width()>0&&die.frame_height()>0,"real death strip and alpha mask decode");
    ag::HeroAnimationPlayer player;player.select(die,false);
    check(player.fixed_step()==92,"die nine-frame1000ms playback quantizes to step92");
    for(unsigned n=0;n<100;++n)check(!player.tick(),"die remains before endpoint for first100 advances");
    check(player.tick()&&player.frame()==8,"die reaches endpoint on advance101 and clamps frame8");
    ag::LevelSession initial(assets,map,objects,"data/maps/map1-1.map");
    const auto spawn=initial.state().respawn_position;
    check(!initial.request_retry(),"retry rejected during play");
    check(initial.damage({-10,{}}),"initial spawn death accepted");
    check(!initial.request_retry(),"retry rejected before completed death even before first tick");
    wait_for_notice(initial);
    check(initial.state().lives==2&&!initial.state().checkpoint,"first death loses exactly one life without checkpoint");
    for(unsigned n=0;n<15;++n)initial.tick({});
    check(initial.state().lives==2&&initial.state().phase==ag::SessionPhase::AwaitingRetry,"no automatic respawn or repeated decrement");
    check(initial.request_retry()&&!initial.request_retry(),"retry confirmation queues once");initial.tick({});
    check(initial.hero().state().position.x==spawn.x&&initial.hero().state().position.y==spawn.y,"no-checkpoint retry restores initial spawn at tick end");
    check(initial.state().health==4&&initial.state().air==0,"normal retry resets vitals4 and air0");
    check(initial.lifecycle_events()==std::vector<ag::LifecycleEvent>{ag::LifecycleEvent::Restart},"restart event emitted exactly once");
    initial.tick({});check(initial.lifecycle_events().empty(),"restart event cleared next tick");
    for(const std::size_t id:{796,798,799}) {
        const auto placed=fixture(objects,id);
        ag::LevelSession a(assets,map,placed,"data/maps/map1-1.map"),b(assets,map,placed,"data/maps/map1-1.map");
        for(unsigned n=0;n<3;++n){a.tick({});b.tick({});}
        check(a.state().checkpoint==id&&a.state().collected==181&&a.state().stars==3,"authored checkpoint and all pickup effects applied");
        const auto saved=a.state();
        check(a.damage({-10,{}})&&b.damage({-10,{}}),"paired fixture lethal requests accepted");
        wait_for_notice(a);wait_for_notice(b);
        check(a.state().lives==2&&b.state().lives==2,"paired death consumes one life each");
        check(a.request_retry(),"authored checkpoint retry queued");a.tick({});b.tick({});same_actors(a,b);
        check(a.hero().state().position.x==saved.respawn_position.x&&a.hero().state().position.y==saved.respawn_position.y,
            "retry restores exact authored checkpoint coordinate");
        check(a.state().checkpoint==id&&a.state().score==saved.score&&a.state().collected==saved.collected&&
            a.state().stars==saved.stars&&a.state().star_bits==saved.star_bits,"retry preserves checkpoint and every supported collection counter");
        check(a.state().health==4&&a.state().maximum_health==5&&a.state().air==0&&a.state().maximum_air==40000,
            "retry resets all supported vitals");
        for(const auto& p:a.pickups())check(!p.enabled,"collected pickup stays disabled after retry");
        a.tick({});check(a.events().empty()&&a.checkpoint_events().empty(),"respawn contact does not reactivate checkpoint or recollect");
        a.reset();check(a.state().lives==3&&!a.state().checkpoint&&a.state().collected==0,"fresh reset clears persistent life-session state");
    }
    auto latest_fixture=fixture(objects,796);
    const auto& first=latest_fixture.scene.instances.at(796);
    const float checkpoint_x=first.geometry[0],checkpoint_y=first.geometry[1];
    for(const std::size_t id:{798,799}) {
        auto& cp=latest_fixture.scene.instances.at(id);cp.geometry[0]=checkpoint_x;cp.geometry[1]=checkpoint_y;
    }
    ag::LevelSession latest(assets,map,latest_fixture,"data/maps/map1-1.map");
    for(unsigned n=0;n<3;++n)latest.tick({});
    check(latest.state().checkpoint==799,"last source-ordered checkpoint wins simultaneous contacts");
    check(latest.damage({-10,{}}),"latest-checkpoint lethal accepted");wait_for_notice(latest);
    check(latest.request_retry(),"latest-checkpoint retry accepted");latest.tick({});
    check(latest.state().checkpoint==799&&latest.hero().state().position.x==checkpoint_x&&latest.hero().state().position.y==checkpoint_y,
        "respawn uses latest checkpoint identity and coordinates");
    auto underwater_map=map;underwater_map.header[0]=2; // Water everywhere, no surface band.
    ag::LevelSession underwater(assets,underwater_map,fixture(objects,796),"data/maps/map1-1.map");
    for(unsigned n=0;n<3;++n)underwater.tick({});
    check(underwater.state().checkpoint==796&&underwater.hero().state().swimming,"water checkpoint fixture activates");
    check(underwater.damage({-10,{}}),"underwater lethal accepted");wait_for_notice(underwater);
    check(underwater.request_retry(),"underwater retry accepted");underwater.tick({});
    check(underwater.hero().state().swimming&&underwater.hero().state().animation=="swim_idle"&&underwater.state().air==40000,
        "water respawn restores swim clip and full air after controller reset");
    // Callback contact remains live during death. This fixture moves only the
    // hero; original asset files and authored data on disk are untouched.
    auto contact_fixture=fixture(objects,796);
    ag::LevelSession contacts(assets,map,contact_fixture,"data/maps/map1-1.map");
    check(contacts.damage({-10,{}}),"contact fixture lethal accepted");contacts.tick({});
    check(contacts.state().collected==64,"dying hero still receives bounded pickup callbacks");
    contacts.tick({});contacts.tick({});
    check(contacts.state().collected==181&&contacts.state().checkpoint==796,"dying hero still receives deferred checkpoint callbacks");
    check(contacts.hero().state().death_requested,"post-lethal pickup cannot cancel death state");
    std::string exported;
    for(unsigned scenario=0;scenario<2;++scenario) {
    const auto scenario_objects=scenario?fixture(objects,796):objects;
    std::string reference;
    for(const unsigned hz:{100,30,60,120,144}) {
        ag::LevelSession s(assets,map,scenario_objects,"data/maps/map1-1.map");ag::SimulationClock clock;
        std::uint64_t frame=0,tick=0;unsigned deaths=0,restarts=0,gameovers=0;std::string trace;
        unsigned until_lethal=5;
        while(tick<1200) {
            ++frame;auto count=clock.advance(frame*1000000000ULL/hz-(frame-1)*1000000000ULL/hz);
            while(count--&&tick<1200) {
                if(s.state().phase==ag::SessionPhase::AwaitingRetry)check(s.request_retry(),"trace confirms retry");
                if(s.state().phase==ag::SessionPhase::Playing&&until_lethal && !--until_lethal)
                    check(s.damage({-10,{}}),"trace injects deterministic lethal damage");
                s.tick({});++tick;trace+=std::to_string(scenario)+'\t'+std::to_string(tick)+'\t'+s.trace_row();
                for(const auto e:s.lifecycle_events()) {
                    deaths+=e==ag::LifecycleEvent::Death;restarts+=e==ag::LifecycleEvent::Restart;
                    gameovers+=e==ag::LifecycleEvent::GameOver;
                    if(e==ag::LifecycleEvent::Restart)until_lethal=5;
                }
            }
        }
        check(deaths==3&&restarts==2&&gameovers==1,"three deaths, two retries and one game over across each render schedule");
        if(scenario)check(s.state().checkpoint==796&&s.state().collected==181&&s.state().score==2930&&s.state().stars==3,
            "checkpoint and collection totals survive repeated deaths at every schedule");
        check(s.state().lives==0&&s.state().phase==ag::SessionPhase::GameOver&&!s.request_retry(),"game over is terminal until fresh reset");
        const auto terminal=s.trace_row();s.tick({});check(s.trace_row()==terminal,"terminal boundary holds state and emits no repeated event");
        if(reference.empty())reference=trace;else check(trace==reference,"complete lifecycle trace agrees across five simulated rates");
        s.reset();check(s.state().lives==3&&s.state().phase==ag::SessionPhase::Playing&&!s.hero().state().death_requested,"fresh reset recovers from game over");
    }
    exported+=reference;
    }
    return exported;
}
}
int main(int argc,char** argv) {
    try {
        if(argc>3)throw std::runtime_error("Usage: hero_lifecycle_tests [asset-root [new-trace-path]]");
        // Evidence exports stay in recon/, never under the read-only assets.
        std::filesystem::path output;
        if(argc==3) {
            output=std::filesystem::weakly_canonical(argv[2]);
            const auto evidence=std::filesystem::weakly_canonical("recon");
            if(output.parent_path()!=evidence||std::filesystem::exists(output))
                throw std::runtime_error("Trace output must be a new file directly under workspace recon/");
        }
        unit();const auto trace=argc>1?corpus(argv[1]):std::string{};
        if(!output.empty()) {std::ofstream out(output,std::ios::binary);out<<trace;out.close();if(!out)throw std::runtime_error("Trace export failed");}
        std::cout<<"hero lifecycle checks="<<checks<<" PASS\n";return 0;
    }catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
