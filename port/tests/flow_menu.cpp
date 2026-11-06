#include "alexgordon/flow_menu.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
unsigned checks=0;
void check(bool yes,const char* why){++checks;if(!yes)throw std::runtime_error(why);}
void valid(const std::vector<ag::DrawQuad>& quads) {
    check(!quads.empty()&&quads.size()<1500,"bounded nonempty menu frame");
    bool atlas=false;
    for(const auto& q:quads) {
        check(q.image&&q.image->width>0&&q.image->height>0,"loaded immutable menu image");
        check(q.image->rgba.size()==static_cast<std::size_t>(q.image->width)*q.image->height*4,"decoded RGBA image byte size");
        atlas=atlas||(q.image->width>1&&q.vertices[0].u!=0);
        for(const auto& v:q.vertices) {
            check(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.u)&&std::isfinite(v.v),"finite menu vertex");
            check(v.x>=0&&v.x<=800&&v.y>=0&&v.y<=600,"menu vertices stay in logical viewport");
            check(v.u>=0&&v.u<=1&&v.v>=0&&v.v<=1,"menu UV stays in atlas");
        }
    }
    check(atlas,"menu contains actual external-font glyph quads");
}
void frame(const ag::FlowMenu& menu,const ag::PlayerFlow& flow) {
    const auto q=menu.frame(flow);valid(q);
    for(const auto& button:flow.buttons()) {
        if(flow.playing()) {
            const auto& plate=q.front();
            check(plate.vertices[0].x<=button.x&&plate.vertices[0].y<=button.y&&plate.vertices[2].x>=button.x+button.w&&plate.vertices[2].y>=button.y+button.h,"playing pause target stays inside original menu plate");
            continue;
        }
        unsigned rectangles=0;
        for(const auto& rect:q)if(rect.image->width==1&&rect.image->height==1&&
            rect.vertices[0].x==button.x&&rect.vertices[0].y==button.y&&
            rect.vertices[2].x==button.x+button.w&&rect.vertices[2].y==button.y+button.h)++rectangles;
        check(rectangles==1,"visible button rectangle agrees exactly with hit target");
    }
}
void corpus(const char* root) {
    ag::AssetSource assets(root);ag::FlowMenu menu(assets);ag::PlayerFlow f;
    const auto launch=menu.frame(f);frame(menu,f);
    check(launch.front().image->width>1&&launch.front().image->height>1,"launch uses external original background");
    check(launch.front().vertices[0].x==0&&launch.front().vertices[0].y==0&&launch.front().vertices[2].x==800&&launch.front().vertices[2].y==600,"background covers logical viewport");
    f.navigate(1);const auto selected=menu.frame(f);
    unsigned differences=0;
    check(selected.size()==launch.size(),"keyboard selection keeps stable geometry");
    for(unsigned i=0;i<selected.size();++i)if(selected[i].vertices[0].color!=launch[i].vertices[0].color)++differences;
    check(differences==2,"keyboard navigation moves one visible highlight");
    f.dispatch(ag::FlowAction::Start);frame(menu,f);
    const auto play=menu.frame(f);check(play.front().vertices[0].x==686&&play.front().vertices[0].y==0&&play.front().vertices[2].x==800&&play.front().vertices[2].y==57,"playing renders original pause plate without modal backing");
    f.dispatch(ag::FlowAction::Pause);frame(menu,f);
    f.dispatch(ag::FlowAction::Settings);frame(menu,f);f.dispatch(ag::FlowAction::CancelSettings);frame(menu,f);
    f.dispatch(ag::FlowAction::Restart);frame(menu,f);
    f.dispatch(ag::FlowAction::Cancel);frame(menu,f);
    f.dispatch(ag::FlowAction::Resume);
    f.synchronize(ag::SessionPhase::AwaitingRetry);frame(menu,f);
    f.dispatch(ag::FlowAction::Retry);
    f.synchronize(ag::SessionPhase::GameOver);frame(menu,f);
    f.dispatch(ag::FlowAction::Restart);f.dispatch(ag::FlowAction::Accept);
    f.synchronize(ag::SessionPhase::Completed);frame(menu,f);
    f.dispatch(ag::FlowAction::Menu);frame(menu,f);
    f.dispatch(ag::FlowAction::Accept);frame(menu,f);
    f.dispatch(ag::FlowAction::Quit);frame(menu,f);
    ag::PlayerFlow saved;saved.set_continue(true);frame(menu,saved);
    saved.dispatch(ag::FlowAction::Continue);saved.loaded();saved.dispatch(ag::FlowAction::Pause);
    saved.notify("Сохранено. Продолжение с контрольной точки.");frame(menu,saved);
    saved.notify("Не удалось сохранить игру.");frame(menu,saved);
    saved.load_failed();saved.notify("Не удалось загрузить сохранение.");frame(menu,saved);
}
}
int main(int argc,char** argv) {
    try {if(argc!=2)throw std::runtime_error("Usage: flow_menu_tests ASSET_ROOT");corpus(argv[1]);std::cout<<"flow menu PASS "<<checks<<" checks\n";return 0;}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
