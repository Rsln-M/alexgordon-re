#include "alexgordon/resources.hpp"
#include <stdexcept>

namespace ag {
namespace {
bool whitespace(char c) {return c==' '||c=='\t'||c=='\r'||c=='\n';}
std::string compact(std::string s) {
    std::string out;for(char c:s)if(!whitespace(c))out+=c;return out;
}
std::string trim(std::string s) {
    auto a=s.find_first_not_of(" \t\r\n");
    if(a==std::string::npos)return {};
    return s.substr(a,s.find_last_not_of(" \t\r\n")-a+1);
}
}
// Saved report phase3_formats §3.1: 0x48fe80 / 0x48ff20 / 0x48ffd0.
// Confidence: medium for documented matching; no fresh binary verification.
// Consumer matching outside the documented grammar remains provisional.
IniFile read_ini(const std::vector<std::uint8_t>& b,const std::string& name,const ReaderLimits& limits) {
    if(b.size()>limits.bytes)throw std::runtime_error(name+": INI byte limit exceeded");
    IniFile out;std::string section;std::size_t p=0,line=0;
    while(p<b.size()) {
        if(out.entries.size()>=limits.properties)throw std::runtime_error(name+": INI line budget exceeded");
        IniEntry e;e.line=++line;
        auto start=p;while(p<b.size()&&b[p]!='\n'&&b[p]!='\r')++p;
        e.raw=std::string(b.begin()+start,b.begin()+p);
        if(e.raw.find('\0')!=std::string::npos)throw std::runtime_error(name+": INI NUL at line "+std::to_string(line));
        if(p<b.size()&&b[p]=='\r')++p;
        if(p<b.size()&&b[p]=='\n')++p;
        auto bracket=e.raw.find('[');
        if(bracket!=std::string::npos) {
            auto end=e.raw.find(']',bracket+1);
            if(end==std::string::npos)throw std::runtime_error(name+": INI unterminated section at line "+std::to_string(line));
            section=compact(e.raw.substr(bracket+1,end-bracket-1));e.is_section=true;
        } else {
            auto eq=e.raw.find('=');
            if(eq!=std::string::npos) {
                e.key=compact(e.raw.substr(0,eq));e.value=trim(e.raw.substr(eq+1));e.is_value=true;
            }
        }
        e.section=section;out.entries.push_back(std::move(e));
    }
    return out;
}
std::optional<ResourceText> IniFile::get(const std::string& section,const std::string& key) const {
    bool active=false;
    for(const auto& e:entries) {
        if(e.is_section) {
            if(active)return std::nullopt; // First matching section only.
            active=e.section==section;
        } else if(active&&e.is_value&&e.key==key)return cp1251(e.value);
    }
    return std::nullopt;
}
std::optional<std::int32_t> IniFile::integer(const std::string& section,const std::string& key) const {
    auto value=get(section,key);
    if(!value)return std::nullopt;
    return decimal_prefix(value->bytes);
}
} // namespace ag
