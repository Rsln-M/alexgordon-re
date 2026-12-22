#pragma once
#include "alexgordon/resources.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace ag {
struct LevelEntry {
    unsigned world=1,level=1;
    std::string id;
    std::string map_path;
    std::string music_path;
    bool bonus=false;
    unsigned stars_required=0;
    std::string name_key;
    std::string russian_name;
    double map_x=0,map_y=0;
};

struct CampaignProgress {
    std::vector<std::string> completed_levels;
    std::uint32_t total_stars=0;
};

// Decodes the 50 cMapPoint (type 211) nodes from data/maps/map.map.
std::vector<LevelEntry> load_level_catalog(const AssetSource&);
std::vector<const LevelEntry*> levels_in_world(const std::vector<LevelEntry>&,unsigned world);
bool is_final_level(const std::string& map_path);
const LevelEntry* find_level_by_path(const std::vector<LevelEntry>&,const std::string& map_path);
const LevelEntry* next_normal_level(const std::vector<LevelEntry>&,const std::string& current_map_path);
bool is_level_unlocked(const std::vector<LevelEntry>&,const CampaignProgress&,const std::string& map_path);
void record_level_completion(CampaignProgress&,const std::string& level_id,std::uint32_t stars_earned=0);
} // namespace ag
