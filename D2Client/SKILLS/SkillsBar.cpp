/* The statement logic of all functions that 1.10 changed follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Skills\\SkillsBar.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"
#include "SkillFuncs.h"
BOOL __fastcall SkillsBarFindLeapPoint(UNIT *ptUnit, int nSkill, int nLevel, int *pnX, int *pnY);

#define STATE_UNINTERRUPTABLE	54
#define NUM_LEAP_STEPS			2

BOOL __fastcall SkillsBarFindPotionStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	return SkillsUnitTestGuardD(ptTarget) != 0;
}

BOOL __fastcall SkillsBarFindPotionDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	SkillsMarkDone(ptUnit);
	MonsterSpawnBleedMissiles(ptTarget, 5, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsBarDoubleSwingStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	SkillsLinkAttackRateList(ptUnit, SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel));
	return TRUE;
}

BOOL __fastcall SkillsBarDoubleSwingDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;
	int nTargetId;

	if ((int)(ptUnit->nSeqPos & 0xFFFFFF00) < 1536)
	{
		SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, UnitGetStateByte(ptUnit)), ptUnit, 4, 0, 0);
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget && ptUnit->ptPath)
			PathTurnToSquare(ptUnit->ptPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), 0);
	}
	else
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		nTargetId = -1;
		if (ptTarget)
			nTargetId = UnitGetId(ptTarget);
		ptTarget = SkillsFindNextUnitNear(ptUnit, 0, 0, 3, 0, nTargetId, NULL);
		if (ptTarget && ptUnit->ptPath)
			PathTurnToSquare(ptUnit->ptPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsBarDoubleThrowDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptWeapon;
	int nMissile;

	ptWeapon = UnitGetActiveWeapon(ptUnit, TRUE);
	if (!ptWeapon)
		return FALSE;
	ITEMSGetTypeThrowable(ptWeapon);
	if ((int)(ptUnit->nSeqPos & 0xFFFFFF00) >= 2304)
		ptUnit->dwFlags0 |= 64;
	if (!ITEMSGetTypeThrowable(ptWeapon) && StatsGetTotalValue(ptWeapon, 125, 0))
		return FALSE;
	nMissile = ITEMSGetTypeMissileType(ptWeapon);
	if (nMissile <= 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (ITEMSIsA(ptWeapon, 38))
	{
		if (!SkillsMissileArc(ptUnit, nMissile, 0, 0, 0, 0, nSkill, nLevel, 0))
			return FALSE;
	}
	else
		SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsBarFindItemStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	return SkillsUnitTestGuardA(ptTarget) != 0;
}

BOOL __fastcall SkillsBarFindItemDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (!UnitTestMonsterSoft(ptTarget))
		return FALSE;
	SkillsMarkDone(ptUnit);
	MonsterSpawnBleedMissiles(ptTarget, 5, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsBarGrimWardDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	GAMECOORD tPoint;
	PTSKILLSTXT ptSkill;
	PTMONSTATS2TXT ptStats2;
	UNIT *ptTarget;
	GAMEROOM *ptRoom;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (!UnitTestMonsterSoft(ptTarget))
		return FALSE;
	SkillsMarkDone(ptUnit);
	tPoint.dwX = ClientUnitGetX(ptTarget);
	tPoint.dwY = ClientUnitGetY(ptTarget);
	ptRoom = UnitGetPathRoom(ptTarget);
	if (!ptRoom)
		return FALSE;
	ptRoom = DLightMapFindRoom(ptRoom, tPoint.dwX, tPoint.dwY);
	if (!ptRoom)
		return FALSE;
	if (!CollisnFindSpawnPointNear(ptRoom, &tPoint, 2, 4096, 1))
		return FALSE;
	if (ptTarget->eType != UNIT_MONSTER)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	ptStats2 = MonStats2GetRec(ptTarget->dwClassId);
	if (!ptStats2)
		return FALSE;
	if (MONSTATS_TESTFLAG(ptStats2, MONSTATS2TXT_FLAG_large))
		nMissile = SKILL_CLTMISSILE(ptSkill, 3);
	else if (MONSTATS_TESTFLAG(ptStats2, MONSTATS2TXT_FLAG_small))
		nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 0x2001;
	tArgs.hSource = ptUnit;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	tArgs.nX = tPoint.dwX;
	tArgs.nY = tPoint.dwY;
	MissileSpawnFromArgs(&tArgs);
	tArgs.dwMissile = 115;
	MissileSpawnFromArgs(&tArgs);
	return TRUE;
}

static BOOL __fastcall SkillsBarTestLeapPoint(UNIT *ptUnit, int nSkill, int nX, int nY)
{
	PTSKILLSTXT ptSkill;
	GAMEROOM *ptRoom;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	ptRoom = UnitGetPathRoom(ptUnit);
	if (!ptRoom)
		return FALSE;
	ptRoom = DLightMapFindRoom(ptRoom, nX, nY);
	if (!ptRoom)
		return FALSE;
	if (!SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_InTown) && DungeonRoomIsTown(ptRoom))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsBarLeapStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	BOOL fMonster;
	UNIT *ptTarget;
	GAMEROOM *ptRoom;
	int nX;
	int nY;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	if (ptUnit == UnitGetPlayer())
	{
		if (StatsGetState(ptUnit, STATE_UNINTERRUPTABLE))
			return FALSE;
#line 442
		if ((int)SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) == nSkill && ((BYTE)SkillsGetNodeFlags(hSkill) & 1))
			return FALSE;
	}
	fMonster = UnitGetType(ptUnit) == UNIT_MONSTER;
	if (fMonster)
	{
		GAMECOORD tPoint;

		ptTarget = UnitFindPathTarget(ptUnit);
		if (!ptTarget)
		{
			if (!SkillsGetAim(ptUnit, &nX, &nY))
				return FALSE;
			SkillsSetNodeScratchF(hSkill, -1);
		}
		else
		{
			nX = ClientUnitGetX(ptTarget);
			nY = ClientUnitGetY(ptTarget);
			nX = 2 * nX - ClientUnitGetX(ptUnit);
			nY = 2 * nY - ClientUnitGetY(ptUnit);
		}
		tPoint.dwX = nX;
		tPoint.dwY = nY;
		if (!CollisnFindSpawnPointNear(UnitGetPathRoom(ptUnit), &tPoint, UnitGetSizeX(ptUnit), 15361, 0))
			return FALSE;
		nX = tPoint.dwX;
		nY = tPoint.dwY;
	}
	else
	{
		if (!SkillsGetAim(ptUnit, &nX, &nY))
			return FALSE;
		if (!SkillsBarTestLeapPoint(ptUnit, nSkill, nX, nY))
			return FALSE;
		if (!SkillsBarFindLeapPoint(ptUnit, nSkill, nLevel, &nX, &nY))
			return FALSE;
	}
	ptRoom = DLightMapFindRoom(UnitGetPathRoom(ptUnit), nX, nY);
	CollisnSetPattern(ptRoom, nX, nY, PathGetCollisionPatternByUnit(ptUnit), 128);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	if (fMonster)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			SkillsSetNodeScratchE(hSkill, UnitGetType(ptTarget));
			SkillsSetNodeScratchF(hSkill, UnitGetId(ptTarget));
		}
	}
	SkillsSetNodeFlags(hSkill, 0x1080);
	SkillsCreateDelayEvent(ptUnit);
	return TRUE;
}

BOOL __fastcall SkillsBarFindLeapPoint(UNIT *ptUnit, int nSkill, int nLevel, int *pnX, int *pnY)
{
	PTSKILLSTXT ptSkill;
	GAMECOORD tPoint;
	GAMEROOM *ptRoom;
	int nUnitX;
	int nUnitY;
	int nRange;
	int nDist;
	int nStepX;
	int nStepY;
	int nTries;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nUnitX = ClientUnitGetX(ptUnit);
	nUnitY = ClientUnitGetY(ptUnit);
	nRange = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	nDist = UnitUtilGetDistance(ptUnit, *pnX, *pnY);
	nDist = ClientMax(nDist, 1);
	if (nDist > nRange)
	{
		nX = *pnX - nUnitX;
		nY = *pnY - nUnitY;
		*pnX = nX * nRange / nDist + nUnitX;
		*pnY = nY * nRange / nDist + nUnitY;
	}
	nStepX = ClientMin(ClientMax(*pnY - nUnitY, -2), 2);
	nStepY = ClientMin(ClientMax(nUnitX - *pnX, -2), 2);
	nTries = 3;
	tPoint.dwX = *pnX;
	tPoint.dwY = *pnY;
	while (nTries)
	{
		ptRoom = DLightMapFindRoom(UnitGetPathRoom(ptUnit), tPoint.dwX, tPoint.dwY);
		ptRoom = CollisnFindSpawnPointNear(ptRoom, &tPoint, UnitGetSizeX(ptUnit), 7177, 1);
		nX = tPoint.dwX;
		nY = tPoint.dwY;
		if (ptRoom && !CollisnTestPatternAny(ptRoom, nX, nY, PathGetCollisionPatternByUnit(ptUnit), 7177) && SkillsAddFieldA(nUnitX, nUnitY, nX, nY, ptRoom, 2052) && (int)UnitUtilGetDistance(ptUnit, nX, nY) <= nRange)
		{
			*pnX = nX;
			*pnY = nY;
			return TRUE;
		}
		nTries--;
		if (nTries == 2)
		{
			tPoint.dwX = *pnX + nStepX;
			tPoint.dwY = *pnY + nStepY;
		}
		else if (nTries == 1)
		{
			tPoint.dwX = *pnX - nStepX;
			tPoint.dwY = *pnY - nStepY;
		}
	}
	if (ptUnit->eType == UNIT_PLAYER)
		UnitSndPlayPlayerEvent(ptUnit, 19);
	return FALSE;
}

BOOL __fastcall SkillsBarSetLeapPath(UNIT *ptUnit, SKILL *hSkill)
{
	PATH *ptPath;
	MONSTATS *ptStats;
	int nVelocity;
	int nX;
	int nY;

	ptPath = ptUnit->ptPath;
	if (!ptPath)
		return FALSE;
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	if (!nX || !nY)
		return FALSE;
	SkillsSetNodeFlags(hSkill, 0x1101);
	PathSetCollisionTestMask(ptPath, 0);
	PathSetCollisionMask(ptPath, 0);
	PathSetTargetCoord(ptPath, nX, nY);
	PathSetType(ptPath, 9);
	if (ptUnit->eType == UNIT_MONSTER)
	{
		ptStats = DataTblsGetMonStats(ptUnit->dwClassId);
		if (!ptStats)
			return FALSE;
		nVelocity = ptStats->Run << 8;
	}
	else
		nVelocity = DataTblsGetCharStats(ptUnit->dwClassId)->RunVelocity << 8;
#line 567
	PathSetVelocity(ptPath, nVelocity, D2_THIS_FILE, __LINE__);
	PathCompute(ptPath, ptUnit, 0);
	return TRUE;
}

static const SKILLLEAPSTEP sgatLeapSteps[NUM_LEAP_STEPS] =
{
	{ 27, -270, 8462 },
	{ 36, -72, 1224 },
};
extern const int gcnLeapSteps = 2;

void __fastcall SkillsBarSetLeapParticles(UNIT *ptUnit, SKILL *hSkill)
{
	PATH *ptPath;
	int nX;
	int nY;
	int nVelocity;
	int nDist;
	int nFrames;
	int nSpeed;
	int i;

	if (!hSkill)
		return;
	ptPath = ptUnit->ptPath;
	if (!ptPath)
		return;
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	nVelocity = (int)PathGetVelocity(ptPath) >> 8;
	if (!nVelocity)
		return;
	nDist = UnitUtilGetDistance(ptUnit, nX, nY);
	if (nDist < 1)
		nDist = 1;
	nFrames = (nDist << 16) / (nVelocity << 12);
	if (nFrames > 1)
		nFrames--;
	for (i = 0; i < NUM_LEAP_STEPS - 1; i++)
		if (nDist < sgatLeapSteps[i].nLimit)
			break;
	nSpeed = sgatLeapSteps[i].nSlope * nDist + sgatLeapSteps[i].nBase;
	if (nSpeed < 500)
		nSpeed = 500;
	ParticleCreateOnUnit(ptUnit);
	ParticleSetAcceleration(ptUnit, 0, 0, -nSpeed, 0);
	ParticleSetFall(ptUnit, 0, nFrames);
}

static void __fastcall SkillsBarSetPathWalking(UNIT *ptUnit, int nX, int nY);

void __fastcall SkillsBarOnLeapEnd(UNIT *ptUnit)
{
	SKILL *hSkill;
	PATH *ptPath;
	DWORD dwMask;
	DWORD dwWalk;
	int nX;
	int nY;

	ptPath = ptUnit->ptPath;
	dwMask = PathGetCollisionMask(ptPath);
	dwWalk = UnitGetType(ptUnit) == UNIT_MONSTER ? 256 : 128;
	if (dwMask == dwWalk)
		return;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	nX = hSkill ? SkillsGetNodeScratchC(hSkill) : ClientUnitGetX(ptUnit);
	nY = hSkill ? SkillsGetNodeScratchD(hSkill) : ClientUnitGetY(ptUnit);
	CollisnClearPattern(UnitGetPathRoom(ptUnit), nX, nY, PathGetCollisionPatternByUnit(ptUnit), dwWalk);
	UnitWarpToPoint(ptUnit, nX, nY, 0);
	SkillsBarSetPathWalking(ptUnit, nX, nY);
}

static void __fastcall SkillsBarSetPathWalking(UNIT *ptUnit, int nX, int nY)
{
	DWORD eType;
	PATH *ptPath;
	GAMEROOM *hRoom;

	eType = UnitGetType(ptUnit);
	ptPath = ptUnit->ptPath;
	hRoom = UnitGetPathRoom(ptUnit);
	if (!ptPath || !hRoom)
		return;
	if (eType == UNIT_MONSTER)
	{
		if (nX && nY)
			CollisnClearPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(ptUnit), 256);
		PathSetCollisionMask(ptPath, 256);
		PathSetCollisionTestMask(ptPath, 15361);
		PathSetType(ptPath, 2);
	}
	else
	{
		if (nX && nY)
			CollisnClearPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(ptUnit), 128);
		PathSetCollisionMask(ptPath, 128);
		PathSetCollisionTestMask(ptPath, 7177);
		PathSetType(ptPath, 7);
	}
	if (UnitIsDead(ptUnit))
		PathReplaceCollisionMask(ptUnit, 0);
}

static BOOL __fastcall SkillsBarUpdateLeap(UNIT *ptUnit, SKILL *hSkill, BOOL fDust);

BOOL __fastcall SkillsBarLeapDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	DWORD dwFlags;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
	if (!hSkill)
		return FALSE;
	dwFlags = SkillsGetNodeFlags(hSkill);
	if ((dwFlags & 256) && !SkillsBarUpdateLeap(ptUnit, hSkill, TRUE))
		return FALSE;
	if (dwFlags & 128)
	{
		SkillsBarSetLeapPath(ptUnit, hSkill);
		SkillsBarSetLeapParticles(ptUnit, hSkill);
		return TRUE;
	}
	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		SkillsSetNodeFlags(hSkill, 0x1000);
	return TRUE;
}

static void __fastcall SkillsBarLeaperRunOn(UNIT *ptUnit, SKILL *hSkill, int nX, int nY)
{
	PATH *ptPath;
	UNIT *ptTarget;
	GAMEROOM *ptRoom;

	ptPath = ptUnit->ptPath;
	if (!ptPath)
		return;
	ptTarget = UnitGetFromId(SkillsGetNodeScratchF(hSkill), SkillsGetNodeScratchE(hSkill));
	if (!ptTarget)
		return;
	SkillsSetNodeFlags(hSkill, 1);
	UnitSetAnimSequencePos(ptUnit, 12);
	ptUnit->nAnimLength = (ptUnit->nAnimLength & 0xFFFFFF00) + 256;
	PathUnitSetPeriodicRecalc(ptUnit, 0);
	StepSnapToSquare(ptPath);
	PathSetDistMax(ptPath, 5);
	PathSetStopDistance(ptPath, 1);
	PathSetTarget(ptPath, 0);
	nX = 3 * nX - 2 * ClientUnitGetX(ptTarget);
	nY = 3 * nY - 2 * ClientUnitGetY(ptTarget);
	ptRoom = DLightMapFindRoom(UnitGetPathRoom(ptUnit), nX, nY);
	if (ptRoom && DungeonRoomIsTown(ptRoom))
		return;
	PathSetTargetCoord(ptPath, nX, nY);
	PathSetType(ptPath, 11);
	PathSetSquareCountdown(ptPath, 5);
	PathCompute(ptPath, ptUnit, 0);
}

static BOOL __fastcall SkillsBarUpdateLeap(UNIT *ptUnit, SKILL *hSkill, BOOL fDust)
{
	int nX;
	int nY;
	int nHeight;
	BOOL fMonster;
	int nClass;
	int nFrame;

	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	nHeight = ParticleGetUpWhole(ptUnit);
	fMonster = UnitGetType(ptUnit) == UNIT_MONSTER;
	if (fMonster)
		nClass = MonsterGetBaseClass(ptUnit);
	else
		nClass = -1;
	if (nHeight && ((int)ClientUnitGetX(ptUnit) != nX || (int)ClientUnitGetY(ptUnit) != nY))
	{
		if (fMonster)
		{
			nFrame = 0;
			if (nClass == 78)
				nFrame = 8;
			else if (nClass == 540)
				nFrame = UnitUtilGetDistance(ptUnit, nX, nY) < 2 ? 12 : 10;
			UnitSetAnimSequencePos(ptUnit, nFrame);
			ptUnit->nAnimLength = (ptUnit->nAnimLength & 0xFFFFFF00) + 256;
			return FALSE;
		}
		UnitSetAnimSequencePos(ptUnit, 10);
		ptUnit->nAnimLength = (ptUnit->nAnimLength & 0xFFFFFF00) + 256;
		return FALSE;
	}
	SkillsBarSetPathWalking(ptUnit, nX, nY);
	ParticleSetPlace(ptUnit, 0, 0, 0);
	if (fDust)
		GfxUnitAddOverlay(ptUnit, 80, 2, 0, 0, 0, 0, 0);
	if (fMonster)
	{
		SoundInstCreateOrReuse(UnitSndGetFootstepSound(ptUnit, TRUE), ptUnit, 0, 0, 0);
		if (nClass == 78)
			SkillsBarLeaperRunOn(ptUnit, hSkill, nX, nY);
		return TRUE;
	}
	SoundInstCreateOrReuse(UnitSndGetFootstepSound(ptUnit, TRUE), ptUnit, 0, 0, 0);
	SoundInstCreateOrReuse(2517, ptUnit, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsBarLeapAttackStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	UNIT *ptTarget;
	GAMEROOM *hRoom;
	DWORD dwPattern;
	int nX;
	int nY;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
	if (!hSkill)
		return FALSE;
	if (ptUnit == UnitGetPlayer())
	{
		if (StatsGetState(ptUnit, STATE_UNINTERRUPTABLE))
			return FALSE;
#line 922
		if ((int)SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) == nSkill && ((BYTE)SkillsGetNodeFlags(hSkill) & 1))
			return FALSE;
	}
	ptTarget = UnitFindPathTarget(ptUnit);
	nX = 0;
	nY = 0;
	if (!SkillsGetFieldPastTarget(ptUnit, ptTarget, &nX, &nY))
	{
		if (ptTarget && UnitTestPositionClear(ptUnit, ptTarget, 0))
			return SkillsSetModeAtTarget(ptUnit, ptTarget);
		if (UnitGetType(ptUnit) != UNIT_MONSTER)
			UnitSndPlayPlayerEvent(ptUnit, 19);
		return FALSE;
	}
	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return FALSE;
	dwPattern = PathGetCollisionPatternByUnit(ptUnit);
	CollisnSetPattern(hRoom, nX, nY, dwPattern, 128);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	if (ptTarget)
	{
		SkillsSetNodeScratchE(hSkill, UnitGetType(ptTarget));
		SkillsSetNodeScratchF(hSkill, UnitGetId(ptTarget));
	}
	else
		SkillsSetNodeScratchE(hSkill, 6);
	SkillsSetNodeFlags(hSkill, 0x1080);
	SkillsCreateDelayEvent(ptUnit);
	return TRUE;
}

BOOL __fastcall SkillsBarLeapAttackDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	DWORD dwFlags;
	DWORD dwType;
	DWORD dwId;
	UNIT *ptTarget;
	BOOL fHit;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
	if (!hSkill)
		return FALSE;
	fHit = FALSE;
	dwFlags = SkillsGetNodeFlags(hSkill);
	if (dwFlags & 256)
	{
		if (!SkillsBarUpdateLeap(ptUnit, hSkill, TRUE))
			return FALSE;
		dwType = SkillsGetNodeScratchE(hSkill);
		dwId = SkillsGetNodeScratchF(hSkill);
		ptTarget = NULL;
		if (dwType != 6)
			ptTarget = UnitGetFromId(dwId, dwType);
		if (!ptTarget)
			ptTarget = SkillsFindNextUnitNear(ptUnit, 0, 0, 3, 0, -1, NULL);
		if (ptTarget)
		{
			UnitSetTarget(ptUnit, ptTarget);
			UnitTurnToFollowed(ptUnit, 0);
			SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, UnitGetStateByte(ptUnit)), ptUnit, 0, 0, 0);
			fHit = TRUE;
		}
		else
			ptUnit->nAnimLength = 1024;
	}
	if (dwFlags & 128)
	{
		SkillsBarSetLeapPath(ptUnit, hSkill);
		SkillsBarSetLeapParticles(ptUnit, hSkill);
		return TRUE;
	}
	SkillsSetNodeFlags(hSkill, 0x1000);
	return fHit;
}

void __fastcall SkillsBarDrawWhirlingUnit(UNIT *ptUnit, DWORD dwLight, DWORD dwPreDraw)
{
	int nScreenY;
	int nScreenX;
	PATH *hPath;
	DWORD dwDirection;
	int nTurned;

	hPath = ptUnit->ptPath;
	if (!hPath)
		return;
	dwDirection = PathGetFacing(hPath) & 255;
	if (dwPreDraw)
		nTurned = (int)(dwDirection + 21) % 64;
	else
		nTurned = (int)(dwDirection + 42) % 64;
	PathSetFacingImmediate(hPath, nTurned);
	if (D2GfxGetPerspective())
	{
		D2GfxScaleProjectPointDepth(UnitGetXFixed(ptUnit), UnitGetYFixed(ptUnit), 96, &nScreenX, &nScreenY, 0);
		nScreenX += ScrollGetOffsetX();
		nScreenY += ScrollGetOffsetY();
	}
	else
	{
		nScreenX = UnitGetScreenX(ptUnit);
		nScreenY = UnitGetScreenY(ptUnit);
	}
	GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, UnitGetType(ptUnit) == UNIT_PLAYER, 0);
	PathSetFacingImmediate(hPath, dwDirection);
}

BOOL __fastcall SkillsBarWhirlwindStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	PATH *ptPath;
	UNIT *ptTarget;
	TARGETCOORD *ptPoints;
	PTCHARSTATSTXT ptStats;
	BOOL fPlayer;
	DWORD dwTestMask;
	DWORD dwMask;
	int nSteps;
	int nX;
	int nY;

	if (UnitGetType(ptUnit) != UNIT_PLAYER && UnitGetType(ptUnit) != UNIT_MONSTER)
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
	ptPath = ptUnit->ptPath;
	if (!hSkill || !ptPath)
		return FALSE;
	if (ptUnit == UnitGetPlayer())
	{
#line 1113
		if ((int)SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) == nSkill && ((BYTE)SkillsGetNodeFlags(hSkill) & 1))
			return FALSE;
		if (StatsGetState(ptUnit, STATE_UNINTERRUPTABLE))
			return FALSE;
	}
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && UnitTestPositionClear(ptUnit, ptTarget, 0))
		return SkillsSetModeAtTarget(ptUnit, ptTarget);
	fPlayer = UnitGetType(ptUnit) == UNIT_PLAYER;
	dwTestMask = fPlayer ? 7177 : 15361;
	dwMask = fPlayer ? 128 : 256;
	PathSetCollisionTestMask(ptPath, 3073);
	PathSetType(ptPath, 7);
	if (!PathCompute(ptPath, ptUnit, 0))
	{
		PathSetCollisionTestMask(ptPath, dwTestMask);
		return FALSE;
	}
	if (fPlayer)
	{
		ptStats = DataTblsGetCharStats(ptUnit->dwClassId);
		if (ptStats)
			PathSetVelocity(ptPath, ptStats->WalkVelocity << 8, D2_THIS_FILE, 1161);
	}
	else
		PathSetVelocity(ptPath, DataTblsGetMonStats(ptUnit->dwClassId)->nVelocity << 8, D2_THIS_FILE, 1167);
	PathSetCollisionTestMask(ptPath, 1025);
	nSteps = PathGetSteps(ptPath, &ptPoints);
	if (!nSteps)
	{
		PathSetCollisionTestMask(ptPath, dwTestMask);
		return FALSE;
	}
	nX = ptPoints[nSteps - 1].wX;
	nY = ptPoints[nSteps - 1].wY;
	CollisnSetPattern(UnitGetPathRoom(ptUnit), nX, nY, PathGetCollisionPatternByUnit(ptUnit), dwMask);
	SkillsSetNodeFlags(hSkill, 1);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	SkillsCreateDelayEvent(ptUnit);
	return TRUE;
}

BOOL __fastcall SkillsBarWhirlwindDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PATH *ptPath;
	SKILL *hSkill;
	BOOL fPlayer;
	DWORD dwMask;
	DWORD dwFlags;
	int nX;
	int nY;

	ptPath = ptUnit->ptPath;
	hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
	if (hSkill && ptPath)
	{
		fPlayer = UnitGetType(ptUnit) == UNIT_PLAYER;
		dwMask = fPlayer ? 128 : 256;
		nX = SkillsGetNodeScratchC(hSkill);
		nY = SkillsGetNodeScratchD(hSkill);
		dwFlags = SkillsGetNodeFlags(hSkill);
		if ((dwFlags & 3) == 3)
		{
			CollisnClearPattern(UnitGetPathRoom(ptUnit), nX, nY, PathGetCollisionPatternByUnit(ptUnit), dwMask);
			PathSetCollisionMask(ptPath, dwMask);
			PathSetCollisionTestMask(ptPath, fPlayer ? 7177 : 15361);
			SkillsSetNodeFlags(hSkill, 0);
			SoundInstStopByHandle(UnitSndFindInstanceInGroup(ptUnit, 2531));
		}
		else if (dwFlags & 1)
		{
			UnitSetAnimSequencePos(ptUnit, 3);
			ptUnit->nAnimLength = 1280;
		}
		return TRUE;
	}
	return FALSE;
}

void __fastcall SkillsBarOnWhirlwindEnd(UNIT *ptUnit, int nSkill)
{
	SKILL *hSkill;
	DWORD dwFlags;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
	if (hSkill)
	{
		dwFlags = SkillsGetNodeFlags(hSkill);
		if (dwFlags & 1)
			SkillsSetNodeFlags(hSkill, dwFlags | 2);
	}
	SoundInstStopByHandle(UnitSndFindInstanceInGroup(ptUnit, 2531));
}
