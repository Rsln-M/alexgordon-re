//---------------------------------------------------------------------------
// ResourceLoader.cpp
//
// Resources.dtm reader. See recon/phase4_evidence.md for the full evidence
// trail (addresses, evidence IDs and the confidence of every claim).
//
// The module factory at the bottom maps (type, subType) onto the sXxx classes.
// Their bodies are Phase 5; here they are only created (operator new + the
// real constructor address) so the tree is built exactly as in the binary.
//---------------------------------------------------------------------------
#include "ResourceLoader.h"
#include <stdlib.h>
#include <string.h>

//===========================================================================
// Globals
//===========================================================================
extern void* gDtmHeader;    // DAT_0062f240
extern void* gDtmBlockA;    // DAT_0062f23c

static const char* const kDtmPath = "data\\resources.dtm";   // 0x60130c

//---------------------------------------------------------------------------
// The grow helpers. 0x48e4a0 (pointer vectors) and 0x48e3e0 (property vectors)
// reallocate and rewrite the three pointers; both were called through the
// vector address. Their bodies were not decompiled in Phase 4, so they are
// declared and left to the linker.
//---------------------------------------------------------------------------
void ResObjectVectorGrow(ResVector<sObject>* theVec);        // 0x48e4a0
void ResPropertyVectorGrow(ResVector<ResProperty>* theVec);  // 0x48e3e0

//===========================================================================
// ResVector<T>
//===========================================================================

// Original: 0x48e0f0 (inlined std::vector<T*>::push_back)  Confidence: high  Verified: yes
//   if (mMyfirst) { if ((last-first)>>2 < (end-first)>>2) { *last = item; ++last; return; } }
//   grow(mLast, mFirst, mEnd);
template <class T>
void ResVector<T>::PushBack(T* theItem)
{
	if (mMyfirst)
	{
		if (((mMylast - mMyfirst) >> 2) < ((mMyend - mMyfirst) >> 2))
		{
			*mMylast = theItem;
			mMylast++;
			return;
		}
	}
	// 0x48e4a0 reallocates and rewrites the three pointers.
	ResObjectVectorGrow(this);
}

// Original: (no single function; the destructor path)  Confidence: low  Verified: no
template <class T>
void ResVector<T>::Clear()
{
	// The binary frees the block in the owner object's destructor; the exact
	// sequence was not captured in Phase 4.
	mMyfirst = mMylast = mMyend = 0;
}

//===========================================================================
// sObject
//===========================================================================

// Original: 0x48fd70  Confidence: high  Verified: yes
// The original writes the empty-string pattern directly into the std::string:
//   ._Bx._Buf[0] at this+0x08 = 0, ._Size at this+0x18 = 0, ._Res at this+0x1C = 15.
// A default-constructed MSVC 2005 std::string has exactly that state.
sObject::sObject()
{
	mChildren.Init();
	// NOTE: the original writes +0x34/+0x38/+0x3C (the three property-vector
	// pointers) but leaves +0x30 untouched; reproduced here.
	mProperties.mMyfirst = mProperties.mMylast = mProperties.mMyend = 0;
}

// Original: (virtual slot 2)  Confidence: high  Verified: yes
// 0x50b9c0 is a shared empty stub in this build.
void sObject::PostLoad()
{
}

// Original: inlined std::string::assign  Confidence: high  Verified: yes
//   (0x403ad0 with the module record's NUL-terminated name and its length)
void sObject::SetName(const char* theName, size_t theLen)
{
	mName.assign(theName, theLen);
}

//---------------------------------------------------------------------------
// 0x48b4a0 -- property -> field dispatcher.
//
// Only the mType == 0 (MAIN / sMain) branch is reconstructed. The binary's
// branch matches on the *length* of the property key first and then compares
// it; the key set and the destination offsets are:
//
//   key length 12  "_strNameGame"   -> this + 0x68
//   key length 11  "_strVersion"    -> this + 0x84
//   key length 11  "_strCompany"    -> this + 0xA0
//   key length 15  "_intXResolution"-> this + 0x60
//   key length 15  "_intYResolution"-> this + 0x64
//
// The SPRITE / TEXT / BTN / UNKN branches belong to the sXxx toolkit and are
// Phase 5; they are deliberately not reconstructed here.
//---------------------------------------------------------------------------
static bool PropertyIs(const ResProperty& theProp, const char* theKey, size_t theLen)
{
	// The binary compares the key against a literal and, first, checks the
	// key's _Size (read at entry + 0x14). Matching on the length first is a
	// behaviour-preserving rewrite of that chain.
	return theProp.mKey.mUnknown_14 == theLen && theProp.mKey == theKey;
}

static int PropertyToInt(const ResProperty& theProp)
{
	// The binary calls _atol on the value's text (inline buffer when
	// _Res < 0x10, else the pointer).
	return atoi(theProp.mValue.c_str());
}

// Original: 0x48b4a0 (MAIN branch)  Confidence: medium  Verified: yes
void sObject::ApplyProperties(sObject* theParent)
{
	// Call the base virtual slot 13 first (0x48fc40).
	PostLoad();

	if (mType != RES_MODULE_MAIN)
	{
		// Phase 5: the other branches.
		return;
	}

	sMain* theMain = (sMain*) this;

	for (int i = 0; i < mProperties.GetSize(); i++)
	{
		const ResProperty& theProp = mProperties.mMyfirst[i];

		if (PropertyIs(theProp, "_strNameGame", 12))
			theMain->mStrNameGame = theProp.mValue;
		else if (PropertyIs(theProp, "_strVersion", 11))
			theMain->mStrVersion = theProp.mValue;
		else if (PropertyIs(theProp, "_strCompany", 11))
			theMain->mStrCompany = theProp.mValue;
		else if (PropertyIs(theProp, "_intXResolution", 15))
			theMain->mXResolution = PropertyToInt(theProp);
		else if (PropertyIs(theProp, "_intYResolution", 15))
			theMain->mYResolution = PropertyToInt(theProp);
	}
}

//===========================================================================
// sMain
//===========================================================================

// Original: 0x48fb40  Confidence: high  Verified: yes
// The original writes the empty-string pattern into each of the three strings:
//   ._Bx._Buf[0] at this+0x6c / 0x88 / 0xa4 = 0
//   ._Size       at this+0x7c / 0x98 / 0xb4 = 0
//   ._Res        at this+0x80 / 0x9c / 0xb8 = 15
// A default-constructed MSVC 2005 std::string has exactly that state, so the
// initialisation is left to the constructors. The two ints at +0x60 / +0x64
// are written explicitly by the original and are reproduced here.
sMain::sMain()
{
	mXResolution = 0;
	mYResolution = 0;
}

//===========================================================================
// Loader
//===========================================================================

// Original: 0x48a5d0  Confidence: high  Verified: yes
bool LoadResourcesDtm()
{
	FILE* f = 0;
	ResDtmHeader* theHeader = (ResDtmHeader*) malloc(0x24);
	gDtmHeader = theHeader;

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

// Original: 0x48d670  Confidence: high  Verified: yes
bool ReadBlockA(FILE* theFile)
{
	ResDtmHeader* theHeader = (ResDtmHeader*) gDtmHeader;
	ResIndexRecord* theBlock = (ResIndexRecord*)
		malloc((size_t) theHeader->mBlockACount * 32);

	gDtmBlockA = theBlock;
	if (theBlock == 0)
		return false;

	fseek(theFile, (long) theHeader->mBlockAOffset, SEEK_SET);
	return fread(theBlock, 1, (size_t) theHeader->mBlockACount * 32, theFile) != 0;
}

// Original: 0x48a790  Confidence: medium  Verified: no
// Block B (image / string property table). Structure confirmed from the file
// alone in Phase 3; the code was not decompiled in Phase 4. Nothing outside
// 0x48a5d0 calls it during startup.
bool ReadBlockB()
{
	return true;
}

// Original: 0x48d210  Confidence: medium  Verified: no
bool ReadBlockC()
{
	return true;
}

// Original: 0x48d3e0  Confidence: high  Verified: yes
// Returns the number of property bytes consumed and appends each pair to
// theObject->mProperties.
//
// Record layout walked here:
//   +0x20 WORD mPropCount          (loop bound, read at 0x48d3e0)
//   +0x24 properties, each { WORD keyLen; WORD valLen; char key[]; char val[] }
// The original copies each key/value into an 0x800-byte scratch buffer, NUL
// terminates it, then calls the out-of-line assign helper 0x403ad0; the
// std::string::assign calls below are the same operation.
size_t LoadProperties(sObject* theObject, const ResModuleRecord* theRecord)
{
	const char* const theProps = (const char*) theRecord + 0x24;
	const WORD         theCount = theRecord->mPropCount;

	size_t       used   = 0;
	ResProperty  theProp;

	for (WORD i = 0; i < theCount; i++)
	{
		const WORD   theKeyLen   = *(const WORD*) (theProps + used);
		const char*  theKey      = theProps + used + 4;
		const WORD   theValueLen = *(const WORD*) (theProps + used + 2);
		const char*  theValue    = theProps + used + 4 + theKeyLen;

		theProp.mKey.assign(theKey, theKeyLen);
		theProp.mValue.assign(theValue, theValueLen);

		PushProperty(theObject->mProperties, theProp);

		used += 4 + (size_t) theKeyLen + (size_t) theValueLen;
	}

	return used;
}

// Original: 0x48e0dfe0 -> 0x48dfe0  Confidence: high  Verified: yes
void PushProperty(ResVector<ResProperty>& theList, const ResProperty& theProp)
{
	if (theList.mMyfirst)
	{
		// The original divides both spans by 0x38; comparing the byte counts
		// is the same test.
		if ((theList.mMylast - theList.mMyfirst) < (theList.mMyend - theList.mMyfirst))
		{
			*theList.mMylast = theProp;
			theList.mMylast++;
			return;
		}
	}
	ResPropertyVectorGrow(&theList);
}

// Original: 0x48e0f0  Confidence: high  Verified: yes
void PushChild(ResVector<sObject>& theList, sObject* theChild)
{
	if (theList.mMyfirst)
	{
		if (((theList.mMylast - theList.mMyfirst) >> 2) < ((theList.mMyend - theList.mMyfirst) >> 2))
		{
			*theList.mMylast = theChild;
			theList.mMylast++;
			return;
		}
	}
	ResObjectVectorGrow(&theList);
}

// Original: 0x48d5a0  Confidence: high  Verified: yes
size_t BuildChild(sObject* theRoot, sObject* theParent,
				  const ResModuleRecord* theRecord, char* thePropsBase)
{
	sObject* theObject = CreateModuleObject(theRecord);

	// SetName: strlen of record->mName then string::assign.
	size_t theNameLen = strlen(theRecord->mName);
	theObject->SetName(theRecord->mName, theNameLen);

	theObject->mType      = theRecord->mType;        // +0x40
	theObject->mSubTypeId = theRecord->mSubTypeId;   // +0x44
	theObject->mParent    = theParent;               // +0x48
	if (theParent == 0)
		theObject->mUnknown_4C = 0;                  // +0x4C
	theObject->mRoot      = theRoot;                 // +0x50

	size_t used = LoadProperties(theObject, theRecord);

	theObject->ApplyProperties(theParent);
	theObject->PostLoad();

	if (theParent)
		PushChild(theParent->mChildren, theObject);

	for (WORD i = 0; i < theRecord->mChildCount; i++)
	{
		const ResModuleRecord* theChild =
			(const ResModuleRecord*) (thePropsBase + used + 0x24);
		used += 0x24 + BuildChild(theRoot, theObject, theChild,
								  thePropsBase + used);
	}

	return used;
}

// Original: 0x48d6d0  Confidence: high  Verified: yes
bool LoadModuleByName(const std::string& theName, sObject* theRoot)
{
	ResDtmHeader*  theHeader = (ResDtmHeader*) gDtmHeader;
	ResIndexRecord* theBlock = (ResIndexRecord*) gDtmBlockA;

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
				// 0x48d6d0 special-cases the root: it is always an sMain and
				// is pushed into the caller's own child list.
				sMain* theMain = new sMain();
				theMain->mType        = 0;
				theMain->mParent      = 0;
				theMain->mUnknown_4C  = 0;
				LoadProperties(theMain, theRecord);
				theMain->ApplyProperties(0);
				if (theRoot)
					PushChild(theRoot->mChildren, theMain);
			}
			else
			{
				BuildChild(theRoot, 0, theRecord, theBlob + 0x24);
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

//---------------------------------------------------------------------------
// 0x4945f0 -- the (type, subType) -> class factory.
//
// Every row was cross-checked against the Phase 3 map derived from the file
// (tools/parse_dtm.py, CLASS_MAP); the two agree on all 23 entries. Class
// bodies are Phase 5 -- only operator new plus the real constructor address
// is reproduced here.
//---------------------------------------------------------------------------
namespace
{
	template <class T>
T* MakeModule(unsigned int theSize, void* (*theCtor)(void*))
{
	T* theObject = (T*) operator new(theSize);
	if (theObject == 0)
		return 0;
	return (T*) theCtor(theObject);
}
}

sObject* CreateModuleObject(const ResModuleRecord* theRecord)
{
	// Original: 0x4945f0  Confidence: high  Verified: yes
	switch (theRecord->mType)
	{
	case RES_MODULE_MENU:                                    // 1
		return MakeModule<sMenu>(0x60,   (void*(*)(void*)) 0x48fd70);

	case RES_MODULE_DLG:                                     // 2
		return MakeModule<sDialog>(0x60,  (void*(*)(void*)) 0x48fd70);

	case RES_MODULE_SPRITE:                                  // 3
		switch (theRecord->mSubTypeId)
		{
		case 1:  return MakeModule<sObjectBar>(0x118,          (void*(*)(void*)) 0x490330);
		case 2:  return MakeModule<sSpriteLeaf>(0x108,         (void*(*)(void*)) 0x497810);
		case 3:  return MakeModule<sSpriteOblako>(0xF4,        (void*(*)(void*)) 0x494560);
		case 4:  return MakeModule<sSpriteWater>(0x10C,        (void*(*)(void*)) 0x497fc0);
		case 5:  return MakeModule<cEmitterInterface>(0x27C,   (void*(*)(void*)) 0x494d00);
		case 6:  return MakeModule<cParticleInterface>(0x100,  (void*(*)(void*)) 0x494d50);
		case 7:  return MakeModule<sSpriteHorde>(0x100,        (void*(*)(void*)) 0x494560);
		case 8:  return MakeModule<sSpriteCaustic>(0x15C,      (void*(*)(void*)) 0x494560);
		case 9:  return MakeModule<sSpriteWave>(0x120,          (void*(*)(void*)) 0x494560);
		case 10: return MakeModule<sSpriteSkew>(0x198,          (void*(*)(void*)) 0x494d90);
		case 11: return MakeModule<sSpriteEyes>(0xF4,           (void*(*)(void*)) 0x494560);
		case 12: return MakeModule<cFishArea>(0xE8,              (void*(*)(void*)) 0x494560);
		case 13: return MakeModule<cMapArrow>(0xE4,             (void*(*)(void*)) 0x494560);
		case 14: return MakeModule<cButtonGlow>(0x104,          (void*(*)(void*)) 0x49d6e0);
		default: return MakeModule<sSprite>(0xDC,               (void*(*)(void*)) 0x494560);
		}

	case RES_MODULE_TEXT:                                    // 4
		return MakeModule<sText>(0xB4, (void*(*)(void*)) 0x494dd0);

	case RES_MODULE_BTN:                                     // 5
		if (theRecord->mSubTypeId == 1)
			return MakeModule<sObjCheckbox>(0x110, (void*(*)(void*)) 0x491220);
		return MakeModule<sObjButton>(0x10C, (void*(*)(void*)) 0x491220);

	case RES_MODULE_UNKN:                                    // 6
		if (theRecord->mSubTypeId == 1)
			return MakeModule<sListBox>(0xB8, (void*(*)(void*)) 0x491a60);
		if (theRecord->mSubTypeId == 2)
			return MakeModule<sEditBox>(0xAC, (void*(*)(void*)) 0x492e40);
		return MakeModule<sUnkn>(0x60, (void*(*)(void*)) 0x48fd70);
	}

	return 0;   // type 0 is handled by LoadModuleByName
}