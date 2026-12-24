/* The statement logic of PathClearCollisionByType, PathMayEnterTarget, PathGetCollisionPatternOfClass, PathMonsterTestMask, PathCreate and two empty functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\PATH\\Path.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "PathLocal.h"
#include "../UNITS/UnitsLocal.h"
#include "../MinMax.h"
struct PATHDIROFFSET
{
	int			nX;
	int			nY;
};
static const struct PATHDIROFFSET sgcanPathDirOffsets[8] =
{
	{ 1, 0 }, { 1, 1 }, { 0, 1 }, { -1, 1 }, { -1, 0 }, { -1, -1 }, { 0, -1 }, { 1, -1 },
};
static const struct TARGETCOORD sgctZeroGameCoord = { 0, 0 };
static const DWORD sgcadwPathField48[4] =
{
	0, 1, 1, 2,
};
static const int sgcanPathNudge[81] =
{
	-1, 0, 0, 0, 0, 0, 0, 0, 1,
	-1, -1, 0, 0, 0, 0, 0, 1, 1,
	-1, -1, -1, 0, 0, 0, 1, 1, 1,
	-1, -1, -1, -1, 0, 1, 1, 1, 1,
	-1, -1, -1, -1, 0, 1, 1, 1, 1,
	-1, -1, -1, -1, 0, 1, 1, 1, 1,
	-1, -1, -1, 0, 0, 0, 1, 1, 1,
	-1, -1, 0, 0, 0, 0, 0, 1, 1,
	-1, 0, 0, 0, 0, 0, 0, 0, 1,
};

typedef int (__fastcall *PFNPATHFUNCTION)(PTPATHINFO ptPathInfo);

static PFNPATHFUNCTION const scpfnPathFunction[17] =
{
	IDAstarFindPath, PathFindAStar, PathMiscStraight, PathMiscFindStraightFromStart, NULL, PathMiscStraight,
	PathMiscStraight, PathMiscFindStraightOrSearch, PathMiscOnKnockbackServer, PathMiscFindCutBackStep, NULL,
	PathMiscOnKnockbackClient,
	PathMiscFindWalkTurningRetry, PathMiscStraight, NULL, PathWFFindLineDetour, IDAstarFindPath,
};

static const DWORD sgcadwPathTurnRate[64] =
{
	0, 1, 1, 1, 1, 1, 1, 1, 1, 4, 4, 4, 4, 4, 4, 4,
	4, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
	0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8,
	0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8, 0xFFFFFFF8,
	0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC, 0xFFFFFFFC,
	0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
};
static const DWORD sgcadwPathTypeFlags[17] =
{
	137472, 6400, 0, 0, 393216, 0, 0, 137472,
	124416, 124928, 393216, 124420, 0, 256, 393216, 2048, 0,
};

static const DWORD sgcadwPathTypeInit[17] =
{
	0, 0, 0, 0, 0, 2, 0xFFFFFFFE, 0,
	0, 0, 0, 0, 0xFFFFFFFC, 0, 0, 0, 0,
};

void __fastcall PathTestStepsInRoom(PTPATH ptPath)
{
	GAMEROOM *hRoom;
	struct TARGETCOORD *ptSteps;
	int i;

	ptPath->dwFlags &= ~1;
	hRoom = ptPath->hRoom;
	ptSteps = ptPath->atSteps;
	for (i = 0; i < ptPath->dwNumSteps; i++)
	{
		if (hRoom == NULL || ptSteps[i].wX < hRoom->tRect.nX || ptSteps[i].wX >= hRoom->tRect.nX + hRoom->tRect.nWidth || ptSteps[i].wY < hRoom->tRect.nY || ptSteps[i].wY >= hRoom->tRect.nY + hRoom->tRect.nHeight)
		{
			ptPath->dwFlags |= 1;
			return;
		}
	}
}

void __stdcall PathGetWaypointSquare(HUNIT hUnit, int *pnX, int *pnY)
{
	PTPATH ptPath;

	if (hUnit && UnitTestModeGroup(hUnit))
	{
		ptPath = hUnit->ptPath;
		if (ptPath->dwNumSteps != 0)
		{
			*pnX = ptPath->tVelocity.nX;
			*pnY = ptPath->tVelocity.nY;
			*pnX = *pnX >> 11;
			*pnY = *pnY >> 11;
			DungeonCalcScaledSubtileToScreen(pnX, pnY);
			return;
		}
		*pnX = 0; *pnY = 0; return;
	}
	*pnX = 0;
	*pnY = 0;
}

void __stdcall PathSetCollisionByType(HUNIT hUnit)
{
	DWORD dwCollisionPattern;
	DWORD dwX, dwY;

	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		dwCollisionPattern = hUnit->ptPath->dwCollisionPattern;
		dwY = UnitReadY(hUnit);
		dwX = UnitReadX(hUnit);
		CollisnSetPattern(UnitGetPathRoom(hUnit), dwX, dwY, dwCollisionPattern, UnitGetTypeFlags(hUnit));
		break;
	case UNIT_OBJECT:
		dwY = UnitReadY(hUnit);
		dwX = UnitReadX(hUnit);
		CollisnSetArea(UnitGetPathRoom(hUnit), dwX, dwY, UnitGetSizeX(hUnit), UnitGetSizeY(hUnit), UnitGetTypeFlags(hUnit));
		break;
	default:
		dwY = UnitReadY(hUnit);
		dwX = UnitReadX(hUnit);
		CollisnSetSize(UnitGetPathRoom(hUnit), dwX, dwY, UnitGetSizeX(hUnit), UnitGetTypeFlags(hUnit));
		break;
	}
}

static __inline DWORD PathUnitMode(HUNIT hUnit)
{
	if (hUnit != NULL)
		return UnitGetMode(hUnit);
	return 0;
}

static __inline PTPATH UnitReadPath(PTUNIT ptUnit)
{
	return ptUnit->ptPath;
}

BOOL __stdcall PathClearCollisionByType(HUNIT hUnit, BOOL fFlag)
{
	DWORD dwCollisionPattern;

	switch (UnitGetType(hUnit))
	{
	case UNIT_OBJECT:
		if (UnitTestObjectHasCollision(hUnit) || fFlag)
		{
			CollisnClearArea(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), UnitGetSizeX(hUnit), UnitGetSizeY(hUnit), UnitGetTypeFlags(hUnit));
			return TRUE;
		}
		break;
	case UNIT_MONSTER:
		if ((PathUnitMode(hUnit) != 12 && PathUnitMode(hUnit) != 0) || fFlag)
		{
			dwCollisionPattern = UnitReadPath(hUnit)->dwCollisionPattern;
			CollisnClearPattern(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), dwCollisionPattern, UnitGetTypeFlags(hUnit));
			return TRUE;
		}
		break;
	case UNIT_PLAYER:
		if ((PathUnitMode(hUnit) != 17 && PathUnitMode(hUnit) != 0) || fFlag)
		{
			dwCollisionPattern = UnitReadPath(hUnit)->dwCollisionPattern;
			CollisnClearPattern(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), dwCollisionPattern, UnitGetTypeFlags(hUnit));
			return TRUE;
		}
		break;
	default:
		CollisnClearSize(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), UnitGetSizeX(hUnit), UnitGetTypeFlags(hUnit));
		return TRUE;
	}
	return FALSE;
}

/* STAND-IN: dead function (1.14d has it without a caller): 00648370 */
void __fastcall PathNothingSecond(void)
{
}

void __fastcall PathNothingFirst(void)
{
}

DWORD __stdcall PathNothingZero(DWORD dwUnused1, DWORD dwUnused2)
{
	return 0;
}
#define PATH_MAX_MISSILE_RANGE	100
#define COORD_TEST_EQUAL(tA, tB)	((tA).wX == (tB).wX && (tA).wY == (tB).wY)
#define PATH_MISSILE_MASK	262144

static DWORD __fastcall PathMissileToward(PTPATH ptPath, HUNIT hUnit)
{
	struct TARGETCOORD tStart;
	GAMEROOM *hRoom;
	char szError[256];

	tStart.wX = (WORD)(ptPath->tGameCoord.dwX >> 16);
	tStart.wY = (WORD)(ptPath->tGameCoord.dwY >> 16);
	ptPath->dwStepIndex = 0;
	if (ptPath->hTarget != NULL)
	{
		ptPath->tTargetCoord.wX = (WORD)UnitReadX(ptPath->hTarget);
		ptPath->tTargetCoord.wY = (WORD)UnitReadY(ptPath->hTarget);
	}
#line 94
	D2ASSERTMSG(D2CommonAbs( tStart.wX - ptPath->tTargetCoord.wX ) < PATH_MAX_MISSILE_RANGE, DataArraysSprintf(szError, "Missile Firing too far : %d", UnitGetClass(hUnit)));
#line 95
	D2ASSERTMSG(D2CommonAbs( tStart.wY - ptPath->tTargetCoord.wY ) < PATH_MAX_MISSILE_RANGE, DataArraysSprintf(szError, "Missile Firing too far : %d", UnitGetClass(hUnit)));
	if (ptPath->tTargetCoord.wX == 0 || ptPath->tTargetCoord.wY == 0)
		return 0;
	ptPath->dwNumSteps = 1;
	ptPath->atSteps[0] = ptPath->tTargetCoord;
	ptPath->dwRecalcCounter = 0;
	StepAimAtStep(ptPath, TRUE, TRUE);
	hRoom = ptPath->hRoom;
	if (hRoom == NULL || ptPath->tTargetCoord.wX < hRoom->tRect.nX || ptPath->tTargetCoord.wX >= hRoom->tRect.nX + hRoom->tRect.nWidth || ptPath->tTargetCoord.wY < hRoom->tRect.nY || ptPath->tTargetCoord.wY >= hRoom->tRect.nY + hRoom->tRect.nHeight)
		ptPath->dwFlags |= 1;
	return ptPath->dwNumSteps;
}

static void __fastcall PathExtendTarget(PTPATHINFO ptPathInfo)
{
	int nDX, nDY, nAbsX, nAbsY, nDist;
	int nStepX, nStepY;
	DWORD dwX, dwY;
	DWORD dwPattern, dwTestPattern;

	dwX = ptPathInfo->tTargetCoord.wX;
	nDX = dwX - ptPathInfo->tStartCoord.wX;
	dwY = ptPathInfo->tTargetCoord.wY;
	nDY = dwY - ptPathInfo->tStartCoord.wY;
	nAbsX = nDX < 0 ? -nDX : nDX;
	nAbsY = nDY < 0 ? -nDY : nDY;
	if (nAbsX >= 5 || nAbsY >= 5 || (nAbsX == 0 && nAbsY == 0))
		return;
	dwPattern = ptPathInfo->dwCollisionPattern;
	dwTestPattern = ptPathInfo->dwCollisionTestMask;
	nStepX = sgcanPathNudge[40 + nDX + nDY * 9];
	nStepY = sgcanPathNudge[40 + nDY + nDX * 9];
	nDist = nAbsX > nAbsY ? nAbsX : nAbsY;
	while (nDist < 5)
	{
		dwX += nStepX;
		dwY += nStepY;
		if (CollisnTestPatternAny(ptPathInfo->hRoomStart, dwX, dwY, dwPattern, dwTestPattern))
			return;
		nDist++;
		ptPathInfo->tTargetCoord.wX = (WORD)dwX;
		ptPathInfo->tTargetCoord.wY = (WORD)dwY;
	}
}

static inline BOOL PathFindFreeTarget(PTPATHINFO ptPathInfo)
{
	WORD wStartX, wStartY, wTargetX, wTargetY;
	GAMEROOM *hRoom;
	DWORD dwPattern, dwTestPattern;
	DWORD eUnitType;
	struct TARGETCOORD atProbe[3];
	int anDir[3], anNewDir[3];
	PTPATH ptPath = ptPathInfo->ptPath;

#line 191
	D2WARN(!(ptPath->dwFlags & PATH_MISSILE_MASK));
	wStartX = ptPathInfo->tStartCoord.wX;
	wStartY = ptPathInfo->tStartCoord.wY;
	wTargetX = ptPathInfo->tTargetCoord.wX;
	wTargetY = ptPathInfo->tTargetCoord.wY;
	hRoom = ptPathInfo->hRoomStart;
	dwPattern = ptPathInfo->dwCollisionPattern;
	dwTestPattern = ptPathInfo->dwCollisionTestMask;
	eUnitType = UnitGetType(ptPathInfo->ptPath->hUnit);
	atProbe[0].wX = wTargetX;
	atProbe[0].wY = wTargetY;
	atProbe[1].wX = wTargetX;
	atProbe[1].wY = wTargetY;
	atProbe[2].wX = wTargetX;
	atProbe[2].wY = wTargetY;
	PathUtilGetDirections(ptPathInfo->tTargetCoord, ptPathInfo->tStartCoord, anDir);
	while (wStartX != atProbe[0].wX || wStartY != atProbe[0].wY)
	{
		atProbe[0].wX += (WORD)sgcanPathDirOffsets[anDir[0]].nX;
		atProbe[0].wY += (WORD)sgcanPathDirOffsets[anDir[0]].nY;
		if (!CollisnTestPatternAny(hRoom, atProbe[0].wX, atProbe[0].wY, dwPattern, dwTestPattern))
		{
			ptPathInfo->tTargetCoord.wX = atProbe[0].wX;
			ptPathInfo->tTargetCoord.wY = atProbe[0].wY;
			if (atProbe[0].wX == wStartX && atProbe[0].wY == wStartY)
				return FALSE;
			if (eUnitType == UNIT_PLAYER)
				PathExtendTarget(ptPathInfo);
			return TRUE;
		}
		atProbe[1].wX += (WORD)sgcanPathDirOffsets[anDir[1]].nX;
		atProbe[1].wY += (WORD)sgcanPathDirOffsets[anDir[1]].nY;
		if (!CollisnTestPatternAny(hRoom, atProbe[1].wX, atProbe[1].wY, dwPattern, dwTestPattern))
		{
			ptPathInfo->tTargetCoord.wX = atProbe[1].wX;
			ptPathInfo->tTargetCoord.wY = atProbe[1].wY;
			if (atProbe[1].wX == wStartX && atProbe[1].wY == wStartY)
				return FALSE;
			if (eUnitType == UNIT_PLAYER)
				PathExtendTarget(ptPathInfo);
			return TRUE;
		}
		if (anDir[2] != 255)
		{
			atProbe[2].wX += (WORD)sgcanPathDirOffsets[anDir[2]].nX;
			atProbe[2].wY += (WORD)sgcanPathDirOffsets[anDir[2]].nY;
			if (!CollisnTestPatternAny(hRoom, atProbe[2].wX, atProbe[2].wY, dwPattern, dwTestPattern))
			{
				ptPathInfo->tTargetCoord.wX = atProbe[2].wX;
				ptPathInfo->tTargetCoord.wY = atProbe[2].wY;
				if (atProbe[2].wX == wStartX && atProbe[2].wY == wStartY)
					return FALSE;
				if (eUnitType == UNIT_PLAYER)
					PathExtendTarget(ptPathInfo);
				return TRUE;
			}
		}
		PathUtilGetDirections(atProbe[0], ptPathInfo->tStartCoord, anNewDir);
		anDir[0] = anNewDir[0];
	}
	return FALSE;
}

static inline DWORD PathMissile(PTPATH ptPath, HUNIT hUnit)
{
	switch (ptPath->eType)
	{
	case PATH_TYPE_MISSILE:
		if (PathMissileToward(ptPath, hUnit))
		{
			ptPath->dwFlags |= 32;
			return ptPath->dwNumSteps;
		}
		ptPath->dwFlags &= ~32;
		return 0;
	case 10:
		PathMiscMissileA(ptPath, &hUnit->tSeed);
		ptPath->dwFlags |= 32;
		return ptPath->dwNumSteps;
	case 14:
		PathMiscMissileE(ptPath, &hUnit->tSeed);
		ptPath->dwFlags |= 32;
		return ptPath->dwNumSteps;
	}
#line 511
	D2WARNMSG("Not a missile path!");
	ptPath->dwFlags &= ~32;
	return 0;
}

static BYTE __fastcall PathDoorTarget(PTPATHINFO ptPathInfo)
{
	PTPATH ptPath;
	HUNIT hTarget;

	ptPath = ptPathInfo->ptPath;
	hTarget = ptPath->hTarget;
#line 525
	D2ASSERT(UnitIsDoor( hTarget));
	if (UnitDoorOpensAlongY(hTarget))
	{
		if ((ptPath->tGameCoord.dwY >> 16) < UnitReadY(hTarget))
			ptPath->tTargetCoord.wY -= 2;
		else
			ptPath->tTargetCoord.wY += 2;
	}
	else
	{
		if ((ptPath->tGameCoord.dwX >> 16) < UnitReadX(hTarget))
			ptPath->tTargetCoord.wX -= 2;
		else
			ptPath->tTargetCoord.wX += 2;
	}
	return 2;
}

static inline BYTE PathAimAtTarget(PTPATHINFO ptPathInfo)
{
	PTPATH ptPath;
	HUNIT hTarget;

	ptPath = ptPathInfo->ptPath;
	hTarget = ptPath->hTarget;
	if (hTarget != NULL)
	{
		ptPath->tTargetCoord.wX = (WORD)UnitReadX(hTarget);
		ptPath->tTargetCoord.wY = (WORD)UnitReadY(hTarget);
		if (ptPath->tTargetCoord.wX == 0 && ptPath->tTargetCoord.wY == 0)
			return 0;
		switch (UnitGetType(hTarget))
		{
		case UNIT_ITEM:
			return 2;
		case UNIT_OBJECT:
			if (UnitIsDoor(hTarget))
				return PathDoorTarget(ptPathInfo);
			return 2;
		case UNIT_PLAYER:
		case UNIT_MONSTER:
			if (ptPath->bTargetOffset != 0)
				PathUtilOffsetTarget(ptPath);
			break;
		default:
			break;
		}
	}
	return 1;
}

static inline BOOL PathMayEnterTarget(HUNIT hUnit, PTPATHINFO ptPathInfo)
{
	GAMEROOM *hRoom;
	int nX, nY;
	int nStartX, nStartY;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return TRUE;
	if (MonsterRegionMayEnterTown(hUnit))
		return TRUE;
	hRoom = ptPathInfo->hRoomTarget;
	if (hRoom == NULL)
	{
		nY = ptPathInfo->tTargetCoord.wY;
		nX = ptPathInfo->tTargetCoord.wX;
		nStartY = ptPathInfo->tStartCoord.wY;
		nStartX = ptPathInfo->tStartCoord.wX;
		hRoom = PathFindRoom(ptPathInfo->hRoomStart, (nX - nStartX) / 2 + nStartX, (nY - nStartY) / 2 + nStartY);
		hRoom = PathFindRoom(hRoom, nX, nY);
	}
	if (DungeonRoomIsTown(hRoom))
		return FALSE;
	return TRUE;
}

DWORD __stdcall PathCompute(PTPATH ptPath, HUNIT hUnit, BOOL fMayEnterTown)
{
	PATHINFO tPathInfo;
	struct TARGETCOORD tStart;
	HUNIT hTarget;
	int nDX, nDY;
	BOOL fTargetLifted;
	BOOL fFindPath;

	if (ptPath == NULL)
		return 0;
#line 736
	D2ASSERT(ptPath->hUnit == hUnit);

	if (ptPath->dwFlags & PATH_MISSILE_MASK)
		return PathMissile(ptPath, hUnit);

	hTarget = ptPath->hTarget;
	ptPath->wLastCollision = 0;
	if (hTarget != NULL && (UnitReadX(hTarget) == 0 || UnitReadY(hTarget) == 0))
		return 0;
	tStart.wX = (WORD)(ptPath->tGameCoord.dwX >> 16);
	tStart.wY = (WORD)(ptPath->tGameCoord.dwY >> 16);
	tPathInfo.tStartCoord = tStart;
	if (!COORD_TEST_EQUAL(tStart, sgctZeroGameCoord))
	{
		tPathInfo.dwUnitSize = ptPath->dwUnitSize;
		tPathInfo.dwCollisionPattern = ptPath->dwCollisionPattern;
		tPathInfo.ptPath = ptPath;
		tPathInfo.dwCollisionTestMask = ptPath->dwCollisionTestMask;
		tPathInfo.dwDistMax = ptPath->bDistMax;
		tPathInfo.bSearchReach = ptPath->bSearchReach;
		tPathInfo.bTargetRange = PathAimAtTarget(&tPathInfo);
		if (!COORD_TEST_EQUAL(ptPath->tTargetCoord, sgctZeroGameCoord))
		{
			tPathInfo.tTargetCoord = ptPath->tTargetCoord;
			if (!COORD_TEST_EQUAL(tPathInfo.tStartCoord, tPathInfo.tTargetCoord))
			{
				nDX = tPathInfo.tTargetCoord.wX - tPathInfo.tStartCoord.wX;
				nDY = tPathInfo.tTargetCoord.wY - tPathInfo.tStartCoord.wY;
				if (nDX <= 100 && -nDX <= 100 && nDY <= 100 && -nDY <= 100)
				{
					tPathInfo.hRoomStart = ptPath->hRoom;
					tPathInfo.hRoomTarget = PathFindRoom(ptPath->hRoom, tPathInfo.tTargetCoord.wX, tPathInfo.tTargetCoord.wY);
#line 807
					D2ASSERT(tPathInfo.hRoomStart);
					if (PathMayEnterTarget(hUnit, &tPathInfo) || fMayEnterTown)
					{
						tPathInfo.ePathType = ptPath->eType;
						hTarget = ptPath->hTarget;
						fTargetLifted = FALSE;
						PathClearCollisionByType(hUnit, FALSE);
						if (hTarget != NULL && UnitGetSizeX(hTarget) != 0 && (ptPath->dwFlags & 2048))
							fTargetLifted = PathClearCollisionByType(hTarget, FALSE);

						fFindPath = TRUE;
						if ((ptPath->dwFlags & 4096) && CollisnTestPatternAny(tPathInfo.hRoomStart, tPathInfo.tTargetCoord.wX, tPathInfo.tTargetCoord.wY, ptPath->dwCollisionPattern, ptPath->dwCollisionTestMask))
							fFindPath = PathFindFreeTarget(&tPathInfo);
						ptPath->tEndCoord.wX = tPathInfo.tTargetCoord.wX;
						ptPath->dwStepIndex = 0;
						ptPath->tEndCoord.wY = tPathInfo.tTargetCoord.wY;
						ptPath->dwNumSteps = 0;
						if (fFindPath)
						{
							ptPath->dwStepIndex = 0;
#line 885
							D2ASSERTCODE(scpfnPathFunction[tPathInfo.ePathType]);
							ptPath->dwNumSteps = scpfnPathFunction[tPathInfo.ePathType](&tPathInfo);
						}
						else
						{
							ptPath->dwStepIndex = 0;
							ptPath->dwNumSteps = 0;
						}
#line 896
						D2ASSERT(COORD_TEST_EQUAL(tPathInfo.tStartCoord, tStart));
						if (fTargetLifted)
							PathSetCollisionByType(ptPath->hTarget);
						PathSetCollisionByType(hUnit);
						if (ptPath->dwNumSteps == 0)
						{
							ptPath->dwFlags &= ~32;
							return 0;
						}

						StepAimAtStep(ptPath, TRUE, TRUE);
						if (ptPath->dwStepIndex < ptPath->dwNumSteps)
						{
							PathTestStepsInRoom(ptPath);
							ptPath->dwRecalcCounter = 0;
							ptPath->wKeptTargetX = ptPath->tTargetCoord.wX;
							ptPath->wKeptTargetY = ptPath->tTargetCoord.wY;
							if (!(ptPath->dwFlags & 16) && ptPath->hTarget == NULL)
							{
								ptPath->tTargetCoord.wX = ptPath->atSteps[ptPath->dwNumSteps - 1].wX;
								ptPath->tTargetCoord.wY = ptPath->atSteps[ptPath->dwNumSteps - 1].wY;
							}
							PathSetMoving(ptPath, ptPath->dwNumSteps);
							return ptPath->dwNumSteps;
						}
					}
				}
			}
		}
	}
	ptPath->dwStepIndex = 0;
	ptPath->dwNumSteps = 0;
	ptPath->dwFlags &= ~32;
	return 0;
}

/* STAND-IN: dead function (1.14d has it without a caller): 00648430 */
void __fastcall PathNothingFifth(void)
{
}

void __fastcall PathNothingThird(void)
{
}

void __fastcall PathNothingFourth(void)
{
}

void __stdcall PathFreePool(struct D2POOLSYSTEM *pPool, void *p)
{
#line 976
	D2FREEPOOL(pPool, p);
}

DWORD __stdcall PathGetCollisionPatternOfClass(int nClass)
{
	PTMONSTATS2TXT ptRec;
	int nPattern;
	int nSize;
	DWORD dwFlags;

	ptRec = MonStats2GetRec(nClass);
	if (ptRec == NULL)
		return 1;
	nSize = ptRec->SizeX;
	if (nSize < 0 || nSize >= 4)
		return 1;
	nPattern = sgcadwPathField48[nSize];
	dwFlags = ptRec->abFlags[MONSTATS_FLAG_npc >> 3];
	if (((dwFlags & gdwBitMasks[MONSTATS_FLAG_npc & 7]) || (dwFlags & gdwBitMasks[MONSTATS_FLAG_inTown & 7])) && !(dwFlags & gdwBitMasks[MONSTATS_FLAG_interact & 7]))
	{
		switch (nPattern)
		{
		case 1:
			nPattern = 3;
			break;
		case 2:
			nPattern = 4;
			break;
		}
	}
	return nPattern;
}

DWORD __stdcall PathGetCollisionPattern(HUNIT hUnit, int nUnitSize)
{
	int nPattern;

	if (nUnitSize < 0 || nUnitSize >= 4)
		return 1;
	nPattern = sgcadwPathField48[nUnitSize];
	if (UnitGetType(hUnit) == UNIT_MONSTER && MonsterRegionMayEnterTown(hUnit) && !MonStatsTestFlag(MonStatsGetRec(UnitGetClass(hUnit)), MONSTATS_FLAG_interact))
	{
		switch (nPattern)
		{
		case 1:
			nPattern = 3;
			break;
		case 2:
			nPattern = 4;
			break;
		}
	}
	return nPattern;
}

static __inline int PathMonsterBaseClass(HUNIT hUnit)
{
	PTMONSTATS ptRec;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return -1;
	ptRec = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptRec != NULL)
		return ptRec->nBaseId;
	return UnitGetClass(hUnit);
}

static __inline DWORD PathMonsterTestMask(HUNIT hUnit)
{
	PTMONSTATS ptRec;

	ptRec = MonStatsGetRec(UnitGetClass(hUnit));
	if (gdwBitMasks[MONSTATS_FLAG_flying & 7] & ptRec->abFlags[MONSTATS_FLAG_flying >> 3])
		return 6148;
	if (ptRec->abFlags[MONSTATS_FLAG_opendoors >> 3] & (BYTE)gdwBitMasks[MONSTATS_FLAG_opendoors & 7])
		return 13313;
	return 15361;
}

void __stdcall PathResetCollisionPattern(HUNIT hUnit)
{
	PTPATH ptPath;

	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return;
	if (UnitGetPathRoom(hUnit))
	{
		PathClearCollisionByType(hUnit, TRUE);
		hUnit->ptPath->dwCollisionPattern = PathGetCollisionPattern(hUnit, ptPath->dwUnitSize);
		PathSetCollisionByType(hUnit);
	}
	else
		hUnit->ptPath->dwCollisionPattern = PathGetCollisionPattern(hUnit, ptPath->dwUnitSize);
}

void __stdcall PathCreate(struct D2POOLSYSTEM *pPool, PTGAMEROOM hRoom, DWORD dwX, DWORD dwY, HUNIT hUnit, BOOL fFlag)
{
	PTPATH ptPath;
	int nBase;
	int nX, nY;

#line 1098
	ptPath = (PTPATH)D2ALLOCPOOL(pPool, sizeof(PATH));
	memset(ptPath, 0, sizeof(PATH));
	hUnit->ptPath = ptPath;
	ptPath->hUnit = hUnit;
	ptPath->dwUnitSize = UnitGetSizeX(hUnit);
	ptPath->dwCollisionPattern = PathGetCollisionPattern(hUnit, ptPath->dwUnitSize);
	ptPath->dwVelocity = 2048;
	ptPath->tGameCoord.dwX = (dwX << 16) + 32768;
	ptPath->hRoom = hRoom;
	ptPath->tGameCoord.dwY = (dwY << 16) + 32768;
	ptPath->bStopDist = 0;
	ptPath->nSteps = 1;
	ptPath->atSavedSteps[0].wX = (WORD)dwX;
	ptPath->atSavedSteps[0].wY = (WORD)dwY;

	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		ptPath->dwCollisionMask = 128;
		ptPath->dwCollisionTestMask = 7177;
		PathSetType(ptPath, 7);
		ptPath->bDistMax = MAXPATHLEN - 5;
		ptPath->bSearchReach = 70;
		break;

	case UNIT_MONSTER:
		ptPath->dwCollisionMask = 256;
		PathSetType(ptPath, PATH_TYPE_TOWARD);
		nBase = PathMonsterBaseClass(hUnit);
		switch (MonStatsCheckClass(nBase))
		{
		case 38:
			hUnit->ptPath->dwCollisionPattern = 5;
			ptPath->dwCollisionTestMask = 2052;
			ptPath->bDistMax = 14;
			break;
		default:
			ptPath->dwCollisionTestMask = PathMonsterTestMask(hUnit);
			ptPath->bDistMax = 14;
			break;
		}
		break;

	case UNIT_MISSILE:
		ptPath->dwCollisionMask = 0;
		ptPath->dwCollisionTestMask = 0;
		PathSetType(ptPath, PATH_TYPE_MISSILE);
		break;
	}

	if (hRoom)
	{
		PathSetCollisionByType(hUnit);
		AddUnitToRoom(hUnit, ptPath->hRoom);
	}

	nX = ptPath->tGameCoord.dwX >> 11;
	nY = ptPath->tGameCoord.dwY >> 11;
	DungeonCalcScaledSubtileToScreen(&nX, &nY);
	ptPath->tRoomTileCoord.dwX = nX;
	ptPath->tRoomTileCoord.dwY = nY;
	if (fFlag)
		ptPath->dwFlags |= 16;
}

void __fastcall PathSetFacing(PTPATH ptPath, BYTE bDir)
{
	bDir &= 63;
	switch (UnitGetType(ptPath->hUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
		ptPath->bFacing = bDir;
		return;
	case UNIT_MISSILE:
		if (!(ptPath->dwFlags & 64))
			ptPath->bFacing = bDir;
		return;
	default:
		if (bDir == ptPath->bTargetFacing)
			return;
		ptPath->bTargetFacing = bDir;
		ptPath->bTurnRate = (BYTE)sgcadwPathTurnRate[(BYTE)(bDir - ptPath->bFacing) & 63];
		return;
	}
}

void __stdcall PathStepFacing(PTPATH ptPath)
{
	BYTE bCur, bTarget, bRate, bNext, bDelta;

	bCur = ptPath->bFacing;
	bTarget = ptPath->bTargetFacing;
	if (bCur == bTarget)
		return;
	if (ptPath->dwFlags & 64)
		return;

	bRate = ptPath->bTurnRate;
	bNext = (BYTE)((bRate + bCur) & 63);
	ptPath->bFacing = bNext;
	bDelta = (BYTE)((bNext - bTarget) & 63);
	if (bDelta > 31 && bRate > 63)
		ptPath->bFacing = bTarget;
	else if (bDelta < 31 && bRate < 63)
		ptPath->bFacing = bTarget;
}

void __stdcall PathTurnToSquare(PTPATH ptPath, DWORD nX, DWORD nY, BOOL fImmediate)
{
	struct GAMECOORD tTo;
	BYTE bDir;

	if (ptPath == NULL)
		return;
	tTo.dwX = (nX << 16) + 32768;
	tTo.dwY = (nY << 16) + 32768;
	bDir = (BYTE)StepGetDirection(ptPath->tGameCoord, tTo);
	if (fImmediate)
		PathSetFacingImmediate(ptPath, bDir);
	else
		PathSetFacing(ptPath, bDir);
}

void __stdcall PathClearIfExists(HUNIT hUnit)
{
	if (hUnit->ptPath != NULL)
		PathClearCollisionByType(hUnit, TRUE);
}

void __stdcall PathReplaceCollisionMask(HUNIT hUnit, BOOL fForce)
{
	PTPATH ptPath = hUnit->ptPath;

	if (!fForce && UnitGetType(hUnit) == UNIT_MONSTER)
	{
		PathClearCollisionByType(hUnit, TRUE);
		hUnit->ptPath->dwCollisionPattern = 5;
		PathSetCollisionMask(ptPath, 32768);
		PathSetCollisionByType(hUnit);
	}
	else
	{
		if (ptPath != NULL)
			PathClearCollisionByType(hUnit, TRUE);
		CollisnSetArea(ptPath->hRoom, ptPath->tGameCoord.dwX >> 16, ptPath->tGameCoord.dwY >> 16, 3, 3, 32768);
	}

	StepSnapToSquare(ptPath);
}

void __stdcall PathRestoreCollisionMask(HUNIT hUnit, BOOL fSkip)
{
	PTPATH ptPath;
	DWORD dwCollisionPattern;
	int nBase;

	if (fSkip)
		return;
#line 1337
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	ptPath = hUnit->ptPath;
	if (ptPath == NULL || ptPath->dwCollisionMask != 32768)
		return;
	dwCollisionPattern = PathGetCollisionPattern(hUnit, UnitGetSizeX(hUnit));
	nBase = PathMonsterBaseClass(hUnit);
	if (nBase >= 0 && nBase < sgptDataTables->nMonsterStats)
	{
		switch (nBase)
		{
		case 38:
		case 157:
		case 158:
		case 319:
			dwCollisionPattern = 5;
			break;
		}
	}
	if (UnitGetPathRoom(hUnit))
	{
		PathClearCollisionByType(hUnit, TRUE);
		hUnit->ptPath->dwCollisionPattern = dwCollisionPattern;
		PathSetCollisionMask(ptPath, 256);
		PathSetCollisionByType(hUnit);
	}
	else
	{
		hUnit->ptPath->dwCollisionPattern = dwCollisionPattern;
		PathSetCollisionMask(ptPath, 256);
	}
}

void __stdcall PathSetVelocity(PTPATH ptPath, DWORD dwValue, char *pszFile, int nLine)
{
	if (ptPath == NULL)
	{
		ErrorManagerLog("PathSetVelocity passed NULL hPath from FILE:%s  LINE:%d", pszFile, nLine);
		return;
	}
	if (dwValue != (DWORD)ptPath->dwVelocity)
		ptPath->dwRecalcCounter = 15;
	ptPath->dwVelocity = dwValue;
	ptPath->dwMaxVelocity = dwValue;
}

DWORD __stdcall PathGetVelocity(PTPATH ptPath)
{
	return ptPath->dwVelocity;
}

void __stdcall PathSetMaxVelocity(PTPATH ptPath, DWORD dwValue)
{
	ptPath->dwMaxVelocity = dwValue;
}

DWORD __stdcall PathGetMaxVelocity(PTPATH ptPath)
{
	return ptPath->dwMaxVelocity;
}

void __stdcall PathSetAccel(PTPATH ptPath, DWORD dwValue)
{
	ptPath->dwAccel = dwValue;
}

DWORD __stdcall PathGetAccel(PTPATH ptPath)
{
	return ptPath->dwAccel;
}

void __stdcall PathClearSteps(PTPATH ptPath)
{
	ptPath->dwNumSteps = 0;
	ptPath->dwFlags &= ~32;
}

void __stdcall PathSetMoving(PTPATH ptPath, BOOL fSet)
{
	if (fSet)
		ptPath->dwFlags |= 32;
	else
		ptPath->dwFlags &= ~32;
}

DWORD __stdcall PathTestMoving(PTPATH ptPath)
{
	return ptPath->dwFlags & 32;
}

DWORD __stdcall PathGetStepCount(PTPATH ptPath)
{
	return ptPath->dwNumSteps;
}

void __stdcall PathSetStepCount(PTPATH ptPath, int nSteps)
{
	ptPath->dwNumSteps = nSteps > MAXPATHLEN - 1 ? MAXPATHLEN - 1 : nSteps;
}

DWORD __stdcall PathGetStepIndex(PTPATH ptPath)
{
	return ptPath->dwStepIndex;
}

DWORD __stdcall PathGetSteps(PTPATH ptPath, struct TARGETCOORD **ppSteps)
{
	*ppSteps = ptPath->atSteps;
	return ptPath->dwNumSteps;
}

BYTE __stdcall PathGetFacing(PTPATH ptPath)
{
	if (ptPath == NULL)
		return 0;
	return ptPath->bFacing;
}

BYTE __stdcall PathGetTargetFacing(PTPATH ptPath)
{
	return ptPath->bTargetFacing;
}

void __stdcall PathSetFacingSmoothed(PTPATH ptPath, BYTE bDir)
{
	BYTE bDelta;

#line 1639
	D2ASSERT(bDir < 64);
	bDir &= 63;
	switch (UnitGetType(ptPath->hUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
		ptPath->bFacing = bDir;
		return;
	case UNIT_MISSILE:
		if (ptPath->dwFlags & 64)
			return;
		ptPath->bFacing = bDir;
		return;
	}

	if (bDir == ptPath->bTargetFacing)
		return;

	bDelta = (BYTE)((bDir - ptPath->bFacing) & 63);
	ptPath->bTargetFacing = bDir;
	ptPath->bTurnRate = (BYTE)sgcadwPathTurnRate[bDelta];
}

void __stdcall PathSetFacingImmediate(PTPATH ptPath, BYTE bDir)
{
	if (ptPath == NULL)
		return;
	bDir &= 63;
	ptPath->bFacing = bDir;
	ptPath->bTargetFacing = bDir;
}

DWORD __stdcall PathGetGameX(PTPATH hPath)
{
	DWORD dwX;

#line 1671
	D2ASSERT(hPath != NULL);
	dwX = HIWORD(hPath->tGameCoord.dwX);
	return dwX;
}

DWORD __stdcall PathGetGameY(PTPATH hPath)
{
	DWORD dwY;

#line 1682
	D2ASSERT(hPath != NULL);
	dwY = HIWORD(hPath->tGameCoord.dwY);
	return dwY;
}

DWORD __stdcall PathGetRawX(PTPATH hPath)
{
#line 1693
	D2ASSERT(hPath != NULL);
	return hPath->tGameCoord.dwX;
}

DWORD __stdcall PathGetRawY(PTPATH hPath)
{
#line 1704
	D2ASSERT(hPath != NULL);
	return hPath->tGameCoord.dwY;
}

void __stdcall PathSetRawX(PTPATH ptPath, DWORD dwValue)
{
	ptPath->tGameCoord.dwX = dwValue;
}

void __stdcall PathSetRawY(PTPATH ptPath, DWORD dwValue)
{
	ptPath->tGameCoord.dwY = dwValue;
}

DWORD __stdcall PathGetScreenX(PTPATH ptPath)
{
	return ptPath->tRoomTileCoord.dwX;
}

DWORD __stdcall PathGetScreenY(PTPATH ptPath)
{
	return ptPath->tRoomTileCoord.dwY;
}

void __fastcall PathSetScreenX(PTPATH ptPath, DWORD dwValue)
{
	ptPath->tRoomTileCoord.dwX = dwValue;
}

void __fastcall PathSetScreenY(PTPATH ptPath, DWORD dwValue)
{
	ptPath->tRoomTileCoord.dwY = dwValue;
}

DWORD __stdcall PathGetTargetX(PTPATH ptPath)
{
	return ptPath->tTargetCoord.wX;
}

DWORD __stdcall PathGetTargetY(PTPATH ptPath)
{
	return ptPath->tTargetCoord.wY;
}

DWORD __stdcall PathGetEndX(PTPATH ptPath)
{
	return ptPath->tEndCoord.wX;
}

DWORD __stdcall PathGetEndY(PTPATH ptPath)
{
	return ptPath->tEndCoord.wY;
}

DWORD __stdcall PathGetStepX(PTPATH ptPath)
{
	if (ptPath->dwNumSteps)
		return ptPath->atSteps[ptPath->dwNumSteps - 1].wX;
	return 0;
}

DWORD __stdcall PathGetStepY(PTPATH ptPath)
{
	if (ptPath->dwNumSteps != 0) {
		return ptPath->atSteps[ptPath->dwNumSteps - 1].wY; }
	return 0;
}

PTGAMEROOM __stdcall PathGetRoom(PTPATH ptPath)
{
	return ptPath->hRoom;
}

void __stdcall PathSetRoom(PTPATH ptPath, PTGAMEROOM hRoom)
{
	ptPath->hRoom = hRoom;
}

PTGAMEROOM __stdcall PathGetPrevRoom(PTPATH ptPath)
{
	return ptPath->hPrevRoom;
}

void __stdcall PathClearPrevRoom(PTPATH ptPath)
{
	ptPath->hPrevRoom = NULL;
}

void __stdcall PathSetTargetCoord(PTPATH ptPath, int nX, int nY)
{
	if (ptPath == NULL)
		return;
	ptPath->tTargetCoord.wX = nX;
	ptPath->tTargetCoord.wY = nY;
	ptPath->hTarget = NULL;
}

void __stdcall PathSetTargetFromScreen(PTPATH ptPath, int nX, int nY)
{
	EnvScreenToTilePairRaw(&nX, &nY);
	nX >>= 11;
	nY >>= 11;
	ptPath->tTargetCoord.wX = (WORD)nX;
	ptPath->tTargetCoord.wY = (WORD)nY;
}

DWORD __stdcall PathTestLeftRoom(PTPATH ptPath)
{
	return ptPath->dwFlags & 2;
}

void __stdcall PathSetLeftRoom(PTPATH ptPath, BOOL fSet)
{
	if (fSet)
		ptPath->dwFlags |= 2;
	else
		ptPath->dwFlags &= ~2;
}

void __stdcall PathSetCollisionTracking(PTPATH ptPath, BOOL fSet)
{
	if (fSet)
		ptPath->dwFlags |= 4;
	else
		ptPath->dwFlags &= ~4;
}

DWORD __stdcall PathTestCollisionTracking(PTPATH ptPath)
{
	return ptPath->dwFlags & 4;
}

void __stdcall PathSetTarget(PTPATH ptPath, HUNIT hTarget)
{
	ptPath->hTarget = hTarget;
	if (hTarget != NULL)
	{
		ptPath->dwTargetType = UnitGetType(hTarget);
		ptPath->dwTargetId = UnitGetId(hTarget);
	}
}

void __stdcall PathGetTargetSnapshot(PTPATH ptPath, DWORD *pdwTargetType, DWORD *pdwTargetId)
{
#line 1973
	D2ASSERT(ptPath->hTarget);

	*pdwTargetType = ptPath->dwTargetType;
	*pdwTargetId = ptPath->dwTargetId;
}

HUNIT __stdcall PathGetTarget(PTPATH ptPath)
{
	if (ptPath == NULL)
		return NULL;
	return ptPath->hTarget;
}

DWORD __stdcall PathGetCollisionMask(PTPATH ptPath)
{
	if (ptPath == NULL)
		return 65535;
	return ptPath->dwCollisionMask;
}

void __stdcall PathSetCollisionMask(PTPATH ptPath, DWORD dwValue)
{
	struct TARGETCOORD tSquare;

	tSquare.wX = ptPath->tGameCoord.dwX >> 16;
	tSquare.wY = ptPath->tGameCoord.dwY >> 16;
	if (ptPath->hRoom != NULL)
	{
		if (UnitGetType(ptPath->hUnit) == UNIT_MISSILE)
			CollisnClearSize(ptPath->hRoom, tSquare.wX, tSquare.wY, ptPath->dwUnitSize, ptPath->dwCollisionMask);
		else
			CollisnClearPattern(ptPath->hRoom, tSquare.wX, tSquare.wY, ptPath->dwCollisionPattern, ptPath->dwCollisionMask);
	}
	ptPath->dwCollisionMask = dwValue;

	if (ptPath->hRoom != NULL)
	{
		if (UnitGetType(ptPath->hUnit) == UNIT_MISSILE)
			CollisnSetSize(ptPath->hRoom, tSquare.wX, tSquare.wY, ptPath->dwUnitSize, dwValue);
		else
			CollisnSetPattern(ptPath->hRoom, tSquare.wX, tSquare.wY, ptPath->dwCollisionPattern, dwValue);
	}
}

DWORD __stdcall PathGetCollisionTestMask(PTPATH ptPath)
{
	return ptPath->dwCollisionTestMask;
}

void __stdcall PathSetCollisionTestMask(PTPATH ptPath, DWORD dwValue)
{
	ptPath->dwCollisionTestMask = dwValue;
}

void __stdcall PathSetType(PTPATH ptPath, DWORD eType)
{
	DWORD dwTypeFlags;

#line 2134
	D2ASSERT(!(UnitGetType(ptPath->hUnit) == UNIT_PLAYER && eType == PATH_TYPE_TOWARD));

	dwTypeFlags = sgcadwPathTypeFlags[eType];

	if ((dwTypeFlags & 8192) && !(ptPath->dwFlags & 16384))
		ptPath->ePrevType = ptPath->eType;
	if ((dwTypeFlags & 32768) && !(ptPath->dwFlags & 65536))
		ptPath->dwSavedVelocity = ptPath->dwVelocity;

	ptPath->eType = eType;
	ptPath->dwFlags = (ptPath->dwFlags & 0xFFF800FF) | dwTypeFlags;
	ptPath->nTurn = sgcadwPathTypeInit[eType];

#line 2150
	D2ASSERT(ptPath->ePrevType != PATH_TYPE_KNOCKBACK_CLIENT);

#line 2151
	D2ASSERT(ptPath->ePrevType != PATH_TYPE_KNOCKBACK_SERVER);

#line 2152
	D2ASSERT((ptPath->eType != PATH_TYPE_MISSILE) || ( ptPath->bDistMax < MAXPATHLEN ));
}

void __stdcall PathRestoreType(PTPATH ptPath)
{
	HUNIT hUnit;

	hUnit = ptPath->hUnit;
#line 2163
	D2ASSERT(hUnit);

	if (ptPath->dwFlags & 32768)
		ptPath->dwVelocity = ptPath->dwSavedVelocity;

	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		PathSetType(ptPath, 7);
		return;
	}

	if (ptPath->dwFlags & 8192)
		PathSetType(ptPath, ptPath->ePrevType);
}

DWORD __stdcall PathGetType(PTPATH ptPath)
{
	return ptPath->eType;
}

void __stdcall PathSetSquareCountdown(PTPATH ptPath, BYTE bValue)
{
	ptPath->bDistLeft = bValue;
}

BYTE __stdcall PathGetSquareCountdown(PTPATH ptPath)
{
	return ptPath->bDistLeft;
}

static __inline int PathMin(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

void __stdcall PathSetDistMax(PTPATH ptPath, BYTE bDist)
{
	if (ptPath == NULL)
		return;
	bDist = PathMin(bDist, MAXPATHLEN - 1);
	ptPath->bDistMax = bDist;
	ptPath->bDistLeft = bDist;
}

BYTE __stdcall PathGetDistMax(PTPATH ptPath)
{
	return ptPath->bDistMax;
}

WORD __stdcall PathGetLineOfSight(PTPATH ptPath)
{
	if (ptPath->dwVelocity == 0)
	{
		ptPath->wLastCollision = CollisnTestSize(ptPath->hRoom, ptPath->tGameCoord.dwX >> 16, ptPath->tGameCoord.dwY >> 16, ptPath->dwUnitSize, 32767);
	}
	return ptPath->wLastCollision;
}

WORD __stdcall PathGetCachedCollision(PTPATH ptPath)
{
	return ptPath->wLastCollision;
}

void __stdcall PathSetSearchReach(PTPATH ptPath, BYTE bValue)
{
#line 2269
	D2ASSERT(ptPath->eType == PATH_TYPE_IDASTAR);

	ptPath->bSearchReach = bValue;
}

DWORD __stdcall PathGetSavedSteps(PTPATH ptPath, struct TARGETCOORD **ppSteps2)
{
#line 2281
	D2ASSERT(PATH_TEST_FLAG(ptPath, PATH_SAVE_STEPS_MASK ));

	*ppSteps2 = &ptPath->atSavedSteps[0];
	return ptPath->nSteps;
}

DWORD __stdcall PathGetSavedStepX(PTPATH ptPath)
{
	DWORD nCount;

#line 2295
	D2ASSERT(PATH_TEST_FLAG(ptPath, PATH_SAVE_STEPS_MASK ));

	nCount = ptPath->nSteps;
	if (nCount)
		return ptPath->atSavedSteps[nCount - 1].wX;
	return 0;
}

DWORD __stdcall PathGetSavedStepY(PTPATH ptPath)
{
	DWORD nCount;

#line 2310
	D2ASSERT(PATH_TEST_FLAG(ptPath, PATH_SAVE_STEPS_MASK ));

	nCount = ptPath->nSteps;
	if (nCount != 0) {
		return ptPath->atSavedSteps[nCount - 1].wY; }
	return 0;
}

void __stdcall PathSetFacingFree(PTPATH ptPath, BOOL fFree)
{
	if (ptPath == NULL)
		return;
	if (!fFree)
		ptPath->dwFlags |= 64;
	else
		ptPath->dwFlags &= ~64;
}

void __stdcall PathClearKeptTarget(PTPATH ptPath)
{
	ptPath->wKeptTargetX = 0;
	ptPath->wKeptTargetY = 0;
}

void __stdcall PathSetStopDistance(PTPATH ptPath, BYTE bValue)
{
	if (ptPath == NULL)
		return;
	if (bValue > 0 && bValue < 20)
		ptPath->bStopDist = (BYTE)(bValue - 1);
	else
		ptPath->bStopDist = 0;
}

BYTE __stdcall PathGetStopDistance(PTPATH ptPath)
{
	return (BYTE)(ptPath->bStopDist + 1);
}

void __stdcall PathSetTargetOffset(PTPATH ptPath, BYTE bValue67, BYTE bValue68)
{
	ptPath->field_67 = bValue67;
	ptPath->bTargetOffset = bValue68;
}

void __stdcall PathSetRecalcBudget(PTPATH ptPath, int nDist)
{
#line 2394
	D2ASSERT(nDist >= 0 && nDist <= 255);

	ptPath->bRecalcDist = (BYTE)nDist;
}

DWORD __stdcall PathGetRecalcBudget(PTPATH ptPath)
{
	return ptPath->bRecalcDist;
}

void __stdcall PathAddRecalcBudget(PTPATH ptPath, int nDelta)
{
	int nNew = ptPath->bRecalcDist + nDelta;

	if (nNew < 0)
		ptPath->bRecalcDist = 0;
	else if (nNew > 255)
		ptPath->bRecalcDist = 255;
	else
		ptPath->bRecalcDist = (BYTE)nNew;
}

DWORD __stdcall PathGetCollisionPatternByUnit(HUNIT hUnit)
{
	return hUnit->ptPath->dwCollisionPattern;
}

void __stdcall PathSetCollisionPatternByUnit(HUNIT hUnit, DWORD dwValue)
{
	hUnit->ptPath->dwCollisionPattern = dwValue;
}

void __stdcall PathUnitSetPeriodicRecalc(HUNIT hUnit, BOOL fSet)
{
	PTPATH ptPath;

	ptPath = hUnit->ptPath;
#line 2455
	D2ASSERT(ptPath);

	if (fSet)
		hUnit->dwFlags |= 8192;
	else
		hUnit->dwFlags &= 0xFFFFDFFF;

	ptPath->dwRecalcCounter = 0;
}

static __inline DWORD UnitTestFlag0Bit(HUNIT hUnit, int nBit)
{
	if (hUnit == NULL)
		return 0;
	return (hUnit->dwFlags0 >> nBit) & 1;
}

static __inline DWORD UnitTestFlagBit(HUNIT hUnit, int nBit)
{
	if (hUnit == NULL)
		return 0;
	return (hUnit->dwFlags >> nBit) & 1;
}

void __stdcall PathUnitPeriodicRecalc(HUNIT hUnit)
{
	PTPATH ptPath;

	if (hUnit == NULL || UnitTestFlag0Bit(hUnit, 21) || !UnitTestFlagBit(hUnit, 13))
		return;

	ptPath = hUnit->ptPath;
#line 2474
	D2ASSERT(ptPath);

	ptPath->dwRecalcCounter++;
	if ((int)ptPath->dwRecalcCounter <= 1)
		return;

	ptPath->dwRecalcCounter = 0;
	if (StepUnitTestAtTarget(hUnit))
		return;

	if (StepUnitRecalcPath(hUnit, PathGetTarget(hUnit->ptPath) != NULL))
		UnitSetMode(hUnit, 2);
}

int __stdcall PathDistanceSquared(int nX1, int nY1, int nX2, int nY2)
{
	int nDX = nX2 - nX1;
	int nDY = nY2 - nY1;

	return nDX * nDX + nDY * nDY;
}

void __stdcall PathFreeIfSet(HUNIT hUnit)
{
	if (hUnit != NULL)
		PathSetCollisionByType(hUnit);
}

BOOL __stdcall PathTestHasMoreSteps(HUNIT hUnit)
{
	PTPATH ptPath;

	if (hUnit == NULL)
		return FALSE;
	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return FALSE;
	return ptPath->dwStepIndex < ptPath->dwNumSteps;
}
