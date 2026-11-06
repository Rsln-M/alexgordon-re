#pragma once
#include "alexgordon/bitmap_font.hpp"
#include "alexgordon/player_flow.hpp"
namespace ag {
// External original font/background, portable layout and navigation labels.
// No claim of original menu geometry, animation or complete progression flow.
class FlowMenu {
public:
    explicit FlowMenu(const AssetSource&);
    std::vector<DrawQuad> frame(const PlayerFlow&) const;
private:
    BitmapFont font_;
    std::shared_ptr<const Image> background_,solid_,pause_;
};
} // namespace ag
