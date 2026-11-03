#pragma once
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace ag {
struct Options {
    std::filesystem::path root;
    std::string image = "data/images/menu/loading_back.jpg";
    std::string mask;
    std::string resource_image;
    bool smoke = false;
    bool help = false;
};
Options parse_options(const std::vector<std::string>& args, const char* environment_root);

// Portable policy: index only shipped data/, never local root saves/profile files.
class AssetSource {
public:
    explicit AssetSource(std::filesystem::path root);
    std::filesystem::path resolve(const std::string& relative) const;
    std::vector<std::uint8_t> read(const std::string& relative) const;
    std::vector<std::string> paths() const;
private:
    std::filesystem::path root_;
    std::map<std::string, std::vector<std::filesystem::path>> index_;
};

struct Image {
    int width = 0, height = 0;
    std::vector<std::uint8_t> rgba;
};
Image decode(const std::vector<std::uint8_t>& bytes, const std::string& name);
void compose_mask(Image& image, const Image& mask);
Image load_image(const AssetSource& source, const std::string& image, const std::string& mask = {});

struct Point { double x = 0, y = 0; bool inside = false; };
struct Viewport {
    int x = 0, y = 0, width = 0, height = 0;
    static Viewport fit(int drawable_width, int drawable_height);
    Point mouse(double x, double y, int window_width, int window_height,
                int drawable_width, int drawable_height) const;
};
} // namespace ag
