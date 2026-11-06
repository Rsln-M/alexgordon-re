# B5f1 entrance and portable completion — 2026-11-05

**B5f1 DONE; B5 OPEN.** User approved the B5f1-only plan. Pending work on
user-managed `path-b5` at `b9a8634` is preserved; no Git mutations.

- Entrance487 resolves flag488 through authored folder524. Contact uses the
  recovered narrow doorway, with no coin/star gate in normal map1-1 mode.
  Flag growth/rise, alpha-derived door destruction, grounded victory playback
  and the post-animation wait lead to exactly one completion event.
- Completed gameplay holds with rendering retained and one terminal message.
  R starts fresh; Enter remains death/retry-only. Actor/pickup callbacks stay
  live while winning. A death endpoint earlier in the contact tick retains its
  already-consumed life; earlier pending death can be superseded by win.
- Separate `--completion-trace` adds seven columns without changing the
  existing hero/session/turtle/combat schemas. Terminal traces exit cleanly.
  New portable entrance definitions/simulation and completion state/event APIs
  remain independent of SDL/GLES gameplay logic.
- Static contract and limitations: `b5f1_entrance_evidence.md`. Fresh84 Ghidra
  records in `b5f1_evidence_16.json`;35 old exact selectors reproduce equal
  normalized results. Index records old/fresh IDs. Shared gravity value at
  `0x60d188` explicitly reuses historical REA byte evidence; fresh assembly
  verifies the reference. Ghidra closed without annotations or snapshot.

## Verification

- Clean Debug configure/build and final handoff rebuild PASS without warnings.
  Full **39/39 CTest PASS**, retaining all37 prior tests. Logs:
  `b5f1_build_final.log`, `b5f1_build_handoff.log`, `b5f1_tests_handoff.log`.
- **182 entrance checks PASS**: malformed/truncated inputs and links, exact
  doorway/float edges,785 alpha cells, flag/destruction timing, victory endpoint,
  numeric gravity, death/contact ordering, offscreen freeze/reentry, zero-scale
  drawing, one-shot completion, terminal hold and reset/recompletion.
- A1600-tick two-cycle fixture agrees at simulated30/60/100/120/144Hz; exported
 1600 rows/58 fields combine fixture tick, completion and existing session data
  in `b5f1_completion_final_trace_100.tsv`. The real-WRF fixture with one
  offscreen pause completes at538 ticks. These are relocated in-memory test
  fixtures, not an unaided full-level route or original runtime observation.
- Final binary preserves all four pre-B5f1 1000-tick schemas byte-for-byte at
  five rates (20/20 comparisons). Help/inspection, seven-field completion CLI
  and conflicting-schema rejection PASS. All233 immutable exe/src/prompts
  hashes unchanged; prior map/WRF hashes agree. Whitespace check PASS.
  Machine-readable verification: `b5f1_verification.json`.

## Run and remaining work

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Reach the doorway around world x6019. Check flag growth/rise, door
disappearance, victory and the one-time completion message; movement then
holds and R restores the door/flag. **Graphical acceptance remains pending.**

Rendering uses regular cells instead of the original jittered mesh; multipart
presentation is provisional. Particles, blink, lighting, sound and shake are
omitted. Destruction uses an independent seed1 RNG; original sharing remains
unknown. Earlier camera/x87/object-surface limits persist. No original or GUI
execution, dependency installation, asset copies/writes, host changes, retained
database edits or pushes occurred. Tests establish evidence-based conformance,
not original runtime equivalence.

Next unfinished unit: **B5f2**, the full-level route and required guidance/
visibility milestone. It needs separate approval. B6 and Android B7 remain
unstarted. STOP here.
