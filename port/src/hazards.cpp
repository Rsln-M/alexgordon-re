#include "alexgordon/hazards.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace ag {
namespace {

constexpr float kPi = 3.14159265358979323846f;

constexpr std::array<const char*, HazardDefinitions::trap_variant_count> kTrapSections = {
    "acid",
    "forest_cone",
    "lava_cone",
    "lava_volcano",
    "icecle",
    "snow_volcano",
    "kaktus",
    "bullet",
};

int ini_int(const IniFile& ini, const std::string& section, const std::string& key, int fallback = 0) {
    const auto v = ini.integer(section, key);
    return v ? *v : fallback;
}

std::string ini_str(const IniFile& ini, const std::string& section, const std::string& key) {
    const auto item = ini.get(section, key);
    return item ? item->bytes : std::string{};
}

int signed_tag(const SceneInstance& inst, std::uint16_t id, int fallback = 0) {
    const auto* t = scene_tag(inst.tags, id);
    if (!t) return fallback;
    const auto u = t->unsigned_value();
    if (t->payload.size() == 1) return static_cast<std::int8_t>(u & 0xFF);
    if (t->payload.size() == 2) return static_cast<std::int16_t>(u & 0xFFFF);
    return static_cast<std::int32_t>(u);
}

std::uint32_t unsigned_tag(const SceneInstance& inst, std::uint16_t id, std::uint32_t fallback = 0) {
    const auto* t = scene_tag(inst.tags, id);
    return t ? t->unsigned_value() : fallback;
}

CollisionBounds require_bounds(const SceneInstance& inst, const char* what) {
    if ((inst.geometry_present & 0x3F) != 0x3F) {
        throw std::runtime_error(std::string(what) + " missing geometry");
    }
    return {inst.geometry[2], inst.geometry[3], inst.geometry[4], inst.geometry[5]};
}

std::shared_ptr<const Image> proto_image(const AssetSource& assets, const ObjectScene& objects,
                                         std::size_t proto_idx, std::uint16_t& out_flags) {
    out_flags = objects.prototype_flags.at(proto_idx);
    const auto& proto = objects.scene.prototypes.at(proto_idx);
    const auto* path_tag = scene_tag(proto.tags, 12);
    if (!path_tag || path_tag->encoding != 9) return nullptr;
    const auto path = path_tag->string_value();
    if (path.empty()) return nullptr;
    return load_map_image(assets, path).image;
}

bool aabb_overlap(CollisionVec pa, CollisionBounds ba, CollisionVec pb, CollisionBounds bb) {
    const float ax0 = pa.x + ba.x, ay0 = pa.y + ba.y;
    const float ax1 = ax0 + ba.width, ay1 = ay0 + ba.height;
    const float bx0 = pb.x + bb.x, by0 = pb.y + bb.y;
    const float bx1 = bx0 + bb.width, by1 = by0 + bb.height;
    return ax0 < bx1 && ax1 > bx0 && ay0 < by1 && ay1 > by0;
}

void emit_quad(const std::shared_ptr<const Image>& image, double x, double y, double w, double h,
               std::size_t layer, std::size_t id, bool mirror_x, bool mirror_y, bool additive,
               float angle_deg, const Camera& view, std::vector<SceneActorQuad>& out) {
    if (!image || w <= 0.0 || h <= 0.0) return;
    const double cx = x + w * 0.5;
    const double cy = y + h * 0.5;
    const double rad = static_cast<double>(angle_deg) * (static_cast<double>(kPi) / 180.0);
    const double c = std::cos(rad);
    const double s = std::sin(rad);
    const std::array<CameraPoint, 4> local{{
        {-w * 0.5, -h * 0.5},
        { w * 0.5, -h * 0.5},
        { w * 0.5,  h * 0.5},
        {-w * 0.5,  h * 0.5},
    }};
    const float u0 = mirror_x ? 1.0f : 0.0f;
    const float u1 = mirror_x ? 0.0f : 1.0f;
    const float v0 = mirror_y ? 1.0f : 0.0f;
    const float v1 = mirror_y ? 0.0f : 1.0f;
    const std::array<std::array<float, 2>, 4> uv{{{u0, v0}, {u1, v0}, {u1, v1}, {u0, v1}}};
    DrawQuad q;
    q.image = image;
    q.additive = additive;
    for (std::size_t i = 0; i < 4; ++i) {
        const double wx = cx + local[i].x * c - local[i].y * s;
        const double wy = cy + local[i].x * s + local[i].y * c;
        const auto p = view.world_to_screen(wx, wy);
        q.vertices[i] = QuadVertex{static_cast<float>(p.x), static_cast<float>(p.y), uv[i][0], uv[i][1]};
    }
    out.push_back({std::move(q), layer, id});
}

} // namespace

HazardDefinitions::HazardDefinitions(const AssetSource& assets) {
    const auto trap_ini = read_ini(assets.read("data/objects/trap/trap.ini"));
    for (std::size_t i = 0; i < trap_variant_count; ++i) {
        const std::string sec = kTrapSections[i];
        trap_variants_[i].shake_sound = ini_str(trap_ini, sec, "shake");
        trap_variants_[i].fall_sound = ini_str(trap_ini, sec, "fall");
        trap_variants_[i].charge_sound = ini_str(trap_ini, sec, "charge");
        trap_variants_[i].land_sound = ini_str(trap_ini, sec, "land");
        trap_variants_[i].start_sound = ini_str(trap_ini, sec, "start");
    }

    const auto mine_ini = read_ini(assets.read("data/objects/mine/mine.ini"));
    mine_idle_.section = "idle";
    mine_idle_.path = ini_str(mine_ini, "idle", "name");
    mine_idle_.frames = std::max(1, ini_int(mine_ini, "idle", "frames", 1));
    mine_idle_.duration_ticks = std::max(1, ini_int(mine_ini, "idle", "time", 100) / 10);
    mine_idle_.sprite_x = static_cast<float>(ini_int(mine_ini, "idle", "sprx", -40));
    mine_idle_.sprite_y = static_cast<float>(ini_int(mine_ini, "idle", "spry", -40));
    mine_idle_.bounds_x = static_cast<float>(ini_int(mine_ini, "idle", "bbx", -40));
    mine_idle_.bounds_y = static_cast<float>(ini_int(mine_ini, "idle", "bby", -40));
    mine_idle_.bounds_width = static_cast<float>(ini_int(mine_ini, "idle", "bbxs", 80));
    mine_idle_.bounds_height = static_cast<float>(ini_int(mine_ini, "idle", "bbys", 80));
    if (!mine_idle_.path.empty()) {
        mine_idle_.image = load_map_image(assets, mine_idle_.path).image;
    }
}

const TrapVariantDef& HazardDefinitions::trap_variant(std::uint8_t variant) const {
    return trap_variants_[variant < trap_variant_count ? variant : 0];
}

// --- cSpike (206) ---

std::vector<SpikeState> decode_spikes(const AssetSource& assets, const ObjectScene& objects) {
    std::vector<SpikeState> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 206) continue;
        const auto& link = objects.links.at(i);
        SpikeState s;
        s.original_index = i;
        s.layer = link.layer.value_or(0);
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, "Spike");
        s.image = proto_image(assets, objects, inst.prototype_index, s.proto_flags);
        s.variant = static_cast<std::uint8_t>(unsigned_tag(inst, 145, 0));
        out.push_back(std::move(s));
    }
    return out;
}

bool spike_hits_hero(const SpikeState& s, CollisionBounds hb, HeroDamage& out_damage) {
    // 0x448db0: damage -1.0f; variant 1 has vx=0, variants 0/2 push away from center.
    if (!aabb_overlap(s.position, s.authored_bounds, {0.0f, 0.0f}, hb)) return false;
    const float scx = s.position.x + s.authored_bounds.x + s.authored_bounds.width * 0.5f;
    const float scy = s.position.y + s.authored_bounds.y + s.authored_bounds.height * 0.5f;
    const float hcx = hb.x + hb.width * 0.5f;
    const float hbottom = hb.y + hb.height;
    float vx = 0.0f;
    float vy = -10.0f;
    if (s.variant != 1) {
        vx = (hcx >= scx) ? 10.0f : -10.0f;
        vy = (hbottom <= scy) ? -10.0f : 10.0f;
    }
    out_damage = {-1.0f, {vx, vy}, 206, 0, false};
    return true;
}

// --- cPressUnit (1110) ---

std::vector<PressUnitSpawn> decode_press_units(const AssetSource& assets, const ObjectScene& objects) {
    std::vector<PressUnitSpawn> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 1110) continue;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("PressUnit missing layer");
        PressUnitSpawn s;
        s.original_index = i;
        s.layer = *link.layer;
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, "PressUnit");
        s.image = proto_image(assets, objects, inst.prototype_index, s.proto_flags);
        s.dx = static_cast<std::int16_t>(signed_tag(inst, 104, 0));
        s.dy = static_cast<std::int16_t>(signed_tag(inst, 105, 0));
        s.time_go_ms = static_cast<std::uint16_t>(unsigned_tag(inst, 106, 500));
        s.time_back_ms = static_cast<std::uint16_t>(unsigned_tag(inst, 107, 2000));
        s.time_wait_down_ms = static_cast<std::uint16_t>(unsigned_tag(inst, 108, 0));
        s.time_wait_up_ms = static_cast<std::uint16_t>(unsigned_tag(inst, 109, 0));
        s.delay_ms = static_cast<std::uint16_t>(unsigned_tag(inst, 110, 0));
        s.start_phase = static_cast<std::uint8_t>(unsigned_tag(inst, 111, 0) & 3U);
        out.push_back(std::move(s));
    }
    return out;
}

void reset_press_unit(PressUnitState& p) {
    // 0x4483d0
    p.position = p.spawn.position;
    p.velocity = {0.0f, 0.0f};
    p.phase = p.spawn.start_phase;
    p.timer_ms = (p.phase == 0 || p.phase == 2) ? -static_cast<int>(p.spawn.delay_ms) : 0;
}

void tick_press_unit(PressUnitState& p, std::vector<std::string>& out_sounds) {
    // 0x448450 + 0x448720
    const CollisionVec prev = p.position;
    switch (p.phase) {
    case 0:
        if (p.timer_ms > static_cast<int>(p.spawn.time_wait_up_ms)) {
            p.phase = 1;
            p.timer_ms = 0;
            out_sounds.emplace_back("PRESS_START");
        }
        break;
    case 1:
        if (p.timer_ms > static_cast<int>(p.spawn.time_go_ms)) {
            p.phase = 2;
            p.timer_ms = 0;
            p.position = {p.spawn.position.x + static_cast<float>(p.spawn.dx),
                          p.spawn.position.y + static_cast<float>(p.spawn.dy)};
            out_sounds.emplace_back("PRESS_STOP");
        } else if (p.spawn.time_go_ms > 0) {
            // 0x448720: ease = 1.0 - cos(t * pi * 0.5) (0x60d218, 0x60d108, 0x5fb0a8)
            const float t = static_cast<float>(std::max(0, p.timer_ms)) /
                            static_cast<float>(p.spawn.time_go_ms);
            const float ease = 1.0f - std::cos(static_cast<float>(static_cast<double>(t) * 3.1415927410125732 * 0.5));
            p.position.x = p.spawn.position.x + ease * static_cast<float>(p.spawn.dx);
            p.position.y = p.spawn.position.y + ease * static_cast<float>(p.spawn.dy);
        }
        break;
    case 2:
        if (p.timer_ms > static_cast<int>(p.spawn.time_wait_down_ms)) {
            p.phase = 3;
            p.timer_ms = 0;
            out_sounds.emplace_back("PRESS_BACK");
        }
        break;
    case 3:
        if (p.timer_ms > static_cast<int>(p.spawn.time_back_ms)) {
            p.phase = 0;
            p.timer_ms = 0;
            p.position = p.spawn.position;
        } else if (p.spawn.time_back_ms > 0) {
            // 0x448720: ease = 1.0 - cos(t * pi * 0.5)
            const float t = static_cast<float>(std::max(0, static_cast<int>(p.spawn.time_back_ms) - p.timer_ms)) /
                            static_cast<float>(p.spawn.time_back_ms);
            const float ease = 1.0f - std::cos(static_cast<float>(static_cast<double>(t) * 3.1415927410125732 * 0.5));
            p.position.x = p.spawn.position.x + ease * static_cast<float>(p.spawn.dx);
            p.position.y = p.spawn.position.y + ease * static_cast<float>(p.spawn.dy);
        }
        break;
    }
    p.velocity = {p.position.x - prev.x, p.position.y - prev.y};
    p.timer_ms += 10;
}

CollisionBounds press_unit_bounds(const PressUnitState& p) {
    return {p.position.x + p.spawn.authored_bounds.x,
            p.position.y + p.spawn.authored_bounds.y,
            p.spawn.authored_bounds.width,
            p.spawn.authored_bounds.height};
}

// --- cTrap (1113) ---

std::vector<TrapSpawn> decode_traps(const AssetSource& assets, const ObjectScene& objects) {
    std::vector<TrapSpawn> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 1113) continue;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("Trap missing layer");
        TrapSpawn s;
        s.original_index = i;
        s.layer = *link.layer;
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, "Trap");
        s.image = proto_image(assets, objects, inst.prototype_index, s.proto_flags);
        const int v = signed_tag(inst, 145, 0);
        s.variant = (v >= 0 && v < static_cast<int>(HazardDefinitions::trap_variant_count))
                        ? static_cast<std::uint8_t>(v)
                        : 0;
        // Binary-verified cTrap::ReadTag (0x449f40, recon/m1_trap_readtag.json):
        s.watch_dx = static_cast<std::int16_t>(signed_tag(inst, 128, 0));
        s.watch_dy = static_cast<std::int16_t>(signed_tag(inst, 129, 0));
        s.shake_dx = static_cast<std::int16_t>(signed_tag(inst, 126, 0));
        s.shake_dy = static_cast<std::int16_t>(signed_tag(inst, 127, 0));
        s.respawn_ms = signed_tag(inst, 120, 0);
        s.charge_ms = signed_tag(inst, 121, 0);
        s.shake_ms = signed_tag(inst, 123, 0);
        s.period_ms = signed_tag(inst, 119, 0);
        s.bullet_lifetime_ms = signed_tag(inst, 122, 0);
        s.start_delay_ms = signed_tag(inst, 132, 0);
        s.ammo_count = static_cast<std::uint16_t>(unsigned_tag(inst, 131, 0));
        s.proj_vx = static_cast<float>(signed_tag(inst, 124, 0)) / 100.0f;
        s.proj_vy = static_cast<float>(signed_tag(inst, 125, 0)) / 100.0f;
        s.proj_gx = static_cast<float>(signed_tag(inst, 112, 0)) / 100.0f;
        s.proj_gy = static_cast<float>(signed_tag(inst, 113, 0)) / 100.0f;
        if (s.proj_gx == 0.0f && s.proj_gy == 0.0f && s.proj_vx == 0.0f && s.proj_vy == 0.0f) {
            s.proj_gy = 0.3f;
        }
        s.wait_for_bullet = unsigned_tag(inst, 130, 1) != 0;
        s.respawnable = (s.respawn_ms > 0) || !s.wait_for_bullet;
        out.push_back(std::move(s));
    }
    return out;
}

void reset_trap(TrapState& t) {
    // 0x449220 + 0x449310: trap spawns its ready projectile immediately at center on PostLoad/Reset.
    t.timer_ms = 0;
    t.phase = (t.spawn.start_delay_ms > 0) ? 0 : 3;
    t.visual_scale = (t.phase == 3) ? 1.0f : 0.0f;
    t.shake_offset = {0.0f, 0.0f};
    t.projectile.active = false;
    t.projectile.age_ms = 0;
    t.projectile.position = {
        t.spawn.position.x + t.spawn.authored_bounds.x + t.spawn.authored_bounds.width * 0.5f,
        t.spawn.position.y + t.spawn.authored_bounds.y + t.spawn.authored_bounds.height * 0.5f,
    };
    t.projectile.velocity = {0.0f, 0.0f};
    t.projectile.bounds = {
        -t.spawn.authored_bounds.width * 0.5f,
        -t.spawn.authored_bounds.height * 0.5f,
        t.spawn.authored_bounds.width,
        t.spawn.authored_bounds.height,
    };
}

void tick_trap(TrapState& t, const HazardDefinitions& defs, const CollisionWorld& world,
               CollisionVec hero_center, bool& out_hit_hero, HeroDamage& out_damage,
               CollisionBounds hero_bounds, std::vector<std::string>& out_sounds) {
    out_hit_hero = false;
    const auto& def = defs.trap_variant(t.spawn.variant);
    t.timer_ms += 10;

    switch (t.phase) {
    case 0: // Init delay (0x449680 case 0)
        t.visual_scale = 0.0f;
        t.shake_offset = {0.0f, 0.0f};
        if (t.timer_ms > t.spawn.start_delay_ms) {
            t.phase = (t.spawn.charge_ms > 0) ? 2 : 3;
            t.timer_ms = 0;
            t.visual_scale = (t.phase == 3) ? 1.0f : 0.0f;
        }
        break;
    case 1: // Respawn wait (0x449680 case 1)
        t.visual_scale = 0.0f;
        t.shake_offset = {0.0f, 0.0f};
        if (t.timer_ms > t.spawn.respawn_ms) {
            t.phase = (t.spawn.charge_ms > 0) ? 2 : 3;
            t.timer_ms = 0;
            t.visual_scale = (t.phase == 3) ? 1.0f : 0.0f;
            if (!def.charge_sound.empty() && t.spawn.charge_ms > 0) {
                out_sounds.push_back(def.charge_sound);
            }
        }
        break;
    case 2: // Charge (0x449680 case 2: scales projectile 0 -> 1)
        t.shake_offset = {0.0f, 0.0f};
        if (t.timer_ms > t.spawn.charge_ms) {
            t.phase = 3;
            t.timer_ms = 0;
            t.visual_scale = 1.0f;
        } else if (t.spawn.charge_ms > 0) {
            t.visual_scale = std::clamp(static_cast<float>(t.timer_ms) / static_cast<float>(t.spawn.charge_ms), 0.0f, 1.0f);
        } else {
            t.visual_scale = 1.0f;
        }
        break;
    case 3: { // Ready (0x449570)
        t.visual_scale = 1.0f;
        t.shake_offset = {0.0f, 0.0f};
        bool trigger = (t.spawn.period_ms > 0 && t.timer_ms > t.spawn.period_ms);
        if (!trigger && (t.spawn.watch_dx > 0 || t.spawn.watch_dy > 0)) {
            const float cx = t.spawn.position.x + t.spawn.authored_bounds.x + t.spawn.authored_bounds.width * 0.5f;
            const float cy = t.spawn.position.y + t.spawn.authored_bounds.y + t.spawn.authored_bounds.height * 0.5f;
            const bool in_x = (t.spawn.watch_dx <= 0) || (std::abs(hero_center.x - cx) < static_cast<float>(t.spawn.watch_dx));
            const bool in_y = (t.spawn.watch_dy <= 0) || (std::abs(hero_center.y - cy) < static_cast<float>(t.spawn.watch_dy));
            if (in_x && in_y) {
                trigger = true;
            }
        }
        if (trigger) {
            if (t.spawn.shake_ms > 0) {
                t.phase = 4;
                t.timer_ms = 0;
                if (!def.shake_sound.empty()) out_sounds.push_back(def.shake_sound);
            } else {
                t.phase = 5;
                t.timer_ms = 0;
                t.projectile.active = true;
                t.projectile.age_ms = 0;
                t.projectile.position = {
                    t.spawn.position.x + t.spawn.authored_bounds.x + t.spawn.authored_bounds.width * 0.5f,
                    t.spawn.position.y + t.spawn.authored_bounds.y + t.spawn.authored_bounds.height * 0.5f,
                };
                t.projectile.velocity = {t.spawn.proj_vx, t.spawn.proj_vy};
                if (!def.start_sound.empty()) out_sounds.push_back(def.start_sound);
                else if (!def.fall_sound.empty()) out_sounds.push_back(def.fall_sound);
            }
        }
        break;
    }
    case 4: // Shake (0x449680 case 4)
        t.visual_scale = 1.0f;
        if (t.timer_ms >= t.spawn.shake_ms) {
            t.phase = 5;
            t.timer_ms = 0;
            t.shake_offset = {0.0f, 0.0f};
            t.projectile.active = true;
            t.projectile.age_ms = 0;
            t.projectile.position = {
                t.spawn.position.x + t.spawn.authored_bounds.x + t.spawn.authored_bounds.width * 0.5f,
                t.spawn.position.y + t.spawn.authored_bounds.y + t.spawn.authored_bounds.height * 0.5f,
            };
            t.projectile.velocity = {t.spawn.proj_vx, t.spawn.proj_vy};
            if (!def.start_sound.empty()) out_sounds.push_back(def.start_sound);
            else if (!def.fall_sound.empty()) out_sounds.push_back(def.fall_sound);
        } else {
            // Deterministic shake jitter bounded by ±shake_dx / ±shake_dy (0x449680: FUN_0040b810).
            const int step = t.timer_ms / 10;
            const float sx = (step & 1) ? 1.0f : -1.0f;
            const float sy = ((step >> 1) & 1) ? 1.0f : -1.0f;
            t.shake_offset = {sx * static_cast<float>(t.spawn.shake_dx),
                              sy * static_cast<float>(t.spawn.shake_dy)};
        }
        break;
    case 5: // Fired
        if (t.projectile.active) {
            t.projectile.age_ms += 10;
            t.projectile.velocity.x += t.spawn.proj_gx;
            t.projectile.velocity.y += t.spawn.proj_gy;
            const auto res = world.solve(t.projectile.position, t.projectile.velocity, t.projectile.bounds, 0x60, 0.0f, 0.0f, 1.0);
            t.projectile.position.x = res.position.x + res.velocity.x;
            t.projectile.position.y = res.position.y + res.velocity.y;
            t.projectile.velocity = res.velocity;

            if (aabb_overlap(t.projectile.position, t.projectile.bounds, {0.0f, 0.0f}, hero_bounds)) {
                out_hit_hero = true;
                out_damage = {-1.0f, {t.projectile.velocity.x >= 0 ? 6.0f : -6.0f, -6.0f}, 1113, 0, false};
                t.projectile.active = false;
                if (!def.land_sound.empty()) out_sounds.push_back(def.land_sound);
            } else if (!res.contacts.empty() ||
                       (t.spawn.bullet_lifetime_ms > 0 && t.projectile.age_ms >= t.spawn.bullet_lifetime_ms)) {
                t.projectile.active = false;
                if (!def.land_sound.empty() && !res.contacts.empty()) out_sounds.push_back(def.land_sound);
            }

            if (!t.projectile.active) {
                if (t.spawn.respawnable && t.spawn.respawn_ms > 0) {
                    t.phase = 1;
                    t.timer_ms = 0;
                } else {
                    t.phase = 6;
                }
            }
        }
        break;
    default:
        break;
    }
}

// --- cLoseTrigger (1126) ---

std::vector<LoseTriggerState> decode_lose_triggers(const ObjectScene& objects) {
    std::vector<LoseTriggerState> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 1126) continue;
        LoseTriggerState l;
        l.original_index = i;
        l.position = {inst.geometry[0], inst.geometry[1]};
        l.authored_bounds = require_bounds(inst, "LoseTrigger");
        out.push_back(l);
    }
    return out;
}

bool lose_trigger_hits_hero(const LoseTriggerState& l, CollisionBounds hb) {
    return aabb_overlap(l.position, l.authored_bounds, {0.0f, 0.0f}, hb);
}

// --- cRollingBarell (1112) & cRollingStone (1111) ---

std::vector<RollingHazardSpawn> decode_rolling_hazards(const AssetSource& assets, const ObjectScene& objects) {
    std::vector<RollingHazardSpawn> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 1111 && inst.type != 1112) continue;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("RollingHazard missing layer");
        RollingHazardSpawn s;
        s.original_index = i;
        s.layer = *link.layer;
        s.is_stone = (inst.type == 1111);
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, s.is_stone ? "RollingStone" : "RollingBarell");
        s.image = proto_image(assets, objects, inst.prototype_index, s.proto_flags);
        s.variant = static_cast<std::uint8_t>(unsigned_tag(inst, 145, 0));
        if (s.is_stone) {
            // 0x477f10: tag 53 = start_delay_ms (+0x364), tag 112 = launch_vx_raw (+0x360),
            // tag 113 = launch_vy_raw (+0x362), tag 114 = ramp_ms (+0x36c).
            s.start_delay_ms = unsigned_tag(inst, 53, 0);
            s.launch_vx_raw = static_cast<std::int16_t>(signed_tag(inst, 112, 0));
            s.launch_vy_raw = static_cast<std::int16_t>(signed_tag(inst, 113, 0));
            s.ramp_ms = unsigned_tag(inst, 114, 0);
        }
        out.push_back(std::move(s));
    }
    return out;
}

void reset_rolling_hazard(RollingHazardState& r) {
    r.position = r.spawn.position;
    r.velocity = {0.0f, 0.0f};
    r.ramp_accel = {0.0f, 0.0f};
    r.angle_degrees = 0.0f;
    r.active = false;
    r.enabled = true;
    r.active_ramp_ms = 0;
    r.ramp_timer_ms = 0;
    r.rest_timer_ms = 0;
    r.delay_timer_ms = 0;
}

void tick_rolling_hazard(RollingHazardState& r, const CollisionWorld& world,
                         CollisionVec /*hero_center*/, std::vector<std::string>& out_sounds) {
    if (!r.enabled) return;

    // 0x475bb0: cRollingItem::Update
    const float speed = std::sqrt(r.velocity.x * r.velocity.x + r.velocity.y * r.velocity.y);
    if (!r.active) {
        r.velocity.x *= 0.98f;
        r.velocity.y *= 0.98f;
        if (speed > 5.0f) {
            // 0x476030: activate when pushed/falling fast
            r.active = true;
            r.active_ramp_ms = 0;
            r.ramp_timer_ms = 0;
            r.ramp_accel = {0.0f, 0.0f};
        }
    } else {
        if (r.ramp_timer_ms < r.active_ramp_ms && r.active_ramp_ms > 0) {
            const float f = static_cast<float>(r.ramp_timer_ms) / static_cast<float>(r.active_ramp_ms);
            r.velocity.x += f * r.ramp_accel.x;
            r.velocity.y += f * r.ramp_accel.y;
        }
        r.ramp_timer_ms += 10;
        if (speed < 0.001f) {
            if (r.rest_timer_ms > 199) {
                r.enabled = false;
                out_sounds.emplace_back(r.spawn.is_stone ? "STONE_DESTROY" : "BAREL_DESTROY");
                return;
            }
            r.rest_timer_ms += 10;
        }
    }

    // 0x475bb0: rotation & gravity 0.3f
    if (std::abs(r.velocity.x) >= 15.0f) {
        r.angle_degrees -= (r.velocity.x > 0.0f ? 1.0f : -1.0f) * 40.0f;
    } else {
        r.angle_degrees -= (r.velocity.x * 40.0f) / 15.0f;
    }
    r.velocity.y += 0.3f;

    const auto res = world.solve(r.position, r.velocity, r.spawn.authored_bounds, 0x60, 0.2f, 0.02f, 1.0);
    r.position.x = res.position.x + res.velocity.x;
    r.position.y = res.position.y + res.velocity.y;
    r.velocity = res.velocity;

    // 0x477e80: cRollingStone::Update timer launch (does not check hero proximity).
    if (r.spawn.is_stone) {
        r.delay_timer_ms += 10;
        if ((r.spawn.launch_vx_raw != 0 || r.spawn.launch_vy_raw != 0) &&
            r.delay_timer_ms > r.spawn.start_delay_ms && !r.active) {
            const float ax = static_cast<float>(r.spawn.launch_vx_raw) / 100.0f;
            const float ay = static_cast<float>(r.spawn.launch_vy_raw) / 100.0f;
            r.active = true;
            r.ramp_timer_ms = 0;
            r.active_ramp_ms = r.spawn.ramp_ms;
            if (r.active_ramp_ms == 0) {
                r.velocity.x += ax;
                r.velocity.y += ay;
                r.ramp_accel = {0.0f, 0.0f};
            } else {
                r.ramp_accel = {ax, ay};
            }
            out_sounds.emplace_back("STONE_MOVE");
        }
    }
}

bool rolling_hazard_hits_hero(RollingHazardState& r, CollisionBounds hb, CollisionVec /*hero_vel*/,
                              HeroDamage& out_damage, std::vector<std::string>& out_sounds) {
    if (!r.enabled) return false;
    if (!aabb_overlap(r.position, r.spawn.authored_bounds, {0.0f, 0.0f}, hb)) return false;

    if (!r.spawn.is_stone) {
        // 0x475f10: hero kicks dormant barrel (ramp_ms = 300, ramp_accel = ±0.2f).
        // 0x477c80: active cRollingBarell only damages enemies (+0x6c == 4), NOT hero.
        if (!r.active) {
            const float hcx = hb.x + hb.width * 0.5f;
            const float rcx = r.position.x + r.spawn.authored_bounds.x + r.spawn.authored_bounds.width * 0.5f;
            const float dx = hcx - rcx;
            if (dx > 1.0f || dx < -1.0f) {
                r.active = true;
                r.active_ramp_ms = 300;
                r.ramp_timer_ms = 0;
                r.ramp_accel = {(dx > 1.0f) ? -0.2f : 0.2f, 0.0f};
                out_sounds.emplace_back("HERO_KICK");
            }
        }
        return false;
    }

    // 0x477cd0: active cRollingStone damages hero (-1.0f) and destroys itself.
    if (r.active) {
        const float hcx = hb.x + hb.width * 0.5f;
        const float rcx = r.position.x + r.spawn.authored_bounds.x + r.spawn.authored_bounds.width * 0.5f;
        const float dir = (hcx >= rcx) ? 1.0f : -1.0f;
        out_damage = {-1.0f, {dir * 8.0f, -8.0f}, 1111, 0, false};
        r.enabled = false;
        out_sounds.emplace_back("STONE_DESTROY");
        return true;
    }
    return false;
}

bool rolling_hazard_hits_enemy(const RollingHazardState& r, CollisionBounds enemy_bounds) {
    if (!r.enabled || !r.active) return false;
    if (!aabb_overlap(r.position, r.spawn.authored_bounds, {0.0f, 0.0f}, enemy_bounds)) return false;
    if (!r.spawn.is_stone) {
        // 0x477c80: cRollingBarell damages any overlapping enemy when active.
        return true;
    }
    // 0x477cd0 + 0x4760c0: cRollingStone damages enemy when velocity points toward enemy center.
    const float ecx = enemy_bounds.x + enemy_bounds.width * 0.5f;
    const float ecy = enemy_bounds.y + enemy_bounds.height * 0.5f;
    const float dot = r.velocity.x * (ecx - r.position.x) + r.velocity.y * (ecy - r.position.y);
    return dot > 0.0f;
}

// --- cMine (1124) ---

std::vector<MineSpawn> decode_mines(const ObjectScene& objects) {
    std::vector<MineSpawn> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 1124) continue;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("Mine missing layer");
        MineSpawn s;
        s.original_index = i;
        s.layer = *link.layer;
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, "Mine");
        // 0x447e80: tag 53 = start_time_ms (+0x220), tag 54 = dx (+0x218), tag 55 = dy (+0x21a),
        // tag 158 = period_x_ms (+0x21c), tag 159 = period_y_ms (+0x21e).
        s.start_time_ms = signed_tag(inst, 53, 0);
        s.dx = static_cast<std::int16_t>(signed_tag(inst, 54, 0));
        s.dy = static_cast<std::int16_t>(signed_tag(inst, 55, 0));
        s.period_x_ms = static_cast<std::int16_t>(signed_tag(inst, 158, 0));
        s.period_y_ms = static_cast<std::int16_t>(signed_tag(inst, 159, 0));
        out.push_back(s);
    }
    return out;
}

void reset_mine(MineState& m, const HazardDefinitions& defs) {
    // 0x447c20
    m.position = m.spawn.position;
    m.velocity = {0.0f, 0.0f};
    m.timer_ms = static_cast<std::uint32_t>(m.spawn.start_time_ms);
    m.enabled = true;
    m.animation.select(defs.mine_idle(), true, false, true);
}

void tick_mine(MineState& m, const HazardDefinitions&) {
    if (!m.enabled) return;
    // 0x447c50 + 0x448070: X = x0 + dx * cos(timer * pi / period_x), Y = y0 + dy * sin(timer * pi / period_y)
    m.timer_ms += 10U;
    float nx = m.spawn.position.x;
    float ny = m.spawn.position.y;
    if (m.spawn.period_x_ms != 0) {
        const float ang_x = static_cast<float>(
            (static_cast<double>(m.timer_ms) * 3.1415927410125732) / static_cast<double>(m.spawn.period_x_ms));
        nx += static_cast<float>(m.spawn.dx) * std::cos(ang_x);
    }
    if (m.spawn.period_y_ms != 0) {
        const float ang_y = static_cast<float>(
            (static_cast<double>(m.timer_ms) * 3.1415927410125732) / static_cast<double>(m.spawn.period_y_ms));
        ny += static_cast<float>(m.spawn.dy) * std::sin(ang_y);
    }
    m.velocity = {nx - m.position.x, ny - m.position.y};
    m.position = {nx, ny};
    m.animation.tick();
}

bool mine_hits_target(const MineState& m, CollisionBounds target_bounds) {
    return m.enabled && aabb_overlap(m.position, m.spawn.authored_bounds, {0.0f, 0.0f}, target_bounds);
}

void detonate_mine(MineState& m, std::vector<std::string>& out_sounds) {
    m.enabled = false;
    out_sounds.emplace_back("MINE_EXPLOSION");
}

bool mine_blast_hits(CollisionVec mine_center, CollisionBounds target_bounds, CollisionVec& out_impulse) {
    // 0x447d20: dist_sq < 22500.0 (150px radius)
    const float tcx = target_bounds.x + target_bounds.width * 0.5f;
    const float tcy = target_bounds.y + target_bounds.height * 0.5f;
    const float dx = tcx - mine_center.x;
    const float dy = tcy - mine_center.y;
    const float dist_sq = dx * dx + dy * dy;
    if (dist_sq >= 22500.0f) return false;
    const float dist = std::sqrt(dist_sq);
    if (dist > 0.001f) {
        const float k = std::min(12.0f, ((22500.0f - dist_sq) * 5.0f) / (dist * dist_sq));
        out_impulse = {k * dx, k * dy};
    } else {
        out_impulse = {0.0f, -8.0f};
    }
    return true;
}

bool mine_hits_hero(MineState& m, CollisionBounds hb, HeroDamage& out_damage, std::vector<std::string>& out_sounds) {
    if (!mine_hits_target(m, hb)) return false;
    detonate_mine(m, out_sounds);
    const CollisionVec mc{
        m.position.x + m.spawn.authored_bounds.x + m.spawn.authored_bounds.width * 0.5f,
        m.position.y + m.spawn.authored_bounds.y + m.spawn.authored_bounds.height * 0.5f,
    };
    CollisionVec imp{0.0f, -8.0f};
    mine_blast_hits(mc, hb, imp);
    out_damage = {-1.0f, imp, 1124, 0, false};
    return true;
}

// --- Quad Emission ---

void append_hazard_quads(const std::vector<SpikeState>& spikes,
                         const std::vector<PressUnitState>& presses,
                         const std::vector<TrapState>& traps,
                         const std::vector<RollingHazardState>& rolling,
                         const std::vector<MineState>& mines,
                         const Camera& view,
                         std::vector<SceneActorQuad>& out) {
    for (const auto& s : spikes) {
        if (!s.image) continue;
        emit_quad(s.image,
                  s.position.x + s.authored_bounds.x,
                  s.position.y + s.authored_bounds.y,
                  s.authored_bounds.width,
                  s.authored_bounds.height,
                  s.layer, s.original_index,
                  (s.proto_flags & 0x80U) != 0, (s.proto_flags & 0x100U) != 0,
                  (s.proto_flags & 0x10U) != 0, 0.0f, view, out);
    }
    for (const auto& p : presses) {
        if (!p.spawn.image) continue;
        emit_quad(p.spawn.image,
                  p.position.x + p.spawn.authored_bounds.x,
                  p.position.y + p.spawn.authored_bounds.y,
                  p.spawn.authored_bounds.width,
                  p.spawn.authored_bounds.height,
                  p.spawn.layer, p.spawn.original_index,
                  (p.spawn.proto_flags & 0x80U) != 0, (p.spawn.proto_flags & 0x100U) != 0,
                  (p.spawn.proto_flags & 0x10U) != 0, 0.0f, view, out);
    }
    for (const auto& t : traps) {
        if (!t.spawn.image) continue;
        const bool mx = (t.spawn.proto_flags & 0x80U) != 0;
        const bool my = (t.spawn.proto_flags & 0x100U) != 0;
        const bool add = (t.spawn.proto_flags & 0x10U) != 0;
        if (t.phase == 5 && t.projectile.active) {
            emit_quad(t.spawn.image,
                      t.projectile.position.x + t.projectile.bounds.x,
                      t.projectile.position.y + t.projectile.bounds.y,
                      t.projectile.bounds.width,
                      t.projectile.bounds.height,
                      t.spawn.layer, t.spawn.original_index, mx, my, add, 0.0f, view, out);
        } else if ((t.phase == 2 && t.visual_scale > 0.01f) || t.phase == 3 || t.phase == 4) {
            // 0x449220 + 0x449310 + 0x449680: armed projectile is visible at center during Charge/Ready/Shake.
            const double sc = (t.phase == 2) ? static_cast<double>(t.visual_scale) : 1.0;
            const double w = static_cast<double>(t.spawn.authored_bounds.width) * sc;
            const double h = static_cast<double>(t.spawn.authored_bounds.height) * sc;
            const double cx = static_cast<double>(t.spawn.position.x + t.spawn.authored_bounds.x) +
                              static_cast<double>(t.spawn.authored_bounds.width) * 0.5 +
                              static_cast<double>(t.shake_offset.x);
            const double cy = static_cast<double>(t.spawn.position.y + t.spawn.authored_bounds.y) +
                              static_cast<double>(t.spawn.authored_bounds.height) * 0.5 +
                              static_cast<double>(t.shake_offset.y);
            emit_quad(t.spawn.image, cx - w * 0.5, cy - h * 0.5, w, h,
                      t.spawn.layer, t.spawn.original_index, mx, my, add, 0.0f, view, out);
        }
    }
    for (const auto& r : rolling) {
        if (!r.enabled || !r.spawn.image) continue;
        emit_quad(r.spawn.image,
                  r.position.x + r.spawn.authored_bounds.x,
                  r.position.y + r.spawn.authored_bounds.y,
                  r.spawn.authored_bounds.width,
                  r.spawn.authored_bounds.height,
                  r.spawn.layer, r.spawn.original_index,
                  (r.spawn.proto_flags & 0x80U) != 0, (r.spawn.proto_flags & 0x100U) != 0,
                  (r.spawn.proto_flags & 0x10U) != 0, r.angle_degrees, view, out);
    }
    for (const auto& m : mines) {
        if (!m.enabled) continue;
        const auto& clip = m.animation.clip();
        if (!clip.image) continue;
        const double fw = static_cast<double>(clip.image->width) / static_cast<double>(std::max(1, clip.frames));
        const double fh = static_cast<double>(clip.image->height);
        emit_quad(clip.image,
                  m.position.x + clip.sprite_x,
                  m.position.y + clip.sprite_y,
                  fw, fh,
                  m.spawn.layer, m.spawn.original_index, false, false, false, 0.0f, view, out);
    }
}

} // namespace ag
