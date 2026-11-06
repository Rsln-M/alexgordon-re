#include "alexgordon/hero.hpp"
#include "alexgordon/level_session.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>
#include <string>

namespace {
std::size_t checks=0;
void check(bool value,const char* why) {++checks;if(!value)throw std::runtime_error(why);}
void near(float value,float expected,const char* why) {check(std::abs(value-expected)<.0001f,why);}
template<class F>void rejects(F f,const char* why) {
    bool rejected=false;try{f();}catch(const std::runtime_error&){rejected=true;}check(rejected,why);
}
ag::HeroEnvironment water(std::uint8_t flags=3) {ag::HeroEnvironment e;e.map_flags=flags;return e;}
ag::HeroInput input(int horizontal=0,int vertical=0,bool jump=false,bool crouch=false) {
    ag::HeroInput i;i.direction=horizontal;i.vertical=vertical;i.jump=jump;i.crouch=crouch;return i;
}
void boundaries() {
    // 0x41ce50/0x41ce90: map bits and strict positivity, not a kill plane.
    const ag::CollisionBounds bounds{-20,-256,40,128};
    const float infinity=std::numeric_limits<float>::infinity();
    for(const auto flags:{0U,1U,2U,3U,11U}) {
        const bool bounded=(flags&1)!=0,enabled=(flags&2)!=0;
        for(const bool midpoint:{false,true}) {
            const float edge=midpoint?192.f:128.f;
            check(ag::hero_water_at(flags,edge,bounds,midpoint)==(enabled&&!bounded),"water exact boundary map bits");
            check(ag::hero_water_at(flags,std::nextafter(edge,infinity),bounds,midpoint)==enabled,"water nextafter inside");
            check(ag::hero_water_at(flags,std::nextafter(edge,-infinity),bounds,midpoint)==(enabled&&!bounded),"water nextafter outside");
        }
    }
    const ag::CollisionBounds normal{-20,-130,40,130};
    check(!ag::hero_water_at(3,0,normal),"normal bottom exactly zero is dry");
    check(!ag::hero_water_at(3,65,normal,true),"normal midpoint exactly zero is dry");
    check(ag::hero_water_at(3,std::nextafter(65.f,infinity),normal,true),"normal midpoint positive nextafter enters");
    ag::HeroSimulation hero;ag::HeroVitals v;
    for(const auto flags:{0U,1U,2U,3U,11U})for(const auto y:{-1.f,0.f,1.f}) {
        hero.reset({0,y},flags);
        const bool swimming=(flags&2)&&(!(flags&1)||y>0);
        check(hero.state().swimming==swimming,"reset tests stored spawn Y, not animation midpoint");
        check(hero.state().in_water==swimming&&hero.state().previous_water==swimming,"reset seeds current and previous water flags");
        check(hero.state().animation==(swimming?"swim_idle":"stand"),"reset selects water idle or normal stand");
    }
    hero.reset({0,65});hero.movement({},water(),v);
    check(!hero.state().swimming,"normal movement at exact midpoint boundary does not enter");
    hero.reset({0,std::nextafter(65.f,infinity)});v.air=0;
    hero.movement(input(1),water(),v);
    check(hero.state().swimming&&hero.state().animation=="run","water entry follows normal movement and retains its clip for one tick");
    near(v.air,40000,"water entry fills recovered maximum air");
    hero.movement(input(1),water(),v);
    check(hero.state().animation=="swim","water movement selects swim on following tick");
    hero.reset({0,66});hero.movement(input(0,0,true),water(),v);
    check(hero.state().jumping&&!hero.state().swimming,"active jump gates otherwise eligible water entry");
    const ag::CollisionWorld empty(std::vector<ag::CollisionSegment>{});hero.reset({0,-200});
    for(int n=0;n<8;++n){hero.movement({},water(0),v);hero.collide_and_integrate(empty,normal);}
    check(hero.state().airborne&&hero.state().animation=="jump_down","ordinary falling remains floor-counter driven");
    check(!hero.state().death_requested,"falling alone creates no invented death threshold");
}
void swimming() {
    // 0x413900/0x41fa00; no integration deliberately isolates one update's
    // evidence-derived arithmetic at exact authored absolute-Y bands.
    ag::HeroSimulation hero;ag::HeroVitals v;auto e=water();
    hero.reset({0,300},3);v.air=40000;
    hero.movement(input(1),e,v);
    near(hero.state().velocity.x,.097f,"water first horizontal acceleration then .97 drag");
    near(hero.state().velocity.y,.00097f,"water .001 bias then .97 drag");
    check(hero.state().animation=="swim_idle_in"&&!hero.state().animation_loop&&hero.state().animation_reverse,
        "idle to swimming plays reverse nonloop transition");
    hero.movement(input(-1),e,v);
    near(hero.state().velocity.x,-.00291f,"water reversal preserves momentum rather than normal movement reset");
    check(hero.state().animation_reverse,"changing direction midway retains transition playback direction");
    e.animation_ended=true;hero.movement(input(1),e,v);
    check(hero.state().animation=="swim"&&hero.state().animation_loop&&!hero.state().animation_reverse,"reverse endpoint enters looping swim");
    e.animation_ended=false;hero.movement({},e,v);
    check(hero.state().animation=="swim_idle_in"&&!hero.state().animation_loop&&!hero.state().animation_reverse,
        "swim to idle plays forward nonloop transition");
    hero.movement({},e,v);check(hero.state().animation=="swim_idle_in","transition holds before endpoint");
    e.animation_ended=true;hero.movement({},e,v);
    check(hero.state().animation=="swim_idle"&&hero.state().animation_loop,"forward endpoint enters looping idle");
    e=water();
    for(const auto y:{89.f,90.f,120.f,121.f}) {
        hero.reset({0,y},3);v.air=40000;
        check(hero.damage(v,{0,{0,-1}}),"zero delta can seed independent vertical impulse");
        hero.movement({},e,v);
        // At89 gravity raises-1 to-.4; at90/120 the band scales-1 by.4;
        // at121 no acceleration is requested, so retain-1 before bias/drag.
        near(hero.state().velocity.y,y<=120?-.38703f:-.96903f,"absolute Y90/120 water band arithmetic");
    }
    hero.reset({0,89},3);hero.movement({},e,v);
    near(hero.state().velocity.y,.58297f,"above surface band adds .6 gravity");
    hero.reset({0,90},3);hero.movement(input(0,1),e,v);
    near(hero.state().velocity.y,.09797f,"band with nonascending velocity accepts vertical direction");
    hero.reset({0,100},2);hero.movement(input(0,-1),water(2),v);
    near(hero.state().velocity.y,-.09603f,"unbounded water accepts vertical input without surface gravity");
    hero.reset({0,300},3);hero.damage(v,{0,{4,2}});hero.movement(input(-1,-1),e,v);
    near(hero.state().velocity.x,3.88f,"water cap does not reduce an already faster horizontal impulse before drag");
    near(hero.state().velocity.y,1.94097f,"water cap does not reduce an already faster vertical impulse before drag");
    hero.reset({0,126},3);v.air=123;
    hero.movement(input(1,0,true),e,v);
    near(hero.state().velocity.x,.1f,"surface jump returns before water drag");
    near(hero.state().velocity.y,-3.099f,"surface jump applies -.1 acceleration then bias then subtract3");
    check(!hero.state().swimming&&hero.state().jumping&&hero.state().boost_remaining==50,"surface jump returns to normal jump state");
    check(hero.state().animation=="jump_up"&&!hero.state().animation_loop,"surface jump selects normal nonloop jump clip");
    near(v.air,0,"surface jump clears air");
    hero.reset({0,127},3);v.air=100;hero.movement(input(0,0,true),e,v);
    check(hero.state().swimming&&!hero.state().jumping,"surface jump threshold127 is strict");
    near(v.air,90,"exact threshold127 drains rather than refills");
    hero.reset({0,126},3);v.air=1;hero.movement({},e,v);near(v.air,40000,"already idle near surface refills air");
    hero.movement(input(1),e,v);check(hero.state().animation=="swim_idle_in","surface movement starts transition");
    v.air=200;hero.movement({},e,v);near(v.air,190,"transition near surface drains despite zero horizontal input");
    e.animation_ended=true;hero.movement({},e,v);near(v.air,180,"selection of idle after endpoint does not retroactively refill");
    e.animation_ended=false;hero.movement({},e,v);near(v.air,40000,"next already-idle tick refills");
}
void air_and_boost() {
    ag::HeroSimulation hero;ag::HeroVitals v;auto e=water();
    hero.reset({0,300},3);v.air=10;
    hero.movement({},e,v);
    near(v.health,3,"air depletion applies health delta-1");near(v.air,13200.0009765625f,"drowning adds promoted-float33 percent maximum air");
    check(hero.state().immunity_ticks==100&&hero.state().damage_count==1,"drowning creates recovered immunity100");
    v.air=0;hero.movement({},e,v);
    near(v.health,3,"immunity rejects repeated drowning damage");near(v.air,13200.0009765625f,"rejected drowning still replenishes air");
    check(hero.state().damage_count==1&&hero.state().immunity_ticks==99,"rejected drowning does not refresh immunity");
    hero.reset({0,300},3);v={};v.air=40000;
    hero.movement(input(1,0,false,true),e,v);
    check(hero.state().swim_boost==99&&hero.state().animation_speed==.3f,"crouch press starts100 timer and decrements before fast interval");
    near(hero.state().velocity.x,.397f,"attack adds .3 thrust after normal .097 water acceleration");
    near(v.air,39970,"water attack drains normal10 plus extra20");
    // Press remains held until timer50. Exactly49 updates have fast duration.
    unsigned fast=1;
    for(unsigned n=0;n<49;++n) {
        hero.movement(input(1,0,false,true),e,v);
        if(hero.state().animation_speed==.3f)++fast;
    }
    check(fast==49&&hero.state().swim_boost==50&&hero.state().animation_speed==1,"boost thrust lasts49 updates after post-decrement test");
    hero.movement(input(1),e,v);
    check(hero.state().swim_boost==99&&hero.state().animation_speed==.3f,"crouch release also starts boost when prior timer<=50");
    hero.movement(input(1,0,false,true),e,v);
    check(hero.state().swim_boost==98,"both-edge retrigger is rejected while timer>50");
    hero.reset({0,300},2);v={};v.air=40000;
    hero.movement(input(0,0,true),water(2),v);
    check(hero.state().swim_boost==99,"jump press starts attack only in water without a surface");
    near(hero.state().velocity.y,-.29903f,"idle attack with no vertical direction supplies upward thrust");
    hero.reset({0,300},3);v={};v.air=40000;hero.movement(input(0,0,true),e,v);
    check(hero.state().swim_boost==0,"deep surface-map jump does not start attack");
}
void damage() {
    // 0x41d250 /0x4108d0; nonnegative requests are impulse-only, not healing.
    ag::HeroSimulation hero;ag::HeroVitals v;
    check(!hero.damage(v,{-1,{9,9},206,1,true}),"source206 state1 protection gate rejects damage and impulse");
    near(hero.state().velocity.x,0,"protected source adds no impulse");near(v.health,4,"protected source changes no health");
    check(hero.damage(v,{-1,{2,-3},206,0,true}),"other source206 state bypasses conditional protection");
    near(v.health,3,"accepted damage changes health");near(hero.state().velocity.x,2,"accepted impulse adds x");near(hero.state().velocity.y,-3,"accepted impulse adds y");
    check(hero.state().immunity_ticks==100&&hero.state().flash_phase==5&&hero.state().damage_pending,"accepted negative delta seeds immunity flash and deferred clip");
    check(!hero.damage(v,{-1,{100,100}}),"immunity rejects a second negative request including impulse");
    check(hero.damage(v,{2,{1,1}}),"nonnegative impulse request bypasses negative-delta immunity");
    near(v.health,3,"positive request does not heal");near(hero.state().velocity.x,3,"positive request still adds impulse");
    hero.movement({},water(0),v);
    check(hero.state().animation=="damage"&&!hero.state().animation_loop,"deferred damage selects nonloop clip after normal physics");
    check(hero.state().immunity_ticks==99&&!hero.state().damage_pending,"following movement decrements immunity and consumes pending flag");
    hero.movement({},water(0),v);check(hero.state().animation=="damage","damage clip remains before its endpoint");
    auto ended=water(0);ended.animation_ended=true;hero.movement({},ended,v);
    check(hero.state().animation!="damage","damage animation endpoint resumes supported normal selection");
    for(unsigned n=3;n<99;++n)hero.movement({},ended,v);
    check(hero.state().immunity_ticks==1&&!hero.damage(v,{-1,{}}),"immunity remains through99 elapsed updates");
    hero.movement({},ended,v);check(hero.state().immunity_ticks==0&&hero.damage(v,{-.5f,{}}),"hundredth update permits negative damage again");
    near(v.health,2.5f,"fractional health delta retained");
    hero.reset({});v={};v.health=1;
    check(hero.damage(v,{-9,{1,-1}}),"lethal request accepted");near(v.health,0,"health clamps to zero");
    check(hero.state().death_requested&&hero.state().damage_count==1,"lethal damage exposes one explicit B5d2 handoff");
    check(!hero.damage(v,{5,{5,5}}),"death handoff rejects all later requests");
    const auto old_position=hero.state().position;
    hero.movement(input(1,1,true,true),water(),v);
    check(hero.state().position.x==old_position.x&&hero.state().position.y==old_position.y&&
        hero.state().animation=="die", "death movement waits for external collision integration and selects die when grounded");
    hero.reset({});v={};
    check(!hero.state().death_requested&&hero.state().immunity_ticks==0&&hero.state().damage_count==0,"fresh reset clears damage lifecycle");
    rejects([&]{hero.damage(v,{std::numeric_limits<float>::quiet_NaN(),{}});},"nonfinite damage rejected");
    rejects([&]{hero.movement(input(0,2),water(),v);},"invalid vertical input rejected");
}
void map_hazard() {
    // 0x412d20..0x412d81: bit4 and bottom>-1, independently of water bit2.
    const float infinity=std::numeric_limits<float>::infinity();
    ag::HeroSimulation hero;ag::HeroVitals v;
    for(const auto y:{std::nextafter(-1.f,-infinity),-1.f,std::nextafter(-1.f,infinity)}) {
        hero.reset({0,y});v={};hero.movement({},water(4),v);
        check(hero.state().damage_count==(y>-1?1U:0U),"bit4 hazard strict bottom=-1 edge and nextafter");
        near(v.health,y>-1?3.75f:4.f,"bit4 hazard numeric quarter health delta");
    }
    hero.reset({0,0});v={};auto protected_environment=water(4);protected_environment.protection=true;
    hero.movement({},protected_environment,v);
    check(hero.state().damage_count==0&&v.health==4,"controller protection gates map bit4 hazard");
    hero.reset({0,0});v={};hero.movement({},water(11),v);
    check(hero.state().damage_count==0&&v.health==4,"map1-1 flags0b do not enable bit4 hazard");
    hero.reset({0,1},3);v={};v.air=40000;auto changing_bounds=water(7);
    hero.movement(input(1,0,false,true),changing_bounds,v);
    check(hero.state().animation=="swim_idle_in"&&hero.state().damage_count==0,
        "hazard uses newly selected short transition bounds rather than old tall idle bounds");
    changing_bounds.bounds=changing_bounds.swim_bounds;changing_bounds.animation_ended=true;
    hero.movement({},changing_bounds,v);
    check(hero.state().animation=="swim_idle"&&hero.state().damage_count==1,
        "hazard sees newly selected tall idle bounds independently of ongoing visual pulse");
    near(v.health,3.75f,"visual pulse leaves interaction hazard geometry unscaled");
    hero.reset({0,0});v={};hero.movement({},water(4),v);
    for(unsigned n=0;n<99;++n)hero.movement({},water(4),v);
    check(hero.state().damage_count==1&&hero.state().immunity_ticks==1,"persistent bit4 overlap cannot damage through99 immune updates");
    hero.movement({},water(4),v);
    check(hero.state().damage_count==2&&hero.state().immunity_ticks==100,"persistent hazard applies again exactly100 updates later");
    near(v.health,3.5f,"two accepted quarter-health hazard hits");
}
void corpus(const std::string& root,const std::string& trace_path) {
    const auto export_path=std::filesystem::weakly_canonical(trace_path.empty()?".":trace_path);
    if(!trace_path.empty()) {
        const auto assets_path=std::filesystem::weakly_canonical(root);
        auto destination=export_path.begin();bool within_assets=true;
        for(auto component=assets_path.begin();component!=assets_path.end();++component,++destination)
            if(destination==export_path.end()||*destination!=*component){within_assets=false;break;}
        if(within_assets)throw std::runtime_error("Refusing trace export into source assets");
        if(std::filesystem::exists(export_path))throw std::runtime_error("Refusing to replace trace export: "+trace_path);
    }
    ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));
    const auto objects=ag::decode_object_scene(map);auto fixture=objects;
    for(auto& actor:fixture.scene.instances) {
        if(actor.type==1001){actor.geometry[0]=0;actor.geometry[1]=300;}
        else if(actor.type==1103||actor.type==1104){actor.geometry[0]=6500;actor.geometry[1]=-1400;}
    }
    ag::HeroAnimationSet clips(assets);
    for(const auto* name:{"swim","swim_idle","swim_idle_in","damage"}) {
        const auto& clip=clips.clip(name);
        check(clip.frame_width()>0&&clip.frame_height()>0,"hazard corpus clip strip resolves with mask");
    }
    check(clips.clip("swim").bounds_y==-67&&clips.clip("swim").bounds_height==40,"corpus swim bounds support surface127 threshold");
    check(clips.clip("swim_idle").bounds_y==-130&&clips.clip("swim_idle").bounds_height==130,"corpus idle has distinct unscaled interaction box");
    check(clips.clip("swim_idle_in").frames==3&&clips.clip("swim_idle_in").duration_ticks==15,"corpus water transition recovered frame and duration");
    std::string reference;
    for(const unsigned hz:{100,30,60,120,144}) {
        ag::LevelSession session(assets,map,fixture,"data/maps/map1-1.map");
        check(session.hero().state().swimming&&session.hero().state().animation=="swim_idle","relocated corpus spawn initializes water mode");
        near(session.state().air,40000,"water session reset initializes air maximum");
        ag::SimulationClock clock;std::uint64_t previous=0;std::string trace;std::set<std::string> seen;
        while(session.hero().state().tick<350) {
            const auto frame=++previous;
            const auto now=frame*1000000000ULL/hz,then=(frame-1)*1000000000ULL/hz;
            auto count=clock.advance(now-then);
            while(count--&&session.hero().state().tick<350) {
                const auto tick=session.hero().state().tick;
                if(tick==40)check(session.damage({-1,{.5f,-.5f}}),"session routes nonlethal damage into shared vitals");
                if(tick==220) {
                    check(session.damage({-10,{}}),"session routes lethal request after prior immunity expires");
                }
                const int direction=tick<25?1:tick<70?0:tick<100?-1:0;
                session.tick(input(direction,tick<120?1:0,false,tick>=80&&tick<140));
                seen.insert(session.hero().state().animation);trace+=session.trace_row();
                if(tick>=220) {
                    check(session.hero().state().death_requested,"lethal water fixture remains in death progression until explicit retry");
                    check(session.state().phase!=ag::SessionPhase::Playing,
                        "lethal fixture requires explicit retry after death completion");
                }
            }
        }
        check(seen.count("swim")&&seen.count("swim_idle_in")&&seen.count("swim_idle"),"water fixture traverses all supported water clip states");
        check(session.hero().state().damage_count==2&&session.state().health==0,"session applies two explicit damage requests once each");
        if(reference.empty())reference=trace;else check(reference==trace,"full water/damage/death-handoff session traces agree across five simulated rates");
        session.reset();check(!session.hero().state().death_requested&&session.hero().state().damage_count==0,"fresh corpus reset clears lethal handoff");
        near(session.state().health,4,"fresh session reset restores health");near(session.state().air,40000,"fresh water session reset restores full air");
    }
    ag::LevelSession normal(assets,map,objects,"data/maps/map1-1.map");
    check(normal.damage({-1,{}}),"normal corpus damage request accepted");
    for(const auto& vertex:normal.hero().quad(normal.camera()).vertices)check(vertex.color[3]==0,"initial damage flash hides alpha");
    normal.tick({});
    check(normal.hero().state().animation=="damage"&&normal.hero().animation().clip().section=="damage", "normal corpus selects decoded damage clip");
    check(normal.hero().animation().fixed_step()==204,"two-frame100ms damage clip quantizes to fixed step204");
    for(unsigned n=1;n<=11;++n) {
        check(normal.hero().state().animation=="damage","damage remains selected through ten nonendpoint playback advances");
        const bool hidden=n<=5||n==11;
        for(const auto& vertex:normal.hero().quad(normal.camera()).vertices)
            check(vertex.color[3]==(hidden?0:255),"damage flash follows six hidden/five visible phase cycle");
        normal.tick({});
    }
    check(normal.hero().state().animation!="damage","damage exits on eleventh playback advance after selection tick");
    // Copy-only fixture: place the health pickup over hero bottom0 and enable
    // bit4. Hazard occurs during movement before object pickup callbacks.
    auto hazard_map=map;hazard_map.header[0]=4;auto health_fixture=objects;
    const auto hero_instance=normal.hero().instance_index();
    const float hx=objects.scene.instances[hero_instance].geometry[0];
    for(auto& actor:health_fixture.scene.instances) {
        if(actor.type==1001){actor.geometry[0]=hx;actor.geometry[1]=0;}
        else if(actor.type==1103||actor.type==1104){actor.geometry[0]=6500;actor.geometry[1]=-1400;}
    }
    const auto health=std::find_if(normal.pickups().begin(),normal.pickups().end(),[](const auto& p){return p.spawn.kind==13;});
    check(health!=normal.pickups().end(),"corpus health pickup present");
    auto& health_actor=health_fixture.scene.instances[health->original_index];
    health_actor.geometry[0]=hx;health_actor.geometry[1]=-60;
    ag::LevelSession ordering(assets,hazard_map,health_fixture,"data/maps/map1-1.map");ordering.tick({});
    check(ordering.hero().state().damage_count==1&&ordering.state().collected==1,"single hazard and health pickup run on same fixture tick");
    near(ordering.state().health,4.75f,"movement quarter-damage precedes health pickup callback");
    // Optional evidence export runs only after all five rate traces agree and
    // the remaining corpus checks pass. Ordinary CTest invocations write none.
    if(!trace_path.empty()) {
        if(std::filesystem::exists(export_path))throw std::runtime_error("Refusing to replace trace export: "+trace_path);
        std::ofstream output(export_path,std::ios::binary);
        if(!output)throw std::runtime_error("Cannot create trace export: "+trace_path);
        output.write(reference.data(),static_cast<std::streamsize>(reference.size()));output.close();
        if(!output)throw std::runtime_error("Cannot complete trace export: "+trace_path);
    }
}
}
int main(int argc,char** argv) {
    try{if(argc>3)throw std::runtime_error("Usage: hero_hazard_tests [asset-root [new-trace-path]]");
        boundaries();swimming();air_and_boost();damage();map_hazard();if(argc>1)corpus(argv[1],argc>2?argv[2]:"");
        std::cout<<"hero hazard checks="<<checks<<" PASS (evidence-derived water/damage/death progression)\n";return 0;}
    catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
