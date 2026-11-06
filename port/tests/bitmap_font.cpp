#include "alexgordon/bitmap_font.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
namespace {
unsigned checks=0;
void check(bool b,const std::string& why){++checks;if(!b)throw std::runtime_error(why);}
template<class F>void rejects(F fn){try{fn();}catch(const std::exception&){++checks;return;}throw std::runtime_error("Expected font rejection after check "+std::to_string(checks));}
std::vector<std::uint8_t> bytes(const std::string& s){return {s.begin(),s.end()};}
const std::string script="Define Ch ('A','V','?', '\xcf'); Define W (10,11,8,12); Define R ((0,0,12,20),(12,0,12,20),(24,0,8,20),(32,0,12,20)); CreateLayer Main; LayerSetImage Main 'atlas'; LayerSetAscent Main 15; LayerSetCharWidths Main Ch W; LayerSetImageMap Main Ch R; LayerSetCharOffsets Main ('A') ((-2,1)); LayerSetCharWidths Main (' ') (4); LayerSetKerningPairs Main ('AV') (-3); LayerSetAscentPadding Main 1; LayerSetLineSpacingOffset Main 2; LayerSetPointSize Main 14; SetDefaultPointSize 14;";
ag::BitmapFont fixture(){auto f=ag::read_bitmap_font(bytes(script));auto im=std::make_shared<ag::Image>();im->width=64;im->height=32;im->rgba.resize(64*32*4,255);f.layers[0].image=im;return f;}
void unit(){auto f=fixture();check(f.layers.size()==1&&f.layers[0].glyphs['A'].width==10,"glyph width");check(f.ascent()==15&&f.line_height()==22,"ascent/line metrics");check(ag::measure_text(f,"AV")==18,"pair kerning before next glyph");
    ag::TextStyle st;st.x=10;st.y=20;auto l=ag::layout_text(f,"AV",st);check(l.lines==1&&l.width==18&&l.height==22&&l.quads.size()==2,"layout metrics");check(l.quads[0].vertices[0].x==8&&l.quads[0].vertices[0].y==21,"glyph bearing and baseline");check(l.quads[1].vertices[0].x==17,"kerning pen");
    st.scale=2;auto scaled=ag::layout_text(f,"AV",st);check(scaled.width==36&&scaled.quads[0].vertices[0].x==6,"scale metrics");
    st={};st.clip=ag::TextClip{0,5,5,10};auto clip=ag::layout_text(f,"A",st);check(clip.quads.size()==1,"partial clip retained");const auto& q=clip.quads[0];check(q.vertices[0].x==0&&q.vertices[0].y==5&&q.vertices[2].x==5&&q.vertices[2].y==15,"clip positions");check(std::abs(q.vertices[0].u-2.0/64)<1e-6&&std::abs(q.vertices[0].v-4.0/32)<1e-6,"clip UV adjusted");
    st.clip=ag::TextClip{100,100,10,10};check(ag::layout_text(f,"A",st).quads.empty(),"offscreen clipped");
    st={};st.max_width=23;auto wrap=ag::layout_text(f,"AV AV",st);check(wrap.lines==2&&wrap.width==18,"word wrap");st.max_width=10;check(ag::layout_text(f,"AAA",st).lines==3,"long word split");
    check(ag::layout_text(f,"A\nV").height==44,"newlines");ag::TextStyle step;step.line_step=20;const auto stepped=ag::layout_text(f,"A\nV",step);check(stepped.height==40&&stepped.quads[1].vertices[0].y==20,"explicit baseline step");step.line_step=-1;rejects([&]{ag::layout_text(f,"A",step);});check(ag::layout_text(f,"").lines==0,"empty text");check(ag::layout_text(f,u8"П").width==12,"UTF8 to CP1251 slot");check(ag::layout_text(f,u8"雪").missing_glyphs==1,"unavailable scalar");check(ag::layout_text(f,std::string("\xff\xc0",2)).missing_glyphs==2,"malformed UTF8 deterministic fallback");check(ag::layout_text(f,"Z").missing_glyphs==1,"missing atlas glyph fallback");
    rejects([&]{ag::layout_text(f,std::string(16385,'A'));});rejects([&]{ag::layout_text(f,std::string(5000,'\n'));});st.scale=0;rejects([&]{ag::layout_text(f,"A",st);});st={};st.clip=ag::TextClip{0,0,-1,5};rejects([&]{ag::layout_text(f,"A",st);});
    rejects([]{ag::read_bitmap_font({});});rejects([]{ag::read_bitmap_font(bytes("Define Ch ('A',);"));});rejects([]{ag::read_bitmap_font(bytes("Define Ch ('A'"));});rejects([]{ag::read_bitmap_font(bytes("Define Ch ('A');"));});
    for(const auto& bad:{"LayerSetUnknown Main 1;","LayerSetCharWidths Main ('A') (1,2);","LayerSetCharWidths Main ('AB') (1);","LayerSetCharWidths Main ('A') (-1);","LayerSetImageMap Main ('A') ((0,0,-1,1));","LayerSetAscent Main 99999999999999999999;","CreateLayer Main;","LayerSetImage Absent 'x';"})rejects([&]{ag::read_bitmap_font(bytes(script+bad));});
    for(auto n:{script.find("'atlas'")+3,script.find("((0,0")+5,script.size()-1})rejects([&]{ag::read_bitmap_font(bytes(script.substr(0,n)));});
    auto lim=ag::ReaderLimits{};lim.depth=0;rejects([&]{ag::read_bitmap_font(bytes(script),"budget",lim);});lim={};lim.properties=2;rejects([&]{ag::read_bitmap_font(bytes(script),"budget",lim);});lim={};lim.nodes=2;rejects([&]{ag::read_bitmap_font(bytes(script),"budget",lim);});lim={};lim.bytes=2;rejects([&]{ag::read_bitmap_font(bytes(script),"budget",lim);});
    auto second=script+"CreateLayer Shadow; LayerSetImage Shadow 'atlas'; LayerSetAscent Shadow 15; LayerSetPointSize Shadow 14; LayerSetCharWidths Shadow ('A') (10); LayerSetImageMap Shadow ('A') ((0,0,10,20));";auto multi=ag::read_bitmap_font(bytes(second));multi.layers[0].image=f.layers[0].image;multi.layers[1].image=f.layers[0].image;check(ag::layout_text(multi,"A").quads.size()==2,"multiple layer quads");
}
void corpus(const std::string& root){ag::AssetSource assets(root);auto manifest=ag::read_manifest(assets.read("data/data.xml"));std::size_t fonts=0;for(const auto& entry:manifest.entries)if(entry.kind=="Font"){
    auto f=ag::load_bitmap_font(assets,manifest,entry.id);++fonts;check(f.layers.size()==1,"corpus single layer");const auto& l=f.layers[0];check(l.image&&l.image->width>0&&l.image->height>0,"corpus atlas loaded");check(l.image->rgba.size()==std::size_t(l.image->width*l.image->height*4),"corpus pixels");bool transparent=false;for(std::size_t a=3;a<l.image->rgba.size();a+=4)transparent|=l.image->rgba[a]!=255;check(transparent,"corpus alpha present");
    std::size_t glyphs=0;for(const auto& g:l.glyphs)if(g.defined){++glyphs;check(g.width>=0&&g.x>=0&&g.y>=0&&g.x+g.w<=l.image->width&&g.y+g.h<=l.image->height,"corpus glyph bounds");}check(glyphs>70,"corpus glyph coverage");
    auto text=ag::layout_text(f,u8"Здоровье 123 Жизни Ёё",ag::TextStyle{});check(text.width>0&&!text.quads.empty(),"corpus Russian rendered");for(const auto& q:text.quads)for(const auto& v:q.vertices)check(std::isfinite(v.x)&&std::isfinite(v.y)&&v.u>=0&&v.u<=1&&v.v>=0&&v.v<=1,"corpus UVs");
    std::cout<<entry.id<<" glyphs="<<glyphs<<" ascent="<<f.ascent()<<" height="<<f.line_height()<<" atlas="<<l.image->width<<"x"<<l.image->height<<'\n';
}check(fonts==8,"eight manifest fonts");auto db=ag::read_dtm(assets.read("data/Resources.dtm"));auto font=ag::load_bitmap_font(assets,manifest,"FONT_TUTORIAL");for(const auto& s:db.strings)if(s.key.rfind("tu_",0)==0){auto result=ag::layout_text(font,s.text.utf8);check(result.width>0&&!result.quads.empty(),"tutorial render "+s.key);if(result.missing_glyphs)std::cout<<s.key<<" missing_glyphs="<<result.missing_glyphs<<'\n';}
    rejects([&]{ag::load_bitmap_font(assets,manifest,"MISSING_FONT");});
}
}
int main(int argc,char** argv){try{if(argc==1)unit();else if(argc==3&&std::string(argv[1])=="--asset-root")corpus(argv[2]);else throw std::runtime_error("Usage: bitmap_font_tests [--asset-root ROOT]");std::cout<<"bitmap font checks="<<checks<<" PASS\n";return 0;}catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}}
