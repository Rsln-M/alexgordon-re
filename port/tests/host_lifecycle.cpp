#include "alexgordon/host_lifecycle.hpp"
#include "alexgordon/player_flow.hpp"
#include "alexgordon/touch_input.hpp"
#include "alexgordon/audio.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <iostream>
#include <stdexcept>

namespace {
unsigned checks=0;
void check(bool value,const char* message) {++checks;if(!value)throw std::runtime_error(message);}
using E=ag::HostLifecycle::Event;
void units() {
    // All loss/gain orderings must require every independent reason to clear.
    std::array<unsigned,3> order{0,1,2};
    const std::array<E,3> losses{E::Background,E::FocusLost,E::AudioLost};
    const std::array<E,3> gains{E::Foreground,E::FocusGained,E::AudioGained};
    do {
        std::array<unsigned,3> recovery{0,1,2};
        do {
            ag::HostLifecycle host;ag::PlayerFlow flow;ag::TouchInput touch;ag::SilentAudio audio;
            flow.dispatch(ag::FlowAction::Start);flow.ticks(0,true);flow.allow_input(false);
            touch.down({1,7},{180,480,true},true);audio.effect("HERO_JUMP");
            for(const auto i:order) {
                host.signal(losses[i]);
                if(host.take_interruption()) {flow.focus_lost();touch.reset();audio.paused(true);audio.clear();}
                check(!host.active()&&!flow.playing(),"each loss holds gameplay");
                check(flow.ticks(60000000000ULL,host.active())==0,"suspension discards long elapsed time");
            }
            check(!touch.merge({},false,false).direction&&touch.held(),"old contacts blocked until up");
            check(audio.held&&audio.events.empty(),"interrupted effects cleared and audio held");
            for(unsigned n=0;n<3;++n) {
                host.signal(gains[recovery[n]]);
                check(host.active()==(n==2),"independent interruption reasons cannot release each other");
                check(!flow.playing(),"focus recovery never resumes gameplay");
            }
            flow.dispatch(ag::FlowAction::Resume);
            check(flow.playing()&&flow.ticks(60000000000ULL,true)==0,"explicit resume discards suspension duration");
            check(!flow.allow_input(touch.held()),"explicit resume blocks old finger");
            touch.up({1,7});flow.allow_input(false);
            check(flow.allow_input(true),"fresh press rearmed after release");
            audio.paused(false);check(audio.events.empty(),"stale effects do not replay on resume");
        } while(std::next_permutation(recovery.begin(),recovery.end()));
    } while(std::next_permutation(order.begin(),order.end()));
    for(const auto pair:std::array<std::pair<E,E>,3>{{{E::Background,E::Foreground},
               {E::FocusLost,E::FocusGained},{E::AudioLost,E::AudioGained}}}) {
        ag::HostLifecycle host;
        host.signal(pair.first);host.signal(pair.second);
        check(host.active()&&host.take_interruption(),"loss/gain in one batch retains pause request");
        check(!host.take_interruption(),"interruption consumed once");
        host.signal(pair.first);check(host.take_interruption(),"new loss interrupts");
        host.signal(pair.first);check(!host.take_interruption(),"duplicate loss is idempotent");
    }
    ag::HostLifecycle host;host.signal(E::GraphicsReset);
    check(host.active()&&host.take_interruption(),"graphics reset requests pause without losing host focus");
    for(auto screen:{ag::FlowAction::Settings,ag::FlowAction::Quit}) {
        ag::PlayerFlow flow;flow.dispatch(screen);const auto before=flow.screen();flow.focus_lost();
        check(flow.screen()==before,"interruption preserves menu/settings/confirmation");
    }
}
void traces() {
    const ag::CollisionWorld world(std::vector<ag::CollisionSegment>{{{-10000,0},{10000,0},20000,3,0}});
    std::vector<std::uint32_t> baseline;
    for(unsigned hz:{30,60,100,120,144}) {
        ag::HeroSimulation hero;ag::PlayerFlow flow;ag::HostLifecycle host;
        flow.dispatch(ag::FlowAction::Start);flow.ticks(0,true);flow.allow_input(false);
        std::vector<std::uint32_t> states;
        bool suspended=false;unsigned tick=0;std::uint64_t previous=0;
        for(unsigned frame=1;tick<400;++frame) {
            const auto now=std::uint64_t(frame)*1000000000/hz;
            if(tick>=150&&!suspended) {
                const auto before=hero.state().tick;
                host.signal(E::AudioLost);host.signal(E::Background);
                if(host.take_interruption())flow.focus_lost();
                check(flow.ticks(90000000000ULL,false)==0&&hero.state().tick==before,"suspend preserves hero tick");
                host.signal(E::AudioGained);host.signal(E::Foreground);
                check(!flow.playing(),"recovery remains paused in trace");
                flow.dispatch(ag::FlowAction::Resume);flow.allow_input(false);
                suspended=true;
            }
            auto count=flow.ticks(now-previous,host.active());previous=now;
            while(count--&&tick<400) {
                ag::HeroInput input;input.direction=1;input.jump=tick==30||tick==60||tick==200;
                hero.movement(input);hero.collide_and_integrate(world,{-20,-130,40,130});
                const auto& s=hero.state();
                for(float value:{s.position.x,s.position.y,s.velocity.x,s.velocity.y,s.angle_degrees}) {
                    std::uint32_t bits;std::memcpy(&bits,&value,4);states.push_back(bits);
                }
                ++tick;
            }
        }
        if(baseline.empty())baseline=states;
        else check(states==baseline,"interrupted hero state traces agree across rendering rates");
    }
}
}
int main() {try {units();traces();std::cout<<"host lifecycle PASS "<<checks<<" checks\n";return 0;}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
