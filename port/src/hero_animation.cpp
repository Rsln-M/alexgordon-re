#include "alexgordon/hero_animation.hpp"
#include "alexgordon/level_scene.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>

namespace ag {
namespace {
void validate(const HeroAnimationClip& c) {
    if(c.frames<1||c.frames>65535||c.duration_ticks<1||c.duration_ticks>65535)
        throw std::runtime_error("Hero animation "+c.section+": invalid frames/duration");
}
int animation_step(const HeroAnimationClip& c,float speed) {
    if(!std::isfinite(speed)||speed<=0)throw std::runtime_error("Invalid hero animation speed");
    // 0x410140 stores the float product before the original nearest/even
    // conversion. Reject unsupported integer overflow as portable reader policy.
    const float product=static_cast<float>(c.duration_ticks)*speed;
    if(!std::isfinite(product)||static_cast<double>(product)>std::numeric_limits<int>::max())
        throw std::runtime_error("Hero animation scaled duration exceeds integer range");
    const double lower=std::floor(product),fraction=static_cast<double>(product)-lower;
    const double rounded=lower+(fraction>.5||(fraction==.5&&std::fmod(lower,2)!=0)?1:0);
    const int duration=static_cast<int>(rounded);
    return duration>0?(c.frames<<10)/duration:0;
}
int field(const IniFile& ini,const std::string& section,const std::string& key) {
    auto text=ini.get(section,key);
    auto value=text&&!text->bytes.empty()?ini.integer(section,key):std::optional<std::int32_t>{};
    if(!value)value=ini.integer("default",key);
    const auto n=value.value_or(0);
    if(n < -32768 || n > 32767)throw std::runtime_error("Hero animation field outside int16: "+key);
    return n;
}
}
int HeroAnimationClip::frame_width() const {
    if(!image||image->width<=0)throw std::runtime_error("Hero animation image unavailable");
    return image->width;
}
int HeroAnimationClip::frame_height() const {
    if(!image||frames<1||image->height<=0||image->height%frames)
        throw std::runtime_error("Hero animation invalid vertical strip");
    return image->height/frames;
}
HeroAnimationClip read_hero_animation_clip(const IniFile& ini,const std::string& section) {
    HeroAnimationClip c;c.section=section;
    const auto path=ini.get(section,"name");
    if(!path||path->bytes.empty())throw std::runtime_error("Hero animation missing path: "+section);
    c.path=path->bytes;c.frames=field(ini,section,"frames");
    const int milliseconds=field(ini,section,"time");
    c.duration_ticks=milliseconds*100/1000;
    c.sprite_x=field(ini,section,"sprx");c.sprite_y=field(ini,section,"spry");
    c.flip_dx=field(ini,section,"flip_dx");c.flip_dy=field(ini,section,"flip_dy");
    c.bounds_x=field(ini,section,"bbx");c.bounds_y=field(ini,section,"bby");
    c.bounds_width=field(ini,section,"bbxs");c.bounds_height=field(ini,section,"bbys");
    c.reverse=static_cast<std::uint8_t>(field(ini,section,"reverse"))!=0;validate(c);return c;
}
HeroAnimationSet::HeroAnimationSet(const AssetSource& source) {
    const auto ini=read_ini(source.read("data/objects/hero/cat.ini"),"hero/cat.ini");
    for(const auto* section:{"stand","run","walk","crouch","brake","jump_up","jump_down","jump_double",
                            "swim","swim_idle","swim_idle_in","stair","v_rope","h_rope","d_rope",
                            "damage","die","win"}) {
        auto c=read_hero_animation_clip(ini,section);c.image=load_map_image(source,c.path).image;
        c.frame_width();c.frame_height();clips_.emplace(section,std::move(c));
    }
}
const HeroAnimationClip& HeroAnimationSet::clip(const std::string& section) const {
    const auto found=clips_.find(section);
    if(found==clips_.end())throw std::runtime_error("Unsupported hero animation: "+section);
    return found->second;
}
void HeroAnimationPlayer::select(const HeroAnimationClip& c,bool loop,bool reverse,bool force) {
    validate(c);
    if(!force&&clip_==&c&&loop_==loop&&reverse_==reverse)return;
    clip_=&c;loop_=loop;reverse_=reverse||c.reverse;
    length_=c.frames<<10;step_=animation_step(c,speed_);
    position_=reverse_?length_-1:0;cycles_=0;previous_cycles_=0;
}
void HeroAnimationPlayer::set_speed(float speed) {
    if(!std::isfinite(speed)||speed<=0)throw std::runtime_error("Invalid hero animation speed");
    const int step=clip_?animation_step(*clip_,speed):0;
    speed_=speed;step_=step;
}
const HeroAnimationClip& HeroAnimationPlayer::clip() const {
    if(!clip_)throw std::runtime_error("Hero animation has not been selected");
    return *clip_;
}
bool HeroAnimationPlayer::tick() {
    clip();previous_cycles_=cycles_;
    if(reverse_) {
        position_-=step_;
        if(position_>=0)return false;
        position_=loop_?position_+length_:0;
    } else {
        position_+=step_;
        if(position_<length_)return false;
        position_=loop_?position_-length_:length_-1;
    }
    ++cycles_;return true;
}
DrawQuad make_hero_quad(const HeroAnimationClip& c,int frame,double x,double y,
                        bool mirror,const Camera& camera,double angle_degrees,double scale_x,double scale_y) {
    validate(c);if(frame<0||frame>=c.frames||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(angle_degrees)||
                  !std::isfinite(scale_x)||!std::isfinite(scale_y)||scale_x<=0||scale_y<=0)
        throw std::runtime_error("Invalid hero frame/position");
    const int width=c.frame_width(),height=c.frame_height();
    const double offset_x=mirror?c.flip_dx+2*c.bounds_x+c.bounds_width-c.sprite_x-width:c.sprite_x;
    // 0x4146f0 state10 uses a centered frame at (x,y-bounds_height/2),
    // independent of sprx/spry and mirror corrections, including at angle0.
    const bool roll=c.section=="jump_double";
    // Hero +0x214 is zero (0x411960), so 0x4015e0 scales presentation offsets
    // and extents while retaining the animation's interaction bounds.
    const double left=(roll?-width*.5:offset_x)*scale_x,top=(roll?-height*.5:c.sprite_y)*scale_y;
    const double pivot_y=roll?y-c.bounds_height*.5:y;
    const double radians=angle_degrees*3.14159265358979323846/180.;
    const double cosine=std::cos(radians),sine=std::sin(radians);
    const std::array<CameraPoint,4> local{{{left,top},{left+width*scale_x,top},
        {left+width*scale_x,top+height*scale_y},{left,top+height*scale_y}}};
    const float u0=mirror?1.f:0.f,u1=mirror?0.f:1.f;
    const float v0=static_cast<float>(frame)/c.frames,v1=static_cast<float>(frame+1)/c.frames;
    DrawQuad q;q.image=c.image;
    const std::array<std::array<float,2>,4> uv{{{u0,v0},{u1,v0},{u1,v1},{u0,v1}}};
    for(std::size_t i=0;i<local.size();++i) {
        const auto point=camera.world_to_screen(x+local[i].x*cosine+local[i].y*sine,
            pivot_y-local[i].x*sine+local[i].y*cosine);
        q.vertices[i]=QuadVertex{static_cast<float>(point.x),static_cast<float>(point.y),uv[i][0],uv[i][1]};
    }
    return q;
}
} // namespace ag
