#pragma once
#include "alexgordon/resources.hpp"
#include "alexgordon/settings.hpp"
#include <memory>

namespace ag {
struct SoundClip {std::string path;double volume=1,pan=0;};
// Manifest paths and sound.ini groups. Variant RNG is separate portable policy.
class SoundCatalog {
public:
    SoundCatalog(const Manifest&,const IniFile&);
    SoundClip select(const std::string& key);
    const std::map<std::string,SoundClip>& clips() const {return clips_;}
private:
    std::map<std::string,SoundClip> clips_;
    std::map<std::string,std::vector<std::string>> groups_;
    std::uint32_t rng_=1;
};
class AudioBackend {
public:
    virtual ~AudioBackend()=default;
    virtual void effect(const std::string& key)=0;
    virtual void music(const std::string& path)=0; // Empty path stops music.
    virtual void volumes(const Settings&)=0;
    virtual void paused(bool)=0;
    virtual void clear()=0; // Transient channels only.
    virtual std::string status() const=0;
};
// No device initialization: deterministic dispatch oracle, separate from CLI traces.
class SilentAudio final:public AudioBackend {
public:
    std::vector<std::string> events;
    Settings levels;
    bool held=false;
    std::string track;
    void effect(const std::string& key) override {if((!held||key=="BUTTON")&&levels.effects)events.push_back(key);}
    void music(const std::string& path) override {track=path;}
    void volumes(const Settings& s) override {levels=s;}
    void paused(bool p) override {held=p;}
    void clear() override {events.clear();}
    std::string status() const override {return {};}
};
// Device failure is nonfatal and reported via status(). No original asset writes.
std::unique_ptr<AudioBackend> make_audio(const AssetSource&);
}
