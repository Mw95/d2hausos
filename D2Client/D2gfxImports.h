#ifndef MATCHC_D2GFX_IMPORTS_WRAPPERS_H
#define MATCHC_D2GFX_IMPORTS_WRAPPERS_H

#include "D2gfx.imports.h"

#ifndef D2GfxInit
#define D2GfxInit(hInstance, pfnWndProc, nDisplayType, dwWindowed) \
	D2gfxOrdinal10000((DWORD)(hInstance), (DWORD)(pfnWndProc), (DWORD)(nDisplayType), (DWORD)(dwWindowed))
#endif

#ifndef D2GfxRelease
#define D2GfxRelease() \
	D2gfxOrdinal10001()
#endif

#ifndef D2GfxReturnFalse
#define D2GfxReturnFalse(dwUnused1, dwUnused2, dwUnused3) \
	((BOOL)D2gfxOrdinal10002((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3)))
#endif

#ifndef D2GfxQueryRenderer
#define D2GfxQueryRenderer(nQuery, nValue) \
	((int)D2gfxOrdinal10042((DWORD)(nQuery), (DWORD)(nValue)))
#endif

#ifndef D2GfxGetDisplayType
#define D2GfxGetDisplayType() \
	((int)((DWORD(__fastcall *)(void))D2gfxOrdinal10003)())
#endif

#ifndef D2GfxGetWindowed
#define D2GfxGetWindowed() \
	((DWORD(__fastcall *)(void))D2gfxOrdinal10004)()
#endif

#ifndef D2GfxGetResolution
#define D2GfxGetResolution() \
	((DWORD(__fastcall *)(void))D2gfxOrdinal10005)()
#endif

#ifndef D2GfxCutsceneCloseWindow
#define D2GfxCutsceneCloseWindow(nResolution) \
	D2gfxOrdinal10033((DWORD)(nResolution))
#endif

#ifndef D2GfxCutsceneCreateWindow
#define D2GfxCutsceneCreateWindow() \
	D2gfxOrdinal10032()
#endif

#ifndef D2GfxTestDisplayType3D
#define D2GfxTestDisplayType3D() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10006)())
#endif

#ifndef D2GfxGetPerspectiveAllowed
#define D2GfxGetPerspectiveAllowed() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10007)())
#endif

#ifndef D2GfxSetPerspectiveAllowed
#define D2GfxSetPerspectiveAllowed(fValue) \
	D2gfxOrdinal10008((DWORD)(fValue))
#endif

#ifndef D2GfxTogglePerspective
#define D2GfxTogglePerspective() \
	((void(__fastcall *)(void))D2gfxOrdinal10009)()
#endif

#ifndef D2GfxGetPerspective
#define D2GfxGetPerspective() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10010)())
#endif

#ifndef D2GfxSetPerspective
#define D2GfxSetPerspective(fPerspective) \
	D2gfxOrdinal10011((DWORD)(fPerspective))
#endif

#ifndef D2GfxToggleBlendShadow
#define D2GfxToggleBlendShadow() \
	((void(__fastcall *)(void))D2gfxOrdinal10012)()
#endif

#ifndef D2GfxGetBlendShadow
#define D2GfxGetBlendShadow() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10015Old106)())
#endif

#ifndef D2GfxSetBlendShadow
#define D2GfxSetBlendShadow(fValue) \
	D2gfxOrdinal10014((DWORD)(fValue))
#endif

#ifndef D2GfxToggleFlatLighting
#define D2GfxToggleFlatLighting() \
	((void(__fastcall *)(void))D2gfxOrdinal10015)()
#endif

#ifndef D2GfxGetFlatLighting
#define D2GfxGetFlatLighting() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10016)())
#endif

#ifndef D2GfxSetFlatLighting
#define D2GfxSetFlatLighting(fValue) \
	D2gfxOrdinal10017((DWORD)(fValue))
#endif

#ifndef D2GfxSetGamma
#define D2GfxSetGamma(dwGamma) \
	D2gfxOrdinal10018((DWORD)(dwGamma))
#endif

#ifndef D2GfxHasGammaControl
#define D2GfxHasGammaControl() \
	D2gfxOrdinal10019()
#endif

#ifndef D2GfxEnableVSync
#define D2GfxEnableVSync() \
	((void(__fastcall *)(void))D2gfxOrdinal10020)()
#endif

#ifndef D2GfxGetMemoryBudget
#define D2GfxGetMemoryBudget() \
	D2gfxOrdinal10021()
#endif

#ifndef D2GfxSetBlitParam
#define D2GfxSetBlitParam(dwValue) \
	D2gfxOrdinal10022((DWORD)(dwValue))
#endif

#ifndef D2gfxWindowCreate
#define D2gfxWindowCreate(dwWindowed, nResolution) \
	((BOOL)D2gfxOrdinal10023((DWORD)(dwWindowed), (DWORD)(nResolution)))
#endif

#ifndef D2gfxWindowDestroy
#define D2gfxWindowDestroy() \
	((BOOL)D2gfxOrdinal10024())
#endif

#ifndef D2gfxWindowRequestMinimize
#define D2gfxWindowRequestMinimize(fMinimize) \
	D2gfxOrdinal10025((DWORD)(fMinimize))
#endif

#ifndef D2gfxWindowUpdateMinimized
#define D2gfxWindowUpdateMinimized() \
	((BOOL)D2gfxOrdinal10026())
#endif

#ifndef D2gfxWindowGetHandle
#define D2gfxWindowGetHandle() \
	((HWND)D2gfxOrdinal10027())
#endif

#ifndef D2gfxWindowTestFullScreen
#define D2gfxWindowTestFullScreen() \
	((BOOL)D2gfxOrdinal10028())
#endif

#ifndef D2gfxWindowHideCursor
#define D2gfxWindowHideCursor(fHide) \
	D2gfxOrdinal10029((DWORD)(fHide))
#endif

#ifndef D2gfxWindowSetResolution
#define D2gfxWindowSetResolution(nResolution, fForce) \
	D2gfxOrdinal10030((DWORD)(nResolution), (DWORD)(fForce))
#endif

#ifndef D2gfxWindowPlayCutscene
#define D2gfxWindowPlayCutscene(dwFileName, dwMode, dwTickProc) \
	D2gfxOrdinal10034((DWORD)(dwFileName), (DWORD)(dwMode), (DWORD)(dwTickProc))
#endif

#ifndef D2gfxWindowIsCutscenePlaying
#define D2gfxWindowIsCutscenePlaying() \
	D2gfxOrdinal10035()
#endif

#ifndef D2gfxWindowOpenSmack
#define D2gfxWindowOpenSmack(dwFileName, dwVideo) \
	D2gfxOrdinal10036((DWORD)(dwFileName), (DWORD)(dwVideo))
#endif

#ifndef D2gfxWindowDrawSmackFrame
#define D2gfxWindowDrawSmackFrame(dwArg) \
	D2gfxOrdinal10037((DWORD)(dwArg))
#endif

#ifndef D2gfxWindowCloseSmack
#define D2gfxWindowCloseSmack(dwArg) \
	D2gfxOrdinal10038((DWORD)(dwArg))
#endif

#ifndef D2gfxWindowHideAppBars
#define D2gfxWindowHideAppBars() \
	D2gfxOrdinal10039()
#endif

#ifndef D2gfxWindowShowAppBars
#define D2gfxWindowShowAppBars() \
	D2gfxOrdinal10040()
#endif

#ifndef D2gfxWindowGetScreenSize
#define D2gfxWindowGetScreenSize(dwWidth, dwHeight) \
	D2gfxOrdinal10041((DWORD)(dwWidth), (DWORD)(dwHeight))
#endif

#ifndef D2GfxNukeCaches
#define D2GfxNukeCaches() \
	D2gfxOrdinal10031()
#endif

#ifndef D2gfxWindowSetFullScreen
#define D2gfxWindowSetFullScreen(fFullScreen) \
	D2gfxOrdinal10043((DWORD)(fFullScreen))
#endif

#ifndef D2GfxBeginFrame
#define D2GfxBeginFrame(fClear, bRed, bGreen, bBlue) \
	D2gfxOrdinal10044((DWORD)(fClear), (DWORD)(bRed), (DWORD)(bGreen), (DWORD)(bBlue))
#endif

#ifndef D2GfxEndFrameAndPresent
#define D2GfxEndFrameAndPresent() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10045)())
#endif

#ifndef D2GfxReadScreenRgb
#define D2GfxReadScreenRgb(dwArg) \
	D2gfxOrdinal10046((DWORD)(dwArg))
#endif

#ifndef D2GfxTestDisplayTypeGlideOrUp
#define D2GfxTestDisplayTypeGlideOrUp() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10047)())
#endif

#ifndef D2gfxScaleSetPalette
#define D2gfxScaleSetPalette(ptEntries) \
	D2gfxOrdinal10048((DWORD)(ptEntries))
#endif

#ifndef D2gfxScaleSetEnvInfo
#define D2gfxScaleSetEnvInfo(ptEnvInfo) \
	D2gfxOrdinal10049((DWORD)(ptEnvInfo))
#endif

#ifndef D2gfxScaleSetVertexColor
#define D2gfxScaleSetVertexColor(dwRed, dwGreen, dwBlue) \
	D2gfxOrdinal10050((DWORD)(dwRed), (DWORD)(dwGreen), (DWORD)(dwBlue))
#endif

#ifndef D2gfxScaleDrawDiamond
#define D2gfxScaleDrawDiamond(dwRect, bColor) \
	D2gfxOrdinal10051((DWORD)(dwRect), (DWORD)(bColor))
#endif

#ifndef D2gfxScaleDrawFrame
#define D2gfxScaleDrawFrame(dwRect, bColor) \
	D2gfxOrdinal10052((DWORD)(dwRect), (DWORD)(bColor))
#endif

#ifndef D2gfxScaleFillRect
#define D2gfxScaleFillRect(dwRect, bColor) \
	D2gfxOrdinal10053((DWORD)(dwRect), (DWORD)(bColor))
#endif

#ifndef D2gfxScaleFillSquare
#define D2gfxScaleFillSquare(dwCenter, bSize, dwColor) \
	D2gfxOrdinal10054((DWORD)(dwCenter), (DWORD)(bSize), (DWORD)(dwColor))
#endif

#ifndef D2gfxScaleFillSpan
#define D2gfxScaleFillSpan(dwX1, dwY1, dwX2, dwY2, dwColor, dwMode)                                \
	D2gfxOrdinal10055((DWORD)(dwX1), (DWORD)(dwY1), (DWORD)(dwX2), (DWORD)(dwY2), (BYTE)(dwColor), \
		(DWORD)(dwMode))
#endif

#ifndef D2gfxScaleFillSpanSelect
#define D2gfxScaleFillSpanSelect(dwX1, dwY1, dwX2, dwY2, dwColor, dwAlpha)                          \
	D2gfxOrdinal10056((DWORD)(dwX1), (DWORD)(dwY1), (DWORD)(dwX2), (DWORD)(dwY2), (DWORD)(dwColor), \
		(DWORD)(dwAlpha))
#endif

#ifndef D2gfxScaleDrawLine
#define D2gfxScaleDrawLine(dwX1, dwY1, dwX2, dwY2, dwColor, dwAlpha)                               \
	D2gfxOrdinal10057((DWORD)(dwX1), (DWORD)(dwY1), (DWORD)(dwX2), (DWORD)(dwY2), (BYTE)(dwColor), \
		(BYTE)(dwAlpha))
#endif

#ifndef D2gfxScaleClearBackBuffer
#define D2gfxScaleClearBackBuffer(dwArg) \
	D2gfxOrdinal10058((DWORD)(dwArg))
#endif

#ifndef D2gfxScaleApply
#define D2gfxScaleApply() \
	D2gfxOrdinal10059()
#endif

#ifndef D2gfxScaleGet
#define D2gfxScaleGet() \
	((int)((DWORD(__fastcall *)(void))D2gfxOrdinal10060)())
#endif

#ifndef D2gfxScaleReset
#define D2gfxScaleReset() \
	D2gfxOrdinal10061()
#endif

#ifndef D2gfxScaleStepUp
#define D2gfxScaleStepUp() \
	((void(__fastcall *)(void))D2gfxOrdinal10062)()
#endif

#ifndef D2gfxScaleStepDown
#define D2gfxScaleStepDown() \
	((void(__fastcall *)(void))D2gfxOrdinal10063)()
#endif

#ifndef D2gfxScaleSetPerspectiveCenter
#define D2gfxScaleSetPerspectiveCenter(nX, nY) \
	D2gfxOrdinal10064((DWORD)(nX), (DWORD)(nY))
#endif

#ifndef D2gfxScaleTestPerspectiveRange
#define D2gfxScaleTestPerspectiveRange(nX, nY) \
	((BOOL)D2gfxOrdinal10065((DWORD)(nX), (DWORD)(nY)))
#endif

#ifndef D2gfxScaleProjectPoint
#define D2gfxScaleProjectPoint(dwX, dwY, dwZ, dwScreenX, dwScreenY) \
	D2gfxOrdinal10066((DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwZ), (DWORD)(dwScreenX), (DWORD)(dwScreenY))
#endif

#ifndef D2gfxScaleProjectPointDepth
#define D2gfxScaleProjectPointDepth(dwX, dwY, dwZ, dwScreenX, dwScreenY, dwFar)                         \
	D2gfxOrdinal10067((DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwZ), (DWORD)(dwScreenX), (DWORD)(dwScreenY), \
		(DWORD)(dwFar))
#endif

#ifndef D2gfxScaleResetPerspectiveDepth
#define D2gfxScaleResetPerspectiveDepth() \
	D2gfxOrdinal10068()
#endif

#ifndef D2gfxScaleDrawText
#define D2gfxScaleDrawText \
	D2gfxOrdinal10069
#endif

#ifndef D2gfxScaleSetDebugLightGrid
#define D2gfxScaleSetDebugLightGrid(dwPalette, dwGrid, dwLightX, dwLightY) \
	D2gfxOrdinal10070((DWORD)(dwPalette), (DWORD)(dwGrid), (DWORD)(dwLightX), (DWORD)(dwLightY))
#endif

#ifndef D2gfxScaleDrawCelPerspective
#define D2gfxScaleDrawCelPerspective(dwCelContext, dwX, dwY, dwColor, dwMode, dwBoundary, dwPreMap)         \
	D2gfxOrdinal10071((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwColor), (DWORD)(dwMode), \
		(DWORD)(dwBoundary), (DWORD)(dwPreMap))
#endif

#ifndef D2gfxScaleDrawCel
#define D2gfxScaleDrawCel(dwCelContext, dwX, dwY, dwColor, dwMode, dwPreMap)                            \
	D2gfxOrdinal10072((DWORD)(dwCelContext), (int)(dwX), (int)(dwY), (DWORD)(dwColor), (DWORD)(dwMode), \
		(DWORD)(dwPreMap))
#endif

#ifndef D2gfxScaleDrawCelPalette
#define D2gfxScaleDrawCelPalette(dwCelContext, dwX, dwY, dwColor, dwMode, dwPaletteIndex)                   \
	D2gfxOrdinal10073((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwColor), (DWORD)(dwMode), \
		(DWORD)(dwPaletteIndex))
#endif

#ifndef D2gfxScaleDrawSpriteRows
#define D2gfxScaleDrawSpriteRows(dwCelContext, dwX, dwY, dwFromBottom, dwRows, dwMode)          \
	D2gfxOrdinal10074((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwFromBottom), \
		(DWORD)(dwRows), (DWORD)(dwMode))
#endif

#ifndef D2gfxScaleDrawSpriteShadow
#define D2gfxScaleDrawSpriteShadow(dwCelContext, nX, dwY) \
	D2gfxOrdinal10075((DWORD)(dwCelContext), (DWORD)(nX), (DWORD)(dwY))
#endif

#ifndef D2gfxWindowDrawCelOutline
#define D2gfxWindowDrawCelOutline(dwCelContext, dwX, dwY, dwColor) \
	D2gfxOrdinal10076((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (BYTE)(dwColor))
#endif

#ifndef D2gfxWindowWarpBlock
#define D2gfxWindowWarpBlock(dwX, dwY) \
	D2gfxOrdinal10078((DWORD)(dwX), (DWORD)(dwY))
#endif

#ifndef D2gfxScaleDrawTile
#define D2gfxScaleDrawTile(dwTile, dwVertices, dwX, dwY, dwTileX, dwTileY, dwAlpha, dwBoundaryMode,       \
	dwFilter)                                                                                             \
	D2gfxOrdinal10079((DWORD)(dwTile), (DWORD)(dwVertices), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwTileX), \
		(DWORD)(dwTileY), (BYTE)(dwAlpha), (DWORD)(dwBoundaryMode), (DWORD)(dwFilter))
#endif

#ifndef D2gfxWindowDrawWallOpaque
#define D2gfxWindowDrawWallOpaque(dwTile, dwX, dwY, dwLight, dwBoundaryMode)         \
	D2gfxOrdinal10080((DWORD)(dwTile), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwLight), \
		(DWORD)(dwBoundaryMode))
#endif

#ifndef D2gfxWindowDrawWallAlpha
#define D2gfxWindowDrawWallAlpha(dwTile, dwX, dwY, dwLight, dwBoundaryMode, dwAlpha) \
	D2gfxOrdinal10081((DWORD)(dwTile), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwLight), \
		(DWORD)(dwBoundaryMode), (BYTE)(dwAlpha))
#endif

#ifndef D2gfxWindowDrawWallOneLight
#define D2gfxWindowDrawWallOneLight(dwTile, dwX, dwY, dwLight, dwBoundaryMode)       \
	D2gfxOrdinal10082((DWORD)(dwTile), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwLight), \
		(DWORD)(dwBoundaryMode))
#endif

#ifndef D2GfxInitRaw
#define D2GfxInitRaw D2gfxOrdinal10000
#endif
#ifndef D2GfxReleaseRaw
#define D2GfxReleaseRaw D2gfxOrdinal10001
#endif
#ifndef D2GfxReturnFalseRaw
#define D2GfxReturnFalseRaw D2gfxOrdinal10002
#endif
#ifndef D2GfxGetDisplayTypeRaw
#define D2GfxGetDisplayTypeRaw D2gfxOrdinal10003
#endif
#ifndef D2GfxGetWindowedRaw
#define D2GfxGetWindowedRaw D2gfxOrdinal10004
#endif
#ifndef D2GfxGetResolutionRaw
#define D2GfxGetResolutionRaw D2gfxOrdinal10005
#endif
#ifndef D2GfxCutsceneCloseWindowRaw
#define D2GfxCutsceneCloseWindowRaw D2gfxOrdinal10033
#endif
#ifndef D2GfxCutsceneCreateWindowRaw
#define D2GfxCutsceneCreateWindowRaw D2gfxOrdinal10032
#endif
#ifndef D2GfxTestDisplayType3DRaw
#define D2GfxTestDisplayType3DRaw D2gfxOrdinal10006
#endif
#ifndef D2GfxGetPerspectiveAllowedRaw
#define D2GfxGetPerspectiveAllowedRaw D2gfxOrdinal10007
#endif
#ifndef D2GfxSetPerspectiveAllowedRaw
#define D2GfxSetPerspectiveAllowedRaw D2gfxOrdinal10008
#endif
#ifndef D2GfxTogglePerspectiveRaw
#define D2GfxTogglePerspectiveRaw D2gfxOrdinal10009
#endif
#ifndef D2GfxGetPerspectiveRaw
#define D2GfxGetPerspectiveRaw D2gfxOrdinal10010
#endif
#ifndef D2GfxSetPerspectiveRaw
#define D2GfxSetPerspectiveRaw D2gfxOrdinal10011
#endif
#ifndef D2GfxToggleBlendShadowRaw
#define D2GfxToggleBlendShadowRaw D2gfxOrdinal10012
#endif
#ifndef D2GfxGetBlendShadowRaw
#define D2GfxGetBlendShadowRaw D2gfxOrdinal10015Old106
#endif
#ifndef D2GfxSetBlendShadowRaw
#define D2GfxSetBlendShadowRaw D2gfxOrdinal10014
#endif
#ifndef D2GfxToggleFlatLightingRaw
#define D2GfxToggleFlatLightingRaw D2gfxOrdinal10015
#endif
#ifndef D2GfxGetFlatLightingRaw
#define D2GfxGetFlatLightingRaw D2gfxOrdinal10016
#endif
#ifndef D2GfxSetFlatLightingRaw
#define D2GfxSetFlatLightingRaw D2gfxOrdinal10017
#endif
#ifndef D2GfxSetGammaRaw
#define D2GfxSetGammaRaw D2gfxOrdinal10018
#endif
#ifndef D2GfxHasGammaControlRaw
#define D2GfxHasGammaControlRaw D2gfxOrdinal10019
#endif
#ifndef D2GfxEnableVSyncRaw
#define D2GfxEnableVSyncRaw D2gfxOrdinal10020
#endif
#ifndef D2GfxGetMemoryBudgetRaw
#define D2GfxGetMemoryBudgetRaw D2gfxOrdinal10021
#endif
#ifndef D2GfxSetBlitParamRaw
#define D2GfxSetBlitParamRaw D2gfxOrdinal10022
#endif
#ifndef D2gfxWindowCreateRaw
#define D2gfxWindowCreateRaw D2gfxOrdinal10023
#endif
#ifndef D2gfxWindowDestroyRaw
#define D2gfxWindowDestroyRaw D2gfxOrdinal10024
#endif
#ifndef D2gfxWindowRequestMinimizeRaw
#define D2gfxWindowRequestMinimizeRaw D2gfxOrdinal10025
#endif
#ifndef D2gfxWindowUpdateMinimizedRaw
#define D2gfxWindowUpdateMinimizedRaw D2gfxOrdinal10026
#endif
#ifndef D2gfxWindowGetHandleRaw
#define D2gfxWindowGetHandleRaw D2gfxOrdinal10027
#endif
#ifndef D2gfxWindowTestFullScreenRaw
#define D2gfxWindowTestFullScreenRaw D2gfxOrdinal10028
#endif
#ifndef D2gfxWindowHideCursorRaw
#define D2gfxWindowHideCursorRaw D2gfxOrdinal10029
#endif
#ifndef D2gfxWindowSetResolutionRaw
#define D2gfxWindowSetResolutionRaw D2gfxOrdinal10030
#endif
#ifndef D2gfxWindowPlayCutsceneRaw
#define D2gfxWindowPlayCutsceneRaw D2gfxOrdinal10034
#endif
#ifndef D2gfxWindowIsCutscenePlayingRaw
#define D2gfxWindowIsCutscenePlayingRaw D2gfxOrdinal10035
#endif
#ifndef D2gfxWindowOpenSmackRaw
#define D2gfxWindowOpenSmackRaw D2gfxOrdinal10036
#endif
#ifndef D2gfxWindowDrawSmackFrameRaw
#define D2gfxWindowDrawSmackFrameRaw D2gfxOrdinal10037
#endif
#ifndef D2gfxWindowCloseSmackRaw
#define D2gfxWindowCloseSmackRaw D2gfxOrdinal10038
#endif
#ifndef D2gfxWindowHideAppBarsRaw
#define D2gfxWindowHideAppBarsRaw D2gfxOrdinal10039
#endif
#ifndef D2gfxWindowShowAppBarsRaw
#define D2gfxWindowShowAppBarsRaw D2gfxOrdinal10040
#endif
#ifndef D2gfxWindowGetScreenSizeRaw
#define D2gfxWindowGetScreenSizeRaw D2gfxOrdinal10041
#endif
#ifndef D2GfxQueryRendererRaw
#define D2GfxQueryRendererRaw D2gfxOrdinal10042
#endif
#ifndef D2GfxNukeCachesRaw
#define D2GfxNukeCachesRaw D2gfxOrdinal10031
#endif
#ifndef D2gfxWindowSetFullScreenRaw
#define D2gfxWindowSetFullScreenRaw D2gfxOrdinal10043
#endif
#ifndef D2GfxBeginFrameRaw
#define D2GfxBeginFrameRaw D2gfxOrdinal10044
#endif
#ifndef D2GfxEndFrameAndPresentRaw
#define D2GfxEndFrameAndPresentRaw D2gfxOrdinal10045
#endif
#ifndef D2GfxReadScreenRgbRaw
#define D2GfxReadScreenRgbRaw D2gfxOrdinal10046
#endif
#ifndef D2GfxTestDisplayTypeGlideOrUpRaw
#define D2GfxTestDisplayTypeGlideOrUpRaw D2gfxOrdinal10047
#endif
#ifndef D2gfxScaleSetPaletteRaw
#define D2gfxScaleSetPaletteRaw D2gfxOrdinal10048
#endif
#ifndef D2gfxScaleSetEnvInfoRaw
#define D2gfxScaleSetEnvInfoRaw D2gfxOrdinal10049
#endif
#ifndef D2gfxScaleSetVertexColorRaw
#define D2gfxScaleSetVertexColorRaw D2gfxOrdinal10050
#endif
#ifndef D2gfxScaleDrawDiamondRaw
#define D2gfxScaleDrawDiamondRaw D2gfxOrdinal10051
#endif
#ifndef D2gfxScaleDrawFrameRaw
#define D2gfxScaleDrawFrameRaw D2gfxOrdinal10052
#endif
#ifndef D2gfxScaleFillRectRaw
#define D2gfxScaleFillRectRaw D2gfxOrdinal10053
#endif
#ifndef D2gfxScaleFillSquareRaw
#define D2gfxScaleFillSquareRaw D2gfxOrdinal10054
#endif
#ifndef D2gfxScaleFillSpanRaw
#define D2gfxScaleFillSpanRaw D2gfxOrdinal10055
#endif
#ifndef D2gfxScaleFillSpanSelectRaw
#define D2gfxScaleFillSpanSelectRaw D2gfxOrdinal10056
#endif
#ifndef D2gfxScaleDrawLineRaw
#define D2gfxScaleDrawLineRaw D2gfxOrdinal10057
#endif
#ifndef D2gfxScaleClearBackBufferRaw
#define D2gfxScaleClearBackBufferRaw D2gfxOrdinal10058
#endif
#ifndef D2gfxScaleApplyRaw
#define D2gfxScaleApplyRaw D2gfxOrdinal10059
#endif
#ifndef D2gfxScaleGetRaw
#define D2gfxScaleGetRaw D2gfxOrdinal10060
#endif
#ifndef D2gfxScaleResetRaw
#define D2gfxScaleResetRaw D2gfxOrdinal10061
#endif
#ifndef D2gfxScaleStepUpRaw
#define D2gfxScaleStepUpRaw D2gfxOrdinal10062
#endif
#ifndef D2gfxScaleStepDownRaw
#define D2gfxScaleStepDownRaw D2gfxOrdinal10063
#endif
#ifndef D2gfxScaleSetPerspectiveCenterRaw
#define D2gfxScaleSetPerspectiveCenterRaw D2gfxOrdinal10064
#endif
#ifndef D2gfxScaleTestPerspectiveRangeRaw
#define D2gfxScaleTestPerspectiveRangeRaw D2gfxOrdinal10065
#endif
#ifndef D2gfxScaleProjectPointRaw
#define D2gfxScaleProjectPointRaw D2gfxOrdinal10066
#endif
#ifndef D2gfxScaleProjectPointDepthRaw
#define D2gfxScaleProjectPointDepthRaw D2gfxOrdinal10067
#endif
#ifndef D2gfxScaleResetPerspectiveDepthRaw
#define D2gfxScaleResetPerspectiveDepthRaw D2gfxOrdinal10068
#endif
#ifndef D2gfxScaleDrawTextRaw
#define D2gfxScaleDrawTextRaw D2gfxOrdinal10069
#endif
#ifndef D2gfxScaleSetDebugLightGridRaw
#define D2gfxScaleSetDebugLightGridRaw D2gfxOrdinal10070
#endif
#ifndef D2gfxScaleDrawCelPerspectiveRaw
#define D2gfxScaleDrawCelPerspectiveRaw D2gfxOrdinal10071
#endif
#ifndef D2gfxScaleDrawCelRaw
#define D2gfxScaleDrawCelRaw D2gfxOrdinal10072
#endif
#ifndef D2gfxScaleDrawCelPaletteRaw
#define D2gfxScaleDrawCelPaletteRaw D2gfxOrdinal10073
#endif
#ifndef D2gfxScaleDrawSpriteRowsRaw
#define D2gfxScaleDrawSpriteRowsRaw D2gfxOrdinal10074
#endif
#ifndef D2gfxScaleDrawSpriteShadowRaw
#define D2gfxScaleDrawSpriteShadowRaw D2gfxOrdinal10075
#endif
#ifndef D2gfxWindowDrawCelOutlineRaw
#define D2gfxWindowDrawCelOutlineRaw D2gfxOrdinal10076
#endif
#ifndef D2gfxWindowWarpBlockRaw
#define D2gfxWindowWarpBlockRaw D2gfxOrdinal10078
#endif
#ifndef D2gfxScaleDrawTileRaw
#define D2gfxScaleDrawTileRaw D2gfxOrdinal10079
#endif
#ifndef D2gfxWindowDrawWallOpaqueRaw
#define D2gfxWindowDrawWallOpaqueRaw D2gfxOrdinal10080
#endif
#ifndef D2gfxWindowDrawWallAlphaRaw
#define D2gfxWindowDrawWallAlphaRaw D2gfxOrdinal10081
#endif
#ifndef D2gfxWindowDrawWallOneLightRaw
#define D2gfxWindowDrawWallOneLightRaw D2gfxOrdinal10082
#endif

#endif
