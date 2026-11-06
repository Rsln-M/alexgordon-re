#include "alexgordon/settings.hpp"
#include "alexgordon/player_flow.hpp"
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <unistd.h>
#include <sys/wait.h>
namespace {
unsigned checks=0;
void check(bool ok,const char* why){++checks;if(!ok)throw std::runtime_error(why);}
template<class F> void rejects(F f,const char* why){bool bad=false;try{f();}catch(const std::exception&){bad=true;}check(bad,why);}
struct Directory {
    std::filesystem::path p=std::filesystem::path(AG_SAVE_ROOT)/("settings-test-"+std::to_string(::getpid()));
    Directory(){if(!std::filesystem::create_directories(p))throw std::runtime_error("Test directory exists");}
    ~Directory(){std::error_code ec;std::filesystem::remove_all(p,ec);}
};
void flow_tests() {
    using A=ag::FlowAction;using E=ag::FlowEffect;using S=ag::FlowScreen;
    ag::PlayerFlow f;
    f.set_settings({false,50,80});
    f.dispatch(A::Settings);check(f.screen()==S::Settings,"main opens settings");
    check(f.ticks(1000000000,true)==0&&!f.allow_input(true),"settings freezes gameplay");
    check(f.dispatch(A::Fullscreen)==E::PreviewSettings&&f.draft_settings().fullscreen,"toggle fullscreen draft");
    f.navigate(1);check(f.adjust(-1)==E::PreviewSettings&&f.draft_settings().music==40,"left reduces selected music");
    check(f.settings().music==50,"preview does not commit");
    for(unsigned i=0;i<20;++i)f.adjust(-1);
    check(f.draft_settings().music==0,"volume clamps to mute");
    for(unsigned i=0;i<20;++i)f.adjust(1);
    check(f.draft_settings().music==100,"volume clamps to maximum");
    f.navigate(1);const auto button=f.buttons().at(2);
    check(f.click({button.x+1,button.y+1,true})==E::PreviewSettings&&f.draft_settings().effects==70,"left half click reduces effects");
    check(f.click({button.x+button.w-1,button.y+1,true})==E::PreviewSettings&&f.draft_settings().effects==80,"right half click increases effects");
    check(f.escape()==E::CancelSettings&&f.screen()==S::Main,"escape cancels to main");
    check(f.settings()==ag::Settings{false,50,80}&&f.draft_settings()==f.settings(),"cancel restores preview");
    f.dispatch(A::Start);f.dispatch(A::Pause);f.dispatch(A::Settings);
    f.dispatch(A::MusicVolume);f.dispatch(A::EffectsVolume);
    check(f.dispatch(A::ApplySettings)==E::ApplySettings&&f.screen()==S::Settings,"apply waits for host success");
    f.notify("failure");check(f.settings().music==50,"failed host apply leaves committed settings unchanged");
    f.settings_applied();check(f.screen()==S::Paused&&f.settings().music==60&&f.settings().effects==90,"successful apply returns paused");
    f.dispatch(A::Resume);check(f.playing()&&!f.allow_input(true)&&f.ticks(1000000000,true)==0,"settings return requires fresh gameplay release");
    f.dispatch(A::Pause);f.dispatch(A::Settings);f.focus_lost();
    check(f.screen()==S::Settings,"focus loss keeps settings open");
    f.dispatch(A::Fullscreen);check(f.dispatch(A::Quit)==E::CancelSettings&&f.screen()==S::Paused,"window close cancels settings first");
}
void run(const char* exe) {
    flow_tests();
    for(bool fullscreen:{false,true})for(unsigned m:{0u,1u,50u,99u,100u})for(unsigned e:{0u,1u,50u,99u,100u}) {
        ag::Settings s{fullscreen,m,e};check(ag::decode_settings(ag::encode_settings(s))==s,"codec preserves values");
    }
    const auto b=ag::encode_settings({});
    for(std::size_t n=0;n<b.size();++n)rejects([&]{ag::decode_settings({b.begin(),b.begin()+n});},"truncation rejected");
    for(unsigned n=0;n<5;++n){auto bad=b;bad[n]^=1;rejects([&]{ag::decode_settings(bad);},"header/version rejected");}
    auto bad=b;bad.push_back(0);rejects([&]{ag::decode_settings(bad);},"extra bytes rejected");
    for(unsigned n=5;n<8;++n){bad=b;bad[n]=255;rejects([&]{ag::decode_settings(bad);},"out of range rejected");}
    rejects([]{ag::encode_settings({false,101,0});},"bad music rejected");
    rejects([]{ag::encode_settings({false,0,101});},"bad effects rejected");
    Directory dir;ag::SettingsStore store(dir.p,AG_SAVE_ROOT);
    check(store.load()==ag::Settings{},"missing settings defaults");
    const ag::Settings saved{true,30,70};store.write(saved);
    check(ag::SettingsStore(dir.p,AG_SAVE_ROOT).load()==saved,"store reopen preserves settings");
    const auto child=::fork();if(child<0)throw std::runtime_error("fork failed");
    if(child==0){::execl(exe,exe,"--reload",dir.p.c_str(),static_cast<char*>(nullptr));::_exit(127);}
    int status=0;check(::waitpid(child,&status,0)==child&&WIFEXITED(status)&&WEXITSTATUS(status)==0,"separate process sees settings");
    std::ofstream(dir.p/"settings.agc.tmp")<<"stale";
    rejects([&]{store.write({});},"stale temp blocks replacement");
    check(store.load()==saved,"failed write preserves previous settings");
    check(std::filesystem::file_size(dir.p/"settings.agc.tmp")==5,"foreign temp retained");
    std::filesystem::remove(dir.p/"settings.agc.tmp");
    rejects([&]{store.write({false,200,0});},"invalid write rejected");
    check(store.load()==saved,"invalid write preserves previous settings");
    rejects([&]{ag::SettingsStore outside(std::filesystem::path(AG_SAVE_ROOT)/"../outside",AG_SAVE_ROOT);},"outside root rejected");
    std::filesystem::create_directory_symlink(dir.p,dir.p/"link");
    rejects([&]{ag::SettingsStore link(dir.p/"link",AG_SAVE_ROOT);},"symlink directory rejected");
    std::filesystem::remove(store.path());std::filesystem::create_symlink(dir.p/"missing",store.path());
    rejects([&]{store.load();},"symlink file rejected");
    std::filesystem::remove(store.path());std::ofstream(store.path())<<"bad";
    rejects([&]{store.load();},"malformed file reported to caller");
    store.write({});check(store.load()==ag::Settings{},"successful write replaces corrupt file");
    std::filesystem::remove(store.path());std::filesystem::create_directory(store.path());
    rejects([&]{store.write({});},"rename failure reported");
    check(!std::filesystem::exists(dir.p/"settings.agc.tmp"),"owned temporary cleaned after failure");
}
}
int main(int argc,char** argv){try {
    if(argc==3&&std::string(argv[1])=="--reload")return ag::SettingsStore(argv[2],AG_SAVE_ROOT).load()==ag::Settings{true,30,70}?0:1;
    run(argv[0]);std::cout<<"settings PASS "<<checks<<" checks\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
