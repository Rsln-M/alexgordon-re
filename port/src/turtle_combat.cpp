#include "alexgordon/turtle_combat.hpp"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <stdexcept>

namespace ag {
namespace {
float number(const IniFile& ini,const char* group,const char* key) {
    const auto v=ini.get(group,key);if(!v||v->bytes.empty())return 0;
    float out=0;const auto& s=v->bytes;const auto r=std::from_chars(s.data(),s.data()+s.size(),out);
    if(r.ec!=std::errc{}||r.ptr!=s.data()+s.size()||!std::isfinite(out))
        throw std::runtime_error(std::string("Invalid turtle combat field: ")+group+"/"+key);
    return out;
}
unsigned random15(std::uint32_t& rng) {rng=rng*0x343fdU+0x269ec3U;return (rng>>16)&0x7fff;}
}
TurtleCombatParameters read_turtle_combat(const IniFile& ini) {
    TurtleCombatParameters p;
    p.damage=number(ini,"damage","coll_damage");p.bounce_velocity=number(ini,"damage","impulse_vel");
    p.damage_x=number(ini,"damage","damage_vel_x");p.damage_y=number(ini,"damage","damage_vel_y");
    const float time=number(ini,"damage","impulse_time"),minimum=number(ini,"drop_item","min"),
        delta=number(ini,"drop_item","delta"),a0=number(ini,"drop_item","a0"),a1=number(ini,"drop_item","a1");
    if(p.damage<0||p.bounce_velocity<0||p.damage_x<0||p.damage_y<0||time<20||time>655350||
       std::floor(time)!=time||minimum<0||delta<0||minimum+delta>255||
       std::floor(minimum)!=minimum||std::floor(delta)!=delta||a0<0||a1>180||a0>a1||
       std::floor(a0)!=a0||std::floor(a1)!=a1)
        throw std::runtime_error("Unsupported turtle combat parameters");
    p.bounce_ms=static_cast<unsigned>(time);p.drop_min=static_cast<unsigned>(minimum);
    p.drop_delta=static_cast<unsigned>(delta);p.angle_start=static_cast<int>(a0);p.angle_end=static_cast<int>(a1);
    return p;
}
TurtleContactOutcome turtle_contact(CollisionVec t,CollisionBounds tb,const HeroState& hero,
        CollisionBounds hb,const TurtleCombatParameters& p) {
    TurtleContactOutcome out;
    const float bottom=hero.position.y+hb.y+hb.height;
    if(bottom<static_cast<double>(tb.height)*.8+tb.y+t.y){out.defeat=true;return out;}
    const float center=hero.position.x+hb.x+hb.width*.5f-(t.x+tb.x+tb.width*.5f);
    const int sign=center>0?1:center<0?-1:0;
    out.damage={-p.damage,{p.damage_x*sign,bottom<t.y+tb.y+tb.height*.5f?-p.damage_y:p.damage_y},1107,0,false};
    return out;
}
std::uint8_t turtle_drop_kind(unsigned lives,float health,std::uint32_t& rng) {
    if(!std::isfinite(health)||health<0||health>5)throw std::runtime_error("Invalid drop-selection health");
    const int life=lives<3?static_cast<int>((3-lives)*21/3):5;
    // 0x45d210 calls the CRT truncating float-to-int helper0x5de530.
    const int armor=health>=4?(lives<3?45:20):static_cast<int>((4.-health)*(lives<3?80.:50.)*.25);
    const auto value=random15(rng)*1000/32768;
    if(value<static_cast<unsigned>(life))return 12;
    if(value<static_cast<unsigned>(life+armor))return 13;
    if(value<static_cast<unsigned>(life+armor+100))return 1;
    return 0;
}
std::vector<DropState> turtle_drops(CollisionVec center,const TurtleCombatParameters& p,
        unsigned lives,float health,std::uint32_t& rng,std::uint32_t& kinds) {
    const unsigned count=p.drop_min+random15(rng)*p.drop_delta/32768;
    std::vector<DropState> out;out.reserve(count);
    // Float radians and angle accumulator, as stored by0x4403d0/0x45d350.
    const float start=static_cast<float>(p.angle_start*3.1415927/180.);
    const float end=static_cast<float>(p.angle_end*3.1415927/180.);
    const float step=count?(end-start)/count:0;float angle=start;
    for(unsigned n=0;n<count;++n,angle+=step) {
        DropState d;d.kind=turtle_drop_kind(lives,health,kinds);d.position=center;
        const float dx=static_cast<float>(random15(rng)*2./32768),dy=static_cast<float>(random15(rng)*5./32768);
        d.velocity={static_cast<float>(std::cos(angle))*(dx+1),-static_cast<float>(std::sin(angle))*(dy+3)};
        if(d.kind==12||d.kind==13)d.gravity=0;
        out.push_back(d);
    }
    return out;
}
void drop_movement(DropState& d,std::uint8_t flags) {
    d.velocity.x=static_cast<float>(d.velocity.x*.98);d.velocity.y=static_cast<float>(d.velocity.y*.98);
    if(!d.owner_touch||d.age>20)d.owner=false;
    ++d.age;if(d.limit&&d.age>d.limit){d.enabled=false;return;}
    if(d.restitution<.1)d.restitution=0;
    if(!((flags&2)&&(!(flags&1)||d.position.y>0)))d.velocity.y+=d.gravity;
    d.owner_touch=false;
}
void drop_integrate(DropState& d,const CollisionWorld& world,CollisionBounds bounds) {
    const auto r=world.solve(d.position,d.velocity,bounds,0x62,d.restitution,.5f,.92);
    if(r.iteration_limit)throw std::runtime_error("Drop collision iteration limit reached");
    d.position={r.position.x+r.velocity.x,r.position.y+r.velocity.y};d.velocity=r.velocity;
    for(std::size_t n=0;n<r.contacts.size();++n)d.restitution=static_cast<float>(d.restitution*.92);
}
bool drop_contact(DropState& d) {
    if(!d.enabled)return false;
    if(d.owner){d.owner_touch=true;return false;}
    d.enabled=false;return true;
}
bool drop_visible(const DropState& d) {
    return d.enabled&&(!d.limit||d.age<=d.limit-100||((d.age-d.limit+100)/10&1));
}
} // namespace ag
