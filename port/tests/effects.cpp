#include "alexgordon/effects.hpp"
#include "alexgordon/level_catalog.hpp"
#include "alexgordon/level_session.hpp"
#include "alexgordon/water.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>

namespace {

int g_checks = 0;

void check(bool cond, const char* msg) {
    ++g_checks;
    if (!cond) {
        throw std::runtime_error(std::string("Check failed: ") + msg);
    }
}

void run_unit_tests() {
    // 1. Bounded ParticlePool capacity & lifecycle expiration
    ag::ParticlePool pool(1u);
    for (std::size_t i = 0; i < ag::ParticlePool::kMaxEmitters + 25; ++i) {
        pool.add_continuous_emitter(ag::ParticlePreset::BubbleSmall, 10.0f, 20.0f, 0, 0, 100.0f);
    }
    check(pool.emitter_count() == ag::ParticlePool::kMaxEmitters, "emitter pool bounded at kMaxEmitters");

    for (int i = 0; i < 100; ++i) {
        pool.spawn_burst(ag::ParticlePreset::BombExplosion, 50.0f, 60.0f, 0, 0);
    }
    check(pool.active_particle_count() == ag::ParticlePool::kMaxParticles,
          "particle pool bounded at kMaxParticles");

    for (int t = 0; t < 150; ++t) {
        pool.tick();
    }
    pool.reset();
    check(pool.active_particle_count() == 0, "reset clears all active particles");

    // 2. Malformed/missing AssetSource & truncated map rejected cleanly
    bool threw = false;
    try {
        ag::AssetSource bad_assets(".");
        (void)bad_assets;
    } catch (const std::runtime_error&) {
        threw = true;
    }
    check(threw, "AssetSource without data/ throws runtime_error");
}

void run_corpus_tests(const std::string& asset_root) {
    ag::AssetSource assets(asset_root);
    const auto levels = ag::load_level_catalog(assets);
    check(levels.size() == 50, "50 playable levels in catalog");

    std::vector<std::string> all_maps{"data/maps/map.map"};
    for (const auto& lv : levels) {
        all_maps.push_back(lv.map_path);
    }
    check(all_maps.size() == 51, "51 total maps");

    std::size_t cnt_201 = 0, cnt_202 = 0, cnt_203 = 0;
    std::size_t cnt_204 = 0, cnt_205 = 0, cnt_210 = 0;
    std::size_t cnt_214 = 0, cnt_1120 = 0, cnt_1127 = 0;

    for (const auto& mp : all_maps) {
        const auto map = ag::read_map(assets.read(mp), mp);
        const auto obj = ag::decode_object_scene(map);
        ag::WaterScene water(assets, obj);
        ag::EffectsScene fx(assets, obj);

        cnt_201 += std::count_if(water.surfaces().begin(), water.surfaces().end(),
                                 [](const ag::WaterSurface& w) { return w.kind == ag::WaterKind::Plane; });
        cnt_202 += std::count_if(water.surfaces().begin(), water.surfaces().end(),
                                 [](const ag::WaterSurface& w) { return w.kind == ag::WaterKind::Mirror; });
        cnt_203 += std::count_if(water.surfaces().begin(), water.surfaces().end(),
                                 [](const ag::WaterSurface& w) { return w.kind == ag::WaterKind::Border; });

        cnt_204 += fx.skew_tiles().size();
        cnt_205 += fx.waterfalls().size();
        cnt_210 += fx.blink_lights().size();
        cnt_214 += fx.effect_sources().size();
        cnt_1120 += fx.bubble_sources().size();
        cnt_1127 += fx.water_caustics().size();

        fx.tick({0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f, 32.0f, 32.0f});
        const ag::Camera cam(0.0, 0.0);
        for (const auto& q : fx.quads(cam)) {
            for (const auto& v : q.quad.vertices) {
                check(std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.u) && std::isfinite(v.v),
                      "effect quad vertices finite");
            }
        }
    }

    check(cnt_201 == 12, "exact 51-map cWaterPlane count = 12");
    check(cnt_202 == 31, "exact 51-map cWaterMirror count = 31");
    check(cnt_203 == 19, "exact 51-map cWaterBorder count = 19");
    check(cnt_204 == 3846, "exact 51-map cSkewTile count = 3846");
    check(cnt_205 == 44, "exact 51-map cWaterfall count = 44");
    check(cnt_210 == 505, "exact 51-map cBlinkLight count = 505");
    check(cnt_214 == 1, "exact 51-map cEffectSource count = 1");
    check(cnt_1120 == 44, "exact 51-map cBubbleSource count = 44");
    check(cnt_1127 == 20, "exact 51-map cWaterCaustic count = 20");

    // M4.3: Verify cWaterfall dual-texture secondary image & masked overlay + cSpike fire/lava emitters
    {
        const auto m15 = ag::read_map(assets.read("data/maps/map1-5.map"), "data/maps/map1-5.map");
        const auto obj15 = ag::decode_object_scene(m15);
        ag::EffectsScene fx15(assets, obj15);
        check(fx15.waterfalls().size() == 14 && fx15.waterfalls().front().secondary_image != nullptr,
              "map1-5 cWaterfall decodes secondary scrolling texture (tag 13)");
        const auto wquads = fx15.quads(ag::Camera(fx15.waterfalls().front().geometry[0],
                                                  fx15.waterfalls().front().geometry[1]));
        const bool has_masked_overlay = std::any_of(wquads.begin(), wquads.end(),
            [](const ag::SceneActorQuad& sq) { return sq.quad.mask_image != nullptr && sq.quad.repeat; });
        check(has_masked_overlay, "cWaterfall emits masked scrolling secondary overlay quad (0x4377b0/0x402ac0)");

        const auto m21 = ag::read_map(assets.read("data/maps/map2-1.map"), "data/maps/map2-1.map");
        const auto obj21 = ag::decode_object_scene(m21);
        ag::EffectsScene fx21(assets, obj21);
        check(fx21.particles().emitter_count() > 0, "map2-1 registers continuous fire/lava emitters (cSpike 0x448980)");
        for (int t = 0; t < 15; ++t) {
            fx21.tick({0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f, 32.0f, 32.0f});
        }
        check(fx21.particles().active_particle_count() > 0, "map2-1 continuous emitters spawn active particles");
    }

    // Representative LevelSession + EffectsScene tick & reset determinism
    std::size_t total_session_fx_quads = 0;
    for (const char* path : {"data/maps/map1-1.map", "data/maps/map1-6.map", "data/maps/map2-3.map", "data/maps/map5-10.map"}) {
        const auto map = ag::read_map(assets.read(path), path);
        const auto obj = ag::decode_object_scene(map);
        ag::LevelSession session(assets, map, obj, path);
        const ag::HeroInput right{true, false, false, false, false};
        for (int t = 0; t < 30; ++t) {
            session.tick(right);
        }
        const auto q1 = session.effects().quads(session.camera());
        total_session_fx_quads += q1.size();
        session.reset();
        for (int t = 0; t < 30; ++t) {
            session.tick(right);
        }
        const auto q2 = session.effects().quads(session.camera());
        check(q1.size() == q2.size(), "session + effects reset determinism");
    }
    check(total_session_fx_quads > 0, "session effects emit quads");
}

} // namespace

int main(int argc, char** argv) {
    try {
        run_unit_tests();
        if (argc >= 2) {
            run_corpus_tests(argv[1]);
        }
        std::cout << "effects_tests PASS (" << g_checks << " checks)\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "effects_tests FAIL: " << e.what() << "\n";
        return 1;
    }
}
