#include "alexgordon/viewer.hpp"
#include "alexgordon/resources.hpp"
#include <SDL.h>
#include <SDL_image.h>
#include <GLES2/gl2.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <stdexcept>

namespace {
void gl_check(const char* action) {
    const auto error = glGetError();
    if (error != GL_NO_ERROR) throw std::runtime_error(std::string(action) + " GL error " + std::to_string(error));
}
GLuint shader(GLenum type, const char* source) {
    GLuint id = glCreateShader(type);
    glShaderSource(id, 1, &source, nullptr); glCompileShader(id);
    GLint ok = 0; glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[4096]{}; glGetShaderInfoLog(id, sizeof(log), nullptr, log);
        glDeleteShader(id); throw std::runtime_error(std::string("Shader: ") + log);
    }
    return id;
}
struct Platform {
    SDL_Window* window = nullptr;
    SDL_GLContext context = nullptr;
    ~Platform() {
        if (context) SDL_GL_DeleteContext(context);
        if (window) SDL_DestroyWindow(window);
        IMG_Quit(); SDL_Quit();
    }
    void init() {
        if (SDL_Init(SDL_INIT_VIDEO) != 0) throw std::runtime_error(std::string("SDL video: ") + SDL_GetError());
        const char* driver = SDL_GetCurrentVideoDriver();
        std::cout << "SDL video driver=" << (driver ? driver : "<none>") << '\n';
        if (!driver || std::strcmp(driver, "offscreen") == 0 || std::strcmp(driver, "dummy") == 0)
            throw std::runtime_error("Viewer requires a visible desktop video backend; SDL selected an offscreen/dummy backend");
        if ((IMG_Init(IMG_INIT_JPG) & IMG_INIT_JPG) == 0) throw std::runtime_error(IMG_GetError());
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
        SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8); SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
        SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8); SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
        window = SDL_CreateWindow("Alex Gordon — B1 asset viewer", SDL_WINDOWPOS_CENTERED,
                    SDL_WINDOWPOS_CENTERED, 800, 600,
                    SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
        if (!window) throw std::runtime_error(std::string("SDL window: ") + SDL_GetError());
        context = SDL_GL_CreateContext(window);
        if (!context) throw std::runtime_error(std::string("GLES context: ") + SDL_GetError());
        std::cout << "video=" << SDL_GetCurrentVideoDriver() << " GL_VERSION=" << glGetString(GL_VERSION)
                  << " vendor=" << glGetString(GL_VENDOR) << " renderer=" << glGetString(GL_RENDERER) << '\n';
        if (SDL_GL_SetSwapInterval(1) != 0)
            std::cout << "Swap interval unavailable: " << SDL_GetError() << '\n';
    }
};
struct Renderer {
    GLuint program = 0, buffer = 0, texture = 0;
    ~Renderer() {
        if (texture) glDeleteTextures(1, &texture);
        if (buffer) glDeleteBuffers(1, &buffer);
        if (program) glDeleteProgram(program);
    }
    void init(const ag::Image& image) {
        GLint max_texture = 0; glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_texture);
        std::cout << "GL_MAX_TEXTURE_SIZE=" << max_texture << " image=" << image.width << 'x' << image.height << '\n';
        if (image.width > max_texture || image.height > max_texture) throw std::runtime_error("Image exceeds GL_MAX_TEXTURE_SIZE");
        const GLuint vertex = shader(GL_VERTEX_SHADER,
            "attribute vec2 position; attribute vec2 uv; varying vec2 texcoord;"
            "void main(){gl_Position=vec4(position,0.0,1.0); texcoord=uv;}");
        GLuint fragment = 0;
        try {
            fragment = shader(GL_FRAGMENT_SHADER,
                "precision mediump float; varying vec2 texcoord; uniform sampler2D image;"
                "void main(){gl_FragColor=texture2D(image,texcoord);}");
        } catch (...) { glDeleteShader(vertex); throw; }
        program = glCreateProgram(); glAttachShader(program, vertex); glAttachShader(program, fragment);
        glBindAttribLocation(program, 0, "position"); glBindAttribLocation(program, 1, "uv");
        glLinkProgram(program); glDeleteShader(vertex); glDeleteShader(fragment);
        GLint ok = 0; glGetProgramiv(program, GL_LINK_STATUS, &ok);
        if (!ok) {
            char log[4096]{}; glGetProgramInfoLog(program, sizeof(log), nullptr, log);
            throw std::runtime_error(std::string("Program link: ") + log);
        }
        // Decoded rows are top-down; map the top vertices to v=0.
        const GLfloat vertices[] = {-1,1,0,0, -1,-1,0,1, 1,1,1,0, 1,-1,1,1};
        glGenBuffers(1, &buffer); glBindBuffer(GL_ARRAY_BUFFER, buffer);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glGenTextures(1, &texture); glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, texture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.width, image.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image.rgba.data());
        glUseProgram(program); glUniform1i(glGetUniformLocation(program, "image"), 0);
        glEnableVertexAttribArray(0); glEnableVertexAttribArray(1);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), nullptr);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), reinterpret_cast<void*>(2 * sizeof(GLfloat)));
        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDisable(GL_DITHER);
        gl_check("Renderer initialization");
    }
    void draw(int dw, int dh, const ag::Viewport& vp) {
        glViewport(0, 0, dw, dh); glClearColor(0, 0, 0, 1); glClear(GL_COLOR_BUFFER_BIT);
        glViewport(vp.x, dh - vp.y - vp.height, vp.width, vp.height);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); gl_check("Draw");
    }
};
void verify_frame(const ag::Image& image, const ag::Viewport& vp, int dw, int dh, int ww, int wh) {
    for (double fraction : {0.2, 0.5, 0.8}) {
        const int x = vp.x + static_cast<int>(vp.width * fraction);
        const int y = vp.y + static_cast<int>(vp.height * fraction);
        std::uint8_t pixel[4]{};
        glReadPixels(x, dh - 1 - y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
        const int sx = std::min(image.width - 1, static_cast<int>((x - vp.x + 0.5) * image.width / vp.width));
        const int sy = std::min(image.height - 1, static_cast<int>((y - vp.y + 0.5) * image.height / vp.height));
        const auto offset = (static_cast<std::size_t>(sy) * image.width + sx) * 4;
        for (int c = 0; c < 3; ++c) {
            const int expected = (image.rgba[offset + c] * image.rgba[offset + 3] + 127) / 255;
            if (std::abs(static_cast<int>(pixel[c]) - expected) > 4)
                throw std::runtime_error("Smoke framebuffer sample differs: drawable=" + std::to_string(dw) + "x" + std::to_string(dh) +
                    " source=" + std::to_string(sx) + "," + std::to_string(sy) + " channel=" + std::to_string(c) +
                    " actual=" + std::to_string(pixel[c]) + " expected=" + std::to_string(expected));
        }
    }
    if (vp.x > 0 || vp.y > 0) {
        std::uint8_t pixel[4]{}; glReadPixels(0, dh - 1, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
        if (pixel[0] || pixel[1] || pixel[2]) throw std::runtime_error("Smoke letterbox is not black");
    }
    const auto point = vp.mouse((vp.x + vp.width / 2.0) * ww / dw,
                                (vp.y + vp.height / 2.0) * wh / dh, ww, wh, dw, dh);
    if (!point.inside || std::abs(point.x - 400) > 0.01 || std::abs(point.y - 300) > 0.01)
        throw std::runtime_error("Smoke logical input center failed");
    gl_check("Smoke readback");
}
}
int main(int argc, char** argv) {
    try {
        std::vector<std::string> args(argv + 1, argv + argc);
        const auto options = ag::parse_options(args, std::getenv("ALEXGORDON_ASSET_ROOT"));
        if (options.help) {
            std::cout << "Usage: alexgordon_viewer [--asset-root GAME_ROOT] [--image data/path.jpg] "
                         "[--mask data/_path.tga] [--resource-image KEY] [--smoke-test]\n"; return 0;
        }
        for (const char* name : {"DISPLAY", "WAYLAND_DISPLAY", "XDG_RUNTIME_DIR", "SDL_VIDEODRIVER"})
            std::cout << name << '=' << (std::getenv(name) ? std::getenv(name) : "<unset>") << '\n';
        std::cout << "SDL=" << SDL_MAJOR_VERSION << '.' << SDL_MINOR_VERSION << '.' << SDL_PATCHLEVEL
                  << " SDL_image=" << static_cast<int>(IMG_Linked_Version()->major) << '.' << static_cast<int>(IMG_Linked_Version()->minor)
                  << '.' << static_cast<int>(IMG_Linked_Version()->patch) << '\n';
        const ag::AssetSource source(options.root);
        // Image decoding does not need an initialized video subsystem.
        ag::Image image;
        if (options.resource_image.empty()) image = ag::load_image(source, options.image, options.mask);
        else {
            const auto database = ag::read_dtm(source.read("data/Resources.dtm"));
            ag::ResourceStore resources(source, database);
            const auto paths = resources.image_paths(options.resource_image);
            std::cout << "Resource=" << options.resource_image << " base=" << paths.base << " mask=" << paths.mask << '\n';
            image = *resources.image(options.resource_image);
        }
        Platform platform; platform.init();
        Renderer renderer; renderer.init(image);
        bool running = true;
        int frame = 0;
        constexpr int sizes[][2] = {{800,600}, {1200,600}, {600,900}, {1024,768}};
        const Uint64 deadline = SDL_GetTicks64() + 10000;
        while (running) {
            if (options.smoke && SDL_GetTicks64() > deadline) throw std::runtime_error("Smoke deadline exceeded");
            if (options.smoke && frame % 12 == 0)
                SDL_SetWindowSize(platform.window, sizes[frame / 12][0], sizes[frame / 12][1]);
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_QUIT || (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) running = false;
                if (event.type == SDL_MOUSEBUTTONDOWN) {
                    int ww, wh, dw, dh; SDL_GetWindowSize(platform.window, &ww, &wh);
                    SDL_GL_GetDrawableSize(platform.window, &dw, &dh);
                    const auto p = ag::Viewport::fit(dw, dh).mouse(event.button.x, event.button.y, ww, wh, dw, dh);
                    std::cout << "mouse logical=(" << p.x << ',' << p.y << ") inside=" << p.inside << '\n';
                }
            }
            if (!running) {
                if (options.smoke) throw std::runtime_error("Smoke interrupted before completion");
                break;
            }
            int ww, wh, dw, dh; SDL_GetWindowSize(platform.window, &ww, &wh);
            SDL_GL_GetDrawableSize(platform.window, &dw, &dh);
            if ((SDL_GetWindowFlags(platform.window) & SDL_WINDOW_MINIMIZED) || dw <= 0 || dh <= 0) {
                SDL_Delay(16); continue;
            }
            const auto vp = ag::Viewport::fit(dw, dh);
            renderer.draw(dw, dh, vp);
            if (options.smoke && frame % 12 == 11) {
                if (ww != sizes[frame / 12][0] || wh != sizes[frame / 12][1])
                    throw std::runtime_error("Smoke requested resize was not applied");
                verify_frame(image, vp, dw, dh, ww, wh);
                std::cout << "smoke window=" << ww << 'x' << wh << " drawable=" << dw << 'x' << dh
                          << " viewport=" << vp.x << ',' << vp.y << ',' << vp.width << ',' << vp.height << " PASS\n";
            }
            SDL_GL_SwapWindow(platform.window); SDL_Delay(16);
            if (options.smoke && ++frame == 48) running = false;
        }
        if (options.smoke) std::cout << "Graphical smoke PASS; clean exit\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Viewer failure: " << error.what() << '\n'; return 1;
    }
}
