#ifndef MATCHC_D2GFX_IMPORTS_H
#define MATCHC_D2GFX_IMPORTS_H

#include <windows.h>

struct D2GFXENVINFO;

DWORD __stdcall D2GfxInit(HINSTANCE, WNDPROC, int, DWORD);
void __fastcall D2GfxRelease(void);
BOOL __stdcall D2GfxReturnFalse(DWORD, DWORD, DWORD);
DWORD __fastcall D2GfxGetWindowed(void);
DWORD __stdcall D2GfxCutsceneCloseWindow(int);
DWORD __fastcall D2GfxCutsceneCreateWindow(void);
BOOL __fastcall D2GfxTestDisplayType3D(void);
BOOL __fastcall D2GfxGetPerspectiveAllowed(void);
void __fastcall D2GfxTogglePerspective(void);
void __stdcall D2GfxSetPerspective(BOOL);
void __fastcall D2GfxToggleBlendShadow(void);
BOOL __fastcall D2GfxGetBlendShadow(void);
void __stdcall D2GfxSetBlendShadow(BOOL);
void __fastcall D2GfxToggleFlatLighting(void);
void __stdcall D2GfxSetFlatLighting(BOOL);
void __stdcall D2GfxSetGamma(DWORD);
DWORD __fastcall D2GfxHasGammaControl(void);
void __fastcall D2GfxEnableVSync(void);
DWORD __fastcall D2GfxGetMemoryBudget(void);
void __fastcall D2GfxSetBlitParam(DWORD);
BOOL __stdcall WindowCreate(DWORD, int);
BOOL __fastcall WindowDestroy(void);
void __stdcall WindowRequestMinimize(BOOL);
BOOL __fastcall WindowTestFullScreen(void);
void __stdcall WindowHideCursor(BOOL);
DWORD __stdcall WindowSetResolution(int, BOOL);
DWORD __fastcall WindowIsCutscenePlaying(void);
DWORD __stdcall WindowOpenSmack(DWORD, DWORD, DWORD);
DWORD __stdcall WindowDrawSmackFrame(DWORD);
DWORD __stdcall WindowCloseSmack(DWORD);
void __fastcall WindowHideAppBars(void);
void __fastcall WindowShowAppBars(void);
DWORD __stdcall WindowGetScreenSize(int *, int *);
BOOL __fastcall D2GfxQueryRenderer(int, int);
DWORD __fastcall D2GfxNukeCaches(void);
DWORD __stdcall WindowSetFullScreen(BOOL);
DWORD __stdcall D2GfxReadScreenRgb(DWORD);
BOOL __fastcall D2GfxTestDisplayTypeGlideOrUp(void);
DWORD __stdcall ScaleSetPalette(PALETTEENTRY *);
void __stdcall ScaleSetEnvInfo(D2GFXENVINFO *);
void __stdcall ScaleSetVertexColor(DWORD, DWORD, DWORD);
void __stdcall ScaleDrawFrame(RECT *, BYTE);
void __stdcall ScaleFillRect(DWORD, BYTE);
void __stdcall ScaleFillSquare(DWORD, BYTE, DWORD);
DWORD __stdcall ScaleFillSpanSelect(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
void __fastcall ScaleStepUp(void);
void __fastcall ScaleStepDown(void);
DWORD __fastcall ScaleResetPerspectiveDepth(void);
void __cdecl ScaleDrawText(int, int, const char *, ...);
void __stdcall ScaleDrawSpriteShadow(D2CELCONTEXT *, int, DWORD);
DWORD __stdcall WindowWarpBlock(int, int);

extern "C"
{
	DWORD __fastcall D2gfxOrdinal10003(void);
	DWORD __fastcall D2gfxOrdinal10005(void);
	void __stdcall D2gfxOrdinal10010(DWORD);
	DWORD __fastcall D2gfxOrdinal10012(void);
	DWORD __fastcall D2gfxOrdinal10018(void);
	DWORD __cdecl D2gfxOrdinal10028(...);
	DWORD __fastcall D2gfxOrdinal10029(void);
	DWORD __stdcall D2gfxOrdinal10033(DWORD, DWORD, DWORD);
	DWORD __fastcall D2gfxOrdinal10048(void);
	DWORD __fastcall D2gfxOrdinal10049(void);
	void __stdcall D2gfxOrdinal10055(DWORD, BYTE);
	void __stdcall D2gfxOrdinal10059(DWORD, DWORD, DWORD, DWORD, BYTE, DWORD);
	void __stdcall D2gfxOrdinal10061(DWORD, DWORD, DWORD, DWORD, BYTE, BYTE);
	void __stdcall D2gfxOrdinal10062(DWORD);
	void __fastcall D2gfxOrdinal10063(void);
	DWORD __fastcall D2gfxOrdinal10064(void);
	void __fastcall D2gfxOrdinal10065(void);
	void __stdcall D2gfxOrdinal10068(DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10069(DWORD, DWORD);
	void __stdcall D2gfxOrdinal10070(DWORD, DWORD, DWORD, DWORD, DWORD);
	void __stdcall D2gfxOrdinal10071(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10074(DWORD, DWORD, DWORD, DWORD);
	void __stdcall D2gfxOrdinal10075(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10076(DWORD, int, int, DWORD, DWORD, DWORD);
	void __stdcall D2gfxOrdinal10077(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	void __stdcall D2gfxOrdinal10078(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10080(DWORD, DWORD, DWORD, BYTE);
	void __stdcall D2gfxOrdinal10082(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, BYTE, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10083(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10084(DWORD, DWORD, DWORD, DWORD, DWORD, BYTE);
	DWORD __stdcall D2gfxOrdinal10085(DWORD, DWORD, DWORD, DWORD, DWORD);
}

#endif
