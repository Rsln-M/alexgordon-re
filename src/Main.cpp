//---------------------------------------------------------------------------
// Main.cpp
//
// Process entry.  The CRT startup is out of scope (project instruction: do not
// reverse engineer library code), so this file starts at WinMain.
//
// Address chain (NOTES F-044, evidence ev_9f6c7573 / ev_a8b35728 / ev_1f8af6aa):
//   0x5c4f92  entry          -> __security_init_cookie(); __tmainCRTStartup()
//   0x5c4db2  __tmainCRTStartup -> WinMain(0x400000, 0, lpCmdLine, nShowCmd)
//   0x481460  WinMain        (109 bytes, RET 0x10 => four arguments)
//---------------------------------------------------------------------------
#include "framework/SexyAppFramework/SexyAppBase.h"
#include "GameApp.h"
#include "stubs.h"

#include <stdlib.h>

//---------------------------------------------------------------------------
// Globals (see stubs.h -- names are addresses; the comments are what the code
// does with them)
//---------------------------------------------------------------------------
HINSTANCE       unk_0x62E8EC = 0;   // hInstance, stored by the game
HINSTANCE       unk_0x62B984 = 0;   // hInstance, stored by the framework
HCURSOR         unk_0x62B980 = 0;   // LoadCursor(NULL, IDC_ARROW)
Sexy::GameApp*  unk_0x62F234 = 0;   // the app object; deleted below

//---------------------------------------------------------------------------
// WinMain
//---------------------------------------------------------------------------

// Original: 0x481460  Confidence: high  Verified: no
//
//   0x481467  [0x62E8EC] = hInstance
//   0x481473  [0x62B984] = hInstance
//   0x481480  [0x62B980] = LoadCursor(NULL, IDC_ARROW)
//   0x48148e  theApp = new Sexy::GameApp   (operator new(0x698))
//   0x4814a3  [0x62F234] = theApp
//   0x4814ac  theApp->Init()          (vtable slot 49)
//   0x4814b3  theApp->Start()         (vtable slot 48)
//   0x4814c1  PUSH 1; theApp->vtable[17](1)   -> the SCALAR DELETING DESTRUCTOR
//   0x4814cc  return 0
//
// Phase 4b resolved the last call (NOTES Q11): the pushed flag is the deleting
// destructor's "delete the memory" bit, so the last three instructions are
// `delete theApp;`.
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
				   LPSTR lpCmdLine, int nShowCmd)
{
	// hInstance is stored twice: once by the game (0x62E8EC) and once by the
	// framework (0x62B984).
	unk_0x62E8EC = hInstance;
	unk_0x62B984 = hInstance;

	// IDC_ARROW (0x7F00) is cached once at start-up.
	unk_0x62B980 = LoadCursor(NULL, IDC_ARROW);

	Sexy::GameApp* theApp = new Sexy::GameApp();   // operator new(0x698)
	unk_0x62F234 = theApp;

	theApp->Init();      // vtable slot 49
	theApp->Start();     // vtable slot 48

	delete theApp;       // vtable slot 17, scalar deleting destructor

	return 0;
}