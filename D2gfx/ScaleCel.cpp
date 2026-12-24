#include "D2gfx.h"

void __stdcall D2GfxScaleDrawCelPerspective(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, int nBoundary, const BYTE *pbPreMap)
{
	gpfnGraphics->field_80(ptCelContext, nX, nY, dwColor, nMode, nBoundary, pbPreMap);
}

DWORD __stdcall D2GfxScaleDrawCel(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, const BYTE *pbPreMap)
{
	return gpfnGraphics->field_84(ptCelContext, nX, nY, dwColor, nMode, pbPreMap);
}

void __stdcall D2GfxScaleDrawCelPalette(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, int nPreMap)
{
	gpfnGraphics->field_88(ptCelContext, nX, nY, dwColor, nMode, nPreMap);
}

void __stdcall D2GfxScaleDrawSpriteRows(D2CELCONTEXT *ptCelContext, int nX, int nY, int nFromBottom, int nRows, int nMode)
{
	if (nRows)
		gpfnGraphics->field_8c(ptCelContext, nX, nY, nFromBottom, nRows, nMode);
}

void __stdcall D2GfxScaleDrawSpriteClipped(D2CELCONTEXT *ptCelContext, int nX, int nY, const D2CLIPRECT *ptClipRect, int nMode)
{
	gpfnGraphics->field_98(ptCelContext, nX, nY, ptClipRect, nMode);
}

void __stdcall D2GfxScaleDrawSpriteShadow(D2CELCONTEXT *ptCelContext, int nX, int nY)
{
	gpfnGraphics->field_90(ptCelContext, nX + 2, nY);
}

DWORD __stdcall D2GfxWindowDrawCelOutline(D2CELCONTEXT *ptCelContext, int nX, int nY, BYTE bColor)
{
	return gpfnGraphics->field_94(ptCelContext, nX, nY, bColor);
}

DWORD __stdcall D2GfxWindowWarpBlock(int nX, int nY)
{
	return gpfnGraphics->field_d0(nX, nY);
}
