# B6d1–B6d2 portable saves handoff — 2026-11-06

User authorized with “go”. Contract and implementation/automated checks are
complete; graphical acceptance pending. B6 stays OPEN; B6c visual recheck stays
pending. Settings/audio/Android and English implementation remain later work.

## Implemented

Pause **Сохранить** writes one portable slot, without unpausing. Main-menu
**Продолжить** appears when a valid compatible save is available and reloads
from disk. Successful load resets the input/time barrier; failure leaves a
usable main menu. Russian status and detailed stderr errors cover failures.
New game does not delete or overwrite the prior slot; Save explicitly replaces it.

Continue resumes at the last checkpoint, otherwise original spawn, preserving
score/collection totals, lives/health/stars, static-pickup removal, activated
checkpoints, defeated-turtle tombstones and found secrets. Motion/clocks/RNG,
presentation, tutorial prompts and uncollected dynamic loot reset; surviving
enemies restart. Save is restricted to living normal map1-1 sessions. This is
portable policy, not a reconstruction of original saves or active-session snapshots.
Contract and framing: [B6d1](b6d1_save_contract.md).

The v1 little-endian codec bounds files to64KiB, verifies framing/checksum and
validates scalar/list invariants. Restore validates map/WRF fingerprint and all
source IDs against expected families before mutating a session. No legacy
import. Fingerprint does not cover other asset configurations or prevent hostile
tampering. One workspace-local ignored slot: `port/saves/continue.ags`.
`--save-dir` is restricted below `port/saves`; symlinks rejected. Inspect/trace/
smoke modes never access save storage. POSIX exclusive temp write, fsync, checked
close and same-directory atomic rename preserve the old slot on pre-rename
failure. A stale `continue.ags.tmp` blocks later saves safely; inspect/remove it
with the app closed. Concurrent writers and directory power-loss durability are
not promised. Android save-root integration belongs to B7.

## Verification

- Production build and final test build without warnings; final log
  `b6d_build_final.log` (initial warning fixes retained in earlier build logs).
- Full56/56 CTest PASS198.76s, retaining all54 previous entries:
  `b6d_tests_final.log`.
- Final focused5/5 PASS18.71s after adding process-reload and menu-feedback
  tests; production code unchanged from full regression. Details in
  `b6d_focused_final.log` / `b6d_focused_details.log`.
- Save unit241 checks / corpus272 checks: exact canonical roundtrip, every
  truncation and payload/checksum corruption, version/size/list/health errors,
  failed-write preservation, symlink/escape rejection, source-family rejection
  before mutation, real pickup-route replay without duplicate rewards, checkpoint
  continuation, health/lives/stars/secrets/tombstones, death rejection, separate
  executable process reload and restored-state evolution at five render rates.
- Final menu geometry/feedback19565 checks; existing flow143/379 checks PASS.
- Allsix prior1000-tick CLI schemas at30/60/100/120/144 simulated render Hz
  match accepted baseline (30 comparisons); all233 executable/src/prompts hashes
  unchanged: `b6d_trace_comparison.json`. Aggregate hashes/results:
  `b6d_verification.json`. `git diff --check` PASS; saves ignored.

No original or portable GUI execution, fresh binary session, installation,
original asset changes/copies, host changes, Git mutation or push. Tests prove
portable policy and regression behavior, not original runtime equivalence.

## User review / next scope

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Start/play, collect pickups and activate a checkpoint; pause → Сохранить;
quit through the menu; relaunch → Продолжить. Verify checkpoint/spawn location,
retained progress/health/lives and once-only pickup rewards; pause remains held
after Save. Also recheck B6c pickup flights, exit details and water textures.
B6 remains OPEN. STOP; settings/audio need separate authorization.

## User-managed commit

Branch path-b6, starting clean at18a147e. No branch switch needed.

```bash
git add NOTES.md RESUME.md port recon
git diff --cached --stat
git commit -m "feat: add portable checkpoint saves and Continue flow"
```
