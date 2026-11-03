#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace ag {
// Portable reader limits; not recovered limits of the original game.
struct MapLimits { std::size_t bytes = 64 * 1024 * 1024, records = 1000000; };
struct MapRecord {
    std::size_t offset = 0;
    std::uint32_t size = 0;
    std::uint16_t field = 0;
    std::size_t body_offset() const { return offset + 6; }
    std::size_t end() const { return offset + size; }
};
struct MapLayerPair { MapRecord metadata, data; };
struct MapFile {
    std::vector<std::uint8_t> source;
    std::uint8_t version = 0;
    std::array<std::uint8_t,64> header{};
    std::array<std::uint8_t,128> name{};
    std::uint32_t width = 0, height = 0;
    std::uint16_t n2a = 0, n2b = 0;
    std::vector<MapRecord> prototypes, instances;
    std::vector<MapLayerPair> layers;
};
MapFile read_map(const std::vector<std::uint8_t>&, const std::string& name = "MAP", const MapLimits& = {});
struct WrfRecord {
    std::size_t offset = 0;
    // Exact bits survive even when values are NaN, infinity or signed zero.
    std::array<std::uint32_t,5> float_bits{};
    std::array<float,5> values{};
    std::uint8_t flag = 0;
};
struct WrfFile {
    std::vector<std::uint8_t> source;
    std::uint8_t first_byte = 0; // Saved reader ignores this byte; no version claim.
    std::vector<WrfRecord> records;
};
WrfFile read_wrf(const std::vector<std::uint8_t>&, const std::string& name = "WRF", const MapLimits& = {});
std::string canonical_map_dump(const MapFile&);
std::string canonical_wrf_dump(const WrfFile&);
} // namespace ag
