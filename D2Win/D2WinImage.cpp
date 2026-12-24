/* The statement logic of D2WinFrameImageCreate, sFrameImageDrawPart and D2WinFrameImageDraw follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Win\\Src\\D2WinImage.cpp"
#include "D2Win.h"
#include "Macros.h"

BOOL __fastcall D2WinImageDraw(D2WINIMAGE *ptImageData);
BOOL __fastcall D2WinFrameImageDraw(D2WINFRAMEIMAGE *ptImageData);
static BOOL __stdcall D2WinImageMouseDown(_PARAMS *ptMsg);

D2WINIMAGE *__fastcall D2WinImageCreate(int nX, int nY, int nWidth, int nHeight, HCELFILE hCelFile, PFNWINMSG pfnCallback, D2WINHOTSPOT *ptHotSpots, PFNWINMSG pfnKey)
{
	D2WINIMAGE *ptImageData;

#line 29
	ptImageData = (D2WINIMAGE *)D2ALLOC2(sizeof(D2WINIMAGE));
	memset(ptImageData, 0, sizeof(D2WINIMAGE));
	ptImageData->eType = D2WIN_IMAGE;
	ptImageData->dwFlags |= gdwBitMasks[0];
	ptImageData->dwFlags |= gdwBitMasks[2];
	ptImageData->hCelFile = hCelFile;
	ptImageData->nWidth = nWidth;
	ptImageData->nHeight = nHeight;
	ptImageData->pfnKey = pfnKey;
	ptImageData->nX = nX;
	ptImageData->nY = nY;
	ptImageData->pfnDraw = (PFNWINCONTROL)D2WinImageDraw;
	ptImageData->ptNextChild = 0;
	ptImageData->pfnMouseDown = D2WinImageMouseDown;
	ptImageData->pfnMouseUp = NULL;
	ptImageData->pfnChar = 0;
	ptImageData->pfnCallback = pfnCallback;
	ptImageData->ptHotSpots = ptHotSpots;
	ptImageData->nCel = 0;
	ptImageData->dwDrawMode = 5;
	D2WinMainAddChild(ptImageData);
	return ptImageData;
}

D2WINFRAMEIMAGE *__fastcall D2WinFrameImageCreate(int nX, int nY, int nWidth, int nHeight, HCELFILE hCelFile, int nEdgeX, int nEdgeY)
{
	D2WINFRAMEIMAGE *ptImageData;

#line 59
	ptImageData = (D2WINFRAMEIMAGE *)D2ALLOC2(sizeof(D2WINFRAMEIMAGE));
	memset(ptImageData, 0, sizeof(D2WINFRAMEIMAGE));
	ptImageData->eType = D2WIN_IMAGE;
	ptImageData->dwFlags |= gdwBitMasks[0];
	ptImageData->dwFlags |= gdwBitMasks[2];
	ptImageData->hCelFile = hCelFile;
	ptImageData->nX = nX;
	ptImageData->nWidth = nWidth;
	ptImageData->nY = nY;
	ptImageData->nHeight = nHeight;
	ptImageData->pfnDraw = (PFNWINCONTROL)D2WinFrameImageDraw;
	ptImageData->ptNextChild = 0;
	ptImageData->pfnMouseDown = D2WinImageMouseDown;
	ptImageData->pfnMouseUp = NULL;
	ptImageData->pfnChar = 0;
	ptImageData->pfnKey = NULL;
	ptImageData->pfnCallback = NULL;
	ptImageData->ptHotSpots = NULL;
	ptImageData->nCel = 0;
	ptImageData->dwDrawMode = 5;
	ptImageData->nEdgeX = nEdgeX;
	ptImageData->nEdgeY = nEdgeY;
	D2WinMainAddChild(ptImageData);
	return ptImageData;
}

BOOL __stdcall D2WinImageSetCelFile(void *hChild, HCELFILE hCelFile, D2WINHOTSPOT *ptHotSpots)
{
	D2WINIMAGE *ptImageData;

	ptImageData = (D2WINIMAGE *)hChild;
#line 95
	D2ASSERT(ptImageData->eType == D2WIN_IMAGE);
	ptImageData->hCelFile = hCelFile;
	ptImageData->ptHotSpots = ptHotSpots;
	return TRUE;
}

BOOL __stdcall D2WinImageSetPosition(void *hChild, int nX, int nY)
{
	D2WINIMAGE *ptImageData;

	ptImageData = (D2WINIMAGE *)hChild;
#line 108
	D2ASSERT(ptImageData->eType == D2WIN_IMAGE);
	ptImageData->nX = nX;
	ptImageData->nY = nY;
	return TRUE;
}

DWORD __fastcall D2WinImageDestroy(void *hChild)
{
	D2WINIMAGE *ptImageData;

	ptImageData = (D2WINIMAGE *)hChild;
	return D2WinMainFreeChild(ptImageData);
}

DWORD __fastcall D2WinFrameImageDestroy(D2WINFRAMEIMAGE *ptImageData)
{
	return D2WinMainFreeChild(ptImageData);
}

BOOL __stdcall D2WinImageSetCel(void *hChild, int nCel)
{
	int nLast;
	D2WINIMAGE *ptImageData;

	ptImageData = (D2WINIMAGE *)hChild;
#line 139
	D2ASSERT(ptImageData->eType == D2WIN_IMAGE);
	nLast = (int)D2CMPCelFileGetNumFrames(ptImageData->hCelFile);
	if (nCel > nLast - 1)
		nCel = nLast - 1;
	if (nCel < 0)
		nCel = 0;
	ptImageData->nCel = nCel;
	return TRUE;
}

BOOL __stdcall D2WinImageSetDrawMode(void *hChild, DWORD dwDrawMode)
{
	D2WINIMAGE *ptImageData;

	ptImageData = (D2WINIMAGE *)hChild;
#line 157
	D2ASSERT(ptImageData->eType == D2WIN_IMAGE);
	ptImageData->dwDrawMode = 5;
	return TRUE;
}

int __stdcall D2WinImageGetCels(void *hChild)
{
	D2WINIMAGE *ptImageData;

	ptImageData = (D2WINIMAGE *)hChild;
#line 169
	D2ASSERT(ptImageData->eType == D2WIN_IMAGE);
	return (int)D2CMPCelFileGetNumFrames(ptImageData->hCelFile);
}

BOOL __fastcall D2WinImageDraw(D2WINIMAGE *ptImageData)
{
	D2CELCONTEXT tCelContext;
	int nRows, nCols;
	int nRow, nCol;
	int nY;
	int nLeft;

#line 182
	D2ASSERT(ptImageData->eType == D2WIN_IMAGE);
	if (!(ptImageData->dwFlags & gdwBitMasks[2]) || !(ptImageData->dwFlags & gdwBitMasks[0]))
		return FALSE;
	if (ptImageData->hCelFile)
	{
		nY = ptImageData->nY - ptImageData->nHeight + 1;
		nLeft = ptImageData->nX;
		nCols = (ptImageData->nWidth + 255) >> 8;
		nRows = ((ptImageData->nHeight + 255) >> 8) - 1;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = ptImageData->hCelFile;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = ptImageData->nCel;
		for (nRow = nRows; nRow > 0; nRow--)
		{
			for (nCol = 0; nCol < nCols; nCol++)
			{
				D2GfxScaleDrawCel(&tCelContext, nLeft + nCol * 256, nY + 256, -1, ptImageData->dwDrawMode, 0);
				tCelContext.dwFrame++;
			}
			nY += 256;
		}
		if (nRows >= 0)
		{
			for (nCol = 0; nCol < nCols; nCol++)
			{
				D2GfxScaleDrawCel(&tCelContext, nLeft + nCol * 256, ptImageData->nY, -1, ptImageData->dwDrawMode, 0);
				tCelContext.dwFrame++;
			}
		}
	}
	return TRUE;
}

static inline void sFrameImageDrawPart(D2CLIPRECT *ptDest, D2CLIPRECT *ptSrc, D2CELCONTEXT *ptCelContext)
{
	int nCutWidth = ptSrc->nX2 - ptSrc->nX1;
	int nDestWidth = ptDest->nX2 - ptDest->nX1;
	int nCutHeight = ptSrc->nY2 - ptSrc->nY1;
	int nDestHeight = ptDest->nY2 - ptDest->nY1;

	if (nCutWidth == nDestWidth && nCutHeight == nDestHeight)
	{
		D2GfxScaleDrawSpriteClipped(ptCelContext, ptDest->nX1 - ptSrc->nX1, ptDest->nY2 - ptSrc->nY2 + 256, ptDest, 5);
		return;
	}

	int nCols = (nDestWidth + nCutWidth - 1) / nCutWidth;
	int nRows = (nDestHeight + nCutHeight - 1) / nCutHeight;
	int nY = ptDest->nY1 - ptSrc->nY1 + 256;
	D2CLIPRECT tClip;
	for (int nRow = 0; nRow < nRows; nRow++)
	{
		int nX = ptDest->nX1 - ptSrc->nX1;
		for (int nCol = 0; nCol < nCols; nCol++)
		{
			tClip.nX1 = ptDest->nX1 > ptSrc->nX1 + nX ? ptDest->nX1 : ptSrc->nX1 + nX;
			tClip.nX2 = ptDest->nX2 < tClip.nX1 + nCutWidth ? ptDest->nX2 : tClip.nX1 + nCutWidth;
			tClip.nY1 = ptDest->nY1 > ptSrc->nY1 + nY - 256 ? ptDest->nY1 : ptSrc->nY1 + nY - 256;
			tClip.nY2 = ptDest->nY2 < tClip.nY1 + nCutHeight ? ptDest->nY2 : tClip.nY1 + nCutHeight;
			D2GfxScaleDrawSpriteClipped(ptCelContext, nX, nY, &tClip, 5);
			nX += nCutWidth;
		}
		nY += nCutHeight;
	}
}

BOOL __fastcall D2WinFrameImageDraw(D2WINFRAMEIMAGE *ptImageData)
{
	D2CELCONTEXT tCelContext;
	int anDestY[4], anDestX[4];
	int anSrcX[4], anSrcY[4];
	D2CLIPRECT tDest, tSrc;
	int nEdgeX, nEdgeY;
	int nRow, nCol;

#line 271
	D2ASSERT(ptImageData->eType == D2WIN_IMAGE);
	nEdgeX = ptImageData->nEdgeX;
	nEdgeY = ptImageData->nEdgeY;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = ptImageData->hCelFile;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	anSrcX[0] = 0;
	anSrcX[1] = nEdgeX;
	anSrcX[2] = 256 - nEdgeX;
	anSrcX[3] = 256;
	anSrcY[0] = 0;
	anSrcY[1] = nEdgeY;
	anSrcY[2] = 256 - nEdgeY;
	anSrcY[3] = 256;
	anDestX[0] = ptImageData->nX;
	anDestX[1] = ptImageData->nX + nEdgeX;
	anDestX[2] = ptImageData->nX + ptImageData->nWidth - nEdgeX;
	anDestX[3] = ptImageData->nX + ptImageData->nWidth;
	anDestY[0] = ptImageData->nY - ptImageData->nHeight;
	anDestY[1] = ptImageData->nY - ptImageData->nHeight + nEdgeY;
	anDestY[2] = ptImageData->nY - nEdgeY;
	anDestY[3] = ptImageData->nY;
	for (nRow = 0; nRow < 3; nRow++)
	{
		for (nCol = 0; nCol < 3; nCol++)
		{
			tDest.nX1 = anDestX[nCol];
			tDest.nX2 = anDestX[nCol + 1];
			tDest.nY1 = anDestY[nRow];
			tDest.nY2 = anDestY[nRow + 1];
			tSrc.nX1 = anSrcX[nCol];
			tSrc.nX2 = anSrcX[nCol + 1];
			tSrc.nY1 = anSrcY[nRow];
			tSrc.nY2 = anSrcY[nRow + 1];
			sFrameImageDrawPart(&tDest, &tSrc, &tCelContext);
		}
	}
	return TRUE;
}

static BOOL __stdcall D2WinImageMouseDown(_PARAMS *ptMsg)
{
	D2WINIMAGE *ptImageData;
	D2WINHOTSPOT *ptHotSpots;
	D2WINHOTSPOT *ptHotSpot;
	int nX, nY;
	int i;
	int nHotY;

	ptImageData = (D2WINIMAGE *)ptMsg->window;
#line 345
	D2ASSERT(ptImageData->eType == D2WIN_IMAGE);
	if (!(ptImageData->dwFlags & gdwBitMasks[2]) || !(ptImageData->dwFlags & gdwBitMasks[0]))
		return FALSE;
	nX = sgtMouse.x - ptImageData->nX;
	nY = ptImageData->nHeight - ptImageData->nY + sgtMouse.y;
	ptHotSpots = ptImageData->ptHotSpots;
	if (ptHotSpots)
	{
		i = 0;
		if (ptHotSpots[i].pfnCallback)
			while (1)
			{
				ptHotSpot = &ptHotSpots[i];
				nHotY = ptHotSpot->nY;
				if (nX >= ptHotSpot->nX && nY >= nHotY - ptHotSpot->nHeight && nX < ptHotSpot->nWidth + ptHotSpot->nX && nY < nHotY)
				{
					return ptHotSpots[i].pfnCallback(ptMsg);
				}
				if (!ptHotSpots[++i].pfnCallback)
					break;
			}
	}
	if (ptImageData->pfnCallback)
		return ptImageData->pfnCallback(ptMsg);
	return FALSE;
}
