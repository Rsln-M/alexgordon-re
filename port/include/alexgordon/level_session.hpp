#pragma once
#include "alexgordon/hero_level.hpp"
#include "alexgordon/portable_save.hpp"
#include "alexgordon/pickups.hpp"
#include "alexgordon/checkpoints.hpp"
#include "alexgordon/turtles.hpp"
#include "alexgordon/turtle_combat.hpp"
#include "alexgordon/entrance.hpp"
#include "alexgordon/guidance.hpp"
#include "alexgordon/level_scene.hpp"
#include "alexgordon/platforms.hpp"
#include "alexgordon/enemies.hpp"
#include "alexgordon/hazards.hpp"
#include "alexgordon/effects.hpp"

namespace ag {
// B5c1 context subset, 0x410980/0x4108d0/0x47d9a0. This is a fresh portable
// session; no legacy profile import. Lifecycle: recon/b5d2_lifecycle_evidence.md.
enum class SessionPhase {Playing, Dying, AwaitingRetry, GameOver, Winning, Completed};
enum class LifecycleEvent {Death, LifeLost, Restart, GameOver};
enum class BonusEndReason {None, Cleared, Timeout, Died};
struct LevelSessionState : HeroVitals {
    std::uint32_t score=0, collected=0, stars=0, star_bits=0;
    CollisionVec respawn_position;
    std::optional<std::size_t> checkpoint;
    unsigned lives=3; // Fresh normal profile default, 0x478a90.
    // 0x47dc60 / 0x47b020 / 0x47e610..0x47e660 timed powerups (ms remaining).
    unsigned freeze_ms=0;     // kind 14: 10000 ms
    unsigned sleep_ms=0;      // kind 15: 10000 ms
    unsigned lava_boots_ms=0; // kind 16: 15000 ms
    unsigned ice_boots_ms=0;  // kind 17: 15000 ms
    bool has_boots_protection() const {return lava_boots_ms>0||ice_boots_ms>0;} // 0x47e660
    SessionPhase phase=SessionPhase::Playing;
    BonusEndReason bonus_end_reason=BonusEndReason::None;
};
struct PositionedSound {
    std::string key;
    CollisionVec position{};
};
struct PickupEvent {
    std::size_t original_index=0;
    std::uint8_t kind=0;
    std::uint16_t star_id=0;
    CollisionVec position{};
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
struct SessionTurtle : SessionActor {TurtleSpawn spawn;TurtleSimulation simulation;std::uint16_t offscreen_ticks=0;std::uint32_t step_sound_ms=0;};
struct SessionDrop : SessionActor {DropState motion;std::uint16_t offscreen_ticks=0;};
struct CombatEvent {std::size_t turtle=0;bool defeated=false,hero_damaged=false;unsigned drops=0;CollisionVec position{};};
struct CheckpointEvent {std::size_t original_index=0;CollisionVec position;};
struct CompletionEvent {std::size_t entrance=0,flag=0;};
struct SessionEntrance {
    EntranceSpawn spawn;
    SessionActor door,flag;
    std::shared_ptr<const Image> door_image,stick_image;
    std::array<bool,1024> alpha_cells{};
    EntranceSimulation simulation;
    EntrancePresentation presentation;
};
// Normal map1-1 hero/pickup/checkpoint/turtle combat subset. Camera remains B4
// portable policy. Evidence: recon/b5c1_contact_evidence.md,
// recon/b5e1_turtle_evidence.md and recon/b5e2_contact_evidence.md.
class LevelSession {
public:
    LevelSession(const AssetSource&,const MapFile&,const ObjectScene&,const std::string& map_path);
    LevelSession(const LevelSession&)=delete;
    LevelSession& operator=(const LevelSession&)=delete;
    PortableSave save_progress() const;
    void validate_progress(const PortableSave&) const;
    void restore_progress(const PortableSave&);
    void reset(); // Fresh portable session/debug reset, not death/restart.
    bool request_retry(); // Queue confirmation only while AwaitingRetry; Enter host policy.
    void tick(const HeroInput&);
    void tick(const HeroInput&,const Camera& viewport); // Explicit unit-parallax camera trace.
    bool damage(const HeroDamage& request) {return hero_.damage(state_,request);}
    const std::string& map_path() const {return map_path_;}
    bool collection_goal_mode() const {return collection_goal_mode_;}
    std::size_t total_goal_coins() const {return pickups_.size();}
    unsigned bonus_ticks_remaining() const {return bonus_ticks_remaining_;}
    unsigned bonus_duration_ticks() const {return bonus_duration_ticks_;}
    std::uint32_t max_pickup_score() const {return max_pickup_score_;}
    std::uint8_t wave_spawn_count() const {return wave_spawn_count_;}
    unsigned wave_lifetime_ticks() const {return wave_lifetime_ticks_;}
    const HeroLevel& hero() const {return hero_;}
    const LevelSessionState& state() const {return state_;}
    const std::vector<SessionPickup>& pickups() const {return pickups_;}
    const std::vector<SessionCheckpoint>& checkpoints() const {return checkpoints_;}
    const std::vector<SessionTurtle>& turtles() const {return turtles_;}
    const std::vector<SessionDrop>& drops() const {return drops_;}
    const std::vector<SessionEntrance>& entrances() const {return entrances_;}
    const std::vector<JumpadState>& jumpads() const {return jumpads_;}
    const std::vector<JumpadBackSpawn>& jumpad_backs() const {return jumpad_backs_;}
    const std::vector<ElevatorState>& elevators() const {return elevators_;}
    const std::vector<FallSurfaceState>& fall_surfaces() const {return fall_surfaces_;}
    const std::vector<DestroySurfaceGroup>& destroy_surfaces() const {return destroy_surfaces_;}
    const std::vector<BoxState>& boxes() const {return boxes_;}
    const std::vector<StairChain>& stairs() const {return stairs_;}
    const std::vector<std::string>& platform_sounds() const {return platform_sounds_;}
    const std::vector<WarriorEnemyState>& warriors() const {return warriors_;}
    const std::vector<FishWarriorState>& fish_warriors() const {return fish_warriors_;}
    const std::vector<BombBirdState>& bomb_birds() const {return bomb_birds_;}
    const std::vector<BulletState>& bullets() const {return bullets_;}
    const std::vector<std::string>& enemy_sounds() const {return enemy_sounds_;}
    const std::vector<SpikeState>& spikes() const {return spikes_;}
    const std::vector<PressUnitState>& press_units() const {return press_units_;}
    const std::vector<TrapState>& traps() const {return traps_;}
    const std::vector<LoseTriggerState>& lose_triggers() const {return lose_triggers_;}
    const std::vector<RollingHazardState>& rolling_hazards() const {return rolling_hazards_;}
    const std::vector<MineState>& mines() const {return mines_;}
    const std::vector<std::string>& hazard_sounds() const {return hazard_sounds_;}
    const std::vector<PositionedSound>& positioned_sounds() const {return positioned_sounds_;}
    bool air_recharging() const {return air_recharging_;}
    const EffectsScene& effects() const {return *effects_;}
    const GuidanceSystem& guidance() const {return *guidance_;}
    const std::vector<CompletionEvent>& completion_events() const {return completion_events_;}
    const std::vector<CombatEvent>& combat_events() const {return combat_events_;}
    const std::vector<CheckpointEvent>& checkpoint_events() const {return checkpoint_events_;}
    const std::vector<PickupEvent>& events() const {return events_;} // Current tick only.
    const std::vector<LifecycleEvent>& lifecycle_events() const {return lifecycle_events_;}
    const std::vector<std::size_t>& registration_order() const {return registered_;}
    Camera camera() const;
    std::vector<SceneActorQuad> quads(const Camera&) const;
    std::string trace_row() const;
    std::string turtle_trace_row() const; // Separate schema preserves prior CLI columns.
    std::string combat_trace_row() const;
    std::string completion_trace_row() const;
private:
    PickupDefinitions definitions_;
    CheckpointDefinitions checkpoint_definitions_;
    TurtleDefinitions turtle_definitions_;
    TurtleCombatParameters combat_parameters_;
    JumpadDefinitions jumpad_definitions_;
    EnemyDefinitions enemy_definitions_;
    HazardDefinitions hazard_definitions_;
    HeroLevel hero_;
    std::unique_ptr<EntranceDefinitions> entrance_definitions_;
    std::unique_ptr<GuidanceSystem> guidance_;
    std::vector<JumpadState> jumpads_;
    std::vector<JumpadBackSpawn> jumpad_backs_;
    std::vector<ElevatorState> elevators_;
    std::vector<FallSurfaceState> fall_surfaces_;
    std::uint32_t fall_rng_=1;
    std::shared_ptr<const Image> crack_image_;
    std::vector<DestroySurfaceGroup> destroy_surfaces_;
    std::vector<BoxState> boxes_;
    std::vector<StairChain> stairs_;
    std::vector<std::string> platform_sounds_;
    std::vector<WarriorEnemyState> warriors_;
    std::vector<FishWarriorState> fish_warriors_;
    std::vector<BombBirdState> bomb_birds_;
    std::vector<BulletState> bullets_;
    std::uint32_t enemy_rng_=1;
    std::vector<std::string> enemy_sounds_;
    std::vector<SpikeState> spikes_;
    std::vector<PressUnitState> press_units_;
    std::vector<TrapState> traps_;
    std::vector<LoseTriggerState> lose_triggers_;
    std::vector<RollingHazardState> rolling_hazards_;
    std::vector<MineState> mines_;
    std::vector<std::string> hazard_sounds_;
    std::vector<PositionedSound> positioned_sounds_;
    std::unique_ptr<EffectsScene> effects_;
    std::vector<SessionEntrance> entrances_;
    std::vector<std::optional<std::size_t>> entrance_for_instance_;
    std::optional<std::size_t> selected_entrance_;
    std::vector<CompletionEvent> completion_events_;
    LevelSessionState state_;
    std::vector<SessionPickup> pickups_;
    std::vector<std::optional<std::size_t>> pickup_for_instance_;
    std::vector<SessionCheckpoint> checkpoints_;
    std::vector<std::optional<std::size_t>> checkpoint_for_instance_;
    std::vector<SessionTurtle> turtles_;
    std::vector<std::optional<std::size_t>> turtle_for_instance_;
    std::uint32_t turtle_rng_=1;
    std::uint32_t drop_rng_=1,drop_kind_rng_=1;
    std::size_t instance_count_=0;
    std::uint8_t map_flags_=0;
    std::vector<SessionDrop> drops_;
    std::vector<CombatEvent> combat_events_;
    std::vector<CheckpointEvent> checkpoint_events_;
    std::uint32_t checkpoint_rng_=1; // Explicit portable subset seed; see checkpoints.hpp.
    std::vector<std::vector<std::size_t>> cells_;
    std::vector<std::size_t> registered_;
    std::vector<PickupEvent> events_;
    std::vector<LifecycleEvent> lifecycle_events_;
    bool retry_requested_=false;
    bool air_recharging_=false;
    unsigned climb_cooldown_=0;
    struct RopeAttachment {
        std::optional<std::size_t> chain_index;
        float dist=0.0f;
        float angle=0.0f;
        float ang_vel=0.0f;
        float ang_acc=0.0f;
        int prev_dir=0;
        int prev_vertical=0;
    } rope_attach_;
    std::string map_path_;
    bool collection_goal_mode_=false;
    unsigned bonus_duration_ticks_=0,bonus_ticks_remaining_=0;
    std::uint32_t max_pickup_score_=0;
    std::uint8_t wave_spawn_count_=0;
    unsigned wave_lifetime_ticks_=0;
    std::vector<std::size_t> wave_order_;
    std::size_t wave_cursor_=0;
    unsigned wave_active_count_=0;
    std::vector<unsigned> wave_ticks_remaining_;
    std::vector<unsigned> wave_age_ticks_;
    void finish_bonus_level(BonusEndReason reason);
    std::uint64_t save_content_=0;
    bool save_supported_=false;
    std::uint32_t width_=0,height_=0;
    int columns_=0,rows_=0,half_x_=0,half_y_=0;
    int cell(double coordinate,bool horizontal) const;
    void discover(const Camera&);
    void contacts(const HeroState&,const HeroAnimationClip&);
    void tick_entrances(const Camera&);
    void advance_lifecycle();
    unsigned spawn_drops(const SessionTurtle&);
    SessionActor& actor(std::size_t id);
    const SessionActor& actor(std::size_t id) const;
};
} // namespace ag
