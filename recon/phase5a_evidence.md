# Phase 5a evidence — the sXxx toolkit foundation (2026-10-20)

Scope: (a) `sObject` — all 17 vtable slots and the member layout, (b) the
`.dtm` block B and C readers, (c) `sSprite` and the SPRITE branch of the
property dispatcher.

Everything below was read out of AlexGordon.exe with REA/Ghidra 12.1.4.  The
evidence bundle of this session is `recon/phase5a_evidence.json.gz` (it holds
the 844 instructions of `SexyAppBase::SexyAppBase` that the layout tool
consumes).

Rule reminder: the binary has **no symbols**.  Every name below is a
*behavioural* name chosen by the analyst; the address and the body shape are
the facts.

---

## 1. `sObject` — vtable 0x601494, 17 slots

Table bytes: `read_bytes(0x601494, 80)` = `ev_19ad7fdd6826c5082e41b33454f120f69f9b9233f934482358783e49506cad89`.

| slot | address | body | name used here | evidence |
|---|---|---|---|---|
| 0 | 0x48fc00 | `mov eax,[ecx+0x58]; ret` | `GetValue()` | ev_a7c62eaf |
| 1 | 0x48fc10 | `mov eax,[esp+4]; mov [ecx+0x58],eax; ret 4` | `SetValue(int)` | ev_f15d6a278 |
| 2 | 0x50b9c0 | `ret` | `PostLoad()` | ev_f0b9116f5 |
| 3 | 0x48fc20 | `mov eax,[esp+4]; mov [ecx+0x5c],eax; ret 4` | `SetImage(int)` | ev_a4446af0d |
| 4 | 0x521650 | `ret 4` | `Draw(Graphics*)` | ev_8a49b86b7 |
| 5 | 0x521650 | `ret 4` | `DrawOverlay(Graphics*)` | ev_8a49b86b7 |
| 6 | 0x5215c0 | `ret 8` | `MouseMove(int,int)` | ev_1b3b7b009 |
| 7 | 0x48fc30 | `xor al,al; ret 0xc` | `MouseDown(int,int,int)` → false | ev_23850cba7 |
| 8 | 0x48fc30 | `xor al,al; ret 0xc` | `MouseUp(int,int,int)` → false | ev_23850cba7 |
| 9 | 0x591080 | `ret 0xc` | `Scroll(int,int,int)` | ev_57596d862 |
| 10 | 0x521650 | `ret 4` | `unk_Slot10(int)` | ev_8a49b86b7 |
| 11 | 0x521650 | `ret 4` | `KeyDown(int)` | ev_8a49b86b7 |
| 12 | 0x521650 | `ret 4` | `KeyChar(char)` | ev_8a49b86b7 |
| 13 | 0x48fc40 | `mov al,[esp+4]; mov [ecx+0x54],al; ret 4` | `SetFlag(BYTE)` | ev_4b14846e |
| 14 | 0x48fc50 | `eax=[ecx+0x48]; if(eax){[eax+0x4c]=ecx; al=1}else al=0` | `AttachToParent()` → bool | ev_a02113b29 |
| 15 | 0x48fc60 | compares `mParent`, then calls the **argument's** slot 14 | `CanAttachTo(sObject*)` → bool | ev_8245184ca |
| 16 | 0x5215c0 | `ret 8` | `unk_Slot16(int,int)` | ev_1b3b7b009 |

`0x521650` and `0x5215c0` are the ICF-merged empty stubs of the framework
(the same two addresses appear in `Sexy::DialogListener` / `ButtonListener`).

### 1.1 Who calls the slots

* **slot 2** — `BuildChild` (0x48d5a0), 0x48d611..0x48d618:
  `mov edx,[edi]; mov eax,[edx+0x8]; mov ecx,edi; call eax`
  (`ev_fadca85bdd62366b20bae393ef022c59e8f4bfa5464b1a077079cfcea035dd77`).
* **slot 13** — the property dispatcher (0x48b4a0), 0x48b4dd..0x48b4e6:
  `mov edx,[eax+0x34]; push 1; call edx` (`ev_13395bd30d3b8cf9b7634dd3a427211f68672334dc8d2fe4e82efd2918dabde7`).
* **slot 14** — `sObject::AttachToParent` itself and, indirectly, slot 15.
* **slot 19** — `sObjButton::slot 8` (0x4917f0) calls `[vptr+0x4c]`
  (`ev_8d2b714`); **slots 15/16** of `sObjButton` call slot 14 of another
  object (`ev_f1beba8`, `ev_580906b`).

### 1.2 The layout — and the correction of F-053

Constructor `sObject::sObject` = **0x48fd70**, evidence
`ev_502a8be3a15256e8df2608d4dbbf24dda2bfca1ec48b387d7005066810b1ce19`:

```
0x48fd94: MOV dword ptr [EAX], 0x601494     ; vptr
0x48fd9c: MOV dword ptr [EAX + 0x1c], 0xf   ; mName._Res
0x48fda3: MOV dword ptr [EAX + 0x18], 0     ; mName._Size
0x48fda6: MOV byte  ptr [EAX + 0x8], 0      ; mName._Buf[0]
0x48fda9: MOV dword ptr [EAX + 0x20], 0     ; mX
0x48fdac: MOV dword ptr [EAX + 0x24], 0     ; mY
0x48fdaf: MOV dword ptr [EAX + 0x28], 0     ; mWidth
0x48fdb2: MOV dword ptr [EAX + 0x2c], 0     ; mHeight
0x48fdb5: MOV dword ptr [EAX + 0x34], 0     ; mProperties._Myfirst
0x48fdb8: MOV dword ptr [EAX + 0x38], 0     ; mProperties._Mylast
0x48fdbb: MOV dword ptr [EAX + 0x3c], 0     ; mProperties._Myend
```

+0x30 (the vector's compressed-pair head word) is **not** written, and
+0x40..+0x5C are not written either.

> **F-053's "+0x20 = a `std::vector<sObject*> mChildren`" is WRONG.**
> The SPRITE branch of the dispatcher writes four INTS there — `_intX` →
> +0x20 (`0x48ba04: mov dword ptr [ecx+0x20],eax`), `_intY` → +0x24
> (`0x48baa3`), `_intWidth` → +0x28 (`0x48bc42`), `_intHeight` → +0x2C
> (`0x48bc00`) — and `sText::Draw` (0x48de50, `ev_1f31437`) assembles those
> four ints into a Rect before calling `Font::DrawString`.

**Corrected `sObject`:**

| offset | member | how it is known |
|---|---|---|
| +0x00 | vptr | 0x601494 |
| +0x04 | `std::string mName` | the three string stores in the ctor |
| +0x20 | `int mX` | the dispatcher |
| +0x24 | `int mY` | the dispatcher |
| +0x28 | `int mWidth` | the dispatcher |
| +0x2C | `int mHeight` | the dispatcher |
| +0x30 | `std::vector<ResProperty> mProperties` | +0x34/+0x38 are `_Myfirst`/`_Mylast` in the dispatcher |
| +0x40 | `int mType` | `BuildChild` 0x48d5de |
| +0x44 | `int mSubTypeId` | `BuildChild` 0x48d5e9 |
| +0x48 | `sObject* mParent` | `BuildChild` 0x48d5ec |
| +0x4C | `sObject* mParent2` | slot 14 writes it |
| +0x50 | `sObject* mOwner` | `BuildChild` 0x48d5ef |
| +0x54 | `BYTE mFlag` | slot 13 |
| +0x58 | `int mValue` | slots 0/1 |
| +0x5C | `int mValue2` | slot 3 |
| | **sizeof == 0x60** | the factory allocates 0x60 (F-055) |

---

## 2. The `.dtm` block B and C readers

### 2.1 The container

`Resources.dtm` header (36 bytes): dword 5/6 = block B offset/size, dword
7/8 = block C offset/size.  Each block starts with a 32-byte preamble, then
`u16 @+0x20` = the number of properties per object and `u16 @+0x22` = the
number of objects; the objects follow at +0x24, each being
`propCount × {u16 keyLen, u16 valLen, key[keyLen], value[valLen]}`.

Shipped file: block B = 170 objects × 5 properties (`key`, `path`, `preload`,
`column`, `row`); block C = 290 objects × 2 properties (`key`, `text`).
Verified byte-exact by `tools/parse_dtm.py`.

### 2.2 The readers

**Block B — 0x48a790**, evidence
`ev_acbbe737099db26d2e3f602976c51586918a36578099ed89db8996252190042d`:

```
0x48a801: MOV EDI, [0x0062f240]        ; the header object
0x48a807: MOV EAX, [EDI + 0x18]        ; the block B size
0x48a80b: CALL 0x005c2fa2              ; malloc(size)
0x48a820: MOV EDI, [EDI + 0x14]        ; the block B file offset
0x48a82d: CALL 0x005c3167              ; fseek(file, offset, SEEK_SET)
0x48a83a: CALL 0x005c4576              ; fread(buf, 1, size, file)
0x48a863: CMP word ptr [ESI + 0x22], BX; the object count
  loop:  CALL 0x0048fd70               ; a temporary sObject
         CALL 0x0048d3e0               ; LoadProperties(tmp, block, record)
         CALL 0x0048cc30               ; the entry builder
         CALL 0x0048e2a0               ; push_back into the global vector
         ADD EDI, EAX                  ; advance by the bytes consumed
```

**Block C — 0x48d210**, evidence
`ev_151578da301faee61e2c73afb407161955c5fcf3adb94431acf5f39cc458ed8d`:
identical, with `0x48ca80` (entry builder) and `0x48e180` (push_back).

### 2.3 The entry builders

**0x48cc30** (block B), evidence
`ev_7532b0668075917e5997828d05d8bdd982f73bfaafb141d1796bb2686d9d1ce6` — walks
the temporary object's property vector and compares the keys against the
literals `0x601468` "key", `0x60146c` "path", `0x601474` "preload",
`0x60147c` "0", `0x601480` "column", `0x601488` "row":

| key | stored at | how |
|---|---|---|
| `key` | entry+0x00 (string) | `0x48cd20: call 0x403990` (string assign) |
| `path` | entry+0x1C (string) | `0x48cdd6: call 0x403990` |
| `preload` | entry+0x38 (byte) | `0x48ced1: mov byte ptr [EDX + 0x38], AL` — AL = (value != "0") |
| `column` | entry+0x3C (int) | `0x48cfa0: mov dword ptr [EDX + 0x3c], eax` (atol) |
| `row` | entry+0x40 (int) | `0x48d056: mov dword ptr [ECX + 0x40], eax` (atol) |

⇒ a **0x48-byte** entry; the last four bytes (entry+0x44) are never written.

**0x48ca80** (block C), evidence
`ev_6fd3a6ee5bb2a38b0b80ecf326ab7b2aab618d6101a6c1a350807f94e73d2b45` — the
same walk with the literals `0x601468` "key" and `0x601190` "text":

| key | stored at |
|---|---|
| `key` | entry+0x00 (string) (`0x48cb61: call 0x403990`) |
| `text` | entry+0x1C (string) (`0x48cc1a: call 0x403990`) |

⇒ a **0x38-byte** entry.

### 2.4 The two global tables and what reads them

| global | contents | element | written by | read by |
|---|---|---|---|---|
| 0x62F8A0 | the image table (170 entries) | 0x48 bytes | 0x48e2a0 | 0x48ac50 — the "load an image by key" helper (stride 0x48) |
| 0x62F890 | the UI string table (290 entries) | 0x38 bytes | 0x48e180 | 0x48b100 (stride 0x38) |

Evidence: `ev_28dc189c37d3b626fa348e33b6772ac78df8f20030e9685b2a18d6525302d00e`
(0x48e2a0), `ev_a8757cac56a30c96376911f3f3e7396d0653f6c55504353ea322468782890332`
(0x48e180), `ev_931fa25c341a5013a0de43395c28f10a4e5aa2dfac7029d796a106eee9c08217`
(0x48ac50), `ev_3f3cc2b6...` (0x48b100).

---

## 3. `sSprite` and the SPRITE branch of the dispatcher

### 3.1 The vtable — 0x601834, 19 slots

Slots 0..16 are `sObject`'s; slot 4 is overridden and slots 17/18 are new:

| slot | address | body | evidence |
|---|---|---|---|
| 4 | 0x48dd40 | `if (mFlag && mImage && mDrawCallback) { slot17(arg); mDrawCallback(this,arg); slot18(arg); }` | ev_0f142d0 |
| 17 | 0x48dd90 | walks the vector at +0xB8 (`_Myfirst` +0xBC, `_Mylast` +0xC0, stride 4) and calls each entry as `(this, arg)` | ev_8d8301b |
| 18 | 0x48ddf0 | walks the vector at +0xCC (`_Myfirst` +0xD0, `_Mylast` +0xD4) | ev_f2b14ff |

### 3.2 The constructor — 0x494560

Evidence `ev_746461483d077778f96ba18af22f189232fd01c8f968913d4336c0a85c4457f1`:

```
0x494587: CALL 0x0048fd70          ; sObject::sObject(this)
0x49458c: LEA EAX, [ESI + 0x64]
0x49458f: MOV dword ptr [ESI], 0x601834
0x494595: CALL 0x004af4f0          ; Sexy::Color::Color()  -> (0,0,0,255) at +0x64
0x49459a: LEA EAX, [ESI + 0x74]
0x49459d: CALL 0x004eb350          ; a framework object at +0x74
0x4945a4..0x4945d4: zero +0xB8/+0xBC/+0xC0/+0xC4, +0xC8, +0xCC/+0xD0/+0xD4/+0xD8
```

`0x4af4f0` is `Sexy::Color::Color()` and `0x4af570` is
`Sexy::Color::Color(r,g,b,a)` — the framework's `Color` has **four ints**
(`sexy133/source/SexyAppFramework/Color.h`), evidence `ev_cea6763e...` and
`ev_2443c999...`.

The object at +0x74 is constructed by **0x4eb350** (evidence
`ev_28a2325a832e70d55e608cd26016c4e486e6f14bf2eb96410da9b0ae1c57bdf8`), which
calls an empty base constructor and then writes (at 0x4eb360..0x4eb388, evidence
`ev_6b4779bf2bda966c04c7daab08b83877b0c701be8bb61bdbc6777bbc96e978f7`):

```
+0x24 = 1 (byte), +0x25..+0x27 = 0 (bytes)
+0x28..+0x34 = four floats 0.0
+0x38..+0x40 = three floats 1.0
```

⇒ a 0x44-byte framework object.  **The class is NOT identified.**

### 3.3 The layout

| offset | member | source |
|---|---|---|
| +0x00..+0x5F | `sObject` | |
| +0x60 | `Sexy::Image* mImage` | `_keyImg` |
| +0x64 | `Sexy::Color mColor` (4 ints) | `_colorItemSpr`, `_intAlphaSpr` |
| +0x74 | the unidentified framework object (0x44 bytes) | the ctor |
| +0xB8 | `std::vector<sSpriteCallback> mDrawCallbacks` | the dispatcher |
| +0xC8 | `sSpriteCallback mDrawCallback` | the dispatcher (0x48a480) |
| +0xCC | `std::vector<sSpriteCallback> mAddCallbacks` | the dispatcher |
| | **sizeof == 0xDC** | F-055 (the factory allocates 0xDC) |

### 3.4 The SPRITE branch of the dispatcher (0x48b8e4..0x48bf31)

The dispatcher starts (0x48b4a0) with `this->vtable[13](1)` — the flag — and
then switches on `mType` (+0x40).  The SPRITE branch is type 3.

Pseudocode evidence `ev_c588db398d86c3c641857c1051fdead3d2d97df8c514475f08cfc7b370493e64`
and the instruction reads of 0x48b8e4..0x48bf31:

```
mode = "NORMAL"                        ; 0x48b8e4  PUSH 0x6013a0
mColor = Color(-1,-1,-1,-1)            ; 0x48b8f2..0x48b92a  (Rect-like 4 dwords at +0x64)
for each property:
    "_intX"         -> mX      (+0x20)   atol
    "_intY"         -> mY      (+0x24)   atol
    "_intWidth"     -> mWidth  (+0x28)   atol
    "_intHeight"    -> mHeight (+0x2C)   atol
    "_keyImg"       -> mImage  (+0x60)   0x48ac50 (load the image by key)
    "_colorItemSpr" -> mColor  (+0x64)   the value is an int; r = v & 0xff,
                                            g = (v >> 8) & 0xff, b = (v >> 16) & 0xff,
                                            a = 255            (0x48bcf8..0x48bd3e)
    "_intAlphaSpr"  -> mColor.mAlpha (+0x70)   atol
    "_strModeDraw"  -> the LOCAL mode string only
if (mColor != (-1,-1,-1,-1))            ; 0x48be5e
    mDrawCallbacks.push_back(0x48a430)  ; 0x48be77..0x48be89
    mAddCallbacks.push_back(0x48a450)   ; 0x48be8e..0x48bea0
if (mode == "ADD")                     ; 0x48bea5..0x48bf0a
    mDrawCallbacks.push_back(0x48a460)
    mAddCallbacks.push_back(0x48a470)
mDrawCallback = 0x48a480                ; 0x48bf14
```

The property-key literals are at 0x6013a8 `_intX`, 0x6013b0 `_intY`,
0x6013b8 `_intWidth`, 0x6013c4 `_intHeight`, 0x6013d0 `_keyImg`,
0x6013d8 `_colorItemSpr`, 0x6013e8 `_intAlphaSpr`, 0x6013f8 `_strModeDraw`,
0x6013a0 `NORMAL`, 0x601408 `ADD` (evidence `ev_95923b40`).

The five callbacks (0x48a430/0x48a450/0x48a460/0x48a470/0x48a480) are plain
game functions; Ghidra does not resolve them as separate procedures, so only
their addresses are known — their bodies are Phase 5b work.

### 3.5 The property element

The dispatcher's property vector has a **0x38-byte element**:
`(last - first) / 0x38` (0x48b949..0x48b957) and the element reader
`0x48dfa0` (`ev_2dc60561e1d39ceb7e83dd979347f6af896cd08e095c7dce2a8f6ec05d47126f`)
returns `first + i*0x38`.  The element is
`{ std::string mKey; std::string mValue; }` — the key's `_Size` is read at
element+0x14 and its `_Res` at element+0x18, the value's `_Res` at
element+0x34 and its heap pointer at element+0x20.

### 3.6 The full key list

`0x601358` `_strNameGame`, `0x601368` `_strCompany`, `0x601374` `_strVersion`,
`0x601380` `_intXResolution`, `0x601390` `_intYResolution`, `0x6013a8` `_intX`,
`0x6013b0` `_intY`, `0x6013b8` `_intWidth`, `0x6013c4` `_intHeight`,
`0x6013d0` `_keyImg`, `0x6013d8` `_colorItemSpr`, `0x6013e8` `_intAlphaSpr`,
`0x6013f8` `_strModeDraw`, `0x60140c` `_keyText`, `0x601418` `_intAlign`,
`0x601424` `_strFontName`, `0x601434` `_intLineSpacing`, `0x601444` `_colorItem`,
`0x601450` `_intDeltaX`, `0x60145c` `_intDeltaY`, `0x601468` `key`,
`0x60146c` `path`, `0x601474` `preload`, `0x60147c` `0`, `0x601480` `column`,
`0x601488` `row`, `0x601520` `_keyImgBackBar`, `0x601530` `_keyImgCenterBar`,
`0x601544` `_floatDelta`, `0x601550` `_strTypeBar`, `0x601190` `text`.

---

## 4. What is still unknown

* The framework class at `sSprite+0x74` (constructor 0x4eb350).
* The bodies of the five sprite draw callbacks.
* The MENU / DLG / TEXT / BTN / UNKN branches of the dispatcher (Phase 5b).
* The classes behind `sMenu`, `sDialog`, `sText`, `sButton`, `sObjButton`,
  `sObjCheckbox`, `sEditBox`, `sListBox`, `sObjectBar` (Phase 5b).
* Nothing has been compiled: there is no compiler on this machine (Phase 10).
