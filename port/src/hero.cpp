#include "alexgordon/hero.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace ag {
namespace {
void validate_vitals(const HeroVitals& v) {
    if(!std::isfinite(v.health)||!std::isfinite(v.maximum_health)||v.maximum_health<0||
       !std::isfinite(v.air)||!std::isfinite(v.maximum_air)||v.maximum_air<0)
        throw std::runtime_error("Invalid hero vitals");
}
void accelerate(float& speed,float acceleration,float cap) {
    // 0x41fa00 stores the sum before testing its cap.
    if(std::abs(speed)>=cap)return;
    speed=std::clamp(speed+acceleration,-cap,cap);
}
}
bool hero_water_at(std::uint8_t flags,float y,CollisionBounds b,bool midpoint) {
    // 0x41ce50/0x41ce90: preserve operand order; no arbitrary kill plane.
    const double bottom=midpoint?static_cast<double>(b.height)*.5+b.y+y:
        static_cast<double>(b.y)+y+b.height;
    return (flags&2) && (!(flags&1)||bottom>0);
}
HeroSimulation::HeroSimulation(CollisionVec spawn) { reset(spawn); }
void HeroSimulation::reset(CollisionVec spawn,std::uint8_t flags) {
    if (!std::isfinite(spawn.x) || !std::isfinite(spawn.y))
        throw std::runtime_error("Nonfinite hero spawn");
    state_ = {}; state_.position = spawn;
    previous_direction_ = 0; previous_jump_ = false;
    previous_crouch_=false;
    // 0x412310 uses stored spawn Y, not animation midpoint, on reset.
    if((flags&2) && (!(flags&1)||spawn.y>0)) {
        state_.swimming=true;state_.in_water=true;state_.previous_water=true;
        state_.animation="swim_idle";
    }
}
bool HeroSimulation::damage(HeroVitals& v,const HeroDamage& request) {
    validate_vitals(v);
    if(!std::isfinite(request.delta)||!std::isfinite(request.impulse.x)||!std::isfinite(request.impulse.y))
        throw std::runtime_error("Nonfinite hero damage");
    auto& s=state_;
    // 0x41d250 rejects requests during either death or win progression.
    if((request.delta<0 && s.immunity_ticks) || s.death_requested || s.win_phase ||
       (request.source_type==206 && request.source_state==1 && request.protection))return false;
    const float x=s.velocity.x+request.impulse.x,y=request.impulse.y+s.velocity.y;
    if(!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Hero impulse overflow");
    s.velocity={x,y};
    if(request.delta<0) {
        v.health=std::clamp(v.health+request.delta,0.f,v.maximum_health);
        s.immunity_ticks=100;s.flash_phase=5;s.damage_pending=true;++s.damage_count;
        if(v.health<=0){s.death_requested=true;s.scale_x=s.scale_y=s.animation_speed=1;}
    }
    return true;
}
void HeroSimulation::respawn(CollisionVec spawn,std::uint8_t flags) {
    // 0x412310 does not clear facing or angle. Tick/damage totals are portable
    // diagnostics retained across a life, unlike a fresh-session reset.
    const auto previous=state_;
    reset(spawn,flags);
    state_.facing_left=previous.facing_left;state_.angle_degrees=previous.angle_degrees;
    state_.tick=previous.tick;state_.damage_count=previous.damage_count;
}
bool HeroSimulation::bounce(float velocity,unsigned milliseconds) {
    if(!std::isfinite(velocity)||velocity<0||milliseconds<20||milliseconds>655350)
        throw std::runtime_error("Invalid hero bounce");
    auto& s=state_;if(s.death_requested||s.win_phase)return false;
    s.velocity.y-=velocity;s.boost_impulse={0,-velocity};
    s.boost_total=s.boost_remaining=milliseconds/10-1;
    s.jumping=true;s.double_jump=false;s.climbing=false;s.animation="jump_up";
    s.animation_loop=false;s.animation_reverse=false;return true;
}
bool HeroSimulation::launch(CollisionVec impulse,unsigned milliseconds) {
    if(!std::isfinite(impulse.x)||!std::isfinite(impulse.y)||milliseconds<20||milliseconds>655350)
        throw std::runtime_error("Invalid hero launch");
    auto& s=state_;if(s.death_requested||s.win_phase)return false;
    s.velocity.x+=impulse.x;s.velocity.y+=impulse.y;
    s.boost_impulse=impulse;
    s.boost_total=s.boost_remaining=milliseconds/10-1;
    s.jumping=true;s.double_jump=false;s.airborne=true;s.grounded=false;s.climbing=false;
    s.animation="jump_up";s.animation_loop=false;s.animation_reverse=false;return true;
}
void HeroSimulation::apply_platform_carry(CollisionVec delta) {
    auto& s=state_;
    s.position.x+=delta.x;s.position.y+=delta.y;
    if(s.velocity.y>=0){s.velocity.y=0;s.grounded=true;s.airborne=false;s.ticks_since_floor=0;}
}
void HeroSimulation::set_climbing(bool active,bool is_rope) {
    auto& s=state_;
    if(s.death_requested||s.win_phase)active=false;
    s.climbing=active;s.climbing_rope=active&&is_rope;s.climb_moving=false;
    if(active){s.velocity={};s.jumping=false;s.double_jump=false;s.airborne=false;s.ticks_since_floor=0;}
    else{s.animation_speed=1.0f;}
}
void HeroSimulation::drive_climb(CollisionVec velocity,const std::string& animation,bool facing_left,bool moving) {
    auto& s=state_;
    if(!s.climbing)return;
    s.velocity=velocity;
    s.facing_left=facing_left;
    s.climb_moving=moving;
    s.airborne=false;s.grounded=false;s.ticks_since_floor=0;
    s.animation=animation;s.animation_loop=true;s.animation_reverse=false;s.animation_speed=1.0f;
}
void HeroSimulation::add_velocity(CollisionVec delta) {
    state_.velocity.x+=delta.x;
    state_.velocity.y+=delta.y;
}
bool HeroSimulation::begin_win() {
    if(state_.win_phase)return false;
    state_.win_phase=1;state_.scale_x=state_.scale_y=state_.animation_speed=1;return true;
}
void HeroSimulation::movement(const HeroInput& input) {
    HeroVitals v;movement(input,{},v);
}
void HeroSimulation::movement(const HeroInput& input,const HeroEnvironment& environment,HeroVitals& vitals) {
    if (input.direction < -1 || input.direction > 1)
        throw std::runtime_error("Hero direction must be -1, 0 or 1");
    if(input.vertical < -1 || input.vertical>1)throw std::runtime_error("Hero vertical input must be -1, 0 or 1");
    validate_vitals(vitals);
    auto& s = state_;
    if(s.immunity_ticks)--s.immunity_ticks;
    s.flash_phase=s.flash_phase < -4?5:s.flash_phase-1;
    if(s.win_phase) {
        // 0x4128bc..0x412a48: win precedes death and bypasses normal input,
        // swimming, hazard damage and the normal speed cap; WRF still runs.
        if(!s.airborne){if(s.ticks_since_floor>6)s.airborne=true;}
        else if(!s.ticks_since_floor)s.airborne=false;
        s.previous_water=s.in_water;
        s.in_water=hero_water_at(environment.map_flags,s.position.y,environment.bounds);
        s.velocity.x=static_cast<float>(s.velocity.x*.9);
        s.velocity.y=static_cast<float>(s.velocity.y*.9);
        // Fresh 0x412910 references 0x60d188. Saved REA byte read in
        // b5d2_evidence_03.json is000000403333e33f: promoted float .6,
        // rather than the nearest double representation of decimal .6.
        s.velocity.y=static_cast<float>(static_cast<double>(s.velocity.y)+static_cast<double>(.6f));
        if(s.win_phase==1&&!s.airborne) {
            s.animation=environment.entrance_ready?"win":"stand";
            s.animation_loop=!environment.entrance_ready;s.animation_reverse=false;
            if(environment.entrance_ready)s.win_phase=2;
        } else if(s.win_phase==2&&environment.animation_ended) {
            s.animation="stand";s.animation_loop=true;s.animation_reverse=false;
            s.win_phase=3;s.win_wait=0;
        } else if(s.win_phase==3) {
            if(s.win_wait<150)++s.win_wait;
            else {s.win_phase=4;s.win_complete=environment.entrance_ready;}
        }
        if(s.ticks_since_floor<std::numeric_limits<unsigned>::max())++s.ticks_since_floor;
        ++s.tick;return;
    }
    if(s.death_requested) {
        // 0x412aab..0x412b99: normal-input/water helpers are bypassed. WRF
        // collision and integration still run afterwards (0x40acc0).
        if(!s.airborne) {if(s.ticks_since_floor>6)s.airborne=true;}
        else if(!s.ticks_since_floor)s.airborne=false;
        s.previous_water=s.in_water;
        s.in_water=hero_water_at(environment.map_flags,s.position.y,environment.bounds);
        s.velocity.x=static_cast<float>(s.velocity.x*.9);
        s.velocity.y=static_cast<float>(s.velocity.y*.9);
        s.velocity.y=static_cast<float>(static_cast<double>(s.velocity.y)+static_cast<double>(.6f));
        if(!s.airborne && s.animation!="die") {
            s.animation="die";s.animation_loop=false;s.animation_reverse=false;
        } else if(s.animation=="die" && environment.animation_ended) {
            s.death_complete=true;
        }
        if(s.ticks_since_floor<std::numeric_limits<unsigned>::max())++s.ticks_since_floor;
        ++s.tick;return;
    }
    if(s.climbing) {
        if(input.direction) s.facing_left=input.direction<0;
        if(input.jump && !previous_jump_) {
            s.climbing=false;s.climbing_rope=false;s.animation_speed=1.0f;
            s.jumping=true;s.double_jump=false;s.boost_remaining=50;s.boost_total=50;
            s.boost_impulse={0,-1.7f};s.velocity.y=-3.0f;
            s.animation="jump_up";s.animation_loop=false;s.animation_reverse=false;
        } else {
            s.velocity={static_cast<float>(input.direction)*2.0f,static_cast<float>(input.vertical)*2.5f};
            s.climb_moving=(input.direction!=0||input.vertical!=0);
            s.airborne=false;s.grounded=false;s.ticks_since_floor=0;
            if(s.animation!="stair"&&s.animation!="v_rope"&&s.animation!="h_rope"&&s.animation!="d_rope")
                s.animation=s.climbing_rope?"v_rope":"stair";
            s.animation_loop=true;s.animation_reverse=false;
            s.animation_speed=1.0f;
        }
    } else if(s.swimming) {
        swim(input,environment,vitals);
    } else {
        normal_movement(input,environment,vitals);
    }
    // 0x412d20..0x412d81: map bit4 damage uses the current selected bounds.
    // Every normal clip has the default bounds; water selection supplies its
    // swim bounds unless idle has completed (all values loaded by HeroLevel).
    const auto bounds=(s.animation=="swim"||s.animation=="swim_idle_in")?
        environment.swim_bounds:environment.normal_bounds;
    if((environment.map_flags&4) && static_cast<double>(bounds.y)+s.position.y+bounds.height>-1 && !environment.protection)
        damage(vitals,{-.25f,{},1001,0,false});
    // 0x4126b0 caps combined speed before collision, including normal slice.
    const float speed = std::sqrt(s.velocity.x*s.velocity.x+s.velocity.y*s.velocity.y);
    if (speed > 50) { s.velocity.x = s.velocity.x*50/speed; s.velocity.y = s.velocity.y*50/speed; }
    // 0x412efb..0x412f22: normal, unattached hero rotates only in state10.
    // The one-frame jump_double asset is rolled by this transform, not playback.
    s.angle_degrees = s.animation == "jump_double" ?
        s.angle_degrees + (s.facing_left ? 8.f : -8.f) : 0.f;
    if (s.ticks_since_floor < std::numeric_limits<unsigned>::max()) ++s.ticks_since_floor;
    s.damage_pending=false;
    previous_direction_ = input.direction; previous_jump_ = input.jump;
    previous_crouch_=input.crouch;
    ++s.tick;
}
void HeroSimulation::normal_movement(const HeroInput& input,const HeroEnvironment& environment,HeroVitals& vitals) {
    auto& s=state_;
    // 0x414420: six-tick floor grace and immediate recovery after contact.
    if (!s.airborne) { if (s.ticks_since_floor > 6) s.airborne = true; }
    else if (!s.ticks_since_floor) s.airborne = false;
    s.previous_water=s.in_water;
    s.in_water=hero_water_at(environment.map_flags,s.position.y,environment.bounds);
    if (input.direction) s.facing_left = input.direction < 0;
    // 0x4131d0: lava_boots/ice_boots (cContext::slot 5 -> environment.protection) cancel ice slipperiness.
    const bool slippery_ice = s.ice && !environment.protection;
    const double damping = slippery_ice ? .99 : .9;
    s.velocity.x = static_cast<float>(s.velocity.x * damping);
    s.velocity.y = static_cast<float>(s.velocity.y * damping);
    if (!slippery_ice && input.direction != previous_direction_) s.velocity.x = 0;
    // 0x4132f8..0x413438 and 0x41fa00. No acceleration once |vx|>=cap.
    const float cap = s.airborne ? 3.f : input.crouch ? .75f : input.walk ? 1.5f : 3.f;
    const double acceleration = !s.airborne && (input.walk || input.crouch) ? .1 : 1.;
    const double surface = !s.airborne && slippery_ice ? .04 : 1.;
    if (std::abs(s.velocity.x) < cap) {
        s.velocity.x = static_cast<float>(s.velocity.x + input.direction * acceleration * surface);
        if (s.velocity.x > cap) s.velocity.x = cap;
        else if (s.velocity.x < -cap) s.velocity.x = -cap;
    }
    s.velocity.y = static_cast<float>(s.velocity.y + .6);
    if (!s.airborne && s.velocity.y > 0) s.jumping = false;
    if(s.damage_pending){s.animation="damage";s.animation_loop=false;s.animation_reverse=false;}
    // 0x4134b7..0x4134e7: physics precedes the held damage animation gate.
    if(s.animation!="damage" || (!s.damage_pending && environment.animation_ended)) {
        const bool jump_edge = input.jump && !previous_jump_;
        bool fresh_jump = false;
        if (!s.jumping) {
            if (input.jump && !s.airborne) {
                s.jumping = true; s.double_jump = false; s.boost_remaining = 50;
                s.boost_total=50;s.boost_impulse={0,-1.7f};
                s.velocity.y = static_cast<float>(s.velocity.y - 3.);
                s.animation = "jump_up"; fresh_jump = true;
            }
        } else {
            if (!s.double_jump && jump_edge && s.boost_remaining < s.boost_total*80/100) {
                s.double_jump = true; s.boost_remaining = 50;
                s.boost_total=50;s.boost_impulse={0,-1.3f};
                s.velocity.y = static_cast<float>(s.velocity.y - 2.);
                s.animation = "jump_double";
            }
            if (s.boost_remaining) {
                // 0x413575..0x4135e9: float intermediates, then divide by50.
                const float factor = s.boost_impulse.y;
                const float numerator = static_cast<float>(s.boost_remaining) * factor;
                const float boost = numerator * (1.f / static_cast<float>(s.boost_total));
                s.velocity.y += boost; --s.boost_remaining;
            } else s.jumping = false;
        }
        if (!fresh_jump) {
            if (s.airborne && s.velocity.y > 0) s.animation = "jump_down";
            else if (!s.jumping) s.animation = input.direction ?
                (input.crouch ? "crouch" : input.walk ? "walk" : "run") : "stand";
        }
        s.animation_loop=s.animation!="jump_up" && s.animation!="jump_down" && s.animation!="jump_double";
        s.animation_reverse=false;
    }
    // 0x412cbc..0x412cd4 and 0x41c010: entry follows normal movement;
    // the new water clip is selected on the following swimming update.
    if(!s.jumping && hero_water_at(environment.map_flags,s.position.y,environment.bounds,true)) {
        s.swimming=true;s.swim_boost=0;vitals.air=vitals.maximum_air;
    }
}
void HeroSimulation::swim(const HeroInput& input,const HeroEnvironment& e,HeroVitals& v) {
    auto& s=state_;
    if(e.map_flags&1) {
        s.previous_water=s.in_water;s.in_water=hero_water_at(e.map_flags,s.position.y,e.bounds);
    }
    if(input.direction)s.facing_left=input.direction<0;
    accelerate(s.velocity.x,static_cast<float>(input.direction*.1),2);
    // 0x413aad..0x413bf8: water surface band is absolute Y90..120.
    if(!(e.map_flags&1))accelerate(s.velocity.y,static_cast<float>(input.vertical*.1),1.5f);
    else if(s.position.y<90)s.velocity.y=static_cast<float>(s.velocity.y+static_cast<double>(.6f));
    else if(s.position.y<=120 && s.velocity.y<=static_cast<double>(-.1f))
        s.velocity.y=static_cast<float>(s.velocity.y*static_cast<double>(.4f));
    else accelerate(s.velocity.y,input.jump?-.1f:static_cast<float>(input.vertical*.1),1.5f);
    s.velocity.y=static_cast<float>(s.velocity.y+static_cast<double>(.001f));
    const bool surface=(e.map_flags&1) &&
        static_cast<double>(e.swim_bounds.y)+s.position.y-e.swim_bounds.height*1.5<0;
    if(surface && input.jump) {
        s.scale_x=s.scale_y=s.animation_speed=1;s.jumping=true;s.double_jump=false;
        s.boost_remaining=50;s.boost_total=50;s.boost_impulse={0,-1.7f};s.velocity.y=static_cast<float>(s.velocity.y-3.);
        s.animation="jump_up";s.animation_loop=false;s.animation_reverse=false;
        s.swimming=false;v.air=0;return;
    }
    if(surface && s.animation=="swim_idle")v.air=v.maximum_air;
    else {
        v.air=std::clamp(static_cast<float>(v.air-10.),0.f,v.maximum_air);
        if(v.air<.01f) {
            damage(v,{-1,{},1001,0,false});
            const float refill=static_cast<float>(v.maximum_air*static_cast<double>(.33f));
            v.air=std::clamp(v.air+refill,0.f,v.maximum_air);
        }
    }
    s.velocity.x=static_cast<float>(s.velocity.x*static_cast<double>(.97f));
    s.velocity.y=static_cast<float>(s.velocity.y*static_cast<double>(.97f));
    if(input.direction) {
        if(s.animation=="swim_idle") {
            s.animation="swim_idle_in";s.animation_loop=false;s.animation_reverse=true;
        } else if(s.animation!="swim_idle_in" || e.animation_ended) {
            s.animation="swim";s.animation_loop=true;s.animation_reverse=false;
        }
    } else {
        if(s.animation=="swim") {
            s.animation="swim_idle_in";s.animation_loop=false;s.animation_reverse=false;
        } else if(s.animation!="swim_idle_in" || e.animation_ended) {
            s.animation="swim_idle";s.animation_loop=true;s.animation_reverse=false;
        }
    }
    if((input.crouch!=previous_crouch_ || (!(e.map_flags&1) && input.jump && !previous_jump_)) && s.swim_boost<=50)
        s.swim_boost=100;
    if(s.swim_boost) {
        v.air=std::clamp(static_cast<float>(v.air-20.),0.f,v.maximum_air);--s.swim_boost;
        const float fraction=static_cast<float>(s.swim_boost)/100.f;
        const float angle=static_cast<float>(static_cast<double>(s.swim_boost)*12.566370964050293/100.);
        // CRT helper0x5dedd0 is not reconstructed. std::sin is a provisional
        // identification for the visual pulse; never used in collision bounds.
        const float wave=static_cast<float>(std::sin(static_cast<double>(angle)));
        const bool idle=s.animation=="swim_idle"||s.animation=="swim_idle_in";
        s.scale_x=static_cast<float>(idle?1.-wave*.25*fraction:wave*.5*fraction+1.);
        s.scale_y=static_cast<float>(idle?wave*.5*fraction+1.:1.-wave*.25*fraction);
    }
    if(100u-s.swim_boost<50) {
        s.animation_speed=.3f;
        if(input.direction)s.velocity.x=static_cast<float>(input.direction*static_cast<double>(.3f)+s.velocity.x);
        else s.velocity.y=static_cast<float>((!input.vertical&&s.animation!="swim")?
            static_cast<double>(-.3f)+s.velocity.y:input.vertical*static_cast<double>(.3f)+s.velocity.y);
    } else s.animation_speed=1;
}
void HeroSimulation::collide_and_integrate(const CollisionWorld& world, CollisionBounds bounds) {
    auto& s = state_;
    const auto result = world.solve(s.position, s.velocity, bounds);
    if (result.iteration_limit) throw std::runtime_error("Collision iteration limit reached");
    s.position = result.position; s.velocity = result.velocity;
    s.grounded = result.grounded; s.ice = false;
    for (const auto& contact : result.contacts) {
        if (contact.normal.y < -.2f) s.ticks_since_floor = 0;
        if (contact.flags & 4) s.ice = true;
    }
    // 0x412fd0 integrates the post-collision velocity without a dt multiplier.
    s.position.x += s.velocity.x; s.position.y += s.velocity.y;
}
std::uint64_t SimulationClock::advance(std::uint64_t ns) {
    const auto whole = ns / tick_ns;
    remainder_ += ns % tick_ns;
    const auto extra = remainder_ / tick_ns;
    remainder_ %= tick_ns;
    return whole + extra;
}
} // namespace ag
