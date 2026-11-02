#include "alexgordon/viewer.hpp"
#include <SDL.h>
#include <SDL_image.h>
#include <cmath>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <stdexcept>

namespace fs = std::filesystem;
namespace {
int assertions = 0;
void check(bool condition, const std::string& message) {
    ++assertions;
    if (!condition) throw std::runtime_error(message);
}
template<class F> void rejects(F operation, const std::string& diagnostic) {
    try { operation(); }
    catch (const std::exception& e) {
        check(std::string(e.what()).find(diagnostic) != std::string::npos,
              "Wrong error, expected '" + diagnostic + "': " + e.what());
        return;
    }
    throw std::runtime_error("Expected rejection: " + diagnostic);
}
void near(double got, double expected) { check(std::abs(got - expected) < 1e-8, "Coordinate differs"); }
std::vector<std::uint8_t> bytes(const fs::path& file) {
    std::ifstream input(file, std::ios::binary);
    if (!input) throw std::runtime_error("Cannot open test fixture: " + file.string());
    return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
}
void write(const fs::path& file, const std::vector<std::uint8_t>& data) {
    fs::create_directories(file.parent_path());
    std::ofstream output(file, std::ios::binary);
    output.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
    if (!output) throw std::runtime_error("Cannot write synthetic fixture");
}
void viewport_tests() {
    for (const auto& size : std::vector<std::pair<int,int>>{{800,600},{1200,600},{600,900},{1000,1000},{1,1},{853,641}}) {
        const auto v = ag::Viewport::fit(size.first, size.second);
        check(v.width > 0 && v.height > 0, "Positive viewport");
        check(v.x >= 0 && v.y >= 0 && v.x + v.width <= size.first && v.y + v.height <= size.second, "Viewport contained");
        for (int dpi : {1,2,3}) {
            const int dw = size.first, dh = size.second;
            // Window and drawable need not have the same scale in each axis.
            const int ww = dw * dpi, wh = dh * 2;
            const auto center = v.mouse((v.x + v.width / 2.0) * ww / dw,
                                         (v.y + v.height / 2.0) * wh / dh, ww, wh, dw, dh);
            near(center.x, 400); near(center.y, 300); check(center.inside, "Center inside");
            const auto top = v.mouse(v.x * static_cast<double>(ww) / dw, v.y * static_cast<double>(wh) / dh, ww, wh, dw, dh);
            near(top.x, 0); near(top.y, 0); check(top.inside, "Top left inside");
            const auto bottom = v.mouse((v.x + v.width) * static_cast<double>(ww) / dw,
                                        (v.y + v.height) * static_cast<double>(wh) / dh, ww, wh, dw, dh);
            near(bottom.x, 800); near(bottom.y, 600); check(!bottom.inside, "Bottom right exclusive");
        }
        if (v.x > 0 || v.y > 0) check(!v.mouse(0,0,size.first,size.second,size.first,size.second).inside, "Bars outside");
    }
    const auto wide = ag::Viewport::fit(1200,600);
    check(wide.x == 200 && wide.y == 0 && wide.width == 800 && wide.height == 600, "Wide letterbox");
    const auto tall = ag::Viewport::fit(600,900);
    check(tall.x == 0 && tall.y == 225 && tall.width == 600 && tall.height == 450, "Tall letterbox");
    const auto highdpi = ag::Viewport::fit(1600,1200).mouse(400,300,800,600,1600,1200);
    near(highdpi.x,400); near(highdpi.y,300); check(highdpi.inside,"High DPI center");
    check(ag::Viewport::fit(0,600).width == 0, "Minimized viewport");
    check(!wide.mouse(1,1,0,600,1200,600).inside, "Zero window");
    check(!ag::Viewport::fit(0,0).mouse(1,1,800,600,0,0).inside, "Zero drawable");
}
void configuration_tests() {
    check(ag::parse_options({}, "/env").root == "/env", "Environment root");
    const auto o = ag::parse_options({"--asset-root","/explicit","--image","data/a.jpg","--mask","data/_a.tga","--smoke-test"}, "/env");
    check(o.root == "/explicit" && o.image == "data/a.jpg" && o.mask == "data/_a.tga" && o.smoke, "CLI precedence/options");
    check(ag::parse_options({"--help"}, nullptr).help, "Help without root");
    rejects([]{ ag::parse_options({}, nullptr); }, "Set --asset-root");
    rejects([]{ ag::parse_options({"--asset-root"}, nullptr); }, "Missing value");
    rejects([]{ ag::parse_options({"--image","--smoke-test"}, "/env"); }, "Missing value");
    rejects([]{ ag::parse_options({"--bogus"}, "/env"); }, "Unknown option");
}
void image_tests(const fs::path& root) {
    // Self-authored top-left TGA, distinct RGB/alpha in every pixel.
    std::vector<std::uint8_t> tga(18,0);
    tga[2]=2; tga[12]=2; tga[14]=2; tga[16]=32; tga[17]=0x28;
    const std::vector<std::uint8_t> bgra = {3,2,1,4, 30,20,10,40, 60,50,40,70, 90,80,70,100};
    tga.insert(tga.end(),bgra.begin(),bgra.end());
    write(root / "data/Mixed.TGA",tga);
    const std::vector<std::uint8_t> expected = {1,2,3,4, 10,20,30,40, 40,50,60,70, 70,80,90,100};
    auto decoded = ag::decode(tga,"synthetic.tga");
    check(decoded.width == 2 && decoded.height == 2 && decoded.rgba == expected, "TGA channel order, row order and alpha");
    // Self-authored single-image 1x1 GIF, palette entry zero is (210,30,70).
    const std::vector<std::uint8_t> gif = {
        'G','I','F','8','9','a',1,0,1,0,0x80,0,0,210,30,70,0,0,0,
        0x2c,0,0,0,0,1,0,1,0,0,2,2,0x44,0x01,0,0x3b};
    write(root / "data/tiny.gif",gif);
    const auto g = ag::decode(gif,"tiny.GIF");
    check(g.width == 1 && g.height == 1 && g.rgba == std::vector<std::uint8_t>({210,30,70,255}), "GIF palette conversion");
    SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormat(0,8,8,32,SDL_PIXELFORMAT_RGBA32);
    if (!surface) throw std::runtime_error(SDL_GetError());
    SDL_FillRect(surface,nullptr,SDL_MapRGBA(surface->format,210,30,70,255));
    const int saved = IMG_SaveJPG(surface,(root / "data/test.jpg").c_str(),100);
    SDL_FreeSurface(surface);
    check(saved == 0,"Synthetic JPEG encoding");
    const auto jpeg = bytes(root / "data/test.jpg");
    const auto j = ag::decode(jpeg,"test.jpg");
    check(j.width == 8 && j.height == 8,"JPEG dimensions");
    for (std::size_t i=0; i<j.rgba.size(); i+=4)
        check(std::abs(j.rgba[i]-210)<=3 && std::abs(j.rgba[i+1]-30)<=3 && std::abs(j.rgba[i+2]-70)<=3 && j.rgba[i+3]==255,"JPEG RGB tolerance");
    for (const auto& fixture : std::vector<std::pair<std::string,std::vector<std::uint8_t>>>{{"a.tga",tga},{"a.gif",gif},{"a.jpg",jpeg}}) {
        for (std::size_t length : {0u,1u,5u,10u}) {
            const std::vector<std::uint8_t> truncated(fixture.second.begin(),fixture.second.begin()+length);
            rejects([&]{ ag::decode(truncated,fixture.first); }, length ? "Decode" : "byte count");
        }
        rejects([&]{ ag::decode(std::vector<std::uint8_t>(24,0),fixture.first); }, "Decode");
    }
    ag::Image mask{2,2,{255,99,0,11, 2,3,64,22, 4,5,128,33, 6,7,255,44}};
    ag::compose_mask(decoded,mask);
    auto composed = expected;
    composed[3]=0; composed[7]=64; composed[11]=128; composed[15]=255;
    check(decoded.rgba==composed,"Blue replaces alpha, preserves RGB (not red, alpha or luminance)");
    rejects([&]{ ag::compose_mask(decoded,g); },"dimensions differ");
    rejects([&]{ ag::compose_mask(decoded,ag::Image{}); },"Invalid RGBA");
    const ag::AssetSource source(root);
    check(source.resolve("DATA\\mixed.tga")==fs::canonical(root / "data/Mixed.TGA"),"Case/slash resolution");
    check(source.read("./data/Mixed.TGA")==tga,"Read original bytes");
    check(ag::load_image(source,"data/Mixed.TGA").rgba==expected,"Explicit image loading");
    check(ag::load_image(source,"data/Mixed.TGA","data/Mixed.TGA").rgba[3]==3,"Explicit mask path loading");
    rejects([&]{ ag::load_image(source,"data/Mixed.TGA","data/tiny.gif"); },"dimensions differ");
    rejects([&]{ source.resolve("data/missing.jpg"); },"Missing asset: data/missing.jpg");
    rejects([&]{ source.resolve("profile.dat"); },"Missing asset");
    rejects([&]{ source.resolve("../data/Mixed.TGA"); },"cannot contain");
    rejects([&]{ source.resolve("/data/Mixed.TGA"); },"relative");
    rejects([&]{ source.resolve("C:\\data\\Mixed.TGA"); },"relative");
    write(root / "data/empty.jpg",{});
    rejects([&]{ ag::AssetSource(root).read("data/empty.jpg"); },"size out of bounds");
    write(root / "data/mIXED.tga",tga);
    rejects([&]{ ag::AssetSource(root).resolve("data/mixed.tga"); },"Ambiguous asset: data/mixed.tga");
    fs::create_directories(root / "nodata");
    rejects([&]{ ag::AssetSource invalid(root / "nodata"); },"must contain data/");
    write(root / "outside.tga",tga);
    fs::create_symlink(root / "outside.tga",root / "data/escape.tga");
    rejects([&]{ ag::AssetSource escaped(root); },"symlink escapes");
}
void corpus(const fs::path& root) {
    const ag::AssetSource source(root);
    const auto all = source.paths();
    const std::set<std::string> names(all.begin(),all.end());
    std::map<std::string,int> codecs, pair_types;
    int pairs=0;
    for (const auto& name : all) {
        const fs::path path(name);
        const auto ext=path.extension().string();
        if (ext!=".jpg" && ext!=".tga" && ext!=".gif") continue;
        const auto image=ag::load_image(source,name);
        check(image.width>0 && image.height>0 && image.rgba.size()==static_cast<std::size_t>(image.width)*image.height*4,"Corpus decode "+name);
        ++codecs[ext];
        if (name=="data/images/menu/loading_back.jpg") check(image.width==800 && image.height==600,"Loading background dimensions");
        const auto stem=path.stem().string();
        if (stem.empty() || stem[0]!='_') continue;
        for (const char* base_ext : {".jpg",".tga",".gif"}) {
            const auto base=(path.parent_path() / (stem.substr(1)+base_ext)).generic_string();
            if (!names.count(base)) continue;
            auto composed=ag::load_image(source,base);
            const auto rgb=composed.rgba;
            ag::compose_mask(composed,image);
            bool equal=true;
            for (std::size_t i=0;i<rgb.size();i+=4)
                if (composed.rgba[i]!=rgb[i] || composed.rgba[i+1]!=rgb[i+1] || composed.rgba[i+2]!=rgb[i+2] || composed.rgba[i+3]!=image.rgba[i+2]) { equal=false; break; }
            check(equal,"Corpus mask bytes "+name);
            ++pairs; ++pair_types[ext+" over "+base_ext];
            break;
        }
    }
    check(codecs.size()==3,"All required corpus codecs");
    check(pair_types.size()==5,"All five documented mask/base codec combinations");
    check(pairs==907,"Saved corpus census of 907 mask/base pairs");
    std::cout << "external indexed=" << all.size() << " pairs=" << pairs << '\n';
    for (const auto& c : codecs) std::cout << "decoded " << c.first << '=' << c.second << '\n';
    for (const auto& c : pair_types) std::cout << "masks " << c.first << '=' << c.second << '\n';
}
}
int main(int argc,char** argv) {
    try {
        if ((IMG_Init(IMG_INIT_JPG)&IMG_INIT_JPG)==0) throw std::runtime_error(IMG_GetError());
        if (argc==3 && std::string(argv[1])=="--corpus") corpus(argv[2]);
        else {
            viewport_tests(); configuration_tests();
            // Unique synthetic directory under the test working directory (normally port/build).
            const auto root=fs::absolute(fs::path("test-output") / ("synthetic-"+std::to_string(SDL_GetPerformanceCounter())));
            image_tests(root);
        }
        IMG_Quit();
        std::cout << "PASS " << assertions << " checks\n"; return 0;
    } catch (const std::exception& error) {
        IMG_Quit(); std::cerr << "FAIL: " << error.what() << '\n'; return 1;
    }
}
