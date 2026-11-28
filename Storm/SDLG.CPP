#define D2_THIS_FILE "C:\\D2\\3rdParty\\STORM\\SOURCE\\SDLG.CPP"
#include "Storm.h"
#include "StormTpl.h"

#define SMEM_ZERO			8

#define DLG_CURSOR_ARROW	32512
#define DLG_CURSOR_BEAM		32513

#define DLG_LAYOUT_STRIP	1
#define DLG_LAYOUT_PLACE	2

#define DLG_BLIT_TILE		1
#define DLG_BLIT_LOCK		2
#define DLG_BLIT_CLIENT		256
#define DLG_BLIT_HIDECURSOR	4096
#define DLG_BLIT_SHOWCURSOR	8192

#define DLG_STYLE_ANY		65536

#define DLG_TEMPLATE_EX		0xFFFF0001

struct BITMAPREC : TSLinkedNode<BITMAPREC>
{
	HWND		hWnd;
	HWND		hParent;
	DWORD		dwMask;
	DWORD		dwStyle;
	BYTE		*pbBits;
	RECT		tSourceRect;
	int			nWidth;
	int			nHeight;
	int			field_34;
	int			field_38;
	char		szClass[32];
};

struct TIMERREC : TSLinkedNode<TIMERREC>
{
	HWND		hWnd;
	UINT		uId;
	UINT		uPeriod;
	TIMERPROC	pfnTimer;
	DWORD		dwLastTick;
};

struct DLGFONT
{
	int			nPoint;
	int			nWeight;
	int			field_08;
	int			nPitchAndFamily;
	char		szFace[32];
};

static DLGFONT *sgptDlgFont = NULL;
static int sgnDlgCursorHidden = 0;
static BYTE *sgpbDlgCursorImage = NULL;
static BYTE *sgpbDlgCursorMask = NULL;
static BOOL sgfDlgClassesRegistered = FALSE;
static int sgnDlgPainting = 0;
static BOOL sgfDlgCallDialogProc = FALSE;
static char sgszDlgNoClass = 0;
static POINT sgtDlgCursorPos = { -1, -1 };
static SIZE sgtDlgCursorSize = { 32, 32 };

static const DWORD sgadwDlgStates[] = { 1, 0 };
static const DWORD sgadwDlgStripStates[] =
	{ 16, 64, 32, 128, 1280, 0 };

BITMAPREC *__fastcall SDlgFindBitmap(HWND hWnd, DWORD dwMask);
BOOL __fastcall SDlgBlit(BYTE *pbDest, RECT *prcDest, SIZE *ptDestSize, int nDestPitch, BYTE *pbSource,
	RECT *prcSource, SIZE *ptSourceSize, int nSourcePitch, int nX, int nY, DWORD dwPattern, DWORD dwRop,
	HWND hWnd, HRGN hRgn, DWORD dwFlags, int nSurface, int *pnCursorHidden);
BOOL __fastcall SDlgBlitRegion(BYTE *pbDest, RECT *prcClip, SIZE *ptDestSize, int nDestPitch, BYTE *pbSource,
	RECT *prcSource, SIZE *ptSourceSize, int nSourcePitch, int nX, int nY, DWORD dwPattern, DWORD dwRop,
	POINT *ptOrigin, HRGN hRgn, DWORD dwFlags, int nSurface, int *pnCursorHidden);
void __fastcall SDlgExcludeWindow(HWND hWnd, HRGN hRgn, HWND hChild);
BOOL __stdcall SDlgBltToWindow(HWND hWnd, HRGN hRgn, int nX, int nY, BYTE *pbBits, RECT *prc, SIZE *ptSize,
	int nReserved, DWORD dwPattern, DWORD dwRop);
BOOL __cdecl SDlgCheckTimers(void);
HWND __stdcall SDlgCreateDialogIndirectParam(HINSTANCE hInstance, DLGTEMPLATE *ptTemplate, HWND hParent,
	DLGPROC pfnDialog, LPARAM lParam);
HWND __stdcall SDlgCreateDialogParam(HINSTANCE hInstance, const char *pszName, HWND hParent,
	DLGPROC pfnDialog, LPARAM lParam);
INT_PTR __stdcall SDlgDialogBoxIndirectParam(HINSTANCE hInstance, DLGTEMPLATE *ptTemplate, HWND hParent,
	DLGPROC pfnDialog, LPARAM lParam);
BOOL __fastcall SDlgRegisterClasses(void);
LRESULT CALLBACK SDlgStaticProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK SDlgWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void __fastcall SDlgFreeWindowBitmaps(HWND hWnd);
BOOL __fastcall SDlgDrawButton(DRAWITEMSTRUCT *ptDraw);
HWND __fastcall SDlgCreateIndirect(HINSTANCE hInstance, DLGTEMPLATE *ptTemplate, HWND hParent,
	DLGPROC pfnDialog, LPARAM lParam);
void __fastcall SDlgGetBaseUnits(HFONT hFont, int *pnUnitX, int *pnUnitY);
LRESULT CALLBACK SDlgControlProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL __fastcall SDlgPumpMessage(HWND hDlg);
BOOL __fastcall SDlgIsButton(HWND hWnd, BOOL *pfOwnerDraw);
void __fastcall SDlgParseTemplate(DLGTEMPLATE *ptTemplate, DLGTEMPLATE *ptHeader, WCHAR **ppszTitle,
	WORD *pwPoint, WORD *pwWeight, WORD *pwItalic, WCHAR **ppszFace, BYTE **ppbItems);
void __fastcall SDlgParseExtendedTemplate(DLGTEMPLATE *ptTemplate, DLGTEMPLATE *ptHeader, WCHAR **ppszTitle,
	WORD *pwPoint, WORD *pwWeight, WORD *pwItalic, WCHAR **ppszFace, BYTE **ppbItems);
LRESULT __fastcall SDlgSendMessage(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
DLGTEMPLATE *__fastcall SDlgLoadTemplate(HINSTANCE hInstance, const char *pszName);
BOOL __stdcall SDlgDrawBitmap(HWND hWnd, DWORD dwMask, HRGN hRgn, int nX, int nY, RECT *prcInset,
	DWORD dwFlags);
BOOL __stdcall SDlgEndDialog(HWND hDlg, INT_PTR nResult);
BOOL __stdcall SDlgEndPaint(HWND hWnd, PAINTSTRUCT *ptPaint);
BOOL __cdecl SDlgUpdateCursor(void);
void __fastcall SDlgInvalidateCursor(HWND hWnd, int nX, int nY);
void __fastcall SDlgCheckCursor(void);
BOOL __stdcall SDlgKillTimer(HWND hWnd, UINT uId);
BOOL __stdcall SDlgSetBitmap(HWND hWnd, HWND hParent, const char *pszClass, DWORD dwStyle, DWORD dwMask,
	BYTE *pbBits, RECT *prc, int nWidth, int nHeight, int nReserved);
BOOL __stdcall SDlgSetCursor(BYTE *pbMask, BYTE *pbImage, SIZE *ptSize, DWORD dwId);

static __inline BOOL SDlgBitmapOfWindow(BITMAPREC *ptBitmap, HWND hWnd)
{
	return ptBitmap->hWnd == hWnd || ptBitmap->hParent == hWnd;
}

static TSList<BITMAPREC, TSGetLink<BITMAPREC> > sgtDlgBitmapList;

static TSList<TIMERREC, TSGetLink<TIMERREC> > sgtDlgTimers;

HDC __stdcall SDlgBeginPaint(HWND hWnd, PAINTSTRUCT *ptPaint)
{
	HRGN hRgn;
	LONG lBrush;
	HDC hDC;

	VALIDATEBEGIN;
	VALIDATE(hWnd != NULL);
	VALIDATE(ptPaint != NULL);
	VALIDATEEND;
	if (!IsWindow(hWnd))
		return NULL;
	sgnDlgPainting++;
	if ((GetWindowLongA(hWnd, GWL_EXSTYLE) & WS_EX_TRANSPARENT) || !SDlgFindBitmap(hWnd, 1))
		return BeginPaint(hWnd, ptPaint);
	hRgn = CreateRectRgn(0, 0, 1, 1);
	GetUpdateRgn(hWnd, hRgn, FALSE);
	lBrush = GetClassLongA(hWnd, GCL_HBRBACKGROUND);
	SetClassLongA(hWnd, GCL_HBRBACKGROUND, 0);
	hDC = BeginPaint(hWnd, ptPaint);
	SetClassLongA(hWnd, GCL_HBRBACKGROUND, lBrush);
	if (!ptPaint->fErase)
	{
		DeleteObject(hRgn);
		return hDC;
	}
	SDlgDrawBitmap(hWnd, 1, hRgn, 0, 0, NULL, DLG_BLIT_TILE | DLG_BLIT_LOCK);
	ptPaint->fErase = FALSE;
	DeleteObject(hRgn);
	return hDC;
}

BITMAPREC *__fastcall SDlgFindBitmap(HWND hWnd, DWORD dwMask)
{
	BITMAPREC *ptBitmap;
	HWND hParent;
	char szClass[256];
	const char *pszClass;
	DWORD dwStyle;

	ptBitmap = sgtDlgBitmapList.Head();
	while (ptBitmap && (ptBitmap->hWnd != hWnd || !(ptBitmap->dwMask & dwMask)))
		ptBitmap = ptBitmap->Next();
	if (!ptBitmap)
	{
		hParent = GetParent(hWnd);
		szClass[0] = 0;
		GetClassNameA(hWnd, szClass, sizeof(szClass));
		pszClass = szClass;
		if (!_strnicmp(szClass, "SDlg", 4))
			pszClass = szClass + 4;
		dwStyle = GetWindowLongA(hWnd, GWL_STYLE);
		if (GetPropA(hWnd, "SDlg_OrigStyle"))
			dwStyle = (DWORD)(INT_PTR)GetPropA(hWnd, "SDlg_OrigStyle");
		ptBitmap = sgtDlgBitmapList.Head();
		while (ptBitmap && (ptBitmap->hWnd || (ptBitmap->hParent && ptBitmap->hParent != hParent)
			|| !(dwMask & ptBitmap->dwMask) || (dwStyle & 15 & ~ptBitmap->dwStyle)
			|| (!(ptBitmap->dwStyle & DLG_STYLE_ANY) && (dwStyle & ptBitmap->dwStyle) != ptBitmap->dwStyle)
			|| _stricmp(ptBitmap->szClass, pszClass)))
			ptBitmap = ptBitmap->Next();
	}
	return ptBitmap;
}

BOOL __stdcall SDlgBltToWindow(HWND hWnd, HRGN hRgn, int nX, int nY, BYTE *pbBits, RECT *prc, SIZE *ptSize,
	int nReserved, DWORD dwPattern, DWORD dwRop)
{
	SIZE tScreen;
	RECT rcDest;
	DWORD dwFlags;

	VALIDATEBEGIN;
	VALIDATE(hWnd);
	VALIDATEEND;
	if (!IsWindow(hWnd) || !IsWindowVisible(hWnd) || IsIconic(hWnd) || nReserved != -1)
		return FALSE;
	SDrawGetScreenSize((int *)&tScreen.cx, (int *)&tScreen.cy, NULL);
	GetClientRect(hWnd, &rcDest);
	rcDest.left += nX;
	rcDest.top += nY;
	dwFlags = DLG_BLIT_CLIENT | DLG_BLIT_LOCK;
	if (!sgnDlgCursorHidden)
	{
		dwFlags = DLG_BLIT_HIDECURSOR | DLG_BLIT_CLIENT | DLG_BLIT_LOCK;
		if (!sgnDlgPainting)
			dwFlags = DLG_BLIT_SHOWCURSOR | DLG_BLIT_HIDECURSOR | DLG_BLIT_CLIENT | DLG_BLIT_LOCK;
	}
	SDlgBlit(NULL, &rcDest, &tScreen, 0, pbBits, prc, ptSize, ptSize->cx, 0, 0, dwPattern, dwRop, hWnd, hRgn,
		dwFlags, 0, sgnDlgCursorHidden ? NULL : &sgnDlgCursorHidden);
	return TRUE;
}

BOOL __fastcall SDlgBlit(BYTE *pbDest, RECT *prcDest, SIZE *ptDestSize, int nDestPitch, BYTE *pbSource,
	RECT *prcSource, SIZE *ptSourceSize, int nSourcePitch, int nX, int nY, DWORD dwPattern, DWORD dwRop,
	HWND hWnd, HRGN hRgn, DWORD dwFlags, int nSurface, int *pnCursorHidden)
{
	RECT rcClip;
	POINT ptOrigin;
	int nLeft;
	int nTop;
	int nRight;
	int nBottom;
	HRGN hRgnClip;
	HRGN hRgnCursor;
	HRGN hRgnRest;
	HWND hLevel;
	HWND hOver;
	BOOL fCursor;
	BYTE *pbCursor;

	if (pnCursorHidden)
		*pnCursorHidden = 0;
	VALIDATEBEGIN;
	VALIDATE(prcDest != NULL);
	VALIDATE(hWnd != NULL);
	VALIDATEEND;
	if (!(dwFlags & DLG_BLIT_LOCK) && (!pbDest || nDestPitch <= 0))
		return FALSE;
	nLeft = prcDest->left;
	nTop = prcDest->top;
	nRight = prcDest->right;
	nBottom = prcDest->bottom;
	if (ptDestSize)
	{
		if (nRight - nLeft > ptDestSize->cx)
			nRight = ptDestSize->cx + nLeft;
		if (nBottom - nTop > ptDestSize->cy)
			nBottom = prcSource->bottom + ptDestSize->cy;
	}
	if (prcSource && !(dwFlags & DLG_BLIT_TILE))
	{
		if (nRight - nLeft > prcSource->right - prcSource->left)
			nRight = prcSource->right - prcSource->left + nLeft;
		if (nBottom - nTop > prcSource->bottom - prcSource->top)
			nBottom = prcSource->bottom - prcSource->top + nTop;
	}
	GetClientRect(hWnd, &rcClip);
	ClientToScreen(hWnd, (POINT *)&rcClip.left);
	ClientToScreen(hWnd, (POINT *)&rcClip.right);
	ptOrigin.x = rcClip.left;
	ptOrigin.y = rcClip.top;
	if (dwFlags & DLG_BLIT_CLIENT)
	{
		nLeft += ptOrigin.x;
		nTop += ptOrigin.y;
		nRight += ptOrigin.x;
		nBottom += ptOrigin.y;
	}
	{
		RECT rcDest;

		rcDest.left = nLeft;
		rcDest.top = nTop;
		rcDest.right = nRight;
		rcDest.bottom = nBottom;
		IntersectRect(&rcClip, &rcClip, &rcDest);
	}
	if (rcClip.right <= rcClip.left || rcClip.bottom <= rcClip.top)
		return TRUE;
	{
		RECT rcClient;

		GetClientRect(hWnd, &rcClient);
		hRgnClip = CreateRectRgn(rcClient.left, rcClient.top, rcClient.right, rcClient.bottom);
		if (!hRgnClip)
			return FALSE;
		if (hRgn)
			CombineRgn(hRgnClip, hRgnClip, hRgn, RGN_AND);
	}
	SDlgExcludeWindow(hWnd, hRgnClip, hWnd);
	hLevel = hWnd;
	for (;;)
	{
		for (hOver = GetWindow(hLevel, GW_HWNDPREV); hOver; hOver = GetWindow(hOver, GW_HWNDPREV))
			SDlgExcludeWindow(hWnd, hRgnClip, hOver);
		if (!(GetWindowLongA(hLevel, GWL_STYLE) & WS_CHILD))
			break;
		hLevel = GetParent(hLevel);
		if (!hLevel || hLevel == GetDesktopWindow())
			break;
	}
	fCursor = sgpbDlgCursorMask && sgpbDlgCursorImage && sgtDlgCursorPos.x >= 0 && sgtDlgCursorPos.y >= 0;
	hRgnCursor = NULL;
	if (fCursor)
	{
		hRgnCursor = CreateRectRgn(sgtDlgCursorPos.x - ptOrigin.x, sgtDlgCursorPos.y - ptOrigin.y,
			sgtDlgCursorSize.cx - ptOrigin.x + sgtDlgCursorPos.x,
			sgtDlgCursorSize.cy - ptOrigin.y + sgtDlgCursorPos.y);
		hRgnRest = CreateRectRgn(0, 0, 1, 1);
		CombineRgn(hRgnRest, hRgnClip, hRgnCursor, RGN_DIFF);
		CombineRgn(hRgnCursor, hRgnClip, hRgnCursor, RGN_AND);
		DeleteObject(hRgnClip);
		hRgnClip = hRgnRest;
	}
	SDlgBlitRegion(pbDest, &rcClip, ptDestSize, nDestPitch, pbSource, prcSource, ptSourceSize, nSourcePitch,
		nX, nY, dwPattern, dwRop, &ptOrigin, hRgnClip, dwFlags, nSurface, pnCursorHidden);
	DeleteObject(hRgnClip);
	if (fCursor)
	{
#line 1019
		pbCursor = (BYTE *)SMemAlloc(sgtDlgCursorSize.cx * sgtDlgCursorSize.cy, D2_THIS_FILE, __LINE__, 0);
		RECT rcCursor = {0, 0, sgtDlgCursorSize.cx, sgtDlgCursorSize.cy};
		POINT ptCursor = {ptOrigin.x - sgtDlgCursorPos.x, ptOrigin.y - sgtDlgCursorPos.y};
		SDlgBlitRegion(pbCursor, &rcCursor, &sgtDlgCursorSize, sgtDlgCursorSize.cx, pbSource, prcSource,
			ptSourceSize, nSourcePitch, nX, nY, dwPattern, dwRop, &ptCursor, hRgnCursor,
			dwFlags & DLG_BLIT_TILE, nSurface, NULL);
		SBltROP3Block(pbCursor, sgpbDlgCursorMask, sgtDlgCursorSize.cx, sgtDlgCursorSize.cy,
			sgtDlgCursorSize.cx, sgtDlgCursorSize.cx, 0, SRCAND);
		SBltROP3Block(pbCursor, sgpbDlgCursorImage, sgtDlgCursorSize.cx, sgtDlgCursorSize.cy,
			sgtDlgCursorSize.cx, sgtDlgCursorSize.cx, 0, SRCPAINT);
		rcClip.left = sgtDlgCursorPos.x;
		rcClip.top = sgtDlgCursorPos.y;
		SDlgBlitRegion(pbDest, &rcClip, ptDestSize, nDestPitch, pbCursor, &rcCursor, &sgtDlgCursorSize,
			sgtDlgCursorSize.cx, 0, 0, 0, SRCCOPY, &ptOrigin, hRgnCursor, dwFlags & ~DLG_BLIT_TILE, nSurface,
			pnCursorHidden);
		DeleteObject(hRgnCursor);
#line 1084
		SMemFree(pbCursor, D2_THIS_FILE, __LINE__, 0);
	}
	return TRUE;
}

BOOL __fastcall SDlgBlitRegion(BYTE *pbDest, RECT *prcClip, SIZE *ptDestSize, int nDestPitch, BYTE *pbSource,
	RECT *prcSource, SIZE *ptSourceSize, int nSourcePitch, int nX, int nY, DWORD dwPattern, DWORD dwRop,
	POINT *ptOrigin, HRGN hRgn, DWORD dwFlags, int nSurface, int *pnCursorHidden)
{
	DWORD dwSize;
	RGNDATA *ptData;
	DWORD dwRects;
	RECT *prcRects;
	int nHidden;

	dwSize = GetRegionData(hRgn, 0, NULL);
#line 765
	ptData = (RGNDATA *)SMemAlloc(dwSize, D2_THIS_FILE, __LINE__, 0);
	GetRegionData(hRgn, dwSize, ptData);
	dwRects = ptData->rdh.nCount;
	prcRects = (RECT *)ptData->Buffer;
	if (!dwRects || !prcRects)
	{
		if (ptData)
		{
#line 774
			SMemFree(ptData, D2_THIS_FILE, __LINE__, 0);
		}
		return TRUE;
	}
	for (DWORD dwRect = 0; dwRect < dwRects; dwRect++)
	{
		(prcRects + dwRect)->left = max(prcClip->left, (prcRects + dwRect)->left + ptOrigin->x);
		(prcRects + dwRect)->top = max(prcClip->top, (prcRects + dwRect)->top + ptOrigin->y);
		(prcRects + dwRect)->right = min(prcClip->right, (prcRects + dwRect)->right + ptOrigin->x);
		(prcRects + dwRect)->bottom = min(prcClip->bottom, (prcRects + dwRect)->bottom + ptOrigin->y);
	}
	nHidden = 0;
	if (dwFlags & DLG_BLIT_HIDECURSOR)
	{
		POINT pt;

		GetCursorPos(&pt);
		for (DWORD dwCheck = 0; dwCheck < dwRects; dwCheck++)
		{
			if (pt.x + 32 >= (prcRects + dwCheck)->left && pt.y + 32 >= (prcRects + dwCheck)->top
				&& pt.x - 32 <= (prcRects + dwCheck)->right && pt.y - 32 <= (prcRects + dwCheck)->bottom)
			{
				do
					nHidden++;
				while (ShowCursor(FALSE) >= 0);
				break;
			}
		}
		GdiFlush();
	}
	if (dwFlags & DLG_BLIT_LOCK)
		SDrawLockSurface(nSurface, NULL, &pbDest, &nDestPitch, 0);
	if (pbDest && nDestPitch)
	{
		for (DWORD dwDraw = 0; dwDraw < dwRects; dwDraw++)
		{
			if (dwFlags & DLG_BLIT_TILE)
				SBltROP3Tiled(pbDest, prcRects + dwDraw, nDestPitch, pbSource, prcSource, nSourcePitch,
					(prcRects + dwDraw)->left - ptOrigin->x + nX, (prcRects + dwDraw)->top - ptOrigin->y + nY,
					dwPattern, dwRop);
			else
			{
				RECT rcSource = {prcSource->left, prcSource->top, prcSource->right, prcSource->bottom};

				rcSource.left += (prcRects + dwDraw)->left + nX - prcClip->left;
				rcSource.top += (prcRects + dwDraw)->top + nY - prcClip->top;
				SBltROP3Clipped(pbDest, prcRects + dwDraw, NULL, nDestPitch, pbSource, &rcSource, ptSourceSize,
					nSourcePitch, dwPattern, dwRop);
			}
		}
	}
	if (dwFlags & DLG_BLIT_LOCK)
		SDrawUnlockSurface(nSurface, pbDest, dwRects, prcRects);
	if ((dwFlags & DLG_BLIT_SHOWCURSOR) && nHidden)
	{
		do
			ShowCursor(TRUE);
		while (--nHidden);
	}
	if (pnCursorHidden)
		*pnCursorHidden += nHidden;
#line 861
	SMemFree(ptData, D2_THIS_FILE, __LINE__, 0);
	return TRUE;
}

void __fastcall SDlgExcludeWindow(HWND hWnd, HRGN hRgn, HWND hChild)
{
	DWORD dwExStyle;
	RECT rc;
	HRGN hRgnChild;
	HWND hNext;

	VALIDATEBEGIN;
	VALIDATE(hWnd != NULL);
	VALIDATE(hRgn != NULL);
	VALIDATE(hChild != NULL);
	VALIDATEENDVOID;
	if (!IsWindowVisible(hChild))
		return;
	dwExStyle = GetWindowLongA(hChild, GWL_EXSTYLE);
	if (hChild != hWnd && !(dwExStyle & WS_EX_TRANSPARENT))
	{
		GetWindowRect(hChild, &rc);
		ScreenToClient(hWnd, (POINT *)&rc.left);
		ScreenToClient(hWnd, (POINT *)&rc.right);
		if (RectInRegion(hRgn, &rc))
		{
			hRgnChild = CreateRectRgn(rc.left, rc.top, rc.right, rc.bottom);
			CombineRgn(hRgn, hRgn, hRgnChild, RGN_DIFF);
			DeleteObject(hRgnChild);
		}
	}
	for (hNext = GetTopWindow(hChild); hNext; hNext = GetWindow(hNext, GW_HWNDNEXT))
		SDlgExcludeWindow(hWnd, hRgn, hNext);
}

BOOL __stdcall SDlgBltToWindowInclusive(HWND hWnd, HRGN hRgn, int nX, int nY, BYTE *pbBits, RECT *prc,
	SIZE *ptSize, int nReserved, DWORD dwPattern, DWORD dwRop)
{
	RECT rc;

	if (prc)
	{
		rc.left = prc->left;
		rc.top = prc->top;
		rc.right = prc->right + 1;
		rc.bottom = prc->bottom + 1;
		prc = &rc;
	}
	return SDlgBltToWindow(hWnd, hRgn, nX, nY, pbBits, prc, ptSize, nReserved, dwPattern, dwRop);
}

BOOL __cdecl SDlgCheckTimers(void)
{
	DWORD dwNow;
	DWORD dwElapsed;
	TIMERREC *ptDue;

	ptDue = NULL;
	dwNow = GetTickCount();
	STORM_ITERATE(TIMERREC, sgtDlgTimers, ptTimer)
	{
		dwElapsed = dwNow - ptTimer->dwLastTick;
		if (dwElapsed < ptTimer->uPeriod)
			continue;
		if (dwElapsed > ptTimer->uPeriod * 2)
			ptTimer->dwLastTick = dwNow;
		else
			ptTimer->dwLastTick += ptTimer->uPeriod;
		if (ptTimer->pfnTimer)
		{
			ptDue = ptTimer;
			break;
		}
		PostMessageA(ptTimer->hWnd, WM_TIMER, ptTimer->uId, 0);
	}
	if (ptDue)
		ptDue->pfnTimer(ptDue->hWnd, WM_TIMER, ptDue->uId, dwNow);
	return TRUE;
}

HWND __stdcall SDlgCreateDialogIndirectParam(HINSTANCE hInstance, DLGTEMPLATE *ptTemplate, HWND hParent,
	DLGPROC pfnDialog, LPARAM lParam)
{
	if (!sgfDlgClassesRegistered && !SDlgRegisterClasses())
		return NULL;
	return SDlgCreateIndirect(hInstance, ptTemplate, hParent, pfnDialog, lParam);
}

BOOL __fastcall SDlgRegisterClasses(void)
{
	WNDCLASSA tClass;

	sgfDlgClassesRegistered = TRUE;
	SMemZero(&tClass, sizeof(tClass));
	tClass.style = CS_DBLCLKS;
	tClass.lpfnWndProc = SDlgWindowProc;
	tClass.cbWndExtra = DLGWINDOWEXTRA;
	tClass.hInstance = GetModuleHandleA(NULL);
	tClass.hCursor = LoadCursorA(NULL, IDC_ARROW);
	tClass.lpszClassName = "SDlgDialog";
	if (!RegisterClassA(&tClass))
		return FALSE;
	SMemZero(&tClass, sizeof(tClass));
	GetClassInfoA(GetModuleHandleA(NULL), "Static", &tClass);
	tClass.lpfnWndProc = SDlgStaticProc;
	tClass.style &= ~CS_PARENTDC;
	tClass.hInstance = GetModuleHandleA(NULL);
	tClass.hCursor = LoadCursorA(NULL, IDC_ARROW);
	tClass.hbrBackground = (HBRUSH)GetStockObject(LTGRAY_BRUSH);
	tClass.lpszClassName = "SDlgStatic";
	return RegisterClassA(&tClass) != 0;
}

LRESULT CALLBACK SDlgStaticProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	PAINTSTRUCT tPaint;
	DRAWITEMSTRUCT tDraw;
	ABC tWidths;
	RECT rc;
	UINT uFormat;
	HDC hDC;
	int nLength;
	char *pszText;
	DWORD dwStyle;

	switch (uMsg)
	{
	case WM_DESTROY:
		RemovePropA(hWnd, "SDlg_Font");
		break;
	case WM_ERASEBKGND:
		if ((GetWindowLongA(hWnd, GWL_EXSTYLE) & WS_EX_TRANSPARENT) || SDlgFindBitmap(hWnd, 65535))
			return 0;
		break;
	case WM_GETDLGCODE:
		return DLGC_STATIC;
	case WM_GETFONT:
		return (LRESULT)GetPropA(hWnd, "SDlg_Font");
	case WM_LBUTTONDBLCLK:
		if (GetWindowLongA(hWnd, GWL_STYLE) & SS_NOTIFY)
			SendMessageA(GetParent(hWnd), WM_COMMAND,
				(GetWindowLongA(hWnd, GWL_ID) & 65535) | (STN_DBLCLK << 16), (LPARAM)hWnd);
		break;
	case WM_LBUTTONDOWN:
		if (GetWindowLongA(hWnd, GWL_STYLE) & SS_NOTIFY)
			SendMessageA(GetParent(hWnd), WM_COMMAND, GetWindowLongA(hWnd, GWL_ID) & 65535, (LPARAM)hWnd);
		break;
	case WM_PAINT:
		hDC = SDlgBeginPaint(hWnd, &tPaint);
		SelectObject(hDC, (HGDIOBJ)GetPropA(hWnd, "SDlg_Font"));
		SetBkMode(hDC, TRANSPARENT);
		SMemZero(&tDraw, sizeof(tDraw));
		tDraw.CtlType = ODT_STATIC;
		tDraw.CtlID = GetDlgCtrlID(hWnd);
		tDraw.itemAction = ODA_DRAWENTIRE;
		tDraw.hwndItem = hWnd;
		tDraw.hDC = hDC;
		GetClientRect(hWnd, &tDraw.rcItem);

		if (!SDlgSendMessage(GetParent(hWnd), WM_DRAWITEM, GetDlgCtrlID(hWnd), (LPARAM)&tDraw))
		{
			nLength = GetWindowTextLengthA(hWnd);
#line 320
			pszText = (char *)SMemAlloc(nLength + 1, D2_THIS_FILE, __LINE__, 0);
			GetWindowTextA(hWnd, pszText, nLength + 1);
			uFormat = DT_NOCLIP | DT_EXPANDTABS | DT_WORDBREAK;
			dwStyle = GetWindowLongA(hWnd, GWL_STYLE);
			if (dwStyle & SS_CENTER)
				uFormat = DT_NOCLIP | DT_EXPANDTABS | DT_WORDBREAK | DT_CENTER;
			else if (dwStyle & SS_RIGHT)
				uFormat = DT_NOCLIP | DT_EXPANDTABS | DT_WORDBREAK | DT_RIGHT;
			SMemZero(&tWidths, sizeof(tWidths));
			GetCharABCWidthsA(hDC, 'W', 'W', &tWidths);
			GetClientRect(hWnd, &rc);
			rc.left += 1 - tWidths.abcA;
			rc.top++;
			SetTextColor(hDC, RGB(0, 0, 0));
			DrawTextA(hDC, pszText, nLength, &rc, uFormat);
			GetClientRect(hWnd, &rc);
			rc.left -= tWidths.abcA;
			rc.right--;
			rc.bottom--;
			SetTextColor(hDC, RGB(255, 255, 255));
			SendMessageA(GetParent(hWnd), WM_CTLCOLORSTATIC, (WPARAM)hDC, (LPARAM)hWnd);
			DrawTextA(hDC, pszText, nLength, &rc, uFormat);
#line 374
			SMemFree(pszText, D2_THIS_FILE, __LINE__, 0);
		}
		SDlgEndPaint(hWnd, &tPaint);
		return 0;
	case WM_SETFONT:
		SetPropA(hWnd, "SDlg_Font", (HANDLE)wParam);
		if (!(lParam & 1))
			break;
	case WM_SETTEXT:
		InvalidateRect(hWnd, NULL, TRUE);
		break;
	}
	return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK SDlgWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	PAINTSTRUCT tPaint;
	HDC hDC;
	HWND hParent;
	LRESULT lResult;

	switch (uMsg)
	{
	case WM_CREATE:
		SetCursor(LoadCursorA(NULL, IDC_ARROW));
		break;
	case WM_DESTROY:
		RemovePropA(hWnd, "SDlg_Font");
		SDlgFreeWindowBitmaps(hWnd);
		break;
	case WM_DRAWITEM:
		if (((DRAWITEMSTRUCT *)lParam)->CtlType == ODT_BUTTON)
			return SDlgDrawButton((DRAWITEMSTRUCT *)lParam);
		break;
	case WM_ERASEBKGND:
		if ((GetWindowLongA(hWnd, GWL_EXSTYLE) & WS_EX_TRANSPARENT) || SDlgFindBitmap(hWnd, 65535))
			return 0;
		break;
	case WM_GETFONT:
		return (LRESULT)GetPropA(hWnd, "SDlg_Font");
	case WM_NCDESTROY:
		hDC = GetDC(hWnd);
		SelectObject(hDC, GetStockObject(SYSTEM_FONT));
		ReleaseDC(hWnd, hDC);
		DeleteObject((HGDIOBJ)SendMessageA(hWnd, WM_GETFONT, 0, 0));
		break;
	case WM_PAINT:
		SDlgBeginPaint(hWnd, &tPaint);
		SDlgEndPaint(hWnd, &tPaint);
		if (GetPropA(hWnd, "SDlg_Modal") && IsWindowEnabled(GetParent(hWnd)))
		{
			EnableWindow(GetParent(hWnd), FALSE);
			hParent = GetParent(hWnd);
			if (GetActiveWindow() == hParent)
				SetActiveWindow(hWnd);
		}
		return 0;
	case WM_SETFONT:
		SetPropA(hWnd, "SDlg_Font", (HANDLE)wParam);
		break;
	case WM_SHOWWINDOW:
		if (!wParam && (!lParam || lParam == SW_PARENTCLOSING) && GetPropA(hWnd, "SDlg_Modal"))
			EnableWindow(GetParent(hWnd), TRUE);
		break;
	}
	if (sgfDlgCallDialogProc)
	{
		sgfDlgCallDialogProc = FALSE;
		lResult = CallWindowProcA((WNDPROC)GetWindowLongA(hWnd, DWL_DLGPROC), hWnd, uMsg, wParam, lParam);
	}
	else
		lResult = DefDlgProcA(hWnd, uMsg, wParam, lParam);
	if (uMsg == WM_NCCREATE)
		SetWindowLongA(hWnd, DWL_DLGPROC, *(LONG *)lParam);
	return lResult;
}

void __fastcall SDlgFreeWindowBitmaps(HWND hWnd)
{
	HWND hChild;

	STORM_ITERATE(BITMAPREC, sgtDlgBitmapList, ptBitmap)
		if (SDlgBitmapOfWindow(ptBitmap, hWnd))
			STORM_ITERATE_DELETE
	for (hChild = GetTopWindow(hWnd); hChild; hChild = GetWindow(hChild, GW_HWNDNEXT))
		SDlgFreeWindowBitmaps(hChild);
}

BOOL __fastcall SDlgDrawButton(DRAWITEMSTRUCT *ptDraw)
{
	RECT rcClient;
	RECT rcInset;
	RECT rcText;
	SIZE tSize;
	HDC hDC;
	BOOL fPushed;
	BOOL fDisabled;
	BOOL fPushButton;
	DWORD dwStyle;
	DWORD dwMask;
	BITMAPREC *ptBitmap;
	int nLength;
	char *pszText;
	UINT uFormat;

	GetClientRect(ptDraw->hwndItem, &rcClient);
	hDC = GetDC(ptDraw->hwndItem);
	fPushed = ptDraw->itemState & ODS_SELECTED;
	if (SendMessageA(ptDraw->hwndItem, BM_GETSTATE, 0, 0) & BST_CHECKED)
		fPushed = TRUE;
	fDisabled = (ptDraw->itemState & (ODS_GRAYED | ODS_DISABLED)) != 0;
	dwStyle = GetWindowLongA(ptDraw->hwndItem, GWL_STYLE);
	if (GetPropA(ptDraw->hwndItem, "SDlg_OrigStyle"))
		dwStyle = (DWORD)(INT_PTR)GetPropA(ptDraw->hwndItem, "SDlg_OrigStyle");
	dwStyle &= 15;
	if (dwStyle == BS_PUSHBUTTON || dwStyle == BS_DEFPUSHBUTTON || dwStyle == BS_OWNERDRAW)
		fPushButton = TRUE;
	else
		fPushButton = FALSE;
	rcInset.left = 0;
	rcInset.top = 0;
	rcInset.right = 0;
	rcInset.bottom = 0;
	if (!fPushButton)
	{
		rcInset.left = 1;
		rcInset.bottom = -1;
	}
	if (fPushed)
	{
		if (fDisabled)
			dwMask = 1024;
		else
			dwMask = ptDraw->itemState & ODS_FOCUS ? 128 : 64;
	}
	else
	{
		if (fDisabled)
			dwMask = 256;
		else
			dwMask = ptDraw->itemState & ODS_FOCUS ? 32 : 16;
	}
	ptBitmap = SDlgFindBitmap(ptDraw->hwndItem, dwMask);
	if (ptBitmap)
		SDlgDrawBitmap(ptDraw->hwndItem, dwMask, NULL, 0, 0, &rcInset,
			fPushButton ? DLG_BLIT_TILE | DLG_BLIT_LOCK : 0);
	else
	{
		SDlgDrawBitmap(ptDraw->hwndItem, 1, NULL, 1 - fPushed, 1 - fPushed, &rcInset,
			fPushButton ? DLG_BLIT_TILE | DLG_BLIT_LOCK : 0);
		if (fPushButton)
			DrawEdge(hDC, &rcClient, fPushed ? EDGE_SUNKEN : BDR_RAISEDOUTER, BF_RECT);
	}
	nLength = GetWindowTextLengthA(ptDraw->hwndItem);
#line 588
	pszText = (char *)SMemAlloc(nLength + 1, D2_THIS_FILE, __LINE__, 0);
	GetWindowTextA(ptDraw->hwndItem, pszText, nLength + 1);
	SelectObject(hDC, GetCurrentObject(ptDraw->hDC, OBJ_FONT));
	SetTextAlign(hDC, TA_LEFT | TA_TOP | TA_NOUPDATECP);
	SetBkMode(hDC, TRANSPARENT);
	rcText.left = rcClient.left + 3;
	rcText.top = rcClient.top + 3;
	rcText.right = rcClient.right - 1;
	rcText.bottom = rcClient.bottom - 1;
	if (fPushButton)
	{
		dwStyle = GetWindowLongA(ptDraw->hwndItem, GWL_STYLE);
		tSize.cx = 16;
		tSize.cy = 16;
		GetTextExtentPoint32A(hDC, "~,_Oy", 5, &tSize);
		if (dwStyle & BS_BOTTOM)
			rcText.top += rcText.bottom - tSize.cy - 6;
		else if ((dwStyle & BS_VCENTER) || !(dwStyle & BS_TOP))
		{
			rcText.top += (rcText.bottom - tSize.cy - rcText.top) / 2 + 1;
		}
		if (fPushed)
		{
			rcText.left++;
			rcText.top++;
			rcText.right++;
			rcText.bottom++;
		}
	}
	else if (ptBitmap)
	{
		rcText.top--;
		rcText.left += ptBitmap->tSourceRect.right - ptBitmap->tSourceRect.left + 6;
	}
	SetTextColor(hDC, RGB(0, 0, 0));
	uFormat = fPushButton != FALSE;
	DrawTextA(hDC, pszText, nLength, &rcText, uFormat);
	rcText.left--;
	rcText.top--;
	rcText.right--;
	rcText.bottom--;
	SetTextColor(hDC, fDisabled ? RGB(128, 128, 128) : RGB(255, 255, 255));
	DrawTextA(hDC, pszText, nLength, &rcText, uFormat);
#line 635
	SMemFree(pszText, D2_THIS_FILE, __LINE__, 0);
	if (fPushButton && (ptDraw->itemState & ODS_FOCUS) && !SDlgFindBitmap(ptDraw->hwndItem, 160))
	{
		rcText.left = rcClient.left + fPushed + 4;
		rcText.top = rcClient.top + fPushed + 4;
		rcText.right = rcClient.right + fPushed - 3;
		rcText.bottom = rcClient.bottom + fPushed - 3;
		DrawFocusRect(hDC, &rcText);
	}
	ReleaseDC(ptDraw->hwndItem, hDC);
	return TRUE;
}

HWND __fastcall SDlgCreateIndirect(HINSTANCE hInstance, DLGTEMPLATE *ptTemplate, HWND hParent,
	DLGPROC pfnDialog, LPARAM lParam)
{
	HWND hFrame;
	BOOL fEx;
	DLGTEMPLATE tHeader;
	WCHAR *pszTitle;
	WORD wPoint;
	WORD wWeight;
	WORD wItalic;
	WCHAR *pszFace;
	BYTE *pbItem;
	char szClass[256];
	char szFace[256];
	char szTitle[256];
	char szText[256];
	TEXTMETRICA tMetrics;
	HFONT hFont;
	HDC hDC;
	HDC hMemDC;
	HGDIOBJ hOld;
	BOOL fTrueType;
	int nUnitX;
	int nUnitY;
	DWORD dwStyle;
	DWORD dwExStyle;
	RECT rc;
	int nScreenX;
	int nScreenY;
	int nWidth;
	int nHeight;
	int nX;
	int nY;
	HWND hDlg;
	HWND hFocus;
	HWND hControl;
	int i;
	int nAlign;
	WORD *pwClass;
	WORD *pwTitle;
	BYTE *pbData;
	DLGITEMTEMPLATE *ptItem;
	DWORD dwItemStyle;
	DWORD dwItemExStyle;
	HDC hDlgDC;
	HWND hChild;
	DWORD dwOldStyle;
	DWORD dwNewStyle;

	hFrame = SDrawGetFrameWindow(NULL);
	if (!hParent)
		hParent = hFrame;
	fEx = FALSE;
	if (*(DWORD *)ptTemplate == DLG_TEMPLATE_EX)
	{
		fEx = TRUE;
		SDlgParseExtendedTemplate(ptTemplate, &tHeader, &pszTitle, &wPoint, &wWeight, &wItalic, &pszFace,
			&pbItem);
	}
	else
		SDlgParseTemplate(ptTemplate, &tHeader, &pszTitle, &wPoint, &wWeight, &wItalic, &pszFace, &pbItem);
	szTitle[0] = 0;
	szFace[0] = 0;
	if (pszTitle && *pszTitle && *pszTitle != 65535)
		wcstombs(szTitle, pszTitle, 255);
	if (pszFace && *pszFace && *pszFace != 65535)
		wcstombs(szFace, pszFace, 255);
	hFont = NULL;
	if (szFace[0])
	{
		if (sgptDlgFont)
			hFont = CreateFontA(-MulDiv(sgptDlgFont->nPoint, 96, 72), 0, 0, 0, sgptDlgFont->nWeight, 0, 0,
				0, DEFAULT_CHARSET, 0, 0, 0, sgptDlgFont->nPitchAndFamily, sgptDlgFont->szFace);
		else
			hFont = CreateFontA(-MulDiv((short)wPoint, 96, 72), 0, 0, 0, (short)wWeight, (short)wItalic, 0, 0,
				DEFAULT_CHARSET, 0, 0, 0, 0, szFace);
		if (hFont)
		{
			hDC = GetDC(hParent);
			hMemDC = CreateCompatibleDC(hDC);
			hOld = SelectObject(hMemDC, hFont);
			SMemZero(&tMetrics, sizeof(tMetrics));
			GetTextMetricsA(hMemDC, &tMetrics);
			fTrueType = (tMetrics.tmPitchAndFamily >> 2) & 1;
			SelectObject(hMemDC, hOld);
			DeleteDC(hMemDC);
			ReleaseDC(hParent, hDC);
			if (!fTrueType)
			{
				DeleteObject(hFont);
				if (sgptDlgFont)
					hFont = CreateFontA(-MulDiv(sgptDlgFont->nPoint, 96, 72), 0, 0, 0,
						sgptDlgFont->nWeight, 0, 0, 0, DEFAULT_CHARSET, 0, 0, 0, FF_SWISS, "Arial");
				else
					hFont = CreateFontA(-MulDiv((short)wPoint, 96, 72), 0, 0, 0, (short)wWeight,
						(short)wItalic, 0, 0, DEFAULT_CHARSET, 0, 0, 0, FF_SWISS, "Arial");
			}
		}
	}
	nUnitX = 8;
	nUnitY = 16;
	if (hFont)
		SDlgGetBaseUnits(hFont, &nUnitX, &nUnitY);
	dwStyle = tHeader.style & ~WS_VISIBLE;
	dwExStyle = tHeader.dwExtendedStyle | WS_EX_CONTROLPARENT
		| (dwStyle & DS_MODALFRAME ? WS_EX_DLGMODALFRAME : 0);
	rc.left = tHeader.x * nUnitX / 4;
	rc.top = tHeader.y * nUnitY / 8;
	rc.right = tHeader.cx * nUnitX / 4 + rc.left - 1;
	rc.bottom = tHeader.cy * nUnitY / 8 + rc.top - 1;
	AdjustWindowRectEx(&rc, dwStyle & 0xFFFF0000, FALSE, dwExStyle);
	SDrawGetScreenSize(&nScreenX, &nScreenY, NULL);
	nWidth = rc.right - rc.left + 1;
	nHeight = rc.bottom - rc.top + 1;
	if (dwStyle & DS_CENTER)
		nX = (nScreenX - nWidth) >> 1;
	else
		nX = tHeader.x * nUnitX / 4;
	if (dwStyle & DS_CENTER)
		nY = (nScreenY - nHeight) >> 1;
	else
		nY = tHeader.y * nUnitY / 8;
	nX = max(0, min(nX, nScreenX - nWidth));
	nY = max(0, min(nY, nScreenY - nHeight));
	if (hFrame && IsIconic(hFrame))
	{
		ShowWindow(hFrame, SW_MAXIMIZE);
		while (SDlgPumpMessage(NULL))
			;
		SetActiveWindow(hParent);
		SetFocus(hParent);
	}
	hDlg = CreateWindowExA(dwExStyle, "SDlgDialog", szTitle, dwStyle, nX, nY, nWidth, nHeight, hParent, NULL,
		hInstance, (LPVOID)pfnDialog);
	if (!hDlg)
		return NULL;
	hDlgDC = GetDC(hDlg);
	SelectObject(hDlgDC, hFont);
	ReleaseDC(hDlg, hDlgDC);
	SetPropA(hDlg, "SDlg_EndDialog", NULL);
	SetPropA(hDlg, "SDlg_EndResult", NULL);
	hFocus = hDlg;
	ptItem = (DLGITEMTEMPLATE *)pbItem;
	for (i = 0; i < (int)tHeader.cdit; i++)
	{
		nAlign = (int)((BYTE *)ptItem - (BYTE *)ptTemplate) & 3;
		if (nAlign)
			ptItem = (DLGITEMTEMPLATE *)((BYTE *)ptItem + 4 - nAlign);
		if (fEx)
			ptItem = (DLGITEMTEMPLATE *)((BYTE *)ptItem + 4);
		pwClass = (WORD *)(ptItem + 1);
		if (fEx)
			pwClass++;
		if (*pwClass == 65535)
			pwTitle = pwClass + 2;
		else
			pwTitle = pwClass + wcslen((WCHAR *)pwClass) + 1;
		if (*pwTitle == 65535)
			pbData = (BYTE *)(pwTitle + 3);
		else
			pbData = (BYTE *)(pwTitle + wcslen((WCHAR *)pwTitle) + 2);
		szClass[0] = 0;
		szText[0] = 0;
		if (*pwClass == 65535)
		{
			switch (pwClass[1])
			{
			case 128:
				SStrCopy(szClass, "Button", sizeof(szClass));
				break;
			case 129:
				SStrCopy(szClass, "Edit", sizeof(szClass));
				break;
			case 130:
				SStrCopy(szClass, "SDlgStatic", sizeof(szClass));
				break;
			case 131:
				SStrCopy(szClass, "Listbox", sizeof(szClass));
				break;
			case 132:
				SStrCopy(szClass, "Scrollbar", sizeof(szClass));
				break;
			case 133:
				SStrCopy(szClass, "Combobox", sizeof(szClass));
				break;
			}
		}
		else
			wcstombs(szClass, (WCHAR *)pwClass, 255);
		if (*pwTitle != 65535)
			wcstombs(szText, (WCHAR *)pwTitle, 255);
		dwItemStyle = fEx ? ptItem->dwExtendedStyle : ptItem->style;
		dwItemExStyle = fEx ? ptItem->style : ptItem->dwExtendedStyle;
		hControl = CreateWindowExA(dwItemExStyle, szClass, szText, dwItemStyle, ptItem->x * nUnitX / 4,
			ptItem->y * nUnitY / 8, ptItem->cx * nUnitX / 4, ptItem->cy * nUnitY / 8, hDlg,
			(HMENU)(UINT_PTR)ptItem->id, hInstance, pbData);
		SetPropA(hControl, "SDlg_WndProc", (HANDLE)(INT_PTR)GetWindowLongA(hControl, GWL_WNDPROC));
		SetWindowLongA(hControl, GWL_WNDPROC, (LONG)(INT_PTR)SDlgControlProc);
		if (hControl && hFont)
			SendMessageA(hControl, WM_SETFONT, (WPARAM)hFont, 0);
		ShowWindow(hControl, SW_SHOW);
		if (hControl && hFocus == hDlg && !(ptItem->style & WS_DISABLED) && _stricmp(szClass, "Static")
			&& _stricmp(szClass, "SDlgStatic"))
			hFocus = hControl;
		ptItem = (DLGITEMTEMPLATE *)(pbData + ((WORD *)pbData)[-1]);
	}
	if (hFont)
		SendMessageA(hDlg, WM_SETFONT, (WPARAM)hFont, 0);
	if (!SendMessageA(hDlg, WM_INITDIALOG, (WPARAM)hFocus, lParam))
		hFocus = NULL;
	for (hChild = GetTopWindow(hDlg); hChild; hChild = GetWindow(hChild, GW_HWNDNEXT))
	{
		if (!SDlgFindBitmap(hChild, 65535))
			continue;
		dwOldStyle = GetWindowLongA(hChild, GWL_STYLE);
		SetPropA(hChild, "SDlg_OrigStyle", (HANDLE)(INT_PTR)dwOldStyle);
		szClass[0] = 0;
		GetClassNameA(hChild, szClass, sizeof(szClass));
		if (!_stricmp(szClass, "Button")
			&& ((dwOldStyle & 15) == BS_PUSHBUTTON || (dwOldStyle & 15) == BS_DEFPUSHBUTTON))
			dwNewStyle = dwOldStyle | BS_OWNERDRAW;
		else if (!_stricmp(szClass, "ComboBox") || !_stricmp(szClass, "ListBox"))
			dwNewStyle = dwOldStyle | CBS_OWNERDRAWFIXED;
		else
			continue;
		if (dwNewStyle != dwOldStyle)
			SetWindowLongA(hChild, GWL_STYLE, dwNewStyle);
	}
	if (!GetPropA(hDlg, "SDlg_EndDialog"))
	{
		ShowWindow(hDlg, SW_SHOWNORMAL);
		if (hFocus)
			SetFocus(hFocus);
	}
	return hDlg;
}

void __fastcall SDlgGetBaseUnits(HFONT hFont, int *pnUnitX, int *pnUnitY)
{
	HDC hScreenDC;
	HDC hDC;
	HGDIOBJ hOld;
	SIZE tSize;
	TEXTMETRICA tMetrics;

	hScreenDC = GetDC(GetDesktopWindow());
	hDC = CreateCompatibleDC(hScreenDC);
	hOld = SelectObject(hDC, hFont);
	if (GetTextExtentPoint32A(hDC, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz", 52, &tSize))
		*pnUnitX = (tSize.cx / 26 + 1) / 2;
	if (GetTextMetricsA(hDC, &tMetrics))
		*pnUnitY = tMetrics.tmHeight;
	SelectObject(hDC, hOld);
	DeleteDC(hDC);
	ReleaseDC(GetDesktopWindow(), hScreenDC);
}

LRESULT CALLBACK SDlgControlProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	DWORD dwStyle;
	WNDPROC pfnProc;
	LRESULT lResult;

	switch (uMsg)
	{
	case BM_SETCHECK:
		if (wParam == BST_CHECKED)
			break;
	case WM_PAINT:
	case BM_SETSTATE:
		if (SDlgIsButton(hWnd, NULL))
		{
			dwStyle = GetWindowLongA(hWnd, GWL_STYLE);
			if ((dwStyle & 15) == BS_RADIOBUTTON || (dwStyle & 15) == BS_AUTORADIOBUTTON)
				SetWindowLongA(hWnd, GWL_STYLE, (dwStyle & ~4) | BS_OWNERDRAW);
		}
		break;
	case BM_SETSTYLE:
		if ((GetWindowLongA(hWnd, GWL_STYLE) & 15) == BS_OWNERDRAW && wParam != BS_OWNERDRAW)
			return 0;
		break;
	case WM_ERASEBKGND:
		if ((GetWindowLongA(hWnd, GWL_EXSTYLE) & WS_EX_TRANSPARENT) || SDlgFindBitmap(hWnd, 65535))
			return 0;
		break;
	case WM_STYLECHANGING:
	case WM_STYLECHANGED:
		return 0;
	case WM_GETDLGCODE:
		if (SDlgIsButton(hWnd, NULL))
			return (GetFocus() == hWnd ? DLGC_DEFPUSHBUTTON : DLGC_UNDEFPUSHBUTTON) | DLGC_BUTTON;
		break;
	case WM_KEYUP:
		if (wParam == VK_SNAPSHOT)
		{
			SDrawCaptureScreen(NULL);
			SetFocus(hWnd);
		}
		break;
	case WM_NCDESTROY:
		RemovePropA(hWnd, "SDlg_WndProc");
		if (GetPropA(hWnd, "SDlg_OrigStyle"))
			RemovePropA(hWnd, "SDlg_OrigStyle");
		break;
	case WM_SYSKEYDOWN:
	case WM_SYSKEYUP:
		SendMessageA(GetParent(hWnd), uMsg, wParam, lParam);
		break;
	}
	if (uMsg != WM_NCDESTROY && (pfnProc = (WNDPROC)GetPropA(hWnd, "SDlg_WndProc")) != NULL)
		lResult = CallWindowProcA(pfnProc, hWnd, uMsg, wParam, lParam);
	else
		lResult = DefWindowProcA(hWnd, uMsg, wParam, lParam);
	return lResult;
}

BOOL __fastcall SDlgPumpMessage(HWND hDlg)
{
	MSG tMsg;

	if (PeekMessageA(&tMsg, NULL, 0, 0, PM_REMOVE))
	{
		if (tMsg.message == WM_QUIT)
		{
			PostQuitMessage(tMsg.wParam);
			return TRUE;
		}
		if (!hDlg || !IsDialogMessageA(hDlg, &tMsg))
		{
			TranslateMessage(&tMsg);
			DispatchMessageA(&tMsg);
		}
		return TRUE;
	}
	SDlgCheckTimers();
	SDlgUpdateCursor();
	return FALSE;
}

BOOL __fastcall SDlgIsButton(HWND hWnd, BOOL *pfOwnerDraw)
{
	char szClass[256];
	DWORD dwStyle;

	if (pfOwnerDraw)
		*pfOwnerDraw = FALSE;
	if (!IsWindow(hWnd))
		return FALSE;
	szClass[0] = 0;
	GetClassNameA(hWnd, szClass, sizeof(szClass));
	if (_stricmp(szClass, "Button"))
		return FALSE;
	dwStyle = GetWindowLongA(hWnd, GWL_STYLE);
	if (pfOwnerDraw)
		*pfOwnerDraw = (dwStyle & 15) == BS_OWNERDRAW;
	return TRUE;
}

void __fastcall SDlgParseTemplate(DLGTEMPLATE *ptTemplate, DLGTEMPLATE *ptHeader, WCHAR **ppszTitle,
	WORD *pwPoint, WORD *pwWeight, WORD *pwItalic, WCHAR **ppszFace, BYTE **ppbItems)
{
	WCHAR *psz;

	SMemCopy(ptHeader, ptTemplate, sizeof(DLGTEMPLATE));
	psz = (WCHAR *)((BYTE *)ptTemplate + sizeof(DLGTEMPLATE));
	if (*psz && *psz != 65535)
		psz += wcslen(psz) + 1;
	else
		psz++;
	if (*psz && *psz != 65535)
		*ppszTitle = psz + wcslen(psz) + 1;
	else
		*ppszTitle = psz + 1;
	if (ptHeader->style & DS_SETFONT)
	{
		*pwPoint = (*ppszTitle)[wcslen(*ppszTitle) + 1];
		*pwWeight = 0;
		*pwItalic = 0;
		*ppszFace = *ppszTitle + wcslen(*ppszTitle) + 2;
		*ppbItems = (BYTE *)(*ppszFace + wcslen(*ppszFace) + 1);
	}
	else
	{
		*pwPoint = 0;
		*pwWeight = 0;
		*pwItalic = 0;
		*ppszFace = NULL;
		*ppbItems = (BYTE *)(*ppszTitle + wcslen(*ppszTitle) + 1);
	}
}

void __fastcall SDlgParseExtendedTemplate(DLGTEMPLATE *ptTemplate, DLGTEMPLATE *ptHeader, WCHAR **ppszTitle,
	WORD *pwPoint, WORD *pwWeight, WORD *pwItalic, WCHAR **ppszFace, BYTE **ppbItems)
{
	WCHAR *psz;
	DWORD dwStyle;

	SMemCopy(ptHeader, (BYTE *)ptTemplate + 8, sizeof(DLGTEMPLATE));
	dwStyle = ptHeader->style;
	ptHeader->style = ptHeader->dwExtendedStyle;
	ptHeader->dwExtendedStyle = dwStyle;
	psz = (WCHAR *)((BYTE *)ptTemplate + 8 + sizeof(DLGTEMPLATE));
	if (*psz && *psz != 65535)
		psz += wcslen(psz) + 1;
	else
		psz++;
	if (*psz && *psz != 65535)
		*ppszTitle = psz + wcslen(psz) + 1;
	else
		*ppszTitle = psz + 1;
	if (ptHeader->style & DS_SETFONT)
	{
		psz = *ppszTitle + wcslen(*ppszTitle) + 1;
		*pwPoint = *psz++;
		*pwWeight = *psz++;
		*pwItalic = *psz++ & 1;
		*ppszFace = psz;
		*ppbItems = (BYTE *)(*ppszFace + wcslen(*ppszFace) + 1);
	}
	else
	{
		*pwPoint = 0;
		*pwWeight = 0;
		*pwItalic = 0;
		*ppszFace = NULL;
		*ppbItems = (BYTE *)(*ppszTitle + wcslen(*ppszTitle) + 1);
	}
}

LRESULT __fastcall SDlgSendMessage(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	sgfDlgCallDialogProc = TRUE;
	return SendMessageA(hWnd, uMsg, wParam, lParam);
}

HWND __stdcall SDlgCreateDialogParam(HINSTANCE hInstance, const char *pszName, HWND hParent,
	DLGPROC pfnDialog, LPARAM lParam)
{
	DLGTEMPLATE *ptTemplate;

	ptTemplate = SDlgLoadTemplate(hInstance, pszName);
	if (!ptTemplate)
		return NULL;
	return SDlgCreateDialogIndirectParam(GetModuleHandleA(NULL), ptTemplate, hParent, pfnDialog, lParam);
}

DLGTEMPLATE *__fastcall SDlgLoadTemplate(HINSTANCE hInstance, const char *pszName)
{
	HRSRC hResource;
	HGLOBAL hData;

	hResource = FindResourceA(hInstance, pszName, RT_DIALOG);
	if (!hResource)
		return NULL;
	hData = LoadResource(hInstance, hResource);
	if (!hData)
		return NULL;
	return (DLGTEMPLATE *)LockResource(hData);
}

INT_PTR __stdcall SDlgDefDialogProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	char szClass[256];

	switch (uMsg)
	{
	case WM_CLOSE:
		SDlgEndDialog(hDlg, 0);
		return 0;
	case WM_INITDIALOG:
		return TRUE;
	case WM_CTLCOLORSTATIC:
		szClass[0] = 0;
		GetClassNameA((HWND)lParam, szClass, sizeof(szClass));
		if (!_stricmp(szClass, "SDlgStatic"))
		{
			SetTextColor((HDC)wParam, RGB(255, 255, 255));
			SetBkMode((HDC)wParam, TRANSPARENT);
			return (INT_PTR)GetStockObject(NULL_BRUSH);
		}
	case WM_CTLCOLOREDIT:
	case WM_CTLCOLORLISTBOX:
		SetTextColor((HDC)wParam, RGB(255, 255, 255));
		SetBkColor((HDC)wParam, RGB(0, 0, 0));
		SetBkMode((HDC)wParam, OPAQUE);
		return (INT_PTR)GetStockObject(BLACK_BRUSH);
	}
	return 0;
}

BOOL __fastcall SDlgDestroy(void)
{
	TIMERREC *ptTimer;
	BITMAPREC *ptBitmap;

	SDlgSetCursor(NULL, NULL, NULL, DLG_CURSOR_ARROW);
	while ((ptTimer = sgtDlgTimers.Head()) != NULL)
		SDlgKillTimer(ptTimer->hWnd, ptTimer->uId);
	sgtDlgBitmapList.DeleteAll();
	if (sgptDlgFont)
	{
		delete sgptDlgFont;
		sgptDlgFont = NULL;
	}
	return TRUE;
}

INT_PTR __stdcall SDlgDialogBoxIndirectParam(HINSTANCE hInstance, DLGTEMPLATE *ptTemplate, HWND hParent,
	DLGPROC pfnDialog, LPARAM lParam)
{
	HWND hDlg;
	INT_PTR nResult;

	if (!sgfDlgClassesRegistered && !SDlgRegisterClasses())
		return -1;
	hDlg = SDlgCreateIndirect(hInstance, ptTemplate, hParent, pfnDialog, lParam);
	if (!hDlg)
		return -1;
	if (hParent && hParent != GetDesktopWindow())
	{
		SetPropA(hDlg, "SDlg_Modal", (HANDLE)1);
		if (!IsIconic(hParent))
			EnableWindow(hParent, FALSE);
	}
	while (!GetPropA(hDlg, "SDlg_EndDialog"))
		SDlgPumpMessage(hDlg);
	nResult = (INT_PTR)GetPropA(hDlg, "SDlg_EndResult");
	RemovePropA(hDlg, "SDlg_EndDialog");
	RemovePropA(hDlg, "SDlg_EndResult");
	RemovePropA(hDlg, "SDlg_Modal");
	DestroyWindow(hDlg);
	if (hParent && hParent != GetDesktopWindow())
		EnableWindow(hParent, TRUE);
	return nResult;
}

INT_PTR __stdcall SDlgDialogBoxParam(HINSTANCE hInstance, const char *pszName, HWND hParent,
	DLGPROC pfnDialog, LPARAM lParam)
{
	DLGTEMPLATE *ptTemplate;

	ptTemplate = SDlgLoadTemplate(hInstance, pszName);
	if (!ptTemplate)
		return -1;
	return SDlgDialogBoxIndirectParam(GetModuleHandleA(NULL), ptTemplate, hParent, pfnDialog, lParam);
}

BOOL __stdcall SDlgDrawBitmap(HWND hWnd, DWORD dwMask, HRGN hRgn, int nX, int nY, RECT *prcInset,
	DWORD dwFlags)
{
	BITMAPREC *ptBitmap;
	RECT rcClient;
	SIZE tBitmap;
	SIZE tScreen;
	int nOffset;
	DWORD dwBlit;

	VALIDATEBEGIN;
	VALIDATE(hWnd != NULL);
	VALIDATE(dwMask != 0);
	VALIDATEEND;
	if (!IsWindow(hWnd))
		return FALSE;
	if (dwMask == 1 && (GetWindowLongA(hWnd, GWL_EXSTYLE) & WS_EX_TRANSPARENT))
		return TRUE;
	ptBitmap = SDlgFindBitmap(hWnd, dwMask);
	if (!ptBitmap)
		return FALSE;
	GetClientRect(hWnd, &rcClient);
	ClientToScreen(hWnd, (POINT *)&rcClient.left);
	ClientToScreen(hWnd, (POINT *)&rcClient.right);
	if (prcInset)
	{
		rcClient.left += prcInset->left < 0 ? 0 : prcInset->left;
		rcClient.top += prcInset->top < 0 ? 0 : prcInset->top;
		rcClient.right += prcInset->right > 0 ? 0 : prcInset->right;
		rcClient.bottom += prcInset->bottom > 0 ? 0 : prcInset->bottom;
	}
	if (!(dwFlags & 1))
	{
		rcClient.right = min(rcClient.right,
			rcClient.left + ptBitmap->tSourceRect.right - ptBitmap->tSourceRect.left);
		if (dwFlags & 2)
		{
			nOffset = (ptBitmap->tSourceRect.top - ptBitmap->tSourceRect.bottom - rcClient.top
				+ rcClient.bottom)
				/ 2;
			if (nOffset > 0)
			{
				rcClient.top += nOffset;
				rcClient.bottom = ptBitmap->tSourceRect.bottom - ptBitmap->tSourceRect.top + rcClient.top;
			}
		}
		else
		{
			rcClient.bottom = min(rcClient.bottom,
				rcClient.top + ptBitmap->tSourceRect.bottom - ptBitmap->tSourceRect.top);
		}
	}
	tBitmap.cx = ptBitmap->nWidth;
	tBitmap.cy = ptBitmap->nHeight;
	SDrawGetScreenSize((int *)&tScreen.cx, (int *)&tScreen.cy, NULL);
	dwBlit = 3;
	if (!sgnDlgCursorHidden)
	{
		dwBlit = 4099;
		if (!sgnDlgPainting) dwBlit = 12291;
	}
	SDlgBlit(NULL, &rcClient, &tScreen, 0, ptBitmap->pbBits, &ptBitmap->tSourceRect, &tBitmap,
		ptBitmap->nWidth, nX, nY, 0, SRCCOPY, hWnd, hRgn, dwBlit, 0,
		sgnDlgCursorHidden ? NULL : &sgnDlgCursorHidden);
	return TRUE;
}

BOOL __stdcall SDlgEndDialog(HWND hDlg, INT_PTR nResult)
{
	SetPropA(hDlg, "SDlg_EndDialog", (HANDLE)1);
	SetPropA(hDlg, "SDlg_EndResult", (HANDLE)nResult);
	return EndDialog(hDlg, nResult);
}

BOOL __stdcall SDlgEndPaint(HWND hWnd, PAINTSTRUCT *ptPaint)
{
	if (sgnDlgCursorHidden)
	{
		do
		{
			ShowCursor(TRUE);
			sgnDlgCursorHidden--;
		}
		while (sgnDlgCursorHidden);
	}
	sgnDlgPainting--;
	return EndPaint(hWnd, ptPaint);
}

BOOL __stdcall SDlgKillTimer(HWND hWnd, UINT uId)
{
	BOOL fFound;

	fFound = FALSE;
	STORM_ITERATE(TIMERREC, sgtDlgTimers, ptTimer)
		if (ptTimer->hWnd == hWnd && ptTimer->uId == uId)
		{
			fFound = TRUE;
			STORM_ITERATE_DELETE
		}
	return fFound;
}

BOOL __stdcall SDlgSetBaseFont(int nValue0, int nValue1, int nValue2, int nValue3, const char *pszFace)
{
	if (!nValue0 || !nValue1 || !pszFace || !*pszFace)
		return FALSE;
	if (!sgptDlgFont)
	{
#line 2014
		sgptDlgFont = (DLGFONT *)SMemAlloc(sizeof(DLGFONT), D2_THIS_FILE, __LINE__, 0);
	}
	sgptDlgFont->nPoint = nValue0;
	sgptDlgFont->nWeight = nValue1;
	sgptDlgFont->field_08 = nValue2;
	sgptDlgFont->nPitchAndFamily = nValue3;
	SStrCopy(sgptDlgFont->szFace, pszFace, sizeof(sgptDlgFont->szFace));
	return TRUE;
}

BOOL __stdcall SDlgSetBitmap(HWND hWnd, HWND hParent, const char *pszClass, DWORD dwStyle, DWORD dwMask,
	BYTE *pbBits, RECT *prc, int nWidth, int nHeight, int nReserved)
{
	VALIDATEBEGIN;
	*__pnValid &= ((hWnd || (pszClass && *pszClass)) ? -1 : 0)
		& ((dwMask != 0) ? -1 : 0);
	VALIDATE(!(dwMask & 0xFFFF0000));
	VALIDATEEND;
	if (pszClass == NULL)
		pszClass = &sgszDlgNoClass;
	if (nReserved != -1)
		return FALSE;
	{
		STORM_ITERATE(BITMAPREC, sgtDlgBitmapList, ptBitmap)
		{
			if ((ptBitmap->hWnd && !IsWindow(ptBitmap->hWnd))
				|| (ptBitmap->hParent && !IsWindow(ptBitmap->hParent)))
				STORM_ITERATE_DELETE
		}
	}
	{
		BITMAPREC *ptBitmap = sgtDlgBitmapList.Head();
		while (ptBitmap != NULL && (ptBitmap->hWnd != hWnd || ptBitmap->hParent != hParent || ptBitmap->dwMask != dwMask
			|| ptBitmap->dwStyle != dwStyle || _stricmp(ptBitmap->szClass, pszClass)))
			ptBitmap = ptBitmap->Next();
		if (ptBitmap != NULL)
			sgtDlgBitmapList.DeleteElement(ptBitmap);
	}
	if (pbBits != NULL && nWidth > 0 && nHeight > 0)
	{
		BITMAPREC *ptBitmap = sgtDlgBitmapList.NewNode(LINK_AFTER, 0, 0);
		ptBitmap->hWnd = hWnd;
		ptBitmap->hParent = hParent;
		ptBitmap->dwMask = dwMask;
		ptBitmap->dwStyle = dwStyle;
		ptBitmap->pbBits = pbBits;
		ptBitmap->nWidth = nWidth;
		ptBitmap->nHeight = nHeight;
		ptBitmap->field_34 = 0;
		ptBitmap->field_38 = 0;
		BOOL fOverrun = FALSE;
		if (prc != NULL)
		{
			ptBitmap->tSourceRect.left = prc->left % nWidth;
			ptBitmap->tSourceRect.top = prc->top % nHeight;
			ptBitmap->tSourceRect.right = ptBitmap->tSourceRect.left + prc->right - prc->left;
			ptBitmap->tSourceRect.bottom = ptBitmap->tSourceRect.top + prc->bottom - prc->top;
			if (ptBitmap->tSourceRect.right > nWidth || ptBitmap->tSourceRect.bottom > nHeight)
			{
				fOverrun = TRUE;
				ptBitmap->field_34 = ptBitmap->tSourceRect.left;
				ptBitmap->field_38 = ptBitmap->tSourceRect.top;
			}
		}
		if (prc == NULL || fOverrun)
		{
			ptBitmap->tSourceRect.right = nWidth;
			ptBitmap->tSourceRect.left = 0;
			ptBitmap->tSourceRect.top = 0;
			ptBitmap->tSourceRect.bottom = nHeight;
		}
		SStrCopy(ptBitmap->szClass, pszClass, sizeof(ptBitmap->szClass));
	}
	return TRUE;
}

BOOL __stdcall SDlgSetBitmapInclusive(HWND hWnd, HWND hParent, const char *pszClass, DWORD dwStyle,
	DWORD dwMask, BYTE *pbBits, RECT *prc, int nWidth, int nHeight, int nReserved)
{
	RECT rc;

	if (prc)
	{
		rc.left = prc->left;
		rc.top = prc->top;
		rc.right = prc->right + 1;
		rc.bottom = prc->bottom + 1;
		prc = &rc;
	}
	return SDlgSetBitmap(hWnd, hParent, pszClass, dwStyle, dwMask, pbBits, prc, nWidth, nHeight, nReserved);
}

BOOL __stdcall SDlgSetControlBitmaps(HWND hDlg, int *pnIds, const DWORD *pdwStates, BYTE *pbBits,
	SIZE *ptSize, int nLayout, int nReserved)
{
	BOOL fResult;
	HWND hControl;
	RECT rcClient;
	RECT rcWindow;
	RECT rcPart;
	const DWORD *pdwState;
	int *pnId;

	VALIDATEBEGIN;
	VALIDATE(hDlg != NULL);
	VALIDATE(pnIds != NULL);
	VALIDATE(pbBits != NULL);
	VALIDATE(ptSize != NULL);
	VALIDATE(ptSize->cx > 0);
	VALIDATE(ptSize->cy > 0);
	VALIDATEEND;
	if (!pdwStates)
		pdwStates = nLayout == DLG_LAYOUT_STRIP ? sgadwDlgStripStates : sgadwDlgStates;
	fResult = TRUE;
	for (pnId = pnIds; *pnId; pnId++)
	{
		rcPart.left = 0;
		rcPart.top = 0;
		rcPart.right = 0;
		rcPart.bottom = 0;
		hControl = GetDlgItem(hDlg, *pnId);
		if (hControl)
		{
			GetClientRect(hControl, &rcClient);
			GetWindowRect(hControl, &rcWindow);
			for (pdwState = pdwStates; *pdwState; pdwState++)
			{
				if (nLayout == DLG_LAYOUT_PLACE)
				{
					rcPart.left = rcWindow.left;
					rcPart.top = rcWindow.top;
					ScreenToClient(hDlg, (POINT *)&rcPart.left);
				}
				rcPart.right = rcClient.right - rcClient.left + rcPart.left;
				rcPart.bottom = rcClient.bottom - rcClient.top + rcPart.top;
				if (!SDlgSetBitmap(hControl, NULL, NULL, (DWORD)-1, *pdwState, pbBits, &rcPart, ptSize->cx,
					ptSize->cy, nReserved))
					fResult = FALSE;
				if (nLayout == DLG_LAYOUT_STRIP)
				{
					rcPart.top = rcPart.bottom;
					if (rcPart.bottom >= ptSize->cy)
						rcPart.top = 0;
				}
			}
		}
		else
			fResult = FALSE;
	}
	return fResult;
}

BOOL __stdcall SDlgSetSystemCursor(HWND hDlg, HCURSOR hCursor, DWORD dwId, DWORD *pdwOld)
{
	const char *apszArrow[6];
	const char *apszBeam[2];
	const char **ppszClass;
	HWND hControl;

	if (pdwOld)
		*pdwOld = 0;
	apszArrow[0] = "Button";
	apszArrow[1] = "SDlgStatic";
	apszArrow[2] = "ListBox";
	apszArrow[3] = "Scrollbar";
	apszArrow[4] = "ComboBox";
	apszArrow[5] = NULL;
	apszBeam[0] = "Edit";
	apszBeam[1] = NULL;
	switch (dwId)
	{
	case DLG_CURSOR_ARROW:
		ppszClass = apszArrow;
		if (pdwOld)
			*pdwOld = GetClassLongA(hDlg, GCL_HCURSOR);
		SetClassLongA(hDlg, GCL_HCURSOR, (LONG)hCursor);
		break;
	case DLG_CURSOR_BEAM:
		ppszClass = apszBeam;
		break;
	default:
		return FALSE;
	}
	for (; *ppszClass; ppszClass++)
	{
		hControl = FindWindowExA(hDlg, NULL, *ppszClass, NULL);
		if (hControl)
		{
			if (pdwOld && dwId != DLG_CURSOR_ARROW)
				*pdwOld = GetClassLongA(hDlg, GCL_HCURSOR);
			SetClassLongA(hControl, GCL_HCURSOR, (LONG)hCursor);
		}
	}
	return TRUE;
}

char *__stdcall SDlgSetLocale(int nCategory, const char *pszLocale)
{
	return setlocale(nCategory, pszLocale);
}

BOOL __stdcall SDlgSetCursor(BYTE *pbMask, BYTE *pbImage, SIZE *ptSize, DWORD dwId)
{
	POINT pt;

	if (dwId != DLG_CURSOR_ARROW)
		return FALSE;
	if (pbMask && pbImage)
	{
		SDlgSetCursor(NULL, NULL, NULL, DLG_CURSOR_ARROW);
		sgpbDlgCursorMask = pbMask;
		sgpbDlgCursorImage = pbImage;
		sgtDlgCursorSize.cx = ptSize->cx;
		sgtDlgCursorSize.cy = ptSize->cy;
		GetCursorPos(&pt);
		SDlgInvalidateCursor(NULL, pt.x, pt.y);
	}
	else
	{
		sgpbDlgCursorMask = NULL;
		sgpbDlgCursorImage = NULL;
		sgtDlgCursorPos.x = -1;
		sgtDlgCursorPos.y = -1;
	}
	return TRUE;
}

void __fastcall SDlgInvalidateCursor(HWND hWnd, int nX, int nY)
{
	DWORD dwProcess;
	RECT rcCursor;
	RECT rcWindow;
	RECT rcUpdate;
	HWND hChild;

	if (!hWnd)
	{
		do
		{
			SDlgInvalidateCursor(GetDesktopWindow(), sgtDlgCursorPos.x, sgtDlgCursorPos.y);
			sgtDlgCursorPos.x = nX;
			sgtDlgCursorPos.y = nY;
			hWnd = GetDesktopWindow();
		}
		while (!hWnd);
	}
	GetWindowThreadProcessId(hWnd, &dwProcess);
	if (dwProcess == GetCurrentProcessId())
	{
		rcCursor.left = nX;
		rcCursor.top = nY;
		rcCursor.right = sgtDlgCursorSize.cx + nX;
		rcCursor.bottom = sgtDlgCursorSize.cy + nY;
		GetWindowRect(hWnd, &rcWindow);
		if (IntersectRect(&rcUpdate, &rcCursor, &rcWindow))
		{
			ScreenToClient(hWnd, (POINT *)&rcUpdate.left);
			ScreenToClient(hWnd, (POINT *)&rcUpdate.right);
			InvalidateRect(hWnd, &rcUpdate, FALSE);
		}
	}
	for (hChild = GetTopWindow(hWnd); hChild; hChild = GetWindow(hChild, GW_HWNDNEXT))
		SDlgInvalidateCursor(hChild, nX, nY);
}

UINT __stdcall SDlgSetTimer(HWND hWnd, UINT uId, UINT uPeriod, TIMERPROC pfnTimer)
{
	TIMERREC *ptTimer;

	SDlgKillTimer(hWnd, uId);
	ptTimer = sgtDlgTimers.NewNode(LINK_BEFORE, 0, 0);
	ptTimer->hWnd = hWnd;
	ptTimer->uId = uId;
	ptTimer->uPeriod = uPeriod;
	ptTimer->pfnTimer = pfnTimer;
	ptTimer->dwLastTick = GetTickCount();
	return uId;
}

BOOL __cdecl SDlgUpdateCursor(void)
{
	SDlgCheckCursor();
	return TRUE;
}

void __fastcall SDlgCheckCursor(void)
{
	POINT pt;

	GetCursorPos(&pt);
	if (sgtDlgCursorPos.x >= 0 && sgtDlgCursorPos.y >= 0
		&& (pt.x != sgtDlgCursorPos.x || pt.y != sgtDlgCursorPos.y))
		SDlgInvalidateCursor(NULL, pt.x, pt.y);
}
