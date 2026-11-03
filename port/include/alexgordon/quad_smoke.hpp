#pragma once
struct SDL_Window;
namespace ag {
class QuadRenderer;
// Requires an initialized renderer and its current visible SDL/GLES context.
// Resizes temporarily, reads deterministic synthetic framebuffer samples before
// swap, and throws on failure. This checks portable renderer behavior only.
void run_quad_smoke(SDL_Window*, QuadRenderer&);
} // namespace ag
