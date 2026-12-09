#pragma once
#include <cstdint>
#include <filesystem>
#include <vector>

namespace ag {
enum class Language : std::uint8_t { Russian = 0, English = 1 };
// B6e/B8f portable policy; independent of checkpoint progress and original profiles.
struct Settings {
    bool fullscreen=false;
    unsigned music=100,effects=100;
    Language language=Language::Russian;
};
inline bool operator==(const Settings& a,const Settings& b) {
    return a.fullscreen==b.fullscreen&&a.music==b.music&&a.effects==b.effects&&a.language==b.language;
}
inline bool operator!=(const Settings& a,const Settings& b){return !(a==b);}
std::vector<std::uint8_t> encode_settings(const Settings&);
Settings decode_settings(const std::vector<std::uint8_t>&);
class SettingsStore {
public:
    SettingsStore(std::filesystem::path directory,std::filesystem::path allowed_root);
    Settings load() const; // Missing file uses defaults; invalid file throws.
    void write(const Settings&) const;
    std::filesystem::path path() const;
private:
    std::filesystem::path directory_,root_;
    void validate_paths() const;
};
}
