#pragma once
#include "alexgordon/collision.hpp"
#include <cstdint>
#include <string>

namespace ag {
// Keyboard/static-WRF/water/damage slice. Evidence and exclusions:
// recon/b4_movement_evidence.md; recon/b5d1_hazard_evidence.md;
// 0x4126b0/0x4131d0/0x413900/0x41d250; recon/b5d2_lifecycle_evidence.md.
struct HeroInput {
    int direction = 0; // -1/0/+1, after resolving simultaneous keys.
    bool jump = false, walk = false, crouch = false;
    int vertical = 0; // Portable keyboard up/down (-1/+1); swimming only.
};
// Controller subset: 0x47d9a0, setters 0x4108d0/0x410840.
struct HeroVitals {
    float health=4, maximum_health=5, air=0, maximum_air=40000;
};
struct HeroEnvironment {
    std::uint8_t map_flags=0;
    CollisionBounds bounds{-20,-130,40,130}; // Current animation, unscaled.
    CollisionBounds swim_bounds{-56,-67,130,40}; // Loaded swim definition in HeroLevel.
    bool animation_ended=false; // cycles != previous_cycles, after tick-start advance.
    bool protection=false; // Controller +0x14, false for supported normal session.
    CollisionBounds normal_bounds{-20,-130,40,130};
    bool entrance_ready=false; // 0x410940: selected entrance is state3.
};
struct HeroDamage {
    float delta=0;
    CollisionVec impulse{};
    std::uint16_t source_type=0;
    std::uint8_t source_state=0;
    bool protection=false;
};
bool hero_water_at(std::uint8_t flags,float y,CollisionBounds,bool midpoint=false);
struct HeroState {
    CollisionVec position{}, velocity{};
    float angle_degrees = 0; // 0x4126b0: +/-8 per tick during jump_double.
    std::uint64_t tick = 0;
    unsigned ticks_since_floor = 0, boost_remaining = 0;
    unsigned boost_total = 50;
    CollisionVec boost_impulse{0,-1.7f};
    bool airborne = false, double_jump = false, jumping = false;
    bool grounded = false, facing_left = false, ice = false;
    bool climbing = false, climbing_rope = false, climb_moving = false;
    std::string animation = "stand";
    bool swimming=false, in_water=false, previous_water=false;
    bool animation_loop=true, animation_reverse=false;
    bool damage_pending=false, death_requested=false;
    bool death_complete=false; // state2: one die endpoint consumed, 0x412b4a.
    unsigned immunity_ticks=0, swim_boost=0;
    int flash_phase=0;
    std::uint64_t damage_count=0;
    float scale_x=1,scale_y=1,animation_speed=1;
    unsigned win_phase=0,win_wait=0; // 0x4126b0 states0..4; normal entrance flow.
    bool win_complete=false;
};
class HeroSimulation {
public:
    explicit HeroSimulation(CollisionVec spawn = {});
    void reset(CollisionVec spawn,std::uint8_t map_flags=0);
    void respawn(CollisionVec spawn,std::uint8_t map_flags=0);
    const HeroState& state() const { return state_; }
    // Tick-start animation advance is the caller's responsibility. Bounds are
    // from the CURRENT animation; state selection precedes collision.
    void movement(const HeroInput&);
    void movement(const HeroInput&,const HeroEnvironment&,HeroVitals&);
    bool damage(HeroVitals&,const HeroDamage&);
    bool bounce(float velocity,unsigned milliseconds); // 0x440bf0 -> 0x41bed0.
    bool launch(CollisionVec impulse,unsigned milliseconds); // 0x470c30 -> 0x41bed0.
    void apply_platform_carry(CollisionVec delta);
    void set_climbing(bool active,bool is_rope=false);
    void drive_climb(CollisionVec velocity,const std::string& animation,bool facing_left,bool moving);
    void add_velocity(CollisionVec delta);
    bool begin_win(); // Hero contact0x41d3c0; no collectible/death eligibility gate.
    void collide_and_integrate(const CollisionWorld&, CollisionBounds);
private:
    HeroState state_;
    int previous_direction_ = 0;
    bool previous_jump_ = false;
    bool previous_crouch_ = false;
    void normal_movement(const HeroInput&,const HeroEnvironment&,HeroVitals&);
    void swim(const HeroInput&,const HeroEnvironment&,HeroVitals&);
};

// Integer nanosecond accumulator: no render-rate-dependent float arithmetic.
// Focus pauses/drop of host stalls are caller policies, not original timing.
class SimulationClock {
public:
    static constexpr std::uint64_t tick_ns = 10000000;
    std::uint64_t advance(std::uint64_t elapsed_ns);
    void clear() { remainder_ = 0; }
    std::uint64_t remainder() const { return remainder_; }
private:
    std::uint64_t remainder_ = 0;
};
} // namespace ag
