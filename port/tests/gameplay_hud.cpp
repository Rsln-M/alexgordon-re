#include "alexgordon/gameplay_hud.hpp"
#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
unsigned checks=0;
void check(bool yes,const char* why) {++checks;if(!yes)throw std::runtime_error(why);}
const ag::HudLabel& label(const ag::HudFrame& frame,const std::string& role) {
    for(const auto& l:frame.labels)if(l.role==role)return l;
    throw std::runtime_error("Missing label "+role);
}
const ag::DrawQuad* at(const ag::HudFrame& frame,float x,float y) {
    for(const auto& q:frame.quads)if(q.vertices[0].x==x&&q.vertices[0].y==y)return &q;
    return nullptr;
}
double width(const ag::DrawQuad& q) {return q.vertices[1].x-q.vertices[0].x;}
void valid(const ag::HudFrame& frame) {
    check(frame.quads.size()<2048,"bounded normal HUD frame");
    for(const auto& q:frame.quads) {
        check(q.image&&q.image->width>0&&q.image->height>0,"loaded immutable image");
        for(const auto& v:q.vertices) {
            check(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.u)&&std::isfinite(v.v),"finite vertices");
            check(v.u>=0&&v.u<=1&&v.v>=0&&v.v<=1,"UV inside atlas");
            check(v.x>=0&&v.x<=800&&v.y>=0&&v.y<=600,"800x600 authored HUD bounds");
        }
    }
}
void unit() {
    unsigned ticks=0;
    for(unsigned n=1;n<=30;++n){ticks=ag::advance_oxygen_fade(ticks,true);check(ticks==std::min(n,20U),"20-tick saturation");}
    for(unsigned n=1;n<=30;++n){ticks=ag::advance_oxygen_fade(ticks,false);check(ticks==(n<20?20-n:0),"20-tick decay");}
    check(ag::advance_oxygen_fade(999,true)==20,"bounded fade input");
}
void corpus(const std::string& root) {
    ag::AssetSource assets(root);ag::GameplayHud hud(assets);ag::HudState state;
    const auto initial=hud.frame(state);valid(initial);
    check(label(initial,"score").text=="0000000"&&label(initial,"score").x==45&&label(initial,"score").baseline==24,"evidence score format and baseline");
    check(label(initial,"lives").text=="x 3"&&label(initial,"lives").x==75&&label(initial,"lives").baseline==572,"evidence lives format and baseline");
    check(label(initial,"level").text=="1-1"&&label(initial,"level").baseline==590,"evidence level format and baseline");
    check(label(initial,"stars").text=="0"&&label(initial,"stars").baseline==24,"normal-mode star label");
    const auto* heart=at(initial,132,561);check(heart,"first heart origin");
    const double hw=width(*heart);check(hw>0,"whole resource heart width");
    unsigned hearts=0;for(const auto& q:initial.quads)if(q.image==heart->image)++hearts;
    check(hearts==4,"four initial hearts");
    state.health=2.5f;state.score=12345;state.lives=2;state.stars=3;
    const auto changed=hud.frame(state);valid(changed);
    check(label(changed,"score").text=="0012345"&&label(changed,"lives").text=="x 2"&&label(changed,"stars").text=="3","live counter projection");
    const auto* half=at(changed,static_cast<float>(132+hw*2),561);
    check(half&&std::abs(width(*half)-hw/2)<=.5,"fractional heart source crop");
    state.air=20000;state.oxygen_ticks=10;
    const auto oxygen=hud.frame(state);valid(oxygen);
    const auto* back=at(oxygen,230,544);const auto* bar=at(oxygen,278,570);
    check(back&&bar&&back->vertices[0].color[3]==127&&bar->vertices[0].color[3]==127,"half oxygen fade integer alpha");
    check(std::abs(width(*bar)-bar->image->width/2.)<=.5,"oxygen ratio width");
    check(std::abs(bar->vertices[1].u-width(*bar)/bar->image->width)<.00001,"oxygen crop does not stretch full image");
    state.air=0;const auto empty=hud.frame(state);
    check(at(empty,230,544)&&!at(empty,278,570),"empty air retains fading backdrop only");
    state.air=state.maximum_air;state.oxygen_ticks=20;const auto full=hud.frame(state);
    check(at(full,278,570)&&width(*at(full,278,570))==at(full,278,570)->image->width,"full oxygen width");
    const auto db=ag::read_dtm(assets.read("data/Resources.dtm"));
    for(const auto* key:{"tu_money","tu_turtle","tu_exit","tu_water","tu_checkpoint","tu_water_jump","tu_hit","tu_star"}) {
        ag::GuidanceSpawn prompt;prompt.key=key;prompt.text=db.string(key).text.utf8;state.prompt=&prompt;state.prompt_ticks=30;
        const auto frame=hud.frame(state);valid(frame);
        check(label(frame,"tutorial").text==prompt.text,"original Russian DTM text retained");
        check(label(frame,"tutorial").x==255&&label(frame,"tutorial").baseline>=452,"nested tutorial text origin");
        if(prompt.key=="tu_star")check(label(frame,"tutorial").baseline==517,"single-line tutorial ascent-padding baseline");
        if(prompt.key=="tu_money")check(label(frame,"tutorial").baseline==487,"four-line tutorial vertical centering");
        std::cout<<key<<" first_baseline="<<label(frame,"tutorial").baseline<<" missing_glyphs="<<frame.missing_glyphs<<'\n';
        check(label(frame,"controls").text.find("Пробел")!=std::string::npos,"portable keyboard clarification visible");
        const auto* plate=at(frame,105,436);check(plate&&plate->vertices[0].color[3]==255,"authored tutorial plate and full opacity");
        unsigned illustrations=0;
        for(const auto& q:frame.quads)if(q.vertices[0].x+width(q)/2==183&&
            (q.vertices[0].y+q.vertices[2].y)/2==514)++illustrations;
        check(illustrations==1,"static per-key tutorial illustration centered at183,514");
        state.prompt_ticks=1;const auto fade=hud.frame(state);
        check(at(fade,105,436)->vertices[0].color[3]==8,"30-tick tutorial opacity");
        state.prompt=nullptr;
    }
    for(auto phase:{ag::SessionPhase::AwaitingRetry,ag::SessionPhase::GameOver,ag::SessionPhase::Completed}) {
        state.phase=phase;const auto frame=hud.frame(state);valid(frame);
        check(!label(frame,"status").text.empty(),"recovery/completion instructions remain visible");
        for(const auto& l:frame.labels)check(l.role!="tutorial","terminal status supersedes tutorial");
    }
    state.phase=ag::SessionPhase::Playing;state.health=.5f;
    const auto nearest=hud.frame(state);std::fesetround(FE_UPWARD);const auto upward=hud.frame(state);std::fesetround(FE_TONEAREST);
    check(width(*at(nearest,132,561))==width(*at(upward,132,561)),"heart crop independent of process rounding mode");
    state.health=std::numeric_limits<float>::quiet_NaN();bool rejected=false;
    try{hud.frame(state);}catch(const std::runtime_error&){rejected=true;}check(rejected,"nonfinite state rejected");
    state=ag::HudState{};const auto repeated=hud.frame(state);
    check(repeated.quads.size()==initial.quads.size(),"read-only frame does not accumulate state");
    check(repeated.quads[0].image==initial.quads[0].image,"assets cached across frames");
}
}
int main(int argc,char** argv) {
    try {
        unit();if(argc==2)corpus(argv[1]);else if(argc!=1)throw std::runtime_error("Usage: gameplay_hud_tests [ROOT]");
        std::cout<<"gameplay HUD checks="<<checks<<" PASS\n";return 0;
    }catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
