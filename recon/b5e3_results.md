# B5e3 correction and detection audit — 2026-11-05

User approved “go”. B5e3 DONE; B5 OPEN. User reports combat works, accepting
B5e2 interaction. Prior pending work preserved; no Git mutations.

- Corrected terminal feedback in port/src/hero_main.cpp: explicit labels for
  small/big coin, life12, health13 and star18; unknown-kind fallback.
  Collection feedback now includes lives. No simulation changes.
- Turtle sight response audited with fresh immutable-source Ghidra reads.
  Loader0x44f920 explicitly zeros missing run_dist/attack_dist/throw_dist/
  watch_dist. Guards0x44ac70/0x44ab10/0x44abc0/0x450140 require positive
  distances. Supplied turtle.ini omits them. Current patrol/contact behavior
  is supported; adding sight attacks would introduce unsupported behavior for
  this preset. No hidden positive default found in this inspected path.
  Report and old/fresh IDs: b5e3_detection_evidence.md. Bundle11 records:
  b5e3_evidence_01.json. Ghidra closed without annotations or snapshot.
- Full37/37 CTest PASS in b5e3_tests_baseline.log, including existing
  five-rate1300-tick combat/reward fixture, turtle fixtures and hero trace-rate
  check. Label edit has no simulation effect. Worker rebuilt hero successfully
  without warnings; root final target check up to date (b5e3_build_final.log).
  Source feedback inspection and --help PASS; no graphical acceptance run.
  No presentation-only unit tests added. Immutable source manifest unchanged,
  whitespace PASS. Verification: b5e3_verification.json.

Run rebuilt executable:

```bash
/home/user/re/alexgordon/port/build/alexgordon_hero --asset-root "/mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS"
```

Collect a life drop and check “Collected life” with the updated lives count.
No original/GUI execution, dependency installation, asset copies/writes or
host changes. Build/tests are separate from evidence-based conformance;
original runtime equivalence is unestablished.

Open: whether user observed sight attacks in a different original release or
preset (optional clarification pending), visual label acceptance, and earlier
shared RNG/camera/x87/object-surface limits. Next unfinished gameplay unit
B5f1 exit/completion then B5f2 route require separate approval. STOP.
