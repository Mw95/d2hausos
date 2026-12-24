/* The statement logic of UnitFindsTestUnitNearRoom, UnitFindsFindUnits and UnitFindsTestUnit follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\UNITS\\UnitFinds.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "UnitsLocal.h"

void __stdcall UnitFindsNothingFirst(DWORD dwUnused1, DWORD dwUnused2, DWORD dwUnused3, DWORD dwUnused4)
{
}

void __stdcall UnitFindsNothingSecond(DWORD dwUnused1, DWORD dwUnused2, DWORD dwUnused3, DWORD dwUnused4)
{
}

#define UNIT_FIND_ARRAY_SIZE 15

static __inline BOOL UnitReadFlag0(PTUNIT ptUnit, DWORD dwFlag)
{
	if (ptUnit == NULL)
		return FALSE;
	return (ptUnit->dwFlags0 & dwFlag) != 0;
}

struct UNITFINDARGS;

BOOL __stdcall UnitFindsTestRoomsNear(PTUNIT hDestUnit, PTUNIT hSrcUnit)
{
	PTGAMEROOM hSrcRoom, hDestRoom;
	PTGAMEROOM *pppNear;
	int nNumNear;
	int i;

#line 24
	D2ASSERT(hDestUnit);
#line 25
	D2ASSERT(hSrcUnit);

	hSrcRoom = UnitGetPathRoom(hSrcUnit);
	if (hSrcRoom == NULL)
		return FALSE;
	hDestRoom = UnitGetPathRoom(hDestUnit);
	if (hDestRoom == NULL)
		return FALSE;

	DungeonRoomGetNear(hSrcRoom, &pppNear, &nNumNear);
	for (i = 0; i < nNumNear; i++)
	{
		if (pppNear[i] == hDestRoom)
			return TRUE;
	}
	return FALSE;
}

PTUNIT __stdcall UnitFindsTestUnitNearRoom(PTGAMEROOM hRoom, DWORD dwUnitType, DWORD dwClassId)
{
	PTGAMEROOM *pppNear;
	int nNumNear;
	int i;

#line 49
	D2ASSERT(hRoom);

	DungeonRoomGetNear(hRoom, &pppNear, &nNumNear);
	for (i = 0; i < nNumNear; i++)
	{
		PTUNIT ptUnit;

		for (ptUnit = pppNear[i]->ptUnitFirst; ptUnit != NULL; ptUnit = ptUnit->ptRoomNext)
		{
			if (UnitGetType(ptUnit) == dwUnitType && UnitGetClass(ptUnit) == (int)dwClassId)
				return ptUnit;
		}
	}
	return NULL;
}

DWORD __stdcall UnitFindsSearchRoom(PTGAMEROOM hRoom, PTUNIT *paUnits, PFNUNITTEST pfnUnitTest, DWORD dwContext)
{
	PTUNIT ptUnit;
	int nUnitIndex;

	ptUnit = hRoom->ptUnitFirst;
	nUnitIndex = 0;
#line 114
	D2ASSERTCODE(pfnUnitTest);
	for (;;)
	{
		if (ptUnit == NULL)
			break;
		if (pfnUnitTest(ptUnit, dwContext))
		{
			paUnits[nUnitIndex] = ptUnit;
			nUnitIndex++;
			if (nUnitIndex >= UNIT_FIND_ARRAY_SIZE)
			{
#line 120
				D2ASSERT(nUnitIndex < UNIT_FIND_ARRAY_SIZE);
			}
		}
		ptUnit = ptUnit->ptRoomNext;
	}
	return nUnitIndex;
}

PTUNIT __stdcall UnitFindsFindNearestUnit(PTUNIT hUnit, int nX, int nY, int nMaxDist, PFNUNITTEST pfnUnitTest)
{
	PTGAMEROOM *pppNear;
	int nNumNear;
	PTUNIT ptBest;
	int nBestDist;
	int i;
	GAMERECT atCoords[2];
	PTUNIT ptUnit;
	int nDist;

	PTGAMEROOM hRoom = UnitGetPathRoom(hUnit);
#line 144
	D2ASSERT(hRoom);
	DungeonRoomGetNear(hRoom, &pppNear, &nNumNear);
	ptBest = NULL;
	nBestDist = 65535;
	if (nMaxDist == 0)
		nMaxDist = 65536;
#line 159
	D2ASSERTCODE(pfnUnitTest);
	for (i = 0; i < nNumNear; i++)
	{
		DungeonRoomCopyRects(pppNear[i], atCoords);
		if (nX + nMaxDist >= atCoords[0].nX)
		{
			if (nY + nMaxDist < atCoords[0].nY && nY - nMaxDist > atCoords[0].nY + atCoords[0].nHeight)
				continue;
		}
		else
		{
			if (nX - nMaxDist > atCoords[0].nX + atCoords[0].nWidth)
				continue;
			if (nY + nMaxDist < atCoords[0].nY && nY - nMaxDist > atCoords[0].nY + atCoords[0].nHeight)
				continue;
		}
		for (ptUnit = pppNear[i]->ptUnitFirst; ptUnit != NULL; ptUnit = ptUnit->ptRoomNext)
		{
			nDist = UnitUtilGetDistance(ptUnit, nX, nY);
			if (nDist < nMaxDist && nDist < nBestDist && pfnUnitTest(ptUnit, (DWORD)hUnit))
			{
				ptBest = ptUnit;
				nBestDist = nDist;
			}
		}
	}
	return ptBest;
}

void __stdcall UnitFindsInit(struct D2POOLSYSTEM *pPool, PTUNITFINDDATA ufData, PTGAMEROOM hRoom, DWORD dwX, DWORD dwY, DWORD dwRadius, DWORD dwUnitTest, DWORD dwData)
{
#line 226
	D2ASSERT(ufData);
#line 228
	ufData->phUnitsArray = (PTUNIT *)D2ALLOCPOOL(pPool, UNIT_FIND_ARRAY_SIZE * sizeof(DWORD));
#line 229
	D2ASSERT(ufData->phUnitsArray);
	memset(ufData->phUnitsArray, 0, UNIT_FIND_ARRAY_SIZE * sizeof(DWORD));
	ufData->nNumUnits = 0;
	ufData->dwFlags = 0;
	ufData->hRoom = hRoom;
	ufData->nX = dwX;
	ufData->nY = dwY;
	ufData->pPool = pPool;
	ufData->nMaxUnits = UNIT_FIND_ARRAY_SIZE;
	ufData->nRadius = dwRadius;
	ufData->pfnUnitTest = (PFNUNITTEST)dwUnitTest;
	ufData->dwData = dwData;
}

void __stdcall UnitFindsFreeArray(PTUNITFINDSRECORD ptRec)
{
	if (ptRec == NULL)
		return;
	if (ptRec->phUnitsArray == NULL)
		return;
#line 255
	D2FREEPOOL(ptRec->pPool, ptRec->phUnitsArray);
	ptRec->phUnitsArray = NULL;
}

static inline void UnitFindsGrowArray(PTUNITFINDDATA ufData)
{
	DWORD dwNewMax;

	dwNewMax = ufData->nMaxUnits + UNIT_FIND_ARRAY_SIZE;
#line 197
	ufData->phUnitsArray = (PTUNIT *)D2REALLOCPOOL(ufData->pPool, ufData->phUnitsArray, dwNewMax * sizeof(PTUNIT));
	ufData->nMaxUnits = dwNewMax;
}

static __inline BOOL UnitFindsIsInsideRoom(PTGAMEROOM hRoom, int nX, int nY, int nRadius)
{
	GAMERECT atCoords[2];

	DungeonRoomCopyRects(hRoom, atCoords);
	return nX - nRadius > atCoords[0].nX && nY - nRadius > atCoords[0].nY && nX + nRadius < atCoords[0].nX + atCoords[0].nWidth && nY + nRadius < atCoords[0].nY + atCoords[0].nHeight;
}

static __inline BOOL UnitFindsIsNearRoom(PTGAMEROOM hRoom, int nX, int nY, int nRadius)
{
	GAMERECT atCoords[2];

	DungeonRoomCopyRects(hRoom, atCoords);
	if (nX + nRadius >= atCoords[0].nX)
		return nY + nRadius >= atCoords[0].nY || nY - nRadius <= atCoords[0].nY + atCoords[0].nHeight;
	if (nX - nRadius <= atCoords[0].nX + atCoords[0].nWidth)
		return nY + nRadius >= atCoords[0].nY || nY - nRadius <= atCoords[0].nY + atCoords[0].nHeight;
	return FALSE;
}

DWORD __stdcall UnitFindsFindUnits(PTUNITFINDDATA ufData)
{
	PTGAMEROOM *pppRooms;
	int nNumRooms;
	DWORD dwCount;
	DWORD i;
	PTUNIT ptUnit;
	PTUNIT ptNext;
	BOOL fMatch;

#line 266
	D2ASSERT(ufData);
	if (!ufData->hRoom)
	{
		ufData->nNumUnits = 0;
		return 0;
	}
	if (UnitFindsIsInsideRoom(ufData->hRoom, ufData->nX, ufData->nY, ufData->nRadius))
	{
		pppRooms = &ufData->hRoom;
		nNumRooms = 1;
	}
	else
		DungeonRoomGetNear(ufData->hRoom, &pppRooms, &nNumRooms);

	dwCount = 0;
	for (i = 0; i < nNumRooms; i++)
	{
		if ((ufData->dwFlags & 8192) && DungeonRoomIsTown(pppRooms[i]))
			continue;
		if (!UnitFindsIsNearRoom(pppRooms[i], ufData->nX, ufData->nY, ufData->nRadius))
			continue;
		for (ptUnit = pppRooms[i]->ptUnitFirst; ptUnit != NULL; ptUnit = ptNext)
		{
			ptNext = ptUnit->ptRoomNext;
			if (ufData->pfnUnitTest != NULL)
			{
#line 318
				D2ASSERTCODE(ufData->pfnUnitTest);
				fMatch = ufData->pfnUnitTest(ptUnit, ufData->dwData);
			}
			else
				fMatch = UnitFindsTestUnit(ptUnit, (PTUNITFINDARGS)ufData->dwData);
			if (fMatch)
			{
				ufData->phUnitsArray[dwCount] = ptUnit;
				dwCount++;
				if (dwCount == ufData->nMaxUnits)
					UnitFindsGrowArray(ufData);
			}
		}
	}
	ufData->nNumUnits = dwCount;
	return dwCount;
}

BOOL __stdcall UnitFindsTestUnit(PTUNIT hUnit, PTUNITFINDARGS ptData)
{
	int nDX;
	int nDY;
	int nX;
	int nY;
	PTMISSILESTXT ptMissile;
	PTGAMEROOM hRoom;
	DWORD dwMode;

	if (ptData == NULL)
		return FALSE;
	if ((ptData->dwFlags & 64) && ptData->nMatches >= ptData->nMaxMatches)
		return FALSE;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	nDX = nX - ptData->nX;
	nDY = nY - ptData->nY;
	if (nDY * nDY + nDX * nDX > ptData->nDistance * ptData->nDistance)
		return FALSE;

	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		if (!(ptData->dwFlags & 1))
			return FALSE;
		dwMode = UnitGetMode(hUnit);
		if (ptData->dwFlags & 4096)
		{
			if (dwMode != PLRMODE_DEAD)
				return FALSE;
		}
		else if (dwMode == PLRMODE_DEAD || dwMode == PLRMODE_DEATH)
			return FALSE;
		if (hUnit == ptData->hExcluded)
			return FALSE;
		break;
	case UNIT_MONSTER:
		if (!(ptData->dwFlags & 2))
			return FALSE;
		dwMode = UnitGetMode(hUnit);
		if (ptData->dwFlags & 4096)
		{
			if (dwMode != MONMODE_DEAD)
				return FALSE;
		}
		else if (dwMode == MONMODE_DEAD || dwMode == MONMODE_DEATH)
			return FALSE;
		if ((ptData->dwFlags & 4) && !MonsterRegionUnitIsUndead(hUnit))
			return FALSE;
		break;
	case UNIT_OBJECT:
		if (!(ptData->dwFlags & 16))
			return FALSE;
		break;
	case UNIT_MISSILE:
		if (!(ptData->dwFlags & 8))
			return FALSE;
		ptMissile = MissilesGetRec(UnitGetClass(hUnit));
		if (ptMissile == NULL)
			return FALSE;
		if (ptMissile->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_Explosion])
			return FALSE;
		break;
	case UNIT_ITEM:
		if (!(ptData->dwFlags & 32))
			return FALSE;
		break;
	default:
		return FALSE;
	}

	if ((ptData->dwFlags & 128) && !UnitReadFlag0(hUnit, 4))
		return FALSE;
	if ((ptData->dwFlags & 1024) && !UnitReadFlag0(hUnit, 8))
		return FALSE;
	if ((ptData->dwFlags & 256) && DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
		return FALSE;
	if (ptData->dwFlags & 512)
	{
		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom)
		{
			while (FieldTblsStep(ptData->pFieldPair, &nX, &nY))
			{
				if (CollisnTestPoint(hRoom, nX, nY, 4) == 4)
					return FALSE;
			}
		}
	}
	if ((ptData->dwFlags & 2048) && ptData->pfnFind(hUnit, ptData))
		return FALSE;
	ptData->nMatches++;
	return TRUE;
}
