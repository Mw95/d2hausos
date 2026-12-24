#ifndef MATCHC_D2GFX_IMPORTS_WRAPPERS_H
#define MATCHC_D2GFX_IMPORTS_WRAPPERS_H

#include "D2gfx.imports.h"

#ifndef D2GfxGetDisplayType
#define D2GfxGetDisplayType() \
	((int)((DWORD(__fastcall *)(void))D2gfxOrdinal10003)())
#endif

#ifndef D2GfxGetResolution
#define D2GfxGetResolution() \
	((DWORD(__fastcall *)(void))D2gfxOrdinal10005)()
#endif

#ifndef D2GfxSetPerspectiveAllowed
#define D2GfxSetPerspectiveAllowed(fValue) \
	D2gfxOrdinal10010((DWORD)(fValue))
#endif

#ifndef D2GfxGetPerspective
#define D2GfxGetPerspective() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10012)())
#endif

#ifndef D2GfxGetFlatLighting
#define D2GfxGetFlatLighting() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10018)())
#endif

#ifndef D2gfxWindowUpdateMinimized
#define D2gfxWindowUpdateMinimized() \
	((BOOL)D2gfxOrdinal10028())
#endif

#ifndef D2gfxWindowGetHandle
#define D2gfxWindowGetHandle() \
	((HWND)D2gfxOrdinal10029())
#endif

#ifndef D2gfxWindowPlayCutscene
#define D2gfxWindowPlayCutscene(dwFileName, dwMode, dwTickProc) \
	D2gfxOrdinal10033((DWORD)(dwFileName), (DWORD)(dwMode), (DWORD)(dwTickProc))
#endif

#ifndef D2gfxWindowOpenSmack
#define D2gfxWindowOpenSmack(dwFileName, dwVideo) \
	WindowOpenSmack((DWORD)(dwFileName), (DWORD)(dwVideo))
#endif

#ifndef D2GfxBeginFrame
#define D2GfxBeginFrame() \
	D2gfxOrdinal10048()
#endif

#ifndef D2GfxEndFrameAndPresent
#define D2GfxEndFrameAndPresent() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10049)())
#endif

#ifndef D2gfxScaleDrawDiamond
#define D2gfxScaleDrawDiamond(dwRect, bColor) \
	D2gfxOrdinal10055((DWORD)(dwRect), (DWORD)(bColor))
#endif

#ifndef D2gfxScaleFillSpan
#define D2gfxScaleFillSpan(dwX1, dwY1, dwX2, dwY2, dwColor, dwMode)                                \
	D2gfxOrdinal10059((DWORD)(dwX1), (DWORD)(dwY1), (DWORD)(dwX2), (DWORD)(dwY2), (BYTE)(dwColor), \
		(DWORD)(dwMode))
#endif

#ifndef D2gfxScaleDrawLine
#define D2gfxScaleDrawLine(dwX1, dwY1, dwX2, dwY2, dwColor, dwAlpha)                               \
	D2gfxOrdinal10061((DWORD)(dwX1), (DWORD)(dwY1), (DWORD)(dwX2), (DWORD)(dwY2), (BYTE)(dwColor), \
		(BYTE)(dwAlpha))
#endif

#ifndef D2gfxScaleClearBackBuffer
#define D2gfxScaleClearBackBuffer(dwArg) \
	D2gfxOrdinal10062((DWORD)(dwArg))
#endif

#ifndef D2gfxScaleApply
#define D2gfxScaleApply() \
	D2gfxOrdinal10063()
#endif

#ifndef D2gfxScaleGet
#define D2gfxScaleGet() \
	((int)((DWORD(__fastcall *)(void))D2gfxOrdinal10064)())
#endif

#ifndef D2gfxScaleReset
#define D2gfxScaleReset() \
	D2gfxOrdinal10065()
#endif

#ifndef D2gfxScaleSetPerspectiveCenter
#define D2gfxScaleSetPerspectiveCenter(nX, nY) \
	D2gfxOrdinal10068((DWORD)(nX), (DWORD)(nY))
#endif

#ifndef D2gfxScaleTestPerspectiveRange
#define D2gfxScaleTestPerspectiveRange(nX, nY) \
	((BOOL)D2gfxOrdinal10069((DWORD)(nX), (DWORD)(nY)))
#endif

#ifndef D2gfxScaleProjectPoint
#define D2gfxScaleProjectPoint(dwX, dwY, dwZ, dwScreenX, dwScreenY) \
	D2gfxOrdinal10070((DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwZ), (DWORD)(dwScreenX), (DWORD)(dwScreenY))
#endif

#ifndef D2gfxScaleProjectPointDepth
#define D2gfxScaleProjectPointDepth(dwX, dwY, dwZ, dwScreenX, dwScreenY, dwFar)                         \
	D2gfxOrdinal10071((DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwZ), (DWORD)(dwScreenX), (DWORD)(dwScreenY), \
		(DWORD)(dwFar))
#endif

#ifndef D2gfxScaleSetDebugLightGrid
#define D2gfxScaleSetDebugLightGrid(dwPalette, dwGrid, dwLightX, dwLightY) \
	D2gfxOrdinal10074((DWORD)(dwPalette), (DWORD)(dwGrid), (DWORD)(dwLightX), (DWORD)(dwLightY))
#endif

#ifndef D2gfxScaleDrawCelPerspective
#define D2gfxScaleDrawCelPerspective(dwCelContext, dwX, dwY, dwColor, dwMode, dwBoundary, dwPreMap)         \
	D2gfxOrdinal10075((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwColor), (DWORD)(dwMode), \
		(DWORD)(dwBoundary), (DWORD)(dwPreMap))
#endif

#ifndef D2gfxScaleDrawCel
#define D2gfxScaleDrawCel(dwCelContext, dwX, dwY, dwColor, dwMode, dwPreMap)                            \
	D2gfxOrdinal10076((DWORD)(dwCelContext), (int)(dwX), (int)(dwY), (DWORD)(dwColor), (DWORD)(dwMode), \
		(DWORD)(dwPreMap))
#endif

#ifndef D2gfxScaleDrawCelPalette
#define D2gfxScaleDrawCelPalette(dwCelContext, dwX, dwY, dwColor, dwMode, dwPaletteIndex)                   \
	D2gfxOrdinal10077((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwColor), (DWORD)(dwMode), \
		(DWORD)(dwPaletteIndex))
#endif

#ifndef D2gfxScaleDrawSpriteRows
#define D2gfxScaleDrawSpriteRows(dwCelContext, dwX, dwY, dwFromBottom, dwRows, dwMode)          \
	D2gfxOrdinal10078((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwFromBottom), \
		(DWORD)(dwRows), (DWORD)(dwMode))
#endif

#ifndef D2gfxWindowDrawCelOutline
#define D2gfxWindowDrawCelOutline(dwCelContext, dwX, dwY, dwColor) \
	D2gfxOrdinal10080((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (BYTE)(dwColor))
#endif

#ifndef D2gfxScaleDrawTile
#define D2gfxScaleDrawTile(dwTile, dwVertices, dwX, dwY, dwTileX, dwTileY, dwAlpha, dwBoundaryMode,       \
	dwFilter)                                                                                             \
	D2gfxOrdinal10082((DWORD)(dwTile), (DWORD)(dwVertices), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwTileX), \
		(DWORD)(dwTileY), (BYTE)(dwAlpha), (DWORD)(dwBoundaryMode), (DWORD)(dwFilter))
#endif

#ifndef D2gfxWindowDrawWallOpaque
#define D2gfxWindowDrawWallOpaque(dwTile, dwX, dwY, dwLight, dwBoundaryMode)         \
	D2gfxOrdinal10083((DWORD)(dwTile), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwLight), \
		(DWORD)(dwBoundaryMode))
#endif

#ifndef D2gfxWindowDrawWallAlpha
#define D2gfxWindowDrawWallAlpha(dwTile, dwX, dwY, dwLight, dwBoundaryMode, dwAlpha) \
	D2gfxOrdinal10084((DWORD)(dwTile), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwLight), \
		(DWORD)(dwBoundaryMode), (BYTE)(dwAlpha))
#endif

#ifndef D2gfxWindowDrawWallOneLight
#define D2gfxWindowDrawWallOneLight(dwTile, dwX, dwY, dwLight, dwBoundaryMode)       \
	D2gfxOrdinal10085((DWORD)(dwTile), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwLight), \
		(DWORD)(dwBoundaryMode))
#endif

#ifndef D2GfxGetDisplayTypeRaw
#define D2GfxGetDisplayTypeRaw D2gfxOrdinal10003
#endif
#ifndef D2GfxGetResolutionRaw
#define D2GfxGetResolutionRaw D2gfxOrdinal10005
#endif
#ifndef D2GfxSetPerspectiveAllowedRaw
#define D2GfxSetPerspectiveAllowedRaw D2gfxOrdinal10010
#endif
#ifndef D2GfxGetPerspectiveRaw
#define D2GfxGetPerspectiveRaw D2gfxOrdinal10012
#endif
#ifndef D2GfxGetFlatLightingRaw
#define D2GfxGetFlatLightingRaw D2gfxOrdinal10018
#endif
#ifndef D2gfxWindowUpdateMinimizedRaw
#define D2gfxWindowUpdateMinimizedRaw D2gfxOrdinal10028
#endif
#ifndef D2gfxWindowGetHandleRaw
#define D2gfxWindowGetHandleRaw D2gfxOrdinal10029
#endif
#ifndef D2gfxWindowPlayCutsceneRaw
#define D2gfxWindowPlayCutsceneRaw D2gfxOrdinal10033
#endif
#ifndef D2GfxBeginFrameRaw
#define D2GfxBeginFrameRaw D2gfxOrdinal10048
#endif
#ifndef D2GfxEndFrameAndPresentRaw
#define D2GfxEndFrameAndPresentRaw D2gfxOrdinal10049
#endif
#ifndef D2gfxScaleDrawDiamondRaw
#define D2gfxScaleDrawDiamondRaw D2gfxOrdinal10055
#endif
#ifndef D2gfxScaleFillSpanRaw
#define D2gfxScaleFillSpanRaw D2gfxOrdinal10059
#endif
#ifndef D2gfxScaleDrawLineRaw
#define D2gfxScaleDrawLineRaw D2gfxOrdinal10061
#endif
#ifndef D2gfxScaleClearBackBufferRaw
#define D2gfxScaleClearBackBufferRaw D2gfxOrdinal10062
#endif
#ifndef D2gfxScaleApplyRaw
#define D2gfxScaleApplyRaw D2gfxOrdinal10063
#endif
#ifndef D2gfxScaleGetRaw
#define D2gfxScaleGetRaw D2gfxOrdinal10064
#endif
#ifndef D2gfxScaleResetRaw
#define D2gfxScaleResetRaw D2gfxOrdinal10065
#endif
#ifndef D2gfxScaleSetPerspectiveCenterRaw
#define D2gfxScaleSetPerspectiveCenterRaw D2gfxOrdinal10068
#endif
#ifndef D2gfxScaleTestPerspectiveRangeRaw
#define D2gfxScaleTestPerspectiveRangeRaw D2gfxOrdinal10069
#endif
#ifndef D2gfxScaleProjectPointRaw
#define D2gfxScaleProjectPointRaw D2gfxOrdinal10070
#endif
#ifndef D2gfxScaleProjectPointDepthRaw
#define D2gfxScaleProjectPointDepthRaw D2gfxOrdinal10071
#endif
#ifndef D2gfxScaleSetDebugLightGridRaw
#define D2gfxScaleSetDebugLightGridRaw D2gfxOrdinal10074
#endif
#ifndef D2gfxScaleDrawCelPerspectiveRaw
#define D2gfxScaleDrawCelPerspectiveRaw D2gfxOrdinal10075
#endif
#ifndef D2gfxScaleDrawCelRaw
#define D2gfxScaleDrawCelRaw D2gfxOrdinal10076
#endif
#ifndef D2gfxScaleDrawCelPaletteRaw
#define D2gfxScaleDrawCelPaletteRaw D2gfxOrdinal10077
#endif
#ifndef D2gfxScaleDrawSpriteRowsRaw
#define D2gfxScaleDrawSpriteRowsRaw D2gfxOrdinal10078
#endif
#ifndef D2gfxWindowDrawCelOutlineRaw
#define D2gfxWindowDrawCelOutlineRaw D2gfxOrdinal10080
#endif
#ifndef D2gfxScaleDrawTileRaw
#define D2gfxScaleDrawTileRaw D2gfxOrdinal10082
#endif
#ifndef D2gfxWindowDrawWallOpaqueRaw
#define D2gfxWindowDrawWallOpaqueRaw D2gfxOrdinal10083
#endif
#ifndef D2gfxWindowDrawWallAlphaRaw
#define D2gfxWindowDrawWallAlphaRaw D2gfxOrdinal10084
#endif
#ifndef D2gfxWindowDrawWallOneLightRaw
#define D2gfxWindowDrawWallOneLightRaw D2gfxOrdinal10085
#endif

#endif
