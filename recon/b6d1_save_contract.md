# B6d1 portable checkpoint continuation contract

Portable policy, not a claim about original save behavior. Legacy import deferred.
Only normal map1-1 is supported. Save is explicit from pause during Playing
with positive health/lives. No autosave; new game does not erase a prior save.
One slot; successful Save replaces it. Continue reloads from disk.

Persist uint32 score/collected/stars/star bits/lives, positive finite health,
last checkpoint source ID, sorted unique IDs of removed static pickups, activated
checkpoints, currently defeated/removed turtles, and found secrets. Bind to map
and WRF byte fingerprint; validate IDs against the loaded object families.
Resume at authored checkpoint position (or original spawn), preserving health;
air resets through normal respawn. Enemies without saved tombstones reset.
Uncollected dynamic drops, movement/animation/RNG clocks, tutorial prompts,
exit transformation and screen-space effects reset. This may discard uncollected
loot; collected dynamic rewards remain in totals. Completion/death cannot be saved.
No next-level progression is invented for this single-level slice.

Format: AGSAVE01 eight-byte magic; little-endian u32 version=1; u64 map/WRF
FNV-1a fingerprint; u32 payload size; payload; u64 FNV-1a payload checksum.
Payload: seven u32 (score,collected,stars,star_bits,lives,IEEE754 health bits,
checkpoint ID or UINT32_MAX), then four lists (u32 count, u32 IDs) in
pickup/checkpoint/turtle/secret order. Maximum total size 65536 bytes; list
limit4096; no trailing bytes. Fingerprints/checksum detect accidental changes,
not malicious edits. Unsupported versions fail without touching the save.

Files: port/saves/continue.ags, optional --save-dir restricted below port/saves.
No storage access in inspect/trace/smoke modes. Reject escaping/symlink paths.
Exclusive temporary file creation, checked write/flush/close, same-directory
atomic rename; old save remains on any pre-rename failure. No power-loss
durability guarantee for directory metadata. A stale fixed temporary file
blocks future writes safely until removed with the app closed; the prior
slot stays loadable. Concurrent writers are unsupported. The storage adapter
uses POSIX I/O for Linux/Android; Android save-root integration remains B7. Missing/corrupt saves leave menu
usable, Continue hidden, Russian status shown; errors logged with details.

Acceptance: roundtrip; every truncation; corruption/version/size/list/ID/health
rejection; failed write preserves old slot; incompatible map; fresh-instance
resume and later once-only collection; input barrier/menu state and viewport
checks; prior regression retained. User launch/save/quit/relaunch/continue
review remains separate from automated tests.
