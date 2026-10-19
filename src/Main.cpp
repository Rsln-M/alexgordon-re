//---------------------------------------------------------------------------
// Main.cpp
//
// Process entry: the CRT startup is out of scope (project instruction), so this
// file starts at WinMain.
//
// Address chain (see recon/phase4_evidence.md §1):
//   0x5c4f92  entry  -> __security_init_cookie(); __tmainCRTStartup()
//   0x5c4db2  __tmainCRTStartup -> WinMain(0x400000, 0, lpCmdLine, nShowCmd)
//   0x481460  WinMain
//---------------------------------------------------------------------------
#include "SexyPrelude.h"
#include "GameApp.h"
#include "ResourceLoader.h"
#include "stubs.h"
#include <stdlib.h>

//---------------------------------------------------------------------------
// Globals
//---------------------------------------------------------------------------
HINSTANCE              gHInstance        = 0;   // DAT_0062e8ec
HINSTANCE              gFrameworkHInstance = 0; // DAT_0062b984
HCURSOR                gDefaultCursor    = 0;   // DAT_0062b980
Sexy::GameApp*         gGameApp          = 0;   // DAT_0062f234

//---------------------------------------------------------------------------
// WinMain
//---------------------------------------------------------------------------

// Original: 0x481460  Confidence: high  Verified: yes
//
//   body 0x481460..0x4814cc (109 bytes), `RET 0x10` -> four arguments.
//   EV: ev_a8b35728 (pseudocode), ev_1f8af6aa (instructions)
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
				   LPSTR lpCmdLine, int nShowCmd)
{
	// hInstance is stored twice: once by the game (0x62e8ec) and once by the
	// framework (0x62b984).
	gHInstance = hInstance;
	gFrameworkHInstance = hInstance;

	// IDC_ARROW (0x7f00) is cached once at start-up.
	gDefaultCursor = LoadCursor(NULL, IDC_ARROW);

	Sexy::GameApp* theApp = new Sexy::GameApp();   // operator new(0x698)
	gGameApp = theApp;

	// The original calls three virtuals on the fresh object:
	//   vtable slot 49 with no argument     -> GameApp::Init
	//   vtable slot 48 with no argument     -> SexyAppBase::Start
	//   vtable slot 17 with the integer 1   -> unknown (see evidence §5)
	theApp->Init();
	theApp->Start();
	SexyAppBase_CallSlot17(theApp, 1);

	return 0;
}