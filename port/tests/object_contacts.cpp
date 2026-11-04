#include "alexgordon/object_contacts.hpp"
#include <cmath>
#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>

namespace {
std::size_t checks=0;
void check(bool value,const char* why){++checks;if(!value)throw std::runtime_error(why);}
void near(float value,float expected,const char* why){check(std::abs(value-expected)<1e-6f,why);}
template<class F>void fails(F f,const char* why){
    bool failed=false;try{f();}catch(const std::runtime_error&){failed=true;}check(failed,why);
}
ag::ObjectContactBody body(std::size_t id,float x=0,float y=0){
    ag::ObjectContactBody b;b.original_index=id;b.position={x,y};b.bounds={0,0,2,2};
    b.category=8;return b;
}
std::vector<ag::ObjectContactBody> pair(float x=1,float y=0){
    auto a=body(10),b=body(20,x,y);a.category=1;a.interest=8;return {a,b};
}
void geometry(){
    // Independent scalar expectations from fresh 0x439130 projections and
    // 0x4392c0 largest positive fraction / normalized least penetration;
    // strict swept broadphase comes from0x439ed0. Evidence IDs are in
    // recon/b5c1_contacts_01.json, not original runtime comparisons.
    auto p=pair();auto events=ag::query_object_contacts(p);
    check(events.size()==1&&events[0].outer==10&&events[0].counterpart==20,"overlap callback identities");
    near(events[0].time,-1,"one unit x penetration");
    p=pair(0,0);events=ag::query_object_contacts(p);near(events.at(0).time,-2,"equal center two unit penetration");
    p=pair(1.5f,1);events=ag::query_object_contacts(p);near(events.at(0).time,-.5f,"least normalized penetration");
    p=pair(2,0);check(ag::query_object_contacts(p).empty(),"stationary x edge excluded by broadphase");
    p=pair(0,2);check(ag::query_object_contacts(p).empty(),"stationary y edge excluded by broadphase");
    p=pair(2,2);check(ag::query_object_contacts(p).empty(),"stationary corner excluded");
    p=pair(7);p[0].velocity={10,0};events=ag::query_object_contacts(p);near(events.at(0).time,.5f,"positive swept time gap5 speed10");
    p=pair(-7);p[0].velocity={-10,0};events=ag::query_object_contacts(p);near(events.at(0).time,.5f,"negative swept time");
    p=pair(7);p[0].velocity={5,0};check(ag::query_object_contacts(p).empty(),"exact endpoint touching excluded by strict swept broadphase");
    p=pair(7);p[0].velocity={4,0};check(ag::query_object_contacts(p).empty(),"unreached separated body");
    p=pair(7);p[0].velocity={-10,0};check(ag::query_object_contacts(p).empty(),"moving away cannot collect");
    p=pair(7);p[0].velocity={6,0};p[1].velocity={-4,0};events=ag::query_object_contacts(p);
    near(events.at(0).time,.5f,"relative swept velocity");
    p=pair(7,4);p[0].velocity={10,8};events=ag::query_object_contacts(p);
    near(events.at(0).time,.5f,"greatest positive axis fraction");
    p=pair(2);p[0].velocity={1,0};events=ag::query_object_contacts(p);near(events.at(0).time,0,"touching while approaching admitted");
    p=pair(2);p[0].velocity={-1,0};check(ag::query_object_contacts(p).empty(),"touching while separating excluded");
    p=pair();p[0].bounds={-1,-1,2,2};p[1].bounds={-1,-1,2,2};
    events=ag::query_object_contacts(p);near(events.at(0).time,-1,"local origin offsets retained");
}
void gates(){
    auto p=pair();p[0].interest=0;check(ag::query_object_contacts(p).empty(),"no mask interest");
    p=pair();p[0].interest=4;check(ag::query_object_contacts(p).empty(),"mismatched mask interest");
    p=pair();p[1].enabled=false;check(ag::query_object_contacts(p).empty(),"interested outer requires enabled counterpart");
    p=pair();p[1].active=false;check(ag::query_object_contacts(p).empty(),"interested outer requires active counterpart");
    p=pair();p[0].enabled=false;check(ag::query_object_contacts(p).size()==1,"disabled outer interest still eligible when target enabled");
    p=pair();p[0].active=false;check(ag::query_object_contacts(p).size()==1,"inactive outer interest still eligible when target active");
    p=pair();p[1].enabled=false;p[1].interest=1;
    check(ag::query_object_contacts(p).size()==1,"reverse direction eligibility checks outer state");
    p[0].enabled=false;check(ag::query_object_contacts(p).empty(),"both directed targets disabled");
    p=pair();p[1].interest=1;auto e=ag::query_object_contacts(p);
    check(e.size()==1,"bidirectional interest produces one event pair");
    p=pair();p[0].response=8;fails([&]{ag::query_object_contacts(p);},"outer physical response unsupported");
    p=pair();p[1].response=1;fails([&]{ag::query_object_contacts(p);},"counterpart physical response unsupported");
    p=pair();p[0].response=4;check(ag::query_object_contacts(p).size()==1,"unmatched response mask harmless");
    p=pair();p[0].solid=false;fails([&]{ag::query_object_contacts(p);},"outer one-sided unsupported");
    p=pair();p[1].solid=false;fails([&]{ag::query_object_contacts(p);},"counterpart one-sided unsupported");
    p=pair(100);p[1].solid=false;p[1].response=1;
    check(ag::query_object_contacts(p).empty(),"separated unsupported pair ignored");
    p=pair();p[0].interest=0;p[1].solid=false;p[1].response=1;
    check(ag::query_object_contacts(p).empty(),"ineligible unsupported pair ignored");
}
void ordering(){
    auto a=body(99);a.interest=8;a.category=1;
    std::vector<ag::ObjectContactBody> p{a,body(40,1.5f),body(30,0),body(20,1),body(10,1)};
    auto e=ag::query_object_contacts(p);
    check(e.size()==4,"only outer interested pairs emitted");
    check(e[0].counterpart==30&&e[1].counterpart==20&&e[2].counterpart==10&&e[3].counterpart==40,"negative penetration ordering and stable equal ties");
    near(e[0].time,-2,"deepest sorts first");near(e[3].time,-.5f,"shallowest sorts last");
    p={a,body(8,7),body(6,4),body(4,4)};p[0].velocity={10,0};e=ag::query_object_contacts(p);
    check(e[0].counterpart==6&&e[1].counterpart==4&&e[2].counterpart==8,"positive time stable sorting");
    p={body(3),body(1),body(2)};for(auto& b:p)b.interest=8;
    e=ag::query_object_contacts(p);
    check(e.size()==3&&e[0].outer==3&&e[0].counterpart==1&&e[1].outer==3&&e[1].counterpart==2&&e[2].outer==1&&e[2].counterpart==2,"outer registration order and later-only unique scan");
    std::set<std::pair<std::size_t,std::size_t>> unique;
    for(const auto& event:e)unique.emplace(event.outer,event.counterpart);
    check(unique.size()==e.size(),"no duplicate unordered scan pairs");
    p={a};for(std::size_t id=1;id<=65;++id)p.push_back(body(id,id==65?0.f:1.f));
    e=ag::query_object_contacts(p);check(e.size()==64,"outer callback queue64 cap");
    check(e.front().counterpart==1&&e.back().counterpart==64,"first64 detections survive even when65th has earlier time");
}
void validation(){
    auto p=pair();p[1].original_index=p[0].original_index;
    fails([&]{ag::query_object_contacts(p);},"duplicate source identity rejected");
    for(const auto bad:{std::numeric_limits<float>::quiet_NaN(),std::numeric_limits<float>::infinity()}) {
        p=pair();p[0].position.x=bad;fails([&]{ag::query_object_contacts(p);},"nonfinite position");
        p=pair();p[0].velocity.y=bad;fails([&]{ag::query_object_contacts(p);},"nonfinite velocity");
        p=pair();p[0].bounds.x=bad;fails([&]{ag::query_object_contacts(p);},"nonfinite local bounds");
        p=pair();p[0].bounds.height=bad;fails([&]{ag::query_object_contacts(p);},"nonfinite extent");
    }
    for(const auto size:{0.f,-1.f}) {
        p=pair();p[0].bounds.width=size;fails([&]{ag::query_object_contacts(p);},"nonpositive width");
        p=pair();p[0].bounds.height=size;fails([&]{ag::query_object_contacts(p);},"nonpositive height");
    }
    p=pair();p[0].position.x=std::numeric_limits<float>::max();
    p[0].velocity.x=std::numeric_limits<float>::max();
    fails([&]{ag::query_object_contacts(p);},"finite inputs overflowing swept endpoints reject");
    p=pair();p[0].bounds.width=1e30f;p[1].bounds.width=1e30f;
    p[0].bounds.height=1e30f;p[1].bounds.height=1e30f;
    fails([&]{ag::query_object_contacts(p);},"finite inputs overflowing projections reject");
    check(ag::query_object_contacts({}).empty(),"empty registration list");
}
}
int main(){try{geometry();gates();ordering();validation();std::cout<<"object contact checks="<<checks<<" PASS\n";return 0;}
catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
