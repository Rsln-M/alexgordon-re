#pragma once
#include "alexgordon/camera.hpp"
#include "alexgordon/quad_renderer.hpp"
#include "alexgordon/scene.hpp"

namespace ag {
struct LevelCoverage {
    std::string section;
    std::size_t index=0,offset=0;
    std::string status,reason; // decoded metadata, provisional drawing, or skipped.
};
struct StaticSprite {
    std::shared_ptr<const Image> image;
    std::array<float,7> geometry{};
    std::array<float,2> parallax{1,1};
    std::array<std::array<std::uint8_t,4>,4> color{};
    bool mirror_x=false,mirror_y=false;
    bool repeat=false;
};
struct MapImage {
    std::shared_ptr<const Image> image;
    std::string base_path,mask_path;
    std::vector<std::string> diagnostics;
};
// Map-specific ImageLib probe order from 0x5892b0. B2 ResourceStore deliberately
// retains its existing exact-extension policy; this API does not change it.
MapImage load_map_image(const AssetSource&,const std::string& requested_path);
// Evidence-derived geometry subset; caller camera/zoom and filtering are portable
// viewer policy. See recon/b3_map_evidence.md, 0x406380 / 0x4019d0 / 0x409e80.
DrawQuad make_static_quad(const StaticSprite&,const Camera&);
struct SceneActorQuad {DrawQuad quad;std::size_t layer=0,original_index=0;};
class LevelScene {
public:
    LevelScene(const AssetSource&,const MapFile&,const SceneData&);
    const std::vector<LevelCoverage>& ledger() const {return ledger_;}
    std::size_t sprite_count() const {return sprites_.size();}
    // Optional B4 actor follows static sprites in its original file-order layer.
    std::vector<DrawQuad> quads(const Camera&,const DrawQuad* actor=nullptr,std::size_t actor_layer=0) const;
    // B5c1 actor presentation: layer order, then source order after statics.
    // Original batching/lighting remains provisional as in the B3 viewer.
    std::vector<DrawQuad> quads(const Camera&,std::vector<SceneActorQuad> actors) const;
    std::string coverage_dump() const;
private:
    std::vector<StaticSprite> sprites_;
    std::vector<std::size_t> sprite_layers_;
    std::vector<LevelCoverage> ledger_;
};
} // namespace ag
