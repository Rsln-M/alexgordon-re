#include "alexgordon/guidance.hpp"
#include "alexgordon/level_session.hpp"
#include <iostream>
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace {
unsigned checks=0;
void check(bool x,const char* why){++checks;if(!x)throw std::runtime_error(why);}
template<class F> void rejects(F f,const char* why){bool ok=false;try{f();}catch(const std::exception&){ok=true;}check(ok,why);}
void geometry() {
    ag::GuidanceSpawn s;s.position={100,200};s.bounds={-40,-60,80,98};
    const ag::CollisionBounds b{0,0,10,10};
    check(ag::guidance_overlap(s,{60,140},b),"strict interior overlap");
    for(const auto p:{ag::CollisionVec{50,150},{140,150},{70,130},{70,238}})
        check(!ag::guidance_overlap(s,p,b),"edge touch excluded");
    check(!ag::guidance_overlap(s,{-100,150},b,150),"150 radius exact touch excluded");
    check(ag::guidance_overlap(s,{-99,150},b,150),"150 radius entry");
    check(ag::guidance_overlap(s,{-110,150},b,170),"170 active hysteresis");
    check(!ag::guidance_overlap(s,{-120,150},b,170),"170 radius exact touch excluded");
    rejects([&]{ag::guidance_overlap(s,{std::numeric_limits<float>::quiet_NaN(),0},b);},"nonfinite overlap rejected");
    rejects([&]{ag::guidance_overlap(s,{0,0},{0,0,0,1});},"empty bounds rejected");
    rejects([&]{ag::guidance_overlap(s,{0,0},b,-1);},"negative expansion rejected");
    ag::ObjectScene invalid;invalid.scene.instances.resize(1);
    rejects([&]{ag::decode_guidance_spawns(invalid);},"mismatched links rejected");
}
void corpus(const char* root) {
    ag::AssetSource source(root);const auto map=ag::read_map(source.read("data/maps/map1-1.map"));
    const auto objects=ag::decode_object_scene(map);const auto spawns=ag::decode_guidance_spawns(objects);
    check(spawns.size()==9,"eight tutorial markers plus one secret");
    ag::GuidanceSystem system(source,objects);
    check(system.tutorials().size()==8&&system.secrets().size()==1,"runtime families");
    for(const auto& a:system.tutorials()) {
        check(!a.spawn.text.empty()&&a.spawn.text.find("\xef\xbf\xbd")==std::string::npos,"localized text present without replacement sequence");
        check(a.animation.clip().frames==10&&a.animation.clip().duration_ticks==100,"real idle timing");
        check(a.animation.clip().frame_width()==52&&a.animation.clip().frame_height()==94,"real vertical idle strip");
        bool transparency=false,opaque=false;
        for(std::size_t n=3;n<a.animation.clip().image->rgba.size();n+=4) {
            transparency|=a.animation.clip().image->rgba[n]==0;opaque|=a.animation.clip().image->rgba[n]==255;
        }
        check(transparency&&opaque,"external tutorial alpha mask applied");
    }
    const auto t=system.tutorials()[0].spawn;const ag::Camera view(t.position.x,t.position.y);
    const ag::CollisionBounds b{0,0,10,10};
    const ag::CollisionVec near{t.position.x+t.bounds.x-150-9,t.position.y};
    system.tick(near,b,view);check(system.prompt()&&system.prompt()->key=="tu_turtle"&&system.prompt_ticks()==1,"tutorial enters at150");
    check(system.tutorials()[0].clip>=1&&system.tutorials()[0].clip<=9,"speech/direction clip range");
    check(system.quads(view).size()==1,"visible runtime avatar emitted");
    const auto oldrng=system.rng();
    const ag::CollisionVec fringe{near.x-15,near.y};
    system.tick(fringe,b,view);check(system.prompt_ticks()==2&&system.rng()==oldrng,"170 hysteresis retains active speech");
    for(unsigned n=0;n<50;++n)system.tick(near,b,view);
    check(system.prompt_ticks()==30,"UI accumulator caps30");
    for(unsigned n=0;n<30;++n)system.tick({10000,10000},b,view);
    check(system.prompt()&&system.prompt_ticks()==0,"last decay tick retains prompt");
    system.tick({10000,10000},b,view);check(!system.prompt(),"following tick clears decayed prompt");
    system.reset();system.tick(fringe,b,view);check(!system.prompt(),"inactive prompt cannot enter170 fringe");
    system.tick(near,b,ag::Camera(10000,10000));check(!system.prompt()&&system.quads(view).empty(),"offscreen marker frozen/hidden");
    system.reset();const auto secret=system.secrets()[0].spawn;
    check(secret.original_index==3387&&secret.position.x==-750&&secret.position.y==-708,"real secret identity/position");
    const ag::Camera secretview(-750,-708);
    system.tick({-792,-700},b,secretview);check(system.secret_count()==0,"secret edge touch excluded");
    system.tick({-791,-700},b,secretview);check(system.secret_count()==1&&system.secret_events()==std::vector<std::size_t>{3387},"one-shot secret event");
    for(unsigned n=0;n<5;++n)system.tick({-750,-708},b,secretview);
    check(system.secret_count()==1&&system.secret_events().empty()&&!system.secrets()[0].enabled,"repeated overlap does not recount");
    system.reset();system.tick({-750,-708},b,secretview);check(system.secret_count()==1,"fresh reset rearms secret");
    // A separate relocated contact fixture tests lifecycle persistence; this
    // does not substitute for the unmodified real-spawn route acceptance test.
    auto contact_fixture=objects;
    const auto hero=std::find_if(objects.scene.instances.begin(),objects.scene.instances.end(),[](const auto& i){return i.type==1001;});
    contact_fixture.scene.instances[3387].geometry[0]=hero->geometry[0];
    contact_fixture.scene.instances[3387].geometry[1]=hero->geometry[1]-60;
    ag::LevelSession session(source,map,contact_fixture,"data/maps/map1-1.map");
    session.tick({});check(session.guidance().secret_count()==1,"session integrates secret activation");
    check(session.damage({-10,{}}),"secret persistence fixture lethal request");
    unsigned wait=0;
    while(session.state().phase!=ag::SessionPhase::AwaitingRetry&&wait++<1000)session.tick({});
    check(session.state().phase==ag::SessionPhase::AwaitingRetry,"secret fixture reaches retry");
    check(session.request_retry(),"secret fixture retry accepted");session.tick({});
    check(session.guidance().secret_count()==1&&!session.guidance().secrets()[0].enabled,"retry preserves secret count/tombstone");
    check(session.guidance().secret_events().empty(),"retry emits no duplicate secret event");
    session.reset();check(session.guidance().secret_count()==0&&session.guidance().secrets()[0].enabled,"session reset restores secret");
    auto malformed=objects;
    malformed.scene.instances[74].geometry[4]=0;
    rejects([&]{ag::decode_guidance_spawns(malformed);},"zero authored tutorial width rejected");
    malformed=objects;malformed.scene.instances[74].geometry[0]=std::numeric_limits<float>::infinity();
    rejects([&]{ag::decode_guidance_spawns(malformed);},"nonfinite tutorial geometry rejected");
    malformed=objects;malformed.scene.instances[74].tags.erase(std::remove_if(malformed.scene.instances[74].tags.begin(),
        malformed.scene.instances[74].tags.end(),[](const auto& tag){return tag.id==97;}),malformed.scene.instances[74].tags.end());
    rejects([&]{ag::decode_guidance_spawns(malformed);},"missing tutorial key rejected");
    malformed=objects;malformed.scene.instances[3387].header->parent_ref=1;
    rejects([&]{ag::decode_guidance_spawns(malformed);},"unsupported grouped secret rejected");
}
}
int main(int argc,char** argv) {
    try{geometry();if(argc>1)corpus(argv[1]);std::cout<<"guidance checks="<<checks<<" PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}
}
