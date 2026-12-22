#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Skills\\SkillsPal.cpp"
#include "../D2Client.h"
#include "../D2Macros.h"
#include "../DataTbls.h"

static int sgnPal10139478;

#define NUM_PALADIN_SKILLS 30
#define SKILL_PALADIN_FIRST 96
#define SKILL_CHARGE 107
#define SkillsGetType(hSkill) D2CommonSkillsGetNodeTypeRaw((DWORD)(hSkill))
#define SKILLSPAL_AROUND_X {0, -1, -2, -1, 0, 1, 2, 1}
#define SKILLSPAL_AROUND_Y {2, 1, 0, -1, -2, -1, 0, 1}

void __fastcall SkillsPalDrawChargeTrail(UNIT *ptUnit, DWORD dwLight, DWORD dwPreDraw);
static BOOL __fastcall SkillsPalOnChargeStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsPalOnChargeUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalOnChargeEnd(UNIT *ptUnit);
static BOOL __fastcall SkillsPalOnSacrificeStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsPalOnSacrificeUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsPalOnVengeanceStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsPalOnConversionStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalOnBlessedHammerUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalOnFistOfTheHeavensUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsPalOnSmiteStart(UNIT *ptUnit, int nLevel);
BOOL __fastcall SkillsPalOnZealStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalOnZealUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalUpdateSanctuary(UNIT *ptUnit);
void __fastcall SkillsPalAssertPlayerOnCount(UNIT *hUnit);
void __fastcall SkillsPalOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsPalOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

static const SKILLCLASS sgatPaladinSkills[NUM_PALADIN_SKILLS] =
	{
		{0, -1, SkillsPalOnSacrificeStart, 65535, SkillsPalOnSacrificeUse},
		{0, -1, SkillsPalOnSmiteStart, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{2380, 28, NULL, 55, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{2392, -1, SkillsPalOnZealStart, 65535, SkillsPalOnZealUse},
		{0, -1, SkillsPalOnChargeStart, 65535, SkillsPalOnChargeUse},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, SkillsPalOnVengeanceStart, 65535, NULL},
		{2380, -1, NULL, 65535, SkillsPalOnBlessedHammerUse},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, SkillsPalOnConversionStart, 65535, NULL},
		{2387, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, 28, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, SkillsPalOnFistOfTheHeavensUse},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
};

void __fastcall SkillsPalDrawChargeTrail(UNIT *ptUnit, DWORD dwLight, DWORD dwPreDraw)
{
	int nScreenX;
	int nFrameNow;
	int nScreenY;
	int nDY;
	int nDX;
	DWORD hSkill;
	int nCount;
	DWORD fPerspective;
	int nUnitX;
	int nUnitY;
	int nStepX;
	int nStepY;
	int nFrame;
	int nAbsX;
	int nAbsY;
	int nDiv;
	int i;
	nUnitX = (int)D2CommonUnitGetScreenX(ptUnit);
	nUnitY = (int)D2CommonUnitGetScreenY(ptUnit);
	nDX = 0;
	nDY = 0;
	D2CommonPathGetWaypointSquare(ptUnit, &nDX, &nDY);
	if (dwPreDraw)
	{
		if (nDY < 0)
			return;
	}
	else if (nDY >= 0)
		return;
	nAbsX = nDX < 0 ? -nDX : nDX;
	nAbsY = nDY < 0 ? -nDY : nDY;
	if (nAbsX > nAbsY)
		nDiv = (nAbsY + nAbsX * 2) / 2;
	else
		nDiv = (nAbsX + nAbsY * 2) / 2;
	if (!nDiv)
		nDiv = 1;
	nStepX = nDX * 15 / nDiv;
	nStepY = nDY * 15 / nDiv;
	fPerspective = D2GfxGetPerspective();
	nFrame = (int)ptUnit->nAnimPos >> 8;
	nFrameNow = nFrame;
	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
#line 61
	D2ASSERT(hSkill);
#line 62
	D2ASSERT(SkillsGetType (hSkill) == SKILL_CHARGE);
	nCount = (int)D2CommonSkillsGetNodeScratchE(hSkill);
	for (i = 0; i < nCount; i++)
	{
		nScreenX = 0;
		nScreenY = 0;
		if (--nFrameNow < 0)
			nFrameNow += 8;
		ptUnit->nAnimPos = (DWORD)(nFrameNow << 8);
		if (fPerspective)
		{
			D2gfxScaleProjectPointDepth(D2CommonUnitGetXFixed(ptUnit), D2CommonUnitGetYFixed(ptUnit), 96, &nScreenX, &nScreenY, 0);
			nScreenX += ScrollGetOffsetX();
			nScreenY += ScrollGetOffsetY();
		}
		else
		{
			nScreenX = nUnitX;
			nScreenY = nUnitY;
		}
		if (dwPreDraw)
		{
			nScreenX -= (nCount - i) * nStepX;
			nScreenY -= (nCount - i) * nStepY;
		}
		else
		{
			nScreenX -= (i + 1) * nStepX;
			nScreenY -= (i + 1) * nStepY;
		}
		GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, 1, 0);
	}
	ptUnit->nAnimPos = (DWORD)(nFrame << 8);
}

static BOOL __fastcall SkillsPalOnChargeStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	struct PATH *hPath;
	UNIT *ptTarget;
	CHARSTATSTXT *ptPlayerStats;
	MONSTATS *ptStats;
	DWORD dwClass;
	int nSpeed;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	hPath = ptUnit->ptPath;
#line 105
	D2ASSERT(hSkill);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptUnit->eType == UNIT_PLAYER && ptTarget && D2CommonUnitTestPositionClear(ptUnit, ptTarget, 0))
		return SkillsSetModeAtTarget(ptUnit, ptTarget);
	if (ptUnit->eType == UNIT_PLAYER)
		SoundInstCreateOrReuse(2376, ptUnit, 0, 0, 0);
	else if (ptUnit->eType == UNIT_MONSTER)
	{
		switch ((int)D2CommonMonsterUnitGetTypeLocalIndex(ptUnit))
		{
		case 436:
			SoundInstCreateOrReuse(2220, ptUnit, 0, 0, 0);
			break;
		case 441:
			SoundInstCreateOrReuse(1749, ptUnit, 0, 0, 0);
			break;
		}
	}
	if (ptTarget && !D2CommonStatsGetState(ptTarget, 54))
	{
		D2CommonSkillsSetNodeScratchC(hSkill, ptTarget->eType);
		D2CommonSkillsSetNodeScratchD(hSkill, ptTarget->dwId);
	}
	else
	{
		D2CommonSkillsSetNodeScratchC(hSkill, 6);
		D2CommonSkillsSetNodeScratchD(hSkill, 0);
	}
	D2CommonSkillsSetNodeScratchF(hSkill, 7);
	if (ptUnit->eType == UNIT_PLAYER)
	{
		ptPlayerStats = (CHARSTATSTXT *)D2CommonDataTblsGetCharStats(ptUnit->dwClassId);
#line 153
		D2ASSERT(ptPlayerStats);
		nSpeed = (int)ptPlayerStats->RunVelocity << 8;
	}
	else
	{
		dwClass = ptUnit->dwClassId;
		ptStats = (MONSTATS *)D2CommonMonsterTblsGetStats(dwClass);
#line 160
		D2ASSERT(ptStats);
		nSpeed = ptStats->Run << 8;
		if (dwClass == 211)
			D2CommonSkillsSetNodeScratchF(hSkill, 15);
		D2CommonPathSetDistMax(hPath, 30);
	}
	nSpeed = D2CommonStatsUnitGetValue(ptUnit, 67) * nSpeed / 100;
	nSpeed = (int)D2CommonSkillsGetTypeParamOne(SKILL_CHARGE) * nSpeed / 100;
	D2CommonPathSetVelocity(hPath, nSpeed);
	D2CommonPathCompute(hPath, ptUnit);
	if (ptTarget)
		UnitTurnToFollowed(ptUnit, 1);
	D2CommonSkillsSetNodeFlags(hSkill, 4097);
	D2CommonSkillsSetNodeScratchE(hSkill, 0);
	SkillsCreateDelayEvent(ptUnit);
	return TRUE;
}

static void __fastcall SkillsPalOnChargeUse(UNIT *ptUnit, int nLevel)
{
	SKILLFINDTARGET tFind;
	DWORD hSkill;
	DWORD dwFlags;
	int nTurns;
	int nFrames;
	DWORD dwType;
	DWORD dwId;
	UNIT *ptTarget;
	UNIT *ptFound;
	int nCount;
	int i;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	dwFlags = D2CommonSkillsGetNodeFlags(hSkill);
	ptTarget = NULL;
	nTurns = (int)D2CommonSkillsGetNodeScratchF(hSkill);
	nFrames = 15;
	if (ptUnit->eType == UNIT_PLAYER && ptUnit->bAnimEvent == 3)
	{
		UnitSndPlayHitSounds(ptUnit, ptUnit->dwMode, 0);
		return;
	}
	if (ptUnit->eType == UNIT_MONSTER)
	{
		switch ((int)D2CommonMonsterUnitGetTypeLocalIndex(ptUnit))
		{
		case 211:
			if ((ptUnit->nSeqPos & 0xFFFFFF00) == 1280)
				UnitSndPlayHitSounds(ptUnit, ptUnit->dwMode, 1);
			break;
		case 441:
			if ((ptUnit->nSeqPos & 0xFFFFFF00) == 4096)
				SoundInstCreateOrReuse(2220, ptUnit, 0, 0, 0);
			break;
		}
	}
	if (ptUnit->eType == UNIT_MONSTER)
	{
		switch ((int)D2CommonMonsterUnitGetTypeLocalIndex(ptUnit))
		{
		case 211:
			nFrames = 31;
			nTurns = 14;
			break;
		case 73:
			nFrames = 14;
			nTurns = 7;
			break;
		case 436:
			nFrames = 29;
			nTurns = 10;
			break;
		case 441:
			nFrames = 22;
			nTurns = 14;
			break;
		}
	}
	dwType = D2CommonSkillsGetNodeScratchC(hSkill);
	dwId = D2CommonSkillsGetNodeScratchD(hSkill);
	if (dwType != 6)
		ptTarget = UnitGetFromId(dwId, dwType);
	if (dwFlags & 1)
	{
		if (ptTarget && D2CommonUnitTestPositionClear(ptUnit, ptTarget, 0))
		{
			D2CommonSkillsSetNodeFlags(hSkill, 0);
			D2CommonUnitSetAnimSequencePos(ptUnit, nTurns + 1);
			ptUnit->nAnimLength = nFrames << 8;
			return;
		}
		if (dwFlags & 2)
		{
			for (i = 0; i < 8; i++)
				((DWORD *)&tFind)[i] = 0;
			tFind.dwFlags = 3;
			tFind.hUnit = ptUnit;
			tFind.dwUnitId = dwId;
			tFind.nX = (int)D2CommonUnitGetX(ptUnit);
			tFind.nY = (int)D2CommonUnitGetY(ptUnit);
			tFind.nRange = 3;
			ptFound = SkillsFindNextTarget(&tFind);
			if (ptFound && D2CommonUnitTestPositionClear(ptUnit, ptFound, 0))
			{
				D2CommonSkillsSetNodeFlags(hSkill, 0);
				D2CommonSkillsSetNodeScratchC(hSkill, ptFound->eType);
				D2CommonSkillsSetNodeScratchD(hSkill, ptFound->dwId);
				return;
			}
			D2CommonSkillsSetNodeFlags(hSkill, 0);
			if (ptUnit->eType != UNIT_MONSTER || D2CommonMonsterUnitGetTypeLocalIndex(ptUnit) != 436 || D2CommonMonsterUnitGetTypeLocalIndex(ptUnit) != 441)
				ptUnit->nAnimLength = 256;
			return;
		}
		if ((int)ptUnit->nSeqPos >> 8 >= nTurns)
		{
			D2CommonUnitSetAnimSequencePos(ptUnit, 0);
			ptUnit->nAnimLength = nFrames << 8;
			D2CommonSkillsSetNodeFlags(hSkill, 1);
		}
		ptUnit->dwFlags0 &= ~64u;
		nCount = (int)D2CommonSkillsGetNodeScratchE(hSkill);
		if (nCount < 2)
			nCount++;
		D2CommonSkillsSetNodeScratchE(hSkill, nCount);
		return;
	}
	D2CommonSkillsSetNodeFlags(hSkill, 0);
	D2CommonSkillsSetNodeScratchC(hSkill, 0);
	D2CommonSkillsSetNodeScratchD(hSkill, 0);
	ptUnit->nAnimLength = (nFrames - ((int)ptUnit->nSeqPos >> 8)) << 8;
	if (!ptTarget)
	{
		for (i = 0; i < 8; i++)
			((DWORD *)&tFind)[i] = 0;
		tFind.hUnit = ptUnit;
		tFind.dwFlags = 3;
		tFind.dwUnitId = 0xFFFFFFFF;
		tFind.nX = (int)D2CommonUnitGetX(ptUnit);
		tFind.nY = (int)D2CommonUnitGetY(ptUnit);
		tFind.nRange = 3;
		ptTarget = SkillsFindNextTarget(&tFind);
		if (!ptTarget)
			return;
	}
	D2CommonPathTurnToSquare(ptUnit->ptPath, (int)D2CommonUnitGetX(ptTarget), (int)D2CommonUnitGetY(ptTarget), 0);

	if (ptUnit->eType == UNIT_MONSTER && D2CommonMonsterUnitGetTypeLocalIndex(ptUnit) == 73 && ptTarget)
	{
		MissileSpawnAtPosition(ptUnit, MISSILE_ICEEXPLODE, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), 0);
	}
}

void __fastcall SkillsPalOnChargeEnd(UNIT *ptUnit)
{
	DWORD hSkill;
	DWORD dwFlags;

	hSkill = D2CommonSkillsFindByKeyAnyItem(ptUnit, SKILL_CHARGE);
	dwFlags = D2CommonSkillsGetNodeFlags(hSkill);
	if ((BYTE)dwFlags & 1)
		D2CommonSkillsSetNodeFlags(hSkill, (dwFlags & ~1u) | 2);
	D2CommonStatsUnitSetActiveStateBit(ptUnit, 54, 0);
}

static BOOL __fastcall SkillsPalOnSacrificeStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(2389, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static void __fastcall SkillsPalOnSacrificeUse(UNIT *ptUnit, int nLevel)
{
	int nDir;
	int nDraw;
	int nX;
	int nY;

	ptUnit->dwFlags0 |= 64;
	if (!UnitFindPathTarget(ptUnit))
		return;
	if (D2CommonPathGetVelocity(ptUnit->ptPath))
		nDir = D2CommonUnitGetPathFlagByte(ptUnit) >> 3;
	else
		nDir = (int)D2CommonSeedRand(&ptUnit->tSeed, 8);
	nDraw = (int)D2CommonSeedRand(&ptUnit->tSeed, 3);
	nDir = ((nDir + 4) % 8 + nDraw - 1) & 7;
	{
		int anAroundX[8] = SKILLSPAL_AROUND_X;
		int anAroundY[8] = SKILLSPAL_AROUND_Y;
		nX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
		nY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
	}
	nDraw = (int)D2CommonSeedRand(&ptUnit->tSeed, 3) + 18;
	MissileSpawnTowardsPosition(ptUnit, nDraw, nX, nY, 1);
}

static BOOL __fastcall SkillsPalOnVengeanceStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(2391, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

#line 378
void __fastcall SkillsPalOnBlessedHammerUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	UNIT *hMissile;
	struct PATH *hPath;
	int i;

	ptUnit->dwFlags0 |= 64;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 32;
	tCreate.nDX = nX;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nDY = nY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 92;
	hMissile = MissileSpawnFromArgs(&tCreate);
#line 479
	D2ASSERT(hMissile);
	hPath = hMissile->ptPath;
	D2CommonPathSetType(hPath, 14);
	D2CommonPathCompute(hPath, hMissile);
}

void __fastcall SkillsPalOnFistOfTheHeavensUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	UNIT *ptMissile;
	int i;

	SoundInstCreateOrReuse(2378, ptUnit, 0, 0, 0);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nX = (int)D2CommonUnitGetX(ptTarget);
	tCreate.nY = (int)D2CommonUnitGetY(ptTarget);
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 233;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	D2CommonMissileSetScratchFirst(ptMissile, ptTarget->eType);
	D2CommonMissileSetScratchSecond(ptMissile, ptTarget->dwId);
}

static BOOL __fastcall SkillsPalOnSmiteStart(UNIT *ptUnit, int nLevel)
{
	if (ptUnit->eType == UNIT_PLAYER)
		SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, 5), ptUnit, 4, 0, 0);
	if (ptUnit->eType == UNIT_MONSTER)
	{
		if (ptUnit->dwClassId == 211)
			SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, 5), ptUnit, 6, 0, 0);
		if (ptUnit->dwClassId == 428)
			SoundInstCreateOrReuse(768, ptUnit, 0, 0, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsPalOnZealStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;
	DWORD dwSkill;
	int nMax;
	int nCount;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!hSkill)
		return FALSE;
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, SkillsGetWeaponReach(ptUnit), 4);
		if (!ptTarget)
		{
			D2CommonSkillsSetNodeScratchC(hSkill, 0);
			return TRUE;
		}
	}

	D2CommonPathTurnToSquare(ptUnit->ptPath, ((int)D2CommonUnitGetX(ptTarget)), ((int)D2CommonUnitGetY(ptTarget)), 0);
#line 583
	dwSkill = D2CommonSkillsGetNodeType(hSkill);
#line 542
	nMax = (int)D2CommonSkillsGetTypeParamSix(dwSkill);
	nCount = (int)D2CommonSkillsGetTypeParamFive(dwSkill) + nLevel - 1;
	if (nCount >= nMax)
		nCount = nMax;
	D2CommonSkillsSetNodeScratchC(hSkill, nCount);
	D2CommonSkillsSetNodeScratchD(hSkill, ptTarget->eType);
	D2CommonSkillsSetNodeScratchE(hSkill, ptTarget->dwId);
	return TRUE;
}

void __fastcall SkillsPalOnZealUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	int nCount;
	DWORD dwType;
	UNIT *ptTarget;
	int nX;
	int nY;
	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	nCount = (int)D2CommonSkillsGetNodeScratchC(hSkill);
	if (nCount <= 0)
		return;
	dwType = D2CommonSkillsGetNodeScratchD(hSkill);
	ptTarget = UnitGetFromId(D2CommonSkillsGetNodeScratchE(hSkill), dwType);
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, SkillsGetWeaponReach(ptUnit), 4);
		if (!ptTarget)
			return;
	}
	nCount--;
	D2CommonSkillsSetNodeScratchC(hSkill, nCount);
	if (nCount <= 0)
		return;
	ptTarget = SkillsFindNextUnitInRange(ptUnit, ptTarget->dwId, SkillsGetWeaponReach(ptUnit), 4);
	if (!ptTarget)
		return;

	D2CommonPathTurnToSquare(ptUnit->ptPath, ((int)D2CommonUnitGetX(ptTarget)), ((int)D2CommonUnitGetY(ptTarget)), 0);
	D2CommonSkillsSetNodeScratchD(hSkill, ptTarget->eType);
	D2CommonSkillsSetNodeScratchE(hSkill, ptTarget->dwId);
#line 645
	SkillsSetMissileSlowerByPercent(ptUnit, (int)D2CommonSkillsGetTypeParamTwo(SkillsGetType(hSkill)));
#line 576
	UnitSndPlayHitSounds(ptUnit, ptUnit->dwMode, 1);
}

void __fastcall SkillsPalUpdateSanctuary(UNIT *ptUnit)
{
	CMISSILEARGS tCreate;
	DWORD hRoom;
	int nLevel;
	int nRadius;
	int nSquare;
	int nParam;
	DWORD dwCount;
	DWORD dwDraw;
	int nDX;
	int nDY;
	UNIT *ptMissile;
	int i;
	hRoom = D2CommonUnitGetPathRoom(ptUnit);
	if (!hRoom || D2CommonDungeonRoomIsTown(hRoom))
		return;
	nLevel = (int)D2CommonSkillsCalcNodeLevel(ptUnit, D2CommonSkillsFindByKeyAnyItem(ptUnit, 119), 1);
	nRadius = D2CommonSkillsCalcParamOneByLevel(SKILL_SANCTUARY, nLevel);
	nSquare = nRadius * nRadius;
	nParam = (int)D2CommonSkillsGetTypeParamOne(SKILL_SANCTUARY);
	dwDraw = D2CommonSeedRand(&ptUnit->tSeed, 18) + 1;
	dwCount = (DWORD)(nSquare / (nParam * nParam)) / dwDraw;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 8193;
	tCreate.hSource = ptUnit;
	tCreate.dwMissile = 57;
	tCreate.nLevel = nLevel;
	for (i = 0; i < (int)dwCount; i++)
	{
		nDX = (nRadius * 2 ? (int)D2CommonSeedRand(&ptUnit->tSeed, nRadius * 2) : 0) - nRadius;
		nDY = (nRadius * 2 ? (int)D2CommonSeedRand(&ptUnit->tSeed, nRadius * 2) : 0) - nRadius;
		if (nDY * nDY + nDX * nDX < nSquare)
		{
			tCreate.nX = (int)D2CommonUnitGetX(ptUnit) + nDX + 2;
			tCreate.nY = (int)D2CommonUnitGetY(ptUnit) + nDY + 2;
			ptMissile = MissileSpawnFromArgs(&tCreate);
			if (ptMissile)
				D2CommonPathSetFacingImmediate(ptMissile->ptPath, D2CommonSeedRand(&ptUnit->tSeed, 64));
		}
	}
}
void __fastcall SkillsPalAssertPlayerOnCount(UNIT *hUnit)
{
	if (++sgnPal10139478 < 25)
		return;
	sgnPal10139478 = 0;
#line 725
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
}

#line 369
static BOOL __fastcall SkillsPalOnConversionStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(2391, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

#line 728
void __fastcall SkillsPalOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	nSkillId -= SKILL_PALADIN_FIRST;
#line 831
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_PALADIN_SKILLS);
	if (!hSkill)
		return;
	if (sgatPaladinSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatPaladinSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
	}
	if (sgatPaladinSkills[nSkillId].pfnDo)
		sgatPaladinSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = D2CommonSkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsPalOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{

	nSkillId -= SKILL_PALADIN_FIRST;
#line 859
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_PALADIN_SKILLS);
	if (sgatPaladinSkills[nSkillId].pfnStart && !sgatPaladinSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		D2CommonUnitSetSkillThirdCached(ptUnit, 0);
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndChangeMode(ptUnit, 1);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
		return;
	}
	if (sgatPaladinSkills[nSkillId].dwStartSound)
		SoundInstCreateOrReuse(sgatPaladinSkills[nSkillId].dwStartSound, ptUnit, 0, 0, 0);
	if (sgatPaladinSkills[nSkillId].nOverlay != -1)
		GfxUnitAddOverlay(ptUnit, (DWORD)sgatPaladinSkills[nSkillId].nOverlay, 2, 0, 0, 0, 0, 0);
	if (sgatPaladinSkills[nSkillId].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgatPaladinSkills[nSkillId].dwMissile);
}
