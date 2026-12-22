#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Skills\\SkillsMon.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

#define NUM_MONSTER_SKILLS			61
#define SKILL_MONSTER_FIRST			156
#define NUM_MON_WIDEN				3

static BOOL __fastcall SkillsMonOnMaggotEggStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMaggotEggUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMagottUpStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMagottDownStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnAndrialSprayStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnSwarmMoveStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnFireHitUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMagottDownUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnAndrialSprayUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnSwarmMoveUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnFirewallUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnVampireMeteorUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnGargoyleTrapUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnDesertTurretUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnArcaneTowerUse(UNIT *ptUnit, int nLevel);
UNIT * __fastcall SkillsMonUpdateSpiderLay(UNIT *ptUnit);
static void __fastcall SkillsMonOnFetishAuraUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnFetishInfernoUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonSpawnMissileSpeedSpread(UNIT *ptUnit, DWORD dwMissile, const int *pnSpread, int nLevel);
static BOOL __fastcall SkillsMonOnDiabLightStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnDiabLightUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnZakarumHealStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnSubmergeStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnSubmergeUse(UNIT *ptUnit, int nLevel);
BOOL __fastcall SkillsMonOnEmergeStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnResurrectStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnPrimeBoltUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnNovaUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnPrimePoisonballUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnPrimePoisonNovaUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnFingerMageSpiderUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnRegurgitatorEatUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnDiabWallUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnDiabWallMissileMade(UNIT *ptMissile, DWORD dwNumber);
static BOOL __fastcall SkillsMonOnDiabRunStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnDiabRunUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonSpawnMissileByLevel(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnNestStart(UNIT *ptUnit, int nLevel);
static DWORD __fastcall SkillsMonGetAiField10(UNIT *ptUnit);
static void __fastcall SkillsMonOnNestUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMonBlizzardUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMosquitoStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMosquitoUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMonFrozenArmorStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMonBoneSpiritUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsMonOnMonCurseCastUse(UNIT *ptUnit, int nLevel);
BOOL __fastcall SkillsMonOnMonCurseCastStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnHellMeteorStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMonFrenzyStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMonFrenzyUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnQueenDeathUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsMonOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsMonOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

static const SKILLCLASS sgatMonsterSkills[NUM_MONSTER_SKILLS] =
{
	{ 0, -1, NULL, 65535, SkillsMonOnFireHitUse },
	{ 0, -1, NULL, 77, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 1669, -1, SkillsMonOnMaggotEggStart, 65535, SkillsMonOnMaggotEggUse },
	{ 0, -1, NULL, 22, NULL },
	{ 1635, -1, SkillsMonOnMagottUpStart, 65535, NULL },
	{ 1634, -1, SkillsMonOnMagottDownStart, 65535, SkillsMonOnMagottDownUse },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, SkillsMonOnAndrialSprayStart, 65535, SkillsMonOnAndrialSprayUse },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, SkillsMonOnSwarmMoveStart, 65535, SkillsMonOnSwarmMoveUse },
	{ 0, -1, SkillsMonOnNestStart, 65535, SkillsMonOnNestUse },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 129, NULL },
	{ 0, -1, NULL, 65535, SkillsMonOnFirewallUse },
	{ 0, 30, NULL, 65535, SkillsMonOnVampireMeteorUse },
	{ 0, -1, NULL, 65535, SkillsMonOnGargoyleTrapUse },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, SkillsMonOnSubmergeStart, 65535, SkillsMonOnSubmergeUse },
	{ 2465, -1, NULL, 65535, SkillsMonOnFetishAuraUse },
	{ 0, -1, NULL, 65535, SkillsMonOnFetishInfernoUse },
	{ 0, 26, SkillsMonOnZakarumHealStart, 65535, NULL },
	{ 0, -1, SkillsMonOnEmergeStart, 65535, NULL },
	{ 0, 26, SkillsMonOnResurrectStart, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, SkillsMonSpawnMissileByLevel },
	{ 2441, 45, NULL, 65535, NULL },
	{ 1295, -1, NULL, 170, NULL },
	{ 1294, -1, NULL, 65535, SkillsMonOnPrimeBoltUse },
	{ 422, -1, NULL, 67, NULL },
	{ 422, -1, NULL, 65535, SkillsMonOnFirewallUse },
	{ 420, -1, NULL, 271, NULL },
	{ 420, -1, NULL, 65535, SkillsMonOnNovaUse },
	{ 1296, -1, NULL, 65535, SkillsMonOnPrimePoisonballUse },
	{ 0, -1, NULL, 65535, SkillsMonOnPrimePoisonNovaUse },
	{ 763, -1, SkillsMonOnDiabLightStart, 65535, SkillsMonOnDiabLightUse },
	{ 759, -1, NULL, 65535, NULL },
	{ 760, -1, NULL, 65535, SkillsMonOnNovaUse },
	{ 953, -1, NULL, 65535, SkillsMonOnFingerMageSpiderUse },
	{ 760, -1, NULL, 65535, SkillsMonOnDiabWallUse },
	{ 765, -1, SkillsMonOnDiabRunStart, 65535, SkillsMonOnDiabRunUse },
	{ 755, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 246, NULL },
	{ 0, -1, NULL, 203, NULL },
	{ 0, -1, NULL, 65535, SkillsMonSpawnMissileByLevel },
	{ 0, -1, NULL, 65535, SkillsMonOnDesertTurretUse },
	{ 1253, -1, NULL, 65535, SkillsMonOnArcaneTowerUse },
	{ 420, 32, NULL, 65535, SkillsMonOnMonBlizzardUse },
	{ 0, -1, SkillsMonOnMosquitoStart, 65535, SkillsMonOnMosquitoUse },
	{ 0, -1, NULL, 243, NULL },
	{ 0, -1, NULL, 244, NULL },
	{ 420, 33, SkillsMonOnMonFrozenArmorStart, 65535, NULL },
	{ 2448, -1, NULL, 65535, NULL },
	{ 422, -1, NULL, 65535, SkillsMonOnMonBoneSpiritUse },
	{ 0, -1, SkillsMonOnMonCurseCastStart, 65535, SkillsMonOnMonCurseCastUse },
	{ 0, -1, SkillsMonOnHellMeteorStart, 65535, NULL },
	{ 1599, -1, NULL, 65535, SkillsMonOnRegurgitatorEatUse },
	{ 0, -1, SkillsMonOnMonFrenzyStart, 65535, SkillsMonOnMonFrenzyUse },
	{ 0, -1, NULL, 65535, SkillsMonOnQueenDeathUse },
};

BYTE sgabMonTurnQuarters[64] =
{
	0, 0, 0, 0,
	0, 0, 0, 0,
	0, 1, 1, 1,
	1, 1, 1, 1,
	1, 1, 1, 1,
	1, 1, 1, 1,
	1, 2, 2, 2,
	2, 2, 2, 2,
	2, 2, 2, 2,
	2, 2, 2, 2,
	2, 3, 3, 3,
	3, 3, 3, 3,
	3, 3, 3, 3,
	3, 3, 3, 3,
	3, 0, 0, 0,
	0, 0, 0, 0,
};

BYTE sgabMonTurnDirs[4] =
{
	49, 31, 17, 0,
};

int sganMonWiden[NUM_MON_WIDEN] =
{
	0,
	1,
	2,
};

BOOL __fastcall SkillsMonTestTrailMissile(UNIT *ptUnit)
{
	if (ptUnit->eType != UNIT_MISSILE)
		return FALSE;
	return ptUnit->dwClassId == 468;
}

void __fastcall SkillsMonOnTargetMissileHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwX, DWORD dwY, int nCharges)
{
	CMISSILEARGS tCreate;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwMissile = 498;
	tCreate.nLevel = nLevel;
	tCreate.hSource = ptTarget;
	tCreate.hSpawnLocation = ptTarget;
	MissileSpawnFromArgs(&tCreate);
}

static BOOL __fastcall SkillsMonOnMaggotEggStart(UNIT *ptUnit, int nLevel)
{
	return TRUE;
}

static void __fastcall SkillsMonOnMaggotEggUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->nSeqRate = 0;
}

static BOOL __fastcall SkillsMonOnMagottUpStart(UNIT *ptUnit, int nLevel)
{
	int anPoint[2];
	struct PATH *ptPath;
	DWORD hRoom;
	BOOL fRet;
	DWORD dwSize;
	int nY;

	D2CommonUnitInitModeAnim(ptUnit);
	ptUnit->dwFlags0 |= 14;
	if (D2CommonDrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(D2CommonUnitGetPathRoom(ptUnit))) != 1)
	{
		MissileSpawnTowardsPosition(ptUnit, MISSILE_DIRT_PILE, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), 1);
	}
	else
	{
		MissileSpawnTowardsPosition(ptUnit, MISSILE_SAND_PILE, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), 1);
	}
	ptPath = ptUnit->ptPath;
	anPoint[0] = (int)D2CommonUnitGetX(ptUnit);
	anPoint[1] = (int)D2CommonUnitGetY(ptUnit);

	hRoom = (DWORD)D2CommonCollisnFindSpawnPointNear(D2CommonUnitGetPathRoom(ptUnit), anPoint, D2CommonUnitGetSizeX(ptUnit), 7177, 1);
#line 61
	D2WARN(hRoom);
	fRet = D2CommonStepPlaceUnit(ptPath, ptUnit, hRoom, anPoint[0], anPoint[1]);
#line 64
	D2WARN(fRet);
	D2CommonCollisnSetPattern(D2CommonUnitGetPathRoom(ptUnit), D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 1, 4096);
	return TRUE;
}

static BOOL __fastcall SkillsMonOnMagottDownStart(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 &= 0xFFFFFFF1;
	D2CommonCollisnClearPattern(D2CommonUnitGetPathRoom(ptUnit), D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 5, 4096);
	return TRUE;
}

static BOOL __fastcall SkillsMonOnAndrialSprayStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;
	DWORD hSkill;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
		D2CommonSkillsSetNodeScratchC(hSkill, D2CommonUnitGetX(ptTarget));
		D2CommonSkillsSetNodeScratchD(hSkill, D2CommonUnitGetY(ptTarget));
	}
	return TRUE;
}

static BOOL __fastcall SkillsMonOnSwarmMoveStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	struct PATH *ptPath;

	if (!UnitFindPathTarget(ptUnit))
		return FALSE;
	ptPath = ptUnit->ptPath;
	D2CommonPathSetDistMax(ptPath, 5);
	D2CommonPathSetType(ptPath, 2);
	D2CommonPathCompute(ptPath, ptUnit);
	if (!D2CommonPathGetStepCount(ptPath))
	{
		D2CommonPathSetType(ptPath, 1);
		D2CommonPathCompute(ptPath, ptUnit);
		if (!D2CommonPathGetStepCount(ptPath))
			return FALSE;
	}
	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	D2CommonSkillsSetNodeFlags(hSkill, 1);
	return TRUE;
}
static void __fastcall SkillsMonOnFireHitUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;
	DWORD dwClass;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	dwClass = ptUnit->dwClassId;
	if (dwClass == 30 || dwClass == 32)
	{
		GfxUnitAddOverlay(ptTarget, 36, 2, 0, 0, 0, 0, 0);
		return;
	}
	GfxUnitAddOverlay(ptTarget, 35, 2, 0, 0, 0, 0, 0);
}
static void __fastcall SkillsMonOnMagottDownUse(UNIT *ptUnit, int nLevel)
{
	int nFrame;
	int nCount;

	D2CommonUnitGetAnimFrameAndCount(ptUnit, &nFrame, &nCount);
	if (nFrame <= 0)
		ptUnit->nSeqRate = 0;
	ptUnit->bAnimEvent = 0;
}

#define SKILLSMON_DIRS \
	{ 29, 28, 27, 26, 25, 24, 31, 30 }
#define SKILLSMON_STEPS \
	{ { 27, 14, 15, 3, 99, 7, 21, 22, 31 }, \
	  { 26, 12, 13, 2, 99, 6, 19, 20, 30 }, \
	  { 25, 10, 11, 1, 99, 5, 17, 18, 29 }, \
	  { 24, 8, 9, 0, 99, 4, 15, 16, 28 }, \
	  { 31, 22, 23, 7, 99, 3, 13, 14, 27 }, \
	  { 30, 20, 7, 6, 99, 2, 1, 12, 26 }, \
	  { 29, 18, 19, 5, 99, 1, 9, 10, 25 }, \
	  { 28, 16, 17, 4, 99, 0, 23, 8, 24 } }

static void __fastcall SkillsMonOnAndrialSprayUse(UNIT *ptUnit, int nLevel)
{
	int nFrame;
	int nCount;
	DWORD hSkill;
	DWORD dwSkillX;
	DWORD dwSkillY;
	BYTE bDir;
	BYTE bStep;
	int nX;
	int nY;
	int nDX;
	int nDY;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	dwSkillX = D2CommonSkillsGetNodeScratchC(hSkill);
	dwSkillY = D2CommonSkillsGetNodeScratchD(hSkill);
	BYTE aabSteps[8][9] = SKILLSMON_STEPS;
	bDir = (BYTE)D2CommonUnitSetPositionExtra(ptUnit, dwSkillX, dwSkillY);
	bDir = D2CommonMonsterRegionLookupTableB(bDir);
	BYTE abDirs[8] = SKILLSMON_DIRS;
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	D2CommonMonsterRegionGetOffsetPair(abDirs[bDir], &nDX, &nDY);
	nX += nDX;
	nY += nDY;
	D2CommonUnitGetAnimFrameAndCount(ptUnit, &nFrame, &nCount);
	bStep = (&aabSteps[bDir][0])[nFrame - 4];
	if (bStep != 99)
	{
		D2CommonMonsterRegionGetOffsetPair(bStep, &nDX, &nDY);
		nX += nDX;
		nY += nDY;
	}
	MissileSpawnTowardsPosition(ptUnit, MISSILE_ANDRIAL, nX, nY, 1);
}

static void __fastcall SkillsMonOnSwarmMoveUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	if (D2CommonSkillsGetNodeFlags(hSkill) & 2)
	{
		D2CommonSkillsSetNodeFlags(hSkill, 0);
		D2CommonUnitSetAnimSequencePos(ptUnit, 19);
		return;
	}
	D2CommonUnitSetAnimSequencePos(ptUnit, 11);
}

static void __fastcall SkillsMonOnFirewallUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;
	DWORD hRoom;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	ptUnit->dwFlags0 |= 64;
	hRoom = D2CommonUnitGetPathRoom(ptUnit);
	if (D2CommonDungeonRoomIsTown(D2CommonDungeonFindRoomGame(hRoom, nX, nY)))
		return;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 130;
	nDX = (int)D2CommonUnitGetX(ptUnit) - nX;
	nDY = (int)D2CommonUnitGetY(ptUnit) - nY;
	tCreate.nDX = nX - nDY;
	tCreate.nDY = nDX + nY;
	MissileSpawnFromArgs(&tCreate);
	tCreate.nDX = nX + nDY;
	tCreate.nDY = nY - nDX;
	MissileSpawnFromArgs(&tCreate);
	tCreate.dwFlags = 1;
	tCreate.dwMissile = ptUnit->dwClassId != 45 ? 131 : 331;
	tCreate.nDX = 0;
	tCreate.nDY = 0;
	MissileSpawnFromArgs(&tCreate);
}
static void __fastcall SkillsMonOnVampireMeteorUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptMissile;

	ptUnit->dwFlags0 |= 64;
	ptMissile = SkillsSpawnMissileAtAim(ptUnit, MISSILE_VAMPIREMETEORCENTER, (DWORD)nLevel);
	if (!ptMissile)
		return;
	if (ptMissile->field_84)
		DLightMapSetRadiusNow((LIGHT *)ptMissile->field_84, 4);
	SoundInstCreateOrReuse(2437, ptMissile, 0, 0, 0);
}

static __inline int SkillsMonAbs(int n)
{
	return n < 0 ? -n : n;
}

static void __fastcall SkillsMonOnGargoyleTrapUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	int nTargetX;
	int nTargetY;
	int nUnitX;
	int nUnitY;
	int nX;
	int nY;
	BYTE bDir;
	int nLeft;

	ptUnit->dwFlags0 |= 64;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	nTargetX = (int)D2CommonUnitGetX(ptTarget);
	nTargetY = (int)D2CommonUnitGetY(ptTarget);
	nUnitX = (int)D2CommonUnitGetX(ptUnit);
	nUnitY = (int)D2CommonUnitGetY(ptUnit);
	nX = nTargetX;
	nY = nTargetY;
	nLeft = 4;
	if (SkillsMonAbs(nTargetX - nUnitX) < SkillsMonAbs(nTargetY - nUnitY))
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
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 3;
	tCreate.hSource = ptUnit;
	tCreate.nDX = nX - nUnitX;
	tCreate.nDY = nY - nUnitY;
	tCreate.nX = nUnitX + tCreate.nDX / 6 - 1;
	tCreate.nY = nUnitY + tCreate.nDY / 6 - 1;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 24;
	bDir = (BYTE)D2CommonUnitSetPositionExtra(ptUnit, nX, nY);
	D2CommonPathSetFacingImmediate(ptUnit->ptPath, sgabMonTurnDirs[sgabMonTurnQuarters[bDir]]);
	MissileSpawnFromArgs(&tCreate);
}

static void __fastcall SkillsMonOnDesertTurretUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;
	int nEighth;
	int i;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	ptUnit->dwFlags0 |= 64;
	nUnitX = (int)D2CommonUnitGetX(ptUnit);
	nUnitY = (int)D2CommonUnitGetY(ptUnit);
	nDX = nX - nUnitX;
	nDY = nY - nUnitY;
	if (nDX < 0 && nDY < 0)
		nDX = 0;
	else if (nDX == 0 && nDY < 0)
		nDX = -nDY;
	else if (nDX > 0 && nDY < 0)
		nDY = 0;
	else if (nDX > 0 && nDY == 0)
		nDY = nDX;
	else if (nDX > 0 && nDY > 0)
		nDX = 0;
	else if (nDX == 0 && nDY > 0)
		nDX = -nDY;
	else if (nDX < 0 && nDY > 0)
		nDY = 0;
	else if (nDX < 0 && nDY == 0)
		nDY = nDX;

	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 3;
	for (i = 0; i < NUM_MON_WIDEN; i++)
	{
		if (nDY)
			nDX += sganMonWiden[i];
		else
		{
			nDY = sganMonWiden[i];
			nDX += nDY;
		}
		nEighth = nDX / 8;
		tCreate.hSource = ptUnit;
		tCreate.nDX = nDX;
		tCreate.nDY = nDY;
		tCreate.dwMissile = 283;
		tCreate.nX = nEighth + nUnitX;
		tCreate.nY = nEighth + nUnitY;
		tCreate.nLevel = nLevel;
		MissileSpawnFromArgs(&tCreate);
	}
}

static void __fastcall SkillsMonOnArcaneTowerUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	UNIT *ptMissile;
	int nTargetX;
	int nTargetY;
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;
	int i;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	ptUnit->dwFlags0 |= 64;
	nTargetX = (int)D2CommonUnitGetX(ptTarget);
	nTargetY = (int)D2CommonUnitGetY(ptTarget);
	nUnitX = (int)D2CommonUnitGetX(ptUnit);
	nUnitY = (int)D2CommonUnitGetY(ptUnit);
	nDX = nTargetX - nUnitX;
	nDY = nTargetY - nUnitY;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.nDX = nDX;
	tCreate.nDY = nDY;
	tCreate.nLevel = nLevel;
	tCreate.dwFlags = 3;
	tCreate.hSource = ptUnit;
	tCreate.nX = nUnitX - nDX / 8;
	tCreate.nY = nUnitY - nDY / 8;
	tCreate.dwMissile = 643;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	ParticleSetResumed(ptMissile);
	ParticleSetEndFromBelow(ptMissile, 0);
	ParticleSetSpeed(ptMissile, 0, 0, (DWORD)-6, 1);
	ParticleSetEnd(ptMissile, 0, 0, 0, 0);
	ParticleSetPlace(ptMissile, 0, 0, 120);
}

UNIT * __fastcall SkillsMonUpdateSpiderLay(UNIT *ptUnit)
{
	CMISSILEARGS tCreate;
	struct PATH *ptPath;
	UNIT *ptMissile;
	DWORD hRoom;
	int nLevel;
	int nX;
	int nY;
	int nDX;
	int nDY;
	BYTE bStep;
	int i;

	ptMissile = NULL;
	ptPath = ptUnit->ptPath;
	if (ptPath && D2CommonStepTestSquareCrossed(ptPath))
	{
		nLevel = (int)D2CommonSkillsCalcNodeLevel(ptUnit, D2CommonSkillsFindByKeyAnyItem(ptUnit, 173), 1);
		hRoom = D2CommonUnitGetPathRoom(ptUnit);
		nX = (int)D2CommonUnitGetX(ptUnit);
		nY = (int)D2CommonUnitGetY(ptUnit);
		BYTE abSteps[8] = { 10, 8, 22, 20, 18, 16, 14, 12 };
		bStep = abSteps[D2CommonMonsterRegionLookupTableB(D2CommonPathGetTargetFacingRaw((DWORD)ptPath))];
		D2CommonMonsterRegionGetOffsetPair(bStep, &nDX, &nDY);
		nX += nDX;
		nY += nDY;
		if (!D2CommonDungeonRoomIsTown(D2CommonDungeonFindRoomGame(hRoom, nX, nY)))
		{
			for (i = 0; i < 22; i++)
				((DWORD *)&tCreate)[i] = 0;
			tCreate.nDX = nX + nDX * 2;
			tCreate.dwFlags = 37;
			tCreate.hSource = ptUnit;
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nDY = nY + nDY * 2;
			tCreate.nVelocity = 3;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = 143;
			ptMissile = MissileSpawnFromArgs(&tCreate);
			SoundInstCreateOrReuse(1830, ptUnit, 0, 0, 0);
		}
	}
	return ptMissile;
}

static void __fastcall SkillsMonOnFetishAuraUse(UNIT *ptUnit, int nLevel)
{
	int nY;
	int nX;

	ptUnit->dwFlags0 |= 64;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	MissileSpawnOnDisc(ptUnit, nX, nY, (nLevel >> 1) + 3, MISSILE_CURSEEFFECTRED, 3);
}

static void __fastcall SkillsMonOnFetishInfernoUse(UNIT *ptUnit, int nLevel)
{
	int anSpread[5] = { -2, -1, 0, 1, 2 };
	DWORD dwFirst;
	DWORD dwMissile;
	int i;

	dwFirst = ptUnit->dwClassId == 415 ? 523 : 144;
	for (i = 2; i; i--)
	{
		dwMissile = dwFirst;
		if (D2CommonSeedRand(&ptUnit->tSeed, 2))
			dwMissile = dwFirst + 1;
		SkillsMonSpawnMissileSpeedSpread(ptUnit, dwMissile, anSpread, nLevel);
	}
}

static void __fastcall SkillsMonSpawnMissileSpeedSpread(UNIT *ptUnit, DWORD dwMissile, const int *pnSpread, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD *pdwSeed;
	MISSILESTXT *ptRow;
	UNIT *ptTarget;
	UNIT *ptMissile;
	UNIT *ptOwner;
	int nSpeed;
	int i;

	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	pdwSeed = &ptUnit->tSeed;
	tCreate.dwFlags = 37;
	tCreate.hSource = ptUnit;
	if (D2CommonSeedRand(pdwSeed, 4))
		tCreate.dwFlags |= 16384;
	tCreate.dwMissile = dwMissile;
	tCreate.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.nLevel = nLevel;
	ptRow = (MISSILESTXT *)D2CommonMissileTblsGetMissile(dwMissile);
	tCreate.nVelocity = pnSpread[D2CommonSeedRand(pdwSeed, 5)] + ptRow->Vel;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{

		D2CommonPathTurnToSquare(ptUnit->ptPath, D2CommonUnitGetX(ptTarget), ((int)D2CommonUnitGetY(ptTarget)), 0);
		tCreate.nDX = (int)D2CommonUnitGetX(ptTarget);
		tCreate.nDY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		tCreate.nDX = (int)D2CommonPathGetTargetXRaw((DWORD)ptUnit->ptPath);
		tCreate.nDY = (int)D2CommonPathGetTargetYRaw((DWORD)ptUnit->ptPath);
	}
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	ptOwner = UnitFindReferenced(ptMissile);
	ptRow = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
	nSpeed = ptRow->Param2 + nLevel - 1;
	if (ptOwner->dwClassId == 359)
		nSpeed += 3;
	D2CommonPathSetDistMax(ptMissile->ptPath, nSpeed);
	D2CommonUnitSetMissileAnimRate(ptMissile, ((int)ptRow->AnimLen << 8) / nSpeed);
	D2CommonMissileSetRange(ptMissile, nSpeed);
	D2CommonMissileSetRangeLeft(ptMissile, nSpeed);
}

static BOOL __fastcall SkillsMonOnDiabLightStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	D2CommonSkillsSetNodeScratchC(hSkill, 0);
	return TRUE;
}

static void __fastcall SkillsMonOnDiabLightUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	int nCount;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	nCount = (int)D2CommonSkillsGetNodeScratchC(hSkill) + 1;
	if (nCount < 0)
	{
		D2CommonSkillsSetNodeScratchC(hSkill, nCount);
		return;
	}
	D2CommonSkillsSetNodeScratchC(hSkill, 0);
	{
		int anSpread[5] = { -1, -3, -2, -1, 0 };
		SkillsMonSpawnMissileSpeedSpread(ptUnit, MISSILE_DIABLIGHT, anSpread, nLevel);
	}
}

static BOOL __fastcall SkillsMonOnZakarumHealStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	UnitAddOverlay(ptTarget, 27, 0);
	return TRUE;
}

static BOOL __fastcall SkillsMonOnSubmergeStart(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 &= 0xFFFFFFF1;
	return TRUE;
}

#line 597
static void __fastcall SkillsMonOnSubmergeUse(UNIT *ptUnit, int nLevel)
{
	int nFrame;
	int nCount;

	D2CommonUnitGetAnimFrameAndCount(ptUnit, &nFrame, &nCount);
	if (nFrame <= 0)
		ptUnit->nSeqRate = 0;
	ptUnit->bAnimEvent = 0;
}

#line 614
static BOOL __fastcall SkillsMonOnResurrectStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	if (ptUnit->eType == UNIT_PLAYER)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	MonsterCreateLight(ptTarget);
	if (D2CommonMonsterUnitGetTypeLocalIndex(ptUnit) == 58)
		SoundInstCreateOrReuse(938, ptUnit, 0, 0, 0);
	return TRUE;
}

static void __fastcall SkillsMonOnPrimeBoltUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreateMissile;
	DWORD dwMissile;
	int nCount;
	int i;

	nCount = nLevel + 2;
	dwMissile = 56;
	ptUnit->dwFlags0 |= 64;
	if (ptUnit->eType == UNIT_MONSTER && D2CommonMonsterUnitGetTypeLocalIndex(ptUnit) == 492)
		dwMissile = 450;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreateMissile)[i] = 0;
	tCreateMissile.dwFlags = 33;
	tCreateMissile.hSource = ptUnit;
	tCreateMissile.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreateMissile.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.dwMissile = dwMissile;
	tCreateMissile.pfnModify = SkillsSorOnMissileMadeSetPath;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&tCreateMissile.nDX, (DWORD *)&tCreateMissile.nDY))
		return;
#line 951
	D2ASSERT(tCreateMissile.nDX && tCreateMissile.nDY);
	for (i = 0; i < nCount; i++)
	{
		tCreateMissile.dwModifyArg = (DWORD)i;
		MissileSpawnFromArgs(&tCreateMissile);
	}
}
static void __fastcall SkillsMonOnNovaUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwMissile;

	dwMissile = ptUnit->dwClassId != 243 ? 119 : 176;
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, dwMissile, 65535, (DWORD)nLevel, D2CommonMissileTblsGetVel(dwMissile));
}

static void __fastcall SkillsMonOnPrimePoisonballUse(UNIT *ptUnit, int nLevel)
{
	struct PATH *ptPath;
	UNIT *ptTarget;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileTowardAim(ptUnit, MISSILE_POISONBALL, (DWORD)nLevel);
	ptPath = ptUnit->ptPath;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
	{
		nX = (int)D2CommonPathGetTargetXRaw((DWORD)ptPath);
		nY = (int)D2CommonPathGetTargetYRaw((DWORD)ptPath);
	}
	else
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	nDY = 5;
	nDX = 5;
	D2CommonPathSetTarget(ptPath, 0);
	for (i = 3; i; i--)
	{
		if (D2CommonSeedRand(&ptUnit->tSeed, 2))
			nDX = -nDX;
		if (D2CommonSeedRand(&ptUnit->tSeed, 2))
			nDY = -nDY;
		D2CommonPathSetTargetCoord(ptPath, nX + nDX, nY + nDY);
		SkillsSpawnMissileTowardAim(ptUnit, MISSILE_POISONBALL, (DWORD)nLevel);
	}
	D2CommonPathSetTarget(ptPath, ptTarget);
}

#define SKILLSMON_RING_X \
	{ 0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1 }
#define SKILLSMON_RING_Y \
	{ 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2 }

static void __fastcall SkillsMonOnPrimePoisonNovaUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptRow;
	int i;

	ptUnit->dwFlags0 |= 64;
	ptRow = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_PRIMEPOISONCLOUD);
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 31;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwMissile = 220;
	tCreate.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.nVelocity = ptRow->Param1 << 6;
	tCreate.nLevel = nLevel;
	tCreate.nSubLoops = nLevel - 1;
	{
	int anRingX[16] = SKILLSMON_RING_X;
	int anRingY[16] = SKILLSMON_RING_Y;
	for (i = 0; i < 16; i += 2)
	{
		tCreate.nDX = anRingX[i];
		tCreate.nDY = anRingY[i];
		MissileSpawnFromArgs(&tCreate);
	}
	tCreate.nVelocity = ptRow->Param2 << 6;
	for (i = 0; i < 15; i += 2)
	{
		tCreate.nDX = anRingX[i + 1];
		tCreate.nDY = anRingY[i + 1];
		MissileSpawnFromArgs(&tCreate);
	}
	}
}

static void __fastcall SkillsMonOnFingerMageSpiderUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	int nY;
	int nX;
	int i;

	ptUnit->dwFlags0 |= 64;
	D2CommonMissileTblsGetMissile(MISSILE_FINGERMAGESPIDER);
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 3;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwMissile = 177;
	tCreate.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.nLevel = nLevel;
	tCreate.nSubLoops = nLevel - 1;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		D2CommonPathTurnToSquare(ptUnit->ptPath, D2CommonUnitGetX(ptTarget), D2CommonUnitGetY(ptTarget), 0);
		nX = (int)D2CommonUnitGetX(ptTarget);
		tCreate.nDX = nX - (int)D2CommonUnitGetX(ptUnit);
		nY = (int)D2CommonUnitGetY(ptTarget);
		tCreate.nDY = nY - (int)D2CommonUnitGetY(ptUnit);
		MissileSpawnFromArgs(&tCreate);
		return;
	}
	nX = (int)D2CommonUnitGetX(ptUnit);
	tCreate.nDX = (int)D2CommonPathGetTargetXRaw((DWORD)ptUnit->ptPath) - nX;
	nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.nDY = (int)D2CommonPathGetTargetYRaw((DWORD)ptUnit->ptPath) - nY;
	MissileSpawnFromArgs(&tCreate);
}

static void __fastcall SkillsMonOnRegurgitatorEatUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD hSkill;
	DWORD *pdwSeed;
	int nDraw;
	int i;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	ptUnit->dwFlags0 |= 64;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	pdwSeed = &ptUnit->tSeed;
	tCreate.dwFlags = 8225;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;

	tCreate.nDX = (int)D2CommonSeedRand(pdwSeed, 5) + (int)D2CommonUnitGetX(ptUnit) - 3;
	tCreate.nDY = (int)D2CommonSeedRand(pdwSeed, 5) + (int)D2CommonUnitGetY(ptUnit) - 3;
	tCreate.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.nLevel = nLevel;
	D2CommonSkillsSetNodeScratchC(hSkill, tCreate.nX);
	D2CommonSkillsSetNodeScratchD(hSkill, tCreate.nY);
	tCreate.dwMissile = 115;
	SkillsSpawnMissileSpread(ptUnit, &tCreate, 2, 1);
	tCreate.dwMissile = 20;
	SkillsSpawnMissileSpread(ptUnit, &tCreate, 4, 5);
}

static void __fastcall SkillsMonOnDiabWallUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int i;

	ptUnit->dwFlags0 |= 64;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	tCreate.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 179;
	tCreate.pfnModify = SkillsMonOnDiabWallMissileMade;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&tCreate.nDX, (DWORD *)&tCreate.nDY))
		return;
	for (i = 0; i < nLevel; i++)
	{
		tCreate.dwModifyArg = (DWORD)i;
		MissileSpawnFromArgs(&tCreate);
	}
}

static void __fastcall SkillsMonOnDiabWallMissileMade(UNIT *ptMissile, DWORD dwNumber)
{
	struct PATH *ptPath;
	DWORD *pdwSeed;
	int nRange;

	if (!ptMissile)
		return;
	nRange = (int)D2CommonMissileGetRange(ptMissile);
	if (nRange >= 78)
	{
		nRange = 77;
		D2CommonMissileSetRange(ptMissile, 77);
		D2CommonMissileSetRangeLeft(ptMissile, 77);
	}
	ptPath = ptMissile->ptPath;
	pdwSeed = &ptMissile->tSeed;
	D2CommonSeedSet(pdwSeed, D2CommonPathGetTargetXRaw((DWORD)ptPath) + dwNumber);
	if (D2CommonSeedRand(pdwSeed, 100) < 20)
		return;
	D2CommonPathSetType(ptPath, 10);
	D2CommonPathSetDistMax(ptPath, nRange);
	D2CommonPathCompute(ptPath, ptMissile);
}

static BOOL __fastcall SkillsMonOnDiabRunStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	D2CommonSkillsSetNodeFlags(hSkill, 0);
	return TRUE;
}

static void __fastcall SkillsMonOnDiabRunUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	struct PATH *ptPath;
	DWORD dwTarget;
	int nFrame;
	int nCount;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	D2CommonUnitGetAnimFrameAndCount(ptUnit, &nFrame, &nCount);
	if (nFrame > 13)
		return;
	ptPath = ptUnit->ptPath;
	dwTarget = D2CommonPathGetTarget(ptPath);
	if ((dwTarget && (int)D2CommonUnitCalcEdgeDistance(dwTarget, ptUnit) <= 1) || (D2CommonSkillsGetNodeFlags(hSkill) & 2))
	{
		D2CommonSkillsSetNodeFlags(hSkill, 0);
		ptUnit->nAnimLength = 2048;
		D2CommonUnitSetAnimSequencePos(ptUnit, 14);
		return;
	}
	if (nFrame == 5)
	{
		D2CommonPathSetVelocity(ptPath, D2CommonStatsUnitGetValue(ptUnit, 67) * 5120 / 100);
		ptPath = ptUnit->ptPath;
		D2CommonPathSetType(ptPath, 1);
		D2CommonPathCompute(ptPath, ptUnit);
		D2CommonSkillsSetNodeFlags(hSkill, 1);
	}
	else if (nFrame == 13)
	{
		ptUnit->nAnimLength = 4096;
		D2CommonUnitSetAnimSequencePos(ptUnit, 6);
	}
}

static void __fastcall SkillsMonSpawnMissileByLevel(UNIT *ptUnit, int nLevel)
{
	DWORD dwStat;
	DWORD dwClass;
	int nMissile;

	nMissile = nLevel;
	ptUnit->dwFlags0 |= 64;
	dwStat = D2CommonStatsUnitGetValue(ptUnit, 12);
	dwClass = D2CommonMonsterUnitGetTypeLocalIndex(ptUnit);
	switch (nMissile)
	{
	case 20:
		if (dwClass == 242)
			nMissile = 276;
		break;
	case 21:
		if (dwClass == 131)
			nMissile = 277;
		break;
	case 67:
	case 68:
	case 69:
	case 70:
		if (dwClass == 311 || dwClass == 312)
			nMissile += 256;
		break;
	case 120:
	case 121:
	case 122:
		if (D2CommonStatsGetTotalValue(ptUnit, 157))
		{
			nMissile = 27;
			dwStat = 1;
		}
		else if (D2CommonStatsGetTotalValue(ptUnit, 158))
		{
			nMissile = 41;
			dwStat = 1;
		}
		break;
	}
	SkillsSpawnMissileTowardAim(ptUnit, (DWORD)nMissile, dwStat);
}

static BOOL __fastcall SkillsMonOnNestStart(UNIT *ptUnit, int nLevel)
{
	int nClass;
	int nX;
	int nY;
	int nMode;
	DWORD hSkill;
	DWORD hRoom;

	D2CommonMonsterGetSpecialPosition(ptUnit, &nClass, &nX, &nY, &nMode, 0, SkillsMonGetAiField10);
	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	D2CommonSkillsSetNodeScratchD(hSkill, nX);
	D2CommonSkillsSetNodeScratchE(hSkill, nY);
	hRoom = (DWORD)D2CommonDungeonFindRoomGame(D2CommonUnitGetPathRoom(ptUnit), nX, nY);
	D2CommonCollisnSetPattern(hRoom, nX, nY, 1, 256);
	return TRUE;
}

static DWORD __fastcall SkillsMonGetAiField10(UNIT *ptUnit)
{
	return MonsterAiGetField10(MonsterGetAi((CMONSTERDATA *)ptUnit->uTypeData));
}

static void __fastcall SkillsMonOnNestUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	DWORD dwX;
	DWORD dwY;
	DWORD hRoom;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	dwX = D2CommonSkillsGetNodeScratchD(hSkill);
	dwY = D2CommonSkillsGetNodeScratchE(hSkill);
	if (!dwX && !dwY)
		return;
	D2CommonSkillsSetNodeScratchD(hSkill, 0);
	D2CommonSkillsSetNodeScratchE(hSkill, 0);
	if (!D2CommonDungeonFindRoomGame(D2CommonUnitGetPathRoom(ptUnit), dwX, dwY))
		return;
	hRoom = (DWORD)D2CommonDungeonFindRoomGame(D2CommonUnitGetPathRoom(ptUnit), dwX, dwY);
	D2CommonCollisnClearPattern(hRoom, dwX, dwY, 1, 256);
}

#line 597

#line 1280
static void __fastcall SkillsMonOnMonBlizzardUse(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileAtAim(ptUnit, MISSILE_MONBLIZCENTER, (DWORD)nLevel);
}

static BOOL __fastcall SkillsMonOnMosquitoStart(UNIT *ptUnit, int nLevel)
{
	D2SEED tSeed;
	UNIT *ptTarget;
	MONSTATS *ptStats;
	DWORD hSkill;
	int nRange;
	int nDraw;
	int nCount;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	ptStats = (MONSTATS *)D2CommonMonsterTblsGetStats(ptUnit->dwClassId);
	D2CommonSeedInit(&tSeed);
	D2CommonSeedSet(&tSeed, 1397049683);
	tSeed.dwHigh = ptTarget->dwId;
	nRange = (int)ptStats->AIParam[1] - (int)ptStats->AIParam[0];
	if (nRange)
		nDraw = (int)D2CommonSeedRand(&tSeed, nRange);
	else
		nDraw = 0;
	nCount = (int)ptStats->AIParam[0] + nDraw;
	if (nCount < 1)
		nCount = 1;
	D2CommonSkillsSetNodeScratchC(hSkill, nCount);
	D2CommonSkillsSetNodeScratchD(hSkill, ptTarget->dwId);
	D2CommonSkillsSetNodeScratchE(hSkill, ptTarget->eType);
	return TRUE;
}

static void __fastcall SkillsMonOnMosquitoUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	DWORD dwCount;
	DWORD dwType;
	UNIT *ptTarget;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	dwCount = D2CommonSkillsGetNodeScratchC(hSkill);

	ptTarget = UnitGetFromId(D2CommonSkillsGetNodeScratchD(hSkill), D2CommonSkillsGetNodeScratchE(hSkill));
	if (!ptTarget)
		dwCount = 1;
	if (!D2CommonUnitTestPositionClear(ptUnit, ptTarget, 0))
		return;
	if (!--dwCount)
		return;
	D2CommonUnitSetAnimSequencePos(ptUnit, 12);
	ptUnit->nAnimLength = (ptUnit->nAnimLength & 0xFFFFFF00) + 256;
	D2CommonSkillsSetNodeScratchC(hSkill, dwCount);
}

#line 1345
static void __fastcall SkillsMonOnMonBoneSpiritUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	UNIT *ptTarget;
	UNIT *ptMissile;
	int nDX;
	int nDY;
	int i;

	ptUnit->dwFlags0 |= 64;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 32;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.hTarget = ptTarget;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 329;
	if (!ptTarget)
		tCreate.dwFlags = 1056;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	if (ptTarget)
	{
		D2CommonMissileSetScratchFirst(ptMissile, 1);
		return;
	}
	D2CommonMissileSetScratchFirst(ptMissile, 2);
	nDX = nX - (int)D2CommonUnitGetX(ptUnit);
	nDY = nY - (int)D2CommonUnitGetY(ptUnit);
	D2CommonMissileSetScratchSecond(ptMissile, ((DWORD)(int)(short)nDY << 16) + (DWORD)(int)(short)nDX);
}

void __fastcall SkillsMonOnMonCurseCastUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nValue;
	UNIT *ptMissile;
	int i;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	ptUnit->dwFlags0 |= 64;
	nValue = (int)D2CommonSkillsGetTypeParamTwo(SKILL_MONCURSECAST) * (nLevel - 1) / 2;
	nValue += (int)D2CommonSkillsGetTypeParamOne(SKILL_MONCURSECAST);
	for (i = 0; i < 22; i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 191;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	D2CommonMissileSetSpawnClass(ptMissile, 142);
	D2CommonMissileSetSpawnRadius(ptMissile, nValue);
}
BOOL __fastcall SkillsMonOnMonCurseCastStart(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileTowardAim(ptUnit, MISSILE_CURSECAST, (DWORD)nLevel);
	return TRUE;
}

static BOOL __fastcall SkillsMonOnHellMeteorStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptFirst;
	UNIT *ptSecond;
	UNIT *ptThird;
	UNIT *ptFourth;
	UNIT *ptFifth;
	UNIT *ptSixth;
	int nY;

	ptFirst = SkillsSpawnMissileAtAim(ptUnit, MISSILE_HELLMETEORDOWN, (DWORD)nLevel);
	ptSecond = SkillsSpawnMissileAtAim(ptUnit, MISSILE_HELLMETEORBALL, (DWORD)nLevel);
	ptThird = MissileSpawnAtPosition(ptUnit, MISSILE_HELLMETEORUP, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), (DWORD)nLevel);
	ptFourth = MissileSpawnAtPosition(ptUnit, MISSILE_HELLMETEORBALL, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), (DWORD)nLevel);
	ptFifth = MissileSpawnAtPosition(ptUnit, MISSILE_HELLMETEORLAUNCH2, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), (DWORD)nLevel);
	ptSixth = MissileSpawnAtPosition(ptUnit, MISSILE_HELLMETEORLAUNCH1, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), (DWORD)nLevel);
	if (ptThird)
		ParticleSetSpeed(ptThird, 0, 0, 15, 1);
	if (ptFourth)
		ParticleSetSpeed(ptFourth, 0, 0, 15, 1);
	if (ptFirst)
	{
		ParticleSetPlace(ptFirst, 0, 0, 5625);
		ParticleSetSpeed(ptFirst, 0, 0, (DWORD)-25, 1);
	}
	if (ptSecond)
	{
		ParticleSetPlace(ptSecond, 0, 0, 5625);
		ParticleSetSpeed(ptSecond, 0, 0, (DWORD)-25, 1);
	}
	if (ptFifth)
	{
		D2CommonUnitSetMissileAnimRate(ptSixth, 128);
		D2CommonUnitSetMissileAnimRate(ptFifth, 128);
	}
	return TRUE;
}
static BOOL __fastcall SkillsMonOnMonFrenzyStart(UNIT *ptUnit, int nLevel)
{
	if (D2CommonMonsterUnitGetTypeLocalIndex(ptUnit) == 506)
		SoundInstCreateOrReuse(304, ptUnit, 0, 0, 0);
	return TRUE;
}

static void __fastcall SkillsMonOnMonFrenzyUse(UNIT *ptUnit, int nLevel)
{
	if (D2CommonMonsterUnitGetTypeLocalIndex(ptUnit) == 506)
	{
		SoundInstCreateOrReuse(304, ptUnit, 0, 0, 0);
		ptUnit->dwFlags0 |= 64;
	}
}

static void __fastcall SkillsMonOnQueenDeathUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	int nFrame;
	int nCount;
	hSkill = D2CommonSkillsFindByKeyAnyItem(ptUnit, 216);
	nFrame = (int)ptUnit->nAnimPos >> 8;
	nCount = (int)D2CommonSkillsGetNodeScratchC(hSkill);
	switch (nFrame)
	{
	case 6:
		D2CommonUnitSetAnimSequencePos(ptUnit, 7);
		ptUnit->nAnimLength = 12800;
		return;
	case 22:
		if (nCount >= 4)
		{
			D2CommonUnitSetAnimSequencePos(ptUnit, 40);
			ptUnit->nAnimLength = 4352;
			return;
		}
		D2CommonSkillsSetNodeScratchC(hSkill, nCount + 1);
		return;
	case 30:
		UnitSndChangeMode(ptUnit, 12);
		UnitSetDead(ptUnit);
		return;
	}
}

void __fastcall SkillsMonOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	nSkillId -= SKILL_MONSTER_FIRST;
#line 1708
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_MONSTER_SKILLS);
	if (!hSkill)
		return;
	if (sgatMonsterSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatMonsterSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
	}
	if (sgatMonsterSkills[nSkillId].pfnDo)
		sgatMonsterSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = D2CommonSkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsMonOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	int nRow;
	DWORD dwSound;
	DWORD dwOverlay;

	nSkillId -= SKILL_MONSTER_FIRST;
#line 1741
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_MONSTER_SKILLS);
	nRow = nSkillId;
	if (sgatMonsterSkills[nRow].pfnStart && !sgatMonsterSkills[nRow].pfnStart(ptUnit, nLevel))
	{
		D2CommonUnitSetSkillThirdCached(ptUnit, 0);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
		return;
	}
	dwSound = MonsterGetSkillStartSound(ptUnit, (DWORD)(nSkillId + SKILL_MONSTER_FIRST), sgatMonsterSkills[nRow].dwStartSound, (DWORD)nLevel);
	if (dwSound)
		SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
	dwOverlay = (DWORD)sgatMonsterSkills[nRow].nOverlay;
	dwOverlay = MonsterSelectSkillOverlay(ptUnit, (DWORD)(nSkillId + SKILL_MONSTER_FIRST), dwOverlay, (DWORD)nLevel);
	if (dwOverlay != 0xFFFFFFFF)
		GfxUnitAddOverlay(ptUnit, dwOverlay, 2, 0, 0, 0, 0, 0);
	if (sgatMonsterSkills[nRow].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgatMonsterSkills[nRow].dwMissile);
}

#line 1339
static BOOL __fastcall SkillsMonOnMonFrozenArmorStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(2423, ptUnit, 8, 0, 0);
	return TRUE;
}
