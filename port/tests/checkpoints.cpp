#include "alexgordon/level_session.hpp"
#include "alexgordon/object_contacts.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
std::size_t checks=0;
void check(bool value,const char* why) {++checks;if(!value)throw std::runtime_error(why);}
template<class F>void rejects(F f,const char* why) {
    bool rejected=false;try{f();}catch(const std::exception&){rejected=true;}check(rejected,why);
}
ag::IniFile ini(const std::string& text) {return ag::read_ini({text.begin(),text.end()},"synthetic checkpoint.ini");}
void unit() {
    // Known numeric draws from seed1, checked independently of session traces.
    std::uint32_t rng=1;
    const std::array<std::uint32_t,6> states{2745024U,3357800067U,415139642U,3884216597U,3403800452U,1030492215U};
    const std::array<std::size_t,6> clips{2,5,3,6,5,4};
    for(std::size_t n=0;n<states.size();++n) {
        check(ag::checkpoint_idle(rng)==clips[n],"known fixed-point idle selection");
        check(rng==states[n],"known wrapping RNG state");
    }
    const std::string valid="[sleep]\nname=x.tga\nframes=20\ntime=2000\n[default]\nbbx=-80\nbby=-150\nbbxs=160\nbbys=300\n";
    const auto clip=ag::read_checkpoint_clip(ini(valid),0);
    check(clip.frames==20 && clip.duration_ticks==200 && clip.bounds_y==-150 && clip.bounds_width==160,"synthetic valid definition fields");
    const auto changed=[&](const std::string& from,const std::string& to){auto s=valid;s.replace(s.find(from),from.size(),to);return ini(s);};
    rejects([&]{ag::read_checkpoint_clip(changed("frames=20","frames=garbage"),0);},"malformed number rejected");
    rejects([&]{ag::read_checkpoint_clip(changed("frames=20","frames=999999999999999999999"),0);},"integer overflow rejected");
    rejects([&]{ag::read_checkpoint_clip(changed("bbys=300","bbys=0"),0);},"zero interaction bounds rejected");
    rejects([&]{ag::read_checkpoint_clip(ini(valid),8);},"invalid preset index rejected");
    rejects([&]{ag::read_checkpoint_clip(ini("[sleep]\nname=x\nframes=4\ntime="),0);},"truncated definition rejected");
    ag::ObjectScene objects;ag::SceneInstance instance;
    instance.type=1104;instance.decoded=true;instance.original_index=0;
    instance.geometry_present=3;instance.geometry[0]=1;instance.geometry[1]=2;
    objects.scene.instances.push_back(instance);
    check(ag::decode_checkpoint_spawns(objects).at(0).y==2,"synthetic decoded identity");
    objects.scene.instances[0].original_index=1;
    rejects([&]{ag::decode_checkpoint_spawns(objects);},"mismatched identity rejected");
    objects.scene.instances[0].original_index=0;objects.scene.instances[0].geometry_present=1;
    rejects([&]{ag::decode_checkpoint_spawns(objects);},"missing y rejected");
    objects.scene.instances[0].geometry_present=3;objects.scene.instances[0].geometry[0]=std::numeric_limits<float>::infinity();
    rejects([&]{ag::decode_checkpoint_spawns(objects);},"nonfinite position rejected");
    std::vector<ag::ObjectContactBody> bodies{
        {0,{0,0},{},{0,0,20,20},true,1,0xffff,0xb72,true,true},
        {1,{100,0},{},{-80,-150,160,300},true,8,0,0,true,true}};
    check(ag::query_object_contacts(bodies).empty(),"strict checkpoint interaction edge has no contact");
    bodies[1].position.x=std::nextafter(100.f,0.f);
    check(ag::query_object_contacts(bodies).size()==1,"nextafter inside checkpoint edge contacts");
}
ag::ObjectScene fixture(const ag::ObjectScene& objects,bool overlap) {
    auto out=objects;
    const auto hero=std::find_if(out.scene.instances.begin(),out.scene.instances.end(),[](const auto& i){return i.type==1001;});
    for(auto& i:out.scene.instances) {
        if(i.type==1103){i.geometry[0]=6000;i.geometry[1]=1000;}
        if(i.type==1104) {
            i.geometry[0]=hero->geometry[0]+(overlap?0:300);
            i.geometry[1]=hero->geometry[1]-60;
        }
    }
    return out;
}
void corpus(const char* root) {
    ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));
    const auto objects=ag::decode_object_scene(map);const auto spawns=ag::decode_checkpoint_spawns(objects);
    check(spawns.size()==3,"three checkpoint instances");
    const std::array<std::size_t,3> ids{796,798,799};
    const std::array<ag::CollisionVec,3> positions{{{-1960,-560},{831,-179},{3409,-82}}};
    for(std::size_t n=0;n<3;++n)check(spawns[n].original_index==ids[n] && spawns[n].x==positions[n].x && spawns[n].y==positions[n].y,"corpus checkpoint identities/positions");
    ag::CheckpointDefinitions definitions(assets);
    const std::array<int,8> frames{20,4,10,10,10,20,15,15},ticks{200,20,50,50,50,100,75,75};
    for(std::size_t n=0;n<8;++n) {
        const auto& c=definitions.clip(n);
        check(c.frames==frames[n] && c.duration_ticks==ticks[n],"INI frame/tick counts");
        check(c.bounds_x==-80 && c.bounds_y==-150 && c.bounds_width==160 && c.bounds_height==300,"shared INI interaction bounds");
        check(c.frame_width()>0 && c.frame_height()>0 && c.image->rgba.size()==static_cast<std::size_t>(c.image->width*c.image->height*4),"every clip/mask resolves and strip divides");
    }
    ag::HeroAnimationPlayer animation;animation.select(definitions.clip(0),true,false,true);
    bool activated=false;std::uint32_t rng=1;
    for(int n=0;n<200;++n)ag::tick_checkpoint(animation,activated,definitions,rng);
    check(animation.looping() && animation.fixed_position()==20400,"sleep fixed-step102 has not wrapped at200 ticks");
    ag::tick_checkpoint(animation,activated,definitions,rng);
    check(!animation.looping() && animation.fixed_position()==0 && rng==1,"first sleep endpoint resets as nonloop without random draw");
    for(int n=0;n<202;++n)ag::tick_checkpoint(animation,activated,definitions,rng);
    check(animation.fixed_position()==20479 && animation.cycles()==2 && rng==1,"unchanged sleep endpoint holds without RNG");
    check(!ag::activate_checkpoint(animation,activated,1103,definitions) && !activated,"nonhero callback ignored");
    check(ag::activate_checkpoint(animation,activated,1001,definitions) && activated && animation.clip().section=="wake_up","hero activates wake-up");
    check(!ag::activate_checkpoint(animation,activated,1001,definitions),"repeat contact ignored");
    for(int n=0;n<20;++n)ag::tick_checkpoint(animation,activated,definitions,rng);
    check(animation.clip().section=="wake_up" && animation.fixed_position()==4080,"wake-up fixed-step204 before endpoint");
    ag::tick_checkpoint(animation,activated,definitions,rng);
    check(animation.clip().section=="idle1" && animation.fixed_position()==0 && rng==2745024U,"wake endpoint selects first idle with exact draw");
    animation.select(definitions.clip(2),false,false,true);
    // Two successive seed1 draws do not choose same idle; find a seed that does.
    std::uint32_t same_seed=0;
    for(;same_seed<100000;++same_seed){auto candidate=same_seed;if(ag::checkpoint_idle(candidate)==2)break;}
    rng=same_seed;for(int n=0;n<51;++n)ag::tick_checkpoint(animation,true,definitions,rng);
    check(animation.clip().section=="idle1" && animation.fixed_position()==10239 && animation.cycles()==1,"unchanged nonloop idle retains endpoint");
    auto expected_rng=rng;ag::checkpoint_idle(expected_rng);ag::tick_checkpoint(animation,true,definitions,rng);
    check(rng==expected_rng,"held endpoint draws again next tick");
    auto overlapped=fixture(objects,true);ag::LevelSession session(assets,map,overlapped,"data/maps/map1-1.map");
    const auto spawn=session.hero().state().position;
    check(!session.state().checkpoint && session.state().respawn_position.x==spawn.x && session.state().respawn_position.y==spawn.y,"initial respawn is original hero spawn");
    check(session.registration_order().size()==4,"three stationary checkpoints plus one hero");
    session.tick({});check(session.checkpoint_events().size()==3 && session.events().empty(),"all three overlap callbacks once, no pickup effects");
    for(std::size_t n=0;n<3;++n) {
        const auto& cp=session.checkpoints()[n];
        check(session.checkpoint_events()[n].original_index==ids[n],"equal-contact stable source order");
        check(cp.activated && cp.enabled && cp.registered && cp.animation.clip().section=="wake_up" && cp.animation.fixed_position()==0,"activation after animation tick retains enabled category8");
    }
    check(session.state().checkpoint==799 && session.state().respawn_position.x==spawn.x && session.state().respawn_position.y==spawn.y-60,"last callback wins stored respawn");
    check(session.state().score==0 && session.state().collected==0 && session.state().health==4,"checkpoint never changes score/count/health");
    session.tick({});check(session.checkpoint_events().empty(),"continued overlap does not reactivate");
    const auto view=session.camera();const auto phase=session.checkpoints()[0].animation.fixed_position();
    session.tick({},ag::Camera(0,0));
    check(!session.checkpoints()[0].active && session.checkpoints()[0].registered && session.checkpoints()[0].animation.fixed_position()==phase,"first offscreen tick freezes with stale registration");
    session.tick({},ag::Camera(0,0));check(!session.checkpoints()[0].registered,"second offscreen tick removes inactive registration");
    session.tick({},view);
    check(session.checkpoints()[0].active && session.checkpoints()[0].activated && session.checkpoints()[0].animation.fixed_position()==phase+204 && session.checkpoint_events().empty(),"reentry resumes wake without reactivation/reset");
    session.reset();session.tick({});check(session.checkpoint_events().size()==3,"fresh-session reset permits activation again");
    // Each authored checkpoint position is stored exactly, with hero placed
    // there only in an in-memory test fixture; this is not a gameplay route.
    for(std::size_t n=0;n<3;++n) {
        auto near=objects;
        for(auto& i:near.scene.instances)if(i.type==1001){i.geometry[0]=spawns[n].x;i.geometry[1]=spawns[n].y;}
        ag::LevelSession real(assets,map,near,"data/maps/map1-1.map");real.tick({});
        check(real.checkpoint_events().size()==1 && real.state().checkpoint==ids[n] && real.state().respawn_position.x==positions[n].x && real.state().respawn_position.y==positions[n].y,"each real checkpoint stores authored coordinates");
    }
    // Authored activity117x99, interaction160x300: hero intersects only the
    // latter at this offset; draw offsets/image dimensions do not set bounds.
    auto broader=fixture(objects,false);
    for(auto& i:broader.scene.instances)if(i.type==1104)i.geometry[0]=spawn.x+90;
    ag::LevelSession wide(assets,map,broader,"data/maps/map1-1.map");wide.tick({});
    check(wide.checkpoint_events().size()==3,"INI bounds permit contact outside narrower authored box");
    auto edge=fixture(objects,false);
    for(auto& i:edge.scene.instances)if(i.type==1104) {i.geometry[0]=spawn.x+460;i.geometry[1]=spawn.y-90;}
    ag::LevelSession touching(assets,map,edge,"data/maps/map1-1.map");touching.tick({},ag::Camera(spawn.x,spawn.y-90));
    check(!touching.checkpoints()[0].active,"authored left at viewport right is inactive");
    for(auto& i:edge.scene.instances)if(i.type==1104)i.geometry[0]=std::nextafter(i.geometry[0],-std::numeric_limits<float>::infinity());
    ag::LevelSession inside(assets,map,edge,"data/maps/map1-1.map");inside.tick({},ag::Camera(spawn.x,spawn.y-90));
    check(inside.checkpoints()[0].active && inside.checkpoint_events().empty(),"nextafter authored sliver activates without hero contact");
    auto mixed=overlapped;
    for(auto& i:mixed.scene.instances)if(i.type==1103) {
        i.geometry[0]=spawn.x;i.geometry[1]=spawn.y-60;
        // Use identical authored grid geometry so source order is the sole
        // ordering variable in this synthetic mixed-family capacity fixture.
        i.geometry[2]=-60;i.geometry[3]=-57;i.geometry[4]=117;i.geometry[5]=99;
    }
    ag::LevelSession capped(assets,map,mixed,"data/maps/map1-1.map");
    check(std::is_sorted(capped.registration_order().begin()+1,capped.registration_order().end()),"mixed family cell entries retain source order");
    capped.tick({});check(capped.events().size()==64 && capped.checkpoint_events().empty(),"first64 admitted pickups postpone checkpoints");
    capped.tick({});check(capped.events().size()==64 && capped.checkpoint_events().empty(),"second64 still postpone checkpoints");
    capped.tick({});check(capped.state().collected==181 && capped.checkpoint_events().size()==3,"remaining pickups and checkpoints share third contact queue");
    // Rendered quads use actual sprite offsets/vertical frame UVs and retain
    // layer/source identity, independently of activity and interaction boxes.
    const auto quads=session.quads(session.camera());
    const auto q=std::find_if(quads.begin(),quads.end(),[](const auto& a){return a.original_index==796;});
    check(q!=quads.end() && q->layer==23,"checkpoint quad preserves authored layer and identity");
    const auto screen=session.camera().world_to_screen(spawn.x-60,spawn.y-60-56);
    check(std::abs(q->quad.vertices[0].x-screen.x)<.001 && std::abs(q->quad.vertices[0].y-screen.y)<.001 &&
        q->quad.vertices[0].v==0 && q->quad.vertices[2].v==.25f,"wake frame uses sprite offsets and quarter-strip UVs");
    auto invalid=objects;invalid.scene.instances[796].header->parent_ref=1;
    rejects([&]{ag::LevelSession bad(assets,map,invalid,"data/maps/map1-1.map");},"unsupported checkpoint parent rejected");
    invalid=objects;invalid.scene.instances[796].geometry_present&=~4U;
    rejects([&]{ag::LevelSession bad(assets,map,invalid,"data/maps/map1-1.map");},"missing checkpoint bounds rejected");
    std::string reference;
    for(const unsigned hz:{100,30,60,120,144}) {
        ag::LevelSession run(assets,map,overlapped,"data/maps/map1-1.map");ag::SimulationClock clock;
        std::string trace;std::uint64_t previous=0;
        for(std::uint64_t frame=1;run.hero().state().tick<600;++frame) {
            const auto now=frame*1000000000ULL/hz;auto count=clock.advance(now-previous);previous=now;
            while(count-- && run.hero().state().tick<600) {
                // Fixed viewport exercises many idle RNG draws in common
                // registration order even after hero falls/leaves the fixture.
                run.tick(ag::demonstration_input(run.hero().state().tick),view);trace+=run.trace_row();
            }
        }
        check(run.checkpoints()[0].animation.clip().section.rfind("idle",0)==0,"trace exercises activated random idle");
        if(reference.empty())reference=trace;else check(trace==reference,"checkpoint animation/RNG/session trace agrees at five render schedules");
    }
}
}
int main(int argc,char** argv) {
    try{unit();if(argc>1)corpus(argv[1]);std::cout<<checks<<" checkpoint checks PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
