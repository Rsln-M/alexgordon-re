#include "alexgordon/level_session.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>
#include <stdexcept>

namespace {
unsigned checks=0;
void check(bool x,const char* why){++checks;if(!x)throw std::runtime_error(why);}
void near(float x,float y,const char* why){check(std::abs(x-y)<.0001f,why);}
ag::IniFile ini(const std::string& s){return ag::read_ini({s.begin(),s.end()});}
ag::TurtleCombatParameters parameters() {
    return ag::read_turtle_combat(ini("[damage]\ncoll_damage=1\nimpulse_vel=3\nimpulse_time=250\ndamage_vel_x=8\ndamage_vel_y=8\n[drop_item]\nmin=5\ndelta=7\na0=0\na1=180\n"));
}
void numeric() {
    const auto p=parameters();check(p.damage==1&&p.bounce_ms==250&&p.drop_min==5&&p.drop_delta==7,"external combat scalar parse");
    for(const auto& bad:{"[damage]\nimpulse_time=nan\n","[damage]\nimpulse_time=19\n","[damage]\nimpulse_time=25.5\n",
        "[damage]\nimpulse_time=250\ncoll_damage=-1\n","[damage]\nimpulse_time=250\n[drop_item]\nmin=250\ndelta=7\n"}) {
        bool failed=false;try{ag::read_turtle_combat(ini(bad));}catch(const std::runtime_error&){failed=true;}
        check(failed,"malformed/out-of-subset combat fields reject");
    }
    const ag::CollisionBounds tb{-17,-100,34,100},hb{-20,-130,40,130};ag::HeroState h;
    for(float y:{-21.f,-20.f,-19.f,0.f,10.f})for(float x:{-30.f,0.f,30.f})for(float vy:{-10.f,0.f,10.f}) {
        h.position={x,y};h.velocity={0,vy};h.double_jump=true;
        const auto o=ag::turtle_contact({},tb,h,hb,p);
        check(o.defeat==(y<-20),"height branch is strict, independent of velocity/double jump");
        if(!o.defeat){near(o.damage.delta,-1,"side/below damage amount");near(o.damage.impulse.x,x<0?-8:x>0?8:0,"signed horizontal damage impulse");near(o.damage.impulse.y,8,"below midpoint positive vertical impulse");}
    }
    // A narrow, low hero body can reach the damage branch above the midpoint
    // only for special armor branches; normal turtle damage is always below80%.
    ag::HeroSimulation hero({0,-200});ag::HeroVitals vitals;
    check(hero.bounce(3,250),"live hero accepts recovered bounce");near(hero.state().velocity.y,-3,"immediate bounce impulse");
    check(hero.state().boost_remaining==24&&hero.state().boost_total==24&&!hero.state().double_jump,"250ms bounce initializes24 ticks");
    hero.movement({});near(hero.state().velocity.y,-5.1f,"next tick adds full bounce boost after damping/gravity");
    check(hero.state().boost_remaining==23,"bounce boost decrements once");
    hero.reset({});check(hero.damage(vitals,{-1,{8,8}}),"first side request accepted");
    check(!hero.damage(vitals,{-1,{8,8}})&&vitals.health==3,"repeated overlap cannot bypass immunity");
    for(int n=0;n<100;++n)hero.movement({});
    check(hero.damage(vitals,{-10,{}})&&hero.state().death_requested,"immunity expiry permits lethal contact");
    check(!hero.bounce(3,250),"dying hero rejects bounce");
    hero.reset({});vitals.health=1;h.position={-30,0};
    check(hero.damage(vitals,ag::turtle_contact({},tb,h,hb,p).damage)&&hero.state().death_requested,
        "recovered one-point turtle damage can be lethal");

    ag::DropState d;d.velocity={10,0};ag::drop_movement(d,0);
    near(d.velocity.x,9.8f,"drop drag");near(d.velocity.y,.3f,"coin gravity");
    check(d.age==1&&!ag::drop_contact(d)&&d.owner_touch,"first owner contact suppressed");
    for(unsigned n=2;n<=21;++n){ag::drop_movement(d,0);check(!ag::drop_contact(d),"continuous owner contact retained through age21");}
    ag::drop_movement(d,0);check(!d.owner&&ag::drop_contact(d)&&!ag::drop_contact(d),"old age21 clears owner at22; collection once");
    d={};ag::drop_movement(d,0);ag::drop_movement(d,0);check(!d.owner,"missing previous owner contact clears suppression early");
    d={};d.age=999;ag::drop_movement(d,0);check(d.enabled&&d.age==1000,"coin remains at exact lifetime1000");
    ag::drop_movement(d,0);check(!d.enabled,"coin expires on1001");
    d={};d.kind=12;d.gravity=0;d.age=1000;ag::drop_movement(d,0);check(!d.enabled,"life/health retain constructor lifetime1000");
    for(unsigned flags:{0,1,2,3,11})for(float y:{-1.f,0.f,1.f}) {
        d={};d.position.y=y;ag::drop_movement(d,static_cast<std::uint8_t>(flags));
        near(d.velocity.y,(flags&2)&&(!(flags&1)||y>0)?0:.3f,"drop water suppresses gravity at exact evidence boundary");
    }
    const ag::CollisionWorld floor(std::vector<ag::CollisionSegment>{{{-100,0},{100,0},0,1,0}});
    d={};d.position={0,-1};d.velocity={4,2};ag::drop_integrate(d,floor,{-1,-2,2,2});
    near(d.velocity.x,2,"drop friction halves tangent velocity");near(d.velocity.y,-2,"drop restitution initially1");near(d.restitution,.92f,"terrain callback decays restitution");
    d={};d.age=900;check(ag::drop_visible(d),"flash begins after lifetime minus100");d.age=901;check(!ag::drop_visible(d),"first flash band hidden");d.age=910;check(ag::drop_visible(d),"next10tick flash band visible");
    std::set<unsigned> kinds;
    for(unsigned lives:{0,1,2,3,5})for(float health:{0.f,1.f,3.f,3.8f,4.f,5.f}) {
        std::uint32_t rng=1;
        for(unsigned n=0;n<1000;++n)kinds.insert(ag::turtle_drop_kind(lives,health,rng));
    }
    check(kinds==std::set<unsigned>({0,1,12,13}),"only four recovered reward kinds reachable");
    ag::LevelSessionState reward;ag::PickupDefinition def;def.kind=12;
    ag::apply_pickup(reward,def,0);check(reward.lives==4&&reward.collected==1&&reward.score==0,"life reward increments lives/count without invented score");
    def.kind=13;ag::apply_pickup(reward,def,0);check(reward.health==5&&reward.collected==2,"health reward applies existing health clamp");
    for(unsigned lives:{0,2,3})for(float health:{0.f,1.f,3.8f,4.f})for(std::uint32_t seed=0;seed<3000;++seed) {
        auto rng=seed;const auto kind=ag::turtle_drop_kind(lives,health,rng);
        const auto draw=((rng>>16)&0x7fff)*1000/32768;
        const unsigned life=lives<3?(3-lives)*7:5;
        const unsigned armor=health>=4?(lives<3?45:20):static_cast<unsigned>((4.-health)*(lives<3?20.:12.5));
        check(kind==(draw<life?12:draw<life+armor?13:draw<life+armor+100?1:0),"drop kind cumulative thresholds including fractional-health truncation");
    }
    for(std::uint32_t seed=0;seed<1000;++seed) {
        auto rng=seed,k=seed;const auto drops=ag::turtle_drops({10,-100},p,3,4,rng,k);
        check(drops.size()>=5&&drops.size()<=11,"count covers min through min+delta-1");
        for(const auto& item:drops){check(item.position.x==10&&item.position.y==-100,"drops start at collision center");check(item.velocity.x>=-3&&item.velocity.x<=3&&item.velocity.y<=0&&item.velocity.y>=-8,"angle and independent velocity envelopes");check((item.kind==12||item.kind==13)==(item.gravity==0)&&item.limit==1000,"life/health hover; all rewards retain expiry1000");}
    }
}
ag::ObjectScene fixture(const ag::ObjectScene& source,std::size_t target,float y,float x_offset=0) {
    auto out=source;const auto t=source.scene.instances.at(target);
    for(auto& i:out.scene.instances) {
        if(i.type==1001){i.geometry[0]=t.geometry[0]+x_offset;i.geometry[1]=y;}
        else if(i.type==1103||i.type==1104){i.geometry[0]=6000;i.geometry[1]=-1400;}
    }
    return out;
}
void corpus(const char* root,const char* trace_path) {
    ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));
    const auto objects=ag::decode_object_scene(map);const auto spawns=ag::decode_turtle_spawns(objects);
    const ag::TurtleDefinitions defs(assets);const ag::CollisionWorld world(ag::read_wrf(assets.read("data/maps/map1-1.wrf")));
    const std::array<float,5> floors{-81,-513,63,-561,-273};
    for(unsigned n=0;n<spawns.size();++n) {
        std::uint32_t rng=1;ag::TurtleSimulation t;t.reset(spawns[n],defs,world,rng);t.movement(defs,world,rng);
        const auto clip=t.animation().clip().section;check(t.defeat()&&!t.defeat(),"each turtle defeat enters state16 once");
        near(t.state().velocity.y,-10,"defeat replaces vertical velocity");t.collide_and_integrate(world);
        near(t.state().position.y,floors[n]-10,"defeat ignores WRF and integrates upward");
        t.movement(defs,world,rng);near(t.state().velocity.y,-9.5f,"defeat gravity next tick");check(t.animation().clip().section==clip,"defeat retains clip");
    }
    const auto object_fixture=fixture(objects,spawns[0].original_index,floors[0]-40);
    const ag::Camera view(spawns[0].position.x,floors[0]-90);
    ag::LevelSession session(assets,map,object_fixture,"data/maps/map1-1.map");session.tick({},view);
    check(session.combat_events().size()==1&&session.combat_events()[0].defeated,"above contact dispatch defeats real turtle");
    check(session.drops().size()>=5&&session.drops().size()<=11,"defeat spawns real dynamic drops");
    check(session.hero().state().boost_total==24&&session.hero().state().boost_remaining==24,"contact dispatcher applies hero bounce before WRF");
    check(session.hero().animation().clip().section=="jump_up","bounce immediately selects recovered hero clip");
    for(const auto& d:session.drops())check(d.motion.age==0&&d.registered&&d.enabled,"drops append after tick without premature movement");
    const auto count=session.drops().size();session.tick({},view);check(session.drops().size()==count&&session.combat_events().empty(),"defeated category does not spawn rewards twice");
    session.tick({},ag::Camera(0,1000));check(!session.turtles()[0].enabled,"defeated turtle disables when outside activity viewport");
    session.tick({},view);check(!session.turtles()[0].enabled,"offscreen reentry cannot resurrect defeat");
    session.reset();check(session.drops().empty()&&session.turtles()[0].enabled,"fresh reset restores turtle and clears drops");session.tick({},view);
    check(session.drops().size()==count,"fresh reset resets reward streams");
    auto side=fixture(objects,spawns[0].original_index,floors[0],-30);
    ag::LevelSession damage(assets,map,side,"data/maps/map1-1.map");damage.tick({},view);
    check(damage.state().health==3&&damage.hero().state().immunity_ticks==100,"side contact damages hero with normal immunity");
    check(damage.combat_events().size()==1&&damage.combat_events()[0].hero_damaged&&!damage.combat_events()[0].defeated&&damage.drops().empty(),"side contact leaves turtle and no reward");
    ag::LevelSession retry(assets,map,object_fixture,"data/maps/map1-1.map"),control(assets,map,object_fixture,"data/maps/map1-1.map");
    retry.tick({},view);control.tick({},view);retry.damage({-10,{}});control.damage({-10,{}});
    for(unsigned n=0;n<2000&&retry.state().phase!=ag::SessionPhase::AwaitingRetry;++n){retry.tick({},view);control.tick({},view);}
    check(retry.state().phase==ag::SessionPhase::AwaitingRetry,"combat fixture reaches retry notice");
    check(retry.request_retry(),"combat retry confirmation queued");retry.tick({},view);control.tick({},view);
    check(retry.combat_trace_row()==control.combat_trace_row()&&retry.turtle_trace_row()==control.turtle_trace_row(),"retry preserves drops/defeat/RNG against same-tick control");
    check(retry.state().phase==ag::SessionPhase::Playing&&control.state().phase==ag::SessionPhase::AwaitingRetry,"retry restores only hero lifecycle");
    std::string reference;
    for(unsigned hz:{100,30,60,120,144}) {
        ag::LevelSession run(assets,map,object_fixture,"data/maps/map1-1.map");ag::SimulationClock clock;
        std::uint64_t previous=0;unsigned tick=0,collected=0;std::string trace;
        for(std::uint64_t frame=1;tick<1300;++frame) {
            const auto now=frame*1000000000ULL/hz;auto count_tick=clock.advance(now-previous);previous=now;
            while(count_tick--&&tick<1300){run.tick({},view);++tick;for(const auto& e:run.events())if(e.original_index>=objects.scene.instances.size())++collected;
                trace+=run.trace_row();trace+=run.turtle_trace_row();trace+=run.combat_trace_row();}
        }
        check(collected>0,"combat fixture collects reachable spawned rewards");
        check(!run.turtles()[0].enabled,"defeated sprite eventually leaves fixed viewport and retires");
        if(reference.empty())reference=trace;else check(trace==reference,"complete combat/motion/reward trace invariant across render schedules");
    }
    if(trace_path){std::ofstream out(trace_path);out<<reference;if(!out)throw std::runtime_error("Cannot write combat fixture trace");}
}
}
int main(int argc,char** argv){try{numeric();if(argc>1)corpus(argv[1],argc>2?argv[2]:nullptr);std::cout<<checks<<" turtle combat checks PASS\n";return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
