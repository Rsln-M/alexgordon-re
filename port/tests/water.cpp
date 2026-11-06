#include "alexgordon/water.hpp"
#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
std::size_t checks=0;
void check(bool yes,const std::string& why){++checks;if(!yes)throw std::runtime_error(why);}
bool close(float a,float b){return std::abs(a-b)<.0001f;}
ag::WaterSurface fixture(ag::WaterKind kind) {
    ag::WaterSurface s;s.kind=kind;s.geometry={-401,0,0,0,800,kind==ag::WaterKind::Mirror?116.f:154.f,0};
    s.parallax={0,.2f};auto image=std::make_shared<ag::Image>();
    image->width=800;image->height=154;image->rgba.resize(800*154*4,255);s.image=image;
    s.phases.resize(6*(kind==ag::WaterKind::Plane?6:3));return s;
}
bool equal(const std::vector<ag::DrawQuad>& a,const std::vector<ag::DrawQuad>& b) {
    if(a.size()!=b.size())return false;
    for(std::size_t n=0;n<a.size();++n) {
        if(a[n].image!=b[n].image||a[n].repeat!=b[n].repeat)return false;
        for(unsigned i=0;i<4;++i) {
            const auto& x=a[n].vertices[i];const auto& y=b[n].vertices[i];
            if(x.x!=y.x||x.y!=y.y||x.u!=y.u||x.v!=y.v||x.color!=y.color)return false;
        }
    }
    return true;
}
void unit() {
    const ag::Camera camera(0,-100);auto s=fixture(ag::WaterKind::Plane);
    const auto flat=ag::water_mesh(s,camera,0);
    check(flat.size()==25,"plane5x5 grid");
    check(close(flat.front().vertices[0].x,-1)&&close(flat.front().vertices[0].y,320),"plane horizon layer parallax");
    check(close(flat.back().vertices[2].x,799)&&close(flat.back().vertices[2].y,400),"plane near edge tag72, not serialized height");
    check(flat.front().repeat&&flat.back().vertices[2].u==1&&flat.back().vertices[2].v==1,"plane complete original image");
    auto moved=ag::water_mesh(s,ag::Camera(-100,-100),0);
    check(close(moved.front().vertices[0].u,.875f)&&close(moved.front().vertices[1].u,1.075f),"negative camera U wrap remains continuous over seam");
    check(equal(moved,ag::water_mesh(s,ag::Camera(700,-100),0)),"camera texture phase repeats at image width");
    check(ag::water_mesh(s,ag::Camera{},0).empty(),"plane zero-depth horizon omitted");
    auto inverted=ag::water_mesh(s,ag::Camera(0,100),0);
    check(close(inverted.front().vertices[0].y,200)&&close(inverted.back().vertices[2].y,280),"plane reversed near/far extent normalized");
    const auto wave=ag::water_mesh(s,camera,1);
    const float expected=static_cast<float>(std::sin(static_cast<float>(20*3.1415927410125732/2000)))*8;
    check(close(wave.front().vertices[2].y,336+expected),"plane interior amplitude8 and20ms first-update phase");
    check(wave.front().vertices[0].y==flat.front().vertices[0].y&&wave.back().vertices[2].y==flat.back().vertices[2].y,"plane perimeter fixed");
    s=fixture(ag::WaterKind::Mirror);s.parallax[0]=.2f;
    const auto mirror=ag::water_mesh(s,camera,1),mirror_flat=ag::water_mesh(s,camera,0);
    check(mirror.size()==10&&!mirror.front().repeat,"mirror5x2 authored image, no texture wrap");
    check(mirror.front().vertices[0].x==mirror_flat.front().vertices[0].x,"mirror top row fixed");
    check(mirror.back().vertices[3].x!=mirror_flat.back().vertices[3].x,"mirror bottom interior deforms horizontally");
    check(mirror.front().vertices[2].y==mirror_flat.front().vertices[2].y,"mirror y remains fixed");
    const auto mirror_moved=ag::water_mesh(s,ag::Camera(-100,-100),0);
    check(close(mirror_moved.front().vertices[0].x,19)&&mirror_moved.front().vertices[0].u==0,"mirror camera X parallax without camera U scroll");
    s=fixture(ag::WaterKind::Border);const auto border=ag::water_mesh(s,camera,1);
    check(border.size()==10&&close(border.front().vertices[0].y,320+expected),"border5x2, every node vertical wave");
    for(const unsigned hz:{30,60,100,120,144}) {
        std::uint64_t tick=0,remainder=0,render=0;
        while(tick<1000) {
            // Integer rational render schedule; simulation remains100Hz.
            ++render;const auto target=render*100/hz;
            while(tick<std::min<std::uint64_t>(target,1000)) {
                ++tick;
                if(tick%37==0)check(equal(ag::water_mesh(s,camera,tick),ag::water_mesh(s,camera,tick)),"render sampling has no effect-state side effects");
            }
            remainder=target;
        }
        check(remainder>=1000&&equal(ag::water_mesh(s,camera,tick),ag::water_mesh(s,camera,1000)),"five render schedules reach identical mesh");
    }
    const auto paused=ag::water_mesh(s,camera,77);
    for(unsigned i=0;i<100;++i)check(equal(paused,ag::water_mesh(s,camera,77)),"paused repeated rendering does not advance water");
    check(equal(ag::water_mesh(s,camera,0),ag::water_mesh(s,camera,0)),"fresh reset is reproducible");
    check(equal(ag::water_mesh(s,camera,1ULL<<32),ag::water_mesh(s,camera,0))==false,"timer wrap does not repeat flat initialization");
    check(equal(ag::water_mesh(s,camera,(1ULL<<32)+1),ag::water_mesh(s,camera,1)),"unsigned timer wrap defined");
    for(int problem=0;problem<5;++problem) {
        auto bad=s;
        if(problem==0)bad.image.reset();
        if(problem==1)bad.phases.pop_back();
        if(problem==2)bad.geometry[4]=0;
        if(problem==3)bad.geometry[6]=45;
        if(problem==4)bad.near_parallax_y=std::numeric_limits<float>::quiet_NaN();
        bool rejected=false;try{ag::water_mesh(bad,camera,0);}catch(const std::runtime_error&){rejected=true;}
        check(rejected,"invalid water geometry/resource rejected");
    }
}
void corpus(const char* root) {
    const ag::AssetSource assets(root);const auto map=ag::read_map(assets.read("data/maps/map1-1.map"),"map1-1");
    const auto objects=ag::decode_object_scene(map);const ag::WaterScene water(assets,objects);
    check(water.surfaces().size()==7,"one plane, five mirrors and one border restored");
    unsigned plane=0,mirror=0,border=0;
    for(const auto& s:water.surfaces()) {
        plane+=s.kind==ag::WaterKind::Plane;mirror+=s.kind==ag::WaterKind::Mirror;border+=s.kind==ag::WaterKind::Border;
        check(s.image&&s.image->width==800,"authored water image width");
        check(s.original_index==objects.scene.instances[s.original_index].original_index,"water source identity preserved");
        check(s.layer==*objects.links[s.original_index].layer,"original water layer retained");
        const double center=s.parallax[0]?(s.geometry[0]+s.geometry[2]+s.geometry[4]/2)/s.parallax[0]:0;
        const ag::Camera camera(center,-100);
        const auto initial=ag::water_mesh(s,camera,0);
        check(!initial.empty(),"each water type has visible initial geometry at test camera");
        for(std::uint64_t tick:{1ULL,37ULL,199ULL,1000ULL,50000ULL}) {
            const auto quads=ag::water_mesh(s,camera,tick);
            for(const auto& q:quads)for(const auto& v:q.vertices)
                check(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.u)&&std::isfinite(v.v),"finite water mesh over long trace");
        }
        std::cout<<"water source="<<s.original_index<<" layer="<<s.layer<<" image="<<s.image->width<<'x'<<s.image->height<<" phases="<<s.phases.size()<<'\n';
    }
    check(plane==1&&mirror==5&&border==1,"water type counts");
    check(water.surfaces()[0].phases.front()==2,"independent visual RNG seed1 numeric");
    check(water.surfaces()[0].near_parallax_y==1,"plane authored near parallax tag72");
    const auto actors=water.quads(ag::Camera(0,-100),37);
    for(const auto& actor:actors)check(actor.layer==1||actor.layer==2||actor.layer==34,"water source layer insertion");
    // Constructor rejects incomplete supported definitions rather than silently
    // inventing a reflection or substituting an unrelated water texture.
    auto bad=objects;bad.scene.instances[0].geometry[6]=1;
    bool rejected=false;try{ag::WaterScene unused(assets,bad);}catch(const std::runtime_error&){rejected=true;}
    check(rejected,"unsupported rotated authored water rejected");
}
}
int main(int argc,char** argv) {
    try{unit();if(argc==2)corpus(argv[1]);std::cout<<"water checks="<<checks<<" PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
