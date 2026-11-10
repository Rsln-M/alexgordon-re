#pragma once
#include "alexgordon/viewer.hpp"
#include <array>
#include <memory>
#include <optional>
#include <string_view>

namespace ag {
// Limits and rejection policies are portable design, not recovered game limits.
struct ReaderLimits {
    std::size_t bytes = 16 * 1024 * 1024, nodes = 65536,
                properties = 1000000, depth = 128;
};
struct ResourceText {
    std::string bytes, utf8;
    std::vector<std::size_t> undefined_bytes;
};
ResourceText cp1251(std::string_view bytes);
struct Property { ResourceText key, value; std::size_t offset = 0; };
using Properties = std::vector<Property>;
const ResourceText& property(const Properties&, const std::string& key);
// Decimal prefix conversion matching documented atol usage for in-range values.
// No digits -> zero; overflow is an explicit portable error.
std::int32_t decimal_prefix(std::string_view value);
// Strict finite decimal/scientific input, independent of the process locale.
// Rejects leading '+', whitespace, trailing bytes, overflow and underflow to zero.
std::optional<float> finite_decimal(std::string_view value);
struct Module {
    ResourceText name;
    std::uint32_t type = 0, subtype = 0;
    std::size_t start = 0, own_end = 0, end = 0;
    Properties properties;
    std::vector<std::size_t> children;
};
struct ModuleIndex { ResourceText name; std::uint32_t offset = 0, size = 0; std::size_t node = 0; };
struct ImageDefinition {
    Properties properties;
    std::string key, path;
    bool preload = false;
    std::int32_t columns = 0, rows = 0;
};
struct StringDefinition { Properties properties; std::string key; ResourceText text; };
struct ResourceDatabase {
    std::vector<std::uint8_t> source;
    std::array<std::uint32_t,9> header{};
    std::array<std::string,2> table_preambles;
    std::vector<ModuleIndex> index;
    std::vector<Module> modules; // Preorder, stable numeric child indices.
    std::vector<ImageDefinition> images;
    std::vector<StringDefinition> strings;
    std::vector<std::string> diagnostics;
    const Module& module(const std::string& name) const; // indexed modules only
    const ImageDefinition& image(const std::string& key) const;
    const StringDefinition& string(const std::string& key) const;
};
ResourceDatabase read_dtm(const std::vector<std::uint8_t>&, const std::string& name = "Resources.dtm",
                          const ReaderLimits& = {});
struct IniEntry { std::string raw, section, key, value; std::size_t line = 0; bool is_value = false, is_section = false; };
struct IniFile {
    std::vector<IniEntry> entries; // All original lines, including unrecognized lines.
    std::optional<ResourceText> get(const std::string& section, const std::string& key) const;
    std::optional<std::int32_t> integer(const std::string& section, const std::string& key) const;
};
IniFile read_ini(const std::vector<std::uint8_t>&, const std::string& name = "INI", const ReaderLimits& = {});
struct ManifestEntry { std::string group, kind, id, path; std::map<std::string,std::string> attributes; };
struct Manifest { std::vector<std::string> groups; std::vector<ManifestEntry> entries; };
Manifest read_manifest(const std::vector<std::uint8_t>&, const std::string& name = "data.xml", const ReaderLimits& = {});
// Returns every mismatch; XML is a development reference, never a DTM fallback.
std::vector<std::string> compare_resource_xml(const ResourceDatabase&, const std::vector<std::uint8_t>&,
                                            const ReaderLimits& = {});
struct ImagePaths { std::string base, mask; };
class ResourceStore {
public:
    // Source/database must outlive the store. Cache owns immutable decoded images.
    ResourceStore(const AssetSource& source, const ResourceDatabase& database) : source_(source), database_(database) {}
    ImagePaths image_paths(const std::string& key) const;
    std::shared_ptr<const Image> image(const std::string& key);
    void clear() { cache_.clear(); }
private:
    const AssetSource& source_;
    const ResourceDatabase& database_;
    std::map<std::string,std::shared_ptr<const Image>> cache_;
};
std::string canonical_dump(const ResourceDatabase&);
} // namespace ag
