#include "alexgordon/quad_smoke.hpp"
#include "alexgordon/quad_renderer.hpp"
#include <SDL.h>
#include <GLES2/gl2.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <functional>
#include <iostream>
#include <stdexcept>

namespace ag {
namespace {
using Color=std::array<std::uint8_t,4>;
std::shared_ptr<const Image> solid(Color color) {
    auto image=std::make_shared<Image>();image->width=1;image->height=1;
    image->rgba.assign(color.begin(),color.end());return image;
}
DrawQuad rectangle(const std::shared_ptr<const Image>& image,float x1,float y1,float x2,float y2,
                   bool mirror=false,Color color={255,255,255,255}) {
    DrawQuad quad;quad.image=image;
    const float u1=mirror?1.0f:0.0f,u2=mirror?0.0f:1.0f;
    quad.vertices={QuadVertex{x1,y1,u1,0,color},QuadVertex{x2,y1,u2,0,color},
                   QuadVertex{x2,y2,u2,1,color},QuadVertex{x1,y2,u1,1,color}};
    return quad;
}
void settle(SDL_Window* window,int width,int height) {
    SDL_SetWindowSize(window,width,height);
    // Give the window system time to deliver the actual drawable resize before
    // rendering. The caller queries actual sizes; no assumption of a 1:1 DPI scale.
    for (int i=0;i<8;++i) {SDL_PumpEvents();SDL_Delay(10);}
}
struct WindowSize {
    SDL_Window* window;
    int width=0,height=0;
    explicit WindowSize(SDL_Window* w):window(w) {SDL_GetWindowSize(window,&width,&height);}
    ~WindowSize() {SDL_SetWindowSize(window,width,height);SDL_PumpEvents();}
};
}
void run_quad_smoke(SDL_Window* window,QuadRenderer& renderer) {
    const auto driver=SDL_GetCurrentVideoDriver();
    if (!window || !driver || !std::strcmp(driver,"offscreen") || !std::strcmp(driver,"dummy") ||
        (SDL_GetWindowFlags(window)&SDL_WINDOW_HIDDEN) || !SDL_GL_GetCurrentContext() || SDL_GL_GetCurrentWindow()!=window)
        throw std::runtime_error("Quad smoke requires an existing visible window and current GLES context");
    WindowSize restore(window);
    const auto red=solid({255,0,0,255}),blue=solid({0,0,255,128}),green=solid({0,255,0,255});
    const auto white=solid({255,255,255,255}),purple=solid({255,0,255,255}),orange=solid({255,128,0,255});
    auto split=std::make_shared<Image>();split->width=2;split->height=1;
    split->rgba={255,255,0,255,0,255,255,255};
    std::vector<DrawQuad> quads{
        rectangle(red,40,40,200,160),rectangle(blue,120,80,280,200),
        rectangle(green,300,40,380,120),rectangle(red,340,80,420,160),
        rectangle(split,40,240,200,320,true),rectangle(split,220,240,380,320),
        rectangle(white,440,40,560,160,false,{64,128,192,255}),
        rectangle(white,620,40,740,160,false,{255,0,0,128}),
        rectangle(purple,-80,440,80,660),rectangle(orange,760,-40,840,40),
        rectangle(red,-200,100,-100,200)};
    auto gradient=rectangle(white,440,240,600,400);
    gradient.vertices[0].color=gradient.vertices[3].color={0,255,0,255};
    gradient.vertices[1].color=gradient.vertices[2].color={255,0,0,255};quads.push_back(gradient);
    auto repeating=rectangle(split,220,440,620,520);
    repeating.repeat=true;
    repeating.vertices[0].u=repeating.vertices[3].u=-0.5f;
    repeating.vertices[1].u=repeating.vertices[2].u=2.5f;
    quads.push_back(repeating);
    std::size_t checks=0;
    for (const auto size:{std::array<int,2>{800,600},std::array<int,2>{1200,600},
                         std::array<int,2>{600,900},std::array<int,2>{1024,768}}) {
        settle(window,size[0],size[1]);
        int ww=0,wh=0,dw=0,dh=0;SDL_GetWindowSize(window,&ww,&wh);SDL_GL_GetDrawableSize(window,&dw,&dh);
        if (ww!=size[0] || wh!=size[1] || dw<=0 || dh<=0)
            throw std::runtime_error("Quad smoke requested window resize was not delivered");
        auto vp=Viewport::fit(dw,dh);
        // Two complete frames after settlement also exercise the cached-texture
        // path; validate the back buffer before swapping the second frame.
        renderer.draw(quads,vp,dw,dh);SDL_GL_SwapWindow(window);SDL_PumpEvents();
        SDL_GetWindowSize(window,&ww,&wh);SDL_GL_GetDrawableSize(window,&dw,&dh);
        if (ww!=size[0] || wh!=size[1] || dw<=0 || dh<=0)
            throw std::runtime_error("Quad smoke window changed during resize settlement");
        vp=Viewport::fit(dw,dh);
        renderer.draw(quads,vp,dw,dh);glFinish();
        auto expect_pixel=[&](int px,int py,const std::array<int,3>& expected,const char* label) {
            std::array<std::uint8_t,4> actual{};glReadPixels(px,dh-1-py,1,1,GL_RGBA,GL_UNSIGNED_BYTE,actual.data());
            if (glGetError()!=GL_NO_ERROR) throw std::runtime_error("Quad smoke framebuffer read failed");
            for (std::size_t c=0;c<3;++c) {
                if (std::abs(static_cast<int>(actual[c])-expected[c])>4)
                    throw std::runtime_error(std::string("Quad smoke ")+label+" requested="+std::to_string(ww)+"x"+
                        std::to_string(wh)+" drawable="+std::to_string(dw)+"x"+std::to_string(dh)+" channel="+
                        std::to_string(c)+" expected="+std::to_string(expected[c])+" actual="+std::to_string(actual[c]));
                ++checks;
            }
        };
        auto sample=[&](double x,double y,const std::array<int,3>& expected,const char* label) {
            const int px=vp.x+static_cast<int>(x*vp.width/800),py=vp.y+static_cast<int>(y*vp.height/600);
            expect_pixel(px,py,expected,label);
        };
        sample(60,60,{255,0,0},"opaque red");
        sample(160,120,{127,0,128},"blue alpha over red");
        sample(260,160,{0,0,128},"blue alpha over black");
        sample(320,60,{0,255,0},"second opaque texture");
        sample(360,100,{255,0,0},"opaque draw order");
        sample(80,280,{0,255,255},"mirrored left texel");
        sample(160,280,{255,255,0},"mirrored right texel");
        sample(260,280,{255,255,0},"normal left texel");
        sample(340,280,{0,255,255},"normal right texel");
        sample(500,100,{64,128,192},"constant vertex tint");
        sample(680,100,{128,0,0},"vertex alpha");
        sample(20,480,{255,0,255},"left/bottom clipping");
        sample(780,20,{255,128,0},"top/right clipping");
        sample(780,580,{0,0,0},"clear background");
        sample(240,480,{0,255,255},"negative repeating UV");
        sample(300,480,{255,255,0},"first repeating yellow");
        sample(380,480,{0,255,255},"first repeating cyan");
        sample(440,480,{255,255,0},"second repeating yellow");
        sample(500,480,{0,255,255},"second repeating cyan");
        sample(580,480,{255,255,0},"third repeating yellow");
        for (const double x:{480.0,520.0,560.0}) {
            const int px=vp.x+static_cast<int>(x*vp.width/800),py=vp.y+static_cast<int>(320.0*vp.height/600);
            const double logical_x=(px-vp.x+0.5)*800/vp.width;
            const int red_value=static_cast<int>(std::lround(255*(logical_x-440)/160));
            expect_pixel(px,py,{red_value,255-red_value,0},"interpolated vertex tint");
        }
        if (vp.x>0 || vp.y>0) {expect_pixel(0,0,{0,0,0},"letterbox clipping");expect_pixel(dw-1,dh-1,{0,0,0},"opposite letterbox clipping");}
        for (const auto logical:{std::array<double,2>{0.5,0.5},std::array<double,2>{400,300},std::array<double,2>{799.5,599.5}}) {
            const auto mapped=vp.mouse((vp.x+logical[0]*vp.width/800)*ww/dw,
                                       (vp.y+logical[1]*vp.height/600)*wh/dh,ww,wh,dw,dh);
            if (!mapped.inside || std::abs(mapped.x-logical[0])>1e-8 || std::abs(mapped.y-logical[1])>1e-8)
                throw std::runtime_error("Quad smoke inverse viewport transform failed");
            ++checks;
        }
        const auto outside=vp.mouse(-1,-1,ww,wh,dw,dh);
        if (outside.inside) throw std::runtime_error("Quad smoke outside input classified inside");
        ++checks;
        SDL_GL_SwapWindow(window);
        std::cout << "Quad smoke " << ww << 'x' << wh << " drawable=" << dw << 'x' << dh
                  << " textures/order/alpha/mirror/repeat/tint/clipping/input PASS\n";
    }
    std::cout << "Quad renderer graphical smoke PASS checks=" << checks << '\n';
}
} // namespace ag
