#include "alexgordon/scene.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>

namespace {
using Bytes=std::vector<std::uint8_t>;
std::size_t checks=0;
void check(bool value,const std::string& why) {++checks;if(!value)throw std::runtime_error(why);}
template<class F> void fails(F f,const std::string& part) {
    try {f();} catch(const std::runtime_error& e) {
        check(std::string(e.what()).find(part)!=std::string::npos,"diagnostic: "+std::string(e.what()));return;
    }
    check(false,"expected rejection: "+part);
}
void put(Bytes& b,std::uint32_t v,std::size_t n) {
    for(std::size_t k=0;k<n;++k)b.push_back(static_cast<std::uint8_t>(v>>(k*8)));
}
void tag(Bytes& b,std::uint16_t id,std::uint8_t enc,std::uint32_t v,std::size_t width) {
    put(b,id,2);put(b,enc,1);put(b,v,width);
}
ag::MapRecord record(ag::MapFile& m,std::uint16_t field,const Bytes& b) {
    const auto start=m.source.size();put(m.source,static_cast<std::uint32_t>(b.size()+6),4);put(m.source,field,2);
    m.source.insert(m.source.end(),b.begin(),b.end());return {start,static_cast<std::uint32_t>(b.size()+6),field};
}
Bytes body(std::uint16_t parent=0,bool spatial=true) {
    Bytes b(30,0);b[0]=static_cast<std::uint8_t>(parent);b[1]=static_cast<std::uint8_t>(parent>>8);
    if(spatial) {tag(b,39,8,0,4);tag(b,40,8,0xc2480000,4);}
    return b;
}
ag::MapFile fixture() {
    ag::MapFile m;
    for(const auto type:{1105,1106,100,1001,65500})m.prototypes.push_back(record(m,type,{}));
    m.instances.push_back(record(m,0,body(3)));m.instances.push_back(record(m,1,body(3)));
    auto folder=body(0,false);tag(folder,47,6,1,1);tag(folder,48,6,0,1);
    m.instances.push_back(record(m,2,folder));m.instances.push_back(record(m,3,body()));
    m.instances.push_back(record(m,4,{0xab}));
    Bytes l(30,0);l.push_back(0);put(l,2,2);put(l,2,2);put(l,1,2);
    m.layers.push_back({record(m,1,{}),record(m,65535,l)});
    m.layers.push_back({record(m,1,{}),record(m,65535,l)});
    return m;
}
void unit() {
    auto m=fixture();auto o=ag::decode_object_scene(m);
    check(o.scene.instances.size()==5 && o.links.size()==5,"one definition/link per original instance");
    check(o.scene.coverage.size()==14,"all original records covered");
    for(std::size_t n=0;n<5;++n)check(o.scene.instances[n].original_index==n,"stable original identity");
    check(o.links[0].parent==2 && o.links[1].parent==2,"forward folder references");
    check(o.links[2].children==std::vector<std::size_t>{0,1},"children retain source order");
    check(!o.scene.instances[2].position() && o.scene.instances[2].geometry_present==0 && !o.links[2].layer,"nonspatial folder");
    check(o.scene.instances[0].position()==std::optional<std::array<float,2>>{{{0,-50}}},"explicit zero position differs from missing");
    check(o.links[0].layer==1 && o.links[1].layer==1,"last layer assignment wins");
    check(!o.scene.instances[4].decoded && !o.scene.instances[4].header,"unknown type stays opaque");
    check(std::count_if(o.scene.instances.begin(),o.scene.instances.end(),[](const auto& i){return i.type==1001;})==1,"no duplicate hero");
    const auto old=ag::decode_scene(m);check(!old.instances[0].decoded && !old.instances[2].decoded,"B3 default decoder unchanged");
    auto bad=m;bad.source[m.instances[0].body_offset()]=6;
    fails([&]{ag::decode_object_scene(bad);},"instance 0 offset");
    bad=m;bad.source[m.instances[0].body_offset()]=1;
    fails([&]{ag::decode_object_scene(bad);},"Self parent");
    bad=m;bad.source[m.instances[0].body_offset()]=4;o=ag::decode_object_scene(bad);
    check(!o.links[0].parent && !o.links[0].diagnostic.empty() && o.scene.instances[0].header->parent_ref==4,"unsupported capability diagnosed and retained");
    bad=m;bad.prototypes[0].field=100;bad.source[m.instances[2].body_offset()]=1;
    fails([&]{ag::decode_object_scene(bad);},"cyclic folder");
    fails([&]{ag::decode_object_scene(m,{1,100});},"Tag budget");
    // Aggregate budget spans instances rather than resetting for each body.
    check(ag::decode_object_scene(m,{8,100}).links.size()==5,"exact aggregate tag budget");
    fails([&]{ag::decode_object_scene(m,{7,100});},"Tag budget");
    ag::MapFile chain;chain.prototypes.push_back(record(chain,100,{}));
    for(std::size_t n=0;n<10000;++n)
        chain.instances.push_back(record(chain,0,body(n==9999?0:static_cast<std::uint16_t>(n+2),false)));
    check(ag::decode_object_scene(chain).links[9999].children==std::vector<std::size_t>{9998},"long folder chain requires no recursion");
    chain.source[chain.instances.back().body_offset()]=1;
    fails([&]{ag::decode_object_scene(chain);},"cyclic folder");
    // Every admitted derived type: bounded prefix/tag framing and base forwarding.
    for(const auto type:{10,100,201,202,203,204,207,212,213,1001,1103,1104,1105,1106,1107,1127}) {
        ag::MapFile f;f.prototypes.push_back(record(f,type,{}));
        auto b=body();tag(b,600,9,0x007a79,3); // preserved unknown string "yz"
        tag(b,39,8,0x42c80000,4); // duplicate x=100
        f.instances.push_back(record(f,0,b));const auto s=ag::decode_object_scene(f);
        const auto& i=s.scene.instances[0];
        check(i.decoded && i.geometry[0]==100 && i.tags[2].string_value()=="yz","derived tags preserved in order");
        check(i.tags.back().end==i.record.end(),"exact derived EOF");
        fails([&]{ag::decode_object_scene(f,{100,1});},"String budget");
        for(std::size_t n=0;n<30;++n) {
            auto short_file=f;short_file.instances[0].size=static_cast<std::uint32_t>(n+6);
            fails([&]{ag::decode_object_scene(short_file);},"Truncated");
        }
        for(const std::size_t n:{31,32,33,34,35,36,45,46,47,48,49}) {
            auto short_file=f;short_file.instances[0].size=static_cast<std::uint32_t>(n+6);
            fails([&]{ag::decode_object_scene(short_file);},"Truncated");
        }
        auto invalid=f;invalid.source[invalid.instances[0].body_offset()+32]=0;
        fails([&]{ag::decode_object_scene(invalid);},"Unknown tag encoding");
        invalid=f;invalid.source[invalid.instances[0].body_offset()+32]=7;
        fails([&]{ag::decode_object_scene(invalid);},"Unexpected encoding");
        invalid=f;const auto pos=invalid.instances[0].body_offset()+33;
        for(std::size_t k=0;k<4;++k)invalid.source[pos+k]=static_cast<std::uint8_t>(0x7f800000U>>(k*8));
        fails([&]{ag::decode_object_scene(invalid);},"nonfinite geometry");
    }
    // cProto flags are raw definition data, never used as dynamic active bits.
    ag::MapFile f;Bytes p;
    for(const auto id:{1,2,3,4,5,6,7,8,9,71,73,74,76,77,78,98})tag(p,id,6,1,1);
    f.prototypes.push_back(record(f,1103,p));
    check(ag::decode_object_scene(f).prototype_flags[0]==0xffff,"all16 original prototype bits");
    tag(p,3,6,0,1);f.prototypes[0]=record(f,1103,p);
    check(ag::decode_object_scene(f).prototype_flags[0]==0xfff7,"duplicate false clears earlier bit");
    f.source[f.prototypes[0].body_offset()+2]=3;
    fails([&]{ag::decode_object_scene(f);},"Unexpected encoding");
}
void corpus(const std::filesystem::path& root,const std::filesystem::path& ledger) {
    const auto path=root/"data/maps/map1-1.map";std::ifstream file(path,std::ios::binary);
    if(!file)throw std::runtime_error("Cannot open map1-1");
    const Bytes bytes{std::istreambuf_iterator<char>(file),{}};
    const auto map=ag::read_map(bytes,path.string());const auto old=ag::decode_scene(map);const auto o=ag::decode_object_scene(map);
    std::map<std::uint16_t,std::size_t> counts;std::size_t newly_decoded=0,without_position=0;
    check(o.scene.instances.size()==3524 && o.links.size()==3524 && o.scene.coverage.size()==3730,"map1-1 complete identity coverage");
    for(std::size_t n=0;n<o.scene.instances.size();++n) {
        const auto& i=o.scene.instances[n];++counts[i.type];
        check(i.decoded && i.original_index==n && i.record.offset==map.instances[n].offset,"decoded source identity");
        check(i.tags.empty() || i.tags.back().end==i.record.end(),"body exact EOF");
        check(o.links[n].diagnostic.empty(),"all parent capabilities resolved on map1-1");
        if(!i.position())++without_position;
        if(!old.instances[n].decoded)++newly_decoded;
        else check(i.geometry==old.instances[n].geometry && i.tags.size()==old.instances[n].tags.size(),"B3 plain data unchanged");
        for(const auto& t:i.tags)check(std::equal(t.payload.begin(),t.payload.end(),bytes.begin()+t.payload_offset),"payload retained exactly");
    }
    check(newly_decoded==462 && counts[1001]==1 && counts[200]==3062,"462 derived plus nine already-decoded secondary paths account for471 skips");
    const std::map<std::uint16_t,std::size_t> expected{{10,93},{100,1},{200,3062},{201,1},{202,5},{203,1},{204,148},
        {207,8},{212,1},{213,10},{1001,1},{1103,181},{1104,3},{1105,1},{1106,1},{1107,5},{1127,2}};
    check(counts==expected,"independent B5a type/count partition");
    check(without_position==1 && !o.scene.instances[524].position() && !o.links[524].layer,"sole nonspatial folder524");
    check(o.links[487].parent==524 && o.links[488].parent==524 && o.links[524].children==std::vector<std::size_t>{487,488},"entrance487 flag488 folder524");
    check(o.scene.instances[487].header->parent_ref==525 && o.scene.instances[488].header->parent_ref==525,"raw1-based folder reference");
    std::ifstream history(ledger);if(!history)throw std::runtime_error("Cannot open historical B3 ledger");
    std::string line;std::getline(history,line);std::set<std::size_t> skipped;
    std::size_t hero=0,nonhero=0,secondary=0;
    while(std::getline(history,line)) {
        std::istringstream row(line);std::array<std::string,5> columns;
        for(auto& c:columns)std::getline(row,c,'\t');
        if(columns[0]!="instance" || columns[3]!="skipped")continue;
        const auto n=std::stoul(columns[1]);check(n<o.scene.instances.size(),"historical index in range");
        const auto& i=o.scene.instances[n];
        check(skipped.insert(n).second && i.decoded && i.record.offset==std::stoul(columns[2]),"every historical skip identity/offset reconciles");
        if(i.type==1001)++hero;
        else if(i.type==200) {
            ++secondary;check(i.prototype_index==118 || i.prototype_index==119,"historical secondary-image identity");
            const auto* t=ag::scene_tag(o.scene.prototypes[i.prototype_index].tags,13);
            check(t && !t->string_value().empty(),"secondary image retained as metadata");
        } else ++nonhero;
    }
    check(skipped.size()==471 && hero==1 && nonhero==461 && secondary==9,"exact historical471 partition by identity");
    for(const auto n:{487,488}) {auto bad=map;bad.source[bad.instances[n].body_offset()]=0xff;bad.source[bad.instances[n].body_offset()+1]=0xff;
        fails([&]{ag::decode_object_scene(bad);},"Parent reference outside map");}
    for(const auto n:{487,488,524}) {auto bad=map;--bad.instances[n].size;
        fails([&]{ag::decode_object_scene(bad);},"Truncated");}
    std::cout<<"map1-1 objects=3524 derived=462 historical_skips_accounted=471 PASS\n";
}
}
int main(int argc,char** argv) {
    try {unit();if(argc==3)corpus(argv[1],argv[2]);else if(argc!=1)throw std::runtime_error("Expected asset root and historical ledger");
        std::cout<<"object scene checks="<<checks<<" PASS\n";return 0;}
    catch(const std::exception& e) {std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
