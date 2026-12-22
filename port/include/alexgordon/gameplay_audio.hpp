#pragma once
#include "alexgordon/audio.hpp"
#include "alexgordon/level_session.hpp"

namespace ag {
// Read-only projection, evidence/limits: recon/b6f_audio_evidence.md and recon/b8e_evidence.md.
struct SpatialSound {
    std::string key;
    float x = 0.0f;
    float y = 0.0f;
    bool positional = false;
};

struct AudioCue {
    std::string key;
    double dx = 0.0;
    double dy = 0.0;
    bool positional = false;
};

struct AmbientLoops {
    bool water_idle = false;
    bool air_charge = false;
};

struct AudioTick {
    HeroState hero;
    std::vector<std::uint8_t> pickups;
    std::size_t checkpoints = 0, secrets = 0;
    std::vector<CombatEvent> combat;
    std::vector<EntrancePhase> entrances;
    std::vector<std::string> platform_sounds;
    std::vector<std::string> enemy_sounds;
    std::vector<std::string> hazard_sounds;
    std::string tutorial;
    float air = 0.0f, maximum_air = 40000.0f;
    bool air_recharging = false;
    CollisionVec listener{};
    std::vector<CollisionVec> pickup_positions;
    std::vector<CollisionVec> checkpoint_positions;
    std::vector<CollisionVec> entrance_positions;
    std::vector<SpatialSound> positional_sounds;
};

AudioTick audio_tick(const LevelSession&);

class GameplayAudio {
public:
    explicit GameplayAudio(const AssetSource&);
    void reset(const AudioTick&);
    std::vector<std::string> advance(const AudioTick&);
    std::vector<AudioCue> advance_spatial(const AudioTick&);
    AmbientLoops loops(const AudioTick&) const;
private:
    struct Feedback { std::string key; unsigned period = 1; std::uint64_t last = 0; };
    AudioTick previous_;
    std::map<std::uint8_t, std::string> pickups_;
    std::map<std::string, Feedback> feedback_;
    std::string turtle_;
    std::string spoken_tutorial_;
};
}
