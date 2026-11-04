#pragma once
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/scene.hpp"

namespace ag {
HeroAnimationClip read_checkpoint_clip(const IniFile&,std::size_t index);
// B5c2: 0x4591a0 preset order, 0x458f60 initialization, 0x458fe0 tick,
// 0x459090 contact. Fresh static evidence: recon/b5c2_evidence_01.json.
// No original-runtime comparison or death/restart semantics are claimed.
class CheckpointDefinitions {
public:
    explicit CheckpointDefinitions(const AssetSource&);
    const HeroAnimationClip& clip(std::size_t index) const {return clips_.at(index);}
private:
    std::array<HeroAnimationClip,8> clips_;
};
struct CheckpointSpawn {
    std::size_t original_index=0;
    float x=0,y=0;
};
std::vector<CheckpointSpawn> decode_checkpoint_spawns(const ObjectScene&);
// Game-code selection at 0x45900e..0x45906e. Shared original seed/other
// consumers are unknown; the portable session explicitly seeds its subset at1.
std::size_t checkpoint_idle(std::uint32_t& rng);
void tick_checkpoint(HeroAnimationPlayer&,bool activated,const CheckpointDefinitions&,std::uint32_t& rng);
bool activate_checkpoint(HeroAnimationPlayer&,bool& activated,std::uint16_t contacting_type,const CheckpointDefinitions&);
} // namespace ag
