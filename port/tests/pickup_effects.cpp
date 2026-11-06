#include "alexgordon/pickup_effects.hpp"
#include "alexgordon/player_flow.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace {
unsigned checks=0;
void check(bool value,const char* why){++checks;if(!value)throw std::runtime_error(why);}
ag::HeroAnimationClip clip() {
    ag::HeroAnimationClip c;c.frames=10;c.duration_ticks=100;c.sprite_x=-32;c.sprite_y=-32;
    auto im=std::make_shared<ag::Image>();im->width=64;im->height=640;im->rgba.resize(64*640*4,255);c.image=im;return c;
}
std::string flight_trace(unsigned hz) {
    ag::PickupEffects effects;auto c=clip();
    for(auto kind:{0,1,12,13,18})effects.spawn(kind,c,3,{600,400});
    ag::SimulationClock clock;unsigned ticks=0;std::ostringstream out;
    for(std::uint64_t frame=1;ticks<2000;++frame) {
        const auto previous=(frame-1)*1000000000ULL/hz,now=frame*1000000000ULL/hz;
        auto count=clock.advance(now-previous);
        while(count--&&ticks<2000){effects.tick();++ticks;
            out<<ticks<<':'<<effects.flights().size();
            for(const auto& f:effects.flights())out<<':'<<std::hexfloat<<f.position.x<<','<<f.position.y<<','<<f.angle<<','<<f.speed<<','<<f.fixed_position;
            for(const auto& p:effects.arrivals())out<<":p"<<p.kind<<','<<p.age_ms<<','<<p.lifetime_ms<<','<<p.x<<','<<p.y<<','<<p.vx<<','<<p.vy;
            out<<'\n';}
    }
    check(effects.flights().empty()&&effects.arrivals().empty(),"all five supported effects and arrival bursts eventually retire");return out.str();
}
void unit() {
    auto c=clip();ag::PickupEffectTargets targets;targets.score={100,0};ag::PickupEffects effects(targets);
    effects.spawn(0,c,2,{0,0});
    const auto initial=effects.quads();check(initial.size()==1,"collected sprite immediately visible");
    check(initial[0].vertices[0].x==-32&&initial[0].vertices[0].y==-32,"original sprite offset in logical screen coordinates");
    check(std::abs(initial[0].vertices[0].v-.2f)<1e-6,"collection begins on captured strip frame");
    effects.tick();check(effects.flights()[0].position.x==.5&&effects.flights()[0].speed==.5f,"first update accelerates by original .5 pixel per tick");
    effects.tick();check(effects.flights()[0].position.x==1.5,"next update integrates accelerated speed");
    for(int n=0;n<100;++n)effects.tick();
    check(effects.flights().empty(),"coin retires at target");
    effects.reset();effects.spawn(0,c,0,{100,0});effects.tick();check(effects.flights().empty(),"already at target retires without division by zero");
    check(effects.arrivals().size()==5,"arrival emits one glow and two of each spark kind");
    check(effects.arrivals()[0].lifetime_ms==150&&effects.arrivals()[0].age_ms==0,"glow starts at150ms lifetime and age zero");
    for(const auto& p:effects.arrivals())if(p.kind) {
        check(p.lifetime_ms>=250&&p.lifetime_ms<400,"spark lifetime is250 plus bounded random variance");
        check(std::hypot(p.x-100,p.y)<=24.001&&std::hypot(p.vx,p.vy)<=1.501,"spark position/velocity bounded by recovered radial extents");
    }
    for(unsigned n=0;n<40;++n)effects.tick();
    check(effects.arrivals().empty(),"arrival bursts retire after bounded lifetime");
    effects.spawn(13,c,0,{600,400});effects.tick();
    check(effects.flights()[0].slow&&effects.flights()[0].speed==.05f,"health uses slow homing mode");
    check(effects.flights()[0].elapsed_ms==10,"effect uses fixed10ms timer");
    for(int i=0;i<105;++i)effects.spawn(0,c,0,{double(i),50});
    check(effects.flights().size()==100&&effects.flights().front().position.x==5,"bounded100-slot pool evicts oldest");
    effects.reset();check(effects.quads().empty(),"fresh reset clears all effects");
    bool rejected=false;try{effects.spawn(99,c,0,{0,0});}catch(const std::runtime_error&){rejected=true;}check(rejected,"unknown kind rejected");
    rejected=false;try{effects.spawn(0,c,0,{std::numeric_limits<double>::quiet_NaN(),0});}catch(const std::runtime_error&){rejected=true;}check(rejected,"nonfinite position rejected");
    rejected=false;try{effects.spawn(0,c,10,{0,0});}catch(const std::runtime_error&){rejected=true;}check(rejected,"strip frame outside clip rejected");
    const auto baseline=flight_trace(100);
    for(unsigned hz:{30,60,120,144})check(flight_trace(hz)==baseline,"effect traces match across simulated rendering rates");
}
void corpus(const char* root) {
    ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));auto objects=ag::decode_object_scene(map);
    const auto hero=std::find_if(objects.scene.instances.begin(),objects.scene.instances.end(),[](const auto& i){return i.type==1001;});
    for(auto& i:objects.scene.instances)if(i.type==1103){i.geometry[0]=hero->geometry[0];i.geometry[1]=hero->geometry[1]-60;}
    ag::LevelSession a(assets,map,objects,"data/maps/map1-1.map"),b(assets,map,objects,"data/maps/map1-1.map");
    const auto targets=ag::read_pickup_effect_targets(ag::read_ini(assets.read("data/game_menu.ini")));
    check(targets.score.x==45&&targets.star.x==430&&targets.life.x==75&&targets.health.x==75,"fresh callback plus context adjustment binds original HUD target fields");
    ag::PickupEffects effects(assets,targets);
    unsigned collected=0;
    for(int n=0;n<3;++n) {
        const auto contact_view=a.camera();a.tick({});b.tick({});effects.collect(a,contact_view);effects.tick();
        collected+=a.events().size();check(a.trace_row()==b.trace_row(),"presentation leaves numeric session/RNG state unchanged");
    }
    check(collected==181&&a.state().collected==181&&a.state().stars==3&&a.state().health==5,"all rewards still applied once");
    check(!effects.quads().empty()&&effects.quads().size()<=100,"external masked strips remain visible after source deletion");
    const auto position=effects.flights()[0].position;const auto frame=effects.flights()[0].fixed_position;
    const auto frozen=effects.quads();
    ag::PlayerFlow flow;flow.dispatch(ag::FlowAction::Start);flow.ticks(0,true);flow.dispatch(ag::FlowAction::Pause);
    check(flow.ticks(2000000000ULL,true)==0,"pause yields no simulation/effect updates");
    check(effects.flights()[0].position.x==position.x&&effects.flights()[0].fixed_position==frame&&effects.quads().size()==frozen.size(),"redraw/pause preserves effect phase");
    const auto world=a.camera();ag::Camera moved(world.center_x()+500,world.center_y()+200);
    a.quads(moved);check(effects.flights()[0].position.x==position.x,"camera scrolling leaves screen-space flights anchored");
    for(unsigned tick=0;tick<2500;++tick){effects.tick();a.tick({});effects.collect(a,a.camera());}
    check(effects.flights().empty()&&effects.arrivals().empty()&&a.state().collected==181,"collection effects finish without reward repetition");
    auto c=clip();effects.spawn(0,c,0,targets.score);effects.tick();effects.tick();
    const auto burst=effects.quads();check(!burst.empty(),"original arrival images render after captured sprite arrives");
    for(const auto& q:burst)check(q.additive&&q.image,"arrival particles use additive external textures");
    a.reset();effects.reset();check(effects.flights().empty()&&a.state().collected==0,"fresh reset restores actors and removes old flights");
}
}
int main(int argc,char** argv){try{unit();if(argc>1)corpus(argv[1]);std::cout<<"pickup effects "<<checks<<" checks PASS\n";return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
