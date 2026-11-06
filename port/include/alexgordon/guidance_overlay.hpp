#pragma once
#include "alexgordon/quad_renderer.hpp"
#include <string>

namespace ag {
// Provisional B5f2 presentation: English hints adapted to the portable host's
// controls, not the original font/dialog appearance. Original localized text
// remains available separately through ResourceDatabase.
std::string portable_hint(std::string key);
// Logical 800x600 screen quads, appended after the world. At most three lines;
// long input wraps/clips inside the panel. Empty/whitespace input draws nothing.
// Self-authored 5x7 ASCII glyphs; no external font or graphics context required.
std::vector<DrawQuad> guidance_overlay(std::string text);
} // namespace ag
