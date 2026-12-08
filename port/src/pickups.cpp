#include "alexgordon/pickups.hpp"
#include "alexgordon/level_scene.hpp"
#include <cmath>
#include <stdexcept>

namespace ag {
namespace {
const char* section(std::uint8_t kind) {
    // 0x4101c0 assembly ev_a14fe46aed66efeeb3feaaf2a60738c40467ecfc1f297b40d880526de87a514e;
    // strings at 0x5f0380..0x5f042c. 0x45b4d0 indexes the table by tag75.
    static constexpr const char* kSections[19]={
        "coin_small","coin_big","diamond1","diamond2","diamond3","diamond4",
        "eye","ring","crown","goblet","star1","star2","life","armor",
        "freeze","sleep","lava_boots","ice_boots","lucky_star"
    };
    if(kind>=19)throw std::runtime_error("Unsupported pickup kind: "+std::to_string(kind));
    return kSections[kind];
}
void numeric(const IniFile& ini,const std::string& group,const std::string& key) {
    const auto value=ini.get(group,key);
    if(!value || value->bytes.empty())return;
    const auto& s=value->bytes;
    const auto start=s[0]=='-'||s[0]=='+'?1U:0U;
    if(start==s.size() || s.find_first_not_of("0123456789",start)!=std::string::npos)
        throw std::runtime_error("Pickup malformed numeric field: "+group+"/"+key);
    if(!ini.integer(group,key))throw std::runtime_error("Pickup numeric field outside int32: "+key);
}
std::uint32_t tag_value(const SceneTag& tag,std::uint8_t encoding,std::size_t width) {
    if(tag.encoding!=encoding || tag.payload.size()!=width)
        throw std::runtime_error("Pickup tag "+std::to_string(tag.id)+": Unexpected encoding/payload");
    return tag.unsigned_value();
}
}
PickupDefinition read_pickup_definition(const IniFile& ini,std::uint8_t kind) {
    PickupDefinition out;out.kind=kind;const std::string group=section(kind);
    // Strict numeric syntax and positive bounds are portable rejection policy;
    // original casts/defaults are only reproduced for valid admitted assets.
    for(const auto* key:{"frames","time","sprx","spry","flip_dx","flip_dy",
                         "bbx","bby","bbxs","bbys","reverse"}) {
        numeric(ini,group,key);numeric(ini,"default",key);
    }
    numeric(ini,group,"score");
    const auto score=ini.integer(group,"score").value_or(0);
    if(score<0 || score>65535)throw std::runtime_error("Pickup score outside uint16");
    out.score=static_cast<std::uint16_t>(score);
    out.animation=read_hero_animation_clip(ini,group);
    if(out.animation.bounds_width<=0 || out.animation.bounds_height<=0)
        throw std::runtime_error("Pickup bounds must be positive");
    return out;
}
PickupDefinitions::PickupDefinitions(const AssetSource& assets) {
    constexpr const char* path="data/objects/bonus/bonus.ini";
    const auto ini=read_ini(assets.read(path),path);
    for(std::uint8_t kind=0;kind<19;++kind) {
        auto value=read_pickup_definition(ini,kind);
        value.animation.image=load_map_image(assets,value.animation.path).image;
        value.animation.frame_width();value.animation.frame_height();
        definitions_.emplace(kind,std::move(value));
    }
}
const PickupDefinition& PickupDefinitions::definition(std::uint8_t kind) const {
    const auto it=definitions_.find(kind);
    if(it==definitions_.end())throw std::runtime_error("Unsupported pickup kind: "+std::to_string(kind));
    return it->second;
}
std::vector<PickupSpawn> decode_pickup_spawns(const ObjectScene& objects) {
    std::vector<PickupSpawn> out;
    for(std::size_t n=0;n<objects.scene.instances.size();++n) {
        const auto& instance=objects.scene.instances[n];
        if(instance.type!=1103)continue;
        if(!instance.decoded || instance.original_index!=n)
            throw std::runtime_error("Pickup definition identity/decoding mismatch");
        const auto position=instance.position();
        if(!position || !std::isfinite((*position)[0]) || !std::isfinite((*position)[1]))
            throw std::runtime_error("Pickup requires finite position");
        PickupSpawn value;value.original_index=n;value.x=(*position)[0];value.y=(*position)[1];
        // Process every occurrence so an invalid earlier tag is not hidden by a
        // later replacement. Last valid assignment wins, as in0x45b650.
        for(const auto& tag:instance.tags) {
            if(tag.id==75)value.kind=static_cast<std::uint8_t>(tag_value(tag,6,1));
            else if(tag.id==157)value.star_id=static_cast<std::uint16_t>(tag_value(tag,5,2));
        }
        section(value.kind);out.push_back(value);
    }
    return out;
}
} // namespace ag
