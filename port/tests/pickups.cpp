#include "alexgordon/pickups.hpp"
#include <cmath>
#include <iostream>
#include <limits>
#include <set>
#include <stdexcept>

namespace {
std::size_t checks=0;
void check(bool value,const char* why) {++checks;if(!value)throw std::runtime_error(why);}
template<class F> void fails(F f,const char* why) {
    bool failed=false;try{f();}catch(const std::runtime_error&){failed=true;}check(failed,why);
}
ag::IniFile ini(const std::string& suffix={}) {
    const std::string text="[coin_small]\nname=data/test.tga\nframes=10\ntime=1000\n"
        "sprx=-32\nspry=-32\nbbx=-22\nbby=-22\nbbxs=44\nbbys=44\n"+suffix;
    return ag::read_ini({text.begin(),text.end()});
}
ag::SceneTag tag(std::uint16_t id,std::uint8_t enc,std::initializer_list<std::uint8_t> bytes) {
    ag::SceneTag t;t.id=id;t.encoding=enc;t.payload=bytes;return t;
}
ag::ObjectScene fixture() {
    ag::ObjectScene scene;scene.scene.instances.resize(2);
    auto& i=scene.scene.instances[1];i.type=1103;i.original_index=1;i.decoded=true;
    i.geometry_present=3;i.geometry[0]=100;i.geometry[1]=-200;
    return scene;
}
void unit() {
    auto d=ag::read_pickup_definition(ini("score=10\n"),0);
    check(d.kind==0&&d.score==10,"small definition score");
    check(d.animation.section=="coin_small"&&d.animation.frames==10&&d.animation.duration_ticks==100,"definition animation");
    check(d.animation.bounds_x==-22&&d.animation.bounds_height==44,"signed bounds");
    check(ag::read_pickup_definition(ini(),0).score==0,"absent score defaults zero");
    fails([&]{ag::read_pickup_definition(ini(),19);},"unsupported definition kind");
    for(const auto* value:{"-1","65536","999999999999999999999","10oops","+"})
        fails([&]{ag::read_pickup_definition(ini(std::string("score=")+value+"\n"),0);},"malformed/range score");
    // First matching key wins; inject malformed fields before the fixture keys.
    for(const auto* value:{"frames=0","time=0","bbxs=0","bbys=-1","time=nan","sprx=40000"}) {
        auto malformed=ini();malformed.entries.insert(malformed.entries.begin()+1,
            ag::IniEntry{"","coin_small",std::string(value).substr(0,std::string(value).find('=')),
                std::string(value).substr(std::string(value).find('=')+1),0,true,false});
        fails([&]{ag::read_pickup_definition(malformed,0);},"malformed animation/bounds");
    }
    auto scene=fixture();auto p=ag::decode_pickup_spawns(scene);
    check(p.size()==1&&p[0].original_index==1&&p[0].kind==0&&p[0].star_id==0,"default fields and source identity");
    check(p[0].x==100&&p[0].y==-200,"pickup position");
    scene.scene.instances[1].tags={tag(75,6,{1}),tag(75,6,{18}),tag(157,5,{0x34,0x12})};
    p=ag::decode_pickup_spawns(scene);
    check(p[0].kind==18&&p[0].star_id==0x1234,"last assignment and ushort star identity");
    auto bad=scene;bad.scene.instances[1].original_index=0;
    fails([&]{ag::decode_pickup_spawns(bad);},"identity mismatch");
    bad=scene;bad.scene.instances[1].decoded=false;
    fails([&]{ag::decode_pickup_spawns(bad);},"opaque pickup rejects");
    bad=scene;bad.scene.instances[1].geometry_present=1;
    fails([&]{ag::decode_pickup_spawns(bad);},"missing y rejects");
    bad=scene;bad.scene.instances[1].geometry[0]=std::numeric_limits<float>::infinity();
    fails([&]{ag::decode_pickup_spawns(bad);},"nonfinite position rejects");
    for(const auto& t:{tag(75,5,{1,0}),tag(75,6,{}),tag(157,6,{1}),tag(157,5,{1}),tag(75,6,{19})}) {
        bad=scene;bad.scene.instances[1].tags={t};
        fails([&]{ag::decode_pickup_spawns(bad);},"wrong tag encoding/length/kind");
    }
    bad=scene;bad.scene.instances[1].tags={tag(75,5,{1,0}),tag(75,6,{0})};
    fails([&]{ag::decode_pickup_spawns(bad);},"invalid earlier assignment cannot be hidden");
}
void corpus(const char* root) {
    ag::AssetSource assets(root);const ag::PickupDefinitions defs(assets);
    const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));
    const auto scene=ag::decode_object_scene(map);const auto pickups=ag::decode_pickup_spawns(scene);
    std::map<std::uint8_t,std::size_t> counts;std::set<std::uint16_t> stars;
    std::size_t previous=0;bool first=true;unsigned total_score=0;
    for(const auto& p:pickups) {
        ++counts[p.kind];check(first||p.original_index>previous,"source order retained");
        first=false;previous=p.original_index;
        if(p.kind==18)stars.insert(p.star_id);
        const auto& d=defs.definition(p.kind);total_score+=d.score;
        check(d.animation.frames==10&&d.animation.duration_ticks==100,"real pickup frame/time");
        const int size=p.kind==0?64:88;
        check(d.animation.frame_width()==size&&d.animation.frame_height()==size,"real strip dimensions");
        check(d.animation.sprite_x==-size/2&&d.animation.sprite_y==-size/2,"real sprite offsets");
    }
    check(pickups.size()==181&&counts[0]==148&&counts[1]==29&&counts[13]==1&&counts[18]==3,"all181 classified");
    check(stars==std::set<std::uint16_t>{0,1,2},"three independent star identities");
    check(defs.definition(0).score==10&&defs.definition(1).score==50&&defs.definition(13).score==0&&defs.definition(18).score==0,"numeric score definitions");
    check(total_score==2930,"map1-1 static pickup score total");
    check(defs.definition(0).animation.bounds_width==44&&defs.definition(0).animation.bounds_x==-22,"small initialized bounds");
    check(defs.definition(1).animation.bounds_width==62&&defs.definition(1).animation.bounds_x==-31,"big initialized bounds");
    check(defs.definition(13).animation.bounds_width==88&&defs.definition(18).animation.bounds_height==88,"health/star initialized bounds");
    for(std::uint8_t kind=0;kind<19;++kind) {
        const auto& d=defs.definition(kind);
        check(d.kind==kind&&d.animation.frames>0,"all 19 pickup kinds load on corpus");
    }
    fails([&]{defs.definition(19);},"unloaded kind rejects");
}
}
int main(int argc,char** argv) {
    try {unit();if(argc>1)corpus(argv[1]);std::cout<<"pickup definition checks="<<checks<<" PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
