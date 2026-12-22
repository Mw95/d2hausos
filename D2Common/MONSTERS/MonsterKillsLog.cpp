#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\Monsters\\MonsterKillsLog.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
#include "D2Macros.h"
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

int gnMonKillsUnreadA = 6;
static int sgcanMonKillsBaseA[4] = { 0, 2, 4, 0 };
static int sgcanMonKillsRangeA[4] = { 2, 2, 2, 0 };
int gnMonKillsUnreadB = 6;
static int sgcanMonKillsBaseB[4] = { 0, 2, 4, 0 };
static int sgcanMonKillsRangeB[4] = { 2, 2, 2, 0 };
int gnMonKillsUnreadC = 6;
static int sgcanMonKillsBaseC[4] = { 0, 2, 4, 0 };
static int sgcanMonKillsRangeC[4] = { 2, 2, 2, 0 };
int gnMonKillsUnreadD = 12;
static int sgcanMonKillsBaseD[4] = { 0, 3, 6, 0 };
static int sgcanMonKillsRangeD[4] = { 3, 3, 6, 0 };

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

struct MONKILLSRECORD
{
 	int			nKind;
 	DWORD		dwComponentTR;
 	DWORD		dwComponentHD;
 	DWORD		dwComponentLH;
 	DWORD		dwComponentSH;
 	DWORD		dwComponentRH;
 	int			nLife;
 	int			nDefense;
 	int			nLevel;
 	int			nDamageMin;
 	int			nDamageMax;
 	DWORD		nHireSpecial;
 	int			nSkillLevel;
 	int			nCost;
 	WORD		wFlags;
};
typedef struct MONKILLSRECORD MONKILLSRECORD, *PTMONKILLSRECORD;

void __fastcall SeedInit(D2SEED *ptSeed);
void __fastcall SeedSet(D2SEED *ptSeed, DWORD dwSeed);
DWORD __fastcall SeedRand(D2SEED *ptSeed, DWORD nMax);

PTHIRELINGTXT __stdcall MonsterTblsFindNextHireling(int nAct, int nDifficulty, PTHIRELINGTXT ptPrev);
PTHIRELINGTXT __stdcall MonsterTblsFindHirelingByName(WORD wName, PTHIRELINGTXT ptPrev);
PTHIRELINGTXT __stdcall MonsterTblsFindHirelingByClass(int nClass, PTHIRELINGTXT ptPrev);
int __stdcall MonsterKillsLogCalcExperience(int nLevel, int nFactor);

struct HIREOFFER
{
	int nId;
	int nLevel;
	int nLife;
	int nStrength;
	int nDexterity;
	int nCost;
	int nExperience;
	int nDefense;
	int nDamageMin;
	int nDamageMax;
	int nShare;
	int nResist;
	int nDescription;
	BOOL fValid;
	WORD wFlags;
};
typedef struct HIREOFFER HIREOFFER, *PTHIREOFFER;

#define MAX_HIRE_ROWS 16

BOOL __fastcall MonsterKillsLogRollHireling(HUNIT hPlayer, DWORD dwSeed, int nAct, int nDifficulty, PTHIREOFFER ptOffer)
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
	aptRows[0] = NULL;
	for (ptRow = MonsterTblsFindNextHireling(nAct, nDifficulty, NULL); ptRow != NULL; ptRow = MonsterTblsFindNextHireling(nAct, nDifficulty, ptRow))
		aptRows[nRows++] = ptRow;
	if (nRows == 0)
		return FALSE;
	ptRow = aptRows[SeedRand(&tSeed, nRows)];
	ptOffer->nId = ptRow->id;
	nPlayerLevel = D2CommonStatsUnitGetValue(hPlayer, 12);
	nBonus = SeedRand(&tSeed, 5);
	nLevel = ptRow->level + nBonus;
	if (nLevel >= nPlayerLevel)
		nBonus += nPlayerLevel - nLevel;
	nLevel = ptRow->level + nBonus;
	ptOffer->nLevel = nLevel;
	ptOffer->nLife = ptRow->hp + ptRow->hp_lvl * nBonus;
	ptOffer->nLife = max(ptOffer->nLife, 40);
	ptOffer->nStrength = ptRow->str + (ptRow->str_lvl * nBonus >> 3);
	ptOffer->nStrength = max(ptOffer->nStrength, 10);
	ptOffer->nDexterity = ptRow->dex + (ptRow->dex_lvl * nBonus >> 3);
	ptOffer->nDexterity = max(ptOffer->nDexterity, 10);
	ptOffer->nCost = ptRow->gold * (nBonus * 15 + 100) / 100;
	ptOffer->nCost = max(ptRow->gold, ptOffer->nCost);
	ptOffer->nExperience = MonsterKillsLogCalcExperience(nLevel, ptRow->exp_lvl);
	ptOffer->nExperience = max(ptOffer->nExperience, 0);
	ptOffer->nDefense = ptRow->defense + ptRow->def_lvl * nBonus;
	ptOffer->nDefense = max(ptOffer->nDefense, 0);
	ptOffer->nDamageMin = ptRow->dmg_min + (ptRow->dmg_lvl * nBonus >> 3);
	ptOffer->nDamageMin = max(ptOffer->nDamageMin, 0);
	ptOffer->nDamageMax = ptRow->dmg_max + (ptRow->dmg_lvl * nBonus >> 3);
	ptOffer->nDamageMax = max(ptOffer->nDamageMax, 1);
	ptOffer->nShare = ptRow->share;
	ptOffer->nShare = max(ptOffer->nShare, 0);
	ptOffer->nResist = ptRow->resist;
	ptOffer->nResist = max(ptOffer->nResist, 0);
	ptOffer->nDescription = ptRow->hiredesc;
	ptOffer->fValid = TRUE;
	ptOffer->wFlags = 0;
	return TRUE;
}

BOOL __fastcall MonsterKillsLogRollRecord(DWORD dwSeed, PTMONKILLSRECORD ptRecord, BYTE bDifficulty)
{
	D2SEED tSeed;
	int nKind;
	int nRow;
	int nBase;
	int nHireSpecial;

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

	nBase = sgcanMonKillsBaseA[nKind];
	nRow = (sgcanMonKillsRangeA[nKind] ? (int)SeedRand(&tSeed, sgcanMonKillsRangeA[nKind]) : 0) + nBase;
	ptRecord->dwComponentTR = sgcatMonKillsRowsA[nRow].dwComponent;
	ptRecord->nLife = sgcatMonKillsRowsA[nRow].dwStatValue;
	ptRecord->nLevel += sgcatMonKillsRowsA[nRow].dwLevelBonus;
	ptRecord->nCost += sgcatMonKillsRowsA[nRow].dwCostBonus;

	nBase = sgcanMonKillsBaseB[nKind];
	nRow = (sgcanMonKillsRangeB[nKind] ? (int)SeedRand(&tSeed, sgcanMonKillsRangeB[nKind]) : 0) + nBase;
	ptRecord->dwComponentHD = sgcatMonKillsRowsB[nRow].dwComponent;
	ptRecord->nDefense = sgcatMonKillsRowsB[nRow].dwStatValue;
	ptRecord->nLevel += sgcatMonKillsRowsB[nRow].dwLevelBonus;
	ptRecord->nCost += sgcatMonKillsRowsB[nRow].dwCostBonus;

	nBase = sgcanMonKillsBaseC[nKind];
	nRow = (sgcanMonKillsRangeC[nKind] ? (int)SeedRand(&tSeed, sgcanMonKillsRangeC[nKind]) : 0) + nBase;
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

	nBase = sgcanMonKillsBaseD[nKind];
	nRow = (sgcanMonKillsRangeD[nKind] ? (int)SeedRand(&tSeed, sgcanMonKillsRangeD[nKind]) : 0) + nBase;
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

static const WORD scawHireStrings[9] = { 0, 3371, 3372, 11003, 11001, 11002, 3377, 3376, 3375 };

WCHAR * __fastcall MonsterKillsLogGetString(int nIndex)
{
	if (nIndex >= 0 && nIndex < arrsize(scawHireStrings) && scawHireStrings[nIndex] != 0)
		return (WCHAR *)D2LangStrGetStringByIndex(scawHireStrings[nIndex]);
	return NULL;
}

int __fastcall MonsterKillsLogClassify(DWORD dwClassId, WORD wNameString)
{
	PTHIRELINGTXT ptRow;

	ptRow = MonsterTblsFindHirelingByClass(dwClassId, NULL);
	if (ptRow != NULL)
		return ptRow->act - 1;
	ptRow = MonsterTblsFindHirelingByName(wNameString, NULL);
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
	DWORD dwCost;

	dwCost = D2CommonStatsUnitGetValue(hUnit, 12);
	dwCost = dwCost * dwCost * 15;
	if (dwCost > 50000)
		return 50000;
	return dwCost;
}

void __stdcall MonsterKillsLogSetFlags(DWORD dwPlayer, int eType)
{
	DWORD *pdw;

	pdw = (DWORD *)D2CommonUnitGetPlrInfo(dwPlayer);
#line 25
	D2ASSERT(eType < NUM_MONSTERCLASS);
	pdw[10 + eType] |= 0xF0000000;
}

void __stdcall MonsterKillsLogIncrement(DWORD dwPlayer, int eType)
{
	DWORD *pdw;
	DWORD dwFlags, dwOldCount;

	pdw = (DWORD *)D2CommonUnitGetPlrInfo(dwPlayer);
#line 38
	D2ASSERT(eType < NUM_MONSTERCLASS);
	dwFlags = pdw[10 + eType] & 0xF0000000;
	dwOldCount = pdw[10 + eType] & 268435455;
	pdw[10 + eType] = dwOldCount + 1;
	if (dwOldCount > 1000000)
		pdw[10 + eType] = 1000000;
	pdw[10 + eType] |= dwFlags;
}

DWORD __stdcall MonsterKillsLogGetCount(DWORD dwPlayer, int eType)
{
	DWORD *pdw;

	pdw = (DWORD *)D2CommonUnitGetPlrInfo(dwPlayer);
#line 58
	D2ASSERT(eType < NUM_MONSTERCLASS);
	return pdw[10 + eType] & 268435455;
}

BOOL __stdcall MonsterKillsLogTestFlags(DWORD dwPlayer, int eType)
{
	DWORD *pdw;

	pdw = (DWORD *)D2CommonUnitGetPlrInfo(dwPlayer);
#line 72
	D2ASSERT(eType < NUM_MONSTERCLASS);
	return (pdw[10 + eType] & 0xF0000000) != 0;
}

void __stdcall MonsterKillsLogClearRecord(DWORD dwPlayer)
{
	DWORD *pdw;
	int i;

	pdw = (DWORD *)D2CommonUnitGetPlrInfo(dwPlayer);
	for (i = 0; i < NUM_MONSTERCLASS; i++)
		pdw[10 + i] = 0;
}
