#include "alexgordon/touch_input.hpp"
#include <cmath>

namespace ag {
const std::array<TouchButton,7>& TouchInput::buttons() {
    static const std::array<TouchButton,7> b{{
        {TouchAction::Left,20,447,67,66},{TouchAction::Right,153,447,67,66},
        {TouchAction::Up,87,380,66,67},{TouchAction::Down,87,513,66,67},
        {TouchAction::Jump,680,470,100,100},{TouchAction::Walk,680,370,100,80},
        {TouchAction::Crouch,570,490,90,80}}};
    return b;
}
TouchAction TouchInput::hit(Point p) {
    if(p.inside&&std::isfinite(p.x)&&std::isfinite(p.y))
        for(const auto& b:buttons())if(p.x>=b.x&&p.y>=b.y&&p.x<b.x+b.w&&p.y<b.y+b.h)return b.action;
    return TouchAction::None;
}
void TouchInput::down(Finger id,Point p,bool gameplay) {
    if(fingers_.count(id))return;
    fingers_.emplace(id,Contact{TouchAction::None,!gameplay});move(id,p);
}
void TouchInput::move(Finger id,Point p) {
    auto it=fingers_.find(id);if(it==fingers_.end()||it->second.blocked)return;
    const auto next=hit(p);
    if(next!=it->second.action) {
        if(next==TouchAction::Left)prefer(-1);
        if(next==TouchAction::Right)prefer(1);
        it->second.action=next;
    }
}
void TouchInput::up(Finger id) {fingers_.erase(id);}
void TouchInput::reset() {for(auto& f:fingers_){f.second.action=TouchAction::None;f.second.blocked=true;}}
bool TouchInput::pressed(TouchAction a) const {
    for(const auto& f:fingers_)if(!f.second.blocked&&f.second.action==a)return true;
    return false;
}
HeroInput TouchInput::merge(HeroInput k,bool left,bool right) const {
    left=left||pressed(TouchAction::Left);right=right||pressed(TouchAction::Right);
    k.direction=left&&right?preferred_:right?1:left?-1:0;
    k.jump=k.jump||pressed(TouchAction::Jump);k.walk=k.walk||pressed(TouchAction::Walk);
    k.crouch=k.crouch||pressed(TouchAction::Crouch);
    const bool up=k.vertical<0||pressed(TouchAction::Up),down=k.vertical>0||pressed(TouchAction::Down);
    k.vertical=int(down)-int(up);return k;
}
std::vector<DrawQuad> TouchInput::quads() const {
    static const auto white=std::make_shared<const Image>(Image{1,1,{255,255,255,255}});
    std::vector<DrawQuad> out;
    auto rect=[&](float x,float y,float w,float h,std::array<std::uint8_t,4> color) {
        DrawQuad q;q.image=white;
        q.vertices={{{x,y,0,0,color},{x+w,y,1,0,color},{x+w,y+h,1,1,color},{x,y+h,0,1,color}}};out.push_back(q);
    };
    for(const auto& b:buttons()) {
        rect(b.x,b.y,b.w,b.h,pressed(b.action)?std::array<std::uint8_t,4>{70,170,240,190}:std::array<std::uint8_t,4>{25,40,60,125});
        // Pixel glyphs: arrows, J(ump), W(alk), C(rouch), independent of game fonts.
        const char* glyph=nullptr;
        switch(b.action) {
        case TouchAction::Left:glyph="0010001100111110110000100";break;
        case TouchAction::Right:glyph="0010000110111110011000100";break;
        case TouchAction::Up:glyph="0010001110111110010000100";break;
        case TouchAction::Down:glyph="0010000100111110111000100";break;
        case TouchAction::Jump:glyph="1111100010000101001001100";break;
        case TouchAction::Walk:glyph="1000110001101011010101010";break;
        case TouchAction::Crouch:glyph="0111110000100001000001111";break;
        default:break;
        }
        if(glyph)for(int i=0;i<25;++i)if(glyph[i]=='1')rect(b.x+b.w/2-15+(i%5)*6,b.y+b.h/2-15+(i/5)*6,6,6,{255,255,255,220});
    }
    return out;
}
} // namespace ag
