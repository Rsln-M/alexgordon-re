#pragma once
#include "alexgordon/collision.hpp"
#include <cstdint>
#include <string>

namespace ag {
// Normal keyboard/static-WRF slice. Evidence and exclusions:
// recon/b4_movement_evidence.md; 0x4126b0/0x4131d0/0x41bf70.
struct HeroInput {
    int direction = 0; // -1/0/+1, after resolving simultaneous keys.
    bool jump = false, walk = false, crouch = false;
};
struct HeroState {
    CollisionVec position{}, velocity{};
    float angle_degrees = 0; // 0x4126b0: +/-8 per tick during jump_double.
    std::uint64_t tick = 0;
    unsigned ticks_since_floor = 0, boost_remaining = 0;
    bool airborne = false, double_jump = false, jumping = false;
    bool grounded = false, facing_left = false, ice = false;
    std::string animation = "stand";
};
class HeroSimulation {
public:
    explicit HeroSimulation(CollisionVec spawn = {});
    void reset(CollisionVec spawn);
    const HeroState& state() const { return state_; }
    // Tick-start animation advance is the caller's responsibility. Bounds are
    // from the CURRENT animation; state selection precedes collision.
    void movement(const HeroInput&);
    void collide_and_integrate(const CollisionWorld&, CollisionBounds);
private:
    HeroState state_;
    int previous_direction_ = 0;
    bool previous_jump_ = false;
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
