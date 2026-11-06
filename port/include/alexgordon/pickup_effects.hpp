#pragma once
#include "alexgordon/level_session.hpp"

namespace ag {
struct PickupEffectTargets {
    CameraPoint score{45,24},life{75,572},health{75,572},star{430,24};
};
PickupEffectTargets read_pickup_effect_targets(const IniFile&);
struct PickupFlight {
    HeroAnimationClip clip;
    CameraPoint position,target;
    float angle=0,speed=0;
    unsigned elapsed_ms=0;
    int fixed_position=0;
    bool slow=false;
};
struct PickupArrival {
    unsigned kind=0,age_ms=0,lifetime_ms=0;
    float x=0,y=0,vx=0,vy=0;
};
// Screen-space flying collection sprites, independent of reward/contact state.
// Evidence: recon/b6c_pickup_results.md, 0x47db80/0x42bcb0/0x42be50.
// HUD anchors come from game_menu.ini; health/life share the life target.
class PickupEffects {
public:
    explicit PickupEffects(PickupEffectTargets targets={}) : targets_(targets) {}
    PickupEffects(const AssetSource&,PickupEffectTargets);
    void reset() { flights_.clear();arrivals_.clear();rng_=1; }
    void collect(const LevelSession&,const Camera& at_contact);
    void spawn(std::uint8_t kind,const HeroAnimationClip&,int frame,CameraPoint screen);
    void tick(); // Exactly once per gameplay update; host pause freezes this too.
    const std::vector<PickupFlight>& flights() const {return flights_;}
    const std::vector<PickupArrival>& arrivals() const {return arrivals_;}
    std::vector<DrawQuad> quads() const;
private:
    PickupEffectTargets targets_;
    std::vector<PickupFlight> flights_;
    std::vector<PickupArrival> arrivals_;
    std::array<std::shared_ptr<const Image>,3> arrival_images_;
    std::uint32_t rng_=1; // Independent visual subset; original shared seed unknown.
    unsigned random();
    CollisionVec radial(float);
    void arrive(CameraPoint);
};
} // namespace ag
