#pragma once
#include "alexgordon/maps.hpp"
#include <vector>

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
    // Collision stage only. Caller subsequently integrates position += velocity,
    // matching map stage order 0x40acc0 / hero 0x412fd0.
    CollisionResult solve(CollisionVec position, CollisionVec velocity,
        CollisionBounds bounds, std::uint16_t mask=0x60,
        float restitution=0, float friction=0) const;
private:
    std::vector<CollisionSegment> segments_;
};
} // namespace ag
