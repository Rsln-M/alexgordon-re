#include "alexgordon/camera.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace ag {
namespace {
double finite(double x) {
    if (!std::isfinite(x)) throw std::runtime_error("Camera requires finite coordinates/results");
    return x;
}
}
Camera::Camera(double x, double y, double zoom) { set_center(x,y); set_zoom(zoom); }
void Camera::set_center(double x,double y) { finite(x);finite(y);x_=x;y_=y; }
void Camera::set_zoom(double zoom) {
    finite(zoom);
    if (zoom<=0 || !std::isfinite(400/zoom)) throw std::runtime_error("Camera zoom must be positive and representable");
    zoom_=zoom;
}
void Camera::pan(double dx,double dy) { set_center(finite(x_+dx),finite(y_+dy)); }
CameraPoint Camera::world_to_screen(double x,double y) const {
    finite(x);finite(y);return {finite(400+(x-x_)*zoom_),finite(300+(y-y_)*zoom_)};
}
CameraPoint Camera::screen_to_world(double x,double y) const {
    finite(x);finite(y);return {finite(x_+(x-400)/zoom_),finite(y_+(y-300)/zoom_)};
}
WorldRect Camera::visible_world() const {
    const auto a=screen_to_world(0,0),b=screen_to_world(800,600);
    return {a.x,a.y,b.x,b.y};
}
bool Camera::visible(const WorldRect& r) const {
    finite(r.left);finite(r.top);finite(r.right);finite(r.bottom);
    if (r.right<r.left || r.bottom<r.top) throw std::runtime_error("Camera rectangle bounds are inverted");
    const auto v=visible_world();
    return r.right>=v.left && r.left<=v.right && r.bottom>=v.top && r.top<=v.bottom;
}
void Camera::clamp_to_map(double width,double height) {
    finite(width);finite(height);
    if (width<0 || height<0) throw std::runtime_error("Camera map dimensions must be nonnegative");
    const double max_x=std::max(0.0,width/2-400/zoom_),max_y=std::max(0.0,height/2-300/zoom_);
    set_center(std::clamp(x_,-max_x,max_x),std::clamp(y_,-max_y,max_y));
}
} // namespace ag
