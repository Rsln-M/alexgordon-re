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
        std::size_t flag=0,folder_id=0;
        if(!parent) {
            if(n+1>=objects.scene.instances.size()||objects.scene.instances[n+1].type!=1106||
               objects.links[n+1].parent||std::find(used.begin(),used.end(),n+1)!=used.end())
                throw std::runtime_error("Entrance requires an authored root folder");
            flag=n+1;validate(objects,flag);
        } else {
            if(*parent>=objects.scene.instances.size()||objects.scene.instances[*parent].type!=100||
               !objects.scene.instances[*parent].decoded)
                throw std::runtime_error("Entrance requires an authored root folder");
            folder_id=*parent;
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
            flag=flags.front();validate(objects,flag);
            if(children.size()!=2||children[0]!=n||children[1]!=flag||objects.scene.instances[*parent].geometry_present||objects.links[*parent].layer)
                throw std::runtime_error("Unsupported entrance folder order/placement/members");
            if(objects.links[flag].parent!=parent||std::find(used.begin(),used.end(),flag)!=used.end())
                throw std::runtime_error("Entrance flag has inconsistent/shared folder link");
            if(i.header->parent_ref!=*parent+1||objects.scene.instances[flag].header->parent_ref!=*parent+1)
                throw std::runtime_error("Entrance serialized parent mismatch");
        }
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
        out.push_back({n,flag,folder_id,*objects.links[n].layer,*objects.links[flag].layer,i.geometry,f.geometry,door,stick,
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
    for(unsigned n=0;n<rocks.size();++n)rocks[n]=load_map_image(assets,"data/fx/rocks"+std::to_string(n+1)+".gif").image;
    dust=load_map_image(assets,"data/fx/bomb_dust.gif").image;
    spark=load_map_image(assets,"data/fx/dark_bomb_spark.gif").image;
    ray=load_map_image(assets,"data/fx/ray.gif").image;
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
EntrancePresentation::EntrancePresentation() {reset();}
unsigned EntrancePresentation::random() {rng_=rng_*0x343fdU+0x269ec3U;return (rng_>>16)&0x7fffU;}
float EntrancePresentation::fraction() {return static_cast<float>(random()%10000)/10000.f;}
CollisionVec EntrancePresentation::radial(float radius) {
    // 0x432890 mode5 normalizes a random square sample, then selects radius.
    CollisionVec v{fraction()-.5f,fraction()-.5f};const float length=std::hypot(v.x,v.y);
    if(length>.001f){v.x/=length;v.y/=length;}
    const float scale=radius*fraction();return {v.x*scale,v.y*scale};
}
void EntrancePresentation::reset() {
    particles_.clear();rng_=1;
    // 0x470410 uses SIGNED high16, unlike the masked column-selector RNG.
    // Normalized geometry preserves shared edges and original ±.3-cell jitter.
    for(unsigned y=0;y<=32;++y)for(unsigned x=0;x<=32;++x) {
        const auto jitter=[&] {
            rng_=rng_*0x343fdU+0x269ec3U;
            const unsigned high=rng_>>16;
            const int signed_high=high<32768?static_cast<int>(high):static_cast<int>(high)-65536;
            return static_cast<float>(signed_high)*(1.f/32)*.30000001192092896f/32768.f;
        };
        vertices_[y*33+x]={std::clamp(x/32.f+jitter(),0.f,1.f),std::clamp(y/32.f+jitter(),0.f,1.f)};
    }
}
void EntrancePresentation::tick(const EntranceState& s,const std::array<float,7>& g) {
    // 0x460fe0 advances the local system before detachment. 0x431f50 advances
    // age/position, then adds gravity; death is strict elapsed>lifetime.
    for(auto& p:particles_) {
        p.age_ms+=10;p.x+=p.vx;p.y+=p.vy;
        if(p.kind==1||p.kind==2)p.vy+=.1f;
    }
    particles_.erase(std::remove_if(particles_.begin(),particles_.end(),[](const auto& p){return p.age_ms>p.lifetime_ms;}),particles_.end());
    if(s.phase!=EntrancePhase::Destroying)return;
    for(unsigned cell=0;cell<1024;++cell)if(!s.present[cell]&&s.lifetime[cell]==24) {
        const float x=g[0]+g[2]+g[4]*(cell%32)/32.f,y=g[1]+g[3]+g[5]*(cell/32)/32.f;
        // 0x460b70: four one-shot emitters, one particle each. Mesh selection
        // and these visual random draws deliberately use separate streams.
        for(unsigned kind=0;kind<4;++kind) {
            if(particles_.size()>=1600)throw std::runtime_error("Entrance presentation capacity exceeded");
            EntranceParticle p;p.kind=kind;p.x=x;p.y=y;
            p.image=kind==0?random()%5:0;
            p.lifetime_ms=(kind==0?700U:250U)+random()%(kind==3?250U:500U);
            p.rotation=fraction()*6.2831854820251465f;
            if(kind<3) {
                const auto velocity=radial(kind==0?.5f:16.f);
                p.vx=(cell%32<16?-2.f:2.f)+velocity.x;
                p.vy=(kind==0?-7.f:0.f)+velocity.y;
            }
            if(kind) {const auto position=radial(16.f);p.x+=position.x;p.y+=position.y;}
            particles_.push_back(p);
        }
    }
}
std::vector<DrawQuad> EntrancePresentation::mesh(const std::shared_ptr<const Image>& image,
    const std::array<float,7>& g,const EntranceState& s,const Camera& camera) const {
    std::vector<DrawQuad> out;if(s.phase!=EntrancePhase::Destroying)return out;
    if(!image||image->width<=0||image->height<=0)throw std::runtime_error("Invalid entrance mesh image");
    for(unsigned cell=0;cell<1024;++cell)if(s.present[cell]||s.lifetime[cell]) {
        const unsigned top=(cell/32)*33+cell%32;
        const std::array<unsigned,4> indices{top,top+1,top+34,top+33};
        DrawQuad q;q.image=image;
        for(unsigned n=0;n<4;++n) {
            const auto v=vertices_[indices[n]];
            const auto p=camera.world_to_screen(g[0]+g[2]+v.x*g[4],g[1]+g[3]+v.y*g[5]);
            q.vertices[n]={static_cast<float>(p.x),static_cast<float>(p.y),v.x,v.y};
            q.vertices[n].color[3]=s.present[cell]?255:static_cast<std::uint8_t>(s.lifetime[cell]*255/25);
        }
        out.push_back(std::move(q));
    }
    return out;
}
std::vector<DrawQuad> EntrancePresentation::particles(const EntranceDefinitions& definitions,const Camera& camera) const {
    std::vector<DrawQuad> out;
    // The recovered 0x431710 keyframes are retained; linear normalized phase
    // is provisional until opaque CRT-backed 0x42bc60 is identified. No library
    // implementation is reconstructed. Exact RNG samples/pool sharing remain
    // portable policies (see recon/b6c_exit_results.md).
    const auto curve=[](float t,float knee,float a,float b,float c) {
        return t<=knee?a+(b-a)*(t/knee):b+(c-b)*((t-knee)/(1-knee));
    };
    for(const auto& p:particles_) {
        const float t=std::min(1.f,static_cast<float>(p.age_ms)/p.lifetime_ms);
        const float knee=p.kind==0?.95f:p.kind==3?.2f:.3f;
        const float scale=p.kind==0?curve(t,knee,.5f,.5f,0):p.kind==1?curve(t,knee,.5f,.45000001788139343f,1.5f):
            p.kind==2?curve(t,knee,.5f,.3f,1):curve(t,knee,0,.6f,3);
        if(scale<=0)continue;
        const float alpha=p.kind==0?curve(t,knee,255,255,0):p.kind==1?curve(t,knee,0,64,0):
            p.kind==2?curve(t,knee,0,255,0):curve(t,knee,255,200,0);
        const float angle=p.rotation+(p.kind==0?curve(t,knee,0,(p.image%2?-1.f:1.f)*5.9690260887146f,(p.image%2?-1.f:1.f)*6.2831854820251465f):
            p.kind==1?curve(t,knee,0,.94247788190841675f,3.1415927410125732f):0);
        DrawQuad q;q.image=p.kind==0?definitions.rocks[p.image]:p.kind==1?definitions.dust:p.kind==2?definitions.spark:definitions.ray;
        if(!q.image)throw std::runtime_error("Missing entrance effect image");
        q.additive=p.kind==3;
        const float co=std::cos(angle),si=std::sin(angle);
        const std::array<std::array<float,2>,4> uv{{{0,0},{1,0},{1,1},{0,1}}};
        for(unsigned n=0;n<4;++n) {
            const float x=(uv[n][0]-.5f)*q.image->width*scale,y=(uv[n][1]-.5f)*q.image->height*scale;
            const auto screen=camera.world_to_screen(p.x+x*co+y*si,p.y-x*si+y*co);
            auto& v=q.vertices[n];v={static_cast<float>(screen.x),static_cast<float>(screen.y),uv[n][0],uv[n][1]};
            v.color=p.kind==0?std::array<std::uint8_t,4>{255,255,255,0}:p.kind==3?std::array<std::uint8_t,4>{100,100,255,0}:std::array<std::uint8_t,4>{200,180,100,0};
            v.color[3]=static_cast<std::uint8_t>(std::clamp(std::lround(alpha),0L,255L));
        }
        out.push_back(std::move(q));
    }
    return out;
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
