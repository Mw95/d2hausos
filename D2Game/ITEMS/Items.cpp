#define D2_THIS_FILE "C:\\D2\\Source\\D2Game\\ITEMS\\Items.cpp"
#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../GAME/Event.h"
#include "../INVENTORY/InvMode.h"
#include "ItemMode.h"
#include "Items.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "UnitStat.h"

#define MAX_CHOOSE_LIST		512
#define BASE_GOLD_RAND		65
#define NUM_ITEMSETS		18
#define LEVEL_ID_NONE		0
#define UNIT_MONSTER		1
#define UNIT_MISSILE		3
#define UNIT_ITEM			4

#define ITEMTYPE_ANY		57
#define ITEMCODE_GOLD		543452263
#define ITEMCODE_EAR		544366949

#define ITEMQUAL_LOW		1
#define ITEMQUAL_NORMAL		2
#define ITEMQUAL_HIQUALITY	3
#define ITEMQUAL_MAGIC		4
#define ITEMQUAL_SET		5
#define ITEMQUAL_RARE		6
#define ITEMQUAL_UNIQUE		7

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};
typedef struct ITEMCHOOSENODE ITEMCHOOSENODE;

static int sgnItemsForcedPrefix = -1;
static int sgnItemsForcedSuffix = -1;
static BYTE sgbGoldIndexGuardB = 0;
static int sgnGoldIndexB = 0;
static BYTE sgbGoldIndexGuardA = 0;
static int sgnGoldIndexA = 0;
static int sgnItemsGoldIndex = 0;

static DWORD sgadwItemsQualities[] = { ITEMQUAL_UNIQUE, ITEMQUAL_RARE, ITEMQUAL_SET, ITEMQUAL_MAGIC,
	ITEMQUAL_HIQUALITY, ITEMQUAL_NORMAL };
static DWORD sgnItemsQualities = arrsize(sgadwItemsQualities);
static DWORD sgadwItemsNpcs[] = { 148, 154, 150, 147, 155, 266, 175, 176, 177, 178, 202, 200, 210, 201, 198, 199, 377, 378, 251, 252, 253, 254, 255, 264, 406, 367, 408, 257, 405, 297, 331 };
static DWORD sgnItemsNpcs = arrsize(sgadwItemsNpcs);
static DWORD sgadwItemsHealingPotions[] = { 540110952, 540176488, 540242024, 540307560 };
static DWORD sgnItemsHealingPotions = arrsize(sgadwItemsHealingPotions);
static DWORD sgadwItemsManaPotions[] = { 540110957, 540176493, 540242029, 540307565 };
static DWORD sgnItemsManaPotions = arrsize(sgadwItemsManaPotions);
static const int sganItemsMagicQualities[4] = { ITEMQUAL_UNIQUE, ITEMQUAL_RARE, ITEMQUAL_SET,
	ITEMQUAL_MAGIC }; extern const int PLACEHOLDER_UnreferencedData_6fd57d3c = 4;

static inline DWORD ITEMSRandom(D2SEED *ptSeed, DWORD dwMax)
{
	if (dwMax)
		return D2CommonSeedRand(ptSeed, dwMax);
	else
		return 0;
}

static inline void ITEMSChooseListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
#line 89
	D2ASSERT(*pnCount < MAX_CHOOSE_LIST);
	ITEMCHOOSENODE *ptNode = &ptChooseList[*pnCount];
	int nNext = *pnCount + 1;
	ptNode->ptStat = ptStat;
	ptNode->nIndex = nIndex;
	*pnCount = nNext;
}

static inline ITEMCHOOSENODE *ITEMSChooseListAt(ITEMCHOOSENODE *ptChooseList, int nCount, int nFindIndex)
{
#line 105
	D2ASSERT(nFindIndex < nCount);
	return &ptChooseList[nFindIndex];
}

static inline ITEMCHOOSENODE *ITEMSChooseListPick(D2SEED *ptSeed, ITEMCHOOSENODE *ptChooseList, int nCount)
{
	return ITEMSChooseListAt(ptChooseList, nCount, ITEMSRandom(ptSeed, nCount));
}

void __fastcall ITEMSInitUnit(UNIT *hItem, GAME *ptGame, DWORD dwUnitId, DWORD dwUnused)
{
	ITEMSTXT *ptItemStats;
	void *hInventory;

	hItem->dwId = dwUnitId;
	hItem->dwFlags0 = (hItem->dwFlags0 & ~8) | 2;
	D2CommonITEMSDataSetFlags(hItem, 16, 1);
	D2CommonStatsUnitAllocStats(hItem, 0);
	D2CommonStatsUnitLinkList(hItem, D2CommonStatsAllocList(ptGame->pMemPool, 64, 0, 4, hItem->dwId));
	if (D2CommonITEMSGetTypeHasInv(hItem))
	{
		hInventory = (void *)D2CommonINVENTORYCreate(ptGame->pMemPool, hItem->dwId, hItem->eType, hItem->dwClassId, 1);
#line 128
		D2ASSERT(hInventory);
		hItem->ptInventory = hInventory;
	}
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats->quest)
		QuestsAttachUnit(ptGame, hItem, ptItemStats->quest - 1);
	EventUnitInit(ptGame, hItem);
}

GAMEROOM *__fastcall ITEMSFindDropSpot(GAMEROOM *hRoom, COLPOINT *ptCoord, COLPOINT *ptSpawn, int nSize)
{
	int nX, nY;

	nX = ptCoord->nX + 2;
	nY = ptCoord->nY + 3;
	if (D2CommonDungeonFindRoomGame(hRoom, nX, nY))
	{
		ptSpawn->nX = nX;
		ptSpawn->nY = nY;
	}
	else
	{
		ptSpawn->nX = ptCoord->nX;
		ptSpawn->nY = ptCoord->nY;
	}
	return (GAMEROOM *)D2CommonCollisnFindSpawnPointField(hRoom, ptSpawn, ptCoord, nSize, 7681, 2049, 1);
}

static inline BOOL ITEMSCanSpawn(D2SEED *ptSeed, ITEMSTXT *ptStat, int nLevelId, int nType, BOOL fNoRarity)
{
	BYTE bAct;
	int nChance;

	if (nLevelId <= 0)
		nLevelId = 1;
	if (ptStat->spawnable != 1 || ptStat->completed != 1 || ptStat->quest || ptStat->level > nLevelId)
		return FALSE;
	if (!fNoRarity)
	{
		bAct = D2CommonGetActNum(nLevelId);
		nChance = ptStat->rarity - bAct;
		if (nChance > 0 && D2CommonSeedRand(ptSeed, nChance))
			return FALSE;
	}
	if (nType != ITEMTYPE_ANY && ptStat->type != nType)
		return FALSE;
	return TRUE;
}

int __fastcall ITEMSChooseArmor(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseList;
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	ITEMSTXT *ptStat;
	int nBase, nNum, nCount, i;

	ptDesc = (ITEMSTATSDATATBLDESC *)D2CommonItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptArmorStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = ptDesc->ptMiscStart - ptItemStats;
	nCount = 0;
#line 213
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
		D2_OPAQUE(ptStat);
#line 216
		D2ASSERT(ptStat);
		if (ITEMSCanSpawn(ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
	D2_OPAQUE(ptChooseList);
#line 224
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
	D2_OPAQUE(ptChooseNode);
#line 227
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

int __fastcall ITEMSChooseWeapon(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseList;
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	ITEMSTXT *ptStat;
	int nBase, nNum, nCount, i;

	ptDesc = (ITEMSTATSDATATBLDESC *)D2CommonItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptWeaponsStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = ptDesc->ptArmorStart - ptItemStats;
	nCount = 0;
#line 247
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
		D2_OPAQUE(ptStat);
#line 250
		D2ASSERT(ptStat);
		if (ITEMSCanSpawn(ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
	D2_OPAQUE(ptChooseList);
#line 258
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
	D2_OPAQUE(ptChooseNode);
#line 261
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

int __fastcall ITEMSChooseOtherItem(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseList;
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	ITEMSTXT *ptStat;
	int nBase, nNum, nCount, i;
	int &snGoldIndex = sgnGoldIndexA;

	if (!(sgbGoldIndexGuardA & 1))
	{
		sgbGoldIndexGuardA |= 1;
		snGoldIndex = D2CommonItemTblsFindItemIndexByCode(ITEMCODE_GOLD);
	}
#line 278
	D2ASSERT(snGoldIndex != -1);
	ptDesc = (ITEMSTATSDATATBLDESC *)D2CommonItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptMiscStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = &ptDesc->ptItemStats[ptDesc->nSize] - ptItemStats;
	nCount = 0;
#line 286
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
		D2_OPAQUE(ptStat);
#line 289
		D2ASSERT(ptStat);
		if ((fType28 || ptStat->type != 40) && ITEMSCanSpawn(ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
	D2_OPAQUE(ptChooseList);
#line 299
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
	D2_OPAQUE(ptChooseNode);
#line 302
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

extern void * __fastcall ITEMSGetUniqueList(GAME *ptGame, int nClass);
__inline void * __fastcall ITEMSGetUniqueList(GAME *ptGame, int nClass)
{
	D2ASSERT(ptGame);
	D2ASSERT(nClass < MAX_UNIQUE_ITEMS);
	return ptGame->aptUniqueItems[nClass];
}

BOOL __fastcall ITEMSRemoveUnique(GAME *ptGame, UNIT *hItem)
{
	ITEMUNIQUENODE *ptNode, *ptPrev, *ptHead, *ptNext;
	int nClass;

#line 507
	D2ASSERT(ptGame);
#line 508
	D2ASSERT(hItem);
	if (D2CommonITEMSDataGetModType(hItem) != ITEMQUAL_UNIQUE)
		return FALSE;
	nClass = D2CommonITEMSDataGetUniqueOrSetRow(hItem);
	ptHead = ptGame->aptUniqueItems[nClass];
	if (!ptHead)
		return FALSE;
	ptPrev = NULL;
	for (ptNode = ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hItem == hItem)
		{
			ptNext = ptNode->ptNext;
#line 524
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			if (!ptPrev)
				ptHead = ptNext;
			else
				ptPrev->ptNext = ptNext;
			ptGame->aptUniqueItems[nClass] = ptHead;
			return TRUE;
		}
		ptPrev = ptNode;
	}
#line 551
	D2ASSERT(0);
	return FALSE;
}

void __fastcall ITEMSRollMagicQuality(UNIT *hUnit, int nLevel, int nDivisor, DWORD dwClassId, DWORD *pdwQuality)
{
	GAME *ptGame;
	ITEMRATIOTXT *ptRatio;
	const int *pnQuality;
	int nChance, nQuality;

	if (nDivisor <= 0)
		return;
	ptGame = SUnitGetGame(hUnit);
#line 891
	D2ASSERT(ptGame);
	ptRatio = (ITEMRATIOTXT *)((DWORD (__stdcall *)(DWORD, BYTE))D2CommonItemTblsGetItemRatioRaw)(dwClassId, ptGame->bDifficultyLevel);
#line 893
	D2ASSERT(ptRatio);
	nChance = 0;
	nQuality = 0;
	for (pnQuality = sganItemsMagicQualities; pnQuality < &sganItemsMagicQualities[4]; pnQuality++)
	{
		switch (*pnQuality)
		{
		case ITEMQUAL_UNIQUE:
			nChance = ptRatio->Unique - nLevel;
			nQuality = ITEMQUAL_UNIQUE;
			break;
		case ITEMQUAL_RARE:
			nChance = ptRatio->Rare - nLevel;
			nQuality = ITEMQUAL_RARE;
			break;
		case ITEMQUAL_SET:
			nChance = ptRatio->Set - nLevel;
			nQuality = ITEMQUAL_SET;
			break;
		case ITEMQUAL_MAGIC:
			nChance = ptRatio->Magic - nLevel / ptRatio->MagicDivisor;
			nQuality = ITEMQUAL_MAGIC;
			break;
		}
		nChance = nChance * 100 / nDivisor;
		if (nChance <= 0)
			nChance = 1;
		if (!(nChance ? D2CommonSeedRand(&hUnit->tSeed, nChance) : 0))
		{
			*pdwQuality = nQuality;
			return;
		}
	}
}

static inline BOOL ITEMSMakeUnique(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	UNIQUEITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	UNIQUEITEMSTXT *ptUniqueMods;
	int nDurability, nMaxDurability;
	WORD wVersion;
	int i;

	ptDataTblDesc = (UNIQUEITEMMODSDATATBLDESC *)D2CommonItemTblsGetUniqueItemDesc();
#line 600
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 603
	D2ASSERT(ptItemStats);
	if (D2CommonITEMSTestTypeHasDurability(hItem))
	{
		nDurability = D2CommonStatsUnitGetValue(hItem, 72);
		nMaxDurability = D2CommonStatsUnitGetBaseValue(hItem, 73);
		nDurability = min(nDurability * 5, 255);
		D2CommonStatsUnitSetValue(hItem, 72, nDurability);
		nMaxDurability = min(nMaxDurability * 5, 255);
		D2CommonStatsUnitSetValue(hItem, 73, nMaxDurability);
	}
	wVersion = D2CommonITEMSDataGetVersion(hItem);
	if (ptCreate->dwRecreate)
	{
		ptUniqueMods = (UNIQUEITEMSTXT *)D2CommonItemTblsGetUniqueItem(ptCreate->dwFileIndex);
#line 622
		D2ASSERTMSG(ptItemStats->code == ptUniqueMods->code, "Unique Item being created did not have nModClass set!");
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, ptCreate->dwFileIndex);
#line 624
		D2ASSERTMSG(wVersion >= ptUniqueMods->wVersion, "Unique Item being created had the wrong item version set!");
		if (ITEMSAddUniqueToGame(ptGame, hItem, ptCreate->dwRecreate))
		{
			D2CommonITEMSDataSetFlags(hItem, 16, 0);
			D2CommonITEMSModsApply(3, hItem, ptUniqueMods, 0, 0);
			return TRUE;
		}
#line 633
		D2FATAL("Could not insert a recreated unique item into game unique item list!");
	}
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		ptUniqueMods = (UNIQUEITEMSTXT *)D2CommonItemTblsGetUniqueItem(i);
#line 641
		D2ASSERT(ptUniqueMods);
		if (ptUniqueMods->wVersion <= wVersion && ptItemStats->code == ptUniqueMods->code && (!ITEMSIsUniqueInGame(ptGame, i) || ptItemStats->quest))
		{
			D2CommonITEMSDataSetUniqueOrSetRow(hItem, i);
			if (ITEMSAddUniqueToGame(ptGame, hItem, ptCreate->dwRecreate))
			{
				D2CommonITEMSDataSetFlags(hItem, 16, 0);
				D2CommonITEMSModsApply(3, hItem, ptUniqueMods, 0, 0);
				return TRUE;
			}
			D2CommonITEMSDataSetUniqueOrSetRow(hItem, -1);
		}
	}
	return FALSE;
}

static BOOL __fastcall ITEMSTryRare(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed);

BOOL __fastcall ITEMSApplyQuality(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate)
{
	DWORD dwSeed;
	DWORD i;
	DWORD dwQuality;

	D2CommonITEMSDataSetMagicPrefix(*phItem, -1);
	D2CommonITEMSDataSetMagicSuffix(*phItem, -1);
	for (i = 0; i < 3; i++)
	{
		D2CommonITEMSDataSetMagicPrefixAt(*phItem, -1, i);
		D2CommonITEMSDataSetMagicSuffixAt(*phItem, -1, i);
	}
	D2CommonITEMSDataSetRarePrefix(*phItem, -1);
	D2CommonITEMSDataSetRareSuffix(*phItem, -1);
	dwQuality = ITEMSRollQuality(*phItem, ptCreate);
	if (ptCreate->dwQuality)
	{
		dwQuality = ptCreate->dwQuality;
	}
	if (!D2CommonITEMSTestKeepsRolledQuality(*phItem))
	{
		D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
	}
	else
	{
		D2CommonITEMSDataSetModType(*phItem, dwQuality);
	}
	if (D2CommonITEMSIsMagicOnly(*phItem) && !D2CommonITEMSTestModTypeMagicOrAbove(*phItem))
		D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
	if (D2CommonITEMSIsNormalOnly(*phItem))
		D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
	switch (D2CommonITEMSDataGetModType(*phItem))
	{
	case ITEMQUAL_LOW:
		dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
		if (D2CommonITEMSMakeLowQuality(*phItem))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_NORMAL:
		ITEMSMakeNormal(ptGame, *phItem, ptCreate);
		break;
	case ITEMQUAL_HIQUALITY:
		D2CommonITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
		if (D2CommonITEMSMakeHiQuality(*phItem, ptCreate->nLevel))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_RARE:
		D2CommonITEMSDataSetRarePrefix(*phItem, -1);
		D2CommonITEMSDataSetRareSuffix(*phItem, -1);
		dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
		if (D2CommonITEMSMakeRare(*phItem, ptCreate->nLevel))
		{
			break;
		}
		if (ITEMSTryMagic(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		if (ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_MAGIC:
		dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
		if (ITEMSMakeMagic(phItem, ptCreate))
		{
			break;
		}
		if (ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_UNIQUE:
		D2CommonITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
		if (ITEMSMakeUnique(ptGame, *phItem, ptCreate))
		{
			break;
		}
		if (ITEMSTryRare(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		if (ITEMSTryMagic(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		if (ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		return TRUE;
	case ITEMQUAL_SET:
		D2CommonITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
		if (D2CommonITEMSMakeSet(*phItem))
		{
			break;
		}
		if (ITEMSTryMagic(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		if (ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		return TRUE;
	default:
#line 1219
		D2ASSERT(0);
		return FALSE;
	}
	return TRUE;
}

BOOL __fastcall ITEMSIsUniqueInGame(GAME *ptGame, int nClass)
{
#line 423
	D2ASSERT(ptGame);
#line 424
	D2ASSERT(nClass < MAX_UNIQUE_ITEMS);
	return ptGame->aptUniqueItems[nClass] != NULL;
}

BOOL __fastcall ITEMSAddUniqueToGame(GAME *ptGame, UNIT *hItem, BOOL fRecreate)
{
	ITEMSTXT *ptItemStats;
	ITEMUNIQUENODE *ptNewNode;
	ITEMUNIQUENODE *ptHead;
	int nModClass;

#line 455
	D2ASSERT(ptGame);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (D2CommonITEMSDataGetModType(hItem) == ITEMQUAL_UNIQUE && ITEMSIsUniqueInGame(ptGame, D2CommonITEMSDataGetUniqueOrSetRow(hItem)) && !fRecreate && !ptItemStats->quest)
		return FALSE;
	nModClass = D2CommonITEMSDataGetUniqueOrSetRow(hItem);
#line 463
	D2ASSERT(nModClass < MAX_UNIQUE_ITEMS);
	ptHead = ptGame->aptUniqueItems[nModClass];
#line 465
	ptNewNode = (ITEMUNIQUENODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(ITEMUNIQUENODE));
#line 466
	D2ASSERT(ptNewNode);
	memset(ptNewNode, 0, sizeof(ITEMUNIQUENODE));
	ptNewNode->hItem = hItem;
	ptNewNode->ptNext = ptHead;
	ptGame->aptUniqueItems[nModClass] = ptNewNode;
	return TRUE;
}

BOOL __fastcall ITEMSMakeMagic(UNIT **phItem, ITEMCREATE *ptCreate)
{
	BOOL fNeedSuffix;

	fNeedSuffix = FALSE;
	if (sgnItemsForcedPrefix != -1)
	{
		D2CommonITEMSDataSetMagicPrefix(*phItem, sgnItemsForcedPrefix);
		D2CommonITEMSDataSetMagicPrefixAt(*phItem, D2CommonITEMSChooseMagicAffix(*phItem, TRUE, TRUE, TRUE), 0);
	}
	else if (sgnItemsForcedSuffix == -1)
	{
		D2CommonITEMSDataSetMagicPrefixAt(*phItem, D2CommonITEMSChooseMagicAffix(*phItem, FALSE, TRUE, TRUE), 0);
		if (D2CommonITEMSDataGetMagicPrefixAt(*phItem, 0) == (DWORD)-1)
			fNeedSuffix = TRUE;
	}
	if (sgnItemsForcedSuffix != -1)
	{
		D2CommonITEMSDataSetMagicSuffix(*phItem, sgnItemsForcedSuffix);
		D2CommonITEMSDataSetMagicSuffixAt(*phItem, D2CommonITEMSChooseMagicAffix(*phItem, TRUE, TRUE, FALSE), 0);
	}
	else if (sgnItemsForcedPrefix == -1)
		D2CommonITEMSDataSetMagicSuffixAt(*phItem, D2CommonITEMSChooseMagicAffix(*phItem, fNeedSuffix, TRUE, FALSE), 0);
	if (D2CommonITEMSDataGetMagicPrefixAt(*phItem, 0) == (DWORD)-1 && D2CommonITEMSDataGetMagicSuffixAt(*phItem, 0) == (DWORD)-1)
		return FALSE;
	D2CommonITEMSDataSetFlags(*phItem, 16, 0);
	D2CommonITEMSAddRandomSkillStatsByType(*phItem, ptCreate->nLevel);
	return TRUE;
}

void __fastcall ITEMSMakeNormal(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	DWORD dwFileIdx;
	int nChance;

#line 817
	switch (D2CommonITEMSGetType(hItem))
#line 510
	{
	case 40:
		dwFileIdx = ptCreate->dwFileIndex;
		if (ptCreate->hSpawner)
			dwFileIdx = ptCreate->hSpawner->dwClassId;
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, dwFileIdx);
		return;
	case 7:
		dwFileIdx = ptCreate->dwFileIndex;
		if (ptCreate->hSpawner)
			dwFileIdx = ptCreate->hSpawner->dwClassId;
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, dwFileIdx);
		D2CommonITEMSDataSetFlags(hItem, 65536, 1);
		return;
	case 22:
		D2CommonITEMSDataSetMagicSuffixAt(hItem, D2CommonITEMSFindBook(hItem, TRUE), 0);
		return;
	case 18:
		D2CommonITEMSDataSetMagicSuffixAt(hItem, D2CommonITEMSFindBook(hItem, FALSE), 0);
		return;
	}
	D2CommonITEMSAddRandomSkillStatsByType(hItem, ptCreate->nLevel);
	if (D2CommonITEMSDataGetVersion(hItem) < 100 && D2CommonITEMSGetTypeHasInv(hItem) && !D2CommonITEMSGetTypeStackable(hItem) && D2CommonITEMSGetTypeGemSockets(hItem))
	{
		nChance = D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100);
		if (((ptCreate->dwFlags & 2048) || nChance < 33) && !ptCreate->dwNoSockets)
			D2CommonITEMSDataSetFlags(hItem, 2048, 1);
	}
}

int __fastcall ITEMSRollQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	GAME *ptGame;
	ITEMRATIOTXT *ptRatio;
	int nChance, nQuality;
	DWORD i;

	ptGame = SUnitGetGame(hItem);
#line 946
	D2ASSERT(ptGame);
	ptRatio = (ITEMRATIOTXT *)((DWORD (__stdcall *)(DWORD, BYTE))D2CommonItemTblsGetItemRatioRaw)(hItem->dwClassId, ptGame->bDifficultyLevel);
#line 948
	D2ASSERT(ptRatio);
	nChance = 0;
	nQuality = ITEMQUAL_LOW;
	for (i = 0; i < sgnItemsQualities; i++)
	{
		switch (sgadwItemsQualities[i])
		{
		case ITEMQUAL_UNIQUE:
			nChance = ptRatio->Unique - ptCreate->nLevel;
			nQuality = ITEMQUAL_UNIQUE;
			break;
		case ITEMQUAL_RARE:
			nChance = ptRatio->Rare - ptCreate->nLevel;
			nQuality = ITEMQUAL_RARE;
			break;
		case ITEMQUAL_SET:
			nChance = ptRatio->Set - ptCreate->nLevel;
			nQuality = ITEMQUAL_SET;
			break;
		case ITEMQUAL_MAGIC:
			nChance = ptRatio->Magic - ptCreate->nLevel / ptRatio->MagicDivisor;
			nQuality = ITEMQUAL_MAGIC;
			break;
		case ITEMQUAL_HIQUALITY:
			nChance = ptRatio->HiQuality - ptCreate->nLevel / ptRatio->HiQualityDivisor;
			nQuality = ITEMQUAL_HIQUALITY;
			break;
		case ITEMQUAL_NORMAL:
			nChance = ptRatio->Normal - ptCreate->nLevel / ptRatio->NormalDivisor;
			nQuality = ITEMQUAL_NORMAL;
			break;
		}
		if (nChance <= 0)
			nChance = 1;
		if (!ITEMSRandom((D2SEED *)D2CommonITEMSGetItemSeed(hItem), nChance))
			return nQuality;
	}
	if (ptCreate->dwHiQualityDefault)
		return ITEMQUAL_HIQUALITY;
	else
		return ITEMQUAL_LOW;
}

void __fastcall ITEMSClearMods(UNIT **phItem)
{
	DWORD i;

	D2CommonITEMSDataSetMagicPrefix(*phItem, -1);
	D2CommonITEMSDataSetMagicSuffix(*phItem, -1);
	for (i = 0; i < 3; i++)
	{
		D2CommonITEMSDataSetMagicPrefixAt(*phItem, -1, i);
		D2CommonITEMSDataSetMagicSuffixAt(*phItem, -1, i);
	}
	D2CommonITEMSDataSetRarePrefix(*phItem, -1);
	D2CommonITEMSDataSetRareSuffix(*phItem, -1);
	D2CommonITEMSDataSetUniqueOrSetRow(*phItem, -1);
}

void __fastcall ITEMSMakeNormalSeeded(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD dwSeed)
{
	ITEMSClearMods(phItem);
	D2CommonITEMSSetItemSeedValue(*phItem, dwSeed);
	D2CommonSeedSet(D2CommonITEMSGetItemSeed(*phItem), dwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
	ptCreate->dwQuality = ITEMQUAL_NORMAL;
	ITEMSMakeNormal(ptGame, *phItem, ptCreate);
}

BOOL __fastcall ITEMSTryHiQuality(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	D2CommonITEMSSetItemSeedValue(*phItem, *pdwSeed);
	D2CommonSeedSet(D2CommonITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_HIQUALITY);
	ptCreate->dwQuality = ITEMQUAL_HIQUALITY;
	*pdwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
	return D2CommonITEMSMakeHiQuality(*phItem, ptCreate->nLevel);
}

BOOL __fastcall ITEMSTryMagic(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	D2CommonITEMSSetItemSeedValue(*phItem, *pdwSeed);
	D2CommonSeedSet(D2CommonITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
	ptCreate->dwQuality = ITEMQUAL_MAGIC;
	*pdwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
	return ITEMSMakeMagic(phItem, ptCreate);
}

static BOOL __fastcall ITEMSTryRare(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	D2CommonITEMSSetItemSeedValue(*phItem, *pdwSeed);
	D2CommonSeedSet(D2CommonITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_RARE);
	ptCreate->dwQuality = ITEMQUAL_RARE;
	*pdwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
	return D2CommonITEMSMakeRare(*phItem, ptCreate->nLevel);
}

static inline void ITEMSInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 390
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEMSRandom(&hItem->tSeed, nMaxAC - nMinAC) + nMinAC;
#line 395
	D2ASSERT(nACValue <= nMaxAC);
	D2CommonStatsUnitSetValue(hItem, 31, nACValue);
}

static inline void ITEMSInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	void *ptStatList;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 408
	D2ASSERT(ptItemStats);
	D2CommonStatsUnitSetValue(hItem, 22, ptItemStats->maxdam);
	D2CommonStatsUnitSetValue(hItem, 21, ptItemStats->mindam);
	if (ptItemStats->maxmisdam)
	{
		ptStatList = (void *)D2CommonStatsFindListByMask(hItem, 64);
		D2CommonStatsListSetValueA(ptStatList, 159, ptItemStats->minmisdam);
		D2CommonStatsListSetValueA(ptStatList, 160, ptItemStats->maxmisdam);
	}
}

BOOL __fastcall ITEMSInitStats(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate)
{
	ITEMSTXT *ptItemStats;
	UNIT *hItem;
	DWORD dwQuality, dwGold;
	int nGold, nDurability, nMaxDurability, nQuantity, nMin, nMax;
	int nMinStack;
	int nMaxStack;

	dwQuality = D2CommonITEMSDataGetModType(*phItem);
#line 1278
	if (D2CommonITEMSGetType(*phItem) == 4)
#line 430
	{
		nGold = ptCreate->nLevel * 2 / 3;
		if (nGold <= 0)
			nGold = 1;
		dwGold = (D2CommonSeedRand(&(*phItem)->tSeed, nGold * 60) + nGold * 15) / 8;
		if (!dwGold)
			dwGold = 1;
		UnitStatSet(*phItem, 14, dwGold);
	}
	else if (D2CommonITEMSGetQuiver(*phItem))
	{
		nMinStack = D2CommonITEMSGetTypeMinStack(*phItem);
#line 1296
		D2ASSERT(nMinStack >= 0);
		nMaxStack = D2CommonITEMSGetTypeMaxStack(*phItem);
#line 1298
		D2ASSERT(nMaxStack >= 0);
		nQuantity = ITEMSRandom(&(*phItem)->tSeed, nMaxStack - nMinStack) + nMinStack;
#line 1300
		D2ASSERT(nQuantity >= 0);
		D2CommonStatsUnitSetValue(*phItem, 70, nQuantity);
	}
	else
	{
		ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats((*phItem)->dwClassId);
#line 1304
		D2ASSERT(ptItemStats);
		if (D2CommonITEMSIsArmor(*phItem))
		{
			D2CommonStatsUnitSetValue(*phItem, 20, ptItemStats->block);
			D2CommonStatsUnitSetValue(*phItem, 67, -ptItemStats->speed);
			nMaxDurability = ptItemStats->durability;
			nDurability = ITEMSRandom(&(*phItem)->tSeed, (DWORD)nMaxDurability / 2);
			nDurability += (DWORD)nMaxDurability / 2;
			if (nDurability >= 255)
				nDurability = 255;
			D2CommonStatsUnitSetValue(*phItem, 72, nDurability);
			if (nMaxDurability >= 255)
				nMaxDurability = 255;
			D2CommonStatsUnitSetValue(*phItem, 73, nMaxDurability);
			ITEMSInitArmorClass(*phItem);
		}
		else if (D2CommonITEMSIsWeapon(*phItem))
		{
			if (D2CommonITEMSGetTypeStackable(*phItem))
			{
				nMin = D2CommonITEMSGetTypeMinStack(*phItem);
				nQuantity = ITEMSRandom(&(*phItem)->tSeed, D2CommonITEMSGetTypeMaxStack(*phItem) - nMin) + nMin;
#line 1325
				if (dwQuality == ITEMQUAL_MAGIC || dwQuality == ITEMQUAL_RARE || dwQuality == ITEMQUAL_UNIQUE || D2CommonITEMSGetType(*phItem) == 38)
#line 1327
					nQuantity = 1;
				D2CommonStatsUnitSetValue(*phItem, 70, nQuantity);
			}
			nMaxDurability = ptItemStats->durability;
			nDurability = (DWORD)nMaxDurability / 2;
			nDurability += ITEMSRandom(&(*phItem)->tSeed, nDurability);
			if (nDurability >= 255)
				nDurability = 255;
			D2CommonStatsUnitSetValue(*phItem, 72, nDurability);
			if (nMaxDurability >= 255)
				nMaxDurability = 255;
			D2CommonStatsUnitSetValue(*phItem, 73, nMaxDurability);
			ITEMSInitWeaponDamage(*phItem);
			D2CommonStatsUnitSetValue(*phItem, 68, -ptItemStats->speed);
		}
		else
		{
			if (D2CommonITEMSGetTypeStackable(*phItem))
			{
				nMin = D2CommonITEMSGetTypeMinStack(*phItem);
				nMax = D2CommonITEMSGetTypeMaxStack(*phItem);
#line 1343
				if (D2CommonITEMSGetType(*phItem) == 18)
#line 1349
				{
					nQuantity = D2CommonSeedRand(&(*phItem)->tSeed, 5) + 1;
					nQuantity += D2CommonGetActNum(ptCreate->nLevel);
				}
				else
					nQuantity = ITEMSRandom(&(*phItem)->tSeed, nMax - nMin) + nMin;
				if (dwQuality == ITEMQUAL_MAGIC || dwQuality == ITEMQUAL_RARE || dwQuality == ITEMQUAL_UNIQUE)
					nQuantity = 1;
				D2CommonStatsUnitSetValue(*phItem, 70, nQuantity);
			}
			if (D2CommonITEMSGetType(*phItem) == 11)
				D2CommonITEMSRollElixirKind(*phItem);
		}
	}
	hItem = *phItem;
#line 1250
	if (D2CommonITEMSGetType(hItem) == 10)
#line 1365
		D2CommonITEMSDataSetGfxIndex(hItem, D2CommonSeedRand(&hItem->tSeed, 5));
#line 1257
	if (D2CommonITEMSGetType(hItem) == 12)
#line 1367
		D2CommonITEMSDataSetGfxIndex(hItem, D2CommonSeedRand(&hItem->tSeed, 3));
	return ITEMSApplyQuality(ptGame, phItem, ptCreate);
}

typedef UNIT *(__fastcall *PFNSUNITCREATEW)(DWORD, DWORD, int, int, GAME *, GAMEROOM *, WORD, DWORD, DWORD);
#define SUnitCreateW ((PFNSUNITCREATEW)SUnitCreate)

UNIT *__fastcall ITEMSCreateFromRecord(GAME *ptGame, ITEMCREATE *ptCreate, BOOL fSeeds)
{
	UNIT *hNewItem;
	PLRINFO *ptPlayerInfo;
	CLIENT *hClient;
	int nMaxDurability;

	hNewItem = SUnitCreateW(UNIT_ITEM, ptCreate->dwClassId, ptCreate->nX, ptCreate->nY, ptCreate->ptGame, ptCreate->hRoom, ptCreate->wCreateFlags, ptCreate->dwMode, 0);
#line 1391
	D2ASSERT(hNewItem);
	D2CommonITEMSDataSetFlags(hNewItem, 524288, 1);
	D2CommonITEMSDataSetVersion(hNewItem, ptCreate->wVersion);
	if (fSeeds || ptCreate->dwRecreate)
	{
		hNewItem->dwInitSeed = ptCreate->dwSeed;
		D2CommonSeedSet(&hNewItem->tSeed, ptCreate->dwSeed);
		D2CommonITEMSSetItemSeedValue(hNewItem, ptCreate->dwItemSeed);
		D2CommonSeedSet(D2CommonITEMSGetItemSeed(hNewItem), ptCreate->dwItemSeed);
	}
	if (ptCreate->nLevel <= 0)
		ptCreate->nLevel = 1;
	D2CommonITEMSSetLevelId(hNewItem, ptCreate->nLevel);
	if (!ptCreate->dwRecreate)
		D2CommonITEMSDataSetFlags(hNewItem, 8192, 1);
	D2CommonITEMSDataSetPage(hNewItem, 255);
	ITEMSInitStats(ptGame, &hNewItem, ptCreate);
	if (ptCreate->dwRecreate)
	{
		D2CommonITEMSDataSetFlags(hNewItem, 16, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 16));
		D2CommonITEMSDataSetFlags(hNewItem, 4096, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 4096));
		D2CommonITEMSDataSetFlags(hNewItem, 2048, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 2048));
		D2CommonITEMSDataSetFlags(hNewItem, 256, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 256));
		D2CommonITEMSDataSetFlags(hNewItem, 131072, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 131072));
#line 1445
		if (D2CommonITEMSGetType(hNewItem) == 4)
#line 1416
			UnitStatSet(hNewItem, 14, ptCreate->nQuantity);
		else
			D2CommonStatsUnitSetValue(hNewItem, 70, ptCreate->nQuantity);
		nMaxDurability = ptCreate->nMaxDurability;
		nMaxDurability *= D2CommonStatsGetTotalValue(hNewItem, 75) + 1;
		if (nMaxDurability > 255)
			nMaxDurability = 255;
		ptCreate->nDurability = min(ptCreate->nDurability, nMaxDurability);
		D2CommonStatsUnitSetValue(hNewItem, 72, ptCreate->nDurability);
		D2CommonStatsUnitSetValue(hNewItem, 73, ptCreate->nMaxDurability);
	}
#line 1464
	if (D2CommonITEMSGetType(hNewItem) == 7)
#line 1425
	{
		if (ptCreate->dwRecreate)
		{
			D2CommonITEMSSetNameBuffer(hNewItem, ptCreate->szName);
			D2CommonITEMSDataSetEarLevel(hNewItem, ptCreate->bEarLevel);
			D2CommonITEMSDataSetFlags(hNewItem, 32768, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 32768));
		}
		else
		{
#line 1470
			D2ASSERT(ptCreate->hSpawner);
#line 1471
			D2ASSERT(UnitGetType(ptCreate->hSpawner) == UNIT_PLAYER);
			ptPlayerInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(ptCreate->hSpawner);
#line 1473
			D2ASSERT(ptPlayerInfo);
			D2CommonITEMSSetNameBuffer(hNewItem, ptPlayerInfo);
			D2CommonITEMSDataSetEarLevel(hNewItem, D2CommonStatsUnitGetValue(ptCreate->hSpawner, 12));
			hClient = SUnitGetClient(ptCreate->hSpawner);
#line 1477
			D2ASSERT(hClient);
			D2CommonITEMSDataSetFlags(hNewItem, 32768, ClientTestFlags(hClient, 4));
		}
	}
	sgnItemsForcedPrefix = -1;
	sgnItemsForcedSuffix = -1;
	return hNewItem;
}

UNIT *__fastcall ITEMSDropRandom(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, ITEMCREATE *ptCreateOut)
{
	ITEMCREATE tCreate;
	ITEMLEVELDATA *ptLevelData;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	UNIT *hItem;
	int eLevelId;
	int nLevel, nItemIndex;
	DWORD i;

	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
#line 1494
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)D2CommonLvlTblsGetLevelData(eLevelId);
	nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 1)
		nLevel--;
	if (nLevel >= 65)
		nLevel = 64;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	nItemIndex = ITEMSChooseItem(ptSeed, nLevel, ITEMTYPE_ANY, FALSE, FALSE);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		for (i = 0; i < sizeof(ITEMCREATE) / sizeof(DWORD); i++)
			((DWORD *)&tCreate)[i] = 0;
		tCreate.hSpawner = NULL;
		tCreate.ptSeed = ptSeed;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.ptGame = ptGame;
		tCreate.dwMode = 3;
		tCreate.dwClassId = nItemIndex;
		tCreate.nX = tSpawn.nX;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		if (ptCreateOut)
			*ptCreateOut = tCreate;
		return hItem;
	}
	return NULL;
}

int __fastcall ITEMSChooseItem(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28)
{
	int nItemIndex;
	int nGoldChance, nArmorChance, nWeaponChance, nWeaponLimit;
	int &snGoldIndex = sgnGoldIndexB;

	if (!(sgbGoldIndexGuardB & 1))
	{
		sgbGoldIndexGuardB |= 1;
		snGoldIndex = D2CommonItemTblsFindItemIndexByCode(ITEMCODE_GOLD);
	}
	nItemIndex = snGoldIndex;
#line 313
	D2ASSERT(snGoldIndex != -1);
#line 316
	D2ASSERT(nItemIndex != 0);
#line 317
	D2ASSERT(nLevelId <= BASE_GOLD_RAND);
	nGoldChance = BASE_GOLD_RAND - nLevelId;
	nWeaponChance = (nLevelId >> 1) + 10;
	if (nLevelId % 2)
		nWeaponChance++;
	nArmorChance = (nLevelId >> 1) + nGoldChance + 5;
	nWeaponLimit = nArmorChance + nWeaponChance;
	nWeaponChance = D2CommonSeedRand(ptSeed, 100);
	if (nWeaponChance < nGoldChance)
		nItemIndex = snGoldIndex;
	else if (nWeaponChance < nArmorChance)
		nItemIndex = ITEMSChooseArmor(ptSeed, nLevelId, nType, fNoRarity);
	else if (nWeaponChance < nWeaponLimit)
		nItemIndex = ITEMSChooseWeapon(ptSeed, nLevelId, nType, fNoRarity);
	else if (nWeaponChance < 100)
		nItemIndex = ITEMSChooseOtherItem(ptSeed, nLevelId, nType, fNoRarity, fType28);
	else
	{
#line 375
		D2ASSERT(0);
		nItemIndex = 0;
	}
	return nItemIndex;
}

UNIT *__fastcall ITEMSDropGold(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord)
{
	ITEMCREATE tCreate;
	ITEMLEVELDATA *ptLevelData;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	UNIT *hItem;
	int eLevelId;
	int nLevel;
	DWORD i;

	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
#line 1541
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)D2CommonLvlTblsGetLevelData(eLevelId);
	nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	if (!sgnItemsGoldIndex)
		D2CommonItemTblsFindItemByCode(ITEMCODE_GOLD, &sgnItemsGoldIndex);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		for (i = 0; i < sizeof(ITEMCREATE) / sizeof(DWORD); i++)
			((DWORD *)&tCreate)[i] = 0;
		tCreate.hSpawner = NULL;
		tCreate.ptSeed = ptSeed;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = sgnItemsGoldIndex;
		tCreate.dwMode = 3;
		tCreate.nX = tSpawn.nX;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		if (hItem)
			D2CommonITEMSDataSetFlags(hItem, 8192, 0);
		return hItem;
	}
	return NULL;
}

UNIT *__fastcall ITEMSDropArmor(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner)
{
	ITEMCREATE tCreate;
	ITEMLEVELDATA *ptLevelData;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	int eLevelId;
	int nLevel, nItemIndex;
	DWORD i;

	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
#line 1590
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)D2CommonLvlTblsGetLevelData(eLevelId);
	nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	nItemIndex = ITEMSChooseArmor(ptSeed, nLevel, nType, fNoRarity);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		for (i = 0; i < sizeof(ITEMCREATE) / sizeof(DWORD); i++)
			((DWORD *)&tCreate)[i] = 0;
		tCreate.hSpawner = hSpawner;
		tCreate.ptGame = ptGame;
		tCreate.ptSeed = ptSeed;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.dwClassId = nItemIndex;
		tCreate.nX = tSpawn.nX;
		tCreate.dwMode = 3;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		tCreate.dwHiQualityDefault = 1;
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	}
	return NULL;
}

UNIT *__fastcall ITEMSDropWeapon(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner)
{
	ITEMCREATE tCreate;
	ITEMLEVELDATA *ptLevelData;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	int eLevelId;
	int nLevel, nItemIndex;
	DWORD i;

	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
#line 1630
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)D2CommonLvlTblsGetLevelData(eLevelId);
	nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	do
		nItemIndex = ITEMSChooseWeapon(ptSeed, nLevel, nType, fNoRarity);
	while (!D2CommonITEMSTestTypeBitfieldSecondBit(nItemIndex) || nItemIndex == -1);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		for (i = 0; i < sizeof(ITEMCREATE) / sizeof(DWORD); i++)
			((DWORD *)&tCreate)[i] = 0;
		tCreate.hSpawner = hSpawner;
		tCreate.ptSeed = ptSeed;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.nX = tSpawn.nX;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = nItemIndex;
		tCreate.dwMode = 3;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		tCreate.dwHiQualityDefault = 1;
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	}
	return NULL;
}

UNIT *__fastcall ITEMSDropOtherItem(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner)
{
	ITEMCREATE tCreate;
	ITEMLEVELDATA *ptLevelData;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	int eLevelId;
	int nLevel, nItemIndex;
	BOOL fMonster;
	DWORD i;

	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
#line 1678
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)D2CommonLvlTblsGetLevelData(eLevelId);
	if (D2CommonDungeonRoomIsTown(hRoom))
		nLevel = 1;
	else
	{
		nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
		if (nLevel > 1)
			nLevel--;
	}
	fMonster = FALSE;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	if (hSpawner && UnitGetType(hSpawner) == UNIT_MONSTER)
		fMonster = TRUE;
	nItemIndex = ITEMSChooseOtherItem(ptSeed, nLevel, nType, fNoRarity, fMonster);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		for (i = 0; i < sizeof(ITEMCREATE) / sizeof(DWORD); i++)
			((DWORD *)&tCreate)[i] = 0;
		tCreate.hSpawner = hSpawner;
		tCreate.ptSeed = ptSeed;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = nItemIndex;
		tCreate.nX = tSpawn.nX;
		tCreate.dwMode = 3;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	}
	return NULL;
}

UNIT *__fastcall ITEMSDropFromUnit(GAME *ptGame, UNIT *hUnit, DWORD dwQuality, int *pnLevel, ITEMCREATE *ptCreateOut, int nType, BOOL fNoRarity)
{
	ITEMCREATE tCreate;
	ITEMSTXT *ptItemStats;
	COLPOINT tPos, tSpawn;
	GAMEROOM *hRoom, *hSpawnRoom;
	UNIT *hItem;
	BOOL fMonster;
	int nItemIndex;
	int nTries;
	D2SEED *ptSeed;
	DWORD i;

#line 1726
	D2ASSERT(ptGame);
	ptSeed = &hUnit->tSeed;
	fMonster = FALSE;
	if (hUnit && UnitGetType(hUnit) == UNIT_MONSTER)
		fMonster = TRUE;
	*pnLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
	if (!UNIT7(hUnit)->dwDropItemCode)
	{
		nItemIndex = ITEMSChooseItem(ptSeed, *pnLevel, nType, fNoRarity, fMonster);
		if (dwQuality == ITEMQUAL_MAGIC)
		{
			nTries = 0;
			ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(nItemIndex);
			while (!ptItemStats || !(ptItemStats->bitfield1 & 1))
			{
				if (nTries > 10)
					nItemIndex = ITEMSChooseWeapon(&hUnit->tSeed, *pnLevel, nType, fNoRarity);
				else
					nItemIndex = ITEMSChooseItem(&hUnit->tSeed, *pnLevel, nType, fNoRarity, fMonster);
				ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(nItemIndex);
				nTries++;
			}
		}
	}
	else
	{
		nItemIndex = D2CommonItemTblsFindItemIndexByCode(UNIT7(hUnit)->dwDropItemCode);
#line 1757
		D2ASSERT(nItemIndex != -1);
	}
	D2CommonUnitGetPosition(hUnit, &tPos);
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
	if (hSpawnRoom)
	{
		for (i = 0; i < sizeof(ITEMCREATE) / sizeof(DWORD); i++)
			((DWORD *)&tCreate)[i] = 0;
		tCreate.ptSeed = NULL;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.nX = tSpawn.nX;
		tCreate.hSpawner = hUnit;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = nItemIndex;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.dwMode = 3;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = dwQuality;
		tCreate.nLevel = *pnLevel;
		hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		if (ptCreateOut)
			*ptCreateOut = tCreate;
		return hItem;
	}
	return NULL;
}

UNIT *__fastcall ITEMSCreate(UNIT *hSpawner, DWORD dwClassId, GAME *ptGame, DWORD dwMode, DWORD dwQuality, DWORD dwNoSockets, int nLevel, BOOL fSeeds, DWORD dwSeed, DWORD dwItemSeed)
{
	ITEMCREATE tCreate;
	UNIT *hItem;
	DWORD i;
	if (nLevel <= 0)
		nLevel = 1;
	for (i = 0; i < sizeof(ITEMCREATE) / sizeof(DWORD); i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.wVersion = ptGame->wField50New;
	tCreate.dwClassId = dwClassId;
	tCreate.dwMode = dwMode;
	tCreate.dwQuality = dwQuality;
	tCreate.hSpawner = hSpawner;
	tCreate.ptSeed = NULL;
	tCreate.ptGame = ptGame;
	tCreate.nX = 0;
	tCreate.nY = 0;
	tCreate.hRoom = NULL;
	tCreate.wCreateFlags = 1;
	tCreate.dwNoSockets = dwNoSockets;
	tCreate.dwSeed = dwSeed;
	tCreate.dwItemSeed = dwItemSeed;
	if (nLevel == -1)
		tCreate.nLevel = ITEMSGetUnitLevel(hSpawner, LEVEL_ID_NONE);
	else
		tCreate.nLevel = nLevel;
	if (tCreate.nLevel <= 0)
		tCreate.nLevel = 1;
	hItem = ITEMSCreateFromRecord(ptGame, &tCreate, fSeeds);
	D2CommonITEMSDataSetFlags(hItem, 16, 1);
	return hItem;
}

void __fastcall ITEMSUnitFree(GAME *ptGame, UNIT *hUnit)
{
	if (D2CommonITEMSGetTypeHasInv(hUnit))
	{
		SUnitFreeInventory(ptGame, hUnit);
		D2CommonINVENTORYDestroy(hUnit->ptInventory);
		hUnit->ptInventory = NULL;
	}
	ITEMSRemoveUnique(ptGame, hUnit);
	D2CommonStatsUnitFreeStats(hUnit);
	EventUnitFree(ptGame, hUnit);
}

void __fastcall GameFreeMissileUnits(GAME *ptGame)
{
	UNIT *hUnit;
	int i;

	for (i = 0; i < 128; i++)
	{
		hUnit = ptGame->pUnitList[UNIT_MISSILE][i];
		while (hUnit)
		{
			if (hUnit->dwMode != 6)
			{
				SUnitFree(ptGame, hUnit);
				hUnit = ptGame->pUnitList[UNIT_MISSILE][i];
			}
			else
				hUnit = SUnitGetNextInList(hUnit);
		}
	}
}

static void __fastcall sDestroyItemReferences(GAME *ptGame, UNIT *hPlayer, void *pArg);

void __fastcall ITEMSFree(GAME *ptGame, UNIT *hItem)
{
	SUnitForEachPlayer(ptGame, sDestroyItemReferences, hItem);
	SUnitFree(ptGame, hItem);
}

static void __fastcall sDestroyItemReferences(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	void *ptInventory;
	void *hNode;
	void *hCursor;

	ptInventory = hPlayer->ptInventory;
	for (hNode = D2CommonINVENTORYGetCategoryListHead(ptInventory); hNode; hNode = (void *)D2CommonINVENTORYNodeGetNext(hNode))
	{
		if ((void *)D2CommonINVENTORYNodeGetKeyA(hNode) == pArg)
		{
			FogErrorManagerLog("[JON MORIN TESTING] sDestroyItemReferences - In Inventory\n");
			D2CommonINVENTORYRemoveItem(ptInventory, pArg);
			return;
		}
	}
	hCursor = (void *)D2CommonINVENTORYGetCursorItem(ptInventory);
	if (hCursor && hCursor == pArg)
	{
		FogErrorManagerLog("[JON MORIN TESTING] sDestroyItemReferences - In Hand\n");
		D2CommonINVENTORYSetCursorItem(ptInventory, 0);
	}
}

BOOL __fastcall ITEMSIsInInventory(UNIT *hUnit, UNIT *hItem, void *hOtherInventory)
{
	void *hInventory;
	void *pNode;

	hInventory = hUnit->ptInventory;
#line 2004
	D2ASSERT(hInventory);
	if (hOtherInventory)
		hInventory = hOtherInventory;
	if (hItem == (UNIT *)D2CommonINVENTORYGetCursorItem(hInventory))
		return TRUE;
	for (pNode = D2CommonINVENTORYGetCategoryListHead(hInventory); pNode; pNode = (void *)D2CommonINVENTORYNodeGetNext(pNode))
	{
		if (hItem == (UNIT *)D2CommonINVENTORYNodeGetKeyA(pNode))
			return TRUE;
	}
	return FALSE;
}

UNIT *__fastcall ITEMSFindByType(UNIT *hUnit, DWORD dwType)
{
	void *hInventory, *pNode;
	UNIT *hItem;

	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return NULL;
	hItem = (UNIT *)D2CommonINVENTORYGetCursorItem(hInventory);
	if (hItem && dwType == D2CommonITEMSGetTypeCode(hItem))
		return hItem;
	for (pNode = D2CommonINVENTORYGetCategoryListHead(hInventory); pNode; pNode = (void *)D2CommonINVENTORYNodeGetNext(pNode))
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(pNode);
		if (dwType == D2CommonITEMSGetTypeCode(hItem) && (BYTE)D2CommonITEMSDataGetPageRaw((DWORD)hItem) != 1)
			return hItem;
	}
	return NULL;
}

#line 2491

int __fastcall ITEMSGetUnitLevel(UNIT *hUnit, int eLevelId)
{
	ITEMLEVELDATA *ptLvlData;
	GAME *ptGame;
	int nLevel;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
		return D2CommonStatsUnitGetValue(hUnit, 12);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		nLevel = D2CommonStatsUnitGetBaseValue(hUnit, 12);
		if (nLevel > 0)
			return nLevel;
		return 1;
	}
	if (hUnit)
		eLevelId = D2CommonDungeonRoomGetLevelId(D2CommonUnitGetPathRoom(hUnit));
	else
	{
#line 2298
		D2ASSERT(eLevelId != LEVEL_ID_NONE);
	}
	ptLvlData = (ITEMLEVELDATA *)D2CommonLvlTblsGetLevelData(eLevelId);
	ptGame = SUnitGetGame(hUnit);
#line 2303
	D2ASSERT(ptLvlData);
	nLevel = ptLvlData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel <= 0)
		return 1;
	if (nLevel >= 65)
		nLevel = 64;
	return nLevel;
}

void __fastcall ITEMSFreeUniqueLists(GAME *ptGame)
{
	ITEMUNIQUENODE **pptHead, *ptNode, *ptNext;
	int i;

#line 2323
	D2ASSERT(ptGame);
	for (i = 0, pptHead = ptGame->aptUniqueItems; i < MAX_UNIQUE_ITEMS; i++, pptHead++)
	{
		for (ptNode = *pptHead; ptNode; ptNode = ptNext)
		{
			ptNext = ptNode->ptNext;
#line 2329
			D2FREEPOOL(ptGame->pMemPool, ptNode);
		}
		*pptHead = NULL;
	}
}

void __fastcall ITEMSWear(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	BOOL fArmor, fWeapon;
	DWORD dwChance;
	int nDurability, nMaxDurability;

	fArmor = D2CommonITEMSIsArmor(hItem);
	fWeapon = D2CommonITEMSIsWeapon(hItem);
	if (!fArmor && !fWeapon)
		return;
	if (!D2CommonITEMSTestTypeHasDurability(hItem))
		return;
	dwChance = 5;
	if (fArmor)
		dwChance = 10;
	if (D2CommonSeedRand(&hUnit->tSeed, 100) >= dwChance)
		return;
	nDurability = (DWORD)D2CommonStatsUnitGetValue(hItem, 72) - 1;
	if (nDurability > 0)
	{
		nMaxDurability = D2CommonStatsUnitCalcMaxDurability(hItem);
		if (nDurability >= nMaxDurability)
			nDurability = nMaxDurability;
		D2CommonStatsUnitSetValue(hItem, 72, nDurability);
		SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 72, nDurability);
		return;
	}
#line 2370
	if (!fWeapon && !D2CommonITEMSDataTestFlags(hItem, 256))
#line 2360
	{
		ITEMSModeBreakItem(ptGame, hUnit, hItem);
		return;
	}
	D2CommonStatsUnitSetValue(hItem, 72, 0);
	SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 72, 0);
}

void __fastcall ITEMSFillCreate(GAME *ptGame, ITEMCREATE *ptCreate, UNIT *hItem, DWORD dwRecreate)
{
	int nQuantity;
	DWORD i;

	for (i = 0; i < sizeof(ITEMCREATE) / sizeof(DWORD); i++)
		((DWORD *)ptCreate)[i] = 0;
	ptCreate->ptGame = ptGame;
	ptCreate->wVersion = D2CommonITEMSDataGetVersion(hItem);
	ptCreate->nLevel = D2CommonITEMSGetLevelId(hItem);
	if (ptCreate->nLevel <= 0)
		ptCreate->nLevel = 1;
	ptCreate->dwClassId = hItem->dwClassId;
	ptCreate->dwMode = hItem->dwMode;
	ptCreate->dwQuality = D2CommonITEMSDataGetModType(hItem);
	ptCreate->nX = D2CommonUnitGetX(hItem);
	ptCreate->nY = D2CommonUnitGetY(hItem);
#line 2427
	if (D2CommonITEMSGetType(hItem) == 4)
#line 2386
		ptCreate->nQuantity = D2CommonStatsUnitGetValue(hItem, 14);
	else if (D2CommonITEMSGetTypeStackable(hItem))
	{
		nQuantity = D2CommonStatsUnitGetValue(hItem, 70);
#line 2431
		D2ASSERT(nQuantity >= 0);
		ptCreate->nQuantity = nQuantity;
	}
	ptCreate->wCreateFlags = 1;
	ptCreate->ptSeed = &hItem->tSeed;
	ptCreate->dwSeed = hItem->dwInitSeed;
	ptCreate->dwItemSeed = D2CommonITEMSGetItemSeedValue(hItem);
	ptCreate->dwFileIndex = D2CommonITEMSDataGetUniqueOrSetRow(hItem);
	ptCreate->dwFlags = D2CommonITEMSDataGetFlags(hItem);
	ptCreate->nDurability = D2CommonStatsUnitGetValue(hItem, 72);
	ptCreate->nMaxDurability = D2CommonStatsUnitGetBaseValue(hItem, 73);
	ptCreate->dwFileIndex = D2CommonITEMSDataGetUniqueOrSetRow(hItem);
	ptCreate->dwRecreate = dwRecreate;
#line 2445
	if (D2CommonITEMSGetType(hItem) == 7)
#line 2445
	{
		strcpy(ptCreate->szName, D2CommonITEMSGetNameBuffer(hItem));
		ptCreate->bEarLevel = D2CommonITEMSDataGetEarLevel(hItem);
	}
}

void __fastcall ITEMSDropGoldPiles(GAME *ptGame, UNIT *hUnit, DWORD dwGold)
{
	COLPOINT tPos, tSpawn;
	GAMEROOM *hRoom;
	UNIT *hGold;
	DWORD dwAll, dwTotal, dwPile;
	int nGoldIndex;

	if (!D2CommonItemTblsFindItemByCode(ITEMCODE_GOLD, &nGoldIndex))
		return;
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
	dwTotal = 0;
	dwAll = dwGold;
	while (dwTotal < dwAll)
	{
		if (dwGold > 2000000000)
			dwPile = 2000000000;
		else
			dwPile = dwGold;
		dwTotal += dwPile;
		dwGold -= dwPile;
		D2CommonUnitGetPosition(hUnit, &tPos);
		hRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
		if (hRoom)
		{
			hGold = ITEMSCreate(hUnit, nGoldIndex, ptGame, 4, ITEMQUAL_NORMAL, 1, 1, FALSE, 0, 0);
			if (hGold)
			{
				UnitStatSet(hGold, 14, dwPile);
				D2CommonUnitSetMode(hGold, 3);
				D2CommonUnitInitPosition(0, hGold, hRoom, tSpawn.nX, tSpawn.nY);
				D2CommonUnitSetCollision(hGold, hRoom, tSpawn.nX, tSpawn.nY);
				D2CommonAddUnitToRoom(hGold, hRoom);
				hGold->dwFlags0 |= 4098;
				D2CommonUnitSetMode(hGold, 3);
				hGold->dwFlags0 |= 33554432;
			}
		}
	}
}

void __fastcall ITEMSAddGold(GAME *ptGame, UNIT *hUnit, DWORD dwAmount)
{
	DWORD dwMax, dwGold;

	dwMax = D2CommonUnitCalcGoldLimit(hUnit);
	dwGold = D2CommonStatsUnitGetValue(hUnit, 14);
	if (dwGold == dwMax)
	{
		ITEMSDropGoldPiles(ptGame, hUnit, dwAmount);
		return;
	}
	if (dwGold + dwAmount > dwMax)
	{
		UnitStatAdd(hUnit, 14, dwMax - dwGold);
		ITEMSDropGoldPiles(ptGame, hUnit, dwGold - dwMax + dwAmount);
		return;
	}
	UnitStatAdd(hUnit, 14, dwAmount);
}

void __fastcall ITEMSDropEar(GAME *ptGame, UNIT *hUnit)
{
	COLPOINT tPos, tSpawn;
	GAMEROOM *hRoom;
	UNIT *hEar;
	void *ptItem;
	int nEarIndex;

	ptItem = (void *)D2CommonItemTblsFindItemByCode(ITEMCODE_EAR, &nEarIndex);
#line 2536
	D2ASSERT(ptItem);
	D2CommonUnitGetPosition(hUnit, &tPos);
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
	hRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
	if (!hRoom)
		return;
	hEar = ITEMSCreate(hUnit, nEarIndex, ptGame, 4, ITEMQUAL_NORMAL, 1, 1, FALSE, 0, 0);
	if (!hEar)
		return;
	D2CommonUnitSetMode(hEar, 3);
	D2CommonUnitInitPosition(0, hEar, hRoom, tSpawn.nX, tSpawn.nY);
	D2CommonUnitSetCollision(hEar, hRoom, tSpawn.nX, tSpawn.nY);
	D2CommonAddUnitToRoom(hEar, hRoom);
	hEar->dwFlags0 |= 33558530;
}

DWORD __fastcall ITEMSGetHealingPotion(UNIT *hUnit)
{
	GAMEROOM *hRoom;
	GAME *ptGame;
	BYTE bAct;

	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
#line 2571
	D2ASSERT(hRoom);
	bAct = D2CommonGetActNum(D2CommonDungeonRoomGetLevelId(hRoom));
	ptGame = SUnitGetGame(hUnit);
	if (ptGame && ptGame->bDifficultyLevel > 0)
		bAct += 2;
	if (!(bAct < sgnItemsHealingPotions)) {
		return sgadwItemsHealingPotions[arrsize(sgadwItemsHealingPotions) - 1]; }
	return sgadwItemsHealingPotions[bAct];
}

DWORD __fastcall ITEMSGetManaPotion(UNIT *hUnit)
{
	GAMEROOM *hRoom;
	GAME *ptGame;
	BYTE bAct;

	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
#line 2602
	D2ASSERT(hRoom);
	bAct = D2CommonGetActNum(D2CommonDungeonRoomGetLevelId(hRoom));
	ptGame = SUnitGetGame(hUnit);
	if (ptGame && ptGame->bDifficultyLevel > 0)
		bAct += 2;
	if (!(bAct < sgnItemsManaPotions)) {
		return sgadwItemsManaPotions[arrsize(sgadwItemsManaPotions) - 1]; }
	return sgadwItemsManaPotions[bAct];
}

UNIT *__fastcall ITEMSDuplicate(GAME *ptGame, UNIT *hItem, UNIT *hOwner)
{
	void *pInventory;
	ITEMCREATE tCreate;
	UNIT *hNewItem;
	UNIT *hNewItemItem;
	UNIT *hInItem;
	void *pNode;
	int nResult;

	ITEMSFillCreate(ptGame, &tCreate, hItem, 1);
	hNewItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
#line 2628
	D2ASSERT(hNewItem);
	D2CommonITEMSDataSetPage(hNewItem, D2CommonITEMSDataGetPageRaw((DWORD)hItem));
	if (ITEMSModeHasContents(hItem))
	{
		pInventory = hItem->ptInventory;
		for (pNode = D2CommonINVENTORYGetCategoryListHead(pInventory); pNode; pNode = (void *)D2CommonINVENTORYNodeGetNext(pNode))
		{
			hInItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(pNode);
			ITEMSFillCreate(ptGame, &tCreate, hInItem, 1);
			hNewItemItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
#line 2643
			D2ASSERT(hNewItemItem);
			D2CommonITEMSDataSetPage(hNewItemItem, D2CommonITEMSDataGetPageRaw((DWORD)hInItem));
			INVENTORYModeClearItemFlags(ptGame, hNewItemItem);
			D2CommonITEMSDataSetCmdFlags(hNewItemItem, 1, 0);
			D2CommonUnitSetMode(hNewItemItem, 4);
			if (!ITEMSModeSocketGem(ptGame, hOwner, hNewItemItem->dwId, hNewItem->dwId, &nResult, FALSE, TRUE, FALSE))
			{
#line 2655
				D2ASSERT(0);
			}
		}
	}
	INVENTORYModeClearItemFlags(ptGame, hNewItem);
	D2CommonITEMSDataSetCmdFlags(hNewItem, 1, 0);
	return hNewItem;
}

void __fastcall ITEMSFreeAll(GAME *ptGame)
{
	UNIT *hUnit, *hNext;
	int i;

	for (i = 0; i < 128; i++)
	{
		for (hNext = ptGame->pUnitList[UNIT_ITEM][i]; hNext; )
		{
			hUnit = hNext;
			hNext = SUnitGetNextInList(hUnit);
			SUnitFree(ptGame, hUnit);
		}
	}
}

extern __inline int ITEMSGetMagicAffixBase(BOOL fSuffix)
{
	MAGICITEMMODSDATATBLDESC *ptDesc;

	ptDesc = (MAGICITEMMODSDATATBLDESC *)D2CommonItemTblsGetMagicAffixDesc();
	if (fSuffix)
		return ptDesc->ptSuffixes - ptDesc->ptItemMods;
	return ptDesc->ptPrefixes - ptDesc->ptItemMods;
}
