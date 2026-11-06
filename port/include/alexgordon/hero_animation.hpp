#pragma once
#include "alexgordon/camera.hpp"
#include "alexgordon/quad_renderer.hpp"
#include "alexgordon/resources.hpp"

namespace ag {
// Evidence-derived animation subset: recon/b4_animation_evidence.md.
struct HeroAnimationClip {
    std::string section, path;
    std::shared_ptr<const Image> image;
    int frames=0, duration_ticks=0;
    int sprite_x=0, sprite_y=0, flip_dx=0, flip_dy=0;
    int bounds_x=0, bounds_y=0, bounds_width=0, bounds_height=0;
    bool reverse=false;
    int frame_width() const;
    int frame_height() const;
};
HeroAnimationClip read_hero_animation_clip(const IniFile&,const std::string& section);
class HeroAnimationSet {
public:
    explicit HeroAnimationSet(const AssetSource&);
    const HeroAnimationClip& clip(const std::string& section) const;
private:
    std::map<std::string,HeroAnimationClip> clips_;
};
class HeroAnimationPlayer {
public:
    // Clip must outlive the player. Unchanged clip and actual loop/reverse flags
    // retain phase; clip-level reverse can force repeated resets (original rule).
    void select(const HeroAnimationClip&,bool loop=true,bool reverse=false,bool force=false);
    // 0x410140 changes fixed step without restarting animation phase. Duration
    // conversion explicitly uses nearest/even, independent of host rounding mode.
    void set_speed(float speed);
    float speed() const {return speed_;}
    bool tick(); // Once per recovered 10ms gameplay update; true at an endpoint.
    const HeroAnimationClip& clip() const;
    int frame() const {return position_>>10;}
    int fixed_position() const {return position_;}
    int fixed_step() const {return step_;}
    std::uint64_t cycles() const {return cycles_;}
    std::uint64_t previous_cycles() const {return previous_cycles_;}
    bool looping() const {return loop_;}
    bool reverse() const {return reverse_;}
private:
    const HeroAnimationClip* clip_=nullptr;
    int position_=0,length_=0,step_=0;
    std::uint64_t cycles_=0,previous_cycles_=0;
    bool loop_=true,reverse_=false;
    float speed_=1;
};
// Normal offsets, or the centered jump_double roll (0x4146f0). Rotation uses
// the tick-driven angle from 0x4126b0. Lighting and other effects remain separate.
DrawQuad make_hero_quad(const HeroAnimationClip&,int frame,double world_x,double world_y,
                        bool mirror_x,const Camera&,double angle_degrees=0,
                        double scale_x=1,double scale_y=1);
} // namespace ag
