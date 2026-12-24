/* The statement logic of the functions that 1.10 changed and SkillsSpawnMissileAtPoint follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Skills\\Skills.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "../UNIT/UnitEvent.h"
#include "D2Macros.h"
#include "SkillFuncs.h"

#define NUM_SKILL_STARTS			70
#define NUM_SKILL_DOS				130
#define NUM_STATE_EVENTS			2
#define MISSILEARRAY_TABLE_LENGTH	7

#define MONCODE_PB	0x20204250

#define SKILLS_CIRCLE_X \
	{ 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, \
	  -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, \
	  -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29 }
#define SKILLS_CIRCLE_Y \
	{ 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, \
	  16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, \
	  -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2 }

static BOOL __fastcall SkillsChartOnAttackStart(UNIT *ptUnit, int nSkill, int nLevel);
static BOOL __fastcall SkillsChartOnThrowStart(UNIT *ptUnit, int nSkill, int nLevel);
static BOOL __fastcall SkillsChartOnUnsummonStart(UNIT *ptUnit, int nSkill, int nLevel);
static BOOL __fastcall SkillsChartOnLeftHandSwingStart(UNIT *ptUnit, int nSkill, int nLevel);
static BOOL __fastcall SkillsChartOnWeaponAttackUse(UNIT *ptUnit, int nSkill, int nLevel);
static BOOL __fastcall SkillsChartOnThrowUse(UNIT *ptUnit, int nSkill, int nLevel);

static const int sganCircleX[64] = SKILLS_CIRCLE_X;
static const int sganCircleY[64] = SKILLS_CIRCLE_Y;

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

static PFNSKILLFUNC sgapfnSkillStart[NUM_SKILL_STARTS] =
{
	NULL,
	SkillsChartOnAttackStart,
	SkillsChartOnThrowStart,
	SkillsChartOnUnsummonStart,
	SkillsChartOnLeftHandSwingStart,
	SkillsAssPsychicHammerStart,
	SkillsAssDragonTalonStart,
	SkillsAssStartWithoutState,
	SkillsAssInfernoStart,
	SkillsAssAttackRateStart,
	SkillsAssFinishStart,
	SkillsAmaStartWithAmmo,
	SkillsAmaJabStart,
	SkillsAmaStrafeStart,
	SkillsAmaFendStart,
	SkillsSorInfernoStart,
	SkillsSorTelekinesisStart,
	SkillsSorHydraStart,
	SkillsNecMissileStart,
	SkillsNecBoneCastStart,
	SkillsNecKeepCorpseStart,
	SkillsNecBurstCorpseStart,
	SkillsNecPlaceStart,
	SkillsNecMetalItemStart,
	SkillsNecReviveStart,
	SkillsPalChargeStart,
	SkillsBarFindPotionStart,
	SkillsBarDoubleSwingStart,
	SkillsBarFindItemStart,
	SkillsBarLeapStart,
	SkillsBarLeapAttackStart,
	SkillsBarWhirlwindStart,
	SkillsMonDigUpStart,
	SkillsMonDigDownStart,
	SkillsMonSprayStart,
	SkillsMonSwarmMoveStart,
	SkillsMonNestStart,
	SkillsMonSubmergeStart,
	SkillsMonEmergeStart,
	SkillsMonResurrectStart,
	SkillsMonLightStart,
	SkillsMonDiabRunStart,
	SkillsMonMosquitoStart,
	SkillsMonMissileStart,
	SkillsMonHellMeteorStart,
	SkillsDruidShapeStart,
	SkillsEMonTauntStart,
	SkillsEMonCatapultStart,
	SkillsEMonAtSelfStart,
	SkillsEMonBurstStart,
	SkillsEMonKeepPlaceStart,
	SkillsEMonKeepBodyStart,
	SkillsEMonFlameStart,
	SkillsAmaMeleeHitsStart,
};
static int sgnSkillStarts = NUM_SKILL_STARTS;

static PFNSKILLFUNC sgapfnSkillDo[NUM_SKILL_DOS] =
{
	NULL,
	SkillsChartOnWeaponAttackUse,
	SkillsChartOnThrowUse,
	SkillsAssPsychicHammerDo,
	SkillsAssDragonTalonDo,
	SkillsAssScatterDo,
	SkillsAssInfernoDo,
	SkillsAssAtAimDo,
	SkillsAssTrapDo,
	SkillsAssFillCircleDo,
	SkillsAssRingDo,
	SkillsAssSpreadDo,
	SkillsAssTargetOverlayDo,
	SkillsAssOverlayDo,
	SkillsAssAtPlaceDo,
	SkillsAssBurstDo,
	SkillsAmaJabDo,
	SkillsAmaMultipleShotDo,
	SkillsAmaGuidedArrowDo,
	SkillsAmaChargedStrikeDo,
	SkillsAmaStrafeDo,
	SkillsAmaFendDo,
	SkillsAmaLightningStrikeDo,
	SkillsSorChargedBoltDo,
	SkillsSorInfernoDo,
	SkillsSorNovaDo,
	SkillsSorFireWallDo,
	SkillsSorChainLightningDo,
	SkillsSorAtFreeAimDo,
	SkillsSorTowardAimDo,
	SkillsNecCurseDo,
	SkillsNecKeptCorpseDo,
	SkillsNecBurstCorpseDo,
	SkillsNecPoisonCorpseDo,
	SkillsPalSacrificeDo,
	SkillsPalBlessedHammerDo,
	SkillsPalFistOfTheHeavensDo,
	SkillsPalChargeDo,
	SkillsBarFindPotionDo,
	SkillsBarDoubleSwingDo,
	SkillsBarFindItemDo,
	SkillsBarGrimWardDo,
	SkillsBarDoubleThrowDo,
	SkillsBarLeapDo,
	SkillsBarLeapAttackDo,
	SkillsBarWhirlwindDo,
	SkillsMonStopSequenceDo,
	SkillsMonDigDownDo,
	SkillsMonSprayDo,
	SkillsMonSwarmMoveDo,
	SkillsMonNestDo,
	SkillsMonGargoyleTrapDo,
	SkillsMonSubmergeDo,
	SkillsMonOnDiscDo,
	SkillsMonFlamePairDo,
	SkillsMonRingsDo,
	SkillsMonLightDo,
	SkillsMonToTargetDo,
	SkillsMonDiabWallDo,
	SkillsMonDiabRunDo,
	SkillsMonRowDo,
	SkillsMonBurstDo,
	SkillsMonMosquitoDo,
	SkillsMonSpreadsDo,
	SkillsMonQueenDeathDo,
	SkillsMonCurseDo,
	SkillsMonRangedDo,
	SkillsDruidFirestormDo,
	SkillsDruidTwisterDo,
	SkillsDruidTornadoDo,
	SkillsEMonCrossMissileDo,
	SkillsEMonThrowDo,
	SkillsEMonSinkDo,
	SkillsEMonAtSelfDo,
	SkillsEMonAtTargetDo,
	SkillsEMonShakeDo,
	SkillsEMonRowDo,
	SkillsEMonFlameDo,
	SkillsEMonKeptPlaceDo,
	SkillsEMonKeptBodyDo,
	SkillsEMonWallDo,
	SkillsEMonCrossAimDo,
	SkillsEMonMissileOnEachDo,
	SkillsAssWeaveDo,
	SkillsSorThunderStormDo,
	SkillsItemBleed,
	SkillsPalSanctuaryDo,
	SkillsSorSparkleDo,
	SkillsEMonFollowMountDo,
	SkillsEMonTrailDo,
	SkillsDruidHurricaneDo,
	SkillsDruidVolcanoDo,
	SkillsDruidArmageddonDo,
	SkillsEMonTargetBleedDo,
	SkillsMonByVariationTenDo,
	SkillsMonByVariationElevenDo,
	SkillsSorChainFromTargetDo,
};
static int sgnSkillDos = NUM_SKILL_DOS;

static PFNUNITEVENT sgapfnStateEvent[NUM_STATE_EVENTS] =
{
	NULL,
	SkillsSorOnHitReturnFire,
};

void __fastcall SkillsCalcAheadPosition(UNIT *ptUnit, int *pnX, int *pnY)
{
	int nDir = UnitGetPathFlagByte(ptUnit) >> 3;
	int anAroundX[8] = { 0, -1, -2, -1, 0, 1, 2, 1 };
	int anAroundY[8] = { 2, 1, 0, -1, -2, -1, 0, 1 };

	*pnX = anAroundX[nDir] + ClientUnitGetX(ptUnit);
	*pnY = anAroundY[nDir] + ClientUnitGetY(ptUnit);
}

BOOL __fastcall SkillsGetAimPosition(UNIT *ptUnit, DWORD *pdwX, DWORD *pdwY)
{
	UNIT *ptTarget;
	PATH *ptPath;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		*pdwX = ClientUnitGetX(ptTarget);
		*pdwY = ClientUnitGetY(ptTarget);
	}
	else
	{
		ptPath = ptUnit->ptPath;
		*pdwX = PathGetTargetX(ptPath);
		*pdwY = PathGetTargetY(ptPath);
	}
	if (!*pdwX || !*pdwY)
		SkillsCalcAheadPosition(ptUnit, (int *)pdwX, (int *)pdwY);
	return TRUE;
}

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

UNIT *__fastcall SkillsSpawnMissileTowardAim(UNIT *ptUnit, int nMissile, int nSkill, int nLevel)
{
	int nX;
	int nY;

	if (SkillsGetAim(ptUnit, &nX, &nY) && nX && nY)
		return SkillsMissileTowards(ptUnit, nMissile, nX, nY, nSkill, nLevel);
	return NULL;
}

UNIT *__fastcall SkillsSpawnMissileAtAim(UNIT *ptUnit, int nMissile, int nSkill, int nLevel)
{
	int nX;
	int nY;

	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return NULL;
	if (!nX || !nY)
		return NULL;
	if (PathDistanceSquared(ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), nX, nY) > 100 * 100)
		return NULL;
	return SkillsMissileAt(ptUnit, nMissile, nX, nY, nSkill, nLevel);
}

BOOL __fastcall SkillsTestWeaponUsable(UNIT *ptUnit)
{
	UNIT *ptWeapon;
	UNIT *ptItem;
	INVENTORY *hInventory;
	BOOL fWeaponOnly;

	if (!ptUnit)
		return FALSE;
	if (ptUnit->eType != UNIT_PLAYER)
		return TRUE;
	ptWeapon = UnitGetActiveWeapon(ptUnit, FALSE);
	fWeaponOnly = TRUE;
	if (!ptWeapon)
		return fWeaponOnly;
	if (ITEMSGetShoots(ptWeapon))
	{
		fWeaponOnly = FALSE;
#line 182
		if (!SkillsGetNodeType(UnitGetSkillThirdCached(ptUnit), D2_THIS_FILE, __LINE__) && StatsGetTotalValue(ptWeapon, 157, 0))
			return TRUE;
	}
	hInventory = ptUnit->ptInventory;
	if (!hInventory)
		return FALSE;
	ptItem = INVENTORYGetLocSlot(hInventory, 4);
	if (ptItem && (!fWeaponOnly || ptItem == ptWeapon) && (ITEMSGetTypeStackable(ptItem) || ITEMSGetTypeThrowable(ptItem) || StatsGetTotalValue(ptItem, 125, 0)))
		return ITEMSValidateQuantity(ptItem);
	ptItem = INVENTORYGetLocSlot(hInventory, 5);
	if (ptItem && (!fWeaponOnly || ptItem == ptWeapon) && (ITEMSGetTypeStackable(ptItem) || ITEMSGetTypeThrowable(ptItem) || StatsGetTotalValue(ptItem, 125, 0)))
		return ITEMSValidateQuantity(ptItem);
	return FALSE;
}

void __stdcall SkillsSetMissilePaceToAim(UNIT *ptMissile, UNIT *ptOwner)
{
	int nX;
	int nY;
	int nDistance;

	if (!SkillsGetAim(ptOwner, &nX, &nY))
		return;
	nDistance = UnitUtilGetDistance(ptOwner, nX, nY);
	if (nDistance < 1)
		nDistance = 1;
	UnitSetMissileAnimRate(ptMissile, 2560 / nDistance);
	MissileSetRangeLeft(ptMissile, nDistance + 2);
	ptMissile->nAnimPos = 512;
}

void __fastcall SkillsSetUnitMissileLight(UNIT *ptUnit, DWORD dwMissile)
{
	MISSILESTXT *ptMissileTxt;
	LIGHT *ptLight;
	LIGHT *ptOld;

	ptMissileTxt = DataTblsGetMissiles(dwMissile);
	if (!ptMissileTxt->Light)
		return;
	ptLight = DLightMapCreateLight(ptUnit, 1, 1, 255, ptMissileTxt->Red, ptMissileTxt->Green, ptMissileTxt->Blue);
	DLightMapSetRadius(ptLight, ptMissileTxt->Light);
	ptOld = (LIGHT *)SkillsExchangeSelected(ptUnit, ptLight);
	if (ptOld)
		DLightMapDestroyLight(ptOld);
}

UNIT *__fastcall SkillsSpawnMissileBeside(int nMissile, UNIT *ptUnit, int nSkill, int nLevel, int nDX, int nDY, int nX, int nY)
{
	CMISSILEARGS tArgs;

	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 33;
	tArgs.hSource = ptUnit;
	tArgs.nX = ClientUnitGetX(ptUnit) + nDX;
	tArgs.nY = ClientUnitGetY(ptUnit) + nDY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	if (nX && nY)
	{
		tArgs.nDX = nX;
		tArgs.nDY = nY;
	}
	else if (!SkillsGetAim(ptUnit, &tArgs.nDX, &tArgs.nDY))
		return NULL;
	if (!tArgs.nDX || !tArgs.nDY)
		return NULL;
	return MissileSpawnFromArgs(&tArgs);
}

BOOL __fastcall SkillsTestFriend(UNIT *ptUnit, UNIT *ptTarget)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	DWORD dwId;

	dwId = UnitGetId(ptTarget);
	if (UnitGetType(ptTarget) == UNIT_MONSTER)
	{
		dwId = RosterPetsGetOwnerId(dwId);
		if (dwId == -1)
			return FALSE;
	}
	return RosterTestSameParty(UnitGetId(ptUnit), dwId);
}

BOOL __fastcall SkillsTestTarget(UNIT *ptUnit, UNIT *ptTarget, DWORD dwFilter)
{
	PTMISSILESTXT ptMissileTxt;
	struct MONSTATS *ptMonStats;
	GAMEROOM *hRoom;
	POINT tFrom;
	POINT tTo;

	switch (UnitGetType(ptTarget))
	{
	case UNIT_PLAYER:
		if (!(dwFilter & SKILLTARGET_PLAYER))
			return FALSE;
		if (dwFilter & SKILLTARGET_DEAD)
		{
			if (ptTarget->dwMode != 17)
				return FALSE;
		}
		else if (ptTarget->dwMode == 17 || ptTarget->dwMode == 0)
			return FALSE;
		break;
	case UNIT_MONSTER:
		if (!(dwFilter & SKILLTARGET_MONSTER))
			return FALSE;
		if (dwFilter & SKILLTARGET_DEAD)
		{
			if (ptTarget->dwMode != 12)
				return FALSE;
		}
		else if (ptTarget->dwMode == 12 || ptTarget->dwMode == 0)
			return FALSE;
		if ((dwFilter & SKILLTARGET_UNDEAD) && !MonsterRegionUnitIsUndead(ptTarget))
			return FALSE;
		if ((dwFilter & SKILLTARGET_NOBOSS) && MonsterRegionUnitIsBoss(0, ptTarget))
			return FALSE;
		if ((dwFilter & SKILLTARGET_NOPRIME) && MonsterUnitTestBoss(ptTarget))
			return FALSE;
		break;
	case UNIT_OBJECT:
		if (!(dwFilter & SKILLTARGET_OBJECT))
			return FALSE;
		break;
	case UNIT_MISSILE:
		if (!(dwFilter & SKILLTARGET_MISSILE))
			return FALSE;
		ptMissileTxt = DataTblsGetMissiles(ptTarget->dwClassId);
		if (!ptMissileTxt || SKILLS_TESTFLAG(ptMissileTxt, MISSILESTXT_FLAG_Explosion))
			return FALSE;
		break;
	case UNIT_ITEM:
		if (!(dwFilter & SKILLTARGET_ITEM))
			return FALSE;
		break;
	default:
		return FALSE;
	}
	if ((dwFilter & SKILLTARGET_ATTACKABLE) && !UnitReadFlag0(ptTarget, 4))
		return FALSE;
	if ((dwFilter & SKILLTARGET_UNITFLAG8) && !UnitReadFlag0(ptTarget, 8))
		return FALSE;
	if ((dwFilter & SKILLTARGET_NOTOWN) && DungeonRoomIsTown(UnitGetPathRoom(ptTarget)))
		return FALSE;
	if (dwFilter & SKILLTARGET_ALLY)
	{
		if (!SkillsTestFriend(ptUnit, ptTarget))
			return FALSE;
		if (ptTarget->eType == UNIT_MONSTER)
		{
			ptMonStats = DataTblsGetMonStats(ptTarget->dwClassId);
			if (!ptMonStats || SKILLS_TESTFLAG(ptMonStats, MONSTATS_FLAG_npc))
				return FALSE;
		}
	}
	if ((dwFilter & SKILLTARGET_ENEMY) && !UnitTestSelectEnemy(ptUnit, ptTarget))
		return FALSE;
	if ((dwFilter & SKILLTARGET_INREACH) && !UnitTestPositionClear(ptUnit, ptTarget, 0))
		return FALSE;
	if ((dwFilter & SKILLTARGET_NOTHIT) && StatsGetState(ptTarget, 86))
		return FALSE;
	if (dwFilter & SKILLTARGET_INSIGHT)
	{
		hRoom = UnitGetPathRoom(ptUnit);
		if (!hRoom)
			return FALSE;
		if (!UnitGetPathRoom(ptTarget))
			return FALSE;
		tFrom.x = ClientUnitGetX(ptUnit);
		tFrom.y = ClientUnitGetY(ptUnit);
		tTo.x = ClientUnitGetX(ptTarget);
		tTo.y = ClientUnitGetY(ptTarget);
		if (CollisnTestLine(hRoom, &tFrom, &tTo, 4))
			return FALSE;
	}
	return TRUE;
}

static __inline BOOL SkillsRoomIsNear(GAMEROOM *ptRoom, int nX, int nY, int nRadius)
{
	struct GAMERECT atRects[2];

	DungeonRoomCopyRects(ptRoom, atRects);
	if (nX + nRadius >= atRects[0].nX)
		return nY + nRadius >= atRects[0].nY || nY - nRadius <= atRects[0].nY + atRects[0].nHeight;
	if (nX - nRadius <= atRects[0].nX + atRects[0].nWidth)
		return nY + nRadius >= atRects[0].nY || nY - nRadius <= atRects[0].nY + atRects[0].nHeight;
	return FALSE;
}

void __fastcall SkillsForEachUnitNear(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwFilter, PFNSKILLUNIT pfnUnit, void *pData, BOOL fNoAura)
{
	SKILLUNITSEARCH tSearch;
	GAMEROOM *ptRoom;
	GAMEROOM **pptRooms;
	int nRooms;
	int nSquare;
	DWORD i;
	UNIT *ptTarget;
	UNIT *ptNext;
	struct MONSTATS *ptMonStats;

	if (!ptUnit || !pfnUnit || !nRadius)
		return;
	ptRoom = UnitGetPathRoom(ptUnit);
	if (!ptRoom)
		return;
	if (!nX || !nY)
	{
		nX = ClientUnitGetX(ptUnit);
		nY = ClientUnitGetY(ptUnit);
	}
	if (!dwFilter)
		dwFilter = SKILLTARGET_DEFAULT;
	nSquare = nRadius * nRadius;
	tSearch.hUnit = ptUnit;
	tSearch.pData = pData;
	tSearch.nHits = 0;
	DungeonRoomGetNear(ptRoom, &pptRooms, &nRooms);
	for (i = 0; i < (DWORD)nRooms; i++)
	{
		if ((dwFilter & SKILLTARGET_NOTOWNROOM) && DungeonRoomIsTown(pptRooms[i]))
			continue;
		if (!SkillsRoomIsNear(pptRooms[i], nX, nY, nRadius))
			continue;
		for (ptTarget = pptRooms[i]->ptUnitFirst; ptTarget; ptTarget = ptNext)
		{
			ptNext = ptTarget->ptRoomNext;
			if (ptTarget == ptUnit)
				continue;
			if (nSquare < PathDistanceSquared(nX, nY, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget)))
				continue;
			if (!SkillsTestTarget(ptUnit, ptTarget, dwFilter))
				continue;
			if (fNoAura && ptTarget->eType == UNIT_MONSTER)
			{
				ptMonStats = DataTblsGetMonStats(ptTarget->dwClassId);
				if (MonStatsTestFlag(ptMonStats, 27))
					continue;
			}
			if (pfnUnit(&tSearch, ptTarget))
				tSearch.nHits++;
		}
	}
}

static BOOL __fastcall SkillsCountUnitsProc(SKILLUNITSEARCH *ptSearch, UNIT *ptUnit)
{
	(*(int *)ptSearch->pData)++;
	return TRUE;
}

int __fastcall SkillsCountUnitsNear(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwFilter)
{
	int nCount;

	nCount = 0;
	SkillsForEachUnitNear(ptUnit, nX, nY, nRadius, dwFilter | 0xa783, SkillsCountUnitsProc, &nCount, FALSE);
	return nCount;
}

struct SKILLNEXTUNIT
{
	UNIT	*ptNext;
	DWORD	dwNextId;
	UNIT	*ptLeast;
	DWORD	dwLeastId;
	DWORD	dwUnitId;
	int		nFound;
};

static BOOL __fastcall SkillsFindNextUnitProc(SKILLUNITSEARCH *ptSearch, UNIT *ptUnit)
{
	SKILLNEXTUNIT *ptFind;
	DWORD dwId;

	ptFind = (SKILLNEXTUNIT *)ptSearch->pData;
	dwId = UnitGetId(ptUnit);
	if (dwId > ptFind->dwUnitId && dwId < ptFind->dwNextId)
	{
		ptFind->dwNextId = dwId;
		ptFind->ptNext = ptUnit;
		ptFind->nFound++;
		return TRUE;
	}
	if (dwId <= ptFind->dwLeastId)
	{
		ptFind->dwLeastId = dwId;
		ptFind->ptLeast = ptUnit;
	}
	ptFind->nFound++;
	return TRUE;
}

UNIT *__fastcall SkillsFindNextUnitNear(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwFilter, DWORD dwUnitId, int *pnFound)
{
	SKILLNEXTUNIT tFind;

	tFind.ptNext = NULL;
	tFind.dwLeastId = dwUnitId;
	tFind.dwUnitId = dwUnitId;
	tFind.dwNextId = -1;
	tFind.ptLeast = NULL;
	tFind.nFound = 0;
	if (!dwFilter)
		dwFilter = SKILLTARGET_DEFAULT;
	SkillsForEachUnitNear(ptUnit, nX, nY, nRadius, dwFilter | 0xa280, SkillsFindNextUnitProc, &tFind, FALSE);
	if (!tFind.ptNext)
		tFind.ptNext = tFind.ptLeast;
	if (pnFound)
		*pnFound = tFind.nFound;
	return tFind.ptNext;
}

static BOOL __fastcall SkillsChartOnAttackStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptWeapon;

	if (COMPOSITIsRangedAttack(ptUnit))
	{
		if (!SkillsTestWeaponUsable(ptUnit))
			return FALSE;
	}
	else
	{
		ptWeapon = UnitGetActiveWeapon(ptUnit, FALSE);
		if (ptWeapon && ITEMSIsA(ptWeapon, 38))
			return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall SkillsChartOnThrowStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	if (!SkillsTestWeaponUsable(ptUnit))
		return FALSE;
	return UnitGetActiveWeapon(ptUnit, FALSE) != 0;
}

static BOOL __fastcall SkillsChartOnUnsummonStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptTarget;
	DWORD dwOwnerId;
	PTPETTYPETXT ptPetType;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (UnitGetType(ptTarget) != UNIT_MONSTER)
		return FALSE;
	dwOwnerId = RosterPetsGetOwnerId(ptTarget->dwId);
	if (dwOwnerId != UnitGetId(ptUnit))
		return FALSE;
	ptPetType = DataTblsGetPetType(RosterPetsGetKind(ptTarget->dwId));
	if (!ptPetType)
		return FALSE;
	if (SKILLS_TESTFLAG(ptPetType, PETTYPETXT_FLAG_unsummon) != 0)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall SkillsChartOnLeftHandSwingStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	return TRUE;
}

static BOOL __fastcall SkillsChartOnWeaponAttackUse(UNIT *ptUnit, int nSkill, int nLevel)
{
	int nMissile;

	SkillsMarkDone(ptUnit);
	if (COMPOSITIsRangedAttack(ptUnit))
	{
		nMissile = SkillsGetRangedAttackCost(ptUnit, &nLevel);
		if (nMissile != -1)
			SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
	}
	else
		FriendlyNothingFourth((DWORD)ptUnit, (DWORD)UnitFindPathTarget(ptUnit));
	return TRUE;
}

static BOOL __fastcall SkillsChartOnThrowUse(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptWeapon;
	int nMissile;
	int nX;
	int nY;

	SkillsMarkDone(ptUnit);
	ptWeapon = UnitGetActiveWeapon(ptUnit, FALSE);
	if (!ptWeapon)
		return FALSE;
	nMissile = ITEMSGetTypeMissileType(ptWeapon);
	if (ITEMSGetType(ptWeapon) == 38)
	{
		SkillsGetAim(ptUnit, &nX, &nY);
		SkillsMissileArc(ptUnit, nMissile, 0, 0, nX, nY, nSkill, 1, 0);
	}
	else
		SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, 1);
	return TRUE;
}

static BOOL __fastcall SkillsOnSkillStart(UNIT *ptUnit, int nSkill, int nItemId, int nLevel);

BOOL __fastcall SkillsStartSkill(UNIT *ptUnit, int nSkill, int nLevel, int nItemId)
{
	return SkillsOnSkillStart(ptUnit, nSkill, nItemId, nLevel);
}

static __inline BOOL SkillsTestDeadTarget(UNIT *ptUnit, int nSkill)
{
	UNIT *ptTarget;
	PTSKILLSTXT ptSkill;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return TRUE;
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_SearchEnemyXY) && ptTarget->eType == UNIT_MONSTER && ptTarget->dwMode == 12)
	{
		if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_TargetCorpse))
			return TRUE;
		return FALSE;
	}
	return TRUE;
}

static __inline int SkillsPickPlayerAttackMode(UNIT *ptUnit)
{
	UNIT *ptTarget;
	int nMode;
	BOOL fDraw;
	PTMONSTATS2TXT ptMonStats2;
	UNIT *hWeapon;
	int nLocation;
	DWORD dwPrimary;

	nMode = 7;
	ptTarget = UnitFindPathTarget(ptUnit);
	fDraw = TRUE;
	if (UnitGetType(ptTarget) == UNIT_MONSTER)
	{
		ptMonStats2 = MonStats2GetRec(ptTarget->dwClassId);
		if (ptMonStats2->Height == 2)
		{
			nMode = 8;
			fDraw = FALSE;
		}
		if (ptMonStats2->Height == 1)
			fDraw = FALSE;
	}
	if (COMPOSITIsRangedAttack(ptUnit))
	{
		nMode = 7;
		fDraw = FALSE;
	}
	if (!INVENTORYGetWeapon(ptUnit->ptInventory, &hWeapon, &nLocation, &dwPrimary))
		nMode = 7;
	else if (fDraw && ClientSeedRand(&ptUnit->tSeed, 64) < 32)
		nMode = 8;
	return nMode;
}

static __inline void SkillsPlayStartSound(UNIT *ptUnit, PTSKILLSTXT ptSkill, short nSound)
{
	if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_stsounddelay))
		SoundInstCreateOrReuse(nSound, ptUnit, UnitSndGetHitDelay(ptUnit, 3), 0, 0);
	else
		SoundInstCreateOrReuse(nSound, ptUnit, 0, 0, 0);
}

static __inline void SkillsStopMode(UNIT *ptUnit)
{
	if (ptUnit)
	{
		if (UnitGetType(ptUnit) == UNIT_PLAYER)
			UnitModeChange(ptUnit, 1);
		else if (UnitGetType(ptUnit) == UNIT_MONSTER)
			UnitModeChange(ptUnit, 1);
	}
}

static BOOL __fastcall SkillsOnSkillStart(UNIT *ptUnit, int nSkill, int nItemId, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	DWORD dwMask;
	SKILL *hSkill;
	int nMax;
	int nMode;
	BOOL fDone;
	int nSound;
	short nCastSound;
	int nOverlay;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (ptSkill->LineOfSight)
	{
		int nX;
		int nY;

		if (SkillsGetAim(ptUnit, &nX, &nY))
		{
		switch (ptSkill->LineOfSight)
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
			return FALSE;
		}
		if (!SkillsAddFieldB(nX, nY, ptUnit, dwMask))
			return FALSE;
		}
	}
	if (!SkillsTestDeadTarget(ptUnit, nSkill))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
#line 1284
	if (!hSkill || (int)SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) != nSkill)
	{
		hSkill = SkillsFindByKey(ptUnit, nSkill, nItemId);
		if (!hSkill)
		{
			SkillsAddSkill(ptUnit, nSkill);
			hSkill = SkillsFindByKey(ptUnit, nSkill, nItemId);
			if (hSkill && ptUnit == UnitGetPlayer() && nItemId == -1)
				SkillsSetNodeFlags(hSkill, 8);
			nMax = SkillGetMaxLevel(nSkill);
			if (nLevel > nMax)
			{
#line 1299
				SkillsSetSkillLevel(ptUnit, nSkill, nMax, 0, D2_THIS_FILE, __LINE__);
				SkillsSetSkillBonus(ptUnit, nSkill, nLevel - nMax);
			}
			else
#line 1304
				SkillsSetSkillLevel(ptUnit, nSkill, nLevel, 0, D2_THIS_FILE, __LINE__);
			if (!hSkill)
				return FALSE;
		}
		UnitSetSkillThirdCached(ptUnit, hSkill);
	}
	if (nItemId != -1)
	{
		int nChargedItem;
		DWORD dwChargedSkill;
		int nCharges;

		if (SkillsGetNodeItemData(hSkill, &nChargedItem, &dwChargedSkill, (DWORD *)&nLevel, &nCharges))
		{
			if (!nCharges)
				return FALSE;
		}
		else
			return FALSE;
	}
	if (ptUnit != UnitGetPlayer())
	{
		nMax = SkillGetMaxLevel(nSkill);
		if (nLevel > nMax)
		{
#line 1338
			SkillsSetSkillLevel(ptUnit, nSkill, nMax, 0, D2_THIS_FILE, __LINE__);
			SkillsSetSkillBonus(ptUnit, nSkill, nLevel - nMax);
		}
		else
#line 1343
			SkillsSetSkillLevel(ptUnit, nSkill, nLevel, 0, D2_THIS_FILE, __LINE__);
	}
	else
		nLevel = SkillsCalcNodeLevel(ptUnit, hSkill, 1);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && !SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_TargetAlly) && UnitTestSelectAlly(ptUnit, ptTarget))
		return FALSE;
	if (!SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_InTown) && DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
	{
		UNITMODEARGS tArgs;

		UnitSetSkillThirdCached(ptUnit, 0);
		memset(&tArgs, 0, sizeof(UNITMODEARGS));
		UnitModeDispatchByType(7, ptUnit, &tArgs, 0);
		if (ptUnit == UnitGetPlayer())
			UnitSndPlayPlayerEvent(ptUnit, 24);
		return FALSE;
	}
	if (ptUnit && (BYTE)UnitGetType(ptUnit) == UNIT_PLAYER && nSkill == 0)
		nMode = SkillsPickPlayerAttackMode(ptUnit);
	else
		nMode = SkillsGetNodeModeIfAny(ptUnit, hSkill);
	if (nMode)
		UnitModeChange(ptUnit, nMode);
	else if (!StatsGetState(ptUnit, 12) || !SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_repeat))
		SkillsStopMode(ptUnit);
	fDone = TRUE;
	if ((short)ptSkill->cltstfunc >= 0 && (short)ptSkill->cltstfunc < sgnSkillStarts && sgapfnSkillStart[(short)ptSkill->cltstfunc])
	{
		fDone = sgapfnSkillStart[(short)ptSkill->cltstfunc](ptUnit, nSkill, nLevel);
		if (!fDone)
		{
			UnitSetSkillThirdCached(ptUnit, 0);
			SkillsStopMode(ptUnit);
		}
	}
	if (fDone || !SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_stsuccessonly))
	{
		nCastSound = ptSkill->stsound;
		if (nItemId != -1 && ptSkill->ItemCastSound > 0)
			nCastSound = ptSkill->ItemCastSound;
		if (nCastSound > 0)
			SkillsPlayStartSound(ptUnit, ptSkill, nCastSound);
		if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_weaponsnd))
		{
			nSound = UnitSndGetHitClassSound(ptUnit, UnitGetStateByte(ptUnit));
			if (nSound)
				SoundInstCreateOrReuse(nSound, ptUnit, UnitSndGetHitDelay(ptUnit, 0), 0, 0);
		}
		nCastSound = ptSkill->stsoundclass;
		if ((nItemId == -1 || ptSkill->ItemCastSound <= 0) && nCastSound > 0 && UnitGetType(ptUnit) == UNIT_PLAYER && UnitGetClass(ptUnit) == (BYTE)ptSkill->charclass)
			SkillsPlayStartSound(ptUnit, ptSkill, nCastSound);
		nOverlay = ptSkill->castoverlay;
		if (nItemId != -1 && ptSkill->ItemCastOverlay > 0)
			nOverlay = ptSkill->ItemCastOverlay;
		if (nOverlay > 0 && nOverlay < sgptDataTables->nNumOverlays && !GfxUnitHasOverlay(ptUnit, nOverlay))
			GfxUnitAddOverlay(ptUnit, nOverlay, 2, 0, 0, 0, 0, 0);
	}
	if (fDone && ptSkill->cltmissile > 0)
		SkillsSetUnitMissileLight(ptUnit, ptSkill->cltmissile);
	return fDone;
}

static __inline void SkillsShowTargetEffects(UNIT *ptUnit, PTSKILLSTXT ptSkill)
{
	UNIT *ptTarget;

	if (ptSkill->dosound > 0)
		SoundInstCreateOrReuse(ptSkill->dosound, ptUnit, 0, 0, 0);
	if (ptSkill->tgtsound > 0)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
			SoundInstCreateOrReuse(ptSkill->tgtsound, ptTarget, 0, 0, 0);
	}
	if (ptSkill->tgtoverlay > 0)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
			GfxUnitAddOverlay(ptTarget, ptSkill->tgtoverlay, 2, 0, 0, 0, 0, 0);
	}
}

BOOL __fastcall SkillsDoSkill(UNIT *ptUnit, int nSkill, int nLevel, BOOL fItem)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	LIGHT *ptLight;
	BOOL fDone;
	int nDX;
	int nDY;
	int nX;
	int nY;
	int nFunc;
	int nDelay;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (ptSkill->cltdofunc < 0 || ptSkill->cltdofunc >= sgnSkillDos)
		return FALSE;
	fDone = FALSE;
	if (ptSkill->cltmissile > 0)
	{
		nDX = 0;
		nDY = 0;
		nX = 0;
		nY = 0;
		if (fItem)
		{
			SkillsGetAim(ptUnit, &nDX, &nDY);
			if (nDX && nDY)
			{
				nX = nDX;
				nY = nDY;
				nDX -= ClientUnitGetX(ptUnit);
				nDY -= ClientUnitGetY(ptUnit);
				nX += nDX;
				nY += nDY;
			}
		}
		if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_lob))
		{
			if (SkillsMissileArc(ptUnit, ptSkill->cltmissile, nDX, nDY, nX, nY, nSkill, nLevel, 0))
				fDone = TRUE;
		}
		else if (SkillsSpawnMissileBeside(ptSkill->cltmissile, ptUnit, nSkill, nLevel, nDX, nDY, nX, nY))
			fDone = TRUE;
		SkillsMarkDone(ptUnit);
	}
	nFunc = ptSkill->cltdofunc;
	if (fItem && (short)ptSkill->ItemCltEffect > 1)
		nFunc = (short)ptSkill->ItemCltEffect;
	if (nFunc >= 0 && nFunc < sgnSkillDos && sgapfnSkillDo[nFunc])
	{
		if (sgapfnSkillDo[nFunc](ptUnit, nSkill, nLevel))
			fDone = TRUE;
	}
	else
	{
		SkillsMarkDone(ptUnit);
		fDone = TRUE;
	}
	ptLight = (LIGHT *)SkillsExchangeSelected(ptUnit, 0);
	if (ptLight)
		DLightMapDestroyLight(ptLight);
	if (!fDone)
		return FALSE;
	if (ptSkill->dosound > 0)
		SoundInstCreateOrReuse(ptSkill->dosound, ptUnit, 0, 0, 0);
	if (ptSkill->tgtsound > 0)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
			SoundInstCreateOrReuse(ptSkill->tgtsound, ptTarget, 0, 0, 0);
	}
	if (ptSkill->tgtoverlay > 0)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
			GfxUnitAddOverlay(ptTarget, ptSkill->tgtoverlay, 2, 0, 0, 0, 0, 0);
	}
	nDelay = SkillsCalcSkillsFormula(ptUnit, ptSkill->Delay, nSkill, nLevel);
	if (nDelay > 0 && UnitGetPlayer() == ptUnit)
	{
		if (nDelay > 12)
			nDelay = 12;
		if (ptSkill->anim != 18 || !(ptUnit->nSeqPos & 0xffffff00))
			GameSetSkillDelayEnd(GameGetFrame() + nDelay);
	}
	return TRUE;
}

BOOL __fastcall SkillsOnSelectedSkillUse(UNIT *ptUnit)
{
	SKILL *hSkill;
	int nSkill;
	int nLevel;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
#line 1687
	nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	nLevel = SkillsCalcNodeLevel(ptUnit, hSkill, 1);
	return SkillsDoSkill(ptUnit, nSkill, nLevel, FALSE);
}

void __fastcall SkillsDoProgress(UNIT *ptUnit, UNIT *ptTarget, int nSkill, int nLevel, int nX, int nY, BYTE bArg)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptOldTarget;
	UNIT *ptEffect;
	DWORD dwOldSeed;
	int nOldX;
	int nOldY;
	BOOL fAim;

	if (!ptUnit)
		return;
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return;
	dwOldSeed = ptUnit->dwInitSeed;
	fAim = SkillsGetAim(ptUnit, &nOldX, &nOldY);
	ptOldTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		UnitSetTarget(ptUnit, ptTarget);
		ptUnit->dwInitSeed = bArg;
	}
	else if (nX && nY)
	{
		PathSetTargetCoord(ptUnit->ptPath, nX, nY);
		ptUnit->dwInitSeed = bArg;
	}
	if (nX && !nY)
		ptUnit->dwInitSeed = nX;
	if (ptSkill->cltprgfunc[0] >= 0 && ptSkill->cltprgfunc[0] < sgnSkillDos && sgapfnSkillDo[ptSkill->cltprgfunc[0]])
	{
		if (sgapfnSkillDo[ptSkill->cltprgfunc[0]](ptUnit, nSkill, nLevel))
		{
			if (ptSkill->dosound > 0)
				SoundInstCreateOrReuse(ptSkill->dosound, ptUnit, 0, 0, 0);
			if (ptSkill->tgtsound > 0)
			{
				ptEffect = UnitFindPathTarget(ptUnit);
				if (ptEffect)
					SoundInstCreateOrReuse(ptSkill->tgtsound, ptEffect, 0, 0, 0);
			}
			if (ptSkill->tgtoverlay > 0)
			{
				ptEffect = UnitFindPathTarget(ptUnit);
				if (ptEffect)
					GfxUnitAddOverlay(ptEffect, ptSkill->tgtoverlay, 2, 0, 0, 0, 0, 0);
			}
		}
	}
	UnitSetTarget(ptUnit, ptOldTarget);
	if (fAim && !ptOldTarget)
		PathSetTargetCoord(ptUnit->ptPath, nOldX, nOldY);
	ptUnit->dwInitSeed = dwOldSeed;
}

void __fastcall SkillsDoCharges(UNIT *ptUnit, UNIT *ptTarget, int nSkill, int nLevel, int nX, int nY, int nCharges)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptOldTarget;
	STATLIST *hList;
	DWORD dwOldSeed;
	int nOldX;
	int nOldY;
	int nAimX;
	int nAimY;
	BOOL fAim;
	int i;

	if (!ptUnit)
		return;
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates || ptSkill->aurastat[0] < 0 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
		return;
	hList = StatsFindListByState(ptUnit, ptSkill->aurastate);
	if (!hList)
	{
		hList = StatsAllocList(0, 0, 0, UnitGetType(ptUnit), UnitGetId(ptUnit));
		if (!hList)
			return;
		StatsSetListState(hList, ptSkill->aurastate);
		StatsUnitLinkList(ptUnit, hList, TRUE);
		StatsListSetValueB(hList, ptSkill->aurastat[0], nCharges, 0);
	}
	fAim = SkillsGetAim(ptUnit, &nOldX, &nOldY);
	ptOldTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
		UnitSetTarget(ptUnit, ptTarget);
	else if (nX && nY)
		PathSetTargetCoord(ptUnit->ptPath, nX, nY);
	dwOldSeed = ptUnit->dwInitSeed;
	if (nX && !nY)
		ptUnit->dwInitSeed = nX;
	nCharges--;
	if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_prgstack))
	{
		for (i = 0; i < nCharges; i++)
		{
			if (sgapfnSkillDo[ptSkill->cltprgfunc[i]])
			{
				StatsListSetValueB(hList, ptSkill->aurastat[0], i + 1, 0);
				sgapfnSkillDo[ptSkill->cltprgfunc[i]](ptUnit, nSkill, nLevel);
			}
		}
		StatsListSetValueB(hList, ptSkill->aurastat[0], nCharges + 1, 0);
	}
	if (ptSkill->cltprgfunc[nCharges] >= 0 && ptSkill->cltprgfunc[nCharges] < sgnSkillDos)
	{
		if (ptSkill->cltmissile > 0)
		{
			if (SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_lob))
			{
				SkillsGetAim(ptUnit, &nAimX, &nAimY);
				SkillsMissileArc(ptUnit, ptSkill->cltmissile, 0, 0, nAimX, nAimY, nSkill, nLevel, 0);
			}
			else
				SkillsSpawnMissileTowardAim(ptUnit, ptSkill->cltmissile, nSkill, nLevel);
			ptUnit->dwFlags0 |= 64;
		}
		if (sgapfnSkillDo[ptSkill->cltprgfunc[nCharges]])
		{
			if (sgapfnSkillDo[ptSkill->cltprgfunc[nCharges]](ptUnit, nSkill, nLevel))
				SkillsShowTargetEffects(ptUnit, ptSkill);
		}
		else
			ptUnit->dwFlags0 |= 64;
	}
	UnitSetTarget(ptUnit, ptOldTarget);
	if (fAim)
		PathSetTargetCoord(ptUnit->ptPath, nOldX, nOldY);
	if (nX && !nY)
		ptUnit->dwInitSeed = dwOldSeed;
}

static void __fastcall SkillsSetAttackOrLeftHandSwing(UNIT *ptUnit, UNITMODEARGS *ptArgs);

BOOL __fastcall SkillsOnModeStartAtUnit(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	UNIT *ptTarget;

	if (UnitIsBarbarian(ptUnit) && (UnitGetType(ptUnit) != UNIT_MONSTER))
		SkillsSetAttackOrLeftHandSwing(ptUnit, ptArgs);
	ptTarget = UnitGetFromId(ptArgs->field_0c, ptArgs->field_08);
	if (ptTarget)
	{
		UnitSetTarget(ptUnit, ptTarget);
		UnitTurnToFollowed(ptUnit, 0);
		return SkillsOnSkillStart(ptUnit, ptArgs->field_00, ptArgs->field_04, ptArgs->field_10);
	}
	UnitModeDispatchByType(7, ptUnit, NULL, 0);
#line 1986
	LoggingWrite(1, 2, 4, 64, D2_THIS_FILE, __LINE__, "StartsStartSkillID - Invalid Target");
	return FALSE;
}

static void __fastcall SkillsSetAttackOrLeftHandSwing(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	INVENTORY *hInventory;
	UNIT *ptLeft;
	UNIT *ptRight;
	SKILL *hSkill;

	if (ptArgs->field_00)
		return;
	hInventory = ptUnit->ptInventory;
	ptLeft = INVENTORYGetLocSlot(hInventory, 4);
	if (ptLeft && (!ITEMSTestEffectsActive(ptLeft) || ITEMSGetType(ptLeft) == 38))
		ptLeft = NULL;
	ptRight = INVENTORYGetLocSlot(hInventory, 5);
	if (ptRight && (!ITEMSTestEffectsActive(ptRight) || ITEMSGetType(ptRight) == 38))
		ptRight = NULL;
	if (!ITEMSIsA(ptLeft, 45) || !ITEMSIsA(ptRight, 45))
		return;
	hSkill = SkillsFindByKey(ptUnit, 0, -1);
	if (!SkillsGetNodeScratchF(hSkill))
	{
		ptArgs->field_00 = 5;
		SkillsSetNodeScratchF(hSkill, 5);
		hSkill = SkillsFindByKey(ptUnit, 5, -1);
	}
	else
		SkillsSetNodeScratchF(hSkill, 0);
	UnitSetSkillThirdCached(ptUnit, hSkill);
}

BOOL __fastcall SkillsStartAtPlace(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	DWORD dwX;
	DWORD dwY;
	struct MONSTATS *ptMonStats;
	BYTE bFacing;
	DWORD eType;

	dwX = ptArgs->field_08;
	dwY = ptArgs->field_0c;
	if (UnitIsBarbarian(ptUnit))
		SkillsSetAttackOrLeftHandSwing(ptUnit, ptArgs);
	PathSetTargetCoord(ptUnit->ptPath, dwX, dwY);
	UnitPathSetExtra(ptUnit, dwX, dwY);
	ptMonStats = NULL;
	eType = ptUnit->eType;
	if (eType == UNIT_MONSTER)
		ptMonStats = DataTblsGetMonStats(ptUnit->dwClassId);
	else if (eType == UNIT_PLAYER)
		ptMonStats = NULL;
	if (ptMonStats && ptMonStats->Code == MONCODE_PB)
	{
		bFacing = (PathGetTargetFacing(ptUnit->ptPath) + 56) % 64;
		PathSetFacingSmoothed(ptUnit->ptPath, bFacing);
	}
	UnitSetTarget(ptUnit, 0);
	return SkillsOnSkillStart(ptUnit, ptArgs->field_00, ptArgs->field_04, ptArgs->field_10);
}

static void __fastcall SkillsSpawnMissileCircle(CMISSILEARGS *ptCreate, CMISSILEARGS *ptCreate2);

void __fastcall SkillsSpawnMissileCircleAtUnit(UNIT *ptUnit, UNIT *ptCenter, int nMissile, int nMissile2, int nSkill, int nLevel, int nVelocity)
{
	CMISSILEARGS tCreate;
	CMISSILEARGS tCreate2;

	memset(&tCreate, 0, sizeof(CMISSILEARGS));
	tCreate.dwFlags = 3;
	tCreate.nX = ClientUnitGetX(ptCenter);
	tCreate.nY = ClientUnitGetY(ptCenter);
	tCreate.hSource = ptUnit;
	tCreate.dwMissile = nMissile;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	if (nVelocity)
	{
		tCreate.dwFlags |= 4;
		tCreate.nVelocity = nVelocity;
	}
	if (nMissile2 == -1)
	{
		SkillsSpawnMissileCircle(&tCreate, NULL);
		return;
	}
	tCreate2 = tCreate;
	tCreate2.dwMissile = nMissile2;
	SkillsSpawnMissileCircle(&tCreate, &tCreate2);
}

static void __fastcall SkillsSpawnMissileCircle(CMISSILEARGS *ptCreate, CMISSILEARGS *ptCreate2)
{
	int i;

	if (ptCreate2)
	{
		for (i = 0; i < 64; i++)
		{
			if (ClientSeedRand(&ptCreate->hSource->tSeed, 6))
			{
				ptCreate->nDX = sganCircleX[i];
				ptCreate->nDY = sganCircleY[i];
				MissileSpawnFromArgs(ptCreate);
			}
			else
			{
				ptCreate2->nDX = sganCircleX[i];
				ptCreate2->nDY = sganCircleY[i];
				MissileSpawnFromArgs(ptCreate2);
			}
		}
		return;
	}
	for (i = 0; i < 64; i++)
	{
		ptCreate->nDX = sganCircleX[i];
		ptCreate->nDY = sganCircleY[i];
		if (ptCreate->dwMissile == 176)
			ptCreate->dwFlags ^= 16384;
		MissileSpawnFromArgs(ptCreate);
	}
}

void __fastcall SkillsSpawnMissileRings(int nMissiles, CMISSILEARGS *ptCreate)
{
	int nRing;
	int nSign;

#line 2120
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
	short nState;
	PTSTATESTXT ptState;
	STATLIST *hList;
	int nSkill;
	int nLevel;

	if (!StatsUnitTestHasAction(ptUnit))
		return;
	for (i = 0; i < sgptDataTables->tStatesActive.nCount; i++)
	{
		nState = sgptDataTables->tStatesActive.pwStates[i];
		if (!StatsGetState(ptUnit, nState))
			continue;
		ptState = DataTblsGetStates(nState);
		if (!ptState)
			continue;
		if (ptState->cltactivefunc >= 0 && ptState->cltactivefunc < sgnSkillDos && sgapfnSkillDo[ptState->cltactivefunc])
		{
			nSkill = 0;
			nLevel = 1;
			hList = StatsFindListByState(ptUnit, nState);
			if (hList)
			{
				nSkill = StatsListGetValueA(hList, 350, 0);
				nLevel = StatsListGetValueA(hList, 351, 0);
			}
			sgapfnSkillDo[ptState->cltactivefunc](ptUnit, nSkill, nLevel);
		}
	}
}

/* STAND-IN: dead function: without a caller in 1.14d; between the lines 2120 and 2364 1.14d has one line more than 1.10, this function has about 20 */
void __fastcall SkillsSpawnMissileAtPoint(UNIT *ptUnit, int nMissile, int nSkill, int nLevel, int nX, int nY)
{
	CMISSILEARGS tArgs;

	if (!nX || !nY)
	{
		if (!SkillsGetAim(ptUnit, &nX, &nY))
			return;
	}
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptUnit;
	tArgs.dwMissile = nMissile;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.nX = nX;
	tArgs.nY = nY;
	MissileSpawnFromArgs(&tArgs);
}

static void __fastcall SkillsSetMissileFacing(UNIT *ptMissile, DWORD dwFacing);

void __fastcall SkillsSpawnMissileSpread(UNIT *ptUnit, CMISSILEARGS *ptCreate, int nSpread, int nCount)
{
	int nTurn;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	nTurn = ClientSeedRand(&ptUnit->tSeed, 4);
	nX = ptCreate->nX;
	nY = ptCreate->nY;
	for (i = 0; i < nCount; i++)
	{
		switch (nTurn)
		{
		case 0:
			nDX = -16;
			nDY = -16;
			break;
		case 1:
			nDX = -16;
			nDY = 16;
			break;
		case 2:
			nDX = 16;
			nDY = 16;
			break;
		case 3:
			nDX = 16;
			nDY = -16;
			break;
		default:
			nDX = 0;
			nDY = 0;
			break;
		}
		nTurn = (nTurn + 1) % 4;
		ptCreate->nX = ClientSeedRand(&ptUnit->tSeed, nSpread * 2) - nSpread + nX;
		ptCreate->nY = ClientSeedRand(&ptUnit->tSeed, nSpread * 2) - nSpread + nY;
		ptCreate->nDX = ptCreate->nX + nDX;
		ptCreate->nDY = ptCreate->nY + nDY;
		ptCreate->pfnModify = SkillsSetMissileFacing;
		ptCreate->dwModifyArg = nTurn << 4;
		MissileSpawnFromArgs(ptCreate);
	}
}

static void __fastcall SkillsSetMissileFacing(UNIT *ptMissile, DWORD dwFacing)
{
	PathSetFacingImmediate(ptMissile->ptPath, (BYTE)dwFacing);
}

BOOL __fastcall SkillsSetModeAtTarget(UNIT *ptUnit, UNIT *ptTarget)
{
	UNITMODEARGS tArgs;
	DWORD eType;
	DWORD dwId;

	memset(&tArgs, 0, sizeof(UNITMODEARGS));
	tArgs.field_00 = 0;
	tArgs.field_04 = -1;
	eType = 6;
	if (ptTarget)
		eType = ptTarget->eType;
	tArgs.field_08 = eType;
	if (!ptTarget)
		dwId = -1;
	else
		dwId = ptTarget->dwId;
	tArgs.field_0c = dwId;
	tArgs.field_10 = 1;
	UnitModeDispatchByType(22, ptUnit, &tArgs, 1);
	return TRUE;
}

DWORD __fastcall SkillsGetMaskForWeaponClass(UNIT *ptUnit)
{
	DWORD dwKind;

	dwKind = 0;
	COMPOSITGetUnitWeaponClass(ptUnit, ptUnit->ptInventory, &dwKind, 0xFFFFFFFF, 1);
	return dwKind == 7 ? 31 : 0;
}

void __fastcall SkillsSetMissileSlowerByPercent(UNIT *ptMissile, int nPercent)
{
	ptMissile->nAnimPos = (((100 - nPercent) * (ptMissile->nAnimPos >> 8) / 100) << 8);
}

BOOL __fastcall SkillsSpawnMissilesAroundAim(UNIT *ptUnit, int nMissile, int nCount, int nSpread, int nSkill, int nLevel)
{
	int nX;
	int nY;
	int nPointX;
	int nPointY;
	int i;

	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	SeedSet(&ptUnit->tSeed, nX);
	for (i = 0; i < nCount; i++)
	{
		nPointX = SkillsRoll(&ptUnit->tSeed, nSpread * 2) - nSpread + nX;
		nPointY = SkillsRoll(&ptUnit->tSeed, nSpread * 2) - nSpread + nY;
		if (PathDistanceSquared(ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), nPointX, nPointY) >= 4)
			SkillsMissileArc(ptUnit, nMissile, 0, 0, nPointX, nPointY, nSkill, nLevel, 0);
	}
	return TRUE;
}

static void __fastcall SkillsOnDelayEnd(UNIT *ptUnit, DWORD dwState, STATLIST *hList);

void __fastcall SkillsCreateDelayEvent(UNIT *ptUnit)
{
	STATLIST *hList;

	hList = StatsAllocList(0, 6, 50, UnitGetType(ptUnit), UnitGetId(ptUnit));
	if (!hList)
		return;
	StatsSetListRemoveCallback(hList, SkillsOnDelayEnd);
	StatsUnitLinkList(ptUnit, hList, TRUE);
}

static void __fastcall SkillsOnDelayEnd(UNIT *ptUnit, DWORD dwState, STATLIST *hList)
{
	SKILL *hSkill;
	int nSkill;
	PTSKILLSTXT ptSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
	if (StatsGetState(ptUnit, 18))
		return;
	if ((BYTE)SkillsGetNodeFlags(hSkill) & 2)
		return;
#line 2364
	nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return;
	switch (ptSkill->srvdofunc)
	{
	case 67:
		SkillsPalOnChargeEnd(ptUnit, nSkill);
		return;
	case 77:
	case 78:
		SkillsBarOnLeapEnd(ptUnit);
		return;
	case 76:
		SkillsBarOnWhirlwindEnd(ptUnit, nSkill);
		return;
	}
}

void __fastcall SkillsAdjustBonusByPage(UNIT *hUnit, int nDelta, DWORD dwElemType, BYTE bSkillPage)
{
	SKILL *hSkill;
	SKILL *hNext;
	int nSkill;
	PTSKILLSTXT ptSkill;
	PTSKILLDESCTXT ptDesc;
	SKILL *hOwn;
	SKILLHEAD *hSkillInfo;

#line 2409
	D2ASSERT(hUnit);
	D2ASSERT(nDelta != 0);
	hSkillInfo = hUnit->field_c8;
#line 2412
	D2ASSERT(hSkillInfo);
	hSkill = SkillsHeadGetFirst(hSkillInfo);
	while (hSkill)
	{
		hNext = SkillsNodeGetNext(hSkill);
#line 2419
		nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
		ptSkill = DataTblsGetSkills(nSkill);
		if (!ptSkill)
			continue;
		ptDesc = SkillGetDescRow(nSkill);
		if (!ptDesc)
			continue;
		if ((int)SkillsCalcNodeLevel(hUnit, hSkill, 1) > 0 && SkillsTestIdFlag(nSkill) && (!dwElemType || ptSkill->EType == dwElemType) && (bSkillPage == 4 || ptDesc->skillpage == bSkillPage + 1) && SkillsGetNodeItemId(hSkill) == -1)
		{
			SkillsAdjustBonusByKey(hUnit, nSkill, nDelta);
			hOwn = SkillsFindByKey(hUnit, nSkill, -1);
			if (hOwn && !SkillsCalcNodeLevel(hUnit, hOwn, 1))
#line 2464
				SkillsDecrementSkill(hUnit, nSkill, D2_THIS_FILE, __LINE__);
		}
		hSkill = hNext;
	}
	SkillsRefreshPassives(hUnit);
}

BOOL __fastcall SkillsTestMissileAimFree(UNIT *ptUnit, int eMissile)
{
	PTMISSILESTXT ptStats;
	GAMEROOM *hRoom;
	int nX;
	int nY;

	ptStats = DataTblsGetMissiles(eMissile);
	hRoom = UnitGetPathRoom(ptUnit);
	nX = 0;
	nY = 0;
#line 2494
	D2ASSERT(ptStats);
	if (!hRoom)
		return FALSE;
	SkillsGetAim(ptUnit, &nX, &nY);
	if (!nX || !nY)
		return FALSE;
	return !CollisnTestArea(hRoom, nX, nY, ptStats->Size, ptStats->Size, 5);
}

int __fastcall SkillsGetWeaponReach(UNIT *ptUnit)
{
	return UnitGetWeaponNumber(ptUnit) + 4;
}

void __fastcall SkillsLinkAttackRateList(UNIT *ptUnit, int nValue)
{
	STATLIST *hList;

	hList = StatsAllocList(0, 4, 0, UnitGetType(ptUnit), UnitGetId(ptUnit));
	if (!hList)
		return;
	StatsUnitLinkList(ptUnit, hList, TRUE);
	StatsListSetValueB(hList, 68, nValue, 0);
#line 2532
	UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
}

struct UNITEVENT *__fastcall SkillsAddStateEvent(UNIT *ptUnit, int nEvent, DWORD dwArg1, DWORD dwArg2, int nFunc, DWORD dwType, DWORD dwState)
{
	if (nFunc >= 0 && nFunc < NUM_STATE_EVENTS && sgapfnStateEvent[nFunc])
		return UnitEventAdd(ptUnit, nEvent, dwArg1, dwArg2, sgapfnStateEvent[nFunc], dwType, dwState);
	return NULL;
}
