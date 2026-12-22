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
// Binary evidence: 0x448980 (PostLoad), 0x406380 (inherited cInstance::Draw), 0x448db0 (Contact).
struct SpikeState {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    std::uint8_t variant = 0; // tag 145: 0, 1, 2
};

std::vector<SpikeState> decode_spikes(const AssetSource&, const ObjectScene&);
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
// Binary evidence: 0x449f40 (ReadTag jump table, recon/m1_trap_readtag.json),
// 0x449220 (PostLoad), 0x449310 (SpawnBullet), 0x449570 (Trigger), 0x449680 (Update), 0x4499e0 (Fire).
struct TrapSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    std::uint8_t variant = 0; // tag 145 (+0x284): 0..7
    std::int16_t watch_dx = 0; // tag 128 (+0x290)
    std::int16_t watch_dy = 0; // tag 129 (+0x292)
    std::int16_t shake_dx = 0; // tag 126 (+0x294)
    std::int16_t shake_dy = 0; // tag 127 (+0x296)
    std::int32_t respawn_ms = 0; // tag 120 (+0x29c)
    std::int32_t charge_ms = 0; // tag 121 (+0x2a0)
    std::int32_t shake_ms = 0; // tag 123 (+0x2a4)
    std::int32_t period_ms = 0; // tag 119 (+0x2a8)
    std::int32_t bullet_lifetime_ms = 0; // tag 122 (+0x2bc)
    std::int32_t start_delay_ms = 0; // tag 132 (+0x2c4)
    std::uint16_t ammo_count = 0; // tag 131 (+0x2c0)
    float proj_vx = 0.0f; // tag 124 (+0x2ac) / 100
    float proj_vy = 0.0f; // tag 125 (+0x2ae) / 100
    float proj_gx = 0.0f; // tag 112 (+0x2b4) / 100
    float proj_gy = 0.3f; // tag 113 (+0x2b6) / 100
    bool wait_for_bullet = true; // tag 130 (+0x29a) != 0
    bool respawnable = true;
};

struct TrapProjectile {
    bool active = false;
    CollisionVec position;
    CollisionVec velocity;
    CollisionBounds bounds;
    int age_ms = 0;
};

struct TrapState {
    TrapSpawn spawn;
    int phase = 3; // 0=InitDelay, 1=RespawnWait, 2=Charge, 3=Ready, 4=Shake, 5=Fired, 6=Done
    int timer_ms = 0;
    float visual_scale = 1.0f;
    CollisionVec shake_offset;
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
// Binary evidence: 0x475a30, 0x475bb0, 0x475f10, 0x476030, 0x4760c0, 0x477c30,
// 0x477c80, 0x477cd0, 0x477d80, 0x477e80, 0x477f10 (recon/m4_evidence.md).
struct RollingHazardSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    bool is_stone = false; // false = cRollingBarell (1112), true = cRollingStone (1111)
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    std::uint8_t variant = 0;       // tag 145 (+0x250)
    std::int16_t launch_vx_raw = 0; // tag 112 (+0x360), divided by 100.0
    std::int16_t launch_vy_raw = 0; // tag 113 (+0x362), divided by 100.0
    std::uint32_t ramp_ms = 0;      // tag 114 (+0x36c)
    std::uint32_t start_delay_ms = 0; // tag 53 (+0x364)
};

struct RollingHazardState {
    RollingHazardSpawn spawn;
    CollisionVec position;
    CollisionVec velocity;
    CollisionVec ramp_accel;
    float angle_degrees = 0.0f;
    bool active = false;
    bool enabled = true;
    std::uint32_t active_ramp_ms = 0;
    std::uint32_t ramp_timer_ms = 0;
    std::uint32_t rest_timer_ms = 0;
    std::uint32_t delay_timer_ms = 0;
};

std::vector<RollingHazardSpawn> decode_rolling_hazards(const AssetSource&, const ObjectScene&);
void reset_rolling_hazard(RollingHazardState&);
void tick_rolling_hazard(RollingHazardState&, const CollisionWorld&,
                         CollisionVec hero_center, std::vector<std::string>& out_sounds);
bool rolling_hazard_hits_hero(RollingHazardState&, CollisionBounds hero_bounds,
                              CollisionVec hero_velocity, HeroDamage& out_damage,
                              std::vector<std::string>& out_sounds);
bool rolling_hazard_hits_enemy(const RollingHazardState&, CollisionBounds enemy_bounds);

// --- cMine (1124) ---
// Binary evidence: 0x447c20, 0x447c50, 0x447cb0, 0x447d20, 0x447e80, 0x448070 (recon/m4_evidence.md).
struct MineSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::int32_t start_time_ms = 0; // tag 53 (+0x220)
    std::int16_t dx = 0;            // tag 54 (+0x218)
    std::int16_t dy = 0;            // tag 55 (+0x21a)
    std::int16_t period_x_ms = 0;   // tag 158 (+0x21c)
    std::int16_t period_y_ms = 0;   // tag 159 (+0x21e)
};

struct MineState {
    MineSpawn spawn;
    CollisionVec position;
    CollisionVec velocity;
    std::uint32_t timer_ms = 0;
    bool enabled = true;
    HeroAnimationPlayer animation;
};

std::vector<MineSpawn> decode_mines(const ObjectScene&);
void reset_mine(MineState&, const HazardDefinitions&);
void tick_mine(MineState&, const HazardDefinitions&);
bool mine_hits_target(const MineState&, CollisionBounds target_bounds);
void detonate_mine(MineState&, std::vector<std::string>& out_sounds);
bool mine_blast_hits(CollisionVec mine_center, CollisionBounds target_bounds, CollisionVec& out_impulse);
bool mine_hits_hero(MineState&, CollisionBounds hero_bounds,
                    HeroDamage& out_damage, std::vector<std::string>& out_sounds);

// --- Quad emission ---
void append_hazard_quads(const std::vector<SpikeState>&,
                         const std::vector<PressUnitState>&,
                         const std::vector<TrapState>&,
                         const std::vector<RollingHazardState>&,
                         const std::vector<MineState>&,
                         const Camera&,
                         std::vector<SceneActorQuad>& out);

} // namespace ag
