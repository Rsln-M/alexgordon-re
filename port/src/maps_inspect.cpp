#include "alexgordon/maps.hpp"
#include "alexgordon/viewer.hpp"
#include <cstdlib>
#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
    try {
        std::string root, path, kind; bool dump=false, corpus=false;
        if (const auto env=std::getenv("ALEXGORDON_ASSET_ROOT")) root=env;
        for (int i=1;i<argc;++i) {
            const std::string arg=argv[i];
            if (arg=="--help") {
                std::cout << "Usage: alexgordon_maps [--asset-root ROOT] --map data/maps/map1-1.map [--dump]\n"
                             "       alexgordon_maps [--asset-root ROOT] --wrf data/maps/map1-1.wrf [--dump]\n"
                             "       alexgordon_maps [--asset-root ROOT] --dump-corpus\n";
                return 0;
            }
            if (arg=="--dump") { dump=true; continue; }
            if (arg=="--dump-corpus") { corpus=true; continue; }
            if (arg!="--asset-root" && arg!="--map" && arg!="--wrf") throw std::runtime_error("Unknown option: "+arg);
            if (++i==argc) throw std::runtime_error("Missing value: "+arg);
            if (arg=="--asset-root") root=argv[i];
            else {
                if (!path.empty()) throw std::runtime_error("Choose exactly one map or WRF");
                kind=arg; path=argv[i];
            }
        }
        if (root.empty() || (!corpus && path.empty())) throw std::runtime_error("Asset root and --map/--wrf required; see --help");
        if (corpus && !path.empty()) throw std::runtime_error("--dump-corpus cannot be combined with --map/--wrf");
        if (corpus) {
            ag::AssetSource assets(root);
            for (const auto& entry:assets.paths()) {
                if (entry.rfind("data/maps/",0)!=0 || entry.size()<4) continue;
                const auto suffix=entry.substr(entry.size()-4);
                if (suffix!=".map" && suffix!=".wrf") continue;
                std::cout << "FILE\t" << entry << '\n';
                const auto bytes=assets.read(entry);
                std::cout << (suffix==".map" ? ag::canonical_map_dump(ag::read_map(bytes,entry))
                                            : ag::canonical_wrf_dump(ag::read_wrf(bytes,entry)));
            }
            return 0;
        }
        ag::AssetSource assets(root); const auto bytes=assets.read(path);
        if (kind=="--map") {
            const auto m=ag::read_map(bytes,path);
            if (dump) std::cout << ag::canonical_map_dump(m);
            else std::cout << path << ": " << m.width << 'x' << m.height << " prototypes=" << m.prototypes.size()
                           << " instances=" << m.instances.size() << " layers=" << m.layers.size() << " framing=PASS\n";
        } else {
            const auto w=ag::read_wrf(bytes,path);
            if (dump) std::cout << ag::canonical_wrf_dump(w);
            else std::cout << path << ": records=" << w.records.size() << " framing=PASS (flag/fifth-float semantics unknown)\n";
        }
        return 0;
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
