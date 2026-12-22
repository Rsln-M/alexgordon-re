#include "alexgordon/effects.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>

namespace ag {
namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPiD = 6.2831854820251465; // 0x60d228
constexpr float kPiF = 3.1415927410125732f;

bool quad_visible(const DrawQuad& q) {
    float left = q.vertices[0].x, right = left;
    float top = q.vertices[0].y, bottom = top;
    for (const auto& v : q.vertices) {
        left = std::min(left, v.x);
        right = std::max(right, v.x);
        top = std::min(top, v.y);
        bottom = std::max(bottom, v.y);
    }
    return right > 0.0f && bottom > 0.0f && left < 800.0f && top < 600.0f;
}

std::uint8_t clamp_u8(int v) {
    return static_cast<std::uint8_t>(std::clamp(v, 0, 255));
}

float tag_float(const SceneInstance& i, std::uint16_t id, float fallback = 0.0f) {
    if (const auto* t = scene_tag(i.tags, id)) {
        const float v = t->float_value();
        if (!std::isfinite(v)) throw std::runtime_error("Nonfinite effect float tag");
        return v;
    }
    return fallback;
}

std::int32_t tag_i32(const SceneInstance& i, std::uint16_t id, std::int32_t fallback = 0) {
    if (const auto* t = scene_tag(i.tags, id)) {
        return static_cast<std::int32_t>(t->unsigned_value());
    }
    return fallback;
}

std::int16_t tag_i16(const SceneInstance& i, std::uint16_t id, std::int16_t fallback = 0) {
    if (const auto* t = scene_tag(i.tags, id)) {
        return static_cast<std::int16_t>(t->unsigned_value());
    }
    return fallback;
}

std::uint16_t tag_u16(const SceneInstance& i, std::uint16_t id, std::uint16_t fallback = 0) {
    if (const auto* t = scene_tag(i.tags, id)) {
        return static_cast<std::uint16_t>(t->unsigned_value());
    }
    return fallback;
}

std::uint8_t tag_u8(const SceneInstance& i, std::uint16_t id, std::uint8_t fallback = 0) {
    if (const auto* t = scene_tag(i.tags, id)) {
        return static_cast<std::uint8_t>(t->unsigned_value());
    }
    return fallback;
}

std::shared_ptr<const Image> try_load_fx(const AssetSource& assets, const std::string& path) {
    try {
        return load_map_image(assets, path).image;
    } catch (const std::exception&) {
        return nullptr;
    }
}

std::array<std::uint8_t, 4> corner_color(const InstanceHeader& h, std::size_t idx) {
    return h.color[idx];
}

// Binary-verified 0x429540: cBlinkLight::Update
// Both sin() calls compute sin(((uint32_t)(timer_ms + phase_ms) * 2*pi [0x60d228]) / period_ms) * 0.5 + 0.5.
void update_blink_colors(BlinkLightActor& b) {
    float osc = 1.0f;
    if (b.period_ms != 0) {
        const std::uint32_t t = b.timer_ms + static_cast<std::uint32_t>(b.phase_ms);
        const double angle = (static_cast<double>(t) * kTwoPiD) / static_cast<double>(b.period_ms);
        osc = static_cast<float>(std::sin(angle)) * 0.5f + 0.5f;
    }
    const int scale = 255 - static_cast<int>(std::lround(static_cast<float>(b.alpha_amp) * osc));
    const int clamped_scale = std::clamp(scale, 0, 255);
    for (std::size_t c = 0; c < 4; ++c) {
        const auto& base = b.base_color[c];
        b.current_color[c][0] = clamp_u8((static_cast<int>(base[0]) * clamped_scale) / 255);
        b.current_color[c][1] = clamp_u8((static_cast<int>(base[1]) * clamped_scale) / 255);
        b.current_color[c][2] = clamp_u8((static_cast<int>(base[2]) * clamped_scale) / 255);
        const int a_scaled = (static_cast<int>(base[3]) * clamped_scale) / 255;
        b.current_color[c][3] = clamp_u8((static_cast<int>(b.proto_corner_alpha[c]) * a_scaled) >> 8);
    }
}

DrawQuad build_skew_quad(const SkewTileActor& s, const Camera& camera) {
    const auto& g = s.geometry;
    double dx = static_cast<double>(s.disp_x);
    double dy = static_cast<double>(s.disp_y);
    if (s.period_x_ms != 0) {
        const double ang = (static_cast<double>(s.timer_ms) * kPiF) / static_cast<double>(s.period_x_ms);
        dx += std::sin(ang) * static_cast<double>(s.amp_x);
    }
    if (s.period_y_ms != 0) {
        const double ang = (static_cast<double>(s.timer_ms) * kPiF) / static_cast<double>(s.period_y_ms);
        dy += std::sin(ang) * static_cast<double>(s.amp_y);
    }

    // Apply skew to the corner pair selected by corner_index (0x433170).
    std::array<std::array<double, 2>, 4> off{};
    const unsigned c0 = static_cast<unsigned>(s.corner_index) & 3U;
    const unsigned c1 = (c0 + 1U) & 3U;
    if ((c0 == 0 || c0 == 2) ? s.mirror_y : s.mirror_x) {
        const unsigned prev = (c0 + 3U) & 3U;
        const unsigned prev2 = (c0 + 2U) & 3U;
        off[prev2] = {dx, dy};
        off[prev] = {dx, dy};
    } else {
        off[c0] = {dx, dy};
        off[c1] = {dx, dy};
    }

    const double angle = static_cast<double>(g[6]) * kPi / 180.0;
    const double cosine = std::cos(angle);
    const double sine = std::sin(angle);
    const std::array<std::array<double, 2>, 4> local{{
        {g[2] + off[0][0], g[3] + off[0][1]},
        {g[2] + g[4] + off[1][0], g[3] + off[1][1]},
        {g[2] + g[4] + off[2][0], g[3] + g[5] + off[2][1]},
        {g[2] + off[3][0], g[3] + g[5] + off[3][1]},
    }};

    DrawQuad q;
    q.image = s.image;
    q.repeat = s.repeat;
    double start_u = 0.0, start_v = 0.0, span_u = 1.0, span_v = 1.0;
    if (s.repeat && s.image && s.image->width > 0 && s.image->height > 0) {
        auto modulo = [](double n, double d) {
            const double r = std::fmod(std::round(n), d);
            return r < 0.0 ? r + d : r;
        };
        start_u = modulo(g[0] + g[2], s.image->width) / s.image->width;
        start_v = modulo(g[1] + g[3], s.image->height) / s.image->height;
        span_u = static_cast<double>(g[4]) / s.image->width;
        span_v = static_cast<double>(g[5]) / s.image->height;
    }

    for (std::size_t j = 0; j < 4; ++j) {
        const double wx = g[0] + local[j][0] * cosine + local[j][1] * sine;
        const double wy = g[1] - local[j][0] * sine + local[j][1] * cosine;
        auto& v = q.vertices[j];
        v.x = static_cast<float>((wx - camera.center_x() * s.parallax[0]) * camera.zoom() + 400.0);
        v.y = static_cast<float>((wy - camera.center_y() * s.parallax[1]) * camera.zoom() + 300.0);
        const bool right = (j == 1 || j == 2);
        const bool bottom = (j == 2 || j == 3);
        v.u = static_cast<float>(start_u + (right != s.mirror_x ? span_u : 0.0));
        v.v = static_cast<float>(start_v + (bottom != s.mirror_y ? span_v : 0.0));
        v.color = s.color[j];
    }
    return q;
}

// Binary-verified 0x4377b0 + 0x402ac0: cWaterfall::Draw
// 1) Base static cInstance::Draw of proto[12] (lake/waterfall/volcano shape).
// 2) Dual-textured scrolling overlay of proto[13] (WATER_TEX/LAVA_TEXTURE) masked by proto[12] alpha.
void append_waterfall_quads(const WaterfallActor& w, const Camera& camera,
                            std::vector<SceneActorQuad>& out) {
    if (!w.image) return;
    const auto& g = w.geometry;
    const double angle = static_cast<double>(g[6]) * kPi / 180.0;
    const double cosine = std::cos(angle);
    const double sine = std::sin(angle);
    const std::array<std::array<double, 2>, 4> local{{
        {g[2], g[3]}, {g[2] + g[4], g[3]}, {g[2] + g[4], g[3] + g[5]}, {g[2], g[3] + g[5]}
    }};

    DrawQuad base;
    base.image = w.image;
    base.additive = w.additive;
    for (std::size_t j = 0; j < 4; ++j) {
        const double wx = g[0] + local[j][0] * cosine + local[j][1] * sine;
        const double wy = g[1] - local[j][0] * sine + local[j][1] * cosine;
        auto& v = base.vertices[j];
        v.x = static_cast<float>((wx - camera.center_x() * w.parallax[0]) * camera.zoom() + 400.0);
        v.y = static_cast<float>((wy - camera.center_y() * w.parallax[1]) * camera.zoom() + 300.0);
        const bool right = (j == 1 || j == 2);
        const bool bottom = (j == 2 || j == 3);
        v.u = (right != w.mirror_x) ? 1.0f : 0.0f;
        v.v = (bottom != w.mirror_y) ? 1.0f : 0.0f;
        v.color = w.color[j];
    }
    if (!quad_visible(base)) return;
    out.push_back({base, w.layer, w.original_index});

    if (!w.secondary_image || w.secondary_image->width <= 0 || w.secondary_image->height <= 0) {
        return;
    }

    const double sec_w = static_cast<double>(w.secondary_image->width);
    const double sec_h = static_cast<double>(w.secondary_image->height);
    const double span_u = (static_cast<double>(w.tile_scale_x) * g[4]) / sec_w;
    const double span_v = (static_cast<double>(w.tile_scale_y) * g[5]) / sec_h;

    double off_u = 0.0, off_v = 0.0;
    if (w.period_ms != 0) {
        const double c = std::cos(w.angle_rad);
        const double s = std::sin(w.angle_rad);
        const double per = static_cast<double>(w.period_ms);
        const double t = static_cast<double>(w.timer_ms);
        if (std::abs(c) > 0.001) {
            off_u = (std::fmod(t, per / std::abs(c)) * c) / per;
        }
        if (std::abs(s) > 0.001) {
            off_v = (std::fmod(t, per / std::abs(s)) * s) / per;
        }
    }

    const std::uint8_t overlay_alpha = (w.mode != 0) ? w.mode : 255;
    DrawQuad ov = base;
    ov.image = w.secondary_image;
    ov.mask_image = w.image;
    ov.repeat = true;
    for (std::size_t j = 0; j < 4; ++j) {
        const bool right = (j == 1 || j == 2);
        const bool bottom = (j == 2 || j == 3);
        ov.vertices[j].mu = (right != w.mirror_x) ? 1.0f : 0.0f;
        ov.vertices[j].mv = (bottom != w.mirror_y) ? 1.0f : 0.0f;
        ov.vertices[j].u = static_cast<float>(span_u + off_u + (right ? span_u : 0.0));
        ov.vertices[j].v = static_cast<float>(span_v + off_v + (bottom ? span_v : 0.0));
        ov.vertices[j].color[3] = clamp_u8((static_cast<int>(w.color[j][3]) * static_cast<int>(overlay_alpha)) / 255);
    }
    out.push_back({std::move(ov), w.layer, w.original_index});
}

DrawQuad build_caustic_quad(const WaterCausticActor& c, const Camera& camera) {
    const auto& g = c.geometry;
    const double tex_w = (c.image && c.image->width > 0) ? c.image->width : 1.0;
    const double tex_h = (c.image && c.image->height > 0) ? c.image->height : 1.0;
    double off_u = 0.0, off_v = 0.0;
    if (c.period_ms != 0) {
        const double ang = (static_cast<double>(c.timer_ms) * kPiF) / static_cast<double>(c.period_ms);
        off_u = ((std::cos(ang) + 1.0) * static_cast<double>(c.wave_amp) +
                 (1.0 - c.parallax[0]) * camera.center_x()) / tex_w;
        off_v = ((std::sin(ang) + 1.0) * static_cast<double>(c.wave_amp) +
                 (1.0 - c.parallax[1]) * camera.center_y()) / tex_h;
    }
    const double span_u = (static_cast<double>(g[4]) / tex_w) * static_cast<double>(c.scale_x);
    const double span_v = (static_cast<double>(g[5]) / tex_h) * static_cast<double>(c.scale_y);

    const std::array<std::array<double, 2>, 4> local{{
        {g[2], g[3]}, {g[2] + g[4], g[3]}, {g[2] + g[4], g[3] + g[5]}, {g[2], g[3] + g[5]}
    }};

    DrawQuad q;
    q.image = c.image;
    q.repeat = true;
    // 0x435c70 + 0x4b2fa0: cWaterCaustic uses drawMode 3 (D3DBLEND_DESTCOLOR, D3DBLEND_SRCCOLOR).
    q.modulate2x = true;
    for (std::size_t j = 0; j < 4; ++j) {
        const double wx = g[0] + local[j][0];
        const double wy = g[1] + local[j][1];
        auto& v = q.vertices[j];
        v.x = static_cast<float>((wx - camera.center_x() * c.parallax[0]) * camera.zoom() + 400.0);
        v.y = static_cast<float>((wy - camera.center_y() * c.parallax[1]) * camera.zoom() + 300.0);
        const bool right = (j == 1 || j == 2);
        const bool bottom = (j == 2 || j == 3);
        v.u = static_cast<float>(off_u + (right != c.mirror_x ? span_u : 0.0));
        v.v = static_cast<float>(off_v + (bottom != c.mirror_y ? span_v : 0.0));
        v.color = c.color[j];
    }
    return q;
}

float eval_3stop(const std::array<float, 3>& stops, float t, float split_t) {
    if (split_t <= 0.0001f) return stops[1] + (stops[2] - stops[1]) * t;
    if (split_t >= 0.9999f) return stops[0] + (stops[1] - stops[0]) * t;
    if (t <= split_t) {
        const float u = t / split_t;
        return stops[0] + (stops[1] - stops[0]) * u;
    }
    const float u = (t - split_t) / (1.0f - split_t);
    return stops[1] + (stops[2] - stops[1]) * u;
}

ParticleShape make_point_shape(float x, float y) {
    ParticleShape s;
    s.type = 0;
    s.x = x;
    s.y = y;
    return s;
}

ParticleShape make_line_shape(float x, float y, float dx, float dy) {
    ParticleShape s;
    s.type = 1;
    s.x = x;
    s.y = y;
    s.dx = dx;
    s.dy = dy;
    return s;
}

ParticleShape make_disc_shape(float cx, float cy, float r_min, float r_max, float sx = 1.0f, float sy = 1.0f) {
    ParticleShape s;
    s.type = 5;
    s.x = cx;
    s.y = cy;
    s.r_min = r_min;
    s.r_max = r_max;
    s.sx = sx;
    s.sy = sy;
    return s;
}

constexpr std::array<const char*, 14> kNamedFxFiles = {
    "data/fx/bubble_big.gif",      // 0
    "data/fx/bubble_small.gif",    // 1
    "data/fx/bomb_spark.gif",      // 2
    "data/fx/bomb_dust.gif",       // 3
    "data/fx/bomb_cloud.jpg",      // 4
    "data/fx/dark_bomb_spark.gif", // 5
    "data/fx/wood1.gif",           // 6
    "data/fx/wood2.gif",           // 7
    "data/fx/wood3.gif",           // 8
    "data/fx/rocks1.gif",          // 9
    "data/fx/rocks2.gif",          // 10
    "data/fx/rocks3.gif",          // 11
    "data/fx/rocks4.gif",          // 12
    "data/fx/rocks5.gif",          // 13
};

constexpr std::array<const char*, 14> kNamedFxKeys = {
    "bubble_big", "bubble_small", "bomb_spark", "bomb_dust", "bomb_cloud",
    "dark_bomb_spark", "wood1", "wood2", "wood3",
    "rocks1", "rocks2", "rocks3", "rocks4", "rocks5",
};

// Exact binary ParticleTemplate factories from 0x42ca60 (recon/m4_evidence.md).
ParticleTemplate make_tmpl_bubble(const std::shared_ptr<const Image>& img) {
    // DAT_0062b8a4 / DAT_0062b8a8
    ParticleTemplate t;
    t.flags = 0x95; // 0x01 | 0x04 | 0x10 | 0x80
    t.drag = 1.0f;
    t.gx = 0.0f;
    t.gy = -0.02f;
    t.split_t = 0.7f;
    t.scale = {0.0f, 2.1f, 3.0f};
    t.r = {255.0f, 255.0f, 255.0f};
    t.g = {255.0f, 255.0f, 255.0f};
    t.b = {255.0f, 255.0f, 255.0f};
    t.a = {255.0f, 255.0f, 0.0f};
    t.sin_period_ms = 200;
    t.sin_amp = 0.05f;
    t.image = img;
    return t;
}

ParticleTemplate make_tmpl_spike1_spark(const std::shared_ptr<const Image>& img) {
    // DAT_0062b920
    ParticleTemplate t;
    t.flags = 0x17; // additive + scale + colorize
    t.drag = 1.0f;
    t.split_t = 0.1f;
    t.scale = {0.0f, 0.1f, 1.0f};
    t.r = {255.0f, 255.0f, 255.0f};
    t.g = {200.0f, 200.0f, 0.0f};
    t.b = {32.0f, 32.0f, 0.0f};
    t.a = {0.0f, 255.0f, 0.0f};
    t.image = img;
    return t;
}

ParticleTemplate make_tmpl_spike1_dust(const std::shared_ptr<const Image>& img) {
    // DAT_0062b924
    ParticleTemplate t;
    t.flags = 0x1f; // additive + scale + rot + colorize
    t.drag = 1.0f;
    t.split_t = 0.5f;
    t.scale = {0.3f, 0.5f, 0.7f};
    t.r = {255.0f, 255.0f, 255.0f};
    t.g = {200.0f, 200.0f, 0.0f};
    t.b = {32.0f, 32.0f, 0.0f};
    t.a = {0.0f, 150.0f, 0.0f};
    t.image = img;
    return t;
}

ParticleTemplate make_tmpl_spike2_spark(const std::shared_ptr<const Image>& img) {
    // DAT_0062b928
    ParticleTemplate t;
    t.flags = 0x1f;
    t.drag = 1.0f;
    t.split_t = 0.5f;
    t.scale = {0.0f, 0.5f, 1.0f};
    t.r = {255.0f, 255.0f, 255.0f};
    t.g = {200.0f, 200.0f, 0.0f};
    t.b = {32.0f, 32.0f, 0.0f};
    t.a = {0.0f, 255.0f, 0.0f};
    t.image = img;
    return t;
}

ParticleTemplate make_tmpl_spike2_cloud(const std::shared_ptr<const Image>& img) {
    // DAT_0062b92c
    ParticleTemplate t;
    t.flags = 0x1f;
    t.drag = 1.0f;
    t.split_t = 0.5f;
    t.scale = {0.0f, 0.25f, 0.5f};
    t.r = {255.0f, 255.0f, 255.0f};
    t.g = {200.0f, 200.0f, 0.0f};
    t.b = {32.0f, 32.0f, 0.0f};
    t.a = {0.0f, 128.0f, 0.0f};
    t.image = img;
    return t;
}

ParticleTemplate make_tmpl_spike2_dust(const std::shared_ptr<const Image>& img) {
    // DAT_0062b930
    ParticleTemplate t;
    t.flags = 0x1d; // normal + scale + rot + colorize
    t.drag = 0.98f;
    t.split_t = 0.3f;
    t.scale = {0.0f, 0.5f, 1.0f};
    t.r = {255.0f, 180.0f, 0.0f};
    t.g = {180.0f, 128.0f, 0.0f};
    t.b = {0.0f, 0.0f, 0.0f};
    t.a = {255.0f, 255.0f, 0.0f};
    t.image = img;
    return t;
}

ParticleTemplate make_tmpl_effect_glow(const std::shared_ptr<const Image>& img) {
    // DAT_0062b934
    ParticleTemplate t;
    t.flags = 0x1f; // additive + scale + rot + colorize
    t.drag = 0.98f;
    t.split_t = 0.2f;
    t.scale = {0.4f, 0.48f, 0.8f};
    t.r = {255.0f, 255.0f, 255.0f};
    t.g = {200.0f, 200.0f, 0.0f};
    t.b = {32.0f, 32.0f, 0.0f};
    t.a = {0.0f, 64.0f, 0.0f};
    t.image = img;
    return t;
}

ParticleTemplate make_tmpl_effect_smoke(const std::shared_ptr<const Image>& img) {
    // DAT_0062b938
    ParticleTemplate t;
    t.flags = 0x1d; // normal + scale + rot + colorize
    t.drag = 1.0f;
    t.split_t = 0.2f;
    t.scale = {0.5f, 0.7f, 1.5f};
    t.r = {128.0f, 128.0f, 64.0f};
    t.g = {64.0f, 96.0f, 64.0f};
    t.b = {0.0f, 64.0f, 64.0f};
    t.a = {0.0f, 128.0f, 0.0f};
    t.image = img;
    return t;
}

} // namespace

ParticlePool::ParticlePool(std::uint32_t visual_seed)
    : rng_(visual_seed == 0 ? 1u : visual_seed), particles_(kMaxParticles) {}

void ParticlePool::load_assets(const AssetSource& assets) {
    for (std::size_t i = 0; i < kNamedFxFiles.size(); ++i) {
        named_fx_[i] = try_load_fx(assets, kNamedFxFiles[i]);
    }
    preset_images_[static_cast<std::size_t>(ParticlePreset::BubbleSmall)] = fx_image("bubble_small");
    preset_images_[static_cast<std::size_t>(ParticlePreset::BubbleBig)] = fx_image("bubble_big");
    preset_images_[static_cast<std::size_t>(ParticlePreset::EffectGlow)] = fx_image("bomb_dust");
    preset_images_[static_cast<std::size_t>(ParticlePreset::EffectSpark)] = fx_image("bomb_spark");
    preset_images_[static_cast<std::size_t>(ParticlePreset::BombExplosion)] = fx_image("bomb_cloud");
    preset_images_[static_cast<std::size_t>(ParticlePreset::MineBlast)] = fx_image("bomb_spark");
    preset_images_[static_cast<std::size_t>(ParticlePreset::SpikeGlow)] = fx_image("bomb_spark");
    preset_images_[static_cast<std::size_t>(ParticlePreset::TrapTrail)] = fx_image("bomb_dust");
    preset_images_[static_cast<std::size_t>(ParticlePreset::WoodDebris)] = fx_image("wood1");
    preset_images_[static_cast<std::size_t>(ParticlePreset::StoneDebris)] = fx_image("rocks1");
}

const std::shared_ptr<const Image>& ParticlePool::fx_image(const std::string& name) const {
    static const std::shared_ptr<const Image> kNull;
    for (std::size_t i = 0; i < kNamedFxKeys.size(); ++i) {
        if (name == kNamedFxKeys[i]) return named_fx_[i];
    }
    return kNull;
}

void ParticlePool::reset() {
    for (auto& p : particles_) p.active = false;
    for (auto& e : emitters_) e.accum = 0.0f;
}

std::uint32_t ParticlePool::next_rng() {
    rng_ = rng_ * 0x343fdU + 0x269ec3U;
    return (rng_ >> 16) & 0x7fffU;
}

float ParticlePool::rand_unit() {
    return static_cast<float>(next_rng() % 10000U) / 10000.0f;
}

void ParticlePool::sample_shape(const ParticleShape& s, float& out_x, float& out_y) {
    // 0x432890: Shape::Sample
    switch (s.type) {
    case 0:
        out_x = s.x;
        out_y = s.y;
        return;
    case 1: {
        const float t = rand_unit();
        out_x = s.x + t * s.dx;
        out_y = s.y + t * s.dy;
        return;
    }
    case 5: {
        float dx = rand_unit() - 0.5f;
        float dy = rand_unit() - 0.5f;
        const float len = std::sqrt(dx * dx + dy * dy);
        if (len > 0.001f) {
            dx /= len;
            dy /= len;
        }
        const float r = (s.r_min == s.r_max) ? s.r_max : (s.r_min + (s.r_max - s.r_min) * rand_unit());
        out_x = s.x + dx * r * s.sx;
        out_y = s.y + dy * r * s.sy;
        return;
    }
    default:
        out_x = s.x;
        out_y = s.y;
        return;
    }
}

void ParticlePool::add_continuous_emitter(ParticlePreset preset, float x, float y,
                                          std::size_t layer, std::size_t original_index,
                                          float rate_hz) {
    if (emitters_.size() >= kMaxEmitters) return;
    ParticleEmitter e;
    e.active = true;
    e.continuous = true;
    e.layer = layer;
    e.original_index = original_index;
    e.pos_shape = make_point_shape(x, y);
    e.rate_hz = std::max(0.0f, rate_hz);
    e.use_preset_fallback = true;
    e.preset = preset;
    emitters_.push_back(std::move(e));
}

void ParticlePool::add_template_emitter(const ParticleTemplate& tmpl, const ParticleShape& pos_shape,
                                        const ParticleShape& vel_shape, std::uint32_t base_life_ms,
                                        std::uint32_t rand_life_ms, std::size_t layer,
                                        std::size_t original_index, float rate_hz) {
    if (emitters_.size() >= kMaxEmitters) return;
    ParticleEmitter e;
    e.active = true;
    e.continuous = true;
    e.layer = layer;
    e.original_index = original_index;
    e.tmpl = tmpl;
    e.pos_shape = pos_shape;
    e.vel_shape = vel_shape;
    e.base_life_ms = base_life_ms;
    e.rand_life_ms = rand_life_ms;
    e.rate_hz = std::max(0.0f, rate_hz);
    e.use_preset_fallback = false;
    emitters_.push_back(std::move(e));
}

void ParticlePool::spawn_from_template(const ParticleTemplate& tmpl, const ParticleShape& pos_shape,
                                       const ParticleShape& vel_shape, std::uint32_t base_life_ms,
                                       std::uint32_t rand_life_ms, std::size_t layer,
                                       std::size_t original_index) {
    ParticleInstance* slot = nullptr;
    for (auto& p : particles_) {
        if (!p.active) {
            slot = &p;
            break;
        }
    }
    if (!slot) return;

    ParticleInstance p;
    p.active = true;
    p.layer = layer;
    p.original_index = original_index;
    p.tmpl = tmpl;
    sample_shape(pos_shape, p.x, p.y);
    sample_shape(vel_shape, p.vx, p.vy);
    const std::uint32_t extra = (rand_life_ms > 0) ? (next_rng() % rand_life_ms) : 0U;
    p.lifetime_ms = std::max<std::uint32_t>(10U, base_life_ms + extra);
    if ((tmpl.flags & 0x08U) != 0) {
        p.rotation = rand_unit() * 6.2831855f;
        p.angular_vel = (rand_unit() - 0.5f) * 0.16f;
    }
    *slot = std::move(p);
}

void ParticlePool::spawn_one(ParticlePreset preset, float x, float y, std::size_t layer,
                             std::size_t original_index) {
    switch (preset) {
    case ParticlePreset::BubbleSmall:
        spawn_from_template(make_tmpl_bubble(fx_image("bubble_small")),
                            make_disc_shape(x, y, 0.0f, 24.0f),
                            make_disc_shape(0.0f, -0.7f, 0.0f, 0.5f),
                            700, 500, layer, original_index);
        break;
    case ParticlePreset::BubbleBig:
        spawn_from_template(make_tmpl_bubble(fx_image("bubble_big")),
                            make_disc_shape(x, y, 0.0f, 24.0f),
                            make_disc_shape(0.0f, -0.7f, 0.0f, 0.5f),
                            700, 500, layer, original_index);
        break;
    case ParticlePreset::EffectGlow:
        spawn_from_template(make_tmpl_effect_glow(fx_image("bomb_dust")),
                            make_disc_shape(x, y, 0.0f, 32.0f, 1.0f, 0.3f),
                            make_point_shape(0.0f, 0.0f),
                            500, 500, layer, original_index);
        break;
    case ParticlePreset::EffectSpark:
        spawn_from_template(make_tmpl_effect_smoke(fx_image("bomb_dust")),
                            make_disc_shape(x, y, 0.0f, 64.0f, 1.0f, 0.3f),
                            make_point_shape(0.0f, -2.0f),
                            1000, 1000, layer, original_index);
        break;
    case ParticlePreset::SpikeGlow:
        spawn_from_template(make_tmpl_spike1_spark(fx_image("bomb_spark")),
                            make_disc_shape(x, y, 0.0f, 16.0f),
                            make_disc_shape(0.0f, -1.0f, 0.0f, 0.5f),
                            200, 100, layer, original_index);
        break;
    case ParticlePreset::TrapTrail: {
        // 0x4499e0: DAT_0062b93c orange fire trail
        ParticleTemplate t;
        t.flags = 0x1f;
        t.drag = 0.99f;
        t.split_t = 0.1f;
        t.scale = {0.25f, 0.5f, 0.2f};
        t.r = {255.0f, 128.0f, 0.0f};
        t.g = {128.0f, 64.0f, 0.0f};
        t.b = {0.0f, 32.0f, 0.0f};
        t.a = {255.0f, 255.0f, 255.0f};
        t.image = fx_image("bomb_dust");
        spawn_from_template(t, make_disc_shape(x, y, 0.0f, 8.0f),
                            make_disc_shape(0.0f, 0.0f, 0.0f, 1.0f),
                            300, 100, layer, original_index);
        break;
    }
    case ParticlePreset::BombExplosion:
    case ParticlePreset::MineBlast: {
        // 0x429b00 case 4: DAT_0062b8b8 fire dust + DAT_0062b8b0 smoke + DAT_0062b8b4 sparks
        ParticleTemplate t;
        t.flags = 0x1d;
        t.drag = 0.98f;
        t.split_t = 0.3f;
        t.scale = {0.0f, 1.0f, 2.0f};
        t.r = {255.0f, 180.0f, 0.0f};
        t.g = {180.0f, 128.0f, 0.0f};
        t.b = {0.0f, 0.0f, 0.0f};
        t.a = {255.0f, 255.0f, 0.0f};
        t.image = fx_image("bomb_dust");
        spawn_from_template(t, make_disc_shape(x, y, 0.0f, 8.0f),
                            make_disc_shape(0.0f, -1.1f, 0.0f, 1.0f),
                            800, 200, layer, original_index);
        break;
    }
    case ParticlePreset::WoodDebris: {
        // 0x429b00 case 1: DAT_0062b884/888/88c wood1..3
        static const char* kWoods[3] = {"wood1", "wood2", "wood3"};
        ParticleTemplate t;
        t.flags = 0x1d;
        t.drag = 1.0f;
        t.gy = 0.1f;
        t.split_t = 0.95f;
        t.scale = {0.5f, 0.5f, 0.0f};
        t.a = {255.0f, 255.0f, 0.0f};
        t.image = fx_image(kWoods[next_rng() % 3U]);
        spawn_from_template(t, make_disc_shape(x, y, 0.0f, 20.0f),
                            make_disc_shape(0.0f, -2.0f, 1.0f, 2.0f),
                            700, 500, layer, original_index);
        break;
    }
    case ParticlePreset::StoneDebris: {
        // 0x429b00 case 2: DAT_0062b868..878 rocks1..5
        static const char* kRocks[5] = {"rocks1", "rocks2", "rocks3", "rocks4", "rocks5"};
        ParticleTemplate t;
        t.flags = 0x1d;
        t.drag = 1.0f;
        t.gy = 0.1f;
        t.split_t = 0.95f;
        t.scale = {0.5f, 0.5f, 0.0f};
        t.a = {255.0f, 255.0f, 0.0f};
        t.image = fx_image(kRocks[next_rng() % 5U]);
        spawn_from_template(t, make_disc_shape(x, y, 0.0f, 20.0f),
                            make_disc_shape(0.0f, -2.0f, 1.0f, 2.0f),
                            700, 500, layer, original_index);
        break;
    }
    }
}

void ParticlePool::spawn_burst(ParticlePreset preset, float x, float y, std::size_t layer,
                               std::size_t original_index) {
    if (preset == ParticlePreset::BombExplosion || preset == ParticlePreset::MineBlast) {
        // 0x429b00 case 4: multi-layer explosion (fire dust + cloud + sparks + bright flash)
        ParticleTemplate dust;
        dust.flags = 0x1d;
        dust.drag = 0.98f;
        dust.split_t = 0.3f;
        dust.scale = {0.0f, 1.0f, 2.0f};
        dust.r = {255.0f, 180.0f, 0.0f};
        dust.g = {180.0f, 128.0f, 0.0f};
        dust.b = {0.0f, 0.0f, 0.0f};
        dust.a = {255.0f, 255.0f, 0.0f};
        dust.image = fx_image("bomb_dust");

        ParticleTemplate cloud;
        cloud.flags = 0x1f; // additive
        cloud.drag = 1.0f;
        cloud.split_t = 0.3f;
        cloud.scale = {0.2f, 1.0f, 2.0f};
        cloud.r = {180.0f, 180.0f, 180.0f};
        cloud.g = {140.0f, 140.0f, 140.0f};
        cloud.b = {80.0f, 80.0f, 80.0f};
        cloud.a = {0.0f, 255.0f, 0.0f};
        cloud.image = fx_image("bomb_cloud");

        ParticleTemplate spark;
        spark.flags = 0x1b; // additive
        spark.drag = 0.99f;
        spark.split_t = 0.5f;
        spark.scale = {1.0f, 1.0f, 1.0f};
        spark.r = {255.0f, 255.0f, 255.0f};
        spark.g = {200.0f, 0.0f, 200.0f};
        spark.b = {0.0f, 0.0f, 0.0f};
        spark.a = {255.0f, 0.0f, 0.0f};
        spark.image = fx_image("bomb_spark");

        ParticleTemplate flash;
        flash.flags = 0x1f; // additive
        flash.drag = 1.0f;
        flash.split_t = 0.3f;
        flash.scale = {5.0f, 2.5f, 0.0f};
        flash.r = {255.0f, 255.0f, 255.0f};
        flash.g = {200.0f, 200.0f, 200.0f};
        flash.b = {180.0f, 180.0f, 128.0f};
        flash.a = {0.0f, 255.0f, 0.0f};
        flash.image = fx_image("bomb_cloud");

        for (int i = 0; i < 4; ++i) {
            spawn_from_template(dust, make_disc_shape(x, y, 0.0f, 8.0f),
                                make_disc_shape(0.0f, -1.1f, 0.0f, 1.0f), 800, 200, layer, original_index);
            spawn_from_template(cloud, make_disc_shape(x, y, 0.0f, 8.0f),
                                make_disc_shape(0.0f, -1.1f, 0.0f, 1.0f), 800, 200, layer, original_index);
        }
        for (int i = 0; i < 6; ++i) {
            spawn_from_template(spark, make_disc_shape(x, y, 0.0f, 32.0f),
                                make_disc_shape(0.0f, 0.0f, 1.0f, 3.0f), 800, 200, layer, original_index);
        }
        spawn_from_template(flash, make_point_shape(x, y), make_point_shape(0.0f, 0.0f),
                            200, 0, layer, original_index);
        return;
    }

    if (preset == ParticlePreset::WoodDebris || preset == ParticlePreset::StoneDebris) {
        // 0x429b00 case 1 (wood) / case 2 (stone): chunks + dust (+ spark for stone)
        for (int i = 0; i < 5; ++i) {
            spawn_one(preset, x, y, layer, original_index);
        }
        ParticleTemplate dust;
        dust.flags = 0x1d;
        dust.drag = 0.98f;
        dust.split_t = 0.2f;
        dust.scale = {0.0f, 0.5f, 1.0f};
        dust.r = {255.0f, 255.0f, 255.0f};
        dust.g = {230.0f, 230.0f, 230.0f};
        dust.b = {180.0f, 180.0f, 180.0f};
        dust.a = {0.0f, 128.0f, 0.0f};
        dust.image = fx_image("bomb_dust");
        for (int i = 0; i < 4; ++i) {
            spawn_from_template(dust, make_disc_shape(x, y, 0.0f, 16.0f),
                                make_disc_shape(0.0f, -1.0f, 0.0f, 1.0f), 500, 250, layer, original_index);
        }
        if (preset == ParticlePreset::StoneDebris) {
            ParticleTemplate sp;
            sp.flags = 0x17; // additive
            sp.drag = 1.0f;
            sp.gy = 0.1f;
            sp.split_t = 0.2f;
            sp.scale = {0.0f, 1.0f, 1.0f};
            sp.r = {128.0f, 128.0f, 128.0f};
            sp.g = {128.0f, 128.0f, 128.0f};
            sp.b = {128.0f, 128.0f, 128.0f};
            sp.a = {0.0f, 128.0f, 0.0f};
            sp.image = fx_image("bomb_spark");
            for (int i = 0; i < 3; ++i) {
                spawn_from_template(sp, make_disc_shape(x, y, 0.0f, 16.0f),
                                    make_disc_shape(0.0f, -1.0f, 0.0f, 1.0f), 500, 250, layer, original_index);
            }
        }
        return;
    }

    const std::size_t count = (preset == ParticlePreset::TrapTrail) ? 2 : 6;
    for (std::size_t i = 0; i < count; ++i) {
        spawn_one(preset, x, y, layer, original_index);
    }
}

void ParticlePool::tick() {
    // 0x431f50: cParticleSystem::Update
    for (auto& p : particles_) {
        if (!p.active) continue;
        p.age_ms += 10U;
        if (p.age_ms > p.lifetime_ms) {
            p.active = false;
            continue;
        }
        p.x += p.vx;
        p.y += p.vy;
        if ((p.tmpl.flags & 0x80U) != 0 && p.tmpl.sin_period_ms > 0) {
            const double ang = (static_cast<double>(p.age_ms) * kTwoPiD) /
                               static_cast<double>(p.tmpl.sin_period_ms);
            p.vx += static_cast<float>(std::sin(ang)) * p.tmpl.sin_amp;
        }
        p.vx += p.tmpl.gx;
        p.vy += p.tmpl.gy;
        p.vx *= p.tmpl.drag;
        p.vy *= p.tmpl.drag;
        p.rotation += p.angular_vel;
    }
    for (auto& e : emitters_) {
        if (!e.active || !e.continuous || e.rate_hz <= 0.0f) continue;
        e.accum += e.rate_hz * 0.01f;
        while (e.accum >= 1.0f) {
            e.accum -= 1.0f;
            if (e.use_preset_fallback) {
                spawn_one(e.preset, e.pos_shape.x, e.pos_shape.y, e.layer, e.original_index);
            } else {
                spawn_from_template(e.tmpl, e.pos_shape, e.vel_shape,
                                    e.base_life_ms, e.rand_life_ms, e.layer, e.original_index);
            }
        }
    }
}

std::size_t ParticlePool::active_particle_count() const {
    return static_cast<std::size_t>(std::count_if(
        particles_.begin(), particles_.end(), [](const ParticleInstance& p) { return p.active; }));
}

std::vector<SceneActorQuad> ParticlePool::quads(const Camera& camera) const {
    // 0x431710: cParticleSystem::Draw (3-stop piecewise curves + bit 0x02 additive)
    std::vector<SceneActorQuad> out;
    for (const auto& p : particles_) {
        if (!p.active || !p.tmpl.image || p.tmpl.image->width <= 0 || p.tmpl.image->height <= 0) continue;
        float t = 1.0f;
        if (p.lifetime_ms > 0) {
            const float raw = (static_cast<float>(std::max(1, p.tmpl.loops)) * static_cast<float>(p.age_ms)) /
                              static_cast<float>(p.lifetime_ms);
            t = (p.tmpl.loops > 1) ? std::fmod(raw, 1.0f) : std::clamp(raw, 0.0f, 1.0f);
        }
        const float scale = ((p.tmpl.flags & 0x04U) != 0)
                                ? std::max(0.0f, eval_3stop(p.tmpl.scale, t, p.tmpl.split_t))
                                : 1.0f;
        if (scale <= 0.001f) continue;
        std::array<std::uint8_t, 4> col{255, 255, 255, 255};
        if ((p.tmpl.flags & 0x10U) != 0) {
            col[0] = clamp_u8(static_cast<int>(std::lround(eval_3stop(p.tmpl.r, t, p.tmpl.split_t))));
            col[1] = clamp_u8(static_cast<int>(std::lround(eval_3stop(p.tmpl.g, t, p.tmpl.split_t))));
            col[2] = clamp_u8(static_cast<int>(std::lround(eval_3stop(p.tmpl.b, t, p.tmpl.split_t))));
            col[3] = clamp_u8(static_cast<int>(std::lround(eval_3stop(p.tmpl.a, t, p.tmpl.split_t))));
        }
        if (col[3] == 0) continue;

        const double hw = 0.5 * static_cast<double>(p.tmpl.image->width) * static_cast<double>(scale);
        const double hh = 0.5 * static_cast<double>(p.tmpl.image->height) * static_cast<double>(scale);
        const double c = std::cos(p.rotation);
        const double s = std::sin(p.rotation);
        const std::array<std::array<double, 2>, 4> corners{{{-hw, -hh}, {hw, -hh}, {hw, hh}, {-hw, hh}}};
        DrawQuad q;
        q.image = p.tmpl.image;
        q.additive = (p.tmpl.flags & 0x02U) != 0;
        for (std::size_t j = 0; j < 4; ++j) {
            const double wx = static_cast<double>(p.x) + corners[j][0] * c - corners[j][1] * s;
            const double wy = static_cast<double>(p.y) + corners[j][0] * s + corners[j][1] * c;
            auto& v = q.vertices[j];
            v.x = static_cast<float>((wx - camera.center_x()) * camera.zoom() + 400.0);
            v.y = static_cast<float>((wy - camera.center_y()) * camera.zoom() + 300.0);
            v.u = (j == 1 || j == 2) ? 1.0f : 0.0f;
            v.v = (j == 2 || j == 3) ? 1.0f : 0.0f;
            v.color = col;
        }
        if (quad_visible(q)) out.push_back({std::move(q), p.layer, p.original_index});
    }
    return out;
}

EffectsScene::EffectsScene(const AssetSource& assets, const ObjectScene& objects)
    : particles_(1u) {
    if (objects.links.size() != objects.scene.instances.size()) {
        throw std::runtime_error("Effects link count mismatch");
    }
    particles_.load_assets(assets);
    std::map<std::string, std::shared_ptr<const Image>> image_cache;
    auto load_cached = [&](const std::string& path) -> std::shared_ptr<const Image> {
        if (path.empty()) return nullptr;
        auto& slot = image_cache[path];
        if (!slot) slot = load_map_image(assets, path).image;
        return slot;
    };
    std::uint32_t visual_rng = 1u;

    for (const auto& i : objects.scene.instances) {
        if (i.type != 204 && i.type != 205 && i.type != 206 && i.type != 210 &&
            i.type != 214 && i.type != 1120 && i.type != 1127) {
            continue;
        }
        const auto n = i.original_index;
        if (n >= objects.links.size() || !i.decoded || !i.header || !objects.links[n].layer) {
            if (i.type == 206) continue;
            throw std::runtime_error("Unsupported effect instance identity/layer");
        }
        const std::size_t layer = *objects.links[n].layer;
        const auto& proto = objects.scene.prototypes.at(i.prototype_index);
        const auto flags = scene_prototype_flags(proto);

        if (i.type == 206) {
            // 0x448980: cSpike::PostLoad continuous fire/lava emitters for variants 1 and 2.
            const std::uint8_t variant = tag_u8(i, 145, 0);
            if (variant == 1) {
                const float x0 = i.geometry[0] + i.geometry[2];
                const float y0 = i.geometry[1] + i.geometry[3];
                const float w = i.geometry[4];
                const auto line = make_line_shape(x0, y0, w, 0.0f);
                const auto vel = make_disc_shape(0.0f, -1.0f, 0.0f, 0.5f);
                particles_.add_template_emitter(make_tmpl_spike1_spark(particles_.fx_image("bomb_spark")),
                                                line, vel, 200, 100, layer, n, 20.0f);
                particles_.add_template_emitter(make_tmpl_spike1_dust(particles_.fx_image("bomb_dust")),
                                                line, vel, 400, 100, layer, n, 20.0f);
            } else if (variant == 2) {
                const float cx = i.geometry[0] + i.geometry[2] + i.geometry[4] * 0.5f;
                const float cy = i.geometry[1] + i.geometry[3] + i.geometry[5] * 0.5f;
                const auto pos = make_disc_shape(cx, cy, 0.0f, 24.0f);
                particles_.add_template_emitter(make_tmpl_spike2_spark(particles_.fx_image("bomb_spark")),
                                                pos, make_disc_shape(0.0f, -2.0f, 0.0f, 1.0f),
                                                400, 100, layer, n, 20.0f);
                particles_.add_template_emitter(make_tmpl_spike2_cloud(particles_.fx_image("bomb_cloud")),
                                                pos, make_disc_shape(0.0f, -1.0f, 0.0f, 0.5f),
                                                400, 100, layer, n, 20.0f);
                particles_.add_template_emitter(make_tmpl_spike2_dust(particles_.fx_image("bomb_dust")),
                                                pos, make_disc_shape(0.0f, -2.0f, 0.0f, 1.0f),
                                                400, 100, layer, n, 20.0f);
            }
            continue;
        }

        const auto img = load_cached(proto.image_path);

        if (i.type == 204) {
            SkewTileActor s;
            s.original_index = n;
            s.layer = layer;
            s.geometry = i.geometry;
            s.parallax = objects.scene.layers.at(layer).parallax;
            for (std::size_t c = 0; c < 4; ++c) s.color[c] = corner_color(*i.header, c);
            s.image = img;
            s.mirror_x = (flags & 0x80U) != 0;
            s.mirror_y = (flags & 0x100U) != 0;
            s.repeat = (flags & 0x200U) != 0;
            s.corner_index = tag_u8(i, 79, 0);
            s.period_x_ms = tag_i16(i, 80, 0);
            s.period_y_ms = tag_i16(i, 81, 0);
            s.amp_x = tag_float(i, 82, 0.0f);
            s.amp_y = tag_float(i, 83, 0.0f);
            s.max_x = tag_float(i, 84, 0.0f);
            s.max_y = tag_float(i, 85, 0.0f);
            s.hero_vel_scale = tag_float(i, 86, 0.0f);
            s.hero_repel = tag_float(i, 87, 0.0f);
            s.spring_stiffness = tag_float(i, 88, 0.0f);
            s.force_scale = tag_float(i, 89, 0.0f);
            s.damping = tag_float(i, 90, 0.0f);
            const int sum_period = static_cast<int>(s.period_x_ms) + static_cast<int>(s.period_y_ms);
            if (sum_period > 0) {
                visual_rng = visual_rng * 0x343fdU + 0x269ec3U;
                const std::uint32_t r = (visual_rng >> 16) & 0x7fffU;
                s.initial_timer_ms = (r * static_cast<std::uint32_t>(sum_period)) >> 15;
            }
            s.timer_ms = s.initial_timer_ms;
            skew_tiles_.push_back(std::move(s));
        } else if (i.type == 205) {
            WaterfallActor w;
            w.original_index = n;
            w.layer = layer;
            w.geometry = i.geometry;
            w.parallax = objects.scene.layers.at(layer).parallax;
            for (std::size_t c = 0; c < 4; ++c) w.color[c] = corner_color(*i.header, c);
            w.image = img;
            if (const auto* sec = scene_tag(proto.tags, 13)) {
                w.secondary_image = load_cached(sec->string_value());
            }
            w.mirror_x = (flags & 0x80U) != 0;
            w.mirror_y = (flags & 0x100U) != 0;
            w.additive = (flags & 0x10U) != 0;
            w.angle_rad = (tag_float(i, 92, 0.0f) * kPiF) / 180.0f;
            w.tile_scale_x = tag_float(i, 93, 1.0f);
            w.tile_scale_y = tag_float(i, 94, 1.0f);
            w.period_ms = tag_u16(i, 95, 1000);
            w.mode = tag_u8(i, 96, 0);
            waterfalls_.push_back(std::move(w));
        } else if (i.type == 210) {
            BlinkLightActor b;
            b.original_index = n;
            b.layer = layer;
            b.geometry = i.geometry;
            b.parallax = objects.scene.layers.at(layer).parallax;
            for (std::size_t c = 0; c < 4; ++c) b.base_color[c] = corner_color(*i.header, c);
            for (std::size_t c = 0; c < 4; ++c) {
                if (const auto* at = scene_tag(proto.tags, static_cast<std::uint16_t>(14 + c))) {
                    b.proto_corner_alpha[c] = static_cast<std::uint8_t>(at->unsigned_value() & 0xFFU);
                }
            }
            b.image = img;
            b.mirror_x = (flags & 0x80U) != 0;
            b.mirror_y = (flags & 0x100U) != 0;
            b.additive = (flags & 0x10U) != 0;
            b.phase_ms = tag_i32(i, 53, 0);
            b.period_ms = tag_i32(i, 155, 0);
            b.alpha_amp = tag_u8(i, 156, 0);
            b.timer_ms = 0;
            update_blink_colors(b);
            blink_lights_.push_back(std::move(b));
        } else if (i.type == 1127) {
            WaterCausticActor c;
            c.original_index = n;
            c.layer = layer;
            c.geometry = i.geometry;
            c.parallax = objects.scene.layers.at(layer).parallax;
            for (std::size_t k = 0; k < 4; ++k) c.color[k] = corner_color(*i.header, k);
            c.image = img;
            c.mirror_x = (flags & 0x80U) != 0;
            c.mirror_y = (flags & 0x100U) != 0;
            c.initial_phase_ms = tag_i32(i, 53, 0);
            c.timer_ms = c.initial_phase_ms;
            c.period_ms = tag_i32(i, 95, 0);
            c.wave_amp = tag_u16(i, 54, 0);
            c.scale_x = tag_float(i, 93, 1.0f);
            c.scale_y = tag_float(i, 94, 1.0f);
            water_caustics_.push_back(std::move(c));
        } else if (i.type == 1120) {
            // 0x456570: cBubbleSource::PostLoad (3 continuous emitters, mirror_y flips vertical velocity)
            BubbleSourceActor b;
            b.original_index = n;
            b.layer = layer;
            b.position = {i.geometry[0], i.geometry[1]};
            b.bounds = {i.geometry[2], i.geometry[3], i.geometry[4], i.geometry[5]};
            b.x = i.geometry[0] + i.geometry[2] + i.geometry[4] * 0.5f;
            b.y = i.geometry[1] + i.geometry[3] + i.geometry[5] * 0.5f;
            bubble_sources_.push_back(b);
            const float vy = ((flags & 0x100U) != 0) ? 0.7f : -0.7f;
            const auto pos = make_disc_shape(b.x, b.y, 0.0f, 24.0f);
            const auto vel = make_disc_shape(0.0f, vy, 0.0f, 0.5f);
            const auto t_big = make_tmpl_bubble(particles_.fx_image("bubble_big"));
            const auto t_small = make_tmpl_bubble(particles_.fx_image("bubble_small"));
            particles_.add_template_emitter(t_big, pos, vel, 700, 500, layer, n, 20.0f);
            particles_.add_template_emitter(t_small, pos, vel, 700, 500, layer, n, 20.0f);
            particles_.add_template_emitter(t_big, pos, vel, 700, 500, layer, n, 20.0f);
        } else if (i.type == 214) {
            // 0x42aac0: cEffectSource::PostLoad (kind 0: DAT_0062b934 glow + DAT_0062b938 smoke)
            EffectSourceActor e;
            e.original_index = n;
            e.layer = layer;
            e.x = i.geometry[0] + i.geometry[2] + i.geometry[4] * 0.5f;
            e.y = i.geometry[1] + i.geometry[3] + i.geometry[5] * 0.5f;
            e.effect_kind = tag_u8(i, 145, 0);
            effect_sources_.push_back(e);
            if (e.effect_kind == 0) {
                particles_.add_template_emitter(make_tmpl_effect_glow(particles_.fx_image("bomb_dust")),
                                                make_disc_shape(e.x, e.y, 0.0f, 32.0f, 1.0f, 0.3f),
                                                make_point_shape(0.0f, 0.0f),
                                                500, 500, layer, n, 50.0f);
                particles_.add_template_emitter(make_tmpl_effect_smoke(particles_.fx_image("bomb_dust")),
                                                make_disc_shape(e.x, e.y, 0.0f, 64.0f, 1.0f, 0.3f),
                                                make_point_shape(0.0f, -2.0f),
                                                1000, 1000, layer, n, 20.0f);
            }
        }
    }
}

void EffectsScene::reset() {
    for (auto& s : skew_tiles_) {
        s.timer_ms = s.initial_timer_ms;
        s.vel_x = 0.0f;
        s.vel_y = 0.0f;
        s.disp_x = 0.0f;
        s.disp_y = 0.0f;
    }
    for (auto& w : waterfalls_) w.timer_ms = 0;
    for (auto& b : blink_lights_) {
        b.timer_ms = 0;
        update_blink_colors(b);
    }
    for (auto& c : water_caustics_) c.timer_ms = c.initial_phase_ms;
    particles_.reset();
}

void EffectsScene::tick(const CollisionVec& hero_pos, const CollisionVec& hero_vel,
                        const CollisionBounds& hero_bounds) {
    const float hx0 = hero_pos.x + hero_bounds.x;
    const float hy0 = hero_pos.y + hero_bounds.y;
    const float hx1 = hx0 + hero_bounds.width;
    const float hy1 = hy0 + hero_bounds.height;
    const float hcx = hx0 + hero_bounds.width * 0.5f;
    const float hcy = hy0 + hero_bounds.height * 0.5f;

    for (auto& s : skew_tiles_) {
        s.timer_ms += 10U;
        if (s.max_x == 0.0f && s.max_y == 0.0f) continue;

        float fx = 0.0f, fy = 0.0f;
        const float sx0 = s.geometry[0] + s.geometry[2];
        const float sy0 = s.geometry[1] + s.geometry[3];
        const float sx1 = sx0 + s.geometry[4];
        const float sy1 = sy0 + s.geometry[5];
        if (sx0 < hx1 && hx0 < sx1 && sy0 < hy1 && hy0 < sy1) {
            fx = s.hero_vel_scale * hero_vel.x;
            fy = s.hero_vel_scale * hero_vel.y;
            const float scx = sx0 + s.geometry[4] * 0.5f;
            const float scy = sy0 + s.geometry[5] * 0.5f;
            fx += (scx <= hcx) ? -s.hero_repel : s.hero_repel;
            fy += (scy <= hcy) ? -s.hero_repel : s.hero_repel;
        }
        s.vel_x += s.force_scale * (fx - s.spring_stiffness * s.disp_x);
        s.vel_y += s.force_scale * (fy - s.spring_stiffness * s.disp_y);
        s.disp_x = std::clamp(s.disp_x + s.vel_x, -s.max_x, s.max_x);
        s.disp_y = std::clamp(s.disp_y + s.vel_y, -s.max_y, s.max_y);
        s.vel_x *= s.damping;
        s.vel_y *= s.damping;
    }

    for (auto& w : waterfalls_) w.timer_ms += 10U;
    for (auto& b : blink_lights_) {
        b.timer_ms += 10U;
        update_blink_colors(b);
    }
    for (auto& c : water_caustics_) {
        if (c.period_ms > 0) {
            const std::int32_t wrap = c.period_ms * 2;
            c.timer_ms = (c.timer_ms + 10) % wrap;
        }
    }
    particles_.tick();
}

void EffectsScene::spawn_burst(ParticlePreset preset, float x, float y, std::size_t layer,
                               std::size_t original_index) {
    particles_.spawn_burst(preset, x, y, layer, original_index);
}

std::vector<SceneActorQuad> EffectsScene::quads(const Camera& camera) const {
    std::vector<SceneActorQuad> out;
    for (const auto& s : skew_tiles_) {
        if (!s.image) continue;
        auto q = build_skew_quad(s, camera);
        if (quad_visible(q)) out.push_back({std::move(q), s.layer, s.original_index});
    }
    for (const auto& w : waterfalls_) {
        append_waterfall_quads(w, camera, out);
    }
    for (const auto& b : blink_lights_) {
        if (!b.image) continue;
        StaticSprite sp;
        sp.image = b.image;
        sp.geometry = b.geometry;
        sp.parallax = b.parallax;
        sp.color = b.current_color;
        sp.mirror_x = b.mirror_x;
        sp.mirror_y = b.mirror_y;
        auto q = make_static_quad(sp, camera);
        q.additive = b.additive;
        if (quad_visible(q)) out.push_back({std::move(q), b.layer, b.original_index});
    }
    for (const auto& c : water_caustics_) {
        if (!c.image || c.period_ms == 0) continue;
        auto q = build_caustic_quad(c, camera);
        if (quad_visible(q)) out.push_back({std::move(q), c.layer, c.original_index});
    }
    for (auto& pq : particles_.quads(camera)) {
        out.push_back(std::move(pq));
    }
    return out;
}

} // namespace ag
