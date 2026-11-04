# B5a inventory and implementation handoff — 2026-11-04

**B5a DONE; B5 gameplay implementation has not started.** B4 is DONE through
the user's double-jump acceptance; see b4_completion.md. This authorized unit
adds investigation tooling, metadata exports and a dependency plan, with no
changes to portable gameplay. Stop here pending approval of the next unit.

## Inventory and coverage

Local corpus observations, not runtime observations: map1-1 has 128 prototypes,
3,524 instances and 39 layers. All 471 B3 skipped instance indices/offsets are
accounted for: one B4 hero, 461 other derived instances and nine secondary-image
plain instances. Detailed records are in b5a_instances.tsv and
b5a_inventory.json: prototype/string references, ordered tags, layer memberships,
body hashes, raw record offsets and candidate geometry. Original B3 coverage
and B4 trace artifacts remain unchanged.

Factory 0x40d460 and constructors below freshly identify the types. Constructor
identity does **not** establish gameplay semantics. Full fresh IDs, prior IDs
where present, and query limitations are in b5a_evidence_index.md. Final
cumulative authority is b5a_evidence_07.json (81 records); earlier numbered
bundles are checkpoints. Library calls are identified only.

| Type | Count | Class / constructor | B5 treatment and evidence limits |
|---|---:|---|---|
| 10 | 93 | cOmni / 0x40dec0 | Lighting candidates; full lighting deferred. No gameplay-free claim established solely from identity. |
| 100 | 1 | cFolder / 0x40d260 | Required grouping; instance524 has no layer or position tags. |
| 201 | 1 | cWaterPlane / 0x434df0 | Water presentation; hero water behavior investigated separately. |
| 202 | 5 | cWaterMirror / 0x4355e0 | Reflection presentation candidate; exact effect deferred. |
| 203 | 1 | cWaterBorder / 0x4351c0 | Water-edge presentation candidate; exact effect deferred. |
| 204 | 148 | cSkewTile / 0x432d50 | Terrain presentation candidates; do not assume these add WRF collision. |
| 207 | 8 | cTutorial / 0x4782b0 | Prompt callbacks at0x4783f0; full font/dialog system stays B6. |
| 212 | 1 | cSecretTrigger / 0x40e0b0 | Hero-bounds overlap and one-shot controller callback at0x428d50. |
| 213 | 10 | cCloud / 0x4592b0 | Background candidates; exact movement/presentation deferred. |
| 1103 | 181 | cStaticCoin / 0x45b450 | Mixed pickup family:177 coin proxies,1 ARMOR proxy,3 STAR proxies. |
| 1104 | 3 | cCheckpoint / inline0x40d460 | Required activation/respawn positions; callbacks0x458f60/0x459090. |
| 1105 | 1 | cEntrance / 0x460330 | Required exit interaction;0x46fce0 and hero0x41d3c0. |
| 1106 | 1 | cEntranceFlag / 0x40df40 | Exit's folder-linked flag,0x45ead0. |
| 1107 | 5 | cWarrior / 0x44a3b0 | Variant7 selects turtle.ini at0x44a530; behavior is still partial. |
| 1127 | 2 | cMapHero / 0x425fb0 | Caustic-image candidates in layer32; not additional type1001 spawns. Role remains provisional. |

Counts above sum to461. Separately, the nine type200 secondary-image instances
use prototypes118/119 (FENCE/PLANT4 references); the single type1001 hero is
already handled by B4. These categories must not become duplicate gameplay
actors. All 470 selected spatial records have exactly one layer and x/y tags;
the folder is the sole exception.

All selected records frame to exact EOF after a30-byte base prefix. Fresh
vtable reads show slot4=0x408360 for all15 nonhero classes except cFolder's
0x4059c0 thunk, freshly confirmed to read the same30 bytes. This supports
prefix framing. Geometry/property meaning still depends on each dispatcher:
0x408410 handles base tags39–45; custom dispatchers must forward those tags.
The generated inventory deliberately retains its conservative inference labels;
this report supplies the later prefix verification rather than rewriting it.
Successful framing does not prove interaction semantics or reader safety for
all other maps.

## Start-to-exit dependencies

1. **Decode and link objects before interactions.** Corpus entrance487 and
   flag488 both have parent_ref525. Reader0x408360, resolver0x40b110 and
   insertion0x405670 establish the1-based relation to folder524. Entrance
   callback0x46fce0 searches that folder for type1106, activates its state and
   advances its own state. Preserve this relationship, including a non-spatial
   folder; nearest-flag lookup would invent behavior. Hero0x41d3c0 separately
   recognizes entrance1105 and calls controller+0x20 before setting win state.
   The order/eligibility of these two sides still needs interaction-dispatch RE.

2. **Build shared bounds/contact dispatch and pickup effects.** Coin callback
   0x45b570 checks hero type1001, calls controller+0x44 and disables itself.
   Initializer0x45b4d0 indexes a controller definition table; dispatcher0x45b650
   handles tags75/157. Local tag75 values are0(small148),1(big29),13(ARMOR1),
   18(STAR3); STAR tag157 values are0/1/2. These correspondences are corpus
   observations; exact field assignment and definition-table initialization
   still require instruction-level follow-through. Controller candidate
   table0x5ffe34 contains0x47dc60 at+0x44;0x47dc60 calls0x410980. That base
   routine increments pickup count, applies a definition's score, adds1 to its
   health field for definition kind13 and increments a star counter for kind18.
   Do not implement armor protection merely from the ARMOR proxy filename.
   Full binding of map+0x170 to this context remains an integration RE gate.

3. **Checkpoint activation precedes death/restart.** Callback0x459090 accepts
   a hero once, marks activation, writes checkpoint x/y into hero+0x1d8/+0x1dc
   and triggers CHECKPOINT. The three local x/y candidates are(-1960,-560),
   (831,-179),(3409,-82). Initializer0x458f60 seeds its own initial position and
   animation. Those writes alone do not establish which objects/pickups reset,
   life accounting, whether other checkpoints clear, or the final respawn
   sequence. Recover these before implementing restart; B4's R is only a
   portable full-slice reset.

4. **Hazards and hero state cannot be limited to WRF.** Local map header first
   byte is0x0b; local WRF has124 segments with flags1:4,2:17,3:103. B4's saved
   loader interpretation maps the header to map+0x178 (saved, not newly reread
   here). Fresh0x414420/0x41ce50 test map+0x178 bits1/2 and hero bottom against
   y=0. Therefore water is a concrete gameplay investigation dependency,
   independently of water-plane reflection shaders. Which swimming, surface,
   falling and lethal branches map1-1 can reach remains unknown; do not invent
   a kill height or treat all water as cosmetic. Damage handler0x41d250 has
   invulnerability and death gates, applies an impulse and checks controller
   health. Hero update0x4126b0 has separate death/win states, animation waits
   and life/restart callbacks. Recover the reachable subset and controller
   reset policy before B5 hazard acceptance.

5. **Implement the five turtles, not every warrior variant.** Corpus tag145=7
   on all five;0x44b580 handles that tag and0x44a530 selects w_turtle/turtle.ini
   for variant7. Reset0x44a7a0 derives patrol endpoints from signed distance;
   corpus tag54 contains-200,-100 or100 when read as int16. Update0x44f080 has
   multiple states/timers; only reachable turtle states are required initially.
   Contact0x440bb0 forwards hero interaction to virtual+0xa8; its semantics
   are unresolved. Do not assume stomp-to-kill, damage amount or drop policy.
   Trace0x440bf0 and reachable turtle state helpers before implementing them.

6. **Finish exit and repeatability.** Entrance state machine0x460fe0 waits on
   flag timing;0x45ead0 increments flag time by10 and clamps its growth at500.
   Hero0x4126b0 waits through win states and invokes context callbacks; the
   candidate context completion handlers0x47d110/0x47c9b0 lead into player-flow
   UI. Entrance is at candidate(5984,-273), flag(6235,-153). Whether collectible
   totals or stars gate normal map1-1 completion is still unknown. B5 must
   recover that condition and expose a testable completion state, without
   pulling full menus or persistence forward from B6.

## Proposed small implementation units

These are proposals, not authorization. Each unit starts with its listed
evidence gate; if the gate cannot be resolved, stop that unit rather than
filling behavior with a guess. Record each completed unit in NOTES.md.

| Unit | Deliverable / interfaces | Evidence gate | Acceptance |
|---|---|---|---|
| B5b | Derived definitions in scene decoding, stable original instance IDs, folder links and bounded preserved tags. Extend existing SceneData/HeroLevel boundaries; pure gameplay types keep SDL/GLES out. | Finish per-class tag forwarding, active/interaction flags and original tick/contact dispatch order from0x40b1d0,0x408410,0x428f10 and its callers. | All471 skips accounted for without duplicate hero; entrance487/flag488 link to524; malformed parent refs and truncated derived tags diagnosed; folder has no fabricated spatial placement. Preserve B3 ledger as history. |
| B5c1 | Shared overlap events plus mixed pickup definitions, score/health/star state in a portable level session. | Definition loading and tag75/157 assignments; bind context callbacks and dedup/order before applying0x45b570/0x410980. | Small/big/health/star numeric effects match recovered definitions; pickup fires once; edge overlap and simultaneous contacts tested;177 coin proxies+1 health candidate+3 stars classified. |
| B5c2 | Three checkpoint actors, activation and stored respawn position. | Original checkpoint bounds/animations and activation ordering. | Hero-only one-shot activation writes recovered coordinates; repeated overlap and reset cases checked; build/test success distinct from conformance. |
| B5d1 | Reachable water/fall/hero damage states and animation clips. | Map flag interpretation and branch reachability from0x4126b0/0x414420/0x41ce50; required state helpers and damage0x41d250. | Water-boundary and hazard traces use recovered numbers; no invented lethal threshold; normal B4 traces retain expected behavior outside new states. |
| B5d2 | Death/lives/restart and checkpoint restore in the level session. | Follow0x4126b0 callbacks,0x410880,0x47c350 into actual restart; resolve object/pickup persistence and reset ordering. | Death animation and life accounting execute once; restore latest checkpoint or initial spawn; enemy/pickup reset matches evidence; game-over and repeated restart deterministic. |
| B5e1 | Turtle definitions, animation, patrol and terrain response for five instances. | Reachable variant7 subset of0x44a530/0x44a7a0/0x44f080 and state helpers; preset numbers from external turtle.ini. | Signed patrol extents and turn/timer behavior checked numerically; required states deterministic under different render schedules. |
| B5e2 | Turtle/hero contact, damage/defeat and any reachable drops. | Resolve virtual+0xa8 target0x440bf0, hero response and drop conditions. | Side/above/below contacts and immunity/repeated contact cases match evidence; defeat/drop runs once; no other warrior variants implemented incidentally. |
| B5f1 | Folder-linked entrance/flag and portable completion state/event. | Resolve eligibility/contact ordering, actual completion callback binding and any collectible requirement. | Locked/eligible/repeated contact tested against recovered conditions; exactly one completion; resetting permits another complete run. |
| B5f2 | Integrate secret trigger, required tutorial guidance, gameplay visibility and start-to-exit milestone. | Secret controller effect0x428d50; check whether deferred visuals mask gameplay or required guidance. | Deterministic full-level route reaches completion without teleport/debug bypass, repeats after reset and includes death/checkpoint recovery; user graphical acceptance; full regressions at milestone. |

For every new gameplay unit: focused synthetic and real-map checks, then
tick-indexed traces at simulated30/60/100/120/144Hz schedules including object,
hero and level-session state. Recover RNG/update ordering wherever it affects
those traces. Do not claim Android or GPU-rate validation yet. Full existing
regression suite at B5 completion; no full rebuild needed for this B5a metadata
and documentation work.

No public gameplay API changed in B5a. Planned minimum additions are derived
definitions/links, a session-owned object lifecycle and observable level
completion/restart events. Exact field layouts and policies are intentionally
deferred to the named evidence gates, not guessed in this inventory phase.

## Verification, exclusions and next action

The reusable tool uses --asset-root (game root containing data/) or
ALEXGORDON_ASSET_ROOT. It imports parse_map.recs without executing the historical
parser main. Output paths must be new; defaults refuse to replace this report's
inventory. Example from the repo root, with unused output names:

```sh
python3 tools/inventory_b5a.py \
  --asset-root '/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS' \
  --json recon/b5a_inventory_recheck.json --tsv recon/b5a_instances_recheck.tsv
```

Verification: JSON/TSV471 identities/offsets and exact partition; deterministic
regeneration;11 malformed synthetic cases,4 malformed real-map cases; missing
root, environment fallback and overwrite refusal. See b5a_verification.json for
the independent final check and artifact hashes. All471 candidate tag streams
reach exact EOF. This is framing coverage, not gameplay validation. Prior
automated B4 results remain unchanged; no new GUI/original execution occurred.

Deferred presentation candidates: full water reflections, lighting, cloud
movement, caustics and full skew/secondary-image fidelity. They remain in the
ledger; implement enough visible geometry to make the route unambiguous if
later playability exposes a concrete blocker. Full HUD/fonts/dialogs/audio,
settings and saves remain B6; Android packaging remains B7. Essential tutorial
instructions may use a minimal portable prompt pending B6; its appearance is
provisional. No original assets were copied or modified; no dependency,
host/configuration or Git changes occurred. Current branch remains path-b4;
user supplies checkpoint/path-b5 before gameplay implementation.

**Next proposed authorization: B5b only.** Top unresolved dependencies are
interaction ordering/context binding, water/damage reachability and restart
persistence, turtle contact outcomes, and normal exit eligibility. These are
specific investigation targets, not requirements to reconstruct every class.
