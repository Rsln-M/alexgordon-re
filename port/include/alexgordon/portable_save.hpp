#pragma once
#include <cstdint>
#include <filesystem>
#include <vector>

namespace ag {
// Portable B6d checkpoint policy: recon/b6d1_save_contract.md. No legacy import.
struct PortableSave {
    std::uint64_t content=0;
    std::uint32_t score=0,collected=0,stars=0,star_bits=0,lives=3;
    float health=4;
    std::uint32_t checkpoint=UINT32_MAX;
    std::vector<std::uint32_t> pickups,checkpoints,turtles,secrets;
};
std::uint64_t save_fingerprint(const std::vector<std::uint8_t>&);
std::vector<std::uint8_t> encode_save(const PortableSave&);
PortableSave decode_save(const std::vector<std::uint8_t>&);
// Only descendants of the caller's workspace save root are accepted.
class SaveStore {
public:
    SaveStore(std::filesystem::path directory,std::filesystem::path allowed_root);
    bool exists() const;
    PortableSave load() const;
    void write(const PortableSave&) const;
    std::filesystem::path path() const;
private:
    std::filesystem::path directory_,root_;
    void validate_paths() const;
};
}
