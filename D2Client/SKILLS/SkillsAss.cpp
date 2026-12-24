/* The statement logic of all functions that 1.10 changed follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Skills\\SkillsAss.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"
#include "SkillFuncs.h"

#define STATE_INFERNO	12

BOOL SkillsAssTestEnemyTarget(UNIT *ptUnit)	/* FIT: external and not inline, so that an uncalled copy is there; chosen for the fold order, no witness in 1.10 */
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(ptTarget)))
		return FALSE;
	switch ((int)ptTarget->eType)
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		return UnitTestSelectEnemy(ptUnit, ptTarget);
	}
	return FALSE;
}

BOOL __fastcall SkillsAssPsychicHammerStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(ptTarget)))
		return FALSE;
	switch ((int)ptTarget->eType)
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		return UnitTestSelectEnemy(ptUnit, ptTarget) != 0;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssPsychicHammerDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	if (!SkillsAssTestEnemyTarget(ptUnit))
		return FALSE;
	SkillsMarkDone(ptUnit);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonTalonStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	SKILL *hSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	if (!ptTarget)
		SkillsSetNodeScratchC(hSkill, 0);
	else
		SkillsSetNodeScratchC(hSkill, SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel));
	return TRUE;
}

BOOL __fastcall SkillsAssDragonTalonDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	int nLeft;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	if (!UnitFindPathTarget(ptUnit))
		return FALSE;
	nLeft = SkillsGetNodeScratchC(hSkill) - 1;
	if (nLeft > 0)
	{
		SkillsSetNodeScratchC(hSkill, nLeft);
		SkillsSetMissileSlowerByPercent(ptUnit, 100);
	}
	return TRUE;
}

int __fastcall SkillsAssGetMissile(UNIT *ptUnit, int nSkill)
{
	PTSKILLSTXT ptSkill;
	STATLIST *hList;
	int nCharges;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return -1;
	if (!SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_progressive))
		return ptSkill->cltmissilea;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates || ptSkill->aurastat[0] < 0 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
		return ptSkill->cltmissilea;
	hList = StatsFindListByState(ptUnit, ptSkill->aurastate);
	if (!hList)
		return ptSkill->cltmissilea;
	nCharges = StatsListGetValueA(hList, ptSkill->aurastat[0], 0);
	nCharges = max(nCharges, 1);
	return SKILL_CLTMISSILE(ptSkill, min(nCharges, 3));
}

int __fastcall SkillsAssCalcProgress(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	STATLIST *hList;
	int nCharges;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return 0;
	if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_progressive) && ptSkill->aurastate >= 0 && ptSkill->aurastate < sgptDataTables->nNumStates)
	{
		if (ptSkill->aurastat[0] < 0 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
			return SkillsCalcSkillsFormula(ptUnit, ptSkill->prgcalc[0], nSkill, nLevel);
		hList = StatsFindListByState(ptUnit, ptSkill->aurastate);
		if (!hList)
			return SkillsCalcSkillsFormula(ptUnit, ptSkill->prgcalc[0], nSkill, nLevel);
		nCharges = StatsListGetValueA(hList, ptSkill->aurastat[0], 0);
		nCharges = max(nCharges, 1);
		return SkillsCalcSkillsFormula(ptUnit, ptSkill->prgcalc[min(nCharges, 3) - 1], nSkill, nLevel);
	}
	return SkillsCalcSkillsFormula(ptUnit, ptSkill->prgcalc[0], nSkill, nLevel);
}

BOOL __fastcall SkillsAssScatterDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nCount;
	int nRange;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	SkillsMarkDone(ptUnit);
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	nCount = SkillsAssCalcProgress(ptUnit, nSkill, nLevel);
	if (nCount <= 0)
		return FALSE;
	nRange = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	SkillsSpawnMissilesAroundAim(ptUnit, nMissile, nCount, nRange, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsAssStartWithoutState(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	return !StatsGetState(ptUnit, ptSkill->aurastate);
}

static void __fastcall SkillsAssOnHoldEnd(UNIT *ptUnit, DWORD dwState, STATLIST *hList)
{
	StatsUnitSetActiveStateBit(ptUnit, dwState, FALSE);
}

BOOL __fastcall SkillsAssHoldInferno(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	STATLIST *hList;
	SKILL *hSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (!StatsGetState(ptUnit, STATE_INFERNO))
	{
		if (ptSkill->prgoverlay > 0 && ptSkill->prgoverlay < sgptDataTables->nNumOverlays)
			GfxUnitAddOverlay(ptUnit, ptSkill->prgoverlay, 2, 0, 0, 0, 0, 0);
		if (ptSkill->prgsound > 0)
			SoundInstCreateOrReuse(ptSkill->prgsound, NULL, 0, 0, 0);
	}
	hList = StatsFindListByState(ptUnit, STATE_INFERNO);
	if (!hList)
	{
		hList = StatsAllocList(0, 2, 20, UnitGetType(ptUnit), UnitGetId(ptUnit));
		if (!hList)
			return FALSE;
		hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
		if (!hSkill)
			return FALSE;
		SkillsSetNodeScratchC(hSkill, 0);
		StatsUnitLinkList(ptUnit, hList, TRUE);
		StatsSetListRemoveCallback(hList, SkillsAssOnHoldEnd);
		StatsSetListState(hList, STATE_INFERNO);
		StatsUnitSetActiveStateBit(ptUnit, STATE_INFERNO, TRUE);
	}
	else
	{
		UnitSetAnimSequencePos(ptUnit, ptSkill->seqinput - 1);
		ptUnit->nAnimLength = 2048;
		StatsSetListEndFrame(hList, 7);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssInfernoStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	return SkillsAssHoldInferno(ptUnit, nSkill, nLevel);
}

BOOL __fastcall SkillsAssInfernoDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	SKILL *hSkill;
	int nMissile;
	int nWait;
	int nLeft;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
	if (!hSkill)
		return FALSE;
	nWait = SkillsAssCalcProgress(ptUnit, nSkill, nLevel);
	if (nWait <= 0)
		return FALSE;
	if (ptUnit)
		ptUnit->dwFlags0 &= ~64;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nLeft = SkillsGetNodeScratchC(hSkill);
	if (nLeft <= 0)
	{
		memset(&tArgs, 0, sizeof(CMISSILEARGS));
		tArgs.dwFlags = 32;
		tArgs.hSource = ptUnit;
		tArgs.hSpawnLocation = ptUnit;
		tArgs.dwMissile = nMissile;
		tArgs.nSkill = nSkill;
		tArgs.nLevel = nLevel;
		tArgs.nDX = nX;
		tArgs.nDY = nY;
		ptMissile = MissileSpawnFromArgs(&tArgs);
		if (ptMissile)
			ParticleSetPlace(ptMissile, 0, 0, 15);
		SkillsSetNodeScratchC(hSkill, nWait);
	}
	else
		SkillsSetNodeScratchC(hSkill, nLeft - 1);
	if (StatsGetState(ptUnit, STATE_INFERNO))
	{
		UnitSetAnimSequencePos(ptUnit, ptSkill->seqinput - 1);
		ptUnit->nAnimLength = 2048;
	}
	return TRUE;
}

BOOL __fastcall SkillsAssAttackRateStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SkillsLinkAttackRateList(ptUnit, SkillsGetParam(nSkill, 3));
	return TRUE;
}

BOOL __fastcall SkillsAssAtAimDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	int nMissile;

	if (!UnitFindPathTarget(ptUnit))
		return FALSE;
	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	SkillsSpawnMissileAtAim(ptUnit, nMissile, nSkill, nLevel);
	SkillsMarkDone(ptUnit);
	return TRUE;
}

BOOL __fastcall SkillsAssTrapDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	int nMissile;
	int nRange;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nMissile = ptSkill->cltmissilea;
	if (nMissile < 0)
		return FALSE;
	if (ptSkill->cltmissileb < 0)
		return FALSE;
	nRange = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
	{
		MissileSetSpawnClass(ptMissile, ptSkill->cltmissileb);
		MissileSetSpawnRadius(ptMissile, nRange);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssFinishStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (ptTarget->eType == UNIT_MONSTER || ptTarget->eType == UNIT_PLAYER)
		return TRUE;
	return FALSE;
}

void __fastcall SkillsAssFillCircle(UNIT *ptUnit, DWORD dwSeed, int nMissile, int nCenterX, int nCenterY, int nRadius, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	D2SEED tSeed;
	GAMEROOM *ptRoom;
	int nTries;
	int nDX;
	int nDY;
	int i;

	SeedSet(&tSeed, dwSeed);
	nTries = nRadius * nRadius;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptUnit;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	ptRoom = UnitGetPathRoom(ptUnit);
	for (i = 0; i < nTries; i++)
	{
		nDX = nRadius - ClientSeedRand(&tSeed, nRadius * 2);
		nDY = nRadius - ClientSeedRand(&tSeed, nRadius * 2);
		if (nDX * nDX + nDY * nDY > nTries)
			continue;
		tArgs.nX = nCenterX + nDX;
		tArgs.nY = nCenterY + nDY;
		if (DLightMapFindRoom(ptRoom, tArgs.nX, tArgs.nY))
			MissileSpawnFromArgs(&tArgs);
	}
}

BOOL __fastcall SkillsAssFillCircleDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	int nMissile;
	int nRadius;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	nRadius = SkillsAssCalcProgress(ptUnit, nSkill, nLevel);
	if (nRadius <= 0)
		nRadius = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		nX = ClientUnitGetX(ptTarget);
		nY = ClientUnitGetY(ptTarget);
	}
	else if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	SkillsAssFillCircle(ptUnit, nX, nMissile, nX, nY, nRadius, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsAssRingDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;
	int nMissile;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptTarget, nMissile, -1, nSkill, nLevel, MissileTblsGetVel(nMissile, nLevel));
	return TRUE;
}

static void __fastcall SkillsAssOnSpreadMissile(UNIT *ptMissile, DWORD dwSeed)
{
	PATH *ptPath;
	int nRange;

	if (!ptMissile)
		return;
	nRange = MissileGetRange(ptMissile);
	if (nRange >= 78)
	{
		nRange = 77;
		MissileSetRange(ptMissile, nRange);
		MissileSetRangeLeft(ptMissile, nRange);
	}
	ptPath = ptMissile->ptPath;
	SeedSet(&ptMissile->tSeed, dwSeed);
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nRange);
	PathCompute(ptPath, ptMissile, 0);
}

static const int sganSpreadX[64] =
{
	30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
	0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
	-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
	0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
};
static const int sganSpreadY[64] =
{
	0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
	30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
	0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
	-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
};
extern const int gcnAssSpreadRows = 64;

static void __fastcall SkillsAssSpread(UNIT *ptUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nLevel, int nStep, int nSkill)
{
	CMISSILEARGS tArgs;
	D2SEED tSeed;
	UNIT *ptMissile;
	int i;

	SeedSet(&tSeed, dwSeed);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 3;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.hSource = ptUnit;
	tArgs.dwMissile = nMissile;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.pfnModify = SkillsAssOnSpreadMissile;
	for (i = 0; i < 64; i += nStep)
	{
		tArgs.nDX = sganSpreadX[i];
		tArgs.nDY = sganSpreadY[i];
		tArgs.dwModifyArg = ClientSeedNext(&tSeed);
		ptMissile = MissileSpawnFromArgs(&tArgs);
		MissileSetScratchFirst(ptMissile, SkillsGetParam(nSkill, 1) + 1);
	}
}

BOOL __fastcall SkillsAssSpreadDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	int nMissile;
	int nStep;
	DWORD dwSeed;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	nStep = SkillsAssCalcProgress(ptUnit, nSkill, nLevel);
	if (nStep <= 0)
		nStep = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	dwSeed = ptUnit->dwInitSeed;
	nX = ClientUnitGetX(ptTarget);
	nY = ClientUnitGetY(ptTarget);
	SkillsAssSpread(ptUnit, dwSeed, nMissile, nX, nY, nLevel, nStep, nSkill);
	return TRUE;
}

static int gnWeaveFrames = 15;
static int gnWeaveTurn = 2;
static const int sganWeaveStepX[8] =
{
	2, 2, 0, -2, -2, -2, 0, 2,
};
static const int sganWeaveStepY[8] =
{
	0, 2, 2, 2, 0, -2, -2, -2,
};

static void __fastcall SkillsAssOnWeaveMissile(UNIT *ptMissile, DWORD dwSeed)
{
	PATH *ptPath;
	D2SEED *ptSeed;
	TARGETCOORD *ptSteps;
	int nRange;
	int nX;
	int nY;
	int nFacing;
	int nSide;
	int nTurn;
	BYTE nDir;
	int i;

	if (!ptMissile)
		return;
	nRange = MissileGetRange(ptMissile);
	if (nRange >= 78)
	{
		nRange = 77;
		MissileSetRange(ptMissile, nRange);
		MissileSetRangeLeft(ptMissile, nRange);
	}
	ptPath = ptMissile->ptPath;
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	SeedSet(ptSeed, dwSeed);
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nRange);
	PathGetSteps(ptPath, &ptSteps);
	nX = ClientUnitGetX(ptMissile);
	nY = ClientUnitGetY(ptMissile);
	nFacing = UnitSetPositionExtra(ptMissile, PathGetTargetX(ptMissile->ptPath), PathGetTargetY(ptMissile->ptPath));
	nSide = ClientSeedRand(ptSeed, 2) ? 1 : -1;
	nTurn = ClientSeedRand(ptSeed, 3) + gnWeaveTurn;
	for (i = 0; i < nRange; i++)
	{
		nFacing += nTurn * nSide;
		nDir = MonsterRegionLookupTableB((BYTE)nFacing & 63);
		nX += sganWeaveStepX[nDir];
		nY += sganWeaveStepY[nDir];
		ptSteps[i].wX = nX;
		ptSteps[i].wY = nY;
		if (i % gnWeaveFrames == 0)
		{
			nSide = -nSide;
			nTurn = ClientSeedRand(ptSeed, 3) + gnWeaveTurn;
		}
	}
	PathSetStepCount(ptPath, nRange);
}

static const int sganWeaveX[64] =
{
	30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
	0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
	-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
	0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
};
static const int sganWeaveY[64] =
{
	0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
	30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
	0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
	-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
};
extern const int gcnAssWeaveRows = 64;

static void __fastcall SkillsAssWeave(UNIT *ptUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nLevel, int nStep, int nSkill)
{
	CMISSILEARGS tArgs;
	D2SEED tSeed;
	UNIT *ptMissile;
	int i;

	SeedSet(&tSeed, dwSeed);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 3;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.hSource = ptUnit;
	tArgs.dwMissile = nMissile;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.pfnModify = SkillsAssOnWeaveMissile;
	for (i = 0; i < 64; i += nStep)
	{
		tArgs.nDX = sganWeaveX[i];
		tArgs.nDY = sganWeaveY[i];
		tArgs.dwModifyArg = ClientSeedNext(&tSeed);
		ptMissile = MissileSpawnFromArgs(&tArgs);
		MissileSetScratchFirst(ptMissile, SkillsGetParam(nSkill, 1) + 1);
	}
}

BOOL __fastcall SkillsAssWeaveDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	int nMissile;
	int nStep;
	DWORD dwSeed;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	nStep = SkillsAssCalcProgress(ptUnit, nSkill, nLevel);
	if (nStep <= 0)
		nStep = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	dwSeed = ptUnit->dwInitSeed;
	nX = ClientUnitGetX(ptTarget);
	nY = ClientUnitGetY(ptTarget);
	SkillsAssWeave(ptUnit, dwSeed, nMissile, nX, nY, nLevel, nStep, nSkill);
	return TRUE;
}

static __inline void SkillsAssShowProgress(UNIT *ptUnit, PTSKILLSTXT ptSkill, UNIT *ptOn)
{
	STATLIST *hList;
	int nOverlay;
	int nSound;
	int nCharges;

	if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_progressive) && ptSkill->aurastate >= 0 && ptSkill->aurastate < sgptDataTables->nNumStates && ptSkill->aurastat[0] >= 0 && ptSkill->aurastat[0] < sgptDataTables->nNumStats)
	{
		hList = StatsFindListByState(ptUnit, ptSkill->aurastate);
		if (hList)
		{
			nCharges = StatsListGetValueA(hList, ptSkill->aurastat[0], 0);
			nCharges = max(nCharges, 1);
			nCharges = min(nCharges, 3) - 1;
			nOverlay = ptSkill->prgoverlay + nCharges;
			nSound = ptSkill->prgsound + nCharges;
			goto show;
		}
	}
	nOverlay = ptSkill->prgoverlay;
	nSound = ptSkill->prgsound;
show:
	GfxUnitAddOverlay(ptOn, nOverlay, 2, 0, 0, 0, 0, 0);
	SoundInstCreateOrReuse(nSound, ptUnit, 0, 0, 0);
}

BOOL __fastcall SkillsAssTargetOverlayDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	SkillsAssShowProgress(ptUnit, ptSkill, ptTarget);
	return TRUE;
}

BOOL __fastcall SkillsAssOverlayDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	SkillsAssShowProgress(ptUnit, ptSkill, ptUnit);
	return TRUE;
}

BOOL __fastcall SkillsAssAtPlaceDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	int nMissile;
	int nX;
	int nY;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	SkillsSpawnMissileAtAim(ptUnit, nMissile, nSkill, nLevel);
	return TRUE;
}

static void __fastcall SkillsAssBurst(UNIT *ptUnit, DWORD dwSeed, int nX, int nY, int nSkill, int nLevel, int nMissile, int nCount)
{
	CMISSILEARGS tArgs;
	D2SEED tSeed;
	UNIT *ptMissile;
	int i;

	SeedSet(&tSeed, dwSeed);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 3;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.hSource = ptUnit;
	tArgs.dwMissile = nMissile;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	for (i = 0; i < nCount; i++)
	{
		tArgs.nDX = ClientSeedRand(&tSeed, 40) - 20;
		tArgs.nDY = ClientSeedRand(&tSeed, 40) - 20;
		if (!tArgs.nDX && !tArgs.nDY)
			tArgs.nDX = 20;
		ptMissile = MissileSpawnFromArgs(&tArgs);
		if (ptMissile)
		{
			MissileSetScratchFirst(ptMissile, SeedGetLow(&tSeed));
			MissileSetScratchSecond(ptMissile, ((WORD)tArgs.nDY << 16) + (WORD)tArgs.nDX);
		}
	}
}

BOOL __fastcall SkillsAssBurstDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	int nMissile;
	int nCount;
	int nX;
	int nY;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nCount = SkillsAssCalcProgress(ptUnit, nSkill, nLevel);
	if (!nCount)
		return FALSE;
	SkillsAssBurst(ptUnit, nX, nX, nY, nSkill, nLevel, nMissile, nCount);
	return TRUE;
}
