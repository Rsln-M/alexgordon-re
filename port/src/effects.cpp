#include "alexgordon/effects.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>

namespace ag {
namespace {

constexpr double kPi = 3.14159265358979323846;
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

void update_blink_colors(BlinkLightActor& b) {
    float osc = 1.0f;
    if (b.period_ms != 0) {
        const double angle = (static_cast<double>(static_cast<std::uint32_t>(b.timer_ms)) * kPi) /
                             static_cast<double>(b.period_ms);
        osc = static_cast<float>(std::sin(angle)) * 0.5f + 0.5f;
    }
    const double mod_angle = (static_cast<double>(static_cast<std::uint32_t>(b.timer_ms)) * kPi) /
                             1000.0;
    const float mod_osc = static_cast<float>(std::sin(mod_angle)) * 0.5f + 0.5f;
    const int scale = 255 - static_cast<int>(std::lround(static_cast<float>(b.alpha_amp) * mod_osc));
    const int clamped_scale = std::clamp(scale, 0, 255);
    (void)osc;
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
    unsigned c1 = (c0 + 1U) & 3U;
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

DrawQuad build_waterfall_quad(const WaterfallActor& w, const Camera& camera) {
    const auto& g = w.geometry;
    const double tex_w = (w.image && w.image->width > 0) ? w.image->width : 1.0;
    const double tex_h = (w.image && w.image->height > 0) ? w.image->height : 1.0;
    const double span_u = (static_cast<double>(w.tile_scale_x) * g[4]) / tex_w;
    const double span_v = (static_cast<double>(w.tile_scale_y) * g[5]) / tex_h;

    double off_u = 0.0, off_v = 0.0;
    if (w.period_ms != 0) {
        const double c = std::cos(w.angle_rad);
        const double s = std::sin(w.angle_rad);
        if (std::abs(c) > 0.001) {
            off_u = (static_cast<double>(w.timer_ms) * c) / static_cast<double>(w.period_ms);
        }
        if (std::abs(s) > 0.001) {
            off_v = (static_cast<double>(w.timer_ms) * s) / static_cast<double>(w.period_ms);
        }
    }

    const double angle = static_cast<double>(g[6]) * kPi / 180.0;
    const double cosine = std::cos(angle);
    const double sine = std::sin(angle);
    const std::array<std::array<double, 2>, 4> local{{
        {g[2], g[3]}, {g[2] + g[4], g[3]}, {g[2] + g[4], g[3] + g[5]}, {g[2], g[3] + g[5]}
    }};

    DrawQuad q;
    q.image = w.image;
    q.repeat = true;
    q.additive = w.additive;
    for (std::size_t j = 0; j < 4; ++j) {
        const double wx = g[0] + local[j][0] * cosine + local[j][1] * sine;
        const double wy = g[1] - local[j][0] * sine + local[j][1] * cosine;
        auto& v = q.vertices[j];
        v.x = static_cast<float>((wx - camera.center_x() * w.parallax[0]) * camera.zoom() + 400.0);
        v.y = static_cast<float>((wy - camera.center_y() * w.parallax[1]) * camera.zoom() + 300.0);
        const bool right = (j == 1 || j == 2);
        const bool bottom = (j == 2 || j == 3);
        v.u = static_cast<float>(off_u + (right != w.mirror_x ? span_u : 0.0));
        v.v = static_cast<float>(off_v + (bottom != w.mirror_y ? span_v : 0.0));
        v.color = w.color[j];
    }
    return q;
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

} // namespace

ParticlePool::ParticlePool(std::uint32_t visual_seed)
    : rng_(visual_seed == 0 ? 1u : visual_seed), particles_(kMaxParticles) {}

void ParticlePool::load_assets(const AssetSource& assets) {
    preset_images_[static_cast<std::size_t>(ParticlePreset::BubbleSmall)] =
        try_load_fx(assets, "data/fx/bubble_small.gif");
    preset_images_[static_cast<std::size_t>(ParticlePreset::BubbleBig)] =
        try_load_fx(assets, "data/fx/bubble_big.gif");
    preset_images_[static_cast<std::size_t>(ParticlePreset::EffectGlow)] =
        try_load_fx(assets, "data/fx/glow_spot.gif");
    preset_images_[static_cast<std::size_t>(ParticlePreset::EffectSpark)] =
        try_load_fx(assets, "data/fx/firework_spark.gif");
    preset_images_[static_cast<std::size_t>(ParticlePreset::BombExplosion)] =
        try_load_fx(assets, "data/fx/bomb_cloud.jpg");
    preset_images_[static_cast<std::size_t>(ParticlePreset::MineBlast)] =
        try_load_fx(assets, "data/fx/bomb_spark.gif");
    preset_images_[static_cast<std::size_t>(ParticlePreset::SpikeGlow)] =
        try_load_fx(assets, "data/fx/bonus_glow.gif");
    preset_images_[static_cast<std::size_t>(ParticlePreset::TrapTrail)] =
        try_load_fx(assets, "data/fx/rocket_spark.gif");
    preset_images_[static_cast<std::size_t>(ParticlePreset::WoodDebris)] =
        try_load_fx(assets, "data/fx/wood1.gif");
    preset_images_[static_cast<std::size_t>(ParticlePreset::StoneDebris)] =
        try_load_fx(assets, "data/fx/rocks1.gif");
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

void ParticlePool::add_continuous_emitter(ParticlePreset preset, float x, float y,
                                          std::size_t layer, std::size_t original_index,
                                          float rate_hz) {
    if (emitters_.size() >= kMaxEmitters) return;
    ParticleEmitter e;
    e.active = true;
    e.continuous = true;
    e.preset = preset;
    e.x = x;
    e.y = y;
    e.layer = layer;
    e.original_index = original_index;
    e.rate_hz = std::max(0.0f, rate_hz);
    emitters_.push_back(e);
}

void ParticlePool::spawn_one(ParticlePreset preset, float x, float y, std::size_t layer,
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
    p.image = preset_images_[static_cast<std::size_t>(preset)];
    p.x = x;
    p.y = y;
    const float r0 = rand_unit();
    const float r1 = rand_unit();

    switch (preset) {
    case ParticlePreset::BubbleSmall:
    case ParticlePreset::BubbleBig:
        p.vx = (r0 - 0.5f) * 0.6f;
        p.vy = -0.8f - r1 * 0.8f;
        p.gravity = -0.01f;
        p.drag = 0.995f;
        p.scale_start = preset == ParticlePreset::BubbleBig ? 0.8f : 0.6f;
        p.scale_end = 1.0f;
        p.alpha_start = 220.0f;
        p.alpha_end = 0.0f;
        p.lifetime_ms = 500 + static_cast<std::uint32_t>(r0 * 200.0f);
        break;
    case ParticlePreset::EffectGlow:
        p.additive = true;
        p.vx = (r0 - 0.5f) * 0.4f;
        p.vy = (r1 - 0.5f) * 0.4f;
        p.scale_start = 0.7f;
        p.scale_end = 1.2f;
        p.alpha_start = 180.0f;
        p.alpha_end = 0.0f;
        p.lifetime_ms = 500;
        break;
    case ParticlePreset::EffectSpark:
    case ParticlePreset::SpikeGlow:
    case ParticlePreset::TrapTrail:
        p.additive = true;
        p.vx = (r0 - 0.5f) * 2.0f;
        p.vy = -0.5f - r1 * 1.5f;
        p.gravity = 0.02f;
        p.scale_start = 0.8f;
        p.scale_end = 0.2f;
        p.alpha_start = 255.0f;
        p.alpha_end = 0.0f;
        p.lifetime_ms = 350 + static_cast<std::uint32_t>(r0 * 250.0f);
        break;
    case ParticlePreset::BombExplosion:
    case ParticlePreset::MineBlast: {
        p.additive = (preset == ParticlePreset::MineBlast);
        const float ang = r0 * 2.0f * kPiF;
        const float spd = 1.2f + r1 * 3.0f;
        p.vx = std::cos(ang) * spd;
        p.vy = std::sin(ang) * spd - 0.8f;
        p.gravity = 0.05f;
        p.drag = 0.96f;
        p.scale_start = 0.9f;
        p.scale_end = 1.5f;
        p.alpha_start = 255.0f;
        p.alpha_end = 0.0f;
        p.lifetime_ms = 450 + static_cast<std::uint32_t>(r1 * 250.0f);
        break;
    }
    case ParticlePreset::WoodDebris:
    case ParticlePreset::StoneDebris:
        p.vx = (r0 - 0.5f) * 4.0f;
        p.vy = -2.0f - r1 * 3.0f;
        p.gravity = 0.14f;
        p.drag = 0.99f;
        p.scale_start = 0.8f;
        p.scale_end = 0.6f;
        p.alpha_start = 255.0f;
        p.alpha_end = 40.0f;
        p.angular_vel = (r0 - 0.5f) * 0.2f;
        p.lifetime_ms = 600 + static_cast<std::uint32_t>(r0 * 250.0f);
        break;
    }
    *slot = std::move(p);
}

void ParticlePool::spawn_burst(ParticlePreset preset, float x, float y, std::size_t layer,
                               std::size_t original_index) {
    const std::size_t count = (preset == ParticlePreset::BombExplosion ||
                               preset == ParticlePreset::MineBlast) ? 10 : 6;
    for (std::size_t i = 0; i < count; ++i) {
        spawn_one(preset, x, y, layer, original_index);
    }
}

void ParticlePool::tick() {
    for (auto& p : particles_) {
        if (!p.active) continue;
        p.age_ms += 10;
        if (p.age_ms > p.lifetime_ms) {
            p.active = false;
            continue;
        }
        p.x += p.vx;
        p.y += p.vy;
        p.vy += p.gravity;
        p.vx *= p.drag;
        p.vy *= p.drag;
        p.rotation += p.angular_vel;
    }
    for (auto& e : emitters_) {
        if (!e.active || !e.continuous || e.rate_hz <= 0.0f) continue;
        e.accum += e.rate_hz * 0.01f;
        while (e.accum >= 1.0f) {
            e.accum -= 1.0f;
            spawn_one(e.preset, e.x, e.y, e.layer, e.original_index);
        }
    }
}

std::size_t ParticlePool::active_particle_count() const {
    return static_cast<std::size_t>(std::count_if(
        particles_.begin(), particles_.end(), [](const ParticleInstance& p) { return p.active; }));
}

std::vector<SceneActorQuad> ParticlePool::quads(const Camera& camera) const {
    std::vector<SceneActorQuad> out;
    for (const auto& p : particles_) {
        if (!p.active || !p.image || p.image->width <= 0 || p.image->height <= 0) continue;
        const float t = p.lifetime_ms > 0
                            ? std::clamp(static_cast<float>(p.age_ms) / static_cast<float>(p.lifetime_ms), 0.0f, 1.0f)
                            : 1.0f;
        const float scale = p.scale_start + (p.scale_end - p.scale_start) * t;
        const std::uint8_t alpha = clamp_u8(static_cast<int>(std::lround(p.alpha_start + (p.alpha_end - p.alpha_start) * t)));
        const double hw = 0.5 * static_cast<double>(p.image->width) * static_cast<double>(scale);
        const double hh = 0.5 * static_cast<double>(p.image->height) * static_cast<double>(scale);
        const double c = std::cos(p.rotation);
        const double s = std::sin(p.rotation);
        const std::array<std::array<double, 2>, 4> corners{{{-hw, -hh}, {hw, -hh}, {hw, hh}, {-hw, hh}}};
        DrawQuad q;
        q.image = p.image;
        q.additive = p.additive;
        for (std::size_t j = 0; j < 4; ++j) {
            const double wx = static_cast<double>(p.x) + corners[j][0] * c - corners[j][1] * s;
            const double wy = static_cast<double>(p.y) + corners[j][0] * s + corners[j][1] * c;
            auto& v = q.vertices[j];
            v.x = static_cast<float>((wx - camera.center_x()) * camera.zoom() + 400.0);
            v.y = static_cast<float>((wy - camera.center_y()) * camera.zoom() + 300.0);
            v.u = (j == 1 || j == 2) ? 1.0f : 0.0f;
            v.v = (j == 2 || j == 3) ? 1.0f : 0.0f;
            v.color = {p.rgb[0], p.rgb[1], p.rgb[2], alpha};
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
    std::uint32_t visual_rng = 1u;

    for (const auto& i : objects.scene.instances) {
        if (i.type != 204 && i.type != 205 && i.type != 210 &&
            i.type != 214 && i.type != 1120 && i.type != 1127) {
            continue;
        }
        const auto n = i.original_index;
        if (n >= objects.links.size() || !i.decoded || !i.header || !objects.links[n].layer) {
            throw std::runtime_error("Unsupported effect instance identity/layer");
        }
        const std::size_t layer = *objects.links[n].layer;
        const auto& proto = objects.scene.prototypes.at(i.prototype_index);
        const auto flags = scene_prototype_flags(proto);
        std::shared_ptr<const Image> img;
        if (!proto.image_path.empty()) {
            auto& slot = image_cache[proto.image_path];
            if (!slot) slot = load_map_image(assets, proto.image_path).image;
            img = slot;
        }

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
            b.image = img;
            b.mirror_x = (flags & 0x80U) != 0;
            b.mirror_y = (flags & 0x100U) != 0;
            b.additive = (flags & 0x10U) != 0;
            b.phase_ms = tag_i32(i, 53, 0);
            b.period_ms = tag_i32(i, 155, 0);
            b.alpha_amp = tag_u8(i, 156, 0);
            b.timer_ms = static_cast<std::uint32_t>(b.phase_ms);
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
            BubbleSourceActor b;
            b.original_index = n;
            b.layer = layer;
            b.x = i.geometry[0];
            b.y = i.geometry[1];
            bubble_sources_.push_back(b);
            particles_.add_continuous_emitter(ParticlePreset::BubbleSmall, b.x, b.y, layer, n, 20.0f);
            particles_.add_continuous_emitter(ParticlePreset::BubbleBig, b.x, b.y, layer, n, 20.0f);
            particles_.add_continuous_emitter(ParticlePreset::BubbleSmall, b.x, b.y, layer, n, 20.0f);
        } else if (i.type == 214) {
            EffectSourceActor e;
            e.original_index = n;
            e.layer = layer;
            e.x = i.geometry[0];
            e.y = i.geometry[1];
            e.effect_kind = tag_u8(i, 145, 0);
            effect_sources_.push_back(e);
            if (e.effect_kind == 0) {
                particles_.add_continuous_emitter(ParticlePreset::EffectGlow, e.x, e.y, layer, n, 50.0f);
                particles_.add_continuous_emitter(ParticlePreset::EffectSpark, e.x, e.y, layer, n, 20.0f);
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
        b.timer_ms = static_cast<std::uint32_t>(b.phase_ms);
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
        if (!w.image) continue;
        auto q = build_waterfall_quad(w, camera);
        if (quad_visible(q)) out.push_back({std::move(q), w.layer, w.original_index});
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
