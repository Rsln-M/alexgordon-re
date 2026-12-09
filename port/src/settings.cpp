#include "alexgordon/settings.hpp"
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <fcntl.h>
#include <unistd.h>
#include <cerrno>

namespace ag {
std::vector<std::uint8_t> encode_settings(const Settings& s) {
    if(s.music>100||s.effects>100)throw std::runtime_error("Invalid settings volume");
    if(s.language!=Language::Russian&&s.language!=Language::English)throw std::runtime_error("Invalid settings language");
    if(s.language==Language::Russian) {
        return {'A','G','C','F',1,static_cast<std::uint8_t>(s.fullscreen),
            static_cast<std::uint8_t>(s.music),static_cast<std::uint8_t>(s.effects)};
    }
    return {'A','G','C','F',2,static_cast<std::uint8_t>(s.fullscreen),
        static_cast<std::uint8_t>(s.music),static_cast<std::uint8_t>(s.effects),
        static_cast<std::uint8_t>(s.language)};
}
Settings decode_settings(const std::vector<std::uint8_t>& b) {
    const std::vector<std::uint8_t> magic{'A','G','C','F'};
    if((b.size()!=8&&b.size()!=9)||!std::equal(magic.begin(),magic.end(),b.begin())||b[5]>1||b[6]>100||b[7]>100)
        throw std::runtime_error("Invalid or unsupported settings");
    if(b.size()==8) {
        if(b[4]!=1)throw std::runtime_error("Invalid or unsupported settings");
        return {b[5]!=0,b[6],b[7],Language::Russian};
    }
    if(b[4]!=2||b[8]>1)throw std::runtime_error("Invalid or unsupported settings");
    return {b[5]!=0,b[6],b[7],static_cast<Language>(b[8])};
}
SettingsStore::SettingsStore(std::filesystem::path directory,std::filesystem::path root)
    :directory_(std::filesystem::absolute(directory).lexically_normal()),root_(std::filesystem::absolute(root).lexically_normal()){validate_paths();}
std::filesystem::path SettingsStore::path() const{return directory_/"settings.agc";}
void SettingsStore::validate_paths() const {
    auto i=directory_.begin();
    for(const auto& part:root_) {
        if(i==directory_.end()||*i!=part)throw std::runtime_error("Settings directory must be inside workspace port/saves");
        ++i;
    }
    std::filesystem::path prefix;
    for(const auto& part:directory_){prefix/=part;if(std::filesystem::is_symlink(std::filesystem::symlink_status(prefix)))throw std::runtime_error("Symlink settings directory");}
    for(const auto& p:{path(),directory_/"settings.agc.tmp"})if(std::filesystem::is_symlink(std::filesystem::symlink_status(p)))throw std::runtime_error("Symlink settings file");
}
Settings SettingsStore::load() const {
    validate_paths();if(!std::filesystem::exists(path()))return {};
    if(!std::filesystem::is_regular_file(path()))throw std::runtime_error("Invalid settings file size/type");
    const auto sz=std::filesystem::file_size(path());
    if(sz!=8&&sz!=9)throw std::runtime_error("Invalid settings file size/type");
    std::ifstream f(path(),std::ios::binary);std::vector<std::uint8_t> bytes(static_cast<std::size_t>(sz));
    if(!f.read(reinterpret_cast<char*>(bytes.data()),static_cast<std::streamsize>(sz))||f.peek()!=std::char_traits<char>::eof())throw std::runtime_error("Cannot read settings");
    return decode_settings(bytes);
}
void SettingsStore::write(const Settings& s) const {
    const auto bytes=encode_settings(s);validate_paths();std::filesystem::create_directories(directory_);validate_paths();
    const auto tmp=directory_/"settings.agc.tmp";
    int fd=::open(tmp.c_str(),O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW,0600);
    if(fd<0)throw std::runtime_error("Cannot create settings temporary file");
    bool opened=true;
    try {
        std::size_t offset=0;
        while(offset<bytes.size()) {
            const auto n=::write(fd,bytes.data()+offset,bytes.size()-offset);
            if(n<0&&errno==EINTR)continue;
            if(n<=0)throw std::runtime_error("Cannot write settings");
            offset+=static_cast<std::size_t>(n);
        }
        if(::fsync(fd)!=0)throw std::runtime_error("Cannot flush settings");
        const auto result=::close(fd);opened=false;if(result!=0)throw std::runtime_error("Cannot close settings");
        std::filesystem::rename(tmp,path());
    } catch(...) {if(opened)::close(fd);std::error_code ignored;std::filesystem::remove(tmp,ignored);throw;}
}
}
