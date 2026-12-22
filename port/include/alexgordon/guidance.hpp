#pragma once
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/level_scene.hpp"
#include "alexgordon/collision.hpp"

namespace ag {
struct GuidanceSpawn {
    std::size_t original_index=0,layer=0;
    std::uint16_t type=0;
    CollisionVec position;
    CollisionBounds bounds;
    std::string key,text;
    std::optional<std::size_t> folder;
};
std::vector<GuidanceSpawn> decode_guidance_spawns(const ObjectScene&);
// Strict rectangle overlap: 0x428d50; tutorial expansion 0x4783f0.
bool guidance_overlap(const GuidanceSpawn&,CollisionVec,CollisionBounds,float expansion=0);
struct TutorialActor {
    GuidanceSpawn spawn;
    HeroAnimationPlayer animation;
    bool visible=false;
    unsigned clip=0;
};
struct SecretActor {GuidanceSpawn spawn;bool enabled=true;};
// Evidence/confidence: recon/b5f2_guidance_evidence.md, high for local numeric
// rules. Separate RNG seed1 is portable policy; original global stream unknown.
// Non-solid markers have a separate source-order update list so existing solid
// contact ordering and trace schemas are retained. Original grid order remains
// a limitation when multiple tutorial regions overlap.
class GuidanceSystem {
public:
    GuidanceSystem(const AssetSource&,const ObjectScene&);
    void reset();
    void restore_secrets(const std::vector<std::uint32_t>&); // Validated source IDs, portable saves.
    void clear_events() {secret_events_.clear();}
    void tick(CollisionVec hero,CollisionBounds,const Camera&);
    const std::vector<TutorialActor>& tutorials() const {return tutorials_;}
    const std::vector<SecretActor>& secrets() const {return secrets_;}
    const GuidanceSpawn* prompt() const;
    const std::vector<std::size_t>& secret_events() const {return secret_events_;}
    unsigned secret_count() const {return secret_count_;}
    unsigned prompt_ticks() const {return prompt_ticks_;}
    std::uint32_t rng() const {return rng_;}
    std::vector<SceneActorQuad> quads(const Camera&) const;
    std::string trace_row() const;
private:
    std::array<HeroAnimationClip,10> clips_;
    std::vector<TutorialActor> tutorials_;
    std::vector<SecretActor> secrets_;
    std::vector<std::size_t> secret_events_;
    std::optional<std::size_t> prompt_;
    unsigned prompt_ticks_=0,secret_count_=0;
    std::uint32_t rng_=1;
};
} // namespace ag
