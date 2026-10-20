//---------------------------------------------------------------------------
// GameApp.h
//
// Sexy::GameApp -- the SexyAppBase subclass for Alex Gordon.
//
// Namespace: `Sexy::GameApp` (RTTI `.?AVGameApp@Sexy@@`, ev_6fd7d8df) -- the
// Widget-derived game classes (GameApp, CFade, CBaseMenu, CBaseDialog, the
// CDialog* family) live inside namespace Sexy, while the sXxx toolkit and the
// cXxx map classes live in the GLOBAL namespace (see stubs.h / F-057).
//
// Vtable 0x600144: 97 primary slots + a 2-slot DialogListener sub-vtable at
// 0x6002CC.  Exactly six SexyAppBase virtuals are overridden:
//   slot 16 LoadingThreadCompleted  0x47fe60
//   slot 17 ~GameApp (scalar deleting destructor)  0x47f4e0
//   slot 22 LoadingThreadProc       0x47fb00
//   slot 49 Init                   0x47f7d0
//   slot 81 GotFocus               0x47fea0
//   slot 82 LostFocus              0x47fed0
//
// sizeof(GameApp) == 0x698 (operator new(0x698) at 0x48147c, ev_614bbff1).
//---------------------------------------------------------------------------
#ifndef ALEXGORDON_GAMEAPP_H
#define ALEXGORDON_GAMEAPP_H

#include "stubs.h"
#include "ResourceLoader.h"

namespace Sexy
{

class GameApp : public SexyAppBase
{
public:
	GameApp();                                    // 0x47f2f0
	virtual ~GameApp();                           // vtable slot 17, 0x47f4e0

	virtual void Init();                          // vtable slot 49, 0x47f7d0
	virtual void LoadingThreadProc();             // vtable slot 22, 0x47fb00
	virtual void LoadingThreadCompleted();        // vtable slot 16, 0x47fe60
	virtual void GotFocus();                      // vtable slot 81, 0x47fea0
	virtual void LostFocus();                     // vtable slot 82, 0x47fed0

	//-----------------------------------------------------------------------
	// Members
	//
	// `SexyAppBase` in THIS BUILD is the 1.33 header's layout with FOUR EXTRA
	// BYTES inserted at +0x564 (NOTES F-058, recon/sexyappbase_layout.md):
	// every member from `mDemoLength` onwards is shifted by +4, so
	//     mDemoLength          +0x564 -> +0x568
	//     mSyncRefreshRate     +0x5A8 -> +0x5AC
	//     mScreenBounds        +0x5D0 -> +0x5D4
	//     mStringProperties    +0x5EC -> +0x5F0
	//     mResourceManager    +0x628 -> +0x62C
	// and `sizeof(SexyAppBase) == 0x638` in both.  The members below +0x564
	// are unaffected, so the SexyAppBase sub-object of GameApp now has exactly
	// the same offsets as the framework header -- GameApp's own members start
	// at +0x638.
	//
	// Everything GameApp touches below +0x638 belongs to SexyAppBase, not to
	// GameApp, and is reached through the base class directly:
	//   +0x398  std::string  the version string (initialised by SexyAppBase's
	//                       own constructor at 0x50902b; GameApp overwrites it
	//                       with sMain::mStrVersion).  Name: mProductVersion.
	//   +0x341  bool         mShutdown -- tested by LoadingThreadProc.
	//   +0x4FD  bool         mLoadingFailed -- set to 1 by Init() on failure.
	//   +0x508  int          mCompletedLoadingThreadTasks -- the loading counter.
	//   +0x62C  ResourceManager*  SexyAppBase::mResourceManager.
	//-----------------------------------------------------------------------

	// The SexyAppBase subobject is exactly 0x638 bytes long, so GameApp's own
	// members start immediately after it.
	CFade*               mCFade;          // +0x638  new CFade(0x98) in Init
	BYTE                 unk_63C[0x3C];   // +0x63C .. +0x677  zeroed by memset
	void*                unk_0x678;       // +0x678  GotFocus/LostFocus target
	BYTE                 unk_67C[4];      // +0x67C .. +0x67F  zeroed by memset
	void*                unk_0x680;       // +0x680  zeroed by the ctor; the
	                                           //          loading bar in
	                                           //          LoadingThreadProc
	std::vector<sMain*>  mMainModules;    // +0x684  the "Arcade" module list
	DWORD                unk_0x694;       // +0x694  [unknown]; only present so
	                                           //          that sizeof == 0x698
};

//===========================================================================
// Compile-time layout checks (VS2005 has no static_assert, so a negative array
// bound is used instead -- it is an error in every compiler).
//===========================================================================
typedef char GameApp_SizeIs_0x698   [sizeof(GameApp) == 0x698 ? 1 : -1];
typedef char GameApp_CFadeAt_0x638  [offsetof(GameApp, mCFade)   == 0x638 ? 1 : -1];
typedef char GameApp_Unk63CAt_0x63C [offsetof(GameApp, unk_63C)   == 0x63C ? 1 : -1];
typedef char GameApp_Unk678At_0x678 [offsetof(GameApp, unk_0x678) == 0x678 ? 1 : -1];
typedef char GameApp_Unk67CAt_0x67C [offsetof(GameApp, unk_67C)   == 0x67C ? 1 : -1];
typedef char GameApp_Unk680At_0x680 [offsetof(GameApp, unk_0x680) == 0x680 ? 1 : -1];
typedef char GameApp_MainsAt_0x684  [offsetof(GameApp, mMainModules) == 0x684 ? 1 : -1];
typedef char GameApp_Unk694At_0x694 [offsetof(GameApp, unk_0x694) == 0x694 ? 1 : -1];

//---------------------------------------------------------------------------
// The SexyAppBase members GameApp touches must really live in the base
// sub-object (i.e. they are NOT GameApp members).  If the framework header
// ever grew past them the reconstruction would be wrong and this stops
// compiling.
//---------------------------------------------------------------------------
typedef char ProductVersion_IsInherited[(0x398 < sizeof(SexyAppBase)) ? 1 : -1];
typedef char Shutdown_IsInherited       [(0x341 < sizeof(SexyAppBase)) ? 1 : -1];
typedef char LoadingFailed_IsInherited  [(0x4FD < sizeof(SexyAppBase)) ? 1 : -1];
typedef char CompletedTasks_IsInherited [(0x508 < sizeof(SexyAppBase)) ? 1 : -1];
typedef char ResManager_IsInherited     [(0x62C < sizeof(SexyAppBase)) ? 1 : -1];

//---------------------------------------------------------------------------
// The two string builders of the GameApp constructor (reconstructed in
// GameApp.cpp).  Neither is a setter: each builds a temporary and
// copy-assigns it to the caller's object.
//   0x480850: out = base + suffix   (out in ESI, suffix in EDI, base at [ESP+4])
//   0x480900: out = in + addend     (out in EDI, in at [ESP+4], addend at [ESP+8])
//---------------------------------------------------------------------------
void ConcatWithSuffix(std::string& theOut, const char* theSuffix, const std::string& theBase);
void AppendString(std::string& theOut, const std::string& theIn, const std::string& theAdd);

} // namespace Sexy

#endif // ALEXGORDON_GAMEAPP_H