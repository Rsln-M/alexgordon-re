#include "alexgordon/checkpoints.hpp"
#include "alexgordon/level_scene.hpp"
#include <cmath>
#include <stdexcept>

namespace ag {
HeroAnimationClip read_checkpoint_clip(const IniFile& ini,std::size_t index) {
    const std::array<const char*,8> sections{"sleep","wake_up","idle1","idle2","idle3","idle4","idle5","idle6"};
    const std::string group=sections.at(index);
    // Reject malformed numerics as a portable reader policy, rather than
    // silently substituting defaults for corrupt authored fields.
    for(const auto* key:{"frames","time","sprx","spry","flip_dx","flip_dy","bbx","bby","bbxs","bbys","reverse"})
        for(const auto& section:{group,std::string("default")}) {
            const auto value=ini.get(section,key);
            if(!value || value->bytes.empty())continue;
            const auto& s=value->bytes;const auto start=s[0]=='-'||s[0]=='+'?1U:0U;
            if(start==s.size() || s.find_first_not_of("0123456789",start)!=std::string::npos || !ini.integer(section,key))
                throw std::runtime_error("Malformed checkpoint numeric field: "+section+"/"+key);
        }
    auto c=read_hero_animation_clip(ini,group);
    if(c.bounds_width<=0 || c.bounds_height<=0)throw std::runtime_error("Checkpoint bounds must be positive");
    return c;
}
CheckpointDefinitions::CheckpointDefinitions(const AssetSource& assets) {
    constexpr const char* path="data/objects/checkpoint/checkpoint.ini";
    const auto ini=read_ini(assets.read(path),path);
    for(std::size_t n=0;n<clips_.size();++n) {
        auto& c=clips_[n];c=read_checkpoint_clip(ini,n);
        c.image=load_map_image(assets,c.path).image;c.frame_width();c.frame_height();
    }
}
std::vector<CheckpointSpawn> decode_checkpoint_spawns(const ObjectScene& objects) {
    std::vector<CheckpointSpawn> out;
    for(std::size_t n=0;n<objects.scene.instances.size();++n) {
        const auto& i=objects.scene.instances[n];if(i.type!=1104)continue;
        const auto position=i.position();
        if(!i.decoded || i.original_index!=n || !position || !std::isfinite((*position)[0]) || !std::isfinite((*position)[1]))
            throw std::runtime_error("Checkpoint requires decoded identity and finite position");
        out.push_back({n,(*position)[0],(*position)[1]});
    }
    return out;
}
std::size_t checkpoint_idle(std::uint32_t& rng) {
    rng=rng*0x343fdU+0x269ec3U;
    return 2+(((rng>>16)&0x7fffU)*6U>>15);
}
void tick_checkpoint(HeroAnimationPlayer& animation,bool activated,const CheckpointDefinitions& definitions,std::uint32_t& rng) {
    animation.tick();
    if(animation.cycles()!=animation.previous_cycles())
        animation.select(definitions.clip(activated?checkpoint_idle(rng):0),false,false);
}
bool activate_checkpoint(HeroAnimationPlayer& animation,bool& activated,std::uint16_t type,const CheckpointDefinitions& definitions) {
    if(type!=1001 || activated)return false;
    activated=true;animation.select(definitions.clip(1),false,false);return true;
}
} // namespace ag
