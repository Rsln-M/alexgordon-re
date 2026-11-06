#include "alexgordon/gameplay_audio.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#ifdef AG_TEST_HAS_MIXER
#include <SDL.h>
#include <SDL_mixer.h>
#endif
namespace {
unsigned checks=0;
void check(bool ok,const char* why){++checks;if(!ok)throw std::runtime_error(why);}
template<class F> void rejects(F f,const char* why){bool bad=false;try{f();}catch(const std::exception&){bad=true;}check(bad,why);}
std::vector<std::uint8_t> bytes(const std::string& s){return {s.begin(),s.end()};}
void units() {
    ag::Manifest manifest;manifest.entries={{"Game","Sound","SOUND_ONE","data/one.ogg",{}},{"Game","Sound","SOUND_TWO","data/two.ogg",{}}};
    const auto ini=ag::read_ini(bytes("[ONE]\nvol=.5\npan=.3\n[TWO]\nvol=1\n[GROUP]\nlink0=ONE\nlink1=TWO\n"));
    ag::SoundCatalog a(manifest,ini),b(manifest,ini);
    check(a.select("ONE").volume==.5&&a.select("ONE").pan==.3,"authored volume/pan retained");
    for(unsigned i=0;i<100;++i)check(a.select("GROUP").path==b.select("GROUP").path,"variant stream deterministic and separate");
    rejects([&]{a.select("MISSING");},"missing sound reports error");
    rejects([&]{ag::SoundCatalog bad(manifest,ag::read_ini(bytes("[ONE]\nvol=nan\n")));},"nonfinite volume rejected");
    rejects([&]{ag::SoundCatalog bad(manifest,ag::read_ini(bytes("[ONE]\npan=2\n")));},"out of range pan rejected");
    rejects([&]{ag::SoundCatalog bad(manifest,ag::read_ini(bytes("[GROUP]\nlink0=MISSING\n")));},"missing group target rejected");
    ag::SilentAudio audio;audio.music("menu");audio.volumes({false,30,60});audio.effect("BUTTON");
    check(audio.track=="menu"&&audio.levels.music==30&&audio.events.size()==1,"silent backend captures controls/events");
    audio.paused(true);audio.effect("HERO_JUMP");check(audio.events.size()==1,"paused backend ignores new effects");
    audio.paused(false);audio.effect("HERO_JUMP");check(audio.events.size()==2,"resume accepts new effects");
    audio.clear();check(audio.events.empty()&&audio.track=="menu","clear resets transients only");
}
void projection(const ag::AssetSource& assets) {
    ag::GameplayAudio cues(assets);ag::AudioTick a;a.entrances={ag::EntrancePhase::Idle};cues.reset(a);
    check(cues.advance(a).empty(),"duplicate render cannot repeat events");
    a.hero.tick=1;a.hero.boost_remaining=49;a.hero.jumping=true;
    check(cues.advance(a)==std::vector<std::string>{"HERO_JUMP"},"jump edge cue");
    a.hero.tick=2;a.hero.double_jump=true;
    check(cues.advance(a)==std::vector<std::string>{"HERO_DOUBLE_JUMP"},"double jump edge cue");
    a.hero.tick=3;a.hero.damage_count=1;a.hero.death_requested=true;a.pickups={0,1,12,13,18};a.checkpoints=1;
    check(cues.advance(a)==std::vector<std::string>{"HERO_DAMAGE","HERO_DEATH","BONUS_COIN_SMALL","BONUS_COIN_BIG","BONUS_LIFE","BONUS_ARMOR","BONUS_SLEEP","CHECKPOINT"},"ordered damage/death/pickup/checkpoint cues");
    a.hero.tick=4;a.pickups.clear();a.checkpoints=0;a.entrances={ag::EntrancePhase::RaisingFlag};a.combat={{0,true,false,5}};a.secrets=1;
    check(cues.advance(a)==std::vector<std::string>{"FOUND_SECRET","TURTLE_STUN","HERO_MONSTER","WIN_FLAG"},"secret/turtle/flag cues");
    a.hero.tick=5;a.combat.clear();a.secrets=0;a.entrances={ag::EntrancePhase::Destroying};
    check(cues.advance(a)==std::vector<std::string>{"WIN_START_DESTRUCTION"},"destruction starts once");
    a.hero.tick=6;a.entrances={ag::EntrancePhase::Open};
    check(cues.advance(a)==std::vector<std::string>{"WIN_FINISH_DESTRUCTION"},"destruction ends once");
    a.hero.tick=7;a.hero.win_phase=2;
    check(cues.advance(a)==std::vector<std::string>{"HERO_WIN"},"win phase cue");
    cues.reset(a);check(cues.advance(a).empty(),"load/reset does not replay events");
    ag::AudioTick walk;walk.hero.animation="walk";walk.hero.grounded=true;cues.reset(walk);
    for(unsigned n=1;n<=120;++n){walk.hero.tick=n;walk.hero.position.x+=1;const auto result=cues.advance(walk);
        check((n%60==0)?result==std::vector<std::string>{"HERO_RUN"}:result.empty(),"walk feedback uses authored600ms cadence");}
    cues.reset({});ag::AudioTick talk;talk.tutorial="one";
    unsigned speeches=0;for(unsigned n=1;n<=200;++n){talk.hero.tick=n;for(const auto& key:cues.advance(talk))if(key=="TUTORIAL_SPEECH")++speeches;}
    check(speeches==1,"tutorial gate eventually plays once per prompt");
    talk.hero.tick=201;talk.tutorial.clear();cues.advance(talk);talk.hero.tick=202;talk.tutorial="one";
    check(cues.advance(talk)==std::vector<std::string>{"TUTORIAL_SPEECH"},"new prompt visit can speak again");
    const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));const auto objects=ag::decode_object_scene(map);
    std::vector<std::string> reference;
    for(unsigned hz:{30u,60u,100u,120u,144u}) {
        ag::LevelSession session(assets,map,objects,"data/maps/map1-1.map");ag::GameplayAudio dispatcher(assets);
        dispatcher.reset(ag::audio_tick(session));ag::SimulationClock clock;std::uint64_t frame=0,time=0;std::vector<std::string> trace;
        while(session.hero().state().tick<1000) {
            const auto now=++frame*1000000000ULL/hz;auto ticks=clock.advance(now-time);time=now;
            while(ticks--&&session.hero().state().tick<1000) {
                session.tick(ag::demonstration_input(session.hero().state().tick));const auto snapshot=ag::audio_tick(session);
                for(const auto& key:dispatcher.advance(snapshot))trace.push_back(std::to_string(snapshot.hero.tick)+":"+key);
                check(dispatcher.advance(snapshot).empty(),"repeat render emits nothing");
            }
        }
        if(reference.empty())reference=trace;else check(trace==reference,"audio event trace agrees across render schedules");
        check(std::count_if(trace.begin(),trace.end(),[](const auto& s){return s.find("BONUS_COIN")!=std::string::npos;})==4,"real route emits four pickup cues");
    }
}
void corpus(const char* root,bool device) {
    ag::AssetSource assets(root);const auto manifest=ag::read_manifest(assets.read("data/data.xml"));
    ag::SoundCatalog catalog(manifest,ag::read_ini(assets.read("data/sound/sound.ini")));
    check(catalog.clips().size()==135,"all135 manifest sounds indexed");
    for(const auto& entry:catalog.clips()) {
        const auto b=assets.read(entry.second.path);
        check(b.size()>4&&std::string(b.begin(),b.begin()+4)=="OggS","manifest sound exists with Ogg framing");
    }
    if(!device)projection(assets);
    if(device) {
        auto audio=ag::make_audio(assets);check(audio->status().empty(),"mixer initializes with Ogg support");
        for(const auto& entry:catalog.clips()) {audio->clear();audio->effect(entry.first);check(audio->status().empty(),"effect decodes with mixer");}
        unsigned music_count=0;
        for(const auto& path:assets.paths())if(path.rfind("data/music/",0)==0) {
            audio->music(path);check(audio->status().empty(),"music loads with mixer");audio->music("");
            ++music_count;
        }
        check(music_count==7,"all seven music tracks loaded and started");
#ifdef AG_TEST_HAS_MIXER
        audio->clear();audio->music("data/music/menu.ogg");
        audio->volumes({false,25,50});audio->effect("HERO_JUMP");audio->paused(true);
        check(Mix_PlayingMusic()&&Mix_PausedMusic(),"pause holds music playback");
        check(Mix_Playing(-1)==1&&Mix_Paused(-1)==1,"pause holds the active effect");
        check(Mix_VolumeMusic(-1)==MIX_MAX_VOLUME/4,"music preview applies independent gain");
        const auto jump=catalog.select("HERO_JUMP");
        check(Mix_Volume(0,-1)==static_cast<int>(jump.volume*50*MIX_MAX_VOLUME/100),"effect preview includes authored gain");
        audio->volumes({false,0,0});
        check(Mix_VolumeMusic(-1)==0&&Mix_Volume(0,-1)==0,"mute also silences already active voices");
        audio->effect("HERO_JUMP");check(Mix_Playing(-1)==1,"muted paused cue adds no voice");
        audio->volumes({false,100,100});audio->paused(false);
        check(!Mix_PausedMusic()&&!Mix_Paused(-1),"resume releases held music and effects");
        audio->clear();check(!Mix_Playing(-1)&&Mix_PlayingMusic(),"reset clears effects while retaining music");
        // Freeze each short preview clip so channel exhaustion is deterministic.
        audio->paused(true);
        for(unsigned n=0;n<40;++n){audio->effect("BUTTON");Mix_Pause(-1);}
        check(Mix_Playing(-1)==32&&audio->status().empty(),"channel exhaustion drops excess cues without error");
        audio->clear();audio->music("");audio->paused(false);
        check(!Mix_Playing(-1)&&!Mix_PlayingMusic(),"clear and empty track stop playback");
#endif
        audio->volumes({false,0,0});audio->paused(true);audio->clear();audio->paused(false);
        check(audio->status().empty(),"mute/pause/reset controls succeed");
        audio->volumes({false,100,100});audio->effect("MISSING_KEY_FOR_FAILURE_TEST");
        check(!audio->status().empty(),"missing sound reports error without stopping app");
        audio.reset();
        audio=ag::make_audio(assets);check(audio->status().empty(),"backend reopens after complete cleanup");
        audio->music("data/music/missing_b6f_test.ogg");
        check(!audio->status().empty(),"missing music file reports error without stopping app");
        audio->music("data/music/menu.ogg");
#ifdef AG_TEST_HAS_MIXER
        check(Mix_PlayingMusic(),"valid track still plays after missing-file failure");
        audio.reset();int frequency=0,channels=0;Uint16 format=0;
        check(!Mix_QuerySpec(&frequency,&format,&channels),"destruction closes audio device");
        check(!(SDL_WasInit(SDL_INIT_AUDIO)&SDL_INIT_AUDIO),"destruction releases owned SDL audio subsystem");
#endif
    }
}
}
int main(int argc,char** argv){try{
    if(argc>2&&std::string(argv[2])=="--unavailable") {
        ag::AssetSource assets(argv[1]);auto audio=ag::make_audio(assets);
        check(!audio->status().empty(),"unavailable device reports error");
        audio->effect("BUTTON");audio->music("data/music/menu.ogg");audio->volumes({});audio->paused(true);audio->clear();
        std::cout<<"unavailable audio PASS\n";return 0;
    }
    units();if(argc>1)corpus(argv[1],argc>2);std::cout<<"audio PASS "<<checks<<" checks\n";return 0;}
catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
