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
               std::size_t layer, std::size_t id, bool mirror_x, float angle_deg,
               const Camera& view, std::vector<SceneActorQuad>& out) {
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
    const std::array<std::array<float, 2>, 4> uv{{{u0, 0.0f}, {u1, 0.0f}, {u1, 1.0f}, {u0, 1.0f}}};
    DrawQuad q;
    q.image = image;
    for (std::size_t i = 0; i < 4; ++i) {
        const double wx = cx + local[i].x * c - local[i].y * s;
        const double wy = cy + local[i].x * s + local[i].y * c;
        const auto p = view.world_to_screen(wx, wy);
        q.vertices[i] = QuadVertex{static_cast<float>(p.x), static_cast<float>(p.y), uv[i][0], uv[i][1]};
    }
    out.push_back({q, layer, id});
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

std::vector<SpikeState> decode_spikes(const ObjectScene& objects) {
    std::vector<SpikeState> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 206) continue;
        SpikeState s;
        s.original_index = i;
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, "Spike");
        s.variant = static_cast<std::uint8_t>(unsigned_tag(inst, 145, 0));
        out.push_back(s);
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
            const float t = static_cast<float>(std::max(0, p.timer_ms)) /
                            static_cast<float>(p.spawn.time_go_ms);
            const float ease = 0.5f * (1.0f - std::cos(kPi * t));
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
            const float t = static_cast<float>(std::max(0, static_cast<int>(p.spawn.time_back_ms) - p.timer_ms)) /
                            static_cast<float>(p.spawn.time_back_ms);
            const float ease = 0.5f * (1.0f - std::cos(kPi * t));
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
        s.watch_dx = static_cast<std::int16_t>(signed_tag(inst, 112, 0));
        s.watch_dy = static_cast<std::int16_t>(signed_tag(inst, 113, 0));
        s.respawnable = unsigned_tag(inst, 117, 0) != 0 || signed_tag(inst, 119, 0) > 0;
        s.respawn_ms = signed_tag(inst, 119, 0);
        s.charge_ms = signed_tag(inst, 120, 0);
        s.shake_ms = signed_tag(inst, 121, 0);
        s.period_ms = signed_tag(inst, 122, 0);
        s.start_delay_ms = signed_tag(inst, 132, 0);
        s.proj_vx = static_cast<float>(signed_tag(inst, 124, 0)) / 100.0f;
        s.proj_vy = static_cast<float>(signed_tag(inst, 125, 0)) / 100.0f;
        s.proj_gx = static_cast<float>(signed_tag(inst, 126, 0)) / 100.0f;
        s.proj_gy = static_cast<float>(signed_tag(inst, 127, 30)) / 100.0f;
        if (s.proj_gy == 0.0f && s.proj_vy == 0.0f) s.proj_gy = 0.3f;
        out.push_back(std::move(s));
    }
    return out;
}

void reset_trap(TrapState& t) {
    t.timer_ms = 0;
    t.phase = (t.spawn.start_delay_ms > 0) ? 0 : 3;
    t.projectile.active = false;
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
    case 0: // Init delay
        if (t.timer_ms > t.spawn.start_delay_ms) {
            t.phase = (t.spawn.charge_ms > 0) ? 2 : 3;
            t.timer_ms = 0;
        }
        break;
    case 1: // Respawn wait
        if (t.timer_ms > t.spawn.respawn_ms) {
            t.phase = (t.spawn.charge_ms > 0) ? 2 : 3;
            t.timer_ms = 0;
            if (!def.charge_sound.empty() && t.spawn.charge_ms > 0) {
                out_sounds.push_back(def.charge_sound);
            }
        }
        break;
    case 2: // Charge
        if (t.timer_ms > t.spawn.charge_ms) {
            t.phase = 3;
            t.timer_ms = 0;
        }
        break;
    case 3: { // Ready (0x449570)
        bool trigger = (t.spawn.period_ms > 0 && t.timer_ms > t.spawn.period_ms);
        if (!trigger && (t.spawn.watch_dx > 0 || t.spawn.watch_dy > 0)) {
            const float cx = t.spawn.position.x + t.spawn.authored_bounds.x + t.spawn.authored_bounds.width * 0.5f;
            const float cy = t.spawn.position.y + t.spawn.authored_bounds.y + t.spawn.authored_bounds.height * 0.5f;
            if (std::abs(hero_center.x - cx) < static_cast<float>(t.spawn.watch_dx) &&
                std::abs(hero_center.y - cy) < static_cast<float>(t.spawn.watch_dy)) {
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
    case 4: // Shake
        if (t.timer_ms >= t.spawn.shake_ms) {
            t.phase = 5;
            t.timer_ms = 0;
            t.projectile.active = true;
            t.projectile.position = {
                t.spawn.position.x + t.spawn.authored_bounds.x + t.spawn.authored_bounds.width * 0.5f,
                t.spawn.position.y + t.spawn.authored_bounds.y + t.spawn.authored_bounds.height * 0.5f,
            };
            t.projectile.velocity = {t.spawn.proj_vx, t.spawn.proj_vy};
            if (!def.start_sound.empty()) out_sounds.push_back(def.start_sound);
            else if (!def.fall_sound.empty()) out_sounds.push_back(def.fall_sound);
        }
        break;
    case 5: // Fired
        if (t.projectile.active) {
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
            } else if (!res.contacts.empty()) {
                t.projectile.active = false;
                if (!def.land_sound.empty()) out_sounds.push_back(def.land_sound);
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
            s.start_delay_ms = unsigned_tag(inst, 53, 0);
            s.watch_dx = static_cast<std::int16_t>(signed_tag(inst, 112, 0));
            s.watch_dy = static_cast<std::int16_t>(signed_tag(inst, 113, 0));
            s.ramp_ms = unsigned_tag(inst, 114, 0);
        }
        out.push_back(std::move(s));
    }
    return out;
}

void reset_rolling_hazard(RollingHazardState& r) {
    r.position = r.spawn.position;
    r.velocity = {0.0f, 0.0f};
    r.angle_degrees = 0.0f;
    r.active = false;
    r.enabled = true;
    r.ramp_timer_ms = 0;
    r.rest_timer_ms = 0;
    r.delay_timer_ms = 0;
}

void tick_rolling_hazard(RollingHazardState& r, const CollisionWorld& world,
                         CollisionVec hero_center, std::vector<std::string>& out_sounds) {
    if (!r.enabled) return;

    if (!r.active) {
        r.velocity.x *= 0.98f;
        r.velocity.y *= 0.98f;
        if (r.spawn.is_stone) {
            r.delay_timer_ms += 10;
            const bool has_watch = (r.spawn.watch_dx != 0 || r.spawn.watch_dy != 0);
            const float cx = r.position.x + r.spawn.authored_bounds.x + r.spawn.authored_bounds.width * 0.5f;
            const float cy = r.position.y + r.spawn.authored_bounds.y + r.spawn.authored_bounds.height * 0.5f;
            const bool in_watch = has_watch &&
                                  (std::abs(hero_center.x - cx) < std::abs(static_cast<float>(r.spawn.watch_dx)) * 10.0f) &&
                                  (hero_center.y >= cy - 100.0f);
            if ((has_watch && in_watch) ||
                (!has_watch && r.delay_timer_ms > static_cast<int>(r.spawn.start_delay_ms))) {
                r.active = true;
                const float dir = (r.spawn.watch_dx < 0) ? -1.0f : 1.0f;
                r.velocity.x = dir * 2.5f;
                out_sounds.emplace_back("STONE_MOVE");
            }
        }
    } else {
        r.ramp_timer_ms += 10;
        const float speed = std::sqrt(r.velocity.x * r.velocity.x + r.velocity.y * r.velocity.y);
        if (speed < 0.001f) {
            r.rest_timer_ms += 10;
            if (r.rest_timer_ms >= 200) {
                r.enabled = false;
                out_sounds.emplace_back(r.spawn.is_stone ? "STONE_DESTROY" : "BAREL_DESTROY");
                return;
            }
        } else {
            r.rest_timer_ms = 0;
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
}

bool rolling_hazard_hits_hero(RollingHazardState& r, CollisionBounds hb, CollisionVec hero_vel,
                              HeroDamage& out_damage, std::vector<std::string>& out_sounds) {
    if (!r.enabled) return false;
    if (!aabb_overlap(r.position, r.spawn.authored_bounds, {0.0f, 0.0f}, hb)) return false;

    if (!r.spawn.is_stone && !r.active) {
        // 0x41d3c0: hero can kick dormant barrel
        const float hcx = hb.x + hb.width * 0.5f;
        const float rcx = r.position.x + r.spawn.authored_bounds.x + r.spawn.authored_bounds.width * 0.5f;
        const float dir = (rcx >= hcx) ? 1.0f : -1.0f;
        r.active = true;
        r.velocity.x = dir * (std::abs(hero_vel.x) + 4.0f);
        r.velocity.y = -2.0f;
        out_sounds.emplace_back("HERO_KICK");
        return false;
    }

    if (r.active) {
        const float hcx = hb.x + hb.width * 0.5f;
        const float rcx = r.position.x + r.spawn.authored_bounds.x + r.spawn.authored_bounds.width * 0.5f;
        const float dir = (hcx >= rcx) ? 1.0f : -1.0f;
        out_damage = {-1.0f, {dir * 8.0f, -8.0f}, static_cast<std::uint16_t>(r.spawn.is_stone ? 1111 : 1112), 0, false};
        r.enabled = false;
        out_sounds.emplace_back(r.spawn.is_stone ? "STONE_DESTROY" : "BAREL_DESTROY");
        return true;
    }
    return false;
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
        s.start_time_ms = signed_tag(inst, 53, 0);
        s.dx = static_cast<std::int16_t>(signed_tag(inst, 54, 0));
        s.dy = static_cast<std::int16_t>(signed_tag(inst, 55, 0));
        s.period_ms = static_cast<std::uint16_t>(std::max<std::uint32_t>(100, unsigned_tag(inst, 159, 5000)));
        out.push_back(s);
    }
    return out;
}

void reset_mine(MineState& m, const HazardDefinitions& defs) {
    // 0x447c20
    m.position = m.spawn.position;
    m.velocity = {0.0f, 0.0f};
    m.timer_ms = m.spawn.start_time_ms;
    m.enabled = true;
    m.animation.select(defs.mine_idle(), true, false, true);
}

void tick_mine(MineState& m, const HazardDefinitions&) {
    if (!m.enabled) return;
    // 0x447c50 + 0x448070
    m.timer_ms += 10;
    const float phase = (2.0f * kPi * static_cast<float>(m.timer_ms)) /
                        static_cast<float>(m.spawn.period_ms);
    const float s = std::sin(phase);
    const float nx = m.spawn.position.x + s * static_cast<float>(m.spawn.dx);
    const float ny = m.spawn.position.y + s * static_cast<float>(m.spawn.dy);
    m.velocity = {nx - m.position.x, ny - m.position.y};
    m.position = {nx, ny};
    m.animation.tick();
}

bool mine_hits_hero(MineState& m, CollisionBounds hb, HeroDamage& out_damage, std::vector<std::string>& out_sounds) {
    if (!m.enabled) return false;
    if (!aabb_overlap(m.position, m.spawn.authored_bounds, {0.0f, 0.0f}, hb)) return false;

    // 0x447cb0 + 0x447d20: radius^2 < 22500.0 (150px), damage -1.0f
    m.enabled = false;
    out_sounds.emplace_back("MINE_EXPLOSION");
    const float mcx = m.position.x + m.spawn.authored_bounds.x + m.spawn.authored_bounds.width * 0.5f;
    const float mcy = m.position.y + m.spawn.authored_bounds.y + m.spawn.authored_bounds.height * 0.5f;
    const float hcx = hb.x + hb.width * 0.5f;
    const float hcy = hb.y + hb.height * 0.5f;
    const float dx = hcx - mcx;
    const float dy = hcy - mcy;
    const float dist = std::sqrt(dx * dx + dy * dy);
    const float vx = (dist > 0.001f) ? (dx / dist) * 8.0f : 0.0f;
    const float vy = (dist > 0.001f) ? (dy / dist) * 8.0f : -8.0f;
    out_damage = {-1.0f, {vx, vy}, 1124, 0, false};
    return true;
}

// --- Quad Emission ---

void append_hazard_quads(const std::vector<PressUnitState>& presses,
                         const std::vector<TrapState>& traps,
                         const std::vector<RollingHazardState>& rolling,
                         const std::vector<MineState>& mines,
                         const Camera& view,
                         std::vector<SceneActorQuad>& out) {
    for (const auto& p : presses) {
        if (!p.spawn.image) continue;
        emit_quad(p.spawn.image,
                  p.position.x + p.spawn.authored_bounds.x,
                  p.position.y + p.spawn.authored_bounds.y,
                  p.spawn.authored_bounds.width,
                  p.spawn.authored_bounds.height,
                  p.spawn.layer, p.spawn.original_index, false, 0.0f, view, out);
    }
    for (const auto& t : traps) {
        if (!t.spawn.image || !t.projectile.active) continue;
        emit_quad(t.spawn.image,
                  t.projectile.position.x + t.projectile.bounds.x,
                  t.projectile.position.y + t.projectile.bounds.y,
                  t.projectile.bounds.width,
                  t.projectile.bounds.height,
                  t.spawn.layer, t.spawn.original_index, false, 0.0f, view, out);
    }
    for (const auto& r : rolling) {
        if (!r.enabled || !r.spawn.image) continue;
        emit_quad(r.spawn.image,
                  r.position.x + r.spawn.authored_bounds.x,
                  r.position.y + r.spawn.authored_bounds.y,
                  r.spawn.authored_bounds.width,
                  r.spawn.authored_bounds.height,
                  r.spawn.layer, r.spawn.original_index, false, r.angle_degrees, view, out);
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
                  m.spawn.layer, m.spawn.original_index, false, 0.0f, view, out);
    }
}

} // namespace ag
