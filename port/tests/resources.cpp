#include "alexgordon/resources.hpp"
#include <algorithm>
#include <fstream>
#include <cmath>
#include <locale>
#include <iostream>
#include <set>
#include <stdexcept>

namespace {
int checks=0;
void check(bool b,const std::string& why) {++checks;if(!b)throw std::runtime_error(why);}
void decimal_tests() {
    check(ag::finite_decimal(".7")==.7f,"Float fraction rounds to accepted preset");
    check(ag::finite_decimal("-1.25e+2")==-125.f,"Signed scientific decimal");
    const auto zero=ag::finite_decimal("-0");
    check(zero && *zero==0 && std::signbit(*zero),"Negative zero preserved");
    for(const auto* bad:{"", "+1", " 1", "1 ", ".", "-", "1e", "1e+", "1x", "0x1p0", "nan", "inf", "1e100", "1e-100", "1,5"})
        check(!ag::finite_decimal(bad),std::string("Strict float rejects: ")+bad);
    check(!ag::finite_decimal(std::string_view("1\0x",3)),"Embedded NUL rejects");
    struct Comma:std::numpunct<char>{char do_decimal_point()const override{return ',';}};
    struct Restore {std::locale previous;~Restore(){std::locale::global(previous);}} restore{std::locale()};
    std::locale::global(std::locale(restore.previous,new Comma));
    check(ag::finite_decimal(".7")==.7f && !ag::finite_decimal("0,7"),"Process locale does not alter parsing");
}
template<class F> void rejects(F f,const std::string& part="") {
    try {f();} catch(const std::exception& e) {
        check(std::string(e.what()).find(part)!=std::string::npos,std::string("Diagnostic: ")+e.what());return;
    }
    throw std::runtime_error("Expected rejection: "+part);
}
using Bytes=std::vector<std::uint8_t>;
void put(Bytes& b,std::size_t p,std::uint32_t n,std::size_t size=4) {
    for(std::size_t i=0;i<size;++i)b.at(p+i)=static_cast<std::uint8_t>(n>>(8*i));
}
void number(Bytes& b,std::uint32_t n,std::size_t size=4) {
    auto p=b.size();b.resize(p+size);put(b,p,n,size);
}
void name(Bytes& b,const std::string& n) {auto p=b.size();b.resize(p+24);std::copy(n.begin(),n.end(),b.begin()+p);}
void props(Bytes& b,const std::vector<std::pair<std::string,std::string>>& ps) {
    for(const auto& p:ps) {
        number(b,p.first.size(),2);number(b,p.second.size(),2);
        b.insert(b.end(),p.first.begin(),p.first.end());b.insert(b.end(),p.second.begin(),p.second.end());
    }
}
Bytes fixture() {
    Bytes b(36);name(b,"root");number(b,0);number(b,0);number(b,1,2);number(b,1,2);
    props(b,{{"unknown","opaque"}});auto own=b.size();
    name(b,"child");number(b,3);number(b,42);number(b,0,2);number(b,0,2);
    auto tree_end=b.size(),bo=b.size();b.resize(b.size()+32);number(b,5,2);number(b,1,2);
    props(b,{{"key","test"},{"path","data/test.tga"},{"preload","false"},{"column","2"},{"row","3"}});
    auto bs=b.size()-bo,co=b.size();b.resize(b.size()+32);number(b,2,2);number(b,1,2);
    props(b,{{"key","hello"},{"text",std::string("\xcf\xf0\xe8\xe2\xe5\xf2")}});
    auto cs=b.size()-co,ai=b.size();
    name(b,"root");number(b,36);number(b,own-36);
    name(b,"child");number(b,own);number(b,tree_end-own);
    std::uint32_t h[]={0x41544144,0,36,static_cast<std::uint32_t>(ai),2,
        static_cast<std::uint32_t>(bo),static_cast<std::uint32_t>(bs),static_cast<std::uint32_t>(co),static_cast<std::uint32_t>(cs)};
    for(int i=0;i<9;++i) put(b,i*4,h[i]);
    return b;
}
void foundational() {
    decimal_tests();
    auto t=ag::cp1251(std::string("\xcf\xf0\xe8\xe2\xe5\xf2\xa8\xb8\x98"));
    check(t.utf8==u8"ПриветЁё�","CP1251 Cyrillic/undefined");
    check(t.undefined_bytes==std::vector<std::size_t>{8},"Undefined source position");
    check(t.bytes.size()==9,"Raw retained");
    check(ag::cp1251(std::string("a\0b",3)).utf8.size()==3,"Embedded NUL retained");
    check(ag::decimal_prefix(" -2147483648tail")==INT32_MIN,"Decimal minimum");
    check(ag::decimal_prefix("+2147483647")==INT32_MAX,"Decimal maximum");
    check(ag::decimal_prefix("junk")==0,"Decimal invalid prefix");
    rejects([]{ag::decimal_prefix("2147483648");},"overflow");
    rejects([]{ag::decimal_prefix("-2147483649");},"overflow");
    auto b=fixture();auto db=ag::read_dtm(b,"synthetic.dtm");
    check(db.source==b,"Source retained");check(db.index.size()==2&&db.modules.size()==2,"Tree/index framing");
    check(db.module("root").own_end<db.module("root").end,"Root own extent differs");
    check(db.module("child").subtype==42,"Unknown subtype retained");
    check(db.image("test").preload,"Preload is value != zero, not boolean parser");
    check(db.image("test").columns==2&&db.image("test").rows==3,"Image metadata");
    check(db.string("hello").text.utf8==u8"Привет","String lookup");
    rejects([&]{db.module("ROOT");},"Missing module");
    rejects([&]{db.image("missing");},"Missing image");
    rejects([&]{db.string("missing");},"Missing string");
    for(std::size_t i=0;i<b.size();++i) {
        Bytes short_file(b.begin(),b.begin()+i);rejects([&]{ag::read_dtm(short_file,"short.dtm");},"short.dtm");
    }
    for(auto p:std::vector<std::size_t>{0,8,12,16,20,24,28,32}) {
        auto bad=b;put(bad,p,0xffffffff);rejects([&]{ag::read_dtm(bad);});
    }
    auto bad=b;put(bad,68,65535,2);rejects([&]{ag::read_dtm(bad);}); // property count
    bad=b;put(bad,72,65535,2);rejects([&]{ag::read_dtm(bad);}); // property key length
    bad=b;bad.push_back(0);rejects([&]{ag::read_dtm(bad);},"coverage");
    auto lim=ag::ReaderLimits{};lim.depth=0;rejects([&]{ag::read_dtm(b,"depth",lim);},"Nesting");
    lim={};lim.nodes=1;rejects([&]{ag::read_dtm(b,"nodes",lim);});
    lim={};lim.properties=0;rejects([&]{ag::read_dtm(b,"props",lim);},"budget");
    lim={};lim.bytes=4;rejects([&]{ag::read_dtm(b,"bytes",lim);},"byte limit");
    // Duplicate flat entries must fail instead of silently overwriting lookup.
    for (std::size_t which=0;which<2;++which) {
        bad=b;const auto off=db.header[5+which*2],size=db.header[6+which*2];
        Bytes object(b.begin()+off+36,b.begin()+off+size);
        bad.insert(bad.begin()+off+size,object.begin(),object.end());
        put(bad,off+34,2,2);put(bad,12,db.header[3]+object.size());
        put(bad,24+which*8,size+object.size());
        if(which==0)put(bad,28,db.header[7]+object.size());
        rejects([&]{ag::read_dtm(bad);},"duplicate resource key");
    }
    for (std::size_t which=0;which<2;++which) {
        auto off=db.header[5+which*2];
        bad=b;put(bad,off+36,65535,2);rejects([&]{ag::read_dtm(bad);},"Truncated");
        bad=b;put(bad,off+32,65535,2);rejects([&]{ag::read_dtm(bad);});
        bad=b;put(bad,off+34,65535,2);rejects([&]{ag::read_dtm(bad);});
    }
    auto ai=db.header[3];bad=b;std::copy_n(b.begin()+ai,24,bad.begin()+ai+32);
    rejects([&]{ag::read_dtm(bad);},"Duplicate index");
    bad=b;put(bad,ai+28,db.index[0].size+1);rejects([&]{ag::read_dtm(bad);},"extent");
    rejects([]{ag::property({{ag::cp1251("a"),ag::cp1251("1"),0},{ag::cp1251("a"),ag::cp1251("2"),0}},"a");},"Duplicate property");
}

Bytes bytes(const std::string& s) {return Bytes(s.begin(),s.end());}
void ini_xml() {
    const auto ini=ag::read_ini(bytes("[ s e c ]\r\n k e y =  -12tail \r\nkey=99\n;key=comment\n[sec]\nother=5\n"));
    check(ini.entries.size()==6,"INI raw lines");
    check(ini.entries[1].raw==" k e y =  -12tail ","INI raw bytes preserved");
    check(ini.integer("sec","key")==-12,"INI whitespace and first value");
    check(!ini.get("Sec","key"),"INI section case sensitive");
    check(!ini.get("s e c","key"),"INI query does not skip spaces");
    check(!ini.get("sec","other"),"INI first matching section only");
    check(ini.get("sec",";key")->bytes=="comment","INI semicolon is literal");
    auto c=ag::read_ini(bytes(";[unused]\n;frames=10\n[main]\nframes=7\n"));
    check(c.integer("unused",";frames")==10,"INI bracket scan without comment stripping");
    rejects([]{ag::read_ini(bytes("[broken"),"bad.ini");},"bad.ini");
    rejects([]{ag::read_ini(Bytes{0});},"NUL");
    auto lim=ag::ReaderLimits{};lim.properties=1;
    rejects([&]{ag::read_ini(bytes("a\nb"),"budget.ini",lim);},"budget");
    auto xml=bytes(u8"\ufeff<ResourceManifest><Resources id='A'><SetDefaults path='data/sound' idprefix='S_'/><Sound id='ONE' path='one' volume='0.2'/><SetDefaults idprefix='X_'/><Sound path='two'/></Resources><Resources id='B'><Sound id='THREE' path='three.ogg'/></Resources></ResourceManifest>");
    auto manifest=ag::read_manifest(xml);
    check(manifest.groups==std::vector<std::string>{"A","B"},"XML groups");
    check(manifest.entries.size()==3,"XML sequential defaults");
    check(manifest.entries[0].id=="S_ONE"&&manifest.entries[0].path=="data/sound/one.ogg","Manifest ID/path defaults");
    check(manifest.entries[0].attributes.at("volume")=="0.2","Manifest unknown attributes retained");
    check(manifest.entries[1].id=="X_two"&&manifest.entries[2].id=="X_THREE","Partial defaults and group carry");
    for(const auto& bad:std::vector<std::string>{"", "<ResourceManifest>", "<wrong/>","<ResourceManifest/><extra/>",
        "<!DOCTYPE x><ResourceManifest/>","<ResourceManifest><Resources id='x'><Sound/></Resources></ResourceManifest>",
        "<ResourceManifest><Resources id='x'><Sound id='a' path='x'/><Sound id='a' path='y'/></Resources></ResourceManifest>"})
        rejects([&]{ag::read_manifest(bytes(bad));});
    lim={};lim.depth=1;rejects([&]{ag::read_manifest(xml,"depth.xml",lim);},"limit");
    auto db=ag::read_dtm(fixture());
    auto ref=bytes(u8"<MAIN_MODULE unknown='opaque'>root<SPRITE_MODULE _subType='NONE'>child</SPRITE_MODULE><PICTURES_MODULE><IMAGE_MODULE path='data/test.tga' preload='false' column='2' row='3'>test</IMAGE_MODULE></PICTURES_MODULE><TEXTS_MODULE><STRING_MODULE text='Привет'>hello</STRING_MODULE></TEXTS_MODULE></MAIN_MODULE>");
    const auto diff=ag::compare_resource_xml(db,ref);
    check(diff.size()==1&&diff[0].find("XML-only property _subType")!=std::string::npos,"XML comparison catches property difference");
    check(ag::compare_resource_xml(db,bytes("<MAIN_MODULE>wrong</MAIN_MODULE>")).size()>=4,"XML mismatch ledger");
}

void write(const std::filesystem::path& file,const Bytes& b) {
    std::filesystem::create_directories(file.parent_path());std::ofstream f(file,std::ios::binary);
    f.write(reinterpret_cast<const char*>(b.data()),b.size());if(!f)throw std::runtime_error("Fixture write failed");
}
Bytes tga(int width,int height,std::uint8_t blue) {
    Bytes b(18);b[2]=2;b[12]=static_cast<std::uint8_t>(width);b[14]=static_cast<std::uint8_t>(height);b[16]=24;b[17]=32;
    for(int i=0;i<width*height;++i){b.push_back(blue);b.push_back(20);b.push_back(30);}return b;
}
void image_store() {
    const auto root=std::filesystem::current_path()/"test-output/resource-fixtures";
    write(root/"data/base.tga",tga(2,1,1));write(root/"data/_base.tga",tga(2,1,77));
    write(root/"data/plain.tga",tga(2,1,1));
    write(root/"data/base.jpg",Bytes{1,2}); // Probe must prefer the available TGA.
    write(root/"data/_base.gif",Bytes{1,2}); // Likewise for masks.
    write(root/"data/explicit.gif",Bytes{1,2});
    write(root/"data/explicit.tga",tga(2,1,1));
    write(root/"data/suffix.tga",tga(2,1,1));write(root/"data/suffix_.tga",tga(2,1,66));
    write(root/"data/mismatch.tga",tga(2,1,1));write(root/"data/_mismatch.tga",tga(1,1,55));
    write(root/"data/bad.tga",Bytes{1,2});
    write(root/"data/Dup.tga",tga(2,1,1));write(root/"data/dup.TGA",tga(2,1,1));
    ag::AssetSource source(root);auto db=ag::read_dtm(fixture());
    auto add=[&](std::string key,std::string path){auto d=db.images.front();d.key=key;d.path=path;db.images.push_back(d);};
    add("base","DATA\\BASE");add("plain","data/plain.tga");add("mismatch","data/mismatch.tga");
    add("explicit","data/explicit.gif");add("suffix","data/suffix.tga");
    add("bad","data/bad.tga");add("ambiguous","data/dup.tga");add("unsafe","data/../base.tga");
    ag::ResourceStore store(source,db);
    auto paths=store.image_paths("base");check(paths.base=="data/base.tga"&&paths.mask=="data/_base.tga","Extensionless/prefix resolution");
    auto image=store.image("base");check(image->rgba[3]==77&&image->rgba[7]==77,"Automatic mask channel");
    check(store.image("base")==image,"Immutable cached image reuse");
    store.clear();check(store.image("base")!=image,"Cache clear releases store ownership only");
    check(store.image("plain")->rgba[3]==255,"No-mask image");
    rejects([&]{store.image("mismatch");},"dimensions differ");
    rejects([&]{store.image("bad");},"Decode");
    rejects([&]{store.image("explicit");},"Decode"); // Never replace explicit GIF with TGA.
    check(store.image_paths("suffix").mask.empty(),"No suffix-mask fallback");
    write(root/"data/bad.tga",tga(2,1,3)); // Failures were not cached.
    check(store.image("bad")->width==2,"Decode failure retry");
    rejects([&]{store.image("ambiguous");},"Ambiguous");
    rejects([&]{store.image("unsafe");},"'..'");
    rejects([&]{store.image("missing");},"Missing image key");
    auto options=ag::parse_options({"--asset-root","x","--resource-image","loading_back"},nullptr);
    check(options.resource_image=="loading_back","Resource viewer option");
    rejects([]{ag::parse_options({"--asset-root","x","--resource-image","x","--image","x"},nullptr);},"cannot be combined");
    rejects([]{ag::parse_options({"--asset-root","x","--resource-image","x","--mask","x"},nullptr);},"cannot be combined");
}

void corpus(const std::string& root) {
    ag::AssetSource source(root);auto db=ag::read_dtm(source.read("data/Resources.dtm"));
    check(db.index.size()==29&&db.modules.size()==293&&db.images.size()==170&&db.strings.size()==290,"DTM corpus totals");
    check(db.module("Arcade").own_end-db.module("Arcade").start==175,"Root extent 175 bytes");
    check(db.image("loading_back").path=="data\\images\\menu\\loading_back.jpg","Loading definition");
    check(db.string("lost_life").text.utf8==u8"ВЫ ПОТЕРЯЛИ ЖИЗНЬ!","Localized corpus value");
    check(db.diagnostics.empty(),"Corpus encoding has no undefined bytes");
    const auto diffs=ag::compare_resource_xml(db,source.read("data/Resources.xml"));
    for(const auto& d:diffs)std::cout<<"XML_DIFF "<<d<<'\n';
    std::cout<<"XML differences="<<diffs.size()<<'\n';
    check(diffs.empty(),"DTM/XML property agreement");
    ag::ResourceStore store(source,db);std::size_t decoded=0,masked=0;
    std::map<std::string,std::string> unresolved;
    for(const auto& e:db.images) {
        ag::ImagePaths paths;
        try {paths=store.image_paths(e.key);}
        catch(const std::exception& error) {unresolved[e.key]=error.what();continue;}
        auto image=store.image(e.key);
        check(image==store.image(e.key),"Corpus image cached "+e.key);
        check(image->width>0&&image->height>0,"Corpus image dimensions "+e.key);
        if(e.key=="loading_back")check(image->width==800&&image->height==600,"Loading 800x600");
        ++decoded;if(!paths.mask.empty())++masked;store.clear();
    }
    check(unresolved==std::map<std::string,std::string>{
        {"welcome_board","Missing asset: data/images/menu/welcome_board.gif"},
        {"battons","Missing asset: data/images/map/battons.gif"}},"Exact missing-reference ledger");
    check(decoded==168&&masked==110,"Image corpus coverage");
    for(const auto& e:unresolved)std::cout<<"UNRESOLVED "<<e.first<<": "<<e.second<<'\n';
    std::cout<<"Images decoded="<<decoded<<" masked="<<masked<<'\n';
    std::size_t inis=0,entries=0,fonts=0,sounds=0;
    for(const auto& path:source.paths())if(std::filesystem::path(path).extension()==".ini") {
        auto ini=ag::read_ini(source.read(path),path);++inis;entries+=ini.entries.size();
        // Every first occurrence must be queryable; repeated sections/keys obey first match.
        std::map<std::string,std::map<std::string,std::string>> first;
        std::set<std::string> seen;bool active=false;
        for(const auto& e:ini.entries) {
            if(e.is_section) active=seen.insert(e.section).second;
            else if(active&&e.is_value)first[e.section].emplace(e.key,e.value);
        }
        for(const auto& section:first)for(const auto& p:section.second)
            check(ini.get(section.first,p.first)->bytes==p.second,"INI corpus lookup "+path);
    }
    check(inis==82,"All INI files");
    auto splash=ag::read_ini(source.read("data/splash/param.ini"));
    check(splash.integer("main","show_time")==500&&splash.integer("main","fade_time")==1000,"Splash reference values");
    auto manifest=ag::read_manifest(source.read("data/data.xml"));
    for(const auto& e:manifest.entries) {
        check(std::filesystem::is_regular_file(source.resolve(e.path)),"Manifest asset "+e.id);
        if(e.kind=="Font")++fonts;else if(e.kind=="Sound")++sounds;
    }
    check(fonts==8&&sounds==135,"Manifest corpus totals");
    std::cout<<"INI files="<<inis<<" lines="<<entries<<" fonts="<<fonts<<" sounds="<<sounds<<'\n';
}

}
int main(int argc, char** argv) {
    try {foundational();ini_xml();image_store();if(argc==2)corpus(argv[1]);std::cout<<"Resource checks PASS: "<<checks<<'\n';return 0;}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
