#pragma once
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/scene.hpp"

namespace ag {
// B5c1 subset of the 0x4101c0 table and 0x45b370 definition loader.
// Confidence: high for selected kinds/fields; fresh static evidence is in
// recon/b5c1_evidence_02.json. This does not establish runtime equivalence.
struct PickupDefinition {
    std::uint8_t kind=0;
    std::uint16_t score=0;
    HeroAnimationClip animation;
};
PickupDefinition read_pickup_definition(const IniFile&,std::uint8_t kind);
class PickupDefinitions {
public:
    explicit PickupDefinitions(const AssetSource&);
    const PickupDefinition& definition(std::uint8_t kind) const;
private:
    std::map<std::uint8_t,PickupDefinition> definitions_;
};
struct PickupSpawn {
    std::size_t original_index=0;
    std::uint8_t kind=0;
    std::uint16_t star_id=0;
    float x=0,y=0;
};
// Type1103 only. Original identities are retained. Tags75/157 select byte kind
// and ushort star identity (0x45b650); absent values default to zero
// (0x45b450). Map1-1's four kinds plus reachable life drops are supported. Malformed values,
// unsupported kinds and missing/nonfinite positions reject as portable policy.
std::vector<PickupSpawn> decode_pickup_spawns(const ObjectScene&);
} // namespace ag
