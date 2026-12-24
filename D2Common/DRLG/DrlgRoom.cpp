#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DRLG\\DrlgRoom.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "Drlg.h"
#include "DrlgSeed.h"

static void __fastcall sLinkExitRooms(struct D2POOLSYSTEM *pPool, ROOM *ptRoom1, BYTE bExit1);
static void __fastcall sSortRooms(ROOM **pptRooms, int nCount);
static BOOL __fastcall sLevelLinkIsBefore(DRLGLEVELLINK *ptOld, DRLGLEVELLINK *ptNew);

ROOM *__fastcall DrlgRoomNew(DRLGLEVEL *ptLevel, int nKind)
{
	ROOM *ptRoom;

#line 32
	ptRoom = (ROOM *)D2ALLOCPOOL(ptLevel->ptDrlg->pMemPool, sizeof(ROOM));
	memset(ptRoom, 0, sizeof(ROOM));
	ptRoom->ptDrlgLevel = ptLevel;
	ptRoom->dwKind = nKind;
	ptRoom->bRing = 4;
	SeedSet(&ptRoom->tSeed, SeedNext(&ptLevel->tSeed));
	ptRoom->dwInitSeed = SeedNext(&ptRoom->tSeed);
	if ((BYTE)ptLevel->dwFlags & 16)
		ptRoom->dwFlags |= 262144;
	switch (nKind)
	{
	case 1:
		OutRoomNewInfo(ptRoom);
		break;
	case 2:
		PresetRoomNewInfo(ptRoom);
		break;
	}
	return ptRoom;
}

void __fastcall DrlgRoomReleaseGameRoom(ROOM *ptRoom, BOOL fClient, DWORD dwFlags)
{
	ptRoom->ptGameRoom = NULL;
	ptRoom->dwGameRoomFlags = dwFlags & 1;
	if (ptRoom->dwFlags & 1048576)
		RoomTileUnload(ptRoom, fClient == FALSE);
}

void __fastcall DrlgRoomFreeWarps(struct D2POOLSYSTEM *pPool, ROOM *ptRoom)
{
	PTDRLGROOMWARP ptWarp;
	PTDRLGROOMWARP ptNext;

	ptNext = ptRoom->ptWarps;
	while (ptNext)
	{
		ptWarp = ptNext;
		ptNext = ptWarp->ptNext;
#line 88
		D2FREEPOOL(pPool, ptWarp);
	}
	ptRoom->ptWarps = NULL;
}

void __fastcall DrlgRoomFree(ROOM *ptRoom)
{
	struct D2POOLSYSTEM *pPool;
	PTPRESETUNIT ptUnit;
	PTPRESETUNIT ptNextUnit;
	PTDRLGROOMLINK ptLink;
	PTDRLGROOMLINK ptNextLink;
	DRLGLEVEL *ptLevel;
	ROOM *ptPrev;

	pPool = ptRoom->ptDrlgLevel->ptDrlg->pMemPool;
	DrlgRoomFreeWarps(pPool, ptRoom);
	if (ptRoom->pptVisibleRooms)
	{
#line 105
		D2FREEPOOL(pPool, ptRoom->pptVisibleRooms);
		ptRoom->nNumNear = 0;
		ptRoom->pptVisibleRooms = NULL;
	}
	switch (ptRoom->dwKind)
	{
	case 1:
		OutRoomFreeInfo(ptRoom);
		break;
	case 2:
		PresetRoomFreeInfo(ptRoom);
		break;
	}
	ptNextUnit = ptRoom->ptPresetUnits;
	while (ptNextUnit)
	{
		ptUnit = ptNextUnit;
		ptNextUnit = ptUnit->ptNext;
		PresetUnitFree(pPool, ptUnit);
	}
	ptNextLink = ptRoom->ptLinks;
	while (ptNextLink)
	{
		ptLink = ptNextLink;
		ptNextLink = ptLink->ptNext;
		if (ptLink->nKind == 1)
			DrlgRoomUnlink(pPool, ptRoom, ptLink->ptOtherRoom);
	}
	DrlgRoomFreeLinks(pPool, ptRoom->ptLinks);
	ptLevel = ptRoom->ptDrlgLevel;
	ptPrev = ptLevel->ptRoomFirst;
	if (ptPrev == ptRoom)
	{
		ptLevel->ptRoomFirst = ptRoom->ptLevelNext;
		ptLevel->nNumRooms--;
	}
	else
	{
		for (; ptPrev->ptLevelNext; ptPrev = ptPrev->ptLevelNext)
		{
			if (ptPrev->ptLevelNext == ptRoom)
			{
				ptPrev->ptLevelNext = ptRoom->ptLevelNext;
				ptLevel->nNumRooms--;
				break;
			}
		}
	}
	RoomTileFree(ptRoom);
	DrlgLogicFree(ptRoom);
#line 174
	D2FREEPOOL(pPool, ptRoom);
}

void __fastcall DrlgRoomFreeLinks(struct D2POOLSYSTEM *pPool, PTDRLGROOMLINK ptLink)
{
	PTDRLGROOMLINK ptNext;

	ptNext = ptLink;
	if (!ptNext)
		return;
	do
	{
		ptLink = ptNext;
		ptNext = ptLink->ptNext;
#line 189
		D2FREEPOOL(pPool, ptLink);
	} while (ptNext);
}

void __fastcall DrlgRoomAddLink(ROOM *ptRoom, ROOM *ptOther, int nDirection)
{
	PTDRLGROOMLINK ptLink;

	for (ptLink = ptRoom->ptLinks; ptLink; ptLink = ptLink->ptNext)
	{
		if (ptLink->ptOtherRoom == ptOther)
			return;
	}
#line 212
	ptLink = (PTDRLGROOMLINK)D2ALLOCPOOL(ptRoom->ptDrlgLevel->ptDrlg->pMemPool, sizeof(DRLGROOMLINK));
	memset(ptLink, 0, sizeof(DRLGROOMLINK));
	ptLink->ptNext = ptRoom->ptLinks;
	ptRoom->ptLinks = ptLink;
	ptLink->nDirection = nDirection;
	ptLink->nKind = 1;
	ptLink->ptOtherRoom = ptOther;
	ptLink->ptCoords = &ptOther->tCoords;
}

void __fastcall DrlgRoomLinkRooms(ROOM *ptRoomA, ROOM *ptRoomB, int nDirection)
{
	int nBack;

	nBack = (nDirection - 2) & 3;
	DrlgRoomAddLink(ptRoomA, ptRoomB, nDirection);
	DrlgRoomAddLink(ptRoomB, ptRoomA, nBack);
}

void __fastcall DrlgRoomRemoveLink(struct D2POOLSYSTEM *pPool, ROOM *ptRoom, ROOM *ptOther)
{
	PTDRLGROOMLINK ptPrev;
	PTDRLGROOMLINK ptLink;

	ptPrev = ptRoom->ptLinks;
	ptLink = ptPrev->ptNext;
	if (ptPrev->nKind == 1 && ptPrev->ptOtherRoom == ptOther)
	{
		ptRoom->ptLinks = ptLink;
		ptLink = ptPrev;
	}
	else
	{
		for (; ptLink; ptLink = ptLink->ptNext)
		{
			if (ptLink->nKind == 1 && ptLink->ptOtherRoom == ptOther)
				break;
			ptPrev = ptLink;
		}
		if (!ptLink)
			return;
		ptPrev->ptNext = ptLink->ptNext;
	}
#line 277
	D2FREEPOOL(pPool, ptLink);
}

void __fastcall DrlgRoomUnlink(struct D2POOLSYSTEM *pPool, ROOM *ptRoomA, ROOM *ptRoomB)
{
	DrlgRoomRemoveLink(pPool, ptRoomA, ptRoomB);
	DrlgRoomRemoveLink(pPool, ptRoomB, ptRoomA);
}

void __fastcall DrlgLevelLinkNew(DRLGLEVELLINK **pptList, DRLGLEVEL *ptLevel, int nDirection, int nArg)
{
	DRLGLEVELLINK *ptLink;
	DRLGLEVELLINK *ptPrev;
	DRLGLEVELLINK *ptNext;

#line 351
	ptLink = (DRLGLEVELLINK *)D2ALLOCPOOL(ptLevel->ptDrlg->pMemPool, sizeof(DRLGLEVELLINK));
	memset(ptLink, 0, sizeof(DRLGLEVELLINK));
	ptLink->ptDrlgLevel = ptLevel;
	ptLink->nDirection = nDirection;
	ptLink->nPresetNeighbour = nArg;
	ptLink->field_0c = 0;
	ptLink->ptCoords = &ptLevel->tCoords;
	if (!*pptList)
	{
		*pptList = ptLink;
		return;
	}
	ptNext = (*pptList)->ptNext;
	ptPrev = *pptList;
	if (!ptNext)
	{
		if (sLevelLinkIsBefore(ptPrev, ptLink))
		{
			ptLink->ptNext = *pptList;
			*pptList = ptLink;
			return;
		}
	}
	else
	{
		for (; ptNext; ptNext = ptNext->ptNext)
		{
			if (sLevelLinkIsBefore(ptNext, ptLink))
				break;
			ptPrev = ptNext;
		}
	}
	ptLink->ptNext = ptNext;
	ptPrev->ptNext = ptLink;
}

static BOOL __fastcall sLevelLinkIsBefore(DRLGLEVELLINK *ptOld, DRLGLEVELLINK *ptNew)
{
	if (ptOld->nDirection > ptNew->nDirection)
		return TRUE;
	if (ptOld->nDirection != ptNew->nDirection)
		return FALSE;
	switch (ptNew->nDirection)
	{
	case 0:
		if (ptOld->ptCoords->nTileY > ptNew->ptCoords->nTileY)
			return TRUE;
		break;
	case 1:
		if (ptOld->ptCoords->nTileX < ptNew->ptCoords->nTileX)
			return TRUE;
		break;
	case 2:
		if (ptOld->ptCoords->nTileY < ptNew->ptCoords->nTileY)
			return TRUE;
		break;
	case 3:
		if (ptOld->ptCoords->nTileX > ptNew->ptCoords->nTileX)
			return TRUE;
		break;
	}
	return FALSE;
}

void __fastcall DrlgRoomNothing(void)
{
}

BOOL __fastcall DrlgRectTestApartAndGaps(DRLGCOORDS *ptA, DRLGCOORDS *ptB, int nThreshold, int *pnGapX, int *pnGapY)
{
	if (ptA->nTileX < ptB->nTileX)
		*pnGapX = ptB->nTileX - ptA->nSizeTileX - ptA->nTileX;
	else
		*pnGapX = ptA->nTileX - ptB->nSizeTileX - ptB->nTileX;
	if (ptA->nTileY < ptB->nTileY)
		*pnGapY = ptB->nTileY - ptA->nSizeTileY - ptA->nTileY;
	else
		*pnGapY = ptA->nTileY - ptB->nSizeTileY - ptB->nTileY;
	if (*pnGapX < nThreshold && *pnGapY < nThreshold)
		return FALSE;
	return TRUE;
}

BOOL __fastcall DrlgRectGapTest(DRLGCOORDS *ptA, DRLGCOORDS *ptB, int nThreshold)
{
	int nGapX;
	int nGapY;

	if (ptA->nTileX < ptB->nTileX)
		nGapX = ptB->nTileX - ptA->nSizeTileX - ptA->nTileX;
	else
		nGapX = ptA->nTileX - ptB->nSizeTileX - ptB->nTileX;
	if (ptA->nTileY < ptB->nTileY)
		nGapY = ptB->nTileY - ptA->nSizeTileY - ptA->nTileY;
	else
		nGapY = ptA->nTileY - ptB->nSizeTileY - ptB->nTileY;
	if (nGapX < nThreshold && nGapY < nThreshold)
		return FALSE;
	return TRUE;
}

BOOL __fastcall DrlgRectIsAdjacent(DRLGCOORDS *ptA, DRLGCOORDS *ptB, int nThreshold)
{
	int nGapX;
	int nGapY;

	nGapX = 0;
	nGapY = 0;
	if (ptA->nTileX <= ptB->nTileX)
		nGapX = ptB->nTileX - ptA->nSizeTileX - ptA->nTileX;
	if (ptA->nTileX > ptB->nTileX)
		nGapX = ptA->nTileX - ptB->nSizeTileX - ptB->nTileX;
	if (ptA->nTileY <= ptB->nTileY)
		nGapY = ptB->nTileY - ptA->nSizeTileY - ptA->nTileY;
	if (ptA->nTileY > ptB->nTileY)
		nGapY = ptA->nTileY - ptB->nSizeTileY - ptB->nTileY;
	if (!nThreshold)
	{
		if (nGapX > 0 || nGapY > 0)
			return FALSE;
		return TRUE;
	}
	if (!nGapX && nGapY <= nThreshold)
		return TRUE;
	if (!nGapY && nGapX <= nThreshold)
		return TRUE;
	return FALSE;
}

BOOL __fastcall DrlgRoomFitsInLevel(DRLGLEVEL *ptLevel, ROOM *ptRoom, ROOM *ptExclude, int nThreshold)
{
	ROOM *ptOther;

	for (ptOther = ptLevel->ptRoomFirst; ptOther; ptOther = ptOther->ptLevelNext)
	{
		if (ptOther == ptRoom || ptOther == ptExclude)
			continue;
		if (!DrlgRectGapTest(&ptRoom->tCoords, &ptOther->tCoords, nThreshold))
			return FALSE;
	}
	return TRUE;
}

void __fastcall DrlgRoomLink(DRLGLEVEL *ptLevel, ROOM *ptRoom)
{
	ptRoom->ptLevelNext = ptLevel->ptRoomFirst;
	ptLevel->ptRoomFirst = ptRoom;
	ptLevel->nNumRooms++;
}

BOOL __fastcall DrlgRectContains(DRLGCOORDS *ptCoords, int nX, int nY)
{
	if (nX < ptCoords->nTileX)
		return FALSE;
	if (nY < ptCoords->nTileY)
		return FALSE;
	if (nX >= ptCoords->nTileX + ptCoords->nSizeTileX)
		return FALSE;
	return nY < ptCoords->nTileY + ptCoords->nSizeTileY;
}

BOOL __fastcall DrlgRectContainsInclusive(DRLGCOORDS *ptRect, int nX, int nY)
{
	if (nX < ptRect->nTileX)
		return FALSE;
	if (nY < ptRect->nTileY)
		return FALSE;
	if (nX > ptRect->nTileX + ptRect->nSizeTileX)
		return FALSE;
	return nY <= ptRect->nTileY + ptRect->nSizeTileY;
}

BOOL __fastcall DrlgRectContainsSubtile(DRLGCOORDS *ptRect, int nX, int nY)
{
	int nLeft = ptRect->nTileX * 5;
	int nTop;

	if (nX < nLeft)
		return FALSE;
	if (nX >= nLeft + ptRect->nSizeTileX * 5)
		return FALSE;
	nTop = ptRect->nTileY * 5;
	if (nY < nTop)
		return FALSE;
	return nY < nTop + ptRect->nSizeTileY * 5;
}

DWORD __fastcall DrlgRoomGetKindFlag(ROOM *ptRoom)
{
	switch (ptRoom->dwKind)
	{
	case 1:
		return 1;
	case 2:
		return ptRoom->dwFlags & 524288;
	}
	return 0;
}

DWORD __fastcall DrlgRoomGetOutdoorFlag(ROOM *ptRoom)
{
	switch (ptRoom->dwKind)
	{
	case 1:
		return OutRoomGetCellFlagBit(ptRoom);
	}
	return 0;
}

DWORD __fastcall DrlgRoomGetExitFlags(ROOM *ptRoom)
{
	return ptRoom->dwFlags & 196608;
}

DWORD __fastcall DrlgRoomGetLevelId(ROOM *ptRoom)
{
	return ptRoom->ptDrlgLevel->eLevelId;
}

int __fastcall DrlgRoomGetVisLevel(ROOM *ptRoom, int nWarp)
{
	GAMEROOM *hDungeonRoomOther;
	ROOM *ptRoomOther;
	PTLVLWARPTXT ptWarpDef;
	int nOtherWarp;

	hDungeonRoomOther = DrlgRoomGetWarpDest(ptRoom, nWarp, &nOtherWarp, &ptWarpDef);
#line 604
	D2ASSERT(hDungeonRoomOther);
	ptRoomOther = DungeonRoomGetDrlgRoom(hDungeonRoomOther);
#line 606
	D2ASSERT(ptRoomOther);
#line 607
	D2ASSERT(ptRoomOther->ptDrlgLevel);
	return ptRoomOther->ptDrlgLevel->eLevelId;
}

DWORD __fastcall DrlgRoomGetLevelIdChecked(ROOM *ptRoom)
{
#line 619
	D2WARN(ptRoom);
	if (ptRoom->dwFlags & 8388608)
		return 0;
	return ptRoom->ptDrlgLevel->eLevelId;
}

BOOL __fastcall DrlgRoomHasExitFlags(ROOM *ptRoom)
{
#line 630
	D2WARN(ptRoom);
	return (ptRoom->dwFlags & 196608) != 0;
}

const char *__fastcall DrlgRoomGetFileName(ROOM *ptRoom)
{
	if (ptRoom->dwKind == 2)
		return (const char *)PresetRoomGetFile((PTPRESETROOM)ptRoom);
	return "None";
}

int __fastcall DrlgRoomGetNearCount(ROOM *ptRoom)
{
	return ptRoom->nNumNear;
}

int __fastcall DrlgRoomGetNearGameRooms(ROOM *ptRoom, GAMEROOM **pptOut)
{
	GAMEROOM *ptGameRoom;
	int nCount;
	int i;

	nCount = 0;
	for (i = 0; i < ptRoom->nNumNear; i++)
	{
		ptGameRoom = ptRoom->pptVisibleRooms[i]->ptGameRoom;
		if (ptGameRoom)
		{
			pptOut[nCount] = ptGameRoom;
			nCount++;
		}
	}
	for (i = nCount; i < ptRoom->nNumNear; i++)
		pptOut[i] = NULL;
	return nCount;
}

static void __fastcall sCollectNearRooms(struct D2POOLSYSTEM *pPool, ROOM *ptRoom)
{
	ROOM *aptNear[30];
	ROOM *ptOther;
	int i;

	ptOther = ptRoom->ptDrlgLevel->ptRoomFirst;
	ptRoom->nNumNear = 0;
	while (ptOther)
	{
		if (DrlgRectGapTest(&ptRoom->tCoords, &ptOther->tCoords, 6))
			ptOther = ptOther->ptLevelNext;
		else
		{
			aptNear[ptRoom->nNumNear] = ptOther;
			ptOther = ptOther->ptLevelNext;
			ptRoom->nNumNear++;
		}
	}
	sSortRooms(aptNear, ptRoom->nNumNear);
#line 715
	ptRoom->pptVisibleRooms = (ROOM **)D2ALLOCPOOL(pPool, ptRoom->nNumNear * sizeof(ROOM *));
	for (i = 0; i < ptRoom->nNumNear; i++)
		ptRoom->pptVisibleRooms[i] = aptNear[i];
}

static void __fastcall sFlagNearTown(ROOM *ptRoom)
{
	int i;

	if (!DrlgLevelIsTown(ptRoom->ptDrlgLevel->eLevelId))
	{
		for (i = 0; i < ptRoom->nNumNear; i++)
		{
			if (DrlgLevelIsTown(ptRoom->pptVisibleRooms[i]->ptDrlgLevel->eLevelId))
			{
				ptRoom->dwFlags |= 8388608;
				return;
			}
		}
	}
}

void __fastcall DrlgRoomBuildNear(struct D2POOLSYSTEM *pPool, ROOM *ptRoom1)
{
	DWORD dwBit;
	BYTE bExit1;

	sCollectNearRooms(pPool, ptRoom1);
	if (ptRoom1->dwFlags & 4080)
	{
		for (bExit1 = 0, dwBit = 16; dwBit & 4080; dwBit <<= 1, bExit1++)
		{
			if (!(ptRoom1->dwFlags & dwBit))
				continue;
			sLinkExitRooms(pPool, ptRoom1, bExit1);
		}
	}
	sFlagNearTown(ptRoom1);
}

static void __fastcall sSortRooms(ROOM **pptRooms, int nCount)
{
	int nPass;
	int i;
	ROOM *ptA;
	ROOM *ptB;
	ROOM *ptTemp;

	for (nPass = nCount - 1; nPass > 0; nPass--)
	{
		for (i = 0; i < nCount - 1; i++)
		{
			ptA = pptRooms[i];
			ptB = pptRooms[i + 1];
			if (ptA->tCoords.nTileX >= ptB->tCoords.nSizeTileX + ptB->tCoords.nTileX || ptA->tCoords.nTileY >= ptB->tCoords.nSizeTileY + ptB->tCoords.nTileY)
			{
				ptTemp = pptRooms[i];
				pptRooms[i] = pptRooms[i + 1];
				pptRooms[i + 1] = ptTemp;
			}
		}
	}
}

static __inline void sAddNearRoom(struct D2POOLSYSTEM *pPool, ROOM *ptRoom1, ROOM *ptOther)
{
	ptRoom1->nNumNear++;
#line 788
	ptRoom1->pptVisibleRooms = (ROOM **)ErrorManagerPoolRealloc(pPool, ptRoom1->pptVisibleRooms, ptRoom1->nNumNear * sizeof(ROOM *), D2_THIS_FILE, __LINE__, 0);
#line 789
	D2ASSERT(ptRoom1->pptVisibleRooms);
	ptRoom1->pptVisibleRooms[ptRoom1->nNumNear - 1] = ptOther;
	sSortRooms(ptRoom1->pptVisibleRooms, ptRoom1->nNumNear);
}

static BOOL __fastcall sLinkLevelRooms(struct D2POOLSYSTEM *pPool, ROOM *ptRoom, BYTE bExit, ROOM *ptOther, BYTE bVis, int nWarp)
{
	DWORD dwBit;
	BOOL fLinked;
	PTDRLGROOMWARP ptWarp;

	dwBit = 1 << (bVis + 4);
	fLinked = FALSE;
	for (; ptOther; ptOther = ptOther->ptLevelNext)
	{
		if (!(ptOther->dwFlags & dwBit))
			continue;
		if (nWarp == -1)
		{
			if (!DrlgRectGapTest(&ptRoom->tCoords, &ptOther->tCoords, 6))
			{
				sAddNearRoom(pPool, ptRoom, ptOther);
				fLinked = TRUE;
			}
		}
		else
		{
			sAddNearRoom(pPool, ptRoom, ptOther);
#line 802
			ptWarp = (PTDRLGROOMWARP)D2ALLOCPOOL(ptRoom->ptDrlgLevel->ptDrlg->pMemPool, sizeof(DRLGROOMWARP));
			memset(ptWarp, 0, sizeof(DRLGROOMWARP));
			ptWarp->ptDestRoom = ptOther;
			ptWarp->ptDef = DrlgWarpGetWarpDef(ptRoom->ptDrlgLevel, bExit, 'b');
			ptWarp->nDefAllowed = 1;
			ptWarp->ptNext = ptRoom->ptWarps;
			ptRoom->ptWarps = ptWarp;
			return TRUE;
		}
	}
	return fLinked;
}

static void __fastcall sLinkExitRooms(struct D2POOLSYSTEM *pPool, ROOM *ptRoom1, BYTE bExit1)
{
	DRLGLEVEL *ptLevel1;
	int nLevelId;
	int *pnVis1;
	int nVisLevelId;
	DRLGLEVEL *ptVisLevel;
	int *pnVis2;
	int nWarp;
	int nSame;
	int n;
	BYTE b;

#line 848
	D2WARN(ptRoom1 && bExit1 < LEVEL_VIS_MAX);
	ptLevel1 = ptRoom1->ptDrlgLevel;
	nLevelId = ptLevel1->eLevelId;
	pnVis1 = DrlgRoomGetVis(ptLevel1->ptDrlg, nLevelId);
	nVisLevelId = pnVis1[bExit1];
	ptVisLevel = DrlgGetLevel(ptLevel1->ptDrlg, nVisLevelId);
	pnVis2 = DrlgRoomGetVis(ptLevel1->ptDrlg, nVisLevelId);
	nWarp = DrlgWarpGetWarp(ptLevel1, bExit1);
	if (!ptVisLevel->ptRoomFirst)
		DrlgGenerateLevel(ptVisLevel);
	if (nWarp != -1)
	{
		nSame = 0;
		n = 0;
		for (b = 0; b < bExit1; b++)
		{
			if (pnVis1[b] == nVisLevelId)
				nSame++;
		}
		for (b = 0; b < LEVEL_VIS_MAX; b++)
		{
			if (pnVis2[b] == nLevelId)
			{
				if (nSame == n)
				{
					if (sLinkLevelRooms(pPool, ptRoom1, bExit1, ptVisLevel->ptRoomFirst, b, nWarp))
						return;
					break;
				}
				n++;
			}
		}
	}
	for (b = 0; b < LEVEL_VIS_MAX; b++)
	{
		if (pnVis2[b] == nLevelId && sLinkLevelRooms(pPool, ptRoom1, bExit1, ptVisLevel->ptRoomFirst, b, nWarp))
			break;
	}
}

PTPRESETUNIT __fastcall DrlgRoomNewPresetUnit(ROOM *ptRoom, struct D2POOLSYSTEM *pPool, int nType, int nId, int nMode, int nX, int nY)
{
	PTPRESETUNIT ptUnit;

#line 949
	ptUnit = (PTPRESETUNIT)D2ALLOCPOOL(pPool, sizeof(PRESETUNIT));
	memset(ptUnit, 0, sizeof(PRESETUNIT));
	ptUnit->nUnitType = nType;
	ptUnit->nClassId = nId;
	ptUnit->nMode = nMode;
	ptUnit->nX = nX;
	ptUnit->nY = nY;
	if (ptRoom)
	{
		ptUnit->ptNext = ptRoom->ptPresetUnits;
		ptRoom->ptPresetUnits = ptUnit;
	}
	else
		ptUnit->ptNext = NULL;
	return ptUnit;
}

PTPRESETUNIT __fastcall DrlgRoomGetPresetUnits(ROOM *ptRoom)
{
	if (!(ptRoom->dwFlags & 262144))
	{
		if (ptRoom->dwFlags & 67108864)
			return NULL;
		ptRoom->dwFlags |= 67108864;
	}
	return ptRoom->ptPresetUnits;
}

void __fastcall DrlgRoomSetGameRoom(ROOM *ptRoom, GAMEROOM *ptGameRoom)
{
	ptRoom->ptGameRoom = ptGameRoom;
}

void __fastcall DrlgRoomGetLight(ROOM *ptRoom, BYTE *pbIntensity, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue)
{
	PTLEVELSREC ptRecord;

	ptRecord = LvlTblsGetLevelDef(ptRoom->ptDrlgLevel->eLevelId);
	*pbIntensity = ptRecord->Intensity;
	*pbRed = ptRecord->Red;
	*pbGreen = ptRecord->Green;
	*pbBlue = ptRecord->Blue;
}

int __fastcall DrlgRoomGetDrlgType(ROOM *ptRoom)
{
	return (LvlTblsGetLevelDef(ptRoom->ptDrlgLevel->eLevelId))->DrlgType;
}

int *__fastcall DrlgRoomGetVis(DRLGACTCTX *ptAct, int nLevelId)
{
	PTVISINFO ptVisInfo;

	for (ptVisInfo = ptAct->ptVisInfo; ptVisInfo; ptVisInfo = ptVisInfo->ptNext)
	{
#line 1039
		D2WARN(ptVisInfo->eLevelId != LEVEL_ID_NONE);
		if (nLevelId == ptVisInfo->eLevelId)
			return ptVisInfo->anVis;
	}
	return (LvlTblsGetLevelDef(nLevelId))->Vis;
}

int *__fastcall DrlgLevelGetVis(DRLGLEVEL *ptLevel)
{
	return DrlgRoomGetVis(ptLevel->ptDrlg, ptLevel->eLevelId);
}

DRLGACTCTX *__fastcall DrlgRoomGetDrlg(ROOM *ptRoom)
{
#line 1066
	D2ASSERT(ptRoom);
#line 1067
	D2ASSERT(ptRoom->ptDrlgLevel);
#line 1068
	D2ASSERT(ptRoom->ptDrlgLevel->ptDrlg);
	return ptRoom->ptDrlgLevel->ptDrlg;
}
