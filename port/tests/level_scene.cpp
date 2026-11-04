#include "alexgordon/level_scene.hpp"
#include <SDL.h>
#include <SDL_image.h>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>

namespace {
std::size_t checks=0;
void check(bool yes,const std::string& why){++checks;if(!yes)throw std::runtime_error(why);}
bool close(float a,float b){return std::abs(a-b)<.0001f;}
ag::SceneTag byte(std::uint16_t id,std::uint8_t n){ag::SceneTag t;t.id=id;t.encoding=6;t.payload={n};return t;}
ag::MapFile map_fixture(std::size_t p,std::size_t i,std::size_t l){ag::MapFile m;m.prototypes.resize(p);m.instances.resize(i);m.layers.resize(l);return m;}
ag::SceneData scene_fixture(){
    ag::SceneData s;ag::ScenePrototype p;p.type=200;p.image_path="data/images/test.tga";
    p.tags={byte(18,128),byte(19,255)};s.prototypes.push_back(p);
    for(std::size_t n=0;n<3;++n){
        ag::SceneInstance i;i.type=200;i.decoded=true;i.header=ag::InstanceHeader{};
        for(auto& c:i.header->color)c={255,255,255,255};
        i.geometry={static_cast<float>(n*50),0,0,0,100,100,0};i.record.offset=n+10;s.instances.push_back(i);
    }
    ag::SceneLayer first;first.decoded=true;first.name="first";first.members={2,0};first.parallax={.2f,.5f};
    ag::SceneLayer last;last.decoded=true;last.name="last";last.members={0,1,0};last.parallax={1,1};
    s.layers={first,last};return s;
}
void unit(){
    auto image=std::make_shared<ag::Image>();image->width=2;image->height=2;image->rgba.resize(16,255);
    ag::StaticSprite sprite;sprite.image=image;sprite.geometry={100,200,10,20,30,40,0};sprite.parallax={.5f,.25f};
    for(auto& c:sprite.color)c={10,20,30,40};
    ag::Camera camera(40,80,2);auto q=ag::make_static_quad(sprite,camera);
    check(close(q.vertices[0].x,580)&&close(q.vertices[0].y,700),"parallax translated top left");
    check(close(q.vertices[2].x,640)&&close(q.vertices[2].y,780),"geometry extent and zoom");
    check(q.vertices[0].u==0&&q.vertices[0].v==0&&q.vertices[2].u==1&&q.vertices[2].v==1,"ordinary UV corners");
    sprite.mirror_x=true;sprite.mirror_y=true;q=ag::make_static_quad(sprite,camera);
    check(q.vertices[0].u==1&&q.vertices[0].v==1&&q.vertices[2].u==0&&q.vertices[2].v==0,"mirrored UV corners");
    check(q.vertices[0].color==std::array<std::uint8_t,4>{10,20,30,40},"vertex color retained");
    sprite.geometry={100,200,10,20,30,40,90};q=ag::make_static_quad(sprite,ag::Camera{});
    check(close(q.vertices[0].x,520)&&close(q.vertices[0].y,490),"rotation local origin about position");
    check(close(q.vertices[1].x,520)&&close(q.vertices[1].y,460),"rotation top right");
    check(close(q.vertices[2].x,560)&&close(q.vertices[2].y,460),"rotation bottom right");
    sprite.geometry={-3,-5,0,0,6,8,0};sprite.repeat=true;sprite.mirror_x=false;sprite.mirror_y=false;
    q=ag::make_static_quad(sprite,ag::Camera{});
    check(q.repeat&&close(q.vertices[0].u,.5f)&&close(q.vertices[0].v,.5f),"negative world wrap origins");
    check(close(q.vertices[2].u,3.5f)&&close(q.vertices[2].v,4.5f),"wrap UV spans beyond one repeat");
    const auto moved=ag::make_static_quad(sprite,ag::Camera(100,200,2));
    check(moved.vertices[0].u==q.vertices[0].u&&moved.vertices[0].v==q.vertices[0].v,"wrap phase independent of camera/parallax");
    sprite.geometry[0]+=2;const auto repeated=ag::make_static_quad(sprite,ag::Camera{});
    check(repeated.vertices[0].u==q.vertices[0].u,"wrap phase continuous over image periods");
    // Synthetic image only, under the configured workspace-local test directory.
    const auto root=std::filesystem::current_path()/"level_scene_test_assets";
    std::filesystem::create_directories(root/"data/images");
    std::vector<std::uint8_t> tga(18,0);tga[2]=2;tga[12]=2;tga[14]=2;tga[16]=24;tga[17]=0x20;
    for(std::size_t n=0;n<4;++n){tga.push_back(0);tga.push_back(0);tga.push_back(255);}
    std::ofstream out(root/"data/images/test.tga",std::ios::binary);out.write(reinterpret_cast<const char*>(tga.data()),static_cast<std::streamsize>(tga.size()));out.close();
    // Synthetic JPEG writer is available in the already-installed SDL_image.
    SDL_Surface* surface=SDL_CreateRGBSurfaceWithFormat(0,2,2,32,SDL_PIXELFORMAT_RGBA32);
    if(!surface)throw std::runtime_error(SDL_GetError());
    SDL_FillRect(surface,nullptr,SDL_MapRGBA(surface->format,100,150,200,255));
    const auto jpg=root/"data/images/fallback.jpg";
    const int saved=IMG_SaveJPG(surface,jpg.string().c_str(),95);SDL_FreeSurface(surface);
    if(saved)throw std::runtime_error(IMG_GetError());
    auto write=[&](const char* file,const std::vector<std::uint8_t>& bytes){std::ofstream f(root/"data/images"/file,std::ios::binary);f.write(reinterpret_cast<const char*>(bytes.data()),static_cast<std::streamsize>(bytes.size()));};
    auto mask=tga;for(std::size_t n=18;n<mask.size();n+=3)mask[n]=128;
    write("_fallback.tga",mask);write("gif_only.gif",{1,2,3});
    write("badsize.tga",tga);auto small=mask;small[12]=1;small[14]=1;write("_badsize.tga",small);
    write("badfirst.tga",{1,2,3});
    std::filesystem::copy_file(jpg,root/"data/images/badfirst.jpg",std::filesystem::copy_options::overwrite_existing);
    ag::AssetSource source(root);
    const auto fallback=ag::load_map_image(source,"DATA\\IMAGES\\FALLBACK.TGA");
    check(fallback.base_path=="data/images/fallback.jpg"&&fallback.mask_path=="data/images/_fallback.tga","explicit TGA JPEG fallback and mask probing");
    check(fallback.image->width==2&&fallback.image->rgba[3]==128,"fallback mask composed from blue channel");
    const auto priority=ag::load_map_image(source,"data/images/test.jpg");check(priority.base_path=="data/images/test.tga","TGA priority for explicit JPEG input");
    const auto badfirst=ag::load_map_image(source,"data/images/badfirst.tga");
    check(badfirst.base_path=="data/images/badfirst.jpg"&&!badfirst.diagnostics.empty(),"undecodable TGA falls back with retained diagnostic");
    bool rejected=false;try{ag::load_map_image(source,"data/images/gif_only.tga");}catch(const std::runtime_error&){rejected=true;}
    check(rejected,"explicit TGA does not probe GIF");
    rejected=false;try{ag::load_map_image(source,"data/images/../images/test.tga");}catch(const std::runtime_error&){rejected=true;}
    check(rejected,"unsafe original path rejected before stem probing");
    rejected=false;try{ag::load_map_image(source,"data/images/test.png");}catch(const std::runtime_error&){rejected=true;}
    check(rejected,"unsupported PNG explicit error");
    rejected=false;try{ag::load_map_image(source,"data/images/badsize.tga");}catch(const std::runtime_error&){rejected=true;}
    check(rejected,"map mask size mismatch fails explicitly");
    auto s=scene_fixture();auto m=map_fixture(1,3,2);ag::LevelScene level(source,m,s);
    check(level.sprite_count()==3,"last membership wins without duplicate drawing");
    check(level.ledger().size()==8,"every prototype instance and layer record in ledger");
    q=level.quads(ag::Camera{}).at(0);
    check(close(q.vertices[0].x,500),"layer file order then creation ID");
    check(q.vertices[0].color[3]==127&&q.vertices[1].color[3]==254,"prototype alpha multiply shift");
    const auto qs=level.quads(ag::Camera{});
    check(close(qs[1].vertices[0].x,400)&&close(qs[2].vertices[0].x,450),"last layer creation order");
    check(level.quads(ag::Camera(10000,10000)).empty(),"offscreen culling");
    ag::DrawQuad actor;actor.image=image;
    const auto with_actor=level.quads(ag::Camera{},&actor,0);
    check(with_actor.size()==4 && with_actor[1].image==image,"actor follows its layer before foreground");
    const auto front=level.quads(ag::Camera{},&actor,1);
    check(front.size()==4 && front.back().image==image,"actor in last layer follows static entries");
    check(level.coverage_dump().find("provisional")!=std::string::npos,"provisional status explicit");
    auto skipped=[&](const ag::SceneData& data,const std::string& reason){
        ag::LevelScene l(source,m,data);check(l.sprite_count()==0,"no candidates: "+reason);
        check(l.coverage_dump().find(reason)!=std::string::npos,"ledger reason: "+reason);
    };
    auto bad=s;bad.prototypes[0].image_path="data/images/missing.tga";skipped(bad,"Missing or undecodable");
    bad=s;bad.prototypes[0].tags.push_back(byte(5,1));skipped(bad,"Additive blending");
    bad=s;bad.prototypes[0].tags.push_back(byte(71,1));for(auto& i:bad.instances)i.geometry[6]=90;skipped(bad,"Rotated world texture wrapping");
    bad=s;for(auto& i:bad.instances)i.header->parent_ref=1;skipped(bad,"Parent/folder");
    bad=s;for(auto& i:bad.instances)i.header->secondary_color[0][0]=1;
    ag::LevelScene lit(source,m,bad);check(lit.sprite_count()==3&&lit.coverage_dump().find("secondary lighting omitted")!=std::string::npos,"secondary lighting omitted explicitly");
    bad=s;for(auto& i:bad.instances)i.geometry[4]=0;skipped(bad,"Nonpositive");
    bad=s;for(auto& l:bad.layers)l.members.clear();skipped(bad,"No decoded layer");
    bad=s;for(auto& i:bad.instances){i.decoded=false;i.reason="Opaque test";}skipped(bad,"Opaque test");
}
void corpus(const std::filesystem::path& root){
    ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"));const auto scene=ag::decode_scene(map);
    // B2 retains exact-path policy. Fresh binary evidence explains these two
    // historical explicit-path misses without changing original filenames.
    const auto welcome=ag::load_map_image(assets,"data/images/menu/welcome_board.gif");
    check(welcome.base_path=="data/images/menu/welcome_board.jpg" && welcome.mask_path=="data/images/menu/_welcome_board.gif","historical welcome reference resolves with binary probe order");
    const auto buttons=ag::load_map_image(assets,"data/images/map/battons.gif");
    check(buttons.base_path=="data/images/map/battons.jpg" && buttons.mask_path=="data/images/map/_battons.gif","historical battons reference resolves with binary probe order");
    ag::LevelScene level(assets,map,scene);check(level.ledger().size()==3730,"map1-1 ledger rows");check(level.sprite_count()>0,"map1-1 static scene populated");
    std::map<std::string,std::size_t> count,reasons;for(const auto& e:level.ledger()){++count[e.status];if(e.status=="skipped")++reasons[e.reason];}
    check(count["decoded"]==206,"map1-1 metadata record coverage");check(count["provisional"]+count["skipped"]==3524,"map1-1 instance coverage");
    check(count["provisional"]==level.sprite_count(),"each candidate drawn exactly once");
    check(level.sprite_count()==3053 && count["skipped"]==471,"map1-1 exact static coverage ledger");
    std::size_t derived=0,secondary=0;
    for(const auto& e:level.ledger())if(e.status=="skipped") {
        if(e.reason.rfind("Derived instance body is opaque; type ",0)==0)++derived;
        else if(e.reason=="Secondary prototype image unsupported")++secondary;
        else throw std::runtime_error("Unexpected map1-1 skipped record: "+e.reason);
    }
    check(derived==462&&secondary==9,"map1-1 exact unsupported categories");
    std::cout<<"map1-1 level sprites="<<level.sprite_count()<<" decoded="<<count["decoded"]<<" provisional="<<count["provisional"]<<" skipped="<<count["skipped"]<<'\n';
    std::cout<<"camera origin visible="<<level.quads(ag::Camera{}).size()<<'\n';
    for(const auto& r:reasons)std::cout<<"skipped "<<r.second<<" "<<r.first<<'\n';
}
}
int main(int argc,char** argv){try{unit();if(argc==2)corpus(argv[1]);std::cout<<"level scene checks="<<checks<<" PASS\n";return 0;}catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}}
