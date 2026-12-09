#pragma once
#include "alexgordon/collision.hpp"
#include "alexgordon/hero.hpp"
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/level_scene.hpp"
#include "alexgordon/scene.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace ag {

// B8c3 hazards, traps, and lose triggers:
// cSpike (206), cPressUnit (1110), cRollingStone (1111), cRollingBarell (1112),
// cTrap (1113), cMine (1124), and cLoseTrigger (1126).
// Binary evidence: recon/b8c3_evidence.md.

struct TrapVariantDef {
    std::string shake_sound;
    std::string fall_sound;
    std::string charge_sound;
    std::string land_sound;
    std::string start_sound;
};

class HazardDefinitions {
public:
    explicit HazardDefinitions(const AssetSource&);
    const TrapVariantDef& trap_variant(std::uint8_t variant) const;
    const HeroAnimationClip& mine_idle() const { return mine_idle_; }
    static constexpr std::size_t trap_variant_count = 8;
private:
    std::array<TrapVariantDef, trap_variant_count> trap_variants_;
    HeroAnimationClip mine_idle_;
};

// --- cSpike (206) ---
struct SpikeState {
    std::size_t original_index = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::uint8_t variant = 0; // tag 145: 0, 1, 2
};

std::vector<SpikeState> decode_spikes(const ObjectScene&);
bool spike_hits_hero(const SpikeState&, CollisionBounds hero_bounds, HeroDamage& out_damage);

// --- cPressUnit (1110) ---
struct PressUnitSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    std::int16_t dx = 0;
    std::int16_t dy = 0;
    std::uint16_t time_go_ms = 500;
    std::uint16_t time_back_ms = 2000;
    std::uint16_t time_wait_down_ms = 0;
    std::uint16_t time_wait_up_ms = 0;
    std::uint16_t delay_ms = 0;
    std::uint8_t start_phase = 0;
};

struct PressUnitState {
    PressUnitSpawn spawn;
    CollisionVec position;
    CollisionVec velocity;
    int phase = 0; // 0=WaitUp, 1=Go, 2=WaitDown, 3=Back
    int timer_ms = 0;
};

std::vector<PressUnitSpawn> decode_press_units(const AssetSource&, const ObjectScene&);
void reset_press_unit(PressUnitState&);
void tick_press_unit(PressUnitState&, std::vector<std::string>& out_sounds);
CollisionBounds press_unit_bounds(const PressUnitState&);

// --- cTrap (1113) ---
struct TrapSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    std::uint8_t variant = 0; // tag 145: 0..7
    std::int16_t watch_dx = 0;
    std::int16_t watch_dy = 0;
    std::int32_t respawn_ms = 0;
    std::int32_t charge_ms = 0;
    std::int32_t shake_ms = 0;
    std::int32_t period_ms = 0;
    std::int32_t start_delay_ms = 0;
    float proj_vx = 0.0f;
    float proj_vy = 0.0f;
    float proj_gx = 0.0f;
    float proj_gy = 0.3f;
    bool respawnable = true;
};

struct TrapProjectile {
    bool active = false;
    CollisionVec position;
    CollisionVec velocity;
    CollisionBounds bounds;
};

struct TrapState {
    TrapSpawn spawn;
    int phase = 3; // 0=InitDelay, 1=RespawnWait, 2=Charge, 3=Ready, 4=Shake, 5=Fired
    int timer_ms = 0;
    TrapProjectile projectile;
};

std::vector<TrapSpawn> decode_traps(const AssetSource&, const ObjectScene&);
void reset_trap(TrapState&);
void tick_trap(TrapState&, const HazardDefinitions&, const CollisionWorld&,
               CollisionVec hero_center, bool& out_hit_hero, HeroDamage& out_damage,
               CollisionBounds hero_bounds, std::vector<std::string>& out_sounds);

// --- cLoseTrigger (1126) ---
struct LoseTriggerState {
    std::size_t original_index = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
};

std::vector<LoseTriggerState> decode_lose_triggers(const ObjectScene&);
bool lose_trigger_hits_hero(const LoseTriggerState&, CollisionBounds hero_bounds);

// --- cRollingBarell (1112) & cRollingStone (1111) ---
struct RollingHazardSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    bool is_stone = false; // false = cRollingBarell (1112), true = cRollingStone (1111)
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    std::uint8_t variant = 0;
    std::int16_t watch_dx = 0;
    std::int16_t watch_dy = 0;
    std::uint32_t ramp_ms = 0;
    std::uint32_t start_delay_ms = 0;
};

struct RollingHazardState {
    RollingHazardSpawn spawn;
    CollisionVec position;
    CollisionVec velocity;
    float angle_degrees = 0.0f;
    bool active = false;
    bool enabled = true;
    int ramp_timer_ms = 0;
    int rest_timer_ms = 0;
    int delay_timer_ms = 0;
};

std::vector<RollingHazardSpawn> decode_rolling_hazards(const AssetSource&, const ObjectScene&);
void reset_rolling_hazard(RollingHazardState&);
void tick_rolling_hazard(RollingHazardState&, const CollisionWorld&,
                         CollisionVec hero_center, std::vector<std::string>& out_sounds);
bool rolling_hazard_hits_hero(RollingHazardState&, CollisionBounds hero_bounds,
                              CollisionVec hero_velocity, HeroDamage& out_damage,
                              std::vector<std::string>& out_sounds);

// --- cMine (1124) ---
struct MineSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::int32_t start_time_ms = 0;
    std::int16_t dx = 0;
    std::int16_t dy = 0;
    std::uint16_t period_ms = 5000;
};

struct MineState {
    MineSpawn spawn;
    CollisionVec position;
    CollisionVec velocity;
    int timer_ms = 0;
    bool enabled = true;
    HeroAnimationPlayer animation;
};

std::vector<MineSpawn> decode_mines(const ObjectScene&);
void reset_mine(MineState&, const HazardDefinitions&);
void tick_mine(MineState&, const HazardDefinitions&);
bool mine_hits_hero(MineState&, CollisionBounds hero_bounds,
                    HeroDamage& out_damage, std::vector<std::string>& out_sounds);

// --- Quad emission ---
void append_hazard_quads(const std::vector<PressUnitState>&,
                         const std::vector<TrapState>&,
                         const std::vector<RollingHazardState>&,
                         const std::vector<MineState>&,
                         const Camera&,
                         std::vector<SceneActorQuad>& out);

} // namespace ag
