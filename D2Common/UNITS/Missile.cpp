#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\UNITS\\Missile.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
#include "D2Macros.h"

#include "../DATATBLS/DataTbls.h"
#include "MissileDamage.h"

int __stdcall SkillsCalcLevDamage(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcELevDamage(DWORD nSkillId, int nLevel);
int __stdcall SkillsGetELevLen(DWORD nSkillId, int nLevel);
int __fastcall SkillsCalcLevelBonus(int nLevel, int nLev1, int nLev2, int nLev3);
int __stdcall MonsterGetHirelingKind(HUNIT hUnit);
HUNIT __stdcall UnitGetMonsterAttackingWeapon(HUNIT hUnit);
BOOL __stdcall SkillsAddListRange(HUNIT hUnit, int *pnMin, int *pnMax, BOOL fThird);
BYTE __stdcall ITEMSGetTypeStrBonus(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeDexBonus(HUNIT hItem);
HUNIT __stdcall UnitGetActiveWeapon(HUNIT hUnit, BOOL fFlag);
void __stdcall UnitApplyPrimaryWeaponSwap(HUNIT hUnit, BOOL fFlag);
void __stdcall UnitApplyEquipStatSwap(HUNIT hUnit, BOOL fFlag);
int __stdcall StatsUnitCalcMaxDamage(HUNIT hItem, BOOL fTwoHand);
int __stdcall StatsUnitCalcMinDamage(HUNIT hItem, BOOL fTwoHand);

int __stdcall MissileCalcLevDamage(DWORD nMissile, int nLevel);
PTSKILL __fastcall SkillsFindByKeyAnyItem(HUNIT hUnit, DWORD dwKey);
DWORD __stdcall SkillsCalcNodeLevel(HUNIT hUnit, HSKILL hSkill, DWORD fCombine);
int __stdcall SkillsCalcCurveParamOne(int nLevel, DWORD nSkillId);
int __stdcall SkillsGetItemSkillValueAny(HUNIT hUnit, int nBonus, HUNIT hItem, int *pnOut, HSKILL hSkill, DWORD dwToHitColumn);
int __stdcall SkillsCalcCurveValue(int nLevel, int nMin, int nMax);
int __stdcall MissileCalcELevDamage(DWORD nMissile, int nLevel);
int __stdcall MissileGetELevLen(DWORD nMissile, int nLevel);

void __stdcall MissileCreateMissileData(HUNIT hMissile)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;
	int i;

	ptMissile = hMissile;
#line 23
	D2ASSERT(ptMissile);
#line 24
	D2ASSERTMSG(!ptMissile->uTypeData, "!ptMissile->uTypeData.hMissileData");
#line 25
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
#line 27
	ptMissileData = (PTMISSILEDATA)D2ALLOCPOOL((void *)ptMissile->dwMemPool, sizeof(MISSILEDATA));
#line 28
	D2ASSERT(ptMissileData);
	for (i = 0; i < (int)(sizeof(MISSILEDATA) / sizeof(DWORD)); i++)
		((DWORD *)ptMissileData)[i] = 0;
	ptMissileData->dwLastCollideType = 0;
	ptMissileData->dwLastCollideId = (DWORD)-1;
	ptMissile->uTypeData = (DWORD)ptMissileData;
}

void __stdcall MissileFreeMissileData(HUNIT hMissile)
{
	UNIT *ptUnit;
	PTMISSILEDATA ptMissileData;

	ptUnit = hMissile;
#line 45
	D2ASSERT(ptUnit);
#line 46
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptUnit->uTypeData;
	if (ptMissileData)
	{
		D2FREEPOOL((void *)ptUnit->dwMemPool, (void *)ptMissileData);
		ptUnit->uTypeData = 0;
	}
}

DWORD __stdcall MissileGetFlags(HUNIT hMissile)
{
	return ((PTMISSILEDATA)hMissile->uTypeData)->dwFlags;
}

void __stdcall MissileSetFlags(HUNIT hMissile, DWORD dwFlags)
{
	((PTMISSILEDATA)hMissile->uTypeData)->dwFlags = dwFlags;
}

void __stdcall MissileSetLevel(HUNIT hMissile, DWORD dwValue)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 92
	D2ASSERT(ptMissile);
#line 93
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
	ptMissileData->dwLevel = dwValue;
}

DWORD __stdcall MissileGetLevel(HUNIT hMissile)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 107
	D2ASSERT(ptMissile);
#line 108
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
	return ptMissileData->dwLevel;
}

void __stdcall MissileSetRange(HUNIT hMissile, DWORD dwValue)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 121
	D2ASSERT(ptMissile);
#line 122
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
	ptMissileData->dwRange = dwValue;
}

DWORD __stdcall MissileGetRange(HUNIT hMissile)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 136
	D2ASSERT(ptMissile);
#line 137
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
	return ptMissileData->dwRange;
}

void __stdcall MissileSetRangeLeft(HUNIT hMissile, DWORD dwValue)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 150
	D2ASSERT(ptMissile);
#line 151
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
	ptMissileData->dwRangeLeft = dwValue;
}

DWORD __stdcall MissileGetRangeLeft(HUNIT hMissile)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 165
	D2ASSERT(ptMissile);
#line 166
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
	return ptMissileData->dwRangeLeft;
}

DWORD __stdcall MissileCalcRangeUsed(HUNIT hMissile)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 179
	D2ASSERT(ptMissile);
#line 180
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
	return ptMissileData->dwRange - ptMissileData->dwRangeLeft;
}

void __stdcall MissileSetIndexedByte(HUNIT hMissile, DWORD dwIndex, BYTE bValue)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 195
	D2ASSERT(ptMissile);
#line 196
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 198
	D2ASSERT(ptMissileData);
	ptMissileData->field_30[dwIndex] = bValue;
}

DWORD __stdcall MissileGetIndexedByte(HUNIT hMissile, DWORD dwIndex)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 213
	D2ASSERT(ptMissile);
#line 214
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 216
	D2ASSERT(ptMissileData);
	return ptMissileData->field_30[dwIndex];
}

DWORD __stdcall MissileGetClassId(HUNIT hMissile)
{
	UNIT *ptMissile;

	ptMissile = hMissile;
#line 229
	D2ASSERT(ptMissile);
#line 230
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	return ptMissile->dwClassId;
}

void __stdcall MissileSetLastCollideUnit(HUNIT hMissile, HUNIT hUnit)
{
	UNIT *ptMissile;
	PTMISSILETBLREC ptStats;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 245
	D2ASSERT(ptMissile);
#line 246
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptStats = (PTMISSILETBLREC)D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
#line 248
	D2ASSERT(ptStats);
	if (ptStats->LastCollide)
	{
		ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 254
		D2ASSERT(ptMissileData);
		ptMissileData->dwLastCollideType = hUnit->eType;
		ptMissileData->dwLastCollideId = hUnit->dwId;
	}
}

BOOL __stdcall MissileTestLastCollideUnit(HUNIT hMissile, HUNIT hUnit)
{
	UNIT *ptMissile;
	PTMISSILETBLREC ptStats;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 272
	D2ASSERT(ptMissile);
#line 273
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptStats = (PTMISSILETBLREC)D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
#line 275
	D2ASSERT(ptStats);
	if (ptStats->LastCollide)
	{
		ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 281
		D2ASSERT(ptMissileData);
		if (ptMissileData->dwLastCollideType == hUnit->eType && ptMissileData->dwLastCollideId == hUnit->dwId)
			return TRUE;
	}
	return FALSE;
}

void __stdcall MissileSetSpawnClass(HUNIT hMissile, DWORD dwValue)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 297
	D2ASSERT(ptMissile);
#line 298
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 300
	D2ASSERT(ptMissileData);
	ptMissileData->dwSpawnClass = dwValue;
}

DWORD __stdcall MissileGetSpawnClass(HUNIT hMissile)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 315
	D2ASSERT(ptMissile);
#line 316
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 318
	D2ASSERT(ptMissileData);
	return ptMissileData->dwSpawnClass;
}

void __stdcall MissileSetSpawnRadius(HUNIT hMissile, DWORD dwValue)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 331
	D2ASSERT(ptMissile);
#line 332
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 334
	D2ASSERT(ptMissileData);
	ptMissileData->dwSpawnRadius = dwValue;
}

DWORD __stdcall MissileGetSpawnRadius(HUNIT hMissile)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 349
	D2ASSERT(ptMissile);
#line 350
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 352
	D2ASSERT(ptMissileData);
	return ptMissileData->dwSpawnRadius;
}

DWORD __stdcall MissileGetHitClass(HUNIT hMissile)
{
	PTMISSILETBLREC ptStats;
	DWORD dwClassId;

	dwClassId = hMissile->dwClassId;
	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return 0;
	ptStats = (PTMISSILETBLREC)D2CommonMissileTblsGetMissile(dwClassId);
#line 370
	D2ASSERT(ptStats);
	return ptStats->HitClass;
}

void __stdcall MissileSetActivateAt(HUNIT hMissile, DWORD dwValue)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 383
	D2ASSERT(ptMissile);
#line 384
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 386
	D2ASSERT(ptMissileData);
	ptMissileData->dwActivateAt = dwValue;
}

DWORD __stdcall MissileGetActivateAt(HUNIT hMissile)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 401
	D2ASSERT(ptMissile);
#line 402
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 404
	D2ASSERT(ptMissileData);
	return ptMissileData->dwActivateAt;
}

DWORD __stdcall MissileGetAnimRate(HUNIT hMissile)
{
	UNIT *ptMissile;

	ptMissile = hMissile;
#line 416
	D2ASSERT(ptMissile);
	return ptMissile->nAnimRate;
}

void __stdcall MissileSetAnimRate(HUNIT hMissile, DWORD dwValue)
{
	UNIT *ptMissile;

	ptMissile = hMissile;
#line 427
	D2ASSERT(ptMissile);
	ptMissile->nAnimRate = dwValue;
}

void __fastcall MissileSetStream(HUNIT hMissile, struct MISSTREAM *ptStream)
{
	PTMISSILEDATA ptMissileData;

#line 438
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)hMissile->uTypeData;
#line 441
	D2ASSERT(ptMissileData);
	ptMissileData->ptStream = ptStream;
}

struct MISSTREAM *__fastcall MissileGetStream(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return NULL;
	ptMissileData = (PTMISSILEDATA)hMissile->uTypeData;
#line 457
	D2ASSERT(ptMissileData);
	return (struct MISSTREAM *)ptMissileData->ptStream;
}

void __stdcall MissileSetScratchFirst(HUNIT hMissile, DWORD dwValue)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 471
	D2ASSERT(ptMissile);
#line 472
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 474
	D2ASSERT(ptMissileData);
	ptMissileData->field_1c = dwValue;
}

DWORD __stdcall MissileGetScratchFirst(HUNIT hMissile)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 489
	D2ASSERT(ptMissile);
#line 490
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 492
	D2ASSERT(ptMissileData);
	return ptMissileData->field_1c;
}

void __stdcall MissileSetScratchSecond(HUNIT hMissile, DWORD dwValue)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 505
	D2ASSERT(ptMissile);
#line 506
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 508
	D2ASSERT(ptMissileData);
	ptMissileData->field_20 = dwValue;
}

DWORD __stdcall MissileGetScratchSecond(HUNIT hMissile)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 523
	D2ASSERT(ptMissile);
#line 524
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 526
	D2ASSERT(ptMissileData);
	return ptMissileData->field_20;
}

void __stdcall MissileSetStoredUnit(HUNIT hMissile, HUNIT hUnit)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 539
	D2ASSERT(ptMissile);
#line 540
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 542
	D2ASSERT(ptMissileData);
	if (hUnit)
	{
		ptMissileData->field_0c = hUnit->eType;
		ptMissileData->field_10 = hUnit->dwId;
	}
	else
	{
		ptMissileData->field_0c = 0;
		ptMissileData->field_10 = (DWORD)-1;
	}
}

void __stdcall MissileGetStoredUnit(HUNIT hMissile, DWORD *pdwField0C, DWORD *pdwField10)
{
	UNIT *ptMissile;
	PTMISSILEDATA ptMissileData;

	ptMissile = hMissile;
#line 564
	D2ASSERT(ptMissile);
#line 565
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	ptMissileData = (PTMISSILEDATA)ptMissile->uTypeData;
#line 567
	D2ASSERT(ptMissileData);
	*pdwField0C = ptMissileData->field_0c;
	*pdwField10 = ptMissileData->field_10;
}

void __stdcall MissileCalcDamage(PTMISSILEDAMAGE ptDamage, HUNIT hUnit, HUNIT hItem, HUNIT hBonus, DWORD nMissile, int nLevel)
{
	PTMISSILESTXT ptMissStats;
	PTSKILLSTXT ptSkill;
	int nHitShift;
	int nSrcDamage;
	int nMinDamage;
	int nMaxDamage;
	int nLevDamage;
	int nEType;
	int nEMin;
	int nEMax;
	int nELev;
	int nELen;
	int nELevLen;
	int nMin;
	int nMax;
	int nBonus;
	int nMinPercent;
	int nMaxPercent;
	int nItemBonus;
	int nStrBonus;
	int nChance;

#line 587
	D2ASSERT(hUnit);
	memset(ptDamage, 0, sizeof(MISSILEDAMAGE));
	ptMissStats = (PTMISSILESTXT)D2CommonMissileTblsGetMissile(nMissile);
#line 592
	D2ASSERT(ptMissStats);
	if (ptMissStats->Skill != 0)
	{
		ptSkill = (PTSKILLSTXT)D2CommonDataTblsGetSkill(ptMissStats->Skill);
#line 600
		D2ASSERT(ptSkill);
		nHitShift = ptSkill->HitShift;
		nSrcDamage = ptSkill->SrcDam;
		if (ptMissStats->SrcDamage == -1)
			nSrcDamage = 0;
		nMinDamage = ptSkill->MinDam;
		nMaxDamage = ptSkill->MaxDam;
		nLevDamage = SkillsCalcLevDamage(ptMissStats->Skill, nLevel);
		nEType = ptSkill->EType;
		nEMin = ptSkill->EMin;
		nEMax = ptSkill->EMax;
		nELev = SkillsCalcELevDamage(ptMissStats->Skill, nLevel);
		nELen = ptSkill->ELen;
		nELevLen = SkillsGetELevLen(ptMissStats->Skill, nLevel);
	}
	else
	{
		nHitShift = ptMissStats->HitShift;
		nSrcDamage = ptMissStats->SrcDamage;
		nMinDamage = ptMissStats->nMinDamage;
		nMaxDamage = ptMissStats->nMaxDamage;
		nLevDamage = MissileCalcLevDamage(nMissile, nLevel);
		nEType = ptMissStats->EType;
		nEMin = ptMissStats->EMin;
		nEMax = ptMissStats->EMax;
		nELev = MissileCalcELevDamage(nMissile, nLevel);
		nELen = ptMissStats->ELen;
		nELevLen = MissileGetELevLen(nMissile, nLevel);
	}
	nMax = 0;
	nMin = 0;
	nBonus = 0;
	nMinPercent = 0;
	nMaxPercent = 0;
	if (nSrcDamage != 0)
	{
		ptDamage->dwFlags |= 1;
		if (hItem == NULL)
		{
			if (UnitGetType(hUnit) == UNIT_PLAYER)
				hItem = UnitGetActiveWeapon(hUnit, TRUE);
			else if (UnitGetType(hUnit) == UNIT_MONSTER && hUnit->ptInventory)
				hItem = UnitGetMonsterAttackingWeapon(hUnit);
		}
		if (D2CommonStatsGetState(hUnit, 64) && (int)D2CommonSeedRand(&hUnit->tSeed, 100) < SkillsCalcCurveParamOne(SkillsCalcNodeLevel(hUnit, (HSKILL)SkillsFindByKeyAnyItem(hUnit, 9), TRUE), 9))
			goto deadly;
		nChance = D2CommonStatsGetTotalValue(hUnit, 141);
		if (nChance && (int)D2CommonSeedRand(&hUnit->tSeed, 100) < nChance)
			goto deadly;
		if (hItem != NULL)
		{
			int nValue;

			nValue = 0;
			if (SkillsGetItemSkillValueAny(hUnit, 0, hItem, &nValue, NULL, 0))
			{
				SkillsCalcCurveValue(nValue, 0, 25);
				if ((int)D2CommonSeedRand(&hUnit->tSeed, 100) < 100)
				{
				deadly:
					ptDamage->dwFlags |= 2;
				}
			}
		}
		nItemBonus = 0;
		if (hItem != NULL)
		{
			nStrBonus = ITEMSGetTypeStrBonus(hItem);
			if (nStrBonus != 0)
				nItemBonus = D2CommonStatsUnitGetValue(hUnit, 0) * nStrBonus / 100;
			nStrBonus = ITEMSGetTypeDexBonus(hItem);
			if (nStrBonus != 0)
				nItemBonus += D2CommonStatsUnitGetValue(hUnit, 2) * nStrBonus / 100;
			if (D2CommonITEMSGetTypeThrowable(hItem))
			{
				nMin = D2CommonStatsUnitGetValue(hUnit, 159) << 8;
				nMax = D2CommonStatsUnitGetValue(hUnit, 160) << 8;
			}
			else if (hUnit->ptInventory && D2CommonINVENTORYTestCanEquipSlot(hUnit, hUnit->ptInventory) == 2)
			{
				nMin = D2CommonStatsUnitGetValue(hUnit, 23) << 8;
				nMax = D2CommonStatsUnitGetValue(hUnit, 24) << 8;
			}
			else
			{
				nMin = D2CommonStatsUnitGetValue(hUnit, 21) << 8;
				nMax = D2CommonStatsUnitGetValue(hUnit, 22) << 8;
			}
			if (ITEMSIsA(hItem, 57))
				ptDamage->nStat122 += 50;
		}
		else
		{
			if (UnitGetType(hUnit) == UNIT_MONSTER && MonsterGetHirelingKind(hUnit))
				nBonus = D2CommonStatsUnitGetValue(hUnit, 2);
			nMin = D2CommonStatsUnitGetValue(hUnit, 21) << 8;
			nMax = D2CommonStatsUnitGetValue(hUnit, 22) << 8;
		}
		nMin = nMin * nSrcDamage / 8;
		nMax = nMax * nSrcDamage / 8;
		nBonus += D2CommonStatsUnitGetValue(hUnit, 25) + nItemBonus;
		nMinPercent = D2CommonStatsUnitGetValue(hUnit, 18);
		nMaxPercent = D2CommonStatsUnitGetValue(hUnit, 17);
		ptDamage->nStat121 += D2CommonStatsUnitGetValue(hUnit, 121);
		ptDamage->nStat122 += D2CommonStatsUnitGetValue(hUnit, 122);
		ptDamage->nStat120 += D2CommonStatsUnitGetValue(hUnit, 120);
	}
	if (hBonus != NULL)
		nBonus += D2CommonStatsUnitGetValue(hBonus, 25);
	if (nMinPercent > nMaxPercent)
		ptDamage->nStat25 = nMinPercent + nBonus;
	else
		ptDamage->nStat25 = nMaxPercent + nBonus;
	ptDamage->nMinDamage = ((nMinDamage + nLevDamage) << nHitShift) + nMin;
	ptDamage->nMaxDamage = ((nMaxDamage + nLevDamage) << nHitShift) + nMax;
	if (nEType != 0)
	{
		int nElemMin;
		int nElemMax;
		int nElemLength;

		nElemMin = (nEMin + nELev) << nHitShift;
		nElemMax = (nEMax + nELev) << nHitShift;
		nElemLength = nELen + (nLevel - 1) * nELevLen;
		switch (nEType)
		{
		case 1:
			ptDamage->nFireMin = nElemMin;
			ptDamage->nFireMax = nElemMax;
			ptDamage->nFireLength = nElemLength;
			break;
		case 2:
			switch (nMissile)
			{
			case 93:
			case 98:
			case 205:
			case 231:
			case 232:
				nElemMin = 256;
				break;
			}
			ptDamage->nLightMin = nElemMin;
			ptDamage->nLightMax = nElemMax;
			break;
		case 3:
			ptDamage->nMagicMin = nElemMin;
			ptDamage->nMagicMax = nElemMax;
			break;
		case 4:
			ptDamage->nColdMin = nElemMin;
			ptDamage->nColdMax = nElemMax;
			ptDamage->nColdLength = nElemLength;
			break;
		case 5:
			ptDamage->nPoisonMin = nElemMin;
			ptDamage->nPoisonMax = nElemMax;
			ptDamage->nPoisonLength = nElemLength;
			break;
		case 6:
			ptDamage->nLifeMin = nElemMin;
			ptDamage->nLifeMax = nElemMax;
			break;
		case 7:
			ptDamage->nManaMin = nElemMin;
			ptDamage->nManaMax = nElemMax;
			break;
		case 8:
			ptDamage->nStaminaMin = nElemMin;
			ptDamage->nStaminaMax = nElemMax;
			break;
		case 9:
			ptDamage->nStunLength = nElemLength;
			break;
		case 11:
			ptDamage->nBurnMin = nElemMin;
			ptDamage->nBurnMax = nElemMax;
			ptDamage->nBurnLength = nElemLength;
			break;
		}
	}
	if (nSrcDamage != 0)
	{
		int nFireMin;
		int nFireMax;

		UnitApplyPrimaryWeaponSwap(hUnit, TRUE);
		nFireMin = 0;
		nFireMax = 0;
		SkillsAddListRange(hUnit, &nFireMin, &nFireMax, TRUE);
		ptDamage->nFireMin += (D2CommonStatsUnitGetValue(hUnit, 48) + nFireMin) << 8;
		ptDamage->nFireMax += (D2CommonStatsUnitGetValue(hUnit, 49) + nFireMax) << 8;
		ptDamage->nLightMin += (D2CommonStatsUnitGetValue(hUnit, 50)) << 8;
		ptDamage->nLightMax += (D2CommonStatsUnitGetValue(hUnit, 51)) << 8;
		ptDamage->nMagicMin += (D2CommonStatsUnitGetValue(hUnit, 52)) << 8;
		ptDamage->nMagicMax += (D2CommonStatsUnitGetValue(hUnit, 53)) << 8;
		ptDamage->nColdMin += (D2CommonStatsUnitGetValue(hUnit, 54)) << 8;
		ptDamage->nColdMax += (D2CommonStatsUnitGetValue(hUnit, 55)) << 8;
		ptDamage->nColdLength += D2CommonStatsUnitGetValue(hUnit, 56);
		ptDamage->nPoisonMin += D2CommonStatsUnitGetValue(hUnit, 57);
		ptDamage->nPoisonMax += D2CommonStatsUnitGetValue(hUnit, 58);
		ptDamage->nPoisonLength += D2CommonStatsUnitGetValue(hUnit, 59);
		ptDamage->unobserved_40 += D2CommonStatsUnitGetValue(hUnit, 326);
		ptDamage->nLifeMin += D2CommonStatsUnitGetValue(hUnit, 60);
		ptDamage->nManaMin += D2CommonStatsUnitGetValue(hUnit, 62);
		ptDamage->nBurnMin += D2CommonStatsUnitGetValue(hUnit, 316);
		ptDamage->nBurnMax += D2CommonStatsUnitGetValue(hUnit, 317);
		ptDamage->nBurnLength += D2CommonStatsUnitGetValue(hUnit, 315);
		UnitApplyEquipStatSwap(hUnit, TRUE);
	}
}

void __stdcall MissileSetDamage(HUNIT hMissile, PTMISSILEDAMAGE ptDamage, int nLevel)
{
	PTMISSILEDATA ptMissileData;
	DWORD dwFlags;

	ptMissileData = (PTMISSILEDATA)hMissile->uTypeData;
	dwFlags = ptMissileData->dwFlags;
	if (ptDamage->dwFlags & 1)
		dwFlags |= 1;
	ptMissileData->dwFlags = dwFlags;
	D2CommonStatsUnitSetValue(hMissile, 12, nLevel);
	D2CommonStatsUnitSetValue(hMissile, 21, ptDamage->nMinDamage);
	D2CommonStatsUnitSetValue(hMissile, 22, ptDamage->nMaxDamage);
	D2CommonStatsUnitSetValue(hMissile, 48, ptDamage->nFireMin);
	D2CommonStatsUnitSetValue(hMissile, 49, ptDamage->nFireMax);
	D2CommonStatsUnitSetValue(hMissile, 315, ptDamage->nFireLength);
	D2CommonStatsUnitSetValue(hMissile, 50, ptDamage->nLightMin);
	D2CommonStatsUnitSetValue(hMissile, 51, ptDamage->nLightMax);
	D2CommonStatsUnitSetValue(hMissile, 52, ptDamage->nMagicMin);
	D2CommonStatsUnitSetValue(hMissile, 53, ptDamage->nMagicMax);
	D2CommonStatsUnitSetValue(hMissile, 54, ptDamage->nColdMin);
	D2CommonStatsUnitSetValue(hMissile, 55, ptDamage->nColdMax);
	D2CommonStatsUnitSetValue(hMissile, 56, ptDamage->nColdLength);
	D2CommonStatsUnitSetValue(hMissile, 57, ptDamage->nPoisonMin);
	D2CommonStatsUnitSetValue(hMissile, 58, ptDamage->nPoisonMax);
	D2CommonStatsUnitSetValue(hMissile, 59, ptDamage->nPoisonLength);
	D2CommonStatsUnitSetValue(hMissile, 60, ptDamage->nLifeMin);
	D2CommonStatsUnitSetValue(hMissile, 61, ptDamage->nLifeMax);
	D2CommonStatsUnitSetValue(hMissile, 62, ptDamage->nManaMin);
	D2CommonStatsUnitSetValue(hMissile, 63, ptDamage->nManaMax);
	D2CommonStatsUnitSetValue(hMissile, 64, ptDamage->nStaminaMin);
	D2CommonStatsUnitSetValue(hMissile, 65, ptDamage->nStaminaMax);
	D2CommonStatsUnitSetValue(hMissile, 66, ptDamage->nStunLength);
	D2CommonStatsUnitSetValue(hMissile, 316, ptDamage->nBurnMin);
	D2CommonStatsUnitSetValue(hMissile, 317, ptDamage->nBurnMax);
	D2CommonStatsUnitSetValue(hMissile, 315, ptDamage->nBurnLength);
	D2CommonStatsUnitSetValue(hMissile, 121, ptDamage->nStat121);
	D2CommonStatsUnitSetValue(hMissile, 122, ptDamage->nStat122);
	D2CommonStatsUnitSetValue(hMissile, 120, ptDamage->nStat120);
	D2CommonStatsUnitSetValue(hMissile, 25, ptDamage->nStat25);
	if (ptDamage->dwFlags & 2)
		D2CommonStatsUnitSetValue(hMissile, 141, 1);
}

int __stdcall MissileCalcLevDamage(DWORD nMissile, int nLevel)
{
	PTMISSILESTXT ptMissStats;

	ptMissStats = (PTMISSILESTXT)D2CommonMissileTblsGetMissile(nMissile);
	if (ptMissStats != NULL)
		return SkillsCalcLevelBonus(nLevel, ptMissStats->LevDam[0], ptMissStats->LevDam[1], ptMissStats->LevDam[2]);
	return 0;
}

int __stdcall MissileCalcELevDamage(DWORD nMissile, int nLevel)
{
	PTMISSILESTXT ptMissStats;

	ptMissStats = (PTMISSILESTXT)D2CommonMissileTblsGetMissile(nMissile);
	if (ptMissStats != NULL)
		return SkillsCalcLevelBonus(nLevel, ptMissStats->ELev[0], ptMissStats->ELev[1], ptMissStats->ELev[2]);
	return 0;
}

int __stdcall MissileGetELevLen(DWORD nMissile, int nLevel)
{
	PTMISSILESTXT ptMissStats;

	ptMissStats = (PTMISSILESTXT)D2CommonMissileTblsGetMissile(nMissile);
	if (ptMissStats != NULL)
	{
		if (nLevel >= 16)
			return ptMissStats->ELevLen[2];
		if (nLevel >= 8)
			return ptMissStats->ELevLen[1];
		return ptMissStats->ELevLen[0];
	}
	return 0;
}
