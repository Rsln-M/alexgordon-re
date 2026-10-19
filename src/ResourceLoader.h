//---------------------------------------------------------------------------
// ResourceLoader.h
//
// The Resources.dtm reader: the game's own resource database, opened by
// GameApp's constructor.
//
// Address map (all from AlexGordon.exe, see recon/phase4_evidence.md):
//   0x48a5d0  LoadResourcesDtm()          open + read the 36-byte header
//   0x48d670  ReadBlockA(FILE*)           module index (29 x 32 bytes)
//   0x48a790  ReadBlockB()                image/string property blocks  [not decompiled]
//   0x48d210  ReadBlockC()                UI-string property block     [not decompiled]
//   0x48d6d0  LoadModuleByName(name,root) load one module by name
//   0x48d3e0  LoadProperties(obj, rec)    read a record's property list
//   0x48d5a0  BuildChild(root,parent,rec) recursive child build
//   0x48e0f0  PushChild(list, child)      inlined std::vector<T*>::push_back
//   0x48dfe0  PushProperty(list, prop)    inlined std::vector<Prop>::push_back
//   0x4945f0  CreateModuleObject(rec)     (type, subType) -> class
//   0x48b4a0  ApplyProperties(obj)        property -> field dispatcher
//---------------------------------------------------------------------------
#ifndef ALEXGORDON_RESOURCELOADER_H
#define ALEXGORDON_RESOURCELOADER_H

#include "SexyPrelude.h"
#include "stubs.h"

//---------------------------------------------------------------------------
// Container helper.
//
// 0x48e0f0 / 0x48dfe0 address a std::vector through a pointer whose _Myfirst is
// at +4, _Mylast at +8 and _Myend at +0xC (ev_54542bef, ev_ad72d2fe). Verified
// three times: GameApp+0x684, sObject+0x20, sObject+0x30. The layout below
// reproduces it exactly so the reconstructed offsets match the binary.
//---------------------------------------------------------------------------
template <class T>
struct ResVector
{
	DWORD mWord_0x00;    // 4-byte word preceding the vector; never read by the loader
	T**   mMyfirst;     // +0x04
	T**   mMylast;      // +0x08
	T**   mMyend;       // +0x0C

	void Init()
	{
		mWord_0x00 = 0;
		mMyfirst = mMylast = mMyend = 0;
	}

	int GetSize() const
	{
		return (int)((mMylast - mMyfirst) >> 2);
	}

	void PushBack(T* theItem);
	void Clear();
};

//---------------------------------------------------------------------------
// Resources.dtm header (36 bytes / 0x24).
//---------------------------------------------------------------------------
struct ResDtmHeader
{
	DWORD mMagic;            // +0x00  "DATA"
	DWORD mUnknown_04;       // +0x04  0
	DWORD mHeaderSize;       // +0x08  0x24
	DWORD mBlockAOffset;     // +0x0C
	DWORD mBlockACount;      // +0x10   number of 32-byte index records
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
	char mName[24];
	DWORD mOffset;
	DWORD mSize;
};

//---------------------------------------------------------------------------
// A module record inside block A's blob.
//---------------------------------------------------------------------------
struct ResModuleRecord
{
	char  mName[24];
	DWORD mType;         // +0x18  0 MAIN, 1 MENU, 2 DLG, 3 SPRITE, 4 TEXT, 5 BTN, 6 UNKN
	DWORD mSubTypeId;    // +0x1C
	WORD  mPropCount;    // +0x20
	WORD  mChildCount;   // +0x22
	// WORD keyLen; WORD valLen; char key[keyLen]; char value[valLen];  x mPropCount
	// ResModuleRecord children[mChildCount];
};

//---------------------------------------------------------------------------
// One key/value pair, 0x38 bytes.
// Access pattern from 0x48b4a0: key._Size read at +0x14, value text read at
// +0x1C and value._Res read at +0x34. With the 0x1C-byte std::string of this
// build (F-051) that is exactly two adjacent std::strings.
//---------------------------------------------------------------------------
struct ResProperty
{
	std::string mKey;      // +0x00  (._Size +0x14, ._Res +0x18)
	std::string mValue;    // +0x1C  (._Size +0x30, ._Res +0x34)
};                        // sizeof == 0x38 (0x1C + 0x1C)

//---------------------------------------------------------------------------
// sObject -- the root of the sXxx toolkit.
//
// Layout (sObject::sObject 0x48fd70, ev_b37cb623; loader 0x48d5a0/0x48d6d0,
// ev_614ae75d / ev_6245b0e4):
//   +0x00 vptr
//   +0x08 std::string mName
//   +0x20 ResVector<sObject>  mChildren      (first at +0x24, last +0x28, end +0x2C)
//   +0x30 ResVector<ResProperty> mProperties (first at +0x34, last +0x38, end +0x3C)
//   +0x40 DWORD mType
//   +0x44 DWORD mSubTypeId
//   +0x48 sObject* mParent
//   +0x4C sObject* mUnknown_4C
//   +0x50 sObject* mRoot
//
// 17 virtuals, vtable at 0x601494. Only the parts Phase 4 needs are declared;
// the toolkit itself is Phase 5.
//---------------------------------------------------------------------------
class sObject
{
public:
	sObject();                                     // 0x48fd70
	virtual ~sObject();

	// Slot 2 of the vtable is 0x50b9c0, an empty stub in this build; it is
	// called once per object right after its properties are applied.
	virtual void PostLoad();

	// 0x48b4a0 -- ECX = this, EDX = second argument. Only the mType == 0
	// (MAIN / sMain) branch is reconstructed; the other branches are Phase 5.
	void ApplyProperties(sObject* theParent);

	void SetName(const char* theName, size_t theLen);   // inlined string::assign

	std::string             mName;
	ResVector<sObject>      mChildren;
	ResVector<ResProperty>  mProperties;
	DWORD                   mType;
	DWORD                   mSubTypeId;
	sObject*                mParent;
	sObject*                mUnknown_4C;
	sObject*                mRoot;
};

//---------------------------------------------------------------------------
// sMain -- the MAIN_MODULE record ("Arcade"), 0xBC bytes.
//---------------------------------------------------------------------------
class sMain : public sObject
{
public:
	sMain();                                       // 0x48fb40

	int         mXResolution;      // +0x60  _intXResolution
	int         mYResolution;      // +0x64  _intYResolution
	std::string mStrNameGame;      // +0x68  _strNameGame
	std::string mStrVersion;       // +0x84  _strVersion
	std::string mStrCompany;       // +0xA0  _strCompany
	// sizeof(sMain) == 0xBC
};

//---------------------------------------------------------------------------
// Loader entry points.
//---------------------------------------------------------------------------

// 0x48a5d0 -- returns bool, but the GameApp constructor ignores the result.
bool LoadResourcesDtm();

// 0x48d670
bool ReadBlockA(FILE* theFile);

// 0x48a790 / 0x48d210 -- block B and block C. Both were identified in Phase 3
// from the file alone (tools/parse_dtm.py) but were NOT decompiled in Phase 4;
// they are pure index tables and nothing in the Phase 4 path calls them beyond
// the success/failure chaining inside 0x48a5d0.
bool ReadBlockB();
bool ReadBlockC();

// 0x48d6d0
bool LoadModuleByName(const std::string& theName, sObject* theRoot);

// 0x48d3e0 -- returns the number of property bytes consumed.
size_t LoadProperties(sObject* theObject, const ResModuleRecord* theRecord);

// 0x48d5a0 -- returns the number of bytes consumed by the record and its subtree.
size_t BuildChild(sObject* theRoot, sObject* theParent,
				  const ResModuleRecord* theRecord, char* thePropsBase);

// 0x4945f0 -- returns NULL if the allocation failed.
sObject* CreateModuleObject(const ResModuleRecord* theRecord);

// 0x48e0f0 (templated on the pointer size)
void PushChild(ResVector<sObject>& theList, sObject* theChild);
// 0x48dfe0
void PushProperty(ResVector<ResProperty>& theList, const ResProperty& theProp);

// Module type constants (block A blob, verified in tools/parse_dtm.py).
enum
{
	RES_MODULE_MAIN  = 0,
	RES_MODULE_MENU  = 1,
	RES_MODULE_DLG   = 2,
	RES_MODULE_SPRITE= 3,
	RES_MODULE_TEXT  = 4,
	RES_MODULE_BTN   = 5,
	RES_MODULE_UNKN  = 6
};

#endif // ALEXGORDON_RESOURCELOADER_H