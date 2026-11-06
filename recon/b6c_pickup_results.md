# B6c pickup collection presentation — 2026-11-06

The hero view now keeps a captured animated pickup sprite after its source actor
is disabled, flies it to its HUD destination, and plays the original additive
arrival glow/sparks. Rewards/contact state are unchanged. Presentation lives in
`PickupEffects`, outside `LevelSession`, and advances once per gameplay tick.
Pause/focus/modal stops its clock; retry preserves effects; new game clears them.
Screen-space positions stay fixed when the world camera moves.

## Evidence

Fresh immutable-source Ghidra12.1.4 session, expected executable SHA256;
final export `b6c_pickup_evidence_05.json`,54 records. Earlier incremental
exports are retained. `b6c_pickup_evidence_index.json` lists selectors and
old/fresh IDs:13 exact historical observations reproduce normalized results.
Session closed without annotations or snapshot. No original execution.

- Collection `0x45b570` disables the source after context callback; numeric
  rewards `0x410980` remain immediate. Fresh old IDs reproduce:
  `ev_3d478a30b03639a7332cec4feb1b9e3b9b1393a034105c0f1f4780d8844535d2`
  and `ev_9b2823cef5998ff30730a1788cee9dc09ac3d607fa3434e08cb07caa11ccf853`.
- Callback assembly `0x47dc60`, ID
  `ev_41b3fc56901d7550050bed211e3522c37692879a9adc0366d7eae559fc707bf4`,
  routes coins to context+14f0, life/health to+14d8, star to+14c0.
  Context is game+a0, so these are game+1590/+1578/+1560: score/life/star
  text coordinates loaded by constructor `0x478a90` from game_menu.ini.
  Health shares the life target. Actual corpus targets45,24 /75,572 /430,24.
  Pseudocode's malformed broad condition is superseded by these assembly gates.
- `0x47db80` captures source screen coordinates, definition and current frame;
  `0x47e7b0` packs the flight, choosing slow mode when kind>1. Fresh IDs
  `ev_41a056db1f9be9f2897c0e34623a7db022285c1e963bddedf9f4a2ce4692762e`
  and `ev_709960ba95c78385e4fabadd72c4bef0a32186c411c7adeecb74ecef80e178eb`.
- `0x42c130` allocates100 flights/300 particles; `0x42c690` reuses oldest
  flight on saturation. `0x42bcb0` copies frame/clip and initializes heading;
  `0x42be50` advances animation/timer10ms, retires when distance-oldSpeed<1,
  turns toward destination, then accelerates and integrates position.
  Assembly IDs `ev_4cc4dd88c4c478c0dcb2e5b29385854311a810f91ff55faf78df6633cb1538e1`
  and `ev_08050a469bb01230b963fe86d8c74ca5dfbbfb720277a421035f2c1dffda6f29`.
  Draw `0x42c060` preserves animation offsets and renders in logical screen
  coordinates; pool draw `0x42c5d0` follows the HUD in `0x47a440`.
- Table read `0x628ab4`,56 bytes, ID
  `ev_230d5484445485a945cda53d1cf327fd3ab1e240a159db0716271a0874702144`:
  coin initialSpeed0, acceleration.5, maximum20, full-turn limit;
  slow initialSpeed0, acceleration.05, maximum8, initial aim400,300,
  turn ramp over10000ms with exponent2 (fresh0x60d1f0 read).
  Angle difference wrapping is `0x41f890`.
- Arrival `0x42c280`, emitter constructors `0x42ca60`, update `0x431f50`:
  one glow_spot150ms, two firework_spark plus two bomb_spark250+rand<150ms.
  Spark radial spread24, velocity radius1.5, gravityY.01; all additive/white.
  Glow scale5/2.5/0, alpha0/64/128 with knee.3; spark scale1,
  alpha0/128/0 with knee.1. Exact fresh IDs/constructor instruction ranges
  are in `b6c_exit_results.md` and `b6c_exit_evidence_13.json`, reviewed by root.

The sprite strips still use existing external definitions/images/masks;
three additional arrival images and two configuration hashes are recorded
in `b6c_pickup_assets.json`. No asset bytes are retained here.

## Verification and limitations

Final focused pickup unit/corpus PASS as part of `b6c_focused_final.log`.
Checks include all five kinds, captured strip frame, numeric acceleration,
HUD anchors, bounded pools, arrival counts/radius/lifetime, invalid input,
retirement, all181 once-only rewards, no state/RNG mutation, screen anchoring,
pause/reset and exact visual-state traces at five simulated rendering rates.
Root milestone verification supersedes intermediate builds/tests.

Math-library identification as atan2/fmod/sqrt/cos/sin is inference from
game call sites; no library implementation was reverse engineered. Particle
keyframe interpolation uses normalized linear phase, as in the bounded exit
helper; the opaque phase wrapper remains provisional. Independent visual seed1,
draw-time tint white, x87 precision, exact global pool contention and original
runtime/GPU equivalence remain unestablished. Idle collectible glow effects
are outside this collection-trigger correction. User visual recheck required.
