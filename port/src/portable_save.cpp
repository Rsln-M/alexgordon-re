#include "alexgordon/portable_save.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <fcntl.h>
#include <unistd.h>
#include <cerrno>

namespace ag {
namespace {
constexpr std::size_t limit=65536;
void u32(std::vector<std::uint8_t>& b,std::uint32_t v){for(unsigned n=0;n<4;++n)b.push_back(static_cast<std::uint8_t>(v>>(8*n)));}
void u64(std::vector<std::uint8_t>& b,std::uint64_t v){u32(b,static_cast<std::uint32_t>(v));u32(b,static_cast<std::uint32_t>(v>>32));}
struct Reader {
    const std::vector<std::uint8_t>& b;std::size_t pos=0;
    std::uint32_t word(){if(pos>b.size()||b.size()-pos<4)throw std::runtime_error("Truncated portable save");std::uint32_t v=0;for(unsigned n=0;n<4;++n)v|=std::uint32_t(b[pos++])<<(8*n);return v;}
    std::uint64_t wide(){const auto lo=word();return lo|(std::uint64_t(word())<<32);}
    std::string str(std::size_t max_len) {
        const auto len=word();
        if(len==0||len>max_len||len>b.size()-pos)throw std::runtime_error("Portable save string exceeds bounds");
        std::string out(reinterpret_cast<const char*>(b.data()+pos),len);
        pos+=len;
        return out;
    }
};
bool valid_level_id(const std::string& id) {
    if(id.empty()||id.size()>16)return false;
    const auto dash=id.find('-');
    if(dash==std::string::npos||dash==0||dash+1>=id.size())return false;
    for(std::size_t i=0;i<id.size();++i) {
        if(i==dash)continue;
        if(id[i]<'0'||id[i]>'9')return false;
    }
    return true;
}
void validate(const PortableSave& s) {
    if(!std::isfinite(s.health)||s.health<=0||s.health>5||!s.lives)throw std::runtime_error("Invalid save health/lives");
    for(const auto* list:{&s.pickups,&s.checkpoints,&s.turtles,&s.secrets}) {
        if(list->size()>4096||!std::is_sorted(list->begin(),list->end())||std::adjacent_find(list->begin(),list->end())!=list->end())
            throw std::runtime_error("Invalid save identity list");
    }
    if(s.checkpoint!=UINT32_MAX&&!std::binary_search(s.checkpoints.begin(),s.checkpoints.end(),s.checkpoint))
        throw std::runtime_error("Save checkpoint was not activated");
    if(s.map_path.empty()||s.map_path.size()>256||s.map_path.find("..")!=std::string::npos||s.map_path.find('\\')!=std::string::npos||
       s.map_path.rfind("data/maps/",0)!=0||s.map_path.size()<14||s.map_path.compare(s.map_path.size()-4,4,".map")!=0)
        throw std::runtime_error("Invalid save map path");
    if(s.completed_levels.size()>64||!std::is_sorted(s.completed_levels.begin(),s.completed_levels.end())||
       std::adjacent_find(s.completed_levels.begin(),s.completed_levels.end())!=s.completed_levels.end())
        throw std::runtime_error("Invalid save completed levels");
    for(const auto& id:s.completed_levels)if(!valid_level_id(id))throw std::runtime_error("Invalid save completed level id");
    for(const auto tier:s.shop_tiers)if(tier>5)throw std::runtime_error("Invalid save shop tier");
}
bool beneath(const std::filesystem::path& p,const std::filesystem::path& root) {
    auto i=p.begin();for(auto r=root.begin();r!=root.end();++r,++i)if(i==p.end()||*i!=*r)return false;return true;
}
}
std::uint64_t save_fingerprint(const std::vector<std::uint8_t>& b) {
    std::uint64_t h=14695981039346656037ULL;for(auto c:b){h^=c;h*=1099511628211ULL;}return h;
}
std::vector<std::uint8_t> encode_save(const PortableSave& s) {
    static_assert(sizeof(float)==4&&std::numeric_limits<float>::is_iec559,"Save format requires IEEE754 float32");
    validate(s);std::vector<std::uint8_t> payload;
    for(auto v:{s.score,s.collected,s.stars,s.star_bits,s.lives})u32(payload,v);
    std::uint32_t health;std::memcpy(&health,&s.health,4);u32(payload,health);u32(payload,s.checkpoint);
    for(const auto* list:{&s.pickups,&s.checkpoints,&s.turtles,&s.secrets}){u32(payload,static_cast<std::uint32_t>(list->size()));for(auto id:*list)u32(payload,id);}
    const bool v3=s.shop_coins!=0||std::any_of(s.shop_tiers.begin(),s.shop_tiers.end(),[](std::uint8_t t){return t!=0;});
    const bool v2=v3||s.map_path!="data/maps/map1-1.map"||s.total_stars!=0||!s.completed_levels.empty();
    if(v2) {
        u32(payload,static_cast<std::uint32_t>(s.map_path.size()));
        payload.insert(payload.end(),s.map_path.begin(),s.map_path.end());
        u32(payload,s.total_stars);
        u32(payload,static_cast<std::uint32_t>(s.completed_levels.size()));
        for(const auto& id:s.completed_levels) {
            u32(payload,static_cast<std::uint32_t>(id.size()));
            payload.insert(payload.end(),id.begin(),id.end());
        }
    }
    if(v3) {
        u32(payload,s.shop_coins);
        for(const auto tier:s.shop_tiers)payload.push_back(tier);
    }
    const std::uint32_t version=v3?3U:v2?2U:1U;
    std::vector<std::uint8_t> out{'A','G','S','A','V','E','0','1'};u32(out,version);u64(out,s.content);u32(out,static_cast<std::uint32_t>(payload.size()));
    out.insert(out.end(),payload.begin(),payload.end());u64(out,save_fingerprint(payload));
    if(out.size()>limit)throw std::runtime_error("Portable save exceeds byte limit");
    return out;
}
PortableSave decode_save(const std::vector<std::uint8_t>& bytes) {
    const std::vector<std::uint8_t> magic{'A','G','S','A','V','E','0','1'};
    if(bytes.size()<32||bytes.size()>limit||!std::equal(magic.begin(),magic.end(),bytes.begin()))throw std::runtime_error("Invalid portable save header/size");
    Reader r{bytes,8};const auto version=r.word();if(version!=1&&version!=2&&version!=3)throw std::runtime_error("Unsupported portable save version");
    PortableSave s;s.content=r.wide();const auto size=r.word();
    if(size!=bytes.size()-32)throw std::runtime_error("Portable save length mismatch");
    const std::vector<std::uint8_t> payload(bytes.begin()+24,bytes.end()-8);Reader p{payload};
    r.pos=bytes.size()-8;if(r.wide()!=save_fingerprint(payload))throw std::runtime_error("Portable save checksum mismatch");
    s.score=p.word();s.collected=p.word();s.stars=p.word();s.star_bits=p.word();s.lives=p.word();
    const auto health=p.word();std::memcpy(&s.health,&health,4);s.checkpoint=p.word();
    for(auto* list:{&s.pickups,&s.checkpoints,&s.turtles,&s.secrets}) {
        const auto n=p.word();if(n>4096||n>(payload.size()-p.pos)/4)throw std::runtime_error("Portable save list exceeds bounds");
        for(std::uint32_t i=0;i<n;++i)list->push_back(p.word());
    }
    if(version>=2) {
        s.map_path=p.str(256);
        s.total_stars=p.word();
        const auto n=p.word();if(n>64||n>(payload.size()-p.pos)/4)throw std::runtime_error("Portable save completed levels exceed bounds");
        for(std::uint32_t i=0;i<n;++i)s.completed_levels.push_back(p.str(16));
    }
    if(version==3) {
        s.shop_coins=p.word();
        if(payload.size()-p.pos<4)throw std::runtime_error("Truncated portable save shop tiers");
        for(unsigned i=0;i<4;++i)s.shop_tiers[i]=payload[p.pos++];
    }
    if(p.pos!=payload.size())throw std::runtime_error("Portable save trailing payload");
    validate(s);return s;
}
SaveStore::SaveStore(std::filesystem::path directory,std::filesystem::path root)
    :directory_(std::filesystem::absolute(directory).lexically_normal()),root_(std::filesystem::absolute(root).lexically_normal()){validate_paths();}
std::filesystem::path SaveStore::path() const{return directory_/"continue.ags";}
void SaveStore::validate_paths() const {
    if(!beneath(directory_,root_))throw std::runtime_error("Save directory must be inside workspace port/saves");
    // Walk from the filesystem root: even an in-root symlink is rejected.
    std::filesystem::path prefix;
    for(const auto& part:directory_) {prefix/=part;if(std::filesystem::is_symlink(std::filesystem::symlink_status(prefix)))throw std::runtime_error("Symlink in save directory");}
    for(const auto& p:{path(),directory_/"continue.ags.tmp"})if(std::filesystem::is_symlink(std::filesystem::symlink_status(p)))throw std::runtime_error("Symlink save file");
}
bool SaveStore::exists() const {validate_paths();return std::filesystem::exists(path());}
PortableSave SaveStore::load() const {
    validate_paths();if(!std::filesystem::is_regular_file(path()))throw std::runtime_error("Portable save is not a regular file");
    const auto size=std::filesystem::file_size(path());if(size>limit)throw std::runtime_error("Portable save exceeds byte limit");
    std::ifstream f(path(),std::ios::binary);if(!f)throw std::runtime_error("Cannot open portable save");
    std::vector<std::uint8_t> bytes(static_cast<std::size_t>(size));
    if(!f.read(reinterpret_cast<char*>(bytes.data()),static_cast<std::streamsize>(size))||f.peek()!=std::char_traits<char>::eof())throw std::runtime_error("Cannot read portable save");
    return decode_save(bytes);
}
void SaveStore::write(const PortableSave& s) const {
    const auto bytes=encode_save(s);validate_paths();std::filesystem::create_directories(directory_);validate_paths();
    const auto tmp=directory_/"continue.ags.tmp";
    int fd=::open(tmp.c_str(),O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW,0600);
    if(fd<0)throw std::runtime_error("Cannot create portable save temporary file");
    bool open=true;
    try {
        std::size_t offset=0;while(offset<bytes.size()) {
            const auto n=::write(fd,bytes.data()+offset,bytes.size()-offset);
            if(n<0&&errno==EINTR)continue;
            if(n<=0)throw std::runtime_error("Cannot write portable save");
            offset+=static_cast<std::size_t>(n);
        }
        if(::fsync(fd)!=0)throw std::runtime_error("Cannot flush portable save");
        const int result=::close(fd);open=false;if(result!=0)throw std::runtime_error("Cannot close portable save");
        std::filesystem::rename(tmp,path());
    } catch(...) {if(open)::close(fd);std::error_code ignored;std::filesystem::remove(tmp,ignored);throw;}
}
}
