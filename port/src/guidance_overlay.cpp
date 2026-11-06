#include "alexgordon/guidance_overlay.hpp"
#include <algorithm>
#include <array>
#include <sstream>

namespace ag {
namespace {
using Rows=std::array<std::uint8_t,7>;
// Each row is five pixels, high bit first. These compact portable glyphs are
// presentation policy, not game assets or reconstructed font data.
Rows glyph(char c) {
    switch(c) {
    case 'A':return {14,17,17,31,17,17,17};
    case 'B':return {30,17,17,30,17,17,30};
    case 'C':return {14,17,16,16,16,17,14};
    case 'D':return {30,17,17,17,17,17,30};
    case 'E':return {31,16,16,30,16,16,31};
    case 'F':return {31,16,16,30,16,16,16};
    case 'G':return {14,17,16,23,17,17,15};
    case 'H':return {17,17,17,31,17,17,17};
    case 'I':return {14,4,4,4,4,4,14};
    case 'J':return {7,2,2,2,18,18,12};
    case 'K':return {17,18,20,24,20,18,17};
    case 'L':return {16,16,16,16,16,16,31};
    case 'M':return {17,27,21,21,17,17,17};
    case 'N':return {17,25,21,19,17,17,17};
    case 'O':return {14,17,17,17,17,17,14};
    case 'P':return {30,17,17,30,16,16,16};
    case 'Q':return {14,17,17,17,21,18,13};
    case 'R':return {30,17,17,30,20,18,17};
    case 'S':return {15,16,16,14,1,1,30};
    case 'T':return {31,4,4,4,4,4,4};
    case 'U':return {17,17,17,17,17,17,14};
    case 'V':return {17,17,17,17,17,10,4};
    case 'W':return {17,17,17,21,21,21,10};
    case 'X':return {17,17,10,4,10,17,17};
    case 'Y':return {17,17,10,4,4,4,4};
    case 'Z':return {31,1,2,4,8,16,31};
    case '0':return {14,17,19,21,25,17,14};
    case '1':return {4,12,4,4,4,4,14};
    case '2':return {14,17,1,2,4,8,31};
    case '3':return {30,1,1,14,1,1,30};
    case '4':return {2,6,10,18,31,2,2};
    case '5':return {31,16,16,30,1,1,30};
    case '6':return {14,16,16,30,17,17,14};
    case '7':return {31,1,2,4,8,8,8};
    case '8':return {14,17,17,14,17,17,14};
    case '9':return {14,17,17,15,1,1,14};
    case '.':return {0,0,0,0,0,12,12};
    case ',':return {0,0,0,0,4,4,8};
    case ':':return {0,12,12,0,12,12,0};
    case ';':return {0,12,12,0,4,4,8};
    case '!':return {4,4,4,4,4,0,4};
    case '-':return {0,0,0,31,0,0,0};
    case '/':return {1,2,2,4,8,8,16};
    case '\'':return {4,4,8,0,0,0,0};
    case '(':return {2,4,8,8,8,4,2};
    case ')':return {8,4,2,2,2,4,8};
    case '+':return {0,4,4,31,4,4,0};
    case ' ':return {};
    default:return {14,17,1,2,4,0,4}; // Explicit visible fallback.
    }
}
std::shared_ptr<const Image> atlas() {
    static const auto image=[] {
        auto out=std::make_shared<Image>();out->width=96*6;out->height=7;
        out->rgba.resize(static_cast<std::size_t>(out->width*out->height*4),0);
        for(int c=32;c<128;++c) {
            const auto rows=glyph(static_cast<char>(c));
            for(int y=0;y<7;++y)for(int x=0;x<5;++x)if(rows[y]&(1U<<(4-x))) {
                const auto p=static_cast<std::size_t>((y*out->width+(c-32)*6+x)*4);
                for(int n=0;n<4;++n)out->rgba[p+n]=255;
            }
        }
        return std::shared_ptr<const Image>(out);
    }();return image;
}
std::shared_ptr<const Image> solid() {
    static const std::shared_ptr<const Image> image=std::make_shared<Image>(Image{1,1,{255,255,255,255}});
    return image;
}
DrawQuad rectangle(std::shared_ptr<const Image> image,float x,float y,float width,float height,
                   float u0,float v0,float u1,float v1,std::array<std::uint8_t,4> color) {
    DrawQuad q;q.image=std::move(image);
    q.vertices={QuadVertex{x,y,u0,v0,color},QuadVertex{x+width,y,u1,v0,color},
        QuadVertex{x+width,y+height,u1,v1,color},QuadVertex{x,y+height,u0,v1,color}};
    return q;
}
}
std::string portable_hint(std::string key) {
    if(key=="tu_money")return "SMART: COLLECT COINS FOR LATER UPGRADES. LEFT/RIGHT OR A/D MOVE. SPACE JUMPS; PRESS AGAIN FOR A DOUBLE JUMP.";
    if(key=="tu_turtle")return "SMART: JUMP OVER TURTLES OR LAND ON THEIR HEADS. TOUCHING THEIR SIDES CAN HURT ALEX.";
    if(key=="tu_exit")return "SMART: APPROACH THE DOOR TO FINISH THIS LEVEL.";
    if(key=="tu_water")return "SMART: SWIM WITH LEFT/RIGHT AND UP/DOWN, OR A/D AND W/S. WATCH YOUR AIR WHILE UNDERWATER.";
    if(key=="tu_checkpoint")return "SMART: PASS LUCKY TO SET A CHECKPOINT. AFTER LOSING A LIFE, ENTER RETRIES FROM THE LAST CHECKPOINT.";
    if(key=="tu_water_jump")return "SMART: NEAR THE WATER SURFACE, PRESS SPACE TO JUMP OUT.";
    if(key=="tu_hit")return "SMART: HEARTS RESTORE HEALTH. ENEMIES TAKE HEALTH AWAY; LOSING ALL HEALTH COSTS A LIFE.";
    if(key=="tu_star")return "SMART: COLLECT STARS. THEY ARE FOR BUYING BONUS LEVELS LATER.";
    return {};
}
std::vector<DrawQuad> guidance_overlay(std::string text) {
    // Bound layout work independently of arbitrary caller input. The renderer
    // never receives more than three rows of62 glyph cells.
    if(text.size()>4096)text.resize(4096);
    for(auto& c:text) {
        const auto byte=static_cast<unsigned char>(c);
        if(byte>='a'&&byte<='z')c=static_cast<char>(byte-'a'+'A');
        else if(byte>=128||(byte<32&&c!='\n'&&c!='\r'&&c!='\t'))c='?';
    }
    std::istringstream words(text);std::string word;std::vector<std::string> lines(1);bool clipped=false;
    while(words>>word) {
        if(!lines.back().empty()&&lines.back().size()+1+word.size()>62) {
            if(lines.size()==3){clipped=true;break;}
            lines.emplace_back();
        }
        if(!lines.back().empty())lines.back()+=' ';
        for(const auto c:word) {
            if(lines.back().size()==62) {
                if(lines.size()==3){clipped=true;break;}
                lines.emplace_back();
            }
            lines.back()+=c;
        }
        if(clipped)break;
    }
    if(lines.size()==1&&lines[0].empty())return {};
    if(clipped) {auto& last=lines.back();if(last.size()>59)last.resize(59);last+="...";}
    std::vector<DrawQuad> out;
    out.push_back(rectangle(solid(),12,504,776,84,0,0,1,1,{10,16,25,232}));
    const auto image=atlas();
    for(std::size_t row=0;row<lines.size();++row)for(std::size_t col=0;col<lines[row].size();++col) {
        const auto c=static_cast<unsigned char>(lines[row][col]);if(c==' ')continue;
        const float u=static_cast<float>((c-32)*6)/image->width;
        out.push_back(rectangle(image,24+12.f*col,516+20.f*row,10,14,u,0,u+5.f/image->width,1,{255,255,240,255}));
    }
    return out;
}
} // namespace ag
