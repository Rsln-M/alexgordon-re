#pragma once
#include "alexgordon/resources.hpp"
#include "alexgordon/settings.hpp"
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace ag {
struct SoundClip {
    std::string path;
    double volume = 1.0;
    double min_volume = 0.0;
    double pan = 0.0;
    double range = 400.0;
    double pan_range = 400.0;
};
struct SpatialMix {
    bool audible = true;
    double gain = 1.0;
    double pan = 0.0;
    std::uint8_t left = 255;
    std::uint8_t right = 255;
};
// Positional attenuation and stereo pan formula (0x4964d0 / 0x496b60).
SpatialMix compute_spatial_mix(const SoundClip& clip, double dx, double dy);

// Manifest paths and sound.ini groups. Variant RNG is separate portable policy.
class SoundCatalog {
public:
    SoundCatalog(const Manifest&, const IniFile&);
    SoundClip select(const std::string& key);
    const std::map<std::string, SoundClip>& clips() const { return clips_; }
private:
    std::map<std::string, SoundClip> clips_;
    std::map<std::string, std::vector<std::string>> groups_;
    std::uint32_t rng_ = 1;
};

class AudioBackend {
public:
    virtual ~AudioBackend() = default;
    virtual void effect(const std::string& key) = 0;
    virtual void effect_at(const std::string& key, double dx, double dy) { (void)dx; (void)dy; effect(key); }
    virtual void music(const std::string& path) = 0; // Empty path stops music.
    virtual void music_fade(const std::string& path, unsigned fade_ms) { (void)fade_ms; music(path); }
    virtual void set_loop(const std::string& slot, const std::string& key, bool active,
                          double dx = 0.0, double dy = 0.0, bool positional = false) {
        (void)slot; (void)key; (void)active; (void)dx; (void)dy; (void)positional;
    }
    virtual void volumes(const Settings&) = 0;
    virtual void paused(bool) = 0;
    virtual void clear() = 0; // Transient channels and loops only.
    virtual std::string status() const = 0;
};

// No device initialization: deterministic dispatch oracle, separate from CLI traces.
class SilentAudio final : public AudioBackend {
public:
    struct RecordedCue {
        std::string key;
        bool positional = false;
        double dx = 0.0;
        double dy = 0.0;
    };
    std::vector<std::string> events;
    std::vector<RecordedCue> spatial_events;
    std::map<std::string, std::string> active_loops;
    Settings levels;
    bool held = false;
    std::string track;
    unsigned last_fade_ms = 0;

    void effect(const std::string& key) override {
        if ((!held || key == "BUTTON") && levels.effects) {
            events.push_back(key);
            spatial_events.push_back({key, false, 0.0, 0.0});
        }
    }
    void effect_at(const std::string& key, double dx, double dy) override {
        if ((!held || key == "BUTTON") && levels.effects) {
            events.push_back(key);
            spatial_events.push_back({key, true, dx, dy});
        }
    }
    void music(const std::string& path) override { track = path; last_fade_ms = 0; }
    void music_fade(const std::string& path, unsigned fade_ms) override { track = path; last_fade_ms = fade_ms; }
    void set_loop(const std::string& slot, const std::string& key, bool active,
                  double dx = 0.0, double dy = 0.0, bool positional = false) override {
        (void)dx; (void)dy; (void)positional;
        if (active) active_loops[slot] = key;
        else active_loops.erase(slot);
    }
    void volumes(const Settings& s) override { levels = s; }
    void paused(bool p) override { held = p; }
    void clear() override { events.clear(); spatial_events.clear(); active_loops.clear(); }
    std::string status() const override { return {}; }
};

// Device failure is nonfatal and reported via status(). No original asset writes.
std::unique_ptr<AudioBackend> make_audio(const AssetSource&);
}
