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

    // M3: reset_elevator preserves spawn.wait_for_hero without manual mutation.
    ag::reset_elevator(e);
    check(e.phase == 0 && e.waiting_for_hero && e.spawn.wait_for_hero &&
              e.position.x == 100.f && e.position.y == 200.f,
          "elevator resets position and wait_for_hero cleanly");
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

    // B8g playtest bug 3: CollisionWorld disables fragile surface WRF segments on break and restores on reset.
    ag::CollisionWorld world({
        {{100.f, 300.f}, {164.f, 300.f}, 0.f, 0x09, 0}, // fragile segment inside [100..164, 300..348]
        {{0.f, 300.f}, {100.f, 300.f}, 0.f, 0x03, 1},   // adjacent permanent floor segment
    });
    const ag::CollisionBounds hero_box{-16.f, -48.f, 32.f, 48.f};
    const auto before = world.solve({132.f, 298.f}, {0.f, 5.f}, hero_box, 0x60);
    check(!before.contacts.empty() && before.grounded, "fragile segment blocks hero before break");
    const auto disabled = world.disable_segments_in_bounds({100.f, 300.f, 64.f, 48.f}, 6.f);
    check(disabled == 1u, "only fragile segment inside bounds is disabled, not adjacent permanent floor");
    const auto after = world.solve({132.f, 298.f}, {0.f, 5.f}, hero_box, 0x60);
    check(after.contacts.empty() && !after.grounded, "hero falls through broken fragile surface");
    const auto adj = world.solve({50.f, 298.f}, {0.f, 5.f}, hero_box, 0x60);
    check(!adj.contacts.empty() && adj.grounded, "adjacent permanent floor remains solid");
    world.reset_segment_flags();
    const auto restored = world.solve({132.f, 298.f}, {0.f, 5.f}, hero_box, 0x60);
    check(!restored.contacts.empty() && restored.grounded, "reset_segment_flags restores fragile floor");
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

    // M3: 0x41ed40 horizontal rope V-shape pin + 0x4757c0 relaxation
    ag::StairChain hrope;
    hrope.is_rope = false;
    hrope.is_static_ladder = false;
    for (int i = 0; i < 5; ++i) {
        ag::StairNode n;
        n.spawn_position = {static_cast<float>(i * 20), 100.0f};
        n.position = n.spawn_position;
        n.authored_bounds = {-8.f, -8.f, 16.f, 16.f};
        hrope.nodes.push_back(n);
    }
    ag::reset_stair_chain(hrope);
    ag::update_stair_chain_held(hrope, {40.0f, 130.0f}, 40.0f);
    check(hrope.nodes[2].held && std::abs(hrope.nodes[2].center().y - 130.0f) < 0.5f,
          "horizontal rope midpoint pins to hero hand (0x41ed40)");
    check(std::abs(hrope.nodes[1].center().y - 115.0f) < 0.5f,
          "horizontal rope interior node linearly interpolates V-shape");
    ag::tick_stair_chain(hrope); // clears held flags
    check(!hrope.nodes[2].held, "tick_stair_chain clears held flag on first pass");
    ag::tick_stair_chain(hrope); // relaxes toward spawn y
    check(hrope.nodes[2].center().y < 130.0f, "released horizontal rope relaxes upward");
}

void test_box_drops_unit() {
    std::uint32_t mrng = 42u, krng = 7u;
    const auto drops = ag::spawn_box_drops({100.f, 200.f}, 3, 4.0f, mrng, krng);
    check(drops.size() >= 5 && drops.size() <= 9, "cBox spawns 5..9 drops (0x456420)");
    for (const auto& d : drops) {
        check(std::isfinite(d.velocity.x) && std::isfinite(d.velocity.y), "box drop velocities finite");
        check(d.velocity.y <= 0.0f, "box drops launch upward");
    }
}

void test_jumpad_unit(const std::string& root) {
    ag::AssetSource assets(root);
    ag::JumpadDefinitions defs(assets);

    // Sphere jumpad (variant 10 = ice_sphere.ini)
    ag::JumpadState sp;
    sp.spawn.position = {200.f, 200.f};
    sp.spawn.authored_bounds = {-20.f, -20.f, 40.f, 40.f};
    sp.spawn.vx0 = 0.0f;
    sp.spawn.vy0 = -5.0f;
    sp.spawn.boost_ms = 500;
    sp.spawn.variant = 10;
    ag::reset_jumpad(sp, defs);

    ag::CollisionVec imp{};
    unsigned bms = 0;
    std::string snd;
    // Bottom hemisphere contact: squish only, no launch
    check(!ag::trigger_jumpad(sp, defs, {200.f, 240.f}, imp, bms, snd),
          "sphere jumpad bottom hemisphere does not launch hero downward");
    check(sp.cooldown_ms > 0, "sphere jumpad bottom hemisphere triggers squish cooldown");

    ag::reset_jumpad(sp, defs);
    // Top-right hemisphere contact: launches hero upward-right
    check(ag::trigger_jumpad(sp, defs, {220.f, 180.f}, imp, bms, snd),
          "sphere jumpad top hemisphere launches hero");
    check(imp.x > 0.0f && imp.y < 0.0f && bms == 500u,
          "sphere jumpad rotates impulse away from center");
    ag::tick_jumpad(sp, defs);
    const bool any_deform = (sp.vertex_offsets[0].x != 0.0f || sp.vertex_offsets[0].y != 0.0f);
    check(any_deform, "active jumpad computes vertex deform/offset deltas (0x4710b0)");

    // B8g playtest bug 2: Non-sphere jumpad (variant 0 = island_ground.ini) feet-landing gate.
    ag::JumpadState pad;
    pad.spawn.position = {200.f, 300.f};
    pad.spawn.authored_bounds = {-32.f, -64.f, 64.f, 64.f}; // world box: x=[168..232], y=[236..300]
    pad.spawn.vx1 = 0.0f;
    pad.spawn.vy1 = -10.0f;
    pad.spawn.boost_ms = 400;
    pad.spawn.variant = 0;
    ag::reset_jumpad(pad, defs);

    // Side/lower-body overlap (feet at y=300, bottom of jumpad pedestal): must NOT trigger.
    check(!ag::jumpad_hero_can_trigger(pad, defs, 180.f, 240.f, 210.f, 300.f, 0.0f, true),
          "non-sphere jumpad rejects side/lower-body proximity");
    // Rising upward through upper surface (vy < 0): must NOT trigger.
    check(!ag::jumpad_hero_can_trigger(pad, defs, 180.f, 180.f, 210.f, 244.f, -3.0f, true),
          "non-sphere jumpad rejects rising hero");
    // Climbing/dying hero: must NOT trigger.
    check(!ag::jumpad_hero_can_trigger(pad, defs, 180.f, 180.f, 210.f, 244.f, 2.0f, false),
          "non-sphere jumpad rejects hero that cannot bounce");
    // Descending with feet landing on upper surface (hy1=242 in [234..260]): MUST trigger.
    check(ag::jumpad_hero_can_trigger(pad, defs, 180.f, 182.f, 210.f, 242.f, 2.5f, true),
          "non-sphere jumpad triggers when feet land on upper surface");
    // Sphere jumpad still accepts full AABB overlap (hemisphere check in trigger_jumpad).
    check(ag::jumpad_hero_can_trigger(sp, defs, 190.f, 200.f, 210.f, 235.f, -2.0f, true),
          "sphere jumpad accepts full overlap for hemisphere test");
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
        test_box_drops_unit();
        if (argc >= 2) {
            test_jumpad_unit(argv[1]);
            test_corpus(argv[1]);
        }
        std::cout << "platforms_tests: " << g_checks << " checks passed\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
}
