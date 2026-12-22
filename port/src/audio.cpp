#include "alexgordon/audio.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#ifdef AG_HAS_MIXER
#include <SDL.h>
#include <SDL_mixer.h>
#endif

namespace ag {
namespace {
double number(const IniFile& ini, const std::string& section, const char* key, double fallback) {
    const auto value = ini.get(section, key);
    if (!value) return fallback;
    std::size_t count = 0;
    const double result = std::stod(value->utf8, &count);
    if (count != value->utf8.size() || !std::isfinite(result)) {
        throw std::runtime_error("Invalid sound configuration value");
    }
    return result;
}
} // namespace

SpatialMix compute_spatial_mix(const SoundClip& clip, double dx, double dy) {
    const double dist_sq = dx * dx + dy * dy;
    const double range_sq = clip.range * clip.range;
    if (dist_sq > range_sq) {
        return {false, 0.0, 0.0, 0, 0};
    }
    const double gain = std::clamp(clip.volume + (clip.min_volume - clip.volume) * (dist_sq / range_sq), 0.0, 1.0);
    const double norm_x = std::clamp(dx / clip.pan_range, -1.0, 1.0);
    const double pan = std::clamp(clip.pan * norm_x, -1.0, 1.0);
    const auto left = pan > 0.0 ? static_cast<std::uint8_t>(std::lround(255.0 * (1.0 - pan))) : std::uint8_t{255};
    const auto right = pan < 0.0 ? static_cast<std::uint8_t>(std::lround(255.0 * (1.0 + pan))) : std::uint8_t{255};
    return {true, gain, pan, left, right};
}

SoundCatalog::SoundCatalog(const Manifest& manifest, const IniFile& ini) {
    for (const auto& entry : manifest.entries) {
        if (entry.kind == "Sound") {
            const auto key = entry.id.rfind("SOUND_", 0) == 0 ? entry.id.substr(6) : entry.id;
            const double volume = number(ini, key, "vol", 1.0);
            const double min_volume = number(ini, key, "min_vol", 0.0);
            const double pan = number(ini, key, "pan", 0.0);
            const double range = number(ini, key, "range", 400.0);
            const double pan_range = number(ini, key, "pan_range", 400.0);
            if (volume < 0.0 || volume > 1.0 || min_volume < 0.0 || min_volume > 1.0 ||
                pan < -1.0 || pan > 1.0 || range <= 0.0 || pan_range <= 0.0) {
                throw std::runtime_error("Sound volume/pan/range outside valid range");
            }
            if (!clips_.emplace(key, SoundClip{entry.path, volume, min_volume, pan, range, pan_range}).second) {
                throw std::runtime_error("Duplicate sound key");
            }
        }
    }
    for (const auto& e : ini.entries) {
        if (e.is_section) {
            std::vector<std::string> links;
            for (unsigned n = 0; n < 64; ++n) {
                const auto link = ini.get(e.section, "link" + std::to_string(n));
                if (!link) break;
                links.push_back(link->utf8);
            }
            if (!links.empty()) groups_[e.section] = std::move(links);
        }
    }
    for (const auto& group : groups_) {
        for (const auto& key : group.second) {
            if (!clips_.count(key)) throw std::runtime_error("Unresolved sound variant: " + key);
        }
    }
}

SoundClip SoundCatalog::select(const std::string& key) {
    auto name = key;
    const auto group = groups_.find(key);
    if (group != groups_.end()) {
        rng_ = rng_ * 1664525u + 1013904223u;
        name = group->second.at(rng_ % group->second.size());
    }
    const auto clip = clips_.find(name);
    if (clip == clips_.end()) throw std::runtime_error("Unknown sound: " + name);
    return clip->second;
}

namespace {
class DeviceAudio final : public AudioBackend {
public:
    explicit DeviceAudio(const AssetSource& assets) : assets_(assets) {
#ifdef AG_HAS_MIXER
        try {
            catalog_ = std::make_unique<SoundCatalog>(
                read_manifest(assets.read("data/data.xml")),
                read_ini(assets.read("data/sound/sound.ini")));
            if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) throw std::runtime_error(SDL_GetError());
            initialized_ = true;
            mixer_ = true;
            if (!(Mix_Init(MIX_INIT_OGG) & MIX_INIT_OGG)) throw std::runtime_error(Mix_GetError());
            if (Mix_OpenAudio(44100, AUDIO_S16SYS, 2, 1024) != 0) throw std::runtime_error(Mix_GetError());
            opened_ = true;
            Mix_AllocateChannels(32);
        } catch (const std::exception& e) {
            status_ = e.what();
        }
#else
        status_ = "SDL2_mixer was not available at build time";
#endif
    }

    ~DeviceAudio() override {
#ifdef AG_HAS_MIXER
        if (opened_) { Mix_HaltChannel(-1); Mix_HaltMusic(); }
        if (music_) Mix_FreeMusic(music_);
        for (const auto& entry : chunks_) Mix_FreeChunk(entry.second);
        if (opened_) Mix_CloseAudio();
        if (mixer_) Mix_Quit();
        if (initialized_) SDL_QuitSubSystem(SDL_INIT_AUDIO);
#endif
    }

    void effect(const std::string& key) override {
        play_one_shot(key, false, 0.0, 0.0);
    }

    void effect_at(const std::string& key, double dx, double dy) override {
        play_one_shot(key, true, dx, dy);
    }

    void music(const std::string& path) override {
        start_music(path, 0u);
    }

    void music_fade(const std::string& path, unsigned fade_ms) override {
        start_music(path, fade_ms);
    }

    void set_loop(const std::string& slot, const std::string& key, bool active,
                  double dx = 0.0, double dy = 0.0, bool positional = false) override {
#ifdef AG_HAS_MIXER
        if (!opened_) return;
        auto it = loops_.find(slot);
        if (!active) {
            if (it != loops_.end()) {
                if (it->second.channel >= 0) {
                    Mix_HaltChannel(it->second.channel);
                    gains_.erase(it->second.channel);
                }
                loops_.erase(it);
            }
            return;
        }
        try {
            const auto clip = catalog_->select(key);
            const auto mix = positional
                ? compute_spatial_mix(clip, dx, dy)
                : SpatialMix{true, clip.volume, 0.0, 255, 255};
            if (!mix.audible) {
                if (it != loops_.end() && it->second.channel >= 0) {
                    Mix_HaltChannel(it->second.channel);
                    gains_.erase(it->second.channel);
                    loops_.erase(it);
                }
                return;
            }
            if (it != loops_.end() && it->second.key == key &&
                it->second.channel >= 0 && Mix_Playing(it->second.channel)) {
                Mix_Volume(it->second.channel, static_cast<int>(mix.gain * levels_.effects * MIX_MAX_VOLUME / 100));
                Mix_SetPanning(it->second.channel, mix.left, mix.right);
                it->second.gain = mix.gain;
                gains_[it->second.channel] = mix.gain;
                return;
            }
            if (it != loops_.end()) {
                if (it->second.channel >= 0) {
                    Mix_HaltChannel(it->second.channel);
                    gains_.erase(it->second.channel);
                }
                loops_.erase(it);
            }
            Mix_Chunk* chunk = load_chunk(clip.path);
            const int channel = Mix_GroupAvailable(-1);
            if (channel < 0) return;
            Mix_Volume(channel, static_cast<int>(mix.gain * levels_.effects * MIX_MAX_VOLUME / 100));
            Mix_SetPanning(channel, mix.left, mix.right);
            if (Mix_PlayChannel(channel, chunk, -1) < 0) throw std::runtime_error(Mix_GetError());
            if (held_) Mix_Pause(channel);
            gains_[channel] = mix.gain;
            loops_[slot] = LoopChannel{key, channel, mix.gain};
        } catch (const std::exception& e) {
            status_ = e.what();
        }
#else
        (void)slot; (void)key; (void)active; (void)dx; (void)dy; (void)positional;
#endif
    }

    void volumes(const Settings& s) override {
        levels_ = s;
#ifdef AG_HAS_MIXER
        if (!opened_) return;
        Mix_VolumeMusic(static_cast<int>(s.music * MIX_MAX_VOLUME / 100));
        for (const auto& gain : gains_) {
            Mix_Volume(gain.first, static_cast<int>(gain.second * s.effects * MIX_MAX_VOLUME / 100));
        }
#endif
    }

    void paused(bool p) override {
#ifdef AG_HAS_MIXER
        if (opened_ && p != held_) {
            if (p) { Mix_Pause(-1); Mix_PauseMusic(); }
            else { Mix_Resume(-1); Mix_ResumeMusic(); }
        }
#endif
        held_ = p;
    }

    void clear() override {
#ifdef AG_HAS_MIXER
        if (opened_) Mix_HaltChannel(-1);
        gains_.clear();
        loops_.clear();
#endif
    }

    std::string status() const override { return status_; }

private:
#ifdef AG_HAS_MIXER
    struct LoopChannel {
        std::string key;
        int channel = -1;
        double gain = 1.0;
    };

    Mix_Chunk* load_chunk(const std::string& path) {
        auto it = chunks_.find(path);
        if (it == chunks_.end()) {
            auto* chunk = Mix_LoadWAV(assets_.resolve(path).c_str());
            if (!chunk) throw std::runtime_error(Mix_GetError());
            it = chunks_.emplace(path, chunk).first;
        }
        return it->second;
    }

    void play_one_shot(const std::string& key, bool positional, double dx, double dy) {
        if (!opened_ || (held_ && key != "BUTTON") || !levels_.effects) return;
        try {
            const auto clip = catalog_->select(key);
            const auto mix = positional
                ? compute_spatial_mix(clip, dx, dy)
                : SpatialMix{true, clip.volume, 0.0, 255, 255};
            if (!mix.audible) return;
            Mix_Chunk* chunk = load_chunk(clip.path);
            const auto channel = Mix_GroupAvailable(-1);
            if (channel < 0) return; // Bounded channel exhaustion drops the cue.
            Mix_Volume(channel, static_cast<int>(mix.gain * levels_.effects * MIX_MAX_VOLUME / 100));
            Mix_SetPanning(channel, mix.left, mix.right);
            if (Mix_PlayChannel(channel, chunk, 0) < 0) throw std::runtime_error(Mix_GetError());
            gains_[channel] = mix.gain;
        } catch (const std::exception& e) {
            status_ = e.what();
        }
    }

    void start_music(const std::string& path, unsigned fade_ms) {
        if (!opened_ || path == track_) return;
        Mix_HaltMusic();
        if (music_) { Mix_FreeMusic(music_); music_ = nullptr; }
        track_.clear();
        if (path.empty()) return;
        try {
            music_ = Mix_LoadMUS(assets_.resolve(path).c_str());
            if (!music_) throw std::runtime_error(Mix_GetError());
            const int rc = fade_ms > 0
                ? Mix_FadeInMusic(music_, -1, static_cast<int>(fade_ms))
                : Mix_PlayMusic(music_, -1);
            if (rc != 0) throw std::runtime_error(Mix_GetError());
            track_ = path;
            Mix_VolumeMusic(static_cast<int>(levels_.music * MIX_MAX_VOLUME / 100));
            if (held_) Mix_PauseMusic();
        } catch (const std::exception& e) {
            status_ = e.what();
        }
    }
#else
    void play_one_shot(const std::string& key, bool positional, double dx, double dy) {
        (void)key; (void)positional; (void)dx; (void)dy;
    }
    void start_music(const std::string& path, unsigned fade_ms) {
        (void)path; (void)fade_ms;
    }
#endif

    const AssetSource& assets_;
    Settings levels_;
    bool held_ = false;
    std::string status_;
#ifdef AG_HAS_MIXER
    bool initialized_ = false, mixer_ = false, opened_ = false;
    std::unique_ptr<SoundCatalog> catalog_;
    std::map<std::string, Mix_Chunk*> chunks_;
    std::map<int, double> gains_;
    std::map<std::string, LoopChannel> loops_;
    Mix_Music* music_ = nullptr;
    std::string track_;
#endif
};
} // namespace

std::unique_ptr<AudioBackend> make_audio(const AssetSource& assets) {
    return std::make_unique<DeviceAudio>(assets);
}
} // namespace ag
