#include "alexgordon/level_catalog.hpp"
#include "alexgordon/level_session.hpp"
#include "alexgordon/platforms.hpp"
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
int g_checks = 0;

void check(bool ok, const char* msg) {
    ++g_checks;
    if (!ok) throw std::runtime_error(std::string("Check failed: ") + msg);
}

void test_elevator_unit() {
    ag::ElevatorState e;
    e.spawn.position = {100.f, 200.f};
    e.spawn.authored_bounds = {-50.f, -15.f, 100.f, 30.f};
    e.spawn.dx = 100;
    e.spawn.dy = -40;
    e.spawn.move_ms = 1000;
    e.spawn.pause_ms = 200;
    e.spawn.wait_for_hero = true;
    e.spawn.sag_y = 10;
    e.spawn.sag_ticks = 5;
    e.spawn.easing_percent = 100;
    e.spawn.base_alpha = 255;

    ag::reset_elevator(e);
    check(e.phase == 0, "elevator starts waiting for hero");

    std::vector<std::string> sounds;
    ag::tick_elevator(e, sounds);
    check(e.phase == 0 && e.delta.x == 0.f && e.delta.y == 0.f, "elevator stays idle until hero steps on");

    e.hero_on = true;
    ag::tick_elevator(e, sounds);
    check(e.phase == 2, "elevator enters start pause when hero steps on");
    check(e.delta.y > 0.f, "elevator sags downward under hero");

    for (int i = 0; i < 5; ++i) ag::tick_elevator(e, sounds);
    check(e.phase == 1, "elevator transitions to moving phase");

    bool saw_start = false, saw_finish = false, reached_end = false;
    for (int i = 0; i < 110; ++i) {
        ag::tick_elevator(e, sounds);
        for (const auto& s : sounds) {
            if (s == "ELEVATOR_START") saw_start = true;
            if (s == "ELEVATOR_FINISH") saw_finish = true;
        }
        sounds.clear();
        if (e.phase == 3) {
            reached_end = std::abs(e.position.x - 200.f) < 1e-3f && std::abs(e.position.y - 160.f) < 1e-3f;
            break;
        }
    }
    check(saw_start && saw_finish, "elevator emits start and finish sounds");
    check(reached_end, "elevator reaches target endpoint");

    ag::reset_elevator(e);
    e.spawn.wait_for_hero = true;
    ag::reset_elevator(e);
    check(e.position.x == 100.f && e.position.y == 200.f, "elevator resets position");
}

void test_fall_surface_unit() {
    ag::FallSurfaceState f;
    f.spawn.position = {300.f, 400.f};
    f.spawn.authored_bounds = {-64.f, -16.f, 128.f, 32.f};
    f.spawn.shake_x = 100;
    f.spawn.shake_y = 100;
    f.spawn.delay_ms = 50;

    ag::reset_fall_surface(f);
    check(f.solid && f.visible && f.phase == ag::FallSurfacePhase::Idle, "fall surface starts idle and solid");

    std::string snd;
    check(ag::trigger_fall_surface(f, snd) && snd == "SHAKE_PLATE", "trigger_fall_surface emits SHAKE_PLATE");
    check(!ag::trigger_fall_surface(f, snd), "trigger_fall_surface ignores duplicate trigger");

    std::uint32_t rng = 1;
    bool fell = false;
    for (int i = 0; i < 10; ++i) {
        ag::tick_fall_surface(f, 1000.f, rng, snd);
        if (snd == "FALL_PLATE") fell = true;
    }
    check(fell && f.phase == ag::FallSurfacePhase::Falling && !f.solid, "fall surface drops and loses solidity");

    for (int i = 0; i < 200; ++i) {
        ag::tick_fall_surface(f, 1000.f, rng, snd);
    }
    check(f.phase == ag::FallSurfacePhase::Gone && !f.visible, "fall surface hides after leaving map");

    for (int i = 0; i < 510; ++i) {
        ag::tick_fall_surface(f, 1000.f, rng, snd);
    }
    check(f.phase == ag::FallSurfacePhase::Idle && f.solid && f.visible && f.position.y == 400.f,
          "fall surface respawns after 5000ms");
}

void test_destroy_surface_unit() {
    ag::DestroySurfaceGroup g;
    g.folder_index = 42;
    g.tiles.push_back({10, 42, 0, {0.f, 0.f}, {-32.f, -24.f, 64.f, 48.f}, nullptr, 0});
    ag::reset_destroy_surface_group(g);

    std::string snd;
    bool destroyed_snd = false;
    for (int hit = 0; hit < 3; ++hit) {
        check(ag::hit_destroy_surface_group(g, snd) && snd == "BREAK_SURFACE", "hit emits BREAK_SURFACE");
        for (int t = 0; t < 20; ++t) {
            ag::tick_destroy_surface_group(g, snd);
            if (snd == "DESTROY_SURFACE") destroyed_snd = true;
        }
    }
    for (int t = 0; t < 60; ++t) {
        ag::tick_destroy_surface_group(g, snd);
        if (snd == "DESTROY_SURFACE") destroyed_snd = true;
    }
    check(g.destroyed && destroyed_snd, "3 hits destroy surface group and emit DESTROY_SURFACE");
}

void test_hero_launch_and_climb_unit() {
    ag::HeroSimulation hero({0.f, 0.f});
    check(hero.launch({2.5f, -4.0f}, 200), "hero launch succeeds");
    check(hero.state().velocity.x == 2.5f && hero.state().velocity.y == -4.0f && hero.state().boost_remaining == 19,
          "hero launch sets 2D impulse and boost ticks");

    hero.set_climbing(true, false);
    check(hero.state().climbing && !hero.state().climbing_rope, "hero enters ladder climb");
    ag::HeroInput up;
    up.vertical = -1;
    hero.movement(up);
    check(hero.state().velocity.y == -2.5f && hero.state().animation == "stair", "hero climbs upward with stair clip");

    ag::HeroInput jump;
    jump.jump = true;
    hero.movement(jump);
    check(!hero.state().climbing && hero.state().jumping && hero.state().velocity.y == -3.0f,
          "jump detaches from stair");
}

void test_stair_chain_unit() {
    ag::StairChain chain;
    chain.is_rope = true;
    chain.angle = 0.5f;
    chain.angular_vel = 0.1f;
    ag::tick_stair_chain(chain);
    check(chain.angular_vel < 0.1f && chain.angle != 0.5f, "rope pendulum damps");
}

void test_corpus(const std::string& root) {
    ag::AssetSource assets(root);
    const std::filesystem::path maps_dir = std::filesystem::path(root) / "data" / "maps";

    std::size_t c208 = 0, c209 = 0, c1101 = 0, c1102 = 0, c1109 = 0, c1116 = 0, c1117 = 0;
    for (const auto& entry : std::filesystem::directory_iterator(maps_dir)) {
        if (entry.path().extension() != ".map") continue;
        const std::string rel = std::string("data/maps/") + entry.path().filename().string();
        const auto map = ag::read_map(assets.read(rel), rel);
        const auto obj = ag::decode_object_scene(map);
        std::shared_ptr<const ag::Image> crack;
        for (const auto& g : ag::decode_destroy_surfaces(assets, obj, crack)) c208 += g.tiles.size();
        c209 += ag::decode_jumpad_back_spawns(assets, obj).size();
        c1101 += ag::decode_elevator_spawns(assets, obj).size();
        c1102 += ag::decode_jumpad_spawns(assets, obj).size();
        for (const auto& ch : ag::decode_stair_chains(assets, obj)) c1109 += ch.nodes.size();
        c1116 += ag::decode_box_spawns(assets, obj).size();
        c1117 += ag::decode_fall_surface_spawns(assets, obj).size();
    }
    check(c208 == 103, "corpus cDestroySurface count == 103");
    check(c209 == 21, "corpus cJumpadBack count == 21");
    check(c1101 == 194, "corpus cElevator count == 194");
    check(c1102 == 328, "corpus cJumpad count == 328");
    check(c1109 == 6999, "corpus cStair count == 6999");
    check(c1116 == 722, "corpus cBox count == 722");
    check(c1117 == 183, "corpus cFallSurface count == 183");

    // Step representative B8c1 maps across 5 tick rates for determinism
    for (const char* rel : {"data/maps/map1-2.map", "data/maps/map1-3.map", "data/maps/map1-4.map",
                            "data/maps/map1-5.map", "data/maps/map4-7.map", "data/maps/map5-4.map"}) {
        const auto map = ag::read_map(assets.read(rel), rel);
        const auto obj = ag::decode_object_scene(map);
        std::string baseline;
        for (std::uint64_t step_ns : {std::uint64_t{10000000}, std::uint64_t{16666667}, std::uint64_t{33333333},
                                      std::uint64_t{7000000}, std::uint64_t{25000000}}) {
            ag::LevelSession session(assets, map, obj, rel);
            ag::SimulationClock clock;
            std::uint64_t total_ticks = 0;
            while (total_ticks < 200) {
                const auto ticks = clock.advance(step_ns);
                for (std::uint64_t t = 0; t < ticks && total_ticks < 200; ++t, ++total_ticks) {
                    session.tick(ag::demonstration_input(total_ticks));
                }
            }
            const auto row = session.trace_row();
            if (baseline.empty()) baseline = row;
            else check(row == baseline, rel);
            check(!session.quads(session.camera()).empty(), "session produces quads");
        }
    }
}
} // namespace

int main(int argc, char** argv) {
    try {
        test_elevator_unit();
        test_fall_surface_unit();
        test_destroy_surface_unit();
        test_hero_launch_and_climb_unit();
        test_stair_chain_unit();
        if (argc >= 2) {
            test_corpus(argv[1]);
        }
        std::cout << "platforms_tests: " << g_checks << " checks passed\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
}
