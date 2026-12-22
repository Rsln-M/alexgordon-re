#pragma once
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/collision.hpp"
#include "alexgordon/scene.hpp"

namespace ag {
// Variant7 normal patrol subset; recon/b5e1_turtle_evidence.md. Portable
// labels, not ABI layouts. Combat: recon/b5e2_contact_evidence.md.
struct TurtleParameters {float accel=0,maximum_velocity=0,damp=0,gravity=0,idle_damp=0;};
TurtleParameters read_turtle_parameters(const IniFile&);
HeroAnimationClip read_turtle_clip(const IniFile&,const std::string& section);
class TurtleDefinitions {
public:
    explicit TurtleDefinitions(const AssetSource&);
    const HeroAnimationClip& idle(std::size_t n) const {return idle_.at(n);}
    const HeroAnimationClip& move() const {return move_;}
    const TurtleParameters& parameters() const {return parameters_;}
    const std::string& step_sound_name() const {return step_sound_name_;}
    std::uint32_t step_sound_period_ms() const {return step_sound_period_ms_;}
    std::uint32_t step_sound_offset_ms() const {return step_sound_offset_ms_;}
private:
    std::array<HeroAnimationClip,3> idle_;
    HeroAnimationClip move_;
    TurtleParameters parameters_;
    std::string step_sound_name_;
    std::uint32_t step_sound_period_ms_=0,step_sound_offset_ms_=0;
};
struct TurtleSpawn {
    std::size_t original_index=0;
    CollisionVec position;
    std::int16_t distance=0;
    std::uint32_t initial_delay_ms=0,idle_ms=0;
    bool mirrored=false;
};
std::vector<TurtleSpawn> decode_turtle_spawns(const ObjectScene&,bool skip_other_variants=false);
enum class TurtlePhase {Idle=3,Move=4,Defeated=16};
struct TurtleState {
    CollisionVec position,velocity;
    float left=0,right=0;
    int direction=-1;
    bool target_right=true,initial_delay=false,grounded=false;
    TurtlePhase phase=TurtlePhase::Idle;
    std::uint32_t timer_ms=0;
    std::uint64_t ticks=0,turns=0;
};
std::size_t turtle_idle(std::uint32_t& rng);
bool turtle_blocked(const CollisionWorld&,CollisionVec,CollisionBounds,int direction,float speed);
class TurtleSimulation {
public:
    void reset(const TurtleSpawn&,const TurtleDefinitions&,const CollisionWorld&,std::uint32_t& rng);
    void movement(const TurtleDefinitions&,const CollisionWorld&,std::uint32_t& rng);
    void collide_and_integrate(const CollisionWorld&);
    bool defeat(); // 0x44aa60/0x44a9f0; true once per fresh reset.
    const TurtleState& state() const {return state_;}
    const HeroAnimationPlayer& animation() const {return animation_;}
private:
    TurtleSpawn spawn_;
    TurtleState state_;
    HeroAnimationPlayer animation_;
    void idle(const TurtleDefinitions&,std::uint32_t& rng);
};
} // namespace ag
