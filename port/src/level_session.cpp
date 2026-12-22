#include "alexgordon/level_session.hpp"
#include "alexgordon/object_contacts.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <cstring>
#include <filesystem>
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
    if(definition.kind==12)++state.lives;
    if(definition.kind==13)state.health=std::clamp(state.health+1.f,0.f,state.maximum_health);
    // 0x47dc60: timed powerups (freeze=10s, sleep=10s, lava_boots=15s, ice_boots=15s).
    if(definition.kind==14)state.freeze_ms=10000;
    if(definition.kind==15)state.sleep_ms=10000;
    if(definition.kind==16)state.lava_boots_ms=15000;
    if(definition.kind==17)state.ice_boots_ms=15000;
    if(definition.kind==18) {
        ++state.stars;
        // 0x47dc60 assembly (0x47dcc3..0x47dcf0): static stars update a bit
        // using the low5 identity bits. Keep it in memory until B6 portable saves.
        state.star_bits|=std::uint32_t{1}<<(star_id&31);
    }
}
LevelSession::LevelSession(const AssetSource& assets,const MapFile& map,const ObjectScene& objects,const std::string& path)
    :definitions_(assets),checkpoint_definitions_(assets),turtle_definitions_(assets),jumpad_definitions_(assets),
     enemy_definitions_(assets),
     hazard_definitions_(assets),
     hero_(assets,map,objects.scene,path),
     map_path_(path),collection_goal_mode_(map.header[1]!=0),
     bonus_duration_ticks_((static_cast<unsigned>(map.header[2])|(static_cast<unsigned>(map.header[3])<<8))*100U),
     wave_spawn_count_(map.header[5]),
     wave_lifetime_ticks_(map.header[4]?static_cast<unsigned>(map.header[4])*100U:1000U),
     width_(map.width),height_(map.height) {
    save_supported_=true;
    auto content=assets.read(path);const auto wrf=assets.read(std::filesystem::path(path).replace_extension(".wrf").generic_string());
    const auto map_size=content.size();for(unsigned n=0;n<8;++n)content.push_back(static_cast<std::uint8_t>(std::uint64_t(map_size)>>(8*n)));
    content.insert(content.end(),wrf.begin(),wrf.end());save_content_=save_fingerprint(content);
    combat_parameters_=read_turtle_combat(read_ini(assets.read("data/objects/turtle/turtle.ini")));
    instance_count_=objects.scene.instances.size();map_flags_=map.header[0];
    if(objects.links.size()!=objects.scene.instances.size() || objects.prototype_flags.size()!=objects.scene.prototypes.size())
        throw std::runtime_error("Object scene link/flag count mismatch");
    // 0x40c6d0: unit-parallax grid count floor(extent/256)+1. Original
    // indices are bytes; reject larger grids as portable policy.
    columns_=static_cast<int>(width_/256)+1;rows_=static_cast<int>(height_/256)+1;
    if(columns_>255 || rows_>255)throw std::runtime_error("B5c1 grid exceeds byte indices");
    half_x_=columns_*256/2;half_y_=rows_*256/2;cells_.resize(static_cast<std::size_t>(columns_*rows_));
    pickup_for_instance_.resize(objects.scene.instances.size());
    checkpoint_for_instance_.resize(objects.scene.instances.size());
    turtle_for_instance_.resize(objects.scene.instances.size());
    entrance_for_instance_.resize(objects.scene.instances.size());
    const auto validate=[&](std::size_t index,bool hero) {
        const auto& instance=objects.scene.instances.at(index);const auto& link=objects.links.at(index);
        const auto flags=objects.prototype_flags.at(instance.prototype_index);
        const bool parent_ok=instance.header->parent_ref
            ?(link.parent&&objects.scene.instances.at(*link.parent).type==100)
            :!link.parent;
        if(!instance.header || !parent_ok || !link.layer ||
           objects.scene.layers.at(*link.layer).parallax!=std::array<float,2>{1,1} || instance.geometry[6]!=0 ||
           !(flags&1) || !(flags&8) || (flags&0x1000) || static_cast<bool>(flags&2)!=hero)
            throw std::runtime_error("Unsupported B5c1 parent/layer/solid/registration configuration");
    };
    validate(hero_.instance_index(),true);
    for(const auto& spawn:decode_pickup_spawns(objects)) {
        validate(spawn.original_index,false);
        SessionPickup p;p.spawn=spawn;p.original_index=spawn.original_index;p.position={spawn.x,spawn.y};
        p.layer=*objects.links[spawn.original_index].layer;
        max_pickup_score_+=definitions_.definition(spawn.kind).score;
        pickup_for_instance_[spawn.original_index]=pickups_.size();pickups_.push_back(p);
    }
    for(const auto& spawn:decode_checkpoint_spawns(objects)) {
        validate(spawn.original_index,false);
        SessionCheckpoint p;p.spawn=spawn;p.original_index=spawn.original_index;p.position={spawn.x,spawn.y};
        p.layer=*objects.links[spawn.original_index].layer;
        checkpoint_for_instance_[spawn.original_index]=checkpoints_.size();checkpoints_.push_back(p);
    }
    for(const auto& spawn:decode_turtle_spawns(objects,true)) {
        validate(spawn.original_index,false);
        SessionTurtle p;p.spawn=spawn;p.original_index=spawn.original_index;p.position=spawn.position;
        p.layer=*objects.links[spawn.original_index].layer;
        turtle_for_instance_[spawn.original_index]=turtles_.size();turtles_.push_back(p);
    }
    for(const auto& spawn:decode_entrance_spawns(objects)) {
        if(!entrance_definitions_)entrance_definitions_=std::make_unique<EntranceDefinitions>(assets);
        SessionEntrance e;e.spawn=spawn;
        e.door.original_index=spawn.entrance;e.flag.original_index=spawn.flag;
        e.door.position={spawn.door_geometry[0],spawn.door_geometry[1]};
        e.flag.position={spawn.stick_geometry[0],spawn.stick_geometry[1]};
        e.door.layer=spawn.entrance_layer;e.flag.layer=spawn.flag_layer;
        e.door_image=load_map_image(assets,spawn.door_path).image;
        e.stick_image=load_map_image(assets,spawn.stick_path).image;
        e.alpha_cells=entrance_alpha_cells(*e.door_image);
        entrance_for_instance_[spawn.entrance]=entrances_.size();
        entrance_for_instance_[spawn.flag]=entrances_.size();entrances_.push_back(std::move(e));
    }
    // Mixed actors enter each cell in original instance order, not family order.
    for(std::size_t id=0;id<objects.scene.instances.size();++id) {
        if(!pickup_for_instance_[id] && !checkpoint_for_instance_[id] && !turtle_for_instance_[id] && !entrance_for_instance_[id])continue;
        auto& p=actor(id);const auto& instance=objects.scene.instances[id];
        if((instance.geometry_present&0x3c)!=0x3c || instance.geometry[4]<=0 || instance.geometry[5]<=0)
            throw std::runtime_error("Actor requires authored local bounds");
        p.authored_bounds={instance.geometry[2],instance.geometry[3],instance.geometry[4],instance.geometry[5]};
        // 0x407ea0: outward integer bounds, then centered-grid clamping.
        float left=p.position.x+p.authored_bounds.x;float top=p.position.y+p.authored_bounds.y;
        float right=p.position.x+(p.authored_bounds.x+p.authored_bounds.width);
        float bottom=p.position.y+(p.authored_bounds.y+p.authored_bounds.height);
        if(const auto n=entrance_for_instance_[id]) {
            // Folder discovery registers both children when either is visible;
            // use their union for grid discovery, OR of rectangles for activity.
            const auto& e=entrances_[*n];
            for(const auto& g:{e.spawn.door_geometry,e.spawn.stick_geometry}) {
                left=std::min(left,g[0]+g[2]);top=std::min(top,g[1]+g[3]);
                right=std::max(right,g[0]+g[2]+g[4]);bottom=std::max(bottom,g[1]+g[3]+g[5]);
            }
        }
        // cEnemyUnit virtual+0x7c (0x4409d0) includes signed patrol extent.
        if(const auto n=turtle_for_instance_[id]) {
            left+=std::min(0,static_cast<int>(turtles_[*n].spawn.distance));
            right+=std::max(0,static_cast<int>(turtles_[*n].spawn.distance));
        }
        p.cells={cell(std::floor(left),true),cell(std::floor(top),false),
            cell(std::ceil(right),true),cell(std::ceil(bottom),false)};
        for(int y=p.cells[1];y<=p.cells[3];++y)for(int x=p.cells[0];x<=p.cells[2];++x)
            cells_[static_cast<std::size_t>(y*columns_+x)].push_back(id);
    }
    if(wave_spawn_count_>0) {
        wave_order_.resize(pickups_.size());
        for(std::size_t i=0;i<pickups_.size();++i)wave_order_[i]=i;
        std::sort(wave_order_.begin(),wave_order_.end(),[&](std::size_t a,std::size_t b){
            if(pickups_[a].spawn.star_id!=pickups_[b].spawn.star_id)return pickups_[a].spawn.star_id<pickups_[b].spawn.star_id;
            return pickups_[a].original_index<pickups_[b].original_index;
        });
    }
    guidance_=std::make_unique<GuidanceSystem>(assets,objects);
    for(auto& sp:decode_jumpad_spawns(assets,objects)) {JumpadState st;st.spawn=std::move(sp);jumpads_.push_back(std::move(st));}
    jumpad_backs_=decode_jumpad_back_spawns(assets,objects);
    for(auto& sp:decode_elevator_spawns(assets,objects)) {ElevatorState st;st.spawn=std::move(sp);elevators_.push_back(std::move(st));}
    for(auto& sp:decode_fall_surface_spawns(assets,objects)) {FallSurfaceState st;st.spawn=std::move(sp);fall_surfaces_.push_back(std::move(st));}
    destroy_surfaces_=decode_destroy_surfaces(assets,objects,crack_image_);
    for(auto& sp:decode_box_spawns(assets,objects)) {BoxState st;st.spawn=std::move(sp);boxes_.push_back(std::move(st));}
    stairs_=decode_stair_chains(assets,objects);
    for(auto& sp:decode_warrior_spawns(objects)){WarriorEnemyState st;st.spawn=std::move(sp);warriors_.push_back(std::move(st));}
    for(auto& sp:decode_fish_warrior_spawns(objects)){FishWarriorState st;st.spawn=std::move(sp);fish_warriors_.push_back(std::move(st));}
    for(auto& sp:decode_bomb_bird_spawns(objects)){BombBirdState st;st.spawn=std::move(sp);bomb_birds_.push_back(std::move(st));}
    spikes_=decode_spikes(assets,objects);
    for(auto& sp:decode_press_units(assets,objects)){PressUnitState st;st.spawn=std::move(sp);press_units_.push_back(std::move(st));}
    for(auto& sp:decode_traps(assets,objects)){TrapState st;st.spawn=std::move(sp);traps_.push_back(std::move(st));}
    lose_triggers_=decode_lose_triggers(objects);
    for(auto& sp:decode_rolling_hazards(assets,objects)){RollingHazardState st;st.spawn=std::move(sp);rolling_hazards_.push_back(std::move(st));}
    for(auto& sp:decode_mines(objects)){MineState st;st.spawn=std::move(sp);mines_.push_back(std::move(st));}
    effects_=std::make_unique<EffectsScene>(assets,objects);
    reset();
}
SessionActor& LevelSession::actor(std::size_t id) {
    if(id>=instance_count_)return drops_.at(id-instance_count_);
    if(const auto n=entrance_for_instance_.at(id))return id==entrances_[*n].spawn.entrance?entrances_[*n].door:entrances_[*n].flag;
    if(const auto n=pickup_for_instance_.at(id))return pickups_.at(*n);
    if(const auto n=turtle_for_instance_.at(id))return turtles_.at(*n);
    return checkpoints_.at(checkpoint_for_instance_.at(id).value());
}
const SessionActor& LevelSession::actor(std::size_t id) const {
    if(id>=instance_count_)return drops_.at(id-instance_count_);
    if(const auto n=entrance_for_instance_.at(id))return id==entrances_[*n].spawn.entrance?entrances_[*n].door:entrances_[*n].flag;
    if(const auto n=pickup_for_instance_.at(id))return pickups_.at(*n);
    if(const auto n=turtle_for_instance_.at(id))return turtles_.at(*n);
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
    guidance_->reset();
    hero_.reset();state_={};state_.respawn_position=hero_.state().position;
    if(hero_.state().swimming)state_.air=state_.maximum_air;
    events_.clear();checkpoint_events_.clear();lifecycle_events_.clear();retry_requested_=false;
    checkpoint_rng_=1;registered_={hero_.instance_index()};
    bonus_ticks_remaining_=bonus_duration_ticks_;
    wave_cursor_=0;wave_active_count_=0;wave_ticks_remaining_.assign(pickups_.size(),0);
    wave_age_ticks_.assign(pickups_.size(),0);
    for(auto& p:pickups_) {
        p.enabled=(wave_spawn_count_==0);p.active=false;p.registered=false;
        p.animation.select(definitions_.definition(p.spawn.kind).animation,true,false,true);
    }
    for(auto& p:checkpoints_) {
        p.enabled=true;p.active=false;p.registered=false;p.activated=false;
        p.animation.select(checkpoint_definitions_.clip(0),true,false,true);
    }
    turtle_rng_=1;drop_rng_=drop_kind_rng_=1;drops_.clear();combat_events_.clear();
    selected_entrance_.reset();completion_events_.clear();
    for(auto& e:entrances_) {
        e.door.enabled=e.flag.enabled=true;e.door.active=e.flag.active=false;e.door.registered=e.flag.registered=false;
        e.simulation.reset(e.alpha_cells);e.presentation.reset();e.flag.animation.select(entrance_definitions_->flag,true,false,true);
    }
    const CollisionWorld construction_world(std::vector<CollisionSegment>{});
    for(auto& p:turtles_) {
        p.enabled=true;p.active=false;p.registered=false;p.offscreen_ticks=0;
        // Portable inspectable construction state. Each actual activation below
        // performs original reset using the session stream; no hidden RNG draw.
        std::uint32_t scratch=1;p.simulation.reset(p.spawn,turtle_definitions_,construction_world,scratch);
        p.position=p.spawn.position;
    }
    fall_rng_=1;
    platform_sounds_.clear();
    enemy_sounds_.clear();
    positioned_sounds_.clear();
    for(auto& j:jumpads_)reset_jumpad(j,jumpad_definitions_);
    for(auto& e:elevators_)reset_elevator(e);
    for(auto& f:fall_surfaces_)reset_fall_surface(f);
    hero_.mutable_collision_world().reset_segment_flags();
    for(auto& g:destroy_surfaces_)reset_destroy_surface_group(g);
    for(auto& b:boxes_)reset_box(b);
    for(auto& s:stairs_)reset_stair_chain(s);
    climb_cooldown_=0;
    rope_attach_={};
    enemy_rng_=1;
    bullets_.clear();
    enemy_sounds_.clear();
    for(auto& w:warriors_)reset_warrior(w,enemy_definitions_,construction_world,enemy_rng_);
    for(auto& f:fish_warriors_)reset_fish_warrior(f,enemy_definitions_);
    for(auto& b:bomb_birds_)reset_bomb_bird(b,enemy_definitions_,static_cast<float>(width_));
    hazard_sounds_.clear();
    for(auto& p:press_units_)reset_press_unit(p);
    for(auto& t:traps_)reset_trap(t);
    for(auto& r:rolling_hazards_)reset_rolling_hazard(r);
    for(auto& m:mines_)reset_mine(m,hazard_definitions_);
    if(effects_)effects_->reset();
    discover(camera());
}
// Portable checkpoint continuation; original save semantics are not asserted.
PortableSave LevelSession::save_progress() const {
    if(!save_supported_||state_.phase!=SessionPhase::Playing||hero_.state().death_requested||state_.health<=0||!state_.lives)
        throw std::runtime_error("Save requires a living normal map1-1 session");
    PortableSave s;s.content=save_content_;s.map_path=map_path_;s.score=state_.score;s.collected=state_.collected;
    s.stars=state_.stars;s.star_bits=state_.star_bits;s.lives=state_.lives;s.health=state_.health;
    if(state_.checkpoint)s.checkpoint=static_cast<std::uint32_t>(*state_.checkpoint);
    if(wave_spawn_count_==0)for(const auto& p:pickups_)if(!p.enabled)s.pickups.push_back(static_cast<std::uint32_t>(p.original_index));
    for(const auto& p:checkpoints_)if(p.activated)s.checkpoints.push_back(static_cast<std::uint32_t>(p.original_index));
    for(const auto& t:turtles_)if(!t.enabled||t.simulation.state().phase==TurtlePhase::Defeated)s.turtles.push_back(static_cast<std::uint32_t>(t.original_index));
    for(const auto& w:warriors_)if(w.phase==WarriorPhase::Defeated)s.turtles.push_back(static_cast<std::uint32_t>(w.spawn.original_index));
    for(const auto& f:fish_warriors_)if(f.phase==FishPhase::Defeated)s.turtles.push_back(static_cast<std::uint32_t>(f.spawn.original_index));
    for(const auto& b:bomb_birds_)if(b.phase==BombBirdPhase::Defeated)s.turtles.push_back(static_cast<std::uint32_t>(b.spawn.original_index));
    std::sort(s.turtles.begin(),s.turtles.end());
    for(const auto& a:guidance_->secrets())if(!a.enabled)s.secrets.push_back(static_cast<std::uint32_t>(a.spawn.original_index));
    validate_progress(s);return s;
}
void LevelSession::validate_progress(const PortableSave& s) const {
    if(!save_supported_||s.content!=save_content_||s.map_path!=map_path_)throw std::runtime_error("Save belongs to different map/WRF content");
    (void)encode_save(s); // Shared scalar/list invariants, even for in-memory callers.
    const auto identities=[](const auto& ids,const auto& actors,const auto& identity) {
        for(auto id:ids)if(std::none_of(actors.begin(),actors.end(),[&](const auto& a){return identity(a)==id;}))
            throw std::runtime_error("Save identity does not belong to expected actor family");
    };
    const auto actor_id=[](const auto& p){return p.original_index;};
    identities(s.pickups,pickups_,actor_id);identities(s.checkpoints,checkpoints_,actor_id);
    for(auto id:s.turtles) {
        const bool ok=std::any_of(turtles_.begin(),turtles_.end(),[&](const auto& a){return a.original_index==id;}) ||
            std::any_of(warriors_.begin(),warriors_.end(),[&](const auto& a){return a.spawn.original_index==id;}) ||
            std::any_of(fish_warriors_.begin(),fish_warriors_.end(),[&](const auto& a){return a.spawn.original_index==id;}) ||
            std::any_of(bomb_birds_.begin(),bomb_birds_.end(),[&](const auto& a){return a.spawn.original_index==id;});
        if(!ok)throw std::runtime_error("Save identity does not belong to expected actor family");
    }
    identities(s.secrets,guidance_->secrets(),[](const auto& a){return a.spawn.original_index;});
    if(s.collected<s.pickups.size())throw std::runtime_error("Save pickup total is inconsistent");
    if(s.checkpoint==UINT32_MAX&&!s.checkpoints.empty())throw std::runtime_error("Save lacks latest activated checkpoint");
}
void LevelSession::restore_progress(const PortableSave& s) {
    validate_progress(s); // All untrusted-data rejection precedes mutation.
    reset();
    state_.score=s.score;state_.collected=s.collected;state_.stars=s.stars;state_.star_bits=s.star_bits;state_.lives=s.lives;
    for(auto& p:pickups_)if(std::binary_search(s.pickups.begin(),s.pickups.end(),p.original_index))p.enabled=false;
    for(auto& p:checkpoints_)if(std::binary_search(s.checkpoints.begin(),s.checkpoints.end(),p.original_index)) {
        p.activated=true;p.animation.select(checkpoint_definitions_.clip(2),false,false,true);
        if(p.original_index==s.checkpoint){state_.checkpoint=p.original_index;state_.respawn_position=p.position;}
    }
    for(auto& t:turtles_)if(std::binary_search(s.turtles.begin(),s.turtles.end(),t.original_index)) {
        t.simulation.defeat();t.enabled=false;
    }
    for(auto& w:warriors_)if(std::binary_search(s.turtles.begin(),s.turtles.end(),w.spawn.original_index)) {
        w.phase=WarriorPhase::Defeated;w.position.y=static_cast<float>(height_)+200.0f;
    }
    for(auto& f:fish_warriors_)if(std::binary_search(s.turtles.begin(),s.turtles.end(),f.spawn.original_index)) {
        f.phase=FishPhase::Defeated;f.position.y=static_cast<float>(height_)+200.0f;
    }
    for(auto& b:bomb_birds_)if(std::binary_search(s.turtles.begin(),s.turtles.end(),b.spawn.original_index)) {
        b.phase=BombBirdPhase::Defeated;b.active=false;
    }
    guidance_->restore_secrets(s.secrets);
    hero_.respawn(state_.respawn_position,state_);state_.health=s.health;
    // Rebuild registration at the resume location without constructor-camera residue.
    registered_={hero_.instance_index()};
    for(auto& p:pickups_){p.active=false;p.registered=false;}
    for(auto& p:checkpoints_){p.active=false;p.registered=false;}
    for(auto& t:turtles_){t.active=false;t.registered=false;}
    for(auto& e:entrances_){e.door.active=e.flag.active=false;e.door.registered=e.flag.registered=false;}
    discover(camera());
}
bool LevelSession::request_retry() {
    if(state_.phase!=SessionPhase::AwaitingRetry || retry_requested_)return false;
    retry_requested_=true;return true;
}
void LevelSession::discover(const Camera& view) {
    // 0x409650 uses default x87 nearest-even conversion for viewport center;
    // activity below retains the unrounded float viewport (0x409f70).
    const double x=nearest_even(static_cast<float>(view.center_x())),y=nearest_even(static_cast<float>(view.center_y()));
    const std::array<int,4> visible{cell(x-400,true),cell(y-300,false),cell(x+400,true),cell(y+300,false)};
    // 0x40a100 retains active enabled objects until their activity clears;
    // outside grid cells, inactive/disabled spatial objects lose registration.
    registered_.erase(std::remove_if(registered_.begin(),registered_.end(),[&](std::size_t id){
        if(id==hero_.instance_index()||id>=instance_count_)return false;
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
            if(id<instance_count_&&entrance_for_instance_[id]) {
                const auto& e=entrances_[*entrance_for_instance_[id]];
                if(id==e.spawn.flag)continue; // Flag category0 (0x40df40), no callbacks.
                bodies.push_back({id,e.door.position,{},e.spawn.contact_bounds,true,8,0,0,e.door.enabled,e.door.active});
                continue;
            }
            if(id<instance_count_ && turtle_for_instance_[id]) {
                const auto& t=turtles_[*turtle_for_instance_[id]];const auto& s=t.simulation.state();
                const auto& c=t.simulation.animation().clip();
                const bool alive=s.phase!=TurtlePhase::Defeated;
                bodies.push_back({id,s.position,s.velocity,{static_cast<float>(c.bounds_x),static_cast<float>(c.bounds_y),
                    static_cast<float>(c.bounds_width),static_cast<float>(c.bounds_height)},true,
                    static_cast<std::uint16_t>(alive?4:0),static_cast<std::uint16_t>(alive?0x72:0),
                    static_cast<std::uint16_t>(alive?0x72:0),t.enabled,t.active});continue;
            }
            const auto& p=actor(id);const auto& c=p.animation.clip();
            const auto velocity=id>=instance_count_?drops_[id-instance_count_].motion.velocity:CollisionVec{};
            bodies.push_back({id,p.position,velocity,{static_cast<float>(c.bounds_x),static_cast<float>(c.bounds_y),
                static_cast<float>(c.bounds_width),static_cast<float>(c.bounds_height)},true,
                static_cast<std::uint16_t>(p.enabled?8:0),0,0,p.enabled,p.active});
        }
    }
    for(const auto& event:query_object_contacts(bodies)) {
        // Supported callbacks target the hero. Counterpart callback comes
        // first; hero callback is inert for these supported counterpart types.
        // Their physical-response masks are disjoint from each other.
        if(event.outer!=hero_.instance_index()&&event.counterpart!=hero_.instance_index())continue;
        const auto id=event.outer==hero_.instance_index()?event.counterpart:event.outer;
        if(id>=instance_count_) {
            auto& d=drops_.at(id-instance_count_);
            if(drop_contact(d.motion)) {
                apply_pickup(state_,definitions_.definition(d.motion.kind),0);d.enabled=false;
                events_.push_back({id,d.motion.kind,0,d.motion.position});
            }
            continue;
        }
        if(const auto n=entrance_for_instance_[id]) {
            auto& e=entrances_[*n];
            // 0x43a845..0x43a85a: counterpart then outer callback. With
            // hero first, entrance activates flag BEFORE hero stores context.
            e.simulation.contact(1001);
            if(hero_.begin_win()){selected_entrance_=*n;state_.phase=SessionPhase::Winning;retry_requested_=false;}
            continue;
        }
        if(const auto n=turtle_for_instance_[id]) {
            auto& t=turtles_[*n];if(!t.enabled||t.simulation.state().phase==TurtlePhase::Defeated)continue;
            // Earlier callbacks may have changed the hero animation/velocity.
            const auto& hs=hero_.state();const auto& hc=hero_.animation().clip();const auto& tc=t.simulation.animation().clip();
            const auto outcome=turtle_contact(t.simulation.state().position,
                {static_cast<float>(tc.bounds_x),static_cast<float>(tc.bounds_y),static_cast<float>(tc.bounds_width),static_cast<float>(tc.bounds_height)},
                hs,{static_cast<float>(hc.bounds_x),static_cast<float>(hc.bounds_y),static_cast<float>(hc.bounds_width),static_cast<float>(hc.bounds_height)},combat_parameters_);
            if(state_.freeze_ms>0) {
                // 0x440bf0: touching a frozen enemy defeats it immediately with no hero damage.
                CombatEvent e;e.turtle=id;e.defeated=true;e.position=t.simulation.state().position;
                if(t.simulation.defeat())e.drops=spawn_drops(t);
                combat_events_.push_back(e);continue;
            }
            if(state_.sleep_ms>0&&!outcome.defeat)continue; // 0x440bf0: sleeping enemy deals no side damage.
            CombatEvent e;e.turtle=id;e.defeated=outcome.defeat;e.position=t.simulation.state().position;
            if(outcome.defeat) {
                if(t.simulation.defeat())e.drops=spawn_drops(t);
                hero_.bounce(combat_parameters_.bounce_velocity,combat_parameters_.bounce_ms);
            } else e.hero_damaged=hero_.damage(state_,outcome.damage);
            combat_events_.push_back(e);continue;
        }
        if(const auto n=checkpoint_for_instance_.at(id)) {
            auto& p=checkpoints_[*n];
            if(activate_checkpoint(p.animation,p.activated,1001,checkpoint_definitions_)) {
                state_.respawn_position=p.position;state_.checkpoint=id;
                checkpoint_events_.push_back({id,p.position});
            }
            continue;
        }
        const auto pickup_index=*pickup_for_instance_.at(id);
        auto& p=pickups_.at(pickup_index);
        if(!p.enabled)continue;
        apply_pickup(state_,definitions_.definition(p.spawn.kind),p.spawn.star_id);
        events_.push_back({id,p.spawn.kind,p.spawn.star_id,p.position});p.enabled=false;
        if(wave_spawn_count_>0) {
            if(wave_active_count_>0)--wave_active_count_;
            wave_ticks_remaining_[pickup_index]=0;
        }
    }
}
unsigned LevelSession::spawn_drops(const SessionTurtle& t) {
    const auto& c=t.simulation.animation().clip();const auto p=t.simulation.state().position;
    const auto states=turtle_drops({p.x+c.bounds_x+c.bounds_width*.5f,p.y+c.bounds_y+c.bounds_height*.5f},
        combat_parameters_,state_.lives,state_.health,drop_rng_,drop_kind_rng_);
    for(const auto& motion:states) {
        SessionDrop d;d.original_index=instance_count_+drops_.size();d.position=motion.position;d.layer=t.layer;d.motion=motion;
        d.animation.select(definitions_.definition(motion.kind).animation,true,false,true);
        drops_.push_back(d);
    }
    return static_cast<unsigned>(states.size());
}
void LevelSession::tick_entrances(const Camera& view) {
    const auto v=viewport_bounds(view);
    for(auto& e:entrances_) {
        const auto visible=[&](const auto& g){return g[0]+g[2]<v.right&&g[0]+g[2]+g[4]>v.left&&
            g[1]+g[3]<v.bottom&&g[1]+g[3]+g[5]>v.top;};
        // 0x405920/0x409600: parent activity is OR of children's visibility.
        const bool active=(e.door.registered||e.flag.registered)&&
            (visible(e.spawn.door_geometry)||visible(e.spawn.stick_geometry));
        e.door.active=e.flag.active=active;
        if(active){e.simulation.tick_entrance();e.presentation.tick(e.simulation.state(),e.spawn.door_geometry);e.simulation.tick_flag(e.flag.animation);}
    }
}
void LevelSession::finish_bonus_level(BonusEndReason reason) {
    // Binary-verified 0x47b9b0 (dlgBonusComplete): max 30 stars; -10 penalty on timeout (end_state 4) or death (end_state 1).
    state_.bonus_end_reason=reason;
    const unsigned penalty=(reason==BonusEndReason::Timeout||reason==BonusEndReason::Died)?10U:0U;
    const unsigned max_award=30U-penalty;
    if(max_pickup_score_>0) {
        if(state_.score>max_pickup_score_) {
            state_.stars=max_award;
        } else {
            state_.stars=static_cast<std::uint32_t>(std::lround(
                (static_cast<double>(max_award)*static_cast<double>(state_.score))/static_cast<double>(max_pickup_score_)));
        }
    }
    state_.phase=SessionPhase::Completed;
    completion_events_.push_back({0,0});
}
void LevelSession::advance_lifecycle() {
    if(state_.phase==SessionPhase::Playing&&hero_.state().death_requested) {
        state_.phase=SessionPhase::Dying;lifecycle_events_.push_back(LifecycleEvent::Death);
    }
    if(state_.phase==SessionPhase::Dying&&hero_.state().death_complete) {
        if(collection_goal_mode_) {
            // 0x4126b0 line 424 / 0x47b9b0: dying in a bonus level does NOT subtract a life; ends bonus with -10 star penalty.
            finish_bonus_level(BonusEndReason::Died);
            return;
        }
        // 0x412b67 invokes the life setter DURING hero movement, before
        // contact callbacks. An entrance contact later in that same tick must
        // not erase this already-consumed life or its notice.
        if(state_.lives)--state_.lives;
        if(state_.lives){state_.phase=SessionPhase::AwaitingRetry;lifecycle_events_.push_back(LifecycleEvent::LifeLost);}
        else {state_.phase=SessionPhase::GameOver;lifecycle_events_.push_back(LifecycleEvent::GameOver);}
    }
}
void LevelSession::tick(const HeroInput& input) {
    tick(input,camera());
}
void LevelSession::tick(const HeroInput& input,const Camera& view) {
    if(view.zoom()!=1 || !std::isfinite(static_cast<float>(view.center_x())) || !std::isfinite(static_cast<float>(view.center_y())))
        throw std::runtime_error("B5c1 requires a finite unit-parallax viewport");
    events_.clear();checkpoint_events_.clear();lifecycle_events_.clear();combat_events_.clear();completion_events_.clear();
    platform_sounds_.clear();
    enemy_sounds_.clear();
    hazard_sounds_.clear();
    positioned_sounds_.clear();
    air_recharging_=false;
    const float prev_air=state_.air;
    guidance_->clear_events();
    // Portable terminal boundary replaces the B6 game-over menu transition.
    if(state_.phase==SessionPhase::GameOver||state_.phase==SessionPhase::Completed)return;
    // 0x47b020 line 191: decrement active powerup timers by 10 ms per tick.
    auto dec_timer=[](unsigned& ms){ms=(ms>=10U)?(ms-10U):0U;};
    dec_timer(state_.freeze_ms);
    dec_timer(state_.sleep_ms);
    dec_timer(state_.lava_boots_ms);
    dec_timer(state_.ice_boots_ms);
    const bool freeze_active=(state_.freeze_ms>0);
    const bool sleep_active=(state_.sleep_ms>0);
    if(wave_spawn_count_>0&&state_.phase==SessionPhase::Playing) {
        for(std::size_t i=0;i<pickups_.size();++i) {
            if(pickups_[i].enabled&&wave_ticks_remaining_[i]>0) {
                ++wave_age_ticks_[i];
                if(--wave_ticks_remaining_[i]==0){pickups_[i].enabled=false;if(wave_active_count_>0)--wave_active_count_;}
            }
        }
        if(wave_active_count_==0&&!wave_order_.empty()&&(!collection_goal_mode_||state_.collected<pickups_.size())) {
            std::size_t count=wave_spawn_count_;
            if(collection_goal_mode_)count=std::min(count,pickups_.size()-state_.collected);
            for(std::size_t k=0;k<count;++k) {
                const auto idx=wave_order_[wave_cursor_%wave_order_.size()];++wave_cursor_;
                auto& p=pickups_[idx];p.enabled=true;p.active=false;p.registered=false;
                p.animation.select(definitions_.definition(p.spawn.kind).animation,true,false,true);
                wave_ticks_remaining_[idx]=wave_lifetime_ticks_;wave_age_ticks_[idx]=0;++wave_active_count_;
            }
        }
    }
    discover(view);const auto v=viewport_bounds(view);
    for(const auto id:registered_)if(id!=hero_.instance_index()) {
        auto& p=actor(id);if(!p.enabled)continue;
        if(id<instance_count_&&entrance_for_instance_[id])continue; // Updated after hero movement, before contacts.
        if(id>=instance_count_) {
            auto& d=drops_[id-instance_count_];const auto& c=d.animation.clip();
            const auto pos=d.motion.position;
            const bool visible=pos.x+c.bounds_x<v.right&&pos.x+c.bounds_x+c.bounds_width>v.left&&
                pos.y+c.bounds_y<v.bottom&&pos.y+c.bounds_y+c.bounds_height>v.top;
            if(visible)d.offscreen_ticks=0;else if(d.offscreen_ticks<500)++d.offscreen_ticks;
            d.active=d.offscreen_ticks<500;
            if(d.active){d.animation.tick();drop_movement(d.motion,map_flags_);d.enabled=d.motion.enabled;}
            continue;
        }
        const auto& b=p.authored_bounds;
        if(const auto n=turtle_for_instance_[id]) {
            auto& t=turtles_[*n];const auto current=t.simulation.state().position;
            // 0x4409d0 unions patrol bounds with initial/current image bounds.
            const float left=std::min(t.spawn.position.x+std::min(0,static_cast<int>(t.spawn.distance)),current.x)+b.x;
            const float right=std::max(t.spawn.position.x+std::max(0,static_cast<int>(t.spawn.distance)),current.x)+b.x+b.width;
            const float top=std::min(t.spawn.position.y,current.y)+b.y;
            const float bottom=std::max(t.spawn.position.y,current.y)+b.y+b.height;
            const bool visible=left<v.right && right>v.left && top<v.bottom && bottom>v.top;
            if(visible)t.offscreen_ticks=0;else ++t.offscreen_ticks;
            const bool active=visible || t.offscreen_ticks<700;
            if(active && !t.active) {
                t.simulation.reset(t.spawn,turtle_definitions_,hero_.collision_world(),turtle_rng_);
                t.step_sound_ms=turtle_definitions_.step_sound_offset_ms();
            }
            t.active=active;
            if(active && !freeze_active && !sleep_active) {
                t.simulation.movement(turtle_definitions_,hero_.collision_world(),turtle_rng_);
                if(t.simulation.state().phase==TurtlePhase::Move &&
                   turtle_definitions_.step_sound_period_ms()>0 &&
                   !turtle_definitions_.step_sound_name().empty()) {
                    t.step_sound_ms+=10;
                    if(t.step_sound_ms>=turtle_definitions_.step_sound_period_ms()) {
                        t.step_sound_ms-=turtle_definitions_.step_sound_period_ms();
                        positioned_sounds_.push_back({turtle_definitions_.step_sound_name(),t.simulation.state().position});
                        enemy_sounds_.push_back(turtle_definitions_.step_sound_name());
                    }
                }
            }
            if(t.simulation.state().phase==TurtlePhase::Defeated) {
                // 0x44f607..0x44f643 checks the CURRENT image rectangle,
                // not the initial/current/patrol union used for activity.
                const auto& c=t.simulation.animation().clip();const auto pos=t.simulation.state().position;
                const float x=pos.x+(t.simulation.state().direction>0?
                    c.flip_dx+2*c.bounds_x+c.bounds_width-c.sprite_x-c.frame_width():c.sprite_x);
                const float y=pos.y+c.sprite_y;
                if(!active||!(x<v.right&&x+c.frame_width()>v.left&&y<v.bottom&&y+c.frame_height()>v.top))t.enabled=false;
            }
            continue;
        }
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
    const bool ready=selected_entrance_&&entrances_[*selected_entrance_].simulation.state().phase==EntrancePhase::Open;
    for(auto& j:jumpads_) {
        tick_jumpad(j,jumpad_definitions_);
        if(j.spawn.folder_index) {
            // 0x4710b0: propagate angle (+0x24) and vertex offsets (+0x228..+0x244) to sibling cJumpadBack (209).
            for(auto& jb:jumpad_backs_) {
                if(jb.folder_index&&*jb.folder_index==*j.spawn.folder_index) {
                    jb.angle_degrees=j.angle_degrees;
                    jb.vertex_offsets=j.vertex_offsets;
                }
            }
        }
    }
    const auto push_positioned=[&](std::vector<std::string>& vec,std::size_t before,CollisionVec pos) {
        for(std::size_t i=before;i<vec.size();++i)positioned_sounds_.push_back({vec[i],pos});
    };
    for(auto& e:elevators_) {
        const auto before=platform_sounds_.size();
        tick_elevator(e,platform_sounds_);
        push_positioned(platform_sounds_,before,e.position);
    }
    for(auto& f:fall_surfaces_) {
        std::string snd;
        tick_fall_surface(f,static_cast<float>(height_),fall_rng_,snd);
        if(!snd.empty()){positioned_sounds_.push_back({snd,f.position});platform_sounds_.push_back(std::move(snd));}
    }
    for(auto& g:destroy_surfaces_) {
        const bool was_destroyed=g.destroyed;
        std::string snd;
        tick_destroy_surface_group(g,snd);
        if(!was_destroyed&&g.destroyed&&!g.tiles.empty()) {
            // 0x4502b0 -> 0x40ba50: disable static WRF collision segments owned by the broken surface.
            float gx0=g.tiles.front().position.x+g.tiles.front().authored_bounds.x;
            float gy0=g.tiles.front().position.y+g.tiles.front().authored_bounds.y;
            float gx1=gx0+g.tiles.front().authored_bounds.width;
            float gy1=gy0+g.tiles.front().authored_bounds.height;
            for(const auto& tile:g.tiles) {
                const float tx0=tile.position.x+tile.authored_bounds.x,ty0=tile.position.y+tile.authored_bounds.y;
                gx0=std::min(gx0,tx0);gy0=std::min(gy0,ty0);
                gx1=std::max(gx1,tx0+tile.authored_bounds.width);
                gy1=std::max(gy1,ty0+tile.authored_bounds.height);
            }
            hero_.mutable_collision_world().disable_segments_in_bounds({gx0,gy0,gx1-gx0,gy1-gy0},6.0f);
        }
        if(!snd.empty()) {
            const CollisionVec pos=g.tiles.empty()?CollisionVec{}:g.tiles.front().position;
            positioned_sounds_.push_back({snd,pos});
            platform_sounds_.push_back(std::move(snd));
        }
    }
    for(std::size_t i=0;i<stairs_.size();++i) {
        // 0x475320: tick every chain; per-node held (+0x1f2) skips pinned nodes while tail swings freely.
        tick_stair_chain(stairs_[i]);
    }
    if(state_.phase==SessionPhase::Playing) {
        const auto& hclip=hero_.animation().clip();
        const CollisionBounds hero_hb{static_cast<float>(hclip.bounds_x),static_cast<float>(hclip.bounds_y),
            static_cast<float>(hclip.bounds_width),static_cast<float>(hclip.bounds_height)};
        for(auto& w:warriors_) {
            std::string snd;
            bool melee_hit=false;HeroDamage melee_dmg{};
            tick_warrior(w,enemy_definitions_,hero_.collision_world(),hero_.state(),hero_hb,
                         static_cast<float>(height_),enemy_rng_,bullets_,melee_hit,melee_dmg,snd,
                         freeze_active,sleep_active);
            if(melee_hit)hero_.damage(state_,melee_dmg);
            if(!snd.empty()){positioned_sounds_.push_back({snd,w.position});enemy_sounds_.push_back(std::move(snd));}
        }
        for(auto& f:fish_warriors_) {
            std::string snd;
            tick_fish_warrior(f,enemy_definitions_,hero_.collision_world(),hero_.state(),hero_hb,
                              static_cast<float>(height_),snd,freeze_active,sleep_active);
            if(!snd.empty()){positioned_sounds_.push_back({snd,f.position});enemy_sounds_.push_back(std::move(snd));}
        }
        for(auto& b:bomb_birds_) {
            std::string snd;
            tick_bomb_bird(b,enemy_definitions_,hero_.state(),static_cast<float>(width_),static_cast<float>(height_),
                           bullets_,snd,freeze_active,sleep_active);
            if(!snd.empty()){positioned_sounds_.push_back({snd,b.position});enemy_sounds_.push_back(std::move(snd));}
        }
        for(auto& bul:bullets_) {
            const bool was_enabled=bul.enabled;
            std::string snd;
            tick_bullet(bul,hero_.collision_world(),static_cast<float>(width_),static_cast<float>(height_),snd);
            if(!snd.empty()){positioned_sounds_.push_back({snd,bul.position});enemy_sounds_.push_back(std::move(snd));}
            if(was_enabled&&!bul.enabled&&bul.kind==BulletKind::Bomb&&effects_) {
                effects_->spawn_burst(ParticlePreset::BombExplosion,bul.position.x,bul.position.y,bul.layer,bul.owner_index);
            }
        }
        bullets_.erase(std::remove_if(bullets_.begin(),bullets_.end(),[](const BulletState& b){return !b.enabled;}),bullets_.end());
        const auto& hs=hero_.state();const auto& hc=hero_.animation().clip();
        const CollisionBounds hb_world{hs.position.x+static_cast<float>(hc.bounds_x),
            hs.position.y+static_cast<float>(hc.bounds_y),
            static_cast<float>(hc.bounds_width),static_cast<float>(hc.bounds_height)};
        const CollisionVec hcenter{hb_world.x+hb_world.width*0.5f,hb_world.y+hb_world.height*0.5f};
        for(auto& p:press_units_) {
            const auto before=hazard_sounds_.size();
            tick_press_unit(p,hazard_sounds_);
            push_positioned(hazard_sounds_,before,p.position);
        }
        for(auto& t:traps_) {
            bool hit=false;HeroDamage dmg{};
            const auto before=hazard_sounds_.size();
            tick_trap(t,hazard_definitions_,hero_.collision_world(),hcenter,hit,dmg,hb_world,hazard_sounds_);
            push_positioned(hazard_sounds_,before,t.spawn.position);
            if(hit)hero_.damage(state_,dmg);
            if(t.projectile.active&&effects_&&effects_->particles().active_particle_count()<256) {
                effects_->spawn_burst(ParticlePreset::TrapTrail,t.projectile.position.x,t.projectile.position.y,
                                      t.spawn.layer,t.spawn.original_index);
            }
        }
        for(auto& r:rolling_hazards_) {
            const bool was_enabled=r.enabled;
            const auto before=hazard_sounds_.size();
            tick_rolling_hazard(r,hero_.collision_world(),hcenter,hazard_sounds_);
            push_positioned(hazard_sounds_,before,r.position);
            if(was_enabled&&!r.enabled&&effects_) {
                effects_->spawn_burst(r.spawn.is_stone?ParticlePreset::StoneDebris:ParticlePreset::WoodDebris,
                                      r.position.x,r.position.y,r.spawn.layer,r.spawn.original_index);
            }
        }
        for(auto& m:mines_)tick_mine(m,hazard_definitions_);
        if(effects_) {
            effects_->tick(hs.position,hs.velocity,{static_cast<float>(hc.bounds_x),static_cast<float>(hc.bounds_y),
                static_cast<float>(hc.bounds_width),static_cast<float>(hc.bounds_height)});
        }
    }
    if(climb_cooldown_>0)--climb_cooldown_;
    const bool was_climbing=hero_.state().climbing;
    bool drove_rope=false;
    CollisionVec desired_rope_hand{};
    float impact_vy=0.0f;
    hero_.tick(input,state_,[&](const auto& h,const auto& clip){
        impact_vy=std::max(impact_vy,h.velocity.y);
        advance_lifecycle();tick_entrances(view);
        guidance_->tick(h.position,{static_cast<float>(clip.bounds_x),static_cast<float>(clip.bounds_y),
            static_cast<float>(clip.bounds_width),static_cast<float>(clip.bounds_height)},view);
        contacts(h,clip);
        const float hx0=h.position.x+clip.bounds_x,hy0=h.position.y+clip.bounds_y;
        const float hx1=hx0+clip.bounds_width,hy1=hy0+clip.bounds_height;
        const auto overlaps=[&](float px0,float py0,float px1,float py1){
            return hx1>px0&&hx0<px1&&hy1>py0&&hy0<py1;
        };
        const CollisionVec hero_center{(hx0+hx1)*0.5f,(hy0+hy1)*0.5f};
        const bool hero_can_jumpad=!h.climbing&&!h.death_requested&&!h.win_phase;
        for(auto& j:jumpads_) {
            if(jumpad_hero_can_trigger(j,jumpad_definitions_,hx0,hy0,hx1,hy1,h.velocity.y,hero_can_jumpad)) {
                CollisionVec imp;unsigned bms=0;std::string snd;
                if(trigger_jumpad(j,jumpad_definitions_,hero_center,imp,bms,snd)) {
                    hero_.launch(imp,bms);
                    if(!snd.empty()){positioned_sounds_.push_back({snd,j.position});platform_sounds_.push_back(std::move(snd));}
                }
            }
        }
        const auto break_box=[&](BoxState& b) {
            b.enabled=false;
            const float bx0=b.spawn.position.x+b.spawn.authored_bounds.x,by0=b.spawn.position.y+b.spawn.authored_bounds.y;
            const CollisionVec center{bx0+b.spawn.authored_bounds.width*.5f,by0+b.spawn.authored_bounds.height*.5f};
            for(const auto& motion:spawn_box_drops(center,state_.lives,state_.health,drop_rng_,drop_kind_rng_)) {
                SessionDrop d;d.original_index=instance_count_+drops_.size();d.position=motion.position;d.layer=b.spawn.layer;d.motion=motion;
                d.animation.select(definitions_.definition(motion.kind).animation,true,false,true);
                drops_.push_back(d);
            }
            positioned_sounds_.push_back({"BOX",b.spawn.position});
            platform_sounds_.emplace_back("BOX");
        };
        for(auto& b:boxes_) {
            if(!b.enabled)continue;
            const float bx0=b.spawn.position.x+b.spawn.authored_bounds.x,by0=b.spawn.position.y+b.spawn.authored_bounds.y;
            const float bx1=bx0+b.spawn.authored_bounds.width,by1=by0+b.spawn.authored_bounds.height;
            if(overlaps(bx0,by0,bx1,by1)) {
                // 0x456420: hero contact bounces hero (vy=-1.7f, 200ms) and spawns 5..9 box drops.
                hero_.bounce(1.7f,200);
                break_box(b);
                continue;
            }
            // 0x456420: also breaks on +0x6c == 0x80 / 0x10 (projectiles / rolling hazards).
            bool non_hero_hit=false;
            for(const auto& bul:bullets_) {
                if(!bul.enabled)continue;
                const float px0=bul.position.x-10.f,py0=bul.position.y-10.f,px1=bul.position.x+10.f,py1=bul.position.y+10.f;
                if(px1>bx0&&px0<bx1&&py1>by0&&py0<by1){non_hero_hit=true;break;}
            }
            if(!non_hero_hit) {
                for(const auto& r:rolling_hazards_) {
                    if(!r.active)continue;
                    const float rx0=r.position.x+r.spawn.authored_bounds.x,ry0=r.position.y+r.spawn.authored_bounds.y;
                    const float rx1=rx0+r.spawn.authored_bounds.width,ry1=ry0+r.spawn.authored_bounds.height;
                    if(rx1>bx0&&rx0<bx1&&ry1>by0&&ry0<by1){non_hero_hit=true;break;}
                }
            }
            if(non_hero_hit)break_box(b);
        }
        if(rope_attach_.chain_index) {
            if(!h.climbing||h.death_requested||h.win_phase||*rope_attach_.chain_index>=stairs_.size()) {
                // Hero jumped off (0x41da50) or died: transfer tangential swing velocity on vertical rope.
                if(!h.death_requested&&!h.win_phase&&*rope_attach_.chain_index<stairs_.size()) {
                    const auto& ch=stairs_[*rope_attach_.chain_index];
                    if(!ch.is_static_ladder&&ch.is_rope) {
                        const float tang_vx=std::cos(rope_attach_.angle)*rope_attach_.ang_vel*rope_attach_.dist;
                        hero_.add_velocity({std::clamp(tang_vx*1.5f+static_cast<float>(input.direction)*1.5f,-6.0f,6.0f),0.0f});
                    }
                }
                rope_attach_={};
                climb_cooldown_=25;
            } else {
                auto& chain=stairs_[*rope_attach_.chain_index];
                const auto anchor=chain.nodes.front().spawn_center();
                if(chain.is_static_ladder) {
                    const bool still_on=overlaps(chain.min_x,chain.min_y,chain.max_x,chain.max_y);
                    if(!still_on) {
                        hero_.set_climbing(false);
                        rope_attach_={};
                        climb_cooldown_=15;
                    } else {
                        const bool facing=input.direction!=0?(input.direction<0):h.facing_left;
                        hero_.drive_climb({static_cast<float>(input.direction)*2.0f,static_cast<float>(input.vertical)*2.5f},
                            "stair",facing,input.direction!=0||input.vertical!=0);
                    }
                } else if(chain.is_rope) {
                    // 0x41e010: vertical hanging rope climb + edge-triggered pendulum swing.
                    constexpr float kHalfPi=1.5707964f;
                    const float cur_dx=h.position.x-anchor.x;
                    const float cur_dy=(h.position.y+static_cast<float>(clip.bounds_y))-anchor.y;
                    if(std::hypot(cur_dx,cur_dy)>0.1f) {
                        rope_attach_.angle=std::clamp(std::atan2(cur_dx,cur_dy),-kHalfPi,kHalfPi);
                    }
                    rope_attach_.dist+=static_cast<float>(input.vertical)*1.5f;
                    if(rope_attach_.dist<0.0f||rope_attach_.dist>chain.total_length) {
                        hero_.set_climbing(false);
                        rope_attach_={};
                        climb_cooldown_=25;
                    } else {
                        rope_attach_.ang_vel*=0.97f;
                        rope_attach_.ang_acc*=0.986f;
                        if(rope_attach_.dist<=0.1f) {
                            rope_attach_.ang_vel=0.0f;
                            rope_attach_.ang_acc=0.0f;
                        } else if(input.direction!=0&&input.direction!=rope_attach_.prev_dir) {
                            const float len_scale=(chain.total_length<=50.0f||rope_attach_.dist<50.0f)
                                ?std::sin(std::clamp(rope_attach_.dist/50.0f,0.0f,1.0f)*kHalfPi)
                                :1.0f;
                            rope_attach_.ang_acc+=len_scale*static_cast<float>(input.direction)*0.02f;
                        }
                        rope_attach_.ang_acc-=(rope_attach_.angle*0.002f)/kHalfPi;
                        rope_attach_.ang_acc=std::clamp(rope_attach_.ang_acc,-0.06283186f,0.06283186f);
                        rope_attach_.ang_vel=std::clamp(rope_attach_.ang_vel,-0.31415927f,0.31415927f);
                        rope_attach_.angle=std::clamp(rope_attach_.angle,-kHalfPi,kHalfPi);
                        rope_attach_.ang_vel+=rope_attach_.ang_acc*0.014f;
                        rope_attach_.angle=std::clamp(rope_attach_.angle+rope_attach_.ang_vel,-kHalfPi,kHalfPi);
                        rope_attach_.prev_dir=input.direction;

                        const float target_hand_x=anchor.x+std::sin(rope_attach_.angle)*rope_attach_.dist;
                        const float target_hand_y=anchor.y+std::cos(rope_attach_.angle)*rope_attach_.dist;
                        desired_rope_hand={target_hand_x,target_hand_y};
                        drove_rope=true;
                        const CollisionVec vel{target_hand_x-h.position.x,
                            (target_hand_y-static_cast<float>(clip.bounds_y))-h.position.y};
                        const bool facing=input.direction!=0?(input.direction<0):h.facing_left;
                        hero_.drive_climb(vel,"v_rope",facing,input.vertical!=0);
                    }
                } else {
                    // 0x41e010 + 0x41da50: horizontal or diagonal rope traversal + sag + Up/Down detach.
                    if(input.vertical>0) {
                        hero_.set_climbing(false);
                        rope_attach_={};
                        climb_cooldown_=25;
                    } else if(input.vertical<0&&rope_attach_.prev_vertical>=0) {
                        // 0x41da50 LAB_0041dbd5: Up edge on horizontal/diagonal rope jumps off.
                        hero_.set_climbing(false);
                        hero_.bounce(3.0f,100);
                        rope_attach_={};
                        climb_cooldown_=25;
                    } else {
                        rope_attach_.prev_vertical=input.vertical;
                        rope_attach_.dist=std::clamp(h.position.x-anchor.x,0.0f,chain.total_length);
                        const bool diagonal=std::abs(chain.slope)>0.01f;
                        float delta=0.0f;
                        if(diagonal) {
                            rope_attach_.ang_vel=std::clamp(rope_attach_.ang_vel+chain.slope*0.1f,-5.0f,5.0f);
                            delta=rope_attach_.ang_vel+static_cast<float>(input.direction)*1.5f;
                        } else {
                            delta=static_cast<float>(input.direction)*1.5f;
                        }
                        rope_attach_.dist+=delta;
                        if(rope_attach_.dist<0.0f||rope_attach_.dist>chain.total_length) {
                            hero_.set_climbing(false);
                            rope_attach_={};
                            climb_cooldown_=25;
                        } else {
                            const float half_len=std::max(1.0f,chain.total_length*0.5f);
                            const float sag=(rope_attach_.dist>=half_len)
                                ?(1.0f-(rope_attach_.dist-half_len)/half_len)*30.0f
                                :(rope_attach_.dist/half_len)*30.0f;
                            const float target_hand_x=anchor.x+rope_attach_.dist;
                            const float target_hand_y=anchor.y+rope_attach_.dist*chain.slope+sag;
                            desired_rope_hand={target_hand_x,target_hand_y};
                            drove_rope=true;
                            const CollisionVec vel{target_hand_x-h.position.x,
                                (target_hand_y-static_cast<float>(clip.bounds_y))-h.position.y};
                            const bool facing=input.direction!=0?(input.direction<0):h.facing_left;
                            const bool moving=diagonal?(std::abs(delta)>0.01f):(input.direction!=0);
                            hero_.drive_climb(vel,diagonal?"d_rope":"h_rope",facing,moving);
                        }
                    }
                }
            }
        } else if(!h.climbing&&climb_cooldown_==0&&!h.death_requested&&!h.win_phase) {
            for(std::size_t ci=0;ci<stairs_.size();++ci) {
                const auto& s=stairs_[ci];
                if(s.nodes.size()<2)continue;
                const bool is_rope_obj=!s.is_static_ladder;
                if(!(input.vertical!=0||(is_rope_obj&&h.airborne)))continue;
                const float pad=is_rope_obj?6.0f:0.0f;
                if(!overlaps(s.min_x-pad,s.min_y-pad,s.max_x+pad,s.max_y+pad))continue;
                bool hit_node=false;
                for(const auto& n:s.nodes) {
                    const float nx0=n.position.x+n.authored_bounds.x-pad;
                    const float ny0=n.position.y+n.authored_bounds.y-pad;
                    if(overlaps(nx0,ny0,nx0+n.authored_bounds.width+pad*2.0f,ny0+n.authored_bounds.height+pad*2.0f)) {
                        hit_node=true;break;
                    }
                }
                if(!hit_node)continue;
                rope_attach_={};
                rope_attach_.chain_index=ci;
                rope_attach_.prev_dir=input.direction;
                rope_attach_.prev_vertical=input.vertical;
                const auto anchor=s.nodes.front().spawn_center();
                const float hand_x=h.position.x;
                const float hand_y=h.position.y+static_cast<float>(clip.bounds_y);
                if(s.is_rope) {
                    constexpr float kHalfPi=1.5707964f;
                    const float dx=hand_x-anchor.x,dy=hand_y-anchor.y;
                    rope_attach_.dist=std::clamp(std::hypot(dx,dy),8.0f,std::max(8.0f,s.total_length));
                    rope_attach_.angle=s.is_static_ladder?0.0f:std::clamp(std::atan2(dx,std::max(1.0f,dy)),-kHalfPi,kHalfPi);
                    if(!s.is_static_ladder) {
                        rope_attach_.ang_vel=std::clamp(h.velocity.x/std::max(50.0f,rope_attach_.dist),-0.31415927f,0.31415927f);
                    }
                    hero_.set_climbing(true,!s.is_static_ladder);
                } else {
                    rope_attach_.dist=std::clamp(hand_x-anchor.x,0.0f,std::max(1.0f,s.total_length));
                    rope_attach_.ang_vel=0.0f;
                    hero_.set_climbing(true,true);
                }
                break;
            }
        }
        const CollisionBounds hb{static_cast<float>(clip.bounds_x),static_cast<float>(clip.bounds_y),
            static_cast<float>(clip.bounds_width),static_cast<float>(clip.bounds_height)};
        const auto spawn_drops_for=[&](CollisionVec center,std::size_t layer,const EnemyCombatParams& cp) {
            for(const auto& motion:spawn_enemy_drops(center,cp,state_.lives,state_.health,drop_rng_,drop_kind_rng_)) {
                SessionDrop d;d.original_index=instance_count_+drops_.size();d.position=motion.position;d.layer=layer;d.motion=motion;
                d.animation.select(definitions_.definition(motion.kind).animation,true,false,true);
                drops_.push_back(d);
            }
        };
        for(auto& w:warriors_) {
            bool defeated=false;float bvel=0;unsigned bms=0;HeroDamage dmg{};std::string snd;
            if(warrior_hero_contact(w,enemy_definitions_,h,hb,defeated,bvel,bms,dmg,snd)) {
                if(defeated) {
                    const auto wb=warrior_bounds(w,enemy_definitions_);
                    spawn_drops_for({w.position.x+wb.x+wb.width*0.5f,w.position.y+wb.y+wb.height*0.5f},w.spawn.layer,enemy_definitions_.warrior(w.spawn.variant).combat);
                    hero_.bounce(bvel,bms);
                } else hero_.damage(state_,dmg);
                if(!snd.empty()){positioned_sounds_.push_back({snd,w.position});enemy_sounds_.push_back(std::move(snd));}
            }
        }
        for(auto& f:fish_warriors_) {
            bool defeated=false;float bvel=0;unsigned bms=0;HeroDamage dmg{};std::string snd;
            if(fish_warrior_hero_contact(f,enemy_definitions_,h,hb,defeated,bvel,bms,dmg,snd)) {
                if(defeated) {
                    const auto fb=fish_warrior_bounds(f,enemy_definitions_);
                    spawn_drops_for({f.position.x+fb.x+fb.width*0.5f,f.position.y+fb.y+fb.height*0.5f},f.spawn.layer,enemy_definitions_.fish_warrior(f.spawn.variant).combat);
                    if(bms>0)hero_.bounce(bvel,bms);
                } else hero_.damage(state_,dmg);
                if(!snd.empty()){positioned_sounds_.push_back({snd,f.position});enemy_sounds_.push_back(std::move(snd));}
            }
        }
        for(auto& b:bomb_birds_) {
            bool defeated=false;float bvel=0;unsigned bms=0;HeroDamage dmg{};std::string snd;
            if(bomb_bird_hero_contact(b,enemy_definitions_,h,hb,defeated,bvel,bms,dmg,snd)) {
                if(defeated) {
                    const auto bb=bomb_bird_bounds(b,enemy_definitions_);
                    spawn_drops_for({b.position.x+bb.x+bb.width*0.5f,b.position.y+bb.y+bb.height*0.5f},b.spawn.layer,enemy_definitions_.bomb_bird(b.spawn.variant).combat);
                    if(bms>0)hero_.bounce(bvel,bms);
                } else hero_.damage(state_,dmg);
                if(!snd.empty()){positioned_sounds_.push_back({snd,b.position});enemy_sounds_.push_back(std::move(snd));}
            }
        }
        for(auto& bul:bullets_) {
            HeroDamage dmg{};
            if(bullet_hits_hero(bul,h,hb,dmg)) {
                hero_.damage(state_,dmg);
                if(bul.kind==BulletKind::Bomb&&effects_) {
                    effects_->spawn_burst(ParticlePreset::BombExplosion,bul.position.x,bul.position.y,bul.layer,bul.owner_index);
                }
            }
        }
        bullets_.erase(std::remove_if(bullets_.begin(),bullets_.end(),[](const BulletState& b){return !b.enabled;}),bullets_.end());
        const CollisionBounds hb_world{hx0,hy0,static_cast<float>(clip.bounds_width),static_cast<float>(clip.bounds_height)};
        // 0x41d3c0 (type 1120 = 0x460): cBubbleSource overlap recharges air (+100/tick) and activates HERO_AIR_CHARGE loop.
        if(h.swimming&&!h.death_requested&&effects_) {
            for(const auto& bs:effects_->bubble_sources()) {
                const float bx0=bs.position.x+bs.bounds.x,by0=bs.position.y+bs.bounds.y;
                if(hx0<bx0+bs.bounds.width&&hx1>bx0&&hy0<by0+bs.bounds.height&&hy1>by0) {
                    air_recharging_=true;
                    state_.air=std::min(state_.maximum_air,state_.air+100.0f);
                    break;
                }
            }
        }
        for(const auto& sp:spikes_) {
            // 0x41d250: lava_boots/ice_boots (cContext::slot 5) grant immunity to cSpike variant 1 (fire/lava).
            if(sp.variant==1&&state_.has_boots_protection())continue;
            HeroDamage dmg{};
            if(spike_hits_hero(sp,hb_world,dmg))hero_.damage(state_,dmg);
        }
        for(auto& r:rolling_hazards_) {
            HeroDamage dmg{};
            const auto before=hazard_sounds_.size();
            const bool hit_hero=rolling_hazard_hits_hero(r,hb_world,h.velocity,dmg,hazard_sounds_);
            push_positioned(hazard_sounds_,before,r.position);
            if(hit_hero) {
                hero_.damage(state_,dmg);
                if(effects_) {
                    effects_->spawn_burst(r.spawn.is_stone?ParticlePreset::StoneDebris:ParticlePreset::WoodDebris,
                                          r.position.x,r.position.y,r.spawn.layer,r.spawn.original_index);
                }
            }
            if(r.enabled&&r.active) {
                // 0x477c80 (cRollingBarell) / 0x477cd0 (cRollingStone): active rolling items damage enemies (+0x6c == 4).
                for(auto& w:warriors_) {
                    if(w.phase==WarriorPhase::Defeated)continue;
                    const auto wb=warrior_bounds(w,enemy_definitions_);
                    const CollisionBounds ww{w.position.x+wb.x,w.position.y+wb.y,wb.width,wb.height};
                    if(rolling_hazard_hits_enemy(r,ww)) {
                        w.phase=WarriorPhase::Defeated;w.velocity={r.velocity.x*0.5f,-6.0f};
                        spawn_drops_for({ww.x+ww.width*0.5f,ww.y+ww.height*0.5f},w.spawn.layer,enemy_definitions_.warrior(w.spawn.variant).combat);
                        const auto& stun=enemy_definitions_.warrior(w.spawn.variant).sound_stun;
                        if(!stun.empty()){positioned_sounds_.push_back({stun,w.position});enemy_sounds_.push_back(stun);}
                    }
                }
                for(auto& f:fish_warriors_) {
                    if(f.phase==FishPhase::Defeated)continue;
                    const auto fb=fish_warrior_bounds(f,enemy_definitions_);
                    const CollisionBounds fw{f.position.x+fb.x,f.position.y+fb.y,fb.width,fb.height};
                    if(rolling_hazard_hits_enemy(r,fw)) {
                        f.phase=FishPhase::Defeated;f.velocity={r.velocity.x*0.5f,-4.0f};
                        spawn_drops_for({fw.x+fw.width*0.5f,fw.y+fw.height*0.5f},f.spawn.layer,enemy_definitions_.fish_warrior(f.spawn.variant).combat);
                        const auto& stun=enemy_definitions_.fish_warrior(f.spawn.variant).sound_stun;
                        if(!stun.empty()){positioned_sounds_.push_back({stun,f.position});enemy_sounds_.push_back(stun);}
                    }
                }
                for(auto& b:bomb_birds_) {
                    if(b.phase==BombBirdPhase::Defeated||!b.active)continue;
                    const auto bb=bomb_bird_bounds(b,enemy_definitions_);
                    const CollisionBounds bw{b.position.x+bb.x,b.position.y+bb.y,bb.width,bb.height};
                    if(rolling_hazard_hits_enemy(r,bw)) {
                        b.phase=BombBirdPhase::Defeated;b.velocity={r.velocity.x*0.5f,-4.0f};
                        spawn_drops_for({bw.x+bw.width*0.5f,bw.y+bw.height*0.5f},b.spawn.layer,enemy_definitions_.bomb_bird(b.spawn.variant).combat);
                        const auto& stun=enemy_definitions_.bomb_bird(b.spawn.variant).sound_stun;
                        if(!stun.empty()){positioned_sounds_.push_back({stun,b.position});enemy_sounds_.push_back(stun);}
                    }
                }
            }
        }
        for(auto& m:mines_) {
            if(!m.enabled)continue;
            // 0x447cb0: triggers on cHero (1001), cFishWarrior (1119), or cBombBird (1122).
            bool triggered=mine_hits_target(m,hb_world);
            if(!triggered) {
                for(const auto& f:fish_warriors_) {
                    if(f.phase==FishPhase::Defeated)continue;
                    const auto fb=fish_warrior_bounds(f,enemy_definitions_);
                    if(mine_hits_target(m,{f.position.x+fb.x,f.position.y+fb.y,fb.width,fb.height})){triggered=true;break;}
                }
            }
            if(!triggered) {
                for(const auto& b:bomb_birds_) {
                    if(b.phase==BombBirdPhase::Defeated||!b.active)continue;
                    const auto bb=bomb_bird_bounds(b,enemy_definitions_);
                    if(mine_hits_target(m,{b.position.x+bb.x,b.position.y+bb.y,bb.width,bb.height})){triggered=true;break;}
                }
            }
            if(triggered) {
                const auto before=hazard_sounds_.size();
                detonate_mine(m,hazard_sounds_);
                push_positioned(hazard_sounds_,before,m.position);
                const CollisionVec mc{
                    m.position.x+m.spawn.authored_bounds.x+m.spawn.authored_bounds.width*0.5f,
                    m.position.y+m.spawn.authored_bounds.y+m.spawn.authored_bounds.height*0.5f,
                };
                CollisionVec imp{};
                // 0x447d20: blast damages hero, cFishWarrior, and cBombBird within 150 px (dist_sq < 22500).
                if(mine_blast_hits(mc,hb_world,imp))hero_.damage(state_,{-1.0f,imp,1124,0,false});
                for(auto& f:fish_warriors_) {
                    if(f.phase==FishPhase::Defeated)continue;
                    const auto fb=fish_warrior_bounds(f,enemy_definitions_);
                    const CollisionBounds fw{f.position.x+fb.x,f.position.y+fb.y,fb.width,fb.height};
                    if(mine_blast_hits(mc,fw,imp)) {
                        f.phase=FishPhase::Defeated;f.velocity=imp;
                        spawn_drops_for({fw.x+fw.width*0.5f,fw.y+fw.height*0.5f},f.spawn.layer,enemy_definitions_.fish_warrior(f.spawn.variant).combat);
                    }
                }
                for(auto& b:bomb_birds_) {
                    if(b.phase==BombBirdPhase::Defeated||!b.active)continue;
                    const auto bb=bomb_bird_bounds(b,enemy_definitions_);
                    const CollisionBounds bw{b.position.x+bb.x,b.position.y+bb.y,bb.width,bb.height};
                    if(mine_blast_hits(mc,bw,imp)) {
                        b.phase=BombBirdPhase::Defeated;b.velocity=imp;
                        spawn_drops_for({bw.x+bw.width*0.5f,bw.y+bw.height*0.5f},b.spawn.layer,enemy_definitions_.bomb_bird(b.spawn.variant).combat);
                    }
                }
                if(effects_) {
                    effects_->spawn_burst(ParticlePreset::MineBlast,mc.x,mc.y,m.spawn.layer,m.spawn.original_index);
                }
            }
        }
        for(const auto& lt:lose_triggers_) {
            if(lose_trigger_hits_hero(lt,hb_world)) {
                if(collection_goal_mode_) {
                    // 0x41d3c0 line 1078 / 0x47b9b0: lose trigger in bonus level ends bonus with -10 star penalty (no life lost).
                    finish_bonus_level(BonusEndReason::Died);
                } else {
                    hero_.damage(state_,{-100.0f,{0.0f,-8.0f},1126,0,false});
                }
                break;
            }
        }
    },ready,state_.has_boots_protection());
    if(drove_rope&&rope_attach_.chain_index&&hero_.state().climbing&&*rope_attach_.chain_index<stairs_.size()) {
        // 0x412fd0: post-collision rope sync (FUN_0041ebb0 / FUN_0041ed40) so walls constrain both hero and rope.
        auto& chain=stairs_[*rope_attach_.chain_index];
        const auto& post_h=hero_.state();
        const auto& post_clip=hero_.animation().clip();
        const auto anchor=chain.nodes.front().spawn_center();
        const float post_hand_x=post_h.position.x;
        const float post_hand_y=post_h.position.y+static_cast<float>(post_clip.bounds_y);
        if(!chain.is_static_ladder&&chain.is_rope) {
            constexpr float kHalfPi=1.5707964f;
            const float post_dx=post_hand_x-anchor.x;
            const float post_dy=post_hand_y-anchor.y;
            const float post_dist=std::hypot(post_dx,post_dy);
            const float post_angle=(post_dist>0.1f)?std::clamp(std::atan2(post_dx,post_dy),-kHalfPi,kHalfPi):0.0f;
            const float blocked_x=desired_rope_hand.x-post_hand_x;
            if(std::abs(blocked_x)>0.25f) {
                // 0x414540: hitting a wall on a vertical swinging rope with |ang_vel| > 0.009424779 emits HERO_LAND.
                if(std::abs(rope_attach_.ang_vel)>0.009424779f) {
                    positioned_sounds_.push_back({"HERO_LAND",post_h.position});
                    platform_sounds_.push_back("HERO_LAND");
                }
                if(blocked_x*rope_attach_.ang_vel>0.0f)rope_attach_.ang_vel=0.0f;
                if(blocked_x*rope_attach_.ang_acc>0.0f)rope_attach_.ang_acc=0.0f;
            }
            if(std::abs(desired_rope_hand.y-post_hand_y)>0.25f) {
                rope_attach_.dist=std::clamp(post_dist,0.0f,chain.total_length);
            }
            rope_attach_.angle=post_angle;
            update_stair_chain_held(chain,{post_hand_x,post_hand_y},std::clamp(post_dist,0.0f,chain.total_length));
        } else if(!chain.is_static_ladder) {
            const float post_dist=std::clamp(post_hand_x-anchor.x,0.0f,chain.total_length);
            rope_attach_.dist=post_dist;
            if(std::abs(desired_rope_hand.x-post_hand_x)>0.25f)rope_attach_.ang_vel=0.0f;
            update_stair_chain_held(chain,{post_hand_x,post_hand_y},post_dist);
        }
    }
    if(was_climbing&&!hero_.state().climbing)climb_cooldown_=25;
    if(!hero_.state().climbing&&!hero_.state().death_requested&&!hero_.state().win_phase) {
        const auto& hs=hero_.state();const auto& hc=hero_.animation().clip();
        const float hx0=hs.position.x+hc.bounds_x,hx1=hx0+hc.bounds_width;
        const float hy1=hs.position.y+hc.bounds_y+hc.bounds_height;
        const auto try_land=[&](float px0,float py0,float px1,CollisionVec carry) {
            if(hx1>px0&&hx0<px1&&hs.velocity.y>=0&&hy1>=py0-2.f&&hy1<=py0+18.f) {
                hero_.apply_platform_carry({carry.x,(py0-hy1)+carry.y});
                return true;
            }
            return false;
        };
        for(auto& e:elevators_) {
            if(!e.solid)continue;
            const float ex0=e.position.x+e.bounds.x,ey0=e.position.y+e.bounds.y;
            if(try_land(ex0,ey0,ex0+e.bounds.width,e.delta)) {e.hero_on=true;break;}
        }
        for(auto& f:fall_surfaces_) {
            if(!f.solid)continue;
            const float fx0=f.position.x+f.spawn.authored_bounds.x,fy0=f.position.y+f.spawn.authored_bounds.y;
            if(try_land(fx0,fy0,fx0+f.spawn.authored_bounds.width,{})) {
                std::string snd;
                if(trigger_fall_surface(f,snd)&&!snd.empty()){positioned_sounds_.push_back({snd,f.position});platform_sounds_.push_back(std::move(snd));}
                break;
            }
        }
        for(auto& g:destroy_surfaces_) {
            if(g.destroyed)continue;
            for(const auto& tile:g.tiles) {
                const float tx0=tile.position.x+tile.authored_bounds.x,ty0=tile.position.y+tile.authored_bounds.y;
                if(try_land(tx0,ty0,tx0+tile.authored_bounds.width,{})) {
                    // 0x41ef80: cDestroySurface (0xd0) only cracks when dot(vel, normal) < -4.0.
                    std::string snd;
                    if(impact_vy>4.0f&&hit_destroy_surface_group(g,snd)&&!snd.empty()){positioned_sounds_.push_back({snd,tile.position});platform_sounds_.push_back(std::move(snd));}
                    break;
                }
            }
        }
        for(const auto& p:press_units_) {
            const auto pb=press_unit_bounds(p);
            if(try_land(pb.x,pb.y,pb.x+pb.width,p.velocity))break;
            if(p.velocity.y>0.0f&&hx1>pb.x&&hx0<pb.x+pb.width&&
               hy1>pb.y+pb.height&&hs.position.y+hc.bounds_y<pb.y+pb.height) {
                hero_.damage(state_,{-1.0f,{0.0f,4.0f},1110,0,false});
                break;
            }
        }
    }
    if(state_.phase==SessionPhase::Winning&&hero_.state().win_complete) {
        state_.phase=SessionPhase::Completed;const auto& e=entrances_.at(selected_entrance_.value());
        completion_events_.push_back({e.spawn.entrance,e.spawn.flag});
    }
    if(collection_goal_mode_&&state_.phase==SessionPhase::Playing) {
        if(!pickups_.empty()&&state_.collected>=pickups_.size()) {
            finish_bonus_level(BonusEndReason::Cleared);
        } else if(bonus_ticks_remaining_>0&&--bonus_ticks_remaining_==0) {
            finish_bonus_level(BonusEndReason::Timeout);
        }
    }
    for(auto& t:turtles_)if(t.registered && t.enabled && t.active) {
        t.simulation.collide_and_integrate(hero_.collision_world());t.position=t.simulation.state().position;
    }
    for(auto& d:drops_)if(d.registered&&d.enabled&&d.active) {
        const auto& c=d.animation.clip();
        drop_integrate(d.motion,hero_.collision_world(),{static_cast<float>(c.bounds_x),static_cast<float>(c.bounds_y),
            static_cast<float>(c.bounds_width),static_cast<float>(c.bounds_height)});d.position=d.motion.position;
    }
    if(state_.air>prev_air&&state_.air<state_.maximum_air&&hero_.state().swimming&&!hero_.state().death_requested) {
        air_recharging_=true;
    }
    advance_lifecycle(); // Also detect lethal damage newly requested by contacts.
    // 0x40acc0 removes disabled spatial objects after callbacks. Keep their
    // definitions/tombstones in portable storage; disabled cells never respawn.
    registered_.erase(std::remove_if(registered_.begin(),registered_.end(),[&](std::size_t id){
        if(id==hero_.instance_index())return false;
        auto& p=actor(id);
        if(!p.enabled){p.registered=false;return true;}return false;
    }),registered_.end());
    // 0x40acc0 appends pending dynamic actors after all movement/contact passes.
    for(auto& d:drops_)if(d.enabled&&!d.registered) {
        d.registered=true;d.active=true;registered_.push_back(d.original_index);
    }
    if(retry_requested_) {
        // 0x47b020 handles confirmation AFTER the map tick. 0x47d9a0 resets
        // vitals and only the hero; actors, totals, activation and RNG survive.
        hero_.respawn(state_.respawn_position,state_);
        // 0x47d9a0: clear boots timers on hero death/respawn.
        state_.lava_boots_ms=0;state_.ice_boots_ms=0;
        for(auto& j:jumpads_)reset_jumpad(j,jumpad_definitions_);
        for(auto& e:elevators_)reset_elevator(e);
        for(auto& f:fall_surfaces_)reset_fall_surface(f);
        for(auto& s:stairs_)reset_stair_chain(s);
        bullets_.clear();
        for(auto& w:warriors_)if(w.phase!=WarriorPhase::Defeated)reset_warrior(w,enemy_definitions_,hero_.collision_world(),enemy_rng_);
        for(auto& f:fish_warriors_)if(f.phase!=FishPhase::Defeated)reset_fish_warrior(f,enemy_definitions_);
        for(auto& b:bomb_birds_)if(b.phase!=BombBirdPhase::Defeated)reset_bomb_bird(b,enemy_definitions_,static_cast<float>(width_));
        for(auto& p:press_units_)reset_press_unit(p);
        for(auto& t:traps_)reset_trap(t);
        for(auto& r:rolling_hazards_)reset_rolling_hazard(r);
        for(auto& m:mines_)reset_mine(m,hazard_definitions_);
        if(effects_)effects_->reset();
        climb_cooldown_=0;
        rope_attach_={};
        state_.phase=SessionPhase::Playing;retry_requested_=false;
        lifecycle_events_.push_back(LifecycleEvent::Restart);
    }
}
std::vector<SceneActorQuad> LevelSession::quads(const Camera& view) const {
    const auto quad_visible=[&](const DrawQuad& q) {
        float left=q.vertices[0].x,right=left,top=q.vertices[0].y,bottom=top;
        for(const auto& v:q.vertices) {
            left=std::min(left,v.x);right=std::max(right,v.x);
            top=std::min(top,v.y);bottom=std::max(bottom,v.y);
        }
        return right>0.0f&&bottom>0.0f&&left<800.0f&&top<600.0f;
    };
    std::vector<SceneActorQuad> out{{hero_.quad(view),hero_.layer_index(),hero_.instance_index()}};
    const auto guidance_quads=guidance_->quads(view);out.insert(out.end(),guidance_quads.begin(),guidance_quads.end());
    for(std::size_t i=0;i<pickups_.size();++i) {
        const auto& p=pickups_[i];
        if(!p.enabled||!p.registered)continue;
        float sc=1.0f;
        if(wave_spawn_count_>0&&i<wave_ticks_remaining_.size()&&i<wave_age_ticks_.size()) {
            // 0x45b8b0: wave coin blinks in final 100 ticks (1.0s) every 10 ticks, and zooms in during first 25 ticks.
            const unsigned rem=wave_ticks_remaining_[i];
            if(rem>0&&rem<100U&&(((100U-rem)/10U)&1U)==0U)continue;
            if(wave_age_ticks_[i]<25U)sc=std::max(0.05f,static_cast<float>(wave_age_ticks_[i])/25.0f);
        }
        out.push_back({make_hero_quad(p.animation.clip(),p.animation.frame(),p.spawn.x,p.spawn.y,false,view,0,sc,sc),
            p.layer,p.spawn.original_index});
    }
    for(const auto& p:checkpoints_)if(p.enabled && p.registered)out.push_back({
        make_hero_quad(p.animation.clip(),p.animation.frame(),p.spawn.x,p.spawn.y,false,view),p.layer,p.spawn.original_index});
    // 0x4414d0: frozen enemies tint icy blue (128,128,255,255), blinking every 80 ms during final 1000 ms.
    const bool apply_freeze_tint=state_.freeze_ms>0&&(state_.freeze_ms>=1000U||((state_.freeze_ms/80U)&1U)==0U);
    const auto tint_frozen=[&](DrawQuad& q,bool is_frozen) {
        if(is_frozen&&apply_freeze_tint)for(auto& v:q.vertices)v.color={128,128,255,255};
    };
    for(const auto& t:turtles_)if(t.enabled && t.registered) {
        const auto& s=t.simulation.state();const auto& a=t.simulation.animation();
        auto q=make_hero_quad(a.clip(),a.frame(),s.position.x,s.position.y,s.direction>0,view);
        tint_frozen(q,s.phase!=TurtlePhase::Defeated&&state_.freeze_ms>0);
        out.push_back({std::move(q),t.layer,t.original_index});
    }
    for(const auto& d:drops_)if(d.registered&&d.enabled&&drop_visible(d.motion))out.push_back({
        make_hero_quad(d.animation.clip(),d.animation.frame(),d.position.x,d.position.y,false,view),d.layer,d.original_index});
    for(const auto& w:warriors_) {
        if(w.position.y>static_cast<float>(height_)+150.0f)continue;
        const float sc=enemy_definitions_.warrior(w.spawn.variant).scale;
        auto q=make_hero_quad(w.animation.clip(),w.animation.frame(),w.position.x,w.position.y,w.direction>0,view,0,sc,sc);
        tint_frozen(q,w.frozen);
        if(quad_visible(q))out.push_back({std::move(q),w.spawn.layer,w.spawn.original_index});
    }
    for(const auto& f:fish_warriors_) {
        if(f.position.y>static_cast<float>(height_)+150.0f)continue;
        const float sc=enemy_definitions_.fish_warrior(f.spawn.variant).scale;
        auto q=make_hero_quad(f.animation.clip(),f.animation.frame(),f.position.x,f.position.y,f.direction>0,view,0,sc,sc);
        tint_frozen(q,f.frozen);
        if(quad_visible(q))out.push_back({std::move(q),f.spawn.layer,f.spawn.original_index});
    }
    for(const auto& b:bomb_birds_) {
        if(!b.active)continue;
        const float sc=enemy_definitions_.bomb_bird(b.spawn.variant).scale;
        auto q=make_hero_quad(b.animation.clip(),b.animation.frame(),b.position.x,b.position.y,b.direction>0,view,0,sc,sc);
        tint_frozen(q,b.frozen);
        if(quad_visible(q))out.push_back({std::move(q),b.spawn.layer,b.spawn.original_index});
    }
    const auto emit_box_quad=[&](const std::shared_ptr<const Image>& img,double x,double y,double w,double h,
                                 std::size_t layer,std::size_t id,bool mirror_x=false,std::uint8_t alpha=255,
                                 float u0=0,float v0=0,float u1=1,float v1=1) {
        if(!img)return;
        if(mirror_x)std::swap(u0,u1);
        const std::array<CameraPoint,4> world{{{x,y},{x+w,y},{x+w,y+h},{x,y+h}}};
        const std::array<std::array<float,2>,4> uv{{{u0,v0},{u1,v0},{u1,v1},{u0,v1}}};
        DrawQuad q;q.image=img;
        for(std::size_t i=0;i<4;++i){
            const auto p=view.world_to_screen(world[i].x,world[i].y);
            q.vertices[i]=QuadVertex{static_cast<float>(p.x),static_cast<float>(p.y),uv[i][0],uv[i][1],{255,255,255,alpha}};
        }
        if(quad_visible(q))out.push_back({std::move(q),layer,id});
    };
    const auto emit_transformed_quad=[&](const std::shared_ptr<const Image>& img,double x,double y,double w,double h,
                                         float angle_deg,const std::array<CollisionVec,4>& voff,
                                         std::size_t layer,std::size_t id,float u0=0,float v0=0,float u1=1,float v1=1) {
        if(!img)return;
        const double cx=x+w*0.5,cy=y+h*0.5;
        const double rad=static_cast<double>(angle_deg)*3.14159265358979323846/180.0;
        const double c=std::cos(rad),s=std::sin(rad);
        const std::array<std::array<double,2>,4> local{{
            {-w*0.5+voff[0].x,-h*0.5+voff[0].y},
            { w*0.5+voff[1].x,-h*0.5+voff[1].y},
            { w*0.5+voff[2].x, h*0.5+voff[2].y},
            {-w*0.5+voff[3].x, h*0.5+voff[3].y}
        }};
        const std::array<std::array<float,2>,4> uv{{{u0,v0},{u1,v0},{u1,v1},{u0,v1}}};
        DrawQuad q;q.image=img;
        for(std::size_t i=0;i<4;++i) {
            const double wx=cx+local[i][0]*c-local[i][1]*s;
            const double wy=cy+local[i][0]*s+local[i][1]*c;
            const auto p=view.world_to_screen(wx,wy);
            q.vertices[i]=QuadVertex{static_cast<float>(p.x),static_cast<float>(p.y),uv[i][0],uv[i][1],{255,255,255,255}};
        }
        if(quad_visible(q))out.push_back({std::move(q),layer,id});
    };
    for(const auto& jb:jumpad_backs_)emit_transformed_quad(jb.image,jb.position.x+jb.authored_bounds.x,
        jb.position.y+jb.authored_bounds.y,jb.authored_bounds.width,jb.authored_bounds.height,
        jb.angle_degrees,jb.vertex_offsets,jb.layer,jb.original_index);
    for(const auto& j:jumpads_)if(j.enabled) {
        const auto& img=j.animation.clip().image?j.animation.clip().image:j.spawn.image;
        const int frames=std::max(1,j.animation.clip().frames);
        const int frame=std::clamp(j.animation.frame(),0,frames-1);
        const float u0=static_cast<float>(frame)/static_cast<float>(frames);
        const float u1=static_cast<float>(frame+1)/static_cast<float>(frames);
        emit_transformed_quad(img,j.position.x+j.spawn.authored_bounds.x,j.position.y+j.spawn.authored_bounds.y,
            j.spawn.authored_bounds.width,j.spawn.authored_bounds.height,j.angle_degrees,j.vertex_offsets,
            j.spawn.layer,j.spawn.original_index,u0,0,u1,1);
    }
    for(const auto& e:elevators_)if(e.alpha>0&&e.bounds.width>0&&e.bounds.height>0)
        emit_box_quad(e.spawn.image,e.position.x+e.bounds.x,e.position.y+e.bounds.y,
            e.bounds.width,e.bounds.height,e.spawn.layer,e.spawn.original_index,e.mirror_x,e.alpha);
    for(const auto& f:fall_surfaces_)if(f.visible)
        emit_box_quad(f.spawn.image,f.position.x+f.visual_offset.x+f.spawn.authored_bounds.x,
            f.position.y+f.visual_offset.y+f.spawn.authored_bounds.y,
            f.spawn.authored_bounds.width,f.spawn.authored_bounds.height,f.spawn.layer,f.spawn.original_index);
    for(const auto& g:destroy_surfaces_)if(!g.destroyed) {
        for(const auto& tile:g.tiles) {
            const double x=tile.position.x+tile.authored_bounds.x,y=tile.position.y+tile.authored_bounds.y;
            emit_box_quad(tile.image,x,y,tile.authored_bounds.width,tile.authored_bounds.height,tile.layer,tile.original_index);
            // 0x450250 (+0x2c=9 vertical frames, 64x432) & 0x450360 (proto_flags & 0x40):
            if((tile.proto_flags&0x40u)!=0&&g.crack_timer>0&&g.crack_timer<500&&crack_image_) {
                const int frame=std::clamp((g.crack_timer*9)/500,0,8);
                emit_box_quad(crack_image_,x,y,tile.authored_bounds.width,tile.authored_bounds.height,
                    tile.layer,tile.original_index,false,255,0.f,static_cast<float>(frame)/9.f,1.f,static_cast<float>(frame+1)/9.f);
            }
        }
    }
    for(const auto& b:boxes_)if(b.enabled)
        emit_box_quad(b.spawn.image,b.spawn.position.x+b.spawn.authored_bounds.x,
            b.spawn.position.y+b.spawn.authored_bounds.y,
            b.spawn.authored_bounds.width,b.spawn.authored_bounds.height,b.spawn.layer,b.spawn.original_index);
    for(const auto& chain:stairs_) {
        for(std::size_t i=0;i<chain.nodes.size();++i) {
            const auto& n=chain.nodes[i];
            if((n.tag100&1)!=0||chain.nodes.size()<2) {
                emit_box_quad(n.image,n.position.x+n.authored_bounds.x,n.position.y+n.authored_bounds.y,
                    n.authored_bounds.width,n.authored_bounds.height,n.layer,n.original_index);
                continue;
            }
            if(i==0||!n.image)continue;
            const auto prev_c=chain.nodes[i-1].center();
            const auto cur_c=n.center();
            const double dx0=static_cast<double>(prev_c.x)-cur_c.x;
            const double dy0=static_cast<double>(prev_c.y)-cur_c.y;
            const double len0=std::hypot(dx0,dy0);
            if(len0<1e-4)continue;
            // 0x474f80 + 0x4019d0: perpendicular (-dy/len, dx/len)*5.0 using node GetCenter (+0x70);
            // u=0..1 along prev->cur, v=0..1 across width.
            const double px0=(-dy0/len0)*5.0;
            const double py0=(dx0/len0)*5.0;
            double px1=px0,py1=py0;
            if(i+1<chain.nodes.size()) {
                const auto next_c=chain.nodes[i+1].center();
                const double dx1=static_cast<double>(cur_c.x)-next_c.x;
                const double dy1=static_cast<double>(cur_c.y)-next_c.y;
                const double len1=std::hypot(dx1,dy1);
                if(len1>=1e-4) {
                    px1=(-dy1/len1)*5.0;
                    py1=(dx1/len1)*5.0;
                }
            }
            const std::array<CameraPoint,4> world{{
                {prev_c.x-px0,prev_c.y-py0},
                {cur_c.x-px1,cur_c.y-py1},
                {cur_c.x+px1,cur_c.y+py1},
                {prev_c.x+px0,prev_c.y+py0}
            }};
            const std::array<std::array<float,2>,4> uv{{{0.0f,0.0f},{1.0f,0.0f},{1.0f,1.0f},{0.0f,1.0f}}};
            DrawQuad q;q.image=n.image;
            q.additive=(n.proto_flags&0x10U)!=0;
            for(std::size_t j=0;j<4;++j) {
                const auto p=view.world_to_screen(world[j].x,world[j].y);
                q.vertices[j]=QuadVertex{static_cast<float>(p.x),static_cast<float>(p.y),uv[j][0],uv[j][1],{255,255,255,255}};
            }
            if(quad_visible(q))out.push_back({std::move(q),n.layer,n.original_index});
        }
    }
    for(const auto& b:bullets_) {
        if(!b.enabled||!b.image)continue;
        emit_box_quad(b.image,b.position.x-b.image->width*0.5,b.position.y-b.image->height*0.5,
            b.image->width,b.image->height,b.layer,b.owner_index,b.mirrored);
    }
    append_hazard_quads(spikes_,press_units_,traps_,rolling_hazards_,mines_,view,out);
    for(const auto& e:entrances_) {
        const auto& s=e.simulation.state();const auto& def=*entrance_definitions_;
        const auto emit=[&](const std::shared_ptr<const Image>& image,double x,double y,double width,double height,
                            std::size_t layer,std::size_t id,float u0=0,float v0=0,float u1=1,float v1=1) {
            const std::array<CameraPoint,4> world{{{x,y},{x+width,y},{x+width,y+height},{x,y+height}}};
            const std::array<std::array<float,2>,4> uv{{{u0,v0},{u1,v0},{u1,v1},{u0,v1}}};DrawQuad q;q.image=image;
            for(std::size_t i=0;i<4;++i){const auto p=view.world_to_screen(world[i].x,world[i].y);
                q.vertices[i]=QuadVertex{static_cast<float>(p.x),static_cast<float>(p.y),uv[i][0],uv[i][1]};}
            out.push_back({q,layer,id});
        };
        if(e.door.registered) {
            const auto& g=e.spawn.door_geometry;const double x=g[0]+g[2],y=g[1]+g[3];
            if(s.phase==EntrancePhase::Idle||s.phase==EntrancePhase::RaisingFlag) {
                emit(e.door_image,x,y,g[4],g[5],e.door.layer,e.door.original_index);
                // 0x4614b0 states0/1: outer door, centered pupils, eyelids.
                // Crystal resources belong only to states2/3. Evidence and
                // confidence: recon/b5f1_visual_correction.md (high).
                double dx=0,dy=0;
                if(s.phase==EntrancePhase::Idle) {
                    const auto& h=hero_.state();const auto& c=hero_.animation().clip();
                    dx=h.position.x+c.bounds_x+c.bounds_width*.5-(x+(def.eye_x0+def.eye_x1)*.5);
                    dy=h.position.y+c.bounds_y-(y+(def.eye_y0+def.eye_y1)*.5);
                    const double length=std::hypot(dx,dy);
                    if(length>def.eye_radius){dx=dx*def.eye_radius/length;dy=dy*def.eye_radius/length;}
                }
                for(const auto p:{CollisionVec{static_cast<float>(def.eye_x0),static_cast<float>(def.eye_y0)},
                                  CollisionVec{static_cast<float>(def.eye_x1),static_cast<float>(def.eye_y1)}})
                    emit(def.eye,x+p.x+dx-def.eye->width/2,y+p.y+dy-def.eye->height/2,
                        def.eye->width,def.eye->height,e.door.layer,e.door.original_index);
                emit(def.eye_plate.image,x+def.eye_plate.x,y+def.eye_plate.y,
                    def.eye_plate.image->width,def.eye_plate.image->height,e.door.layer,e.door.original_index);
            } else {
                // Crystal doorway survives the transformation and completion;
                // the outer-door mesh is drawn over it during state2 only.
                for(const auto* d:{&def.crystal,&def.gate})
                    emit(d->image,x+d->x,y+d->y,d->image->width,d->image->height,e.door.layer,e.door.original_index);
                for(auto& q:e.presentation.mesh(e.door_image,g,s,view))out.push_back({std::move(q),e.door.layer,e.door.original_index});
                for(auto& q:e.presentation.particles(def,view))out.push_back({std::move(q),e.door.layer,e.door.original_index});
            }
        }
        if(e.flag.registered) {
            const auto& g=e.spawn.stick_geometry;
            emit(e.stick_image,g[0]+g[2],g[1]+g[3],g[4],g[5],e.flag.layer,e.flag.original_index);
            if(s.flag_scale>0) {
                // 0x45eb60: flag is centered over authored bounds; rise uses
                // elapsed AFTER movement, while scale used pre-increment time.
                const float rise=s.flag_ms<=1000?(1000-s.flag_ms)*(g[5]-def.flag.frame_height()*s.flag_scale)/1000.f:0;
                auto q=make_hero_quad(def.flag,e.flag.animation.frame(),g[0]+g[2]+g[4]*.5,g[1]+g[3]+rise,
                    false,view,0,s.flag_scale,s.flag_scale);
                out.push_back({q,e.flag.layer,e.flag.original_index});
            }
        }
    }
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
    const auto& h=hero_.state();
    out<<'\t'<<h.swimming<<'\t'<<h.in_water<<'\t'<<h.previous_water<<'\t'<<std::hex<<bits(state_.air)<<std::dec
        <<'\t'<<h.swim_boost<<'\t'<<h.immunity_ticks<<'\t'<<h.flash_phase<<'\t'<<h.damage_count
        <<'\t'<<h.death_requested<<'\t'<<h.animation_loop<<'\t'<<h.animation_reverse<<'\t'<<std::hex
        <<bits(h.scale_x)<<'\t'<<bits(h.scale_y)<<'\t'<<bits(h.animation_speed)<<std::dec;
    out<<'\t'<<state_.lives<<'\t'<<static_cast<int>(state_.phase)<<'\t'<<h.death_complete<<'\t';
    for(const auto event:lifecycle_events_)out<<static_cast<int>(event)<<',';
    out<<'\n';return out.str();
}
std::string LevelSession::turtle_trace_row() const {
    std::ostringstream out;const auto bits=[](float f){std::uint32_t n;std::memcpy(&n,&f,4);return n;};
    out<<hero_.state().tick<<'\t'<<turtle_rng_<<'\t';
    for(const auto& t:turtles_) {
        const auto& s=t.simulation.state();const auto& a=t.simulation.animation();
        out<<t.original_index<<':'<<t.enabled<<':'<<t.registered<<':'<<t.active<<':'<<t.offscreen_ticks<<':'
            <<std::hex<<bits(s.position.x)<<':'<<bits(s.position.y)<<':'<<bits(s.velocity.x)<<':'<<bits(s.velocity.y)<<':'
            <<bits(s.left)<<':'<<bits(s.right)<<std::dec<<':'<<s.direction<<':'<<s.target_right<<':'
            <<static_cast<int>(s.phase)<<':'<<s.timer_ms<<':'<<s.initial_delay<<':'<<s.grounded<<':'
            <<s.ticks<<':'<<s.turns<<':'<<a.clip().section<<':'<<a.frame()<<':'<<a.fixed_position()<<':'<<a.cycles()<<',';
    }
    out<<'\n';return out.str();
}
std::string LevelSession::combat_trace_row() const {
    std::ostringstream out;out<<hero_.state().tick<<'\t'<<drop_rng_<<'\t'<<drop_kind_rng_<<'\t';
    for(const auto& e:combat_events_)out<<e.turtle<<':'<<e.defeated<<':'<<e.hero_damaged<<':'<<e.drops<<',';
    out<<'\t'<<std::hex<<std::setfill('0');
    const auto bits=[](float f){std::uint32_t n;std::memcpy(&n,&f,4);return n;};
    for(const auto& d:drops_)out<<std::dec<<d.original_index<<':'<<static_cast<unsigned>(d.motion.kind)<<':'
        <<d.enabled<<':'<<d.active<<':'<<d.motion.owner<<':'<<d.motion.owner_touch<<':'<<d.motion.age<<':'
        <<std::hex<<std::setw(8)<<bits(d.position.x)<<':'<<bits(d.position.y)<<':'<<bits(d.motion.velocity.x)<<':'
        <<bits(d.motion.velocity.y)<<':'<<bits(d.motion.restitution)<<',';
    out<<'\n';return out.str();
}
std::string LevelSession::completion_trace_row() const {
    std::ostringstream out;const auto& h=hero_.state();
    out<<h.tick<<'\t'<<static_cast<int>(state_.phase)<<'\t'<<h.win_phase<<'\t'<<h.win_wait<<'\t';
    if(selected_entrance_)out<<entrances_[*selected_entrance_].spawn.entrance;
    out<<'\t';for(const auto& e:entrances_) {
        const auto& s=e.simulation.state();out<<e.spawn.entrance<<':'<<e.spawn.flag<<':'<<e.door.registered<<':'<<e.door.active
            <<':'<<static_cast<int>(s.phase)<<':'<<s.flag_ms<<':'<<s.flag_scale<<':'<<e.flag.animation.frame()
            <<':'<<e.flag.animation.fixed_position()<<':'<<s.remaining<<':'<<s.detached<<':'<<e.simulation.rng()<<',';
    }
    out<<'\t';for(const auto& e:completion_events_)out<<e.entrance<<':'<<e.flag<<',';
    out<<'\n';return out.str();
}
} // namespace ag
