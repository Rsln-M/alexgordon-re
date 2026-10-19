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
	// The SexyAppBase subobject of THIS BUILD is not byte-identical to the
	// 1.33 header (NOTES F-058): the binary's SexyAppBase constructor
	// (0x508f10) allocates SexyAppBase::mResourceManager and stores it at
	// +0x62C, while a header walk of the 1.33 tree puts that member at
	// +0x600 (tools/sexyappbase_offsets.py; the walk reproduces every offset
	// exactly up to mWidgetManager at +0x320 and then drifts).  So
	// sizeof(SexyAppBase) is only bracketed, 0x630 <= sizeof <= 0x638, and the
	// members below start at +0x638.
	//
	// Everything GameApp touches below +0x638 belongs to SexyAppBase, not to
	// GameApp, and is reached through the accessors at the bottom of the
	// class:
	//   +0x398  std::string  the version string (initialised by SexyAppBase's
	//                       own constructor at 0x50902b; GameApp overwrites it
	//                       with sMain::mStrVersion).  Name unknown.
	//   +0x4FD  BYTE         set to 1 by Init() when loading fails.
	//   +0x508  DWORD        frame counter in LoadingThreadProc.
	//   +0x5A8  BYTE         zeroed by the GameApp constructor.
	//   +0x5C3  BYTE         set to 1 by the GameApp constructor.
	//   +0x62C  ResourceManager*  SexyAppBase::mResourceManager.
	//-----------------------------------------------------------------------

	// Gap between the end of the SexyAppBase subobject and +0x638.  Its size is
	// 0 when the framework header happens to match the binary and 8 at most.
	BYTE unk_SexyAppBaseTail[0x638 - sizeof(SexyAppBase)];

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
// Accessors for the offsets that belong to the SexyAppBase subobject.  They
// are only valid while that subobject really is the binary's (F-058).
//---------------------------------------------------------------------------
std::string& VersionStringOf(SexyAppBase* theApp);   // +0x398
BYTE&        Unk_0x4FD(SexyAppBase* theApp);         // +0x4FD
DWORD&       Unk_0x508(SexyAppBase* theApp);         // +0x508
BYTE&        Unk_0x5A8(SexyAppBase* theApp);         // +0x5A8
BYTE&        Unk_0x5C3(SexyAppBase* theApp);         // +0x5C3
ResourceManager* ResourceManagerOf(SexyAppBase* theApp); // +0x62C

// The same offsets must lie inside the base subobject, i.e. they are NOT
// GameApp members.  If the framework header ever grew past them the
// reconstruction would be wrong and this stops compiling.
typedef char VersionString_IsInherited[(0x398 < sizeof(SexyAppBase)) ? 1 : -1];
typedef char Unk_0x4FD_IsInherited  [(0x4FD < sizeof(SexyAppBase)) ? 1 : -1];
typedef char Unk_0x508_IsInherited  [(0x508 < sizeof(SexyAppBase)) ? 1 : -1];
typedef char Unk_0x5A8_IsInherited  [(0x5A8 < sizeof(SexyAppBase)) ? 1 : -1];
typedef char Unk_0x5C3_IsInherited  [(0x5C3 < sizeof(SexyAppBase)) ? 1 : -1];
typedef char ResManager_IsInherited [(0x62C < sizeof(SexyAppBase)) ? 1 : -1];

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