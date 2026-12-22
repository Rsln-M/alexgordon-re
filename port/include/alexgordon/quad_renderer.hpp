#pragma once
#include "alexgordon/viewer.hpp"
#include <array>
#include <memory>

namespace ag {
struct QuadVertex {
    float x = 0, y = 0, u = 0, v = 0;
    std::array<std::uint8_t,4> color{255,255,255,255};
    float mu = 0, mv = 0;
};
struct DrawQuad {
    std::shared_ptr<const Image> image;
    std::shared_ptr<const Image> mask_image;
    // Top-left, top-right, bottom-right, bottom-left; normalized texture UVs.
    // Positions use the 800x600 logical screen; vertices may form arbitrary quads.
    std::array<QuadVertex,4> vertices{};
    // Portable approximation of split world wrapping: fract() normalized UVs
    // in the shader, including negative coordinates; textures stay clamp-to-edge.
    bool repeat = false;
    bool additive = false;
    bool modulate2x = false;
};
// Portable renderer: ordered straight-alpha textured quads, interpolated vertex tint,
// nearest sampling and clamp-to-edge. No original game rendering claim.
// A current GLES2 context is required for init/draw/clear_textures/destruction.
// Retains each uploaded immutable Image until clear_textures or destruction.
class QuadRenderer {
public:
    QuadRenderer();
    ~QuadRenderer();
    QuadRenderer(const QuadRenderer&) = delete;
    QuadRenderer& operator=(const QuadRenderer&) = delete;
    void init();
    void clear_textures();
    // Context was destroyed: forget names WITHOUT issuing GL deletion calls.
    // Safe with no current context. Call init() in the replacement context.
    void abandon_context() noexcept;
    void draw(const std::vector<DrawQuad>&, const Viewport&, int drawable_width, int drawable_height);
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
} // namespace ag
