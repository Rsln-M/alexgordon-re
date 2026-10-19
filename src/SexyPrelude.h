//---------------------------------------------------------------------------
// SexyPrelude.h
//
// Minimal declarations of the *framework* types used by the reconstructed
// game code. The real definitions live in the framework tree and must be
// linked in; see ./sexy133 (commit b2daf5a, the 1.33 baseline that the
// binary's framework matches -- see recon/phase2_evidence.md).
//
// This header exists only so that the Phase 4 reconstruction is
// self-consistent and can be read/compiled on its own. It is NOT a
// reconstruction of the framework.
//
// Original addresses: none (header only; every member comes from
// sexy133/source/SexyAppFramework/*.h).
//---------------------------------------------------------------------------
#ifndef SEXY_PRELUDE_H
#define SEXY_PRELUDE_H

#include <string>
#include <vector>
#include <windows.h>
#include <windowsx.h>

class MemoryImage;
class DDImage;
class Widget;
class WidgetManager;
class ResourceManager;
class Dialog;
class ButtonWidget;
class MusicInterface;
class SoundManager;
class Font;
class ImageFont;

class SexyAppBase;
class ButtonListener;
class DialogListener;

//---------------------------------------------------------------------------
// std::string as laid out by MSVC 2005 (VC8) in this binary.
//
// The out-of-line assign helpers 0x403ad0 / 0x403990 (ev_b5bcf321) show:
//   +0x00  4 unused bytes
//   +0x04  _Bx   (char _Buf[16] / char* _Ptr / size_type _Alloc)
//   +0x14  _Size
//   +0x18  _Res  (15 == SSO)
// sizeof == 0x1C.
//
// This is layout information only; the class itself is the framework's.
//---------------------------------------------------------------------------
// NOTE: the real std::string is used. The offsets above are recorded here so
// the offset arithmetic in the reconstructed code can be audited.

//---------------------------------------------------------------------------
// Container layout used by the resource loader.
//
// 0x48e0f0 / 0x48dfe0 (ev_54542bef, ev_ad72d2fe) address a std::vector through a
// pointer whose _Myfirst is at +4, _Mylast at +8 and _Myend at +0xC. Confirmed
// three times: GameApp+0x684 (vector<sMain*>), sObject+0x20 and sObject+0x30.
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Sexy::SexyAppBase -- only the fields the Phase 4 code touches.
// Offsets are verified against the binary (recon/phase4_evidence.md 2.5).
//
// Virtual layout (Phase 4b, recon/phase4b_corrections.md):
//   primary vtable   97 slots = 7 inherited ButtonListener slots (0..6)
//                              + 90 own slots (7..96)
//   secondary vtable  2 slots = DialogButtonPress / DialogButtonDepress,
//                     which override DialogListener and therefore live in the
//                     DialogListener sub-vtable (subobject at +4), NOT in the
//                     primary table. sexy133 declares 92 virtuals = 90 + these 2.
//   Slots 79/80 = ModalOpen / ModalClose; 81/82 = GotFocus / LostFocus;
//   86 = CloseRequestAsync (all empty).
// The reduced declaration list below is only a compile-time stand-in for the
// framework's own header; it is not intended to reproduce the 97/2 slot split.
//---------------------------------------------------------------------------
namespace Sexy
{

class SexyAppBase : public ButtonListener, public DialogListener
{
public:
	// --- real member order from sexy133/source/SexyAppFramework/SexyAppBase.h ---
	// +0x08 ulong         mRandSeed
	// +0x0C std::string   mCompanyName
	// +0x28 std::string   mFullCompanyName
	// +0x44 std::string   mProdName          <-- GameApp ctor writes sMain+0x68 here
	// +0x60 SexyString    mTitle
	// +0x7C std::string   mRegKey
	// +0x98 std::string   mChangeDirTo
	// +0xB4 int           mRelaxUpdateBacklogCount
	// +0xB8 int           mPreferredX
	// +0xBC int           mPreferredY
	// +0xC0 int           mWidth             <-- GameApp ctor writes sMain+0x60 here
	// +0xC4 int           mHeight            <-- GameApp ctor writes sMain+0x64 here
	// +0xC8 int           mFullscreenBits
	// +0xD0 double        mMusicVolume
	// +0xD8 double        mSfxVolume
	// +0xE0 double        mDemoMusicVolume
	// +0xE8 double        mDemoSfxVolume
	// +0xF0 bool          mNoSoundNeeded     <-- CreateMusicInterface 0x517c20
	// +0xF1 bool          mWantFMod          <-- CreateMusicInterface 0x517c20
	// ...
	// +0x320 WidgetManager* mWidgetManager   <-- GameApp::Init 0x47f9cd
	// +0x484 int           mUpdateCount
	// +0x4D1 bool          mIsDisabled        <-- AppCanRestore 0x50abc0
	// +0x4FD bool          mLoadingThreadCompleted

	SexyAppBase();
	virtual ~SexyAppBase();

	virtual void Init();
	virtual void Start();
	virtual void UpdateFrames();
	virtual bool Process(bool allowSleep = true);

	virtual MusicInterface* CreateMusicInterface(HWND theHWnd);

	virtual void LoadingThreadProc();
	virtual void LoadingThreadCompleted();

	virtual void SwitchScreenMode(bool wantWindowed, bool is3d, bool force = false);

	virtual void SetMasterVolume(double theVolume);
	virtual void SetMusicVolume(double theVolume);
	virtual void SetSfxVolume(double theVolume);

	// Non-virtual framework helpers that the reconstruction calls.
	void StartLoadingThread();
	void LoadResourceManifest(const std::string& theManifestFile); // 0x516bf0 (forked)
	void ShowResourceError(bool doExit = false);                  // 0x516c60
};

// The framework global, DAT_0062f2f0 (recon/phase4_evidence.md 2.3).
extern SexyAppBase* gSexyAppBase;

} // namespace Sexy

//---------------------------------------------------------------------------
// Operator new -- MSVC 2005 debug/new overload used throughout the game.
//---------------------------------------------------------------------------
void* __cdecl operator new(unsigned int theSize);

//---------------------------------------------------------------------------
// Out-of-line std::basic_string::assign helpers actually present in the binary.
// 0x403ad0 = assign(const char* s, size_type n)
// 0x403990 = assign(size_type pos1, size_type n, const basic_string& str)
// They are listed here so the reconstruction can call them by their real
// behaviour; they are provided by the framework's CRT/std library.
//---------------------------------------------------------------------------
// (declared through <string> in normal builds; no extra declaration needed)

#endif // SEXY_PRELUDE_H