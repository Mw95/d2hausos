/* The statement logic of the two unit helpers and Wall2AddRoom follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\GAME\\Wall2.cpp"
#include "D2Client.h"
#define D2UNITINFO		D2CMPUNITINFO_
#define D2CELCONTEXT	D2CMPCELCONTEXT_
#include "D2CmpTypes.h"
#undef D2UNITINFO
#undef D2CELCONTEXT
#include "DataTbls.h"
#include "TblInlines.h"
#include "UNIT/UnitRead.h"
#include "D2Macros.h"

BOOL sgfWallByLogic = 1;
int sgnPlayerLogic = 0;
int sgnPlayerTileY = 0;
int sgnPlayerTileX = 0;
RECT sgtViewRect = { 0 };

static BOOL __fastcall Wall2TestWallBeforePlayer(GAMEROOM *hRoom, DRLGTILE *ptTile);
static void __fastcall Wall2AddTileNode(VIEWFRAME *ptFrame, VIEWCELL *ptSquare, DRLGTILE *ptTile, GAMEROOM *hRoom);
static void __fastcall Wall2AddUnitNode(VIEWFRAME *ptFrame, VIEWCELL *ptSquare, UNIT *hUnit);

#define WALL2_NODES		3000

struct WALL2CONTEXT
{
 	CLIENTVIEW	*pWall;
 	RECT		tRect;
 	GAMEROOM		*hRoom;
 	DWORD		dwArg;
};

static BOOL __stdcall Wall2AddRoom(GAMEROOM *hRoom, WALL2CONTEXT *ptContext);

static inline void Wall2Squares(VIEWFRAME *pWall, DWORD dwSquares)
{
	if (!pWall->pSquares || dwSquares != pWall->dwNumSquares)
	{
		if (pWall->pSquares)
		{
#line 58
			D2FREE2(pWall->pSquares);
		}
#line 61
		pWall->pSquares = (VIEWCELL *)D2ALLOC2(dwSquares * sizeof (VIEWCELL));
		pWall->dwNumSquares = dwSquares;
	}
}

void __fastcall Wall2InitCells(CLIENTVIEW *hView)
{
	hView->tFrame.dwSquareSide = 0;
	hView->tFrame.dwNumNodes = 0;
	hView->tFrame.dwFlags = 0;
	hView->tFrame.pSquares = NULL;
}

void __fastcall Wall2FreeCells(CLIENTVIEW *hView)
{
	if (hView->tFrame.pSquares)
	{
#line 85
		D2FREE2(hView->tFrame.pSquares);
	}
	hView->tFrame.pSquares = NULL;
	hView->tFrame.dwSquareSide = 0;
	hView->tFrame.dwNumNodes = 0;
	hView->tFrame.dwFlags = 0;
}

#define WALL2_LEVEL(ptNode) \
	((int)((((DRLGTILE *)(ptNode)->pTileOrUnit)->dwFlags >> 14) & 7))

static __inline DWORD Wall2UnitLiesBelow(UNIT *ptUnit)
{
	if (!ptUnit)
		return 0;
	return (ptUnit->dwFlags0 >> 20) & 1;
}

static inline BOOL Wall2InGrid(VIEWFRAME *pWall, LONG nTileX, LONG nTileY)
{
	nTileX -= pWall->nFirstTileX;
	nTileY -= pWall->nFirstTileY;
	if (nTileX < 0)
		return FALSE;
	if (nTileY < 0)
		return FALSE;
	if (nTileX >= (LONG)pWall->dwSquareSide)
		return FALSE;
	if (nTileY >= (LONG)pWall->dwSquareSide)
		return FALSE;
	return TRUE;
}

DWORD __fastcall Wall2BuildCells(CLIENTVIEW *hView, DWORD dwArg)
{
	VIEWFRAME *pWall;
	WALL2CONTEXT tContext;
	POINT tTile;
	int nAcross, nDown;
	DWORD dwSide;
	DWORD dwX, dwY;
	VIEWCELL *ptSquare;
	UNIT *hUnit;
	DWORD dwUnitY;

	pWall = &hView->tFrame;
	nAcross = (hView->tRect.right - hView->tRect.left) / 160 + 11;
	nDown = (hView->tRect.bottom - hView->tRect.top) / 80 + 12;
	dwSide = nDown + nAcross - 1;
	Wall2Squares(pWall, dwSide * dwSide);
	hView->nViewTilesDown = nDown;
	hView->nViewTilesAcross = nAcross;
	pWall->dwSquareSide = dwSide;
	tContext.pWall = hView;
	tContext.dwArg = dwArg;
	if (D2GfxGetPerspective() != FALSE)
		SetRect(&tContext.tRect, hView->nX - 48, hView->nY - 48, hView->nX - hView->tRect.left + hView->tRect.right + 48, hView->tRect.bottom - hView->tRect.top + hView->nY);
	else
		SetRect(&tContext.tRect, hView->nX, hView->nY, hView->nX - hView->tRect.left + hView->tRect.right, hView->tRect.bottom - hView->tRect.top + hView->nY);
	sgtViewRect = tContext.tRect;
	pWall->dwNumNodes = 0;
	pWall->dwFlags = 0;
#line 828
	D2ASSERT(pWall->pSquares != NULL);
	memset(pWall->pSquares, 0, pWall->dwNumSquares * sizeof (VIEWCELL));
	DungeonCalcScreenToTileFloor(hView->nX, hView->nY, (int *)&tTile.x, (int *)&tTile.y);
	tTile.x -= 3;
	tTile.y -= hView->nViewTilesAcross;
	pWall->nFirstTileX = tTile.x;
	pWall->nFirstTileY = tTile.y;
	ptSquare = pWall->pSquares;
	for (dwY = 0; dwY < pWall->dwSquareSide; dwY++)
	{
		for (dwX = 0; dwX < pWall->dwSquareSide; dwX++, ptSquare++)
		{
			ptSquare->nTileX = tTile.x + dwX;
			ptSquare->nTileY = tTile.y + dwY;
		}
	}
	hUnit = UnitGetPlayer();
#line 849
	D2ASSERT(hUnit);
	tContext.hRoom = UnitGetControlRoom();
	sgnPlayerTileX = (ClientUnitGetX(hUnit) / 5);
	sgnPlayerTileY = (ClientUnitGetY(hUnit) / 5);
	dwUnitY = ClientUnitGetY(hUnit);

	sgnPlayerLogic = DungeonGetLogicValue(UnitGetPathRoom(hUnit), ClientUnitGetX(hUnit), dwUnitY);
	return DungeonRoomForEachNear(tContext.hRoom, (PFNROOMCALLBACK)Wall2AddRoom, &tContext);
}

#define WALL2_PLACE(ptNode, atCoords, ptTile) \
	((ptNode)->nX = ((atCoords)[0].nX + (ptTile)->nX * 5) << 3, \
	 (ptNode)->nY = ((atCoords)[0].nY + (ptTile)->nY * 5) << 3)

static inline void Wall2AddBeforeFloorNode(VIEWFRAME *ptFrame, VIEWCELL *ptSquare, GAMEROOM *hRoom, DRLGTILE *ptTile)
{
	VIEWNODE *ptNode;
	DWORD dwNode;

	if (ptTile->nOrientation != 0 && ptTile->nOrientation != 13 && !(ptTile->dwFlags & 4))
		ptSquare->field_00 |= 4;
	dwNode = ptFrame->dwNumNodes;
	ptFrame->dwNumNodes = dwNode + 1;
	if (dwNode >= WALL2_NODES)
		return;
	ptNode = &ptFrame->atNodes[dwNode];
	ptNode->pTileOrUnit = ptTile;
	ptNode->dwFlags = 1;
	ptNode->ptNext = NULL;
	{
		GAMERECT atCoords[2];

		DungeonRoomCopyRects(hRoom, atCoords);
		WALL2_PLACE(ptNode, atCoords, ptTile);
	}
	ptFrame->dwFlags |= gdwBitMasks[0];
	{
		VIEWNODE *ptCurr, *ptPrev;
		int nLevel;

		if (!ptSquare->ptBeforeFloorNodes)
		{
			ptSquare->ptBeforeFloorNodes = ptNode;
			return;
		}
		ptCurr = ptSquare->ptBeforeFloorNodes;
		ptPrev = NULL;
		nLevel = WALL2_LEVEL(ptNode);
		for (; ptCurr->ptNext; ptCurr = ptCurr->ptNext)
		{
			if (nLevel < WALL2_LEVEL(ptCurr))
			{
				ptNode->ptNext = ptCurr;
				if (ptPrev)
					ptPrev->ptNext = ptNode;
				else
					ptSquare->ptBeforeFloorNodes = ptNode;
				break;
			}
			ptPrev = ptCurr;
		}
		if (ptCurr->ptNext)
			return;
		ptCurr->ptNext = ptNode;
	}
}

static inline void Wall2AddWallNode(VIEWFRAME *ptFrame, VIEWCELL *ptSquare, GAMEROOM *hRoom, DRLGTILE *ptTile)
{
	VIEWNODE *ptNode;
	DWORD dwNode, dwFade, dwTime;

	if (ptTile->nOrientation != 0 && ptTile->nOrientation != 13 && !(ptTile->dwFlags & 4))
		ptSquare->field_00 |= 4;
	dwNode = ptFrame->dwNumNodes;
	ptFrame->dwNumNodes = dwNode + 1;
	if (dwNode >= WALL2_NODES)
		return;
	dwTime = GetTickCount() + 500;
	ptNode = &ptFrame->atNodes[dwNode];
	ptNode->dwFlags = 1;
	ptNode->pTileOrUnit = ptTile;
	ptNode->ptNext = NULL;
	if (!((BYTE)ptTile->dwFlags & 4))
	{
		if (Wall2TestWallBeforePlayer(hRoom, ptTile) != FALSE)
		{
			dwFade = ptTile->dwFadeFlags;
			if (!(dwFade & 1))
			{
				ptTile->bFadeFromAlpha = 255;
				ptTile->bFadeToAlpha = 128;
				if (ptTile->bAlpha == 255)
					ptTile->dwFadeEndTick = dwTime;
				else
					ptTile->dwFadeEndTick = (ptTile->bAlpha - 255) * 500 / 127 + dwTime;
				ptTile->dwFadeFlags = dwFade | 3;
			}
		}
		else
		{
			dwFade = ptTile->dwFadeFlags;
			if (dwFade & 1)
			{
				ptTile->bFadeFromAlpha = 128;
				ptTile->bFadeToAlpha = 255;
				if (ptTile->bAlpha == 128)
					ptTile->dwFadeEndTick = dwTime;
				else
					ptTile->dwFadeEndTick = (128 - ptTile->bAlpha) * 500 / 127 + dwTime;
				ptTile->dwFadeFlags = (dwFade & ~1u) | 2;
			}
		}
	}
	{
		GAMERECT atCoords[2];

		DungeonRoomCopyRects(hRoom, atCoords);
		WALL2_PLACE(ptNode, atCoords, ptTile);
	}
	{
		VIEWNODE *ptCurr, *ptPrev;
		int nLevel;

		if (!ptSquare->ptWallNodes)
		{
			ptSquare->ptWallNodes = ptNode;
			return;
		}
		ptCurr = ptSquare->ptWallNodes;
		ptPrev = NULL;
		nLevel = WALL2_LEVEL(ptNode);
		for (; ptCurr->ptNext; ptCurr = ptCurr->ptNext)
		{
			if (nLevel < WALL2_LEVEL(ptCurr))
			{
				ptNode->ptNext = ptCurr;
				if (ptPrev)
					ptPrev->ptNext = ptNode;
				else
					ptSquare->ptWallNodes = ptNode;
				break;
			}
			ptPrev = ptCurr;
		}
		if (ptCurr->ptNext)
			return;
		ptCurr->ptNext = ptNode;
	}
}

static inline void Wall2AddAboveFloorNode(VIEWFRAME *ptFrame, VIEWCELL *ptSquare, GAMEROOM *hRoom, DRLGTILE *ptTile)
{
	VIEWNODE *ptNode;
	DWORD dwNode;

	dwNode = ptFrame->dwNumNodes;
	ptFrame->dwNumNodes = dwNode + 1;
	if (dwNode >= WALL2_NODES)
		return;
	ptNode = &ptFrame->atNodes[dwNode];
	ptNode->pTileOrUnit = ptTile;
	ptNode->dwFlags = 1;
	ptNode->ptNext = NULL;
	{
		GAMERECT atCoords[2];

		DungeonRoomCopyRects(hRoom, atCoords);
		WALL2_PLACE(ptNode, atCoords, ptTile);
	}
	ptFrame->dwFlags |= gdwBitMasks[1];
	{
		VIEWNODE *ptCurr, *ptPrev;
		int nLevel;

		if (!ptSquare->ptAboveFloorNodes)
		{
			ptSquare->ptAboveFloorNodes = ptNode;
			return;
		}
		ptCurr = ptSquare->ptAboveFloorNodes;
		ptPrev = NULL;
		nLevel = WALL2_LEVEL(ptNode);
		for (; ptCurr->ptNext; ptCurr = ptCurr->ptNext)
		{
			if (nLevel < WALL2_LEVEL(ptCurr))
			{
				ptNode->ptNext = ptCurr;
				if (ptPrev)
					ptPrev->ptNext = ptNode;
				else
					ptSquare->ptAboveFloorNodes = ptNode;
				break;
			}
			ptPrev = ptCurr;
		}
		if (ptCurr->ptNext)
			return;
		ptCurr->ptNext = ptNode;
	}
}

static inline void Wall2AddStandingUnit(VIEWFRAME *ptFrame, VIEWCELL *ptSquare, UNIT *hUnit)
{
	VIEWNODE *ptCurr;
	VIEWNODE *ptNode;
	DWORD dwNode;

	dwNode = ptFrame->dwNumNodes;
	ptFrame->dwNumNodes = dwNode + 1;
	if (dwNode < WALL2_NODES)
	{
		ptNode = &ptFrame->atNodes[dwNode];
		ptNode->dwFlags = 0;
		ptNode->pTileOrUnit = hUnit;
		ptNode->ptNext = NULL;
		ptNode->nX = (ClientUnitGetX(hUnit) << 3);
		ptNode->nY = (ClientUnitGetY(hUnit) << 3);
		if (!ptSquare->ptUnitNodes)
		{
			ptSquare->ptUnitNodes = ptNode;
			return;
		}
		ptCurr = ptSquare->ptUnitNodes;
		while (ptCurr->ptNext)
			ptCurr = ptCurr->ptNext;
		ptCurr->ptNext = ptNode;
	}
}

static inline void Wall2AddUnitShadow(VIEWFRAME *ptFrame, VIEWCELL *ptSquare, UNIT *hUnit)
{
	VIEWNODE *ptCurr;
	VIEWNODE *ptNode;
	DWORD dwNode;

	dwNode = ptFrame->dwNumNodes;
	ptFrame->dwNumNodes = dwNode + 1;
	if (dwNode < WALL2_NODES)
	{
		ptNode = &ptFrame->atNodes[dwNode];
		ptNode->dwFlags = 2;
		ptNode->pTileOrUnit = hUnit;
		ptNode->ptNext = NULL;
		ptNode->nX = (ClientUnitGetX(hUnit) << 3);
		ptNode->nY = (ClientUnitGetY(hUnit) << 3);
		ptFrame->dwFlags |= gdwBitMasks[3];
		if (ptSquare->field_10 == 0)
		{
			ptSquare->field_10 = ptNode;
			return;
		}
		ptCurr = ptSquare->field_10;
		while (ptCurr->ptNext)
			ptCurr = ptCurr->ptNext;
		ptCurr->ptNext = ptNode;
	}
}

static inline BOOL Wall2TileInView(DRLGTILE *ptTile, RECT *ptRect)
{
	if (ptTile->nScreenX > ptRect->right)
		return FALSE;
	if (ptTile->nScreenX + 160 < ptRect->left)
		return FALSE;
	return TRUE;
}

static BOOL __stdcall Wall2AddRoom(GAMEROOM *hRoom, WALL2CONTEXT *ptContext)
{
	VIEWFRAME *pWall;
	RECT tRoom;
	DRLGTILE *ptTile, *patTiles;
	D2TILE *ptLibTile;
	DWORD dwTiles, i;
	int nY;
	VIEWCELL *ptSquare;
	DWORD dwFlags;
	UNIT *hUnit;

	pWall = &ptContext->pWall->tFrame;
	DungeonRoomGetScaledBounds(hRoom, &tRoom);
	if (tRoom.left > ptContext->tRect.right || tRoom.top > ptContext->tRect.bottom + 400 || tRoom.right < ptContext->tRect.left - 200 || tRoom.bottom < ptContext->tRect.top)
		return TRUE;
	patTiles = (DRLGTILE *)DungeonRoomGetFirstTileArray(hRoom, &dwTiles);
	for (i = 0; i < dwTiles; i++)
	{
		LONG lTileX, lTileY;
		int nHeight;

		ptTile = &patTiles[i];
		ptLibTile = (D2TILE *)ptTile->pTile;
		nHeight = D2CMPTileGetHeight((D2TILE *)ptTile->pTile);
		DungeonCalcScreenToTileFloor(ptTile->nScreenX, ptTile->nScreenY, (int *)&lTileX, (int *)&lTileY);
		lTileY--;
		if (Wall2TileInView(ptTile, &ptContext->tRect) == FALSE)
			continue;
		nY = ptTile->nScreenY - ptLibTile->wYOffset;
		if (nY + nHeight > ptContext->tRect.bottom || nY - nHeight < ptContext->tRect.top || Wall2InGrid(pWall, lTileX, lTileY) == FALSE)
			continue;
		lTileX -= pWall->nFirstTileX;
		lTileY -= pWall->nFirstTileY;
		ptSquare = &pWall->pSquares[pWall->dwSquareSide * lTileY + lTileX];
		ptSquare->field_00 = 0;
		dwFlags = ptTile->dwFlags;
		if (!(dwFlags & 114688))
		{
			Wall2AddTileNode(pWall, ptSquare, ptTile, hRoom);
			continue;
		}
		switch (ptTile->nOrientation)
		{
		case 16:
		case 17:
		case 18:
		case 19:
			Wall2AddBeforeFloorNode(pWall, ptSquare, hRoom, ptTile);
			break;
		default:
			Wall2AddWallNode(pWall, ptSquare, hRoom, ptTile);
			break;
		case 15:
			Wall2AddAboveFloorNode(pWall, ptSquare, hRoom, ptTile);
			break;
		}
	}
	patTiles = (DRLGTILE *)DungeonRoomGetThirdTileArray(hRoom, &dwTiles);
	for (i = 0; i < dwTiles; i++)
	{
		LONG lTileX, lTileY;
		int nHeight;

		ptTile = &patTiles[i];
		nHeight = D2CMPTileGetHeight((D2TILE *)ptTile->pTile);
		DungeonCalcScreenToTileFloor(ptTile->nScreenX, ptTile->nScreenY, (int *)&lTileX, (int *)&lTileY);
		lTileY--;
		if (Wall2TileInView(ptTile, &ptContext->tRect) == FALSE)
			continue;
		nY = ptTile->nScreenY;
		if (nY + nHeight > ptContext->tRect.bottom || nY - nHeight < ptContext->tRect.top)
			continue;
		if (Wall2InGrid(pWall, lTileX, lTileY) == FALSE)
			continue;
		lTileX -= pWall->nFirstTileX;
		lTileY -= pWall->nFirstTileY;
		ptSquare = &pWall->pSquares[pWall->dwSquareSide * lTileY + lTileX];
		Wall2AddTileNode(pWall, ptSquare, ptTile, hRoom);
	}
	if (ptContext->dwArg != 0)
		return TRUE;
	for (hUnit = (UNIT *)DungeonRoomGetUnitList(hRoom); hUnit; hUnit = hUnit->ptRoomNext)
	{
		LONG lTileX, lTileY;

		lTileX = (LONG)UnitGetScreenX(hUnit);
		lTileY = (LONG)UnitGetScreenY(hUnit);
		DungeonCalcScreenToTileFloor(lTileX, lTileY, (int *)&lTileX, (int *)&lTileY);
		if (Wall2InGrid(pWall, lTileX, lTileY) == FALSE)
			continue;
		lTileX -= pWall->nFirstTileX;
		lTileY -= pWall->nFirstTileY;
#line 768
		D2ASSERT(lTileX >= 0 && lTileX < (LONG) ( pWall->dwSquareSide ));
#line 769
		D2ASSERT(lTileY >= 0 && lTileY < (LONG) ( pWall->dwSquareSide ));
		ptSquare = &pWall->pSquares[pWall->dwSquareSide * lTileY + lTileX];
		if (UnitTestDrawnUnder(hUnit) != FALSE)
			{ Wall2AddUnitNode(pWall, ptSquare, hUnit); continue; }
		if (Wall2UnitLiesBelow(hUnit) != 0)
			{ Wall2AddUnitNode(pWall, ptSquare, hUnit); continue; }
		Wall2AddStandingUnit(pWall, ptSquare, hUnit);
		if (UnitIsReady(hUnit) != 0)
			Wall2AddUnitShadow(pWall, ptSquare, hUnit);
	}
	return TRUE;
}

static BOOL __fastcall Wall2TestWallBeforePlayer(GAMEROOM *hRoom, DRLGTILE *ptTile)
{
	GAMERECT atCoords[2];
	DRLGLOGICNODE *ptLogic;
	int nTileX, nTileY;
	int nUnitX, nUnitY;

	if (sgfWallByLogic != FALSE)
	{
		ptLogic = ptTile->ptLogicNode;
		if (!ptLogic)
			return FALSE;
		if (ptLogic->nLogic == sgnPlayerLogic)
			return FALSE;
		if (sgnPlayerTileX < ptLogic->nLeft)
			return TRUE;
		return sgnPlayerTileY < ptLogic->nTop;
	}
	else
	{
		DungeonRoomCopyRects(hRoom, atCoords);
		nTileX = atCoords[0].nX + ptTile->nX * 5;
		nTileY = atCoords[0].nY + ptTile->nY * 5;
		nUnitX = sgnPlayerTileX * 5;
		nUnitY = sgnPlayerTileY * 5;
		if (nUnitX < nTileX && nUnitX > nTileX - 20)
		{
			switch (ptTile->nOrientation)
			{
			case 1:
			case 4:
			case 5:
			case 7:
			case 8:
			case 10:
			case 12:
				return TRUE;
			}
		}
		if (nUnitY < nTileY && nUnitY > nTileY - 20)
		{
			switch (ptTile->nOrientation)
			{
			case 2:
			case 3:
			case 6:
			case 7:
			case 9:
			case 11:
			case 12:
				return TRUE;
			}
		}
		return FALSE;
	}
}

static void __fastcall Wall2AddTileNode(VIEWFRAME *ptFrame, VIEWCELL *ptSquare, DRLGTILE *ptTile, GAMEROOM *hRoom)
{
	VIEWNODE *ptNode;
	DWORD dwNode;
	VIEWNODE *ptCurr;

	dwNode = ptFrame->dwNumNodes;
	ptFrame->dwNumNodes = dwNode + 1;
	if (dwNode < WALL2_NODES)
	{
		GAMERECT atCoords[2];

		ptNode = &ptFrame->atNodes[dwNode];
		ptNode->dwFlags = 1;
		ptNode->pTileOrUnit = ptTile;
		ptNode->ptNext = NULL;
		DungeonRoomCopyRects(hRoom, atCoords);
		WALL2_PLACE(ptNode, atCoords, ptTile);
		ptFrame->dwFlags |= gdwBitMasks[3];
		if (ptSquare->field_10 == 0)
		{
			ptSquare->field_10 = ptNode;
			return;
		}
		ptCurr = ptSquare->field_10;
		while (ptCurr->ptNext)
			ptCurr = ptCurr->ptNext;
		ptCurr->ptNext = ptNode;
	}
}

static void __fastcall Wall2AddUnitNode(VIEWFRAME *ptFrame, VIEWCELL *ptSquare, UNIT *hUnit)
{
	VIEWNODE *ptNode;
	DWORD dwNode;
	VIEWNODE *ptCurr;

	dwNode = ptFrame->dwNumNodes;
	ptFrame->dwNumNodes = dwNode + 1;
	if (dwNode >= WALL2_NODES)
		return;
	ptNode = &ptFrame->atNodes[dwNode];
	ptNode->dwFlags = 0;
	ptNode->pTileOrUnit = hUnit;
	ptNode->ptNext = NULL;
	ptNode->nX = (ClientUnitGetX(hUnit) << 3);
	ptNode->nY = (ClientUnitGetY(hUnit) << 3);
	ptFrame->dwFlags |= gdwBitMasks[3];
	if (ptSquare->field_10 == 0)
	{
		ptSquare->field_10 = ptNode;
		return;
	}
	ptCurr = ptSquare->field_10;
	while (ptCurr && ptCurr->ptNext)
		ptCurr = ptCurr->ptNext;
	ptCurr->ptNext = ptNode;
}
