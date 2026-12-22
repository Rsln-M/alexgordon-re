#include "alexgordon/gameplay_audio.hpp"
#include <stdexcept>

namespace ag {
AudioTick audio_tick(const LevelSession& s) {
    AudioTick out;
    out.hero = s.hero().state();
    out.air = s.state().air;
    out.maximum_air = s.state().maximum_air;
    out.air_recharging = s.air_recharging();
    out.listener = out.hero.position;
    for (const auto& e : s.events()) {
        out.pickups.push_back(e.kind);
        out.pickup_positions.push_back(e.position);
    }
    out.checkpoints = s.checkpoint_events().size();
    for (const auto& e : s.checkpoint_events()) {
        out.checkpoint_positions.push_back(e.position);
    }
    out.secrets = s.guidance().secret_events().size();
    out.combat = s.combat_events();
    for (const auto& e : s.entrances()) {
        out.entrances.push_back(e.simulation.state().phase);
        out.entrance_positions.push_back(e.door.position);
    }
    out.platform_sounds = s.platform_sounds();
    out.enemy_sounds = s.enemy_sounds();
    out.hazard_sounds = s.hazard_sounds();
    for (const auto& ps : s.positioned_sounds()) {
        out.positional_sounds.push_back({ps.key, ps.position.x, ps.position.y, true});
    }
    if (const auto* p = s.guidance().prompt()) out.tutorial = p->key;
    return out;
}

GameplayAudio::GameplayAudio(const AssetSource& assets) {
    const auto pickups = read_ini(assets.read("data/objects/bonus/bonus.ini"));
    static constexpr const char* kPickupSections[19] = {
        "coin_small", "coin_big", "diamond1", "diamond2", "diamond3", "diamond4",
        "eye", "ring", "crown", "goblet", "star1", "star2", "life", "armor",
        "freeze", "sleep", "lava_boots", "ice_boots", "lucky_star"
    };
    for (std::uint8_t kind = 0; kind < 19; ++kind) {
        const auto name = pickups.get(kPickupSections[kind], "sound");
        if (!name) throw std::runtime_error("Missing pickup sound");
        pickups_[kind] = name->utf8;
    }
    const auto hero = read_ini(assets.read("data/objects/hero/cat.ini"));
    const auto tutorial = read_ini(assets.read("data/objects/tutorial/tutorial.ini"));
    auto feedback = [&](const IniFile& ini, const std::string& section, const std::string& key) {
        const auto name = ini.get(section, "name");
        const auto ms = ini.integer(section, "period").value_or(0);
        if (!name || ms <= 0 || ms > 60000) throw std::runtime_error("Invalid audio feedback definition");
        feedback_[key] = {name->utf8, static_cast<unsigned>((ms + 9) / 10), 0};
    };
    feedback(hero, "snd_run", "run");
    feedback(hero, "snd_walk", "walk");
    feedback(hero, "snd_crouch", "crouch");
    feedback(hero, "snd_stair", "stair");
    feedback(hero, "snd_rope", "rope");
    feedback(hero, "snd_clime", "clime");
    feedback(hero, "snd_air_warning", "air_warning");
    feedback(hero, "snd_swim", "swim");
    feedback(tutorial, "snd_talk", "tutorial");
    const auto turtle = read_ini(assets.read("data/objects/turtle/turtle.ini")).get("sound", "stun");
    if (!turtle) throw std::runtime_error("Missing turtle sound");
    turtle_ = turtle->utf8;
}

void GameplayAudio::reset(const AudioTick& tick) {
    previous_ = tick;
    spoken_tutorial_.clear();
    for (auto& f : feedback_) f.second.last = tick.hero.tick;
}

std::vector<std::string> GameplayAudio::advance(const AudioTick& tick) {
    const auto spatial = advance_spatial(tick);
    std::vector<std::string> out;
    out.reserve(spatial.size());
    for (const auto& cue : spatial) out.push_back(cue.key);
    return out;
}

std::vector<AudioCue> GameplayAudio::advance_spatial(const AudioTick& tick) {
    std::vector<AudioCue> out;
    const auto& h = tick.hero;
    const auto& p = previous_.hero;
    if (h.tick == p.tick) return out;
    if (h.tick < p.tick) { reset(tick); return out; }

    auto emit = [&](const std::string& key) {
        out.push_back({key, 0.0, 0.0, false});
    };
    auto emit_at = [&](const std::string& key, CollisionVec pos) {
        out.push_back({key,
                       static_cast<double>(pos.x) - static_cast<double>(tick.listener.x),
                       static_cast<double>(pos.y) - static_cast<double>(tick.listener.y),
                       true});
    };

    // Edge projection is intentionally independent of renderer and input polling.
    if (h.double_jump && !p.double_jump) emit("HERO_DOUBLE_JUMP");
    else if (h.boost_remaining > p.boost_remaining && !h.swimming && h.jumping) emit("HERO_JUMP");
    if (h.grounded && !p.grounded && p.velocity.y > 0 && !h.swimming) emit("HERO_LAND");
    if (h.in_water && !p.in_water && !h.death_requested) emit("HERO_WATER_DROP");
    if (h.damage_count > p.damage_count) emit("HERO_DAMAGE");
    if (h.death_requested && !p.death_requested) emit("HERO_DEATH");
    if (h.swim_boost > p.swim_boost) emit("HERO_WATER_ATTACK");
    if (h.win_phase == 2 && p.win_phase != 2) emit("HERO_WIN");

    for (std::size_t i = 0; i < tick.pickups.size(); ++i) {
        const auto sound = pickups_.find(tick.pickups[i]);
        if (sound != pickups_.end()) {
            if (i < tick.pickup_positions.size()) emit_at(sound->second, tick.pickup_positions[i]);
            else emit(sound->second);
        }
    }
    for (std::size_t n = 0; n < tick.checkpoints; ++n) {
        if (n < tick.checkpoint_positions.size()) emit_at("CHECKPOINT", tick.checkpoint_positions[n]);
        else emit("CHECKPOINT");
    }
    for (std::size_t n = 0; n < tick.secrets; ++n) emit("FOUND_SECRET"); // Provisional string mapping.
    for (const auto& combat : tick.combat) {
        const bool has_pos = (combat.position.x != 0.0f || combat.position.y != 0.0f ||
                              tick.listener.x != 0.0f || tick.listener.y != 0.0f);
        if (combat.defeated) {
            if (has_pos) emit_at(turtle_, combat.position);
            else emit(turtle_);
        }
        emit("HERO_MONSTER");
    }
    for (std::size_t n = 0; n < tick.entrances.size() && n < previous_.entrances.size(); ++n) {
        const auto phase = tick.entrances[n], old = previous_.entrances[n];
        if (phase == old) continue;
        const bool has_pos = n < tick.entrance_positions.size();
        auto emit_ent = [&](const std::string& key) {
            if (has_pos) emit_at(key, tick.entrance_positions[n]);
            else emit(key);
        };
        if (phase == EntrancePhase::RaisingFlag) emit_ent("WIN_FLAG");
        else if (phase == EntrancePhase::Destroying) emit_ent("WIN_START_DESTRUCTION");
        else if (phase == EntrancePhase::Open) emit_ent("WIN_FINISH_DESTRUCTION");
    }

    if (!tick.positional_sounds.empty()) {
        for (const auto& ps : tick.positional_sounds) {
            if (ps.positional) emit_at(ps.key, {ps.x, ps.y});
            else emit(ps.key);
        }
    } else {
        for (const auto& snd : tick.platform_sounds) emit(snd);
        for (const auto& snd : tick.enemy_sounds) emit(snd);
        for (const auto& snd : tick.hazard_sounds) emit(snd);
    }

    auto feedback = [&](const std::string& key, bool active) {
        auto& f = feedback_.at(key);
        if (active && h.tick - f.last >= f.period) {
            emit(f.key);
            f.last = h.tick;
            return true;
        }
        return false;
    };
    const bool moving = h.grounded && !h.death_requested && !h.win_phase;
    for (const auto* name : {"run", "walk", "crouch"}) {
        feedback(name, moving && h.animation == name && h.position.x != p.position.x);
    }
    const bool climb_moved = h.climbing && (h.position.x != p.position.x || h.position.y != p.position.y);
    feedback("stair", climb_moved && !h.climbing_rope);
    feedback("rope", climb_moved && h.climbing_rope);
    const bool tunnel_moved = (h.animation == "tunnel" || h.animation == "tunnel_in") && h.position.y != p.position.y;
    feedback("clime", tunnel_moved);
    feedback("swim", h.swimming && h.animation == "swim");
    feedback("air_warning",
             h.swimming && !h.death_requested &&
             tick.maximum_air > 0.0f && tick.air > 0.0f && tick.air < tick.maximum_air * 0.25f);

    if (tick.tutorial.empty()) spoken_tutorial_.clear();
    if (feedback("tutorial", !tick.tutorial.empty() && tick.tutorial != spoken_tutorial_)) {
        spoken_tutorial_ = tick.tutorial;
    }

    previous_ = tick;
    return out;
}

AmbientLoops GameplayAudio::loops(const AudioTick& tick) const {
    AmbientLoops out;
    if (tick.hero.swimming && !tick.hero.death_requested) {
        out.water_idle = (tick.hero.animation == "swim_idle");
        out.air_charge = tick.air_recharging ||
                         (tick.maximum_air > 0.0f && tick.air > previous_.air && tick.air < tick.maximum_air);
    }
    return out;
}
} // namespace ag
