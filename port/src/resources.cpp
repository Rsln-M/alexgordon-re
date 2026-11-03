#include "alexgordon/resources.hpp"
#include <algorithm>
#include <stdexcept>

namespace ag {
namespace {
std::string normalize(std::string s) {
    std::replace(s.begin(),s.end(),'\\','/');
    for(char& c:s)if(c>='A'&&c<='Z')c=static_cast<char>(c-'A'+'a');
    return std::filesystem::path(s).lexically_normal().generic_string();
}
bool exists(const AssetSource& source,const std::string& path) {
    try {source.resolve(path);return true;}
    catch(const std::exception& e) {
        if(std::string(e.what()).rfind("Missing asset: ",0)==0)return false;
        throw; // In particular, never turn ambiguous or unsafe paths into misses.
    }
}
std::string probe(const AssetSource& source,const std::string& stem) {
    for(const char* ext:{".tga",".jpg",".gif"})if(exists(source,stem+ext))return stem+ext;
    return {};
}
}
ImagePaths ResourceStore::image_paths(const std::string& key) const {
    // Saved phase3_formats §1.4 / F-040, GetImage 0x5892b0. High confidence
    // prefix convention/channel; cross-codec selection here is portable policy.
    auto path=normalize(database_.image(key).path);
    // Validate the requested path before probing/normalization could hide '..'.
    exists(source_,database_.image(key).path);
    const auto ext=std::filesystem::path(path).extension().string();
    ImagePaths out;
    if(ext.empty()) {
        out.base=probe(source_,path);
        if(out.base.empty())throw std::runtime_error("Missing resource image "+key+": "+path);
    } else {
        if(ext!=".tga"&&ext!=".jpg"&&ext!=".jpeg"&&ext!=".gif")
            throw std::runtime_error("Unsupported resource image extension: "+path);
        source_.resolve(path);out.base=path;
    }
    const auto base=std::filesystem::path(out.base);
    const auto stem=(base.parent_path()/("_"+base.stem().string())).generic_string();
    out.mask=probe(source_,stem);
    return out;
}
std::shared_ptr<const Image> ResourceStore::image(const std::string& key) {
    auto it=cache_.find(key);if(it!=cache_.end())return it->second;
    try {
        auto paths=image_paths(key);
        auto image=std::make_shared<const Image>(load_image(source_,paths.base,paths.mask));
        cache_.emplace(key,image);return image;
    } catch(const std::exception& e) {throw std::runtime_error("Resource image "+key+": "+e.what());}
}
} // namespace ag
