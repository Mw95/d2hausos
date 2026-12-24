/* The statement logic of all functions but SkillsPalDrawChargeTrail follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Skills\\SkillsPal.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"
#include "SkillFuncs.h"

#define SKILLSPAL_TESTMISSILE(nMissile)	((nMissile) >= 0 && (nMissile) < sgptDataTables->nNumMissiles)
#define STATE_UNINTERRUPTABLE	54
#define NUM_CHARGE_FRAMES		8

static const int sganAroundX[8] = { 0, -1, -2, -1, 0, 1, 2, 1 };
static const int sganAroundY[8] = { 2, 1, 0, -1, -2, -1, 0, 1 };

BOOL __fastcall SkillsPalSacrificeDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nDir;
	int nX;
	int nY;
	int nKinds;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSPAL_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	if (!UnitFindPathTarget(ptUnit))
		return FALSE;
	if (!ptUnit->ptPath)
		return FALSE;
	if (PathGetVelocity(ptUnit->ptPath))
		nDir = UnitGetPathFlagByte(ptUnit) >> 3;
	else
		nDir = ClientSeedRand(&ptUnit->tSeed, 8);
	nDir = (nDir + 4) % 8;
	nDir = (ClientSeedRand(&ptUnit->tSeed, 3) + nDir - 1) & 7;
	nX = ClientUnitGetX(ptUnit) + sganAroundX[nDir];
	nY = ClientUnitGetY(ptUnit) + sganAroundY[nDir];
	nKinds = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel);
	if (nKinds > 0)
		nMissile += ClientSeedRand(&ptUnit->tSeed, nKinds);
	SkillsMissileTowards(ptUnit, nMissile, nX, nY, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsPalBlessedHammerDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	struct PATH *ptPath;
	int nMissile;
	int nX;
	int nY;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSPAL_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 32;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
	{
		ptPath = ptMissile->ptPath;
		if (ptPath)
		{
			PathSetType(ptPath, 14);
			PathCompute(ptPath, ptMissile, 0);
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall SkillsPalFistOfTheHeavensDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	UNIT *ptTarget;
	int nMissile;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSPAL_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptUnit;
	tArgs.nX = ClientUnitGetX(ptTarget);
	tArgs.nY = ClientUnitGetY(ptTarget);
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (!ptMissile)
		return FALSE;
	MissileSetScratchFirst(ptMissile, UnitGetType(ptTarget));
	MissileSetScratchSecond(ptMissile, UnitGetId(ptTarget));
	return TRUE;
}

BOOL __fastcall SkillsPalSanctuaryDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	D2SEED *ptSeed;
	GAMEROOM *hRoom;
	int nMissile;
	int nRadius;
	int nFirst;
	int nSquare;
	int nWidth;
	int nCount;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom || DungeonRoomIsTown(hRoom))
		return FALSE;
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSPAL_TESTMISSILE(nMissile))
		return FALSE;
	nRadius = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	if (nRadius <= 0)
		return FALSE;
	nFirst = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, 1);
	if (nFirst <= 0)
		return FALSE;
	nSquare = nRadius * nRadius;
	nWidth = nRadius * 2 + 1;
	nCount = nSquare / (nFirst * nFirst);
	ptSeed = (D2SEED *)&ptUnit->tSeed;
	nCount /= ClientSeedRand(ptSeed, 18) + 1;
	nX = ClientUnitGetX(ptUnit);
	nY = ClientUnitGetY(ptUnit);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 0x2001;
	tArgs.hSource = ptUnit;
	tArgs.dwMissile = nMissile;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	for (i = 0; i < nCount; i++)
	{
		nDX = SkillsRoll(ptSeed, nWidth) - nRadius;
		nDY = SkillsRoll(ptSeed, nWidth) - nRadius;
		if (nDY * nDY + nDX * nDX < nSquare)
		{
			tArgs.nX = nX + nDX + 2;
			tArgs.nY = nY + nDY + 2;
			ptMissile = MissileSpawnFromArgs(&tArgs);
			if (ptMissile)
				PathSetFacingImmediate(ptMissile->ptPath, ClientSeedRand(ptSeed, 64));
		}
	}
	return TRUE;
}

void __fastcall SkillsPalDrawChargeTrail(UNIT *ptUnit, DWORD dwLight, DWORD dwPreDraw)
{
	SKILL *hSkill;
	DWORD fPerspective;
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;
	int nAbsX;
	int nAbsY;
	int nDiv;
	int nStepX;
	int nStepY;
	int nFrame;
	int nFrameNow;
	int nCount;
	int nDrawX;
	int nDrawY;
	int i;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
	nUnitX = UnitGetScreenX(ptUnit);
	nUnitY = UnitGetScreenY(ptUnit);
	nDX = 0;
	nDY = 0;
	PathGetWaypointSquare(ptUnit, &nDX, &nDY);
	if (dwPreDraw)
	{
		if (nDY < 0)
			return;
	}
	else if (nDY >= 0)
		return;
	nAbsX = ClientAbs(nDX);
	nAbsY = ClientAbs(nDY);
	if (nAbsX > nAbsY)
		nDiv = (nAbsY + nAbsX * 2) / 2;
	else
		nDiv = (nAbsX + nAbsY * 2) / 2;
	if (!nDiv)
		nDiv = 1;
	nStepX = nDX * 15 / nDiv;
	nStepY = nDY * 15 / nDiv;
	fPerspective = D2GfxGetPerspective();
	nFrame = ptUnit->nAnimPos >> 8;
	nFrameNow = nFrame;
	nCount = SkillsGetNodeScratchE(hSkill);
	for (i = 0; i < nCount; i++)
	{
		nDrawX = 0;
		nDrawY = 0;
		if (--nFrameNow < 0)
			nFrameNow += NUM_CHARGE_FRAMES;
		ptUnit->nAnimPos = (nFrameNow << 8);
		if (fPerspective)
		{
			D2GfxScaleProjectPointDepth(UnitGetXFixed(ptUnit), UnitGetYFixed(ptUnit), 96, &nDrawX, &nDrawY, 0);
			nDrawX += ScrollGetOffsetX();
			nDrawY += ScrollGetOffsetY();
		}
		else
		{
			nDrawX = nUnitX;
			nDrawY = nUnitY;
		}
		if (dwPreDraw)
		{
			nDrawX -= (nCount - i) * nStepX;
			nDrawY -= (nCount - i) * nStepY;
		}
		else
		{
			nDrawX -= (i + 1) * nStepX;
			nDrawY -= (i + 1) * nStepY;
		}
		GfxUnitDraw(ptUnit, dwLight, nDrawX, nDrawY, 1, 0);
	}
	ptUnit->nAnimPos = (nFrame << 8);
}

BOOL __fastcall SkillsPalChargeStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	PTCHARSTATSTXT ptPlayerStats;
	struct MONSTATS *ptStats;
	struct PATH *ptPath;
	UNIT *ptTarget;
	SKILL *hSkill;
	int nSpeed;
	int nPercent;
	int nSound;
	int nClass;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
#line 374
	if ((int)SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) == nSkill && ptUnit == UnitGetPlayer() && (SkillsGetNodeFlags(hSkill) & 1))
		return FALSE;
	ptPath = ptUnit->ptPath;
	if (!ptPath)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (UnitGetType(ptUnit) == UNIT_PLAYER && ptTarget && UnitTestPositionClear(ptUnit, ptTarget, 0))
		return SkillsSetModeAtTarget(ptUnit, ptTarget);
	if (UnitGetType(ptUnit) == UNIT_PLAYER)
	{
		if (ptSkill->dosound_a > 0)
			SoundInstCreateOrReuse(ptSkill->dosound_a, ptUnit, 0, 0, 0);
	}
	else if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		nSound = MonsterGetSkillSound(ptUnit, nSkill);
		if (nSound > 0)
			SoundInstCreateOrReuse(nSound, ptUnit, 0, 0, 0);
	}
	if (ptTarget && !StatsGetState(ptTarget, STATE_UNINTERRUPTABLE))
	{
		SkillsSetNodeScratchC(hSkill, UnitGetType(ptTarget));
		SkillsSetNodeScratchD(hSkill, UnitGetId(ptTarget));
	}
	else
	{
		SkillsSetNodeScratchC(hSkill, 6);
		SkillsSetNodeScratchD(hSkill, 0);
	}
	nSpeed = 256;
	SkillsSetNodeScratchF(hSkill, 7);
	if (UnitGetType(ptUnit) == UNIT_PLAYER)
	{
		ptPlayerStats = DataTblsGetCharStats(ptUnit->dwClassId);
		if (ptPlayerStats)
			nSpeed = ptPlayerStats->RunVelocity << 8;
	}
	else
	{
		nClass = ptUnit->dwClassId;
		ptStats = DataTblsGetMonStats(nClass);
		if (ptStats)
		{
			nSpeed = ptStats->Run << 8;
			if (nClass == 211)
				SkillsSetNodeScratchF(hSkill, 15);
			PathSetDistMax(ptPath, 30);
		}
	}
	nPercent = StatsUnitGetValue(ptUnit, 67, 0);
	nPercent = max(nPercent, 50);
	nPercent += SkillsGetParam(nSkill, 0);
#line 458
	PathSetVelocity(ptPath, SkillsCalcPercent(nSpeed, nPercent, 100), D2_THIS_FILE, __LINE__);
	PathCompute(ptPath, ptUnit, 0);
	if (ptTarget)
		UnitTurnToFollowed(ptUnit, TRUE);
	SkillsSetNodeFlags(hSkill, 0x1001);
	SkillsSetNodeScratchE(hSkill, 0);
	SkillsCreateDelayEvent(ptUnit);
	return TRUE;
}

int __fastcall SkillsPalGetBlowFrame(UNIT *ptUnit)
{
	PTMONSEQTXT ptSequence;
	int nCount;
	int i;

	ptSequence = (PTMONSEQTXT)OverlayTblsGetAnimSequence(ptUnit);
	if (ptSequence)
	{
		nCount = SequenceGetFrameCount(ptUnit);
		for (i = 0; i < nCount; i++)
		{
			if (!ptSequence->event)
				return i - 1;
		}
	}
	return 7;
}

BOOL __fastcall SkillsPalChargeDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;
	UNIT *ptNext;
	SKILL *hSkill;
	DWORD dwFlags;
	DWORD dwType;
	DWORD dwId;
	int nFrames;
	int nBlow;
	int nShadows;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		goto none;
	dwFlags = SkillsGetNodeFlags(hSkill);
	nFrames = 15;
	if (OverlayTblsGetAnimSequence(ptUnit))
		nFrames = SequenceGetFrameCount(ptUnit);
	nBlow = SkillsPalGetBlowFrame(ptUnit);
	if ((UnitGetType(ptUnit) == UNIT_PLAYER || UnitGetType(ptUnit) == UNIT_MONSTER) && ptUnit->bAnimEvent == 3)
	{
		UnitSndPlayHitSounds(ptUnit, ptUnit->dwMode, 0);
		goto none;
	}
	ptTarget = NULL;
	dwType = SkillsGetNodeScratchC(hSkill);
	dwId = SkillsGetNodeScratchD(hSkill);
	if (dwType != 6)
		ptTarget = UnitGetFromId(dwId, dwType);
	if (dwFlags & 1)
	{
		if (ptTarget && UnitTestPositionClear(ptUnit, ptTarget, 0))
		{
			SkillsSetNodeFlags(hSkill, 0);
			UnitSetAnimSequencePos(ptUnit, nBlow + 1);
			ptUnit->nAnimLength = nFrames << 8;
			return TRUE;
		}
		if (dwFlags & 2)
		{
			ptNext = SkillsFindNextUnitNear(ptUnit, 0, 0, 3, SKILLTARGET_PLAYER | SKILLTARGET_MONSTER, dwId, NULL);
			if (ptNext && UnitTestPositionClear(ptUnit, ptNext, 0))
			{
				SkillsSetNodeFlags(hSkill, 0);
				SkillsSetNodeScratchC(hSkill, UnitGetType(ptNext));
				SkillsSetNodeScratchD(hSkill, UnitGetId(ptNext));
				return TRUE;
			}
			SkillsSetNodeFlags(hSkill, 0);
			if (UnitGetType(ptUnit) == UNIT_MONSTER)
			{
				switch (MonsterGetBaseClass(ptUnit))
				{
				case 436:
				case 441:
					return TRUE;
				}
			}
			ptUnit->nAnimLength = 256;
			return TRUE;
		}
		if ((int)ptUnit->nSeqPos >> 8 >= nBlow)
		{
			UnitSetAnimSequencePos(ptUnit, 0);
			ptUnit->nAnimLength = nFrames << 8;
			SkillsSetNodeFlags(hSkill, 1);
		}
		ptUnit->dwFlags0 &= ~64u;
		nShadows = SkillsGetNodeScratchE(hSkill);
		if (nShadows < 2)
			nShadows++;
		SkillsSetNodeScratchE(hSkill, nShadows);
		return TRUE;
	}
	SkillsSetNodeFlags(hSkill, 0);
	SkillsSetNodeScratchC(hSkill, 0);
	SkillsSetNodeScratchD(hSkill, 0);
	ptUnit->nAnimLength = (nFrames - ((int)ptUnit->nSeqPos >> 8)) << 8;
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitNear(ptUnit, 0, 0, 3, SKILLTARGET_PLAYER | SKILLTARGET_MONSTER, -1, NULL);
		if (!ptTarget)
			return FALSE;
	}
	PathTurnToSquare(ptUnit->ptPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), 0);
	return TRUE;
none:
	return FALSE;
}

void __fastcall SkillsPalOnChargeEnd(UNIT *ptUnit, int nSkill)
{
	SKILL *hSkill;
	DWORD dwFlags;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
	dwFlags = SkillsGetNodeFlags(hSkill);
	if (dwFlags & 1)
		SkillsSetNodeFlags(hSkill, dwFlags | 2);
	StatsUnitSetActiveStateBit(ptUnit, STATE_UNINTERRUPTABLE, 0);
}
