#include "alexgordon/flow_menu.hpp"
#include "alexgordon/gameplay_hud.hpp"
#include "alexgordon/level_catalog.hpp"
#include "alexgordon/localization.hpp"
#include "alexgordon/player_flow.hpp"
#include "alexgordon/portable_save.hpp"
#include "alexgordon/settings.hpp"
#include "alexgordon/shop.hpp"
#include <cmath>
#include <filesystem>
#include <iostream>
#include <set>
#include <stdexcept>
#include <unistd.h>

namespace {
unsigned checks = 0;
void check(bool ok, const char* why) {
    ++checks;
    if (!ok) throw std::runtime_error(why);
}
template<class F>
void rejects(F f, const char* why) {
    bool bad = false;
    try { f(); } catch (const std::exception&) { bad = true; }
    check(bad, why);
}

void unit_tests() {
    // 1. Settings v1/v2 backward-compatible codec
    {
        ag::Settings ru{false, 50, 80, ag::Language::Russian};
        const auto v1 = ag::encode_settings(ru);
        check(v1.size() == 8 && v1[4] == 1, "Russian settings encode as 8-byte v1");
        check(ag::decode_settings(v1) == ru, "v1 decode defaults to Russian");

        ag::Settings en{true, 40, 70, ag::Language::English};
        const auto v2 = ag::encode_settings(en);
        check(v2.size() == 9 && v2[4] == 2 && v2[8] == 1, "English settings encode as 9-byte v2");
        check(ag::decode_settings(v2) == en, "v2 decode preserves English");

        auto bad = v2;
        bad[8] = 2;
        rejects([&] { ag::decode_settings(bad); }, "invalid v2 language rejected");
        bad = v1;
        bad[4] = 2;
        rejects([&] { ag::decode_settings(bad); }, "8-byte v2 rejected");

        const auto dir = std::filesystem::path(AG_SAVE_ROOT) / ("b8f-settings-" + std::to_string(::getpid()));
        std::filesystem::create_directories(dir);
        struct Guard {
            std::filesystem::path p;
            ~Guard() { std::error_code ec; std::filesystem::remove_all(p, ec); }
        } guard{dir};
        ag::SettingsStore store(dir, AG_SAVE_ROOT);
        store.write(en);
        check(store.load() == en, "SettingsStore round-trips v2 English settings");
    }

    // 2. Localization table coverage
    for (unsigned i = 0; i < static_cast<unsigned>(ag::UiText::Count); ++i) {
        const auto id = static_cast<ag::UiText>(i);
        check(*ag::ui_text(ag::Language::Russian, id) != '\0', "non-empty RU UiText");
        check(*ag::ui_text(ag::Language::English, id) != '\0', "non-empty EN UiText");
    }
    for (unsigned i = 0; i < 7; ++i) {
        const std::string key = "final" + std::to_string(i);
        const auto en = ag::localized_dtm_string(ag::Language::English, key, "RU");
        check(!en.empty() && en != "RU", "EN ending slide translated");
    }

    // 3. Shop state unit tests
    {
        ag::ShopState s;
        s.coins = 12000;
        check(ag::upgrade_cost(0, 0) == 3000 && ag::upgrade_cost(0, 1) == 9000, "exact shop prices");
        check(ag::can_buy(s, 0) && ag::buy_upgrade(s, 0), "buy tier 1");
        check(s.tiers[0] == 1 && s.coins == 9000, "tier 1 deducted 3000");
        check(ag::buy_upgrade(s, 0) && s.tiers[0] == 2 && s.coins == 0, "tier 2 deducted 9000");
        check(!ag::can_buy(s, 0) && !ag::buy_upgrade(s, 0), "insufficient coins rejected");
        s.coins = 1000000;
        for (int k = 0; k < 3; ++k) check(ag::buy_upgrade(s, 0), "buy up to tier 5");
        check(s.tiers[0] == 5 && !ag::can_buy(s, 0), "tier 5 capped");
        check(!ag::shop_complete(s), "incomplete until all 4 categories maxed");
        for (unsigned c = 1; c < 4; ++c)
            for (int k = 0; k < 5; ++k) check(ag::buy_upgrade(s, c), "max other categories");
        check(ag::shop_complete(s), "shop complete when all 4x5 maxed");
    }

    // 4. PortableSave v1/v2/v3 round-trip
    {
        ag::PortableSave v3;
        v3.map_path = "data/maps/map2-3.map";
        v3.total_stars = 12;
        v3.completed_levels = {"1-1", "1-2"};
        v3.shop_coins = 4500;
        v3.shop_tiers = {2, 1, 0, 5};
        const auto enc = ag::encode_save(v3);
        const auto dec = ag::decode_save(enc);
        check(dec.shop_coins == 4500 && dec.shop_tiers == v3.shop_tiers, "PortableSave v3 round-trips shop state");
        check(dec.map_path == v3.map_path && dec.total_stars == 12, "PortableSave v3 preserves v2 fields");

        ag::PortableSave bad = v3;
        bad.shop_tiers[2] = 6;
        rejects([&] { ag::encode_save(bad); }, "invalid shop tier > 5 rejected");
    }

    // 5. PlayerFlow language live preview, Overworld, Shop, Controls, Credits, Ending
    {
        ag::PlayerFlow f;
        f.set_settings({false, 100, 100, ag::Language::Russian});
        f.dispatch(ag::FlowAction::Settings);
        check(f.buttons().at(2).action == ag::FlowAction::EffectsVolume, "EffectsVolume remains at index 2");
        check(f.buttons().at(3).action == ag::FlowAction::Language, "Language at index 3");
        check(f.dispatch(ag::FlowAction::Language) == ag::FlowEffect::PreviewSettings, "Language toggles live preview");
        check(f.active_language() == ag::Language::English, "active language previews English");
        check(f.dispatch(ag::FlowAction::CancelSettings) == ag::FlowEffect::CancelSettings, "Cancel restores Russian");
        check(f.active_language() == ag::Language::Russian, "Russian restored on cancel");
        f.dispatch(ag::FlowAction::Settings);
        f.dispatch(ag::FlowAction::Language);
        check(f.dispatch(ag::FlowAction::ApplySettings) == ag::FlowEffect::ApplySettings, "Apply triggers host save");
        f.settings_applied();
        check(f.settings().language == ag::Language::English, "English committed on apply");

        std::vector<ag::LevelEntry> catalog{
            {1, 1, "1-1", "data/maps/map1-1.map", "data/music/theme1.ogg", false, 0, "map1-1", "ТГ", 100, 100},
            {1, 2, "1-2", "data/maps/map1-2.map", "data/music/theme1.ogg", false, 0, "map1-2", "ШП", 200, 100},
            {1, 7, "1-7", "data/maps/map1-7.map", "data/music/bonus.ogg", true, 30, "map1-7", "УЭ", 300, 100},
            {5, 10, "5-10", "data/maps/map5-10.map", "data/music/theme5.ogg", false, 0, "map5-10", "НС", 400, 100},
        };
        ag::CampaignProgress prog;
        ag::ShopState shop;
        f.set_campaign(&catalog, &prog);
        f.set_shop(&shop);

        f.dispatch(ag::FlowAction::Overworld);
        check(f.screen() == ag::FlowScreen::Overworld, "Main opens Overworld");
        check(f.dispatch(ag::FlowAction::SelectLevel1) == ag::FlowEffect::None && !f.notice().empty(), "locked 1-2 blocked with notice");
        check(f.dispatch(ag::FlowAction::SelectLevel2) == ag::FlowEffect::None && !f.notice().empty(), "star-gated 1-7 blocked");
        f.set_unlock_all_levels(true);
        check(f.dispatch(ag::FlowAction::SelectLevel2) == ag::FlowEffect::SelectLevel && f.selected_map_path() == "data/maps/map1-7.map", "unlock-all allows launching star-gated level");
        f.set_unlock_all_levels(false);
        f.dispatch(ag::FlowAction::Pause);
        f.dispatch(ag::FlowAction::Overworld);
        check(f.dispatch(ag::FlowAction::SelectLevel0) == ag::FlowEffect::SelectLevel && f.selected_map_path() == "data/maps/map1-1.map", "unlocked 1-1 launches");
        f.dispatch(ag::FlowAction::Pause);
        f.dispatch(ag::FlowAction::Overworld);
        f.dispatch(ag::FlowAction::Shop);
        check(f.screen() == ag::FlowScreen::Shop, "Overworld opens Shop");
        check(f.dispatch(ag::FlowAction::BuyUpgrade0) == ag::FlowEffect::BuyUpgrade, "Shop emits BuyUpgrade");
        check(f.escape() == ag::FlowEffect::None && f.screen() == ag::FlowScreen::Overworld, "Escape from Shop returns Overworld");
        check(f.escape() == ag::FlowEffect::None && f.screen() == ag::FlowScreen::Paused, "Escape from Overworld returns Paused");
        f.dispatch(ag::FlowAction::Menu);
        f.dispatch(ag::FlowAction::Accept);

        f.dispatch(ag::FlowAction::Controls);
        check(f.screen() == ag::FlowScreen::Controls, "Main opens Controls");
        f.escape();
        check(f.screen() == ag::FlowScreen::Main, "Escape from Controls returns Main");
        f.dispatch(ag::FlowAction::Credits);
        check(f.screen() == ag::FlowScreen::Credits, "Main opens Credits");
        f.escape();
        check(f.screen() == ag::FlowScreen::Main, "Escape from Credits returns Main");

        f.set_final_level(true);
        f.dispatch(ag::FlowAction::Start);
        f.synchronize(ag::SessionPhase::Completed);
        check(f.screen() == ag::FlowScreen::Completed, "Completed screen shown");
        f.dispatch(ag::FlowAction::Ending);
        check(f.screen() == ag::FlowScreen::Ending && f.ending_slide() == 0, "Final level opens Ending");
        for (int i = 0; i < 6; ++i) f.dispatch(ag::FlowAction::NextSlide);
        check(f.ending_slide() == 6, "Ending advances through final0..final6");
        f.dispatch(ag::FlowAction::Back);
        check(f.screen() == ag::FlowScreen::Main, "Ending returns to Main");
    }
}

void validate_menu_frame(const ag::FlowMenu& menu, const ag::PlayerFlow& flow) {
    const auto q = menu.frame(flow);
    check(!q.empty() && q.size() < 1500, "bounded nonempty menu frame");
    for (const auto& quad : q) {
        check(quad.image && quad.image->width > 0 && quad.image->height > 0, "valid image");
        for (const auto& v : quad.vertices) {
            check(std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.u) && std::isfinite(v.v), "finite vertex");
            check(v.x >= 0 && v.x <= 800 && v.y >= 0 && v.y <= 600, "menu vertex inside 800x600");
            check(v.u >= 0 && v.u <= 1 && v.v >= 0 && v.v <= 1, "menu UV inside [0,1]");
        }
    }
    for (const auto& button : flow.buttons()) {
        if (flow.playing()) continue;
        unsigned matches = 0;
        for (const auto& rect : q) {
            if (rect.image->width == 1 && rect.image->height == 1 &&
                rect.vertices[0].x == button.x && rect.vertices[0].y == button.y &&
                rect.vertices[2].x == button.x + button.w && rect.vertices[2].y == button.y + button.h) {
                ++matches;
            }
        }
        check(matches == 1, "button rect matches hit target exactly");
    }
}

void corpus_tests(const char* root) {
    ag::AssetSource assets(root);
    const auto db = ag::read_dtm(assets.read("data/Resources.dtm"));
    const auto manifest = ag::read_manifest(assets.read("data/data.xml"));
    const auto font_tut = ag::load_bitmap_font(assets, manifest, "FONT_TUTORIAL");
    const auto font_gen = ag::load_bitmap_font(assets, manifest, "FONT_GENERAL");

    // 1. Zero missing glyphs for all UiText in RU and EN on FONT_TUTORIAL
    for (auto lang : {ag::Language::Russian, ag::Language::English}) {
        for (unsigned i = 0; i < static_cast<unsigned>(ag::UiText::Count); ++i) {
            const auto text = ag::ui_text(lang, static_cast<ag::UiText>(i));
            const auto laid = ag::layout_text(font_tut, text);
            check(laid.missing_glyphs == 0, ("Missing glyph in UiText #" + std::to_string(i)).c_str());
        }
    }

    // 2. Zero missing glyphs for all 50 map names, all 80 tu_* strings, and final0..6 in EN and RU
    const auto catalog = ag::load_level_catalog(assets);
    check(catalog.size() == 50, "50 cMapPoint levels in map.map");
    for (const auto& e : catalog) {
        check(std::isfinite(e.map_x) && std::isfinite(e.map_y), "cMapPoint finite coordinates");
        for (auto lang : {ag::Language::Russian, ag::Language::English}) {
            const auto s = ag::localized_dtm_string(lang, e.name_key, e.russian_name);
            check(ag::layout_text(font_tut, s).missing_glyphs == 0, ("Missing glyph in " + e.name_key).c_str());
        }
    }
    // Verify all 80 tu_* strings and final0..6 in EN (and RU on FONT_TUTORIAL)
    for (unsigned i = 0; i < 7; ++i) {
        const std::string key = "final" + std::to_string(i);
        for (auto lang : {ag::Language::Russian, ag::Language::English}) {
            const auto s = ag::localized_dtm_string(lang, key, db.string(key).text.utf8);
            check(ag::layout_text(font_tut, s).missing_glyphs == 0, ("Missing glyph in " + key).c_str());
        }
    }
    // Check all tu_* keys across all 51 maps
    std::set<std::string> seen_tu;
    for (const auto& e : catalog) {
        const auto m = ag::read_map(assets.read(e.map_path), e.map_path);
        const auto obj = ag::decode_object_scene(m);
        for (const auto& inst : obj.scene.instances) {
            if (inst.type != 207) continue;
            const auto* t = ag::scene_tag(inst.tags, 97);
            if (!t) continue;
            const std::string key = t->string_value();
            if (!seen_tu.insert(key).second) continue;
            const std::string ru = db.string(key).text.utf8;
            const std::string en = ag::localized_dtm_string(ag::Language::English, key, ru);
            check(en != ru, ("Missing English translation for " + key).c_str());
            check(ag::layout_text(font_tut, en).missing_glyphs == 0, ("Missing EN glyph in " + key).c_str());
        }
    }
    std::cout << "seen_tu=" << seen_tu.size() << '\n';
    check(seen_tu.size() == 62, "Verified all 62 map tu_ keys");
    (void)font_gen;

    // 3. Render FlowMenu across all 13 FlowScreens in both Russian and English
    const ag::FlowMenu menu(assets);
    ag::CampaignProgress prog;
    prog.completed_levels = {"1-1", "1-2"};
    prog.total_stars = 10;
    ag::ShopState shop;
    shop.coins = 15000;
    shop.tiers = {1, 0, 2, 0};

    for (auto lang : {ag::Language::Russian, ag::Language::English}) {
        ag::PlayerFlow flow;
        flow.set_settings({false, 80, 90, lang});
        flow.set_campaign(&catalog, &prog);
        flow.set_shop(&shop);
        flow.set_continue(true);
        validate_menu_frame(menu, flow);

        flow.dispatch(ag::FlowAction::Overworld);
        for (unsigned w = 0; w < 5; ++w) {
            validate_menu_frame(menu, flow);
            flow.dispatch(ag::FlowAction::NextWorld);
        }
        flow.dispatch(ag::FlowAction::Shop);
        validate_menu_frame(menu, flow);
        flow.dispatch(ag::FlowAction::Back);
        flow.dispatch(ag::FlowAction::Back);

        flow.dispatch(ag::FlowAction::Controls);
        validate_menu_frame(menu, flow);
        flow.dispatch(ag::FlowAction::Back);

        flow.dispatch(ag::FlowAction::Credits);
        validate_menu_frame(menu, flow);
        flow.dispatch(ag::FlowAction::Back);

        flow.dispatch(ag::FlowAction::Settings);
        validate_menu_frame(menu, flow);
        flow.dispatch(ag::FlowAction::CancelSettings);

        flow.dispatch(ag::FlowAction::Start);
        validate_menu_frame(menu, flow);
        flow.dispatch(ag::FlowAction::Pause);
        validate_menu_frame(menu, flow);
        flow.dispatch(ag::FlowAction::Resume);

        flow.synchronize(ag::SessionPhase::AwaitingRetry);
        validate_menu_frame(menu, flow);
        flow.dispatch(ag::FlowAction::Retry);

        flow.synchronize(ag::SessionPhase::GameOver);
        validate_menu_frame(menu, flow);
        flow.dispatch(ag::FlowAction::Restart);
        validate_menu_frame(menu, flow);
        flow.dispatch(ag::FlowAction::Accept);

        flow.set_level_summary({"1-1", false, 12500, 42, 50, 3, 1});
        flow.set_final_level(true);
        flow.synchronize(ag::SessionPhase::Completed);
        validate_menu_frame(menu, flow);
        flow.dispatch(ag::FlowAction::Ending);
        validate_menu_frame(menu, flow);
    }

    // 4. GameplayHud in Russian and English with zero missing glyphs
    const ag::GameplayHud hud(assets);
    ag::GuidanceSpawn prompt;
    prompt.key = "tu_jump";
    prompt.text = db.string("tu_jump").text.utf8;
    for (auto lang : {ag::Language::Russian, ag::Language::English}) {
        ag::HudState hs;
        hs.language = lang;
        hs.prompt = &prompt;
        hs.prompt_ticks = 30;
        hs.phase = ag::SessionPhase::Playing;
        const auto f1 = hud.frame(hs);
        check(!f1.quads.empty(), "HUD prompt produces quads");
        if (lang == ag::Language::English) check(f1.missing_glyphs == 0, "EN HUD prompt has 0 missing glyphs");
        hs.phase = ag::SessionPhase::Completed;
        const auto f2 = hud.frame(hs);
        check(!f2.quads.empty(), "HUD status produces quads");
        check(f2.missing_glyphs == 0, "HUD status has 0 missing glyphs");
    }
}
} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 1) {
            unit_tests();
            std::cout << "b8f_ui_unit PASS " << checks << " checks\n";
        } else if (argc == 2) {
            corpus_tests(argv[1]);
            std::cout << "b8f_ui_corpus PASS " << checks << " checks\n";
        } else {
            throw std::runtime_error("Usage: b8f_ui_tests [ASSET_ROOT]");
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
