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
//   [this+0x20..0x2c] = 0                       (mX, mY, mWidth, mHeight)
//   [this+0x34..0x3c] = 0                       (mProperties: the same three)
// It never writes +0x30 (the vector's head word), +0x40..+0x5C.
// Evidence: ev_502a8be3.
sObject::sObject()
{
	// The std::string / std::vector member constructors produce exactly the
	// pattern above, so there is nothing left to do here.
}

// Original: 0x48fc00  Confidence: high  Verified: no
// slot 0: `mov eax,[ecx+0x58]; ret` (ev_a7c62eaf).
DWORD sObject::GetValue()
{
	return mValue;
}

// Original: 0x48fc10  Confidence: high  Verified: no
// slot 1: `mov eax,[esp+4]; mov [ecx+0x58],eax; ret 4` (ev_f15d6a278).
void sObject::SetValue(int theValue)
{
	mValue = (DWORD) theValue;
}

// Original: 0x48fc40  Confidence: high  Verified: no
// slot 13: `mov al,[esp+4]; mov [ecx+0x54],al; ret 4` (ev_4b14846e).
void sObject::SetFlag(BYTE theValue)
{
	mFlag = theValue;
}

// Original: 0x50b9c0 (shared empty stub)  Confidence: high  Verified: no
// slot 2.  Called once per object by BuildChild (0x48d618).
void sObject::PostLoad()
{
}

// Original: 0x48fc20  Confidence: high  Verified: no
// slot 3: `mov eax,[esp+4]; mov [ecx+0x5c],eax; ret 4` (ev_a4446af0d).
void sObject::SetImage(int theImageId)
{
	mValue2 = (DWORD) theImageId;
}

// Original: 0x48fc50  Confidence: high  Verified: no
// slot 14: `mov eax,[ecx+0x48]; test eax,eax; jz ret0; mov [eax+0x4c],ecx;
// mov al,1; ret` (ev_a02113b29).  It stores THIS into the parent's second
// parent slot and reports whether there was a parent at all.
bool sObject::AttachToParent()
{
	if (mParent)
	{
		mParent->mParent2 = this;
		return true;
	}

	return false;
}

// Original: 0x48fc60  Confidence: high  Verified: no
// slot 15: `mov eax,[ecx+0x48]; mov ecx,[esp+4]; cmp eax,[ecx+0x48]; jnz ret0;
// mov edx,[ecx]; mov eax,[edx+0x38]; call eax; ret 4` (ev_8245184ca).
// The argument's vtable slot 14 (0x38/4) is called with `this` as the
// implicit argument, i.e. the ARGUMENT attaches ITSELF to its parent -- the
// same operation slot 14 performs.
bool sObject::CanAttachTo(sObject* theOther)
{
	if (mParent != theOther->mParent)
		return false;

	theOther->AttachToParent();
	return true;
}

//--- slots that are the shared empty stubs -----------------------------------
// 0x521650 (`ret 4`) and 0x5215c0 (`ret 8`) are ICF-merged empty stubs; the
// bodies below reproduce them exactly.  A derived class that overrides one of
// them does something else -- see the table in ResourceLoader.h.
void sObject::Draw(Sexy::Graphics*) {}
void sObject::DrawOverlay(Sexy::Graphics*) {}
void sObject::MouseMove(int, int) {}
void sObject::unk_Slot10(int) {}
void sObject::KeyDown(int) {}
void sObject::KeyChar(char) {}
void sObject::unk_Slot16(int, int) {}

// Original: 0x48fc30  Confidence: high  Verified: no
// slots 7 and 8 share one body: `xor al,al; ret 0xc` (ev_23850cba7).  Three
// arguments (x, y, button) and a FALSE result -- the base object never
// consumes a mouse button.
bool sObject::MouseDown(int, int, int)
{
	return false;
}

// Original: 0x48fc30  Confidence: high  Verified: no
bool sObject::MouseUp(int, int, int)
{
	return false;
}

// Original: 0x591080  Confidence: high  Verified: no
// slot 9: `ret 0xc` -- three arguments, no return value (ev_57596d862).
void sObject::Scroll(int, int, int)
{
}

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
	SetFlag(1);

	switch (mType)
	{
	case RES_MODULE_MAIN:
	{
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
		break;
	}

	case RES_MODULE_SPRITE:
		// 0x48b8e4..0x48bf31 -- reconstructed in src/sSprite.cpp.
		ApplySpriteProperties();
		break;

	default:
		// MENU (1), DLG (2), TEXT (4), BTN (5), UNKN (6): Phase 5b.
		break;
	}
}

//---------------------------------------------------------------------------
// 0x48AC50 -- loads the image whose block-B key equals theKey.
//
// The function walks the global image table (0x62F8A0, 0x48-byte entries) and
// compares each entry's key string with theKey; the matching entry's "path"
// property is then loaded through the framework's image machinery.
//
// The body is NOT reconstructed (it is 368 instructions of framework image
// loading); only its behaviour and its address are known.  The stub below
// returns NULL so that the translation unit links -- a sprite without an
// image simply is not drawn (sSprite::Draw tests mImage).
//
// Evidence: ev_931fa25c341a5013a0de43395c28f10a4e5aa2dfac7029d796a106eee9c08217.
//---------------------------------------------------------------------------
Sexy::Image* LoadImageByKey(const std::string& theKey)
{
	return 0;
}

//===========================================================================
// sSprite
//===========================================================================

// Original: 0x4eb350  Confidence: medium  Verified: no
// The framework object at sSprite+0x74.  The original calls an empty base
// constructor and then writes the members below; the class itself is NOT
// identified (ev_28a2325a, ev_6b4779bf).
SexySpriteTransform::SexySpriteTransform()
{
	unk_24 = 1;
	unk_25[0] = 0;
	unk_25[1] = 0;
	unk_25[2] = 0;

	unk_28[0] = 0.0f;
	unk_28[1] = 0.0f;
	unk_28[2] = 0.0f;
	unk_28[3] = 0.0f;

	unk_38[0] = 1.0f;
	unk_38[1] = 1.0f;
	unk_38[2] = 1.0f;
}

// Original: 0x494560  Confidence: high  Verified: no
// Calls sObject::sObject, installs the vtable 0x601834, constructs the
// framework object at +0x74, constructs the Color at +0x64 (Color::Color()
// = (0,0,0,255)) and zeroes the two callback vectors and the callback
// pointer.  It does NOT touch +0x60 (the image pointer), so mImage stays
// uninitialised exactly as in the original.
// Evidence: ev_74646148.
sSprite::sSprite() : sObject()
{
	// The vtable is installed by the compiler (0x49458f).

	// 0x494595: Color::Color() at +0x64 -- the member constructor does it.
	// 0x49459d: the framework object at +0x74 -- the member constructor does it.

	// 0x4945a4..0x4945d4: the two vectors and the callback pointer.
	mDrawCallback = 0;
}

// Original: 0x48dd90  Confidence: high  Verified: no
// slot 17: walks the callback vector and calls every entry as (this, arg).
// The vector's _Myfirst is at +0xBC and _Mylast at +0xC0; the entries are
// 4 bytes wide (the stride is `sar eax,2`).
// Evidence: ev_8d8301b.
void sSprite::DrawCallbacks(int theParam)
{
	for (size_t i = 0; i < mDrawCallbacks.size(); i++)
		mDrawCallbacks[i](this, theParam);
}

// Original: 0x48ddf0  Confidence: high  Verified: no
// slot 18: the same walk over the second callback vector (+0xD0..+0xD4).
// Evidence: ev_f2b14ff.
void sSprite::DrawAddCallbacks(int theParam)
{
	for (size_t i = 0; i < mAddCallbacks.size(); i++)
		mAddCallbacks[i](this, theParam);
}

// Original: 0x48dd40  Confidence: high  Verified: no
// slot 4 (the sprite's Draw): the three guards are mFlag (+0x54), the image
// (+0x60) and the draw callback (+0xC8); then slot 17, the callback itself
// and slot 18 are called with the argument.
// Evidence: ev_0f142d0.
void sSprite::Draw(Sexy::Graphics* theGraphics)
{
	if (!mFlag)
		return;

	if (!mImage)
		return;

	if (!mDrawCallback)
		return;

	DrawCallbacks((int) (size_t) theGraphics);
	mDrawCallback(this, (int) (size_t) theGraphics);
	DrawAddCallbacks((int) (size_t) theGraphics);
}

//---------------------------------------------------------------------------
// The five draw callbacks.  Their bodies are NOT reconstructed: Ghidra does
// not see them as separate procedures, so only their addresses are known.
// They are declared in ResourceLoader.h and defined here as empty stubs so
// that the translation unit links; the reconstruction of their behaviour is
// Phase 5b work.
//---------------------------------------------------------------------------
void SpriteCallbackHighlight (sSprite*, int) {}	// 0x48a430
void SpriteCallbackHighlight2(sSprite*, int) {}	// 0x48a450
void SpriteCallbackAdd       (sSprite*, int) {}	// 0x48a460
void SpriteCallbackAdd2      (sSprite*, int) {}	// 0x48a470
void SpriteCallbackDraw      (sSprite*, int) {}	// 0x48a480

//---------------------------------------------------------------------------
// 0x48b8e4..0x48bf31 -- the SPRITE branch of the property dispatcher.
//
// The dispatcher first builds a LOCAL mode string ("NORMAL") and sets the
// sprite's colour to (-1,-1,-1,-1) -- "unset".  Then it walks the property
// vector:
//
//   "_intX"        (5)  -> mX      (+0x20)   atol of the value
//   "_intY"        (5)  -> mY      (+0x24)   atol of the value
//   "_intWidth"    (9)  -> mWidth  (+0x28)   atol of the value
//   "_intHeight"  (10)  -> mHeight (+0x2C)   atol of the value
//   "_keyImg"      (7)  -> mImage  (+0x60)   LoadImageByKey(value)
//   "_colorItemSpr"(13) -> the colour (+0x64..+0x6F): the value is an int whose
//                        low three bytes are r,g,b; the alpha is 255
//   "_intAlphaSpr" (12) -> the alpha (+0x70)  atol of the value
//   "_strModeDraw" (12) -> the LOCAL mode string only
//
// Afterwards:
//   * if the colour is not (-1,-1,-1,-1) the two highlight callbacks are
//     appended to mDrawCallbacks and mAddCallbacks (0x48be77..0x48bea0)
//   * if the mode string is "ADD" the two add callbacks are appended as well
//     (0x48bee1..0x48bf0a)
//   * mDrawCallback is set to 0x48a480 (0x48bf14)
//
// Evidence: ev_c588db39 (pseudocode), the instruction reads of
// 0x48b8e4..0x48bf31 and the string literals 0x6013a8 "_intX", 0x6013b0
// "_intY", 0x6013b8 "_intWidth", 0x6013c4 "_intHeight", 0x6013d0 "_keyImg",
// 0x6013d8 "_colorItemSpr", 0x6013e8 "_intAlphaSpr", 0x6013f8 "_strModeDraw",
// 0x6013a0 "NORMAL", 0x601408 "ADD" (ev_95923b40).
//---------------------------------------------------------------------------
void sObject::ApplySpriteProperties()
{
	sSprite* theSprite = (sSprite*) this;

	// 0x48b8f2..0x48b92a: Color(-1,-1,-1,-1) at +0x64.
	theSprite->mColor = Sexy::Color(-1, -1, -1, -1);

	for (size_t i = 0; i < mProperties.size(); i++)
	{
		const ResProperty& theProp = mProperties[i];

		if (theProp.mKey == "_intX")
			mX = (int) atol(theProp.mValue.c_str());
		else if (theProp.mKey == "_intY")
			mY = (int) atol(theProp.mValue.c_str());
		else if (theProp.mKey == "_intWidth")
			mWidth = (int) atol(theProp.mValue.c_str());
		else if (theProp.mKey == "_intHeight")
			mHeight = (int) atol(theProp.mValue.c_str());
		else if (theProp.mKey == "_keyImg")
			theSprite->mImage = LoadImageByKey(theProp.mValue);
		else if (theProp.mKey == "_colorItemSpr")
		{
			// 0x48bcf8..0x48bd3e: the value is an int; r = v & 0xff,
			// g = (v >> 8) & 0xff, b = (v >> 16) & 0xff and the alpha is 255.
			const int thePacked = (int) atol(theProp.mValue.c_str());
			theSprite->mColor = Sexy::Color(thePacked & 0xFF,
										   (thePacked >> 8) & 0xFF,
										   (thePacked >> 16) & 0xFF);
		}
		else if (theProp.mKey == "_intAlphaSpr")
			theSprite->mColor.mAlpha = (int) atol(theProp.mValue.c_str());
		// "_strModeDraw" only feeds the LOCAL mode string; it is compared with
		// "ADD" below and is not stored in the sprite.
	}

	// 0x48be5e: if the colour is not (-1,-1,-1,-1) the two highlight callbacks
	// are appended to the two callback vectors.
	if (theSprite->mColor.mRed   != -1 ||
		theSprite->mColor.mGreen != -1 ||
		theSprite->mColor.mBlue  != -1 ||
		theSprite->mColor.mAlpha != -1)
	{
		theSprite->mDrawCallbacks.push_back(SpriteCallbackHighlight);
		theSprite->mAddCallbacks.push_back(SpriteCallbackHighlight2);
	}

	// 0x48bea5..0x48bf0a: if the mode is "ADD" the two add callbacks are
	// appended as well.  The mode string is a local; the dispatcher builds it
	// as "NORMAL" and overwrites it with the "_strModeDraw" property value.
	const char* theMode = 0;
	for (size_t i = 0; i < mProperties.size(); i++)
	{
		if (mProperties[i].mKey == "_strModeDraw")
			theMode = mProperties[i].mValue.c_str();
	}

	if (theMode && strcmp(theMode, "ADD") == 0)
	{
		theSprite->mDrawCallbacks.push_back(SpriteCallbackAdd);
		theSprite->mAddCallbacks.push_back(SpriteCallbackAdd2);
	}

	// 0x48bf14: the default draw callback.
	theSprite->mDrawCallback = SpriteCallbackDraw;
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

	if (ReadBlockA(f) && ReadBlockB(f) && ReadBlockC(f))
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
// Blocks B and C -- reconstructed in Phase 5a.
//
// 0x48a790 (block B, the IMAGE table)
//   malloc(mBlockBSize); fseek(file, mBlockBOffset); fread(buf, 1, size)
//   for each of the u16 object count at block+0x22:
//       a temporary sObject is built (0x48fd70), its properties are read with
//       0x48d3e0 and the entry builder 0x48cc30 turns them into a 0x48-byte
//       ResImageDef, which 0x48e2a0 appends to the global vector at 0x62F8A0.
//   The temporary is destroyed with 0x48fd20.
//
// 0x48d210 (block C, the UI STRING table) is the same shape with the entry
// builder 0x48ca80 (0x38-byte ResTextDef) and the global vector at 0x62F890.
//
// Evidence: ev_acbbe737 (0x48a790), ev_151578da (0x48d210),
// ev_7532b066 (0x48cc30), ev_6fd3a6ee (0x48ca80), ev_28dc189c (0x48e2a0),
// ev_a8757cac (0x48e180).
//---------------------------------------------------------------------------
std::vector<ResImageDef> gResImageDefs;		// 0x62F8A0
std::vector<ResTextDef>  gResTextDefs;		// 0x62F890

// Original: 0x48a790  Confidence: high  Verified: no
bool ReadBlockB(FILE* theFile)
{
	ResDtmHeader* theHeader = (ResDtmHeader*) unk_0x62F240;

	if (theHeader == 0 || theHeader->mBlockBSize == 0)
		return false;

	char* theBlock = (char*) malloc(theHeader->mBlockBSize);
	if (theBlock == 0)
		return false;

	fseek(theFile, (long) theHeader->mBlockBOffset, SEEK_SET);
	fread(theBlock, 1, theHeader->mBlockBSize, theFile);

	// 0x48a863: `cmp word ptr [esi+0x22], bx` -- the object count.
	WORD theObjCount = *(WORD*) (theBlock + 0x22);

	// 0x48a875: the first object starts at block+0x24 and the objects are
	// variable length: the reader advances by the number of bytes 0x48d3e0
	// consumed.
	size_t thePos = 0x24;

	for (WORD i = 0; i < theObjCount; i++)
	{
		sObject theTemp;

		// The block header carries the property count (block+0x20), the
		// object record itself starts at thePos.
		thePos += LoadProperties(&theTemp, (const ResModuleRecord*) (theBlock + thePos),
								 theBlock);

		ResImageDef theDef;

		for (size_t j = 0; j < theTemp.mProperties.size(); j++)
		{
			const ResProperty& theProp = theTemp.mProperties[j];

			if (theProp.mKey == "key")
				theDef.mKey = theProp.mValue;
			else if (theProp.mKey == "path")
				theDef.mPath = theProp.mValue;
			else if (theProp.mKey == "preload")
				theDef.mPreload = (theProp.mValue != "0") ? 1 : 0;
			else if (theProp.mKey == "column")
				theDef.mColumn = (int) atol(theProp.mValue.c_str());
			else if (theProp.mKey == "row")
				theDef.mRow = (int) atol(theProp.mValue.c_str());
		}

		gResImageDefs.push_back(theDef);
	}

	free(theBlock);
	return true;
}

// Original: 0x48d210  Confidence: high  Verified: no
bool ReadBlockC(FILE* theFile)
{
	ResDtmHeader* theHeader = (ResDtmHeader*) unk_0x62F240;

	if (theHeader == 0 || theHeader->mBlockCSize == 0)
		return false;

	char* theBlock = (char*) malloc(theHeader->mBlockCSize);
	if (theBlock == 0)
		return false;

	fseek(theFile, (long) theHeader->mBlockCOffset, SEEK_SET);
	fread(theBlock, 1, theHeader->mBlockCSize, theFile);

	WORD theObjCount = *(WORD*) (theBlock + 0x22);
	size_t thePos = 0x24;

	for (WORD i = 0; i < theObjCount; i++)
	{
		sObject theTemp;

		thePos += LoadProperties(&theTemp, (const ResModuleRecord*) (theBlock + thePos),
								 theBlock);

		ResTextDef theDef;

		for (size_t j = 0; j < theTemp.mProperties.size(); j++)
		{
			const ResProperty& theProp = theTemp.mProperties[j];

			if (theProp.mKey == "key")
				theDef.mKey = theProp.mValue;
			else if (theProp.mKey == "text")
				theDef.mText = theProp.mValue;
		}

		gResTextDefs.push_back(theDef);
	}

	free(theBlock);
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
	return LoadProperties(theObject, theRecord, (const char*) theRecord + 0x24);
}

// Original: 0x48d3e0  Confidence: high  Verified: no
// The full form: the property COUNT comes from theRecord+0x20 while the
// property pairs are read from thePropsBase.  BuildChild passes the module
// record for both (the module record's own header carries the count and its
// properties follow at +0x24); the block B/C readers pass the BLOCK header
// (whose +0x20 is the per-object property count) and the current object
// position.
size_t LoadProperties(sObject* theObject, const ResModuleRecord* theRecord,
					  const char* thePropsBase)
{
	const char* theProps = thePropsBase;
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
void PushChild(std::vector<T*>* theList, T* theObject)
{
	theList->push_back(theObject);
}

// Original: 0x48d5a0  Confidence: high  Verified: no
//
// Order of operations, read from the instruction stream (ev_fadca85b):
//   1. theObject = CreateModuleObject(theRecord)                  0x48d5b0
//   2. theObject->SetName(theRecord->mName, strlen(...))           0x48d5d0
//   3. mType/mSubTypeId/mParent (+0x40/+0x44/+0x48), mOwner = theRootList (+0x50);
//      mParent2 (+0x4C) is written ONLY when mParent == NULL       0x48d5de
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
size_t BuildChild(std::vector<sObject*>* theRootList, sObject* theParent,
				  const ResModuleRecord* theRecord, const char* thePropsBase)
{
	sObject* theObject = CreateModuleObject(theRecord);

	theObject->SetName(theRecord->mName, strlen(theRecord->mName));

	theObject->mType      = theRecord->mType;       // +0x40
	theObject->mSubTypeId = theRecord->mSubTypeId;  // +0x44
	theObject->mParent    = theParent;              // +0x48
	if (theParent == 0)
		theObject->mParent2 = 0;                     // +0x4C, only when parentless
	theObject->mOwner     = theRootList;            // +0x50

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
// vector; the loader never touches sObject's +0x20..+0x2C (mX/mY/mWidth/mHeight).
//
// Search: a hand-rolled strcmp against each index record's 24-byte name.
// On a hit the blob is read and either handled inline (type 0 / MAIN) or
// handed to BuildChild.  Evidence: ev_b5b30697.
template <class T>
bool LoadModuleByName(const std::string& theName, std::vector<T*>* theRootList)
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
				theMain->mParent2 = 0;      // +0x4C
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
template bool LoadModuleByName<sMain>  (const std::string&, std::vector<sMain*>*);
template bool LoadModuleByName<sObject>(const std::string&, std::vector<sObject*>*);

template void PushChild<sObject>(std::vector<sObject*>*, sObject*);
template void PushChild<sMain>  (std::vector<sMain*>*,   sMain*);

//---------------------------------------------------------------------------
// 0x4945f0 -- the (type, subType) -> class factory.
//
// All 23 rows were cross-checked against the map derived from the file by
// tools/parse_dtm.py; the two agree on every row, including every object size
// (F-055, ev_b37cb623).
//
// The original news each object with the size below and then runs the class's
// own constructor.  `sObject`, `sMain` and `sSprite` are reconstructed
// (Phase 4c / Phase 5a); the remaining classes are still stubs, so their
// sizes are reproduced by the stub classes in ResourceLoader.h (each asserts
// its own size at compile time) and their constructor bodies are NOT
// reproduced.  The original constructor addresses are listed for the Phase 5b
// reconstruction:
//   sMenu/sDialog/sUnkn  0x48fd70 (sObject::sObject)
//   sMain                0x48fb40
//   sObjectBar           0x490330
//   sSpriteLeaf          0x497810
//   sSpriteWater         0x497fc0
//   sSpriteOblako/Horde/Caustic/Wave/Eyes, cFishArea, cMapArrow  0x494560
//   cEmitterInterface    0x494d00
//   cParticleInterface   0x494d50
//   sSpriteSkew          0x494d90
//   cButtonGlow          0x49d6e0
//   sText                0x494dd0
//   sObjButton/sObjCheckbox  0x491220
//   sListBox             0x491a60
//   sEditBox             0x492e40
//---------------------------------------------------------------------------
sObject* CreateModuleObject(const ResModuleRecord* theRecord)
{
	// Original: 0x4945f0  Confidence: high  Verified: no
	switch (theRecord->mType)
	{
	case RES_MODULE_MENU:                                             // 1
		return new sMenu();

	case RES_MODULE_DLG:                                              // 2
		return new sDialog();

	case RES_MODULE_SPRITE:                                           // 3
		switch (theRecord->mSubTypeId)
		{
		case 1:  return new Sexy::sObjectBar();
		case 2:  return new Sexy::sSpriteLeaf();
		case 3:  return new Sexy::sSpriteOblako();
		case 4:  return new Sexy::sSpriteWater();
		case 5:  return new Sexy::cEmitterInterface();
		case 6:  return new Sexy::cParticleInterface();
		case 7:  return new Sexy::sSpriteHorde();
		case 8:  return new Sexy::sSpriteCaustic();
		case 9:  return new Sexy::sSpriteWave();
		case 10: return new Sexy::sSpriteSkew();
		case 11: return new Sexy::sSpriteEyes();
		case 12: return new Sexy::cFishArea();
		case 13: return new Sexy::cMapArrow();
		case 14: return new Sexy::cButtonGlow();
		default: return new sSprite();
		}

	case RES_MODULE_TEXT:                                             // 4
		return new sText();

	case RES_MODULE_BTN:                                              // 5
		if (theRecord->mSubTypeId == 1)
			return new sObjCheckbox();
		return new sObjButton();

	case RES_MODULE_UNKN:                                             // 6
		if (theRecord->mSubTypeId == 1)
			return new sListBox();
		if (theRecord->mSubTypeId == 2)
			return new sEditBox();
		return new sUnkn();
	}

	return 0;   // type 0 is handled by LoadModuleByName
}