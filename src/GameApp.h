//---------------------------------------------------------------------------
// GameApp.h
//
// Sexy::GameApp -- the SexyAppBase subclass for Alex Gordon.
//
// Vtable: 0x600144, 97 primary slots (7 ButtonListener + 90 SexyAppBase) plus
// a 2-slot DialogListener sub-vtable at 0x6002cc. Exactly six SexyAppBase
// virtuals are overridden: slots 16, 17, 22, 49, 81 and 82.
//
// sizeof(GameApp) == 0x698 (the operator new immediate at 0x48147c).
//---------------------------------------------------------------------------
#ifndef ALEXGORDON_GAMEAPP_H
#define ALEXGORDON_GAMEAPP_H

#include "SexyPrelude.h"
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
	// Member layout (verified offsets; see recon/phase4_evidence.md 2.5).
	// SexyAppBase occupies +0x000 .. +0x4FF; the fields below are GameApp's.
	//-----------------------------------------------------------------------

	//   +0x398  std::string  mVersionString     <- sMain+0x84 (_strVersion)
	//   +0x508  DWORD        unk_0x508          frame counter in LoadingThreadProc
	//   +0x5A8  BYTE         unk_0x5A8          set to 0 by the constructor
	//   +0x5C3  BYTE         unk_0x5C3          set to 1 by the constructor
	//   +0x62C  void*        mResourceManager  ResourceManager* (vtable slot 15 used)
	//   +0x638  CFade*       mCFade
	//   +0x678  void*        unk_0x678          object whose virtual 72 the focus
	//                                            handlers call (0/1)
	//   +0x680  void*        unk_0x680
	//   +0x684  DWORD        unk_0x684
	//   +0x688  ResVector<sMain> mMainModules   (first +0x688, last +0x68c, end +0x690)
	//   sizeof == 0x698
	//
	// NOTE: the offsets cannot be spelled as ordinary C++ members without
	// fixing the SexyAppBase layout, so the reconstruction keeps them as a
	// documented byte blob. See GameApp.cpp for the accessor helpers.

	// Members that are safely expressible:
	ResVector<sMain> mMainModules;    // placed at +0x684 by the layout above

	// Raw accessors used by the reconstructed bodies.
	DWORD*       Member_0x398()       { return (DWORD*)       ((char*) this + 0x398); }
	DWORD*       Member_0x508()       { return (DWORD*)       ((char*) this + 0x508); }
	BYTE*        Member_0x5A8()       { return (BYTE*)        ((char*) this + 0x5A8); }
	BYTE*        Member_0x5C3()       { return (BYTE*)        ((char*) this + 0x5C3); }
	BYTE*        Member_0x4FD()       { return (BYTE*)        ((char*) this + 0x4FD); }
	ResourceManager** Member_0x62C()  { return (ResourceManager**) ((char*) this + 0x62C); }
	CFade**      Member_0x638()       { return (CFade**)      ((char*) this + 0x638); }
	void**       Member_0x678()       { return (void**)       ((char*) this + 0x678); }
	void**       Member_0x680()       { return (void**)       ((char*) this + 0x680); }

};

// Globals written by GameApp.
extern unsigned char gFullScreen;   // DAT_006273a6
extern unsigned char gMusicOn;      // DAT_006273a7
extern unsigned char gSfxOn;        // DAT_006273ad

} // namespace Sexy

#endif // ALEXGORDON_GAMEAPP_H