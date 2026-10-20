//---------------------------------------------------------------------------
// ResourceLoader.h
//
// The game's own resource database (Resources.dtm), loaded from
// "data\resources.dtm" by the GameApp constructor.
//
// Address map (AlexGordon.exe; evidence IDs in recon/phase4_evidence.md and in
// NOTES.md F-053, F-055, F-056, F-057):
//   0x48a5d0  LoadResourcesDtm()          open + read the 36-byte header
//   0x48d670  ReadBlockA(FILE*)           index: N x 32-byte records
//   0x48a790  ReadBlockB()                image/string property block [not decompiled]
//   0x48d210  ReadBlockC()                UI-string property block   [not decompiled]
//   0x48d6d0  LoadModuleByName(name, list) load one module by name
//   0x48d3e0  LoadProperties(obj, rec)     read a record's property list
//   0x48d5a0  BuildChild(list, parent, rec, props)  recursive child build
//   0x48e0f0  PushChild(list, obj)        inlined std::vector<T*>::push_back
//   0x48dfe0  PushProperty(obj, prop)     inlined std::vector<Prop>::push_back
//   0x4945f0  CreateModuleObject(rec)     (type, subType) -> class
//   0x48b4a0  ApplyProperties(obj, arg)   property -> field dispatcher
//
// Naming: sObject, sMain and the rest of the base toolkit live in the GLOBAL
// namespace and are declared as `struct` (RTTI `.?AUsObject@@`,
// `.?AUsMain@@`, ev_794311c8 / ev_bc7a2700).  Only the specialised sprites
// (Sexy::sSpriteLeaf, Sexy::cEmitterInterface, ...) are inside namespace Sexy.
//---------------------------------------------------------------------------
#ifndef ALEXGORDON_RESOURCELOADER_H
#define ALEXGORDON_RESOURCELOADER_H

#include <string>
#include <vector>
#include <stdio.h>

#include "stubs.h"

namespace Sexy
{
	class Graphics;		// only used as a pointer parameter by sObject::Draw
	class Image;			// only used as a pointer parameter by sSprite
}

#include "framework/SexyAppFramework/Color.h"	// Sexy::Color -- 4 ints, 16 bytes

//===========================================================================
// Container layouts (MSVC 2005, i386, static CRT).
//
//   std::string  0x1C bytes: 4 unused bytes, _Bx (16) at +0x04,
//                _Size at +0x14, _Res at +0x18 (15 == SSO)      [F-051]
//   std::vector  0x10 bytes: the compressed-pair head word at +0x00,
//                _Myfirst at +0x04, _Mylast at +0x08, _Myend at +0x0C
//                [ev_54542bef: 0x48e0f0 reads +4/+8/+0xC;
//                 ev_614bbff1: the GameApp constructor zeroes +4/+8/+0xC only]
//
// Both are checked at compile time below; if a toolchain disagrees the file
// will not compile, which is the intended failure mode.
//===========================================================================
typedef char AlexGordon_StringIs0x1C[sizeof(std::string) == 0x1C ? 1 : -1];
typedef char AlexGordon_VectorIs0x10[sizeof(std::vector<int>) == 0x10 ? 1 : -1];

//---------------------------------------------------------------------------
// Resources.dtm header (36 bytes / 0x24).
//---------------------------------------------------------------------------
struct ResDtmHeader
{
	DWORD mMagic;            // +0x00  "DATA"
	DWORD mUnknown_04;       // +0x04  0
	DWORD mHeaderSize;       // +0x08  0x24
	DWORD mBlockAOffset;     // +0x0C
	DWORD mBlockACount;      // +0x10  number of 32-byte index records
	DWORD mBlockBOffset;     // +0x14
	DWORD mBlockBSize;       // +0x18
	DWORD mBlockCOffset;     // +0x1C
	DWORD mBlockCSize;       // +0x20
};

//---------------------------------------------------------------------------
// Block A index record (32 bytes).
//---------------------------------------------------------------------------
struct ResIndexRecord
{
	char  mName[24];
	DWORD mOffset;          // +0x18
	DWORD mSize;            // +0x1C
};

//---------------------------------------------------------------------------
// A module record inside block A's blob.
//---------------------------------------------------------------------------
struct ResModuleRecord
{
	char  mName[24];
	DWORD mType;            // +0x18  0 MAIN, 1 MENU, 2 DLG, 3 SPRITE, 4 TEXT, 5 BTN, 6 UNKN
	DWORD mSubTypeId;       // +0x1C
	WORD  mPropCount;       // +0x20
	WORD  mChildCount;      // +0x22
	// WORD keyLen; WORD valLen; char key[keyLen]; char value[valLen];   x mPropCount
	// ResModuleRecord children[mChildCount];
};

//---------------------------------------------------------------------------
// One key/value pair.  Two adjacent std::strings, i.e. 0x38 bytes.
//
// Verified two ways:
//   * 0x48b4a0 reads the key's _Size at property+0x14 and the value's text at
//     property+0x1C, and iterates with an element size of 0x38
//     (ev_c588db39, ev_13395bd3).
//   * 0x48d3e0 pushes the pair it builds with 0x48dfe0 (ev_f28dcb3d).
//---------------------------------------------------------------------------
struct ResProperty
{
	std::string mKey;        // +0x00  (_Bx at +0x04, _Size at +0x14, _Res at +0x18)
	std::string mValue;      // +0x1C  (_Bx at +0x20, _Size at +0x30, _Res at +0x34)
};
typedef char AlexGordon_ResPropertyIs0x38[sizeof(ResProperty) == 0x38 ? 1 : -1];

//===========================================================================
// sObject -- the root of the sXxx toolkit (global namespace, `struct`).
//
// Vtable 0x601494, 17 slots.  EVERY slot was disassembled in Phase 5a; the
// table below gives the address, the body shape and the name used here.  The
// names are behavioural (project rule 9): the binary has no symbols.
//
//   slot  0  0x48fc00  `mov eax,[ecx+0x58]; ret`        -> GetValue()
//   slot  1  0x48fc10  `mov eax,[esp+4]; mov [ecx+0x58],eax; ret 4`
//                                                        -> SetValue(int)
//   slot  2  0x50b9c0  `ret` (empty)                     -> PostLoad()
//   slot  3  0x48fc20  `mov eax,[esp+4]; mov [ecx+0x5c],eax; ret 4`
//                                                        -> SetImage(int)
//   slot  4  0x521650  `ret 4` (empty)                   -> Draw(Graphics*)
//   slot  5  0x521650  `ret 4` (empty)                   -> DrawOverlay(Graphics*)
//   slot  6  0x5215c0  `ret 8` (empty)                   -> MouseMove(int,int)
//   slot  7  0x48fc30  `xor al,al; ret 0xc`              -> MouseDown(,,) = false
//   slot  8  0x48fc30  `xor al,al; ret 0xc`              -> MouseUp(,,)   = false
//   slot  9  0x591080  `ret 0xc`                         -> Scroll(,,)
//   slot 10  0x521650  `ret 4` (empty)                   -> unk_Slot10(int)
//   slot 11  0x521650  `ret 4` (empty)                   -> KeyDown(int)
//   slot 12  0x521650  `ret 4` (empty)                   -> KeyChar(char)
//   slot 13  0x48fc40  `mov al,[esp+4]; mov [ecx+0x54],al; ret 4`
//                                                        -> SetFlag(BYTE)
//   slot 14  0x48fc50  `eax=[ecx+0x48]; if(eax){[eax+0x4c]=ecx; al=1}else al=0`
//                                                        -> AttachToParent()
//   slot 15  0x48fc60  compares mParent with the argument's mParent and, if
//                       they are equal, calls the ARGUMENT's slot 14
//                                                        -> CanAttachTo(sObject*)
//   slot 16  0x5215c0  `ret 8` (empty)                   -> unk_Slot16(int,int)
//
// Evidence: ev_a7c62eaf (slot 0), ev_f15d6a278 (1), ev_f0b9116f5 (2),
// ev_a4446af0d (3), ev_8a49b86b7 (4/5/10/11/12), ev_1b3b7b009 (6/16),
// ev_23850cba7 (7/8), ev_57596d862 (9), ev_4b14846e (13), ev_a02113b29 (14),
// ev_8245184ca (15).  The table bytes: ev_19ad7fdd.
//
// WHO CALLS WHAT
//   * BuildChild (0x48d5a0) calls slot 2 (PostLoad) once per object, at
//     0x48d611..0x48d618: `mov edx,[edi]; mov eax,[edx+0x8]; mov ecx,edi; call eax`
//     (ev_fadca85b).
//   * The property dispatcher (0x48b4a0) calls slot 13 with the literal 1 at
//     0x48b4dd..0x48b4e6, before dispatching on mType (ev_13395bd3).
//   * sObjButton::slot 8 (0x4917f0) calls slot 19 of its own vtable and
//     sObjButton::slot 15/16 call slot 14 of another object (ev_8d2b714,
//     ev_f1beba8, ev_580906b).
//
// Layout (sObject::sObject 0x48fd70, ev_502a8be3; the dispatcher 0x48b4a0):
//   +0x00 vptr
//   +0x04 std::string mName              (_Bx._Buf[0] at +0x08, _Size +0x18,
//                                         _Res +0x1C  ->  string base +0x04)
//   +0x20 int  mX
//   +0x24 int  mY
//   +0x28 int  mWidth
//   +0x2C int  mHeight
//   +0x30 std::vector<ResProperty> mProps  (first +0x34, last +0x38, end +0x3C)
//   +0x40 DWORD mType
//   +0x44 DWORD mSubTypeId
//   +0x48 sObject* mParent
//   +0x4C sObject* mParent2              the second parent link (slot 14)
//   +0x50 sObject* mOwner                the root of the loaded tree
//   +0x54 BYTE  mFlag                    written through vtable slot 13
//   +0x58 DWORD mValue                   returned by vtable slot 0
//   +0x5C DWORD mValue2                  written through vtable slot 3
//
// CORRECTION (Phase 5a): Phase 4c believed +0x20..+0x2C to be a
// `std::vector<sObject*> mChildren`.  It is NOT: the SPRITE branch of the
// dispatcher writes the four INTS _intX/_intY/_intWidth/_intHeight there
// (0x48ba04 `mov [ecx+0x20],eax`, 0x48baa3 +0x24, 0x48bc42 +0x28,
// 0x48bc00 +0x2C) and sText::Draw (0x48de50) assembles them into a Rect
// before calling Font::DrawString (ev_1f31437).  The loader never fills a
// children vector -- the tree is kept in the caller's std::vector (F-056).
//
// sizeof(sObject) == 0x60: sMenu, sDialog and sUnkn are allocated with 0x60
// bytes by the factory (0x4945f0) and add no members of their own [inference
// from F-055].
//---------------------------------------------------------------------------
struct sObject
{
	sObject();                                   // 0x48fd70

	//--- the 17 vtable slots, in order (see the table above) -------------
	virtual DWORD  GetValue();                           // slot  0, 0x48fc00
	virtual void   SetValue(int theValue);               // slot  1, 0x48fc10
	virtual void   PostLoad();                           // slot  2, 0x50b9c0 (empty)
	virtual void   SetImage(int theImageId);             // slot  3, 0x48fc20
	virtual void   Draw(Sexy::Graphics* theGraphics);    // slot  4, 0x521650 (empty)
	virtual void   DrawOverlay(Sexy::Graphics* theGraphics); // slot 5, 0x521650 (empty)
	virtual void   MouseMove(int theX, int theY);        // slot  6, 0x5215c0 (empty)
	virtual bool   MouseDown(int theX, int theY, int theButton); // slot 7, 0x48fc30
	virtual bool   MouseUp(int theX, int theY, int theButton);   // slot 8, 0x48fc30
	virtual void   Scroll(int theAmount, int, int);     // slot  9, 0x591080
	virtual void   unk_Slot10(int);                     // slot 10, 0x521650 (empty)
	virtual void   KeyDown(int theKeyCode);              // slot 11, 0x521650 (empty)
	virtual void   KeyChar(char theChar);                // slot 12, 0x521650 (empty)
	virtual void   SetFlag(BYTE theValue);               // slot 13, 0x48fc40
	virtual bool   AttachToParent();                     // slot 14, 0x48fc50
	virtual bool   CanAttachTo(sObject* theOther);       // slot 15, 0x48fc60
	virtual void   unk_Slot16(int, int);                 // slot 16, 0x5215c0 (empty)

	//--- loader API --------------------------------------------------------
	// 0x48b4a0: ECX = this, EDX = the second argument.  Calls vtable slot 13
	// with 1, then dispatches on mType.  The MAIN (mType == 0) and the
	// SPRITE (mType == 3) branches are reconstructed; MENU/DLG/TEXT/BTN/UNKN
	// are Phase 5b work.
	void ApplyProperties(sObject* theParent);

	// The SPRITE branch of the dispatcher (0x48b8e4..0x48bf31).
	void ApplySpriteProperties();

	// The loader writes the module name with one inlined string::assign
	// (LEA ECX,[EDI+4]; CALL 0x403ad0 at 0x48d5d0).
	void SetName(const char* theName, size_t theLen);

	//--- members -----------------------------------------------------------
	std::string                  mName;         // +0x04
	int                          mX;            // +0x20  _intX
	int                          mY;            // +0x24  _intY
	int                          mWidth;        // +0x28  _intWidth
	int                          mHeight;       // +0x2C  _intHeight
	std::vector<ResProperty>      mProperties;   // +0x30
	DWORD                        mType;         // +0x40
	DWORD                        mSubTypeId;    // +0x44
	sObject*                     mParent;       // +0x48
	sObject*                     mParent2;      // +0x4C
	sObject*                     mOwner;        // +0x50  the root of the tree
	BYTE                         mFlag;         // +0x54
	DWORD                        mValue;        // +0x58
	DWORD                        mValue2;       // +0x5C
};

typedef char AlexGordon_sObjectSize[sizeof(sObject) == 0x60 ? 1 : -1];
typedef char AlexGordon_sObjectNameAt_0x04 [offsetof(sObject, mName)       == 0x04 ? 1 : -1];
typedef char AlexGordon_sObjectXAt_0x20     [offsetof(sObject, mX)          == 0x20 ? 1 : -1];
typedef char AlexGordon_sObjectYAt_0x24     [offsetof(sObject, mY)          == 0x24 ? 1 : -1];
typedef char AlexGordon_sObjectWAt_0x28     [offsetof(sObject, mWidth)      == 0x28 ? 1 : -1];
typedef char AlexGordon_sObjectHAt_0x2C     [offsetof(sObject, mHeight)     == 0x2C ? 1 : -1];
typedef char AlexGordon_sObjectPropsAt_0x30 [offsetof(sObject, mProperties) == 0x30 ? 1 : -1];
typedef char AlexGordon_sObjectTypeAt_0x40  [offsetof(sObject, mType)       == 0x40 ? 1 : -1];
typedef char AlexGordon_sObjectParentAt_0x48[offsetof(sObject, mParent)     == 0x48 ? 1 : -1];
typedef char AlexGordon_sObjectFlagAt_0x54   [offsetof(sObject, mFlag)       == 0x54 ? 1 : -1];
typedef char AlexGordon_sObjectValueAt_0x58  [offsetof(sObject, mValue)      == 0x58 ? 1 : -1];
typedef char AlexGordon_sObjectValue2At_0x5C [offsetof(sObject, mValue2)     == 0x5C ? 1 : -1];

//---------------------------------------------------------------------------
// sMain -- the MAIN_MODULE record ("Arcade"), 0xBC bytes (RTTI `.?AUsMain@@`,
// vtable 0x6014DC = 17 slots, i.e. sObject overrides nothing).
//
// sObject is 0x60 bytes long, so sMain's own members start at +0x60 with no
// gap (Phase 4c believed there were 12 unnamed bytes; that was a consequence
// of the wrong sObject layout, corrected in Phase 5a).
//
// Strings, from the constructor 0x48fb40 (ev_76fab00e):
//   +0x68 _Bx._Buf[0] at +0x6C, _Size at +0x7C, _Res at +0x80
//   +0x84 _Bx._Buf[0] at +0x88, _Size at +0x98, _Res at +0x9C
//   +0xA0 _Bx._Buf[0] at +0xA4, _Size at +0xB4, _Res at +0xB8
// Property -> field map from the dispatcher 0x48b4a0 (F-054).
//---------------------------------------------------------------------------
struct sMain : public sObject
{
	sMain();                                     // 0x48fb40

	int         mXResolution;                    // +0x60  _intXResolution
	int         mYResolution;                    // +0x64  _intYResolution
	std::string mStrNameGame;                    // +0x68  _strNameGame
	std::string mStrVersion;                     // +0x84  _strVersion
	std::string mStrCompany;                     // +0xA0  _strCompany
};

typedef char AlexGordon_sMainSize[sizeof(sMain) == 0xBC ? 1 : -1];

//===========================================================================
// Phase 5 placeholders.
//
// The factory at 0x4945F0 news each module object with a FIXED size and runs
// the class's own constructor.  The sizes are known (F-055, cross-checked
// against the file by tools/parse_dtm.py); the constructors are NOT -- the
// classes themselves are Phase 5 work.
//
// The stubs below therefore reproduce the SIZE and the default constructor
// only.  KNOWN DIFFERENCES from the original, all of them Phase 5 work:
//   * the vtable is sObject's 17 slots, not the class's own table;
//   * the constructor body is empty -- the original constructors (0x490330,
//     0x497810, 0x494560, 0x494D00, 0x494D50, 0x494D90, 0x49D6E0, 0x494DD0,
//     0x491220, 0x491A60, 0x492E40, 0x48FD70, 0x48FB40) are not reproduced;
//   * the real base classes are unknown, so every stub derives from sObject.
//
// Namespaces come from the RTTI type descriptors (F-057): the base toolkit is
// in the GLOBAL namespace, the specialised sprites are in namespace Sexy.
//===========================================================================
#define AlexGordon_Stub(name, size)                                          \
	struct name : public sObject                                              \
	{                                                                         \
		name() {}                                                            \
		BYTE mStubPad[(size) - sizeof(sObject)];                              \
	};                                                                        \
	typedef char AlexGordon_Size_##name[(sizeof(name) == (size)) ? 1 : -1]

AlexGordon_Stub(sMenu,        0x60);
AlexGordon_Stub(sDialog,      0x60);
AlexGordon_Stub(sUnkn,        0x60);
AlexGordon_Stub(sText,        0xB4);
AlexGordon_Stub(sListBox,     0xB8);
AlexGordon_Stub(sEditBox,     0xAC);
AlexGordon_Stub(sObjButton,   0x10C);
AlexGordon_Stub(sObjCheckbox, 0x110);
AlexGordon_Stub(sObjectBar,   0x118);

//---------------------------------------------------------------------------
// sSprite -- the base of the sprite family (global namespace, `struct`).
//
// Vtable 0x601834, 19 slots.  Slots 0..16 are sObject's; slot 4 is overridden
// (0x48dd40) and slots 17 (0x48dd90) and 18 (0x48ddf0) are new.
//
//   slot  4  0x48dd40  if (mFlag && mImage && mDrawCallback) { vtable[17](arg);
//                     mDrawCallback(this, arg); vtable[18](arg); }
//   slot 17  0x48dd90  walks mDrawCallbacks (+0xBC..+0xC0, stride 4) and calls
//                     every entry as (this, arg)
//   slot 18  0x48ddf0  walks mAddCallbacks (+0xD0..+0xD4, stride 4) the same way
//
// Layout (constructor 0x494560, ev_74646148):
//   +0x00..+0x5F  sObject
//   +0x60 Image*  mImage           "_keyImg"   (loaded by 0x48ac50)
//   +0x64 Sexy::Color mColor       "_colorItemSpr" (4 ints: r,g,b,a)
//   +0x74 <framework object>       0x44 bytes, constructor 0x4eb350 -- the
//                                  class is NOT identified (ev_28a2325a)
//   +0xB8 std::vector<sSpriteCallback> mDrawCallbacks (first +0xBC, last +0xC0)
//   +0xC8 sSpriteCallback mDrawCallback   the default one, 0x48a480
//   +0xCC std::vector<sSpriteCallback> mAddCallbacks  (first +0xD0, last +0xD4)
// sizeof(sSprite) == 0xDC  (F-055: the factory allocates exactly 0xDC)
//---------------------------------------------------------------------------
struct sSprite;

typedef void (*sSpriteCallback)(sSprite* theSprite, int theParam);

// The framework object at sSprite+0x74.  Its constructor is 0x4eb350
// (ev_28a2325a): it calls an empty base constructor and then writes
// +0x24 = 1 (byte), +0x25..+0x27 = 0 (bytes) and seven floats at
// +0x28..+0x43 (four zeros, then three 1.0).  The class is NOT identified.
struct SexySpriteTransform
{
	SexySpriteTransform();

	BYTE	unk_00[0x24];
	BYTE	unk_24;			// = 1
	BYTE	unk_25[3];		// = 0
	float	unk_28[4];		// = 0,0,0,0
	float	unk_38[3];		// = 1,1,1
};

struct sSprite : public sObject
{
	sSprite();                                   // 0x494560

	//--- the two new vtable slots -----------------------------------------
	virtual void   DrawCallbacks(int theParam);  // slot 17, 0x48dd90
	virtual void   DrawAddCallbacks(int theParam); // slot 18, 0x48ddf0

	//--- members -----------------------------------------------------------
	Sexy::Image*                     mImage;         // +0x60
	Sexy::Color                     mColor;         // +0x64  (4 ints)
	SexySpriteTransform             mTransform;      // +0x74  (0x44 bytes)
	std::vector<sSpriteCallback>    mDrawCallbacks; // +0xB8
	sSpriteCallback                 mDrawCallback;  // +0xC8
	std::vector<sSpriteCallback>    mAddCallbacks;  // +0xCC
};

typedef char AlexGordon_sSpriteSize[sizeof(sSprite) == 0xDC ? 1 : -1];
typedef char AlexGordon_sSpriteImageAt_0x60 [offsetof(sSprite, mImage)         == 0x60 ? 1 : -1];
typedef char AlexGordon_sSpriteColorAt_0x64 [offsetof(sSprite, mColor)         == 0x64 ? 1 : -1];
typedef char AlexGordon_sSpriteXformAt_0x74 [offsetof(sSprite, mTransform)      == 0x74 ? 1 : -1];
typedef char AlexGordon_sSpriteDrawAt_0xB8  [offsetof(sSprite, mDrawCallbacks) == 0xB8 ? 1 : -1];
typedef char AlexGordon_sSpriteCbAt_0xC8    [offsetof(sSprite, mDrawCallback)  == 0xC8 ? 1 : -1];
typedef char AlexGordon_sSpriteAddAt_0xCC   [offsetof(sSprite, mAddCallbacks)  == 0xCC ? 1 : -1];

//---------------------------------------------------------------------------
// The helpers the SPRITE branch of the property dispatcher calls.
//---------------------------------------------------------------------------

// 0x48ac50 -- loads the image whose block-B key equals theKey.
Sexy::Image* LoadImageByKey(const std::string& theKey);

// The five draw callbacks the SPRITE branch uses.  They are plain game
// functions; Ghidra does not see them as separate procedures, so only their
// addresses are known.  Their bodies are reconstructed in a later phase.
void SpriteCallbackHighlight (sSprite* theSprite, int theParam); // 0x48a430
void SpriteCallbackHighlight2(sSprite* theSprite, int theParam); // 0x48a450
void SpriteCallbackAdd       (sSprite* theSprite, int theParam); // 0x48a460
void SpriteCallbackAdd2      (sSprite* theSprite, int theParam); // 0x48a470
void SpriteCallbackDraw      (sSprite* theSprite, int theParam); // 0x48a480


namespace Sexy
{
	// The specialised sprites derive from sSprite, not from sObject.
#define AlexGordon_StubSprite(name, size)                                   \
	struct name : public sSprite                                            \
	{                                                                         \
		name() {}                                                            \
		BYTE mStubPad[(size) - sizeof(sSprite)];                             \
	};                                                                        \
	typedef char AlexGordon_Size_##name[(sizeof(name) == (size)) ? 1 : -1]

	AlexGordon_StubSprite(sSpriteEyes,       0xF4);
	AlexGordon_StubSprite(sSpriteOblako,     0xF4);
	AlexGordon_StubSprite(sSpriteCaustic,    0x15C);
	AlexGordon_StubSprite(sSpriteWave,        0x120);
	AlexGordon_StubSprite(sSpriteSkew,        0x198);
	AlexGordon_StubSprite(sSpriteLeaf,        0x108);
	AlexGordon_StubSprite(sSpriteWater,       0x10C);
	AlexGordon_StubSprite(sSpriteHorde,       0x100);
	AlexGordon_StubSprite(cParticleInterface, 0x100);
	AlexGordon_StubSprite(cEmitterInterface,  0x27C);
	AlexGordon_StubSprite(cFishArea,          0xE8);
	AlexGordon_StubSprite(cMapArrow,          0xE4);
	AlexGordon_StubSprite(cButtonGlow,        0x104);
	AlexGordon_StubSprite(cAnimSprite,        0xE4);
#undef AlexGordon_StubSprite
}

//---------------------------------------------------------------------------
// Resources.dtm block B -- the IMAGE table.
//
// 170 objects, five properties each: key, path, preload, column, row.
// The reader (0x48a790) builds one 0x48-byte entry per object and appends it
// to the global vector at 0x62F8A0 (ev_acbbe737, ev_7532b066).
//
// The entry builder is 0x48cc30 (ev_7532b066): it walks the object's
// property vector and, for each key, stores the property's VALUE:
//   "key"     -> the string at entry+0x00
//   "path"    -> the string at entry+0x1C
//   "preload" -> a byte at entry+0x38: 1 unless the value is exactly "0"
//   "column"  -> an int at entry+0x3C (atol of the value)
//   "row"     -> an int at entry+0x40 (atol of the value)
// The last four bytes (entry+0x44) are never written.
//
// The game reads the table through 0x48ac50 (the "load an image by key"
// helper the SPRITE branch calls for "_keyImg"), which walks the vector with
// the 0x48-byte stride (ev_931fa25c).
//---------------------------------------------------------------------------
struct ResImageDef
{
	std::string	mKey;			// +0x00  "key"
	std::string	mPath;			// +0x1C  "path"
	BYTE		mPreload;		// +0x38  "preload" != "0"
	BYTE		unk_39[3];		// +0x39
	int			mColumn;		// +0x3C  "column"
	int			mRow;			// +0x40  "row"
	BYTE		unk_44[4];		// +0x44
};
typedef char AlexGordon_ResImageDefIs0x48[sizeof(ResImageDef) == 0x48 ? 1 : -1];

//---------------------------------------------------------------------------
// Resources.dtm block C -- the UI STRING table.
//
// 290 objects, two properties each: key and text (CP1251).
// The reader (0x48d210) builds one 0x38-byte entry per object and appends it
// to the global vector at 0x62F890 (ev_151578da, ev_6fd3a6ee).
//
// The entry builder is 0x48ca80 (ev_6fd3a6ee): it walks the object's property
// vector and stores
//   "key"  -> the string at entry+0x00
//   "text" -> the string at entry+0x1C
// (the "text" literal is at 0x601190).
//
// The game reads the table through 0x48b100 (ev_3f3cc2b6).
//---------------------------------------------------------------------------
struct ResTextDef
{
	std::string	mKey;			// +0x00  "key"
	std::string	mText;			// +0x1C  "text"
};
typedef char AlexGordon_ResTextDefIs0x38[sizeof(ResTextDef) == 0x38 ? 1 : -1];

// The two global tables the readers fill.
extern std::vector<ResImageDef> gResImageDefs;	// 0x62F8A0
extern std::vector<ResTextDef>  gResTextDefs;		// 0x62F890

//===========================================================================
// Loader entry points.
//===========================================================================

// 0x48a5d0 -- returns bool; the GameApp constructor discards the result.
// Opens "data\resources.dtm" (0x60130c) and reads the three blocks.
bool LoadResourcesDtm();

// 0x48d670 -- reads block A: mBlockACount * 32 bytes into a fresh malloc.
bool ReadBlockA(FILE* theFile);

// 0x48a790 -- reads block B (the image table) and fills gResImageDefs.
bool ReadBlockB(FILE* theFile);

// 0x48d210 -- reads block C (the string table) and fills gResTextDefs.
bool ReadBlockC(FILE* theFile);

// 0x48a790 / 0x48d210 -- blocks B and C.
// Reconstructed in Phase 5a: see the ResImageDef / ResTextDef tables above and
// the implementations in ResourceLoader.cpp.
bool ReadBlockB(FILE* theFile);
bool ReadBlockC(FILE* theFile);

// 0x48d6d0 -- finds the block-A entry whose 24-byte name equals theName, reads
// its blob and instantiates the module tree.
//
// theRootList is the CALLER's object list.  The element type is a POINTER
// (0x48e0f0 counts elements with `sar edx,2`, ev_54542bef).  The original is
// a template: the
// GameApp constructor passes `std::vector<sMain*>*` (&mMainModules,
// this+0x684, ev_614bbff1) and CBaseMenu/CBaseDialog pass their own lists
// (0x49f320 / 0x49e890).  Every object the loader creates is appended to that
// list -- it is NOT sObject::mChildren, which this loader never touches.  For
// a MAIN record the loader news an sMain itself and pushes it; for every other
// type it calls BuildChild (ev_b5b30697).
template <class T> bool LoadModuleByName(const std::string& theName, std::vector<T*>* theRootList);

// 0x48d3e0 -- copies a record's key/value pairs into theObject->mProperties
// and returns the number of property bytes consumed.
size_t LoadProperties(sObject* theObject, const ResModuleRecord* theRecord);
size_t LoadProperties(sObject* theObject, const ResModuleRecord* theRecord,
					  const char* thePropsBase);

// 0x48d5a0 -- instantiates one record, fills it in, calls the property
// dispatcher, calls vtable slot 2, appends the object to theRootList and then
// recurses over the record's children.  Returns the number of bytes consumed
// by the record and its whole subtree.
size_t BuildChild(std::vector<sObject*>* theRootList, sObject* theParent,
				  const ResModuleRecord* theRecord, const char* thePropsBase);

// 0x48e0f0 -- theList->push_back(theObject) (inlined, register convention:
// ESI = the list, EBX = the item).  Grows through 0x48e4a0 when full.
template <class T> void PushChild(std::vector<T*>* theList, T* theObject);

// 0x48dfe0 -- theObject->mProperties.push_back(theProp).
void PushProperty(sObject* theObject, const ResProperty& theProp);

// 0x4945f0 -- (type, subType) -> class; returns NULL when the allocation fails.
sObject* CreateModuleObject(const ResModuleRecord* theRecord);

// Module type constants (block A blob; verified in tools/parse_dtm.py).
enum
{
	RES_MODULE_MAIN   = 0,
	RES_MODULE_MENU   = 1,
	RES_MODULE_DLG    = 2,
	RES_MODULE_SPRITE = 3,
	RES_MODULE_TEXT   = 4,
	RES_MODULE_BTN    = 5,
	RES_MODULE_UNKN   = 6
};

#endif // ALEXGORDON_RESOURCELOADER_H