#include "alexgordon/pickup_effects.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace ag {
namespace {
constexpr float pi=3.1415927410125732421875f,tau=6.283185482025146484375f;
float direction(CameraPoint a,CameraPoint b) {
    // CRT atan2/cos/sin/fmod identification is inference from call contracts;
    // library internals are not reconstructed. Angle normalization:0x41f890.
    float angle=static_cast<float>(std::atan2(b.y-a.y,b.x-a.x));
    if(angle<0)angle+=tau;
    return angle;
}
float wrapped(float angle) {angle=std::fmod(angle,tau);return angle<0?angle+tau:angle;}
CameraPoint target(const IniFile& ini,const char* group,const char* x,const char* y) {
    const auto a=ini.integer(group,x),b=ini.integer(group,y);
    if(!a||!b||*a < -4096||*a>4096||*b < -4096||*b>4096)
        throw std::runtime_error("Invalid pickup HUD target");
    return {static_cast<double>(*a),static_cast<double>(*b)};
}
}
PickupEffectTargets read_pickup_effect_targets(const IniFile& ini) {
    return {target(ini,"scores","text_x","text_y"),target(ini,"life","text_x","text_y"),
        target(ini,"life","text_x","text_y"),target(ini,"star","text_x","text_y")};
}
PickupEffects::PickupEffects(const AssetSource& assets,PickupEffectTargets targets):targets_(targets) {
    const std::array<const char*,3> paths{"data/fx/glow_spot.gif","data/fx/firework_spark.gif","data/fx/bomb_spark.gif"};
    for(unsigned n=0;n<paths.size();++n)arrival_images_[n]=load_map_image(assets,paths[n]).image;
}
unsigned PickupEffects::random(){rng_=rng_*0x343fdU+0x269ec3U;return (rng_>>16)&0x7fffU;}
CollisionVec PickupEffects::radial(float radius) {
    CollisionVec v{(random()%10000)/10000.f-.5f,(random()%10000)/10000.f-.5f};
    const float length=std::hypot(v.x,v.y);if(length>.001f){v.x/=length;v.y/=length;}
    const float distance=radius*((random()%10000)/10000.f);return {v.x*distance,v.y*distance};
}
void PickupEffects::arrive(CameraPoint target) {
    // 0x42c280: one glow150ms and two particles each of both spark kinds,
    // lifetime250+random<150ms; 300-particle pool0x42c130. No reward callback.
    for(unsigned kind=0;kind<3;++kind)for(unsigned n=0;n<(kind?2U:1U);++n) {
        if(arrivals_.size()==300)return;
        PickupArrival p;p.kind=kind;p.lifetime_ms=kind?250+random()%150:150;
        p.x=static_cast<float>(target.x);p.y=static_cast<float>(target.y);
        if(kind){const auto position=radial(24),velocity=radial(1.5f);p.x+=position.x;p.y+=position.y;p.vx=velocity.x;p.vy=velocity.y;}
        arrivals_.push_back(p);
    }
}
void PickupEffects::spawn(std::uint8_t kind,const HeroAnimationClip& clip,int frame,CameraPoint screen) {
    if(!std::isfinite(screen.x)||!std::isfinite(screen.y)||std::abs(screen.x)>1000000||std::abs(screen.y)>1000000)
        throw std::runtime_error("Invalid pickup effect position");
    clip.frame_width();clip.frame_height();
    if(clip.frames<1||clip.frames>65535||clip.duration_ticks<1||clip.duration_ticks>65535||frame<0||frame>=clip.frames)
        throw std::runtime_error("Invalid pickup effect animation");
    CameraPoint destination;
    switch(kind) {
    case 0:case 1:destination=targets_.score;break;
    case 12:destination=targets_.life;break;
    case 13:destination=targets_.health;break;
    case 18:destination=targets_.star;break;
    default:throw std::runtime_error("Unsupported pickup effect kind");
    }
    if(!std::isfinite(destination.x)||!std::isfinite(destination.y))throw std::runtime_error("Invalid pickup effect target");
    // 0x42c130/0x42c690: bounded100-slot pool replaces the oldest entry.
    if(flights_.size()==100)flights_.erase(flights_.begin());
    PickupFlight flight;flight.clip=clip;flight.position=screen;flight.target=destination;
    flight.slow=kind>1;flight.angle=direction(screen,flight.slow?CameraPoint{400,300}:destination);
    flight.fixed_position=frame<<10;flights_.push_back(std::move(flight));
}
void PickupEffects::collect(const LevelSession& session,const Camera& view) {
    for(const auto& event:session.events()) {
        const auto p=std::find_if(session.pickups().begin(),session.pickups().end(),[&](const auto& p){return p.original_index==event.original_index;});
        if(p!=session.pickups().end())spawn(event.kind,p->animation.clip(),p->animation.frame(),view.world_to_screen(p->position.x,p->position.y));
        else {
            const auto d=std::find_if(session.drops().begin(),session.drops().end(),[&](const auto& d){return d.original_index==event.original_index;});
            if(d==session.drops().end())throw std::runtime_error("Pickup effect event has no actor");
            spawn(event.kind,d->animation.clip(),d->animation.frame(),view.world_to_screen(d->position.x,d->position.y));
        }
    }
}
void PickupEffects::tick() {
    for(auto& p:arrivals_){p.age_ms+=10;p.x+=p.vx;p.y+=p.vy;if(p.kind)p.vy+=.01f;}
    arrivals_.erase(std::remove_if(arrivals_.begin(),arrivals_.end(),[](const auto& p){return p.age_ms>p.lifetime_ms;}),arrivals_.end());
    flights_.erase(std::remove_if(flights_.begin(),flights_.end(),[this](auto& f){
        f.elapsed_ms+=10;
        const int length=f.clip.frames<<10,step=length/f.clip.duration_ticks;
        f.fixed_position=(f.fixed_position+(f.clip.reverse?-step:step)+length)%length;
        const float dx=static_cast<float>(f.target.x-f.position.x),dy=static_cast<float>(f.target.y-f.position.y);
        if(std::sqrt(dx*dx+dy*dy)-f.speed<1){arrive(f.target);return true;} // Before acceleration:0x42be50.
        const float desired=direction(f.position,f.target);
        float delta=desired-f.angle;
        if(std::abs(delta)>=pi)delta+=f.angle<desired?-tau:tau;
        const float t=std::min(f.elapsed_ms/10000.f,1.f);
        const float turn=f.slow?tau*t*t:tau; // Table0x628ab4, exponent2 at0x60d1f0.
        f.angle=wrapped(f.angle+std::clamp(delta,-turn,turn));
        const float maximum=f.slow?8.f:20.f;
        f.speed=f.speed<maximum?f.speed+(f.slow?.05f:.5f):maximum;
        f.position.x=static_cast<float>(f.position.x+static_cast<float>(std::cos(f.angle))*f.speed);
        f.position.y=static_cast<float>(f.position.y+static_cast<float>(std::sin(f.angle))*f.speed);
        return false;
    }),flights_.end());
}
std::vector<DrawQuad> PickupEffects::quads() const {
    std::vector<DrawQuad> out;out.reserve(flights_.size());const Camera screen(400,300);
    for(const auto& f:flights_)out.push_back(make_hero_quad(f.clip,f.fixed_position>>10,f.position.x,f.position.y,false,screen));
    const auto curve=[](float t,float knee,float a,float b,float c){return t<=knee?a+(b-a)*t/knee:b+(c-b)*(t-knee)/(1-knee);};
    for(const auto& p:arrivals_)if(const auto& image=arrival_images_[p.kind]) {
        const float t=std::min(1.f,static_cast<float>(p.age_ms)/p.lifetime_ms);
        const float scale=p.kind?1:curve(t,.3f,5,2.5f,0);
        const float alpha=p.kind?curve(t,.1f,0,128,0):curve(t,.3f,0,64,128);
        if(scale<=0||alpha<=0)continue;
        DrawQuad q;q.image=image;q.additive=true;
        const std::array<std::array<float,2>,4> uv{{{0,0},{1,0},{1,1},{0,1}}};
        for(unsigned n=0;n<4;++n){const float x=p.x+(uv[n][0]-.5f)*image->width*scale,y=p.y+(uv[n][1]-.5f)*image->height*scale;
            q.vertices[n]={x,y,uv[n][0],uv[n][1],{255,255,255,static_cast<std::uint8_t>(std::clamp(std::lround(alpha),0L,255L))}};}
        out.push_back(std::move(q));
    }
    return out;
}
} // namespace ag
