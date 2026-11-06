#pragma once
#include "alexgordon/hero_animation.hpp"
#include "alexgordon/collision.hpp"
#include "alexgordon/scene.hpp"

namespace ag {
// B5f1 normal entrance subset. Evidence: recon/b5f1_entrance_evidence.md.
struct EntranceSpawn {
    std::size_t entrance=0,flag=0,folder=0,entrance_layer=0,flag_layer=0;
    std::array<float,7> door_geometry{},stick_geometry{};
    std::string door_path,stick_path;
    CollisionBounds contact_bounds;
};
std::vector<EntranceSpawn> decode_entrance_spawns(const ObjectScene&);
struct EntranceDecoration {std::shared_ptr<const Image> image;int x=0,y=0;};
class EntranceDefinitions {
public:
    explicit EntranceDefinitions(const AssetSource&);
    HeroAnimationClip flag;
    EntranceDecoration eye_plate,crystal,gate;
    std::shared_ptr<const Image> eye;
    int eye_radius=0,eye_x0=0,eye_y0=0,eye_x1=0,eye_y1=0;
};
HeroAnimationClip read_entrance_flag_clip(const IniFile&);
// Cells with integer mean alpha>0, 0x460970/0x460b00. No asset bytes retained.
std::array<bool,1024> entrance_alpha_cells(const Image&);
enum class EntrancePhase {Idle, RaisingFlag, Destroying, Open};
struct EntranceState {
    EntrancePhase phase=EntrancePhase::Idle;
    bool flag_activated=false;
    std::uint32_t flag_ms=0;
    float flag_scale=0;
    unsigned remaining=0,detached=0;
    std::array<bool,1024> present{};
    std::array<unsigned,1024> lifetime{};
};
class EntranceSimulation {
public:
    void reset(const std::array<bool,1024>&);
    bool contact(std::uint16_t contacting_type); // 0x46fce0; hero only, once.
    void tick_entrance(); // Before tick_flag; 0x460fe0, 0x460b70, 0x470770.
    void tick_flag(HeroAnimationPlayer&); // 0x45ead0; old elapsed used for scale.
    const EntranceState& state() const {return state_;}
    std::uint32_t rng() const {return rng_;}
private:
    EntranceState state_;
    std::array<unsigned,32> columns_{};
    std::uint32_t rng_=1; // Portable independent subset; original shared RNG unknown.
};
} // namespace ag
