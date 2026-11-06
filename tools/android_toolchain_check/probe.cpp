// Build/link probe only. No original assets and no device runtime claim.
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <tinyxml2.h>
#include <GLES2/gl2.h>
#include <EGL/egl.h>
#include <filesystem>

extern "C" int b7a_toolchain_probe() {
    SDL_version version{};
    SDL_GetVersion(&version);
    tinyxml2::XMLDocument document;
    const auto xml = document.Parse("<probe/>");
    const auto path = std::filesystem::path("probe") / "data";
    // Retain references to shared libraries to verify Android linkage.
    return version.major + IMG_Linked_Version()->major + Mix_Linked_Version()->major
        + Mix_GetNumMusicDecoders() + static_cast<int>(path.string().size())
        + static_cast<int>(xml) + static_cast<int>(glGetError())
        + static_cast<int>(eglGetError());
}
