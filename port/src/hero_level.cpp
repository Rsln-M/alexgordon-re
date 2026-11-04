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
    :world_(read_wrf(assets.read(wrf_path(path)),wrf_path(path))),animations_(assets) {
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
    simulation_.reset(spawn_);player_.select(animations_.clip("stand"),true,false,true);
}
void HeroLevel::tick(const HeroInput& input,const ObjectContactStage& contacts) {
    player_.tick();simulation_.movement(input);
    const auto& section=simulation_.state().animation;
    const bool loop=section!="jump_up" && section!="jump_down" && section!="jump_double";
    player_.select(animations_.clip(section),loop);
    const auto& c=player_.clip();
    if(contacts)contacts(simulation_.state(),c);
    simulation_.collide_and_integrate(world_,{static_cast<float>(c.bounds_x),static_cast<float>(c.bounds_y),
        static_cast<float>(c.bounds_width),static_cast<float>(c.bounds_height)});
}
DrawQuad HeroLevel::quad(const Camera& camera) const {
    const auto& s=state();return make_hero_quad(player_.clip(),player_.frame(),s.position.x,s.position.y,
        s.facing_left,camera,s.angle_degrees);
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
