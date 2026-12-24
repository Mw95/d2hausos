/* The statement logic of the functions of the start values, of the level and of the points follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\PLAYER\\PlrEval.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/sunitproxy.h"

static const int sganActLevel[NUM_ACTS] = { 1, 15, 20, 26, 32 };
static int sgnActLevels = NUM_ACTS;

typedef void (__fastcall *PFNEVENTLEVELUP)(DWORD wGameId, DWORD dwArg, WORD wClass, int nLevel);

typedef void (__fastcall *PFNGAMEUNITCALLBACK)(GAME *ptGame, UNIT *hUnit, void *pArg);

void __fastcall PlrEvalLevelUpEach(GAME *ptGame, UNIT *hUnit, void *pArg);

static void PlrEvalRaiseForAct(GAME *ptGame, UNIT *hPlayer, BYTE bAct)
{
	if (bAct >= NUM_ACTS)
		bAct = NUM_ACTS - 1;
	if (bAct >= sgnActLevels)
		bAct = 0;
	SUnitDmgRaiseToLevel(ptGame, hPlayer, sganActLevel[bAct]);
}

void __fastcall PlrEvalInit(GAME *ptGame, UNIT *hPlayer, BYTE bAct)
{
	CHARSTATSTXT *ptCharStats;
	int nValue;

	if (bAct >= NUM_ACTS)
		bAct = NUM_ACTS - 1;
	ptCharStats = CharStatsGetRec(UnitGetClass(hPlayer));
	if (ptCharStats == NULL)
		return;
	StatsUnitSetValue(hPlayer, STATS_STRENGTH, ptCharStats->str, 0);
	StatsUnitSetValue(hPlayer, STATS_ENERGY, ptCharStats->Int, 0);
	StatsUnitSetValue(hPlayer, STATS_DEXTERITY, ptCharStats->dex, 0);
	StatsUnitSetValue(hPlayer, STATS_VITALITY, ptCharStats->vit, 0);
	StatsUnitSetValue(hPlayer, STATS_TOHIT, 0, 0);
	StatsUnitSetValue(hPlayer, STATS_TOBLOCK, 0, 0);
	nValue = (ptCharStats->hpadd + ptCharStats->vit) << 8;
	StatsUnitSetValue(hPlayer, STATS_HITPOINTS, nValue, 0);
	StatsUnitSetValue(hPlayer, STATS_MAXHP, nValue, 0);
	nValue = ptCharStats->Int << 8;
	StatsUnitSetValue(hPlayer, STATS_MANA, nValue, 0);
	StatsUnitSetValue(hPlayer, STATS_MAXMANA, nValue, 0);
	nValue = ptCharStats->stamina << 8;
	StatsUnitSetValue(hPlayer, STATS_STAMINA, nValue, 0);
	StatsUnitSetValue(hPlayer, STATS_MAXSTAMINA, nValue, 0);
	StatsUnitSetValue(hPlayer, STATS_LEVEL, 1, 0);
	StatsUnitSetValue(hPlayer, STATS_NEXTEXP, DataTblsGetExperience(UnitGetClass(hPlayer), 1), 0);
	StatsUnitSetValue(hPlayer, STATS_ATTACKRATE, 100, 0);
	StatsUnitSetValue(hPlayer, STATS_VELOCITYPERCENT, 100, 0);
	StatsUnitSetValue(hPlayer, STATS_OTHER_ANIMRATE, 100, 0);
	if (bAct > 0)
		PlrEvalRaiseForAct(ptGame, hPlayer, bAct);
}

void __fastcall PlrEvalLevelUp(GAME *ptGame, UNIT *hPlayer)
{
	CHARSTATSTXT *ptCharStats;
	int nClass;
	int nOldLevel;
	int nNewLevel;
	int nLevelDiff;
	int nMax;

	nClass = UnitGetClass(hPlayer);
	nOldLevel = StatsUnitGetBaseValue(hPlayer, STATS_LEVEL, 0);
	nNewLevel = DataTblsGetLevelFromExperience(nClass, StatsUnitGetValue(hPlayer, STATS_EXPERIENCE, 0));
	StatsUnitSetValue(hPlayer, STATS_LEVEL, nNewLevel, 0);
	StatsUnitSetValue(hPlayer, STATS_NEXTEXP, DataTblsGetExperience(nClass, nNewLevel), 0);
	nLevelDiff = nNewLevel - nOldLevel;
	if (nLevelDiff <= 0)
		return;
	ptCharStats = CharStatsGetRec(nClass);
	nMax = StatsUnitGetBaseValue(hPlayer, STATS_MAXHP, 0) + (ptCharStats->LifePerLevel * nLevelDiff << 6);
	StatsUnitSetValue(hPlayer, STATS_MAXHP, nMax, 0);
	nMax = StatsUnitCalcMaxHp(hPlayer);
	if (StatsUnitGetValue(hPlayer, STATS_HITPOINTS, 0) > 0)
		StatsUnitSetValue(hPlayer, STATS_HITPOINTS, nMax, 0);
	nMax = StatsUnitGetBaseValue(hPlayer, STATS_MAXMANA, 0) + (ptCharStats->ManaPerLevel * nLevelDiff << 6);
	StatsUnitSetValue(hPlayer, STATS_MAXMANA, nMax, 0);
	nMax = StatsUnitCalcMaxMana(hPlayer);
	StatsUnitSetValue(hPlayer, STATS_MANA, nMax, 0);
	nMax = StatsUnitGetBaseValue(hPlayer, STATS_MAXSTAMINA, 0) + (ptCharStats->StaminaPerLevel * nLevelDiff << 6);
	StatsUnitSetValue(hPlayer, STATS_MAXSTAMINA, nMax, 0);
	nMax = StatsUnitCalcMaxStamina(hPlayer);
	StatsUnitSetValue(hPlayer, STATS_STAMINA, nMax, 0);
	StatsUnitAddValue(hPlayer, STATS_STATPTS, ptCharStats->StatPerLevel * nLevelDiff, 0);
	StatsUnitAddValue(hPlayer, STATS_NEWSKILLS, nLevelDiff, 0);
	SUnitProxyLevelUp(ptGame, hPlayer, nNewLevel);
	SUnitSetEvent(hPlayer, 2, hPlayer);
	SUnitForEachPlayer(ptGame, PlrEvalLevelUpEach, hPlayer);
	ITEMSModeReapplyStats(ptGame, hPlayer);
	ITEMSModeUpdateCharms(ptGame, hPlayer, TRUE);
	if (ptEventCallbackTable && ptEventCallbackTable->pfnLevelUp)
		((PFNEVENTLEVELUP)ptEventCallbackTable->pfnLevelUp)(ptGame->wGameId, (DWORD)UnitGetPlayerName(hPlayer), nClass, nNewLevel);
}

void __fastcall PlrEvalLevelUpEach(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	SCmdSendPlayerInfo(hUnit, (UNIT *)pArg);
}

static __inline void PlrEvalAddStrength(UNIT *hPlayer, int nPoints)
{
	if (!nPoints)
		return;
	StatsUnitAddValue(hPlayer, STATS_STATPTS, -nPoints, 0);
	StatsUnitAddValue(hPlayer, STATS_STRENGTH, nPoints, 0);
	UnitRoomAddToChangedList(hPlayer);
}

static __inline void PlrEvalAddEnergy(UNIT *hPlayer, int nPoints)
{
	CHARSTATSTXT *ptCharStats;

	if (!nPoints)
		return;
	ptCharStats = CharStatsGetRec(UnitGetClass(hPlayer));
	if (ptCharStats == NULL)
		return;
	StatsUnitAddValue(hPlayer, STATS_STATPTS, -nPoints, 0);
	StatsUnitAddValue(hPlayer, STATS_ENERGY, nPoints, 0);
	StatsUnitAddValue(hPlayer, STATS_MANA, ptCharStats->ManaPerMagic * nPoints << 6, 0);
	StatsUnitAddValue(hPlayer, STATS_MAXMANA, ptCharStats->ManaPerMagic * nPoints << 6, 0);
}

static __inline void PlrEvalAddDexterity(UNIT *hPlayer, int nPoints)
{
	if (!nPoints)
		return;
	StatsUnitAddValue(hPlayer, STATS_STATPTS, -nPoints, 0);
	StatsUnitAddValue(hPlayer, STATS_DEXTERITY, nPoints, 0);
	UnitRoomAddToChangedList(hPlayer);
}

static __inline void PlrEvalAddVitality(UNIT *hPlayer, int nPoints)
{
	CHARSTATSTXT *ptCharStats;
	int nMax;

	if (!nPoints)
		return;
	ptCharStats = CharStatsGetRec(UnitGetClass(hPlayer));
	if (ptCharStats == NULL)
		return;
	StatsUnitAddValue(hPlayer, STATS_STATPTS, -nPoints, 0);
	StatsUnitAddValue(hPlayer, STATS_VITALITY, nPoints, 0);
	StatsUnitAddValue(hPlayer, STATS_MAXHP, ptCharStats->LifePerVitality * nPoints << 6, 0);
	StatsUnitAddValue(hPlayer, STATS_HITPOINTS, ptCharStats->LifePerVitality * nPoints << 6, 0);
	nMax = StatsUnitGetValue(hPlayer, STATS_MAXHP, 0);
	if (StatsUnitGetValue(hPlayer, STATS_HITPOINTS, 0) > nMax)
		StatsUnitSetValue(hPlayer, STATS_HITPOINTS, nMax, 0);
	StatsUnitAddValue(hPlayer, STATS_MAXSTAMINA, ptCharStats->StaminaPerVitality * nPoints << 6, 0);
	StatsUnitAddValue(hPlayer, STATS_STAMINA, ptCharStats->StaminaPerVitality * nPoints << 6, 0);
	nMax = StatsUnitGetValue(hPlayer, STATS_MAXSTAMINA, 0);
	if (StatsUnitGetValue(hPlayer, STATS_STAMINA, 0) > nMax)
		StatsUnitSetValue(hPlayer, STATS_STAMINA, nMax, 0);
}

BOOL __fastcall PlrEvalAddStatPoint(UNIT *hPlayer, int nStat)
{
	if (!StatsUnitGetValue(hPlayer, STATS_STATPTS, 0))
		return FALSE;
	switch (nStat)
	{
	case STATS_STRENGTH:
		PlrEvalAddStrength(hPlayer, 1);
		break;
	case STATS_ENERGY:
		PlrEvalAddEnergy(hPlayer, 1);
		break;
	case STATS_DEXTERITY:
		PlrEvalAddDexterity(hPlayer, 1);
		break;
	case STATS_VITALITY:
		PlrEvalAddVitality(hPlayer, 1);
		break;
	default:
		return FALSE;
	}
	return TRUE;
}
