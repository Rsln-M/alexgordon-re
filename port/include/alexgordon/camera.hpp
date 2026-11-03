#pragma once

namespace ag {
struct CameraPoint { double x = 0, y = 0; };
struct WorldRect { double left = 0, top = 0, right = 0, bottom = 0; };
// Portable level-inspector policy, not recovered original camera behavior:
// centered world coordinates, positive y down, an 800x600 logical screen,
// and zoom measured in logical pixels per world unit.
class Camera {
public:
    Camera(double center_x = 0, double center_y = 0, double zoom = 1);
    double center_x() const { return x_; }
    double center_y() const { return y_; }
    double zoom() const { return zoom_; }
    void set_center(double x, double y);
    void set_zoom(double zoom);
    void pan(double world_dx, double world_dy);
    CameraPoint world_to_screen(double x, double y) const;
    CameraPoint screen_to_world(double x, double y) const;
    WorldRect visible_world() const;
    bool visible(const WorldRect&) const;
    // Map extents are [-width/2,width/2] x [-height/2,height/2].
    // If the viewport is larger than the map, center that axis on zero.
    void clamp_to_map(double width, double height);
private:
    double x_ = 0, y_ = 0, zoom_ = 1;
};
} // namespace ag
