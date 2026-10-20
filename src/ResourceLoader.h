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
// Vtable 0x601494, 17 slots (ev_dc8a1952).  Slot map, read from the table:
//
//   slot  0  0x48fc00  returns the DWORD at this+0x58   -- NOT a destructor
//   slot  1  0x48fc10  body not disassembled
//   slot  2  0x50b9c0  empty stub; called once per object by BuildChild
//   slot  3  0x48fc20  body not disassembled
//   slot  4  0x521650  empty stub (ICF-merged with 5, 10, 11, 12)
//   slot  5  0x521650  empty stub
//   slot  6  0x5215c0  empty stub
//   slot  7  0x48fc30  body not disassembled
//   slot  8  0x48fc30  body not disassembled
//   slot  9  0x591080  body not disassembled
//   slot 10  0x521650  empty stub
//   slot 11  0x521650  empty stub
//   slot 12  0x521650  empty stub
//   slot 13  0x48fc40  stores its byte argument at this+0x54; ApplyProperties
//                      calls it with the literal 1 (0x48b4e0)
//   slot 14  0x48fc50  body not disassembled
//   slot 15  0x48fc60  body not disassembled
//   slot 16  0x5215c0  empty stub
//
// Layout (sObject::sObject 0x48fd70, ev_502a8be3):
//   +0x00 vptr
//   +0x04 std::string mName              (_Bx._Buf[0] at +0x08, _Size +0x18,
//                                         _Res +0x1C  ->  string base +0x04)
//   +0x20 std::vector<sObject*> mChildren   (first +0x24, last +0x28, end +0x2C)
//   +0x30 std::vector<ResProperty> mProps  (first +0x34, last +0x38, end +0x3C)
//   +0x40 DWORD mType
//   +0x44 DWORD mSubTypeId
//   +0x48 sObject* mParent
//   +0x4C sObject* mUnk_4C               written only when mParent == NULL
//   +0x50 void*  mRoot                   the caller's list (see LoadModuleByName)
//   +0x54 BYTE  mUnk_54                  written through vtable slot 13
//   +0x58 DWORD mUnk_58                  returned by vtable slot 0
//   +0x5C 4 bytes never written by the ctor
//
// sizeof(sObject) == 0x60: sMenu, sDialog and sUnkn are allocated with 0x60
// bytes by the factory (0x4945f0) and add no members of their own [inference
// from F-055; the loaders never write +0x5C].
//---------------------------------------------------------------------------
struct sObject
{
	sObject();                                   // 0x48fd70

	//--- the 17 vtable slots, in order (see the table above) -------------
	virtual DWORD  Getunk_0x58();               // slot  0, 0x48fc00
	virtual void   unk_Slot01();                // slot  1, 0x48fc10  TODO body
	virtual void   PostLoad();                   // slot  2, 0x50b9c0 (empty)
	virtual void   unk_Slot03();                // slot  3, 0x48fc20  TODO body
	virtual void   unk_Slot04();                // slot  4, 0x521650 (empty)
	virtual void   unk_Slot05();                // slot  5, 0x521650 (empty)
	virtual void   unk_Slot06();                // slot  6, 0x5215c0 (empty)
	virtual void   unk_Slot07();                // slot  7, 0x48fc30  TODO body
	virtual void   unk_Slot08();                // slot  8, 0x48fc30  TODO body
	virtual void   unk_Slot09();                // slot  9, 0x591080  TODO body
	virtual void   unk_Slot10();                // slot 10, 0x521650 (empty)
	virtual void   unk_Slot11();                // slot 11, 0x521650 (empty)
	virtual void   unk_Slot12();                // slot 12, 0x521650 (empty)
	virtual void   Setunk_0x54(BYTE theValue);  // slot 13, 0x48fc40
	virtual void   unk_Slot14();                // slot 14, 0x48fc50  TODO body
	virtual void   unk_Slot15();                // slot 15, 0x48fc60  TODO body
	virtual void   unk_Slot16();                // slot 16, 0x5215c0 (empty)

	//--- loader API --------------------------------------------------------
	// 0x48b4a0: ECX = this, EDX = the second argument.  Calls vtable slot 13
	// with 1, then dispatches on mType.  Only the MAIN (mType == 0) branch is
	// reconstructed; the MENU/DLG/SPRITE/TEXT/BTN/UNKN branches are Phase 5.
	void ApplyProperties(sObject* theParent);

	// The loader writes the module name with one inlined string::assign
	// (LEA ECX,[EDI+4]; CALL 0x403ad0 at 0x48d5d0).
	void SetName(const char* theName, size_t theLen);

	//--- members -----------------------------------------------------------
	std::string                  mName;         // +0x04
	std::vector<sObject*>        mChildren;     // +0x20
	std::vector<ResProperty>      mProperties;   // +0x30
	DWORD                        mType;         // +0x40
	DWORD                        mSubTypeId;    // +0x44
	sObject*                     mParent;       // +0x48
	sObject*                     mUnk_4C;       // +0x4C
	void*                        mRoot;         // +0x50  the caller's object list
	BYTE                         mUnk_54;       // +0x54
	DWORD                        mUnk_58;       // +0x58
	DWORD                        unk_5C;        // +0x5C  never written
};

typedef char AlexGordon_sObjectSize[sizeof(sObject) == 0x60 ? 1 : -1];

//---------------------------------------------------------------------------
// sMain -- the MAIN_MODULE record ("Arcade"), 0xBC bytes (RTTI `.?AUsMain@@`,
// vtable 0x6014DC = 17 slots, i.e. sObject overrides nothing).
//
// sObject ends at +0x60 and the first sMain member observed is the int at
// +0x60, so the 12 bytes between them are either the tail of sObject or
// unnamed sMain members: nothing in 0x48fb40 writes them [unknown].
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

	BYTE        unk_54[12];                     // +0x54 .. +0x5F  [unknown]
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
AlexGordon_Stub(sSprite,      0xDC);
AlexGordon_Stub(sObjButton,   0x10C);
AlexGordon_Stub(sObjCheckbox, 0x110);
AlexGordon_Stub(sObjectBar,   0x118);

namespace Sexy
{
	AlexGordon_Stub(sSpriteEyes,       0xF4);
	AlexGordon_Stub(sSpriteOblako,     0xF4);
	AlexGordon_Stub(sSpriteCaustic,    0x15C);
	AlexGordon_Stub(sSpriteWave,        0x120);
	AlexGordon_Stub(sSpriteSkew,        0x198);
	AlexGordon_Stub(sSpriteLeaf,        0x108);
	AlexGordon_Stub(sSpriteWater,       0x10C);
	AlexGordon_Stub(sSpriteHorde,       0x100);
	AlexGordon_Stub(cParticleInterface, 0x100);
	AlexGordon_Stub(cEmitterInterface,  0x27C);
	AlexGordon_Stub(cFishArea,          0xE8);
	AlexGordon_Stub(cMapArrow,          0xE4);
	AlexGordon_Stub(cButtonGlow,        0x104);
	AlexGordon_Stub(cAnimSprite,        0xE4);
}

//===========================================================================
// Loader entry points.
//===========================================================================

// 0x48a5d0 -- returns bool; the GameApp constructor discards the result.
// Opens "data\resources.dtm" (0x60130c) and reads the three blocks.
bool LoadResourcesDtm();

// 0x48d670 -- reads block A: mBlockACount * 32 bytes into a fresh malloc.
bool ReadBlockA(FILE* theFile);

// 0x48a790 / 0x48d210 -- blocks B and C.
// TODO(Phase 4c): not decompiled.  Phase 3 documented their file layout
// (170 image definitions x 5 properties, 290 CP1251 strings x 2 properties);
// the code that reads them is still unknown and the bodies in
// ResourceLoader.cpp are placeholders that return true unconditionally.
bool ReadBlockB();
bool ReadBlockC();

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