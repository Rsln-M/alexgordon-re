#include "alexgordon/hero.hpp"
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/hero_level.hpp"
#include "alexgordon/scene.hpp"
#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {
std::size_t checks=0;
void check(bool value,const char* why) {++checks;if(!value)throw std::runtime_error(why);}
void near(float actual,float expected,const char* why) {check(std::abs(actual-expected)<.0001f,why);}
std::uint32_t bits(float f) {std::uint32_t n;std::memcpy(&n,&f,4);return n;}
ag::CollisionWorld floor_world() {
    return ag::CollisionWorld(std::vector<ag::CollisionSegment>{{{-10000,0},{10000,0},20000,3,0}});
}
const ag::CollisionBounds normal{-20,-130,40,130};
void step(ag::HeroSimulation& hero,const ag::CollisionWorld& world,ag::HeroInput input={}) {
    hero.movement(input);hero.collide_and_integrate(world,normal);
}
ag::HeroInput trace_input(std::uint64_t tick) {
    ag::HeroInput in;in.direction=tick<400?1:tick<600?-1:tick<1200?0:1;
    in.jump=tick==100 || tick==116 || tick==800;
    in.walk=tick>=1200 && tick<1400;in.crouch=tick>=1400 && tick<1600;
    return in;
}
std::vector<std::uint32_t> trace(int hz) {
    const auto world=floor_world();ag::HeroSimulation hero;ag::SimulationClock clock;
    std::vector<std::uint32_t> states;
    std::uint64_t previous=0;
    for(int frame=1;frame<=hz*20;++frame) {
        const auto now=static_cast<std::uint64_t>(frame)*1000000000ULL/static_cast<unsigned>(hz);
        auto count=clock.advance(now-previous);previous=now;
        while(count--) {
            step(hero,world,trace_input(hero.state().tick));const auto& s=hero.state();
            states.insert(states.end(),{bits(s.position.x),bits(s.position.y),bits(s.velocity.x),bits(s.velocity.y),
                s.ticks_since_floor,s.boost_remaining,static_cast<unsigned>(s.jumping),static_cast<unsigned>(s.double_jump),
                bits(s.angle_degrees)});
        }
    }
    check(hero.state().tick==2000,"20 seconds gives2000 fixed ticks");return states;
}
void unit() {
    const auto world=floor_world();ag::HeroSimulation h;
    step(h,world,{1});near(h.state().velocity.x,1,"first run tick speed1");
    near(h.state().position.y,0,"ground collision removes gravity");
    step(h,world,{1});near(h.state().velocity.x,1.9f,"second run tick1.9");
    step(h,world,{1});near(h.state().velocity.x,2.71f,"third run tick2.71");
    step(h,world,{1});near(h.state().velocity.x,3,"run cap3");near(h.state().position.x,8.61f,"four tick run displacement");
    step(h,world,{-1});near(h.state().velocity.x,-1,"direction reversal resets vx before acceleration");
    step(h,world);near(h.state().velocity.x,0,"direction release resets vx");
    step(h,world,{0,true});near(h.state().velocity.y,-2.4f,"initial jump gravity then subtract3");
    check(h.state().boost_remaining==50 && h.state().animation=="jump_up","initial boost state");
    step(h,world);near(h.state().velocity.y,-3.26f,"jump next tick drag gravity then boost1.7");
    check(h.state().boost_remaining==49,"release retains boost");
    step(h,world);near(h.state().velocity.y,-4,"third jump tick boost49/50");
    for(int i=0;i<10;++i)step(h,world);
    const float before=h.state().velocity.y;
    step(h,world,{1,true});
    near(h.state().velocity.y,static_cast<float>(before*.9+.6)-2-1.3f,"double jump impulse and same tick boost");
    check(h.state().double_jump && h.state().boost_remaining==49,"double jump state");
    near(h.state().angle_degrees,-8,"double jump starts rotation on selection tick");
    step(h,world);near(h.state().angle_degrees,-16,"right-facing roll advances8 degrees each tick");
    step(h,world,{-1});near(h.state().angle_degrees,-8,"facing change reverses roll increment");
    step(h,world,{-1});near(h.state().angle_degrees,0,"left-facing roll advances8 degrees each tick");
    step(h,world,{-1});near(h.state().angle_degrees,8,"roll retains accumulated angle across zero");
    unsigned roll_ticks=0;
    while(h.state().animation=="jump_double" && roll_ticks++<100)step(h,world,{-1});
    check(roll_ticks<100 && h.state().animation=="jump_down","roll exits on descent, independent of clip endpoint");
    near(h.state().angle_degrees,0,"fall transition clears roll angle");
    for(int i=0;i<300;++i)step(h,world);
    near(h.state().position.y,0,"jump lands without floor penetration");
    check(h.state().grounded && !h.state().airborne,"landing recovered");
    near(h.state().angle_degrees,0,"grounded hero remains upright");
    h.reset({});near(h.state().angle_degrees,0,"reset clears roll angle");
    h.reset({});for(int i=0;i<100;++i)step(h,world,{1,false,true});
    near(h.state().velocity.x,1,"walking .1 acceleration and .9 drag approach1, below1.5 cap");
    h.reset({});for(int i=0;i<100;++i)step(h,world,{1,false,false,true});
    near(h.state().velocity.x,.75f,"crouch cap.75");
    const ag::CollisionWorld empty(std::vector<ag::CollisionSegment>{});h.reset({});
    for(int i=0;i<7;++i)step(h,empty);
    check(!h.state().airborne,"six-tick grace checked before increment");
    step(h,empty);check(h.state().airborne,"airborne after seventh missed floor tick");
    for(int i=0;i<300;++i)step(h,empty);
    near(h.state().velocity.y,6,"normal gravity/drag terminal speed6");
    const auto reference=trace(100);
    for(const int hz:{30,60,120,144})check(trace(hz)==reference,"bit-identical state at every tick across rendering rates");
    ag::SimulationClock clock;check(clock.advance(9999999)==0,"subtick retained");
    check(clock.advance(1)==1 && clock.remainder()==0,"exact tick boundary");
    check(clock.advance(std::numeric_limits<std::uint64_t>::max())==1844674407370ULL,"large delta no accumulator overflow");
    bool rejected=false;try{h.movement({2});}catch(const std::runtime_error&){rejected=true;}
    check(rejected,"invalid input rejected");
}
void corpus(const std::string& root) {
    ag::AssetSource source(root);const auto map=ag::read_map(source.read("data/maps/map1-1.map"));
    const auto wrf=ag::read_wrf(source.read("data/maps/map1-1.wrf"));const ag::CollisionWorld world(wrf);
    std::size_t index=map.instances.size();
    for(std::size_t i=0;i<map.instances.size();++i)
        if(map.prototypes.at(map.instances[i].field).field==1001) {check(index==map.instances.size(),"unique hero");index=i;}
    const auto spawn=ag::decode_hero_instance(map,index);
    near(spawn.geometry[0],-5831,"map1-1 spawn x");near(spawn.geometry[1],-57,"map1-1 spawn y");
    ag::HeroAnimationSet animations(source);ag::HeroAnimationPlayer player;player.select(animations.clip("stand"));
    ag::HeroSimulation hero({spawn.geometry[0],spawn.geometry[1]});
    for(int i=0;i<120;++i) {
        player.tick();hero.movement({});player.select(animations.clip(hero.state().animation));const auto& c=player.clip();
        hero.collide_and_integrate(world,{static_cast<float>(c.bounds_x),static_cast<float>(c.bounds_y),
            static_cast<float>(c.bounds_width),static_cast<float>(c.bounds_height)});
    }
    near(hero.state().position.x,-5831,"map1-1 static settle x");near(hero.state().position.y,-33,"map1-1 static settle y");
    ag::HeroLevel level(source,map,ag::decode_scene(map),"data/maps/map1-1.map");
    const auto objects=ag::decode_object_scene(map);
    ag::HeroLevel with_definitions(source,map,objects.scene,"data/maps/map1-1.map");
    check(with_definitions.instance_index()==level.instance_index(),"B5b reuses original hero identity");
    unsigned roll_ticks=0;bool fell_after_roll=false;
    for(unsigned tick=0;tick<200;++tick) {
        level.tick(ag::demonstration_input(tick));const auto& state=level.state();
        with_definitions.tick(ag::demonstration_input(tick));
        check(with_definitions.trace_row()==level.trace_row(),"B5b definitions preserve B4 tick/animation state");
        if(state.animation=="jump_double") {
            ++roll_ticks;
            near(state.angle_degrees,-8.f*roll_ticks,"real-map roll angle advances independently of one-frame clip");
            check(level.animation().frame()==0,"real jump_double is a single frame");
            const ag::Camera camera(state.position.x,state.position.y-65);
            const auto quad=level.quad(camera);
            double cx=0,cy=0;for(const auto& v:quad.vertices){cx+=v.x/4.;cy+=v.y/4.;}
            check(std::abs(cx-400)<1e-4 && std::abs(cy-300)<1e-4,"HeroLevel sends rotated centered quad to renderer");
            if(roll_ticks==1)check(quad.vertices[1].y>quad.vertices[0].y,"first right-facing roll tick visibly rotates clockwise");
        } else if(roll_ticks && !fell_after_roll) {
            check(state.animation=="jump_down","real-map roll transitions to fall");
            near(state.angle_degrees,0,"real-map fall clears rotation");fell_after_roll=true;
        }
    }
    check(roll_ticks==36 && fell_after_roll,"real-map demo retains existing36-tick roll interval");
    level.reset();near(level.state().angle_degrees,0,"HeroLevel reset clears rotation");
    with_definitions.reset();check(with_definitions.trace_row()==level.trace_row(),"B5b definition reset preserves B4 state");
    // Every proper prefix of actual hero body must reject its bounded reads.
    for(std::size_t n=0;n<30;++n) {
        auto truncated=map;truncated.instances[index].size=static_cast<std::uint32_t>(6+n);
        bool rejected=false;try{ag::decode_hero_instance(truncated,index);}catch(const std::runtime_error&){rejected=true;}
        check(rejected,"truncated hero common header rejected");
    }
    // M5.3: ice boots protection cancels ice slipperiness (0x4131d0).
    const ag::CollisionWorld ice_world(std::vector<ag::CollisionSegment>{{{0,100},{400,100},400.f,7,0}});
    ag::HeroSimulation slippery,protected_hero;
    ag::HeroVitals v1,v2;
    slippery.reset({100,100},0);protected_hero.reset({100,100},0);
    const ag::CollisionBounds hb{-20,-130,40,130};
    // Settle 1 idle tick onto ice floor so s.ice == true before pressing Right.
    slippery.movement({}, {0,hb,hb,false,false,hb,false},v1);slippery.collide_and_integrate(ice_world,hb);
    protected_hero.movement({}, {0,hb,hb,false,true,hb,false},v2);protected_hero.collide_and_integrate(ice_world,hb);
    ag::HeroInput right;right.direction=1;
    for(int t=0;t<5;++t) {
        slippery.movement(right,{0,hb,hb,false,false,hb,false},v1);slippery.collide_and_integrate(ice_world,hb);
        protected_hero.movement(right,{0,hb,hb,false,true,hb,false},v2);protected_hero.collide_and_integrate(ice_world,hb);
    }
    check(slippery.state().ice&&protected_hero.state().ice,"both heroes detect ice surface");
    check(protected_hero.state().velocity.x>slippery.state().velocity.x*4.0f,
          "boots protection cancels ice slipperiness for full acceleration (0x4131d0)");
}
}
int main(int argc,char** argv) {
    try {unit();if(argc>1)corpus(argv[1]);std::cout<<"hero checks="<<checks<<" PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
