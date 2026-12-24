/* The statement logic of the functions of the mods, those that choose and copy them and those that spawn bosses and their followers, MonsterUniqueModInitResist, MonsterUniqueRollChampionMod, MonsterUniqueModInitStats and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterUnique.cpp"

#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "MonsterUnique.h"
#include "Monster.h"
#include "MonsterRead.h"
#include "MonsterMode.h"
#include "MonsterMsg.h"
#include "../GAME/Event.h"
#include "../ITEMS/Items.h"
#include "../ITEMS/ItemMode.h"
#include "../MISSILES/Missiles.h"
#include "../PLAYER/PlayerPets.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/QuestsFX.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillSor.h"
#include "Fog.h"
#include "MinMax.h"
#include "../AI/AiTatics.h"
#include "../AI/AiUtil.h"
#include "MonsterSpawn.h"

#define MODE_MISSILEFIRE	5
#define UNIQUE_MAX_MODS		9
#define NUM_DIFFICULTY_LEVELS	3
#define NUM_UNIQUE_MODS		43
#define NUM_UNIQUE_AURAS	8
#define MONLVL_DAMAGE(ptLevel, nSet, nDifficulty)	(((int (*)[NUM_DIFFICULTY_LEVELS])(ptLevel)->DM)[nSet][nDifficulty])
#define NUM_MODE_CALLS		6

typedef void (__fastcall *PFNUNIQUEMODMODE)(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
typedef void (__fastcall *PFNUNIQUEMODINIT)(UNIT *hUnit, int eMod, BOOL fCount);

struct UNIQUEAURA
{
	int			nMinLevel;
	int			nBase;
	int			nMultiply;
	int			nDivide;
	int			nSkill;
};

static const int saeBaseMods[4] = { 1, 2, 3, 4 };
static const int sganBoltX[4] = { 0, 1, 0, -1 };
static const int sganBoltY[4] = { -1, 0, 1, 0 };

void __fastcall MonsterUniqueAlwaysRunOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);

__inline MONUMODTXT *MonUModGetRec(int nMod)
{
	MONUMODTXT *ptMod;
	int nCount;

	nCount = sgptDataTables->nNumMonUMods;
	if (nMod >= nCount)
		return NULL;
	ptMod = sgptDataTables->ptMonUModTxt;
	ptMod += nMod;
	return ptMod;
}

__inline int MonUModGetCount()
{
	return sgptDataTables->nNumMonUMods;
}

__inline DWORD MonsterUniqueTestMonType(UNIT *hUnit, int nType)
{
	MONSTATS *ptStats;
	int nClass;
	int nWord;

	if (hUnit == NULL || UnitGetType(hUnit) != UNIT_MONSTER)
		return 0;
	nClass = UnitGetClass(hUnit);
	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return 0;
	if (ptStats->MonType < 0)
		return 0;
	if ( ptStats->MonType >= sgptDataTables->nNumMonTypes)
		return 0;
	if (nType < 0)
		return 0;
	if ( nType >= sgptDataTables->nNumMonTypes)
		return 0;
	nWord = sgptDataTables->nMonTypeEquivWords * nType + (ptStats->MonType >> 5);
	return sgptDataTables->pdwMonTypeEquivBits[nWord] & gdwBitMasks[ptStats->MonType & 31];
}

int MonUModGetConstant(int nRow)
{
	MONUMODTXT *ptMod;

	if (nRow < 0 || nRow >= sgptDataTables->nNumMonUMods)
		return 0;
	ptMod = MonUModGetRec(nRow);
	if (ptMod == NULL)
		return 0;
	return ptMod->constants;
}

__inline void MonsterUniqueAddLife(UNIT *hUnit, int nPercent)
{
	int nLife;

	nLife = StatsUnitCalcMaxHp(hUnit);
	nLife += UnitCalcPercent(nLife, nPercent, 100);
	StatsUnitSetValue(hUnit, STATS_MAXHP, nLife, 0);
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLife, 0);
}

__inline MONSTERDATA *MonsterUniqueReadData(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;

	if (hUnit == NULL)
		return NULL;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		ptMonster = hUnit->uTypeData.ptMonsterData;
		if (ptMonster == NULL)
			return NULL;
		return ptMonster;
	}
	return NULL;
}

__inline void MonsterUniqueClearTypeFlags(UNIT *hUnit, WORD wFlags)
{
	if (UnitGetType(hUnit) == UNIT_MONSTER && hUnit->uTypeData.ptMonsterData != NULL)
		hUnit->uTypeData.ptMonsterData->wTypeFlags &= ~wFlags;
}

__inline void MonsterUniqueSetNameSeed(UNIT *hUnit, WORD wNameSeed)
{
	if (UnitGetType(hUnit) == UNIT_MONSTER && hUnit->uTypeData.ptMonsterData != NULL)
		hUnit->uTypeData.ptMonsterData->wNameSeed = wNameSeed;
}

void __fastcall MonsterSetUnitFlags(UNIT *hUnit, DWORD dwMask, BOOL bSet)
{
	if (hUnit == NULL)
		return;
	if (bSet)
		hUnit->dwFlags0 |= dwMask;
	else
		hUnit->dwFlags0 &= ~dwMask;
}

BYTE *__fastcall MonsterUnitGetUniqueMods(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;

	ptMonster = MonsterUniqueReadData(hUnit);
	if (ptMonster == NULL)
		return NULL;
	return ptMonster->abUniqueMods;
}

WORD __fastcall MonsterUnitGetNameNumber(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(hUnit);
	if (ptMonster == NULL)
		return 5382;
	return ptMonster->wNameSeed;
}

BOOL __fastcall MonsterUniqueTestFlags(UNIT *hUnit, WORD wFlags)
{
	MONSTERDATA *ptMonster;

	ptMonster = MonsterUniqueReadData(hUnit);
	if (ptMonster == NULL)
		return FALSE;
	if (ptMonster->wTypeFlags & wFlags)
		return TRUE;
	return FALSE;
}

void __fastcall MonsterUniqueSetFlags(UNIT *hUnit, WORD wFlags, BOOL bSet)
{
	MONSTERDATA *ptMonster;

	ptMonster = MonsterUniqueReadData(hUnit);
	if (ptMonster == NULL)
		return;
	if (bSet)
		ptMonster->wTypeFlags |= wFlags;
	else
		ptMonster->wTypeFlags &= ~wFlags;
}

short __fastcall MonsterUnitGetSuperUnique(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(hUnit);
	if (ptMonster == NULL)
		return -1;
	return ptMonster->wSuperUnique;
}

void MonsterUniqueSetSuperUnique(UNIT *hUnit, short nSuper)
{
	if (UnitGetType(hUnit) == UNIT_MONSTER && hUnit->uTypeData.ptMonsterData != NULL)
		hUnit->uTypeData.ptMonsterData->wSuperUnique = nSuper;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005a0280) */
int __fastcall MonsterUniqueGetChampionMod(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;
	MONUMODTXT *ptMod;
	int i;

	if (!UnitReadMonsterData(hUnit))
		return 0;
	ptMonster = hUnit->uTypeData.ptMonsterData;
	if (!(ptMonster->wTypeFlags & MONUNIQUE_CHAMPION))
		return 0;
	for (i = 0; i < 9; i++)
	{
		if (!ptMonster->abUniqueMods[i])
			return 0;
		ptMod = MonUModGetRec(ptMonster->abUniqueMods[i]);
		if (ptMod == NULL)
			return 0;
		if (ptMod->champion)
			return ptMonster->abUniqueMods[i];
	}
	return 0;
}

BOOL __fastcall MonsterUnitHasUniqueMods(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;

	if (UnitReadMonsterData(hUnit) == NULL)
		return FALSE;
	ptMonster = hUnit->uTypeData.ptMonsterData;
	return ptMonster->abUniqueMods[0] != 0;
}

int __fastcall MonsterUniqueGetSuperUnique(GAME *ptGame, UNIT *hUnit)
{
	MONSTERDATA *ptMonster;
	short nSuper;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return -1;
	ptMonster = MonsterUniqueReadData(hUnit);
	if (ptMonster == NULL || !(ptMonster->wTypeFlags & MONUNIQUE_SUPER))
		return -1;
	ptMonster = MonsterUniqueReadData(hUnit);
	nSuper = ptMonster == NULL ? -1 : ptMonster->wSuperUnique;
	return nSuper;
}

void __fastcall MonsterUniqueModInitId(UNIT *hUnit, int eMod, BOOL fCount)
{
	DWORD dwRoll;

	if (hUnit == NULL || !fCount)
		return;
	dwRoll = SeedStep(&hUnit->tSeed);
	if (UnitGetType(hUnit) != UNIT_MONSTER || hUnit->uTypeData.ptMonsterData == NULL)
		return;
	hUnit->uTypeData.ptMonsterData->wNameSeed = (WORD)dwRoll;
}

void __fastcall MonsterUniqueModInitLife(UNIT *hUnit, int eMod, BOOL fCount)
{
	GAME *ptGame;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return;
	if (ptGame->bDifficultyLevel >= NUM_DIFFICULTY_LEVELS)
		return;
	if (!fCount)
	{
		MonsterUniqueAddLife(hUnit, MonUModGetConstant(ptGame->bDifficultyLevel + 1));
		return;
	}
	if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_CHAMPION))
		MonsterUniqueAddLife(hUnit, MonUModGetConstant(ptGame->bDifficultyLevel + 4));
	else
		MonsterUniqueAddLife(hUnit, MonUModGetConstant(ptGame->bDifficultyLevel + 7));
	StatsUnitSetValue(hUnit, STATS_HPREGEN, 0, 0);
}

void __fastcall MonsterUniqueModInitLevel(UNIT *hUnit, int eMod, BOOL fCount)
{
	DWORD dwExperience;
	int nLevel;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nLevel += 3;
	StatsUnitSetValue(hUnit, STATS_LEVEL, nLevel, 0);
	dwExperience = StatsUnitGetBaseValue(hUnit, STATS_EXPERIENCE, 0);
	dwExperience *= 5;
	StatsUnitSetValue(hUnit, STATS_EXPERIENCE, dwExperience, 0);
}

void __fastcall MonsterUniqueModInitChampion(UNIT *hUnit, int eMod, BOOL fCount)
{
	DIFFICULTYLEVELSTXT *ptDifficulty;
	MONSTATS *ptStats;
	GAME *ptGame;
	DWORD dwExperience;
	int nDamage;
	int nToHit;
	int nPercent;
	short nVelocity;
	int nLevel;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return;
	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptStats == NULL || !fCount)
		return;
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0) - 1;
	StatsUnitSetValue(hUnit, STATS_LEVEL, nLevel, 0);
	dwExperience = StatsUnitGetBaseValue(hUnit, STATS_EXPERIENCE, 0);
	StatsUnitSetValue(hUnit, STATS_EXPERIENCE, dwExperience - dwExperience / 5 * 2, 0);
	nDamage = MonUModGetConstant(11);
	nToHit = MonUModGetConstant(10);
	ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (ptDifficulty)
	{
		nDamage = ptDifficulty->ChampionDamageBonus * nDamage / 100;
		nToHit = ptDifficulty->ChampionDamageBonus * nToHit / 100;
	}
	StatsUnitAddValue(hUnit, STATS_DAMAGEPERCENT, nDamage, 0);
	StatsUnitAddValue(hUnit, STATS_ITEM_TOHIT_PERCENT, nToHit, 0);
	nVelocity = ptStats->nVelocity;
	if (nVelocity <= 0 || eMod == UNIQUEMOD_GHOSTLY)
		return;
	switch (eMod)
	{
	case UNIQUEMOD_GHOSTLY:
		StatsUnitAddValue(hUnit, STATS_VELOCITYPERCENT, -33, 0);
		break;
	case UNIQUEMOD_FANATIC:
		nPercent = 2048 / nVelocity - 128;
		if (nPercent <= 10)
			nPercent = 10;
		else if (nPercent >= 100)
			nPercent = 100;
		StatsUnitAddValue(hUnit, STATS_VELOCITYPERCENT, nPercent, 0);
		break;
	default:
		StatsUnitAddValue(hUnit, STATS_VELOCITYPERCENT, 20, 0);
		break;
	}
}

void __fastcall MonsterUniqueModInitGhostly(UNIT *hUnit, int eMod, BOOL fCount)
{
	MONLVLTXT *ptLevel;
	GAME *ptGame;
	int nDifficulty;
	int nLevel;
	int nBase;
	int nSet;
	int nMin;
	int nMax;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL || !fCount)
		return;
	MonsterUniqueSetFlags(hUnit, MONUNIQUE_GHOSTLY, TRUE);
	StatsUnitSetValue(hUnit, STATS_DAMAGERESIST, 80, 0);
	MonsterUniqueModInitChampion(hUnit, eMod, fCount);
	nDifficulty = D2Clamp(ptGame->bDifficultyLevel, 0, 2);
	nSet = GameHasLadderRules(ptGame);
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nLevel = D2Clamp(nLevel, 1, MonLvlGetCount() - 1);
	ptLevel = MonLvlGetRec(nLevel);
	if (ptLevel == NULL)
		return;
	nBase = MONLVL_DAMAGE(ptLevel, nSet, nDifficulty);
	nMin = MonUModGetConstant(nDifficulty + 22) * nBase / 100;
	nMax = MonUModGetConstant(nDifficulty + 25) * nBase / 100;
	StatsUnitAddValue(hUnit, STATS_COLDMINDAM, nMin, 0);
	StatsUnitAddValue(hUnit, STATS_COLDMAXDAM, nMax, 0);
	StatsUnitAddValue(hUnit, STATS_COLDLENGTH, 150, 0);
}

void __fastcall MonsterUniqueModInitFanatic(UNIT *hUnit, int eMod, BOOL fCount)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER || !fCount)
		return;
	StatsUnitSetValue(hUnit, STATS_ITEM_ARMOR_PERCENT, -70, 0);
	MonsterUniqueModInitChampion(hUnit, eMod, fCount);
}

void __fastcall MonsterUniqueModInitPossessed(UNIT *hUnit, int eMod, BOOL fCount)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER || !fCount)
		return;
	MonsterUniqueSetFlags(hUnit, MONUNIQUE_POSSESSED, TRUE);
	MonsterUniqueAddLife(hUnit, 100);
	MonsterUniqueModInitChampion(hUnit, eMod, fCount);
}

void __fastcall MonsterUniqueModInitBerserk(UNIT *hUnit, int eMod, BOOL fCount)
{
	DIFFICULTYLEVELSTXT *ptDifficulty;
	GAME *ptGame;
	int nDamage;
	int nToHit;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL || !fCount)
		return;
	MonsterUniqueAddLife(hUnit, -75);
	nDamage = 300;
	nToHit = 300;
	ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (ptDifficulty)
	{
		nDamage = ptDifficulty->ChampionDamageBonus * nDamage / 100;
		nToHit = ptDifficulty->ChampionDamageBonus * nToHit / 100;
	}
	StatsUnitAddValue(hUnit, STATS_DAMAGEPERCENT, nDamage, 0);
	StatsUnitAddValue(hUnit, STATS_ITEM_TOHIT_PERCENT, nToHit, 0);
}

void __fastcall MonsterUniqueModInitAlwaysRun(UNIT *hUnit, int eMod, BOOL fCount)
{
	GAME *ptGame;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return;
	EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 75, 0, 0);
}

static __inline BOOL MonsterUniqueRaiseResist(UNIT *hUnit, int nStat, int nResist, int nMost, int nAdd, int *pnCount)
{
	if (nResist < nMost)
	{
		nResist += nAdd;
		StatsUnitSetValue(hUnit, nStat, nResist, 0);
		if (nResist >= 100)
			(*pnCount)++;
	}
	return *pnCount < 2;
}

void __fastcall MonsterUniqueModInitResist(UNIT *hUnit, int eMod, BOOL fCount)
{
	int nDefence;
	int nFire, nLight, nCold, nPoison, nDamage, nMagic, nCount;

	if (UnitGetType(hUnit) != UNIT_MONSTER || !fCount)
		return;
	if (eMod == 28)
	{
		nDefence = 2 * StatsUnitGetValue(hUnit, STATS_ARMORCLASS, 0);
		StatsUnitSetValue(hUnit, STATS_ARMORCLASS, nDefence, 0);
	}
	nCount = 0;
	nFire = StatsUnitGetValue(hUnit, STATS_FIRERESIST, 0);
	nLight = StatsUnitGetValue(hUnit, STATS_LIGHTRESIST, 0);
	nCold = StatsUnitGetValue(hUnit, STATS_COLDRESIST, 0);
	nPoison = StatsUnitGetValue(hUnit, STATS_POISONRESIST, 0);
	nDamage = StatsUnitGetValue(hUnit, STATS_DAMAGERESIST, 0);
	nMagic = StatsUnitGetValue(hUnit, STATS_MAGICRESIST, 0);
	if (nFire >= 100)
		nCount++;
	if (nLight >= 100)
		nCount++;
	if (nCold >= 100)
		nCount++;
	if (nPoison >= 100)
		nCount++;
	if (nDamage >= 100)
		nCount++;
	if (nMagic >= 100)
		nCount++;
	if (nCount >= 2)
		return;
	if (eMod == 8)
	{
		if (!MonsterUniqueRaiseResist(hUnit, STATS_COLDRESIST, nCold, 100, 40, &nCount))
			return;
		if (!MonsterUniqueRaiseResist(hUnit, STATS_FIRERESIST, nFire, 100, 40, &nCount))
			return;
		if (!MonsterUniqueRaiseResist(hUnit, STATS_LIGHTRESIST, nLight, 100, 40, &nCount))
			return;
	}
	else if (eMod == 9)
		StatsUnitSetValue(hUnit, STATS_FIRERESIST, nFire + 75, 0);
	else if (eMod == 18)
		StatsUnitSetValue(hUnit, STATS_COLDRESIST, nCold + 75, 0);
	else if (eMod == 17)
		StatsUnitSetValue(hUnit, STATS_LIGHTRESIST, nLight + 75, 0);
	else if (eMod == 23)
		StatsUnitSetValue(hUnit, STATS_POISONRESIST, nPoison + 75, 0);
	else if (eMod == 25)
		StatsUnitSetValue(hUnit, STATS_MAGICRESIST, nMagic + 20, 0);
	else if (eMod == 27)
	{
		if (!MonsterUniqueRaiseResist(hUnit, STATS_COLDRESIST, nCold, 75, 20, &nCount))
			return;
		if (!MonsterUniqueRaiseResist(hUnit, STATS_FIRERESIST, nFire, 75, 20, &nCount))
			return;
		if (!MonsterUniqueRaiseResist(hUnit, STATS_LIGHTRESIST, nLight, 75, 20, &nCount))
			return;
	}
	else if (eMod == 28)
		StatsUnitSetValue(hUnit, STATS_DAMAGERESIST, nDamage + 50, 0);
}

void __fastcall MonsterUniqueModInitSkill(UNIT *hUnit, int eMod, BOOL fCount)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER || !fCount)
		return;
	SkillsSetLevel(hUnit, SKILL_MONTELEPORT, 1, 1);
	SkillsSetNodeMode(SkillsFindByKeyAnyItem(hUnit, SKILL_MONTELEPORT), 4);
	AiSetMonTeleportFlag(hUnit, TRUE);
}

void __fastcall MonsterUniqueModInitAura(UNIT *hUnit, int eMod, BOOL fCount)
{
	static struct UNIQUEAURA satAuras[NUM_UNIQUE_AURAS] =
	{
		{ 0, 0, 1, 6, 98 }, { 0, 0, 1, 6, 102 }, { 0, 0, 1, 5, 108 }, { 0, 0, 1, 7, 114 }, { 0, 0, 1, 8, 123 }, { 0, 0, 1, 8, 122 }, { 20, 0, 1, 8, 118 },
		{ 999, 0, 0, 1, 103 },
	};
	D2SEED tSeed;
	WORD wName;
	int nLevel;
	int nCount;
	int nIndex;
	int nSkillLevel;
	int i;

	if (UnitGetType(hUnit) != UNIT_MONSTER || !fCount)
		return;
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	if (nLevel <= 0)
		nLevel = 1;
	nCount = 0;
	for (i = 0; i < NUM_UNIQUE_AURAS; i++)
		if (satAuras[i].nMinLevel <= nLevel)
			nCount++;
	if (!nCount)
		nCount = 1;
	wName = MonsterUnitGetNameNumber(hUnit);
	SeedInit(&tSeed);
	SeedSet(&tSeed, wName);
	nIndex = SeedRoll(&tSeed, nCount);
	if (MonsterUnitGetSuperUnique(hUnit) == 37)
		nIndex = 5;
	nSkillLevel = (satAuras[nIndex].nBase + nLevel) * satAuras[nIndex].nMultiply / satAuras[nIndex].nDivide;
	if (nSkillLevel <= 1)
		nSkillLevel = 1;
	else if (nSkillLevel >= 99)
		nSkillLevel = 99;
	SkillsSetLevel(hUnit, satAuras[nIndex].nSkill, nSkillLevel, 1);
	SkillsSetCurrent(hUnit, FALSE, satAuras[nIndex].nSkill, -1);
}

void __fastcall MonsterUniqueModInitStrong(UNIT *hUnit, int eMod, BOOL fCount)
{
	DIFFICULTYLEVELSTXT *ptDifficulty;
	GAME *ptGame;
	int nDamage;
	int nToHit;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return;
	if (fCount)
	{
		nDamage = MonUModGetConstant(15);
		nToHit = MonUModGetConstant(13);
	}
	else
	{
		nDamage = MonUModGetConstant(14);
		nToHit = MonUModGetConstant(12);
	}
	ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (ptDifficulty)
	{
		nDamage = ptDifficulty->ChampionDamageBonus * nDamage / 100;
		nToHit = ptDifficulty->ChampionDamageBonus * nToHit / 100;
	}
	StatsUnitAddValue(hUnit, STATS_DAMAGEPERCENT, nDamage, 0);
	StatsUnitAddValue(hUnit, STATS_ITEM_TOHIT_PERCENT, nToHit, 0);
}

void __fastcall MonsterUniqueModInitFast(UNIT *hUnit, int eMod, BOOL fCount)
{
	MONSTATS *ptStats;
	short nVelocity;
	int nPercent;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptStats == NULL)
		return;
	nVelocity = ptStats->nVelocity;
	if (nVelocity <= 0)
		return;
	nPercent = 2048 / nVelocity - 128;
	if (nPercent <= 10)
		nPercent = 10;
	else if (nPercent >= 100)
		nPercent = 100;
	StatsUnitAddValue(hUnit, STATS_VELOCITYPERCENT, nPercent, 0);
}

void __fastcall MonsterUniqueModInitFire(UNIT *hUnit, int eMod, BOOL fCount)
{
	MONLVLTXT *ptLevel;
	GAME *ptGame;
	int nDifficulty;
	int nLevel;
	int nBase;
	int nSet;
	int nMin;
	int nMax;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return;
	nDifficulty = D2Clamp(ptGame->bDifficultyLevel, 0, 2);
	nSet = GameHasLadderRules(ptGame);
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nLevel = D2Clamp(nLevel, 1, MonLvlGetCount() - 1);
	ptLevel = MonLvlGetRec(nLevel);
	if (ptLevel == NULL)
		return;
	nBase = MONLVL_DAMAGE(ptLevel, nSet, nDifficulty);
	if (fCount)
	{
		nMin = MonUModGetConstant(nDifficulty + 28) * nBase / 100;
		nMax = MonUModGetConstant(nDifficulty + 31) * nBase / 100;
	}
	else
	{
		nMin = MonUModGetConstant(nDifficulty + 16) * nBase / 100;
		nMax = MonUModGetConstant(nDifficulty + 19) * nBase / 100;
	}
	StatsUnitAddValue(hUnit, STATS_FIREMINDAM, nMin, 0);
	StatsUnitAddValue(hUnit, STATS_FIREMAXDAM, nMax, 0);
	MonsterUniqueModInitResist(hUnit, eMod, fCount);
}

void __fastcall MonsterUniqueModInitLightning(UNIT *hUnit, int eMod, BOOL fCount)
{
	MONLVLTXT *ptLevel;
	GAME *ptGame;
	int nDifficulty;
	int nLevel;
	int nBase;
	int nSet;
	int nMin;
	int nMax;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return;
	nDifficulty = D2Clamp(ptGame->bDifficultyLevel, 0, 2);
	nSet = GameHasLadderRules(ptGame);
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nLevel = D2Clamp(nLevel, 1, MonLvlGetCount() - 1);
	ptLevel = MonLvlGetRec(nLevel);
	if (ptLevel == NULL)
		return;
	nBase = MONLVL_DAMAGE(ptLevel, nSet, nDifficulty);
	if (fCount)
	{
		nMin = MonUModGetConstant(nDifficulty + 28) * nBase / 100;
		nMax = MonUModGetConstant(nDifficulty + 31) * nBase / 100;
	}
	else
	{
		nMin = MonUModGetConstant(nDifficulty + 16) * nBase / 100;
		nMax = MonUModGetConstant(nDifficulty + 19) * nBase / 100;
	}
	StatsUnitAddValue(hUnit, STATS_LIGHTMINDAM, nMin, 0);
	StatsUnitAddValue(hUnit, STATS_LIGHTMAXDAM, nMax, 0);
	MonsterUniqueModInitResist(hUnit, eMod, fCount);
}

void __fastcall MonsterUniqueModInitCold(UNIT *hUnit, int eMod, BOOL fCount)
{
	MONLVLTXT *ptLevel;
	GAME *ptGame;
	int nDifficulty;
	int nLevel;
	int nBase;
	int nSet;
	int nMin;
	int nMax;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return;
	nDifficulty = D2Clamp(ptGame->bDifficultyLevel, 0, 2);
	nSet = GameHasLadderRules(ptGame);
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nLevel = D2Clamp(nLevel, 1, MonLvlGetCount() - 1);
	ptLevel = MonLvlGetRec(nLevel);
	if (ptLevel == NULL)
		return;
	nBase = MONLVL_DAMAGE(ptLevel, nSet, nDifficulty);
	if (fCount)
	{
		nMin = MonUModGetConstant(nDifficulty + 28) * nBase / 100;
		nMax = MonUModGetConstant(nDifficulty + 31) * nBase / 100;
	}
	else
	{
		nMin = MonUModGetConstant(nDifficulty + 16) * nBase / 100;
		nMax = MonUModGetConstant(nDifficulty + 19) * nBase / 100;
	}
	StatsUnitAddValue(hUnit, STATS_COLDMINDAM, nMin, 0);
	StatsUnitAddValue(hUnit, STATS_COLDMAXDAM, nMax, 0);
	StatsUnitAddValue(hUnit, STATS_COLDLENGTH, nLevel * 5 + 100, 0);
	MonsterUniqueModInitResist(hUnit, eMod, fCount);
}

void __fastcall MonsterUniqueModInitPoison(UNIT *hUnit, int eMod, BOOL fCount)
{
	MONLVLTXT *ptLevel;
	GAME *ptGame;
	int nDifficulty;
	int nLevel;
	int nBase;
	int nSet;
	int nMin;
	int nMax;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return;
	nDifficulty = D2Clamp(ptGame->bDifficultyLevel, 0, 2);
	nSet = GameHasLadderRules(ptGame);
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nLevel = D2Clamp(nLevel, 1, MonLvlGetCount() - 1);
	ptLevel = MonLvlGetRec(nLevel);
	if (ptLevel == NULL)
		return;
	nBase = MONLVL_DAMAGE(ptLevel, nSet, nDifficulty);
	if (fCount)
	{
		nMin = MonUModGetConstant(nDifficulty + 28) * nBase / 100;
		nMax = MonUModGetConstant(nDifficulty + 31) * nBase / 100;
	}
	else
	{
		nMin = MonUModGetConstant(nDifficulty + 16) * nBase / 100;
		nMax = MonUModGetConstant(nDifficulty + 19) * nBase / 100;
	}
	StatsUnitAddValue(hUnit, STATS_POISONMINDAM, nMin, 0);
	StatsUnitAddValue(hUnit, STATS_POISONMAXDAM, nMax, 0);
	StatsUnitAddValue(hUnit, STATS_POISONLENGTH, (nLevel * 5 + 150) * 2, 0);
	MonsterUniqueModInitResist(hUnit, eMod, fCount);
}

void __fastcall MonsterUniqueModInitManaBurn(UNIT *hUnit, int eMod, BOOL fCount)
{
	MONLVLTXT *ptLevel;
	GAME *ptGame;
	int nDifficulty;
	int nLevel;
	int nBase;
	int nSet;
	int nMin;
	int nMax;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return;
	nDifficulty = D2Clamp(ptGame->bDifficultyLevel, 0, 2);
	nSet = GameHasLadderRules(ptGame);
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nLevel = D2Clamp(nLevel, 1, MonLvlGetCount() - 1);
	ptLevel = MonLvlGetRec(nLevel);
	if (ptLevel == NULL)
		return;
	nBase = MONLVL_DAMAGE(ptLevel, nSet, nDifficulty);
	if (fCount)
	{
		nMin = MonUModGetConstant(nDifficulty + 28) * nBase / 100;
		nMax = MonUModGetConstant(nDifficulty + 31) * nBase / 100;
	}
	else
	{
		nMin = MonUModGetConstant(nDifficulty + 16) * nBase / 100;
		nMax = MonUModGetConstant(nDifficulty + 19) * nBase / 100;
	}
	StatsUnitAddValue(hUnit, STATS_MANADRAINMINDAM, nMin * 256, 0);
	StatsUnitAddValue(hUnit, STATS_MANADRAINMAXDAM, nMax * 256, 0);
	MonsterUniqueModInitResist(hUnit, eMod, fCount);
}

void __fastcall MonsterUniqueCursedOnHit(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	SKILLSTXT *ptSkill;
	DWORD nRoll;
	int nLevel;
	int nRange;

	if (!dwArg)
		return;
	nRoll = SeedStep(&hUnit->tSeed) & 3;
	if (nRoll < 1)
		return;
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0) / 5 + 1;
	if (nLevel < 1)
		nLevel = 1;
	ptSkill = SkillsGetRec(SKILL_AMPLIFY_DAMAGE);
	if (ptSkill == NULL)
		return;
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, SKILL_AMPLIFY_DAMAGE, nLevel);
	if (nRange <= 1)
		nRange = 1;
	else if (nRange >= 40)
		nRange = 40;
	SkillsCurseArea(ptGame, 3, hUnit, nLevel, nRange, MonsterUniqueCursedOnTarget);
}

void __fastcall MonsterUniqueCursedOnTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLSTXT *ptSkill;
	SKILLSTATE tHit;
	void *hStatList;
	int nValue;
	int i;

	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return;
	ptSkill = SkillsGetRec(SKILL_AMPLIFY_DAMAGE);
	if (ptSkill == NULL || ptSkill->aurastat[0] < -1 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats || ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		return;
	memset(&tHit, 0, sizeof(tHit));
	tHit.hTarget = hTarget;
	tHit.hSource = hUnit;
	tHit.nSkill = SKILL_AMPLIFY_DAMAGE;
	tHit.nLevel = nLevel;
	tHit.nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, SKILL_AMPLIFY_DAMAGE, nLevel);
	tHit.dwStatId = ptSkill->aurastat[0];
	tHit.nStatValue = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[0], SKILL_AMPLIFY_DAMAGE, nLevel);
	tHit.dwState = ptSkill->auratargetstate;
	tHit.pfnRemove = 0;
	hStatList = SkillsSetState(&tHit);
	if (hStatList == NULL)
		return;
	for (i = 1; i < 6; i++)
	{
		if (ptSkill->aurastat[i] >= 0 && ptSkill->aurastat[i] < sgptDataTables->nNumStats)
		{
			nValue = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], SKILL_AMPLIFY_DAMAGE, nLevel);
			if (nValue)
				StatsListSetValueB(hStatList, ptSkill->aurastat[i], nValue, 0);
		}
	}
}

void __fastcall MonsterUniqueFireOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg && !UnitGetMode(hUnit))
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 4, 0, 0);
}

void __fastcall MonsterUniqueFireOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONSTERLEVELSTATS tStats;
	DIFFICULTYLEVELSTXT *ptDifficulty;
	DAMAGE tDamage;
	UNIT *hMissile;
	BOOL fLadder;
	int nX, nY, nLife, nMin, nDamage;

	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	hMissile = SkillsCreateMissile(ptGame, MISSILE_MONSTERCORPSEEXPLODE, hUnit, 0, 1, 0, 0, nX, nY, 1);
	if (hMissile == NULL)
		return;
	fLadder = GameHasLadderRules(ptGame);
	memset(&tStats, 0, sizeof(tStats));
	MonsterTblsCalcLevelStats(UnitGetClass(hUnit), fLadder, ptGame->bDifficultyLevel, StatsUnitGetValue(hUnit, STATS_LEVEL, 0), 1, &tStats);
	ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (ptDifficulty == NULL)
		return;
	nLife = UnitCalcPercent(tStats.nMaxHP, ptDifficulty->MonsterCEDamagePercent, 100);
	nMin = UnitCalcPercent(nLife, 60, 100);
	nDamage = SeedRoll(&hUnit->tSeed, nLife - nMin) + nMin;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = nDamage << 6;
	tDamage.nFireDamage = nDamage << 6;
	SUnitDmgSplash(ptGame, hMissile, nX, nY, ptGame->bDifficultyLevel + 4, &tDamage, FALSE, FALSE, NULL, 1409);
}

void __fastcall MonsterUniqueExplodeOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	DAMAGE tDamage;
	UNIT *hMissile;
	int nX, nY;

	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	hMissile = SkillsCreateMissile(ptGame, MISSILE_MONSTERCORPSEEXPLODE, hUnit, 0, 1, 0, 0, nX, nY, 1);
	if (hMissile == NULL)
		return;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = 25600;
	tDamage.nFireDamage = 25600;
	SUnitDmgSplash(ptGame, hMissile, nX, nY, 6, &tDamage, FALSE, FALSE, NULL, 1411);
}

void __fastcall MonsterUniqueNovaOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	UNIT *hOwner;
	void *hSkill;
	int nLevel;

	if (!dwArg)
		return;
	nLevel = 1;
	hOwner = AiGetOwner(hUnit);
	if (hOwner)
	{
		hSkill = SkillsFindByKeyAnyItem(hOwner, 268);
		if (hSkill)
			nLevel = SkillsCalcNodeLevel(hOwner, hSkill, 1) / 2 + 1;
	}
	nLevel = D2Clamp(nLevel, 1, 15);
	if (UnitCalcLifePercent(hUnit) > 10)
		nLevel = 1;
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_NOVA, 0, nLevel, MissileTblsGetVel(MISSILE_NOVA, 0));
}

void __fastcall MonsterUniqueLightningOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONSTERDATA *ptMonster;
	MISSILECREATE tCreate;
	int nFrames, nLevel, nX, nY, nToX, nToY, i, j;

	if (!dwArg)
		return;
	ptMonster = UnitReadMonsterData(hUnit);
	nFrames = ptGame->nFrame - (ptMonster == NULL ? 0 : ptMonster->nBurstFrame);
	if (nFrames < 0)
		nFrames = -nFrames;
	if (nFrames < 10)
	{
		MonsterUniqueSetFlags(hUnit, MONUNIQUE_BURST, FALSE);
		return;
	}
	if (UnitGetType(hUnit) == UNIT_MONSTER && hUnit->uTypeData.ptMonsterData != NULL)
		hUnit->uTypeData.ptMonsterData->nBurstFrame = ptGame->nFrame;
	MonsterUniqueSetFlags(hUnit, MONUNIQUE_BURST, TRUE);
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0) / 2;
	if (nLevel < 1)
		nLevel = 1;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit);
	tCreate.nY = UnitReadY(hUnit);
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 195;
	tCreate.pfnModify = SkillsChargedBoltModify;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	for (i = 0; i < 4; i++)
	{
		nToX = nX + sganBoltX[i];
		nToY = nY + sganBoltY[i];
		for (j = 0; j < 2; j++)
		{
			tCreate.dwModifyArg = j;
			tCreate.nDX = nToX;
			tCreate.nDY = nToY;
			MissilesCreate(ptGame, &tCreate);
		}
	}
}

void __fastcall MonsterUniqueLightningOnGetHit(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg && UnitGetMode(hUnit) != 3)
		MonsterUniqueLightningOnEvent(ptGame, hUnit, eMod, dwArg);
}

void __fastcall MonsterUniqueColdOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	int nLevel;

	if (!dwArg)
		return;
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0) / 2;
	nLevel = max(nLevel, 1);
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_COLDUNIQUE, 0, nLevel, MissileTblsGetVel(MISSILE_FROSTNOVA, 0));
}

void __fastcall MonsterUniquePoisonCloudOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	int nLevel;

	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nLevel = max(nLevel, 1);
	SkillsCreateMissile(ptGame, MISSILE_CORPSEPOISONCLOUD, hUnit, 0, nLevel, 0, 0, UnitReadX(hUnit), UnitReadY(hUnit), 1);
}

void __fastcall MonsterUniqueGroupDeathOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONMODECHANGE tArgs;
	UNIT *hOwner;

	if (UnitGetMode(hUnit))
		return;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
		return;
	AiForEachMinion(hUnit, (DWORD)ptGame, 0, MonsterUniqueGroupDeathOnMinion);
	AiSetOwner(ptGame, hOwner, -1, 1, 0, 0);
	if (hOwner == hUnit || UnitGetType(hOwner) != UNIT_MONSTER)
		return;
	MonsterModeInit(hOwner, MONMODE_DEATH, &tArgs);
	MonsterModeSet(ptGame, &tArgs, 1);
}

void __fastcall MonsterUniqueGroupDeathOnMinion(UNIT *hMinion, DWORD dwGame, DWORD dwArg)
{
	MONMODECHANGE tArgs;

	AiRemoveFromOwner(hMinion);
	AiSetOwner((GAME *)dwGame, hMinion, -1, 1, 0, 0);
	if (!UnitGetMode(hMinion))
		return;
	MonsterModeInit(hMinion, MONMODE_DEATH, &tArgs);
	MonsterModeSet((GAME *)dwGame, &tArgs, 1);
}

void __fastcall MonsterUniqueHirelingOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	void *ptStatList;
	int nMin, nMax;

	nMin = StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0);
	nMax = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE, 0);
	if (nMax <= 0 || UnitGetClass(hUnit) == MONSTER_ROGUEHIRE)
		return;
	nMin = nMin + StatsUnitGetValue(hUnit, STATS_SECONDARY_MINDAMAGE, 0) - 1;
	nMax = nMax + StatsUnitGetValue(hUnit, STATS_SECONDARY_MAXDAMAGE, 0) - 1;
	if (nMin < 0)
		nMin = 0;
	if (nMax < 0)
		nMax = 0;
	ptStatList = StatsFindListByMask(hUnit, 1);
	StatsListSetValueB(ptStatList, STATS_MINDAMAGE, nMin, 0);
	StatsListSetValueB(ptStatList, STATS_MAXDAMAGE, nMax, 0);
}

void __fastcall MonsterUniqueHirelingOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	UNIT *hOwner;
	int nMin, nMax;

	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	nMin = StatsUnitGetValue(hMissile, STATS_MINDAMAGE, 0);
	nMax = StatsUnitGetValue(hMissile, STATS_MAXDAMAGE, 0);
	if (nMax <= 0)
		return;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL || UnitGetClass(hOwner) != MONSTER_ROGUEHIRE)
		return;
	nMin = nMin + (StatsUnitGetValue(hOwner, STATS_SECONDARY_MINDAMAGE, 0) << 8) - 256;
	nMax = (StatsUnitGetValue(hOwner, STATS_SECONDARY_MAXDAMAGE, 0) << 8) + nMax - 256;
	if (nMin < 0)
		nMin = 0;
	if (nMax < 0)
		nMax = 0;
	StatsUnitSetValue(hMissile, STATS_MINDAMAGE, nMin, 0);
	StatsUnitSetValue(hMissile, STATS_MAXDAMAGE, nMax, 0);
}

void __fastcall MonsterUniqueBugLightningOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (UnitGetMode(hUnit) == 3 || !UnitGetMode(hUnit))
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 2, 0, 0);
}

void __fastcall MonsterUniqueBugLightningOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	static const int sanX[4] = { 0, 1, 0, -1 };
	static const int sanY[4] = { -1, 0, 1, 0 };
	MISSILECREATE tCreate;
	int nX, nY, nToX, nToY, i, j;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit);
	tCreate.nY = UnitReadY(hUnit);
	tCreate.nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	tCreate.eMissile = 225;
	tCreate.pfnModify = SkillsChargedBoltModify;
	for (i = 0; i < 4; i++)
	{
		nX = UnitReadX(hUnit);
		nY = UnitReadY(hUnit);
		nToX = nX + sanX[i];
		nToY = nY + sanY[i];
		for (j = 0; j < 2; j++)
		{
			tCreate.dwModifyArg = j;
			tCreate.nDX = nToX;
			tCreate.nDY = nToY;
			MissilesCreate(ptGame, &tCreate);
		}
	}
}

static __inline int MonUModScaleDamage(int nRow, int nBase)
{
	int nPercent;
	int nDamage;

	nPercent = MonUModGetConstant(nRow);
	nDamage = nPercent * nBase;
	nDamage = nDamage / 100;
	return nDamage;
}

__inline void MonsterUniqueSetElement(GAME *ptGame, UNIT *hUnit, int nMinStat, int nMaxStat, int nLengthStat)
{
	MISSILESTXT *ptMissile;
	MONLVLTXT *ptLevel;
	void *ptStatList;
	int nDifficulty;
	int nLevel;
	int nBase;
	int nSet;
	int nMin;
	int nMax;
	int nLength;

	if (hUnit != NULL && UnitGetType(hUnit) == UNIT_MISSILE)
	{
		ptMissile = MissilesGetRec(UnitGetClass(hUnit));
		if (ptMissile == NULL)
			return;
		if (ptMissile->abFlags[MISSILESTXT_FLAG_NoUniqueMod >> 3] & gdwBitMasks[MISSILESTXT_FLAG_NoUniqueMod & 7])
			return;
	}
	nDifficulty = D2Clamp(ptGame->bDifficultyLevel, 0, 2);
	nSet = GameHasLadderRules(ptGame);
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nMax = MonLvlGetCount() - 1;
	nLevel = D2Clamp(nLevel, 1, nMax);
	ptLevel = MonLvlGetRec(nLevel);
	if (ptLevel == NULL)
		return;
	nBase = MONLVL_DAMAGE(ptLevel, nSet, nDifficulty);
	nMin = MonUModScaleDamage(28, nBase);
	nMax = MonUModScaleDamage(31, nBase);
	ptStatList = NULL;
	if (hUnit != NULL && UnitGetType(hUnit) == UNIT_MONSTER)
	{
		ptStatList = StatsFindListByMask(hUnit, 1);
		StatsListSetValueB(ptStatList, nMinStat, nMin, 0);
		StatsListSetValueB(ptStatList, nMaxStat, nMax, 0);
	}
	else
	{
		StatsUnitSetValue(hUnit, nMinStat, nMin, 0);
		StatsUnitSetValue(hUnit, nMaxStat, nMax, 0);
	}
	if (nLengthStat == -1)
		return;
	nLength = StatsUnitGetValue(hUnit, nLengthStat, 0) + 40;
	if (hUnit != NULL && UnitGetType(hUnit) == UNIT_MONSTER)
		StatsListSetValueB(ptStatList, nLengthStat, nLength, 0);
	else
		StatsUnitSetValue(hUnit, nLengthStat, nLength, 0);
}

void __fastcall MonsterUniqueSpectralOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	static const int sanStats[5][3] =
	{
		{ 48, 49, -1 }, { 50, 51, -1 }, { 52, 53, -1 }, { 54, 55, 56 }, { 57, 58, 59 },
	};
	DWORD nRow;

	if (!dwArg)
		return;
	nRow = SeedStep(&hUnit->tSeed) % 5;
	MonsterUniqueSetElement(ptGame, hUnit, sanStats[nRow][0], sanStats[nRow][1], sanStats[nRow][2]);
}

void __fastcall MonsterUniqueSpectralOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	if (!dwArg || UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	MonsterUniqueSpectralOnMode(ptGame, hMissile, eMod, dwArg);
}

void __fastcall MonsterUniqueThiefOnHit(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	COLPOINT tCoord, tSpawn;
	GAMEROOM *hRoom;
	UNIT *hTarget, *hItem, *hCopy;
	int nSlot, i;
	void *pInv;

	if (!dwArg)
		return;
	if (SeedRoll(&hUnit->tSeed, 100) < 30)
		return;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (UnitGetType(hTarget) != UNIT_PLAYER)
		return;
	pInv = hTarget->ptInventory;
	for (i = 0; i < 16; i++)
	{
		hItem = INVENTORYGetBeltSlot(pInv, i);
		if (hItem)
		{
			if (UnitGetType(hItem) != UNIT_ITEM || UnitGetMode(hItem) != ITEMMODE_BELT)
				return;
			if (INVENTORYGetCursorItem(pInv))
				return;
			hCopy = ITEMSDuplicate(ptGame, hItem, hTarget, TRUE);
			UnitGetPosition(hTarget, &tCoord);
			hRoom = ITEMSFindDropSpot(UnitGetPathRoom(hTarget), &tCoord, &tSpawn, 1);
#line 2694
			if (hRoom == NULL)
				D2ASSERT(0);
			ITEMSDataSetFlags(hCopy, 8192, 1);
			ITEMSPlaceInRoom(ptGame, hTarget, hCopy, hRoom, tSpawn.nX, tSpawn.nY);
			nSlot = UnitReadX(hItem);
			ITEMSModeUseUpBeltItem(ptGame, hTarget, hItem);
			ITEMSModeBeltShiftDown(ptGame, hTarget, nSlot);
			return;
		}
	}
}

void __fastcall FriendlyAffectNear(GAME *ptGame, UNIT *hUnit);

void __fastcall MonsterUniqueQuestOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (hUnit == NULL)
		return;
	switch (hUnit->dwClassId)
	{
	case 156:
		if (!UnitGetMode(hUnit))
			QuestsFXOnAndarielDeath(ptGame, hUnit);
		break;
	case 267:
		if (!UnitGetMode(hUnit))
			QuestsFXOnBloodravenDeath(ptGame, hUnit);
		break;
	case 229:
		if (!UnitGetMode(hUnit))
			QuestsFXOnRadamentDeath(ptGame, hUnit);
		break;
	case 242:
		if (!UnitGetMode(hUnit))
			QuestsFXOnMephistoDeath(ptGame, hUnit);
		break;
	case 256:
		if (!UnitGetMode(hUnit))
			QuestsFXOnIzualDeath(ptGame, hUnit);
		break;
	case 479:
		if (!UnitGetMode(hUnit))
			FriendlyAffectNear(ptGame, hUnit);
		break;
	case 540:
	case 541:
	case 542:
		if (!UnitGetMode(hUnit))
			QuestsFXOnAncientDeath(ptGame, hUnit);
		break;
	}
}

void __fastcall MonsterUniqueQueenOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MISSILECREATE tCreate;
	int nX, nY, nToX, nToY, i, j;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit);
	tCreate.nY = UnitReadY(hUnit);
	tCreate.nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	tCreate.eMissile = 321;
	tCreate.pfnModify = SkillsChargedBoltModify;
	int anX[4] = { 0, 1, 0, -1 };
	int anY[4] = { -1, 0, 1, 0 };
	for (i = 0; i < 4; i++)
	{
		nX = UnitReadX(hUnit);
		nY = UnitReadY(hUnit);
		nToX = nX + anX[i];
		nToY = nY + anY[i];
		for (j = 0; j < 2; j++)
		{
			tCreate.dwModifyArg = j;
			tCreate.nDX = nToX;
			tCreate.nDY = nToY;
			MissilesCreate(ptGame, &tCreate);
		}
	}
}

void __fastcall MonsterUniqueShotsOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	MISSILESTXT *ptMisStats;
	D2SEED tSeed;
	UNIT *hOwner, *hTarget;
	void *ptPath;
	int nMissile, nDX, nDY;
	DWORD nTargetX, nTargetY;

	if (!dwArg || UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	nMissile = UnitGetClass(hMissile);
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return;
	ptMisStats = MissilesGetRec(nMissile);
	if (ptMisStats == NULL || ptMisStats->abFlags[MISSILESTXT_FLAG_NoMultiShot >> 3] & gdwBitMasks[MISSILESTXT_FLAG_NoMultiShot & 7])
		return;
	if (MonsterUniqueTestFlags(hOwner, MONUNIQUE_SHOTS))
		return;
	ptPath = hMissile->ptPath;
	hTarget = SUnitGetTarget(ptGame, hOwner);
	if (hTarget == NULL)
	{
		nTargetX = PathGetTargetX(ptPath);
		nTargetY = PathGetTargetY(ptPath);
	}
	else
	{
		nTargetX = UnitReadX(hTarget);
		nTargetY = UnitReadY(hTarget);
	}
	SeedInit(&tSeed);
	SeedSet(&tSeed, 1397049683);
	tSeed.dwHigh = UnitGetId(hOwner);
	nDX = UnitReadX(hOwner) - nTargetX;
	nDY = UnitReadY(hOwner) - nTargetY;
	if (nDX < 0)
		nDX = -1;
	else if (nDX > 0)
		nDX = 1;
	if (nDY < 0)
		nDY = -1;
	else if (nDY > 0)
		nDY = 1;
	if (nMissile >= 63 && nMissile <= 66)
	{
		nDY = 0;
		nDX = 0;
	}
	MonsterUniqueSetFlags(hOwner, MONUNIQUE_SHOTS, TRUE);
	SkillsCreateMissile(ptGame, nMissile, hOwner, MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), 0, 0, nTargetX - nDY, nTargetY + nDX, 0);
	SkillsCreateMissile(ptGame, nMissile, hOwner, MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), 0, 0, nTargetX + nDY, nTargetY - nDX, 0);
	MonsterUniqueClearTypeFlags(hOwner, MONUNIQUE_SHOTS);
}

void __fastcall MonsterUniqueLightningOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg && UnitGetMode(hUnit) == 3)
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 2, 0, 0);
}

void __fastcall MonsterUniqueModQueueEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if ((dwArg || eMod != 18) && !UnitGetMode(hUnit))
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 4, 0, 0);
}

void __fastcall MonsterUniqueRotWalkerOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONSTATS *ptStats;

	if (UnitGetMode(hUnit) || StatsUnitGetAlignment(hUnit))
		return;
	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	EventRemoveByType(ptGame, hUnit, 7, 0);
	if (SeedRoll(&hUnit->tSeed, 100) < ptStats->aip8[ptGame->bDifficultyLevel])
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + ptStats->aip1[ptGame->bDifficultyLevel] * 10 + 1, 0, 0);
}

void __fastcall MonsterUniqueRotWalkerOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONSTATS *ptStats;

	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	if (!SUnitIsDead(hUnit) || StatsUnitTestStateGroupC(hUnit) || MonsterUniqueTestFlags(hUnit, MONUNIQUE_UNIQUE) || StatsUnitGetAlignment(hUnit) == 2)
		return;
	if (CollisnTestPattern(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 1, 15361))
	{
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + ptStats->aip1[ptGame->bDifficultyLevel] * 10 + 1, 0, 0);
		return;
	}
	if ((int)AiGetParam(hUnit, 1) >= 2 || !SkillsUnitTestGuardF(hUnit, 0) || StatsUnitGetAlignment(hUnit))
		return;
	AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_SELF_RESURRECT, NULL, 0, 0);
	hUnit->dwFlags0 &= ~67239936;
	AiSetParam(hUnit, 1, AiGetParam(hUnit, 1) + 1);
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 51, 0, 0);
}

void __fastcall MonsterUniqueShatterOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (!UnitGetMode(hUnit))
		StatsUnitSetActiveStateBit(hUnit, STATE_SHATTER, 1);
}

void __fastcall MonsterUniqueKillOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONMODECHANGE tArgs;
	UNIT *hOwner;

	if (SUnitIsDead(hUnit))
		return;
	if (StatsGetState(hUnit, STATE_UNINTERRUPTABLE))
	{
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 3, 0, 0);
		return;
	}
	hOwner = AiGetOwner(hUnit);
	if (UnitGetType(hOwner) == UNIT_PLAYER)
	{
		PlayerPetsRemove(ptGame, hOwner, UnitGetId(hUnit), 1);
		return;
	}
	MonsterModeInit(hUnit, MONMODE_DEATH, &tArgs);
	MonsterModeSet(ptGame, &tArgs, 1);
}

void __fastcall MonsterUniqueModInitStats(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	void *ptStatList;
	int eLevelId, nLevel, nToHit, nMin;

	nLevel = 2;
	eLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(hUnit));
	if (eLevelId)
	{
		nLevel = LvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
		if (nLevel <= 1)
			nLevel = 1;
	}
	nToHit = min(nLevel + 50, 90);
	StatsUnitSetValue(hUnit, STATS_LEVEL, nLevel, 0);
	StatsUnitSetValue(hUnit, STATS_TOHIT, nToHit, 0);
#line 3065
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	ptStatList = StatsFindListByMask(hUnit, 1);
	switch (UnitGetClass(hUnit))
	{
	case 326:
		StatsListSetValueB(ptStatList, STATS_MINDAMAGE, 0, 0);
		StatsListSetValueB(ptStatList, STATS_MAXDAMAGE, 0, 0);
		StatsListSetValueB(ptStatList, STATS_FIREMINDAM, nLevel >> 1, 0);
		StatsListSetValueB(ptStatList, STATS_FIREMAXDAM, (nLevel * 3) >> 1, 0);
		return;
	case 327:
	case 328:
		nMin = min(nLevel, (nLevel >> 1) + 1);
		StatsListSetValueB(ptStatList, STATS_MINDAMAGE, nMin, 0);
		StatsListSetValueB(ptStatList, STATS_MAXDAMAGE, nLevel, 0);
		return;
	case 329:
		StatsListSetValueB(ptStatList, STATS_MINDAMAGE, 0, 0);
		StatsListSetValueB(ptStatList, STATS_MAXDAMAGE, 0, 0);
		StatsListSetValueB(ptStatList, STATS_POISONMINDAM, nLevel, 0);
		StatsListSetValueB(ptStatList, STATS_POISONMAXDAM, nLevel * 2, 0);
		StatsListSetValueB(ptStatList, STATS_POISONLENGTH, nLevel * 2, 0);
		return;
	case 330:
	case 369:
		StatsListSetValueB(ptStatList, STATS_MINDAMAGE, 0, 0);
		StatsListSetValueB(ptStatList, STATS_MAXDAMAGE, 0, 0);
		StatsListSetValueB(ptStatList, STATS_LIGHTMINDAM, nLevel >> 1, 0);
		StatsListSetValueB(ptStatList, STATS_LIGHTMAXDAM, (nLevel * 3) >> 1, 0);
		return;
	}
}

void __fastcall MonsterUniqueFireExplodeOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONSTATS *ptStats;
	DAMAGE tDamage;
	int nDamage, nRadius, nX, nY;

	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	nDamage = (SeedRoll(&hUnit->tSeed, ptStats->El1MaxD[0] - ptStats->El1MinD[0]) + ptStats->El1MinD[0]) << 8;
	nRadius = StatsUnitGetValue(hUnit, STATS_LEVEL, 0) * ptStats->aip3[ptGame->bDifficultyLevel];
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nFireDamage = nDamage;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	SUnitDmgSplash(ptGame, hUnit, nX, nY, nRadius, &tDamage, FALSE, FALSE, NULL, 0);
}

void __fastcall MonsterUniqueSuicideOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONMODECHANGE tArgs;

	if (UnitGetMode(hUnit) == 3)
	{
		MonsterModeInit(hUnit, MONMODE_DEATH, &tArgs);
		MonsterModeSet(ptGame, &tArgs, 1);
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 4, 0, 0);
		return;
	}
	if (!UnitGetMode(hUnit) || UnitGetMode(hUnit) == 12)
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 4, 0, 0);
}

void __fastcall MonsterUniqueSuicideOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONSTERLEVELSTATS tStats;
	MONSTATS *ptStats;
	DAMAGE tDamage;
	UNIT *hMissile;
	BOOL fLadder;
	int nDifficulty;
	int nKind, nDamage, nX, nY;

	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	nDifficulty = ptGame->bDifficultyLevel;
	nKind = ptStats->aip1[nDifficulty];
	fLadder = GameHasLadderRules(ptGame);
	memset(&tStats, 0, sizeof(tStats));
	MonsterTblsCalcLevelStats(UnitGetClass(hUnit), fLadder, nDifficulty, StatsUnitGetValue(hUnit, STATS_LEVEL, 0), 8, &tStats);
	nDamage = SeedRollFrom(&hUnit->tSeed, tStats.nA1MinD, tStats.nA1MaxD) << 8;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags |= 8;
	tDamage.nPhysicalDamage = nDamage;
	if (nKind == 1)
	{
		tDamage.nFireDamage = nDamage;
		hMissile = SkillsCreateMissile(ptGame, MISSILE_SUICIDEFIREEXPLODE, hUnit, 0, 1, 0, 0, UnitReadX(hUnit), UnitReadY(hUnit), 1);
	}
	else if (nKind >= 2)
	{
		tDamage.nColdDamage = nDamage;
		tDamage.nColdLength = nKind;
		hMissile = SkillsCreateMissile(ptGame, MISSILE_SUICIDEICEEXPLODE, hUnit, 0, 1, 0, 0, UnitReadX(hUnit), UnitReadY(hUnit), 1);
	}
	else
		hMissile = SkillsCreateMissile(ptGame, MISSILE_SUICIDECORPSEEXPLODE, hUnit, 0, 1, 0, 0, UnitReadX(hUnit), UnitReadY(hUnit), 1);
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	if (hMissile)
		SUnitDmgSplash(ptGame, hMissile, nX, nY, ptStats->aip4[ptGame->bDifficultyLevel], &tDamage, FALSE, FALSE, NULL, 1409);
}

void __fastcall MonsterUniqueWormsOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (!UnitGetMode(hUnit))
	{
		MonsterSpawnFromPopulation(ptGame, hUnit, 551, 1, 1, 0);
		StatsUnitSetActiveStateBit(hUnit, STATE_CORPSE_NODRAW, 1);
	}
}

void __fastcall MonsterUniqueAlwaysRunOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (!SUnitIsDead(hUnit))
	{
		MonsterRestartAi(ptGame, hUnit);
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 75, 0, 0);
	}
}

PFNUNIQUEMODINIT gapfnUniqueModInitBase[4] = { NULL, MonsterUniqueModInitId, MonsterUniqueModInitLife, NULL };

static PFNUNIQUEMODINIT sgpfnUniqueModInit[NUM_UNIQUE_MODS] =
{
	NULL, MonsterUniqueModInitId, MonsterUniqueModInitLife, NULL, MonsterUniqueModInitLevel, MonsterUniqueModInitStrong, MonsterUniqueModInitFast, NULL,
	MonsterUniqueModInitResist, MonsterUniqueModInitFire, NULL, NULL, NULL, NULL, NULL, NULL,
	MonsterUniqueModInitChampion, MonsterUniqueModInitLightning, MonsterUniqueModInitCold, NULL, NULL, NULL, NULL, MonsterUniqueModInitPoison,
	NULL, MonsterUniqueModInitManaBurn, MonsterUniqueModInitSkill, MonsterUniqueModInitResist, MonsterUniqueModInitResist, NULL, MonsterUniqueModInitAura, NULL,
	NULL, NULL, NULL, NULL, MonsterUniqueModInitGhostly, MonsterUniqueModInitFanatic, MonsterUniqueModInitPossessed, MonsterUniqueModInitBerserk,
	NULL, MonsterUniqueModInitAlwaysRun, NULL,
};

static PFNUNIQUEMODMODE spfnUniqueModMode[NUM_UNIQUE_MODS][NUM_MODE_CALLS] =
{
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, MonsterUniqueCursedOnHit, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, MonsterUniqueFireOnStart, MonsterUniqueFireOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueModQueueEvent, MonsterUniquePoisonCloudOnEvent, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ MonsterUniqueModInitStats, NULL, NULL, NULL, NULL, NULL },
	{ NULL, MonsterUniqueGroupDeathOnStart, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, MonsterUniqueLightningOnStart, MonsterUniqueLightningOnEvent, NULL, MonsterUniqueLightningOnGetHit, NULL },
	{ NULL, MonsterUniqueModQueueEvent, MonsterUniqueColdOnEvent, NULL, NULL, NULL },
	{ MonsterUniqueHirelingOnMode, NULL, NULL, NULL, NULL, MonsterUniqueHirelingOnMissile },
	{ NULL, MonsterUniqueBugLightningOnStart, MonsterUniqueBugLightningOnEvent, NULL, NULL, NULL },
	{ NULL, NULL, MonsterUniqueKillOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueQuestOnStart, NULL, NULL, NULL, NULL },
	{ MonsterUniqueQueenOnMode, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, MonsterUniqueThiefOnHit, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ MonsterUniqueSpectralOnMode, NULL, NULL, NULL, NULL, MonsterUniqueSpectralOnMissile },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, MonsterUniqueShotsOnMissile },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, MonsterUniqueModQueueEvent, MonsterUniqueExplodeOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueModQueueEvent, MonsterUniqueFireExplodeOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueSuicideOnStart, MonsterUniqueSuicideOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueRotWalkerOnStart, MonsterUniqueRotWalkerOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueShatterOnStart, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, MonsterUniqueWormsOnStart, NULL, NULL, NULL, NULL },
	{ NULL, NULL, MonsterUniqueAlwaysRunOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueModQueueEvent, MonsterUniqueNovaOnEvent, NULL, NULL, NULL },
};

void __fastcall MonsterUniqueOnMode(GAME *ptGame, UNIT *hUnit)
{
	MonsterUniqueCallMode(ptGame, hUnit, NULL, 0);
}

void __fastcall MonsterUniqueCallMode(GAME *ptGame, UNIT *hUnit, UNIT *hMissile, int eCall)
{
	PFNUNIQUEMODMODE pfnMode;
	BYTE *pbMods;
	BOOL fUnique;
	int i;

	fUnique = MonsterUniqueTestFlags(hUnit, MONUNIQUE_UNIQUE);
	pbMods = MonsterUnitGetUniqueMods(hUnit);
	if (pbMods == NULL || pbMods[0] == NULL)
		return;
	if (eCall != MODE_MISSILEFIRE)
	{
		for (i = 0; i < UNIQUE_MAX_MODS; i++)
		{
			pfnMode = spfnUniqueModMode[pbMods[i]][eCall];
			if (pfnMode)
				pfnMode(ptGame, hUnit, pbMods[i], fUnique);
		}
	}
	else
	{
		for (i = 0; i < UNIQUE_MAX_MODS; i++)
		{
			pfnMode = spfnUniqueModMode[pbMods[i]][MODE_MISSILEFIRE];
			if (pfnMode)
				pfnMode(ptGame, hMissile, pbMods[i], fUnique);
		}
	}
}

void __fastcall MonsterUniqueOnStart(GAME *ptGame, UNIT *hUnit)
{
	MonsterUniqueCallMode(ptGame, hUnit, NULL, 1);
}

void __fastcall MonsterUniqueOnEvent(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	MonsterUniqueCallMode(ptGame, hUnit, NULL, 2);
}

void __fastcall MonsterUniqueOnHit(GAME *ptGame, UNIT *hUnit)
{
	MonsterUniqueCallMode(ptGame, hUnit, NULL, 3);
}

void __fastcall MonsterUniqueOnGetHit(GAME *ptGame, UNIT *hUnit)
{
	MonsterUniqueCallMode(ptGame, hUnit, NULL, 4);
}

void __fastcall MonsterUniqueMissileMods(GAME *ptGame, UNIT *hSource, UNIT *hMissile)
{
	if (UnitGetType(hSource) == UNIT_MONSTER && hMissile)
		MonsterUniqueCallMode(ptGame, hSource, hMissile, MODE_MISSILEFIRE);
}

UNIT *__fastcall MonsterUniqueSpawnBoss(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, int nClass, BOOL fChampion, WORD wX, WORD wY, BOOL bAwayFromWarps)
{
	UNIT *hMonster;

	hMonster = MonsterUniqueSpawn(ptGame, hRoom, ptArea, wX, wY, -1, nClass, bAwayFromWarps);
	if (hMonster == NULL)
		return NULL;
	MonsterUniqueAddRandomMods(ptGame, hMonster, fChampion);
	MonsterUniqueSpawnMinions(ptGame, hRoom, ptArea, hMonster, TRUE, 3, 6);
	return hMonster;
}

static __inline int MonsterUniqueCountMods(BYTE *pbMods)
{
	int i;

	for (i = 0; i < UNIQUE_MAX_MODS; pbMods++, i++)
		if (!*pbMods)
			return i;
	return UNIQUE_MAX_MODS;
}

__inline BOOL MonsterUniqueCanHaveMod(UNIT *hUnit, MONUMODTXT *ptMod, BOOL fExpansion)
{
	int i;

	if (!ptMod->enabled)
		return FALSE;
	if (!fExpansion && ptMod->version >= 100)
		return FALSE;
	for (i = 0; i < 2; i++)
	{
		if (ptMod->exclude[i] <= 0)
			break;
		if (MonsterUniqueTestMonType(hUnit, ptMod->exclude[i]))
			return FALSE;
	}
	switch (ptMod->fpick)
	{
	case 1:
		if (!MonStats2ReadModeFlag(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mA1))
			return FALSE;
		break;
	case 2:
		if (MonStatsReadFlag(UnitGetClass(hUnit), MONSTATS_FLAG_isMelee))
			return FALSE;
		if (MonStatsReadFlag(UnitGetClass(hUnit), MONSTATS_FLAG_nomultishot))
			return FALSE;
		break;
	case 3:
		if (!MonStats2ReadModeFlag(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mWL))
			return FALSE;
		break;
	}
	return TRUE;
}

struct UNIQUEMODPICK
{
	int			nMod;
	int			nWeight;
};

__inline int MonsterUniqueRollChampionMod(GAME *ptGame, UNIT *hUnit)
{
	struct UNIQUEMODPICK atPicks[256];
	MONUMODTXT *ptMod;
	BOOL fExpansion;
	BYTE bDifficulty;
	int nPicks;
	int nTotal;
	int nCount;
	int nRoll;
	int i;

	if (ptGame == NULL || ptGame->bDifficultyLevel >= NUM_DIFFICULTY_LEVELS)
		return 0;
	bDifficulty = ptGame->bDifficultyLevel;
	fExpansion = ptGame->fExpansion;
	nTotal = 0;
	nPicks = 0;
	ptMod = MonUModGetRec(0);
	if (ptMod == NULL)
		return 0;
	nCount = MonUModGetCount();
	for (i = 0; i < nCount; i++, ptMod++)
	{
		if ((short)ptMod->cpick[bDifficulty] > 0 && ptMod->champion && MonsterUniqueCanHaveMod(hUnit, ptMod, fExpansion))
		{
			atPicks[nPicks].nMod = i;
			atPicks[nPicks].nWeight = (short)ptMod->cpick[bDifficulty];
			nTotal += atPicks[nPicks].nWeight;
			nPicks++;
			if (nPicks >= 256)
				break;
		}
	}
	nRoll = SeedRoll(&hUnit->tSeed, nTotal);
	for (i = 0; i < nPicks; i++)
	{
		if (nRoll < atPicks[i].nWeight)
			return atPicks[i].nMod;
		nRoll -= atPicks[i].nWeight;
	}
	return 0;
}

static int MonsterUniqueRollMod(GAME *ptGame, UNIT *hUnit, BYTE *pbUsed)
{
	struct UNIQUEMODPICK atPicks[256];
	MONUMODTXT *ptMod;
	BOOL fExpansion;
	BYTE bDifficulty;
	int nPicks;
	int nTotal;
	int nCount;
	int nRoll;
	int i;

	if (ptGame == NULL)
		return 0;
	if (ptGame->bDifficultyLevel >= NUM_DIFFICULTY_LEVELS)
		return 0;
	bDifficulty = ptGame->bDifficultyLevel;
	fExpansion = ptGame->fExpansion;
	nPicks = 0;
	nTotal = 0;
	nCount = MonUModGetCount();
	ptMod = MonUModGetRec(0);
	for (i = 0; i < nCount; i++, ptMod++)
	{
		if (ptMod->upick[bDifficulty] > 0 && !ptMod->champion && MonsterUniqueCanHaveMod(hUnit, ptMod, fExpansion) && pbUsed[i] == NULL)
		{
			atPicks[nPicks].nMod = i;
			atPicks[nPicks].nWeight = ptMod->upick[bDifficulty];
			nTotal += atPicks[nPicks].nWeight;
			nPicks++;
			if (nPicks >= 256)
				break;
		}
	}
	nRoll = SeedRoll(&hUnit->tSeed, nTotal);
	for (i = 0; i < nPicks; i++)
	{
		if (nRoll < atPicks[i].nWeight)
			return atPicks[i].nMod;
		nRoll -= atPicks[i].nWeight;
	}
	return 0;
}

__inline void MonsterUniqueStoreMod(UNIT *hUnit, int eMod)
{
	MONSTERDATA *ptMonster;
	int nSlot;

	ptMonster = MonsterUniqueReadData(hUnit);
	if (ptMonster == NULL)
		return;
	nSlot = MonsterUniqueCountMods(ptMonster->abUniqueMods);
	if (nSlot < UNIQUE_MAX_MODS)
		ptMonster->abUniqueMods[nSlot] = eMod;
}

void __fastcall MonsterUniqueAddRandomMods(GAME *ptGame, UNIT *hMonster, BOOL fChampion)
{
	BYTE abUsed[256];
	D2SEED *ptSeed;
	BYTE *pbMods;
	int nMods;
	int nAdd;
	int nMod;
	int i;

	if (ptGame == NULL || ptGame->bDifficultyLevel >= NUM_DIFFICULTY_LEVELS)
		return;
	pbMods = MonsterUnitGetUniqueMods(hMonster);
	if (pbMods == NULL)
		return;
	nMods = MonsterUniqueCountMods(pbMods);
	if (nMods >= UNIQUE_MAX_MODS - 1)
		return;
	ptSeed = &hMonster->tSeed;
	if (ptSeed == NULL)
		return;
	if (fChampion && SeedRoll(ptSeed, 100) < MonUModGetConstant(0))
	{
		MonsterUniqueSetFlags(hMonster, MONUNIQUE_CHAMPION, TRUE);
		MonsterUniqueStoreMod(hMonster, MonsterUniqueRollChampionMod(ptGame, hMonster));
		return;
	}
	nAdd = SeedRoll(ptSeed, 1) + 1;
	nAdd += ptGame->bDifficultyLevel;
	if (nAdd + nMods >= UNIQUE_MAX_MODS)
		nAdd = UNIQUE_MAX_MODS - nMods;
	memset(abUsed, 0, sgptDataTables->nNumMonUMods);
	for (i = 0; i < nMods; i++)
		abUsed[pbMods[i]] = 1;
	pbMods += nMods;
	while (nAdd)
	{
		nMod = MonsterUniqueRollMod(ptGame, hMonster, abUsed);
		if (!nMod)
			break;
		*pbMods = nMod;
		nAdd--;
		pbMods++;
		abUsed[nMod] = 1;
	}
}

__inline void MonsterUniqueCount(GAME *ptGame, UNIT *hMonster)
{
	MONREGION *ptRegion;

	if (UnitGetType(hMonster) != UNIT_MONSTER)
		return;
	ptRegion = MonsterRegionGet(ptGame->aptMonRegions, MonsterGetLevelId(hMonster));
	if (ptRegion && !MonsterUniqueTestFlags(hMonster, MONUNIQUE_UNIQUE))
		ptRegion->nUniques++;
	MonsterUniqueSetFlags(hMonster, MONUNIQUE_UNIQUE, TRUE);
}

UNIT *__fastcall MonsterUniqueSpawn(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, int nX, int nY, int nGroup, int nClass, BOOL bAwayFromWarps)
{
	COLPOINT tPoint;
	GAMEROOM *hFreeRoom;
	UNIT *hMonster;

	if (!nX && !nY && !MonsterFindSpawnPoint(ptGame, hRoom, ptArea, nClass, &nX, &nY, bAwayFromWarps))
		return NULL;
	if (ptArea)
		hMonster = MonsterSpawnInArea(ptGame, hRoom, ptArea, nX, nY, nClass, 1, -1, 64);
	else if (nGroup == -1)
	{
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, nGroup, 64);
		if (hMonster == NULL)
			hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, 5, 64);
	}
	else
	{
		hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, -1, 98);
		if (hMonster == NULL)
		{
			hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, 5, 98);
			if (hMonster == NULL)
			{
				if (MonsterFindSpawnPoint(ptGame, hRoom, NULL, nClass, &nX, &nY, 0))
					hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, -1, 98);
				if (hMonster == NULL)
				{
					tPoint.nX = nX;
					tPoint.nY = nY;
					CollisnFindFreeArea(hRoom, &tPoint, 1, 15361, &hFreeRoom);
					if (hFreeRoom)
						hMonster = MonsterSpawnWithArg(ptGame, hFreeRoom, tPoint.nX, tPoint.nY, nClass, 1, nGroup, -1, 98);
				}
			}
		}
	}
	if (hMonster == NULL)
		return NULL;
	MonsterUniqueCount(ptGame, hMonster);
	MonsterUniqueSetFlags(hMonster, MONUNIQUE_BOSS, TRUE);
	QuestsOfferFigurineMonster(ptGame, hMonster);
	AiSetOwner(ptGame, hMonster, UnitGetId(hMonster), 1, 1, 0);
	return hMonster;
}

__inline void MonsterUniqueCopyMods(UNIT *hSource, UNIT *hTarget)
{
	MONUMODTXT *ptMod;
	BYTE *pbSource;
	BYTE *pbTarget;
	BYTE bMod;
	int nSlot;

	pbSource = MonsterUnitGetUniqueMods(hSource);
	pbTarget = MonsterUnitGetUniqueMods(hTarget);
	if (pbSource == NULL || pbTarget == NULL)
		return;
	nSlot = MonsterUniqueCountMods(pbTarget);
	pbTarget += nSlot;
	for (; nSlot < UNIQUE_MAX_MODS; nSlot++)
	{
		bMod = *pbSource;
		if (!bMod)
			break;
		ptMod = MonUModGetRec(bMod);
		if (ptMod == NULL)
			break;
		if (ptMod->xfer)
			*pbTarget++ = *pbSource;
		pbSource++;
	}
}

__inline int MonsterUniqueGetMinionClass(UNIT *hBoss)
{
	MONSTATS *ptStats;
	int nClass;

	nClass = UnitGetClass(hBoss);
	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return nClass;
	if (ptStats->minion[0] >= 0 && ptStats->minion[0] < sgptDataTables->nMonsterStats)
		return ptStats->minion[0];
	return nClass;
}

__inline void MonsterUniqueSpawnFollowers(GAME *ptGame, struct DRLGLOGICNODE *ptArea, UNIT *hBoss, int nMin, int nMax)
{
	UNIT *hMinion;
	int nClass;
	int nCount;

	if (MonsterUniqueTestFlags(hBoss, MONUNIQUE_CHAMPION))
		return;
	nClass = MonsterUniqueGetMinionClass(hBoss);
	if (MonStatsCheckClass(nClass) < 0)
		return;
	nCount = SeedRollFrom(&hBoss->tSeed, nMin, nMax + 1);
	for (; nCount > 0; nCount--)
	{
		if (ptArea)
			hMinion = MonsterSpawnMinion(ptGame, ptArea, hBoss, nClass, 1, 3, 64);
		else
			hMinion = MonsterSpawnNear(ptGame, hBoss, nClass, 1, 3, 64);
		if (hMinion)
		{
			MonsterUniqueCopyMods(hBoss, hMinion);
			AiSetOwner(ptGame, hMinion, UnitGetId(hBoss), 1, 0, 0);
			AiAddMinion(ptGame, hBoss, hMinion);
			AiSetUnitRef(hMinion, hBoss);
			MonsterUniqueSetFlags(hMinion, MONUNIQUE_MINION, TRUE);
		}
	}
}

void __fastcall MonsterUniqueSpawnMinions(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, UNIT *hBoss, BOOL fMinions, int nMin, int nMax)
{
	BYTE *pbMods;
	int eMod;
	int i;

	if (fMinions)
		MonsterUniqueSpawnFollowers(ptGame, ptArea, hBoss, nMin, nMax);
	for (i = 0; i < 4; i++)
	{
		eMod = saeBaseMods[i];
		if (sgpfnUniqueModInit[eMod])
			sgpfnUniqueModInit[eMod](hBoss, eMod, TRUE);
		AiForEachMinion(hBoss, eMod, 0, MonsterUniqueModInitCallback);
	}
	pbMods = MonsterUnitGetUniqueMods(hBoss);
	if (pbMods == NULL)
		return;
	for (i = 0; i < UNIQUE_MAX_MODS; i++)
	{
		eMod = pbMods[i];
		if (!eMod)
			break;
		if (sgpfnUniqueModInit[eMod])
			sgpfnUniqueModInit[eMod](hBoss, eMod, TRUE);
		AiForEachMinion(hBoss, eMod, 0, MonsterUniqueModInitCallback);
	}
}

void __fastcall MonsterUniqueModInitCallback(UNIT *hUnit, DWORD eMod, DWORD fCount)
{
	if (sgpfnUniqueModInit[eMod])
		sgpfnUniqueModInit[eMod](hUnit, eMod, fCount);
}

int SuperUniquesGetIndex(int nSuper)	/* FIT: external only for the fold order of the link: every caller expands it, nothing in 1.10 shows a copy (inline before) */
{
	if (nSuper < 0 || nSuper >= sgptDataTables->nNumSuperUniques)
		return -1;
	return sgptDataTables->ptSuperUniquesTxt[nSuper].hcIdx;
}

UNIT *__fastcall MonsterUniqueSpawnSuper(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nSuper)
{
	SUPERUNIQUESTXT *ptSuper;
	BYTE abUsed[256];
	AIGENERAL *ptAi;
	UNIT *hMonster;
	BYTE *pbMods;
	BOOL fAura;
	int nMinGrp;
	int nMaxGrp;
	int nClass;
	int nMod;
	int i;

	if (ptGame->bDifficultyLevel >= NUM_DIFFICULTY_LEVELS)
		return NULL;
	ptSuper = MonsterTblsGetSuperUnique(nSuper);
	if (ptSuper == NULL || ptSuper->Class < 0)
		return NULL;
	if (!ptSuper->Stacks && ptGame->abSuperUniques[nSuper >> 3] & gdwBitMasks[nSuper & 7])
		return NULL;
	if (ptSuper->AutoPos)
	{
		nX = 0;
		nY = 0;
	}
	hMonster = MonsterUniqueSpawn(ptGame, hRoom, NULL, nX, nY, -1, ptSuper->Class, 0);
	if (hMonster == NULL)
		return NULL;
	pbMods = MonsterUnitGetUniqueMods(hMonster);
	if (pbMods == NULL)
		return hMonster;
	ptGame->abSuperUniques[nSuper >> 3] |= gdwBitMasks[nSuper & 7];
	MonsterUniqueSetFlags(hMonster, MONUNIQUE_SUPER, TRUE);
	MonsterUniqueSetSuperUnique(hMonster, nSuper);
	memset(abUsed, 0, sgptDataTables->nNumMonUMods);
	fAura = FALSE;
	i = MonsterUniqueCountMods(pbMods);
	if (i >= UNIQUE_MAX_MODS - 4)
		return hMonster;
	pbMods += i;
	for (i = 0; i < 3; i++)
	{
		nMod = (&ptSuper->Mod1)[i];
		if (!nMod)
			break;
		if (nMod == 30)
			fAura = TRUE;
		if (nMod != 24)
		{
			*pbMods = nMod;
			abUsed[nMod] = 1;
			pbMods++;
		}
	}
	for (i = 0; i < ptGame->bDifficultyLevel; i++)
	{
		nMod = MonsterUniqueRollMod(ptGame, hMonster, abUsed);
		if (!nMod)
			break;
		*pbMods++ = nMod;
		abUsed[nMod] = 1;
	}
	nMinGrp = ptSuper->MinGrp;
	nMaxGrp = ptSuper->MaxGrp;
	if (nMinGrp && nMaxGrp)
	{
		nMinGrp += ptGame->bDifficultyLevel;
		nMaxGrp += ptGame->bDifficultyLevel;
	}
	MonsterUniqueSpawnMinions(ptGame, hRoom, NULL, hMonster, TRUE, nMinGrp, nMaxGrp);
	if (fAura)
		MonsterUniqueModInitAura(hMonster, 30, 1);
	ptAi = MonsterReadAi(hMonster);
	switch (SuperUniquesGetIndex(nSuper))
	{
	case 6:
		StatsUnitSetActiveStateBit(hMonster, STATE_CORPSE_NOSELECT, 1);
		QuestsAttachUnit(ptGame, hMonster, 5);
		AiThinkSet(ptGame, hMonster, ptAi, 13);
		break;
	case 26:
	case 27:
	case 29:
		QuestsAttachUnit(ptGame, hMonster, 19);
		QuestsMonsterSpawned(ptGame, hMonster);
		break;
	case 36:
	case 37:
	case 38:
		QuestsAttachUnit(ptGame, hMonster, 23);
		break;
	case 39:
		QuestsAttachUnit(ptGame, hMonster, 4);
		break;
	case 10:
		for (i = SeedRoll(&hMonster->tSeed, 5) + 2; i; i--)
			MonsterSpawnNear(ptGame, hMonster, 4, 1, 4, 64);
		MonsterSpawnNear(ptGame, hMonster, 276, 1, 4, 64);
		MonsterSpawnNear(ptGame, hMonster, 382, 1, 4, 64);
		MonsterSpawnNear(ptGame, hMonster, 385, 1, 4, 64);
		MonsterSpawnNear(ptGame, hMonster, 389, 1, 4, 64);
		break;
	case 42:
		MonsterSpawnMinions(ptGame, hMonster, 453, 1, 20, 20, 0);
		QuestsAttachUnit(ptGame, hMonster, 31);
		QuestsMonsterSpawned(ptGame, hMonster);
		StatsUnitSetActiveStateBit(hMonster, STATE_CORPSE_NOSELECT, 1);
		break;
	case 43:
	case 44:
	case 45:
		QuestsAttachUnit(ptGame, hMonster, 35);
		QuestsMonsterSpawned(ptGame, hMonster);
		break;
	case 60:
		AiSetOwner(ptGame, hMonster, UnitGetId(hMonster), 1, 1, 0);
		nClass = MonsterResolvePopulationIndex(UnitGetPathRoom(hMonster), 453);
		MonsterSpawnMinions(ptGame, hMonster, nClass, 1, 10, 20, 64);
		QuestsAttachUnit(ptGame, hMonster, 34);
		break;
	case 62:
		MonsterSpawnMinions(ptGame, hMonster, 381, 1, 20, 10, 64);
		break;
	}
	MonsterUniqueAddMod(ptGame, hMonster, 22, TRUE);
	return hMonster;
}

UNIT *__fastcall MonsterUniqueRecreate(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, int nGroup, WORD wNameSeed, BOOL fChampion, BOOL fSuperUnique, short nSuper, const BYTE *pbMods)
{
	UNIT *hMonster;
	BYTE *pbDst;
	BOOL fAura;
	int i;

	hMonster = MonsterUniqueSpawn(ptGame, hRoom, NULL, nX, nY, nGroup, nClass, 1);
	if (hMonster == NULL)
		return NULL;
	pbDst = MonsterUnitGetUniqueMods(hMonster);
	if (pbDst == NULL)
		return hMonster;
	MonsterUniqueSetFlags(hMonster, MONUNIQUE_CHAMPION, fChampion);
	fAura = FALSE;
	for (i = 0; i < UNIQUE_MAX_MODS; i++)
	{
		pbDst[i] = *pbMods;
		if (*pbMods == 30)
			fAura = TRUE;
		pbMods++;
	}
	MonsterUniqueSpawnMinions(ptGame, hRoom, NULL, hMonster, FALSE, 0, 0);
	MonsterUniqueSetNameSeed(hMonster, wNameSeed);
	if (fAura)
		MonsterUniqueModInitAura(hMonster, 30, 1);
	if (!fSuperUnique)
		return hMonster;
	MonsterUniqueSetFlags(hMonster, MONUNIQUE_SUPER, TRUE);
	MonsterUniqueSetSuperUnique(hMonster, nSuper);
	switch (nSuper)
	{
	case 6:
		StatsUnitSetActiveStateBit(hMonster, STATE_CORPSE_NOSELECT, 1);
		QuestsAttachUnit(ptGame, hMonster, 5);
		break;
	case 60:
		QuestsAttachUnit(ptGame, hMonster, 34);
		break;
	case 42:
		StatsUnitSetActiveStateBit(hMonster, STATE_CORPSE_NOSELECT, 1);
		QuestsAttachUnit(ptGame, hMonster, 31);
		break;
	case 43:
	case 44:
	case 45:
		QuestsAttachUnit(ptGame, hMonster, 35);
		break;
	case 26:
	case 27:
	case 29:
		QuestsAttachUnit(ptGame, hMonster, 19);
		break;
	case 39:
		QuestsAttachUnit(ptGame, hMonster, 4);
		break;
	case 36:
	case 37:
	case 38:
		QuestsAttachUnit(ptGame, hMonster, 23);
		break;
	}
	return hMonster;
}

UNIT *__fastcall MonsterUniqueSpawnWithMods(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, int nGroup, const BYTE *pbMods)
{
	int aeBaseMods[4];
	UNIT *hMonster;
	BYTE *pbDst;
	int i;

	hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, -1, 98);
	if (hMonster == NULL)
	{
		hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, 4, 98);
		if (hMonster == NULL)
		{
			if (MonsterFindSpawnPoint(ptGame, hRoom, NULL, nClass, &nX, &nY, 1))
				hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, -1, 98);
			if (hMonster == NULL)
				return NULL;
		}
	}
	pbDst = MonsterUnitGetUniqueMods(hMonster);
	for (i = 0; i < UNIQUE_MAX_MODS; i++)
		pbDst[i] = *pbMods++;
	MonsterUniqueSetFlags(hMonster, MONUNIQUE_MINION, TRUE);
	aeBaseMods[0] = 1;
	aeBaseMods[1] = 2;
	aeBaseMods[2] = 3;
	aeBaseMods[3] = 4;
	for (i = 0; i < 4; i++)
		if (sgpfnUniqueModInit[aeBaseMods[i]])
			sgpfnUniqueModInit[aeBaseMods[i]](hMonster, aeBaseMods[i], FALSE);
	for (i = 0; i < UNIQUE_MAX_MODS; i++)
		if (sgpfnUniqueModInit[pbDst[i]])
			sgpfnUniqueModInit[pbDst[i]](hMonster, pbDst[i], FALSE);
	return hMonster;
}

void __fastcall MonsterUniqueAddMod(GAME *ptGame, UNIT *hMonster, int eMod, BOOL fCount)
{
	BYTE *pbMods;
	int nSlot;

	pbMods = MonsterUnitGetUniqueMods(hMonster);
	if (pbMods == NULL)
		return;
	if (fCount)
		MonsterUniqueCount(ptGame, hMonster);
	nSlot = MonsterUniqueCountMods(pbMods);
	if (nSlot >= UNIQUE_MAX_MODS)
		return;
	pbMods[nSlot] = eMod;
	if (sgpfnUniqueModInit[eMod])
		sgpfnUniqueModInit[eMod](hMonster, eMod, fCount);
}

void __fastcall MonsterUniqueMakeChampion(GAME *ptGame, UNIT *hMonster, int eMod)
{
	BYTE *pbMods;
	int nSlot;

	pbMods = MonsterUnitGetUniqueMods(hMonster);
	if (pbMods == NULL || MonsterUniqueTestFlags(hMonster, MONUNIQUE_CHAMPION))
		return;
	MonsterUniqueCount(ptGame, hMonster);
	MonsterUniqueSetFlags(hMonster, MONUNIQUE_BOSS | MONUNIQUE_CHAMPION, TRUE);
	nSlot = MonsterUniqueCountMods(pbMods);
	if (nSlot >= UNIQUE_MAX_MODS)
		return;
	pbMods[nSlot] = eMod;
	MonsterUniqueSpawnMinions(ptGame, UnitGetPathRoom(hMonster), NULL, hMonster, TRUE, 0, 0);
}

void __fastcall MonsterUniqueMakeUnique(GAME *ptGame, UNIT *hMonster)
{
	if (UnitGetType(hMonster) != UNIT_MONSTER)
		return;
	if (MonsterUnitGetUniqueMods(hMonster) == NULL)
		return;
	MonsterUniqueSetFlags(hMonster, MONUNIQUE_BOSS, TRUE);
	MonsterUniqueCount(ptGame, hMonster);
	MonsterUniqueAddRandomMods(ptGame, hMonster, TRUE);
	MonsterUniqueSpawnMinions(ptGame, UnitGetPathRoom(hMonster), NULL, hMonster, FALSE, 0, 0);
	hMonster->dwFlags0 |= 2048;
	MonsterSetFlags(hMonster, AIFLAG_01, TRUE);
}
