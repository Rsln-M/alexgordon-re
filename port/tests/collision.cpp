#include "alexgordon/collision.hpp"
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
std::size_t checks=0;
void check(bool x,const char* why){++checks;if(!x)throw std::runtime_error(why);}
void near(float x,float y,const char* why){check(std::abs(x-y)<.0002f,why);}
template<class F>void fails(F f,const char* why){bool caught=false;try{f();}catch(const std::runtime_error&){caught=true;}check(caught,why);}
ag::CollisionSegment segment(float x0,float y0,float x1,float y1,std::uint8_t flag=1){return {{x0,y0},{x1,y1},0,flag,0};}
}
int main(int argc,char** argv){try{
    const ag::CollisionBounds bounds{-1,-2,2,2};
    ag::CollisionWorld floor(std::vector<ag::CollisionSegment>{segment(-100,0,100,0)});
    auto r=floor.solve({0,-1},{0,2},bounds);
    near(r.position.y,0,"floor contact advance");near(r.velocity.y,0,"floor normal velocity");
    check(r.grounded,"floor grounded");check(r.contacts.size()==1,"one floor contact");near(r.contacts[0].time,.5f,"floor impact fraction");
    r=floor.solve({0,-.1f},{3,.6f},bounds);near(r.velocity.x,3,"floor tangent preserved");near(r.velocity.y,0,"gravity blocked");
    near(r.position.x,.5f,"original pre-impact tangential advance");
    r=floor.solve({0,1},{0,0},bounds);near(r.position.y,0,"initial penetration recovery");
    check(r.grounded,"penetration grounding");check(!r.iteration_limit,"penetration convergence");
    r=floor.solve({0,-99},{0,200},bounds);near(r.position.y,0,"fast floor sweep");near(r.velocity.y,0,"fast floor stop");
    ag::CollisionWorld wall(std::vector<ag::CollisionSegment>{segment(0,-100,0,100)});
    r=wall.solve({-3,-10},{4,0},bounds);near(r.position.x,-1,"wall advance");near(r.velocity.x,0,"wall stop");check(!r.grounded,"wall not ground");
    ag::CollisionWorld ceiling(std::vector<ag::CollisionSegment>{segment(-100,-10,100,-10)});
    r=ceiling.solve({0,-5},{0,-5},bounds);near(r.position.y,-8,"ceiling advance");near(r.velocity.y,0,"ceiling stop");check(!r.grounded,"ceiling not ground");
    ag::CollisionWorld slope(std::vector<ag::CollisionSegment>{segment(-100,100,100,-100)});
    r=slope.solve({0,-3},{0,4},bounds);near(r.velocity.x,-2,"slope tangent x");near(r.velocity.y,2,"slope tangent y");check(r.grounded,"slope normal grounds");
    ag::CollisionWorld platform(std::vector<ag::CollisionSegment>{segment(-100,0,100,0,0)});
    r=platform.solve({0,-1},{0,2},bounds);check(r.grounded,"one-sided landing");near(r.velocity.y,0,"one-sided stop");
    r=platform.solve({0,3},{0,-5},bounds);near(r.velocity.y,-5,"one-sided upward passage");check(r.contacts.empty(),"one-sided skip upward");
    r=floor.solve({0,-1},{0,2},bounds,0x40);near(r.velocity.y,2,"mask skips solid");
    r=platform.solve({0,-1},{0,2},bounds,0x20);near(r.velocity.y,2,"mask skips platform");
    ag::CollisionWorld disabled(std::vector<ag::CollisionSegment>{segment(-100,0,100,0,0x11)});
    r=disabled.solve({0,-1},{0,2},bounds);near(r.velocity.y,2,"disabled segment skipped");
    r=floor.solve({0,-1},{0,2},bounds,0x60,.5f);near(r.velocity.y,-1,"restitution response");
    r=floor.solve({0,-1},{4,2},bounds,0x60,0,.25f);near(r.velocity.x,3,"friction response");
    ag::WrfFile wrf;ag::WrfRecord record;record.values={-100,0,100,0,200};record.flag=3;wrf.records.push_back(record);
    ag::CollisionWorld imported(wrf);near(imported.segments()[0].extra,200,"fifth float retained");check(imported.segments()[0].flags==3,"flags retained");
    r=imported.solve({0,-1},{0,2},bounds);check(r.contacts[0].flags==3,"contact flags retained");
    const float inf=std::numeric_limits<float>::infinity();
    fails([&]{floor.solve({inf,0},{0,0},bounds);},"nonfinite query");
    fails([&]{floor.solve({0,0},{0,0},{0,0,0,1});},"empty bounds");
    fails([&]{ag::CollisionWorld invalid(std::vector<ag::CollisionSegment>{segment(0,0,0,0)});},"degenerate segment");
    fails([&]{ag::CollisionWorld invalid(std::vector<ag::CollisionSegment>{segment(0,0,inf,0)});},"nonfinite segment");
    if(argc>1) {
        std::size_t files=0,records=0;
        for(const auto& entry:std::filesystem::directory_iterator(std::filesystem::path(argv[1])/"data/maps")) {
            if(entry.path().extension()!=".wrf")continue;
            std::ifstream input(entry.path(),std::ios::binary);
            check(static_cast<bool>(input),"open WRF corpus");
            const std::vector<std::uint8_t> bytes((std::istreambuf_iterator<char>(input)),{});
            const auto file=ag::read_wrf(bytes,entry.path().string());ag::CollisionWorld world(file);
            check(world.segments().size()==file.records.size(),"WRF conversion retains all segments");
            ++files;records+=world.segments().size();
            if(entry.path().filename()=="map1-1.wrf") {
                ag::CollisionVec position{-5831,-57},velocity{0,0};
                for(int tick=0;tick<120;++tick) {
                    velocity.y=velocity.y*.9f+.6f;
                    auto state=world.solve(position,velocity,{-20,-130,40,130});
                    check(!state.iteration_limit,"map1-1 contact budget");
                    position={state.position.x+state.velocity.x,state.position.y+state.velocity.y};
                    velocity=state.velocity;
                }
                near(position.x,-5831,"map1-1 fall x");near(position.y,-33,"map1-1 spawn floor y");near(velocity.y,0,"map1-1 rest velocity");
            }
        }
        check(files==51,"complete WRF corpus");check(records==8534,"complete WRF segment corpus");
        std::cout<<"corpus files="<<files<<" segments="<<records<<'\n';
    }
    std::cout<<"collision checks="<<checks<<" PASS (static evidence-derived subset; ordering provisional)\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
