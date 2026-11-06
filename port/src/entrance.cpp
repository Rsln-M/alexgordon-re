#include "alexgordon/entrance.hpp"
#include "alexgordon/level_scene.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace ag {
namespace {
int numeric(const IniFile& ini,const std::string& group,const std::string& key) {
    const auto text=ini.get(group,key);const auto n=ini.integer(group,key);
    if(!text||text->bytes.empty()||!n)throw std::runtime_error("Missing/invalid entrance field: "+group+"/"+key);
    const auto& s=text->bytes;const auto start=s[0]=='-'||s[0]=='+'?1U:0U;
    if(start==s.size()||s.find_first_not_of("0123456789",start)!=std::string::npos||*n < -32768||*n>32767)
        throw std::runtime_error("Invalid entrance integer: "+group+"/"+key);
    return *n;
}
std::shared_ptr<const Image> image(const AssetSource& assets,const IniFile& ini,const std::string& group) {
    const auto path=ini.get(group,"image");
    if(!path||path->bytes.empty())throw std::runtime_error("Missing entrance image: "+group);
    return load_map_image(assets,path->bytes).image;
}
void validate(const ObjectScene& objects,std::size_t n) {
    const auto& i=objects.scene.instances.at(n);const auto& l=objects.links.at(n);
    if(!i.decoded||i.original_index!=n||!i.header||!l.layer||
       objects.scene.layers.at(*l.layer).parallax!=std::array<float,2>{1,1}||
       (i.geometry_present&0x3f)!=0x3f||i.geometry[4]<=0||i.geometry[5]<=0||i.geometry[6]!=0||
       std::any_of(i.geometry.begin(),i.geometry.end(),[](float f){return !std::isfinite(f);}))
        throw std::runtime_error("Unsupported entrance identity/layer/geometry");
}
}
std::vector<EntranceSpawn> decode_entrance_spawns(const ObjectScene& objects) {
    if(objects.links.size()!=objects.scene.instances.size())throw std::runtime_error("Entrance link count mismatch");
    std::vector<EntranceSpawn> out;std::vector<std::size_t> used;
    for(std::size_t n=0;n<objects.scene.instances.size();++n) {
        const auto& i=objects.scene.instances[n];if(i.type!=1105)continue;
        validate(objects,n);const auto parent=objects.links[n].parent;
        if(!parent||*parent>=objects.scene.instances.size()||objects.scene.instances[*parent].type!=100||
           !objects.scene.instances[*parent].decoded||objects.links[*parent].parent)
            throw std::runtime_error("Entrance requires an authored root folder");
        const auto& children=objects.links[*parent].children;
        if(std::count(children.begin(),children.end(),n)!=1)throw std::runtime_error("Entrance folder child mismatch");
        std::vector<std::size_t> flags;
        for(const auto id:children) {
            if(id>=objects.scene.instances.size())throw std::runtime_error("Entrance folder child out of range");
            if(objects.scene.instances[id].type==1106)flags.push_back(id);
        }
        // Original selects first matching child; reject ambiguous authored data
        // as portable policy instead of inventing a proximity/link repair.
        if(flags.size()!=1)throw std::runtime_error("Entrance requires exactly one flag in its folder");
        const auto flag=flags.front();validate(objects,flag);
        if(children.size()!=2||children[0]!=n||children[1]!=flag||objects.scene.instances[*parent].geometry_present||objects.links[*parent].layer)
            throw std::runtime_error("Unsupported entrance folder order/placement/members");
        if(objects.links[flag].parent!=parent||std::find(used.begin(),used.end(),flag)!=used.end())
            throw std::runtime_error("Entrance flag has inconsistent/shared folder link");
        if(i.header->parent_ref!=*parent+1||objects.scene.instances[flag].header->parent_ref!=*parent+1)
            throw std::runtime_error("Entrance serialized parent mismatch");
        used.push_back(flag);const auto& f=objects.scene.instances[flag];
        const auto& door=objects.scene.prototypes.at(i.prototype_index).image_path;
        const auto& stick=objects.scene.prototypes.at(f.prototype_index).image_path;
        if(door.empty()||stick.empty())throw std::runtime_error("Missing entrance/flagstick prototype image");
        const auto& proto=objects.scene.prototypes.at(i.prototype_index);
        const auto flags_value=scene_prototype_flags(proto);
        if((flags_value&0x139f)!=9||(scene_prototype_flags(objects.scene.prototypes.at(f.prototype_index))&0x139f)!=9)
            throw std::runtime_error("Unsupported entrance prototype flags");
        std::array<float,10> offsets{};
        for(std::size_t k=0;k<offsets.size();++k)if(const auto* tag=scene_tag(proto.tags,static_cast<std::uint16_t>(29+k)))
            offsets[k]=tag->float_value();
        // 0x404d00 offsets each polygon vertex from its authored rectangle
        // corner. These tags are NOT absolute contact coordinates.
        const auto& g=i.geometry;const float left=g[2],top=g[3],right=left+g[4],bottom=top+g[5];
        const std::array<CollisionVec,5> points{{{left+offsets[0],top+offsets[1]},
            {left+offsets[2],bottom+offsets[3]},{right+offsets[4],bottom+offsets[5]},
            {right+offsets[6],top+offsets[7]},{right+offsets[8],top+offsets[9]}}};
        float min_x=points[0].x,max_x=min_x,min_y=points[0].y,max_y=min_y;
        for(const auto p:points) {
            if(!std::isfinite(p.x)||!std::isfinite(p.y))throw std::runtime_error("Nonfinite entrance polygon");
            min_x=std::min(min_x,p.x);max_x=std::max(max_x,p.x);min_y=std::min(min_y,p.y);max_y=std::max(max_y,p.y);
        }
        if(min_x>=max_x||min_y>=max_y||points[0].x!=points[1].x||points[1].y!=points[2].y||
           points[2].x!=points[3].x||points[3].y!=points[0].y||points[4].x!=points[3].x||points[4].y!=points[3].y)
            throw std::runtime_error("Unsupported nonrectangular entrance polygon");
        out.push_back({n,flag,*parent,*objects.links[n].layer,*objects.links[flag].layer,i.geometry,f.geometry,door,stick,
            {min_x,min_y,max_x-min_x,max_y-min_y}});
    }
    for(const auto& i:objects.scene.instances)if(i.type==1106&&std::find(used.begin(),used.end(),i.original_index)==used.end())
        throw std::runtime_error("Unlinked entrance flag");
    return out;
}
HeroAnimationClip read_entrance_flag_clip(const IniFile& ini) {
    for(const auto* key:{"frames","time","sprx","spry"})numeric(ini,"flag",key);
    return read_hero_animation_clip(ini,"flag");
}
EntranceDefinitions::EntranceDefinitions(const AssetSource& assets) {
    const auto ini=read_ini(assets.read("data/objects/entrance/entrance.ini"),"entrance.ini");
    flag=read_entrance_flag_clip(ini);flag.image=load_map_image(assets,flag.path).image;
    flag.frame_width();flag.frame_height();
    const auto decoration=[&](const std::string& group){return EntranceDecoration{image(assets,ini,group),numeric(ini,group,"x"),numeric(ini,group,"y")};};
    eye_plate=decoration("eye_plate");crystal=decoration("crystal");gate=decoration("gate");
    eye=image(assets,ini,"eye");eye_radius=numeric(ini,"eye","radius");
    if(eye_radius<0)throw std::runtime_error("Negative entrance eye radius");
    eye_x0=numeric(ini,"eye","x0");eye_y0=numeric(ini,"eye","y0");
    eye_x1=numeric(ini,"eye","x1");eye_y1=numeric(ini,"eye","y1");
}
std::array<bool,1024> entrance_alpha_cells(const Image& image) {
    if(image.width<32||image.height<32||image.rgba.size()!=static_cast<std::size_t>(image.width)*image.height*4)
        throw std::runtime_error("Invalid entrance alpha image/grid dimensions");
    std::array<bool,1024> result{};
    for(int y=0;y<32;++y)for(int x=0;x<32;++x) {
        const int left=image.width*x/32,right=image.width*(x+1)/32;
        const int top=image.height*y/32,bottom=image.height*(y+1)/32;
        std::uint64_t total=0;
        for(int py=top;py<bottom;++py)for(int px=left;px<right;++px)
            total+=image.rgba[(static_cast<std::size_t>(py)*image.width+px)*4+3];
        result[static_cast<std::size_t>(y*32+x)]=total/static_cast<unsigned>((right-left)*(bottom-top))>0;
    }
    return result;
}
void EntranceSimulation::reset(const std::array<bool,1024>& cells) {
    state_={};columns_={};rng_=1;state_.present=cells;
    for(std::size_t i=0;i<cells.size();++i)if(cells[i]){++columns_[i%32];++state_.remaining;}
}
bool EntranceSimulation::contact(std::uint16_t type) {
    if(type!=1001||state_.phase!=EntrancePhase::Idle)return false;
    state_.flag_activated=true;state_.phase=EntrancePhase::RaisingFlag;return true;
}
void EntranceSimulation::tick_entrance() {
    auto& s=state_;
    if(s.phase==EntrancePhase::RaisingFlag) {
        if(s.flag_ms>=1000)s.phase=EntrancePhase::Destroying;
    } else if(s.phase==EntrancePhase::Destroying) {
        for(unsigned n=0;n<5&&s.remaining;++n) {
            const auto count=static_cast<unsigned>(std::count_if(columns_.begin(),columns_.end(),[](unsigned c){return c>0;}));
            rng_=rng_*0x343fdU+0x269ec3U;
            unsigned rank=(((rng_>>16)&0x7fffU)*count)>>15,x=0;
            for(;x<32;++x)if(columns_[x]&&rank--==0)break;
            std::size_t id=x;while(!s.present[id])id+=32;
            s.present[id]=false;s.lifetime[id]=25;--columns_[x];--s.remaining;
        }
        // 0x470770 counts cells active at pass entry, including those expiring
        // during this pass; readiness occurs one pass after the final expiry.
        s.detached=0;
        for(auto& life:s.lifetime)if(life){--life;++s.detached;}
        if(!s.detached)s.phase=EntrancePhase::Open;
    }
}
void EntranceSimulation::tick_flag(HeroAnimationPlayer& player) {
    if(!state_.flag_activated)return;
    player.tick();state_.flag_scale=std::min(state_.flag_ms/500.f,1.f);state_.flag_ms+=10;
}
} // namespace ag
