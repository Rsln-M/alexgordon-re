#include "alexgordon/scene.hpp"
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
std::size_t checks=0;
void check(bool yes,const std::string& why) {++checks;if(!yes)throw std::runtime_error(why);}
template<class F> void fails(F f,const std::string& why) {
    bool failed=false;try{f();}catch(const std::runtime_error&){failed=true;}check(failed,why);
}
using Bytes=std::vector<std::uint8_t>;
void put(Bytes& b,std::uint32_t value,std::size_t n) {for(std::size_t i=0;i<n;++i)b.push_back(static_cast<std::uint8_t>(value>>(8*i)));}
void numeric(Bytes& b,std::uint16_t id,std::uint8_t encoding,std::uint32_t bits,std::size_t n) {
    put(b,id,2);put(b,encoding,1);put(b,bits,n);
}
void string(Bytes& b,std::uint16_t id,const std::string& text) {put(b,id,2);put(b,9,1);b.insert(b.end(),text.begin(),text.end());b.push_back(0);}
ag::MapRecord record(ag::MapFile& m,std::uint16_t kind,const Bytes& body) {
    const auto start=m.source.size();put(m.source,static_cast<std::uint32_t>(body.size()+6),4);put(m.source,kind,2);
    m.source.insert(m.source.end(),body.begin(),body.end());return {start,static_cast<std::uint32_t>(body.size()+6),kind};
}
ag::MapFile fixture() {
    ag::MapFile m;Bytes p;string(p,12,"DATA\\IMAGE.TGA");numeric(p,500,6,99,1);
    m.prototypes.push_back(record(m,200,p));m.prototypes.push_back(record(m,1001,p));
    Bytes i;put(i,0,2);
    for(std::size_t k=0;k<4;++k)for(std::uint8_t c=0;c<7;++c)i.push_back(static_cast<std::uint8_t>(k*10+c));
    numeric(i,39,8,0x42c80000,4); // x=100
    numeric(i,40,8,0xc2480000,4); // y=-50
    numeric(i,43,8,0x43480000,4); // width=200
    numeric(i,44,8,0x42a00000,4); // height=80
    numeric(i,39,8,0x43480000,4); // Last x wins:200
    string(i,51,"uninterpreted");
    m.instances.push_back(record(m,0,i));m.instances.push_back(record(m,1,Bytes{0xab}));
    Bytes metadata;string(metadata,12,"");
    Bytes layer(i.begin(),i.begin()+30);layer.insert(layer.end(),{'s','k','y',0});put(layer,3,2);
    put(layer,2,2);put(layer,1,2);put(layer,1,2); // Order/duplicates retained.
    numeric(layer,49,7,0x3e4ccccd,4); // .2
    numeric(layer,50,7,0x3f000000,4); // .5
    numeric(layer,46,6,17,1); // Unknown semantics.
    m.layers.push_back({record(m,1,metadata),record(m,65535,layer)});return m;
}
void unit() {
    const auto m=fixture();const auto s=ag::decode_scene(m);
    check(s.prototypes.size()==2 && s.instances.size()==2 && s.layers.size()==1,"scene counts");
    check(s.coverage.size()==6,"every source record accounted");
    check(s.prototypes[0].image_path=="DATA\\IMAGE.TGA","prototype path retained");
    check(s.prototypes[0].tags[1].id==500 && s.prototypes[0].tags[1].unsigned_value()==99,"unknown tag retained");
    const auto& i=s.instances[0];check(i.decoded && i.geometry[0]==200 && i.geometry[1]==-50 && i.geometry[4]==200 && i.geometry[5]==80,"geometry and duplicate order");
    check(i.header->parent_ref==0 && i.header->color[2]==std::array<std::uint8_t,4>{20,21,22,23} && i.header->secondary_color[2]==std::array<std::uint8_t,3>{24,25,26},"fixed header colors");
    check(!s.instances[1].decoded && !s.instances[1].header && !s.instances[1].reason.empty(),"derived body retained opaque without guessed reads");
    const auto& l=s.layers[0];check(l.name=="sky" && l.members==std::vector<std::size_t>{1,0,0},"membership original sequence");
    check(std::abs(l.parallax[0]-.2f)<1e-7f && l.parallax[1]==.5f,"layer parallax");
    check(ag::scene_tag(l.tags,46)->unsigned_value()==17,"unknown layer tag not reinterpreted");
    auto bad=m;bad.layers[0].metadata.field=77;
    const auto opaque=ag::decode_scene(bad);check(!opaque.layers[0].decoded && opaque.coverage.size()==6,"unknown pair preserved opaque");
    // Every proper prefix of the fixed header fails before reading tags.
    for(std::size_t n=0;n<30;++n) {bad=m;bad.instances[0].size=static_cast<std::uint32_t>(n+6);fails([&]{ag::decode_scene(bad);},"short header");}
    bad=m;bad.prototypes[0].size=9;fails([&]{ag::decode_scene(bad);},"unterminated path");
    bad=m;bad.prototypes[0].size=8;fails([&]{ag::decode_scene(bad);},"truncated tag header");
    bad=m;bad.source[bad.prototypes[0].body_offset()+2]=0;fails([&]{ag::decode_scene(bad);},"invalid encoding");
    bad=m;bad.instances[0].field=2;fails([&]{ag::decode_scene(bad);},"invalid prototype reference");
    bad=m;const auto member=bad.layers[0].data.body_offset()+30+4+2;bad.source[member]=0;bad.source[member+1]=0;
    fails([&]{ag::decode_scene(bad);},"zero member reference");
    bad.source[member]=3;fails([&]{ag::decode_scene(bad);},"out of range member reference");
    bad=m;bad.source[bad.instances[0].body_offset()+32]=7;fails([&]{ag::decode_scene(bad);},"unexpected geometry encoding");
    bad=m;const auto payload=bad.instances[0].body_offset()+33;
    for(std::size_t j=0;j<4;++j)bad.source[payload+j]=static_cast<std::uint8_t>(0x7f800000U>>(8*j));
    fails([&]{ag::decode_scene(bad);},"nonfinite geometry");
    fails([&]{ag::decode_scene(m,{1,1024});},"tag budget");
    fails([&]{ag::decode_scene(m,{1000,2});},"string budget");
    // Generic skip table preserves all admitted encoding widths.
    ag::MapFile widths;Bytes p;
    for(std::uint8_t e=1;e<=8;++e)numeric(p,static_cast<std::uint16_t>(500+e),e,0x12345678U,(e==2||e==5)?2:((e==3||e==6)?1:4));
    widths.prototypes.push_back(record(widths,200,p));const auto ws=ag::decode_scene(widths);
    check(ws.prototypes[0].tags.size()==8,"all eight numeric encodings");
    check(ws.prototypes[0].tags[2].payload.size()==1 && ws.prototypes[0].tags[5].payload.size()==1 && ws.prototypes[0].tags[7].payload.size()==4,"numeric widths");
}
void corpus(const std::filesystem::path& root) {
    const auto path=root/"data/maps/map1-1.map";std::ifstream file(path,std::ios::binary);
    if(!file)throw std::runtime_error("Cannot open map1-1");
    const Bytes bytes{std::istreambuf_iterator<char>(file),{}};const auto m=ag::read_map(bytes,path.string());const auto s=ag::decode_scene(m);
    check(s.prototypes.size()==128 && s.instances.size()==3524 && s.layers.size()==39,"map1-1 counts");
    check(s.coverage.size()==128+3524+78,"map1-1 coverage total");
    check(s.prototypes[0].image_path=="DATA\\DESIGN1\\WATER\\WATERBACK.JPG","map1-1 first prototype");
    std::size_t plain=0,opaque=0,members=0;
    for(const auto& i:s.instances) {if(i.decoded)++plain;else ++opaque;}
    check(plain==3062 && opaque==462,"map1-1 type split");
    for(const auto& l:s.layers) {check(l.decoded,"map1-1 all layer bodies decoded");members+=l.members.size();}
    check(s.layers[0].name=="sky" && std::abs(s.layers[0].parallax[0]-.2f)<1e-7f,"map1-1 sky parallax");
    std::cout<<"map1-1 scene prototypes="<<s.prototypes.size()<<" plain="<<plain<<" opaque="<<opaque<<" layers="<<s.layers.size()<<" memberships="<<members<<'\n';
}
}
int main(int argc,char** argv) {
    try{unit();if(argc==2)corpus(argv[1]);std::cout<<"scene checks="<<checks<<" PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
