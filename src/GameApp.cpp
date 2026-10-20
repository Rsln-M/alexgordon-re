//---------------------------------------------------------------------------
// GameApp.cpp
//
// Sexy::GameApp reconstruction.  Every statement below was read out of the
// instruction stream of the address named in its header comment; the
// instruction-level evidence IDs are in NOTES.md §5 (F-044 .. F-056) and in
// recon/phase4_evidence.md / recon/phase4b_corrections.md.
//
// NOTHING in this file has been compiled or diffed against the original --
// there is no compiler on this machine (see the session log).  Every
// "Verified:" field therefore reads `no`.
//---------------------------------------------------------------------------
#include "GameApp.h"

#include <stdlib.h>
#include <string.h>

namespace Sexy
{

//===========================================================================
// Globals (see stubs.h: names are the addresses, the comments are what the
// code does with them)
//===========================================================================
void*          unk_0x62F224  = 0;   // GameApp::Init stores `this` (0x47f804)
void*          unk_0x62B828  = 0;   // built by LoadingThreadProc (0x47fd3e)
void*          unk_0x62F238  = 0;   // built by LoadingThreadProc (0x47fd9a)
unsigned char  unk_0x6273A6  = 0;
unsigned char  unk_0x6273A7  = 0;
unsigned char  unk_0x6273AD  = 0;
int            unk_0x628B04  = 0;
unsigned char  unk_0x62F219  = 0;
unsigned char  unk_0x62F21A  = 0;
unsigned char  unk_0x62F222  = 0;
std::string    unk_0x628AF0;

//---------------------------------------------------------------------------
// Accessors for the offsets that belong to the SexyAppBase subobject.
// The binary's SexyAppBase is not byte-identical to the 1.33 header (F-058),
// so these reach into the base subobject by a fixed offset instead of by a
// member name.
//---------------------------------------------------------------------------
// Original: 0x50902b (SexyAppBase's own constructor)  Confidence: high  Verified: no
std::string& VersionStringOf(SexyAppBase* theApp)
{
	return *(std::string*) ((char*) theApp + 0x398);
}

BYTE& Unk_0x4FD(SexyAppBase* theApp)         { return *(BYTE*)   ((char*) theApp + 0x4FD); }
DWORD& Unk_0x508(SexyAppBase* theApp)        { return *(DWORD*)  ((char*) theApp + 0x508); }
BYTE& Unk_0x5A8(SexyAppBase* theApp)         { return *(BYTE*)   ((char*) theApp + 0x5A8); }
BYTE& Unk_0x5C3(SexyAppBase* theApp)         { return *(BYTE*)   ((char*) theApp + 0x5C3); }
ResourceManager* ResourceManagerOf(SexyAppBase* theApp) { return *(ResourceManager**) ((char*) theApp + 0x62C); }

//===========================================================================
// String helpers of the constructor (reconstructed from the instructions)
//===========================================================================

// Original: 0x480850  Confidence: high  Verified: no
// Calling convention observed: theOut in ESI, theSuffix in EDI, theBase at
// [ESP+4].  Body:
//     std::string tmp = theBase;                  // 0x403990 assign(str,0,npos)
//     tmp.append(theSuffix, strlen(theSuffix));   // 0x480af0  APPEND, not assign!
//     theOut = tmp;                               // 0x403990 + free(tmp._Ptr)
// Evidence: ev_1f1443e6, ev_53e613da.
//
// 0x480AF0 is an APPEND, not an assign: it computes the new size as
// _Size + theArg (0x480b5c/0x480b5f) and copies at the END of the string, with
// an aliasing check at 0x480b0d for the self-overlap case.  Using assign()
// here would have thrown away the base string and produced "<version>"
// instead of "<prodName> - <version>".
void ConcatWithSuffix(std::string& theOut, const char* theSuffix, const std::string& theBase)
{
	std::string tmp = theBase;
	tmp.append(theSuffix, strlen(theSuffix));
	theOut = tmp;
}

// Original: 0x480900  Confidence: high  Verified: no
// Calling convention observed: theOut in EDI, theIn at [ESP+4], theAdd at
// [ESP+8].  Body:
//     std::string tmp = theIn;                        // 0x403990
//     tmp.append(theAdd, 0, std::string::npos);       // 0x480a00 substr(0,npos)
//     theOut = tmp;
// Evidence: ev_acb680db, ev_ca6bfa3f.
void AppendString(std::string& theOut, const std::string& theIn, const std::string& theAdd)
{
	std::string tmp = theIn;
	tmp.append(theAdd, 0, std::string::npos);
	theOut = tmp;
}

//===========================================================================
// Constructor
//===========================================================================

// Original: 0x47f2f0  Confidence: high  Verified: no
//
// Order of the original body (0x47f2f0..0x47f4d3, evidence ev_614bbff1):
//   1. SexyAppBase::SexyAppBase(this)                    0x47f31d
//   2. the GameApp vtables are installed                  0x47f32e / 0x47f335
//      (primary 0x600144 at +0, DialogListener 0x6002cc at +4)
//   3. mMainModules' three pointers are zeroed           0x47f33c
//   4. memset(this+0x63C, 0, 0x44)                       0x47f354
//   5. mCFade (+0x638) = NULL, unk_0x680 (+0x680) = NULL  0x47f35c / 0x47f362
//   6. LoadResourcesDtm()   -- the return value is discarded  0x47f368
//   7. LoadModuleByName("Arcade", &mMainModules)         0x47f390
//   8. [this+0x5A8] = 0, [this+0x5C3] = 1                 0x47f395 / 0x47f39b
//   9. CRT iterator checks on mMainModules, then
//      mWidth/mHeight <- sMain+0x60/+0x64                  0x47f3c0
//  10. mProdName (+0x44)      <- sMain+0x68  (_strNameGame) 0x47f3de
//      version string (+0x398) <- sMain+0x84  (_strVersion) 0x47f3f3
//  11. 0x480850 then 0x480900 then mTitle (+0x60) = result 0x47f402 / 0x47f418 /
//      0x47f42c
//  12. mRegKey (+0x7C) = mProdName (+0x44)                0x47f47b
//  13. 0x526620 -- installs the 128-entry effect/unit table
//  14. fopen_s("test.map","rb"); if it opened: fclose and set the global
//      std::string at 0x628AF0 to "test.map"              0x47f494 / 0x47f4b9
//
// The original builds the base class FIRST and installs its own vtables after;
// that is what the source order below reproduces.
GameApp::GameApp() : SexyAppBase()
{
	// step 1 (SexyAppBase::SexyAppBase(this) at 0x47f31d) and steps 2-3 (the
	// GameApp vtables and the mMainModules pointers) are emitted by the
	// compiler before this body runs.

	// step 4 -- the original memsets 0x44 bytes at +0x63C, i.e. +0x63C..+0x67F,
	// which is exactly unk_63C followed by unk_67C.
	memset(unk_63C, 0, sizeof(unk_63C) + sizeof(unk_67C));

	// step 5
	mCFade      = 0;
	unk_0x680   = 0;

	// step 6 -- opens "data\resources.dtm" and reads the three blocks
	LoadResourcesDtm();

	// step 7 -- the MAIN module "Arcade" (string at 0x5fffa4) is pushed into
	// mMainModules.  NOTE: the second parameter is the LIST, not an sObject;
	// Phase 4 passed a fake `sObject*` here, which made the loader read
	// `theRoot+0x20` == GameApp+0x6A4, past the last member.
	LoadModuleByName(std::string("Arcade", 6), &mMainModules);

	// step 8
	Unk_0x5A8((SexyAppBase*) this) = 0;
	Unk_0x5C3((SexyAppBase*) this) = 1;

	// step 9 -- the original calls the CRT invalid-parameter handler when the
	// list is empty (0x5c393c at 0x47f3b6) and then dereferences it anyway.
	if (mMainModules.empty())
	{
		InvalidParameter();
		return;
	}

	sMain* theMain = mMainModules[0];

	mWidth  = theMain->mXResolution;      // SexyAppBase+0xC0
	mHeight = theMain->mYResolution;      // SexyAppBase+0xC4

	// step 10
	mProdName = theMain->mStrNameGame;             // SexyAppBase+0x44
	VersionStringOf((SexyAppBase*) this) = theMain->mStrVersion;   // +0x398

	// step 11 -- mTitle = mProdName + " - " + <version>
	//           (0x5fffac = " - ", 0x5fffb0 = "test.map", 0x5fffa4 = "Arcade")
	std::string theTitlePart;
	ConcatWithSuffix(theTitlePart, " - ", mProdName);               // 0x480850

	std::string theTitle;
	AppendString(theTitle, theTitlePart, VersionStringOf((SexyAppBase*) this)); // 0x480900

	mTitle = theTitle;                                               // SexyAppBase+0x60

	// step 12 -- the registry key is the product name
	mRegKey = mProdName;                                             // SexyAppBase+0x7C

	// step 13
	GameAppInstallUnitFactoryTable();                                 // 0x526620

	// step 14 -- a read-only probe that leaves the file name in a global
	FILE* f = 0;
	if (fopen_s(&f, "test.map", "rb") == 0 && f != 0)
	{
		fclose(f);
		unk_0x628AF0.assign("test.map", 8);
	}
}

// Original: 0x47f530 (the destructor body called from the deleting destructor
//           0x47f4e0)  Confidence: low  Verified: no
// The scalar deleting destructor is
//   `call 0x47f530; test byte [esp+8],1; jz; push this; call operator delete`
// (ev_7a306c58).  0x47f530 was NOT disassembled in Phase 4 or 4c, so the body
// below is empty and is known to be incomplete: it very likely releases
// mMainModules, mCFade and the other GameApp members.
// TODO(Phase 4c): disassemble 0x47f530.
GameApp::~GameApp()
{
}

//===========================================================================
// vtable slot 49 -- Init
//===========================================================================

// Original: 0x47f7d0  Confidence: high  Verified: no
// Evidence: ev_0e30f9db (re-read in Phase 4c), ev_9f6c7573.
void GameApp::Init()
{
	SexyAppBase::Init();                       // 0x517d10
	unk_0x62F224 = this;                       // 0x47f804

	LoadRecordData();                          // 0x495440  "record.dat"
	if (!LoadProfile())                        // 0x494e10  "profile.dat"
	{
		// 0x47f830..0x47f847: all three flags default to 1 and the volumes are
		// set to the constants 0x60D108 (0.5) and 0x60D6B0 (0.7) through
		// vtable slots 60 / 61.
		unk_0x6273A6 = 1;
		unk_0x6273A7 = 1;
		unk_0x6273AD = 1;

		SetMasterVolume(0.5);                 // vtable slot 60
		SetMusicVolume(0.7);                   // vtable slot 61
	}
	else
	{
		// 0x47f888 / 0x47f8bb: profile bytes +0x1D -> 0x6273A7, +0x1C -> 0x6273A6;
		// 0x6273AD is forced to 1; the volumes come from the floats at +0x20 and
		// +0x24, widened to double.
		unk_0x6273A7 = unk_0x62F8C0[0x1d];
		unk_0x6273A6 = unk_0x62F8C0[0x1c];
		unk_0x6273AD = 1;

		SetMasterVolume((double) (*(float*) (unk_0x62F8C0 + 0x20)));   // slot 60
		SetMusicVolume((double) (*(float*) (unk_0x62F8C0 + 0x24)));   // slot 61
	}

	GameAppEarlyInit(this);                    // 0x47ee30

	// 0x47f93f..0x47f960: gSexyAppBase->SwitchScreenMode() -- vtable slot 67 --
	// with (wantWindowed = (unk_0x6273A6 == 0), is3d = unk_0x6273AD, false).
	gSexyAppBase->SwitchScreenMode(unk_0x6273A6 == 0, unk_0x6273AD != 0, false);

	LoadHighScores();                          // 0x495d70  "highscore.dat"

	// 0x47f967: new CFade(0x98).  The constructor is 0x520e20; the vtable
	// 0x603b74 and the two -1 stores happen in Init, not in the constructor.
	CFade* theFade = new CFade();
	if (theFade)
	{
		theFade->mFadeY   = (DWORD) -1;       // +0x8C
		theFade->mFadeMode = (DWORD) -1;      // +0x90
	}
	mCFade = theFade;                         // +0x638

	if (theFade)
		CFade_Slot40(theFade, mWidth, mHeight, 0, 0);   // vtable slot 40

	// 0x47f9cd: mWidgetManager->AddWidget(theFade).  WidgetManager's vtable
	// slot 3 is WidgetContainer::AddWidget(Widget*) (sexy133
	// WidgetContainer.h:52).  Sexy::CFade derives from Sexy::Widget (RTTI
	// chain: CFade -> Widget -> WidgetContainer, stubs.h), so the cast is to
	// the DIRECT base.  The CFade placeholder is not a Sexy::Widget, hence
	// the explicit cast.
	mWidgetManager->AddWidget((Widget*) theFade);

	// 0x47fa04: SexyAppBase::LoadResourceManifest("data/data.xml").  The fork's
	// overload takes the file name -- see stubs.h.
	SexyAppBase_LoadResourceManifest((SexyAppBase*) this, std::string("data/data.xml", 13));

	// 0x47fa30: ResourceManager vtable slot 15 with the group name; the result
	// is a bool.  On false: set +0x4FD and ShowResourceError(true).
	if (!ResourceManager_Slot15(ResourceManagerOf((SexyAppBase*) this), std::string("Loading", 7)))
	{
		Unk_0x4FD((SexyAppBase*) this) = 1;
		ShowResourceError(true);              // 0x516c60
		return;
	}

	// 0x47faa0
	if (!GameAppCheckResources(ResourceManagerOf((SexyAppBase*) this)))   // 0x483470
	{
		Unk_0x4FD((SexyAppBase*) this) = 1;
		ShowResourceError(true);
		return;
	}

	// 0x47faa9..0x47fae6 -- the branch sense was re-read in Phase 4d:
	//   0x47faaf: CMP dword ptr [0x00628b04], EBX   (EBX == 0)
	//   0x47facf: JNZ 0x0047fadf
	//   0x47fad1: MOV dword ptr [EAX + 0x90], 0x1    <- the byte is ZERO
	//   0x47fadb: PUSH 0x1
	//   0x47fadf: MOV dword ptr [EAX + 0x90], EBX    <- the byte is NONZERO
	//   0x47fae5: PUSH EBX                            (pushes 0)
	// => zero: +0x90 = 1 and the argument is 1;  nonzero: +0x90 = 0, argument 0.
	// (F-050 had the byte's sense inverted; it is corrected in NOTES.md.)
	mCFade->mFadeX = 0;                        // +0x88
	mCFade->mFadeY = (DWORD) -1;               // +0x8C
	if (unk_0x628B04 != 0)
	{
		mCFade->mFadeMode = 0;                 // +0x90
		CFade_FadeTo(mCFade, false);           // 0x47ff60, PUSH EBX (0)
	}
	else
	{
		mCFade->mFadeMode = 1;                 // +0x90
		CFade_FadeTo(mCFade, true);            // 0x47ff60, PUSH 0x1
	}
}

//===========================================================================
// vtable slot 22 -- LoadingThreadProc
//===========================================================================

// Original: 0x47fb00  Confidence: medium  Verified: no
// Evidence: ev_94c2c943.
//
// The body is reproduced step for step, but SIX of its collaborators are
// declared-not-implemented (see stubs.h), so this is the observable skeleton,
// not a working replacement:
//
//   0x47fb28  0x48a960(this)                       [uncharacterised]
//   0x47fb2d  if (unk_0x680) { unk_0x680->+0xA0 image, its vtable slot 21 with
//               the float 0x5FC9FC (0.5); then unk_0x680's vtable slot 17 }
//             -- the identical block is emitted a second time (ICF-duplicated)
//   0x47fb8b  std::string "Game" (0x5ffffc, length 4)
//   0x47fbb0  ResourceManager vtable slot 14 with that string
//   0x47fc02  0x4f97f0(mResourceManager, &"Game") -> int (a resource count)
//   0x47fc31  ResourceManager vtable slot 12 (LoadNextResource) -> bool
//   0x47fc52  loop: [this+0x508]++, stop if the byte at [this+0x341] is set,
//             ratio = [this+0x508] / <count>, then the bar is set to
//             ratio * 0.3 + 0.5 (0x60D180 and 0x60D108) and slot 12 is polled
//   0x47fcd4  if (!0x4f5ad0(mResourceManager)) -> the failure branch below
//   0x47fce9  if (!0x481770())                   -> the failure branch below
//   0x47fcf6  0x496450(); 0x47ef00(); 0x42ca60(); 0x480e20();
//             new(0x28) 0x480d20 -> the global 0x62b828, byte [obj+0x24] = 1,
//             three calls to 0x40e3f0(name, 0) with "DATA\DESIGN0\MAP00.TGA",
//             "…MAP01.TGA" and a third string at 0x60004C,
//             new(0x48) 0x47fe10 -> the global 0x62F238,
//             0x4869a0(); byte [[0x62b828]+0x24] = 0; 0x480760();
//             then the bar is set to 1.0
//   0x47fde2  failure: ShowResourceError(false) (0x516c60) and [this+0x4FD] = 1
void GameApp::LoadingThreadProc()
{
	GameApp_48A960(this);                    // 0x48a960

	void* theBar = unk_0x680;

	// 0x47fb2d..0x47fb5b and 0x47fb5d..0x47fb89: TWO IDENTICAL blocks, and
	// BOTH are on the executed path -- the first is guarded by
	//   0x47fb35: CMP EAX, EBX ; 0x47fb37: JZ 0x0047fb5d
	// i.e. it is skipped only when the bar is NULL, and the second block then
	// repeats the same test (0x47fb63/0x47fb65) and the same two calls.  So
	// when the bar exists the pair of calls happens TWICE.
	if (theBar)
	{
		GameApp_BarSetProgress(theBar, 0.5f);   // image->vtable slot 21
		GameApp_BarInvalidate(theBar);          // theBar->vtable slot 17
	}

	if (theBar)
	{
		GameApp_BarSetProgress(theBar, 0.5f);   // image->vtable slot 21
		GameApp_BarInvalidate(theBar);          // theBar->vtable slot 17
	}

	std::string theGroup("Game", 4);

	ResourceManager* theRes = ResourceManagerOf((SexyAppBase*) this);

	ResourceManager_Slot14(theRes, theGroup);   // vtable offset 0x38

	int theCount = ResourceManager_4F97F0(theRes, theGroup);   // 0x4f97f0

	bool theLoadingFailed = false;

	// 0x47fc52..0x47fc7d: the loop body.  The byte test at +0x341 is
	//   0x47fc61: CMP byte ptr [EDI + 0x341], BL
	//   0x47fc7d: JNZ 0x0047fdf1
	// and 0x47fdf1 is the function's EPILOGUE (the SEH restore, POPs and
	// RET), so a set byte makes the function RETURN -- it does not break out
	// of the loop and continue with the post-load work.
	while (ResourceManager_Slot12(theRes))      // vtable offset 0x30
	{
		Unk_0x508((SexyAppBase*) this)++;

		if (IsSet_0x341((SexyAppBase*) this))   // the byte at +0x341
			return;

		if (theBar)
		{
			const float theRatio =
				(float) Unk_0x508((SexyAppBase*) this) / (float) theCount;
			GameApp_BarSetProgress(theBar, theRatio * 0.3f + 0.5f);
			GameApp_BarInvalidate(theBar);
		}
	}

	// 0x47fcd4: `if (!0x4f5ad0(res)) goto failed;`
	theLoadingFailed = !ResourceManager_4F5AD0(theRes);

	// 0x47fce9: `if (!0x481770()) goto failed;`
	if (!theLoadingFailed && !BuildPostLoadUI_0x481770())
		theLoadingFailed = true;

	if (theLoadingFailed)
	{
		// 0x47fde2
		ShowResourceError(false);                   // 0x516c60 with 0
		Unk_0x4FD((SexyAppBase*) this) = 1;         // 0x47fdea
		return;
	}

	GameApp_PostLoad_0x496450();                // 0x496450
	GameApp_PostLoad_0x47EF00();                // 0x47ef00
	GameApp_PostLoad_0x42CA60();                // 0x42ca60
	GameApp_PostLoad_0x480E20();                // 0x480e20

	void* theMap = GameApp_New0x28();
	if (theMap)
		GameApp_Construct0x28(theMap);           // 0x480d20

	unk_0x62B828 = theMap;
	if (theMap)
		*(BYTE*) ((char*) theMap + 0x24) = 1;

	GameApp_AddDesignImage(theMap, "DATA\\DESIGN0\\MAP00.TGA");   // 0x40e3f0
	GameApp_AddDesignImage(theMap, "DATA\\DESIGN0\\MAP01.TGA");   // 0x40e3f0
	// TODO(Phase 4c): the third call uses the literal at 0x60004C; the address
	// was read (ev_2cd51d19 context) but the string's text was not.

	void* theState = GameApp_New0x48();
	if (theState)
		GameApp_Construct0x48(theState);         // 0x47fe10

	unk_0x62F238 = theState;

	GameApp_PostLoad_0x4869A0();                // 0x4869a0

	if (theMap)
		*(BYTE*) ((char*) theMap + 0x24) = 0;

	GameAppAfterLoad(this);                    // 0x480760

	if (theBar)
		GameApp_BarSetProgress(theBar, 1.0f);
}

//===========================================================================
// vtable slots 16 / 81 / 82
//===========================================================================

// Original: 0x47fe60  Confidence: medium  Verified: no
// `if (this[0x4FD]) return; 0x4807A0; if (byte 0x6273A7) { 0x518A50(1);
// unk_0x62F222 = 1; return; } 0x518A50(0); unk_0x62F222 = 1;`
// NOTE: 0x518A50 was not disassembled; it is SexyAppBase::SetCursor's helper.
void GameApp::LoadingThreadCompleted()
{
	if (Unk_0x4FD((SexyAppBase*) this) != 0)
		return;

	GameAppAfterLoad(this);                    // 0x4807a0

	if (unk_0x6273A7 != 0)
	{
		SetLoadingCursor(1);                    // 0x518a50
		unk_0x62F222 = 1;
		return;
	}

	SetLoadingCursor(0);                        // 0x518a50
	unk_0x62F222 = 1;
}

// Original: 0x47fea0  Confidence: medium  Verified: no
// `if (this[0x678]) { this[0x678]->vtable[0x120](0); unk_0x62F219 =
// unk_0x62F21A; }` -- vtable offset 0x120 = slot 72, called with one int and no
// other argument.
void GameApp::GotFocus()
{
	if (unk_0x678)
	{
		GameApp_Slot72(unk_0x678, 0);
		unk_0x62F219 = unk_0x62F21A;
	}
}

// Original: 0x47fed0  Confidence: medium  Verified: no
// `if (this[0x678]) { this[0x678]->vtable[0x120](1); unk_0x62F21A =
// unk_0x62F219; unk_0x62F219 = 1; }`
void GameApp::LostFocus()
{
	if (unk_0x678)
	{
		GameApp_Slot72(unk_0x678, 1);
		unk_0x62F21A = unk_0x62F219;
		unk_0x62F219 = 1;
	}
}

} // namespace Sexy