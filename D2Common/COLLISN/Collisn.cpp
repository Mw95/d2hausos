/* The statement logic of the tile, cell, rectangle, pattern and size functions, CollisnReplaceTile, CollisnNew, CollisnFree, CollisnTestCross, CollisnTestCrossAny, CollisnTestLine, CollisnFindSpawnPoint, CollisnStampTiles and CollisnTestCell follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\COLLISN\\Collisn.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "Storm.h"
#include "D2CMP.h"
#include "../DRLG/Drlg.h"

#define COL_NUM_ROOM_RECTS	3

#define CollisnCell(ptCol, x, y) ((ptCol)->pwGrid[((y) - (ptCol)->tCoords.nMinY) * (ptCol)->tCoords.nSizeGameX - (ptCol)->tCoords.nMinX + (x)])

#define COL_NO_ROOM		0x27
#define COL_ALL			0xffff

#include "../DUNGEON/FindRoomLocal.h"

static void __fastcall CollisnClearTile(COL *ptCol, struct D2TILE *hTile, int nX, int nY)
{
	BYTE *pbMask;
	BYTE *pbRow;
	WORD *pwRow;
	int nStartX;
	int nStartY;
	int nEndX;
	int nEndY;
	int nWidth;
	int nOffset;
	int x;
	int y;

	if (ptCol == NULL || ptCol->pwGrid == NULL)
		return;
	pbMask = D2CMPTileGetCollisionMask(hTile);
	nWidth = ptCol->tCoords.nSizeGameX;
	nStartY = nY <= 0 ? 0 : nY;
	nStartX = nX <= 0 ? 0 : nX;
	nEndY = nY + 5;
	pbRow = pbMask + (nY - nStartY + 4) * 5 + (nStartX - nX);
	nEndX = nX + 5;
	nOffset = nStartY * nWidth;
	for (y = nStartY; y < nEndY; y++)
	{
		pwRow = ptCol->pwGrid + nOffset;
		for (x = nStartX; x < nEndX; x++)
			pwRow[x] &= ~(WORD)pbRow[x - nStartX];
		pbRow -= 5;
		nOffset += nWidth;
	}
}

static void __fastcall CollisnStampTile(COL *ptCol, struct D2TILE *hTile, int nX, int nY)
{
	BYTE *pbMask;
	BYTE *pbRow;
	WORD *pwRow;
	int nStartX;
	int nStartY;
	int nEndX;
	int nEndY;
	int nWidth;
	int nOffset;
	int x;
	int y;

	if (ptCol == NULL || ptCol->pwGrid == NULL)
		return;
	pbMask = D2CMPTileGetCollisionMask(hTile);
	nWidth = ptCol->tCoords.nSizeGameX;
	nStartX = nX <= 0 ? 0 : nX;
	nEndX = nX + 5;
	nStartY = nY <= 0 ? 0 : nY;
	nEndY = nY + 5;
	pbRow = pbMask + (nY - nStartY + 4) * 5 + (nStartX - nX);
	nOffset = nStartY * nWidth;
	for (y = nStartY; y < nEndY; y++)
	{
		pwRow = ptCol->pwGrid + nOffset;
		for (x = nStartX; x < nEndX; x++)
			pwRow[x] |= (WORD)pbRow[x - nStartX];
		pbRow -= 5;
		nOffset += nWidth;
	}
}

static void __fastcall CollisnSetTile(COL *ptCol, struct D2TILE *hTile, int nX, int nY)
{
	BYTE *pbMask;
	BYTE *pbRow;
	WORD *pwRow;
	int nStartX;
	int nStartY;
	int nEndX;
	int nEndY;
	int nWidth;
	int nOffset;
	int x;
	int y;

	if (ptCol == NULL || ptCol->pwGrid == NULL)
		return;
	pbMask = D2CMPTileGetCollisionMask(hTile);
	nWidth = ptCol->tCoords.nSizeGameX;
	nStartY = nY <= 0 ? 0 : nY;
	nEndY = nY + 5;
	nStartX = nX <= 0 ? 0 : nX;
	nEndX = nX + 5;
	pbRow = pbMask + (nY - nStartY + 4) * 5 + (nStartX - nX);
	nOffset = nStartY * nWidth;
	for (y = nStartY; y < nEndY; y++)
	{
		pwRow = ptCol->pwGrid + nOffset;
		for (x = nStartX; x < nEndX; x++)
			pwRow[x] = (WORD)pbRow[x - nStartX];
		pbRow -= 5;
		nOffset += nWidth;
	}
}

static void __fastcall CollisnSetFlags(COL *ptCol, int nX, int nY, WORD wFlags)
{
	WORD *pwRow;
	int nStartX;
	int nStartY;
	int nEndX;
	int nEndY;
	int nWidth;
	int nOffset;
	int x;
	int y;

	if (ptCol == NULL || ptCol->pwGrid == NULL)
		return;
	nWidth = ptCol->tCoords.nSizeGameX;
	nStartY = nY <= 0 ? 0 : nY;
	nEndY = nY + 5;
	nStartX = nX <= 0 ? 0 : nX;
	nEndX = nX + 5;
	nOffset = nStartY * nWidth;
	for (y = nStartY; y < nEndY; y++)
	{
		pwRow = ptCol->pwGrid + nOffset;
		for (x = nStartX; x < nEndX; x++)
			pwRow[x] |= wFlags;
		nOffset += nWidth;
	}
}

void __fastcall CollisnReplaceTile(GAMEROOM *ptGameRoom, PTDRLGTILE ptTile, struct D2TILE *hNewTile)
{
	GAMEROOM *hRoom;
	COL *ptCol;
	int nX;
	int nY;
	int nTileX;
	int nTileY;

	hRoom = ptGameRoom;
	if (hRoom == NULL)
		return;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol == NULL)
		return;
	nX = ptCol->tTileCoords.nMinX + ptTile->nX;
	nY = ptCol->tTileCoords.nMinY + ptTile->nY;
	EnvTileToSubtile(&nX, &nY);
	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol == NULL)
		return;
	nTileX = nX - ptCol->tCoords.nMinX;
	nTileY = nY - ptCol->tCoords.nMinY;
	CollisnClearTile(ptCol, ptTile->pTile, nTileX, nTileY);
	if (hNewTile)
		CollisnStampTile(ptCol, hNewTile, nTileX, nTileY);
}

DWORD __fastcall CollisnGetZero(void)
{
	return 0;
}

static void __fastcall CollisnStampTiles(COL *ptCol, COL *ptSrcCol, PTDRLGTILE ptTiles, int nCount, BOOL fReplace);

void __fastcall CollisnNew(struct D2POOLSYSTEM *pPool, GAMEROOM *hRoomCenter)
{
	GAMERECT atRects[2];
	COL *ptCol;
	COL *ptNearCol;
	GAMEROOM **pptVisibleRooms;
	int nNumNear;
	PTDRLGTILE ptTiles;
	DWORD dwCount;
	int nCells;
	int i;

	if (hRoomCenter == NULL)
		return;
	DungeonRoomCopyRects(hRoomCenter, atRects);
	nCells = atRects[0].nWidth * atRects[0].nHeight;
#line 389
	ptCol = (COL *)D2ALLOCPOOL(pPool, (nCells + atRects[0].nHeight * 2 + sizeof(COL) / sizeof(WORD)) * sizeof(WORD));
	memcpy(&ptCol->tCoords, atRects, sizeof(atRects));
	DungeonRoomSetCollision(hRoomCenter, ptCol);
	ptCol->pwGrid = (WORD *)(ptCol + 1);
	memset(ptCol->pwGrid, 0, nCells * sizeof(WORD));
	DungeonRoomGetNear(hRoomCenter, &pptVisibleRooms, &nNumNear);
	for (i = 0; i < nNumNear; i++)
	{
		ptNearCol = DungeonRoomGetCollision(pptVisibleRooms[i]);
		ptTiles = (PTDRLGTILE)DungeonRoomGetSecondTileArray(pptVisibleRooms[i], &dwCount);
		CollisnStampTiles(ptCol, ptNearCol, ptTiles, dwCount, FALSE);
		ptTiles = (PTDRLGTILE)DungeonRoomGetFirstTileArray(pptVisibleRooms[i], &dwCount);
		CollisnStampTiles(ptCol, ptNearCol, ptTiles, dwCount, FALSE);
		ptTiles = (PTDRLGTILE)DungeonRoomGetThirdTileArray(pptVisibleRooms[i], &dwCount);
		CollisnStampTiles(ptCol, ptNearCol, ptTiles, dwCount, FALSE);
	}
}

static void __fastcall CollisnStampTiles(COL *ptCol, COL *ptSrcCol, PTDRLGTILE ptTiles, int nCount, BOOL fReplace)
{
	int nFlags;
	int nX;
	int nY;
	int nTileX;
	int nTileY;
	int i;

	for (i = 0; i < nCount; i++, ptTiles++)
	{
		nX = ptTiles->nX + ptSrcCol->tTileCoords.nMinX;
		nY = ptTiles->nY + ptSrcCol->tTileCoords.nMinY;
		EnvTileToSubtile(&nX, &nY);
		if (!DungeonCoordsContain(&ptCol->tCoords, nX, nY))
			continue;
		nTileX = nX - ptCol->tCoords.nMinX;
		nTileY = nY - ptCol->tCoords.nMinY;
		if (fReplace)
			CollisnSetTile(ptCol, ptTiles->pTile, nTileX, nTileY);
		else
			CollisnStampTile(ptCol, ptTiles->pTile, nTileX, nTileY);
		nFlags = 0;
		if (ptTiles->dwFlags & 2)
			nFlags = 16;
		if (ptTiles->dwFlags & 64)
			nFlags |= 1;
		if (ptTiles->dwFlags & 128)
			nFlags |= 4;
		if (nFlags)
			CollisnSetFlags(ptCol, nTileX, nTileY, nFlags);
	}
}

void __fastcall CollisnFree(struct D2POOLSYSTEM *pPool, GAMEROOM *ptRoom)
{
	COL *ptCol;

	if (ptRoom == NULL)
		return;
	ptCol = DungeonRoomGetCollision(ptRoom);
	if (ptCol == NULL)
		return;
#line 449
	D2FREEPOOL(pPool, ptCol);
	DungeonRoomSetCollision(ptRoom, NULL);
}

static WORD __fastcall CollisnTestCell(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	COL *ptCol;
	WORD *pwCell;

	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return COL_NO_ROOM;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol != NULL && ptCol->pwGrid != NULL)
	{
		pwCell = &ptCol->pwGrid[(nY - ptCol->tCoords.nMinY) * ptCol->tCoords.nSizeGameX - ptCol->tCoords.nMinX + nX];
		return (WORD)(pwCell[0] & (WORD)dwPattern);
	}
	return COL_NO_ROOM;
}

static void __fastcall CollisnSetCell(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	COL *ptCol;
	WORD *pwCell;

	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol != NULL && ptCol->pwGrid != NULL)
	{
		pwCell = &ptCol->pwGrid[(nY - ptCol->tCoords.nMinY) * ptCol->tCoords.nSizeGameX - ptCol->tCoords.nMinX + nX];
		pwCell[0] = pwCell[0] | (WORD)dwPattern;
	}
}

static void __fastcall CollisnClearCell(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	COL *ptCol;
	WORD *pwCell;

	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol != NULL && ptCol->pwGrid != NULL)
	{
		pwCell = &ptCol->pwGrid[(nY - ptCol->tCoords.nMinY) * ptCol->tCoords.nSizeGameX - ptCol->tCoords.nMinX + nX];
		pwCell[0] = pwCell[0] & ~(WORD)dwPattern;
	}
}

WORD __stdcall CollisnTestPoint(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	return CollisnTestCell(hRoom, nX, nY, dwPattern);
}

void __stdcall CollisnSetPoint(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	CollisnSetCell(hRoom, nX, nY, dwPattern);
}

void __stdcall CollisnClearPoint(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	CollisnClearCell(hRoom, nX, nY, dwPattern);
}

static WORD __fastcall CollisnTestRectLocal(COL *ptCol, GAMERECTLTRB *ptRect, DWORD dwPattern)
{
	WORD wResult = 0;
	WORD *pwCell;
	int nTop;
	int nBottom;
	int nLeft;
	int nRight;
	int nSkip;
	int x;
	int y;

	nTop = ptRect->top - ptCol->tCoords.nMinY;
	nBottom = ptRect->bottom - ptCol->tCoords.nMinY;
	nRight = ptRect->right - ptCol->tCoords.nMinX;
	nLeft = ptRect->left - ptCol->tCoords.nMinX;
	nSkip = ptCol->tCoords.nSizeGameX;
	pwCell = &ptCol->pwGrid[nLeft + nTop * nSkip];
	nSkip -= nRight - nLeft + 1;
	for (y = nTop; y <= nBottom; y++)
	{
		for (x = nLeft; x <= nRight; x++)
		{
			wResult |= *pwCell & (WORD)dwPattern;
			pwCell++;
		}
		pwCell += nSkip;
	}
	return wResult;
}

static void __fastcall CollisnSetRectLocal(COL *ptCol, GAMERECTLTRB *ptRect, DWORD dwPattern)
{
	WORD *pwCell;
	int nTop;
	int nBottom;
	int nLeft;
	int nRight;
	int nSkip;
	int x;
	int y;

	nTop = ptRect->top - ptCol->tCoords.nMinY;
	nBottom = ptRect->bottom - ptCol->tCoords.nMinY;
	nRight = ptRect->right - ptCol->tCoords.nMinX;
	nLeft = ptRect->left - ptCol->tCoords.nMinX;
	nSkip = ptCol->tCoords.nSizeGameX;
	pwCell = &ptCol->pwGrid[nLeft + nTop * nSkip];
	nSkip -= nRight - nLeft + 1;
	for (y = nTop; y <= nBottom; y++)
	{
		for (x = nLeft; x <= nRight; x++)
		{
			*pwCell |= (WORD)dwPattern;
			pwCell++;
		}
		pwCell += nSkip;
	}
}

static void __fastcall CollisnClearRectLocal(COL *ptCol, GAMERECTLTRB *ptRect, DWORD dwPattern)
{
	WORD wKeep;
	WORD *pwCell;
	int nTop;
	int nBottom;
	int nLeft;
	int nRight;
	int nSkip;
	int x;
	int y;

	nTop = ptRect->top - ptCol->tCoords.nMinY;
	nBottom = ptRect->bottom - ptCol->tCoords.nMinY;
	nRight = ptRect->right - ptCol->tCoords.nMinX;
	nLeft = ptRect->left - ptCol->tCoords.nMinX;
	nSkip = ptCol->tCoords.nSizeGameX;
	pwCell = &ptCol->pwGrid[nLeft + nTop * nSkip];
	nSkip -= nRight - nLeft + 1;
	wKeep = ~(WORD)dwPattern;
	for (y = nTop; y <= nBottom; y++)
	{
		for (x = nLeft; x <= nRight; x++)
		{
			*pwCell &= wKeep;
			pwCell++;
		}
		pwCell += nSkip;
	}
}

static int __fastcall CollisnClipRectToRoom(GAMEROOM *hRoom, GAMERECTLTRB *ptRect, GAMERECTLTRB *paOut)
{
	COL *ptCol;
	int nCount;

	if (ptRect->top > ptRect->bottom || ptRect->left > ptRect->right)
		return 0;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol == NULL)
		return 0;
	nCount = 1;
	paOut[0].top = ptRect->top;
	paOut[0].bottom = ptRect->bottom;
	paOut[0].left = ptRect->left;
	paOut[0].right = ptRect->right;
	if (ptRect->right >= ptCol->tCoords.nMinX + ptCol->tCoords.nSizeGameX)
	{
		paOut[0].right = ptCol->tCoords.nMinX + ptCol->tCoords.nSizeGameX - 1;
		paOut[nCount].left = paOut[0].right + 1;
		paOut[nCount].right = ptRect->right;
		paOut[nCount].top = paOut[0].top;
		paOut[nCount].bottom = paOut[0].bottom;
		nCount++;
	}
	if (ptRect->bottom >= ptCol->tCoords.nMinY + ptCol->tCoords.nSizeGameY)
	{
		paOut[0].bottom = ptCol->tCoords.nMinY + ptCol->tCoords.nSizeGameY - 1;
		paOut[nCount].left = paOut[0].left;
		paOut[nCount].right = paOut[0].right;
		paOut[nCount].top = paOut[0].bottom + 1;
		paOut[nCount].bottom = ptRect->bottom;
		nCount++;
	}
	return nCount;
}

static void __fastcall CollisnMakeRect(GAMERECTLTRB *ptRect, int nX, int nY, int nWidth, int nHeight)
{
	ptRect->left = nX - ((DWORD)nWidth >> 1);
	ptRect->right = ptRect->left + nWidth - 1;
	ptRect->top = nY - ((DWORD)nHeight >> 1);
	ptRect->bottom = ptRect->top + nHeight - 1;
}

static WORD __fastcall CollisnTestRectAcrossRooms(GAMEROOM *hRoom, GAMERECTLTRB *ptRect, DWORD dwPattern)
{
	GAMERECTLTRB atOut[COL_NUM_ROOM_RECTS];
	COL *ptCol;
	WORD wResult;
	int nCount;
	int i;
	WORD wPart;

	hRoom = RoomFindAt(hRoom, ptRect->left, ptRect->top);
	if (hRoom == NULL)
		return COL_NO_ROOM;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol == NULL)
		return COL_NO_ROOM;
	nCount = CollisnClipRectToRoom(hRoom, ptRect, atOut);
	if (nCount <= 0)
		return COL_NO_ROOM;
	wResult = CollisnTestRectLocal(ptCol, &atOut[0], dwPattern);
	for (i = 1; i < nCount; i++)
	{
		wPart = CollisnTestRectAcrossRooms(hRoom, &atOut[i], dwPattern);
		wResult = wResult | wPart;
	}
	return wResult;
}

static BOOL __fastcall CollisnTestRectAny(GAMEROOM *hRoom, GAMERECTLTRB *ptRect, DWORD dwPattern)
{
	GAMERECTLTRB atOut[COL_NUM_ROOM_RECTS];
	COL *ptCol;
	int nCount;
	WORD wResult;
	int i;

	hRoom = RoomFindAt(hRoom, ptRect->left, ptRect->top);
	if (hRoom == NULL)
		return TRUE;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol == NULL)
		return TRUE;
	nCount = CollisnClipRectToRoom(hRoom, ptRect, atOut);
	if (nCount <= 0)
		return TRUE;
	wResult = CollisnTestRectLocal(ptCol, &atOut[0], dwPattern);
	if (wResult != 0)
		return TRUE;
	for (i = 1; i < nCount; i++)
	{
		if (CollisnTestRectAny(hRoom, &atOut[i], dwPattern))
			return TRUE;
	}
	return FALSE;
}

static void __fastcall CollisnClearRectAcrossRooms(GAMEROOM *hRoom, GAMERECTLTRB *ptRect, DWORD dwPattern)
{
	GAMERECTLTRB atOut[COL_NUM_ROOM_RECTS];
	COL *ptCol;
	int nCount;
	int i;

	hRoom = RoomFindAt(hRoom, ptRect->left, ptRect->top);
	if (hRoom == NULL)
		return;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol == NULL)
		return;
	nCount = CollisnClipRectToRoom(hRoom, ptRect, atOut);
	if (nCount <= 0)
		return;
	CollisnClearRectLocal(ptCol, &atOut[0], dwPattern);
	for (i = 1; i < nCount; i++)
		CollisnClearRectAcrossRooms(hRoom, &atOut[i], dwPattern);
}

static void __fastcall CollisnSetRectAcrossRooms(GAMEROOM *hRoom, GAMERECTLTRB *ptRect, DWORD dwPattern)
{
	GAMERECTLTRB atOut[COL_NUM_ROOM_RECTS];
	COL *ptCol;
	int nCount;
	int i;

	hRoom = RoomFindAt(hRoom, ptRect->left, ptRect->top);
	if (hRoom == NULL)
		return;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol == NULL)
		return;
	nCount = CollisnClipRectToRoom(hRoom, ptRect, atOut);
	if (nCount <= 0)
		return;
	CollisnSetRectLocal(ptCol, &atOut[0], dwPattern);
	for (i = 1; i < nCount; i++)
		CollisnSetRectAcrossRooms(hRoom, &atOut[i], dwPattern);
}

#define COL_EDGE_LEFT		1
#define COL_EDGE_TOP		2
#define COL_EDGE_RIGHT		4
#define COL_EDGE_BOTTOM		8

#define CollisnFindEdges(nEdges, ptCol, nX, nY) \
	nEdges = 0; \
	if ((ptCol)->tCoords.nMinX >= (nX)) \
		nEdges = COL_EDGE_LEFT; \
	if ((ptCol)->tCoords.nMinY >= (nY)) \
		nEdges += COL_EDGE_TOP; \
	if ((ptCol)->tCoords.nMinX + (ptCol)->tCoords.nSizeGameX <= (nX) + 1) \
		nEdges += COL_EDGE_RIGHT; \
	if ((ptCol)->tCoords.nMinY + (ptCol)->tCoords.nSizeGameY <= (nY) + 1) \
		nEdges += COL_EDGE_BOTTOM;

#define CELLD_LEFT	CollisnTestCell(hRoom, nX - 1, nY, dwPattern)
#define CELLD_RIGHT	CollisnTestCell(hRoom, nX + 1, nY, dwPattern)
#define CELLD_TOP	CollisnTestCell(hRoom, nX, nY - 1, dwPattern)
#define CELLD_BOTTOM	CollisnTestCell(hRoom, nX, nY + 1, dwPattern)

static WORD __fastcall CollisnTestCross(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	COL *ptCol;
	WORD *pwCell;
	int nEdges;
	WORD wPattern;
	int nWidth;
	int nResult;

	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return (WORD)dwPattern;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol == NULL || ptCol->pwGrid == NULL)
		return (WORD)dwPattern;
	CollisnFindEdges(nEdges, ptCol, nX, nY);
	nWidth = ptCol->tCoords.nSizeGameX;
	wPattern = (WORD)dwPattern;
	pwCell = &CollisnCell(ptCol, nX, nY);
	switch (nEdges)
	{
	case 0:
		nResult = wPattern & (pwCell[0] | pwCell[1] | pwCell[-1] | pwCell[-nWidth] | pwCell[nWidth]);
		break;
	case COL_EDGE_LEFT:
		nResult = CELLD_LEFT | (wPattern & (pwCell[0] | pwCell[1] | pwCell[-nWidth] | pwCell[nWidth]));
		break;
	case COL_EDGE_TOP:
		nResult = CELLD_TOP | (wPattern & (pwCell[0] | pwCell[1] | pwCell[-1] | pwCell[nWidth]));
		break;
	case COL_EDGE_LEFT + COL_EDGE_TOP:
		nResult = CELLD_LEFT | CELLD_TOP | (wPattern & (pwCell[0] | pwCell[1] | pwCell[nWidth]));
		break;
	case COL_EDGE_RIGHT:
		nResult = CELLD_RIGHT | (wPattern & (pwCell[0] | pwCell[-1] | pwCell[-nWidth] | pwCell[nWidth]));
		break;
	case COL_EDGE_RIGHT + COL_EDGE_TOP:
		nResult = CELLD_RIGHT | CELLD_TOP | (wPattern & (pwCell[0] | pwCell[-1] | pwCell[nWidth]));
		break;
	case COL_EDGE_BOTTOM:
		nResult = CELLD_BOTTOM | (wPattern & (pwCell[0] | pwCell[1] | pwCell[-1] | pwCell[-nWidth]));
		break;
	case COL_EDGE_LEFT + COL_EDGE_BOTTOM:
		nResult = CELLD_LEFT | CELLD_BOTTOM | (wPattern & (pwCell[0] | pwCell[1] | pwCell[-nWidth]));
		break;
	case COL_EDGE_RIGHT + COL_EDGE_BOTTOM:
		nResult = CELLD_RIGHT | CELLD_BOTTOM | (wPattern & (pwCell[0] | pwCell[-1] | pwCell[-nWidth]));
		break;
	default:
		nResult = (WORD)dwPattern;
		break;
	}
	return nResult;
}

#define HIT0	(*pwCell & wPattern)
#define HIT(n)	(pwCell[n] & wPattern)

static BOOL __fastcall CollisnTestCrossAny(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	COL *ptCol;
	WORD *pwCell;
	BOOL nResult;
	int nEdges;
	WORD wPattern;
	int nWidth;

	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return TRUE;
	ptCol = DungeonRoomGetCollision(hRoom);
	if (ptCol == NULL || ptCol->pwGrid == NULL)
		return TRUE;
	CollisnFindEdges(nEdges, ptCol, nX, nY);
	nWidth = ptCol->tCoords.nSizeGameX;
	wPattern = (WORD)dwPattern;
	pwCell = &ptCol->pwGrid[(nY - ptCol->tCoords.nMinY) * nWidth - ptCol->tCoords.nMinX + nX];
	switch (nEdges)
	{
	case 0:
		nResult = HIT0 || HIT(-1) || HIT(1) || HIT(-nWidth) || HIT(nWidth);
		break;
	case COL_EDGE_LEFT:
		nResult = HIT0 || HIT(1) || HIT(-nWidth) || HIT(nWidth) || CELLD_LEFT;
		break;
	case COL_EDGE_TOP:
		nResult = HIT0 || HIT(-1) || HIT(1) || HIT(nWidth) || CELLD_TOP;
		break;
	case COL_EDGE_LEFT + COL_EDGE_TOP:
		nResult = HIT0 || HIT(1) || HIT(nWidth) || CELLD_TOP || CELLD_LEFT;
		break;
	case COL_EDGE_RIGHT:
		nResult = HIT0 || HIT(-1) || HIT(-nWidth) || HIT(nWidth) || CELLD_RIGHT;
		break;
	case COL_EDGE_RIGHT + COL_EDGE_TOP:
		nResult = HIT0 || HIT(-1) || HIT(nWidth) || CELLD_RIGHT || CELLD_TOP;
		break;
	case COL_EDGE_BOTTOM:
		nResult = HIT0 || HIT(-1) || HIT(1) || HIT(-nWidth) || CELLD_BOTTOM;
		break;
	case COL_EDGE_LEFT + COL_EDGE_BOTTOM:
		nResult = HIT0 || HIT(1) || HIT(-nWidth) || CELLD_LEFT || CELLD_BOTTOM;
		break;
	case COL_EDGE_RIGHT + COL_EDGE_BOTTOM:
		nResult = HIT0 || HIT(-1) || HIT(-nWidth) || CELLD_RIGHT || CELLD_BOTTOM;
		break;
	default:
		nResult = TRUE;
		break;
	}
	return nResult;

}

static void __fastcall CollisnSetCross(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	CollisnSetCell(hRoom, nX - 1, nY, dwPattern);
	CollisnSetCell(hRoom, nX, nY, dwPattern);
	CollisnSetCell(hRoom, nX + 1, nY, dwPattern);
	CollisnSetCell(hRoom, nX, nY - 1, dwPattern);
	CollisnSetCell(hRoom, nX, nY + 1, dwPattern);
}

static void __fastcall CollisnSetBlock(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	GAMERECTLTRB tRect;

	CollisnMakeRect(&tRect, nX, nY, 3, 3);
	CollisnSetRectAcrossRooms(hRoom, &tRect, dwPattern);
}

static void __fastcall CollisnClearCross(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	CollisnClearCell(hRoom, nX - 1, nY, dwPattern);
	CollisnClearCell(hRoom, nX, nY, dwPattern);
	CollisnClearCell(hRoom, nX + 1, nY, dwPattern);
	CollisnClearCell(hRoom, nX, nY - 1, dwPattern);
	CollisnClearCell(hRoom, nX, nY + 1, dwPattern);
}

static void __fastcall CollisnClearBlock(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	GAMERECTLTRB tRect;

	CollisnMakeRect(&tRect, nX, nY, 3, 3);
	CollisnClearRectAcrossRooms(hRoom, &tRect, dwPattern);
}

static WORD __fastcall CollisnTestBlock(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	GAMERECTLTRB tRect;
	WORD wResult;

	CollisnMakeRect(&tRect, nX, nY, 3, 3);
	wResult = CollisnTestRectAcrossRooms(hRoom, &tRect, dwPattern);
	return wResult;
}

static BOOL __fastcall CollisnTestBlockAny(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern)
{
	GAMERECTLTRB tRect;

	CollisnMakeRect(&tRect, nX, nY, 3, 3);
	return CollisnTestRectAny(hRoom, &tRect, dwPattern);
}

WORD __stdcall CollisnTestArea(GAMEROOM *hRoom, int nX, int nY, int nWidth, int nHeight, DWORD dwPattern)
{
	GAMERECTLTRB tRect;

	if (nWidth <= 1 && nHeight <= 1)
		return CollisnTestCell(hRoom, nX, nY, dwPattern);
	CollisnMakeRect(&tRect, nX, nY, nWidth, nHeight);
	return CollisnTestRectAcrossRooms(hRoom, &tRect, dwPattern);
}

WORD __stdcall CollisnTestPattern(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern)
{
	WORD wResult;
	WORD wBlocked;

	switch (ePattern)
	{
	case 0:
		wResult = CollisnTestPoint(hRoom, nX, nY, dwPattern);
		return wResult;
	case 1:
	case 3:
		wResult = CollisnTestCross(hRoom, nX, nY, dwPattern);
		return wResult;
	case 2:
	case 4:
		wResult = CollisnTestBlock(hRoom, nX, nY, dwPattern);
		return wResult;
	case 5:
		wBlocked = CollisnTestCross(hRoom, nX, nY, dwPattern);
		return wBlocked;
	default:
		return COL_ALL;
	}
}

BOOL __stdcall CollisnTestPatternAny(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern)
{
	BOOL wResult;
	BOOL wBlocked;

	switch (ePattern)
	{
	case 0:
		wResult = CollisnTestPoint(hRoom, nX, nY, dwPattern);
		return wResult;
	case 1:
	case 3:
		wResult = CollisnTestCrossAny(hRoom, nX, nY, dwPattern);
		return wResult;
	case 2:
	case 4:
		wResult = CollisnTestBlockAny(hRoom, nX, nY, dwPattern);
		return wResult;
	case 5:
		wBlocked = CollisnTestCrossAny(hRoom, nX, nY, dwPattern);
		return wBlocked;
	default:
		return TRUE;
	}
}

WORD __stdcall CollisnTestSize(GAMEROOM *hRoom, int nX, int nY, int nSize, DWORD dwPattern)
{
	switch (nSize)
	{
	case 0:
		return CollisnTestPoint(hRoom, nX, nY, dwPattern);
	case 1:
		return CollisnTestPoint(hRoom, nX, nY, dwPattern);
	case 2:
		return CollisnTestCross(hRoom, nX, nY, dwPattern);
	case 3:
		return CollisnTestBlock(hRoom, nX, nY, dwPattern);
	default:
		return COL_ALL;
	}
}

void __stdcall CollisnSetSize(GAMEROOM *hRoom, int nX, int nY, int nSize, DWORD dwPattern)
{
	switch (nSize)
	{
	case 1:
		CollisnSetPoint(hRoom, nX, nY, dwPattern);
		return;
	case 2:
		CollisnSetCross(hRoom, nX, nY, dwPattern);
		return;
	case 3:
		CollisnSetBlock(hRoom, nX, nY, dwPattern);
		return;
	}
}

void __stdcall CollisnSetPattern(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern)
{
	switch (ePattern)
	{
	case 0:
		return;
	case 1:
		CollisnSetCross(hRoom, nX, nY, dwPattern);
		if (dwPattern != 0)
			CollisnSetPoint(hRoom, nX, nY, 4096);
		return;
	case 2:
		CollisnSetBlock(hRoom, nX, nY, dwPattern);
		if (dwPattern != 0)
			CollisnSetCross(hRoom, nX, nY, 4096);
		return;
	case 3:
		CollisnSetCross(hRoom, nX, nY, dwPattern);
		if (dwPattern != 0)
			CollisnSetPoint(hRoom, nX, nY, 8192);
		return;
	case 4:
		CollisnSetBlock(hRoom, nX, nY, dwPattern);
		if (dwPattern != 0)
			CollisnSetCross(hRoom, nX, nY, 8192);
		return;
	case 5:
		CollisnSetCross(hRoom, nX, nY, dwPattern);
		return;
	}
}

void __stdcall CollisnClearSize(GAMEROOM *hRoom, int nX, int nY, int nSize, DWORD dwPattern)
{
	if (hRoom == NULL)
		return;
	switch (nSize)
	{
	case 0:
		return;
	case 1:
		CollisnClearPoint(hRoom, nX, nY, dwPattern);
		return;
	case 2:
		CollisnClearCross(hRoom, nX, nY, dwPattern);
		return;
	case 3:
		CollisnClearBlock(hRoom, nX, nY, dwPattern);
		return;
	}
}

void __stdcall CollisnClearPattern(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern)
{
	if (hRoom == NULL)
		return;
	switch (ePattern)
	{
	case 0:
		return;
	case 1:
		CollisnClearCross(hRoom, nX, nY, dwPattern);
		if (dwPattern != 0)
			CollisnClearPoint(hRoom, nX, nY, 4096);
		return;
	case 2:
		CollisnClearBlock(hRoom, nX, nY, dwPattern);
		if (dwPattern != 0)
			CollisnClearCross(hRoom, nX, nY, 4096);
		return;
	case 3:
		CollisnClearCross(hRoom, nX, nY, dwPattern);
		if (dwPattern != 0)
			CollisnClearPoint(hRoom, nX, nY, 8192);
		return;
	case 4:
		CollisnClearBlock(hRoom, nX, nY, dwPattern);
		if (dwPattern != 0)
			CollisnClearCross(hRoom, nX, nY, 8192);
		return;
	case 5:
		CollisnClearCross(hRoom, nX, nY, dwPattern);
		return;
	}
}

void __stdcall CollisnClearArea(GAMEROOM *hRoom, int nX, int nY, int nWidth, int nHeight, DWORD dwPattern)
{
	GAMERECTLTRB tRect;

	if (nWidth <= 0 || nHeight <= 0)
		return;
	if (nWidth == 1 && nHeight == 1)
	{
		CollisnClearCell(hRoom, nX, nY, dwPattern);
		return;
	}
	CollisnMakeRect(&tRect, nX, nY, nWidth, nHeight);
	CollisnClearRectAcrossRooms(hRoom, &tRect, dwPattern);
}

void __stdcall CollisnSetArea(GAMEROOM *hRoom, int nX, int nY, int nWidth, int nHeight, DWORD dwPattern)
{
	GAMERECTLTRB tRect;

	if (nWidth == 1 && nHeight == 1)
	{
		CollisnSetCell(hRoom, nX, nY, dwPattern);
		return;
	}
	CollisnMakeRect(&tRect, nX, nY, nWidth, nHeight);
	CollisnSetRectAcrossRooms(hRoom, &tRect, dwPattern);
}

WORD __fastcall CollisnMoveSize(GAMEROOM *hRoom, int nX, int nY, int nNewX, int nNewY, int nSize, DWORD dwPattern, DWORD dwTestPattern)
{
	WORD wResult;

	CollisnClearSize(hRoom, nX, nY, nSize, dwPattern);
	wResult = CollisnTestSize(hRoom, nNewX, nNewY, nSize, dwTestPattern);
	if (wResult & 5)
		CollisnSetSize(hRoom, nX, nY, nSize, dwPattern);
	else
		CollisnSetSize(hRoom, nNewX, nNewY, nSize, dwPattern);
	return wResult;
}

WORD __fastcall CollisnMovePattern(GAMEROOM *hRoom, int nX, int nY, int nNewX, int nNewY, int ePattern, DWORD dwPattern, DWORD dwTestPattern)
{
	WORD wResult;

	CollisnClearPattern(hRoom, nX, nY, ePattern, dwPattern);
	wResult = CollisnTestPattern(hRoom, nNewX, nNewY, ePattern, dwTestPattern);
	if (wResult == 0)
		CollisnSetPattern(hRoom, nNewX, nNewY, ePattern, dwPattern);
	else
		CollisnSetPattern(hRoom, nX, nY, ePattern, dwPattern);
	return wResult;
}

DWORD __fastcall CollisnProbePattern(GAMEROOM *hRoom, int nX, int nY, int nNewX, int nNewY, int ePattern, DWORD dwPattern, DWORD dwTestPattern)
{
	DWORD wResult;

	CollisnClearPattern(hRoom, nX, nY, ePattern, dwPattern);
	wResult = CollisnTestPatternAny(hRoom, nNewX, nNewY, ePattern, dwTestPattern);
	CollisnSetPattern(hRoom, nX, nY, ePattern, dwPattern);
	return wResult;
}

WORD __fastcall CollisnMoveSizeRooms(GAMEROOM *hRoom, int nX, int nY, GAMEROOM *hRoomNew, int nNewX, int nNewY, int nSize, DWORD dwPattern, DWORD dwTestPattern)
{
	WORD wResult;

	if (hRoom != NULL)
		CollisnClearSize(hRoom, nX, nY, nSize, dwPattern);
	wResult = CollisnTestSize(hRoomNew, nNewX, nNewY, nSize, dwTestPattern);
	CollisnSetSize(hRoomNew, nNewX, nNewY, nSize, dwPattern);
	return wResult;
}

WORD __fastcall CollisnPlaceSizeRooms(GAMEROOM *hRoom, int nX, int nY, GAMEROOM *hRoomNew, int nNewX, int nNewY, int nSize, DWORD dwPattern)
{
	if (hRoom != NULL)
		CollisnClearSize(hRoom, nX, nY, nSize, dwPattern);
	CollisnSetSize(hRoomNew, nNewX, nNewY, nSize, dwPattern);
	return 0;
}

DWORD __fastcall CollisnMovePatternRooms(GAMEROOM *hRoom, int nX, int nY, GAMEROOM *hRoomNew, int nNewX, int nNewY, int ePattern, DWORD dwPattern, DWORD dwTestPattern)
{
	DWORD wResult;

	if (hRoom != NULL)
		CollisnClearPattern(hRoom, nX, nY, ePattern, dwPattern);
	wResult = CollisnTestPatternAny(hRoomNew, nNewX, nNewY, ePattern, dwTestPattern);
	if (wResult == 0)
		CollisnSetPattern(hRoomNew, nNewX, nNewY, ePattern, dwPattern);
	else if (hRoom != NULL)
		CollisnSetPattern(hRoom, nX, nY, ePattern, dwPattern);
	return wResult;
}

void __fastcall CollisnDualUpdate(PTGAMEROOM hFromRoom, DWORD dwFromX, DWORD dwFromY, PTGAMEROOM hToRoom, DWORD dwToX, DWORD dwToY, DWORD dwCollisionPattern, DWORD dwCollisionMask)
{
	if (hFromRoom == NULL)
		return;
	CollisnClearPattern(hFromRoom, dwFromX, dwFromY, dwCollisionPattern, dwCollisionMask);
	CollisnSetPattern(hToRoom, dwToX, dwToY, dwCollisionPattern, dwCollisionMask);
}

#define LINE_LOAD_ROOM() \
	nRoomX = hRoom->tRect.nX; \
	nRoomY = hRoom->tRect.nY; \
	nRoomRight = hRoom->tRect.nX + hRoom->tRect.nWidth; \
	nRoomBottom = hRoom->tRect.nY + hRoom->tRect.nHeight;
#define LINE_IN_ROOM() (nX >= nRoomX && nX < nRoomRight && nY >= nRoomY && nY < nRoomBottom)
#define LINE_ENTER_ROOM() \
	hRoom = RoomFindAt(hRoom, nX, nY); \
	if (hRoom == NULL) \
		goto blocked; \
	LINE_LOAD_ROOM() \
	if (!LINE_IN_ROOM()) \
		goto blocked;

/* FIT: nSizeX as a local and nDX, nDY from the points decide the order of one sum far below; 1.14d's compiler gives 1.14d's code with and without them */
BOOL __stdcall CollisnTestLine(GAMEROOM *hRoom, PTCOLPOINT ptFrom, PTCOLPOINT ptTo, DWORD dwPattern)
{
	WORD *pwCell;
	WORD *pwEnd;
	int nX;
	int nY;
	int nEndX;
	int nEndY;
	int nDX;
	int nDY;
	int nStepX;
	int nStepY;
	int nRoomX;
	int nRoomY;
	int nRoomRight;
	int nRoomBottom;
	int nWidth;

	nX = ptFrom->nX;
	nY = ptFrom->nY;
	nEndX = ptTo->nX;
	nEndY = ptTo->nY;
	nDX = ptTo->nX - ptFrom->nX;
	nDY = ptTo->nY - ptFrom->nY;
	nStepX = 1;
	nStepY = 1;
	if (hRoom == NULL)
		goto blocked;
	if (nDX < 0)
	{
		nDX = -nDX;
		nStepX = -1;
	}
	if (nDY < 0)
	{
		nDY = -nDY;
		nStepY = -1;
	}
	LINE_LOAD_ROOM()
	if (!LINE_IN_ROOM())
	{
		LINE_ENTER_ROOM()
	}

	if (nDX == 0)
	{
		if (nDY == 0)
		{
			COL *ptCol = DungeonRoomGetCollision(hRoom);
			int nSizeX = ptCol->tCoords.nSizeGameX;
			if (ptCol->pwGrid[(nY - nRoomY) * nSizeX + nX - nRoomX] & dwPattern)
				goto blocked;
			return FALSE;
		}
		nDY++;
		for (;;)
		{
			int nSpan;
			int nRest = 0;
			if (nStepY > 0)
			{
				if (nEndY >= nRoomBottom)
				{
					nSpan = nRoomBottom - nY;
					nRest = nDY - nSpan;
					nDY = nSpan;
				}
			}
			else if (nEndY < nRoomY)
			{
				nSpan = nY - nRoomY + 1;
				nRest = nDY - nSpan;
				nDY = nSpan;
			}
			COL *ptCol = DungeonRoomGetCollision(hRoom);
			int nSizeX = ptCol->tCoords.nSizeGameX;
			pwCell = &ptCol->pwGrid[(nY - nRoomY) * nSizeX + nX - nRoomX];
			nWidth = hRoom->tRect.nWidth * nStepY;
			pwEnd = pwCell + nWidth * nDY;
			while (pwCell != pwEnd)
			{
				if (*pwCell & dwPattern)
					goto blocked;
				nY += nStepY;
				pwCell += nWidth;
			}
			if (nRest == 0)
				return FALSE;
			LINE_ENTER_ROOM()
			nDY = nRest;
		}
	}
	if (nDY == 0)
	{
		nDX++;
		for (;;)
		{
			int nSpan;
			int nRest = 0;
			if (nStepX > 0)
			{
				if (nEndX >= nRoomRight)
				{
					nSpan = nRoomRight - nX;
					nRest = nDX - nSpan;
					nDX = nSpan;
				}
			}
			else if (nEndX < nRoomX)
			{
				nSpan = nX - nRoomX + 1;
				nRest = nDX - nSpan;
				nDX = nSpan;
			}
			COL *ptCol = DungeonRoomGetCollision(hRoom);
			int nSizeX = ptCol->tCoords.nSizeGameX;
			pwCell = &ptCol->pwGrid[(nY - nRoomY) * nSizeX + nX - nRoomX];
			pwEnd = pwCell + nStepX * nDX;
			while (pwCell != pwEnd)
			{
				if (*pwCell & dwPattern)
					goto blocked;
				nX += nStepX;
				pwCell += nStepX;
			}
			if (nRest == 0)
				return FALSE;
			LINE_ENTER_ROOM()
			nDX = nRest;
		}
	}
	if (nDX >= nDY)
	{
		int nError = 0;
		nEndX += nStepX;
		for (;;)
		{
			int nEndCellX = nStepX < 0 ? nRoomX - 1 : nRoomRight;
			int nEndCellY = nStepY < 0 ? nRoomY - 1 : nRoomBottom;
			if (nY >= nRoomBottom)
				goto blocked;
			COL *ptCol = DungeonRoomGetCollision(hRoom);
			int nSizeX = ptCol->tCoords.nSizeGameX;
			pwCell = &ptCol->pwGrid[(nY - nRoomY) * nSizeX + nX - nRoomX];
			nWidth = hRoom->tRect.nWidth * nStepY;
			do
			{
				if (*pwCell & dwPattern)
					goto blocked;
				nX += nStepX;
				nError += nDY;
				if (nError >= nDX)
				{
					nError -= nDX;
					nY += nStepY;
					pwCell += nWidth;
				}
				pwCell += nStepX;
				if (nX == nEndCellX || nY == nEndCellY)
					break;
				if (nX == nEndX)
					return FALSE;
			} while (1);
			if (nX == nEndX)
				return FALSE;
			LINE_ENTER_ROOM()
		}
	}
	else
	{
		int nError = 0;
		nEndY += nStepY;
		for (;;)
		{
			int nEndCellX = nStepX < 0 ? nRoomX - 1 : nRoomRight;
			int nEndCellY = nStepY < 0 ? nRoomY - 1 : nRoomBottom;
			if (nY >= nRoomBottom)
				goto blocked;
			COL *ptCol = DungeonRoomGetCollision(hRoom);
			int nSizeX = ptCol->tCoords.nSizeGameX;
			pwCell = &ptCol->pwGrid[(nY - nRoomY) * nSizeX + nX - nRoomX];
			nWidth = hRoom->tRect.nWidth * nStepY;
			do
			{
				if (*pwCell & dwPattern)
					goto blocked;
				nY += nStepY;
				nError += nDX;
				if (nError >= nDY)
				{
					nError -= nDY;
					nX += nStepX;
					pwCell += nStepX;
				}
				pwCell += nWidth;
				if (nX == nEndCellX || nY == nEndCellY)
					break;
				if (nY == nEndY)
					return FALSE;
			} while (1);
			if (nY == nEndY)
				return FALSE;
			LINE_ENTER_ROOM()
		}
	}

blocked:
	ptTo->nX = nX;
	ptTo->nY = nY;
	return TRUE;
}

static int CollisnAbs(int n)
{
	return n < 0 ? -n : n;
}

static GAMEROOM * __fastcall CollisnFindSpawnPoint(GAMEROOM *hRoom, PTCOLPOINT ptPoint, PTCOLPOINT ptField, int nSize, DWORD dwPattern, DWORD dwFieldPattern, BOOL fFallback, int nMaxRadius, int nStep);

GAMEROOM * __stdcall CollisnFindSpawnPointRadius(GAMEROOM *hRoom, PTCOLPOINT ptSpawnPoint, int nSize, DWORD dwPattern, BOOL fFallback, int nMaxRadius)
{
	return CollisnFindSpawnPoint(hRoom, ptSpawnPoint, NULL, nSize, dwPattern, dwPattern, fFallback, nMaxRadius, 1);
}

static GAMEROOM * __fastcall CollisnFindSpawnPoint(GAMEROOM *hRoom, PTCOLPOINT ptSpawnPoint, PTCOLPOINT ptField, int nSize, DWORD dwPattern, DWORD dwFieldPattern, BOOL fFallback, int nMaxRadius, int nStep)
{
	COLPOINT tStart;
	PTCOLPOINT hField;
	int nBest;
	int nRadius;

#line 1830
	D2ASSERT(ptSpawnPoint);
	tStart = *ptSpawnPoint;
	hField = NULL;
	if (ptField)
	{
		hField = FieldTblsAllocPair();
#line 1840
		D2ASSERT(hField);
		FieldTblsSetPair(hField, ptField->nX, ptField->nY);
	}

	hRoom = RoomFindAt(hRoom, ptSpawnPoint->nX, ptSpawnPoint->nY);
	if (hRoom && !CollisnTestSize(hRoom, ptSpawnPoint->nX, ptSpawnPoint->nY, nSize, dwPattern) && (!ptField || !FieldTblsFindCandidate(hField, hRoom, ptSpawnPoint->nX, ptSpawnPoint->nY, dwFieldPattern)))
	{
		if (hField)
			FieldTblsFreePair(hField);
		return hRoom;
	}

	nBest = -1;
	for (nRadius = 1; nRadius < nMaxRadius; nRadius += nStep)
	{
		nBest = -1;
		{
			GAMEROOM *ptFound;
			int nX;
			int nY;
			int nDist;
			int nDistX;
			int nDistY;

			for (nY = tStart.nY - nRadius; nY <= tStart.nY + nRadius; nY += nStep)
			{
				for (nX = tStart.nX - nRadius; nX <= tStart.nX + nRadius; nX += nRadius * 2)
				{
					ptFound = RoomFindAt(hRoom, nX, nY);
					if (!ptFound)
						continue;
					hRoom = ptFound;
					if (CollisnTestSize(hRoom, nX, nY, nSize, dwPattern) != 0)
						continue;
					if (ptField && FieldTblsFindCandidate(hField, hRoom, nX, nY, dwFieldPattern))
						continue;
					nDistX = CollisnAbs(nX - tStart.nX);
					nDistY = CollisnAbs(nY - tStart.nY);
					nDist = nDistX + nDistY;
					if (nBest == -1 || nDist < nBest)
					{
						ptSpawnPoint->nX = nX;
						ptSpawnPoint->nY = nY;
						nBest = nDist;
					}
				}
			}
		}
		{
			GAMEROOM *ptFound;
			int nX;
			int nY;
			int nDist;
			int nDistX;
			int nDistY;

			for (nX = tStart.nX - nRadius + 1; nX <= tStart.nX + nRadius - 1; nX += nStep)
			{
				for (nY = tStart.nY - nRadius; nY <= tStart.nY + nRadius; nY += nRadius * 2)
				{
					ptFound = RoomFindAt(hRoom, nX, nY);
					if (!ptFound)
						continue;
					hRoom = ptFound;
					if (CollisnTestSize(hRoom, nX, nY, nSize, dwPattern) != 0)
						continue;
					if (ptField && FieldTblsFindCandidate(hField, hRoom, nX, nY, dwFieldPattern))
						continue;
					nDistX = CollisnAbs(nX - tStart.nX);
					nDistY = CollisnAbs(nY - tStart.nY);
					nDist = nDistX + nDistY;
					if (nBest == -1 || nDist < nBest)
					{
						ptSpawnPoint->nX = nX;
						ptSpawnPoint->nY = nY;
						nBest = nDist;
					}
				}
			}
		}
		if (nBest != -1)
			break;
	}

	if (hField)
		FieldTblsFreePair(hField);
	if (nBest != -1)
		return RoomFindAt(hRoom, ptSpawnPoint->nX, ptSpawnPoint->nY);
	else if (fFallback)
		return RoomFindAt(hRoom, ptSpawnPoint->nX, ptSpawnPoint->nY);
	return NULL;
}

GAMEROOM * __stdcall CollisnFindSpawnPointNear(GAMEROOM *hRoom, PTCOLPOINT ptSpawnPoint, int nSize, DWORD dwPattern, BOOL fFallback)
{
	return CollisnFindSpawnPoint(hRoom, ptSpawnPoint, NULL, nSize, dwPattern, dwPattern, fFallback, 50, 1);
}

GAMEROOM * __stdcall CollisnFindSpawnPointStep(GAMEROOM *hRoom, PTCOLPOINT ptSpawnPoint, int nSize, DWORD dwPattern, int nStep)
{
	return CollisnFindSpawnPoint(hRoom, ptSpawnPoint, NULL, nSize, dwPattern, dwPattern, FALSE, 50, nStep);
}

GAMEROOM * __stdcall CollisnFindSpawnPointField(GAMEROOM *hRoom, PTCOLPOINT ptSpawnPoint, PTCOLPOINT ptField, int nSize, DWORD dwPattern, DWORD dwFieldPattern, BOOL fFallback)
{
	return CollisnFindSpawnPoint(hRoom, ptSpawnPoint, ptField, nSize, dwPattern, dwFieldPattern, fFallback, 50, 1);
}

void __fastcall CollisnFindFreeArea(GAMEROOM *hRoom, PTCOLPOINT ptCoord, int nSize, DWORD dwPattern, GAMEROOM **pptRoom)
{
	GAMERECT atCoords[2];
	COLPOINT tStart;
	int n;
	int i;
	int j;
	GAMEROOM *ptRow;
	GAMEROOM *ptCell;

	tStart = *ptCoord;
	DungeonRoomCopyRects(hRoom, atCoords);
	for (n = 1; n < 50; n++)
	{
		for (i = -n; i < n; i += 2)
		{
			ptRow = hRoom;
			ptCoord->nY = tStart.nY + i;
			if (ptCoord->nY < atCoords[0].nY || ptCoord->nY >= atCoords[0].nY + atCoords[0].nHeight)
				ptRow = RoomFindAt(hRoom, ptCoord->nX, ptCoord->nY);
			if (!ptRow)
				continue;
			for (j = -n; j < n; j += 2)
			{
				ptCell = ptRow;
				DungeonRoomCopyRects(ptRow, atCoords);
				ptCoord->nX = tStart.nX + j;
				if (ptCoord->nX < atCoords[0].nX || ptCoord->nX >= atCoords[0].nX + atCoords[0].nWidth)
					ptCell = RoomFindAt(ptRow, ptCoord->nX, ptCoord->nY);
				if (ptCell && !CollisnTestArea(ptCell, ptCoord->nX, ptCoord->nY, nSize + 2, nSize + 2, dwPattern))
				{
					*pptRoom = ptCell;
					return;
				}
			}
		}
	}
	*pptRoom = NULL;
}
