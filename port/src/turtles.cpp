#include "alexgordon/turtles.hpp"
#include "alexgordon/level_scene.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace ag {
namespace {
float parameter(const IniFile& ini,const std::string& key) {
    const auto text=ini.get("param",key);if(!text || text->bytes.empty())return 0;
    const auto value=finite_decimal(text->bytes);
    if(!value || *value<0)
        throw std::runtime_error("Invalid turtle parameter: "+key);
    return *value;
}
HeroAnimationClip clip(const IniFile& ini,const std::string& section) {
    for(const auto* key:{"frames","time","sprx","spry","flip_dx","flip_dy","bbx","bby","bbxs","bbys","reverse"})
        for(const auto& group:{section,std::string("default")}) {
            const auto t=ini.get(group,key);if(!t || t->bytes.empty())continue;
            const auto& s=t->bytes;const std::size_t start=s[0]=='-'||s[0]=='+'?1:0;
            if(start==s.size() || s.find_first_not_of("0123456789",start)!=std::string::npos || !ini.integer(group,key))
                throw std::runtime_error("Invalid turtle animation number: "+group+"/"+key);
        }
    auto c=read_hero_animation_clip(ini,section);
    if(c.bounds_width<=0 || c.bounds_height<=0)throw std::runtime_error("Invalid turtle bounds");
    return c;
}
CollisionBounds bounds(const HeroAnimationPlayer& p) {
    const auto& c=p.clip();return {static_cast<float>(c.bounds_x),static_cast<float>(c.bounds_y),
        static_cast<float>(c.bounds_width),static_cast<float>(c.bounds_height)};
}
std::uint32_t number(const SceneInstance& i,std::uint16_t id,std::uint8_t encoding) {
    const auto* t=scene_tag(i.tags,id);if(!t)return 0;
    const std::size_t width=encoding==6?1:encoding==2?2:4;
    if(t->encoding!=encoding || t->payload.size()!=width)
        throw std::runtime_error("Unsupported or truncated turtle tag");
    return t->unsigned_value();
}
}
HeroAnimationClip read_turtle_clip(const IniFile& ini,const std::string& section) {return clip(ini,section);}
TurtleParameters read_turtle_parameters(const IniFile& ini) {
    TurtleParameters p{parameter(ini,"accel"),parameter(ini,"max_velocity"),parameter(ini,"damp"),
        parameter(ini,"gravity"),parameter(ini,"idle_damp")};
    if(p.damp>1 || p.idle_damp>1)throw std::runtime_error("Unsupported turtle damping");
    // These optional branches are absent in the supplied turtle preset. Do not
    // silently enable unimplemented warrior attack, chase or sleep behavior.
    for(const auto* key:{"watch_dist","run_dist","attack_dist","throw_dist","throw_rapid"})
        if(parameter(ini,key)!=0)throw std::runtime_error("Turtle preset requires a later warrior capability");
    return p;
}
TurtleDefinitions::TurtleDefinitions(const AssetSource& assets) {
    constexpr const char* path="data/objects/turtle/turtle.ini";
    const auto ini=read_ini(assets.read(path),path);parameters_=read_turtle_parameters(ini);
    const auto load=[&](const std::string& name){auto c=read_turtle_clip(ini,name);
        c.image=load_map_image(assets,c.path).image;c.frame_width();c.frame_height();return c;};
    for(std::size_t n=0;n<idle_.size();++n)idle_[n]=load("idle"+std::to_string(n));
    move_=load("move");
    if(const auto n=ini.get("snd_step","name"))step_sound_name_=n->utf8;
    step_sound_period_ms_=static_cast<std::uint32_t>(std::max(0,ini.integer("snd_step","period").value_or(0)));
    step_sound_offset_ms_=static_cast<std::uint32_t>(std::max(0,ini.integer("snd_step","offset").value_or(0)));
}
std::vector<TurtleSpawn> decode_turtle_spawns(const ObjectScene& objects,bool skip_other_variants) {
    std::vector<TurtleSpawn> out;
    for(std::size_t n=0;n<objects.scene.instances.size();++n) {
        const auto& i=objects.scene.instances[n];if(i.type!=1107)continue;
        const auto p=i.position();
        if(!i.decoded || i.original_index!=n || !p || !std::isfinite((*p)[0]) || !std::isfinite((*p)[1]))
            throw std::runtime_error("Unsupported turtle identity/variant/vertical patrol");
        const auto variant=number(i,145,6);
        const auto vertical=number(i,55,2);
        if(variant!=7 || vertical!=0) {
            if(skip_other_variants)continue;
            throw std::runtime_error("Unsupported turtle identity/variant/vertical patrol");
        }
        const auto raw=number(i,54,2);
        const auto signed_distance=static_cast<std::int16_t>(raw<32768?static_cast<int>(raw):static_cast<int>(raw)-65536);
        out.push_back({n,{(*p)[0],(*p)[1]},signed_distance,number(i,53,4),number(i,140,4),
            (objects.prototype_flags.at(i.prototype_index)&0x80)!=0});
    }
    return out;
}
std::size_t turtle_idle(std::uint32_t& rng) {
    // 0x44a710: three present idle clips. Separate portable subset stream,
    // seed1, keeps the accepted checkpoint RNG unchanged; original sharing unknown.
    rng=rng*0x343fdU+0x269ec3U;return (((rng>>16)&0x7fffU)*3U)>>15;
}
bool turtle_blocked(const CollisionWorld& world,CollisionVec p,CollisionBounds b,int direction,float speed) {
    if((direction!=-1 && direction!=1) || !std::isfinite(speed) || speed<0)
        throw std::runtime_error("Invalid turtle probe");
    const float d=static_cast<float>(direction),x=p.x+(direction>0?b.x+b.width:b.x);
    // 0x440580: sweep the leading vertical edge, ignoring one-sided WRF.
    if(world.sweep_line({x,p.y+b.y},{x,p.y+b.y+b.height},{d*speed,0},0x62,true))return true;
    // 0x440839/0x440860 preserve the bottom support origin; 0x4408ad/
    // 0x4408b3 form its opposite endpoint +(1,1). These are unit diagonal
    // segments, NOT points displaced below the floor. Both fractions agree
    // exactly (param3=0); this admits zero-time support at the current floor.
    const CollisionVec a{p.x,p.y+b.y+b.height};
    const CollisionVec ahead{a.x+d*(std::max(d*b.x,d*(b.x+b.width))+speed*4),a.y};
    const auto floor=world.sweep_line(a,{a.x+1,a.y+1},{0,b.height},0x62);
    const auto next=world.sweep_line(ahead,{ahead.x+1,ahead.y+1},{0,b.height},0x62);
    return !floor || !next || std::abs(floor->time-next->time)>0;
}
void TurtleSimulation::idle(const TurtleDefinitions& definitions,std::uint32_t& rng) {
    state_.phase=TurtlePhase::Idle;state_.timer_ms=0;
    animation_.select(definitions.idle(turtle_idle(rng)),true,false);
}
void TurtleSimulation::reset(const TurtleSpawn& spawn,const TurtleDefinitions& definitions,
        const CollisionWorld& world,std::uint32_t& rng) {
    if(!std::isfinite(spawn.position.x)||!std::isfinite(spawn.position.y))throw std::runtime_error("Invalid turtle spawn");
    spawn_=spawn;state_={};state_.position=spawn.position;
    state_.left=spawn.position.x+std::min(0,static_cast<int>(spawn.distance));
    state_.right=spawn.position.x+std::max(0,static_cast<int>(spawn.distance));
    state_.direction=spawn.distance>0?1:-1;state_.target_right=spawn.distance<=0;
    if(spawn.mirrored){state_.direction=-state_.direction;state_.target_right=!state_.target_right;}
    idle(definitions,rng);state_.initial_delay=spawn.initial_delay_ms!=0;
    animation_.select(animation_.clip(),true,false,true);
    // 0x44a93f ->0x43a8e0: 150-unit downward reset snap from clip top.
    const auto b=bounds(animation_);const float distance=b.height+150;
    if(const auto hit=world.sweep_line({state_.position.x+b.x,state_.position.y+b.y},
            {state_.position.x+b.x+b.width,state_.position.y+b.y},{0,distance},0x72))
        state_.position.y=state_.position.y+distance*hit->time-b.height;
}
void TurtleSimulation::movement(const TurtleDefinitions& definitions,const CollisionWorld& world,std::uint32_t& rng) {
    auto& s=state_;++s.ticks;animation_.tick();s.timer_ms+=10;
    const auto& p=definitions.parameters();
    if(s.phase==TurtlePhase::Idle) {
        s.velocity.x*=p.idle_damp;
        if(s.timer_ms>(s.initial_delay?spawn_.initial_delay_ms:spawn_.idle_ms)) {
            s.initial_delay=false;
            if(spawn_.distance) {
                // Nearest endpoint, equality selects left: 0x44b2b0.
                s.target_right=!(std::abs(s.position.x-s.right)<std::abs(s.position.x-s.left));
                if(turtle_blocked(world,s.position,bounds(animation_),s.target_right?1:-1,p.maximum_velocity))
                    s.target_right=!s.target_right;
                s.direction=s.target_right?1:-1;
                s.phase=TurtlePhase::Move;animation_.select(definitions.move(),true,false);
            } else idle(definitions,rng);
        } else if(animation_.cycles()!=animation_.previous_cycles())
            animation_.select(definitions.idle(turtle_idle(rng)),true,false);
    } else if(s.phase==TurtlePhase::Move) {
        const float beyond=s.target_right?s.position.x-s.right:s.left-s.position.x;
        if(beyond>0 || turtle_blocked(world,s.position,bounds(animation_),s.direction,p.maximum_velocity)) {
            s.direction=-s.direction;++s.turns;idle(definitions,rng);
        } else {
            s.velocity.x*=p.damp;
            // 0x41fa00 accelerates only below cap; excess speed is retained.
            if(std::abs(s.velocity.x)<p.maximum_velocity)
                s.velocity.x=std::clamp(s.velocity.x+p.accel*s.direction,-p.maximum_velocity,p.maximum_velocity);
        }
    }
    s.velocity.y+=p.gravity;
}
void TurtleSimulation::collide_and_integrate(const CollisionWorld& world) {
    const auto result=world.solve(state_.position,state_.velocity,bounds(animation_),state_.phase==TurtlePhase::Defeated?0:0x72);
    if(result.iteration_limit)throw std::runtime_error("Turtle collision iteration limit reached");
    state_.position=result.position;state_.velocity=result.velocity;state_.grounded=result.grounded;
    state_.position.x+=state_.velocity.x;state_.position.y+=state_.velocity.y;
}
bool TurtleSimulation::defeat() {
    if(state_.phase==TurtlePhase::Defeated)return false;
    state_.phase=TurtlePhase::Defeated;state_.velocity.y=-10;return true;
}
} // namespace ag
