#include "alexgordon/hero_animation.hpp"
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
std::size_t checks=0;
void check(bool value,const char* message) {++checks;if(!value)throw std::runtime_error(message);}
void near(double value,double expected,const char* message) {check(std::abs(value-expected)<1e-5,message);}
template<class F>void fails(F f,const char* message) {
    bool failed=false;try{f();}catch(const std::runtime_error&){failed=true;}check(failed,message);
}
}
int main(int argc,char** argv) {
    try {
        // Numeric expectations follow 0x40e840 / 0x401540 / 0x4015b0, including
        // the extra tick caused by truncating fixed-point velocity.
        ag::HeroAnimationClip run;run.section="run";run.frames=15;run.duration_ticks=70;
        ag::HeroAnimationClip stand;stand.section="stand";stand.frames=10;stand.duration_ticks=75;
        ag::HeroAnimationClip jump;jump.section="jump_up";jump.frames=7;jump.duration_ticks=50;
        ag::HeroAnimationPlayer p;
        fails([&]{p.tick();},"unselected playback rejects");
        p.select(run);check(p.fixed_step()==219,"run fixed step");
        for(int i=0;i<70;++i)check(!p.tick(),"run before first endpoint");
        check(p.frame()==14&&p.fixed_position()==15330,"run tick70 phase");
        check(p.tick()&&p.frame()==0&&p.fixed_position()==189&&p.cycles()==1,"run wraps at71");
        p.select(run);check(p.fixed_position()==189,"same selection retains phase");
        p.select(run,true,false,true);check(p.fixed_position()==0,"forced reset");
        p.select(stand);check(p.fixed_step()==136,"stand fixed step");
        for(int i=0;i<75;++i)p.tick();
        check(p.frame()==9&&p.fixed_position()==10200,"stand tick75");
        check(p.tick()&&p.fixed_position()==96,"stand wraps at76");
        p.select(jump,false);check(p.fixed_step()==143,"jump step");
        for(int i=0;i<50;++i)check(!p.tick(),"jump before endpoint");
        check(p.tick()&&p.fixed_position()==7167&&p.frame()==6&&p.cycles()==1,"jump clamps51");
        check(p.tick()&&p.cycles()==2&&p.previous_cycles()==1,"clamped forward increments each tick");
        p.select(jump,false,true);check(p.fixed_position()==7167,"reverse starts last subframe");
        for(int i=0;i<50;++i)check(!p.tick(),"reverse before endpoint");
        check(p.tick()&&p.fixed_position()==0&&p.cycles()==1,"reverse clamps51");
        check(p.tick()&&p.cycles()==2,"clamped reverse increments each tick");
        p.select(jump,true,true);for(int i=0;i<50;++i)p.tick();
        check(p.tick()&&p.fixed_position()==7042,"reverse loop preserves remainder");
        jump.reverse=true;p.select(jump,true,false);check(p.reverse(),"clip reverse overrides request");
        p.tick();p.select(jump,true,false);
        check(p.fixed_position()==7167,"clip reverse vs request mismatch resets again");
        p.select(jump,true,true);p.tick();p.select(jump,true,true);
        check(p.fixed_position()==7024,"matching actual reverse flag retains phase");
        ag::HeroAnimationClip frozen;frozen.frames=1;frozen.duration_ticks=2000;p.select(frozen);
        check(p.fixed_step()==0&&!p.tick()&&p.frame()==0,"zero quantized step remains stationary");
        frozen.frames=0;fails([&]{p.select(frozen);},"zero frame rejection");

        // 0x410140: phase survives speed changes and duration rounds nearest/even.
        p.select(run,true,false,true);p.tick();const auto old_phase=p.fixed_position();
        p.set_speed(.3f);check(p.fixed_step()==731,"speed factor .3 uses rounded21-tick run duration");
        check(p.fixed_position()==old_phase&&p.cycles()==0,"speed change retains phase/cycles");
        p.tick();check(p.fixed_position()==old_phase+731,"new step applied on next tick");
        p.select(stand);check(p.fixed_step()==465,"selection uses retained speed and22.5 rounds to22");
        ag::HeroAnimationClip tie;tie.frames=1;tie.duration_ticks=5;
        p.set_speed(.5f);p.select(tie);check(p.fixed_step()==512,"2.5 duration rounds down to even2");
        tie.duration_ticks=7;p.select(tie,true,false,true);
        check(p.fixed_step()==256,"3.5 duration rounds up to even4");
        tie.duration_ticks=1;p.select(tie,true,false,true);
        check(p.fixed_step()==0&&!p.tick(),"duration rounded to zero freezes playback");
        const auto phase_before_invalid=p.fixed_position();
        for(const float speed:{0.f,-1.f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()})
            fails([&]{p.set_speed(speed);},"invalid speed rejected");
        check(p.speed()==.5f&&p.fixed_position()==phase_before_invalid,"invalid speed preserves playback state");
        fails([&]{p.set_speed(std::numeric_limits<float>::max());},"scaled duration integer overflow rejected");
        ag::HeroAnimationPlayer preset_speed;preset_speed.set_speed(2);preset_speed.select(run);
        check(preset_speed.fixed_step()==109,"speed configured before selecting first clip");
        p.set_speed(1);

        const std::string data="[default]\nbbx=-20\nbby=-130\nbbxs=40\nbbys=130\n[stand]\n"
            "name=data/stand.tga\nframes=10\ntime=750\nsprx=-38\nspry=-139\n";
        auto c=ag::read_hero_animation_clip(ag::read_ini({data.begin(),data.end()}),"stand");
        check(c.frames==10&&c.duration_ticks==75&&c.bounds_x==-20&&c.bounds_height==130,"INI fields/defaults");
        check(c.sprite_x==-38&&c.sprite_y==-139&&c.flip_dx==0&&!c.reverse,"INI signed offsets");
        auto image=std::make_shared<ag::Image>();image->width=66;image->height=1450;c.image=image;
        check(c.frame_width()==66&&c.frame_height()==145,"vertical frame extent");
        ag::Camera camera(0,0,1);
        auto q=ag::make_hero_quad(c,3,100,200,false,camera);
        near(q.vertices[0].x,462,"quad world x offset");near(q.vertices[0].y,361,"quad y offset");
        near(q.vertices[2].x,528,"quad width");near(q.vertices[2].y,506,"quad frame height");
        near(q.vertices[0].v,.3,"frame v top");near(q.vertices[2].v,.4,"frame v bottom");
        q=ag::make_hero_quad(c,3,100,200,true,camera);
        near(q.vertices[0].x,472,"mirror around bounds center");
        near(q.vertices[0].u,1,"mirror u left");near(q.vertices[1].u,0,"mirror u right");
        c.flip_dx=7;q=ag::make_hero_quad(c,0,100,200,true,camera);
        near(q.vertices[0].x,479,"explicit mirror correction");
        q=ag::make_hero_quad(c,0,100,200,false,camera,0,2,.5);
        near(q.vertices[0].x,424,"scale applies to sprite x offset");
        near(q.vertices[0].y,430.5,"scale applies to sprite y offset");
        near(q.vertices[2].x,556,"scale applies to width");near(q.vertices[2].y,503,"scale applies to height");
        q=ag::make_hero_quad(c,0,100,200,true,camera,0,2,.5);
        near(q.vertices[0].x,458,"scale applies after complete mirrored offset");
        check(c.bounds_x==-20&&c.bounds_y==-130&&c.bounds_width==40&&c.bounds_height==130,
              "visual scale retains unscaled interaction bounds");
        fails([&]{ag::make_hero_quad(c,0,0,0,false,camera,0,0,1);},"zero visual scale rejected");
        fails([&]{ag::make_hero_quad(c,0,0,0,false,camera,0,1,std::numeric_limits<double>::infinity());},
              "nonfinite visual scale rejected");
        fails([&]{ag::make_hero_quad(c,10,0,0,false,camera);},"out-of-range frame rejection");
        image->height=1451;fails([&]{c.frame_height();},"nonintegral strip rejection");

        // 0x4146f0 centers state10 at (x,y-bbHeight/2), even at angle0;
        // 0x401790/0x4017e0 rotate local corners before the camera transform.
        image->height=1450;c.section="jump_double";
        q=ag::make_hero_quad(c,3,100,200,false,camera);
        near(q.vertices[0].x,467,"roll centered x ignores sprite offset");
        near(q.vertices[0].y,362.5,"roll pivot uses half collision height");
        const auto zero=q;
        q=ag::make_hero_quad(c,3,100,200,false,camera,90);
        near(q.vertices[0].x,427.5,"quarter turn x");near(q.vertices[0].y,468,"quarter turn y");
        near(q.vertices[1].x,427.5,"quarter turn second corner x");
        near(q.vertices[1].y,402,"positive angle rotates counterclockwise in y-down coordinates");
        const auto mirrored=ag::make_hero_quad(c,3,100,200,true,camera,90);
        for(std::size_t i=0;i<4;++i) {
            near(mirrored.vertices[i].x,q.vertices[i].x,"roll mirror preserves centered geometry x");
            near(mirrored.vertices[i].y,q.vertices[i].y,"roll mirror preserves centered geometry y");
            near(mirrored.vertices[i].u,1-q.vertices[i].u,"roll mirror reverses texture u");
            near(mirrored.vertices[i].v,q.vertices[i].v,"roll mirror retains frame v");
        }
        q=ag::make_hero_quad(c,3,100,200,false,camera,-90);
        near(q.vertices[0].x,572.5,"negative quarter turn x");near(q.vertices[0].y,402,"negative quarter turn y");
        q=ag::make_hero_quad(c,3,100,200,false,camera,180);
        near(q.vertices[0].x,533,"half turn x");near(q.vertices[0].y,507.5,"half turn y");
        q=ag::make_hero_quad(c,3,100,200,false,ag::Camera(100,135,2),90);
        near(q.vertices[0].x,255,"roll camera center and zoom x");near(q.vertices[0].y,366,"roll camera center and zoom y");
        for(int angle=0;angle<=360;angle+=8) {
            q=ag::make_hero_quad(c,3,100,200,false,camera,angle);
            double center_x=0,center_y=0;
            for(const auto& v:q.vertices){center_x+=v.x/4.;center_y+=v.y/4.;}
            // Renderer vertices are float32: allow one ULP near screen500.
            check(std::abs(center_x-500)<5e-5,"full turn retains pivot x");
            check(std::abs(center_y-435)<5e-5,"full turn retains pivot y");
            check(std::abs(std::hypot(q.vertices[1].x-q.vertices[0].x,q.vertices[1].y-q.vertices[0].y)-66)<1e-4,
                  "full turn retains sprite width");
        }
        for(std::size_t i=0;i<4;++i) {
            near(q.vertices[i].x,zero.vertices[i].x,"full turn closes x");
            near(q.vertices[i].y,zero.vertices[i].y,"full turn closes y");
        }
        fails([&]{ag::make_hero_quad(c,0,0,0,false,camera,std::numeric_limits<double>::infinity());},
              "nonfinite angle rejected");
        q=ag::make_hero_quad(c,3,100,200,false,camera,90,.5,2);
        near(q.vertices[0].x,355,"scaled roll width/height rotate around same pivot");
        near(q.vertices[0].y,451.5,"scaled roll retains unscaled collision pivot");

        if(argc>1) {
            ag::AssetSource source(argv[1]);ag::HeroAnimationSet animations(source);
            for(const auto* name:{"stand","run","walk","crouch","brake","jump_up","jump_down","jump_double"}) {
                const auto& clip=animations.clip(name);
                check(clip.frame_width()>0&&clip.frame_height()>0,"corpus strip valid");
                check(clip.bounds_x==-20&&clip.bounds_y==-130&&clip.bounds_width==40&&clip.bounds_height==130,
                      "corpus default bounds");
                check(clip.image->rgba.size()==static_cast<std::size_t>(clip.image->width)*clip.image->height*4,
                      "corpus composed image size");
                p.select(clip);for(int i=0;i<1000;++i){p.tick();check(p.frame()>=0&&p.frame()<clip.frames,"corpus phase in strip");}
            }
            check(animations.clip("run").duration_ticks==70,"corpus run duration");
            check(animations.clip("stand").frame_height()==145,"corpus stand frame extent");
            for(const auto* name:{"swim","swim_idle","swim_idle_in","damage"}) {
                const auto& clip=animations.clip(name);
                check(clip.frame_width()>0&&clip.frame_height()>0,"new corpus vertical strips valid");
                const bool horizontal=clip.section=="swim"||clip.section=="swim_idle_in";
                check(clip.bounds_x==(horizontal?-56:-20)&&clip.bounds_y==(horizontal?-67:-130)&&
                      clip.bounds_width==(horizontal?130:40)&&clip.bounds_height==(horizontal?40:130),
                      "new corpus explicit/default bounds");
                check(clip.image->rgba.size()==static_cast<std::size_t>(clip.image->width)*clip.image->height*4,
                      "new corpus composed mask image size");
                bool translucent=false;
                for(std::size_t i=3;i<clip.image->rgba.size();i+=4)if(clip.image->rgba[i]!=255){translucent=true;break;}
                check(translucent,"new corpus has composed transparency");
                p.set_speed(.3f);p.select(clip,false);for(int i=0;i<1000;++i){p.tick();
                    check(p.frame()>=0&&p.frame()<clip.frames,"new corpus speed phase remains in strip");}
                p.select(clip,false,true);for(int i=0;i<1000;++i){p.tick();
                    check(p.frame()>=0&&p.frame()<clip.frames,"new corpus reverse phase remains in strip");}
            }
            check(animations.clip("swim").frames==15&&animations.clip("swim").duration_ticks==100,
                  "corpus swim frames/duration");
            check(animations.clip("swim_idle").frames==15&&animations.clip("swim_idle").duration_ticks==100,
                  "corpus water idle frames/duration");
            check(animations.clip("swim_idle_in").frames==3&&animations.clip("swim_idle_in").duration_ticks==15,
                  "corpus water transition frames/duration");
            check(animations.clip("damage").frames==2&&animations.clip("damage").duration_ticks==10,
                  "corpus damage frames/duration");
        }
        std::cout<<"hero animation checks="<<checks<<" PASS (evidence-derived subset)\n";return 0;
    }catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
