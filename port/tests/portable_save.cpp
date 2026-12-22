#include "alexgordon/portable_save.hpp"
#include "alexgordon/player_flow.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <unistd.h>
#include <sys/wait.h>

namespace {
unsigned checks=0;
void check(bool v,const char* why){++checks;if(!v)throw std::runtime_error(why);}
template<class F> void rejects(F f,const char* why){bool failed=false;try{f();}catch(const std::exception&){failed=true;}check(failed,why);}
void codec() {
    ag::PortableSave s;s.content=0xfedcba9876543210ULL;s.score=1234;s.collected=9;s.stars=2;s.star_bits=9;s.lives=7;s.health=2.5f;
    s.pickups={1,2,19};s.checkpoints={20,30};s.checkpoint=30;s.turtles={40};s.secrets={50};
    const auto bytes=ag::encode_save(s);const auto decoded=ag::decode_save(bytes);
    check(ag::encode_save(decoded)==bytes,"canonical exact field roundtrip");
    check(bytes[8]==1&&bytes[12]==0x10&&bytes[19]==0xfe,"fixed little-endian header");
    for(std::size_t i=0;i<bytes.size();++i)rejects([&]{ag::decode_save({bytes.begin(),bytes.begin()+i});},"every truncation rejected");
    for(std::size_t i=24;i<bytes.size();++i){auto corrupt=bytes;corrupt[i]^=1;rejects([&]{ag::decode_save(corrupt);},"every payload/checksum byte corruption rejected");}
    for(std::size_t i=0;i<12;++i){auto bad=bytes;bad[i]^=1;rejects([&]{ag::decode_save(bad);},"magic/version corruption rejected");}
    auto bad=bytes;bad.push_back(0);rejects([&]{ag::decode_save(bad);},"trailing file bytes rejected");
    bad=bytes;bad[20]=0xff;rejects([&]{ag::decode_save(bad);},"declared size mismatch rejected");
    rejects([&]{ag::decode_save(std::vector<std::uint8_t>(65537));},"oversize rejected");
    for(auto health:{0.f,-1.f,5.001f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}) {
        auto wrong=s;wrong.health=health;rejects([&]{ag::encode_save(wrong);},"invalid health rejected");
    }
    auto wrong=s;wrong.lives=0;rejects([&]{ag::encode_save(wrong);},"zero lives rejected");
    wrong=s;wrong.pickups={2,1};rejects([&]{ag::encode_save(wrong);},"unordered IDs rejected");
    wrong=s;wrong.pickups={1,1};rejects([&]{ag::encode_save(wrong);},"duplicate IDs rejected");
    wrong=s;wrong.pickups.resize(4097);rejects([&]{ag::encode_save(wrong);},"oversize list rejected");
    wrong=s;wrong.checkpoint=31;rejects([&]{ag::encode_save(wrong);},"unactivated checkpoint rejected");
    // Recompute checksum to exercise malformed inner framing independently.
    auto malformed=bytes;for(unsigned i=0;i<4;++i)malformed[52+i]=0xff;
    auto h=ag::save_fingerprint({malformed.begin()+24,malformed.end()-8});
    for(unsigned i=0;i<8;++i)malformed[malformed.size()-8+i]=static_cast<std::uint8_t>(h>>(i*8));
    rejects([&]{ag::decode_save(malformed);},"unchecked list count cannot overallocate");
    malformed=bytes;malformed.insert(malformed.end()-8,0);malformed[20]++;
    h=ag::save_fingerprint({malformed.begin()+24,malformed.end()-8});
    for(unsigned i=0;i<8;++i)malformed[malformed.size()-8+i]=static_cast<std::uint8_t>(h>>(i*8));
    rejects([&]{ag::decode_save(malformed);},"trailing payload rejected even with checksum");
    ag::PortableSave v2=s;v2.map_path="data/maps/map1-2.map";v2.total_stars=5;v2.completed_levels={"1-1"};
    const auto v2_bytes=ag::encode_save(v2);check(v2_bytes[8]==2,"v2 version byte emitted for multi-level/progression save");
    const auto v2_dec=ag::decode_save(v2_bytes);
    check(v2_dec.map_path=="data/maps/map1-2.map"&&v2_dec.total_stars==5&&v2_dec.completed_levels==std::vector<std::string>{"1-1"},"v2 roundtrip");
    for(std::size_t i=0;i<v2_bytes.size();++i)rejects([&]{ag::decode_save({v2_bytes.begin(),v2_bytes.begin()+i});},"v2 truncation rejected");
    for(std::size_t i=24;i<v2_bytes.size();++i){auto c=v2_bytes;c[i]^=1;rejects([&]{ag::decode_save(c);},"v2 byte corruption rejected");}
    auto bad_v2=v2;bad_v2.map_path="data/maps/../map1-2.map";rejects([&]{ag::encode_save(bad_v2);},"traversal map_path rejected");
    bad_v2=v2;bad_v2.completed_levels={"1-2","1-1"};rejects([&]{ag::encode_save(bad_v2);},"unsorted completed_levels rejected");
    bad_v2=v2;bad_v2.completed_levels={"1-1","1-1"};rejects([&]{ag::encode_save(bad_v2);},"duplicate completed_levels rejected");
}
struct Directory {
    std::filesystem::path p=std::filesystem::path(AG_SAVE_ROOT)/("test-"+std::to_string(::getpid()));
    Directory(){if(!std::filesystem::create_directories(p))throw std::runtime_error("Test directory already exists");}
    ~Directory(){std::error_code ignored;std::filesystem::remove_all(p,ignored);}
};
void storage(const Directory& d) {
    ag::SaveStore store(d.p,AG_SAVE_ROOT);check(!store.exists(),"missing slot is normal");
    rejects([&]{store.load();},"missing save load rejected");
    ag::PortableSave s;s.score=42;store.write(s);check(store.load().score==42,"write then reload");
    {ag::SaveStore reopened(d.p,AG_SAVE_ROOT);check(reopened.load().score==42,"new store sees persisted file");}
    s.score=99;store.write(s);check(store.load().score==99,"atomic replacement of existing slot");
    std::ofstream(d.p/"continue.ags.tmp")<<"interrupted";
    s.score=100;rejects([&]{store.write(s);},"existing temporary file blocks write");
    check(store.load().score==99,"failed temp creation preserves old slot");
    check(std::filesystem::file_size(d.p/"continue.ags.tmp")==11,"foreign/stale temp is never removed");
    std::filesystem::remove(d.p/"continue.ags.tmp");
    auto invalid=s;invalid.health=0;rejects([&]{store.write(invalid);},"invalid state cannot replace save");check(store.load().score==99,"validation failure preserves old slot");
    std::filesystem::create_directory(d.p/"rename-failure");ag::SaveStore bad(d.p/"rename-failure",AG_SAVE_ROOT);
    std::filesystem::create_directory(bad.path());rejects([&]{bad.write(s);},"rename failure reported");
    check(!std::filesystem::exists(d.p/"rename-failure/continue.ags.tmp"),"owned temp removed on failed rename");
    rejects([&]{ag::SaveStore outside(std::filesystem::path(AG_SAVE_ROOT)/"../outside",AG_SAVE_ROOT);},"directory escape rejected");
    std::filesystem::create_directory_symlink(d.p,d.p/"link");
    rejects([&]{ag::SaveStore linked(d.p/"link",AG_SAVE_ROOT);},"directory symlink rejected");
    std::filesystem::create_directory(d.p/"file-link");
    std::filesystem::create_symlink(store.path(),d.p/"file-link/continue.ags");
    rejects([&]{ag::SaveStore linked(d.p/"file-link",AG_SAVE_ROOT);},"file symlink rejected");
    std::filesystem::create_directory(d.p/"temp-link");
    ag::SaveStore temp(d.p/"temp-link",AG_SAVE_ROOT);
    std::filesystem::create_symlink(store.path(),d.p/"temp-link/continue.ags.tmp");
    rejects([&]{temp.write(s);},"temp symlink rejected even after construction");
    check(store.load().score==99,"symlink target stays untouched");
    std::ofstream(store.path(),std::ios::binary|std::ios::trunc)<<"broken";
    rejects([&]{store.load();},"corrupt disk save rejected");
}
void flow() {
    using A=ag::FlowAction;using E=ag::FlowEffect;
    ag::PlayerFlow f;
    check(f.dispatch(A::Continue)==E::None,"continue hidden without valid save");
    f.set_continue(true);check(f.buttons().front().action==A::Continue,"valid save exposes continue first");
    check(f.activate()==E::Load&&!f.playing(),"load effect waits for host success");
    f.load_failed();check(!f.playing()&&f.buttons().front().action==A::Start,"load failure leaves usable main menu");
    f.set_continue(true);f.dispatch(A::Continue);f.loaded();check(f.playing(),"successful host load starts play");
    check(f.ticks(99999999,true)==0&&!f.allow_input(true),"loaded game drops time and held keys");
    f.dispatch(A::Pause);check(f.dispatch(A::Save)==E::Save&&!f.playing(),"save leaves game paused");
    f.notify("Сохранено");check(!f.notice().empty(),"visible save feedback");
    f.dispatch(A::Resume);check(f.notice().empty()&&!f.allow_input(true),"resume clears feedback and blocks held input");
    check(f.dispatch(A::Save)==E::None,"save unavailable during active gameplay");
}
void corpus(const char* root,const Directory& d,const char* executable) {
    ag::AssetSource assets(root);const std::string path="data/maps/map1-1.map";
    const auto map=ag::read_map(assets.read(path));const auto objects=ag::decode_object_scene(map);
    ag::LevelSession original(assets,map,objects,path);
    const auto fresh=original.save_progress();check(fresh.pickups.empty()&&fresh.checkpoint==UINT32_MAX,"fresh save has spawn continuation");
    for(unsigned n=0;n<1000;++n)original.tick(ag::demonstration_input(original.hero().state().tick));
    const auto progress=original.save_progress();check(!progress.pickups.empty(),"real trace collects pickups before save");
    ag::SaveStore store(d.p/"corpus",AG_SAVE_ROOT);store.write(progress);
    const auto child=::fork();
    if(child==0) {::execl(executable,executable,"--process-load",root,(d.p/"corpus").c_str(),static_cast<char*>(nullptr));::_exit(127);}
    if(child<0)throw std::runtime_error("Cannot fork save reload process");
    int status=0;if(::waitpid(child,&status,0)!=child)throw std::runtime_error("Cannot wait for save reload process");
    check(WIFEXITED(status)&&WEXITSTATUS(status)==0,"fresh executable process loads and restores persisted progress");
    ag::LevelSession resumed(assets,map,objects,path);resumed.restore_progress(store.load());
    check(ag::encode_save(resumed.save_progress())==ag::encode_save(progress),"fresh-session save reload retains all progress");
    check(resumed.hero().state().tick==0&&resumed.hero().state().velocity.x==0,"motion/clock reset on resume");
    check(resumed.hero().state().position.x==resumed.state().respawn_position.x&&resumed.hero().state().position.y==resumed.state().respawn_position.y,"resume uses original spawn without checkpoint");
    for(unsigned n=0;n<1000;++n)resumed.tick(ag::demonstration_input(resumed.hero().state().tick));
    check(resumed.state().score==progress.score&&resumed.events().empty(),"replaying same route cannot collect saved pickups twice");
    auto rich=progress;rich.health=2.5f;rich.lives=6;rich.stars=2;rich.star_bits=5;
    rich.checkpoint=static_cast<std::uint32_t>(original.checkpoints().back().original_index);
    rich.checkpoints={static_cast<std::uint32_t>(original.checkpoints().front().original_index),rich.checkpoint};
    rich.turtles={static_cast<std::uint32_t>(original.turtles().front().original_index)};
    for(const auto& secret:original.guidance().secrets())rich.secrets.push_back(static_cast<std::uint32_t>(secret.spawn.original_index));
    resumed.restore_progress(rich);const auto cp=original.checkpoints().back().position;
    check(resumed.hero().state().position.x==cp.x&&resumed.hero().state().position.y==cp.y,"checkpoint uses authored position");
    check(resumed.state().health==2.5f&&resumed.state().lives==6&&resumed.state().star_bits==5&&resumed.state().stars==2,"health/lives/stars persist");
    check(resumed.guidance().secret_count()==rich.secrets.size()&&resumed.guidance().secret_events().empty(),"secret ledger restored without new events");
    check(!resumed.turtles().front().enabled&&resumed.drops().empty(),"defeated turtle tombstone and discarded transient drops");
    check(ag::encode_save(resumed.save_progress())==ag::encode_save(rich),"checkpoint and all ledgers survive second save");
    for(unsigned n=0;n<100;++n)resumed.tick({});
    check(!resumed.turtles().front().enabled,"saved defeat cannot reactivate");
    auto baseline=resumed.trace_row();
    for(unsigned family=0;family<4;++family) {
        auto bad=rich;auto* ids=family==0?&bad.pickups:family==1?&bad.checkpoints:family==2?&bad.turtles:&bad.secrets;
        ids->push_back(0xfffffffeU);
        rejects([&]{resumed.restore_progress(bad);},"wrong family ID rejected");
        check(resumed.trace_row()==baseline,"invalid restore preserves running session");
    }
    auto incompatible=rich;incompatible.content^=1;rejects([&]{resumed.restore_progress(incompatible);},"content fingerprint mismatch rejected");
    check(resumed.trace_row()==baseline,"incompatible map does not mutate session");
    auto inconsistent=rich;inconsistent.collected=0;rejects([&]{resumed.restore_progress(inconsistent);},"inconsistent total rejected");
    resumed.damage({-100,{0,0},0,0,false});
    rejects([&]{resumed.save_progress();},"lethal damage cannot be saved before phase transition");
    for(unsigned n=0;n<300;++n)resumed.tick({});
    rejects([&]{resumed.save_progress();},"death/retry cannot be saved");
    resumed.restore_progress(rich);check(resumed.state().phase==ag::SessionPhase::Playing,"load replaces terminal session");
    // Equal restored states evolve identically at every supported render schedule.
    std::string reference;
    for(unsigned hz:{30,60,100,120,144}) {
        ag::LevelSession scheduled(assets,map,objects,path);scheduled.restore_progress(rich);ag::SimulationClock clock;
        std::uint64_t frame=0,previous=0;
        while(scheduled.hero().state().tick<150) {
            const auto now=++frame*1000000000ULL/hz;auto ticks=clock.advance(now-previous);previous=now;
            while(ticks--&&scheduled.hero().state().tick<150)scheduled.tick({});
        }
        const auto row=scheduled.trace_row()+scheduled.turtle_trace_row()+scheduled.combat_trace_row()+scheduled.guidance().trace_row();
        if(reference.empty())reference=row;else check(row==reference,"resume remains deterministic across render schedules");
    }
}
}
int main(int argc,char** argv) {
    try {
        if(argc==4&&std::string(argv[1])=="--process-load") {
            ag::AssetSource assets(argv[2]);const std::string path="data/maps/map1-1.map";
            const auto map=ag::read_map(assets.read(path));const auto objects=ag::decode_object_scene(map);
            ag::LevelSession session(assets,map,objects,path);ag::SaveStore store(argv[3],AG_SAVE_ROOT);
            const auto saved=store.load();session.restore_progress(saved);
            check(ag::encode_save(saved)==ag::encode_save(session.save_progress()),"process reload retains persisted data");
            std::cout<<"process reload PASS\n";return 0;
        }
        Directory d;codec();storage(d);flow();if(argc>1)corpus(argv[1],d,argv[0]);std::cout<<"portable save PASS "<<checks<<" checks\n";return 0;}
    catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
