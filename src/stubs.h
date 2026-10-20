//---------------------------------------------------------------------------
// stubs.h
//
// Declaration-only stubs for everything the Phase 4 reconstruction has to name
// but is explicitly NOT allowed to reconstruct yet (project rule: the sXxx
// toolkit is Phase 5, menus/dialogs are Phase 6).
//
// Every declaration here is either
//   (a) taken from the real framework header in src/framework/ (no body here), or
//   (b) a game symbol whose address is known from AlexGordon.exe but whose body
//       has not been reconstructed.  Those carry the address and a TODO.
//
// Nothing in this file guesses behaviour: a function whose body is unknown is
// declared, not implemented.  (Implemented stubs live in ResourceLoader.cpp and
// GameApp.cpp, each with an "Original: 0xADDR" line.)
//---------------------------------------------------------------------------
#ifndef ALEXGORDON_STUBS_H
#define ALEXGORDON_STUBS_H

#include "framework/SexyAppFramework/SexyAppBase.h"
#include "framework/SexyAppFramework/WidgetManager.h"
#include "framework/SexyAppFramework/ResourceManager.h"

namespace Sexy
{
	class GameApp;
	class CFade;
	class CBaseMenu;
	class CBaseDialog;
	class cGame;
	class cIntroSplash;
}

//===========================================================================
// Globals
//
// No name survived in the binary: every global below is named after its
// address (unk_<address>) and described by what the code does with it.  The
// descriptions are observations, not recovered names.
//===========================================================================

// The app object.  GameApp's constructor stores `this` here (0x47f804); WinMain
// stores the same pointer at 0x62f234 and deletes it.
extern void*          unk_0x62F224;
extern Sexy::GameApp* unk_0x62F234;

// Settings bytes written by GameApp::Init (0x47f830..0x47f8c1):
//   0x6273A6 -> SwitchScreenMode(wantWindowed = (this byte == 0), ...)
//   0x6273A7 -> read back by LoadingThreadCompleted (0x47fe60)
//   0x6273AD -> SwitchScreenMode(is3d); always 1 after Init.
extern unsigned char unk_0x6273A6;
extern unsigned char unk_0x6273A7;
extern unsigned char unk_0x6273AD;

// 0x628B04: tested by GameApp::Init (0x47faf9).  Non-zero selects 3D; the byte
// decides CFade+0x90 and the argument passed to 0x47ff60.
extern int            unk_0x628B04;

// 0x62F219 / 0x62F21A: the two bytes exchanged by GotFocus (0x47fea0) and
// LostFocus (0x47fed0).
extern unsigned char unk_0x62F219;
extern unsigned char unk_0x62F21A;

// 0x62F222: set to 1 at the end of LoadingThreadCompleted (0x47fe60).
extern unsigned char unk_0x62F222;

// 0x62F223: set to 1 at the top of 0x483470.
extern unsigned char unk_0x62F223;

// 0x62F240 / 0x62F23C: the parsed Resources.dtm header and the block-A index
// array, allocated by LoadResourcesDtm (0x48a5d0) and ReadBlockA (0x48d670).
extern void*          unk_0x62F240;   // 36-byte ResDtmHeader
extern void*          unk_0x62F23C;   // ResIndexRecord[ block A count ]

// 0x62F8BC / 0x62F8C0: begin iterator and current record pointer of the global
// profile list filled by 0x494E10 ("profile.dat").  GameApp::Init reads the
// record at [0x62F8C0] + 0x1C / 0x1D / 0x20 / 0x24.
extern void*          unk_0x62F8BC;
extern unsigned char* unk_0x62F8C0;   // 0x6E0-byte record (F-037)

// 0x628AF0: a std::string the GameApp constructor overwrites with "test.map"
// when the probe file opens (0x47f4ad..0x47f4b9).
extern std::string    unk_0x628AF0;

// WinMain globals (0x481460).
extern HINSTANCE      unk_0x62E8EC;   // hInstance, stored by the game
extern HINSTANCE      unk_0x62B984;   // hInstance, stored by the framework
extern HCURSOR        unk_0x62B980;   // LoadCursor(NULL, IDC_ARROW)

//===========================================================================
// Save-file readers (Phase 9).  Called from GameApp::Init in this order:
// 0x495440 "record.dat", 0x494e10 "profile.dat", 0x495d70 "highscore.dat".
// Bodies are NOT reconstructed; only their use in Init is.
//===========================================================================
bool LoadRecordData();    // 0x495440  return value tested (TEST AL,AL @0x47f816)
bool LoadProfile();       // 0x494E10  return value tested
void LoadHighScores();    // 0x495D70  return value ignored

//===========================================================================
// Game helpers: address known, body not reconstructed.  The calls below keep
// the call graph honest; they do not reproduce the callee's behaviour.
//===========================================================================
void GameAppEarlyInit(Sexy::GameApp* theApp);              // 0x47EE30  (ECX = this)
bool GameAppCheckResources(Sexy::ResourceManager* theRes); // 0x483470  (ECX = the manager)
void GameAppInstallUnitFactoryTable();                     // 0x526620
void GameAppAfterLoad(Sexy::GameApp* theApp);               // 0x4807A0

// GameApp::LoadingThreadProc collaborators.  None of these bodies were
// disassembled; each declaration is the call site, nothing more.
void GameApp_48A960(Sexy::GameApp* theApp);          // 0x48A960, first statement
void GameApp_BarSetProgress(void* theBar, float theFrac); // theBar->+0xA0 image,
	//   its vtable slot 21 (0x54); the float constant is 0x5FC9FC (0.5)
void GameApp_BarInvalidate(void* theBar);           // theBar->vtable slot 17 (0x44)
void GameApp_Slot72(void* theObject, int theFlag);   // vtable offset 0x120
void SetLoadingCursor(int theOn);                    // 0x518A50
bool IsSet_0x341(Sexy::SexyAppBase* theApp);         // the byte at theApp+0x341

bool ResourceManager_Slot12(Sexy::ResourceManager* theRes);                // vtable 0x30, no args, returns bool (LoadNextResource in the 1.33 header)
bool ResourceManager_Slot14(Sexy::ResourceManager* theRes, std::string& theGroup); // vtable 0x38
int  ResourceManager_4F97F0(Sexy::ResourceManager* theRes, std::string& theGroup); // 0x4F97F0
bool ResourceManager_4F5AD0(Sexy::ResourceManager* theRes);                // 0x4F5AD0

bool BuildPostLoadUI_0x481770();                      // 0x481770
void GameApp_PostLoad_0x496450();                     // 0x496450
void GameApp_PostLoad_0x47EF00();                     // 0x47EF00
void GameApp_PostLoad_0x42CA60();                     // 0x42CA60
void GameApp_PostLoad_0x480E20();                     // 0x480E20
void GameApp_PostLoad_0x4869A0();                     // 0x4869A0

void* GameApp_New0x28();                              // operator new(0x28)
void  GameApp_Construct0x28(void* theObject);        // 0x480D20
void* GameApp_New0x48();                              // operator new(0x48)
void  GameApp_Construct0x48(void* theObject);        // 0x47FE10
void  GameApp_AddDesignImage(void* theObject, const char* thePath); // 0x40E3F0, second argument 0

// The two objects LoadingThreadProc builds and parks in globals.
extern void* unk_0x62B828;   // DAT_0062b828, the 0x28-byte object
extern void* unk_0x62F238;   // DAT_0062f238, the 0x48-byte object

// SexyAppBase::LoadResourceManifest(const std::string&) 0x516BF0.  The fork
// takes the manifest file name (RET 0x1C = a std::string by value, `this` in
// ESI) and calls ResourceManager::ParseResourcesFile (0x4F8710).  The 1.33
// header in src/framework declares the no-argument form, so the fork overload
// cannot be declared as a member yet.
// TODO: add the fork's overload to the framework copy when it is reconstructed.
void SexyAppBase_LoadResourceManifest(Sexy::SexyAppBase* theApp,
                                     const std::string& theManifestFile);

// The MSVC 2005 CRT invalid-parameter handler 0x5C393C.  Called by the
// GameApp constructor and Init for out-of-range iterator checks; in a default
// release build it does not return.
void InvalidParameter();

// ResourceManager vtable slot 15, called at 0x47FA30 with a const std::string&
// and tested as a bool.  The 1.33 header's slot 15 is GetImageThrow; the
// group-loading bool is `LoadResources` (slot 14 in declaration order), so this
// build's table is off by one against the header, or the header order differs.
// TODO(NOTES Q14): pin the name of ResourceManager slot 15.
bool ResourceManager_Slot15(Sexy::ResourceManager* theRes, const std::string& theGroup);

//===========================================================================
// Sexy::CFade (Phase 6) -- placeholder.
//
// Binary facts: sizeof 0x98 (operator new(0x98) @0x47f967), vtable 0x603b74
// with 70 slots, RTTI `.?AVCFade@Sexy@@` (ev_4da91916).
//
// The base chain was read from the RTTI structures in Phase 4d:
//   COL 0x6172EC  ->  pTypeDescriptor 0x629B88 (".?AVCFade@Sexy@@")
//                      pClassHierarchyDescriptor 0x617300
//   CHD 0x617300  ->  numBaseClasses = 3, pBaseClassArray 0x617310
//   BCD[0] 0x617320  pTD 0x629B88  numContainedBases 2  mdisp 0   (CFade itself)
//   BCD[1] 0x615F84  pTD 0x629510  numContainedBases 1  mdisp 0   (Sexy::Widget)
//   BCD[2] 0x615FBC  pTD 0x6294B0  numContainedBases 0  mdisp 0   (Sexy::WidgetContainer)
//   => CFade : public Sexy::Widget, Sexy::Widget : public Sexy::WidgetContainer
//   (evidence ev_e5798358, ev_a2ae30a2, ev_b8d4e357, ev_b3ac7376, ev_2f28e283)
//
// GameApp::Init passes the CFade to WidgetManager vtable slot 3, which is
// WidgetContainer::AddWidget(Widget*) (sexy133 WidgetContainer.h:52) -- so the
// cast in GameApp::Init is a cast to Sexy::Widget*, the DIRECT base.
//
// This placeholder deliberately declares NO virtuals and does NOT derive from
// Sexy::Widget: the real 70-slot table and Sexy::Widget's own layout in this
// build are not pinned, and faking them would claim behaviour that was not
// observed.  The two virtual calls therefore go through free-function stubs
// and the AddWidget call casts explicitly.
//===========================================================================
namespace Sexy
{

struct CFade
{
	CFade();                                   // 0x520E20
	BYTE unk_0x00[0x88];                       // placeholder prefix
	DWORD mFadeX;                              // +0x88  0
	DWORD mFadeY;                              // +0x8C  -1
	DWORD mFadeMode;                           // +0x90  1 when 3D is off, else 0
};                                            // sizeof == 0x98

void CFade_Slot40(CFade* theFade, int theW, int theH, int theX, int theY); // vtable slot 40
void CFade_FadeTo(CFade* theFade, bool theFlag);                             // 0x47FF60 (ECX = this)

} // namespace Sexy

//===========================================================================
// sXxx toolkit (Phase 5).
//
// sObject, sMain and the module stubs (sMenu, sDialog, sText, sSprite,
// sObjectBar, sObjButton, sObjCheckbox, sUnkn, sListBox, sEditBox and the
// namespace-Sexy sprite variants) are DEFINED in ResourceLoader.h, because the
// loader needs their sizes and their base class.
//
// Namespaces are read from the RTTI type descriptors, never assumed:
//   `.?AUsObject@@`, `.?AUsMain@@`, `.?AUsSprite@@`, `.?AUsText@@`,
//   `.?AUsMenu@@`, `.?AUsDialog@@`, `.?AUsObjButton@@`, ...  -> GLOBAL namespace,
//   and `.?AU` = the struct/union mangling (evidence ev_331ee30f, ev_bc7a2700,
//   ev_794311c8, ev_f5861c7c).
//   `.?AUsSpriteLeaf@Sexy@@`, `.?AUcEmitterInterface@Sexy@@`, ... -> namespace Sexy.
//
// The remaining toolkit classes (sListener, sButton) are not referenced by the
// Phase 4 code and are not declared here yet.
//===========================================================================

#endif // ALEXGORDON_STUBS_H