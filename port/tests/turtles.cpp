#include "alexgordon/level_session.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <fstream>
#include <set>
#include <sstream>
#include <limits>

namespace {
unsigned checks=0;
void check(bool value,const char* why){++checks;if(!value)throw std::runtime_error(why);}
ag::IniFile ini(const std::string& s){return ag::read_ini({s.begin(),s.end()});}
void numeric() {
    const auto p=ag::read_turtle_parameters(ini("[param]\naccel=1\nmax_velocity=.7\ndamp=.9\ngravity=.5\nidle_damp=.5\n"));
    check(p.accel==1 && p.maximum_velocity==.7f && p.damp==.9f && p.gravity==.5f && p.idle_damp==.5f,"turtle numeric preset");
    for(const auto& text:{"accel=nan","gravity=1x","damp=1.01","max_velocity=-1","watch_dist=10","throw_rapid=1"}) {
        bool rejected=false;try{ag::read_turtle_parameters(ini(std::string("[param]\n")+text));}catch(const std::runtime_error&){rejected=true;}
        check(rejected,"malformed/unsupported turtle preset rejected");
    }
    std::uint32_t rng=1;
    check(ag::turtle_idle(rng)==0 && rng==2745024,"first original-form LCG draw selects idle0");
    const ag::CollisionWorld floor(std::vector<ag::CollisionSegment>{{{-100,0},{100,0},0,1,0}});
    const auto h=floor.sweep_line({-17,-72},{17,-72},{0,222});
    check(h && h->normal.y==-1 && std::abs(h->time-72.f/222)<1e-7f,"reset swept horizontal line hits floor");
    const auto point=floor.sweep_line({0,-1},{0,-1},{0,72});
    check(point && point->time==1.f/72,"positive-time downward point cast");
    check(!floor.sweep_line({0,1},{0,1},{0,72}),"point below floor misses downward cast");
    const ag::CollisionWorld one_way(std::vector<ag::CollisionSegment>{{{-100,0},{100,0},0,0,0}});
    check(one_way.sweep_line({0,-1},{0,-1},{0,72}).has_value(),"downward floor probe admits one-sided segment");
    check(!one_way.sweep_line({0,-1},{0,-1},{0,72},0x60,true),"leading-edge solid-only probe excludes one-sided segment");
    check(!one_way.sweep_line({0,1},{0,1},{0,-72}),"upward probe excludes one-sided segment");
    const auto support=floor.sweep_line({0,0},{1,1},{0,72});
    check(support && support->time==0 && support->normal.y==-1,"unit diagonal admits zero-time current floor support");
    const ag::CollisionBounds b{-17,-72,34,72};
    check(!ag::turtle_blocked(floor,{0,0},b,1,.7f),"flat current/ahead support allows right patrol");
    check(!ag::turtle_blocked(floor,{0,0},b,-1,.7f),"flat current/ahead support allows left patrol");
    const ag::CollisionWorld edge(std::vector<ag::CollisionSegment>{{{-100,0},{5,0},0,1,0}});
    check(ag::turtle_blocked(edge,{0,0},b,1,.7f),"missing ahead support turns at right edge");
    check(!ag::turtle_blocked(edge,{0,0},b,-1,.7f),"opposite side of edge remains supported");
    const ag::CollisionWorld wall(std::vector<ag::CollisionSegment>{
        {{-100,0},{100,0},0,1,0},{{17.5f,0},{17.5f,-100},0,1,0}});
    check(ag::turtle_blocked(wall,{0,0},b,1,.7f),"leading edge detects nearby wall");
    const ag::CollisionWorld step(std::vector<ag::CollisionSegment>{
        {{-100,0},{5,0},0,1,0},{{5,10},{100,10},0,1,0}});
    check(ag::turtle_blocked(step,{0,0},b,1,.7f),"different floor fractions turn at a step");
    const ag::CollisionWorld disabled(std::vector<ag::CollisionSegment>{{{-100,0},{100,0},0,0x11,0}});
    check(!disabled.sweep_line({0,-1},{1,0},{0,72}),"disabled WRF excluded");
    for(const auto& text:{"[move]\nname=x\nframes=7\ntime=0\nbbxs=34\nbbys=72\n",
            "[move]\nname=x\nframes=7x\ntime=700\n", "[move]\nname=x\nframes=7\ntime=700\nbbxs=-1\nbbys=72\n",
            "[move]\nframes=7\ntime=700\nbbxs=34\nbbys=72\n", "[move]\nname=x\nframes=70000\ntime=700\n"}) {
        bool rejected=false;try{ag::read_turtle_clip(ini(text),"move");}catch(const std::runtime_error&){rejected=true;}
        check(rejected,"malformed/truncated turtle clip rejected");
    }
}
void simulation(const ag::TurtleDefinitions& defs) {
    const ag::CollisionWorld flat(std::vector<ag::CollisionSegment>{{{-10000,0},{10000,0},0,1,0}});
    std::uint32_t rng=1;ag::TurtleSimulation t;
    const ag::TurtleSpawn spawn{0,{0,-80},100,0,2000,false};
    const auto tick=[&]{t.movement(defs,flat,rng);t.collide_and_integrate(flat);};
    t.reset(spawn,defs,flat,rng);
    check(t.state().position.y==0 && t.state().left==0 && t.state().right==100 && t.state().direction==1,"150-unit reset snap and positive endpoints");
    for(int n=0;n<200;++n)tick();
    check(t.state().phase==ag::TurtlePhase::Idle && t.state().timer_ms==2000 && t.state().position.x==0,"strict timer retains idle at2000ms");
    tick();
    check(t.state().phase==ag::TurtlePhase::Move && t.state().position.x==0 && t.animation().frame()==0,"2010ms selects move; no movement branch until next tick");
    tick();check(t.state().velocity.x==.7f && t.state().position.x==.7f && t.state().position.y==0,"accel1 clamps to speed.7; gravity canceled on floor");
    for(int n=0;n<142;++n)tick();
    check(t.state().phase==ag::TurtlePhase::Move && t.state().position.x>100,"strict endpoint permits one integration overshoot");
    const auto turns=t.state().turns;tick();
    check(t.state().turns==turns+1 && t.state().direction==-1 && t.state().timer_ms==0 && t.state().phase==ag::TurtlePhase::Idle,"endpoint turns once and restarts idle timer");
    const float vx=t.state().velocity.x;tick();
    check(t.state().velocity.x==vx*.5f,"turn coasts, subsequent idle applies.5 damping");
    ag::TurtleSpawn negative=spawn;negative.distance=-100;t.reset(negative,defs,flat,rng);
    check(t.state().left==-100 && t.state().right==0 && t.state().direction==-1,"negative signed patrol");
    for(int n=0;n<202;++n)tick();
    check(t.state().velocity.x==-.7f && t.state().position.x==-.7f,"negative patrol moves left");
    negative.mirrored=true;t.reset(negative,defs,flat,rng);
    check(t.state().direction==1 && !t.state().target_right,"authored mirror reverses initial facing and target selector");
    auto delay=spawn;delay.initial_delay_ms=30;t.reset(delay,defs,flat,rng);
    for(int n=0;n<3;++n)tick();
    check(t.state().phase==ag::TurtlePhase::Idle,"initial delay inclusive boundary");
    tick();check(t.state().phase==ag::TurtlePhase::Move && !t.state().initial_delay,"initial delay overrides ordinary2000ms only once");
    auto stationary=spawn;stationary.distance=0;t.reset(stationary,defs,flat,rng);
    for(int n=0;n<1000;++n)tick();
    check(t.state().position.x==0 && t.state().phase==ag::TurtlePhase::Idle,"zero distance remains idle");
    const auto& idle=defs.idle(0);ag::HeroAnimationPlayer a;a.select(idle);
    for(int n=0;n<70;++n)a.tick();
    check(a.cycles()==0 && a.fixed_step()==102,"fixed truncation retains first idle cycle through tick70");
    a.tick();check(a.cycles()==1,"seven-frame idle wraps on tick71");
    a.select(defs.move(),true,false,true);check(a.fixed_step()==219,"move15-frame700ms fixed step219");
}
ag::Camera turtle_camera(const ag::TurtleSpawn& s){return ag::Camera(s.position.x,s.position.y-90);}
void corpus(const char* root,const char* trace_path) {
    ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));
    const auto objects=ag::decode_object_scene(map);const auto spawns=ag::decode_turtle_spawns(objects);
    const ag::TurtleDefinitions defs(assets);
    const ag::CollisionWorld world(ag::read_wrf(assets.read("data/maps/map1-1.wrf")));
    check(spawns.size()==5,"five turtle instances");
    const std::array<std::size_t,5> ids{73,162,361,412,730};
    const std::array<int,5> distances{-200,-100,-100,-200,100};
    const std::array<float,5> floors{-81,-513,63,-561,-273};
    simulation(defs);
    for(const auto* c:{&defs.idle(0),&defs.idle(1),&defs.idle(2),&defs.move()}) {
        bool transparent=false,opaque=false;
        for(std::size_t n=3;n<c->image->rgba.size();n+=4){transparent|=c->image->rgba[n]==0;opaque|=c->image->rgba[n]==255;}
        check(transparent && opaque,"turtle image mask includes transparent and opaque pixels");
    }
    for(std::size_t i=0;i<spawns.size();++i) {
        const auto& spawn=spawns[i];check(spawn.original_index==ids[i] && spawn.distance==distances[i] && spawn.idle_ms==2000 && spawn.initial_delay_ms==0,"authored identities/distances/timers");
        std::uint32_t rng=1;ag::TurtleSimulation turtle;turtle.reset(spawn,defs,world,rng);
        const auto initial=turtle.state().position;
        check(initial.y==floors[i],"authored downward reset snap numeric floor");
        bool moved=false;std::set<std::string> clips;
        for(int n=0;n<2000;++n){turtle.movement(defs,world,rng);turtle.collide_and_integrate(world);
            const auto& s=turtle.state();moved|=s.position.x!=initial.x;clips.insert(turtle.animation().clip().section);
            check(s.position.y==initial.y && std::abs(s.velocity.x)<=.7f,"real terrain maintains floor and speed cap");
        }
        std::cout<<"turtle "<<spawn.original_index<<" distance "<<spawn.distance<<" initial "<<initial.x<<','<<initial.y
            <<" final "<<turtle.state().position.x<<','<<turtle.state().position.y<<" turns "<<turtle.state().turns<<'\n';
        check(moved && turtle.state().turns>=2 && clips.count("move") && clips.size()>1,"every authored turtle patrols/turns/animates");
        const auto& c=defs.move();check(c.frame_width()>0 && c.frame_height()>0 && c.image->rgba.size()>0,"real strip/image decodes");
        const auto q=ag::make_hero_quad(c,0,initial.x,initial.y,false,turtle_camera(spawn));
        const auto mirrored=ag::make_hero_quad(c,0,initial.x,initial.y,true,turtle_camera(spawn));
        check(q.vertices[0].u==0 && mirrored.vertices[0].u==1,"authored turtle facing mirrors UVs");
    }
    auto bad=objects;
    for(const auto id:{54,145}) {
        bad=objects;auto& tags=bad.scene.instances[ids[0]].tags;
        const auto t=std::find_if(tags.begin(),tags.end(),[&](const auto& v){return v.id==id;});
        t->encoding=9;bool rejected=false;
        try{ag::decode_turtle_spawns(bad);}catch(const std::runtime_error&){rejected=true;}
        check(rejected,"wrong-width turtle tags rejected");
    }
    for(const auto id:{53,54,145}) {
        bad=objects;auto& tags=bad.scene.instances[ids[0]].tags;
        const auto t=std::find_if(tags.begin(),tags.end(),[&](const auto& v){return v.id==id;});
        t->payload.pop_back();bool truncated=false;
        try{ag::decode_turtle_spawns(bad);}catch(const std::runtime_error&){truncated=true;}
        check(truncated,"truncated numeric turtle payload rejected");
    }
    bad=objects;
    for(auto& tag:bad.scene.instances[ids[0]].tags)if(tag.id==145)tag.payload[0]=6;
    bool rejected=false;try{ag::decode_turtle_spawns(bad);}catch(const std::runtime_error&){rejected=true;}
    check(rejected,"other warrior variant rejected");
    bad=objects;bad.scene.instances[ids[0]].geometry[0]=std::numeric_limits<float>::infinity();
    rejected=false;try{ag::decode_turtle_spawns(bad);}catch(const std::runtime_error&){rejected=true;}
    check(rejected,"nonfinite turtle spawn rejected");
    ag::LevelSession session(assets,map,objects,"data/maps/map1-1.map");
    const auto view=turtle_camera(spawns[0]);session.tick({},view);
    check(session.turtles()[0].active && session.turtles()[0].simulation.state().ticks==1,"first activity resets then advances turtle");
    const auto far=ag::Camera(0,1000);
    for(int n=0;n<699;++n)session.tick({},far);
    check(session.turtles()[0].active && session.turtles()[0].offscreen_ticks==699,"offscreen grace retains699 ticks");
    const auto before=session.turtles()[0].simulation.state().ticks;session.tick({},far);
    check(!session.turtles()[0].active && session.turtles()[0].simulation.state().ticks==before,"700th offscreen tick deactivates without movement");
    session.tick({},far);check(!session.turtles()[0].registered,"next discovery removes inactive distant turtle");
    session.tick({},view);check(session.turtles()[0].active && session.turtles()[0].simulation.state().ticks==1 &&
        session.turtles()[0].simulation.state().position.x==spawns[0].position.x,"reentry resets original turtle state");
    const auto quad=session.quads(view);check(std::any_of(quad.begin(),quad.end(),[&](const auto& q){return q.original_index==ids[0];}),"session draws live turtle at original identity");
    session.reset();check(!session.turtles()[0].active && session.state().lives==3,"R restores fresh session/turtle activity");
    ag::LevelSession retry(assets,map,objects,"data/maps/map1-1.map"),control(assets,map,objects,"data/maps/map1-1.map");
    for(unsigned n=0;n<250;++n){retry.tick({},view);control.tick({},view);}
    check(retry.turtles()[0].simulation.state().phase==ag::TurtlePhase::Move,"retry fixture contains moving turtle");
    check(retry.damage({-10,{}}) && control.damage({-10,{}}),"paired retry lethal requests accepted");
    for(unsigned n=0;n<2000 && retry.state().phase!=ag::SessionPhase::AwaitingRetry;++n){retry.tick({},view);control.tick({},view);}
    check(retry.state().phase==ag::SessionPhase::AwaitingRetry && control.state().phase==ag::SessionPhase::AwaitingRetry,"paired retry reaches confirmation");
    check(retry.request_retry(),"explicit turtle fixture retry queued");retry.tick({},view);control.tick({},view);
    check(retry.turtle_trace_row()==control.turtle_trace_row(),"Enter retry preserves all turtle phases/motion/registration/RNG against same-tick control");
    check(retry.state().phase==ag::SessionPhase::Playing && control.state().phase==ag::SessionPhase::AwaitingRetry,"paired sessions differ only in hero retry lifecycle");
    std::string reference;
    for(const unsigned hz:{100,30,60,120,144}) {
        ag::LevelSession real(assets,map,objects,"data/maps/map1-1.map");ag::SimulationClock clock;
        std::string trace;std::uint64_t previous=0;unsigned tick=0;std::set<std::size_t> moved;
        for(std::uint64_t frame=1;tick<3000;++frame) {
            const auto now=frame*1000000000ULL/hz;auto count=clock.advance(now-previous);previous=now;
            while(count-- && tick<3000) {
                real.tick({},turtle_camera(spawns[(tick/500)%5]));++tick;
                for(const auto& t:real.turtles())if(t.simulation.state().position.x!=t.spawn.position.x)moved.insert(t.original_index);
                trace+=real.turtle_trace_row();
            }
        }
        check(moved.size()==5,"five-rate fixture exercises every authored turtle's movement");
        if(reference.empty())reference=trace;else check(trace==reference,"all turtle states deterministic across render schedules");
    }
    if(trace_path){std::ofstream output(trace_path);output<<"tick\tturtle_rng\tturtles\n"<<reference;if(!output)throw std::runtime_error("Cannot write turtle trace");}
}
}
int main(int argc,char** argv) {
    try{numeric();if(argc>1)corpus(argv[1],argc>2?argv[2]:nullptr);std::cout<<checks<<" turtle checks PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
