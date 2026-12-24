#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\ITEMS\\ItemMode.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "ItemMode.h"
#include "Items.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a2q2.h"
#include "../QUESTS/a5q3.h"
#include "../GAME/Event.h"
#include "../AI/AiGeneral.h"
#include "../SKILLS/SkillItem.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../SKILLS/Skills.h"
#include "UnitStat.h"
void __fastcall ITEMSModeUpdateCharms(GAME *ptGame, UNIT *hUnit, BOOL fChanged);
void __fastcall ITEMSModeIdentifyItem(GAME *ptGame, UNIT *hItem, UNIT *hUnit);

void __fastcall ITEMSModeClearMarkedItems(UNIT *hUnit, const char *szFile, int nLine);
#include "../PLAYER/PlrModes.h"
static void __fastcall ITEMSModeUseBookCharge(UNIT *hUnit, int nSkill);

static void __fastcall ITEMSModeCheckSkill(UNIT *hUnit, BOOL fLeft, SKILL *hSkillCurr);
static BOOL __fastcall ITEMSModePlaceInGrid(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fFromGround, DWORD dwPage, const char *szFile, int nLine);

static void __fastcall ITEMSModeAddBookCharges(UNIT *hUnit, UNIT *hItem, int nCharges);
static BOOL __fastcall ITEMSModeStackItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);

static void __fastcall ITEMSModeApplyEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce);
static BOOL __fastcall ITEMSModeCanHoldTogether(ITEMHANDINFO *ptA, ITEMHANDINFO *ptB);

static void __fastcall ITEMSModeGetHandInfo(UNIT *hUnit, UNIT *hItem, ITEMHANDINFO *ptInfo);
#define UNIT_ITEM			4
#define ITEMTYPE_GOLD		4
#define ITEMTYPE_GEM		20
#define ITEMTYPE_CHARM		13
#define INVBODYLOC_RARM2	11
#define INVBODYLOC_LARM2	12
#define INVENTORYGetBodyItemByLocation(hInventory, nLoc)	(UNIT *)INVENTORYGetLocSlot(hInventory, nLoc)
#define ITEM_MODE_INVBELT	2
#define STAT_GOLD			14
#define STAT_QUANTITY		70
#define NUM_EVENTS			14

typedef struct BELTSTXT BELTSTXT;

struct ITEMQUEST
{
 	int			nQuest;
 	BYTE		bItemQuest;
 	BYTE		unobserved_05[3];
};
static ITEMQUEST sgatItemQuests[4] =
{
	{ 3, 4 }, { 18, 17 }, { 19, 18 }, { 27, 25 },
};

struct ITEMHANDINFO
{
 	BOOL		field_00;
 	BOOL		field_04;
 	BOOL		field_08;
 	BOOL		field_0c;
 	BOOL		field_10;
 	BOOL		field_14;
 	BOOL		field_18;
 	BOOL		field_1c;
 	BOOL		field_20;
 	BOOL		field_24;
};

static void *ITEMSModeGetItemInventory(UNIT *hItem)
{
	return hItem->ptInventory;
}

void __fastcall ITEMSModeClearMarkedItems(UNIT *hUnit, const char *szFile, int nLine)
{
	INVENTORY *hInventory;
	INVLISTNODE *ptNode;
	UNIT *hItem;

#line 109
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 112
	D2ASSERT(hInventory);
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode))
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
#line 118
		if (!ITEMSDataTestFlagsDebug(hItem, 4, __LINE__, D2_THIS_FILE))
			continue;
		ITEMSDataSetFlags(hItem, 4, 0);
		if (hUnit->eType != UNIT_PLAYER)
			continue;
#line 122
		SCmdSendSpellIcon(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 255, 1, 0, 65535);
	}
}

void * __fastcall ITEMSModeGetInventory(UNIT *hItem)
{
	D2ASSERT(hItem);
	return hItem->ptInventory;
}

static __inline int __fastcall ITEMSModeGetBookSkill(UNIT *hItem)
{
	BOOKSTXT *pSuffix;

#line 140
	D2ASSERT(hItem);

	if (ITEMSIsA(hItem, 22) || ITEMSIsA(hItem, 18))
	{
		pSuffix = (BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
		if (pSuffix)
		{
			if (ITEMSIsA(hItem, 22))
				return pSuffix->skillscrolloffset;
			if (ITEMSIsA(hItem, 18))
				return pSuffix->skillbookoffset;
		}
	}
	return -1;
}

BOOL __fastcall ITEMSModeUpdateBookSkill(UNIT *hUnit, UNIT *hItem, BOOL fAdd)
{
	int nSkill;
	int nQuantity;
	int nCount;
	SKILL *hSkill;
	BOOL bOk;

	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill != -1)
	{
		nQuantity = StatsUnitGetValue(hItem, STAT_QUANTITY);
		if (nQuantity || !ITEMSIsA(hItem, 18))
		{
			if (!nQuantity)
				nQuantity = 1;
			hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, -1);
			bOk = TRUE;
			if (fAdd)
			{
				if (!hSkill)
				{
					nCount = nQuantity;
					StatsUnitAddValue(hUnit, 5, nQuantity);
					SkillsAdd(hUnit, nSkill);
					hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, -1);
#line 197
					D2ASSERT(hSkill);
				}
				else
					nCount = SkillsGetNodeCount(hSkill) + nQuantity;
			}
			else if (hSkill)
			{
				nCount = SkillsGetNodeCount(hSkill) - nQuantity;
				if (nCount < 0)
					nCount = 0;
			}
			else
			{
#line 208
				D2ASSERT(0);
				bOk = FALSE;
			}
			if (bOk)
			{
				SkillsSetNodeCount(hSkill, nCount);
#line 212
				SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount);
				return TRUE;
			}
		}
	}
	return FALSE;
}

extern void ITEMSModeRemoveItemSkill(UNIT *hUnit, UNIT *hItem);
static __inline void ITEMSModeUpdateSet(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int nMode)
{
	if (ITEMSDataGetModType(hItem) == 5)
	{
		SkillsItemRemovePassiveMods(ptGame, hUnit, hUnit, 4);
		ITEMSUpdateSet(hUnit, hItem, nMode, 0);
		SkillsItemApplyPassiveMods(ptGame, hUnit, hUnit, 4, NULL, 0, FALSE);
	}
}

void __fastcall ITEMSModeRemoveEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce, BOOL fClamp)
{
	UNIT *hOther;

	if (!hUnit)
		return;
	if (hUnit->eType == UNIT_PLAYER && StatsGetState(hUnit, 7))
		return;
	ITEMSModeUpdateSet(ptGame, hUnit, hItem, 1);
	hOther = NULL;
	if (hUnit->eType == UNIT_PLAYER)
		hOther = (UNIT *)INVENTORYFindEquippedMatch((INVENTORY *)ITEMSModeGetItemInventory(hUnit));

#line 506
	if (!ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE) || fForce)
	{
		StatsUnitRemoveDye(hUnit, hItem);
		SkillsItemRemovePassiveMods(ptGame, hUnit, hItem, 4);
	}
	if (UnitIsBarbarian(hUnit) && hOther && ITEMSIsA(hItem, 45) && hOther != hItem)
	{
#line 521
		if ((!ITEMSDataTestFlagsDebug(hOther, 256, __LINE__, D2_THIS_FILE) || fForce) && StatsTestModifying(hOther))
		{
			StatsUnitRemoveDye(hUnit, hOther);
			StatsUnitApplyDye(hUnit, hOther, 1);
		}
	}
	ITEMSModeRemoveItemSkill(hUnit, hItem);
	if (fClamp)
		StatsUnitClampToMax(hUnit);
	SkillsUpdateItemSkills(hUnit, hItem, 1);
}

static __inline void *ITEMSModeQuestRecord(GAME *ptGame, UNIT *hUnit)
{
	return ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
}

static BOOL __fastcall ITEMSModeListHasQuestItem(UNIT *hItem, GAMEITEMSTXT *ptItemStats, INVLISTNODE *ptNode);

BOOL __fastcall ITEMSModeCanTakeQuestItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	GAMEITEMSTXT *ptItemStats;
	INVLISTNODE *ptNode;
	INVLISTNODE *ptHead;
	UNIT *hPlayer;
	DWORD dwCode;
	int nQuest;
	INVENTORY *ptInventory;
	int i;

	ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptItemStats->quest)
		return TRUE;
	dwCode = ptItemStats->code;
	if (dwCode == 544437089)
	{
		if (!StepTestGridBit((QUESTBITARRAY *)ITEMSModeQuestRecord(ptGame, hUnit), 9, 5))
			return FALSE;
	}
	else if (dwCode == 540291946)
	{
		if (StepTestGridBit((QUESTBITARRAY *)ITEMSModeQuestRecord(ptGame, hUnit), 20, 0))
			return FALSE;
	}
	else if (dwCode == 544897400)
	{
		if (!StepTestGridBit((QUESTBITARRAY *)ITEMSModeQuestRecord(ptGame, hUnit), 20, 5))
			return FALSE;
	}
	else if (dwCode == 540226407)
	{
		if (StepTestGridBit((QUESTBITARRAY *)ITEMSModeQuestRecord(ptGame, hUnit), 19, 7) || StepTestGridBit((QUESTBITARRAY *)ITEMSModeQuestRecord(ptGame, hUnit), 19, 8))
			return FALSE;
	}
	else if (dwCode == 540177012)
	{
		if (!StepTestGridBit((QUESTBITARRAY *)ITEMSModeQuestRecord(ptGame, hUnit), 37, 8) || StepTestGridBit((QUESTBITARRAY *)ITEMSModeQuestRecord(ptGame, hUnit), 37, 7))
			return FALSE;
	}
	nQuest = ptItemStats->quest - 1;
	if (nQuest == 9)
	{
		if (StepTestGridBit((QUESTBITARRAY *)ITEMSModeQuestRecord(ptGame, hUnit), 10, 0) && ptItemStats->code != 544763746)
			return FALSE;
	}
	else if (nQuest == 4)
	{
		if (StepTestGridBit((QUESTBITARRAY *)ITEMSModeQuestRecord(ptGame, hUnit), 4, 0) && ptItemStats->code != 543647084)
			return FALSE;
	}
	else
	{
		for (i = 0; i < arrsize(sgatItemQuests); i++)
			if (ptItemStats->quest == sgatItemQuests[i].bItemQuest && StepTestGridBit((QUESTBITARRAY *)ITEMSModeQuestRecord(ptGame, hUnit), sgatItemQuests[i].nQuest, 0))
				return FALSE;
	}
	ptInventory = hUnit->ptInventory;
	if (ITEMSModeListHasQuestItem(hItem, ptItemStats, (INVLISTNODE *)INVENTORYGetCategoryListHead(ptInventory)))
		return FALSE;
	for (ptNode = (INVLISTNODE *)INVENTORYGetTrackedListHead(hUnit->ptInventory); ptNode; ptNode = (INVLISTNODE *)INVENTORYNodeGetTrackedNext(ptNode))
	{
		hPlayer = SUnitFind(ptGame, UNIT_PLAYER, (DWORD)(UNIT *)INVENTORYNodeGetTrackedKey(ptNode));
		if (hPlayer && hPlayer->ptInventory && (ptHead = (INVLISTNODE *)INVENTORYGetCategoryListHead(hPlayer->ptInventory)) && ITEMSModeListHasQuestItem(hItem, ptItemStats, ptHead))
			return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall ITEMSModeListHasQuestItem(UNIT *hItem, GAMEITEMSTXT *ptItemStats, INVLISTNODE *ptNode)
{
	INVLISTNODE *ptNext;
	UNIT *hInvItem;
	GAMEITEMSTXT *ptInvStats;

	if (!ptNode)
		return FALSE;
	while (1)
	{
		hInvItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		if (hInvItem == hItem)
			return FALSE;
		ptInvStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hInvItem->dwClassId);
		if (ptInvStats->quest && ITEMSDataGetPage(hInvItem) != 1 && ptInvStats->quest == ptItemStats->quest
			&& (ptItemStats->code == ptInvStats->code
			|| (ptItemStats->code == 540291946 && ptInvStats->code == 540291943)
			|| (ptItemStats->code == 540291943 && ptInvStats->code == 540291946)
			|| (ptItemStats->code == 544435042 && ptInvStats->code == 543452002)
			|| (ptItemStats->code == 543452002 && ptInvStats->code == 544435042)
			|| (ptItemStats->code == 540226404 && ptInvStats->code == 540226407)
			|| (ptItemStats->code == 540226407 && ptInvStats->code == 540226404)
			|| (ptItemStats->code == 544502632 && ptInvStats->code == 543585133)
			|| (ptItemStats->code == 543585133 && ptInvStats->code == 544502632)
			|| (ptItemStats->code == 544502632 && ptInvStats->code == 544237942)
			|| (ptItemStats->code == 544237942 && ptInvStats->code == 544502632)
			|| (ptItemStats->code == 540173937 && ptInvStats->code == 540108401)
			|| (ptItemStats->code == 540108401 && ptInvStats->code == 540173937)
			|| (ptItemStats->code == 540173937 && ptInvStats->code == 544368753)
			|| (ptItemStats->code == 544368753 && ptInvStats->code == 540173937)
			|| (ptItemStats->code == 540173937 && ptInvStats->code == 544826737)
			|| (ptItemStats->code == 544826737 && ptInvStats->code == 540173937)
			|| (ptItemStats->code == 540173937 && ptInvStats->code == 544367217)
			|| (ptItemStats->code == 544367217 && ptInvStats->code == 540173937)))
			return TRUE;
		ptNode = ptNext;
		if (!ptNode)
			break;
	}
	return FALSE;
}

void __fastcall ITEMSModePickupToCursor(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	INVENTORY *hInventory;
	UNIT *hItem;

#line 843
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 849
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return;
	if (PlayerIsBusy(hUnit))
		return;
#line 865
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM)
		return;
	if (hItem->dwMode != 3)
	{
		*pnResult = 1;
		return;
	}
	if (!ITEMSModeCanTakeQuestItem(ptGame, hUnit, hItem))
	{
		DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
		ITEMSDataSetPage(hItem, 255);
		hItem->dwFlags0 |= 4096;
		UnitSetMode(hItem, 3);
		SUnitSetEvent(hUnit, 18, hUnit);
		return;
	}
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
	if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
		ITEMSModePickupGold(ptGame, hUnit, hItem);
	else
	{
		UnitClearCollision(hItem);
		UnitRoomRemoveUnit(hItem);
		hItem->dwFlags0 &= ~2;
		INVENTORYSetCursorItem(hInventory, hItem);
		UnitSetMode(hItem, 4);
		ITEMSDataSetCmdFlags(hItem, 64, 1);
		ITEMSDataSetPage(hItem, 255);
		UnitSetChanged(hUnit, 1);
		hItem->dwFlags0 &= ~33554432;
		INVENTORYAddDeltaNode(hInventory, hItem);
		QuestsItemAcquired(ptGame, hUnit, hItem);
	}
	SUnitSetEvent(hUnit, 1, hUnit);
}

void __fastcall ITEMSModePickupGold(GAME *ptGame, UNIT *hUnit, UNIT *hGold)
{
	int nMaxGold;
	int nGold;
	int nAmount;
	int nTake;
	int nLeft;
	UNIT *hOwner;

	nMaxGold = UnitCalcGoldLimit(hUnit);
	nGold = StatsUnitGetValue(hUnit, STAT_GOLD);
	nAmount = StatsUnitGetValue(hGold, STAT_GOLD);
	nLeft = 0;
	nTake = nAmount;
	if (nAmount + nGold > nMaxGold)
	{
		nTake = nMaxGold - nGold;
		nLeft = nAmount - nTake;
	}
	hOwner = SUnitGetOwner(ptGame, hGold);
	if (hOwner && hOwner->eType == UNIT_PLAYER)
		UnitStatAdd(hUnit, STAT_GOLD, nTake);
	else if (SUnitGetParty(hUnit) != 65535)
		nLeft = PartyShareGold(ptGame, hUnit, nAmount);
	else
		UnitStatAdd(hUnit, STAT_GOLD, nTake);
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hGold), hGold->eType, hGold->dwId);
	UnitClearCollision(hGold);
	UnitRoomRemoveUnit(hGold);
	hGold->dwFlags0 &= ~2;
	ITEMSFree(ptGame, hGold);
	if (nLeft > 0)
	{
		ITEMSDropGoldPiles(ptGame, hUnit, nLeft);
		SUnitSetEvent(hUnit, 22, hUnit);
	}
}

static void __fastcall ITEMSModeGetHandInfo(UNIT *hUnit, UNIT *hItem, ITEMHANDINFO *ptInfo)
{
	int i;

#line 1129
	D2ASSERT(hItem);
	D2ASSERT(hUnit);
	for (i = 0; i < (int)(sizeof(ITEMHANDINFO) / sizeof(DWORD)); i++)
		((DWORD *)ptInfo)[i] = 0;
	if (hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == 4)
		ptInfo->field_1c = TRUE;
	if (hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == 6 && ITEMSIsA(hItem, 67))
		ptInfo->field_1c = TRUE;
	if (ITEMSIsA(hItem, 27))
		ptInfo->field_00 = TRUE;
	if (ITEMSIsA(hItem, 35))
		ptInfo->field_04 = TRUE;
	if (ITEMSIsA(hItem, 5))
		ptInfo->field_08 = TRUE;
	if (ITEMSIsA(hItem, 6))
		ptInfo->field_0c = TRUE;
	if (ITEMSIsA(hItem, 51))
		ptInfo->field_10 = TRUE;
	if (ITEMSGetTypeTwoHanded(hItem))
		ptInfo->field_18 = TRUE;
	if (ITEMSIsA(hItem, 45))
		ptInfo->field_14 = TRUE;
	if (ITEMSGetTypeThrowable(hItem) || StatsGetTotalValue(hItem, 125))
		ptInfo->field_20 = TRUE;
	if (ITEMSIsA(hItem, 10))
		ptInfo->field_24 = TRUE;
}

static BOOL __fastcall ITEMSModeCanHoldTogether(ITEMHANDINFO *ptA, ITEMHANDINFO *ptB)
{
	if ((ptA->field_00 && ptB->field_08) || (ptA->field_08 && ptB->field_00))
		return TRUE;
	if ((ptA->field_04 && ptB->field_0c) || (ptA->field_0c && ptB->field_04))
		return TRUE;
	if ((ptA->field_14 && !ptA->field_18 && ptB->field_10) || (ptB->field_14 && !ptB->field_18 && ptA->field_10))
		return TRUE;
	if (ptA->field_14 && !ptA->field_18 && ptB->field_14 && !ptB->field_18 && ptA->field_1c && ptB->field_1c)
		return TRUE;
	if (ptA->field_24 && ptB->field_24)
		return TRUE;
	return FALSE;
}

BOOL __fastcall ITEMSModeFindBodyLoc(UNIT *hUnit, UNIT *hItem, int *pnLoc, BOOL fNoFit)
{
	INVENTORY *hInventory;
	UNIT *hRight;
	UNIT *hLeft;
	UNIT *hFirst;
	UNIT *hSecond;
	BYTE bLoc1;
	BYTE bLoc2;
	ITEMHANDINFO tOther;
	ITEMHANDINFO tItem;

#line 1232
	D2ASSERT(hUnit);
	D2ASSERT(hItem);
	{
		if (fNoFit)
		{
			if (!ITEMSTestHasBodyLoc(hItem))
				return FALSE;
#line 1238
			if (!ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE))
				return FALSE;
			if (!ITEMSTestEffectsActive(hItem))
				return FALSE;
			if (ITEMSGetType(hItem) == 38)
				return FALSE;
		}
#line 1247
		else if (!ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0) || !ITEMSTestHasBodyLoc(hItem) || !ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE) || !ITEMSTestEffectsActive(hItem))
			return FALSE;
		else if (ITEMSGetType(hItem) == 38)
			return FALSE;
		hInventory = hUnit->ptInventory;
		hRight = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
		hLeft = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
		if (ITEMSGetQuiverByIndex(ITEMSGetType(hItem)))
		{
			if (!(hRight && ITEMSIsA(hItem, ITEMSGetShoots(hRight))) && !(hLeft && ITEMSIsA(hItem, ITEMSGetShoots(hLeft))))
				return FALSE;
		}
		ITEMSGetTypeBodyLocs(hItem, &bLoc1, &bLoc2);
		if (bLoc1 == bLoc2)
		{
			if (INVENTORYGetLocSlot(hInventory, bLoc1))
				return FALSE;
			*pnLoc = bLoc1;
			return TRUE;
		}
		ITEMSModeGetHandInfo(hUnit, hItem, &tItem);
		hFirst = (UNIT *)INVENTORYGetLocSlot(hInventory, bLoc1);
		hSecond = (UNIT *)INVENTORYGetLocSlot(hInventory, bLoc2);
		if (hFirst && hSecond)
			return FALSE;
		if (!hFirst && !hSecond)
		{
			*pnLoc = bLoc1;
			return TRUE;
		}
		if (hFirst)
		{
			ITEMSModeGetHandInfo(hUnit, hFirst, &tOther);
			if (!ITEMSModeCanHoldTogether(&tItem, &tOther))
				return FALSE;
			*pnLoc = bLoc2;
			return TRUE;
		}
		ITEMSModeGetHandInfo(hUnit, hSecond, &tOther);
		if (!ITEMSModeCanHoldTogether(&tItem, &tOther))
			return FALSE;
		*pnLoc = bLoc1;
		return TRUE; }
}

static __inline BOOL ITEMSModeStackOntoInventory(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult);

static __inline void ITEMSModeDropBack(UNIT *hUnit, UNIT *hItem, int nEvent)
{
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
	ITEMSDataSetPage(hItem, 255);
	hItem->dwFlags0 |= 4096;
	UnitSetMode(hItem, 3);
	SUnitSetEvent(hUnit, nEvent, hUnit);
}

static __inline void ITEMSModeLeaveRoom(UNIT *hItem)
{
	GAMEROOM *hRoom;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hItem);
	if (hRoom)
	{
		DungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
		UnitClearCollision(hItem);
		UnitRoomRemoveUnit(hItem);
	}
}

extern void ITEMSModeAddItemSkill(UNIT *hUnit, UNIT *hItem);
__inline void ITEMSModeAddItemSkill(UNIT *hUnit, UNIT *hItem)
{
#line 225
	D2ASSERT(hUnit);
	D2ASSERT(hItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
}

static void __fastcall ITEMSModeApplyEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce)
{
	GAMEITEMSTXT *ptItemStats;
	void *ptGemMods;
	UNIT *hOther;
	BOOL fDyeMode;
	BOOL fApply;

	if (!hUnit)
		return;
	if (hUnit->eType == UNIT_PLAYER && StatsGetState(hUnit, 7))
		return;
	if (ITEMSIsA(hItem, ITEMTYPE_GEM))
	{
#line 251
		D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
		ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		D2ASSERT(ptItemStats);
		ptGemMods = (void *)ItemTblsGetGem(ptItemStats->gemoffset);
		D2ASSERT(ptGemMods);
		ITEMSModsApply(2, 0, hItem, ptGemMods, ITEMSGemApplyType(hUnit), 0);
	}
	else if (ITEMSIsA(hItem, 74))
	{
#line 263
		D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
		ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		D2ASSERT(ptItemStats);
		ptGemMods = (void *)ItemTblsGetGem(ptItemStats->gemoffset);
		D2ASSERT(ptGemMods);
		ITEMSModsApply(5, hUnit, hItem, ptGemMods, ITEMSGemApplyType(hUnit), 0);
	}
	else
		ITEMSModeUpdateSet(ptGame, hUnit, hItem, 0);
	ITEMSModeAddItemSkill(hUnit, hItem);
	hOther = NULL;
	if (hUnit->eType == UNIT_PLAYER)
		hOther = (UNIT *)INVENTORYFindEquippedMatch((INVENTORY *)ITEMSModeGetItemInventory(hUnit));
	fDyeMode = TRUE;
	fApply = TRUE;
	if (UnitIsBarbarian(hUnit))
	{
		if (hItem != hOther && ITEMSIsA(hItem, 45))
			fDyeMode = FALSE;
#line 308
		if (ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE) && !fForce)
			fApply = FALSE;
	}
#line 314
	else if (ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE) && !fForce)
		fApply = FALSE;
	if (fApply)
	{
		StatsUnitApplyDye(hUnit, hItem, fDyeMode);
		SkillsItemApplyPassiveMods(ptGame, hUnit, hItem, 4, NULL, 0, FALSE);
	}
	UnitUpdateAnimRate(hUnit);
	SkillsUpdateItemSkills(hUnit, hItem, 0);
}

static BOOL __fastcall ITEMSModeStackItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;
	UNIT *hDest;
	int nTries;
	int nSrcValue;
	int nDstValue;
	int nMaxStack;
	int nQuantity;
	int nDurability;
	GAMEROOM *hRoom;

	hInventory = hUnit->ptInventory;
	hDest = NULL;
	nTries = 0;
	while (StatsUnitGetValue(hItem, STAT_QUANTITY) > 0)
	{
		nTries++;
		if (ITEMSAutoStacks(hItem))
		{
			if (ITEMSGetQuiver(hItem))
			{
				hDest = (UNIT *)INVENTORYFindEquippedStack(hInventory, hItem, hDest);
				if (!hDest)
					hDest = (UNIT *)INVENTORYFindGridStack(hInventory, hItem, hDest);
			}
			else
				hDest = (UNIT *)INVENTORYFindGridStack(hInventory, hItem, hDest);
		}
		if (!hDest)
			return FALSE;
		if (!ITEMSTestCanStack(hItem, hDest))
			continue;
		nSrcValue = StatsUnitGetValue(hItem, STAT_QUANTITY);
		nDstValue = StatsUnitGetValue(hDest, STAT_QUANTITY);
		if (nDstValue + nSrcValue > (int)ITEMSGetTypeMaxStack(hDest))
		{
			nMaxStack = ITEMSGetTypeMaxStack(hDest);
#line 955
			D2ASSERT(nMaxStack >= 0);
			StatsUnitSetValue(hDest, STAT_QUANTITY, nMaxStack);
#line 958
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STAT_QUANTITY, nMaxStack);
			nQuantity = nDstValue - nMaxStack + nSrcValue;
			D2ASSERT(nQuantity >= 0);
			StatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
			if (ITEMSGetType(hItem) == 18)
				if (ITEMSGetType(hDest) == 18)
				{
					nMaxStack = ITEMSGetTypeMaxStack(hDest);
					ITEMSModeAddBookCharges(hUnit, hDest, nMaxStack - nDstValue);
				}
			continue;
		}
		nQuantity = nDstValue + nSrcValue;
#line 971
		D2ASSERT(nQuantity >= 0);
		if (ITEMSTestTypeHasDurability(hItem))
		{
			nDurability = StatsUnitGetValue(hItem, 72);
			if (nDurability < StatsUnitGetValue(hDest, 72))
			{
				StatsUnitSetValue(hDest, 72, nDurability);
#line 984
				SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, 72, nDurability);
			}
		}
		StatsUnitSetValue(hDest, STAT_QUANTITY, nQuantity);
		StatsUnitSetValue(hItem, STAT_QUANTITY, 0);
#line 993
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STAT_QUANTITY, nQuantity);
		if (ITEMSGetType(hItem) == 18)
			if (ITEMSGetType(hDest) == 18)
				ITEMSModeAddBookCharges(hUnit, hDest, nSrcValue);
		hRoom = (GAMEROOM *)UnitGetPathRoom(hItem);
		if (hRoom)
		{
			DungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
		hItem->dwFlags0 &= ~2;
		ITEMSFree(ptGame, hItem);
		INVENTORYSetCursorItem(hInventory, 0);
		return TRUE;
	}
	if (!nTries)
		return FALSE;
#line 1018
	D2ASSERT(0);
	return FALSE;
}

static void __fastcall ITEMSModeAddBookCharges(UNIT *hUnit, UNIT *hItem, int nCharges)
{
	int nSkill;
	SKILL *hSkill;
	int nCount;

#line 162
	D2ASSERT(hUnit);
	D2ASSERT(hItem);
	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill == -1)
		return;
	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, -1);
	if (!hSkill)
		return;
	nCount = SkillsGetNodeCount(hSkill);
	nCount += nCharges;
	SkillsSetNodeCount(hSkill, nCount);
#line 171
	SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount);
}

static __inline BOOL ITEMSModeStackTome(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;
	UNIT *hDest;
	int nSrcValue;
	int nDstValue;
	int nDstMaxValue;
	int nQuantity;
	GAMEROOM *hRoom;

#line 1046
	D2ASSERT(ptGame);
	hInventory = hUnit->ptInventory;
	hDest = (UNIT *)INVENTORYFindGridBook(hInventory, hItem, 0);
	if (!hDest)
		return FALSE;
	nSrcValue = StatsUnitGetValue(hItem, STAT_QUANTITY);
#line 1058
	D2ASSERT(nSrcValue >= 0);
	nDstValue = StatsUnitGetValue(hDest, STAT_QUANTITY);
	D2ASSERT(nDstValue >= 0);
	nDstMaxValue = ITEMSGetTypeMaxStack(hDest);
	D2ASSERT(nDstMaxValue >= 0);
	if (nDstValue + nSrcValue > nDstMaxValue)
	{
		StatsUnitSetValue(hDest, STAT_QUANTITY, nDstMaxValue);
#line 1068
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STAT_QUANTITY, nDstMaxValue);
		nQuantity = nDstValue - nDstMaxValue + nSrcValue;
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
#line 1073
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STAT_QUANTITY, nQuantity);
		ITEMSModeAddBookCharges(hUnit, hDest, nDstMaxValue - nDstValue);
	}
	else
	{
		nQuantity = nDstValue + nSrcValue;
#line 1081
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(hDest, STAT_QUANTITY, nQuantity);
#line 1084
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STAT_QUANTITY, nQuantity);
		ITEMSModeAddBookCharges(hUnit, hDest, nSrcValue);
		hRoom = (GAMEROOM *)UnitGetPathRoom(hItem);
		if (hRoom)
		{
			DungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
		hItem->dwFlags0 &= ~2;
		ITEMSFree(ptGame, hItem);
		INVENTORYSetCursorItem(hInventory, 0);
	}
	return TRUE;
}

static __inline BOOL ITEMSModeScrollOntoTome(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult)
{
	INVENTORY *hInventory;
	UNIT *hDest;

	hInventory = hUnit->ptInventory;
	hDest = (UNIT *)INVENTORYFindGridBook(hInventory, hItem, 0);
	if (hDest)
		return ITEMSModeScrollToTome(ptGame, hUnit, hItem->dwId, hDest->dwId, pnResult);
	return FALSE;
}

static __inline BOOL ITEMSModeStackOntoInventory(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult)
{
	if (ITEMSIsA(hItem, 22))
		return ITEMSModeScrollOntoTome(ptGame, hUnit, hItem, pnResult);
	if (ITEMSIsA(hItem, 18))
		return ITEMSModeStackTome(ptGame, hUnit, hItem);
	if (ITEMSGetTypeStackable(hItem) && ITEMSAutoStacks(hItem))
		return ITEMSModeStackItem(ptGame, hUnit, hItem);
	return FALSE;
}

static BOOL __fastcall ITEMSModePlaceInGrid(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fFromGround, DWORD dwPage, const char *szFile, int nLine)
{
	INVENTORY *hInventory;
	GAMEROOM *hRoom;

#line 1338
	D2ASSERT(ptGame);
	hInventory = hUnit->ptInventory;
#line 1341
	D2ASSERT(hInventory);
	if (INVENTORYPlaceItem(hInventory, hItem, UnitGetInvRecordIndex(hUnit, dwPage, ptGame->fExpansion), 0, 0, szFile, nLine))
	{
	if (fFromGround)
	{
		hRoom = (GAMEROOM *)UnitGetPathRoom(hItem);
		if (hRoom)
		{
			DungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
	}
	if (INVENTORYAddItem(hInventory, hItem, 1))
	{
		INVENTORYSetCursorItem(hInventory, 0);
		ITEMSModeAddItemSkill(hUnit, hItem);
		if (ITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		hItem->dwFlags0 &= ~2;
		UnitSetMode(hItem, 0);
		ITEMSDataSetCmdFlags(hItem, 128, 1);
		INVENTORYAddDeltaNode(hInventory, hItem);
		UnitSetChanged(hUnit, 1);
		hItem->dwFlags0 &= ~33554432;
		ITEMSDataSetPage(hItem, dwPage);
		QuestsItemAcquired(ptGame, hUnit, hItem);
		if (ITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
		return TRUE;
	}
#line 1379
	D2ASSERT(0);
	}
	return FALSE;
}

BOOL __fastcall ITEMSModePickupToInventory(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	INVENTORY *hInventory;
	UNIT *hItem;

#line 1390
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 1396
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	if (PlayerIsBusy(hUnit))
		return FALSE;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 3)
	{
		*pnResult = 1;
		return FALSE;
	}
#line 1430
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	if (!ITEMSModeCanTakeQuestItem(ptGame, hUnit, hItem))
	{
		ITEMSModeDropBack(hUnit, hItem, 18);
		return FALSE;
	}
	SUnitSetEvent(hUnit, 1, hUnit);
	if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
	{
		ITEMSModePickupGold(ptGame, hUnit, hItem);
		return TRUE;
	}
	if (ITEMSModeStackOntoInventory(ptGame, hUnit, hItem, (int *)&dwItemId))
		return FALSE;
	if (ITEMSModeFindBodyLoc(hUnit, hItem, (int *)&dwItemId, FALSE))
	{
		if (INVENTORYTestBodyLocPlace(hUnit, dwItemId, hItem, 0) != 1)
		{
			*pnResult = 1;
			return FALSE;
		}
		ITEMSModeLeaveRoom(hItem);
		if (!ITEMSModeEquipFromGround(ptGame, hUnit, hItem, FALSE))
			return FALSE;
		QuestsItemAcquired(ptGame, hUnit, hItem);
		return TRUE;
	}
	if (ITEMSGetTypeBelt(hItem) && ITEMSTestAutobeltOrFits(hInventory, hItem) && INVENTORYAddBeltItem(hInventory, hItem))
	{
		if (UnitGetPathRoom(hItem))
		{
			DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
		if (INVENTORYAddItem(hInventory, hItem, 2))
		{
			INVENTORYSetCursorItem(hInventory, 0);
			if (hUnit->eType == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			if (ITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, ITEM_MODE_INVBELT);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetCmdFlags(hItem, 8192, 1);
			hItem->dwFlags0 &= ~33554432;
			INVENTORYAddDeltaNode(hInventory, hItem);
			UnitSetChanged(hUnit, 1);
			if (ITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
			return TRUE;
		}
#line 1505
		D2ASSERT(0);
	}
	if (ITEMSModePlaceInGrid(ptGame, hUnit, hItem, TRUE, 0, D2_THIS_FILE, __LINE__))
		return TRUE;
	ITEMSModeDropBack(hUnit, hItem, 22);
	return FALSE;
}

static inline void ITEMSModeDropCubeContents(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	GAMEITEMSTXT *ptItemStats;
	INVENTORY *hInventory;
	INVLISTNODE *ptNode;
	INVLISTNODE *ptNext;
	UNIT *hInvItem;
	UNIT *hRemove;
	DWORD dwFlags;
	BYTE bPage;
	DWORD dwRecord;
	GAMEROOM *hRoom;
	COLPOINT tFrom;
	COLPOINT tTo;

	ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1523
	D2ASSERT(ptItemStats);
	if (ptItemStats->code != 544763746)
		return;
	hInventory = hUnit->ptInventory;
	ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory);
	while (ptNode)
	{
		hInvItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hInvItem) == 3)
		{
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, 1);
			ITEMSDataSetPreviousPage(hItem, 3);
			SCmdSendItemFromGrid(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit, hInvItem, dwFlags);
			hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hInvItem);
			D2ASSERT(hRemove);
			D2ASSERT(hInvItem == hRemove);
			bPage = ITEMSDataGetPage(hInvItem);
			dwRecord = UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);
			INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitGetX(hInvItem), UnitGetY(hInvItem), dwRecord, 0, bPage);
			UnitSetMode(hRemove, 4);
			ITEMSDataSetPage(hInvItem, 0);
#line 1547
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hInvItem->dwId, 0, 0, TRUE, TRUE, NULL))
			{
				ITEMSDataSetPage(hInvItem, 255);
				UnitGetPosition(hUnit, (GAMECOORD *)&tFrom);
				hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
				if (!hRoom)
				{
#line 1558
					D2WARN("lost item, oh well");
					continue;
				}
				UnitInitPosition(hInvItem, hRoom, tTo.nX, tTo.nY);
				UnitSetCollision(hInvItem, hRoom, tTo.nX, tTo.nY);
				AddUnitToRoom(hInvItem, (DUNGEONROOM *)hRoom);
				hInvItem->dwFlags0 |= 4098;
				UnitSetMode(hInvItem, 3);
				QuestsItemDropped(ptGame, hUnit, hInvItem);
			}
		}
		ptNode = ptNext;
	}
}

void __fastcall ITEMSModeDropCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId)
{
	UNIT *hItem;
	GAMEROOM *hRoom;
	COLPOINT tFrom;
	COLPOINT tTo;

#line 1581
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
#line 1585
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4)
		return;
	UnitGetPosition(hUnit, (GAMECOORD *)&tFrom);
	hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
	if (!hRoom)
	{
#line 1614
		D2WARN("lost item");
		return;
	}
	UnitInitPosition(hItem, hRoom, tTo.nX, tTo.nY);
	UnitSetCollision(hItem, hRoom, tTo.nX, tTo.nY);
	AddUnitToRoom(hItem, (DUNGEONROOM *)hRoom);
	hItem->dwFlags0 |= 2;
	INVENTORYSetCursorItem(hUnit->ptInventory, 0);
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		ITEMSDataSetFlags(hItem, 1, 1);
#line 1625
	if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
#line 1625
		ITEMSDataSetFlags(hItem, 16384, 0);
	hItem->dwFlags0 |= 4096;
	UnitSetMode(hItem, 3);
	hItem->dwFlags0 |= 33554432;
	ITEMSDataSetPage(hItem, 255);
	QuestsItemDropped(ptGame, hUnit, hItem);
	ITEMSModeDropCubeContents(ptGame, hUnit, hItem);
}

BOOL __fastcall ITEMSModePlaceCursorItem(const char *szFile, int nLine, GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int nX, int nY, BOOL fAnywhere, BOOL fSend, INVENTORY *hOtherInventory)
{
	UNIT *hItem;
	BYTE bPage;
	INVENTORY *hInventory;
	DWORD dwRecord;
	BOOL fClearCursor;
	BOOL fTrade;

	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
#line 1647
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 1646
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4)
		return FALSE;
	bPage = ITEMSDataGetPage(hItem);
	hInventory = hUnit->ptInventory;
	if (hOtherInventory)
		hInventory = hOtherInventory;
	fTrade = FALSE;
	fClearCursor = TRUE;
	dwRecord = UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);
	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (bPage)
		{
		case 1:
			fClearCursor = FALSE;
			break;
		case 2:
			fTrade = TRUE;
			break;
		}
	}
	if (fAnywhere)
	{
		if (!INVENTORYPlaceItem(hInventory, hItem, dwRecord, 0, bPage, szFile, nLine))
			goto fail;
	}
	else
	{
		if (nX < 0)
			nX = 0;
		if (nY < 0)
			nY = 0;
		if (!INVENTORYPlaceItemAt(hInventory, hItem, nX, nY, dwRecord, 0, bPage))
			return FALSE;
	}
	if (!INVENTORYAddItem(hInventory, hItem, 1))
		goto fail;
	if (ITEMSDataGetPage(hItem) != 4 && hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
	hItem->dwFlags0 &= ~2;
	if (ITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
	if (fClearCursor)
		INVENTORYSetCursorItem(hInventory, 0);
	UnitSetMode(hItem, 0);
	if (fSend)
	{
		ITEMSDataSetCmdFlags(hItem, 2, 1);
		if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
			ITEMSDataSetFlags(hItem, 1, 1);
#line 1750
		if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
			ITEMSDataSetFlags(hItem, 16384, 0);
		UnitSetChanged(hUnit, 1);
		INVENTORYAddDeltaNode(hInventory, hItem);
	}
	if (fTrade == TRUE)
		PlrTradeAddItem(ptGame, hUnit, hItem);
	if (ITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	return TRUE;
	fail: return FALSE;
}

BOOL __fastcall ITEMSModeTakeToCursor(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult, int nSend, BOOL fFlag20, INVENTORY *hOtherInventory, BOOL fForce)
{
	INVENTORY *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	BYTE bPage;
	DWORD dwRecord;
	DWORD dwX;
	DWORD dwY;
	BOOL fClearCursor;
	BOOL fTrade;
	BOOL fCharm;

	fCharm = FALSE;
#line 1776
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
	if (hOtherInventory)
		hInventory = hOtherInventory;
#line 1786
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory) && !fForce)
		return FALSE;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hUnit->eType == UNIT_PLAYER && !PlayerIsBusy(hUnit) && ITEMSDataGetPage(hItem))
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->dwMode != 0)
	{
		*pnResult = 1;
		return FALSE;
	}
#line 1824
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem->dwFlags0 &= ~2;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 1829
	D2ASSERT(hRemove);
	D2ASSERT(hItem == hRemove);
	if (ITEMSTestCharmActive(hItem, hUnit))
	{
		ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
		fCharm = TRUE;
	}
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
	bPage = ITEMSDataGetPage(hItem);
	dwRecord = UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);
	fClearCursor = TRUE;
	fTrade = FALSE;
	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (bPage)
		{
		case 1:
			fClearCursor = FALSE;
			break;
		case 2:
			fTrade = TRUE;
			break;
		}
	}
	else
		fClearCursor = FALSE;

#line 1861
	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitGetX(hItem), UnitGetY(hItem), dwRecord, 0, bPage);
#line 1853
	ITEMSDataSetPreviousPage(hItem, bPage);
	ITEMSDataSetPage(hItem, 255);
	if (fClearCursor)
		INVENTORYSetCursorItem(hInventory, hItem);
	UnitSetMode(hItem, 4);
	if (nSend == 1)
	{
		if (fFlag20)
			ITEMSDataSetFlags(hItem, 32, 1);
		if (fTrade == TRUE)
			PlrTradeRemoveItem(ptGame, hUnit, hItem);
		ITEMSDataSetCmdFlags(hItem, 4, 1);
		if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
			ITEMSDataSetFlags(hItem, 1, 1);
#line 1880
		if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
			ITEMSDataSetFlags(hItem, 16384, 0);
		INVENTORYAddDeltaNode(hInventory, hItem);
		UnitSetChanged(hUnit, 1);
	}
	if (fCharm)
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	return TRUE;
}

void ITEMSModeRemoveItemSkill(UNIT *hUnit, UNIT *hItem)
{
#line 465
	D2ASSERT(hUnit);
	D2ASSERT(hItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
}

void __fastcall ITEMSModeRemoveSetBonus(UNIT *hUnit, UNIT *hItem, BOOL fForce)
{
}

static __inline BOOL ITEMSModeIsRefreshLoc(int nLoc)
{
	switch (nLoc)
	{
	case 1:
	case 3:
	case 4:
	case 5:
		return TRUE;
	}
	return FALSE;
}

static __inline void ITEMSModeOfferAddEffects(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;
	BYTE bCategory;

	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	bCategory = ITEMSGetCategory(hItem);
	if (bCategory == 11 || bCategory == 12)
		return;
	INVENTORYOfferAddDelta(hInventory, hItem);
	if (UnitGetAnimMode(hItem) == 1)
		ITEMSModeApplyEffects(ptGame, hItem, hUnit, TRUE);
}

void __fastcall ITEMSModeCheckEquipment(GAME *ptGame, UNIT *hUnit, BOOL fRecheck, BOOL fSend)
{
	INVENTORY *hInventory;
	UNIT *hItem;
	UNIT *hHand;
	SKILL *hSkill;
	int nLife;
	int nMana;
	int nStamina;
	int nMax;
	int nLeftSkill;
	int nLeftItemId;
	int nRightSkill;
	int nRightItemId;
	int nAdded;
	BOOL fRefresh;
	int i;
	BOOL afRemoved[11];

	if (hUnit->eType != UNIT_PLAYER && !(hUnit->dwFlags0 & 512))
		return;
	hInventory = hUnit->ptInventory;
	memset(afRemoved, 0, sizeof(afRemoved));
	nLife = StatsUnitGetValue(hUnit, 6);
	nMana = StatsUnitGetValue(hUnit, 8);
	nStamina = StatsUnitGetValue(hUnit, 10);
	nLeftItemId = -1;
	nRightItemId = -1;
	hSkill = (SKILL *)UnitGetLeftSkill(hUnit);
	if (hSkill)
	{
		nLeftItemId = SkillsGetNodeItemId(hSkill);
		nLeftSkill = SkillsGetNodeType(hSkill);
	}
	else
		nLeftSkill = 0;
	hSkill = (SKILL *)UnitGetRightSkill(hUnit);
	if (hSkill)
	{
		nRightItemId = SkillsGetNodeItemId(hSkill);
		nRightSkill = SkillsGetNodeType(hSkill);
	}
	else
		nRightSkill = 0;
	for (i = 0; i < 11; i++)
	{
		hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, i);
#line 2119
		if (hItem && (!ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE) || StatsTestModifying(hItem)))
		{
#line 2136
			if (!ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE) || StatsTestModifying(hItem))
			{
				ITEMSDataSetFlags(hItem, 16384, 1);
				INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
				if (UnitGetAnimMode(hItem) == 1)
					ITEMSModeRemoveEffects(ptGame, hItem, hUnit, TRUE, TRUE);
				if (ITEMSModeIsRefreshLoc(i))
					afRemoved[i] = TRUE;
			}
		}
	}
	fRefresh = FALSE;
	do
	{
		nAdded = 0;
		for (i = 0; i < 11; i++)
		{
			hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, i);
#line 2185
			if (hItem && !ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
			{
#line 2188
				if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE) && ITEMSTestFitsInventorySpace(hItem, hUnit, fRecheck, 0, 0, 0))
				{
					if (ITEMSGetQuiver(hItem))
					{
						hHand = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
						if (hHand == hItem)
							hHand = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
						if (!hHand || !ITEMSIsA(hHand, ITEMSGetQuiver(hItem)))
							continue;
					}
					ITEMSDataSetFlags(hItem, 16384, 0);
					ITEMSModeOfferAddEffects(ptGame, hUnit, hItem);
					nAdded++;
					if (ITEMSModeIsRefreshLoc(i))
					{
						if (afRemoved[i])
							afRemoved[i] = FALSE;
						else
							fRefresh = TRUE;
					}
				}
			}
		}
	} while (nAdded);
	for (i = 0; i < 11; i++)
	{
		hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, i);
#line 2298
		if (hItem && ITEMSDataGetModType(hItem) == 5 && !ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE)
			&& !ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
		{
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, TRUE, TRUE);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, TRUE);
		}
	}
	nMax = StatsUnitCalcMaxHp(hUnit);
	if (nLife >= nMax)
		nLife = nMax;
	nMax = StatsUnitCalcMaxMana(hUnit);
	if (nMana >= nMax)
		nMana = nMax;
	nMax = StatsUnitCalcMaxStamina(hUnit);
	if (nStamina >= nMax)
		nStamina = nMax;
	StatsUnitSetValue(hUnit, 6, nLife);
	StatsUnitSetValue(hUnit, 8, nMana);
	StatsUnitSetValue(hUnit, 10, nStamina);
	if (nLeftSkill)
	{
		hSkill = (SKILL *)SkillsFindByKey(hUnit, nLeftSkill, nLeftItemId);
		if (hSkill && hSkill != (void *)UnitGetLeftSkill(hUnit))
		{
			switch (SkillsTestUsable(hUnit, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsSetCurrent(hUnit, TRUE, nLeftSkill, nLeftItemId);
				break;
			}
		}
	}
	if (nRightSkill)
	{
		hSkill = (SKILL *)SkillsFindByKey(hUnit, nRightSkill, nRightItemId);
		if (hSkill && hSkill != (void *)UnitGetRightSkill(hUnit))
		{
			switch (SkillsTestUsable(hUnit, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsSetCurrent(hUnit, FALSE, nRightSkill, nRightItemId);
				break;
			}
		}
	}
	if (hUnit->eType == UNIT_PLAYER || MonsterGetHirelingKind(hUnit))
	{
		UnitSetChanged(hUnit, 1);
		if (fSend)
		{
			CLIENT *ptClient;

			ptClient = NULL;
			if (hUnit->eType == UNIT_PLAYER)
#line 2371
				ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
			else
			{
				UNIT *hOwner;

				hOwner = AiGetOwner(hUnit);
				if (hOwner && hOwner->eType == UNIT_PLAYER)
#line 2376
					ptClient = SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__);
			}
			if (ptClient)
				SCmdSendEquipmentChecked(ptClient, hUnit, fRecheck);
		}
		if (!fRefresh)
		{
			for (i = 0; i < 11; i++)
			{
				if (afRemoved[i] && ITEMSModeIsRefreshLoc(i))
					fRefresh = TRUE;
			}
		}
	}
	SkillsRefreshUnit(hUnit);
}

BOOL __fastcall ITEMSModeEquipCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult)
{
	UNIT *hItem;
	int nPlace;
	INVENTORY *hInventory;
	UNIT *hOther;
	BOOL fSwitch;
	int nPage;

	fSwitch = FALSE;
	if (bLoc == 11 || bLoc == 12)
		fSwitch = TRUE;
#line 2411
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 2417
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	nPlace = INVENTORYTestBodyLocPlace(hUnit, bLoc, hItem, fNoFitTest);
	if (nPlace != 1)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (!fNoFitTest && !ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		*pnResult = 1;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	if (!fSwitch)
	{
		hOther = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
		if (hOther)
			UnitSetPlayerWeaponId(hUnit, hOther);
	}
	if (INVENTORYSetLocSlot(hInventory, hItem, bLoc))
	{
		nPage = 3;
		if (fSwitch)
			nPage = 4;
		if (INVENTORYAddItem(hInventory, hItem, nPage))
		{
			ITEMSSetCategory(hItem, bLoc);
			if (!fSwitch)
			{
				INVENTORYOfferAddDelta(hInventory, hItem);
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
				ITEMSModeRefreshItems(ptGame, hUnit, 0);
			}
			INVENTORYSetCursorItem(hInventory, 0);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, 1);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetCmdFlags(hItem, 8, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
#line 2489
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			INVENTORYAddDeltaNode(hInventory, hItem);
			UnitSetChanged(hUnit, 1);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
			return TRUE;
		}
		*pnResult = 1;
		return FALSE;
	}
	return TRUE;
}

static void __fastcall ITEMSModeCheckSkill(UNIT *hUnit, BOOL fLeft, SKILL *hSkillCurr)
{
	int nSkill;
	int nItemId;
	SKILL *hSkill;

#line 377
	D2ASSERT(hUnit);
	D2ASSERT(hSkillCurr);
	if (fLeft)
		UnitGetPlayerLeftSkill(hUnit, (DWORD *)&nSkill, &nItemId);
	else
		UnitGetPlayerRightSkill(hUnit, (DWORD *)&nSkill, &nItemId);
	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, nItemId);
	if (hSkill && hSkill != hSkillCurr)
	{
		switch ((DWORD)SkillsTestUsable(hUnit, hSkill))
		{
		case 2:
		case 7:
			break;
		default:
			SkillsSetCurrent(hUnit, fLeft, nSkill, nItemId);
			return;
		}
	}
	switch ((DWORD)SkillsTestUsable(hUnit, hSkillCurr))
	{
	case 2:
	case 7:
		SkillsSetCurrent(hUnit, fLeft, SKILL_ATTACK, -1);
		break;
	}
}

void __fastcall ITEMSModeUpdateWeaponSkills(UNIT *hUnit)
{
	INVENTORY *hInventory;
	UNIT *hWeapon;
	UNIT *hOther;
	UNIT *hRightHand;
	UNIT *hLeftHand;
	SKILL *hSkillRight;
	SKILL *hSkillLeft;
	BOOL fLeftSet;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	hWeapon = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
	hRightHand = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
	hLeftHand = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
	hOther = hLeftHand;
	if (hWeapon != hRightHand)
		hOther = hRightHand;
	if (!ITEMSIsA(hOther, 45))
		hOther = NULL;
	hSkillRight = (SKILL *)UnitGetRightSkill(hUnit);
	hSkillLeft = (SKILL *)UnitGetLeftSkill(hUnit);
	if (!hWeapon)
		return;
	fLeftSet = FALSE;
	if (hOther && ITEMSGetType(hOther) == 38)
	{
		if (SkillsGetNodeType(hSkillRight) != 4 && SkillsGetNodeType(hSkillLeft) != 4 && SkillsGetNodeType(hSkillRight) != 140 && SkillsGetNodeType(hSkillLeft) != 140)
		{
			UnitSyncPlayerRightSkill(hUnit);
			SkillsSetCurrent(hUnit, FALSE, SKILL_LEFT_HAND_THROW, -1);
			hSkillRight = (SKILL *)UnitGetRightSkill(hUnit);
		}
		fLeftSet = TRUE;
	}
	if (ITEMSGetType(hWeapon) == 38)
	{
		if (SkillsGetNodeType(hSkillLeft) != 2 && SkillsGetNodeType(hSkillRight) != 2 && SkillsGetNodeType(hSkillLeft) != 140 && SkillsGetNodeType(hSkillRight) != 140)
		{
			UnitSyncPlayerLeftSkill(hUnit);
			SkillsSetCurrent(hUnit, TRUE, SKILL_THROW, -1);
			UnitGetLeftSkill(hUnit);
		}
	}
	else if (SkillsGetNodeType(hSkillLeft) == 2 && !ITEMSGetTypeThrowable(hWeapon))
		ITEMSModeCheckSkill(hUnit, TRUE, hSkillLeft);
	if (!fLeftSet && SkillsGetNodeType(hSkillRight) == 2 && hOther && !ITEMSGetTypeThrowable(hOther))
		ITEMSModeCheckSkill(hUnit, FALSE, hSkillRight);
}

BOOL __fastcall ITEMSModeSwapHands(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult)
{
	UNIT *hItem;
	BYTE bOther;
	INVENTORY *hInventory;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hWeapon;
	DWORD dwLocIndex;
	BOOL fSetComplete;

#line 2529
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 2535
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (bLoc != 5 && bLoc != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (bLoc == 5)
		bOther = 4;
	else
		bOther = 5;
	hInventory = hUnit->ptInventory;
	hOpposite = (UNIT *)INVENTORYGetLocSlot(hInventory, bOther);
	if (!hOpposite)
	{
		*pnResult = 1;
		return FALSE;
	}
	INVENTORYGetEquipField(hUnit, hInventory, (DWORD *)&hOpposite, bOther);
	if (!hOpposite)
	{
		*pnResult = 1;
		return FALSE;
	}
	dwLocIndex = bLoc;
	if (INVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, fNoFitTest) != 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hOpposite, hUnit, FALSE, TRUE);
	if (!fNoFitTest && !ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hOpposite, hUnit, FALSE);
		SUnitSetEvent(hUnit, 19, NULL);
		return FALSE;
	}
	hWeapon = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
	if (hWeapon)
		UnitSetPlayerWeaponId(hUnit, hWeapon);
	fSetComplete = ITEMSTestSetComplete(hUnit, hOpposite);
	INVENTORYOfferRemoveDelta(hInventory, hOpposite);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hOpposite);
#line 2606
	D2ASSERT(hRemove);
	D2ASSERT(hOpposite == hRemove);
	INVENTORYClearLocSlot(hInventory, bOther);
	if (ITEMSGetType(hRemove) == 19)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, NULL);
	INVENTORYSetCursorItem(hInventory, hOpposite);
	hOpposite->dwFlags0 &= ~2;
	UnitSetMode(hOpposite, 4);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hOpposite, FALSE);
	if (INVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (INVENTORYAddItem(hInventory, hItem, 3))
		{
			ITEMSSetCategory(hItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, 1);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetCmdFlags(hItem, 65536, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
#line 2636
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
	}
	UnitSetChanged(hUnit, 1);
	return TRUE;
}

void __fastcall ITEMSModeDropBeltOverflow(GAME *ptGame, UNIT *hUnit, UNIT *hBelt)
{
	INVENTORY *hInventory;
	int i;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD dwFlags;
	GAMEROOM *hRoom;
	COLPOINT tTo;
	COLPOINT tFrom;
	BELTSTXT tBelt;

	hInventory = hUnit->ptInventory;
#line 2674
	D2ASSERT(hInventory);
	if (hBelt)
		BeltTblsGetBelt(UnitGetItemCodeValue(hBelt), 0, &tBelt);
	else
		BeltTblsGetBelt(2, 0, &tBelt);
	for (i = 0; i < 16; i++)
	{
		hItem = (UNIT *)INVENTORYGetBeltSlot(hInventory, i);
		if (i < tBelt.numboxes || !hItem)
			continue;
		dwFlags = 0;
		ITEMSSetOrClearFlags(&dwFlags, 32, 1);
#line 2688
		SCmdSendItemFromBelt(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit, hItem, dwFlags);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2691
		D2ASSERT(hRemove);
		D2ASSERT(hItem == hRemove);
		INVENTORYClearBeltSlot(hInventory, UnitGetX(hItem));
		UnitSetMode(hRemove, 4);
		ITEMSModeRemoveItemSkill(hUnit, hItem);
		ITEMSDataSetPage(hItem, 0);
#line 2698
		if (ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hItem->dwId, 0, 0, TRUE, TRUE, NULL))
			continue;
		UnitGetPosition(hUnit, (GAMECOORD *)&tFrom);
		hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
		if (!hRoom)
		{
#line 2708
			D2WARN("lost item, oh well");
			continue;
		}
		UnitInitPosition(hItem, hRoom, tTo.nX, tTo.nY);
		UnitSetCollision(hItem, hRoom, tTo.nX, tTo.nY);
		AddUnitToRoom(hItem, (DUNGEONROOM *)hRoom);
		if (ITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
		hItem->dwFlags0 |= 4098;
		UnitSetMode(hItem, 3);
		ITEMSDataSetPage(hItem, 255);
		QuestsItemDropped(ptGame, hUnit, hItem);
		if (ITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	}
}

BOOL __fastcall ITEMSModeUnequipToCursor(GAME *ptGame, UNIT *hUnit, BYTE bLoc, BOOL fFlag20, int *pnResult)
{
	INVENTORY *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	int nPlace;
	BOOL fSetComplete;

#line 2740
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 2746
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, bLoc);
	if (!hItem)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
#line 2772
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	nPlace = INVENTORYTestBodyLocPlace(hUnit, bLoc, 0, 0);
	if (nPlace != 3 && nPlace != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	INVENTORYGetEquipField(hUnit, hInventory, (DWORD *)&hItem, bLoc);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	fSetComplete = ITEMSTestSetComplete(hUnit, hItem);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2790
	D2ASSERT(hRemove);
	D2ASSERT(hItem == hRemove);
	INVENTORYClearLocSlot(hInventory, bLoc);
	if (ITEMSGetType(hRemove) == 19)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, NULL);
#line 2798
	if (fFlag20)
		ITEMSDataSetFlags(hItem, 32, 1);
	else
		INVENTORYSetCursorItem(hInventory, hItem);
	ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
	ITEMSModeRefreshItems(ptGame, hUnit, 0);
	hItem->dwFlags0 &= ~2;
	UnitSetMode(hItem, 4);
	ITEMSDataSetCmdFlags(hItem, 16, 1);
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		ITEMSDataSetFlags(hItem, 1, 1);
#line 2814
	if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hItem, 16384, 0);
	INVENTORYAddDeltaNode(hInventory, hItem);
	UnitSetChanged(hUnit, 1);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hItem, FALSE);
	ITEMSModeUpdateWeaponSkills(hUnit);
	ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
	return TRUE;
}

BOOL __fastcall ITEMSModeSwapBodyItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult)
{
	UNIT *hItem;
	BYTE dwLocIndex;
	INVENTORY *hInventory;
	UNIT *hWeapon;
	UNIT *hBodyItem;
	UNIT *hRemove;
	BOOL fSetComplete;

#line 2839
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	if (bLoc >= 11)
		return FALSE;
	*pnResult = 0;
#line 2848
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 4)
	{
		*pnResult = 0;
		return FALSE;
	}
	dwLocIndex = bLoc;
	if (INVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, fNoFitTest) != 5)
	{
		*pnResult = 0;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	hWeapon = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
	if (hWeapon)
		UnitSetPlayerWeaponId(hUnit, hWeapon);
	hBodyItem = (UNIT *)INVENTORYGetLocSlot(hInventory, dwLocIndex);
	INVENTORYGetEquipField(hUnit, hInventory, (DWORD *)&hBodyItem, dwLocIndex);
	if (hBodyItem->dwMode != 1)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hBodyItem, hUnit, FALSE, TRUE);
	if (!fNoFitTest && !ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hBodyItem, hUnit, FALSE);
		SUnitSetEvent(hUnit, 19, NULL);
		return FALSE;
	}
	if (ITEMSGetType(hItem) == 19)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, hItem);
	fSetComplete = ITEMSTestSetComplete(hUnit, hBodyItem);
	INVENTORYOfferRemoveDelta(hInventory, hBodyItem);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBodyItem);
#line 2910
	D2ASSERT(hRemove);
	D2ASSERT(hBodyItem == hRemove);
	INVENTORYClearLocSlot(hInventory, dwLocIndex);
	INVENTORYSetCursorItem(hInventory, hBodyItem);
	hBodyItem->dwFlags0 &= ~2;
	UnitSetMode(hBodyItem, 4);
	ITEMSDataSetFlags(hBodyItem, 128, 1);
	ITEMSDataSetCmdFlags(hBodyItem, 32, 1);
	ITEMSDataSetFlags(hBodyItem, 1, 1);
	if (ITEMSDataTestFlagsDebug(hBodyItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hBodyItem, 16384, 0);
	INVENTORYAddDeltaNode(hInventory, hBodyItem);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hBodyItem, FALSE);
	if (INVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (INVENTORYAddItem(hInventory, hItem, 3))
		{
			ITEMSSetCategory(hItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, 1);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetFlags(hItem, 64, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
			ITEMSDataSetCmdFlags(hItem, 32, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
#line 2946
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
			return TRUE;
		}
		*pnResult = 1;
		return FALSE;
	}
	*pnResult = 1;
	return FALSE;
}

BOOL __fastcall ITEMSModeEquipTwoHands(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, int *pnResult)
{
	UNIT *hItem;
	DWORD dwLocIndex;
	DWORD dwRecord;
	INVENTORY *hInventory;
	UNIT *hOpposite;
	DWORD dwOther;
	UNIT *hRemove;
	UNIT *hSelected;
	BOOL fSetComplete;

#line 2984
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
		return FALSE;
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 4)
		return FALSE;
	dwLocIndex = bLoc;
	if (INVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, 0) != 7)
		return FALSE;
	if (!ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
		return FALSE;
#line 3024
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	dwRecord = UnitGetInvRecordIndex(hUnit, 0, ptGame->fExpansion);
	hInventory = hUnit->ptInventory;
	if (bLoc == 5)
	{
		hOpposite = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
		dwOther = 4;
	}
	else
	{
		hOpposite = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
		dwOther = 5;
	}
	if (!INVENTORYTestSlotFits(hInventory, hItem, dwOther, dwRecord))
	{
		PlrModeLogHack("ITEMSDoubleSwapBody failed INVENTORYTestDoubleItemSwap", D2_THIS_FILE, __LINE__);
		*pnResult = 1;
		return FALSE;
	}
	D2ASSERT(hOpposite);
	if (hOpposite->dwMode != 1)
	{
#line 3045
		PlrModeLogHack("ITEMSDoubleSwapBody Opposite item not on body", D2_THIS_FILE, __LINE__);
		*pnResult = 1;
		return FALSE;
	}
	fSetComplete = ITEMSTestSetComplete(hUnit, hOpposite);
	INVENTORYOfferRemoveDelta(hInventory, hOpposite);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hOpposite);
#line 3053
	D2ASSERT(hRemove);
	D2ASSERT(hOpposite == hRemove);
	INVENTORYClearLocSlot(hInventory, dwOther);
	ITEMSModeRemoveEffects(ptGame, hRemove, hUnit, FALSE, TRUE);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hOpposite, FALSE);
#line 3062
	if (INVENTORYPlaceItem(hInventory, hRemove, dwRecord, 0, 0, D2_THIS_FILE, __LINE__))
	{
		if (INVENTORYAddItem(hInventory, hRemove, 1))
		{
			ITEMSDataSetPage(hRemove, 0);
			hRemove->dwFlags0 &= ~2;
			INVENTORYSetCursorItem(hInventory, 0);
			UnitSetMode(hRemove, 0);
#line 3067
			if (ITEMSModeHasContents(hRemove, D2_THIS_FILE, __LINE__))
				ITEMSDataSetFlags(hRemove, 1, 1);
#line 3072
			if (ITEMSDataTestFlagsDebug(hRemove, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hRemove, 16384, 0);
			ITEMSDataSetCmdFlags(hRemove, 16384, 1);
			ITEMSDataSetFlags(hRemove, 1, 1);
			INVENTORYAddDeltaNode(hInventory, hRemove);
		}
		else
		{
#line 3079
			PlrModeLogHack("ITEMSDoubleSwapBody Could not add item to grid", D2_THIS_FILE, __LINE__);
			*pnResult = 1;
			return FALSE;
		}
	}
	hSelected = (UNIT *)INVENTORYGetLocSlot(hInventory, dwLocIndex);
#line 3087
	D2ASSERT(hSelected);
	if (hSelected->dwMode != 1)
	{
#line 3089
		PlrModeLogHack("ITEMSDoubleSwapBody Could not add selected item to body", D2_THIS_FILE, __LINE__);
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hSelected, hUnit, FALSE, TRUE);
	if (!ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hSelected, hUnit, FALSE);
		INVENTORYSetCursorItem(hInventory, hItem);
		UnitSetMode(hItem, 4);
		ITEMSDataSetCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM, 1);
		INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
		UnitSetChanged(hUnit, 1);
		SUnitSetEvent(hUnit, 19, NULL);
		UnitSetChanged(hUnit, 1);
		return FALSE;
	}
	fSetComplete = ITEMSTestSetComplete(hUnit, hSelected);
	INVENTORYOfferRemoveDelta(hInventory, hSelected);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hSelected);
#line 3110
	D2ASSERT(hRemove);
	D2ASSERT(hSelected == hRemove);
	INVENTORYClearLocSlot(hInventory, dwLocIndex);
	INVENTORYSetCursorItem(hInventory, hSelected);
	hSelected->dwFlags0 &= ~2;
	UnitSetMode(hSelected, 4);
	ITEMSDataSetCmdFlags(hSelected, 16, 1);
	ITEMSDataSetFlags(hSelected, 1, 1);
	if (ITEMSDataTestFlagsDebug(hSelected, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hSelected, 16384, 0);
	INVENTORYAddDeltaNode(hInventory, hSelected);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hSelected, FALSE);
	if (INVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (INVENTORYAddItem(hInventory, hItem, 3))
		{
			ITEMSSetCategory(hItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, 1);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetFlags(hItem, 8, 1);
			ITEMSDataSetCmdFlags(hItem, 8, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
			if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
				ITEMSDataSetFlags(hItem, 1, 1);
#line 3144
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
			return TRUE;
		}
#line 3164
		PlrModeLogHack("ITEMSDoubleSwapBody Failed INVENTORYAddItem", D2_THIS_FILE, __LINE__);
		*pnResult = 1;
		return FALSE;
	}
#line 3169
	PlrModeLogHack("ITEMSDoubleSwapBody Failed INVENTORYInsertBodyLocation", D2_THIS_FILE, __LINE__);
	*pnResult = 1;
	return FALSE;
}

static BYTE sgfCubeClassFound;
static int sgnCubeClass;

struct ITEMSWITCHSLOT
{
	int nLoc;
	UNIT *hItem;
	int nNewLoc;
	int nPage;
};

BYTE __fastcall ClientsGetWeaponSwitch(CLIENT *ptClient);
void __fastcall ClientsSetWeaponSwitch(CLIENT *ptClient, BYTE bSwitch);
void __fastcall SCmdSendWeaponSwitch(CLIENT *ptClient);
void __fastcall SUnitMsgCurrentSkill(UNIT *hUnit, BOOL bLeft, WORD wSkillId, DWORD dwItemId);

static __inline BOOL ITEMSModeSkillUsable(UNIT *hUnit, SKILL *hSkill)
{
	switch (SkillsTestUsable(hUnit, hSkill))
	{
	case 2:
	case 7:
		return FALSE;
	}
	return TRUE;
}

BOOL __fastcall ITEMSModeSwitchWeapons(GAME *ptGame, UNIT *hUnit, int *pnResult)
{
	ITEMSWITCHSLOT atSlot[4] = { { 4, NULL, 11, 4 }, { 5, NULL, 12, 4 }, { 11, NULL, 4, 3 }, { 12, NULL, 5, 3 } };
	INVENTORY *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	SKILL *hSkill;
	SKILL *hLeftSkill;
	SKILL *hRightSkill;
	CLIENT *hClient;
	int nLeftSkill;
	int nLeftItemId;
	int nRightSkill;
	int nRightItemId;
	int nSkill;
	int nItemId;
	int i;

#line 3214
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3220
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hInventory = hUnit->ptInventory;
	UnitTakePlayerSwapLeftSkill(hUnit, (DWORD *)&nLeftSkill, &nLeftItemId);
	UnitTakePlayerSwapRightSkill(hUnit, (DWORD *)&nRightSkill, &nRightItemId);
	UnitSyncPlayerSwapRightSkill(hUnit);
	UnitSyncPlayerSwapLeftSkill(hUnit);
	for (i = 0; i < 4; i++)
	{
		atSlot[i].hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, atSlot[i].nLoc);
		if (atSlot[i].hItem)
		{
			INVENTORYGetEquipField(hUnit, hInventory, (DWORD *)&atSlot[i].hItem, atSlot[i].nLoc);
			if (atSlot[i].hItem->dwMode != 1)
			{
				*pnResult = 1;
				return FALSE;
			}
		}
	}
	if (atSlot[0].hItem)
		ITEMSModeRemoveEffects(ptGame, atSlot[0].hItem, hUnit, FALSE, TRUE);
	if (atSlot[1].hItem)
		ITEMSModeRemoveEffects(ptGame, atSlot[1].hItem, hUnit, FALSE, TRUE);
	for (i = 0; i < 4; i++)
	{
		if (!atSlot[i].hItem)
			continue;
		if (i < 2)
			INVENTORYOfferRemoveDelta(hInventory, atSlot[i].hItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, atSlot[i].hItem);
		if (!hRemove || hRemove != atSlot[i].hItem)
		{
			*pnResult = 1;
			return FALSE;
		}
		INVENTORYClearLocSlot(hInventory, atSlot[i].nLoc);
		ITEMSDataSetPage(hRemove, 255);
		ITEMSDataSetCmdFlags(hRemove, 2097152, 1);
		ITEMSDataSetFlags(hRemove, 1, 1);
#line 3275
		if (ITEMSDataTestFlagsDebug(hRemove, 16384, __LINE__, D2_THIS_FILE))
			ITEMSDataSetFlags(hRemove, 16384, 0);
		INVENTORYAddDeltaNode(hInventory, hRemove);
	}
	for (i = 0; i < 4; i++)
	{
		hItem = atSlot[i].hItem;
		if (!hItem)
			continue;
		if (!INVENTORYSetLocSlot(hInventory, hItem, atSlot[i].nNewLoc))
		{
			*pnResult = 1;
			return FALSE;
		}
		if (!INVENTORYAddItem(hInventory, hItem, atSlot[i].nPage))
		{
			*pnResult = 1;
			return FALSE;
		}
		ITEMSSetCategory(hItem, atSlot[i].nNewLoc);
		if (atSlot[i].nNewLoc == 4 || atSlot[i].nNewLoc == 5)
		{
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			ITEMSDataSetFlags(hItem, 64, 1);
		}
		else
			ITEMSDataSetFlags(hItem, 128, 1);
		hItem->dwFlags0 &= ~2;
		UnitSetMode(hItem, 1);
		ITEMSDataSetFlags(hItem, 1, 1);
		ITEMSDataSetCmdFlags(hItem, 2097152, 1);
		ITEMSDataSetFlags(hItem, 1, 1);
		if (i < 2)
			ITEMSModeUpdateWeaponSkills(hUnit);
	}
	ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
	ITEMSModeRefreshItems(ptGame, hUnit, 1);
	hLeftSkill = (SKILL *)SkillsFindByKey(hUnit, nLeftSkill, nLeftItemId);
	hRightSkill = (SKILL *)SkillsFindByKey(hUnit, nRightSkill, nRightItemId);
#line 3331
	hClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	D2ASSERT(hClient);
	ClientsSetWeaponSwitch(hClient, !ClientsGetWeaponSwitch(hClient));
#line 3336
	SCmdSendWeaponSwitch(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__));
	if (hLeftSkill && ITEMSModeSkillUsable(hUnit, hLeftSkill))
	{
		SkillsSetCurrent(hUnit, TRUE, nLeftSkill, nLeftItemId);
		SUnitMsgCurrentSkill(hUnit, TRUE, nLeftSkill, nLeftItemId);
	}
	else
	{
		hSkill = (SKILL *)UnitGetLeftSkill(hUnit);
		if (hSkill)
		{
			nSkill = SkillsGetNodeType(hSkill);
			nItemId = SkillsGetNodeItemId(hSkill);
		}
		else
		{
			nSkill = 0;
			nItemId = -1;
		}
		SUnitMsgCurrentSkill(hUnit, TRUE, nSkill, nItemId);
	}
	if (hRightSkill && ITEMSModeSkillUsable(hUnit, hRightSkill))
	{
		SkillsSetCurrent(hUnit, FALSE, nRightSkill, nRightItemId);
		SUnitMsgCurrentSkill(hUnit, FALSE, nRightSkill, nRightItemId);
	}
	else
	{
		hSkill = (SKILL *)UnitGetRightSkill(hUnit);
		if (hSkill)
		{
			nSkill = SkillsGetNodeType(hSkill);
			nItemId = SkillsGetNodeItemId(hSkill);
		}
		else
		{
			nSkill = 0;
			nItemId = -1;
		}
		SUnitMsgCurrentSkill(hUnit, FALSE, nSkill, nItemId);
	}
	return TRUE;
}

BOOL __fastcall ITEMSModeSwapGridItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwGridItemId, int nX, int nY, int *pnResult)
{
	UNIT *hItem;
	UNIT *hGridItem;
	UNIT *hRemove;
	BYTE bPage;
	INVENTORY *hInventory;

	DWORD dwX;
	DWORD dwY;

#line 3376
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3382
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4)
		return FALSE;
	hGridItem = SUnitFind(ptGame, UNIT_ITEM, dwGridItemId);
	if (!hGridItem || hGridItem->eType != UNIT_ITEM)
		return FALSE;
	bPage = ITEMSDataGetPage(hGridItem);
	if (bPage == 3)
	{
		if (!sgfCubeClassFound)
		{
			if (!ItemTblsFindItemByCode(544763746, &sgnCubeClass))
				return FALSE;
			sgfCubeClassFound = TRUE;
		}
		if (hItem->dwClassId == (DWORD)sgnCubeClass)
			return FALSE;
	}
	else if (bPage == 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hGridItem->dwMode != 0)
		return FALSE;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
#line 3458
	D2ASSERT(hRemove);
	D2ASSERT(hGridItem == hRemove);
	if (ITEMSTestCharmActive(hGridItem, hUnit))
		ITEMSModeRemoveEffects(ptGame, hGridItem, hUnit, FALSE, TRUE);

#line 3464
	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitGetX(hGridItem), UnitGetY(hGridItem), UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion), 0, bPage);
	ITEMSDataSetPage(hGridItem, 255);
	INVENTORYSetCursorItem(hInventory, hGridItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hGridItem, FALSE);
	ITEMSDataSetSwapPage(hGridItem, bPage);
	hGridItem->dwFlags0 &= ~2;
	UnitSetMode(hGridItem, 4);
	ITEMSDataSetCmdFlags(hGridItem, 262144, 1);
#line 3472
	if (ITEMSModeHasContents(hGridItem, D2_THIS_FILE, __LINE__))
		ITEMSDataSetFlags(hGridItem, 1, 1);
#line 3477
	if (ITEMSDataTestFlagsDebug(hGridItem, 16384, __LINE__, D2_THIS_FILE))
#line 3474
		ITEMSDataSetFlags(hGridItem, 16384, 0);
	INVENTORYAddDeltaNode(hInventory, hGridItem);
	if (INVENTORYPlaceItemAt(hInventory, hItem, nX, nY, UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion), 0, bPage))
	{
		ITEMSDataSetSwapPage(hItem, 0);
		ITEMSDataSetPage(hItem, bPage);
		UnitSetX(hItem, nX);
		UnitSetY(hItem, nY);
		if (INVENTORYAddItem(hInventory, hItem, 1))
		{
			hItem->dwFlags0 &= ~2;
			if (hUnit->eType == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			if (ITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			UnitSetMode(hItem, 0);
			if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
				ITEMSDataSetFlags(hItem, 1, 1);
#line 3516
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			ITEMSDataSetCmdFlags(hItem, 262144, 1);
			INVENTORYAddDeltaNode(hInventory, hItem);
			if (bPage == 2)
				PlrTradeAddItem(ptGame, hUnit, hItem);
			UnitSetChanged(hUnit, 1);
			if (ITEMSTestCharmActive(hGridItem, hUnit))
				ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
			return TRUE;
		}
		*pnResult = 1;
		return FALSE;
	}
	*pnResult = 1;
	return FALSE;
}

void __fastcall ITEMSModeRemoveGridItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fSend)
{
	INVENTORY *hInventory;
	UNIT *hRemove;
	BYTE bPage;
	DWORD dwRecord;
	DWORD dwX;
	DWORD dwY;

#line 3552
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	hItem->dwFlags0 &= ~2;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 3559
	D2ASSERT(hRemove);
	D2ASSERT(hItem == hRemove);
	bPage = ITEMSDataGetPage(hItem);
	dwRecord = UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);

	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitGetX(hItem), UnitGetY(hItem), dwRecord, 0, bPage);
	ITEMSDataSetPage(hItem, 255);
	if (fSend)
		SUnitMsgSendRemove(hItem, SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__));
	ITEMSFree(ptGame, hItem);
}

void __fastcall ITEMSModeUseUpBeltItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	CLIENT *ptClient;
	DWORD dwFlags;

#line 3589
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendItemFromBelt(ptClient, hUnit, hItem, dwFlags);
	ITEMSModeFreeBeltItem(ptGame, hUnit, hItem);
}

static int __fastcall ITEMSModeGetTomeSkill(UNIT *hItem)
{
	BOOKSTXT *pSuffix;
	int nSkill;

	nSkill = -1;
	if (ITEMSIsA(hItem, 18))
	{
		pSuffix = (BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 3605
		D2ASSERT(pSuffix);
		nSkill = pSuffix->skillbookoffset;
	}
	else if (ITEMSIsA(hItem, 22))
	{
		pSuffix = (BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 3612
		D2ASSERT(pSuffix);
		nSkill = pSuffix->skillscrolloffset;
	}
	return nSkill;
}

#define ITEMSModeIsEmptyTome(hItem) \
	(ITEMSGetType(hItem) == 18 && StatsUnitGetValue(hItem, STAT_QUANTITY) <= 0)

#define ITEMSModeSendUseFailed(hUnit, hTarget) \
	SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)(hTarget)->eType, (hTarget)->dwId)

static __inline void ITEMSModeUseItemRemove(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	CLIENT *ptClient;
	DWORD dwFlags;

#line 3577
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
	ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
}

static void __fastcall ITEMSModeUseBookCharge(UNIT *hUnit, int nSkill)
{
	SKILL *hSkill;
	int nCount;
	SKILL *hRightSkill;
	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, -1);
	if (hSkill)
	{
	nCount = SkillsGetNodeCount(hSkill);
	nCount--;
	if (nCount <= 0)
	{
		hRightSkill = (SKILL *)UnitGetRightSkill(hUnit);
		if (hRightSkill == hSkill)
			SkillsSetCurrent(hUnit, FALSE, SKILL_ATTACK, -1);
		nCount = 0;
	}
	SkillsSetNodeCount(hSkill, nCount);
#line 3635
	SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount); }
	else
		D2ASSERT(0);
}

BOOL __fastcall ITEMSModeUseItemOnItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwTargetId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hTarget;
	DWORD dwTargetMode;
	int nQuantity;
	int nSkill;
	CLIENT *ptClient;
	INVENTORY *hInventory;

#line 3648
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	hTarget = SUnitFind(ptGame, UNIT_ITEM, dwTargetId);
	*pnResult = 0;
	if (!hTarget)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (!hItem || hItem == hTarget)
	{
#line 3662
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hTarget->eType != UNIT_ITEM)
		return FALSE;
	hInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	dwTargetMode = hTarget->dwMode;
	if (hItem->dwMode != 0 && hItem->dwMode != 1)
	{
		if (dwTargetMode == ITEM_MODE_INVBELT)
		{
#line 3699
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
			ITEMSModeUseUpBeltItem(ptGame, hUnit, hTarget);
		}
		else if (dwTargetMode == 0)
		{
			if (ITEMSGetType(hTarget) == 18)
			{
				nQuantity = (DWORD)StatsUnitGetValue(hTarget, STAT_QUANTITY) - 1;
#line 3704
				D2ASSERT(nQuantity >= 0);
				StatsUnitSetValue(hTarget, STAT_QUANTITY, nQuantity);
				SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STAT_QUANTITY, nQuantity);
			}
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
		return FALSE;
	}
#line 3714
	if (ITEMSModeIsEmptyTome(hTarget))
	{
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		ITEMSModeSendUseFailed(hUnit, hTarget);
		return FALSE;
	}
	if (SkillsItemUseSpell(ptGame, hUnit, hTarget, hItem, 0, 0))
	{
		if (dwTargetMode == ITEM_MODE_INVBELT)
		{
			nSkill = ITEMSModeGetTomeSkill(hTarget);
			if (nSkill != -1)
			{
				ITEMSModeUseBookCharge(hUnit, nSkill);
				ITEMSModeUseUpBeltItem(ptGame, hUnit, hTarget);
			}
			else
				ITEMSModeSendUseFailed(hUnit, hTarget);
#line 3733
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		}
		else if (dwTargetMode == 0)
		{
			DWORD dwFlags;
			BOOL fUsedUp;

			fUsedUp = TRUE;
			if (ITEMSGetType(hTarget) == 18)
			{
				nSkill = ITEMSModeGetTomeSkill(hTarget);
				if (nSkill != -1 && StatsUnitGetValue(hTarget, STAT_QUANTITY) > 0)
				{
					StatsUnitAddValue(hTarget, STAT_QUANTITY, -1);
					nQuantity = StatsUnitGetValue(hTarget, STAT_QUANTITY);
#line 3741
					SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STAT_QUANTITY, nQuantity);
					ITEMSModeUseBookCharge(hUnit, nSkill);
					fUsedUp = FALSE;
				}
			}
			else
			{
				nSkill = ITEMSModeGetTomeSkill(hTarget);
				if (nSkill != -1)
					ITEMSModeUseBookCharge(hUnit, nSkill);
			}
			if (fUsedUp)
				ITEMSModeUseItemRemove(ptGame, hUnit, hTarget);
			else
				ITEMSModeSendUseFailed(hUnit, hTarget);
#line 3757
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
	}
	return TRUE;
}

#define ITEMSModeSpendSkillCharge(hUnit, nSkill) \
	{ \
		SKILL *hSkill; \
		int nCount; \
		hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, -1); \
		if (hSkill) \
		{ \
			nCount = SkillsGetNodeCount(hSkill) - 1; \
			if (nCount <= 0) \
			{ \
				if ((SKILL *)UnitGetRightSkill(hUnit) == hSkill) \
					SkillsSetCurrent(hUnit, FALSE, SKILL_ATTACK, -1); \
				nCount = 0; \
			} \
			SkillsSetNodeCount(hSkill, nCount); \
			SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount); \
		} \
	}

BOOL __fastcall ITEMSModeUseItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwX, DWORD dwY, int *pnResult)
{
	INVENTORY *pInventory;
	UNIT *hItem;
	int nSkill;
	GAMEITEMSTXT *ptItemStats;
	QUESTBITARRAY *ptQuest;

#line 3771
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3777
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	pInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(pInventory))
		return FALSE;
	if (hItem->dwMode != 0 || !ITEMSGetTypeUseable(hItem))
	{
		*pnResult = 1;
		return FALSE;
	}
	if (ITEMSModeIsEmptyTome(hItem))
		return FALSE;
	if (PlrTradeIsTrading(ptGame, hUnit))
		return FALSE;
	if (SkillsItemUseSpell(ptGame, hUnit, hItem, hItem, dwX, dwY))
	{
		if (ITEMSGetType(hItem) == 18)
		{
			nSkill = ITEMSModeGetTomeSkill(hItem);
			if (nSkill != -1 && StatsUnitGetValue(hItem, STAT_QUANTITY) > 0)
			{
				StatsUnitAddValue(hItem, STAT_QUANTITY, -1);
#line 3819
				SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STAT_QUANTITY, StatsUnitGetValue(hItem, STAT_QUANTITY));
				SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)hItem->eType, hItem->dwId);
				ITEMSModeUseBookCharge(hUnit, nSkill);
				return TRUE;
			}
		}
		else
		{
			nSkill = ITEMSModeGetTomeSkill(hItem);
			if (nSkill != -1)
#line 3839
				ITEMSModeSpendSkillCharge(hUnit, nSkill);
#line 3842
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		return TRUE;
	}
	ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	ptQuest = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (ptItemStats->code == 544437089)
	{
#line 3854
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		if (StepTestGridBit(ptQuest, 9, 5))
		{
			QuestRecordClearBit(ptQuest, 9, 5);
			StatsUnitAddValue(hUnit, 5, 1);
			QuestsSendFlag(hUnit, 8);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		else
			SUnitSetEvent(hUnit, 18, hUnit);
		return TRUE;
	}
	if (ptItemStats->code == 544897400)
	{
#line 3870
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		if (StepTestGridBit(ptQuest, 20, 5))
		{
			QuestRecordClearBit(ptQuest, 20, 5);
			StatsUnitAddValue(hUnit, 7, 5120);
			StatsUnitAddValue(hUnit, 6, 5120);
			QuestsSendFlag(hUnit, 18);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		else
			SUnitSetEvent(hUnit, 18, hUnit);
		return TRUE;
	}
	if (ptItemStats->code == 540177012)
	{
#line 3889
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		if (StepTestGridBit(ptQuest, 37, 8) && !StepTestGridBit(ptQuest, 37, 7))
		{
			QuestRecordSetBit(ptQuest, 37, 7);
			A5Q3AddResistBonus(ptGame, hUnit);
			QuestsSendFlag(hUnit, 33);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		else
			SUnitSetEvent(hUnit, 18, hUnit);
		return TRUE;
	}
	return FALSE;
}

extern BOOL ITEMSModeStackOnto(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget);
__inline BOOL ITEMSModeStackOnto(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget)
{
	INVENTORY *hInventory;
	int nSrcValue;
	int nDstValue;
	int nMaxStack;
	int nQuantity;
	int nDurability;

	hInventory = hUnit->ptInventory;
	nSrcValue = StatsUnitGetValue(hItem, STAT_QUANTITY);
#line 3959
	D2ASSERT(nSrcValue >= 0);
	nDstValue = StatsUnitGetValue(hTarget, STAT_QUANTITY);
	D2ASSERT(nDstValue >= 0);
	nMaxStack = ITEMSGetTypeMaxStack(hTarget);
	D2ASSERT(nMaxStack >= 0);
	if (nDstValue + nSrcValue > nMaxStack)
	{
		StatsUnitSetValue(hTarget, STAT_QUANTITY, nMaxStack);
#line 3969
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STAT_QUANTITY, nMaxStack);
		nQuantity = nDstValue - nMaxStack + nSrcValue;
#line 3972
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
#line 3975
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STAT_QUANTITY, nQuantity);
		if (ITEMSGetType(hItem) == 18)
			if (ITEMSGetType(hTarget) == 18)
				ITEMSModeAddBookCharges(hUnit, hTarget, ITEMSGetTypeMaxStack(hTarget) - nDstValue);
		return TRUE;
	}
	nQuantity = nDstValue + nSrcValue;
	if (ITEMSTestTypeHasDurability(hItem))
	{
		nDurability = StatsUnitGetValue(hItem, 72);
		if (nDurability < StatsUnitGetValue(hTarget, 72))
		{
			StatsUnitSetValue(hTarget, 72, nDurability);
#line 3996
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, 72, nDurability);
		}
	}
#line 4002
	D2ASSERT(nQuantity >= 0);
	StatsUnitSetValue(hTarget, STAT_QUANTITY, nQuantity);
#line 4005
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STAT_QUANTITY, nQuantity);
	if (ITEMSGetType(hItem) == 18)
		if (ITEMSGetType(hTarget) == 18)
			ITEMSModeAddBookCharges(hUnit, hTarget, nSrcValue);
	INVENTORYSetCursorItem(hInventory, 0);
#line 4016
	SCmdSendCursorCleared(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit);
	ITEMSFree(ptGame, hItem);
	return FALSE;
}

BOOL __fastcall ITEMSModeStackCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwTargetId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hTarget;

#line 4030
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 4036
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	if (dwItemId == dwTargetId)
	{
		*pnResult = 1;
		return FALSE;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	hTarget = SUnitFind(ptGame, UNIT_ITEM, dwTargetId);
	if (!hTarget)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hTarget->eType != UNIT_ITEM)
		return FALSE;
	if (ITEMSDataGetPage(hTarget) == 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (!ITEMSTestCanStack(hItem, hTarget))
		return FALSE;
	if (hItem->dwClassId == hTarget->dwClassId)
	{
		if (ITEMSTestCanStack(hItem, hTarget) && ITEMSModeStackOnto(ptGame, hUnit, hItem, hTarget))
			ITEMSDataSetFlags(hTarget, 8, 1);
		ITEMSDataSetCmdFlags(hTarget, 256, 1);
		INVENTORYAddDeltaNode(hUnit->ptInventory, hTarget);
		UnitSetChanged(hUnit, 1);
	}
	return TRUE;
}

BOOL __fastcall ITEMSModeNone(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwResult)
{
	return FALSE;
}

BOOL __fastcall ITEMSModePutInBelt(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwSlot, BOOL fAnywhere, int *pnResult)
{
	UNIT *hItem;
	INVENTORY *hInventory;

#line 4174
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 4180
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (!ITEMSGetTypeBelt(hItem))
		goto fail;
	hInventory = hUnit->ptInventory;
	if (fAnywhere)
	{
		if (!INVENTORYAddBeltItem(hInventory, hItem))
			goto fail;
	}
	else
	{
		BYTE bInvWidth;
		BYTE bInvHeight;
#line 4213
		ITEMSGetTypeInvWidthHeight(hItem, &bInvWidth, &bInvHeight, D2_THIS_FILE, __LINE__);
		if (!INVENTORYPlaceBeltItem(hInventory, hItem, dwSlot))
			goto fail;
		ITEMSDataSetPage(hItem, 255);
	}
	if (INVENTORYAddItem(hInventory, hItem, 2))
	{
		INVENTORYSetCursorItem(hInventory, 0);
		if (hUnit->eType == UNIT_PLAYER)
			ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
		hItem->dwFlags0 &= ~2;
		if (ITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		UnitSetMode(hItem, ITEM_MODE_INVBELT);
		ITEMSDataSetPage(hItem, 255);
		ITEMSDataSetCmdFlags(hItem, 1024, 1);
		UnitSetChanged(hUnit, 1);
		INVENTORYAddDeltaNode(hInventory, hItem);
		return TRUE;
	}
	*pnResult = 1;
fail:
	return FALSE;
}

BOOL __fastcall ITEMSModeTakeFromBelt(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	INVENTORY *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD nSlot;

#line 4252
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 4258
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != ITEM_MODE_INVBELT)
	{
		*pnResult = 1;
		return FALSE;
	}
#line 4288
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 4291
	D2ASSERT(hRemove);
	D2ASSERT(hItem == hRemove);
	nSlot = UnitGetX(hItem);
	INVENTORYClearBeltSlot(hInventory, nSlot);
	INVENTORYSetCursorItem(hInventory, hItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
	hItem->dwFlags0 &= ~2;
	if (ITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
	UnitSetMode(hItem, 4);
	ITEMSDataSetCmdFlags(hItem, 2048, 1);
	UnitSetChanged(hUnit, 1);
	INVENTORYAddDeltaNode(hInventory, hItem);
	if (ITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	ITEMSModeBeltShiftDown(ptGame, hUnit, nSlot);
	return TRUE;
}

BOOL __fastcall ITEMSModeSwapBeltItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwBeltItemId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hBeltItem;
	UNIT *hRemove;
	INVENTORY *hInventory;

#line 4326
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 4332
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4 || !ITEMSGetTypeBelt(hItem))
		return FALSE;
	hBeltItem = SUnitFind(ptGame, UNIT_ITEM, dwBeltItemId);
	if (!hBeltItem || hBeltItem->eType != UNIT_ITEM)
		return FALSE;
	if (hBeltItem->dwMode != ITEM_MODE_INVBELT)
	{
		*pnResult = 1;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBeltItem);
#line 4372
	D2ASSERT(hRemove);
	D2ASSERT(hBeltItem == hRemove);
	INVENTORYClearBeltSlot(hInventory, UnitGetX(hBeltItem));
	INVENTORYSetCursorItem(hInventory, hBeltItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hBeltItem, FALSE);
	hBeltItem->dwFlags0 &= ~2;
	if (ITEMSGetType(hBeltItem) == 13)
		ITEMSModeRemoveEffects(ptGame, hBeltItem, hUnit, FALSE, TRUE);
	UnitSetMode(hBeltItem, 4);
	ITEMSDataSetCmdFlags(hBeltItem, 4096, 1);
	INVENTORYAddDeltaNode(hInventory, hBeltItem);
	if (INVENTORYPlaceBeltItem(hInventory, hItem, UnitGetX(hBeltItem)))
	{
		UnitSetX(hItem, UnitGetX(hBeltItem));
		UnitSetY(hItem, 0);
		if (INVENTORYAddItem(hInventory, hItem, 2))
		{
			if (hUnit->eType == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			hItem->dwFlags0 &= ~2;
			if (ITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			UnitSetMode(hItem, ITEM_MODE_INVBELT);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetCmdFlags(hItem, 4096, 1);
			INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
			return TRUE;
		}
#line 4403
		D2ASSERT(0);
	}
#line 4407
	D2ASSERT(0);
	return FALSE;
}

__inline void __fastcall ITEMSModeFreeBeltItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;
	UNIT *hRemove;

	hItem->dwFlags0 &= ~2;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 4424
	D2ASSERT(hRemove);
	D2ASSERT(hItem == hRemove);
	INVENTORYClearBeltSlot(hInventory, UnitGetX(hItem));
	ITEMSFree(ptGame, hItem);
}

void __fastcall ITEMSModeBeltShiftDown(GAME *ptGame, UNIT *hUnit, DWORD dwSlot)
{
	INVENTORY *hInventory;
	int nColumn;
	int nRow;
	int nIndex;
	int nTo;
	int nToIndex;
	UNIT *hItem;

	hInventory = hUnit->ptInventory;
	nColumn = dwSlot & 3;
	nTo = 0;
	nRow = 0;
	nIndex = nColumn;
	nToIndex = nColumn;
	while (nRow < 4)
	{
		hItem = (UNIT *)INVENTORYGetBeltSlot(hInventory, nIndex);
		if (hItem)
		{
			if (nTo != nRow)
			{
				INVENTORYPlaceBeltItem(hInventory, hItem, nToIndex);
				ITEMSDataSetFlags(hItem, 1024, 1);
				ITEMSDataSetFlags(hItem, 1, 1);
#line 4462
				if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
					ITEMSDataSetFlags(hItem, 16384, 0);
				UnitSetChanged(hUnit, 1);
				INVENTORYAddDeltaNode(hInventory, hItem);
				INVENTORYClearBeltSlot(hInventory, nIndex);
			}
			nTo++;
			nToIndex += 4;
		}
		nIndex += 4;
		nRow++;
	}
}

BOOL __fastcall ITEMSModeUseBeltItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwX, DWORD dwY, int *pnResult, BOOL fToMerc)
{
	INVENTORY *pInventory;
	UNIT *hItem;
	UNIT *hTarget;
	UNIT *hPet;
	int nSkill;
	DWORD dwSlot;

#line 4515
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 4521
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	pInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(pInventory))
		return FALSE;
	if (hItem->dwMode != ITEM_MODE_INVBELT || !ITEMSGetTypeUseable(hItem))
	{
		*pnResult = 1;
		return FALSE;
	}
	if (PlrTradeIsTrading(ptGame, hUnit))
		return FALSE;
	hTarget = hUnit;
	if (fToMerc && hUnit->eType == UNIT_PLAYER && ptGame->fExpansion && (ITEMSIsA(hItem, 76) || ITEMSIsA(hItem, 81) || ITEMSIsA(hItem, 80)))
	{
		hPet = PlayerPetsFind(ptGame, hUnit, 7, FALSE);
		if (hPet)
			hTarget = hPet;
	}
	if (!SkillsItemUseSpell(ptGame, hTarget, hItem, hItem, dwX, dwY))
		return FALSE;
	nSkill = ITEMSModeGetTomeSkill(hItem);
	if (nSkill != -1)
#line 4581
		ITEMSModeSpendSkillCharge(hUnit, nSkill);
#line 4584
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	dwSlot = UnitGetX(hItem);
	ITEMSModeUseUpBeltItem(ptGame, hUnit, hItem);
	ITEMSModeBeltShiftDown(ptGame, hUnit, dwSlot);
	return TRUE;
}

void __fastcall ITEMSModeMarkHandItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;

	hInventory = hUnit->ptInventory;
#line 4601
	if (ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE) || !hInventory)
		return;
#line 4604
	D2ASSERT(!ITEMSDataTestCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM));
	ITEMSModeIdentifyItem(ptGame, hItem, hUnit);
	ITEMSDataSetFlags(hItem, 1, 1);
#line 4610
	if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hItem, 16384, 0);
	INVENTORYAddDeltaNode(hInventory, hItem);
	UnitSetChanged(hUnit, 1);
	SUnitSetEvent(hUnit, 6, hUnit);
}

BOOL __fastcall ITEMSModeFreeCursorItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;
	CLIENT *ptClient;
	DWORD dwFlags;

	hInventory = hUnit->ptInventory;
	if (!hItem || (UNIT *)INVENTORYGetCursorItem(hInventory) != hItem)
		return FALSE;
#line 4627
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendCursorCleared(ptClient, hUnit);
	INVENTORYSetCursorItem(hInventory, 0);
	ITEMSFree(ptGame, hItem);
	return TRUE;
}

struct RUNESTXT
{
	char name[64];
	char rune_name[64];
	BYTE complete;
	BYTE server;
	BYTE unobserved_82[150];
};
struct RUNEWORDSTBLDESC
{
	int nSize;
	RUNESTXT *ptRunes;
};

BOOL __fastcall ITEMSModeSocketGem(GAME *ptGame, UNIT *hUnit, DWORD dwGemId, DWORD dwItemId, int *pnResult, BOOL fSend, BOOL fClearCursor, BOOL fCheckMode)
{
	UNIT *hGem;
	UNIT *hItem;
	INVENTORY *hInventory;

#line 4642
	D2ASSERT(ptGame);
	*pnResult = 0;
	if (hUnit)
#line 4648
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hGem = SUnitFind(ptGame, UNIT_ITEM, dwGemId);
	if (!hGem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hGem->eType != UNIT_ITEM)
		return FALSE;
	if (hGem->dwMode == 4)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		if (!hItem)
		{
			*pnResult = 1;
			return FALSE;
		}
		if (hItem->eType != UNIT_ITEM)
			return FALSE;
#line 4691
		if (!ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE))
			return FALSE;
		if (fCheckMode && hItem->dwMode != 0 && hItem->dwMode != 1)
			return FALSE;
		if (hGem->eType != UNIT_ITEM || hItem->eType != UNIT_ITEM)
			return FALSE;
		if (!ITEMSIsGem(hGem))
			return FALSE;
#line 4703
		if (!ITEMSDataTestFlagsDebug(hGem, 16, __LINE__, D2_THIS_FILE))
			return FALSE;
#line 4704
		if (!ITEMSDataTestFlagsDebug(hItem, 2048, __LINE__, D2_THIS_FILE))
			return FALSE;
		if (!ITEMSGetTypeHasInv(hItem))
			return FALSE;
		hInventory = hItem->ptInventory;
#line 4711
		D2ASSERT(hInventory);
		if (INVENTORYGetCategoryListCount(hInventory) >= ITEMSCurGemSockets(hItem))
			return FALSE;
		if (INVENTORYAddItem(hInventory, hGem, 1))
		{
			hGem->dwFlags0 &= ~2;
			if (fClearCursor && hUnit)
				INVENTORYSetCursorItem(hUnit->ptInventory, 0);
			ITEMSModeApplyEffects(ptGame, hGem, hItem, FALSE);
			StatsUnitRebuildExport(hGem, hItem);
			UnitSetMode(hGem, 6);
			if (ITEMSGetRuneWord(hItem))
			{
				ITEMSCalculateRuneItemMods(hItem, hGem, 0);
				ITEMSStartRepair(ptGame, hItem);
				ITEMSStartReplenish(ptGame, hItem);
				ITEMSModeRefreshItems(ptGame, hUnit, 1);
				fSend = TRUE;
			}
			if (fSend)
			{
				ITEMSDataSetFlags(hItem, 1, 1);
#line 4740
				if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
					ITEMSDataSetFlags(hItem, 16384, 0);
				if (hUnit)
				{
					UnitSetChanged(hUnit, 1);
					INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
				}
			}
			return TRUE;
		}
		D2ASSERT(0);
	}
	*pnResult = 1;
	return FALSE;
}

BOOL __fastcall ITEMSModeScrollToTome(GAME *ptGame, UNIT *hUnit, DWORD dwScrollId, DWORD dwTomeId, int *pnResult)
{
	UNIT *hScroll;
	UNIT *hTome;
	INVENTORY *hInventory;
	INVENTORY *hCursorInventory;
	CLIENT *ptClient;

	GAMEROOM *hRoom;

#line 4760
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
#line 4764
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	*pnResult = 0;
	hScroll = SUnitFind(ptGame, UNIT_ITEM, dwScrollId);
	if (!hScroll)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hScroll->eType != UNIT_ITEM)
		return FALSE;
	if ((hScroll->dwMode != 3 && hScroll->dwMode != 4) || !ITEMSIsA(hScroll, 22))
	{
		*pnResult = 1;
		return FALSE;
	}
	hTome = SUnitFind(ptGame, UNIT_ITEM, dwTomeId);
	if (!hTome)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hTome->eType != UNIT_ITEM)
		return FALSE;
	if (hTome->dwMode != 0 || ITEMSGetType(hTome) != 18)
	{
		*pnResult = 1;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
#line 4811
	D2ASSERT(hInventory);

	if (ITEMSDataGetMagicSuffixAt(hScroll, 0) == ITEMSDataGetMagicSuffixAt(hTome, 0))
	{
		if (StatsUnitGetValue(hTome, STAT_QUANTITY) >= (int)ITEMSGetTypeMaxStack(hTome))
			return FALSE;
		hCursorInventory = hUnit->ptInventory;
		if ((UNIT *)INVENTORYGetCursorItem(hCursorInventory) == hScroll)
		{ DWORD dwFlags;
#line 4627
			ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, 1);
			SCmdSendCursorCleared(ptClient, hUnit);
			INVENTORYSetCursorItem(hCursorInventory, 0);
			ITEMSFree(ptGame, hScroll);
		}
		else
		{
			hRoom = (GAMEROOM *)UnitGetPathRoom(hScroll);
			if (hRoom)
			{
				DungeonRoomAddNode(hRoom, hScroll->eType, hScroll->dwId);
				UnitClearCollision(hScroll);
				UnitRoomRemoveUnit(hScroll);
			}
			hScroll->dwFlags0 &= ~2;
			ITEMSFree(ptGame, hScroll);
			INVENTORYSetCursorItem(hInventory, 0);
		}
		StatsUnitAddValue(hTome, STAT_QUANTITY, 1);

#line 4830
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTome, 1, STAT_QUANTITY, StatsUnitGetValue(hTome, STAT_QUANTITY));
		ITEMSModeAddBookCharges(hUnit, hTome, 1);
		return TRUE;
	}
	D2ASSERT(0);
	*pnResult = 1;
	return FALSE;
}

BOOL __fastcall ITEMSModePutInCube(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwCubeId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hCube;

	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
#line 4848
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	*pnResult = 0;
	hCube = SUnitFind(ptGame, UNIT_ITEM, dwCubeId);
	if (!hCube || hCube->dwMode != 0 || ITEMSGetTypeCode(hCube) != 544763746)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (PlrTradeIsTrading(ptGame, hUnit) && ITEMSDataGetPage(hCube))
	{
		SUnitSetEvent(hUnit, 18, hUnit);
		return FALSE;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 3 && hItem->dwMode != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hCube->eType != UNIT_ITEM)
		return FALSE;
	if (hCube->dwMode != 0)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSDataSetPage(hItem, 3);
#line 4913
	ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hItem->dwId, 0, 0, TRUE, TRUE, NULL);
	return TRUE;
}

BOOL __fastcall ITEMSModeEquipFromGrid(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc)
{
	UNIT *hGridItem;
	UNIT *hRemove;
	INVENTORY *hInventory;
	DWORD dwRecord;

#line 4923
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
#line 4927
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hGridItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hGridItem || hGridItem->eType != UNIT_ITEM || hGridItem->dwMode != 0)
		return FALSE;
	if (!ITEMSTestFitsInventorySpace(hGridItem, hUnit, 0, 0, 0, 0))
		return FALSE;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
#line 4951
	D2ASSERT(hRemove);
	D2ASSERT(hGridItem == hRemove);
	dwRecord = UnitGetInvRecordIndex(hUnit, 0, ptGame->fExpansion);

#line 4954
	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitGetX(hGridItem), UnitGetY(hGridItem), dwRecord, 0, 0);
	ITEMSDataSetPage(hGridItem, 255);
	if (INVENTORYSetLocSlot(hInventory, hGridItem, bLoc))
	{
		if (INVENTORYAddItem(hInventory, hGridItem, 3))
		{
			ITEMSSetCategory(hGridItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hGridItem);
			INVENTORYSetCursorItem(hInventory, 0);
#line 4962
			D2WARN(!ITEMSIsA(hGridItem,ITEMTYPE_CHARM));
			ITEMSModeApplyEffects(ptGame, hGridItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hGridItem->dwFlags0 &= ~2;
			UnitSetMode(hGridItem, 1);
			ITEMSDataSetPage(hGridItem, 255);
			ITEMSDataSetCmdFlags(hGridItem, 32768, 1);
			if (ITEMSModeHasContents(hGridItem, D2_THIS_FILE, __LINE__))
				ITEMSDataSetFlags(hGridItem, 1, 1);
#line 4975
			if (ITEMSDataTestFlagsDebug(hGridItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hGridItem, 16384, 0);
			INVENTORYAddDeltaNode(hInventory, hGridItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			UnitSetChanged(hUnit, 1);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
			return TRUE;
		}
		INVENTORYClearLocSlot(hInventory, bLoc);
#line 4985
		D2ASSERT(0);
	}
#line 4988
	D2ASSERT(0);
	return FALSE;
}

static BOOL __fastcall ITEMSModeReplenishStat(GAME *ptGame, UNIT *hItem, int eStat, int nStat, int nMax)
{
	int nRate;
	int nValue;
	int nOwnerId;
	int nDelay;
	UNIT *hOwner;

#line 5001
	D2ASSERT(eStat < 255);
	nRate = StatsUnitGetValue(hItem, eStat);
	if (!nRate)
		return FALSE;
	nValue = StatsUnitGetValue(hItem, nStat) + 1;
	if (nValue <= nMax)
	{
		StatsUnitSetValue(hItem, nStat, nValue);
		nOwnerId = ITEMSDataGetOwnerId(hItem);
		if (nOwnerId != -1)
		{
			hOwner = SUnitFind(ptGame, UNIT_PLAYER, nOwnerId);
#line 5016
			SCmdSendItemStat(SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__), hItem, 1, nStat, nValue);
		}
		nDelay = 2500 / nRate + 1;
		if (nDelay < 125)
			nDelay = 125;
		EventAdd(ptGame, hItem, 3, ptGame->nFrame + nDelay);
	}
	return TRUE;
}

void __fastcall ITEMSModeEventReplenish(GAME *ptGame, UNIT *hItem)
{
#line 5035
	if (!ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE) && ITEMSTestTypeHasDurability(hItem) && ITEMSModeReplenishStat(ptGame, hItem, 252, 72, StatsUnitCalcMaxDurability(hItem)))
		return;
	if (ITEMSGetTypeStackable(hItem))
		ITEMSModeReplenishStat(ptGame, hItem, 253, 70, ITEMSGetTypeMaxStack(hItem));
}

void __fastcall ITEMSModeEventExpire(GAME *ptGame, UNIT *hUnit)
{
	StatsUnitExpireLists(hUnit, ptGame->nFrame);
}

typedef void (__fastcall *PFNITEMEVENT)(GAME *ptGame, UNIT *hUnit); extern const DWORD PLACEHOLDER_UnreferencedData_6fd2ae24 = 543388464;
static void __fastcall ITEMSModeEventNone(GAME *ptGame, UNIT *hItem);

static const PFNITEMEVENT scpfnEventFunctions[NUM_EVENTS] =
{
	NULL, NULL, NULL, ITEMSModeEventReplenish, ITEMSModeEventNone, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
	ITEMSModeEventExpire,
};

void __fastcall ITEMSModeRunEvent(GAME *ptGame, UNIT *hUnit, int eEventType)
{
#line 5103
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)scpfnEventFunctions[eEventType]), "scpfnEventFunctions[eEventType]");
	scpfnEventFunctions[eEventType](ptGame, hUnit);
}

BOOL __fastcall ITEMSModeUseKey(GAME *ptGame, UNIT *hUnit)
{
	INVLISTNODE *ptNode;
	UNIT *hItem;
	int nQuantity;

#line 5112
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	{
#line 5116
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead((INVENTORY *)ITEMSModeGetItemInventory(hUnit));
		if (ptNode) while (1)
		{
			hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
			if (ITEMSIsA(hItem, 41))
			{
				if (!ITEMSDataGetPage(hItem))
				{
					if (StatsUnitGetValue(hItem, STAT_QUANTITY) - 1 > 0)
					{
						StatsUnitAddValue(hItem, STAT_QUANTITY, -1);
						nQuantity = StatsUnitGetValue(hItem, STAT_QUANTITY);
#line 5130
						SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STAT_QUANTITY, nQuantity);
						return TRUE;
					}
					ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
					return TRUE;
				}
			}
			ptNode = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
			if (!ptNode)
				break;
		}
		return FALSE; }
}

struct ITEMMODEDIFFICULTY
{
 	BYTE		unobserved_00[8];
 	int			UberCodeOddsNormal;
 	int			UberCodeOddsGood;
 	BYTE		unobserved_10[32 - 16];
};

BOOL __fastcall ITEMSModeTransmogrify(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	GAMEITEMSTXT *ptOldItemStats;
	GAMEITEMSTXT *ptNewItemStats;
	int nNewClass;
	int i;
	ITEMCREATE tCreate;
	CLIENT *ptClient;
	UNIT *hNewItem;
	DWORD dwRange;
	DWORD dwRand;

#line 5150
	D2ASSERT(ptGame);
	D2ASSERT(hUnit);
	D2ASSERT(hItem);
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptOldItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 5159
	D2ASSERT(ptOldItemStats);
	if (ptOldItemStats->Transmogrify)
	{
		ptNewItemStats = (GAMEITEMSTXT *)ItemTblsFindItemByCode(ptOldItemStats->TMogType, &nNewClass);
#line 5164
		D2ASSERT(ptNewItemStats);
		if (hItem->dwMode == 0)
		{
			{
			int nClassId = nNewClass;
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.ptGame = ptGame;
			tCreate.nLevel = ITEMSGetLevelId(hItem);
			tCreate.wVersion = ptGame->wField50New;
			tCreate.dwMode = 4;
			tCreate.dwClassId = nClassId;
			tCreate.nX = UnitGetX(hItem);
			tCreate.nY = UnitGetY(hItem);
			tCreate.ptSeed = &hItem->tSeed;
			tCreate.wCreateFlags = 1;
			tCreate.dwQuality = 2;
			tCreate.dwSeed = hItem->dwInitSeed;
			tCreate.dwItemSeed = ITEMSGetItemSeedValue(hItem);
			tCreate.dwFileIndex = 2;
			}
			{
			DWORD dwFlags;
#line 3577
			ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, 1);
			SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
			}
			ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
			hNewItem = ITEMSCreateFromRecord(ptGame, &tCreate, 0);
#line 5170
			D2ASSERT(hNewItem);
			if (ptOldItemStats->TMogMin > 0 && ptOldItemStats->TMogMax > 0)
			{
				dwRange = ptOldItemStats->TMogMax - ptOldItemStats->TMogMin;
				if (dwRange)
					dwRand = SeedRand(&hUnit->tSeed, dwRange);
				else
					dwRand = 0;
				StatsUnitSetValue(hNewItem, STAT_QUANTITY, ptOldItemStats->TMogMin + dwRand);
			}
			else
				StatsUnitSetValue(hNewItem, STAT_QUANTITY, 0);
			ITEMSDataSetPage(hNewItem, 0);
#line 5184
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hNewItem->dwId, tCreate.nX, tCreate.nY, FALSE, TRUE, NULL))
			{
				if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hNewItem->dwId, 0, 0, TRUE, TRUE, NULL))
					ITEMSModeDropCursorItem(ptGame, hUnit, hNewItem->dwId);
			}
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall ITEMSModeEquipFromGround(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fNoFit)
{
	INVENTORY *hInventory;
	int eWeaponPlace;

	hInventory = hUnit->ptInventory;
	if (!(!ITEMSModeFindBodyLoc(hUnit, hItem, &eWeaponPlace, fNoFit)))
	{
		if (INVENTORYSetLocSlot(hInventory, hItem, eWeaponPlace))
		{
#line 5211
			D2ASSERT(eWeaponPlace != INVBODYLOC_RARM2 && eWeaponPlace != INVBODYLOC_LARM2);
			if (INVENTORYAddItem(hInventory, hItem, 3))
			{
				ITEMSSetCategory(hItem, eWeaponPlace);
				INVENTORYOfferAddDelta(hInventory, hItem);
				INVENTORYSetCursorItem(hInventory, 0);
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
				ITEMSModeRefreshItems(ptGame, hUnit, 0);
				hItem->dwFlags0 &= ~2;
				UnitSetMode(hItem, 1);
				ITEMSDataSetCmdFlags(hItem, 512, 1);
				hItem->dwFlags0 &= ~33554432;
				INVENTORYAddDeltaNode(hInventory, hItem);
				UnitSetChanged(hUnit, 1);
				ITEMSDataSetPage(hItem, 255);
				ITEMSModeUpdateWeaponSkills(hUnit);
				return TRUE;
			}
			INVENTORYClearLocSlot(hInventory, eWeaponPlace);
#line 5238
			D2ASSERT(0);
		}
#line 5241
		D2ASSERT(0);
		return FALSE;
	}
	return FALSE;
}

static __inline int ITEMSModeGetOtherBodyLoc(int eLoc)
{
	switch (eLoc)
	{
	case 4:
		return 5;
	case 5:
		return 4;
	case 6:
		return 7;
	case 7:
		return 6;
	case 11:
		return 12;
	case 12:
		return 11;
	}
	return 0;
}

static __inline UNIT *ITEMSModeGetOtherBodyItem(INVENTORY *hInventory, int eLoc, UNIT *hEquipped)
{
	int eOther;

	eOther = ITEMSModeGetOtherBodyLoc(eLoc);
	if (eOther)
		return (UNIT *)INVENTORYGetLocSlot(hInventory, eOther);
	return hEquipped;
}

BOOL __fastcall ITEMSModeCanEquipBodyItem(UNIT *hUnit, UNIT *hItem, UNIT **phEquipped, UNIT **phOther, int *peLoc)
{
	int eOther;
	UNIT *hSwap;
	BOOL fWeapon;
	BOOL fOtherWeapon;

#line 5308
	D2ASSERT(hItem);
	D2ASSERT(hUnit);
	if (*phEquipped && *phOther)
		return FALSE;
	if (!*phEquipped && !*phOther)
		return TRUE;
	eOther = ITEMSModeGetOtherBodyLoc(*peLoc);
	if (*phEquipped)
	{
		hSwap = *phEquipped;
		*phEquipped = *phOther;
		*phOther = hSwap;
		*peLoc = eOther;
	}
	switch (*peLoc)
	{
	case 4:
	case 5:
	case 11:
	case 12:
		if (ITEMSGetShoots(hItem))
		{
			if (!*phOther)
				return TRUE;
			return ITEMSIsA(*phOther, ITEMSGetShoots(hItem)) != 0;
		}
		if (ITEMSGetQuiver(hItem))
		{
			if (!*phOther)
				return TRUE;
			return ITEMSIsA(hItem, ITEMSGetShoots(*phOther)) != 0;
		}
		if (ITEMSGetShoots(*phOther))
			return ITEMSIsA(hItem, ITEMSGetShoots(*phOther)) != 0;
		if (ITEMSGetQuiver(*phOther))
			return ITEMSIsA(hItem, ITEMSGetQuiver(*phOther)) != 0;
		if (ITEMSGetTypeTwoHanded(hItem) && !ITEMSTestOneOrTwoHanded(hUnit, hItem))
			return FALSE;
		if (ITEMSGetTypeTwoHanded(*phOther) && !ITEMSTestOneOrTwoHanded(hUnit, *phOther))
			return FALSE;
		fWeapon = ITEMSIsA(hItem, 45);
		fOtherWeapon = ITEMSIsA(*phOther, 45);
		if (fWeapon && fOtherWeapon)
		{
			if (hUnit->eType == UNIT_MONSTER)
			{
				switch (hUnit->dwClassId)
				{
				case 417:
				case 418:
				case 540:
				case 541:
				case 542:
					return TRUE;
				}
				return FALSE;
			}
			switch (hUnit->dwClassId)
			{
			case 4:
				return TRUE;
			case 6:
				if (ITEMSIsA(hItem, 67) && ITEMSIsA(*phOther, 67))
					return TRUE;
				return FALSE;
			}
			return FALSE;
		}
		if (!fWeapon && !fOtherWeapon)
			return FALSE;
		return *phEquipped == NULL;
	default:
		return *phEquipped == NULL;
	}
}

BOOL __fastcall ITEMSTransferDeadBodyItemsToPlayer(GAME *ptGame, UNIT *hPlayer, UNIT *hDeadBody)
{
	INVENTORY *hBodyInventory;
	INVENTORY *hPlayerInventory;
	BOOL fAll;
	BOOL fGrid;
	BOOL fMoved;
	BOOL fChanged;
	int nMoved;
	int nCount;
	int i;
	INVLISTNODE *ptNode;
	INVLISTNODE *ptNext;
	UNIT *hItem;
	UNIT *hRemove;

#line 5414
	D2ASSERT(ptGame);
	D2ASSERT(hDeadBody);
	D2ASSERT(hPlayer);
	hBodyInventory = hDeadBody->ptInventory;
	hPlayerInventory = hPlayer->ptInventory;
	do
	{
		fChanged = FALSE;
		nCount = 0;
		for (i = 1; i < 13; i++)
		{
			UNIT *hDeadBodyItem;
			UNIT *hEquipped;
			UNIT *hOther;
			int nPage;
			int eLoc;

			eLoc = i;
			hDeadBodyItem = (UNIT *)INVENTORYGetLocSlot(hBodyInventory, i);
			if (!hDeadBodyItem)
				continue;
			nCount++;
			if (!ITEMSTestFitsInventorySpace(hDeadBodyItem, hPlayer, 0, 0, 0, 0))
				continue;
			hEquipped = (UNIT *)INVENTORYGetLocSlot(hPlayerInventory, eLoc);
			hOther = ITEMSModeGetOtherBodyItem(hPlayerInventory, eLoc, hEquipped);
			fMoved = TRUE;
			if (!ITEMSModeCanEquipBodyItem(hPlayer, hDeadBodyItem, &hEquipped, &hOther, &eLoc))
			{
#line 5453
				if (!ITEMSModePlaceInGrid(ptGame, hPlayer, hDeadBodyItem, FALSE, 0, D2_THIS_FILE, __LINE__))
					continue;
				ITEMSStartRepair(ptGame, hDeadBodyItem);
				ITEMSStartReplenish(ptGame, hDeadBodyItem);
			}
			else
			{
#line 5463
				D2ASSERT(INVENTORYGetBodyItemByLocation( hPlayerInventory, eLoc ) == NULL);
				if (!INVENTORYSetLocSlot(hPlayerInventory, hDeadBodyItem, eLoc))
					continue;
				nPage = 3;
				if (eLoc == 11 || eLoc == 12)
					nPage = 4;
				if (INVENTORYAddItem(hPlayerInventory, hDeadBodyItem, nPage))
				{
					INVENTORYSetCursorItem(hPlayerInventory, 0);
					ITEMSSetCategory(hDeadBodyItem, eLoc);
					hDeadBodyItem->dwFlags0 &= ~2;
					UnitSetMode(hDeadBodyItem, 1);
					ITEMSDataSetCmdFlags(hDeadBodyItem, 8, 1);
					INVENTORYAddDeltaNode(hPlayerInventory, hDeadBodyItem);
					UnitSetChanged(hPlayer, 1);
					hDeadBodyItem->dwFlags0 &= ~33554432;
					ITEMSDataSetPage(hDeadBodyItem, 255);
					if (nPage == 3)
					{
						INVENTORYOfferAddDelta(hPlayerInventory, hDeadBodyItem);
						ITEMSModeApplyEffects(ptGame, hDeadBodyItem, hPlayer, FALSE);
						if (hPlayer->eType == UNIT_PLAYER)
							ITEMSModeUpdateBookSkill(hPlayer, hDeadBodyItem, TRUE);
						ITEMSModeUpdateWeaponSkills(hPlayer);
					}
					ITEMSModeRefreshItems(ptGame, hPlayer, 0);
					QuestsItemAcquired(ptGame, hPlayer, hDeadBodyItem);
					ITEMSStartRepair(ptGame, hDeadBodyItem);
					ITEMSStartReplenish(ptGame, hDeadBodyItem);
				}
				else
				{
					INVENTORYClearLocSlot(hPlayerInventory, eLoc);
					fMoved = FALSE;
				}
			}
			if (fMoved)
			{
				ITEMSDataSetFlags(hDeadBodyItem, 1, 1);
				INVENTORYRemoveItem(hBodyInventory, hDeadBodyItem);
				INVENTORYClearLocSlot(hBodyInventory, i);
				fChanged = TRUE;
				nCount--;
			}
		}
	} while (nCount && fChanged);
	fGrid = FALSE;
	nMoved = 0;
	fAll = TRUE;
	ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hBodyInventory);
	while (ptNode)
	{
		for (; ptNode; ptNode = ptNext)
		{
			DWORD nSlot;

			ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
			hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
			nSlot = INVENTORYFindSlotIndex(hBodyInventory, hItem);
			if (!ITEMSModeCanTakeQuestItem(ptGame, hPlayer, hItem))
			{
				fAll = FALSE;
				continue;
			}
			if (!ITEMSModeEquipFromGround(ptGame, hPlayer, hItem, FALSE))
			{
				if (ITEMSGetTypeBelt(hItem) && INVENTORYAddBeltItem(hPlayerInventory, hItem))
				{
					if (!INVENTORYAddItem(hPlayerInventory, hItem, 2))
						continue;
					INVENTORYSetCursorItem(hPlayerInventory, 0);
					ITEMSModeAddItemSkill(hPlayer, hItem);
					hItem->dwFlags0 &= ~2;
					if (ITEMSTestCharmActive(hItem, hPlayer))
						ITEMSModeApplyEffects(ptGame, hItem, hPlayer, FALSE);
					UnitSetMode(hItem, ITEM_MODE_INVBELT);
					hItem->dwFlags0 &= ~33554432;
					ITEMSDataSetCmdFlags(hItem, 8192, 1);
					ITEMSDataSetPage(hItem, 255);
					INVENTORYAddDeltaNode(hPlayerInventory, hItem);
					UnitSetChanged(hPlayer, 1);
				}
				else
				{
					if (!fGrid)
						continue;
#line 5594
					if (!ITEMSModePlaceInGrid(ptGame, hPlayer, hItem, FALSE, 0, D2_THIS_FILE, __LINE__))
					{
						fAll = FALSE;
						continue;
					}
				}
			}
			hRemove = (UNIT *)INVENTORYRemoveItem(hBodyInventory, hItem);
#line 5611
			D2ASSERT(hRemove);
			D2ASSERT(hItem == hRemove);
			ITEMSDataSetFlags(hItem, 1, 1);
			if (nSlot)
				INVENTORYClearLocSlot(hBodyInventory, nSlot);
			nMoved++;
		}
		if (!nMoved)
		{
			if (fGrid)
				break;
			fGrid = TRUE;
		}
		nMoved = 0;
		fAll = TRUE;
		ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hBodyInventory);
	}
	ITEMSModeCheckEquipment(ptGame, hPlayer, FALSE, FALSE);
	ITEMSModeRefreshItems(ptGame, hPlayer, 0);
	return fAll;
}

void __fastcall ITEMSModeRefreshItems(GAME *ptGame, UNIT *hUnit, BOOL fSend)
{
	int nLeftSkill;
	int nLeftItemId;
	int nRightSkill;
	int nRightItemId;
	INVENTORY *hInventory;
	SKILL *hSkill;
	INVLISTNODE *ptNode;
	INVLISTNODE *ptNext;
	UNIT *hItem;
	UNIT *hOwner;

	nLeftItemId = -1;
	nRightItemId = -1;
	hInventory = hUnit->ptInventory;
	nLeftSkill = 0;
	nRightSkill = 0;
	if (hUnit->eType == UNIT_PLAYER)
	{
		PlayerPetsLock(hUnit);
		hSkill = (SKILL *)UnitGetLeftSkill(hUnit);
		if (hSkill)
		{
			nLeftItemId = SkillsGetNodeItemId(hSkill);
			nLeftSkill = SkillsGetNodeType(hSkill);
		}
		hSkill = (SKILL *)UnitGetRightSkill(hUnit);
		if (hSkill)
		{
			nRightItemId = SkillsGetNodeItemId(hSkill);
			nRightSkill = SkillsGetNodeType(hSkill);
		}
	}
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if ((INVENTORYNodeGetCategory(ptNode) == 3 && ITEMSTestEffectsActive(hItem)) || ITEMSTestCharmActive(hItem, hUnit))
		{
#line 5682
			D2ASSERT(hItem);
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, FALSE);
		}
	}
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if ((INVENTORYNodeGetCategory(ptNode) == 3 && ITEMSTestEffectsActive(hItem)) || ITEMSTestCharmActive(hItem, hUnit))
		{
#line 5702
			D2ASSERT(hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		}
	}
	StatsUnitClampToMax(hUnit);
	if (hUnit->eType == UNIT_PLAYER)
	{
		if (fSend)
#line 5719
			SCmdSendItemsRefreshed(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit);
		PlayerPetsUnlock(hUnit);
		if (nLeftSkill)
		{
			hSkill = (SKILL *)SkillsFindByKey(hUnit, nLeftSkill, nLeftItemId);
			if (hSkill && hSkill != (void *)UnitGetLeftSkill(hUnit) && ITEMSModeSkillUsable(hUnit, hSkill))
				SkillsSetCurrent(hUnit, TRUE, nLeftSkill, nLeftItemId);
		}
		if (nRightSkill)
		{
			hSkill = (SKILL *)SkillsFindByKey(hUnit, nRightSkill, nRightItemId);
			if (hSkill && hSkill != (void *)UnitGetRightSkill(hUnit) && ITEMSModeSkillUsable(hUnit, hSkill))
				SkillsSetCurrent(hUnit, FALSE, nRightSkill, nRightItemId);
		}
	}
	else if (MonsterGetHirelingKind(hUnit) && fSend)
	{
		hOwner = AiGetOwner(hUnit);
		if (hOwner && hOwner->eType == UNIT_PLAYER)
#line 5748
			SCmdSendItemsRefreshed(SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__), hUnit);
	}
}

BOOL __fastcall ITEMSModeHasContents(UNIT *hItem, const char *szFile, int nLine)
{
	INVENTORY *hItemInventory;

	if (hItem->eType == UNIT_ITEM)
		if (ITEMSGetTypeHasInv(hItem))
		{
			hItemInventory = hItem->ptInventory;
			if (hItemInventory)
				if ((DWORD)INVENTORYGetCategoryListCount(hItemInventory) > 0)
					return TRUE;
		}
	return FALSE;
}

BOOL __fastcall ITEMSModeCopySockets(GAME *ptGame, UNIT *hUnit, UNIT *hSource, UNIT *hDest, BOOL fSend)
{
	INVENTORY *pInventory;
	INVLISTNODE *ptNode;
	UNIT *hGem;
	UNIT *hNewItem;
	int nResult;

	if (!ITEMSGetTypeHasInv(hSource))
		return TRUE;
	pInventory = hSource->ptInventory;
	if (!pInventory)
		return FALSE;
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(pInventory); ptNode; ptNode = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode))
	{
		hGem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		hNewItem = ITEMSDuplicate(ptGame, hGem, NULL, TRUE);
		UnitSetMode(hNewItem, 4);
		int nX = UnitGetX(hGem);
		UnitSetX(hNewItem, nX);
		int nY = UnitGetY(hGem);
		UnitSetY(hNewItem, nY);
		if (!ITEMSModeSocketGem(ptGame, hUnit, hNewItem->dwId, hDest->dwId, &nResult, fSend, FALSE, TRUE))
			return FALSE;
	}
	return TRUE;
}

UNIT * __fastcall ITEMSModeFindTomeFor(GAME *ptGame, UNIT *hUnit, UNIT *hScroll, int *pnFree)
{
	INVENTORY *hInventory;
	INVLISTNODE *ptNode;
	UNIT *hTome;
	int i;
	int nCharges;
	int nMax;

	if (!ITEMSIsA(hScroll, 22))
		return NULL;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return NULL;
	ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory);
	while (ptNode)
	{
		hTome = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNode = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		if (!hTome || ITEMSGetType(hTome) != 18 || ITEMSDataGetPage(hTome))
			continue;
		for (i = 0; i < 3; i++)
		{
			if (ITEMSDataGetMagicPrefixAt(hTome, i) != ITEMSDataGetMagicPrefixAt(hScroll, i))
				goto lNext;
			if (ITEMSDataGetMagicSuffixAt(hTome, i) != ITEMSDataGetMagicSuffixAt(hScroll, i))
				goto lNext;
		}
		if (ITEMSDataGetAutoAffix(hTome) != ITEMSDataGetAutoAffix(hScroll))
			continue;
		nCharges = StatsUnitGetValue(hTome, STAT_QUANTITY);
		if (nCharges < 0)
			nCharges = 0;
		nMax = ITEMSGetTypeMaxStack(hTome);
		if (nCharges < nMax)
		{
			*pnFree = nMax - nCharges;
			return hTome;
		}
lNext:
		;
	}
	return NULL;
}

void __fastcall ITEMSModeFillTome(GAME *ptGame, UNIT *hUnit, UNIT *hTome, int nCount)
{
	StatsUnitAddValue(hTome, STAT_QUANTITY, nCount);
#line 5901
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTome, 1, STAT_QUANTITY, StatsUnitGetValue(hTome, STAT_QUANTITY));
	ITEMSModeAddBookCharges(hUnit, hTome, nCount);
}

void __fastcall ITEMSModeBreakItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;

	hInventory = hUnit->ptInventory;
	ITEMSDataSetFlags(hItem, 256, 1);
	INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
	if (UnitGetAnimMode(hItem) == 1)
		ITEMSModeRemoveEffects(ptGame, hItem, hUnit, TRUE, TRUE);
	ITEMSModeCheckEquipment(ptGame, hUnit, FALSE, FALSE);
	INVENTORYAddDeltaNode(hInventory, hItem);
	UnitSetChanged(hUnit, 1);
	StatsUnitSetValue(hItem, 72, 0);
#line 5963
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, 72, 0);
	ITEMSUpdateSet(hUnit, hItem, 1, 1);
	SUnitSetEvent(hUnit, 9, hUnit);
}

void __fastcall ITEMSModeRepairItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;
	int nDurability;

	hInventory = NULL;
	if (hUnit)
		hInventory = hUnit->ptInventory;
	ITEMSDataSetFlags(hItem, 512, 1);
	ITEMSDataSetFlags(hItem, 256, 0);
	if (hInventory)
	{
		ITEMSModeOfferAddEffects(ptGame, hUnit, hItem);
		ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
		INVENTORYAddDeltaNode(hInventory, hItem);
		UnitSetChanged(hUnit, 1);
	}
	nDurability = StatsUnitCalcMaxDurability(hItem);
	if (nDurability > 0)
	{
		StatsUnitSetValue(hItem, 72, nDurability);
		if (hUnit)
#line 5996
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, 72, nDurability);
	}
	ITEMSUpdateSet(hUnit, hItem, 0, 0);
	if (hUnit)
		ITEMSModeUpdateWeaponSkills(hUnit);
}

void __fastcall ITEMSModeResetScrollSkill(UNIT *hUnit, UNIT *hItem)
{
	int nSkill;
	SKILL *hSkill;

	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill == -1)
		return;
	StatsUnitGetValue(hItem, STAT_QUANTITY);
	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, -1);
	if (hSkill)
		SkillsGetNodeCount(hSkill);
	SkillsSetNodeCount(hSkill, 0);
#line 6034
	SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, 0);
}

void __fastcall ITEMSModeResetBookSkills(GAME *ptGame, UNIT *hUnit)
{
	int nBooks;
	INVLISTNODE *ptNode;
	INVLISTNODE *ptNext;
	UNIT *hItem;
	INVENTORY *hInventory;

	hInventory = hUnit->ptInventory;
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory), nBooks = 0; ptNode; ptNode = ptNext)
	{
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (hItem->dwMode != 0)
			continue;
		ITEMSModeResetScrollSkill(hUnit, hItem);
		if (!ITEMSDataGetPage(hItem))
			nBooks++;
	}
	if (!nBooks)
		return;
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (hItem->dwMode != 0 || ITEMSDataGetPage(hItem))
			continue;
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
		if (!--nBooks)
			return;
	}
}

BOOL __fastcall ITEMSModeSetHandItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
#line 6096
	D2ASSERT(hUnit);
	D2ASSERT(hItem);
	UnitSetMode(hItem, 4);
	ITEMSDataSetCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM, 1);
	INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
	UnitSetChanged(hUnit, 1);
	return TRUE;
}

struct ITEMCODELIST
{
 	BYTE		bCount;
 	BYTE		unobserved_01[3];
 	DWORD		adwCode[1];
};

DWORD __fastcall ITEMSModeDrawCode(GAME *ptGame, ITEMCODELIST *ptList, UNIT *hUnit, BOOL fGood)
{
	DWORD dwIndex;
	DWORD dwCode;
	int nClass;
	GAMEITEMSTXT *ptItemStats;
	ITEMMODEDIFFICULTY *ptDifficulty;
	int nOdds;
	D2SEED *ptSeed;
	int nCount;

	ptSeed = &hUnit->tSeed;
	nCount = ptList->bCount;
	if (nCount)
		dwIndex = SeedRand(ptSeed, nCount);
	else
		dwIndex = 0;
	dwCode = ptList->adwCode[dwIndex];
	ptItemStats = (GAMEITEMSTXT *)ItemTblsFindItemByCode(dwCode, &nClass);
	if (!ptItemStats)
		return dwCode;
	D2ASSERTMSG(((ITEMSTXT *)ptItemStats)->wVersion <= ptGame->wField50New, "A treasure class contains items which don't match the game's item version");
	if (ptItemStats->ubercode == 538976304 || !ptItemStats->ubercode)
		return dwCode;
	ptDifficulty = (ITEMMODEDIFFICULTY *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (fGood)
		nOdds = ptDifficulty->UberCodeOddsGood;
	else
		nOdds = ptDifficulty->UberCodeOddsNormal;
	if ((int)SeedRand(ptSeed, 100) < nOdds)
		dwCode = ptItemStats->ubercode;
	return dwCode;
}

static void __fastcall ITEMSModeEventNone(GAME *ptGame, UNIT *hItem)
{
}

void __fastcall ITEMSModeUnequipAll(GAME *ptGame, UNIT *hUnit)
{
	INVENTORY *hInventory;
	INVLISTNODE *ptNode;
	INVLISTNODE *ptNext;
	UNIT *hInvItem;
	UNIT *hRemove;
	BOOL fSetComplete;

	if (!hUnit)
		return;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		hInvItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
#line 6187
		D2ASSERT(hInvItem);
		if (INVENTORYNodeGetCategory(ptNode) != 3 && (INVENTORYNodeGetCategory(ptNode) != 1 || !ITEMSTestCharmActive(hInvItem, hUnit)))
			continue;
		fSetComplete = ITEMSTestSetComplete(hUnit, hInvItem);
		INVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hInvItem);
#line 6200
		D2ASSERT(hRemove);
		D2ASSERT(hInvItem == hRemove);
		if (INVENTORYNodeGetCategory(ptNode) == 3)
			INVENTORYClearLocSlot(hInventory, INVENTORYFindSlotIndex(hInventory, hInvItem));
		ITEMSModeRemoveEffects(ptGame, hInvItem, hUnit, FALSE, TRUE);
		ITEMSModeRefreshItems(ptGame, hUnit, 0);
		if (fSetComplete)
			ITEMSModeRemoveSetBonus(hUnit, hInvItem, FALSE);
		ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
	}
	INVENTORYSoftReset(hInventory);
}

void __fastcall ITEMSModeUpdateCharms(GAME *ptGame, UNIT *hUnit, BOOL fChanged)
{
	ITEMSModeRefreshItems(ptGame, hUnit, 0);
	ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
	if (fChanged)
		UnitSetChanged(hUnit, 1);
}

void __fastcall ITEMSModeIdentifyItem(GAME *ptGame, UNIT *hItem, UNIT *hUnit)
{
	ITEMSDataSetFlags(hItem, 16, 1);
	if (hItem->dwMode == 0 && ITEMSTestCharmActive(hItem, hUnit))
	{
		ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	}
}

void __fastcall ITEMSModeApplySocketEffects(GAME *ptGame, UNIT *hItem, UNIT *hParent)
{
	ITEMSModeApplyEffects(ptGame, hItem, hParent, FALSE);
}
