#include "alexgordon/gameplay_audio.hpp"
#include <stdexcept>
namespace ag {
AudioTick audio_tick(const LevelSession& s) {
    AudioTick out;out.hero=s.hero().state();
    for(const auto& e:s.events())out.pickups.push_back(e.kind);
    out.checkpoints=s.checkpoint_events().size();out.secrets=s.guidance().secret_events().size();
    out.combat=s.combat_events();
    for(const auto& e:s.entrances())out.entrances.push_back(e.simulation.state().phase);
    out.platform_sounds=s.platform_sounds();
    out.enemy_sounds=s.enemy_sounds();
    out.hazard_sounds=s.hazard_sounds();
    if(const auto* p=s.guidance().prompt())out.tutorial=p->key;
    return out;
}
GameplayAudio::GameplayAudio(const AssetSource& assets) {
    const auto pickups=read_ini(assets.read("data/objects/bonus/bonus.ini"));
    static constexpr const char* kPickupSections[19]={
        "coin_small","coin_big","diamond1","diamond2","diamond3","diamond4",
        "eye","ring","crown","goblet","star1","star2","life","armor",
        "freeze","sleep","lava_boots","ice_boots","lucky_star"
    };
    for(std::uint8_t kind=0;kind<19;++kind) {
        const auto name=pickups.get(kPickupSections[kind],"sound");
        if(!name)throw std::runtime_error("Missing pickup sound");
        pickups_[kind]=name->utf8;
    }
    const auto hero=read_ini(assets.read("data/objects/hero/cat.ini"));
    const auto tutorial=read_ini(assets.read("data/objects/tutorial/tutorial.ini"));
    auto feedback=[&](const IniFile& ini,const std::string& section,const std::string& key) {
        const auto name=ini.get(section,"name");const auto ms=ini.integer(section,"period").value_or(0);
        if(!name||ms<=0||ms>60000)throw std::runtime_error("Invalid audio feedback definition");
        feedback_[key]={name->utf8,static_cast<unsigned>((ms+9)/10),0};
    };
    feedback(hero,"snd_run","run");feedback(hero,"snd_walk","walk");feedback(hero,"snd_crouch","crouch");
    feedback(hero,"snd_swim","swim");feedback(tutorial,"snd_talk","tutorial");
    const auto turtle=read_ini(assets.read("data/objects/turtle/turtle.ini")).get("sound","stun");
    if(!turtle)throw std::runtime_error("Missing turtle sound");
    turtle_=turtle->utf8;
}
void GameplayAudio::reset(const AudioTick& tick) {
    previous_=tick;
    spoken_tutorial_.clear();
    for(auto& f:feedback_)f.second.last=tick.hero.tick;
}
std::vector<std::string> GameplayAudio::advance(const AudioTick& tick) {
    std::vector<std::string> out;
    const auto& h=tick.hero;const auto& p=previous_.hero;
    if(h.tick==p.tick)return out;
    if(h.tick<p.tick){reset(tick);return out;}
    // Edge projection is intentionally independent of renderer and input polling.
    if(h.double_jump&&!p.double_jump)out.push_back("HERO_DOUBLE_JUMP");
    else if(h.boost_remaining>p.boost_remaining&&!h.swimming&&h.jumping)out.push_back("HERO_JUMP");
    if(h.grounded&&!p.grounded&&p.velocity.y>0&&!h.swimming)out.push_back("HERO_LAND");
    if(h.damage_count>p.damage_count)out.push_back("HERO_DAMAGE");
    if(h.death_requested&&!p.death_requested)out.push_back("HERO_DEATH");
    if(h.swim_boost>p.swim_boost)out.push_back("HERO_WATER_ATTACK");
    if(h.win_phase==2&&p.win_phase!=2)out.push_back("HERO_WIN");
    for(auto kind:tick.pickups){const auto sound=pickups_.find(kind);if(sound!=pickups_.end())out.push_back(sound->second);}
    for(std::size_t n=0;n<tick.checkpoints;++n)out.push_back("CHECKPOINT");
    for(std::size_t n=0;n<tick.secrets;++n)out.push_back("FOUND_SECRET"); // Provisional string mapping.
    for(const auto& combat:tick.combat) {
        if(combat.defeated)out.push_back(turtle_);
        out.push_back("HERO_MONSTER");
    }
    for(std::size_t n=0;n<tick.entrances.size()&&n<previous_.entrances.size();++n) {
        const auto phase=tick.entrances[n],old=previous_.entrances[n];
        if(phase==old)continue;
        if(phase==EntrancePhase::RaisingFlag)out.push_back("WIN_FLAG");
        else if(phase==EntrancePhase::Destroying)out.push_back("WIN_START_DESTRUCTION");
        else if(phase==EntrancePhase::Open)out.push_back("WIN_FINISH_DESTRUCTION");
    }
    for(const auto& snd:tick.platform_sounds)out.push_back(snd);
    for(const auto& snd:tick.enemy_sounds)out.push_back(snd);
    for(const auto& snd:tick.hazard_sounds)out.push_back(snd);
    auto feedback=[&](const std::string& key,bool active) {
        auto& f=feedback_.at(key);
        if(active&&h.tick-f.last>=f.period){out.push_back(f.key);f.last=h.tick;return true;}
        return false;
    };
    const bool moving=h.grounded&&!h.death_requested&&!h.win_phase;
    for(const auto* name:{"run","walk","crouch"})feedback(name,moving&&h.animation==name&&h.position.x!=p.position.x);
    feedback("swim",h.swimming&&h.animation=="swim");
    // Portable once-per-prompt speech avoids overlapping long samples; original
    // feedback's repeated500ms requests remain a documented fidelity limit.
    if(tick.tutorial.empty())spoken_tutorial_.clear();
    if(feedback("tutorial",!tick.tutorial.empty()&&tick.tutorial!=spoken_tutorial_))spoken_tutorial_=tick.tutorial;
    previous_=tick;return out;
}
}
