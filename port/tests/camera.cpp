#include "alexgordon/camera.hpp"
#include "alexgordon/viewer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
std::size_t checks=0;
void check(bool value,const char* reason) {++checks;if (!value) throw std::runtime_error(reason);}
void near(double actual,double expected,const char* reason) {
    check(std::abs(actual-expected)<=1e-10*std::max(1.0,std::abs(expected)),reason);
}
template<class F> void fails(F f,const char* reason) {
    bool failed=false;try {f();}catch (const std::runtime_error&) {failed=true;}check(failed,reason);
}
}
int main() {
    try {
        ag::Camera camera;
        const auto center=camera.world_to_screen(0,0);near(center.x,400,"center x");near(center.y,300,"center y");
        const auto corner=camera.screen_to_world(0,0);near(corner.x,-400,"corner x");near(corner.y,-300,"corner y");
        for (const double x:{-6400.0,-400.0,0.0,17.25,6400.0})
            for (const double y:{-1500.0,-300.0,0.0,7.5,1500.0})
                for (const double zoom:{0.25,1.0,2.0,8.0}) {
                    camera.set_center(175,-217);camera.set_zoom(zoom);
                    const auto screen=camera.world_to_screen(x,y),world=camera.screen_to_world(screen.x,screen.y);
                    near(world.x,x,"roundtrip world x");near(world.y,y,"roundtrip world y");
                    const auto back=camera.world_to_screen(world.x,world.y);
                    near(back.x,screen.x,"roundtrip screen x");near(back.y,screen.y,"roundtrip screen y");
                }
        camera=ag::Camera(100,200,2);
        auto v=camera.visible_world();near(v.left,-100,"zoom left");near(v.right,300,"zoom right");
        near(v.top,50,"zoom top");near(v.bottom,350,"zoom bottom");
        check(camera.visible({0,100,100,200}),"inside rectangle");
        check(camera.visible({-110,0,-100,100}),"touching rectangle");
        check(!camera.visible({-110,0,-100.01,100}),"outside rectangle");
        camera.pan(-25,35);near(camera.center_x(),75,"pan x");near(camera.center_y(),235,"pan y");
        camera=ag::Camera(7000,-2000,1);camera.clamp_to_map(12800,3000);
        near(camera.center_x(),6000,"map clamp right");near(camera.center_y(),-1200,"map clamp top");
        camera.set_center(-7000,2000);camera.clamp_to_map(12800,3000);
        near(camera.center_x(),-6000,"map clamp left");near(camera.center_y(),1200,"map clamp bottom");
        camera.clamp_to_map(100,50);near(camera.center_x(),0,"small map x");near(camera.center_y(),0,"small map y");
        camera.set_center(7,9);camera.clamp_to_map(800,600);near(camera.center_x(),0,"exact screen map x");
        near(camera.center_y(),0,"exact screen map y");
        // A logical point taken through HiDPI/letterbox input must select the same
        // world point, regardless of drawable and window dimensions.
        camera=ag::Camera(2800,-900,0.5);
        for (const auto size: {std::array<int,4>{800,600,800,600},std::array<int,4>{1200,600,1200,600},
                              std::array<int,4>{600,900,1200,1800},std::array<int,4>{1024,768,2048,1536}}) {
            const int ww=size[0],wh=size[1],dw=size[2],dh=size[3];const auto vp=ag::Viewport::fit(dw,dh);
            for (const auto screen: {ag::CameraPoint{0,0},ag::CameraPoint{400,300},ag::CameraPoint{799,599}}) {
                const auto logical=vp.mouse((vp.x+screen.x*vp.width/800)*ww/dw,
                                            (vp.y+screen.y*vp.height/600)*wh/dh,ww,wh,dw,dh);
                check(logical.inside,"logical point inside viewport");
                const auto expected=camera.screen_to_world(screen.x,screen.y),world=camera.screen_to_world(logical.x,logical.y);
                near(world.x,expected.x,"HiDPI camera x");near(world.y,expected.y,"HiDPI camera y");
            }
        }
        const double nan=std::numeric_limits<double>::quiet_NaN(),inf=std::numeric_limits<double>::infinity();
        fails([&]{camera.set_zoom(0);},"zero zoom");fails([&]{camera.set_zoom(-1);},"negative zoom");
        fails([&]{camera.set_zoom(nan);},"NaN zoom");fails([&]{camera.set_zoom(inf);},"infinite zoom");
        fails([&]{camera.set_zoom(std::numeric_limits<double>::denorm_min());},"unrepresentable inverse zoom");
        fails([&]{camera.set_center(nan,0);},"NaN center");fails([&]{camera.pan(inf,0);},"infinite pan");
        fails([&]{camera.world_to_screen(0,inf);},"infinite world coordinate");
        fails([&]{camera.screen_to_world(nan,0);},"NaN screen coordinate");
        fails([&]{camera.visible({1,0,0,1});},"inverted rectangle");
        fails([&]{camera.visible({0,0,inf,1});},"infinite rectangle");
        fails([&]{camera.clamp_to_map(-1,600);},"negative map dimensions");
        fails([&]{camera.clamp_to_map(800,nan);},"NaN map dimensions");
        std::cout << "camera checks=" << checks << " PASS (portable viewer policy)\n";return 0;
    } catch(const std::exception& e) {std::cerr << "FAIL: " << e.what() << '\n';return 1;}
}
