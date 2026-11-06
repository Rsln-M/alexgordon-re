#include "alexgordon/level_session.hpp"
#include <iostream>
#include <cstdlib>
#include <fstream>
int main(int argc,char** argv){
 ag::AssetSource a(argv[1]);auto m=ag::read_map(a.read("data/maps/map1-1.map"));auto o=ag::decode_object_scene(m);ag::LevelSession s(a,m,o,"data/maps/map1-1.map");
 unsigned mode=argc>2?std::atoi(argv[2]):0;
 unsigned stage=0;
 unsigned deathstage=0;
 std::ofstream inputs;if(argc>3)inputs.open(argv[3]);
 if(mode==4){for(auto& seg:s.hero().collision_world().segments())std::cout<<seg.source_index<<' '<<seg.a.x<<' '<<seg.a.y<<' '<<seg.b.x<<' '<<seg.b.y<<' '<<unsigned(seg.flags)<<'\n';return 0;}
 for(unsigned t=0;t<20000;++t){ag::HeroInput i;i.direction=1;
 if(mode==1)i.jump=t%100<45||t%100>=50;
 if(mode==2)i.jump=t%100!=49;
 if(mode==3)i.jump=true;
 if(mode>=5)i.jump=t%100!=mode-5;
 if(mode>=50)i.jump=s.hero().state().position.x<-(static_cast<float>(mode)-45)*500&&(t%100<45||t%100>=50);
 if(mode==60||mode==61){const auto& h=s.hero().state();i.jump=t%100<45||t%100>=50;
 if(stage==0&&h.position.x>-1440)stage=1;
 if(stage==1){i.direction=h.position.x<-1300?1:0;i.jump=false;if(h.position.y>=-278)stage=2;}
 if(stage==2){i.direction=h.position.x>-1380?-1:0;i.jump=false;if(h.position.y>=-150)stage=3;}
 if(stage==3){i.jump=false;if(h.position.x>0)stage=4;}
 if(stage==4&&h.position.x>4000){i.jump=false;i.vertical=1;if(h.position.x>4900)stage=5;}
 if(stage==5){i.jump=true;i.vertical=-1;}
 }
 if(mode==61&&t>=3700&&deathstage==0){i={};i.vertical=1;if(s.state().phase==ag::SessionPhase::AwaitingRetry){deathstage=1;stage=4;}}
 if(s.state().phase==ag::SessionPhase::AwaitingRetry)s.request_retry();
 if(inputs)inputs<<t<<'\t'<<i.direction<<'\t'<<i.jump<<'\t'<<i.vertical<<'\n';
 s.tick(i);auto& h=s.hero().state();
 if(t%100==0||!s.checkpoint_events().empty()||!s.lifecycle_events().empty()||!s.completion_events().empty())std::cout<<t<<' '<<h.position.x<<' '<<h.position.y<<' '<<h.velocity.x<<' '<<h.velocity.y<<' '<<h.grounded<<' '<<h.swimming<<' '<<s.state().health<<' '<<s.state().lives<<' '<<static_cast<int>(s.state().phase)<<' '<<(s.state().checkpoint?std::to_string(*s.state().checkpoint):"none")<<'\n';
 if(s.state().phase==ag::SessionPhase::Completed||s.state().phase==ag::SessionPhase::GameOver)break;
 }
}
