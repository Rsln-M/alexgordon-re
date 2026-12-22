#include "alexgordon/scene.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace ag {
namespace {
// Fresh parent REA evidence: recon/b3_map_evidence.md. Framing 0x40e6a0,
// skip table 0x40e6f0, base header 0x408360, layer body 0x408880,
// geometry dispatcher 0x408410 and parallax dispatcher 0x408910.
// Budget, expected-encoding and finite-value rejection are portable policies.
struct Body {
    const std::vector<std::uint8_t>& b;
    std::size_t pos, end;
    [[noreturn]] void fail(const std::string& why) const {
        throw std::runtime_error("Scene offset " + std::to_string(pos) + ": " + why);
    }
    void need(std::size_t n) const {
        if (pos > end || n > end-pos) fail("Truncated body");
    }
    std::uint32_t number(std::size_t n) {
        need(n); std::uint32_t out=0;
        for (std::size_t i=0;i<n;++i) out|=static_cast<std::uint32_t>(b[pos++])<<(8*i);
        return out;
    }
    std::string string(std::size_t limit) {
        const auto start=pos;
        while (pos<end && b[pos]) {
            if (pos-start>=limit) fail("String budget exceeded");
            ++pos;
        }
        need(1); std::string out(b.begin()+start,b.begin()+pos); ++pos; return out;
    }
};
Body body(const MapFile& map,const MapRecord& record) {
    if (record.size<6 || record.offset>map.source.size() || record.size>map.source.size()-record.offset)
        throw std::runtime_error("Scene invalid record extent");
    return {map.source,record.body_offset(),record.end()};
}
InstanceHeader header(Body& r) {
    r.need(30); InstanceHeader out; out.parent_ref=static_cast<std::uint16_t>(r.number(2));
    for (std::size_t i=0;i<4;++i) {
        for (auto& c:out.color[i]) c=static_cast<std::uint8_t>(r.number(1));
        for (auto& c:out.secondary_color[i]) c=static_cast<std::uint8_t>(r.number(1));
    }
    return out;
}
std::vector<SceneTag> tags(Body& r,const SceneLimits& limits,std::size_t& used) {
    std::vector<SceneTag> out;
    while (r.pos<r.end) {
        if (used>=limits.tags) r.fail("Tag budget exceeded");
        ++used; SceneTag t; t.offset=r.pos; t.id=static_cast<std::uint16_t>(r.number(2));
        t.encoding=static_cast<std::uint8_t>(r.number(1)); t.payload_offset=r.pos;
        switch(t.encoding) {
        case 1:case 4:case 7:case 8:r.need(4);r.pos+=4;break;
        case 2:case 5:r.need(2);r.pos+=2;break;
        case 3:case 6:r.need(1);++r.pos;break;
        case 9:r.string(limits.string_bytes);break;
        default:r.fail("Unknown tag encoding " + std::to_string(t.encoding));
        }
        t.end=r.pos;t.payload.assign(r.b.begin()+t.payload_offset,r.b.begin()+t.end);out.push_back(std::move(t));
    }
    return out;
}
void expect(const SceneTag& t,std::uint8_t encoding) {
    if (t.encoding!=encoding) throw std::runtime_error("Scene tag " + std::to_string(t.id) +
        " offset " + std::to_string(t.offset) + ": Unexpected encoding");
}
void geometry(SceneInstance& instance) {
    for (const auto& t:instance.tags) if (t.id>=39 && t.id<=45) {
        expect(t,8); const auto value=t.float_value();
        if (!std::isfinite(value)) throw std::runtime_error("Scene nonfinite geometry");
        instance.geometry[t.id-39]=value;
        instance.geometry_present|=static_cast<std::uint8_t>(1U<<(t.id-39));
    }
}
}
std::uint32_t SceneTag::unsigned_value() const {
    if (encoding==9 || payload.empty() || payload.size()>4) throw std::runtime_error("Scene tag is not numeric");
    std::uint32_t out=0;for (std::size_t i=0;i<payload.size();++i) out|=static_cast<std::uint32_t>(payload[i])<<(8*i);return out;
}
float SceneTag::float_value() const {
    static_assert(sizeof(float)==4 && std::numeric_limits<float>::is_iec559,"IEEE binary32 required");
    if ((encoding!=7 && encoding!=8) || payload.size()!=4) throw std::runtime_error("Scene tag is not float32");
    const auto bits=unsigned_value();float out;std::memcpy(&out,&bits,4);return out;
}
std::string SceneTag::string_value() const {
    if (encoding!=9 || payload.empty() || payload.back()) throw std::runtime_error("Scene tag is not a terminated string");
    return {payload.begin(),payload.end()-1};
}
const SceneTag* scene_tag(const std::vector<SceneTag>& ts,std::uint16_t id) {
    for (auto i=ts.rbegin();i!=ts.rend();++i) if (i->id==id) return &*i;
    return nullptr;
}
SceneInstance decode_hero_instance(const MapFile& map,std::size_t index,const SceneLimits& limits) {
    if(index>=map.instances.size()) throw std::runtime_error("Hero instance index outside map");
    const auto& record=map.instances[index];
    if(record.field>=map.prototypes.size() || map.prototypes[record.field].field!=1001)
        throw std::runtime_error("Expected hero type1001");
    SceneInstance out;out.original_index=index;out.record=record;out.prototype_index=record.field;out.type=1001;
    auto r=body(map,record);std::size_t used=0;
    out.header=header(r);out.tags=tags(r,limits,used);geometry(out);out.decoded=true;
    out.reason="Hero base header and geometry decoded; gameplay handled by B4 slice";
    return out;
}
namespace {
bool known_object(std::uint16_t type) {
    // Factory0x40d460, vtable Read slot4 and property slot0 verified in B5b.
    switch(type) {
    case 10:case 100:case 201:case 202:case 203:case 204:case 205:case 206:case 207:case 208:case 209:
    case 210:case 211:case 212:case 213:case 214:case 1001:case 1101:case 1102:case 1103:case 1104:
    case 1105:case 1106:case 1107:case 1109:case 1110:case 1111:case 1112:case 1113:
    case 1116:case 1117:case 1119:case 1120:case 1122:case 1124:case 1125:case 1126:case 1127:return true;
    default:return false;
    }
}
SceneData decode_scene_impl(const MapFile& map,const SceneLimits& limits,bool objects) {
    SceneData out;std::size_t used=0;
    for (const auto& record:map.prototypes) {
        ScenePrototype p;p.record=record;p.type=record.field;auto r=body(map,record);p.tags=tags(r,limits,used);
        if (const auto* t=scene_tag(p.tags,12)) {expect(*t,9);p.image_path=t->string_value();}
        out.coverage.push_back({"prototype",out.prototypes.size(),record.offset,true,"Tagged prototype decoded; rendering semantics remain separate"});
        out.prototypes.push_back(std::move(p));
    }
    for (const auto& record:map.instances) {
        SceneInstance i;i.original_index=out.instances.size();i.record=record;i.prototype_index=record.field;
        if (record.field>=out.prototypes.size()) throw std::runtime_error("Scene invalid prototype index");
        i.type=out.prototypes[record.field].type;
        if (i.type==200 || (objects && known_object(i.type))) {
            auto r=body(map,record);i.header=header(r);i.tags=tags(r,limits,used);geometry(i);i.decoded=true;
            i.reason=i.type==200?"Plain instance body decoded; draw support evaluated separately":
                "Derived header/tags decoded; initialization, drawing and interactions not implemented";
        } else i.reason="Derived instance body is opaque; type " + std::to_string(i.type);
        out.coverage.push_back({"instance",out.instances.size(),record.offset,i.decoded,i.reason});out.instances.push_back(std::move(i));
    }
    for (const auto& records:map.layers) {
        SceneLayer l;l.records=records;
        if (records.metadata.field==1 && records.data.field==65535) {
            auto p=body(map,records.metadata);l.prototype_tags=tags(p,limits,used);
            auto r=body(map,records.data);l.header=header(r);l.name=r.string(limits.string_bytes);
            const auto n=r.number(2);r.need(static_cast<std::size_t>(n)*2);
            for (std::size_t k=0;k<n;++k) {
                const auto member=r.number(2);
                if (!member || member>map.instances.size()) r.fail("Invalid 1-based layer member");
                l.members.push_back(member-1);
            }
            l.tags=tags(r,limits,used);
            for (std::size_t j=0;j<2;++j) if (const auto* t=scene_tag(l.tags,static_cast<std::uint16_t>(49+j))) {
                expect(*t,7);l.parallax[j]=t->float_value();
                if (!std::isfinite(l.parallax[j])) throw std::runtime_error("Scene nonfinite parallax");
            }
            l.decoded=true;l.reason="Layer membership and parallax decoded; unknown tags retained";
        } else l.reason="Unknown layer record kinds retained opaque";
        const auto index=out.layers.size();
        out.coverage.push_back({"layer_metadata",index,records.metadata.offset,l.decoded,l.reason});
        out.coverage.push_back({"layer_data",index,records.data.offset,l.decoded,l.reason});
        out.layers.push_back(std::move(l));
    }
    return out;
}
}
SceneData decode_scene(const MapFile& map,const SceneLimits& limits) {
    return decode_scene_impl(map,limits,false);
}
std::uint16_t scene_prototype_flags(const ScenePrototype& p) {
    // 0x40cc00 jump tables and0x40ca90: default zero, sequential set/clear.
    // Expected binary byte encoding is a portable safety policy.
    constexpr std::array<std::pair<std::uint16_t,std::uint16_t>,16> flags{{
        {1,4},{2,2},{3,8},{4,1},{5,0x10},{6,0x20},{7,0x40},{8,0x80},{9,0x100},
        {71,0x200},{73,0x400},{74,0x800},{76,0x1000},{77,0x2000},{78,0x4000},{98,0x8000}}};
    std::uint16_t value=0;
    for(const auto& t:p.tags) for(const auto& flag:flags) if(t.id==flag.first) {
        expect(t,6);
        if(t.unsigned_value())value|=flag.second;
        else value&=static_cast<std::uint16_t>(~flag.second);
    }
    return value;
}
ObjectScene decode_object_scene(const MapFile& map,const SceneLimits& limits) {
    ObjectScene out;out.scene=decode_scene_impl(map,limits,true);
    for(const auto& p:out.scene.prototypes)out.prototype_flags.push_back(scene_prototype_flags(p));
    auto& instances=out.scene.instances;out.links.resize(instances.size());
    for(std::size_t l=0;l<out.scene.layers.size();++l) if(out.scene.layers[l].decoded)
        for(const auto n:out.scene.layers[l].members)out.links[n].layer=l;
    for(std::size_t n=0;n<instances.size();++n) {
        const auto& i=instances[n];if(!i.header || !i.header->parent_ref)continue;
        const std::size_t parent=i.header->parent_ref-1;
        const auto error="Scene instance "+std::to_string(n)+" offset "+std::to_string(i.record.offset)+": ";
        if(parent>=instances.size())throw std::runtime_error(error+"Parent reference outside map");
        if(parent==n)throw std::runtime_error(error+"Self parent reference");
        // 0x40b110 queries virtual+0x3c; only type100's capability is implemented.
        if(instances[parent].type!=100 || !instances[parent].decoded) {
            out.links[n].diagnostic="Parent lacks verified folder capability; raw reference retained";
            continue;
        }
        out.links[n].parent=parent;out.links[parent].children.push_back(n);
    }
    // Iterative, linear graph validation: no recursive stack growth on hostile files.
    std::vector<std::uint8_t> state(instances.size(),0);
    for(std::size_t n=0;n<instances.size();++n) {
        if(state[n])continue;
        std::optional<std::size_t> at=n;
        while(at && !state[*at]) {state[*at]=1;at=out.links[*at].parent;}
        if(at && state[*at]==1)throw std::runtime_error("Scene cyclic folder parent references at instance "+std::to_string(*at));
        at=n;
        while(at && state[*at]==1) {state[*at]=2;at=out.links[*at].parent;}
    }
    return out;
}
} // namespace ag
