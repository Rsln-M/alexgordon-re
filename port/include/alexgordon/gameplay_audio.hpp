#pragma once
#include "alexgordon/audio.hpp"
#include "alexgordon/level_session.hpp"
namespace ag {
// Read-only projection, evidence/limits: recon/b6f_audio_evidence.md.
// Event ordering, fixed-tick feedback clocks and centered mixing are portable.
struct AudioTick {
    HeroState hero;
    std::vector<std::uint8_t> pickups;
    std::size_t checkpoints=0,secrets=0;
    std::vector<CombatEvent> combat;
    std::vector<EntrancePhase> entrances;
    std::vector<std::string> platform_sounds;
    std::vector<std::string> enemy_sounds;
    std::vector<std::string> hazard_sounds;
    std::string tutorial;
};
AudioTick audio_tick(const LevelSession&);
class GameplayAudio {
public:
    explicit GameplayAudio(const AssetSource&);
    void reset(const AudioTick&);
    std::vector<std::string> advance(const AudioTick&);
private:
    struct Feedback {std::string key;unsigned period=1;std::uint64_t last=0;};
    AudioTick previous_;
    std::map<std::uint8_t,std::string> pickups_;
    std::map<std::string,Feedback> feedback_;
    std::string turtle_;
    std::string spoken_tutorial_;
};
}
