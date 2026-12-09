#pragma once
#include "alexgordon/collision.hpp"
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/level_scene.hpp"
#include "alexgordon/scene.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace ag {

// B8c1 interactive platforms, surfaces, jumpads, boxes, and stairs.
// Binary evidence: recon/b8c1_evidence.md.

struct JumpadVariantDef {
    HeroAnimationClip idle;
    HeroAnimationClip active;
    int offset_period = 0;
    float offset_delta = 0;
    int deform_period = 0;
    float deform_delta = 0;
    bool destroy = false;
    bool animate = false;
    bool sphere = false;
    int time_ms = 2000;
    std::string sound;
};

class JumpadDefinitions {
public:
    explicit JumpadDefinitions(const AssetSource&);
    const JumpadVariantDef& variant(std::uint8_t index) const;
    static constexpr std::size_t variant_count = 15;
private:
    std::array<JumpadVariantDef, variant_count> variants_;
};

struct JumpadSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    float vx0 = 0, vy0 = 0, vx1 = 0, vy1 = 0;
    std::int16_t boost_ms = 0;
    std::int16_t rotate_speed = 0;
    std::uint8_t variant = 0;
};

struct JumpadState {
    JumpadSpawn spawn;
    CollisionVec position;
    int state = 0; // 0 = idle, 1 = active
    int cooldown_ms = 0;
    float angle_degrees = 0;
    bool enabled = true;
    HeroAnimationPlayer animation;
};

std::vector<JumpadSpawn> decode_jumpad_spawns(const AssetSource&, const ObjectScene&);
void reset_jumpad(JumpadState&, const JumpadDefinitions&);
// Returns true if hero was launched; impulse & boost_ms are set.
bool trigger_jumpad(JumpadState&, const JumpadDefinitions&, CollisionVec& out_impulse, unsigned& out_boost_ms, std::string& out_sound);
void tick_jumpad(JumpadState&, const JumpadDefinitions&);

struct JumpadBackSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    float angle_degrees = 0;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
};

std::vector<JumpadBackSpawn> decode_jumpad_back_spawns(const AssetSource&, const ObjectScene&);

struct ElevatorSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    std::uint8_t base_alpha = 255;
    std::int32_t initial_delay_ms = 0;
    std::int16_t dx = 0, dy = 0;
    std::uint32_t move_ms = 0;
    bool wait_for_hero = false;
    std::int16_t sag_y = 0;
    std::uint32_t sag_ticks = 0;
    std::int16_t easing_percent = 100;
    std::uint32_t pause_ms = 0;
    std::int16_t grow_w = 0, grow_h = 0;
    bool fade_alpha = false;
    bool flip_x_on_dir = false;
    bool spline_mode = false;
};

struct ElevatorState {
    ElevatorSpawn spawn;
    CollisionVec position;
    CollisionVec delta;
    CollisionBounds bounds;
    std::uint8_t alpha = 255;
    bool solid = true;
    bool mirror_x = false;
    bool reverse = false;
    bool hero_on = false;
    bool initial_pause = true;
    bool started_sound_played = false;
    bool finish_sound_played = false;
    int phase = 1; // 0 = WaitForHero, 1 = Moving, 2 = PauseAtStart, 3 = PauseAtEnd
    std::uint32_t timer_ms = 0;
    std::uint32_t sag_step = 0;
};

std::vector<ElevatorSpawn> decode_elevator_spawns(const AssetSource&, const ObjectScene&);
void reset_elevator(ElevatorState&);
void tick_elevator(ElevatorState&, std::vector<std::string>& out_sounds);

struct FallSurfaceSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    std::int16_t shake_x = 0, shake_y = 0;
    std::int32_t delay_ms = 500;
};

enum class FallSurfacePhase { Idle, Shaking, Falling, Gone };

struct FallSurfaceState {
    FallSurfaceSpawn spawn;
    CollisionVec position;
    CollisionVec visual_offset;
    float velocity_y = 0;
    FallSurfacePhase phase = FallSurfacePhase::Idle;
    std::uint32_t timer_ms = 0;
    bool solid = true;
    bool visible = true;
};

std::vector<FallSurfaceSpawn> decode_fall_surface_spawns(const AssetSource&, const ObjectScene&);
void reset_fall_surface(FallSurfaceState&);
bool trigger_fall_surface(FallSurfaceState&, std::string& out_sound);
void tick_fall_surface(FallSurfaceState&, float map_height, std::uint32_t& rng, std::string& out_sound);

struct DestroySurfaceTile {
    std::size_t original_index = 0;
    std::size_t folder_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
};

struct DestroySurfaceGroup {
    std::size_t folder_index = 0;
    std::vector<DestroySurfaceTile> tiles;
    int hp = 3;
    int crack_timer = 0;
    int target_timer = 0;
    bool destroyed = false;
    unsigned hit_cooldown_ticks = 0;
};

std::vector<DestroySurfaceGroup> decode_destroy_surfaces(const AssetSource&, const ObjectScene&,
    std::shared_ptr<const Image>& out_crack_image);
void reset_destroy_surface_group(DestroySurfaceGroup&);
bool hit_destroy_surface_group(DestroySurfaceGroup&, std::string& out_sound);
void tick_destroy_surface_group(DestroySurfaceGroup&, std::string& out_sound);

struct BoxSpawn {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    std::int8_t kind = 0;
};

struct BoxState {
    BoxSpawn spawn;
    bool enabled = true;
};

std::vector<BoxSpawn> decode_box_spawns(const AssetSource&, const ObjectScene&);
void reset_box(BoxState&);

struct StairNode {
    std::size_t original_index = 0;
    std::size_t layer = 0;
    CollisionVec spawn_position;
    CollisionVec position;
    CollisionBounds authored_bounds;
    std::shared_ptr<const Image> image;
    std::uint16_t proto_flags = 0;
    std::int8_t tag100 = 0;
    bool is_rope = false;
};

struct StairChain {
    std::size_t folder_index = 0;
    std::vector<StairNode> nodes;
    bool is_rope = false;
    float min_x = 0, min_y = 0, max_x = 0, max_y = 0;
    float slope = 1.0f;
    float angle = 0;
    float angular_vel = 0;
};

std::vector<StairChain> decode_stair_chains(const AssetSource&, const ObjectScene&);
void reset_stair_chain(StairChain&);
void tick_stair_chain(StairChain&);

} // namespace ag
