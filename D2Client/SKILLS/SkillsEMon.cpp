/* The statement logic of all functions but SkillsEMonMissileOnEachDo follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\SKILLS\\SkillsEMon.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"
#include "SkillFuncs.h"

#define STATE_INFERNO	12
#define SKILL_VINETRAIL	294

BOOL __fastcall SkillsEMonCrossMissileDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	int nMissile;
	int nX;
	int nY;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	SkillsMarkDone(ptUnit);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 2;
	tArgs.dwMissile = nMissile;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.nDX = nX - ClientUnitGetX(ptUnit);
	tArgs.nDY = nY - ClientUnitGetY(ptUnit);
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (!ptMissile)
		return FALSE;
	MissileSetScratchFirst(ptMissile, -tArgs.nDY);
	MissileSetScratchSecond(ptMissile, tArgs.nDX);
	return TRUE;
}

static const int sganThrowVelocity[5] = { -2, -1, 0, 1, 2 };

BOOL __fastcall SkillsEMonThrowDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	PTMISSILESTXT ptMissileTxt;
	UNIT *ptTarget;
	UNIT *ptMissile;
	int nMissile;
	int nOther;
	int nHeight;
	int nFrames;
	int nAnimRate;
	int nSpeed;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	ptMissileTxt = &sgptDataTables->ptMissilesTxt[nMissile];
	if (!ptMissileTxt)
		return FALSE;
	nOther = SKILL_CLTMISSILE(ptSkill, 2);
	if (nOther < 0 || nOther >= sgptDataTables->nNumMissiles)
		nOther = -1;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		PathSetTargetCoord(ptUnit->ptPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget));
		UnitTurnToFollowed(ptUnit, TRUE);
	}
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	if (!ptTarget)
		UnitPathSetExtra(ptUnit, nX, nY);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 0x25;
	tArgs.hSource = ptUnit;
	tArgs.nX = ClientUnitGetX(ptUnit);
	tArgs.nY = ClientUnitGetY(ptUnit);
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	nHeight = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel) + ParticleGetUpWhole(ptUnit);
	nFrames = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[1], nSkill, nLevel) + ptMissileTxt->Param[1];
	nAnimRate = ptMissileTxt->AnimLen << 8;
	nSpeed = -nHeight * 2;
	if (nFrames)
	{
		nAnimRate /= nFrames;
		nSpeed /= nFrames;
	}
	tArgs.dwMissile = nMissile;
	if (nOther > 0 && ClientSeedRand(&ptUnit->tSeed, 2))
		tArgs.dwMissile = nOther;
	tArgs.nVelocity = ptMissileTxt->Vel + sganThrowVelocity[ClientSeedRand(&ptUnit->tSeed, 5)];
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
	{
		PathSetDistMax(ptMissile->ptPath, nFrames);
		UnitSetMissileAnimRate(ptMissile, nAnimRate);
		MissileSetRange(ptMissile, nFrames);
		MissileSetRangeLeft(ptMissile, nFrames);
		ParticleSetPlace(ptMissile, 0, 0, nHeight);
		ParticleUpdate(ptMissile);
		ParticleSetSpeed(ptMissile, 0, 0, nSpeed, 1);
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonSinkDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	int nMissile;
	int nRange;
	int nHeight;
	int nSpeed;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	SkillsMarkDone(ptUnit);
	ptMissile = MissileSpawnFromOwnerAtTarget(ptUnit, nMissile, nSkill, nLevel);
	if (!ptMissile)
		return FALSE;
	nRange = MissileGetRange(ptMissile);
	nHeight = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[1], nSkill, nLevel) + ParticleGetUpWhole(ptUnit);
	if (nRange)
		nSpeed = -(nHeight / nRange);
	else
		nSpeed = -(nHeight / 2);
	ParticleSetPlace(ptMissile, 0, 0, nHeight);
	ParticleSetSpeed(ptMissile, 0, 0, nSpeed, 1);
	ParticleUpdate(ptMissile);
	return TRUE;
}

BOOL __fastcall SkillsEMonTauntStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (ptSkill->prgsound > 0)
		SoundInstCreateOrReuse(ptSkill->prgsound, NULL, 0, 0, 0);
	SkillsSpawnMissileAtAim(ptUnit, 546, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsEMonCatapultStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	PTMISSILESTXT ptMissileTxt;
	UNIT *ptMissile;
	int nMissile;
	int nFrames;
	int nFall;
	int nDX;
	int nDY;
	int nFarX;
	int nFarY;
	int nStepX;
	int nStepY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	ptMissileTxt = &sgptDataTables->ptMissilesTxt[nMissile];
	if (!ptMissileTxt)
		return FALSE;
	nDX = 0;
	nDY = 0;
	MonsterGetTypeDirection(ptUnit, &nDX, &nDY);
	if (!nDX && !nDY)
		return FALSE;
	ptMissile = SkillsSpawnMissileAtAim(ptUnit, nMissile, nSkill, nLevel);
	if (!ptMissile)
		return FALSE;
	nFrames = ptMissileTxt->nRange;
	if (nFrames < 1)
		nFrames = 1;
	nFall = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel);
	nFarX = -(nDX * nFrames);
	nFarY = -(nDY * nFrames);
	DungeonCalcSubtileToScreen(&nFarX, &nFarY);
	nStepX = nDX;
	nStepY = nDY;
	DungeonCalcSubtileToScreen(&nStepX, &nStepY);
	ParticleSetPlace(ptMissile, nFarX, nFarY, nFall * nFrames);
	ParticleSetSpeed(ptMissile, nStepX, nStepY, -nFall, 1);
	ParticleUpdate(ptMissile);
	return TRUE;
}

BOOL __fastcall SkillsEMonAtSelfStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return TRUE;
	SkillsMissileAt(ptUnit, nMissile, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsEMonAtSelfDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	if (nMissile >= 0 && nMissile < sgptDataTables->nNumMissiles)
		return SkillsMissileAt(ptUnit, nMissile, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), nSkill, 1) != NULL;
	return TRUE;
}

BOOL __fastcall SkillsEMonAtTargetDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	UNIT *ptTarget;
	int nMissile;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	if (nMissile >= 0 && nMissile < sgptDataTables->nNumMissiles)
	{
		ptMissile = SkillsSpawnMissileAtAim(ptUnit, nMissile, nSkill, 1);
		if (!ptMissile)
			return FALSE;
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			ParticleCreateOnUnit(ptMissile);
			GfxUnitLoadCelOffsets(ptTarget, 14, &nX, &nY);
			ParticleSetPlace(ptMissile, nX, 0, -nY);
		}
	}
	return TRUE;
}

static const int sgaanBurst[2][8] =
{
	{ 0, 0, 1, -1, 1, -1, -1, 1 },
	{ 1, -1, 0, 0, 1, -1, 1, -1 },
};

static BOOL __fastcall SkillsEMonSpawnTurned(UNIT *ptUnit, int nMissile, int nSkill, int nLevel, BOOL fDead)
{
	UNIT *ptMissile;
	PATH *ptPath;
	BYTE nDir;

	ptMissile = SkillsMissileAt(ptUnit, nMissile, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), nSkill, nLevel);
	if (!ptMissile)
		return FALSE;
	nDir = UnitGetPathFlagByte(ptUnit);
	ptPath = ptMissile->ptPath;
	PathSetFacingImmediate(ptPath, nDir);
	PathSetFacingFree(ptPath, 0);
	if (fDead)
		UnitSetDead(ptMissile);
	return TRUE;
}

static BOOL __fastcall SkillsEMonSpawnBurst(UNIT *ptUnit, int nMissile, int nSkill, int nLevel, int nCount)
{
	CMISSILEARGS tArgs;
	int i;

	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 3;
	tArgs.hSource = ptUnit;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	tArgs.pfnModify = SkillsSorOnMissileMadeSetPath;
	if (!SkillsGetAim(ptUnit, &tArgs.nX, &tArgs.nY))
		return FALSE;
	for (i = 0; i < nCount; i++)
	{
		tArgs.nDX = sgaanBurst[0][i % 8];
		tArgs.nDY = sgaanBurst[1][i % 8];
		tArgs.dwModifyArg = i;
		MissileSpawnFromArgs(&tArgs);
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonBurstStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	SkillsMarkDone(ptUnit);
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (nMissile >= 0 && nMissile < sgptDataTables->nNumMissiles)
		SkillsEMonSpawnTurned(ptUnit, nMissile, nSkill, nLevel, FALSE);
	nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	if (nMissile >= 0 && nMissile < sgptDataTables->nNumMissiles)
		SkillsEMonSpawnBurst(ptUnit, nMissile, nSkill, nLevel, SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel));
	return TRUE;
}

BOOL __fastcall SkillsEMonShakeDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	int nStrength;
	int nBegin;
	int nHold;
	int nEnd;

	nStrength = SkillsGetParam(nSkill, 0);
	nBegin = SkillsGetParam(nSkill, 1) * 1000 / 25;
	nHold = SkillsGetParam(nSkill, 2) * 1000 / 25;
	nEnd = SkillsGetParam(nSkill, 3) * 1000 / 25;
	ViewStartShake(nStrength, nBegin, nHold, nEnd);
	return TRUE;
}

BOOL __fastcall SkillsEMonRowDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	PTMISSILESTXT ptMissileTxt;
	UNIT *ptMissile;
	int nMissile;
	int nDist;
	int nUnitX;
	int nUnitY;
	int nDirX;
	int nDirY;
	int nStep;
	int nDelay;
	int nPos;
	int nCount;
	int nRange;
	int nAnimRate;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	ptMissileTxt = DataTblsGetMissiles(nMissile);
	if (!ptMissileTxt)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nDist = UnitUtilGetDistance(ptUnit, nX, nY);
	if (nDist < 1)
		nDist = 1;
	nUnitX = ClientUnitGetX(ptUnit);
	nUnitY = ClientUnitGetY(ptUnit);
	nDirX = 100 * (nX - nUnitX) / nDist;
	nDirY = 100 * (nY - nUnitY) / nDist;
	nStep = ptMissileTxt->Param[0] < 1 ? 1 : ptMissileTxt->Param[0];
	nDelay = ptMissileTxt->Param[1] < 1 ? 1 : ptMissileTxt->Param[1];
	nPos = nStep;
	nCount = 0;
	while (nPos < nDist)
	{
		ptMissile = SkillsMissileAt(ptUnit, nMissile, nUnitX + nPos * nDirX / 100, nUnitY + nPos * nDirY / 100, nSkill, nLevel);
		if (ptMissile)
		{
			PathSetFacingSmoothed(ptMissile->ptPath, UnitGetPathFlagByte(ptUnit));
			nRange = MissileGetRange(ptMissile);
			MissileSetRange(ptMissile, nRange + nCount * nDelay);
			MissileSetRangeLeft(ptMissile, nRange + nCount * nDelay);
			MissileSetActivateAt(ptMissile, nRange - nCount * nDelay);
			ptMissile->dwFlags |= 0x40000;
		}
		nPos += nStep;
		nCount++;
	}
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (nMissile >= 0 && nMissile < sgptDataTables->nNumMissiles)
	{
		ptMissile = SkillsSpawnMissileAtAim(ptUnit, nMissile, nSkill, nLevel);
		if (!ptMissile)
			return FALSE;
		nAnimRate = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
		if (nAnimRate > 0)
			UnitSetMissileAnimRate(ptMissile, nAnimRate);
		nRange = MissileGetRange(ptMissile);
		MissileSetRange(ptMissile, nRange + nCount * nDelay);
		MissileSetRangeLeft(ptMissile, nRange + nCount * nDelay);
		MissileSetActivateAt(ptMissile, nRange - nCount * nDelay);
		ptMissile->dwFlags |= 0x40000;
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonFlameStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	SKILL *hSkill;
	int nFrames;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nFrames = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[1], nSkill, nLevel);
	if (nFrames < 1)
		nFrames = 1;
	SkillsSetNodeScratchC(hSkill, GameGetFrame() + nFrames);
	if (!StatsGetState(ptUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(ptUnit, STATE_INFERNO, TRUE);
	return TRUE;
}

BOOL __fastcall SkillsEMonFlameDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	SKILL *hSkill;
	DWORD dwEnd;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	dwEnd = SkillsGetNodeScratchC(hSkill);
	if (GameGetFrame() > dwEnd)
	{
		StatsUnitSetActiveStateBit(ptUnit, STATE_INFERNO, FALSE);
		return FALSE;
	}
	ptMissile = SkillsSorSpawnInfernoFlame(ptUnit, nSkill, nLevel);
	if (!ptMissile)
		return FALSE;
	ParticleCreateOnUnit(ptMissile);
	ParticleSetPlace(ptMissile, 0, 0, SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel));
	ParticleSetEndFromBelow(ptMissile, TRUE);
	if (ptUnit)
		ptUnit->dwFlags0 &= ~64;
	return TRUE;
}

BOOL __fastcall SkillsEMonKeepPlaceStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, ClientUnitGetX(ptTarget));
	SkillsSetNodeScratchD(hSkill, ClientUnitGetY(ptTarget));
	return TRUE;
}

BOOL __fastcall SkillsEMonKeptPlaceDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	SKILL *hSkill;
	int nMissile;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	if (!nX || !nY)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (nMissile >= 0 && nMissile < sgptDataTables->nNumMissiles)
	{
		ptMissile = SkillsMissileAt(ptUnit, nMissile, nX, nY, nSkill, nLevel);
		if (!ptMissile)
			return FALSE;
		if (ptSkill->prgsound > 0)
			SoundInstCreateOrReuse(ptSkill->prgsound, ptMissile, 0, 0, 0);
	}
	nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	if (nMissile >= 0 && nMissile < sgptDataTables->nNumMissiles)
		SkillsMissileAt(ptUnit, nMissile, nX, nY, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsEMonKeepBodyStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (hSkill)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget && SkillsUnitTestGuardD(ptTarget))
		{
			SkillsSetNodeScratchC(hSkill, ClientUnitGetX(ptTarget));
			SkillsSetNodeScratchD(hSkill, ClientUnitGetY(ptTarget));
			SkillsSetNodeScratchE(hSkill, UnitGetClass(ptTarget));
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall SkillsEMonKeptBodyDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	SKILL *hSkill;
	int nMissile;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	if (!nX || !nY)
		return FALSE;
	PathSetTargetCoord(ptUnit->ptPath, nX, nY);
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (nMissile >= 0 && nMissile < sgptDataTables->nNumMissiles)
		SkillsMissileAt(ptUnit, nMissile, nX, nY, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsEMonFollowMountDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptMount;

	ptMount = UnitFindReferenced(ptUnit);
	if (!ptMount)
		return FALSE;
	StepRideHorse(ptUnit, ptMount);
	return TRUE;
}

static BOOL __fastcall SkillsEMonTestTrailMissile(UNIT *ptUnit, void *pParam);

BOOL __fastcall SkillsEMonTrailDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	SKILL *hSkill;
	BOOL fPlace;
	int nMissile;
	int nCount;
	int nMax;
	int nX;
	int nY;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(ptUnit, SKILL_VINETRAIL);
	if (!hSkill)
	{
#line 860
		SkillsSetSkillLevel(ptUnit, SKILL_VINETRAIL, 1, 0, D2_THIS_FILE, __LINE__);
		hSkill = SkillsFindByKeyAnyItem(ptUnit, SKILL_VINETRAIL);
		if (!hSkill)
			return FALSE;
	}
#line 868
	nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	nLevel = SkillsCalcNodeLevel(ptUnit, hSkill, TRUE);
	nCount = SkillsGetNodeScratchC(hSkill);
	SkillsSetNodeScratchC(hSkill, nCount + 1);
	nX = SkillsGetNodeScratchD(hSkill);
	nY = SkillsGetNodeScratchE(hSkill);
	fPlace = FALSE;
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (nCount >= SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[1], nSkill, nLevel))
		fPlace = TRUE;
	nMax = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[1], nSkill, nLevel);
	if ((int)UnitUtilGetDistance(ptUnit, nX, nY) >= nMax)
		fPlace = TRUE;
	switch (ptUnit->dwMode)
	{
	case 1:
		if (fPlace)
		{
			ptMissile = UnitUtilFindUnitAtPoint(UnitGetPathRoom(ptUnit), ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), SkillsEMonTestTrailMissile, NULL, 1);
			if (ptMissile)
				ClientKillMissile(ptMissile, NULL, FALSE);
		}
		nMissile = SKILL_CLTMISSILE(ptSkill, 4);
		break;
	case 2:
		nMissile = SKILL_CLTMISSILE(ptSkill, 3) + ClientSeedRand(&ptUnit->tSeed, 2);
		break;
	default:
		return TRUE;
	}
	if (fPlace && nMissile > 0)
	{
		SkillsSetNodeScratchC(hSkill, 0);
		SkillsSetNodeScratchD(hSkill, ClientUnitGetX(ptUnit));
		SkillsSetNodeScratchE(hSkill, ClientUnitGetY(ptUnit));
		SkillsEMonSpawnTurned(ptUnit, nMissile, nSkill, nLevel, TRUE);
	}
	return TRUE;
}

static BOOL __fastcall SkillsEMonTestTrailMissile(UNIT *ptUnit, void *pParam)
{
	if (UnitGetType(ptUnit) != UNIT_MISSILE)
		return FALSE;
	return UnitGetClass(ptUnit) == 468;
}

BOOL __fastcall SkillsEMonTargetBleedDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (SKILL_CLTMISSILE(ptSkill, 2) < 0 || SKILL_CLTMISSILE(ptSkill, 2) >= sgptDataTables->nNumMissiles)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	MonsterSpawnBleedMissiles(ptTarget, 3, 0);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwMissile = SKILL_CLTMISSILE(ptSkill, 2);
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.hSource = ptTarget;
	tArgs.hSpawnLocation = ptTarget;
	MissileSpawnFromArgs(&tArgs);
	return TRUE;
}

BOOL __fastcall SkillsEMonWallDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	int nMissile;
	int nCount;
	int nRange;
	int nX;
	int nY;
	int nDX;
	int nDY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nCount = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	nDX = nX - ClientUnitGetX(ptUnit);
	nDY = nY - ClientUnitGetY(ptUnit);
	SkillsCalcStepLonger(&nDX, &nDY);
	SkillsCalcStepTurnShort(&nDX, &nDY);
	nX += -(nDX * nCount / 2);
	nY += -(nDY * nCount / 2);
	nRange = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[1], nSkill, nLevel);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 32;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	tArgs.nRange = nRange;
	for (; nCount > 0; nCount--)
	{
		tArgs.nDX = nX;
		tArgs.nDY = nY;
		ptMissile = MissileSpawnFromArgs(&tArgs);
		if (ptMissile)
			SkillsSorSetFlameAnimRate(ptMissile, MissileGetRange(ptMissile));
		nX += nDX;
		nY += nDY;
	}
	if (StatsGetState(ptUnit, STATE_INFERNO))
	{
		UnitSetAnimSequencePos(ptUnit, 8);
		ptUnit->nAnimLength = 0x600;
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonCrossAimDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptMissile;
	int nMissile;
	int nX;
	int nY;
	int nDX;
	int nDY;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	ptMissile = SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
	if (!ptMissile)
		return FALSE;
	nDX = nX - ClientUnitGetX(ptUnit);
	nDY = nY - ClientUnitGetY(ptUnit);
	MissileSetScratchFirst(ptMissile, -nDY);
	MissileSetScratchSecond(ptMissile, nDX);
	return TRUE;
}

BOOL __fastcall SkillsEMonMissileOnEachDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	UNIT *ptMissile;
	int nRadius;
	int nX;
	int nY;
	int nRange;
	int i;

	nRadius = SkillsCalcParamByLevel(285, 4, nLevel);
	nX = ClientUnitGetX(ptUnit);
	nY = ClientUnitGetY(ptUnit);
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.dwFlags = 12290;
	tArgs.hExcluded = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRadius;
	UnitFindsInit(0, &tFind, UnitGetPathRoom(ptUnit), nX, nY, nRadius, 0, &tArgs);
	tFind.dwFlags = tArgs.dwFlags;
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		ptMissile = SkillsMissileAt(ptUnit, 587, ClientUnitGetX(tFind.phUnitsArray[i]), ClientUnitGetY(tFind.phUnitsArray[i]), nSkill, nLevel);
		if (ptMissile)
		{
			nRange = MissileGetRange(ptMissile);
			nRange = ClientSeedRand(&ptUnit->tSeed, 20) + nRange - 10;
			MissileSetRange(ptMissile, nRange);
			MissileSetRangeLeft(ptMissile, nRange);
		}
	}
	UnitFindsFreeArray(&tFind);
	return TRUE;
}
