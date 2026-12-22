#include "alexgordon/level_catalog.hpp"
#include "alexgordon/maps.hpp"
#include "alexgordon/scene.hpp"
#include <algorithm>
#include <set>
#include <stdexcept>

namespace ag {
namespace {
std::uint32_t byte_tag(const SceneInstance& instance,std::uint16_t id) {
    const auto* t=scene_tag(instance.tags,id);
    if(!t)return 0;
    if(t->encoding!=6 || t->payload.size()!=1)
        throw std::runtime_error("MapPoint tag "+std::to_string(id)+" requires 1-byte encoding 6");
    return t->unsigned_value();
}
}
std::vector<LevelEntry> load_level_catalog(const AssetSource& assets) {
    const auto map=read_map(assets.read("data/maps/map.map"),"data/maps/map.map");
    const auto objects=decode_object_scene(map);
    ResourceDatabase db;
    bool has_db=false;
    try {
        db=read_dtm(assets.read("data/Resources.dtm"));
        has_db=true;
    } catch(const std::exception&) {}
    std::vector<LevelEntry> entries;
    std::set<std::string> seen;
    for(const auto& instance:objects.scene.instances) {
        if(instance.type!=211)continue;
        if(!instance.decoded)throw std::runtime_error("Opaque cMapPoint instance");
        const unsigned world=byte_tag(instance,160)+1;
        const unsigned level=byte_tag(instance,161)+1;
        const unsigned stars_required=byte_tag(instance,162);
        const bool bonus=byte_tag(instance,164)!=0;
        const std::string id=std::to_string(world)+"-"+std::to_string(level);
        if(!seen.insert(id).second)throw std::runtime_error("Duplicate cMapPoint level id: "+id);
        LevelEntry entry;
        entry.world=world;
        entry.level=level;
        entry.id=id;
        entry.map_path="data/maps/map"+id+".map";
        entry.music_path=bonus?"data/music/bonus.ogg":"data/music/theme"+std::to_string(world)+".ogg";
        entry.name_key="map"+id;
        entry.russian_name=id;
        if(has_db) {
            try {entry.russian_name=db.string(entry.name_key).text.utf8;} catch(const std::exception&) {}
        }
        if(const auto pos=instance.position()) {
            entry.map_x=(*pos)[0];
            entry.map_y=(*pos)[1];
        }
        entry.bonus=bonus;
        entry.stars_required=stars_required;
        entries.push_back(std::move(entry));
    }
    if(entries.empty())throw std::runtime_error("No cMapPoint entries in data/maps/map.map");
    std::sort(entries.begin(),entries.end(),[](const LevelEntry& a,const LevelEntry& b){
        if(a.world!=b.world)return a.world<b.world;
        return a.level<b.level;
    });
    return entries;
}
std::vector<const LevelEntry*> levels_in_world(const std::vector<LevelEntry>& catalog,unsigned world) {
    std::vector<const LevelEntry*> out;
    for(const auto& entry:catalog)if(entry.world==world)out.push_back(&entry);
    return out;
}
bool is_final_level(const std::string& map_path) {
    return map_path=="data/maps/map5-10.map";
}
const LevelEntry* find_level_by_path(const std::vector<LevelEntry>& catalog,const std::string& map_path) {
    for(const auto& entry:catalog)if(entry.map_path==map_path)return &entry;
    return nullptr;
}
const LevelEntry* next_normal_level(const std::vector<LevelEntry>& catalog,const std::string& current_map_path) {
    const auto* current=find_level_by_path(catalog,current_map_path);
    if(!current)return nullptr;
    for(const auto& entry:catalog) {
        if(entry.bonus)continue;
        if(entry.world>current->world || (entry.world==current->world && entry.level>current->level))
            return &entry;
    }
    return nullptr;
}
bool is_level_unlocked(const std::vector<LevelEntry>& catalog,const CampaignProgress& progress,const std::string& map_path) {
    const auto* target=find_level_by_path(catalog,map_path);
    if(!target)return false;
    if(progress.total_stars<target->stars_required)return false;
    if(target->world==1 && target->level==1)return true;
    const auto completed=[&](const std::string& id){
        return std::find(progress.completed_levels.begin(),progress.completed_levels.end(),id)!=progress.completed_levels.end();
    };
    if(!target->bonus) {
        const LevelEntry* previous=nullptr;
        for(const auto& entry:catalog) {
            if(entry.bonus)continue;
            if(entry.world==target->world && entry.level==target->level)break;
            previous=&entry;
        }
        return previous && completed(previous->id);
    }
    // Bonus levels in world W unlock when world W's last normal level is completed
    // (and total_stars >= stars_required, checked above).
    const LevelEntry* world_last_normal=nullptr;
    for(const auto& entry:catalog) {
        if(!entry.bonus && entry.world==target->world)world_last_normal=&entry;
    }
    return world_last_normal && completed(world_last_normal->id);
}
void record_level_completion(CampaignProgress& progress,const std::string& level_id,std::uint32_t stars_earned) {
    if(!level_id.empty() && std::find(progress.completed_levels.begin(),progress.completed_levels.end(),level_id)==progress.completed_levels.end()) {
        progress.completed_levels.push_back(level_id);
        std::sort(progress.completed_levels.begin(),progress.completed_levels.end());
    }
    progress.total_stars+=stars_earned;
}
} // namespace ag
