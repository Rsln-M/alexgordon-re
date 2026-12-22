#include "alexgordon/enemies.hpp"
#include "alexgordon/turtles.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace ag {
namespace {

float read_float(const IniFile& ini, const char* group, const char* key, float fallback = 0.0f) {
    const auto v = ini.get(group, key);
    if (!v || v->bytes.empty()) return fallback;
    const auto out = finite_decimal(v->bytes);
    if (!out) {
        throw std::runtime_error(std::string("Invalid enemy float field: ") + group + "/" + key);
    }
    return *out;
}

std::string read_str(const IniFile& ini, const char* group, const char* key) {
    const auto v = ini.get(group, key);
    if (!v) return {};
    std::string s = v->bytes;
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.pop_back();
    return s;
}

std::optional<HeroAnimationClip> load_optional_clip(const AssetSource& assets, const IniFile& ini, const std::string& section) {
    if (!ini.get(section, "name")) return std::nullopt;
    auto c = read_turtle_clip(ini, section);
    c.image = load_map_image(assets, c.path).image;
    c.frame_width();
    c.frame_height();
    return c;
}

HeroAnimationClip load_required_clip(const AssetSource& assets, const IniFile& ini, const std::string& section) {
    auto c = load_optional_clip(assets, ini, section);
    if (!c) throw std::runtime_error("Missing required enemy animation section: " + section);
    return *c;
}

EnemyCombatParams read_combat_params(const IniFile& ini) {
    EnemyCombatParams c;
    c.coll_damage = read_float(ini, "damage", "coll_damage", 1.0f);
    c.impulse_vel = read_float(ini, "damage", "impulse_vel", 3.0f);
    const float t = read_float(ini, "damage", "impulse_time", 250.0f);
    c.impulse_time_ms = t > 0.0f ? static_cast<unsigned>(t) : 250u;
    c.damage_vel_x = read_float(ini, "damage", "damage_vel_x", 8.0f);
    c.damage_vel_y = read_float(ini, "damage", "damage_vel_y", 8.0f);
    c.drop_min = static_cast<unsigned>(std::max(0.0f, read_float(ini, "drop_item", "min", 5.0f)));
    c.drop_delta = static_cast<unsigned>(std::max(0.0f, read_float(ini, "drop_item", "delta", 7.0f)));
    c.angle_start = static_cast<int>(read_float(ini, "drop_item", "a0", 0.0f));
    c.angle_end = static_cast<int>(read_float(ini, "drop_item", "a1", 180.0f));
    return c;
}

unsigned random15(std::uint32_t& rng) {
    rng = rng * 0x343fdU + 0x269ec3U;
    return (rng >> 16) & 0x7fffU;
}

std::uint32_t read_u_tag(const SceneInstance& i, std::uint16_t id, std::uint8_t encoding, std::uint32_t fallback = 0) {
    const auto* t = scene_tag(i.tags, id);
    if (!t) return fallback;
    const std::size_t width = encoding == 6 ? 1 : encoding == 2 ? 2 : 4;
    if (t->encoding != encoding || t->payload.size() != width) {
        throw std::runtime_error("Unsupported or truncated enemy tag");
    }
    return t->unsigned_value();
}

std::int16_t read_i16_tag(const SceneInstance& i, std::uint16_t id, std::int16_t fallback = 0) {
    const auto* t = scene_tag(i.tags, id);
    if (!t) return fallback;
    if (t->encoding != 2 || t->payload.size() != 2) {
        throw std::runtime_error("Unsupported or truncated signed16 enemy tag");
    }
    const auto raw = t->unsigned_value();
    return static_cast<std::int16_t>(raw < 32768U ? static_cast<int>(raw) : static_cast<int>(raw) - 65536);
}

std::uint32_t read_u32_or_u16_tag(const SceneInstance& i, std::uint16_t id, std::uint32_t fallback = 0) {
    const auto* t = scene_tag(i.tags, id);
    if (!t) return fallback;
    if ((t->encoding == 1 || t->encoding == 4) && t->payload.size() == 4) return t->unsigned_value();
    if ((t->encoding == 2 || t->encoding == 5) && t->payload.size() == 2) return t->unsigned_value();
    throw std::runtime_error("Unsupported or truncated duration enemy tag");
}

bool aabb_overlap(CollisionVec ap, CollisionBounds ab, CollisionVec bp, CollisionBounds bb) {
    const float ax0 = ap.x + ab.x, ay0 = ap.y + ab.y;
    const float bx0 = bp.x + bb.x, by0 = bp.y + bb.y;
    return ax0 < bx0 + bb.width && ax0 + ab.width > bx0 &&
           ay0 < by0 + bb.height && ay0 + ab.height > by0;
}

CollisionBounds scale_bounds(const HeroAnimationClip& c, float scale) {
    return {
        static_cast<float>(c.bounds_x) * scale,
        static_cast<float>(c.bounds_y) * scale,
        static_cast<float>(c.bounds_width) * scale,
        static_cast<float>(c.bounds_height) * scale
    };
}

// Binary 0x41fa00: accelerate vx by accel up to |max_vel|.
void accelerate_x(float& vx, float accel, float max_vel) {
    if (max_vel <= 0.0f) return;
    if (accel > 0.0f) {
        if (vx < max_vel) vx = std::min(max_vel, vx + accel);
    } else if (accel < 0.0f) {
        if (vx > -max_vel) vx = std::max(-max_vel, vx + accel);
    }
}

// Binary 0x4410c0: vertical overlap (expanded by extra_dy) + edge-to-edge horizontal distance <= max_dx.
// Returns -1 (hero left), +1 (hero right), or 0 (out of range).
int enemy_sight_check(CollisionVec ep, CollisionBounds eb, CollisionVec hp, CollisionBounds hb,
                      float max_dx, float extra_dy) {
    const float ey0 = ep.y + eb.y - extra_dy;
    const float ey1 = ep.y + eb.y + eb.height + extra_dy;
    const float hy0 = hp.y + hb.y;
    const float hy1 = hp.y + hb.y + hb.height;
    if (ey1 <= hy0 || hy1 <= ey0) return 0;

    float h_edge = hp.x + hb.x;
    float e_edge = ep.x + eb.x;
    if (ep.x <= hp.x) {
        e_edge += eb.width;
    } else {
        h_edge += hb.width;
    }
    const float diff = h_edge - e_edge;
    if (std::abs(diff) <= max_dx) {
        return diff <= 0.0f ? -1 : 1;
    }
    return 0;
}

// Binary 0x441300: horizontal center-to-center direction toward hero (-1 or +1).
int enemy_hero_dir(CollisionVec ep, CollisionBounds eb, CollisionVec hp, CollisionBounds hb) {
    const float ec = ep.x + eb.x + eb.width * 0.5f;
    const float hc = hp.x + hb.x + hb.width * 0.5f;
    return hc > ec ? 1 : -1;
}

// Binary 0x4411e0: vertical check used by cFishWarrior::CanJumpAttack (0x444210).
// Returns -1 (hero above), +1 (hero below), or 0.
int enemy_vertical_sight(CollisionVec ep, CollisionBounds eb, CollisionVec hp, CollisionBounds hb,
                         float max_dy, float extra_dx) {
    const float ex0 = ep.x + eb.x - extra_dx;
    const float ex1 = ep.x + eb.x + eb.width + extra_dx;
    const float hx0 = hp.x + hb.x;
    const float hx1 = hp.x + hb.x + hb.width;
    if (ex1 <= hx0 || hx1 <= ex0) return 0;

    const float ecy = ep.y + eb.y + eb.height * 0.5f;
    const float hcy = hp.y + hb.y + hb.height * 0.5f;
    const float dy = hcy - ecy;
    if (std::abs(dy) <= max_dy) {
        return dy < 0.0f ? -1 : 1;
    }
    return 0;
}

bool anim_cycled(const HeroAnimationPlayer& anim) {
    return anim.cycles() != anim.previous_cycles();
}

} // namespace

EnemyDefinitions::EnemyDefinitions(const AssetSource& assets) {
    // 0x44a530 + 0x44f920: cWarrior variant table (skip 7=turtle, handled by turtles.cpp).
    struct WarriorSpec { std::uint8_t id; const char* path; float scale; };
    const WarriorSpec warrior_specs[] = {
        {0, "data/objects/dog/dog.ini", 1.2f},
        {1, "data/objects/panda/panda.ini", 1.0f},
        {2, "data/objects/hiena/hiena.ini", 1.3f},
        {3, "data/objects/archer/archer.ini", 1.0f},
        {4, "data/objects/hippo/hippo.ini", 1.0f},
        {5, "data/objects/beaver/beaver.ini", 1.0f},
        {6, "data/objects/hedgehog/hedgehog.ini", 1.0f},
        {8, "data/objects/bars/bars.ini", 1.0f},
    };
    for (const auto& sp : warrior_specs) {
        const auto ini = read_ini(assets.read(sp.path), sp.path);
        auto& d = warriors_[sp.id];
        d.loaded = true;
        d.scale = sp.scale;
        d.gravity = read_float(ini, "param", "gravity", 0.5f);
        d.accel = read_float(ini, "param", "accel", 0.5f);
        d.max_velocity = read_float(ini, "param", "max_velocity", 1.5f);
        d.damp = read_float(ini, "param", "damp", 0.8f);
        d.run_dist = read_float(ini, "param", "run_dist", 0.0f);
        d.run_accel = read_float(ini, "param", "run_accel", d.accel);
        d.max_run_velocity = read_float(ini, "param", "max_run_velocity", d.max_velocity);
        d.run_damp = read_float(ini, "param", "run_damp", d.damp);
        d.attack_dist = read_float(ini, "param", "attack_dist", 0.0f);
        d.attack_delta = read_float(ini, "param", "attack_delta", 0.0f);
        d.attack_accel = read_float(ini, "param", "attack_accel", 0.0f);
        d.max_attack_velocity = read_float(ini, "param", "max_attack_velocity", 0.0f);
        d.attack_damp = read_float(ini, "param", "attack_damp", d.damp);
        d.attack_rotate = read_float(ini, "param", "attack_rotate", 0.0f);
        d.attack_imp_x = read_float(ini, "param", "attack_imp_x", 0.0f);
        d.attack_imp_y = read_float(ini, "param", "attack_imp_y", 0.0f);
        d.attack_imp_time_ms = static_cast<std::uint32_t>(std::max(0.0f, read_float(ini, "param", "attack_imp_time", 0.0f)));
        d.damage_power = read_float(ini, "param", "damage_power", 1.0f);
        d.hit_dist = read_float(ini, "param", "hit_dist", 0.0f);
        d.damage_on_contact = read_float(ini, "param", "damage_on_contact", 0.0f) > 0.0f;
        d.damage_on_attack = read_float(ini, "param", "damage_on_attack", 0.0f) > 0.0f;
        d.idle_damp = read_float(ini, "param", "idle_damp", 0.5f);
        d.throw_delay_ms = static_cast<std::uint32_t>(std::max(0.0f, read_float(ini, "param", "throw_delay", 0.0f)));
        d.hit_delay_ms = static_cast<std::uint32_t>(std::max(0.0f, read_float(ini, "param", "hit_delay", 0.0f)));
        d.watch_dist = read_float(ini, "param", "watch_dist", 0.0f);
        d.throw_id = static_cast<int>(read_float(ini, "param", "throw_id", 0.0f));
        d.throw_dist = read_float(ini, "param", "throw_dist", 0.0f);
        d.throw_rapid = static_cast<int>(read_float(ini, "param", "throw_rapid", 0.0f));
        d.combat = read_combat_params(ini);
        d.melee_vel_x = read_float(ini, "param", "damage_vel_x", d.combat.damage_vel_x);
        d.melee_vel_y = read_float(ini, "param", "damage_vel_y", d.combat.damage_vel_y);

        for (const char* k : {"idle0", "idle1", "idle2", "idle3"}) {
            if (auto c = load_optional_clip(assets, ini, k)) d.idles.push_back(std::move(*c));
        }
        d.move = load_required_clip(assets, ini, "move");
        if (d.idles.empty()) d.idles.push_back(d.move);
        d.run = load_optional_clip(assets, ini, "run");
        d.attack_intro = load_optional_clip(assets, ini, "attack_intro");
        d.hit_prefix = load_optional_clip(assets, ini, "hit_prefix");
        d.hit_start = load_optional_clip(assets, ini, "hit_start");
        d.hit_process = load_optional_clip(assets, ini, "hit_process");
        d.hit_postfix = load_optional_clip(assets, ini, "hit_postfix");
        d.hit_delay = load_optional_clip(assets, ini, "hit_delay");
        d.attack_outro = load_optional_clip(assets, ini, "attack_outro");
        d.throw_in = load_optional_clip(assets, ini, "throw_in");
        d.throw_out = load_optional_clip(assets, ini, "throw_out");
        d.throw_delay = load_optional_clip(assets, ini, "throw_delay");
        d.sleep = load_optional_clip(assets, ini, "sleep");
        d.sleep_out = load_optional_clip(assets, ini, "sleep_out");

        d.sound_stun = read_str(ini, "sound", "stun");
        d.sound_attack = read_str(ini, "sound", "attack");
        if (d.sound_attack.empty() && sp.id == 6) {
            d.sound_attack = read_str(ini, "snd_run", "name");
        }
        d.sound_fire = read_str(ini, "sound", "fire");
        d.sound_sleep = read_str(ini, "sound", "sleep");
        auto load_periodic = [&](const char* sec) {
            PeriodicSoundDef ps;
            ps.name = read_str(ini, sec, "name");
            ps.period_ms = static_cast<std::uint32_t>(std::max(0.0f, read_float(ini, sec, "period", 0.0f)));
            ps.offset_ms = static_cast<std::uint32_t>(std::max(0.0f, read_float(ini, sec, "offset", 0.0f)));
            return ps;
        };
        d.snd_step = load_periodic("snd_step");
        d.snd_run = load_periodic("snd_run");
    }

    // 0x443040: cFishWarrior variant table.
    struct FishSpec { std::uint8_t id; const char* path; float scale; };
    const FishSpec fish_specs[] = {
        {0, "data/objects/fish/fish.ini", 0.9f},
        {1, "data/objects/shark/shark.ini", 1.0f},
        {2, "data/objects/fly_bird/fly_bird.ini", 1.0f},
        {3, "data/objects/fish/jump_fish.ini", 1.0f},
        {4, "data/objects/fly_bird/kamikaze.ini", 0.65f},
    };
    for (const auto& sp : fish_specs) {
        const auto ini = read_ini(assets.read(sp.path), sp.path);
        auto& d = fish_warriors_[sp.id];
        d.loaded = true;
        d.scale = sp.scale;
        d.move_damp_x = read_float(ini, "param", "move_damp_x", 0.99f);
        d.delay_damp_x = read_float(ini, "param", "delay_damp_x", 0.9f);
        d.velocity_x = read_float(ini, "param", "velocity_x", 0.02f);
        d.max_velocity_x = read_float(ini, "param", "max_velocity_x", 0.7f);
        d.boost_x = read_float(ini, "param", "boost_x", 0.1f);
        d.max_boost_x = read_float(ini, "param", "max_boost_x", 5.0f);
        d.max_velocity_y = read_float(ini, "param", "max_velocity_y", 1.5f);
        d.damp_y = read_float(ini, "param", "damp_y", 0.9f);
        d.attack_dist = read_float(ini, "param", "attack_dist", 50.0f);
        d.impulse_jump_x = read_float(ini, "param", "impulse_jump_x", 2.0f);
        d.impulse_jump_y = read_float(ini, "param", "impulse_jump_y", 5.0f);
        d.jump_damp_x = read_float(ini, "param", "jump_damp_x", 0.98f);
        d.jump_damp_y = read_float(ini, "param", "jump_damp_y", 0.98f);
        d.start_jump = read_float(ini, "param", "start_jump", 0.2f);
        d.finish_jump = read_float(ini, "param", "finish_jump", -0.2f);
        d.can_jump_attack = read_float(ini, "param", "can_jump_attack", 0.0f) > 0.0f;
        d.delta_jump_attack = read_float(ini, "param", "delta_jump_attack", 0.0f);
        d.damage_on_contact = read_float(ini, "param", "damage_on_contact", 0.0f) > 0.0f;
        d.damage_on_jump = read_float(ini, "param", "damage_on_jump", 0.0f) > 0.0f;
        d.terrain_expl = read_float(ini, "param", "terrain_expl", 0.0f) > 0.0f;
        d.swim = load_required_clip(assets, ini, "swim");
        d.idle = load_optional_clip(assets, ini, "idle");
        d.attack = load_optional_clip(assets, ini, "attack");
        d.turn = load_optional_clip(assets, ini, "turn");
        d.combat = read_combat_params(ini);
        d.sound_stun = read_str(ini, "sound", "stun");
        d.sound_attack = read_str(ini, "sound", "attack");
    }

    // 0x43b950: cBombBird variant table.
    struct BirdSpec { std::uint8_t id; const char* path; float scale; bool can_stomp; };
    const BirdSpec bird_specs[] = {
        {0, "data/objects/ride_bomb/ride_bomb.ini", 1.0f, true},
        {1, "data/objects/ride_bomb/ride_bird.ini", 1.0f, true},
        {2, "data/objects/fish/ride_fish.ini", 0.9f, true},
        {3, "data/objects/shark/ride_shark.ini", 1.0f, false},
    };
    for (const auto& sp : bird_specs) {
        const auto ini = read_ini(assets.read(sp.path), sp.path);
        auto& d = bomb_birds_[sp.id];
        d.loaded = true;
        d.scale = sp.scale;
        d.start_velocity = read_float(ini, "param", "start_velocity", 1.5f);
        d.start_accel = read_float(ini, "param", "start_accel", 0.2f);
        d.idle_damp = read_float(ini, "param", "idle_damp", 0.95f);
        d.has_bomb = !read_str(ini, "param", "bomb").empty();
        d.can_stomp = sp.can_stomp;
        d.fly_empty = load_required_clip(assets, ini, "fly_empty");
        d.fly_bomb = load_optional_clip(assets, ini, "fly_bomb");
        d.combat = read_combat_params(ini);
        d.sound_stun = read_str(ini, "sound", "stun");
        d.sound_attack = read_str(ini, "sound", "attack");
    }

    arrow_image_ = load_map_image(assets, "data/objects/other/arrow.tga").image;
    stone_image_ = load_map_image(assets, "data/design4/stone1.tga").image;
    bomb_image_ = load_map_image(assets, "data/objects/ride_bomb/bomb.tga").image;
}

const WarriorVariantDef& EnemyDefinitions::warrior(std::uint8_t variant) const {
    if (variant >= warriors_.size() || !warriors_[variant].loaded) {
        throw std::runtime_error("Unsupported warrior variant: " + std::to_string(variant));
    }
    return warriors_[variant];
}

const FishWarriorVariantDef& EnemyDefinitions::fish_warrior(std::uint8_t variant) const {
    if (variant >= fish_warriors_.size() || !fish_warriors_[variant].loaded) {
        throw std::runtime_error("Unsupported fish warrior variant: " + std::to_string(variant));
    }
    return fish_warriors_[variant];
}

const BombBirdVariantDef& EnemyDefinitions::bomb_bird(std::uint8_t variant) const {
    if (variant >= bomb_birds_.size() || !bomb_birds_[variant].loaded) {
        throw std::runtime_error("Unsupported bomb bird variant: " + std::to_string(variant));
    }
    return bomb_birds_[variant];
}

std::vector<DropState> spawn_enemy_drops(CollisionVec center, const EnemyCombatParams& p,
        unsigned lives, float health, std::uint32_t& motion_rng, std::uint32_t& kind_rng) {
    const unsigned count = p.drop_delta > 0 ? p.drop_min + random15(motion_rng) * p.drop_delta / 32768U : p.drop_min;
    std::vector<DropState> out;
    out.reserve(count);
    const float start = static_cast<float>(p.angle_start * 3.1415927 / 180.0);
    const float end = static_cast<float>(p.angle_end * 3.1415927 / 180.0);
    const float step = count ? (end - start) / static_cast<float>(count) : 0.0f;
    float angle = start;
    for (unsigned n = 0; n < count; ++n, angle += step) {
        DropState d;
        d.kind = turtle_drop_kind(lives, health, kind_rng);
        d.position = center;
        const float dx = static_cast<float>(random15(motion_rng) * 2.0 / 32768.0);
        const float dy = static_cast<float>(random15(motion_rng) * 5.0 / 32768.0);
        d.velocity = {static_cast<float>(std::cos(angle)) * (dx + 1.0f), -static_cast<float>(std::sin(angle)) * (dy + 3.0f)};
        if (d.kind == 12 || d.kind == 13) d.gravity = 0.0f;
        out.push_back(d);
    }
    return out;
}

void tick_bullet(BulletState& b, const CollisionWorld& world, float map_width, float map_height, std::string& out_sound) {
    out_sound.clear();
    if (!b.enabled) return;
    ++b.age_ticks;
    if (b.age_ticks >= b.max_age_ticks) {
        b.enabled = false;
        return;
    }
    b.velocity.y += b.gravity;
    b.velocity.x *= b.damp_x;
    b.velocity.y *= b.damp_y;
    const auto res = world.solve(b.position, b.velocity, b.bounds, 0x62, 0.0f, 0.0f, 1.0);
    b.position = {res.position.x + res.velocity.x, res.position.y + res.velocity.y};
    b.velocity = res.velocity;
    if (!res.contacts.empty()) {
        b.enabled = false;
        if (b.kind == BulletKind::Bomb) out_sound = "BOMBER_ATTACK";
        return;
    }
    if (b.position.x < -200.0f || b.position.x > map_width + 200.0f ||
        b.position.y < -400.0f || b.position.y > map_height + 200.0f) {
        b.enabled = false;
    }
}

bool bullet_hits_hero(BulletState& b, const HeroState& hero, CollisionBounds hb, HeroDamage& out_damage) {
    if (!b.enabled) return false;
    if (!aabb_overlap(b.position, b.bounds, hero.position, hb)) return false;
    b.enabled = false;
    const float bx = b.position.x + b.bounds.x + b.bounds.width * 0.5f;
    const float hx = hero.position.x + hb.x + hb.width * 0.5f;
    const float sign = hx >= bx ? 1.0f : -1.0f;
    out_damage = {-b.damage, {sign * 8.0f, -8.0f}, 1107, 0, false};
    return true;
}

// --- Non-turtle cWarrior (1107, tag 145 != 7) ---
// Binary-verified 17-state machine: 0x44f080 + helpers 0x44aab0..0x450140 (recon/m2_decompile_warrior/).

namespace {

void warrior_select_idle(WarriorEnemyState& w, const WarriorVariantDef& def, std::uint32_t& rng) {
    const std::size_t idx = (random15(rng) * def.idles.size()) >> 15;
    w.animation.select(def.idles[idx], true, false, true);
}

void warrior_enter_idle(WarriorEnemyState& w, const WarriorVariantDef& def, std::uint32_t& rng, std::uint8_t mask) {
    // 0x44e800
    w.phase = WarriorPhase::Idle;
    warrior_select_idle(w, def, rng);
    w.timer_ms = 0;
    w.aggro_mask = mask;
}

void warrior_enter_sleep(WarriorEnemyState& w, const WarriorVariantDef& def, std::string& out_sound) {
    // 0x44e750 / 0x44e7c0
    if (!def.sleep_out) {
        w.phase = WarriorPhase::Sleep;
        w.animation.select(def.sleep ? *def.sleep : def.idles[0], true, false, false);
        w.timer_ms = 0;
        if (!def.sound_sleep.empty()) out_sound = def.sound_sleep;
    } else {
        w.phase = WarriorPhase::SleepIn;
        w.animation.select(*def.sleep_out, false, true, true);
        w.timer_ms = 0;
    }
}

void warrior_enter_move(WarriorEnemyState& w, const WarriorVariantDef& def, std::uint32_t& rng) {
    // 0x44e840
    if (w.spawn.distance == 0) {
        warrior_enter_idle(w, def, rng, 1);
        return;
    }
    w.phase = WarriorPhase::Move;
    w.animation.select(def.move, true, false, false);
}

void warrior_enter_run(WarriorEnemyState& w, const WarriorVariantDef& def, const HeroState& hero,
                       CollisionBounds hb, const EnemyDefinitions& defs, std::uint32_t& rng) {
    // 0x44e8b0 -> 0x40e840: non-forcing clip select so repeated aggro checks in Run do not reset frame 0.
    const int hdir = enemy_hero_dir(w.position, warrior_bounds(w, defs), hero.position, hb);
    if (hdir != 0) w.direction = hdir;
    if (w.spawn.distance == 0) {
        warrior_enter_idle(w, def, rng, 1);
        return;
    }
    w.phase = WarriorPhase::Run;
    w.animation.select(def.run ? *def.run : def.move, true, false, false);
}

void warrior_spawn_projectile(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                              std::vector<BulletState>& out_bullets, std::string& out_sound) {
    // 0x44aec0
    const auto b = warrior_bounds(w, defs);
    BulletState bullet;
    bullet.owner_index = w.spawn.original_index;
    bullet.layer = w.spawn.layer;
    bullet.mirrored = w.direction > 0;
    bullet.position.x = w.position.x + b.x + (w.direction > 0 ? b.width : 0.0f);
    if (def.throw_id == 2) {
        bullet.kind = BulletKind::Arrow;
        bullet.image = defs.arrow_image();
        bullet.position.y = w.position.y + b.y + b.height * 0.4f;
        bullet.velocity = {static_cast<float>(w.direction) * 10.0f, 0.0f};
        bullet.gravity = 0.0f;
        const float bw = bullet.image ? static_cast<float>(bullet.image->width) : 64.0f;
        const float bh = bullet.image ? static_cast<float>(bullet.image->height) : 11.0f;
        bullet.bounds = {-bw * 0.5f, -bh * 0.5f, bw, bh};
    } else {
        bullet.kind = BulletKind::Stone;
        bullet.image = defs.stone_image();
        bullet.position.y = w.position.y + b.y + b.height * 0.5f;
        bullet.velocity = {static_cast<float>(w.direction) * 5.0f, -7.0f};
        bullet.gravity = 0.5f;
        const float bw = bullet.image ? static_cast<float>(bullet.image->width) : 20.0f;
        const float bh = bullet.image ? static_cast<float>(bullet.image->height) : 20.0f;
        bullet.bounds = {-bw * 0.5f, -bh * 0.5f, bw, bh};
    }
    out_bullets.push_back(std::move(bullet));
    if (!def.sound_fire.empty()) out_sound = def.sound_fire;
}

bool warrior_can_melee(const WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                       const HeroState& hero, CollisionBounds hb, bool any_dir, bool expanded) {
    // 0x44ab10
    const bool has_melee_clip = def.attack_intro || def.hit_start || def.hit_process || def.attack_outro;
    if (def.attack_dist <= 0.0f || !has_melee_clip) return false;
    const float dist = expanded ? def.attack_dist * 1.2f : def.attack_dist;
    const int d = enemy_sight_check(w.position, warrior_bounds(w, defs), hero.position, hb, dist, def.attack_delta);
    return any_dir ? (d != 0) : (d == w.direction);
}

bool warrior_can_throw(const WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                       const HeroState& hero, CollisionBounds hb, bool any_dir, bool expanded) {
    // 0x44abc0
    if (def.throw_rapid != 0) return false;
    if (def.throw_dist <= 0.0f || def.throw_id == 0 || (!def.throw_in && !def.throw_out)) return false;
    const float dist = expanded ? def.throw_dist * 1.2f : def.throw_dist;
    const int d = enemy_sight_check(w.position, warrior_bounds(w, defs), hero.position, hb, dist, 0.0f);
    return any_dir ? (d != 0) : (d == w.direction);
}

bool warrior_can_run(const WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                     const CollisionWorld& world, const HeroState& hero, CollisionBounds hb,
                     bool any_dir, bool expanded, bool check_wall) {
    // 0x44ac70
    if (def.run_dist <= 0.0f || !def.run) return false;
    const float dist = expanded ? def.run_dist * 1.2f : def.run_dist;
    const int d = enemy_sight_check(w.position, warrior_bounds(w, defs), hero.position, hb, dist, 0.0f);
    if (d == 0) return false;
    if (check_wall && turtle_blocked(world, w.position, warrior_bounds(w, defs), d, def.max_run_velocity)) {
        return false;
    }
    return any_dir ? true : (d == w.direction);
}

void warrior_patrol_choose_and_move(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                                    const CollisionWorld& world, std::uint32_t& rng) {
    // 0x44efb0
    if (w.spawn.distance != 0) {
        const bool closer_to_right = std::abs(w.position.x - w.right) < std::abs(w.position.x - w.left);
        w.target_right = !closer_to_right;
        const int try_dir = w.target_right ? 1 : -1;
        const float max_v = (w.phase == WarriorPhase::Run) ? def.max_run_velocity : def.max_velocity;
        if (turtle_blocked(world, w.position, warrior_bounds(w, defs), try_dir, max_v)) {
            w.target_right = !w.target_right;
        }
        w.direction = w.target_right ? 1 : -1;
    }
    warrior_enter_move(w, def, rng);
}

void warrior_enter_hit_prefix_or_start(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                                       const HeroState& hero, CollisionBounds hb, std::string& out_sound);
void warrior_enter_throw(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                         const HeroState& hero, CollisionBounds hb, const CollisionWorld& world,
                         std::uint32_t& rng, std::vector<BulletState>& out_bullets, std::string& out_sound);
bool warrior_check_aggro(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                         const CollisionWorld& world, const HeroState& hero, CollisionBounds hb,
                         std::uint32_t& rng, std::vector<BulletState>& out_bullets, std::string& out_sound,
                         bool any_dir, std::uint8_t mask, bool check_wall);

void warrior_finish_throw_out(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                              const CollisionWorld& world, const HeroState& hero, CollisionBounds hb,
                              std::uint32_t& rng, std::vector<BulletState>& out_bullets, std::string& out_sound) {
    // 0x44ea70
    if (def.throw_delay) {
        w.phase = WarriorPhase::ThrowDelay;
        w.animation.select(*def.throw_delay, true, false, true);
        w.timer_ms = 0;
        return;
    }
    if (w.rapid_left > 0) {
        --w.rapid_left;
        warrior_enter_throw(w, def, defs, hero, hb, world, rng, out_bullets, out_sound);
        w.timer_ms = 0;
        return;
    }
    if (!warrior_check_aggro(w, def, defs, world, hero, hb, rng, out_bullets, out_sound, false, 0, false)) {
        warrior_patrol_choose_and_move(w, def, defs, world, rng);
    }
    w.timer_ms = 0;
}

void warrior_enter_throw(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                         const HeroState& hero, CollisionBounds hb, const CollisionWorld& world,
                         std::uint32_t& rng, std::vector<BulletState>& out_bullets, std::string& out_sound) {
    // 0x44e970
    if (def.throw_rapid == 0) {
        const int hdir = enemy_hero_dir(w.position, warrior_bounds(w, defs), hero.position, hb);
        if (hdir != 0) w.direction = hdir;
    }
    if (def.throw_in) {
        w.phase = WarriorPhase::ThrowIn;
        w.animation.select(*def.throw_in, false, false, true);
        w.timer_ms = 0;
        return;
    }
    warrior_spawn_projectile(w, def, defs, out_bullets, out_sound);
    if (!def.throw_out) {
        warrior_finish_throw_out(w, def, defs, world, hero, hb, rng, out_bullets, out_sound);
        return;
    }
    w.phase = WarriorPhase::ThrowOut;
    w.animation.select(*def.throw_out, false, false, true);
}

void warrior_enter_hit_start(WarriorEnemyState& w, const WarriorVariantDef& def, std::string& out_sound);

void warrior_enter_hit_outro(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                             const CollisionWorld& world, const HeroState& hero, CollisionBounds hb,
                             std::uint32_t& rng, std::vector<BulletState>& out_bullets, std::string& out_sound) {
    // 0x44eb90
    if (def.attack_outro) {
        w.phase = WarriorPhase::AttackOutro;
        w.animation.select(*def.attack_outro, false, false, true);
        w.timer_ms = 0;
        return;
    }
    if (!warrior_check_aggro(w, def, defs, world, hero, hb, rng, out_bullets, out_sound, false, 0, false)) {
        warrior_enter_idle(w, def, rng, 0);
    }
}

void warrior_enter_hit_delay_or_chain(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                                      const CollisionWorld& world, const HeroState& hero, CollisionBounds hb,
                                      std::uint32_t& rng, std::vector<BulletState>& out_bullets, std::string& out_sound) {
    // 0x44edb0
    if (def.hit_delay) {
        w.phase = WarriorPhase::HitDelay;
        w.animation.select(*def.hit_delay, true, false, true);
        w.timer_ms = 0;
        return;
    }
    if (warrior_can_melee(w, def, defs, hero, hb, true, true)) {
        warrior_enter_hit_prefix_or_start(w, def, defs, hero, hb, out_sound);
        w.timer_ms = 0;
        return;
    }
    warrior_enter_hit_outro(w, def, defs, world, hero, hb, rng, out_bullets, out_sound);
    w.timer_ms = 0;
}

void warrior_enter_hit_start(WarriorEnemyState& w, const WarriorVariantDef& def, std::string& out_sound) {
    // 0x44ecb0
    w.hit_start_ms = w.timer_ms;
    if (!def.sound_attack.empty()) out_sound = def.sound_attack;
    if (def.hit_start) {
        w.phase = WarriorPhase::HitStart;
        w.animation.select(*def.hit_start, false, false, true);
    } else if (def.hit_process) {
        w.phase = WarriorPhase::HitProcess;
        w.animation.select(*def.hit_process, false, false, true);
    } else if (def.hit_postfix) {
        w.phase = WarriorPhase::HitPostfix;
        w.animation.select(*def.hit_postfix, false, false, true);
    } else {
        w.phase = WarriorPhase::HitDelay;
    }
}

void warrior_enter_hit_prefix_or_start(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                                       const HeroState& hero, CollisionBounds hb, std::string& out_sound) {
    // 0x44ec30
    const int hdir = enemy_hero_dir(w.position, warrior_bounds(w, defs), hero.position, hb);
    if (hdir != 0) w.direction = hdir;
    if (def.hit_prefix) {
        w.phase = WarriorPhase::HitPrefix;
        w.animation.select(*def.hit_prefix, false, false, true);
        return;
    }
    warrior_enter_hit_start(w, def, out_sound);
}

void warrior_enter_attack_intro(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                                const HeroState& hero, CollisionBounds hb, std::string& out_sound) {
    // 0x44eaf0
    if (!def.attack_intro) {
        warrior_enter_hit_prefix_or_start(w, def, defs, hero, hb, out_sound);
        return;
    }
    const int hdir = enemy_hero_dir(w.position, warrior_bounds(w, defs), hero.position, hb);
    if (hdir != 0) w.direction = hdir;
    w.phase = WarriorPhase::AttackIntro;
    w.animation.select(*def.attack_intro, false, false, true);
    w.timer_ms = 0;
}

bool warrior_check_aggro(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                         const CollisionWorld& world, const HeroState& hero, CollisionBounds hb,
                         std::uint32_t& rng, std::vector<BulletState>& out_bullets, std::string& out_sound,
                         bool any_dir, std::uint8_t mask, bool check_wall) {
    // 0x44ee90
    const int st = static_cast<int>(w.phase);
    if ((mask & 4U) == 0) {
        const bool in_melee = (st >= 6 && st <= 12 && st != 11);
        if (warrior_can_melee(w, def, defs, hero, hb, any_dir, in_melee)) {
            warrior_enter_attack_intro(w, def, defs, hero, hb, out_sound);
            return true;
        }
    }
    if ((mask & 2U) == 0) {
        const bool in_throw = (st >= 13 && st <= 15);
        if (warrior_can_throw(w, def, defs, hero, hb, any_dir, in_throw)) {
            warrior_enter_throw(w, def, defs, hero, hb, world, rng, out_bullets, out_sound);
            return true;
        }
    }
    if ((mask & 1U) == 0) {
        if (warrior_can_run(w, def, defs, world, hero, hb, any_dir, w.phase == WarriorPhase::Run, check_wall)) {
            warrior_enter_run(w, def, hero, hb, defs, rng);
            return true;
        }
    }
    return false;
}

void tick_periodic_sound(std::uint32_t& timer_ms, const PeriodicSoundDef& ps, std::string& out_sound) {
    // 0x496fe0: spatial periodic feedback timer (10 ms simulation ticks).
    if (ps.name.empty() || ps.period_ms == 0) return;
    timer_ms += 10;
    if (timer_ms >= ps.period_ms) {
        timer_ms -= ps.period_ms;
        if (out_sound.empty()) out_sound = ps.name;
    }
}

void warrior_lunge_move(WarriorEnemyState& w, const WarriorVariantDef& def, const EnemyDefinitions& defs,
                        const CollisionWorld& world, std::string& out_sound) {
    // 0x44b170
    w.velocity.x *= def.attack_damp;
    if (def.attack_imp_time_ms > 0 && (w.timer_ms - w.hit_start_ms) < def.attack_imp_time_ms) {
        const float frac = static_cast<float>(def.attack_imp_time_ms - (w.timer_ms - w.hit_start_ms)) /
                           static_cast<float>(def.attack_imp_time_ms);
        w.velocity.x += frac * static_cast<float>(w.direction) * def.attack_imp_x;
        w.velocity.y += frac * def.attack_imp_y;
    }
    if (def.max_attack_velocity > 0.0f &&
        !turtle_blocked(world, w.position, warrior_bounds(w, defs), w.direction, def.max_attack_velocity)) {
        accelerate_x(w.velocity.x, def.attack_accel * static_cast<float>(w.direction), def.max_attack_velocity);
    }
    if (w.spawn.variant == 6 || def.max_attack_velocity > 0.001f) {
        tick_periodic_sound(w.run_sound_ms, def.snd_run, out_sound);
    }
}

} // namespace

std::vector<WarriorSpawn> decode_warrior_spawns(const ObjectScene& objects) {
    std::vector<WarriorSpawn> out;
    for (std::size_t n = 0; n < objects.scene.instances.size(); ++n) {
        const auto& i = objects.scene.instances[n];
        if (i.type != 1107) continue;
        const auto variant = static_cast<std::uint8_t>(read_u_tag(i, 145, 6, 0));
        if (variant == 7) continue; // Variant 7 turtles stay in turtles.cpp.
        const auto p = i.position();
        if (!i.decoded || !p || !std::isfinite((*p)[0]) || !std::isfinite((*p)[1])) {
            throw std::runtime_error("Unsupported non-turtle cWarrior instance");
        }
        WarriorSpawn sp;
        sp.original_index = n;
        sp.layer = objects.links.at(n).layer.value_or(0);
        sp.variant = variant;
        sp.position = {(*p)[0], (*p)[1]};
        sp.distance = read_i16_tag(i, 54, 0);
        sp.initial_delay_ms = read_u_tag(i, 53, 4, 0);
        sp.idle_ms = read_u_tag(i, 140, 4, 1000);
        sp.mirrored = (objects.prototype_flags.at(i.prototype_index) & 0x80) != 0;
        out.push_back(sp);
    }
    return out;
}

CollisionBounds warrior_bounds(const WarriorEnemyState& w, const EnemyDefinitions& defs) {
    const auto& def = defs.warrior(w.spawn.variant);
    return scale_bounds(w.animation.clip(), def.scale);
}

void reset_warrior(WarriorEnemyState& w, const EnemyDefinitions& defs, const CollisionWorld& world, std::uint32_t& rng) {
    // 0x44a7a0
    const auto& def = defs.warrior(w.spawn.variant);
    w.position = w.spawn.position;
    w.velocity = {};
    w.timer_ms = 0;
    w.hit_start_ms = 0;
    w.attack_cooldown_ms = 0;
    w.step_sound_ms = def.snd_step.offset_ms;
    w.run_sound_ms = def.snd_run.offset_ms;
    w.fired_this_cycle = false;
    w.aggro_mask = 0;
    w.rapid_left = 0;
    w.grounded = false;
    if (w.spawn.distance < 1) {
        w.direction = -1;
        w.target_right = false;
        w.left = w.spawn.position.x + static_cast<float>(w.spawn.distance);
        w.right = w.spawn.position.x;
    } else {
        w.direction = 1;
        w.target_right = true;
        w.left = w.spawn.position.x;
        w.right = w.spawn.position.x + static_cast<float>(w.spawn.distance);
    }
    if (w.spawn.mirrored) {
        w.direction = -w.direction;
        w.target_right = !w.target_right;
    }
    const bool start_sleep = def.sleep.has_value() && def.watch_dist > 0.0f && w.spawn.initial_delay_ms == 0;
    if (start_sleep) {
        w.phase = WarriorPhase::Sleep;
        w.animation.select(*def.sleep, true, false, true);
        w.initial_delay = false;
    } else {
        w.phase = WarriorPhase::Idle;
        warrior_select_idle(w, def, rng);
        w.initial_delay = w.spawn.initial_delay_ms != 0;
    }
    w.asleep_flag = (w.phase == WarriorPhase::Sleep);
    w.spiky_contact = def.damage_on_contact;
    w.frozen = false;
    w.sleep_powerup = false;
    const auto b = warrior_bounds(w, defs);
    const auto res = world.solve(w.position, {}, b, 0x72);
    w.position = res.position;
}

void tick_warrior(WarriorEnemyState& w, const EnemyDefinitions& defs, const CollisionWorld& world,
        const HeroState& hero, CollisionBounds hb, float map_height, std::uint32_t& rng,
        std::vector<BulletState>& out_bullets, bool& out_melee_hit, HeroDamage& out_melee_damage,
        std::string& out_sound, bool freeze_active, bool sleep_active) {
    // Binary-verified 0x44f080 (cWarrior::Update) + 0x441410 (freeze/sleep powerups):
    out_melee_hit = false;
    out_sound.clear();
    const auto& def = defs.warrior(w.spawn.variant);
    if (w.attack_cooldown_ms >= 10) w.attack_cooldown_ms -= 10;
    else w.attack_cooldown_ms = 0;

    if (w.phase == WarriorPhase::Defeated) {
        w.frozen = false;
        w.sleep_powerup = false;
        w.velocity.y += def.gravity;
        w.position.y += w.velocity.y;
        if (w.position.y > map_height + 200.0f) w.position.y = map_height + 200.0f;
        w.animation.tick();
        return;
    }

    // 0x441410: freeze (+0x236) and sleep (+0x237) powerup transitions.
    w.frozen = freeze_active;
    if (sleep_active && !w.sleep_powerup) {
        w.sleep_powerup = true;
        warrior_enter_sleep(w, def, out_sound); // 0x44f750 -> 0x44e750
    } else if (!sleep_active && w.sleep_powerup) {
        w.sleep_powerup = false;
        // 0x44f710: wake non-natural sleepers when sleep powerup expires.
        if (def.watch_dist <= 0.0f && (w.phase == WarriorPhase::Sleep || w.phase == WarriorPhase::SleepIn)) {
            if (def.sleep_out) {
                w.phase = WarriorPhase::SleepOut;
                w.animation.select(*def.sleep_out, false, false, true);
                w.timer_ms = 0;
            } else {
                warrior_enter_idle(w, def, rng, 0);
            }
        }
    }
    if (w.frozen) {
        // 0x44f080: frozen enemy damps X velocity and pauses AI/animation.
        w.velocity.x *= def.idle_damp;
        w.velocity.y += def.gravity;
        const auto res = world.solve(w.position, w.velocity, warrior_bounds(w, defs), 0x72);
        w.position = {res.position.x + res.velocity.x, res.position.y + res.velocity.y};
        w.velocity = res.velocity;
        return;
    }

    w.timer_ms += 10;
    const bool cycled = anim_cycled(w.animation);

    switch (w.phase) {
    case WarriorPhase::Sleep: // case 0
        w.velocity.x *= def.idle_damp;
        if (cycled && !def.sound_sleep.empty()) out_sound = def.sound_sleep;
        if (!w.sleep_powerup && (def.watch_dist < 0.01f ||
            enemy_sight_check(w.position, warrior_bounds(w, defs), hero.position, hb, def.watch_dist, 0.0f) != 0)) {
            // 0x44e6e0
            if (def.sleep_out) {
                w.phase = WarriorPhase::SleepOut;
                w.animation.select(*def.sleep_out, false, false, true);
                w.timer_ms = 0;
            } else {
                warrior_enter_idle(w, def, rng, 0);
            }
        }
        break;

    case WarriorPhase::SleepIn: // case 1
        w.velocity.x *= def.idle_damp;
        if (cycled) {
            w.phase = WarriorPhase::Sleep;
            w.animation.select(def.sleep ? *def.sleep : def.idles[0], true, false, true);
            w.timer_ms = 0;
            if (!def.sound_sleep.empty()) out_sound = def.sound_sleep;
        }
        break;

    case WarriorPhase::SleepOut: // case 2
        w.velocity.x *= def.idle_damp;
        if (cycled) {
            warrior_enter_idle(w, def, rng, 0);
        }
        break;

    case WarriorPhase::Idle: { // case 3
        w.velocity.x *= def.idle_damp;
        const std::uint32_t wait_ms = w.initial_delay ? w.spawn.initial_delay_ms : w.spawn.idle_ms;
        if (w.timer_ms > wait_ms) {
            w.aggro_mask = 0;
            w.initial_delay = false;
            const auto wb = warrior_bounds(w, defs);
            const bool at_home = (w.spawn.distance == 0) ||
                ((w.spawn.distance > 0 ? !w.target_right : w.target_right) &&
                 w.position.x + wb.x <= (w.target_right ? w.right : w.left) &&
                 (w.target_right ? w.right : w.left) < w.position.x + wb.x + wb.width);
            if (at_home && def.watch_dist > 0.0f && def.sleep.has_value()) {
                warrior_enter_sleep(w, def, out_sound);
            } else {
                if (w.spawn.distance != 0) {
                    const bool closer_to_right = std::abs(w.position.x - w.right) < std::abs(w.position.x - w.left);
                    w.target_right = !closer_to_right;
                    const int try_dir = w.target_right ? 1 : -1;
                    if (turtle_blocked(world, w.position, wb, try_dir, def.max_velocity)) {
                        w.target_right = !w.target_right;
                    }
                    w.direction = w.target_right ? 1 : -1;
                }
                const bool can_rapid_throw = (def.throw_rapid > 0) && (def.throw_dist > 0.0f) &&
                    (def.throw_id != 0) && (def.throw_in || def.throw_out);
                if (can_rapid_throw) {
                    w.rapid_left = static_cast<std::uint8_t>(def.throw_rapid - 1);
                    warrior_enter_throw(w, def, defs, hero, hb, world, rng, out_bullets, out_sound);
                } else {
                    warrior_enter_move(w, def, rng);
                }
            }
        } else if (cycled) {
            warrior_select_idle(w, def, rng);
        }
        if (w.phase == WarriorPhase::Idle &&
            warrior_check_aggro(w, def, defs, world, hero, hb, rng, out_bullets, out_sound, true, w.aggro_mask, true)) {
            w.initial_delay = false;
        }
        break;
    }

    case WarriorPhase::Move: // case 4
        if (!warrior_check_aggro(w, def, defs, world, hero, hb, rng, out_bullets, out_sound, false, 0, false)) {
            // 0x44b460
            const float overshot = w.target_right ? (w.position.x - w.right) : (w.left - w.position.x);
            if (overshot <= 0.0f &&
                !turtle_blocked(world, w.position, warrior_bounds(w, defs), w.direction, def.max_velocity)) {
                w.velocity.x *= def.damp;
                accelerate_x(w.velocity.x, def.accel * static_cast<float>(w.direction), def.max_velocity);
                tick_periodic_sound(w.step_sound_ms, def.snd_step, out_sound);
            } else {
                w.direction = -w.direction;
                w.target_right = (w.direction > 0);
                warrior_enter_idle(w, def, rng, 1);
            }
        }
        break;

    case WarriorPhase::Run: // case 5
        // 0x44b360
        if (!turtle_blocked(world, w.position, warrior_bounds(w, defs), w.direction, def.max_run_velocity)) {
            w.velocity.x *= def.run_damp;
            accelerate_x(w.velocity.x, def.run_accel * static_cast<float>(w.direction), def.max_run_velocity);
            if (w.spawn.variant != 6) {
                tick_periodic_sound(w.run_sound_ms, def.snd_run, out_sound);
            }
            if (!warrior_check_aggro(w, def, defs, world, hero, hb, rng, out_bullets, out_sound, false, 0, false) && cycled) {
                warrior_enter_idle(w, def, rng, 1);
            }
        } else {
            w.direction = -w.direction;
            w.target_right = (w.direction > 0);
            warrior_enter_idle(w, def, rng, 1);
        }
        break;

    case WarriorPhase::AttackIntro: // case 6
        w.velocity.x *= def.idle_damp;
        if (cycled) {
            if (warrior_can_melee(w, def, defs, hero, hb, true, true)) {
                warrior_enter_hit_prefix_or_start(w, def, defs, hero, hb, out_sound);
            } else {
                warrior_enter_hit_outro(w, def, defs, world, hero, hb, rng, out_bullets, out_sound);
            }
        }
        break;

    case WarriorPhase::HitPrefix: // case 7
        w.velocity.x *= def.idle_damp;
        if (cycled) {
            warrior_enter_hit_start(w, def, out_sound);
        }
        break;

    case WarriorPhase::HitStart: // case 8
        warrior_lunge_move(w, def, defs, world, out_sound);
        if (cycled) {
            // 0x44ed10 -> 0x44ad30 direct melee hit damage!
            if (def.hit_dist > 0.0f &&
                enemy_sight_check(w.position, warrior_bounds(w, defs), hero.position, hb, def.hit_dist, 0.0f) != 0) {
                const int dir = enemy_hero_dir(w.position, warrior_bounds(w, defs), hero.position, hb);
                out_melee_hit = true;
                out_melee_damage = {
                    -def.damage_power,
                    {def.melee_vel_x * static_cast<float>(dir), def.melee_vel_y},
                    1107, 0, false
                };
            }
            if (def.hit_process) {
                w.phase = WarriorPhase::HitProcess;
                w.animation.select(*def.hit_process, false, false, true);
            } else if (def.hit_postfix) {
                w.phase = WarriorPhase::HitPostfix;
                w.animation.select(*def.hit_postfix, false, false, true);
            } else {
                warrior_enter_hit_delay_or_chain(w, def, defs, world, hero, hb, rng, out_bullets, out_sound);
            }
        }
        break;

    case WarriorPhase::HitProcess: // case 9
        warrior_lunge_move(w, def, defs, world, out_sound);
        if (cycled) {
            // 0x44ed70
            if (def.hit_postfix) {
                w.phase = WarriorPhase::HitPostfix;
                w.animation.select(*def.hit_postfix, false, false, true);
            } else {
                warrior_enter_hit_delay_or_chain(w, def, defs, world, hero, hb, rng, out_bullets, out_sound);
            }
        }
        break;

    case WarriorPhase::HitPostfix: // case 10
        w.velocity.x *= def.idle_damp;
        if (cycled) {
            warrior_enter_hit_delay_or_chain(w, def, defs, world, hero, hb, rng, out_bullets, out_sound);
        }
        break;

    case WarriorPhase::HitDelay: // case 11
        w.velocity.x *= def.idle_damp;
        if (cycled && w.timer_ms > def.hit_delay_ms) {
            if (warrior_can_melee(w, def, defs, hero, hb, true, true)) {
                warrior_enter_hit_prefix_or_start(w, def, defs, hero, hb, out_sound);
            } else {
                warrior_enter_hit_outro(w, def, defs, world, hero, hb, rng, out_bullets, out_sound);
            }
        }
        break;

    case WarriorPhase::AttackOutro: // case 12
        w.velocity.x *= def.idle_damp;
        if (cycled &&
            !warrior_check_aggro(w, def, defs, world, hero, hb, rng, out_bullets, out_sound, false, 0, false)) {
            warrior_enter_idle(w, def, rng, 0);
        }
        break;

    case WarriorPhase::ThrowIn: // case 13
        w.velocity.x *= def.idle_damp;
        if (cycled) {
            // 0x44ea30
            warrior_spawn_projectile(w, def, defs, out_bullets, out_sound);
            if (def.throw_out) {
                w.phase = WarriorPhase::ThrowOut;
                w.animation.select(*def.throw_out, false, false, true);
            } else {
                warrior_finish_throw_out(w, def, defs, world, hero, hb, rng, out_bullets, out_sound);
            }
        }
        break;

    case WarriorPhase::ThrowOut: // case 14
        w.velocity.x *= def.idle_damp;
        if (cycled) {
            warrior_finish_throw_out(w, def, defs, world, hero, hb, rng, out_bullets, out_sound);
        }
        break;

    case WarriorPhase::ThrowDelay: // case 15
        w.velocity.x *= def.idle_damp;
        if (cycled && w.timer_ms >= def.throw_delay_ms) {
            if (w.rapid_left > 0) {
                --w.rapid_left;
                warrior_enter_throw(w, def, defs, hero, hb, world, rng, out_bullets, out_sound);
            } else if (!warrior_check_aggro(w, def, defs, world, hero, hb, rng, out_bullets, out_sound, false, 0, false)) {
                warrior_patrol_choose_and_move(w, def, defs, world, rng);
            }
        }
        break;

    case WarriorPhase::Defeated:
        break;
    }

    const int st = static_cast<int>(w.phase);
    w.asleep_flag = (st == 0) || w.sleep_powerup;
    w.spiky_contact = def.damage_on_contact || (def.damage_on_attack && st >= 8 && st <= 12);

    w.velocity.y += def.gravity;
    const auto res = world.solve(w.position, w.velocity, warrior_bounds(w, defs), 0x72);
    w.position = {res.position.x + res.velocity.x, res.position.y + res.velocity.y};
    w.velocity = res.velocity;
    w.grounded = false;
    for (const auto& c : res.contacts) {
        if (c.normal.y < -0.5f) w.grounded = true;
    }
    w.animation.tick();
}

bool warrior_hero_contact(WarriorEnemyState& w, const EnemyDefinitions& defs, const HeroState& hero,
        CollisionBounds hb, bool& out_defeated, float& out_bounce_vel,
        unsigned& out_bounce_ms, HeroDamage& out_damage, std::string& out_sound) {
    // Binary-verified 0x440bf0 (cEnemyUnit::Contact):
    out_defeated = false;
    out_bounce_vel = 0.0f;
    out_bounce_ms = 0;
    out_sound.clear();
    if (w.phase == WarriorPhase::Defeated) return false;
    const auto& def = defs.warrior(w.spawn.variant);
    const auto wb = warrior_bounds(w, defs);
    if (!aabb_overlap(w.position, wb, hero.position, hb)) return false;

    // 0x440bf0 lines 26-31: touching a frozen enemy from any angle shatters/defeats it with no hero damage.
    if (w.frozen) {
        w.phase = WarriorPhase::Defeated;
        w.frozen = false;
        w.velocity = {0.0f, 5.0f};
        out_defeated = true;
        out_sound = def.sound_stun;
        return true;
    }

    const float hero_bottom = hero.position.y + hb.y + hb.height;
    if (hero_bottom < w.position.y + wb.y + wb.height * 0.8f) {
        if (!w.spiky_contact || w.asleep_flag) {
            w.phase = WarriorPhase::Defeated;
            w.velocity = {0.0f, 5.0f};
            out_defeated = true;
            out_bounce_vel = def.combat.impulse_vel;
            out_bounce_ms = def.combat.impulse_time_ms;
            out_sound = def.sound_stun;
            return true;
        }
    } else if (w.asleep_flag) {
        // 0x440bf0: sleeping enemies do not deal contact damage on side overlap.
        return false;
    }

    const float center = (hero.position.x + hb.x + hb.width * 0.5f) - (w.position.x + wb.x + wb.width * 0.5f);
    const int sign = center > 0.0f ? 1 : (center < 0.0f ? -1 : 0);
    const bool above = hero_bottom < w.position.y + wb.y + wb.height * 0.5f;
    out_damage = {
        -def.combat.coll_damage,
        {def.combat.damage_vel_x * static_cast<float>(sign), above ? -def.combat.damage_vel_y : def.combat.damage_vel_y},
        1107, 0, false
    };
    out_sound = def.sound_attack;
    return true;
}

// --- cFishWarrior (1119) ---
// Binary-verified: 0x443150 (Reset), 0x4438d0 (Update), 0x443670..0x4438a0, 0x444210.

std::vector<FishWarriorSpawn> decode_fish_warrior_spawns(const ObjectScene& objects) {
    std::vector<FishWarriorSpawn> out;
    for (std::size_t n = 0; n < objects.scene.instances.size(); ++n) {
        const auto& i = objects.scene.instances[n];
        if (i.type != 1119) continue;
        const auto p = i.position();
        if (!i.decoded || !p || !std::isfinite((*p)[0]) || !std::isfinite((*p)[1])) {
            throw std::runtime_error("Unsupported cFishWarrior instance");
        }
        FishWarriorSpawn sp;
        sp.original_index = n;
        sp.layer = objects.links.at(n).layer.value_or(0);
        sp.variant = static_cast<std::uint8_t>(read_u_tag(i, 139, 6, 0));
        sp.position = {(*p)[0], (*p)[1]};
        sp.initial_delay_ms = read_u32_or_u16_tag(i, 53, 0);
        sp.distance = read_i16_tag(i, 54, 0);
        sp.bob_amp = read_i16_tag(i, 55, 0);
        sp.jump_scale = static_cast<std::uint16_t>(read_u32_or_u16_tag(i, 67, 100));
        sp.idle_ms = read_u32_or_u16_tag(i, 140, 0);
        sp.cycle_ms = read_u32_or_u16_tag(i, 141, 1500);
        sp.boost_dist = static_cast<std::uint16_t>(read_u32_or_u16_tag(i, 142, 0));
        sp.jump_amp = read_i16_tag(i, 146, 0);
        out.push_back(sp);
    }
    return out;
}

CollisionBounds fish_warrior_bounds(const FishWarriorState& f, const EnemyDefinitions& defs) {
    const auto& def = defs.fish_warrior(f.spawn.variant);
    return scale_bounds(f.animation.clip(), def.scale);
}

void reset_fish_warrior(FishWarriorState& f, const EnemyDefinitions& defs) {
    // 0x443150
    const auto& def = defs.fish_warrior(f.spawn.variant);
    f.position = f.spawn.position;
    f.velocity = {};
    f.timer_ms = 0;
    f.attack_cooldown_ms = 0;
    f.turning = false;
    f.jump_origin_y = f.spawn.position.y;
    if (f.spawn.distance < 0) {
        f.direction = -1;
        f.left = f.spawn.position.x + static_cast<float>(f.spawn.distance);
        f.right = f.spawn.position.x;
    } else {
        f.direction = 1;
        f.left = f.spawn.position.x;
        f.right = f.spawn.position.x + static_cast<float>(f.spawn.distance);
    }
    f.bob_phase_ms = f.spawn.bob_amp < 0 ? f.spawn.cycle_ms + f.spawn.initial_delay_ms : f.spawn.initial_delay_ms;
    if (f.spawn.cycle_ms > 0 && f.spawn.bob_amp != 0) {
        const float amp = static_cast<float>(std::abs(f.spawn.bob_amp));
        const float angle = (static_cast<float>(f.bob_phase_ms) * 3.1415927f) / static_cast<float>(f.spawn.cycle_ms);
        f.position.y = f.spawn.position.y + std::sin(angle) * amp;
    }
    if (f.spawn.initial_delay_ms != 0) {
        f.phase = FishPhase::Delay;
        f.animation.select(def.idle ? *def.idle : def.swim, true, false, true);
    } else if (f.spawn.distance != 0 || f.spawn.bob_amp != 0) {
        f.phase = FishPhase::Swim;
        f.animation.select(def.swim, true, false, true);
    } else {
        f.phase = FishPhase::Idle;
        f.animation.select(def.idle ? *def.idle : def.swim, true, false, true);
    }
    f.spiky_contact = def.damage_on_contact;
    f.frozen = false;
    f.sleep_powerup = false;
}

void tick_fish_warrior(FishWarriorState& f, const EnemyDefinitions& defs, const CollisionWorld& world,
        const HeroState& hero, CollisionBounds hb, float map_height, std::string& out_sound,
        bool freeze_active, bool sleep_active) {
    // Binary-verified 0x4438d0 (cFishWarrior::Update) + 0x441410 (freeze/sleep powerups):
    out_sound.clear();
    const auto& def = defs.fish_warrior(f.spawn.variant);
    if (f.phase == FishPhase::Defeated) {
        f.frozen = false;
        f.sleep_powerup = false;
        f.velocity.y = 5.0f;
        f.position.y += f.velocity.y;
        if (f.position.y > map_height + 200.0f) f.position.y = map_height + 200.0f;
        f.animation.tick();
        return;
    }

    f.frozen = freeze_active;
    f.sleep_powerup = sleep_active;
    if (f.frozen || f.sleep_powerup) {
        f.velocity.x *= def.delay_damp_x;
        f.velocity.y *= def.delay_damp_x;
        if (!f.frozen) f.animation.tick();
        return;
    }

    f.timer_ms += 10;
    if (f.attack_cooldown_ms >= 10) f.attack_cooldown_ms -= 10;
    else f.attack_cooldown_ms = 0;

    const auto start_jump = [&]() {
        // 0x4437e0
        f.phase = FishPhase::JumpStart;
        f.animation.select(def.attack ? *def.attack : def.swim, true, false, true);
        f.velocity.x += def.impulse_jump_x * static_cast<float>(f.direction);
        const int jsign = f.spawn.jump_amp > 0 ? 1 : (f.spawn.jump_amp < 0 ? -1 : 0);
        f.velocity.y += static_cast<float>(f.spawn.jump_scale) * def.impulse_jump_y * 0.01f * static_cast<float>(jsign);
        f.jump_origin_y = f.position.y;
        if (!def.sound_attack.empty()) out_sound = def.sound_attack;
    };

    const bool cycled = anim_cycled(f.animation);
    if (f.turning && cycled) {
        f.turning = false;
        f.animation.select(f.phase == FishPhase::TurnWait && def.idle ? *def.idle : def.swim, true, false, true);
    }

    switch (f.phase) {
    case FishPhase::Delay: // case 2
        f.velocity.x *= def.delay_damp_x;
        if (f.timer_ms > f.spawn.initial_delay_ms) {
            f.timer_ms = 0;
            f.phase = (f.spawn.distance != 0 || f.spawn.bob_amp != 0) ? FishPhase::Swim : FishPhase::Idle;
            f.animation.select(f.phase == FishPhase::Swim ? def.swim : (def.idle ? *def.idle : def.swim), true, false, true);
        }
        break;

    case FishPhase::Idle: // case 1
        f.velocity.x *= def.delay_damp_x;
        if (f.spawn.cycle_ms > 0 && f.spawn.bob_amp != 0) {
            const float amp = static_cast<float>(std::abs(f.spawn.bob_amp));
            const float angle = (static_cast<float>(f.bob_phase_ms) * 3.1415927f) / static_cast<float>(f.spawn.cycle_ms);
            f.position.y = f.spawn.position.y + std::sin(angle) * amp;
            f.bob_phase_ms = (f.bob_phase_ms + 10U) % (f.spawn.cycle_ms * 2U);
        }
        break;

    case FishPhase::TurnWait: // case 3
        f.velocity.x *= def.delay_damp_x;
        f.velocity.y *= def.delay_damp_x;
        if (f.timer_ms > f.spawn.idle_ms && cycled) {
            f.phase = FishPhase::Swim;
            f.animation.select(def.swim, true, false, true);
        }
        break;

    case FishPhase::Swim: { // case 4
        f.velocity.x *= def.move_damp_x;
        const bool boosted = !f.turning && f.spawn.boost_dist > 0 &&
            enemy_sight_check(f.position, fish_warrior_bounds(f, defs), hero.position, hb,
                              static_cast<float>(f.spawn.boost_dist), 0.0f) != 0;
        if (boosted) {
            accelerate_x(f.velocity.x, def.boost_x * static_cast<float>(f.direction), def.max_boost_x);
        } else if (f.spawn.distance != 0) {
            accelerate_x(f.velocity.x, def.velocity_x * static_cast<float>(f.direction), def.max_velocity_x);
        }
        f.position.x += f.velocity.x;
        if (f.spawn.distance != 0 &&
            ((f.direction > 0 && f.position.x > f.right) || (f.direction < 0 && f.position.x < f.left))) {
            f.direction = -f.direction;
            if (f.spawn.idle_ms != 0) {
                f.timer_ms = 0;
                f.phase = FishPhase::TurnWait;
            }
            if (def.turn) {
                f.turning = true;
                f.animation.select(*def.turn, false, false, true);
            }
        } else if (!f.turning && def.can_jump_attack && f.spawn.jump_amp != 0 && f.attack_cooldown_ms == 0) {
            // 0x444210: vertical trigger check
            const int s_dir = (def.start_jump > 0.0f ? 1 : (def.start_jump < 0.0f ? -1 : 0)) *
                              (f.spawn.jump_amp > 0 ? 1 : -1);
            const int v_sight = enemy_vertical_sight(f.position, fish_warrior_bounds(f, defs), hero.position, hb,
                                                     static_cast<float>(std::abs(f.spawn.jump_amp)), def.delta_jump_attack);
            if (v_sight != 0 && v_sight == s_dir) {
                start_jump();
                f.attack_cooldown_ms = 500;
            }
        }
        if (f.phase == FishPhase::Swim && f.spawn.cycle_ms > 0 && f.spawn.bob_amp != 0) {
            const float amp = static_cast<float>(std::abs(f.spawn.bob_amp));
            const float angle = (static_cast<float>(f.bob_phase_ms) * 3.1415927f) / static_cast<float>(f.spawn.cycle_ms);
            f.position.y = f.spawn.position.y + std::sin(angle) * amp;
            f.bob_phase_ms = (f.bob_phase_ms + 10U) % (f.spawn.cycle_ms * 2U);
        }
        break;
    }

    case FishPhase::JumpStart: { // case 5
        f.velocity.x *= def.jump_damp_x;
        f.velocity.y *= def.jump_damp_y;
        const float max_dist = static_cast<float>(std::abs(f.spawn.jump_amp));
        if (std::abs(f.jump_origin_y - f.position.y) <= max_dist) {
            const int jsign = f.spawn.jump_amp > 0 ? 1 : (f.spawn.jump_amp < 0 ? -1 : 0);
            f.velocity.y += def.start_jump * static_cast<float>(jsign);
        } else {
            f.phase = FishPhase::JumpFinish;
        }
        if (def.terrain_expl) {
            const auto res = world.solve(f.position, f.velocity, fish_warrior_bounds(f, defs), 0x60, 0.0f, 0.0f, 1.0f);
            f.position = {res.position.x + res.velocity.x, res.position.y + res.velocity.y};
            if (!res.contacts.empty()) {
                f.phase = FishPhase::Defeated;
                f.velocity = {0.0f, 5.0f};
                if (!def.sound_stun.empty()) out_sound = def.sound_stun;
            }
        } else {
            f.position.x += f.velocity.x;
            f.position.y += f.velocity.y;
        }
        break;
    }

    case FishPhase::JumpFinish: { // case 6
        f.velocity.x *= def.jump_damp_x;
        f.velocity.y *= def.jump_damp_y;
        bool done = false;
        if (f.spawn.jump_amp < 1) {
            if (f.position.y <= f.jump_origin_y) f.velocity.y -= def.finish_jump;
            else done = true;
        } else {
            if (f.jump_origin_y <= f.position.y) f.velocity.y += def.finish_jump;
            else done = true;
        }
        if (done) {
            f.velocity.y = 0.0f;
            f.phase = (f.spawn.distance != 0 || f.spawn.bob_amp != 0) ? FishPhase::Swim : FishPhase::Idle;
            f.animation.select(f.phase == FishPhase::Swim ? def.swim : (def.idle ? *def.idle : def.swim), true, false, true);
        } else {
            f.position.x += f.velocity.x;
            f.position.y += f.velocity.y;
        }
        break;
    }

    case FishPhase::Stop:
    case FishPhase::Defeated:
        break;
    }

    f.spiky_contact = def.damage_on_contact ||
        (def.damage_on_jump && (f.phase == FishPhase::JumpStart || f.phase == FishPhase::JumpFinish));
    f.animation.tick();
}

bool fish_warrior_hero_contact(FishWarriorState& f, const EnemyDefinitions& defs, const HeroState& hero,
        CollisionBounds hb, bool& out_defeated, float& out_bounce_vel,
        unsigned& out_bounce_ms, HeroDamage& out_damage, std::string& out_sound) {
    out_defeated = false;
    out_bounce_vel = 0.0f;
    out_bounce_ms = 0;
    out_sound.clear();
    if (f.phase == FishPhase::Defeated) return false;
    const auto& def = defs.fish_warrior(f.spawn.variant);
    const auto fb = fish_warrior_bounds(f, defs);
    if (!aabb_overlap(f.position, fb, hero.position, hb)) return false;

    // 0x440bf0: touching a frozen fish/bird immediately defeats it with no hero damage.
    if (f.frozen) {
        f.phase = FishPhase::Defeated;
        f.frozen = false;
        f.velocity = {0.0f, 5.0f};
        out_defeated = true;
        out_sound = def.sound_stun;
        return true;
    }

    const bool is_water_fish = (f.spawn.variant == 0 || f.spawn.variant == 1 || f.spawn.variant == 3);
    const float hero_bottom = hero.position.y + hb.y + hb.height;
    const float hero_cx = hero.position.x + hb.x + hb.width * 0.5f;
    const float hero_cy = hero.position.y + hb.y + hb.height * 0.5f;
    const float enemy_cx = f.position.x + fb.x + fb.width * 0.5f;
    const float enemy_cy = f.position.y + fb.y + fb.height * 0.5f;
    if (is_water_fish && hero.swimming) {
        const bool dashing = (100U - hero.swim_boost) < 50U;
        const auto sign_f = [](float v) -> int { return v > 0.0f ? 1 : (v < 0.0f ? -1 : 0); };
        const bool horiz_swim = (hero.animation == "swim") ||
            (hero.animation == "swim_idle_in" && std::abs(hero.velocity.x) >= std::abs(hero.velocity.y));
        const int dir_to_enemy = horiz_swim ? sign_f(enemy_cx - hero_cx) : sign_f(enemy_cy - hero_cy);
        const int vel_dir = horiz_swim ? sign_f(hero.velocity.x) : sign_f(hero.velocity.y);
        if (dashing && (!f.spiky_contact || f.sleep_powerup) && vel_dir != 0 && (dir_to_enemy == vel_dir || dir_to_enemy == 0)) {
            f.phase = FishPhase::Defeated;
            f.velocity = {0.0f, 5.0f};
            out_defeated = true;
            out_sound = def.sound_stun;
            return true;
        }
    } else if ((!f.spiky_contact || f.sleep_powerup) && hero_bottom < f.position.y + fb.y + fb.height * 0.8f) {
        f.phase = FishPhase::Defeated;
        f.velocity = {0.0f, 5.0f};
        out_defeated = true;
        out_bounce_vel = def.combat.impulse_vel;
        out_bounce_ms = def.combat.impulse_time_ms;
        out_sound = def.sound_stun;
        return true;
    }
    if (f.sleep_powerup) return false;

    const float center = hero_cx - enemy_cx;
    const int sign = center > 0.0f ? 1 : (center < 0.0f ? -1 : 0);
    const bool above = hero_bottom < f.position.y + fb.y + fb.height * 0.5f;
    out_damage = {
        -def.combat.coll_damage,
        {def.combat.damage_vel_x * static_cast<float>(sign), above ? -def.combat.damage_vel_y : def.combat.damage_vel_y},
        1119, 0, false
    };
    out_sound = def.sound_attack;
    return true;
}

// --- cBombBird (1122) ---
// Binary-verified: 0x43bab0 (Launch), 0x43bd00 (OffEdge), 0x43bd50 (Update), 0x43d950 (DropCheck), 0x43da30 (DropBomb).

std::vector<BombBirdSpawn> decode_bomb_bird_spawns(const ObjectScene& objects) {
    std::vector<BombBirdSpawn> out;
    for (std::size_t n = 0; n < objects.scene.instances.size(); ++n) {
        const auto& i = objects.scene.instances[n];
        if (i.type != 1122) continue;
        const auto p = i.position();
        if (!i.decoded || !p || !std::isfinite((*p)[0]) || !std::isfinite((*p)[1])) {
            throw std::runtime_error("Unsupported cBombBird instance");
        }
        BombBirdSpawn sp;
        sp.original_index = n;
        sp.layer = objects.links.at(n).layer.value_or(0);
        sp.variant = static_cast<std::uint8_t>(read_u_tag(i, 139, 6, 0));
        sp.position = {(*p)[0], (*p)[1]};
        sp.distance = read_i16_tag(i, 54, 100);
        sp.bob_amp = read_i16_tag(i, 55, 30);
        sp.respawn_ms = read_u32_or_u16_tag(i, 140, 0);
        sp.cycle_ms = read_u32_or_u16_tag(i, 141, 3000);
        out.push_back(sp);
    }
    return out;
}

CollisionBounds bomb_bird_bounds(const BombBirdState& b, const EnemyDefinitions& defs) {
    const auto& def = defs.bomb_bird(b.spawn.variant);
    return scale_bounds(b.animation.clip(), def.scale);
}

static void launch_bomb_bird(BombBirdState& b, const EnemyDefinitions& defs, float map_width) {
    // 0x43bab0
    const auto& def = defs.bomb_bird(b.spawn.variant);
    b.direction = b.spawn.distance > 0 ? 1 : -1;
    b.position.x = b.direction > 0 ? -40.0f : map_width + 40.0f;
    b.velocity = {static_cast<float>(b.direction) * def.start_velocity, 0.0f};
    b.active = true;
    b.phase = BombBirdPhase::Flying;
    b.timer_ms = 0;
    b.carrying_bomb = def.has_bomb && def.fly_bomb.has_value();
    b.bob_phase_ms = b.spawn.bob_amp < 0 ? b.spawn.cycle_ms : 0U;
    if (b.spawn.cycle_ms > 0) {
        const float amp = static_cast<float>(std::abs(b.spawn.bob_amp));
        const float angle = (static_cast<float>(b.bob_phase_ms) * 3.1415927f) / static_cast<float>(b.spawn.cycle_ms);
        b.position.y = b.spawn.position.y + std::sin(angle) * amp;
    }
    if (b.carrying_bomb && def.fly_bomb) {
        b.animation.select(*def.fly_bomb, true, false, true);
    } else {
        b.animation.select(def.fly_empty, true, false, true);
    }
}

void reset_bomb_bird(BombBirdState& b, const EnemyDefinitions& defs, float map_width) {
    b.position = b.spawn.position;
    b.frozen = false;
    b.sleep_powerup = false;
    launch_bomb_bird(b, defs, map_width);
}

void tick_bomb_bird(BombBirdState& b, const EnemyDefinitions& defs, const HeroState& hero,
        float map_width, float map_height, std::vector<BulletState>& out_bullets, std::string& out_sound,
        bool freeze_active, bool sleep_active) {
    // 0x43bd50 + 0x43dd30 (freeze) / 0x43dd80 (sleep):
    out_sound.clear();
    const auto& def = defs.bomb_bird(b.spawn.variant);
    if (b.phase == BombBirdPhase::Defeated) {
        b.frozen = false;
        b.sleep_powerup = false;
        b.velocity.x *= 0.98f;
        b.velocity.y += 0.25f;
        b.position.x += b.velocity.x;
        b.position.y += b.velocity.y;
        if (b.position.y > map_height + 200.0f) b.active = false;
        b.animation.tick();
        return;
    }

    const bool is_water_ride = (b.spawn.variant == 2 || b.spawn.variant == 3);
    if (b.active && ((freeze_active && !b.frozen) || (sleep_active && !b.sleep_powerup)) && !is_water_ride) {
        // 0x43dd30 / 0x43dd80: airborne cBombBird (ride_bomb / ride_bird) immediately falls out of sky.
        b.phase = BombBirdPhase::Defeated;
        b.velocity.y = 5.0f;
        b.frozen = false;
        b.sleep_powerup = false;
        if (!def.sound_stun.empty()) out_sound = def.sound_stun;
        return;
    }
    b.frozen = freeze_active;
    b.sleep_powerup = sleep_active;
    if (b.active && (b.frozen || b.sleep_powerup)) {
        b.velocity.x *= def.idle_damp;
        if (!b.frozen) b.animation.tick();
        return;
    }

    b.timer_ms += 10;
    if (!b.active) {
        if (b.spawn.respawn_ms != 0 && b.timer_ms > b.spawn.respawn_ms) {
            launch_bomb_bird(b, defs, map_width);
        }
        return;
    }

    accelerate_x(b.velocity.x, def.start_accel * static_cast<float>(b.direction), def.start_velocity);
    b.position.x += b.velocity.x;
    if (b.spawn.cycle_ms > 0) {
        const float amp = static_cast<float>(std::abs(b.spawn.bob_amp));
        const float angle = (static_cast<float>(b.bob_phase_ms) * 3.1415927f) / static_cast<float>(b.spawn.cycle_ms);
        const float next_y = b.spawn.position.y + std::sin(angle) * amp;
        b.velocity.y = next_y - b.position.y;
        b.position.y = next_y;
        b.bob_phase_ms = (b.bob_phase_ms + 10U) % (b.spawn.cycle_ms * 2U);
    }

    // 0x43d950 + 0x43da30: drop bomb when hero horizontally overlaps bird bounds and is below bird bottom.
    const auto bb = bomb_bird_bounds(b, defs);
    const float bx0 = b.position.x + bb.x;
    const float bx1 = bx0 + bb.width;
    const float by1 = b.position.y + bb.y + bb.height;
    const bool x_overlap = (hero.position.x + 20.0f > bx0) && (hero.position.x - 20.0f < bx1);
    if (b.carrying_bomb && x_overlap && hero.position.y >= by1) {
        b.carrying_bomb = false;
        b.animation.select(def.fly_empty, true, false, true);
        BulletState bomb;
        bomb.kind = BulletKind::Bomb;
        bomb.owner_index = b.spawn.original_index;
        bomb.layer = b.spawn.layer;
        bomb.image = defs.bomb_image();
        bomb.position = {bx0 + bb.width * 0.5f, by1 + (defs.bomb_image() ? static_cast<float>(defs.bomb_image()->height) * 0.5f : 12.0f)};
        bomb.velocity = {b.velocity.x, b.velocity.y};
        bomb.gravity = 0.3f;
        bomb.damp_x = 0.98f;
        bomb.damp_y = 0.98f;
        bomb.bounds = {-12.0f, -12.0f, 24.0f, 24.0f};
        out_bullets.push_back(std::move(bomb));
        out_sound = def.sound_attack;
    }

    // 0x43bd00: deactivate when leaving opposite map edge.
    if ((b.direction > 0 && bx0 > map_width) || (b.direction < 0 && bx1 < 0.0f)) {
        b.active = false;
        b.timer_ms = 0;
        b.phase = BombBirdPhase::Waiting;
    }
    b.animation.tick();
}

bool bomb_bird_hero_contact(BombBirdState& b, const EnemyDefinitions& defs, const HeroState& hero,
        CollisionBounds hb, bool& out_defeated, float& out_bounce_vel,
        unsigned& out_bounce_ms, HeroDamage& out_damage, std::string& out_sound) {
    out_defeated = false;
    out_bounce_vel = 0.0f;
    out_bounce_ms = 0;
    out_sound.clear();
    if (!b.active || b.phase == BombBirdPhase::Defeated) return false;
    const auto& def = defs.bomb_bird(b.spawn.variant);
    const auto bb = bomb_bird_bounds(b, defs);
    if (!aabb_overlap(b.position, bb, hero.position, hb)) return false;

    // 0x440bf0: touching a frozen bird/rider immediately defeats it with no hero damage.
    if (b.frozen) {
        b.phase = BombBirdPhase::Defeated;
        b.frozen = false;
        b.velocity = {0.0f, 5.0f};
        out_defeated = true;
        out_sound = def.sound_stun;
        return true;
    }

    const bool is_water_ride = (b.spawn.variant == 2 || b.spawn.variant == 3);
    const float hero_bottom = hero.position.y + hb.y + hb.height;
    const float hero_cx = hero.position.x + hb.x + hb.width * 0.5f;
    const float hero_cy = hero.position.y + hb.y + hb.height * 0.5f;
    const float enemy_cx = b.position.x + bb.x + bb.width * 0.5f;
    const float enemy_cy = b.position.y + bb.y + bb.height * 0.5f;
    if (is_water_ride && hero.swimming) {
        const bool dashing = (100U - hero.swim_boost) < 50U;
        const auto sign_f = [](float v) -> int { return v > 0.0f ? 1 : (v < 0.0f ? -1 : 0); };
        const bool horiz_swim = (hero.animation == "swim") ||
            (hero.animation == "swim_idle_in" && std::abs(hero.velocity.x) >= std::abs(hero.velocity.y));
        const int dir_to_enemy = horiz_swim ? sign_f(enemy_cx - hero_cx) : sign_f(enemy_cy - hero_cy);
        const int vel_dir = horiz_swim ? sign_f(hero.velocity.x) : sign_f(hero.velocity.y);
        if (dashing && def.can_stomp && vel_dir != 0 && (dir_to_enemy == vel_dir || dir_to_enemy == 0)) {
            b.phase = BombBirdPhase::Defeated;
            b.velocity = {0.0f, 5.0f};
            out_defeated = true;
            out_sound = def.sound_stun;
            return true;
        }
    } else if (def.can_stomp && hero_bottom < b.position.y + bb.y + bb.height * 0.8f) {
        b.phase = BombBirdPhase::Defeated;
        b.velocity = {0.0f, 5.0f};
        out_defeated = true;
        out_bounce_vel = def.combat.impulse_vel;
        out_bounce_ms = def.combat.impulse_time_ms;
        out_sound = def.sound_stun;
        return true;
    }
    if (b.sleep_powerup) return false;

    const float center = hero_cx - enemy_cx;
    const int sign = center > 0.0f ? 1 : (center < 0.0f ? -1 : 0);
    const bool above = hero_bottom < b.position.y + bb.y + bb.height * 0.5f;
    out_damage = {
        -def.combat.coll_damage,
        {def.combat.damage_vel_x * static_cast<float>(sign), above ? -def.combat.damage_vel_y : def.combat.damage_vel_y},
        1122, 0, false
    };
    out_sound = def.sound_attack;
    return true;
}

} // namespace ag
