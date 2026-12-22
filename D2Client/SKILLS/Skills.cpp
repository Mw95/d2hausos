#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Skills\\Skills.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "D2Macros.h"

#define NUM_COMMON_SKILLS			6
#define NUM_SKILL_CLASSES			10
#define MISSILEARRAY_TABLE_LENGTH	7

#define SKILLS_AROUND_X			{ 0, -1, -2, -1, 0, 1, 2, 1 }
#define SKILLS_AROUND_Y			{ 2, 1, 0, -1, -2, -1, 0, 1 }

#define SKILLS_CIRCLE_X \
	{ 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, \
	  -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, \
	  -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29 }
#define SKILLS_CIRCLE_Y \
	{ 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, \
	  16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, \
	  -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2 }

void __fastcall SkillsCalcStepLonger(int *pnX, int *pnY);
void __fastcall SkillsCalcStepTurnShort(int *pnX, int *pnY);
UNIT * __fastcall SkillsSpawnMissileTowardAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel);
UNIT * __fastcall SkillsSpawnMissileAtAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel);
BOOL __fastcall SkillsTestWeaponUsable(UNIT *ptUnit);
void __stdcall SkillsSetMissilePaceToAim(UNIT *ptMissile, UNIT *ptOwner);
void __fastcall SkillsSetUnitMissileLight(UNIT *ptUnit, DWORD dwMissile);
static BOOL __fastcall SkillsChartOnAttackStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsChartOnLeftHandSwingStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsChartOnWeaponAttackUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsChartOnThrowStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsChartOnThrowUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsChartOnUnsummonStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsOnSelectedSkillUse(UNIT *ptUnit);
void __fastcall SkillsOnModeStartAtUnit(UNIT *ptUnit, UNITMODEARGS *ptArgs);
static void __fastcall SkillsOnSkillStart(UNIT *ptUnit, int nSkillId, int nItemId, int nLevel);
static void __fastcall SkillsSetAttackOrLeftHandSwing(UNIT *ptUnit, UNITMODEARGS *ptArgs);
void __fastcall SkillsOnModeStartAtPlace(UNIT *ptUnit, UNITMODEARGS *ptArgs);
void __fastcall SkillsSpawnMissileCircleAtUnit(UNIT *ptUnit, UNIT *ptCenter, DWORD dwMissile, DWORD dwMissile2, DWORD dwLevel, DWORD dwVelocity);
static void __fastcall SkillsSpawnMissileCircle(CMISSILEARGS *ptCreate, CMISSILEARGS *ptCreate2);
void __fastcall SkillsSpawnMissileRings(int nMissiles, CMISSILEARGS *ptCreate);
void __fastcall SkillsUpdateActiveStates(UNIT *ptUnit);
UNIT * __fastcall SkillsSpawnMissileTeleport(UNIT *ptUnit, int nLevel, int nX, int nY);
void __fastcall SkillsSpawnMissileSpread(UNIT *ptUnit, CMISSILEARGS *ptCreate, int nSpread, int nCount);
static void __fastcall SkillsSetMissileFacing(UNIT *ptMissile, DWORD dwTurn);
UNIT * __fastcall SkillsFindNextTarget(SKILLFINDTARGET *ptTarget);
static void __fastcall SkillsFindUnitsNearPoint(SKILLFINDTARGET *ptTarget, UNITFINDDATA *ptFind);
int __fastcall SkillsCountUnitsNearPoint(SKILLFINDTARGET *ptTarget);
BOOL __fastcall SkillsSetModeAtTarget(UNIT *ptUnit, UNIT *ptTarget);
UNIT * __fastcall SkillsFindNextUnitInRange(UNIT *ptUnit, DWORD dwUnitId, int nRange, DWORD dwFlags);
int __fastcall SkillsCountUnitsInRange(UNIT *ptUnit, int nRange);
DWORD __fastcall SkillsGetMaskForWeaponClass(UNIT *ptUnit);
void __fastcall SkillsSetMissileSlowerByPercent(UNIT *ptMissile, int nPercent);
void __fastcall SkillsSpawnMissilesAroundAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwCount, DWORD dwSpread, DWORD dwLevel);
void __fastcall SkillsCreateDelayEvent(UNIT *ptUnit);
static void __fastcall SkillsOnDelayEnd(UNIT *ptUnit, DWORD dwUnused2);
static const SKILLCHART sgatSkillChart[NUM_COMMON_SKILLS] =
{
	{ SkillsChartOnAttackStart, SkillsChartOnWeaponAttackUse },
	{ NULL, NULL },
	{ SkillsChartOnThrowStart, SkillsChartOnThrowUse },
	{ SkillsChartOnUnsummonStart, NULL },
	{ SkillsChartOnThrowStart, SkillsChartOnThrowUse },
	{ SkillsChartOnLeftHandSwingStart, SkillsChartOnWeaponAttackUse },
};

static const SKILLRANGE sgatSkillRanges[NUM_SKILL_CLASSES] =
{
	{ 6, 30 },
	{ 36, 30 },
	{ 66, 30 },
	{ 96, 30 },
	{ 126, 30 },
	{ 156, 61 },
	{ 217, 4 },
	{ 221, 30 },
	{ 251, 30 },
	{ 281, 38 },
};

static const int sganSignX[4] =
{
	-1,
	1,
	1,
	-1,
};

static const int sganSignY[4] =
{
	-1,
	-1,
	1,
	1,
};

static const int sganRingA[MISSILEARRAY_TABLE_LENGTH] =
{
	18,
	20,
	17,
	20,
	15,
	19,
	18,
};

static const int sganRingB[MISSILEARRAY_TABLE_LENGTH] =
{
	8,
	2,
	11,
	4,
	13,
	6,
	9,
};

static const int sganRingX[MISSILEARRAY_TABLE_LENGTH + 1] =
{
	20,
	-20,
	0,
	0,
	14,
	-14,
	-14,
	14,
};

static const int sganRingY[MISSILEARRAY_TABLE_LENGTH + 1] =
{
	0,
	0,
	20,
	-20,
	14,
	14,
	-14,
	-14,
};

void __fastcall SkillsEMonUpdateRiding(UNIT *ptUnit);
void __fastcall SkillsEMonUpdateTrail(UNIT *hUnit);
void __fastcall SkillsDruidUpdateHurricane(UNIT *ptUnit);
void __fastcall SkillsDruidUpdateArmageddon(UNIT *ptUnit);

static const SKILLSTATEDO scptActiveStateChart[8] =
{
	{ 62, SkillsItemOnActiveState },
	{ 47, SkillsPalUpdateSanctuary },
	{ 88, SkillsSorUpdateShiverArmor },
	{ 143, SkillsEMonUpdateRiding },
	{ 150, SkillsEMonUpdateTrail },
	{ 144, SkillsDruidUpdateHurricane },
	{ 145, SkillsDruidUpdateArmageddon },
	{ 0, NULL },
};

PFNSKILLPASSON sgpfnSkillPassOn[NUM_SKILL_CLASSES][2] =
{
	{ SkillsAmaOnSkillStart, SkillsAmaOnSkillUse },
	{ SkillsSorOnSkillStart, SkillsSorOnSkillUse },
	{ SkillsNecOnSkillStart, SkillsNecOnSkillUse },
	{ SkillsPalOnSkillStart, SkillsPalOnSkillUse },
	{ SkillsBarOnSkillStart, SkillsBarOnSkillUse },
	{ SkillsMonOnSkillStart, SkillsMonOnSkillUse },
	{ SkillsItemOnStart, SkillsItemOnUse },
	{ SkillsDruidOnSkillStart, SkillsDruidOnSkillUse },
	{ SkillsAssOnSkillStart, SkillsAssOnSkillUse },
	{ SkillsEMonOnSkillStart, SkillsEMonOnSkillUse },
};

void __fastcall SkillsCalcStepLonger(int *pnX, int *pnY)
{
	int nSquare;

	nSquare = *pnY * *pnY + *pnX * *pnX;
	if (nSquare < 4)
	{
		*pnX = *pnX * 4;
		*pnY = *pnY << 2;
		nSquare = *pnY * *pnY + *pnX * *pnX;
	}
	if (nSquare < 16)
	{
		*pnX = *pnX * 2;
		*pnY = *pnY << 1;
	}
}

void __fastcall SkillsCalcStepTurnShort(int *pnX, int *pnY)
{
	int nX;
	int nY;

	nY = *pnY;
	nX = -*pnX;
	while (nX * nX + nY * nY > 3)
	{
		nY = nY / 2;
		nX = nX / 2;
	}
	*pnX = nY;
	*pnY = nX;
}

static inline void SkillsFindAim(UNIT *ptUnit, int *pnX, int *pnY)
{
	UNIT *ptTarget;
	int nDir;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		*pnX = (int)D2CommonUnitGetX(ptTarget);
		*pnY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		PATH *ptPath = ptUnit->ptPath;

		*pnX = (int)D2CommonPathGetTargetXRaw((DWORD)ptPath);
		*pnY = (int)D2CommonPathGetTargetYRaw((DWORD)ptPath);
	}
	if (!*pnX || !*pnY)
	{
		nDir = D2CommonUnitGetPathFlagByte(ptUnit) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			*pnX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
			*pnY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
		}
	}
}

UNIT * __fastcall SkillsSpawnMissileTowardAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel)
{
	int nX;
	int nY;
	char szMessage[52];

	SkillsFindAim(ptUnit, &nX, &nY);
	if (!nX || !nY)
	{
#line 109
		D2WARNMSG((const char *)FogDataArraysSprintf(szMessage, "Missile %d fired with zero target", dwMissile));
	}
	if (!nX && !nY)
		return NULL;
	return MissileSpawnTowardsPosition(ptUnit, dwMissile, nX, nY, dwLevel);
}

UNIT * __fastcall SkillsSpawnMissileAtAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel)
{

	UNIT *ptTarget;
	int nX;
	int nY;
	int nDir;
	char szMessage[52];
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		PATH *ptPath = ptUnit->ptPath;

		nX = (int)D2CommonPathGetTargetXRaw((DWORD)ptPath);
		nY = (int)D2CommonPathGetTargetYRaw((DWORD)ptPath);
	}
	if (!nX || !nY)
	{
		nDir = D2CommonUnitGetPathFlagByte(ptUnit) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			nX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
			nY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
		}
	}
	if (!nX || !nY)
	{
#line 122
		D2WARNMSG((const char *)FogDataArraysSprintf(szMessage, "Missile %d fired with zero target", dwMissile));
	}
	if (!nX && !nY)
		return NULL;
	if (D2CommonUnitUtilGetDistanceRaw((DWORD)ptUnit, (DWORD)nX, (DWORD)nY) > 100)
		return NULL;
	return MissileSpawnAtPosition(ptUnit, dwMissile, nX, nY, dwLevel);
}

BOOL __fastcall SkillsTestWeaponUsable(UNIT *ptUnit)
{
	UNIT *ptWeapon;
	UNIT *ptItem;
	DWORD hInventory;
	BOOL fWeaponOnly;

	if (ptUnit->eType != UNIT_PLAYER)
		return TRUE;
	ptWeapon = (UNIT *)D2CommonUnitGetActiveWeapon(ptUnit, FALSE);
	fWeaponOnly = TRUE;
	if (!ptWeapon)
		return fWeaponOnly;
	if (D2CommonITEMSGetShoots(ptWeapon))
	{
		fWeaponOnly = FALSE;
#line 145
		if (!D2CommonSkillsGetNodeType(D2CommonUnitGetSkillThirdCached(ptUnit)) && D2CommonStatsGetTotalValue(ptWeapon, 157))
#line 148
			return TRUE;
	}
	hInventory = ptUnit->ptInventory;
	ptItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 4);
	if (ptItem && (!fWeaponOnly || ptItem == ptWeapon) && (D2CommonITEMSGetTypeStackable(ptItem) || D2CommonITEMSGetTypeThrowable(ptItem) || D2CommonStatsGetTotalValue(ptItem, 125)))
		return D2CommonITEMSValidateQuantity(ptItem);
	ptItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 5);
	if (ptItem && (!fWeaponOnly || ptItem == ptWeapon) && (D2CommonITEMSGetTypeStackable(ptItem) || D2CommonITEMSGetTypeThrowable(ptItem) || D2CommonStatsGetTotalValue(ptItem, 125)))
		return D2CommonITEMSValidateQuantity(ptItem);
	return FALSE;
}

void __stdcall SkillsSetMissilePaceToAim(UNIT *ptMissile, UNIT *ptOwner)
{
	UNIT *ptTarget;
	int nX;
	int nY;
	int nDir;
	int nDistance;

	ptTarget = UnitFindPathTarget(ptOwner);
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		PATH *ptPath = ptOwner->ptPath;

		nX = (int)D2CommonPathGetTargetXRaw((DWORD)ptPath);
		nY = (int)D2CommonPathGetTargetYRaw((DWORD)ptPath);
	}
	if (!nX || !nY)
	{
		nDir = D2CommonUnitGetPathFlagByte(ptOwner) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			nX = (int)D2CommonUnitGetX(ptOwner) + anAroundX[nDir];
			nY = (int)D2CommonUnitGetY(ptOwner) + anAroundY[nDir];
		}
	}
	nDistance = D2CommonUnitUtilGetDistance(ptOwner, nX, nY);
	if (nDistance < 1)
		nDistance = 1;
	D2CommonUnitSetMissileAnimRate(ptMissile, 2560 / nDistance);
	D2CommonMissileSetRangeLeft(ptMissile, nDistance + 2);
	ptMissile->nAnimPos = 512;
}

void __fastcall SkillsSetUnitMissileLight(UNIT *ptUnit, DWORD dwMissile)
{
	MISSILESTXT *ptMissileTxt;
	LIGHT *ptLight;
	LIGHT *ptOld;

	ptMissileTxt = (MISSILESTXT *)D2CommonMissileTblsGetMissile(dwMissile);
	if (!ptMissileTxt->Light)
		return;
	ptLight = DLightMapCreateLight(ptUnit, 1, 1, 255, ptMissileTxt->Red, ptMissileTxt->Green, ptMissileTxt->Blue);
	DLightMapSetRadius(ptLight, ptMissileTxt->Light);
	ptOld = (LIGHT *)D2CommonSkillsExchangeSelected(ptUnit, ptLight);
	if (ptOld)
		DLightMapDestroyLight(ptOld);
}

static BOOL __fastcall SkillsChartOnAttackStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptWeapon;

	if (D2CommonCOMPOSITIsRangedAttack(ptUnit))
	{
#line 246
		(void)D2CommonSkillsGetNodeType(D2CommonUnitGetSkillThirdCached(ptUnit));
#line 222
		if (!SkillsTestWeaponUsable(ptUnit))
			return FALSE;
	}
	else
	{
		ptWeapon = (UNIT *)D2CommonUnitGetActiveWeapon(ptUnit, FALSE);
#line 253
		if (ptWeapon && D2CommonITEMSGetType(ptWeapon) == 38)
#line 229
			return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall SkillsChartOnLeftHandSwingStart(UNIT *ptUnit, int nLevel)
{
	return TRUE;
}

static void __fastcall SkillsChartOnWeaponAttackUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwMissile;

	ptUnit->dwFlags0 |= 64;
	if (D2CommonCOMPOSITIsRangedAttack(ptUnit))
	{
		if (!SkillsTestWeaponUsable(ptUnit))
			return;
		dwMissile = D2CommonSkillsGetRangedAttackCost(ptUnit);
		if (dwMissile == 65535)
			return;
		SkillsSpawnMissileTowardAim(ptUnit, dwMissile, 1);
	}
	else
		FriendlyNothingFourth((DWORD)ptUnit, (DWORD)UnitFindPathTarget(ptUnit));
}

static BOOL __fastcall SkillsChartOnThrowStart(UNIT *ptUnit, int nLevel)
{
	if (!SkillsTestWeaponUsable(ptUnit))
		return FALSE;
	return D2CommonUnitGetActiveWeapon(ptUnit, FALSE) != 0;
}

static void __fastcall SkillsChartOnThrowUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptWeapon;
	DWORD dwMissile;
	UNIT *ptTarget;
	int nX;
	int nY;
	int nDir;

	if (!SkillsTestWeaponUsable(ptUnit))
		return;
	ptUnit->dwFlags0 |= 64;
	ptWeapon = (UNIT *)D2CommonUnitGetActiveWeapon(ptUnit, FALSE);
	if (!ptWeapon)
		return;
	dwMissile = D2CommonITEMSGetTypeMissileType(ptWeapon);
#line 331
	if (D2CommonITEMSGetType(ptWeapon) == 38)
#line 281
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			nX = (int)D2CommonUnitGetX(ptTarget);
			nY = (int)D2CommonUnitGetY(ptTarget);
		}
		else
		{
			PATH *ptPath = ptUnit->ptPath;

			nX = (int)D2CommonPathGetTargetXRaw((DWORD)ptPath);
			nY = (int)D2CommonPathGetTargetYRaw((DWORD)ptPath);
		}
		if (!nX || !nY)
		{
			nDir = D2CommonUnitGetPathFlagByte(ptUnit) >> 3;
			{
				int anAroundX[8] = SKILLS_AROUND_X;
				int anAroundY[8] = SKILLS_AROUND_Y;
				nX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
				nY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
			}
		}
		MissileSpawnWithParticles(ptUnit, dwMissile, (DWORD)nX, (DWORD)nY, 1, 0);
	}
	else
		SkillsSpawnMissileTowardAim(ptUnit, dwMissile, 1);
}

static BOOL __fastcall SkillsChartOnUnsummonStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && ptTarget->eType == UNIT_MONSTER && RosterPetsGetOwnerId(ptTarget->dwId) == ptUnit->dwId)
	{
		switch (RosterPetsGetKind(ptTarget->dwId))
		{
		case 3:
		case 4:
		case 5:
		case 6:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
			return TRUE;
		}
	}
	return FALSE;
}

void __fastcall SkillsOnSelectedSkillUse(UNIT *ptUnit)
{
	DWORD hSkill;
	int nSkillId;
	int nLevel;
	PFNSKILLDO pfnDo;
	LIGHT *ptLight;
	int i;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
#line 509
	nSkillId = (int)D2CommonSkillsGetNodeType(hSkill);
#line 339
	nLevel = (int)D2CommonSkillsCalcNodeLevel(ptUnit, hSkill, 1);
	if (nSkillId < NUM_COMMON_SKILLS)
	{
		pfnDo = sgatSkillChart[nSkillId].pfnDo;
		if (pfnDo)
			pfnDo(ptUnit, nLevel);
		else
			ptUnit->dwFlags0 |= 64;
		ptLight = (LIGHT *)D2CommonSkillsExchangeSelected(ptUnit, 0);
		if (ptLight)
			DLightMapDestroyLight(ptLight);
		return;
	}
	for (i = 0; i < NUM_SKILL_CLASSES; i++)
	{
		if (nSkillId < sgatSkillRanges[i].nFirst + sgatSkillRanges[i].nCount)
		{
#line 540
			D2ASSERT(sgpfnSkillPassOn[i][1]);
			sgpfnSkillPassOn[i][1](ptUnit, nSkillId, nLevel);
			return;
		}
	}
}

void __fastcall SkillsOnModeStartAtUnit(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	UNIT *ptTarget;
	DWORD eTOU;

	if (D2CommonUnitCanDualWield(ptUnit) && ptUnit->eType != UNIT_MONSTER)
		SkillsSetAttackOrLeftHandSwing(ptUnit, ptArgs);
	eTOU = ptArgs->field_08;
	ptTarget = UnitGetFromId(ptArgs->field_0c, eTOU);
	if (ptTarget)
	{
		D2CommonUnitSetTarget(ptUnit, ptTarget);
		UnitTurnToFollowed(ptUnit, 0);
		SkillsOnSkillStart(ptUnit, (int)ptArgs->field_00, ptArgs->field_04, ptArgs->field_10);
		return;
	}
	UnitModeDispatchByType(7, ptUnit, NULL, 0);
#line 869
	D2CommonLoggingWrite(1, 2, 4, 64, D2_THIS_FILE, __LINE__, "StartsStartSkillID - Invalid Target");
}

static DWORD SkillsPickPlayerAttackMode(UNIT *ptUnit)
{
	UNIT *ptTarget;
	DWORD dwMode;
	BOOL fDraw;
	MONSTATS *ptMonStats;
	DWORD dwWeapon;
	DWORD dwLocation;
	DWORD dwPrimary;

	dwMode = 7;
	ptTarget = UnitFindPathTarget(ptUnit);
	fDraw = TRUE;
	if (ptTarget && ptTarget->eType == UNIT_MONSTER)
	{
		ptMonStats = (MONSTATS *)D2CommonMonsterTblsGetStats(ptTarget->dwClassId);
		if (ptMonStats->Height == 2)
		{
			dwMode = 8;
			fDraw = FALSE;
		}
		if (ptMonStats->Height == 1)
			fDraw = FALSE;
	}
	if (D2CommonCOMPOSITIsRangedAttack(ptUnit))
	{
		dwMode = 7;
		fDraw = FALSE;
	}
	if (!D2CommonINVENTORYGetWeapon(ptUnit->ptInventory, &dwWeapon, &dwLocation, &dwPrimary))
		dwMode = 7;
	else if (fDraw && D2CommonSeedRand(&ptUnit->tSeed, 64) < 32)
		dwMode = 8;
	return dwMode;
}

static void __fastcall SkillsOnSkillStart(UNIT *ptUnit, int nSkillId, int nItemId, int nLevel)
{
	SKILLSTXT *ptSkillData;
	UNIT *ptTarget;
	int nX;
	int nY;
	int nDir;
	DWORD dwMask;
	DWORD hSkill;
	DWORD dwMode;
	UNITMODEARGS tArgs;
	PFNSKILLSTART pfnStart;
	int i;

	ptSkillData = (SKILLSTXT *)D2CommonDataTblsGetSkill(nSkillId);
#line 649
	D2ASSERT(ptSkillData);
	if (ptSkillData->LineOfSight)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			nX = (int)D2CommonUnitGetX(ptTarget);
			nY = (int)D2CommonUnitGetY(ptTarget);
		}
		else
		{
			PATH *ptPath = ptUnit->ptPath;

			nX = (int)D2CommonPathGetTargetXRaw((DWORD)ptPath);
			nY = (int)D2CommonPathGetTargetYRaw((DWORD)ptPath);
		}
		if (!nX || !nY)
		{
			nDir = D2CommonUnitGetPathFlagByte(ptUnit) >> 3;
			{
				int anAroundX[8] = SKILLS_AROUND_X;
				int anAroundY[8] = SKILLS_AROUND_Y;
				nX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
				nY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
			}
		}
		switch (ptSkillData->LineOfSight)
		{
		case 1:
			dwMask = 4;
			break;
		case 2:
			dwMask = 7177;
			break;
		case 3:
			dwMask = 384;
			break;
		case 4:
			dwMask = 2052;
			break;
		case 5:
			dwMask = 2053;
			break;
		default:
			return;
		}
		if (!D2CommonSkillsAddFieldB(nX, nY, ptUnit, dwMask))
			return;
	}
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && ((SKILLSTXT *)D2CommonDataTblsGetSkill(nSkillId))->SearchEnemyXY && ptTarget->eType == UNIT_MONSTER && ptTarget->dwMode == 12)
	{
		switch (nSkillId)
		{
		case 70:
		case 74:
		case 80:
		case 83:
		case 95:
		case 131:
		case 142:
		case 150:
		case 285:
			break;
		case 181:
			if (ptUnit->eType != UNIT_MONSTER)
				return;
			break;
		default:
			return;
		}
	}
	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
#line 685
	if (!hSkill || (int)D2CommonSkillsGetNodeType(hSkill) != nSkillId)
#line 725
	{
		hSkill = D2CommonOrdinal10949((DWORD)ptUnit, nSkillId, nItemId);
		if (!hSkill)
		{
			D2CommonSkillsAddSkill(ptUnit, nSkillId);
			hSkill = D2CommonOrdinal10949((DWORD)ptUnit, nSkillId, nItemId);
			if (nLevel > 20)
			{
				D2CommonSkillsSetSkillLevel(ptUnit, nSkillId, 20, 0);
				D2CommonSkillsSetSkillBonus(ptUnit, nSkillId, nLevel - 20);
			}
			else
				D2CommonSkillsSetSkillLevel(ptUnit, nSkillId, nLevel, 0);
			if (!hSkill)
				return;
		}
		D2CommonUnitSetSkillThirdCached(ptUnit, hSkill);
	}
	if (nItemId != -1)
	{
		int nChargedItem;
		int nChargedSkill;
		int nCharges;

		if (!D2CommonSkillsGetNodeItemData(hSkill, &nChargedItem, &nChargedSkill, &nLevel, &nCharges) || !nCharges)
			return;
	}
	if (ptUnit != UnitGetPlayer())
	{
		if (nLevel > 20)
		{
			D2CommonSkillsSetSkillLevel(ptUnit, nSkillId, 20, 0);
			D2CommonSkillsSetSkillBonus(ptUnit, nSkillId, nLevel - 20);
		}
		else
			D2CommonSkillsSetSkillLevel(ptUnit, nSkillId, nLevel, 0);
	}
	else
		nLevel = (int)D2CommonSkillsCalcNodeLevel(ptUnit, hSkill, 1);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && !ptSkillData->TargetAlly && UnitTestSelectAlly(ptUnit, ptTarget))
		return;
	if (!ptSkillData->InTown && D2CommonDungeonRoomIsTown(D2CommonUnitGetPathRoom(ptUnit)))
	{
		D2CommonUnitSetSkillThirdCached(ptUnit, 0);
		memset(&tArgs, 0, sizeof(UNITMODEARGS));
		UnitModeDispatchByType(7, ptUnit, &tArgs, 0);
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndPlayPlayerEvent(ptUnit, 23);
		return;
	}
	if (ptUnit->eType == UNIT_PLAYER && nSkillId == 0)
		dwMode = SkillsPickPlayerAttackMode(ptUnit);
	else
		dwMode = D2CommonSkillsGetNodeModeIfAny(ptUnit, hSkill);
	if (dwMode)
		UnitSndChangeMode(ptUnit, dwMode);
	else if (!D2CommonStatsGetState(ptUnit, 12) || (nSkillId != 41 && nSkillId != 230 && nSkillId != 266))
	{
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndChangeMode(ptUnit, 1);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
	}
	if (nSkillId >= NUM_COMMON_SKILLS)
	{
		for (i = 0; i < NUM_SKILL_CLASSES; i++)
		{
			if (nSkillId < sgatSkillRanges[i].nFirst + sgatSkillRanges[i].nCount)
			{
#line 791
				D2ASSERT(sgpfnSkillPassOn[i][0]);
				sgpfnSkillPassOn[i][0](ptUnit, nSkillId, nLevel);
				return;
			}
		}
#line 796
		D2ASSERT(0);
	}
	else
	{
		pfnStart = sgatSkillChart[nSkillId].pfnStart;
		if (pfnStart && !pfnStart(ptUnit, nLevel))
		{
			D2CommonUnitSetSkillThirdCached(ptUnit, 0);
			if (ptUnit->eType == UNIT_PLAYER)
				UnitSndChangeMode(ptUnit, 1);
			if (ptUnit->eType == UNIT_MONSTER)
				UnitSndChangeMode(ptUnit, 1);
		}
	}
}

static void __fastcall SkillsSetAttackOrLeftHandSwing(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	DWORD hInventory;
	UNIT *ptLeft;
	UNIT *ptRight;
	DWORD hSkill;

	if (ptArgs->field_00)
		return;
	hInventory = ptUnit->ptInventory;
	ptLeft = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 4);
#line 824
	if (ptLeft && (!D2CommonITEMSTestEffectsActive(ptLeft) || D2CommonITEMSGetType(ptLeft) == 38))
#line 824
		ptLeft = NULL;
	ptRight = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 5);
#line 831
	if (ptRight && (!D2CommonITEMSTestEffectsActive(ptRight) || D2CommonITEMSGetType(ptRight) == 38))
#line 827
		ptRight = NULL;
	if (!D2CommonITEMSIsWeapon(ptLeft) || !D2CommonITEMSIsWeapon(ptRight))
		return;
	hSkill = D2CommonSkillsFindByKey(ptUnit, 0);
	if (!D2CommonSkillsGetNodeScratchF(hSkill))
	{
		ptArgs->field_00 = 5;
		D2CommonSkillsSetNodeScratchF(hSkill, 5);
		hSkill = D2CommonSkillsFindByKey(ptUnit, 5);
	}
	else
		D2CommonSkillsSetNodeScratchF(hSkill, 0);
	D2CommonUnitSetSkillThirdCached(ptUnit, hSkill);
}

void __fastcall SkillsOnModeStartAtPlace(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	DWORD dwX;
	DWORD dwY;

	dwX = ptArgs->field_08;
	dwY = ptArgs->field_0c;
	if (D2CommonUnitCanDualWield(ptUnit))
		SkillsSetAttackOrLeftHandSwing(ptUnit, ptArgs);
	D2CommonPathSetTargetCoord(ptUnit->ptPath, dwX, dwY);
	D2CommonUnitPathSetExtra(ptUnit, dwX, dwY);
	D2CommonUnitSetTarget(ptUnit, 0);
	SkillsOnSkillStart(ptUnit, (int)ptArgs->field_00, ptArgs->field_04, ptArgs->field_10);
}

void __fastcall SkillsSpawnMissileCircleAtUnit(UNIT *ptUnit, UNIT *ptCenter, DWORD dwMissile, DWORD dwMissile2, DWORD dwLevel, DWORD dwVelocity)
{
	CMISSILEARGS tCreate;
	CMISSILEARGS tCreate2;
	int i;
	memset(&tCreate, 0, sizeof(CMISSILEARGS));
	tCreate.dwFlags = 3;
	tCreate.nX = (int)D2CommonUnitGetX(ptCenter);
	tCreate.nY = (int)D2CommonUnitGetY(ptCenter);
	tCreate.hSource = ptUnit;
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = (int)dwLevel;
	if (dwVelocity)
	{
		tCreate.dwFlags |= 4;
		tCreate.nVelocity = (int)dwVelocity;
	}
	if (dwMissile2 == 65535)
	{
		SkillsSpawnMissileCircle(&tCreate, NULL);
		return;
	}
	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tCreate2)[i] = ((DWORD *)&tCreate)[i];
	tCreate2.dwMissile = dwMissile2;
	SkillsSpawnMissileCircle(&tCreate, &tCreate2);
}

static void __fastcall SkillsSpawnMissileCircle(CMISSILEARGS *ptCreate, CMISSILEARGS *ptCreate2)
{
	int anX[64] = SKILLS_CIRCLE_X;
	int anY[64] = SKILLS_CIRCLE_Y;
	int i;

	if (ptCreate2)
	{
		for (i = 0; i < 64; i++)
		{
			if (D2CommonSeedRand(&ptCreate->hSource->tSeed, 6))
			{
				ptCreate->nDX = anX[i];
				ptCreate->nDY = anY[i];
				MissileSpawnFromArgs(ptCreate);
			}
			else
			{
				ptCreate2->nDX = anX[i];
				ptCreate2->nDY = anY[i];
				MissileSpawnFromArgs(ptCreate2);
			}
		}
		return;
	}
	for (i = 0; i < 64; i++)
	{
		ptCreate->nDX = anX[i];
		ptCreate->nDY = anY[i];
		if (ptCreate->dwMissile == 176)
			ptCreate->dwFlags ^= 16384;
		MissileSpawnFromArgs(ptCreate);
	}
}

void __fastcall SkillsSpawnMissileRings(int nMissiles, CMISSILEARGS *ptCreate)
{
	int nRing;
	int nSign;

#line 981
	D2ASSERT((nMissiles - 1) / 5 <= MISSILEARRAY_TABLE_LENGTH);
	ptCreate->nDX = sganRingX[MISSILEARRAY_TABLE_LENGTH];
	ptCreate->nDY = sganRingY[MISSILEARRAY_TABLE_LENGTH];
	MissileSpawnFromArgs(ptCreate);
	nMissiles--;
	for (nRing = 0; nRing < MISSILEARRAY_TABLE_LENGTH; nRing++)
	{
		if (!nMissiles)
			break;
		for (nSign = 0; nSign < 4; nSign++)
		{
			if (nMissiles <= 0)
				break;
			ptCreate->nDX = sganRingA[nRing] * sganSignX[nSign];
			ptCreate->nDY = sganRingB[nRing] * sganSignY[nSign];
			MissileSpawnFromArgs(ptCreate);
			ptCreate->nDX = sganRingB[nRing] * sganSignX[nSign];
			ptCreate->nDY = sganRingA[nRing] * sganSignY[nSign];
			MissileSpawnFromArgs(ptCreate);
			nMissiles -= 2;
		}
		ptCreate->nDX = sganRingX[nRing];
		ptCreate->nDY = sganRingY[nRing];
		MissileSpawnFromArgs(ptCreate);
		nMissiles--;
	}
}

void __fastcall SkillsUpdateActiveStates(UNIT *ptUnit)
{
	int i;

	if (!D2CommonStatsUnitTestHasAction(ptUnit))
		return;
	for (i = 0; scptActiveStateChart[i].nState; i++)
	{
		if (D2CommonStatsGetState(ptUnit, scptActiveStateChart[i].nState))
		{
#line 1060
			D2ASSERT(scptActiveStateChart[i].pfnDo);
			scptActiveStateChart[i].pfnDo(ptUnit);
		}
	}
}

#line 1082
void __fastcall SkillsSpawnMissileSpread(UNIT *ptUnit, CMISSILEARGS *ptCreate, int nSpread, int nCount)
{
	DWORD dwSeed;
	DWORD hSkill;
	int nLeft;
	int nTurn;
	int nDX;
	int nDY;
	int nDraw;

	dwSeed = (DWORD)&ptUnit->tSeed;
	nTurn = (int)D2CommonSeedRand(dwSeed, 4);
	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
	if (nCount <= 0)
		return;
	nLeft = nCount;
	do
	{
		switch (nTurn)
		{
		case 0:
			nDX = -16;
			nDY = -16;
			break;
		case 2:
			nDX = 16;
			nDY = 16;
			break;
		case 1:
		case 3:
			nDX = -16;
			nDY = 16;
			break;
		default:
			nDX = 0;
			nDY = 0;
			break;
		}
		nTurn = (nTurn + 1) % 4;
		if (nSpread * 2 != 0)
			nDraw = (int)D2CommonSeedRand(dwSeed, nSpread * 2);
		else
			nDraw = 0;
		ptCreate->nX = (int)D2CommonSkillsGetNodeScratchC(hSkill) + (nDraw - nSpread);
		if (nSpread * 2 != 0)
			nDraw = (int)D2CommonSeedRand(dwSeed, nSpread * 2);
		else
			nDraw = 0;
		ptCreate->nY = (int)D2CommonSkillsGetNodeScratchD(hSkill) + (nDraw - nSpread);
		ptCreate->pfnModify = SkillsSetMissileFacing;
		ptCreate->nDX = ptCreate->nX + nDX;
		ptCreate->nDY = ptCreate->nY + nDY;
		ptCreate->dwModifyArg = (DWORD)nTurn;
		MissileSpawnFromArgs(ptCreate);
	}
	while (--nLeft);
}

static void __fastcall SkillsSetMissileFacing(UNIT *ptMissile, DWORD dwTurn)
{
	D2CommonPathSetFacingImmediate(ptMissile->ptPath, (dwTurn & 0xFFFFFF00u) | (BYTE)(dwTurn << 4));
}

UNIT * __fastcall SkillsFindNextTarget(SKILLFINDTARGET *ptTarget)
{
	DWORD dwNextId;
	UNIT *ptNext;
	DWORD dwLeastId;
	UNIT *ptLeast;
	UNITFINDDATA tFind;
	UNIT *ptUnit;
	DWORD dwId;
	int i;

	ptNext = NULL;
	ptLeast = NULL;
#line 1221
	D2ASSERT(ptTarget);
	SkillsFindUnitsNearPoint(ptTarget, &tFind);
	dwLeastId = ptTarget->dwUnitId;
	dwNextId = 0xFFFFFFFF;
	for (i = 0; i < (int)tFind.nNumUnits; i++)
	{
		ptUnit = tFind.phUnitsArray[i];
		dwId = ptUnit->dwId;
		if (!UnitTestSelectEnemy(ptTarget->hUnit, ptUnit))
			continue;
		if ((ptTarget->dwFlags & 4) && !D2CommonUnitTestPositionClear(ptTarget->hUnit, ptUnit, 0))
			continue;
		if ((ptTarget->dwFlags & 8) && !D2CommonSkillsAddFieldB(D2CommonUnitGetX(ptTarget->hUnit), D2CommonUnitGetY(ptTarget->hUnit), ptUnit, ptTarget->dwCollisionMask))
			continue;
		if (dwId > ptTarget->dwUnitId && dwId < dwNextId)
		{
			dwNextId = dwId;
			ptNext = tFind.phUnitsArray[i];
		}
		if (dwId <= dwLeastId)
		{
			dwLeastId = dwId;
			ptLeast = tFind.phUnitsArray[i];
		}
	}
	D2CommonUnitFindsFreeArray(&tFind);
	if (dwNextId == ptTarget->dwUnitId || dwNextId == 0xFFFFFFFF)
		ptNext = ptLeast;
	return ptNext;
}

static void __fastcall SkillsFindUnitsNearPoint(SKILLFINDTARGET *ptTarget, UNITFINDDATA *ptFind)
{
	UNITFINDARGS tArgs;
	DWORD dwFlags;
	DWORD hRoom;
	int i;

#line 1145
	D2ASSERT(ptTarget);
	for (i = 0; i < 11; i++)
		((DWORD *)ptFind)[i] = 0;
	dwFlags = 8832;
	if (ptTarget->dwFlags & 1)
		dwFlags = 8833;
	if (ptTarget->dwFlags & 2)
		dwFlags |= 2;
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.hExcluded = ptTarget->hUnit;
	tArgs.dwFlags = dwFlags;
	tArgs.nX = ptTarget->nX;
	tArgs.nY = ptTarget->nY;
	tArgs.nDistance = ptTarget->nRange;
	tArgs.pFieldPair = (void *)D2CommonFieldTblsAllocPair();
	D2CommonFieldTblsSetPair(tArgs.pFieldPair, ptTarget->nX, ptTarget->nY);
	hRoom = (DWORD)D2CommonDungeonFindRoomGame(D2CommonUnitGetPathRoom(ptTarget->hUnit), ptTarget->nX, ptTarget->nY);
	if (!hRoom)
	{
		D2CommonFieldTblsFreePair(tArgs.pFieldPair);
		ptFind->nNumUnits = 0;
		return;
	}
	D2CommonUnitFindsInit(0, ptFind, hRoom, ptTarget->nX, ptTarget->nY, ptTarget->nRange, 0, &tArgs);
	ptFind->dwFlags = dwFlags;
	D2CommonUnitFindsFindUnits(ptFind);
	D2CommonFieldTblsFreePair(tArgs.pFieldPair);
}

#line 1270
BOOL __fastcall SkillsSetModeAtTarget(UNIT *ptUnit, UNIT *ptTarget)
{
	UNITMODEARGS tArgs;

	memset(&tArgs, 0, sizeof(UNITMODEARGS));
	tArgs.field_00 = 0;
	tArgs.field_04 = -1;
	tArgs.field_08 = ptTarget->eType;
	tArgs.field_0c = ptTarget->dwId;
	tArgs.field_10 = 1;
	UnitModeDispatchByType(22, ptUnit, &tArgs, 1);
	return TRUE;
}

UNIT * __fastcall SkillsFindNextUnitInRange(UNIT *ptUnit, DWORD dwUnitId, int nRange, DWORD dwFlags)
{
	SKILLFINDTARGET tTarget;

	memset(&tTarget, 0, sizeof(SKILLFINDTARGET));
	tTarget.hUnit = ptUnit;
	tTarget.dwFlags = dwFlags | 3;
	tTarget.dwUnitId = dwUnitId;
	tTarget.nX = (int)D2CommonUnitGetX(ptUnit);
	tTarget.nY = (int)D2CommonUnitGetY(ptUnit);
	tTarget.nRange = nRange;
	if ((BYTE)dwFlags & 8)
		tTarget.dwCollisionMask = 2053;
	return SkillsFindNextTarget(&tTarget);
}

int __fastcall SkillsCountUnitsInRange(UNIT *ptUnit, int nRange)
{
	SKILLFINDTARGET tTarget;

	memset(&tTarget, 0, sizeof(SKILLFINDTARGET));
	tTarget.dwFlags = 3;
	tTarget.hUnit = ptUnit;
	tTarget.nX = (int)D2CommonUnitGetX(ptUnit);
	tTarget.nY = (int)D2CommonUnitGetY(ptUnit);
	tTarget.nRange = nRange;
	return SkillsCountUnitsNearPoint(&tTarget);
}

DWORD __fastcall SkillsGetMaskForWeaponClass(UNIT *ptUnit)
{
	DWORD dwKind;

	dwKind = 0;
	D2CommonCOMPOSITGetUnitWeaponClass(ptUnit, ptUnit->ptInventory, &dwKind, 0xFFFFFFFF, 1);
	return dwKind == 7 ? 31 : 0;
}

#line 1174
int __fastcall SkillsCountUnitsNearPoint(SKILLFINDTARGET *ptTarget)
{
	UNITFINDDATA tFind;
	int nFound;

#line 1263
	D2ASSERT(ptTarget);
	SkillsFindUnitsNearPoint(ptTarget, &tFind);
	nFound = (int)tFind.nNumUnits;
	D2CommonUnitFindsFreeArray(&tFind);
	return nFound;
}

#line 1322
void __fastcall SkillsSetMissileSlowerByPercent(UNIT *ptMissile, int nPercent)
{
	ptMissile->nAnimPos = (DWORD)(((100 - nPercent) * ((int)ptMissile->nAnimPos >> 8) / 100) << 8);
}

void __fastcall SkillsSpawnMissilesAroundAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwCount, DWORD dwSpread, DWORD dwLevel)
{
	UNIT *ptTarget;
	int nX;
	int nY;
	int nDir;
	int nCount;
	int nSpread;
	int nPointX;
	int nPointY;
	int nDraw;
	int i;

	nCount = (int)dwCount;
	nSpread = (int)dwSpread;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		PATH *ptPath = ptUnit->ptPath;

		nX = (int)D2CommonPathGetTargetXRaw((DWORD)ptPath);
		nY = (int)D2CommonPathGetTargetYRaw((DWORD)ptPath);
	}
	if (!nX || !nY)
	{
		nDir = D2CommonUnitGetPathFlagByte(ptUnit) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			nX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
			nY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
		}
	}
	D2CommonSeedSet(&ptUnit->tSeed, nX);
	for (i = 0; i < nCount; i++)
	{
		if (nSpread * 2 != 0)
			nDraw = (int)D2CommonSeedRand(&ptUnit->tSeed, nSpread * 2);
		else
			nDraw = 0;
		nPointX = nDraw - nSpread + nX;
		if (nSpread * 2 != 0)
			nDraw = (int)D2CommonSeedRand(&ptUnit->tSeed, nSpread * 2);
		else
			nDraw = 0;
		nPointY = nDraw - nSpread + nY;
		if ((DWORD)D2CommonUnitUtilGetDistance(ptUnit, nPointX, nPointY) < 2)
			i--;
		else
			MissileSpawnWithParticles(ptUnit, dwMissile, (DWORD)nPointX, (DWORD)nPointY, dwLevel, 0);
	}
}

#line 1066
UNIT * __fastcall SkillsSpawnMissileTeleport(UNIT *ptUnit, int nLevel, int nX, int nY)
{
	CMISSILEARGS tCreate;
	DWORD hPath;

	hPath = (DWORD)ptUnit->ptPath;
	memset(&tCreate, 0, sizeof(CMISSILEARGS));
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX ? nX : (int)D2CommonPathGetTargetXRaw(hPath);
	tCreate.nY = nY ? nY : (int)D2CommonPathGetTargetYRaw(hPath);
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 97;
	return MissileSpawnFromArgs(&tCreate);
}

#line 1385
void __fastcall SkillsCreateDelayEvent(UNIT *ptUnit)
{
	DWORD hList;

	hList = D2CommonStatsAllocList(0, 6, 50, ptUnit->eType, ptUnit->dwId);
	if (!hList)
		return;
	D2CommonStatsSetListRemoveCallback(hList, SkillsOnDelayEnd);
	D2CommonStatsUnitLinkList(ptUnit, hList);
}

static void __fastcall SkillsOnDelayEnd(UNIT *ptUnit, DWORD dwUnused2)
{
	DWORD hSkill;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
	if (D2CommonStatsGetState(ptUnit, 18))
		return;
	if ((BYTE)D2CommonSkillsGetNodeFlags(hSkill) & 2)
		return;
#line 1408
	switch (D2CommonSkillsGetNodeType(hSkill))
#line 1408
	{
	case 132:
	case 143:
		SkillsBarOnLeapEnd(ptUnit);
		return;
	case 107:
		SkillsPalOnChargeEnd(ptUnit);
		return;
	case 151:
		SkillsBarOnWhirlwindEnd(ptUnit);
		return;
	}
}

void __fastcall SkillsAdjustBonusByPage(UNIT *hUnit, int nDelta, DWORD dwElemType, BYTE bSkillPage)
{
	SKILLHEAD *hSkillInfo;
	DWORD hSkill;
	DWORD hNext;
	DWORD nSkillId;
	SKILLSTXT *ptSkill;
	int nHas;
	DWORD hOwn;

#line 1448
	D2ASSERT(hUnit);
#line 1449
	D2ASSERT(nDelta != 0);
	hSkillInfo = hUnit->field_c8;
#line 1451
	D2ASSERT(hSkillInfo);
	for (hSkill = D2CommonSkillsHeadGetFirst(hSkillInfo); hSkill; hSkill = hNext)
	{
		hNext = D2CommonSkillsNodeGetNext(hSkill);
#line 1456
		nSkillId = D2CommonSkillsGetNodeType(hSkill);
#line 1456
		nHas = (int)D2CommonSkillsCalcNodeLevel(hUnit, hSkill, 1);
		ptSkill = (SKILLSTXT *)D2CommonDataTblsGetSkill(nSkillId);
#line 1459
		D2ASSERT(ptSkill);
		if (nHas > 0 && D2CommonSkillsTestIdFlag(nSkillId) && (!dwElemType || ptSkill->EType == dwElemType) && (bSkillPage == 4 || ptSkill->skillpage == bSkillPage + 1) && D2CommonSkillsGetNodeItemId(hSkill) == -1)
		{
			D2CommonSkillsAdjustBonusByKey(hUnit, nSkillId, nDelta);
			hOwn = D2CommonSkillsFindByKey(hUnit, nSkillId);
			if (hOwn && !D2CommonSkillsCalcNodeLevel(hUnit, hOwn, 1))
				D2CommonSkillsDecrementSkill(hUnit, nSkillId);
		}
	}
	D2CommonSkillsRefreshPassives(hUnit);
}

BOOL __fastcall SkillsTestMissileAimFree(UNIT *ptUnit, int eMissile)
{
	MISSILESTXT *ptStats;
	DWORD hRoom;
	UNIT *ptTarget;
	PATH *hPath;
	int nX;
	int nY;
	int nDir;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(eMissile);
	hRoom = D2CommonUnitGetPathRoom(ptUnit);
#line 1513
	D2ASSERT(ptStats);
	if (!hRoom)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		hPath = ptUnit->ptPath;
		nX = (int)D2CommonPathGetTargetXRaw((DWORD)hPath);
		nY = (int)D2CommonPathGetTargetYRaw((DWORD)hPath);
	}
	if (!nX || !nY)
	{
		nDir = D2CommonUnitGetPathFlagByte(ptUnit) >> 3;
		{
			int anAround[16] = { 0, -1, -2, -1, 0, 1, 2, 1, 2, 1, 0, -1, -2, -1, 0, 1 };

			nX = (int)D2CommonUnitGetX(ptUnit) + anAround[nDir];
			nY = (int)D2CommonUnitGetY(ptUnit) + anAround[8 + nDir];
		}
	}
	if (!nX || !nY)
		return FALSE;
	return !D2CommonCollisnTestArea(hRoom, nX, nY, ptStats->Size, ptStats->Size, 5);
}

int __fastcall SkillsGetWeaponReach(UNIT *ptUnit)
{
	return D2CommonUnitGetWeaponNumber(ptUnit) + 4;
}

void __fastcall SkillsLinkAttackRateList(UNIT *ptUnit, int nValue)
{
	DWORD hList;

	hList = D2CommonStatsAllocList(0, 4, 0, ptUnit->eType, ptUnit->dwId);
	if (hList)
	{
		D2CommonStatsUnitLinkList(ptUnit, hList);
		D2CommonStatsListSetValueB(hList, 68, nValue);
		D2CommonUnitUpdateAnimRate(ptUnit);
	}
}
