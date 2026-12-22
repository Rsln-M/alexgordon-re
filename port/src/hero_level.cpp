#include "alexgordon/hero_level.hpp"
#include <algorithm>
#include <cstring>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace ag {
namespace {
std::string wrf_path(const std::string& path) {
    auto out=std::filesystem::path(path);out.replace_extension(".wrf");return out.generic_string();
}
std::uint32_t float_bits(float f) {std::uint32_t out;std::memcpy(&out,&f,4);return out;}
}
HeroLevel::HeroLevel(const AssetSource& assets,const MapFile& map,const SceneData& scene,const std::string& path)
    :world_(read_wrf(assets.read(wrf_path(path)),wrf_path(path))),animations_(assets),map_flags_(map.header[0]) {
    instance_=map.instances.size();
    for(std::size_t i=0;i<map.instances.size();++i) {
        if(map.prototypes.at(map.instances[i].field).field!=1001)continue;
        if(instance_!=map.instances.size())throw std::runtime_error("B4 requires exactly one hero spawn");
        instance_=i;
    }
    if(instance_==map.instances.size())throw std::runtime_error("No hero spawn in map");
    if(scene.instances.size()!=map.instances.size())throw std::runtime_error("Hero scene/map count mismatch");
    const auto hero=scene.instances[instance_].decoded?scene.instances[instance_]:decode_hero_instance(map,instance_);
    if(hero.type!=1001 || hero.original_index!=instance_)throw std::runtime_error("Hero definition identity mismatch");
    spawn_={hero.geometry[0],hero.geometry[1]};
    layer_=scene.layers.size();
    for(std::size_t i=0;i<scene.layers.size();++i) {
        const auto& l=scene.layers[i];
        if(std::find(l.members.begin(),l.members.end(),instance_)==l.members.end())continue;
        if(layer_!=scene.layers.size())throw std::runtime_error("Hero appears in multiple layers");
        if(!l.decoded || l.parallax!=std::array<float,2>{1,1})throw std::runtime_error("Unsupported hero layer");
        layer_=i;
    }
    if(layer_==scene.layers.size())throw std::runtime_error("Hero layer absent");
    reset();
}
void HeroLevel::reset() {
    simulation_.reset(spawn_,map_flags_);standalone_vitals_={};
    if(state().swimming)standalone_vitals_.air=standalone_vitals_.maximum_air;
    player_.set_speed(1);player_.select(animations_.clip(state().animation),true,false,true);
}
bool HeroLevel::bounce(float velocity,unsigned milliseconds) {
    if(!simulation_.bounce(velocity,milliseconds))return false;
    player_.select(animations_.clip(state().animation),false,false,true);return true;
}
void HeroLevel::tick(const HeroInput& input,const ObjectContactStage& contacts) {
    tick(input,standalone_vitals_,contacts);
}
void HeroLevel::respawn(CollisionVec position,HeroVitals& vitals) {
    simulation_.respawn(position,map_flags_);
    vitals={};if(state().swimming)vitals.air=vitals.maximum_air;
    player_.set_speed(1);player_.select(animations_.clip(state().animation),true,false,true);
}
void HeroLevel::tick(const HeroInput& input,HeroVitals& vitals,const ObjectContactStage& contacts,bool entrance_ready,bool boots_protection) {
    const bool climb_idle=state().climbing && !state().climb_moving;
    if(!climb_idle)player_.tick();
    const auto& before=player_.clip();const auto& swim=animations_.clip("swim");
    const auto bounds=[](const HeroAnimationClip& c){return CollisionBounds{static_cast<float>(c.bounds_x),
        static_cast<float>(c.bounds_y),static_cast<float>(c.bounds_width),static_cast<float>(c.bounds_height)};};
    simulation_.movement(input,{map_flags_,bounds(before),bounds(swim),player_.cycles()!=player_.previous_cycles(),boots_protection,
        bounds(animations_.clip("stand")),entrance_ready},vitals);
    const auto& section=simulation_.state().animation;
    player_.select(animations_.clip(section),state().animation_loop,state().animation_reverse);
    player_.set_speed(state().animation_speed);
    const auto& c=player_.clip();
    // 0x40acc0 still dispatches contacts during death; pickup/checkpoint
    // callbacks 0x45b570/0x459090 do not reject a dying hero.
    if(contacts)contacts(simulation_.state(),c);
    const auto& after=player_.clip();
    simulation_.collide_and_integrate(world_,{static_cast<float>(after.bounds_x),static_cast<float>(after.bounds_y),
        static_cast<float>(after.bounds_width),static_cast<float>(after.bounds_height)});
}
DrawQuad HeroLevel::quad(const Camera& camera) const {
    const auto& s=state();auto q=make_hero_quad(player_.clip(),player_.frame(),s.position.x,s.position.y,
        s.facing_left,camera,s.angle_degrees,s.scale_x,s.scale_y);
    // 0x414727..0x414737: six hidden ticks followed by five visible ticks.
    if(s.immunity_ticks && s.flash_phase>=0)for(auto& v:q.vertices)v.color[3]=0;
    return q;
}
std::string HeroLevel::trace_row() const {
    const auto& s=state();std::ostringstream out;
    out<<s.tick<<'\t'<<std::hex<<std::setfill('0');
    for(const auto f:{s.position.x,s.position.y,s.velocity.x,s.velocity.y})out<<std::setw(8)<<float_bits(f)<<'\t';
    out<<std::dec<<s.ticks_since_floor<<'\t'<<s.boost_remaining<<'\t'<<s.airborne<<'\t'<<s.grounded
       <<'\t'<<s.double_jump<<'\t'<<s.jumping<<'\t'<<s.facing_left<<'\t'<<s.ice<<'\t'
       <<s.animation<<'\t'<<player_.frame()<<'\t'<<player_.fixed_position()<<'\t'<<player_.cycles()
       <<'\t'<<std::hex<<std::setw(8)<<float_bits(s.angle_degrees)<<'\n';
    return out.str();
}
HeroInput demonstration_input(std::uint64_t tick) {
    HeroInput input;
    input.direction=tick<200?1:tick<300?-1:tick<400?0:1;
    input.jump=tick==80 || tick==96 || tick==320;
    input.walk=tick>=400 && tick<500;input.crouch=tick>=500 && tick<600;
    return input;
}
} // namespace ag
