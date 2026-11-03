#include "alexgordon/resources.hpp"
#include <tinyxml2.h>
#include <algorithm>
#include <set>
#include <stdexcept>

namespace ag {
namespace {
using Element=tinyxml2::XMLElement;
void parse(tinyxml2::XMLDocument& doc,const std::vector<std::uint8_t>& b,const std::string& name,const ReaderLimits& lim) {
    if(b.empty()||b.size()>lim.bytes)throw std::runtime_error(name+": XML byte limit/empty input");
    if(std::find(b.begin(),b.end(),0)!=b.end())throw std::runtime_error(name+": XML embedded NUL");
    if(doc.Parse(reinterpret_cast<const char*>(b.data()),b.size())!=tinyxml2::XML_SUCCESS)
        throw std::runtime_error(name+": XML line "+std::to_string(doc.ErrorLineNum())+": "+doc.ErrorStr());
    std::vector<std::pair<const tinyxml2::XMLNode*,std::size_t>> todo{{&doc,0}};
    std::size_t nodes=0,attrs=0;
    while(!todo.empty()) {
        const auto item=todo.back();todo.pop_back();
        if(++nodes>lim.nodes||item.second>lim.depth)throw std::runtime_error(name+": XML node/depth limit exceeded");
        if(item.first->ToUnknown())throw std::runtime_error(name+": Unsupported XML declaration/DTD");
        if(auto e=item.first->ToElement()) for(auto a=e->FirstAttribute();a;a=a->Next())
            if(++attrs>lim.properties)throw std::runtime_error(name+": XML attribute budget exceeded");
        for(auto c=item.first->LastChild();c;c=c->PreviousSibling())todo.emplace_back(c,item.second+1);
    }
    auto root=doc.RootElement();
    if(!root||root->NextSiblingElement())throw std::runtime_error(name+": XML requires one root");
}
std::string attr(const Element* e,const char* key) {
    auto a=e->Attribute(key);
    if(!a)throw std::runtime_error(std::string("XML ")+e->Name()+" missing attribute "+key+" at line "+std::to_string(e->GetLineNum()));
    return a;
}
std::string trim(const std::string& s) {
    auto a=s.find_first_not_of(" \t\r\n");
    return a==std::string::npos ? "" : s.substr(a,s.find_last_not_of(" \t\r\n")-a+1);
}
std::string text(const Element* e) {return trim(e->GetText()?e->GetText():"");}
std::map<std::string,std::string> attributes(const Element* e) {
    std::map<std::string,std::string> out;
    for(auto a=e->FirstAttribute();a;a=a->Next())out[a->Name()]=a->Value();
    return out;
}
std::map<std::string,std::string> properties(const Properties& ps) {
    std::map<std::string,std::string> out;
    for(const auto& p:ps)if(!out.emplace(p.key.utf8,p.value.utf8).second)
        throw std::runtime_error("Duplicate XML comparison property: "+p.key.utf8);
    return out;
}
std::string slash(std::string s) {std::replace(s.begin(),s.end(),'\\','/');return s;}
}
// Saved phase3_formats §3.3, 0x516bf0 / 0x4f8710. SetDefaults behavior
// follows sexy133 ResourceManager.cpp; corpus agreement is tested separately.
// Confidence: high for shipped schema; defaults are reference-derived, not
// freshly verified binary semantics. Unsupported entry forms fail explicitly.
Manifest read_manifest(const std::vector<std::uint8_t>& b,const std::string& name,const ReaderLimits& limits) {
    tinyxml2::XMLDocument doc;parse(doc,b,name,limits);auto root=doc.RootElement();
    if(std::string(root->Name())!="ResourceManifest")throw std::runtime_error(name+": Expected ResourceManifest");
    Manifest out;std::string path,prefix;std::set<std::pair<std::string,std::string>> ids;std::set<std::string> groups;
    for(auto g=root->FirstChildElement();g;g=g->NextSiblingElement()) {
        if(std::string(g->Name())!="Resources")throw std::runtime_error(name+": Unsupported manifest group");
        auto group=attr(g,"id");
        if(!groups.insert(group).second)throw std::runtime_error(name+": Duplicate manifest group "+group);
        out.groups.push_back(group);
        for(auto e=g->FirstChildElement();e;e=e->NextSiblingElement()) {
            const std::string kind=e->Name();
            if(e->FirstChildElement())throw std::runtime_error(name+": Nested manifest entry");
            if(kind=="SetDefaults") {
                if(auto a=e->Attribute("path")) {path=slash(a);while(!path.empty()&&path.back()=='/')path.pop_back();if(!path.empty())path+='/';}
                if(auto a=e->Attribute("idprefix")) {prefix=a;while(!prefix.empty()&&(prefix.back()=='/'||prefix.back()=='\\'))prefix.pop_back();}
                continue;
            }
            if(kind!="Font"&&kind!="Sound")throw std::runtime_error(name+": Unsupported manifest entry "+kind);
            ManifestEntry r;r.group=group;r.kind=kind;r.attributes=attributes(e);
            auto relative=slash(attr(e,"path"));
            if(relative.empty()||relative.front()=='/'||relative.find(':')!=std::string::npos||relative.front()=='!')
                throw std::runtime_error(name+": Unsupported manifest path "+relative);
            r.path=path+relative;
            if(kind=="Sound"&&std::filesystem::path(r.path).extension().empty())r.path+=".ogg";
            auto id=e->Attribute("id");r.id=prefix+(id?std::string(id):std::filesystem::path(relative).stem().string());
            if(!ids.emplace(kind,r.id).second)throw std::runtime_error(name+": Duplicate manifest id "+r.id);
            out.entries.push_back(std::move(r));
        }
    }
    return out;
}
std::vector<std::string> compare_resource_xml(const ResourceDatabase& db,const std::vector<std::uint8_t>& bytes,const ReaderLimits& limits) {
    tinyxml2::XMLDocument doc;parse(doc,bytes,"Resources.xml",limits);
    std::vector<std::string> differences;
    auto differ=[&](const std::string& where,const std::string& what){differences.push_back(where+": "+what);};
    auto compare_props=[&](const Properties& ps,const std::map<std::string,std::string>& xml,const std::string& where) {
        auto dtm=properties(ps);
        for(const auto& p:dtm) {
            auto it=xml.find(p.first);
            if(it==xml.end())differ(where,"DTM-only property "+p.first);
            else if(it->second!=p.second)differ(where,"property "+p.first+" DTM=["+p.second+"] XML=["+it->second+"]");
        }
        for(const auto& p:xml)if(!dtm.count(p.first))differ(where,"XML-only property "+p.first);
    };
    const std::map<std::string,std::uint32_t> types={{"MAIN_MODULE",0},{"MENU_MODULE",1},{"DLG_MODULE",2},{"SPRITE_MODULE",3},{"TEXT_MODULE",4},{"BTN_MODULE",5},{"UNKN_MODULE",6}};
    std::set<std::size_t> visited;
    std::set<std::string> images,strings;
    std::vector<std::pair<const Element*,std::size_t>> todo{{doc.RootElement(),0}};
    while(!todo.empty()) {
        auto item=todo.back();todo.pop_back();auto e=item.first;
        std::string tag=e->Name(),key=text(e),where=tag+"/"+key;
        if(tag=="PICTURES_MODULE"||tag=="TEXTS_MODULE") {
            for(auto c=e->LastChildElement();c;c=c->PreviousSiblingElement())todo.emplace_back(c,0);
        } else if(tag=="IMAGE_MODULE"||tag=="STRING_MODULE") {
            auto xml=attributes(e);xml["key"]=key;
            if(tag=="IMAGE_MODULE") {
                if(!images.insert(key).second)differ(where,"duplicate XML key");
                auto it=std::find_if(db.images.begin(),db.images.end(),[&](const ImageDefinition& i){return cp1251(i.key).utf8==key;});
                if(it==db.images.end())differ(where,"XML-only image");else compare_props(it->properties,xml,where);
            } else {
                if(!strings.insert(key).second)differ(where,"duplicate XML key");
                auto it=std::find_if(db.strings.begin(),db.strings.end(),[&](const StringDefinition& i){return cp1251(i.key).utf8==key;});
                if(it==db.strings.end())differ(where,"XML-only string");else compare_props(it->properties,xml,where);
            }
        } else if(types.count(tag)) {
            if(item.second>=db.modules.size()) {differ(where,"XML-only module");continue;}
            const auto& node=db.modules[item.second];visited.insert(item.second);
            if(node.type!=types.at(tag)||node.name.utf8!=key)differ(where,"module name/type mismatch");
            compare_props(node.properties,attributes(e),where);
            std::vector<const Element*> children;
            for(auto c=e->FirstChildElement();c;c=c->NextSiblingElement()) {
                if(types.count(c->Name()))children.push_back(c);
                else todo.emplace_back(c,0);
            }
            if(children.size()!=node.children.size())differ(where,"module child count mismatch");
            for(std::size_t i=0;i<children.size();++i)
                todo.emplace_back(children[i],i<node.children.size()?node.children[i]:db.modules.size());
        } else differ(where,"unsupported XML element");
    }
    if(visited.size()!=db.modules.size())differ("modules","DTM nodes missing from XML: "+std::to_string(db.modules.size()-visited.size()));
    for(const auto& i:db.images)if(!images.count(cp1251(i.key).utf8))differ("images", "DTM-only key "+i.key);
    for(const auto& i:db.strings)if(!strings.count(cp1251(i.key).utf8))differ("strings", "DTM-only key "+i.key);
    return differences;
}
} // namespace ag
