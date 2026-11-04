#include "alexgordon/level_session.hpp"
#include "alexgordon/object_contacts.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <cstring>
#include <iomanip>
#include <sstream>

namespace ag {
namespace {
double nearest_even(double value) {
    const double lower=std::floor(value),fraction=value-lower;
    if(fraction<.5)return lower;
    if(fraction>.5)return lower+1;
    return std::fmod(lower,2)==0?lower:lower+1;
}
WorldRect viewport_bounds(const Camera& view) {
    const float x=static_cast<float>(view.center_x()),y=static_cast<float>(view.center_y());
    const float left=x-400.f,top=y-300.f,right=left+800.f,bottom=top+600.f;
    return {left,top,right,bottom};
}
}
void apply_pickup(LevelSessionState& state,const PickupDefinition& definition,std::uint16_t star_id) {
    if(!std::isfinite(state.health)||!std::isfinite(state.maximum_health)||state.maximum_health<0)
        throw std::runtime_error("Invalid portable session health");
    // 0x410980: every static pickup increments count and adds its uint16 score.
    // Unsigned dwords deliberately retain wrapping arithmetic.
    ++state.collected;state.score+=definition.score;
    if(definition.kind==13)state.health=std::clamp(state.health+1.f,0.f,state.maximum_health);
    if(definition.kind==18) {
        ++state.stars;
        // 0x47dc60 assembly (0x47dcc3..0x47dcf0): static stars update a bit
        // using the low5 identity bits. Keep it in memory until B6 portable saves.
        state.star_bits|=std::uint32_t{1}<<(star_id&31);
    }
}
LevelSession::LevelSession(const AssetSource& assets,const MapFile& map,const ObjectScene& objects,const std::string& path)
    :definitions_(assets),checkpoint_definitions_(assets),hero_(assets,map,objects.scene,path),width_(map.width),height_(map.height) {
    // 0x40a580: special maps disable static pickups and use a different spawn
    // lifecycle. Reject rather than reinterpret that unimplemented capability.
    if(map.header[5])throw std::runtime_error("Special pickup-spawn map mode is outside B5c1");
    if(objects.links.size()!=objects.scene.instances.size() || objects.prototype_flags.size()!=objects.scene.prototypes.size())
        throw std::runtime_error("Object scene link/flag count mismatch");
    // 0x40c6d0: unit-parallax grid count floor(extent/256)+1. Original
    // indices are bytes; reject larger grids as portable policy.
    columns_=static_cast<int>(width_/256)+1;rows_=static_cast<int>(height_/256)+1;
    if(columns_>255 || rows_>255)throw std::runtime_error("B5c1 grid exceeds byte indices");
    half_x_=columns_*256/2;half_y_=rows_*256/2;cells_.resize(static_cast<std::size_t>(columns_*rows_));
    pickup_for_instance_.resize(objects.scene.instances.size());
    checkpoint_for_instance_.resize(objects.scene.instances.size());
    const auto validate=[&](std::size_t index,bool hero) {
        const auto& instance=objects.scene.instances.at(index);const auto& link=objects.links.at(index);
        const auto flags=objects.prototype_flags.at(instance.prototype_index);
        if(!instance.header || instance.header->parent_ref || !link.layer ||
           objects.scene.layers.at(*link.layer).parallax!=std::array<float,2>{1,1} || instance.geometry[6]!=0 ||
           !(flags&1) || !(flags&8) || (flags&0x1000) || static_cast<bool>(flags&2)!=hero)
            throw std::runtime_error("Unsupported B5c1 parent/layer/solid/registration configuration");
    };
    validate(hero_.instance_index(),true);
    for(const auto& spawn:decode_pickup_spawns(objects)) {
        validate(spawn.original_index,false);
        SessionPickup p;p.spawn=spawn;p.original_index=spawn.original_index;p.position={spawn.x,spawn.y};
        p.layer=*objects.links[spawn.original_index].layer;
        pickup_for_instance_[spawn.original_index]=pickups_.size();pickups_.push_back(p);
    }
    for(const auto& spawn:decode_checkpoint_spawns(objects)) {
        validate(spawn.original_index,false);
        SessionCheckpoint p;p.spawn=spawn;p.original_index=spawn.original_index;p.position={spawn.x,spawn.y};
        p.layer=*objects.links[spawn.original_index].layer;
        checkpoint_for_instance_[spawn.original_index]=checkpoints_.size();checkpoints_.push_back(p);
    }
    // Mixed actors enter each cell in original instance order, not family order.
    for(std::size_t id=0;id<objects.scene.instances.size();++id) {
        if(!pickup_for_instance_[id] && !checkpoint_for_instance_[id])continue;
        auto& p=actor(id);const auto& instance=objects.scene.instances[id];
        if((instance.geometry_present&0x3c)!=0x3c || instance.geometry[4]<=0 || instance.geometry[5]<=0)
            throw std::runtime_error("Actor requires authored local bounds");
        p.authored_bounds={instance.geometry[2],instance.geometry[3],instance.geometry[4],instance.geometry[5]};
        // 0x407ea0: outward integer bounds, then centered-grid clamping.
        const float left=p.position.x+p.authored_bounds.x,top=p.position.y+p.authored_bounds.y;
        const float right=p.position.x+(p.authored_bounds.x+p.authored_bounds.width);
        const float bottom=p.position.y+(p.authored_bounds.y+p.authored_bounds.height);
        p.cells={cell(std::floor(left),true),cell(std::floor(top),false),
            cell(std::ceil(right),true),cell(std::ceil(bottom),false)};
        for(int y=p.cells[1];y<=p.cells[3];++y)for(int x=p.cells[0];x<=p.cells[2];++x)
            cells_[static_cast<std::size_t>(y*columns_+x)].push_back(id);
    }
    reset();
}
SessionActor& LevelSession::actor(std::size_t id) {
    if(const auto n=pickup_for_instance_.at(id))return pickups_.at(*n);
    return checkpoints_.at(checkpoint_for_instance_.at(id).value());
}
const SessionActor& LevelSession::actor(std::size_t id) const {
    if(const auto n=pickup_for_instance_.at(id))return pickups_.at(*n);
    return checkpoints_.at(checkpoint_for_instance_.at(id).value());
}
int LevelSession::cell(double coordinate,bool horizontal) const {
    if(!std::isfinite(coordinate))throw std::runtime_error("Nonfinite grid coordinate");
    const int half=horizontal?half_x_:half_y_,count=horizontal?columns_:rows_;
    if(coordinate < -half)return 0;
    if(coordinate >= half)return count-1;
    return static_cast<int>((half+coordinate)/256);
}
Camera LevelSession::camera() const {
    const auto& h=hero_.state();Camera out(h.position.x,h.position.y-90);
    out.clamp_to_map(width_,height_);return out;
}
void LevelSession::reset() {
    hero_.reset();state_={};state_.respawn_position=hero_.state().position;
    events_.clear();checkpoint_events_.clear();checkpoint_rng_=1;registered_={hero_.instance_index()};
    for(auto& p:pickups_) {
        p.enabled=true;p.active=false;p.registered=false;
        p.animation.select(definitions_.definition(p.spawn.kind).animation,true,false,true);
    }
    for(auto& p:checkpoints_) {
        p.enabled=true;p.active=false;p.registered=false;p.activated=false;
        p.animation.select(checkpoint_definitions_.clip(0),true,false,true);
    }
    discover(camera());
}
void LevelSession::discover(const Camera& view) {
    // 0x409650 uses default x87 nearest-even conversion for viewport center;
    // activity below retains the unrounded float viewport (0x409f70).
    const double x=nearest_even(static_cast<float>(view.center_x())),y=nearest_even(static_cast<float>(view.center_y()));
    const std::array<int,4> visible{cell(x-400,true),cell(y-300,false),cell(x+400,true),cell(y+300,false)};
    // 0x40a100 retains active enabled objects until their activity clears;
    // outside grid cells, inactive/disabled spatial objects lose registration.
    registered_.erase(std::remove_if(registered_.begin(),registered_.end(),[&](std::size_t id){
        if(id==hero_.instance_index())return false;
        auto& p=actor(id);
        const bool outside=p.cells[2]<visible[0] || p.cells[0]>visible[2] || p.cells[3]<visible[1] || p.cells[1]>visible[3];
        if(outside && (!p.active || !p.enabled)){p.registered=false;return true;}
        return false;
    }),registered_.end());
    // 0x40c8c0/0x40c970: y, then x, source order within cell, state-bit4
    // dedup. Scanning retained cells is a no-op because registered entries stay.
    for(int cy=visible[1];cy<=visible[3];++cy)for(int cx=visible[0];cx<=visible[2];++cx)
        for(const auto n:cells_[static_cast<std::size_t>(cy*columns_+cx)]) {
            auto& p=actor(n);if(!p.enabled || p.registered)continue;
            p.registered=true;registered_.push_back(n);
        }
}
void LevelSession::contacts(const HeroState& h,const HeroAnimationClip& clip) {
    std::vector<ObjectContactBody> bodies;bodies.reserve(registered_.size());
    for(const auto id:registered_) {
        if(id==hero_.instance_index()) {
            bodies.push_back({id,h.position,h.velocity,{static_cast<float>(clip.bounds_x),static_cast<float>(clip.bounds_y),
                static_cast<float>(clip.bounds_width),static_cast<float>(clip.bounds_height)},true,1,0xffff,0xb72,true,true});
        } else {
            const auto& p=actor(id);const auto& c=p.animation.clip();
            bodies.push_back({id,p.position,{},{static_cast<float>(c.bounds_x),static_cast<float>(c.bounds_y),
                static_cast<float>(c.bounds_width),static_cast<float>(c.bounds_height)},true,
                static_cast<std::uint16_t>(p.enabled?8:0),0,0,p.enabled,p.active});
        }
    }
    for(const auto& event:query_object_contacts(bodies)) {
        // The only supported actor is the hero; counterpart's callback comes
        // first. Pickup/checkpoint response masks are disjoint from the hero,
        // so these callbacks do not change motion.
        const auto id=event.outer==hero_.instance_index()?event.counterpart:event.outer;
        if(const auto n=checkpoint_for_instance_.at(id)) {
            auto& p=checkpoints_[*n];
            if(activate_checkpoint(p.animation,p.activated,1001,checkpoint_definitions_)) {
                state_.respawn_position=p.position;state_.checkpoint=id;
                checkpoint_events_.push_back({id,p.position});
            }
            continue;
        }
        auto& p=pickups_.at(*pickup_for_instance_.at(id));
        if(!p.enabled)continue;
        apply_pickup(state_,definitions_.definition(p.spawn.kind),p.spawn.star_id);
        events_.push_back({id,p.spawn.kind,p.spawn.star_id});p.enabled=false;
    }
}
void LevelSession::tick(const HeroInput& input) {
    tick(input,camera());
}
void LevelSession::tick(const HeroInput& input,const Camera& view) {
    if(view.zoom()!=1 || !std::isfinite(static_cast<float>(view.center_x())) || !std::isfinite(static_cast<float>(view.center_y())))
        throw std::runtime_error("B5c1 requires a finite unit-parallax viewport");
    events_.clear();checkpoint_events_.clear();discover(view);const auto v=viewport_bounds(view);
    for(const auto id:registered_)if(id!=hero_.instance_index()) {
        auto& p=actor(id);if(!p.enabled)continue;
        const auto& b=p.authored_bounds;
        // 0x4291a0/0x429200/0x406230; stationary actor previous=current.
        // Constructor grace is zero: no offscreen activity delay.
        p.active=p.position.x+b.x<v.right && p.position.x+(b.x+b.width)>v.left &&
            p.position.y+b.y<v.bottom && p.position.y+(b.y+b.height)>v.top;
        if(p.active) {
            if(const auto n=checkpoint_for_instance_.at(id))
                tick_checkpoint(p.animation,checkpoints_[*n].activated,checkpoint_definitions_,checkpoint_rng_);
            else p.animation.tick();
        }
    }
    hero_.tick(input,[&](const auto& h,const auto& clip){contacts(h,clip);});
    // 0x40acc0 removes disabled spatial objects after callbacks. Keep their
    // definitions/tombstones in portable storage; disabled cells never respawn.
    registered_.erase(std::remove_if(registered_.begin(),registered_.end(),[&](std::size_t id){
        if(id==hero_.instance_index())return false;
        auto& p=actor(id);
        if(!p.enabled){p.registered=false;return true;}return false;
    }),registered_.end());
}
std::vector<SceneActorQuad> LevelSession::quads(const Camera& view) const {
    std::vector<SceneActorQuad> out{{hero_.quad(view),hero_.layer_index(),hero_.instance_index()}};
    for(const auto& p:pickups_)if(p.enabled && p.registered)out.push_back({
        make_hero_quad(p.animation.clip(),p.animation.frame(),p.spawn.x,p.spawn.y,false,view),p.layer,p.spawn.original_index});
    for(const auto& p:checkpoints_)if(p.enabled && p.registered)out.push_back({
        make_hero_quad(p.animation.clip(),p.animation.frame(),p.spawn.x,p.spawn.y,false,view),p.layer,p.spawn.original_index});
    return out;
}
std::string LevelSession::trace_row() const {
    std::ostringstream out;const auto bits=[](float f){std::uint32_t n;std::memcpy(&n,&f,4);return n;};
    auto hero_row=hero_.trace_row();hero_row.pop_back();out<<hero_row<<'\t'<<state_.score<<'\t'<<state_.collected
        <<'\t'<<state_.stars<<'\t'<<state_.star_bits<<'\t'<<std::hex<<bits(state_.health)<<std::dec<<'\t';
    for(const auto& p:pickups_)out<<p.spawn.original_index<<':'<<p.enabled<<':'<<p.active<<':'<<p.registered<<':'
        <<p.animation.frame()<<':'<<p.animation.fixed_position()<<':'<<p.animation.cycles()<<',';
    out<<'\t';for(const auto id:registered_)out<<id<<',';
    out<<'\t';for(const auto& event:events_)out<<event.original_index<<',';
    out<<'\t';if(state_.checkpoint)out<<*state_.checkpoint;
    out<<'\t'<<std::hex<<bits(state_.respawn_position.x)<<'\t'<<bits(state_.respawn_position.y)<<std::dec<<'\t';
    for(const auto& p:checkpoints_)out<<p.spawn.original_index<<':'<<p.activated<<':'<<p.active<<':'<<p.registered<<':'
        <<p.animation.clip().section<<':'<<p.animation.fixed_position()<<':'<<p.animation.cycles()<<':'<<p.animation.looping()<<',';
    out<<'\t'<<checkpoint_rng_<<'\t';for(const auto& event:checkpoint_events_)out<<event.original_index<<',';
    out<<'\n';return out.str();
}
} // namespace ag
