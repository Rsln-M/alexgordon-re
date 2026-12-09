#pragma once
#include "alexgordon/collision.hpp"
#include "alexgordon/level_scene.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <vector>

namespace ag {

// B8d visual effects & particle system (recon/b8d_evidence.md).
// Purely visual presentation: uses an independent visual RNG stream and never
// mutates gameplay simulation state or gameplay RNG.

struct SkewTileActor {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    std::array<float, 7> geometry{};
    std::array<float, 2> parallax{1.0f, 1.0f};
    std::array<std::array<std::uint8_t, 4>, 4> color{};
    std::shared_ptr<const Image> image;
    bool mirror_x = false;
    bool mirror_y = false;
    bool repeat = false;
    std::uint8_t corner_index = 0; // tag 79 (0x4f)
    std::int16_t period_x_ms = 0;  // tag 80 (0x50)
    std::int16_t period_y_ms = 0;  // tag 81 (0x51)
    float amp_x = 0.0f;            // tag 82 (0x52)
    float amp_y = 0.0f;            // tag 83 (0x53)
    float max_x = 0.0f;            // tag 84 (0x54)
    float max_y = 0.0f;            // tag 85 (0x55)
    float hero_vel_scale = 0.0f;   // tag 86 (0x56)
    float hero_repel = 0.0f;       // tag 87 (0x57)
    float spring_stiffness = 0.0f; // tag 88 (0x58)
    float force_scale = 0.0f;      // tag 89 (0x59)
    float damping = 0.0f;          // tag 90 (0x5a)
    std::uint32_t initial_timer_ms = 0;
    std::uint32_t timer_ms = 0;
    float vel_x = 0.0f;
    float vel_y = 0.0f;
    float disp_x = 0.0f;
    float disp_y = 0.0f;
};

struct WaterfallActor {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    std::array<float, 7> geometry{};
    std::array<float, 2> parallax{1.0f, 1.0f};
    std::array<std::array<std::uint8_t, 4>, 4> color{};
    std::shared_ptr<const Image> image;
    bool mirror_x = false;
    bool mirror_y = false;
    bool additive = false;
    float angle_rad = 0.0f;    // tag 92 (0x5c) * pi / 180
    float tile_scale_x = 1.0f; // tag 93 (0x5d)
    float tile_scale_y = 1.0f; // tag 94 (0x5e)
    std::uint16_t period_ms = 1000; // tag 95 (0x5f)
    std::uint8_t mode = 0;     // tag 96 (0x60)
    std::uint32_t timer_ms = 0;
};

struct BlinkLightActor {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    std::array<float, 7> geometry{};
    std::array<float, 2> parallax{1.0f, 1.0f};
    std::array<std::array<std::uint8_t, 4>, 4> base_color{};
    std::array<std::uint8_t, 4> proto_corner_alpha{255, 255, 255, 255};
    std::shared_ptr<const Image> image;
    bool mirror_x = false;
    bool mirror_y = false;
    bool additive = false;
    std::int32_t phase_ms = 0;   // tag 53 (0x35)
    std::int32_t period_ms = 0;  // tag 155 (0x9b)
    std::uint8_t alpha_amp = 0;  // tag 156 (0x9c)
    std::uint32_t timer_ms = 0;
    std::array<std::array<std::uint8_t, 4>, 4> current_color{};
};

struct WaterCausticActor {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    std::array<float, 7> geometry{};
    std::array<float, 2> parallax{1.0f, 1.0f};
    std::array<std::array<std::uint8_t, 4>, 4> color{};
    std::shared_ptr<const Image> image;
    bool mirror_x = false;
    bool mirror_y = false;
    std::int32_t initial_phase_ms = 0; // tag 53 (0x35)
    std::int32_t timer_ms = 0;
    std::int32_t period_ms = 0;        // tag 95 (0x5f)
    std::uint16_t wave_amp = 0;        // tag 54 (0x36)
    float scale_x = 1.0f;              // tag 93 (0x5d)
    float scale_y = 1.0f;              // tag 94 (0x5e)
};

enum class ParticlePreset {
    BubbleSmall,
    BubbleBig,
    EffectGlow,
    EffectSpark,
    BombExplosion,
    MineBlast,
    SpikeGlow,
    TrapTrail,
    WoodDebris,
    StoneDebris
};

struct ParticleInstance {
    bool active = false;
    bool additive = false;
    std::size_t layer = 0;
    std::size_t original_index = 0;
    std::shared_ptr<const Image> image;
    float x = 0.0f, y = 0.0f;
    float vx = 0.0f, vy = 0.0f;
    float gravity = 0.0f;
    float drag = 0.99f;
    float scale_start = 1.0f, scale_end = 1.0f;
    float alpha_start = 255.0f, alpha_end = 0.0f;
    float rotation = 0.0f, angular_vel = 0.0f;
    std::array<std::uint8_t, 3> rgb{255, 255, 255};
    std::uint32_t age_ms = 0;
    std::uint32_t lifetime_ms = 500;
};

struct ParticleEmitter {
    bool active = false;
    bool continuous = true;
    std::size_t layer = 0;
    std::size_t original_index = 0;
    float x = 0.0f, y = 0.0f;
    float rate_hz = 20.0f;
    float accum = 0.0f;
    ParticlePreset preset = ParticlePreset::BubbleSmall;
};

class ParticlePool {
public:
    static constexpr std::size_t kMaxParticles = 512;
    static constexpr std::size_t kMaxEmitters = 128;

    explicit ParticlePool(std::uint32_t visual_seed = 1);
    void load_assets(const AssetSource&);
    void reset();
    void add_continuous_emitter(ParticlePreset preset, float x, float y, std::size_t layer,
                                std::size_t original_index, float rate_hz);
    void spawn_burst(ParticlePreset preset, float x, float y, std::size_t layer,
                     std::size_t original_index = 0);
    void tick();
    std::vector<SceneActorQuad> quads(const Camera&) const;

    std::size_t active_particle_count() const;
    std::size_t emitter_count() const { return emitters_.size(); }

private:
    std::uint32_t next_rng();
    float rand_unit();
    void spawn_one(ParticlePreset preset, float x, float y, std::size_t layer,
                   std::size_t original_index);

    std::uint32_t rng_ = 1;
    std::array<std::shared_ptr<const Image>, 10> preset_images_{};
    std::vector<ParticleEmitter> emitters_;
    std::vector<ParticleInstance> particles_;
};

struct BubbleSourceActor {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    float x = 0.0f, y = 0.0f;
};

struct EffectSourceActor {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    float x = 0.0f, y = 0.0f;
    std::uint8_t effect_kind = 0; // tag 145 (0x91)
};

class EffectsScene {
public:
    EffectsScene(const AssetSource&, const ObjectScene&);

    void reset();
    void tick(const CollisionVec& hero_pos, const CollisionVec& hero_vel,
              const CollisionBounds& hero_bounds);
    void spawn_burst(ParticlePreset preset, float x, float y, std::size_t layer,
                     std::size_t original_index = 0);
    std::vector<SceneActorQuad> quads(const Camera&) const;

    const std::vector<SkewTileActor>& skew_tiles() const { return skew_tiles_; }
    const std::vector<WaterfallActor>& waterfalls() const { return waterfalls_; }
    const std::vector<BlinkLightActor>& blink_lights() const { return blink_lights_; }
    const std::vector<WaterCausticActor>& water_caustics() const { return water_caustics_; }
    const std::vector<BubbleSourceActor>& bubble_sources() const { return bubble_sources_; }
    const std::vector<EffectSourceActor>& effect_sources() const { return effect_sources_; }
    const ParticlePool& particles() const { return particles_; }

private:
    std::vector<SkewTileActor> skew_tiles_;
    std::vector<WaterfallActor> waterfalls_;
    std::vector<BlinkLightActor> blink_lights_;
    std::vector<WaterCausticActor> water_caustics_;
    std::vector<BubbleSourceActor> bubble_sources_;
    std::vector<EffectSourceActor> effect_sources_;
    ParticlePool particles_;
};

} // namespace ag
