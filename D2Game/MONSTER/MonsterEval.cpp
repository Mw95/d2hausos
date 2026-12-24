/* The statement logic of MonsterEvalSetDamage and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterEval.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MonsterEval.h"
#include "MonsterRead.h"
#include "MinMax.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../SKILLS/Skills.h"

BOOL __fastcall MonsterEvalIsAlive(UNIT *hUnit)
{
	if (UnitGetType(hUnit) == UNIT_MONSTER)
		return TRUE;
	return FALSE;
}

void __fastcall MonsterEvalKilled(UNIT *hKiller  , UNIT *hUnit, GAME *ptGame)
{
	if (hKiller == NULL || hUnit == NULL)
		return;
	if (UnitReadFlag0(hUnit, UNITFLAG0_NOEXP))
		return;
	SUnitDmgAwardExp(ptGame, hKiller, hUnit);
}

static const int sganDamageShare[] = { 0, 0, 8, 16, 24, 32, 40, 48, 56 };
extern const int snDamageShares = sizeof(sganDamageShare) / sizeof(sganDamageShare[0]);

int __fastcall MonsterCalcSharePercent(GAME *ptGame, int nPlayers)
{
	if (ptGame->bDifficultyLevel <= 0)
		return 0;
	if (nPlayers < 2)
		return 0;
	if (nPlayers < snDamageShares)
		return sganDamageShare[nPlayers];
	return (nPlayers - 2) * 8;
}

static __inline int MonsterAddShare(int nValue, int nShare)
{
	nValue += nValue * nShare / 128;
	return nValue;
}

void __fastcall MonsterEvalSetDamage(UNIT *hUnit, int eMode)
{
	MONSTATS *ptStats;
	void *hStatList;
	GAME *ptGame;
	BOOL fLadder;
	BYTE bElType;
	int anBonus[3];
	int nDifficulty;
	int nMinDamage;
	int nMaxDamage;
	int nToHit;
	int nPlayers;
	int nShare;
	int nElMin;
	int nElMax;
	int nElDur;
	int i;

	if (UnitGetType(hUnit) != UNIT_MONSTER || hUnit->uTypeData.ptMonsterData == NULL)
		return;
	ptStats = hUnit->uTypeData.ptMonsterData->ptMonStats;
	if (ptStats == NULL)
		return;
	memset(anBonus, 0, sizeof(anBonus));
	SkillsGetDamage(hUnit, eMode, anBonus);
	hStatList = StatsFindListByMask(hUnit, 1);
	if (hStatList == NULL)
		return;
	StatsListReset(hStatList);
	ptGame = SUnitGetGame(hUnit);
	nDifficulty = ptGame->bDifficultyLevel;
	fLadder = GameHasLadderRules(ptGame);
	nShare = 0;
	if (StatsUnitGetAlignment(hUnit) == 0)
	{
		nPlayers = StatsUnitGetValue(hUnit, STATS_MONSTER_PLAYERCOUNT, 0);
		if (nPlayers < 1)
			nPlayers = 1;
		nShare = MonsterCalcSharePercent(ptGame, nPlayers);
	}
	switch (eMode)
	{
	default:
	{
		MONSTERLEVELSTATS tStats;

		memset(&tStats, 0, sizeof(tStats));
		MonsterTblsCalcLevelStats(UnitGetClass(hUnit), fLadder, nDifficulty, StatsUnitGetValue(hUnit, STATS_LEVEL, 0), 8, &tStats);
		nMinDamage = tStats.nA1MinD + anBonus[0];
		nMaxDamage = tStats.nA1MaxD + anBonus[1];
		nToHit = tStats.nTH + anBonus[2];
		break;
	}
	case 7:
	case 8:
	{
		MONSTERLEVELSTATS tStats;

		memset(&tStats, 0, sizeof(tStats));
		MonsterTblsCalcLevelStats(UnitGetClass(hUnit), fLadder, nDifficulty, StatsUnitGetValue(hUnit, STATS_LEVEL, 0), 32, &tStats);
		nMinDamage = anBonus[0] + tStats.nS1MinD;
		nMaxDamage = anBonus[1] + tStats.nS1MaxD;
		nToHit = anBonus[2] + tStats.nTH;
		break;
	}
	case 5:
	{
		MONSTERLEVELSTATS tStats;

		memset(&tStats, 0, sizeof(tStats));
		MonsterTblsCalcLevelStats(UnitGetClass(hUnit), fLadder, nDifficulty, StatsUnitGetValue(hUnit, STATS_LEVEL, 0), 16, &tStats);
		nMinDamage = tStats.nA2MinD + anBonus[0];
		nMaxDamage = tStats.nA2MaxD + anBonus[1];
		nToHit = tStats.nTH + anBonus[2];
		break;
	}
	}
	if (!ptGame->fExpansion && ptGame->bDifficultyLevel && ptStats->bAlign != 1)
	{
		nMinDamage = nMinDamage * 10 / 12;
		nMaxDamage = nMaxDamage * 10 / 12;
		nToHit = nToHit * 10 / 15;
	}
	if (ptGame->fExpansion && nShare)
	{
		nMinDamage = MonsterAddShare(nMinDamage, nShare);
		nMaxDamage = MonsterAddShare(nMaxDamage, nShare);
		nToHit = MonsterAddShare(nToHit, nShare);
	}
	StatsListSetValueB(hStatList, STATS_MINDAMAGE, nMinDamage, 0);
	StatsListSetValueB(hStatList, STATS_MAXDAMAGE, nMaxDamage, 0);
	StatsListSetValueB(hStatList, STATS_TOHIT, nToHit, 0);
	for (i = 0; i < 3; i++)
	{
		MONSTERLEVELSTATS tStats;

		if (ptStats->aElMode[i] <= 0 || eMode != ptStats->aElMode[i])
			continue;
		if (ptStats->aElPct[i][nDifficulty] <= 0)
			continue;
		if (ptStats->aElPct[i][nDifficulty] < 100 && SeedRoll(&hUnit->tSeed, 100) >= ptStats->aElPct[i][nDifficulty])
			continue;
		memset(&tStats, 0, sizeof(tStats));
		MonsterTblsCalcLevelStats(UnitGetClass(hUnit), fLadder, nDifficulty, StatsUnitGetValue(hUnit, STATS_LEVEL, 0), 64 + i, &tStats);
		nElMin = tStats.nElMinD;
		nElMax = tStats.nElMaxD;
		nElDur = tStats.nElDur;
		if (ptGame->fExpansion && nShare)
		{
			nElMin = MonsterAddShare(nElMin, nShare);
			nElMax = MonsterAddShare(nElMax, nShare);
			nElDur = MonsterAddShare(nElDur, nShare);
		}
		bElType = ptStats->aElType[i];
		if (bElType == 10)
		{
			bElType = (BYTE)(SeedRoll(&hUnit->tSeed, 5) + 1);
			if (!nElDur)
				nElDur = 25;
		}
		switch (bElType)
		{
		case 1:
			StatsListSetValueB(hStatList, STATS_FIREMINDAM, nElMin, 0);
			StatsListSetValueB(hStatList, STATS_FIREMAXDAM, nElMax, 0);
			break;
		case 2:
			StatsListSetValueB(hStatList, STATS_LIGHTMINDAM, nElMin, 0);
			StatsListSetValueB(hStatList, STATS_LIGHTMAXDAM, nElMax, 0);
			break;
		case 3:
			StatsListSetValueB(hStatList, STATS_MAGICMINDAM, nElMin, 0);
			StatsListSetValueB(hStatList, STATS_MAGICMAXDAM, nElMax, 0);
			break;
		case 4:
			StatsListSetValueB(hStatList, STATS_COLDMINDAM, nElMin, 0);
			StatsListSetValueB(hStatList, STATS_COLDMAXDAM, nElMax, 0);
			StatsListSetValueB(hStatList, STATS_COLDLENGTH, nElDur, 0);
			break;
		case 5:
			StatsListSetValueB(hStatList, STATS_POISONMINDAM, nElMin * 10, 0);
			StatsListSetValueB(hStatList, STATS_POISONMAXDAM, nElMax * 10, 0);
			StatsListSetValueB(hStatList, STATS_POISONLENGTH, nElDur * 2, 0);
			break;
		case 6:
			StatsListSetValueB(hStatList, STATS_LIFEDRAINMINDAM, nElMin, 0);
			StatsListSetValueB(hStatList, STATS_LIFEDRAINMAXDAM, nElMax, 0);
			break;
		case 7:
			StatsListSetValueB(hStatList, STATS_MANADRAINMINDAM, nElMin, 0);
			StatsListSetValueB(hStatList, STATS_MANADRAINMAXDAM, nElMax, 0);
			break;
		case 8:
			StatsListSetValueB(hStatList, STATS_STAMDRAINMINDAM, nElMin, 0);
			StatsListSetValueB(hStatList, STATS_STAMDRAINMAXDAM, nElMax, 0);
			break;
		case 9:
			StatsListSetValueB(hStatList, STATS_STUNLENGTH, nElDur, 0);
			break;
		case 11:
			StatsListSetValueB(hStatList, STATS_BURNINGMIN, nElMin, 0);
			StatsListSetValueB(hStatList, STATS_BURNINGMAX, nElMax, 0);
			StatsListSetValueB(hStatList, STATS_FIRELENGTH, nElDur, 0);
			break;
		}
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005a5470) */
void __fastcall MonsterEvalHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nToHit, DWORD dwUnused)
{
	SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
}

void __fastcall MonsterEvalAttack(UNIT *hUnit, GAME *ptGame)
{
	UNIT *hTarget;
	DAMAGE tDamage;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return;
	memset(&tDamage, 0, sizeof(DAMAGE));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
}

void __fastcall MonsterEvalDamageFlags(GAME *ptGame, UNIT *hAttacker, UNIT *hUnit, DAMAGE *ptDamage)
{
	if (!(ptDamage->wFlags & 4))
		return;
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	if (MonStatsCheckClass(MonStatsGetBaseClass(UnitGetClass(hUnit))) != 78)
		return;
	if (!StatsGetState(hUnit, STATE_FREEZE))
		ptDamage->wFlags |= 8;
}

void __fastcall MonsterModeCriticalHit(UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage)
{
	MONSTATS *ptStats;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptStats == NULL || !ptStats->Crit)
		return;
	if ((BYTE)SeedRoll(&hUnit->tSeed, 100) >= ptStats->Crit)
		return;
	ptDamage->nPhysicalDamage *= 2;
	ptDamage->nFireDamage *= 2;
	ptDamage->nLightningDamage *= 2;
	ptDamage->nMagicDamage *= 2;
	ptDamage->nColdDamage *= 2;
	ptDamage->nPoisonDamage *= 2;
	if (hTarget && !SUnitDmgSetFlag(ptDamage, 16))
		UnitAddAnimOverlay(hTarget, STATE_UNINTERRUPTABLE, 0);
}

BYTE __fastcall MonsterReadLifeShare(UNIT *hUnit)
{
	int nLife;
	int nMax;

	if (hUnit == NULL)
		return 128;
	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) >> 8;
	nMax = StatsUnitCalcMaxHp(hUnit) >> 8;
	if (nMax <= 0 || nLife >= nMax)
		return 128;
	return (BYTE)((nLife << 7) / nMax);
}
