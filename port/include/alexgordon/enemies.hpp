#pragma once
#include "alexgordon/collision.hpp"
#include "alexgordon/hero.hpp"
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/level_scene.hpp"
#include "alexgordon/scene.hpp"
#include "alexgordon/turtle_combat.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace ag {

// B8c2 non-turtle cWarrior (1107), cFishWarrior (1119), cBombBird (1122),
// cBullet projectiles, and generalized cDynamicCoin (1118) drop helpers.
// Binary evidence: recon/b8c2_evidence.md.

struct EnemyCombatParams {
    float coll_damage = 1.0f;
    float impulse_vel = 3.0f;
    unsigned impulse_time_ms = 250;
    float damage_vel_x = 8.0f;
    float damage_vel_y = 8.0f;
    unsigned drop_min = 5;
    unsigned drop_delta = 7;
    int angle_start = 0;
    int angle_end = 180;
};

struct PeriodicSoundDef {
    std::string name;
    std::uint32_t period_ms = 0;
    std::uint32_t offset_ms = 0;
};

struct WarriorVariantDef {
    bool loaded = false;
    float scale = 1.0f;
    // Binary-verified cWarriorPreset (0x44f920):
    float gravity = 0.5f;             // +0x23c
    float accel = 0.5f;               // +0x240
    float max_velocity = 1.5f;        // +0x244
    float damp = 0.8f;                // +0x248
    float run_dist = 0.0f;            // +0x24c
    float run_accel = 0.5f;           // +0x250
    float max_run_velocity = 1.5f;    // +0x254
    float run_damp = 0.8f;            // +0x258
    float attack_dist = 0.0f;         // +0x25c
    float attack_delta = 0.0f;        // +0x260
    float attack_accel = 0.0f;        // +0x264
    float max_attack_velocity = 0.0f; // +0x268
    float attack_damp = 0.8f;         // +0x26c
    float attack_rotate = 0.0f;       // +0x270
    float attack_imp_x = 0.0f;        // +0x274
    float attack_imp_y = 0.0f;        // +0x278
    std::uint32_t attack_imp_time_ms = 0; // +0x27c
    float damage_power = 1.0f;        // +0x280
    float hit_dist = 0.0f;            // +0x284
    bool damage_on_contact = false;   // +0x288
    bool damage_on_attack = false;    // +0x289
    float idle_damp = 0.5f;           // +0x28c
    std::uint32_t throw_delay_ms = 0; // +0x290
    std::uint32_t hit_delay_ms = 0;   // +0x294
    float watch_dist = 0.0f;          // +0x298
    int throw_id = 0;                 // +0x29c
    float throw_dist = 0.0f;          // +0x2a0
    int throw_rapid = 0;              // +0x2a4
    float melee_vel_x = 8.0f;         // [param] damage_vel_x (e.g. beaver 20.0, dog 20.0)
    float melee_vel_y = 0.0f;         // [param] damage_vel_y (e.g. beaver -8.0)

    // All 18 animation clips loaded by 0x44f920:
    std::vector<HeroAnimationClip> idles; // idle0..idle3
    HeroAnimationClip move;
    std::optional<HeroAnimationClip> run;
    std::optional<HeroAnimationClip> attack_intro;
    std::optional<HeroAnimationClip> hit_prefix;
    std::optional<HeroAnimationClip> hit_start;
    std::optional<HeroAnimationClip> hit_process;
    std::optional<HeroAnimationClip> hit_postfix;
    std::optional<HeroAnimationClip> hit_delay;
    std::optional<HeroAnimationClip> attack_outro;
    std::optional<HeroAnimationClip> throw_in;
    std::optional<HeroAnimationClip> throw_out;
    std::optional<HeroAnimationClip> throw_delay;
    std::optional<HeroAnimationClip> sleep;
    std::optional<HeroAnimationClip> sleep_out;
    EnemyCombatParams combat;
    std::string sound_stun;
    std::string sound_attack;
    std::string sound_fire;
    std::string sound_sleep;
    PeriodicSoundDef snd_step; // 0x44f920 [snd_step]
    PeriodicSoundDef snd_run;  // 0x44f920 [snd_run]
};

struct FishWarriorVariantDef {
    bool loaded = false;
    float scale = 1.0f;
    // Binary-verified cFishPreset (0x443040 / 0x4438d0):
    float move_damp_x = 0.99f;       // +0x150
    float delay_damp_x = 0.9f;       // +0x154
    float velocity_x = 0.02f;        // +0x158
    float max_velocity_x = 0.7f;     // +0x160
    float boost_x = 0.1f;            // +0x168
    float max_boost_x = 5.0f;        // +0x16c
    float max_velocity_y = 1.5f;
    float damp_y = 0.9f;
    float attack_dist = 50.0f;       // +0x174
    float impulse_jump_x = 2.0f;     // +0x178
    float impulse_jump_y = 5.0f;     // +0x17c
    float jump_damp_x = 0.98f;       // +0x180
    float jump_damp_y = 0.98f;       // +0x184
    float start_jump = 0.2f;         // +0x188
    float finish_jump = -0.2f;       // +0x18c
    bool can_jump_attack = false;    // +0x190
    float delta_jump_attack = 0.0f;  // +0x192
    bool damage_on_contact = false;  // +0x194
    bool damage_on_jump = false;     // +0x195
    bool terrain_expl = false;       // +0x196
    HeroAnimationClip swim;
    std::optional<HeroAnimationClip> idle;
    std::optional<HeroAnimationClip> attack;
    std::optional<HeroAnimationClip> turn;
    EnemyCombatParams combat;
    std::string sound_stun;
    std::string sound_attack;
};

struct BombBirdVariantDef {
    bool loaded = false;
    float scale = 1.0f;
    float start_velocity = 1.5f; // +0x98
    float start_accel = 0.2f;    // +0x9c
    float idle_damp = 0.95f;     // +0xa0
    bool has_bomb = false;
    bool can_stomp = true;
    HeroAnimationClip fly_empty;
    std::optional<HeroAnimationClip> fly_bomb;
    EnemyCombatParams combat;
    std::string sound_stun;
    std::string sound_attack;
};

class EnemyDefinitions {
public:
    explicit EnemyDefinitions(const AssetSource&);
    const WarriorVariantDef& warrior(std::uint8_t variant) const;
    const FishWarriorVariantDef& fish_warrior(std::uint8_t variant) const;
    const BombBirdVariantDef& bomb_bird(std::uint8_t variant) const;
    const std::shared_ptr<const Image>& arrow_image() const { return arrow_image_; }
    const std::shared_ptr<const Image>& stone_image() const { return stone_image_; }
    const std::shared_ptr<const Image>& bomb_image() const { return bomb_image_; }
private:
    std::array<WarriorVariantDef, 9> warriors_;
    std::array<FishWarriorVariantDef, 5> fish_warriors_;
    std::array<BombBirdVariantDef, 4> bomb_birds_;
    std::shared_ptr<const Image> arrow_image_, stone_image_, bomb_image_;
};

// Generalized cDynamicCoin (1118) drop generator for non-turtle enemies & boxes.
std::vector<DropState> spawn_enemy_drops(CollisionVec center, const EnemyCombatParams&,
    unsigned lives, float health, std::uint32_t& motion_rng, std::uint32_t& kind_rng);

// cBullet projectiles (0x43e550 / 0x4401e0).
enum class BulletKind { Arrow = 2, Stone = 1, Bomb = 4 };

struct BulletState {
    BulletKind kind = BulletKind::Arrow;
    std::size_t owner_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionVec velocity;
    float gravity = 0.0f;
    float damp_x = 1.0f;
    float damp_y = 1.0f;
    float damage = 1.0f;
    bool mirrored = false;
    unsigned age_ticks = 0;
    unsigned max_age_ticks = 300;
    bool enabled = true;
    CollisionBounds bounds{-8.0f, -8.0f, 16.0f, 16.0f};
    std::shared_ptr<const Image> image;
};

void tick_bullet(BulletState&, const CollisionWorld&, float map_width, float map_height, std::string& out_sound);
bool bullet_hits_hero(BulletState&, const HeroState&, CollisionBounds hero_bounds, HeroDamage& out_damage);

// Non-turtle cWarrior (1107, tag 145 != 7).
struct WarriorSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    std::uint8_t variant = 0;
    CollisionVec position;
    std::int16_t distance = 0;
    std::uint32_t initial_delay_ms = 0;
    std::uint32_t idle_ms = 1000;
    bool mirrored = false;
};

// All 17 binary states of cWarrior::Update (0x44f080):
enum class WarriorPhase {
    Sleep = 0,
    SleepIn = 1,
    SleepOut = 2,
    Idle = 3,
    Move = 4,
    Run = 5,
    AttackIntro = 6,
    HitPrefix = 7,
    HitStart = 8,
    HitProcess = 9,
    HitPostfix = 10,
    HitDelay = 11,
    AttackOutro = 12,
    ThrowIn = 13,
    ThrowOut = 14,
    ThrowDelay = 15,
    Defeated = 16,
    Attack = HitStart,
    Throw = ThrowIn
};

struct WarriorEnemyState {
    WarriorSpawn spawn;
    CollisionVec position;
    CollisionVec velocity;
    float left = 0.0f, right = 0.0f;
    int direction = -1;            // +0x2b4 (-1 or +1)
    bool target_right = true;      // +0x2c8 (0=left, 1=right)
    bool initial_delay = false;    // +0x2b8
    bool grounded = false;
    bool fired_this_cycle = false;
    std::uint8_t aggro_mask = 0;   // +0x2cc
    std::uint8_t rapid_left = 0;   // +0x2c4
    bool spiky_contact = false;    // +0x233 (damage_on_contact || (damage_on_attack && 8..12))
    bool asleep_flag = false;      // +0x235 (phase == Sleep)
    bool frozen = false;           // +0x236 (0x441410 freeze powerup)
    bool sleep_powerup = false;    // +0x237 (0x441410 sleep powerup)
    WarriorPhase phase = WarriorPhase::Idle;
    std::uint32_t timer_ms = 0;       // +0x2b0
    std::uint32_t hit_start_ms = 0;   // +0x2d4
    std::uint32_t attack_cooldown_ms = 0;
    std::uint32_t step_sound_ms = 0;  // 0x44b460 [snd_step] periodic timer
    std::uint32_t run_sound_ms = 0;   // 0x44b360 / 0x44b170 [snd_run] periodic timer
    HeroAnimationPlayer animation;
};

std::vector<WarriorSpawn> decode_warrior_spawns(const ObjectScene&);
void reset_warrior(WarriorEnemyState&, const EnemyDefinitions&, const CollisionWorld&, std::uint32_t& rng);
void tick_warrior(WarriorEnemyState&, const EnemyDefinitions&, const CollisionWorld&,
    const HeroState&, CollisionBounds hero_bounds, float map_height, std::uint32_t& rng,
    std::vector<BulletState>& out_bullets, bool& out_melee_hit, HeroDamage& out_melee_damage,
    std::string& out_sound, bool freeze_active = false, bool sleep_active = false);
bool warrior_hero_contact(WarriorEnemyState&, const EnemyDefinitions&, const HeroState&,
    CollisionBounds hero_bounds, bool& out_defeated, float& out_bounce_vel,
    unsigned& out_bounce_ms, HeroDamage& out_damage, std::string& out_sound);
CollisionBounds warrior_bounds(const WarriorEnemyState&, const EnemyDefinitions&);

// cFishWarrior (1119).
struct FishWarriorSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    std::uint8_t variant = 0;
    CollisionVec position;
    std::int16_t distance = 0;        // tag 54 (+0x228)
    std::int16_t bob_amp = 0;         // tag 55 (+0x22a)
    std::uint32_t initial_delay_ms = 0; // tag 53 (+0x22c)
    std::uint16_t jump_scale = 100;   // tag 67 (+0x256)
    std::uint32_t idle_ms = 0;        // tag 140 (+0x24e)
    std::uint32_t cycle_ms = 1500;    // tag 141 (+0x250)
    std::uint16_t boost_dist = 0;     // tag 142 (+0x252)
    std::int16_t jump_amp = 0;        // tag 146 (+0x254)
};

enum class FishPhase {
    Stop = 0,
    Idle = 1,
    Delay = 2,
    TurnWait = 3,
    Swim = 4,
    JumpStart = 5,
    JumpFinish = 6,
    Defeated = 7,
    Lunge = JumpStart
};

struct FishWarriorState {
    FishWarriorSpawn spawn;
    CollisionVec position;
    CollisionVec velocity;
    float left = 0.0f, right = 0.0f;
    float jump_origin_y = 0.0f;   // +0x274
    int direction = 1;            // +0x268 (-1 or +1)
    bool turning = false;         // +0x1e8 == 2
    bool spiky_contact = false;   // +0x233
    bool frozen = false;          // +0x236
    bool sleep_powerup = false;   // +0x237
    FishPhase phase = FishPhase::Swim;
    std::uint32_t timer_ms = 0;       // +0x25c
    std::uint32_t bob_phase_ms = 0;   // +0x270
    std::uint32_t attack_cooldown_ms = 0;
    HeroAnimationPlayer animation;
};

std::vector<FishWarriorSpawn> decode_fish_warrior_spawns(const ObjectScene&);
void reset_fish_warrior(FishWarriorState&, const EnemyDefinitions&);
void tick_fish_warrior(FishWarriorState&, const EnemyDefinitions&, const CollisionWorld&,
    const HeroState&, CollisionBounds hero_bounds, float map_height, std::string& out_sound,
    bool freeze_active = false, bool sleep_active = false);
bool fish_warrior_hero_contact(FishWarriorState&, const EnemyDefinitions&, const HeroState&,
    CollisionBounds hero_bounds, bool& out_defeated, float& out_bounce_vel,
    unsigned& out_bounce_ms, HeroDamage& out_damage, std::string& out_sound);
CollisionBounds fish_warrior_bounds(const FishWarriorState&, const EnemyDefinitions&);

// cBombBird (1122).
struct BombBirdSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    std::uint8_t variant = 0;
    CollisionVec position;
    std::int16_t distance = 0;
    std::int16_t bob_amp = 30;
    std::uint32_t respawn_ms = 0;
    std::uint32_t cycle_ms = 3000;
};

enum class BombBirdPhase { Waiting = 0, Flying = 1, Defeated = 2 };

struct BombBirdState {
    BombBirdSpawn spawn;
    CollisionVec position;
    CollisionVec velocity;
    int direction = 1;
    bool active = true;
    bool carrying_bomb = false;
    bool frozen = false;          // +0x236
    bool sleep_powerup = false;   // +0x237
    BombBirdPhase phase = BombBirdPhase::Flying;
    std::uint32_t timer_ms = 0;
    std::uint32_t bob_phase_ms = 0;
    HeroAnimationPlayer animation;
};

std::vector<BombBirdSpawn> decode_bomb_bird_spawns(const ObjectScene&);
void reset_bomb_bird(BombBirdState&, const EnemyDefinitions&, float map_width);
void tick_bomb_bird(BombBirdState&, const EnemyDefinitions&, const HeroState&,
    float map_width, float map_height, std::vector<BulletState>& out_bullets, std::string& out_sound,
    bool freeze_active = false, bool sleep_active = false);
bool bomb_bird_hero_contact(BombBirdState&, const EnemyDefinitions&, const HeroState&,
    CollisionBounds hero_bounds, bool& out_defeated, float& out_bounce_vel,
    unsigned& out_bounce_ms, HeroDamage& out_damage, std::string& out_sound);
CollisionBounds bomb_bird_bounds(const BombBirdState&, const EnemyDefinitions&);

} // namespace ag
