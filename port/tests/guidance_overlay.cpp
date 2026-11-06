#include "alexgordon/guidance_overlay.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <set>
#include <stdexcept>

namespace {
unsigned checks=0;
void check(bool ok,const char* why) {++checks;if(!ok)throw std::runtime_error(why);}
void visible(const std::vector<ag::DrawQuad>& quads) {
    check(!quads.empty(),"prompt must produce visible quads");
    std::set<float> rows;
    for(std::size_t q=0;q<quads.size();++q) {
        const auto& quad=quads[q];check(quad.image&&quad.image->width>0&&quad.image->height>0,"valid image");
        if(q)rows.insert(quad.vertices[0].y);
        for(const auto& v:quad.vertices) {
            check(std::isfinite(v.x)&&std::isfinite(v.y)&&v.x>=0&&v.x<=800&&v.y>=0&&v.y<=600,"logical screen bounds");
            check(v.u>=0&&v.u<=1&&v.v>=0&&v.v<=1,"atlas bounds");
            if(q)check(v.x>=quads[0].vertices[0].x&&v.x<=quads[0].vertices[1].x&&
                v.y>=quads[0].vertices[0].y&&v.y<=quads[0].vertices[2].y,"text inside backing");
        }
    }
    check(rows.size()<=3,"no prompt exceeds three visible lines");
    check(quads.size()<=187,"bounded output for arbitrary input");
}
std::string pixels(const ag::DrawQuad& q) {
    const auto& im=*q.image;std::string out;
    const int x0=static_cast<int>(std::lround(q.vertices[0].u*im.width));
    const int x1=static_cast<int>(std::lround(q.vertices[1].u*im.width));
    for(int y=0;y<im.height;++y)for(int x=x0;x<x1;++x)out+=im.rgba[static_cast<std::size_t>((y*im.width+x)*4+3)]?'#':'.';
    return out;
}
}
int main() {
    try {
        check(ag::portable_hint("unknown").empty(),"unknown tutorial has no invented instruction");
        check(ag::guidance_overlay("").empty()&&ag::guidance_overlay(" \t\r\n").empty(),"blank text has no panel");
        for(const auto* key:{"tu_money","tu_turtle","tu_exit","tu_water","tu_checkpoint","tu_water_jump","tu_hit","tu_star"}) {
            const auto hint=ag::portable_hint(key);check(!hint.empty(),"all map1-1 tutorial keys have hints");visible(ag::guidance_overlay(hint));
        }
        visible(ag::guidance_overlay(std::string(10000,'A')));
        visible(ag::guidance_overlay(std::string(4095,' ')+'B'));
        visible(ag::guidance_overlay("A WORD\nWITH\tDIFFERENT WHITESPACE."));
        const auto letters=ag::guidance_overlay("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");visible(letters);
        std::set<std::string> shapes;
        for(std::size_t i=1;i<letters.size();++i) {
            const auto shape=pixels(letters[i]);check(shape.find('#')!=std::string::npos,"letter/digit has visible ink");
            check(shapes.insert(shape).second,"letters and digits remain visually distinguishable");
        }
        const auto lower=ag::guidance_overlay("a"),upper=ag::guidance_overlay("A");
        check(pixels(lower[1])==pixels(upper[1]),"ASCII lowercase is rendered legibly");
        check(letters[1].image==upper[1].image,"immutable glyph atlas reused between frames");
        const auto unsupported=ag::guidance_overlay(std::string(1,static_cast<char>(0xff)));
        check(pixels(unsupported[1])==pixels(ag::guidance_overlay("?")[1]),"unsupported text has visible fallback");
        std::cout<<"guidance overlay checks="<<checks<<" PASS (portable provisional presentation)\n";return 0;
    } catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
