#pragma once
#include "alexgordon/hero.hpp"
#include "alexgordon/quad_renderer.hpp"
#include <map>

namespace ag {
// B7d portable UI policy, not recovered original-game behavior.
enum class TouchAction { None, Left, Right, Up, Down, Jump, Walk, Crouch };
struct TouchButton { TouchAction action; float x,y,w,h; };
class TouchInput {
public:
    using Finger=std::pair<std::int64_t,std::int64_t>; // device + pointer identity
    static const std::array<TouchButton,7>& buttons();
    void down(Finger,Point,bool gameplay);
    void move(Finger,Point);
    void up(Finger);
    // Retain blocked identities until release; old fingers cannot rearm.
    void reset();
    void prefer(int direction) { if(direction) preferred_=direction; }
    HeroInput merge(HeroInput keyboard,bool left,bool right) const;
    bool held() const { return !fingers_.empty(); }
    bool pressed(TouchAction) const;
    std::vector<DrawQuad> quads() const;
private:
    struct Contact { TouchAction action; bool blocked; };
    std::map<Finger,Contact> fingers_;
    int preferred_=1;
    static TouchAction hit(Point);
};
} // namespace ag
