/* The statement logic of the accessors that 1.10 changed, MissileGetElemType, MissileGetELevLen, the damage functions and the missile formulas follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\UNITS\\Missile.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "../MinMax.h"

#include "../DATATBLS/DataTbls.h"
#include "MissileDamage.h"
#include "UnitsLocal.h"

static __inline int UnitCalcLenSteps(int nLevel, const int *pnSteps)
{
	int nBonus;

	if (nLevel > 16)
		nBonus = 7 * pnSteps[0] + 8 * pnSteps[1] + (nLevel - 16) * pnSteps[2];
	else if (nLevel > 8)
		nBonus = 7 * pnSteps[0] + (nLevel - 8) * pnSteps[1];
	else
		nBonus = (nLevel - 1) * pnSteps[0];
	return nBonus;
}

static BOOL __fastcall MissileTestDeadly(HUNIT hUnit, HUNIT hWeapon);
static void __fastcall MissileAddElemStats(PTMISSILEDAMAGE ptDamage, HUNIT hUnit, int nShift);
static void __fastcall MissileScaleElemDamage(PTMISSILEDAMAGE ptDamage, int nSource);
static int __fastcall MissileCalcMastery(HUNIT hUnit, int nEType, int nDamage);

static __inline int MissileClamp(int nValue, int nMin, int nMax)
{
	return D2CommonMin(D2CommonMax(nValue, nMin), nMax);
}

static __inline PTMISSILEDATA MissileGetData(HUNIT hMissile)
{
	if (UnitGetType(hMissile) == UNIT_MISSILE)
		return hMissile->uTypeData.hMissileData;
	return NULL;
}

static __inline int MissileReadLevel(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData == NULL)
		return 0;
	return ptMissileData->nLevel;
}

static __inline int MissileReadSkill(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	return ptMissileData != NULL ? ptMissileData->nSkill : 0;
}

DWORD __fastcall MissileReadFlags(HUNIT hMissile) /* FIT: external and not static, so that an uncalled copy is there; chosen for the fold order, no witness in 1.10 */
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	return ptMissileData != NULL ? ptMissileData->dwFlags : 0;
}

static __inline void MissileWriteFlags(HUNIT hMissile, DWORD dwFlags)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->dwFlags = dwFlags;
}

static __inline DWORD MissilesTestFlag(PTMISSILESTXT ptRec, int nFlag)
{
	return ptRec->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

void __stdcall MissileCreateMissileData(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	if (UnitGetType(hMissile) == UNIT_MISSILE && hMissile->uTypeData.hMissileData == 0)
	{
#line 34
		ptMissileData = (PTMISSILEDATA)D2ALLOCPOOL(hMissile->pMemPool, sizeof(MISSILEDATA));
		memset(ptMissileData, 0, sizeof(MISSILEDATA));
		ptMissileData->dwLastCollideId = -1;
		hMissile->uTypeData.hMissileData = ptMissileData;
	}
}

void __stdcall MissileFreeMissileData(HUNIT hMissile)
{
	if (UnitGetType(hMissile) == UNIT_MISSILE && hMissile->uTypeData.hMissileData != 0)
	{
#line 62
		D2FREEPOOL(hMissile->pMemPool, hMissile->uTypeData.hMissileData);
		hMissile->uTypeData.hMissileData = 0;
	}
}

DWORD __stdcall MissileGetFlags(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->dwFlags;
	return 0;
}

void __stdcall MissileSetFlags(HUNIT hMissile, DWORD dwFlags)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->dwFlags = dwFlags;
}

void __stdcall MissileSetLevel(HUNIT hMissile, DWORD dwValue)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->nLevel = (short)dwValue;
}

DWORD __stdcall MissileGetLevel(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->nLevel;
	return 0;
}

void __stdcall MissileSetIndexedByte(HUNIT hMissile, int nSkill)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->nSkill = MissileClamp(nSkill, 0, 32767);
}

int __stdcall MissileGetIndexedByte(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->nSkill;
	return 0;
}

void __stdcall MissileSetRange(HUNIT hMissile, DWORD dwValue)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->nRange = MissileClamp(dwValue, -32768, 32767);
}

DWORD __stdcall MissileGetRange(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->nRange;
	return 0;
}

void __stdcall MissileSetRangeLeft(HUNIT hMissile, DWORD dwValue)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->nRangeLeft = MissileClamp(dwValue, -32768, 32767);
}

DWORD __stdcall MissileGetRangeLeft(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->nRangeLeft;
	return 0;
}

DWORD __stdcall MissileCalcRangeUsed(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->nRange - ptMissileData->nRangeLeft;
	return 0;
}

DWORD __stdcall MissileGetClassId(HUNIT hMissile)
{
	if (UnitGetType(hMissile) == UNIT_MISSILE)
		return UnitGetClass(hMissile);
	return 0;
}

void __stdcall MissileSetLastCollideUnit(HUNIT hMissile, HUNIT hUnit)
{
	PTMISSILESTXT ptRec;
	PTMISSILEDATA ptMissileData;

	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	ptRec = MissilesGetRec(UnitGetClass(hMissile));
	if (ptRec == NULL || !(ptRec->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_LastCollide]))
		return;
	ptMissileData = hMissile->uTypeData.hMissileData;
	if (ptMissileData == NULL)
		return;
	if (hUnit != NULL)
	{
		ptMissileData->dwLastCollideType = UnitGetType(hUnit);
		ptMissileData->dwLastCollideId = UnitGetId(hUnit);
	}
	else
	{
		ptMissileData->dwLastCollideId = -1;
	}
}

BOOL __stdcall MissileTestLastCollideUnit(HUNIT hMissile, HUNIT hUnit)
{
	PTMISSILESTXT ptRec;
	PTMISSILEDATA ptMissileData;

	if (hMissile != NULL && hUnit != NULL && UnitGetType(hMissile) == UNIT_MISSILE)
	{
		ptRec = MissilesGetRec(UnitGetClass(hMissile));
		if (ptRec != NULL && ptRec->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_LastCollide])
		{
			ptMissileData = hMissile->uTypeData.hMissileData;
			if (ptMissileData != NULL && ptMissileData->dwLastCollideType == UnitGetType(hUnit) && ptMissileData->dwLastCollideId == UnitGetId(hUnit))
				return TRUE;
		}
	}
	return FALSE;
}

void __stdcall MissileSetSpawnClass(HUNIT hMissile, DWORD dwValue)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->nSpawnClass = (short)dwValue;
}

DWORD __stdcall MissileGetSpawnClass(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->nSpawnClass;
	return -1;
}

void __stdcall MissileSetSpawnRadius(HUNIT hMissile, DWORD dwValue)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->nSpawnRadius = (short)dwValue;
}

DWORD __stdcall MissileGetSpawnRadius(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->nSpawnRadius;
	return 0;
}

DWORD __stdcall MissileGetHitClass(HUNIT hMissile)
{
	PTMISSILESTXT ptRec;

	if (UnitGetType(hMissile) == UNIT_MISSILE)
	{
		ptRec = MissilesGetRec(UnitGetClass(hMissile));
		if (ptRec != NULL)
			return ptRec->HitClass;
	}
	return 0;
}

void __stdcall MissileSetActivateAt(HUNIT hMissile, DWORD dwValue)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->nActivateAt = MissileClamp(dwValue, -32768, 32767);
}

DWORD __stdcall MissileGetActivateAt(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->nActivateAt;
	return 0;
}

DWORD __stdcall MissileGetAnimRate(HUNIT hMissile)
{
	if (UnitGetType(hMissile) == UNIT_MISSILE)
		return hMissile->nAnimRate;
	return 0;
}

void __stdcall MissileSetAnimRate(HUNIT hMissile, DWORD dwValue)
{
	if (UnitGetType(hMissile) == UNIT_MISSILE)
		hMissile->nAnimRate = MissileClamp(dwValue, -32768, 32767);
}

void __fastcall MissileSetStream(HUNIT hMissile, struct MISSTREAM *ptStream)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->ptStream = ptStream;
}

struct MISSTREAM *__fastcall MissileGetStream(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return (struct MISSTREAM *)ptMissileData->ptStream;
	return NULL;
}

void __stdcall MissileSetScratchFirst(HUNIT hMissile, DWORD dwValue)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->field_1c = dwValue;
}

DWORD __stdcall MissileGetScratchFirst(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->field_1c;
	return 0;
}

void __stdcall MissileSetScratchSecond(HUNIT hMissile, DWORD dwValue)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		ptMissileData->field_20 = dwValue;
}

DWORD __stdcall MissileGetScratchSecond(HUNIT hMissile)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData != NULL)
		return ptMissileData->field_20;
	return 0;
}

void __stdcall MissileSetStoredUnit(HUNIT hMissile, HUNIT hUnit)
{
	PTMISSILEDATA ptMissileData;

	ptMissileData = MissileGetData(hMissile);
	if (ptMissileData == NULL)
		return;
	if (hUnit != NULL)
	{
		ptMissileData->field_0c = UnitGetType(hUnit);
		ptMissileData->field_10 = UnitGetId(hUnit);
	}
	else
	{
		ptMissileData->field_0c = 0;
		ptMissileData->field_10 = -1;
	}
}

void __stdcall MissileGetStoredUnit(HUNIT hMissile, DWORD *pdwField0C, DWORD *pdwField10)
{
	PTMISSILEDATA ptMissileData;

	if (UnitGetType(hMissile) == UNIT_MISSILE)
	{
		ptMissileData = hMissile->uTypeData.hMissileData;
		if (ptMissileData == NULL)
		{
			*pdwField0C = 0;
			*pdwField10 = -1;
			return;
		}
		*pdwField0C = ptMissileData->field_0c;
		*pdwField10 = ptMissileData->field_10;
		return;
	}
	*pdwField0C = 0;
	*pdwField10 = -1;
}

void __stdcall MissileCalcDamage(PTMISSILEDAMAGE ptDamage, HUNIT hUnit, HUNIT hSource, HUNIT hMissile, int nLevel)
{
	PTMISSILESTXT ptRec;
	PTSKILLSTXT ptSkill;
	HUNIT hWeapon;
	int nMissile;
	int nSkill;
	int nSource;
	int nSourceMissile;
	int nMinDamage;
	int nMaxDamage;
	int nEType;
	int nEMin;
	int nEMax;
	int nELen;
	int nMin;
	int nMax;
	int nPercent;
	int nMinPercent;
	int nMaxPercent;
	int nItemBonus;
	int nBonus;

	memset(ptDamage, 0, sizeof(MISSILEDAMAGE));
	if (hUnit == NULL)
		return;
	if (hMissile == NULL)
		return;
	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	nMissile = UnitGetClass(hMissile);
	ptRec = MissilesGetRec(nMissile);
	if (ptRec == NULL)
		return;
	if (ptRec->Skill <= 0 && !MissilesTestFlag(ptRec, MISSILESTXT_FLAG_MissileSkill))
	{
		nSource = ptRec->SrcDamage;
		nSourceMissile = ptRec->SrcMissDmg;
		nMinDamage = MissileCalcMinDamage(hMissile, hUnit, nMissile, nLevel);
		nMaxDamage = MissileCalcMaxDamage(hMissile, hUnit, nMissile, nLevel);
		nEType = ptRec->EType;
		nEMin = MissileCalcEMin(hMissile, hUnit, nMissile, nLevel);
		nEMax = MissileCalcEMax(hMissile, hUnit, nMissile, nLevel);
		nELen = MissileGetELevLen(hMissile, hUnit, nMissile, nLevel);
		if (MissilesTestFlag(ptRec, MISSILESTXT_FLAG_ApplyMastery))
		{
			nEMin += MissileCalcMastery(hUnit, nEType, nEMin);
			nEMax += MissileCalcMastery(hUnit, nEType, nEMax);
		}
	}
	else
	{
		nSkill = ptRec->Skill;
		if (MissilesTestFlag(ptRec, MISSILESTXT_FLAG_MissileSkill))
		{
			nSkill = MissileReadSkill(hMissile);
			if (nSkill <= 0)
				nSkill = ptRec->Skill;
		}
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			return;
		nSourceMissile = 0;
		nSource = ptSkill->SrcDam;
		if (ptRec->SrcDamage == 255)
			nSource = 0;
		nMinDamage = SkillsCalcValueA(hUnit, nSkill, nLevel, FALSE);
		nMaxDamage = SkillsCalcValueB(hUnit, nSkill, nLevel, FALSE);
		nEType = ptSkill->EType;
		nEMin = SkillsCalcEMinByLevel(hUnit, nSkill, nLevel, TRUE);
		nEMax = SkillsCalcEMaxByLevel(hUnit, nSkill, nLevel, TRUE);
		nELen = SkillsCalcELenByLevel(hUnit, nSkill, nLevel, TRUE);
	}
	if (ptRec->Holy & 1)
		ptDamage->dwFlags |= 256;
	if (ptRec->Holy & 2)
		ptDamage->dwFlags |= 512;
	if (ptRec->Holy & 4)
		ptDamage->dwFlags |= 1024;
	nMin = 0;
	nMax = 0;
	nPercent = 0;
	nMinPercent = 0;
	nMaxPercent = 0;
	hWeapon = NULL;
	if (nSource != 0)
	{
		ptDamage->dwFlags |= 1;
		if (UnitGetType(hUnit) == UNIT_PLAYER)
			hWeapon = UnitGetActiveWeapon(hUnit, TRUE);
		else if (UnitGetType(hUnit) == UNIT_MONSTER && hUnit->ptInventory)
			hWeapon = UnitGetMonsterAttackingWeapon(hUnit);
		if (MissileTestDeadly(hUnit, hWeapon))
			ptDamage->dwFlags |= 2;
		nItemBonus = 0;
		if (UnitGetType(hWeapon) == UNIT_ITEM)
		{
			if (MissilesTestFlag(ptRec, MISSILESTXT_FLAG_Half2HSrc) && ITEMSGetTypeTwoHanded(hWeapon))
				nSource /= 2;
			nItemBonus = SkillsGetItemSkillValueAny(hUnit, hWeapon, NULL, 1);
			nBonus = ITEMSGetTypeStrBonus(hWeapon);
			if (nBonus != 0)
				nItemBonus += StatsUnitGetValue(hUnit, STATS_STRENGTH, 0) * nBonus / 100;
			nBonus = ITEMSGetTypeDexBonus(hWeapon);
			if (nBonus != 0)
				nItemBonus += StatsUnitGetValue(hUnit, STATS_DEXTERITY, 0) * nBonus / 100;
			if (ITEMSGetTypeThrowable(hWeapon))
			{
				nMin = StatsUnitGetValue(hUnit, STATS_ITEM_THROW_MINDAMAGE, 0) << 8;
				nMax = StatsUnitGetValue(hUnit, STATS_ITEM_THROW_MAXDAMAGE, 0) << 8;
			}
			else if (hUnit->ptInventory && INVENTORYTestCanEquipSlot(hUnit, hUnit->ptInventory) == 2)
			{
				nMin = StatsUnitGetValue(hUnit, STATS_SECONDARY_MINDAMAGE, 0) << 8;
				nMax = StatsUnitGetValue(hUnit, STATS_SECONDARY_MAXDAMAGE, 0) << 8;
			}
			else
			{
				nMin = StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0) << 8;
				nMax = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE, 0) << 8;
			}
			if (ITEMSIsA(hWeapon, ITEMTYPE_BLUNT))
				ptDamage->nStat122 += 50;
		}
		else
		{
			if (UnitGetType(hUnit) == UNIT_MONSTER && MonsterGetHirelingKind(hUnit))
				nPercent = StatsUnitGetValue(hUnit, STATS_DEXTERITY, 0);
			nMin = StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0) << 8;
			nMax = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE, 0) << 8;
		}
		nMin = nMin * nSource / 128;
		nMax = nMax * nSource / 128;
		nPercent += StatsUnitGetValue(hUnit, STATS_DAMAGEPERCENT, 0) + nItemBonus;
		nMinPercent = StatsUnitGetValue(hUnit, STATS_ITEM_MINDAMAGE_PERCENT, 0);
		nMaxPercent = StatsUnitGetValue(hUnit, STATS_ITEM_MAXDAMAGE_PERCENT, 0);
		ptDamage->nStat121 += StatsUnitGetValue(hUnit, STATS_ITEM_DEMONDAMAGE_PERCENT, 0);
		ptDamage->nStat122 += StatsUnitGetValue(hUnit, STATS_ITEM_UNDEADDAMAGE_PERCENT, 0);
		ptDamage->nStat120 += StatsUnitGetValue(hUnit, STATS_ITEM_DAMAGETARGETAC, 0);
		if (StatsUnitGetValue(hUnit, STATS_SKILL_BYPASS_UNDEAD, 0))
			ptDamage->dwFlags |= 256;
		if (StatsUnitGetValue(hUnit, STATS_SKILL_BYPASS_DEMONS, 0))
			ptDamage->dwFlags |= 512;
		if (StatsUnitGetValue(hUnit, STATS_SKILL_BYPASS_BEASTS, 0))
			ptDamage->dwFlags |= 1024;
	}
	else if (nSourceMissile != 0 && hSource != NULL)
	{
		if (MissileTestDeadly(hSource, NULL))
			ptDamage->dwFlags |= 2;
		nMin = StatsUnitGetValue(hSource, STATS_MINDAMAGE, 0) * nSourceMissile / 128;
		nMax = StatsUnitGetValue(hSource, STATS_MAXDAMAGE, 0) * nSourceMissile / 128;
		nPercent = StatsUnitGetValue(hSource, STATS_DAMAGEPERCENT, 0);
		nMinPercent = StatsUnitGetValue(hSource, STATS_ITEM_MINDAMAGE_PERCENT, 0);
		nMaxPercent = StatsUnitGetValue(hSource, STATS_ITEM_MAXDAMAGE_PERCENT, 0);
		ptDamage->nStat121 += StatsUnitGetValue(hSource, STATS_ITEM_DEMONDAMAGE_PERCENT, 0);
		ptDamage->nStat122 += StatsUnitGetValue(hSource, STATS_ITEM_UNDEADDAMAGE_PERCENT, 0);
		ptDamage->nStat120 += StatsUnitGetValue(hSource, STATS_ITEM_DAMAGETARGETAC, 0);
	}
	nPercent += StatsUnitGetValue(hMissile, STATS_DAMAGEPERCENT, 0);
	if (nMinPercent > nMaxPercent)
		nPercent += nMinPercent;
	else
		nPercent += nMaxPercent;
	if (nPercent <= -90)
		nPercent = -90;
	ptDamage->nStat25 = nPercent;
	ptDamage->nMinDamage = nMin + nMinDamage;
	ptDamage->nMaxDamage = nMax + nMaxDamage;
	if (nEType != 0)
	{
		switch (nEType)
		{
		case 1:
			ptDamage->nFireMin = nEMin;
			ptDamage->nFireMax = nEMax;
			ptDamage->nFireLength = nELen;
			break;
		case 2:
			ptDamage->nLightMin = nEMin;
			ptDamage->nLightMax = nEMax;
			break;
		case 3:
			ptDamage->nMagicMin = nEMin;
			ptDamage->nMagicMax = nEMax;
			break;
		case 4:
		case 12:
			ptDamage->nColdMin = nEMin;
			ptDamage->nColdMax = nEMax;
			ptDamage->nColdLength = nELen;
			break;
		case 5:
			ptDamage->nPoisonMin = nEMin;
			ptDamage->nPoisonMax = nEMax;
			ptDamage->nPoisonLength = nELen;
			break;
		case 6:
			ptDamage->nLifeMin = nEMin;
			ptDamage->nLifeMax = nEMax;
			break;
		case 7:
			ptDamage->nManaMin = nEMin;
			ptDamage->nManaMax = nEMax;
			break;
		case 8:
			ptDamage->nStaminaMin = nEMin;
			ptDamage->nStaminaMax = nEMax;
			break;
		case 9:
			ptDamage->nStunLength = nELen;
			break;
		case 11:
			ptDamage->nBurnMin = nEMin;
			ptDamage->nBurnMax = nEMax;
			ptDamage->nBurnLength = nELen;
			break;
		}
	}
	if (nSource != 0)
	{
		UnitApplyPrimaryWeaponSwap(hUnit, TRUE);
		MissileAddElemStats(ptDamage, hUnit, 8);
		MissileScaleElemDamage(ptDamage, nSource);
		UnitApplyEquipStatSwap(hUnit, TRUE);
	}
	else if (nSourceMissile != 0 && hSource != NULL)
	{
		MissileAddElemStats(ptDamage, hSource, 0);
		MissileScaleElemDamage(ptDamage, nSourceMissile);
	}
}

static BOOL __fastcall MissileTestDeadly(HUNIT hUnit, HUNIT hWeapon)
{
	int nChance;
	int nRoll;

	nChance = StatsUnitGetValue(hUnit, STATS_PASSIVE_CRITICAL_STRIKE, 0);
	nRoll = SeedRollRange(&hUnit->tSeed, 100);
	if (nRoll < nChance)
		return TRUE;
	nChance = StatsGetTotalValue(hUnit, STATS_ITEM_DEADLYSTRIKE, 0);
	if (nChance != 0)
	{
		nRoll = SeedRollRange(&hUnit->tSeed, 100);
		if (nRoll < nChance)
			return TRUE;
	}
	if (hWeapon != NULL)
	{
		nChance = SkillsGetItemSkillValueAny(hUnit, hWeapon, NULL, 2);
		if (nChance != 0)
		{
			nRoll = SeedRollRange(&hUnit->tSeed, 100);
			if (nRoll < nChance)
				return TRUE;
		}
	}
	return FALSE;
}

static void __fastcall MissileAddElemStats(PTMISSILEDAMAGE ptDamage, HUNIT hUnit, int nShift)
{
	int nLength;

	ptDamage->nFireMin += StatsUnitGetValue(hUnit, STATS_FIREMINDAM, 0) << nShift;
	ptDamage->nFireMax += StatsUnitGetValue(hUnit, STATS_FIREMAXDAM, 0) << nShift;
	ptDamage->nLightMin += StatsUnitGetValue(hUnit, STATS_LIGHTMINDAM, 0) << nShift;
	ptDamage->nLightMax += StatsUnitGetValue(hUnit, STATS_LIGHTMAXDAM, 0) << nShift;
	ptDamage->nMagicMin += StatsUnitGetValue(hUnit, STATS_MAGICMINDAM, 0) << nShift;
	ptDamage->nMagicMax += StatsUnitGetValue(hUnit, STATS_MAGICMAXDAM, 0) << nShift;
	ptDamage->nColdMin += StatsUnitGetValue(hUnit, STATS_COLDMINDAM, 0) << nShift;
	ptDamage->nColdMax += StatsUnitGetValue(hUnit, STATS_COLDMAXDAM, 0) << nShift;
	ptDamage->nColdLength += StatsUnitGetValue(hUnit, STATS_COLDLENGTH, 0);
	ptDamage->nPoisonMin += StatsUnitGetValue(hUnit, STATS_POISONMINDAM, 0);
	ptDamage->nPoisonMax += StatsUnitGetValue(hUnit, STATS_POISONMAXDAM, 0);
	nLength = StatsUnitGetValue(hUnit, STATS_SKILL_POISON_OVERRIDE_LENGTH, 0);
	if (nLength > 0)
		ptDamage->nPoisonLength += nLength;
	else
	{
		ptDamage->nPoisonLength += StatsUnitGetValue(hUnit, STATS_POISONLENGTH, 0);
		ptDamage->nPoisonCount += StatsUnitGetValue(hUnit, STATS_POISON_COUNT, 0);
	}
	ptDamage->nLifeMin += StatsUnitGetValue(hUnit, STATS_LIFEDRAINMINDAM, 0);
	ptDamage->nManaMin += StatsUnitGetValue(hUnit, STATS_MANADRAINMINDAM, 0);
	ptDamage->nBurnMin += StatsUnitGetValue(hUnit, STATS_BURNINGMIN, 0);
	ptDamage->nBurnMax += StatsUnitGetValue(hUnit, STATS_BURNINGMAX, 0);
	ptDamage->nBurnLength += StatsUnitGetValue(hUnit, STATS_FIRELENGTH, 0);
}

static void __fastcall MissileScaleElemDamage(PTMISSILEDAMAGE ptDamage, int nSource)
{
	if (nSource == 128)
		return;
	ptDamage->nFireMin = ptDamage->nFireMin * nSource / 128;
	ptDamage->nFireMax = ptDamage->nFireMax * nSource / 128;
	ptDamage->nLightMin = ptDamage->nLightMin * nSource / 128;
	ptDamage->nLightMax = ptDamage->nLightMax * nSource / 128;
	ptDamage->nMagicMin = ptDamage->nMagicMin * nSource / 128;
	ptDamage->nMagicMax = ptDamage->nMagicMax * nSource / 128;
	ptDamage->nColdMin = ptDamage->nColdMin * nSource / 128;
	ptDamage->nColdMax = ptDamage->nColdMax * nSource / 128;
	ptDamage->nColdLength = ptDamage->nColdLength * nSource / 128;
	ptDamage->nPoisonMin = ptDamage->nPoisonMin * nSource / 128;
	ptDamage->nPoisonMax = ptDamage->nPoisonMax * nSource / 128;
	ptDamage->nPoisonCount = ptDamage->nPoisonCount * nSource / 128;
	ptDamage->nLifeMin = ptDamage->nLifeMin * nSource / 128;
	ptDamage->nManaMin = ptDamage->nManaMin * nSource / 128;
	ptDamage->nBurnMin = ptDamage->nBurnMin * nSource / 128;
	ptDamage->nBurnMax = ptDamage->nBurnMax * nSource / 128;
	ptDamage->nBurnLength = ptDamage->nBurnLength * nSource / 128;
}

static int __fastcall MissileCalcMastery(HUNIT hUnit, int nEType, int nDamage)
{
	int nPercent;

	switch (nEType)
	{
	case 1:
		nPercent = StatsUnitGetValue(hUnit, STATS_PASSIVE_FIRE_MASTERY, 0);
		if (nPercent)
			return UnitCalcPercent(nDamage, nPercent, 100);
		break;
	case 2:
		nPercent = StatsUnitGetValue(hUnit, STATS_PASSIVE_LTNG_MASTERY, 0);
		if (nPercent)
			return UnitCalcPercent(nDamage, nPercent, 100);
		break;
	case 4:
	case 12:
		nPercent = StatsUnitGetValue(hUnit, STATS_PASSIVE_COLD_MASTERY, 0);
		if (nPercent)
			return UnitCalcPercent(nDamage, nPercent, 100);
		break;
	case 5:
		nPercent = StatsUnitGetValue(hUnit, STATS_PASSIVE_POIS_MASTERY, 0);
		if (nPercent)
			return UnitCalcPercent(nDamage, nPercent, 100);
		break;
	}
	return 0;
}

void __stdcall MissileSetDamage(HUNIT hOwner, HUNIT hMissile, PTMISSILEDAMAGE ptDamage, int nLevel)
{
	STATENTRY atEntries[128];
	DWORD dwFlags;
	int nEntries;
	int i;

	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	dwFlags = MissileReadFlags(hMissile);
	if (ptDamage->dwFlags & 1)
		dwFlags |= 1;
	if (ptDamage->dwFlags & 4)
		dwFlags |= 2;
	MissileWriteFlags(hMissile, dwFlags);
	StatsUnitSetValue(hMissile, STATS_LEVEL, nLevel, 0);
	StatsUnitSetValue(hMissile, STATS_MINDAMAGE, ptDamage->nMinDamage, 0);
	StatsUnitSetValue(hMissile, STATS_MAXDAMAGE, ptDamage->nMaxDamage, 0);
	StatsUnitSetValue(hMissile, STATS_FIREMINDAM, ptDamage->nFireMin, 0);
	StatsUnitSetValue(hMissile, STATS_FIREMAXDAM, ptDamage->nFireMax, 0);
	StatsUnitSetValue(hMissile, STATS_FIRELENGTH, ptDamage->nFireLength, 0);
	StatsUnitSetValue(hMissile, STATS_LIGHTMINDAM, ptDamage->nLightMin, 0);
	StatsUnitSetValue(hMissile, STATS_LIGHTMAXDAM, ptDamage->nLightMax, 0);
	StatsUnitSetValue(hMissile, STATS_MAGICMINDAM, ptDamage->nMagicMin, 0);
	StatsUnitSetValue(hMissile, STATS_MAGICMAXDAM, ptDamage->nMagicMax, 0);
	StatsUnitSetValue(hMissile, STATS_COLDMINDAM, ptDamage->nColdMin, 0);
	StatsUnitSetValue(hMissile, STATS_COLDMAXDAM, ptDamage->nColdMax, 0);
	StatsUnitSetValue(hMissile, STATS_COLDLENGTH, ptDamage->nColdLength, 0);
	StatsUnitSetValue(hMissile, STATS_POISONMINDAM, ptDamage->nPoisonMin, 0);
	StatsUnitSetValue(hMissile, STATS_POISONMAXDAM, ptDamage->nPoisonMax, 0);
	StatsUnitSetValue(hMissile, STATS_POISONLENGTH, ptDamage->nPoisonLength, 0);
	StatsUnitSetValue(hMissile, STATS_POISON_COUNT, ptDamage->nPoisonCount, 0);
	StatsUnitSetValue(hMissile, STATS_LIFEDRAINMINDAM, ptDamage->nLifeMin, 0);
	StatsUnitSetValue(hMissile, STATS_LIFEDRAINMAXDAM, ptDamage->nLifeMax, 0);
	StatsUnitSetValue(hMissile, STATS_MANADRAINMINDAM, ptDamage->nManaMin, 0);
	StatsUnitSetValue(hMissile, STATS_MANADRAINMAXDAM, ptDamage->nManaMax, 0);
	StatsUnitSetValue(hMissile, STATS_STAMDRAINMINDAM, ptDamage->nStaminaMin, 0);
	StatsUnitSetValue(hMissile, STATS_STAMDRAINMAXDAM, ptDamage->nStaminaMax, 0);
	StatsUnitSetValue(hMissile, STATS_STUNLENGTH, ptDamage->nStunLength, 0);
	StatsUnitSetValue(hMissile, STATS_BURNINGMIN, ptDamage->nBurnMin, 0);
	StatsUnitSetValue(hMissile, STATS_BURNINGMAX, ptDamage->nBurnMax, 0);
	StatsUnitSetValue(hMissile, STATS_FIRELENGTH, ptDamage->nBurnLength, 0);
	StatsUnitSetValue(hMissile, STATS_ITEM_DEMONDAMAGE_PERCENT, ptDamage->nStat121, 0);
	StatsUnitSetValue(hMissile, STATS_ITEM_UNDEADDAMAGE_PERCENT, ptDamage->nStat122, 0);
	StatsUnitSetValue(hMissile, STATS_ITEM_DAMAGETARGETAC, ptDamage->nStat120, 0);
	StatsUnitSetValue(hMissile, STATS_DAMAGEPERCENT, ptDamage->nStat25, 0);
	if (ptDamage->dwFlags & 256)
		StatsUnitSetValue(hMissile, STATS_SKILL_BYPASS_UNDEAD, 1, 0);
	if (ptDamage->dwFlags & 512)
		StatsUnitSetValue(hMissile, STATS_SKILL_BYPASS_DEMONS, 1, 0);
	if (ptDamage->dwFlags & 1024)
		StatsUnitSetValue(hMissile, STATS_SKILL_BYPASS_BEASTS, 1, 0);
	if (ptDamage->dwFlags & 2)
		StatsUnitSetValue(hMissile, STATS_ITEM_DEADLYSTRIKE, 1, 0);
	if (hOwner != NULL)
	{
		nEntries = StatsUnitGetStatEntries(hOwner, STATS_DAMAGE_VS_MONTYPE, atEntries, 128);
		for (i = 0; i < nEntries; i++)
			StatsUnitSetValue(hMissile, STATS_DAMAGE_VS_MONTYPE, atEntries[i].nValue, atEntries[i].wLayer);
	}
}

static __inline int MissileReadLevelOf(HUNIT hMissile)
{
	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return 0;
	if ((hMissile->uTypeData.hMissileData) != NULL)
		return hMissile->uTypeData.hMissileData->nLevel;
	return 0;
}

int __stdcall MissileCalcMinDamage(HUNIT hMissile, HUNIT hOwner, int nMissile, int nLevel)
{
	PTMISSILESTXT ptRec;
	int nDamage;
	int nPercent;

	if (hMissile != NULL && UnitGetType(hMissile) != UNIT_MISSILE)
		return 0;
	if (nMissile < 0 && hMissile != NULL)
		nMissile = UnitGetClass(hMissile);
	if (nLevel <= 0 && hMissile != NULL)
		nLevel = MissileReadLevelOf(hMissile);
	ptRec = MissilesGetRec(nMissile);
	if (ptRec == NULL)
		return 0;
	nDamage = SkillsCalcLevelSteps(nLevel, ptRec->MinLevDam) + ptRec->nMinDamage;
	if (ptRec->DmgSymPerCalc != -1)
	{
		nPercent = MissileCalcMissFormula(hMissile, hOwner, ptRec->DmgSymPerCalc, nMissile, nLevel);
		if (nPercent)
			nDamage += UnitCalcPercent(nDamage, nPercent, 100);
	}
	return nDamage << ptRec->HitShift;
}

int __stdcall MissileCalcMaxDamage(HUNIT hMissile, HUNIT hOwner, int nMissile, int nLevel)
{
	PTMISSILESTXT ptRec;
	int nDamage;
	int nPercent;

	if (hMissile != NULL && UnitGetType(hMissile) != UNIT_MISSILE)
		return 0;
	if (nMissile < 0 && hMissile != NULL)
		nMissile = UnitGetClass(hMissile);
	if (nLevel <= 0 && hMissile != NULL)
		nLevel = MissileReadLevelOf(hMissile);
	ptRec = MissilesGetRec(nMissile);
	if (ptRec == NULL)
		return 0;
	nDamage = SkillsCalcLevelSteps(nLevel, ptRec->MaxLevDam) + ptRec->nMaxDamage;
	if (ptRec->DmgSymPerCalc != -1)
	{
		nPercent = MissileCalcMissFormula(hMissile, hOwner, ptRec->DmgSymPerCalc, nMissile, nLevel);
		if (nPercent)
			nDamage += UnitCalcPercent(nDamage, nPercent, 100);
	}
	return nDamage << ptRec->HitShift;
}

BYTE __stdcall MissileGetElemType(int nMissile)
{
	PTMISSILESTXT ptRec;

	ptRec = MissilesGetRec(nMissile);
	if (ptRec == NULL)
		return 0;
	return ptRec->EType;
}

int __stdcall MissileCalcEMin(HUNIT hMissile, HUNIT hOwner, int nMissile, int nLevel)
{
	PTMISSILESTXT ptRec;
	int nDamage;
	int nPercent;

	if (hMissile != NULL && UnitGetType(hMissile) != UNIT_MISSILE)
		return 0;
	if (nMissile < 0 && hMissile != NULL)
		nMissile = UnitGetClass(hMissile);
	if (nLevel <= 0 && hMissile != NULL)
		nLevel = MissileReadLevelOf(hMissile);
	ptRec = MissilesGetRec(nMissile);
	if (ptRec == NULL)
		return 0;
	nDamage = SkillsCalcLevelSteps(nLevel, ptRec->MinELev) + ptRec->EMin;
	if (ptRec->EDmgSymPerCalc != -1)
	{
		nPercent = MissileCalcMissFormula(hMissile, hOwner, ptRec->EDmgSymPerCalc, nMissile, nLevel);
		if (nPercent)
			nDamage += UnitCalcPercent(nDamage, nPercent, 100);
	}
	return nDamage << ptRec->HitShift;
}

int __stdcall MissileCalcEMax(HUNIT hMissile, HUNIT hOwner, int nMissile, int nLevel)
{
	PTMISSILESTXT ptRec;
	int nDamage;
	int nPercent;

	if (hMissile != NULL && UnitGetType(hMissile) != UNIT_MISSILE)
		return 0;
	if (nMissile < 0 && hMissile != NULL)
		nMissile = UnitGetClass(hMissile);
	if (nLevel <= 0 && hMissile != NULL)
		nLevel = MissileReadLevelOf(hMissile);
	ptRec = MissilesGetRec(nMissile);
	if (ptRec == NULL)
		return 0;
	nDamage = SkillsCalcLevelSteps(nLevel, ptRec->MaxELev) + ptRec->EMax;
	if (ptRec->EDmgSymPerCalc != -1)
	{
		nPercent = MissileCalcMissFormula(hMissile, hOwner, ptRec->EDmgSymPerCalc, nMissile, nLevel);
		if (nPercent)
			nDamage += UnitCalcPercent(nDamage, nPercent, 100);
	}
	return nDamage << ptRec->HitShift;
}

int __stdcall MissileGetELevLen(HUNIT hMissile, HUNIT hOwner, int nMissile, int nLevel)
{
	PTMISSILESTXT ptRec;

	ptRec = MissilesGetRec(nMissile);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return ptRec->ELen;
	return ptRec->ELen + UnitCalcLenSteps(nLevel, ptRec->ELevLen);
}

int __stdcall MissileCalcFormulaValue(HUNIT hMissile, HUNIT hOwner, BYTE bValue, int nMissile, int nLevel)
{
	PTMISSILESTXT ptRec;

	if (hMissile != NULL && UnitGetType(hMissile) != UNIT_MISSILE)
		return 0;
	ptRec = MissilesGetRec(nMissile);
	if (ptRec == NULL)
		return 0;
	switch (bValue)
	{
	case 0:
		return ptRec->Param[0];
	case 1:
		return ptRec->Param[1];
	case 2:
		return ptRec->Param[2];
	case 3:
		return ptRec->Param[3];
	case 4:
		return ptRec->Param[4];
	case 5:
		return ptRec->CltParam[0];
	case 6:
		return ptRec->CltParam[1];
	case 7:
		return ptRec->CltParam[2];
	case 8:
		return ptRec->CltParam[3];
	case 9:
		return ptRec->CltParam[4];
	case 10:
		return ptRec->sHitPar[0];
	case 11:
		return ptRec->sHitPar[1];
	case 12:
		return ptRec->sHitPar[2];
	case 13:
		return ptRec->cHitPar[0];
	case 14:
		return ptRec->cHitPar[1];
	case 15:
		return ptRec->cHitPar[2];
	case 16:
		return ptRec->dParam[0];
	case 17:
		return ptRec->dParam[1];
	case 18:
		return nLevel;
	case 19:
		return MissileCalcEMin(hMissile, hOwner, nMissile, nLevel) >> 8;
	case 20:
		return MissileCalcEMax(hMissile, hOwner, nMissile, nLevel) >> 8;
	case 21:
		return MissileGetELevLen(hMissile, hOwner, nMissile, nLevel);
	case 22:
		return MissileCalcEMin(hMissile, hOwner, nMissile, nLevel);
	case 23:
		return MissileCalcEMax(hMissile, hOwner, nMissile, nLevel);
	case 24:
		return MissileCalcMinDamage(hMissile, hOwner, nMissile, nLevel) >> 8;
	case 25:
		return MissileCalcMaxDamage(hMissile, hOwner, nMissile, nLevel) >> 8;
	case 26:
		return MissileCalcMinDamage(hMissile, hOwner, nMissile, nLevel);
	case 27:
		return MissileCalcMaxDamage(hMissile, hOwner, nMissile, nLevel);
	case 28:
		return ptRec->LevRange * nLevel + ptRec->nRange;
	case 29:
		return ptRec->Param[0] + (nLevel - 1) * ptRec->Param[1];
	case 30:
		return SkillsCalcCurveValue(nLevel, ptRec->Param[0], ptRec->Param[1]);
	case 31:
		return ptRec->Param[2] + (nLevel - 1) * ptRec->Param[3];
	case 32:
		return SkillsCalcCurveValue(nLevel, ptRec->Param[2], ptRec->Param[3]);
	case 33:
		return ptRec->CltParam[0] + (nLevel - 1) * ptRec->CltParam[1];
	case 34:
		return SkillsCalcCurveValue(nLevel, ptRec->CltParam[0], ptRec->CltParam[1]);
	case 35:
		return ptRec->CltParam[2] + (nLevel - 1) * ptRec->CltParam[3];
	case 36:
		return SkillsCalcCurveValue(nLevel, ptRec->CltParam[2], ptRec->CltParam[3]);
	case 37:
		return ptRec->sHitPar[0] + (nLevel - 1) * ptRec->sHitPar[1];
	case 38:
		return SkillsCalcCurveValue(nLevel, ptRec->sHitPar[0], ptRec->sHitPar[1]);
	case 39:
		return ptRec->cHitPar[0] + (nLevel - 1) * ptRec->cHitPar[1];
	case 40:
		return SkillsCalcCurveValue(nLevel, ptRec->cHitPar[0], ptRec->cHitPar[1]);
	case 41:
		return ptRec->dParam[0] + (nLevel - 1) * ptRec->dParam[1];
	case 42:
		return SkillsCalcCurveValue(nLevel, ptRec->dParam[0], ptRec->dParam[1]);
	}
	return 0;
}

struct MISSILEFORMULA
{
	HUNIT hMissile;
	HUNIT hOwner;
	int nMissile;
	int nLevel;
};

int __fastcall MissileFormulaValue(int nValue, void *pUser)
{
	MISSILEFORMULA *ptFormula;

	ptFormula = (MISSILEFORMULA *)pUser;
	if (ptFormula == NULL)
		return 0;
	return MissileCalcFormulaValue(ptFormula->hMissile, ptFormula->hOwner, nValue, ptFormula->nMissile, ptFormula->nLevel);
}

static int __fastcall MissileFormulaMin(int nA, int nB, int nUnused, void *pUser)
{
	return nA < nB ? nA : nB;
}

static int __fastcall MissileFormulaMax(int nA, int nB, int nUnused, void *pUser)
{
	return nA > nB ? nA : nB;
}

static int __fastcall MissileFormulaRandom(int nLow, int nHigh, int nUnused, void *pUser)
{
	HUNIT hUnit;

	hUnit = (HUNIT)pUser;
	if (hUnit == NULL)
		return 0;
	return SeedRollBetween(&hUnit->tSeed, nLow, nHigh);
}

static int __fastcall MissileFormulaSkill(int nSkill, int nValue, int nUnused, void *pUser)
{
	MISSILEFORMULA *ptFormula;
	PTSKILL ptSkill;
	int nLevel;

	ptFormula = (MISSILEFORMULA *)pUser;
	if (ptFormula == NULL)
		return 0;
	nLevel = 0;
	if (ptFormula->hOwner != NULL)
	{
		ptSkill = SkillsFindByKeyAnyItem(ptFormula->hOwner, nSkill);
		if (ptSkill != NULL)
			nLevel = SkillsCalcNodeLevel(ptFormula->hOwner, ptSkill, TRUE);
	}
	return SkillsCalcFormulaValue(ptFormula->hOwner, nValue, nSkill, nLevel);
}

static FORMULAFUNCTION satMissileFormulaFunctions[4] =
	{
		{MissileFormulaMin, 2},
		{MissileFormulaMax, 2},
		{MissileFormulaRandom, 2},
		{MissileFormulaSkill, 2},
};
static int sgnMissileFormulaFunctions = 4;

int __stdcall MissileCalcMissFormula(HUNIT hMissile, HUNIT hOwner, int nCalc, int nMissile, int nLevel)
{
	MISSILEFORMULA tFormula;

	if (hMissile != NULL)
	{
		if (UnitGetType(hMissile) != UNIT_MISSILE)
			return 0;
		if (nMissile < 0)
			nMissile = UnitGetClass(hMissile);
		if (nLevel < 0)
			nLevel = MissileReadLevel(hMissile);
	}
	if (sgptDataTables->tMissilesCode.pbCode == NULL)
		return 0;
	if (nCalc >= (DWORD)sgptDataTables->tMissilesCode.nUsed)
		return 0;
	tFormula.hMissile = hMissile;
	tFormula.hOwner = hOwner;
	tFormula.nMissile = nMissile;
	tFormula.nLevel = nLevel;
	return FogFormulaEval(sgptDataTables->tMissilesCode.pbCode + nCalc, sgptDataTables->tMissilesCode.nUsed - nCalc, MissileFormulaValue, satMissileFormulaFunctions, sgnMissileFormulaFunctions, &tFormula);
}
