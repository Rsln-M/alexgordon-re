# B5e3 turtle detection evidence — 2026-11-05

Fresh Ghidra12.1.4 reads; immutable-source import; no annotations or target execution.
Bundle: `b5e3_evidence_01.json` (11 records). Session explicitly closed without snapshot.

## Result

For the supplied `data/objects/turtle/turtle.ini`, static evidence supports patrol
and contact damage, without sight-triggered chase/attack. No turtle simulation change
is warranted by this investigation. This is an evidence-based conclusion for this
asset preset, not an original runtime observation or a claim about every warrior.

- `0x44f920` reads the param keys and explicitly writes zero on failed lookup.
  Assembly `0x44fafc..0x44fb1c` binds run_dist to preset+0x24c;
  `0x44fba8..0x44fbc8` binds attack_dist to+0x25c;
  `0x44fdaa..0x44fdca` binds watch_dist to+0x298.
  `read_bytes 0x5fe4ac/268` and `0x5fdd1c/100` verify the key strings.
- `0x44ac70` requires positive run_dist plus a run animation before a chase
  target query. `0x44ab10` requires positive attack_dist plus attack clips.
  `0x44abc0` requires positive throw_dist plus throw configuration/clips.
- `0x450140` requires positive watch_dist plus the sleep animation. Merely
  having [sleep] in the asset does not enable sleep/watch behavior.
- `0x44ee90` dispatches those guarded action checks; normal idle/move states
  call it from `0x44f080`. Missing run/attack/throw distances therefore prevent
  the target-query path, independent of Alex range/facing. No numeric sight
  threshold or chase speed can be recovered for this preset because they are zero.
- `0x441410` reads context reaction flags; no distance default assignment
  appears in this inspected function. Broader powerup behavior remains outside scope.

Local read-only asset inspection: [param] contains accel, max_velocity, damp,
gravity, idle_damp and damage_power. It lacks run_dist, watch_dist, attack_dist,
throw_dist and throw_rapid; there is no [run] or attack/throw clip section.
No original asset was copied or changed.

## Old/fresh evidence IDs

Reading old reports was not treated as fresh verification. Exact prior queries
below were reissued; IDs are content-addressed and equal where results reproduce.

| Operation / selector | Prior ID (B5e1 bundle14) | Fresh ID | Result |
|---|---|---|---|
| procedure_pseudo_code `0x44ee90` | ev_0e3d646a2a9f767623051382ad4b81bc784b138da57061235102afae388d1a84 | ev_0e3d646a2a9f767623051382ad4b81bc784b138da57061235102afae388d1a84 | equal normalized result |
| procedure_pseudo_code `0x44f920` | ev_19eb677ee641b7c3506625e19790b15f05defe4aedcf9f6131b20e2cb633b631 | ev_19eb677ee641b7c3506625e19790b15f05defe4aedcf9f6131b20e2cb633b631 | equal normalized result |
| read_bytes `{'address': '0x5fdd1c', 'length': 100}` | ev_2d07d2456becea4ae6d9b8384c76d1b55e5f23f1ffd9dc39c632643f2c7786ca | ev_2d07d2456becea4ae6d9b8384c76d1b55e5f23f1ffd9dc39c632643f2c7786ca | equal normalized result |
| procedure_assembly `0x44f920` | ev_5ebec1d1f0454d8643af8c6ef147a8ada535aaefc6a08befeb3329dd2bf4424e | ev_5ebec1d1f0454d8643af8c6ef147a8ada535aaefc6a08befeb3329dd2bf4424e | equal normalized result |
| procedure_pseudo_code `0x44abc0` | ev_615a55133079320f155d2641ea261a339eb0145947812dc49462565242e5a9cd | ev_615a55133079320f155d2641ea261a339eb0145947812dc49462565242e5a9cd | equal normalized result |
| procedure_pseudo_code `0x450140` | ev_6a5b7fc0a7f02005da76140d6040a17978e6f0ba3691fd10629476caaf2c211b | ev_6a5b7fc0a7f02005da76140d6040a17978e6f0ba3691fd10629476caaf2c211b | equal normalized result |
| procedure_pseudo_code `0x44f080` | ev_8a6f8b3a8e575ca878c4f0e36ee62a94a544b3a709208ce76da25e60801339ab | ev_8a6f8b3a8e575ca878c4f0e36ee62a94a544b3a709208ce76da25e60801339ab | equal normalized result |
| procedure_pseudo_code `0x44ac70` | ev_c32ab00b30c45732d34c5e02182936b12721dac4b98d75023f06795b60e8fd18 | ev_c32ab00b30c45732d34c5e02182936b12721dac4b98d75023f06795b60e8fd18 | equal normalized result |
| read_bytes `{'address': '0x5fe4ac', 'length': 268}` | No exact prior query | ev_df2befdc10976b44a8453d27480c85db741fa6ed08b3675bca86e1166514d8ba | new query |
| procedure_pseudo_code `0x44ab10` | ev_ed047b41de1f6f4319aaef0c03c3d48f82e887de8d9e038cd384bf3d36cb5ffc | ev_ed047b41de1f6f4319aaef0c03c3d48f82e887de8d9e038cd384bf3d36cb5ffc | equal normalized result |
| procedure_pseudo_code `0x441410` | ev_fa5261ca1f3ee6172368387a0d59c33b5d9f6aee040d22a98e95beddeff21c22 | ev_fa5261ca1f3ee6172368387a0d59c33b5d9f6aee040d22a98e95beddeff21c22 | equal normalized result |

Claims outside this boundary remain unverified here. In particular, a different
game release or changed external preset may behave differently. User clarification
about an original sight-attack observation is pending.
