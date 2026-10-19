//---------------------------------------------------------------------------
// GameApp.cpp
//
// Sexy::GameApp reconstruction. Evidence for every statement here is in
// recon/phase4_evidence.md (addresses + REA evidence IDs).
//---------------------------------------------------------------------------
#include "GameApp.h"

namespace Sexy
{

//===========================================================================
// Globals
//===========================================================================
unsigned char gFullScreen = 0;    // DAT_006273a6
unsigned char gMusicOn    = 0;    // DAT_006273a7
unsigned char gSfxOn      = 0;    // DAT_006273ad

// SexyAppBase::mProdName (offset +0x44) is filled from sMain+0x68.
std::string gProdName;

// The current profile record inside "profile.dat". DAT_0062f8bc / DAT_0062f8c0 are
// the container begin/end iterator of the global profile list; the record is
// 0x6E0 bytes and is populated by the Phase 9 save-file code.
extern unsigned char* gProfileRecord;   // DAT_0062f8c0

// Default volumes pushed by GameApp::Init when no profile exists.
// 0x60d108 == 0.5, 0x60d6b0 == 0.7 (ev_6a99d8b6, ev_0bf9714b).
static const double kDefaultMasterVolume = 0.5;
static const double kDefaultMusicVolume  = 0.7;

//===========================================================================
// Constructor
//===========================================================================

// Original: 0x47f2f0  Confidence: high  Verified: yes
//
// Body (0x47f2f0..0x47f4d3, `RET 0x4` = scalar deleting constructor):
//   SexyAppBase::SexyAppBase(this);
//   this->vptr = Sexy::GameApp::vftable;      // 0x600144
//   this[+4]   = Sexy::GameApp::vftable+0x88; // DialogListener sub-vtable 0x6002cc
//   mMainModules.Init();
//   *(this+0x5c3) = 1;
//   memset(this+0x63c, 0, 0x44);
//   *(this+0x638) = 0;                        // mCFade = NULL
//   *(this+0x680) = 0;
//   LoadResourcesDtm();                        // 0x48a5d0, result ignored
//   LoadModuleByName("Arcade", this+0x684);    // 0x48d6d0
//   *(this+0x5a8) = 0;
//   *(this+0x5c3) = 1;
//   sMain* first = mMainModules.mMyfirst[0];
//   mWidth  = first->mXResolution;            // +0xC0 <- sMain+0x60
//   mHeight = first->mYResolution;            // +0xC4 <- sMain+0x64
//   mProdName = first->mStrNameGame;           // +0x44 <- sMain+0x68
//   std::string(this+0x398) = first->mStrVersion;   // <- sMain+0x84
//   GameAppSetStringA/GameAppSetStringB(...)  // 0x480850 / 0x480900
//   GameAppInstallUnitFactoryTable();         // 0x526620
//   { FILE* f; if (fopen_s(&f,"test.map","rb") == 0 && f) { fclose(f); ... } }
//
// NOTE: the original constructs SexyAppBase FIRST and only then writes the
// GameApp vtable pointers, exactly as written here.
GameApp::GameApp()
{
	SexyAppBase::SexyAppBase();

	// The vtable pointers are installed by the compiler for a constructor;
	// they are 0x600144 (primary) and 0x6002cc (DialogListener at +4).

	mMainModules.Init();

	*Member_0x5C3() = 1;
	memset((char*) this + 0x63c, 0, 0x44);   // GameApp's own 0x44-byte block
	*Member_0x638() = 0;                      // mCFade
	*Member_0x680() = 0;

	// Opens "data\resources.dtm" and reads the three blocks. The original
	// ignores the return value.
	LoadResourcesDtm();

	// Load the root MAIN_MODULE, "Arcade" (string literal at 0x5fffa4).
	LoadModuleByName(std::string("Arcade", 6), (sObject*) ((char*) this + 0x684));

	*Member_0x5A8() = 0;
	*Member_0x5C3() = 1;

	if (mMainModules.GetSize() == 0)
	{
		// The original calls the CRT's invalid-parameter handler (0x5c393c)
		// and then dereferences a NULL pointer. Reproduced as a hard failure
		// so the reconstruction stays well defined.
		InvalidParameter();
		return;
	}

	sMain* theMain = mMainModules.mMyfirst[0];

	mWidth  = theMain->mXResolution;
	mHeight = theMain->mYResolution;

	// mProdName lives in SexyAppBase at +0x44.
	gProdName = theMain->mStrNameGame;

	// std::string at GameApp+0x398. Its type is unknown; the binary copies the
	// sMain version string into it with the string::assign helper 0x403990.
	std::string* const theVersion = (std::string*) ((char*) this + 0x398);
	*theVersion = theMain->mStrVersion;

	// Two further string helpers, 0x480850 / 0x480900, whose inputs were not
	// resolved in Phase 4.
	GameAppSetStringA(0, 0);
	GameAppSetStringB(0, 0);

	// Fills the global effect/unit dispatch table at 0x62f318..0x62f514 with
	// 128 function pointers.
	GameAppInstallUnitFactoryTable();

	// Debug probe: open "test.map" read-only and close it again.
	FILE* f = 0;
	if (fopen_s(&f, "test.map", "rb") == 0 && f != 0)
	{
		fclose(f);
	}
}

// Original: 0x47f4e0  Confidence: high  Verified: yes
// Scalar deleting destructor: GameApp::~GameApp() (0x47f530) then, when the
// destructor is entered through `operator delete` (bit 0 of the flag set),
// `free(this)`.
GameApp::~GameApp()
{
}

//===========================================================================
// vtable slot 49 -- Init
//===========================================================================

// Original: 0x47f7d0  Confidence: high  Verified: yes
void GameApp::Init()
{
	SexyAppBase::Init();

	// DAT_0062f224 -- the framework-global pointer the game keeps on itself.
	gGameApp2 = this;

	LoadRecordData();     // "record.dat",  0x495440
	if (!LoadProfile())   // "profile.dat", 0x494e10
	{
		gFullScreen = 1;
		gMusicOn    = 1;
		gSfxOn      = 1;

		SetMasterVolume(kDefaultMasterVolume);
		SetMusicVolume(kDefaultMusicVolume);
	}
	else
	{
		gMusicOn    = gProfileRecord[0x1d];
		gFullScreen = gProfileRecord[0x1c];
		gSfxOn      = 1;

		SetMasterVolume((double) (*(float*) (gProfileRecord + 0x20)));
		SetMusicVolume((double) (*(float*) (gProfileRecord + 0x24)));
	}

	GameAppEarlyInit();   // 0x47ee30

	// gSexyAppBase->SwitchScreenMode(wantWindowed, is3d, force)
	//   wantWindowed = (gFullScreen == 0)
	//   is3d         = gSfxOn        (byte at DAT_006273ad -- see evidence §5)
	//   force        = false
	gSexyAppBase->SwitchScreenMode(gFullScreen == 0, gSfxOn != 0, false);

	LoadHighScores();     // "highscore.dat", 0x495d70

	// mCFade = new CFade();
	CFade* theFade = (CFade*) operator new(0x98);
	if (theFade != 0)
	{
		CFade_Construct(theFade);          // 0x520e20
		// vtable 0x603b74;  theFade->unk_0x90 = -1; theFade->unk_0x8c = -1;
	}
	*Member_0x638() = theFade;
	if (theFade)
		InitFade(theFade);                 // vtable slot 40, (mWidth, mHeight, 0, 0)

	// gSexyAppBase->mWidgetManager->SetImage(theFade)
	WidgetManager_SetImage(gSexyAppBase->mWidgetManager, theFade);

	// LoadResourceManifest() -- note: the binary's signature takes the file
	// name, unlike the no-argument form in the 1.33 framework (F-030).
	LoadResourceManifest(std::string("data/data.xml", 13));

	// Load the "Loading" resource group eagerly (ResourceManager vtable slot 15);
	// the original tests only the returned flag.
	std::string theError;
	if (!ResourceManager_LoadGroup(*Member_0x62C(), std::string("Loading", 7), theError))
	{
		*Member_0x4FD() = 1;
		ShowResourceError(true);
		return;
	}
	if (!GameAppCheckResources())           // 0x483470
	{
		*Member_0x4FD() = 1;
		ShowResourceError(true);
		return;
	}

	StartFadeFade(theFade, 0, -1);          // +0x88 = 0, +0x8c = -1, +0x90 = gIs3DActive ? 0 : 1
	GameAppStartFade(gIs3DActive == 0);
}

//===========================================================================
// vtable slot 22 -- LoadingThreadProc
//===========================================================================

// Original: 0x47fb00  Confidence: high  Verified: yes
void GameApp::LoadingThreadProc()
{
	void* const theBar = *(void**) Member_0x680();
	ResourceManager* const theRes = *Member_0x62C();

	// Paint the loading screen at 50%. The binary emits this block twice
	// (identical ICF-shifted code); one execution is the behaviour.
	if (theBar)
	{
		CallVirtual(theBar, 0x54, (float) 0.5f);
		CallVirtual(theBar, 0x44);
	}

	const int theTicks = (int) GetTickCount();
	DWORD* const theCounter = Member_0x508();

	if (CallVirtualBool(theRes, 0x30))
	{
		do
		{
			(*theCounter)++;

			if (IsShutdownFlag_0x341(this))
				return;

			if (theBar)
			{
				CallVirtual(theBar, 0x54,
					((float) (*theCounter) / (float) theTicks) * 0.3f + 0.5f);
				CallVirtual(theBar, 0x44);
			}
		} while (CallVirtualBool(theRes, 0x30));
	}

	if (!ResourcesRemain() && BuildPostLoadUI())
	{
		// 0x481770 / 0x496450 / 0x47ef00 / 0x42ca60 / 0x480e20 / 0x480d20 /
		// 0x40e3f0 ("DATA\DESIGN0\MAP0?.TGA") / 0x47fe10 / 0x4869a0 build the
		// post-load UI, then the progress bar is drawn at 100%.
		if (theBar)
			CallVirtual(theBar, 0x54, (float) 1.0f);
		return;
	}

	ShowResourceError(false);
	*Member_0x4FD() = 1;       // mLoadingThreadCompleted
}

//===========================================================================
// vtable slots 16 / 81 / 82
//===========================================================================

// Original: 0x47fe60  Confidence: high  Verified: yes
//   if (this[0x4fd] != 0) return;
//   GameAppAfterLoad();                       // 0x4807a0
//   if (DAT_006273a7 != 0) { SetCursorFlag(1); gLoadingDone = 1; return; }
//   SetCursorFlag(0); gLoadingDone = 1;
void GameApp::LoadingThreadCompleted()
{
	if (*Member_0x4FD() != 0)
		return;

	GameAppAfterLoad();

	if (gMusicOn != 0)
	{
		SetLoadingCursor(1);        // 0x518a50
		gLoadingDone = 1;
		return;
	}

	SetLoadingCursor(0);            // 0x518a50
	gLoadingDone = 1;
}

// Original: 0x47fea0  Confidence: high  Verified: yes
//   if (this[0x678]) { this[0x678]->vtable[0x120](0); gFocusSaved = gFocusPrev; }
// (no stack arguments: `RET`, so this is an argument-less override)
void GameApp::GotFocus()
{
	void* const theObject = *Member_0x678();
	if (theObject)
	{
		CallVirtual(theObject, 0x120, (int) 0);
		gFocusSaved = gFocusPrev;
	}
}

// Original: 0x47fed0  Confidence: high  Verified: yes
//   if (this[0x678]) { this[0x678]->vtable[0x120](1); gFocusPrev = gFocusSaved; gFocusSaved = 1; }
void GameApp::LostFocus()
{
	void* const theObject = *Member_0x678();
	if (theObject)
	{
		CallVirtual(theObject, 0x120, (int) 1);
		gFocusPrev = gFocusSaved;
		gFocusSaved = 1;
	}
}

} // namespace Sexy