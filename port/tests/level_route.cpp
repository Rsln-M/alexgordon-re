#include "alexgordon/level_session.hpp"
#include <array>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <sstream>

namespace {
unsigned checks=0;
void check(bool ok,const char* why) {++checks;if(!ok)throw std::runtime_error(why);}

// Portable acceptance inputs discovered against the unmodified external map.
// These tick numbers are a test route, not claims about original input/demo AI.
// No scene edits, hero relocation, damage injection or alternate viewport.
ag::HeroInput route_input(unsigned t,bool recovery) {
    ag::HeroInput i;i.direction=1;i.jump=t%100<45||t%100>=50;
    if(t>=1468&&t<2220)i.jump=false;
    if(t>=1515&&t<1605)i.direction=0;
    if(t>=1605&&t<1634)i.direction=-1;
    if(t>=1634&&t<1662)i.direction=0;
    if(!recovery) {
        if(t>=3674&&t<4118){i.jump=false;i.vertical=1;}
        if(t>=4118){i.jump=true;i.vertical=-1;}
    } else {
        if(t>=3674&&t<3700){i.jump=false;i.vertical=1;}
        // Let natural air depletion and drowning finish; Enter is at11766.
        if(t>=3700&&t<11767){i={};i.vertical=1;}
        if(t>=11980&&t<12428){i.jump=false;i.vertical=1;}
        if(t>=12428){i.jump=true;i.vertical=-1;}
    }
    return i;
}
std::uint32_t bits(float value){std::uint32_t out;std::memcpy(&out,&value,sizeof out);return out;}
std::uint64_t fingerprint(const std::string& row) {
    std::uint64_t h=14695981039346656037ULL;
    for(unsigned char c:row){h^=c;h*=1099511628211ULL;}return h;
}
std::string complete_row(const ag::LevelSession& s) {
    return s.trace_row()+s.turtle_trace_row()+s.combat_trace_row()+s.completion_trace_row()+s.guidance().trace_row();
}
struct Counts {unsigned completed=0,deaths=0,lost=0,restarts=0;std::set<std::size_t> checkpoints;std::set<std::string> prompts;std::set<std::size_t> secrets;};
void run(ag::LevelSession& s,unsigned hz,bool recovery,const std::vector<std::string>* reference,
         std::vector<std::string>* record,std::ostream* compact,std::ostream* inputs) {
    const unsigned ticks=recovery?13358:5047;
    ag::SimulationClock clock;std::uint64_t frame=0;unsigned tick=0;Counts counts;
    const auto original_spawn=s.hero().state().position;
    check(original_spawn.x==-5831&&original_spawn.y==-57,"route begins at authored real spawn");
    check(s.state().phase==ag::SessionPhase::Playing&&s.state().lives==3&&!s.state().checkpoint,"fresh route state");
    check(s.guidance().secret_count()==0&&!s.guidance().prompt(),"fresh route/reset clears guidance state");
    while(tick<ticks) {
        ++frame;
        auto due=clock.advance(frame*1000000000ULL/hz-(frame-1)*1000000000ULL/hz);
        while(due--&&tick<ticks) {
            if(s.state().phase==ag::SessionPhase::AwaitingRetry) {
                check(recovery&&tick==11766,"natural drowning reaches retry at the recorded tick");
                check(s.state().checkpoint==799&&s.state().lives==2,"drowning preserves latest real checkpoint and loses one life");
                check(s.request_retry(),"Enter-style retry accepted");
            }
            const auto input=route_input(tick,recovery);
            if(inputs)*inputs<<tick<<'\t'<<input.direction<<'\t'<<input.jump<<'\t'<<input.vertical<<'\n';
            s.tick(input);
            if(const auto* prompt=s.guidance().prompt())counts.prompts.insert(prompt->key);
            for(const auto id:s.guidance().secret_events())counts.secrets.insert(id);
            for(const auto& c:s.checkpoint_events())counts.checkpoints.insert(c.original_index);
            for(const auto e:s.lifecycle_events()) {
                counts.deaths+=e==ag::LifecycleEvent::Death;
                counts.lost+=e==ag::LifecycleEvent::LifeLost;
                counts.restarts+=e==ag::LifecycleEvent::Restart;
                check(e!=ag::LifecycleEvent::GameOver,"route does not exhaust lives");
            }
            counts.completed+=s.completion_events().size();
            const auto row=complete_row(s);
            if(reference)check(row==reference->at(tick),"complete session/actor/event trace agrees at every tick across reset/render schedules");
            if(record)record->push_back(row);
            const auto& h=s.hero().state();
            if(compact)*compact<<tick<<'\t'<<bits(h.position.x)<<'\t'<<bits(h.position.y)<<'\t'<<bits(h.velocity.x)<<'\t'<<bits(h.velocity.y)
                <<'\t'<<static_cast<int>(s.state().phase)<<'\t'<<s.state().lives<<'\t'<<bits(s.state().health)
                <<'\t'<<(s.state().checkpoint?std::to_string(*s.state().checkpoint):"-")<<'\t'<<fingerprint(row)<<'\n';
            if(recovery&&tick==11766) {
                check(h.position.x==s.state().respawn_position.x&&h.position.y==s.state().respawn_position.y,
                    "retry restores exact latest checkpoint at tick end");
                check(s.state().health==4&&s.state().phase==ag::SessionPhase::Playing,"retry restores playable health");
            }
            check(tick+1==ticks||s.state().phase!=ag::SessionPhase::Completed,"completion does not occur before recorded endpoint");
            ++tick;
        }
    }
    check(counts.completed==1&&s.state().phase==ag::SessionPhase::Completed,"real route reaches exactly one completion");
    check(counts.checkpoints==std::set<std::size_t>{796,798,799},"route naturally reaches all three authored checkpoints");
    check(counts.prompts==std::set<std::string>{"tu_checkpoint","tu_exit","tu_hit","tu_money","tu_star","tu_turtle","tu_water","tu_water_jump"},
        "route naturally encounters all eight authored tutorial keys");
    check(counts.secrets.empty()&&s.guidance().secret_count()==0,"main route does not falsely discover optional secret");
    check(counts.deaths==(recovery?1u:0u)&&counts.lost==(recovery?1u:0u)&&counts.restarts==(recovery?1u:0u),"natural recovery lifecycle occurs once only");
    check(s.state().lives==(recovery?2u:3u)&&s.state().health==4,"route ends with expected lives and health");
    check(s.hero().state().position.x>5956&&s.hero().state().position.x<6082,"completion takes place inside real doorway bounds");
    const auto terminal=complete_row(s);s.tick({});
    check(s.completion_events().empty()&&s.state().phase==ag::SessionPhase::Completed,"terminal hold clears completion event");
    const auto held=complete_row(s);s.tick({});check(held==complete_row(s),"completed session remains held");
    check(!terminal.empty(),"nonempty terminal trace");
    std::cout<<(recovery?"recovery":"route")<<" hz="<<hz<<" ticks="<<ticks<<" checkpoint=799 completed="<<counts.completed<<" deaths="<<counts.deaths
        <<" secret_count="<<s.guidance().secret_count()<<" secret_ids=";
    for(const auto id:counts.secrets)std::cout<<id<<',';
    std::cout<<" prompts=";for(const auto& key:counts.prompts)std::cout<<key<<',';std::cout<<'\n';
}
}
int main(int argc,char** argv) {
    try {
        if(argc<2)throw std::runtime_error("Usage: level_route_tests ASSET_ROOT [EVIDENCE_DIRECTORY]");
        ag::AssetSource assets(argv[1]);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));
        const auto objects=ag::decode_object_scene(map);
        std::vector<std::string> normal,recovery;
        std::array<std::ofstream,4> exports;
        if(argc>2) {
            const std::array<const char*,4> names{"b5f2_route_trace_100.tsv","b5f2_route_inputs.tsv","b5f2_route_recovery_trace_100.tsv","b5f2_route_recovery_inputs.tsv"};
            for(unsigned n=0;n<4;++n){exports[n].open(std::filesystem::path(argv[2])/names[n]);check(bool(exports[n]),"open route evidence output");}
            for(unsigned n:{0u,2u})exports[n]<<"tick\tx_bits\ty_bits\tvx_bits\tvy_bits\tphase\tlives\thealth_bits\tcheckpoint\tfull_trace_fnv1a64\n";
            for(unsigned n:{1u,3u})exports[n]<<"tick\tdirection\tjump\tvertical\n";
        }
        for(unsigned hz:{100u,30u,60u,120u,144u}) {
            ag::LevelSession s(assets,map,objects,"data/maps/map1-1.map");
            run(s,hz,false,hz==100?nullptr:&normal,hz==100?&normal:nullptr,hz==100&&argc>2?&exports[0]:nullptr,hz==100&&argc>2?&exports[1]:nullptr);
            s.reset();run(s,hz,false,&normal,nullptr,nullptr,nullptr);
            s.reset();run(s,hz,true,hz==100?nullptr:&recovery,hz==100?&recovery:nullptr,hz==100&&argc>2?&exports[2]:nullptr,hz==100&&argc>2?&exports[3]:nullptr);
        }
        std::cout<<checks<<" level-route checks PASS\n";return 0;
    } catch(const std::exception& e){std::cerr<<"level-route: "<<e.what()<<'\n';return 1;}
}
