//---------------------------------------------------------------------------
// stubs.h
//
// Declaration-only stubs for every game class the Phase 4 reconstruction has
// to name but is explicitly NOT allowed to reconstruct yet
// (project rule: sXxx toolkit = Phase 5, menus/dialogs = Phase 6).
//
// Everything here is "identified" from the RTTI/vtable map in NOTES.md §2 and
// the factory at 0x4945f0. No bodies are reconstructed.
//---------------------------------------------------------------------------
#ifndef ALEXGORDON_STUBS_H
#define ALEXGORDON_STUBS_H

#include "SexyPrelude.h"

//---------------------------------------------------------------------------
// Global game state (no names recovered -- see recon/phase4_evidence.md §5)
//---------------------------------------------------------------------------
extern Sexy::SexyAppBase* gGameApp;      // DAT_0062f234, set by WinMain 0x4814a8
extern void*            gGameApp2;      // DAT_0062f224, set by GameApp::Init 0x47f804

extern unsigned char gFlagFullScreen;   // DAT_006273a6
extern unsigned char gFlagMusicOn;      // DAT_006273a7
extern unsigned char gFlagSfxOn;        // DAT_006273ad
extern unsigned char gFocusSaved;       // DAT_0062f219
extern unsigned char gFocusPrev;        // DAT_0062f21a
extern unsigned char gLoadingDone;      // DAT_0062f222
extern int           gIs3DActive;       // DAT_00628b04 (0 == 3D off)
extern void*         gDtmHeader;        // DAT_0062f240
extern void*         gDtmBlockA;        // DAT_0062f23c

//---------------------------------------------------------------------------
// Save-file readers (Phase 9), called from GameApp::Init.
//---------------------------------------------------------------------------
bool LoadRecordData();    // 0x495440  "record.dat"
bool LoadProfile();       // 0x494e10  "profile.dat"
void LoadHighScores();    // 0x495d70  "highscore.dat"

//---------------------------------------------------------------------------
// Game helpers called from GameApp::Init / LoadingThreadProc. Not
// characterised in Phase 4.
//---------------------------------------------------------------------------
void GameAppEarlyInit();     // 0x47ee30
bool GameAppCheckResources(); // 0x483470, ECX = the object at GameApp+0x62c
void GameAppStartFade(bool);  // 0x47ff60
void GameAppLoadingTick();    // 0x480760
void GameAppAfterLoad();      // 0x4807a0
void GameAppSetStringA(const char*, unsigned int); // 0x480850
void GameAppSetStringB(const char*, unsigned int); // 0x480900
void GameAppInstallUnitFactoryTable();            // 0x526620

//---------------------------------------------------------------------------
// Helpers referenced by the Phase 4 reconstruction that are NOT reconstructed
// yet. Declared here so GameApp.cpp / Main.cpp are self-consistent.
//---------------------------------------------------------------------------

// The MSVC 2005 CRT invalid-parameter handler (0x5c393c). The original calls it
// when the "Arcade" module failed to load and then dereferences NULL; the
// reconstruction calls it and bails out.
void InvalidParameter();

// CFade is Phase 6. Only the constructor (0x520e20) and the two calls Init()
// makes are needed here.
class CFade
{
public:
	CFade();                       // 0x520e20, sizeof 0x98, vtable 0x603b74
	virtual ~CFade();
};

// The two virtuals GameApp::Init calls on a CFade:
//   vtable slot 40 with (mWidth, mHeight, 0, 0)
//   vtable slots +0x88/+0x8C/+0x90 hold the fade rectangle / 3D flag
void CFade_Construct(CFade* theFade);                     // 0x520e20
void InitFade(CFade* theFade);                            // vtable slot 40
void StartFadeFade(CFade* theFade, int theX, int theY);   // +0x88/+0x8C/+0x90

// Generic "call virtual slot N of this object with this argument" helpers.
// The reconstruction uses them instead of naming classes it has not built yet.
void CallVirtual(void* theObject, int theSlot);
void CallVirtual(void* theObject, int theSlot, int theArg);
void CallVirtual(void* theObject, int theSlot, float theArg);
bool CallVirtualBool(void* theObject, int theSlot);

// GameApp::LoadingThreadProc collaborators (0x47fb00).
bool ResourcesRemain();                    // LoadNextResource-style probe
bool BuildPostLoadUI();                    // 0x481770 / 0x496450 / 0x47ef00 / 0x42ca60
                                          // / 0x480e20 / 0x480d20 / 0x40e3f0 /
                                          // 0x47fe10 / 0x4869a0
void SetLoadingCursor(int theOn);          // 0x518a50

// SexyAppBase flag accessors used by GameApp (the byte at this+0x341).
bool IsShutdownFlag_0x341(Sexy::SexyAppBase* theApp); // byte at theApp+0x341

// The string member SexyAppBase keeps at +0x44 (mProdName) and the framework's
// mWidgetManager at +0x320 are declared in SexyPrelude.h; these are the two
// operations GameApp performs on them.
void WidgetManager_SetImage(WidgetManager* theManager, void* theImage); // vtable slot 3
void ResourceManager_LoadGroup(ResourceManager* theManager,
                               const std::string& theGroup,
                               std::string& theError);                 // vtable slot 15
void SexyAppBase_CallSlot17(SexyAppBase* theApp, int theArg);          // vtable slot 17

//---------------------------------------------------------------------------
// sXxx toolkit (Phase 5). Sizes come from the factory 0x4945f0.
//---------------------------------------------------------------------------
class sObject;
class sMain;
class sMenu;
class sDialog;
class sSprite;
class sText;
class sObjectBar;
class sSpriteLeaf;
class sSpriteOblako;
class sSpriteWater;
class sSpriteHorde;
class sSpriteCaustic;
class sSpriteWave;
class sSpriteSkew;
class sSpriteEyes;
class cEmitterInterface;
class cParticleInterface;
class cFishArea;
class cMapArrow;
class cButtonGlow;
class cAnimSprite;
class sObjButton;
class sObjCheckbox;
class sUnkn;
class sListBox;
class sEditBox;
class sListener;
class sButton;

// Phase 5: declared only, no bodies.
struct sStub { int mSize; };   // placeholder base so the stubs stay distinct types

//---------------------------------------------------------------------------
// Game UI / effect classes referenced by GameApp but reconstructed later.
//---------------------------------------------------------------------------
class CFade;
class cGame;
class CBaseMenu;
class CBaseDialog;

#endif // ALEXGORDON_STUBS_H