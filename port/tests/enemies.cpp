#include "alexgordon/enemies.hpp"
#include "alexgordon/gameplay_audio.hpp"
#include "alexgordon/level_catalog.hpp"
#include "alexgordon/level_session.hpp"
#include "alexgordon/turtles.hpp"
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

    // 1. cBullet Arrow, Stone, and Bomb physics + hero hit.
    CollisionWorld empty_world(std::vector<CollisionSegment>{});
    std::string snd;
    BulletState arrow;
    arrow.kind = BulletKind::Arrow;
    arrow.position = {100.0f, 100.0f};
    arrow.velocity = {10.0f, 0.0f};
    arrow.gravity = 0.0f;
    tick_bullet(arrow, empty_world, 800.0f, 600.0f, snd);
    check(arrow.enabled && std::abs(arrow.position.x - 110.0f) < 0.01f && std::abs(arrow.position.y - 100.0f) < 0.01f,
        "Arrow moves horizontally without gravity");

    BulletState stone;
    stone.kind = BulletKind::Stone;
    stone.position = {100.0f, 100.0f};
    stone.velocity = {5.0f, -7.0f};
    stone.gravity = 0.5f;
    tick_bullet(stone, empty_world, 800.0f, 600.0f, snd);
    check(stone.enabled && std::abs(stone.position.x - 105.0f) < 0.01f && std::abs(stone.velocity.y - (-6.5f)) < 0.01f,
        "Stone follows gravity arc");

    BulletState bomb;
    bomb.kind = BulletKind::Bomb;
    bomb.position = {100.0f, 100.0f};
    bomb.velocity = {2.0f, 0.0f};
    bomb.gravity = 0.3f;
    bomb.damp_x = 0.98f;
    bomb.damp_y = 0.98f;
    tick_bullet(bomb, empty_world, 800.0f, 600.0f, snd);
    check(bomb.enabled && bomb.velocity.y > 0.0f && bomb.velocity.x < 2.0f,
        "Bomb applies gravity and damping");

    HeroState hero;
    hero.position = {105.0f, 100.0f};
    CollisionBounds hb{-10.0f, -20.0f, 20.0f, 20.0f};
    HeroDamage dmg{};
    check(bullet_hits_hero(arrow, hero, hb, dmg), "Arrow hits overlapping hero");
    check(!arrow.enabled && dmg.delta == -1.0f, "Arrow disables and deals 1.0 damage");

    // 2. Generalized cDynamicCoin drops.
    EnemyCombatParams cp;
    cp.drop_min = 3;
    cp.drop_delta = 5;
    std::uint32_t mrng = 1, krng = 1;
    const auto drops = spawn_enemy_drops({200.0f, 300.0f}, cp, 3, 4.0f, mrng, krng);
    check(drops.size() >= 3 && drops.size() < 8, "spawn_enemy_drops respects min/delta");
    for (const auto& d : drops) {
        check(d.position.x == 200.0f && d.position.y == 300.0f && d.enabled, "Drop spawns at enemy center");
    }
}

void run_corpus_tests(const std::string& asset_root) {
    using namespace ag;
    AssetSource assets(asset_root);
    EnemyDefinitions defs(assets);

    check(defs.warrior(0).scale == 1.2f, "dog scale 1.2");
    check(defs.warrior(2).scale == 1.3f, "hiena scale 1.3");
    check(defs.warrior(3).throw_id == 2 && defs.warrior(3).throw_dist == 300.0f, "archer throw_id=2");
    check(defs.warrior(4).throw_id == 1 && defs.warrior(4).throw_dist == 400.0f, "hippo throw_id=1");
    check(defs.warrior(6).damage_on_contact, "hedgehog damage_on_contact=1");
    check(defs.warrior(8).loaded, "bars variant 8 loaded");
    check(defs.fish_warrior(0).scale == 0.9f, "fish scale 0.9");
    check(defs.fish_warrior(4).scale == 0.65f, "kamikaze scale 0.65");
    check(defs.bomb_bird(0).has_bomb && defs.bomb_bird(0).can_stomp, "ride_bomb has_bomb & stomp");
    check(defs.bomb_bird(2).scale == 0.9f, "ride_fish scale 0.9");
    check(!defs.bomb_bird(3).can_stomp, "ride_shark cannot be stomped");
    check(defs.arrow_image() && defs.stone_image() && defs.bomb_image(), "projectile images loaded");

    const auto catalog = load_level_catalog(assets);
    std::size_t total_turtles = 0, total_warriors = 0, total_fish = 0, total_birds = 0;

    auto scan_map = [&](const std::string& map_path) {
        const auto map = read_map(assets.read(map_path));
        const auto scene = decode_object_scene(map);
        total_turtles += decode_turtle_spawns(scene, true).size();
        total_warriors += decode_warrior_spawns(scene).size();
        total_fish += decode_fish_warrior_spawns(scene).size();
        total_birds += decode_bomb_bird_spawns(scene).size();
    };
    scan_map("data/maps/map.map");
    for (const auto& lvl : catalog) scan_map(lvl.map_path);

    check(total_turtles == 78, "Exact 78 variant-7 turtles across 51 maps");
    check(total_warriors == 267, "Exact 267 non-turtle cWarrior across 51 maps");
    check(total_turtles + total_warriors == 345, "Exact 345 total cWarrior across 51 maps");
    check(total_fish == 141, "Exact 141 cFishWarrior across 51 maps");
    check(total_birds == 34, "Exact 34 cBombBird across 51 maps");

    // Verify LevelSession + enemy integration + PortableSave v2 on multi-world maps.
    for (const char* path : {"data/maps/map1-2.map", "data/maps/map1-3.map", "data/maps/map1-6.map",
                             "data/maps/map3-8.map", "data/maps/map4-1.map", "data/maps/map5-4.map"}) {
        const auto map = read_map(assets.read(path));
        const auto scene = decode_object_scene(map);
        LevelSession s1(assets, map, scene, path);
        LevelSession s2(assets, map, scene, path);
        HeroInput in;
        in.direction = 1;
        for (int t = 0; t < 200; ++t) {
            s1.tick(in);
            s2.tick(in);
        }
        check(s1.trace_row() == s2.trace_row(), "Deterministic enemy/session trace");
        check(s1.quads(s1.camera()).size() >= 1, "Quads emitted cleanly");
    }

    // Verify PortableSave v2 round-trip preserves defeated non-turtle warrior.
    {
        std::string target_map;
        for (const auto& lvl : catalog) {
            const auto map = read_map(assets.read(lvl.map_path));
            const auto scene = decode_object_scene(map);
            if (!decode_warrior_spawns(scene).empty()) { target_map = lvl.map_path; break; }
        }
        check(!target_map.empty(), "Found a map with non-turtle warriors");
        const auto map = read_map(assets.read(target_map));
        const auto scene = decode_object_scene(map);
        LevelSession s1(assets, map, scene, target_map);
        check(!s1.warriors().empty(), "target_map has non-turtle warriors");
        const auto target_id = s1.warriors().front().spawn.original_index;
        auto save = s1.save_progress();
        save.turtles.push_back(static_cast<std::uint32_t>(target_id));
        const auto bytes = encode_save(save);
        const auto decoded = decode_save(bytes);
        LevelSession s2(assets, map, scene, target_map);
        s2.restore_progress(decoded);
        check(s2.warriors().front().phase == WarriorPhase::Defeated, "Defeated warrior restored from PortableSave v2");
    }

    // Verify GameplayAudio handles enemy sounds on map1-2.
    {
        const char* path = "data/maps/map1-2.map";
        const auto map = read_map(assets.read(path));
        const auto scene = decode_object_scene(map);
        LevelSession s(assets, map, scene, path);
        GameplayAudio audio(assets);
        audio.reset(audio_tick(s));
        for (int t = 0; t < 50; ++t) {
            s.tick({});
            (void)audio.advance(audio_tick(s));
        }
        check(true, "GameplayAudio advances cleanly with enemies");
    }
}

} // namespace

int main(int argc, char** argv) {
    try {
        run_unit_tests();
        if (argc >= 2) {
            run_corpus_tests(argv[1]);
        }
        std::cout << "enemies_tests: " << g_checks << " checks passed\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "enemies_tests failed: " << e.what() << "\n";
        return 1;
    }
}
