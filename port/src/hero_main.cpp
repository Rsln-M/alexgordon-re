#include "alexgordon/hero_level.hpp"
#include "alexgordon/level_catalog.hpp"
#include "alexgordon/level_session.hpp"
#include "alexgordon/level_scene.hpp"
#include "alexgordon/quad_smoke.hpp"
#include "alexgordon/guidance_overlay.hpp"
#include "alexgordon/gameplay_hud.hpp"
#include "alexgordon/flow_menu.hpp"
#include "alexgordon/pickup_effects.hpp"
#include "alexgordon/water.hpp"
#include "alexgordon/gameplay_audio.hpp"
#include "alexgordon/localization.hpp"
#include "alexgordon/shop.hpp"
#include "alexgordon/touch_input.hpp"
#include "alexgordon/host_lifecycle.hpp"
#include <SDL.h>
#ifdef __ANDROID__
#include <SDL_system.h>
#include <filesystem>
#include <atomic>
#include <jni.h>
#endif
#include <GLES2/gl2.h>
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

#ifdef __ANDROID__
namespace {
// bit 0: current focus; bit 1: a loss pending consumption on the SDL thread.
std::atomic<unsigned> android_audio_focus{0};
}
extern "C" JNIEXPORT void JNICALL
Java_org_alexgordon_study_GameActivity_nativeAudioFocus(JNIEnv*, jclass, jboolean gained) {
    if(gained)android_audio_focus.fetch_or(1);
    else {unsigned previous=android_audio_focus.load();
        while(!android_audio_focus.compare_exchange_weak(previous,(previous&~1u)|2u)) {}}
}
#endif
namespace {
struct Options {
    std::string root,map="data/maps/map1-1.map",save_dir=AG_SAVE_ROOT,save_root=AG_SAVE_ROOT;
    bool inspect=false,trace=false,session_trace=false,turtle_trace=false,combat_trace=false,completion_trace=false,guidance_trace=false,smoke=false,help=false;
    unsigned ticks=1000,hz=60;
    bool unlock_all=false;
};
const char* pickup_label(std::uint8_t kind) {
    switch(kind) {
    case 0:return "small coin";
    case 1:return "big coin";
    case 2:return "diamond1";
    case 3:return "diamond2";
    case 4:return "diamond3";
    case 5:return "diamond4";
    case 6:return "eye";
    case 7:return "ring";
    case 8:return "crown";
    case 9:return "goblet";
    case 10:return "star1";
    case 11:return "star2";
    case 12:return "life";
    case 13:return "health";
    case 14:return "freeze";
    case 15:return "sleep";
    case 16:return "lava boots";
    case 17:return "ice boots";
    case 18:return "star";
    default:return "unknown pickup";
    }
}
unsigned number(const std::string& text,unsigned maximum) {
    if(text.empty() || text.find_first_not_of("0123456789")!=std::string::npos)
        throw std::runtime_error("Expected a positive decimal integer");
    const auto n=std::stoull(text);
    if(!n || n>maximum)throw std::runtime_error("Numeric option outside supported range");
    return static_cast<unsigned>(n);
}
Options options(int argc,char** argv) {
    Options o;if(const auto* root=std::getenv("ALEXGORDON_ASSET_ROOT"))o.root=root;
#ifdef __ANDROID__
    const auto* internal=SDL_AndroidGetInternalStoragePath();
    if(!internal || !*internal)throw std::runtime_error("Android private storage unavailable");
    // Resolve Android's storage aliases before the stores' no-symlink checks.
    const auto private_root=std::filesystem::canonical(internal);
    o.root=(private_root/"game").string();
    o.save_root=o.save_dir=(private_root/"saves").string();
#endif
    for(int i=1;i<argc;++i) {
        const std::string arg=argv[i];
        if(arg=="--help")o.help=true;
        else if(arg=="--inspect")o.inspect=true;
        else if(arg=="--trace")o.trace=true;
        else if(arg=="--session-trace"){o.trace=true;o.session_trace=true;}
        else if(arg=="--turtle-trace"){o.trace=true;o.turtle_trace=true;}
        else if(arg=="--combat-trace"){o.trace=true;o.combat_trace=true;}
        else if(arg=="--completion-trace"){o.trace=true;o.completion_trace=true;}
        else if(arg=="--guidance-trace"){o.trace=true;o.guidance_trace=true;}
        else if(arg=="--smoke-test")o.smoke=true;
        else if(arg=="--unlock-all")o.unlock_all=true;
        else if(arg=="--save-dir" || arg=="--asset-root" || arg=="--map" || arg=="--ticks" || arg=="--render-hz") {
            if(++i==argc)throw std::runtime_error("Missing value: "+arg);
            if(arg=="--save-dir")o.save_dir=argv[i];
            else if(arg=="--asset-root")o.root=argv[i];
            else if(arg=="--map")o.map=argv[i];
            else if(arg=="--ticks")o.ticks=number(argv[i],1000000);
            else o.hz=number(argv[i],1000);
        } else throw std::runtime_error("Unknown option: "+arg);
    }
    if(static_cast<int>(o.inspect)+o.trace+o.smoke>1)throw std::runtime_error("Choose one of --inspect/--trace/--smoke-test");
    if(static_cast<int>(o.session_trace)+o.turtle_trace+o.combat_trace+o.completion_trace+o.guidance_trace>1)throw std::runtime_error("Choose one trace schema");
    return o;
}
struct Platform {
    SDL_Window* window=nullptr;SDL_GLContext context=nullptr;
    ~Platform(){if(context)SDL_GL_DeleteContext(context);if(window)SDL_DestroyWindow(window);SDL_Quit();}
    void init() {
        SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON,"1");
        if(SDL_Init(SDL_INIT_VIDEO)!=0)throw std::runtime_error(std::string("SDL video: ")+SDL_GetError());
        const auto* driver=SDL_GetCurrentVideoDriver();
        if(!driver || std::string(driver)=="offscreen" || std::string(driver)=="dummy")
            throw std::runtime_error("Hero viewer requires a visible desktop backend");
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_ES);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,2);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,0);
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
        SDL_GL_SetAttribute(SDL_GL_RED_SIZE,8);SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE,8);
        SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE,8);SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE,8);
        window=SDL_CreateWindow("Alex Gordon — hero study slice",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
            800,600,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI);
        if(!window)throw std::runtime_error(std::string("SDL window: ")+SDL_GetError());
        context=SDL_GL_CreateContext(window);
        if(!context)throw std::runtime_error(std::string("GLES context: ")+SDL_GetError());
        SDL_GL_SetSwapInterval(1);
        std::cout<<"video="<<driver<<" GL_VERSION="<<glGetString(GL_VERSION)<<" renderer="<<glGetString(GL_RENDERER)<<'\n';
    }
};
#ifdef __ANDROID__
int missing_assets() {
    // Portable startup policy, not original-game behavior. Java supplies the
    // asset-free notice; keep SDL_main alive until Back/quit without decoding.
    Platform platform;platform.init();
    glClearColor(0.08f,0.10f,0.14f,1.0f);glClear(GL_COLOR_BUFFER_BIT);
    SDL_GL_SwapWindow(platform.window);
    SDL_Log("Android asset-free native startup ready");
    SDL_Event event;
    for(;;) {
        if(!SDL_WaitEvent(&event))throw std::runtime_error(SDL_GetError());
        if(event.type==SDL_QUIT || event.type==SDL_APP_TERMINATING)return 0;
        if(event.type==SDL_KEYDOWN && (event.key.keysym.sym==SDLK_ESCAPE || event.key.keysym.sym==SDLK_AC_BACK))return 0;
    }
}
#endif
void follow(ag::Camera& camera,const ag::HeroLevel& hero,const ag::MapFile& map) {
    // Explicit portable policy. Original camera deadzones/smoothing are pending.
    camera.set_center(hero.state().position.x,hero.state().position.y-90);
    camera.clamp_to_map(map.width,map.height);
}
struct ActiveLevel {
    std::string map_path;
    ag::MapFile map;
    ag::ObjectScene objects;
    ag::LevelSession session;
    ag::LevelScene level;
    ag::WaterScene water;
    unsigned world=1,level_num=1;
    std::string id="1-1",music_path="data/music/theme1.ogg";
    ActiveLevel(const ag::AssetSource& assets,const std::string& path,const std::vector<ag::LevelEntry>& catalog)
        :map_path(path),map(ag::read_map(assets.read(path),path)),objects(ag::decode_object_scene(map)),
         session(assets,map,objects,path),level(assets,map,objects.scene),water(assets,objects) {
        if(const auto* entry=ag::find_level_by_path(catalog,path)) {
            world=entry->world;level_num=entry->level;id=entry->id;music_path=entry->music_path;
        }
    }
};
bool draw(const ag::LevelScene& level,const ag::LevelSession& session,ag::QuadRenderer& renderer,
          const ag::Camera& camera,SDL_Window* window,const ag::GameplayHud& hud,unsigned oxygen_ticks,
          const ag::WaterScene& water,const ag::PickupEffects& pickup_effects,
          unsigned world=1,unsigned level_num=1,
          const ag::FlowMenu* menu=nullptr,const ag::PlayerFlow* flow=nullptr,const ag::TouchInput* touch=nullptr) {
    int width=0,height=0;SDL_GL_GetDrawableSize(window,&width,&height);
    if(width<=0 || height<=0)return false;
    auto actors=session.quads(camera);auto water_quads=water.quads(camera,session.hero().state().tick);
    actors.insert(actors.end(),water_quads.begin(),water_quads.end());
    auto effect_quads=session.effects().quads(camera);
    actors.insert(actors.end(),effect_quads.begin(),effect_quads.end());
    auto quads=level.quads(camera,std::move(actors));
    auto presentation=ag::hud_state(session,oxygen_ticks,world,level_num);
    if(flow)presentation.language=flow->active_language();
    if(flow&&!flow->playing()) {presentation.phase=ag::SessionPhase::Playing;presentation.prompt=nullptr;}
    const auto overlay=hud.frame(presentation);
    quads.insert(quads.end(),overlay.quads.begin(),overlay.quads.end());
    const auto collection=pickup_effects.quads();quads.insert(quads.end(),collection.begin(),collection.end());
    if(menu&&flow) {
        const auto panel=menu->frame(*flow);quads.insert(quads.end(),panel.begin(),panel.end());
    }
    if(touch&&flow&&flow->playing()) {
        const auto controls=touch->quads();quads.insert(quads.end(),controls.begin(),controls.end());
    }
    renderer.draw(quads,ag::Viewport::fit(width,height),width,height);
    SDL_GL_SwapWindow(window);
    return true;
}
void trace(ag::LevelSession& session,const Options& o) {
    const auto& hero=session.hero();
    if(o.guidance_trace)std::cout<<"tick\tsecrets_found\ttutorial_rng\tprompt\tprompt_ticks\ttutorials\tsecrets\tsecret_events";
    else if(o.completion_trace)std::cout<<"tick\tsession_phase\twin_phase\twin_wait\tselected_entrance\tentrances\tcompletion_events";
    else if(o.combat_trace)std::cout<<"tick\tdrop_rng\tdrop_kind_rng\tcontacts\tdrops";
    else if(o.turtle_trace)std::cout<<"tick\tturtle_rng\tturtles";
    else std::cout<<"tick\tx_bits\ty_bits\tvx_bits\tvy_bits\tsince_floor\tboost\tairborne\tgrounded\tdouble\tjumping\tleft\tice\tanimation\tframe\tphase\tcycles\tangle_bits";
    if(o.session_trace)std::cout<<"\tscore\tcollected\tstars\tstar_bits\thealth_bits\tpickups\tregistration\tevents"
        <<"\tcheckpoint\trespawn_x_bits\trespawn_y_bits\tcheckpoints\tcheckpoint_rng\tcheckpoint_events"
        <<"\tswimming\tin_water\tprevious_water\tair_bits\tswim_boost\timmunity_ticks\tflash_phase\tdamage_count"
        <<"\tdeath_requested\thero_loop\thero_reverse\tscale_x_bits\tscale_y_bits\tanimation_speed_bits"
        <<"\tlives\tsession_phase\tdeath_complete\tlifecycle_events";
    std::cout<<'\n';
    ag::SimulationClock clock;std::uint64_t previous=0;
    const auto terminal=[&]{return session.state().phase==ag::SessionPhase::GameOver||session.state().phase==ag::SessionPhase::Completed;};
    for(std::uint64_t frame=1;hero.state().tick<o.ticks && !terminal();++frame) {
        const auto now=frame*1000000000ULL/o.hz;
        auto count=clock.advance(now-previous);previous=now;
        while(count-- && hero.state().tick<o.ticks && !terminal()) {
            session.tick(ag::demonstration_input(hero.state().tick));
            if(o.guidance_trace)std::cout<<hero.state().tick<<'\t'<<session.guidance().trace_row();
            else std::cout<<(o.completion_trace?session.completion_trace_row():o.combat_trace?session.combat_trace_row():o.turtle_trace?session.turtle_trace_row():o.session_trace?session.trace_row():hero.trace_row());
        }
    }
}
}
int main(int argc,char** argv) {
    try {
        const auto o=options(argc,argv);
        if(o.help) {
            std::cout<<"Usage: alexgordon_hero [--asset-root ROOT] [--map data/maps/map1-1.map] [--save-dir DIR] [--unlock-all]\n"
                "       [--inspect | --trace | --session-trace | --turtle-trace | --combat-trace | --completion-trace | --guidance-trace | --smoke-test] [--ticks N] [--render-hz N]\n"
                "Left/right or A/D move; Space/Up/W jump; Shift walk; Ctrl crouch; Enter selects/retries; Escape pauses or goes back. Menu supports mouse and arrow keys.\n";
            return 0;
        }
        if(o.root.empty())throw std::runtime_error("--asset-root or ALEXGORDON_ASSET_ROOT required");
#ifdef __ANDROID__
        if(!std::filesystem::is_regular_file(std::filesystem::path(o.root)/o.map))return missing_assets();
#endif
        ag::AssetSource assets(o.root);const auto map=ag::read_map(assets.read(o.map),o.map);
        const auto objects=ag::decode_object_scene(map);
        ag::LevelSession session(assets,map,objects,o.map);const auto& hero=session.hero();
        if(o.trace){trace(session,o);return 0;}
        std::cout<<"hero_instance="<<hero.instance_index()<<" layer="<<hero.layer_index()<<" WRF_segments="<<hero.segment_count()
            <<" spawn="<<hero.state().position.x<<','<<hero.state().position.y<<" tick_ms=10\n"
            "Hero, pickups, checkpoints, turtle combat/drops and entrance completion.\n"
            <<"pickups="<<session.pickups().size()<<" checkpoints="<<session.checkpoints().size()
            <<" turtles="<<session.turtles().size()
            <<" entrances="<<session.entrances().size()
            <<" tutorials="<<session.guidance().tutorials().size()<<" secrets="<<session.guidance().secrets().size()
            <<" score="<<session.state().score<<" health="<<session.state().health<<'\n';
        if(o.inspect)return 0;
        std::vector<ag::LevelEntry> catalog;
        try {catalog=ag::load_level_catalog(assets);} catch(const std::exception&) {}
        ag::CampaignProgress progress;
        ag::ShopState shop;
        auto active_level=std::make_unique<ActiveLevel>(assets,o.map,catalog);
        const ag::GameplayHud hud(assets);unsigned oxygen_ticks=0;
        ag::PickupEffects pickup_effects(assets,ag::read_pickup_effect_targets(ag::read_ini(assets.read("data/game_menu.ini"))));
        Platform platform;platform.init();ag::QuadRenderer renderer;renderer.init();ag::Camera camera;
        follow(camera,active_level->session.hero(),active_level->map);
        if(o.smoke) {
            ag::run_quad_smoke(platform.window,renderer);
            for(unsigned i=0;i<120;++i) {
                active_level->session.tick(ag::demonstration_input(active_level->session.hero().state().tick));
                pickup_effects.collect(active_level->session,camera);pickup_effects.tick();
                oxygen_ticks=ag::advance_oxygen_fade(oxygen_ticks,active_level->session.hero().state().swimming);
                follow(camera,active_level->session.hero(),active_level->map);
                draw(active_level->level,active_level->session,renderer,camera,platform.window,hud,oxygen_ticks,active_level->water,pickup_effects,active_level->world,active_level->level_num);
            }
            glFinish();if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Hero draw GL error");
            std::cout<<"B5e1 graphical smoke PASS (portable draw; original runtime unobserved)\n";return 0;
        }
        const ag::FlowMenu menu(assets);ag::PlayerFlow flow;ag::TouchInput touch;
        if(!catalog.empty())flow.set_campaign(&catalog,&progress);
        flow.set_unlock_all_levels(o.unlock_all);
        flow.set_shop(&shop);
        flow.set_final_level(ag::is_final_level(active_level->map_path));
        flow.set_next_level(ag::next_normal_level(catalog,active_level->map_path)!=nullptr);
        const ag::TouchInput* touch_overlay=nullptr;
#ifdef __ANDROID__
        touch_overlay=&touch;
#endif
        // Use direct fingers for menus; generated mouse events would double-dispatch.
        SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS,"0");
        SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS,"0");
        std::array<int,4> touch_dimensions{};
        auto audio=ag::make_audio(assets);
#ifdef __ANDROID__
        // No startup music until the activity has obtained Android audio focus.
        audio->paused(true);
#endif
        ag::HostLifecycle lifecycle;
        bool renderer_reset=false;
        auto interrupt=[&] {
            if(lifecycle.take_interruption()) {
                touch.reset();flow.focus_lost();audio->paused(true);audio->clear();
                SDL_Log("Host interrupted: gameplay held, controls/effects cleared");
            }
        };
        auto host_event=[&](ag::HostLifecycle::Event event) {lifecycle.signal(event);interrupt();};
#ifdef __ANDROID__
        auto poll_audio_focus=[&] {
            const auto state=android_audio_focus.fetch_and(1u);
            if((state&2u)||!(state&1u))host_event(ag::HostLifecycle::Event::AudioLost);
            if(state&1u)lifecycle.signal(ag::HostLifecycle::Event::AudioGained);
        };
#endif
        std::unique_ptr<ag::GameplayAudio> gameplay_audio;
        std::string audio_config_status;
        try {gameplay_audio=std::make_unique<ag::GameplayAudio>(assets);gameplay_audio->reset(ag::audio_tick(active_level->session));}
        catch(const std::exception& e){audio_config_status=e.what();std::cerr<<"Audio configuration: "<<e.what()<<'\n';}
        std::unique_ptr<ag::SettingsStore> settings_store;
        auto fullscreen=[&](bool enabled) {
#ifndef __ANDROID__
            if(SDL_SetWindowFullscreen(platform.window,enabled?SDL_WINDOW_FULLSCREEN_DESKTOP:0)!=0)
                throw std::runtime_error(std::string("Fullscreen: ")+SDL_GetError());
#else
            (void)enabled;
#endif
        };
        try {
            settings_store=std::make_unique<ag::SettingsStore>(o.save_dir,o.save_root);
            const auto settings=settings_store->load();
            flow.set_settings(settings);
            fullscreen(settings.fullscreen);
        } catch(const std::exception& e) {
            flow.set_settings({});
#ifndef __ANDROID__
            SDL_SetWindowFullscreen(platform.window,0);
#endif
            std::cerr<<"Settings: "<<e.what()<<'\n';
            flow.notify(ag::ui_text(flow.active_language(),ag::UiText::NoticeSettingsUnavailable));
        }
        audio->volumes(flow.settings());
        std::string audio_status=audio->status();
        flow.audio_available(audio_status.empty()&&audio_config_status.empty());
        if(!audio_status.empty())std::cerr<<"Audio unavailable: "<<audio_status<<'\n';
        std::unique_ptr<ag::SaveStore> saves;
        try {
            saves=std::make_unique<ag::SaveStore>(o.save_dir,o.save_root);
            if(saves->exists()) {
                const auto saved=saves->load();
                if(saved.map_path==active_level->map_path)active_level->session.validate_progress(saved);
                else if(!ag::find_level_by_path(catalog,saved.map_path))throw std::runtime_error("Saved map not in catalog");
                flow.set_continue(true);
            }
        } catch(const std::exception& e) {
            std::cerr<<"Save unavailable: "<<e.what()<<'\n';
            flow.notify(ag::ui_text(flow.active_language(),ag::UiText::NoticeSaveUnavailable));
        }
        // Present before checking focus: desktop activation must not be a
        // prerequisite for submitting the window's first frame.
        std::cout<<"Presenting initial frame..."<<std::endl;
        const bool presented=draw(active_level->level,active_level->session,renderer,camera,platform.window,hud,oxygen_ticks,active_level->water,pickup_effects,active_level->world,active_level->level_num,&menu,&flow);
        int width=0,height=0;SDL_GL_GetDrawableSize(platform.window,&width,&height);
        const auto flags=SDL_GetWindowFlags(platform.window);
        std::cout<<"initial_frame="<<(presented?"swapped":"deferred")
            <<" drawable="<<width<<'x'<<height
            <<" shown="<<bool(flags&SDL_WINDOW_SHOWN)
            <<" minimized="<<bool(flags&SDL_WINDOW_MINIMIZED)
            <<" focused="<<bool(flags&SDL_WINDOW_INPUT_FOCUS)<<std::endl;
        std::cout<<"Left/right or A/D move; Space/Up/W jump; Shift walk; Ctrl crouch; Escape pauses; Enter selects/retries; arrows navigate menus; mouse clicks select.\n";
        bool running=true;int last_direction=1;auto previous=SDL_GetTicks64();
        std::string last_prompt;
        auto switch_level=[&](const std::string& path) {
            active_level=std::make_unique<ActiveLevel>(assets,path,catalog);
            pickup_effects.reset();oxygen_ticks=0;last_direction=1;last_prompt.clear();
            audio->clear();if(gameplay_audio)gameplay_audio->reset(ag::audio_tick(active_level->session));
            flow.set_final_level(ag::is_final_level(active_level->map_path));
            flow.set_next_level(ag::next_normal_level(catalog,active_level->map_path)!=nullptr);
            follow(camera,active_level->session.hero(),active_level->map);
        };
        auto apply=[&](ag::FlowEffect effect) {
            if(effect==ag::FlowEffect::PreviewSettings) {
                audio->volumes(flow.draft_settings());
            }
            else if(effect==ag::FlowEffect::CancelSettings)audio->volumes(flow.settings());
            else if(effect==ag::FlowEffect::ApplySettings) {
                const auto previous_settings=flow.settings();
                try {
                    if(!settings_store)throw std::runtime_error("Settings storage unavailable");
                    fullscreen(flow.draft_settings().fullscreen);
                    settings_store->write(flow.draft_settings());
                    audio->volumes(flow.draft_settings());
                    flow.settings_applied();flow.notify(ag::ui_text(flow.active_language(),ag::UiText::NoticeSettingsSaved));
                } catch(const std::exception& e) {
                    std::cerr<<"Settings apply: "<<e.what()<<'\n';
#ifndef __ANDROID__
                    if(SDL_SetWindowFullscreen(platform.window,previous_settings.fullscreen?SDL_WINDOW_FULLSCREEN_DESKTOP:0)!=0)
                        std::cerr<<"Fullscreen rollback: "<<SDL_GetError()<<'\n';
#else
                    (void)previous_settings;
#endif
                    flow.notify(ag::ui_text(flow.active_language(),ag::UiText::NoticeSettingsApplyFailed));
                }
            }
            else if(effect==ag::FlowEffect::Reset) {active_level->session.reset();pickup_effects.reset();oxygen_ticks=0;last_direction=1;last_prompt.clear();audio->clear();if(gameplay_audio)gameplay_audio->reset(ag::audio_tick(active_level->session));}
            else if(effect==ag::FlowEffect::NextLevel) {
                if(const auto* next=ag::next_normal_level(catalog,active_level->map_path)) {
                    switch_level(next->map_path);
                }
            }
            else if(effect==ag::FlowEffect::SelectLevel) {
                if(!flow.selected_map_path().empty())switch_level(flow.selected_map_path());
            }
            else if(effect==ag::FlowEffect::BuyUpgrade) {
                const auto cat=flow.selected_shop_category();
                const auto lang=flow.active_language();
                if(cat<ag::kShopCategories&&shop.tiers[cat]>=ag::kShopMaxTier) {
                    flow.notify(ag::ui_text(lang,ag::UiText::NoticeShopMaxed));
                } else if(ag::buy_upgrade(shop,cat)) {
                    flow.notify(ag::ui_text(lang,ag::UiText::NoticeShopPurchased));
                } else {
                    flow.notify(ag::ui_text(lang,ag::UiText::NoticeShopNotEnoughCoins));
                }
            }
            else if(effect==ag::FlowEffect::Save||effect==ag::FlowEffect::Load) {
                try {
                    if(!saves)throw std::runtime_error("Save storage unavailable");
                    if(effect==ag::FlowEffect::Save) {
                        auto saved=active_level->session.save_progress();
                        saved.total_stars=progress.total_stars;saved.completed_levels=progress.completed_levels;
                        saved.shop_coins=shop.coins;saved.shop_tiers=shop.tiers;
                        saves->write(saved);flow.set_continue(true);
                        flow.notify(ag::ui_text(flow.active_language(),ag::UiText::NoticeSaved));
                        std::cout<<"Saved "<<saves->path()<<'\n';
                    } else {
                        const auto saved=saves->load();
                        if(saved.map_path!=active_level->map_path) {
                            auto reloaded=std::make_unique<ActiveLevel>(assets,saved.map_path,catalog);
                            reloaded->session.restore_progress(saved);
                            active_level=std::move(reloaded);
                        } else {
                            active_level->session.restore_progress(saved);
                        }
                        progress.total_stars=saved.total_stars;progress.completed_levels=saved.completed_levels;
                        shop.coins=saved.shop_coins;shop.tiers=saved.shop_tiers;
                        flow.set_final_level(ag::is_final_level(active_level->map_path));
                        flow.set_next_level(ag::next_normal_level(catalog,active_level->map_path)!=nullptr);
                        pickup_effects.reset();oxygen_ticks=0;
                        last_direction=1;last_prompt.clear();flow.loaded();
                        audio->clear();if(gameplay_audio)gameplay_audio->reset(ag::audio_tick(active_level->session));
                        follow(camera,active_level->session.hero(),active_level->map);
                    }
                } catch(const std::exception& e) {
                    std::cerr<<"Portable save: "<<e.what()<<'\n';
                    if(effect==ag::FlowEffect::Load)flow.load_failed();
                    flow.notify(ag::ui_text(flow.active_language(),effect==ag::FlowEffect::Load?ag::UiText::NoticeLoadFailed:ag::UiText::NoticeSaveFailed));
                }
            }
            else if(effect==ag::FlowEffect::Retry){audio->clear();active_level->session.request_retry();}
            else if(effect==ag::FlowEffect::Quit)running=false;
        };
        while(running) {
            std::array<int,4> dimensions{};
            SDL_GetWindowSize(platform.window,&dimensions[0],&dimensions[1]);
            SDL_GL_GetDrawableSize(platform.window,&dimensions[2],&dimensions[3]);
            if(dimensions!=touch_dimensions){touch.reset();touch_dimensions=dimensions;}
#ifdef __ANDROID__
            poll_audio_focus();
#endif
            SDL_Event event;
            while(SDL_PollEvent(&event)) {
#ifdef __ANDROID__
                poll_audio_focus();
#endif
                const auto screen_before=flow.screen();
                if(event.type==SDL_APP_TERMINATING){running=false;break;}
                if(event.type==SDL_QUIT)apply(flow.dispatch(ag::FlowAction::Quit));
                if(event.type==SDL_RENDER_DEVICE_RESET) {
                    renderer.abandon_context();renderer_reset=true;
                    // SDL owns Android context replacement; don't delete its old name.
                    platform.context=SDL_GL_GetCurrentContext();
                    host_event(ag::HostLifecycle::Event::GraphicsReset);
                }
                if(event.type==SDL_APP_WILLENTERBACKGROUND||event.type==SDL_APP_DIDENTERBACKGROUND)
                    host_event(ag::HostLifecycle::Event::Background);
                if(event.type==SDL_APP_DIDENTERFOREGROUND)
                    lifecycle.signal(ag::HostLifecycle::Event::Foreground);
                if(event.type==SDL_WINDOWEVENT&&event.window.event==SDL_WINDOWEVENT_FOCUS_GAINED)
                    lifecycle.signal(ag::HostLifecycle::Event::FocusGained);
                if(event.type==SDL_WINDOWEVENT&&
                   (event.window.event==SDL_WINDOWEVENT_FOCUS_LOST||event.window.event==SDL_WINDOWEVENT_MINIMIZED)) {
                    host_event(ag::HostLifecycle::Event::FocusLost);
                }
                if(event.type==SDL_WINDOWEVENT&&(event.window.event==SDL_WINDOWEVENT_SIZE_CHANGED||event.window.event==SDL_WINDOWEVENT_RESIZED))touch.reset();
                if(!lifecycle.active()) {
                    if(event.type==SDL_FINGERUP)touch.up({event.tfinger.touchId,event.tfinger.fingerId});
                    continue;
                }
                bool touch_click=false;
                if(event.type==SDL_FINGERDOWN||event.type==SDL_FINGERMOTION||event.type==SDL_FINGERUP) {
                    const ag::TouchInput::Finger id{event.tfinger.touchId,event.tfinger.fingerId};
                    int ww=0,wh=0,dw=0,dh=0;
                    SDL_GetWindowSize(platform.window,&ww,&wh);SDL_GL_GetDrawableSize(platform.window,&dw,&dh);
                    const auto point=ag::Viewport::fit(dw,dh).mouse(event.tfinger.x*ww,event.tfinger.y*wh,ww,wh,dw,dh);
                    if(event.type==SDL_FINGERUP)touch.up(id);
                    else if(event.type==SDL_FINGERMOTION)touch.move(id,point);
                    else {
                        touch.down(id,point,flow.playing()&&(SDL_GetWindowFlags(platform.window)&SDL_WINDOW_INPUT_FOCUS));
                        // Click only existing UI buttons, once, on direct finger down.
                        for(const auto& b:flow.buttons())if(point.inside&&point.x>=b.x&&point.y>=b.y&&point.x<b.x+b.w&&point.y<b.y+b.h){touch_click=true;break;}
                        apply(flow.click(point));
                    }
                }
                if(event.type==SDL_MOUSEBUTTONDOWN&&event.button.which!=SDL_TOUCH_MOUSEID&&event.button.button==SDL_BUTTON_LEFT) {
                    int ww=0,wh=0,dw=0,dh=0;
                    SDL_GetWindowSize(platform.window,&ww,&wh);SDL_GL_GetDrawableSize(platform.window,&dw,&dh);
                    apply(flow.click(ag::Viewport::fit(dw,dh).mouse(event.button.x,event.button.y,ww,wh,dw,dh)));
                }
                if(event.type==SDL_KEYDOWN && !event.key.repeat) {
                    const auto key=event.key.keysym.sym;
                    if(key==SDLK_ESCAPE||key==SDLK_AC_BACK)apply(flow.escape());
                    else if(!flow.playing()) {
                        if(key==SDLK_UP)flow.navigate(-1);
                        else if(key==SDLK_DOWN||key==SDLK_TAB)flow.navigate(1);
                        else if(key==SDLK_LEFT)apply(flow.adjust(-1));
                        else if(key==SDLK_RIGHT)apply(flow.adjust(1));
                        else if(key==SDLK_RETURN||key==SDLK_KP_ENTER||key==SDLK_SPACE)apply(flow.activate());
                    } else {
                        if(key==SDLK_LEFT || key==SDLK_a){last_direction=-1;touch.prefer(-1);}
                        if(key==SDLK_RIGHT || key==SDLK_d){last_direction=1;touch.prefer(1);}
                    }
                }
                if(flow.screen()==ag::FlowScreen::Settings&&screen_before!=flow.screen())audio->clear();
                if(touch_click||(event.type==SDL_MOUSEBUTTONDOWN&&event.button.which!=SDL_TOUCH_MOUSEID&&event.button.button==SDL_BUTTON_LEFT)||
                   (event.type==SDL_KEYDOWN&&!event.key.repeat&&(event.key.keysym.sym==SDLK_RETURN||event.key.keysym.sym==SDLK_KP_ENTER||event.key.keysym.sym==SDLK_SPACE||
                       (flow.screen()==ag::FlowScreen::Settings&&(event.key.keysym.sym==SDLK_LEFT||event.key.keysym.sym==SDLK_RIGHT))))) {
                    if(screen_before!=ag::FlowScreen::Playing||!flow.playing())audio->effect("BUTTON");
                }
                if(screen_before!=flow.screen())touch.reset();
                if(flow.menu_context()&&screen_before!=flow.screen())audio->clear();
            }
            const auto now=SDL_GetTicks64(),elapsed=now-previous;previous=now;
            if(!running)break;
            const auto window_flags=SDL_GetWindowFlags(platform.window);
            const bool focused=(window_flags&SDL_WINDOW_INPUT_FOCUS)&&!(window_flags&SDL_WINDOW_MINIMIZED);
            if(!focused)host_event(ag::HostLifecycle::Event::FocusLost);
            else lifecycle.signal(ag::HostLifecycle::Event::FocusGained);
            const bool active=focused&&lifecycle.active();
            audio->paused(!active||(!flow.playing()&&flow.screen()!=ag::FlowScreen::Settings&&!flow.menu_context()));
            if(active)audio->music_fade(flow.menu_context()?"data/music/menu.ogg":active_level->music_path,2000u);
            if(audio_status!=audio->status()) {
                audio_status=audio->status();flow.audio_available(audio_status.empty()&&audio_config_status.empty());
                if(!audio_status.empty())std::cerr<<"Audio: "<<audio_status<<'\n';
            }
            int drawable_width=0,drawable_height=0;
            SDL_GL_GetDrawableSize(platform.window,&drawable_width,&drawable_height);
            if(!lifecycle.foreground()||(window_flags&SDL_WINDOW_MINIMIZED)||drawable_width<=0||drawable_height<=0) {
                flow.ticks(elapsed*1000000ULL,false);SDL_Delay(16);continue;
            }
            if(renderer_reset) {
                if(!SDL_GL_GetCurrentContext())throw std::runtime_error("Graphics recovery: no current GLES context");
                renderer.init();renderer_reset=false;
                SDL_Log("Graphics resources rebuilt in restored context");
            }
            const auto* keys=SDL_GetKeyboardState(nullptr);ag::HeroInput input;
            const bool left=keys[SDL_SCANCODE_LEFT]||keys[SDL_SCANCODE_A];
            const bool right=keys[SDL_SCANCODE_RIGHT]||keys[SDL_SCANCODE_D];
            input.direction=left&&right?last_direction:right?1:left?-1:0;
            const bool climbing=active_level->session.hero().state().climbing;
            input.jump=keys[SDL_SCANCODE_SPACE]||(!climbing&&(keys[SDL_SCANCODE_UP]||keys[SDL_SCANCODE_W]));
            input.walk=keys[SDL_SCANCODE_LSHIFT]||keys[SDL_SCANCODE_RSHIFT];
            input.crouch=keys[SDL_SCANCODE_LCTRL]||keys[SDL_SCANCODE_RCTRL];
            input.vertical=(keys[SDL_SCANCODE_DOWN]||keys[SDL_SCANCODE_S]?1:0)-
                (keys[SDL_SCANCODE_UP]||keys[SDL_SCANCODE_W]?1:0);
            input=touch.merge(input,left,right);
            const bool held=touch.held()||left||right||input.jump||input.walk||input.crouch||input.vertical!=0;
            if(!flow.allow_input(held))input={};
            auto count=flow.ticks(elapsed*1000000ULL,active);
            while(count-- && flow.playing()) {
                auto& session=active_level->session;
                const auto& hero=session.hero();
                const auto previous_damage=hero.state().damage_count;
                session.tick(input);
                if(gameplay_audio) {
                    const auto snap=ag::audio_tick(session);
                    for(const auto& cue:gameplay_audio->advance_spatial(snap)) {
                        if(cue.positional)audio->effect_at(cue.key,cue.dx,cue.dy);
                        else audio->effect(cue.key);
                    }
                    const auto lp=gameplay_audio->loops(snap);
                    audio->set_loop("water_idle","HERO_WATER_IDLE",lp.water_idle);
                    audio->set_loop("air_charge","HERO_AIR_CHARGE",lp.air_charge);
                }
                pickup_effects.collect(session,camera);pickup_effects.tick();
                oxygen_ticks=ag::advance_oxygen_fade(oxygen_ticks,hero.state().swimming);
                const auto* prompt=session.guidance().prompt();
                const std::string key=prompt?prompt->key:"";
                if(key!=last_prompt) {
                    if(prompt)std::cout<<"Tutorial "<<key<<": "<<prompt->text<<'\n'<<ag::portable_hint(key)<<'\n';
                    last_prompt=key;
                }
                for(const auto id:session.guidance().secret_events())std::cout<<"Secret found "<<id<<" | total "<<session.guidance().secret_count()<<'\n';
                if(hero.state().damage_count!=previous_damage)
                    std::cout<<"Hero damaged | health "<<session.state().health<<'\n';
                for(const auto event:session.lifecycle_events())switch(event) {
                    case ag::LifecycleEvent::Death:std::cout<<"Health depleted.\n";break;
                    case ag::LifecycleEvent::LifeLost:std::cout<<"Life lost | lives "<<session.state().lives<<" | Enter to retry.\n";break;
                    case ag::LifecycleEvent::Restart:std::cout<<"Restarted at stored spawn.\n";break;
                    case ag::LifecycleEvent::GameOver:std::cout<<"Game over. Use the menu to start a new session.\n";break;
                }
                for(const auto& event:session.events()) {
                    std::cout<<"Collected "<<pickup_label(event.kind)
                        <<" | score "<<session.state().score<<" | health "<<session.state().health
                        <<" | lives "<<session.state().lives<<" | stars "<<session.state().stars<<'\n';
                }
                for(const auto& event:session.checkpoint_events())
                    std::cout<<"Checkpoint "<<event.original_index<<" activated | respawn "
                        <<event.position.x<<", "<<event.position.y<<'\n';
                if(!session.completion_events().empty()) {
                    ag::record_level_completion(progress,active_level->id,session.state().stars);
                    shop.coins+=session.state().score;
                    flow.set_level_summary({active_level->id,active_level->map.header[1]!=0,
                        session.state().score,session.state().collected,
                        static_cast<std::uint32_t>(session.pickups().size()),
                        session.state().stars,session.guidance().secret_count()});
                    flow.set_final_level(ag::is_final_level(active_level->map_path));
                    flow.set_next_level(ag::next_normal_level(catalog,active_level->map_path)!=nullptr);
                    std::cout<<"Level complete. Use the menu to start a new session.\n";
                }
                const auto before_sync=flow.screen();flow.synchronize(session.state().phase);
                if(before_sync!=flow.screen())touch.reset();
            }
            follow(camera,active_level->session.hero(),active_level->map);draw(active_level->level,active_level->session,renderer,camera,platform.window,hud,oxygen_ticks,active_level->water,pickup_effects,active_level->world,active_level->level_num,&menu,&flow,touch_overlay);SDL_Delay(focused?1:16);
        }
        return 0;
    } catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
