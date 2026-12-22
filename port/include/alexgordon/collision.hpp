#pragma once
#include "alexgordon/maps.hpp"
#include <vector>
#include <optional>

namespace ag {
struct CollisionVec { float x=0, y=0; };
struct CollisionBounds { float x=0, y=0, width=0, height=0; };
struct CollisionSegment {
    CollisionVec a, b;
    float extra=0; // Preserved WRF fifth float; no collision meaning assigned.
    std::uint8_t flags=0;
    std::size_t source_index=0;
};
struct CollisionContact {
    CollisionVec normal;
    float time=0; // Positive fraction of this tick; negative penetration distance.
    std::uint8_t flags=0;
    std::size_t segment=0;
};
struct CollisionResult {
    CollisionVec position, velocity;
    bool grounded=false, iteration_limit=false;
    std::vector<CollisionContact> contacts;
};
// Static WRF collision subset, evidence and portable policies in
// recon/b4_collision_evidence.md. No moving-object collision implementation.
class CollisionWorld {
public:
    explicit CollisionWorld(const WrfFile&);
    explicit CollisionWorld(std::vector<CollisionSegment>);
    const std::vector<CollisionSegment>& segments() const { return segments_; }
    // Swept line probes: 0x43b5b0/0x43ae50/0x438520. WRF subset only;
    // equal-time file order is provisional, as in solve().
    std::optional<CollisionContact> sweep_line(CollisionVec a,CollisionVec b,CollisionVec velocity,
        std::uint16_t mask=0x60,bool solid_only=false) const;
    // Collision stage only. Caller subsequently integrates position += velocity,
    // matching map stage order 0x40acc0 / hero 0x412fd0.
    CollisionResult solve(CollisionVec position, CollisionVec velocity,
        CollisionBounds bounds, std::uint16_t mask=0x60,
        float restitution=0, float friction=0, double restitution_decay=1) const;
    // Binary 0x4502b0 -> 0x40ba50: disable static WRF collision segments owned by a broken
    // cDestroySurface (setting bit 0x10), and restore original flags on level reset.
    std::size_t disable_segments_in_bounds(CollisionBounds box, float margin=6.0f);
    void reset_segment_flags();
private:
    std::vector<CollisionSegment> segments_;
    std::vector<std::uint8_t> initial_flags_;
};
} // namespace ag
