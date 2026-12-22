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

    check(defs.warrior(0).scale == 1.2f && defs.warrior(0).run_dist == 200.0f && defs.warrior(0).run.has_value(),
          "dog scale 1.2, run_dist 200, run clip loaded");
    check(defs.warrior(2).scale == 1.3f && defs.warrior(2).attack_delta == 30.0f, "hiena scale 1.3, attack_delta 30");
    check(defs.warrior(3).throw_id == 2 && defs.warrior(3).throw_dist == 300.0f && defs.warrior(3).throw_rapid == 1,
          "archer throw_id=2, throw_rapid=1");
    check(defs.warrior(4).throw_id == 1 && defs.warrior(4).throw_dist == 400.0f && defs.warrior(4).throw_rapid == 3,
          "hippo throw_id=1, throw_rapid=3");
    check(defs.warrior(5).damage_power == 0.0f && defs.warrior(5).melee_vel_x == 20.0f,
          "beaver knockback-only melee params");
    check(defs.warrior(6).damage_on_contact && defs.warrior(6).max_attack_velocity == 2.7f,
          "hedgehog damage_on_contact=1 and rolling attack velocity");
    check(defs.warrior(8).loaded && defs.warrior(8).attack_imp_y < 0.0f && defs.warrior(8).hit_prefix.has_value(),
          "bars variant 8 leap impulse and hit_prefix loaded");
    check(defs.fish_warrior(0).scale == 0.9f && defs.fish_warrior(0).velocity_x > 0.0f, "fish scale 0.9");
    check(defs.fish_warrior(3).damage_on_jump, "jump_fish damage_on_jump=1");
    check(defs.fish_warrior(4).scale == 0.65f && defs.fish_warrior(4).terrain_expl, "kamikaze scale 0.65 & terrain_expl");

    // M2: verify binary 17-state cWarrior transitions (dog sleep -> wake -> run -> melee hit; hippo rapid throw).
    {
        CollisionSegment floor{{0.0f, 300.0f}, {600.0f, 300.0f}, 0.0f, 0x03, 0};
        CollisionWorld flat_world(std::vector<CollisionSegment>{floor});
        WarriorEnemyState dog;
        dog.spawn.variant = 0;
        dog.spawn.position = {200.0f, 300.0f};
        dog.spawn.distance = 150;
        std::uint32_t rng = 1;
        reset_warrior(dog, defs, flat_world, rng);
        check(dog.phase == WarriorPhase::Sleep && dog.asleep_flag, "dog starts asleep when watch_dist>0");

        HeroState hero;
        hero.position = {320.0f, 300.0f};
        CollisionBounds hb{-20.0f, -60.0f, 40.0f, 60.0f};
        std::vector<BulletState> bullets;
        bool saw_run = false, saw_melee = false;
        for (int t = 0; t < 250; ++t) {
            bool mhit = false;
            HeroDamage mdmg{};
            std::string snd;
            tick_warrior(dog, defs, flat_world, hero, hb, 600.0f, rng, bullets, mhit, mdmg, snd);
            if (dog.phase == WarriorPhase::Run) saw_run = true;
            if (mhit) saw_melee = true;
        }
        check(saw_run, "dog wakes from sleep and enters Run chase state (0x44f080 case 5)");
        check(saw_melee, "dog closes distance and delivers direct melee hit (0x44ad30)");

        WarriorEnemyState hippo;
        hippo.spawn.variant = 4;
        hippo.spawn.position = {100.0f, 300.0f};
        hippo.spawn.distance = 100;
        hippo.spawn.idle_ms = 50;
        reset_warrior(hippo, defs, flat_world, rng);
        hero.position = {400.0f, 300.0f};
        bullets.clear();
        for (int t = 0; t < 300; ++t) {
            bool mhit = false;
            HeroDamage mdmg{};
            std::string snd;
            tick_warrior(hippo, defs, flat_world, hero, hb, 600.0f, rng, bullets, mhit, mdmg, snd);
        }
        check(bullets.size() >= 3, "hippo fires 3-stone throw_rapid burst (0x44f080 states 13..15)");

        // B8g playtest bug 1a: Panda animates through Run frames without resetting to frame 0 every tick.
        WarriorEnemyState panda;
        panda.spawn.variant = 1;
        panda.spawn.position = {100.0f, 300.0f};
        panda.spawn.distance = 200;
        panda.spawn.idle_ms = 50;
        reset_warrior(panda, defs, flat_world, rng);
        hero.position = {340.0f, 300.0f};
        int max_run_frame = 0;
        float max_run_vx = 0.0f;
        for (int t = 0; t < 120; ++t) {
            bool mhit = false;
            HeroDamage mdmg{};
            std::string snd;
            tick_warrior(panda, defs, flat_world, hero, hb, 600.0f, rng, bullets, mhit, mdmg, snd);
            if (panda.phase == WarriorPhase::Run) {
                max_run_frame = std::max(max_run_frame, panda.animation.frame());
                max_run_vx = std::max(max_run_vx, std::abs(panda.velocity.x));
            }
        }
        check(max_run_frame >= 5, "panda advances through Run animation frames (0x44e8b0 non-forcing select)");
        check(max_run_vx > defs.warrior(1).max_velocity, "panda runs faster than walk max_velocity");

        // B8g playtest bug 1b: Archer spawns Arrow projectile on flat floor and on map3-5.map.
        WarriorEnemyState archer;
        archer.spawn.variant = 3;
        archer.spawn.position = {100.0f, 300.0f};
        archer.spawn.distance = 100;
        archer.spawn.idle_ms = 100;
        reset_warrior(archer, defs, flat_world, rng);
        bullets.clear();
        for (int t = 0; t < 250; ++t) {
            bool mhit = false;
            HeroDamage mdmg{};
            std::string snd;
            tick_warrior(archer, defs, flat_world, hero, hb, 600.0f, rng, bullets, mhit, mdmg, snd);
        }
        check(!bullets.empty() && bullets.front().kind == BulletKind::Arrow && bullets.front().image != nullptr,
              "archer spawns Arrow bullet with image");
    }
    // Verify map3-5.map warriors (Panda + Archer) and live arrow flight/quads.
    {
        const char* path = "data/maps/map3-5.map";
        const auto map = read_map(assets.read(path));
        const auto scene = decode_object_scene(map);
        LevelSession s(assets, map, scene, path);
        std::size_t archer_count = 0, panda_count = 0, arrows_seen = 0, max_live_arrows = 0;
        for (const auto& w : s.warriors()) {
            if (w.spawn.variant == 3) ++archer_count;
            if (w.spawn.variant == 1) ++panda_count;
        }
        for (int t = 0; t < 500; ++t) {
            s.tick({});
            std::size_t live = 0;
            for (const auto& b : s.bullets()) {
                if (b.enabled && b.kind == BulletKind::Arrow) ++live;
            }
            if (live > 0) ++arrows_seen;
            max_live_arrows = std::max(max_live_arrows, live);
        }
        check(archer_count > 0 && arrows_seen > 0 && max_live_arrows > 0, "map3-5 archers spawn and fly Arrow projectiles");
    }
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

    // B8g6: 0x440bf0 underwater swim-dash defeats cFishWarrior (variant 0) head-on without height requirement,
    // while non-dashing swimming contact damages hero.
    {
        FishWarriorState fish;
        fish.spawn.variant = 0;
        fish.spawn.position = {200.0f, 200.0f};
        reset_fish_warrior(fish, defs);
        HeroState hero;
        hero.swimming = true;
        hero.animation = "swim";
        hero.position = {170.0f, 225.0f}; // below fish midline so old stomp-only check would fail
        hero.velocity = {3.5f, 0.0f};
        const CollisionBounds swim_hb{-56.0f, -67.0f, 130.0f, 40.0f};
        bool defeated = false;
        float bvel = 0.0f;
        unsigned bms = 0;
        HeroDamage dmg{};
        std::string snd;
        hero.swim_boost = 0; // not dashing
        check(fish_warrior_hero_contact(fish, defs, hero, swim_hb, defeated, bvel, bms, dmg, snd),
              "Swimming contact with fish registers");
        check(!defeated && dmg.delta < 0.0f, "Non-dashing swimming contact damages hero");
        hero.swim_boost = 90; // active dash window (100 - 90 = 10 < 50)
        check(fish_warrior_hero_contact(fish, defs, hero, swim_hb, defeated, bvel, bms, dmg, snd),
              "Dashing contact with fish registers");
        check(defeated && bms == 0 && fish.phase == FishPhase::Defeated,
              "Head-on underwater dash defeats fish without bounce");
    }

    // M5.3: Freeze shatter (0x440bf0), Sleep immunity (0x441410/0x44f750), and airborne BombBird fall (0x43dd30/0x43dd80).
    {
        const CollisionWorld flat_world(std::vector<CollisionSegment>{
            {{0.0f, 300.0f}, {800.0f, 300.0f}, 0.0f, 0x03, 0}
        });
        WarriorEnemyState hog;
        hog.spawn.variant = 6; // hedgehog (spiky_contact = true)
        hog.spawn.position = {200.0f, 290.0f};
        hog.spawn.distance = 100;
        std::uint32_t rng = 1;
        reset_warrior(hog, defs, flat_world, rng);
        HeroState hero;
        hero.position = {200.0f, 290.0f};
        const CollisionBounds hb{-20.0f, -130.0f, 40.0f, 130.0f};
        std::vector<BulletState> bullets;
        bool melee_hit = false;
        HeroDamage melee_dmg{};
        std::string snd;
        // Tick with freeze active: hedgehog freezes in place and shatters on side contact with zero hero damage.
        tick_warrior(hog, defs, flat_world, hero, hb, 600.0f, rng, bullets, melee_hit, melee_dmg, snd, true, false);
        check(hog.frozen, "Freeze powerup sets warrior frozen flag");
        bool defeated = false;
        float bvel = 0.0f;
        unsigned bms = 0;
        HeroDamage dmg{};
        check(warrior_hero_contact(hog, defs, hero, hb, defeated, bvel, bms, dmg, snd), "Frozen hedgehog contact triggers");
        check(defeated && dmg.delta == 0.0f && hog.phase == WarriorPhase::Defeated,
              "Touching frozen spiky hedgehog defeats it with no hero damage");

        // Tick with sleep active: hedgehog enters Sleep and does not hurt hero on side overlap.
        reset_warrior(hog, defs, flat_world, rng);
        tick_warrior(hog, defs, flat_world, hero, hb, 600.0f, rng, bullets, melee_hit, melee_dmg, snd, false, true);
        check(hog.sleep_powerup && hog.asleep_flag, "Sleep powerup sets warrior sleep_powerup and asleep_flag");
        hero.position = {200.0f, 320.0f}; // side/below overlap
        check(!warrior_hero_contact(hog, defs, hero, hb, defeated, bvel, bms, dmg, snd),
              "Sleeping hedgehog deals no side contact damage");

        // Airborne BombBird (variant 0) falls immediately on freeze (0x43dd30) and sleep (0x43dd80).
        BombBirdState bird;
        bird.spawn.variant = 0;
        bird.spawn.position = {200.0f, 120.0f};
        bird.spawn.distance = 100;
        reset_bomb_bird(bird, defs, 800.0f);
        tick_bomb_bird(bird, defs, hero, 800.0f, 600.0f, bullets, snd, true, false);
        check(bird.phase == BombBirdPhase::Defeated && bird.velocity.y >= 5.0f,
              "Freeze powerup immediately downs airborne cBombBird");
        reset_bomb_bird(bird, defs, 800.0f);
        tick_bomb_bird(bird, defs, hero, 800.0f, 600.0f, bullets, snd, false, true);
        check(bird.phase == BombBirdPhase::Defeated && bird.velocity.y >= 5.0f,
              "Sleep powerup immediately downs airborne cBombBird");
    }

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
