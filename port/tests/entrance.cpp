#include "alexgordon/level_session.hpp"
#include "alexgordon/object_contacts.hpp"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
unsigned checks=0;
void check(bool value,const char* why){++checks;if(!value)throw std::runtime_error(why);}
template<class F>void rejects(F f,const char* why){try{f();}catch(const std::exception&){++checks;return;}throw std::runtime_error(why);}
ag::HeroAnimationClip clip() {ag::HeroAnimationClip c;c.section="flag";c.frames=16;c.duration_ticks=70;return c;}
void unit() {
    ag::EntrancePresentation presentation;
    bool jittered=false,negative=false,positive=false;
    for(unsigned y=0;y<=32;++y)for(unsigned x=0;x<=32;++x) {
        const auto p=presentation.vertices()[y*33+x];
        check(p.x>=0&&p.x<=1&&p.y>=0&&p.y<=1,"mesh clips signed jitter to image extent");
        check(std::abs(p.x-x/32.f)<=.3f/32+.000001f&&std::abs(p.y-y/32.f)<=.3f/32+.000001f,"mesh jitter stays inside recovered .3-cell radius");
        jittered|=p.x!=x/32.f||p.y!=y/32.f;
        if(x&&x<32){negative|=p.x<x/32.f;positive|=p.x>x/32.f;}
    }
    check(jittered&&negative&&positive,"mesh uses irregular vertices and signed rather than one-sided random jitter");
    auto mesh_image=std::make_shared<ag::Image>();mesh_image->width=576;mesh_image->height=494;
    const std::array<float,7> geometry{100,200,-288,-247,576,494,0};
    ag::EntranceState mesh_state;mesh_state.phase=ag::EntrancePhase::Destroying;mesh_state.present[0]=mesh_state.present[1]=true;
    const ag::Camera mesh_camera(0,0,2);
    auto mesh=presentation.mesh(mesh_image,geometry,mesh_state,mesh_camera);
    check(mesh.size()==2,"mesh emits precisely present or unexpired cells");
    check(mesh[0].vertices[1].x==mesh[1].vertices[0].x&&mesh[0].vertices[1].y==mesh[1].vertices[0].y&&
        mesh[0].vertices[2].x==mesh[1].vertices[3].x&&mesh[0].vertices[2].y==mesh[1].vertices[3].y,"jittered cells share edge positions without cracks");
    for(const auto& q:mesh)for(const auto& v:q.vertices) {
        const auto p=mesh_camera.world_to_screen(geometry[0]+geometry[2]+v.u*geometry[4],geometry[1]+geometry[3]+v.v*geometry[5]);
        check(std::abs(v.x-p.x)<.0001&&std::abs(v.y-p.y)<.0001,"mesh UV follows original image coordinate at transformed shared vertex");
    }
    mesh_state.present[0]=false;mesh_state.lifetime[0]=24;
    presentation.tick(mesh_state,geometry);
    check(presentation.particle_state().size()==4,"one detached cell emits rock dust spark ray once");
    for(unsigned kind=0;kind<4;++kind) {
        const auto& p=presentation.particle_state()[kind];
        check(p.kind==kind&&p.age_ms==0&&p.lifetime_ms>=(kind==0?700U:250U)&&
            p.lifetime_ms<(kind==0?1200U:kind==3?500U:750U),"four emitter kinds retain recovered lifetime ranges");
    }
    const auto first_rock=presentation.particle_state()[0];
    check(first_rock.vx>=-2.5&&first_rock.vx<=-1.5&&first_rock.vy>=-7.5&&first_rock.vy<=-6.5,"left-half rock impulse uses -2,-7 plus .5 radial jitter");
    mesh_state.lifetime[0]=23;presentation.tick(mesh_state,geometry);
    check(presentation.particle_state().size()==4&&presentation.particle_state()[0].age_ms==10,"existing particles progress without duplicate emission");
    check(presentation.particle_state()[0].x==first_rock.x+first_rock.vx&&presentation.particle_state()[0].y==first_rock.y+first_rock.vy,"particle position advances by recovered per-tick impulse");
    mesh=presentation.mesh(mesh_image,geometry,mesh_state,mesh_camera);
    check(mesh[0].vertices[0].color[3]==234&&mesh[1].vertices[0].color[3]==255,"jittered mesh preserves detached fade and opaque attached cells");
    const auto first_vertex=presentation.vertices()[0];presentation.reset();
    check(presentation.particle_state().empty()&&presentation.vertices()[0].x==first_vertex.x&&presentation.vertices()[0].y==first_vertex.y,"reset clears particles and reproduces visual seed mesh");
    mesh_state.present[0]=false;mesh_state.lifetime[0]=24;presentation.tick(mesh_state,geometry);
    mesh_state.phase=ag::EntrancePhase::Open;
    for(unsigned n=0;n<120;++n)presentation.tick(mesh_state,geometry);
    check(presentation.particle_state().empty()&&presentation.mesh(mesh_image,geometry,mesh_state,mesh_camera).empty(),"open gate lets effects finish and keeps mesh absent");
    ag::EntranceSimulation gate;std::array<bool,1024> one{};one[12]=true;gate.reset(one);
    ag::HeroAnimationPlayer flag;auto c=clip();flag.select(c);
    gate.tick_entrance();gate.tick_flag(flag);
    check(gate.state().phase==ag::EntrancePhase::Idle&&gate.state().flag_ms==0&&flag.fixed_position()==0,"idle gate and flag do not progress");
    check(!gate.contact(1107)&&gate.contact(1001)&&!gate.contact(1001),"hero-only once activation");
    gate.tick_entrance();gate.tick_flag(flag);
    check(gate.state().flag_ms==10&&gate.state().flag_scale==0,"first flag update uses old zero time");
    for(unsigned i=1;i<50;++i){gate.tick_entrance();gate.tick_flag(flag);}
    check(gate.state().flag_ms==500&&gate.state().flag_scale==.98f,"500ms stored time still has490ms scale");
    gate.tick_entrance();gate.tick_flag(flag);check(gate.state().flag_scale==1,"scale clamps after500ms");
    for(unsigned i=51;i<100;++i){gate.tick_entrance();gate.tick_flag(flag);}
    check(gate.state().phase==ag::EntrancePhase::RaisingFlag&&gate.state().flag_ms==1000,"entrance update before flag observes prior990ms");
    gate.tick_entrance();gate.tick_flag(flag);
    check(gate.state().phase==ag::EntrancePhase::Destroying&&gate.state().remaining==1,"threshold transition does not detach in same tick");
    gate.tick_entrance();check(gate.state().remaining==0&&gate.state().detached==1&&gate.state().lifetime[12]==24,"new cell has250ms lifetime including current10ms pass");
    for(unsigned i=0;i<24;++i)gate.tick_entrance();
    check(gate.state().phase==ag::EntrancePhase::Destroying&&gate.state().detached==1&&gate.state().lifetime[12]==0,"expiry pass counts previously active cell");
    gate.tick_entrance();check(gate.state().phase==ag::EntrancePhase::Open&&gate.state().detached==0,"following pass makes entrance ready");
    gate.reset({});check(gate.contact(1001),"transparent gate can activate");
    for(unsigned i=0;i<101;++i){gate.tick_entrance();gate.tick_flag(flag);}
    gate.tick_entrance();check(gate.state().phase==ag::EntrancePhase::Open,"empty alpha grid completes first destruction pass without dividing by zero");
    std::array<bool,1024> full{};full.fill(true);gate.reset(full);gate.contact(1001);
    for(unsigned i=0;i<101;++i){gate.tick_entrance();gate.tick_flag(flag);}
    gate.tick_entrance();check(gate.state().remaining==1019&&gate.state().detached==5,"exactly five eligible cells detach per destruction update");
    unsigned updates=1;
    while(gate.state().phase!=ag::EntrancePhase::Open&&updates<300){gate.tick_entrance();++updates;}
    check(updates==230,"1024 cells need205 batches plus25 passes to report all expired");
    ag::Image image;image.width=image.height=64;image.rgba.resize(64*64*4);
    image.rgba[3]=3;check(!ag::entrance_alpha_cells(image)[0],"integer mean3/4 is zero");
    image.rgba[3]=4;check(ag::entrance_alpha_cells(image)[0],"integer mean4/4 is eligible");
    image.rgba.pop_back();rejects([&]{ag::entrance_alpha_cells(image);},"truncated alpha image accepted");
    image={};rejects([&]{ag::entrance_alpha_cells(image);},"zero alpha image accepted");
    const auto read_flag=[](const std::string& text){return ag::read_entrance_flag_clip(ag::read_ini(std::vector<std::uint8_t>(text.begin(),text.end())));};
    const std::string ini="[flag]\nname=flag.tga\nframes=16\ntime=700\nsprx=0\nspry=0\n";
    check(read_flag(ini).duration_ticks==70,"synthetic flag duration conversion");
    rejects([&]{read_flag("[flag]\nname=flag.tga\nframes=16\ntime=700\nsprx=0\nspry=");},"truncated required flag field accepted");
    const auto replace=[&](const std::string& from,const std::string& to){auto text=ini;text.replace(text.find(from),from.size(),to);return text;};
    rejects([&]{read_flag(replace("frames=16","frames=16bad"));},"malformed flag integer accepted");
    rejects([&]{read_flag(replace("frames=16","frames=0"));},"zero-frame flag accepted");
    rejects([&]{read_flag(replace("time=700","time=-10"));},"negative flag duration accepted");
    ag::HeroSimulation hero;ag::HeroVitals vitals;ag::HeroEnvironment env;
    check(hero.begin_win()&&!hero.begin_win(),"win request only once");
    check(!hero.damage(vitals,{-1,{1,2}})&&!hero.bounce(1,100),"win rejects damage and bounce");
    ag::HeroInput held;held.direction=-1;held.jump=held.crouch=true;held.vertical=1;
    hero.movement(held,env,vitals);check(hero.state().animation=="stand"&&!hero.state().facing_left&&!hero.state().jumping,"win waiting ignores input");
    env.entrance_ready=true;hero.movement(held,env,vitals);
    check(hero.state().velocity.y==1.1400001049041748f,"two win updates use promoted float0.6 constant at0x60d188");
    check(hero.state().win_phase==2&&hero.state().animation=="win"&&!hero.state().animation_loop,"ready grounded hero selects nonloop victory");
    env.animation_ended=true;hero.movement({},env,vitals);
    check(hero.state().win_phase==3&&hero.state().win_wait==0&&hero.state().animation=="stand","victory endpoint starts post-win wait");
    for(unsigned i=0;i<150;++i)hero.movement(held,env,vitals);
    check(!hero.state().win_complete&&hero.state().win_wait==150,"wait reaches150 without callback");
    hero.movement({},env,vitals);check(hero.state().win_phase==4&&hero.state().win_complete,"next update exposes completion once");
    hero.reset({});check(!hero.state().win_phase&&!hero.state().win_complete&&hero.begin_win(),"fresh reset permits win again");
    hero.reset({});env={};vitals={};for(unsigned n=0;n<8;++n)hero.movement({},env,vitals);
    check(hero.state().airborne&&hero.begin_win(),"airborne win fixture");env.entrance_ready=true;env.animation_ended=true;
    hero.movement(held,env,vitals);check(hero.state().win_phase==1&&hero.state().animation!="win","ready exit still waits for grounded hero");
    hero.reset({});vitals={};check(hero.damage(vitals,{-10,{}})&&hero.begin_win(),"entrance contact does not invent a health/death gate");
    hero.movement({},env,vitals);check(hero.state().win_phase==2&&!hero.state().death_complete,"win progression takes precedence over pending death");
}
ag::ObjectScene placed(const ag::ObjectScene& original,float x,float y) {
    auto out=original;for(auto& i:out.scene.instances)if(i.type==1001){i.geometry[0]=x;i.geometry[1]=y;}return out;
}
std::string corpus(const char* root) {
    ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));
    const auto objects=ag::decode_object_scene(map);const auto spawns=ag::decode_entrance_spawns(objects);
    check(spawns.size()==1,"one real entrance/flag pair");const auto& spawn=spawns[0];
    check(spawn.entrance==487&&spawn.flag==488&&spawn.folder==524&&spawn.entrance_layer==18&&spawn.flag_layer==30,"authored identities and layers");
    check(spawn.contact_bounds.x==-8&&spawn.contact_bounds.y==53&&spawn.contact_bounds.width==86&&spawn.contact_bounds.height==194,
        "prototype offsets plus authored rectangle yield narrow doorway bounds");
    auto bad=objects;bad.links[487].parent.reset();rejects([&]{ag::decode_entrance_spawns(bad);},"missing folder accepted");
    bad=objects;bad.links[524].children={487};rejects([&]{ag::decode_entrance_spawns(bad);},"missing flag accepted");
    bad=objects;bad.links[524].children.push_back(488);rejects([&]{ag::decode_entrance_spawns(bad);},"ambiguous flag accepted");
    bad=objects;bad.scene.instances[488].header->parent_ref=0;rejects([&]{ag::decode_entrance_spawns(bad);},"serialized flag parent mismatch accepted");
    bad=objects;bad.scene.instances[487].geometry[6]=1;rejects([&]{ag::decode_entrance_spawns(bad);},"rotated gate accepted");
    bad=objects;bad.scene.prototypes[37].image_path.clear();rejects([&]{ag::decode_entrance_spawns(bad);},"missing door path accepted");
    ag::EntranceDefinitions definitions(assets);ag::HeroAnimationSet hero_clips(assets);
    check(definitions.flag.frames==16&&definitions.flag.duration_ticks==70&&definitions.flag.frame_height()>0,"external flag definition and strip decode");
    check(hero_clips.clip("win").frames==20&&hero_clips.clip("win").duration_ticks==100,"real victory20-frame1000ms definition");
    ag::HeroAnimationPlayer victory;victory.select(hero_clips.clip("win"),false);
    for(unsigned n=0;n<100;++n)check(!victory.tick(),"victory does not finish before quantized endpoint");
    check(victory.tick()&&victory.frame()==19,"victory ends on advance101");
    const auto door=ag::load_map_image(assets,spawn.door_path);const auto mask=ag::entrance_alpha_cells(*door.image);
    const auto eligible=std::count(mask.begin(),mask.end(),true);
    check(eligible>0&&eligible<1024&&!door.mask_path.empty(),"real masked door has transparent and eligible cells");
    std::cout<<"door "<<door.image->width<<'x'<<door.image->height<<" eligible="<<eligible<<'\n';
    // Edge checks use recovered contact bounds, independent of hero movement.
    const auto overlap=[&](float x,float y){return ag::query_object_contacts({
        {1,{x,y},{},{-20,-130,40,130},true,1,0xffff,0xb72,true,true},
        {487,{5984,-273},{},spawn.contact_bounds,true,8,0,0,true,true}}).size();};
    check(!overlap(5956,-100)&&overlap(std::nextafter(5956.f,6000.f),-100),"strict left doorway edge and nextafter");
    check(!overlap(6082,-100)&&overlap(std::nextafter(6082.f,6000.f),-100),"strict right doorway edge and nextafter");
    const float first_y=std::nextafter(-220.f,0.f),second_y=std::nextafter(first_y,0.f);
    check(!overlap(6019,-220)&&!overlap(6019,first_y)&&overlap(6019,second_y),
        "top edge: first ULP lost in float local-bound addition, second overlaps");
    const auto fixture=placed(objects,6019,-100);
    ag::LevelSession s(assets,map,fixture,"data/maps/map1-1.map");
    const auto actors=[](const ag::LevelSession& session,std::size_t id) {
        std::vector<ag::DrawQuad> result;
        for(const auto& q:session.quads(session.camera()))if(q.original_index==id)result.push_back(q.quad);
        return result;
    };
    const auto same_image=[](const ag::DrawQuad& q,const std::shared_ptr<const ag::Image>& image) {
        return q.image&&q.image->width==image->width&&q.image->height==image->height&&q.image->rgba==image->rgba;
    };
    const auto outer_door=[&](const ag::LevelSession& session) {
        const auto q=actors(session,487);
        check(q.size()==4&&same_image(q[0],door.image)&&same_image(q[1],definitions.eye)&&
            same_image(q[2],definitions.eye)&&same_image(q[3],definitions.eye_plate.image),
            "closed doorway draws outer door, two pupils, eyelids; no premature crystal");
        const auto& g=spawn.door_geometry;
        const auto eyelid=session.camera().world_to_screen(g[0]+g[2]+definitions.eye_plate.x,g[1]+g[3]+definitions.eye_plate.y);
        check(q[3].vertices[0].x==static_cast<float>(eyelid.x)&&q[3].vertices[0].y==static_cast<float>(eyelid.y),
            "eyelids use authored offsets and cover pupils");
    };
    const auto crystal_door=[&](const ag::LevelSession& session,bool transforming) {
        const auto q=actors(session,487);
        check(q.size()>=2&&same_image(q[0],definitions.crystal.image)&&same_image(q[1],definitions.gate.image),
            "transformed doorway draws crystal back then crystal front");
        const auto& g=spawn.door_geometry;
        for(unsigned i=0;i<2;++i) {
            const auto& part=i==0?definitions.crystal:definitions.gate;
            const auto p=session.camera().world_to_screen(g[0]+g[2]+part.x,g[1]+g[3]+part.y);
            check(q[i].vertices[0].x==static_cast<float>(p.x)&&q[i].vertices[0].y==static_cast<float>(p.y),
                "crystal pieces retain authored position through transformation");
        }
        if(transforming) {
            check(q.size()>2,"breaking outer door overlays persistent crystal doorway");
            bool faded=false,opaque=false,effects=false;
            for(std::size_t i=2;i<q.size();++i) {
                if(!same_image(q[i],door.image)) {effects=true;continue;}
                for(const auto& v:q[i].vertices) {
                    faded|=v.color[3]==244; // 240ms left of250ms on first detach pass.
                    opaque|=v.color[3]==255;
                }
            }
            check(faded&&opaque,"first detached cells have244 alpha while attached cells remain opaque");
            check(effects,"detachment renders original rock/dust/spark/ray effects above breaking mesh");
        } else for(std::size_t i=2;i<q.size();++i)
            check(!same_image(q[i],door.image)&&!same_image(q[i],definitions.eye)&&!same_image(q[i],definitions.eye_plate.image),
                "open doorway retains crystals and finishing particles without outer door or eyes");
    };
    // Discover the exit without entering its narrow contact region.
    ag::LevelSession idle(assets,map,placed(objects,5850,-100),"data/maps/map1-1.map");idle.tick({});
    check(idle.entrances()[0].simulation.state().phase==ag::EntrancePhase::Idle,"idle presentation fixture stays outside doorway");
    outer_door(idle);
    auto idle_flag=actors(idle,488);
    check(idle_flag.size()==1&&same_image(idle_flag[0],idle.entrances()[0].stick_image),
        "idle exit has bare flagpole with no animated raised flag");
    check(s.state().collected==0&&s.state().stars==0,"zero collectibles at exit fixture");s.tick({});
    outer_door(s);
    const auto centered_eye=s.camera().world_to_screen(spawn.door_geometry[0]+spawn.door_geometry[2]+definitions.eye_x0-definitions.eye->width/2,
        spawn.door_geometry[1]+spawn.door_geometry[3]+definitions.eye_y0-definitions.eye->height/2);
    check(actors(s,487)[1].vertices[0].x==static_cast<float>(centered_eye.x)&&
        actors(s,487)[1].vertices[0].y==static_cast<float>(centered_eye.y),"activated pupil is centered on authored eye coordinates");
    check(s.state().phase==ag::SessionPhase::Winning&&s.hero().state().win_phase==1,"contact starts win without coins or stars");
    check(s.entrances()[0].simulation.state().flag_activated&&s.completion_events().empty(),"flag activation precedes completion");
    const auto flag_quads=[&]{const auto quads=s.quads(s.camera());return std::count_if(quads.begin(),quads.end(),[](const auto& q){return q.original_index==488;});};
    check(flag_quads()==1,"zero-scale flag skipped safely; authored flagstick remains visible");
    check(!s.request_retry()&&!s.damage({-1,{}}),"winning session rejects retry and damage");
    for(unsigned i=0;i<8;++i)s.tick({});
    check(flag_quads()==2,"flag growth renders strip and stick separately");
    const auto growing_flag=actors(s,488)[1];
    // Real flag frame90x50; at80ms its scale is .14 and rise227.24px.
    const auto growing_origin=s.camera().world_to_screen(6235.5,-52.76);
    check(same_image(growing_flag,definitions.flag.image)&&
        std::abs(growing_flag.vertices[1].x-growing_flag.vertices[0].x-12.6f)<.001f&&
        std::abs(growing_flag.vertices[0].x-static_cast<float>(growing_origin.x))<.001f&&
        std::abs(growing_flag.vertices[0].y-static_cast<float>(growing_origin.y))<.001f,
        "flag starts small near pole base rather than fully raised");
    const auto before=s.completion_trace_row();const auto hero_before=s.hero().state().tick;
    s.tick({},ag::Camera(-6000,-1000));
    check(s.entrances()[0].simulation.state().flag_ms==80,"offscreen folder freezes flag; activation contact follows first movement pass");
    check(s.hero().state().tick==hero_before+1&&s.completion_trace_row()!=before,"hero continues while exit is offscreen");
    unsigned completed=0;
    bool transformed=false,opened=false,raised=false;
    for(unsigned n=0;n<1000&&s.state().phase!=ag::SessionPhase::Completed;++n){
        s.tick({});completed+=s.completion_events().size();
        const auto& entrance=s.entrances()[0].simulation.state();
        if(!raised&&entrance.flag_ms>=1000) {
            const auto q=actors(s,488);
            const auto& g=spawn.stick_geometry;const auto p=s.camera().world_to_screen(g[0]+g[2]+g[4]*.5,g[1]+g[3]);
            check(q.size()==2&&same_image(q[1],definitions.flag.image)&&
                std::abs(q[1].vertices[0].y-static_cast<float>(p.y))<.001f&&
                std::abs(q[1].vertices[1].x-q[1].vertices[0].x-definitions.flag.frame_width())<.001f,
                "flag reaches pole top at full scale after one second");
            raised=true;
        }
        if(!transformed&&entrance.phase==ag::EntrancePhase::Destroying&&entrance.remaining<static_cast<unsigned>(eligible)) {
            crystal_door(s,true);transformed=true;
        }
        if(!opened&&entrance.phase==ag::EntrancePhase::Open){crystal_door(s,false);opened=true;}
    }
    check(raised&&transformed&&opened,"presentation fixture covers flag rise, transformation and persistent open doorway");
    check(completed==1&&s.state().phase==ag::SessionPhase::Completed,"real WRF exit fixture completes exactly once");
    const auto endpoint=s.hero().state().tick;const auto frozen=s.trace_row();
    check(s.entrances()[0].simulation.state().phase==ag::EntrancePhase::Open&&s.hero().state().win_wait==150,
        "terminal state follows both destruction and full post-animation wait");
    check(s.completion_events()[0].entrance==487&&s.completion_events()[0].flag==488,"event preserves authored pair identities");
    ag::HeroInput held;held.direction=-1;held.jump=true;
    s.tick(held);check(s.completion_events().empty()&&s.trace_row()==frozen,"completed hold clears event and freezes gameplay");
    crystal_door(s,false);check(actors(s,488).size()==2,"completed hold retains raised flag");
    check(!s.request_retry()&&!s.damage({-1,{}}),"terminal completed state rejects retry and damage");
    s.reset();check(s.state().phase==ag::SessionPhase::Playing&&!s.hero().state().win_phase&&!s.entrances()[0].simulation.state().flag_activated,
        "R-style reset restores gate, flag and hero eligibility");
    outer_door(s);check(actors(s,488).size()==1,"reset restores outer door and bare flagpole immediately");
    idle.reset();idle.tick({});outer_door(idle);
    check(actors(idle,488).size()==1&&idle.entrances()[0].simulation.state().flag_ms==0,
        "rediscovery after reset restores intact door and bare flagpole");
    unsigned again=0;for(unsigned n=0;n<1000&&s.state().phase!=ag::SessionPhase::Completed;++n){s.tick({});again+=s.completion_events().size();}
    check(again==1,"reset permits a second completion");
    ag::LevelSession outside(assets,map,placed(objects,5850,-100),"data/maps/map1-1.map");
    outside.tick({});check(!outside.hero().state().win_phase&&!outside.entrances()[0].simulation.state().flag_activated,"image overlap outside doorway does not activate exit");
    ag::LevelSession lethal(assets,map,fixture,"data/maps/map1-1.map");lethal.damage({-10,{}});lethal.tick({});
    check(lethal.state().phase==ag::SessionPhase::Winning&&lethal.hero().state().death_requested,"same-tick lethal/contact follows original win precedence");
    for(unsigned n=0;n<800&&lethal.state().phase!=ag::SessionPhase::Completed;++n)lethal.tick({});
    check(lethal.state().phase==ag::SessionPhase::Completed&&lethal.state().lives==3,"winning contact supersedes death progression without fabricated life loss");
    ag::LevelSession endpoint_contact(assets,map,fixture,"data/maps/map1-1.map");endpoint_contact.damage({-10,{}});
    const ag::Camera far(-6000,-1000);
    for(unsigned n=0;n<500;++n) {
        const auto& a=endpoint_contact.hero().animation();
        if(a.clip().section=="die"&&a.fixed_position()+a.fixed_step()>=(a.clip().frames<<10))break;
        endpoint_contact.tick({},far);
    }
    check(endpoint_contact.state().lives==3&&endpoint_contact.hero().animation().clip().section=="die",
        "death endpoint/contact fixture waits one update before life callback");
    endpoint_contact.tick({});
    check(endpoint_contact.state().phase==ag::SessionPhase::Winning&&endpoint_contact.state().lives==2,
        "death endpoint consumes life before same-tick entrance contact starts win");
    check(std::count(endpoint_contact.lifecycle_events().begin(),endpoint_contact.lifecycle_events().end(),ag::LifecycleEvent::LifeLost)==1,
        "endpoint/contact retains one already-published life-lost notice");
    std::string reference,visual_reference;
    for(const unsigned hz:{100,30,60,120,144}) {
        ag::LevelSession run(assets,map,fixture,"data/maps/map1-1.map");ag::SimulationClock clock;
        std::uint64_t frame=0,tick=0;unsigned notices=0;std::string trace;std::ostringstream visual;
        while(tick<1600) {
            ++frame;auto count=clock.advance(frame*1000000000ULL/hz-(frame-1)*1000000000ULL/hz);
            while(count--&&tick<1600) {
                if(tick==800)run.reset(); // Exercise repeatability in the same deterministic trace.
                run.tick(held);++tick;notices+=run.completion_events().size();
                auto row=run.completion_trace_row();row.pop_back();
                trace+=std::to_string(tick)+'\t'+row+'\t'+run.trace_row();
                for(const auto& particle:run.entrances()[0].presentation.particle_state())
                    visual<<tick<<':'<<particle.kind<<':'<<particle.image<<':'<<particle.age_ms<<':'<<particle.lifetime_ms
                        <<':'<<std::hexfloat<<particle.x<<':'<<particle.y<<':'<<particle.vx<<':'<<particle.vy<<':'<<particle.rotation<<';';
            }
        }
        check(notices==2&&run.state().phase==ag::SessionPhase::Completed,"two complete cycles at every render rate");
        if(reference.empty())reference=trace;else check(reference==trace,"completion plus full-session traces agree at five rates");
        if(visual_reference.empty())visual_reference=visual.str();else check(visual_reference==visual.str(),"exit particle timing positions lifetimes and random choices agree at five rates");
    }
    std::cout<<"real fixture endpoint="<<endpoint<<" ticks PASS\n";return reference;
}
}
int main(int argc,char** argv) {
    try {
        if(argc>3)throw std::runtime_error("Usage: entrance_tests [asset-root [new-recon-trace]]");
        std::filesystem::path output;
        if(argc==3){output=std::filesystem::weakly_canonical(argv[2]);
            if(output.parent_path()!=std::filesystem::weakly_canonical("recon")||std::filesystem::exists(output))
                throw std::runtime_error("Trace must be a new file directly under recon/");}
        unit();const auto trace=argc>1?corpus(argv[1]):std::string{};
        if(!output.empty()){std::ofstream out(output,std::ios::binary);out<<trace;out.close();if(!out)throw std::runtime_error("Trace write failed");}
        std::cout<<"entrance checks="<<checks<<" PASS\n";return 0;
    }catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
