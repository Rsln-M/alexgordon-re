#include "alexgordon/touch_input.hpp"
#include "alexgordon/player_flow.hpp"
#include <iostream>
#include <stdexcept>
#include <limits>
#include <cstring>
#include <vector>
namespace {
unsigned checks=0;
void check(bool b,const char* why){++checks;if(!b)throw std::runtime_error(why);}
ag::Point p(double x,double y){return {x,y,true};}
void same(ag::HeroInput a,ag::HeroInput b){check(a.direction==b.direction&&a.jump==b.jump&&a.walk==b.walk&&a.crouch==b.crouch&&a.vertical==b.vertical,"input trace agreement");}
}
int main(){try {
    using A=ag::TouchAction;ag::TouchInput t;
    auto input=[&]{return t.merge({},false,false);};
    t.down({1,1},p(180,480),true);t.down({1,2},p(730,520),true);
    check(input().direction==1&&input().jump,"move and jump independently");
    t.up({1,2});check(!input().jump&&input().direction==1,"release jump preserves direction");
    t.down({1,2},p(730,520),true);check(input().jump,"double jump repress");
    t.down({2,1},p(40,480),true);check(input().direction==-1,"device identity and newest direction");
    t.move({1,1},p(181,480));check(input().direction==-1,"stationary direction does not steal priority");
    t.up({2,1});check(input().direction==1,"release opposing direction");
    t.move({1,2},p(720,400));check(input().walk&&!input().jump,"slide jump to walk");
    t.down({1,3},p(600,530),true);check(input().crouch&&input().walk,"walk crouch simultaneous");
    t.move({1,1},p(120,400));check(input().vertical==-1&&input().direction==0,"swim up");
    t.down({1,4},p(120,550),true);check(input().vertical==0,"opposing swim neutral");
    t.up({1,1});check(input().vertical==1,"swim down");
    t.reset();same(input(),{});check(t.held(),"reset retains physical contacts");
    t.move({1,2},p(730,520));same(input(),{});
    t.down({1,2},p(730,520),true);same(input(),{});
    for(int id=1;id<=4;++id)t.up({1,id});check(!t.held(),"all reset fingers release");
    t.down({1,1},p(730,520),false);t.move({1,1},p(40,480));same(input(),{});t.up({1,1});
    t.move({9,9},p(730,520));check(!t.held(),"unknown motion ignored");
    t.down({1,1},p(40,480),true);t.move({1,1},{40,480,false});same(input(),{});t.up({1,1});
    t.down({1,1},p(std::numeric_limits<double>::quiet_NaN(),0),true);same(input(),{});t.up({1,1});
    t.down({1,1},p(40,480),true);t.prefer(1);
    check(t.merge({},false,true).direction==1,"new keyboard right wins");
    t.prefer(-1);check(t.merge({},false,true).direction==-1,"new touch left wins");t.up({1,1});
    ag::HeroInput keyboard;keyboard.jump=true;keyboard.walk=true;keyboard.crouch=true;keyboard.vertical=-1;keyboard.direction=1;
    same(t.merge(keyboard,false,true),keyboard);
    for(const auto size: {std::array<int,4>{800,600,800,600},{1600,900,1600,900},{1200,600,2400,1200},{600,900,1200,1800}}) {
        const auto vp=ag::Viewport::fit(size[2],size[3]);
        for(const auto& b:ag::TouchInput::buttons()) {
            const double x=(vp.x+(b.x+b.w/2)*vp.width/800.0)*size[0]/size[2];
            const double y=(vp.y+(b.y+b.h/2)*vp.height/600.0)*size[1]/size[3];
            t.down({1,1},vp.mouse(x,y,size[0],size[1],size[2],size[3]),true);
            check(t.pressed(b.action),"viewport hit agreement");t.up({1,1});
        }
        if(vp.x||vp.y)check(!vp.mouse(0,0,size[0],size[1],size[2],size[3]).inside,"letterbox rejected");
    }
    auto normal=t.quads();check(normal.size()>7,"all controls include glyphs");
    t.down({1,1},p(730,520),true);auto active=t.quads();
    bool differs=false;for(unsigned i=0;i<normal.size();++i)differs|=normal[i].vertices[0].color!=active[i].vertices[0].color;
    check(differs,"pressed state visible");t.up({1,1});
    ag::PlayerFlow flow;flow.dispatch(ag::FlowAction::Start);flow.allow_input(false);flow.allow_input(false);
    t.down({1,1},p(40,480),true);flow.escape();t.reset();flow.dispatch(ag::FlowAction::Resume);
    check(!flow.allow_input(t.held()),"resume blocks physically held fingers");t.up({1,1});flow.allow_input(false);
    check(flow.allow_input(true),"release rearms input");
    const ag::CollisionWorld world(std::vector<ag::CollisionSegment>{{{-10000,0},{10000,0},20000,3,0}});
    std::vector<std::uint32_t> baseline;
    for(unsigned hz: {30,60,100,120,144}) {
        ag::HeroSimulation actual,reference;std::vector<std::uint32_t> states;
        auto bits=[](float f){std::uint32_t b;std::memcpy(&b,&f,4);return b;};
        ag::SimulationClock clock;std::uint64_t previous=0;unsigned tick=0;
        for(unsigned frame=1;tick<500;++frame) {
            const auto now=std::uint64_t(frame)*1000000000/hz;auto count=clock.advance(now-previous);previous=now;
            while(count--&&tick<500) {
                // Replay time-stamped input at tick boundaries, independent of render schedule.
                ag::TouchInput trace;ag::HeroInput expected;
                if(tick<300){trace.down({1,1},p(180,480),true);expected.direction=1;}
                if(tick%100<10){trace.down({1,2},p(730,520),true);expected.jump=true;}
                const auto mapped=trace.merge({},false,false);same(mapped,expected);
                actual.movement(mapped);reference.movement(expected);
                actual.collide_and_integrate(world,{-20,-130,40,130});
                reference.collide_and_integrate(world,{-20,-130,40,130});
                const auto& a=actual.state();const auto& r=reference.state();
                check(bits(a.position.x)==bits(r.position.x)&&bits(a.position.y)==bits(r.position.y)&&
                    bits(a.velocity.x)==bits(r.velocity.x)&&bits(a.velocity.y)==bits(r.velocity.y)&&
                    a.double_jump==r.double_jump&&bits(a.angle_degrees)==bits(r.angle_degrees),"hero keyboard/touch state agreement");
                states.insert(states.end(),{bits(a.position.x),bits(a.position.y),bits(a.velocity.x),bits(a.velocity.y),bits(a.angle_degrees)});
                ++tick;
            }
        }
        if(baseline.empty())baseline=states;else check(states==baseline,"hero touch traces match across render schedules");
    }
    std::cout<<checks<<" touch checks PASS\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
