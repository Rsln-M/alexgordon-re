# B8f Binary UI/Shop Evidence & String/Glyph Audit

**Date:** 2026-12-09  
**Target:** `AlexGordon.exe` (SHA-256 `425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b`)  
**Tooling:** `rea@7.0.0` + Ghidra `12.2` (read-only ephemeral sessions) + read-only inspection of `data/Resources.dtm`, `data/Resources.xml`, `data/images/font/*.txt`, and all 51 `.map` files.

---

## 1. Evidence Bundles

| File | Address | Subject | Evidence ID |
|---|---|---|---|
| `recon/b8f_evidence_01.json` | `0x4a93e0` | `CShopMenu::~CShopMenu` | `ev_505c2575a4fa6f3f1c7b13cc31a94f06b415e1c7a20beb29a21bc535d10dc6e0` |
| `recon/b8f_evidence_02.json` | `0x4a98f0` | `CShopMenu::Update` (slot 22) | `ev_bf203ccb2b17b97d042e85b45a1cfb10dee8fac58d489a70dbccea7b7a69ff63` |
| `recon/b8f_evidence_03.json` | `0x4aa380` | `CShopMenu::MouseDown` (slot 54) | `ev_a47377615109552e60bd3cdd286b93131bb4b8c03f6a4626fbbfca257a197688` |
| `recon/b8f_evidence_04.json` | `0x4a26d0` | `CLevelUp::~CLevelUp` | `ev_9528c2866e395c582d6022436ebe38f85e498cb2a6a222bf28520804188471ed` |
| `recon/b8f_evidence_05.json` | `0x4a2eb0` | `CLevelUp::Update` (slot 22) | `ev_8f88f8be...` (see JSON) |
| `recon/b8f_evidence_06.json` | `0x4a3290` | `CLevelUp::Draw` (slot 24) | `ev_05b28f623881eaaad361ecd80db20a2c646bad014d3276b526126ba5aef5d46f` |
| `recon/b8f_evidence_07.json` | `0x4ab0e0` | `CFinalMenu::~CFinalMenu` | `ev_b9cbb0c7239e407c358ebd204f7fb3efad562f2c9cb1b63fe695f48f8645baba` |
| `recon/b8f_evidence_08.json` | `0x4ab240` | `CFinalMenu::Update` (slot 22) | `ev_641f2e9a790ee16ae16374bb16a13b9c4f6b332d9902e2b7d788517836a660da` |
| `recon/b8f_evidence_09.json` | `0x4a6720` | `CMapMenu::~CMapMenu` | `ev_77bb7c2f7f4603f9e1e3eb958ba0119b6dd09f06ad32b7f7e114af1ebf522318` |
| `recon/b8f_evidence_10.json` | `0x4a8c70` | `CMapMenu::MouseUp` (slot 54) | `ev_dbfa0fdda14d3d6be1735098430f5745f1d04681aea6aba52ca3ed5104e90db8` |
| `recon/b8f_evidence_11.json` | `0x4a9d20` | `CShopMenu::MouseUp` / buy (slot 56) | `ev_d68bd23823c9ee2c1d3c836d7cc6cabac06729b21a1ca652ed42d6ed32ab1faa` |
| `recon/b8f_evidence_12.json` | `0x4a91d9` | `CShopMenu::CShopMenu` | `ev_7edba3dfc031fd3d7db875733afbf5592fc1929e4ec248b756feca170e1a0fe9` |
| `recon/b8f_evidence_13.json` | `0x4aa6e0` | `CShopMenu` category init | `ev_97a6609252aac24aad9d1e3959c32c84d3ab5a5689fc8b5b3ad8b13262630774` |

---

## 2. Verified Behavior

1. **Island Shop (`CShopMenu`, `0x4a9170` / `0x4aa6e0` / `0x4a9d20` / `0x4a98f0`):**
   - 4 upgrade categories (`home`, `land`, `ship`, `veran` in `mnShop`), each with 5 tiers (`01..05`).
   - Prices are read from `_iCost` on `spr_<cat><01..05>` in `Resources.dtm` (`Resources.xml`), and are identical across all 4 categories:
     - Tier 1: `3000`, Tier 2: `9000`, Tier 3: `15000`, Tier 4: `21000`, Tier 5: `27000`.
   - Currency is the player's accumulated score/money (`profile + 0x34`), and per-category tier is stored at `profile + 0x44 + cat` (`0..5`).
   - Shop purchases are purely cosmetic island progression (no effect on `HeroSimulation` physics/combat/stats).

2. **Level Complete (`CLevelUp`, `0x4a2eb0` / `0x4a3290`):**
   - Sequentially reveals `txtScoresVal`, `txtStarsVal` (`"%d / %d"`), `txtSecretsVal`, `txtMonstersVal`, and `txtTimeVal`.

3. **Overworld (`CMapMenu`, `0x4a8c70` + `b8b_evidence_09.json`):**
   - `cMapPoint` (`211`) stores `world` (`tag 160`), `level` (`tag 161`), `stars_required` (`tag 162`), and `bonus` (`tag 164`).
   - Selecting a locked node or a bonus node with `total_stars < stars_required` triggers `dlgNotStar` / unavailable notice.

4. **Ending (`CFinalMenu`, `0x4ab240`):**
   - Sequences `epilog0.ini` → `epilog1.ini` → `epilog2.ini` with `final0`..`final6` dialogue strings and a `skip` button.

5. **Font Glyph Coverage & `Resources.dtm` Strings (`recon/b8f_dtm_strings.json`):**
   - `PosterBodoniBT.txt`, `Statistic-Dark.txt`, `Statistic-Light.txt` (`FONT_GENERAL`), `buble.txt` (`FONT_TUTORIAL`), `menu.txt`, and `story.txt` each contain `159` glyphs covering 100% of `A-Z`, `a-z`, `0-9`, and ASCII punctuation `!(%` plus Cyrillic. (Note: `stage.txt` has `0/26` uppercase/lowercase Latin letters and `stage_name.txt` has `2/26` uppercase / `1/26` lowercase — neither is used for English text.)
   - `Resources.dtm` `blockC` has `290` CP1251 Russian strings, including `78` `tu_*` keys matched across all 51 `.map` files (out of `80` `tu_*` keys in `blockC`), all `50` `mapW-L` level names, `final0..6`, `credits`, `shop_*`, and `txtControls`/`txtKey*`.
