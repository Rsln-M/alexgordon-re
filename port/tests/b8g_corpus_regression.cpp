#include "alexgordon/gameplay_audio.hpp"
#include "alexgordon/gameplay_hud.hpp"
#include "alexgordon/level_catalog.hpp"
#include "alexgordon/level_scene.hpp"
#include "alexgordon/level_session.hpp"
#include "alexgordon/portable_save.hpp"
#include "alexgordon/settings.hpp"
#include "alexgordon/water.hpp"
#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
unsigned checks = 0;

void check(bool ok, const char* why) {
    ++checks;
    if (!ok) {
        throw std::runtime_error(why);
    }
}

void unit_tests() {
    // 1. Settings v1 (8-byte) and v2 (9-byte) round-trips
    {
        const ag::Settings ru{false, 35, 85, ag::Language::Russian};
        const auto v1 = ag::encode_settings(ru);
        check(v1.size() == 8 && v1[4] == 1, "RU settings encode as 8-byte v1");
        check(ag::decode_settings(v1) == ru, "v1 settings decode to RU");

        const ag::Settings en{true, 60, 90, ag::Language::English};
        const auto v2 = ag::encode_settings(en);
        check(v2.size() == 9 && v2[4] == 2 && v2[8] == 1, "EN settings encode as 9-byte v2");
        check(ag::decode_settings(v2) == en, "v2 settings decode to EN");
    }

    // 2. PortableSave v1, v2, and v3 compatibility round-trips
    {
        ag::PortableSave v1_save;
        v1_save.score = 1200;
        v1_save.stars = 2;
        v1_save.lives = 4;
        v1_save.health = 3.0f;
        const auto b1 = ag::encode_save(v1_save);
        check(b1[8] == 1, "default map1-1 save without campaign/shop emits v1");
        const auto d1 = ag::decode_save(b1);
        check(d1.score == 1200 && d1.stars == 2 && d1.lives == 4 && d1.map_path == "data/maps/map1-1.map",
              "v1 save round-trip");

        ag::PortableSave v2_save = v1_save;
        v2_save.map_path = "data/maps/map3-2.map";
        v2_save.total_stars = 14;
        v2_save.completed_levels = {"1-1", "1-2", "2-1"};
        const auto b2 = ag::encode_save(v2_save);
        check(b2[8] == 2, "multi-level save without shop emits v2");
        const auto d2 = ag::decode_save(b2);
        check(d2.map_path == "data/maps/map3-2.map" && d2.total_stars == 14 &&
                  d2.completed_levels.size() == 3,
              "v2 save round-trip");

        ag::PortableSave v3_save = v2_save;
        v3_save.shop_coins = 45000;
        v3_save.shop_tiers = {2, 1, 5, 0};
        const auto b3 = ag::encode_save(v3_save);
        check(b3[8] == 3, "save with shop state emits v3");
        const auto d3 = ag::decode_save(b3);
        check(d3.shop_coins == 45000 && d3.shop_tiers == std::array<std::uint8_t, 4>{2, 1, 5, 0} &&
                  d3.map_path == "data/maps/map3-2.map",
              "v3 save round-trip");
    }
}

void corpus_tests(const char* root) {
    ag::AssetSource assets(root);

    // 1. Overworld map.map has 0 unsupported n2_types
    {
        const auto overworld_map = ag::read_map(assets.read("data/maps/map.map"), "data/maps/map.map");
        const auto overworld_objects = ag::decode_object_scene(overworld_map);
        for (const auto& inst : overworld_objects.scene.instances) {
            if (!inst.decoded) {
                throw std::runtime_error("Unsupported object type in map.map: " + std::to_string(inst.type));
            }
        }
        check(true, "map.map decoded with 0 unsupported object types");
    }

    // 2. Load 50 playable levels and verify 0 unsupported object types + tick/audio/HUD
    const auto catalog = ag::load_level_catalog(assets);
    check(catalog.size() == 50, "LevelCatalog contains 50 levels");

    ag::GameplayAudio audio(assets);
    const ag::GameplayHud hud(assets);

    for (const auto& entry : catalog) {
        const auto map = ag::read_map(assets.read(entry.map_path), entry.map_path);
        const auto objects = ag::decode_object_scene(map);
        for (const auto& inst : objects.scene.instances) {
            if (!inst.decoded) {
                throw std::runtime_error("Unsupported object type " + std::to_string(inst.type) +
                                         " in " + entry.map_path);
            }
        }

        ag::LevelSession session(assets, map, objects, entry.map_path);
        const ag::LevelScene level(assets, map, objects.scene);
        const ag::WaterScene water(assets, objects);
        audio.reset(ag::audio_tick(session));

        for (int i = 0; i < 10; ++i) {
            session.tick(ag::demonstration_input(session.hero().state().tick));
            const auto tick_audio = ag::audio_tick(session);
            (void)audio.advance_spatial(tick_audio);
            (void)audio.loops(tick_audio);
        }

        const auto cam = session.camera();
        (void)session.quads(cam);
        (void)water.quads(cam, session.hero().state().tick);
        (void)level.quads(cam, {});

        for (const auto lang : {ag::Language::Russian, ag::Language::English}) {
            auto hs = ag::hud_state(session, 5, entry.world, entry.level);
            hs.language = lang;
            const auto frame = hud.frame(hs);
            if (frame.missing_glyphs != 0) {
                throw std::runtime_error("Missing HUD glyphs in " + entry.map_path);
            }
        }
        check(true, "level decoded, ticked, audio-projected, and HUD-rendered");
    }

    // 3. Multi-rate determinism across 30/60/120 Hz on representative World 1-5 + bonus/wave maps
    const std::array<const char*, 9> multi_rate_maps{
        "data/maps/map1-1.map",
        "data/maps/map1-5.map",
        "data/maps/map1-7.map",
        "data/maps/map2-1.map",
        "data/maps/map2-10.map",
        "data/maps/map3-1.map",
        "data/maps/map4-1.map",
        "data/maps/map5-1.map",
        "data/maps/map5-10.map",
    };

    for (const char* map_path : multi_rate_maps) {
        const auto map = ag::read_map(assets.read(map_path), map_path);
        const auto objects = ag::decode_object_scene(map);
        std::string ref_trace, ref_turtle, ref_combat, ref_completion;
        for (const unsigned hz : {30U, 60U, 120U}) {
            ag::LevelSession s(assets, map, objects, map_path);
            ag::SimulationClock clock;
            std::uint64_t prev = 0;
            for (std::uint64_t frame = 1; s.hero().state().tick < 100; ++frame) {
                const auto now = frame * 1000000000ULL / hz;
                auto n = clock.advance(now - prev);
                prev = now;
                while (n-- && s.hero().state().tick < 100) {
                    s.tick(ag::demonstration_input(s.hero().state().tick));
                }
            }
            const auto t = s.trace_row();
            const auto tu = s.turtle_trace_row();
            const auto co = s.combat_trace_row();
            const auto cm = s.completion_trace_row();
            if (ref_trace.empty()) {
                ref_trace = t;
                ref_turtle = tu;
                ref_combat = co;
                ref_completion = cm;
            } else {
                check(t == ref_trace && tu == ref_turtle && co == ref_combat && cm == ref_completion,
                      "multi-rate determinism matches across 30/60/120 Hz");
            }
        }
    }

    // 4. PortableSave v3 snapshot/restore round-trip on map5-10.map
    {
        const auto map = ag::read_map(assets.read("data/maps/map5-10.map"), "data/maps/map5-10.map");
        const auto objects = ag::decode_object_scene(map);
        ag::LevelSession s(assets, map, objects, "data/maps/map5-10.map");
        for (int i = 0; i < 40; ++i) {
            s.tick(ag::demonstration_input(s.hero().state().tick));
        }
        auto saved = s.save_progress();
        saved.total_stars = 99;
        saved.completed_levels = {"1-1", "5-9"};
        saved.shop_coins = 33000;
        saved.shop_tiers = {5, 4, 3, 2};
        const auto bytes = ag::encode_save(saved);
        check(bytes[8] == 3, "map5-10 save with shop state emits v3");
        const auto decoded = ag::decode_save(bytes);
        ag::LevelSession restored(assets, map, objects, "data/maps/map5-10.map");
        restored.restore_progress(decoded);
        check(restored.save_progress().map_path == "data/maps/map5-10.map",
              "map5-10 save/restore round-trip");
    }

    // 5. B8g2/B8g3 fixes: climb animations, modulate2x water caustics, and map1-2 rope clinging/ribbons
    {
        const ag::HeroAnimationSet anims(assets);
        for (const char* sec : {"stair", "v_rope", "h_rope", "d_rope"}) {
            check(!anims.clip(sec).path.empty(), "HeroAnimationSet loads climb section");
        }

        const auto map1 = ag::read_map(assets.read("data/maps/map1-1.map"), "data/maps/map1-1.map");
        const auto obj1 = ag::decode_object_scene(map1);
        const ag::LevelSession s1(assets, map1, obj1, "data/maps/map1-1.map");
        check(!s1.effects().water_caustics().empty(), "map1-1 has water caustics");
        const auto fx_quads = s1.effects().quads(ag::Camera(s1.effects().water_caustics().front().geometry[0],
                                                           s1.effects().water_caustics().front().geometry[1]));
        bool saw_modulate2x_caustic = false;
        for (const auto& aq : fx_quads) {
            if (aq.quad.modulate2x && !aq.quad.additive) saw_modulate2x_caustic = true;
        }
        check(saw_modulate2x_caustic, "water caustic quads render with modulate2x blending (0x435c70 drawMode 3)");

        const auto map2 = ag::read_map(assets.read("data/maps/map1-2.map"), "data/maps/map1-2.map");
        const auto obj2 = ag::decode_object_scene(map2);
        ag::LevelSession s2(assets, map2, obj2, "data/maps/map1-2.map");
        const ag::StairChain* rope = nullptr;
        for (const auto& st : s2.stairs()) {
            if (st.is_rope && st.nodes.size() >= 2) {
                rope = &st;
                break;
            }
        }
        check(rope != nullptr, "map1-2 has a rope chain");
        if (rope) {
            const auto node1_c = rope->nodes[1].center();
            ag::PortableSave pos_save = s2.save_progress();
            s2.restore_progress(pos_save);
            // Check rope ribbon quads at rope->nodes[1] camera: u=0..1 runs along segment, v=0..1 runs across 10 px width
            const auto rq = s2.quads(ag::Camera(node1_c.x, node1_c.y));
            bool saw_oriented_rope = false;
            for (const auto& aq : rq) {
                if (aq.original_index == rope->nodes[1].original_index) {
                    const float len_u = std::hypot(aq.quad.vertices[1].x - aq.quad.vertices[0].x,
                                                   aq.quad.vertices[1].y - aq.quad.vertices[0].y);
                    const float len_v = std::hypot(aq.quad.vertices[3].x - aq.quad.vertices[0].x,
                                                   aq.quad.vertices[3].y - aq.quad.vertices[0].y);
                    if (len_u > 12.0f && std::abs(len_v - 10.0f) < 1.0f) saw_oriented_rope = true;
                }
            }
            check(saw_oriented_rope, "map1-2 rope ribbon maps u=0..1 along segment and v=0..1 across 10px width");
            // Verify set_climbing + v_rope animation works both stationary (no set_speed(0) crash) and moving
            ag::HeroLevel hl(assets, map2, obj2.scene, "data/maps/map1-2.map");
            hl.set_climbing(true, true);
            hl.tick(ag::HeroInput{});
            const auto paused_phase = hl.animation().fixed_position();
            hl.tick(ag::HeroInput{});
            check(hl.state().climbing && hl.state().climbing_rope && hl.state().animation == "v_rope" &&
                      hl.animation().fixed_position() == paused_phase,
                  "stationary rope cling freezes animation without crashing");
            hl.tick(ag::HeroInput{0, false, false, false, -1});
            check(hl.state().climbing && hl.state().climbing_rope && hl.state().animation == "v_rope",
                  "hero climbs rope with v_rope animation without crashing");
            // B8g6: verify h_rope animation advances across ticks when drive_climb drives horizontal rope
            // instead of being overwritten to v_rope and reset to frame 0 every tick.
            hl.drive_climb({1.5f, 0.0f}, "h_rope", false, true);
            const auto h_start_pos = hl.animation().fixed_position();
            for (int t = 0; t < 15; ++t) {
                hl.tick(ag::HeroInput{1, false, false, false, 0},
                        [&](const ag::HeroState&, const ag::HeroAnimationClip&) {
                            hl.drive_climb({1.5f, 0.0f}, "h_rope", false, true);
                        });
            }
            check(hl.state().animation == "h_rope" && hl.animation().clip().section == "h_rope" &&
                      hl.animation().fixed_position() != h_start_pos && hl.animation().frame() > 0,
                  "horizontal rope traversal advances h_rope hand animation frames");
        }
        // B8g4: verify every map1-2 rope chain is spatially sorted (no stretched 480-640px segments)
        // and vertical rope pendulum updates bend/relax nodes cleanly.
        bool all_ropes_sorted = !s2.stairs().empty();
        for (const auto& st : s2.stairs()) {
            if (st.is_static_ladder) continue;
            for (std::size_t i = 1; i < st.nodes.size(); ++i) {
                const auto a = st.nodes[i - 1].center();
                const auto b = st.nodes[i].center();
                if (std::hypot(b.x - a.x, b.y - a.y) > 24.0f) {
                    all_ropes_sorted = false;
                }
            }
        }
        check(all_ropes_sorted, "map1-2 rope chains are spatially sorted by cFolder tag 48 (<=24px step)");
        if (rope) {
            ag::StairChain swing_rope = *rope;
            const auto anc = swing_rope.nodes.front().spawn_center();
            const float full_len = swing_rope.total_length;
            ag::update_stair_chain_held(swing_rope,
                {anc.x + std::sin(0.4f) * full_len, anc.y + std::cos(0.4f) * full_len}, full_len);
            check(swing_rope.nodes.back().center().x > swing_rope.nodes.front().center().x + 20.0f,
                  "held vertical rope bends right under positive pendulum angle");
            const float swung_x = swing_rope.nodes.back().center().x;
            for (int t = 0; t < 40; ++t) ag::tick_stair_chain(swing_rope);
            check(swing_rope.nodes.back().center().x < swung_x,
                  "released vertical rope swings back toward rest under pendulum damping");

            // B8g5: verify 0x41e010 edge-triggered pendulum inertia (holding Right does not swing indefinitely,
            // and rhythmic Left/Right pumping builds larger amplitude).
            const auto anchor = rope->nodes.front().spawn_center();
            const std::size_t mid_idx = rope->nodes.size() / 2;
            const auto mid_c = rope->nodes[mid_idx].spawn_center();
            ag::ObjectScene obj2_rope = obj2;
            for (auto& inst : obj2_rope.scene.instances) {
                if (inst.type == 1001) {
                    inst.geometry[0] = mid_c.x;
                    inst.geometry[1] = mid_c.y + 20.0f;
                    break;
                }
            }
            auto attach_at_mid = [&](ag::LevelSession& sess) {
                for (int t = 0; t < 5 && !sess.hero().state().climbing; ++t) {
                    sess.tick(ag::HeroInput{0, false, false, false, -1});
                }
                return sess.hero().state().climbing && sess.hero().state().climbing_rope;
            };
            ag::LevelSession s_hold(assets, map2, obj2_rope, "data/maps/map1-2.map");
            check(attach_at_mid(s_hold), "hero attaches to map1-2 vertical rope for inertia check");
            float hold_max_dx = 0.0f, hold_min_dx = 0.0f;
            for (int t = 0; t < 200; ++t) {
                s_hold.tick(ag::HeroInput{1, false, false, false, 0});
                const float dx = s_hold.hero().state().position.x - anchor.x;
                hold_max_dx = std::max(hold_max_dx, dx);
                hold_min_dx = std::min(hold_min_dx, dx);
            }
            check(s_hold.hero().state().climbing && hold_max_dx > 5.0f && hold_min_dx < -5.0f && hold_max_dx < 120.0f,
                  "holding Right on vertical rope swings out then swings back under pendulum inertia (0x41e010)");

            ag::LevelSession s_pump(assets, map2, obj2_rope, "data/maps/map1-2.map");
            check(attach_at_mid(s_pump), "hero attaches to map1-2 vertical rope for rhythmic pump check");
            float pump_max_abs_dx = 0.0f;
            float prev_x = s_pump.hero().state().position.x;
            for (int t = 0; t < 200; ++t) {
                const float cur_x = s_pump.hero().state().position.x;
                const int dir = (t % 25 == 0) ? ((cur_x >= prev_x) ? 1 : -1) : 0;
                prev_x = cur_x;
                s_pump.tick(ag::HeroInput{dir, false, false, false, 0});
                pump_max_abs_dx = std::max(pump_max_abs_dx, std::abs(s_pump.hero().state().position.x - anchor.x));
            }
            check(pump_max_abs_dx > hold_max_dx + 10.0f,
                  "rhythmic Left/Right taps build larger rope pendulum swing than holding a direction");
        }

        // B8g4: verify map1-3 enemy fishes actually move during normal Playing (EntrancePhase::Idle),
        // including both horizontal-patrol and vertical-bobbing-only fishes.
        const auto map3 = ag::read_map(assets.read("data/maps/map1-3.map"), "data/maps/map1-3.map");
        const auto obj3 = ag::decode_object_scene(map3);
        ag::LevelSession s3(assets, map3, obj3, "data/maps/map1-3.map");
        check(!s3.fish_warriors().empty(), "map1-3 has cFishWarrior enemies");
        std::vector<ag::CollisionVec> fish_init;
        fish_init.reserve(s3.fish_warriors().size());
        for (const auto& f : s3.fish_warriors()) fish_init.push_back(f.position);
        for (int t = 0; t < 120; ++t) s3.tick(ag::HeroInput{});
        int moved_x = 0, moved_y_only = 0;
        for (std::size_t i = 0; i < s3.fish_warriors().size(); ++i) {
            const auto& f = s3.fish_warriors()[i];
            if (f.spawn.distance != 0 && std::abs(f.position.x - fish_init[i].x) > 1.0f) ++moved_x;
            if (f.spawn.distance == 0 && f.spawn.bob_amp != 0 && std::abs(f.position.y - fish_init[i].y) > 1.0f) ++moved_y_only;
        }
        check(moved_x > 0, "map1-3 horizontal-patrol fishes move during SessionPhase::Playing");
        check(moved_y_only > 0, "map1-3 vertical-bobbing fishes move during SessionPhase::Playing");
    }
}
} // namespace

int main(int argc, char** argv) {
    try {
        unit_tests();
        if (argc > 1) {
            corpus_tests(argv[1]);
        }
        std::cout << "b8g regression checks=" << checks << " PASS\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
