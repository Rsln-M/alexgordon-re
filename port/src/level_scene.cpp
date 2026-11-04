#include "alexgordon/level_scene.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <sstream>
#include <stdexcept>

namespace ag {
namespace {
std::string key(std::string path) {
    for(auto& c:path) {if(c=='\\')c='/';else if(c>='A'&&c<='Z')c=static_cast<char>(c-'A'+'a');}
    return path;
}
std::uint16_t flags(const ScenePrototype& p) {
    // Fresh Ghidra 0x40cc00 dispatch and jump tables, recon/b3_map_evidence.md.
    const std::map<std::uint16_t,std::uint16_t> masks{
        {1,4},{2,2},{3,8},{4,1},{5,0x10},{6,0x20},{7,0x40},{8,0x80},{9,0x100},
        {71,0x200},{73,0x400},{74,0x800},{76,0x1000},{77,0x2000},{78,0x4000},{98,0x8000}};
    std::uint16_t out=0;
    for(const auto& t:p.tags) {
        const auto m=masks.find(t.id);if(m==masks.end())continue;
        if(t.encoding!=6)throw std::runtime_error("Unexpected encoding for prototype flag " + std::to_string(t.id));
        if(t.unsigned_value())out=static_cast<std::uint16_t>(out|m->second);
        else out=static_cast<std::uint16_t>(out&~m->second);
    }
    return out;
}
std::string safe(std::string text) {
    for(auto& c:text)if(c=='\n'||c=='\r'||c=='\t')c=' ';
    return text;
}
bool exists(const AssetSource& source,const std::string& path) {
    try{source.resolve(path);return true;}
    catch(const std::exception& e){if(std::string(e.what()).rfind("Missing asset: ",0)==0)return false;throw;}
}
std::shared_ptr<const Image> probe_image(const AssetSource& source,const std::string& requested,
                                       std::string& selected,std::vector<std::string>& diagnostics) {
    // Validate before normalization/probing can conceal an unsafe or ambiguous path.
    exists(source,requested);
    const auto path=key(requested);const auto p=std::filesystem::path(path);const auto ext=p.extension().string();
    if(!ext.empty()&&ext!=".tga"&&ext!=".jpg"&&ext!=".jpeg"&&ext!=".gif")
        throw std::runtime_error("Unsupported map image extension: "+path);
    auto stem=p;stem.replace_extension();
    std::vector<std::string> extensions{".tga",".jpg"};
    if(ext.empty()||ext==".gif")extensions.push_back(".gif");
    for(const auto& suffix:extensions) {
        const auto candidate=stem.generic_string()+suffix;
        if(!exists(source,candidate))continue;
        try{
            auto image=std::make_shared<const Image>(decode(source.read(candidate),candidate));
            selected=candidate;return image;
        }catch(const std::exception& e){diagnostics.push_back(candidate+": "+e.what());}
    }
    return nullptr;
}
}
MapImage load_map_image(const AssetSource& source,const std::string& requested_path) {
    // Fresh Ghidra 0x5892b0, especially 0x589440..0x58950c: TGA then JPEG
    // regardless of input extension; GIF remains conditional on GIF/empty input.
    MapImage result;result.image=probe_image(source,requested_path,result.base_path,result.diagnostics);
    if(!result.image) {
        std::string reason="Missing or undecodable map image: "+requested_path;
        for(const auto& diagnostic:result.diagnostics)reason+="; "+diagnostic;
        throw std::runtime_error(reason);
    }
    const auto original=std::filesystem::path(key(requested_path));
    const auto mask=(original.parent_path()/("_"+original.filename().string())).generic_string();
    auto alpha=probe_image(source,mask,result.mask_path,result.diagnostics);
    if(alpha) {
        auto composed=std::make_shared<Image>(*result.image);compose_mask(*composed,*alpha);result.image=std::move(composed);
    }
    return result;
}
DrawQuad make_static_quad(const StaticSprite& sprite,const Camera& camera) {
    const auto& g=sprite.geometry;
    const double angle=g[6]*3.14159265358979323846/180.0;
    const double cosine=std::cos(angle),sine=std::sin(angle);
    const std::array<std::array<double,2>,4> local{{{g[2],g[3]},{g[2]+g[4],g[3]},
        {g[2]+g[4],g[3]+g[5]},{g[2],g[3]+g[5]}}};
    DrawQuad quad;quad.image=sprite.image;quad.repeat=sprite.repeat;
    double start_u=0,start_v=0,span_u=1,span_v=1;
    if(sprite.repeat) {
        if(!sprite.image || sprite.image->width<=0 || sprite.image->height<=0)
            throw std::runtime_error("Invalid repeated image dimensions");
        auto modulo=[](double n,double divisor){const double remainder=std::fmod(std::round(n),divisor);return remainder<0?remainder+divisor:remainder;};
        start_u=modulo(g[0]+g[2],sprite.image->width)/sprite.image->width;
        start_v=modulo(g[1]+g[3],sprite.image->height)/sprite.image->height;
        span_u=g[4]/sprite.image->width;span_v=g[5]/sprite.image->height;
    }
    for(std::size_t j=0;j<4;++j) {
        const double x=g[0]+local[j][0]*cosine+local[j][1]*sine;
        const double y=g[1]-local[j][0]*sine+local[j][1]*cosine;
        auto& v=quad.vertices[j];
        v.x=static_cast<float>((x-camera.center_x()*sprite.parallax[0])*camera.zoom()+400);
        v.y=static_cast<float>((y-camera.center_y()*sprite.parallax[1])*camera.zoom()+300);
        const bool right=j==1||j==2,bottom=j==2||j==3;
        v.u=static_cast<float>(start_u+(right!=sprite.mirror_x?span_u:0));
        v.v=static_cast<float>(start_v+(bottom!=sprite.mirror_y?span_v:0));
        v.color=sprite.color[j];
    }
    return quad;
}
LevelScene::LevelScene(const AssetSource& assets,const MapFile& map,const SceneData& scene) {
    if(scene.prototypes.size()!=map.prototypes.size() || scene.instances.size()!=map.instances.size() ||
       scene.layers.size()!=map.layers.size())throw std::runtime_error("Scene/map record count mismatch");
    std::map<std::string,std::string> image_errors;
    std::map<std::string,MapImage> images;
    for(std::size_t p=0;p<scene.prototypes.size();++p) {
        const auto& prototype=scene.prototypes[p];const auto k=key(prototype.image_path);
        if(!k.empty())images.emplace(k,MapImage{});
        ledger_.push_back({"prototype",p,prototype.record.offset,"decoded","Tagged metadata retained; image and rendering support evaluated per instance"});
    }
    std::vector<std::optional<std::size_t>> layer_for(scene.instances.size());
    for(std::size_t l=0;l<scene.layers.size();++l)if(scene.layers[l].decoded)
        for(const auto member:scene.layers[l].members) {
            if(member>=layer_for.size())throw std::runtime_error("Invalid scene membership");
            layer_for[member]=l; // 0x408880 assigns the layer pointer; last assignment wins.
        }
    std::vector<std::optional<StaticSprite>> prepared(scene.instances.size());
    for(std::size_t n=0;n<scene.instances.size();++n) {
        const auto& instance=scene.instances[n];std::string reason;
        if(!instance.decoded || instance.type!=200 || !instance.header)reason=instance.reason.empty()?"Unsupported instance body":instance.reason;
        else if(instance.prototype_index>=scene.prototypes.size())throw std::runtime_error("Invalid scene prototype");
        else if(!layer_for[n])reason="No decoded layer membership";
        else if(instance.header->parent_ref)reason="Parent/folder transform unsupported";
        else {
            const auto& prototype=scene.prototypes[instance.prototype_index];const auto f=flags(prototype);
            if(prototype.image_path.empty())reason="No prototype image path";
            else if(f&4)reason="Prototype flag 0x4 suppresses image loading";
            else if(f&0x10)reason="Additive blending unsupported";
            else if((f&0x200) && instance.geometry[6]!=0)reason="Rotated world texture wrapping unsupported";
            else if(const auto* t=scene_tag(prototype.tags,13);t && !t->string_value().empty())reason="Secondary prototype image unsupported";
            else if(instance.geometry[4]<=0 || instance.geometry[5]<=0)reason="Nonpositive static rectangle extent";
            else {
                const auto k=key(prototype.image_path);
                if(!images[k].image && !image_errors.count(k)) {
                    try{images[k]=load_map_image(assets,prototype.image_path);}catch(const std::exception& e){image_errors[k]=e.what();}
                }
                if(image_errors.count(k))reason="Image load failed: " + image_errors[k];
                else {
                    StaticSprite sprite;sprite.image=images[k].image;sprite.geometry=instance.geometry;
                    sprite.parallax=scene.layers[*layer_for[n]].parallax;sprite.color=instance.header->color;
                    sprite.mirror_x=(f&0x80)!=0;sprite.mirror_y=(f&0x100)!=0;
                    sprite.repeat=(f&0x200)!=0;
                    // 0x408560: per-vertex alpha multiplier, integer product >>8.
                    for(std::size_t j=0;j<4;++j) {
                        std::uint32_t alpha=255;
                        if(const auto* t=scene_tag(prototype.tags,static_cast<std::uint16_t>(18+j))) {
                            if(t->encoding!=6)throw std::runtime_error("Unexpected alpha encoding");
                            alpha=t->unsigned_value();
                        }
                        sprite.color[j][3]=static_cast<std::uint8_t>((sprite.color[j][3]*alpha)>>8);
                    }
                    prepared[n]=std::move(sprite);
                    reason="Static draw candidate; original grid batching and sampling remain provisional; source="+images[k].base_path;
                    if(std::any_of(instance.header->secondary_color.begin(),instance.header->secondary_color.end(),
                        [](const auto& rgb){return rgb[0]||rgb[1]||rgb[2];}))reason+="; secondary lighting omitted";
                    if(f&0x200)reason+="; wrapping shader approximates original clip/split path";
                    for(const auto& d:images[k].diagnostics)reason+="; decode fallback: "+d;
                }
            }
        }
        ledger_.push_back({"instance",n,instance.record.offset,prepared[n]?"provisional":"skipped",
            reason});
    }
    // 0x409e80 visits file-order layers. Portable grouping approximates 0x40a300:
    // group images by first appearance, then original instance index. Discovery
    // in the original depends on its spatial grid, so this remains provisional.
    for(std::size_t l=0;l<scene.layers.size();++l) {
        const auto& layer=scene.layers[l];
        for(const auto& pair:std::array<std::pair<const char*,MapRecord>,2>{{
            {"layer_metadata",layer.records.metadata},{"layer_data",layer.records.data}}})
            ledger_.push_back({pair.first,l,pair.second.offset,layer.decoded?"decoded":"skipped",layer.reason});
        std::vector<const Image*> group_order;
        for(const auto member:layer.members)if(prepared[member] && layer_for[member]==l) {
            const auto* image=prepared[member]->image.get();
            if(std::find(group_order.begin(),group_order.end(),image)==group_order.end())group_order.push_back(image);
        }
        for(const auto* image:group_order)for(std::size_t n=0;n<prepared.size();++n)
            if(prepared[n] && layer_for[n]==l && prepared[n]->image.get()==image) {
                sprites_.push_back(*prepared[n]);sprite_layers_.push_back(l);
            }
    }
}
std::vector<DrawQuad> LevelScene::quads(const Camera& camera,const DrawQuad* actor,std::size_t actor_layer) const {
    std::vector<DrawQuad> out;bool actor_added=false;
    for(std::size_t i=0;i<sprites_.size();++i) {
        if(actor && !actor_added && sprite_layers_[i]>actor_layer) {
            out.push_back(*actor);actor_added=true;
        }
        const auto& sprite=sprites_[i];
        auto quad=make_static_quad(sprite,camera);
        float left=quad.vertices[0].x,right=left,top=quad.vertices[0].y,bottom=top;
        for(const auto& v:quad.vertices) {left=std::min(left,v.x);right=std::max(right,v.x);top=std::min(top,v.y);bottom=std::max(bottom,v.y);}
        if(right>0 && bottom>0 && left<800 && top<600)out.push_back(std::move(quad));
    }
    if(actor && !actor_added)out.push_back(*actor);
    return out;
}
std::string LevelScene::coverage_dump() const {
    std::ostringstream out;out<<"section\tindex\toffset\tstatus\treason\n";
    for(const auto& e:ledger_)out<<e.section<<'\t'<<e.index<<'\t'<<e.offset<<'\t'<<e.status<<'\t'<<safe(e.reason)<<'\n';
    return out.str();
}
} // namespace ag
