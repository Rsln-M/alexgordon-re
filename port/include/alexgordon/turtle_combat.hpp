#pragma once
#include "alexgordon/turtles.hpp"
#include "alexgordon/hero.hpp"

namespace ag {
// Normal variant7 only; addresses and numeric contract:
// recon/b5e2_contact_evidence.md. No warrior powerups or alternate attacks.
struct TurtleCombatParameters {
    float damage=0,bounce_velocity=0,damage_x=0,damage_y=0;
    unsigned bounce_ms=0,drop_min=0,drop_delta=0;
    int angle_start=0,angle_end=0;
};
TurtleCombatParameters read_turtle_combat(const IniFile&);
struct TurtleContactOutcome {bool defeat=false;HeroDamage damage;};
TurtleContactOutcome turtle_contact(CollisionVec turtle,CollisionBounds,
    const HeroState&,CollisionBounds,const TurtleCombatParameters&);
struct DropState {
    std::uint8_t kind=0;
    CollisionVec position,velocity;
    unsigned age=0,limit=1000;
    float gravity=.3f,restitution=1;
    bool enabled=true,owner=true,owner_touch=true;
};
std::uint8_t turtle_drop_kind(unsigned lives,float health,std::uint32_t& rng);
std::vector<DropState> turtle_drops(CollisionVec center,const TurtleCombatParameters&,
    unsigned lives,float health,std::uint32_t& motion_rng,std::uint32_t& kind_rng);
void drop_movement(DropState&,std::uint8_t map_flags);
void drop_integrate(DropState&,const CollisionWorld&,CollisionBounds);
bool drop_contact(DropState&); // true once when collected; owner touch ignored.
bool drop_visible(const DropState&);
} // namespace ag
