/* The statement logic of MonsterInitUnit, MonsterSetupStats, MonPropGetRec, MonsterGetScale, MonsterInitComponents, MonsterChangeClass, MonsterAddInitItem and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MONSTER\\Monster.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../AI/AiThink.h"
#include "Monster.h"
#include "MonsterAI.h"
#include "MonsterMode.h"
#include "MonsterRead.h"
#include "MonsterMsg.h"
#include "MinMax.h"
#include "../AI/AiGeneral.h"
#include "../PLAYER/Player.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/sunitproxy.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillAss.h"
#include "../ITEMS/Items.h"
#include "../ITEMS/ItemMode.h"
#include "MonsterChoose.h"

#define NUM_DIFFICULTY_LEVELS	3

static void __fastcall MonsterSetupStats(GAME *ptGame, GAMEROOM *hRoom, UNIT *hUnit, MONPOPSLOT *ptSlot);

void __fastcall MonsterSetPrevMode(UNIT *hUnit, int nMode)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(hUnit);
	if (ptMonster != NULL)
		ptMonster->nPrevMode = nMode;
}

int __fastcall MonsterGetPrevMode(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(hUnit);
	if (ptMonster == NULL)
		return 1;
	return ptMonster->nPrevMode;
}

void __fastcall MonsterSetLevelId(UNIT *hUnit, int nLevelId)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(hUnit);
	if (ptMonster != NULL)
		ptMonster->nLevelId = nLevelId;
}

int __fastcall MonsterGetLevelId(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(hUnit);
	if (ptMonster == NULL)
		return 0;
	return ptMonster->nLevelId;
}

BOOL __fastcall MonsterTestFlags(UNIT *hUnit, WORD wMask)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(hUnit);
	if (ptMonster == NULL)
		return FALSE;
	if (ptMonster->wFlags5c & wMask)
		return TRUE;
	return FALSE;
}

void __fastcall MonsterSetFlags(UNIT *hUnit, WORD wMask, BOOL bSet)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(hUnit);
	if (ptMonster == NULL)
		return;
	if (bSet)
		ptMonster->wFlags5c |= wMask;
	else
		ptMonster->wFlags5c &= ~wMask;
}

void __fastcall MonsterInitUnit(GAME *ptGame, GAMEROOM *hRoom, UNIT *hUnit, DWORD dwUnitId)
{
	MONSTERDATA *ptData;
	MONPOPSLOT *ptSlot;
	int nLevelId;
	int eMode;

	if (hUnit != NULL)
	{
		hUnit->dwId = dwUnitId;
		hUnit->dwFlags0 |= 10;
	}
	EventUnitInit(ptGame, hUnit);
	ptData = UnitReadMonsterData(hUnit);
	ptData->ptAi = AiGeneralNew(ptGame);
	ptData->ptModeData = MonsterModeCreate(ptGame);
	ptData->pptThreats = MonsterAIThreatListNew(ptGame);
	ptData->ptMonStats = MonStatsGetRec(UnitGetClass(hUnit));
	ptSlot = MonsterRegionAddClass(ptGame->aptMonRegions, hRoom, hUnit);
	MonsterSetupStats(ptGame, hRoom, hUnit, ptSlot);
	AiThinkSet(ptGame, hUnit, MonsterReadAi(hUnit), 0);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	ptData = UnitReadMonsterData(hUnit);
	if (ptData != NULL)
		ptData->nLevelId = nLevelId;
	eMode = UnitGetMode(hUnit);
	if (eMode != 0 && eMode != 12)
		QuestsAttachLevelQuest(ptGame, hUnit, hRoom, 1);
	else
		SUnitSetMode(ptGame, hUnit, eMode);
	SUnitResetAnim(hUnit);
}

__inline MONPROPTXT *MonPropGetRec(int nClass)
{
	MONSTATS *ptStats;

	ptStats = MonStatsGetRec(nClass);
	if (ptStats != NULL && ptStats->MonProp >= 0 && ptStats->MonProp < sgptDataTables->nNumMonProps)
		return sgptDataTables->ptMonPropTxt + ptStats->MonProp;
	return NULL;
}

static void __fastcall MonsterSetupStats(GAME *ptGame, GAMEROOM *hRoom, UNIT *hUnit, MONPOPSLOT *ptSlot)
{
	MONSTERLEVELSTATS tStats;
	MONSTERSCALE tScale;
	MONSTATS2TXT *ptStats2;
	MONPROPTXT *ptProps;
	MONSTATS *ptStats;
	BYTE bComponent;
	void *hList;
	int nDifficulty;
	int nPlayers;
	int nClass;
	int nLevel;
	int nLife;
	int i;

	if (hUnit == NULL)
		return;
	nClass = hUnit->dwClassId;
	if (UnitGetType(hUnit) != UNIT_MONSTER || hUnit->uTypeData.ptMonsterData == NULL)
		return;
	ptStats = hUnit->uTypeData.ptMonsterData->ptMonStats;
	if (ptStats == NULL)
		return;
	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return;
	MonsterInitComponents(ptSlot, hUnit);
	switch (nClass < sgptDataTables->nMonsterStats ? nClass : -1)
	{
	case 311:
		MonsterSetComponent(hUnit, 10, (BYTE)SeedRoll(&hUnit->tSeed, 4));
		break;
	case 312:
		bComponent = (BYTE)SeedRoll(&hUnit->tSeed, 4);
		MonsterSetComponent(hUnit, 10, bComponent);
		MonsterSetComponent(hUnit, 11, bComponent);
		break;
	}
	MonsterGetScale(ptGame, &tScale, hRoom, hUnit);
	nDifficulty = D2Min(D2Max(ptGame->bDifficultyLevel, 0), 2);
	if (MonsterGetHirelingKind(hUnit))
		nDifficulty = 0;
	nPlayers = 1;
	if (tScale.nPlayers >= 1)
		nPlayers = tScale.nPlayers;
	nLevel = ptStats->Level[nDifficulty];
	if (ptGame->fExpansion && nDifficulty > 0 && !(gdwBitMasks[MONSTATS_FLAG_noRatio] & ptStats->abFlags[0]) && !(gdwBitMasks[MONSTATS_FLAG_boss] & ptStats->abFlags[0]))
		nLevel = LvlTblsGetMonLvl(DungeonRoomGetLevelId(hRoom), LOBYTE(nDifficulty), ptGame->fExpansion);
	StatsUnitAllocStats(hUnit, 0, ITEMSModeStatChanged, ptGame);
	StatsUnitSetValue(hUnit, STATS_LEVEL, nLevel, 0);
	StatsUnitSetValue(hUnit, STATS_MONSTER_PLAYERCOUNT, nPlayers, 0);
	StatsUnitSetValue(hUnit, STATS_DAMAGERESIST, ptStats->ResDm[nDifficulty], 0);
	StatsUnitSetValue(hUnit, STATS_MAGICRESIST, ptStats->ResMa[nDifficulty], 0);
	StatsUnitSetValue(hUnit, STATS_FIRERESIST, ptStats->ResFi[nDifficulty], 0);
	StatsUnitSetValue(hUnit, STATS_LIGHTRESIST, ptStats->ResLi[nDifficulty], 0);
	StatsUnitSetValue(hUnit, STATS_COLDRESIST, ptStats->ResCo[nDifficulty], 0);
	StatsUnitSetValue(hUnit, STATS_POISONRESIST, ptStats->ResPo[nDifficulty], 0);
	StatsUnitSetValue(hUnit, STATS_TOBLOCK, ptStats->ToBlock[nDifficulty], 0);
	StatsUnitSetValue(hUnit, STATS_ATTACKRATE, 100, 0);
	StatsUnitSetValue(hUnit, STATS_VELOCITYPERCENT, 75, 0);
	StatsUnitSetValue(hUnit, STATS_OTHER_ANIMRATE, 100, 0);
	StatsUnitSetValue(hUnit, STATS_LAST_SENT_HP_PCT, 128, 0);
	i = GameHasLadderRules(ptGame);
	memset(&tStats, 0, sizeof(tStats));
	MonsterTblsCalcLevelStats(UnitGetClass(hUnit), i, nDifficulty, nLevel, 7, &tStats);
	nLife = SeedRollFrom(&hUnit->tSeed, tStats.nMinHP, tStats.nMaxHP + 1);
	nLife += UnitCalcPercent(nLife, tScale.nLifePlayers, 100);
	if (nLife >= 8388608)
		nLife = 8388607;
	nLife <<= 8;
	StatsUnitSetValue(hUnit, STATS_MAXHP, nLife, 0);
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLife, 0);
	StatsUnitSetValue(hUnit, STATS_ARMORCLASS, tStats.nAC, 0);
	StatsUnitSetValue(hUnit, STATS_EXPERIENCE, tStats.nExp + UnitCalcPercent(tStats.nExp, tScale.nExpPlayers, 100), 0);
	StatsUnitSetValue(hUnit, STATS_HPREGEN, ptStats->nDamageRegen * nLife >> 12, 0);
	MonsterApplyDifficulty(hUnit, ptGame->fExpansion, ptGame->bDifficultyLevel);
	hList = StatsAllocList(ptGame->pMemPool, 1, 0, 1, UnitGetId(hUnit));
	StatsUnitLinkList(hUnit, hList, TRUE);
	if (MonStatsTestFlag(ptStats, MONSTATS_FLAG_inventory))
	{
		if (MonStatsTestFlag(ptStats, MONSTATS_FLAG_interact))
			hUnit->ptInventory = (struct INVENTORY *)SUnitProxyGetInventory(ptGame, MonStatsCheckClass(nClass));
		else
			INVENTORYCreate(NULL, hUnit);
	}
	hUnit->ptSkills = SkillsAllocNode(ptGame->pMemPool);
	for (i = 0; i < 8; i++)
	{
		if (ptStats->Skill[i] >= 0 && ptStats->Sklvl[i] > 0)
		{
			SkillsSetLevel(hUnit, ptStats->Skill[i], tScale.nSkillBonus + ptStats->Sklvl[i], 0);
			if (ptStats->Skmode[i] >= 0)
				SkillsSetNodeMode(SkillsFindByKeyAnyItem(hUnit, ptStats->Skill[i]), ptStats->Skmode[i]);
		}
	}
	MonsterUnitApplyChartEffects(hUnit, tScale.nSkillBonus);
	if (ptStats2->abFlags[1] & gdwBitMasks[1])
		hUnit->dwFlags0 |= 4;
	if (MonStatsTestFlag(ptStats, MONSTATS_FLAG_petIgnore))
		hUnit->dwFlags0 |= 1073741824;
	ptProps = MonPropGetRec(UnitGetClass(hUnit));
	if (ptProps != NULL)
	{
		int i;

		for (i = 0; i < 6; i++)
		{
			if (ptProps->prop[nDifficulty][i].nModOffset < 0)
				break;
			if (ptProps->chance[nDifficulty][i] <= 0 || (int)(SeedStep(&hUnit->tSeed) % 100) < ptProps->chance[nDifficulty][i])
				ITEMSModsApplyPropertyRow(0, 0, hUnit, 0, 0, 0, &ptProps->prop[nDifficulty][i], 0, 64, 0);
		}
	}
	SkillsAssEquipPet(ptGame, NULL, hUnit, -1, nLevel, nLevel, TRUE);
}

void __fastcall MonsterStartMode(GAME *ptGame, UNIT *hUnit, DWORD dwX, DWORD dwY, DWORD dwUnused)
{
	int eMode;
	MONMODECHANGE tChange;

	eMode = UnitGetMode(hUnit);
#line 363
	PathSetVelocity(hUnit->ptPath, MonStatsGetRec(UnitGetClass(hUnit))->nVelocity << 8, D2_THIS_FILE, __LINE__);
	UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
	MonsterModeInit(hUnit, eMode, &tChange);
	tChange.nX = dwX;
	tChange.nY = dwY;
	MonsterModeSet(ptGame, &tChange, 1);
}

void __fastcall GameFreeMonsterUnits(GAME *ptGame)
{
	UNIT **phBucket;
	UNIT *hUnit;
	UNIT *hNext;
	int i;

	phBucket = ptGame->pUnitList[UNIT_MONSTER];
	for (i = 128; i; i--)
	{
		for (hUnit = *phBucket; hUnit; hUnit = hNext)
		{
			hNext = SUnitGetNextInList(hUnit);
			*phBucket = hNext;
			SUnitFree(ptGame, hUnit);
		}
		phBucket++;
	}
}

void __fastcall MonsterUnitFree(GAME *ptGame, UNIT *hUnit)
{
	MONSTERDATA *ptData;

	SUnitDmgFreeHeld(ptGame, hUnit);
	if (!MonStatsReadFlag(UnitGetClass(hUnit), MONSTATS_FLAG_interact))
	{
		SUnitFreeInventory(ptGame, hUnit);
		INVENTORYDestroy(hUnit->ptInventory);
	}
	if (hUnit->ptChatNode)
		ChatNodeFree(ptGame->pMemPool, hUnit->ptChatNode);
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		ptData = hUnit->uTypeData.ptMonsterData;
		if (ptData != NULL)
		{
			AiGeneralFree(ptGame, ptData->ptAi);
			MonsterModeFree(ptGame, ptData->ptModeData);
			MonsterAIThreatListFree(ptGame, ptData->pptThreats);
		}
	}
	EventUnitFree(ptGame, hUnit);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00573750): LevelClearRoomTargets is its only user */
void __fastcall MonsterClearTarget(GAME *ptGame, UNIT *hMonster, UNIT *hTarget)
{
	if (hTarget != SUnitGetTarget(ptGame, hMonster))
		return;
	UnitSetTarget(hMonster, NULL);
	PathSetTarget(hMonster->ptPath, NULL);
}

void __fastcall MonsterRestartAi(GAME *ptGame, UNIT *hUnit)
{
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	if (hUnit == NULL)
		return;
	if (UnitGetMode(hUnit) == 1)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 2, 0, 0);
	}
	else if (UnitGetMode(hUnit) == 12 || UnitGetMode(hUnit) == 0)
		return;
	switch (MonStatsCheckClass(MonsterGetClassBase(hUnit)))
	{
	case 110:
	case 118:
	case 136:
	case 247:
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 2, 0, 0);
		break;
	}
}

void __fastcall MonsterRemoveEvents(GAME *ptGame, UNIT *hUnit)
{
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	EventRemoveByType(ptGame, hUnit, EVENT_REGENERATE, 0);
}

static const int sganLifePercent[] = { 0, 0, 50, 100, 150, 200, 250, 300, 350 };
extern const int snLifePercents = sizeof(sganLifePercent) / sizeof(sganLifePercent[0]);
static const int sganExpPercent[] = { 0, 0, 50, 100, 150, 200, 250, 300, 350 };
extern const int snExpPercents = sizeof(sganExpPercent) / sizeof(sganExpPercent[0]);

__inline int __fastcall MonsterCalcLifePercent(int nPlayers)
{
	if (nPlayers < snLifePercents)
		return sganLifePercent[nPlayers];
	return 350 + (nPlayers - snLifePercents) * 50;
}

__inline int __fastcall MonsterCalcExpPercent(int nPlayers)
{
	if (nPlayers < snExpPercents)
		return sganExpPercent[nPlayers];
	return 350 + (nPlayers - snExpPercents) * 10;
}

void __fastcall MonsterGetScale(GAME *ptGame, MONSTERSCALE *ptScale, GAMEROOM *hRoom, UNIT *hUnit)
{
	MONSTERDATA *ptMonster;
	DIFFICULTYLEVELSTXT *ptLevel;
	int nPlayers;

	if (ptScale == NULL)
		return;
	memset(ptScale, 0, sizeof(*ptScale));
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptMonster = UnitReadMonsterData(hUnit);
	if (ptMonster == NULL || ptMonster->ptMonStats == NULL)
		return;
	if (ptMonster->ptMonStats->bAlign == 0)
	{
		nPlayers = PlayerCountAlive(ptGame);
		if (nPlayers < 1)
			nPlayers = 1;
		ptScale->nLifePlayers = MonsterCalcLifePercent(nPlayers);
		ptScale->nExpPlayers = MonsterCalcExpPercent(nPlayers);
		ptScale->nPlayers = nPlayers;
	}
	else
		ptScale->nPlayers = 1;
	ptLevel = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (ptGame->bDifficultyLevel >= NUM_DIFFICULTY_LEVELS)
		ptGame->bDifficultyLevel = NUM_DIFFICULTY_LEVELS - 1;
	ptScale->nSkillBonus = ptLevel->MonsterSkillBonus;
	ptScale->nDifficulty = ptGame->bDifficultyLevel;
}

struct MONCOMPONENTS
{
	BYTE ab[16];
};

__inline struct MONCOMPONENTS *MonsterReadComponents(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return NULL;
	ptMonster = hUnit->uTypeData.ptMonsterData;
	return ptMonster != NULL ? (struct MONCOMPONENTS *)ptMonster->abComponentVariations : NULL;
}

void __fastcall MonsterInitComponents(MONPOPSLOT *ptSlot, UNIT *hUnit)
{
	struct MONCOMPONENTS *ptComponents;
	struct MONCOMPONENTS *ptSet;
	int nLeft;
	int nSet;
	int i;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	if (ptSlot != NULL && ptSlot->bNumSets > 0)
	{
		nSet = SeedRoll(&hUnit->tSeed, ptSlot->bNumSets);
		ptSet = (struct MONCOMPONENTS *)ptSlot->abVariations[nSet];
		ptComponents = MonsterReadComponents(hUnit);
		if (ptComponents != NULL)
			*ptComponents = *ptSet;
		return;
	}
	ptComponents = MonsterReadComponents(hUnit);
	for (nLeft = 16, i = 0; nLeft; nLeft--, i++)
		ptComponents->ab[i] = (BYTE)SeedRoll(&hUnit->tSeed, MonsterRandGetComponentTableByte(hUnit, i));
}

BOOL __fastcall MonsterHasComponents(UNIT *hUnit)
{
	BYTE *pbComponent;
	int i;

	pbComponent = (BYTE *)MonsterReadComponents(hUnit);
	for (i = 0; i < 16; i++)
	{
		if (*pbComponent)
			return TRUE;
		pbComponent++;
	}
	return FALSE;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00573c00) */
void __fastcall MonsterKillAllInLevel(GAME *ptGame, int nClass, int nOtherClass, int nLevelId)
{
	GAMEROOM *hRoom;
	UNIT *hUnit;
	UNIT *hNext;
	BYTE bAct;
	MONMODECHANGE tReq;

	bAct = DrlgGetActNum(nLevelId);
	if (ptGame->ptAct[bAct] == NULL)
		return;
	for (hRoom = DungeonActGetFirstRoom(ptGame->ptAct[bAct]); hRoom; hRoom = hRoom->ptActNext)
	{
		if (nLevelId && DungeonRoomGetLevelId(hRoom) != nLevelId)
			continue;
		for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hNext)
		{
			hNext = hUnit->ptRoomNext;
			if (UnitGetType(hUnit) == UNIT_MONSTER && (UnitGetClass(hUnit) == nClass || UnitGetClass(hUnit) == nOtherClass) && !SUnitIsDead(hUnit) && !StatsUnitGetAlignment(hUnit))
			{
				MonsterModeInit(hUnit, MONMODE_DEATH, &tReq);
				MonsterModeSet(ptGame, &tReq, TRUE);
			}
		}
	}
}

BOOL __fastcall MonsterChangeClass(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwMode)
{
	MONSTATS *ptStats;
	GAMEROOM *hRoom;
	DWORD dwUnitId;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL || !(ptStats->abFlags[3] & gdwBitMasks[MONSTATS_FLAG_enabled & 7]))
		return FALSE;
	hRoom = UnitGetPathRoom(hUnit);
	dwUnitId = UnitGetId(hUnit);
	MonsterUnitFree(ptGame, hUnit);
	hUnit->dwClassId = nClass;
	MonsterInitUnit(ptGame, hRoom, hUnit, dwUnitId);
	UnitSetMode(hUnit, dwMode);
	return TRUE;
}

void __fastcall MonsterAddInitItem(GAME *ptGame, UNIT *hMonster, const void *ptInitItem, int nLevel, int nQuality)
{
	const INITITEM *ptItem;
	UNIT *hItem;
	int nItemId;

	if (UnitGetType(hMonster) != UNIT_MONSTER)
		return;
	if (hMonster->ptInventory == NULL)
		INVENTORYCreate(NULL, hMonster);
	ptItem = (const INITITEM *)ptInitItem;
	if (!ItemTblsFindItemByCode(ptItem->dwCode, &nItemId))
		return;
	hItem = ITEMSCreate(hMonster, nItemId, ptGame, 4, nQuality, 1, 1, nLevel, FALSE, 0, 0);
	if (hItem == NULL)
		return;
	ITEMSDataSetFlags(hItem, ITEMFLAG_OWNED, TRUE);
	ITEMSSetCategory(hItem, ptItem->bLoc);
	if (ptItem->bLoc)
	{
		int nResult;

		if (!ITEMSModeEquipCursorItem(ptGame, hMonster, UnitGetId(hItem), ITEMSGetCategory(hItem), TRUE, &nResult))
		{
			SUnitFree(ptGame, hItem);
			return;
		}
		StatsUnitSetValue(hItem, STATS_DURABILITY, StatsUnitCalcMaxDurability(hItem), 0);
	}
}
