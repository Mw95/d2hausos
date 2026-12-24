/* The statement logic of DungeonRoomFree follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DUNGEON\\Dungeon.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "../DRLG/Drlg.h"
#include "../UNITS/UnitsLocal.h"

void __fastcall DungeonRoomFree(struct D2POOLSYSTEM *pPool, GAMEROOM *ptRoom);

PTACT __stdcall DungeonNewAct(BYTE bAct, DWORD dwMapSeed, DWORD dwClient, DWORD dwGame, BYTE bDifficulty, struct D2POOLSYSTEM *pPool, int nInitLevel, PFNDRLGROOMBUILT pfnRoomBuilt, PFNDRLGTOWNPLACED pfnTownPlaced)
{
	PTACT ptAct;

#line 25
	ptAct = (PTACT)D2ALLOCPOOL(pPool, sizeof(ACT));
	memset(ptAct, 0, sizeof(ACT));
	ptAct->dwMapSeed = dwMapSeed;
	ptAct->dwIsClientAct = dwClient;
	ptAct->bActIndex = bAct;
	ptAct->pMemPool = pPool;
	if (dwClient)
		ptAct->ptDrlgAct = DrlgNewAct(ptAct, bAct, NULL, dwMapSeed, 0, 1, dwGame, bDifficulty, pfnRoomBuilt, pfnTownPlaced);
	else
	{
		ptAct->dwInitLevelId = nInitLevel;
		ptAct->ptDrlgAct = DrlgNewAct(ptAct, bAct, NULL, dwMapSeed, nInitLevel, 0, dwGame, bDifficulty, pfnRoomBuilt, pfnTownPlaced);
	}
	ptAct->ptEnv = EnvNew(pPool);
	DrlgInitActTile(ptAct->ptDrlgAct, &ptAct->tTile);
	return ptAct;
}

DWORD __stdcall DungeonFreeAct(PTACT ptAct)
{
	GAMEROOM *ptRoom;
	GAMEROOM *ptNext;

#line 58
	D2ASSERT(ptAct);
	if (ptAct->ptDrlgAct)
	{
		DrlgFreeAct(ptAct->ptDrlgAct);
		ptAct->ptDrlgAct = NULL;
	}
	for (ptRoom = ptAct->ptFirstRoom; ptRoom; ptRoom = ptNext)
	{
		ptNext = ptRoom->ptActNext;
		DungeonRoomFree(ptAct->pMemPool, ptRoom);
	}
	if (ptAct->ptEnv)
	{
		EnvFree(ptAct->pMemPool, ptAct->ptEnv);
		ptAct->ptEnv = NULL;
	}
#line 82
	return D2FREEPOOL(ptAct->pMemPool, ptAct);
}

struct D2POOLSYSTEM *__fastcall DungeonActGetPool(PTACT ptAct)
{
	return ptAct->pMemPool;
}

void __stdcall DungeonRoomSetWarpsDefAllowed(PTGAMEROOM ptRoom, int nValue)
{
#line 98
	D2ASSERT(ptRoom);
	DrlgRoomSetWarpsDefAllowed(ptRoom->ptDrlgRoom, nValue);
}

static __inline DWORD UnitReadKeep(PTUNIT ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	return ptUnit->dwFlags0 >> 22 & 1;
}

UNIT *__stdcall DungeonRoomGetWarpUnit(PTGAMEROOM ptRoom, int bExit, PTLVLWARPTXT *pptWarpDef)
{
	GAMEROOM *hRoomDest;
	UNIT *ptUnit;
	int nWarpBack;
	DWORD eType;
	int nClass;
	PTLVLWARPTXT ptWarpDef;

#line 106
	D2ASSERT(ptRoom);
	hRoomDest = DrlgRoomGetWarpDest(ptRoom->ptDrlgRoom, bExit, &nWarpBack, &ptWarpDef);
#line 113
	D2ASSERT(hRoomDest);
	for (ptUnit = hRoomDest->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
	{
		eType = UnitGetType(ptUnit);
		nClass = UnitGetClass(ptUnit);
		if (eType == UNIT_ROOMTILE && nClass == nWarpBack)
			break;
	}
	*pptWarpDef = ptWarpDef;
	return ptUnit;
}

PTLVLWARPTXT __stdcall DungeonRoomGetUnitWarpDef(PTGAMEROOM ptRoom, UNIT *ptUnit)
{
#line 138
	D2ASSERT(ptRoom);
	return DrlgRoomGetUnitWarpDef(ptRoom->ptDrlgRoom, ptUnit);
}

DWORD __stdcall DungeonRoomGetSecondTileArray(GAMEROOM *ptRoom, DWORD *pdwOut)
{
	if (ptRoom != NULL && ptRoom->ptTiles != NULL)
	{
		*pdwOut = ptRoom->ptTiles->dwNumFloors;
		return ptRoom->ptTiles->dwFloors;
	}
	*pdwOut = 0;
	return 0;
}

DWORD __stdcall DungeonRoomGetFirstTileArray(GAMEROOM *ptRoom, DWORD *pdwOut)
{
#line 177
	D2ASSERT(ptRoom);
	*pdwOut = ptRoom->ptTiles->dwNumWalls;
	return ptRoom->ptTiles->dwWalls;
}

DWORD __stdcall DungeonRoomGetThirdTileArray(GAMEROOM *ptRoom, DWORD *pdwOut)
{
#line 190
	D2ASSERT(ptRoom);
	*pdwOut = ptRoom->ptTiles->dwNumShadows;
	return ptRoom->ptTiles->dwShadows;
}

struct DRLGTILE *__stdcall DungeonActGetTile(PTACT ptAct)
{
	return &ptAct->tTile;
}

void __stdcall DungeonRoomCopyRects(GAMEROOM *ptRoom, void *ptCoords)
{
#line 209
	D2ASSERT(ptCoords);
	if (!ptRoom)
	{
		ErrorManagerLog(" ----- RJS NOTE: Would have crashed, see code");
		memset(ptCoords, 0, sizeof(GAMERECT) * 2);
		return;
	}
	memcpy(ptCoords, &ptRoom->tRect, sizeof(GAMERECT) * 2);
}

void __stdcall DungeonRoomGetNear(GAMEROOM *ptRoom, GAMEROOM ***pppNear, int *pnNumNear)
{
#line 234
	D2ASSERT(ptRoom);
	*pnNumNear = ptRoom->dwNumNear;
	*pppNear = ptRoom->pptVisibleRooms;
}

GAMEROOM *__fastcall sNewRoomStruct(struct D2POOLSYSTEM *pMemPool) /* FIT: external or static: no witness */
{
	GAMEROOM *ptRoom;

#line 243
	ptRoom = (GAMEROOM *)D2ALLOCPOOL(pMemPool, 128);
	memset(ptRoom, 0, 128);
	return ptRoom;
}

static __inline GAMEROOM *sAllocRoom(ACT *ptAct, ROOM *ptDrlgRoom, GAMERECT *ptRects, PTDRLGTILEARRAYS ptTiles, DWORD dwSeed, DWORD dwFlags)
{
	GAMEROOM *ptRoom;
	GAMEROOM *ptRoomAdj;
	DWORD i;
	struct D2POOLSYSTEM *pMemPool;
	DWORD nNear;

	ptRoom = sNewRoomStruct(ptAct->pMemPool);
	ptRoom->dwFlags = dwFlags;
	SeedSet(&ptRoom->tSeed, dwSeed);
	ptRoom->ptDrlgRoom = ptDrlgRoom;
	memcpy(&ptRoom->tRect, ptRects, 2 * sizeof(GAMERECT));
	ptRoom->ptTiles = (PTDUNGEONTILEINFO)ptTiles;
	ptRoom->ptActNext = ptAct->ptFirstRoom;
	ptAct->ptFirstRoom = ptRoom;
	ptAct->dwRoomsAdded = 1;
	ptRoom->ptAct = ptAct;
	DrlgRoomSetGameRoom(ptDrlgRoom, ptRoom);
	pMemPool = ptAct->pMemPool;
	nNear = DrlgRoomGetNearCount(ptRoom->ptDrlgRoom);
#line 254
	ptRoom->pptVisibleRooms = (GAMEROOM **)D2ALLOCPOOL(pMemPool, nNear * sizeof(GAMEROOM *));

	ptRoom->dwNumNear = DrlgRoomGetNearGameRooms(ptRoom->ptDrlgRoom, ptRoom->pptVisibleRooms);
	for (i = 0; i < ptRoom->dwNumNear; i++)
	{
		ptRoomAdj = ptRoom->pptVisibleRooms[i];
#line 262
		D2ASSERT(ptRoomAdj);
		if (ptRoomAdj != ptRoom)
			ptRoomAdj->dwNumNear = DrlgRoomGetNearGameRooms(ptRoomAdj->ptDrlgRoom, ptRoomAdj->pptVisibleRooms);
	}
	return ptRoom;
}

typedef void (__fastcall *PFNDUNGEONROOMMADE)(GAMEROOM *ptRoom);

GAMEROOM *__fastcall DungeonNewRoom(ACT *ptAct, ROOM *ptDrlgRoom, GAMERECT *ptRects, PTDRLGTILEARRAYS ptTiles, DWORD dwSeed, DWORD dwFlags)
{
	GAMEROOM *ptRoom;
	PFNDUNGEONROOMMADE pfnRoomMade;

#line 279
	D2ASSERT(ptAct);
	ptRoom = sAllocRoom(ptAct, ptDrlgRoom, ptRects, ptTiles, dwSeed, dwFlags);
	CollisnNew(ptAct->pMemPool, ptRoom);
	pfnRoomMade = (PFNDUNGEONROOMMADE)ptAct->dwRoomMadeCallback;
	if (pfnRoomMade)
		pfnRoomMade(ptRoom);
	return ptRoom;
}

DWORD __stdcall DungeonRoomsOverlap(GAMEROOM *ptFirst, GAMEROOM *ptSecond)
{
#line 316
	D2ASSERT(ptFirst);
#line 319
	D2ASSERT(ptSecond);
	if (ptFirst->tRect2.nX > ptSecond->tRect2.nX + ptSecond->tRect2.nWidth)
		return 0;
	if (ptFirst->tRect2.nX + ptFirst->tRect2.nWidth < ptSecond->tRect2.nX)
		return 0;
	if (ptFirst->tRect2.nY > ptSecond->tRect2.nY + ptSecond->tRect2.nHeight)
		return 0;
	return (ptFirst->tRect2.nY + ptFirst->tRect2.nHeight >= ptSecond->tRect2.nY);
}

DWORD __stdcall DungeonRoomTestPointInSecondRect(GAMEROOM *hRoom, int nX, int nY)
{
#line 358
	D2ASSERT(hRoom);
	if (nX < hRoom->tRect2.nX || nX >= hRoom->tRect2.nX + hRoom->tRect2.nWidth)
		return 0;
	if (nY < hRoom->tRect2.nY || nY >= hRoom->tRect2.nY + hRoom->tRect2.nHeight)
		return 0;
	return 1;
}

DWORD __stdcall DungeonRoomGetSecondRectShape(GAMEROOM *pPrimary, DWORD dwUnused)
{
	dwUnused;
#line 377
	D2ASSERT(pPrimary);
	if (pPrimary->tRect2.nX > pPrimary->tRect2.nX + pPrimary->tRect2.nWidth)
		return 0;
	if (pPrimary->tRect2.nX + pPrimary->tRect2.nWidth < pPrimary->tRect2.nX)
		return 0;
	if (pPrimary->tRect2.nY > pPrimary->tRect2.nY + pPrimary->tRect2.nHeight)
		return 0;
	if (pPrimary->tRect2.nY + pPrimary->tRect2.nHeight < pPrimary->tRect2.nY)
		return 0;
	if (pPrimary->tRect2.nX == pPrimary->tRect2.nX + pPrimary->tRect2.nWidth)
		return 1;
	if (pPrimary->tRect2.nY == pPrimary->tRect2.nY + pPrimary->tRect2.nHeight)
		return 3;
	return 4;
}

GAMEROOM * __stdcall DungeonTestRoomGame(ACT *hRoom, int nX, int nY)
{
	GAMEROOM *ptRoom;

	for (ptRoom = hRoom->ptFirstRoom; ptRoom; ptRoom = ptRoom->ptActNext)
	{
		if (nX >= ptRoom->tRect2.nX && nX < ptRoom->tRect2.nX + ptRoom->tRect2.nWidth && nY >= ptRoom->tRect2.nY && nY < ptRoom->tRect2.nY + ptRoom->tRect2.nHeight)
			return ptRoom;
	}
	return NULL;
}

GAMEROOM * __stdcall DungeonRoomFindNearByPoint(GAMEROOM *ptRoom, int nX, int nY)
{
	DWORD i;
	GAMEROOM *pTemp;

#line 429
	D2ASSERT(ptRoom);
	i = 0;
	if (i < ptRoom->dwNumNear)
	while (1)
	{
		pTemp = ptRoom->pptVisibleRooms[i];
#line 433
		D2ASSERT(pTemp);
		if (nX >= pTemp->tRect2.nX && nX < pTemp->tRect2.nX + pTemp->tRect2.nWidth && nY >= pTemp->tRect2.nY && nY < pTemp->tRect2.nY + pTemp->tRect2.nHeight)
			return pTemp;
		if (++i >= ptRoom->dwNumNear)
			break;
	}
	return NULL;
}

void __stdcall DungeonRoomForEachNear(GAMEROOM *ptRoom, PFNROOMCALLBACK pfnRoomCallback, void *pContext)
{
	DWORD i;

#line 446
	D2ASSERT(ptRoom);
#line 448
	D2ASSERTCODE(pfnRoomCallback);
	for (i = 0; i < ptRoom->dwNumNear; i++)
	{
		if (!pfnRoomCallback(ptRoom->pptVisibleRooms[i], pContext))
			return;
	}
}

void __stdcall DungeonRoomGetScaledBounds(GAMEROOM *hRoom, GAMERECTLTRB *prc)
{
	GAMEROOM *pRoom = hRoom;
	int nScratch;
	int *pnScratch = &nScratch;

#line 462
	D2ASSERT(pRoom);
	DungeonCalcTileToScreenOffset(pRoom->tRect2.nX, pRoom->tRect2.nY, pnScratch, &prc->top);
	DungeonCalcTileToScreenOffset(pRoom->tRect2.nX, pRoom->tRect2.nHeight + pRoom->tRect2.nY, &prc->left, pnScratch);
	DungeonCalcTileToScreenOffset(pRoom->tRect2.nX + pRoom->tRect2.nWidth, pRoom->tRect2.nY, &prc->right, pnScratch);
	DungeonCalcTileToScreenOffset(pRoom->tRect2.nX + pRoom->tRect2.nWidth, pRoom->tRect2.nY + pRoom->tRect2.nHeight, pnScratch, &prc->bottom);
#line 472
	D2ASSERT(prc->top <= prc->bottom);
#line 473
	D2ASSERT(prc->left <= prc->right);
}

void __stdcall DungeonRoomGetRectLTRB(GAMEROOM *pRoom, GAMERECTLTRB *prc)
{
#line 481
	D2ASSERT(pRoom);
	prc->top = pRoom->tRect.nY;
	prc->bottom = pRoom->tRect.nY + pRoom->tRect.nHeight;
	prc->left = pRoom->tRect.nX;
	prc->right = pRoom->tRect.nX + pRoom->tRect.nWidth;
#line 489
	D2ASSERT(prc->top <= prc->bottom);
#line 490
	D2ASSERT(prc->left <= prc->right);
}

void __stdcall DungeonRoomGetLight(PTGAMEROOM ptRoom, BYTE *pbIntensity, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue)
{
	DrlgRoomGetLight(ptRoom->ptDrlgRoom, pbIntensity, pbRed, pbGreen, pbBlue);
}

__inline GAMEROOM * __stdcall DungeonFindRoomGame(GAMEROOM *hRoomDest, int nX, int nY)
{
	DWORD i;
	DWORD dwNumNear;
	GAMEROOM **pptVisibleRooms;

	if (!hRoomDest)
		return NULL;
	if (nX >= hRoomDest->tRect.nX && nX < hRoomDest->tRect.nX + hRoomDest->tRect.nWidth && nY >= hRoomDest->tRect.nY && nY < hRoomDest->tRect.nY + hRoomDest->tRect.nHeight)
		return hRoomDest;
	dwNumNear = hRoomDest->dwNumNear;
	pptVisibleRooms = hRoomDest->pptVisibleRooms;
	for (i = 0; i < dwNumNear; i++)
	{
		GAMEROOM *ptNear = pptVisibleRooms[i];

		if (!ptNear)
			continue;
		if (nX >= ptNear->tRect.nX && nX < ptNear->tRect.nX + ptNear->tRect.nWidth && nY >= ptNear->tRect.nY && nY < ptNear->tRect.nY + ptNear->tRect.nHeight)
			return pptVisibleRooms[i];
	}
	return NULL;
}

GAMEROOM * __stdcall DungeonActFindRoomByPoint(PTACT hAct, int nX, int nY)
{
	GAMEROOM *ptRoom;

	if (!hAct)
		return NULL;
	for (ptRoom = hAct->ptFirstRoom; ptRoom; ptRoom = ptRoom->ptActNext)
	{
		if (ptRoom && nX >= ptRoom->tRect.nX && nX < ptRoom->tRect.nX + ptRoom->tRect.nWidth && nY >= ptRoom->tRect.nY && nY < ptRoom->tRect.nY + ptRoom->tRect.nHeight)
			return ptRoom;
	}
	return NULL;
}

BOOL __fastcall DungeonCoordsContain(PTCOLCOORDS ptCoords, int nX, int nY)
{
#line 528
	D2ASSERT(ptCoords);
	if (nX >= ptCoords->nMinX && nX < ptCoords->nMinX + ptCoords->nSizeGameX && nY >= ptCoords->nMinY && nY < ptCoords->nMinY + ptCoords->nSizeGameY)
		return TRUE;
	return FALSE;
}

GAMEROOM *__stdcall DungeonGetWarpRoom(PTACT ptAct, int nLevelId, DWORD dwArg, int *pnX, int *pnY)
{
#line 543
	D2ASSERT(ptAct);
	return DrlgWarpGetRoom(ptAct->ptDrlgAct, nLevelId, dwArg, pnX, pnY);
}

GAMEROOM *__stdcall DungeonGetActStartRoom(PTACT ptAct, int nLevelId, DWORD dwArg, int *pnX, int *pnY, DWORD dwArg6)
{
	GAMEROOM *ptRoom;
	int nX;
	int nY;
	COLPOINT tSpot;

#line 554
	D2ASSERT(ptAct);
	nX = 0;
	nY = 0;
	ptRoom = DrlgWarpGetRoom(ptAct->ptDrlgAct, nLevelId, dwArg, &nX, &nY);
	if (ptRoom) {
		EnvTileToSubtile(&nX, &nY);
		tSpot.nX = nX + 3;
		tSpot.nY = nY + 3;
#line 566
		D2ASSERTMSG((DWORD)CollisnFindSpawnPointNear(ptRoom, &tSpot, dwArg6, 7177, 0), "Unable to find spawn location for act start");
		*pnX = tSpot.nX;
		*pnY = tSpot.nY;
		return DungeonFindRoomGame(ptRoom, *pnX, tSpot.nY); }
	return NULL;
}

HUNIT __stdcall DungeonRoomGetUnitList(PTGAMEROOM ptRoom)
{
#line 583
	D2ASSERT(ptRoom);
	UnitRoomSortByTileY(ptRoom);
	return ptRoom->ptUnitFirst;
}

void __stdcall DungeonRoomIncPlayerUnits(PTGAMEROOM ptRoom)
{
	if (ptRoom == NULL)
		return;
	ptRoom->nPlayerUnits++;
}

DWORD __stdcall DungeonRoomGetPlayerUnits(PTGAMEROOM ptRoom)
{
	if (ptRoom == NULL)
		return 0;
	return ptRoom->nPlayerUnits;
}

void __stdcall DungeonRoomDecPlayerUnits(PTGAMEROOM ptRoom)
{
	if (ptRoom == NULL)
		return;
#line 634
	D2ASSERT(ptRoom->nPlayerUnits > 0);
	ptRoom->nPlayerUnits--;
}

PTUNIT * __fastcall DungeonRoomGetUnitListHead(PTGAMEROOM ptRoom)
{
#line 644
	D2ASSERT(ptRoom);
	return &ptRoom->ptUnitFirst;
}

PTUNIT * __fastcall DungeonRoomGetChangedListHead(PTGAMEROOM ptRoom, DWORD fMarkDirty)
{
#line 683
	D2ASSERT(ptRoom);
	if (fMarkDirty)
		ptRoom->ptAct->fUnitsChanged = 1;
	return &ptRoom->ptUnitChanged;
}

PTPRESETUNIT __stdcall DungeonRoomGetPresetUnits(PTGAMEROOM ptRoom)
{
#line 697
	D2ASSERT(ptRoom);
	return DrlgRoomGetPresetUnits(ptRoom->ptDrlgRoom);
}

struct COL * __fastcall DungeonRoomGetCollision(GAMEROOM *ptRoom)
{
#line 707
	D2ASSERT(ptRoom);
	return ptRoom->ptCol;
}

void __fastcall DungeonRoomSetCollision(GAMEROOM *ptRoom, struct COL *ptCol)
{
#line 716
	D2ASSERT(ptRoom);
	ptRoom->ptCol = ptCol;
}

void __stdcall DungeonActFindRoomA(PTACT ptAct, DWORD dwLevelId, DWORD dwX, DWORD dwY, PTGAMEROOM ptRoom)
{
#line 725
	D2ASSERT(ptAct);
	DrlgRoomEnterClient(ptAct->ptDrlgAct, dwLevelId, dwX, dwY, ptRoom ? ptRoom->ptDrlgRoom : NULL);
}

void __stdcall DungeonActFindRoomB(PTACT ptAct, DWORD dwLevelId, DWORD dwX, DWORD dwY, PTGAMEROOM ptRoom)
{
#line 743
	D2ASSERT(ptAct);
	DrlgRoomLeaveClient(ptAct->ptDrlgAct, dwLevelId, dwX, dwY, ptRoom ? ptRoom->ptDrlgRoom : NULL);
}

void __stdcall DungeonRoomSwitch(PTGAMEROOM ptFrom, PTGAMEROOM ptTo)
{
	ROOM *ptA = NULL;
	ROOM *ptB = NULL;

	if (ptFrom)
		ptA = ptFrom->ptDrlgRoom;
	if (ptTo)
		ptB = ptTo->ptDrlgRoom;
	DrlgRoomSwitch(ptA, ptB);
}

PTGAMEROOM __stdcall DungeonActGetLevelRoom(PTACT ptAct, DWORD dwX, DWORD dwY)
{
#line 785
	D2ASSERT(ptAct);
	return DrlgLevelGetRoom(ptAct->ptDrlgAct, dwX, dwY);
}

GAMEROOM * __stdcall DungeonActGetFirstRoom(PTACT ptAct)
{
#line 796
	D2ASSERT(ptAct);
	return ptAct->ptFirstRoom;
}

DWORD __stdcall DungeonRoomGetLevelId(PTGAMEROOM ptRoom)
{
	if (!ptRoom)
		return 0;
	return DrlgRoomGetLevelId(ptRoom->ptDrlgRoom);
}

int __stdcall DungeonRoomGetVisLevel(PTGAMEROOM ptRoom, int nIndex)
{
	if (!ptRoom)
		return 0;
	return DrlgRoomGetVisLevel(ptRoom->ptDrlgRoom, nIndex);
}

DWORD __stdcall DungeonRoomGetLevelIdChecked(PTGAMEROOM ptRoom)
{
	if (!ptRoom)
		return 0;
	return DrlgRoomGetLevelIdChecked(ptRoom->ptDrlgRoom);
}

BOOL __stdcall DungeonRoomHasExitFlags(PTGAMEROOM ptRoom)
{
#line 865
	D2ASSERT(ptRoom);
	return DrlgRoomHasExitFlags(ptRoom->ptDrlgRoom);
}

const char *__stdcall DungeonRoomGetFileName(PTGAMEROOM ptRoom)
{
	if (!ptRoom)
		return NULL;
	return DrlgRoomGetFileName(ptRoom->ptDrlgRoom);
}

void __stdcall DungeonRoomAddNode(PTGAMEROOM ptRoom, DWORD dwType, DWORD dwUnitId)
{
	PTDUNGEONROOMNODE ptNode;

	if (ptRoom)
	{
#line 898
		ptNode = (PTDUNGEONROOMNODE)D2ALLOCPOOL(ptRoom->ptAct->pMemPool, sizeof(DUNGEONROOMNODE));
		ptNode->dwType = dwType;
		ptNode->dwUnitId = dwUnitId;
		ptNode->pNext = ptRoom->ptUnitNodes;
		ptRoom->ptUnitNodes = ptNode;
		ptRoom->ptAct->dwRoomNodesAdded = 1;
	}
}

void __stdcall DungeonRoomFreeNodes(PTGAMEROOM ptRoom)
{
	PTACT ptAct;
	PTDUNGEONROOMNODE ptNode;
	PTDUNGEONROOMNODE ptNext;
	struct D2POOLSYSTEM *pPool;

#line 910
	D2ASSERT(ptRoom);
	ptAct = ptRoom->ptAct;
	pPool = ptAct->pMemPool;
	ptNext = ptRoom->ptUnitNodes;
	if (ptNext)
	{
		do
		{
			ptNode = ptNext;
			ptNext = ptNode->pNext;
#line 922
			D2FREEPOOL(pPool, ptNode);
		} while (ptNext);
		ptRoom->ptUnitNodes = ptNext;
	}
}

PTDUNGEONROOMNODE __stdcall DungeonRoomGetNodes(PTGAMEROOM ptRoom)
{
#line 932
	D2ASSERT(ptRoom);
	return ptRoom->ptUnitNodes;
}

GAMEROOM *__stdcall DungeonActGetFirstActiveRoom(PTACT ptAct)
{
#line 963
	D2ASSERT(ptAct);
	return DrlgActGetFirstActiveRoom(ptAct->ptDrlgAct);
}

GAMEROOM *__stdcall DungeonActGetNextActiveRoom(PTACT ptAct, PTGAMEROOM ptRoom)
{
#line 972
	D2ASSERT(ptAct);
#line 975
	D2ASSERT(ptRoom);
	return DrlgActGetNextActiveRoom(ptAct->ptDrlgAct, ptRoom->ptDrlgRoom);
}

BOOL __stdcall DungeonRoomCanRelease(PTACT ptAct, PTGAMEROOM ptRoom)
{
#line 987
	D2ASSERT(ptAct);
#line 988
	D2ASSERTMSG(!ptAct->dwIsClientAct, "Only servers should use DungeonTestRoomCanUnTile.");
#line 989
	D2ASSERT(ptRoom);
	return DrlgRoomCanRelease(ptRoom->ptDrlgRoom);
}

BOOL __stdcall DungeonRoomIsIdle(PTGAMEROOM ptRoom)
{
	return DrlgRoomGetState(ptRoom->ptDrlgRoom) >= 3;
}

BOOL __stdcall DungeonRoomNearAllFlagged(PTGAMEROOM ptRoom)
{
	DWORD i;

#line 1005
	D2ASSERT(ptRoom);
	if (ptRoom->dwNumNear != (DWORD)DrlgRoomGetNearCount(ptRoom->ptDrlgRoom))
		return FALSE;
	for (i = 0; i < ptRoom->dwNumNear; i++)
	{
		if (!(ptRoom->pptVisibleRooms[i]->dwFlags & 1))
			return FALSE;
	}
	return TRUE;
}

DWORD __stdcall DungeonRoomTestPopulated(PTGAMEROOM ptRoom)
{
#line 1069
	D2ASSERT(ptRoom);
	return ptRoom->dwFlags & 2;
}

void __stdcall DungeonRoomSetPopulated(PTGAMEROOM ptRoom, BOOL fSet)
{
#line 1078
	D2ASSERT(ptRoom);
	if (fSet)
		ptRoom->dwFlags |= 2;
	else
		ptRoom->dwFlags &= ~2;
}

static inline void DungeonRoomValidateClients(PTGAMEROOM ptRoom)
{
	DWORD i;

	for (i = 0; i < ptRoom->nNumClients; i++)
	{
#line 1105
		D2ASSERT(ptRoom->phClients[i]);
	}
}

static void __fastcall DungeonRoomSortClients(PTGAMEROOM ptRoom)
{
	int i;
	int nPass;

	DungeonRoomValidateClients(ptRoom);
	nPass = ptRoom->nNumClients - 1;
	if (nPass > 0)
	{
		for (;;)
		{
			BOOL fSwapped = FALSE;

			for (i = 0; i < nPass; i++)
			{
				if (ptRoom->phClients[i] > ptRoom->phClients[i + 1])
				{
					GAMEROOM *ptTemp = ptRoom->phClients[i];

					ptRoom->phClients[i] = ptRoom->phClients[i + 1];
					ptRoom->phClients[i + 1] = ptTemp;
					fSwapped = TRUE;
				}
			}
			if (!fSwapped)
				return;
			nPass--;
			if (nPass <= 0)
				break;
		}
	}
	DungeonRoomValidateClients(ptRoom);
}

void __stdcall DungeonRoomAddClient(PTGAMEROOM ptRoom, GAMEROOM *hClient)
{
#line 1137
	D2ASSERT(ptRoom);
#line 1138
	D2ASSERT(hClient);
	DungeonRoomValidateClients(ptRoom);
#line 1141
	D2ASSERT(ptRoom->nNumClients <= ptRoom->nMaxClients);
	if (ptRoom->nNumClients == ptRoom->nMaxClients)
	{
		DWORD nNewMax = ptRoom->nMaxClients + 4;

		ptRoom->nMaxClients = nNewMax;
#line 1144
		ptRoom->phClients = (GAMEROOM **)D2REALLOCPOOL(ptRoom->ptAct->pMemPool, ptRoom->phClients,
			nNewMax * sizeof(GAMEROOM *));
	}
	ptRoom->phClients[ptRoom->nNumClients] = hClient;
	ptRoom->nNumClients++;
	DungeonRoomSortClients(ptRoom);
}

void __stdcall DungeonRoomRemoveClient(PTGAMEROOM ptRoom, GAMEROOM *hClient)
{
	DWORD i;

#line 1157
	D2ASSERT(ptRoom);
#line 1158
	D2ASSERT(hClient);
	DungeonRoomValidateClients(ptRoom);
	for (i = 0; i < ptRoom->nNumClients; i++)
	{
		if (ptRoom->phClients[i] == hClient)
			break;
	}
#line 1166
	D2ASSERT(i < ptRoom->nNumClients);
	ptRoom->phClients[i] = ptRoom->phClients[ptRoom->nNumClients - 1];
	ptRoom->nNumClients--;
	DungeonRoomSortClients(ptRoom);
}

DWORD __stdcall DungeonRoomTickEmptyCounter(PTGAMEROOM ptRoom)
{
#line 1196
	D2ASSERT(ptRoom);
	if (ptRoom->nNumClients != 0)
		ptRoom->dwEmptyCount = 0;
	else
		ptRoom->dwEmptyCount++;
	return ptRoom->dwEmptyCount;
}

BOOL __fastcall DungeonRoomHasOtherClients(PTGAMEROOM ptRoom, PTGAMEROOM ptOther)
{
	int i;
	int j;

	for (i = 0; i < (int)ptOther->nNumClients; i++)
	{
		for (j = 0; j < (int)ptRoom->nNumClients; j++)
		{
			if (ptRoom->phClients[j] == ptOther->phClients[i])
				break;
		}
		if (j >= (int)ptRoom->nNumClients)
			return TRUE;
	}
	return FALSE;
}

void __fastcall DungeonRoomFree(struct D2POOLSYSTEM *pPool, GAMEROOM *ptRoom)
{
	UNIT *ptUnit;
	DWORD dwFlags;

	for (ptUnit = ptRoom->ptUnitFirst; ptUnit; ptUnit = ptRoom->ptUnitFirst)
	{
		dwFlags = ptUnit->dwFlags0;
		if (!UnitReadKeep(ptUnit))
			ptUnit->dwFlags |= 32;
		ptUnit->dwFlags0 = dwFlags | 8388608;
		UnitRoomLeave(ptUnit);
	}
	CollisnFree(pPool, ptRoom);
	DungeonRoomFreeNodes(ptRoom);
	if (ptRoom->phClients)
	{
#line 1248
		D2FREEPOOL(ptRoom->ptAct->pMemPool, ptRoom->phClients);
	}
#line 1250
	D2FREEPOOL(pPool, ptRoom->pptVisibleRooms);
#line 1251
	D2FREEPOOL(pPool, ptRoom);
}

void __fastcall DungeonRoomClearTiles(PTGAMEROOM ptRoom)
{
#line 1258
	D2ASSERT(ptRoom);
	ptRoom->ptTiles = NULL;
}

void __stdcall DungeonActRemoveRoom(PTACT ptAct, PTGAMEROOM ptRoom)
{
	GAMEROOM *ptRoomCurr;
	GAMEROOM *ptRoomPrev;
	GAMEROOM *ptNear;
	int i;
	int j;

#line 1269
	D2ASSERT(ptRoom);
	ptRoomPrev = NULL;
	for (ptRoomCurr = ptAct->ptFirstRoom; ptRoomCurr; ptRoomCurr = ptRoomCurr->ptActNext)
	{
		if (ptRoomCurr == ptRoom)
			break;
		ptRoomPrev = ptRoomCurr;
	}
#line 1280
	D2ASSERT(ptRoomCurr);
	if (ptRoomPrev)
		ptRoomPrev->ptActNext = ptRoomCurr->ptActNext;
	else
		ptAct->ptFirstRoom = ptRoomCurr->ptActNext;
	for (i = 0; i < (int)ptRoom->dwNumNear; i++)
	{
		ptNear = ptRoom->pptVisibleRooms[i];
		if (ptNear == ptRoom)
			continue;
		for (j = 0; j < (int)ptNear->dwNumNear; j++)
		{
			if (ptNear->pptVisibleRooms[j] == ptRoom)
			{
				ptNear->pptVisibleRooms[j] = ptNear->pptVisibleRooms[ptNear->dwNumNear - 1];
				ptNear->dwNumNear--;
				break;
			}
		}
	}
	DrlgRoomReleaseGameRoom(ptRoom->ptDrlgRoom, ptAct->dwIsClientAct, ptRoom->dwFlags);
	DungeonRoomFree(ptAct->pMemPool, ptRoom);
}

void __stdcall DungeonRoomChangeLevel(PTGAMEROOM ptFrom, PTGAMEROOM ptTo)
{
	ROOM *ptDrlgFrom = ptFrom ? ptFrom->ptDrlgRoom : NULL;
	ROOM *ptDrlgTo = ptTo ? ptTo->ptDrlgRoom : NULL;

	DrlgRoomChangeLevel(ptDrlgFrom, ptDrlgTo);
}

void __stdcall DungeonActFreeIdleLevels(PTACT ptAct)
{
	DrlgActFreeIdleLevels(ptAct->ptDrlgAct);
}

DWORD __stdcall DungeonRoomGetKindFlag(PTGAMEROOM ptRoom)
{
	if (!ptRoom)
		return 0;
	return DrlgRoomGetKindFlag(ptRoom->ptDrlgRoom);
}

PTENV __fastcall DungeonActGetEnv(PTACT ptAct)
{
#line 1349
	D2ASSERT(ptAct);
	return ptAct->ptEnv;
}

struct DRLGACTCTX * __stdcall DungeonActGetDrlgAct(PTACT ptAct)
{
#line 1358
	D2ASSERT(ptAct);
	return ptAct->ptDrlgAct;
}

DWORD __stdcall DungeonActGetMapSeed(PTACT ptAct)
{
	if (ptAct == NULL)
		return 0;
	return ptAct->dwMapSeed;
}

struct ROOM * __fastcall DungeonRoomGetDrlgRoom(PTGAMEROOM ptRoom)
{
	return ptRoom->ptDrlgRoom;
}

BOOL __stdcall DungeonLevelIsTown(int nLevelId)
{
	return DrlgLevelIsTown(nLevelId);
}

BOOL __stdcall DungeonRoomIsTown(PTGAMEROOM ptRoom)
{
	if (ptRoom == NULL)
		return FALSE;
	return DrlgLevelIsTown(DrlgRoomGetLevelId(ptRoom->ptDrlgRoom));
}

BOOL __stdcall DungeonRoomIsNone(PTGAMEROOM ptRoom)
{
	int nLevelId;

	nLevelId = !ptRoom ? LEVEL_ID_NONE : DrlgRoomGetLevelId(ptRoom->ptDrlgRoom);
	return DrlgLevelIsNone(nLevelId);
}

DWORD __stdcall DungeonRoomTestSkipsChangedList(PTGAMEROOM ptRoom)
{
	return ptRoom->dwFlags & 4;
}

static const DWORD sgcadwActTownLevelId[NUM_ACTS] =
{
	1, 40, 75, 103, 109,
};

DWORD __stdcall DungeonActGetTownLevelId(BYTE bAct)
{
#line 1432
	D2ASSERT(bAct < NUM_ACTS);
	return sgcadwActTownLevelId[bAct];
}

DWORD __stdcall DungeonRoomGetOutdoorFlag(PTGAMEROOM ptRoom)
{
#line 1443
	D2ASSERT(ptRoom);
	return DrlgRoomGetOutdoorFlag(ptRoom->ptDrlgRoom);
}

int __stdcall DungeonActCountLevelRooms(PTACT ptAct, int nLevelId)
{
	return DrlgActCountLevelRooms(ptAct->ptDrlgAct, nLevelId);
}

int *__stdcall DungeonRoomGetLevelWarpX(PTGAMEROOM ptRoom)
{
#line 1463
	D2ASSERT(ptRoom);
	return DrlgRoomGetLevelWarpX(ptRoom->ptDrlgRoom);
}

void __stdcall DungeonRoomShowWarpTiles(PTGAMEROOM ptRoom, int nExit)
{
#line 1474
	D2ASSERT(ptRoom);
	DrlgRoomShowWarpTiles(ptRoom->ptDrlgRoom, nExit);
}

void __stdcall DungeonRoomHideWarpTiles(PTGAMEROOM ptRoom, int nExit)
{
#line 1485
	D2ASSERT(ptRoom);
	DrlgRoomHideWarpTiles(ptRoom->ptDrlgRoom, nExit);
}

void __stdcall DungeonRoomUpdateDoors(PTGAMEROOM ptRoom, int nX, int nY, BOOL fReopen)
{
#line 1496
	D2ASSERT(ptRoom);
	PresetRoomUpdateDoors(ptRoom->ptDrlgRoom, nX, nY, fReopen);
}

void __stdcall DungeonRoomGetPoints(PTGAMEROOM ptRoom, struct GAMECOORD **pptPoints, int *pnCount)
{
	PresetRoomGetPoints(ptRoom->ptDrlgRoom, pptPoints, pnCount);
}

int __stdcall DungeonGetLogicValue(PTGAMEROOM ptRoom, int nX, int nY)
{
	GAMEROOM *ptFound;

	ptFound = DungeonFindRoomGame(ptRoom, nX, nY);
	return !ptFound ? 0 : DrlgRoomGetLogicValue(ptFound->ptDrlgRoom, nX, nY);
}

PTDRLGLOGICNODE __stdcall DungeonRoomGetLogicNode(PTGAMEROOM ptRoom, int nX, int nY)
{
	return DrlgRoomGetLogicNode(ptRoom->ptDrlgRoom, nX, nY);
}

PTDRLGLOGICNODE __stdcall DungeonRoomGetLogicList(PTGAMEROOM ptRoom)
{
	return DrlgRoomGetLogicList(ptRoom->ptDrlgRoom);
}

void __stdcall DungeonGetPortalLevels(struct D2POOLSYSTEM *pPool, DWORD dwMask, int **ppnLevels, int *pnCount)
{
	int anLevels[32];
	int *pnPortals;
	int *pnOut;
	int nMax;
	int nCount;
	DWORD dwBit;
	int i;

	dwBit = 1;
	nCount = 0;
	pnPortals = LvlTblsGetPortalLevels(&nMax);
#line 1544
	D2ASSERT(nMax <= 32);
	for (i = 0; i < nMax; i++)
	{
		if (dwMask & dwBit)
			anLevels[nCount++] = pnPortals[i];
		dwBit <<= 1;
	}
	if (nCount)
	{
#line 1554
		pnOut = (int *)D2ALLOCPOOL(pPool, nCount * sizeof(int));
		*ppnLevels = pnOut;
		memcpy(pnOut, anLevels, nCount * sizeof(int));
	}
	else
		*ppnLevels = NULL;
	*pnCount = nCount;
}

DWORD __stdcall DungeonGetPortalLevelBit(int nLevelId)
{
	int *pnPortals;
	int nMax;
	int i;

	pnPortals = LvlTblsGetPortalLevels(&nMax);
	for (i = 0; i < nMax; pnPortals++, i++)
	{
		if (nLevelId == *pnPortals)
			return 1 << i;
	}
	return 0;
}

DWORD __stdcall DungeonActGetInitialLevelId(PTACT ptAct)
{
#line 1586
	D2ASSERT(ptAct);
	return ptAct->dwInitLevelId;
}

int __stdcall DungeonActGetDrawnLevel(PTACT ptAct)
{
	if (ptAct)
		return DrlgActGetDrawnLevel(ptAct->ptDrlgAct);
	return 0;
}

void __stdcall DungeonRoomSetHold(PTGAMEROOM ptRoom, BOOL fClear)
{
	if (ptRoom)
		DrlgRoomSetHold(ptRoom->ptDrlgRoom, fClear);
}

void __stdcall DungeonRoomAnimateNear(PTGAMEROOM ptRoom)
{
	if (ptRoom)
		DrlgRoomAnimateNear(ptRoom->ptDrlgRoom);
}

void __stdcall DungeonActSyncAnimFrames(PTACT ptAct, PTGAMEROOM ptFrom, PTGAMEROOM ptTo)
{
	GAMEROOM *ptRoom;
	ROOM *ptDrlgFrom;
	ROOM *ptDrlgTo;

	ptDrlgFrom = NULL;
	ptDrlgTo = NULL;
	if (ptFrom)
	{
		for (ptRoom = ptAct->ptFirstRoom; ptRoom; ptRoom = ptRoom->ptActNext)
		{
			if (ptRoom == ptFrom)
			{
				ptDrlgFrom = ptFrom->ptDrlgRoom;
				break;
			}
		}
	}
	if (ptTo)
		ptDrlgTo = ptTo->ptDrlgRoom;
	DrlgRoomSyncAnimFrames(ptDrlgFrom, ptDrlgTo);
}

void __stdcall DungeonActSetRoomMadeCallback(PTACT ptAct, DWORD dwValue)
{
#line 1661
	D2WARN(ptAct);
	ptAct->dwRoomMadeCallback = dwValue;
}

void __stdcall DungeonRoomRingBufferPush(PTGAMEROOM hRoom, DWORD dwValue)
{
	if (hRoom)
	{
		hRoom->adwRing[hRoom->bRingIndex] = dwValue;
		hRoom->bRingIndex = (hRoom->bRingIndex + 1) & 3;
	}
}
