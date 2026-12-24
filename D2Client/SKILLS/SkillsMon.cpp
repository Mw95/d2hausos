/* The statement logic of all functions that 1.10 changed follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Skills\\SkillsMon.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"
#include "SkillFuncs.h"

#define NUM_MON_BURST	64
#define NUM_MON_RING	16

static const BYTE sgabMonSpraySteps[8][9] =
{
	{ 27, 14, 15, 3, 99, 7, 21, 22, 31 },
	{ 26, 12, 13, 2, 99, 6, 19, 20, 30 },
	{ 25, 10, 11, 1, 99, 5, 17, 18, 29 },
	{ 24, 8, 9, 0, 99, 4, 15, 16, 28 },
	{ 31, 22, 23, 7, 99, 3, 13, 14, 27 },
	{ 30, 20, 7, 6, 99, 2, 1, 12, 26 },
	{ 29, 18, 19, 5, 99, 1, 9, 10, 25 },
	{ 28, 16, 17, 4, 99, 0, 23, 8, 24 },
};

static const BYTE sgabMonSprayDirs[8] =
{
	29, 28, 27, 26, 25, 24, 31, 30,
};

static const BYTE sgabMonTurnQuarters[64] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2,
	2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3,
	3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0,
};

static const BYTE sgabMonTurnDirs[4] =
{
	49, 31, 17, 0,
};

static const int sganMonFlameSpeeds[5] = { -2, -1, 0, 1, 2 };
static const int sganMonRingX[NUM_MON_RING] = { 0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1 };
static const int sganMonRingY[NUM_MON_RING] = { 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2 };
static const int sganMonLightSpeeds[5] = { -1, -3, -2, -1, 0 };

static const int sganMonBurstX[NUM_MON_BURST] =
{
	30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
	0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
	-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
	0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
};
static const int sganMonBurstY[NUM_MON_BURST] =
{
	0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
	30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
	0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
	-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
};

#define SKILLSMON_TESTMISSILE(nMissile)	((nMissile) >= 0 && (nMissile) < sgptDataTables->nNumMissiles)

BOOL __fastcall SkillsMonStopSequenceDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	ptUnit->nSeqRate = 0;
	return TRUE;
}

BOOL __fastcall SkillsMonDigUpStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	struct PATH *ptPath;
	GAMEROOM *hRoom;
	int anPoint[2];
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	UnitInitModeAnim(ptUnit);
	if (ptUnit)
		ptUnit->dwFlags0 |= 14;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (nMissile > 0 && nMissile < sgptDataTables->nNumMissiles)
	{
		if (DrlgGetActNum(DungeonRoomGetLevelId(UnitGetPathRoom(ptUnit))) == 1)
		{
			if (SKILL_CLTMISSILE(ptSkill, 2) > 0 && SKILL_CLTMISSILE(ptSkill, 2) < sgptDataTables->nNumMissiles)
				nMissile = SKILL_CLTMISSILE(ptSkill, 2);
		}
		SkillsMissileTowards(ptUnit, nMissile, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), nSkill, nLevel);
	}
	anPoint[0] = ClientUnitGetX(ptUnit);
	anPoint[1] = ClientUnitGetY(ptUnit);
	hRoom = CollisnFindSpawnPointNear(UnitGetPathRoom(ptUnit), anPoint, UnitGetSizeX(ptUnit), 7177, 1);
	if (!hRoom)
		return FALSE;
	ptPath = ptUnit->ptPath;
	if (!ptPath)
		return FALSE;
	if (!StepPlaceUnit(ptPath, ptUnit, hRoom, anPoint[0], anPoint[1]))
		return FALSE;
	CollisnSetPattern(UnitGetPathRoom(ptUnit), ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 1, 4096);
	return TRUE;
}

BOOL __fastcall SkillsMonDigDownStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	if (ptUnit)
		ptUnit->dwFlags0 &= ~14;
	CollisnClearPattern(UnitGetPathRoom(ptUnit), ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 5, 4096);
	return TRUE;
}

BOOL __fastcall SkillsMonDigDownDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	int nFrame;
	int nCount;

	UnitGetAnimFrameAndCount(ptUnit, (DWORD *)&nFrame, (DWORD *)&nCount);
	ptUnit->bAnimEvent = 0;
	if (nFrame <= 0)
		ptUnit->nSeqRate = 0;
	return TRUE;
}

BOOL __fastcall SkillsMonSprayStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;
	SKILL *hSkill;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, ClientUnitGetX(ptTarget));
	SkillsSetNodeScratchD(hSkill, ClientUnitGetY(ptTarget));
	return TRUE;
}

BOOL __fastcall SkillsMonSprayDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	SKILL *hSkill;
	BYTE bDir;
	BYTE bStep;
	int nMissile;
	int nFrame;
	int nCount;
	int nX;
	int nY;
	int nDX;
	int nDY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	if ((!nX || !nY) && !SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	bDir = UnitSetPositionExtra(ptUnit, nX, nY);
	bDir = MonsterRegionLookupTableB(bDir) & 7;
	nX = ClientUnitGetX(ptUnit);
	nY = ClientUnitGetY(ptUnit);
	MonsterRegionGetOffsetPair(sgabMonSprayDirs[bDir], &nDX, &nDY);
	nX += nDX;
	nY += nDY;
	UnitGetAnimFrameAndCount(ptUnit, (DWORD *)&nFrame, (DWORD *)&nCount);
	nFrame -= 4;
	nFrame = ClientMin(ClientMax(nFrame, 0), 8);
	bStep = sgabMonSpraySteps[bDir][nFrame];
	if (bStep != 99)
	{
		MonsterRegionGetOffsetPair(bStep, &nDX, &nDY);
		nX += nDX;
		nY += nDY;
	}
	SkillsMissileTowards(ptUnit, nMissile, nX, nY, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsMonSwarmMoveStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	struct PATH *ptPath;

	if (!UnitFindPathTarget(ptUnit))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	ptPath = ptUnit->ptPath;
	if (!ptPath)
		return FALSE;
	PathSetDistMax(ptPath, 5);
	PathSetType(ptPath, 2);
	PathCompute(ptPath, ptUnit, 0);
	if ((int)PathGetStepCount(ptPath) <= 0)
	{
		PathSetType(ptPath, 1);
		PathCompute(ptPath, ptUnit, 0);
		if ((int)PathGetStepCount(ptPath) <= 0)
			return FALSE;
	}
	SkillsSetNodeFlags(hSkill, 1);
	return TRUE;
}

BOOL __fastcall SkillsMonSwarmMoveDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	SKILL *hSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	if (SkillsGetNodeFlags(hSkill) & 2)
	{
		SkillsSetNodeFlags(hSkill, 0);
		UnitSetAnimSequencePos(ptUnit, SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[1], nSkill, nLevel));
	}
	else
		UnitSetAnimSequencePos(ptUnit, SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel));
	return TRUE;
}

BOOL __fastcall SkillsMonNestStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	GAMEROOM *hRoom;
	int nMode;
	int nX;
	int nY;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	if (MonsterGetSummon(ptUnit, TRUE, nSkill, nLevel, &nMode, &nX, &nY) < 0)
		return FALSE;
	SkillsSetNodeScratchD(hSkill, nX);
	SkillsSetNodeScratchE(hSkill, nY);
	hRoom = DLightMapFindRoom(UnitGetPathRoom(ptUnit), nX, nY);
	CollisnSetPattern(hRoom, nX, nY, 1, 256);
	return TRUE;
}

BOOL __fastcall SkillsMonNestDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	GAMEROOM *hRoom;
	int nX;
	int nY;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nX = SkillsGetNodeScratchD(hSkill);
	nY = SkillsGetNodeScratchE(hSkill);
	if (!nX || !nY)
		return FALSE;
	SkillsSetNodeScratchD(hSkill, 0);
	SkillsSetNodeScratchE(hSkill, 0);
	hRoom = DLightMapFindRoom(UnitGetPathRoom(ptUnit), nX, nY);
	if (!hRoom)
		return FALSE;
	CollisnClearPattern(hRoom, nX, nY, 1, 256);
	return TRUE;
}

BOOL __fastcall SkillsMonGargoyleTrapDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	int nMissile;
	int nTargetX;
	int nTargetY;
	int nUnitX;
	int nUnitY;
	int nX;
	int nY;
	int nLeft;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	nTargetX = ClientUnitGetX(ptTarget);
	nTargetY = ClientUnitGetY(ptTarget);
	nUnitX = ClientUnitGetX(ptUnit);
	nUnitY = ClientUnitGetY(ptUnit);
	nX = nTargetX;
	nY = nTargetY;
	nLeft = 4;
	if (ClientAbs(nTargetX - nUnitX) < ClientAbs(nTargetY - nUnitY))
	{
		nX = nUnitX;
		do
		{
			if (nX > nTargetX)
				nX--;
			else if (nX < nTargetX)
				nX++;
		}
		while (--nLeft > 0);
	}
	else
	{
		nY = nUnitY;
		do
		{
			if (nY > nTargetY)
				nY--;
			else if (nY < nTargetY)
				nY++;
		}
		while (--nLeft > 0);
	}
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 3;
	tArgs.hSource = ptUnit;
	tArgs.nDX = nX - nUnitX;
	tArgs.nDY = nY - nUnitY;
	tArgs.nX = nUnitX + tArgs.nDX / 6 - 1;
	tArgs.nY = nUnitY + tArgs.nDY / 6 - 1;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	PathSetFacingImmediate(ptUnit->ptPath, sgabMonTurnDirs[sgabMonTurnQuarters[UnitSetPositionExtra(ptUnit, nX, nY) & 63] & 3]);
	MissileSpawnFromArgs(&tArgs);
	return TRUE;
}

BOOL __fastcall SkillsMonSubmergeStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	if (ptUnit)
		ptUnit->dwFlags0 &= ~14;
	return TRUE;
}

BOOL __fastcall SkillsMonSubmergeDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	int nFrame;
	int nCount;

	UnitGetAnimFrameAndCount(ptUnit, (DWORD *)&nFrame, (DWORD *)&nCount);
	ptUnit->bAnimEvent = 0;
	if (nFrame <= 0)
		ptUnit->nSeqRate = 0;
	return TRUE;
}

BOOL __fastcall SkillsMonOnDiscDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nRadius;
	int nOneIn;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nRadius = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel) - 6;
	if (nRadius < 1)
		nRadius = 1;
	nOneIn = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel);
	MissileSpawnOnDisc(ptUnit, nX, nY, nRadius, nMissile, nSkill, nLevel, nOneIn, 1);
	return TRUE;
}

static __inline BOOL SkillsMonSetFlameLife(int nSkill, UNIT *ptUnit, int nLevel, UNIT *ptMissile)
{
	PTSKILLSTXT ptSkill;
	PTMISSILESTXT ptMissileTxt;
	int nFrames;
	int nLife;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	ptMissileTxt = DataTblsGetMissiles(UnitGetClass(ptMissile));
	if (!ptMissileTxt)
		return FALSE;
	nFrames = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nFrames <= 0)
		nFrames = ptMissileTxt->Param[1] + nLevel - 1;
	nLife = max(nFrames, 1);
	nLife = min(nLife, 255);
	PathSetDistMax(ptMissile->ptPath, nLife);
	UnitSetMissileAnimRate(ptMissile, (ptMissileTxt->AnimLen << 8) / nLife);
	MissileSetRange(ptMissile, nLife);
	MissileSetRangeLeft(ptMissile, nLife);
	return TRUE;
}

static UNIT *__fastcall SkillsMonSpawnFlame(UNIT *ptUnit, int nMissile, const int *pnSpeeds, int nX, int nY, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTMISSILESTXT ptMissileTxt;
	UNIT *ptMissile;

	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 37;
	tArgs.hSource = ptUnit;
	if (ClientSeedRand(&ptUnit->tSeed, 4) > 0)
		tArgs.dwFlags |= 16384;
	tArgs.dwMissile = nMissile;
	tArgs.nX = ClientUnitGetX(ptUnit);
	tArgs.nY = ClientUnitGetY(ptUnit);
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	ptMissileTxt = DataTblsGetMissiles(nMissile);
	if (!ptMissileTxt)
		return NULL;
	tArgs.nVelocity = pnSpeeds[ClientSeedRand(&ptUnit->tSeed, 5)] + ptMissileTxt->Vel;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (!ptMissile)
		return NULL;
	SkillsMonSetFlameLife(nSkill, ptUnit, nLevel, ptMissile);
	return ptMissile;
}

BOOL __fastcall SkillsMonFlamePairDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nMissileFirst;
	int nMissileSecond;
	int nX;
	int nY;
	int i;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissileFirst = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissileFirst))
		return FALSE;
	nMissileSecond = SKILL_CLTMISSILE(ptSkill, 2);
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	PathTurnToSquare(ptUnit->ptPath, nX, nY, 0);
	for (i = 0; i < 2; i++)
	{
		nMissile = nMissileFirst;
		if (nMissileSecond > 0 && ClientSeedRand(&ptUnit->tSeed, 2))
			nMissile = nMissileSecond;
		SkillsMonSpawnFlame(ptUnit, nMissile, sganMonFlameSpeeds, nX, nY, nSkill, nLevel);
	}
	return TRUE;
}

BOOL __fastcall SkillsMonEmergeStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	if (ptUnit)
		ptUnit->dwFlags0 |= 14;
	return TRUE;
}

BOOL __fastcall SkillsMonResurrectStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	if (!UnitFindPathTarget(ptUnit))
		return FALSE;
	if (ptUnit)
		ptUnit->dwFlags &= ~262144;
	return TRUE;
}

BOOL __fastcall SkillsMonRingsDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	PTMISSILESTXT ptMissileTxt;
	int nMissile;
	int nStep;
	int i;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	ptMissileTxt = DataTblsGetMissiles(nMissile);
	if (ptMissileTxt)
	{
		SkillsMarkDone(ptUnit);
		memset(&tArgs, 0, sizeof(CMISSILEARGS));
		tArgs.dwFlags = 31;
		tArgs.hSource = ptUnit;
		tArgs.hSpawnLocation = ptUnit;
		tArgs.dwMissile = nMissile;
		tArgs.nX = ClientUnitGetX(ptUnit);
		tArgs.nY = ClientUnitGetY(ptUnit);
		tArgs.nLevel = nLevel;
		tArgs.nSubLoops = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
		tArgs.nVelocity = ptMissileTxt->Param[0] << 6;
		nStep = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[1], nSkill, nLevel);
		if (nStep < 1)
			nStep = 1;
		for (i = 0; i < NUM_MON_RING; i += 2)
		{
			tArgs.nDX = sganMonRingX[i];
			tArgs.nDY = sganMonRingY[i];
			MissileSpawnFromArgs(&tArgs);
		}
		tArgs.nVelocity = ptMissileTxt->Param[1] << 6;
		if (nStep > 1)
		{
			for (i = 0; i < NUM_MON_RING - 1; i += nStep)
			{
				tArgs.nDX = sganMonRingX[i + 1];
				tArgs.nDY = sganMonRingY[i + 1];
				MissileSpawnFromArgs(&tArgs);
			}
		}
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsMonLightStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	SKILL *hSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel));
	return TRUE;
}

void __fastcall SkillsMonHoldFlame(PTSKILLSTXT ptSkill, UNIT *ptUnit)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	PTMONSTATS2TXT ptStats;

	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		ptStats = MonStats2GetRec(UnitGetClass(ptUnit));
		if (!ptStats)
			return;
		if (ptSkill->monanim == 14)
		{
			UnitSetAnimSequencePos(ptUnit, ptStats->InfernoAnim - 1);
			ptUnit->nAnimLength = (ptStats->InfernoAnim + 1) << 8;
			return;
		}
		ptUnit->nAnimPos = (ptStats->InfernoAnim << 8) - 256;
		return;
	}
	UnitSetAnimSequencePos(ptUnit, 8);
	ptUnit->nAnimLength = 1280;
}

BOOL __fastcall SkillsMonLightDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	SKILL *hSkill;
	int nMissile;
	int nEvery;
	int nCount;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nEvery = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel);
	nCount = SkillsGetNodeScratchC(hSkill) + 1;
	if (nCount < nEvery)
	{
		SkillsSetNodeScratchC(hSkill, nCount);
		return FALSE;
	}
	SkillsSetNodeScratchC(hSkill, 0);
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	PathTurnToSquare(ptUnit->ptPath, nX, nY, 0);
	SkillsMonSpawnFlame(ptUnit, nMissile, sganMonLightSpeeds, nX, nY, nSkill, nLevel);
	SkillsMonHoldFlame(ptSkill, ptUnit);
	return TRUE;
}

BOOL __fastcall SkillsMonToTargetDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	UNIT *ptMissile;
	int nMissile;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (DataTblsGetMissiles(nMissile))
	{
		SkillsMarkDone(ptUnit);
		memset(&tArgs, 0, sizeof(CMISSILEARGS));
		tArgs.dwFlags = 3;
		tArgs.hSource = ptUnit;
		tArgs.hSpawnLocation = ptUnit;
		tArgs.dwMissile = nMissile;
		tArgs.nX = ClientUnitGetX(ptUnit);
		tArgs.nY = ClientUnitGetY(ptUnit);
		tArgs.nSkill = nSkill;
		tArgs.nLevel = nLevel;
		tArgs.nSubLoops = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			PathTurnToSquare(ptUnit->ptPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), 0);
			tArgs.nDX = ClientUnitGetX(ptTarget) - ClientUnitGetX(ptUnit);
			tArgs.nDY = ClientUnitGetY(ptTarget) - ClientUnitGetY(ptUnit);
		}
		else
		{
			tArgs.nDX = PathGetTargetX(ptUnit->ptPath) - ClientUnitGetX(ptUnit);
			nY = PathGetTargetY(ptUnit->ptPath);
			tArgs.nDY = nY - ClientUnitGetY(ptUnit);
		}
		ptMissile = MissileSpawnFromArgs(&tArgs);
		if (ptMissile)
			MissileSetScratchFirst(ptMissile, nLevel);
		return TRUE;
	}
	return FALSE;
}

static void __fastcall SkillsMonOnDiabWallMissileMade(UNIT *ptMissile, DWORD dwNumber);

BOOL __fastcall SkillsMonDiabWallDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nCount;
	int i;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	nCount = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 33;
	tArgs.hSource = ptUnit;
	tArgs.nX = ClientUnitGetX(ptUnit);
	tArgs.nY = ClientUnitGetY(ptUnit);
	tArgs.dwMissile = nMissile;
	tArgs.nLevel = nLevel;
	tArgs.pfnModify = SkillsMonOnDiabWallMissileMade;
	if (!SkillsGetAim(ptUnit, &tArgs.nDX, &tArgs.nDY))
		return FALSE;
	for (i = 0; i < nCount; i++)
	{
		tArgs.dwModifyArg = i;
		MissileSpawnFromArgs(&tArgs);
	}
	return TRUE;
}

static void __fastcall SkillsMonOnDiabWallMissileMade(UNIT *ptMissile, DWORD dwNumber)
{
	struct PATH *ptPath;
	D2SEED *ptSeed;
	int nRange;

	if (!ptMissile)
		return;
	nRange = MissileGetRange(ptMissile);
	if (nRange >= 78)
	{
		nRange = 77;
		MissileSetRange(ptMissile, 77);
		MissileSetRangeLeft(ptMissile, 77);
	}
	ptPath = ptMissile->ptPath;
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	SeedSet(ptSeed, PathGetTargetX(ptPath) + dwNumber);
	if (ClientSeedRand(ptSeed, 100) < 20)
		return;
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nRange);
	PathCompute(ptPath, ptMissile, 0);
}

BOOL __fastcall SkillsMonDiabRunStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	SkillsSetNodeFlags(hSkill, 0);
	return TRUE;
}

BOOL __fastcall SkillsMonDiabRunDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	struct PATH *ptPath;
	SKILL *hSkill;
	UNIT *dwTarget;
	int nSpeed;
	int nFrame;
	int nCount;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	UnitGetAnimFrameAndCount(ptUnit, (DWORD *)&nFrame, (DWORD *)&nCount);
	if (nFrame > ptSkill->Param[3])
		return FALSE;
	ptPath = ptUnit->ptPath;
	if (!ptPath)
		return FALSE;
	dwTarget = PathGetTarget(ptPath);
	if (dwTarget && (int)UnitCalcEdgeDistance(dwTarget, ptUnit) <= 1)
	{
		SkillsSetNodeFlags(hSkill, 0);
		ptUnit->nAnimLength = ptSkill->Param[0] << 8;
		UnitSetAnimSequencePos(ptUnit, ptSkill->Param[1]);
		return TRUE;
	}
	if (SkillsGetNodeFlags(hSkill) & 2)
	{
		SkillsSetNodeFlags(hSkill, 0);
		ptUnit->nAnimLength = ptSkill->Param[0] << 8;
		UnitSetAnimSequencePos(ptUnit, ptSkill->Param[1]);
		return TRUE;
	}
	if (nFrame == ptSkill->Param[2])
	{
		nSpeed = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel) << 8;
		if (nSpeed <= 256)
			nSpeed = 256;
#line 1126
		PathSetVelocity(ptPath, SkillsCalcPercent(nSpeed, StatsUnitGetValue(ptUnit, 67, 0), 100), D2_THIS_FILE, __LINE__);
		PathSetType(ptPath, 1);
		PathCompute(ptPath, ptUnit, 0);
		SkillsSetNodeFlags(hSkill, 1);
		return TRUE;
	}
	if (nFrame == ptSkill->Param[3])
	{
		ptUnit->nAnimLength = ptSkill->Param[4] << 8;
		UnitSetAnimSequencePos(ptUnit, ptSkill->Param[5]);
	}
	return TRUE;
}

BOOL __fastcall SkillsMonRowDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nUnitX;
	int nUnitY;
	int nStepX;
	int nStepY;
	int nCount;
	int nDX;
	int nDY;
	int nX;
	int nY;
	int i;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nUnitX = ClientUnitGetX(ptUnit);
	nUnitY = ClientUnitGetY(ptUnit);
	nDX = nX - nUnitX;
	nDY = nY - nUnitY;
	if (nDX == 0 && nDY == 0)
		return FALSE;
	nStepX = 0;
	nStepY = 0;
	if (nDX < 0 && nDY < 0)
	{
		nStepX = 2;
		nStepY = -2;
	}
	else if (nDX == 0 && nDY < 0)
		nStepX = 2;
	else if (nDX > 0 && nDY < 0)
	{
		nStepX = 2;
		nStepY = 2;
	}
	else if (nDX > 0 && nDY == 0)
		nStepY = 2;
	else if (nDX > 0 && nDY > 0)
	{
		nStepX = -2;
		nStepY = 2;
	}
	else if (nDX == 0 && nDY > 0)
		nStepX = -2;
	else if (nDX < 0 && nDY > 0)
	{
		nStepX = -2;
		nStepY = -2;
	}
	else if (nDX < 0 && nDY == 0)
		nStepY = -2;
	nCount = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	nDX -= nCount / 2 * nStepX;
	nDY -= nCount / 2 * nStepY;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 3;
	for (i = 0; i < nCount; i++)
	{
		tArgs.hSource = ptUnit;
		tArgs.nX = nUnitX + nDX / 6;
		tArgs.nY = nUnitY + nDY / 6;
		tArgs.nDX = nDX;
		tArgs.nDY = nDY;
		tArgs.nLevel = nLevel;
		tArgs.dwMissile = nMissile;
		MissileSpawnFromArgs(&tArgs);
		nDX += nStepX;
		nDY += nStepY;
	}
	return TRUE;
}

BOOL __fastcall SkillsMonBurstDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	int nMissile;
	int nVelocity;
	int i;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	if (!UnitFindPathTarget(ptUnit))
		return FALSE;
	nVelocity = MissileTblsGetVel(nMissile, nLevel);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 3;
	tArgs.nX = ClientUnitGetX(ptUnit);
	tArgs.nY = ClientUnitGetY(ptUnit);
	tArgs.hSource = ptUnit;
	tArgs.dwMissile = nMissile;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwFlags |= 4;
	tArgs.nVelocity = nVelocity;
	for (i = 0; i < NUM_MON_BURST; i++)
	{
		tArgs.nDX = sganMonBurstX[i];
		tArgs.nDY = sganMonBurstY[i];
		ptMissile = MissileSpawnFromArgs(&tArgs);
		if (ptMissile)
		{
			ParticleSetResumed(ptMissile);
			ParticleSetEndFromBelow(ptMissile, FALSE);
			ParticleSetSpeed(ptMissile, 0, 0, -6, 1);
			ParticleSetEnd(ptMissile, 0, 0, 0, 0);
			ParticleSetPlace(ptMissile, 0, 0, 120);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsMonMosquitoStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	D2SEED tSeed;
	SKILL *hSkill;
	int nCount;
	int nLow;
	int nHigh;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	SeedInit(&tSeed);
	SeedSet(&tSeed, UnitGetId(ptUnit) + UnitGetId(ptTarget));
	nLow = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	nHigh = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[1], nSkill, nLevel);
	nCount = ClientSeedRand(&tSeed, nHigh - nLow) + nLow;
	if (nCount < 1)
		nCount = 1;
	SkillsSetNodeScratchC(hSkill, nCount);
	SkillsSetNodeScratchD(hSkill, UnitGetId(ptTarget));
	SkillsSetNodeScratchE(hSkill, UnitGetType(ptTarget));
	return TRUE;
}

BOOL __fastcall SkillsMonMosquitoDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	SKILL *hSkill;
	int nCount;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	ptTarget = UnitGetFromId(SkillsGetNodeScratchD(hSkill), SkillsGetNodeScratchE(hSkill));
	if (!ptTarget)
	{
		SkillsSetNodeScratchC(hSkill, 0);
		return FALSE;
	}
	if (!UnitTestPositionClear(ptUnit, ptTarget, 0))
		return FALSE;
	nCount = SkillsGetNodeScratchC(hSkill) - 1;
	if (nCount <= 0)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, nCount);
	UnitSetAnimSequencePos(ptUnit, ptSkill->Param[0]);
	ptUnit->nAnimLength = (ptUnit->nAnimLength & ~255) + 256;
	return TRUE;
}

BOOL __fastcall SkillsMonMissileStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsMonSpreadsDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 8225;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nX = ClientUnitGetX(ptUnit);
	tArgs.nY = ClientUnitGetY(ptUnit);
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	SkillsSpawnMissileSpread(ptUnit, &tArgs, 2, 1);
	nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	if (SKILLSMON_TESTMISSILE(nMissile))
	{
		tArgs.dwMissile = nMissile;
		SkillsSpawnMissileSpread(ptUnit, &tArgs, 4, 5);
	}
	return TRUE;
}

BOOL __fastcall SkillsMonQueenDeathDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	int nFrame;
	int nCount;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
	nCount = SkillsGetNodeScratchC(hSkill);
	nFrame = ptUnit->nAnimPos >> 8;
	switch (nFrame)
	{
	case 6:
		UnitSetAnimSequencePos(ptUnit, 7);
		ptUnit->nAnimLength = 12800;
		break;
	case 22:
		if (nCount >= 4)
		{
			UnitSetAnimSequencePos(ptUnit, 40);
			ptUnit->nAnimLength = 4352;
			return TRUE;
		}
		SkillsSetNodeScratchC(hSkill, nCount + 1);
		return TRUE;
	case 30:
		UnitModeChange(ptUnit, 12);
		UnitSetDead(ptUnit);
		return TRUE;
	}
	return TRUE;
}

BOOL __fastcall SkillsMonCurseDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	int nMissile;
	int nRadius;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	SkillsMarkDone(ptUnit);
	nRadius = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = 191;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (!ptMissile)
		return FALSE;
	MissileSetSpawnClass(ptMissile, nMissile);
	MissileSetSpawnRadius(ptMissile, nRadius);
	return TRUE;
}

BOOL __fastcall SkillsMonHellMeteorStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptDown;
	UNIT *ptDownBall;
	UNIT *ptUp;
	UNIT *ptUpBall;
	UNIT *ptLaunchTwo;
	UNIT *ptLaunchOne;

	ptDown = SkillsSpawnMissileAtAim(ptUnit, 336, nSkill, nLevel);
	ptDownBall = SkillsSpawnMissileAtAim(ptUnit, 337, nSkill, nLevel);
	ptUp = SkillsMissileAt(ptUnit, 335, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), nSkill, nLevel);
	ptUpBall = SkillsMissileAt(ptUnit, 337, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), nSkill, nLevel);
	ptLaunchTwo = SkillsMissileAt(ptUnit, 334, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), nSkill, nLevel);
	ptLaunchOne = SkillsMissileAt(ptUnit, 333, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), nSkill, nLevel);
	if (ptUp)
		ParticleSetSpeed(ptUp, 0, 0, 15, 1);
	if (ptUpBall)
		ParticleSetSpeed(ptUpBall, 0, 0, 15, 1);
	if (ptDown)
	{
		ParticleSetPlace(ptDown, 0, 0, 5625);
		ParticleSetSpeed(ptDown, 0, 0, -25, 1);
	}
	if (ptDownBall)
	{
		ParticleSetPlace(ptDownBall, 0, 0, 5625);
		ParticleSetSpeed(ptDownBall, 0, 0, -25, 1);
	}
	if (ptLaunchTwo)
	{
		UnitSetMissileAnimRate(ptLaunchOne, 128);
		UnitSetMissileAnimRate(ptLaunchTwo, 128);
	}
	return TRUE;
}

static __inline BYTE SkillsMonGetVariation(UNIT *ptUnit, int nComponent)
{
	if (UnitGetType(ptUnit) != UNIT_MONSTER || !MonsterData(ptUnit))
		return 0;
	return MonsterData(ptUnit)->abComponentVariations[nComponent];
}

BOOL __fastcall SkillsMonByVariationTenDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	nMissile += SkillsMonGetVariation(ptUnit, 10);
	if (nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!DataTblsGetMissiles(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_lob))
		SkillsMissileArc(ptUnit, nMissile, 0, 0, 0, 0, nSkill, nLevel, 0);
	else
		SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsMonByVariationElevenDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile))
		return FALSE;
	nMissile += SkillsMonGetVariation(ptUnit, 11);
	if (nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!DataTblsGetMissiles(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_lob))
		SkillsMissileArc(ptUnit, nMissile, 0, 0, 0, 0, nSkill, nLevel, 0);
	else
		SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsMonRangedDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	SkillsMarkDone(ptUnit);
	nMissile = SkillsGetRangedAttackCost(ptUnit, &nLevel);
	if (nMissile != 0 && nMissile != 31)
	{
		if (DataTblsGetMissiles(nMissile))
		{
			SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
			return TRUE;
		}
		return FALSE;
	}
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSMON_TESTMISSILE(nMissile) || !DataTblsGetMissiles(nMissile))
		return FALSE;
	if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_lob))
	{
		SkillsMissileArc(ptUnit, nMissile, 0, 0, 0, 0, nSkill, nLevel, 0);
		return TRUE;
	}
	SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
	return TRUE;
}

UNIT *__fastcall SkillsMonUpdateSpiderLay(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	struct PATH *ptPath;
	UNIT *ptMissile;
	GAMEROOM *hRoom;
	BYTE bStep;
	int nLevel;
	int nX;
	int nY;
	int nDX;
	int nDY;

	ptMissile = NULL;
	ptPath = ptUnit->ptPath;
	if (ptPath && StepTestSquareCrossed(ptPath))
	{
		nLevel = SkillsCalcNodeLevel(ptUnit, SkillsFindByKeyAnyItem(ptUnit, 173), 1);
		hRoom = UnitGetPathRoom(ptUnit);
		nX = ClientUnitGetX(ptUnit);
		nY = ClientUnitGetY(ptUnit);
		BYTE abSteps[8] = { 10, 8, 22, 20, 18, 16, 14, 12 };
		bStep = abSteps[MonsterRegionLookupTableB(PathGetTargetFacing(ptPath))];
		MonsterRegionGetOffsetPair(bStep, &nDX, &nDY);
		nX += nDX;
		nY += nDY;
		hRoom = DLightMapFindRoom(hRoom, nX, nY);
		if (!DungeonRoomIsTown(hRoom))
		{
			memset(&tArgs, 0, sizeof(CMISSILEARGS));
			tArgs.dwFlags = 37;
			tArgs.hSource = ptUnit;
			tArgs.nX = nX;
			tArgs.nY = nY;
			tArgs.nDX = nX + nDX * 2;
			tArgs.nDY = nY + nDY * 2;
			tArgs.nVelocity = 3;
			tArgs.nLevel = nLevel;
			tArgs.dwMissile = 143;
			ptMissile = MissileSpawnFromArgs(&tArgs);
			SoundInstCreateOrReuse(1830, ptUnit, 0, 0, 0);
		}
	}
	return ptMissile;
}
