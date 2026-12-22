# B8b1 Progression & Map-Mode Binary Evidence

**Date:** 2026-12-08  
**Target:** `AlexGordon.exe` (SHA-256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`)  
**Tooling:** `rea` 6.8.0 + Ghidra 12.1.4 (`local_tools/ghidra_12.1.4_PUBLIC`), read-only ephemeral sessions; plus read-only scan of `local_assets/data/maps/` (`recon/b8a_live_counts.json`).

---

## 1. Evidence Index

| Bundle | Subject | Evidence ID |
|---|---|---|
| `recon/b8b_evidence_01.json` | `0x40a580` (enable static instances, `map.header[5]` skip) | `ev_280dfb4ec276bc159a7d12b018c480cd515ba9a988f3bf40545f6b8ed203f6b8` |
| `recon/b8b_evidence_02.json` | `0x40b1d0` (MAP body reader) | `ev_a6a43e178f7ea91ad4219c256ae6a00dd53fbeaa06fdc141f19f5574e6eee3ad` |
| `recon/b8b_evidence_03.json` | `xrefs 0x40a580` (`0x4104b2`) | `ev_65bceff810e45b7b2d0fb0858c0d0531f6f1c91a51defd28d617554b34c8b9e8` |
| `recon/b8b_evidence_04.json` | `0x4103d0` (level load / `header[5]` setup) | `ev_fa63ebd43e425d16f0a8368c90e063deea8f35fb7a88802214b5273acc3a1dc5` |
| `recon/b8b_evidence_05.json` | `0x40ab30` (MAP header reader, `header[0..63]` → `+0x178`) | `ev_ed5e85d5e1a250b986f23d347743f9aa69bb1ce27712e96da3d5fe63260cea9c` |
| `recon/b8b_evidence_06.json` | `0x40bee0` (sort `0x44f` coins by `+0x23c`) | `ev_f22718d7d312ff407b09754ee52d8e6a78d5f738ad55789236b30d824adb4809` |
| `recon/b8b_evidence_07.json` | `0x410a50` (level totals / star & coin counts) | `ev_ddbedb43a0d9c065bed9b72c1198535166e92e0b0e9daebbe75d5b09c478b095` |
| `recon/b8b_evidence_08.json` | `0x47b020` (`cGame::Update`, slot 22) | `ev_59cb33c3d47814aae55e60571bd77871ad42e4b26f498b4ed2878f0b84fd3b22` |
| `recon/b8b_evidence_09.json` | `0x4a7590` (`CMapMenu::Update`, slot 22) | `ev_b5ee4213c795dd6ff20747a88f976128dcddb099ea3dfbfa9f6e33fe78ef4ac0` |
| `recon/b8b_evidence_11.json` | `0x410590` (`cContext` tick + `header[5]` wave spawn) | `ev_796555396d394fddb12db24665fbd8709341826b7b48b54ac8140d5e36d3a018` |
| `recon/b8b_evidence_12.json` | `0x47e630` (`cGame::cContext` slot 18, end-state check) | `ev_f31077c5f6b8f10dec52d4e61d12d177964eb6acab08678ec4569b35ef76a518` |
| `recon/b8b_evidence_13.json` | `0x47c680` (`game_timeout` handler) | `ev_869abdc3a565034b72f70efeb0b8e103291888bf4428a73bcd013a5522981c6e` |
| `recon/b8b_evidence_14.json` | `0x47dc60` (`cGame::cContext` slot 17, pickup callback) | `ev_17ebd39ab418e3a9d36b6f16bd314361fa3e4953065275b88142dca024fbcbb6` |
| `recon/b8b_evidence_16.json` | `0x410980` (pickup counter & vitals update) | `ev_9b2823cef5998ff30730a1788cee9dc09ac3d607fa3434e08cb07caa11ccf853` |

---

## 2. Verified Binary Findings

1. **MAP 64-byte header placement (`0x40ab30`):**  
   When `map_version > 3`, `0x40ab30` copies 64 bytes from file offset `9` into `scene + 0x178..0x1b7`. Thus:
   - `scene + 0x178` = `map.header[0]` (map flags)
   - `scene + 0x179` = `map.header[1]` (collection-goal / bonus mode)
   - `scene + 0x17a` = `map.header[2]` (bonus duration in seconds: observed `45`, `60`, `61`, `90` across the 10 `header[1]=1` maps)
   - `scene + 0x17c` = `map.header[4]` (wave-coin lifetime parameter: observed `8`, `10` on `header[5]=1` maps)
   - `scene + 0x17d` = `map.header[5]` (special `cStaticCoin` wave-spawn mode: observed `1` on 5 maps)

2. **Special Pickup-Spawn Mode (`map.header[5] != 0`, `0x4103d0`, `0x40bee0`, `0x40a580`, `0x410590`):**
   - `0x4103d0` counts all `cStaticCoin` (`0x44f` = `1103`) instances into `context + 0x88` (`unaff_EDI[0x22]`).
   - When `map.header[5] != 0`, `0x40bee0` collects all `0x44f` instances into `cContext + 0x90` sorted ascending by `*(uint16_t*)(coin + 0x23c)` (the coin's authored order/id tag).
   - `0x40a580` skips setting bit `0` (`enabled`) on `0x44f` instances when `map.header[5] != 0` — they are not statically active in the world at start.
   - During update (`0x410590`), while `cContext` is not ended (`slot 18 == 0`) and `active_wave_count` (`param_1[0x20]`) `< 1`:
     - Wave count `n = map.header[5]`; if `map.header[1] != 0`, `n` is clamped to `total_coins - collected` (`param_1[0x22] - param_1[0x21]`).
     - Spawns `n` dynamic coins (`0x40b040`, type `0x45e` = `1118`) from the sorted array at index `cursor % sorted_count`, incrementing `cursor` and `active_wave_count`, with lifetime `((uint32_t)map.header[4] * 100000) / 1000` (100 ms units -> `header[4] * 100` ms, or `header[4] * 10` simulation ticks at 100 Hz; `piVar4[0x98] = 0x19`).
   - `0x410980` increments `collected` (`in_ECX[0x21]`) for `0x44f` (`cStaticCoin`) and for `0x45e` (`cDynamicCoin`) when `*(uint8_t*)(coin + 0x268) != 0` (wave-spawned goal coin).

3. **51-Map Corpus & Overworld `map.map` Node Catalog (`recon/b8a_live_counts.json` + `map.map` `cMapPoint` type `211`):**
   - `map.map` contains **50 `cMapPoint` (`211`)** nodes mapping `(tag 160 = world 0..4, tag 161 = level 0..N)` to `map{W+1}-{L+1}.map`, with `tag 164 = bonus (0/1)` and `tag 162 = stars_required (0 or 30)`:
     - **World 1 (9):** `map1-1`..`map1-6` (normal), `map1-7` (bonus, 0★), `map1-8` (bonus, 30★), `map1-9` (bonus, 30★).
     - **World 2 (10):** `map2-1`..`map2-7` (normal), `map2-8` (bonus, 0★), `map2-9` (bonus, 30★), `map2-10` (bonus, 30★).
     - **World 3 (11):** `map3-1`..`map3-8` (normal), `map3-9` (bonus, 0★), `map3-10` (bonus, 30★), `map3-11` (bonus, 30★).
     - **World 4 (10):** `map4-1`..`map4-7` (normal), `map4-8` (bonus, 0★), `map4-9` (bonus, 30★), `map4-10` (bonus, 30★).
     - **World 5 (10):** `map5-1`..`map5-6` (normal), `map5-7` (bonus, 0★), `map5-8` (bonus, 30★), `map5-9` (bonus, 30★), `map5-10` (normal final level).
   - All **40 normal levels** (`bonus=0`) have `header[1]=0, header[5]=0` and `entrances >= 1`.
   - All **10 special levels** (`header[1]=1`) have `entrances == 0` and `20..100` `cStaticCoin`s:
     - 5 static collection-goal maps (`header[5]=0`): `map1-7`, `map1-8`, `map1-9`, `map2-9`, `map5-9`.
     - 5 wave-spawn collection-goal maps (`header[5]=1`): `map2-10`, `map3-10`, `map3-11`, `map4-8`, `map5-8`.

---

## 3. Explicit Provisional Portable Policies for B8b

- **`map.header[1]` completion:** Complete the level (`SessionPhase::Completed`) when `state_.collected >= total_goal_coins` (where `total_goal_coins` is the count of `cStaticCoin`s in the map). *Provisional detail:* `map.header[2]` bonus countdown / `game_timeout` (`0x47c680`) is tracked as a portable timer (or optional timeout), whereas exact `cGame` score-screen bonus tally (`0x47ff00`) is deferred to B8f.
- **`map.header[5]` wave-spawn:** Because `cDynamicCoin` (`1118`) full physics/rendering belongs to B8c, B8b models `header[5] != 0` cleanly in `LevelSession` by activating `n` sorted `cStaticCoin`s per wave (cycling through the `order_id`-sorted `cStaticCoin` list, expiring after `header[4] * 10` ticks if uncollected, and advancing to the next wave when `active == 0`), without pulling B8c `cDynamicCoin` physics into B8b.
- **World/level unlock progression:** Normal levels unlock sequentially (`map1-1` -> `map1-2` -> ... -> `map5-10`). Completing a world's last normal level (or reaching a bonus node) unlocks the next world's first level and the world's bonus levels (respecting `stars_required` from `map.map` `cMapPoint`s, with an option/display in `LevelSelect`). Exact `CMapMenu` path-graph edge traversal (`0x4a7590`) is deferred to `mnMapMenu` in B8f.
