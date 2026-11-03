#include "alexgordon/maps.hpp"
#include <algorithm>
#include <cstring>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace ag {
namespace {
// Saved evidence, not fresh binary verification: phase3_formats §§3.5/3.6;
// MAP 0x40ab30 / 0x40b1d0, WRF 0x4045e0 / 0x404200. High confidence framing.
struct Reader {
    const std::vector<std::uint8_t>& b;
    const std::string& name;
    std::size_t pos = 0;
    [[noreturn]] void fail(const std::string& reason) const {
        throw std::runtime_error(name + ": offset " + std::to_string(pos) + ": " + reason);
    }
    void need(std::size_t n) const {
        if (pos > b.size() || n > b.size()-pos) fail("Truncated/out-of-range data");
    }
    std::uint32_t number(std::size_t n) {
        need(n); std::uint32_t value=0;
        for (std::size_t i=0;i<n;++i) value |= static_cast<std::uint32_t>(b[pos++]) << (8*i);
        return value;
    }
    MapRecord record() {
        need(6); MapRecord out; out.offset=pos;
        out.size=number(4); out.field=static_cast<std::uint16_t>(number(2));
        if (out.size<6) fail("Record size below header size");
        need(out.size-6); pos+=out.size-6; return out;
    }
    void count(std::size_t n, std::size_t& used, const MapLimits& limits) const {
        if (used > limits.records || n > limits.records-used) fail("Record budget exceeded");
        if (n > (b.size()-pos)/6) fail("Truncated record list");
        used+=n;
    }
};
template<class It> std::string hex(It begin, It end) {
    std::string out; static const char digits[]="0123456789abcdef";
    for (;begin!=end;++begin) { const auto v=static_cast<std::uint8_t>(*begin); out+=digits[v>>4]; out+=digits[v&15]; }
    return out;
}
void dump_record(std::ostream& out, const char* kind, std::size_t index, const MapRecord& r, const MapFile& m) {
    out << kind << '\t' << index << '\t' << r.offset << '\t' << r.size << '\t' << r.field << '\t'
        << hex(m.source.begin()+r.body_offset(),m.source.begin()+r.end()) << '\n';
}
}
MapFile read_map(const std::vector<std::uint8_t>& bytes, const std::string& name, const MapLimits& limits) {
    Reader r{bytes,name};
    if (bytes.size()>limits.bytes) r.fail("File byte budget exceeded");
    r.need(9);
    if (!std::equal(bytes.begin(),bytes.begin()+8,"MAP_V3.0")) r.fail("Invalid MAP magic");
    r.pos=8; MapFile out; out.version=static_cast<std::uint8_t>(r.number(1));
    // The original checks >3. Restrict this portable decoder to the observed v4 layout.
    if (out.version!=4) r.fail("Unsupported MAP version (portable reader supports 4)");
    r.need(64+128);
    std::copy_n(bytes.begin()+r.pos,64,out.header.begin()); r.pos+=64;
    std::copy_n(bytes.begin()+r.pos,128,out.name.begin()); r.pos+=128;
    out.width=r.number(4); out.height=r.number(4);
    std::size_t used=0;
    const auto n1=r.number(2); r.count(n1,used,limits);
    for (std::size_t i=0;i<n1;++i) out.prototypes.push_back(r.record());
    out.n2a=static_cast<std::uint16_t>(r.number(2)); out.n2b=static_cast<std::uint16_t>(r.number(2));
    const auto n2=static_cast<std::size_t>(out.n2a)+out.n2b; r.count(n2,used,limits);
    std::size_t type200=0;
    for (std::size_t i=0;i<n2;++i) {
        auto rec=r.record();
        if (rec.field>=out.prototypes.size()) r.fail("Invalid prototype index");
        if (out.prototypes[rec.field].field==200) ++type200;
        out.instances.push_back(rec);
    }
    if (type200!=out.n2b || n2-type200!=out.n2a) r.fail("N2 type tallies disagree with counts");
    const auto n3=r.number(2); r.count(static_cast<std::size_t>(n3)*2,used,limits);
    for (std::size_t i=0;i<n3;++i) {
        MapLayerPair pair; pair.metadata=r.record(); pair.data=r.record();
        // Kinds remain metadata. Unknown kinds are retained, not guessed or discarded.
        out.layers.push_back(pair);
    }
    if (r.pos!=bytes.size()) r.fail("Trailing MAP bytes");
    out.source=bytes; return out;
}
WrfFile read_wrf(const std::vector<std::uint8_t>& bytes, const std::string& name, const MapLimits& limits) {
    static_assert(sizeof(float)==4 && std::numeric_limits<float>::is_iec559,"IEEE binary32 required");
    Reader r{bytes,name};
    if (bytes.size()>limits.bytes) r.fail("File byte budget exceeded");
    WrfFile out; out.first_byte=static_cast<std::uint8_t>(r.number(1));
    const auto n=r.number(4);
    if (n>0x7fffffffU) r.fail("Negative WRF record count");
    if (n>limits.records) r.fail("Record budget exceeded");
    if ((bytes.size()-r.pos)%21 || n!=(bytes.size()-r.pos)/21) r.fail("WRF count/length mismatch");
    for (std::size_t i=0;i<n;++i) {
        WrfRecord rec; rec.offset=r.pos;
        for (std::size_t j=0;j<5;++j) {
            rec.float_bits[j]=r.number(4); std::memcpy(&rec.values[j],&rec.float_bits[j],4);
        }
        rec.flag=static_cast<std::uint8_t>(r.number(1)); out.records.push_back(rec);
    }
    out.source=bytes; return out;
}
std::string canonical_map_dump(const MapFile& m) {
    std::ostringstream out;
    out << "MAP\t" << static_cast<unsigned>(m.version) << '\t' << m.width << '\t' << m.height << '\t'
        << m.prototypes.size() << '\t' << m.n2a << '\t' << m.n2b << '\t' << m.layers.size() << '\t' << m.source.size() << '\n';
    out << "HEADER\t" << hex(m.header.begin(),m.header.end()) << '\n';
    out << "NAME\t" << hex(m.name.begin(),m.name.end()) << '\n';
    for (std::size_t i=0;i<m.prototypes.size();++i) dump_record(out,"P",i,m.prototypes[i],m);
    for (std::size_t i=0;i<m.instances.size();++i) dump_record(out,"I",i,m.instances[i],m);
    for (std::size_t i=0;i<m.layers.size();++i) {
        dump_record(out,"L",i*2,m.layers[i].metadata,m); dump_record(out,"L",i*2+1,m.layers[i].data,m);
    }
    return out.str();
}
std::string canonical_wrf_dump(const WrfFile& w) {
    std::ostringstream out;
    out << "WRF\t" << static_cast<unsigned>(w.first_byte) << '\t' << w.records.size() << '\t' << w.source.size() << '\n';
    for (std::size_t i=0;i<w.records.size();++i) {
        const auto& r=w.records[i]; out << "S\t" << i << '\t' << r.offset;
        for (const auto bits:r.float_bits) out << '\t' << bits;
        out << '\t' << static_cast<unsigned>(r.flag) << '\n';
    }
    return out.str();
}
} // namespace ag
