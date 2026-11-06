#include "alexgordon/player_flow.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
unsigned checks=0;
void check(bool yes,const char* why){++checks;if(!yes)throw std::runtime_error(why);}
using Screen=ag::FlowScreen;
using Action=ag::FlowAction;
using Effect=ag::FlowEffect;
void start(ag::PlayerFlow& f) {
    check(f.dispatch(Action::Start)==Effect::Reset,"new game requests reset");
    check(f.playing(),"new game enters play");
}
void units() {
    ag::PlayerFlow f;
    check(f.screen()==Screen::Main&&!f.playing(),"launch holds at main menu");
    check(f.ticks(9999999999ULL,true)==0&&!f.allow_input(true),"launch does not advance gameplay");
    check(f.dispatch(Action::Resume)==Effect::None&&f.screen()==Screen::Main,"hidden resume rejected");
    check(f.dispatch(Action::Retry)==Effect::None&&f.screen()==Screen::Main,"hidden retry rejected");
    check(f.dispatch(Action::Accept)==Effect::None&&f.screen()==Screen::Main,"unprompted confirmation rejected");
    f.navigate(-1);check(f.selection()==1,"up wraps to last main entry");
    f.navigate(3);check(f.selection()==0,"large positive navigation wraps");
    start(f);
    check(f.buttons().size()==1&&f.buttons().front().action==Action::Pause,"playing exposes explicit pause control");
    check(!f.allow_input(true)&&!f.allow_input(true),"held launch input stays blocked");
    check(!f.allow_input(false)&&f.allow_input(true),"full release rearms subsequent gameplay input");
    check(f.ticks(1000000000ULL,true)==0,"launch transition discards wall time");
    check(f.ticks(9000000,true)==0,"fractional tick retained during gameplay");
    check(f.ticks(1000000,true)==1,"fractional accumulation reaches one 10ms tick");
    check(f.ticks(5000000,true)==0,"partial tick created before pause");
    check(f.escape()==Effect::None&&f.screen()==Screen::Paused,"escape pauses instead of exiting");
    for(unsigned i=0;i<50;++i)check(f.ticks(1000000000ULL,true)==0,"pause never advances simulation");
    check(!f.allow_input(true),"pause blocks gameplay input");
    f.navigate(-1);check(f.buttons().at(f.selection()).action==Action::Quit,"pause navigation wraps");
    f.navigate(1);check(f.selection()==0,"pause returns to resume");
    check(f.activate()==Effect::None&&f.playing(),"resume keeps existing session");
    check(f.ticks(1000000000ULL,true)==0,"resume transition discards pause duration");
    check(f.ticks(5000000,true)==0,"pre-pause partial tick discarded");
    check(f.ticks(5000000,true)==1,"post-resume clock starts fresh");
    check(!f.allow_input(true)&&!f.allow_input(false)&&f.allow_input(true),"resume requires fresh gameplay press");
    f.focus_lost();check(f.screen()==Screen::Paused,"focus loss opens pause");
    check(f.ticks(1000000000ULL,false)==0,"unfocused time discarded");
    f.escape();check(f.playing(),"escape resumes after focus pause");
    check(f.ticks(1000000000ULL,true)==0,"focus resume has no catch-up");
    check(f.ticks(std::numeric_limits<std::uint64_t>::max(),true)==25,"host stall capped to 250ms");

    f.dispatch(Action::Pause);
    check(f.dispatch(Action::Restart)==Effect::None&&f.screen()==Screen::Confirm,"restart opens confirmation");
    check(f.buttons().at(f.selection()).action==Action::Cancel,"confirmation defaults to cancel");
    check(f.activate()==Effect::None&&f.screen()==Screen::Paused,"default enter cancels restart");
    f.dispatch(Action::Restart);
    check(f.dispatch(Action::Retry)==Effect::None&&f.screen()==Screen::Confirm,"retry cannot leak through confirmation");
    check(f.dispatch(Action::Accept)==Effect::Reset&&f.playing(),"confirmed restart requests fresh session");
    f.dispatch(Action::Pause);f.dispatch(Action::Menu);
    check(f.escape()==Effect::None&&f.screen()==Screen::Paused,"escape cancels return to menu");
    f.dispatch(Action::Menu);
    check(f.dispatch(Action::Accept)==Effect::None&&f.screen()==Screen::Main,"confirmed menu does not silently reset session");
    f.escape();check(f.screen()==Screen::Confirm,"escape from main asks to quit");
    f.escape();check(f.screen()==Screen::Main,"escape cancels quitting");
    f.dispatch(Action::Quit);
    check(f.dispatch(Action::Accept)==Effect::Quit,"confirmed quit requests host close");

    for(const auto phase:{ag::SessionPhase::Dying,ag::SessionPhase::Winning}) {
        ag::PlayerFlow t;start(t);t.synchronize(phase);check(t.playing(),"death/win animation continues running");
    }
    for(const auto item:std::array<std::pair<ag::SessionPhase,Screen>,3>{{
        {ag::SessionPhase::AwaitingRetry,Screen::Retry},
        {ag::SessionPhase::GameOver,Screen::GameOver},
        {ag::SessionPhase::Completed,Screen::Completed}}}) {
        ag::PlayerFlow t;start(t);t.synchronize(item.first);
        check(t.screen()==item.second&&!t.playing(),"terminal session phase surfaces correct modal");
        check(t.ticks(1000000000ULL,true)==0,"terminal modal holds simulation");
        t.synchronize(ag::SessionPhase::Playing);check(t.screen()==item.second,"session sync cannot dismiss modal");
        t.focus_lost();check(t.screen()==item.second,"focus loss preserves terminal modal");
        if(item.second==Screen::Retry)check(t.activate()==Effect::Retry&&t.playing(),"retry confirms life restore rather than full reset");
        else {t.activate();check(t.screen()==Screen::Confirm,"terminal new game confirms reset");check(t.dispatch(Action::Accept)==Effect::Reset,"terminal new game returns reset effect");}
    }
    ag::PlayerFlow main;main.synchronize(ag::SessionPhase::Completed);
    check(main.screen()==Screen::Main,"background session does not replace main menu");
}
void pointer() {
    const ag::PlayerFlow initial;const auto button=initial.buttons().front();
    const double left=button.x,top=button.y,right=left+button.w,bottom=top+button.h;
    for(const auto p:std::array<ag::Point,8>{{
        {left,top,true},{std::nextafter(right,left),top,true},{left,std::nextafter(bottom,top),true},
        {right,top,true},{left,bottom,true},{std::nextafter(left,-1e9),top,true},
        {left,top,false},{std::numeric_limits<double>::quiet_NaN(),top,true}}}) {
        ag::PlayerFlow f;const bool hit=p.inside&&std::isfinite(p.x)&&p.x>=left&&p.x<right&&p.y>=top&&p.y<bottom;
        check((f.click(p)==Effect::Reset)==hit,"button uses finite half-open logical hit bounds");
        check(f.playing()==hit,"miss leaves launch state untouched");
    }
    struct Size{int ww,wh,dw,dh;};
    for(const auto size:std::array<Size,5>{{{800,600,800,600},{1200,600,1200,600},{600,900,600,900},{800,600,1600,1200},{1024,768,2048,1536}}}) {
        const auto v=ag::Viewport::fit(size.dw,size.dh);
        const double logical_x=left+button.w/2,logical_y=top+button.h/2;
        const double x=(v.x+logical_x*v.width/800.0)*size.ww/size.dw;
        const double y=(v.y+logical_y*v.height/600.0)*size.wh/size.dh;
        const auto p=v.mouse(x,y,size.ww,size.wh,size.dw,size.dh);
        ag::PlayerFlow f;check(f.click(p)==Effect::Reset,"window/high-DPI transformed click selects visible new-game button");
        if(v.x>0||v.y>0) {
            ag::PlayerFlow letterbox;
            const auto outside=v.mouse(0,0,size.ww,size.wh,size.dw,size.dh);
            check(!outside.inside&&letterbox.click(outside)==Effect::None,"letterbox click cannot activate menu");
        }
    }
}
void corpus(const char* root) {
    ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));
    const auto objects=ag::decode_object_scene(map);
    ag::LevelSession paused(assets,map,objects,"data/maps/map1-1.map"),control(assets,map,objects,"data/maps/map1-1.map");
    ag::PlayerFlow f;start(f);f.ticks(0,true);f.allow_input(false);
    for(unsigned n=0;n<160;++n) {
        if(n==25||n==75||n==125) {
            f.escape();const auto before=paused.trace_row();const auto turtle=paused.turtle_trace_row();
            const auto combat=paused.combat_trace_row();const auto completion=paused.completion_trace_row();
            for(unsigned k=0;k<20;++k) {
                const auto count=f.ticks(1000000000ULL,true);
                for(std::uint64_t i=0;i<count;++i)paused.tick({});
                check(!f.allow_input(true),"paused real-session input rejected");
            }
            check(paused.trace_row()==before&&paused.turtle_trace_row()==turtle&&paused.combat_trace_row()==combat&&paused.completion_trace_row()==completion,"paused real session preserves hero, counters, actors, RNG and completion");
            f.escape();check(f.ticks(999000000000ULL,true)==0,"real-session resume discards long pause");f.allow_input(false);
        }
        const auto input=ag::demonstration_input(paused.hero().state().tick);
        check(f.ticks(10000000,true)==1,"real-session frame advances exactly one simulation tick");
        paused.tick(input);control.tick(input);
    }
    check(paused.trace_row()==control.trace_row()&&paused.turtle_trace_row()==control.turtle_trace_row()&&paused.combat_trace_row()==control.combat_trace_row(),"pause/resume schedule agrees byte-for-byte with uninterrupted real session");
    paused.reset();check(paused.damage({-10,{}}),"lethal real-session fixture accepted");
    for(unsigned i=0;i<2000&&paused.state().phase!=ag::SessionPhase::AwaitingRetry;++i)paused.tick({});
    check(paused.state().phase==ag::SessionPhase::AwaitingRetry&&paused.state().lives==2,"real death reaches retry with one life consumed");
    f.synchronize(paused.state().phase);check(f.screen()==Screen::Retry,"real life loss opens retry menu");
    const auto lives=paused.state().lives;
    check(f.activate()==Effect::Retry&&paused.request_retry(),"menu retry effect queues existing checkpoint restore");
    paused.tick({});check(paused.state().phase==ag::SessionPhase::Playing&&paused.state().lives==lives,"retry resumes existing session without refunding life");
    f.dispatch(Action::Pause);f.dispatch(Action::Restart);
    check(f.dispatch(Action::Accept)==Effect::Reset,"menu restart requests full reset");paused.reset();
    check(paused.state().lives==3&&paused.hero().state().tick==0&&paused.state().score==0,"full reset differs from life retry");
}
}
int main(int argc,char** argv) {
    try {units();pointer();if(argc>1)corpus(argv[1]);std::cout<<"player flow PASS "<<checks<<" checks\n";return 0;}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
