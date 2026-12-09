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

struct WarriorVariantDef {
    bool loaded = false;
    float scale = 1.0f;
    float accel = 0.5f;
    float max_velocity = 1.5f;
    float damp = 0.8f;
    float gravity = 0.5f;
    float idle_damp = 0.5f;
    float run_accel = 0.5f;
    float max_run_velocity = 1.5f;
    float run_damp = 0.8f;
    float attack_dist = 0.0f;
    float hit_dist = 0.0f;
    float watch_dist = 0.0f;
    float throw_dist = 0.0f;
    int throw_id = 0;
    int throw_rapid = 0;
    bool damage_on_contact = false;
    std::optional<HeroAnimationClip> sleep;
    std::optional<HeroAnimationClip> sleep_out;
    std::vector<HeroAnimationClip> idles;
    HeroAnimationClip move;
    std::optional<HeroAnimationClip> run;
    std::optional<HeroAnimationClip> hit_start;
    std::optional<HeroAnimationClip> hit_process;
    std::optional<HeroAnimationClip> throw_in;
    std::optional<HeroAnimationClip> throw_out;
    EnemyCombatParams combat;
    std::string sound_stun;
    std::string sound_attack;
    std::string sound_fire;
};

struct FishWarriorVariantDef {
    bool loaded = false;
    float scale = 1.0f;
    float move_damp_x = 0.99f;
    float delay_damp_x = 0.9f;
    float max_velocity_x = 0.7f;
    float max_velocity_y = 1.5f;
    float damp_y = 0.9f;
    float attack_dist = 50.0f;
    float jump_damp_x = 0.98f;
    float jump_damp_y = 0.98f;
    bool can_jump_attack = false;
    bool damage_on_contact = false;
    float delta_jump_attack = 0.0f;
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
    float start_accel = 0.2f;
    float idle_damp = 0.95f;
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

enum class WarriorPhase { Sleep = 0, Idle = 3, Move = 4, Attack = 8, Throw = 13, Defeated = 16 };

struct WarriorEnemyState {
    WarriorSpawn spawn;
    CollisionVec position;
    CollisionVec velocity;
    float left = 0.0f, right = 0.0f;
    int direction = -1;
    bool target_right = true;
    bool initial_delay = false;
    bool grounded = false;
    bool fired_this_cycle = false;
    WarriorPhase phase = WarriorPhase::Idle;
    std::uint32_t timer_ms = 0;
    std::uint32_t attack_cooldown_ms = 0;
    HeroAnimationPlayer animation;
};

std::vector<WarriorSpawn> decode_warrior_spawns(const ObjectScene&);
void reset_warrior(WarriorEnemyState&, const EnemyDefinitions&, const CollisionWorld&, std::uint32_t& rng);
void tick_warrior(WarriorEnemyState&, const EnemyDefinitions&, const CollisionWorld&,
    const HeroState&, float map_height, std::uint32_t& rng,
    std::vector<BulletState>& out_bullets, std::string& out_sound);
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
    std::int16_t distance = 0;
    std::int16_t bob_amp = 0;
    std::uint32_t initial_delay_ms = 0;
    std::uint32_t idle_ms = 0;
    std::uint32_t cycle_ms = 1500;
    std::uint32_t attack_ms = 0;
    std::int16_t jump_amp = 0;
};

enum class FishPhase { Idle = 1, Delay = 2, Swim = 4, Lunge = 5, Defeated = 7 };

struct FishWarriorState {
    FishWarriorSpawn spawn;
    CollisionVec position;
    CollisionVec velocity;
    float left = 0.0f, right = 0.0f;
    int direction = 1;
    FishPhase phase = FishPhase::Swim;
    std::uint32_t timer_ms = 0;
    std::uint32_t bob_phase_ms = 0;
    std::uint32_t attack_cooldown_ms = 0;
    HeroAnimationPlayer animation;
};

std::vector<FishWarriorSpawn> decode_fish_warrior_spawns(const ObjectScene&);
void reset_fish_warrior(FishWarriorState&, const EnemyDefinitions&);
void tick_fish_warrior(FishWarriorState&, const EnemyDefinitions&, const HeroState&, float map_height);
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
    BombBirdPhase phase = BombBirdPhase::Flying;
    std::uint32_t timer_ms = 0;
    std::uint32_t bob_phase_ms = 0;
    HeroAnimationPlayer animation;
};

std::vector<BombBirdSpawn> decode_bomb_bird_spawns(const ObjectScene&);
void reset_bomb_bird(BombBirdState&, const EnemyDefinitions&, float map_width);
void tick_bomb_bird(BombBirdState&, const EnemyDefinitions&, const HeroState&,
    float map_width, float map_height, std::vector<BulletState>& out_bullets, std::string& out_sound);
bool bomb_bird_hero_contact(BombBirdState&, const EnemyDefinitions&, const HeroState&,
    CollisionBounds hero_bounds, bool& out_defeated, float& out_bounce_vel,
    unsigned& out_bounce_ms, HeroDamage& out_damage, std::string& out_sound);
CollisionBounds bomb_bird_bounds(const BombBirdState&, const EnemyDefinitions&);

} // namespace ag
