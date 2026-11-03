#include "alexgordon/resources.hpp"
#include <algorithm>
#include <functional>
#include <set>
#include <sstream>
#include <stdexcept>

namespace ag {
namespace {
// Saved evidence: phase3_formats §3.4, phase5a_evidence §2.
// 0x48a5d0 / 0x48d3e0 / 0x48d5a0, high confidence framing.
struct Reader {
    const std::vector<std::uint8_t>& b;
    std::string name, section;
    std::size_t pos, end;
    [[noreturn]] void fail(const std::string& why) const {
        throw std::runtime_error(name + ": " + section + " offset " + std::to_string(pos) + ": " + why);
    }
    void need(std::size_t n) const { if (pos > end || n > end-pos) fail("Truncated/out-of-range record"); }
    std::uint32_t number(std::size_t n) {
        need(n); std::uint32_t out = 0;
        for (std::size_t i=0;i<n;++i) out |= static_cast<std::uint32_t>(b[pos++]) << (8*i);
        return out;
    }
    std::string bytes(std::size_t n) {
        need(n); std::string out(b.begin()+pos,b.begin()+pos+n); pos+=n; return out;
    }
    ResourceText name24() {
        auto out = bytes(24); const auto zero = out.find('\0');
        if (zero != std::string::npos) out.resize(zero);
        return cp1251(out);
    }
};
struct Parser {
    ResourceDatabase db;
    const ReaderLimits& limits;
    std::size_t prop_count = 0;
    void text_diagnostics(const ResourceText& t, std::size_t off) {
        for (const auto i : t.undefined_bytes)
            db.diagnostics.push_back("Undefined CP1251 byte at offset " + std::to_string(off+i));
    }
    Properties props(Reader& r, std::size_t n) {
        if (n > limits.properties-prop_count) r.fail("Property budget exceeded");
        r.need(n*4); prop_count+=n;
        Properties out;
        for (std::size_t i=0;i<n;++i) {
            Property p; p.offset=r.pos;
            const auto k=r.number(2), v=r.number(2);
            p.key=cp1251(r.bytes(k)); p.value=cp1251(r.bytes(v));
            text_diagnostics(p.key,p.offset+4); text_diagnostics(p.value,p.offset+4+k);
            out.push_back(std::move(p));
        }
        return out;
    }
    std::size_t node(Reader& r, std::size_t depth) {
        if (depth > limits.depth) r.fail("Nesting limit exceeded");
        if (db.modules.size() >= limits.nodes) r.fail("Node budget exceeded");
        Module m; m.start=r.pos; m.name=r.name24(); text_diagnostics(m.name,m.start);
        m.type=r.number(4); m.subtype=r.number(4);
        const auto np=r.number(2), nc=r.number(2);
        m.properties=props(r,np); m.own_end=r.pos;
        r.need(static_cast<std::size_t>(nc)*36);
        const auto id=db.modules.size(); db.modules.push_back(std::move(m));
        for (std::size_t i=0;i<nc;++i) {
            auto child=node(r,depth+1); db.modules[id].children.push_back(child);
        }
        db.modules[id].end=r.pos; return id;
    }
    std::vector<Properties> table(Reader& r, std::size_t which) {
        db.table_preambles[which]=r.bytes(32);
        const auto np=r.number(2), nc=r.number(2);
        if (nc > limits.nodes) r.fail("Table object budget exceeded");
        if (nc && np > (limits.properties-prop_count)/nc) r.fail("Property budget exceeded");
        const auto pairs=static_cast<std::size_t>(np)*nc;
        if (pairs > (r.end-r.pos)/4) r.fail("Truncated table properties");
        r.need(pairs*4);
        std::vector<Properties> out;
        for (std::size_t i=0;i<nc;++i) out.push_back(props(r,np));
        if (r.pos!=r.end) r.fail("Unconsumed table bytes");
        return out;
    }
};
template<class T, class F> const T& lookup(const std::vector<T>& entries, const std::string& key, F match, const char* kind) {
    const T* out=nullptr;
    for (const auto& e:entries) if (match(e)==key) {
        if (out) throw std::runtime_error(std::string("Ambiguous ")+kind+": "+key);
        out=&e;
    }
    if (!out) throw std::runtime_error(std::string("Missing ")+kind+": "+key);
    return *out;
}
std::string hex(std::string_view s) {
    std::string out; const char* chars="0123456789abcdef";
    for (const unsigned char c:s) {out+=chars[c>>4];out+=chars[c&15];} return out;
}
}
ResourceDatabase read_dtm(const std::vector<std::uint8_t>& bytes, const std::string& name, const ReaderLimits& limits) {
    Reader h{bytes,name,"header",0,bytes.size()};
    if (bytes.size()>limits.bytes) h.fail("File byte limit exceeded");
    Parser p{{},limits}; p.db.source=bytes;
    auto& db=p.db;
    for (auto& v:db.header) v=h.number(4);
    const auto& v=db.header;
    if (v[0]!=0x41544144 || v[1]!=0 || v[2]!=36) h.fail("Unsupported DTM header");
    // Validate the observed layout using subtraction before any pointer arithmetic.
    auto range=[&](std::size_t off,std::size_t size) {
        if (off>bytes.size() || size>bytes.size()-off) h.fail("Invalid block range");
    };
    if (!v[4] || v[4]>limits.nodes) h.fail("Invalid index count");
    if (v[3]>bytes.size() || v[4]>(bytes.size()-v[3])/32) h.fail("Invalid index range");
    range(v[3],static_cast<std::size_t>(v[4])*32); range(v[5],v[6]); range(v[7],v[8]);
    if (v[5]<36 || v[7]!=static_cast<std::size_t>(v[5])+v[6] ||
        v[3]!=static_cast<std::size_t>(v[7])+v[8] ||
        static_cast<std::size_t>(v[3])+static_cast<std::size_t>(v[4])*32!=bytes.size())
        h.fail("Invalid block ordering/coverage");
    Reader a{bytes,name,"index",v[3],bytes.size()};
    std::set<std::string> names;
    for (std::size_t i=0;i<v[4];++i) {
        ModuleIndex e; auto start=a.pos; e.name=a.name24(); p.text_diagnostics(e.name,start);
        e.offset=a.number(4);e.size=a.number(4);
        if (!names.insert(e.name.bytes).second) a.fail("Duplicate index name");
        if (e.offset<36 || e.offset>v[5] || e.size>v[5]-e.offset || e.size<36) a.fail("Invalid index extent");
        db.index.push_back(std::move(e));
    }
    Reader tree{bytes,name,"module tree",36,v[5]}; p.node(tree,0);
    if (tree.pos!=tree.end) tree.fail("Unconsumed tree bytes");
    std::size_t next=36;
    for (auto& e:db.index) {
        if (e.offset!=next) a.fail("Index extents do not tile tree");
        const auto it=std::find_if(db.modules.begin(),db.modules.end(),[&](const Module& m){return m.start==e.offset;});
        if (it==db.modules.end() || it->name.bytes!=e.name.bytes) a.fail("Index does not identify a module");
        e.node=static_cast<std::size_t>(it-db.modules.begin());
        auto expected=e.node==0 ? it->own_end : it->end;
        if (static_cast<std::size_t>(e.offset)+e.size!=expected) a.fail("Index/module extent mismatch");
        next=expected;
    }
    if (next!=v[5]) a.fail("Index coverage incomplete");
    for (std::size_t which=0;which<2;++which) {
        auto off=v[5+which*2], size=v[6+which*2];
        Reader r{bytes,name,which==0?"images":"strings",off,static_cast<std::size_t>(off)+size};
        names.clear();
        for (auto props:p.table(r,which)) {
            try {
                const auto key=property(props,"key").bytes;
                if (key.empty() || !names.insert(key).second) r.fail("Empty/duplicate resource key");
                if (which==0) {
                    ImageDefinition image; image.key=key; image.path=property(props,"path").bytes;
                    image.preload=property(props,"preload").bytes!="0";
                    image.columns=decimal_prefix(property(props,"column").bytes);
                    image.rows=decimal_prefix(property(props,"row").bytes);
                    image.properties=std::move(props);db.images.push_back(std::move(image));
                } else {
                    StringDefinition text; text.key=key;text.text=property(props,"text");
                    text.properties=std::move(props);db.strings.push_back(std::move(text));
                }
            } catch (const std::exception& e) {r.fail(e.what());}
        }
    }
    return std::move(db);
}
const Module& ResourceDatabase::module(const std::string& name) const {
    const auto& e=lookup(index,name,[](const ModuleIndex& e){return e.name.bytes;},"module");
    return modules.at(e.node);
}
const ImageDefinition& ResourceDatabase::image(const std::string& key) const {
    return lookup(images,key,[](const ImageDefinition& e){return e.key;},"image key");
}
const StringDefinition& ResourceDatabase::string(const std::string& key) const {
    return lookup(strings,key,[](const StringDefinition& e){return e.key;},"string key");
}
std::string canonical_dump(const ResourceDatabase& db) {
    std::ostringstream s;
    for (auto h:db.header) s<<"H\t"<<h<<'\n';
    for (const auto& i:db.index) s<<"I\t"<<hex(i.name.utf8)<<'\t'<<i.offset<<'\t'<<i.size<<'\n';
    auto props=[&](const Properties& ps) {
        for (const auto& p:ps) s<<"P\t"<<hex(p.key.utf8)<<'\t'<<hex(p.value.utf8)<<'\n';
    };
    for (const auto& n:db.modules) {
        s<<"N\t"<<hex(n.name.utf8)<<'\t'<<n.type<<'\t'<<n.subtype<<'\t'<<n.start<<'\t'<<n.own_end<<'\t'<<n.end<<'\t'<<n.children.size()<<'\n';
        props(n.properties);
    }
    for (std::size_t j=0;j<2;++j) {
        s<<"T\t"<<hex(db.table_preambles[j])<<'\n';
        if (j==0) for (const auto& e:db.images) {s<<"B\n";props(e.properties);}
        else for (const auto& e:db.strings) {s<<"C\n";props(e.properties);}
    }
    return s.str();
}
} // namespace ag
