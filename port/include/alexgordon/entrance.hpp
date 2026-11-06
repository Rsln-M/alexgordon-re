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
    std::array<std::shared_ptr<const Image>,5> rocks;
    std::shared_ptr<const Image> dust,spark,ray;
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
// B6c presentation subset, independent of gameplay RNG/state. Recovered mesh,
// emitter and particle contracts: recon/b6c_exit_results.md. Seed1 is portable
// policy; the original shared RNG position and global pool contention are unknown.
struct EntranceParticle {
    unsigned kind=0,image=0,age_ms=0,lifetime_ms=0;
    float x=0,y=0,vx=0,vy=0,rotation=0;
};
class EntrancePresentation {
public:
    EntrancePresentation();
    void reset();
    // Call once after each active entrance simulation tick, including Open.
    void tick(const EntranceState&,const std::array<float,7>& geometry);
    std::vector<DrawQuad> mesh(const std::shared_ptr<const Image>&,
        const std::array<float,7>& geometry,const EntranceState&,const Camera&) const;
    std::vector<DrawQuad> particles(const EntranceDefinitions&,const Camera&) const;
    const std::vector<EntranceParticle>& particle_state() const {return particles_;}
    const std::array<CollisionVec,1089>& vertices() const {return vertices_;}
private:
    std::array<CollisionVec,1089> vertices_{};
    std::vector<EntranceParticle> particles_;
    std::uint32_t rng_=1;
    unsigned random();
    float fraction();
    CollisionVec radial(float radius);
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
