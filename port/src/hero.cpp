#include "alexgordon/hero.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>

namespace ag {
HeroSimulation::HeroSimulation(CollisionVec spawn) { reset(spawn); }
void HeroSimulation::reset(CollisionVec spawn) {
    if (!std::isfinite(spawn.x) || !std::isfinite(spawn.y))
        throw std::runtime_error("Nonfinite hero spawn");
    state_ = {}; state_.position = spawn;
    previous_direction_ = 0; previous_jump_ = false;
}
void HeroSimulation::movement(const HeroInput& input) {
    if (input.direction < -1 || input.direction > 1)
        throw std::runtime_error("Hero direction must be -1, 0 or 1");
    auto& s = state_;
    // 0x414420: six-tick floor grace and immediate recovery after contact.
    if (!s.airborne) { if (s.ticks_since_floor > 6) s.airborne = true; }
    else if (!s.ticks_since_floor) s.airborne = false;
    if (input.direction) s.facing_left = input.direction < 0;
    const double damping = s.ice ? .99 : .9;
    s.velocity.x = static_cast<float>(s.velocity.x * damping);
    s.velocity.y = static_cast<float>(s.velocity.y * damping);
    if (!s.ice && input.direction != previous_direction_) s.velocity.x = 0;
    // 0x4132f8..0x413438 and 0x41fa00. No acceleration once |vx|>=cap.
    const float cap = s.airborne ? 3.f : input.crouch ? .75f : input.walk ? 1.5f : 3.f;
    const double acceleration = !s.airborne && (input.walk || input.crouch) ? .1 : 1.;
    const double surface = !s.airborne && s.ice ? .04 : 1.;
    if (std::abs(s.velocity.x) < cap) {
        s.velocity.x = static_cast<float>(s.velocity.x + input.direction * acceleration * surface);
        if (s.velocity.x > cap) s.velocity.x = cap;
        else if (s.velocity.x < -cap) s.velocity.x = -cap;
    }
    s.velocity.y = static_cast<float>(s.velocity.y + .6);
    if (!s.airborne && s.velocity.y > 0) s.jumping = false;
    const bool jump_edge = input.jump && !previous_jump_;
    bool fresh_jump = false;
    if (!s.jumping) {
        if (input.jump && !s.airborne) {
            s.jumping = true; s.double_jump = false; s.boost_remaining = 50;
            s.velocity.y = static_cast<float>(s.velocity.y - 3.);
            s.animation = "jump_up"; fresh_jump = true;
        }
    } else {
        if (!s.double_jump && jump_edge && s.boost_remaining < 40) {
            s.double_jump = true; s.boost_remaining = 50;
            s.velocity.y = static_cast<float>(s.velocity.y - 2.);
            s.animation = "jump_double";
        }
        if (s.boost_remaining) {
            // 0x413575..0x4135e9: float intermediates, then divide by50.
            const float factor = s.double_jump ? -1.3f : -1.7f;
            const float numerator = static_cast<float>(s.boost_remaining) * factor;
            const float boost = numerator * (1.f / 50.f);
            s.velocity.y += boost; --s.boost_remaining;
        } else s.jumping = false;
    }
    if (!fresh_jump) {
        if (s.airborne && s.velocity.y > 0) s.animation = "jump_down";
        else if (!s.jumping) s.animation = input.direction ?
            (input.crouch ? "crouch" : input.walk ? "walk" : "run") : "stand";
    }
    // 0x4126b0 caps combined speed before collision, including normal slice.
    const float speed = std::sqrt(s.velocity.x*s.velocity.x+s.velocity.y*s.velocity.y);
    if (speed > 50) { s.velocity.x = s.velocity.x*50/speed; s.velocity.y = s.velocity.y*50/speed; }
    // 0x412efb..0x412f22: normal, unattached hero rotates only in state10.
    // The one-frame jump_double asset is rolled by this transform, not playback.
    s.angle_degrees = s.animation == "jump_double" ?
        s.angle_degrees + (s.facing_left ? 8.f : -8.f) : 0.f;
    if (s.ticks_since_floor < std::numeric_limits<unsigned>::max()) ++s.ticks_since_floor;
    previous_direction_ = input.direction; previous_jump_ = input.jump;
    ++s.tick;
}
void HeroSimulation::collide_and_integrate(const CollisionWorld& world, CollisionBounds bounds) {
    auto& s = state_;
    const auto result = world.solve(s.position, s.velocity, bounds);
    if (result.iteration_limit) throw std::runtime_error("Collision iteration limit reached");
    s.position = result.position; s.velocity = result.velocity;
    s.grounded = result.grounded; s.ice = false;
    for (const auto& contact : result.contacts) {
        if (contact.normal.y < -.2f) s.ticks_since_floor = 0;
        if (contact.flags & 4) s.ice = true;
    }
    // 0x412fd0 integrates the post-collision velocity without a dt multiplier.
    s.position.x += s.velocity.x; s.position.y += s.velocity.y;
}
std::uint64_t SimulationClock::advance(std::uint64_t ns) {
    const auto whole = ns / tick_ns;
    remainder_ += ns % tick_ns;
    const auto extra = remainder_ / tick_ns;
    remainder_ %= tick_ns;
    return whole + extra;
}
} // namespace ag
