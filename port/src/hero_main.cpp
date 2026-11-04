#include "alexgordon/hero_level.hpp"
#include "alexgordon/level_session.hpp"
#include "alexgordon/level_scene.hpp"
#include "alexgordon/quad_smoke.hpp"
#include <SDL.h>
#include <GLES2/gl2.h>
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

namespace {
struct Options {
    std::string root,map="data/maps/map1-1.map";
    bool inspect=false,trace=false,session_trace=false,smoke=false,help=false;
    unsigned ticks=1000,hz=60;
};
unsigned number(const std::string& text,unsigned maximum) {
    if(text.empty() || text.find_first_not_of("0123456789")!=std::string::npos)
        throw std::runtime_error("Expected a positive decimal integer");
    const auto n=std::stoull(text);
    if(!n || n>maximum)throw std::runtime_error("Numeric option outside supported range");
    return static_cast<unsigned>(n);
}
Options options(int argc,char** argv) {
    Options o;if(const auto* root=std::getenv("ALEXGORDON_ASSET_ROOT"))o.root=root;
    for(int i=1;i<argc;++i) {
        const std::string arg=argv[i];
        if(arg=="--help")o.help=true;
        else if(arg=="--inspect")o.inspect=true;
        else if(arg=="--trace")o.trace=true;
        else if(arg=="--session-trace"){o.trace=true;o.session_trace=true;}
        else if(arg=="--smoke-test")o.smoke=true;
        else if(arg=="--asset-root" || arg=="--map" || arg=="--ticks" || arg=="--render-hz") {
            if(++i==argc)throw std::runtime_error("Missing value: "+arg);
            if(arg=="--asset-root")o.root=argv[i];
            else if(arg=="--map")o.map=argv[i];
            else if(arg=="--ticks")o.ticks=number(argv[i],1000000);
            else o.hz=number(argv[i],1000);
        } else throw std::runtime_error("Unknown option: "+arg);
    }
    if(static_cast<int>(o.inspect)+o.trace+o.smoke>1)throw std::runtime_error("Choose one of --inspect/--trace/--smoke-test");
    return o;
}
struct Platform {
    SDL_Window* window=nullptr;SDL_GLContext context=nullptr;
    ~Platform(){if(context)SDL_GL_DeleteContext(context);if(window)SDL_DestroyWindow(window);SDL_Quit();}
    void init() {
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
void follow(ag::Camera& camera,const ag::HeroLevel& hero,const ag::MapFile& map) {
    // Explicit portable policy. Original camera deadzones/smoothing are pending.
    camera.set_center(hero.state().position.x,hero.state().position.y-90);
    camera.clamp_to_map(map.width,map.height);
}
bool draw(const ag::LevelScene& level,const ag::LevelSession& session,ag::QuadRenderer& renderer,
          const ag::Camera& camera,SDL_Window* window) {
    int width=0,height=0;SDL_GL_GetDrawableSize(window,&width,&height);
    if(width<=0 || height<=0)return false;
    renderer.draw(level.quads(camera,session.quads(camera)),ag::Viewport::fit(width,height),width,height);
    SDL_GL_SwapWindow(window);
    return true;
}
void trace(ag::LevelSession& session,const Options& o) {
    const auto& hero=session.hero();
    std::cout<<"tick\tx_bits\ty_bits\tvx_bits\tvy_bits\tsince_floor\tboost\tairborne\tgrounded\tdouble\tjumping\tleft\tice\tanimation\tframe\tphase\tcycles\tangle_bits";
    if(o.session_trace)std::cout<<"\tscore\tcollected\tstars\tstar_bits\thealth_bits\tpickups\tregistration\tevents"
        <<"\tcheckpoint\trespawn_x_bits\trespawn_y_bits\tcheckpoints\tcheckpoint_rng\tcheckpoint_events";
    std::cout<<'\n';
    ag::SimulationClock clock;std::uint64_t previous=0;
    for(std::uint64_t frame=1;hero.state().tick<o.ticks;++frame) {
        const auto now=frame*1000000000ULL/o.hz;
        auto count=clock.advance(now-previous);previous=now;
        while(count-- && hero.state().tick<o.ticks) {
            session.tick(ag::demonstration_input(hero.state().tick));
            std::cout<<(o.session_trace?session.trace_row():hero.trace_row());
        }
    }
}
}
int main(int argc,char** argv) {
    try {
        const auto o=options(argc,argv);
        if(o.help) {
            std::cout<<"Usage: alexgordon_hero [--asset-root ROOT] [--map data/maps/map1-1.map]\n"
                "       [--inspect | --trace | --session-trace | --smoke-test] [--ticks N] [--render-hz N]\n"
                "Left/right or A/D move; Space/Up/W jump; Shift walk; Ctrl crouch; R new session; Escape quit.\n";
            return 0;
        }
        if(o.root.empty())throw std::runtime_error("--asset-root or ALEXGORDON_ASSET_ROOT required");
        ag::AssetSource assets(o.root);const auto map=ag::read_map(assets.read(o.map),o.map);
        const auto objects=ag::decode_object_scene(map);const auto& scene=objects.scene;
        ag::LevelSession session(assets,map,objects,o.map);const auto& hero=session.hero();
        if(o.trace){trace(session,o);return 0;}
        std::cout<<"hero_instance="<<hero.instance_index()<<" layer="<<hero.layer_index()<<" WRF_segments="<<hero.segment_count()
            <<" spawn="<<hero.state().position.x<<','<<hero.state().position.y<<" tick_ms=10\n"
            "Hero and pickups; other actors remain unimplemented.\n"
            <<"pickups="<<session.pickups().size()<<" checkpoints="<<session.checkpoints().size()
            <<" score="<<session.state().score<<" health="<<session.state().health<<'\n';
        if(o.inspect)return 0;
        const ag::LevelScene level(assets,map,scene);
        Platform platform;platform.init();ag::QuadRenderer renderer;renderer.init();ag::Camera camera;
        follow(camera,hero,map);
        if(o.smoke) {
            ag::run_quad_smoke(platform.window,renderer);
            for(unsigned i=0;i<120;++i) {
                session.tick(ag::demonstration_input(hero.state().tick));follow(camera,hero,map);
                draw(level,session,renderer,camera,platform.window);
            }
            glFinish();if(glGetError()!=GL_NO_ERROR)throw std::runtime_error("Hero draw GL error");
            std::cout<<"B5c1 graphical smoke PASS (portable draw; original runtime unobserved)\n";return 0;
        }
        // Present before checking focus: desktop activation must not be a
        // prerequisite for submitting the window's first frame.
        std::cout<<"Presenting initial frame..."<<std::endl;
        const bool presented=draw(level,session,renderer,camera,platform.window);
        int width=0,height=0;SDL_GL_GetDrawableSize(platform.window,&width,&height);
        const auto flags=SDL_GetWindowFlags(platform.window);
        std::cout<<"initial_frame="<<(presented?"swapped":"deferred")
            <<" drawable="<<width<<'x'<<height
            <<" shown="<<bool(flags&SDL_WINDOW_SHOWN)
            <<" minimized="<<bool(flags&SDL_WINDOW_MINIMIZED)
            <<" focused="<<bool(flags&SDL_WINDOW_INPUT_FOCUS)<<std::endl;
        std::cout<<"Left/right or A/D move; Space/Up/W jump; Shift walk; Ctrl crouch; R new session; Escape quit.\n";
        bool running=true;int last_direction=1;ag::SimulationClock clock;auto previous=SDL_GetTicks64();
        while(running) {
            SDL_Event event;
            while(SDL_PollEvent(&event)) {
                if(event.type==SDL_QUIT)running=false;
                if(event.type==SDL_KEYDOWN && !event.key.repeat) {
                    const auto key=event.key.keysym.sym;
                    if(key==SDLK_ESCAPE)running=false;
                    if(key==SDLK_LEFT || key==SDLK_a)last_direction=-1;
                    if(key==SDLK_RIGHT || key==SDLK_d)last_direction=1;
                    if(key==SDLK_r){session.reset();clock.clear();previous=SDL_GetTicks64();}
                }
            }
            const auto now=SDL_GetTicks64(),elapsed=now-previous;previous=now;
            if(!running)break;
            const auto window_flags=SDL_GetWindowFlags(platform.window);
            if(window_flags&SDL_WINDOW_MINIMIZED) {
                clock.clear();SDL_Delay(16);continue;
            }
            if(!(window_flags&SDL_WINDOW_INPUT_FOCUS)) {
                // Pause gameplay, but still submit frames and handle expose/
                // resize events while the desktop has not granted focus.
                clock.clear();draw(level,session,renderer,camera,platform.window);SDL_Delay(16);continue;
            }
            const auto* keys=SDL_GetKeyboardState(nullptr);ag::HeroInput input;
            const bool left=keys[SDL_SCANCODE_LEFT]||keys[SDL_SCANCODE_A];
            const bool right=keys[SDL_SCANCODE_RIGHT]||keys[SDL_SCANCODE_D];
            input.direction=left&&right?last_direction:right?1:left?-1:0;
            input.jump=keys[SDL_SCANCODE_SPACE]||keys[SDL_SCANCODE_UP]||keys[SDL_SCANCODE_W];
            input.walk=keys[SDL_SCANCODE_LSHIFT]||keys[SDL_SCANCODE_RSHIFT];
            input.crouch=keys[SDL_SCANCODE_LCTRL]||keys[SDL_SCANCODE_RCTRL];
            // Portable host policy: pause when unfocused; discard stall excess
            // above250ms. Deterministic traces never drop simulation ticks.
            auto count=clock.advance(std::min<std::uint64_t>(elapsed,250)*1000000ULL);
            while(count--) {
                session.tick(input);
                for(const auto& event:session.events()) {
                    std::cout<<"Collected "<<(event.kind==0?"small coin":event.kind==1?"big coin":event.kind==13?"health":"star")
                        <<" | score "<<session.state().score<<" | health "<<session.state().health<<" | stars "<<session.state().stars<<'\n';
                }
                for(const auto& event:session.checkpoint_events())
                    std::cout<<"Checkpoint "<<event.original_index<<" activated | respawn "
                        <<event.position.x<<", "<<event.position.y<<'\n';
            }
            follow(camera,hero,map);draw(level,session,renderer,camera,platform.window);SDL_Delay(1);
        }
        return 0;
    } catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
