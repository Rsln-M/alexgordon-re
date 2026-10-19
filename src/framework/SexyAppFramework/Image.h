#ifndef __IMAGE_H__
#define __IMAGE_H__

#include "Common.h"
#include "Color.h"
#include "Rect.h"
#include "Point.h"

namespace Sexy
{

struct Span
{
	int						mY;
	int						mX;
	int						mWidth;
};

enum AnimType
{
	AnimType_None,
	AnimType_Once,
	AnimType_PingPong,
	AnimType_Loop
};

struct AnimInfo
{
	AnimType				mAnimType;
	int						mFrameDelay; // 1/100s
	int						mNumCels;
	std::vector<int>		mPerFrameDelay;
	std::vector<int>		mFrameMap;
	int						mTotalAnimTime;

	AnimInfo();
	void SetPerFrameDelay(int theFrame, int theTime);
	void Compute(int theNumCels, int theBeginFrameTime = 0, int theEndFrameTime = 0);

	int GetPerFrameCel(int theTime);
	int GetCel(int theTime);
};

class Graphics;
class SexyMatrix3;
class SysFont;
class TriVertex;

class Image
{
	friend class			Sexy::SysFont;

public:
	bool					mDrawn;
	std::string				mFilePath;
	int						mWidth;
	int						mHeight;

	// for image strips
	int						mNumRows; 
	int						mNumCols;

	// for animations
	AnimInfo				*mAnimInfo;

public:
	Image();
	Image(const Image& theImage);
	virtual ~Image();

	int						GetWidth();
	int						GetHeight();
	int						GetCelWidth();		// returns the width of just 1 cel in a strip of images
	int						GetCelHeight();	// like above but for vertical strips
	int						GetAnimCel(int theTime); // use animinfo to return appropriate cel to draw at the time
	Rect					GetAnimCelRect(int theTime);
	Rect					GetCelRect(int theCel);				// Gets the rectangle for the given cel at the specified row/col 
	Rect					GetCelRect(int theCol, int theRow);	// Same as above, but for an image with both multiple rows and cols
	void					CopyAttributes(Image *from);
	Graphics*				GetGraphics();

	virtual bool			PolyFill3D(const Point theVertices[], int theNumVertices, const Rect *theClipRect, const Color &theColor, int theDrawMode, int tx, int ty, bool convex);

	virtual void			FillRect(const Rect& theRect, const Color& theColor, int theDrawMode);	
	virtual void			DrawRect(const Rect& theRect, const Color& theColor, int theDrawMode);
	virtual void			ClearRect(const Rect& theRect);
	virtual void			DrawLine(double theStartX, double theStartY, double theEndX, double theEndY, const Color& theColor, int theDrawMode);
	virtual void			DrawLineAA(double theStartX, double theStartY, double theEndX, double theEndY, const Color& theColor, int theDrawMode);
	virtual void			FillScanLines(Span* theSpans, int theSpanCount, const Color& theColor, int theDrawMode);
	virtual void			FillScanLinesWithCoverage(Span* theSpans, int theSpanCount, const Color& theColor, int theDrawMode, const BYTE* theCoverage, int theCoverX, int theCoverY, int theCoverWidth, int theCoverHeight);
	virtual void			Blt(Image* theImage, int theX, int theY, const Rect& theSrcRect, const Color& theColor, int theDrawMode);
	virtual void			BltF(Image* theImage, float theX, float theY, const Rect& theSrcRect, const Rect &theClipRect, const Color& theColor, int theDrawMode);
	virtual void			BltRotated(Image* theImage, float theX, float theY, const Rect &theSrcRect, const Rect& theClipRect, const Color& theColor, int theDrawMode, double theRot, float theRotCenterX, float theRotCenterY);
	virtual void			StretchBlt(Image* theImage, const Rect& theDestRect, const Rect& theSrcRect, const Rect& theClipRect, const Color& theColor, int theDrawMode, bool fastStretch);
	virtual void			BltMatrix(Image* theImage, float x, float y, const SexyMatrix3 &theMatrix, const Rect& theClipRect, const Color& theColor, int theDrawMode, const Rect &theSrcRect, bool blend);
	virtual void			BltTrianglesTex(Image *theTexture, const TriVertex theVertices[][3], int theNumTriangles, const Rect& theClipRect, const Color &theColor, int theDrawMode, float tx, float ty, bool blend);

	virtual void			BltMirror(Image* theImage, int theX, int theY, const Rect& theSrcRect, const Color& theColor, int theDrawMode);
	virtual void			StretchBltMirror(Image* theImage, const Rect& theDestRect, const Rect& theSrcRect, const Rect& theClipRect, const Color& theColor, int theDrawMode, bool fastStretch);

	//---------------------------------------------------------------------
	// FORK ADDITION -- vtable slots 17..20 of Sexy::Image.
	//
	// The AlexGordon.exe build of this framework has FOUR EXTRA virtuals
	// here.  Sexy::Image's vtable (0x60592c) has 21 slots; this header
	// declares 17 (slot 0 = ~Image, slots 1..16 = the methods above), so
	// slots 17..20 are additions that exist in no revision of PopCap's
	// SexyAppFramework (checked against b2daf5a = 1.33, b67671a = 1.34 and
	// the working tree).
	//
	// Known facts (Phase 2, NOTES.md F-016/F-017, evidence ev_ea174085,
	// ev_ebdcc17f, ev_d53a9b9d, ev_a0cb3c65):
	//   slot 17 : 14 dwords of arguments including `this`  (base stub RET 0x38)
	//   slot 18 : 12 dwords                            (base stub RET 0x30)
	//   slot 19 :  9 dwords                            (base stub RET 0x24)
	//   slot 20 : 11 dwords                            (base stub RET 0x2c)
	//   base stubs at 0x4d5300 / 0x4d5310 / 0x4d52e0 / 0x4d5320 do nothing.
	//   MemoryImage leaves them as the base stubs; only DDImage implements
	//   them (0x4d2130 / 0x4d21a0 / 0x4d2220 / 0x4d2270), and they are
	//   3D-only (they require D3DInterface::Check3D() == 0x4b8380).
	//
	// The NAMES and the exact parameter lists are UNKNOWN -- the binary has
	// no symbols and the bodies were not reconstructed.  The declarations
	// below therefore use placeholder names and a conservative argument
	// shape that only guarantees the argument count.  They must not be
	// treated as the original interface.
	//
	// Declaration order here is load-bearing: the four virtuals must stay
	// at slots 17..20, i.e. after StretchBltMirror.
	//---------------------------------------------------------------------
	// TODO(NOTES F-016): recover the real names/signatures. See also the
	// TODO in DDImage.h -- DDImage overrides all four.
	virtual void			ForkBlt17(void* a1 = 0, void* a2 = 0, void* a3 = 0, void* a4 = 0, void* a5 = 0, void* a6 = 0, void* a7 = 0, void* a8 = 0, void* a9 = 0, void* a10 = 0, void* a11 = 0, void* a12 = 0, void* a13 = 0);
	virtual void			ForkBlt18(void* a1 = 0, void* a2 = 0, void* a3 = 0, void* a4 = 0, void* a5 = 0, void* a6 = 0, void* a7 = 0, void* a8 = 0, void* a9 = 0, void* a10 = 0, void* a11 = 0);
	virtual void			ForkBlt19(void* a1 = 0, void* a2 = 0, void* a3 = 0, void* a4 = 0, void* a5 = 0, void* a6 = 0, void* a7 = 0, void* a8 = 0);
	virtual void			ForkBlt20(void* a1 = 0, void* a2 = 0, void* a3 = 0, void* a4 = 0, void* a5 = 0, void* a6 = 0, void* a7 = 0, void* a8 = 0, void* a9 = 0, void* a10 = 0);
};

}

#endif //__IMAGE_H__