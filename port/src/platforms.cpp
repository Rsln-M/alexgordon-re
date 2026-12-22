#include "alexgordon/platforms.hpp"
#include "alexgordon/level_scene.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>

namespace ag {
namespace {

// Variant INI mapping from 0x470a20 (recon/b8c1_evidence_08.json):
// 0..14 -> j_ground .. j_desert_rotate -> data/objects/jumpad/*.ini.
constexpr std::array<const char*, JumpadDefinitions::variant_count> kJumpadIniFiles = {
    "data/objects/jumpad/island_ground.ini",
    "data/objects/jumpad/lava_ground.ini",
    "data/objects/jumpad/lava_air.ini",
    "data/objects/jumpad/explode.ini",
    "data/objects/jumpad/forest_ground.ini",
    "data/objects/jumpad/forest_air.ini",
    "data/objects/jumpad/forest_explode.ini",
    "data/objects/jumpad/ice_explode.ini",
    "data/objects/jumpad/ice_ground.ini",
    "data/objects/jumpad/ice_air.ini",
    "data/objects/jumpad/ice_sphere.ini",
    "data/objects/jumpad/desert_explode.ini",
    "data/objects/jumpad/desert_ground.ini",
    "data/objects/jumpad/desert_sphere.ini",
    "data/objects/jumpad/desert_rotate.ini",
};

int ini_int(const IniFile& ini, const std::string& section, const std::string& key, int fallback = 0) {
    const auto v = ini.integer(section, key);
    return v ? *v : fallback;
}

float ini_float(const IniFile& ini, const std::string& section, const std::string& key, float fallback = 0.0f) {
    const auto item = ini.get(section, key);
    if (!item || item->bytes.empty()) return fallback;
    const auto val = finite_decimal(item->bytes);
    return val ? *val : fallback;
}

std::string ini_str(const IniFile& ini, const std::string& section, const std::string& key) {
    const auto item = ini.get(section, key);
    return item ? item->bytes : std::string{};
}

HeroAnimationClip load_jumpad_clip(const AssetSource& assets, const IniFile& ini, const std::string& section) {
    HeroAnimationClip clip;
    clip.section = section;
    clip.path = ini_str(ini, section, "name");
    clip.frames = std::max(1, ini_int(ini, section, "frames", 1));
    const int time_ms = std::max(10, ini_int(ini, section, "time", 100));
    clip.duration_ticks = std::max(1, time_ms / 10);
    if (!clip.path.empty()) {
        clip.image = load_map_image(assets, clip.path).image;
    }
    return clip;
}

std::int32_t signed_tag(const SceneInstance& inst, std::uint16_t id, std::int32_t fallback = 0) {
    const auto* t = scene_tag(inst.tags, id);
    if (!t) return fallback;
    const std::uint32_t raw = t->unsigned_value();
    if (t->payload.size() == 1) return static_cast<std::int8_t>(raw & 0xFFu);
    if (t->payload.size() == 2) return static_cast<std::int16_t>(raw & 0xFFFFu);
    return static_cast<std::int32_t>(raw);
}

std::uint32_t unsigned_tag(const SceneInstance& inst, std::uint16_t id, std::uint32_t fallback = 0) {
    const auto* t = scene_tag(inst.tags, id);
    if (!t) return fallback;
    return t->unsigned_value();
}

CollisionBounds require_bounds(const SceneInstance& inst, const char* what) {
    if ((inst.geometry_present & 0x3cu) != 0x3cu || inst.geometry[4] <= 0 || inst.geometry[5] <= 0) {
        throw std::runtime_error(std::string(what) + " requires authored local bounds");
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

std::uint8_t base_alpha_from_header(const SceneInstance& inst) {
    if (!inst.header) return 255;
    return inst.header->color[0][3];
}

} // namespace

JumpadDefinitions::JumpadDefinitions(const AssetSource& assets) {
    const auto fallback_explode = read_ini(assets.read("data/objects/jumpad/explode.ini"));
    for (std::size_t i = 0; i < variant_count; ++i) {
        IniFile ini = fallback_explode;
        try {
            ini = read_ini(assets.read(kJumpadIniFiles[i]));
        } catch (const std::exception&) {
            // Shipped data/objects/jumpad/ omits forest_explode.ini, ice_explode.ini,
            // and desert_explode.ini; fall back to explode.ini.
        }
        auto& def = variants_[i];
        def.idle = load_jumpad_clip(assets, ini, "idle");
        def.active = load_jumpad_clip(assets, ini, "active");
        def.offset_period = ini_int(ini, "offset", "period", 0);
        def.offset_delta = ini_float(ini, "offset", "delta", 0.0f);
        def.deform_period = ini_int(ini, "deform", "period", 0);
        def.deform_delta = ini_float(ini, "deform", "delta", 0.0f);
        def.destroy = ini_int(ini, "options", "destroy", 0) != 0;
        def.animate = ini_int(ini, "options", "animate", 0) != 0;
        def.sphere = ini_int(ini, "options", "sphere", 0) != 0;
        def.time_ms = ini_int(ini, "options", "time", 2000);
        def.sound = ini_str(ini, "options", "sound");
    }
}

const JumpadVariantDef& JumpadDefinitions::variant(std::uint8_t index) const {
    return variants_.at(index < variant_count ? index : 0);
}

std::vector<JumpadSpawn> decode_jumpad_spawns(const AssetSource& assets, const ObjectScene& objects) {
    std::vector<JumpadSpawn> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 1102) continue;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("Jumpad missing layer");
        JumpadSpawn s;
        s.original_index = i;
        s.folder_index = link.parent;
        s.layer = *link.layer;
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, "Jumpad");
        s.image = proto_image(assets, objects, inst.prototype_index, s.proto_flags);
        s.vx0 = static_cast<float>(signed_tag(inst, 67)) / 100.0f;
        s.vy0 = static_cast<float>(signed_tag(inst, 68)) / 100.0f;
        s.vx1 = static_cast<float>(signed_tag(inst, 102)) / 100.0f;
        s.vy1 = static_cast<float>(signed_tag(inst, 103)) / 100.0f;
        s.boost_ms = static_cast<std::int16_t>(signed_tag(inst, 69));
        s.rotate_speed = static_cast<std::int16_t>(signed_tag(inst, 136));
        const int v = signed_tag(inst, 70, 0);
        s.variant = (v >= 0 && v < static_cast<int>(JumpadDefinitions::variant_count))
                        ? static_cast<std::uint8_t>(v)
                        : 0;
        out.push_back(std::move(s));
    }
    return out;
}

void reset_jumpad(JumpadState& j, const JumpadDefinitions& defs) {
    j.position = j.spawn.position;
    j.state = 0;
    j.cooldown_ms = 0;
    j.angle_degrees = 0;
    j.deform_dir = {0.0f, 1.0f};
    j.vertex_offsets = {};
    j.enabled = true;
    const auto& def = defs.variant(j.spawn.variant);
    if (def.idle.frames > 0) {
        j.animation.select(def.idle, true, def.idle.reverse, true);
    }
}

bool jumpad_hero_can_trigger(const JumpadState& j, const JumpadDefinitions& defs,
                             float hero_x0, float hero_y0, float hero_x1, float hero_y1,
                             float hero_vy, bool hero_can_bounce) {
    if (!j.enabled || !hero_can_bounce) return false;
    const auto& def = defs.variant(j.spawn.variant);
    const float jx0 = j.position.x + j.spawn.authored_bounds.x;
    const float jy0 = j.position.y + j.spawn.authored_bounds.y;
    const float jw = j.spawn.authored_bounds.width;
    const float jh = j.spawn.authored_bounds.height;
    if (hero_x1 <= jx0 || hero_x0 >= jx0 + jw) return false;
    if (def.sphere) {
        return hero_y1 > jy0 && hero_y0 < jy0 + jh;
    }
    // 0x470a20 (+0x6c=0x800) / 0x41bed0: feet-on-upper-part landing gate.
    const float top_band = std::min(jh * 0.45f, 24.0f);
    return hero_vy >= 0.0f && hero_y1 >= jy0 - 2.0f && hero_y1 <= jy0 + top_band;
}

bool trigger_jumpad(JumpadState& j, const JumpadDefinitions& defs, CollisionVec hero_center,
                    CollisionVec& out_impulse, unsigned& out_boost_ms, std::string& out_sound) {
    out_sound.clear();
    if (!j.enabled || j.spawn.rotate_speed != 0 || j.state != 0) return false;
    const auto& def = defs.variant(j.spawn.variant);
    constexpr float kPi = 3.14159265f;
    constexpr float kHalfPi = 1.5707964f;
    if (!def.sphere) {
        // 0x470c30 non-sphere: rotate (vx1, vy1) by current angle_degrees.
        const float rad = j.angle_degrees * kPi / 180.0f;
        const float c = std::cos(rad);
        const float s = std::sin(rad);
        out_impulse = {
            j.spawn.vx1 * c + j.spawn.vy1 * s,
            -j.spawn.vx1 * s + j.spawn.vy1 * c
        };
        out_boost_ms = j.spawn.boost_ms > 20 ? static_cast<unsigned>(j.spawn.boost_ms) : 20u;
        j.state = 1;
        j.cooldown_ms = def.time_ms;
        if (def.animate && def.active.frames > 0) {
            j.animation.select(def.active, false, def.active.reverse, true);
        }
        out_sound = def.sound;
        return true;
    }
    // 0x470c30 sphere branch: angle from jumpad center to hero center.
    const CollisionVec jc{
        j.position.x + j.spawn.authored_bounds.x + j.spawn.authored_bounds.width * 0.5f,
        j.position.y + j.spawn.authored_bounds.y + j.spawn.authored_bounds.height * 0.5f
    };
    float ang = std::atan2(hero_center.x - jc.x, jc.y - hero_center.y);
    const float c = std::cos(ang);
    const float s = std::sin(ang);
    if (ang < -kHalfPi || ang > kHalfPi) {
        // Bottom hemisphere: squish feedback without launching hero downward.
        if (j.cooldown_ms == 0) {
            j.deform_dir = {std::abs(s), std::abs(c)};
            j.cooldown_ms = def.time_ms;
        }
        return false;
    }
    const float vx = (j.spawn.vx0 != 0.0f || j.spawn.vy0 != 0.0f) ? j.spawn.vx0 : j.spawn.vx1;
    const float vy = (j.spawn.vx0 != 0.0f || j.spawn.vy0 != 0.0f) ? j.spawn.vy0 : j.spawn.vy1;
    out_impulse = {
        vx * c - vy * s,
        vx * s + vy * c
    };
    out_boost_ms = j.spawn.boost_ms > 20 ? static_cast<unsigned>(j.spawn.boost_ms) : 20u;
    j.state = 1;
    j.cooldown_ms = def.time_ms;
    j.deform_dir = {std::abs(s), std::abs(c)};
    if (def.animate && def.active.frames > 0) {
        j.animation.select(def.active, false, def.active.reverse, true);
    }
    out_sound = def.sound;
    return true;
}

void tick_jumpad(JumpadState& j, const JumpadDefinitions& defs) {
    if (!j.enabled) return;
    if (j.spawn.rotate_speed != 0) {
        j.angle_degrees = std::fmod(j.angle_degrees + static_cast<float>(j.spawn.rotate_speed) * 0.01f, 360.0f);
    }
    const auto& def = defs.variant(j.spawn.variant);
    if (def.idle.frames > 0 || def.active.frames > 0) {
        j.animation.tick();
        if (j.state == 1 && j.animation.cycles() != j.animation.previous_cycles() && !def.destroy) {
            j.state = 0;
            if (def.idle.frames > 0) {
                j.animation.select(def.idle, true, def.idle.reverse, true);
            }
        }
    }
    j.vertex_offsets = {};
    if (j.cooldown_ms > 0) {
        j.cooldown_ms = std::max(0, j.cooldown_ms - 10);
        if (j.cooldown_ms > 0 && def.time_ms > 0) {
            constexpr float kPi = 3.14159265f;
            const float t = static_cast<float>(j.cooldown_ms);
            const float denom = static_cast<float>(def.time_ms);
            if (def.deform_period > 0) {
                const float phase = (t * kPi) / static_cast<float>(def.deform_period);
                if (!def.sphere) {
                    const float dy = (def.deform_delta * j.spawn.authored_bounds.height * std::sin(phase) * t) / denom;
                    j.vertex_offsets[0].y += dy;
                    j.vertex_offsets[1].y += dy;
                } else {
                    const float dx = (j.deform_dir.x * j.spawn.authored_bounds.width * def.deform_delta * std::sin(phase) * t) / denom;
                    const float dy = (j.deform_dir.y * j.spawn.authored_bounds.height * def.deform_delta * std::sin(phase) * t) / denom;
                    j.vertex_offsets[0].x += dx; j.vertex_offsets[0].y += dy;
                    j.vertex_offsets[1].x -= dx; j.vertex_offsets[1].y += dy;
                    j.vertex_offsets[2].x -= dx; j.vertex_offsets[2].y -= dy;
                    j.vertex_offsets[3].x += dx; j.vertex_offsets[3].y -= dy;
                }
            }
            if (def.offset_period > 0) {
                const float phase = (t * kPi) / static_cast<float>(def.offset_period);
                const float dy = (std::cos(phase) * def.offset_delta * t) / denom;
                for (auto& v : j.vertex_offsets) v.y += dy;
            }
        }
    }
    // 0x4710b0: destroy jumpads disable only after cooldown==0 && active cycle finishes.
    if (def.destroy && j.cooldown_ms == 0 && j.state == 1 &&
        j.animation.cycles() != j.animation.previous_cycles()) {
        j.enabled = false;
    }
}

std::vector<JumpadBackSpawn> decode_jumpad_back_spawns(const AssetSource& assets, const ObjectScene& objects) {
    std::vector<JumpadBackSpawn> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 209) continue;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("JumpadBack missing layer");
        JumpadBackSpawn s;
        s.original_index = i;
        s.folder_index = link.parent;
        s.layer = *link.layer;
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, "JumpadBack");
        s.angle_degrees = inst.geometry[6];
        s.image = proto_image(assets, objects, inst.prototype_index, s.proto_flags);
        out.push_back(std::move(s));
    }
    return out;
}

std::vector<ElevatorSpawn> decode_elevator_spawns(const AssetSource& assets, const ObjectScene& objects) {
    std::vector<ElevatorSpawn> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 1101) continue;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("Elevator missing layer");
        ElevatorSpawn s;
        s.original_index = i;
        s.layer = *link.layer;
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, "Elevator");
        s.image = proto_image(assets, objects, inst.prototype_index, s.proto_flags);
        s.base_alpha = base_alpha_from_header(inst);
        s.initial_delay_ms = signed_tag(inst, 53, 0);
        s.dx = static_cast<std::int16_t>(signed_tag(inst, 54, 0));
        s.dy = static_cast<std::int16_t>(signed_tag(inst, 55, 0));
        s.move_ms = unsigned_tag(inst, 56, 0);
        s.wait_for_hero = signed_tag(inst, 57, 0) != 0;
        s.sag_y = static_cast<std::int16_t>(signed_tag(inst, 58, 0));
        const std::uint32_t sag_ms = unsigned_tag(inst, 59, 0);
        s.sag_ticks = (sag_ms * 100u) / 1000u;
        s.easing_percent = static_cast<std::int16_t>(signed_tag(inst, 60, 100));
        if (s.easing_percent == 0) s.easing_percent = 100;
        s.pause_ms = unsigned_tag(inst, 61, 0);
        s.grow_w = static_cast<std::int16_t>(signed_tag(inst, 62, 0));
        s.grow_h = static_cast<std::int16_t>(signed_tag(inst, 63, 0));
        s.fade_alpha = signed_tag(inst, 64, 0) != 0;
        // 0x45e330 jump table 0x45e4b8: tag 65 -> +0x23e (spline_mode), tag 66 -> +0x23d (flip_x_on_dir).
        s.spline_mode = signed_tag(inst, 65, 0) != 0;
        s.flip_x_on_dir = signed_tag(inst, 66, 0) != 0;
        out.push_back(std::move(s));
    }
    return out;
}

void reset_elevator(ElevatorState& e) {
    e.position = e.spawn.position;
    e.delta = {};
    e.bounds = e.spawn.authored_bounds;
    e.alpha = e.spawn.base_alpha;
    e.solid = true;
    e.mirror_x = false;
    e.reverse = false;
    e.waiting_for_hero = e.spawn.wait_for_hero;
    e.hero_on = false;
    e.initial_pause = true;
    e.started_sound_played = false;
    e.finish_sound_played = false;
    e.timer_ms = 0;
    e.sag_step = 0;
    if (e.waiting_for_hero) {
        e.phase = 0;
    } else if (e.spawn.initial_delay_ms <= 0 && e.spawn.pause_ms == 0) {
        e.phase = 1;
    } else {
        e.phase = 2;
    }
}

namespace {
void transition_elevator_phase(ElevatorState& e, int next_phase, std::vector<std::string>& out_sounds) {
    e.started_sound_played = false;
    e.finish_sound_played = false;
    if (next_phase != e.phase && next_phase == 1 &&
        (e.spawn.grow_w != 0 || e.spawn.grow_h != 0) &&
        e.spawn.dx == 0 && e.spawn.dy == 0) {
        out_sounds.emplace_back(e.reverse ? "PLATE_START" : "PLATE_FINISH");
        e.phase = 1;
        return;
    }
    e.phase = next_phase;
}
} // namespace

void tick_elevator(ElevatorState& e, std::vector<std::string>& out_sounds) {
    e.timer_ms += 10;
    float offset_x = 0.0f;
    float offset_y = 0.0f;

    // 0x45da70: hero sag offset
    if (e.spawn.sag_y != 0 && e.spawn.sag_ticks > 0) {
        if (e.hero_on) {
            if (e.sag_step < e.spawn.sag_ticks) ++e.sag_step;
            const float f = static_cast<float>(e.sag_step) / static_cast<float>(e.spawn.sag_ticks);
            offset_y += static_cast<float>(e.spawn.sag_y) * f * f;
        } else if (e.sag_step > 0) {
            --e.sag_step;
            const float f = static_cast<float>(e.sag_step) / static_cast<float>(e.spawn.sag_ticks);
            offset_y += static_cast<float>(e.spawn.sag_y) * f * f;
        }
    }

    switch (e.phase) {
    case 0: // WaitForHero
        if (e.hero_on) {
            e.waiting_for_hero = false;
            if (e.spawn.initial_delay_ms <= 0 && (!e.initial_pause || e.spawn.pause_ms == 0)) {
                transition_elevator_phase(e, 1, out_sounds);
                e.timer_ms = 0;
            } else {
                e.started_sound_played = false;
                e.finish_sound_played = false;
                e.phase = 2;
                e.timer_ms = 0;
            }
        }
        break;
    case 1: { // Moving
        const std::uint32_t dur = e.spawn.move_ms;
        if (e.spawn.dx != 0 || e.spawn.dy != 0) {
            if (!e.finish_sound_played && dur >= 500 && e.timer_ms >= dur - 500) {
                out_sounds.emplace_back("ELEVATOR_FINISH");
                e.finish_sound_played = true;
            }
            if (!e.started_sound_played && dur >= 500) {
                out_sounds.emplace_back("ELEVATOR_START");
                e.started_sound_played = true;
            }
        }
        if (dur > 0) {
            if (e.timer_ms > dur) {
                if (!e.reverse) {
                    offset_x += static_cast<float>(e.spawn.dx);
                    offset_y += static_cast<float>(e.spawn.dy);
                    e.bounds = {
                        e.spawn.authored_bounds.x - static_cast<float>(e.spawn.grow_w) * 0.5f,
                        e.spawn.authored_bounds.y - static_cast<float>(e.spawn.grow_h) * 0.5f,
                        e.spawn.authored_bounds.width + static_cast<float>(e.spawn.grow_w),
                        e.spawn.authored_bounds.height + static_cast<float>(e.spawn.grow_h)
                    };
                    if (e.spawn.fade_alpha) e.alpha = 0;
                } else {
                    e.bounds = e.spawn.authored_bounds;
                    if (e.spawn.fade_alpha) e.alpha = e.spawn.base_alpha;
                }
                e.solid = !(e.bounds.width <= 0 || e.bounds.height <= 0 || (e.spawn.fade_alpha && e.alpha < 16));
                e.reverse = !e.reverse;
                e.started_sound_played = false;
                e.finish_sound_played = false;
                e.phase = e.reverse ? 3 : 2;
                e.timer_ms = 0;
            } else {
                float t = static_cast<float>(e.timer_ms) / static_cast<float>(dur);
                if (e.reverse) t = 1.0f - t;
                const float eased = std::pow(std::clamp(t, 0.0f, 1.0f),
                                             static_cast<float>(e.spawn.easing_percent) * 0.01f);
                offset_x += static_cast<float>(e.spawn.dx) * eased;
                offset_y += static_cast<float>(e.spawn.dy) * eased;
                const float gw = static_cast<float>(e.spawn.grow_w) * t;
                const float gh = static_cast<float>(e.spawn.grow_h) * t;
                e.bounds = {
                    e.spawn.authored_bounds.x - gw * 0.5f,
                    e.spawn.authored_bounds.y - gh * 0.5f,
                    e.spawn.authored_bounds.width + gw,
                    e.spawn.authored_bounds.height + gh
                };
                if (e.spawn.fade_alpha) {
                    e.alpha = static_cast<std::uint8_t>(
                        std::lround(static_cast<float>(e.spawn.base_alpha) * (1.0f - t)));
                }
                e.solid = !(e.bounds.width <= 0 || e.bounds.height <= 0 || (e.spawn.fade_alpha && e.alpha < 17));
            }
        }
        break;
    }
    case 2: // PauseAtStart
        if (e.initial_pause) {
            if (e.spawn.initial_delay_ms <= 0 || e.timer_ms > static_cast<std::uint32_t>(e.spawn.initial_delay_ms)) {
                e.timer_ms = 0;
                transition_elevator_phase(e, 1, out_sounds);
                e.initial_pause = false;
            }
        } else if (e.timer_ms > e.spawn.pause_ms) {
            e.timer_ms = 0;
            transition_elevator_phase(e, 1, out_sounds);
        }
        break;
    case 3: // PauseAtEnd
        offset_x += static_cast<float>(e.spawn.dx);
        offset_y += static_cast<float>(e.spawn.dy);
        if (e.timer_ms > e.spawn.pause_ms) {
            e.timer_ms = 0;
            transition_elevator_phase(e, 1, out_sounds);
        }
        break;
    }

    const float new_x = e.spawn.position.x + offset_x;
    const float new_y = e.spawn.position.y + offset_y;
    e.delta = {new_x - e.position.x, new_y - e.position.y};
    e.position = {new_x, new_y};
    if (e.spawn.flip_x_on_dir) {
        if (e.delta.x < 0.0f) e.mirror_x = true;
        else if (e.delta.x > 0.0f) e.mirror_x = false;
    }
    e.hero_on = false;
}

std::vector<FallSurfaceSpawn> decode_fall_surface_spawns(const AssetSource& assets, const ObjectScene& objects) {
    std::vector<FallSurfaceSpawn> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 1117) continue;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("FallSurface missing layer");
        FallSurfaceSpawn s;
        s.original_index = i;
        s.layer = *link.layer;
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, "FallSurface");
        s.image = proto_image(assets, objects, inst.prototype_index, s.proto_flags);
        s.shake_x = static_cast<std::int16_t>(signed_tag(inst, 126, 0));
        s.shake_y = static_cast<std::int16_t>(signed_tag(inst, 127, 0));
        s.delay_ms = signed_tag(inst, 137, 500);
        if (s.delay_ms <= 0) s.delay_ms = 500;
        out.push_back(std::move(s));
    }
    return out;
}

void reset_fall_surface(FallSurfaceState& f) {
    f.position = f.spawn.position;
    f.visual_offset = {};
    f.velocity_y = 0.0f;
    f.phase = FallSurfacePhase::Idle;
    f.timer_ms = 0;
    f.solid = true;
    f.visible = true;
}

bool trigger_fall_surface(FallSurfaceState& f, std::string& out_sound) {
    out_sound.clear();
    if (f.phase != FallSurfacePhase::Idle) return false;
    f.phase = FallSurfacePhase::Shaking;
    f.timer_ms = 0;
    out_sound = "SHAKE_PLATE";
    return true;
}

void tick_fall_surface(FallSurfaceState& f, float map_height, std::uint32_t& rng, std::string& out_sound) {
    out_sound.clear();
    if (f.phase == FallSurfacePhase::Idle) return;
    f.timer_ms += 10;
    if (f.phase == FallSurfacePhase::Shaking) {
        // 0x4533c0 visual shake using MSVC LCG
        rng = rng * 214013u + 2531011u;
        const int rx = static_cast<int>((rng >> 16) & 0x7fffu);
        rng = rng * 214013u + 2531011u;
        const int ry = static_cast<int>((rng >> 16) & 0x7fffu);
        const float ratio = static_cast<float>(f.timer_ms) / static_cast<float>(f.spawn.delay_ms);
        f.visual_offset = {
            static_cast<float>(rx) * ratio * static_cast<float>(f.spawn.shake_x) * 0.01f * 3.0517578e-05f,
            static_cast<float>(ry) * ratio * static_cast<float>(f.spawn.shake_y) * 0.01f * 3.0517578e-05f
        };
        if (f.timer_ms > static_cast<std::uint32_t>(f.spawn.delay_ms)) {
            f.phase = FallSurfacePhase::Falling;
            f.solid = false;
            f.visual_offset = {};
            out_sound = "FALL_PLATE";
        }
    } else if (f.phase == FallSurfacePhase::Falling) {
        f.velocity_y += 0.3f;
        f.position.y += f.velocity_y;
        f.timer_ms = 0;
        if (f.position.y + f.spawn.authored_bounds.y > map_height + 600.0f) {
            f.phase = FallSurfacePhase::Gone;
            f.visible = false;
        }
    } else if (f.phase == FallSurfacePhase::Gone) {
        if (f.timer_ms > 5000u) {
            reset_fall_surface(f);
        }
    }
}

std::vector<DestroySurfaceGroup> decode_destroy_surfaces(const AssetSource& assets, const ObjectScene& objects,
                                                         std::shared_ptr<const Image>& out_crack_image) {
    std::vector<DestroySurfaceGroup> groups;
    std::map<std::size_t, std::size_t> folder_to_group;
    bool any = false;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 208) continue;
        any = true;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("DestroySurface missing layer");
        const std::size_t folder = link.parent ? *link.parent : i;
        auto [it, inserted] = folder_to_group.emplace(folder, groups.size());
        if (inserted) {
            DestroySurfaceGroup g;
            g.folder_index = folder;
            groups.push_back(std::move(g));
        }
        DestroySurfaceTile tile;
        tile.original_index = i;
        tile.folder_index = folder;
        tile.layer = *link.layer;
        tile.position = {inst.geometry[0], inst.geometry[1]};
        tile.authored_bounds = require_bounds(inst, "DestroySurface");
        tile.image = proto_image(assets, objects, inst.prototype_index, tile.proto_flags);
        groups[it->second].tiles.push_back(std::move(tile));
    }
    if (any && !out_crack_image) {
        out_crack_image = load_map_image(assets, "data/objects/crack/crack.tga").image;
    }
    return groups;
}

void reset_destroy_surface_group(DestroySurfaceGroup& g) {
    g.hp = 3;
    g.crack_timer = 0;
    g.target_timer = 0;
    g.destroyed = false;
    g.hit_cooldown_ticks = 0;
}

bool hit_destroy_surface_group(DestroySurfaceGroup& g, std::string& out_sound) {
    out_sound.clear();
    if (g.destroyed || g.hit_cooldown_ticks > 0) return false;
    --g.hp;
    g.target_timer = 500 - (g.hp * 500) / 3;
    g.hit_cooldown_ticks = 15;
    out_sound = "BREAK_SURFACE";
    return true;
}

void tick_destroy_surface_group(DestroySurfaceGroup& g, std::string& out_sound) {
    out_sound.clear();
    if (g.destroyed) return;
    if (g.hit_cooldown_ticks > 0) --g.hit_cooldown_ticks;
    if (g.crack_timer < g.target_timer) {
        g.crack_timer += 10;
        return;
    }
    if (g.hp < 1 && g.target_timer > 499 && g.crack_timer > 499) {
        g.destroyed = true;
        out_sound = "DESTROY_SURFACE";
    }
}

std::vector<BoxSpawn> decode_box_spawns(const AssetSource& assets, const ObjectScene& objects) {
    std::vector<BoxSpawn> out;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 1116) continue;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("Box missing layer");
        BoxSpawn s;
        s.original_index = i;
        s.layer = *link.layer;
        s.position = {inst.geometry[0], inst.geometry[1]};
        s.authored_bounds = require_bounds(inst, "Box");
        s.image = proto_image(assets, objects, inst.prototype_index, s.proto_flags);
        s.kind = static_cast<std::int8_t>(signed_tag(inst, 145, 0));
        out.push_back(std::move(s));
    }
    return out;
}

void reset_box(BoxState& b) {
    b.enabled = true;
}

std::vector<DropState> spawn_box_drops(CollisionVec origin, unsigned lives, float health,
                                       std::uint32_t& motion_rng, std::uint32_t& kind_rng) {
    // 0x456420: count = 5 + ((r * 5) >> 15) in [5..9]; 0x45d350: vx in [1,3], vy in [3,8], angle in [0,pi].
    auto next_rand = [&]() -> int {
        motion_rng = motion_rng * 214013u + 2531011u;
        return static_cast<int>((motion_rng >> 16) & 0x7fffu);
    };
    const unsigned count = 5u + static_cast<unsigned>((next_rand() * 5) >> 15);
    constexpr float kPi = 3.14159265f;
    constexpr float kInv32768 = 3.0517578e-05f;
    std::vector<DropState> out;
    out.reserve(count);
    for (unsigned i = 0; i < count; ++i) {
        const std::uint8_t kind = turtle_drop_kind(lives, health, kind_rng);
        const float angle = static_cast<float>(next_rand()) * kInv32768 * kPi;
        const float vx = (static_cast<float>(next_rand()) * 2.0f * kInv32768 + 1.0f) * std::cos(angle);
        const float vy = -((static_cast<float>(next_rand()) * 5.0f * kInv32768 + 3.0f) * std::sin(angle));
        DropState d;
        d.kind = kind;
        d.position = origin;
        d.velocity = {vx, vy};
        out.push_back(d);
    }
    return out;
}

namespace {
void refresh_stair_bounds(StairChain& c) {
    if (c.nodes.empty()) return;
    const auto& f = c.nodes.front();
    c.min_x = f.position.x + f.authored_bounds.x;
    c.min_y = f.position.y + f.authored_bounds.y;
    c.max_x = c.min_x + f.authored_bounds.width;
    c.max_y = c.min_y + f.authored_bounds.height;
    for (const auto& n : c.nodes) {
        c.min_x = std::min(c.min_x, n.position.x + n.authored_bounds.x);
        c.min_y = std::min(c.min_y, n.position.y + n.authored_bounds.y);
        c.max_x = std::max(c.max_x, n.position.x + n.authored_bounds.x + n.authored_bounds.width);
        c.max_y = std::max(c.max_y, n.position.y + n.authored_bounds.y + n.authored_bounds.height);
    }
}
} // namespace

std::vector<StairChain> decode_stair_chains(const AssetSource& assets, const ObjectScene& objects) {
    std::vector<StairChain> chains;
    std::map<std::size_t, std::size_t> folder_to_chain;
    for (std::size_t i = 0; i < objects.scene.instances.size(); ++i) {
        const auto& inst = objects.scene.instances[i];
        if (inst.type != 1109) continue;
        const auto& link = objects.links.at(i);
        if (!link.layer) throw std::runtime_error("Stair missing layer");
        const std::size_t folder = link.parent ? *link.parent : i;
        auto [it, inserted] = folder_to_chain.emplace(folder, chains.size());
        if (inserted) {
            StairChain c;
            c.folder_index = folder;
            if (link.parent && *link.parent < objects.scene.instances.size()) {
                c.sort_mode = static_cast<std::int8_t>(signed_tag(objects.scene.instances[*link.parent], 48, 0));
            }
            chains.push_back(std::move(c));
        }
        StairNode node;
        node.original_index = i;
        node.layer = *link.layer;
        node.spawn_position = {inst.geometry[0], inst.geometry[1]};
        node.position = node.spawn_position;
        node.authored_bounds = require_bounds(inst, "Stair");
        node.image = proto_image(assets, objects, inst.prototype_index, node.proto_flags);
        node.tag99 = signed_tag(inst, 99, 0);
        node.tag100 = static_cast<std::int8_t>(signed_tag(inst, 100, 0));
        node.is_rope = signed_tag(inst, 101, 0) != 0;
        auto& chain = chains[it->second];
        if (node.is_rope) chain.is_rope = true;
        if ((node.tag100 & 1) != 0) chain.is_static_ladder = true;
        chain.nodes.push_back(std::move(node));
    }
    for (auto& c : chains) {
        // cFolder tag 48 orders chain children spatially (1=X ascending, 2=Y ascending).
        if (c.sort_mode == 1) {
            std::stable_sort(c.nodes.begin(), c.nodes.end(), [](const StairNode& a, const StairNode& b) {
                return a.spawn_position.x < b.spawn_position.x;
            });
        } else if (c.sort_mode == 2) {
            std::stable_sort(c.nodes.begin(), c.nodes.end(), [](const StairNode& a, const StairNode& b) {
                return a.spawn_position.y < b.spawn_position.y;
            });
        }
        reset_stair_chain(c);
    }
    return chains;
}

void reset_stair_chain(StairChain& c) {
    if (c.nodes.empty()) return;
    c.angle = 0;
    c.angular_vel = 0;
    const auto first_c = c.nodes.front().spawn_center();
    const auto last_c = c.nodes.back().spawn_center();
    const float dx = last_c.x - first_c.x;
    if (std::abs(dx) >= 0.01f && !c.is_rope) {
        c.slope = (last_c.y - first_c.y) / dx;
    } else {
        c.slope = 0.0f;
    }
    c.total_length = 0.0f;
    for (std::size_t i = 0; i < c.nodes.size(); ++i) {
        auto& n = c.nodes[i];
        n.position = n.spawn_position;
        n.held = false;
        n.angle = 0.0f;
        n.angular_vel = 0.0f;
        n.sag_vel = 0.0f;
        if (!c.is_rope && i > 0 && i + 1 < c.nodes.size() && std::abs(dx) >= 0.01f) {
            const auto nc = n.spawn_center();
            const float aligned_y = (nc.x - first_c.x) * c.slope + first_c.y;
            n.set_center({nc.x, aligned_y});
            n.spawn_position = n.position;
        }
        if (i == 0) {
            n.seg_len = 0.0f;
        } else {
            const auto prev_c = c.nodes[i - 1].center();
            const auto cur_c = n.center();
            n.seg_len = std::hypot(cur_c.x - prev_c.x, cur_c.y - prev_c.y);
            c.total_length += n.seg_len;
        }
    }
    if (!c.is_rope && !c.is_static_ladder) {
        c.total_length = std::max(0.0f, dx);
    }
    refresh_stair_bounds(c);
}

void tick_stair_chain(StairChain& c) {
    // 0x475320 / 0x475520: pendulum angular damping when idle.
    if (c.is_rope && (c.angle != 0.0f || c.angular_vel != 0.0f)) {
        c.angular_vel = c.angular_vel * 0.9f - c.angle * 0.02f;
        c.angle += c.angular_vel;
        if (std::abs(c.angle) < 1e-4f && std::abs(c.angular_vel) < 1e-4f) {
            c.angle = 0.0f;
            c.angular_vel = 0.0f;
        }
    }
    if (c.is_static_ladder || c.nodes.size() < 2) return;
    if (c.is_rope) {
        // 0x475520: vertical hanging rope node-by-node pendulum relaxation (skips held +0x1f2 nodes).
        constexpr float kHalfPi = 1.5707964f;
        c.nodes[0].position = c.nodes[0].spawn_position;
        bool moved = false;
        for (std::size_t i = 1; i < c.nodes.size(); ++i) {
            auto& n = c.nodes[i];
            if (n.held) {
                n.held = false;
                n.angular_vel = 0.0f;
                continue;
            }
            const auto prev_c = c.nodes[i - 1].center();
            const auto cur_c = n.center();
            float ang = std::atan2(cur_c.x - prev_c.x, cur_c.y - prev_c.y);
            ang = std::clamp(ang, -kHalfPi, kHalfPi);
            n.angular_vel = n.angular_vel * 0.9f - (ang * 0.02f) / kHalfPi;
            n.angle = std::clamp(n.angular_vel + ang * 0.4f + n.angle * 0.6f, -kHalfPi, kHalfPi);
            if (std::abs(n.angle) < 1e-4f && std::abs(n.angular_vel) < 1e-4f) {
                n.angle = 0.0f;
                n.angular_vel = 0.0f;
            } else {
                moved = true;
            }
            n.set_center({prev_c.x + std::sin(n.angle) * n.seg_len,
                          prev_c.y + std::cos(n.angle) * n.seg_len});
        }
        if (moved || c.angle != 0.0f) refresh_stair_bounds(c);
    } else {
        // 0x4757c0: horizontal/diagonal rope sag relaxation (skips held +0x1f2 nodes).
        bool moved = false;
        for (std::size_t i = 1; i + 1 < c.nodes.size(); ++i) {
            auto& n = c.nodes[i];
            if (n.held) {
                n.held = false;
                n.sag_vel = 0.0f;
                continue;
            }
            const float diff = n.spawn_position.y - n.position.y;
            if (std::abs(diff) > 1e-3f || std::abs(n.sag_vel) > 1e-3f) {
                n.sag_vel = n.sag_vel * 0.95f + diff * 0.05f;
                n.position.y += n.sag_vel;
                moved = true;
            } else {
                n.position.y = n.spawn_position.y;
                n.sag_vel = 0.0f;
            }
        }
        if (moved) refresh_stair_bounds(c);
    }
}

void update_stair_chain_held(StairChain& c, CollisionVec hand_pos, float hero_dist) {
    if (c.is_static_ladder || c.nodes.size() < 2) return;
    if (c.is_rope) {
        // 0x41ebb0: pin nodes 1..k along unit vector from anchor to hero hand, stopping at acc - hero_dist > -2.0f.
        c.nodes[0].position = c.nodes[0].spawn_position;
        const auto anchor = c.nodes[0].center();
        const float dx = hand_pos.x - anchor.x;
        const float dy = hand_pos.y - anchor.y;
        const float len = std::hypot(dx, dy);
        const float dir_x = (len > 1e-4f) ? (dx / len) : 0.0f;
        const float dir_y = (len > 1e-4f) ? (dy / len) : 1.0f;
        constexpr float kHalfPi = 1.5707964f;
        c.angle = (len > 1e-4f) ? std::clamp(std::atan2(dx, dy), -kHalfPi, kHalfPi) : 0.0f;
        float acc = 0.0f;
        for (std::size_t i = 1; i < c.nodes.size(); ++i) {
            auto& n = c.nodes[i];
            acc += n.seg_len;
            n.held = true;
            n.set_center({anchor.x + dir_x * acc, anchor.y + dir_y * acc});
            n.angle = c.angle;
            n.angular_vel = 0.0f;
            if (acc - hero_dist > -2.0f) {
                break;
            }
        }
        refresh_stair_bounds(c);
    } else {
        // 0x41ed40: piecewise linear V-shape from first_c -> hand_pos -> last_c.
        const auto first_c = c.nodes.front().spawn_center();
        const auto last_c = c.nodes.back().spawn_center();
        const float left_dx = hand_pos.x - first_c.x;
        const float right_dx = last_c.x - hand_pos.x;
        for (std::size_t i = 1; i + 1 < c.nodes.size(); ++i) {
            auto& n = c.nodes[i];
            const float nx = n.spawn_center().x;
            if (nx <= hand_pos.x) {
                if (std::abs(left_dx) > 0.001f) {
                    const float ny = hand_pos.y - ((hand_pos.x - nx) * (hand_pos.y - first_c.y)) / left_dx;
                    n.set_center({nx, ny});
                    n.sag_vel = 0.0f;
                    n.held = true;
                }
            } else {
                if (std::abs(right_dx) > 0.001f) {
                    const float ny = last_c.y - ((last_c.x - nx) * (last_c.y - hand_pos.y)) / right_dx;
                    n.set_center({nx, ny});
                    n.sag_vel = 0.0f;
                    n.held = true;
                }
            }
        }
        refresh_stair_bounds(c);
    }
}

} // namespace ag
