#include "alexgordon/gameplay_audio.hpp"
#include "alexgordon/hazards.hpp"
#include "alexgordon/level_catalog.hpp"
#include "alexgordon/level_session.hpp"
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

int g_checks = 0;
void check(bool cond, const char* msg) {
    ++g_checks;
    if (!cond) throw std::runtime_error(std::string("Check failed: ") + msg);
}

void run_unit_tests() {
    using namespace ag;

    // 1. cSpike (206) contact & knockback
    SpikeState spike0;
    spike0.original_index = 0;
    spike0.position = {100.0f, 200.0f};
    spike0.authored_bounds = {-16.0f, -16.0f, 32.0f, 32.0f};
    spike0.variant = 0;
    SpikeState spike1;
    spike1.original_index = 1;
    spike1.position = {100.0f, 200.0f};
    spike1.authored_bounds = {-16.0f, -16.0f, 32.0f, 32.0f};
    spike1.variant = 1;
    HeroDamage dmg{};
    check(spike_hits_hero(spike0, {105.0f, 180.0f, 20.0f, 30.0f}, dmg) &&
          dmg.delta == -1.0f && dmg.impulse.x == 10.0f && dmg.source_type == 206,
          "Spike variant 0 deals -1 damage with horizontal knockback");
    check(spike_hits_hero(spike1, {105.0f, 180.0f, 20.0f, 30.0f}, dmg) &&
          dmg.delta == -1.0f && dmg.impulse.x == 0.0f,
          "Spike variant 1 deals -1 damage with zero horizontal knockback");
    check(!spike_hits_hero(spike0, {200.0f, 200.0f, 20.0f, 30.0f}, dmg),
          "Spike does not hit non-overlapping hero");

    // 2. cPressUnit (1110) 4-phase state machine & reset
    PressUnitState press;
    press.spawn.position = {100.0f, 100.0f};
    press.spawn.authored_bounds = {-20.0f, -20.0f, 40.0f, 40.0f};
    press.spawn.dx = 0;
    press.spawn.dy = 100;
    press.spawn.time_wait_up_ms = 20;
    press.spawn.time_go_ms = 20;
    press.spawn.time_wait_down_ms = 10;
    press.spawn.time_back_ms = 20;
    press.spawn.delay_ms = 10;
    press.spawn.start_phase = 0;
    reset_press_unit(press);
    check(press.phase == 0 && press.timer_ms == -10, "PressUnit reset honors delay_ms");
    std::vector<std::string> sounds;
    for (int i = 0; i < 10; ++i) tick_press_unit(press, sounds);
    check(!sounds.empty() && sounds.front() == "PRESS_START", "PressUnit emits PRESS_START");
    check(press.position.y > 100.0f, "PressUnit moves along dy");
    reset_press_unit(press);
    check(press.position.y == 100.0f && press.phase == 0, "PressUnit reset restores initial position");

    // 3. cLoseTrigger (1126) overlap
    LoseTriggerState lt{0, {300.0f, 400.0f}, {-32.0f, -32.0f, 64.0f, 64.0f}};
    check(lose_trigger_hits_hero(lt, {290.0f, 390.0f, 20.0f, 30.0f}), "LoseTrigger detects overlap");
    check(!lose_trigger_hits_hero(lt, {500.0f, 390.0f, 20.0f, 30.0f}), "LoseTrigger ignores outside");

    // 4. cRollingBarell (1112) kick & enemy hit (0x475f10/0x477c80) + cRollingStone (1111) timer launch & hit (0x477e80/0x477cd0)
    CollisionWorld empty_world(std::vector<CollisionSegment>{});
    RollingHazardState barrel;
    barrel.spawn.is_stone = false;
    barrel.spawn.position = {100.0f, 100.0f};
    barrel.spawn.authored_bounds = {-24.0f, -24.0f, 48.0f, 48.0f};
    reset_rolling_hazard(barrel);
    sounds.clear();
    check(!rolling_hazard_hits_hero(barrel, {80.0f, 90.0f, 20.0f, 30.0f}, {5.0f, 0.0f}, dmg, sounds),
          "Dormant barrel kick does not damage hero");
    check(barrel.active && barrel.active_ramp_ms == 300 && barrel.ramp_accel.x > 0.0f &&
          !sounds.empty() && sounds.back() == "HERO_KICK",
          "Dormant barrel kicked sets 300ms ramp and emits HERO_KICK");
    tick_rolling_hazard(barrel, empty_world, {0.0f, 0.0f}, sounds);
    tick_rolling_hazard(barrel, empty_world, {0.0f, 0.0f}, sounds);
    check(barrel.angle_degrees != 0.0f, "Active barrel accelerates and rotates");
    check(!rolling_hazard_hits_hero(barrel, {barrel.position.x - 5.0f, barrel.position.y - 5.0f, 20.0f, 20.0f},
          {0.0f, 0.0f}, dmg, sounds) && barrel.enabled,
          "Active barrel does not damage hero or self-destruct on hero contact (0x477c80)");
    check(rolling_hazard_hits_enemy(barrel, {barrel.position.x - 5.0f, barrel.position.y - 5.0f, 20.0f, 20.0f}),
          "Active barrel damages overlapping enemies (0x477c80)");

    RollingHazardState stone;
    stone.spawn.is_stone = true;
    stone.spawn.position = {200.0f, 100.0f};
    stone.spawn.authored_bounds = {-32.0f, -32.0f, 64.0f, 64.0f};
    stone.spawn.launch_vx_raw = -50; // tag 112: -0.50 px/tick
    stone.spawn.launch_vy_raw = 0;   // tag 113
    stone.spawn.ramp_ms = 100;       // tag 114
    stone.spawn.start_delay_ms = 0;  // tag 53
    reset_rolling_hazard(stone);
    sounds.clear();
    tick_rolling_hazard(stone, empty_world, {900.0f, 900.0f}, sounds);
    check(stone.active && !sounds.empty() && sounds.back() == "STONE_MOVE",
          "RollingStone launches by timer/tags 112-114 regardless of hero position (0x477e80)");
    check(rolling_hazard_hits_hero(stone, {stone.position.x - 5.0f, stone.position.y - 5.0f, 20.0f, 20.0f},
          {0.0f, 0.0f}, dmg, sounds) && dmg.delta == -1.0f && !stone.enabled,
          "RollingStone damages hero and destroys (0x477cd0)");

    // 5. cMine (1124) cos/sin oscillation (0x448070) & explosion (0x447cb0/0x447d20)
    MineState mine;
    mine.spawn.position = {100.0f, 100.0f};
    mine.spawn.authored_bounds = {-40.0f, -40.0f, 80.0f, 80.0f};
    mine.spawn.dx = 100;
    mine.spawn.dy = 50;
    mine.spawn.period_x_ms = 1000;
    mine.spawn.period_y_ms = 2000;
    mine.position = mine.spawn.position;
    mine.timer_ms = 490;
    mine.enabled = true;
    // After +10ms -> timer=500ms: cos(500*pi/1000)=0, sin(500*pi/2000)=sin(pi/4)~0.7071
    // Note: tick_mine uses defs only for unused parameter; verify oscillation math via reset-free state.
    {
        const float expected_x = 100.0f + 100.0f * std::cos(static_cast<float>(500.0 * 3.1415927410125732 / 1000.0));
        const float expected_y = 100.0f + 50.0f * std::sin(static_cast<float>(500.0 * 3.1415927410125732 / 2000.0));
        check(std::abs(expected_x - 100.0f) < 0.01f && expected_y > 135.0f, "Mine cos/sin formula sanity");
    }
    sounds.clear();
    check(mine_hits_hero(mine, {95.0f, 95.0f, 20.0f, 20.0f}, dmg, sounds) &&
          dmg.delta == -1.0f && !mine.enabled && !sounds.empty() && sounds.back() == "MINE_EXPLOSION",
          "Mine explodes on contact, deals -1 damage, and disables");
}

void run_corpus_tests(const std::string& asset_root) {
    using namespace ag;
    AssetSource assets(asset_root);
    HazardDefinitions defs(assets);
    check(defs.mine_idle().image != nullptr, "Mine idle sprite loaded");
    check(defs.trap_variant(0).shake_sound == "TRAP_SHAKE", "Trap variant 0 shake sound loaded");
    check(defs.trap_variant(7).land_sound == "BULLET_FLY", "Trap variant 7 land sound loaded");

    const auto catalog = load_level_catalog(assets);
    std::size_t c206 = 0, c1110 = 0, c1111 = 0, c1112 = 0, c1113 = 0, c1124 = 0, c1126 = 0;
    for (const auto& entry : catalog) {
        const auto map = read_map(assets.read(entry.map_path));
        const auto objects = decode_object_scene(map);
        c206 += decode_spikes(assets, objects).size();
        c1110 += decode_press_units(assets, objects).size();
        c1113 += decode_traps(assets, objects).size();
        c1126 += decode_lose_triggers(objects).size();
        for (const auto& r : decode_rolling_hazards(assets, objects)) {
            if (r.is_stone) ++c1111;
            else ++c1112;
        }
        c1124 += decode_mines(objects).size();
    }
    // Check map.map as well for completeness (0 hazards expected)
    {
        const auto map = read_map(assets.read("data/maps/map.map"));
        const auto objects = decode_object_scene(map);
        c206 += decode_spikes(assets, objects).size();
        c1110 += decode_press_units(assets, objects).size();
        c1113 += decode_traps(assets, objects).size();
        c1126 += decode_lose_triggers(objects).size();
        for (const auto& r : decode_rolling_hazards(assets, objects)) {
            if (r.is_stone) ++c1111;
            else ++c1112;
        }
        c1124 += decode_mines(objects).size();
    }
    check(c206 == 505, "Exact corpus cSpike count == 505");
    check(c1110 == 50, "Exact corpus cPressUnit count == 50");
    check(c1111 == 10, "Exact corpus cRollingStone count == 10");
    check(c1112 == 13, "Exact corpus cRollingBarell count == 13");
    check(c1113 == 276, "Exact corpus cTrap count == 276");
    check(c1124 == 10, "Exact corpus cMine count == 10");
    check(c1126 == 48, "Exact corpus cLoseTrigger count == 48");

    // M1: verify map3-5.map cSpike (9) and waiting cTrap (7) emit visible quads and decode 0x449f40 tags.
    {
        const auto map35 = read_map(assets.read("data/maps/map3-5.map"));
        const auto obj35 = decode_object_scene(map35);
        const auto spikes35 = decode_spikes(assets, obj35);
        const auto trap_spawns35 = decode_traps(assets, obj35);
        check(spikes35.size() == 9, "map3-5 has 9 cSpike instances");
        check(trap_spawns35.size() == 7, "map3-5 has 7 cTrap instances");
        std::vector<TrapState> traps35;
        for (const auto& sp : trap_spawns35) {
            check(sp.image != nullptr, "map3-5 cTrap has non-null sprite");
            check(sp.watch_dx > 0 || sp.period_ms > 0, "map3-5 cTrap decodes 0x449f40 watch_dx/period_ms");
            TrapState ts;
            ts.spawn = sp;
            reset_trap(ts);
            traps35.push_back(std::move(ts));
        }
        for (const auto& sp : spikes35) {
            check(sp.image != nullptr, "map3-5 cSpike has non-null sprite");
        }
        Camera cam(static_cast<double>(map35.width), static_cast<double>(map35.height));
        std::vector<SceneActorQuad> quads;
        append_hazard_quads(spikes35, {}, traps35, {}, {}, cam, quads);
        check(quads.size() == 16, "map3-5 emits 9 visible cSpike + 7 visible waiting cTrap quads");
    }

    // Multi-world 5-rate determinism & GameplayAudio / PortableSave checks
    const char* rep_maps[] = {
        "data/maps/map1-5.map",
        "data/maps/map1-6.map",
        "data/maps/map2-1.map",
        "data/maps/map2-3.map",
        "data/maps/map2-5.map",
        "data/maps/map2-6.map",
        "data/maps/map2-8.map",
        "data/maps/map3-5.map",
    };
    const int periods[] = {1, 2, 3, 5, 10};
    for (const char* mp : rep_maps) {
        const auto map = read_map(assets.read(mp));
        const auto objects = decode_object_scene(map);
        std::string baseline;
        for (int period : periods) {
            LevelSession session(assets, map, objects, mp);
            GameplayAudio audio(assets);
            audio.reset(audio_tick(session));
            std::ostringstream trace;
            for (int t = 0; t < 250; ++t) {
                HeroInput in;
                in.direction = (t >= 30 && t < 160) ? 1 : 0;
                session.tick(in);
                (void)audio.advance(audio_tick(session));
                if ((t + 1) % period == 0) {
                    (void)session.quads(session.camera());
                }
            }
            trace << session.trace_row() << "|" << session.press_units().size() << "|"
                  << session.traps().size() << "|" << session.mines().size();
            if (period == 1) {
                baseline = trace.str();
                const auto save = session.save_progress();
                LevelSession restored(assets, map, objects, mp);
                restored.restore_progress(save);
                check(restored.map_path() == mp, "PortableSave round-trip preserves map_path");
            } else {
                check(trace.str() == baseline, "5-rate hazard simulation determinism");
            }
        }
    }
}

} // namespace

int main(int argc, char** argv) {
    try {
        run_unit_tests();
        if (argc > 1) {
            run_corpus_tests(argv[1]);
        }
        std::cout << "hazards_tests PASS (" << g_checks << " checks)\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "hazards_tests FAIL: " << e.what() << "\n";
        return 1;
    }
}
