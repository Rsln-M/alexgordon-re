//---------------------------------------------------------------------------
// GameStubs.cpp
//
// Definitions for the game globals that no reconstructed translation unit owns
// yet.  They live in the binary's .bss (all of them are read before anything
// but Init writes them), so zero initialisation is what the image supplies.
//
// NOTE: the FUNCTIONS declared in stubs.h have no definitions yet -- their
// bodies are Phase 5/6/9 work.  The tree therefore does not link yet; see
// NOTES.md §10 (no compiler on this machine, and the reconstruction is
// partial by design).
//---------------------------------------------------------------------------
#include "stubs.h"

// Written by 0x483470 (the first statement of GameAppCheckResources).
unsigned char unk_0x62F223 = 0;

// The global profile list read by 0x494E10 ("profile.dat"): begin iterator and
// the pointer to the current record.  GameApp::Init reads the record at
// [0x62F8C0] + 0x1C / 0x1D / 0x20 / 0x24 (F-037: 0x6E0-byte records).
void*          unk_0x62F8BC = 0;
unsigned char* unk_0x62F8C0 = 0;