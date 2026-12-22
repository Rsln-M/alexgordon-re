#include "alexgordon/level_catalog.hpp"
#include "alexgordon/level_scene.hpp"
#include "alexgordon/level_session.hpp"
#include "alexgordon/player_flow.hpp"
#include "alexgordon/water.hpp"
#include <iostream>
#include <map>
#include <stdexcept>
#include <vector>

namespace {
unsigned checks=0;
void check(bool v,const char* why){++checks;if(!v)throw std::runtime_error(why);}

void unit() {
    const std::vector<ag::LevelEntry> catalog{
        {1,1,"1-1","data/maps/map1-1.map","data/music/theme1.ogg",false,0,"map1-1","1-1",0,0},
        {1,2,"1-2","data/maps/map1-2.map","data/music/theme1.ogg",false,0,"map1-2","1-2",0,0},
        {1,3,"1-3","data/maps/map1-3.map","data/music/bonus.ogg",true,0,"map1-3","1-3",0,0},
        {1,4,"1-4","data/maps/map1-4.map","data/music/bonus.ogg",true,30,"map1-4","1-4",0,0},
        {2,1,"2-1","data/maps/map2-1.map","data/music/theme2.ogg",false,0,"map2-1","2-1",0,0},
    };
    ag::CampaignProgress p;
    check(ag::is_level_unlocked(catalog,p,"data/maps/map1-1.map"),"1-1 always unlocked");
    check(!ag::is_level_unlocked(catalog,p,"data/maps/map1-2.map"),"1-2 locked initially");
    check(!ag::is_level_unlocked(catalog,p,"data/maps/map1-3.map"),"1-3 bonus locked before 1-2");
    check(!ag::is_level_unlocked(catalog,p,"data/maps/map2-1.map"),"2-1 locked before 1-2");
    ag::record_level_completion(p,"1-1",3);
    check(ag::is_level_unlocked(catalog,p,"data/maps/map1-2.map"),"1-2 unlocks after 1-1");
    check(!ag::is_level_unlocked(catalog,p,"data/maps/map1-3.map"),"1-3 bonus still locked until 1-2");
    ag::record_level_completion(p,"1-2",3);
    check(ag::is_level_unlocked(catalog,p,"data/maps/map1-3.map"),"1-3 0-star bonus unlocks after 1-2");
    check(!ag::is_level_unlocked(catalog,p,"data/maps/map1-4.map"),"1-4 30-star bonus requires 30 stars");
    check(ag::is_level_unlocked(catalog,p,"data/maps/map2-1.map"),"2-1 unlocks after 1-2");
    p.total_stars=30;
    check(ag::is_level_unlocked(catalog,p,"data/maps/map1-4.map"),"1-4 unlocks at 30 stars");
    const auto* next=ag::next_normal_level(catalog,"data/maps/map1-2.map");
    check(next&&next->id=="2-1","next_normal_level skips bonus levels across worlds");
    check(!ag::next_normal_level(catalog,"data/maps/map2-1.map"),"last normal level has no next");

    ag::PlayerFlow flow;
    flow.loaded();
    flow.set_next_level(true);
    flow.synchronize(ag::SessionPhase::Completed);
    check(flow.screen()==ag::FlowScreen::Completed,"completed screen reached");
    check(flow.buttons().front().action==ag::FlowAction::NextLevel,"NextLevel is first completed button");
    check(flow.activate()==ag::FlowEffect::NextLevel&&flow.playing(),"NextLevel transitions to playing");
}

void corpus(const char* root) {
    ag::AssetSource assets(root);
    const auto catalog=ag::load_level_catalog(assets);
    check(catalog.size()==50,"50 cMapPoint entries in map.map");
    std::map<unsigned,unsigned> per_world;
    for(const auto& e:catalog)++per_world[e.world];
    check(per_world[1]==9&&per_world[2]==10&&per_world[3]==11&&per_world[4]==10&&per_world[5]==10,"world level counts match 9/10/11/10/10");
    check(catalog.front().map_path=="data/maps/map1-1.map"&&catalog.front().music_path=="data/music/theme1.ogg","first level");
    check(catalog.back().map_path=="data/maps/map5-10.map"&&!catalog.back().bonus,"final level");

    // Load and step all 50 levels (MapFile -> ObjectScene -> LevelSession -> LevelScene -> WaterScene).
    for(const auto& entry:catalog) {
        const auto map=ag::read_map(assets.read(entry.map_path),entry.map_path);
        const auto objects=ag::decode_object_scene(map);
        ag::LevelSession session(assets,map,objects,entry.map_path);
        const ag::LevelScene level(assets,map,objects.scene);
        const ag::WaterScene water(assets,objects);
        for(int i=0;i<10;++i)session.tick({});
        (void)session.quads(session.camera());
        (void)water.quads(session.camera(),session.hero().state().tick);
        (void)level.quads(session.camera(),{});
    }

    // Check collection-goal static bonus map (map1-7.map).
    {
        const auto map=ag::read_map(assets.read("data/maps/map1-7.map"),"data/maps/map1-7.map");
        const auto objects=ag::decode_object_scene(map);
        ag::LevelSession s(assets,map,objects,"data/maps/map1-7.map");
        check(s.collection_goal_mode()&&s.wave_spawn_count()==0&&s.total_goal_coins()>0,"map1-7 collection goal mode");
        const auto t0=s.bonus_ticks_remaining();
        s.tick({});
        check(t0>0&&s.bonus_ticks_remaining()==t0-1,"map1-7 bonus timer decrements");
    }

    // Check wave-spawn collection-goal map (map2-10.map) and 5-rate determinism.
    {
        const auto map=ag::read_map(assets.read("data/maps/map2-10.map"),"data/maps/map2-10.map");
        const auto objects=ag::decode_object_scene(map);
        ag::LevelSession s(assets,map,objects,"data/maps/map2-10.map");
        check(s.collection_goal_mode()&&s.wave_spawn_count()==1&&s.total_goal_coins()==20,"map2-10 wave mode");
        std::size_t enabled_before=0;
        for(const auto& p:s.pickups())if(p.enabled)++enabled_before;
        check(enabled_before==0,"wave-spawn map starts with no statically enabled coins");
        s.tick({});
        std::vector<std::uint16_t> first_wave;
        for(const auto& p:s.pickups())if(p.enabled)first_wave.push_back(p.spawn.star_id);
        check(first_wave.size()==1&&first_wave[0]==1,"first wave spawns coin order 1");
        check(s.wave_lifetime_ticks()==static_cast<unsigned>(map.header[4])*100U,"map2-10 wave lifetime is header[4]*100 ticks (0x410590/0x45cf90)");
        for(unsigned i=0;i<100;++i)s.tick({});
        std::vector<std::uint16_t> still_first;
        for(const auto& p:s.pickups())if(p.enabled)still_first.push_back(p.spawn.star_id);
        check(still_first.size()==1&&still_first[0]==1,"wave 1 remains active after 1.0s (not 10x shortened)");
        for(unsigned i=100;i<s.wave_lifetime_ticks();++i)s.tick({});
        std::vector<std::uint16_t> second_wave;
        for(const auto& p:s.pickups())if(p.enabled)second_wave.push_back(p.spawn.star_id);
        check(second_wave.size()==1&&second_wave[0]==2,"expired wave 1 advances to coin order 2");

        std::string reference;
        for(const unsigned hz:{30U,60U,100U,120U,144U}) {
            ag::LevelSession r(assets,map,objects,"data/maps/map2-10.map");
            ag::SimulationClock clock;std::uint64_t prev=0;
            for(std::uint64_t frame=1;r.hero().state().tick<200;++frame) {
                const auto now=frame*1000000000ULL/hz;auto n=clock.advance(now-prev);prev=now;
                while(n--&&r.hero().state().tick<200)r.tick(ag::demonstration_input(r.hero().state().tick));
            }
            const auto row=r.trace_row();
            if(reference.empty())reference=row;else check(row==reference,"map2-10 deterministic across 5 render rates");
        }
    }

    // Check multi-level save/restore on map1-2.map (v2 format).
    {
        const auto map=ag::read_map(assets.read("data/maps/map1-2.map"),"data/maps/map1-2.map");
        const auto objects=ag::decode_object_scene(map);
        ag::LevelSession s(assets,map,objects,"data/maps/map1-2.map");
        for(int i=0;i<50;++i)s.tick(ag::demonstration_input(s.hero().state().tick));
        auto saved=s.save_progress();
        saved.total_stars=3;saved.completed_levels={"1-1"};
        const auto bytes=ag::encode_save(saved);
        check(bytes[8]==2,"map1-2 save emits v2");
        const auto decoded=ag::decode_save(bytes);
        ag::LevelSession restored(assets,map,objects,"data/maps/map1-2.map");
        restored.restore_progress(decoded);
        check(restored.save_progress().map_path=="data/maps/map1-2.map","map1-2 save/restore roundtrip");
    }
}
}
int main(int argc,char** argv) {
    try{unit();if(argc>1)corpus(argv[1]);std::cout<<"level catalog checks="<<checks<<" PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
