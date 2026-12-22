#pragma once
#include "alexgordon/hero.hpp"
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/scene.hpp"
#include <functional>

namespace ag {
// Hero/static-WRF assembly, extended with B5d1 map water/damage. B5b definitions
// supply the single hero. See recon/b4_movement_evidence.md,
// recon/b5b_results.md and recon/b5d1_hazard_evidence.md for conformance limits.
class HeroLevel {
public:
    HeroLevel(const AssetSource&,const MapFile&,const SceneData&,const std::string& map_path);
    void reset();
    void respawn(CollisionVec,HeroVitals&); // Stored checkpoint, 0x47d9a0/0x412310.
    // 0x40acc0: movement/animation, object contacts, static WRF, integration.
    using ObjectContactStage=std::function<void(const HeroState&,const HeroAnimationClip&)>;
    void tick(const HeroInput&,const ObjectContactStage& = {});
    void tick(const HeroInput&,HeroVitals&,const ObjectContactStage& = {},bool entrance_ready=false,bool boots_protection=false);
    bool damage(HeroVitals& v,const HeroDamage& d) {return simulation_.damage(v,d);}
    bool bounce(float velocity,unsigned milliseconds);
    bool launch(CollisionVec impulse,unsigned milliseconds) {
        if(!simulation_.launch(impulse,milliseconds))return false;
        player_.select(animations_.clip(state().animation),false,false,true);return true;
    }
    void apply_platform_carry(CollisionVec delta) {simulation_.apply_platform_carry(delta);}
    void set_climbing(bool active,bool is_rope=false) {simulation_.set_climbing(active,is_rope);}
    void drive_climb(CollisionVec velocity,const std::string& animation,bool facing_left,bool moving) {
        simulation_.drive_climb(velocity,animation,facing_left,moving);
        player_.select(animations_.clip(state().animation),true,false);
    }
    void add_velocity(CollisionVec delta) {simulation_.add_velocity(delta);}
    bool begin_win() {
        if(!simulation_.begin_win())return false;
        player_.set_speed(1);return true; // 0x41d3c0 -> 0x410140, during contact.
    }
    const HeroState& state() const {return simulation_.state();}
    const HeroAnimationPlayer& animation() const {return player_;}
    std::size_t layer_index() const {return layer_;}
    std::size_t instance_index() const {return instance_;}
    std::size_t segment_count() const {return world_.segments().size();}
    const CollisionWorld& collision_world() const {return world_;}
    CollisionWorld& mutable_collision_world() {return world_;}
    DrawQuad quad(const Camera&) const;
    std::string trace_row() const;
private:
    CollisionWorld world_;
    HeroAnimationSet animations_;
    HeroAnimationPlayer player_;
    HeroSimulation simulation_;
    CollisionVec spawn_;
    std::uint8_t map_flags_=0;
    HeroVitals standalone_vitals_; // Only for standalone HeroLevel, not LevelSession.
    std::size_t layer_=0,instance_=0;
};
HeroInput demonstration_input(std::uint64_t tick);
} // namespace ag
