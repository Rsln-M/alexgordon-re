#include "alexgordon/maps.hpp"
#include "alexgordon/viewer.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
std::size_t checks=0;
void check(bool value,const std::string& reason) { ++checks; if (!value) throw std::runtime_error(reason); }
template<class F> void fails(F f,const std::string& reason) {
    bool failed=false; try { f(); } catch (const std::runtime_error&) { failed=true; } check(failed,reason);
}
void put(std::vector<std::uint8_t>& b,std::uint32_t n,std::size_t size) {
    for (std::size_t i=0;i<size;++i) b.push_back(static_cast<std::uint8_t>(n>>(8*i)));
}
void set(std::vector<std::uint8_t>& b,std::size_t pos,std::uint32_t n,std::size_t size) {
    for (std::size_t i=0;i<size;++i) b.at(pos+i)=static_cast<std::uint8_t>(n>>(8*i));
}
void record(std::vector<std::uint8_t>& b,std::uint16_t type) { put(b,8,4); put(b,type,2); put(b,0xabcd,2); }
std::vector<std::uint8_t> fixture() {
    std::vector<std::uint8_t> b{'M','A','P','_','V','3','.','0',4};
    b.resize(0xc9,0); b[9]=0xfa; b[0x49]=0xdf; put(b,12800,4);put(b,3000,4);
    put(b,2,2);record(b,200);record(b,1001);
    put(b,1,2);put(b,2,2);record(b,0);record(b,1);record(b,0);
    put(b,1,2);record(b,1);record(b,65535);return b;
}
void unit() {
    const auto good=fixture(); const auto m=ag::read_map(good,"fixture");
    check(m.source==good,"source byte preservation");
    check(m.width==12800 && m.height==3000 && m.version==4,"header dimensions");
    check(m.header[0]==0xfa && m.name[0]==0xdf,"raw header/name");
    check(m.prototypes.size()==2 && m.instances.size()==3 && m.layers.size()==1,"counts");
    check(m.instances[1].field==1 && m.instances[2].field==0,"interleaved instance order");
    check(m.layers[0].data.field==65535 && m.layers[0].metadata.field==1,"layer pair order");
    check(m.prototypes[0].offset==211 && m.prototypes[0].size==8 && m.prototypes[0].body_offset()==217,"record offsets");
    for (std::size_t n=0;n<good.size();++n)
        fails([&]{ag::read_map({good.begin(),good.begin()+n});},"MAP truncation "+std::to_string(n));
    auto corrupt=[&](std::size_t pos,std::uint32_t val,std::size_t n){auto b=good;set(b,pos,val,n);fails([&]{ag::read_map(b);},"MAP mutation at "+std::to_string(pos));};
    corrupt(0,0,1);corrupt(8,3,1);corrupt(8,5,1);corrupt(0xd1,65535,2);
    corrupt(211,5,4);corrupt(211,0xffffffffU,4);
    corrupt(231+4,2,2); // First instance prototype index outside N1.
    corrupt(227,2,2);corrupt(229,1,2); // Same total, inconsistent type tallies.
    auto trailing=good;trailing.push_back(0);fails([&]{ag::read_map(trailing);},"MAP trailing byte");
    fails([&]{ag::read_map(good,"fixture",{good.size()-1,100});},"MAP byte budget");
    fails([&]{ag::read_map(good,"fixture",{good.size(),6});},"MAP record budget");
    check(ag::read_map(good,"fixture",{good.size(),7}).source==good,"MAP exact budgets");
    auto unknown=good;set(unknown,m.layers[0].metadata.offset+4,456,2);
    check(ag::read_map(unknown).layers[0].metadata.field==456,"unknown layer kind retained");
    std::vector<std::uint8_t> w{3};put(w,1,4);
    for (const auto bits:{0x80000000U,0xc5c80000U,0x7f800000U,0x7fc01234U,0x453b8000U}) put(w,bits,4);
    put(w,9,1);
    const auto wrf=ag::read_wrf(w);
    check(wrf.source==w && wrf.records.size()==1 && wrf.records[0].offset==5,"WRF source/count/offset");
    check(wrf.records[0].float_bits[3]==0x7fc01234U && std::isnan(wrf.records[0].values[3]),"NaN bits retained");
    check(wrf.records[0].float_bits[0]==0x80000000U && std::signbit(wrf.records[0].values[0]),"signed zero retained");
    check(wrf.records[0].values[1]==-6400 && wrf.records[0].flag==9,"WRF numeric/flag");
    for (std::size_t n=0;n<w.size();++n) fails([&]{ag::read_wrf({w.begin(),w.begin()+n});},"WRF truncation");
    auto bad=w;set(bad,1,0xffffffffU,4);fails([&]{ag::read_wrf(bad);},"negative WRF count");
    bad=w;set(bad,1,0x7fffffffU,4);fails([&]{ag::read_wrf(bad);},"huge WRF count");
    bad=w;bad.push_back(0);fails([&]{ag::read_wrf(bad);},"WRF trailing byte");
    fails([&]{ag::read_wrf(w,"fixture",{w.size()-1,1});},"WRF byte budget");
    fails([&]{ag::read_wrf(w,"fixture",{w.size(),0});},"WRF record budget");
    bad=w;bad[0]=255;check(ag::read_wrf(bad).first_byte==255,"first byte retained without invented version rule");
    check(ag::read_wrf({3,0,0,0,0}).records.empty(),"empty WRF");
}
void corpus(const std::string& root) {
    ag::AssetSource assets(root);std::size_t maps=0,wrfs=0,objects=0,segments=0;
    for (const auto& path:assets.paths()) {
        if (path.rfind("data/maps/",0)!=0) continue;
        if (path.size()>=4 && path.substr(path.size()-4)==".map") {
            const auto m=ag::read_map(assets.read(path),path);++maps; objects+=m.instances.size();
            std::size_t end=211;
            for (const auto& r:m.prototypes) {check(r.offset==end,"prototype framing");end=r.end();}
            end+=4;
            for (const auto& r:m.instances) {check(r.offset==end,"instance framing");check(r.field<m.prototypes.size(),"prototype index");end=r.end();}
            end+=2;
            for (const auto& pair:m.layers) {
                check(pair.metadata.offset==end,"layer metadata framing");end=pair.metadata.end();
                check(pair.data.offset==end,"layer data framing");end=pair.data.end();
            }
            check(end==m.source.size(),"MAP exact EOF");
            if (path=="data/maps/map1-1.map") check(m.width==12800 && m.height==3000 && m.prototypes.size()==128 && m.n2a==462 && m.n2b==3062 && m.layers.size()==39,"map1-1 saved counts");
        } else if (path.size()>=4 && path.substr(path.size()-4)==".wrf") {
            const auto w=ag::read_wrf(assets.read(path),path);++wrfs;segments+=w.records.size();
            check(w.source.size()==5+21*w.records.size(),"WRF exact EOF");
            if (path=="data/maps/map1-1.wrf") check(w.records.size()==124 && w.records[0].values==std::array<float,5>{-6400,-1500,-6400,1500,3000} && w.records[0].flag==1,"map1-1 saved WRF sample");
        }
    }
    check(maps==51 && wrfs==51,"full corpus file counts");check(objects==311049 && segments==8534,"corpus record counts");
    std::cout << "corpus maps=" << maps << " wrfs=" << wrfs << " instances=" << objects << " segments=" << segments << '\n';
}
}
int main(int argc,char** argv) {
    try {unit();if (argc==2) corpus(argv[1]);std::cout << "map checks=" << checks << " PASS\n";return 0;}
    catch(const std::exception& e) {std::cerr << "FAIL: " << e.what() << '\n';return 1;}
}
