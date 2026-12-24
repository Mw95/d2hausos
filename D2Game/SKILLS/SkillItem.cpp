/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkillItem.cpp"
#include "D2Macros.h"
#include "MinMax.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../ITEMS/ItemMode.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/Objects.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlrTrade.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitEvent.h"
#include "../UNIT/SUnitMsg.h"
#include "SkillItem.h"
#include "SkillItemEffect.h"
#include "SkillNec.h"
#include "Skills.h"
#include "../QUESTS/a5q5.h"
#include "../AI/AiUtil.h"

#define SUNITEVENT_DEATH		13
#define NUM_ITEM_STATS			3
#define NUM_CURE_STATES			2
#define OPENWOUNDS_FRAMES		200
#define SLOW_FRAMES				750
#define REVIVE_FRAMES			1500

#define ITEMEVENTSTAT(hUnit, nSkill)	StatsGetTotalValue((hUnit), (DWORD)(nSkill) >> 16, (nSkill))

struct ITEMSPELL
{
 	PFNITEMSPELL	pfnSpellInit;
 	PFNITEMSPELL	pfnSpell;
};
typedef struct ITEMSPELL ITEMSPELL;

static ITEMSPELL sgtItemSpellTbl[31] =
{
	{ NULL, NULL },
	{ SkillsItemOnItemStart, SkillsItemOnItem },
	{ NULL, SkillsItemPortal },
	{ NULL, SkillsItemPotion },
	{ NULL, SkillsItemPotionPlain },
	{ NULL, SkillsItemPotionPercent },
	{ NULL, SkillsItemCureStates },
	{ NULL, SkillsItemInteract },
	{ NULL, SkillsItemAddStat },
	{ NULL, SkillsItemTimedStats },
	{ NULL, SkillsItemFireBall },
	{ NULL, SkillsItemFireBallAt },
};
static int sgnItemSpellTblSize = sizeof(sgtItemSpellTbl) / sizeof(sgtItemSpellTbl[0]);

BOOL __fastcall SkillsItemOnItemStart(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	int nSpellIcon;

	ITEMSDataSetFlags(hItem, ITEMFLAG_INUSE, TRUE);
	nSpellIcon = ITEMSGetSpellIcon(hItem);
	if (nSpellIcon >= 0)
#line 65
		SCmdSendSpellIcon(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, nSpellIcon, 0, 1, (WORD)nSkill);
	return TRUE;
}

static __inline BOOL SkillsItemIsCarried(UNIT *hUnit, UNIT *hItem)
{
	void *hNode;

	if (hUnit->ptInventory == NULL)
		return FALSE;
	for (hNode = INVENTORYGetCategoryListHead(hUnit->ptInventory); hNode; hNode = INVENTORYNodeGetNext(hNode))
	{
		if (INVENTORYNodeGetKeyA(hNode) == hItem)
			return TRUE;
	}
	return FALSE;
}

static __inline void SkillsItemResetInUse(UNIT *hUnit)
{
	void *hNode;
	UNIT *hOther;

	if (hUnit->ptInventory == NULL)
		return;
	for (hNode = INVENTORYGetCategoryListHead(hUnit->ptInventory); hNode; hNode = INVENTORYNodeGetNext(hNode))
	{
		hOther = INVENTORYNodeGetKeyA(hNode);
#line 120
		if (ITEMSDataTestFlagsDebug(hOther, ITEMFLAG_INUSE, __LINE__, D2_THIS_FILE))
		{
			ITEMSDataSetFlags(hOther, ITEMFLAG_INUSE, FALSE);
#line 123
			SCmdSendSpellIcon(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hOther, 255, 1, 0, 65535);
		}
	}
}

BOOL __fastcall SkillsItemOnItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	if (PlrTradeIsTrading(ptGame, hUnit))
		return FALSE;
#line 148
	if (ITEMSDataTestFlagsDebug(hTarget, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
		return FALSE;
	if (!SkillsItemIsCarried(hUnit, hTarget))
		return FALSE;
	ITEMSModeMarkHandItem(ptGame, hUnit, hTarget);
	return TRUE;
}

BOOL __fastcall SkillsItemPortal(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	GAMEROOM *hRoom;
	DWORD dwTown;
	UNIT *hPortal;
	UNIT *hOther;
	DWORD dwMade;
	BYTE bAct;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return FALSE;
	hUnit->dwFlags0 |= 64;
	hRoom = UnitGetPathRoom(hUnit);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	dwTown = DungeonActGetTownLevelId(bAct);
	if (DungeonRoomIsTown(hRoom))
	{
		SUnitSetEvent(hUnit, 24, hUnit);
		return FALSE;
	}
	PlayerRemovePortal(ptGame, hUnit);
	hPortal = NULL;
	dwMade = SkillsOpenPortal(ptGame, hUnit, hRoom, UnitReadX(hUnit), UnitReadY(hUnit), dwTown, &hPortal, OBJECT_PORTAL, 0);
	SUnitSetEvent(hUnit, 7, NULL);
	if (dwMade)
	{
		PlayerSetPortalId(hUnit, UnitGetId(hPortal));
		if (hPortal)
		{
			ObjectEvalSetLinkValue(hPortal, UnitGetId(hUnit));
			hOther = SUnitGetPortalTarget(ptGame, hPortal);
			if (hOther)
			{
				ObjectEvalSetLinkValue(hOther, UnitGetId(hUnit));
				A5Q5PortalOpened(ptGame, hOther);
			}
			A5Q5PortalOpened(ptGame, hPortal);
		}
	}
	if (hItem)
#line 219
		SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)UnitGetType(hItem), UnitGetId(hItem));
	return dwMade;
}

static __inline void SkillsItemSendLife(UNIT *hUnit)
{
	BYTE bSent;
	BYTE bShare;
	int nChange;

	bSent = (BYTE)StatsUnitGetValue(hUnit, STATS_LAST_SENT_HP_PCT, 0);
	bShare = MonsterReadLifeShare(hUnit);
	nChange = bSent - bShare;
	if (nChange < 0)
		nChange = -nChange;
	if (nChange > 4)
	{
		SUnitMsgLifeShare(hUnit, bShare);
		StatsUnitSetValue(hUnit, STATS_LAST_SENT_HP_PCT, bShare, 0);
	}
}

static __inline D2SEED *SkillsItemGetSeed(UNIT *hUnit)
{
	return &hUnit->tSeed;
}

BOOL __fastcall SkillsItemPotion(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	ITEMSTXT *ptItem;
	ITEMSTATCOSTTXT *ptStat;
	void *hList;
	int nLength;
	int nState;
	int nLeft;
	int nEnd;
	int nStat;
	int nValue;
	int nTotal;
	int nCurrent;
	int nMax;
	BOOL fUsed;
	BOOL fLife;
	int i;

	ptItem = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItem == NULL)
		return FALSE;
	nLength = ITEMSCalcFormula(hUnit, hItem, ptItem->len);
	nState = ptItem->state;
	hList = 0;
	nLeft = 0;
	if (nLength > 0)
	{
		if (nState <= 0 || nState >= sgptDataTables->nNumStates)
			return FALSE;
		hList = StatsFindListByState(hUnit, nState);
		if (hList)
			nLeft = StatsGetListEndFrame(hList) - ptGame->nFrame;
	}
	fUsed = FALSE;
	fLife = FALSE;
	for (i = 0; i < NUM_ITEM_STATS; i++)
	{
		nStat = ptItem->stat[i];
		if (nStat < 0 || nStat >= sgptDataTables->nNumStats)
			break;
		ptStat = sgptDataTables->ptItemStatCostTxt + nStat;
		if (ptStat == NULL)
			continue;
		nValue = ITEMSCalcFormula(hUnit, hItem, ptItem->calc[i]);
		switch (nStat)
		{
		case STATS_HPREGEN:
			nValue <<= 8;
		case STATS_HITPOINTS:
			nValue = ITEMSScaleValueByPlayerClass(hUnit, nValue);
			nMax = StatsUnitGetValue(hUnit, STATS_VITALITY, 0);
			if (nMax > 0)
			{
				int nChance;

				nChance = (DWORD)GameRoll(SkillsItemGetSeed(hUnit), nMax) >> 1;
				if (SeedRoll(SkillsItemGetSeed(hUnit), 100) < nChance)
					nValue += nValue;
			}
			break;
		case STATS_MANARECOVERY:
			nValue <<= 8;
		case STATS_MANA:
			nValue = ITEMSScaleValueByPlayerClassAlt(hUnit, nValue);
			nMax = StatsUnitGetValue(hUnit, STATS_ENERGY, 0);
			if (nMax > 0)
			{
				int nChance;

				nChance = (DWORD)GameRoll(SkillsItemGetSeed(hUnit), nMax) >> 1;
				if (SeedRoll(SkillsItemGetSeed(hUnit), 100) < nChance)
					nValue += nValue;
			}
			break;
		}
		nValue <<= ptStat->valshift;
		if (nValue <= 0)
			continue;
		switch (nStat)
		{
		case STATS_HITPOINTS:
			fLife = TRUE;
		case STATS_HPREGEN:
			if (UnitGetType(hUnit) == UNIT_PLAYER)
				nValue = SkillsBloodGolemHeal(ptGame, hUnit, nValue);
			break;
		}
		if (nLength <= 0)
		{
			nCurrent = StatsUnitGetValue(hUnit, nStat, 0);
			if ((WORD)ptStat->maxstat < sgptDataTables->nNumStats)
			{
				nMax = StatsUnitGetValue(hUnit, (WORD)ptStat->maxstat, 0);
				if (nCurrent + nValue > nMax)
					nValue = nMax - nCurrent;
			}
			StatsUnitAddValue(hUnit, nStat, nValue, 0);
			fUsed = TRUE;
		}
		else
		{
			nEnd = ptGame->nFrame + nLeft + nLength;
			if (hList == NULL)
			{
				hList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
				if (hList == NULL)
					continue;
				StatsSetListState(hList, nState);
				StatsUnitSetActiveStateBit(hUnit, nState, TRUE);
				if (UnitGetType(hUnit) != UNIT_PLAYER)
				{
					EventRemoveByType(ptGame, hUnit, EVENT_REGENERATE, 0);
					EventAdd(ptGame, hUnit, EVENT_REGENERATE, ptGame->nFrame + 1, 0, 0);
				}
				StatsSetListRemoveCallback(hList, SkillsStateRemove);
				StatsUnitLinkList(hUnit, hList, TRUE);
			}
			StatsSetListEndFrame(hList, nEnd);
			nTotal = StatsListGetValueA(hList, nStat, 0) * nLeft + nValue;
			if (i == 0)
				EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
			if (nLeft + nLength > 0)
				StatsListSetValueB(hList, nStat, nTotal / (nLeft + nLength), 0);
			fUsed = TRUE;
		}
	}
	if (fLife && UnitGetType(hUnit) == UNIT_PLAYER)
		SkillsItemSendLife(hUnit);
	return fUsed;
}

BOOL __fastcall SkillsItemPotionPlain(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	ITEMSTXT *ptItem;
	ITEMSTATCOSTTXT *ptStat;
	void *hList;
	int nLength;
	int nState;
	int nLeft;
	int nEnd;
	int nStat;
	int nValue;
	int nTotal;
	int nCurrent;
	int nMax;
	BOOL fUsed;
	BOOL fLife;
	int i;

	ptItem = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItem == NULL)
		return FALSE;
	nLength = ITEMSCalcFormula(hUnit, hItem, ptItem->len);
	nState = ptItem->state;
	hList = 0;
	nLeft = 0;
	if (nLength > 0)
	{
		if (nState <= 0 || nState >= sgptDataTables->nNumStates)
			return FALSE;
		hList = StatsFindListByState(hUnit, nState);
		if (hList)
			nLeft = StatsGetListEndFrame(hList) - ptGame->nFrame;
	}
	fUsed = FALSE;
	fLife = FALSE;
	for (i = 0; i < NUM_ITEM_STATS; i++)
	{
		nStat = ptItem->stat[i];
		if (nStat < 0 || nStat >= sgptDataTables->nNumStats)
			break;
		ptStat = sgptDataTables->ptItemStatCostTxt + nStat;
		if (ptStat == NULL)
			continue;
		nValue = ITEMSCalcFormula(hUnit, hItem, ptItem->calc[i]);
		if (nStat == STATS_MANARECOVERY || nStat == STATS_HPREGEN)
			nValue <<= 8;
		nValue <<= ptStat->valshift;
		if (nValue <= 0)
			continue;
		switch (nStat)
		{
		case STATS_HITPOINTS:
			fLife = TRUE;
		case STATS_HPREGEN:
			if (UnitGetType(hUnit) == UNIT_PLAYER)
				nValue = SkillsBloodGolemHeal(ptGame, hUnit, nValue);
			break;
		}
		if (nLength <= 0)
		{
			nCurrent = StatsUnitGetValue(hUnit, nStat, 0);
			if ((WORD)ptStat->maxstat < sgptDataTables->nNumStats)
			{
				nMax = StatsUnitGetValue(hUnit, (WORD)ptStat->maxstat, 0);
				if (nCurrent + nValue > nMax)
					nValue = nMax - nCurrent;
			}
			StatsUnitAddValue(hUnit, nStat, nValue, 0);
			fUsed = TRUE;
		}
		else
		{
			nEnd = ptGame->nFrame + nLeft + nLength;
			if (hList == NULL)
			{
				hList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
				if (hList == NULL)
					continue;
				StatsSetListState(hList, nState);
				StatsUnitSetActiveStateBit(hUnit, nState, TRUE);
				if (UnitGetType(hUnit) != UNIT_PLAYER)
				{
					EventRemoveByType(ptGame, hUnit, EVENT_REGENERATE, 0);
					EventAdd(ptGame, hUnit, EVENT_REGENERATE, ptGame->nFrame + 1, 0, 0);
				}
				StatsSetListRemoveCallback(hList, SkillsStateRemove);
				StatsUnitLinkList(hUnit, hList, TRUE);
			}
			StatsSetListEndFrame(hList, nEnd);
			nTotal = StatsListGetValueA(hList, nStat, 0) * nLeft + nValue;
			if (i == 0)
				EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
			if (nLeft + nLength > 0)
				StatsListSetValueB(hList, nStat, nTotal / (nLeft + nLength), 0);
			fUsed = TRUE;
		}
	}
	if (fLife && UnitGetType(hUnit) == UNIT_PLAYER)
		SkillsItemSendLife(hUnit);
	return fUsed;
}

BOOL __fastcall SkillsItemPotionPercent(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	ITEMSTXT *ptItem;
	ITEMSTATCOSTTXT *ptStat;
	void *hList;
	int nLength;
	int nState;
	int nLeft;
	int nEnd;
	int nStat;
	int nValue;
	int nTotal;
	int nCurrent;
	int nMax;
	int nPercent;
	BYTE bShare;
	BOOL fUsed;
	BOOL fLife;
	int i;

	ptItem = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItem == NULL)
		return FALSE;
	nLength = ITEMSCalcFormula(hUnit, hItem, ptItem->len);
	nState = ptItem->state;
	hList = 0;
	nLeft = 0;
	if (nLength > 0)
	{
		if (nState <= 0 || nState >= sgptDataTables->nNumStates)
			return FALSE;
		hList = StatsFindListByState(hUnit, nState);
		if (hList)
			nLeft = StatsGetListEndFrame(hList) - ptGame->nFrame;
	}
	fUsed = FALSE;
	fLife = FALSE;
	for (i = 0; i < NUM_ITEM_STATS; i++)
	{
		nStat = ptItem->stat[i];
		ptStat = ItemStatCostGetRec(nStat);
		if (ptStat == NULL || (WORD)ptStat->maxstat >= sgptDataTables->nNumStats)
			continue;
		nPercent = ITEMSCalcFormula(hUnit, hItem, ptItem->calc[i]);
		if (nPercent <= 0)
			continue;
		nMax = StatsUnitGetValue(hUnit, (WORD)ptStat->maxstat, 0);
		nValue = UnitCalcPercent(nMax, nPercent, 100);
		if (nPercent == 100)
			nValue = nMax;
		switch (nStat)
		{
		case STATS_HITPOINTS:
			fLife = TRUE;
		case STATS_HPREGEN:
			if (UnitGetType(hUnit) == UNIT_PLAYER)
				nValue = SkillsBloodGolemHeal(ptGame, hUnit, nValue);
			break;
		}
		if (nLength <= 0)
		{
			nCurrent = StatsUnitGetValue(hUnit, nStat, 0);
			if (nCurrent + nValue > nMax)
				nValue = nMax - nCurrent;
			StatsUnitAddValue(hUnit, nStat, nValue, 0);
			fUsed = TRUE;
		}
		else
		{
			nEnd = ptGame->nFrame + nLeft + nLength;
			if (hList == NULL)
			{
				hList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
				if (hList == NULL)
					continue;
				StatsSetListState(hList, nState);
				StatsUnitSetActiveStateBit(hUnit, nState, TRUE);
				if (UnitGetType(hUnit) != UNIT_PLAYER)
				{
					EventRemoveByType(ptGame, hUnit, EVENT_REGENERATE, 0);
					EventAdd(ptGame, hUnit, EVENT_REGENERATE, ptGame->nFrame + 1, 0, 0);
				}
				StatsSetListRemoveCallback(hList, SkillsStateRemove);
				StatsUnitLinkList(hUnit, hList, TRUE);
			}
			StatsSetListEndFrame(hList, nEnd);
			nTotal = StatsListGetValueA(hList, nStat, 0) * nLeft + nValue;
			if (i == 0)
				EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
			if (nLeft + nLength > 0)
				StatsListSetValueB(hList, nStat, nTotal / (nLeft + nLength), 0);
			fUsed = TRUE;
		}
	}
	if (fLife && UnitGetType(hUnit) == UNIT_PLAYER)
	{
		bShare = MonsterReadLifeShare(hUnit);
		SUnitMsgLifeShare(hUnit, bShare);
		StatsUnitSetValue(hUnit, STATS_LAST_SENT_HP_PCT, bShare, 0);
	}
	return fUsed;
}

BOOL __fastcall SkillsItemTimedStats(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	ITEMSTXT *ptItem;
	void *hList;
	int nState;
	int nLength;
	int nLeft;
	int nEnd;
	int nStat;
	int nValue;
	int nMax;
	int i;

	ptItem = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItem == NULL)
		return FALSE;
	nState = ptItem->state;
	if (nState <= 0 || nState >= sgptDataTables->nNumStates)
		return FALSE;
	nLength = ITEMSCalcFormula(hUnit, hItem, ptItem->len);
	if (nLength <= 0)
		return FALSE;
	SkillsEndStateGroup(hUnit, nState, FALSE);
	nLeft = 0;
	hList = StatsFindListByState(hUnit, nState);
	if (hList)
		nLeft = StatsGetListEndFrame(hList) - ptGame->nFrame;
	nEnd = ptGame->nFrame + nLeft + nLength;
	if (hList == NULL)
	{
		hList = StatsAllocList(ptGame->pMemPool, 2, 0, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList == NULL)
			return FALSE;
		StatsSetListState(hList, nState);
		StatsUnitSetActiveStateBit(hUnit, nState, TRUE);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList, TRUE);
	}
	if (nEnd)
	{
		StatsSetListEndFrame(hList, nEnd);
		EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
	}
	for (i = 0; i < NUM_ITEM_STATS; i++)
	{
		nStat = ptItem->stat[i];
		if (ItemStatCostGetRec(nStat) == NULL)
			continue;
		nValue = ITEMSCalcFormula(hUnit, hItem, ptItem->calc[i]);
		if (!nValue)
			continue;
		StatsListSetValueB(hList, nStat, nValue, 0);
		if (nStat == STATS_STAMINARECOVERYBONUS && nValue > 0)
		{
			nMax = StatsUnitGetValue(hUnit, STATS_MAXSTAMINA, 0);
			if (StatsUnitGetValue(hUnit, STATS_STAMINA, 0) < nMax)
				StatsUnitSetValue(hUnit, STATS_STAMINA, nMax + 256, 0);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsItemCureStates(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	ITEMSTXT *ptItem;
	void *hList;
	int nState;
	BOOL fUsed;
	int i;

	ptItem = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItem == NULL)
		return FALSE;
	fUsed = FALSE;
	for (i = 0; i < NUM_CURE_STATES; i++)
	{
		nState = ptItem->cstate[i];
		if (nState > 0 && nState < sgptDataTables->nNumStates)
		{
			hList = StatsFindListByState(hUnit, nState);
			if (hList)
			{
				StatsUnitUnlinkList(hUnit, hList);
				StatsListFree(hList);
			}
			if (StatsGetState(hUnit, nState))
				StatsUnitSetActiveStateBit(hUnit, nState, FALSE);
			fUsed = TRUE;
		}
	}
	if (SkillsItemTimedStats(ptGame, hUnit, hItem, hTarget, dwX, dwY, nSkill))
		fUsed = TRUE;
	return fUsed;
}

BOOL __fastcall SkillsItemAddStat(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	int nStat;
	int nValue;

	nStat = ITEMSDataGetUniqueOrSetRow(hItem);
	if (nStat >= 0 && nStat < sgptDataTables->nNumStats)
	{
		nValue = StatsUnitGetValue(hItem, STATS_VALUE, 0);
		if (nValue)
		{
			StatsUnitAddValue(hUnit, nStat, nValue, 0);
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall SkillsItemInteract(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	UNIT *hOther;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return FALSE;
	if (PlayerIsBusy(hUnit))
	{
		hOther = SUnitGetInteractUnit(ptGame, hUnit);
		if (UnitGetType(hOther) != UNIT_OBJECT || UnitGetClass(hOther) != OBJECT_BANK)
			return FALSE;
		SUnitResetInteract(hUnit);
		ITEMSModeResetBookSkills(ptGame, hUnit);
#line 948
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 17);
	}
	SUnitSetInteract(hUnit, UNIT_ITEM, UnitGetId(hItem));
#line 962
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 21);
	ITEMSModeResetBookSkills(ptGame, hUnit);
	return FALSE;
}

BOOL __fastcall SkillsItemFireBall(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	UNIT *hOther;

	if (ItemTblsGetItemStats(UnitGetClass(hItem)) == NULL)
		return FALSE;
	hOther = SUnitGetTarget(ptGame, hUnit);
	if (hOther != NULL)
		return SkillsItemEffectOn(hUnit, SKILL_FIRE_BALL, 1, hOther, FALSE);
	return SkillsItemEffectAt(hUnit, SKILL_FIRE_BALL, 1, PathGetTargetX(hUnit->ptPath), PathGetTargetY(hUnit->ptPath), FALSE);
}

BOOL __fastcall SkillsItemFireBallAt(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill)
{
	if (ItemTblsGetItemStats(UnitGetClass(hItem)) == NULL)
		return FALSE;
	return SkillsItemEffectAt(hUnit, SKILL_FIRE_BALL, 1, (WORD)dwX, (WORD)dwY, FALSE);
}

BOOL __fastcall SkillsItemUseSpell(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY)
{
	BOOKSTXT *ptBook;
	ITEMSTXT *ptItem;
	int nSpell;
	int nSkill;
	BOOL fUsed;

	if (hUnit == NULL || (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER))
		return FALSE;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	nSpell = -1;
	nSkill = -1;
	if (ITEMSIsA(hItem, ITEMTYPE_TOME) || ITEMSIsA(hItem, ITEMTYPE_SCROLL))
	{
		ptBook = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
		if (ptBook != NULL)
		{
			nSpell = ptBook->pSpell;
			nSkill = ptBook->bookskill;
		}
	}
	if (nSpell <= 0)
	{
		ptItem = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItem != NULL)
			nSpell = ptItem->pSpell;
		if (nSpell <= 0)
			return FALSE;
	}
	if (nSpell >= sgnItemSpellTblSize)
		return FALSE;
#line 1131
	if (sgtItemSpellTbl[nSpell].pfnSpellInit != NULL && !ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_INUSE, __LINE__, D2_THIS_FILE))
	{
		if (!sgtItemSpellTbl[nSpell].pfnSpellInit(ptGame, hUnit, hItem, NULL, dwX, dwY, nSkill))
		{
			SkillsItemResetInUse(hUnit);
#line 1136
			SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)UnitGetType(hItem), UnitGetId(hItem));
		}
		return FALSE;
	}
	if (sgtItemSpellTbl[nSpell].pfnSpell == NULL)
		return FALSE;
	ITEMSDataSetFlags(hItem, ITEMFLAG_INUSE, TRUE);
	fUsed = sgtItemSpellTbl[nSpell].pfnSpell(ptGame, hUnit, hItem, hTarget, dwX, dwY, nSkill);
	if (!fUsed)
	{
		SkillsItemResetInUse(hUnit);
#line 1152
		SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)UnitGetType(hItem), UnitGetId(hItem));
	}
	return fUsed;
}

BOOL __fastcall SkillsItemUseBook(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	BOOKSTXT *ptBook;
	void *hNode;
	UNIT *hItem;
	int nWanted;

	if (hUnit->ptInventory != NULL)
	{
		hNode = INVENTORYGetCategoryListHead(hUnit->ptInventory);
		if (hNode)
		{
			nWanted = nSkill;
			do
			{
				hItem = INVENTORYNodeGetKeyA(hNode);
				if (ITEMSIsA(hItem, ITEMTYPE_TOME))
				{
					ptBook = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
					if (ptBook != NULL && ptBook->bookskill == nWanted && StatsUnitGetValue(hItem, STATS_QUANTITY, 0) > 0)
						break;
				}
				else if (ITEMSIsA(hItem, ITEMTYPE_SCROLL))
				{
					ptBook = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
					if (ptBook != NULL && ptBook->scrollskill == nWanted)
						break;
				}
				hNode = INVENTORYNodeGetNext(hNode);
			} while (hNode);
			if (hNode)
			{
				switch (INVENTORYNodeGetCategory(hNode))
				{
				case 1:
					ITEMSModeUseItem(ptGame, hUnit, UnitGetId(hItem), UnitReadX(hItem), UnitReadY(hItem), &nSkill);
					return TRUE;
				case 2:
					ITEMSModeUseBeltItem(ptGame, hUnit, UnitGetId(hItem), UnitReadX(hItem), UnitReadY(hItem), &nSkill, FALSE);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

void __fastcall SkillsItemStartAura(GAME *ptGame, UNIT *hUnit, int nItemId, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nFrame;

	if (hUnit == NULL)
		return;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || !(ptSkill->abFlags[0] & gdwBitMasks[5]) || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return;
	EventRemoveByType(ptGame, hUnit, EVENT_AURA, nItemId);
	nFrame = SkillsGetPeriodFrame(ptGame, hUnit, ptSkill, nSkill, nLevel);
	EventAdd(ptGame, hUnit, EVENT_AURA, nFrame, nItemId, nSkill);
	if (ptSkill->abFlags[1] & gdwBitMasks[7])
		SkillsDispatch(ptGame, hUnit, nSkill, nLevel, TRUE, TRUE, FALSE);
}

void __fastcall SkillsItemEndAura(GAME *ptGame, UNIT *hUnit, int nItemId, int nSkill)
{
	SKILLSTXT *ptSkill;
	void *hList;

	if (hUnit == NULL)
		return;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || !(ptSkill->abFlags[0] & gdwBitMasks[5]) || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return;
	StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, FALSE);
	hList = StatsFindListByState(hUnit, ptSkill->aurastate);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	EventRemoveByType(ptGame, hUnit, EVENT_AURA, nItemId);
}

BOOL __fastcall SkillsItemReturnDamage(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	int nValue;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	if (!UnitReadFlag0(hTarget, UNITFLAG0_TARGET))
		return FALSE;
	nValue = ITEMEVENTSTAT(hUnit, nSkill);
	if (nValue <= 0)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags |= 16417;
	tDamage.nPhysicalDamage = nValue << 8;
	tDamage.dwHitClass = 141;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsItemReturnLightning(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	int nValue;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	if (!UnitReadFlag0(hTarget, UNITFLAG0_TARGET))
		return FALSE;
	nValue = ITEMEVENTSTAT(hUnit, nSkill);
	if (nValue <= 0)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags |= 16417;
	tDamage.nLightningDamage = nValue << 8;
	tDamage.dwHitClass = 77;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsItemReturnFire(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	int nValue;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	if (!UnitReadFlag0(hTarget, UNITFLAG0_TARGET))
		return FALSE;
	nValue = ITEMEVENTSTAT(hUnit, nSkill);
	if (nValue <= 0)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags |= 16417;
	tDamage.nFireDamage = nValue << 8;
	tDamage.dwHitClass = 45;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsItemReturnCold(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	int nValue;
	int nTargetLevel;
	int nUnitLevel;
	int nLength;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	if (!UnitReadFlag0(hTarget, UNITFLAG0_TARGET))
		return FALSE;
	nValue = ITEMEVENTSTAT(hUnit, nSkill);
	if (nValue <= 0)
		return FALSE;
	nTargetLevel = StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
	nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nLength = 25;
	if (nUnitLevel > nTargetLevel)
		nLength = (nUnitLevel - nTargetLevel) * 10 + 25;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags |= 16417;
	tDamage.nColdDamage = nValue << 8;
	tDamage.nColdLength = nLength;
	tDamage.dwHitClass = 61;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsItemKnockback(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	MONSTATS2TXT *ptStats2;
	int nChance;

	if (hUnit == NULL || hTarget == NULL || ptDamage == NULL)
		return FALSE;
	if (ITEMEVENTSTAT(hUnit, nSkill) <= 0)
		return FALSE;
	nChance = 64;
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		ptStats2 = MonStats2GetRec(UnitGetClass(hTarget));
		if (ptStats2 != NULL)
		{
			if (ptStats2->abFlags[1] & gdwBitMasks[3])
				nChance = 32;
			else if (ptStats2->abFlags[1] & gdwBitMasks[2])
				nChance = 128;
		}
	}
	if ((int)(SeedStep(&hUnit->tSeed) % 128) >= nChance)
		return FALSE;
	ptDamage->wFlags |= 8;
	return TRUE;
}

BOOL __fastcall SkillsItemHowl(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nChance;

	if (hUnit == NULL || UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	if (MonsterUniqueTestFlags(hTarget, 12))
		return FALSE;
	nChance = ITEMEVENTSTAT(hUnit, nSkill);
	if (nChance <= 0 || SeedRoll(&hUnit->tSeed, 128) >= nChance)
		return FALSE;
	MonsterScare(ptGame, hUnit, hTarget, 130, 20, 20);
	return TRUE;
}

BOOL __fastcall SkillsItemStupidity(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nStat;
	int nUnitLevel;
	int nChance;
	int nRoll;

	if (hUnit == NULL || UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	nStat = ITEMEVENTSTAT(hUnit, nSkill);
	if (!nStat)
		return FALSE;
	nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nChance = (nUnitLevel + nStat * 4 - StatsUnitGetValue(hTarget, STATS_LEVEL, 0) + 6) * 5;
	if (eEvent == UNITEVENT_DOMISSILEDAMAGE && nChance > 0)
		nChance /= 3;
	nChance = D2Min(D2Max(nChance, 1), 99);
	nRoll = SeedRoll(&hUnit->tSeed, 100);
	if (nRoll >= nChance)
		return FALSE;
	SkillsDimVisionCurse(ptGame, hUnit, hTarget, D2Min(D2Max((nChance - nRoll) / 5 + 1, 1), 20));
	return TRUE;
}

BOOL __fastcall SkillsItemDamageToMana(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nPercent;
	int nMax;
	int nMana;
	int nFilled;

	if (UnitGetType(hUnit) != UNIT_PLAYER || ptDamage == NULL || ptDamage->nTotalDamage <= 0)
		return FALSE;
	nPercent = ITEMEVENTSTAT(hUnit, nSkill);
	if (nPercent <= 0)
		return FALSE;
	nMax = StatsUnitCalcMaxMana(hUnit);
	nMana = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	if (nMana >= nMax)
		return FALSE;
	nFilled = UnitCalcPercent(ptDamage->nTotalDamage, nPercent, 100) + nMana;
	nFilled = nFilled <= 0 ? 0 : nFilled;
	StatsUnitSetValue(hUnit, STATS_MANA, D2Min(nFilled, nMax), 0);
	UnitAddAnimOverlay(hUnit, OVERLAY_STEALMANA, 0);
	return TRUE;
}

BOOL __fastcall SkillsItemFreeze(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	int nFreeze;
	int nBonus;
	int nUnitLevel;
	int nTargetLevel;
	int nChance;
	int nRoll;
	int nLength;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	nFreeze = ITEMEVENTSTAT(hUnit, nSkill);
	if (nFreeze <= 0)
		return FALSE;
	nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nTargetLevel = StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
	nBonus = nFreeze - 1;
	if (nBonus < 0)
		nBonus = 0;
	if (eEvent == UNITEVENT_DOMISSILEDAMAGE)
		nUnitLevel -= 6;
	nChance = (nBonus * 4 - nTargetLevel + nUnitLevel + 10) * 5;
	if (eEvent == UNITEVENT_DOMISSILEDAMAGE)
		nChance /= 3;
	nChance = D2Min(D2Max(nChance, 0), 100);
	nRoll = SeedRoll(&hUnit->tSeed, 100);
	if (nRoll >= nChance)
		return FALSE;
	nLength = (nChance - nRoll) * 2 + 25;
	nLength = D2Min(D2Max(nLength, 25), 250);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nFreezeLength = nLength;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	return TRUE;
}

int __fastcall SkillsItemSumSteps(int nLevel, int *pnSteps)
{
	if (nLevel <= 1 || pnSteps == NULL)
		return 0;
	if (nLevel > 60)
		return (pnSteps[3] + pnSteps[2] + pnSteps[1]) * 15 + (nLevel - 60) * pnSteps[4] + pnSteps[0] * 14;
	if (nLevel > 45)
		return (pnSteps[2] + pnSteps[1]) * 15 + (nLevel - 45) * pnSteps[3] + pnSteps[0] * 14;
	if (nLevel > 30)
		return pnSteps[1] * 15 + (nLevel - 30) * pnSteps[2] + pnSteps[0] * 14;
	if (nLevel > 15)
		return (nLevel - 15) * pnSteps[1] + pnSteps[0] * 14;
	else
		return (nLevel - 1) * pnSteps[0];
}

BOOL __fastcall SkillsItemOpenWounds(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	int nChance;
	int nUnitLevel;
	int nDamage;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	nChance = ITEMEVENTSTAT(hUnit, nSkill);
	if (nChance <= 0 || SeedRoll(&hUnit->tSeed, 100) >= nChance)
		return FALSE;
	nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	nUnitLevel = D2Max(nUnitLevel, 1);
	int anSteps[5] = { 9, 18, 27, 36, 45 };
	nDamage = SkillsItemSumSteps(nUnitLevel, anSteps) + 40;
	if (UnitGetType(hTarget) == UNIT_PLAYER)
	{
		nDamage /= 4;
		if (eEvent == UNITEVENT_DOMISSILEDAMAGE)
			nDamage /= 2;
	}
	else if (UnitGetType(hTarget) == UNIT_MONSTER && MonsterUniqueTestFlags(hTarget, 12))
		nDamage /= 2;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = 0;
	tState.nLevel = 1;
	tState.nDuration = OPENWOUNDS_FRAMES;
	tState.dwStatId = STATS_HPREGEN;
	tState.nStatValue = -nDamage;
	tState.dwState = STATE_OPENWOUNDS;
	SkillsSetState(&tState);
	return TRUE;
}

BOOL __fastcall SkillsItemCrushingBlow(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nChance;
	int nDivisor;
	int nPlayers;
	int nPercent;
	int nLife;
	int nDamage;
	int nResist;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	nChance = ITEMEVENTSTAT(hUnit, nSkill);
	if (nChance <= 0 || SeedRoll(&hUnit->tSeed, 100) >= nChance)
		return FALSE;
	nDivisor = 4;
	if (UnitGetType(hTarget) == UNIT_PLAYER)
		nDivisor = 10;
	else if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		if (MonsterGetHirelingKind(hTarget))
			nDivisor = 10;
		else
		{
			if (MonsterRegionUnitIsBoss(0, hTarget) || MonsterUniqueTestFlags(hTarget, 2))
				nDivisor = 8;
			nPlayers = StatsUnitGetValue(hTarget, STATS_MONSTER_PLAYERCOUNT, 0);
			if (nPlayers < 1)
				nPlayers = 1;
			nPercent = MonsterCalcLifePercent(nPlayers);
			if (nPercent)
				nDivisor += UnitCalcPercent(nDivisor, nPercent, 100);
		}
	}
	if (eEvent == UNITEVENT_DOMISSILEDAMAGE)
		nDivisor *= 2;
	nLife = StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0);
	nDamage = nLife / nDivisor;
	nResist = StatsUnitGetValue(hTarget, STATS_DAMAGERESIST, 0);
	if (nResist >= 100)
		nResist = 100;
	if (nResist > 0)
		nDamage -= UnitCalcPercent(nDamage, nResist, 100);
	nLife -= nDamage;
	if (nLife <= 0)
		nLife = 0;
	StatsUnitSetValue(hTarget, STATS_HITPOINTS, nLife, 0);
	if (nLife <= 0 && ptDamage != NULL)
		ptDamage->wFlags |= 2;
	if (nDamage > 0)
		UnitAddAnimOverlay(hTarget, OVERLAY_BASH, 0);
	return TRUE;
}

BOOL __fastcall SkillsItemAddMana(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nAdd;
	int nMax;
	int nValue;

	if (hUnit == NULL || hTarget == NULL || UnitGetType(hUnit) != UNIT_PLAYER)
		return FALSE;
	nAdd = ITEMEVENTSTAT(hUnit, nSkill);
	if (!nAdd)
		return FALSE;
	nMax = StatsUnitCalcMaxMana(hUnit);
	nValue = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	if (nValue >= nMax)
		return FALSE;
	nValue += nAdd << 8;
	nValue = nValue <= 0 ? 0 : nValue;
	StatsUnitSetValue(hUnit, STATS_MANA, D2Min(nValue, nMax), 0);
	UnitAddAnimOverlay(hUnit, OVERLAY_STEALMANA, 0);
	return TRUE;
}

BOOL __fastcall SkillsItemAddLife(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nAdd;
	int nMax;
	int nValue;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	nAdd = ITEMEVENTSTAT(hUnit, nSkill);
	if (!nAdd)
		return FALSE;
	nMax = StatsUnitCalcMaxHp(hUnit);
	nValue = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	if (nValue >= nMax)
		return FALSE;
	nValue += nAdd << 8;
	nValue = nValue <= 0 ? 0 : nValue;
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, D2Min(nValue, nMax), 0);
	UnitAddAnimOverlay(hUnit, OVERLAY_STEALLIFE, 0);
	return TRUE;
}

BOOL __fastcall SkillsItemAddLifeDemon(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nAdd;
	int nMax;
	int nValue;

	if (hUnit == NULL || hTarget == NULL || !MonsterRegionUnitIsDemon(hTarget))
		return FALSE;
	nAdd = ITEMEVENTSTAT(hUnit, nSkill);
	if (!nAdd)
		return FALSE;
	nMax = StatsUnitCalcMaxHp(hUnit);
	nValue = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	if (nValue >= nMax)
		return FALSE;
	nValue += nAdd << 8;
	nValue = nValue <= 0 ? 0 : nValue;
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, D2Min(nValue, nMax), 0);
	UnitAddAnimOverlay(hUnit, OVERLAY_STEALLIFE, 0);
	return TRUE;
}

BOOL __fastcall SkillsItemSlow(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	void *hList;
	int nSlow;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	nSlow = ITEMEVENTSTAT(hUnit, nSkill);
	if (!nSlow)
		return FALSE;
	if (UnitGetType(hTarget) == UNIT_PLAYER)
		nSlow = D2Min(nSlow, 50);
	else if (UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	else if (MonsterUniqueTestFlags(hTarget, 12))
		nSlow = D2Min(nSlow, 50);
	else if (MonsterRegionUnitIsBoss(0, hTarget))
		nSlow = D2Min(nSlow, 50);
	else if (MonsterGetHirelingKind(hTarget))
		nSlow = D2Min(nSlow, 50);
	else if (MonsterUniqueTestFlags(hTarget, 2))
		nSlow = D2Min(nSlow, 75);
	else
		nSlow = D2Min(nSlow, 90);
	memset(&tState, 0, sizeof(tState));
	nSlow = -nSlow;
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = 0;
	tState.nLevel = 1;
	tState.nDuration = SLOW_FRAMES;
	tState.dwStatId = STATS_VELOCITYPERCENT;
	tState.nStatValue = nSlow;
	tState.dwState = STATE_SLOWED;
	hList = SkillsSetState(&tState);
	if (hList == NULL)
		return FALSE;
	StatsListSetValueA(hList, STATS_ATTACKRATE, nSlow, 0);
	StatsListSetValueA(hList, STATS_OTHER_ANIMRATE, nSlow, 0);
#line 2187
	UnitUpdateAnimRate(hTarget, D2_THIS_FILE, __LINE__);
	return TRUE;
}

BOOL __fastcall SkillsItemCastOnHit(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nChance;
	int nLayer;
	int nCast;
	int nCastLevel;

	if (hUnit == NULL)
		return FALSE;
	nChance = ITEMEVENTSTAT(hUnit, nSkill);
	if (nChance <= 0)
		return FALSE;
	nLayer = (WORD)nSkill;
	nCast = nLayer >> sgptDataTables->nStuffBits;
	nCastLevel = nLayer & sgptDataTables->nStuffMask;
	if (ptDamage != NULL && !(ptDamage->dwFlags0 & 32))
		return FALSE;
	if (SeedRoll(&hUnit->tSeed, 100) >= nChance)
		return FALSE;
	ptSkill = SkillsGetRec(nCast);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->abFlags[3] & gdwBitMasks[5])
	{
		if (hTarget != NULL)
			SkillsItemEffectOn(hTarget, nCast, nCastLevel, hTarget, FALSE);
	}
	else if (hTarget != NULL)
		SkillsItemEffectOn(hUnit, nCast, nCastLevel, hTarget, TRUE);
	else
		SkillsItemEffectAt(hUnit, nCast, nCastLevel, PathGetTargetX(hUnit->ptPath), PathGetTargetY(hUnit->ptPath), TRUE);
	return TRUE;
}

BOOL __fastcall SkillsItemCastWhenHit(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nChance;
	int nLayer;
	int nCast;
	int nCastLevel;

	if (hUnit == NULL)
		return FALSE;
	nChance = ITEMEVENTSTAT(hUnit, nSkill);
	if (nChance <= 0)
		return FALSE;
	nLayer = (WORD)nSkill;
	nCast = nLayer >> sgptDataTables->nStuffBits;
	nCastLevel = nLayer & sgptDataTables->nStuffMask;
	if (ptDamage == NULL)
		return FALSE;
	if (!(ptDamage->wFlags & 4))
		return FALSE;
	if (SeedRoll(&hUnit->tSeed, 100) >= nChance)
		return FALSE;
	if (SkillsGetRec(nCast) == NULL)
		return FALSE;
	if (hTarget == NULL)
		SkillsItemEffectAt(hUnit, nCast, nCastLevel, PathGetTargetX(hUnit->ptPath), PathGetTargetY(hUnit->ptPath), FALSE);
	else
		SkillsItemEffectOn(hUnit, nCast, nCastLevel, hTarget, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsItemCastOnEvent(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nChance;
	int nLayer;
	int nCast;
	int nCastLevel;

	if (hUnit == NULL)
		return FALSE;
	nChance = ITEMEVENTSTAT(hUnit, nSkill);
	if (nChance <= 0)
		return FALSE;
	nLayer = (WORD)nSkill;
	nCast = nLayer >> sgptDataTables->nStuffBits;
	nCastLevel = nLayer & sgptDataTables->nStuffMask;
	if (SeedRoll(&hUnit->tSeed, 100) >= nChance)
		return FALSE;
	if (SkillsGetRec(nCast) == NULL)
		return FALSE;
	if (hTarget == NULL)
		SkillsItemEffectAt(hUnit, nCast, nCastLevel, PathGetTargetX(hUnit->ptPath), PathGetTargetY(hUnit->ptPath), FALSE);
	else
		SkillsItemEffectOn(hUnit, nCast, nCastLevel, hTarget, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsItemRestInPeace(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	if (hUnit != NULL && hTarget != NULL)
	{
		StatsUnitSetActiveStateBit(hTarget, STATE_RESTINPEACE, TRUE);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsItemRise(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nMonster, int nOwnerId)
{
	MONMODECHANGE tChange;
	MONSTATS2TXT *ptStats2;
	GAMEROOM *hRoom;
	UNIT *hOwner;
	UNIT *hMonster;
	int nX;
	int nY;

	hOwner = NULL;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
		hOwner = SUnitFind(ptGame, UNIT_PLAYER, nOwnerId);
	if (hOwner == NULL)
		return FALSE;
	if (!SkillsUnitTestGuardF(hUnit, 0))
		return FALSE;
	if (nMonster < 0 || nMonster >= sgptDataTables->nMonsterStats)
		return FALSE;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	hRoom = UnitGetPathRoom(hUnit);
	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return FALSE;
	ptStats2 = MonStats2GetRec(nMonster);
	if (ptStats2 == NULL)
		return FALSE;
	CollisnClearPattern(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), PathGetCollisionPatternByUnit(hUnit), 32768);
	hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nMonster, 1, -1, 74);
	if (hMonster == NULL)
		return FALSE;
	hMonster->dwFlags0 |= 67239950;
	AiThinkSet(ptGame, hMonster, MonsterReadAi(hMonster), 0);
	MonsterRestartAi(ptGame, hMonster);
	AiSetOwner(ptGame, hMonster, UnitGetId(hOwner), UnitGetType(hOwner), 0, 0);
	AiSetUnitRef(hMonster, hOwner);
	EventRemoveByType(ptGame, hMonster, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hMonster, EVENT_RUN_AI, ptGame->nFrame + 25, 0, 0);
	SUnitSetAlignment(hMonster, 2, 0);
	hMonster->dwFlags0 |= 0x80000000;
	StatsUnitSetActiveStateBit(hMonster, STATE_REVIVE, TRUE);
	MonsterUniqueAddMod(ptGame, hMonster, 21, 0);
	EventAdd(ptGame, hMonster, EVENT_DIE, ptGame->nFrame + REVIVE_FRAMES, 0, 0);
	TargetsAddToList(ptGame, hMonster, 0, hOwner->nTargetListNo);
	PathResetCollisionPattern(hMonster);
	if (ptStats2->ResurrectMode == MONMODE_SEQUENCE)
	{
		MonsterModeInit(hMonster, MONMODE_SEQUENCE, &tChange);
		UnitSetSkillThirdCached(hMonster, SkillsFindByKey(hMonster, SKILL_SKELETONRAISE, -1));
		PathSetStopDistance(hMonster->ptPath, 1);
		tChange.hTarget = NULL;
		tChange.nX = nX;
		tChange.nY = nY;
		MonsterModeSet(ptGame, &tChange, 0);
	}
	StatsUnitSetActiveStateBit(hMonster, STATE_CORPSE_NOSELECT, TRUE);
	StatsUnitSetActiveStateBit(hUnit, STATE_CORPSEEXP, TRUE);
	return TRUE;
}

BOOL __fastcall SkillsItemReanimate(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	DWORD dwOwnerId;
	int nChance;
	int nLayer;

	if (hUnit == NULL || UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	if (MonsterUniqueTestFlags(hTarget, 12))
		return FALSE;
	nChance = ITEMEVENTSTAT(hUnit, nSkill);
	if (nChance <= 0 || SeedRoll(&hUnit->tSeed, 100) >= nChance)
		return FALSE;
	while (hUnit != NULL)
	{
		if (UnitGetType(hUnit) == UNIT_PLAYER)
		{
			nLayer = (WORD)nSkill;
			dwOwnerId = UnitGetId(hUnit);
			SUnitEventAdd(ptGame, hTarget, SUNITEVENT_DEATH, nLayer, dwOwnerId, SkillsItemRise, 0, dwOwnerId);
			return TRUE;
		}
		hUnit = AiGetOwner(hUnit);
	}
	return FALSE;
}
