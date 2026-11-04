# B3 completion — 2026-11-03

**B3 DONE.** This report supersedes the visible-acceptance blocker in
`b3_results.md`; that report and its logs remain historical evidence.

After receiving the documented graphical smoke command and interactive
acceptance checklist, the user reported: “The test passed and controls work
fine.” This is user-reported acceptance of the smoke test and interactive
controls, not a Codex-observed graphical run. No individual pass output,
renderer details or additional runtime measurements were supplied.

The report resolves the remaining B3 visible acceptance blocker. The earlier
sandbox `x11 not available` failure is preserved; its cause remains unknown.
Prior Debug build and 13/13 CTest passes are recorded in `b3_results.md`.
No code changed or tests were rerun for this documentation-only closeout.

Implemented scope: bounded MAP/WRF readers, static map1-1 viewer, camera,
image resolution and complete 3,730-record coverage ledger. All original
conformance limits remain: static rendering is provisional for lighting,
batching, sampling and wrapping; derived bodies and secondary-image paths
remain unsupported. This acceptance establishes portable viewer usability,
not equivalence to the original game's runtime.

Next phase is B4, NOT STARTED and requiring separate authorization. Principal
dependencies are recovered update timing, WRF collision semantics, hero
movement/animation and deterministic input traces across rendering rates.
No installation, Git mutation, host change, original execution or asset copy
was performed. Session began clean on `path-b4` at `f3057ea`; branch naming
does not imply B4 implementation or authorization. Stop at B3 completion.
