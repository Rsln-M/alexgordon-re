# B7c implementation and verification — 2026-11-09

Completion update — 2026-11-10: user reports all manual checks passed; B7c is
DONE at accepted import/persistence scope. See [B7c completion](b7c_completion.md).
The implementation-time status and verification record below are historical.

Status: **implemented and automated checks PASS; B7c OPEN for manual phone acceptance**.
B7d/e remain unstarted. User selected manual ZIP import and authorized the plan.

## Delivered units

- User-run `tools/b7c_prepare_assets.py`: read-only external `data/` inventory,
  data-only ZIP and UTF-8 SHA-256/size manifest; rejects symlinks, ambiguous
  names, binary files and output inside the repo/original tree. Detects source
  changes while packaging, refuses overwrite and removes failed partial output.
  Only `--check-only` was run on originals; no real game archive was created.
- Android `ImportActivity`: system picker, background extraction, progress,
  cancellation, readable retry and explicit Start. No new permissions or
  dependencies. GameActivity is private/singleTask in a separate game process;
  both processes hold an exclusive app-private file lock while using asset data.
- JVM-testable installer: complete ZIP directory, CRCs, manifest hash/size and
  startup-file checks; only ordinary data files are written into fresh staging.
  Limits:10000 files,128MiB/file,512MiB expanded total/ZIP,2MiB manifest,
  1024 UTF-16 units/path,16MiB free-space reserve. Rejects duplicate and
  case-colliding names, traversal/control paths and unexpected/missing entries.
- Verified staging promotes to `files/game`, preserving the previous install
  until promotion. Startup restores a valid backup after interruption between
  renames; incomplete staging is never launchable and is removed on retry.
  No power-loss durability claim. Reimport never touches `files/saves`.
  Existing C++ save/settings formats and desktop paths are unchanged.
- Manual transfer/import/persistence checklist: [device acceptance](b7c_device_acceptance.md).

The setup/import flow is new portable platform policy, not binary-derived game
behavior. No fresh binary facts, Ghidra session or runtime-equivalence claim.

## Verification

| Check | Result / evidence |
|---|---|
| Synthetic host importer/helper tests |15/15 PASS,3.231s; `b7c_import_tests.log` |
| Source corpus read/hash only |2364 files/100234932 bytes PASS; `b7c_corpus_check.log` |
| Home Debug configure/build |PASS, no native compilation needed; `b7c_desktop_build.log` |
| Full desktop regression |61/61 PASS,46.31s; `b7c_desktop_tests.log` |
| Final Android offline APK build |PASS11s; `b7c_apk_build_final.log` |
| APK inspection |PASS; `b7c_apk_verification.json`, `b7c_apk_check.log` |
| APK signature |apksigner exit0, v2 signature verified; `b7c_apk_signature.log` |

Tests exercise helper-to-Java round trip and matching extracted bytes, Unicode
and empty files, reimport/save preservation, missing manifest/startup/files,
CRC/hash/size errors, truncated ZIPs, traversal/duplicate/unexpected paths,
manifest/count/expanded-total/per-file limits, injected low storage, interrupted
extraction, concurrent-reader exclusion, backup recovery, stale staging symlink,
incomplete-stage readiness and source changes during archive creation.
All synthetic fixtures remain in ignored workspace build space.

APK: `port/platform/android/app/build/outputs/apk/debug/app-debug.apk`,
versionCode2 / versionName0.1-b7c. SHA-256:
`2b7bb626892bc54e81cf1e6ae706a47247390f14cf994cd2c0e59a23882b3202`.
Asset-free, six uncompressed arm64 native libraries, SDL_main export, dependency
closure, ELF/ZIP16KiB alignment, API26/35, no runtime permissions and
ImportActivity launcher all PASS. These are artifact checks, not phone execution.
The Java build notes deprecated Activity result/Back APIs, intentionally used
without adding an AndroidX dependency. The first Gradle sandbox run failed on
local sockets (`b7c_apk_build.log`); an approved offline retry succeeded
(`b7c_apk_build_retry.log`). No new downloads or dependencies were needed.

## Remaining acceptance and checkpoint

User-run phone import, menu/level launch, relaunch without reimport and actual
save/settings persistence are pending. The intended Xiaomi12Lite/Android14
properties and page size are still not measured. Close B7c only after these
results and focused fixes if needed; do not start B7d/e on this authorization.

No phone/ADB operations, real-asset ZIP creation/copy, original execution,
frozen-source/asset change, outside-project setup, install, Git mutation or push
by the agent. Existing pending home/B7b changes at582c7bd on path-b7 preserved.
Git is user-managed; the earlier checkpoint remains unmade.

For a checkpoint, first review/include the pending B7b/home paths listed in
[B7b completion](b7b_completion.md), then add these B7c files:

```sh
git add NOTES.md RESUME.md port/platform/android tools/b7c_prepare_assets.py tools/test_b7c_import.py tools/b7b_verify_apk.py recon/b7c_*
git diff --cached --stat
git diff --cached --name-only
git commit -m "feat: add manual Android asset import and persistence checks"
```

Review staged paths; original assets, generated ZIPs, APKs, SDKs, signing material
and saves stay excluded. No push.
