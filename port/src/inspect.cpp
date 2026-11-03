#include "alexgordon/resources.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>

namespace {
void props(const ag::Properties& ps) {
    for(const auto& p:ps)std::cout<<"  "<<p.key.utf8<<"="<<p.value.utf8<<'\n';
}
}
int main(int argc,char** argv) {
    try {
        std::string root=std::getenv("ALEXGORDON_ASSET_ROOT")?std::getenv("ALEXGORDON_ASSET_ROOT"):"";
        std::string command="--summary",key;bool selected=false;
        for(int i=1;i<argc;++i) {
            std::string arg=argv[i];
            auto value=[&]() {if(++i==argc||std::string(argv[i]).rfind("--",0)==0||!argv[i][0])throw std::runtime_error("Missing value for "+arg);return std::string(argv[i]);};
            if(arg=="--help") {
                std::cout<<"Usage: alexgordon_resources [--asset-root GAME_ROOT] [--summary | --module NAME | --image KEY | --string KEY | --validate | --dump]\n";
                return 0;
            }
            if(arg=="--asset-root")root=value();
            else if(arg=="--summary"||arg=="--validate"||arg=="--dump"||arg=="--module"||arg=="--image"||arg=="--string") {
                if(selected)throw std::runtime_error("Select exactly one inspection command");
                command=arg;selected=true;
                if(arg=="--module"||arg=="--image"||arg=="--string")key=value();
            } else throw std::runtime_error("Unknown option: "+arg);
        }
        if(root.empty())throw std::runtime_error("Set --asset-root or ALEXGORDON_ASSET_ROOT");
        ag::AssetSource source(root);auto db=ag::read_dtm(source.read("data/Resources.dtm"));
        ag::ResourceStore store(source,db);
        if(command=="--dump") {std::cout<<ag::canonical_dump(db);return 0;}
        if(command=="--module") {
            const auto& m=db.module(key);
            std::cout<<m.name.utf8<<" type="<<m.type<<" subtype="<<m.subtype<<" start="<<m.start<<" own_end="<<m.own_end<<" end="<<m.end<<'\n';props(m.properties);
            for(auto child:m.children)std::cout<<"  child="<<db.modules[child].name.utf8<<'\n';
            return 0;
        }
        if(command=="--string") {std::cout<<db.string(key).text.utf8<<'\n';return 0;}
        if(command=="--image") {
            const auto& definition=db.image(key);props(definition.properties);
            auto paths=store.image_paths(key);auto image=store.image(key);
            std::cout<<"base="<<paths.base<<" mask="<<paths.mask<<" decoded="<<image->width<<'x'<<image->height<<'\n';return 0;
        }
        std::cout<<"index="<<db.index.size()<<" modules="<<db.modules.size()<<" images="<<db.images.size()<<" strings="<<db.strings.size()<<'\n';
        for(const auto& d:db.diagnostics)std::cout<<"ENCODING "<<d<<'\n';
        if(command=="--summary")return 0;
        std::size_t errors=0,decoded=0,masked=0,inis=0,fonts=0,sounds=0;
        auto attempt=[&](const std::string& where,auto action) {
            try {action();}catch(const std::exception& e){++errors;std::cout<<"ERROR "<<where<<": "<<e.what()<<'\n';}
        };
        const auto differences=ag::compare_resource_xml(db,source.read("data/Resources.xml"));
        for(const auto& d:differences)std::cout<<"XML_DIFF "<<d<<'\n';
        for(const auto& e:db.images)attempt(e.key,[&] {
            auto paths=store.image_paths(e.key);auto image=store.image(e.key);++decoded;
            if(!paths.mask.empty())++masked;
            if(image!=store.image(e.key))throw std::runtime_error("Cache reuse failed");
            std::cout<<"IMAGE "<<e.key<<" "<<image->width<<'x'<<image->height<<" base="<<paths.base<<" mask="<<paths.mask<<'\n';
            store.clear(); // Validate all entries without retaining the whole corpus in memory.
        });
        for(const auto& path:source.paths())if(std::filesystem::path(path).extension()==".ini")attempt(path,[&] {ag::read_ini(source.read(path),path);++inis;});
        const auto manifest=ag::read_manifest(source.read("data/data.xml"));
        for(const auto& e:manifest.entries)attempt(e.id,[&] {source.resolve(e.path);if(e.kind=="Font")++fonts;else ++sounds;});
        std::cout<<"VALIDATION decoded="<<decoded<<" masked="<<masked<<" INI="<<inis<<" fonts="<<fonts<<" sounds="<<sounds<<" XML_differences="<<differences.size()<<" errors="<<errors<<'\n';
        return errors||!differences.empty()||!db.diagnostics.empty()?1:0;
    } catch(const std::exception& e) {std::cerr<<e.what()<<'\n';return 1;}
}
