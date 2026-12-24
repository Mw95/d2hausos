#include "D2gfx.h"

DWORD __stdcall D2GfxBeginFrame(BOOL fClear, BYTE bRed, BYTE bGreen, BYTE bBlue)
{
	return gpfnGraphics->field_18(fClear, bRed, bGreen, bBlue);
}

BOOL __fastcall D2GfxEndFrameAndPresent(void)
{
	gpfnGraphics->field_1c();
	gpfnGraphics->field_20();
	return TRUE;
}

DWORD __stdcall D2GfxReadScreenRgb(BYTE *pbDest)
{
	return gpfnGraphics->field_28(pbDest);
}

BOOL __fastcall D2GfxTestDisplayTypeGlideOrUp(void)
{
	return gtGfxSystem.eDispType >= DISPLAYTYPE_GLIDE;
}

void __stdcall D2GfxScaleDrawDiamond(const RECT *prc, BYTE bColor)
{
	gpfnGraphics->field_a8(prc, bColor);
}

void __stdcall D2GfxScaleDrawFrame(const RECT *prc, BYTE bColor)
{
	gpfnGraphics->field_ac(prc, bColor);
}

void __stdcall D2GfxScaleFillRect(RECT *prc, BYTE bColor)
{
	gpfnGraphics->field_b0(prc, bColor);
}

void __stdcall D2GfxScaleFillSquare(const POINT *ptCenter, BYTE bSize, BYTE bColor)
{
	gpfnGraphics->field_b4(ptCenter, bSize, bColor);
}

void __stdcall D2GfxScaleFillSpan(int nX1, int nY1, int nX2, int nY2, BYTE bColor, int nMode)
{
	if (nX2 < nX1 || nY2 < nY1)
		return;
	gpfnGraphics->field_b8(nX1, nY1, nX2, nY2, bColor, nMode);
}

void __stdcall D2GfxScaleFillSpanSelect(int nX1, int nY1, int nX2, int nY2, BYTE bColor, BYTE bAlpha)
{
	if (nX2 < nX1 || nY2 < nY1)
		return;
	gpfnGraphics->field_bc(nX1, nY1, nX2, nY2, bColor, bAlpha);
}

void __stdcall D2GfxScaleDrawLine(int nX1, int nY1, int nX2, int nY2, BYTE bColor, DWORD dwAlpha)
{
	gpfnGraphics->field_c0(nX1, nY1, nX2, nY2, bColor, dwAlpha);
}

void __stdcall D2GfxScaleClearBackBuffer(BOOL fAbovePanel)
{
	gpfnGraphics->field_c4(fAbovePanel);
}

void __stdcall D2GfxScaleDrawTile(D2TILE *ptTile, DWORD dwVertices, int nX, int nY, DWORD dwTileX, DWORD dwTileY, DWORD dwAlpha, int nBoundaryMode, DWORD dwFilter)
{
	gpfnGraphics->field_7c(ptTile, dwVertices, nX, nY, dwTileX, dwTileY, dwAlpha, nBoundaryMode, dwFilter);
}
