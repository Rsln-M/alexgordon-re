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
double number(const IniFile& ini,const std::string& section,const char* key,double fallback) {
    const auto value=ini.get(section,key);if(!value)return fallback;
    std::size_t count=0;const double result=std::stod(value->utf8,&count);
    if(count!=value->utf8.size()||!std::isfinite(result))throw std::runtime_error("Invalid sound configuration value");
    return result;
}
}
SoundCatalog::SoundCatalog(const Manifest& manifest,const IniFile& ini) {
    for(const auto& entry:manifest.entries)if(entry.kind=="Sound") {
        const auto key=entry.id.rfind("SOUND_",0)==0?entry.id.substr(6):entry.id;
        const auto volume=number(ini,key,"vol",1),pan=number(ini,key,"pan",0);
        if(volume<0||volume>1||pan< -1||pan>1)throw std::runtime_error("Sound volume/pan outside range");
        if(!clips_.emplace(key,SoundClip{entry.path,volume,pan}).second)throw std::runtime_error("Duplicate sound key");
    }
    for(const auto& e:ini.entries)if(e.is_section) {
        std::vector<std::string> links;
        for(unsigned n=0;n<64;++n){const auto link=ini.get(e.section,"link"+std::to_string(n));if(!link)break;links.push_back(link->utf8);}
        if(!links.empty())groups_[e.section]=std::move(links);
    }
    for(const auto& group:groups_)for(const auto& key:group.second)
        if(!clips_.count(key))throw std::runtime_error("Unresolved sound variant: "+key);
}
SoundClip SoundCatalog::select(const std::string& key) {
    auto name=key;
    const auto group=groups_.find(key);
    if(group!=groups_.end()) {rng_=rng_*1664525u+1013904223u;name=group->second.at(rng_%group->second.size());}
    const auto clip=clips_.find(name);if(clip==clips_.end())throw std::runtime_error("Unknown sound: "+name);
    return clip->second;
}
namespace {
class DeviceAudio final:public AudioBackend {
public:
    explicit DeviceAudio(const AssetSource& assets):assets_(assets) {
#ifdef AG_HAS_MIXER
        try {
            catalog_=std::make_unique<SoundCatalog>(read_manifest(assets.read("data/data.xml")),read_ini(assets.read("data/sound/sound.ini")));
            if(SDL_InitSubSystem(SDL_INIT_AUDIO)!=0)throw std::runtime_error(SDL_GetError());
            initialized_=true;
            mixer_=true;if(!(Mix_Init(MIX_INIT_OGG)&MIX_INIT_OGG))throw std::runtime_error(Mix_GetError());
            if(Mix_OpenAudio(44100,AUDIO_S16SYS,2,1024)!=0)throw std::runtime_error(Mix_GetError());
            opened_=true;Mix_AllocateChannels(32);
        } catch(const std::exception& e){status_=e.what();}
#else
        status_="SDL2_mixer was not available at build time";
#endif
    }
    ~DeviceAudio() override {
#ifdef AG_HAS_MIXER
        if(opened_){Mix_HaltChannel(-1);Mix_HaltMusic();}
        if(music_)Mix_FreeMusic(music_);
        for(const auto& entry:chunks_)Mix_FreeChunk(entry.second);
        if(opened_)Mix_CloseAudio();
        if(mixer_)Mix_Quit();
        if(initialized_)SDL_QuitSubSystem(SDL_INIT_AUDIO);
#endif
    }
    void effect(const std::string& key) override {
#ifdef AG_HAS_MIXER
        if(!opened_||(held_&&key!="BUTTON")||!levels_.effects)return;
        try {
            const auto clip=catalog_->select(key);
            auto it=chunks_.find(clip.path);
            if(it==chunks_.end()) {
                auto* chunk=Mix_LoadWAV(assets_.resolve(clip.path).c_str());
                if(!chunk)throw std::runtime_error(Mix_GetError());
                it=chunks_.emplace(clip.path,chunk).first;
            }
            const auto channel=Mix_GroupAvailable(-1);if(channel<0)return; // Bounded channel exhaustion drops the cue.
            Mix_Volume(channel,static_cast<int>(clip.volume*levels_.effects*MIX_MAX_VOLUME/100));
            // sound.ini pan is a spatial multiplier (0x496b60), not a fixed
            // balance. Centered portable subset; distance attenuation deferred.
            Mix_SetPanning(channel,255,255);
            if(Mix_PlayChannel(channel,it->second,0)<0)throw std::runtime_error(Mix_GetError());
            gains_[channel]=clip.volume;
        } catch(const std::exception& e){status_=e.what();}
#else
        (void)key;
#endif
    }
    void music(const std::string& path) override {
#ifdef AG_HAS_MIXER
        if(!opened_||path==track_)return;
        Mix_HaltMusic();if(music_){Mix_FreeMusic(music_);music_=nullptr;}track_.clear();
        if(path.empty())return;
        try {
            music_=Mix_LoadMUS(assets_.resolve(path).c_str());if(!music_)throw std::runtime_error(Mix_GetError());
            if(Mix_PlayMusic(music_,-1)!=0)throw std::runtime_error(Mix_GetError());
            track_=path;Mix_VolumeMusic(static_cast<int>(levels_.music*MIX_MAX_VOLUME/100));if(held_)Mix_PauseMusic();
        } catch(const std::exception& e){status_=e.what();}
#else
        (void)path;
#endif
    }
    void volumes(const Settings& s) override {
        levels_=s;
#ifdef AG_HAS_MIXER
        if(!opened_)return;
        Mix_VolumeMusic(static_cast<int>(s.music*MIX_MAX_VOLUME/100));
        for(const auto& gain:gains_)Mix_Volume(gain.first,static_cast<int>(gain.second*s.effects*MIX_MAX_VOLUME/100));
#endif
    }
    void paused(bool p) override {
#ifdef AG_HAS_MIXER
        if(opened_&&p!=held_) {
            if(p){Mix_Pause(-1);Mix_PauseMusic();}else {Mix_Resume(-1);Mix_ResumeMusic();}
        }
#endif
        held_=p;
    }
    void clear() override {
#ifdef AG_HAS_MIXER
        if(opened_)Mix_HaltChannel(-1);
        gains_.clear();
#endif
    }
    std::string status() const override{return status_;}
private:
    const AssetSource& assets_;
    Settings levels_;
    bool held_=false;
    std::string status_;
#ifdef AG_HAS_MIXER
    bool initialized_=false,mixer_=false,opened_=false;
    std::unique_ptr<SoundCatalog> catalog_;
    std::map<std::string,Mix_Chunk*> chunks_;
    std::map<int,double> gains_;
    Mix_Music* music_=nullptr;
    std::string track_;
#endif
};
}
std::unique_ptr<AudioBackend> make_audio(const AssetSource& assets){return std::make_unique<DeviceAudio>(assets);}
}
