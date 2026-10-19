//---------------------------------------------------------------------------
// ResourceLoader.cpp
//
// Resources.dtm reader.  Full evidence trail: recon/phase4_evidence.md and
// NOTES.md F-053/F-055/F-056 (offsets), F-057 (namespaces), F-058 (base-class
// layout).  Phase 4c re-read every function below; the addresses in the
// comments are the ones this file is reconstructed from.
//---------------------------------------------------------------------------
#include "ResourceLoader.h"

#include <stdlib.h>
#include <string.h>

//===========================================================================
// Globals (see stubs.h -- named after their addresses; no name was recovered)
//===========================================================================
void* unk_0x62F240 = 0;    // DAT_0062f240, the parsed 36-byte header
void* unk_0x62F23C = 0;    // DAT_0062f23c, the block-A index array

static const char* const kDtmPath = "data\\resources.dtm";   // 0x60130c

//===========================================================================
// sObject
//===========================================================================

// Original: 0x48fd70  Confidence: high  Verified: no
//
// The original writes, in this order:
//   [this+0x00]  = 0x601494                     (vptr)
//   [this+0x1c]  = 15, [this+0x18] = 0, byte [this+0x08] = 0
//                                               (mName: _Res/_Size/_Buf[0])
//   [this+0x24..0x2c] = 0                       (mChildren: _Myfirst/_Mylast/_Myend)
//   [this+0x34..0x3c] = 0                       (mProperties: the same three)
// It never writes +0x30 (the vector's head word), +0x40..+0x5C.
// Evidence: ev_502a8be3.
sObject::sObject()
{
	// The std::string / std::vector member constructors produce exactly the
	// pattern above, so there is nothing left to do here.
}

// Original: 0x48fc00  Confidence: high  Verified: no
// The only sObject body Phase 4c disassembled: slot 0 returns [this+0x58].
DWORD sObject::Getunk_0x58()
{
	return mUnk_58;
}

// Original: 0x48fc40  Confidence: high  Verified: no
// Slot 13: `mov al,[esp+4]; mov [ecx+0x54],al; ret 4` (ev_4b14846e).
void sObject::Setunk_0x54(BYTE theValue)
{
	mUnk_54 = theValue;
}

// Original: 0x50b9c0 (shared empty stub)  Confidence: high  Verified: no
void sObject::PostLoad()
{
}

//--- slots whose bodies were NOT disassembled ------------------------------
// The original's bodies are unknown; the empty bodies below are placeholders
// and must not be read as "the original does nothing" (Phase 5 will resolve
// slots 1, 3, 7, 8, 9, 14, 15).
void sObject::unk_Slot01() {}
void sObject::unk_Slot03() {}
void sObject::unk_Slot07() {}
void sObject::unk_Slot08() {}
void sObject::unk_Slot09() {}
void sObject::unk_Slot14() {}
void sObject::unk_Slot15() {}

//--- slots that are the shared empty stubs 0x521650 / 0x5215c0 --------------
void sObject::unk_Slot04() {}
void sObject::unk_Slot05() {}
void sObject::unk_Slot06() {}
void sObject::unk_Slot10() {}
void sObject::unk_Slot11() {}
void sObject::unk_Slot12() {}
void sObject::unk_Slot16() {}

// Original: inlined std::string::assign at 0x48d5d0  Confidence: high  Verified: no
// `lea ecx,[edi+0x4]; push strlen; push name; call 0x403ad0` -- i.e. the name is
// assigned straight into mName at +0x04 (ev_fadca85b).
void sObject::SetName(const char* theName, size_t theLen)
{
	mName.assign(theName, theLen);
}

//---------------------------------------------------------------------------
// 0x48b4a0 -- property -> field dispatcher.
//
// Structure (ev_c588db39 / ev_13395bd3):
//   [vtable+0x34] (slot 13) called with the literal 1, before anything else;
//   switch on mType (this+0x40);
//   for mType == 0 (MAIN) iterate this->mProperties (first +0x34, last +0x38,
//   stride 0x38) and compare each key.
//
// Only the MAIN branch is reconstructed.  The other six branches (MENU, DLG,
// SPRITE, TEXT, BTN, UNKN) are Phase 5 work and are NOT guessed here.
//---------------------------------------------------------------------------
void sObject::ApplyProperties(sObject* theParent)
{
	// 0x48b4d9..0x48b4e6: `mov edx,[eax+0x34]; push 1; call edx`.
	Setunk_0x54(1);

	if (mType != RES_MODULE_MAIN)
	{
		// TODO(Phase 5): mType 1..6 branches -- see 0x48b4a0.
		return;
	}

	sMain* theMain = (sMain*) this;

	for (size_t i = 0; i < mProperties.size(); i++)
	{
		const ResProperty& theProp = mProperties[i];

		// The original tests the key's length first and then compares the text
		// (0x4283b0 == std::string::compare); operator== does exactly that.
		if (theProp.mKey == "_strNameGame")
			theMain->mStrNameGame = theProp.mValue;
		else if (theProp.mKey == "_strVersion")
			theMain->mStrVersion = theProp.mValue;
		else if (theProp.mKey == "_strCompany")
			theMain->mStrCompany = theProp.mValue;
		else if (theProp.mKey == "_intXResolution")
			theMain->mXResolution = (int) atol(theProp.mValue.c_str());
		else if (theProp.mKey == "_intYResolution")
			theMain->mYResolution = (int) atol(theProp.mValue.c_str());
	}
}

//===========================================================================
// sMain
//===========================================================================

// Original: 0x48fb40  Confidence: high  Verified: no
// Calls sObject::sObject, installs the vtable 0x6014DC, empty-initialises the
// three strings (+0x68, +0x84, +0xA0) and zeroes the two ints (+0x60, +0x64).
// It never touches +0x54..+0x5F, so the pad stays uninitialised here exactly
// as in the original.  Evidence: ev_76fab00e.
sMain::sMain()
{
	// 0x48fbB4 / 0x48fbB7: the two ints are explicitly zeroed.  (In C++ an int
	// member is NOT initialised by the default member constructor, so this is
	// the whole of step 4 -- the three strings are covered by their own
	// constructors.)
	mXResolution = 0;
	mYResolution = 0;
}

//===========================================================================
// Loader
//===========================================================================

// Original: 0x48a5d0  Confidence: high  Verified: no
// Opens "data\resources.dtm" for reading, allocates a 36-byte header, reads
// it and chains the three block readers.  The GameApp constructor discards the
// result.
bool LoadResourcesDtm()
{
	FILE* f = 0;
	ResDtmHeader* theHeader = (ResDtmHeader*) malloc(0x24);
	unk_0x62F240 = theHeader;

	if (fopen_s(&f, kDtmPath, "rb") != 0 || f == 0)
		return false;

	if (theHeader == 0)
	{
		fclose(f);
		return false;
	}

	fseek(f, 0, SEEK_SET);
	fread(theHeader, 1, 0x24, f);

	if (ReadBlockA(f) && ReadBlockB() && ReadBlockC())
	{
		fclose(f);
		return true;
	}

	fclose(f);
	return false;
}

// Original: 0x48d670  Confidence: high  Verified: no
// Reads mBlockACount * 32 bytes into a fresh malloc block.
bool ReadBlockA(FILE* theFile)
{
	ResDtmHeader*  theHeader = (ResDtmHeader*) unk_0x62F240;
	ResIndexRecord* theBlock  = (ResIndexRecord*)
		malloc((size_t) theHeader->mBlockACount * 32);

	unk_0x62F23C = theBlock;

	if (theBlock == 0)
		return false;

	fseek(theFile, (long) theHeader->mBlockAOffset, SEEK_SET);
	return fread(theBlock, 1, (size_t) theHeader->mBlockACount * 32, theFile) != 0;
}

//---------------------------------------------------------------------------
// Blocks B and C.
//
// TODO(Phase 4c): 0x48a790 and 0x48d210 were never decompiled.  Phase 3 fixed
// their FILE layout (B: 170 image definitions x 5 properties, C: 290 CP1251
// strings x 2 properties) from tools/parse_dtm.py, but the code that reads
// them is unknown.  Returning true unconditionally is a placeholder, NOT the
// original behaviour -- anything that reads blocks B/C will see empty data.
//---------------------------------------------------------------------------
bool ReadBlockB()
{
	return true;
}

bool ReadBlockC()
{
	return true;
}

// Original: 0x48d3e0  Confidence: high  Verified: no
// Walks the record's property pairs (each {u16 keyLen, u16 valLen, key, value})
// starting at theRecord+0x24.  For every pair it zeroes a 0x800-byte scratch
// buffer with memset(0), copies the key in with memcpy, then assigns the
// buffer to a std::string using strlen (NOT keyLen); the same is done for the
// value; the pair is appended with 0x48dfe0.  Returns the number of property
// bytes consumed.  Evidence: ev_f28dcb3d.
size_t LoadProperties(sObject* theObject, const ResModuleRecord* theRecord)
{
	const char* theProps = (const char*) theRecord + 0x24;
	WORD        theCount = theRecord->mPropCount;

	char        scratch[0x800];
	size_t      used = 0;

	for (WORD i = 0; i < theCount; i++)
	{
		const WORD  theKeyLen   = *(const WORD*) (theProps + used);
		const char* theKey      = theProps + used + 4;
		const WORD  theValueLen = *(const WORD*) (theProps + used + 2);
		const char* theValue    = theProps + used + 4 + theKeyLen;

		ResProperty theProp;

		memset(scratch, 0, sizeof(scratch));
		memcpy(scratch, theKey, theKeyLen);
		theProp.mKey.assign(scratch, strlen(scratch));

		memset(scratch, 0, sizeof(scratch));
		memcpy(scratch, theValue, theValueLen);
		theProp.mValue.assign(scratch, strlen(scratch));

		PushProperty(theObject, theProp);

		used += 4 + (size_t) theKeyLen + (size_t) theValueLen;
	}

	return used;
}

// Original: 0x48dfe0  Confidence: high  Verified: no
// theObject->mProperties.push_back(theProp).  The original inlines the fast
// path (store + bump _Mylast) and calls 0x48e3e0 when the vector is full; the
// real std::vector reproduces both.
void PushProperty(sObject* theObject, const ResProperty& theProp)
{
	theObject->mProperties.push_back(theProp);
}

// Original: 0x48e0f0  Confidence: high  Verified: no
// theList->push_back(theObject).  The original counts elements with `sar edx,2`
// -- i.e. the vector stores POINTERS -- reads _Myfirst/_Mylast/_Myend at +4/+8/
// +0xC and calls 0x48e4a0 when full (ev_54542bef).
template <class T>
void PushChild(std::vector<T>* theList, sObject* theObject)
{
	theList->push_back(theObject);
}

// Original: 0x48d5a0  Confidence: high  Verified: no
//
// Order of operations, read from the instruction stream (ev_fadca85b):
//   1. theObject = CreateModuleObject(theRecord)                  0x48d5b0
//   2. theObject->SetName(theRecord->mName, strlen(...))           0x48d5d0
//   3. mType/mSubTypeId/mParent (+0x40/+0x44/+0x48), mRoot = theRootList (+0x50);
//      mUnk_4C (+0x4C) is written ONLY when mParent == NULL        0x48d5de
//   4. used = LoadProperties(theObject, theRecord)                 0x48d5fc
//   5. theObject->ApplyProperties(theObject)                       0x48b4a0
//   6. theObject->vtable[2]()  (PostLoad, the empty stub 0x50b9c0) 0x48d618
//   7. PushChild(theRootList, theObject)                           0x48e0f0
//   8. recurse over mChildCount children, accumulating the byte count
//
// NOTE: step 5 and step 6 are two DIFFERENT virtuals -- the dispatcher calls
// slot 13, BuildChild calls slot 2.  Phase 4's reconstruction called slot 2
// from both places, which ran PostLoad twice and skipped slot 13.
//---------------------------------------------------------------------------
size_t BuildChild(std::vector<sObject>* theRootList, sObject* theParent,
				  const ResModuleRecord* theRecord, const char* thePropsBase)
{
	sObject* theObject = CreateModuleObject(theRecord);

	theObject->SetName(theRecord->mName, strlen(theRecord->mName));

	theObject->mType      = theRecord->mType;       // +0x40
	theObject->mSubTypeId = theRecord->mSubTypeId;  // +0x44
	theObject->mParent    = theParent;              // +0x48
	if (theParent == 0)
		theObject->mUnk_4C = 0;                     // +0x4C, only when parentless
	theObject->mRoot      = theRootList;            // +0x50

	size_t used = LoadProperties(theObject, theRecord);

	theObject->ApplyProperties(theObject);
	theObject->PostLoad();                          // vtable slot 2

	PushChild(theRootList, theObject);

	for (WORD i = 0; i < theRecord->mChildCount; i++)
	{
		const ResModuleRecord* theChild =
			(const ResModuleRecord*) (thePropsBase + used + 0x24);
		used += 0x24 + BuildChild(theRootList, theObject, theChild,
								  thePropsBase + used);
	}

	return used;
}

// Original: 0x48d6d0  Confidence: high  Verified: no
//
// theRootList is a pointer to the CALLER's std::vector of object pointers --
// the GameApp constructor passes &this->mMainModules (this+0x684, ev_614bbff1),
// not an sObject.  Reading an sObject there would land on GameApp+0x6A4, which
// is past sizeof(GameApp) == 0x698's last member and past the end of the
// allocation in the worst case.  The created objects are appended to that
// vector; sObject::mChildren (+0x20) is never touched by this loader.
//
// Search: a hand-rolled strcmp against each index record's 24-byte name.
// On a hit the blob is read and either handled inline (type 0 / MAIN) or
// handed to BuildChild.  Evidence: ev_b5b30697.
template <class T>
bool LoadModuleByName(const std::string& theName, std::vector<T>* theRootList)
{
	ResDtmHeader*  theHeader = (ResDtmHeader*) unk_0x62F240;
	ResIndexRecord* theBlock = (ResIndexRecord*) unk_0x62F23C;

	if (theHeader == 0 || theHeader->mBlockACount == 0)
		return false;

	for (DWORD i = 0; i < theHeader->mBlockACount; i++)
	{
		if (strcmp(theBlock[i].mName, theName.c_str()) != 0)
			continue;

		FILE* f = 0;
		if (fopen_s(&f, kDtmPath, "rb") != 0 || f == 0)
			return false;

		char* theBlob = (char*) malloc(theBlock[i].mSize);
		if (theBlob == 0)
		{
			fclose(f);
			return false;
		}

		fseek(f, (long) theBlock[i].mOffset, SEEK_SET);

		if (fread(theBlob, 1, theBlock[i].mSize, f) != 0)
		{
			const ResModuleRecord* theRecord = (const ResModuleRecord*) theBlob;

			if (theRecord->mType == RES_MODULE_MAIN)
			{
				// 0x48d7fe: the root is special-cased -- always a fresh sMain,
				// parentless, appended straight to the caller's list.
				sMain* theMain = new sMain();
				theMain->mType    = 0;      // +0x40
				theMain->mParent  = 0;      // +0x48
				theMain->mUnk_4C  = 0;      // +0x4C
				LoadProperties(theMain, theRecord);
				theMain->ApplyProperties(theMain);   // EDX = the object itself
				PushChild(theRootList, theMain);
			}
			else
			{
				BuildChild(theRootList, 0, theRecord, theBlob + 0x24);
			}

			free(theBlob);
			fclose(f);
			return true;
		}

		free(theBlob);
		fclose(f);
		return false;
	}

	return false;
}

// The two instantiations the binary has: GameApp's std::vector<sMain*> list
// (0x47f390) and the loader's own std::vector<sObject*> list used by
// CBaseMenu/CBaseDialog (0x49f320 / 0x49e890 -- Phase 6).
template bool LoadModuleByName<sMain>  (const std::string&, std::vector<sMain>*);
template bool LoadModuleByName<sObject>(const std::string&, std::vector<sObject>*);

template void PushChild<sObject>(std::vector<sObject>*, sObject*);
template void PushChild<sMain>  (std::vector<sMain>*,   sObject*);

//---------------------------------------------------------------------------
// 0x4945f0 -- the (type, subType) -> class factory.
//
// All 23 rows were cross-checked against the map derived from the file by
// tools/parse_dtm.py; the two agree on every row, including every object size
// (F-055, ev_b37cb623).  The classes themselves are Phase 5, so each row
// allocates the recorded size and runs the real constructor through a function
// pointer instead of `new T()`.
//---------------------------------------------------------------------------
namespace
{
	template <class T>
	T* MakeModule(size_t theSize, void* (*theCtor)(void*))
	{
		T* theObject = (T*) operator new(theSize);
		if (theObject == 0)
			return 0;
		return (T*) theCtor(theObject);
	}
}

sObject* CreateModuleObject(const ResModuleRecord* theRecord)
{
	// Original: 0x4945f0  Confidence: high  Verified: no
	switch (theRecord->mType)
	{
	case RES_MODULE_MENU:                                             // 1
		return MakeModule<sMenu>(0x60,   (void* (*)(void*)) 0x48fd70);

	case RES_MODULE_DLG:                                              // 2
		return MakeModule<sDialog>(0x60,  (void* (*)(void*)) 0x48fd70);

	case RES_MODULE_SPRITE:                                           // 3
		switch (theRecord->mSubTypeId)
		{
		case 1:  return MakeModule<Sexy::sObjectBar>(0x118,          (void* (*)(void*)) 0x490330);
		case 2:  return MakeModule<Sexy::sSpriteLeaf>(0x108,         (void* (*)(void*)) 0x497810);
		case 3:  return MakeModule<Sexy::sSpriteOblako>(0xF4,        (void* (*)(void*)) 0x494560);
		case 4:  return MakeModule<Sexy::sSpriteWater>(0x10C,        (void* (*)(void*)) 0x497fc0);
		case 5:  return MakeModule<Sexy::cEmitterInterface>(0x27C,   (void* (*)(void*)) 0x494d00);
		case 6:  return MakeModule<Sexy::cParticleInterface>(0x100,  (void* (*)(void*)) 0x494d50);
		case 7:  return MakeModule<Sexy::sSpriteHorde>(0x100,        (void* (*)(void*)) 0x494560);
		case 8:  return MakeModule<Sexy::sSpriteCaustic>(0x15C,      (void* (*)(void*)) 0x494560);
		case 9:  return MakeModule<Sexy::sSpriteWave>(0x120,          (void* (*)(void*)) 0x494560);
		case 10: return MakeModule<Sexy::sSpriteSkew>(0x198,          (void* (*)(void*)) 0x494d90);
		case 11: return MakeModule<Sexy::sSpriteEyes>(0xF4,           (void* (*)(void*)) 0x494560);
		case 12: return MakeModule<Sexy::cFishArea>(0xE8,              (void* (*)(void*)) 0x494560);
		case 13: return MakeModule<Sexy::cMapArrow>(0xE4,             (void* (*)(void*)) 0x494560);
		case 14: return MakeModule<Sexy::cButtonGlow>(0x104,          (void* (*)(void*)) 0x49d6e0);
		default: return MakeModule<sSprite>(0xDC,                      (void* (*)(void*)) 0x494560);
		}

	case RES_MODULE_TEXT:                                             // 4
		return MakeModule<sText>(0xB4, (void* (*)(void*)) 0x494dd0);

	case RES_MODULE_BTN:                                              // 5
		if (theRecord->mSubTypeId == 1)
			return MakeModule<sObjCheckbox>(0x110, (void* (*)(void*)) 0x491220);
		return MakeModule<sObjButton>(0x10C, (void* (*)(void*)) 0x491220);

	case RES_MODULE_UNKN:                                             // 6
		if (theRecord->mSubTypeId == 1)
			return MakeModule<sListBox>(0xB8, (void* (*)(void*)) 0x491a60);
		if (theRecord->mSubTypeId == 2)
			return MakeModule<sEditBox>(0xAC, (void* (*)(void*)) 0x492e40);
		return MakeModule<sUnkn>(0x60, (void* (*)(void*)) 0x48fd70);
	}

	return 0;   // type 0 is handled by LoadModuleByName
}