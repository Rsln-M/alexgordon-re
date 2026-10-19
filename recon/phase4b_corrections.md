# Phase 4b — corrections: F-045 retracted, Q11 answered, F-049 downgraded (2026-10-19)

Cleanup unit. No new reconstruction. Provider: REA / **Ghidra** (Ghidra 12.1.4), target
`~/re/alexgordon/AlexGordon.exe` (SHA-256 `425f60b1…d767b`, image base `0x400000`).
Baseline: `./sexy133` @ `b2daf5a` (Phase-2 established it is the 1.33-generation tree).

> Rule-3 note: `read_function_instructions(0x481460)` reproduced the Phase-4 evidence ID
> `ev_1f8af6aa…` byte-for-byte, so evidence IDs here are content-addressed and Phase-4 IDs
> are re-verifiable. IDs read fresh this session are listed in §5.

---

## 1. Q1 / F-045 — the two `DialogListener` sub-vtable entries

### 1.1 Where the sub-vtables are

`class SexyAppBase : public ButtonListener, public DialogListener` (`sexy133/source/SexyAppFramework/SexyAppBase.h:122`).
`ButtonListener` is the primary base (offset 0), `DialogListener` the secondary base (offset +4).
Every class-table entry "+1" for these two classes is that secondary table.

| vtable | COL ptr | slot 0 | slot 1 | evidence |
|---|---|---|---|---|
| `SexyAppBase` DialogListener sub-vtable @ `0x609418` | `0x00618480` | `0x50b9d0` | `0x50ba20` | `ev_fba5d69e3ad59b231e7f925425f361704ed14070e534b0cebca12bb757633685` |
| `GameApp` DialogListener sub-vtable @ `0x6002c8` | `0x00616078` | `0x50b9d0` | `0x50ba20` | `ev_88201ae06b34d48659121328be5d3ec9e20804f6ff9684d53053f54033fd58e9` |
| `Sexy::DialogListener` standalone vtable @ `0x609280` | `0x006184a8` | `0x5215c0` | `0x5215c0` | `ev_d9103d3ddf4b00d1733bf4b124ffcddc3746f67d73022a16582c6c0da87c578c` |

Both sub-vtables hold **the same two pointers** ⇒ `GameApp` does **not** override them
(consistent with F-046, which said the `DialogListener` sub-vtable was untouched).

`0x60941c == 0x6002d0` boundary check: `0x609418 + 0x184` (97 × 4) is the next COL slot, so
the primary table really is 97 slots and the secondary table really is 2.

`0x5215c0` is a 3-byte `RET 0x8` (`ev_d37be204625cbe40d65bcc1af7700e7162e48b59f69ca6be176711e1c4827dfc`,
`ev_1b3b7b00994e8f22fb6c27cd59ce0d749b6839b93bb9cfbda98613c675dcbfe6`) — that is the *standalone*
`DialogListener` vtable, i.e. the two **inline-empty** bodies from `DialogListener.h`
(`{}` after each declaration). It is **not** what the derived classes use.

### 1.2 The two targets, disassembled

`0x50b9d0` — slot 0, 69 bytes, ends `RET 0x8` ⇒ **two stack dwords popped: `this` + 2 ints**
(`ev_acbc56fcd7547fe266bb778d69789e1a6e6213337352589c11116dfe1cd3caff`, `ev_b053350d905ce222a258c5b4b9b364b4958243ec595476560c0be214bd81d8a5`):

```
0x50b9d0: PUSH EBP
0x50b9d1: MOV   EBP, ESP
0x50b9d3: MOV   EAX, [EBP+0xC]        ; theButtonId
0x50b9d6: CMP   EAX, 0x3E8            ; Dialog::ID_YES == 1000
0x50b9db: JNZ   0x50b9f6
0x50b9dd: MOV   EDX, [EBP+0x8]        ; theDialogId
0x50b9e0: MOV   EAX, [ECX-0x4]        ; vptr, read at this-4  -> secondary-base arrival
0x50b9e3: MOV   EAX, [EAX+0x4]        ; vtable slot 1 = ButtonPress(int)
0x50b9e6: ADD   ECX, -0x4             ; *** this -= 4  (adjust to complete object) ***
0x50b9e9: ADD   EDX, 0x7D0            ; 2000 + theDialogId
0x50b9ef: PUSH  EDX
0x50b9f0: CALL  EAX
0x50b9f2: POP   EBP
0x50b9f3: RET   0x8
0x50b9f6: CMP   EAX, 0x3E9            ; Dialog::ID_NO == 1001
0x50b9fb: JNZ   0x50ba11
0x50b9fd: MOV   EAX, [EBP+0x8]
0x50ba00: MOV   EDX, [ECX-0x4]
0x50ba03: MOV   EDX, [EDX+0x4]
0x50ba06: ADD   ECX, -0x4
0x50ba09: ADD   EAX, 0xBB8            ; 3000 + theDialogId
0x50ba0e: PUSH  EAX
0x50ba0f: CALL  EDX
0x50ba11: POP   EBP
0x50ba12: RET   0x8
```

`0x50ba20` — slot 1, 69 bytes, `RET 0x8`, **identical** except it loads `[vptr+0x8]`
(vtable slot 2 = `ButtonDepress(int)`) in both branches
(`ev_f8dad9105fef328d81260ca61ebd7caaa94477564e52a0bcb897cb6a67e016fb`, `ev_31efcd583381e61b314053c71d9a7f8f6e96275d5a574b8c97d48dd359f3d81f`).

Line-for-line against `sexy133/source/SexyAppFramework/SexyAppBase.cpp:1016-1030`:

```cpp
void SexyAppBase::DialogButtonPress(int theDialogId, int theButtonId)   // -> 0x50b9d0
{
        if (theButtonId == Dialog::ID_YES)      ButtonPress(2000 + theDialogId);
        else if (theButtonId == Dialog::ID_NO)  ButtonPress(3000 + theDialogId);
}
void SexyAppBase::DialogButtonDepress(int theDialogId, int theButtonId) // -> 0x50ba20
{
        if (theButtonId == Dialog::ID_YES)      ButtonDepress(2000 + theDialogId);
        else if (theButtonId == Dialog::ID_NO)  ButtonDepress(3000 + theDialogId);
}
```

`2000 = 0x7D0`, `3000 = 0xBB8`, `1000 = 0x3E8`, `1001 = 0x3E9` — exact.
`ButtonListener` slot order (MSVC 2005 reverses same-name overload groups and pins the group
to the first declaration's slot): 0 `ButtonPress(int,int)`, 1 `ButtonPress(int)`,
2 `ButtonDepress(int)`, 3 `ButtonDownTick`, 4 `ButtonMouseEnter`, 5 `ButtonMouseLeave`,
6 `ButtonMouseMove(int,int,int)`. So `[vptr+4]` = slot 1 and `[vptr+8]` = slot 2 are the two
1-argument overloads the source calls. This also re-confirms Phase 2's F-024 reading of
`ButtonListener` vtable `0x609264` (slot 0 = `0x480c50` forwarder → `[vptr+4]`).

**Are they thunks?** They are *this-adjusting* entries — but not MSVC "adjustor thunk" stubs
(`sub esp,4 / pop ecx / add ecx,-4 / jmp …`); the `-4` adjustment is folded into the callee,
emitted immediately before each virtual call, because the function needs the complete-object
`this` to reach the primary vtable. Net effect on a `GameApp*` whose `DialogListener` subobject
sits at +4 is identical to a thunk. Ghidra classifies both as ordinary functions
(`classification.thunk = false`), which is a tool artefact, not evidence either way —
the `ADD ECX,-4` / `[ECX-0x4]` pair is the direct observation and it is unambiguous.

### 1.3 Arithmetic (`sexy133/source/SexyAppFramework/SexyAppBase.h`)

```
grep -c '\bvirtual\b' SexyAppBase.h            = 92
  - DialogListener overrides (lines 479, 480)  =  2   -> SECONDARY DialogListener table
  --------------------------------------------
  own declarations (primary table)             = 90   -> vtable slots 7 .. 96

primary table  = 7 (ButtonListener slots 0..6) + 90 (own slots 7..96)  = 97   <- binary: 97  OK
secondary table= 2  (DialogButtonPress, DialogButtonDepress)              =  2   <- binary:  2  OK
total emitted  = 99 = 7 (ButtonListener) + 92 (declared by SexyAppBase)
```

So "92 declared virtuals" and "97 primary slots" are **the same statement**, not a
discrepancy — exactly the reconciliation Phase 2 recorded, and F-045's premise was wrong.

### 1.4 Independent confirmation: slots 79–86

If `DialogButtonPress`/`Depress` occupy the secondary table, the primary must read

`slot 75..77 = KillDialog` overload group, `78 = GetDialogCount`, `79 = ModalOpen`,
`80 = ModalClose`, `81 = GotFocus`, `82 = LostFocus`, `83 = IsAltKeyUsed`,
`84 = DebugKeyDown`, `85 = DebugKeyDownAsync`, `86 = CloseRequestAsync`
(`SexyAppBase.h:473-487`).

`SexyAppBase` vtable bytes at `0x6093c4` (`ev_28317f9bd5b1b61b3623b6e3a8fbc868ba479792490b78ecf15a60bce04d2315`):

| slot | 76 | 77 | 78 | **79** | **80** | 81 | 82 | 83 | 84 | 85 | 86 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| target | `0x50b840` | `0x50b6d0` | `0x50b880` | **`0x50b9c0`** | **`0x50b9c0`** | `0x50b9c0` | `0x50b9c0` | `0x514200` | `0x514230` | `0x48fc30` | `0x50b9c0` |

`0x50b9c0` is a bare `C3` (`RET`, 1 byte, `ev_538b46a930a2b640c73ff135255d576a1ce5dd7fa8cc06e649ec47cdf8dbd8cb`).
The five slots that equal it — **79, 80, 81, 82, 86** — are exactly the five members that are
`{}` in the header: `ModalOpen`, `ModalClose`, `GotFocus`, `LostFocus`, `CloseRequestAsync`.
Slots 83/84/85 have real bodies. That is a 5-for-5 hit on a prediction made *after* removing the
dialog pair from the primary table, and it is falsified by the alternative reading (had
79/80 been the dialog pair they would hold `0x50b9d0`/`0x50ba20`, not `0x50b9c0`).

Slots 16/17 also re-read (`ev_912e29e4d18e09e929406b4395f518888b2608b64fb54b989aea0e4890590f6c`):
slot 16 = `0x50b9c0` (`LoadingThreadCompleted`, empty in the base), slot 17 = `0x509ef0`.

### 1.5 Verdict

**Outcome (a).** `SexyAppBase::DialogButtonPress` / `DialogButtonDepress` **do exist**, are
virtual, and live in the secondary `DialogListener` sub-vtable of both `SexyAppBase`
(`0x60941c`/`0x609420`) and `GameApp` (`0x6002cc`/`0x6002d0`).

**F-045 is RETRACTED.** It is not a framework deviation. `SexyAppBase` in the binary matches
`b2daf5a` exactly on this point; the only structural fork delta in the framework remains
`Sexy::Image` +4 virtuals (F-016/F-017). Phase 4's *slot numbering* was already correct
(it had in fact excluded the two methods from the primary table); only the interpretation and
the labelling of slots 79/80 were wrong.

---

## 2. Q11 — the third `WinMain` call

`read_function_instructions(0x481460)` — `ev_1f8af6aa9f04c0fb1d4a01c1b85b7a48334737fb4ccb12ecfb67aba6f84e8d1c`
(reproduces Phase-4 `ev_1f8af6aa` exactly):

```
0x4814bc: MOV   EAX, [ESI]            ; vptr
0x4814be: MOV   EDX, [EAX+0x44]       ; slot 17  (0x44/4)
0x4814c1: PUSH  0x1                   ; <<< the deleting-destructor flag
0x4814c3: MOV   ECX, ESI
0x4814c5: CALL  EDX
0x4814c7: XOR   EAX, EAX              ; WinMain returns 0
0x4814c9: POP   ESI
0x4814ca: RET   0x10
```

Slot 17 in `GameApp`'s vtable is `0x47f4e0` (`ev_7a306c58a799edc0a6bdc39276962bf2f93705e3ba31ee6da27824294d90bae8`):

```
0x47f4e0: PUSH ESI
0x47f4e1: MOV  ESI, ECX
0x47f4e3: CALL 0x47f530               ; GameApp::~GameApp body
0x47f4e8: TEST byte ptr [ESP+0x8], 0x1
0x47f4ed: JZ   0x47f4f8
0x47f4ef: PUSH ESI
0x47f4f0: CALL 0x5c2ce3               ; operator delete
0x47f4f8: MOV  EAX, ESI
0x47f4fb: RET  0x4                    ; pops the flag
```

Base `SexyAppBase` slot 17 = `0x509ef0`, same shape (`ev_b37d75ec6e7a42dadbc57be7b8f43b719b2603b88a96dfabb338e3f62a60609f`).
Both are textbook **scalar deleting destructors**.

⇒ **WinMain's last statement is `delete gGameApp;`.** The claim that slot 17 "takes no stack
arguments" was wrong: it consumes exactly the `PUSH 0x1` at `0x4814c1` (and the base-class
F-045 note about "argument-less" referred to *different* slots, 81/82 — `GotFocus`/`LostFocus`,
which are genuinely argument-less). Q11 is answered.

Side check while re-reading WinMain (no change needed): `0x5ed350` is
`PTR_LoadCursorA_005ed350` (`ev_fa2d8b76c3ebfc24a55591682188fc70dc2f070f745cdbb6a217aec35ca1939b`),
called as `LoadCursorA(NULL, IDC_ARROW=0x7F00)` with its result stored at `0x62b980` —
F-044's label is confirmed. (The third push at `0x481464` is the `PUSH ESI` register save.)

---

## 3. F-049 downgrade — `mWantFMod`

Independent, non-binary corroboration that the shipped build runs BASS:

```
$ find . -type f \( -iname '*.dll' -o -iname '*.ocx' -o -iname '*.exe' \)
./AlexGordon.exe   2297856 bytes  2008-06-20
./bass.dll           92216 bytes  2006-04-19
$ sha256sum bass.dll
3627adef7e04dd7aa9b8e116d0afc11dcee40d0e09d573210a4f86bdc81a80b6  bass.dll
```

`bass.dll` is the **only** DLL anywhere in the shipped tree; `fmod.dll` is absent.
`data.txt` (the external listing, F-039) does not mention either name.

The binary has both backends compiled in and carries both loader strings, so the DLL census is
corroboration, not proof of the code path:

| string | address | evidence |
|---|---|---|
| `.\\bass.dll` | `0x60a080` | `ev_5ebe8119e656195565c933016e99ce8385f8209b2d24598ec66a117c2e0f3f8f` |
| `Can't find bass.dll.` | `0x60a08c` | same |
| `%s function not found in bass.dll` | `0x609c48` | same |
| `Neither BASS_SetGlobalVolumes or BASS_SetVolume found in bass.dll` | `0x609cc8` | same |
| `fmod.dll` | `0x60a690` | `ev_443f39c49ccc0308753a95e1af1a874f6bc0de73e56219c07c4e4e542cebe20b` |
| `Can't find fmod.dll.` | `0x60a69c` | same |
| `%s function not found in fmod.dll` | `0x60a0b0` | same |

*Limitation:* `search_bytes` for the little-endian dwords of `0x60a080` / `0x60a690`
returned 0 hits over all loaded segments (`ev_ea8012de87e2bf3e4f468def6ad477c3420611c606f0ddf1039aca64712d3f4a`,
`ev_dd02be8c8c584a2f7650fb44dd22ea6b2877324c2ed3da5edbea71c4a4ebd8dd`) — MSVC's pooled-string
(`/GF`) addressing reaches them from a single base pointer, so I did **not** pin the function
that performs the `LoadLibrary`. The `CreateMusicInterface` selector body (`0x517c20`,
Phase 4) remains the code-level basis; the DLL census is added support.

⇒ F-049 downgraded **high → medium-high**. Still the best-supported answer; the byte-search
and code-path arguments stand unchanged, and the shipped-file layout agrees.

---

## 4. Net effect on NOTES.md

| item | before | after |
|---|---|---|
| F-045 | "NEW FRAMEWORK DEVIATION … `DialogButtonPress`/`DialogButtonDepress` are not virtuals" | **RETRACTED** — not a deviation; both exist in the secondary `DialogListener` sub-vtable |
| framework fork deltas | 2 (`Image` +4 virtuals, `SexyAppBase` dialog pair) | **1** (`Image` +4 virtuals, F-016/F-017) |
| §0 headline line 16 | listed both deltas | lists only `Image` |
| open question 11 | unknown 3rd `WinMain` call | **answered** — `delete gGameApp` |
| open question 12 | slots 79/80 unidentified | **answered** — `ModalOpen` / `ModalClose` |
| F-049 | high | **medium-high** + `bass.dll`/`no fmod.dll` |

`src/` needed no change: `src/GameApp.h:6-8` already documented "97 primary slots
(7 ButtonListener + 90 SexyAppBase) plus a 2-slot DialogListener sub-vtable at 0x6002cc"
and never asserted F-045. A clarifying comment was added to `src/SexyPrelude.h`.

## 5. Evidence index (fresh reads, session of 2026-10-19)

| ev | what |
|---|---|
| `ev_88201ae06b34d48659121328be5d3ec9e20804f6ff9684d53053f54033fd58e9` | bytes `0x6002c8`, GameApp DialogListener sub-vtable |
| `ev_fba5d69e3ad59b231e7f925425f361704ed14070e534b0cebca12bb757633685` | bytes `0x609418`, SexyAppBase DialogListener sub-vtable |
| `ev_d9103d3ddf4b00d1733bf4b124ffcddc3746f67d73022a16582c6c0da87c578c` | bytes `0x609280`, `Sexy::DialogListener` vtable |
| `ev_acbc56fcd7547fe266bb778d69789e1a6e6213337352589c11116dfe1cd3caff` | bytes `0x50b9d0` |
| `ev_f8dad9105fef328d81260ca61ebd7caaa94477564e52a0bcb897cb6a67e016fb` | bytes `0x50ba20` |
| `ev_d37be204625cbe40d65bcc1af7700e7162e48b59f69ca6be176711e1c4827dfc` | bytes `0x5215c0` (`RET 0x8`) |
| `ev_538b46a930a2b640c73ff135255d576a1ce5dd7fa8cc06e649ec47cdf8dbd8cb` | bytes `0x50b9c0` (`C3`) |
| `ev_28317f9bd5b1b61b3623b6e3a8fbc868ba479792490b78ecf15a60bce04d2315` | bytes `0x6093c4`, `SexyAppBase` slots 76..86 |
| `ev_912e29e4d18e09e929406b4395f518888b2608b64fb54b989aea0e4890590f6c` | bytes `0x6092d4`, slots 16..17 |
| `ev_b053350d905ce222a258c5b4b9b364b4958243ec595476560c0be214bd81d8a5` | instructions `0x50b9d0` |
| `ev_31efcd583381e61b314053c71d9a7f8f6e96275d5a574b8c97d48dd359f3d81f` | instructions `0x50ba20` |
| `ev_1b3b7b00994e8f22fb6c27cd59ce0d749b6839b93bb9cfbda98613c675dcbfe6` | instructions `0x5215c0` |
| `ev_b37d75ec6e7a42dadbc57be7b8f43b719b2603b88a96dfabb338e3f62a60609f` | instructions `0x509ef0` (`~SexyAppBase`) |
| `ev_7a306c58a799edc0a6bdc39276962bf2f93705e3ba31ee6da27824294d90bae8` | instructions `0x47f4e0` (`~GameApp`) |
| `ev_1f8af6aa9f04c0fb1d4a01c1b85b7a48334737fb4ccb12ecfb67aba6f84e8d1c` | instructions `0x481460` (WinMain) — **reproduces Phase 4** |
| `ev_fa2d8b76c3ebfc24a55591682188fc70dc2f070f745cdbb6a217aec35ca1939b` | name `0x5ed350` = `LoadCursorA` |
| `ev_5ebe8119e656195565c933016e99ce8385f8209b2d24598ec66a117c2e0f3f8f` | strings `bass.dll` |
| `ev_443f39c49ccc0308753a95e1af1a874f6bc0de73e56219c07c4e4e542cebe20b` | strings `fmod.dll` |
| `ev_ea8012de87e2bf3e4f468def6ad477c3420611c606f0ddf1039aca64712d3f4a` | byte search for `0x60a080` dword: 0 hits |
| `ev_dd02be8c8c584a2f7650fb44dd22ea6b2877324c2ed3da5edbea71c4a4ebd8dd` | byte search for `0x60a690` dword: 0 hits |