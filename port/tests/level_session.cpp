#include "alexgordon/level_session.hpp"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <algorithm>
#include <cfenv>
#include <cmath>
#include <set>

namespace {
std::size_t checks=0;
void check(bool value,const char* why) {++checks;if(!value)throw std::runtime_error(why);}
void numeric() {
    ag::LevelSessionState state;
    check(state.health==4 && state.maximum_health==5,"new normal session health4/max5");
    ag::PickupDefinition small,big,health,star;
    small.kind=0;small.score=10;big.kind=1;big.score=50;health.kind=13;star.kind=18;
    ag::apply_pickup(state,small,0);ag::apply_pickup(state,big,0);
    check(state.score==60 && state.collected==2,"small10 and big50, each increments count");
    check(state.health==4 && state.stars==0,"ordinary coins do not heal or count stars");
    ag::apply_pickup(state,health,0);
    check(state.health==5 && state.collected==3 && state.score==60,"armor definition adds1 health and no score");
    ag::apply_pickup(state,health,0);check(state.health==5,"health clamps at maximum5");
    state.health=3.5f;ag::apply_pickup(state,health,0);check(state.health==4.5f,"health is floating point");
    for(unsigned i=0;i<3;++i)ag::apply_pickup(state,star,static_cast<std::uint16_t>(i));
    check(state.stars==3 && state.star_bits==7 && state.score==60,"three static star identities stored");
    ag::apply_pickup(state,star,32);
    check(state.stars==4 && state.star_bits==7,"original dword shift uses low5 identity bits");
    state.score=std::numeric_limits<std::uint32_t>::max()-5;
    ag::apply_pickup(state,small,0);check(state.score==4,"score retains defined32-bit wrapping");
    state.health=std::numeric_limits<float>::quiet_NaN();
    const auto count=state.collected;bool rejected=false;
    try{ag::apply_pickup(state,health,0);}catch(const std::runtime_error&){rejected=true;}
    check(rejected && state.collected==count,"invalid portable state rejected before mutation");
}
ag::ObjectScene relocated(const ag::ObjectScene& source) {
    auto out=source;const auto hero=std::find_if(out.scene.instances.begin(),out.scene.instances.end(),[](const auto& i){return i.type==1001;});
    for(auto& i:out.scene.instances)if(i.type==1103) {i.geometry[0]=hero->geometry[0];i.geometry[1]=hero->geometry[1]-60;}
    return out;
}
void corpus(const char* root) {
    ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));
    const auto objects=ag::decode_object_scene(map);const auto fixture=relocated(objects);
    ag::LevelSession session(assets,map,fixture,"data/maps/map1-1.map");
    check(session.pickups().size()==181 && session.registration_order().size()==182,"all relocated pickups registered once across cells");
    const auto& hero=session.hero();std::set<std::size_t> collected;
    for(const auto expected:{64U,128U,181U}) {
        session.tick({});check(session.state().collected==expected,"hero queue admits64 before sorting, remaining pickups later ticks");
        for(const auto& event:session.events())check(collected.insert(event.original_index).second,"each source identity collected once");
    }
    check(collected.size()==181 && session.state().score==2930,"all definition score effects applied once");
    check(session.state().health==5 && session.state().stars==3 && session.state().star_bits==7,"health clamp and three identity bits integrated");
    check(session.registration_order()==std::vector<std::size_t>{hero.instance_index()},"disabled actors removed from registration");
    check(session.quads(session.camera()).size()==1,"collected pickups disappear, sole hero remains");
    session.tick({},ag::Camera(0,0));session.tick({},session.camera());
    check(session.state().collected==181 && session.registration_order().size()==1,"viewport leave/reentry does not respawn collected actors");
    for(int n=0;n<10;++n)session.tick({});
    check(session.state().collected==181 && session.events().empty(),"continued contact cannot collect tombstones again");
    session.reset();check(session.state().collected==0 && session.state().health==4,"fresh-session reset restores counters/health");
    check(session.quads(session.camera()).size()==182,"fresh session restores pickup presentation");
    session.tick({});check(session.state().collected==64,"fresh session permits collection again");
    // Grid discovery order is spatial, not global source order.
    auto spatial=objects;std::vector<std::size_t> ids;
    for(auto& i:spatial.scene.instances)if(i.type==1103) {ids.push_back(i.original_index);i.geometry[0]=6000;i.geometry[1]=1000;}
    const auto spawn=fixture.scene.instances[hero.instance_index()].position().value();
    spatial.scene.instances[ids[0]].geometry[0]=spawn[0]+300;spatial.scene.instances[ids[0]].geometry[1]=spawn[1]-90;
    spatial.scene.instances[ids[1]].geometry[0]=spawn[0]-300;spatial.scene.instances[ids[1]].geometry[1]=spawn[1]-90;
    ag::LevelSession ordered(assets,map,spatial,"data/maps/map1-1.map");
    check(ordered.registration_order()==std::vector<std::size_t>{hero.instance_index(),ids[1],ids[0]},"y/x cells override global source order with per-cell dedup");
    ordered.tick({});check(ordered.state().collected==0,"visible nonoverlapping pickup does not collect");
    check(ordered.pickups()[0].active && ordered.pickups()[0].animation.fixed_position()==102,"visible pickup advances fixed-point animation");
    check(!ordered.pickups()[2].registered && !ordered.pickups()[2].active && ordered.pickups()[2].animation.frame()==0,"offscreen pickup unregistered and animation frozen");
    const auto near_view=ordered.camera();const auto phase=ordered.pickups()[0].animation.fixed_position();
    ordered.tick({},ag::Camera(0,0));
    check(ordered.pickups()[0].registered && !ordered.pickups()[0].active,"previously active actor retained for first offscreen viewport update");
    check(ordered.pickups()[0].animation.fixed_position()==phase,"offscreen animation freezes");
    ordered.tick({},ag::Camera(0,0));check(!ordered.pickups()[0].registered,"inactive offscreen actor removed next viewport update");
    ordered.tick({},near_view);
    check(ordered.pickups()[0].registered && ordered.pickups()[0].active &&
        ordered.pickups()[0].animation.fixed_position()==phase+102,"reentry registers and resumes phase without animation reset");
    check(ordered.registration_order()==std::vector<std::size_t>{hero.instance_index(),ids[1],ids[0]},"reentry appends in visible-cell order");
    auto row_order=spatial;
    row_order.scene.instances[ids[0]].geometry[0]=spawn[0]-300;
    row_order.scene.instances[ids[0]].geometry[1]=spawn[1]-90+200;
    row_order.scene.instances[ids[1]].geometry[0]=spawn[0]+300;
    row_order.scene.instances[ids[1]].geometry[1]=spawn[1]-90-200;
    ag::LevelSession rows(assets,map,row_order,"data/maps/map1-1.map");
    check(rows.registration_order()==std::vector<std::size_t>{hero.instance_index(),ids[1],ids[0]},"y-major cells precede x-major order and source order");
    // Strict activity edge uses authored64-wide box, not collision44 box.
    auto edge=spatial;auto& first=edge.scene.instances[ids[0]];
    first.geometry[0]=spawn[0]+400-first.geometry[2];first.geometry[1]=spawn[1]-90;
    ag::LevelSession touching(assets,map,edge,"data/maps/map1-1.map");touching.tick({});
    check(!touching.pickups()[0].active && touching.pickups()[0].animation.fixed_position()==0,"authored bounds exactly touch viewport: inactive");
    first.geometry[0]-=.5f;
    ag::LevelSession sliver(assets,map,edge,"data/maps/map1-1.map");sliver.tick({});
    check(sliver.pickups()[0].active,"half-pixel authored sliver activates before smaller collision bounds enter");
    const auto touching_x=spawn[0]+400-first.geometry[2];
    first.geometry[0]=std::nextafter(touching_x,-std::numeric_limits<float>::infinity());
    ag::LevelSession inside(assets,map,edge,"data/maps/map1-1.map");inside.tick({},ag::Camera(spawn[0],spawn[1]-90));
    check(inside.pickups()[0].active,"nextafter inside strict viewport edge activates");
    first.geometry[0]=std::nextafter(touching_x,std::numeric_limits<float>::infinity());
    ag::LevelSession outside(assets,map,edge,"data/maps/map1-1.map");outside.tick({},ag::Camera(spawn[0],spawn[1]-90));
    check(!outside.pickups()[0].active,"nextafter outside strict viewport edge remains inactive");
    // Review regression: viewport integer conversion is explicit nearest/even,
    // independent of host fenv; use an exact half center at a cell boundary.
    auto rounding=spatial;rounding.scene.instances[hero.instance_index()].geometry[0]=-5872.5f;
    rounding.scene.instances[ids[0]].geometry[0]=-5440;
    const auto prior_rounding=std::fegetround();
    ag::LevelSession nearest(assets,map,rounding,"data/maps/map1-1.map");
    std::fesetround(FE_DOWNWARD);
    ag::LevelSession downward(assets,map,rounding,"data/maps/map1-1.map");
    std::fesetround(prior_rounding);
    check(std::find(nearest.registration_order().begin(),nearest.registration_order().end(),ids[0])!=nearest.registration_order().end(),
        "negative half-even center includes exact rightmost viewport cell");
    check(nearest.registration_order()==downward.registration_order(),"nearest/even grid center independent of host rounding mode");
    // Real-map session traces include every actor's phase/lifecycle and callback
    // order. Compare tick-by-tick under five simulated render schedules.
    std::string reference;
    for(const unsigned hz:{100,30,60,120,144}) {
        ag::LevelSession real(assets,map,objects,"data/maps/map1-1.map");ag::SimulationClock clock;
        std::string trace;std::uint64_t previous=0;
        for(std::uint64_t frame=1;real.hero().state().tick<1000;++frame) {
            const auto now=frame*1000000000ULL/hz;auto count=clock.advance(now-previous);previous=now;
            while(count-- && real.hero().state().tick<1000) {
                real.tick(ag::demonstration_input(real.hero().state().tick));trace+=real.trace_row();
            }
        }
        check(real.state().collected>0,"real demonstration path collects pickups");
        if(reference.empty())reference=trace;else check(trace==reference,"hero/object/session per-tick trace agrees at all schedules");
    }
    auto wave_map=map;wave_map.header[5]=1;wave_map.header[4]=8;
    ag::LevelSession wave(assets,wave_map,objects,"data/maps/map1-1.map");
    check(wave.wave_spawn_count()==1&&!wave.pickups().front().enabled,"special pickup-spawn map mode accepted and starts disabled");
    check(wave.wave_lifetime_ticks()==800U,"M5.3 wave lifetime uses header[4]*100 ticks (8.0s at 100 Hz, 0x410590/0x45cf90)");
    // M5.3: timed powerup pickup durations (0x47dc60) and boots protection helper (0x47e660).
    ag::LevelSessionState pstate;
    ag::PickupDefinition pdef;
    pdef.kind=14;ag::apply_pickup(pstate,pdef,0);check(pstate.freeze_ms==10000U,"freeze sets 10000 ms timer");
    pdef.kind=15;ag::apply_pickup(pstate,pdef,0);check(pstate.sleep_ms==10000U,"sleep sets 10000 ms timer");
    pdef.kind=16;ag::apply_pickup(pstate,pdef,0);check(pstate.lava_boots_ms==15000U&&pstate.has_boots_protection(),"lava_boots sets 15000 ms protection");
    pstate.lava_boots_ms=0;pdef.kind=17;ag::apply_pickup(pstate,pdef,0);check(pstate.ice_boots_ms==15000U&&pstate.has_boots_protection(),"ice_boots sets 15000 ms protection");
    // M5.3: bonus level timeout & death star penalty (0x47b9b0) without losing a life (0x4126b0).
    auto bonus_map=map;bonus_map.header[1]=1;bonus_map.header[2]=1;bonus_map.header[3]=0; // 1 second bonus
    ag::LevelSession bonus_timeout(assets,bonus_map,objects,"data/maps/map1-1.map");
    check(bonus_timeout.bonus_duration_ticks()==100U&&bonus_timeout.max_pickup_score()>0,"bonus 16-bit duration and max score decoded");
    for(unsigned t=0;t<105U&&bonus_timeout.state().phase==ag::SessionPhase::Playing;++t)bonus_timeout.tick({});
    check(bonus_timeout.state().phase==ag::SessionPhase::Completed&&
          bonus_timeout.state().bonus_end_reason==ag::BonusEndReason::Timeout&&
          bonus_timeout.state().lives==3,"bonus timeout finishes with Timeout reason and preserves lives");
    ag::LevelSession bonus_death(assets,bonus_map,objects,"data/maps/map1-1.map");
    bonus_death.damage({-100.0f,{},1001,0,false});
    for(unsigned t=0;t<150U&&bonus_death.state().phase!=ag::SessionPhase::Completed;++t)bonus_death.tick({});
    check(bonus_death.state().phase==ag::SessionPhase::Completed&&
          bonus_death.state().bonus_end_reason==ag::BonusEndReason::Died&&
          bonus_death.state().lives==3,"bonus death finishes with Died reason and does not subtract a life");
}
}
int main(int argc,char** argv) {
    try{numeric();if(argc>1)corpus(argv[1]);std::cout<<checks<<" session checks PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
