#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\3rdParty\\STORM\\SOURCE\\SGDI.CPP"
#include "Storm.h"
#include "StormTpl.h"

#define SMEM_ZERO			8

#define SGDI_MAGIC			20301
#define SGDI_TYPE_FONT		0
#define SGDI_TYPES			1

#define SGDI_INDEXED		16777216

struct SGDIOBJ : TSLinkedNode<SGDIOBJ>
{
	WORD		wMagic;
	WORD		wType;
	BYTE		*pbBits;
};

struct SGDICHAR
{
	int		nWidth;
	int		nHeight;
};

struct SGDIFONT : SGDIOBJ
{
	int			nCellWidth;
	int			nCellHeight;
	int			nSheetWidth;
	DWORD		dwColumnMask;
	DWORD		dwRowShift;
	SGDICHAR	atChars[256];
};

typedef SGDIOBJ *SGDISELECTION[SGDI_TYPES];

static int sgnGdiPitch = 640;
static int sgnGdiBitDepth = 8;
static int sgnGdiWidth = 640;
static int sgnGdiHeight = 480;

static int *sgpnGdiRows = NULL;
static int sgnGdiRowSlots = 0;
static int sgnGdiRows = 0;
static DWORD sgdwGdiShift = 0;
static SGDISELECTION sgaptGdiSelected = { NULL };
static BYTE *sgpbGdiSheet = NULL;
static int sgnGdiSheetSize = 0;

SGDIOBJ *__fastcall SGdiNewObject(DWORD dwSize, WORD wType);
BOOL __fastcall SGdiReserveSheet(int nSize);
BOOL __stdcall SGdiCreateFont(const BYTE *pbBits, int nWidth, int nHeight, int nBitDepth, int nCellWidth, int nCellHeight, const SGDICHAR *ptChars, SGDIFONT **pptFont);
BOOL __stdcall SGdiDeleteObject(SGDIOBJ *ptObj);
BOOL __stdcall SGdiRectangle(BYTE *pbDest, int nLeft, int nTop, int nRight, int nBottom, DWORD dwColor);
BOOL __stdcall SGdiSetTargetDimensions(int nWidth, int nHeight, int nBitDepth, int nPitch);

static inline DWORD SGdiPattern(DWORD dwColor)
{
	DWORD dwPattern;

	dwPattern = 0;
	if (dwColor & SGDI_INDEXED)
		dwPattern = sgnGdiBitDepth == 8 ? dwColor & 16777215 : 0;
	else
	{
		switch (sgnGdiBitDepth)
		{
		case 8:
			dwPattern = 0;
			break;
		case 16:
			dwPattern = ((GetBValue(dwColor) & ~7) << 5 | (GetGValue(dwColor) & ~7)) << 2 | GetRValue(dwColor) >> 3;
			break;
		}
	}
	switch (sgnGdiBitDepth)
	{
	case 8:
		dwPattern |= ((dwPattern << 8 | dwPattern) << 8 | dwPattern) << 8;
		break;
	case 16:
		dwPattern |= dwPattern << 16;
		break;
	}
	return dwPattern;
}

static TSList<SGDIOBJ, TSGetLink<SGDIOBJ> > sgtGdiObjects;

BOOL __stdcall SGdiBitBlt(BYTE *pbDest, int nX, int nY, BYTE *pbSource, const RECT *prcSource, int nSourceWidth, int nSourceHeight, DWORD dwColor, DWORD dwRop)
{
	RECT rcDest;
	SIZE tDestSize;
	RECT rcSource;
	SIZE tSourceSize;
	DWORD dwPattern;
	DWORD dwShift;

	VALIDATEBEGIN;
	VALIDATE(pbDest != NULL);
	VALIDATE(pbSource != NULL);
	VALIDATE(sgnGdiPitch != 0);
	VALIDATEEND;
	rcDest.left = nX;
	rcDest.top = nY;
	dwShift = sgdwGdiShift;
	rcDest.right = 2147483647 >> dwShift;
	rcDest.bottom = 2147483647 >> dwShift;
	tDestSize.cx = sgnGdiWidth;
	tDestSize.cy = sgnGdiHeight;
	tSourceSize.cx = nSourceWidth;
	tSourceSize.cy = nSourceHeight;
	rcSource.left = 0;
	rcSource.top = 0;
	rcSource.right = 0;
	rcSource.bottom = 0;
	if (prcSource)
	{
		SMemCopy(&rcSource, prcSource, sizeof(RECT));
		dwShift = sgdwGdiShift;
	}
	dwPattern = 0;
	if (dwColor && dwRop != SRCCOPY)
		dwPattern = SGdiPattern(dwColor);
	if (dwShift)
	{
		rcDest.left <<= dwShift;
		rcDest.right <<= dwShift;
		tDestSize.cx <<= dwShift;
		rcSource.left <<= dwShift;
		rcSource.right <<= dwShift;
		tSourceSize.cx <<= dwShift;
	}
	return SBltROP3Clipped(pbDest, &rcDest, &tDestSize, sgnGdiPitch, pbSource, prcSource ? &rcSource : NULL, &tSourceSize, nSourceWidth << dwShift, dwPattern, dwRop);
}

BOOL __stdcall SGdiCreateFont(const BYTE *pbBits, int nWidth, int nHeight, int nBitDepth, int nCellWidth, int nCellHeight, const SGDICHAR *ptChars, SGDIFONT **pptFont)
{
	SGDIFONT *ptFont;
	BYTE *pbCopy;
	int nBytes;
	int nColumns;
	int nPower;

	if (pptFont)
		*pptFont = NULL;
	VALIDATEBEGIN;
	VALIDATE(pbBits != NULL);
	VALIDATE(nWidth != 0);
	VALIDATE(nHeight != 0);
	VALIDATE(nCellWidth != 0);
	VALIDATE(nCellHeight != 0);
	VALIDATE(ptChars != NULL);
	VALIDATE(pptFont != NULL);
	VALIDATEEND;
	ptFont = (SGDIFONT *)SGdiNewObject(sizeof(SGDIFONT), SGDI_TYPE_FONT);
	if (!ptFont)
		return FALSE;
	nBytes = nWidth * nHeight * nBitDepth >> 3;
#line 241
	pbCopy = (BYTE *)SMemAlloc(nBytes, D2_THIS_FILE, __LINE__, 0);
	SMemCopy(pbCopy, pbBits, nBytes);
	SMemCopy(ptFont->atChars, ptChars, sizeof(ptFont->atChars));
	ptFont->pbBits = pbCopy;
	ptFont->nCellHeight = nCellHeight;
	ptFont->nCellWidth = nCellWidth;
	ptFont->nSheetWidth = nWidth;
	ptFont->dwColumnMask = 1;
	ptFont->dwRowShift = 0;
	nPower = 1;
	nColumns = nWidth / nCellWidth;
	if (nColumns > nPower)
	{
		do
		{
			nPower <<= 1;
			ptFont->dwColumnMask <<= 1;
			ptFont->dwRowShift++;
		}
		while (nPower < nColumns);
	}
	ptFont->dwColumnMask--;
	*pptFont = ptFont;
	return TRUE;
}

SGDIOBJ *__fastcall SGdiNewObject(DWORD dwSize, WORD wType)
{
	SGDIOBJ *ptObj;

	ptObj = sgtGdiObjects.NewNode(LINK_AFTER, dwSize - sizeof(SGDIOBJ), 0);
	ptObj->wType = wType;
	ptObj->wMagic = SGDI_MAGIC;
	ptObj->pbBits = NULL;
	return ptObj;
}

BOOL __stdcall SGdiDeleteObject(SGDIOBJ *ptObj)
{
	if (!ptObj || ptObj->wMagic != SGDI_MAGIC || ptObj->wType >= SGDI_TYPES)
		return FALSE;
	if (sgaptGdiSelected[ptObj->wType] == ptObj)
		sgaptGdiSelected[ptObj->wType] = NULL;
	if (ptObj->pbBits)
	{
#line 279
		SMemFree(ptObj->pbBits, D2_THIS_FILE, __LINE__, 0);
		ptObj->pbBits = NULL;
	}
	sgtGdiObjects.DeleteElement(ptObj);
	return TRUE;
}

BOOL __cdecl SGdiDestroy(void)
{
	SGDIOBJ *ptObj;

	while (TRUE)
	{
		ptObj = sgtGdiObjects.Head();
		if (!ptObj)
			break;
		switch (ptObj->wType)
		{
		case SGDI_TYPE_FONT:
			SErrReportUnreleasedHandle("HSGDIFONT");
			break;
		default:
			SErrReportUnreleasedHandle("HSGDIOBJ");
			break;
		}
		SGdiDeleteObject(ptObj);
	}
	SGdiReserveSheet(0);
	if (sgpnGdiRows)
	{
#line 309
		SMemFree(sgpnGdiRows, D2_THIS_FILE, __LINE__, 0);
		sgpnGdiRows = NULL;
		sgnGdiRowSlots = 0;
		sgnGdiRows = 0;
	}
	return TRUE;
}

BOOL __fastcall SGdiReserveSheet(int nSize)
{
	if (nSize && nSize <= sgnGdiSheetSize)
		return TRUE;
	if (sgpbGdiSheet)
	{
#line 75
		SMemFree(sgpbGdiSheet, D2_THIS_FILE, __LINE__, 0);
		sgpbGdiSheet = NULL;
		sgnGdiSheetSize = 0;
	}
	if (nSize)
	{
#line 82
		sgpbGdiSheet = (BYTE *)SMemAlloc(nSize, D2_THIS_FILE, __LINE__, 0);
		sgnGdiSheetSize = nSize;
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall SGdiExtTextOut(BYTE *pbDest, int nX, int nY, const RECT *prcClip, DWORD dwColor, int nForeground, int nBackground, const char *pszText, int nLength)
{
	VALIDATEBEGIN;
	VALIDATE(pbDest != NULL);
	VALIDATE(prcClip != NULL);
	VALIDATE(pszText != NULL);
	VALIDATEEND;
	if (!(sgpnGdiRows && sgaptGdiSelected[SGDI_TYPE_FONT]))
		return FALSE;
	if (nLength < 0)
		nLength = (int)SStrLen(pszText);

	RECT rcClipped;
	rcClipped.left = max(prcClip->left, 0);
	rcClipped.top = max(prcClip->top, 0);
	rcClipped.right = max(prcClip->left, min(prcClip->right, sgnGdiWidth));
	rcClipped.bottom = max(prcClip->top, min(prcClip->bottom, sgnGdiHeight));
	nX = max(rcClipped.left, min(nX, sgnGdiWidth));
	nY = max(rcClipped.top, min(nY, sgnGdiHeight));

	if (nForeground == nBackground)
		if (!nForeground)
			return TRUE;
		else
			return SGdiRectangle(pbDest, rcClipped.left, rcClipped.right, rcClipped.top, rcClipped.bottom, nForeground == 1 ? dwColor : nForeground == 2 ? SGDI_INDEXED : SGDI_INDEXED | 255);

	DWORD dwPattern = SGdiPattern(dwColor);
	DWORD dwRop = 0;
	switch (nForeground)
	{
	case 0:
		switch (nBackground)
		{
		case 1: dwRop = 14812998; break;
		case 2: dwRop = 2229030; break;
		case 3: dwRop = 15597702; break;
		}
		break;
	case 1:
		switch (nBackground)
		{
		case 0: dwRop = 12060490; break;
		case 2: dwRop = 3146538; break;
		case 3: dwRop = 16515210; break;
		}
		break;
	case 2:
		switch (nBackground)
		{
		case 0: dwRop = 8913094; break;
		case 1: dwRop = 12583114; break;
		case 3: dwRop = SRCCOPY; break;
		}
		break;
	case 3:
		switch (nBackground)
		{
		case 0: dwRop = 12255782; break;
		case 1: dwRop = 15925802; break;
		case 2: dwRop = 3342344; break;
		}
		break;
	}
	if (!dwRop)
		return FALSE;

	SGDIFONT *ptFont = (SGDIFONT *)sgaptGdiSelected[SGDI_TYPE_FONT];
	int nPos = nX;
	while (nLength--)
	{
		RECT rcSource;
		rcSource.left = (int)(*(const BYTE *)pszText & ptFont->dwColumnMask) * ptFont->nCellWidth;
		rcSource.top = (int)(*(const BYTE *)pszText >> ptFont->dwRowShift) * ptFont->nCellHeight;
		rcSource.right = rcSource.left + min(rcClipped.right - nPos, ptFont->nCellWidth);
		rcSource.bottom = rcSource.top + min(rcClipped.bottom - nY, ptFont->nCellHeight);
		SGdiBitBlt(pbDest, nPos, nY, ptFont->pbBits, &rcSource, ptFont->nSheetWidth, 32767, dwColor, dwRop);
		nPos += ptFont->atChars[*(const BYTE *)(pszText++)].nWidth;
	}
	nPos = min(nPos, sgnGdiWidth - 1);

	if (!nBackground)
		return TRUE;
	switch (nBackground)
	{
	case 1: dwRop = PATCOPY; break;
	case 2: dwRop = BLACKNESS; break;
	case 3: dwRop = WHITENESS; break;
	}
	if (nX > prcClip->left)
		SBltROP3Block(pbDest + sgpnGdiRows[nY] + prcClip->left, NULL, nX - prcClip->left, min(ptFont->nCellHeight, prcClip->bottom - nY), sgnGdiPitch, 0, dwPattern, dwRop);
	if (nPos < prcClip->right)
		SBltROP3Block(pbDest + sgpnGdiRows[nY] + nPos, NULL, prcClip->right - nPos, min(ptFont->nCellHeight, prcClip->bottom - nY), sgnGdiPitch, 0, dwPattern, dwRop);
	if (nY > prcClip->top)
		SBltROP3Block(pbDest + sgpnGdiRows[prcClip->top] + prcClip->left, NULL, prcClip->right - prcClip->left, nY - prcClip->top, sgnGdiPitch, 0, dwPattern, dwRop);
	if (nY + ptFont->nCellHeight < prcClip->bottom)
		SBltROP3Block(pbDest + sgpnGdiRows[nY + ptFont->nCellHeight] + prcClip->left, NULL, prcClip->right - prcClip->left, prcClip->bottom - (nY + ptFont->nCellHeight), sgnGdiPitch, 0, dwPattern, dwRop);
	return TRUE;
}

BOOL __stdcall SGdiGetTextExtent(const char *pszText, int nLength, SIZE *ptSize)
{
	SGDIFONT *ptFont;
	int nHeight;

	if (ptSize)
	{
		ptSize->cx = 0;
		ptSize->cy = 0;
	}
	VALIDATEBEGIN;
	VALIDATE(pszText != NULL);
	VALIDATE(ptSize != NULL);
	VALIDATEEND;
	ptFont = (SGDIFONT *)sgaptGdiSelected[SGDI_TYPE_FONT];
	if (!ptFont)
		return FALSE;
	if (nLength < 0)
		nLength = (int)SStrLen(pszText);
	while (nLength--)
	{
		ptSize->cx += ptFont->atChars[*(const BYTE *)pszText].nWidth;
		nHeight = ptSize->cy;
		if (nHeight <= ptFont->atChars[*(const BYTE *)pszText].nHeight)
			nHeight = ptFont->atChars[*(const BYTE *)pszText].nHeight;
		pszText++;
		ptSize->cy = nHeight;
	}
	return TRUE;
}

BOOL __stdcall SGdiImportFont(HFONT hFont, SGDIFONT **pptFont)
{
	if (pptFont)
		*pptFont = NULL;
	VALIDATEBEGIN;
	VALIDATE(hFont != NULL);
	VALIDATE(pptFont != NULL);
	VALIDATEEND;

	HBITMAP hBitmap = NULL;
	SIZE *ptExtents = NULL;
	HDC hScreenDC = NULL;
	HDC hDC = NULL;
	HGDIOBJ hOldFont = NULL;
	BYTE *pbBits = NULL;
	BOOL fResult = FALSE;
	BYTE *pbSheet = NULL;

	hScreenDC = GetDC(GetDesktopWindow());
	hDC = CreateCompatibleDC(hScreenDC);
	if (!(hScreenDC && hDC))
		goto done;
	hOldFont = SelectObject(hDC, hFont);

	{
		TEXTMETRICA tMetrics;

		SMemZero(&tMetrics, sizeof(tMetrics));
		GetTextMetricsA(hDC, &tMetrics);
		if (!(tMetrics.tmPitchAndFamily & TMPF_TRUETYPE))
			goto done;
	}

	{
		SIZE tCell = { 0, 0 };
		{
			const char *pszSample = "W_y,|'";

			GetTextExtentPoint32A(hDC, pszSample, (int)SStrLen(pszSample), &tCell);
			tCell.cx = 0;
		}
#line 566
		ptExtents = (SIZE *)SMemAlloc(256 * sizeof(SIZE), D2_THIS_FILE, __LINE__, 0);
		{
			for (int nChar = 0; nChar < 256; nChar++)
			{
				char szChar[2] = { (char)nChar, 0 };

				GetTextExtentPoint32A(hDC, szChar, 1, ptExtents + nChar);
				tCell.cx = max(tCell.cx, (ptExtents + nChar)->cx + 1);
				tCell.cy = max(tCell.cy, (ptExtents + nChar)->cy + 1);
			}
		}
		if (!(tCell.cx && tCell.cy))
			goto done;

		if (tCell.cx & 3)
			tCell.cx += 4 - (tCell.cx & 3);
		SIZE tSheet = { tCell.cx * 16, tCell.cy * 16 };

		struct
		{
			BITMAPINFOHEADER bmiHeader;
			RGBQUAD bmiColors[256];
		} tInfo;
		SMemZero(&tInfo, sizeof(tInfo));
		tInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		tInfo.bmiHeader.biWidth = tSheet.cx;
		tInfo.bmiHeader.biHeight = tSheet.cy;
		tInfo.bmiHeader.biPlanes = 1;
		tInfo.bmiHeader.biBitCount = 1;
		tInfo.bmiHeader.biCompression = BI_RGB;
		hBitmap = CreateDIBitmap(hDC, &tInfo.bmiHeader, 0, NULL, (BITMAPINFO *)&tInfo, DIB_RGB_COLORS);
		if (!hBitmap)
			goto done;
		HGDIOBJ hOldBitmap = SelectObject(hDC, hBitmap);
		{
			HGDIOBJ hOldBrush = SelectObject(hDC, GetStockObject(WHITE_BRUSH));
			HGDIOBJ hOldPen = SelectObject(hDC, GetStockObject(WHITE_PEN));

			Rectangle(hDC, 0, 0, tSheet.cx, tSheet.cy);
			SelectObject(hDC, hOldBrush);
			SelectObject(hDC, hOldPen);
		}
		SetTextAlign(hDC, TA_LEFT | TA_TOP | TA_NOUPDATECP);
		SetTextColor(hDC, RGB(0, 0, 0));
		SetBkColor(hDC, RGB(255, 255, 255));
		SetBkMode(hDC, OPAQUE);
		{
			char szCode[2] = "?";

			for (int nRow = 0; nRow < 16; nRow++)
				for (int nColumn = 0; nColumn < 16; nColumn++)
				{
					szCode[0] = (char)(nRow * 16 + nColumn);
					RECT rcCell = { nColumn * tCell.cx, nRow * tCell.cy, (nColumn + 1) * tCell.cx,
						(nRow + 1) * tCell.cy };
					ExtTextOutA(hDC, nColumn * tCell.cx + 1, nRow * tCell.cy + 1, ETO_OPAQUE, &rcCell, szCode, 1, NULL);
				}
		}
		SelectObject(hDC, hOldBitmap);

#line 638
		pbBits = (BYTE *)SMemAlloc(tSheet.cx * tSheet.cy / 8, D2_THIS_FILE, __LINE__, 0);
		if (!GetDIBits(hDC, hBitmap, 0, (UINT)tSheet.cy, pbBits, (BITMAPINFO *)&tInfo, DIB_RGB_COLORS))
			goto done;
#line 643
		pbSheet = (BYTE *)SMemAlloc(tSheet.cx * tSheet.cy, D2_THIS_FILE, __LINE__, 0);
		{
			const BYTE *pbIn = pbBits + (tSheet.cy - 1) * tSheet.cx / 8;
			BYTE *pbOut = pbSheet;

			for (int nRow = 0; nRow < tSheet.cy; nRow++)
			{
				for (int nByte = 0; nByte < tSheet.cx / 8; nByte++)
				{
					for (int nBit = 128; nBit; nBit >>= 1)
						*pbOut++ = (*pbIn & nBit) ? 255 : 0;
					pbIn++;
				}
				pbIn -= tSheet.cx / 4;
			}
		}
		fResult = SGdiCreateFont(pbSheet, tSheet.cx, tSheet.cy, 8, tCell.cx, tCell.cy, (const SGDICHAR *)ptExtents, pptFont);
	}

done:
	if (pbSheet)
#line 670
		SMemFree(pbSheet, D2_THIS_FILE, __LINE__, 0);
	if (pbBits)
#line 672
		SMemFree(pbBits, D2_THIS_FILE, __LINE__, 0);
	if (ptExtents)
#line 674
		SMemFree(ptExtents, D2_THIS_FILE, __LINE__, 0);
	if (hDC && hOldFont)
		SelectObject(hDC, hOldFont);
	if (hBitmap)
		DeleteObject(hBitmap);
	if (hDC)
		DeleteDC(hDC);
	if (hScreenDC)
		ReleaseDC(GetDesktopWindow(), hScreenDC);
	return fResult;
}

BOOL __stdcall SGdiLoadFont(const char *pszName, int nCellWidth, int nCellHeight, int nFixed, const SGDICHAR *ptChars, SGDIFONT **pptFont)
{
	SGDICHAR atChars[256];
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD dwBitDepth;
	int nChar;

	VALIDATEBEGIN;
	VALIDATE(pszName);
	VALIDATE(*pszName);
	VALIDATE(nCellWidth);
	VALIDATE(nCellHeight);
	*__pnValid &= ((nFixed || ptChars) ? -1 : 0)
		& (pptFont ? -1 : 0);   /* STAND-IN: validate flag */
	VALIDATEEND;
	if (!SBmpLoadImage(pszName, NULL, NULL, 0, &dwWidth, &dwHeight, &dwBitDepth))
		return FALSE;
	if (!SGdiReserveSheet((int)(dwWidth * dwHeight)))
		return FALSE;
	if (!SBmpLoadImage(pszName, NULL, sgpbGdiSheet, dwWidth * dwHeight, NULL, NULL, NULL))
		return FALSE;
	if (!ptChars)
		for (nChar = 0; nChar < 256; nChar++)
		{
			atChars[nChar].nWidth = nFixed;
			atChars[nChar].nHeight = nFixed;
		}
	return SGdiCreateFont(sgpbGdiSheet, (int)dwWidth, (int)dwHeight, (int)dwBitDepth, nCellWidth, nCellHeight, ptChars ? ptChars : atChars, pptFont);
}

BOOL __stdcall SGdiRectangle(BYTE *pbDest, int nLeft, int nTop, int nRight, int nBottom, DWORD dwColor)
{
	DWORD dwPattern;
	int nX1;
	int nY1;
	int nX2;
	int nY2;

	VALIDATEBEGIN;
	VALIDATE(pbDest);
	VALIDATEEND;
	if (!sgpnGdiRows)
		return FALSE;
	nX1 = nLeft;
	nY1 = nTop;
	nX2 = nRight;
	nY2 = nBottom;
	dwPattern = SGdiPattern(dwColor);
	if (nLeft < 0)
		nX1 = 0;
	if (nTop < 0)
		nY1 = 0;
	if (nRight > sgnGdiWidth)
		nX2 = sgnGdiWidth;
	if (nBottom > sgnGdiHeight)
		nY2 = sgnGdiHeight;
	return SBltROP3Block(pbDest + sgpnGdiRows[nY1] + (nX1 << sgdwGdiShift), NULL, (nX2 - nX1) << sgdwGdiShift, nY2 - nY1, sgnGdiPitch, 0, dwPattern, PATCOPY);
}

BOOL __stdcall SGdiSelectObject(SGDIOBJ *ptObj)
{
	if (!ptObj || ptObj->wMagic != SGDI_MAGIC || ptObj->wType >= SGDI_TYPES)
		return FALSE;
	sgaptGdiSelected[ptObj->wType] = ptObj;
	return TRUE;
}

BOOL __stdcall SGdiSetPitch(int nPitch)
{
	VALIDATEBEGIN;
	VALIDATE(nPitch > 0);
	VALIDATEEND;
	SDrawGetScreenSize(&sgnGdiWidth, &sgnGdiHeight, &sgnGdiBitDepth);
	return SGdiSetTargetDimensions(sgnGdiWidth, sgnGdiHeight, sgnGdiBitDepth, nPitch);
}

BOOL __stdcall SGdiSetTargetDimensions(int nWidth, int nHeight, int nBitDepth, int nPitch)
{
	int nRow;
	int nOffset;

	sgnGdiWidth = nWidth;
	sgnGdiBitDepth = nBitDepth;
	sgnGdiHeight = nHeight;
	sgdwGdiShift = nBitDepth == 16;
	if (nPitch == sgnGdiPitch && nHeight == sgnGdiRows && sgpnGdiRows)
		return TRUE;
	sgnGdiPitch = nPitch;
	if (nHeight > sgnGdiRowSlots)
	{
		if (sgpnGdiRows)
		{
#line 818
			SMemFree(sgpnGdiRows, D2_THIS_FILE, __LINE__, 0);
		}
		sgnGdiRowSlots = sgnGdiHeight;
#line 820
		sgpnGdiRows = (int *)SMemAlloc(sgnGdiHeight * sizeof(int), D2_THIS_FILE, __LINE__, 0);
	}
	nOffset = 0;
	sgnGdiRows = sgnGdiHeight;
	for (nRow = 0; nRow < sgnGdiRows; nRow++)
	{
		sgpnGdiRows[nRow] = nOffset;
		nOffset += nPitch;
	}
	return TRUE;
}

BOOL __stdcall SGdiTextOut(BYTE *pbDest, int nX, int nY, DWORD dwColor, const char *pszText, int nLength)
{
	int nForeground;
	RECT rcClip;

	if (!dwColor)
		nForeground = 2;
	else
		nForeground = dwColor != (SGDI_INDEXED | 255) ? 1 : 3;
	rcClip.left = 0;
	rcClip.right = 2147483647;
	rcClip.bottom = 2147483647;
	rcClip.top = 0;
	return SGdiExtTextOut(pbDest, nX, nY, &rcClip, dwColor, nForeground, 0, pszText, nLength);
}
