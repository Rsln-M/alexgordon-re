#include "alexgordon/resources.hpp"
#include <algorithm>
#include <limits>
#include <cmath>
#include <locale>
#include <sstream>
#include <stdexcept>

// Saved phase3_formats §3.4 / 0x48d210: CP1251 resource input (high
// confidence from corpus). UTF-8 conversion/replacement is portable policy.
namespace ag {
ResourceText cp1251(std::string_view bytes) {
    static constexpr std::uint16_t high[128] = {
        0x0402, 0x0403, 0x201a, 0x0453, 0x201e, 0x2026, 0x2020, 0x2021,
        0x20ac, 0x2030, 0x0409, 0x2039, 0x040a, 0x040c, 0x040b, 0x040f,
        0x0452, 0x2018, 0x2019, 0x201c, 0x201d, 0x2022, 0x2013, 0x2014,
        0xfffd, 0x2122, 0x0459, 0x203a, 0x045a, 0x045c, 0x045b, 0x045f,
        0x00a0, 0x040e, 0x045e, 0x0408, 0x00a4, 0x0490, 0x00a6, 0x00a7,
        0x0401, 0x00a9, 0x0404, 0x00ab, 0x00ac, 0x00ad, 0x00ae, 0x0407,
        0x00b0, 0x00b1, 0x0406, 0x0456, 0x0491, 0x00b5, 0x00b6, 0x00b7,
        0x0451, 0x2116, 0x0454, 0x00bb, 0x0458, 0x0405, 0x0455, 0x0457,
        0x0410, 0x0411, 0x0412, 0x0413, 0x0414, 0x0415, 0x0416, 0x0417,
        0x0418, 0x0419, 0x041a, 0x041b, 0x041c, 0x041d, 0x041e, 0x041f,
        0x0420, 0x0421, 0x0422, 0x0423, 0x0424, 0x0425, 0x0426, 0x0427,
        0x0428, 0x0429, 0x042a, 0x042b, 0x042c, 0x042d, 0x042e, 0x042f,
        0x0430, 0x0431, 0x0432, 0x0433, 0x0434, 0x0435, 0x0436, 0x0437,
        0x0438, 0x0439, 0x043a, 0x043b, 0x043c, 0x043d, 0x043e, 0x043f,
        0x0440, 0x0441, 0x0442, 0x0443, 0x0444, 0x0445, 0x0446, 0x0447,
        0x0448, 0x0449, 0x044a, 0x044b, 0x044c, 0x044d, 0x044e, 0x044f
    };
    ResourceText out; out.bytes = std::string(bytes);
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        auto byte = static_cast<unsigned char>(bytes[i]);
        std::uint32_t c = byte < 128 ? byte : high[byte - 128];
        if (c == 0xfffd) out.undefined_bytes.push_back(i);
        if (c < 0x80) out.utf8 += static_cast<char>(c);
        else if (c < 0x800) {
            out.utf8 += static_cast<char>(0xc0 | (c >> 6));
            out.utf8 += static_cast<char>(0x80 | (c & 63));
        } else {
            out.utf8 += static_cast<char>(0xe0 | (c >> 12));
            out.utf8 += static_cast<char>(0x80 | ((c >> 6) & 63));
            out.utf8 += static_cast<char>(0x80 | (c & 63));
        }
    }
    return out;
}
const ResourceText& property(const Properties& props, const std::string& key) {
    const ResourceText* found = nullptr;
    for (const auto& p : props) if (p.key.bytes == key) {
        if (found) throw std::runtime_error("Duplicate property: " + key);
        found = &p.value;
    }
    if (!found) throw std::runtime_error("Missing property: " + key);
    return *found;
}
std::int32_t decimal_prefix(std::string_view s) {
    std::size_t i = 0;
    while (i < s.size() && (s[i]==' ' || s[i]=='\t' || s[i]=='\r' || s[i]=='\n')) ++i;
    bool neg = i < s.size() && s[i]=='-';
    if (i < s.size() && (s[i]=='+' || s[i]=='-')) ++i;
    std::uint64_t n = 0, bound = neg ? 2147483648ULL : 2147483647ULL;
    while (i < s.size() && s[i]>='0' && s[i]<='9') {
        const auto digit = static_cast<unsigned>(s[i++]-'0');
        if (n > (bound-digit)/10) throw std::runtime_error("Integer overflow");
        n = n*10+digit;
    }
    return static_cast<std::int32_t>(neg ? -static_cast<std::int64_t>(n) : static_cast<std::int64_t>(n));
}
std::optional<float> finite_decimal(std::string_view s) {
    // The pinned NDK lacks floating from_chars. Use the classic locale for
    // conversion, with explicit grammar to retain strict whole-field parsing.
    std::size_t i=0,digits=0;bool nonzero=false;
    if(i<s.size() && s[i]=='-')++i;
    const auto significand=[&] {
        while(i<s.size() && s[i]>='0' && s[i]<='9') {
            nonzero=nonzero || s[i]!='0';++digits;++i;
        }
    };
    significand();
    if(i<s.size() && s[i]=='.'){++i;significand();}
    if(!digits)return {};
    if(i<s.size() && (s[i]=='e' || s[i]=='E')) {
        ++i;if(i<s.size() && (s[i]=='+' || s[i]=='-'))++i;
        const auto start=i;
        while(i<s.size() && s[i]>='0' && s[i]<='9')++i;
        if(i==start)return {};
    }
    if(i!=s.size())return {};
    std::istringstream input{std::string(s)};input.imbue(std::locale::classic());
    float value=0;input>>std::noskipws>>value;
    if(!input || !input.eof() || !std::isfinite(value) || (value==0 && nonzero))return {};
    return value;
}
} // namespace ag
