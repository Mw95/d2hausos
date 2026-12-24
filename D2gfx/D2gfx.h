#ifndef D2RE_D2GFX_D2GFX_H
#define D2RE_D2GFX_D2GFX_H

#include <windows.h>
#include <stdarg.h>
#include "Fog.h"

void __cdecl ErrorManagerReport(int nLevel, const char *pszFile, int nLine, const char *pszFormat, ...);
BOOL __fastcall FogIsExpansion(void);

enum EDISPLAYTYPE
{
	DISPLAYTYPE_GDI = 1,
	DISPLAYTYPE_DDRAW = 3,
	DISPLAYTYPE_GLIDE = 4,
	DISPLAYTYPE_OPENGL = 5,
	DISPLAYTYPE_DIRECT3D = 6,
	DISPLAYTYPE_RAVE = 7
};

#define IsDisplayTypeAccelerated(eDispType) ((eDispType) >= DISPLAYTYPE_GLIDE)

struct D2CELCONTEXT;
struct D2CLIPRECT;
struct D2SMACKVIDEO;
struct D2TILE;

struct D2GFXOPTIONS
{
	BOOL fPerspective;
	BOOL fPerspectiveAllowed;
	BOOL fFlatLighting;
	DWORD dwGamma;
	BOOL fVSync;
	BOOL fBlendShadow;
};
struct D2GFXENVINFO
{
	BYTE *pbBlendMode2;
	BYTE *pbBlendMode1;
	BYTE *pbBlendMode0;
	BYTE *apbColorMaps[49];
	BYTE unobserved_0d0[288 - 208];
};

struct D2GFXTILEPART
{
	short sOffsetX;
	short sOffsetY;
	BYTE unobserved_04[2];
	BYTE bColumn;
	BYTE bRow;
	WORD wFlags;
	BYTE unobserved_0a[6];
	BYTE *ptData;
};

struct D2GFXTILE
{
	BYTE unobserved_00[80];
	int nCompCount;
	D2GFXTILEPART *ptCompArray;
};

struct D2GFXLIGHT
{
	BYTE bLight;
	BYTE unobserved_01[11];
};

struct D2GFXBLITTABLE
{
	void(__fastcall *field_00)(BYTE *pbBuffer, int nPitch, DWORD dwHeight, DWORD dwArg2);
	void(__fastcall *field_04)(BYTE *pbData, int nX, int nY);
	void(__fastcall *field_08)(BYTE *pbData, int nX, int nY, BYTE bLight);
	void(__fastcall *field_0c)(D2GFXTILE *ptTile, int nX, int nY, D2GFXLIGHT (*ptLight)[8]);
	void(__fastcall *field_10)(BYTE *pbData, int nX, int nY, int *pnLight);
	void(__fastcall *field_14)(BYTE *pbData, int nX, int nY, BYTE bAlpha);
	void(__fastcall *field_18)(BYTE *pbData, int nX, int nY, int *pnLight, BYTE bAlpha);
};

struct D2GFXRENDERER
{
	BOOL(__fastcall *field_00)(HINSTANCE hInstance);
	DWORD(__fastcall *field_04)(D2GFXOPTIONS *ptOptions, D2GFXBLITTABLE *ptBlitTable);
	void(__stdcall *field_08)(void);
	BOOL(__fastcall *field_0c)(HWND hWnd, int nResolution);
	BOOL(__stdcall *field_10)(void);
	void(__fastcall *field_14)(HWND hWnd, int nResolution, BOOL fMinimized);
	DWORD(__fastcall *field_18)(BOOL fClear, BYTE bRed, BYTE bGreen, BYTE bBlue);
	void(__stdcall *field_1c)(void);
	void(__stdcall *field_20)(void);
	DWORD(__fastcall *field_24)(HWND hWnd, int nResolution);
	DWORD(__fastcall *field_28)(BYTE *pbDest);
	DWORD(__fastcall *field_2c)(DWORD dwFullScreen, BOOL fWindowed);
	BOOL(__fastcall *field_30)(int nOption, int nValue);
	DWORD(__stdcall *field_34)(void);
	DWORD(__fastcall *field_38)(const char *pszFileName, DWORD dwMode, void (__stdcall *pfnTick)(void));
	DWORD(__stdcall *field_3c)(void);
	DWORD(__fastcall *field_40)(const char *pszFileName, D2SMACKVIDEO *ptVideo, BYTE bFlag);
	DWORD(__fastcall *field_44)(D2SMACKVIDEO *ptVideo);
	DWORD(__fastcall *field_48)(D2SMACKVIDEO *ptVideo);
	DWORD(__stdcall *field_4c)(void);
	DWORD(__fastcall *field_50)(int *pnWidth, int *pnHeight);
	void(__fastcall *field_54)(int nScale);
	void(__fastcall *field_58)(DWORD dwGamma);
	DWORD(__stdcall *field_5c)(void);
	void(__fastcall *field_60)(int nX, int nY);
	void(__fastcall *field_64)(int nX, int nY, int nZ, int *pnScreenX, int *pnScreenY);
	void(__fastcall *field_68)(int nX, int nY, int nZ, int *pnScreenX, int *pnScreenY, BOOL fFar);
	DWORD(__stdcall *field_6c)(void);
	DWORD(__fastcall *field_70)(PALETTEENTRY *ptEntries);
	void(__fastcall *field_74)(D2GFXENVINFO *ptEnvInfo);
	void(__fastcall *field_78)(DWORD dwRed, DWORD dwGreen, DWORD dwBlue);
	void(__fastcall *field_7c)(D2TILE *ptTile, DWORD dwVertices, int nX, int nY, DWORD dwTileX, DWORD dwTileY, DWORD dwAlpha, int nBoundaryMode, DWORD dwFilter);
	void(__fastcall *field_80)(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, int nBoundary, const BYTE *pbPreMap);
	DWORD(__fastcall *field_84)(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, const BYTE *pbPreMap);
	void(__fastcall *field_88)(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, int nPreMap);
	void(__fastcall *field_8c)(D2CELCONTEXT *ptCelContext, int nX, int nY, int nFromBottom, int nRows, int nMode);
	void(__fastcall *field_90)(D2CELCONTEXT *ptCelContext, int nX, int nY);
	DWORD(__fastcall *field_94)(D2CELCONTEXT *ptCelContext, int nX, int nY, BYTE bColor);
	void(__fastcall *field_98)(D2CELCONTEXT *ptCelContext, int nX, int nY, const D2CLIPRECT *ptClipRect, int nMode);
	DWORD(__fastcall *field_9c)(D2TILE *ptTile, int nX, int nY, D2GFXLIGHT (*ptLight)[8], int nBoundaryMode);
	DWORD(__fastcall *field_a0)(D2TILE *ptTile, int nX, int nY, D2GFXLIGHT (*ptLight)[8], int nBoundaryMode, DWORD dwAlpha);
	DWORD(__fastcall *field_a4)(D2TILE *ptTile, int nX, int nY, D2GFXLIGHT (*ptLight)[8], int nBoundaryMode);
	void(__fastcall *field_a8)(const RECT *prc, BYTE bColor);
	void(__fastcall *field_ac)(const RECT *prc, BYTE bColor);
	void(__fastcall *field_b0)(RECT *prc, BYTE bColor);
	void(__fastcall *field_b4)(const POINT *ptCenter, BYTE bSize, BYTE bColor);
	void(__fastcall *field_b8)(int nX1, int nY1, int nX2, int nY2, BYTE bColor, int nMode);
	DWORD(__fastcall *field_bc)(int nX1, int nY1, int nX2, int nY2, BYTE bColor, BYTE bAlpha);
	void(__fastcall *field_c0)(int nX1, int nY1, int nX2, int nY2, BYTE bColor, DWORD dwAlpha);
	void(__fastcall *field_c4)(BOOL fAbovePanel);
	void(__fastcall *field_c8)(int nX, int nY, const char *pszFormat, va_list pArgs);
	DWORD(__fastcall *field_cc)(DWORD dwPalette, DWORD dwGrid, DWORD dwLightX, DWORD dwLightY);
	DWORD(__fastcall *field_d0)(int nX, int nY);
	DWORD(__stdcall *field_d4)(void);
};

struct D2GFXSYSTEM
{
	HINSTANCE hInstance;
	WNDPROC pfnWndProc;
	int eDispType;
	DWORD dwWindowed;
	int nResolution;
	HWND hWnd;
};

extern D2GFXOPTIONS gtGfxOptions;
extern DWORD gdwBlitParam;
extern D2GFXRENDERER *gpfnGraphics;
extern D2GFXSYSTEM gtGfxSystem;
extern BOOL gfCriticalError;

void __fastcall CmnSubtileInit(void);
void __fastcall CmnSubtileSetEnv(D2GFXENVINFO *ptEnvInfo);
void __fastcall CmnSubtileSetBuffer(BYTE *pbBuffer, int nPitch, DWORD dwHeight, DWORD dwArg2);
void __fastcall CmnSubtileBlitBlock(BYTE *pbData, int nX, int nY);
void __fastcall CmnSubtileBlitBlockLit(BYTE *pbData, int nX, int nY, BYTE bLight);
void __fastcall CmnSubtileDrawTile(D2GFXTILE *ptTile, int nX, int nY, D2GFXLIGHT (*ptLight)[8]);
void __fastcall CmnSubtileBlitBlockGouraud(BYTE *pbData, int nX, int nY, int *pnLight);
void __fastcall CmnSubtileBlitBlockAlpha(BYTE *pbData, int nX, int nY, BYTE bAlpha);
void __fastcall CmnSubtileBlitBlockGouraudAlpha(BYTE *pbData, int nX, int nY, int *pnLight, BYTE bAlpha);

extern "C" BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved);
void __stdcall D2GfxSetGamma(DWORD dwGamma);
void __fastcall D2GfxLoadGammaContrast(void);
BOOL __fastcall D2GfxQueryRenderer(int nOption, int nValue);

DWORD __stdcall D2GfxScaleSetPalette(PALETTEENTRY *ptEntries);
void __stdcall D2GfxScaleSetEnvInfo(D2GFXENVINFO *ptEnvInfo);

void __fastcall D2GfxWindowHideAppBars(void);
void __fastcall D2GfxWindowShowAppBars(void);

#endif
