#include "D2gfx.h"

DWORD __stdcall D2GfxWindowDrawWallOpaque(D2TILE *ptTile, int nX, int nY, D2GFXLIGHT (*ptLight)[8], int nBoundaryMode)
{
	return gpfnGraphics->field_9c(ptTile, nX, nY, ptLight, nBoundaryMode);
}

DWORD __stdcall D2GfxWindowDrawWallAlpha(D2TILE *ptTile, int nX, int nY, D2GFXLIGHT (*ptLight)[8], int nBoundaryMode, DWORD dwAlpha)
{
	return gpfnGraphics->field_a0(ptTile, nX, nY, ptLight, nBoundaryMode, dwAlpha);
}

DWORD __stdcall D2GfxWindowDrawWallOneLight(D2TILE *ptTile, int nX, int nY, D2GFXLIGHT (*ptLight)[8], int nBoundaryMode)
{
	return gpfnGraphics->field_a4(ptTile, nX, nY, ptLight, nBoundaryMode);
}
