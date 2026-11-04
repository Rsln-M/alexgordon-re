#pragma once
#include "alexgordon/maps.hpp"
#include <optional>

namespace ag {
// B3 decoding subset. Names are portable analyst labels; see recon/b3_map_evidence.md.
struct SceneLimits { std::size_t tags = 2000000, string_bytes = 1024 * 1024; };
struct SceneTag {
    std::uint16_t id = 0;
    std::uint8_t encoding = 0;
    std::size_t offset = 0, payload_offset = 0, end = 0;
    std::vector<std::uint8_t> payload; // Includes NUL for encoding 9.
    std::uint32_t unsigned_value() const;
    float float_value() const;
    std::string string_value() const;
};
const SceneTag* scene_tag(const std::vector<SceneTag>&, std::uint16_t id); // Last value wins.
struct InstanceHeader {
    std::uint16_t parent_ref = 0; // 1-based original instance reference; zero means none.
    std::array<std::array<std::uint8_t,4>,4> color{};
    std::array<std::array<std::uint8_t,3>,4> secondary_color{};
};
struct ScenePrototype {
    MapRecord record;
    std::uint16_t type = 0;
    std::vector<SceneTag> tags;
    std::string image_path;
};
std::uint16_t scene_prototype_flags(const ScenePrototype&); // cProto+6; sequential set/clear.
struct SceneInstance {
    std::size_t original_index = 0; // Stable zero-based file index, never a filtered actor index.
    MapRecord record;
    std::uint16_t prototype_index = 0, type = 0;
    std::optional<InstanceHeader> header;
    std::vector<SceneTag> tags;
    // Serialized tags39..45: x,y,local_x,local_y,width,height,rotation_degrees.
    // These precede class initialization; they are not final interaction bounds.
    std::array<float,7> geometry{};
    std::uint8_t geometry_present = 0; // Bit n means tag39+n was present, including explicit zero.
    std::optional<std::array<float,2>> position() const {
        if ((geometry_present & 3) != 3) return std::nullopt;
        return std::array<float,2>{geometry[0],geometry[1]};
    }
    bool decoded = false;
    std::string reason;
};
struct SceneLayer {
    MapLayerPair records;
    std::vector<SceneTag> prototype_tags;
    InstanceHeader header;
    std::string name; // Original bytes, variable NUL-terminated field.
    std::vector<std::size_t> members; // Zero based, original membership order retained.
    std::vector<SceneTag> tags;
    std::array<float,2> parallax{1,1};
    bool decoded = false;
    std::string reason;
};
struct SceneCoverage {
    std::string section;
    std::size_t index = 0, offset = 0;
    bool decoded = false;
    std::string reason;
};
struct SceneData {
    std::vector<ScenePrototype> prototypes;
    std::vector<SceneInstance> instances;
    std::vector<SceneLayer> layers;
    std::vector<SceneCoverage> coverage;
};
// Structural decoding only: plain type200 bodies and layer records. Other
// instance bodies remain opaque and every record is represented in coverage.
SceneData decode_scene(const MapFile&, const SceneLimits& = {});
// B4 hero type1001 uses base instance header/tag reader (0x5fce14 slot4
// 0x408360; slot0 0x41f3a0 jumps to0x408410). B3 coverage is unchanged.
SceneInstance decode_hero_instance(const MapFile&,std::size_t instance_index,const SceneLimits& = {});

struct SceneObjectLinks {
    std::optional<std::size_t> parent, layer; // Zero based; layer follows last assignment.
    std::vector<std::size_t> children; // Source order, NOT runtime folder sorting/update order.
    std::string diagnostic; // Non-folder/unknown parent capability remains unresolved.
};
struct ObjectScene {
    SceneData scene;
    std::vector<SceneObjectLinks> links; // Exactly one entry per original instance.
    std::vector<std::uint16_t> prototype_flags; // Raw cProto+6 bits, NOT runtime active state.
};
// B5b opt-in structural definitions for the 16 derived types verified on map1-1.
// Unknown types stay opaque. No actors, transforms, initialization or interactions
// are executed. See recon/b5b_results.md for addresses, confidence and limits.
// Bad extents/tags, out-of-range parents and cyclic folder links throw as a
// portable reader safety policy; original malformed-input behavior is not reproduced.
ObjectScene decode_object_scene(const MapFile&,const SceneLimits& = {});
} // namespace ag
