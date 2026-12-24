/* The statement logic of StepCalcVector, StepSetRoom, StepFindRoom, StepResetState, StepSetVelocity, StepCheckTarget, StepUnitWalk, StepPlace, StepGetMoving, StepSetCoord, StepTestUnitMoves and StepWalkSquares follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\PATH\\Step.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "PathLocal.h"
#include "../UNITS/UnitsLocal.h"
#include "../MinMax.h"

#define STEP_ARRAY_LENGTH	128
#define PATH_MISSILE_MASK	262144
#define FRACTIONAL_TO_GAMESQUARE(dwFixed)	((WORD)((dwFixed) >> 16))
#define DungeonFindRoomGame(hRoom, nX, nY) PathFindRoom(hRoom, nX, nY)
#define COORD_TEST_EQUAL(tA, tB)	((tA).wX == (tB).wX && (tA).wY == (tB).wY)

static const struct GAMECOORD sgctZeroPathCoord = { 0, 0 };

static const struct TARGETCOORD sgctZeroGameCoord = { 0, 0 };

static const struct PATHVECTOR sgctZeroStepVector = { 0, 0 };

static const int sgcanStepDirections[STEP_ARRAY_LENGTH * 3] =
{
	0, 4096, 0,  32, 4095, 0,  64, 4095, 0,  96, 4094, 0,  128, 4093, 0,  161, 4092, 0,
	193, 4091, 0,  225, 4089, 0,  257, 4087, 0,  289, 4085, 0,  321, 4083, 0,  353, 4080, 0,
	385, 4077, 0,  417, 4074, 1,  448, 4071, 1,  480, 4067, 1,  511, 4063, 1,  543, 4059, 1,
	574, 4055, 1,  606, 4050, 1,  637, 4046, 1,  668, 4041, 1,  699, 4035, 1,  729, 4030, 1,
	760, 4024, 1,  791, 4018, 1,  821, 4012, 2,  851, 4006, 2,  881, 3999, 2,  911, 3993, 2,
	941, 3986, 2,  971, 3979, 2,  1000, 3971, 2,  1030, 3964, 2,  1059, 3956, 2,  1088, 3948, 2,
	1117, 3940, 2,  1145, 3932, 2,  1174, 3924, 2,  1202, 3915, 3,  1230, 3906, 3,  1258, 3897, 3,
	1286, 3888, 3,  1313, 3879, 3,  1340, 3870, 3,  1368, 3860, 3,  1394, 3851, 3,  1421, 3841, 3,
	1448, 3831, 3,  1474, 3821, 3,  1500, 3811, 3,  1526, 3800, 3,  1552, 3790, 3,  1577, 3780, 4,
	1602, 3769, 4,  1627, 3758, 4,  1652, 3747, 4,  1677, 3736, 4,  1701, 3725, 4,  1725, 3714, 4,
	1749, 3703, 4,  1773, 3692, 4,  1796, 3680, 4,  1820, 3669, 4,  1843, 3657, 4,  1866, 3646, 4,
	1888, 3634, 4,  1911, 3622, 4,  1933, 3610, 5,  1955, 3599, 5,  1977, 3587, 5,  1998, 3575, 5,
	2020, 3563, 5,  2041, 3551, 5,  2062, 3539, 5,  2082, 3526, 5,  2103, 3514, 5,  2123, 3502, 5,
	2143, 3490, 5,  2163, 3478, 5,  2183, 3465, 5,  2202, 3453, 5,  2221, 3441, 5,  2240, 3428, 5,
	2259, 3416, 5,  2278, 3403, 6,  2296, 3391, 6,  2314, 3379, 6,  2332, 3366, 6,  2350, 3354, 6,
	2368, 3341, 6,  2385, 3329, 6,  2402, 3317, 6,  2419, 3304, 6,  2436, 3292, 6,  2453, 3279, 6,
	2469, 3267, 6,  2486, 3255, 6,  2502, 3242, 6,  2518, 3230, 6,  2533, 3218, 6,  2549, 3205, 6,
	2564, 3193, 6,  2580, 3181, 6,  2595, 3169, 6,  2609, 3156, 7,  2624, 3144, 7,  2639, 3132, 7,
	2653, 3120, 7,  2667, 3108, 7,  2681, 3096, 7,  2695, 3084, 7,  2709, 3072, 7,  2722, 3060, 7,
	2736, 3048, 7,  2749, 3036, 7,  2762, 3024, 7,  2775, 3012, 7,  2788, 3000, 7,  2800, 2988, 7,
	2813, 2977, 7,  2825, 2965, 7,  2837, 2953, 7,  2849, 2942, 7,  2861, 2930, 7,  2873, 2919, 7,
	2884, 2907, 7,  2896, 2896, 7,
};

static BOOL __fastcall StepMove(PTPATH ptPath, struct GAMECOORD *ptNext, int *pnSaved);
static void __fastcall StepResetState(PTPATH ptPath);

void __stdcall StepLeaveRoom(PTPATH ptPath)
{
	ptPath->tGameCoord = sgctZeroPathCoord;
	ptPath->tRoomTileCoord = sgctZeroPathCoord;
	ptPath->dwNumSteps = 0;
	if (ptPath->hRoom != NULL)
	{
		ptPath->hPrevRoom = ptPath->hRoom;
		UnitRoomRemoveUnit(ptPath->hUnit);
		ptPath->dwFlags |= 2;
	}
}

static __inline void __fastcall StepSetRoom(PTPATH ptPath, GAMEROOM *hRoomDest)
{
	HUNIT hUnit;

	hUnit = ptPath->hUnit;
	ptPath->hPrevRoom = ptPath->hRoom;
	if (ptPath->hRoom != NULL)
		UnitRoomRemoveUnit(hUnit);
	ptPath->dwFlags |= 2;
	ptPath->hRoom = hRoomDest;
	if (hRoomDest != NULL)
	{
		AddUnitToRoom(hUnit, hRoomDest);
		UnitRoomAddToChangedList(hUnit);
	}
}

static void __fastcall StepFindRoom(PTPATH ptPath, GAMEROOM *hRoomHint)
{
	GAMEROOM *hRoom;
	GAMEROOM *hNew;
	WORD wX, wY;

	hRoom = ptPath->hRoom;
	wX = (WORD)(ptPath->tGameCoord.dwX >> 16);
	wY = (WORD)(ptPath->tGameCoord.dwY >> 16);
	if (hRoom != NULL && wX >= hRoom->tRect.nX && wX < hRoom->tRect.nX + hRoom->tRect.nWidth && wY >= hRoom->tRect.nY && wY < hRoom->tRect.nY + hRoom->tRect.nHeight)
		return;
	hNew = PathFindRoom(hRoom, wX, wY);
	if (hNew == NULL && hRoomHint != NULL)
		hNew = PathFindRoom(hRoomHint, wX, wY);
	if (hNew == NULL && (ptPath->dwFlags & PATH_MISSILE_MASK))
	{
		ptPath->dwNumSteps = 0;
		return;
	}
	StepSetRoom(ptPath, hNew);
}

static void __fastcall StepSetCoord(PTPATH ptPath, struct GAMECOORD tCoord, GAMEROOM *hRoomHint)
{
	int nX, nY;

	if (ptPath->dwFlags & PATH_MISSILE_MASK)
	{
		if (PathFindRoom(ptPath->hRoom, tCoord.dwX >> 16, tCoord.dwY >> 16) == NULL)
		{
			ptPath->dwNumSteps = 0;
			return;
		}
	}
	ptPath->tGameCoord = tCoord;
	nX = tCoord.dwX >> 11;
	nY = tCoord.dwY >> 11;
	DungeonCalcScaledSubtileToScreen(&nX, &nY);
	ptPath->tRoomTileCoord.dwX = nX;
	ptPath->tRoomTileCoord.dwY = nY;
	if (ptPath->hUnit != NULL && (ptPath->dwFlags & 1))
		StepFindRoom(ptPath, hRoomHint);
}

void __fastcall StepCalcVector(struct GAMECOORD tFrom, struct GAMECOORD tTo, int *pnVector, int *pnDir)
{
	DWORD dwXMin, dwXMax, dwYMin, dwYMax;
	DWORD dwSwap;
	BOOL fXGrows, fYGrows, fXMajor;
	int nIndex;
	int nRow;
	int nDir;

	if (tFrom.dwX <= tTo.dwX)
	{
		dwXMax = tTo.dwX;
		dwXMin = tFrom.dwX;
		fXGrows = TRUE;
	}
	else
	{
		dwXMax = tFrom.dwX;
		dwXMin = tTo.dwX;
		fXGrows = FALSE;
	}
	if (tFrom.dwY <= tTo.dwY)
	{
		dwYMax = tTo.dwY;
		dwYMin = tFrom.dwY;
		fYGrows = TRUE;
	}
	else
	{
		dwYMax = tFrom.dwY;
		dwYMin = tTo.dwY;
		fYGrows = FALSE;
	}

	if ((int)(dwXMax - dwXMin) <= (int)(dwYMax - dwYMin))
		fXMajor = FALSE;
	else
	{
		dwSwap = dwXMax;
		dwXMax = dwYMax;
		dwYMax = dwSwap;
		fXMajor = TRUE;
		dwSwap = dwXMin;
		dwXMin = dwYMin;
		dwYMin = dwSwap;
	}

	if (dwYMax - dwYMin != 0)
		nIndex = (int)((dwXMax - dwXMin) * 127) / (int)(dwYMax - dwYMin);
	else
		nIndex = 0;

	nRow = nIndex * 3;
	nDir = sgcanStepDirections[nRow + 2];
	if (fXMajor)
	{
		pnVector[1] = sgcanStepDirections[nRow];
		pnVector[0] = sgcanStepDirections[nRow + 1];
		nDir = (-1 - nDir) & 15;
	}
	else
	{
		pnVector[0] = sgcanStepDirections[nRow];
		pnVector[1] = sgcanStepDirections[nRow + 1];
	}
	if (!fYGrows)
	{
		pnVector[1] = -pnVector[1];
		nDir = (-1 - nDir) & 31;
	}
	if (fXGrows)
		nDir = (-1 - nDir) & 63;
	else
		pnVector[0] = -pnVector[0];
	*pnDir = (nDir + 8) & 63;
}

void __fastcall StepCalcSquareVector(struct TARGETCOORD tFrom, struct TARGETCOORD tTo, int *pnVector, int *pnDir)
{
	struct GAMECOORD tFromPos, tToPos;

	tFromPos.dwX = (tFrom.wX << 16) + 32768;
	tFromPos.dwY = (tFrom.wY << 16) + 32768;
	tToPos.dwX = (tTo.wX << 16) + 32768;
	tToPos.dwY = (tTo.wY << 16) + 32768;
	StepCalcVector(tFromPos, tToPos, pnVector, pnDir);
}

int __stdcall StepGetSquareDirection(DWORD nX1, DWORD nY1, DWORD nX2, DWORD nY2)
{
	int anVector[2];
	int nDir;
	struct GAMECOORD tFrom, tTo;

	tFrom.dwX = (nX1 << 16) + 32768;
	tFrom.dwY = (nY1 << 16) + 32768;
	tTo.dwX = (nX2 << 16) + 32768;
	tTo.dwY = (nY2 << 16) + 32768;
	StepCalcVector(tFrom, tTo, anVector, &nDir);
	return nDir;
}

int __stdcall StepGetDirection(struct GAMECOORD tFrom, struct GAMECOORD tTo)
{
	int anVector[2];
	int nDir;

	StepCalcVector(tFrom, tTo, anVector, &nDir);
	return nDir;
}

BOOL __fastcall StepAimAtStep(PTPATH ptPath, BOOL fFaceOnArrive, BOOL fFace)
{
	struct GAMECOORD tStep;
	int nVelX, nVelY;
	int anVector[2];
	int nDir;
	BOOL fArrives;

	tStep.dwX = (ptPath->atSteps[ptPath->dwStepIndex].wX << 16) + 32768;
	tStep.dwY = (ptPath->atSteps[ptPath->dwStepIndex].wY << 16) + 32768;
	while (tStep.dwX == ptPath->tGameCoord.dwX && tStep.dwY == ptPath->tGameCoord.dwY)
	{
		if (ptPath->dwStepIndex >= ptPath->dwNumSteps - 1)
		{
			ptPath->tStepVector = sgctZeroStepVector;
			ptPath->tVelocity = sgctZeroStepVector;
			ptPath->dwVelocity = 0;
			ptPath->dwStepIndex = ptPath->dwNumSteps;
			return TRUE;
		}
		ptPath->dwStepIndex++;
		tStep.dwX = (ptPath->atSteps[ptPath->dwStepIndex].wX << 16) + 32768;
		tStep.dwY = (ptPath->atSteps[ptPath->dwStepIndex].wY << 16) + 32768;
	}

	StepCalcVector(ptPath->tGameCoord, tStep, anVector, &nDir);
	memcpy(&ptPath->tStepVector, anVector, sizeof(anVector));
	if (ptPath->dwFlags & 512)
		nDir = (nDir - 32) & 63;
	nVelX = ptPath->dwVelocity * anVector[0] >> 8;
	nVelY = ptPath->dwVelocity * anVector[1] >> 8;
	ptPath->tVelocity.nX = nVelX;
	ptPath->tVelocity.nY = nVelY;
	if (FRACTIONAL_TO_GAMESQUARE(tStep.dwX) == FRACTIONAL_TO_GAMESQUARE(ptPath->tGameCoord.dwX + nVelX) && FRACTIONAL_TO_GAMESQUARE(tStep.dwY) == FRACTIONAL_TO_GAMESQUARE(ptPath->tGameCoord.dwY + nVelY))
		fArrives = TRUE;
	else
		fArrives = FALSE;
	if (fFace || (fArrives && fFaceOnArrive))
		PathSetFacing(ptPath, (BYTE)nDir);
	return fArrives;
}

DWORD __stdcall StepUnitRecalcPath(HUNIT ptUnit, DWORD dwHasTarget)
{
	PTPATH ptPath;
	DWORD dwResult;

	ptPath = ptUnit->ptPath;
	if (ptPath == NULL)
		return 0;

	if (!(ptPath->dwFlags & 16))
	{
		if (UnitGetType(ptUnit) == UNIT_MONSTER)
		{
			if (PathGetRecalcBudget(ptPath) == 0)
				return 0;
		}
		UnitRoomAddToChangedList(ptUnit);
		ptUnit->dwFlags0 |= 1;
		PathAddRecalcBudget(ptPath, -ptPath->dwStepIndex);
	}

	switch (ptPath->eType)
	{
	case 2:
	case 13:
	case 15:
		if (dwHasTarget != 0)
		{
			ptPath->eType = 13;
		}
		else
		{
			ptPath->eType = 2;
			ptPath->tTargetCoord = ptPath->tEndCoord;
		}

		dwResult = PathCompute(ptPath, ptUnit, FALSE);
		if (dwResult != 0)
			return dwResult;
		ptPath->eType = 15;
	}
	return PathCompute(ptPath, ptUnit, FALSE);
}

static __inline void StepSetVelocity(PTPATH ptPath, int nRate)
{
	int nScale;
	int nVelX, nVelY;

	if (nRate <= 0)
		nRate = 1024;
	if (ptPath->dwAccel != 0)
	{
		ptPath->nAccelCounter++;
		if (ptPath->nAccelCounter >= 5)
		{
			ptPath->dwVelocity += ptPath->dwAccel;
			if (ptPath->dwVelocity > ptPath->dwMaxVelocity)
			{
				ptPath->dwVelocity = ptPath->dwMaxVelocity;
				ptPath->dwAccel = 0;
			}
			else if (ptPath->dwVelocity < 0)
				ptPath->dwVelocity = 0;
			ptPath->nAccelCounter = 0;
		}
	}
	nScale = ptPath->dwVelocity * nRate >> 6;
	nVelX = ptPath->tStepVector.nX * nScale >> 12;
	nVelY = ptPath->tStepVector.nY * nScale >> 12;
	ptPath->tVelocity.nX = nVelX;
	ptPath->tVelocity.nY = nVelY;
}

static __inline BOOL StepCheckTarget(PTPATH ptPath)
{
	HUNIT hTarget;
	HUNIT hUnit;
	int eType;
	struct TARGETCOORD tCur;
	struct TARGETCOORD tTarget;

	switch (ptPath->eType)
	{
	case 5:
	case 6:
		if (ptPath->dwStepIndex >= ptPath->dwNumSteps)
			return TRUE;
		break;
	}
	hTarget = ptPath->hTarget;
	hUnit = ptPath->hUnit;
	if (hTarget == NULL)
	{
		if (ptPath->dwStepIndex >= ptPath->dwNumSteps)
		{
			tCur.wX = FRACTIONAL_TO_GAMESQUARE(ptPath->tGameCoord.dwX);
			tCur.wY = FRACTIONAL_TO_GAMESQUARE(ptPath->tGameCoord.dwY);
			if (!COORD_TEST_EQUAL(tCur, ptPath->tEndCoord))
				return StepUnitRecalcPath(hUnit, 0);
		}
		return TRUE;
	}
	if ((int)UnitCalcEdgeDistance(hTarget, hUnit) <= ptPath->bStopDist)
		return FALSE;
	tCur.wX = FRACTIONAL_TO_GAMESQUARE(ptPath->tGameCoord.dwX);
	tCur.wY = FRACTIONAL_TO_GAMESQUARE(ptPath->tGameCoord.dwY);
	PathUtilGetTargetCoord(&tTarget, ptPath);
	eType = UnitGetType(ptPath->hTarget);
	if (eType >= UNIT_PLAYER && eType <= UNIT_MONSTER)
	{
		int nDX, nDY;

		nDX = ptPath->wKeptTargetX - tTarget.wX;
		nDY = ptPath->wKeptTargetY - tTarget.wY;
		if (nDX < 0)
			nDX = -nDX;
		if (nDX > 5)
			return StepUnitRecalcPath(hUnit, 1);
		if (nDY < 0)
			nDY = -nDY;
		if (nDY > 5)
			return StepUnitRecalcPath(hUnit, 1);
	}
	if (ptPath->dwStepIndex >= ptPath->dwNumSteps && !COORD_TEST_EQUAL(ptPath->tEndCoord, tCur))
		return StepUnitRecalcPath(hUnit, 1);
	return TRUE;
}

BOOL __fastcall StepTestUnitMoves(HUNIT hUnit, PTPATH ptPath) /* FIT: external or static: no witness */
{
	DWORD eType;

	eType = 6;
	if (hUnit != NULL)
		eType = UnitGetType(hUnit);
	switch (eType)
	{
	case UNIT_MONSTER:
		if ((ptPath->dwFlags & 16) && !UnitReadFlag(hUnit, 2097152))
			return FALSE;
		break;
	case UNIT_PLAYER:
		if (!(ptPath->dwFlags & 16))
			return FALSE;
		break;
	}
	return TRUE;
}

PTPATH __fastcall StepGetMoving(HUNIT hUnit)
{
	PTPATH ptPath;

	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return NULL;
	ptPath->dwFlags &= ~8;
	if (ptPath->dwFlags & PATH_MISSILE_MASK)
		ptPath->wLastCollision = 0;
	if ((ptPath->dwFlags & 32) && ptPath->dwNumSteps > 0 && ptPath->dwVelocity != 0)
		return ptPath;
	StepResetState(ptPath);
	return NULL;
}

BOOL __stdcall StepUnitWalk(HUNIT hUnit, int nSpeed)
{
	PTPATH ptPath;
	struct GAMECOORD tNext;
	BOOL fMoves;

	ptPath = StepGetMoving(hUnit);
	if (ptPath == NULL)
		return FALSE;
	fMoves = StepTestUnitMoves(hUnit, ptPath);
	if (((ptPath->dwFlags & PATH_MISSILE_MASK) || StepCheckTarget(ptPath)) && ptPath->dwStepIndex < ptPath->dwNumSteps)
	{
		StepSetVelocity(ptPath, nSpeed);
		if (ptPath->tVelocity.nX != 0 || ptPath->tVelocity.nY != 0)
		{
			int nSaved;

			StepMove(ptPath, &tNext, &nSaved);
			StepSetCoord(ptPath, tNext, NULL);
			if (ptPath->eType != PATH_TYPE_MISSILE && ptPath->dwStepIndex < ptPath->dwNumSteps)
				StepAimAtStep(ptPath, TRUE, TRUE);
			if (ptPath->dwStepIndex < ptPath->dwNumSteps)
				return TRUE;
		}
	}
	StepResetState(ptPath);
	return FALSE;
}

struct STEPVECTOR
{
	int nX;
	int nY;
};

static __inline BOOL StepWalkSquares(PTPATH ptPath, int nMoveX, int nMoveY, struct GAMECOORD *ptNext, int *pnSaved)
{
	struct STEPVECTOR tStep;
	struct GAMECOORD tCurPos = { 0 };
	struct GAMECOORD tNextPos, tEndPos;
	struct TARGETCOORD tCur, tNext, tEnd;
	DWORD dwSaveSteps;
	DWORD dwMissile;
	DWORD dwTestPattern;

	ptPath->nSteps = 0;
	tStep.nX = nMoveX;
	tStep.nY = nMoveY;
	PathUtilClampStep(&tStep.nX, &tStep.nY);
	tCurPos = ptPath->tGameCoord;
	tCur.wX = (WORD)(tCurPos.dwX >> 16);
	tCur.wY = (WORD)(tCurPos.dwY >> 16);
	tEndPos.dwX = ptPath->tGameCoord.dwX + nMoveX;
	tEndPos.dwY = ptPath->tGameCoord.dwY + nMoveY;
	tEnd.wX = (WORD)(tEndPos.dwX >> 16);
	tEnd.wY = (WORD)(tEndPos.dwY >> 16);
	dwSaveSteps = ptPath->dwFlags & PATH_SAVE_STEPS_MASK;

	while (!COORD_TEST_EQUAL(tCur, tEnd))
	{
		tNextPos.dwX = tStep.nX + tCurPos.dwX;
		tNextPos.dwY = tStep.nY + tCurPos.dwY;
		tNext.wX = (WORD)(tNextPos.dwX >> 16);
		tNext.wY = (WORD)(tNextPos.dwY >> 16);
		if (!COORD_TEST_EQUAL(tCur, tNext))
		{
			if (ptPath->dwFlags & 4)
			{
#line 521
				D2WARN((UnitGetType(ptPath->hUnit) == UNIT_PLAYER) || (UnitGetType(ptPath->hUnit) == UNIT_MONSTER));

				CollisnDualUpdate(ptPath->hRoom, tCur.wX, tCur.wY, ptPath->hRoom, tNext.wX, tNext.wY, ptPath->dwCollisionPattern, ptPath->dwCollisionMask);
			}
			else
			{
				dwMissile = ptPath->dwFlags & PATH_MISSILE_MASK;
				dwTestPattern = ptPath->dwCollisionTestMask;
				if (dwTestPattern == 13313)
					dwTestPattern = 15361;
				if (dwMissile)
					ptPath->wLastCollision |= CollisnMoveSize(ptPath->hRoom, tCur.wX, tCur.wY, tNext.wX, tNext.wY, ptPath->dwUnitSize, ptPath->dwCollisionMask, dwTestPattern);
				else
					ptPath->wLastCollision |= CollisnMovePattern(ptPath->hRoom, tCur.wX, tCur.wY, tNext.wX, tNext.wY, ptPath->dwCollisionPattern, ptPath->dwCollisionMask, dwTestPattern);
				if ((ptPath->wLastCollision && !dwMissile) || (dwMissile && (ptPath->wLastCollision & 5)))
				{
					ptNext->dwX = (tCurPos.dwX & 0xFFFF0000) + 32768;
					ptNext->dwY = (tCurPos.dwY & 0xFFFF0000) + 32768;
					*pnSaved = ptPath->nSteps;
					return TRUE;
				}
			}
			if (dwSaveSteps)
				ptPath->atSavedSteps[ptPath->nSteps] = tNext;
			ptPath->nSteps++;
			if (ptPath->nSteps >= MAX_STEP_LEN)
				break;
		}
		tCurPos = tNextPos;
		tCur = tNext;
	}

	if (ptPath->nSteps != 0)
		ptPath->dwFlags |= 8;
	*ptNext = tEndPos;
	*pnSaved = ptPath->nSteps;
	return FALSE;
}

static BOOL __fastcall StepMove(PTPATH ptPath, struct GAMECOORD *ptNext, int *pnSaved)
{
	HUNIT hUnit;
	BOOL fRecalcOnHit;
	BOOL fReachesStep;
	int nDX, nDY, nAbsDX, nAbsDY, nAbsVelY, nMax;
	struct TARGETCOORD tFrom, tTo;
	struct GAMECOORD tStep, tVel, tNew;
	struct GAMECOORD tPos = { 0 };

	hUnit = ptPath->hUnit;
	ptPath->wLastCollision = 0;
	*pnSaved = 0;
	fRecalcOnHit = (UnitGetType(hUnit) == UNIT_MONSTER && (ptPath->dwFlags & 16)) ? TRUE : FALSE;

	if (ptPath->tVelocity.nX == 0 && ptPath->tVelocity.nY == 0)
	{
		ptPath->dwNumSteps = 0;
		ptPath->dwStepIndex = 0;
		ptNext->dwX = (ptPath->tGameCoord.dwX & 0xFFFF0000) + 32768;
		ptNext->dwY = (ptPath->tGameCoord.dwY & 0xFFFF0000) + 32768;
		return FALSE;
	}

	memcpy(&tVel, &ptPath->tVelocity, sizeof(tVel));
	if (ptPath->eType == PATH_TYPE_MISSILE)
		fReachesStep = FALSE;
	else
	{
		tStep.dwX = (ptPath->atSteps[ptPath->dwStepIndex].wX << 16) + 32768;
		tStep.dwY = (ptPath->atSteps[ptPath->dwStepIndex].wY << 16) + 32768;
		nDX = tStep.dwX - ptPath->tGameCoord.dwX;
		nAbsDX = nDX >= 0 ? nDX : -nDX;
		nDY = tStep.dwY - ptPath->tGameCoord.dwY;
		nAbsDY = nDY >= 0 ? nDY : -nDY;
		nAbsVelY = (int)tVel.dwY < 0 ? -(int)tVel.dwY : (int)tVel.dwY;
		nMax = (int)tVel.dwX < 0 ? -(int)tVel.dwX : (int)tVel.dwX;
		if (nMax <= nAbsVelY) nMax = nAbsVelY;
		if (nAbsDX <= nMax && nAbsDY <= nMax)
		{
			tVel.dwX = nDX;
			tVel.dwY = nDY;
			fReachesStep = TRUE;
		}
		else
			fReachesStep = FALSE;
	}

	tPos = ptPath->tGameCoord;
	tNew.dwX = tPos.dwX + tVel.dwX;
	tNew.dwY = tPos.dwY + tVel.dwY;
	tFrom.wX = (WORD)(tPos.dwX >> 16);
	tFrom.wY = (WORD)(tPos.dwY >> 16);
	tTo.wX = (WORD)(tNew.dwX >> 16);
	tTo.wY = (WORD)(tNew.dwY >> 16);
	if (!COORD_TEST_EQUAL(tFrom, tTo))
	{
		if (ptPath->bDistLeft != 0 && ptPath->eType != PATH_TYPE_KNOCKBACK_SERVER && ptPath->eType != PATH_TYPE_KNOCKBACK_CLIENT)
			ptPath->bDistLeft--;
		if (StepWalkSquares(ptPath, tVel.dwX, tVel.dwY, ptNext, pnSaved))
		{
			if (fRecalcOnHit)
				return StepUnitRecalcPath(hUnit, ptPath->hTarget != NULL) == 0;
			ptPath->dwStepIndex = ptPath->dwNumSteps;
			return FALSE;
		}
	}

	*ptNext = tNew;
	if (fReachesStep)
	{
		ptPath->dwStepIndex++;
		return TRUE;
	}
	return FALSE;
}

static void __fastcall StepResetState(PTPATH ptPath)
{
	StepSnapToSquare(ptPath);
	ptPath->dwFlags &= ~32;
	ptPath->dwNumSteps = 0;
	ptPath->dwStepIndex = 0;
	ptPath->tVelocity = sgctZeroStepVector;
}

BOOL __stdcall StepUnitTestAtTarget(HUNIT ptUnit)
{
	PTPATH ptPath;
	DWORD dwDist;
	BYTE bStopDist;

	ptPath = ptUnit->ptPath;
	if (ptPath == NULL)
		return TRUE;

	if (ptPath->hTarget != NULL)
	{
		dwDist = UnitCalcEdgeDistance(ptPath->hTarget, ptUnit);
		bStopDist = ptPath->bStopDist;
		if ((int)dwDist <= bStopDist)
			return TRUE;
	}

	if ((WORD)(ptPath->tGameCoord.dwX >> 16) == ptPath->tTargetCoord.wX && (WORD)(ptPath->tGameCoord.dwY >> 16) == ptPath->tTargetCoord.wY)
		return TRUE;

	return FALSE;
}

static BOOL __fastcall StepTeleport(PTPATH ptPath, GAMEROOM *hRoomDest, struct TARGETCOORD tDest);

BOOL __stdcall StepTeleportUnit(PTPATH ptPath, DWORD dwUnused, GAMEROOM *hRoomDest, DWORD nX, DWORD nY)
{
	struct TARGETCOORD tDest;

	tDest.wX = (WORD)nX;
	tDest.wY = (WORD)nY;
	if (!StepTeleport(ptPath, hRoomDest, tDest))
		return FALSE;
	ptPath->dwNumSteps = 0;
	return TRUE;
}

static BOOL __fastcall StepTeleport(PTPATH ptPath, GAMEROOM *hRoomDest, struct TARGETCOORD tDest)
{
	struct TARGETCOORD tCur;
	struct GAMECOORD tCoord;

	if (UnitGetType(ptPath->hUnit) == UNIT_MISSILE)
	{
		if (COORD_TEST_EQUAL(tDest, sgctZeroGameCoord))
		{
			CollisnClearSize(ptPath->hRoom, ptPath->tGameCoord.dwX >> 16, ptPath->tGameCoord.dwY >> 16, ptPath->dwUnitSize, ptPath->dwCollisionMask);
			ptPath->wLastCollision = 0;
		}
		else
		{
			tCur.wX = (WORD)(ptPath->tGameCoord.dwX >> 16);
			tCur.wY = (WORD)(ptPath->tGameCoord.dwY >> 16);
			if (COORD_TEST_EQUAL(tCur, tDest))
				ptPath->dwFlags &= ~8;
			else
				ptPath->dwFlags |= 8;
			ptPath->wLastCollision = CollisnMoveSizeRooms(ptPath->hRoom, tCur.wX, tCur.wY, hRoomDest, tDest.wX, tDest.wY, ptPath->dwUnitSize, ptPath->dwCollisionMask, ptPath->dwCollisionTestMask);
			ptPath->nSteps = 1;
			ptPath->atSavedSteps[0] = tDest;
		}
	}
	else
	{
		tCur.wX = (WORD)(ptPath->tGameCoord.dwX >> 16);
		tCur.wY = (WORD)(ptPath->tGameCoord.dwY >> 16);
		if (COORD_TEST_EQUAL(tDest, sgctZeroGameCoord))
			CollisnClearPattern(ptPath->hRoom, tCur.wX, tCur.wY, ptPath->dwCollisionPattern, ptPath->dwCollisionMask);
		else
			CollisnDualUpdate(ptPath->hRoom, tCur.wX, tCur.wY, hRoomDest, tDest.wX, tDest.wY, ptPath->dwCollisionPattern, ptPath->dwCollisionMask);
	}
	if (ptPath->hRoom != hRoomDest)
		ptPath->dwFlags |= 1;
	tCoord.dwX = (tDest.wX << 16) + 32768;
	tCoord.dwY = (tDest.wY << 16) + 32768;
	StepSetCoord(ptPath, tCoord, hRoomDest);
#line 1161
	D2ASSERT(COORD_TEST_EQUAL(tDest, sgctZeroGameCoord) || DungeonFindRoomGame( hRoomDest, tDest.wX, tDest.wY ));
	StepResetState(ptPath);
	return TRUE;
}

static BOOL __fastcall StepPlace(PTPATH ptPath, GAMEROOM *hRoomDest, struct TARGETCOORD tDest)
{
	struct TARGETCOORD tCur;
	HUNIT hUnit;
	struct GAMECOORD tCoord;

	hUnit = ptPath->hUnit;
	tCur.wX = (WORD)(ptPath->tGameCoord.dwX >> 16);
	tCur.wY = (WORD)(ptPath->tGameCoord.dwY >> 16);
	if (UnitGetType(hUnit) == UNIT_MISSILE)
	{
		if (COORD_TEST_EQUAL(tDest, sgctZeroGameCoord))
			CollisnClearSize(ptPath->hRoom, tCur.wX, tCur.wY, ptPath->dwUnitSize, ptPath->dwCollisionMask);
		else
			CollisnPlaceSizeRooms(ptPath->hRoom, tCur.wX, tCur.wY, hRoomDest, tDest.wX, tDest.wY, ptPath->dwUnitSize, ptPath->dwCollisionMask);
	}
	else
	{
		if (COORD_TEST_EQUAL(tDest, sgctZeroGameCoord))
			CollisnClearPattern(ptPath->hRoom, tCur.wX, tCur.wY, ptPath->dwCollisionPattern, ptPath->dwCollisionMask);
		else
			CollisnDualUpdate(ptPath->hRoom, tCur.wX, tCur.wY, hRoomDest, tDest.wX, tDest.wY, ptPath->dwCollisionPattern, ptPath->dwCollisionMask);
	}
	if (ptPath->hRoom != hRoomDest)
		ptPath->dwFlags |= 1;
	tCoord.dwX = (tDest.wX << 16) + 32768;
	tCoord.dwY = (tDest.wY << 16) + 32768;
	StepSetCoord(ptPath, tCoord, hRoomDest);
#line 1228
	D2ASSERT(COORD_TEST_EQUAL(tDest, sgctZeroGameCoord) || DungeonFindRoomGame( hRoomDest, tDest.wX, tDest.wY ));
	StepResetState(ptPath);
	return TRUE;
}

BOOL __stdcall StepPlaceUnit(PTPATH ptPath, DWORD dwUnused, GAMEROOM *hRoomDest, DWORD nX, DWORD nY)
{
	struct TARGETCOORD tDest;

	tDest.wX = (WORD)nX;
	tDest.wY = (WORD)nY;
	StepPlace(ptPath, hRoomDest, tDest);
	ptPath->dwNumSteps = 0;
	return TRUE;
}

BOOL __stdcall StepTeleportUnitForceRecalc(PTPATH ptPath, DWORD dwUnused, GAMEROOM *hRoomDest, DWORD nX, DWORD nY)
{
	struct TARGETCOORD tDest;

	tDest.wX = (WORD)nX;
	tDest.wY = (WORD)nY;
	if (!StepTeleport(ptPath, hRoomDest, tDest))
		return FALSE;
	ptPath->dwRecalcCounter = 15;
	return TRUE;
}

BOOL __stdcall StepMoveUnit(PTPATH ptPath, HUNIT hUnit, GAMEROOM *hRoomDest, DWORD nX, DWORD nY)
{
	struct GAMECOORD tCoord;

#line 1293
	D2WARN(UnitGetType(hUnit) == UNIT_PLAYER || UnitGetType(hUnit) == UNIT_MONSTER);
	if (CollisnMovePatternRooms(ptPath->hRoom, ptPath->tGameCoord.dwX >> 16, ptPath->tGameCoord.dwY >> 16, hRoomDest, nX, nY, ptPath->dwCollisionPattern, ptPath->dwCollisionMask, ptPath->dwCollisionTestMask))
		return FALSE;

	if (ptPath->hRoom != hRoomDest)
		ptPath->dwFlags |= 1;
	tCoord.dwX = (nX << 16) + 32768;
	tCoord.dwY = (nY << 16) + 32768;
	StepSetCoord(ptPath, tCoord, hRoomDest);
#line 1316
	D2ASSERT(DungeonFindRoomGame( hRoomDest, nX, nY ));
	StepResetState(ptPath);
	return TRUE;
}

void __stdcall StepSnapToSquare(PTPATH ptPath)
{
	struct GAMECOORD tCoord;

	tCoord.dwX = (ptPath->tGameCoord.dwX & 0xFFFF0000) + 32768;
	tCoord.dwY = (ptPath->tGameCoord.dwY & 0xFFFF0000) + 32768;
	StepSetCoord(ptPath, tCoord, NULL);
}

DWORD __stdcall StepTestSquareCrossed(PTPATH ptPath)
{
	if (ptPath == NULL)
		return 0;
	return ptPath->dwFlags & 8;
}

void __stdcall StepRideHorse(HUNIT hRiderUnit, HUNIT hHorseUnit)
{
	PTPATH ptRider, ptHorse;

#line 1358
	D2ASSERT(hRiderUnit);
#line 1359
	D2ASSERT(hHorseUnit);
	ptRider = hRiderUnit->ptPath;
	ptHorse = hHorseUnit->ptPath;
	if (FRACTIONAL_TO_GAMESQUARE(ptRider->tGameCoord.dwX) == FRACTIONAL_TO_GAMESQUARE(ptHorse->tGameCoord.dwX) && FRACTIONAL_TO_GAMESQUARE(ptRider->tGameCoord.dwY) == FRACTIONAL_TO_GAMESQUARE(ptHorse->tGameCoord.dwY))
		ptRider->dwFlags &= ~8;
	else
		ptRider->dwFlags |= 8;
	if (ptRider->hRoom != ptHorse->hRoom)
		ptRider->dwFlags |= 1;
	StepSetCoord(ptRider, ptHorse->tGameCoord, ptHorse->hRoom);
}
