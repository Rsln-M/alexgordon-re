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

} // namespace

EnemyDefinitions::EnemyDefinitions(const AssetSource& assets) {
    // 0x44a530: cWarrior variant table (skip 7=turtle, handled by turtles.cpp).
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
        d.accel = read_float(ini, "param", "accel", 0.5f);
        d.max_velocity = read_float(ini, "param", "max_velocity", 1.5f);
        d.damp = read_float(ini, "param", "damp", 0.8f);
        d.gravity = read_float(ini, "param", "gravity", 0.5f);
        d.idle_damp = read_float(ini, "param", "idle_damp", 0.5f);
        d.run_accel = read_float(ini, "param", "run_accel", d.accel);
        d.max_run_velocity = read_float(ini, "param", "max_run_velocity", d.max_velocity);
        d.run_damp = read_float(ini, "param", "run_damp", d.damp);
        d.attack_dist = read_float(ini, "param", "attack_dist", 0.0f);
        d.hit_dist = read_float(ini, "param", "hit_dist", 0.0f);
        d.watch_dist = read_float(ini, "param", "watch_dist", 0.0f);
        d.throw_dist = read_float(ini, "param", "throw_dist", 0.0f);
        d.throw_id = static_cast<int>(read_float(ini, "param", "throw_id", 0.0f));
        d.throw_rapid = static_cast<int>(read_float(ini, "param", "throw_rapid", 0.0f));
        d.damage_on_contact = read_float(ini, "param", "damage_on_contact", 0.0f) > 0.0f;
        d.sleep = load_optional_clip(assets, ini, "sleep");
        d.sleep_out = load_optional_clip(assets, ini, "sleep_out");
        for (const char* k : {"idle0", "idle1", "idle2", "idle3"}) {
            if (auto c = load_optional_clip(assets, ini, k)) d.idles.push_back(std::move(*c));
        }
        d.move = load_required_clip(assets, ini, "move");
        if (d.idles.empty()) d.idles.push_back(d.move);
        d.run = load_optional_clip(assets, ini, "run");
        d.hit_start = load_optional_clip(assets, ini, "hit_start");
        d.hit_process = load_optional_clip(assets, ini, "hit_process");
        d.throw_in = load_optional_clip(assets, ini, "throw_in");
        d.throw_out = load_optional_clip(assets, ini, "throw_out");
        d.combat = read_combat_params(ini);
        d.sound_stun = read_str(ini, "sound", "stun");
        d.sound_attack = read_str(ini, "sound", "attack");
        if (d.sound_attack.empty() && sp.id == 6) {
            d.sound_attack = read_str(ini, "snd_run", "name");
        }
        d.sound_fire = read_str(ini, "sound", "fire");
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
        d.max_velocity_x = read_float(ini, "param", "max_velocity_x", 0.7f);
        d.max_velocity_y = read_float(ini, "param", "max_velocity_y", 1.5f);
        d.damp_y = read_float(ini, "param", "damp_y", 0.9f);
        d.attack_dist = read_float(ini, "param", "attack_dist", 50.0f);
        d.jump_damp_x = read_float(ini, "param", "jump_damp_x", 0.98f);
        d.jump_damp_y = read_float(ini, "param", "jump_damp_y", 0.98f);
        d.can_jump_attack = read_float(ini, "param", "can_jump_attack", 0.0f) > 0.0f;
        d.damage_on_contact = read_float(ini, "param", "damage_on_contact", 0.0f) > 0.0f;
        d.delta_jump_attack = read_float(ini, "param", "delta_jump_attack", 0.0f);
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
    const auto res = world.solve(b.position, b.velocity, b.bounds, 0x62, 0.0f, 0.5f, 0.92f);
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
    const auto& def = defs.warrior(w.spawn.variant);
    w.position = w.spawn.position;
    w.velocity = {};
    w.timer_ms = 0;
    w.attack_cooldown_ms = 0;
    w.fired_this_cycle = false;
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
        w.animation.select(*def.sleep, true, w.direction > 0, true);
        w.initial_delay = false;
    } else {
        w.phase = WarriorPhase::Idle;
        rng = rng * 0x343fdU + 0x269ec3U;
        const std::size_t idx = (((rng >> 16) & 0x7fffU) * def.idles.size()) >> 15;
        w.animation.select(def.idles[idx], true, w.direction > 0, true);
        w.initial_delay = w.spawn.initial_delay_ms != 0;
    }
    const auto b = warrior_bounds(w, defs);
    const auto res = world.solve(w.position, {}, b, 0x62, 0.0f, 0.5f, 0.92f);
    w.position = res.position;
}

void tick_warrior(WarriorEnemyState& w, const EnemyDefinitions& defs, const CollisionWorld& world,
        const HeroState& hero, float map_height, std::uint32_t& rng,
        std::vector<BulletState>& out_bullets, std::string& out_sound) {
    out_sound.clear();
    const auto& def = defs.warrior(w.spawn.variant);
    if (w.attack_cooldown_ms >= 10) w.attack_cooldown_ms -= 10;
    else w.attack_cooldown_ms = 0;

    if (w.phase == WarriorPhase::Defeated) {
        w.velocity.y += def.gravity;
        w.position.y += w.velocity.y;
        if (w.position.y > map_height + 200.0f) w.position.y = map_height + 200.0f;
        w.animation.tick();
        return;
    }

    w.timer_ms += 10;
    const float dx_hero = hero.position.x - w.position.x;
    const float dy_hero = hero.position.y - w.position.y;
    const float dist_x = std::abs(dx_hero);
    const float dist_y = std::abs(dy_hero);

    if (w.phase == WarriorPhase::Sleep) {
        w.velocity.x *= def.idle_damp;
        if (def.watch_dist > 0.0f && dist_x <= def.watch_dist && dist_y <= 200.0f) {
            w.phase = WarriorPhase::Idle;
            w.timer_ms = 0;
            w.direction = dx_hero >= 0.0f ? 1 : -1;
            w.animation.select(def.idles[0], true, w.direction > 0, true);
        }
    } else if (w.phase == WarriorPhase::Idle) {
        w.velocity.x *= def.idle_damp;
        const std::uint32_t wait_ms = w.initial_delay ? w.spawn.initial_delay_ms : w.spawn.idle_ms;
        if (w.timer_ms > wait_ms) {
            w.initial_delay = false;
            w.timer_ms = 0;
            // Ranged check (0x44f080 / 0x44e970).
            if (def.throw_id != 0 && def.throw_dist > 0.0f && dist_x <= def.throw_dist && dist_y <= 160.0f && w.attack_cooldown_ms == 0) {
                if (def.throw_rapid == 0 && dx_hero != 0.0f) {
                    w.direction = dx_hero > 0.0f ? 1 : -1;
                }
                w.phase = WarriorPhase::Throw;
                w.fired_this_cycle = false;
                const auto& clip = def.throw_in ? *def.throw_in : (def.throw_out ? *def.throw_out : def.idles[0]);
                w.animation.select(clip, false, w.direction > 0, true);
            } else {
                if (w.spawn.distance != 0) {
                    const float next_pos = w.position.x + static_cast<float>(w.direction) * def.max_velocity;
                    if ((w.direction > 0 && next_pos > w.right) || (w.direction < 0 && next_pos < w.left) ||
                        turtle_blocked(world, w.position, warrior_bounds(w, defs), w.direction, def.max_velocity)) {
                        w.direction = -w.direction;
                        w.target_right = w.direction > 0;
                    }
                }
                w.phase = WarriorPhase::Move;
                w.animation.select(def.move, true, w.direction > 0, true);
            }
        }
    } else if (w.phase == WarriorPhase::Throw) {
        w.velocity.x *= def.idle_damp;
        if (!w.fired_this_cycle && (w.timer_ms >= 150 || !def.throw_in)) {
            w.fired_this_cycle = true;
            // 0x44aec0: spawn arrow (throw_id==2) or stone (throw_id==1).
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
                bullet.bounds = {-12.0f, -4.0f, 24.0f, 8.0f};
            } else {
                bullet.kind = BulletKind::Stone;
                bullet.image = defs.stone_image();
                bullet.position.y = w.position.y + b.y + b.height * 0.5f;
                bullet.velocity = {static_cast<float>(w.direction) * 5.0f, -7.0f};
                bullet.gravity = 0.5f;
                bullet.bounds = {-10.0f, -10.0f, 20.0f, 20.0f};
            }
            out_bullets.push_back(std::move(bullet));
            out_sound = def.sound_fire;
            w.attack_cooldown_ms = 800;
            if (def.throw_out) {
                w.animation.select(*def.throw_out, false, w.direction > 0, true);
            }
        }
        if (w.timer_ms >= 350) {
            w.phase = WarriorPhase::Idle;
            w.timer_ms = 0;
            rng = rng * 0x343fdU + 0x269ec3U;
            const std::size_t idx = (((rng >> 16) & 0x7fffU) * def.idles.size()) >> 15;
            w.animation.select(def.idles[idx], true, w.direction > 0, true);
        }
    } else if (w.phase == WarriorPhase::Move || w.phase == WarriorPhase::Attack) {
        if (def.throw_id != 0 && def.throw_dist > 0.0f && dist_x <= def.throw_dist && dist_y <= 160.0f && w.attack_cooldown_ms == 0) {
            w.phase = WarriorPhase::Idle;
            w.timer_ms = w.spawn.idle_ms + 10;
        } else {
            const bool chase = def.attack_dist > 0.0f && dist_x <= def.attack_dist && dist_y <= 140.0f;
            if (chase && dx_hero != 0.0f && w.spawn.distance != 0) {
                const int want_dir = dx_hero > 0.0f ? 1 : -1;
                if ((want_dir > 0 && w.position.x < w.right) || (want_dir < 0 && w.position.x > w.left)) {
                    w.direction = want_dir;
                }
            }
            const float accel = chase ? def.run_accel : def.accel;
            const float max_v = chase ? def.max_run_velocity : def.max_velocity;
            const float damp = chase ? def.run_damp : def.damp;
            w.velocity.x = (w.velocity.x + static_cast<float>(w.direction) * accel) * damp;
            w.velocity.x = std::clamp(w.velocity.x, -max_v, max_v);

            const bool at_bound = (w.spawn.distance == 0) ||
                (w.direction > 0 && w.position.x >= w.right) ||
                (w.direction < 0 && w.position.x <= w.left);
            const bool blocked = turtle_blocked(world, w.position, warrior_bounds(w, defs), w.direction, max_v);
            if (at_bound || blocked) {
                w.phase = WarriorPhase::Idle;
                w.timer_ms = 0;
                rng = rng * 0x343fdU + 0x269ec3U;
                const std::size_t idx = (((rng >> 16) & 0x7fffU) * def.idles.size()) >> 15;
                w.animation.select(def.idles[idx], true, w.direction > 0, true);
            } else if (def.hit_dist > 0.0f && dist_x <= def.hit_dist && dist_y <= 100.0f && def.hit_process && w.phase != WarriorPhase::Attack) {
                w.phase = WarriorPhase::Attack;
                w.animation.select(*def.hit_process, true, w.direction > 0, true);
            }
        }
    }

    w.velocity.y += def.gravity;
    const auto res = world.solve(w.position, w.velocity, warrior_bounds(w, defs), 0x62, 0.0f, 0.5f, 0.92f);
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
    out_defeated = false;
    out_sound.clear();
    if (w.phase == WarriorPhase::Defeated) return false;
    const auto& def = defs.warrior(w.spawn.variant);
    const auto wb = warrior_bounds(w, defs);
    if (!aabb_overlap(w.position, wb, hero.position, hb)) return false;

    const float hero_bottom = hero.position.y + hb.y + hb.height;
    if (!def.damage_on_contact && hero_bottom < w.position.y + wb.y + wb.height * 0.8f) {
        w.phase = WarriorPhase::Defeated;
        w.velocity = {0.0f, 5.0f};
        out_defeated = true;
        out_bounce_vel = def.combat.impulse_vel;
        out_bounce_ms = def.combat.impulse_time_ms;
        out_sound = def.sound_stun;
        return true;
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
        sp.idle_ms = read_u32_or_u16_tag(i, 140, 0);
        sp.cycle_ms = read_u32_or_u16_tag(i, 141, 1500);
        sp.attack_ms = read_u32_or_u16_tag(i, 142, 0);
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
    const auto& def = defs.fish_warrior(f.spawn.variant);
    f.position = f.spawn.position;
    f.velocity = {};
    f.timer_ms = 0;
    f.attack_cooldown_ms = 0;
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
    f.phase = f.spawn.initial_delay_ms != 0 ? FishPhase::Delay : (f.spawn.distance != 0 ? FishPhase::Swim : FishPhase::Idle);
    f.animation.select(def.swim, true, f.direction > 0, true);
}

void tick_fish_warrior(FishWarriorState& f, const EnemyDefinitions& defs, const HeroState& hero, float map_height) {
    const auto& def = defs.fish_warrior(f.spawn.variant);
    if (f.phase == FishPhase::Defeated) {
        f.velocity.y = 5.0f;
        f.position.y += f.velocity.y;
        if (f.position.y > map_height + 200.0f) f.position.y = map_height + 200.0f;
        f.animation.tick();
        return;
    }
    f.timer_ms += 10;
    if (f.attack_cooldown_ms >= 10) f.attack_cooldown_ms -= 10;
    else f.attack_cooldown_ms = 0;

    if (f.phase == FishPhase::Delay) {
        f.velocity.x *= def.delay_damp_x;
        if (f.timer_ms >= f.spawn.initial_delay_ms) {
            f.timer_ms = 0;
            f.phase = f.spawn.distance != 0 ? FishPhase::Swim : FishPhase::Idle;
        }
        f.animation.tick();
        return;
    }

    if (f.phase == FishPhase::Idle) {
        f.velocity.x *= def.delay_damp_x;
        if (f.timer_ms >= f.spawn.idle_ms && f.spawn.distance != 0) {
            f.timer_ms = 0;
            f.phase = FishPhase::Swim;
            f.animation.select(def.swim, true, f.direction > 0, true);
        }
    } else if (f.phase == FishPhase::Swim || f.phase == FishPhase::Lunge) {
        if (f.spawn.distance != 0) {
            f.velocity.x = (f.velocity.x + static_cast<float>(f.direction) * 0.2f) * def.move_damp_x;
            f.velocity.x = std::clamp(f.velocity.x, -def.max_velocity_x, def.max_velocity_x);
            f.position.x += f.velocity.x;
            if (f.direction > 0 && f.position.x >= f.right) {
                f.position.x = f.right;
                f.direction = -1;
                if (f.spawn.idle_ms > 0) {
                    f.phase = FishPhase::Idle;
                    f.timer_ms = 0;
                }
                f.animation.select(def.swim, true, false, true);
            } else if (f.direction < 0 && f.position.x <= f.left) {
                f.position.x = f.left;
                f.direction = 1;
                if (f.spawn.idle_ms > 0) {
                    f.phase = FishPhase::Idle;
                    f.timer_ms = 0;
                }
                f.animation.select(def.swim, true, true, true);
            }
        }
        if (f.spawn.cycle_ms > 0 && f.spawn.bob_amp != 0) {
            const float amp = static_cast<float>(std::abs(f.spawn.bob_amp));
            const float angle = (static_cast<float>(f.bob_phase_ms) * 3.1415927f) / static_cast<float>(f.spawn.cycle_ms);
            f.position.y = f.spawn.position.y + std::sin(angle) * amp;
            f.bob_phase_ms = (f.bob_phase_ms + 10U) % (f.spawn.cycle_ms * 2U);
        }
        // Jump/dive lunge for jump_fish/fly_bird/kamikaze when hero is near.
        const float dx = std::abs(hero.position.x - f.position.x);
        const float dy = std::abs(hero.position.y - f.position.y);
        if (def.can_jump_attack && dx <= def.attack_dist && dy <= def.attack_dist + def.delta_jump_attack && f.attack_cooldown_ms == 0) {
            f.phase = FishPhase::Lunge;
            f.attack_cooldown_ms = 1000;
            if (def.attack) f.animation.select(*def.attack, true, f.direction > 0, true);
        }
    }
    f.animation.tick();
}

bool fish_warrior_hero_contact(FishWarriorState& f, const EnemyDefinitions& defs, const HeroState& hero,
        CollisionBounds hb, bool& out_defeated, float& out_bounce_vel,
        unsigned& out_bounce_ms, HeroDamage& out_damage, std::string& out_sound) {
    out_defeated = false;
    out_sound.clear();
    if (f.phase == FishPhase::Defeated) return false;
    const auto& def = defs.fish_warrior(f.spawn.variant);
    const auto fb = fish_warrior_bounds(f, defs);
    if (!aabb_overlap(f.position, fb, hero.position, hb)) return false;

    const float hero_bottom = hero.position.y + hb.y + hb.height;
    if (!def.damage_on_contact && hero_bottom < f.position.y + fb.y + fb.height * 0.8f) {
        f.phase = FishPhase::Defeated;
        f.velocity = {0.0f, 5.0f};
        out_defeated = true;
        out_bounce_vel = def.combat.impulse_vel;
        out_bounce_ms = def.combat.impulse_time_ms;
        out_sound = def.sound_stun;
        return true;
    }

    const float center = (hero.position.x + hb.x + hb.width * 0.5f) - (f.position.x + fb.x + fb.width * 0.5f);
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
    const auto& def = defs.bomb_bird(b.spawn.variant);
    b.direction = b.spawn.distance > 0 ? 1 : -1;
    b.position.x = b.direction > 0 ? -40.0f : map_width + 40.0f;
    b.velocity = {static_cast<float>(b.direction) * def.start_accel * 10.0f, 0.0f};
    b.active = true;
    b.phase = BombBirdPhase::Flying;
    b.timer_ms = 0;
    b.carrying_bomb = def.has_bomb;
    b.bob_phase_ms = b.spawn.bob_amp < 0 ? b.spawn.cycle_ms : 0U;
    if (b.carrying_bomb && def.fly_bomb) {
        b.animation.select(*def.fly_bomb, true, b.direction > 0, true);
    } else {
        b.animation.select(def.fly_empty, true, b.direction > 0, true);
    }
}

void reset_bomb_bird(BombBirdState& b, const EnemyDefinitions& defs, float map_width) {
    b.position = b.spawn.position;
    launch_bomb_bird(b, defs, map_width);
}

void tick_bomb_bird(BombBirdState& b, const EnemyDefinitions& defs, const HeroState& hero,
        float map_width, float map_height, std::vector<BulletState>& out_bullets, std::string& out_sound) {
    out_sound.clear();
    const auto& def = defs.bomb_bird(b.spawn.variant);
    if (b.phase == BombBirdPhase::Defeated) {
        b.velocity.x *= 0.98f;
        b.velocity.y += 0.25f;
        b.position.x += b.velocity.x;
        b.position.y += b.velocity.y;
        if (b.position.y > map_height + 200.0f) b.active = false;
        b.animation.tick();
        return;
    }

    b.timer_ms += 10;
    if (!b.active) {
        if (b.spawn.respawn_ms != 0 && b.timer_ms > b.spawn.respawn_ms) {
            launch_bomb_bird(b, defs, map_width);
        }
        return;
    }

    b.position.x += b.velocity.x;
    if (b.spawn.cycle_ms > 0) {
        const float amp = static_cast<float>(std::abs(b.spawn.bob_amp));
        const float angle = (static_cast<float>(b.bob_phase_ms) * 3.1415927f) / static_cast<float>(b.spawn.cycle_ms);
        b.position.y = b.spawn.position.y + std::sin(angle) * amp;
        b.bob_phase_ms = (b.bob_phase_ms + 10U) % (b.spawn.cycle_ms * 2U);
    }

    // 0x43da30: drop bomb when hero is horizontally within 60px and below bird.
    if (b.carrying_bomb && std::abs(hero.position.x - b.position.x) <= 60.0f && hero.position.y >= b.position.y) {
        b.carrying_bomb = false;
        b.animation.select(def.fly_empty, true, b.direction > 0, true);
        const auto bb = bomb_bird_bounds(b, defs);
        BulletState bomb;
        bomb.kind = BulletKind::Bomb;
        bomb.owner_index = b.spawn.original_index;
        bomb.layer = b.spawn.layer;
        bomb.image = defs.bomb_image();
        bomb.position = {b.position.x + bb.x + bb.width * 0.5f, b.position.y + bb.y + bb.height};
        bomb.velocity = {b.velocity.x, b.velocity.y};
        bomb.gravity = 0.3f;
        bomb.damp_x = 0.98f;
        bomb.damp_y = 0.98f;
        bomb.bounds = {-12.0f, -12.0f, 24.0f, 24.0f};
        out_bullets.push_back(std::move(bomb));
        out_sound = def.sound_attack;
    }

    if ((b.direction > 0 && b.position.x > map_width + 120.0f) ||
        (b.direction < 0 && b.position.x < -120.0f)) {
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
    out_sound.clear();
    if (!b.active || b.phase == BombBirdPhase::Defeated) return false;
    const auto& def = defs.bomb_bird(b.spawn.variant);
    const auto bb = bomb_bird_bounds(b, defs);
    if (!aabb_overlap(b.position, bb, hero.position, hb)) return false;

    const float hero_bottom = hero.position.y + hb.y + hb.height;
    if (def.can_stomp && hero_bottom < b.position.y + bb.y + bb.height * 0.8f) {
        b.phase = BombBirdPhase::Defeated;
        b.velocity = {0.0f, 5.0f};
        out_defeated = true;
        out_bounce_vel = def.combat.impulse_vel;
        out_bounce_ms = def.combat.impulse_time_ms;
        out_sound = def.sound_stun;
        return true;
    }

    const float center = (hero.position.x + hb.x + hb.width * 0.5f) - (b.position.x + bb.x + bb.width * 0.5f);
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
