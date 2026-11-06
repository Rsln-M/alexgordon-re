#pragma once
#include "alexgordon/level_scene.hpp"
#include <cstdint>

namespace ag {
enum class WaterKind {Plane, Mirror, Border};
struct WaterSurface {
    WaterKind kind=WaterKind::Plane;
    std::size_t original_index=0,layer=0;
    std::array<float,7> geometry{};
    std::array<float,2> parallax{1,1};
    float near_parallax_y=1;
    std::shared_ptr<const Image> image;
    std::vector<unsigned> phases;
};
// B6c: 0x434ec0/0x435750/0x435360 geometry and 0x435fe0/0x4364e0/
// 0x436880 meshes. See recon/b6c_water_results.md for evidence and limits.
// sin identification, independent visual RNG, all-surface clock and zoom are
// explicit portable policies. Rendering never modifies gameplay or RNG.
std::vector<DrawQuad> water_mesh(const WaterSurface&,const Camera&,std::uint64_t simulation_tick);
class WaterScene {
public:
    WaterScene(const AssetSource&,const ObjectScene&);
    const std::vector<WaterSurface>& surfaces() const {return surfaces_;}
    std::vector<SceneActorQuad> quads(const Camera&,std::uint64_t simulation_tick) const;
private:
    std::vector<WaterSurface> surfaces_;
};
} // namespace ag
