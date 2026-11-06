#include "alexgordon/water.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <stdexcept>

namespace ag {
namespace {
constexpr unsigned columns=5;
unsigned rows(WaterKind kind){return kind==WaterKind::Plane?5:2;}
bool visible(const DrawQuad& q) {
    float left=q.vertices[0].x,right=left,top=q.vertices[0].y,bottom=top;
    for(const auto& v:q.vertices) {
        left=std::min(left,v.x);right=std::max(right,v.x);
        top=std::min(top,v.y);bottom=std::max(bottom,v.y);
    }
    return right>0&&bottom>0&&left<800&&top<600;
}
}
std::vector<DrawQuad> water_mesh(const WaterSurface& s,const Camera& camera,std::uint64_t tick) {
    const unsigned height=rows(s.kind),stride=columns+1;
    if(!s.image||s.image->width<=0||s.image->height<=0||s.phases.size()!=stride*(height+1)||
       std::any_of(s.geometry.begin(),s.geometry.end(),[](float f){return !std::isfinite(f);})||
       !std::isfinite(s.parallax[0])||!std::isfinite(s.parallax[1])||!std::isfinite(s.near_parallax_y)||
       s.geometry[4]<=0||s.geometry[5]<=0||s.geometry[6]!=0)
        throw std::runtime_error("Invalid/unsupported water mesh");
    const auto& g=s.geometry;
    const double world_left=g[0]+g[2],world_top=g[1]+g[3];
    const double left=world_left-camera.center_x()*s.parallax[0];
    const double far_y=world_top-camera.center_y()*s.parallax[1];
    // 0x434ec0: plane's near edge uses tag72, not the authored height.
    const double near_y=s.kind==WaterKind::Plane?world_top-camera.center_y()*s.near_parallax_y:far_y+g[5];
    const double top=std::min(far_y,near_y),span=std::abs(near_y-far_y);
    if(span==0)return {};
    double u_origin=0;
    if(s.kind!=WaterKind::Mirror) {
        u_origin=std::fmod(camera.center_x(),s.image->width);
        if(u_origin<0)u_origin+=s.image->width;
        u_origin/=s.image->width;
    }
    std::vector<QuadVertex> vertices(stride*(height+1));
    // Init helpers increment elapsed to10ms without displacement. Later
    // updates add10ms before deformation. Preserve the unsigned32-bit timer
    // wrap used by 0x43631c/0x43680e/0x436b9a.
    const std::uint32_t elapsed=static_cast<std::uint32_t>(tick)*10U+10U;
    for(unsigned y=0;y<=height;++y)for(unsigned x=0;x<=columns;++x) {
        const auto id=y*stride+x;auto& v=vertices[id];
        double px=left+g[4]*static_cast<double>(x)/columns;
        double py=top+span*static_cast<double>(y)/height;
        const bool deform=s.kind==WaterKind::Border||
            (x>0&&x<columns&&y>0&&(s.kind==WaterKind::Mirror||y<height));
        if(tick&&deform) {
            const double denominator=s.kind==WaterKind::Mirror?1000.0:2000.0;
            // 0x60d218 is promoted float pi. CRT helper0x5dedd0 is left
            // opaque: using std::sin is the same explicit inference as B5d1.
            const auto time=static_cast<std::uint32_t>(s.phases[id])+elapsed;
            const float angle=static_cast<float>(static_cast<double>(time)*3.1415927410125732/denominator);
            const float wave=static_cast<float>(std::sin(angle));
            if(s.kind==WaterKind::Mirror)px+=wave*16.0;
            else py+=wave*8.0;
        }
        v.x=static_cast<float>(px*camera.zoom()+400);
        v.y=static_cast<float>(py*camera.zoom()+300);
        v.u=static_cast<float>(u_origin+static_cast<double>(x)/columns);
        v.v=static_cast<float>(static_cast<double>(y)/height);
    }
    std::vector<DrawQuad> out;out.reserve(columns*height);
    for(unsigned y=0;y<height;++y)for(unsigned x=0;x<columns;++x) {
        const auto n=y*stride+x;DrawQuad q;q.image=s.image;
        q.repeat=s.kind!=WaterKind::Mirror;
        q.vertices={vertices[n],vertices[n+1],vertices[n+stride+1],vertices[n+stride]};
        if(visible(q))out.push_back(std::move(q));
    }
    return out;
}
WaterScene::WaterScene(const AssetSource& assets,const ObjectScene& objects) {
    if(objects.links.size()!=objects.scene.instances.size())throw std::runtime_error("Water link count mismatch");
    std::map<std::string,std::shared_ptr<const Image>> images;
    std::uint32_t rng=1; // Independent presentation stream; original shared seed/consumers unknown.
    for(const auto& i:objects.scene.instances) {
        if(i.type<201||i.type>203)continue;
        const auto n=i.original_index;
        if(n>=objects.links.size()||!i.decoded||!i.header||!objects.links[n].layer||objects.links[n].parent||
           (i.geometry_present&0x7f)!=0x7f)
            throw std::runtime_error("Unsupported water identity/layer/geometry");
        const auto& prototype=objects.scene.prototypes.at(i.prototype_index);
        const auto flags=scene_prototype_flags(prototype);
        const auto* secondary=scene_tag(prototype.tags,13);
        if(prototype.image_path.empty()||(flags&(4|0x10|0x80|0x100|0x200))||
           (secondary&&!secondary->string_value().empty()))
            throw std::runtime_error("Unsupported water prototype flags/image");
        WaterSurface s;s.kind=i.type==201?WaterKind::Plane:i.type==202?WaterKind::Mirror:WaterKind::Border;
        s.original_index=n;s.layer=*objects.links[n].layer;s.geometry=i.geometry;
        s.parallax=objects.scene.layers.at(s.layer).parallax;
        if(const auto* tag=scene_tag(i.tags,72))s.near_parallax_y=tag->float_value();
        auto& image=images[prototype.image_path];
        if(!image)image=load_map_image(assets,prototype.image_path).image;
        s.image=image;s.phases.resize((columns+1)*(rows(s.kind)+1));
        for(auto& phase:s.phases) {
            rng=rng*0x343fdU+0x269ec3U;
            phase=(((rng>>16)&0x7fffU)*(s.kind==WaterKind::Mirror?1000U:2000U))>>15;
        }
        // Also validate eagerly, even if the initial camera cannot see it.
        water_mesh(s,Camera(0,-100),0);surfaces_.push_back(std::move(s));
    }
}
std::vector<SceneActorQuad> WaterScene::quads(const Camera& camera,std::uint64_t tick) const {
    std::vector<SceneActorQuad> out;
    for(const auto& s:surfaces_)for(auto& q:water_mesh(s,camera,tick))
        out.push_back({std::move(q),s.layer,s.original_index});
    return out;
}
} // namespace ag
