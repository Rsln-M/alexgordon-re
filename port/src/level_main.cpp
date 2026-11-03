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
    std::string root, map="data/maps/map1-1.map";
    bool inspect=false, coverage=false, smoke=false, help=false;
};
Options options(int argc,char** argv) {
    Options out;if(const auto* env=std::getenv("ALEXGORDON_ASSET_ROOT"))out.root=env;
    for(int i=1;i<argc;++i) {
        const std::string arg=argv[i];
        if(arg=="--help")out.help=true;
        else if(arg=="--inspect")out.inspect=true;
        else if(arg=="--coverage"){out.coverage=true;out.inspect=true;}
        else if(arg=="--smoke-test")out.smoke=true;
        else if(arg=="--asset-root" || arg=="--map") {
            if(++i==argc)throw std::runtime_error("Missing value: "+arg);
            (arg=="--map"?out.map:out.root)=argv[i];
        } else throw std::runtime_error("Unknown option: "+arg);
    }
    if(out.inspect && out.smoke)throw std::runtime_error("Choose --inspect/--coverage or --smoke-test");
    return out;
}
struct Platform {
    SDL_Window* window=nullptr;SDL_GLContext context=nullptr;
    ~Platform(){if(context)SDL_GL_DeleteContext(context);if(window)SDL_DestroyWindow(window);SDL_Quit();}
    void init() {
        if(SDL_Init(SDL_INIT_VIDEO)!=0)throw std::runtime_error(std::string("SDL video: ")+SDL_GetError());
        const auto* driver=SDL_GetCurrentVideoDriver();
        if(!driver || std::string(driver)=="offscreen" || std::string(driver)=="dummy")
            throw std::runtime_error("Level viewer requires a visible desktop video backend");
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_ES);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,2);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,0);
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
        SDL_GL_SetAttribute(SDL_GL_RED_SIZE,8);SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE,8);
        SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE,8);SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE,8);
        window=SDL_CreateWindow("Alex Gordon — B3 static study viewer",SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,800,600,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE|SDL_WINDOW_ALLOW_HIGHDPI);
        if(!window)throw std::runtime_error(std::string("SDL window: ")+SDL_GetError());
        context=SDL_GL_CreateContext(window);
        if(!context)throw std::runtime_error(std::string("GLES context: ")+SDL_GetError());
        SDL_GL_SetSwapInterval(1);
        std::cout<<"video="<<driver<<" GL_VERSION="<<glGetString(GL_VERSION)<<" renderer="<<glGetString(GL_RENDERER)<<'\n';
    }
};
void reset(ag::Camera& camera,const ag::MapFile& map) {
    camera.set_zoom(1);camera.set_center(-static_cast<double>(map.width)/2+400,0);
    camera.clamp_to_map(map.width,map.height);
}
void show(const ag::LevelScene& level,ag::QuadRenderer& renderer,SDL_Window* window,const ag::Camera& camera) {
    int w=0,h=0;SDL_GL_GetDrawableSize(window,&w,&h);
    if(w<=0 || h<=0)return;
    renderer.draw(level.quads(camera),ag::Viewport::fit(w,h),w,h);
}
}
int main(int argc,char** argv) {
    try {
        const auto opt=options(argc,argv);
        if(opt.help) {
            std::cout<<"Usage: alexgordon_level [--asset-root ROOT] [--map data/maps/map1-1.map]\n"
                "       [--inspect | --coverage | --smoke-test]\n"
                "Controls: arrows/WASD pan; +/- or wheel zoom; Home reset; F overview; Escape quit.\n"
                "Static study viewer: derived objects/effects skipped; draw ordering and lighting provisional.\n";
            return 0;
        }
        if(opt.root.empty())throw std::runtime_error("--asset-root or ALEXGORDON_ASSET_ROOT required");
        ag::AssetSource assets(opt.root);
        const auto map=ag::read_map(assets.read(opt.map),opt.map);
        const auto scene=ag::decode_scene(map);
        const ag::LevelScene level(assets,map,scene);
        if(opt.coverage) {std::cout<<level.coverage_dump();return 0;}
        std::size_t skipped=0;for(const auto& row:level.ledger())if(row.status=="skipped")++skipped;
        std::cout<<opt.map<<" "<<map.width<<'x'<<map.height<<" prototypes="<<map.prototypes.size()
            <<" instances="<<map.instances.size()<<" layers="<<map.layers.size()<<" sprites="<<level.sprite_count()
            <<" records="<<level.ledger().size()<<" skipped_records="<<skipped
            <<"\nStatic geometry/parallax from evidence; batching, sampling and lighting provisional. See --coverage.\n";
        if(opt.inspect)return 0;
        Platform platform;platform.init();ag::QuadRenderer renderer;renderer.init();
        ag::Camera camera;reset(camera,map);
        if(opt.smoke) {
            ag::run_quad_smoke(platform.window,renderer);
            for(const auto& point:std::vector<ag::CameraPoint>{{-6000,0},{0,0},{6000,0},{0,-1200},{0,1200}}) {
                camera.set_center(point.x,point.y);camera.clamp_to_map(map.width,map.height);
                show(level,renderer,platform.window,camera);glFinish();
                std::cout<<"scene camera="<<camera.center_x()<<','<<camera.center_y()<<" quads="<<level.quads(camera).size()<<" draw=PASS\n";
                SDL_GL_SwapWindow(platform.window);
            }
            std::cout<<"B3 graphical smoke PASS (synthetic pixels and level draw; original comparison unperformed)\n";
            return 0;
        }
        std::cout<<"Arrows/WASD pan, +/- or wheel zoom, Home reset, F overview, Escape quit.\n";
        bool running=true;auto previous=SDL_GetTicks64();
        while(running) {
            SDL_Event event;
            while(SDL_PollEvent(&event)) {
                if(event.type==SDL_QUIT)running=false;
                if(event.type==SDL_KEYDOWN) {
                    const auto key=event.key.keysym.sym;
                    if(key==SDLK_ESCAPE)running=false;
                    if(key==SDLK_HOME)reset(camera,map);
                    if(key==SDLK_f) {camera.set_center(0,0);camera.set_zoom(std::min(800.0/std::max(1u,map.width),600.0/std::max(1u,map.height)));}
                    if(key==SDLK_EQUALS || key==SDLK_PLUS || key==SDLK_KP_PLUS)camera.set_zoom(std::min(8.0,camera.zoom()*1.25));
                    if(key==SDLK_MINUS || key==SDLK_KP_MINUS)camera.set_zoom(std::max(.02,camera.zoom()/1.25));
                }
                if(event.type==SDL_MOUSEWHEEL) {
                    const auto direction=event.wheel.direction==SDL_MOUSEWHEEL_FLIPPED?-event.wheel.y:event.wheel.y;
                    if(direction)camera.set_zoom(std::clamp(camera.zoom()*(direction>0?1.25:.8),.02,8.0));
                }
                if(event.type==SDL_MOUSEBUTTONDOWN) {
                    int ww,wh,dw,dh;SDL_GetWindowSize(platform.window,&ww,&wh);SDL_GL_GetDrawableSize(platform.window,&dw,&dh);
                    const auto logical=ag::Viewport::fit(dw,dh).mouse(event.button.x,event.button.y,ww,wh,dw,dh);
                    if(logical.inside) {const auto world=camera.screen_to_world(logical.x,logical.y);std::cout<<"camera-plane world="<<world.x<<','<<world.y<<'\n';}
                }
            }
            const auto now=SDL_GetTicks64();const auto dt=std::min(.05,(now-previous)/1000.0);previous=now;
            if(!(SDL_GetWindowFlags(platform.window)&SDL_WINDOW_INPUT_FOCUS)) {SDL_Delay(16);continue;}
            const auto* keys=SDL_GetKeyboardState(nullptr);
            const int dx=(keys[SDL_SCANCODE_RIGHT]||keys[SDL_SCANCODE_D])-(keys[SDL_SCANCODE_LEFT]||keys[SDL_SCANCODE_A]);
            const int dy=(keys[SDL_SCANCODE_DOWN]||keys[SDL_SCANCODE_S])-(keys[SDL_SCANCODE_UP]||keys[SDL_SCANCODE_W]);
            camera.pan(dx*500*dt/camera.zoom(),dy*500*dt/camera.zoom());camera.clamp_to_map(map.width,map.height);
            show(level,renderer,platform.window,camera);SDL_GL_SwapWindow(platform.window);SDL_Delay(1);
        }
        return 0;
    } catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
