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
#define UNIT_ITEM			4
#define ITEMTYPE_GOLD		4
#define ITEMTYPE_GEM		20
#define ITEMTYPE_CHARM		13
#define INVBODYLOC_RARM2	11
#define INVBODYLOC_LARM2	12
#define INVENTORYGetBodyItemByLocation(hInventory, nLoc)	D2CommonINVENTORYGetLocSlot(hInventory, nLoc)
#define ITEMSIsA(hItem, nType)	D2CommonITEMSIsA(hItem, nType)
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

#line 120
static void *ITEMSModeGetItemInventory(UNIT *hItem)
{
	return hItem->ptInventory;
}

#line 157
#line 69
void __fastcall ITEMSModeClearMarkedItems(UNIT *hUnit, const char *szFile, int nLine)
{
	void *hInventory;
	void *ptNode;
	UNIT *hItem;

#line 109
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 112
	D2ASSERT(hInventory);
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode))
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
#line 118
		if (!D2CommonITEMSDataTestFlags(hItem, 4))
			continue;
		D2CommonITEMSDataSetFlags(hItem, 4, 0);
		if (hUnit->eType != UNIT_PLAYER)
			continue;
#line 122
		SCmdSendSpellIcon(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 255, 1, 0, 65535);
	}
}

extern void * __fastcall ITEMSModeGetInventory(UNIT *hItem); __inline void * __fastcall ITEMSModeGetInventory(UNIT *hItem)
{
	D2ASSERT(hItem);
	return hItem->ptInventory;
}

#line 132
static __inline int __fastcall ITEMSModeGetBookSkill(UNIT *hItem)
{
	BOOKSTXT *pSuffix;

#line 140
	D2ASSERT(hItem);

	if (D2CommonITEMSIsA(hItem, 22) || D2CommonITEMSIsA(hItem, 18))
	{
		pSuffix = (BOOKSTXT *)D2CommonItemTblsGetBook(D2CommonITEMSDataGetMagicSuffixAt(hItem, 0));
		if (pSuffix)
		{
			if (D2CommonITEMSIsA(hItem, 22))
				return pSuffix->skillscrolloffset;
			if (D2CommonITEMSIsA(hItem, 18))
				return pSuffix->skillbookoffset;
		}
	}
	return -1;
}

#line 157
BOOL __fastcall ITEMSModeUpdateBookSkill(UNIT *hUnit, UNIT *hItem, BOOL fAdd)
{
	int nSkill;
	int nQuantity;
	int nCount;
	void *hSkill;
	BOOL bOk;

	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill != -1)
	{
		nQuantity = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
		if (nQuantity || !D2CommonITEMSIsA(hItem, 18))
		{
			if (!nQuantity)
				nQuantity = 1;
			hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nSkill, -1);
			bOk = TRUE;
			if (fAdd)
			{
				if (!hSkill)
				{
					nCount = nQuantity;
					D2CommonStatsUnitAddValue(hUnit, 5, nQuantity);
					SkillsAdd(hUnit, nSkill);
					hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nSkill, -1);
#line 197
					D2ASSERT(hSkill);
				}
				else
					nCount = D2CommonSkillsGetNodeCount(hSkill) + nQuantity;
			}
			else if (hSkill)
			{
				nCount = D2CommonSkillsGetNodeCount(hSkill) - nQuantity;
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
				D2CommonSkillsSetNodeCount(hSkill, nCount);
#line 212
				SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount);
				return TRUE;
			}
		}
	}
	return FALSE;
}

extern void ITEMSModeRemoveItemSkill(UNIT *hUnit, UNIT *hItem);
#line 471
static __inline void ITEMSModeUpdateSet(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int nMode)
{
	if (D2CommonITEMSDataGetModType(hItem) == 5)
	{
		SkillsItemRemovePassiveMods(ptGame, hUnit, hUnit, 4);
		D2CommonITEMSUpdateSet(hUnit, hItem, nMode, 0);
		SkillsItemApplyPassiveMods(ptGame, hUnit, hUnit, 4, NULL, 0, FALSE);
	}
}

void __fastcall ITEMSModeRemoveEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce, BOOL fClamp)
{
	UNIT *hOther;

	if (!hUnit)
		return;
	if (hUnit->eType == UNIT_PLAYER && D2CommonStatsGetState(hUnit, 7))
		return;
	ITEMSModeUpdateSet(ptGame, hUnit, hItem, 1);
	hOther = NULL;
	if (hUnit->eType == UNIT_PLAYER)
		hOther = (UNIT *)D2CommonINVENTORYFindEquippedMatch(ITEMSModeGetItemInventory(hUnit));

#line 506
	if (!D2CommonITEMSDataTestFlags(hItem, 256) || fForce)
	{
		D2CommonStatsUnitRemoveDye(hUnit, hItem);
		SkillsItemRemovePassiveMods(ptGame, hUnit, hItem, 4);
	}
	if (D2CommonUnitIsBarbarian(hUnit) && hOther && D2CommonITEMSIsWeapon(hItem) && hOther != hItem)
	{
#line 521
		if ((!D2CommonITEMSDataTestFlags(hOther, 256) || fForce) && D2CommonStatsTestModifying(hOther))
		{
			D2CommonStatsUnitRemoveDye(hUnit, hOther);
			D2CommonStatsUnitApplyDye(hUnit, hOther, 1);
		}
	}
	ITEMSModeRemoveItemSkill(hUnit, hItem);
	if (fClamp)
		D2CommonStatsUnitClampToMax(hUnit);
	D2CommonSkillsUpdateItemSkills(hUnit, hItem, 1);
}

#line 504
static __inline void *ITEMSModeQuestRecord(GAME *ptGame, UNIT *hUnit)
{
	return ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
}

static BOOL __fastcall ITEMSModeListHasQuestItem(UNIT *hItem, GAMEITEMSTXT *ptItemStats, void *ptNode);

BOOL __fastcall ITEMSModeCanTakeQuestItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	GAMEITEMSTXT *ptItemStats;
	void *ptNode;
	void *ptHead;
	UNIT *hPlayer;
	DWORD dwCode;
	int nQuest;
	void *ptInventory;
	int i;

	ptItemStats = (GAMEITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (!ptItemStats->quest)
		return TRUE;
	dwCode = ptItemStats->code;
	if (dwCode == 544437089)
	{
		if (!D2CommonStepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 9, 5))
			return FALSE;
	}
	else if (dwCode == 540291946)
	{
		if (D2CommonStepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 20, 0))
			return FALSE;
	}
	else if (dwCode == 544897400)
	{
		if (!D2CommonStepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 20, 5))
			return FALSE;
	}
	else if (dwCode == 540226407)
	{
		if (D2CommonStepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 19, 7) || D2CommonStepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 19, 8))
			return FALSE;
	}
	else if (dwCode == 540177012)
	{
		if (!D2CommonStepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 37, 8) || D2CommonStepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 37, 7))
			return FALSE;
	}
	nQuest = ptItemStats->quest - 1;
	if (nQuest == 9)
	{
		if (D2CommonStepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 10, 0) && ptItemStats->code != 544763746)
			return FALSE;
	}
	else if (nQuest == 4)
	{
		if (D2CommonStepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 4, 0) && ptItemStats->code != 543647084)
			return FALSE;
	}
	else
	{
		for (i = 0; i < arrsize(sgatItemQuests); i++)
			if (ptItemStats->quest == sgatItemQuests[i].bItemQuest && D2CommonStepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), sgatItemQuests[i].nQuest, 0))
				return FALSE;
	}
	ptInventory = hUnit->ptInventory;
	if (ITEMSModeListHasQuestItem(hItem, ptItemStats, D2CommonINVENTORYGetCategoryListHead(ptInventory)))
		return FALSE;
	for (ptNode = D2CommonINVENTORYGetTrackedListHead(hUnit->ptInventory); ptNode; ptNode = (void *)D2CommonINVENTORYNodeGetTrackedNext(ptNode))
	{
		hPlayer = SUnitFind(ptGame, UNIT_PLAYER, D2CommonINVENTORYNodeGetTrackedKey(ptNode));
		if (hPlayer && hPlayer->ptInventory && (ptHead = D2CommonINVENTORYGetCategoryListHead(hPlayer->ptInventory)) && ITEMSModeListHasQuestItem(hItem, ptItemStats, ptHead))
			return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall ITEMSModeListHasQuestItem(UNIT *hItem, GAMEITEMSTXT *ptItemStats, void *ptNode)
{
	void *ptNext;
	UNIT *hInvItem;
	GAMEITEMSTXT *ptInvStats;

	if (!ptNode)
		return FALSE;
	while (1)
	{
		hInvItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (hInvItem == hItem)
			return FALSE;
		ptInvStats = (GAMEITEMSTXT *)D2CommonItemTblsGetItemStats(hInvItem->dwClassId);
		if (ptInvStats->quest && D2CommonITEMSDataGetPage(hInvItem) != 1 && ptInvStats->quest == ptItemStats->quest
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
	void *hInventory;
	UNIT *hItem;

#line 843
	D2ASSERT(ptGame);
#line 844
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 849
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYGetCursorItem(hInventory))
		return;
	if (PlayerIsBusy(hUnit))
		return;
#line 865
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 855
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
		D2CommonDungeonRoomAddNode(D2CommonUnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
		D2CommonITEMSDataSetPage(hItem, 255);
		hItem->dwFlags0 |= 4096;
		D2CommonUnitSetMode(hItem, 3);
		SUnitSetEvent(hUnit, 18, hUnit);
		return;
	}
	D2CommonDungeonRoomAddNode(D2CommonUnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
#line 896
	if (D2CommonITEMSGetType(hItem) == ITEMTYPE_GOLD)
#line 874
		ITEMSModePickupGold(ptGame, hUnit, hItem);
	else
	{
		D2CommonUnitClearCollision(hItem);
		D2CommonUnitRoomRemoveUnit(hItem);
		hItem->dwFlags0 &= ~2;
		D2CommonINVENTORYSetCursorItem(hInventory, hItem);
		D2CommonUnitSetMode(hItem, 4);
		D2CommonITEMSDataSetCmdFlags(hItem, 64, 1);
		D2CommonITEMSDataSetPage(hItem, 255);
		D2CommonUnitSetChanged(hUnit, 1);
		hItem->dwFlags0 &= ~33554432;
		(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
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

	nMaxGold = D2CommonUnitCalcGoldLimit(hUnit);
	nGold = D2CommonStatsUnitGetValue(hUnit, STAT_GOLD);
	nAmount = D2CommonStatsUnitGetValue(hGold, STAT_GOLD);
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
	D2CommonDungeonRoomAddNode(D2CommonUnitGetPathRoom(hGold), hGold->eType, hGold->dwId);
	D2CommonUnitClearCollision(hGold);
	D2CommonUnitRoomRemoveUnit(hGold);
	hGold->dwFlags0 &= ~2;
	ITEMSFree(ptGame, hGold);
	if (nLeft > 0)
	{
		ITEMSDropGoldPiles(ptGame, hUnit, nLeft);
		SUnitSetEvent(hUnit, 22, hUnit);
	}
}

BOOL __fastcall ITEMSModeFindBodyLoc(UNIT *hUnit, UNIT *hItem, int *pnLoc, BOOL fNoFit)
{
	void *hInventory;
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
#line 1233
	D2ASSERT(hItem);
	{
		if (fNoFit)
		{
			if (!D2CommonITEMSTestHasBodyLoc(hItem))
				return FALSE;
#line 1238
			if (!D2CommonITEMSDataTestFlags(hItem, 16))
				return FALSE;
			if (!D2CommonITEMSTestEffectsActive(hItem))
				return FALSE;
#line 1240
			if (D2CommonITEMSGetType(hItem) == 38)
				return FALSE;
		}
#line 1247
		else if (!D2CommonITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0) || !D2CommonITEMSTestHasBodyLoc(hItem) || !D2CommonITEMSDataTestFlags(hItem, 16) || !D2CommonITEMSTestEffectsActive(hItem))
			return FALSE;
#line 1249
		else if (D2CommonITEMSGetType(hItem) == 38)
			return FALSE;
		hInventory = hUnit->ptInventory;
		hRight = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 4);
		hLeft = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 5);
#line 1257
		if (D2CommonITEMSGetQuiverByIndex(D2CommonITEMSGetType(hItem)))
		{
			if (!(hRight && D2CommonITEMSIsA(hItem, D2CommonITEMSGetShoots(hRight))) && !(hLeft && D2CommonITEMSIsA(hItem, D2CommonITEMSGetShoots(hLeft))))
				return FALSE;
		}
		D2CommonITEMSGetTypeBodyLocs(hItem, &bLoc1, &bLoc2);
		if (bLoc1 == bLoc2)
		{
			if (D2CommonINVENTORYGetLocSlot(hInventory, bLoc1))
				return FALSE;
			*pnLoc = bLoc1;
			return TRUE;
		}
		ITEMSModeGetHandInfo(hUnit, hItem, &tItem);
		hFirst = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, bLoc1);
		hSecond = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, bLoc2);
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
#line 1271

void __fastcall ITEMSModeGetHandInfo(UNIT *hUnit, UNIT *hItem, ITEMHANDINFO *ptInfo)
{
	int i;

#line 1129
	D2ASSERT(hItem);
#line 1130
	D2ASSERT(hUnit);
	for (i = 0; i < (int)(sizeof(ITEMHANDINFO) / sizeof(DWORD)); i++)
		((DWORD *)ptInfo)[i] = 0;
	if (hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == 4)
		ptInfo->field_1c = TRUE;
	if (hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == 6 && D2CommonITEMSIsA(hItem, 67))
		ptInfo->field_1c = TRUE;
	if (D2CommonITEMSIsA(hItem, 27))
		ptInfo->field_00 = TRUE;
	if (D2CommonITEMSIsA(hItem, 35))
		ptInfo->field_04 = TRUE;
	if (D2CommonITEMSIsA(hItem, 5))
		ptInfo->field_08 = TRUE;
	if (D2CommonITEMSIsA(hItem, 6))
		ptInfo->field_0c = TRUE;
	if (D2CommonITEMSIsA(hItem, 51))
		ptInfo->field_10 = TRUE;
	if (D2CommonITEMSGetTypeTwoHanded(hItem))
		ptInfo->field_18 = TRUE;
	if (D2CommonITEMSIsWeapon(hItem))
		ptInfo->field_14 = TRUE;
	if (D2CommonITEMSGetTypeThrowable(hItem) || D2CommonStatsGetTotalValue(hItem, 125))
		ptInfo->field_20 = TRUE;
	if (D2CommonITEMSIsA(hItem, 10))
		ptInfo->field_24 = TRUE;
}

BOOL __fastcall ITEMSModeCanHoldTogether(ITEMHANDINFO *ptA, ITEMHANDINFO *ptB)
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

static __inline BOOL ITEMSModeStackOntoInventory(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult);

static __inline void ITEMSModeDropBack(UNIT *hUnit, UNIT *hItem, int nEvent)
{
	D2CommonDungeonRoomAddNode(D2CommonUnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
	D2CommonITEMSDataSetPage(hItem, 255);
	hItem->dwFlags0 |= 4096;
	D2CommonUnitSetMode(hItem, 3);
	SUnitSetEvent(hUnit, nEvent, hUnit);
}

static __inline void ITEMSModeLeaveRoom(UNIT *hItem)
{
	GAMEROOM *hRoom;

	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hItem);
	if (hRoom)
	{
		D2CommonDungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
		D2CommonUnitClearCollision(hItem);
		D2CommonUnitRoomRemoveUnit(hItem);
	}
}

BOOL __fastcall ITEMSModePickupToInventory(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	void *hInventory;
	UNIT *hItem;

#line 1390
	D2ASSERT(ptGame);
#line 1391
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 1396
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYGetCursorItem(hInventory))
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
#line 1415
	if (!ITEMSModeCanTakeQuestItem(ptGame, hUnit, hItem))
	{
		ITEMSModeDropBack(hUnit, hItem, 18);
		return FALSE;
	}
	SUnitSetEvent(hUnit, 1, hUnit);
#line 1441
	if (D2CommonITEMSGetType(hItem) == ITEMTYPE_GOLD)
#line 1426
	{
		ITEMSModePickupGold(ptGame, hUnit, hItem);
		return TRUE;
	}
	if (ITEMSModeStackOntoInventory(ptGame, hUnit, hItem, (int *)&dwItemId))
		return FALSE;
	if (ITEMSModeFindBodyLoc(hUnit, hItem, (int *)&dwItemId, FALSE))
	{
		if (D2CommonINVENTORYTestBodyLocPlace(hUnit, dwItemId, hItem, 0) != 1)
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
	if (D2CommonITEMSGetTypeBelt(hItem) && D2CommonITEMSTestAutobeltOrFits(hInventory, hItem) && D2CommonINVENTORYAddBeltItem(hInventory, hItem))
	{
		if (D2CommonUnitGetPathRoom(hItem))
		{
			D2CommonDungeonRoomAddNode(D2CommonUnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
			D2CommonUnitClearCollision(hItem);
			D2CommonUnitRoomRemoveUnit(hItem);
		}
		if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
		{
			D2CommonINVENTORYSetCursorItem(hInventory, 0);
			if (hUnit->eType == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			if (D2CommonITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			hItem->dwFlags0 &= ~2;
			D2CommonUnitSetMode(hItem, ITEM_MODE_INVBELT);
			D2CommonITEMSDataSetPage(hItem, 255);
			D2CommonITEMSDataSetCmdFlags(hItem, 8192, 1);
			hItem->dwFlags0 &= ~33554432;
			(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
			D2CommonUnitSetChanged(hUnit, 1);
			if (D2CommonITEMSTestCharmActive(hItem, hUnit))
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

extern void ITEMSModeAddItemSkill(UNIT *hUnit, UNIT *hItem);
__inline void ITEMSModeAddItemSkill(UNIT *hUnit, UNIT *hItem)
{
#line 225
	D2ASSERT(hUnit);
#line 226
	D2ASSERT(hItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
}

void __fastcall ITEMSModeApplyEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce)
{
	GAMEITEMSTXT *ptItemStats;
	void *ptGemMods;
	UNIT *hOther;
	BOOL fDyeMode;
	BOOL fApply;

	if (!hUnit)
		return;
	if (hUnit->eType == UNIT_PLAYER && D2CommonStatsGetState(hUnit, 7))
		return;
	if (D2CommonITEMSIsA(hItem, ITEMTYPE_GEM))
	{
#line 251
		D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
		ptItemStats = (GAMEITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 253
		D2ASSERT(ptItemStats);
		ptGemMods = (void *)D2CommonItemTblsGetGem(ptItemStats->gemoffset);
#line 255
		D2ASSERT(ptGemMods);
		D2CommonITEMSModsApply(2, 0, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
	}
	else if (D2CommonITEMSIsA(hItem, 74))
	{
#line 263
		D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
		ptItemStats = (GAMEITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 265
		D2ASSERT(ptItemStats);
		ptGemMods = (void *)D2CommonItemTblsGetGem(ptItemStats->gemoffset);
#line 267
		D2ASSERT(ptGemMods);
		D2CommonITEMSModsApply(5, hUnit, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
	}
	else
		ITEMSModeUpdateSet(ptGame, hUnit, hItem, 0);
	ITEMSModeAddItemSkill(hUnit, hItem);
	hOther = NULL;
	if (hUnit->eType == UNIT_PLAYER)
		hOther = (UNIT *)D2CommonINVENTORYFindEquippedMatch(ITEMSModeGetItemInventory(hUnit));
	fDyeMode = TRUE;
	fApply = TRUE;
	if (D2CommonUnitIsBarbarian(hUnit))
	{
		if (hItem != hOther && D2CommonITEMSIsWeapon(hItem))
			fDyeMode = FALSE;
#line 308
		if (D2CommonITEMSDataTestFlags(hItem, 256) && !fForce)
#line 309
			fApply = FALSE;
	}
#line 314
	else if (D2CommonITEMSDataTestFlags(hItem, 256) && !fForce)
#line 315
		fApply = FALSE;
	if (fApply)
	{
		D2CommonStatsUnitApplyDye(hUnit, hItem, fDyeMode);
		SkillsItemApplyPassiveMods(ptGame, hUnit, hItem, 4, NULL, 0, FALSE);
	}
	D2CommonUnitUpdateAnimRate(hUnit);
	D2CommonSkillsUpdateItemSkills(hUnit, hItem, 0);
}

BOOL __fastcall ITEMSModeStackItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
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
	while (D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY) > 0)
	{
		nTries++;
#line 944
		if (D2CommonITEMSAutoStacks(hItem))
		{
			if (D2CommonITEMSGetQuiver(hItem))
			{
				hDest = (UNIT *)D2CommonINVENTORYFindEquippedStack(hInventory, hItem, hDest);
				if (!hDest)
					hDest = (UNIT *)D2CommonINVENTORYFindGridStack(hInventory, hItem, hDest);
			}
			else
				hDest = (UNIT *)D2CommonINVENTORYFindGridStack(hInventory, hItem, hDest);
		}
		if (!hDest)
			return FALSE;
		if (!D2CommonITEMSTestCanStack(hItem, hDest))
			continue;
		nSrcValue = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
		nDstValue = D2CommonStatsUnitGetValue(hDest, STAT_QUANTITY);
		if (nDstValue + nSrcValue > (int)D2CommonITEMSGetTypeMaxStack(hDest))
		{
			nMaxStack = D2CommonITEMSGetTypeMaxStack(hDest);
#line 955
			D2ASSERT(nMaxStack >= 0);
			D2CommonStatsUnitSetValue(hDest, STAT_QUANTITY, nMaxStack);
#line 958
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STAT_QUANTITY, nMaxStack);
			nQuantity = nDstValue - nMaxStack + nSrcValue;
#line 960
			D2ASSERT(nQuantity >= 0);
			D2CommonStatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
#line 963
			if (D2CommonITEMSGetType(hItem) == 18)
				if (D2CommonITEMSGetType(hDest) == 18)
				{
					nMaxStack = D2CommonITEMSGetTypeMaxStack(hDest);
					ITEMSModeAddBookCharges(hUnit, hDest, nMaxStack - nDstValue);
				}
			continue;
		}
		nQuantity = nDstValue + nSrcValue;
#line 971
		D2ASSERT(nQuantity >= 0);
		if (D2CommonITEMSTestTypeHasDurability(hItem))
		{
			nDurability = D2CommonStatsUnitGetValue(hItem, 72);
			if (nDurability < D2CommonStatsUnitGetValue(hDest, 72))
			{
				D2CommonStatsUnitSetValue(hDest, 72, nDurability);
#line 984
				SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, 72, nDurability);
			}
		}
		D2CommonStatsUnitSetValue(hDest, STAT_QUANTITY, nQuantity);
		D2CommonStatsUnitSetValue(hItem, STAT_QUANTITY, 0);
#line 993
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STAT_QUANTITY, nQuantity);
#line 995
		if (D2CommonITEMSGetType(hItem) == 18)
			if (D2CommonITEMSGetType(hDest) == 18)
				ITEMSModeAddBookCharges(hUnit, hDest, nSrcValue);
		hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hItem);
		if (hRoom)
		{
			D2CommonDungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
			D2CommonUnitClearCollision(hItem);
			D2CommonUnitRoomRemoveUnit(hItem);
		}
		hItem->dwFlags0 &= ~2;
		ITEMSFree(ptGame, hItem);
		D2CommonINVENTORYSetCursorItem(hInventory, 0);
		return TRUE;
	}
	if (!nTries)
		return FALSE;
#line 1018
	D2ASSERT(0);
	return FALSE;
}

void __fastcall ITEMSModeAddBookCharges(UNIT *hUnit, UNIT *hItem, int nCharges)
{
	int nSkill;
	void *hSkill;
	int nCount;

#line 162
	D2ASSERT(hUnit);
#line 163
	D2ASSERT(hItem);
	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill == -1)
		return;
	hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nSkill, -1);
	if (!hSkill)
		return;
	nCount = D2CommonSkillsGetNodeCount(hSkill);
	nCount += nCharges;
	D2CommonSkillsSetNodeCount(hSkill, nCount);
#line 171
	SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount);
}

static __inline BOOL ITEMSModeStackTome(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	UNIT *hDest;
	int nSrcValue;
	int nDstValue;
	int nDstMaxValue;
	int nQuantity;
	GAMEROOM *hRoom;

#line 1046
	D2ASSERT(ptGame);
	hInventory = hUnit->ptInventory;
	hDest = (UNIT *)D2CommonINVENTORYFindGridBook(hInventory, hItem, 0);
	if (!hDest)
		return FALSE;
	nSrcValue = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
#line 1058
	D2ASSERT(nSrcValue >= 0);
	nDstValue = D2CommonStatsUnitGetValue(hDest, STAT_QUANTITY);
#line 1060
	D2ASSERT(nDstValue >= 0);
	nDstMaxValue = D2CommonITEMSGetTypeMaxStack(hDest);
#line 1062
	D2ASSERT(nDstMaxValue >= 0);
	if (nDstValue + nSrcValue > nDstMaxValue)
	{
		D2CommonStatsUnitSetValue(hDest, STAT_QUANTITY, nDstMaxValue);
#line 1068
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STAT_QUANTITY, nDstMaxValue);
		nQuantity = nDstValue - nDstMaxValue + nSrcValue;
#line 1070
		D2ASSERT(nQuantity >= 0);
		D2CommonStatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
#line 1073
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STAT_QUANTITY, nQuantity);
		ITEMSModeAddBookCharges(hUnit, hDest, nDstMaxValue - nDstValue);
	}
	else
	{
		nQuantity = nDstValue + nSrcValue;
#line 1081
		D2ASSERT(nQuantity >= 0);
		D2CommonStatsUnitSetValue(hDest, STAT_QUANTITY, nQuantity);
#line 1084
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STAT_QUANTITY, nQuantity);
		ITEMSModeAddBookCharges(hUnit, hDest, nSrcValue);
		hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hItem);
		if (hRoom)
		{
			D2CommonDungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
			D2CommonUnitClearCollision(hItem);
			D2CommonUnitRoomRemoveUnit(hItem);
		}
		hItem->dwFlags0 &= ~2;
		ITEMSFree(ptGame, hItem);
		D2CommonINVENTORYSetCursorItem(hInventory, 0);
	}
	return TRUE;
}

static __inline BOOL ITEMSModeScrollOntoTome(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult)
{
	void *hInventory;
	UNIT *hDest;

	hInventory = hUnit->ptInventory;
	hDest = (UNIT *)D2CommonINVENTORYFindGridBook(hInventory, hItem, 0);
	if (hDest)
		return ITEMSModeScrollToTome(ptGame, hUnit, hItem->dwId, hDest->dwId, pnResult);
	return FALSE;
}

static __inline BOOL ITEMSModeStackOntoInventory(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult)
{
#line 1108
	if (D2CommonITEMSIsA(hItem, 22))
		return ITEMSModeScrollOntoTome(ptGame, hUnit, hItem, pnResult);
	if (D2CommonITEMSIsA(hItem, 18))
		return ITEMSModeStackTome(ptGame, hUnit, hItem);
	if (D2CommonITEMSGetTypeStackable(hItem) && D2CommonITEMSAutoStacks(hItem))
		return ITEMSModeStackItem(ptGame, hUnit, hItem);
	return FALSE;
}

BOOL __fastcall ITEMSModePlaceInGrid(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fFromGround, DWORD dwPage, const char *szFile, int nLine)
{
	void *hInventory;
	GAMEROOM *hRoom;

#line 1338
	D2ASSERT(ptGame);
	hInventory = hUnit->ptInventory;
#line 1341
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYPlaceItem(hInventory, hItem, D2CommonUnitGetInvRecordIndex(hUnit, dwPage, ptGame->fExpansion), 0, 0, szFile, nLine))
	{
	if (fFromGround)
	{
		hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hItem);
		if (hRoom)
		{
			D2CommonDungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
			D2CommonUnitClearCollision(hItem);
			D2CommonUnitRoomRemoveUnit(hItem);
		}
	}
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 1))
	{
		D2CommonINVENTORYSetCursorItem(hInventory, 0);
		ITEMSModeAddItemSkill(hUnit, hItem);
		if (D2CommonITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		hItem->dwFlags0 &= ~2;
		D2CommonUnitSetMode(hItem, 0);
		D2CommonITEMSDataSetCmdFlags(hItem, 128, 1);
		(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
		D2CommonUnitSetChanged(hUnit, 1);
		hItem->dwFlags0 &= ~33554432;
		D2CommonITEMSDataSetPage(hItem, dwPage);
		QuestsItemAcquired(ptGame, hUnit, hItem);
		if (D2CommonITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
		return TRUE;
	}
#line 1379
	D2ASSERT(0);
	}
	return FALSE;
}

static inline void ITEMSModeDropCubeContents(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	GAMEITEMSTXT *ptItemStats;
	void *hInventory;
	void *ptNode;
	void *ptNext;
	UNIT *hInvItem;
	UNIT *hRemove;
	DWORD dwFlags;
	BYTE bPage;
	DWORD dwRecord;
	GAMEROOM *hRoom;
	COLPOINT tFrom;
	COLPOINT tTo;

	ptItemStats = (GAMEITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1523
	D2ASSERT(ptItemStats);
	if (ptItemStats->code != 544763746)
		return;
	hInventory = hUnit->ptInventory;
	ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory);
	while (ptNode)
	{
		hInvItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (D2CommonITEMSDataGetPage(hInvItem) == 3)
		{
			dwFlags = 0;
			D2CommonITEMSSetOrClearFlags(&dwFlags, 32, 1);
			D2CommonITEMSDataSetPreviousPage(hItem, 3);
			SCmdSendItemFromGrid(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit, hInvItem, dwFlags);
			hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hInvItem);
#line 1539
			D2ASSERT(hRemove);
#line 1540
			D2ASSERT(hInvItem == hRemove);
			bPage = D2CommonITEMSDataGetPage(hInvItem);
			dwRecord = D2CommonUnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);
#line 1543
			D2CommonINVENTORYRemoveItemAt(hInventory, D2CommonUnitGetX(hInvItem), D2CommonUnitGetY(hInvItem), dwRecord, 0, bPage);
#line 1544
			D2CommonUnitSetMode(hRemove, 4);
			D2CommonITEMSDataSetPage(hInvItem, 0);
#line 1547
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hInvItem->dwId, 0, 0, TRUE, TRUE, NULL))
			{
				D2CommonITEMSDataSetPage(hInvItem, 255);
				D2CommonUnitGetPosition(hUnit, &tFrom);
				hRoom = ITEMSFindDropSpot((GAMEROOM *)D2CommonUnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
				if (!hRoom)
				{
#line 1558
					D2WARN("lost item, oh well");
					continue;
				}
				D2CommonUnitInitPosition(0, hInvItem, hRoom, tTo.nX, tTo.nY);
				D2CommonUnitSetCollision(hInvItem, hRoom, tTo.nX, tTo.nY);
				D2CommonAddUnitToRoom(hInvItem, hRoom);
				hInvItem->dwFlags0 |= 4098;
				D2CommonUnitSetMode(hInvItem, 3);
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
#line 1582
	D2ASSERT(hUnit);
#line 1585
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 1584
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4)
		return;
	D2CommonUnitGetPosition(hUnit, &tFrom);
	hRoom = ITEMSFindDropSpot((GAMEROOM *)D2CommonUnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
	if (!hRoom)
	{
#line 1614
		D2WARN("lost item");
		return;
	}
	D2CommonUnitInitPosition(0, hItem, hRoom, tTo.nX, tTo.nY);
	D2CommonUnitSetCollision(hItem, hRoom, tTo.nX, tTo.nY);
	D2CommonAddUnitToRoom(hItem, hRoom);
	hItem->dwFlags0 |= 2;
	D2CommonINVENTORYSetCursorItem(hUnit->ptInventory, 0);
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 1625
	if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 1625
		D2CommonITEMSDataSetFlags(hItem, 16384, 0);
	hItem->dwFlags0 |= 4096;
	D2CommonUnitSetMode(hItem, 3);
	hItem->dwFlags0 |= 33554432;
	D2CommonITEMSDataSetPage(hItem, 255);
	QuestsItemDropped(ptGame, hUnit, hItem);
	ITEMSModeDropCubeContents(ptGame, hUnit, hItem);
}

BOOL __fastcall ITEMSModePlaceCursorItem(const char *szFile, int nLine, GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int nX, int nY, BOOL fAnywhere, BOOL fSend, void *hOtherInventory)
{
	UNIT *hItem;
	BYTE bPage;
	void *hInventory;
	DWORD dwRecord;
	BOOL fClearCursor;
	BOOL fTrade;

#line 1643
	D2ASSERT(ptGame);
#line 1644
	D2ASSERT(hUnit);
#line 1647
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 1646
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4)
		return FALSE;
	bPage = D2CommonITEMSDataGetPage(hItem);
	hInventory = hUnit->ptInventory;
	if (hOtherInventory)
		hInventory = hOtherInventory;
	fTrade = FALSE;
	fClearCursor = TRUE;
	dwRecord = D2CommonUnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);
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
		if (!D2CommonINVENTORYPlaceItem(hInventory, hItem, dwRecord, 0, bPage, szFile, nLine))
			goto fail;
	}
	else
	{
		if (nX < 0)
			nX = 0;
		if (nY < 0)
			nY = 0;
		if (!D2CommonINVENTORYPlaceItemAt(hInventory, hItem, nX, nY, dwRecord, 0, bPage))
			return FALSE;
	}
	if (!D2CommonINVENTORYAddItem(hInventory, hItem, 1))
		goto fail;
	if (D2CommonITEMSDataGetPage(hItem) != 4 && hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
	hItem->dwFlags0 &= ~2;
	if (D2CommonITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
	if (fClearCursor)
		D2CommonINVENTORYSetCursorItem(hInventory, 0);
	D2CommonUnitSetMode(hItem, 0);
	if (fSend)
	{
		D2CommonITEMSDataSetCmdFlags(hItem, 2, 1);
		if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
			D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 1750
		if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 1751
			D2CommonITEMSDataSetFlags(hItem, 16384, 0);
		D2CommonUnitSetChanged(hUnit, 1);
		(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
	}
	if (fTrade == TRUE)
		PlrTradeAddItem(ptGame, hUnit, hItem);
	if (D2CommonITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	return TRUE;
	fail: return FALSE;
}

#line 1763
BOOL __fastcall ITEMSModeTakeToCursor(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult, int nSend, BOOL fFlag20, void *hOtherInventory, BOOL fForce)
{
	void *hInventory;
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
#line 1777
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
	if (hOtherInventory)
		hInventory = hOtherInventory;
#line 1786
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYGetCursorItem(hInventory) && !fForce)
		return FALSE;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hUnit->eType == UNIT_PLAYER && !PlayerIsBusy(hUnit) && D2CommonITEMSDataGetPage(hItem))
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
#line 1808
	hItem->dwFlags0 &= ~2;
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 1829
	D2ASSERT(hRemove);
#line 1830
	D2ASSERT(hItem == hRemove);
	if (D2CommonITEMSTestCharmActive(hItem, hUnit))
	{
		ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
		fCharm = TRUE;
	}
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
	bPage = D2CommonITEMSDataGetPage(hItem);
	dwRecord = D2CommonUnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);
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
	D2CommonINVENTORYRemoveItemAt(hInventory, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), dwRecord, 0, bPage);
#line 1853
	D2CommonITEMSDataSetPreviousPage(hItem, bPage);
	D2CommonITEMSDataSetPage(hItem, 255);
	if (fClearCursor)
		D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	D2CommonUnitSetMode(hItem, 4);
	if (nSend == 1)
	{
		if (fFlag20)
			D2CommonITEMSDataSetFlags(hItem, 32, 1);
		if (fTrade == TRUE)
			PlrTradeRemoveItem(ptGame, hUnit, hItem);
		D2CommonITEMSDataSetCmdFlags(hItem, 4, 1);
		if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
			D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 1880
		if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 1881
			D2CommonITEMSDataSetFlags(hItem, 16384, 0);
		(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
		D2CommonUnitSetChanged(hUnit, 1);
	}
	if (fCharm)
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	return TRUE;
}

#line 222
__inline void ITEMSModeRemoveItemSkill(UNIT *hUnit, UNIT *hItem)
{
#line 465
	D2ASSERT(hUnit);
#line 466
	D2ASSERT(hItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
}

#line 1890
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
	void *hInventory;
	BYTE bCategory;

	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	bCategory = D2CommonITEMSGetCategory(hItem);
	if (bCategory == 11 || bCategory == 12)
		return;
	D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
	if (D2CommonUnitGetAnimMode(hItem) == 1)
		ITEMSModeApplyEffects(ptGame, hItem, hUnit, TRUE);
}

void __fastcall ITEMSModeCheckEquipment(GAME *ptGame, UNIT *hUnit, BOOL fRecheck, BOOL fSend)
{
	void *hInventory;
	UNIT *hItem;
	UNIT *hHand;
	void *hSkill;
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
	nLife = D2CommonStatsUnitGetValue(hUnit, 6);
	nMana = D2CommonStatsUnitGetValue(hUnit, 8);
	nStamina = D2CommonStatsUnitGetValue(hUnit, 10);
	nLeftItemId = -1;
	nRightItemId = -1;
	hSkill = (void *)D2CommonUnitGetLeftSkill(hUnit);
	if (hSkill)
	{
		nLeftItemId = D2CommonSkillsGetNodeItemId(hSkill);
		nLeftSkill = D2CommonSkillsGetNodeType(hSkill);
	}
	else
		nLeftSkill = 0;
	hSkill = (void *)D2CommonUnitGetRightSkill(hUnit);
	if (hSkill)
	{
		nRightItemId = D2CommonSkillsGetNodeItemId(hSkill);
		nRightSkill = D2CommonSkillsGetNodeType(hSkill);
	}
	else
		nRightSkill = 0;
	for (i = 0; i < 11; i++)
	{
		hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, i);
#line 2119
		if (hItem && (!D2CommonITEMSDataTestFlags(hItem, 256) || D2CommonStatsTestModifying(hItem)))
		{
#line 2136
			if (!D2CommonITEMSDataTestFlags(hItem, 16384) || D2CommonStatsTestModifying(hItem))
			{
				D2CommonITEMSDataSetFlags(hItem, 16384, 1);
				D2CommonINVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
				if (D2CommonUnitGetAnimMode(hItem) == 1)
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
			hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, i);
#line 2185
			if (hItem && !D2CommonITEMSDataTestFlags(hItem, 256))
			{
#line 2188
				if (D2CommonITEMSDataTestFlags(hItem, 16384) && D2CommonITEMSTestFitsInventorySpace(hItem, hUnit, fRecheck, 0, 0, 0))
				{
					if (D2CommonITEMSGetQuiver(hItem))
					{
						hHand = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 4);
						if (hHand == hItem)
							hHand = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 5);
						if (!hHand || !D2CommonITEMSIsA(hHand, D2CommonITEMSGetQuiver(hItem)))
							continue;
					}
					D2CommonITEMSDataSetFlags(hItem, 16384, 0);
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
		hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, i);
#line 2298
		if (hItem && D2CommonITEMSDataGetModType(hItem) == 5 && !D2CommonITEMSDataTestFlags(hItem, 256)
#line 2299
			&& !D2CommonITEMSDataTestFlags(hItem, 16384))
		{
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, TRUE, TRUE);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, TRUE);
		}
	}
	nMax = D2CommonStatsUnitCalcMaxHp(hUnit);
	if (nLife >= nMax)
		nLife = nMax;
	nMax = D2CommonStatsUnitCalcMaxMana(hUnit);
	if (nMana >= nMax)
		nMana = nMax;
	nMax = D2CommonStatsUnitCalcMaxStamina(hUnit);
	if (nStamina >= nMax)
		nStamina = nMax;
	D2CommonStatsUnitSetValue(hUnit, 6, nLife);
	D2CommonStatsUnitSetValue(hUnit, 8, nMana);
	D2CommonStatsUnitSetValue(hUnit, 10, nStamina);
	if (nLeftSkill)
	{
		hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nLeftSkill, nLeftItemId);
		if (hSkill && hSkill != (void *)D2CommonUnitGetLeftSkill(hUnit))
		{
			switch (D2CommonSkillsTestUsable(hUnit, hSkill))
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
		hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nRightSkill, nRightItemId);
		if (hSkill && hSkill != (void *)D2CommonUnitGetRightSkill(hUnit))
		{
			switch (D2CommonSkillsTestUsable(hUnit, hSkill))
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
	if (hUnit->eType == UNIT_PLAYER || D2CommonMonsterGetHirelingKind(hUnit))
	{
		D2CommonUnitSetChanged(hUnit, 1);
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
	void *hInventory;
	UNIT *hOther;
	BOOL fSwitch;
	int nPage;

	fSwitch = FALSE;
	if (bLoc == 11 || bLoc == 12)
		fSwitch = TRUE;
#line 2411
	D2ASSERT(ptGame);
#line 2412
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 2417
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 2415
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
	nPlace = D2CommonINVENTORYTestBodyLocPlace(hUnit, bLoc, hItem, fNoFitTest);
	if (nPlace != 1)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (!fNoFitTest && !D2CommonITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		*pnResult = 1;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	if (!fSwitch)
	{
		hOther = (UNIT *)D2CommonINVENTORYFindEquippedMatch(hInventory);
		if (hOther)
			D2CommonUnitSetPlayerWeaponId(hUnit, hOther);
	}
	if (D2CommonINVENTORYSetLocSlot(hInventory, hItem, bLoc))
	{
		nPage = 3;
		if (fSwitch)
			nPage = 4;
		if (D2CommonINVENTORYAddItem(hInventory, hItem, nPage))
		{
			D2CommonITEMSSetCategory(hItem, bLoc);
			if (!fSwitch)
			{
				D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
				ITEMSModeRefreshItems(ptGame, hUnit, 0);
			}
			D2CommonINVENTORYSetCursorItem(hInventory, 0);
			hItem->dwFlags0 &= ~2;
			D2CommonUnitSetMode(hItem, 1);
			D2CommonITEMSDataSetPage(hItem, 255);
			D2CommonITEMSDataSetCmdFlags(hItem, 8, 1);
			D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 2489
			if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 2459
				D2CommonITEMSDataSetFlags(hItem, 16384, 0);
			(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
			D2CommonUnitSetChanged(hUnit, 1);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
			return TRUE;
		}
		*pnResult = 1;
		return FALSE;
	}
	return TRUE;
}

void __fastcall ITEMSModeUpdateWeaponSkills(UNIT *hUnit)
{
	void *hInventory;
	UNIT *hWeapon;
	UNIT *hOther;
	UNIT *hRightHand;
	UNIT *hLeftHand;
	void *hSkillRight;
	void *hSkillLeft;
	BOOL fLeftSet;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	hWeapon = (UNIT *)D2CommonINVENTORYFindEquippedMatch(hInventory);
	hRightHand = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 4);
	hLeftHand = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 5);
	hOther = hLeftHand;
	if (hWeapon != hRightHand)
		hOther = hRightHand;
	if (!D2CommonITEMSIsA(hOther, 45))
		hOther = NULL;
	hSkillRight = (void *)D2CommonUnitGetRightSkill(hUnit);
	hSkillLeft = (void *)D2CommonUnitGetLeftSkill(hUnit);
	if (!hWeapon)
		return;
	fLeftSet = FALSE;
	if (hOther && D2CommonITEMSGetType(hOther) == 38)
	{
		if (D2CommonSkillsGetNodeType(hSkillRight) != 4 && D2CommonSkillsGetNodeType(hSkillLeft) != 4 && D2CommonSkillsGetNodeType(hSkillRight) != 140 && D2CommonSkillsGetNodeType(hSkillLeft) != 140)
		{
			D2CommonUnitSyncPlayerRightSkill(hUnit);
			SkillsSetCurrent(hUnit, FALSE, SKILL_LEFT_HAND_THROW, -1);
			hSkillRight = (void *)D2CommonUnitGetRightSkill(hUnit);
		}
		fLeftSet = TRUE;
	}
	if (D2CommonITEMSGetType(hWeapon) == 38)
	{
		if (D2CommonSkillsGetNodeType(hSkillLeft) != 2 && D2CommonSkillsGetNodeType(hSkillRight) != 2 && D2CommonSkillsGetNodeType(hSkillLeft) != 140 && D2CommonSkillsGetNodeType(hSkillRight) != 140)
		{
			D2CommonUnitSyncPlayerLeftSkill(hUnit);
			SkillsSetCurrent(hUnit, TRUE, SKILL_THROW, -1);
			D2CommonUnitGetLeftSkill(hUnit);
		}
	}
	else if (D2CommonSkillsGetNodeType(hSkillLeft) == 2 && !D2CommonITEMSGetTypeThrowable(hWeapon))
		ITEMSModeCheckSkill(hUnit, TRUE, hSkillLeft);
	if (!fLeftSet && D2CommonSkillsGetNodeType(hSkillRight) == 2 && hOther && !D2CommonITEMSGetTypeThrowable(hOther))
		ITEMSModeCheckSkill(hUnit, FALSE, hSkillRight);
}

void __fastcall ITEMSModeCheckSkill(UNIT *hUnit, BOOL fLeft, void *hSkillCurr)
{
	int nSkill;
	int nItemId;
	void *hSkill;

#line 377
	D2ASSERT(hUnit);
#line 378
	D2ASSERT(hSkillCurr);
	if (fLeft)
		D2CommonUnitGetPlayerLeftSkill(hUnit, &nSkill, &nItemId);
	else
		D2CommonUnitGetPlayerRightSkill(hUnit, &nSkill, &nItemId);
	hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nSkill, nItemId);
	if (hSkill && hSkill != hSkillCurr)
	{
		switch ((DWORD)D2CommonSkillsTestUsable(hUnit, hSkill))
		{
		case 2:
		case 7:
			break;
		default:
			SkillsSetCurrent(hUnit, fLeft, nSkill, nItemId);
			return;
		}
	}
	switch ((DWORD)D2CommonSkillsTestUsable(hUnit, hSkillCurr))
	{
	case 2:
	case 7:
		SkillsSetCurrent(hUnit, fLeft, SKILL_ATTACK, -1);
		break;
	}
}

BOOL __fastcall ITEMSModeSwapHands(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult)
{
	UNIT *hItem;
	BYTE bOther;
	void *hInventory;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hWeapon;
	DWORD dwLocIndex;
	BOOL fSetComplete;

#line 2529
	D2ASSERT(ptGame);
#line 2530
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 2535
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 2533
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
	hOpposite = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, bOther);
	if (!hOpposite)
	{
		*pnResult = 1;
		return FALSE;
	}
	D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hOpposite, bOther);
	if (!hOpposite)
	{
		*pnResult = 1;
		return FALSE;
	}
	dwLocIndex = bLoc;
	if (D2CommonINVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, fNoFitTest) != 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hOpposite, hUnit, FALSE, TRUE);
	if (!fNoFitTest && !D2CommonITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hOpposite, hUnit, FALSE);
		SUnitSetEvent(hUnit, 19, NULL);
		return FALSE;
	}
	hWeapon = (UNIT *)D2CommonINVENTORYFindEquippedMatch(hInventory);
	if (hWeapon)
		D2CommonUnitSetPlayerWeaponId(hUnit, hWeapon);
	fSetComplete = D2CommonITEMSTestSetComplete(hUnit, hOpposite);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hOpposite);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hOpposite);
#line 2606
	D2ASSERT(hRemove);
#line 2607
	D2ASSERT(hOpposite == hRemove);
	D2CommonINVENTORYClearLocSlot(hInventory, bOther);
	if (D2CommonITEMSGetType(hRemove) == 19)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, NULL);
	D2CommonINVENTORYSetCursorItem(hInventory, hOpposite);
	hOpposite->dwFlags0 &= ~2;
	D2CommonUnitSetMode(hOpposite, 4);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hOpposite, FALSE);
	if (D2CommonINVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (D2CommonINVENTORYAddItem(hInventory, hItem, 3))
		{
			D2CommonITEMSSetCategory(hItem, bLoc);
			D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hItem->dwFlags0 &= ~2;
			D2CommonUnitSetMode(hItem, 1);
			D2CommonITEMSDataSetPage(hItem, 255);
			D2CommonITEMSDataSetCmdFlags(hItem, 65536, 1);
			D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 2636
			if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 2630
				D2CommonITEMSDataSetFlags(hItem, 16384, 0);
			(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
	}
	D2CommonUnitSetChanged(hUnit, 1);
	return TRUE;
}

void __fastcall ITEMSModeDropBeltOverflow(GAME *ptGame, UNIT *hUnit, UNIT *hBelt)
{
	void *hInventory;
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
		D2CommonBeltTblsGetBelt(D2CommonUnitGetItemCodeValue(hBelt), 0, &tBelt);
	else
		D2CommonBeltTblsGetBelt(2, 0, &tBelt);
	for (i = 0; i < 16; i++)
	{
		hItem = (UNIT *)D2CommonINVENTORYGetBeltSlot(hInventory, i);
		if (i < tBelt.numboxes || !hItem)
			continue;
		dwFlags = 0;
		D2CommonITEMSSetOrClearFlags(&dwFlags, 32, 1);
#line 2688
		SCmdSendItemFromBelt(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit, hItem, dwFlags);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2691
		D2ASSERT(hRemove);
#line 2692
		D2ASSERT(hItem == hRemove);
		D2CommonINVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hItem));
		D2CommonUnitSetMode(hRemove, 4);
		ITEMSModeRemoveItemSkill(hUnit, hItem);
		D2CommonITEMSDataSetPage(hItem, 0);
#line 2698
		if (ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hItem->dwId, 0, 0, TRUE, TRUE, NULL))
			continue;
		D2CommonUnitGetPosition(hUnit, &tFrom);
		hRoom = ITEMSFindDropSpot((GAMEROOM *)D2CommonUnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
		if (!hRoom)
		{
#line 2708
			D2WARN("lost item, oh well");
			continue;
		}
		D2CommonUnitInitPosition(0, hItem, hRoom, tTo.nX, tTo.nY);
		D2CommonUnitSetCollision(hItem, hRoom, tTo.nX, tTo.nY);
		D2CommonAddUnitToRoom(hItem, hRoom);
		if (D2CommonITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
		hItem->dwFlags0 |= 4098;
		D2CommonUnitSetMode(hItem, 3);
		D2CommonITEMSDataSetPage(hItem, 255);
		QuestsItemDropped(ptGame, hUnit, hItem);
		if (D2CommonITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	}
}

BOOL __fastcall ITEMSModeUnequipToCursor(GAME *ptGame, UNIT *hUnit, BYTE bLoc, BOOL fFlag20, int *pnResult)
{
	void *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	int nPlace;
	BOOL fSetComplete;

#line 2740
	D2ASSERT(ptGame);
#line 2741
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 2746
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYGetCursorItem(hInventory))
		return FALSE;
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, bLoc);
	if (!hItem)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
#line 2772
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 2759
	nPlace = D2CommonINVENTORYTestBodyLocPlace(hUnit, bLoc, 0, 0);
	if (nPlace != 3 && nPlace != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hItem, bLoc);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	fSetComplete = D2CommonITEMSTestSetComplete(hUnit, hItem);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2790
	D2ASSERT(hRemove);
#line 2791
	D2ASSERT(hItem == hRemove);
	D2CommonINVENTORYClearLocSlot(hInventory, bLoc);
#line 2795
	if (D2CommonITEMSGetType(hRemove) == 19)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, NULL);
#line 2798
	if (fFlag20)
		D2CommonITEMSDataSetFlags(hItem, 32, 1);
	else
		D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
	ITEMSModeRefreshItems(ptGame, hUnit, 0);
	hItem->dwFlags0 &= ~2;
	D2CommonUnitSetMode(hItem, 4);
	D2CommonITEMSDataSetCmdFlags(hItem, 16, 1);
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 2814
	if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 2807
		D2CommonITEMSDataSetFlags(hItem, 16384, 0);
	(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
	D2CommonUnitSetChanged(hUnit, 1);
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
	void *hInventory;
	UNIT *hWeapon;
	UNIT *hBodyItem;
	UNIT *hRemove;
	BOOL fSetComplete;

#line 2839
	D2ASSERT(ptGame);
#line 2840
	D2ASSERT(hUnit);
	if (bLoc >= 11)
		return FALSE;
	*pnResult = 0;
#line 2848
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 2843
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
	if (D2CommonINVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, fNoFitTest) != 5)
	{
		*pnResult = 0;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	hWeapon = (UNIT *)D2CommonINVENTORYFindEquippedMatch(hInventory);
	if (hWeapon)
		D2CommonUnitSetPlayerWeaponId(hUnit, hWeapon);
	hBodyItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, dwLocIndex);
	D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hBodyItem, dwLocIndex);
	if (hBodyItem->dwMode != 1)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hBodyItem, hUnit, FALSE, TRUE);
	if (!fNoFitTest && !D2CommonITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hBodyItem, hUnit, FALSE);
		SUnitSetEvent(hUnit, 19, NULL);
		return FALSE;
	}
#line 2902
	if (D2CommonITEMSGetType(hItem) == 19)
#line 2884
		ITEMSModeDropBeltOverflow(ptGame, hUnit, hItem);
	fSetComplete = D2CommonITEMSTestSetComplete(hUnit, hBodyItem);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hBodyItem);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBodyItem);
#line 2910
	D2ASSERT(hRemove);
#line 2911
	D2ASSERT(hBodyItem == hRemove);
	D2CommonINVENTORYClearLocSlot(hInventory, dwLocIndex);
	D2CommonINVENTORYSetCursorItem(hInventory, hBodyItem);
	hBodyItem->dwFlags0 &= ~2;
	D2CommonUnitSetMode(hBodyItem, 4);
	D2CommonITEMSDataSetFlags(hBodyItem, 128, 1);
	D2CommonITEMSDataSetCmdFlags(hBodyItem, 32, 1);
	D2CommonITEMSDataSetFlags(hBodyItem, 1, 1);
	if (D2CommonITEMSDataTestFlags(hBodyItem, 16384))
		D2CommonITEMSDataSetFlags(hBodyItem, 16384, 0);
	(void)D2CommonINVENTORYAddDeltaNode(hInventory, hBodyItem);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hBodyItem, FALSE);
	if (D2CommonINVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (D2CommonINVENTORYAddItem(hInventory, hItem, 3))
		{
			D2CommonITEMSSetCategory(hItem, bLoc);
			D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hItem->dwFlags0 &= ~2;
			D2CommonUnitSetMode(hItem, 1);
			D2CommonITEMSDataSetPage(hItem, 255);
			D2CommonITEMSDataSetFlags(hItem, 64, 1);
			D2CommonITEMSDataSetFlags(hItem, 1, 1);
			D2CommonITEMSDataSetCmdFlags(hItem, 32, 1);
			D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 2946
			if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 2940
				D2CommonITEMSDataSetFlags(hItem, 16384, 0);
			(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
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
	void *hInventory;
	UNIT *hOpposite;
	DWORD dwOther;
	UNIT *hRemove;
	UNIT *hSelected;
	BOOL fSetComplete;

#line 2984
	D2ASSERT(ptGame);
#line 2985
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
	if (D2CommonINVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, 0) != 7)
		return FALSE;
	if (!D2CommonITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
		return FALSE;
#line 3024
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	dwRecord = D2CommonUnitGetInvRecordIndex(hUnit, 0, ptGame->fExpansion);
	hInventory = hUnit->ptInventory;
	if (bLoc == 5)
	{
		hOpposite = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 4);
		dwOther = 4;
	}
	else
	{
		hOpposite = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 5);
		dwOther = 5;
	}
	if (!D2CommonINVENTORYTestSlotFits(hInventory, hItem, dwOther, dwRecord))
	{
#line 3039
		PlrModeLogHack("ITEMSDoubleSwapBody failed INVENTORYTestDoubleItemSwap", D2_THIS_FILE, __LINE__);
		*pnResult = 1;
		return FALSE;
	}
#line 3043
	D2ASSERT(hOpposite);
	if (hOpposite->dwMode != 1)
	{
#line 3045
		PlrModeLogHack("ITEMSDoubleSwapBody Opposite item not on body", D2_THIS_FILE, __LINE__);
		*pnResult = 1;
		return FALSE;
	}
	fSetComplete = D2CommonITEMSTestSetComplete(hUnit, hOpposite);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hOpposite);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hOpposite);
#line 3053
	D2ASSERT(hRemove);
#line 3054
	D2ASSERT(hOpposite == hRemove);
	D2CommonINVENTORYClearLocSlot(hInventory, dwOther);
	ITEMSModeRemoveEffects(ptGame, hRemove, hUnit, FALSE, TRUE);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hOpposite, FALSE);
#line 3062
	if (D2CommonINVENTORYPlaceItem(hInventory, hRemove, dwRecord, 0, 0, D2_THIS_FILE, __LINE__))
	{
		if (D2CommonINVENTORYAddItem(hInventory, hRemove, 1))
		{
			D2CommonITEMSDataSetPage(hRemove, 0);
			hRemove->dwFlags0 &= ~2;
			D2CommonINVENTORYSetCursorItem(hInventory, 0);
			D2CommonUnitSetMode(hRemove, 0);
#line 3067
			if (ITEMSModeHasContents(hRemove, D2_THIS_FILE, __LINE__))
				D2CommonITEMSDataSetFlags(hRemove, 1, 1);
#line 3072
			if (D2CommonITEMSDataTestFlags(hRemove, 16384))
#line 3070
				D2CommonITEMSDataSetFlags(hRemove, 16384, 0);
			D2CommonITEMSDataSetCmdFlags(hRemove, 16384, 1);
			D2CommonITEMSDataSetFlags(hRemove, 1, 1);
			(void)D2CommonINVENTORYAddDeltaNode(hInventory, hRemove);
		}
		else
		{
#line 3079
			PlrModeLogHack("ITEMSDoubleSwapBody Could not add item to grid", D2_THIS_FILE, __LINE__);
			*pnResult = 1;
			return FALSE;
		}
	}
	hSelected = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, dwLocIndex);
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
	if (!D2CommonITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hSelected, hUnit, FALSE);
		D2CommonINVENTORYSetCursorItem(hInventory, hItem);
		D2CommonUnitSetMode(hItem, 4);
		D2CommonITEMSDataSetCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM, 1);
		(void)D2CommonINVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
		D2CommonUnitSetChanged(hUnit, 1);
		SUnitSetEvent(hUnit, 19, NULL);
		D2CommonUnitSetChanged(hUnit, 1);
		return FALSE;
	}
	fSetComplete = D2CommonITEMSTestSetComplete(hUnit, hSelected);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hSelected);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hSelected);
#line 3110
	D2ASSERT(hRemove);
#line 3111
	D2ASSERT(hSelected == hRemove);
	D2CommonINVENTORYClearLocSlot(hInventory, dwLocIndex);
	D2CommonINVENTORYSetCursorItem(hInventory, hSelected);
	hSelected->dwFlags0 &= ~2;
	D2CommonUnitSetMode(hSelected, 4);
	D2CommonITEMSDataSetCmdFlags(hSelected, 16, 1);
	D2CommonITEMSDataSetFlags(hSelected, 1, 1);
	if (D2CommonITEMSDataTestFlags(hSelected, 16384))
		D2CommonITEMSDataSetFlags(hSelected, 16384, 0);
	(void)D2CommonINVENTORYAddDeltaNode(hInventory, hSelected);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hSelected, FALSE);
	if (D2CommonINVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (D2CommonINVENTORYAddItem(hInventory, hItem, 3))
		{
			D2CommonITEMSSetCategory(hItem, bLoc);
			D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hItem->dwFlags0 &= ~2;
			D2CommonUnitSetMode(hItem, 1);
			D2CommonITEMSDataSetPage(hItem, 255);
			D2CommonITEMSDataSetFlags(hItem, 8, 1);
			D2CommonITEMSDataSetCmdFlags(hItem, 8, 1);
			D2CommonITEMSDataSetFlags(hItem, 1, 1);
			if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
				D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 3144
			if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 3140
				D2CommonITEMSDataSetFlags(hItem, 16384, 0);
			(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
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

static __inline BOOL ITEMSModeSkillUsable(UNIT *hUnit, void *hSkill)
{
	switch (D2CommonSkillsTestUsable(hUnit, hSkill))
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
	void *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	void *hSkill;
	void *hLeftSkill;
	void *hRightSkill;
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
#line 3215
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3220
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hInventory = hUnit->ptInventory;
	D2CommonUnitTakePlayerSwapLeftSkill(hUnit, &nLeftSkill, &nLeftItemId);
	D2CommonUnitTakePlayerSwapRightSkill(hUnit, &nRightSkill, &nRightItemId);
	D2CommonUnitSyncPlayerSwapRightSkill(hUnit);
	D2CommonUnitSyncPlayerSwapLeftSkill(hUnit);
	for (i = 0; i < 4; i++)
	{
		atSlot[i].hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, atSlot[i].nLoc);
		if (atSlot[i].hItem)
		{
			D2CommonINVENTORYGetEquipField(hUnit, hInventory, &atSlot[i].hItem, atSlot[i].nLoc);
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
			D2CommonINVENTORYOfferRemoveDelta(hInventory, atSlot[i].hItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, atSlot[i].hItem);
		if (!hRemove || hRemove != atSlot[i].hItem)
		{
			*pnResult = 1;
			return FALSE;
		}
		D2CommonINVENTORYClearLocSlot(hInventory, atSlot[i].nLoc);
		D2CommonITEMSDataSetPage(hRemove, 255);
		D2CommonITEMSDataSetCmdFlags(hRemove, 2097152, 1);
		D2CommonITEMSDataSetFlags(hRemove, 1, 1);
#line 3275
		if (D2CommonITEMSDataTestFlags(hRemove, 16384))
			D2CommonITEMSDataSetFlags(hRemove, 16384, 0);
		(void)D2CommonINVENTORYAddDeltaNode(hInventory, hRemove);
	}
	for (i = 0; i < 4; i++)
	{
		hItem = atSlot[i].hItem;
		if (!hItem)
			continue;
		if (!D2CommonINVENTORYSetLocSlot(hInventory, hItem, atSlot[i].nNewLoc))
		{
			*pnResult = 1;
			return FALSE;
		}
		if (!D2CommonINVENTORYAddItem(hInventory, hItem, atSlot[i].nPage))
		{
			*pnResult = 1;
			return FALSE;
		}
		D2CommonITEMSSetCategory(hItem, atSlot[i].nNewLoc);
		if (atSlot[i].nNewLoc == 4 || atSlot[i].nNewLoc == 5)
		{
			D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			D2CommonITEMSDataSetFlags(hItem, 64, 1);
		}
		else
			D2CommonITEMSDataSetFlags(hItem, 128, 1);
		hItem->dwFlags0 &= ~2;
		D2CommonUnitSetMode(hItem, 1);
		D2CommonITEMSDataSetFlags(hItem, 1, 1);
		D2CommonITEMSDataSetCmdFlags(hItem, 2097152, 1);
		D2CommonITEMSDataSetFlags(hItem, 1, 1);
		if (i < 2)
			ITEMSModeUpdateWeaponSkills(hUnit);
	}
	ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
	ITEMSModeRefreshItems(ptGame, hUnit, 1);
	hLeftSkill = (void *)D2CommonSkillsFindByKey(hUnit, nLeftSkill, nLeftItemId);
	hRightSkill = (void *)D2CommonSkillsFindByKey(hUnit, nRightSkill, nRightItemId);
#line 3331
	hClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
#line 3332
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
		hSkill = (void *)D2CommonUnitGetLeftSkill(hUnit);
		if (hSkill)
		{
			nSkill = D2CommonSkillsGetNodeType(hSkill);
			nItemId = D2CommonSkillsGetNodeItemId(hSkill);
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
		hSkill = (void *)D2CommonUnitGetRightSkill(hUnit);
		if (hSkill)
		{
			nSkill = D2CommonSkillsGetNodeType(hSkill);
			nItemId = D2CommonSkillsGetNodeItemId(hSkill);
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
	void *hInventory;

	DWORD dwX;
	DWORD dwY;

#line 3376
	D2ASSERT(ptGame);
#line 3377
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3382
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 3380
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4)
		return FALSE;
	hGridItem = SUnitFind(ptGame, UNIT_ITEM, dwGridItemId);
	if (!hGridItem || hGridItem->eType != UNIT_ITEM)
		return FALSE;
	bPage = D2CommonITEMSDataGetPage(hGridItem);
	if (bPage == 3)
	{
		if (!sgfCubeClassFound)
		{
			if (!D2CommonItemTblsFindItemByCode(544763746, &sgnCubeClass))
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
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
#line 3458
	D2ASSERT(hRemove);
#line 3459
	D2ASSERT(hGridItem == hRemove);
	if (D2CommonITEMSTestCharmActive(hGridItem, hUnit))
		ITEMSModeRemoveEffects(ptGame, hGridItem, hUnit, FALSE, TRUE);

#line 3464
	D2CommonINVENTORYRemoveItemAt(hInventory, D2CommonUnitGetX(hGridItem), D2CommonUnitGetY(hGridItem), D2CommonUnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion), 0, bPage);
	D2CommonITEMSDataSetPage(hGridItem, 255);
	D2CommonINVENTORYSetCursorItem(hInventory, hGridItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hGridItem, FALSE);
	D2CommonITEMSDataSetSwapPage(hGridItem, bPage);
	hGridItem->dwFlags0 &= ~2;
	D2CommonUnitSetMode(hGridItem, 4);
	D2CommonITEMSDataSetCmdFlags(hGridItem, 262144, 1);
#line 3472
	if (ITEMSModeHasContents(hGridItem, D2_THIS_FILE, __LINE__))
		D2CommonITEMSDataSetFlags(hGridItem, 1, 1);
#line 3477
	if (D2CommonITEMSDataTestFlags(hGridItem, 16384))
#line 3474
		D2CommonITEMSDataSetFlags(hGridItem, 16384, 0);
	(void)D2CommonINVENTORYAddDeltaNode(hInventory, hGridItem);
	if (D2CommonINVENTORYPlaceItemAt(hInventory, hItem, nX, nY, D2CommonUnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion), 0, bPage))
	{
		D2CommonITEMSDataSetSwapPage(hItem, 0);
		D2CommonITEMSDataSetPage(hItem, bPage);
		D2CommonUnitSetX(hItem, nX);
		D2CommonUnitSetY(hItem, nY);
		if (D2CommonINVENTORYAddItem(hInventory, hItem, 1))
		{
			hItem->dwFlags0 &= ~2;
			if (hUnit->eType == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			if (D2CommonITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			D2CommonUnitSetMode(hItem, 0);
			if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
				D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 3516
			if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 3517
				D2CommonITEMSDataSetFlags(hItem, 16384, 0);
			D2CommonITEMSDataSetCmdFlags(hItem, 262144, 1);
			(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
			if (bPage == 2)
				PlrTradeAddItem(ptGame, hUnit, hItem);
			D2CommonUnitSetChanged(hUnit, 1);
			if (D2CommonITEMSTestCharmActive(hGridItem, hUnit))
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
	void *hInventory;
	UNIT *hRemove;
	BYTE bPage;
	DWORD dwRecord;
	DWORD dwX;
	DWORD dwY;

#line 3552
	D2ASSERT(ptGame);
#line 3553
	D2ASSERT(hUnit);
	hItem->dwFlags0 &= ~2;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 3559
	D2ASSERT(hRemove);
#line 3560
	D2ASSERT(hItem == hRemove);
	bPage = D2CommonITEMSDataGetPage(hItem);
	dwRecord = D2CommonUnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);

	D2CommonINVENTORYRemoveItemAt(hInventory, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), dwRecord, 0, bPage);
	D2CommonITEMSDataSetPage(hItem, 255);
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
	D2CommonITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendItemFromBelt(ptClient, hUnit, hItem, dwFlags);
	ITEMSModeFreeBeltItem(ptGame, hUnit, hItem);
}

static int __fastcall ITEMSModeGetTomeSkill(UNIT *hItem)
{
	BOOKSTXT *pSuffix;
	int nSkill;

	nSkill = -1;
#line 3603
	if (D2CommonITEMSIsA(hItem, 18))
	{
		pSuffix = (BOOKSTXT *)D2CommonItemTblsGetBook(D2CommonITEMSDataGetMagicSuffixAt(hItem, 0));
#line 3605
		D2ASSERT(pSuffix);
		nSkill = pSuffix->skillbookoffset;
	}
#line 3607
	else if (D2CommonITEMSIsA(hItem, 22))
	{
		pSuffix = (BOOKSTXT *)D2CommonItemTblsGetBook(D2CommonITEMSDataGetMagicSuffixAt(hItem, 0));
#line 3612
		D2ASSERT(pSuffix);
		nSkill = pSuffix->skillscrolloffset;
	}
	return nSkill;
}

#define ITEMSModeIsEmptyTome(hItem) \
	(D2CommonITEMSGetType(hItem) == 18 && D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY) <= 0)

#define ITEMSModeSendUseFailed(hUnit, hTarget) \
	SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)(hTarget)->eType, (hTarget)->dwId)

#line 3570
static __inline void ITEMSModeUseItemRemove(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	CLIENT *ptClient;
	DWORD dwFlags;

#line 3577
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwFlags = 0;
	D2CommonITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
	ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
}

BOOL __fastcall ITEMSModeUseItemOnItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwTargetId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hTarget;
	DWORD dwTargetMode;
	int nQuantity;
	int nSkill;
	CLIENT *ptClient;
	void *hInventory;

#line 3648
	D2ASSERT(ptGame);
#line 3649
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
#line 3661
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hTarget->eType != UNIT_ITEM)
		return FALSE;
	hInventory = hUnit->ptInventory;
	if (D2CommonINVENTORYGetCursorItem(hInventory))
		return FALSE;
	dwTargetMode = hTarget->dwMode;
	if (hItem->dwMode != 0 && hItem->dwMode != 1)
	{
		if (dwTargetMode == ITEM_MODE_INVBELT)
		{
#line 3699
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 3676
			ITEMSModeUseUpBeltItem(ptGame, hUnit, hTarget);
		}
		else if (dwTargetMode == 0)
		{
#line 3702
			if (D2CommonITEMSGetType(hTarget) == 18)
#line 3681
			{
				nQuantity = (DWORD)D2CommonStatsUnitGetValue(hTarget, STAT_QUANTITY) - 1;
#line 3704
				D2ASSERT(nQuantity >= 0);
				D2CommonStatsUnitSetValue(hTarget, STAT_QUANTITY, nQuantity);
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
#line 3716
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 3717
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
#line 3731
				ITEMSModeSendUseFailed(hUnit, hTarget);
#line 3733
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 3735
		}
		else if (dwTargetMode == 0)
		{
			DWORD dwFlags;
			BOOL fUsedUp;

			fUsedUp = TRUE;
#line 3736
			if (D2CommonITEMSGetType(hTarget) == 18)
#line 3743
			{
				nSkill = ITEMSModeGetTomeSkill(hTarget);
				if (nSkill != -1 && D2CommonStatsUnitGetValue(hTarget, STAT_QUANTITY) > 0)
				{
					D2CommonStatsUnitAddValue(hTarget, STAT_QUANTITY, -1);
					nQuantity = D2CommonStatsUnitGetValue(hTarget, STAT_QUANTITY);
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
#line 3755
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

#line 500
void __fastcall ITEMSModeUseBookCharge(UNIT *hUnit, int nSkill)
{
	void *hSkill;
	int nCount;
	void *hRightSkill;
	hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nSkill, -1);
	if (hSkill)
	{
	nCount = D2CommonSkillsGetNodeCount(hSkill);
	nCount--;
	if (nCount <= 0)
	{
		hRightSkill = (void *)D2CommonUnitGetRightSkill(hUnit);
		if (hRightSkill == hSkill)
			SkillsSetCurrent(hUnit, FALSE, SKILL_ATTACK, -1);
		nCount = 0;
	}
	D2CommonSkillsSetNodeCount(hSkill, nCount);
#line 3635
	SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount); }
	else
#line 3637
		D2ASSERT(0);
}

#define ITEMSModeSpendSkillCharge(hUnit, nSkill) \
	{ \
		void *hSkill; \
		int nCount; \
		hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nSkill, -1); \
		if (hSkill) \
		{ \
			nCount = D2CommonSkillsGetNodeCount(hSkill) - 1; \
			if (nCount <= 0) \
			{ \
				if ((void *)D2CommonUnitGetRightSkill(hUnit) == hSkill) \
					SkillsSetCurrent(hUnit, FALSE, SKILL_ATTACK, -1); \
				nCount = 0; \
			} \
			D2CommonSkillsSetNodeCount(hSkill, nCount); \
			SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount); \
		} \
	}

BOOL __fastcall ITEMSModeUseItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwX, DWORD dwY, int *pnResult)
{
	void *pInventory;
	UNIT *hItem;
	int nSkill;
	GAMEITEMSTXT *ptItemStats;
	void *ptQuest;

#line 3771
	D2ASSERT(ptGame);
#line 3772
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3777
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 3775
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	pInventory = hUnit->ptInventory;
	if (D2CommonINVENTORYGetCursorItem(pInventory))
		return FALSE;
	if (hItem->dwMode != 0 || !D2CommonITEMSGetTypeUseable(hItem))
	{
		*pnResult = 1;
		return FALSE;
	}
#line 3803
	if (ITEMSModeIsEmptyTome(hItem))
		return FALSE;
	if (PlrTradeIsTrading(ptGame, hUnit))
		return FALSE;
	if (SkillsItemUseSpell(ptGame, hUnit, hItem, hItem, dwX, dwY))
	{
#line 3814
		if (D2CommonITEMSGetType(hItem) == 18)
#line 3798
		{
			nSkill = ITEMSModeGetTomeSkill(hItem);
			if (nSkill != -1 && D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY) > 0)
			{
				D2CommonStatsUnitAddValue(hItem, STAT_QUANTITY, -1);
#line 3819
				SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STAT_QUANTITY, D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY));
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
	ptItemStats = (GAMEITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	ptQuest = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (ptItemStats->code == 544437089)
	{
#line 3854
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		if (D2CommonStepTestGridBit(ptQuest, 9, 5))
		{
			D2CommonQuestRecordClearBit(ptQuest, 9, 5);
			D2CommonStatsUnitAddValue(hUnit, 5, 1);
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
		if (D2CommonStepTestGridBit(ptQuest, 20, 5))
		{
			D2CommonQuestRecordClearBit(ptQuest, 20, 5);
			D2CommonStatsUnitAddValue(hUnit, 7, 5120);
			D2CommonStatsUnitAddValue(hUnit, 6, 5120);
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
		if (D2CommonStepTestGridBit(ptQuest, 37, 8) && !D2CommonStepTestGridBit(ptQuest, 37, 7))
		{
			D2CommonQuestRecordSetBit(ptQuest, 37, 7);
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
	void *hInventory;
	int nSrcValue;
	int nDstValue;
	int nMaxStack;
	int nQuantity;
	int nDurability;

	hInventory = hUnit->ptInventory;
	nSrcValue = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
#line 3959
	D2ASSERT(nSrcValue >= 0);
	nDstValue = D2CommonStatsUnitGetValue(hTarget, STAT_QUANTITY);
#line 3961
	D2ASSERT(nDstValue >= 0);
	nMaxStack = D2CommonITEMSGetTypeMaxStack(hTarget);
#line 3963
	D2ASSERT(nMaxStack >= 0);
	if (nDstValue + nSrcValue > nMaxStack)
	{
		D2CommonStatsUnitSetValue(hTarget, STAT_QUANTITY, nMaxStack);
#line 3969
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STAT_QUANTITY, nMaxStack);
		nQuantity = nDstValue - nMaxStack + nSrcValue;
#line 3972
		D2ASSERT(nQuantity >= 0);
		D2CommonStatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
#line 3975
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STAT_QUANTITY, nQuantity);
#line 3976
		if (D2CommonITEMSGetType(hItem) == 18)
			if (D2CommonITEMSGetType(hTarget) == 18)
				ITEMSModeAddBookCharges(hUnit, hTarget, D2CommonITEMSGetTypeMaxStack(hTarget) - nDstValue);
		return TRUE;
	}
	nQuantity = nDstValue + nSrcValue;
	if (D2CommonITEMSTestTypeHasDurability(hItem))
	{
		nDurability = D2CommonStatsUnitGetValue(hItem, 72);
		if (nDurability < D2CommonStatsUnitGetValue(hTarget, 72))
		{
			D2CommonStatsUnitSetValue(hTarget, 72, nDurability);
#line 3996
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, 72, nDurability);
		}
	}
#line 4002
	D2ASSERT(nQuantity >= 0);
	D2CommonStatsUnitSetValue(hTarget, STAT_QUANTITY, nQuantity);
#line 4005
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STAT_QUANTITY, nQuantity);
#line 4006
	if (D2CommonITEMSGetType(hItem) == 18)
		if (D2CommonITEMSGetType(hTarget) == 18)
			ITEMSModeAddBookCharges(hUnit, hTarget, nSrcValue);
	D2CommonINVENTORYSetCursorItem(hInventory, 0);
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
#line 4031
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 4036
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 4034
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
	if (D2CommonITEMSDataGetPage(hTarget) == 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (!D2CommonITEMSTestCanStack(hItem, hTarget))
		return FALSE;
	if (hItem->dwClassId == hTarget->dwClassId)
	{
		if (D2CommonITEMSTestCanStack(hItem, hTarget) && ITEMSModeStackOnto(ptGame, hUnit, hItem, hTarget))
			D2CommonITEMSDataSetFlags(hTarget, 8, 1);
		D2CommonITEMSDataSetCmdFlags(hTarget, 256, 1);
		(void)D2CommonINVENTORYAddDeltaNode(hUnit->ptInventory, hTarget);
		D2CommonUnitSetChanged(hUnit, 1);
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
	void *hInventory;

#line 4174
	D2ASSERT(ptGame);
#line 4175
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 4180
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 4178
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
	if (!D2CommonITEMSGetTypeBelt(hItem))
		goto fail;
	hInventory = hUnit->ptInventory;
	if (fAnywhere)
	{
		if (!D2CommonINVENTORYAddBeltItem(hInventory, hItem))
			goto fail;
	}
	else
	{
		BYTE bInvWidth;
		BYTE bInvHeight;
#line 4213
		D2CommonITEMSGetTypeInvWidthHeight(hItem, &bInvWidth, &bInvHeight, D2_THIS_FILE, __LINE__);
		if (!D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, dwSlot))
			goto fail;
		D2CommonITEMSDataSetPage(hItem, 255);
	}
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
	{
		D2CommonINVENTORYSetCursorItem(hInventory, 0);
		if (hUnit->eType == UNIT_PLAYER)
			ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
		hItem->dwFlags0 &= ~2;
		if (D2CommonITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		D2CommonUnitSetMode(hItem, ITEM_MODE_INVBELT);
		D2CommonITEMSDataSetPage(hItem, 255);
		D2CommonITEMSDataSetCmdFlags(hItem, 1024, 1);
		D2CommonUnitSetChanged(hUnit, 1);
		(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
		return TRUE;
	}
	*pnResult = 1;
fail:
	return FALSE;
}

BOOL __fastcall ITEMSModeTakeFromBelt(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	void *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD nSlot;

#line 4252
	D2ASSERT(ptGame);
#line 4253
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 4258
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYGetCursorItem(hInventory))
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
#line 4275
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 4291
	D2ASSERT(hRemove);
#line 4292
	D2ASSERT(hItem == hRemove);
	nSlot = D2CommonUnitGetX(hItem);
	D2CommonINVENTORYClearBeltSlot(hInventory, nSlot);
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
	hItem->dwFlags0 &= ~2;
	if (D2CommonITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
	D2CommonUnitSetMode(hItem, 4);
	D2CommonITEMSDataSetCmdFlags(hItem, 2048, 1);
	D2CommonUnitSetChanged(hUnit, 1);
	(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
	if (D2CommonITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	ITEMSModeBeltShiftDown(ptGame, hUnit, nSlot);
	return TRUE;
}

BOOL __fastcall ITEMSModeSwapBeltItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwBeltItemId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hBeltItem;
	UNIT *hRemove;
	void *hInventory;

#line 4326
	D2ASSERT(ptGame);
#line 4327
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 4332
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 4330
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4 || !D2CommonITEMSGetTypeBelt(hItem))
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
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBeltItem);
#line 4372
	D2ASSERT(hRemove);
#line 4373
	D2ASSERT(hBeltItem == hRemove);
	D2CommonINVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hBeltItem));
	D2CommonINVENTORYSetCursorItem(hInventory, hBeltItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hBeltItem, FALSE);
	hBeltItem->dwFlags0 &= ~2;
	if (D2CommonITEMSGetType(hBeltItem) == 13)
		ITEMSModeRemoveEffects(ptGame, hBeltItem, hUnit, FALSE, TRUE);
	D2CommonUnitSetMode(hBeltItem, 4);
	D2CommonITEMSDataSetCmdFlags(hBeltItem, 4096, 1);
	(void)D2CommonINVENTORYAddDeltaNode(hInventory, hBeltItem);
	if (D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hBeltItem)))
	{
		D2CommonUnitSetX(hItem, D2CommonUnitGetX(hBeltItem));
		D2CommonUnitSetY(hItem, 0);
		if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
		{
			if (hUnit->eType == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			hItem->dwFlags0 &= ~2;
			if (D2CommonITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			D2CommonUnitSetMode(hItem, ITEM_MODE_INVBELT);
			D2CommonITEMSDataSetPage(hItem, 255);
			D2CommonITEMSDataSetCmdFlags(hItem, 4096, 1);
			(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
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
	void *hInventory;
	UNIT *hRemove;

	hItem->dwFlags0 &= ~2;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 4424
	D2ASSERT(hRemove);
#line 4425
	D2ASSERT(hItem == hRemove);
	D2CommonINVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hItem));
	ITEMSFree(ptGame, hItem);
}

void __fastcall ITEMSModeBeltShiftDown(GAME *ptGame, UNIT *hUnit, DWORD dwSlot)
{
	void *hInventory;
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
		hItem = (UNIT *)D2CommonINVENTORYGetBeltSlot(hInventory, nIndex);
		if (hItem)
		{
			if (nTo != nRow)
			{
				D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, nToIndex);
				D2CommonITEMSDataSetFlags(hItem, 1024, 1);
				D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 4462
				if (D2CommonITEMSDataTestFlags(hItem, 16384))
					D2CommonITEMSDataSetFlags(hItem, 16384, 0);
				D2CommonUnitSetChanged(hUnit, 1);
				(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
				D2CommonINVENTORYClearBeltSlot(hInventory, nIndex);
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
	void *pInventory;
	UNIT *hItem;
	UNIT *hTarget;
	UNIT *hPet;
	int nSkill;
	DWORD dwSlot;

#line 4515
	D2ASSERT(ptGame);
#line 4516
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 4521
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 4519
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	pInventory = hUnit->ptInventory;
	if (D2CommonINVENTORYGetCursorItem(pInventory))
		return FALSE;
	if (hItem->dwMode != ITEM_MODE_INVBELT || !D2CommonITEMSGetTypeUseable(hItem))
	{
		*pnResult = 1;
		return FALSE;
	}
	if (PlrTradeIsTrading(ptGame, hUnit))
		return FALSE;
	hTarget = hUnit;
	if (fToMerc && hUnit->eType == UNIT_PLAYER && ptGame->fExpansion && (D2CommonITEMSIsA(hItem, 76) || D2CommonITEMSIsA(hItem, 81) || D2CommonITEMSIsA(hItem, 80)))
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
#line 4543
	dwSlot = D2CommonUnitGetX(hItem);
	ITEMSModeUseUpBeltItem(ptGame, hUnit, hItem);
	ITEMSModeBeltShiftDown(ptGame, hUnit, dwSlot);
	return TRUE;
}

void __fastcall ITEMSModeMarkHandItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;

	hInventory = hUnit->ptInventory;
#line 4601
	if (D2CommonITEMSDataTestFlags(hItem, 16) || !hInventory)
#line 4569
		return;
#line 4604
	D2ASSERT(!ITEMSDataTestCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM));
	ITEMSModeIdentifyItem(ptGame, hItem, hUnit);
	D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 4610
	if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 4608
		D2CommonITEMSDataSetFlags(hItem, 16384, 0);
	(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
	D2CommonUnitSetChanged(hUnit, 1);
	SUnitSetEvent(hUnit, 6, hUnit);
}

#line 4614
BOOL __fastcall ITEMSModeFreeCursorItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	CLIENT *ptClient;
	DWORD dwFlags;

	hInventory = hUnit->ptInventory;
	if (!hItem || (UNIT *)D2CommonINVENTORYGetCursorItem(hInventory) != hItem)
		return FALSE;
#line 4627
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwFlags = 0;
	D2CommonITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendCursorCleared(ptClient, hUnit);
	D2CommonINVENTORYSetCursorItem(hInventory, 0);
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
	void *hInventory;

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
		if (!D2CommonITEMSDataTestFlags(hItem, 16))
			return FALSE;
		if (fCheckMode && hItem->dwMode != 0 && hItem->dwMode != 1)
			return FALSE;
		if (hGem->eType != UNIT_ITEM || hItem->eType != UNIT_ITEM)
			return FALSE;
		if (!D2CommonITEMSIsGem(hGem))
			return FALSE;
#line 4703
		if (!D2CommonITEMSDataTestFlags(hGem, 16))
			return FALSE;
#line 4704
		if (!D2CommonITEMSDataTestFlags(hItem, 2048))
			return FALSE;
		if (!D2CommonITEMSGetTypeHasInv(hItem))
			return FALSE;
		hInventory = hItem->ptInventory;
#line 4711
		D2ASSERT(hInventory);
		if (D2CommonINVENTORYGetCategoryListCount(hInventory) >= D2CommonITEMSCurGemSockets(hItem))
			return FALSE;
		if (D2CommonINVENTORYAddItem(hInventory, hGem, 1))
		{
			hGem->dwFlags0 &= ~2;
			if (fClearCursor && hUnit)
				D2CommonINVENTORYSetCursorItem(hUnit->ptInventory, 0);
			ITEMSModeApplyEffects(ptGame, hGem, hItem, FALSE);
			D2CommonStatsUnitRebuildExport(hGem, hItem);
			D2CommonUnitSetMode(hGem, 6);
			if (D2CommonITEMSGetRuneWord(hItem))
			{
				D2CommonITEMSCalculateRuneItemMods(hItem, hGem, 0);
				ITEMSStartRepair(ptGame, hItem);
				ITEMSStartReplenish(ptGame, hItem);
				ITEMSModeRefreshItems(ptGame, hUnit, 1);
				fSend = TRUE;
			}
			if (fSend)
			{
				D2CommonITEMSDataSetFlags(hItem, 1, 1);
#line 4740
				if (D2CommonITEMSDataTestFlags(hItem, 16384))
#line 4741
					D2CommonITEMSDataSetFlags(hItem, 16384, 0);
				if (hUnit)
				{
					D2CommonUnitSetChanged(hUnit, 1);
					(void)D2CommonINVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
				}
			}
			return TRUE;
		}
#line 4750
		D2ASSERT(0);
	}
	*pnResult = 1;
	return FALSE;
}

BOOL __fastcall ITEMSModeScrollToTome(GAME *ptGame, UNIT *hUnit, DWORD dwScrollId, DWORD dwTomeId, int *pnResult)
{
	UNIT *hScroll;
	UNIT *hTome;
	void *hInventory;
	void *hCursorInventory;
	CLIENT *ptClient;

	GAMEROOM *hRoom;

#line 4760
	D2ASSERT(ptGame);
#line 4761
	D2ASSERT(hUnit);
#line 4764
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 4763
	*pnResult = 0;
	hScroll = SUnitFind(ptGame, UNIT_ITEM, dwScrollId);
	if (!hScroll)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hScroll->eType != UNIT_ITEM)
		return FALSE;
#line 4784
	if ((hScroll->dwMode != 3 && hScroll->dwMode != 4) || !D2CommonITEMSIsA(hScroll, 22))
#line 4773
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
#line 4803
	if (hTome->dwMode != 0 || D2CommonITEMSGetType(hTome) != 18)
#line 4785
	{
		*pnResult = 1;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
#line 4811
	D2ASSERT(hInventory);

	if (D2CommonITEMSDataGetMagicSuffixAt(hScroll, 0) == D2CommonITEMSDataGetMagicSuffixAt(hTome, 0))
	{
		if (D2CommonStatsUnitGetValue(hTome, STAT_QUANTITY) >= (int)D2CommonITEMSGetTypeMaxStack(hTome))
			return FALSE;
		hCursorInventory = hUnit->ptInventory;
		if ((UNIT *)D2CommonINVENTORYGetCursorItem(hCursorInventory) == hScroll)
		{ DWORD dwFlags;
#line 4627
			ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
			dwFlags = 0;
			D2CommonITEMSSetOrClearFlags(&dwFlags, 32, 1);
			SCmdSendCursorCleared(ptClient, hUnit);
			D2CommonINVENTORYSetCursorItem(hCursorInventory, 0);
			ITEMSFree(ptGame, hScroll);
		}
		else
		{
			hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hScroll);
			if (hRoom)
			{
				D2CommonDungeonRoomAddNode(hRoom, hScroll->eType, hScroll->dwId);
				D2CommonUnitClearCollision(hScroll);
				D2CommonUnitRoomRemoveUnit(hScroll);
			}
			hScroll->dwFlags0 &= ~2;
			ITEMSFree(ptGame, hScroll);
			D2CommonINVENTORYSetCursorItem(hInventory, 0);
		}
		D2CommonStatsUnitAddValue(hTome, STAT_QUANTITY, 1);

#line 4830
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTome, 1, STAT_QUANTITY, D2CommonStatsUnitGetValue(hTome, STAT_QUANTITY));
		ITEMSModeAddBookCharges(hUnit, hTome, 1);
		return TRUE;
	}
#line 4834
	D2ASSERT(0);
	*pnResult = 1;
	return FALSE;
}

BOOL __fastcall ITEMSModePutInCube(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwCubeId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hCube;

#line 4844
	D2ASSERT(ptGame);
#line 4845
	D2ASSERT(hUnit);
#line 4848
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 4847
	*pnResult = 0;
	hCube = SUnitFind(ptGame, UNIT_ITEM, dwCubeId);
	if (!hCube || hCube->dwMode != 0 || D2CommonITEMSGetTypeCode(hCube) != 544763746)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (PlrTradeIsTrading(ptGame, hUnit) && D2CommonITEMSDataGetPage(hCube))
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
	D2CommonITEMSDataSetPage(hItem, 3);
#line 4913
	ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hItem->dwId, 0, 0, TRUE, TRUE, NULL);
	return TRUE;
}

BOOL __fastcall ITEMSModeEquipFromGrid(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc)
{
	UNIT *hGridItem;
	UNIT *hRemove;
	void *hInventory;
	DWORD dwRecord;

#line 4923
	D2ASSERT(ptGame);
#line 4924
	D2ASSERT(hUnit);
#line 4927
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 4926
	hGridItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hGridItem || hGridItem->eType != UNIT_ITEM || hGridItem->dwMode != 0)
		return FALSE;
	if (!D2CommonITEMSTestFitsInventorySpace(hGridItem, hUnit, 0, 0, 0, 0))
		return FALSE;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
#line 4951
	D2ASSERT(hRemove);
#line 4952
	D2ASSERT(hGridItem == hRemove);
	dwRecord = D2CommonUnitGetInvRecordIndex(hUnit, 0, ptGame->fExpansion);

#line 4954
	D2CommonINVENTORYRemoveItemAt(hInventory, D2CommonUnitGetX(hGridItem), D2CommonUnitGetY(hGridItem), dwRecord, 0, 0);
	D2CommonITEMSDataSetPage(hGridItem, 255);
	if (D2CommonINVENTORYSetLocSlot(hInventory, hGridItem, bLoc))
	{
		if (D2CommonINVENTORYAddItem(hInventory, hGridItem, 3))
		{
			D2CommonITEMSSetCategory(hGridItem, bLoc);
			D2CommonINVENTORYOfferAddDelta(hInventory, hGridItem);
			D2CommonINVENTORYSetCursorItem(hInventory, 0);
#line 4962
			D2WARN(!ITEMSIsA(hGridItem,ITEMTYPE_CHARM));
			ITEMSModeApplyEffects(ptGame, hGridItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hGridItem->dwFlags0 &= ~2;
			D2CommonUnitSetMode(hGridItem, 1);
			D2CommonITEMSDataSetPage(hGridItem, 255);
			D2CommonITEMSDataSetCmdFlags(hGridItem, 32768, 1);
			if (ITEMSModeHasContents(hGridItem, D2_THIS_FILE, __LINE__))
				D2CommonITEMSDataSetFlags(hGridItem, 1, 1);
#line 4975
			if (D2CommonITEMSDataTestFlags(hGridItem, 16384))
#line 4976
				D2CommonITEMSDataSetFlags(hGridItem, 16384, 0);
			(void)D2CommonINVENTORYAddDeltaNode(hInventory, hGridItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			D2CommonUnitSetChanged(hUnit, 1);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
			return TRUE;
		}
		D2CommonINVENTORYClearLocSlot(hInventory, bLoc);
#line 4985
		D2ASSERT(0);
	}
#line 4988
	D2ASSERT(0);
	return FALSE;
}

#line 4998
static BOOL __fastcall ITEMSModeReplenishStat(GAME *ptGame, UNIT *hItem, int eStat, int nStat, int nMax)
{
	int nRate;
	int nValue;
	int nOwnerId;
	int nDelay;
	UNIT *hOwner;

#line 5001
	D2ASSERT(eStat < 255);
	nRate = D2CommonStatsUnitGetValue(hItem, eStat);
	if (!nRate)
		return FALSE;
	nValue = D2CommonStatsUnitGetValue(hItem, nStat) + 1;
	if (nValue <= nMax)
	{
		D2CommonStatsUnitSetValue(hItem, nStat, nValue);
		nOwnerId = D2CommonITEMSDataGetOwnerId(hItem);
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
	if (!D2CommonITEMSDataTestFlags(hItem, 256) && D2CommonITEMSTestTypeHasDurability(hItem) && ITEMSModeReplenishStat(ptGame, hItem, 252, 72, D2CommonStatsUnitCalcMaxDurability(hItem)))
		return;
	if (D2CommonITEMSGetTypeStackable(hItem))
		ITEMSModeReplenishStat(ptGame, hItem, 253, 70, D2CommonITEMSGetTypeMaxStack(hItem));
}

extern void __fastcall ITEMSModeEventExpireI(GAME *ptGame, UNIT *hUnit); __inline void __fastcall ITEMSModeEventExpireI(GAME *ptGame, UNIT *hUnit)
{
	D2CommonStatsUnitExpireLists(hUnit, ptGame->nFrame);
}

#line 5048
typedef void (__fastcall *PFNITEMEVENT)(GAME *ptGame, UNIT *hUnit); extern const DWORD PLACEHOLDER_UnreferencedData_6fd2ae24 = 543388464;
static const PFNITEMEVENT scpfnEventFunctions[NUM_EVENTS] =
{
	NULL, NULL, NULL, ITEMSModeEventReplenish, (PFNITEMEVENT)A2Q2UnitKilled, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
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
	void *ptNode;
	UNIT *hItem;
	int nQuantity;

#line 5112
	D2ASSERT(ptGame);
#line 5113
	D2ASSERT(hUnit);
	{
#line 5116
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 5116
		ptNode = D2CommonINVENTORYGetCategoryListHead(ITEMSModeGetItemInventory(hUnit));
		if (ptNode) while (1)
		{
			hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
#line 5124
			if (D2CommonITEMSIsA(hItem, 41))
#line 5121
			{
				if (!D2CommonITEMSDataGetPage(hItem))
				{
					if (D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY) - 1 > 0)
					{
						D2CommonStatsUnitAddValue(hItem, STAT_QUANTITY, -1);
						nQuantity = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
#line 5130
						SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STAT_QUANTITY, nQuantity);
						return TRUE;
					}
					ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
					return TRUE;
				}
			}
			ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
			if (!ptNode)
				break;
		}
		return FALSE; }
}
#line 5142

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
#line 5151
	D2ASSERT(hUnit);
#line 5152
	D2ASSERT(hItem);
#line 5153
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptOldItemStats = (GAMEITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 5159
	D2ASSERT(ptOldItemStats);
	if (ptOldItemStats->Transmogrify)
	{
		ptNewItemStats = (GAMEITEMSTXT *)D2CommonItemTblsFindItemByCode(ptOldItemStats->TMogType, &nNewClass);
#line 5164
		D2ASSERT(ptNewItemStats);
		if (hItem->dwMode == 0)
		{
			{
			int nClassId = nNewClass;
			for (i = 0; i < (int)(sizeof(ITEMCREATE) / sizeof(DWORD)); i++)
				((DWORD *)&tCreate)[i] = 0;
			tCreate.ptGame = ptGame;
			tCreate.nLevel = D2CommonITEMSGetLevelId(hItem);
			tCreate.wVersion = ptGame->wField50New;
			tCreate.dwMode = 4;
			tCreate.dwClassId = nClassId;
			tCreate.nX = D2CommonUnitGetX(hItem);
			tCreate.nY = D2CommonUnitGetY(hItem);
			tCreate.ptSeed = &hItem->tSeed;
			tCreate.wCreateFlags = 1;
			tCreate.dwQuality = 2;
			tCreate.dwSeed = hItem->dwInitSeed;
			tCreate.dwItemSeed = D2CommonITEMSGetItemSeedValue(hItem);
			tCreate.dwFileIndex = 2;
			}
			{
			DWORD dwFlags;
#line 3577
			ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
			dwFlags = 0;
			D2CommonITEMSSetOrClearFlags(&dwFlags, 32, 1);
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
					dwRand = D2CommonSeedRand(&hUnit->tSeed, dwRange);
				else
					dwRand = 0;
				D2CommonStatsUnitSetValue(hNewItem, STAT_QUANTITY, ptOldItemStats->TMogMin + dwRand);
			}
			else
				D2CommonStatsUnitSetValue(hNewItem, STAT_QUANTITY, 0);
			D2CommonITEMSDataSetPage(hNewItem, 0);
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
	void *hInventory;
	int eWeaponPlace;

	hInventory = hUnit->ptInventory;
	if (!(!ITEMSModeFindBodyLoc(hUnit, hItem, &eWeaponPlace, fNoFit)))
	{
		if (D2CommonINVENTORYSetLocSlot(hInventory, hItem, eWeaponPlace))
		{
#line 5211
			D2ASSERT(eWeaponPlace != INVBODYLOC_RARM2 && eWeaponPlace != INVBODYLOC_LARM2);
			if (D2CommonINVENTORYAddItem(hInventory, hItem, 3))
			{
				D2CommonITEMSSetCategory(hItem, eWeaponPlace);
				D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
				D2CommonINVENTORYSetCursorItem(hInventory, 0);
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
				ITEMSModeRefreshItems(ptGame, hUnit, 0);
				hItem->dwFlags0 &= ~2;
				D2CommonUnitSetMode(hItem, 1);
				D2CommonITEMSDataSetCmdFlags(hItem, 512, 1);
				hItem->dwFlags0 &= ~33554432;
				(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
				D2CommonUnitSetChanged(hUnit, 1);
				D2CommonITEMSDataSetPage(hItem, 255);
				ITEMSModeUpdateWeaponSkills(hUnit);
				return TRUE;
			}
			D2CommonINVENTORYClearLocSlot(hInventory, eWeaponPlace);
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

static __inline UNIT *ITEMSModeGetOtherBodyItem(void *hInventory, int eLoc, UNIT *hEquipped)
{
	int eOther;

	eOther = ITEMSModeGetOtherBodyLoc(eLoc);
	if (eOther)
		return (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, eOther);
	return hEquipped;
}

#line 5304
BOOL __fastcall ITEMSModeCanEquipBodyItem(UNIT *hUnit, UNIT *hItem, UNIT **phEquipped, UNIT **phOther, int *peLoc)
{
	int eOther;
	UNIT *hSwap;
	BOOL fWeapon;
	BOOL fOtherWeapon;

#line 5308
	D2ASSERT(hItem);
#line 5309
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
		if (D2CommonITEMSGetShoots(hItem))
		{
			if (!*phOther)
				return TRUE;
			return D2CommonITEMSIsA(*phOther, D2CommonITEMSGetShoots(hItem)) != 0;
		}
		if (D2CommonITEMSGetQuiver(hItem))
		{
			if (!*phOther)
				return TRUE;
			return D2CommonITEMSIsA(hItem, D2CommonITEMSGetShoots(*phOther)) != 0;
		}
		if (D2CommonITEMSGetShoots(*phOther))
			return D2CommonITEMSIsA(hItem, D2CommonITEMSGetShoots(*phOther)) != 0;
		if (D2CommonITEMSGetQuiver(*phOther))
			return D2CommonITEMSIsA(hItem, D2CommonITEMSGetQuiver(*phOther)) != 0;
		if (D2CommonITEMSGetTypeTwoHanded(hItem) && !D2CommonITEMSTestOneOrTwoHanded(hUnit, hItem))
			return FALSE;
		if (D2CommonITEMSGetTypeTwoHanded(*phOther) && !D2CommonITEMSTestOneOrTwoHanded(hUnit, *phOther))
			return FALSE;
		fWeapon = D2CommonITEMSIsA(hItem, 45);
		fOtherWeapon = D2CommonITEMSIsA(*phOther, 45);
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
				if (D2CommonITEMSIsA(hItem, 67) && D2CommonITEMSIsA(*phOther, 67))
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
	void *hBodyInventory;
	void *hPlayerInventory;
	BOOL fAll;
	BOOL fGrid;
	BOOL fMoved;
	BOOL fChanged;
	int nMoved;
	int nCount;
	int i;
	void *ptNode;
	void *ptNext;
	UNIT *hItem;
	UNIT *hRemove;

#line 5414
	D2ASSERT(ptGame);
#line 5415
	D2ASSERT(hDeadBody);
#line 5416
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
			hDeadBodyItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hBodyInventory, i);
			if (!hDeadBodyItem)
				continue;
			nCount++;
			if (!D2CommonITEMSTestFitsInventorySpace(hDeadBodyItem, hPlayer, 0, 0, 0, 0))
				continue;
			hEquipped = (UNIT *)D2CommonINVENTORYGetLocSlot(hPlayerInventory, eLoc);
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
				if (!D2CommonINVENTORYSetLocSlot(hPlayerInventory, hDeadBodyItem, eLoc))
					continue;
				nPage = 3;
				if (eLoc == 11 || eLoc == 12)
					nPage = 4;
				if (D2CommonINVENTORYAddItem(hPlayerInventory, hDeadBodyItem, nPage))
				{
					D2CommonINVENTORYSetCursorItem(hPlayerInventory, 0);
					D2CommonITEMSSetCategory(hDeadBodyItem, eLoc);
					hDeadBodyItem->dwFlags0 &= ~2;
					D2CommonUnitSetMode(hDeadBodyItem, 1);
					D2CommonITEMSDataSetCmdFlags(hDeadBodyItem, 8, 1);
					(void)D2CommonINVENTORYAddDeltaNode(hPlayerInventory, hDeadBodyItem);
					D2CommonUnitSetChanged(hPlayer, 1);
					hDeadBodyItem->dwFlags0 &= ~33554432;
					D2CommonITEMSDataSetPage(hDeadBodyItem, 255);
					if (nPage == 3)
					{
						D2CommonINVENTORYOfferAddDelta(hPlayerInventory, hDeadBodyItem);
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
					D2CommonINVENTORYClearLocSlot(hPlayerInventory, eLoc);
					fMoved = FALSE;
				}
			}
			if (fMoved)
			{
				D2CommonITEMSDataSetFlags(hDeadBodyItem, 1, 1);
				D2CommonINVENTORYRemoveItem(hBodyInventory, hDeadBodyItem);
				D2CommonINVENTORYClearLocSlot(hBodyInventory, i);
				fChanged = TRUE;
				nCount--;
			}
		}
	} while (nCount && fChanged);
	fGrid = FALSE;
	nMoved = 0;
	fAll = TRUE;
	ptNode = D2CommonINVENTORYGetCategoryListHead(hBodyInventory);
	while (ptNode)
	{
		for (; ptNode; ptNode = ptNext)
		{
			DWORD nSlot;

			ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
			hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
			nSlot = D2CommonINVENTORYFindSlotIndex(hBodyInventory, hItem);
			if (!ITEMSModeCanTakeQuestItem(ptGame, hPlayer, hItem))
			{
				fAll = FALSE;
				continue;
			}
			if (!ITEMSModeEquipFromGround(ptGame, hPlayer, hItem, FALSE))
			{
				if (D2CommonITEMSGetTypeBelt(hItem) && D2CommonINVENTORYAddBeltItem(hPlayerInventory, hItem))
				{
					if (!D2CommonINVENTORYAddItem(hPlayerInventory, hItem, 2))
						continue;
					D2CommonINVENTORYSetCursorItem(hPlayerInventory, 0);
					ITEMSModeAddItemSkill(hPlayer, hItem);
					hItem->dwFlags0 &= ~2;
					if (D2CommonITEMSTestCharmActive(hItem, hPlayer))
						ITEMSModeApplyEffects(ptGame, hItem, hPlayer, FALSE);
					D2CommonUnitSetMode(hItem, ITEM_MODE_INVBELT);
					hItem->dwFlags0 &= ~33554432;
					D2CommonITEMSDataSetCmdFlags(hItem, 8192, 1);
					D2CommonITEMSDataSetPage(hItem, 255);
					(void)D2CommonINVENTORYAddDeltaNode(hPlayerInventory, hItem);
					D2CommonUnitSetChanged(hPlayer, 1);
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
			hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hBodyInventory, hItem);
#line 5611
			D2ASSERT(hRemove);
#line 5612
			D2ASSERT(hItem == hRemove);
			D2CommonITEMSDataSetFlags(hItem, 1, 1);
			if (nSlot)
				D2CommonINVENTORYClearLocSlot(hBodyInventory, nSlot);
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
		ptNode = D2CommonINVENTORYGetCategoryListHead(hBodyInventory);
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
	void *hInventory;
	void *hSkill;
	void *ptNode;
	void *ptNext;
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
		hSkill = (void *)D2CommonUnitGetLeftSkill(hUnit);
		if (hSkill)
		{
			nLeftItemId = D2CommonSkillsGetNodeItemId(hSkill);
			nLeftSkill = D2CommonSkillsGetNodeType(hSkill);
		}
		hSkill = (void *)D2CommonUnitGetRightSkill(hUnit);
		if (hSkill)
		{
			nRightItemId = D2CommonSkillsGetNodeItemId(hSkill);
			nRightSkill = D2CommonSkillsGetNodeType(hSkill);
		}
	}
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		if ((D2CommonINVENTORYNodeGetCategory(ptNode) == 3 && D2CommonITEMSTestEffectsActive(hItem)) || D2CommonITEMSTestCharmActive(hItem, hUnit))
		{
#line 5682
			D2ASSERT(hItem);
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, FALSE);
		}
	}
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		if ((D2CommonINVENTORYNodeGetCategory(ptNode) == 3 && D2CommonITEMSTestEffectsActive(hItem)) || D2CommonITEMSTestCharmActive(hItem, hUnit))
		{
#line 5702
			D2ASSERT(hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		}
	}
	D2CommonStatsUnitClampToMax(hUnit);
	if (hUnit->eType == UNIT_PLAYER)
	{
		if (fSend)
#line 5719
			SCmdSendItemsRefreshed(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit);
		PlayerPetsUnlock(hUnit);
		if (nLeftSkill)
		{
			hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nLeftSkill, nLeftItemId);
			if (hSkill && hSkill != (void *)D2CommonUnitGetLeftSkill(hUnit) && ITEMSModeSkillUsable(hUnit, hSkill))
				SkillsSetCurrent(hUnit, TRUE, nLeftSkill, nLeftItemId);
		}
		if (nRightSkill)
		{
			hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nRightSkill, nRightItemId);
			if (hSkill && hSkill != (void *)D2CommonUnitGetRightSkill(hUnit) && ITEMSModeSkillUsable(hUnit, hSkill))
				SkillsSetCurrent(hUnit, FALSE, nRightSkill, nRightItemId);
		}
	}
	else if (D2CommonMonsterGetHirelingKind(hUnit) && fSend)
	{
		hOwner = AiGetOwner(hUnit);
		if (hOwner && hOwner->eType == UNIT_PLAYER)
#line 5748
			SCmdSendItemsRefreshed(SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__), hUnit);
	}
}

BOOL __fastcall ITEMSModeHasContents(UNIT *hItem, const char *szFile, int nLine)
{
	void *hItemInventory;

	if (hItem->eType == UNIT_ITEM)
		if (D2CommonITEMSGetTypeHasInv(hItem))
		{
			hItemInventory = hItem->ptInventory;
			if (hItemInventory)
				if ((DWORD)D2CommonINVENTORYGetCategoryListCount(hItemInventory) > 0)
					return TRUE;
		}
	return FALSE;
}

#line 5757
BOOL __fastcall ITEMSModeCopySockets(GAME *ptGame, UNIT *hUnit, UNIT *hSource, UNIT *hDest, BOOL fSend)
{
	void *pInventory;
	void *ptNode;
	UNIT *hGem;
	UNIT *hNewItem;
	int nResult;

	if (!D2CommonITEMSGetTypeHasInv(hSource))
		return TRUE;
	pInventory = hSource->ptInventory;
	if (!pInventory)
		return FALSE;
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(pInventory); ptNode; ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode))
	{
		hGem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		hNewItem = ITEMSDuplicate(ptGame, hGem, NULL, TRUE);
		D2CommonUnitSetMode(hNewItem, 4);
		int nX = D2CommonUnitGetX(hGem);
		D2CommonUnitSetX(hNewItem, nX);
		int nY = D2CommonUnitGetY(hGem);
		D2CommonUnitSetY(hNewItem, nY);
		if (!ITEMSModeSocketGem(ptGame, hUnit, hNewItem->dwId, hDest->dwId, &nResult, fSend, FALSE, TRUE))
			return FALSE;
	}
	return TRUE;
}

UNIT * __fastcall ITEMSModeFindTomeFor(GAME *ptGame, UNIT *hUnit, UNIT *hScroll, int *pnFree)
{
	void *hInventory;
	void *ptNode;
	UNIT *hTome;
	int i;
	int nCharges;
	int nMax;

	if (!D2CommonITEMSIsA(hScroll, 22))
		return NULL;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return NULL;
	ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory);
	while (ptNode)
	{
		hTome = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (!hTome || D2CommonITEMSGetType(hTome) != 18 || D2CommonITEMSDataGetPage(hTome))
			continue;
		for (i = 0; i < 3; i++)
		{
			if (D2CommonITEMSDataGetMagicPrefixAt(hTome, i) != D2CommonITEMSDataGetMagicPrefixAt(hScroll, i))
				goto lNext;
			if (D2CommonITEMSDataGetMagicSuffixAt(hTome, i) != D2CommonITEMSDataGetMagicSuffixAt(hScroll, i))
				goto lNext;
		}
		if (D2CommonITEMSDataGetAutoAffix(hTome) != D2CommonITEMSDataGetAutoAffix(hScroll))
			continue;
		nCharges = D2CommonStatsUnitGetValue(hTome, STAT_QUANTITY);
		if (nCharges < 0)
			nCharges = 0;
		nMax = D2CommonITEMSGetTypeMaxStack(hTome);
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
	D2CommonStatsUnitAddValue(hTome, STAT_QUANTITY, nCount);
#line 5901
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTome, 1, STAT_QUANTITY, D2CommonStatsUnitGetValue(hTome, STAT_QUANTITY));
	ITEMSModeAddBookCharges(hUnit, hTome, nCount);
}

void __fastcall ITEMSModeBreakItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;

	hInventory = hUnit->ptInventory;
	D2CommonITEMSDataSetFlags(hItem, 256, 1);
	D2CommonINVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
	if (D2CommonUnitGetAnimMode(hItem) == 1)
		ITEMSModeRemoveEffects(ptGame, hItem, hUnit, TRUE, TRUE);
	ITEMSModeCheckEquipment(ptGame, hUnit, FALSE, FALSE);
	(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
	D2CommonUnitSetChanged(hUnit, 1);
	D2CommonStatsUnitSetValue(hItem, 72, 0);
#line 5963
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, 72, 0);
	D2CommonITEMSUpdateSet(hUnit, hItem, 1, 1);
	SUnitSetEvent(hUnit, 9, hUnit);
}

void __fastcall ITEMSModeRepairItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	int nDurability;

	hInventory = NULL;
	if (hUnit)
		hInventory = hUnit->ptInventory;
	D2CommonITEMSDataSetFlags(hItem, 512, 1);
	D2CommonITEMSDataSetFlags(hItem, 256, 0);
	if (hInventory)
	{
		ITEMSModeOfferAddEffects(ptGame, hUnit, hItem);
		ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
		(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
		D2CommonUnitSetChanged(hUnit, 1);
	}
	nDurability = D2CommonStatsUnitCalcMaxDurability(hItem);
	if (nDurability > 0)
	{
		D2CommonStatsUnitSetValue(hItem, 72, nDurability);
		if (hUnit)
#line 5996
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, 72, nDurability);
	}
	D2CommonITEMSUpdateSet(hUnit, hItem, 0, 0);
	if (hUnit)
		ITEMSModeUpdateWeaponSkills(hUnit);
}

void __fastcall ITEMSModeResetScrollSkill(UNIT *hUnit, UNIT *hItem)
{
	int nSkill;
	void *hSkill;

	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill == -1)
		return;
	D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
	hSkill = (void *)D2CommonSkillsFindByKey(hUnit, nSkill, -1);
	if (hSkill)
		D2CommonSkillsGetNodeCount(hSkill);
	D2CommonSkillsSetNodeCount(hSkill, 0);
#line 6034
	SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, 0);
}

void __fastcall ITEMSModeResetBookSkills(GAME *ptGame, UNIT *hUnit)
{
	int nBooks;
	void *ptNode;
	void *ptNext;
	UNIT *hItem;
	void *hInventory;

	hInventory = hUnit->ptInventory;
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory), nBooks = 0; ptNode; ptNode = ptNext)
	{
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		if (hItem->dwMode != 0)
			continue;
		ITEMSModeResetScrollSkill(hUnit, hItem);
		if (!D2CommonITEMSDataGetPage(hItem))
			nBooks++;
	}
	if (!nBooks)
		return;
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		if (hItem->dwMode != 0 || D2CommonITEMSDataGetPage(hItem))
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
#line 6097
	D2ASSERT(hItem);
	D2CommonUnitSetMode(hItem, 4);
	D2CommonITEMSDataSetCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM, 1);
	(void)D2CommonINVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
	D2CommonUnitSetChanged(hUnit, 1);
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
		dwIndex = D2CommonSeedRand(ptSeed, nCount);
	else
		dwIndex = 0;
	dwCode = ptList->adwCode[dwIndex];
	ptItemStats = (GAMEITEMSTXT *)D2CommonItemTblsFindItemByCode(dwCode, &nClass);
	if (!ptItemStats)
		return dwCode;
#line 6133
	D2ASSERTMSG(((ITEMSTXT *)ptItemStats)->wVersion <= ptGame->wField50New, "A treasure class contains items which don't match the game's item version");
	if (ptItemStats->ubercode == 538976304 || !ptItemStats->ubercode)
		return dwCode;
	ptDifficulty = (ITEMMODEDIFFICULTY *)D2CommonDataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (fGood)
		nOdds = ptDifficulty->UberCodeOddsGood;
	else
		nOdds = ptDifficulty->UberCodeOddsNormal;
	if ((int)D2CommonSeedRand(ptSeed, 100) < nOdds)
		dwCode = ptItemStats->ubercode;
	return dwCode;
}

#line 6143
void __fastcall ITEMSModeUnequipAll(GAME *ptGame, UNIT *hUnit)
{
	void *hInventory;
	void *ptNode;
	void *ptNext;
	UNIT *hInvItem;
	UNIT *hRemove;
	BOOL fSetComplete;

	if (!hUnit)
		return;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		hInvItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
#line 6187
		D2ASSERT(hInvItem);
		if (D2CommonINVENTORYNodeGetCategory(ptNode) != 3 && (D2CommonINVENTORYNodeGetCategory(ptNode) != 1 || !D2CommonITEMSTestCharmActive(hInvItem, hUnit)))
			continue;
		fSetComplete = D2CommonITEMSTestSetComplete(hUnit, hInvItem);
		D2CommonINVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hInvItem);
#line 6200
		D2ASSERT(hRemove);
#line 6201
		D2ASSERT(hInvItem == hRemove);
		if (D2CommonINVENTORYNodeGetCategory(ptNode) == 3)
			D2CommonINVENTORYClearLocSlot(hInventory, D2CommonINVENTORYFindSlotIndex(hInventory, hInvItem));
		ITEMSModeRemoveEffects(ptGame, hInvItem, hUnit, FALSE, TRUE);
		ITEMSModeRefreshItems(ptGame, hUnit, 0);
		if (fSetComplete)
			ITEMSModeRemoveSetBonus(hUnit, hInvItem, FALSE);
		ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
	}
	D2CommonINVENTORYSoftReset(hInventory);
}

void __fastcall ITEMSModeUpdateCharms(GAME *ptGame, UNIT *hUnit, BOOL fChanged)
{
	ITEMSModeRefreshItems(ptGame, hUnit, 0);
	ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
	if (fChanged)
		D2CommonUnitSetChanged(hUnit, 1);
}

void __fastcall ITEMSModeIdentifyItem(GAME *ptGame, UNIT *hItem, UNIT *hUnit)
{
	D2CommonITEMSDataSetFlags(hItem, 16, 1);
	if (hItem->dwMode == 0 && D2CommonITEMSTestCharmActive(hItem, hUnit))
	{
		ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	}
}

void __fastcall ITEMSModeApplySocketEffects(GAME *ptGame, UNIT *hItem, UNIT *hParent)
{
	ITEMSModeApplyEffects(ptGame, hItem, hParent, FALSE);
}
