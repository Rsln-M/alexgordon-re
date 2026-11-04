# B5c1 mixed pickups and portable level session — 2026-11-04

**B5c1 DONE; B5 remains OPEN. B5c2 needs separate approval.** User authorized
this bounded unit with “go”. Pending B5b work on path-b5 at6f5310d was preserved.
No Git mutations, installations, host changes, graphical launch or original
execution. No frozen src/, prompts/, historical reports/traces or assets changed.

## Completed units

1. Fresh definition/controller and contact/registration evidence, starting from
   saved handoffs and querying only the required Ghidra functions.
2. Pickup definitions and stable spawns, pure no-response object contacts,
   numeric context effects and a LevelSession owning one hero plus181 pickups.
3. Hero CLI integration, layered animated pickup drawing, terminal collection
   feedback, fresh-session reset and complete actor/session traces.
4. Focused numeric/corpus/lifecycle tests, independent source review, full
   regressions, baseline comparison and evidence/artifact verification.

## Evidence and reproduced subset

Parent authority: b5c1_evidence_03.json44 records; contacts:
b5c1_contacts_05.json98 records plus contacts_06.json11 follow-up records.
Together149 distinct exact queries;35 reproduce identical saved queries.
See b5c1_definition_index.md, b5c1_contact_evidence_index.md and
b5c1_evidence_reproduction.json. Each import confirmed the original SHA-256,
Ghidra12.1.4 and ephemeral-source-immutable mode. Both sessions closed without
annotations, snapshots or saved-database edits. Reading these exports establishes
fresh static evidence, not runtime observation.

High confidence for these decoded assignments/callbacks; tests below establish
portable implementation checks, separately from binary-derived claims:

| Original address | Supported behavior |
|---|---|
| 0x45b650 assembly /0x405fd0 /0x4376e0 | tag75 assigns byte kind, tag157 assigns ushort star identity; constructor0x45b450 supplies zero defaults |
| 0x4101c0 assembly, strings0x5f0380..0x5f042c /0x45b370 /0x4012d0 | Kind-to-section table, bonus.ini uint16 score and animation loading |
| 0x45b4d0 | Kind-indexed context table, stride0x104; copy selected animation, keep authored activity geometry separate |
| 0x478a90 /0x409930 /vtable0x5ffe34 | game+a0 context is supplied to map constructor and stored at map+0x170; pickup callback+0x44 binds0x47dc60 |
| 0x45b570 /0x410980 | Hero-only collection; count/score effects; disable pickup and clear category |
| 0x47d9a0 /0x4108d0 | Normal initial health4/max5; float health setter clamps to0..maximum |
| 0x47dc60 assembly | Static kind18 stars set identity bit using low5 ID bits; decompiler's contradictory branch text is not used |
| 0x40acc0 /0x439ed0 /0x414100 /0x412fd0 | Movement/animation, object contacts, static WRF solving, then integration |
| 0x411960 /0x412310 /0x45b450 /pickup vtable0x5fecfc | Hero category1, interest0xffff, response0xb72; pickup category8 and null actor-query; no pickup physical response |
| 0x40d2f0 /0x40d360 /0x4015e0 | Axis-aligned selected animation bounds/polygon; roll angle does not rotate contact geometry |
| 0x439ed0 /0x4389c0 /0x439130 /0x4392c0 /0x43ac00 /0x43ac90 | Strict swept broadphase; evidence-derived independent-axis test; first64 contacts, stable ascending time/depth and counterpart dedup; counterpart callback first |
| 0x40a5d0 /0x407ea0 /0x40c6d0 /0x409650 /0x409790 /0x40c8c0 /0x40c970 /0x40a100 | Spatial grid insertion, viewport discovery/order, dedup and stale-registration removal |
| 0x4291a0 /0x429200 /0x406230 /0x40e740 | Strict viewport activity uses authored bounds; zero grace; inactive animations freeze |
| 0x474e30 /0x429290 /0x50b9c0 /0x45b5d0 | Activation restores fixed position only; deactivation/tick10 no-op; active tick9 advances animation |

Detailed grid/geometry/dispatch contracts and identification-only ceil/floor
wrapper evidence are in b5c1_contact_evidence.md. No library implementation was
reconstructed. An exploratory STL string selector was identified and excluded.

Local corpus observation: all181 pickups decode with source identity:
148 kind0 small coins (10 points),29 kind1 big coins (50), one kind13 health
(zero score), three kind18 stars (zero score, IDs0/1/2). Total defined score2930.
All are stationary, unparented, angle0 on unit-parallax layer27; hero42 is on
layer26. Authored small-coin bounds64×64 drive activity, while bonus.ini's44×44
box drives collision. Map12800×3000 yields a51×12 grid, halfspan6528×1536.

## Implementation and policies

New pickup_core reuses bounded scene/resource/image/animation readers. New
object_contacts is a pure C++ no-response rectangle query. LevelSession owns
definitions, stable pickup records, animation players, registration and context
state. HeroLevel's optional contact stage runs before its existing static solver;
the legacy hook-free path remains available. No duplicate hero is spawned.

Always-registered hero precedes spatial pickups. Cells are visited y then x,
entries retain per-cell source order and registration deduplicates spanning
objects. Already registered entries preserve order; inactive outside entries
are removed on a later viewport update. Collected entries remain disabled
tombstones in portable storage, are removed from active registration and never
respawn on camera entry. Re-scanning retained visible cells is equivalent to
new-cell-only traversal for this stationary/no-reenable subset; see contact
report follow-up. No claim of a general dynamic-object registry is made.

The viewport stores float bounds; center-to-cell conversion explicitly uses
nearest/even independent of host fenv. Map grid/activity use serialized bounds;
interaction uses selected animation bounds. Camera input remains the documented
B4 portable follow policy. A supplied unit-zoom Camera trace can independently
drive viewport tests. Original camera behavior and therefore full original
camera-dependent registration equivalence are not established.

The CLI draws pickup strips in their layers, hides collected entries and prints
collection feedback. `--session-trace` includes hero columns, counters/health,
every pickup phase/flags, registration order and current-tick event identities.
`--trace` retains its legacy columns. R creates a fresh portable session; it
does not claim original death/checkpoint restart or profile persistence.

Finite/positive/range checks, unsupported kind/geometry/parent/parallax modes,
special pickup-spawn maps, eligible one-sided or physical-response contacts,
oversized grids and arithmetic overflow reject explicitly as portable policies.
Original malformed-input behavior is not reproduced.

## Verification

- Final Debug configure/build PASS without warnings; full CTest27/27 PASS.
  Logs b5c1_configure_final.log, b5c1_build_final.log, b5c1_tests_final.log.
- Strengthened session checks rebuilt afterward: b5c1_build_final2.log and
  b5c1_session_final2.log. Session2/2 PASS, including the exact half-center
  cell-boundary regression under changed host rounding mode.
- New object contact tests58 checks, synthetic definitions and corpus181
  classification/strip/bounds tests. Numeric tests cover fractional health,
  maximum clamp, score wrapping and star identity bits.
- Integrated all181 pickups at a synthetic in-memory overlap:64/64/53 callbacks,
  score2930, health5, stars3/bits7, each source identity once. No proprietary
  fixture asset was written. Fresh reset restores pickups/counters independently
  of the still-unimplemented death/restart lifecycle.
- Spatial order opposes source order; y precedes x; spanning cells dedup.
  Authored strict-edge and nextafter tests, active offscreen retention/removal,
  animation freeze/resume, reentry order and collected nonrespawn all PASS.
- Real-map1000-tick full session traces agree at simulated30/60/100/120/144Hz.
  CLI100Hz1000-tick trace collects IDs604/609/610/605 for80 points; no duplicate
  event IDs. Its hero projection is byte-identical to b5b_trace_100.tsv and the
  accepted B4 roll baseline, including angle. b5c1_trace_comparison.json and
  b5c1_trace_100.tsv preserve the result.
- Independent review corrected nearest/even and float-boundary precision gaps.
  One intermediate test compile missed <cmath>; corrected before final passes.
  Historical artifacts, B5b decoder/tests and exe hashes remain unchanged;
  git diff --check PASS. Source/artifact hashes: b5c1_verification.json.

No new graphical run, original-runtime comparison, Android/GPU measurement or
visual pickup acceptance is claimed. Test determinism is evidence-based subset
conformance, not runtime equivalence.

## Remaining work / next action

Other actor families can affect original contact queues and ordering; this is
the hero/static-pickup projection. Original camera, batching/lighting, x87
intermediate precision, pickup presentation effects/glow/audio, HUD, profile
persistence and full-level gameplay remain outside this unit.

Next proposed authorization: **B5c2 checkpoints only**, recovering checkpoint
bounds/activation ordering and storing respawn position. Water/damage,
death/lives/restart/pickup persistence, turtles and exit remain later B5 units;
HUD/audio/saves B6 and Android B7 remain unstarted. Stop here.
