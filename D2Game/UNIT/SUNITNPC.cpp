/* The statement logic of SUnitNpcInteract, SUnitNpcSell, SUnitNpcBuyItem, SUnitNpcShowItem, SUnitNpcRefillHealer, SUnitNpcSendStock, SUnitNpcTakeCharges, SUnitNpcRollStockCode, SUnitNpcRunOrder, SUnitNpcFillGamble, SUnitNpcUpgradeGamble, SUnitNpcFillStock and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\UNIT\\SUNITNPC.CPP"
#include "../D2game.h"
#include "MinMax.h"
#include "../GAME/Clients.h"
#include "Party.h"	/* FIT: not used here; the number of names decides ties in SUnitNpcBuyItem and SUnitNpcFillStock (13 of 79 headers fit) */
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrMsg.h"
#include "../GAME/Targets.h"
#include "../AI/AiGeneral.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q3.h"
#include "SUnit.h"
#include "sunitproxy.h"
#include "SUNITNPC.h"
#include "../SKILLS/Skills.h"
#include "UnitStat.h"
#include "../MONSTER/MonsterRead.h"
#include "../QUESTS/a5q1.h"
#include "../QUESTS/a5q4.h"
#include "../MONSTER/MonsterSpawn.h"

#define NPC_MAXFAILED			32
#define NPC_GAMBLEITEMS			14
#define NPC_GAMBLETRIES			100

#define SCMD_NPCRESULT			42
#define SCMD_HIRE				78
#define SCMD_HIRELIST			79
#define SCMD_HIREGIVEN			80
#define SCMD_NPCREWARD			88

#define NPCRESULT_BOUGHT		0
#define NPCRESULT_SOLD			1
#define NPCRESULT_REPAIRED		2
#define NPCRESULT_REPAIREDALL	3
#define NPCRESULT_HIRED			5
#define NPCRESULT_HEALED		6
#define NPCRESULT_NOITEM		7
#define NPCRESULT_REFUSED		9
#define NPCRESULT_NOROOM		10
#define NPCRESULT_NOSALE		11
#define NPCRESULT_NOGOLD		12
#define NPCRESULT_NOHEAL		14
#define NPCRESULT_NOHIRE		15

#define NPCHIRE_MAX				69
#define NUM_ITEM_TYPES			103
#define ITEMCODE_NONE			538976288
#define HIRE_OFFERS				10

struct NPCGAMBLELIST
{
 	int			nCount;
 	DWORD		*pdwRows;
 	int			anLevelCount[100];
};
typedef struct NPCGAMBLELIST NPCGAMBLELIST;

static DWORD sgdwItemRin = 0;
static DWORD sgdwItemAmu = 0;
DWORD gdwNpcHealerId;

#define NPCSENDRESULT(hPlayer, bResult, dwId, bField01) \
	SCmdSendNpcResult(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), SCMD_NPCRESULT, (bResult), \
		StatsUnitGetValue(hPlayer, STATS_GOLD, 0), dwId, bField01); \

#define NPC_ACTS				5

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
typedef struct HIREOFFER HIREOFFER;

int __fastcall SUnitNpcGetHireRange(GAME *ptGame, int nNpcClass, int *pnFirst, int *pnLast, int *pnHireClass)
{
	HIRELINGTXT *ptHireStats;

	ptHireStats = MonsterTblsFindHirelingBySeller(ptGame->fExpansion, nNpcClass, 0, NULL);
#line 72
	D2ASSERT(ptHireStats);
	*pnFirst = ptHireStats->wNameFirst;
	*pnLast = ptHireStats->wNameLast;
	if (pnHireClass)
		*pnHireClass = ptHireStats->Class;
	return *pnLast - *pnFirst + 1;
}

void __fastcall SUnitNpcVisitStock(GAME *ptGame, UNIT *hPlayer, UNIT *hNPC, BOOL fOwn); 

static void * SUnitNpcInventory(UNIT *h)
{
	return h->ptInventory;
}

BOOL __fastcall SUnitNpcPayGoldI(GAME *ptGame, UNIT *hPlayer, int nPrice)
{
	int nGold;

	nGold = StatsUnitGetValue(hPlayer, STATS_GOLD, 0);
	if (StatsUnitGetValue(hPlayer, STATS_GOLDBANK, 0) + nGold < nPrice)
		return FALSE;
	if (nPrice <= nGold)
	{
		UnitStatAdd(hPlayer, STATS_GOLD, -nPrice);
		return TRUE;
	}
	UnitStatAdd(hPlayer, STATS_GOLD, -nGold);
	UnitStatAdd(hPlayer, STATS_GOLDBANK, nGold - nPrice);
	return TRUE;
}

void __fastcall SUnitNpcInitHires(GAME *ptGame, DWORD dwClassId, NPCPROXY *pInv )
{
	MONPETDESC *ptHires;
	D2SEED *ptSeed;
	int nFirst;
	int nLast;
	int nCount;
	int nId;
	int nOffer;
	int nStart;
	int i;

	if (pInv->ItemList.bHiresDrawn)
		return;
	pInv->ItemList.bHiresDrawn = 1;
	if (pInv->ptHires)
		return;
#line 94
	ptHires = (MONPETDESC *)D2ALLOCPOOL(ptGame->pMemPool, NPCHIRE_MAX * sizeof(MONPETDESC));
	pInv->ptHires = ptHires;
	memset(ptHires, 0, NPCHIRE_MAX * sizeof(MONPETDESC));
	ptSeed = SUnitProxyGetSeed(ptGame);
	ptHires = pInv->ptHires;
	nCount = SUnitNpcGetHireRange(ptGame, dwClassId, &nFirst, &nLast, NULL);
	for (nId = nFirst; nId <= nLast; nId++)
	{
		i = nId - nFirst;
		if (i >= nCount)
			break;
		ptHires[i].wHireId = (WORD)(i + nFirst);
		ptHires[i].dwSeed = SeedStep(ptSeed);
		ptHires[i].dwHired = 0;
		ptHires[i].dwOffered = 0;
	}
	for (nOffer = 0; nOffer < HIRE_OFFERS; nOffer++)
	{
		i = SeedRoll(ptSeed, nCount);
		nStart = i;
		for (;;)
		{
			if (!ptHires[i].dwOffered && !ptHires[i].dwHired)
			{
				ptHires[i].dwOffered = 1;
				break;
			}
			i++;
			if (i >= nCount)
				i = 0;
			if (i == nStart)
				return;
		}
	}
}

void __fastcall SUnitNpcRestoreItem(GAME *ptGame, UNIT *hItem, UNIT *hOwner)
{
	int nQuantity;
	int nDurability;

	if (!ITEMSTestRepairable(hItem))
		return;
	if (ITEMSGetTypeThrowable(hItem) && ITEMSGetTypeStackable(hItem))
	{
		nQuantity = ITEMSGetTypeMaxStack(hItem);
		StatsUnitSetValue(hItem, STATS_QUANTITY, nQuantity, 0);
		if (hOwner)
#line 168
			SCmdSendItemStat(SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__), hItem, 1, STATS_QUANTITY, nQuantity, 0);
	}
	ITEMSModeRestoreCharges(ptGame, hOwner, hItem);
#line 174
	if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
	{
		ITEMSModeRepairItem(ptGame, hOwner, hItem);
		return;
	}
	nDurability = StatsUnitCalcMaxDurability(hItem);
	if (nDurability > 0)
	{
		StatsUnitSetValue(hItem, STATS_DURABILITY, nDurability, 0);
		if (hOwner)
#line 186
			SCmdSendItemStat(SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__), hItem, 1, STATS_DURABILITY, nDurability, 0);
	}
}

void __fastcall SUnitNpcShowItem(UNIT *hNpc, UNIT *hItem, GAME *ptGame, BOOL fShow, DWORD dwUnused)
{
	ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 1);
	if (!fShow)
		return;
	UnitSetFlag(hItem, 4);
#line 216
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		ITEMSDataSetFlags(hItem, 1, 1);
	UnitSetChanged(hNpc, 1);
	(void)INVENTORYAddDeltaNode(hNpc->ptInventory, hItem);
}

void __fastcall SUnitNpcRepairEach(GAME *ptGame, UNIT *hItem, UNIT *hOwner)
{
	SUnitNpcRestoreItem(ptGame, hItem, hOwner);
}

/* FIT: written for the fold order of the link: no caller and no witness; the id of the npc that heals */
DWORD SUnitNpcGetHealerId(void)
{
	return gdwNpcHealerId;
}

UNIT *__fastcall SUnitNpcCreateStockItem(UNIT *hNPC, DWORD dwCode, GAME *ptGame, BOOL fAdd, int nQuality, int nLevel, int nPlrLevel)
{
	ITEMSTXT *ptItemsTxt;
	UNIT *hItem;
	BOOL fOk;
	BYTE bPage;
	int nRow;
	DWORD dwRoll;
	DWORD dwNewCode;
	D2SEED *ptSeed;
	const char *pszName;
	int i;
	int j;

#line 241
	D2ASSERT(ptGame);
#line 242
	D2ASSERT(hNPC);
	ptItemsTxt = ItemTblsFindItemByCode(dwCode, &nRow);
	dwNewCode = dwCode;
	if (ptGame->bDifficultyLevel > 0 && nPlrLevel > 25)
	{
		if (ptGame->bDifficultyLevel == 1)
		{
			ptSeed = SUnitProxyGetSeed(ptGame);
			dwRoll = SeedRoll(ptSeed, 100000);
			if (dwRoll < (DWORD)(nLevel * 64 + 4000) && ptItemsTxt->ubercode && ptItemsTxt->ubercode != ITEMCODE_NONE)
			{
				ItemTblsFindItemByCode(ptItemsTxt->ubercode, &nRow);
				dwNewCode = ptItemsTxt->ubercode;
			}
			else if (ptItemsTxt->NightmareUpgrade != 544766072)
			{
				ItemTblsFindItemByCode(ptItemsTxt->NightmareUpgrade, &nRow);
				dwNewCode = ptItemsTxt->NightmareUpgrade;
			}
		}
		else
		{
			ptSeed = SUnitProxyGetSeed(ptGame);
			dwRoll = SeedRoll(ptSeed, 100000);
			if (ptGame->fExpansion && dwRoll < (DWORD)(nLevel * 16 + 1000) && ptItemsTxt->ultracode && ptItemsTxt->ultracode != ITEMCODE_NONE)
			{
				ItemTblsFindItemByCode(ptItemsTxt->ultracode, &nRow);
				dwNewCode = ptItemsTxt->ultracode;
			}
			else if (dwRoll < (DWORD)(nLevel * 128 + 5000) && ptItemsTxt->ubercode != ITEMCODE_NONE && ptItemsTxt->ubercode)
			{
				ItemTblsFindItemByCode(ptItemsTxt->ubercode, &nRow);
				dwNewCode = ptItemsTxt->ubercode;
			}
			if (ptItemsTxt->HellUpgrade != 544766072)
			{
				ItemTblsFindItemByCode(ptItemsTxt->HellUpgrade, &nRow);
				dwNewCode = ptItemsTxt->HellUpgrade;
			}
		}
	}
	hItem = NULL;
	for (i = 0; i < 2; i++)
	{
		for (j = 0; ; )
		{
			fOk = TRUE;
			hItem = ITEMSCreate(hNPC, nRow, ptGame, 4, nQuality, 0, 1, nLevel, FALSE, 0, 0);
			if (ITEMSDataGetModType(hItem) == 1)
			{
				pszName = (const char *)ItemTblsGetLowQualityItem(ITEMSDataGetUniqueOrSetRow(hItem));
				if (!_stricmp(pszName, "Cracked"))
				{
					ITEMSFree(ptGame, hItem);
					hItem = NULL;
					fOk = FALSE;
				}
			}
			j++;
			if (fOk)
				break;
			if (j >= 5)
				return NULL;
		}
		if (dwNewCode != ITEMSGetTypeCode(hItem))
		{
			ITEMSFree(ptGame, hItem);
			nQuality = 2;
			hItem = NULL;
		}
		else
			i = 2;
	}
	if (hItem)
	{
		bPage = ITEMSGetStorePage(hItem);
		if (bPage == 255)
		{
			ITEMSFree(ptGame, hItem);
			return NULL;
		}
		ITEMSDataSetPage(hItem, bPage);
		SUnitNpcRestoreItem(ptGame, hItem, NULL);
#line 347
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNPC, UnitGetId(hItem), UnitReadX(hItem), UnitReadY(hItem), TRUE, TRUE, NULL))
		{
			if (bPage == 1)
			{
				ITEMSDataSetPage(hItem, 2);
#line 353
				if (ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNPC, UnitGetId(hItem), UnitReadX(hItem), UnitReadY(hItem), TRUE, TRUE, NULL))
				{
					SUnitNpcShowItem(hNPC, hItem, ptGame, fAdd, 0);
					return hItem;
				}
			}
			SUnitProxyGiveItem(hNPC, ptGame, hItem, 0);
			return NULL;
		}
		SUnitNpcShowItem(hNPC, hItem, ptGame, fAdd, 0);
	}
	return hItem;
}

extern void __fastcall SUnitNpcTakeGamble(UNIT *hPlayer, UNIT *hNpc, UNIT *hItem, GAME *ptGame, BOOL fToNpc);
__inline void __fastcall SUnitNpcTakeGamble(UNIT *hPlayer, UNIT *hNpc, UNIT *hItem, GAME *ptGame, BOOL fToNpc)
{
	void *hInventory;
	int nResult;

	if (hItem == NULL || hNpc == NULL)
	{
		return;
	}
	hInventory = SUnitProxyGetPlayerInventory(ptGame, hPlayer, hNpc);
	if (hInventory != NULL)
	{
		ITEMSModeTakeToCursor(ptGame, hNpc, UnitGetId(hItem), &nResult, 0, FALSE, hInventory, FALSE);
		if (fToNpc != FALSE)
		{
			hItem->dwFlags |= 16;
			UnitSetChanged(hNpc, 1);
			(void)INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSDataSetCmdFlags(hItem, 1, 1);
		}
		else
		{
			ITEMSFree(ptGame, hItem);
		}
		return;
	}
#line 395
	ErrorManagerLog("Error at line %d of file %s", __LINE__, D2_THIS_FILE);
}

void __fastcall SUnitNpcReleaseItem(UNIT *hNPC  , UNIT *hItem , GAME *ptGame  , BOOL fToNpc)
{
	int nResult;

#line 404
	D2ASSERT(ptGame);
#line 405
	D2ASSERT(hNPC);
#line 406
	D2ASSERT(hItem);
	ITEMSModeTakeToCursor(ptGame, hNPC, UnitGetId(hItem), &nResult, 0, FALSE, NULL, FALSE);
	if (fToNpc)
	{
		hItem->dwFlags |= 16;
		UnitSetChanged(hNPC, 1);
		(void)INVENTORYAddDeltaNode(hNPC->ptInventory, hItem);
		ITEMSDataSetCmdFlags(hItem, 1, 1);
		return;
	}
	ITEMSFree(ptGame, hItem);
}

static __inline void SUnitNpcSendHireI(CLIENT *ptClient, WORD wId, DWORD dwSeed)
{
	SCMDHIRE tPacket;

	tPacket.wId = wId;
	tPacket.bCmd = SCMD_HIRE;
	tPacket.dwSeed = dwSeed;
	SCmdSendHire(ptClient, &tPacket);
}

void __fastcall SUnitNpcSendHires(GAME *ptGame, CLIENT *ptClient, UNIT *hNpc, BOOL bFirst)
{
	NPCPROXY *pInv;
	MONPETDESC *ptHires;
	DWORD dwClassId;
	int nIndex;
	int nFirst;
	int nLast;
	int nCount;
	int i;

	if (hNpc == NULL)
		return;
	if (UnitGetClass(hNpc) != MONSTER_KASHYA && UnitGetClass(hNpc) != MONSTER_GREIZ && UnitGetClass(hNpc) != MONSTER_QUAL_KEHK && UnitGetClass(hNpc) != MONSTER_ASHEARA)
		return;
	SCmdSendCmd(ptClient, SCMD_HIRELIST);
	pInv = SUnitProxyFindNpcOf(ClientGetGame(ptClient), hNpc, &nIndex);
	if (pInv == NULL)
		return;
	dwClassId = UnitGetClass(hNpc);
	if (!pInv->ItemList.bHiresDrawn)
		SUnitNpcInitHires(ClientGetGame(ptClient), dwClassId, pInv);
	ptHires = pInv->ptHires;
	nCount = SUnitNpcGetHireRange(ptGame, dwClassId, &nFirst, &nLast, NULL);
	for (i = 0; i < nCount; i++)
	{
		if (ptHires[i].dwOffered && !ptHires[i].dwHired)
			SUnitNpcSendHireI(ptClient, ptHires[i].wHireId, ptHires[i].dwSeed);
	}
}

extern __inline int SUnitNpcStockLevelI(GAME *ptGame, UNIT *hNpc, int nPlrLevel)
{
	NPCPROXY *pInv;
	int nLevel;
	int nIndex;

	if (ptGame->bDifficultyLevel)
		nLevel = nPlrLevel;
	else
	{
		pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
		if (pInv)
		{
			int anLevelCap[NPC_ACTS] = { 12, 20, 28, 36, 45 };

			if (pInv->ItemList.bAct < NPC_ACTS)
			{
				if (anLevelCap[pInv->ItemList.bAct] < nPlrLevel)
					nLevel = anLevelCap[pInv->ItemList.bAct];
				else
					nLevel = nPlrLevel;
			}
			else
				nLevel = nPlrLevel;
		}
		else
			nLevel = nPlrLevel;
	}
	return nLevel;
}

void __fastcall SUnitNpcFillStock(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, NPCSTATE *pList)
{
	NPCPROXY *pNPCNode;
	D2SEED *ptSeed;
	int nPlrLevel;
	int nLevel;
	int nFailed;
	int nIndex;
	int nBonus;
	int i;
	DWORD dwCount;
	DWORD j;
	DWORD dwRoll;
	int nQuality;
	UNIT *hItem;
	ITEMSTXT *ptItemsTxt;

	ptSeed = SUnitProxyGetSeed(ptGame);
	pList->dwTick = GetTickCount();
	nFailed = 0;
	pNPCNode = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pNPCNode)
	{
		nPlrLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
		nLevel = SUnitNpcStockLevelI(ptGame, hNpc, nPlrLevel + 5);
		for (i = 0; i < pNPCNode->ItemList.tStock.nItemStats; i++)
		{
			int nRow;
			int nMagicRow;

			ptItemsTxt = ItemTblsFindItemByCode(pList->tStock.pItemStats[i].dwClassId, &nRow);
			if (ptItemsTxt->level > nLevel)
				continue;
			if (nLevel >= 25)
				dwCount = 0;
			else
				dwCount = SeedBetween(ptSeed, pNPCNode->ItemList.tStock.pItemStats[i].Min, pNPCNode->ItemList.tStock.pItemStats[i].Max + 1);
			if (ptItemsTxt->version >= 100 && ptGame->wField50New < 100)
				continue;
			for (j = 0; j < dwCount; j++)
			{
				nQuality = 2;
				dwRoll = SeedRoll(ptSeed, 100);
				if (nLevel < 5)
				{
					if (dwRoll > 90)
						nQuality = 1;
				}
				else if (nLevel < 10)
				{
					if (dwRoll > 85)
						nQuality = 3;
				}
				else if (dwRoll >= 75)
					nQuality = 3;
				if (!SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.tStock.pItemStats[i].dwClassId, ptGame, TRUE, nQuality, nLevel, nPlrLevel))
					nFailed++;
				if (nFailed > NPC_MAXFAILED)
					return;
			}
			ItemTblsFindItemByCode(pList->tStock.pItemStats[i].dwClassId, &nMagicRow);
			if (ITEMSTestTypeBitfieldFirstBit(nMagicRow) == 1 && pList->tStock.pItemStats[i].MagicLvl <= nLevel)
			{
				nBonus = 1;
				if (nLevel >= 25)
					nBonus = SeedBetween(ptSeed, 1, 3) + 1;
				dwCount = SeedBetween(ptSeed, pNPCNode->ItemList.tStock.pItemStats[i].MagicMin, pNPCNode->ItemList.tStock.pItemStats[i].MagicMax + nBonus);
				for (; dwCount > 0; dwCount--)
				{
					if (!SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.tStock.pItemStats[i].dwClassId, ptGame, TRUE, 4, nLevel, nPlrLevel))
						nFailed++;
				}
			}
		}
		for (i = 0; i < pNPCNode->ItemList.tStock.nPermItems; i++)
		{
			int nPermRow;

			hItem = SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.tStock.pnPermItems[i], ptGame, TRUE, 2, nLevel, nPlrLevel);
			if (hItem)
			{
				ptItemsTxt = ItemTblsFindItemByCode(pList->tStock.pnPermItems[i], &nPermRow);
				if (ptItemsTxt->code == ' vqc' || ptItemsTxt->code == ' vqa')
					StatsUnitSetValue(hItem, STATS_QUANTITY, ITEMSGetTypeMaxStack(hItem), 0);
			}
			else
				nFailed++;
			if (nFailed > NPC_MAXFAILED)
				return;
		}
		return;
	}
#line 693
	D2ASSERT(pNPCNode != NULL);
}

void SUnitNpcSendStock(UNIT *hNPC, void *hInventory)
{
	void *hNode;
	void *hNext;
	UNIT *hItem;

	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hItem = INVENTORYNodeGetKeyA(hNode);
		hNext = INVENTORYNodeGetNext(hNode);
		UnitSetFlag(hItem, 4);
#line 710
		if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
			ITEMSDataSetFlags(hItem, 1, 1);
		(void)INVENTORYAddDeltaNode(hNPC->ptInventory, hItem);
	}
}

void __fastcall SUnitNpcOpenTrade(GAME *ptGame, UNIT *hPlayer, UNIT *hNPC  , BOOL fFirst, BOOL fOwn)
{
	NPCPROXY *pInv;
	NPCSTATE *ptState;
	void *hInventory;
	int nIndex;

	if (hNPC == NULL)
		return;
	pInv = SUnitProxyFindNpcOf(ptGame, hNPC, &nIndex);
	if (pInv == NULL)
		return;
	pInv->dwTradeOpened = 1;
	pInv->dwUnitId = UnitGetId(hNPC);
	SUnitNpcVisitStock(ptGame, hPlayer, hNPC, fOwn);
	if (UnitGetClass(hNPC) == MONSTER_KASHYA || UnitGetClass(hNPC) == MONSTER_QUAL_KEHK || UnitGetClass(hNPC) == MONSTER_GREIZ)
		return;
	if (fFirst && !fOwn)
	{
		ptState = &pInv->ItemList;
		if (ptState->bRenewPending)
		{
			ptState->bRenewPending = 0;
			SUnitProxyResetNpc(ptGame, pInv, hNPC);
			SUnitNpcFillStock(ptGame, hPlayer, hNPC, ptState);
			ptState->bStockFilled = 1;
		}
	}

	UnitSetChanged(hNPC, 1);
	if (!fOwn)
		SUnitNpcSendStock(hNPC, SUnitNpcInventory(hNPC));
	else
	{
		hInventory = SUnitProxyGetPlayerInventory(ptGame, hPlayer, hNPC);
		if (hInventory)
			SUnitNpcSendStock(hNPC, hInventory);
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
BOOL __fastcall SUnitNpcRollStockCode(GAME *ptGame, UNIT *hNpc, D2SEED *ptSeed, int nLevel, DWORD *pdwCode, DWORD *pdwArg)
{
	NPCPROXY *pInv;
	NPCSTATE *ptState;
	DWORD dwArg;
	int nIndex;
	int nRow;
	int nClass;

	dwArg = *pdwArg;
	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv)
	{
		ptState = &pInv->ItemList;
		if (ptState && ptState->bVendor && ptState->tStock.nItemStats && ptState->tStock.pItemStats)
		{
			nRow = SeedRoll(ptSeed, ptState->tStock.nItemStats);
			SeedStep(ptSeed);
			ItemTblsFindItemByCode(ptState->tStock.pItemStats[nRow].dwClassId, &nClass);
			ITEMSTestTypeBitfieldFirstBit(nClass);
			*pdwCode = ptState->tStock.pItemStats[nRow].dwClassId;
			*pdwArg = dwArg;
			return TRUE;
		}
#line 879
		D2ASSERT(ptState);
#line 880
		D2ASSERT(ptState->bVendor);
	}
#line 885
	D2ASSERT(pInv);
	*pdwCode = 0;
	return FALSE;
}

BOOL SUnitNpcIsPermItem(GAME *ptGame, UNIT *hNpc, UNIT *hItem)
{
	NPCPROXY *pInv;
	DWORD dwCode;
	int nIndex;
	int i;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv == NULL)
		return FALSE;
	dwCode = ITEMSGetTypeCode(hItem);
	if (ptGame->bDifficultyLevel > 0)
	{
		if (dwCode == ' 4ph' || dwCode == ' 5ph' || dwCode == ' 4pm' || dwCode == ' 5pm')
			return TRUE;
	}
	for (i = 0; i < pInv->ItemList.tStock.nPermItems; i++)
	{
		if (dwCode == pInv->ItemList.tStock.pnPermItems[i])
			return TRUE;
	}
	return FALSE;
}

void __fastcall SUnitNpcAddGold(GAME *ptGame, UNIT *hPlayer, DWORD dwAmount)
{
	ITEMSAddGold(ptGame, hPlayer, dwAmount);
}

void SUnitNpcTakeCharges(UNIT *hPlayer, int nSkill, int nTaken)
{
	void *ptSkill;
	int nCharges;

	if (nSkill < 0)
		return;
	ptSkill = SkillsFindByKeyAnyItem(hPlayer, nSkill);
	if (ptSkill == NULL)
		return;
	nCharges = SkillsGetNodeCount(ptSkill) - nTaken;
	if (nCharges <= 0)
	{
		if (UnitGetRightSkill(hPlayer) == ptSkill)
			SkillsSetCurrent(hPlayer, FALSE, SKILL_ATTACK, -1);
		nCharges = 0;
	}
	SkillsSetNodeCount(ptSkill, nCharges);
#line 1015
	SCmdSendSkillState(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), (BYTE)UnitGetType(hPlayer), UnitGetId(hPlayer), (WORD)nSkill, (BYTE)nCharges);
}

UNIT *__fastcall SUnitNpcCopyItem(GAME *ptGame, UNIT *hItem, UNIT *hOwner);

int __fastcall SUnitNpcSell(GAME *ptGame  , UNIT *hPlayer, DWORD dwNpcId, DWORD dwItemId, WORD wItemMode, DWORD dwUnused4)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hItem;
	UNIT *hCopy;
	NPCVISIT *ptVisit;
	BOOL fSellable;
	int nPrice;
	int nMaxDurability;
	int nMaxStack;
	int nIndex;
	BYTE bPage;
	CLIENT *ptClient;
	int nNpcClass;
	const char *pszLowQuality;
	NPCPROXY *ptProxy;

#line 1166
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
		return 1;
	if (hNpc == NULL || hInteract != hNpc)
	{
#line 1177
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return 1;
	}
	if (!ITEMSIsInInventory(hPlayer, hItem, NULL))
	{
#line 1186
		NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, -1, 0);
		return 3;
	}
	if (UnitGetMode(hItem) == wItemMode)
	{
		if (!ITEMSTestSellable(hItem))
		{
#line 1214
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
			return 3;
		}
	}
	else
	{
#line 1191
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return 3;
	}
	nNpcClass = UnitGetClass(hNpc);
	nPrice = ITEMSGetPrice(hPlayer, hItem, ptGame->bDifficultyLevel, PlayerReadQuestRecord(ptGame, hPlayer), nNpcClass, 1);
	fSellable = TRUE;
	if (ITEMSDataGetModType(hItem) == 1)
	{
		pszLowQuality = (const char *)ItemTblsGetLowQualityItem(ITEMSDataGetUniqueOrSetRow(hItem));
		if (!_stricmp(pszLowQuality, "Cracked"))
			fSellable = FALSE;
	}
#line 1252
	if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
		fSellable = FALSE;
	if (ITEMSGetType(hItem) == ITEMTYPE_EAR)
		fSellable = FALSE;
#line 1260
	if (ITEMSDataTestFlagsDebug(hItem, 16777216, __LINE__, D2_THIS_FILE))
		fSellable = FALSE;
#line 1264
	if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_ETHEREAL, __LINE__, D2_THIS_FILE))
		fSellable = FALSE;
#line 1266
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		fSellable = FALSE;
	if (ITEMSModeGetCarryOne(hItem))
		fSellable = FALSE;
	ptProxy = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	ptVisit = SUnitProxyAddVisit(ptGame, ptProxy, hPlayer);
	if (ptVisit->bOwnStock)
		fSellable = FALSE;
	hCopy = NULL;
	if (fSellable && !SUnitNpcIsPermItem(ptGame, hNpc, hItem))
	{
		hCopy = SUnitNpcCopyItem(ptGame, hItem, hNpc);
		if (hCopy == NULL)
		{
#line 1295
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
			return 3;
		}
		UnitSetMode(hCopy, 4);
	}
	if (fSellable && hCopy)
	{
		bPage = ITEMSGetStorePage(hCopy);
		if (bPage == 255)
			ITEMSFree(ptGame, hCopy);
		else
		{
			ITEMSDataSetPage(hCopy, bPage);
#line 1312
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNpc, UnitGetId(hCopy), UnitReadX(hCopy), UnitReadY(hCopy), TRUE, TRUE, NULL))
			{
				if (bPage == 1)
				{
					ITEMSDataSetPage(hCopy, 2);
#line 1318
					if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNpc, UnitGetId(hCopy), UnitReadX(hCopy), UnitReadY(hCopy), TRUE, TRUE, NULL))
						ITEMSFree(ptGame, hCopy);
					else
					{
						SUnitNpcShowItem(hNpc, hCopy, ptGame, TRUE, 0);
						nMaxDurability = StatsUnitCalcMaxDurability(hCopy);
						StatsUnitSetValue(hCopy, STATS_DURABILITY, nMaxDurability, 0);
						nMaxStack = ITEMSGetTypeMaxStack(hCopy);
						StatsUnitSetValue(hCopy, STATS_QUANTITY, nMaxStack, 0);
					}
				}
				else
					ITEMSFree(ptGame, hCopy);
			}
			else
			{
				SUnitNpcShowItem(hNpc, hCopy, ptGame, TRUE, 0);
				nMaxDurability = StatsUnitCalcMaxDurability(hCopy);
				StatsUnitSetValue(hCopy, STATS_DURABILITY, nMaxDurability, 0);
				nMaxStack = ITEMSGetTypeMaxStack(hCopy);
				StatsUnitSetValue(hCopy, STATS_QUANTITY, nMaxStack, 0);
			}
		}
	}
	if (wItemMode == 0)
	{
		DWORD dwFlags;

		if (ITEMSIsA(hItem, ITEMTYPE_SCROLL))
		{
			int nSkill;

			nSkill = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0))->scrollskill;
			SUnitNpcTakeCharges(hPlayer, nSkill, 1);
		}
		else if (ITEMSIsA(hItem, ITEMTYPE_TOME))
		{
			int Count;
			int nSkill;

			Count = StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
			if (Count >= 0)
			{
				nSkill = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0))->bookskill;
				SUnitNpcTakeCharges(hPlayer, nSkill, Count);
			}
		}
#line 1366
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		dwFlags = 0;
		ITEMSSetOrClearFlags(&dwFlags, 32, 1);
		ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
		SCmdSendItemFromGrid(ptClient, hPlayer, hItem, dwFlags);
		ITEMSModeRemoveGridItem(ptGame, hPlayer, hItem, FALSE);
	}
	else if (wItemMode == 4)
	{
		if (!ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
#line 1377
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
			return 1;
		}
	}
	else
	{
		int nLoc;

		ITEMSModeUnequipToCursor(ptGame, hPlayer, ITEMSGetCategory(hItem), TRUE, &nLoc);
	}
	SUnitNpcAddGold(ptGame, hPlayer, nPrice);
#line 1387
	NPCSENDRESULT(hPlayer, NPCRESULT_SOLD, dwItemId, 3);
	return 0;
}

extern void __fastcall SUnitNpcRenewHires(GAME *ptGame, DWORD dwClassId, NPCPROXY *pInv );

void __fastcall SUnitNpcReplaceStock(GAME *ptGame, UNIT *hNpc, UNIT *hItem, UNIT *hPlayer, DWORD dwItemMode )
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptOwn;
	void *hNode;
	UNIT *hFound;
	void *hNext;
	DWORD dwPlayerId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv->dwGambler && dwItemMode == 2)
	{
		ptOwn = pInv->ptPlayerInvs;
		dwPlayerId = UnitGetId(hPlayer);
		for (; ptOwn; ptOwn = ptOwn->ptNext)
		{
			if (ptOwn->dwUnitId != dwPlayerId)
				continue;
			if (ptOwn->ptInventory == NULL)
				break;
			for (hNode = INVENTORYGetCategoryListHead(ptOwn->ptInventory); hNode; hNode = hNext)
			{
				hFound = INVENTORYNodeGetKeyA(hNode);
				hNext = INVENTORYNodeGetNext(hNode);
				if (hFound == hItem)
				{
					SUnitNpcTakeGamble(hPlayer, hNpc, hItem, ptGame, TRUE);
					return;
				}
			}
			break;
		}
	}
	if (!SUnitNpcIsPermItem(ptGame, hNpc, hItem))
		SUnitNpcReleaseItem(hNpc, hItem, ptGame, TRUE);
}

void __fastcall SUnitNpcRenewHires(GAME *ptGame, DWORD dwClassId, NPCPROXY *pInv )
{
	MONPETDESC *ptHires;
	int nFirst;
	int nLast;
	int nCount;
	int nLeft;
	int i;

	ptHires = pInv->ptHires;
	nLeft = 0;
	nCount = SUnitNpcGetHireRange(ptGame, dwClassId, &nFirst, &nLast, NULL);
	for (i = 0; i < nCount; i++)
	{
		if (ptHires[i].dwOffered && !ptHires[i].dwHired)
			nLeft++;
	}
	if (nLeft)
		return;
#line 1514
	D2FREEPOOL(ptGame->pMemPool, pInv->ptHires);
	pInv->ptHires = NULL;
	pInv->ItemList.bHiresDrawn = 0;
	SUnitNpcInitHires(ptGame, dwClassId, pInv);
}

void __fastcall SUnitNpcHireOffer(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, WORD wHire)
{
	HIREOFFER tOffer;
	NPCPROXY *pInv;
	MONPETDESC *ptHire;
	UNIT *hHire;
	int nHireClass;
	DWORD dwHireClass;
	DWORD dwClassId;
	int nLevel;
	int nIndex;
	int nFirst;
	int nLast;
	int nAct;
	int nDifficulty;
	void *pQuest;
	int nThreats;
	THREATNODE **pptThreats;

	nLevel = SUnitNpcStockLevelI(ptGame, hNpc, StatsUnitGetValue(hPlayer, STATS_LEVEL, 0));
	UnitGetPlrInfo(hPlayer);
	if (UnitGetClass(hNpc) == MONSTER_QUAL_KEHK)
	{
		pQuest = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pQuest, 36, 0))
		{
#line 1537
			NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, -1, 0);
			return;
		}
	}
	if (UnitGetClass(hNpc) == MONSTER_KASHYA && nLevel < 8)
	{
		pQuest = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pQuest, 2, 0))
		{
#line 1548
			NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, -1, 0);
			return;
		}
	}
	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv == NULL)
	{
#line 1561
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return;
	}
	dwClassId = UnitGetClass(hNpc);
	SUnitNpcGetHireRange(ptGame, dwClassId, &nFirst, &nLast, &nHireClass);
	dwHireClass = nHireClass;
	if (wHire < nFirst || wHire > nLast)
	{
#line 1576
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return;
	}
	ptHire = &pInv->ptHires[wHire - nFirst];
	if (ptHire->wHireId != wHire)
	{
#line 1590
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return;
	}
	if (ptHire->dwHired)
	{
#line 1597
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return;
	}
	nAct = MonsterKillsLogClassify(ptGame->fExpansion, 0, ptHire->wHireId);
	nDifficulty = ptGame->bDifficultyLevel;
	if (!MonsterKillsLogRollHireling(ptGame->fExpansion, hPlayer, ptHire->dwSeed, nAct, nDifficulty, &tOffer))
		return;
	if (!SUnitNpcPayGoldI(ptGame, hPlayer, tOffer.nCost))
	{
#line 1617
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
		return;
	}
	hHire = MonsterSpawnNear(ptGame, hNpc, dwHireClass, 1, 4, 0);
	if (hHire == NULL)
	{
		hHire = MonsterSpawnNear(ptGame, hPlayer, dwHireClass, 1, 4, 0);
		if (hHire == NULL)
		{
#line 1629
			NPCSENDRESULT(hPlayer, NPCRESULT_NOHIRE, -1, 0);
			return;
		}
	}
	ptHire->dwHired = 1;
	MonsterAIPetInit(ptGame, hPlayer, hHire, 65535, ptHire, FALSE);

	pptThreats = MonsterReadThreats(hNpc);
	nThreats = MonsterAICountThreats(pptThreats);
#line 1640
	SUnitNpcSendHires(ptGame, SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hNpc, (nThreats <= 1));
	NPCSENDRESULT(hPlayer, NPCRESULT_HIRED, UnitGetId(hHire), 0);
	SUnitNpcRenewHires(ptGame, dwClassId, pInv);
}

void __fastcall SUnitNpcFetchHireling(GAME *ptGame, UNIT *hPlayer)
{
	if (PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIREABLE, 0))
		PlayerPetsWarp(ptGame, hPlayer, UnitReadX(hPlayer), UnitReadY(hPlayer));
}

void __fastcall SUnitNpcWakeHireling(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling)
{
	UNIT *hOld;

	if (hHireling == NULL || hPlayer == NULL)
		return;
	hOld = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIREABLE, 0);
	if (hOld)
	{
		AiSetOwner(ptGame, hOld, -1, 1, 0, 0);
		PlayerPetsRemove(ptGame, hPlayer, UnitGetId(hOld), FALSE);
		DungeonRoomAddNode(UnitGetPathRoom(hOld), 1, UnitGetId(hOld));
		SUnitFree(ptGame, hOld);
	}
	UnitSetMode(hHireling, 1);
	StatsUnitSetValue(hHireling, STATS_HITPOINTS, StatsUnitCalcMaxHp(hHireling), 0);
	PlayerPetsReleaseHeld(ptGame, hPlayer, hHireling);
	TargetsAddToList(ptGame, hHireling, 0, hPlayer->nTargetListNo);
	StatsUnitSetActiveStateBit(hHireling, STATE_FREEZE, 0);
	StatsUnitSetActiveStateBit(hHireling, STATE_SHATTER, 0);
	StatsUnitSetActiveStateBit(hHireling, STATE_RECYCLED, 0);
	hHireling->dwFlags0 |= 67239950;
	hHireling->dwFlags &= ~262144;
	PlayerPetsWarp(ptGame, hPlayer, UnitReadX(hPlayer), UnitReadY(hPlayer));
	MonsterAIHirelingSendStats(ptGame, hPlayer, 0);
}

UNIT *__fastcall SUnitNpcRestoreHire(GAME *ptGame, UNIT *hPlayer, WORD wHire, DWORD dwSeed, WORD wHireId, DWORD dwHireClass, BOOL fDead)
{
	HIRELINGTXT *ptHireStats;
	MONPETDESC *ptHire;
	MONPETDESC tDesc;
	NPCPROXY *ptProxy;
	UNIT *hHire;
	int nAct;
	int nActOfPlayer;
	int nSeller;
	int nFirst;
	int nIndex;

	nAct = MonsterKillsLogClassify(ptGame->fExpansion, 0, wHire);
	nActOfPlayer = hPlayer->bAct;
#line 1714
	if (SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__))
#line 1716
		nActOfPlayer = ClientGetAct(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__));
	if (!ptGame->fExpansion && (nAct < 0 || nActOfPlayer != nAct))
		return NULL;
	if (wHireId != 65535)
		ptHireStats = MonsterTblsGetHireling(ptGame->fExpansion, wHireId, 1);
	else
		ptHireStats = MonsterTblsFindNextHireling(ptGame->fExpansion, nAct, ptGame->bDifficultyLevel, NULL);
#line 1729
	D2ASSERT(ptHireStats);
	nFirst = ptHireStats->wNameFirst;
	nSeller = ptHireStats->seller;
	if (!dwHireClass)
		dwHireClass = ptHireStats->Class;
	if (wHire < ptHireStats->wNameFirst || wHire > ptHireStats->wNameLast)
		wHire = ptHireStats->wNameFirst;
	ptProxy = SUnitProxyFindNpc(ptGame, nSeller, &nIndex);
	ptHire = ptProxy->ptHires;
	if (ptHire)
	{
		ptHire += wHire - nFirst;
		if (!ptHire->dwOffered)
			ptHire->dwHired = 1;
	}
	hHire = SUnitCreate(UNIT_MONSTER, dwHireClass, 0, 0, ptGame, NULL, 1, fDead ? 12 : 1, 0);
	if (hHire == NULL)
		return NULL;
	tDesc.dwSeed = dwSeed;
	tDesc.wHireId = wHire;
	MonsterAIPetInit(ptGame, hPlayer, hHire, wHireId, &tDesc, fDead);
	return hHire;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00577670) */
UNIT *__fastcall SUnitNpcFindStock(UNIT *hNpc, int nClass)
{
	void *hNode;
	void *hNext;
	UNIT *hItem;

	if (hNpc->ptInventory)
	{
		for (hNode = INVENTORYGetCategoryListHead(hNpc->ptInventory); hNode; hNode = hNext)
		{
			hItem = INVENTORYNodeGetKeyA(hNode);
			hNext = INVENTORYNodeGetNext(hNode);
			if (UnitGetClass(hItem) == nClass && !UnitReadFlag(hItem, 16))
				return hItem;
		}
	}
	return NULL;
}

UNIT *__fastcall SUnitNpcCopyItem(GAME *ptGame, UNIT *hItem, UNIT *hOwner)
{
	return ITEMSDuplicate(ptGame, hItem, hOwner, TRUE);
}

UNIT *__fastcall SUnitNpcFindStackFor(GAME *ptGame, UNIT *hPlayer, UNIT *hItem, int *pnRoom)
{
	void *hInventory;
	UNIT *hStack;
	int nQuantity;
	int nMax;

	*pnRoom = 1;
	hInventory = hPlayer->ptInventory;
	if (hInventory == NULL)
		return NULL;
	if (!ITEMSGetTypeStackable(hItem) || !ITEMSAutoStacks(hItem))
		return NULL;
	hStack = NULL;
	nMax = ITEMSGetTypeMaxStack(hItem);
	do
	{
		hStack = INVENTORYFindEquippedStack(hInventory, hItem, hStack);
		if (hStack == NULL)
			break;
		if (!ITEMSTestCanStack(hItem, hStack))
			continue;
		nQuantity = StatsUnitGetValue(hStack, STATS_QUANTITY, 0);
		nMax = ITEMSGetTypeMaxStack(hStack);
		if (nQuantity >= nMax)
			continue;
		*pnRoom = nMax - nQuantity;
		return hStack;
	} while (TRUE);
	do
	{
		hStack = INVENTORYFindGridStack(hInventory, hItem, hStack);
		if (hStack == NULL)
			break;
		if (!ITEMSTestCanStack(hItem, hStack))
			continue;
		nQuantity = StatsUnitGetValue(hStack, STATS_QUANTITY, 0);
		nMax = ITEMSGetTypeMaxStack(hStack);
		if (nQuantity >= nMax)
			continue;
		*pnRoom = nMax - nQuantity;
		return hStack;
	} while (TRUE);
	*pnRoom = nMax;
	return NULL;
}

int __fastcall SUnitNpcBuyItem(GAME *ptGame  , UNIT *hPlayer, UNIT *hNpc, DWORD dwItemId, DWORD dwUnused3, DWORD dwItemMode, DWORD dwUnused5, BOOL fFill)
{
	UNIT *hItem;
	UNIT *hNew;
	UNIT *hWeapon;
	UNIT *hStack;
	void *hInventory;
	void *hOwnInventory;
	int nPrice;
	int nGold;
	int nGoldBank;
	int nQuantity;
	int nFill;
	int nSaved;
	int nMax;
	DWORD dwClassId;
	DWORD dwWeaponType;
	int nResult;
	BYTE fEquip;
	int nMode;
	BOOL fPlaced;
	BOOL fBought;
	PLRINFO *ptInfo;

#line 1879
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem != NULL)
	{
		nMode = (WORD)dwItemMode;
		if (nMode == 0)
		{
			if (!ITEMSIsInInventory(hNpc, hItem, NULL))
			{
#line 1908
				NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
				return 1;
			}
		}
		else if (nMode == 2)
		{
			hOwnInventory = SUnitProxyGetPlayerInventory(ptGame, hPlayer, hNpc);
			if (hOwnInventory)
			{
				if (ITEMSIsInInventory(hNpc, hItem, hOwnInventory) != 1)
				{
#line 1922
					NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
					return 1;
				}
			}
			else
			{
#line 1928
				NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
				return 1;
			}
		}
		nPrice = ITEMSGetPrice(hPlayer, hItem, ptGame->bDifficultyLevel, PlayerReadQuestRecord(ptGame, hPlayer), UnitGetClass(hNpc), nMode);
		nGold = StatsUnitGetValue(hPlayer, STATS_GOLD, 0);
		nGoldBank = StatsUnitGetValue(hPlayer, STATS_GOLDBANK, 0);
		if (nPrice > nGold + nGoldBank)
		{
#line 1954
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
			return 0;
		}
		hInventory = hPlayer->ptInventory;
		if (INVENTORYGetCursorItem(hInventory))
		{
#line 1998
			NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, -1, 0);
			return 1;
		}
		if (!SUnitNpcIsPermItem(ptGame, hNpc, hItem))
			fFill = FALSE;
		if (ITEMSIsA(hItem, ITEMTYPE_SCROLL))
		{
			UNIT *hTome;
			int nRoom;
			int nCount;

			hTome = ITEMSModeFindTomeFor(ptGame, hPlayer, hItem, &nRoom);
			if (hTome)
			{
				nCount = 1;
				if (fFill)
				{
					nCount = (nGold + nGoldBank) / (DWORD)nPrice;
					if (nCount > nRoom)
						nCount = nRoom;
				}
				if (!SUnitNpcPayGoldI(ptGame, hPlayer, nCount * nPrice))
				{
#line 2031
					NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
					return 0;
				}
				ITEMSModeFillTome(ptGame, hPlayer, hTome, nCount);
				SUnitNpcReplaceStock(ptGame, hNpc, hItem, hPlayer, nMode);
#line 2040
				NPCSENDRESULT(hPlayer, NPCRESULT_BOUGHT, UnitGetId(hTome), 5);
				return 0;
			}
		}
		nQuantity = StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
		if (fFill && ITEMSAutoStacks(hItem))
		{
			int nRoom;

			nSaved = StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
			StatsUnitSetValue(hItem, STATS_QUANTITY, 1, 0);
			nPrice = ITEMSGetPrice(hPlayer, hItem, ptGame->bDifficultyLevel, PlayerReadQuestRecord(ptGame, hPlayer), UnitGetClass(hNpc), 0);
			StatsUnitSetValue(hItem, STATS_QUANTITY, nSaved, 0);
			nMax = (nGold + nGoldBank) / (DWORD)nPrice;
			hStack = SUnitNpcFindStackFor(ptGame, hPlayer, hItem, &nRoom);
			nFill = D2Min(nRoom, nMax);
			if (hStack)
			{
				nFill = D2Min(nRoom, nMax);
				if (nFill <= 0)
				{
#line 2071
					NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
					return 0;
				}
				if (!SUnitNpcPayGoldI(ptGame, hPlayer, nFill * nPrice))
				{
#line 2076
					NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
					return 0;
				}
				SUnitNpcReplaceStock(ptGame, hNpc, hItem, hPlayer, nMode);
				StatsUnitAddValue(hStack, STATS_QUANTITY, nFill, 0);
#line 2083
				SCmdSendItemStat(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hStack, 1, STATS_QUANTITY, StatsUnitGetValue(hStack, STATS_QUANTITY, 0), 0);
#line 2085
				NPCSENDRESULT(hPlayer, NPCRESULT_BOUGHT, UnitGetId(hStack), 5);
				return 0;
			}
			nQuantity = D2Max(nFill, 1);
			nPrice *= nQuantity;
		}
		fPlaced = FALSE;
		fBought = FALSE;
		if (!ITEMSTestAutobeltOrFits(hInventory, hItem))
			fFill = FALSE;
		while (!fBought || fFill)
		{
			nGold = StatsUnitGetValue(hPlayer, STATS_GOLD, 0);
			nGoldBank = StatsUnitGetValue(hPlayer, STATS_GOLDBANK, 0);
			hNew = SUnitNpcCopyItem(ptGame, hItem, hNpc);
			if (hNew == NULL)
			{
#line 2118
				NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
				return 1;
			}
			if (fFill && ITEMSGetTypeStackable(hNew) && nQuantity)
				StatsUnitSetValue(hNew, STATS_QUANTITY, nQuantity, 0);
			if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
			{
#line 2129
				NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
				return 0;
			}
			ptInfo = UnitGetPlrInfo(hPlayer);
			ptInfo->dwBoughtItemId = UnitGetId(hNew);
			UnitSetMode(hNew, 4);
			dwClassId = UnitGetClass(hNew);
			if (ITEMSTestAutobeltOrFits(hInventory, hNew))
			{
				fPlaced = ITEMSModePutInBelt(ptGame, hPlayer, UnitGetId(hNew), 0, TRUE, &nResult);
				if (!fPlaced)
					fFill = FALSE;
			}
			if (!fPlaced)
			{
				fEquip = TRUE;
				hWeapon = INVENTORYFindEquippedMatch(hInventory);
				dwWeaponType = UnitGetItemFlagsWord(hPlayer);
				if (dwClassId == gdwItemCqv && hWeapon && dwWeaponType != 7)
					fEquip = FALSE;
				if (dwClassId == gdwItemAqv && hWeapon && dwWeaponType != 1)
					fEquip = FALSE;
				if (hWeapon && ITEMSIsA(hNew, 45))
					fEquip = FALSE;
				if (hWeapon == NULL && (dwClassId == gdwItemCqv || dwClassId == gdwItemAqv))
					fEquip = FALSE;
				if (fEquip)
					fPlaced = ITEMSModeEquipFromGround(ptGame, hPlayer, hNew, FALSE);
				if (!fPlaced && !fBought)
				{
					ITEMSDataSetPage(hNew, 0);
#line 2185
					fPlaced = ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hPlayer, UnitGetId(hNew), 0, 0, TRUE, TRUE, NULL);
				}
			}
			if (!fPlaced)
			{
				if (nGold - StatsUnitGetValue(hPlayer, STATS_GOLD, 0))
					UnitStatAdd(hPlayer, STATS_GOLD, nGold - StatsUnitGetValue(hPlayer, STATS_GOLD, 0));
				if (nGoldBank - StatsUnitGetValue(hPlayer, STATS_GOLDBANK, 0))
					UnitStatAdd(hPlayer, STATS_GOLDBANK, nGoldBank - StatsUnitGetValue(hPlayer, STATS_GOLDBANK, 0));
				ITEMSFree(ptGame, hNew);
				if (!fBought)
				{
#line 2201
					NPCSENDRESULT(hPlayer, NPCRESULT_NOROOM, -1, 0);
				}
				return 0;
			}
			SUnitNpcReplaceStock(ptGame, hNpc, hItem, hPlayer, nMode);
			ITEMSDataSetFlags(hNew, 2, 1);
#line 2223
			NPCSENDRESULT(hPlayer, NPCRESULT_BOUGHT, UnitGetId(hNew), 4);
			fBought = TRUE;
		}
		return 0;
	}
#line 1885
	NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
	return 1;
}

int __fastcall SUnitNpcBuy(GAME *ptGame  , UNIT *hPlayer, DWORD dwNpcId, DWORD dwItemId, DWORD dwUnused3, DWORD dwItemMode, DWORD dwUnused5, BOOL fFill)
{
	UNIT *hInteract;
	UNIT *hNpc;

#line 2241
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc && hInteract == hNpc)
	{
		return SUnitNpcBuyItem(ptGame, hPlayer, hNpc, dwItemId, dwUnused3, dwItemMode, dwUnused5, fFill);
	}

	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
	return 1;
}

void __fastcall SUnitNpcReviveHireling(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hHireling;

	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc == NULL || hInteract != hNpc)
	{
#line 2266
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return;
	}
	switch (hNpc->dwClassId)
	{
	case MONSTER_KASHYA:
	case MONSTER_GREIZ:
	case MONSTER_ASHEARA:
	case MONSTER_TYRAEL_367:
	case MONSTER_QUAL_KEHK:
		break;
	default:
#line 2281
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return;
	}
	hHireling = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIREABLE, 1);
	if (hHireling == NULL)
	{
#line 2288
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return;
	}
	if (!SUnitNpcPayGoldI(ptGame, hPlayer, MonsterKillsLogCalcReviveCost(hHireling)))
	{
#line 2321
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
		return;
	}
	UnitClearFlag0(hHireling, UNITFLAG0_DEAD);
	UnitSetMode(hHireling, 1);
	StatsUnitSetValue(hHireling, STATS_HITPOINTS, StatsUnitCalcMaxHp(hHireling), 0);
	SUnitNpcWakeHireling(ptGame, hPlayer, hHireling);
#line 2330
	SCmdSendHirelingHeld(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), 65535, 0);
	NPCSENDRESULT(hPlayer, NPCRESULT_HIRED, UnitGetId(hHireling), 0);
}

void __fastcall SUnitNpcHire(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId, WORD wHire)
{
	UNIT *hInteract;
	UNIT *hNpc;

	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc && hInteract == hNpc)
	{
		SUnitNpcHireOffer(ptGame, hPlayer, hNpc, wHire);
		return;
	}
#line 2346
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
}

static __inline BOOL SUnitNpcItemNeedsRepairI(UNIT *hItem, int nMax, int nDurability)
{
	int nQuantity;
	int fFull;

	if (ITEMSGetTypeStackable(hItem) && ITEMSGetTypeThrowable(hItem) && !ITEMSTestEthereal(hItem))
	{
		nQuantity = StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
		if (nQuantity < (int)ITEMSGetTypeMaxStack(hItem))
			return TRUE;
	}
	if (ITEMSTestHasCharges(hItem, &fFull) && !fFull)
		return TRUE;
	if (nMax && nDurability < nMax)
		return TRUE;
	return FALSE;
}

int __fastcall SUnitNpcRepairItem(GAME *ptGame  , UNIT *hPlayer, DWORD dwNpcId, DWORD dwItemId, WORD wItemMode, DWORD dwFlags)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hItem;
	int nDurability;
	int nPrice;
	int nNpcClass;
	int nMax;
	int nGold;
	DWORD dwPerPoint;
	int nPoints;
	int nNew;

#line 2361
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc == NULL || hInteract != hNpc)
	{
#line 2370
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return 1;
	}
	if (UnitGetClass(hNpc) != MONSTER_HALBU && UnitGetClass(hNpc) != MONSTER_CHARSI && UnitGetClass(hNpc) != MONSTER_FARA && UnitGetClass(hNpc) != MONSTER_LARZUK && UnitGetClass(hNpc) != MONSTER_HRATLI)
	{
#line 2383
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return 1;
	}
	if (dwFlags & 0x80000000)
	{
		nPrice = ITEMSGetAllRepairCosts(ptGame, hPlayer, UnitGetClass(hNpc), ptGame->bDifficultyLevel, PlayerReadQuestRecord(ptGame, hPlayer), NULL);
		if (!nPrice)
		{
#line 2394
			NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, -1, 1);
			return 0;
		}
		if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
		{
#line 2401
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
			return 1;
		}
		ITEMSGetAllRepairCosts(ptGame, hPlayer, UnitGetClass(hNpc), ptGame->bDifficultyLevel, PlayerReadQuestRecord(ptGame, hPlayer), (void (__fastcall *)(void *,UNIT *,UNIT *))SUnitNpcRepairEach);
		NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, -1, 1);
		return 0;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL || !ITEMSIsInInventory(hPlayer, hItem, NULL))
	{
#line 2413
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return 3;
	}
	nMax = StatsUnitCalcMaxDurability(hItem);
	nDurability = StatsUnitGetValue(hItem, STATS_DURABILITY, 0);
	if (!ITEMSTestRepairable(hItem))
	{
#line 2434
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return 1;
	}
	if (!SUnitNpcItemNeedsRepairI(hItem, nMax, nDurability))
	{
#line 2462
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return 1;
	}
	nNpcClass = UnitGetClass(hNpc);
	nPrice = ITEMSGetPrice(hPlayer, hItem, ptGame->bDifficultyLevel, PlayerReadQuestRecord(ptGame, hPlayer), nNpcClass, 3);
	if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
	{
		nGold = StatsUnitGetValue(hPlayer, STATS_GOLD, 0);
		if (nMax > nDurability)
		{
			dwPerPoint = (nPrice << 10) / (DWORD)(nMax - nDurability);
			if (nGold > 0 && (int)dwPerPoint < nGold << 10 && (int)dwPerPoint > 0)
			{
				nPoints = (nGold << 10) / (int)dwPerPoint;
#line 2496
				if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
				{
					if (SUnitNpcPayGoldI(ptGame, hPlayer, nGold))
					{
						nNew = nMax < nPoints + nDurability ? nMax : nPoints + nDurability;
						StatsUnitSetValue(hItem, STATS_DURABILITY, nNew, 0);
#line 2503
						SCmdSendItemStat(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hItem, 1, STATS_DURABILITY, nNew, 0);
						NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, -1, 1);
						return 0;
					}
				}
			}
#line 2509
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
		}
		else
		{
#line 2513
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
		}
		return 0;
	}
	SUnitNpcRestoreItem(ptGame, hItem, hPlayer);
#line 2521
	NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, -1, 1);
	return 0;
}

void __fastcall SUnitNpcRepairAll(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hItem;
	void *hNode;
	void *hNext;
	DWORD dwLoc;
	int nCost;
	void *pRec;

	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc == NULL || hInteract != hNpc)
		goto refused;
	switch (hNpc->dwClassId)
	{
	case 244:
	case 245:
	case 246:
	case 265:
	case 520:
		break;
	default:
		return;
	}
	nCost = ITEMSCountUnidentified(hPlayer);
	if (!nCost)
	{
#line 2558
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
		return;
	}
	pRec = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRec, 4, 0) != 1)
	{
		pRec = PlayerReadQuestRecord(ptGame, hPlayer);
		if (StepTestGridBit(pRec, 4, 1) != 1)
		{
			nCost *= 100;
			if (!SUnitNpcPayGoldI(ptGame, hPlayer, nCost))
			{
#line 2573
				NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
				return;
			}
		}
	}
	for (hNode = INVENTORYGetCategoryListHead(hPlayer->ptInventory); hNode; hNode = hNext)
	{
		hNext = INVENTORYNodeGetNext(hNode);
		dwLoc = INVENTORYNodeGetCategory(hNode);
		hItem = INVENTORYNodeGetKeyA(hNode);
		if ((dwLoc == 1 && (!ITEMSDataGetPage(hItem) || ITEMSDataGetPage(hItem) == 3)) || dwLoc == 3)
		{
#line 2590
			if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
				ITEMSModeMarkHandItem(ptGame, hPlayer, hItem);
		}
	}
#line 2599
	NPCSENDRESULT(hPlayer, NPCRESULT_REPAIREDALL, -1, 0);
	return;

refused:
#line 2538
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
}

static __inline BOOL SUnitNpcTestHeldItem(DWORD dwItemId, UNIT *hPlayer)
{
	UNIT *hItem;

	if (hPlayer->ptInventory == NULL)
		return FALSE;
	hItem = INVENTORYGetCursorItem(hPlayer->ptInventory);
	return hItem && UnitGetId(hItem) == dwItemId;
}

int __fastcall SUnitNpcInteract(GAME *ptGame, UNIT *hPlayer, DWORD dwAction, DWORD dwNpcId, DWORD dwItemId)
{
	UNIT *hNpc;
	DWORD dwClassId;
	WORD wWaypoint;
	BOOL fFirst;
	void *pRecord;

	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc == NULL || hPlayer == NULL)
		return 0;
	dwClassId = UnitGetClass(hNpc);
	if (!MonStatsReadFlag(dwClassId, MONSTATS_FLAG_interact))
		return 0;
	if (UnitGetType(hNpc) != UNIT_MONSTER || hNpc->uTypeData.ptMonsterData == NULL || !hNpc->uTypeData.ptMonsterData->pptThreats)
		return 0;
	fFirst = FALSE;
	if (MonsterAICountThreats(hNpc->uTypeData.ptMonsterData->pptThreats) == 1)
		fFirst = TRUE;
	if (dwAction == 1)
	{
		switch (hNpc->dwClassId)
		{
		case 147:
		case 148:
		case 154:
		case 177:
		case 178:
		case 199:
		case 202:
		case 252:
		case 253:
		case 254:
		case 255:
		case 257:
		case 405:
		case 511:
		case 512:
		case 513:
			MonsterAIAckThreat(hNpc, hPlayer);
			SUnitNpcOpenTrade(ptGame, hPlayer, hNpc, fFirst, FALSE);
			break;
		}
		return 0;
	}
	if (dwAction == 2)
	{
		switch (hNpc->dwClassId)
		{
		case 147:
		case 199:
		case 254:
		case 405:
		case 512:
		case 514:
			MonsterAIAckThreat(hNpc, hPlayer);
			SUnitNpcOpenTrade(ptGame, hPlayer, hNpc, fFirst, TRUE);
			break;
		}
		return 0;
	}
	if (dwAction == 3)
	{

#line 2770
		SUnitNpcSendHires(ptGame, SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hNpc, (MonsterAICountThreats(MonsterReadThreats(hNpc)) <= 1));
		return 0;
	}
	if (dwClassId == 154)
	{
		int nLevel;
		SCMDITEMSTATE tPacket;
		CLIENT *ptClient;
		UNIT *hItem;
		UNIT *hReward;
		GAMEROOM *hRoom;
		BYTE fPersonalized;
		ITEMCREATE tCreate;
		char szName[100];

		tPacket.bCmd = SCMD_NPCREWARD;
		tPacket.dwUnitId = dwNpcId;
#line 2779
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		if (!SUnitNpcTestHeldItem(dwItemId, hPlayer))
			return 3;
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pRecord, 3, 1))
		{
			tPacket.bState = 7;
			SCmdSendUseItemState(ptClient, &tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return 0;
		}
		if (hItem == NULL)
			return 0;
		if (!ITEMSTestModifiable(hItem))
		{
			tPacket.bState = 7;
			SCmdSendUseItemState(ptClient, &tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return 0;
		}
		ITEMSFillCreate(ptGame, &tCreate, hItem);
		tCreate.dwRollFlags |= (ITEMSTestEthereal(hItem) ? 4 : 2) | 32;
		tCreate.wVersion = ptGame->wField50New;
		fPersonalized = FALSE;
		if (ITEMSMaskFlags(ITEMSDataGetFlags(hItem), 16777216))
		{
			fPersonalized = TRUE;
			strcpy(szName, ITEMSGetNameBuffer(hItem));
		}
		if (ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			tCreate.dwQuality = 6;
			nLevel = ITEMSGetUnitLevel(hPlayer, LEVEL_ID_NONE);
			if (nLevel > 5)
				nLevel += 4;
			tCreate.nLevel = nLevel;
			hReward = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
			if (hReward == NULL)
			{
				tPacket.bState = 7;
				SCmdSendUseItemState(ptClient, &tPacket);
				return 0;
			}
			SUnitNpcRestoreItem(ptGame, hReward, NULL);
			ITEMSModeIdentifyItem(ptGame, hReward, hPlayer);
			ITEMSDataSetPage(hReward, 0);
			if (fPersonalized)
			{
				ITEMSDataSetFlags(hReward, 16777216, 1);
				ITEMSSetNameBuffer(hReward, szName);
			}
#line 2859
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hPlayer, UnitGetId(hReward), 0, 0, TRUE, TRUE, NULL))
			{
				COLPOINT tCoord;
				COLPOINT tSpawn;

				UnitSetMode(hReward, 3);
				UnitGetPosition(hPlayer, &tCoord);
				hRoom = UnitGetPathRoom(hPlayer);
				hRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
				ITEMSPlaceInRoom(ptGame, NULL, hReward, hRoom, tSpawn.nX, tSpawn.nY);
			}
			A1Q3Deactivate(ptGame, hPlayer);
			tPacket.bState = 6;
			SCmdSendUseItemState(ptClient, &tPacket);
			return 0;
		}
		tPacket.bState = 7;
		SCmdSendUseItemState(ptClient, &tPacket);
		ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
		return 0;
	}
	if (dwClassId == 511)
	{
		SCMDITEMSTATE tPacket;
		CLIENT *ptClient;
		UNIT *hItem;
		UNIT *hReward;
		GAMEROOM *hRoom;
		int nSockets;
		int nQuality;

		tPacket.bCmd = SCMD_NPCREWARD;
		tPacket.dwUnitId = dwNpcId;
#line 2893
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		if (!SUnitNpcTestHeldItem(dwItemId, hPlayer))
			return 3;
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pRecord, 35, 1))
		{
			tPacket.bState = 7;
			SCmdSendUseItemState(ptClient, &tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return 0;
		}
		if (hItem == NULL)
			return 0;
		if (!ITEMSTestSocketable(hItem))
		{
			tPacket.bState = 7;
			SCmdSendUseItemState(ptClient, &tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return 0;
		}
		hReward = SUnitNpcCopyItem(ptGame, hItem, hPlayer);
		if (hReward == NULL)
		{
			tPacket.bState = 7;
			SCmdSendUseItemState(ptClient, &tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return 0;
		}
		if (ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			ITEMSDataSetFlags(hReward, ITEMFLAG_SOCKETED, 1);
			nSockets = ITEMSGetTypeGemSockets(hReward);
			nQuality = ITEMSDataGetModType(hReward);
			switch (nQuality)
			{
			case 4:
				if (nSockets >= 2)
					nSockets = 2;
				nSockets = SeedRoll(ITEMSGetItemSeed(hReward), nSockets) + 1;
				break;
			case 5:
			case 6:
			case 7:
			case 8:
			case 9:
				if (nSockets >= 1)
					nSockets = 1;
				break;
			}
			ITEMSAddGemSockets(hReward, nSockets);
			SUnitNpcRestoreItem(ptGame, hReward, NULL);
			ITEMSModeIdentifyItem(ptGame, hReward, hPlayer);
			ITEMSDataSetPage(hReward, 0);
#line 2977
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hPlayer, UnitGetId(hReward), 0, 0, TRUE, TRUE, NULL))
			{
				COLPOINT tCoord;
				COLPOINT tSpawn;

				UnitSetMode(hReward, 3);
				UnitGetPosition(hPlayer, &tCoord);
				hRoom = UnitGetPathRoom(hPlayer);
				hRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
				ITEMSPlaceInRoom(ptGame, NULL, hReward, hRoom, tSpawn.nX, tSpawn.nY);
			}
			A5Q1SetDone(ptGame, hPlayer);
			tPacket.bState = 6;
			SCmdSendUseItemState(ptClient, &tPacket);
			return 0;
		}
		tPacket.bState = 7;
		SCmdSendUseItemState(ptClient, &tPacket);
		ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
		return 0;
	}
	if (dwClassId == 512)
	{
		SCMDITEMSTATE tPacket;
		CLIENT *ptClient;
		UNIT *hItem;
		UNIT *hReward;
		GAMEROOM *hRoom;

		tPacket.bCmd = SCMD_NPCREWARD;
		tPacket.dwUnitId = dwNpcId;
#line 3010
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		if (!SUnitNpcTestHeldItem(dwItemId, hPlayer))
			return 3;
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pRecord, 38, 1))
		{
			tPacket.bState = 7;
			SCmdSendUseItemState(ptClient, &tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return 0;
		}
		if (hItem == NULL)
			return 0;
		if (!ITEMSTestNameable(hItem))
		{
			tPacket.bState = 7;
			SCmdSendUseItemState(ptClient, &tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
			return 0;
		}
		hReward = SUnitNpcCopyItem(ptGame, hItem, hPlayer);
		if (hReward == NULL)
		{
			tPacket.bState = 7;
			SCmdSendUseItemState(ptClient, &tPacket);
			ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
		}
		if (ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			SUnitNpcRestoreItem(ptGame, hReward, NULL);
			ITEMSModeIdentifyItem(ptGame, hReward, hPlayer);
			ITEMSDataSetPage(hReward, 0);
#line 3068
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hPlayer, UnitGetId(hReward), 0, 0, TRUE, TRUE, NULL))
			{
				COLPOINT tCoord;
				COLPOINT tSpawn;

				UnitSetMode(hReward, 3);
				UnitGetPosition(hPlayer, &tCoord);
				hRoom = UnitGetPathRoom(hPlayer);
				hRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
				ITEMSPlaceInRoom(ptGame, NULL, hReward, hRoom, tSpawn.nX, tSpawn.nY);
			}
			ITEMSDataSetFlags(hReward, 16777216, 1);
			ITEMSSetNameBuffer(hReward, (const char *)(UnitGetPlrInfo(hPlayer)));
			A5Q4RewardTaken(ptGame, hPlayer);
			tPacket.bState = 6;
			SCmdSendUseItemState(ptClient, &tPacket);
			return 0;
		}
		tPacket.bState = 7;
		SCmdSendUseItemState(ptClient, &tPacket);
		ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
		return 0;
	}
	if (dwClassId == 155)
	{
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pRecord, 6, 0))
			return 0;
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_2_TOWN, 0);
		QuestsChangedLevel(ptGame, hPlayer, hNpc, 40, 1);
		if (WaypointGetLevelIndex(LEVEL_ACT_2_TOWN, &wWaypoint))
		{
			WaypointSetField(PlayerReadWaypoints(ptGame, hPlayer), wWaypoint);
		}
	}
	if (dwClassId == 175)
	{
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_1_TOWN, 5);
		return 0;
	}
	if (dwClassId == 210)
	{
		if (dwAction)
			return 0;
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pRecord, 14, 0))
			return 0;
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_3_TOWN, 0);
		QuestsChangedLevel(ptGame, hPlayer, hNpc, 75, 40);
		if (WaypointGetLevelIndex(LEVEL_ACT_3_TOWN, &wWaypoint))
		{
			WaypointSetField(PlayerReadWaypoints(ptGame, hPlayer), wWaypoint);
		}
	}
	else if (dwClassId == 264)
	{
		if (dwAction)
			return 0;
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_2_TOWN, 5);
		return 0;
	}
	else if (dwClassId == MONSTER_TYRAEL_367)
	{
		if (dwAction)
			return 0;
		if (!ptGame->fExpansion)
			return 0;
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pRecord, 26, 0))
			return 0;
		PlrMsgWarpToLevel(ptGame, hPlayer, 109, 0);
		QuestsChangedLevel(ptGame, hPlayer, hNpc, 109, 103);
		if (WaypointGetLevelIndex(109, &wWaypoint))
		{
			WaypointSetField(PlayerReadWaypoints(ptGame, hPlayer), wWaypoint);
		}
	}
	else if (dwClassId == 520)
	{
		if (dwAction)
			return 0;
		PlrMsgWarpToLevel(ptGame, hPlayer, 103, 5);
	}
	return 0;
}

void __fastcall SUnitNpcMarkBought(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;
	PLRINFO *pInfo;

	pInfo = UnitGetPlrInfo(hPlayer);
	if (pInfo->dwBoughtItemId == dwItemId)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
#line 3210
		if (hItem && !ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
			ITEMSModeMarkHandItem(ptGame, hPlayer, hItem);
	}
}

static __inline DWORD __fastcall SUnitNpcUpgradeGamble(GAME *ptGame, DWORD dwRow, int nUber, int nUltra, int nItemLevel)
{
	ITEMSTXT *ptItemsTxt;
	ITEMSTXT *ptUpgrade;
	D2SEED *ptSeed;
	DWORD dwUberCode;
	DWORD dwUltraCode;
	int nUberRow;
	int nUltraRow;
	int nChance;

	if (!ptGame->fExpansion)
		return dwRow;
	ptItemsTxt = ItemTblsGetItemStats(dwRow);
	if (ptItemsTxt == NULL)
		return dwRow;
	ptSeed = SUnitProxyGetSeed(ptGame);
	dwUberCode = ptItemsTxt->ubercode;
	dwUltraCode = ptItemsTxt->ultracode;
	if (dwUberCode == ITEMCODE_NONE || !dwUberCode)
		return dwRow;
	ptUpgrade = ItemTblsFindItemByCode(dwUberCode, &nUberRow);
	if (ptUpgrade == NULL)
		return dwRow;
	nChance = (nItemLevel - ptUpgrade->level) * nUber + 1;
	if (nChance <= 0)
		return dwRow;
	if (GameRoll(ptSeed, 10000) < nChance)
		return nUberRow;
	if (ptItemsTxt->ultracode == ITEMCODE_NONE || !ptItemsTxt->ultracode)
		return dwRow;
	ptUpgrade = ItemTblsFindItemByCode(dwUltraCode, &nUltraRow);
	if (ptUpgrade == NULL)
		return dwRow;
	nChance = (nItemLevel - ptUpgrade->level) * nUltra + 1;
	if (nChance <= 0)
		return dwRow;
	if (SeedRoll(ptSeed, 10000) < nChance)
		return nUltraRow;
	return dwRow;
}

static __inline int SUnitNpcGambleQuality(D2SEED *ptSeed, DIFFICULTYLEVELSTXT *ptDifficulty, int nSpecial)
{
	int nQuality;
	int nRoll;

	nQuality = 4;
	if (nSpecial > 0)
	{
		nRoll = (SeedStep(ptSeed) % 100000);
		if (nRoll < nSpecial)
		{
			if (nRoll < ptDifficulty->GambleUnique)
				nQuality = 7;
			else if (nRoll < ptDifficulty->GambleSet + ptDifficulty->GambleUnique)
				nQuality = 5;
			else
				nQuality = 6;
		}
	}
	return nQuality;
}

void __fastcall SUnitNpcFillGamble(GAME *ptGame, UNIT *hNpc, UNIT *hPlayer, NPCPROXY *pInv )
{
	NPCGAMBLELIST *ptGamble;
	NPCPLAYERINV *ptOwn;
	D2SEED *ptSeed;
	ITEMSTXT *ptItemStats;
	UNIT *hItem;
	DWORD dwRow;
	int nItems;
	int nLevel;
	int nItemLevel;
	int nQuality;
	int nRoll;
	int nSpecial;
	DIFFICULTYLEVELSTXT *ptDifficulty;

	ptGamble = (NPCGAMBLELIST *)ItemTblsGetGambleItems();
	if (ptGamble == NULL)
		return;
	ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (ptDifficulty == NULL)
		return;
	nSpecial = ptDifficulty->GambleRare + ptDifficulty->GambleSet + ptDifficulty->GambleUnique;
	if (!sgdwItemRin)
		ItemTblsFindItemByCode(544106866, (int *)&sgdwItemRin);
	if (!sgdwItemAmu)
		ItemTblsFindItemByCode(544566625, (int *)&sgdwItemAmu);
#line 3327
	ptOwn = (NPCPLAYERINV *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(NPCPLAYERINV));
	if (ptOwn == NULL)
		return;
	ptOwn->ptInventory = INVENTORYCreate(ptGame->pMemPool, NULL);
	ptOwn->dwUnitId = UnitGetId(hPlayer);
	ptOwn->ptNext = pInv->ptPlayerInvs;
	pInv->ptPlayerInvs = ptOwn;
	nLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
	ptSeed = SUnitProxyGetSeed(ptGame);
	nItems = 0;
	while (nItems < NPC_GAMBLEITEMS)
	{
		nRoll = SeedRoll(ptSeed, 10) + nLevel - 5;
		nItemLevel = D2Min(D2Max(nRoll, 5), 99);
		dwRow = ptGamble->pdwRows[GameRoll(ptSeed, ptGamble->anLevelCount[nItemLevel])];
		if (!ptGame->fExpansion)
		{
			ptItemStats = ItemTblsGetItemStats(dwRow);
			if (ptItemStats == NULL)
				return;
			if (ptItemStats->version >= 100)
				continue;
		}
		if (nItems < 2)
		{
			if (nItems == 0)
				dwRow = sgdwItemRin;
			else
				dwRow = sgdwItemAmu;
		}
		dwRow = SUnitNpcUpgradeGamble(ptGame, dwRow, ptDifficulty->GambleUber, ptDifficulty->GambleUltra, nItemLevel);
		nQuality = SUnitNpcGambleQuality(ptSeed, ptDifficulty, nSpecial);
		nItems++;
		hItem = ITEMSCreate(hNpc, dwRow, ptGame, 4, nQuality, 0, 1, nItemLevel, FALSE, 0, 0);
		if (hItem == NULL)
			continue;
		ITEMSDataSetPage(hItem, 0);
		SUnitNpcRestoreItem(ptGame, hItem, NULL);
		ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 0);
#line 3407
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hNpc, UnitGetId(hItem), UnitReadX(hItem), UnitReadY(hItem), TRUE, FALSE, ptOwn->ptInventory))
		{
			ITEMSFree(ptGame, hItem);
			return;
		}
	}
}

void __fastcall SUnitNpcVisitStock(GAME *ptGame, UNIT *hPlayer, UNIT *hNPC, BOOL fOwn)
{
	NPCPROXY *pNpc;
	NPCSTATE *ptState;
	NPCPLAYERINV *ptOwn;
	DWORD dwClassId;
	BOOL fFound;
	DWORD dwPlayerId;
	int nIndex;

	if (hNPC == NULL)
		return;
	dwClassId = UnitGetClass(hNPC);
	pNpc = SUnitProxyFindNpcOf(ptGame, hNPC, &nIndex);
	if (pNpc)
	{
		if (fOwn)
		{
			if (pNpc->dwGambler)
			{
				SUnitProxyAddVisit(ptGame, pNpc, hPlayer)->bOwnStock = 1;
				dwPlayerId = UnitGetId(hPlayer);
				ptOwn = pNpc->ptPlayerInvs;
				fFound = FALSE;
				for (; ptOwn; ptOwn = ptOwn->ptNext)
				{
					if (ptOwn->dwUnitId == dwPlayerId)
						fFound = TRUE;
				}
				if (!fFound)
					SUnitNpcFillGamble(ptGame, hNPC, hPlayer, pNpc);
			}
		}
		else
		{
			ptState = &pNpc->ItemList;
			if (ptState && ptState->bVendor)
			{
				SUnitProxyAddVisit(ptGame, pNpc, hPlayer)->bOwnStock = 0;
				if (!ptState->bStockFilled)
				{
					SUnitNpcFillStock(ptGame, hPlayer, hNPC, ptState);
					ptState->bStockFilled = 1;
				}
				if (!ptState->bHiresDrawn)
				{
					if (dwClassId == MONSTER_KASHYA || dwClassId == MONSTER_QUAL_KEHK || dwClassId == MONSTER_GREIZ || dwClassId == MONSTER_ASHEARA)
						SUnitNpcInitHires(ptGame, dwClassId, pNpc);
					ptState->bHiresDrawn = 1;
				}
			}
		}
	}
}

BOOL __fastcall SUnitNpcCureStates(UNIT *hUnit)
{
	void *ptState;
	BOOL fCured;
	int i;

	fCured = FALSE;
	for (i = 0; i < sgptDataTables->nNumStates; i++)
	{
		if (StatsGetState(hUnit, i) && StatsTestStateSharedListBase(i))
		{
			ptState = StatsFindListByState(hUnit, i);
			if (ptState)
			{
				StatsUnitUnlinkList(hUnit, ptState);
				StatsListFree(ptState);
				fCured = TRUE;
			}
		}
	}
	return fCured;
}

void __fastcall SUnitNpcHealPet(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, void *pArg)
{
	void *ptState;
	int nLife;
	int nMax;

	nLife = StatsUnitGetValue(hPet, STATS_HITPOINTS, 0);
	nMax = StatsUnitCalcMaxHp(hPet);
	if (nLife < nMax)
	{
		StatsUnitSetValue(hPet, STATS_HITPOINTS, nMax, 0);
		*(BYTE *)pArg = 1;
	}
	if (SUnitNpcCureStates(hPet))
		*(BYTE *)pArg = 1;
	ptState = StatsFindListByState(hPet, STATE_POISON);
	if (ptState)
	{
		StatsUnitUnlinkList(hPet, ptState);
		StatsListFree(ptState);
		*(BYTE *)pArg = 1;
	}
	ptState = StatsFindListByState(hPet, STATE_FREEZE);
	if (ptState)
	{
		StatsUnitUnlinkList(hPet, ptState);
		StatsListFree(ptState);
		*(BYTE *)pArg = 1;
	}
}

void __fastcall SUnitNpcHeal(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc)
{
	void *ptState;
	DWORD dwMax;
	BOOL fChanged;

	if (SUnitGetInteractUnit(ptGame, hPlayer) != hNpc)
		return;
	fChanged = FALSE;
	dwMax = StatsUnitCalcMaxHp(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STATS_HITPOINTS, 0) < dwMax)
	{
		StatsUnitSetValue(hPlayer, STATS_HITPOINTS, dwMax, 0);
		PlrMsgStatChanged(hPlayer, STATS_HITPOINTS, dwMax, hPlayer);
		fChanged = TRUE;
	}
	dwMax = StatsUnitCalcMaxMana(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STATS_MANA, 0) < dwMax)
	{
		StatsUnitSetValue(hPlayer, STATS_MANA, dwMax, 0);
		PlrMsgStatChanged(hPlayer, STATS_MANA, dwMax, hPlayer);
		fChanged = TRUE;
	}
	dwMax = StatsUnitCalcMaxStamina(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STATS_STAMINA, 0) < dwMax)
	{
		StatsUnitSetValue(hPlayer, STATS_STAMINA, dwMax, 0);
		PlrMsgStatChanged(hPlayer, STATS_STAMINA, dwMax, hPlayer);
		fChanged = TRUE;
	}
	ptState = StatsFindListByState(hPlayer, STATE_POISON);
	if (ptState)
	{
		StatsUnitUnlinkList(hPlayer, ptState);
		StatsListFree(ptState);
		fChanged = TRUE;
	}
	ptState = StatsFindListByState(hPlayer, STATE_FREEZE);
	if (ptState)
	{
		StatsUnitUnlinkList(hPlayer, ptState);
		StatsListFree(ptState);
		fChanged = TRUE;
	}
	if (SUnitNpcCureStates(hPlayer))
		fChanged = TRUE;
	PlayerPetsForEach(ptGame, hPlayer, SUnitNpcHealPet, &fChanged);
	if (fChanged == TRUE)
		SUnitSetEvent(hNpc, 10, NULL);
}

void __fastcall SUnitNpcTellThreat(GAME *ptGame, UNIT *hUnit, UNIT *hNpc)
{
	gdwNpcHealerId = UnitGetId(hNpc);
	if (hNpc == NULL)
		return;
	if (UnitGetClass(hNpc) == MONSTER_AKARA || UnitGetClass(hNpc) == MONSTER_MALAH || UnitGetClass(hNpc) == MONSTER_ATMA || UnitGetClass(hNpc) == MONSTER_FARA || UnitGetClass(hNpc) == MONSTER_JAMELLA || UnitGetClass(hNpc) == MONSTER_ORMUS)
		SUnitNpcHeal(ptGame, hUnit, hNpc);
}

void __fastcall SUnitNpcBuyHeal(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId)
{
	UNIT *hNpc;
	UNIT *hInteract;
	BOOL fHurt;
	DWORD dwMax;
	int nPrice;

	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	if (hNpc == NULL || hInteract != hNpc)
		return;
	fHurt = FALSE;
	dwMax = StatsUnitCalcMaxHp(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STATS_HITPOINTS, 0) != dwMax)
		fHurt = TRUE;
	nPrice = UnitGetCombinedStatDelta(hPlayer);
	if (!nPrice)
		nPrice = 1;
	dwMax = StatsUnitCalcMaxMana(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STATS_MANA, 0) != dwMax)
		fHurt = TRUE;
	dwMax = StatsUnitCalcMaxStamina(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STATS_STAMINA, 0) == dwMax && !fHurt)
	{
#line 3699
		NPCSENDRESULT(hPlayer, NPCRESULT_NOHEAL, -1, 0);
		return;
	}
	if (StatsUnitGetValue(hPlayer, STATS_GOLDBANK, 0) + StatsUnitGetValue(hPlayer, STATS_GOLD, 0) >= (DWORD)nPrice)
	{
		if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
		{
#line 3712
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, -1, 0);
			return;
		}
		SUnitNpcHeal(ptGame, hPlayer, hNpc);
#line 3725
		NPCSENDRESULT(hPlayer, NPCRESULT_HEALED, -1, 0);
	}
	else
#line 3719
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, -1, 0);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
BOOL __fastcall SUnitNpcRunOrder(GAME *ptGame, UNIT *hNpc, int nPlayerLevel, DWORD dwQuality)
{
	D2SEED *ptSeed;
	DWORD dwCode;
	int nLevel;
	int i;

	ptSeed = SUnitProxyGetSeed(ptGame);
	nLevel = SUnitNpcStockLevelI(ptGame, hNpc, nPlayerLevel);
	for (i = 0; i < 5; i++)
	{
		if (!SUnitNpcRollStockCode(ptGame, hNpc, ptSeed, nLevel, &dwCode, &dwQuality))
			break;
	}
	return FALSE;
}

/* STAND-IN: dead function: 1.14d still has it here without a caller; it names D2Common 10279 and 10251, which no live function does (D2Client's npcmenu.cpp has the same two calls; both are needed for the Rich count of imports); dropped by the link */
void __fastcall SUnitNpcRefillHealer(GAME *ptGame, UNIT *hPlayer)
{
	UNIT *hNpc;
	NPCPROXY *pInv;
	NPCSTATE *ptState;
	void *ptInventory;
	int nIndex;

	if (!gdwNpcHealerId)
		return;
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, gdwNpcHealerId);
	if (hNpc == NULL)
		return;
	if (MonsterAIHasThreats(MonsterReadThreats(hNpc)) == TRUE)
		return;
	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	ptInventory = hNpc->ptInventory;
	if (ptInventory)
	{
		INVENTORYClearCategoryList(ptInventory);
		INVENTORYClearGrid(ptInventory);
	}
	if (pInv == NULL)
		return;
	ptState = &pInv->ItemList;
	if (ptState == NULL || !ptState->bVendor)
		return;
	ptState->bStockFilled = 0;
	SUnitNpcFillStock(ptGame, hPlayer, hNpc, ptState);
	ptState->bStockFilled = 1;
}

void __fastcall SUnitNpcLeave(GAME *ptGame, UNIT *hUnit, UNIT *hNpc)
{
	SUnitResetInteract(hUnit);
	MonsterAIRemoveThreat(ptGame, hUnit, MonsterReadThreats(hNpc));
}

static __inline void SUnitNpcSendHireGivenI(UNIT *hUnit, MONPETDESC *ptHire)
{
	SCMDQUESTINFO tPacket;

	tPacket.bCmd = SCMD_HIREGIVEN;
	tPacket.wQuest = 2;
	tPacket.wOrder[0] = ptHire->wHireId;
	ptHire->dwHired = 1;
#line 3890
	SCmdSendQuestCommand(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tPacket);
}

void __fastcall SUnitNpcGiveHire(GAME *ptGame, UNIT *hUnit, DWORD dwNpcClass)
{
	HIRELINGTXT *ptHireStats;
	NPCPROXY *pInv;
	MONPETDESC *ptHires;
	UNIT *hHire;
	int nFirst;
	int nLast;
	int nCount;
	int nHireClass;
	int nId;
	int nIndex;
	int i;

	pInv = SUnitProxyFindNpc(ptGame, dwNpcClass, &nIndex);
	if (pInv == NULL)
		return;
	ptHires = pInv->ptHires;
	if (ptHires == NULL)
		return;
	if (ptGame->fExpansion && PlayerPetsFind(ptGame, hUnit, PETTYPE_HIREABLE, 1))
	{
		SUnitNpcRenewHires(ptGame, dwNpcClass, pInv);
		return;
	}
	if (!ptGame->fExpansion && PlayerPetsFind(ptGame, hUnit, PETTYPE_HIREABLE, 0))
		return;
	ptHireStats = MonsterTblsFindHirelingBySeller(ptGame->fExpansion, dwNpcClass, ptGame->bDifficultyLevel, NULL);
#line 3853
	D2ASSERT(ptHireStats);
	nFirst = ptHireStats->wNameFirst;
	nLast = ptHireStats->wNameLast;
	nHireClass = ptHireStats->Class;
	nCount = nLast - nFirst + 1;
	nId = nFirst;
	while (nId <= nLast)
	{
		i = nId - nFirst;
		if (i >= nCount)
			break;
		if (ptHires[i].dwHired == 1)
		{
			nId++;
			continue;
		}
		if (ptHires[i].dwOffered == 1)
		{
			SUnitNpcSendHireGivenI(hUnit, &ptHires[i]);
			hHire = MonsterSpawnNear(ptGame, hUnit, nHireClass, 1, 4, 0);
			if (hHire == NULL)
			{
				hHire = MonsterSpawnNear(ptGame, hUnit, nHireClass, 1, 6, 0);
				if (hHire == NULL)
				{
					hHire = MonsterSpawnNear(ptGame, hUnit, nHireClass, 1, 12, 0);
					if (hHire == NULL)
						return;
				}
			}
			MonsterAIPetInit(ptGame, hUnit, hHire, 65535, &ptHires[i], FALSE);
			break;
		}
		nId++;
	}
	SUnitNpcRenewHires(ptGame, dwNpcClass, pInv);
}

BOOL __fastcall SUnitNpcCanTakeItem(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, UNIT *hItem, BOOL fOwn )
{
	NPCPROXY *pInv;
	NPCVISIT *ptVisit;
	NPCPLAYERINV *ptOwn;
	void *hNode;
	DWORD dwUnitId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv)
	{
		ptVisit = SUnitProxyAddVisit(ptGame, pInv, hPlayer);
		dwUnitId = UnitGetId(hPlayer);
		if (ptVisit && ptVisit->bOwnStock)
		{
			if (fOwn)
				return TRUE;
			for (ptOwn = SUnitProxyFindNpcOf(ptGame, hNpc, &fOwn)->ptPlayerInvs; ptOwn; ptOwn = ptOwn->ptNext)
			{
				if (ptOwn->dwUnitId == dwUnitId)
				{
					for (hNode = INVENTORYGetCategoryListHead(ptOwn->ptInventory); hNode; hNode = INVENTORYNodeGetNext(hNode))
					{
						if (INVENTORYNodeGetKeyA(hNode) == hItem)
							return TRUE;
					}
					return FALSE;
				}
			}
		}
#line 3960
		else if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
			return TRUE;
		return FALSE;
	}
	return TRUE;
}

#line 3616