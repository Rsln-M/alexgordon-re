#pragma once
#include "alexgordon/collision.hpp"

namespace ag {
// B5c1 solid rectangles without physical response. Caller supplies the recovered
// registration order and initialized activity; see recon/b5c1_contact_evidence.md.
struct ObjectContactBody {
    std::size_t original_index=0;
    CollisionVec position,velocity;
    CollisionBounds bounds;
    bool solid=true;
    std::uint16_t category=0,interest=0,response=0;
    bool enabled=true,active=true;
};
struct ObjectContactEvent {std::size_t outer=0,counterpart=0;float time=0;};
// Events follow outer registration order, then stable ascending time. Each event
// represents counterpart callback first, outer callback second (0x439ed0).
// Rejects eligible one-sided/physical-response pairs; these are later slices.
// Invalid/nonfinite geometry, duplicate identities and overflow in evaluated
// contact arithmetic reject as portable safety policy, not original behavior.
std::vector<ObjectContactEvent> query_object_contacts(const std::vector<ObjectContactBody>&);
} // namespace ag
