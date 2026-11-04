#pragma once
#include "alexgordon/hero_level.hpp"
#include "alexgordon/pickups.hpp"
#include "alexgordon/checkpoints.hpp"
#include "alexgordon/level_scene.hpp"

namespace ag {
// B5c1 context subset, 0x410980/0x4108d0/0x47d9a0. This is a fresh portable
// session, not legacy profile import or the still-unimplemented death restart.
struct LevelSessionState {
    std::uint32_t score=0, collected=0, stars=0, star_bits=0;
    float health=4, maximum_health=5;
    CollisionVec respawn_position;
    std::optional<std::size_t> checkpoint;
};
struct PickupEvent {
    std::size_t original_index=0;
    std::uint8_t kind=0;
    std::uint16_t star_id=0;
};
// Numeric callback separated from detection so original definition effects can
// be checked independently of collision and rendering.
void apply_pickup(LevelSessionState&,const PickupDefinition&,std::uint16_t star_id);
struct SessionActor {
    std::size_t original_index=0;
    CollisionVec position;
    HeroAnimationPlayer animation;
    CollisionBounds authored_bounds;
    std::size_t layer=0;
    bool enabled=true,active=false,registered=false;
    std::array<int,4> cells{};
};
struct SessionPickup : SessionActor {PickupSpawn spawn;};
struct SessionCheckpoint : SessionActor {CheckpointSpawn spawn;bool activated=false;};
struct CheckpointEvent {std::size_t original_index=0;CollisionVec position;};
// Normal map1-1 hero/static-pickup/checkpoint subset. Camera remains the explicit B4
// portable follow policy. Original camera/profile persistence and other actors
// are outside this capability. Contacts: recon/b5c1_contact_evidence.md.
class LevelSession {
public:
    LevelSession(const AssetSource&,const MapFile&,const ObjectScene&,const std::string& map_path);
    LevelSession(const LevelSession&)=delete;
    LevelSession& operator=(const LevelSession&)=delete;
    void reset(); // Fresh portable session/debug reset, not death/restart.
    void tick(const HeroInput&);
    void tick(const HeroInput&,const Camera& viewport); // Explicit unit-parallax camera trace.
    const HeroLevel& hero() const {return hero_;}
    const LevelSessionState& state() const {return state_;}
    const std::vector<SessionPickup>& pickups() const {return pickups_;}
    const std::vector<SessionCheckpoint>& checkpoints() const {return checkpoints_;}
    const std::vector<CheckpointEvent>& checkpoint_events() const {return checkpoint_events_;}
    const std::vector<PickupEvent>& events() const {return events_;} // Current tick only.
    const std::vector<std::size_t>& registration_order() const {return registered_;}
    Camera camera() const;
    std::vector<SceneActorQuad> quads(const Camera&) const;
    std::string trace_row() const;
private:
    PickupDefinitions definitions_;
    CheckpointDefinitions checkpoint_definitions_;
    HeroLevel hero_;
    LevelSessionState state_;
    std::vector<SessionPickup> pickups_;
    std::vector<std::optional<std::size_t>> pickup_for_instance_;
    std::vector<SessionCheckpoint> checkpoints_;
    std::vector<std::optional<std::size_t>> checkpoint_for_instance_;
    std::vector<CheckpointEvent> checkpoint_events_;
    std::uint32_t checkpoint_rng_=1; // Explicit portable subset seed; see checkpoints.hpp.
    std::vector<std::vector<std::size_t>> cells_;
    std::vector<std::size_t> registered_;
    std::vector<PickupEvent> events_;
    std::uint32_t width_=0,height_=0;
    int columns_=0,rows_=0,half_x_=0,half_y_=0;
    int cell(double coordinate,bool horizontal) const;
    void discover(const Camera&);
    void contacts(const HeroState&,const HeroAnimationClip&);
    SessionActor& actor(std::size_t id);
    const SessionActor& actor(std::size_t id) const;
};
} // namespace ag
