#include "alexgordon/viewer.hpp"
#include <SDL.h>
#include <SDL_image.h>
#include <algorithm>
#include <fstream>
#include <limits>
#include <memory>
#include <stdexcept>

namespace ag {
namespace {
std::string key(std::string name) {
    std::replace(name.begin(), name.end(), '\\', '/');
    std::filesystem::path p(name);
    if (p.is_absolute() || name.find(':') != std::string::npos)
        throw std::runtime_error("Asset path must be relative: " + name);
    for (const auto& part : p)
        if (part == "..") throw std::runtime_error("Asset path cannot contain '..': " + name);
    name = p.lexically_normal().generic_string();
    for (char& ch : name)
        if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
    return name;
}
bool within(const std::filesystem::path& path, const std::filesystem::path& parent) {
    auto p = path.begin();
    for (auto r = parent.begin(); r != parent.end(); ++r, ++p)
        if (p == path.end() || *p != *r) return false;
    return true;
}
void validate(const Image& image) {
    if (image.width <= 0 || image.height <= 0 ||
        image.rgba.size() != static_cast<std::size_t>(image.width) * image.height * 4)
        throw std::runtime_error("Invalid RGBA image dimensions/storage");
}
}

Options parse_options(const std::vector<std::string>& args, const char* environment_root) {
    Options out;
    bool explicit_image = false;
    if (environment_root) out.root = environment_root;
    for (std::size_t i = 0; i < args.size(); ++i) {
        const auto& arg = args[i];
        if (arg == "--smoke-test") out.smoke = true;
        else if (arg == "--help") out.help = true;
        else if (arg == "--asset-root" || arg == "--image" || arg == "--mask" || arg == "--resource-image") {
            if (++i == args.size() || args[i].empty() || args[i].rfind("--", 0) == 0)
                throw std::runtime_error("Missing value for " + arg);
            if (arg == "--asset-root") out.root = args[i];
            else if (arg == "--image") { out.image = args[i]; explicit_image = true; }
            else if (arg == "--resource-image") out.resource_image = args[i];
            else out.mask = args[i];
        } else throw std::runtime_error("Unknown option: " + arg);
    }
    if (!out.resource_image.empty() && (explicit_image || !out.mask.empty()))
        throw std::runtime_error("--resource-image cannot be combined with --image or --mask");
    if (!out.help && out.root.empty())
        throw std::runtime_error("Set --asset-root or ALEXGORDON_ASSET_ROOT to the game root containing data/");
    return out;
}

AssetSource::AssetSource(std::filesystem::path root) : root_(std::filesystem::canonical(root)) {
    const auto data = root_ / "data";
    if (!std::filesystem::is_directory(data))
        throw std::runtime_error("Asset root must contain data/: " + root_.string());
    for (const auto& entry : std::filesystem::recursive_directory_iterator(data)) {
        if (!entry.is_regular_file()) continue;
        const auto actual = std::filesystem::canonical(entry.path());
        if (!within(actual, data)) throw std::runtime_error("Asset symlink escapes data/: " + entry.path().string());
        index_[key(entry.path().lexically_relative(root_).generic_string())].push_back(actual);
    }
}
std::filesystem::path AssetSource::resolve(const std::string& relative) const {
    const auto found = index_.find(key(relative));
    if (found == index_.end()) throw std::runtime_error("Missing asset: " + relative);
    if (found->second.size() != 1) throw std::runtime_error("Ambiguous asset: " + relative);
    return found->second.front();
}
std::vector<std::uint8_t> AssetSource::read(const std::string& relative) const {
    const auto path = resolve(relative);
    // Portable viewer limit, not a recovered original limit.
    constexpr std::uintmax_t max_bytes = 128 * 1024 * 1024;
    const auto size = std::filesystem::file_size(path);
    if (size == 0 || size > max_bytes) throw std::runtime_error("Asset size out of bounds: " + relative);
    std::ifstream input(path, std::ios::binary);
    std::vector<std::uint8_t> bytes(static_cast<std::size_t>(size));
    if (!input.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(size)))
        throw std::runtime_error("Cannot read asset: " + relative);
    return bytes;
}
std::vector<std::string> AssetSource::paths() const {
    std::vector<std::string> result;
    for (const auto& pair : index_) result.push_back(pair.first);
    return result;
}

Image decode(const std::vector<std::uint8_t>& bytes, const std::string& name) {
    if (bytes.empty() || bytes.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::runtime_error("Invalid image byte count: " + name);
    auto extension = std::filesystem::path(name).extension().string();
    for (char& c : extension) if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    if (extension != ".JPG" && extension != ".JPEG" && extension != ".TGA" && extension != ".GIF")
        throw std::runtime_error("Unsupported viewer image extension: " + name);
    // TGA has no reliable magic: explicitly supply the type, including for memory streams.
    const char* type = extension == ".JPEG" ? "JPG" : extension.c_str() + 1;
    SDL_RWops* stream = SDL_RWFromConstMem(bytes.data(), static_cast<int>(bytes.size()));
    if (!stream) throw std::runtime_error("Image stream: " + std::string(SDL_GetError()));
    using Surface = std::unique_ptr<SDL_Surface, decltype(&SDL_FreeSurface)>;
    Surface decoded(IMG_LoadTyped_RW(stream, 1, type), SDL_FreeSurface);
    if (!decoded) throw std::runtime_error("Decode " + name + ": " + IMG_GetError());
    constexpr std::uint64_t max_pixels = 64 * 1024 * 1024;
    if (decoded->w <= 0 || decoded->h <= 0 ||
        static_cast<std::uint64_t>(decoded->w) * decoded->h > max_pixels)
        throw std::runtime_error("Decoded image dimensions out of bounds: " + name);
    Surface rgba(SDL_ConvertSurfaceFormat(decoded.get(), SDL_PIXELFORMAT_RGBA32, 0), SDL_FreeSurface);
    if (!rgba) throw std::runtime_error("RGBA conversion: " + std::string(SDL_GetError()));
    Image out{rgba->w, rgba->h, {}};
    out.rgba.resize(static_cast<std::size_t>(out.width) * out.height * 4);
    if (SDL_LockSurface(rgba.get()) != 0) throw std::runtime_error(SDL_GetError());
    const auto* pixels = static_cast<const std::uint8_t*>(rgba->pixels);
    for (int y = 0; y < out.height; ++y)
        std::copy_n(pixels + static_cast<std::size_t>(y) * rgba->pitch, out.width * 4,
                    out.rgba.data() + static_cast<std::size_t>(y) * out.width * 4);
    SDL_UnlockSurface(rgba.get());
    return out;
}
void compose_mask(Image& image, const Image& mask) {
    validate(image); validate(mask);
    if (image.width != mask.width || image.height != mask.height)
        throw std::runtime_error("Image/mask dimensions differ");
    // Saved evidence: recon/phase3_formats.md §1.4, GetImage 0x5892b0,
    // F-040 (high confidence). Original ARGB low byte is blue; replace alpha.
    for (std::size_t i = 0; i < image.rgba.size(); i += 4) image.rgba[i + 3] = mask.rgba[i + 2];
}
Image load_image(const AssetSource& source, const std::string& image, const std::string& mask) {
    auto out = decode(source.read(image), image);
    if (!mask.empty()) compose_mask(out, decode(source.read(mask), mask));
    return out;
}

Viewport Viewport::fit(int dw, int dh) {
    if (dw <= 0 || dh <= 0) return {};
    // Logical 800x600: saved evidence F-042, 0x47f2f0 / 0x48b4a0.
    // Integer pixel rounding/letterbox policy is portable design, not recovered behavior.
    const double scale = std::min(dw / 800.0, dh / 600.0);
    const int w = std::max(1, static_cast<int>(800 * scale));
    const int h = std::max(1, static_cast<int>(600 * scale));
    return {(dw - w) / 2, (dh - h) / 2, w, h};
}
Point Viewport::mouse(double px, double py, int ww, int wh, int dw, int dh) const {
    if (ww <= 0 || wh <= 0 || width <= 0 || height <= 0 || dw <= 0 || dh <= 0) return {};
    const double dx = px * dw / ww - x, dy = py * dh / wh - y;
    return {dx * 800 / width, dy * 600 / height,
            dx >= 0 && dy >= 0 && dx < width && dy < height};
}
} // namespace ag
