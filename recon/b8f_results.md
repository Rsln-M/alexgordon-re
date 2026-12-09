# B8f Results: English Localization & Remaining UI/Menu/Shop Flow

**Date:** 2026-12-09  
**Profile:** `work` (`path-b8`)  
**Status:** **DONE**

---

## 1. Evidence & Audit

- **Binary & Asset Evidence (`recon/b8f_evidence.md`, `recon/b8f_evidence_01.json`..`13.json`, `recon/b8f_dtm_strings.json`):**
  - `CShopMenu` (`0x4a9170`, `0x4aa6e0`, `0x4a98f0`, `0x4aa380`, `0x4a9d20`): 4 island upgrade categories (`land`, `home`, `veran`, `ship`) × 5 tiers, cosmetic-only progression, exact `_iCost` values (`3000`, `9000`, `15000`, `21000`, `27000`) read from `mnShop` in `Resources.xml`/`Resources.dtm`, spending accumulated score/points (`profile + 0x34`).
  - `CLevelUp` (`0x4a2eb0`, `0x4a3290`): level-complete tally fields (`txtScoresVal`, `txtStarsVal`, `txtSecretsVal`, `txtMonstersVal`, `txtTimeVal`).
  - `CMapMenu` (`0x4a8c70` + `recon/b8b_evidence_09.json`): `cMapPoint` (`211`) world/level/star-gate checks (`dlgNotStar`). Confirmed `cMapHero` (`1125`) has no static instance in `data/maps/map.map`.
  - `CFinalMenu` (`0x4ab240`): ending sequence (`epilog0..2.ini`, `final0..6`, skip).
  - Font glyph audit: `PosterBodoniBT.txt`, `Statistic-Dark.txt`, `Statistic-Light.txt` (`FONT_GENERAL`), `buble.txt` (`FONT_TUTORIAL`), `menu.txt`, and `story.txt` each cover 100% of `A-Z`, `a-z`, `0-9`, and ASCII punctuation (`159` glyphs). `stage.txt` / `stage_name.txt` lack Latin letters and are not used for English text.

---

## 2. Implemented Changes

- **Settings v1/v2 & Localization (`port/include/alexgordon/settings.hpp`, `port/src/settings.cpp`, `port/include/alexgordon/localization.hpp`, `port/src/localization.cpp`):**
  - Added `Language` (`Russian = 0`, `English = 1`) to `Settings` (default `Russian` for v1 compatibility; 9-byte v2 `settings.agc` when `English`).
  - Added `localization_core` (`ui_text`, `localized_dtm_string`) covering all `UiText` keys, all 50 `mapW-L` level names, all 80 `tu_*` tutorial strings, and `final0..6` in both Russian and English.
- **Overworld & Shop (`port/src/scene.cpp`, `port/include/alexgordon/level_catalog.hpp`, `port/src/level_catalog.cpp`, `port/include/alexgordon/shop.hpp`, `port/src/shop.cpp`, `port/include/alexgordon/portable_save.hpp`, `port/src/portable_save.cpp`):**
  - Registered `1125` (`cMapHero`) in `scene.cpp`; extended `LevelEntry` with `name_key`, `russian_name`, `(map_x, map_y)`, `levels_in_world`, and `is_final_level` (`map5-10.map`).
  - Added `shop_core` (`ShopState`, `upgrade_cost`, `can_buy`, `buy_upgrade`, `shop_complete`) and backward-compatible `PortableSave` v3 (`shop_coins`, `shop_tiers`).
- **UI Flow, HUD & Host (`port/include/alexgordon/player_flow.hpp`, `port/src/player_flow.cpp`, `port/src/flow_menu.cpp`, `port/include/alexgordon/gameplay_hud.hpp`, `port/src/gameplay_hud.cpp`, `port/src/hero_main.cpp`):**
  - Added live Language toggle (`FlowAction::Language`) in Settings, `FlowScreen::Overworld`, `FlowScreen::Shop`, `FlowScreen::Controls`, `FlowScreen::Credits`, `FlowScreen::Ending` (`final0..6`), and `LevelSummary` tally on `FlowScreen::Completed`.
  - Wired `SelectLevel`, `BuyUpgrade`, `ShopState` save/load persistence, and localized `GameplayHud` prompts/status/notices in `hero_main.cpp`.

---

## 3. Verification

- **Build (`recon/b8f_build.log`):** `python3 tools/dev.py build` PASS with **0** compiler warnings.
- **Focused UI/Settings/Save/Catalog CTests:** `12/12` PASS (`settings_unit`, `portable_save_unit`, `player_flow_unit`, `b8f_ui_unit` `243` checks, `gameplay_hud_unit`, `level_catalog_unit`, `player_flow_corpus`, `flow_menu_corpus`, `b8f_ui_corpus` including `0` missing glyphs across all `UiText`, all 50 `mapW-L` names, all 62 active `tu_*` map keys, `final0..6`, and all 13 `FlowScreen`s in RU & EN, `level_catalog_corpus`, `portable_save_corpus`, `gameplay_hud_corpus`).
- **Full Regression (`recon/b8f_tests.log`):** `python3 tools/dev.py test` **76/76** CTest PASS in `1003.34s`, including `hero_trace_rates` and `session_corpus`.

---

## 4. Explicit Provisional Policies & Deferrals

- Portable UI layouts (`FlowScreen::Overworld`, `Shop`, `Controls`, `Credits`, `Ending`, `Completed` tally) use `FlowMenu`'s unified 800×600 panel/button geometry rather than reconstructing original `CMapMenu`/`CShopMenu` sprite animations.
- `dlgPlayer` / `dlgName` / `dlgDelete` / `dlgDublicate` (multi-profile), `dlgScore` / `dlgClearScore`, and `dlgKeyChange` (custom key remapping) remain deferred/omitted per Path B portable policy.
- Desktop visual sign-off, 51-level full trace pass, offline Android APK rebuild (`versionCode` bump + 16 KiB + `apksigner`), and deferred B7e phone audio-focus checks are queued in **B8g**.
