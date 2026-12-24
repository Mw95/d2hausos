/* The statement logic of SUnitProxyRunOrders, SUnitProxyAddOrder and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\UNIT\\sunitproxy.cpp"
#include "D2Macros.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q4.h"
#include "SUnit.h"
#include "sunitproxy.h"
#include "../ITEMS/ItemMode.h"
#include "SUNITNPC.h"
static void __fastcall SUnitProxyFreeNpc(GAME *ptGame, NPCPROXY *pInv);

#define SUNITPROXY_NUMVENDORS	17
#define MAX_NPC_INVENTORY		SUNITPROXY_NUMVENDORS
#define SUNITPROXY_RENEWTICKS	240000
#define MONSTER_MAGIC			4
#define GAMETYPE_3				3
#define NPCINV_MODE				6

struct NPCTABLEROW
{
	DWORD		dwClassId;
	BYTE		bVendor;
	BYTE		bAct;
	BYTE		field_06;
	BYTE		field_07;
};
typedef struct NPCTABLEROW NPCTABLEROW;

struct NPCLEVELCOUNT
{
	DWORD		dwLevelId;
	int			nCount;
};
typedef struct NPCLEVELCOUNT NPCLEVELCOUNT;

typedef NPCITEMLIST NPCVENDORLISTS[SUNITPROXY_NUMVENDORS];
typedef BYTE NPCVENDORBUILT[SUNITPROXY_NUMVENDORS];

static NPCVENDORBUILT sgabVendorBuilt = { 0 };
static NPCVENDORLISTS sgatVendorLists = { 0 };
DWORD gdwItemCqv = 0;
DWORD gdwItemAqv = 0;

static NPCTABLEROW sgatNpcTable[] =
{
	{ 148, 1, 0, 1, 0 }, { 146, 0, 0, 0, 0 }, { 154, 1, 0, 0, 0 }, { 150, 0, 0, 0, 0 },
	{ 147, 1, 0, 0, 0 }, { 155, 0, 0, 0, 0 }, { 266, 0, 0, 0, 0 }, { 175, 0, 1, 0, 0 },
	{ 176, 0, 1, 0, 0 }, { 177, 1, 1, 1, 0 }, { 178, 1, 1, 0, 0 }, { 202, 1, 1, 0, 0 },
	{ 200, 0, 1, 0, 0 }, { 210, 0, 1, 0, 0 }, { 201, 0, 1, 0, 0 }, { 198, 0, 1, 0, 0 },
	{ 199, 1, 1, 0, 0 }, { 377, 0, 1, 0, 0 }, { 378, 0, 1, 0, 0 }, { 265, 0, 0, 0, 0 },
	{ 244, 0, 1, 0, 0 }, { 245, 0, 2, 0, 0 }, { 251, 0, 2, 0, 0 }, { 252, 1, 2, 0, 0 },
	{ 253, 1, 2, 0, 0 }, { 254, 1, 2, 0, 0 }, { 255, 1, 2, 1, 0 }, { 264, 0, 2, 0, 0 },
	{ 246, 0, 3, 0, 0 }, { 406, 0, 3, 0, 0 }, { 367, 0, 3, 0, 0 }, { 408, 0, 3, 0, 0 },
	{ 257, 1, 3, 1, 0 }, { 405, 1, 3, 1, 0 }, { 297, 0, 2, 0, 0 }, { 331, 0, 1, 0, 0 },
	{ 513, 1, 4, 1, 0 }, { 512, 1, 4, 0, 0 }, { 511, 1, 4, 0, 0 }, { 514, 1, 4, 0, 0 },
	{ 515, 0, 4, 0, 0 }, { 521, 0, 4, 0, 0 }, { 520, 0, 4, 0, 0 },
};
static int sgnNpcTable = sizeof(sgatNpcTable) / sizeof(sgatNpcTable[0]);

static void SUnitProxyFreeItems(GAME *ptGame, void *hInventory)
{
	void *hNode;
	void *hNext;
	UNIT *hItem;

	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hItem = INVENTORYNodeGetKeyA(hNode);
		hNext = INVENTORYNodeGetNext(hNode);
#line 454
		D2ASSERT(hItem);
		INVENTORYNodeGetCategory(hNode);
		SUnitFree(ptGame, hItem);
	}
}

NPCPROXY *__fastcall SUnitProxyFindNpc(GAME *ptGame, DWORD mc  , int *pnIndex )
{
	NPCPROXY *ptNpcs;

	ptNpcs = ptGame->ptProxy->ptNpcs;
	for (*pnIndex = 0; *pnIndex < MAX_NPC; (*pnIndex)++)
	{
		if (ptNpcs[*pnIndex].dwClassId == mc)
			return &ptNpcs[*pnIndex];
	}
#line 114
	D2ASSERT(mc != 0);
	return NULL;
}

NPCPROXY *__fastcall SUnitProxyFindNpcOf(GAME *ptGame, UNIT *hNpc, int *pnIndex )
{
	return SUnitProxyFindNpc(ptGame, UnitGetClass(hNpc), pnIndex);
}

void __fastcall SUnitProxyGiveItem(UNIT *hNpc, GAME *ptGame  , UNIT *hItem, DWORD dwNew)
{
	NPCORDER *ptOrder;
	NPCPROXY *pInv;
	int nIndex;

#line 133
	ptOrder = (NPCORDER *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(NPCORDER));
	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv)
	{
		ptOrder->ptNext = pInv->ptOrders;
		pInv->ptOrders = ptOrder;
		ptOrder->dwHoldsItem = 1;
		ptOrder->hItem = hItem;
		ptOrder->dwNew = dwNew;
	}
	else
		ITEMSFree(ptGame, hItem);
}

static void __fastcall SUnitProxyCopyItemList(GAME *ptGame, NPCITEMLIST *ptList, ITEMSTATSDATATBLDESC *ptDesc, int Offset);

static __inline DWORD SUnitProxyIsInteract(int nClass)
{
	MONSTATS *ptStats;

	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return 0;
	return ptStats->abFlags[1] & gdwBitMasks[1];
}

static void __fastcall SUnitProxyCopyItemList(GAME *ptGame, NPCITEMLIST *ptList, ITEMSTATSDATATBLDESC *ptDesc, int Offset)
{
#line 164
	D2ASSERT(Offset < MAX_NPC_INVENTORY);
	ptList->nItemStats = sgatVendorLists[Offset].nItemStats;
#line 168
	ptList->pItemStats = (NPCITEMSTAT *)D2ALLOCPOOL(ptGame->pMemPool, sgatVendorLists[Offset].nItemStats * sizeof(NPCITEMSTAT));
	memcpy(ptList->pItemStats, sgatVendorLists[Offset].pItemStats, sgatVendorLists[Offset].nItemStats * sizeof(NPCITEMSTAT));
	ptList->nPermItems = sgatVendorLists[Offset].nPermItems;
#line 171
	ptList->pnPermItems = (int *)D2ALLOCPOOL(ptGame->pMemPool, sgatVendorLists[Offset].nPermItems * sizeof(int));
	memcpy(ptList->pnPermItems, sgatVendorLists[Offset].pnPermItems, sgatVendorLists[Offset].nPermItems * sizeof(int));
}

void __fastcall SUnitProxyAlloc(GAME *ptGame  )
{
	SUNITPROXY *ptProxy;
	NPCPROXY *ptNpcs;
	ITEMSTATSDATATBLDESC *ptDesc;
	int nMonsters;
	int nIndex;
	int mc;
	BOOL bFound;
	int i;

#line 183
	ptNpcs = (NPCPROXY *)D2ALLOCPOOL(ptGame->pMemPool, MAX_NPC * sizeof(NPCPROXY));
	memset(ptNpcs, 0, MAX_NPC * sizeof(NPCPROXY));
#line 185
	ptProxy = (SUNITPROXY *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(SUNITPROXY));
	ptProxy->ptNpcs = NULL;
	ptProxy->nNpcs = 0;
	ptProxy->nInteract = 0;
	SeedInit(&ptProxy->tSeed);
	SeedSet(&ptProxy->tSeed, SeedStep(&ptGame->tSeed));
	if (!gdwItemCqv)
		ItemTblsFindItemByCode(544633187, (int *)&gdwItemCqv);
	if (!gdwItemAqv)
		ItemTblsFindItemByCode(544633185, (int *)&gdwItemAqv);
	ptDesc = ItemTblsGetItemStatsDesc();
	nIndex = 0;
	nMonsters = sgptDataTables->nMonsterStats;
	for (mc = 0; mc < nMonsters; mc++)
	{
		if (!SUnitProxyIsInteract(mc))
			continue;
		ptNpcs[nIndex].dwClassId = mc;
		ptNpcs[nIndex].dwTradeOpened = 0;
		ptProxy->nInteract++;
		ptNpcs[nIndex].ptOrders = NULL;
		ptNpcs[nIndex].ItemList.bStockFilled = 0;
		ptNpcs[nIndex].ItemList.bHiresDrawn = 0;
		ptNpcs[nIndex].ItemList.dwTick = 0;
		ptNpcs[nIndex].ItemList.bVendor = 0;
		ptNpcs[nIndex].ptInventory = INVENTORYCreate(ptGame->pMemPool, NULL);
		ptNpcs[nIndex].ptVisits = NULL;
		ptNpcs[nIndex].ptPlayerInvs = NULL;
		ptNpcs[nIndex].dwGambler = 0;
#line 230
		D2ASSERT(nIndex < MAX_NPC);
		ptProxy->nNpcs++;
		bFound = FALSE;
		for (i = 0; i < sgnNpcTable && !bFound; )
		{
			if (sgatNpcTable[i].dwClassId == (DWORD)mc)
				bFound = TRUE;
			else
				i++;
		}
		if (bFound == TRUE)
		{
			ptNpcs[nIndex].ItemList.bAct = sgatNpcTable[i].bAct;
			ptNpcs[nIndex].ItemList.bVendor = sgatNpcTable[i].bVendor;
			ptNpcs[nIndex].ItemList.field_04 = 0;
			ptNpcs[nIndex].ItemList.field_05 = 0;
			ptNpcs[nIndex].ItemList.field_06 = sgatNpcTable[i].field_06;
			ptNpcs[nIndex].ItemList.bRenewPending = 0;
			if (ptNpcs[nIndex].ItemList.bVendor == 1)
			{
				switch ((int)ptNpcs[nIndex].dwClassId)
				{
				case 257:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 12);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 405:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 13);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					ptNpcs[nIndex].dwGambler = 1;
					break;
				case 254:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 7);
					ptNpcs[nIndex].dwGambler = 1;
					break;
				case 253:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 6);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 255:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 8);
					break;
				case 154:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 2);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 178:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 3);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 252:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 10);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 148:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 0);
					break;
				case 177:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 5);
					break;
				case 202:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 4);
					break;
				case 147:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 1);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					ptNpcs[nIndex].dwGambler = 1;
					break;
				case 199:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 9);
					ptNpcs[nIndex].dwGambler = 1;
					break;
				case 511:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 15);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 512:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 16);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					ptNpcs[nIndex].dwGambler = 1;
					break;
				case 513:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 14);
					break;
				case 514:
					SUnitProxyCopyItemList(ptGame, &ptNpcs[nIndex].ItemList.tStock, ptDesc, 15);
					ptNpcs[nIndex].dwGambler = 1;
					break;
				}
			}
			else
			{
				ptNpcs[nIndex].ItemList.tStock.pItemStats = NULL;
				ptNpcs[nIndex].ItemList.tStock.pnPermItems = NULL;
			}
		}
		nIndex++;
	}
	ptProxy->ptNpcs = ptNpcs;
	ptGame->ptProxy = ptProxy;
}

static void __fastcall SUnitProxyFreeNpc(GAME *ptGame  , NPCPROXY *pInv )
{
	NPCPLAYERINV *ptPlayerInv;
	NPCPLAYERINV *ptPlayerNext;
	NPCORDER *ptOrder;
	NPCORDER *ptOrderNext;

	if (pInv->dwGambler)
	{
		for (ptPlayerInv = pInv->ptPlayerInvs; ptPlayerInv; ptPlayerInv = ptPlayerNext)
		{
			ptPlayerNext = ptPlayerInv->ptNext;
			if (ptPlayerInv->ptInventory)
			{
				SUnitProxyFreeItems(ptGame, ptPlayerInv->ptInventory);
				INVENTORYDestroy(ptPlayerInv->ptInventory);
				ptPlayerInv->ptInventory = NULL;
			}
#line 486
			D2FREEPOOL(ptGame->pMemPool, ptPlayerInv);
		}
		pInv->ptPlayerInvs = NULL;
	}
	if (pInv->ptInventory)
		SUnitProxyFreeItems(ptGame, pInv->ptInventory);
	INVENTORYDestroy(pInv->ptInventory);
	pInv->ptInventory = NULL;
	for (ptOrder = pInv->ptOrders; ptOrder; ptOrder = ptOrderNext)
	{
		ptOrderNext = ptOrder->ptNext;
		if (ptOrder->dwHoldsItem == 1 && ptOrder->hItem)
			ITEMSFree(ptGame, ptOrder->hItem);
#line 516
		D2FREEPOOL(ptGame->pMemPool, ptOrder);
	}
	pInv->ptOrders = NULL;
}

void __fastcall SUnitProxyFree(GAME *ptGame  )
{
	SUNITPROXY *ptProxy;
	NPCPROXY *pInv;
	NPCVISIT *ptVisit;
	NPCVISIT *ptNext;
	int i;

	ptProxy = ptGame->ptProxy;
	pInv = ptProxy->ptNpcs;
	for (i = 0; i < ptProxy->nNpcs; i++)
	{
		if (pInv[i].ptVisits)
		{
			for (ptVisit = pInv[i].ptVisits; ptVisit; ptVisit = ptNext)
			{
				ptNext = ptVisit->ptNext;
#line 542
				D2FREEPOOL(ptGame->pMemPool, ptVisit);
			}
			pInv[i].ptVisits = NULL;
		}
		SUnitProxyFreeNpc(ptGame, &pInv[i]);
		if (pInv[i].ItemList.tStock.pItemStats)
		{
#line 551
			D2FREEPOOL(ptGame->pMemPool, pInv[i].ItemList.tStock.pItemStats);
			pInv[i].ItemList.tStock.pItemStats = NULL;
		}
		if (pInv[i].ItemList.tStock.pnPermItems)
		{
#line 556
			D2FREEPOOL(ptGame->pMemPool, pInv[i].ItemList.tStock.pnPermItems);
			pInv[i].ItemList.tStock.pnPermItems = NULL;
		}
		if (pInv[i].ptHires)
		{
#line 567
			D2FREEPOOL(ptGame->pMemPool, pInv[i].ptHires);
			pInv[i].ptHires = NULL;
		}
		pInv[i].ptOrders = NULL;
	}
#line 578
	D2FREEPOOL(ptGame->pMemPool, ptProxy->ptNpcs);
#line 579
	D2FREEPOOL(ptGame->pMemPool, ptProxy);
	ptGame->ptProxy = NULL;
}

static __inline void SUnitProxyQueueOrder(GAME *ptGame, NPCPROXY *pInv, int nLevel, DWORD dwNew, DWORD dwQuality)
{
	NPCORDER *ptOrder;

#line 611
	ptOrder = (NPCORDER *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(NPCORDER));
	ptOrder->ptNext = pInv->ptOrders;
	ptOrder->dwHoldsItem = 0;
	ptOrder->nLevel = nLevel;
	ptOrder->dwNew = dwNew;
	ptOrder->dwQuality = dwQuality;
	pInv->ptOrders = ptOrder;
}

void __fastcall SUnitProxyChangeLevel(GAME *ptGame  , UNIT *hUnit, DWORD dwLevelOld, DWORD dwLevelNew)
{
	NPCLEVELCOUNT tCount;

	tCount.dwLevelId = dwLevelOld;
	tCount.nCount = 0;
	switch (dwLevelOld)
	{
	case LEVEL_ACT_1_TOWN:
		SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
		SUnitProxyRenew(ptGame, hUnit, 0, tCount.nCount == 0);
		break;
	case LEVEL_ACT_2_TOWN:
		SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
		SUnitProxyRenew(ptGame, hUnit, 1, tCount.nCount == 0);
		break;
	case LEVEL_ACT_3_TOWN:
		SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
		SUnitProxyRenew(ptGame, hUnit, 2, tCount.nCount == 0);
		break;
	case LEVEL_ACT_4_TOWN:
		SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
		SUnitProxyRenew(ptGame, hUnit, 3, tCount.nCount == 0);
		break;
	case LEVEL_ACT_5_TOWN:
		SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
		SUnitProxyRenew(ptGame, hUnit, 4, tCount.nCount == 0);
		break;
	}
	switch (dwLevelNew)
	{
	case LEVEL_ACT_1_TOWN:
		QuestsSendIntroduced(ptGame, hUnit, 0);
		break;
	case LEVEL_ACT_2_TOWN:
		QuestsSendIntroduced(ptGame, hUnit, 1);
		A1Q4EnteredLevel(ptGame, hUnit);
		break;
	case LEVEL_ACT_3_TOWN:
		QuestsSendIntroduced(ptGame, hUnit, 2);
		break;
	case LEVEL_ACT_5_TOWN:
		QuestsSendIntroduced(ptGame, hUnit, 4);
		break;
	}
}

static __inline void *SUnitProxyResetI(GAME *ptGame, NPCPROXY *pInv)
{
	SUnitProxyFreeNpc(ptGame, pInv);
	pInv->ItemList.bStockFilled = 0;
	pInv->ItemList.dwTick = 0;
	pInv->ptInventory = INVENTORYCreate(ptGame->pMemPool, NULL);
	return pInv->ptInventory;
}

static __inline THREATNODE **SUnitProxyReadThreats(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(hUnit);
	return ptMonster != NULL ? ptMonster->pptThreats : NULL;
}

void __fastcall SUnitProxyRenew(GAME *ptGame  , UNIT *hUnit, BYTE bAct, BOOL bEmpty)
{
	SUNITPROXY *ptProxy;
	NPCPROXY *pInv;
	NPCSTATE *ptState;
	UNIT *hNpc;
	DWORD dwTick;
	int i;

	ptProxy = ptGame->ptProxy;
	pInv = ptProxy->ptNpcs;
	i = 0;
	dwTick = GetTickCount();
	for (; i < ptProxy->nNpcs; i++)
	{
		ptState = &pInv[i].ItemList;
		if (ptState == NULL || ptState->bAct != bAct || ptState->bVendor != 1 || pInv[i].dwTradeOpened != 1)
			continue;
		if (ptState->bStockFilled != 1)
			continue;
		if (bEmpty)
		{
			hNpc = SUnitFind(ptGame, UNIT_MONSTER, pInv[i].dwUnitId);
			if (hNpc && UnitGetClass(hNpc) == pInv[i].dwClassId)
			{
				if (!MonsterAICountThreats(SUnitProxyReadThreats(hNpc)))
				{
					hNpc->ptInventory = (struct INVENTORY *)SUnitProxyResetI(ptGame, &pInv[i]);
				}
				else
					ptState->bRenewPending = 1;
			}
			else
			{
				SUnitProxyResetI(ptGame, &pInv[i]);
			}
		}
		else if (dwTick > ptState->dwTick + SUNITPROXY_RENEWTICKS)
		{
			ptState->bRenewPending = 1;
			ptState->dwTick = dwTick;
		}
	}
}

void __fastcall SUnitProxyCountInLevel(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *hRoom;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom && ((NPCLEVELCOUNT *)pArg)->dwLevelId == DungeonRoomGetLevelId(hRoom))
		((NPCLEVELCOUNT *)pArg)->nCount++;
}

void __fastcall SUnitProxyPlayerLeft(GAME *ptGame  , UNIT *hUnit)
{
	NPCLEVELCOUNT tCount;
	void *hRoom;
	BYTE bAct;

	if (ptGame->bGameType == GAMETYPE_3)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	tCount.dwLevelId = DungeonRoomGetLevelId(hRoom);
	tCount.nCount = 0;
	switch (tCount.dwLevelId)
	{
	case LEVEL_ACT_1_TOWN:
		bAct = 0;
		break;
	case LEVEL_ACT_2_TOWN:
		bAct = 1;
		break;
	case LEVEL_ACT_3_TOWN:
		bAct = 2;
		break;
	case LEVEL_ACT_4_TOWN:
		bAct = 3;
		break;
	default:
		return;
	}
	SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
	SUnitProxyRenew(ptGame, hUnit, bAct, --tCount.nCount == 0);
}

void __fastcall SUnitProxyLevelUp(GAME *ptGame  , UNIT *hUnit, int nLevel)
{
	SUNITPROXY *ptProxy;
	NPCPROXY *pInv;
	NPCSTATE *ptState;
	int i;

	i = 0;
	ptProxy = ptGame->ptProxy;
	pInv = ptProxy->ptNpcs;
	GetTickCount();
	for (; i < ptProxy->nNpcs; i++)
	{
		ptState = &pInv[i].ItemList;
		if (ptState->bVendor == 1 && ptState->bStockFilled == 1 && pInv[i].dwTradeOpened == 1)
		{
			SUnitProxyQueueOrder(ptGame, &pInv[i], nLevel, 1, 4);
		}
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it; it is the only reader of the orders that SUnitProxyGiveItem and SUnitProxyLevelUp still queue */
void __fastcall SUnitProxyRunOrders(GAME *ptGame, UNIT *hNpc)
{
	BOOL __fastcall SUnitNpcRunOrder(GAME *ptGame, UNIT *hNpc, int nPlayerLevel, DWORD dwQuality);
	void __fastcall SUnitNpcShowItem(UNIT *hNpc, UNIT *hItem, GAME *ptGame, BOOL fShow, DWORD dwUnused);
	void __fastcall SUnitNpcReleaseItem(UNIT *hNPC, UNIT *hItem, GAME *ptGame, BOOL fToNpc);
	BOOL __fastcall ITEMSModePlaceCursorItem(const char *szFile, int nLine, GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int nX, int nY, BOOL fAnywhere, BOOL fSend, void *hOtherInventory);
	NPCPROXY *pInv;
	NPCORDER *ptOrder;
	NPCORDER *ptPrev;
	UNIT *hItem;
	void *hNode;
	BOOL fDone;
	int nIndex;
	int nMagic;

	nMagic = 0;
	pInv = SUnitProxyFindNpc(ptGame, UnitGetClass(hNpc), &nIndex);
	if (pInv == NULL)
		return;
	ptPrev = NULL;
	for (ptOrder = pInv->ptOrders; ptOrder; ptOrder = ptOrder->ptNext)
	{
		if (ptOrder->dwNew)
		{
			ptOrder->dwNew = 0;
			if (!ptOrder->dwHoldsItem && ptOrder->dwQuality == 4)
				nMagic++;
		}
	}
	if (nMagic && hNpc->ptInventory)
	{
		hNode = INVENTORYGetCategoryListHead(hNpc->ptInventory);
		while (hNode && nMagic)
		{
			hItem = INVENTORYNodeGetKeyA(hNode);
			hNode = INVENTORYNodeGetNext(hNode);
			if (ITEMSDataGetModType(hItem) == 4)
			{
				SUnitNpcReleaseItem(hNpc, hItem, ptGame, FALSE);
				nMagic--;
			}
		}
	}
	ptOrder = pInv->ptOrders;
	while (ptOrder)
	{
		if (ptOrder->dwHoldsItem == 1)
		{
#line 971
			fDone = ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNpc, UnitGetId(ptOrder->hItem), 0, 0, TRUE, TRUE, NULL);
			if (!fDone)
			{
				if (ITEMSDataGetPage(ptOrder->hItem) == 1)
				{
					ITEMSDataSetPage(ptOrder->hItem, 2);
#line 977
					fDone = ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNpc, UnitGetId(ptOrder->hItem), 0, 0, TRUE, TRUE, NULL);
				}
				else if (ITEMSDataGetPage(ptOrder->hItem) == 2)
				{
					ITEMSDataSetPage(ptOrder->hItem, 1);
#line 985
					fDone = ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNpc, UnitGetId(ptOrder->hItem), 0, 0, TRUE, TRUE, NULL);
				}
			}
			if (!fDone)
			{
				ptPrev = ptOrder;
				ptOrder = ptOrder->ptNext;
				continue;
			}
			SUnitNpcShowItem(hNpc, ptOrder->hItem, ptGame, FALSE, 0);
			if (ptOrder == pInv->ptOrders)
			{
				pInv->ptOrders = ptOrder->ptNext;
#line 1002
				D2FREEPOOL(ptGame->pMemPool, ptOrder);
				ptPrev = NULL;
				ptOrder = pInv->ptOrders;
			}
			else
			{
				ptPrev->ptNext = ptOrder->ptNext;
#line 1009
				D2FREEPOOL(ptGame->pMemPool, ptOrder);
				ptOrder = ptPrev->ptNext;
			}
		}
		else
		{
			if (!SUnitNpcRunOrder(ptGame, hNpc, ptOrder->nLevel, ptOrder->dwQuality))
			{
				ptPrev = ptOrder;
				ptOrder = ptOrder->ptNext;
				continue;
			}
			if (ptOrder == pInv->ptOrders)
			{
				pInv->ptOrders = ptOrder->ptNext;
#line 1027
				D2FREEPOOL(ptGame->pMemPool, ptOrder);
				ptPrev = NULL;
				ptOrder = pInv->ptOrders;
			}
			else
			{
				ptPrev->ptNext = ptOrder->ptNext;
#line 1034
				D2FREEPOOL(ptGame->pMemPool, ptOrder);
				ptOrder = ptPrev->ptNext;
			}
		}
	}
}

void *__fastcall SUnitProxyGetInventory(GAME *ptGame  , DWORD dwClassId )
{
	int nIndex;

	return SUnitProxyFindNpc(ptGame, dwClassId, &nIndex)->ptInventory;
}

D2SEED *__fastcall SUnitProxyGetSeed(GAME *ptGame  )
{
	return &ptGame->ptProxy->tSeed;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall SUnitProxyAddOrder(UNIT *hNpc, GAME *ptGame, int nLevel, DWORD dwNew, DWORD dwQuality)
{
	NPCPROXY *pInv;
	NPCSTATE *ptState;
	DWORD dwTick;
	int nIndex;

	dwTick = GetTickCount();
	pInv = SUnitProxyFindNpc(ptGame, UnitGetClass(hNpc), &nIndex);
	if (pInv == NULL)
		return;
	ptState = &pInv->ItemList;
	if (ptState && ptState->bVendor == 1 && ptState->bStockFilled == 1 && pInv->dwTradeOpened == 1)
	{
		SUnitProxyQueueOrder(ptGame, pInv, nLevel, dwNew, dwQuality);
		ptState->dwTick = dwTick;
	}
}

void __fastcall SUnitProxyRemovePlayer(GAME *ptGame  , UNIT *hPlayer , UNIT *hNpc)
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptPlayerInv;
	NPCPLAYERINV *ptPrevInv;
	NPCVISIT *ptVisit;
	NPCVISIT *ptPrevVisit;
	DWORD dwUnitId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv == NULL)
		return;
	dwUnitId = UnitGetId(hPlayer);
	if (pInv->dwGambler)
	{
		ptPrevInv = NULL;
		for (ptPlayerInv = pInv->ptPlayerInvs; ptPlayerInv; ptPrevInv = ptPlayerInv, ptPlayerInv = ptPlayerInv->ptNext)
		{
			if (ptPlayerInv->dwUnitId == dwUnitId)
			{
				if (ptPrevInv)
					ptPrevInv->ptNext = ptPlayerInv->ptNext;
				else
					pInv->ptPlayerInvs = ptPlayerInv->ptNext;
				if (ptPlayerInv->ptInventory)
				{
					SUnitProxyFreeItems(ptGame, ptPlayerInv->ptInventory);
					INVENTORYDestroy(ptPlayerInv->ptInventory);
					ptPlayerInv->ptInventory = NULL;
				}
#line 1167
				D2FREEPOOL(ptGame->pMemPool, ptPlayerInv);
				break;
			}
		}
	}
	if (pInv->ptVisits == NULL)
		return;
	ptPrevVisit = NULL;
	for (ptVisit = pInv->ptVisits; ptVisit; ptPrevVisit = ptVisit, ptVisit = ptVisit->ptNext)
	{
		if (ptVisit->dwUnitId == dwUnitId)
		{
			if (ptPrevVisit)
				ptPrevVisit->ptNext = ptVisit->ptNext;
			else
				pInv->ptVisits = ptVisit->ptNext;
#line 1191
			D2FREEPOOL(ptGame->pMemPool, ptVisit);
			return;
		}
	}
}

void __fastcall SUnitProxySendItems(GAME *ptGame  , UNIT *hNpc, UNIT *hPlayer, CLIENT *ptClient)
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptPlayerInv;
	DWORD dwUnitId;
	int nIndex;

	INVENTORYModeSendItems(ptGame, hNpc, ptClient, NULL);
	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv == NULL || !pInv->dwGambler)
		return;
	dwUnitId = UnitGetId(hPlayer);
	ptPlayerInv = pInv->ptPlayerInvs;
	for (; ptPlayerInv; ptPlayerInv = ptPlayerInv->ptNext)
	{
		if (ptPlayerInv->dwUnitId == dwUnitId)
		{
			if (ptPlayerInv->ptInventory)
				INVENTORYModeSendItems(ptGame, hNpc, ptClient, ptPlayerInv->ptInventory);
			return;
		}
	}
}

void *__fastcall SUnitProxyGetPlayerInventory(GAME *ptGame  , UNIT *hPlayer , UNIT *hNpc)
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptPlayerInv;
	DWORD dwUnitId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv == NULL || !pInv->dwGambler)
		return NULL;
	dwUnitId = UnitGetId(hPlayer);
	ptPlayerInv = pInv->ptPlayerInvs;
	for (; ptPlayerInv; ptPlayerInv = ptPlayerInv->ptNext)
	{
		if (ptPlayerInv->dwUnitId == dwUnitId)
			return ptPlayerInv->ptInventory;
	}
	return NULL;
}

NPCVISIT *__fastcall SUnitProxyAddVisit(GAME *ptGame  , NPCPROXY *pInv , UNIT *hPlayer)
{
	NPCVISIT *ptVisit;
	DWORD dwUnitId;

	dwUnitId = UnitGetId(hPlayer);
	for (ptVisit = pInv->ptVisits; ptVisit; ptVisit = ptVisit->ptNext)
	{
		if (ptVisit->dwUnitId == dwUnitId)
			return ptVisit;
	}
#line 1261
	ptVisit = (NPCVISIT *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(NPCVISIT));
	ptVisit->dwUnitId = dwUnitId;
	ptVisit->ptNext = pInv->ptVisits;
	pInv->ptVisits = ptVisit;
	return ptVisit;
}

void __fastcall SUnitProxyResetNpc(GAME *ptGame  , NPCPROXY *pInv , UNIT *hNpc)
{
	SUnitProxyFreeNpc(ptGame, pInv);
	pInv->ItemList.bStockFilled = 0;
	pInv->ItemList.dwTick = 0;
	pInv->ptInventory = INVENTORYCreate(ptGame->pMemPool, NULL);
	if (hNpc)
		hNpc->ptInventory = (struct INVENTORY *)pInv->ptInventory;
}

void __fastcall SUnitProxyInit(void)
{
	int nMonsters;
	int mc;

	nMonsters = sgptDataTables->nMonsterStats;
	for (mc = 0; mc < nMonsters; mc++)
	{
		if (!SUnitProxyIsInteract(mc))
			continue;
		switch (mc)
		{
		case 154:	SUnitProxyBuildVendor(2);	break;
		case 178:	SUnitProxyBuildVendor(3);	break;
		case 252:	SUnitProxyBuildVendor(10);	break;
		case 148:	SUnitProxyBuildVendor(0);	break;
		case 177:	SUnitProxyBuildVendor(5);	break;
		case 202:	SUnitProxyBuildVendor(4);	break;
		case 147:	SUnitProxyBuildVendor(1);	break;
		case 199:	SUnitProxyBuildVendor(9);	break;
		case 253:	SUnitProxyBuildVendor(6);	break;
		case 257:	SUnitProxyBuildVendor(12);	break;
		case 405:	SUnitProxyBuildVendor(13);	break;
		case 254:	SUnitProxyBuildVendor(7);	break;
		case 255:	SUnitProxyBuildVendor(8);	break;
		case 511:	SUnitProxyBuildVendor(15);	break;
		case 514:	SUnitProxyBuildVendor(16);	break;
		case 513:	SUnitProxyBuildVendor(14);	break;
		case 512:	SUnitProxyBuildVendor(16);	break;
		}
	}
}

void __fastcall SUnitProxyBuildVendor(int nVendor)
{
	ITEMSTATSDATATBLDESC *ptDesc;
	int nCount;
	int nPerm;
	int i;

	ptDesc = ItemTblsGetItemStatsDesc();
	if (sgabVendorBuilt[nVendor])
		return;
	sgabVendorBuilt[nVendor] = 1;
	nCount = 0;
	nPerm = 0;
	for (i = 0; i < ptDesc->nSize; i++)
	{
		if (!ptDesc->ptItemStats[i].spawnable || (!ptDesc->ptItemStats[i].Max[nVendor] && !ptDesc->ptItemStats[i].MagicMax[nVendor]))
			continue;
		if (!ptDesc->ptItemStats[i].PermStoreItem)
			nCount++;
		else
			nPerm++;
	}
#line 1315
	sgatVendorLists[nVendor].pItemStats = (NPCITEMSTAT *)D2ALLOCPOOL(NULL, nCount * sizeof(NPCITEMSTAT));
	memset(sgatVendorLists[nVendor].pItemStats, 0, nCount * sizeof(NPCITEMSTAT));
	sgatVendorLists[nVendor].nItemStats = nCount;
#line 1320
	sgatVendorLists[nVendor].pnPermItems = (int *)D2ALLOCPOOL(NULL, nPerm * sizeof(int));
	memset(sgatVendorLists[nVendor].pnPermItems, 0, nPerm * sizeof(int));
	sgatVendorLists[nVendor].nPermItems = nPerm;
	nCount = 0;
	nPerm = 0;
	for (i = 0; i < ptDesc->nSize; i++)
	{
		if (!ptDesc->ptItemStats[i].spawnable || (!ptDesc->ptItemStats[i].Max[nVendor] && !ptDesc->ptItemStats[i].MagicMax[nVendor]))
			continue;
		if (!ptDesc->ptItemStats[i].PermStoreItem)
		{
			sgatVendorLists[nVendor].pItemStats[nCount].Min = ptDesc->ptItemStats[i].Min[nVendor];
			sgatVendorLists[nVendor].pItemStats[nCount].Max = ptDesc->ptItemStats[i].Max[nVendor];
			sgatVendorLists[nVendor].pItemStats[nCount].MagicMin = ptDesc->ptItemStats[i].MagicMin[nVendor];
			sgatVendorLists[nVendor].pItemStats[nCount].MagicMax = ptDesc->ptItemStats[i].MagicMax[nVendor];
			sgatVendorLists[nVendor].pItemStats[nCount].MagicLvl = ptDesc->ptItemStats[i].MagicLvl[nVendor];
			sgatVendorLists[nVendor].pItemStats[nCount].dwClassId = ptDesc->ptItemStats[i].code;
			nCount++;
		}
		else
			sgatVendorLists[nVendor].pnPermItems[nPerm++] = ptDesc->ptItemStats[i].code;
	}
}

void __fastcall SUnitProxyFreeVendors(void)
{
	int i;

	for (i = 0; i < SUNITPROXY_NUMVENDORS; i++)
	{
		if (sgabVendorBuilt[i] == 1)
		{
			sgabVendorBuilt[i] = 0;
			if (sgatVendorLists[i].pItemStats)
			{
#line 1437
				D2FREEPOOL(NULL, sgatVendorLists[i].pItemStats);
				sgatVendorLists[i].pItemStats = NULL;
			}
			if (sgatVendorLists[i].pnPermItems)
			{
#line 1442
				D2FREEPOOL(NULL, sgatVendorLists[i].pnPermItems);
				sgatVendorLists[i].pnPermItems = NULL;
			}
		}
	}
}

void __fastcall SUnitProxyRemovePlayerInv(GAME *ptGame, UNIT *hNpc, UNIT *hPlayer)
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptPlayerInv;
	NPCPLAYERINV *ptPrevInv;
	DWORD dwUnitId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	dwUnitId = UnitGetId(hPlayer);
	if (pInv == NULL || !pInv->dwGambler)
		return;
	ptPrevInv = NULL;
	for (ptPlayerInv = pInv->ptPlayerInvs; ptPlayerInv; ptPrevInv = ptPlayerInv, ptPlayerInv = ptPlayerInv->ptNext)
	{
		if (ptPlayerInv->dwUnitId == dwUnitId)
		{
			if (ptPrevInv)
				ptPrevInv->ptNext = ptPlayerInv->ptNext;
			else
				pInv->ptPlayerInvs = ptPlayerInv->ptNext;
			if (ptPlayerInv->ptInventory)
			{
				SUnitProxyFreeItems(ptGame, ptPlayerInv->ptInventory);
				INVENTORYDestroy(ptPlayerInv->ptInventory);
				ptPlayerInv->ptInventory = NULL;
			}
#line 1488
			D2FREEPOOL(ptGame->pMemPool, ptPlayerInv);
			break;
		}
	}
}
