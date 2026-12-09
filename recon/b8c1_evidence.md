# B8c1 Binary Evidence & Map-Tag Summary — 2026-12-08

**Target:** `AlexGordon.exe` (SHA-256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`)  
**Tooling:** `rea` 6.8.0 + Ghidra 12.1.4 (ephemeral read-only sessions) and read-only 51-map scan (`recon/b8c1_map_tags.json`).

---

## 1. Evidence Index

| Bundle | Address | Subject | Evidence ID |
|---|---|---|---|
| `recon/b8c1_evidence_01.json` | `0x00474ed0` | cStair::ReadProperty (vtable[0]) | `ev_7cbf61f39779b4345b2e24bce5d4c94639ecc8c51ba09d7ac131059c6da04573` |
| `recon/b8c1_evidence_02.json` | `0x004753d0` | cStair::Init (vtable[5]) | `ev_de6121909a29d30639912546e93e40fb785405a94e6bc20944cf83f2685bca19` |
| `recon/b8c1_evidence_03.json` | `0x00474f80` | cStair::Draw (vtable[6]) | `ev_6f82d9a942fd3b71c679139a7d7022a0a706f8e384db736e667733391908b609` |
| `recon/b8c1_evidence_04.json` | `0x00475320` | cStair::Update (vtable[9]) | `ev_18ffa9990c43e37b308d28e9c31139eb9b94c0958ddde4d7f00d2fe675e743dd` |
| `recon/b8c1_evidence_05.json` | `0x004758a0` | cStair::vtable[12] (clear vel) | `ev_5107fa007669af8c720ff3b3c20e4301803bae0b59ba212de01998e1638d557e` |
| `recon/b8c1_evidence_06.json` | `0x00474e90` | cStair::Reset (vtable[40]) | `ev_4749fe1aa3daaafbba1c6bcbc1573eb61f92c491bdbf416fb69af5dc9391894b` |
| `recon/b8c1_evidence_07.json` | `0x00472fb0` | cJumpad::ReadProperty (vtable[0]) | `ev_8bea1b27b2e0aa8189be2b1ee829e874b67590e35d5bc8886a4dac5c5e82a830` |
| `recon/b8c1_evidence_08.json` | `0x00470a20` | cJumpad::Init (vtable[5]) | `ev_75518b0a45f3a54411122aa7534be4042942dc51c146b3d3a4fbc18a16aaf589` |
| `recon/b8c1_evidence_09.json` | `0x00471640` | cJumpad::Draw (vtable[6]) | `ev_5a9dea57a23544c350c5b131d3fa17cf0d5ed0ac57f9be084c3814b76fa6a7e7` |
| `recon/b8c1_evidence_10.json` | `0x004710b0` | cJumpad::Update (vtable[9]) | `ev_2114a63a25ef2dfd86fb4e3894c251484a47156ea97047a5223757a805ca6ef2` |
| `recon/b8c1_evidence_11.json` | `0x00470fc0` | cJumpad::Contact (vtable[13]) | `ev_8550c50ad209a6b03f8912d077077decf515554bc28cf0502ec199b2d50e3035` |
| `recon/b8c1_evidence_12.json` | `0x00470940` | cJumpad::Reset (vtable[40]) | `ev_8c5f33dbec3e259d1dee0f193c6fe6472e6899a5450c5918e63962119d0d1299` |
| `recon/b8c1_evidence_13.json` | `0x00473450` | cJumpadBack::Draw (vtable[6]) | `ev_caab8feed3f3f69691a6c2f2da3ffd1805b9d29604880955266f4d742cc0c791` |
| `recon/b8c1_evidence_14.json` | `0x00450250` | cDestroySurface::Init (vtable[5]) | `ev_cca1e71edf81cba67b055debe57f65cd04f2b5784d12db0d8a863a304917f08b` |
| `recon/b8c1_evidence_15.json` | `0x00450360` | cDestroySurface::Draw (vtable[6]) | `ev_11343c606d248c4b13941822939ece3dabc35f9f81d2033e71853f3a5533d912` |
| `recon/b8c1_evidence_16.json` | `0x004502b0` | cDestroySurface::Update (vtable[9]) | `ev_ea4271718d84da9bbcd97e2b04a4a888b04153a1780b525c83b408fdb923b092` |
| `recon/b8c1_evidence_17.json` | `0x004501c0` | cDestroySurface::Hit (vtable[37]) | `ev_8167f477ac6638004cd11e8f92553da52ce4d85dd52af88abd8c553cc476f9fd` |
| `recon/b8c1_evidence_18.json` | `0x0045e330` | cElevator::ReadProperty (vtable[0]) | `ev_c04b4fab509f752c67956b26b2524a152de3ba808012df8d07545ddf3dfe966f` |
| `recon/b8c1_evidence_19.json` | `0x0045d5e0` | cElevator::Dtor (vtable[2]) | `ev_60f47a9392ab73e8fe8c462740a6fe35352b4fd4a90ab42e34ff9bf2833b565f` |
| `recon/b8c1_evidence_20.json` | `0x0045d6e0` | cElevator::Init (vtable[5]) | `ev_eb1a86f48d44589b2f4dff004191b573b34b53c4d84d38a27621ca08c11cacc0` |
| `recon/b8c1_evidence_21.json` | `0x0045da70` | cElevator::Update (vtable[9]) | `ev_44680164b336800c5a54bb20eb659e49ce3139fd62533fecb349bf29cfb5a4df` |
| `recon/b8c1_evidence_22.json` | `0x00439ba0` | cUnit::PostUpdate (vtable[12], shared) | `ev_d471c504ad9b4b33609bb19a0c639a1db3ae994fe45751b97129e259ddb423a2` |
| `recon/b8c1_evidence_23.json` | `0x0045e310` | cElevator::Contact (vtable[13]) | `ev_d4446a62f3dae81406e455a1edb96821115cc2b1ee0a27859688c473558561a2` |
| `recon/b8c1_evidence_24.json` | `0x0045e4f0` | cElevator::GetSweepBounds (vtable[31]) | `ev_87b4224b901c1c06247e73648baa334cee252f711ab726747d28a4b48649376a` |
| `recon/b8c1_evidence_25.json` | `0x0045d8e0` | cElevator::Reset (vtable[40]) | `ev_550eed2c5cfb77c52468ac23ad9850bdae7ac074c9d0c39d30306a87ec34046a` |
| `recon/b8c1_evidence_26.json` | `0x00456530` | cBox::ReadProperty (vtable[0]) | `ev_5cbfb94d034d239077b6f6404ba817ee93d99f02fadb76bd769f9b92354b2990` |
| `recon/b8c1_evidence_27.json` | `0x00456420` | cBox::Contact (vtable[13]) | `ev_94805f0713a2e7a9d30bf8c2ea70694aae7cc6cdcf4d1c22c1d6491d714acbe3` |
| `recon/b8c1_evidence_28.json` | `0x004562c0` | cFallSurface::ReadProperty (vtable[0]) | `ev_ffb19c421745f83fa4ee4d76d19089629081dc7bb650bec84691f162982e1169` |
| `recon/b8c1_evidence_29.json` | `0x00453230` | cFallSurface::Init (vtable[5]) | `ev_531d6f4327f99f6fbca6230832d72299e1a1da966df1d525542448ca58c56a6b` |
| `recon/b8c1_evidence_30.json` | `0x004533c0` | cFallSurface::Draw (vtable[6]) | `ev_325b86a59ec1369fcd0c7947fed741fbbb0e28829aef1699f0ec20991d7171ea` |
| `recon/b8c1_evidence_31.json` | `0x004532d0` | cFallSurface::Update (vtable[9]) | `ev_4628f9f07ecb6fe16f44733203ea609965d919f259f40b82bd41df7abb89b221` |
| `recon/b8c1_evidence_32.json` | `0x00456340` | cFallSurface::Reset (vtable[34]) | `ev_5785ec593588ca26fd07fea971ccfb6728e2b49d10b0c45f93abca178228f4c5` |
| `recon/b8c1_evidence_33.json` | `0x00456370` | cFallSurface::Trigger (vtable[37]) | `ev_aa757e6208670927a4c7bb6280728c65421f85bb60798a5c988644eb3590975a` |
| `recon/b8c1_evidence_34.json` | `0x00470c30` | cJumpad::LaunchHero helper | `ev_56ad2636ad3ab12459967efef5753b29cc96f30293f1346fab042fdf6cc466df` |
| `recon/b8c1_evidence_35.json` | `0x004757c0` | cStair::UpdateLadder helper | `ev_d8d50ffee28de90808543e8112870d3ca2c9172ba5374c9d363781088f85d6b7` |
| `recon/b8c1_evidence_36.json` | `0x00475520` | cStair::UpdateRope helper | `ev_ff8fcf1527cc89ad7c685aeba649cad72e2c17be83786999eed4d7165f601570` |
| `recon/b8c1_evidence_37.json` | `0x0045d350` | cBox::SpawnDrops helper | `ev_0485ce91b3b786337c1cf0dc865810fa35c7dd9d8a773695c15bf628c26470e7` |
| `recon/b8c1_evidence_38.json` | `0x0041d3c0` | cHero::Contact | `ev_7f666f786daaa06b48f6e35a480cce0b359157c392ddf15eac4b0d8364678200` |
| `recon/b8c1_evidence_39.json` | `0x00470ff0` | cJumpad::TriggerActive helper | `ev_1ba621f1a587aa6085d0f51bd6a03d8acc5b4c8e5322566f35f050fd8f464579` |
| `recon/b8c1_evidence_40.json` | `0x0045d650` | cElevator::SetState helper | `ev_06cedd70553eab26c97c5ab10880e250f9d529c7c3f695df86dfbabe5bd6b3ab` |
| `recon/b8c1_evidence_41.json` | `0x0045e5c0` | cElevator::SplineHelper | `ev_4afd919f9754c144ace4df09b3832370a133b67c2ac2829949372cbd178e1580` |
---

## 2. Corpus Tag & Parent Summary (`recon/b8c1_map_tags.json`)

| TypeID | Class | Instances | Maps | Parent `typeId`s | Custom Instance Tags |
|---|---|---|---|---|---|
| `208` | `cDestroySurface` | 103 | 4 | `100` (`cFolder`: 103) | None (uses `51`, `39..45` only) |
| `209` | `cJumpadBack` | 21 | 3 | `100` (`cFolder`: 21) | None (uses `51`, `39..45` only) |
| `1101` | `cElevator` | 194 | 25 | `none`: 136, `100`: 58 | `53(4)`, `54(2)`, `55(2)`, `56(1)`, `57(6)`, `58(2)`, `59(1)`, `60(2)`, `61(1)`, `62(2)`, `63(2)`, `64(6)`, `65(6)`, `66(6)` |
| `1102` | `cJumpad` | 328 | 31 | `none`: 307, `100`: 21 | `67(2)`, `68(2)`, `69(5)`, `70(6)`, `102(2)`, `103(2)`, `136(5)` |
| `1109` | `cStair` | 6,999 | 24 | `100` (`cFolder`: 6,999) | `100(6)`, `101(6)` |
| `1116` | `cBox` | 722 | 25 | `none`: 722 | `145(6)` |
| `1117` | `cFallSurface` | 183 | 8 | `none`: 183 | `126(2)`, `127(2)`, `137(4)` |

---

## 3. Per-Class Verified Mechanics

### 3.1 `cStair` (`1109`, vtable `0x5ff4d4`, base `cWayPoint`)
- **Tags:** `99` (`0x63`), `100` (`0x64`), `101` (`0x65`) (`0x474ed0`). All 6,999 instances are children of `cFolder` (`100`).
- **Behavior:** `0x4753d0` initializes chain slope `(fVar3 - fVar2) / fVar4` between first and last child in folder unless `(flags & 2) != 0` (vertical/hanging rope). `0x475320` updates the chain when not disabled: calls `0x4757c0` (bridge/ladder sway, `0.95` damping) or `0x475520` (pendulum rope, `0.9` damping, `0.02` angular restore). `0x474e90` resets position and velocity on restart.
- **Hero contact (`0x41d3c0`):** When `sVar1 == 0x455` (`1109`) and parent folder has `>= 2` children, hero checks proximity to the stair/rope node and latches (`+0xef4` / `+0xefc`).

### 3.2 `cJumpad` (`1102`, vtable `0x5ff38c`, base `cUnit`)
- **Tags:** `67` (`0x43`), `68` (`0x44`), `102` (`0x66`), `103` (`0x67`) (`int16` velocity components `/ 100.0f`); `69` (`0x45`, `boost_ms`); `136` (`0x88`, rotation speed); `70` (`0x46`, variant `0..14`) (`0x472fb0`).
- **Variants (`0x470a20`):** `0..14` map to `j_ground` (`island_ground.ini`), `j_lava_ground`, `j_lava_air`, `j_explode`, `j_forest_ground`, `j_forest_air`, `j_forest_explode`, `j_ice_explode`, `j_ice_ground`, `j_ice_air`, `j_ice_sphere`, `j_desert_explode`, `j_desert_ground`, `j_desert_sphere`, `j_desert_rotate`.
- **Contact & Launch (`0x470fc0` -> `0x470c30` -> `0x470ff0`):** Triggers on hero (`0x3e9`) when `state == 0` and `rotate_speed == 0` (non-rotating). Rotates `(vx, vy)` by current angle, calls `FUN_0041bed0` (hero bounce), sets active animation (`state = 1`), sets cooldown from variant `time`, and plays variant `sound`. `0x470940` resets state, cooldown, and position.

### 3.3 `cJumpadBack` (`209`, vtable `0x5ff434`, base `cDynamic`)
- **Draw (`0x473450`):** Decorative background sprite with UV-scroll/tiled (`proto_flags & 0x200`) and rotation support; no collision or update override.

### 3.4 `cElevator` (`1101`, vtable `0x5fee8c`, base `cUnit`)
- **Tags (`0x45e330`):** `53` (`0x35` initial delay), `54`/`55` (`0x36`/`0x37` `dx`/`dy`), `56` (`0x38` `move_ms`), `57` (`0x39` `wait_for_hero`), `58`/`59` (`0x3a`/`0x3b` `sag_y`/`sag_ms`), `60` (`0x3c` `easing_percent`, default `100` in `0x45d6e0`), `61` (`0x3d` `pause_ms`), `62`/`63` (`0x3e`/`0x3f` `grow_w`/`grow_h`), `64` (`0x40` `fade_alpha`), `65` (`0x41` `flip_x`), `66` (`0x42` `spline_mode`).
- **State Machine (`0x45d6e0`, `0x45da70`, `0x45d650`, `0x45d8e0`):**
  - `0` (WaitForHero): transitions to `2` when hero steps on (`0x45e310` sets `+0x200 = 1`).
  - `1` (Moving): advances `timer += 10` up to `move_ms`, applies `pow(t, easing_percent * 0.01)` interpolation, updates `grow_w`/`grow_h` and `fade_alpha`, clears solid flag (`+0x6c = 0`) if `w <= 0 || h <= 0 || (fade_alpha && alpha < 17)`, plays `ELEVATOR_START` / `ELEVATOR_FINISH` (or `PLATE_START` / `PLATE_FINISH` in `0x45d650`).
  - `2` (PauseAtStart) / `3` (PauseAtEnd): waits `pause_ms` (or `initial_delay_ms` on first cycle) then transitions to `1`.
  - Computes per-tick `(delta_x, delta_y)` at `+0x1d0/+0x1d4` (applied in `0x439ba0`), plus sag offset (`sag_y`) when hero stands on it.

### 3.5 `cDestroySurface` (`208`, vtable `0x5fe734`, base `cDynamic`)
- **Init (`0x450250`):** Loads `DATA\OBJECTS\CRACK\crack.tga` (9 frames), sets `hp = 3`, `crack_timer = 0`, `target_timer = 0`.
- **Hit (`0x4501c0`):** Decrements `hp`, sets `target_timer = 500 - (hp * 500) / 3`. Propagates hit across parent `cFolder` siblings and plays `BREAK_SURFACE`.
- **Update (`0x4502b0`):** Advances `crack_timer += 10` toward `target_timer`. When `hp <= 0 && target_timer >= 500 && crack_timer >= 500`, disables all siblings in parent folder (`*puVar1 &= ~1`) and plays `DESTROY_SURFACE`.
- **Draw (`0x450360`):** Draws crack frame `(crack_timer * 9) / 500` when `crack_timer < 500`.

### 3.6 `cBox` (`1116`, vtable `0x5fe884`, base `cUnit`)
- **Tags (`0x456530`):** `145` (`0x91`, box kind `0..2`).
- **Contact (`0x456420`):** On hero (`0x3e9`) or enemy/projectile (`+0x6c == 0x80` or `0x10`) contact: bounces hero (`{0, -1.7f}` via `0x41bed0`), spawns drops via `0x45d350`, plays `"BOX"` (`0x5fe878`), and disables the box (`+0x30 &= ~1`).

### 3.7 `cFallSurface` (`1117`, vtable `0x5fe7d4`, base `cUnit`)
- **Tags (`0x4562c0`):** `126` (`0x7e` `shake_x`), `127` (`0x7f` `shake_y`), `137` (`0x89` `delay_ms`, default `500` in shipped maps).
- **State Machine (`0x453230`, `0x456370`, `0x4532d0`, `0x456340`):**
  - `0x456370` (Trigger): sets shaking `+0x1ec = 1`, plays `SHAKE_PLATE`.
  - `0x4532d0` (Update): increments `timer += 10`. When `timer > delay_ms`, removes static collision, sets falling `+0x1ed = 1`, plays `FALL_PLATE`. While falling, `vy += 0.3f` per tick until offscreen (`+0x1ee = 1`), then respawns after `5000` ms (`0x453260`).
