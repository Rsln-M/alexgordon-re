#pragma once
#include "alexgordon/hero.hpp"
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/scene.hpp"

namespace ag {
// B4 assembly of the normal hero/static-WRF slice. Other derived map objects
// remain B3 skips. See recon/b4_movement_evidence.md for conformance limits.
class HeroLevel {
public:
    HeroLevel(const AssetSource&,const MapFile&,const SceneData&,const std::string& map_path);
    void reset();
    void tick(const HeroInput&);
    const HeroState& state() const {return simulation_.state();}
    const HeroAnimationPlayer& animation() const {return player_;}
    std::size_t layer_index() const {return layer_;}
    std::size_t instance_index() const {return instance_;}
    std::size_t segment_count() const {return world_.segments().size();}
    DrawQuad quad(const Camera&) const;
    std::string trace_row() const;
private:
    CollisionWorld world_;
    HeroAnimationSet animations_;
    HeroAnimationPlayer player_;
    HeroSimulation simulation_;
    CollisionVec spawn_;
    std::size_t layer_=0,instance_=0;
};
HeroInput demonstration_input(std::uint64_t tick);
} // namespace ag
