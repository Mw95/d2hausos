/* The statement logic of UnitUtilIsWithinRange and both searches follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\UNITS\\UnitUtil.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "UnitsLocal.h"

static const int sgnUnitOverlapTable[8][8] =
{
	{ -1, -1, -1,  0,  2,  4,  6,  8 },
	{ -1, -1,  0,  1,  2,  4,  6,  8 },
	{ -1,  0,  0,  2,  3,  5,  7,  8 },
	{  0,  1,  2,  2,  4,  5,  7,  8 },
	{  2,  2,  3,  4,  5,  6,  7,  9 },
	{  4,  4,  5,  5,  6,  7,  8,  9 },
	{  6,  6,  7,  7,  7,  8, 10, 10 },
	{  8,  8,  8,  8,  9,  9, 10, 11 },
};

DWORD __stdcall UnitCalcEdgeDistance(HUNIT hUnitA, HUNIT hUnitB)
{
	int nDX;
	int nDY;
	int nSizeA;
	int nSizeB;
	DWORD dwDist;
	int nHalfSum, nT;

	nT = UnitReadX(hUnitB) - UnitReadX(hUnitA);
	nDX = nT < 0 ? -nT : nT;
	nT = UnitReadY(hUnitB) - UnitReadY(hUnitA);
	nDY = nT < 0 ? -nT : nT;
	nSizeA = UnitGetSizeX(hUnitA);
	nSizeB = UnitGetSizeX(hUnitB);

	if (nDX < 8 && nDY < 8 && nSizeA < 4 && nSizeB < 4)
	{
		dwDist = sgnUnitOverlapTable[nDY][nDX];
		if ((int)dwDist < 0)
			return 0;
		if (nSizeA == 3 || nSizeB == 3)
			dwDist--;
		if ((int)dwDist < 0)
			dwDist = 0;
		if (nSizeA <= 1 || nSizeB <= 1)
			return dwDist + 1;
	}
	else
	{
		nHalfSum = (UnitGetSizeX(hUnitA) >> 1) +
			(UnitGetSizeX(hUnitB) >> 1);
		if (nHalfSum < 0)
			nHalfSum = -nHalfSum;
		nDX -= nHalfSum;

		nHalfSum = (UnitGetSizeX(hUnitA) >> 1) +
			(UnitGetSizeX(hUnitB) >> 1);
		if (nHalfSum < 0)
			nHalfSum = -nHalfSum;
		nDY -= nHalfSum;

		if (nDX < 0)
			nDX = 0;
		if (nDY < 0)
			nDY = 0;
		dwDist = (nDX > nDY) ? (nDY + nDX * 2) : (nDX + nDY * 2);
	}
	return dwDist;
}

DWORD __stdcall UnitGetProximityMetric(HUNIT hUnitA, HUNIT hUnitB)
{
	int nDX;
	int nDY;
	int nSizeA;
	int nSizeB;
	int nDist;

	nDist = UnitReadX(hUnitB) - UnitReadX(hUnitA);
	nDX = nDist < 0 ? -nDist : nDist;
	nDist = UnitReadY(hUnitB) - UnitReadY(hUnitA);
	nDY = nDist < 0 ? -nDist : nDist;
	nSizeA = UnitGetSizeX(hUnitA);
	nSizeB = UnitGetSizeX(hUnitB);

	nDX = nDX - nSizeA / 2 - nSizeB / 2;
	nDY = nDY - nSizeA / 2 - nSizeB / 2;
	if (nDX < 0)
		nDX = 0;
	if (nDY < 0)
		nDY = 0;
	if (nDX > nDY)
		return ((nDY + nDX * 2) / 2);
	return ((nDX + nDY * 2) / 2);
}

int __stdcall UnitUtilGetDistance(PTUNIT hUnit, int nX, int nY)
{
	int nDx, nDy, nT, nCombined;

	nT = nX - UnitReadX(hUnit);
	nDx = nT < 0 ? -nT : nT;
	nT = nY - UnitReadY(hUnit);
	nDy = nT < 0 ? -nT : nT;
	if (nDx < 0)
		nDx = 0;
	if (nDy < 0)
		nDy = 0;
	if (nDx > nDy)
		nCombined = nDy + nDx * 2;
	else
		nCombined = nDx + nDy * 2;
	return nCombined / 2;
}

BOOL __stdcall UnitUtilIsWithinRange(PTUNIT hUnit, GAMECOORD *ptCoord, int nRange)
{
	int nDx, nDy, nT;

	nT = ptCoord->dwX - UnitReadX(hUnit);
	nDx = nT < 0 ? -nT : nT;
	nT = ptCoord->dwY - UnitReadY(hUnit);
	nDy = nT < 0 ? -nT : nT;
	return nDy * nDy + nDx * nDx <= nRange * nRange;
}

static __inline BOOL UnitUtilCanBeFound(PTUNIT ptUnit)
{
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		return UnitGetMode(ptUnit) != PLRMODE_DEATH && UnitGetMode(ptUnit) != PLRMODE_DEAD;
	case UNIT_MONSTER:
		return UnitGetMode(ptUnit) != MONMODE_DEATH && UnitGetMode(ptUnit) != MONMODE_DEAD;
	case UNIT_OBJECT:
		return FALSE;
	case UNIT_MISSILE:
		return TRUE;
	case UNIT_ITEM:
		return FALSE;
	}
	return FALSE;
}

static __inline BOOL UnitUtilIsPointNearRoom(PTGAMEROOM hRoom, int nX, int nY, int nBorder)
{
	GAMERECT atCoords[2];

	DungeonRoomCopyRects(hRoom, atCoords);
	if (nX + nBorder >= atCoords[0].nX)
		return nY + nBorder >= atCoords[0].nY || nY - nBorder <= atCoords[0].nY + atCoords[0].nHeight;
	if (nX - nBorder <= atCoords[0].nX + atCoords[0].nWidth)
		return nY + nBorder >= atCoords[0].nY || nY - nBorder <= atCoords[0].nY + atCoords[0].nHeight;
	return FALSE;
}

PTUNIT __stdcall UnitUtilFindOverlappingUnit(PTUNIT hUnit, PFNUNITUTILTEST pfnTest, void *pParam)
{
	BOOL fMeet;
	int nDX;
	int nDY;
	int nT;
	PTGAMEROOM hRoom;
	PTGAMEROOM *pppNear;
	int nNumNear;
	PTUNIT ptUnit;
	int nSize;
	int nTestSize;
	int nX;
	int nY;
	int nUnitX;
	int nUnitY;
	int j;

	nSize = UnitGetSizeX(hUnit);
	if (nSize <= 0 || nSize >= 4)
		return NULL;
	nSize = (nSize - 1) * 3;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return NULL;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	DungeonRoomGetNear(hRoom, &pppNear, &nNumNear);
	for (j = 0; j < nNumNear; j++)
	{
		if (!UnitUtilIsPointNearRoom(pppNear[j], nX, nY, 2))
			continue;
		for (ptUnit = pppNear[j]->ptUnitFirst; ptUnit != NULL; ptUnit = ptUnit->ptRoomNext)
		{
			if (!UnitUtilCanBeFound(ptUnit))
				continue;
			nTestSize = UnitGetSizeX(ptUnit);
			if (nTestSize >= 3)
				nTestSize = 3;
			else if (nTestSize <= 0)
				continue;
			nUnitX = UnitReadX(ptUnit);
			nUnitY = UnitReadY(ptUnit);
			fMeet = FALSE;
			switch (nSize + nTestSize)
			{
			case 1:
				if (nX == nUnitX && nY == nUnitY && ptUnit != hUnit && pfnTest(ptUnit, pParam))
					return ptUnit;
				break;
			case 2:
			case 4:
				nT = nX - nUnitX;
				nDX = nT < 0 ? -nT : nT;
				nT = nY - nUnitY;
				nDY = nT < 0 ? -nT : nT;
				if (nDX + nDY <= 1)
					fMeet = TRUE;
				break;
			case 5:
				nT = nX - nUnitX;
				nDX = nT < 0 ? -nT : nT;
				nT = nY - nUnitY;
				nDY = nT < 0 ? -nT : nT;
				if (nDX + nDY <= 2)
					fMeet = TRUE;
				break;
			case 3:
			case 7:
				if (nX >= nUnitX - 1 && nX <= nUnitX + 1 && nY >= nUnitY - 1 && nY <= nUnitY + 1)
					fMeet = TRUE;
				break;
			case 6:
			case 8:
				nT = nX - nUnitX;
				nDX = nT < 0 ? -nT : nT;
				nT = nY - nUnitY;
				nDY = nT < 0 ? -nT : nT;
				if (nDX <= 2 && nDY <= 1 || nDY <= 2 && nDX <= 1)
					fMeet = TRUE;
				break;
			case 9:
				if (nX >= nUnitX - 2 && nX <= nUnitX + 2 && nY >= nUnitY - 2 && nY <= nUnitY + 2)
					fMeet = TRUE;
				break;
			}
			if (fMeet && ptUnit != hUnit && pfnTest(ptUnit, pParam))
				return ptUnit;
		}
	}
	return NULL;
}

PTUNIT __stdcall UnitUtilFindUnitAtPoint(PTGAMEROOM hRoom, int nX, int nY, PFNUNITUTILTEST pfnTest, void *pParam, int nSize)
{
	BOOL fMeet;
	int nDX;
	int nDY;
	int nT;
	PTGAMEROOM *pppNear;
	int nNumNear;
	PTUNIT ptUnit;
	int nTestSize;
	int nUnitX;
	int nUnitY;
	int j;

	if (hRoom == NULL)
		return NULL;
	if (nSize <= 0 || nSize >= 4)
		return NULL;
	nSize = (nSize - 1) * 3;
	DungeonRoomGetNear(hRoom, &pppNear, &nNumNear);
	for (j = 0; j < nNumNear; j++)
	{
		if (!UnitUtilIsPointNearRoom(pppNear[j], nX, nY, 2))
			continue;
		for (ptUnit = pppNear[j]->ptUnitFirst; ptUnit != NULL; ptUnit = ptUnit->ptRoomNext)
		{
			if (!UnitUtilCanBeFound(ptUnit))
				continue;
			nTestSize = UnitGetSizeX(ptUnit);
			if (nTestSize >= 3)
				nTestSize = 3;
			else if (nTestSize <= 0)
				continue;
			nUnitX = UnitReadX(ptUnit);
			nUnitY = UnitReadY(ptUnit);
			fMeet = FALSE;
			switch (nSize + nTestSize)
			{
			case 1:
				if (nX == nUnitX && nY == nUnitY && pfnTest(ptUnit, pParam))
					return ptUnit;
				break;
			case 2:
			case 4:
				nT = nX - nUnitX;
				nDX = nT < 0 ? -nT : nT;
				nT = nY - nUnitY;
				nDY = nT < 0 ? -nT : nT;
				if (nDX + nDY <= 1)
					fMeet = TRUE;
				break;
			case 5:
				nT = nX - nUnitX;
				nDX = nT < 0 ? -nT : nT;
				nT = nY - nUnitY;
				nDY = nT < 0 ? -nT : nT;
				if (nDX + nDY <= 2)
					fMeet = TRUE;
				break;
			case 3:
			case 7:
				if (nX >= nUnitX - 1 && nX <= nUnitX + 1 && nY >= nUnitY - 1 && nY <= nUnitY + 1)
					fMeet = TRUE;
				break;
			case 6:
			case 8:
				nT = nX - nUnitX;
				nDX = nT < 0 ? -nT : nT;
				nT = nY - nUnitY;
				nDY = nT < 0 ? -nT : nT;
				if (nDX <= 2 && nDY <= 1 || nDY <= 2 && nDX <= 1)
					fMeet = TRUE;
				break;
			case 9:
				if (nX >= nUnitX - 2 && nX <= nUnitX + 2 && nY >= nUnitY - 2 && nY <= nUnitY + 2)
					fMeet = TRUE;
				break;
			}
			if (fMeet && pfnTest(ptUnit, pParam))
				return ptUnit;
		}
	}
	return NULL;
}

static __inline void UnitUtilSetKeptCmdPending(UNIT *ptUnit, BOOL fPending)
{
	PTPLRINFO ptInfo;

	if (UnitGetType(ptUnit) == UNIT_PLAYER)
	{
		ptInfo = ptUnit->uTypeData.ptPlrInfo;
		if (ptInfo != NULL)
			ptInfo->dwKeptCmdPending = fPending;
	}
}

void __fastcall UnitUtilSetTestCallback(UNIT *ptUnit, void *pfnTest, DWORD dwKeptTargetType, DWORD dwKeptTargetId)
{
	if (UnitGetType(ptUnit) != UNIT_PLAYER)
		return;
	UnitUtilSetKeptCmdPending(ptUnit, TRUE);
	if (UnitGetType(ptUnit) == UNIT_PLAYER && ptUnit->uTypeData.ptPlrInfo != 0)
	{
		ptUnit->uTypeData.ptPlrInfo->dwKeptCmdPending = TRUE;
		ptUnit->uTypeData.ptPlrInfo->nKeptCmd = (DWORD)pfnTest;
		ptUnit->uTypeData.ptPlrInfo->dwKeptTargetType = dwKeptTargetType;
		ptUnit->uTypeData.ptPlrInfo->dwKeptTargetId = dwKeptTargetId;
	}
}
