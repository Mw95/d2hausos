#define D2_THIS_FILE "C:\\D2\\3rdParty\\STORM\\SOURCE\\SDRAW.CPP"
#include "Storm.h"
#include <commdlg.h>

#define SMEM_ZERO			8

#define DRAW_SCHEME_PRIMARY		1
#define DRAW_SCHEME_FLIP		2
#define DRAW_SCHEME_SYSTEM		3
#define DRAW_SURFACES			4
#define DRAW_SLOT_PRIMARY		0
#define DRAW_SLOT_BACK			1
#define DRAW_SLOT_SYSTEM		2
#define DRAW_SLOT_ALTERNATE		3

#define DRAW_SURFACELOST		((HRESULT)0x887601C2)
#define DRAW_STILLDRAWING		((HRESULT)0x8876021C)

#define DRAW_COLOR_INDEX0		16777216

struct DRAWSURFACE;
struct DRAWPALETTE;

struct DRAWSURFDESC
{
	DWORD		dwSize;
	DWORD		field_04;
	DWORD		dwHeight;
	DWORD		dwWidth;
	int			nPitch;
	DWORD		field_14;
	DWORD		field_18[3];
	BYTE		*pbBits;
	DWORD		field_28[16];
	DWORD		field_68;
};

struct DRAWCAPS
{
	DWORD		dwSize;
	DWORD		field_04;
	DWORD		field_08[41];
	DWORD		field_AC;
	DWORD		field_B0[51];
};

struct DRAWSCAPS
{
	DWORD		field_00;
};

struct DRAWOBJECT;
struct DRAWOBJECTVTBL
{
	void		*field_00[2];
	ULONG		(__stdcall *pfnRelease)(DRAWOBJECT *ptThis);
	void		*field_0C[2];
	HRESULT		(__stdcall *pfnCreatePalette)(DRAWOBJECT *ptThis, DWORD dwFlags, PALETTEENTRY *ptEntries,
		DRAWPALETTE **pptPalette, void *pUnused);
	HRESULT		(__stdcall *pfnCreateSurface)(DRAWOBJECT *ptThis, DRAWSURFDESC *ptDesc,
		DRAWSURFACE **pptSurface, void *pUnused);
	void		*field_1C[4];
	HRESULT		(__stdcall *pfnGetCaps)(DRAWOBJECT *ptThis, DRAWCAPS *ptCaps,
		DRAWCAPS *ptHelCaps);
	void		*field_30[2];
	HRESULT		(__stdcall *pfnGetGDISurface)(DRAWOBJECT *ptThis, DRAWSURFACE **pptSurface);
	void		*field_3C[2];
	HRESULT		(__stdcall *pfnGetVerticalBlankStatus)(DRAWOBJECT *ptThis, BOOL *pfInBlank);
	void		*field_48[2];
	HRESULT		(__stdcall *pfnSetCooperativeLevel)(DRAWOBJECT *ptThis, HWND hWnd, DWORD dwFlags);
	HRESULT		(__stdcall *pfnSetDisplayMode)(DRAWOBJECT *ptThis, DWORD dwWidth, DWORD dwHeight,
		DWORD dwBitDepth);
	HRESULT		(__stdcall *pfnWaitForVerticalBlank)(DRAWOBJECT *ptThis, DWORD dwFlags,
		HANDLE hEvent);
};

struct DRAWOBJECT
{
	DRAWOBJECTVTBL	*lpVtbl;
};

struct DRAWSURFACEVTBL
{
	void		*field_00[2];
	ULONG		(__stdcall *pfnRelease)(DRAWSURFACE *ptThis);
	void		*field_0C[2];
	HRESULT		(__stdcall *pfnBlt)(DRAWSURFACE *ptThis, RECT *prcDest, DRAWSURFACE *ptSource,
		RECT *prcSource, DWORD dwFlags, void *ptFx);
	void		*field_18[5];
	HRESULT		(__stdcall *pfnFlip)(DRAWSURFACE *ptThis, DRAWSURFACE *ptTarget, DWORD dwFlags);
	HRESULT		(__stdcall *pfnGetAttachedSurface)(DRAWSURFACE *ptThis, DRAWSCAPS *ptCaps,
		DRAWSURFACE **pptSurface);
	void		*field_34[12];
	HRESULT		(__stdcall *pfnLock)(DRAWSURFACE *ptThis, RECT *prc, DRAWSURFDESC *ptDesc, DWORD dwFlags,
		HANDLE hEvent);
	void		*field_68;
	HRESULT		(__stdcall *pfnRestore)(DRAWSURFACE *ptThis);
	void		*field_70[3];
	HRESULT		(__stdcall *pfnSetPalette)(DRAWSURFACE *ptThis, DRAWPALETTE *ptPalette);
	HRESULT		(__stdcall *pfnUnlock)(DRAWSURFACE *ptThis, void *pBits);
};

struct DRAWSURFACE
{
	DRAWSURFACEVTBL	*lpVtbl;
};

struct DRAWPALETTEVTBL
{
	void		*field_00[2];
	ULONG		(__stdcall *pfnRelease)(DRAWPALETTE *ptThis);
	void		*field_0C;
	HRESULT		(__stdcall *pfnGetEntries)(DRAWPALETTE *ptThis, DWORD dwFlags, DWORD dwBase, DWORD dwCount,
		PALETTEENTRY *ptEntries);
	void		*field_14;
	HRESULT		(__stdcall *pfnSetEntries)(DRAWPALETTE *ptThis, DWORD dwFlags, DWORD dwBase, DWORD dwCount,
		PALETTEENTRY *ptEntries);
};

struct DRAWPALETTE
{
	DRAWPALETTEVTBL	*lpVtbl;
};

struct DRAWLOGPALETTE
{
	WORD			wVersion;
	WORD			wNumEntries;
	PALETTEENTRY	atEntries[256];
};

typedef HRESULT (__stdcall *PFNDRAWCREATE)(void *pGuid, DRAWOBJECT **pptObject,
	void *pUnused);

static int sgnDrawBitDepth = 8;
static SIZE sgtDrawSize = { 640, 480 };

typedef PALETTEENTRY DRAWENTRIES[256];
typedef DRAWSURFACE *DRAWSURFACES[DRAW_SURFACES];

struct DRAWBLOCK
{
	BOOL		fDrawDeviceBlt;
	BOOL		fDrawCreated;
	BOOL		fDrawOwnsPalette;
	HCURSOR		hDrawCursor;
	BOOL		fDrawGdiShowing;
	HWND		hDrawWindow;
	HPALETTE	hDrawPalette;
	HMODULE		hDrawLibrary;
	DRAWOBJECT	*lpDraw;
	DRAWPALETTE	*lpDrawPalette;
	DRAWENTRIES	tDrawEntries;
	BOOL		fDrawAlternateLocked;
	BYTE		field_42C[4];
	RECT		rcDrawLocked;
	DRAWSURFACES	lpDrawSurfaces;
	BOOL		fDrawWindowModeRead;
	DWORD		dwDrawWindowMode;
};
static DRAWBLOCK sgtDrawBlock;
#define sgfDrawDeviceBlt	(sgtDrawBlock.fDrawDeviceBlt)
#define sgfDrawCreated	(sgtDrawBlock.fDrawCreated)
#define sgfDrawOwnsPalette	(sgtDrawBlock.fDrawOwnsPalette)
#define sghDrawCursor	(sgtDrawBlock.hDrawCursor)
#define sgfDrawGdiShowing	(sgtDrawBlock.fDrawGdiShowing)
#define sghDrawWindow	(sgtDrawBlock.hDrawWindow)
#define sghDrawPalette	(sgtDrawBlock.hDrawPalette)
#define sghDrawLibrary	(sgtDrawBlock.hDrawLibrary)
#define sglpDraw	(sgtDrawBlock.lpDraw)
#define sglpDrawPalette	(sgtDrawBlock.lpDrawPalette)
#define sgtDrawEntries	(sgtDrawBlock.tDrawEntries)
#define sgfDrawAlternateLocked	(sgtDrawBlock.fDrawAlternateLocked)
#define sgrcDrawLocked	(sgtDrawBlock.rcDrawLocked)
#define sglpDrawSurfaces	(sgtDrawBlock.lpDrawSurfaces)
#define sgfDrawWindowModeRead	(sgtDrawBlock.fDrawWindowModeRead)
#define sgdwDrawWindowMode	(sgtDrawBlock.dwDrawWindowMode)

BOOL __fastcall SDrawWindowMode(void);
void __fastcall SDrawCreateGdiPalette(void);
void __stdcall SDrawOnDestroy(void *pData);
void __stdcall SDrawOnPaletteChanged(void *pData);
void __stdcall SDrawOnQueryNewPalette(void *pData);
void __stdcall SDrawOnSnapshot(void *pData);
void __fastcall SDrawSetPaletteFlags(void);
BOOL __stdcall SDrawCaptureScreen(const char *pszName);
BOOL __stdcall SDrawClearSurface(int nSurface);
BOOL __cdecl SDrawDestroy(void);
BOOL __cdecl SDrawFlipPage(void);
HWND __stdcall SDrawGetFrameWindow(HWND *phWnd);
BOOL __stdcall SDrawGetScreenSize(int *pnWidth, int *pnHeight, int *pnBitDepth);
BOOL __stdcall SDrawLockSurface(int nSurface, RECT *prc, BYTE **ppbBits, int *pnPitch,
	DWORD dwFlags);
BOOL __cdecl SDrawRealizePalette(void);
BOOL __stdcall SDrawSelectGdiSurface(BOOL fGdi, BOOL fCopy);
BOOL __stdcall SDrawUnlockSurface(int nSurface, BYTE *pbBits, DWORD dwRects,
	RECT *prcRects);

BOOL __stdcall SDrawInitialize(HINSTANCE hInstance, const char *pszClass, const char *pszTitle,
	WNDPROC pfnWndProc, int nScheme, int nWidth, int nHeight, int nBitDepth)
{
	PFNDRAWCREATE pfnCreate;
	int nCursorWidth;
	int nCursorHeight;
	int nMaskSize;
	BYTE *pbAnd;
	BYTE *pbXor;
	WNDCLASSA tClass;
	DWORD dwExStyle;
	int nWindowWidth;
	int nWindowHeight;
	HWND hWnd;
	DRAWCAPS tCaps;
	DRAWSURFDESC tDesc;
	DRAWSURFDESC tLock;
	HRESULT hResult;
	BOOL fPrimary;
	HDC hDC;
	int i;

	VALIDATEBEGIN;
	VALIDATE(hInstance != NULL);
	VALIDATE(pszClass != NULL);
	VALIDATE(*pszClass);
	VALIDATE(pszTitle != NULL);
	VALIDATE(nScheme > 0);
	VALIDATE(nScheme <= DRAW_SCHEME_SYSTEM);
	VALIDATEEND;
	sgfDrawCreated = TRUE;
	sgfDrawGdiShowing = FALSE;
	if (sghDrawLibrary || (sghDrawLibrary = LoadLibraryA("ddraw.dll")) != NULL)
	{
		pfnCreate = (PFNDRAWCREATE)GetProcAddress(sghDrawLibrary, "DirectDrawCreate");
		if (pfnCreate)
			pfnCreate(NULL, &sglpDraw, NULL);
	}
	if (!sglpDraw)
	{
		MessageBoxA(GetActiveWindow(), "DirectDraw services are not available.  You must install Microsoft "
			"DirectX version 2.0 or higher.  If you have difficulty installing or using Microsoft DirectX on "
			"your computer, please contact Microsoft Product Support Services.", pszTitle,
			MB_ICONHAND | MB_SETFOREGROUND);
		return FALSE;
	}
	if (!sghDrawCursor)
	{
		nCursorWidth = GetSystemMetrics(SM_CXCURSOR);
		nCursorHeight = GetSystemMetrics(SM_CYCURSOR);
		nMaskSize = (nCursorWidth + 31) / 32 * nCursorHeight * 4;
#line 183
		pbAnd = (BYTE *)SMemAlloc(nMaskSize, D2_THIS_FILE, __LINE__, 0);
#line 184
		pbXor = (BYTE *)SMemAlloc(nMaskSize, D2_THIS_FILE, __LINE__, SMEM_ZERO);
		SMemFill(pbAnd, nMaskSize, 255);
		sghDrawCursor = CreateCursor(hInstance, 0, 0, nCursorWidth, nCursorHeight, pbAnd, pbXor);
#line 193
		SMemFree(pbAnd, D2_THIS_FILE, __LINE__, 0);
#line 194
		SMemFree(pbXor, D2_THIS_FILE, __LINE__, 0);
	}
	SMemZero(&tClass, sizeof(tClass));
	tClass.lpfnWndProc = pfnWndProc ? pfnWndProc : SMsgGetDefWindowProc(0);
	tClass.hInstance = hInstance;
	tClass.hIcon = LoadIconA(NULL, IDI_APPLICATION);
	tClass.hCursor = sghDrawCursor;
	tClass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	tClass.lpszClassName = pszClass;
	RegisterClassA(&tClass);
	if (SDrawWindowMode())
	{
		dwExStyle = 0;
		nWindowWidth = nWidth;
		nWindowHeight = nHeight;
	}
	else
	{
		dwExStyle = WS_EX_TOPMOST;
		nWindowWidth = GetSystemMetrics(SM_CXSCREEN);
		nWindowHeight = GetSystemMetrics(SM_CYSCREEN);
	}
	sghDrawWindow = CreateWindowExA(dwExStyle, pszClass, pszTitle, WS_POPUP | WS_VISIBLE, 0, 0, nWindowWidth,
		nWindowHeight, NULL, NULL, hInstance, NULL);
	if (!sghDrawWindow)
	{
		SDrawDestroy();
		return FALSE;
	}
	hWnd = sghDrawWindow;
	SDrawSetWindow(hWnd);
	SMsgRegisterMessage(sghDrawWindow, WM_DESTROY, SDrawOnDestroy);
	SMsgRegisterMessage(sghDrawWindow, WM_PALETTECHANGED, SDrawOnPaletteChanged);
	SMsgRegisterMessage(sghDrawWindow, WM_QUERYNEWPALETTE, SDrawOnQueryNewPalette);
	SMsgRegisterKeyUp(sghDrawWindow, VK_SNAPSHOT, SDrawOnSnapshot);
	SMsgPushRegisterState(sghDrawWindow);
	if (sglpDraw)
	{
		if (SDrawWindowMode())
			sglpDraw->lpVtbl->pfnSetCooperativeLevel(sglpDraw, sghDrawWindow, 8);
		else
		{
			sglpDraw->lpVtbl->pfnSetCooperativeLevel(sglpDraw, sghDrawWindow, 17);
			sglpDraw->lpVtbl->pfnSetDisplayMode(sglpDraw, nWidth, nHeight, nBitDepth);
		}
		sgnDrawBitDepth = nBitDepth;
		sgtDrawSize.cx = nWidth;
		sgtDrawSize.cy = nHeight;
	}
	sgfDrawDeviceBlt = FALSE;
	SMemZero(&tCaps, sizeof(tCaps));
	tCaps.dwSize = sizeof(tCaps);
	if (!sglpDraw->lpVtbl->pfnGetCaps(sglpDraw, &tCaps, NULL) && (tCaps.field_04 & 0x80000000)
		&& (tCaps.field_AC & 128))
		sgfDrawDeviceBlt = TRUE;
	SMemZero(&tDesc, sizeof(tDesc));
	tDesc.dwSize = sizeof(tDesc);
	tDesc.field_04 = 1;
	tDesc.field_68 = 512;
	if (nScheme == DRAW_SCHEME_FLIP)
	{
		tDesc.field_04 = 33;
		tDesc.field_14 = 1;
		tDesc.field_68 = 536;
	}
	for (;;)
	{
		if (sglpDraw->lpVtbl->pfnCreateSurface(sglpDraw, &tDesc, &sglpDrawSurfaces[DRAW_SLOT_PRIMARY], NULL))
		{
			SDrawDestroy();
			DestroyWindow(hWnd);
			return FALSE;
		}
		if (nScheme == DRAW_SCHEME_FLIP)
		{
			DRAWSCAPS tAttached;

			SMemZero(&tAttached, sizeof(tAttached));
			tAttached.field_00 = 4;
			if (sglpDrawSurfaces[DRAW_SLOT_PRIMARY])
				sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnGetAttachedSurface(
					sglpDrawSurfaces[DRAW_SLOT_PRIMARY], &tAttached, &sglpDrawSurfaces[DRAW_SLOT_BACK]);
		}
		else if (nScheme == DRAW_SCHEME_SYSTEM)
		{
			SMemZero(&tDesc, sizeof(tDesc));
			tDesc.dwSize = sizeof(tDesc);
			tDesc.field_04 = 7;
			tDesc.field_68 = 2112;
			tDesc.dwHeight = nHeight;
			tDesc.dwWidth = nWidth;
			sglpDraw->lpVtbl->pfnCreateSurface(sglpDraw, &tDesc, &sglpDrawSurfaces[DRAW_SLOT_SYSTEM], NULL);
		}
		fPrimary = TRUE;
		if (!sglpDrawSurfaces[DRAW_SLOT_PRIMARY])
			fPrimary = FALSE;
		if (nScheme == DRAW_SCHEME_FLIP)
		{
			if (sglpDrawSurfaces[DRAW_SLOT_BACK])
				goto surfaces;
			break;
		}
		else if (nScheme == DRAW_SCHEME_SYSTEM)
		{
			if (!sglpDrawSurfaces[DRAW_SLOT_SYSTEM])
				break;
		}
surfaces:
		if (!fPrimary)
			break;
		SMemZero(&tLock, sizeof(tLock));
		tLock.dwSize = sizeof(tLock);
		hResult = sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnLock(sglpDrawSurfaces[DRAW_SLOT_PRIMARY], NULL,
			&tLock, 1, NULL);
		if (tLock.pbBits)
			sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnUnlock(sglpDrawSurfaces[DRAW_SLOT_PRIMARY],
				tLock.pbBits);
		else if (hResult != DRAW_SURFACELOST && hResult != DRAW_STILLDRAWING)
		{
			SMemZero(&tDesc, sizeof(tDesc));
			tDesc.dwSize = sizeof(tDesc);
			tDesc.field_04 = 7;
			tDesc.field_68 = 2112;
			tDesc.dwHeight = nHeight;
			tDesc.dwWidth = nWidth;
			sglpDraw->lpVtbl->pfnCreateSurface(sglpDraw, &tDesc, &sglpDrawSurfaces[DRAW_SLOT_ALTERNATE], NULL);
		}
		if (nBitDepth == 8)
		{
			hDC = GetDC(NULL);
			GetSystemPaletteEntries(hDC, 0, 256, sgtDrawEntries);
			ReleaseDC(NULL, hDC);
			SDrawSetPaletteFlags();
			sglpDraw->lpVtbl->pfnCreatePalette(sglpDraw, 68, sgtDrawEntries, &sglpDrawPalette, NULL);
			if (!sglpDrawPalette)
			{
				SDrawDestroy();
				DestroyWindow(hWnd);
				return FALSE;
			}
			SDrawCreateGdiPalette();
		}
		for (i = 0; i < DRAW_SURFACES; i++)
		{
			if (sglpDrawSurfaces[i])
			{
				SDrawClearSurface(i);
				if (sglpDrawPalette)
					sglpDrawSurfaces[i]->lpVtbl->pfnSetPalette(sglpDrawSurfaces[i], sglpDrawPalette);
			}
		}
		return TRUE;
	}
	SDrawDestroy();
	DestroyWindow(hWnd);
	return FALSE;
}

BOOL __fastcall SDrawWindowMode(void)
{
	if (!sgfDrawWindowModeRead)
	{
		sgfDrawWindowModeRead = TRUE;
		SRegLoadValue("Internal", "Window Mode", 0, &sgdwDrawWindowMode);
	}
	return sgdwDrawWindowMode != 0;
}

void __fastcall SDrawCreateGdiPalette(void)
{
	DRAWLOGPALETTE *ptLog;
	HDC hDC;

	if (sglpDrawPalette)
	{
		sglpDrawPalette->lpVtbl->pfnGetEntries(sglpDrawPalette, 0, 0, 256, sgtDrawEntries);
		SDrawSetPaletteFlags();
	}
#line 60
	ptLog = (DRAWLOGPALETTE *)SMemAlloc(sizeof(DRAWLOGPALETTE), D2_THIS_FILE, __LINE__, 0);
	ptLog->wVersion = 768;
	ptLog->wNumEntries = 256;
	SMemCopy(ptLog->atEntries, sgtDrawEntries, sizeof(ptLog->atEntries));
	sghDrawPalette = CreatePalette((LOGPALETTE *)ptLog);
	sgfDrawOwnsPalette = TRUE;
#line 66
	SMemFree(ptLog, D2_THIS_FILE, __LINE__, 0);
	if (sghDrawWindow && sghDrawPalette)
	{
		hDC = GetDC(sghDrawWindow);
		SelectPalette(hDC, sghDrawPalette, FALSE);
		ReleaseDC(sghDrawWindow, hDC);
	}
}

void __stdcall SDrawOnDestroy(void *pData)
{
	SDrawDestroy();
	PostQuitMessage(0);
}

void __stdcall SDrawOnPaletteChanged(void *pData)
{
	HWND hWnd;

	hWnd = SDrawGetFrameWindow(NULL);
	if (GetForegroundWindow() == hWnd && (HWND)((MSGPARAMS *)pData)->dwWParam != SDrawGetFrameWindow(NULL))
		SDrawRealizePalette();
}

void __stdcall SDrawOnQueryNewPalette(void *pData)
{
	SDrawRealizePalette();
	((MSGPARAMS *)pData)->fHandled = TRUE;
	((MSGPARAMS *)pData)->dwResult = TRUE;
}

void __stdcall SDrawOnSnapshot(void *pData)
{
	SDrawCaptureScreen(NULL);
}

void __fastcall SDrawSetPaletteFlags(void)
{
	int i;

	for (i = 0; i < 10; i++)
		sgtDrawEntries[i].peFlags = 0;
	for (; i < 246; i++)
		sgtDrawEntries[i].peFlags = PC_RESERVED | PC_NOCOLLAPSE;
	for (; i < 256; i++)
		sgtDrawEntries[i].peFlags = 0;
}

BOOL __stdcall SDrawCaptureScreen(const char *pszName)
{
	BYTE *pbBits;
	int nPitch;
	BYTE *pbBuffer;
	OPENFILENAMEA tOpen;
	char szName[MAX_PATH];
	BOOL fSaved;

	if (!sglpDraw || !sghDrawWindow || !sglpDrawSurfaces[DRAW_SLOT_PRIMARY] || sgnDrawBitDepth != 8)
		return FALSE;
	SDrawSelectGdiSurface(TRUE, TRUE);
#line 410
	pbBuffer = (BYTE *)SMemAlloc(sgtDrawSize.cx * sgtDrawSize.cy, D2_THIS_FILE, __LINE__, 0);
	if (sglpDrawPalette)
	{
		sglpDrawPalette->lpVtbl->pfnGetEntries(sglpDrawPalette, 0, 0, 256, sgtDrawEntries);
		SDrawSetPaletteFlags();
	}
	if (SDrawLockSurface(DRAW_SLOT_PRIMARY, NULL, &pbBits, &nPitch, 0))
	{
		SBltROP3Block(pbBuffer, pbBits, sgtDrawSize.cx, sgtDrawSize.cy, sgtDrawSize.cx, nPitch, 0, SRCCOPY);
		SDrawUnlockSurface(DRAW_SLOT_PRIMARY, pbBits, 0, NULL);
	}
	szName[0] = 0;
	if (pszName && *pszName)
		SStrCopy(szName, pszName, MAX_PATH);
	else
	{
		SMemZero(&tOpen, sizeof(OPENFILENAME));
		tOpen.lStructSize = sizeof(OPENFILENAME);
		tOpen.hwndOwner = sghDrawWindow;
		tOpen.hInstance = GetModuleHandleA(NULL);
		tOpen.lpstrFilter = "PC Paintbrush (*.pcx)\0*.pcx\0Windows Bitmap (*.bmp)\0*.bmp\0"
			"All Files (*.*)\0*.*\0";
		tOpen.nFilterIndex = 1;
		tOpen.lpstrFile = szName;
		tOpen.nMaxFile = MAX_PATH;
		tOpen.lpstrTitle = "Save Screen Capture";
		tOpen.Flags = OFN_HIDEREADONLY | OFN_NOCHANGEDIR | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
		tOpen.lpstrDefExt = ".pcx";
		sgfDrawGdiShowing = TRUE;
		fSaved = GetSaveFileNameA(&tOpen);
		sgfDrawGdiShowing = FALSE;
		if (!fSaved)
		{
#line 458
			SMemFree(pbBuffer, D2_THIS_FILE, __LINE__, 0);
			return FALSE;
		}
	}
	SBmpSaveImage(szName, sgtDrawEntries, pbBuffer, sgtDrawSize.cx, sgtDrawSize.cy, sgnDrawBitDepth);
#line 471
	SMemFree(pbBuffer, D2_THIS_FILE, __LINE__, 0);
	return TRUE;
}

BOOL __stdcall SDrawClearSurface(int nSurface)
{
	int nHidden;
	int nPitch;
	BYTE *pbBits;

	VALIDATEBEGIN;
	VALIDATE(nSurface >= 0);
	VALIDATE(nSurface < DRAW_SURFACES);
	VALIDATEEND;
	if (!sglpDraw || !sglpDrawSurfaces[nSurface])
		return FALSE;
	nHidden = 0;
	do
		nHidden++;
	while (ShowCursor(FALSE) >= 0);
	if (SDrawLockSurface(nSurface, NULL, &pbBits, &nPitch, 0))
	{
		SGdiSetPitch(nPitch);
		SGdiRectangle(pbBits, 0, 0, sgtDrawSize.cx, sgtDrawSize.cy, DRAW_COLOR_INDEX0);
		SDrawUnlockSurface(nSurface, pbBits, 0, NULL);
	}
	while (nHidden--)
		ShowCursor(TRUE);
	return TRUE;
}

BOOL __cdecl SDrawDestroy(void)
{
	BOOL fResult;
	int i;

	fResult = SDlgDestroy() & 1;
	fResult &= SGdiDestroy();
	fResult &= SVidDestroy();
	if (sghDrawPalette && sgfDrawOwnsPalette)
	{
		sgfDrawOwnsPalette = FALSE;
		DeleteObject(sghDrawPalette);
	}
	sgnDrawBitDepth = 8;
	sgtDrawSize.cx = 640;
	sgtDrawSize.cy = 480;
	if (sgfDrawCreated)
	{
		sgfDrawCreated = FALSE;
		if (sghDrawCursor)
			DestroyCursor(sghDrawCursor);
		for (i = DRAW_SURFACES - 1; i >= 0; i--)
		{
			if (sglpDrawSurfaces[i])
				sglpDrawSurfaces[i]->lpVtbl->pfnRelease(sglpDrawSurfaces[i]);
		}
		if (sglpDrawPalette)
			sglpDrawPalette->lpVtbl->pfnRelease(sglpDrawPalette);
		if (sglpDraw)
			sglpDraw->lpVtbl->pfnRelease(sglpDraw);
	}
	sghDrawPalette = NULL;
	sglpDrawPalette = NULL;
	for (i = DRAW_SURFACES - 1; i >= 0; i--)
		sglpDrawSurfaces[i] = NULL;
	sglpDraw = NULL;
	sghDrawCursor = NULL;
	if (sghDrawWindow)
	{
		SDrawSetWindow(NULL);
		sghDrawWindow = NULL;
	}
	return fResult;
}

BOOL __cdecl SDrawFlipPage(void)
{
	HRESULT hResult;

	if (sgfDrawGdiShowing || !sglpDraw || !sglpDrawSurfaces[DRAW_SLOT_PRIMARY]
		|| !sglpDrawSurfaces[DRAW_SLOT_BACK])
		return FALSE;
	for (;;)
	{
		hResult = sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnFlip(sglpDrawSurfaces[DRAW_SLOT_PRIMARY],
			NULL, 1);
		if (hResult == DRAW_SURFACELOST)
		{
			if (sglpDrawSurfaces[DRAW_SLOT_PRIMARY])
			{
				if (sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnRestore(
					sglpDrawSurfaces[DRAW_SLOT_PRIMARY]))
					return FALSE;
				InvalidateRect(sghDrawWindow, NULL, FALSE);
			}
		}
		else if (hResult != DRAW_STILLDRAWING)
			return TRUE;
	}
}

HWND __stdcall SDrawGetFrameWindow(HWND *phWnd)
{
	if (phWnd)
		*phWnd = sghDrawWindow;
	return sghDrawWindow;
}

BOOL __stdcall SDrawGetObjects(DRAWOBJECT **pptDraw, DRAWSURFACE **pptPrimary, DRAWSURFACE **pptBack,
	DRAWSURFACE **pptSystem, DRAWSURFACE **pptAlternate, DRAWPALETTE **pptPalette, HPALETTE *phPalette)
{
	if (pptDraw)
		*pptDraw = sglpDraw;
	if (pptPrimary)
		*pptPrimary = sglpDrawSurfaces[DRAW_SLOT_PRIMARY];
	if (pptBack)
		*pptBack = sglpDrawSurfaces[DRAW_SLOT_BACK];
	if (pptSystem)
		*pptSystem = sglpDrawSurfaces[DRAW_SLOT_SYSTEM];
	if (pptAlternate)
		*pptAlternate = sglpDrawSurfaces[DRAW_SLOT_ALTERNATE];
	if (pptPalette)
		*pptPalette = sglpDrawPalette;
	if (phPalette)
		*phPalette = sghDrawPalette;
	return sglpDraw != NULL;
}

BOOL __stdcall SDrawGetScreenSize(int *pnWidth, int *pnHeight, int *pnBitDepth)
{
	HDC hDC;

	if (pnWidth)
		*pnWidth = sglpDraw ? sgtDrawSize.cx : GetSystemMetrics(SM_CXSCREEN);
	if (pnHeight)
		*pnHeight = sglpDraw ? sgtDrawSize.cy : GetSystemMetrics(SM_CYSCREEN);
	if (pnBitDepth)
	{
		if (sglpDraw)
			*pnBitDepth = sgnDrawBitDepth;
		else
		{
			hDC = GetDC(GetDesktopWindow());

			*pnBitDepth = GetDeviceCaps(hDC, PLANES) * GetDeviceCaps(hDC, BITSPIXEL);
			ReleaseDC(GetDesktopWindow(), hDC);
		}
	}
	if (!pnWidth && !pnHeight && !pnBitDepth)
		return FALSE;
	return TRUE;
}

BOOL __stdcall SDrawGetServiceLevel(DWORD *pdwLevel)
{
	VALIDATEBEGIN;
	VALIDATE(pdwLevel);
	VALIDATEEND;
	if (!sglpDrawSurfaces[DRAW_SLOT_PRIMARY])
		return FALSE;
	if (sglpDrawSurfaces[DRAW_SLOT_SYSTEM])
		*pdwLevel = DRAW_SCHEME_SYSTEM;
	else
		*pdwLevel = (sglpDrawSurfaces[DRAW_SLOT_BACK] != NULL) + 1;
	return TRUE;
}

BOOL __stdcall SDrawLockSurface(int nSurface, RECT *prc, BYTE **ppbBits, int *pnPitch, DWORD dwFlags)
{
	DRAWSURFDESC tDesc;
	HRESULT hResult;

	if (ppbBits)
		*ppbBits = NULL;
	if (pnPitch)
		*pnPitch = 0;
	VALIDATEBEGIN;
	VALIDATE(nSurface >= 0);
	VALIDATE(nSurface < DRAW_SURFACES);
	VALIDATE(ppbBits != NULL);
	VALIDATEEND;
	if (!sglpDraw || !sglpDrawSurfaces[nSurface])
		return FALSE;
	SMemZero(&tDesc, sizeof(tDesc));
	tDesc.dwSize = sizeof(tDesc);
	for (;;)
	{
		hResult = sglpDrawSurfaces[nSurface]->lpVtbl->pfnLock(sglpDrawSurfaces[nSurface], prc, &tDesc, 1,
			NULL);
		if (hResult == DRAW_SURFACELOST)
		{
			if (!sglpDrawSurfaces[DRAW_SLOT_PRIMARY])
				break;
			if (sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnRestore(sglpDrawSurfaces[DRAW_SLOT_PRIMARY]))
				return FALSE;
			InvalidateRect(sghDrawWindow, NULL, FALSE);
		}
		else if (hResult && hResult != DRAW_STILLDRAWING)
			break;
		if (tDesc.pbBits)
			break;
	}
	if (!tDesc.pbBits)
	{
		if (nSurface || !sglpDrawSurfaces[DRAW_SLOT_ALTERNATE] || sgfDrawAlternateLocked)
			return FALSE;
		if (prc)
			SMemCopy(&sgrcDrawLocked, prc, sizeof(RECT));
		else
		{
			sgrcDrawLocked.left = 0;
			sgrcDrawLocked.top = 0;
			sgrcDrawLocked.right = sgtDrawSize.cx;
			sgrcDrawLocked.bottom = sgtDrawSize.cy;
		}
		sgfDrawAlternateLocked = SDrawLockSurface(DRAW_SLOT_ALTERNATE, prc, ppbBits, pnPitch, dwFlags);
		return sgfDrawAlternateLocked;
	}
	*ppbBits = tDesc.pbBits;
	if (pnPitch)
		*pnPitch = tDesc.nPitch;
	return TRUE;
}

BOOL __stdcall SDrawManualInitialize(HWND hWnd, DRAWOBJECT *ptDraw, DRAWSURFACE *ptPrimary,
	DRAWSURFACE *ptBack, DRAWSURFACE *ptSystem, DRAWSURFACE *ptAlternate, DRAWPALETTE *ptPalette,
	HPALETTE hPalette)
{
	sgfDrawCreated = FALSE;
	sgfDrawGdiShowing = FALSE;
	sghDrawWindow = hWnd;
	sghDrawPalette = hPalette;
	sglpDraw = ptDraw;
	sglpDrawSurfaces[DRAW_SLOT_PRIMARY] = ptPrimary;
	sglpDrawSurfaces[DRAW_SLOT_BACK] = ptBack;
	sglpDrawSurfaces[DRAW_SLOT_SYSTEM] = ptSystem;
	sglpDrawSurfaces[DRAW_SLOT_ALTERNATE] = ptAlternate;
	sglpDrawPalette = ptPalette;
	SDrawSetWindow(hWnd);
	if (sglpDrawPalette && !sghDrawPalette)
		SDrawCreateGdiPalette();
	return TRUE;
}

int __stdcall SDrawMessageBox(const char *pszText, const char *pszCaption, UINT uType)
{
	PALETTEENTRY tSystem[256];
	PALETTEENTRY tSaved[256];
	HRSRC hResource;
	HGLOBAL hData;
	DWORD dwSize;
	void *pData;
	int nResult;

	SDrawSelectGdiSurface(TRUE, TRUE);
	if (sglpDrawPalette)
	{
		sglpDrawPalette->lpVtbl->pfnGetEntries(sglpDrawPalette, 0, 0, 256, tSaved);
		hResource = FindResourceA(StormGetInstance(), "SYSTEMPALETTE", "#256");
		hData = LoadResource(StormGetInstance(), hResource);
		dwSize = SizeofResource(StormGetInstance(), hResource);
		pData = LockResource(hData);
		if (dwSize && pData)
		{
			SBmpDecodeImage(2, (const BYTE *)pData, dwSize, tSystem, NULL, 0, NULL, NULL, NULL);
			sglpDrawPalette->lpVtbl->pfnSetEntries(sglpDrawPalette, 0, 0, 256, tSystem);
		}
		FreeResource(hData);
	}
	sgfDrawGdiShowing = TRUE;
	nResult = MessageBoxA(GetActiveWindow(), pszText, pszCaption, uType);
	sgfDrawGdiShowing = FALSE;
	if (sglpDrawPalette)
		sglpDrawPalette->lpVtbl->pfnSetEntries(sglpDrawPalette, 0, 0, 256, tSaved);
	return nResult;
}

BOOL __cdecl SDrawPostClose(void)
{
	if (!sghDrawWindow)
		return FALSE;
	PostMessageA(sghDrawWindow, WM_CLOSE, 0, 0);
	return TRUE;
}

static __inline void SDrawRealizeGdiPalette(void)
{
	HWND hWnd;
	RECT rcWindow;
	HDC hDC;

	if (!sghDrawPalette || !sghDrawWindow)
		return;
	hWnd = sghDrawWindow;
	if (GetWindowLongA(hWnd, GWL_STYLE) & WS_MAXIMIZE)
		return;
	if (GetWindowLongA(hWnd, GWL_EXSTYLE) & WS_EX_TOPMOST)
	{
		GetWindowRect(hWnd, &rcWindow);
		if (rcWindow.right >= GetSystemMetrics(SM_CXFULLSCREEN)
			|| rcWindow.bottom >= GetSystemMetrics(SM_CYFULLSCREEN))
			return;
	}
	hDC = GetDC(sghDrawWindow);
	SelectPalette(hDC, sghDrawPalette, FALSE);
	RealizePalette(hDC);
	ReleaseDC(sghDrawWindow, hDC);
}

BOOL __cdecl SDrawRealizePalette(void)
{
	BOOL fResult;

	if (!sglpDraw || !sglpDrawPalette)
		return FALSE;
	fResult = !sglpDrawPalette->lpVtbl->pfnSetEntries(sglpDrawPalette, 0, 0, 256, sgtDrawEntries);
	if (sghDrawPalette)
	{
		SetPaletteEntries(sghDrawPalette, 0, 256, sgtDrawEntries);
		SDrawRealizeGdiPalette();
	}
	return fResult;
}

BOOL __stdcall SDrawSelectGdiSurface(BOOL fGdi, BOOL fCopy)
{
	DRAWSURFACE *ptGdi;

	if (sgfDrawGdiShowing || !sglpDraw || !sglpDrawSurfaces[DRAW_SLOT_PRIMARY]
		|| !sglpDrawSurfaces[DRAW_SLOT_BACK])
		return FALSE;
	ptGdi = NULL;
	sglpDraw->lpVtbl->pfnGetGDISurface(sglpDraw, &ptGdi);
	if ((ptGdi != sglpDrawSurfaces[DRAW_SLOT_PRIMARY]) == (fGdi != 0))
	{
		if (fCopy)
			sglpDrawSurfaces[DRAW_SLOT_BACK]->lpVtbl->pfnBlt(sglpDrawSurfaces[DRAW_SLOT_BACK], NULL,
				sglpDrawSurfaces[DRAW_SLOT_PRIMARY], NULL, 0, NULL);
		return SDrawFlipPage();
	}
	return TRUE;
}

BOOL __stdcall SDrawUnlockSurface(int nSurface, BYTE *pbBits, DWORD dwRects, RECT *prcRects)
{
	DWORD i;

	VALIDATEBEGIN;
	VALIDATE(nSurface >= 0);
	VALIDATE(nSurface < DRAW_SURFACES);
	VALIDATEEND;
	if (!sglpDraw || !sglpDrawSurfaces[nSurface])
		return FALSE;
	if (!nSurface && sgfDrawAlternateLocked)
		nSurface = DRAW_SLOT_ALTERNATE;
	if (sglpDrawSurfaces[nSurface]->lpVtbl->pfnUnlock(sglpDrawSurfaces[nSurface], pbBits))
	{
		if (nSurface == DRAW_SLOT_ALTERNATE)
			sgfDrawAlternateLocked = FALSE;
		return FALSE;
	}
	if (nSurface == DRAW_SLOT_ALTERNATE && sgfDrawAlternateLocked)
	{
		sgfDrawAlternateLocked = FALSE;
		if (sglpDrawSurfaces[DRAW_SLOT_PRIMARY])
		{
			if (dwRects)
			{
				for (i = 0; i < dwRects; i++)
					sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnBlt(sglpDrawSurfaces[DRAW_SLOT_PRIMARY],
						&prcRects[i], sglpDrawSurfaces[DRAW_SLOT_ALTERNATE], &prcRects[i], 16777216, NULL);
			}
			else
				sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnBlt(sglpDrawSurfaces[DRAW_SLOT_PRIMARY],
					&sgrcDrawLocked, sglpDrawSurfaces[DRAW_SLOT_ALTERNATE], &sgrcDrawLocked, 16777216, NULL);
		}
	}
	return TRUE;
}

BOOL __stdcall SDrawUpdatePalette(DWORD dwFirst, DWORD dwCount, PALETTEENTRY *ptEntries, BOOL fAll)
{
	VALIDATEBEGIN;
	VALIDATE(dwFirst + dwCount <= 256);
	VALIDATE(ptEntries != NULL);
	VALIDATEEND;
	if (!sglpDraw || !sglpDrawPalette)
		return FALSE;
	if (!dwFirst && !fAll)
	{
		dwCount--;
		dwFirst = 1;
		ptEntries++;
	}
	if (dwFirst + dwCount == 256 && !fAll)
		dwCount--;
	SMemCopy(&sgtDrawEntries[dwFirst], ptEntries, dwCount * sizeof(PALETTEENTRY));
	SDrawSetPaletteFlags();
	if (sghDrawWindow && (!IsWindowVisible(sghDrawWindow) || IsIconic(sghDrawWindow)))
		return TRUE;
	return SDrawRealizePalette();
}

BOOL __stdcall SDrawUpdateScreen(RECT *prc)
{
	BYTE *pbSystem;
	BYTE *pbPrimary;
	int nSystemPitch;
	int nPrimaryPitch;
	int nRowBytes;
	char tFx[100];
	BOOL fResult;
	HRESULT hResult;

	if (!sglpDraw || !sglpDrawSurfaces[DRAW_SLOT_PRIMARY] || !sglpDrawSurfaces[DRAW_SLOT_SYSTEM])
		return FALSE;
	if (sghDrawWindow && (IsIconic(sghDrawWindow) || !IsWindowVisible(sghDrawWindow)))
		return FALSE;
	if (sgfDrawDeviceBlt)
	{
		SMemZero(tFx, sizeof(tFx));
		*(DWORD *)&tFx[0] = sizeof(tFx);
		*(DWORD *)&tFx[4] = 8;
		hResult = sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnBlt(sglpDrawSurfaces[DRAW_SLOT_PRIMARY],
			prc, sglpDrawSurfaces[DRAW_SLOT_SYSTEM], prc, 2560, tFx);
		while (hResult)
		{
			if (hResult == DRAW_SURFACELOST)
			{
				if (sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnRestore(
					sglpDrawSurfaces[DRAW_SLOT_PRIMARY]))
					return FALSE;
				InvalidateRect(sghDrawWindow, NULL, FALSE);
			}
			else if (hResult != DRAW_STILLDRAWING)
				return FALSE;
			hResult = sglpDrawSurfaces[DRAW_SLOT_PRIMARY]->lpVtbl->pfnBlt(sglpDrawSurfaces[DRAW_SLOT_PRIMARY],
				prc, sglpDrawSurfaces[DRAW_SLOT_SYSTEM], prc, 2560, tFx);
		}
		return TRUE;
	}
	fResult = FALSE;
	if (SDrawLockSurface(DRAW_SLOT_PRIMARY, NULL, &pbPrimary, &nPrimaryPitch, 0))
	{
		if (SDrawLockSurface(DRAW_SLOT_SYSTEM, NULL, &pbSystem, &nSystemPitch, 0))
		{
			int nBits = sgnDrawBitDepth;

			nRowBytes = sgtDrawSize.cx;
			if (nBits != 8)
				nRowBytes = nRowBytes * nBits >> 3;
			fResult = SBltROP3Block(pbPrimary, pbSystem, nRowBytes, sgtDrawSize.cy, nPrimaryPitch, nSystemPitch, 0,
				SRCCOPY);
			SDrawUnlockSurface(DRAW_SLOT_SYSTEM, pbSystem, 0, NULL);
		}
		SDrawUnlockSurface(DRAW_SLOT_PRIMARY, pbPrimary, 0, NULL);
	}
	return fResult;
}

BOOL __cdecl SDrawWaitVerticalBlank(void)
{
	BOOL fInBlank;

	if (!sglpDraw)
		return FALSE;
	fInBlank = FALSE;
	sglpDraw->lpVtbl->pfnGetVerticalBlankStatus(sglpDraw, &fInBlank);
	if (!fInBlank)
		sglpDraw->lpVtbl->pfnWaitForVerticalBlank(sglpDraw, 1, NULL);
	return TRUE;
}
