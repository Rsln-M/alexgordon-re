Objective
- Reconstruct compilable C++ source for AlexGordon.exe (PE32, MSVC 2005, SexyAppFramework, not packed, RTTI present) as a study/preservation project on a user-owned copy.
- Current phase: Phase 2 — compare every class marked Sexy in the Phase 1 class table against ./sexy/, then produce a framework-version/fork hypothesis and NOTES.md §3, and stop for user go-ahead.
Requirements
- Read NOTES.md first every session; keep it updated (phase status, class table, findings, open questions, evidence IDs).
- Use REA with the Ghidra provider for all binary facts; cite function addresses; per-class results cite addresses or evidence IDs (not the generic "LVR" key); label unsupported claims "inference" or "unknown".
- Do not reverse engineer library code (CRT, STL, zlib, libpng, IJG JPEG) — identify/label only.
- Framework code: compare against ./sexy/; record per function match / modified / absent with differences; verify framework version instead of assuming 1.34.
- Phase 2 process: high-value classes first (SexyAppBase, Widget, WidgetManager, ResourceManager, PakInterface, DDInterface, D3DInterface, DSoundManager, BassMusicInterface, FModMusicInterface, HTTPTransfer, XMLParser, ImageFont, SysFont, Image/MemoryImage), then the rest; compare vtable layout + method count first; decompile only where layout differs or methods look game-specific; "match" requires vtable size and at least one method body to agree.
- Don't try to match sXxx toolkit (sObject, sMenu, sSprite…) to a framework version — treat as game code.
- Check whether binary D3DInterface targets D3D8 while 1.34 targets a different DirectX version; record implications.
- Test hypothesis that cUnit, cTransfer, cBaseStone, cHeroControls, sButton use __declspec(novtable); label inference until confirmed.
- Work in small units; record each in NOTES.md before the next; when Phase 2 is done: update phase tracker + session log, stop, give summary plus top unresolved questions, wait for go-ahead.
- Reconstructed code (Phase 4+): compilable C++ in Sexy style; comment above each function with original address and confidence; preserve original behavior.
- Do not run AlexGordon.exe or modify anything outside ~/re/alexgordon without asking; AlexGordon.exe is read-only.
- Do not reconstruct game classes in Phase 2.
Decisions
- Baseline = b2daf5a/b67671a tree state, NOT HEAD (HEAD has post-1.34 patches; only 77e4c5f touched Image.h post-1.34 — adds mNumTotal field, no virtuals).
- MSVC 2005 orders same-name overloaded virtuals in REVERSE declaration order, grouped at the first declaration's slot (decisive for slot mapping: Widget 53=MouseDown4…57=MouseUp2; WC 17=MarkDirty(); ButtonListener 0=ButtonPress(id,count), 2=ButtonDepress).
- Override detection: non-virtual keyword overrides still occupy base slots (e.g. WidgetManager.h declares DisableWidget/SetFocus without virtual and still overrides WC 6/8).
- ICF/folding shares byte-identical empty stubs of equal arg width (0x521650 ret4, 0x521640 ret0x10, 0x5215c0 ret8, 0x591080 ret0xC, 0x4d52e0 ret0x24); pointer-equality override claims must be confirmed by decompile.
- Version hypothesis: framework ≥1.30 and pre-1.34, 1.32/1.33-generation; currently the only structural delta vs 1.33 is Image +4 virtuals.
- search_strings result IS the hit array (not .matches) — earlier "no hits" for BASS_StreamCreateFile/D3DTestImage were parse false negatives, now corrected.
- Novtable conclusion: RTTI CHD/BCD/TD exist for the 5 classes but no vftable; cHeroControls at cHero+552 with no secondary vtable group — consistent with non-polymorphic base or __declspec(novtable); unresolved (inference).
- phase2.txt is the user's Phase 2 brief; no action needed.
Work State
Completed
- Env/tooling: Ghidra provider bound to AlexGordon.exe; sexy/ mapped; 49 Sexy classes with consistent slot counts; tools/phase2_slots.json, tools/phase2_worklist.txt, tools/phase2_anchor_addrs.txt written.
- Git history decoded: init b2daf5a (1.33 workspace), b67671a (1.34 merge), later patches to 2010; 1.33→1.34 changed no headers for our classes (full diff saved: /tmp/opencode/134_diff.txt, 423 lines, 17 files).
- SexyAppBase reconciled: 92-virtual state matches baseline; CreateMusicInterface (mNoSoundNeeded→new(4); mWantFMod→FMod new(0x20); else Bass new(0x18)); UpdateFrames fields confirmed (+0x484 mUpdateCount, +0x4cf mMinimized, +0x4e0 FPSDirtyCount, mMusicInterface at +0x374 with Update=19); direct call FUN_00520870 explained by WidgetManager::UpdateFrame being non-virtual.
- WidgetContainer (30) + WidgetManager (30): WC MarkDirty chain bodies verified (0x524c20 MarkDirty(WC*), 0x524970 MarkDirty(), 0x5249b0 MarkDirtyFull(WC*), 0x524990 MarkDirtyFull()); WM overrides only 0,6,8 (0x51fde0 DisableWidget, 0x5204f0 SetFocus).
- Widget mouse block resolved and 1.33-matched: 53 MouseDown4 empty (0x521640), 54 MouseDown3 0x521560, 55 MouseUp4 0x5226b0 (ButtonWidget), 56 MouseUp3 tail-jmp 0x5215d0, 57 MouseUp2 empty (0x5215c0); ButtonWidget53=MouseDown4 0x522680 (ButtonPress + MarkDirty).
- 1.34 discriminators all resolve pre-1.34: PAK XOR 0xF7 (FRead 0x58a6b0, FGetC 0x58a730) + no PopCapSexyFramework/Invalid File strings; BASS mem=FALSE + constant flags (LoadMusic 0x58e780); no BASS_StreamCreate/StreamCreateURL strings (table at ~0x609ef0 has BASS_StreamCreateFile @0x609f68); DDImage::LockSurface 0x4b83a0 no NULL-check; ButtonWidget::MouseUp4 does ButtonDepress then MarkDirty (1.33 order); Dialog has no ID_YES/ID_OK strings.
- Class counts vs 1.33 headers all match with the single Image+4 exception: Image 21 (=17+4), MemoryImage 39 (=21+18 new), DDImage 54 (=39+15 new), Font 12/ImageFont 23/SysFont 12, MusicInterface 20 (Update=19), Bass 20, FMod 22 (2 new = LoadSample pair), SoundManager 18 / SoundInstance 12 abstract (purecall 0x5c564e), DSound* concrete, ResourceManager 19 + Res classes 2, PakInterface 14, ButtonWidget 73, Dialog 76 (6 new 70..75), Widget 70, HTTPTransfer/XMLParser/Buffer/NativeDisplay/Graphics/D3DInterface/DDInterface/D3DTester/D3DTestImage/ActiveFontLayer/BASS_INSTANCE/FMOD_INSTANCE 1.
- Body spot checks: all dtors standard (0x4f0380, 0x4e9530, 0x4d4b20, 0x4d2550, 0x4d9090, 0x4f49a0, 0x4b5920, 0x4b6090, 0x4d5340, 0x58e300, 0x58fae0, 0x4af8b0); clones (SingleDataElement 0x4d54a0→0x24, ListDataElement 0x4d58e0→0x18); SysFont11=Duplicate 0x4e4910; Font8 0x4d23b0 char→string→slot7; ImageFont7 0x4d9ac0 per-char StringWidth; SysFont10 0x4e40f0 GDI draw-strings; DSoundManager1 0x58bce0 getter; ResourceManager::LoadNextResource 0x4f9510 iterates mResourceMap; PakInterface FOpen 0x58a410 (mode-string).
- D3D: InitD3D 0x4afbb0 = QueryInterface(IID_IDirect3D7) + CreateDevice(IID_IDirect3DHALDevice) — matches 1.34 D3D7 path; D3D8 0x4e4c40 = adapter enumeration only (D3D8Helper).
- DDraw check: function 0x4ef2c0 (contains LoadLibraryA("ddraw.dll") @0x4ef435 + "DDraw Ver: ") matches SEHCatcher.cpp:1256-1286 / SexyAppBase.cpp:143 pattern; DDInterface.cpp has no ddraw hits (corrects the earlier "DDInterface init" label).
- Searches: !sys: present (sys-font support); no 1.32/1.33/SexyAppFramework version strings; docs PDF = 2005 overview (useless); no CHM tools; repo has only master (33 commits).
- Image full slot map captured (0..20, with shared-stub addresses and extras widths 0x38/0x30/0x24/0x2c); MemoryImage17..20 inherit extras; DDImage20=0x4d2270.
Active
- Identifying the 4 extra Image virtuals 17..20 (0x4d5300/0x4d5310/0x4d52e0/0x4d5320): empty base stubs; DDImage overrides at least 20=0x4d2270; earlier analysis suggests DDImage wrappers FUN_004b42c0/0x4b3c60/0x4b3ce0/0x4b3dd0 set additive flag + call helpers — time-boxed, else record unknown.
- NOTES.md §3 (49-class table + version hypothesis), phase tracker update, §10 session log — main remaining Phase 2 deliverable, not yet written.
- Optional quick tests before write-up: Widget::ShowFinger body (1.30 NULL-check), FGetS 0x58a790 XOR byte, FMod 20/21 LoadSample bodies, XMLParser = fix.
Blocked
- (none)
Next Move
1. Decompile DDImage17..20 (+ extra-override bodies and FUN_004b4*/0x4b3c*/0x4b3d* wrappers) to attempt naming the 4 extras; else record as unknown.
2. Run the optional quick discriminators (ShowFinger, FGetS, FMod LoadSample, XMLParser =).
3. Write NOTES.md §3 (per-class table: in sexy?/result/differences/evidence IDs), framework version hypothesis, update phase tracker (Phase 2 → DONE) and session log; add new evidence IDs.
4. Stop; report summary + top unresolved questions; wait for user go-ahead (per Phase 2 protocol).
5. (Only after go-ahead) Phase 3 prep: locate/parse main.pak via PakInterface.
Relevant Files
- /home/user/re/alexgordon/NOTES.md: project memory; §3 + tracker + session log pending.
- /home/user/re/alexgordon/tools/class_table.json + class_table_final.json: Phase 1 tables (method_addrs authoritative).
- /home/user/re/alexgordon/tools/phase2_slots.json, phase2_worklist.txt, phase2_anchor_addrs.txt, rtti_labels.json, phase2_vtable_compare.py: Phase 2 helpers.
- /home/user/re/alexgordon/sexy/: framework tree; baseline b2daf5a/b67671a; Framework 1.30 Changes.txt, Framework 1.34 Changes.txt; source/SexyAppFramework, source/PakLib.
- /tmp/opencode/134_diff.txt: full 1.33→1.34 source diff (discriminator source).
- /home/user/re/alexgordon/recon/AlexGordon-recon.md + recon/phase1_evidence.json: recon + Phase 1 evidence bundle.
- /home/user/re/alexgordon/src/: reconstruction destination (not started).
- /home/user/re/alexgordon/phase2.txt: user's Phase 2 brief.
- /home/user/re/alexgordon/AlexGordon.exe: read-only target (SHA-256 425f60b1143b24ca0beda30e044931401094b30da687e7cf8d1bb56f172d767b, base 0x400000).
- /mnt/c/Users/User/Desktop/Ruslan/Alex Gordon v1.0.3 RUS/data: read-only game data (Phase 3).
Important Context
- Phase status: 0 DONE, 1 DONE, 2 IN PROGRESS, 3–10 NOT STARTED; Phase 1 = 207 classes (Game 127 / Sexy 49 / Lib 31), 243 vtable instances.
- Evidence key: L = ev_373202ee…; V = ev_0f593dd1…, ev_880b2282…, ev_89bbcb40…; R = ev_221f6c9a…; cHero spot checks ev_70442f03…/ev_ee58ed2b…/ev_8bddcb0b….
- New evidence IDs: ev_9eb5a6b8… (mouse batch), ev_8c3ccfb7… (BASS table + stub bytes), ev_93d75ad2… (WC MarkDirty 16-19), ev_7569587e… (dtors + 0x4ef2c0 + FGetC + PakInterface1), ev_78d4f053… (small classes + !sys:/1.32/1.33 searches), ev_419c4227… (BASS_MusicLoad), ev_e0ef405c… (BASS_StreamCreateFile hit), ev_2bfb6a06… (no StreamCreateURL), ev_20cb0314… (D3DTestImage TD @0x629d94), ev_b48c65e4…/ev_328ac8c0…/ev_4901de31… (no ID_YES/NO/OK), ev_081276499…/ev_e0c83dbf… (ButtonWidget MouseDown4/MouseUp4 bytes), ev_5eb4d928… (BASS_ ×50).
- Key addresses: Image vftable 0x60592c (21; extras 17..20=0x4d5300/0x4d5310/0x4d52e0/0x4d5320), MemoryImage 0x605984 (39), DDImage 0x60584c (54; 51=0x4b83a0 LockSurface), Widget 0x60944c (70), WidgetContainer 0x6095ec (30), WidgetManager 0x60956c (30), ButtonWidget 0x6097c4 (73), Dialog 0x60966c+secondary (76), PakInterface 0x609b74 (14), ResourceManager 0x60822c (19), BassMusicInterface 0x60a824 (20), FModMusicInterface 0x60a87c (22), MusicInterface 0x60a7cc (20), DSoundManager 0x60a76c (18), DSoundInstance 0x60a738 (12), SexyAppBase 0x609294 (97).
- Open questions: names/roles of the 4 extra Image virtuals (top); exact version label (1.32/1.33-gen vs internal fork); novtable confirmation; D3DENUM flag value 2 vs D3DENUM_NO_WHQL_LEVEL; multi-vtable adjustor thunks (Phase 8); main.pak format (Phase 3); data.txt origin; default audio backend; CRT-side tables 0x5ed3d4/0x5ed490; unexplained "BCD" RTTI layout oddity (observation only).
- Working dir /home/user/re/alexgordon is now a git repo (since 2026-10-19); NOTES.md and tools/* outputs remain uncommitted.
