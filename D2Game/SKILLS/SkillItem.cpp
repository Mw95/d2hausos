#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillItem.cpp"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GUILDS/Guilds.h"
#include "../ITEMS/ItemMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrTrade.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkillItem.h"
#include "SkillItemEffect.h"
#include "SkillNec.h"
#include "Skills.h"
static void __fastcall SkillsItemAddSkillLevels(UNIT *hUnit, int nLevels, DWORD dwFlags, BYTE bEType, BYTE bClass);

#define NUM_SPELLFUNCOFFSETS	23
#define SKILL_ITEM_START		217
#define NUM_ITEM_SKILLS			4
#define UNIT_OBJECT				2
#define UNIT_ITEM				4
#define ITEMTYPE_TOME			18
#define ITEMTYPE_SCROLL			22
#define ITEMTYPE_ORB			68
#define ITEMFLAG_INUSE			4
#define STAT_VITALITY			3
#define STAT_ENERGY				1
#define STAT_HITPOINTS			6
#define STAT_MANA				8
#define STAT_STAMINA			10
#define STAT_LEVEL				12
#define STAT_MANARECOVERY		26
#define STAT_QUANTITY			70
#define STAT_VALUE				71
#define STAT_HPREGEN			74
#define STAT_ATTACKERTAKESDAMAGE	78
#define STAT_DAMAGETOMANA		114
#define STAT_ATTACKERTAKESLIGHTDAMAGE	128
#define STAT_OPENWOUNDS			135
#define STAT_CRUSHINGBLOW		136
#define STAT_KICKDAMAGE			137
#define STAT_MANAAFTERKILL		138
#define STAT_HEALAFTERDEMONKILL	139
#define STAT_SLOW				150
#define STAT_REANIMATE			155
#define STATLIST_ITEMCAST		320
#define PET_SKELETON			4

void __fastcall SCmdSendSkill(UNIT *hUnit, WORD wSkill, BYTE bSkillLevel, BYTE bRemove);
void __fastcall SCmdSendTradeEvent(CLIENT *ptClient, BYTE bValue);
void __fastcall ObjectEvalSetLinkValue(UNIT *hObject, int nValue);
void __fastcall A5Q5PortalOpened(GAME *ptGame, UNIT *hPortal);

struct ITEMSPELL
{
 	DWORD			dwUseInit;
 	PFNITEMSPELL	pfnSpellInit;
 	PFNITEMSPELL	pfnSpell;
 	DWORD			dwParam;
};
typedef struct ITEMSPELL ITEMSPELL;

struct PASSIVEMOD
{
 	int				nStat;
 	int				nOwner;
 	int				nEvent;
 	PFNPASSIVEMOD	pFunc;
 	int				nParam;
 	DWORD			fFlag;
};
typedef struct PASSIVEMOD PASSIVEMOD;

struct ITEMSKILL
{
 	int				nSkillId;
 	PFNITEMSKILL	pfnSkill;
};
typedef struct ITEMSKILL ITEMSKILL;

static BOOL __fastcall SkillsItemNoSpell(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam);

static ITEMSPELL sgtItemSpellTbl[] =
{
	{ 1, SkillsItemOnItemStart, SkillsItemOnItem, 0 },
	{ 0, NULL, SkillsItemAddStat, 0 },
	{ 0, NULL, SkillsItemNoSpell, 0 },
	{ 0, NULL, SkillsItemPortal, 0 },
	{ 0, NULL, SkillsItemStamina, 0 },
	{ 0, NULL, SkillsItemStamina, 0 },
	{ 0, NULL, SkillsItemCureSingleState, 0 },
	{ 0, NULL, SkillsItemCureSingleState, 0 },
	{ 0, NULL, SkillsItemRestoreLifeMana, 0 },
	{ 0, NULL, SkillsItemRestoreFull, 0 },
	{ 0, NULL, SkillsItemCureStates, 0 },
	{ 0, NULL, SkillsItemCureStates, 0 },
	{ 0, NULL, SkillsItemInteract, 0 },
	{ 0, NULL, SkillsItemHealPotion, 0 },
	{ 0, NULL, SkillsItemHealPotion, 0 },
	{ 0, NULL, SkillsItemHealPotion, 0 },
	{ 0, NULL, SkillsItemHealPotion, 0 },
	{ 0, NULL, SkillsItemHealPotion, 0 },
	{ 0, NULL, SkillsItemManaPotion, 0 },
	{ 0, NULL, SkillsItemManaPotion, 0 },
	{ 0, NULL, SkillsItemManaPotion, 0 },
	{ 0, NULL, SkillsItemManaPotion, 0 },
	{ 0, NULL, SkillsItemManaPotion, 0 },
};
static DWORD sgnItemSpellTblSize = sizeof(sgtItemSpellTbl) / sizeof(sgtItemSpellTbl[0]);

static PASSIVEMOD sgtApplyPassiveModTbl[] =
{
	{ STAT_ATTACKERTAKESDAMAGE, 2, 3, SkillsItemAttackerTakesDamage, 7, 1 },
	{ 81, 1, 3, SkillsItemKnockback, 7, 0 },
	{ 107, 2, 4, SkillsItemAddSingleSkill, 7, 0 },
	{ 108, 2, 4, SkillsItemAddSingleSkill, 7, 0 },
	{ 109, 2, 4, SkillsItemAddSingleSkill, 7, 0 },
	{ 181, 2, 4, SkillsItemAddSingleSkill, 7, 0 },
	{ 182, 2, 4, SkillsItemAddSingleSkill, 7, 0 },
	{ 183, 2, 4, SkillsItemAddSingleSkill, 7, 0 },
	{ 184, 2, 4, SkillsItemAddSingleSkill, 7, 0 },
	{ 185, 2, 4, SkillsItemAddSingleSkill, 7, 0 },
	{ 186, 2, 4, SkillsItemAddSingleSkill, 7, 0 },
	{ 187, 2, 4, SkillsItemAddSingleSkill, 7, 0 },
	{ 188, 2, 4, SkillsItemAddTabSkills, 7, 0 },
	{ 189, 2, 4, SkillsItemAddTabSkills, 7, 0 },
	{ 190, 2, 4, SkillsItemAddTabSkills, 7, 0 },
	{ 191, 2, 4, SkillsItemAddTabSkills, 7, 0 },
	{ 192, 2, 4, SkillsItemAddTabSkills, 7, 0 },
	{ 193, 2, 4, SkillsItemAddTabSkills, 7, 0 },
	{ 83, 2, 4, SkillsItemAddClassSkills, 0, 0 },
	{ 84, 2, 4, SkillsItemAddClassSkills, 3, 0 },
	{ 85, 2, 4, SkillsItemAddClassSkills, 2, 0 },
	{ 86, 2, 4, SkillsItemAddClassSkills, 1, 0 },
	{ 87, 2, 4, SkillsItemAddClassSkills, 4, 0 },
	{ 179, 2, 4, SkillsItemAddClassSkills, 5, 0 },
	{ 180, 2, 4, SkillsItemAddClassSkills, 6, 0 },
	{ 195, 1, 1, SkillsItemCastOnEvent, 7, 0 },
	{ 196, 1, 1, SkillsItemCastOnEvent, 7, 0 },
	{ 197, 1, 1, SkillsItemCastOnEvent, 7, 0 },
	{ 198, 1, 3, SkillsItemCastOnEvent, 7, 0 },
	{ 199, 1, 3, SkillsItemCastOnEvent, 7, 0 },
	{ 200, 1, 3, SkillsItemCastOnEvent, 7, 0 },
	{ 201, 2, 3, SkillsItemCastOnHit, 7, 0 },
	{ 202, 2, 3, SkillsItemCastOnHit, 7, 0 },
	{ 203, 2, 3, SkillsItemCastOnHit, 7, 0 },
	{ 112, 1, 3, SkillsItemHowl, 7, 0 },
	{ 113, 1, 3, SkillsItemStupidity, 7, 0 },
	{ STAT_DAMAGETOMANA, 2, 3, SkillsItemDamageToMana, 7, 0 },
	{ 126, 2, 4, SkillsItemAddFireSkills, 7, 0 },
	{ STAT_ATTACKERTAKESLIGHTDAMAGE, 2, 3, SkillsItemAttackerTakesLightDmg, 7, 1 },
	{ 134, 1, 3, SkillsItemFreeze, 7, 0 },
	{ STAT_OPENWOUNDS, 1, 1, SkillsItemOpenWounds, 7, 0 },
	{ STAT_CRUSHINGBLOW, 1, 3, SkillsItemCrushingBlow, 7, 0 },
	{ STAT_KICKDAMAGE, 1, 2, SkillsItemKickDamage, 7, 1 },
	{ STAT_MANAAFTERKILL, 1, 5, SkillsItemManaAfterKill, 7, 0 },
	{ STAT_HEALAFTERDEMONKILL, 1, 5, SkillsItemHealAfterDemonKill, 7, 0 },
	{ STAT_SLOW, 1, 3, SkillsItemSlow, 7, 0 },
	{ 151, 1, 4, SkillsItemFlagOne, 7, 0 },
	{ 152, 1, 4, SkillsItemFlagOne, 7, 0 },
	{ STAT_REANIMATE, 1, 5, SkillsItemReanimate, 7, 0 },
};

static PASSIVEMOD sgtRemovePassiveModTbl[] =
{
	{ 83, 2, 4, SkillsItemRemoveClassSkills, 0, 0 },
	{ 84, 2, 4, SkillsItemRemoveClassSkills, 3, 0 },
	{ 85, 2, 4, SkillsItemRemoveClassSkills, 2, 0 },
	{ 86, 2, 4, SkillsItemRemoveClassSkills, 1, 0 },
	{ 87, 2, 4, SkillsItemRemoveClassSkills, 4, 0 },
	{ 179, 2, 4, SkillsItemRemoveClassSkills, 5, 0 },
	{ 180, 2, 4, SkillsItemRemoveClassSkills, 6, 0 },
	{ 188, 2, 4, SkillsItemRemoveTabSkills, 7, 0 },
	{ 189, 2, 4, SkillsItemRemoveTabSkills, 7, 0 },
	{ 190, 2, 4, SkillsItemRemoveTabSkills, 7, 0 },
	{ 191, 2, 4, SkillsItemRemoveTabSkills, 7, 0 },
	{ 192, 2, 4, SkillsItemRemoveTabSkills, 7, 0 },
	{ 193, 2, 4, SkillsItemRemoveTabSkills, 7, 0 },
	{ 126, 2, 4, SkillsItemRemoveFireSkills, 7, 0 },
	{ 107, 2, 4, SkillsItemRemoveSingleSkill, 7, 0 },
	{ 108, 2, 4, SkillsItemRemoveSingleSkill, 7, 0 },
	{ 109, 2, 4, SkillsItemRemoveSingleSkill, 7, 0 },
	{ 181, 2, 4, SkillsItemRemoveSingleSkill, 7, 0 },
	{ 182, 2, 4, SkillsItemRemoveSingleSkill, 7, 0 },
	{ 183, 2, 4, SkillsItemRemoveSingleSkill, 7, 0 },
	{ 184, 2, 4, SkillsItemRemoveSingleSkill, 7, 0 },
	{ 185, 2, 4, SkillsItemRemoveSingleSkill, 7, 0 },
	{ 186, 2, 4, SkillsItemRemoveSingleSkill, 7, 0 },
	{ 187, 2, 4, SkillsItemRemoveSingleSkill, 7, 0 },
};
static DWORD sgnRemovePassiveModTblSize =
	sizeof(sgtRemovePassiveModTbl) / sizeof(sgtRemovePassiveModTbl[0]);

static ITEMSKILL sgtItemSkillTbl[] =
{
	{ 217, SkillsItemUseBook },
	{ 218, SkillsItemUseBook },
	{ 219, SkillsItemUseBook },
	{ 220, SkillsItemUseBook },
};
static DWORD sgnItemSkillTblSize = sizeof(sgtItemSkillTbl) / sizeof(sgtItemSkillTbl[0]);

static const int sganSetBonusStates[] = { 161, 162, 163, 164, 165, 166 };

static __inline int SkillsItemGetStat(UNIT *hUnit, UNIT *hItem, int nStat)
{
	STATLIST *hList;
	int nTotal;
	int i;

	if (hUnit == hItem)
	{
		nTotal = 0;
		for (i = 0; i < (int)(sizeof(sganSetBonusStates) / sizeof(sganSetBonusStates[0])); i++)
		{
			hList = (STATLIST *)StatsFindListByState(hUnit, sganSetBonusStates[i]);
			if (hList)
				nTotal += (int)StatsListGetValueA(hList, nStat);
		}
		return nTotal;
	}
	return (int)StatsGetTotalValue(hItem, nStat);
}

BOOL __fastcall SkillsItemOnItemStart(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	int nSpellIcon;

	ITEMSDataSetFlags(hItem, ITEMFLAG_INUSE, TRUE);
	nSpellIcon = (int)ITEMSGetSpellIcon(hItem);
	if (nSpellIcon >= 0)
	{
#line 125
		D2ASSERT(nSpellIcon < 255);
		SCmdSendSpellIcon(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, nSpellIcon, 0, 1, (WORD)nSkill);
	}
	return TRUE;
}

BOOL __fastcall SkillsItemRestoreLifeMana(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	int nMax;
	int nDelta;

	nMax = StatsUnitCalcMaxHp(hUnit);
	nDelta = nMax * 35 / 100;
#line 272
	D2ASSERT(nDelta);
	if (hUnit->eType == UNIT_PLAYER)
		nDelta = SkillsBloodGolemHeal(ptGame, hUnit, nDelta);
	if (StatsUnitGetValue(hUnit, STAT_HITPOINTS) + nDelta > nMax)
		nDelta = nMax - StatsUnitGetValue(hUnit, STAT_HITPOINTS);
	StatsUnitAddValue(hUnit, STAT_HITPOINTS, nDelta);
	nMax = StatsUnitCalcMaxMana(hUnit);
	nDelta = nMax * 35 / 100;
	if (StatsUnitGetValue(hUnit, STAT_MANA) + nDelta > nMax)
		nDelta = nMax - StatsUnitGetValue(hUnit, STAT_MANA);
	StatsUnitAddValue(hUnit, STAT_MANA, nDelta);
	return TRUE;
}

BOOL __fastcall SkillsItemRestoreFull(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	int nMax;
	int nMana;

	nMax = StatsUnitCalcMaxHp(hUnit) - StatsUnitGetValue(hUnit, STAT_HITPOINTS);
	if (hUnit->eType == UNIT_PLAYER)
		SkillsBloodGolemHeal(ptGame, hUnit, 0);
	StatsUnitAddValue(hUnit, STAT_HITPOINTS, nMax);
	nMana = StatsUnitGetValue(hUnit, STAT_MANA);
	StatsUnitAddValue(hUnit, STAT_MANA, StatsUnitCalcMaxMana(hUnit) - nMana);
	return TRUE;
}

BOOL __fastcall SkillsItemOnItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	INVENTORY *hInventory;
	INVLISTNODE *hNode;

	hInventory = hUnit->ptInventory;
#line 138
	D2ASSERT(hInventory);
	for (hNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = (INVLISTNODE *)INVENTORYNodeGetNext(hNode))
	{
		if ((UNIT *)INVENTORYNodeGetKeyA(hNode) == hTarget)
		{
			if (PlrTradeIsTrading(ptGame, hUnit))
				return FALSE;
#line 411
			if (ITEMSDataTestFlagsDebug(hTarget, 16, __LINE__, D2_THIS_FILE))
				return FALSE;
			ITEMSModeMarkHandItem(ptGame, hUnit, hTarget);
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall SkillsItemInteract(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	UNIT *hOther;

	if (PlayerIsBusy(hUnit))
	{
		hOther = SUnitGetInteractUnit(ptGame, hUnit);
		if (!hOther || hOther->eType != UNIT_OBJECT || hOther->dwClassId != OBJECT_BANK)
			return FALSE;
		SUnitResetInteract(hUnit);
		ITEMSModeResetBookSkills(ptGame, hUnit);
#line 435
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 17);
	}
	SUnitSetInteract(hUnit, UNIT_ITEM, hItem->dwId);
#line 449
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 21);
	ITEMSModeResetBookSkills(ptGame, hUnit);
	return FALSE;
}

BOOL __fastcall SkillsItemAddStat(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	int nStat;

	nStat = (int)ITEMSDataGetUniqueOrSetRow(hItem);
	StatsUnitAddValue(hUnit, nStat, StatsUnitGetValue(hItem, STAT_VALUE));
	return TRUE;
}

static BOOL __fastcall SkillsItemNoSpell(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	return TRUE;
}

BOOL __fastcall SkillsItemPortal(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	GAMEROOM *hRoom;
	DWORD dwTown;
	UNIT *hPortal;
	UNIT *hOther;
	DWORD dwMade;
	BYTE bAct;
	DWORD dwLevel;

	hUnit->dwFlags0 |= 64;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	dwLevel = DungeonRoomGetLevelId(hRoom);
	bAct = (BYTE)DrlgGetActNum(dwLevel);
	dwTown = DungeonActGetTownLevelId(bAct);
	if (DungeonRoomIsTown((DUNGEONROOM *)hRoom))
	{
		SUnitSetEvent(hUnit, 23, hUnit);
		return FALSE;
	}
	PlayerRemovePortal(ptGame, hUnit);
	hPortal = NULL;
	dwMade = SkillsOpenPortal(ptGame, hUnit, (GAMEROOM *)hRoom, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), (int)dwTown, &hPortal, OBJECT_PORTAL, 0);
	SUnitSetEvent(hUnit, 7, NULL);
	if (dwMade)
	{
		PlayerSetPortalId(hUnit, hPortal->dwId);
		if (hPortal)
		{
			ObjectEvalSetLinkValue(hPortal, (int)hUnit->dwId);
			hOther = SUnitGetPortalTarget(ptGame, hPortal);
			if (hOther)
			{
				ObjectEvalSetLinkValue(hOther, (int)hUnit->dwId);
				A5Q5PortalOpened(ptGame, hOther);
			}
			A5Q5PortalOpened(ptGame, hPortal);
		}
	}
	if (hItem)
#line 570
		SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)hItem->eType, hItem->dwId);
	return (BOOL)dwMade;
}

BOOL __fastcall SkillsItemStamina(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	int nStamina;

	nStamina = StatsUnitGetValue(hUnit, STAT_STAMINA);
	StatsUnitAddValue(hUnit, STAT_STAMINA, StatsUnitCalcMaxStamina(hUnit) - nStamina);
	return TRUE;
}

BOOL __fastcall SkillsItemCureSingleState(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	STATLIST *hList;

	hList = (STATLIST *)StatsFindListByState(hUnit, 2);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	if (StatsGetState(hUnit, 2))
		StatsUnitSetActiveStateBit(hUnit, 2, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsItemCureStates(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	STATLIST *hList;

	hList = (STATLIST *)StatsFindListByState(hUnit, 1);
	if (hList)
		StatsUnitUnlinkList(hUnit, hList);
	if (StatsGetState(hUnit, 1))
		StatsUnitSetActiveStateBit(hUnit, 1, FALSE);
	hList = (STATLIST *)StatsFindListByState(hUnit, 11);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	if (StatsGetState(hUnit, 11))
		StatsUnitSetActiveStateBit(hUnit, 11, FALSE);
	return TRUE;
}

static __inline BOOL SkillsItemRollDouble(UNIT *hUnit, int nStat)
{
	int nValue;

	nValue = StatsUnitGetValue(hUnit, nStat);
	return nValue > 0 && SeedRand(&hUnit->tSeed, 100) < (SeedRand(&hUnit->tSeed, nValue) >> 1);
}

BOOL __fastcall SkillsItemHealPotion(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	ITEMSTXT *ptItemStats;
	DWORD dwPoints;
	STATLIST *hList;
	DWORD dwSum;
	int nDuration;
	int nEnd;
	int nFrames;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 658
	D2ASSERT(ptItemStats);
	dwPoints = 0;
	nDuration = 1;
	switch (ptItemStats->code)
	{
	case 540110952:
		dwPoints = 30;
		nDuration = 192;
		break;
	case 540176488:
		dwPoints = 50;
		nDuration = 160;
		break;
	case 540242024:
		dwPoints = 80;
		nDuration = 171;
		break;
	case 540307560:
		dwPoints = 120;
		nDuration = 192;
		break;
	case 540373096:
		dwPoints = 200;
		nDuration = 256;
		break;
	}
	dwPoints = ITEMSScaleValueByPlayerClass(hUnit, dwPoints);
	if (SkillsItemRollDouble(hUnit, STAT_VITALITY))
		dwPoints <<= 1;
	dwPoints <<= 8;
	hList = (STATLIST *)StatsFindListByState(hUnit, 100);
	if (!hList)
	{
		nEnd = ptGame->nFrame + nDuration;
		StatsUnitSetActiveStateBit(hUnit, 100, TRUE);
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hUnit->eType, hUnit->dwId);
		EventAdd(ptGame, hUnit, 12, nEnd);
		StatsListSetValueA(hList, STAT_HPREGEN, (int)dwPoints / nDuration);
		StatsSetListState(hList, 100);
		if (hUnit->eType != UNIT_PLAYER)
		{
			EventRemoveByType(ptGame, hUnit, 3);
			EventAdd(ptGame, hUnit, 3, ptGame->nFrame + 1);
		}
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList);
	}
	else
	{
		nFrames = (int)StatsGetListEndFrame(hList) - ptGame->nFrame;
		dwSum = StatsListGetValueA(hList, STAT_HPREGEN) * nFrames + dwPoints;
		nFrames += nDuration;
		nEnd = nFrames + ptGame->nFrame;
		StatsSetListEndFrame(hList, nEnd);
		EventAdd(ptGame, hUnit, 12, nEnd);
		StatsListSetValueB(hList, STAT_HPREGEN, dwSum / (DWORD)nFrames);
	}
	return TRUE;
}

BOOL __fastcall SkillsItemManaPotion(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill, DWORD dwParam)
{
	ITEMSTXT *ptItemStats;
	DWORD dwPoints;
	STATLIST *hList;
	DWORD dwSum;
	int nDuration;
	int nEnd;
	int nFrames;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 780
	D2ASSERT(ptItemStats);
	dwPoints = 0;
	nDuration = 1;
	switch (ptItemStats->code)
	{
	case 540110957:
		dwPoints = 20;
		nDuration = 128;
		break;
	case 540176493:
		dwPoints = 40;
		nDuration = 128;
		break;
	case 540242029:
		dwPoints = 60;
		nDuration = 128;
		break;
	case 540307565:
		dwPoints = 80;
		nDuration = 128;
		break;
	case 540373101:
		dwPoints = 100;
		nDuration = 128;
		break;
	}
	dwPoints = ITEMSScaleValueByPlayerClassAlt(hUnit, dwPoints);
	if (SkillsItemRollDouble(hUnit, STAT_ENERGY))
		dwPoints <<= 1;
	dwPoints <<= 8;
	hList = (STATLIST *)StatsFindListByState(hUnit, 106);
	if (!hList)
	{
		nEnd = ptGame->nFrame + nDuration;
		StatsUnitSetActiveStateBit(hUnit, 106, TRUE);
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hUnit->eType, hUnit->dwId);
		EventAdd(ptGame, hUnit, 12, nEnd);
		StatsListSetValueA(hList, STAT_MANARECOVERY, (int)dwPoints / nDuration);
		StatsSetListState(hList, 106);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList);
	}
	else
	{
		nFrames = (int)StatsGetListEndFrame(hList) - ptGame->nFrame;
		dwSum = StatsListGetValueA(hList, STAT_MANARECOVERY) * nFrames + dwPoints;
		nFrames += nDuration;
		nEnd = nFrames + ptGame->nFrame;
		StatsSetListEndFrame(hList, nEnd);
		EventAdd(ptGame, hUnit, 12, nEnd);
		StatsListSetValueB(hList, STAT_MANARECOVERY, dwSum / (DWORD)nFrames);
	}
	return TRUE;
}

static void __fastcall SkillsItemResetInUse(UNIT *hUnit)
{
	INVENTORY *hInventory;
	INVLISTNODE *hNode;
	UNIT *hOther;

#line 157
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 160
	D2ASSERT(hInventory);
	for (hNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = (INVLISTNODE *)INVENTORYNodeGetNext(hNode))
	{
		hOther = (UNIT *)INVENTORYNodeGetKeyA(hNode);
#line 165
		if (ITEMSDataTestFlagsDebug(hOther, ITEMFLAG_INUSE, __LINE__, D2_THIS_FILE))
		{
			ITEMSDataSetFlags(hOther, ITEMFLAG_INUSE, FALSE);
#line 167
			SCmdSendSpellIcon(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hOther, 255, 1, 0, 65535);
		}
	}
}

BOOL __fastcall SkillsItemUseSpell(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY)
{
	BOOKSTXT *ptBookMods;
	ITEMSTXT *ptItemStats;
	int nSpellOffset;
	int nSkill;
	BOOL bResult;

#line 873
	D2ASSERT(sgnItemSpellTblSize <= NUM_SPELLFUNCOFFSETS);
	if (ITEMSIsA(hItem, ITEMTYPE_TOME))
	{
		ptBookMods = (BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 881
		D2ASSERT(ptBookMods);
		nSpellOffset = ptBookMods->spelloffset;
		nSkill = ptBookMods->skillbookoffset;
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_SCROLL))
	{
		ptBookMods = (BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
		if (!ptBookMods)
		{
			ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 889
			D2ASSERT(ptItemStats);
			nSpellOffset = ptItemStats->spelloffset;
			nSkill = -1;
		}
		else
		{
			nSpellOffset = ptBookMods->spelloffset;
			nSkill = ptBookMods->skillscrolloffset;
		}
	}
	else
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 900
		D2ASSERT(ptItemStats);
		nSpellOffset = ptItemStats->spelloffset;
		nSkill = -1;
	}
	if (nSpellOffset != -1)
	{
		if (sgtItemSpellTbl[nSpellOffset].dwUseInit && !ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_INUSE, __LINE__, D2_THIS_FILE))
		{
#line 906
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtItemSpellTbl[nSpellOffset].pfnSpellInit),
				"sgtItemSpellTbl[nSpellOffset].pfnSpellInit");
			if (!sgtItemSpellTbl[nSpellOffset].pfnSpellInit(ptGame, hUnit, hItem, NULL, dwX, dwY, nSkill, sgtItemSpellTbl[nSpellOffset].dwParam))
			{
				SkillsItemResetInUse(hUnit);
#line 910
				SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)hItem->eType, hItem->dwId);
			}
			return FALSE;
		}
		ITEMSDataSetFlags(hItem, ITEMFLAG_INUSE, TRUE);
#line 913
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtItemSpellTbl[nSpellOffset].pfnSpell),
			"sgtItemSpellTbl[nSpellOffset].pfnSpell");
		bResult = sgtItemSpellTbl[nSpellOffset].pfnSpell(ptGame, hUnit, hItem, hTarget, dwX, dwY, nSkill, sgtItemSpellTbl[nSpellOffset].dwParam);
		if (!bResult)
		{
			SkillsItemResetInUse(hUnit);
#line 918
			SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)hItem->eType, hItem->dwId);
		}
		return bResult;
	}
	return FALSE;
}

WORD __fastcall SkillsItemAttackerTakesDamage(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	DAMAGE tDamage;
	int i;

	if (!(hUnit->dwFlags0 & 4))
		return 0;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = (int)(StatsGetTotalValue(hTarget, STAT_ATTACKERTAKESDAMAGE) << 8);
	tDamage.dwHitClass = 141;
	SUnitDmgApply(ptGame, hTarget, hUnit, TRUE, &tDamage);
	if (!(StatsUnitGetValue(hUnit, STAT_HITPOINTS) <= 0))
		return 0;
	tDamage.wFlags |= 3;
	SUnitDmgReact(ptGame, hTarget, hUnit, &tDamage);
	return 0;
}

WORD __fastcall SkillsItemAttackerTakesLightDmg(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	DAMAGE tDamage;
	int i;

	if (!(hUnit->dwFlags0 & 4))
		return 0;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = (int)(StatsGetTotalValue(hTarget, STAT_ATTACKERTAKESLIGHTDAMAGE) << 8);
	SUnitDmgApply(ptGame, hTarget, hUnit, TRUE, &tDamage);
	UnitAddAnimOverlay(hUnit, 1, 0);
	if (!(StatsUnitGetValue(hUnit, STAT_HITPOINTS) <= 0))
		return 0;
	tDamage.wFlags |= 3;
	SUnitDmgReact(ptGame, hTarget, hUnit, &tDamage);
	return 0;
}

WORD __fastcall SkillsItemKnockback(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	MONSTATSTXT *ptMonStats;
	int nChance;

	if (!hTarget)
		return 0;
	nChance = 64;
	if (hTarget->eType == UNIT_MONSTER)
	{
		ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hTarget->dwClassId);
		if (ptMonStats->eLarge)
			nChance = 32;
		else if (ptMonStats->eSmall)
			nChance = 128;
	}
	if ((int)(SeedNext(&hUnit->tSeed) & 127) >= nChance)
		return 0;
	if (ptDamage)
		ptDamage->wFlags |= 8;
	return 8;
}

static __inline int SkillsItemGetUnitClass(UNIT *hUnit)
{
	if (hUnit->eType == UNIT_PLAYER)
		return (int)hUnit->dwClassId;
	if (MonsterGetHirelingKind(hUnit))
	{
		switch (hUnit->dwClassId)
		{
		case 271:
			return 0;
		case 338:
			return 3;
		case 359:
			return 1;
		case 560:
		case 561:
			return 4;
		}
	}
	return 7;
}

static __inline void SkillsItemDropSkill(UNIT *hUnit, int nSkillId)
{
	SKILL *hSkill;

	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkillId, -1);
	if (hSkill && !SkillsCalcNodeLevel(hUnit, hSkill, 1))
		SkillsDecrementSkill(hUnit, nSkillId);
}

static void __fastcall SkillsItemAddSkillLevels(UNIT *hUnit, int nLevels, DWORD dwFlags, BYTE bEType, BYTE bClass)
{
	SKILLHEAD *hSkillInfo;
	SKILLSTXT *ptSkill;
	SKILL *hSkill;
	SKILL *hNext;
	int nSkillId;
	int nLevel;

	hSkillInfo = (SKILLHEAD *)hUnit->field_c8;
#line 181
	D2ASSERT(hSkillInfo);
	for (hSkill = (SKILL *)SkillsHeadGetFirst(hSkillInfo); hSkill; hSkill = hNext)
	{
		hNext = (SKILL *)SkillsNodeGetNext(hSkill);
		nSkillId = (int)SkillsGetNodeType(hSkill);
		nLevel = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1);
		ptSkill = (SKILLSTXT *)DataTblsGetSkill(nSkillId);
#line 189
		D2ASSERT(ptSkill);
		if (nLevel <= 0)
			continue;
		if (!SkillsTestIdFlag(nSkillId))
			continue;
		if ((dwFlags & 1) && ptSkill->EType != bEType)
			continue;
		if ((dwFlags & 2) && ptSkill->skillpage != bClass + 1)
			continue;
		if (SkillsGetNodeItemId(hSkill) != -1)
			continue;
		SkillsAdjustBonusByKey(hUnit, nSkillId, nLevels);
		SkillsItemDropSkill(hUnit, nSkillId);
	}
	if (hUnit->eType == UNIT_PLAYER)
#line 226
		SCmdSendCmd93(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit->dwId, (BYTE)nLevels, bEType, dwFlags & 2, bClass);
}

WORD __fastcall SkillsItemAddClassSkills(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	int nClass;
	int nLevels;

	nClass = sgtApplyPassiveModTbl[nRow].nParam;
	if (nClass == 7 || SkillsItemGetUnitClass(hUnit) == nClass)
	{
		nLevels = SkillsItemGetStat(hUnit, hTarget, sgtApplyPassiveModTbl[nRow].nStat);
		if (nLevels)
			SkillsItemAddSkillLevels(hUnit, nLevels, 0, 0, 0);
	}
	return 0;
}

WORD __fastcall SkillsItemAddTabSkills(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	int ePlayer;
	int nTab;
	int nLevels;

	if (hUnit->eType == UNIT_PLAYER || MonsterGetHirelingKind(hUnit))
	{
		ITEMSDecodeSkillTab(SkillsItemGetStat(hUnit, hTarget, sgtApplyPassiveModTbl[nRow].nStat), &ePlayer, &nTab, &nLevels);
		if (nLevels && (hUnit->eType != UNIT_PLAYER || hUnit->dwClassId == (DWORD)ePlayer))
			SkillsItemAddSkillLevels(hUnit, nLevels, 2, 0, (BYTE)nTab);
	}
	return 0;
}

WORD __fastcall SkillsItemAddFireSkills(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	int nLevels;

	if (hUnit->eType == UNIT_PLAYER || MonsterGetHirelingKind(hUnit))
	{
		nLevels = SkillsItemGetStat(hUnit, hTarget, sgtApplyPassiveModTbl[nRow].nStat);
		if (nLevels)
			SkillsItemAddSkillLevels(hUnit, nLevels, 1, 1, 0);
	}
	return 0;
}

static __inline BOOL SkillsItemIsForClass(UNIT *hUnit, int nSkill)
{
	SKILL *hSkill;
	SKILLSTXT *ptSkill;

	if (MonsterGetHirelingKind(hUnit))
	{
		hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, -1);
		if (!hSkill)
			return FALSE;
		if (!SkillsCalcNodeLevel(hUnit, hSkill, 0))
			return FALSE;
	}
	else
	{
		if (hUnit->eType != UNIT_PLAYER)
			return FALSE;
		ptSkill = (SKILLSTXT *)DataTblsGetSkill(nSkill);
		if (!ptSkill || hUnit->dwClassId != ptSkill->bCharClass)
			return FALSE;
	}
	return TRUE;
}

WORD __fastcall SkillsItemAddSingleSkill(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	DWORD dwSkillId;
	SKILL *hSkill;
	DWORD dwOld;
	int nLevels;
	int nStat;
	DWORD nValue;

	nStat = sgtApplyPassiveModTbl[nRow].nStat;
	nValue = SkillsItemGetStat(hUnit, hTarget, nStat);
	if (!nValue)
		return 0;
	LoggingUnpackDword(nValue, &dwSkillId, &nLevels);
	if (SkillsItemIsForClass(hUnit, dwSkillId))
	{
		hSkill = (SKILL *)SkillsFindByKey(hUnit, dwSkillId, -1);
		dwOld = 0;
		if (hSkill)
			dwOld = SkillsCalcNodeLevel(hUnit, hSkill, 0);
		SkillsAdjustBonusByKey(hUnit, dwSkillId, nLevels);
		hSkill = (SKILL *)SkillsFindByKey(hUnit, dwSkillId, -1);
		if (hSkill && !SkillsCalcNodeLevel(hUnit, hSkill, 1))
			SkillsDecrementSkill(hUnit, dwSkillId);
		if (hUnit->eType == UNIT_PLAYER)
			SCmdSendSkill(hUnit, (WORD)dwSkillId, (BYTE)dwOld, 1);
	}
	return 0;
}

WORD __fastcall SkillsItemHowl(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	struct MONSTERUNIQUE *ptUnique;
	int nChance;

	if (hTarget->eType != UNIT_MONSTER)
		return 0;
	if (!hUnit)
		return 0;
	nChance = (int)StatsGetTotalValue(hUnit, 112);
	if ((int)(SeedNext(&hUnit->tSeed) & 127) >= nChance)
		return 0;
	if (hTarget)
	{
		ptUnique = ((MONSTERDATA *)hTarget->uTypeData)->ptUnique;
		if (!MonsterUniqueIsChampion(ptUnique) && !MonsterUniqueIsCounted(ptUnique))
			MonsterScare(ptGame, hUnit, hTarget, 130, 20, 20);
	}
	return 0;
}

WORD __fastcall SkillsItemStupidity(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	int nUnitLevel;
	int nTargetLevel;
	int nStat;
	int nChance;
	int nRoll;
	int nLevel;

	if (!hTarget || !hUnit)
		return 0;
	nUnitLevel = StatsUnitGetValue(hUnit, STAT_LEVEL);
	nTargetLevel = StatsUnitGetValue(hTarget, STAT_LEVEL);
	nStat = (int)StatsGetTotalValue(hUnit, 113) - 1;
	if (nStat < 0)
		nStat = 0;
	nChance = (nStat * 4 - nTargetLevel + nUnitLevel + 10) * 5;
	if (!fArg5)
		nChance /= 3;
	nChance = D2Min(D2Max(nChance, 0), 100);
	nRoll = SeedRand(&hUnit->tSeed, 100);
	if (nRoll < nChance)
	{
		nLevel = D2Min(D2Max((nChance - nRoll) / 5 + 1, 1), 20);
		SkillsDimVisionCurse(ptGame, hUnit, hTarget, nLevel);
	}
	return 0;
}

WORD __fastcall SkillsItemSlow(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	SKILLSTATE tState;
	STATLIST *hStats;
	struct MONSTERUNIQUE *ptUnique;
	int nSlow;
	int i;

	nSlow = (int)StatsGetTotalValue(hUnit, STAT_SLOW);
	if (hTarget->eType == UNIT_PLAYER)
	{
		if (nSlow >= 50)
			nSlow = 50;
	}
	else if (hTarget->eType == UNIT_MONSTER)
	{
		ptUnique = ((MONSTERDATA *)hTarget->uTypeData)->ptUnique;
		if (ptUnique && (MonsterUniqueIsChampion(ptUnique) || MonsterUniqueIsCounted(ptUnique)))
		{
			if (nSlow >= 50)
				nSlow = 50;
		}
		else if (nSlow >= 90)
			nSlow = 90;
	}
	else
		return 0;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = 0;
	tState.nLevel = 1;
	tState.nDuration = 750;
	tState.dwStatId = 67;
	tState.nStatValue = -nSlow;
	tState.dwState = 24;
	hStats = (STATLIST *)SkillsSetState(&tState);
	if (hStats)
	{
		StatsListSetValueA(hStats, 68, -nSlow);
		StatsListSetValueA(hStats, 69, -nSlow);
	}
	return 0;
}

WORD __fastcall SkillsItemFlagOne(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	return 1;
}

WORD __fastcall SkillsItemReanimate(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	struct MONSTERUNIQUE *ptUnique;
	int nChance;
	int nLevel;

	ptUnique = ((MONSTERDATA *)hTarget->uTypeData)->ptUnique;
	if (MonsterUniqueIsChampion(ptUnique) || MonsterUniqueIsCounted(ptUnique))
		return 0;
	nChance = (int)StatsGetTotalValue(hUnit, STAT_REANIMATE);
	if ((int)SeedRand(&hUnit->tSeed, 100) >= nChance)
		return 0;
	nLevel = StatsUnitGetValue(hUnit, STAT_LEVEL);
	if (!PlayerPetsGetMax(hUnit, PET_SKELETON))
		PlayerPetsSetMax(ptGame, hUnit, PET_SKELETON, 1);
	SkillsNecUse(ptGame, hUnit, SKILL_RAISESKELETON, nLevel);
	return 0;
}

WORD __fastcall SkillsItemDamageToMana(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	int nPercent;
	int nMax;
	int nMana;

	if (!hTarget || hTarget->eType != UNIT_PLAYER)
		return 0;
	nPercent = (int)StatsGetTotalValue(hTarget, STAT_DAMAGETOMANA);
	if (!nPercent)
		return 0;
	nMax = StatsUnitCalcMaxMana(hTarget);
	nMana = ptDamage->nTotalDamage * nPercent / 100;
	if (StatsUnitGetValue(hTarget, STAT_MANA) + nMana > nMax)
		nMana = nMax - StatsUnitGetValue(hTarget, STAT_MANA);
	StatsUnitAddValue(hTarget, STAT_MANA, nMana);
	return 0;
}

WORD __fastcall SkillsItemFreeze(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	DAMAGE tDamage;
	int nUnitLevel;
	int nTargetLevel;
	int nFreeze;
	int nChance;
	int nRoll;
	int nValue;
	int nLength;
	int i;

	if (!hUnit || !hTarget)
		return 0;
	nUnitLevel = (int)StatsUnitGetValue(hUnit, 12);
	nTargetLevel = (int)StatsUnitGetValue(hTarget, 12);
	nFreeze = (int)StatsGetTotalValue(hUnit, 134) - 1;
	if (nFreeze < 0)
		nFreeze = 0;
	if (!fArg5)
		nUnitLevel -= 6;
	nValue = 5 * (nFreeze * 4 - nTargetLevel + nUnitLevel + 10);
	if (!fArg5)
		nValue /= 3;
	nChance = D2Min(D2Max(nValue, 0), 100);
	nRoll = (int)SeedRand(&hUnit->tSeed, 100);
	if (nRoll < nChance)
	{
		nValue = (nChance - nRoll) * 2 + 25;
		nLength = D2Min(D2Max(nValue, 25), 250);
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.nFreezeLength = nLength;
		SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	}
	return 0;
}

WORD __fastcall SkillsItemOpenWounds(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	struct MONSTERUNIQUE *ptUnique;
	SKILLSTATE tState;
	int nChance;
	int nLevel;
	int nDamage;
	int i;

	if (!hTarget)
		return 0;
	if (!hUnit)
		return 0;
	nChance = (int)StatsGetTotalValue(hUnit, STAT_OPENWOUNDS);
	if (!nChance)
		return 0;
	if ((int)SeedRand(&hUnit->tSeed, 100) >= nChance)
		return 0;
	nLevel = StatsUnitGetValue(hUnit, STAT_LEVEL);
	nLevel = nLevel > 1 ? nLevel : 1;
	nDamage = nLevel * 9 + 40;
	if (hTarget->eType == UNIT_PLAYER)
		nDamage /= 2;
	else if (hTarget->eType == UNIT_MONSTER)
	{
		ptUnique = ((MONSTERDATA *)hTarget->uTypeData)->ptUnique;
		if (MonsterUniqueIsChampion(ptUnique) || MonsterUniqueIsCounted(ptUnique))
			nDamage /= 2;
	}
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = 0;
	tState.nLevel = 1;
	tState.nDuration = 100;
	tState.dwStatId = 74;
	tState.nStatValue = -nDamage;
	tState.dwState = 62;
	SkillsSetState(&tState);
	return 0;
}

WORD __fastcall SkillsItemCrushingBlow(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	struct MONSTERUNIQUE *ptUnique;
	int nChance;
	int nDivisor;
	int nLife;
	int nDamage;
	int nResist;
	WORD wResult;

	wResult = 0;
	if (!hUnit)
		return 0;
	if (!hTarget)
		return 0;
	nDivisor = 4;
	nChance = (int)StatsGetTotalValue(hUnit, STAT_CRUSHINGBLOW);
	if (nChance <= 0)
		return 0;
	if ((int)SeedRand(&hUnit->tSeed, 100) >= nChance)
		return 0;
	nLife = StatsUnitGetValue(hTarget, STAT_HITPOINTS);
	if (hTarget->eType == UNIT_PLAYER)
		nDivisor = 10;
	if (hTarget->eType == UNIT_MONSTER)
	{
		if (MonsterGetHirelingKind(hTarget))
			nDivisor = 10;
		else
		{
			ptUnique = ((MONSTERDATA *)hTarget->uTypeData)->ptUnique;
			if (ptUnique && (MonsterUniqueIsChampion(ptUnique) || MonsterUniqueIsCounted(ptUnique)))
				nDivisor = 10;
		}
	}
	if (!fArg5)
		nDivisor *= 2;
	nDamage = nLife / nDivisor;
	nResist = StatsUnitGetValue(hTarget, 36);
	if (nResist > 100)
		nResist = 100;
	if (nResist > 0)
		nDamage += -nResist * nDamage / 100;
	nLife -= nDamage;
	StatsUnitSetValue(hTarget, STAT_HITPOINTS, nLife);
	if (nLife <= 0)
	{
		wResult = 2;
		if (ptDamage)
			ptDamage->wFlags |= wResult;
	}
	return wResult;
}

WORD __fastcall SkillsItemKickDamage(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	DWORD dwKick;

	dwKick = StatsGetTotalValue(hUnit, STAT_KICKDAMAGE);
	if (hUnit->eType != UNIT_PLAYER || !UnitGetSkillThirdCached(hUnit))
		return 0;
#line 1635
	D2ASSERT(ptDamage);
	ptDamage->nPhysicalDamage += (int)(dwKick << 8);
	return 0;
}

WORD __fastcall SkillsItemManaAfterKill(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	int nMana;
	int nMax;
	int nCurrent;

	if (hUnit->eType != UNIT_PLAYER)
		return 0;
	nMana = (int)(StatsGetTotalValue(hUnit, STAT_MANAAFTERKILL) << 8);
	nMax = StatsUnitCalcMaxMana(hUnit);
	nCurrent = StatsUnitGetValue(hUnit, STAT_MANA);
	if (nCurrent + nMana > nMax)
		nMana = nMax - nCurrent;
	StatsUnitAddValue(hUnit, STAT_MANA, nMana);
	if (nMana)
		UnitAddAnimOverlay(hUnit, 152, 0);
	return 0;
}

WORD __fastcall SkillsItemHealAfterDemonKill(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	int nLife;
	int nMax;
	int nHp;

	if (hUnit->eType != UNIT_PLAYER || !MonsterRegionUnitIsDemon(hTarget))
		return 0;
	nLife = (int)(StatsGetTotalValue(hUnit, STAT_HEALAFTERDEMONKILL) << 8);
	nMax = StatsUnitCalcMaxHp(hUnit);
	nHp = nLife + StatsUnitGetValue(hUnit, STAT_HITPOINTS);
	if (nMax < nHp)
		nHp = nMax;
	StatsUnitSetValue(hUnit, STAT_HITPOINTS, nHp);
	return 0;
}

WORD __fastcall SkillsItemCastOnEvent(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	STATLIST *hList;
	int nValue;
	int nSkillId;
	int nLevel;
	int nChance;

	if (ptDamage && !(ptDamage->dwFlags0 & 32))
		return 0;
	for (hList = (STATLIST *)StatsFindListByMask(hUnit, STATLIST_ITEMCAST); hList; hList = (STATLIST *)StatsGetNextListWithFlag(hList, STATLIST_ITEMCAST))
	{
		nValue = (int)StatsListGetValueA(hList, sgtApplyPassiveModTbl[nRow].nStat);
		if (!nValue)
			continue;
		ITEMSUnpackCastSkill(nValue, &nSkillId, &nLevel, &nChance);
		if (!nSkillId)
			continue;
		if ((int)SeedRand(&hUnit->tSeed, 100) >= nChance)
			continue;
		if (nSkillId != 54)
		{
			if (!hTarget)
				SkillsItemEffectAt(hUnit, nSkillId, nLevel, (int)PathGetTargetX(hUnit->ptPath), (int)PathGetTargetY(hUnit->ptPath));
			else
				SkillsItemEffectOn(hUnit, nSkillId, nLevel, hTarget);
		}
		else if (hTarget)
			SkillsItemEffectOn(hTarget, nSkillId, nLevel, hTarget);
	}
	return 0;
}

WORD __fastcall SkillsItemCastOnHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *lpParam, DWORD dwUnused4, BOOL fArg5)
{
	STATLIST *hList;
	int nValue;
	int nSkillId;
	int nLevel;
	int nChance;

#line 1754
	D2ASSERT(lpParam);
	if (!(lpParam->wFlags & 4))
		return 0;
	for (hList = (STATLIST *)StatsFindListByMask(hTarget, STATLIST_ITEMCAST); hList; hList = (STATLIST *)StatsGetNextListWithFlag(hList, STATLIST_ITEMCAST))
	{
		nValue = (int)StatsListGetValueA(hList, sgtApplyPassiveModTbl[nRow].nStat);
		if (!nValue)
			continue;
		ITEMSUnpackCastSkill(nValue, &nSkillId, &nLevel, &nChance);
		if (!nSkillId)
			continue;
		if ((int)SeedRand(&hTarget->tSeed, 100) >= nChance)
			continue;
		if (!hTarget)
			SkillsItemEffectAt(hTarget, nSkillId, nLevel, (int)PathGetTargetX(hUnit->ptPath), (int)PathGetTargetY(hUnit->ptPath));
		else
			SkillsItemEffectOn(hTarget, nSkillId, nLevel, hUnit);
	}
	return 0;
}

WORD __fastcall SkillsItemApplyPassiveMods(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nEvent, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	WORD wResult;
	int i;

	if (nEvent == 3)
		UnitApplyPrimaryWeaponSwap(hUnit, 1);
	wResult = 0;
	for (i = 0; i < (int)(sizeof(sgtApplyPassiveModTbl) / sizeof(sgtApplyPassiveModTbl[0])); i++)
	{
		if (sgtApplyPassiveModTbl[i].nEvent != nEvent)
			continue;
		if (sgtApplyPassiveModTbl[i].fFlag && !fArg5)
			continue;
		if ((sgtApplyPassiveModTbl[i].nOwner == 2 && (int)StatsGetTotalValue(hTarget, sgtApplyPassiveModTbl[i].nStat) > 0) || (sgtApplyPassiveModTbl[i].nOwner == 1 && (int)StatsGetTotalValue(hUnit, sgtApplyPassiveModTbl[i].nStat) > 0))
		{
			if (nEvent == 3 && ptDamage && !(ptDamage->dwFlags0 & 32))
				return wResult;
#line 1818
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtApplyPassiveModTbl[i].pFunc), "sgtApplyPassiveModTbl[i].pFunc");
			wResult |= sgtApplyPassiveModTbl[i].pFunc(ptGame, hUnit, hTarget, i, ptDamage, dwUnused4, fArg5);
		}
	}
	if (nEvent == 3)
		UnitApplyEquipStatSwap(hUnit, 1);
	if (hUnit && hUnit->eType == UNIT_PLAYER)
		SkillsRefreshPassives(hUnit);
	if (hTarget && hTarget->eType == UNIT_PLAYER)
		SkillsRefreshPassives(hTarget);
	return wResult;
}

WORD __fastcall SkillsItemRemoveClassSkills(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	int nClass;
	int nLevels;

	nClass = sgtRemovePassiveModTbl[nRow].nParam;
	if (nClass == 7 || SkillsItemGetUnitClass(hUnit) == nClass)
	{
		nLevels = SkillsItemGetStat(hUnit, hTarget, sgtRemovePassiveModTbl[nRow].nStat);
		if (nLevels)
			SkillsItemAddSkillLevels(hUnit, -nLevels, 0, 0, 0);
	}
	return 0;
}

WORD __fastcall SkillsItemRemoveSingleSkill(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	DWORD dwSkillId;
	SKILL *hSkill;
	DWORD dwLevel;
	int nLevels;
	int nStat;

	nStat = sgtRemovePassiveModTbl[nRow].nStat;
	LoggingUnpackDword(SkillsItemGetStat(hUnit, hTarget, nStat), &dwSkillId, &nLevels);
	if (SkillsItemIsForClass(hUnit, dwSkillId))
	{
		hSkill = (SKILL *)SkillsFindByKey(hUnit, dwSkillId, -1);
		if (!hSkill)
			return 0;
		SkillsAdjustBonusByKey(hUnit, dwSkillId, -nLevels);
		if (!SkillsCalcNodeLevel(hUnit, hSkill, 1))
		{
			if ((SKILL *)UnitGetRightSkill(hUnit) == hSkill)
				SkillsSetCurrent(hUnit, FALSE, SKILL_ATTACK, -1);
			if ((SKILL *)UnitGetLeftSkill(hUnit) == hSkill)
				SkillsSetCurrent(hUnit, TRUE, SKILL_ATTACK, -1);
		}
		dwLevel = SkillsCalcNodeLevel(hUnit, hSkill, 0);
		if (hUnit->eType == UNIT_PLAYER)
			SCmdSendSkill(hUnit, (WORD)dwSkillId, (BYTE)dwLevel, 1);
		if (!SkillsCalcNodeLevel(hUnit, hSkill, 1))
			SkillsDecrementSkill(hUnit, dwSkillId);
	}
	return 0;
}

WORD __fastcall SkillsItemRemoveFireSkills(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	int nLevels;

	if (hUnit->eType == UNIT_PLAYER || MonsterGetHirelingKind(hUnit))
	{
		nLevels = SkillsItemGetStat(hUnit, hTarget, sgtRemovePassiveModTbl[nRow].nStat);
		if (nLevels)
			SkillsItemAddSkillLevels(hUnit, -nLevels, 1, 1, 0);
	}
	return 0;
}

WORD __fastcall SkillsItemRemoveTabSkills(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nRow, DAMAGE *ptDamage, DWORD dwUnused4, BOOL fArg5)
{
	int ePlayer;
	int nTab;
	int nLevels;

	if (hUnit->eType == UNIT_PLAYER || MonsterGetHirelingKind(hUnit))
	{
		ITEMSDecodeSkillTab(SkillsItemGetStat(hUnit, hTarget, sgtRemovePassiveModTbl[nRow].nStat), &ePlayer, &nTab, &nLevels);
		if (nLevels && (hUnit->eType != UNIT_PLAYER || hUnit->dwClassId == (DWORD)ePlayer))
			SkillsItemAddSkillLevels(hUnit, -nLevels, 2, 0, (BYTE)nTab);
	}
	return 0;
}

void __fastcall SkillsItemRemovePassiveMods(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int nEvent)
{
	DWORD i;

	for (i = 0; i < sgnRemovePassiveModTblSize; i++)
	{
		if (sgtRemovePassiveModTbl[i].nEvent != nEvent)
			continue;
		if (sgtRemovePassiveModTbl[i].nOwner == 1)
		{
			if ((int)StatsGetTotalValue(hUnit, sgtRemovePassiveModTbl[i].nStat) > 0)
			{
#line 1972
				D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtRemovePassiveModTbl[i].pFunc),
					"sgtRemovePassiveModTbl[i].pFunc");
				sgtRemovePassiveModTbl[i].pFunc(ptGame, hUnit, hItem, (int)i, NULL, 0, FALSE);
			}
		}
		else if (sgtRemovePassiveModTbl[i].nOwner == 2)
		{
			if ((int)StatsGetTotalValue(hItem, sgtRemovePassiveModTbl[i].nStat) > 0)
			{
#line 1977
				D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtRemovePassiveModTbl[i].pFunc),
					"sgtRemovePassiveModTbl[i].pFunc");
				sgtRemovePassiveModTbl[i].pFunc(ptGame, hUnit, hItem, (int)i, NULL, 0, FALSE);
			}
		}
	}
}

BOOL __fastcall SkillsItemUseBook(GAME *ptGame, UNIT *hUnit, int nSkillId)
{
	INVENTORY *hInventory;
	BOOKSTXT *pSuffix;
	INVLISTNODE *hNode;
	UNIT *hItem;

	int nX;
	int nY;

	hInventory = hUnit->ptInventory;
#line 2006
	D2ASSERT(hInventory);
	for (hNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = (INVLISTNODE *)INVENTORYNodeGetNext(hNode))
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(hNode);
		if (ITEMSIsA(hItem, ITEMTYPE_TOME))
		{
			pSuffix = (BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 2015
			D2ASSERT(pSuffix);
			if (pSuffix->skillbookoffset != nSkillId)
				continue;
			if (StatsUnitGetValue(hItem, STAT_QUANTITY) <= 0)
				continue;
		}
		else if (ITEMSIsA(hItem, ITEMTYPE_SCROLL))
		{
			pSuffix = (BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 2022
			D2ASSERT(pSuffix);
			if (pSuffix->skillscrolloffset != nSkillId)
				continue;
		}
		else
			continue;
		switch (INVENTORYNodeGetCategory(hNode))
		{ int nResult;
		case 1:
			ITEMSModeUseItem(ptGame, hUnit, hItem->dwId, (DWORD)((int)UnitGetX(hItem)), (DWORD)((int)UnitGetY(hItem)), &nResult);
			return TRUE;
		case 2:

			ITEMSModeUseBeltItem(ptGame, hUnit, hItem->dwId, (DWORD)((int)UnitGetX(hItem)), (DWORD)((int)UnitGetY(hItem)), &nResult, FALSE);
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall SkillsItemStart(GAME *ptGame, UNIT *hUnit, int nSkillId  , int nLevel)
{
#line 2053
	D2ASSERT(nSkillId >= SKILL_ITEM_START);
#line 2054
	D2ASSERT(nSkillId - SKILL_ITEM_START < NUM_ITEM_SKILLS);
	return TRUE;
}

BOOL __fastcall SkillsItemUse(GAME *ptGame, UNIT *hUnit, int nSkillId  , int nLevel)
{
	DWORD i;

#line 2064
	D2ASSERT(nSkillId >= SKILL_ITEM_START);
#line 2065
	D2ASSERT(nSkillId - SKILL_ITEM_START < NUM_ITEM_SKILLS);
	for (i = 0; i < sgnItemSkillTblSize; i++)
	{
		if (sgtItemSkillTbl[i].nSkillId == nSkillId)
		{
#line 2069
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtItemSkillTbl[i].pfnSkill), "sgtItemSkillTbl[i].pfnSkill");
			sgtItemSkillTbl[i].pfnSkill(ptGame, hUnit, nSkillId);
			return TRUE;
		}
	}
	return FALSE;
}
