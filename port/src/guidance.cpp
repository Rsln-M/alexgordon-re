#include "alexgordon/guidance.hpp"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <stdexcept>

namespace ag {
std::vector<GuidanceSpawn> decode_guidance_spawns(const ObjectScene& objects) {
    if(objects.links.size()!=objects.scene.instances.size()||objects.prototype_flags.size()!=objects.scene.prototypes.size())
        throw std::runtime_error("Guidance scene link/flag count mismatch");
    std::vector<GuidanceSpawn> out;
    for(std::size_t n=0;n<objects.scene.instances.size();++n) {
        const auto& i=objects.scene.instances[n];if(i.type!=207&&i.type!=212)continue;
        const auto& link=objects.links[n];
        const bool parent_ok=!i.header?false:(i.header->parent_ref
            ?(i.type==212&&link.parent&&objects.scene.instances.at(*link.parent).type==100)
            :!link.parent);
        if(!i.decoded||i.original_index!=n||!parent_ok||!link.layer||
           objects.scene.layers.at(*link.layer).parallax!=std::array<float,2>{1,1}||
           (i.geometry_present&0x3f)!=0x3f||i.geometry[6]!=0||i.geometry[4]<=0||i.geometry[5]<=0)
            throw std::runtime_error("Unsupported guidance identity/parent/layer/geometry");
        for(const auto f:i.geometry)if(!std::isfinite(f))throw std::runtime_error("Nonfinite guidance geometry");
        const auto flags=objects.prototype_flags.at(i.prototype_index);
        if(!(flags&1)||(flags&2)||(flags&0x1000))throw std::runtime_error("Unsupported guidance prototype flags");
        GuidanceSpawn s{n,*link.layer,i.type,{i.geometry[0],i.geometry[1]},
            {i.geometry[2],i.geometry[3],i.geometry[4],i.geometry[5]},{},{},link.parent};
        if(i.type==207) {
            const auto* t=scene_tag(i.tags,97);
            if(!t||t->encoding!=9||t->string_value().empty())throw std::runtime_error("Tutorial requires text key tag97");
            s.key=t->string_value();
        }
        out.push_back(std::move(s));
    }
    return out;
}
bool guidance_overlap(const GuidanceSpawn& s,CollisionVec p,CollisionBounds b,float expansion) {
    for(const float f:{p.x,p.y,b.x,b.y,b.width,b.height,expansion})
        if(!std::isfinite(f))throw std::runtime_error("Nonfinite guidance overlap");
    if(b.width<=0||b.height<=0||expansion<0)throw std::runtime_error("Invalid guidance overlap bounds");
    const float left=s.position.x+s.bounds.x-expansion,top=s.position.y+s.bounds.y-expansion;
    const float right=s.position.x+s.bounds.x+s.bounds.width+expansion;
    const float bottom=s.position.y+s.bounds.y+s.bounds.height+expansion;
    return p.x+b.x<right&&p.x+b.x+b.width>left&&p.y+b.y<bottom&&p.y+b.y+b.height>top;
}
GuidanceSystem::GuidanceSystem(const AssetSource& source,const ObjectScene& objects) {
    auto spawns=decode_guidance_spawns(objects);
    if(std::any_of(spawns.begin(),spawns.end(),[](const auto& s){return s.type==207;})) {
        const auto ini=read_ini(source.read("data/objects/tutorial/tutorial.ini"));
        const std::array<const char*,10> names{"idle","speak0","speak1","speak2","speak3","speak4","speak5",
            "direct_left","direct_right","direct_up"};
        for(std::size_t n=0;n<names.size();++n) {
            auto& c=clips_[n];c=read_hero_animation_clip(ini,names[n]);
            c.image=load_map_image(source,c.path).image;c.frame_width();c.frame_height();
        }
        const auto db=read_dtm(source.read("data/Resources.dtm"));
        for(auto& s:spawns)if(s.type==207)s.text=db.string(s.key).text.utf8;
    }
    for(auto& s:spawns) {
        if(s.type==207){TutorialActor a;a.spawn=std::move(s);tutorials_.push_back(std::move(a));}
        else secrets_.push_back({std::move(s),true});
    }
    reset();
}
void GuidanceSystem::reset() {
    prompt_.reset();prompt_ticks_=secret_count_=0;rng_=1;secret_events_.clear();
    for(auto& a:tutorials_){a.visible=false;a.clip=0;a.animation.select(clips_[0],true,false,true);}
    for(auto& a:secrets_)a.enabled=true;
}
void GuidanceSystem::restore_secrets(const std::vector<std::uint32_t>& ids) {
    for(auto id:ids)if(std::none_of(secrets_.begin(),secrets_.end(),[&](const auto& a){return a.spawn.original_index==id;}))
        throw std::runtime_error("Unknown saved secret");
    for(auto& a:secrets_)a.enabled=!std::binary_search(ids.begin(),ids.end(),a.spawn.original_index);
    secret_count_=static_cast<unsigned>(ids.size());secret_events_.clear();
}
const GuidanceSpawn* GuidanceSystem::prompt() const {return prompt_?&tutorials_.at(*prompt_).spawn:nullptr;}
void GuidanceSystem::tick(CollisionVec p,CollisionBounds b,const Camera& view) {
    secret_events_.clear();std::optional<std::size_t> pending;
    const auto visible=[&](const GuidanceSpawn& s) {
        const float x=s.position.x+s.bounds.x,y=s.position.y+s.bounds.y;
        return x<view.center_x()+400&&x+s.bounds.width>view.center_x()-400&&
            y<view.center_y()+300&&y+s.bounds.height>view.center_y()-300;
    };
    for(std::size_t n=0;n<tutorials_.size();++n) {
        auto& a=tutorials_[n];a.visible=visible(a.spawn);if(!a.visible)continue;
        a.animation.tick();
        if(guidance_overlap(a.spawn,p,b,prompt_?170.f:150.f)) {
            pending=n;
            if(a.clip==0||a.animation.cycles()!=a.animation.previous_cycles()) {
                rng_=rng_*0x343fdU+0x269ec3U;a.clip=1+(((rng_>>16)&0x7fffU)*9U>>15);
                a.animation.select(clips_[a.clip],false,false);
            }
        } else if(a.clip!=0&&a.animation.cycles()!=a.animation.previous_cycles()) {
            a.clip=0;a.animation.select(clips_[0],true,false);
        }
    }
    for(auto& a:secrets_)if(a.enabled&&visible(a.spawn)&&guidance_overlap(a.spawn,p,b)) {
        a.enabled=false;++secret_count_;secret_events_.push_back(a.spawn.original_index);
        // 0x428d50: disable sibling cSecretTriggers in the same cFolder.
        if(a.spawn.folder) {
            for(auto& other:secrets_)if(other.spawn.folder&&*other.spawn.folder==*a.spawn.folder)other.enabled=false;
        }
    }
    // 0x4888d0: increment/clamp30 while requested; decay, then clear on the
    // next tick after zero. Active prompt controls the expanded170 radius.
    if(pending){prompt_ticks_=std::min(30U,prompt_ticks_+1);prompt_=pending;}
    else if(prompt_ticks_)--prompt_ticks_;
    else prompt_.reset();
}
std::vector<SceneActorQuad> GuidanceSystem::quads(const Camera& view) const {
    std::vector<SceneActorQuad> out;
    for(const auto& a:tutorials_)if(a.visible)out.push_back({make_hero_quad(a.animation.clip(),a.animation.frame(),
        a.spawn.position.x,a.spawn.position.y,false,view),a.spawn.layer,a.spawn.original_index});
    return out;
}
std::string GuidanceSystem::trace_row() const {
    std::ostringstream out;out<<secret_count_<<'\t'<<rng_<<'\t';
    if(prompt_)out<<tutorials_[*prompt_].spawn.original_index;else out<<'-';
    out<<'\t'<<prompt_ticks_<<'\t';
    for(const auto& a:tutorials_)out<<a.spawn.original_index<<':'<<a.visible<<':'<<a.clip<<':'<<a.animation.frame()<<';';
    out<<'\t';for(const auto& a:secrets_)out<<a.spawn.original_index<<':'<<a.enabled<<';';
    out<<'\t';for(const auto id:secret_events_)out<<id<<';';out<<'\n';return out.str();
}
} // namespace ag
