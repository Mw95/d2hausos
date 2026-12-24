/* The statement logic of the functions from ITEMSModsPropAddRolled to ITEMSModsApplyPropertyRow, ITEMSModsSetBaseStats, ITEMSModsApplyChargedSkill, ITEMSModsApplySkill, ITEMSModsApplyElementSkills, ITEMSModsApplyClassSkills, ITEMSModsApply, ITEMSModsApplySetBonuses, ITEMSModsPropSetCharges, ITEMSModsApplyMinMax, ITEMSModsApplyMinMaxLength and ITEMSModsApplyDamagePercents follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\ITEMS\\ItemMods.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "../DATATBLS/DataTbls.h"
#include "../DRLG/DrlgSeed.h"
#include "../UNITS/UnitsLocal.h"

typedef int (__fastcall *PFNITEMMOD)(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent);

struct ITEMMODCALL
{
	PFNITEMMOD pfnFunction;
	int nStatId;
};
typedef struct ITEMMODCALL ITEMMODCALL;

typedef int (__fastcall *PFNPROPERTY)(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent);

#define MAX_MAGICITEM_PROPERTIES	3
#define MAX_UNIQUE_ITEM_PROPERTIES	12
#define MAX_GEMITEM_PROPERTIES		3
#define ITEM_BYTIME_VAL_BITS		10

__inline int __fastcall PropertiesGetNum(void)
{
	return sgptDataTables->nNumProperties;
}

static __inline int ITEMSModsGetMaxSkillLevel(int nSkill)
{
	int nMaxLevel;

	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return 20;
	nMaxLevel = sgptDataTables->ptSkillsTxt[nSkill].maxlvl;
	return nMaxLevel > 0 ? nMaxLevel : 20;
}

static int __fastcall ITEMSModsMax(int nA, int nB)
{
	return nA > nB ? nA : nB;
}

static int __fastcall ITEMSModsMin(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

static __inline int ITEMSModsClamp(int nValue, int nLow, int nHigh)
{
	return ITEMSModsMin(ITEMSModsMax(nValue, nLow), nHigh);
}

static __inline void ITEMSModsScaleValue(int nStatId, int *pnValue)
{
	switch (nStatId)
	{
	case STATS_HITPOINTS:
	case STATS_MAXHP:
	case STATS_MANA:
	case STATS_MAXMANA:
	case STATS_STAMINA:
	case STATS_MAXSTAMINA:
		*pnValue <<= 8;
	case STATS_POISONMINDAM:
	case STATS_POISONMAXDAM:
		return;
	case STATS_ITEM_HP_PERLEVEL:
		*pnValue <<= 8;
		break;
	case STATS_ITEM_MANA_PERLEVEL:
		*pnValue <<= 8;
		break;
	}
}

static __inline int ITEMSModsRoll(HUNIT hItem, int nMin, int nMax)
{
	int nRange;
	int nHeld;

	if (nMin == nMax)
		return nMin;
	if (nMax < nMin)
	{
		nHeld = nMax;
		nMax = nMin;
		nMin = nHeld;
	}
	if (ITEMSDataGetVersion(hItem) >= 1)
		nRange = nMax - nMin + 1;
	else
		nRange = nMax - nMin;
	return SeedRand(ITEMSGetItemSeed(hItem), nRange) + nMin;
}

static __inline PTITEMMODTXT ITEMSModsGetMagicProperty(PTMAGICAFFIXTXT ptMods, DWORD nMod)
{
#line 121
	D2ASSERT(ptMods);
#line 122
	D2ASSERT(nMod < MAX_MAGICITEM_PROPERTIES && nMod >= 0);
	return &ptMods->mod[nMod];
}

static __inline PTITEMMODTXT ITEMSModsGetQualityProperty(PTQUALITYITEMSTXT ptMods, DWORD nMod)
{
#line 129
	D2ASSERT(nMod < MAX_UNIQUE_ITEM_PROPERTIES && nMod >= 0);
	return &ptMods->mod[nMod];
}

extern const DWORD scnGemProperties = 3;
static __inline PTITEMMODTXT ITEMSModsGetGemProperty(PTGEMSTXT ptMods, DWORD nMod, DWORD nType)
{
	PTITEMMODTXT aptGemProperties[scnGemProperties];
	DWORD nNumGemProperties;

	aptGemProperties[0] = ptMods->weaponmod;
	aptGemProperties[1] = ptMods->helmmod;
	aptGemProperties[2] = ptMods->shieldmod;
	nNumGemProperties = scnGemProperties;
#line 143
	D2ASSERT(nType < nNumGemProperties);
#line 144
	D2ASSERT(nMod < MAX_GEMITEM_PROPERTIES && nMod >= 0);
	return &aptGemProperties[nType][nMod];
}

static __inline PTITEMMODTXT ITEMSModsGetProperty(int eMods, void *pMods, DWORD nMod, DWORD nType)
{
	switch (eMods)
	{
	case 0:
		return ITEMSModsGetMagicProperty((PTMAGICAFFIXTXT)pMods, nMod);
	case 1:
		return ITEMSModsGetQualityProperty((PTQUALITYITEMSTXT)pMods, nMod);
	case 2:
		return ITEMSModsGetGemProperty((PTGEMSTXT)pMods, nMod, nType);
	case 3:
	case 4:
		return NULL;
	case 5:
		return ITEMSModsGetGemProperty((PTGEMSTXT)pMods, nMod, nType);
	case 6:
	case 7:
		return (PTITEMMODTXT)pMods;
	default:
#line 175
		D2ASSERT(0);
		return NULL;
	}
}

void __stdcall ITEMSDecodeSkillTab(int nValue, int *pePlayer, int *pnTab, int *pnLevel)
{
	int nTab;

#line 426
	D2ASSERT(pePlayer && pnTab && pnLevel);
	nTab = nValue & 31;
	*pePlayer = nTab / 3;
	*pnTab = nTab % 3;
	*pnLevel = (nValue >> 5) & 31;
}

int __stdcall ITEMSEncodeSkillTab(int ePlayer, int nTab, int nLevel)
{
	return (nLevel << 5) + ePlayer * 3 + nTab;
}

static PTSTATLIST __fastcall ITEMSModsGetStatList(HUNIT hOwner, HUNIT hItem, DWORD nState, DWORD nFlag)
{
	PTSTATLIST hStatsList;

	if (hOwner != NULL)
	{
		hStatsList = StatsGetListWithStateOrFlag(hOwner, nState, nFlag);
		if (hStatsList == NULL)
		{
			hStatsList = StatsAllocList(UnitReadPool(hOwner), nFlag, 0, 4, UnitGetId(hOwner));
			StatsUnitLinkList(hOwner, hStatsList, TRUE);
			StatsSetListState(hStatsList, nState);
		}
	}
	else
	{
		hStatsList = StatsGetListWithStateOrFlag(hItem, nState, nFlag);
		if (hStatsList == NULL)
		{
			hStatsList = StatsAllocList(UnitReadPool(hItem), nFlag, 0, 4, UnitGetId(hItem));
			StatsUnitLinkList(hItem, hStatsList, TRUE);
			StatsSetListState(hStatsList, nState);
		}
	}
#line 513
	D2ASSERT(hStatsList);
	return hStatsList;
}

static void __fastcall ITEMSModsSetBaseStats(HUNIT hItem, int nStatId)
{
	PTITEMSTXT ptItemStats;
	int nItemIndex;
	int nValue;

	ptItemStats = ItemTblsFindItemByCode(ITEMSGetTypeCode(hItem), &nItemIndex);
	if (ptItemStats == NULL)
		return;
	switch (nStatId)
	{
	case STATS_ITEM_ARMOR_PERCENT:
	case STATS_ARMORCLASS:
		if (ITEMSIsA(hItem, ITEMTYPE_ARMOR) && ptItemStats->maxac != 0)
		{
			nValue = StatsUnitGetBaseValue(hItem, STATS_ARMORCLASS, 0) + 1;
			if (nValue <= ptItemStats->maxac)
				nValue = ptItemStats->maxac + 1;
			StatsUnitSetValue(hItem, STATS_ARMORCLASS, nValue, 0);
		}
		break;
	case STATS_ITEM_MAXDAMAGE_PERCENT:
	case STATS_MAXDAMAGE:
		if (ITEMSIsA(hItem, ITEMTYPE_WEAPON))
		{
			if (ptItemStats->maxdam)
				StatsUnitSetValue(hItem, STATS_MAXDAMAGE, ptItemStats->maxdam, 0);
			if (ptItemStats->bTwoHandMaxDam)
				StatsUnitSetValue(hItem, STATS_SECONDARY_MAXDAMAGE, ptItemStats->bTwoHandMaxDam, 0);
			if (ITEMSGetTypeThrowable(hItem) && ptItemStats->maxmisdam)
				StatsUnitSetValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, ptItemStats->maxmisdam, 0);
		}
		break;
	case STATS_ITEM_MINDAMAGE_PERCENT:
	case STATS_MINDAMAGE:
		if (ITEMSIsA(hItem, ITEMTYPE_WEAPON))
		{
			if (ptItemStats->mindam)
				StatsUnitSetValue(hItem, STATS_MINDAMAGE, ptItemStats->mindam, 0);
			if (ptItemStats->bTwoHandMinDam)
				StatsUnitSetValue(hItem, STATS_SECONDARY_MINDAMAGE, ptItemStats->bTwoHandMinDam, 0);
			if (ITEMSGetTypeThrowable(hItem) && ptItemStats->minmisdam)
				StatsUnitSetValue(hItem, STATS_ITEM_THROW_MINDAMAGE, ptItemStats->minmisdam, 0);
		}
		break;
	}
}

static __inline BOOL ITEMSModsIsPercentStat(int nStatId)
{
	return nStatId >= 16 && nStatId <= 18;
}

static int __fastcall ITEMSModsApplyStat(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, BOOL fAbs, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;
	PTSTATLIST hStatsList;

	if (fAbs)
		nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
	else
		nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
	if (fAbs || eMods == 1)
		ITEMSModsSetBaseStats(hItem, nStatId);
	if (nValue == 0)
		return 0;
	ITEMSModsScaleValue(nStatId, &nValue);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 669
	D2ASSERT(hStatsList);
	if (fRemove)
	{
		nValue = StatsListGetValueA(hStatsList, nStatId, 0);
		nValue = -nValue;
	}
	StatsListAddValue(hStatsList, nStatId, nValue, 0);
	if (nStatId == STATS_POISONMAXDAM)
		StatsListAddValue(hStatsList, STATS_POISON_COUNT, 1, 0);
	return 1;
}

static int __fastcall ITEMSModsApplyValue(int eMods, HUNIT hOwner, HUNIT hItem, int nValue, int nStatId, BOOL fRemove, BOOL fAbs, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTSTATLIST hStatsList;

	if (fAbs || eMods == 1)
		ITEMSModsSetBaseStats(hItem, nStatId);
	if (nValue == 0)
		return 0;
	ITEMSModsScaleValue(nStatId, &nValue);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 709
	D2ASSERT(hStatsList);
	if (fRemove)
	{
		nValue = StatsListGetValueA(hStatsList, nStatId, 0);
		nValue = -nValue;
	}
	StatsListAddValue(hStatsList, nStatId, nValue, 0);
	return 1;
}

static int __fastcall ITEMSModsApplyValueSigned(int eMods, HUNIT hOwner, HUNIT hItem, int nValue, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	return ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, nStatId, fRemove, FALSE, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsApplyValueAbs(int eMods, HUNIT hOwner, HUNIT hItem, int nValue, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	return ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, nStatId, fRemove, TRUE, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsApplyParam(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;
	PTSTATLIST hStatsList;

#line 738
	D2ASSERT(ptProperty);
	nValue = ptProperty->param;
	if (nValue == 0)
		return 0;
	if (ITEMSModsIsPercentStat(nStatId) || eMods == 1)
		ITEMSModsSetBaseStats(hItem, nStatId);
	ITEMSModsScaleValue(nStatId, &nValue);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 752
	D2ASSERT(hStatsList);
	if (fRemove)
	{
		nValue = StatsListGetValueA(hStatsList, nStatId, 0);
		nValue = -nValue;
	}
	StatsListAddValue(hStatsList, nStatId, nValue, 0);
	return 1;
}

static int __fastcall ITEMSModsApplyStatSigned(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	return ITEMSModsApplyStat(eMods, hOwner, hItem, ptProperty, nStatId, fRemove, FALSE, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsApplySockets(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
#line 786
	D2ASSERT(ptProperty);
	ITEMSDataSetFlags(hItem, ITEMFLAG_SOCKETED, TRUE);
	ITEMSSetGemSockets(hItem, ptProperty->param);
	return 1;
}

static int __fastcall ITEMSModsApplyIndestructible(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	HUNIT hTarget;

	hTarget = UnitGetType(hParent) == UNIT_ITEM ? hParent : hItem;
	StatsUnitSetValue(hTarget, STATS_MAXDURABILITY, 0, 0);
	StatsUnitSetValue(hTarget, STATS_DURABILITY, 0, 0);
	return 1;
}

static int __fastcall ITEMSModsApplyStatAbs(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	return ITEMSModsApplyStat(eMods, hOwner, hItem, ptProperty, nStatId, fRemove, TRUE, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsApplyResists(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;

	if (ITEMSDataGetVersion(hItem) >= 1)
	{
#line 841
		D2ASSERT(ptProperty);
		nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, STATS_FIRERESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, STATS_LIGHTRESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, STATS_COLDRESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, STATS_POISONRESIST, fRemove, nState, nFlag, hParent);
	}
	else
	{
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, ptProperty, STATS_FIRERESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, ptProperty, STATS_LIGHTRESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, ptProperty, STATS_COLDRESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, ptProperty, STATS_POISONRESIST, fRemove, nState, nFlag, hParent);
	}
	return nStatId;
}

static int __fastcall ITEMSModsApplyMaxResists(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;

	if (ITEMSDataGetVersion(hItem) >= 1)
	{
#line 868
		D2ASSERT(ptProperty);
		nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, STATS_MAXFIRERESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, STATS_MAXLIGHTRESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, STATS_MAXCOLDRESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, STATS_MAXPOISONRESIST, fRemove, nState, nFlag, hParent);
	}
	else
	{
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, ptProperty, STATS_MAXFIRERESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, ptProperty, STATS_MAXLIGHTRESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, ptProperty, STATS_MAXCOLDRESIST, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, ptProperty, STATS_MAXPOISONRESIST, fRemove, nState, nFlag, hParent);
	}
	return nStatId;
}

static __inline BOOL ITEMSModsTestOneHandMin(HUNIT hItem, PTITEMSTXT ptItemStats)
{
	return !ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ptItemStats->mindam || !ptItemStats->bTwoHandMinDam;
}

static __inline BOOL ITEMSModsTestTwoHandMin(HUNIT hItem, PTITEMSTXT ptItemStats)
{
	return !ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ptItemStats->bTwoHandMinDam || !ptItemStats->mindam;
}

PTITEMSTXT ITEMSModsGetItemRow(HUNIT hOwner, HUNIT hItem);

static int __fastcall ITEMSModsApplyMinDamage(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;
	PTITEMSTXT ptItemStats;

#line 891
	D2ASSERT(ptProperty);
	nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
	ptItemStats = ITEMSModsGetItemRow(hOwner, hItem);
	if (ITEMSModsTestOneHandMin(hItem, ptItemStats))
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, STATS_MINDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
	if (ITEMSModsTestTwoHandMin(hItem, ptItemStats))
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, STATS_SECONDARY_MINDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
	if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ITEMSGetTypeThrowable(hItem))
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, STATS_ITEM_THROW_MINDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
	return 1;
}

static __inline BOOL ITEMSModsTestOneHandMax(HUNIT hItem, PTITEMSTXT ptItemStats)
{
	return !ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ptItemStats->maxdam || !ptItemStats->bTwoHandMaxDam;
}

static __inline BOOL ITEMSModsTestTwoHandMax(HUNIT hItem, PTITEMSTXT ptItemStats)
{
	return !ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ptItemStats->bTwoHandMaxDam || !ptItemStats->mindam;
}

static int __fastcall ITEMSModsApplyMaxDamage(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;
	PTITEMSTXT ptItemStats;

#line 919
	D2ASSERT(ptProperty);
	nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
	ptItemStats = ITEMSModsGetItemRow(hOwner, hItem);
	if (ITEMSModsTestOneHandMax(hItem, ptItemStats))
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, STATS_MAXDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
	if (ITEMSModsTestTwoHandMax(hItem, ptItemStats))
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, STATS_SECONDARY_MAXDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
	if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ITEMSGetTypeThrowable(hItem))
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, STATS_ITEM_THROW_MAXDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
	return 1;
}

static __inline BOOL ITEMSModsTestDamageUnchanged(HUNIT hItem, int nMaxDamage, int nPercent)
{
	int nAdded;

	nAdded = nMaxDamage * nPercent / 100;
	return ITEMSIsA(hItem, ITEMTYPE_WEAPON) && nAdded + nMaxDamage <= nMaxDamage;
}

static int __fastcall ITEMSModsApplyDamagePercents(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;
	PTITEMSTXT ptItemStats;
	int nMaxDamage;

	if (ITEMSDataGetVersion(hItem) >= 1)
	{
#line 949
		D2ASSERT(ptProperty);
		nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
		ptItemStats = ITEMSModsGetItemRow(hOwner, hItem);
#line 960
		D2ASSERT(ptItemStats);
		nMaxDamage = ITEMSModsMax(ptItemStats->bTwoHandMaxDam, ptItemStats->maxdam);
		if (ITEMSModsTestDamageUnchanged(hItem, nMaxDamage, nValue))
		{
			if (ptItemStats->mindam)
				ITEMSModsApplyValue(eMods, hOwner, hItem, 1, STATS_MAXDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
			if (ptItemStats->bTwoHandMinDam)
				ITEMSModsApplyValue(eMods, hOwner, hItem, 1, STATS_SECONDARY_MAXDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
			if (ITEMSGetTypeThrowable(hItem))
				ITEMSModsApplyValue(eMods, hOwner, hItem, 1, STATS_ITEM_THROW_MAXDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
		}
		else
		{
			ITEMSModsApplyValueAbs(eMods, hOwner, hItem, nValue, STATS_ITEM_MAXDAMAGE_PERCENT, fRemove, nState, nFlag, hParent);
			ITEMSModsApplyValueAbs(eMods, hOwner, hItem, nValue, STATS_ITEM_MINDAMAGE_PERCENT, fRemove, nState, nFlag, hParent);
		}
	}
	else
	{
		ITEMSModsApplyStatAbs(eMods, hOwner, hItem, ptProperty, STATS_ITEM_MAXDAMAGE_PERCENT, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatAbs(eMods, hOwner, hItem, ptProperty, STATS_ITEM_MINDAMAGE_PERCENT, fRemove, nState, nFlag, hParent);
	}
	return nStatId;
}

static int __fastcall ITEMSModsApplyAllSkills(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	ITEMSModsApplyStat(eMods, hOwner, hItem, ptProperty, STATS_ITEM_ALLSKILLS, fRemove, FALSE, nState, nFlag, hParent);
	return nStatId;
}

static int __fastcall ITEMSModsApplyChargedSkill(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nSkill;
	int nReqLevel;
	int nStep;
	int nLevel;
	int nMaxCharges;
	int nCharges;
	PTSTATLIST hStatsList;

	if (ptProperty == NULL)
		return 0;
	nSkill = ptProperty->param;
	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills || SkillsGetRec(nSkill) == NULL)
		return 0;
	nLevel = ptProperty->nModMax;
	if (nLevel == 0)
	{
		nLevel = (ITEMSGetLevelId(hItem) - SkillsGetTypeReqLevel(nSkill)) / 4 + 1;
		nLevel = ITEMSModsClamp(nLevel, 1, ITEMSModsGetMaxSkillLevel(nSkill));
	}
	else if (nLevel < 0)
	{
		nReqLevel = SkillsGetTypeReqLevel(nSkill);
		nStep = 99 - nReqLevel;
		if (nStep < 1)
			nStep = 1;
		nStep = -(nStep / nLevel);
		if (nStep < 1)
			nStep = 1;
		nLevel = (ITEMSGetLevelId(hItem) - nReqLevel) / nStep;
		if (nLevel <= 0)
			nLevel = 1;
	}
	nMaxCharges = ptProperty->nModMin;
	if (nMaxCharges == 0)
		nMaxCharges = 5;
	else if (nMaxCharges < 0)
	{
		nMaxCharges = -nMaxCharges;
		nMaxCharges += nMaxCharges * nLevel / 8;
	}
	nMaxCharges = ITEMSModsClamp(nMaxCharges, 1, 255);
	nCharges = SeedRand(ITEMSGetItemSeed(hItem), nMaxCharges - nMaxCharges / 8) + nMaxCharges / 8 + 1;
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	StatsListSetValueB(hStatsList, nStatId, (nCharges & 255) + (nMaxCharges << 8), (nSkill << sgptDataTables->nStuffBits) + (nLevel & sgptDataTables->nStuffMask));
	return 1;
}

static int __fastcall ITEMSModsApplyByTime(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nPeriod;
	int nMin;
	int nMax;
	PTSTATLIST hStatsList;

#line 1092
	D2ASSERT(ptProperty->nModMin <= ptProperty->nModMax);
	nPeriod = ptProperty->param;
	nMin = ptProperty->nModMin + 256;
	nMax = ptProperty->nModMax + 256;
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 1098
	D2ASSERT(hStatsList);
#line 1100
	D2ASSERT(nPeriod >= 0 && nPeriod <= 3);
#line 1101
	D2ASSERT(nMin >= 0 && nMin < (1 << ITEM_BYTIME_VAL_BITS));
#line 1102
	D2ASSERT(nMax >= 0 && nMax < (1 << ITEM_BYTIME_VAL_BITS));
	StatsListSetValueB(hStatsList, nStatId, nPeriod + (((nMax << ITEM_BYTIME_VAL_BITS) + nMin) << 2), 0);
	return 1;
}

static int __fastcall ITEMSModsApplyMinMax(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nMin;
	int nMax;
	int nMaxStatId;
	PTITEMSTXT ptItemStats;
	PTSTATLIST hStatsList;

	nMin = ptProperty->nModMin;
	nMax = ptProperty->nModMax;
	nMaxStatId = nStatId + 1;
	ITEMSModsScaleValue(nStatId, &nMin);
	ITEMSModsScaleValue(nMaxStatId, &nMax);
	if (nStatId == STATS_MINDAMAGE)
	{
		ptItemStats = ITEMSModsGetItemRow(hOwner, hItem);
		if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ptItemStats->maxdam || !ptItemStats->bTwoHandMaxDam)
		{
			ITEMSModsApplyValue(eMods, hOwner, hItem, nMin, STATS_MINDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
			ITEMSModsApplyValue(eMods, hOwner, hItem, nMax, STATS_MAXDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
		}
		if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ptItemStats->bTwoHandMaxDam || !ptItemStats->mindam)
		{
			ITEMSModsApplyValue(eMods, hOwner, hItem, nMin, STATS_SECONDARY_MINDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
			ITEMSModsApplyValue(eMods, hOwner, hItem, nMax, STATS_SECONDARY_MAXDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
		}
		if (ITEMSGetTypeThrowable(hItem))
		{
			ITEMSModsApplyValue(eMods, hOwner, hItem, nMin, STATS_ITEM_THROW_MINDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
			ITEMSModsApplyValue(eMods, hOwner, hItem, nMax, STATS_ITEM_THROW_MAXDAMAGE, fRemove, FALSE, nState, nFlag, hParent);
		}
	}
	else
	{
		hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 1157
		D2ASSERT(hStatsList);
		if (fRemove)
		{
			nMin = -(int)StatsListGetValueA(hStatsList, nStatId, 0);
			nMax = -(int)StatsListGetValueA(hStatsList, nMaxStatId, 0);
		}
		StatsListAddValue(hStatsList, nStatId, nMin, 0);
		StatsListAddValue(hStatsList, nMaxStatId, nMax, 0);
		if (nStatId == STATS_POISONMINDAM)
			StatsListAddValue(hStatsList, STATS_POISON_COUNT, 1, 0);
	}
	return 1;
}

static int __fastcall ITEMSModsApplyMinMaxLength(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nMin;
	int nMax;
	int nLength;
	int nMaxStatId;
	int nLenStatId;
	PTSTATLIST hStatsList;

	nMaxStatId = nStatId + 1;
	nLenStatId = nStatId + 2;
	nMin = ptProperty->nModMin;
	nMax = ptProperty->nModMax;
	nLength = ptProperty->param;
	ITEMSModsScaleValue(nStatId, &nMin);
	ITEMSModsScaleValue(nMaxStatId, &nMax);
	ITEMSModsScaleValue(nLenStatId, &nLength);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 1197
	D2ASSERT(hStatsList);
	if (fRemove)
	{
		nMin = -(int)StatsListGetValueA(hStatsList, nStatId, 0);
		nMax = -(int)StatsListGetValueA(hStatsList, nMaxStatId, 0);
		nLength = -(int)StatsListGetValueA(hStatsList, nLenStatId, 0);
	}
	StatsListAddValue(hStatsList, nStatId, nMin, 0);
	StatsListAddValue(hStatsList, nMaxStatId, nMax, 0);
	StatsListAddValue(hStatsList, nLenStatId, nLength, 0);
	if (nStatId == STATS_POISONMINDAM)
		StatsListAddValue(hStatsList, STATS_POISON_COUNT, 1, 0);
	return 1;
}

static int __fastcall ITEMSModsApplySkill(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;
	int nSkill;
	PTSTATLIST hStatsList;

	if (ptProperty == NULL)
		return 0;
	nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
	nSkill = ptProperty->param;
	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return 0;
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	if (hStatsList == NULL)
		return 0;
	if (fRemove)
		nValue = -(int)StatsListGetValueA(hStatsList, STATS_ITEM_SINGLESKILL, nSkill);
	StatsListAddValue(hStatsList, STATS_ITEM_SINGLESKILL, nValue, nSkill);
	return 1;
}

static int __fastcall ITEMSModsApplyElementSkills(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;
	PTSTATLIST hStatsList;

	nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
	if (nValue == 0)
		return 0;
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	if (hStatsList == NULL)
		return 0;
	if (fRemove)
		nValue = -(int)StatsListGetValueA(hStatsList, STATS_ITEM_ELEMSKILL, 1);
	StatsListAddValue(hStatsList, STATS_ITEM_ELEMSKILL, nValue, 1);
	return 1;
}

static int __fastcall ITEMSModsApplyClassSkills(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;
	int nClass;
	PTSTATLIST hStatsList;

	nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
	if (nValue == 0)
		return 0;
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	if (hStatsList == NULL)
		return 0;
	nClass = 0;
	switch (nStatId)
	{
	case STATS_ITEM_ADDCLASSSKILLS:
		nClass = 0;
		break;
	case STATS_UNSENTPARAM1:
		nClass = 1;
		break;
	case STATS_ITEM_ADDEXPERIENCE:
		nClass = 2;
		break;
	case STATS_ITEM_HEALAFTERKILL:
		nClass = 3;
		break;
	case STATS_ITEM_REDUCEDPRICES:
		nClass = 4;
		break;
	case STATS_ATTACK_VS_MONTYPE:
		nClass = 5;
		break;
	case STATS_DAMAGE_VS_MONTYPE:
		nClass = 6;
		break;
	}
	if (fRemove)
		nValue = -(int)StatsListGetValueA(hStatsList, STATS_ITEM_ADDCLASSSKILLS, nClass);
	StatsListAddValue(hStatsList, STATS_ITEM_ADDCLASSSKILLS, nValue, nClass);
	return 1;
}

static int __fastcall ITEMSModsApplyNothing(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	return 1;
}

static int __fastcall ITEMSModsApplyRolled(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;

	nValue = ITEMSModsRoll(hItem, ptProperty->nModMin, ptProperty->nModMax);
	return ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, nStatId, fRemove, nState, nFlag, hParent);
}

static ITEMMODCALL sgtItemModCall[] =
{
	{ ITEMSModsApplyStatSigned, 31 }, { ITEMSModsApplyStatSigned, 32 }, { ITEMSModsApplyStatSigned, 33 },
	{ ITEMSModsApplyStatSigned, 34 }, { ITEMSModsApplyStatSigned, 36 }, { ITEMSModsApplyStatAbs, 16 },
	{ ITEMSModsApplyStatSigned, 35 }, { ITEMSModsApplyStatSigned, 0 }, { ITEMSModsApplyStatSigned, 2 },
	{ ITEMSModsApplyStatSigned, 3 }, { ITEMSModsApplyStatSigned, 1 }, { ITEMSModsApplyStatSigned, 9 },
	{ ITEMSModsApplyStatAbs, 77 }, { ITEMSModsApplyStatSigned, 7 }, { ITEMSModsApplyStatAbs, 76 },
	{ ITEMSModsApplyStatSigned, 19 }, { ITEMSModsApplyStatSigned, 20 }, { ITEMSModsApplyStatSigned, 54 },
	{ ITEMSModsApplyStatSigned, 55 }, { ITEMSModsApplyStatSigned, 56 }, { ITEMSModsApplyStatSigned, 48 },
	{ ITEMSModsApplyStatSigned, 49 }, { ITEMSModsApplyStatSigned, 50 }, { ITEMSModsApplyStatSigned, 51 },
	{ ITEMSModsApplyStatSigned, 57 }, { ITEMSModsApplyStatSigned, 58 }, { ITEMSModsApplyStatSigned, 59 },
	{ ITEMSModsApplyMinDamage, 21 }, { ITEMSModsApplyMaxDamage, 22 }, { ITEMSModsApplyDamagePercents, -1 },
	{ ITEMSModsApplyStatAbs, 114 }, { ITEMSModsApplyStatSigned, 39 }, { ITEMSModsApplyStatSigned, 40 },
	{ ITEMSModsApplyStatSigned, 41 }, { ITEMSModsApplyStatSigned, 42 }, { ITEMSModsApplyStatSigned, 43 },
	{ ITEMSModsApplyStatSigned, 44 }, { ITEMSModsApplyStatSigned, 37 }, { ITEMSModsApplyStatSigned, 38 },
	{ ITEMSModsApplyStatSigned, 45 }, { ITEMSModsApplyStatSigned, 46 }, { ITEMSModsApplyResists, -1 },
	{ ITEMSModsApplyMaxResists, -1 }, { ITEMSModsApplyStatSigned, 142 }, { ITEMSModsApplyStatSigned, 143 },
	{ ITEMSModsApplyStatSigned, 144 }, { ITEMSModsApplyStatSigned, 145 }, { ITEMSModsApplyStatSigned, 146 },
	{ ITEMSModsApplyStatSigned, 147 }, { ITEMSModsApplyStatSigned, 148 }, { ITEMSModsApplyStatSigned, 149 },
	{ ITEMSModsApplyStatSigned, 73 }, { ITEMSModsApplyStatAbs, 75 }, { ITEMSModsApplyStatSigned, 74 },
	{ ITEMSModsApplyStatSigned, 78 }, { ITEMSModsApplyRolled, 93 }, { ITEMSModsApplyRolled, 93 },
	{ ITEMSModsApplyRolled, 93 }, { ITEMSModsApplyStatSigned, 79 }, { ITEMSModsApplyStatSigned, 80 },
	{ ITEMSModsApplyStatSigned, 81 }, { ITEMSModsApplyStatAbs, 28 }, { ITEMSModsApplyStatAbs, 27 },
	{ ITEMSModsApplyStatSigned, 11 }, { ITEMSModsApplyStatSigned, 82 }, { ITEMSModsApplyStatSigned, 62 },
	{ ITEMSModsApplyStatSigned, 60 }, { ITEMSModsApplyClassSkills, 83 }, { ITEMSModsApplyClassSkills, 84 },
	{ ITEMSModsApplyClassSkills, 85 }, { ITEMSModsApplyClassSkills, 86 }, { ITEMSModsApplyClassSkills, 87 },
	{ ITEMSModsApplyStatSigned, 88 }, { ITEMSModsApplyStatSigned, 89 }, { ITEMSModsApplyStatSigned, 90 },
	{ ITEMSModsApplyStatSigned, 91 }, { ITEMSModsApplyRolled, 96 }, { ITEMSModsApplyRolled, 96 },
	{ ITEMSModsApplyRolled, 96 }, { ITEMSModsApplyRolled, 99 }, { ITEMSModsApplyRolled, 99 },
	{ ITEMSModsApplyRolled, 99 }, { ITEMSModsApplyRolled, 102 }, { ITEMSModsApplyRolled, 102 },
	{ ITEMSModsApplyRolled, 102 }, { ITEMSModsApplyRolled, 105 }, { ITEMSModsApplyRolled, 105 },
	{ ITEMSModsApplyRolled, 105 }, { ITEMSModsApplyStatSigned, 110 }, { ITEMSModsApplyStatSigned, 111 },
	{ ITEMSModsApplyStatSigned, 112 }, { ITEMSModsApplyStatSigned, 113 }, { ITEMSModsApplyStatSigned, 115 },
	{ ITEMSModsApplyStatSigned, 116 }, { ITEMSModsApplyStatSigned, 117 }, { ITEMSModsApplyStatSigned, 118 },
	{ ITEMSModsApplyStatAbs, 119 }, { ITEMSModsApplyStatSigned, 120 }, { ITEMSModsApplyStatAbs, 121 },
	{ ITEMSModsApplyStatAbs, 122 }, { ITEMSModsApplyStatSigned, 123 }, { ITEMSModsApplyStatSigned, 124 },
	{ ITEMSModsApplyStatSigned, 125 }, { ITEMSModsApplyElementSkills, 126 }, { ITEMSModsApplyAllSkills, 127 },
	{ ITEMSModsApplyStatSigned, 128 }, { ITEMSModsApplyStatSigned, 134 }, { ITEMSModsApplyStatSigned, 135 },
	{ ITEMSModsApplyStatSigned, 136 }, { ITEMSModsApplyStatSigned, 137 }, { ITEMSModsApplyStatSigned, 138 },
	{ ITEMSModsApplyStatSigned, 139 }, { ITEMSModsApplyStatSigned, 140 }, { ITEMSModsApplyStatSigned, 141 },
	{ ITEMSModsApplyStatSigned, 150 }, { ITEMSModsApplyStatSigned, 153 }, { ITEMSModsApplyStatSigned, 154 },
	{ ITEMSModsApplyStatSigned, 155 }, { ITEMSModsApplyStatSigned, 156 }, { ITEMSModsApplyStatSigned, 157 },
	{ ITEMSModsApplyStatSigned, 158 }, { ITEMSModsApplyClassSkills, 179 }, { ITEMSModsApplyClassSkills, 180 },
	{ ITEMSModsApplySkill, 107 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplySockets, 194 }, { ITEMSModsApplyMinMax, 48 },
	{ ITEMSModsApplyMinMax, 50 }, { ITEMSModsApplyMinMax, 52 }, { ITEMSModsApplyMinMaxLength, 54 },
	{ ITEMSModsApplyMinMaxLength, 57 }, { ITEMSModsApplyMinMax, 159 }, { ITEMSModsApplyMinMax, 21 },
	{ ITEMSModsApplyParam, 214 }, { ITEMSModsApplyParam, 215 }, { ITEMSModsApplyParam, 216 },
	{ ITEMSModsApplyParam, 217 }, { ITEMSModsApplyParam, 218 }, { ITEMSModsApplyParam, 219 },
	{ ITEMSModsApplyParam, 220 }, { ITEMSModsApplyParam, 221 }, { ITEMSModsApplyParam, 222 },
	{ ITEMSModsApplyParam, 223 }, { ITEMSModsApplyParam, 224 }, { ITEMSModsApplyParam, 225 },
	{ ITEMSModsApplyParam, 226 }, { ITEMSModsApplyParam, 227 }, { ITEMSModsApplyParam, 228 },
	{ ITEMSModsApplyParam, 229 }, { ITEMSModsApplyParam, 230 }, { ITEMSModsApplyParam, 231 },
	{ ITEMSModsApplyParam, 232 }, { ITEMSModsApplyParam, 233 }, { ITEMSModsApplyParam, 234 },
	{ ITEMSModsApplyParam, 235 }, { ITEMSModsApplyParam, 236 }, { ITEMSModsApplyParam, 237 },
	{ ITEMSModsApplyParam, 238 }, { ITEMSModsApplyParam, 239 }, { ITEMSModsApplyParam, 240 },
	{ ITEMSModsApplyParam, 241 }, { ITEMSModsApplyParam, 242 }, { ITEMSModsApplyParam, 243 },
	{ ITEMSModsApplyParam, 244 }, { ITEMSModsApplyParam, 245 }, { ITEMSModsApplyParam, 246 },
	{ ITEMSModsApplyParam, 247 }, { ITEMSModsApplyParam, 248 }, { ITEMSModsApplyParam, 249 },
	{ ITEMSModsApplyParam, 250 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyParam, 252 },
	{ ITEMSModsApplyParam, 253 }, { ITEMSModsApplyStatSigned, 254 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyByTime, 268 }, { ITEMSModsApplyByTime, 269 }, { ITEMSModsApplyByTime, 270 },
	{ ITEMSModsApplyByTime, 271 }, { ITEMSModsApplyByTime, 272 }, { ITEMSModsApplyByTime, 273 },
	{ ITEMSModsApplyByTime, 274 }, { ITEMSModsApplyByTime, 275 }, { ITEMSModsApplyByTime, 276 },
	{ ITEMSModsApplyByTime, 277 }, { ITEMSModsApplyByTime, 278 }, { ITEMSModsApplyByTime, 279 },
	{ ITEMSModsApplyByTime, 280 }, { ITEMSModsApplyByTime, 281 }, { ITEMSModsApplyByTime, 282 },
	{ ITEMSModsApplyByTime, 283 }, { ITEMSModsApplyByTime, 284 }, { ITEMSModsApplyByTime, 285 },
	{ ITEMSModsApplyByTime, 286 }, { ITEMSModsApplyByTime, 287 }, { ITEMSModsApplyByTime, 288 },
	{ ITEMSModsApplyByTime, 289 }, { ITEMSModsApplyByTime, 290 }, { ITEMSModsApplyByTime, 291 },
	{ ITEMSModsApplyByTime, 292 }, { ITEMSModsApplyByTime, 293 }, { ITEMSModsApplyByTime, 294 },
	{ ITEMSModsApplyByTime, 295 }, { ITEMSModsApplyByTime, 296 }, { ITEMSModsApplyByTime, 297 },
	{ ITEMSModsApplyByTime, 298 }, { ITEMSModsApplyByTime, 299 }, { ITEMSModsApplyByTime, 300 },
	{ ITEMSModsApplyByTime, 301 }, { ITEMSModsApplyByTime, 302 }, { ITEMSModsApplyByTime, 303 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyIndestructible, -1 },
	{ ITEMSModsApplyChargedSkill, 204 },
};

static void __fastcall ITEMSModsApplyProperty(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, BOOL fRemove, PTITEMMODTXT ptProperty, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nRow;

	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		ITEMSModsApplyPropertyRow(eMods, hOwner, hItem, pMods, nIndex, nType, ptProperty, nState, nFlag, hParent);
		return;
	}
#line 1645
	D2ASSERT(ptProperty);
	nRow = ptProperty->nModOffset;
	if (nRow != -1 && nRow >= 0 && nRow < PropertiesGetNum() && sgtItemModCall[nRow].pfnFunction)
		sgtItemModCall[nRow].pfnFunction(eMods, hOwner, hItem, ptProperty, sgtItemModCall[nRow].nStatId, fRemove, nState, nFlag, hParent);
}

static const DWORD sgcadwSetItemFlags[7] = { 64, 64, 8256, 8256, 8256, 8256, 8256 };
static const DWORD sgcadwSetItemStates[7] = { 0, 0, 165, 166, 167, 168, 169 };

void __stdcall ITEMSModsApply(int eMods, HUNIT hParent, HUNIT hItem, void *pMods, DWORD nType, BOOL fRemove)
{
	int i;
	int nMods;
	int nPart;
	PTITEMMODTXT ptProperty;
	PTUNIQUEITEMSTXT ptUnique;
	PTSETITEMSTXT ptSetItem;

	nMods = 0;
	switch (eMods)
	{
	case 0:
	case 2:
	case 5:
		nMods = 3;
		break;
	case 1:
		nMods = 2;
		break;
	case 3:
		if ((int)ITEMSDataGetUniqueOrSetRow(hItem) >= 0)
		{
			ptUnique = UniqueItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
			if (ptUnique != NULL)
			{
				for (i = 0; i < 12; i++)
					ITEMSModsApplyProperty(3, NULL, hItem, NULL, 0, 0, fRemove, &ptUnique->itemmod[i], 0, 64, NULL);
				return;
			}
		}
		break;
	case 4:
		ptSetItem = SetItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptSetItem == NULL)
			return;
		if (ITEMSDataGetVersion(hItem) == 0)
		{
			for (i = 0; i < 2; i++)
				ITEMSModsApplyProperty(4, NULL, hItem, NULL, 0, 0, fRemove, &ptSetItem->itemmod[i], 0, 64, NULL);
		}
		else
		{
			for (i = 0; i < 9; i++)
				ITEMSModsApplyProperty(4, NULL, hItem, NULL, 0, 0, fRemove, &ptSetItem->itemmod[i], 0, 64, NULL);
			for (i = 0; i < 10; i++)
			{
				nPart = i / 2 + 2;
				ITEMSModsApplyProperty(4, NULL, hItem, NULL, 0, 0, fRemove, &ptSetItem->amod[0][i], ptSetItem->add_func == 0 ? 0 : sgcadwSetItemStates[nPart], ptSetItem->add_func == 0 ? 64 : sgcadwSetItemFlags[nPart], NULL);
			}
		}
		return;
	}
	for (i = 0; i < nMods; i++)
	{
		ptProperty = ITEMSModsGetProperty(eMods, pMods, i, nType);
		if (ptProperty == NULL || ptProperty->nModOffset < 0)
			break;
		ITEMSModsApplyProperty(eMods, NULL, hItem, pMods, i, nType, fRemove, ptProperty, 0, 64, hParent);
	}
}

void __stdcall ITEMSModsCalcEtherealMods(HUNIT hItem)
{
#line 1798
	D2ASSERT(hItem);
	ITEMSDataSetFlags(hItem, ITEMFLAG_ETHEREAL, TRUE);
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON))
	{
		StatsUnitSetValue(hItem, STATS_MINDAMAGE, StatsUnitGetBaseValue(hItem, STATS_MINDAMAGE, 0) * 3 / 2, 0);
		StatsUnitSetValue(hItem, STATS_MAXDAMAGE, StatsUnitGetBaseValue(hItem, STATS_MAXDAMAGE, 0) * 3 / 2, 0);
		StatsUnitSetValue(hItem, STATS_SECONDARY_MINDAMAGE, StatsUnitGetBaseValue(hItem, STATS_SECONDARY_MINDAMAGE, 0) * 3 / 2, 0);
		StatsUnitSetValue(hItem, STATS_SECONDARY_MAXDAMAGE, StatsUnitGetBaseValue(hItem, STATS_SECONDARY_MAXDAMAGE, 0) * 3 / 2, 0);
		StatsUnitSetValue(hItem, STATS_ITEM_THROW_MINDAMAGE, StatsUnitGetBaseValue(hItem, STATS_ITEM_THROW_MINDAMAGE, 0) * 3 / 2, 0);
		StatsUnitSetValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, StatsUnitGetBaseValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, 0) * 3 / 2, 0);
	}
	else
		StatsUnitSetValue(hItem, STATS_ARMORCLASS, StatsUnitGetBaseValue(hItem, STATS_ARMORCLASS, 0) * 3 / 2, 0);
}

BOOL __stdcall ITEMSCalculateRuneItemMods(HUNIT hOwner, HUNIT hItem, DWORD dwArg3)
{
	PTRUNESTXT ptRuneWord;
	int i;

	ptRuneWord = ITEMSGetRuneWord(hOwner);
	if (ptRuneWord == NULL)
		return FALSE;
	if (StatsGetListWithStateOrFlag(hOwner, 171, 64) != NULL)
		return FALSE;
	ITEMSDataSetFlags(hOwner, ITEMFLAG_RUNEWORD, TRUE);
	for (i = 0; i < 7; i++)
	{
		if (ptRuneWord->t1[i].nModOffset < 0)
			break;
		ITEMSModsApplyPropertyRow(6, hOwner, hItem, NULL, i, 0, &ptRuneWord->t1[i], 171, 64, NULL);
	}
	return TRUE;
}

static const int sgcanSetItemCount[64] =
{
	0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
	1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
};

static __inline int ITEMSModsCountSetItems(DWORD dwItems)
{
	return dwItems >= 64 ? 0 : sgcanSetItemCount[dwItems];
}

void __fastcall ITEMSModsApplySetBonuses(HUNIT hOwner, HUNIT hItem, DWORD nUnitState)
{
	PTSETITEMSTXT ptSetItem;
	PTSETSTXT ptSet;
	int nItems;
	int nBonuses;
	int i;

	if (nUnitState == 0 || UnitGetType(hItem) != UNIT_ITEM)
		return;
	if (ITEMSDataGetModType(hItem) != ITEMQUAL_SET)
		return;
	ptSetItem = SetItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
	if (ptSetItem == NULL)
		return;
	ptSet = SetsGetRec(ptSetItem->set);
	if (ptSet == NULL)
		return;
	nItems = ITEMSModsCountSetItems(ITEMSGetSetCompletionRecord(hOwner, hItem, TRUE));
	nBonuses = min(nItems, ptSet->nNumItems - 1) * 2 - 2;
	for (i = 0; i < nBonuses; i++)
	{
		if (ptSet->pmod[0][i].nModOffset >= 0)
			ITEMSModsApplyProperty(4, hOwner, hItem, NULL, i, 0, FALSE, &ptSet->pmod[0][i], nUnitState, 0, NULL);
	}
	if (nItems >= ptSet->nNumItems)
	{
		for (i = 0; i < 8; i++)
		{
			if (ptSet->fmod[i].nModOffset < 0)
				break;
			ITEMSModsApplyProperty(4, hOwner, hItem, NULL, i, 0, FALSE, &ptSet->fmod[i], nUnitState, 0, NULL);
		}
	}
}

void __stdcall ITEMSModsApplySetProperties(HUNIT hOwner, HUNIT hItem, PTSETITEMSTXT ptSetMods)
{
}

BOOL __stdcall ITEMSModsTestMagicFits(HUNIT hItem, PTMAGICAFFIXTXT ptMod)
{
	PTPROPERTIESTXT ptRec;
	int i;

	if (ITEMSDataGetVersion(hItem) < 100)
	{
		if (ITEMSGetTypeStackable(hItem))
			return FALSE;
		if (ITEMSGetTypeThrowable(hItem))
			return FALSE;
	}
	if (!ITEMSGetTypeHasInv(hItem) || ITEMSGetTypeGemSockets(hItem) <= 0)
	{
		if (ptMod->mod[0].nModOffset >= 0)
		{
			ptRec = ptMod->mod[0].nModOffset < sgptDataTables->nNumProperties ? sgptDataTables->ptPropertiesTxt + ptMod->mod[0].nModOffset : NULL;
			if (ptRec == NULL || ptRec->stat[0] == 194)
				return FALSE;
		}
	}
	for (i = 0; i < 5; i++)
	{
		if (ptMod->etype[i] <= 0)
			break;
		if (ITEMSIsA(hItem, ptMod->etype[i]))
			return FALSE;
	}
	for (i = 0; i < 7; i++)
	{
		if (ptMod->itype[i] <= 0)
			break;
		if (ITEMSIsA(hItem, ptMod->itype[i]))
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall ITEMSModsTestRareFits(HUNIT hItem, PTRAREAFFIXTXT ptMod)
{
	int i;

	if (ITEMSDataGetVersion(hItem) < 100)
	{
		if (ITEMSGetTypeStackable(hItem))
			return FALSE;
		if (ITEMSGetTypeThrowable(hItem))
			return FALSE;
	}
	if (ptMod->version >= 100 && ITEMSDataGetVersion(hItem) < 100)
		return FALSE;
	for (i = 0; i < 4; i++)
	{
		if (ptMod->etype[i] <= 0)
			break;
		if (ITEMSIsA(hItem, ptMod->etype[i]))
			return FALSE;
	}
	for (i = 0; i < 7; i++)
	{
		if (ptMod->itype[i] <= 0)
			break;
		if (ITEMSIsA(hItem, ptMod->itype[i]))
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall ITEMSModsTestQualityFits(HUNIT hItem, PTITEMMODSREC3 ptRec)
{
	struct ITEMMODSENTRY atTable[9];
	DWORD dwId;
	DWORD i;

	atTable[0].bFlag = ptRec->ab[2]; atTable[0].dwId = 2;
	atTable[1].bFlag = ptRec->ab[3]; atTable[1].dwId = 24;
	atTable[2].bFlag = ptRec->ab[4]; atTable[2].dwId = 25;
	atTable[3].bFlag = ptRec->ab[5]; atTable[3].dwId = 26;
	atTable[4].bFlag = ptRec->ab[6]; atTable[4].dwId = 27;
	atTable[5].bFlag = ptRec->ab[6]; atTable[5].dwId = 35;
	atTable[6].bFlag = ptRec->ab[7]; atTable[6].dwId = 15;
	atTable[7].bFlag = ptRec->ab[8]; atTable[7].dwId = 16;
	atTable[8].bFlag = ptRec->ab[9]; atTable[8].dwId = 19;

	dwId = ITEMSGetType(hItem);
	if (ptRec->ab[1] != 0 && ITEMSIsA(hItem, ITEMTYPE_WEAPON) && dwId != 26 && dwId != 27 && dwId != 35 && dwId != 24 && dwId != 25)
		return TRUE;
	if (ptRec->ab[0] != 0 && ITEMSIsA(hItem, ITEMTYPE_ARMOR) && dwId != 2 && dwId != 15 && dwId != 16 && dwId != 19)
		return TRUE;
	for (i = 0; i < 9; i++)
		if (dwId == atTable[i].dwId && atTable[i].bFlag != 0)
			return TRUE;
	return FALSE;
}

static DWORD sgcadwItemField24Values[] = { 0, 1, 2, 3, 9, 7 };
static DWORD sgcnItemField24Values = arrsize(sgcadwItemField24Values);

void __stdcall ITEMSRollElixirKind(HUNIT hItem)
{
	DWORD nIndex;
	int nValue;

	nIndex = SeedRand(ITEMSGetItemSeed(hItem), sgcnItemField24Values);
	ITEMSDataSetUniqueOrSetRow(hItem, sgcadwItemField24Values[nIndex]);
	if (sgcadwItemField24Values[nIndex] == 9)
		nValue = ((SeedNext(ITEMSGetItemSeed(hItem)) & 3) + 1) << 8;
	else if (sgcadwItemField24Values[nIndex] == 7)
		nValue = ((SeedNext(ITEMSGetItemSeed(hItem)) & 3) + 1) << 8;
	else
		nValue = 1;
	StatsUnitSetValue(hItem, STATS_VALUE, nValue, 0);
}

void __stdcall ITEMSModsApplyAffixProperty(HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fExpansion)
{
	if (hItem)
		ITEMSModsApplyProperty(7, NULL, hItem, ptProperty, 0, 0, FALSE, ptProperty, 0, 64, NULL);
}

static __inline int ITEMSModsRandRange(D2SEED *ptSeed, int nMin, int nMax)
{
	if (nMin >= nMax)
		return nMin;
	return SeedRand(ptSeed, nMax - nMin + 1) + nMin;
}

PTITEMSTXT ITEMSModsGetItemRow(HUNIT hOwner, HUNIT hItem)
{
	if (UnitGetType(hOwner) == UNIT_ITEM)
		return ItemTblsGetItemStats(UnitGetClass(hOwner));
	return ItemTblsGetItemStats(UnitGetClass(hItem));
}

int ITEMSModsRollValue(HUNIT hUnit, int nMin, int nMax)
{
	int nHeld;

	if (nMin == nMax)
		return nMin;
	if (nMax < nMin)
	{
		nHeld = nMax;
		nMax = nMin;
		nMin = nHeld;
	}
	if (UnitGetType(hUnit) == UNIT_ITEM)
		return ITEMSModsRandRange(ITEMSGetItemSeed(hUnit), nMin, nMax);
	return ITEMSModsRandRange(&hUnit->tSeed, nMin, nMax);
}

static int __fastcall ITEMSModsAddStat(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wLayer, int nValue, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMSTATCOSTTXT ptRec;
	PTSTATLIST hStatsList;

	if (ptProperty == NULL)
		return 0;
	if (nValue == 0)
		return 0;
	ptRec = ItemStatCostGetRec(nStatId);
	if (ptRec == NULL)
		return 0;
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	if (hStatsList == NULL)
		return 0;
	if (fSet)
	{
		StatsListSetValueB(hStatsList, nStatId, nValue << ptRec->valshift, wLayer);
		if (nStatId == STATS_POISONMAXDAM && StatsListGetValueA(hStatsList, STATS_POISON_COUNT, 0) == 0)
			StatsListSetValueB(hStatsList, STATS_POISON_COUNT, 1, 0);
	}
	else
	{
		StatsListAddValue(hStatsList, nStatId, nValue << ptRec->valshift, wLayer);
		if (nStatId == STATS_POISONMAXDAM)
			StatsListAddValue(hStatsList, STATS_POISON_COUNT, 1, 0);
	}
	return nValue;
}

static int __fastcall ITEMSModsPropAddRolled(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;

	if (ptProperty == NULL)
		return 0;
	if (UnitGetType(hItem) == UNIT_ITEM && eMods == 1)
		ITEMSModsSetBaseStats(hItem, nStatId);
	nValue = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, 0, nValue, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsPropAddRolledPercent(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;

	if (ptProperty == NULL)
		return 0;
	if (UnitGetType(hItem) == UNIT_ITEM)
		ITEMSModsSetBaseStats(hItem, nStatId);
	nValue = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, 0, nValue, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsPropAddSame(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	if (ptProperty == NULL)
		return 0;
	if (UnitGetType(hItem) == UNIT_ITEM && eMods == 1)
		ITEMSModsSetBaseStats(hItem, nStatId);
	if (nRolled == 0)
		nRolled = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, 0, nRolled, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsPropAddSamePercent(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	if (ptProperty == NULL)
		return 0;
	if (UnitGetType(hItem) == UNIT_ITEM)
		ITEMSModsSetBaseStats(hItem, nStatId);
	if (nRolled == 0)
		nRolled = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, 0, nRolled, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsPropAddMinDamage(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMSTXT ptItemStats;
	int nValue;

	if (ptProperty == NULL)
		return 0;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	ptItemStats = ITEMSModsGetItemRow(hOwner, hItem);
	if (ptItemStats == NULL)
		return 0;
	if (nRolled == 0)
		nRolled = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ptItemStats->mindam || !ptItemStats->bTwoHandMinDam)
	{
		nValue = nRolled;
		if (ptItemStats->mindam > 0 && ptItemStats->mindam + nRolled <= 0)
			nValue = 1 - ptItemStats->mindam;
		if (nValue)
			ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, STATS_MINDAMAGE, 0, nValue, nState, nFlag, hParent);
	}
	if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ptItemStats->bTwoHandMinDam || !ptItemStats->mindam)
	{
		nValue = nRolled;
		if (ptItemStats->bTwoHandMinDam > 0 && ptItemStats->bTwoHandMinDam + nRolled <= 0)
			nValue = 1 - ptItemStats->bTwoHandMinDam;
		if (nValue)
			ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, STATS_SECONDARY_MINDAMAGE, 0, nValue, nState, nFlag, hParent);
	}
	if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ITEMSGetTypeThrowable(hItem))
	{
		nValue = nRolled;
		if (ptItemStats->minmisdam > 0 && ptItemStats->minmisdam + nRolled <= 0)
			nValue = 1 - ptItemStats->minmisdam;
		if (nValue)
			ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, STATS_ITEM_THROW_MINDAMAGE, 0, nValue, nState, nFlag, hParent);
	}
	return nRolled;
}

static int __fastcall ITEMSModsPropAddMaxDamage(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMSTXT ptItemStats;
	int nValue;

	if (ptProperty == NULL)
		return 0;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	ptItemStats = ITEMSModsGetItemRow(hOwner, hItem);
	if (ptItemStats == NULL)
		return 0;
	if (nRolled == 0)
		nRolled = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ptItemStats->maxdam || !ptItemStats->bTwoHandMaxDam)
	{
		nValue = nRolled;
		if (ptItemStats->maxdam > 0 && ptItemStats->maxdam + nRolled <= 0)
			nValue = -ptItemStats->maxdam;
		if (nValue)
			ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, STATS_MAXDAMAGE, 0, nValue, nState, nFlag, hParent);
	}
	if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ptItemStats->bTwoHandMaxDam || !ptItemStats->maxdam)
	{
		nValue = nRolled;
		if (ptItemStats->bTwoHandMaxDam > 0 && ptItemStats->bTwoHandMaxDam + nRolled <= 0)
			nValue = -ptItemStats->bTwoHandMaxDam;
		if (nValue)
			ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, STATS_SECONDARY_MAXDAMAGE, 0, nValue, nState, nFlag, hParent);
	}
	if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) || ITEMSGetTypeThrowable(hItem))
	{
		nValue = nRolled;
		if (ptItemStats->maxmisdam > 0 && ptItemStats->maxmisdam + nRolled <= 0)
			nValue = -ptItemStats->maxmisdam;
		if (nValue)
			ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, STATS_ITEM_THROW_MAXDAMAGE, 0, nValue, nState, nFlag, hParent);
	}
	return nRolled;
}

static int __fastcall ITEMSModsPropAddDamagePercent(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMSTXT ptItemStats;
	int nMaxDamage;
	int nAdded;

	if (ptProperty == NULL)
		return 0;
	if (nRolled == 0)
		nRolled = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	if (UnitGetType(hItem) != UNIT_ITEM)
	{
		ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, STATS_ITEM_MINDAMAGE_PERCENT, 0, nRolled, nState, nFlag, hParent);
		ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, STATS_ITEM_MAXDAMAGE_PERCENT, 0, nRolled, nState, nFlag, hParent);
		return 1;
	}
	ptItemStats = ITEMSModsGetItemRow(hOwner, hItem);
	if (ptItemStats == NULL)
		return 0;
	ITEMSModsSetBaseStats(hItem, STATS_MINDAMAGE);
	ITEMSModsSetBaseStats(hItem, STATS_MAXDAMAGE);
	ITEMSModsSetBaseStats(hItem, STATS_SECONDARY_MINDAMAGE);
	ITEMSModsSetBaseStats(hItem, STATS_SECONDARY_MAXDAMAGE);
	ITEMSModsSetBaseStats(hItem, STATS_ITEM_THROW_MINDAMAGE);
	ITEMSModsSetBaseStats(hItem, STATS_ITEM_THROW_MAXDAMAGE);
	nMaxDamage = ITEMSModsMax(ptItemStats->bTwoHandMaxDam, ptItemStats->maxdam);
	nAdded = UnitCalcPercent(nMaxDamage, nRolled, 100);
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON) && nAdded + nMaxDamage <= nMaxDamage)
		return ITEMSModsPropAddMaxDamage(eMods, hOwner, hItem, ptProperty, fSet, nStatId, 0, 1, nState, nFlag, hParent);
	ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, STATS_ITEM_MINDAMAGE_PERCENT, 0, nRolled, nState, nFlag, hParent);
	ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, STATS_ITEM_MAXDAMAGE_PERCENT, 0, nRolled, nState, nFlag, hParent);
	return nRolled;
}

static int __fastcall ITEMSModsPropAddValue(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	if (ptProperty == NULL)
		return 0;
	if (nRolled == 0)
		nRolled = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, 0, nRolled, nState, nFlag, hParent);
}

static __inline BOOL ITEMSModsTestSkill(int nSkill)
{
	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return FALSE;
	return TRUE;
}

static int __fastcall ITEMSModsPropAddSkill(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nSkill;

	if (ptProperty == NULL)
		return 0;
	if (nRolled == 0)
	{
		nRolled = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
		if (nRolled == 0)
			return 0;
	}
	nSkill = ptProperty->param;
	if (ITEMSModsTestSkill(nSkill))
		return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, nSkill, nRolled, nState, nFlag, hParent);
	return 0;
}

static int __fastcall ITEMSModsPropAddParamLayer(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nLayer;

	if (ptProperty == NULL)
		return 0;
	if (nRolled == 0)
		nRolled = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	nLayer = ptProperty->param;
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, nLayer, nRolled, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsPropAddSkillTab(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nLayer;

	if (ptProperty == NULL)
		return 0;
	if (nRolled == 0)
	{
		nRolled = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
		if (nRolled == 0)
			return 0;
	}
	nLayer = ptProperty->param % 3 + ptProperty->param / 3 * 8;
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, nLayer, nRolled, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsPropAddSkillOnEvent(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nSkill;
	int nChance;
	int nLevel;
	int nReqLevel;
	int nStep;

	if (ptProperty == NULL)
		return 0;
	nSkill = ptProperty->param;
	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return 0;
	nChance = ptProperty->nModMin;
	if (nChance <= 0)
		nChance = 5;
	nLevel = ptProperty->nModMax;
	if (nLevel == 0)
	{
		nLevel = (ITEMSGetLevelId(hItem) - SkillsGetTypeReqLevel(nSkill)) / 4 + 1;
		nLevel = ITEMSModsClamp(nLevel, 1, ITEMSModsGetMaxSkillLevel(nSkill));
	}
	else if (nLevel < 0)
	{
		nReqLevel = SkillsGetTypeReqLevel(nSkill);
		nStep = 99 - nReqLevel;
		if (nStep < 1)
			nStep = 1;
		nStep = -(nStep / nLevel);
		if (nStep < 1)
			nStep = 1;
		nLevel = (ITEMSGetLevelId(hItem) - nReqLevel) / nStep;
		if (nLevel <= 0)
			nLevel = 1;
	}
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, (nLevel & 63) + (nSkill << 6), nChance, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsPropSetSockets(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nLimit;
	int nSockets;
	BYTE bWidth;
	BYTE bHeight;

	if (ptProperty == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	nLimit = 6;
	bWidth = 0;
	bHeight = 0;
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, "..\\D2Common/CmnItems.h", 1754);
	nLimit = ITEMSModsMin(nLimit, bWidth * bHeight);
	if (nLimit <= 0)
		return 0;
	nLimit = ITEMSModsMin(nLimit, ITEMSGetTypeGemSockets(hItem));
	nSockets = nRolled;
	if (nSockets <= 0)
	{
		nSockets = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
		if (nSockets <= 0)
			nSockets = ptProperty->param;
	}
	nSockets = ITEMSModsClamp(nSockets, 1, nLimit);
	if (nSockets <= 0)
		return 0;
	ITEMSDataSetFlags(hItem, ITEMFLAG_SOCKETED, TRUE);
	StatsUnitSetValue(hItem, STATS_ITEM_NUMSOCKETS, nSockets, 0);
	return nSockets;
}

static int __fastcall ITEMSModsPropSetCharges(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nSkill;
	int nReqLevel;
	int nStep;
	int nLevel;
	int nMaxCharges;
	int nCharges;
	PTSTATLIST hStatsList;

	if (ptProperty == NULL)
		return 0;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	nSkill = ptProperty->param;
	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills || SkillsGetRec(nSkill) == NULL)
		return 0;
	nLevel = ptProperty->nModMax;
	if (nLevel == 0)
	{
		nLevel = (ITEMSGetLevelId(hItem) - SkillsGetTypeReqLevel(nSkill)) / 4 + 1;
		nLevel = ITEMSModsClamp(nLevel, 1, ITEMSModsGetMaxSkillLevel(nSkill));
	}
	else if (nLevel < 0)
	{
		nReqLevel = SkillsGetTypeReqLevel(nSkill);
		nStep = 99 - nReqLevel;
		if (nStep < 1)
			nStep = 1;
		nStep = -(nStep / nLevel);
		if (nStep < 1)
			nStep = 1;
		nLevel = (ITEMSGetLevelId(hItem) - nReqLevel) / nStep;
		if (nLevel <= 0)
			nLevel = 1;
	}
	nMaxCharges = ptProperty->nModMin;
	if (nMaxCharges == 0)
		nMaxCharges = 5;
	else if (nMaxCharges < 0)
	{
		nMaxCharges = -nMaxCharges;
		nMaxCharges += nMaxCharges * nLevel / 8;
	}
	nMaxCharges = ITEMSModsClamp(nMaxCharges, 1, 255);
	nCharges = SeedRand(ITEMSGetItemSeed(hItem), nMaxCharges - nMaxCharges / 8) + nMaxCharges / 8 + 1;
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	StatsListSetValueB(hStatsList, nStatId, (nCharges & 255) + (nMaxCharges << 8), (nSkill << sgptDataTables->nStuffBits) + (nLevel & sgptDataTables->nStuffMask));
	return nMaxCharges;
}

static int __fastcall ITEMSModsPropSetByTime(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nPeriod;
	int nMin;
	int nMax;
	PTSTATLIST hStatsList;

	if (ptProperty == NULL)
		return 0;
	if (ItemStatCostGetRec(nStatId) == NULL)
		return 0;
	nPeriod = ptProperty->param;
	nMin = ptProperty->nModMin + 256;
	nMax = ptProperty->nModMax + 256;
	nPeriod = ITEMSModsClamp(nPeriod, 0, 3);
	nMin = ITEMSModsClamp(nMin, 0, 1023);
	nMax = ITEMSModsClamp(nMax, 0, 1023);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	if (hStatsList == NULL)
		return 0;
	StatsListSetValueB(hStatsList, nStatId, nPeriod + ((nMin + (nMax << ITEM_BYTIME_VAL_BITS)) << 2), 0);
	return nMax;
}

static int __fastcall ITEMSModsPropAddMin(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;

	if (ptProperty == NULL)
		return 0;
	nValue = ptProperty->nModMin;
	if (nStatId == STATS_MINDAMAGE)
		ITEMSModsPropAddMinDamage(eMods, hOwner, hItem, ptProperty, fSet, STATS_MINDAMAGE, 0, nValue, nState, nFlag, hParent);
	else
		ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, 0, nValue, nState, nFlag, hParent);
	return nValue;
}

static int __fastcall ITEMSModsPropAddMax(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;

	if (ptProperty == NULL)
		return 0;
	nValue = ptProperty->nModMax;
	if (nStatId == STATS_MAXDAMAGE)
		ITEMSModsPropAddMaxDamage(eMods, hOwner, hItem, ptProperty, fSet, STATS_MAXDAMAGE, 0, nValue, nState, nFlag, hParent);
	else
		ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, 0, nValue, nState, nFlag, hParent);
	return nValue;
}

static int __fastcall ITEMSModsPropAddParam(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;

	if (ptProperty == NULL)
		return 0;
	nValue = ptProperty->param;
	if (nValue == 0)
	{
		nValue = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
		if (nValue == 0)
			return 0;
	}
	if (nStatId == STATS_MAXDAMAGE)
		ITEMSModsPropAddMaxDamage(eMods, hOwner, hItem, ptProperty, fSet, STATS_MAXDAMAGE, 0, nValue, nState, nFlag, hParent);
	else
		ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, 0, nValue, nState, nFlag, hParent);
	return nValue;
}

static int __fastcall ITEMSModsPropAddIndestructible(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTSTATLIST hStatsList;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	if (ptProperty == NULL)
		return 0;
	if (ItemStatCostGetRec(STATS_ITEM_INDESCTRUCTIBLE) == NULL)
		return 0;
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	if (hStatsList == NULL)
		return 0;
	StatsListAddValue(hStatsList, STATS_ITEM_INDESCTRUCTIBLE, 1, 0);
	return 1;
}

static int __fastcall ITEMSModsPropAddValueLayer(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;

	if (ptProperty == NULL)
		return 0;
	nValue = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, wValue, nValue, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsPropAddRolledParamLayer(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;

	if (ptProperty == NULL)
		return 0;
	nValue = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, ptProperty->param, nValue, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsPropAddRolledLayer(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nLayer;

	if (ptProperty == NULL)
		return 0;
	nLayer = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	return ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, nLayer, ptProperty->param, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsPropAddDurability(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	int nValue;
	int nDurability;

	if (ptProperty == NULL || hItem == NULL)
		return 0;
	if (UnitGetType(hItem) == UNIT_ITEM && eMods == 1)
		ITEMSModsSetBaseStats(hItem, nStatId);
	nValue = ITEMSModsRollValue(hItem, ptProperty->nModMin, ptProperty->nModMax);
	nValue = ITEMSModsAddStat(eMods, hOwner, hItem, ptProperty, fSet, nStatId, 0, nValue, nState, nFlag, hParent);
	if (nValue == 0)
		return 0;
	nDurability = StatsUnitCalcMaxDurability(hItem);
	if (nDurability > 0)
		StatsUnitSetValue(hItem, STATS_DURABILITY, nDurability, 0);
	return nValue;
}

static int __fastcall ITEMSModsPropSetEthereal(int eMods, HUNIT hOwner, HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fSet, short nStatId, WORD wValue, int nRolled, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	if (ptProperty == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	if (ITEMSTestEthereal(hItem))
		return 0;
	if (!ITEMSTestTypeHasDurability(hItem))
		return 0;
	ITEMSModsCalcEtherealMods(hItem);
	return 1;
}

static PFNPROPERTY sgapfnProperties[] =
{
	NULL,
	ITEMSModsPropAddRolled,
	ITEMSModsPropAddRolledPercent,
	ITEMSModsPropAddSame,
	ITEMSModsPropAddSamePercent,
	ITEMSModsPropAddMinDamage,
	ITEMSModsPropAddMaxDamage,
	ITEMSModsPropAddDamagePercent,
	ITEMSModsPropAddValue,
	ITEMSModsPropAddSkill,
	ITEMSModsPropAddSkillTab,
	ITEMSModsPropAddSkillOnEvent,
	ITEMSModsPropAddRolledLayer,
	ITEMSModsPropAddDurability,
	ITEMSModsPropSetSockets,
	ITEMSModsPropAddMin,
	ITEMSModsPropAddMax,
	ITEMSModsPropAddParam,
	ITEMSModsPropSetByTime,
	ITEMSModsPropSetCharges,
	ITEMSModsPropAddIndestructible,
	ITEMSModsPropAddValueLayer,
	ITEMSModsPropAddRolledParamLayer,
	ITEMSModsPropSetEthereal,
	ITEMSModsPropAddParamLayer,
	NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
};
static int sgnNumPropertyFunctions = arrsize(sgapfnProperties);

void __stdcall ITEMSModsApplyPropertyRow(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, PTITEMMODTXT ptProperty, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTPROPERTIESTXT ptRec;
	int nRolled;
	int nResult;
	int i;
	BYTE bFunction;

	ptRec = ptProperty != NULL ? PropertiesGetRec(ptProperty->nModOffset) : NULL;
	if (ptRec == NULL)
		return;
	nRolled = 0;
	for (i = 0; i < 7; i++)
	{
		bFunction = ptRec->func[i];
		if (bFunction >= sgnNumPropertyFunctions || sgapfnProperties[bFunction] == NULL)
			return;
		nResult = sgapfnProperties[bFunction](eMods, hOwner, hItem, ptProperty, ptRec->set[i], ptRec->stat[i], ptRec->val[i], nRolled, nState, nFlag, hParent);
		if (i == 0)
			nRolled = nResult;
	}
}
