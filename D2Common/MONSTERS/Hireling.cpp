/* The statement logic of HirelingNothing follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Monsters\\Hireling.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "D2Lang.h"
#include "../MinMax.h"
#include "../DATATBLS/DataTbls.h"

struct MONKILLSROW4
{
 	DWORD		dwComponent;
 	DWORD		dwStatValue;
 	DWORD		dwCostBonus;
 	DWORD		dwLevelBonus;
};

struct MONKILLSROW6
{
 	DWORD		dwHandVariation;
 	DWORD		field_04;
 	DWORD		dwDamageMin;
 	DWORD		dwDamageMax;
 	DWORD		dwCost;
 	DWORD		dwLevel;
};

struct MONKILLSROW5
{
 	DWORD		dwHireSpecial;
 	DWORD		dwCostBonus;
 	DWORD		dwLevelBonus;
 	DWORD		dwSkillLevel;
 	DWORD		dwStringId;
};

struct MONKILLSROW7
{
 	int			nLifeBonus;
 	int			nDefenseBonus;
 	int			nLevelBonus;
 	int			nDamageMinFactor;
 	int			nDamageMaxFactor;
 	int			nSkillLevelBonus;
 	int			nCostFactor;
};

struct MONKILLSROLL
{
	int			nRows;
	int			anBase[4];
	int			anRange[4];
};

static MONKILLSROLL sgcatMonKillsRollA = { 6, { 0, 2, 4, 0 }, { 2, 2, 2, 0 } };
static MONKILLSROLL sgcatMonKillsRollB = { 6, { 0, 2, 4, 0 }, { 2, 2, 2, 0 } };
static MONKILLSROLL sgcatMonKillsRollC = { 6, { 0, 2, 4, 0 }, { 2, 2, 2, 0 } };
static MONKILLSROLL sgcatMonKillsRollD = { 12, { 0, 3, 6, 0 }, { 3, 3, 6, 0 } };

static int sgcanMonKillsStart[4][2] =
{
	{ 150, 3 }, { 300, 9 }, { 600, 15 }, { 0, 0 },
};

static struct MONKILLSROW4 sgcatMonKillsRowsA[6] =
{
	{ 0, 30, 0, 0 }, { 0, 60, 100, 2 }, { 0, 120, 0, 0 }, { 1, 180, 110, 3 }, { 0, 240, 0, 0 },
	{ 1, 400, 170, 3 },
};

static struct MONKILLSROW4 sgcatMonKillsRowsB[6] =
{
	{ 0, 15, 0, 0 }, { 1, 45, 80, 1 }, { 0, 25, 0, 0 }, { 1, 60, 90, 2 }, { 0, 80, 0, 0 }, { 1, 150, 125, 2 },
};

static struct MONKILLSROW6 sgcatMonKillsRowsC[6] =
{
	{ 0, 1, 1, 3, 0, 0 }, { 1, 1, 2, 4, 75, 2 }, { 0, 1, 2, 6, 0, 0 }, { 1, 1, 3, 8, 125, 2 },
	{ 1, 1, 4, 10, 200, 4 }, { 0, 1, 3, 8, 0, 0 },
};

static struct MONKILLSROW5 sgcatMonKillsRowsD[12] =
{
	{ 0, 0, 0, 0, 0 },
	{ 1, 55, 2, 0, 3371 },
	{ 2, 85, 2, 0, 3372 },
	{ 3, 0, 0, 0, 0 },
	{ 4, 65, 1, 3, 3373 },
	{ 5, 75, 1, 0, 3374 },
	{ 6, 0, 0, 2, 3375 },
	{ 7, 50, 1, 2, 3376 },
	{ 8, 0, 0, 2, 3377 },
	{ 9, 145, 1, 3, 3378 },
	{ 10, 190, 2, 3, 3379 },
	{ 11, 130, 1, 3, 3380 },
};

static struct MONKILLSROW7 sgcatMonKillsDifficulty[3] =
{
	{ 0, 0, 0, 1, 1, 0, 1 }, { 80, 40, 25, 2, 2, 3, 2 }, { 120, 60, 40, 3, 3, 5, 3 },
};

#include "../DRLG/DrlgSeed.h"

#define MAX_HIRE_ROWS 16

static __inline int HireLevelValue(int nBase, int nPerLevel, int nLevels)
{
	return nBase + nPerLevel * nLevels;
}

static __inline int HireLevelValueEighths(int nBase, int nPerLevel, int nLevels)
{
	return nBase + (nPerLevel * nLevels >> 3);
}

static __inline int HireLimitBonus(int nLevel, int nBonus, int nPlayerLevel)
{
	int nOver;

	nOver = nLevel + nBonus;
	if (nOver >= nPlayerLevel)
		nBonus = nBonus - nOver + nPlayerLevel;
	return nBonus;
}

BOOL __fastcall MonsterKillsLogRollHireling(BOOL bExpansion, HUNIT hPlayer, DWORD dwSeed, int nAct, int nDifficulty, PTHIREOFFER ptOffer)
{
	PTHIRELINGTXT aptRows[MAX_HIRE_ROWS];
	D2SEED tSeed;
	PTHIRELINGTXT ptRow;
	int nRows;
	int nBonus;
	int nLevel;
	int nPlayerLevel;

	SeedInit(&tSeed);
	SeedSet(&tSeed, dwSeed);
	nRows = 0;
	ptRow = NULL;
	aptRows[0] = ptRow;
	do
	{
		ptRow = MonsterTblsFindNextHireling(bExpansion, nAct, nDifficulty, ptRow);
		if (ptRow == NULL)
			break;
		aptRows[nRows++] = ptRow;
	} while (TRUE);
	if (nRows == 0)
		return FALSE;
	ptRow = aptRows[SeedRand(&tSeed, nRows)];
	ptOffer->nId = ptRow->nId;
	nPlayerLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
	nBonus = SeedRand(&tSeed, 5);
	nBonus = HireLimitBonus(ptRow->level, nBonus, nPlayerLevel);
	nLevel = ptRow->level + nBonus;
	ptOffer->nLevel = nLevel;
	ptOffer->nLife = HireLevelValue(ptRow->hp, ptRow->hp_lvl, nBonus);
	ptOffer->nLife = D2CommonMax(ptOffer->nLife, 40);
	ptOffer->nStrength = HireLevelValueEighths(ptRow->str, ptRow->str_lvl, nBonus);
	ptOffer->nStrength = D2CommonMax(ptOffer->nStrength, 10);
	ptOffer->nDexterity = HireLevelValueEighths(ptRow->dex, ptRow->dex_lvl, nBonus);
	ptOffer->nDexterity = D2CommonMax(ptOffer->nDexterity, 10);
	ptOffer->nCost = ptRow->gold * (nBonus * 15 + 100) / 100;
	ptOffer->nCost = D2CommonMax(ptRow->gold, ptOffer->nCost);
	ptOffer->nExperience = MonsterKillsLogCalcExperience(nLevel, ptRow->exp_lvl);
	ptOffer->nExperience = D2CommonMax(ptOffer->nExperience, 0);
	ptOffer->nDefense = HireLevelValue(ptRow->defense, ptRow->def_lvl, nBonus);
	ptOffer->nDefense = D2CommonMax(ptOffer->nDefense, 0);
	ptOffer->nDamageMin = HireLevelValueEighths(ptRow->dmg_min, ptRow->dmg_lvl, nBonus);
	ptOffer->nDamageMin = D2CommonMax(ptOffer->nDamageMin, 0);
	ptOffer->nDamageMax = HireLevelValueEighths(ptRow->dmg_max, ptRow->dmg_lvl, nBonus);
	ptOffer->nDamageMax = D2CommonMax(ptOffer->nDamageMax, 1);
	ptOffer->nShare = ptRow->share;
	ptOffer->nShare = D2CommonMax(ptOffer->nShare, 0);
	ptOffer->nResist = ptRow->resist;
	ptOffer->nResist = D2CommonMax(ptOffer->nResist, 0);
	ptOffer->nDescription = (BYTE)ptRow->hiredesc;
	ptOffer->fValid = TRUE;
	ptOffer->wFlags = 0;
	return TRUE;
}

/* FIT: the step and the roll of MonsterKillsLogRollRecord. DrlgSeed.h's text with one difference: the step gives back the whole seed and the roll takes its low half.
   1.10's bytes want it (no other function of any 1.10 module has them): both stores behind the roll, the last roll stores the high half only, high half picked before the low one.
   With the step of DrlgSeed.h all three are wrong; with this step in DrlgSeed.h 95 other rows open. */
static __inline D2SEED MonsterKillsSeedNext(D2SEED *ptSeed)
{
	ULARGE_INTEGER tNext;

	tNext.QuadPart = (unsigned __int64)ptSeed->dwLow * 1791398085 + ptSeed->dwHigh;
	ptSeed->dwHigh = tNext.HighPart;
	ptSeed->dwLow = tNext.LowPart;
	return *ptSeed;
}

static __inline int MonsterKillsSeedRand(D2SEED *ptSeed, int nRange)
{
	DWORD dwRoll;

	if (nRange <= 0)
		return 0;
	if ((DWORD)nRange & ((DWORD)nRange - 1))
	{
		dwRoll = MonsterKillsSeedNext(ptSeed).dwLow;
		return dwRoll % (DWORD)nRange;
	}
	else
	{
		dwRoll = MonsterKillsSeedNext(ptSeed).dwLow;
		return (nRange - 1) & dwRoll;
	}
}

BOOL __fastcall MonsterKillsLogRollRecord(DWORD dwSeed, PTMONKILLSRECORD ptRecord, BYTE bDifficulty)
{
	D2SEED tSeed;
	int nKind;
	int nRow;
	int nHireSpecial;
	MONKILLSROLL *ptRoll;
	int nBase;

	if (!dwSeed || ptRecord == NULL || bDifficulty > 2)
		return FALSE;
	nKind = ptRecord->nKind;
	if (nKind < 0 || nKind > 3)
		return FALSE;
	ptRecord->wFlags = 0;
	SeedInit(&tSeed);
	SeedSet(&tSeed, dwSeed);
	ptRecord->nCost = sgcanMonKillsStart[nKind][0];
	ptRecord->nLevel = sgcanMonKillsStart[nKind][1];

	ptRoll = &sgcatMonKillsRollA;
	nBase = ptRoll->anBase[nKind];
	nRow = nBase + MonsterKillsSeedRand(&tSeed, ptRoll->anRange[nKind]);
	ptRecord->dwComponentTR = sgcatMonKillsRowsA[nRow].dwComponent;
	ptRecord->nLife = sgcatMonKillsRowsA[nRow].dwStatValue;
	ptRecord->nLevel += sgcatMonKillsRowsA[nRow].dwLevelBonus;
	ptRecord->nCost += sgcatMonKillsRowsA[nRow].dwCostBonus;

	ptRoll = &sgcatMonKillsRollB;
	nBase = ptRoll->anBase[nKind];
	nRow = nBase + MonsterKillsSeedRand(&tSeed, ptRoll->anRange[nKind]);
	ptRecord->dwComponentHD = sgcatMonKillsRowsB[nRow].dwComponent;
	ptRecord->nDefense = sgcatMonKillsRowsB[nRow].dwStatValue;
	ptRecord->nLevel += sgcatMonKillsRowsB[nRow].dwLevelBonus;
	ptRecord->nCost += sgcatMonKillsRowsB[nRow].dwCostBonus;

	ptRoll = &sgcatMonKillsRollC;
	nBase = ptRoll->anBase[nKind];
	nRow = nBase + MonsterKillsSeedRand(&tSeed, ptRoll->anRange[nKind]);
	if (nKind < 3)
	{
		ptRecord->dwComponentLH = sgcatMonKillsRowsC[nRow].dwHandVariation;
		ptRecord->dwComponentRH = 0;

	}
	else
	{
		ptRecord->dwComponentLH = 0;
		ptRecord->dwComponentRH = sgcatMonKillsRowsC[nRow].dwHandVariation;
	}
	ptRecord->nDamageMin = sgcatMonKillsRowsC[nRow].dwDamageMin;
	ptRecord->nDamageMax = sgcatMonKillsRowsC[nRow].dwDamageMax;
	if (sgcatMonKillsRowsC[nRow].field_04 == 0)
		ptRecord->wFlags |= 1;
	ptRecord->nLevel += sgcatMonKillsRowsC[nRow].dwLevel;
	ptRecord->nCost += sgcatMonKillsRowsC[nRow].dwCost;

	ptRoll = &sgcatMonKillsRollD;
	nBase = ptRoll->anBase[nKind];
	nRow = nBase + MonsterKillsSeedRand(&tSeed, ptRoll->anRange[nKind]);
	nHireSpecial = sgcatMonKillsRowsD[nRow].dwHireSpecial;
	ptRecord->nHireSpecial = nHireSpecial;
	ptRecord->nSkillLevel = sgcatMonKillsRowsD[nRow].dwSkillLevel;
	if (nHireSpecial >= 9 && nHireSpecial <= 11)
		ptRecord->dwComponentSH = 1;
	else
		ptRecord->dwComponentSH = 0;
	ptRecord->nLevel += sgcatMonKillsRowsD[nRow].dwLevelBonus;
	ptRecord->nCost += sgcatMonKillsRowsD[nRow].dwCostBonus;

	if (bDifficulty)
	{
		ptRecord->nLife += sgcatMonKillsDifficulty[bDifficulty].nLifeBonus;
		ptRecord->nDefense += sgcatMonKillsDifficulty[bDifficulty].nDefenseBonus;
		ptRecord->nLevel += sgcatMonKillsDifficulty[bDifficulty].nLevelBonus;
		ptRecord->nDamageMin *= sgcatMonKillsDifficulty[bDifficulty].nDamageMinFactor;
		ptRecord->nDamageMax *= sgcatMonKillsDifficulty[bDifficulty].nDamageMaxFactor;
		ptRecord->nSkillLevel += sgcatMonKillsDifficulty[bDifficulty].nSkillLevelBonus;
		ptRecord->nCost *= sgcatMonKillsDifficulty[bDifficulty].nCostFactor;
	}
	return TRUE;
}

static const WORD scawHireStrings[9] = { 0, 3371, 3372, 11090, 11088, 11089, 3377, 3376, 3375 };

Unicode *__fastcall MonsterKillsLogGetString(int nIndex)
{
	if (nIndex >= 0 && nIndex < arrsize(scawHireStrings) && scawHireStrings[nIndex] != 0)
		return StrGetStringByIndex(scawHireStrings[nIndex]);
	return NULL;
}

/* STAND-IN: dead function (1.14d has it without a caller): 00663740 */
void __stdcall HirelingNothing(DWORD dwUnused)
{
}

int __fastcall MonsterKillsLogClassify(BOOL bExpansion, DWORD dwClassId, WORD wNameString)
{
	PTHIRELINGTXT ptRow;

	ptRow = MonsterTblsFindHirelingByClass(bExpansion, dwClassId, NULL);
	if (ptRow != NULL)
		return ptRow->act - 1;
	ptRow = MonsterTblsFindHirelingByName(bExpansion, wNameString, NULL);
	if (ptRow != NULL)
		return ptRow->act - 1;
	return 0;
}

int __stdcall MonsterKillsLogCalcExperience(int nLevel, int nFactor)
{
	return (nLevel + 1) * nLevel * nLevel * nFactor;
}

DWORD __stdcall MonsterKillsLogCalcReviveCost(HUNIT hUnit)
{
	int nLevel;
	DWORD dwCost;

	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	dwCost = nLevel * nLevel / 2 * 15;
	if (dwCost > 50000)
		return 50000;
	return dwCost;
}
