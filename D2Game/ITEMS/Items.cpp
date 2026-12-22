#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\ITEMS\\Items.cpp"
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
#include "../AI/AiGeneral.h"
#include "UnitStat.h"

#define MAX_CHOOSE_LIST		512
#define BASE_GOLD_RAND		65
#define NUM_ITEMSETS		18
#define LEVEL_ID_NONE		0
#define UNIT_MONSTER		1
#define UNIT_MISSILE		3
#define UNIT_ITEM			4

#define ITEMTYPE_ANY		103
#define ITEMCODE_GOLD		543452263
#define ITEMCODE_EAR		544366949

#define ITEMQUAL_LOW		1
#define ITEMQUAL_NORMAL		2
#define ITEMQUAL_HIQUALITY	3
#define ITEMQUAL_MAGIC		4
#define ITEMQUAL_SET		5
#define ITEMQUAL_RARE		6
#define ITEMQUAL_UNIQUE		7
#define ITEMQUAL_CRAFTED	8

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};
typedef struct ITEMCHOOSENODE ITEMCHOOSENODE;

struct ITEMBRIEF
{
 	DWORD		dwClassId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bMode;
 	BYTE		unobserved_09[20 - 9];
 	int			nSockets;
};
typedef struct ITEMBRIEF ITEMBRIEF;

struct ITEMSUNIQUETXT
{
 	DWORD		code;
 	WORD		wVersion;
 	BYTE		unobserved_06[44 - 6];
 	int			nLevel;
 	BYTE		unobserved_30[60 - 48];
 	BYTE		bEnabled;
 	int			nRarity;
};
typedef struct ITEMSUNIQUETXT ITEMSUNIQUETXT;

struct ITEMSAUTOTXT
{
 	BYTE		unobserved_000[402];
 	WORD		wAutoPrefix;
};
typedef struct ITEMSAUTOTXT ITEMSAUTOTXT;

struct ITEMSUNIQUECHOICE
{
 	int			nIndex;
 	int			nSum;
};
typedef struct ITEMSUNIQUECHOICE ITEMSUNIQUECHOICE;

struct TREASURECLASSNODE
{
 	int			nClassicProb;
 	int			nProb;
 	int			nIndex;
 	WORD		wSpecial;
 	BYTE		bUnique : 1;
 	BYTE		bSet : 1;
 	BYTE		bTreasureClass : 1;
 	BYTE		bUnused : 1;
 	BYTE		bExpansion : 1;
 	WORD		awQuality[6];
};
typedef struct TREASURECLASSNODE TREASURECLASSNODE;

struct ITEMTYPESTXT
{
 	BYTE		unobserved_00[24];
 	BYTE		magic;
 	BYTE		rare;
 	BYTE		normal;
 	BYTE		unobserved_1b[232 - 27];
};
typedef struct ITEMTYPESTXT ITEMTYPESTXT;

struct ITEMTYPESTATSTBLDESC
{
 	int			nSize;
 	ITEMTYPESTXT	*ptItemTypeStats;
};
typedef struct ITEMTYPESTATSTBLDESC ITEMTYPESTATSTBLDESC;

struct TREASUREQUALITY
{
 	WORD		aw[6];
};
typedef struct TREASUREQUALITY TREASUREQUALITY;

struct TREASURECLASSREC
{
 	int			nNumEntries;
 	int			nClassicTotal;
 	int			nTotal;
 	int			nPicks;
 	int			nNoDrop;
 	WORD		unobserved_14;
 	TREASUREQUALITY	tQuality;
 	TREASURECLASSNODE	*ptEntries;
};
typedef struct TREASURECLASSREC TREASURECLASSREC;

#define MAX_TREASURECLASS_STACK	64
#define ABS(n)				((n) >= 0 ? (n) : -(n))
struct TREASURECLASSSTACK
{
 	TREASURECLASSREC	*ptTC;
 	int			nPicks;
 	TREASUREQUALITY	tQuality;
};
typedef struct TREASURECLASSSTACK TREASURECLASSSTACK;

int PartyCountLivingInLevel(GAME *ptGame, UNIT *hUnit);
int __fastcall PlayerCountAlive(GAME *ptGame);

static BYTE sgbGoldIndexGuardB;
static int sgnGoldIndexB;
extern "C" DWORD __stdcall D2CommonOrdinal11247(int, BYTE, int);
#define D2CommonLvlTblsGetMonLvl(eLevelId, bDifficulty, fExpansion) ((int)D2CommonOrdinal11247((int)(eLevelId), (BYTE)(bDifficulty), (int)(fExpansion)))

#line 125
static BYTE sgbGoldIndexGuardA = 0;
static int sgnGoldA;
static ITEMSUNIQUECHOICE sgatItemsUniqueChoices[MAX_UNIQUE_ITEMS] = { 0 };
static int sgnItemsGoldIndex = 0;

static DWORD sgadwItemsNpcs[] = { 148, 154, 150, 147, 155, 266, 175, 176, 177, 178, 202, 200, 210, 201, 198, 199, 377, 378, 251, 252, 253, 254, 255, 264, 406, 367, 408, 257, 405, 297, 331, 515, 512, 511, 513, 514, 527 };
static DWORD sgnItemsNpcs = arrsize(sgadwItemsNpcs);
static DWORD sgadwItemsHealingPotions[] = { 540110952, 540176488, 540242024, 540307560 };
static DWORD sgnItemsHealingPotions = arrsize(sgadwItemsHealingPotions);
static DWORD sgadwItemsManaPotions[] = { 540110957, 540176493, 540242029, 540307565 };
static DWORD sgnItemsManaPotions = arrsize(sgadwItemsManaPotions);
static const DWORD sgadwItemsQualities[6] = { ITEMQUAL_UNIQUE, ITEMQUAL_RARE, ITEMQUAL_SET, ITEMQUAL_MAGIC, ITEMQUAL_HIQUALITY, ITEMQUAL_NORMAL };
extern const int PLACEHOLDER_UnreferencedData_6fd00e38 = arrsize(sgadwItemsQualities);   extern const int PLACEHOLDER_UnreferencedData_6fd2ae74[10] = { 100, 100, 50, 33, 25, 20, 16, 14, 12, 9 };

static inline DWORD ITEMSRandom(D2SEED *ptSeed, DWORD dwMax)
{
	if (dwMax)
		return D2CommonSeedRand(ptSeed, dwMax);
	else
		return 0;
}

static inline void ITEMSChooseListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
#line 85
	D2ASSERT(*pnCount < MAX_CHOOSE_LIST);
	ITEMCHOOSENODE *ptNode = &ptChooseList[*pnCount];
	int nNext = *pnCount + 1;
	ptNode->ptStat = ptStat;
	ptNode->nIndex = nIndex;
	*pnCount = nNext;
}

static inline ITEMCHOOSENODE *ITEMSChooseListAt(ITEMCHOOSENODE *ptChooseList, int nCount, int nFindIndex)
{
#line 101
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
#line 124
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
	return (GAMEROOM *)D2CommonCollisnFindSpawnPointField(hRoom, ptSpawn, ptCoord, nSize, 15873, 2049, 1);
}

static inline BOOL ITEMSCanSpawn(GAME *ptGame, D2SEED *ptSeed, ITEMSTXT *ptStat, int nLevelId, int nType, BOOL fNoRarity)
{
	BYTE bAct;
	int nChance;

	if (nLevelId <= 0)
		nLevelId = 1;
	if (ptStat->spawnable != 1 || ptStat->quest || ptStat->level > nLevelId)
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
	if (!ptGame->fExpansion && ptStat->wVersion >= 100)
		return FALSE;
	return TRUE;
}

int __fastcall ITEMSChooseArmor(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity)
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
#line 209
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
		D2_OPAQUE(ptStat);
#line 212
		D2ASSERT(ptStat);
		if (ITEMSCanSpawn(ptGame, ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
	D2_OPAQUE(ptChooseList);
#line 220
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
	D2_OPAQUE(ptChooseNode);
#line 223
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

int __fastcall ITEMSChooseWeapon(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity)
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
#line 243
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
		D2_OPAQUE(ptStat);
#line 246
		D2ASSERT(ptStat);
		if (ITEMSCanSpawn(ptGame, ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
	D2_OPAQUE(ptChooseList);
#line 254
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
	D2_OPAQUE(ptChooseNode);
#line 257
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

int __fastcall ITEMSChooseOtherItem(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseList;
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	ITEMSTXT *ptStat;
	int nBase, nNum, nCount, i;
	int &snGoldIndex = sgnGoldA;

	if (!(sgbGoldIndexGuardA & 1))
	{
		sgbGoldIndexGuardA |= 1;
		snGoldIndex = D2CommonItemTblsFindItemIndexByCode(ITEMCODE_GOLD);
	}
#line 274
	D2ASSERT(snGoldIndex != -1);
	ptDesc = (ITEMSTATSDATATBLDESC *)D2CommonItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptMiscStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = &ptDesc->ptItemStats[ptDesc->nSize] - ptItemStats;
	nCount = 0;
#line 282
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
		D2_OPAQUE(ptStat);
#line 286
		D2ASSERT(ptStat);
		if ((fType28 || ptStat->type != 40) && ITEMSCanSpawn(ptGame, ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
	D2_OPAQUE(ptChooseList);
#line 297
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
	D2_OPAQUE(ptChooseNode);
#line 300
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

#line 874

static inline BOOL ITEMSMakeUnique(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	UNIQUEITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	ITEMSUNIQUETXT *ptUniqueMods;
	int nDurability, nMaxDurability;
	WORD wVersion;
	int nCount, nTotal, nRoll, nIndex, nForced;
	int i, j;

	ptDataTblDesc = (UNIQUEITEMMODSDATATBLDESC *)D2CommonItemTblsGetUniqueItemDesc();
#line 533
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 536
	D2ASSERT(ptItemStats);
	wVersion = D2CommonITEMSDataGetVersion(hItem);
	if (D2CommonITEMSTestTypeHasDurability(hItem) && wVersion < 1)
	{
		nDurability = D2CommonStatsUnitGetValue(hItem, 72);
		nMaxDurability = D2CommonStatsUnitGetBaseValue(hItem, 73);
		D2CommonStatsUnitSetValue(hItem, 72, min(nDurability * 5, 255));
		D2CommonStatsUnitSetValue(hItem, 73, min(nMaxDurability * 5, 255));
	}
	if (ptCreate->dwRecreate)
	{
		ptUniqueMods = (ITEMSUNIQUETXT *)D2CommonItemTblsGetUniqueItem(ptCreate->dwFileIndex);
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, ptCreate->dwFileIndex);
		if (ptUniqueMods->code != ptItemStats->code)
			return TRUE;
#line 563
		D2ASSERTMSG(wVersion >= ptUniqueMods->wVersion, "Unique Item being created had the wrong item version set!");
		D2CommonITEMSDataSetFlags(hItem, 16, 0);
		D2CommonITEMSModsApply(3, 0, hItem, ptUniqueMods, 0, 0);
		return TRUE;
	}
	if (wVersion == 0)
	{
		for (i = 0; i < ptDataTblDesc->nSize; i++)
		{
			ptUniqueMods = (ITEMSUNIQUETXT *)D2CommonItemTblsGetUniqueItem(i);
#line 576
			D2ASSERT(ptUniqueMods);
			if (ptUniqueMods->wVersion <= wVersion && ptUniqueMods->bEnabled && ptItemStats->code == ptUniqueMods->code && (!ITEMSIsUniqueInGame(ptGame, i) || ptItemStats->quest))
			{
				D2CommonITEMSDataSetUniqueOrSetRow(hItem, i);
				D2CommonITEMSDataSetFlags(hItem, 16, 0);
				D2CommonITEMSModsApply(3, 0, hItem, ptUniqueMods, 0, 0);
				return TRUE;
			}
		}
		return FALSE;
	}
	nCount = 0;
	nTotal = 0;
	nForced = -1;
	for (j = 0; j < ptDataTblDesc->nSize; j++)
	{
		ptUniqueMods = (ITEMSUNIQUETXT *)D2CommonItemTblsGetUniqueItem(j);
#line 614
		D2ASSERT(ptUniqueMods);
		if (ptUniqueMods->wVersion <= wVersion && ptUniqueMods->bEnabled && ptItemStats->code == ptUniqueMods->code && ptUniqueMods->nLevel <= (int)D2CommonITEMSGetLevelId(hItem))
		{
			if (ptCreate->dwFileIndex > 0 && ptCreate->dwFileIndex - 1 == j)
				nForced = j;
			sgatItemsUniqueChoices[nCount].nIndex = j;
			sgatItemsUniqueChoices[nCount].nSum = nTotal;
			nCount++;
			nTotal += max(1, ptUniqueMods->nRarity);
		}
	}
	if (nCount <= 0)
	{
		if (D2CommonITEMSGetTypeUnique(hItem))
			return TRUE;
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, -1);
		return FALSE;
	}
	nRoll = ITEMSRandom((D2SEED *)D2CommonITEMSGetItemSeed(hItem), nTotal);
	for (i = 1; i < nCount; i++)
	{
		if (nRoll < sgatItemsUniqueChoices[i].nSum)
			break;
	}
	nIndex = sgatItemsUniqueChoices[i - 1].nIndex;
	if (nForced >= 0)
		nIndex = nForced;
	if (ptItemStats->quest || !ITEMSIsUniqueInGame(ptGame, nIndex))
	{
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, nIndex);
		if (ITEMSAddUniqueToGame(ptGame, hItem))
		{
			ptUniqueMods = (ITEMSUNIQUETXT *)D2CommonItemTblsGetUniqueItem(nIndex);
			D2CommonITEMSDataSetFlags(hItem, 16, 0);
			D2CommonITEMSModsApply(3, 0, hItem, ptUniqueMods, 0, 0);
			return TRUE;
		}
	}
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, -1);
	return FALSE;
}

void __fastcall ITEMSAddRandomSkillStats(UNIT *hItem, ITEMCREATE *ptCreate);
WORD __fastcall ITEMSChooseNormalMagicAffix(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced);
WORD __fastcall ITEMSChooseMagicAffix(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced, int nAutoGroup);
BOOL __fastcall ITEMSMakeRare(UNIT *hItem, ITEMCREATE *ptCreate);
BOOL __fastcall ITEMSMakeCrafted(UNIT *hItem, ITEMCREATE *ptCreate);
int __fastcall ITEMSFindBook(UNIT *hItem, BOOL fScroll);
BOOL __fastcall ITEMSMakeSet(UNIT *hItem, ITEMCREATE *ptCreate);
BOOL __fastcall ITEMSMakeHiQuality(UNIT *hItem, ITEMCREATE *ptCreate);
BOOL __fastcall ITEMSMakeLowQuality(UNIT *hItem, ITEMCREATE *ptCreate);
static BOOL __fastcall ITEMSTryMagic(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed);
static BOOL __fastcall ITEMSTryRare(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed);
void __fastcall ITEMSAddSockets(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate);
void __fastcall ITEMSRollEthereal(UNIT *hItem, ITEMCREATE *ptCreate); BOOL __fastcall ITEMSMakeCharm(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate);

static inline int ITEMSMin(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

static inline BOOL ITEMSIsNormalQuality(UNIT **phItem)
{
	int nQuality;

	nQuality = D2CommonITEMSDataGetModType(*phItem);
	return nQuality > 0 && nQuality <= ITEMQUAL_HIQUALITY;
}

extern BOOL __fastcall ITEMSAddUniqueToGameI(GAME *ptGame, UNIT *hItem); __inline BOOL __fastcall ITEMSAddUniqueToGameI(GAME *ptGame, UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	int nClass;

#line 458
	D2ASSERT(ptGame);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (!ptItemStats->quest && D2CommonITEMSDataGetModType(hItem) == ITEMQUAL_UNIQUE && ITEMSIsUniqueInGame(ptGame, D2CommonITEMSDataGetUniqueOrSetRow(hItem)))
		return FALSE;
	nClass = D2CommonITEMSDataGetUniqueOrSetRow(hItem);
	if (nClass < 0 || nClass > MAX_UNIQUE_ITEMS)
		return FALSE;
	ptGame->adwUniqueItems[nClass >> 5] |= gdwBitMasks[nClass & 31];
	return TRUE;
}

#line 692
BOOL __fastcall ITEMSApplyQuality(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate)
{
	ITEMSTXT *ptItemStats;
	DWORD dwSeed;
	int i;
	DWORD dwQuality, dwAutoPrefix;
	void *ptMagicMods;
	int nDurability, nMaxDurability;
	WORD wAffix;
	int nQuality;

	D2CommonITEMSDataSetAutoAffix(*phItem, 0);
	for (i = 0; i < 3; i++)
	{
		D2CommonITEMSDataSetMagicPrefixAt(*phItem, 0, i);
		D2CommonITEMSDataSetMagicSuffixAt(*phItem, 0, i);
	}
	D2CommonITEMSDataSetRarePrefix(*phItem, 0);
	D2CommonITEMSDataSetRareSuffix(*phItem, 0);
	dwQuality = ITEMSRollQuality(*phItem, ptCreate);
	if (ptCreate->dwQuality)
	{
		dwQuality = ptCreate->dwQuality;
	}
	D2CommonITEMSDataSetModType(*phItem, dwQuality);
	if (D2CommonITEMSIsNormalOnly(*phItem))
	{
		if (D2CommonITEMSGetTypeQuest(*phItem))
		{
			D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_UNIQUE);
		}
		else if (!D2CommonITEMSTestModTypeMagicOrAbove(*phItem))
		{
			D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
		}
	}
	if (!D2CommonITEMSIsMagicOnly(*phItem))
	{
		nQuality = D2CommonITEMSDataGetModType(*phItem);
		if (nQuality >= ITEMQUAL_SET && nQuality <= ITEMQUAL_CRAFTED)
		{
			D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
		}
	}
	if (D2CommonITEMSGetTypeUnique(*phItem))
	{
		D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_UNIQUE);
	}
	if (D2CommonITEMSIsTypeNormal(*phItem))
	{
		D2CommonITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
	}
	switch (D2CommonITEMSDataGetModType(*phItem))
	{
	case ITEMQUAL_LOW:
		dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
		if (ITEMSMakeLowQuality(*phItem, ptCreate))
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
		if (ITEMSMakeHiQuality(*phItem, ptCreate))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_RARE:
		D2CommonITEMSDataSetRarePrefix(*phItem, 0);
		D2CommonITEMSDataSetRareSuffix(*phItem, 0);
		dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
		if (ITEMSMakeRare(*phItem, ptCreate))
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
		if (D2CommonITEMSTestTypeHasDurability(*phItem) && D2CommonITEMSDataGetVersion(*phItem) >= 1)
		{
			nDurability = D2CommonStatsUnitGetValue(*phItem, 72);
			nMaxDurability = D2CommonStatsUnitGetBaseValue(*phItem, 73);
			nDurability = ITEMSMin(nDurability * 3, 255);
			D2CommonStatsUnitSetValue(*phItem, 72, nDurability);
			nMaxDurability = ITEMSMin(nMaxDurability * 3, 255);
			D2CommonStatsUnitSetValue(*phItem, 73, nMaxDurability);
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
		break;
	case ITEMQUAL_CRAFTED:
		D2CommonITEMSDataSetRarePrefix(*phItem, 0);
		D2CommonITEMSDataSetRareSuffix(*phItem, 0);
		dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
		if (ITEMSMakeCrafted(*phItem, ptCreate))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_SET:
		D2CommonITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(*phItem));
		if (ITEMSMakeSet(*phItem, ptCreate))
		{
			break;
		}
		if (D2CommonITEMSTestTypeHasDurability(*phItem) && D2CommonITEMSDataGetVersion(*phItem) >= 1)
		{
			nDurability = D2CommonStatsUnitGetValue(*phItem, 72);
			nMaxDurability = D2CommonStatsUnitGetBaseValue(*phItem, 73);
			nDurability = ITEMSMin(nDurability * 2, 255);
			D2CommonStatsUnitSetValue(*phItem, 72, nDurability);
			nMaxDurability = ITEMSMin(nMaxDurability * 2, 255);
			D2CommonStatsUnitSetValue(*phItem, 73, nMaxDurability);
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
	default:
		return FALSE;
	}
	if ((int)D2CommonITEMSDataGetModType(*phItem) <= 0 || (int)D2CommonITEMSDataGetModType(*phItem) >= 9)
		return FALSE;
	if (D2CommonITEMSDataGetVersion(*phItem) >= 100)
		ITEMSRollEthereal(*phItem, ptCreate);
	if (ITEMSIsNormalQuality(phItem))
		ITEMSAddSockets(ptGame, *phItem, ptCreate);
	if (D2CommonITEMSDataGetVersion(*phItem) >= 100)
	{
		switch (D2CommonITEMSDataGetModType(*phItem))
		{
		case ITEMQUAL_LOW:
		case ITEMQUAL_NORMAL:
		case ITEMQUAL_HIQUALITY:
		case ITEMQUAL_MAGIC:
		case ITEMQUAL_RARE:
		case ITEMQUAL_CRAFTED:
#line 1496
			D2ASSERT(*phItem);
#line 1497
			D2ASSERT(UnitGetType(*phItem) == UNIT_ITEM);
			ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats((*phItem)->dwClassId);
#line 1499
			D2ASSERT(ptItemStats);
			dwAutoPrefix = ((ITEMSAUTOTXT *)ptItemStats)->wAutoPrefix;
			if (dwAutoPrefix)
			{
				wAffix = ITEMSChooseMagicAffix(*phItem, FALSE, TRUE, FALSE, 1, 0, dwAutoPrefix);
				if (wAffix > 0)
				{
					D2CommonITEMSDataSetAutoAffix(*phItem, wAffix);
					ptMagicMods = (void *)D2CommonItemTblsGetMagicAffix(wAffix);
					D2CommonITEMSModsApply(0, 0, *phItem, ptMagicMods, 0, 0);
				}
			}
			break;
		}
	}
	return TRUE;
}

BOOL __fastcall ITEMSIsUniqueInGame(GAME *ptGame, int nClass)
{
#line 431
	D2ASSERT(ptGame);
	if (nClass < 0 || nClass > MAX_UNIQUE_ITEMS)
		return TRUE;
	return ptGame->adwUniqueItems[nClass >> 5] & gdwBitMasks[nClass & 31];
}

BOOL __fastcall ITEMSAddUniqueToGame(GAME *ptGame, UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	int nClass;

#line 458
	D2ASSERT(ptGame);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (!ptItemStats->quest && D2CommonITEMSDataGetModType(hItem) == ITEMQUAL_UNIQUE && ITEMSIsUniqueInGame(ptGame, D2CommonITEMSDataGetUniqueOrSetRow(hItem)))
		return FALSE;
	nClass = D2CommonITEMSDataGetUniqueOrSetRow(hItem);
	if (nClass < 0 || nClass > MAX_UNIQUE_ITEMS)
		return FALSE;
	ptGame->adwUniqueItems[nClass >> 5] |= gdwBitMasks[nClass & 31];
	return TRUE;
}

BOOL __fastcall ITEMSMakeMagic(UNIT **phItem, ITEMCREATE *ptCreate)
{
	BOOL fForcePrefix, fForceSuffix;
	WORD wPrefix, wSuffix;

	fForcePrefix = FALSE;
	fForceSuffix = FALSE;
	wPrefix = 0;
	wSuffix = 0;
	if (ptCreate->anPrefix[0] < 0)
		fForceSuffix = TRUE;
	else
	{
		if (ptCreate->anPrefix[0] > 0)
			fForcePrefix = TRUE;
		wPrefix = ITEMSChooseNormalMagicAffix(*phItem, TRUE, fForcePrefix, TRUE, TRUE, ptCreate->anPrefix[0]);
		D2CommonITEMSDataSetMagicPrefixAt(*phItem, wPrefix, 0);
		if (!wPrefix)
			fForceSuffix = TRUE;
	}
	if (fForceSuffix || ptCreate->anSuffix[0] >= 0)
	{
		if (ptCreate->anSuffix[0] > 0)
			fForceSuffix = TRUE;
		wSuffix = ITEMSChooseNormalMagicAffix(*phItem, TRUE, fForceSuffix, TRUE, FALSE, ptCreate->anSuffix[0]);
		D2CommonITEMSDataSetMagicSuffixAt(*phItem, wSuffix, 0);
	}
	if (!wPrefix && !wSuffix)
		return FALSE;
	D2CommonITEMSDataSetFlags(*phItem, 16, 0);
	ITEMSAddRandomSkillStats(*phItem, ptCreate);
	return TRUE;
}

void __fastcall ITEMSAddSockets(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	int nSockets, nChance, nAdd;

	if ((int)D2CommonITEMSDataGetModType(hItem) < ITEMQUAL_NORMAL)
		return;
	if (!D2CommonITEMSGetTypeHasInv(hItem) || D2CommonITEMSGetTypeStackable(hItem) || !D2CommonITEMSGetTypeGemSockets(hItem))
		return;
	nSockets = D2CommonITEMSGetTypeGemSockets(hItem);
	switch (ptGame->bDifficultyLevel)
	{
	case 0:
		nSockets = min(nSockets, 3);
		break;
	case 1:
		nSockets = min(nSockets, 4);
		break;
	case 2:
		nSockets = min(nSockets, 6);
		break;
	}
	if (nSockets <= 0)
		return;
	if (D2CommonITEMSDataGetVersion(hItem) <= 1 && D2CommonITEMSIsA(hItem, 3))
		return;
	nChance = D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100);
	if (ptCreate->dwRollFlags & 8)
		return;
	if (ptCreate->dwRollFlags & 16)
		nChance = 0;
	if ((ptCreate->dwFlags & 2048) || nChance < 33)
	{
		D2CommonITEMSDataSetFlags(hItem, 2048, 1);
		if (D2CommonITEMSDataGetVersion(hItem) >= 1)
			nAdd = D2CommonITEMSGetItemSeedValue(hItem) % (DWORD)nSockets + 1;
		else
		{
			if (nSockets > 3)
				nSockets = 3;
			if (D2CommonITEMSIsA(hItem, 37) && nSockets > 2)
				nSockets = 2;
			nAdd = nSockets;
		}
		D2CommonITEMSAddGemSockets(hItem, nAdd);
	}
}

void __fastcall ITEMSRollEthereal(UNIT *hItem, ITEMCREATE *ptCreate)
{
	BOOL fEthereal;
	int nDurability;

	if (ptCreate->dwRollFlags & 2)
		return;
	if (!D2CommonITEMSIsWeapon(hItem) && !D2CommonITEMSIsArmor(hItem))
		return;
	if (!D2CommonITEMSTestTypeHasDurability(hItem))
		return;
	switch (D2CommonITEMSDataGetModType(hItem))
	{
	case ITEMQUAL_LOW:
	case ITEMQUAL_SET:
		return;
	}
	if (D2CommonITEMSGetTypeQuest(hItem))
		return;
	fEthereal = FALSE;
	if (D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100) < 5)
		fEthereal = TRUE;
	if (ptCreate->dwFlags & 4194304)
		fEthereal = TRUE;
	if ((ptCreate->dwRollFlags & 4) || fEthereal)
	{
		D2CommonITEMSModsCalcEtherealMods(hItem);
		if (D2CommonITEMSTestTypeHasDurability(hItem))
		{
			nDurability = D2CommonStatsGetTotalValue(hItem, 73);
			D2CommonStatsUnitSetValue(hItem, 73, nDurability / 2 + 1);
			D2CommonStatsUnitSetValue(hItem, 72, nDurability / 2 + 1);
		}
	}
}

#line 605
static __inline void __fastcall ITEMSMakeNormalClassic(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	DWORD dwFileIdx;

	switch (D2CommonITEMSGetType(hItem))
	{
	case 13:
		ITEMSMakeCharm(ptGame, hItem, ptCreate);
		return;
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
		D2CommonITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, TRUE), 0);
		return;
	case 18:
		D2CommonITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, FALSE), 0);
		return;
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	ITEMSAddSockets(ptGame, hItem, ptCreate);
}

#line 590
static __inline void ITEMSCodeToString(char *psz, DWORD dwCode)
{
	BYTE *pb;

	pb = (BYTE *)&dwCode;
	psz[0] = pb[0] == ' ' ? 0 : pb[0];
	psz[1] = pb[1] == ' ' ? 0 : pb[1];
	psz[2] = pb[2] == ' ' ? 0 : pb[2];
	psz[3] = 0;
}

#line 638
BOOL __fastcall ITEMSMakeCharm(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	BOOL fNeedSuffix;
	WORD wPrefix, wSuffix;

	fNeedSuffix = FALSE;
	wPrefix = 0;
	wSuffix = 0;
	if (ptCreate->anPrefix[0] > 0)
	{
		wPrefix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE, ptCreate->anPrefix[0]);
		D2CommonITEMSDataSetMagicPrefixAt(hItem, wPrefix, 0);
	}
	else if (ptCreate->anSuffix[0] <= 0)
	{
		wSuffix = ITEMSChooseNormalMagicAffix(hItem, TRUE, FALSE, TRUE, TRUE, ptCreate->anSuffix[0]);
		D2CommonITEMSDataSetMagicPrefixAt(hItem, wSuffix, 0);
		if (!wSuffix)
			fNeedSuffix = TRUE;
	}
	if (ptCreate->anSuffix[0] > 0)
	{
		wSuffix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE, ptCreate->anSuffix[0]);
		D2CommonITEMSDataSetMagicSuffixAt(hItem, wSuffix, 0);
	}
	else if (ptCreate->anPrefix[0] <= 0)
	{
		wPrefix = ITEMSChooseNormalMagicAffix(hItem, TRUE, fNeedSuffix, TRUE, FALSE, ptCreate->anPrefix[0]);
		D2CommonITEMSDataSetMagicSuffixAt(hItem, wPrefix, 0);
	}
	if (!wPrefix && !wSuffix)
	{
		char szCode[4];

		ITEMSCodeToString(szCode, D2CommonITEMSGetTypeCode(hItem));
		FogErrorManagerLog("Couldn't assign random magic modifiers to charm (code:%s, level:%d)\n", szCode, D2CommonITEMSGetTypeLevel(hItem));
	}
#line 726
	D2ASSERT(wPrefix != 0 || wSuffix != 0);
	D2CommonITEMSDataSetFlags(hItem, 16, 0);
	return TRUE;
}

#line 732
static __inline void __fastcall ITEMSMakeNormalEx(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	DWORD dwFileIdx;

	if (D2CommonITEMSIsA(hItem, 13))
		ITEMSMakeCharm(ptGame, hItem, ptCreate);
	if (D2CommonITEMSIsA(hItem, 40))
	{
		dwFileIdx = ptCreate->dwFileIndex;
		if (ptCreate->hSpawner)
			dwFileIdx = ptCreate->hSpawner->dwClassId;
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, dwFileIdx);
	}
	if (D2CommonITEMSIsA(hItem, 7))
	{
		dwFileIdx = ptCreate->dwFileIndex;
		if (ptCreate->hSpawner)
			dwFileIdx = ptCreate->hSpawner->dwClassId;
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, dwFileIdx);
		D2CommonITEMSDataSetFlags(hItem, 65536, 1);
	}
	if (D2CommonITEMSIsA(hItem, 22))
		D2CommonITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, TRUE), 0);
	if (D2CommonITEMSIsA(hItem, 18))
		D2CommonITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, FALSE), 0);
	ITEMSAddRandomSkillStats(hItem, ptCreate);
}

#line 760
void __fastcall ITEMSMakeNormal(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (D2CommonITEMSDataGetVersion(hItem) < 1)
		ITEMSMakeNormalClassic(ptGame, hItem, ptCreate);
	else
		ITEMSMakeNormalEx(ptGame, hItem, ptCreate);
}

int __fastcall ITEMSRollQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	GAME *ptGame;
	ITEMRATIOTXT *ptRatio;
	ITEMSTXT *ptItemStats;
	int nChance, nQuality, nLevel;
	DWORD i;
	D2SEED *ptSeed;

	if (D2CommonITEMSDataGetVersion(hItem) >= 1 && ptCreate->dwQuality)
		return ptCreate->dwQuality;
	ptGame = SUnitGetGame(hItem);
#line 1077
	D2ASSERT(ptGame);
	ptRatio = (ITEMRATIOTXT *)((DWORD (__stdcall *)(DWORD, BYTE, DWORD))D2CommonItemTblsGetItemRatioRaw)(hItem->dwClassId, ptGame->bDifficultyLevel, D2CommonITEMSDataGetVersion(hItem) < 1 ? 0 : 100);
#line 1079
	D2ASSERT(ptRatio);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1082
	D2ASSERT(ptItemStats);
	if (ptItemStats->quest)
		return ITEMQUAL_NORMAL;
	nChance = 0;
	nLevel = ptCreate->nLevel;
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
	{
		if (D2CommonITEMSIsMiscellaneous(hItem))
			nLevel = 1;
		else
		{
			nLevel -= ptItemStats->level;
			if (nLevel < 1)
				nLevel = 1;
		}
	}
	nQuality = ITEMQUAL_LOW;
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
	{
		for (i = 0; i < arrsize(sgadwItemsQualities); i++)
		{
			switch (sgadwItemsQualities[i])
			{
			case ITEMQUAL_UNIQUE:
				nChance = ptRatio->Unique - nLevel / ptRatio->UniqueDivisor;
				nQuality = ITEMQUAL_UNIQUE;
				break;
			case ITEMQUAL_RARE:
				nChance = ptRatio->Rare - nLevel / ptRatio->RareDivisor;
				nQuality = ITEMQUAL_RARE;
				break;
			case ITEMQUAL_SET:
				nChance = ptRatio->Set - nLevel / ptRatio->SetDivisor;
				nQuality = ITEMQUAL_SET;
				break;
			case ITEMQUAL_MAGIC:
				nChance = ptRatio->Magic - nLevel / ptRatio->MagicDivisor;
				nQuality = ITEMQUAL_MAGIC;
				break;
			case ITEMQUAL_HIQUALITY:
				nChance = ptRatio->HiQuality - nLevel / ptRatio->HiQualityDivisor;
				nQuality = ITEMQUAL_HIQUALITY;
				break;
			case ITEMQUAL_NORMAL:
				nChance = ptRatio->Normal - nLevel / ptRatio->NormalDivisor;
				nQuality = ITEMQUAL_NORMAL;
				break;
			}
			if (nChance <= 0)
				return nQuality;
			ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
			if (!D2CommonSeedRand(ptSeed, nChance))
				return nQuality;
		}
	}
	else
	{
		for (i = 0; i < arrsize(sgadwItemsQualities); i++)
		{
			switch (sgadwItemsQualities[i])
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
			case ITEMQUAL_HIQUALITY:
				nChance = ptRatio->HiQuality - nLevel / ptRatio->HiQualityDivisor;
				nQuality = ITEMQUAL_HIQUALITY;
				break;
			case ITEMQUAL_NORMAL:
				nChance = ptRatio->Normal - nLevel / ptRatio->NormalDivisor;
				nQuality = ITEMQUAL_NORMAL;
				break;
			}
			if (nChance <= 0)
				nChance = 1;
			if (!ITEMSRandom((D2SEED *)D2CommonITEMSGetItemSeed(hItem), nChance))
				return nQuality;
		}
	}
	if (ptCreate->dwRollFlags & 64)
		return ITEMQUAL_HIQUALITY;
	return ITEMQUAL_LOW;
}

void __fastcall ITEMSClearMods(UNIT **phItem)
{
	int i;

	for (i = 0; i < 3; i++)
	{
		D2CommonITEMSDataSetMagicPrefixAt(*phItem, 0, i);
		D2CommonITEMSDataSetMagicSuffixAt(*phItem, 0, i);
	}
	D2CommonITEMSDataSetRarePrefix(*phItem, 0);
	D2CommonITEMSDataSetRareSuffix(*phItem, 0);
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
	return ITEMSMakeHiQuality(*phItem, ptCreate);
}

static BOOL __fastcall ITEMSTryMagic(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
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
	return ITEMSMakeRare(*phItem, ptCreate);
}

static inline void ITEMSInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 388
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEMSRandom(&hItem->tSeed, nMaxAC - nMinAC) + nMinAC;
#line 393
	D2ASSERT(nACValue <= nMaxAC);
	D2CommonStatsUnitSetValue(hItem, 31, nACValue);
}

static inline void ITEMSInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 406
	D2ASSERT(ptItemStats);
	if (ptItemStats->maxdam)
		D2CommonStatsUnitSetValue(hItem, 22, ptItemStats->maxdam);
	if (ptItemStats->mindam)
		D2CommonStatsUnitSetValue(hItem, 21, ptItemStats->mindam);
	if (ptItemStats->bTwoHandMinDam)
		D2CommonStatsUnitSetValue(hItem, 23, ptItemStats->bTwoHandMinDam);
	if (ptItemStats->bTwoHandMaxDam)
		D2CommonStatsUnitSetValue(hItem, 24, ptItemStats->bTwoHandMaxDam);
	if (ptItemStats->maxmisdam)
	{
		D2CommonStatsUnitSetValue(hItem, 159, ptItemStats->minmisdam);
		D2CommonStatsUnitSetValue(hItem, 160, ptItemStats->maxmisdam);
	}
}

static inline void ITEMSInitGfx(UNIT *hItem)
{
	if ((BYTE)D2CommonITEMSGetVarInvGfx(hItem))
		D2CommonITEMSDataSetGfxIndex(hItem, ITEMSRandom(&hItem->tSeed, (BYTE)D2CommonITEMSGetVarInvGfx(hItem)));
}

BOOL __fastcall ITEMSInitStats(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate)
{
	ITEMSTXT *ptItemStats;
	DWORD dwQuality;
	int nGold, nDurability, nMaxDurability, nQuantity, nMin, nMax, nSpawn, nLevel;
	int nMinStack;
	int nMaxStack;

	dwQuality = D2CommonITEMSDataGetModType(*phItem);
	if (D2CommonITEMSGetType(*phItem) == 4)
	{
		nLevel = ptCreate->nLevel;
		nGold = D2CommonSeedRand(&(*phItem)->tSeed, nLevel * 5) + nLevel;
		if (nGold <= 0)
			nGold = 1;
		if (ptCreate->nForceQuantity > 0)
			nGold = ptCreate->nForceQuantity;
		UnitStatSet(*phItem, 14, nGold);
	}
	else if (D2CommonITEMSGetQuiver(*phItem))
	{
		nMinStack = D2CommonITEMSGetTypeMinStack(*phItem);
#line 1561
		D2ASSERT(nMinStack >= 0);
		nMaxStack = D2CommonITEMSGetTypeMaxStack(*phItem);
#line 1563
		D2ASSERT(nMaxStack >= 0);
		nQuantity = ITEMSRandom(&(*phItem)->tSeed, nMaxStack - nMinStack) + nMinStack;
#line 1565
		D2ASSERT(nQuantity >= 0);
		if (ptCreate->nForceQuantity > 0)
			nQuantity = ptCreate->nForceQuantity;
		D2CommonStatsUnitSetValue(*phItem, 70, nQuantity);
	}
	else
	{
		ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats((*phItem)->dwClassId);
#line 1571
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
				if (ptCreate->nForceQuantity > 0)
					nQuantity = ptCreate->nForceQuantity;
				if (dwQuality == ITEMQUAL_MAGIC || dwQuality == ITEMQUAL_RARE || dwQuality == ITEMQUAL_CRAFTED || dwQuality == ITEMQUAL_UNIQUE)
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
				nSpawn = D2CommonITEMSGetTypeSpawnStack(*phItem);
				if (nSpawn < nMin || !nSpawn)
					nSpawn = max(nMin, nMax);
				nQuantity = ITEMSRandom(&(*phItem)->tSeed, nSpawn - nMin) + nMin;
				if (ptCreate->nForceQuantity > 0)
					nQuantity = ptCreate->nForceQuantity;
				if (dwQuality == ITEMQUAL_MAGIC || dwQuality == ITEMQUAL_RARE || dwQuality == ITEMQUAL_CRAFTED || dwQuality == ITEMQUAL_UNIQUE)
					nQuantity = 1;
				D2CommonStatsUnitSetValue(*phItem, 70, nQuantity);
			}
			if (D2CommonITEMSGetType(*phItem) == 11)
				D2CommonITEMSRollElixirKind(*phItem);
		}
	}
	ITEMSInitGfx(*phItem);
	return ITEMSApplyQuality(ptGame, phItem, ptCreate);
}

typedef UNIT *(__fastcall *PFNSUNITCREATEW)(DWORD, DWORD, int, int, GAME *, GAMEROOM *, WORD, DWORD, DWORD);
#define SUnitCreateW ((PFNSUNITCREATEW)SUnitCreate)

UNIT *__fastcall ITEMSCreateFromBuffer(GAME *ptGame, GAMEROOM *hRoom, BYTE *pbData, int nSize, BOOL fSave, ITEMBRIEF *ptBrief, int *pnUsed, int nVersion)
{
	UNIT *hNewItem;
	ITEMSTATSDATATBLDESC *ptItemStats;

	ptItemStats = (ITEMSTATSDATATBLDESC *)D2CommonItemTblsGetItemStatsDesc();
#line 1659
	D2ASSERT(ptItemStats);
	if ((int)ptBrief->dwClassId < 0 || (int)ptBrief->dwClassId >= ptItemStats->nSize)
	{
		*pnUsed = 0;
		return NULL;
	}
	hNewItem = SUnitCreate(UNIT_ITEM, ptBrief->dwClassId, ptBrief->wX, ptBrief->wY, ptGame, hRoom, 1, ptBrief->bMode, 0);
#line 1682
	D2ASSERT(hNewItem);
	*pnUsed = D2CommonITEMSUnpackItem(hNewItem, pbData, nSize, fSave, 0, nVersion);
	if (!*pnUsed)
	{
		SUnitFree(ptGame, hNewItem);
		return NULL;
	}
	D2CommonITEMSDataSetFlags(hNewItem, 524288, 1);
	D2CommonITEMSDataSetFlags(hNewItem, 8192, 0);
	ITEMSStartRepair(ptGame, hNewItem);
	ITEMSStartReplenish(ptGame, hNewItem);
	return hNewItem;
}

UNIT *__fastcall ITEMSCreateFromRecord(GAME *ptGame, ITEMCREATE *ptCreate, BOOL fSeeds)
{
	ITEMSTXT *ptItemTxt;
	UNIT *hNewItem;
	PLRINFO *ptPlayerInfo;
	CLIENT *hClient;
	ITEMSTATSDATATBLDESC *ptItemStats;

	if (!ptGame->fExpansion)
	{
		ptItemTxt = (ITEMSTXT *)D2CommonItemTblsGetItemStats(ptCreate->dwClassId);
		if (!ptItemTxt)
			return NULL;
		if (ptItemTxt->wVersion >= 100)
			return NULL;
	}
	ptItemStats = (ITEMSTATSDATATBLDESC *)D2CommonItemTblsGetItemStatsDesc();
#line 1722
	D2ASSERT(ptItemStats);
	if ((int)ptCreate->dwClassId < 0 || (int)ptCreate->dwClassId >= ptItemStats->nSize)
		return NULL;
	hNewItem = SUnitCreateW(UNIT_ITEM, ptCreate->dwClassId, ptCreate->nX, ptCreate->nY, ptCreate->ptGame, ptCreate->hRoom, ptCreate->wCreateFlags, ptCreate->dwMode, 0);
#line 1747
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
	if (!ITEMSInitStats(ptGame, &hNewItem, ptCreate))
	{
		SUnitFree(ptGame, hNewItem);
		return NULL;
	}
	if (ptCreate->dwRecreate)
	{
		D2CommonITEMSDataSetFlags(hNewItem, 16, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 16));
		D2CommonITEMSDataSetFlags(hNewItem, 4096, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 4096));
		if (D2CommonITEMSDataGetVersion(hNewItem) < 1 && !D2CommonITEMSIsA(hNewItem, 3) && D2CommonITEMSMaskFlags(ptCreate->dwFlags, 2048) && !D2CommonITEMSMaskFlags(D2CommonITEMSDataGetFlags(hNewItem), 2048))
		{
			if (D2CommonITEMSGetTypeGemSockets(hNewItem))
				D2CommonITEMSAddGemSockets(hNewItem, D2CommonITEMSGetItemSeedValue(hNewItem) % D2CommonITEMSGetTypeGemSockets(hNewItem) + 1);
			else
				D2CommonITEMSDataSetFlags(hNewItem, 2048, 0);
		}
		D2CommonITEMSDataSetFlags(hNewItem, 2048, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 2048));
		D2CommonITEMSDataSetFlags(hNewItem, 256, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 256));
		D2CommonITEMSDataSetFlags(hNewItem, 131072, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 131072));
		if (D2CommonITEMSGetType(hNewItem) == 4)
			UnitStatSet(hNewItem, 14, ptCreate->nQuantity);
		else
			D2CommonStatsUnitSetValue(hNewItem, 70, ptCreate->nQuantity);
		ptCreate->nMaxDurability = min(ptCreate->nMaxDurability, 255);
		ptCreate->nDurability = min(ptCreate->nDurability, ptCreate->nMaxDurability);
		D2CommonStatsUnitSetValue(hNewItem, 72, ptCreate->nDurability);
		D2CommonStatsUnitSetValue(hNewItem, 73, ptCreate->nMaxDurability);
	}
	if (D2CommonITEMSGetType(hNewItem) == 7)
	{
		if (ptCreate->dwRecreate)
		{
			D2CommonITEMSSetNameBuffer(hNewItem, ptCreate->szName);
			D2CommonITEMSDataSetEarLevel(hNewItem, ptCreate->bEarLevel);
			D2CommonITEMSDataSetFlags(hNewItem, 32768, D2CommonITEMSMaskFlags(ptCreate->dwFlags, 32768));
		}
		else
		{
#line 1850
			D2ASSERT(ptCreate->hSpawner);
#line 1851
			D2ASSERT(UnitGetType(ptCreate->hSpawner) == UNIT_PLAYER);
			ptPlayerInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(ptCreate->hSpawner);
#line 1853
			D2ASSERT(ptPlayerInfo);
			D2CommonITEMSSetNameBuffer(hNewItem, ptPlayerInfo);
			D2CommonITEMSDataSetEarLevel(hNewItem, D2CommonStatsUnitGetValue(ptCreate->hSpawner, 12));
			hClient = SUnitGetClient(ptCreate->hSpawner, D2_THIS_FILE, __LINE__);
#line 1857
			D2ASSERT(hClient);
			D2CommonITEMSDataSetFlags(hNewItem, 32768, ClientTestFlags(hClient, 4));
		}
	}
	if (D2CommonITEMSMaskFlags(D2CommonITEMSDataGetFlags(hNewItem), 16777216))
	{
		if (ptCreate->dwRecreate)
			D2CommonITEMSSetNameBuffer(hNewItem, ptCreate->szName);
		else
		{
			ptPlayerInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(ptCreate->hSpawner);
#line 1871
			D2ASSERT(ptPlayerInfo);
			D2CommonITEMSSetNameBuffer(hNewItem, ptPlayerInfo);
		}
	}
	ITEMSStartRepair(ptGame, hNewItem);
	ITEMSStartReplenish(ptGame, hNewItem);
	return hNewItem;
}

UNIT *__fastcall ITEMSDropRandom(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, ITEMCREATE *ptCreateOut)
{
	ITEMCREATE tCreate;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	UNIT *hItem;
	int eLevelId;
	int nLevel, nItemIndex;
	DWORD i;

	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
#line 1929
	nLevel = D2CommonLvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
	if (nLevel > 1)
		nLevel--;
	if (nLevel >= 65)
		nLevel = 64;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	nItemIndex = ITEMSChooseItem(ptGame, ptSeed, nLevel, ITEMTYPE_ANY, FALSE, FALSE);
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

int __fastcall ITEMSChooseItem(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28)
{
	int nItemIndex;
	int nGoldChance, nArmorChance, nWeaponChance, nWeaponLimit;
	int &snGoldIndex = sgnGoldIndexB;

	if (!(sgbGoldIndexGuardB & 1))
	{
		sgbGoldIndexGuardB |= 1;
#line 1958
		snGoldIndex = D2CommonItemTblsFindItemIndexByCode(ITEMCODE_GOLD);
	}
	nItemIndex = snGoldIndex;
#line 311
	D2ASSERT(snGoldIndex != -1);
#line 314
	D2ASSERT(nItemIndex != 0);
#line 315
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
		nItemIndex = ITEMSChooseArmor(ptGame, ptSeed, nLevelId, nType, fNoRarity);
	else if (nWeaponChance < nWeaponLimit)
		nItemIndex = ITEMSChooseWeapon(ptGame, ptSeed, nLevelId, nType, fNoRarity);
	else if (nWeaponChance < 100)
		nItemIndex = ITEMSChooseOtherItem(ptGame, ptSeed, nLevelId, nType, fNoRarity, fType28);
	else
	{
#line 373
		D2ASSERT(0);
		nItemIndex = 0;
	}
	return nItemIndex;
}

UNIT *__fastcall ITEMSDropGold(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord)
{
	ITEMCREATE tCreate;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	UNIT *hItem;
	int eLevelId;
	int nLevel;
	DWORD i;

	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
#line 1977
	nLevel = D2CommonLvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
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
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	int eLevelId;
	int nLevel, nItemIndex;
	DWORD i;

	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
#line 2029
	nLevel = D2CommonLvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	nItemIndex = ITEMSChooseArmor(ptGame, ptSeed, nLevel, nType, fNoRarity);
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
		tCreate.dwMode = 3;
		tCreate.nX = tSpawn.nX;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		tCreate.dwRollFlags |= 64;
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	}
	return NULL;
}

UNIT *__fastcall ITEMSDropWeapon(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner)
{
	ITEMCREATE tCreate;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	int eLevelId;
	int nLevel, nItemIndex;
	DWORD i;

	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
#line 2075
	nLevel = D2CommonLvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	do
		nItemIndex = ITEMSChooseWeapon(ptGame, ptSeed, nLevel, nType, fNoRarity);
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
		tCreate.dwRollFlags |= 64;
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	}
	return NULL;
}

UNIT *__fastcall ITEMSDropOtherItem(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner)
{
	ITEMCREATE tCreate;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	int eLevelId;
	int nLevel, nItemIndex;
	BOOL fMonster;
	DWORD i;

#line 2129
	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
#line 2128
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	if (D2CommonDungeonRoomIsTown(hRoom))
		nLevel = 1;
	else
	{
		nLevel = D2CommonLvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
		if (nLevel > 1)
			nLevel--;
	}
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	fMonster = FALSE;
	if (hSpawner && UnitGetType(hSpawner) == UNIT_MONSTER)
		fMonster = TRUE;
	nItemIndex = ITEMSChooseOtherItem(ptGame, ptSeed, nLevel, nType, fNoRarity, fMonster);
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

#line 2177
	D2ASSERT(ptGame);
	ptSeed = &hUnit->tSeed;
	fMonster = FALSE;
	if (hUnit && UnitGetType(hUnit) == UNIT_MONSTER)
		fMonster = TRUE;
	*pnLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
	if (!UNIT7(hUnit)->dwDropItemCode)
	{
		nItemIndex = ITEMSChooseItem(ptGame, ptSeed, *pnLevel, nType, fNoRarity, fMonster);
		if (dwQuality == ITEMQUAL_MAGIC)
		{
			nTries = 0;
			ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(nItemIndex);
			while (!ptItemStats || !(ptItemStats->bitfield1 & 1))
			{
				if (nTries > 10)
					nItemIndex = ITEMSChooseWeapon(ptGame, &hUnit->tSeed, *pnLevel, nType, fNoRarity);
				else
					nItemIndex = ITEMSChooseItem(ptGame, &hUnit->tSeed, *pnLevel, nType, fNoRarity, fMonster);
				ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(nItemIndex);
				nTries++;
			}
		}
	}
	else
	{
		nItemIndex = D2CommonItemTblsFindItemIndexByCode(UNIT7(hUnit)->dwDropItemCode);
#line 2208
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

UNIT *__fastcall ITEMSCreate(UNIT *hSpawner, DWORD dwClassId, GAME *ptGame, DWORD dwMode, DWORD dwQuality, DWORD dwNoSockets, DWORD dwNoEthereal, int nLevel, BOOL fSeeds, DWORD dwSeed, DWORD dwItemSeed)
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
	tCreate.dwRollFlags |= (dwNoSockets ? 8 : 0) | (dwNoEthereal ? 2 : 0);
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
	D2CommonStatsUnitFreeStats(hUnit);
	EventUnitFree(ptGame, hUnit);
}

#line 2283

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
#line 2468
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

#line 2900

int __fastcall ITEMSGetUnitLevel(UNIT *hUnit, int eLevelId)
{
	GAME *ptGame;
	int nLevel;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		nLevel = D2CommonStatsUnitGetValue(hUnit, 12);
		if (nLevel <= 1)
			return 1;
		if (nLevel >= 99)
			return 99;
		return nLevel;
	}
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		nLevel = D2CommonStatsUnitGetBaseValue(hUnit, 12);
		if (nLevel <= 1)
			return 1;
		if (nLevel >= 99)
			return 99;
		return nLevel;
	}
	if (hUnit)
		eLevelId = D2CommonDungeonRoomGetLevelId(D2CommonUnitGetPathRoom(hUnit));
	else
	{
#line 2722
		D2ASSERT(eLevelId != LEVEL_ID_NONE);
	}
	ptGame = SUnitGetGame(hUnit);
	nLevel = D2CommonLvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
	if (nLevel <= 1)
		return 1;
	if (nLevel >= 99)
		return 99;
	return nLevel;
}

void __fastcall ITEMSWear(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	BOOL fArmor, fWeapon;
	DWORD dwChance;
	int nDurability, nMaxDurability, nQuantity;

	fArmor = D2CommonITEMSIsArmor(hItem);
	fWeapon = D2CommonITEMSIsWeapon(hItem);
	if (!fArmor && !fWeapon)
		return;
	if (!D2CommonITEMSTestTypeHasDurability(hItem))
		return;
	dwChance = 4;
	if (fArmor)
		dwChance = 10;
	else if (D2CommonITEMSGetTypeThrowable(hItem))
	{
		if (!ptGame->fExpansion)
			return;
		dwChance = 5;
	}
	if (D2CommonSeedRand(&hUnit->tSeed, 100) >= dwChance)
		return;
	nDurability = (DWORD)D2CommonStatsUnitGetValue(hItem, 72) - 1;
	if (nDurability > 0)
	{
		nMaxDurability = D2CommonStatsUnitCalcMaxDurability(hItem);
		if (nDurability >= nMaxDurability)
			nDurability = nMaxDurability;
		ITEMSStartRepair(ptGame, hItem);
		D2CommonStatsUnitSetValue(hItem, 72, nDurability);
#line 2773
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, 72, nDurability);
		return;
	}
#line 2776
	if (!fWeapon && !D2CommonITEMSDataTestFlags(hItem, 256))
	{
		ITEMSModeBreakItem(ptGame, hUnit, hItem);
		return;
	}
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
	{
		nQuantity = D2CommonStatsUnitGetValue(hItem, 70);
		if (nQuantity > 1)
		{
			nQuantity--;
			D2CommonStatsUnitSetValue(hItem, 70, nQuantity);
#line 2791
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, 70, nQuantity);
			nMaxDurability = D2CommonStatsUnitCalcMaxDurability(hItem);
			D2CommonStatsUnitSetValue(hItem, 72, nMaxDurability);
#line 2794
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, 72, nMaxDurability);
		}
		else
		{
			D2CommonStatsUnitSetValue(hItem, 72, 0);
#line 2799
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, 72, 0);
		}
		if ((int)D2CommonITEMSGetTypeMaxStack(hItem) > 0)
			ITEMSStartRepair(ptGame, hItem);
		return;
	}
	D2CommonStatsUnitSetValue(hItem, 72, 0);
#line 2809
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, 72, 0);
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
#line 2827
	if (D2CommonITEMSGetType(hItem) == 4)
#line 2786
		ptCreate->nQuantity = D2CommonStatsUnitGetValue(hItem, 14);
	else if (D2CommonITEMSGetTypeStackable(hItem))
	{
		nQuantity = D2CommonStatsUnitGetValue(hItem, 70);
#line 2840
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
#line 2854
	if (D2CommonITEMSGetType(hItem) == 7)
#line 2854
	{
		strcpy(ptCreate->szName, D2CommonITEMSGetNameBuffer(hItem));
		ptCreate->bEarLevel = D2CommonITEMSDataGetEarLevel(hItem);
	}
#line 2860
	else if (D2CommonITEMSDataTestFlags(hItem, 16777216))
		strcpy(ptCreate->szName, D2CommonITEMSGetNameBuffer(hItem));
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
			hGold = ITEMSCreate(hUnit, nGoldIndex, ptGame, 4, ITEMQUAL_NORMAL, 1, 1, 1, FALSE, 0, 0);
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
#line 2951
	D2ASSERT(ptItem);
	D2CommonUnitGetPosition(hUnit, &tPos);
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
	hRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
	if (!hRoom)
		return;
	hEar = ITEMSCreate(hUnit, nEarIndex, ptGame, 4, ITEMQUAL_NORMAL, 1, 1, 1, FALSE, 0, 0);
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
#line 2986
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
#line 3017
	D2ASSERT(hRoom);
	bAct = D2CommonGetActNum(D2CommonDungeonRoomGetLevelId(hRoom));
	ptGame = SUnitGetGame(hUnit);
	if (ptGame && ptGame->bDifficultyLevel > 0)
		bAct += 2;
	if (!(bAct < sgnItemsManaPotions)) {
		return sgadwItemsManaPotions[arrsize(sgadwItemsManaPotions) - 1]; }
	return sgadwItemsManaPotions[bAct];
}

UNIT *__fastcall ITEMSDuplicate(GAME *ptGame, UNIT *hItem, UNIT *hOwner, BOOL fSockets)
{
	BYTE abBuffer[1024];
	ITEMBRIEF tBrief;
	BYTE *pbData;
	GAMEROOM *hRoom;
	UNIT *hNewItem;
	UNIT *hNewItemItem;
	int nSize, nUsed, nSockets, i;
	int nResult;

	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hItem);
	pbData = abBuffer;
	nSize = D2CommonITEMSPackItem(hItem, abBuffer, sizeof(abBuffer), TRUE, TRUE, FALSE);
	D2CommonITEMSUnpackBrief(abBuffer, nSize, TRUE, &tBrief);
	hNewItem = ITEMSCreateFromBuffer(ptGame, hRoom, pbData, nSize, TRUE, &tBrief, &nUsed, 92);
	if (!hNewItem)
	{
#line 3066
		D2WARNMSG("Unable to create item");
		return NULL;
	}
	pbData += nUsed;
	nSize -= nUsed;
	D2CommonITEMSDataSetFlags(hNewItem, 524288, 1);
	D2CommonITEMSDataSetFlags(hNewItem, 8192, 0);
	if (fSockets && tBrief.nSockets)
	{
		nSockets = tBrief.nSockets;
		for (i = 0; i < nSockets; i++)
		{
			D2CommonITEMSUnpackBrief(pbData, nSize, TRUE, &tBrief);
			hNewItemItem = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize, TRUE, &tBrief, &nUsed, 92);
			if (!hNewItemItem)
			{
#line 3096
				D2WARNMSG("Unable to create item");
				return NULL;
			}
			pbData += nUsed;
			nSize -= nUsed;
			D2CommonUnitSetMode(hNewItemItem, 4);
			if (!ITEMSModeSocketGem(ptGame, hNewItem, hNewItemItem->dwId, hNewItem->dwId, &nResult, FALSE, TRUE, FALSE))
			{
#line 3107
				D2ASSERT(0);
			}
			D2CommonITEMSDataSetFlags(hNewItemItem, 524288, 1);
			D2CommonITEMSDataSetFlags(hNewItemItem, 8192, 0);
			D2CommonITEMSDataSetCmdFlags(hNewItemItem, 1, 0);
		}
	}
	ITEMSStartRepair(ptGame, hNewItem);
	ITEMSStartReplenish(ptGame, hNewItem);
	INVENTORYModeClearItemFlags(ptGame, hNewItem);
	D2CommonITEMSDataSetCmdFlags(hNewItem, 1, 0);
	return hNewItem;
}

void __fastcall ITEMSStartRepair(GAME *ptGame, UNIT *hItem)
{
	int nRate, nFrames, nFrame;

	nRate = D2CommonStatsUnitGetValue(hItem, 252);
	if (nRate)
	{
		nFrame = EventGetFirstFrame(ptGame, hItem, 3);
		if (!nFrame)
		{
			nFrames = 2500 / nRate + 1;
			nFrame = ptGame->nFrame + nFrames;
			EventAdd(ptGame, hItem, 3, nFrame);
		}
	}
}

void __fastcall ITEMSStartReplenish(GAME *ptGame, UNIT *hItem)
{
	int nRate, nFrames, nFrame;

	nRate = D2CommonStatsUnitGetValue(hItem, 253);
	if (nRate)
	{
		nFrame = EventGetFirstFrame(ptGame, hItem, 3);
		if (!nFrame)
		{
			nFrames = 2500 / nRate + 1;
			nFrame = ptGame->nFrame + nFrames;
			EventAdd(ptGame, hItem, 3, nFrame);
		}
	}
}

static inline void ITEMSTreasurePush(TREASURECLASSSTACK *ptStack, TREASURECLASSREC *ptTC)
{
	ptStack->ptTC = ptTC;
	ptStack->nPicks = ABS(ptTC->nPicks);
	ptStack->nPicks = max(ptStack->nPicks, 1);
}

static inline int ITEMSTreasurePlayers(GAME *ptGame, UNIT *hKiller)
{
	UNIT *hPlayer;
	int nPlayers;

	hPlayer = hKiller;
	if (hPlayer && UnitGetType(hPlayer) != UNIT_PLAYER)
		hPlayer = AiGetOwner(hKiller);
	nPlayers = 1;
	if (hPlayer && UnitGetType(hPlayer) == UNIT_PLAYER)
		nPlayers = PartyCountLivingInLevel(ptGame, hPlayer);
	nPlayers = max(nPlayers, 1);
	return min(nPlayers, 8);
}

static inline int ITEMSTreasureNoDrop(GAME *ptGame, UNIT *hKiller, int nNoDrop, int nTotal)
{
	double dChance, dNoDrop;
	int nPlayers, i;

	nPlayers = ITEMSTreasurePlayers(ptGame, hKiller);
	nPlayers += (PlayerCountAlive(ptGame) - nPlayers) / 2;
	if (nPlayers <= 1)
		return nNoDrop;
	dChance = (double)nNoDrop / (double)(nNoDrop + nTotal);
	dNoDrop = dChance;
	for (i = 1; i < nPlayers; i++)
		dNoDrop *= dChance;
	dNoDrop = 1.0 - dNoDrop;
	if (dNoDrop != 0.0)
		return (int)((1.0 - dNoDrop) * nTotal / dNoDrop);
	return 0;
}

static inline int ITEMSGetFindStat(UNIT *hUnit, int nStat)
{
	UNIT *hOwner;
	int nValue;

	if (!hUnit)
		return 0;
	switch ((int)UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		nValue = D2CommonStatsGetTotalValue(hUnit, nStat);
		hOwner = AiGetOwner(hUnit);
		if (hOwner)
			nValue += D2CommonStatsGetTotalValue(hOwner, nStat);
		return nValue;
	}
	return 0;
}

static inline int ITEMSFindDiminished(int nFind, int nScale)
{
	if (nFind <= 110)
		return nFind;
	return (nFind - 100) * nScale / (nFind - 100 + nScale) + 100;
}

static inline DWORD ITEMSRollTreasureQuality(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, int nItem, int nLevel, TREASUREQUALITY *ptQuality)
{
	ITEMSTXT *ptItemStats;
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	ITEMRATIOTXT *ptRatio;
	int eType, nFind, nChance, nDiv;
	BOOL fFind;

	fFind = FALSE;
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(nItem);
	if (!ptItemStats)
		return 0;
	ptItemTypesTbl = (ITEMTYPESTATSTBLDESC *)D2CommonItemTblsGetItemTypeDesc();
	eType = D2CommonITEMSGetTypeNoCheck(nItem);
#line 3304
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	if (ptItemTypesTbl->ptItemTypeStats[eType].normal)
		return ITEMQUAL_NORMAL;
	if (ptItemStats->unique)
		return ITEMQUAL_UNIQUE;
	if (ptItemTypesTbl->ptItemTypeStats[eType].magic && ptItemStats->quest)
		return ITEMQUAL_UNIQUE;
	ptRatio = (ITEMRATIOTXT *)((DWORD (__stdcall *)(DWORD, BYTE, DWORD))D2CommonItemTblsGetItemRatioRaw)(nItem, ptGame->bDifficultyLevel, 100);
#line 3314
	D2ASSERT(ptRatio);
	nLevel -= ptItemStats->level;
	nFind = ITEMSGetFindStat(hKiller, 80);
	if (nFind >= -100)
	{
		if (nFind)
			fFind = TRUE;
		nFind += 100;
		if (ptItemTypesTbl->ptItemTypeStats[eType].rare)
		{
			nChance = (ptRatio->Unique - nLevel / ptRatio->UniqueDivisor) * 128;
			nChance -= ptQuality->aw[3] * nChance / 1024;
			if (fFind)
			{
				nDiv = ITEMSFindDiminished(nFind, 250);
				if (nDiv)
					nChance = nChance * 100 / nDiv;
			}
			if (nChance <= 0)
				return ITEMQUAL_UNIQUE;
			if (D2CommonSeedRand(&hUnit->tSeed, nChance) < 128)
				return ITEMQUAL_UNIQUE;
			nChance = (ptRatio->Set - nLevel / ptRatio->SetDivisor) * 128;
			nChance -= ptQuality->aw[2] * nChance / 1024;
			if (fFind)
			{
				nDiv = ITEMSFindDiminished(nFind, 500);
				if (nDiv)
					nChance = nChance * 100 / nDiv;
			}
			if (nChance <= 0)
				return ITEMQUAL_SET;
			if (D2CommonSeedRand(&hUnit->tSeed, nChance) < 128)
				return ITEMQUAL_SET;
			nChance = (ptRatio->Rare - nLevel / ptRatio->RareDivisor) * 128;
			nChance -= ptQuality->aw[1] * nChance / 1024;
			if (fFind)
			{
				nDiv = ITEMSFindDiminished(nFind, 600);
				if (nDiv)
					nChance = nChance * 100 / nDiv;
			}
			if (nChance <= 0)
				return ITEMQUAL_RARE;
			if (D2CommonSeedRand(&hUnit->tSeed, nChance) < 128)
				return ITEMQUAL_RARE;
		}
		if (ptItemTypesTbl->ptItemTypeStats[eType].magic)
			return ITEMQUAL_MAGIC;
		nChance = (ptRatio->Magic - nLevel / ptRatio->MagicDivisor) * 128;
		nChance -= ptQuality->aw[0] * nChance / 1024;
		if (fFind)
			nChance = nChance * 100 / nFind;
		if (nChance <= 0)
			return ITEMQUAL_MAGIC;
		if (D2CommonSeedRand(&hUnit->tSeed, nChance) < 128)
			return ITEMQUAL_MAGIC;
	}
	nChance = (ptRatio->HiQuality - nLevel / ptRatio->HiQualityDivisor) * 128;
	if (nChance <= 0)
		return ITEMQUAL_HIQUALITY;
	if (D2CommonSeedRand(&hUnit->tSeed, nChance) < 128)
		return ITEMQUAL_HIQUALITY;
	nChance = (ptRatio->Normal - nLevel / ptRatio->NormalDivisor) * 128;
	if (nChance <= 0)
		return ITEMQUAL_NORMAL;
	if (D2CommonSeedRand(&hUnit->tSeed, nChance) < 128)
		return ITEMQUAL_NORMAL;
	return ITEMQUAL_LOW;
}

void __fastcall ITEMSDropTreasureClass(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, TREASURECLASSREC *ptTC, DWORD dwQuality, int nLevel, BOOL fAlways, UNIT **ptItems, int *pnItems, int nMaxItems)
{
	TREASURECLASSSTACK atStack[MAX_TREASURECLASS_STACK];
	TREASURECLASSREC *ptNewTC;
	ITEMCREATE tCreate;
	COLPOINT tPos, tSpawn;
	GAMEROOM *hSpawnRoom;
	ITEMSTXT *ptItemStats;
	UNIT *hItem, *hOwner;
	BOOL fExpansion;
	DWORD dwItemQuality;
	int nItems, nTCStackTop, nOldTop, nPicks, nLeft, nLow, nHigh, nTotal, nNoDrop, nRoll, nNode, nItem, nGold;
	DWORD i;
	int nEntries;
	int nFixed;
	DWORD dwRolled;
	int nRange;
	int nQuestTries;
	DWORD dwFileIndex, dwRollFlags;

	fExpansion = ptGame->fExpansion;
	nQuestTries = 0;
#line 3465
	D2ASSERT(ptTC);
	if (!pnItems)
		pnItems = &nItems;
	*pnItems = 0;
	if (!ptItems && nMaxItems <= 0)
		nMaxItems = 6;
#line 3475
	D2ASSERT(!ptItems || nMaxItems);
	atStack[0].ptTC = ptTC;
	atStack[0].nPicks = ABS(ptTC->nPicks);
	atStack[0].nPicks = max(atStack[0].nPicks, 1);
	atStack[0].tQuality = ptTC->tQuality;
	nTCStackTop = 1;
	do
	{
		nTCStackTop--;
		if (!atStack[nTCStackTop].ptTC)
			continue;
		if (!(fExpansion ? atStack[nTCStackTop].ptTC->nTotal : atStack[nTCStackTop].ptTC->nClassicTotal))
			continue;
		for (;;)
		{
			nPicks = atStack[nTCStackTop].nPicks;
			if (!nPicks)
				break;
			ptTC = atStack[nTCStackTop].ptTC;
			nTotal = fExpansion ? ptTC->nTotal : ptTC->nClassicTotal;
			if (!nTotal)
				break;
			if (ptTC->nPicks >= 0)
			{
				nRange = nTotal;
				nNoDrop = ptTC->nNoDrop;
				if (nNoDrop)
					nNoDrop = ITEMSTreasureNoDrop(ptGame, hKiller, nNoDrop, nTotal);
				if (!fAlways)
					nRange += nNoDrop;
				nRoll = D2CommonSeedRand(&hUnit->tSeed, nRange);
				if (!fAlways)
				{
					if (nRoll < nNoDrop)
					{
						atStack[nTCStackTop].nPicks = nPicks - 1;
						continue;
					}
					nRoll -= nNoDrop;
				}
			}
			else
			{
				nFixed = ABS(ptTC->nPicks);
				nRoll = nFixed - nPicks;
				if (nRoll >= nTotal)
					break;
			}
			nLeft = nPicks - 1;
			atStack[nTCStackTop].nPicks = nLeft;
			if (fExpansion)
			{
				nLow = 0;
				nEntries = ptTC->nNumEntries;
				nHigh = ptTC->nNumEntries;
				while (nLow < nHigh)
				{
					nNode = nLow + (nHigh - nLow) / 2;
					if (nRoll > ptTC->ptEntries[nNode].nProb)
						nLow = nNode + 1;
					else if (nRoll < ptTC->ptEntries[nNode].nProb)
						nHigh = nNode;
					else
						break;
				}
				if (nLow >= nHigh)
					nNode = max(0, nLow - 1);
			}
			else
			{
				nEntries = ptTC->nNumEntries;
				for (nNode = 0; nNode < ptTC->nNumEntries; nNode++)
				{
					if (!ptTC->ptEntries[nNode].bExpansion && (nNode >= ptTC->nNumEntries - 1 || ptTC->ptEntries[nNode + 1].nClassicProb > nRoll))
						break;
				}
			}
			if (nNode >= nEntries)
				continue;
			if (ptTC->ptEntries[nNode].bTreasureClass)
			{
				ptNewTC = (TREASURECLASSREC *)D2CommonMonsterTblsGetTreasureClassRec(ptTC->ptEntries[nNode].nIndex);
				nOldTop = nTCStackTop;
				if (nLeft > 0)
					nTCStackTop++;
#line 3630
				D2ASSERT(nTCStackTop < MAX_TREASURECLASS_STACK);
				atStack[nTCStackTop].ptTC = ptNewTC;
				atStack[nTCStackTop].nPicks = ABS(ptNewTC->nPicks);
				atStack[nTCStackTop].nPicks = max(atStack[nTCStackTop].nPicks, 1);
				for (int j = 0; j < 6; j++)
				{
					if (!atStack[nOldTop].tQuality.aw[j])
						atStack[nTCStackTop].tQuality.aw[j] = ptNewTC->tQuality.aw[j];
					else if (ptNewTC->tQuality.aw[j] > atStack[nOldTop].tQuality.aw[j])
						atStack[nTCStackTop].tQuality.aw[j] = ptNewTC->tQuality.aw[j];
					else
						atStack[nTCStackTop].tQuality.aw[j] = atStack[nOldTop].tQuality.aw[j];
				}
				continue;
			}
			nItem = ptTC->ptEntries[nNode].nIndex;
			if (nItem < 0)
				continue;
			if (!fExpansion)
			{
				ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(nItem);
				if (!ptItemStats)
					continue;
				if (ptItemStats->wVersion >= 100)
					continue;
				for (int j = 0; j < 6; j++)
				{
					if (ptTC->ptEntries[nNode].awQuality[j] > atStack[nTCStackTop].tQuality.aw[j])
						atStack[nTCStackTop].tQuality.aw[j] = ptTC->ptEntries[nNode].awQuality[j];
				}
			}
			dwFileIndex = 0;
			if (ptTC->ptEntries[nNode].bUnique)
			{
				dwItemQuality = ITEMQUAL_UNIQUE;
				dwFileIndex = ptTC->ptEntries[nNode].wSpecial + 1;
			}
			else if (ptTC->ptEntries[nNode].bSet)
			{
				dwItemQuality = ITEMQUAL_SET;
				dwFileIndex = ptTC->ptEntries[nNode].wSpecial + 1;
			}
			else if (dwQuality)
				dwItemQuality = dwQuality;
			else
			{
				dwRolled = ITEMSRollTreasureQuality(ptGame, hUnit, hKiller, nItem, nLevel, &atStack[nTCStackTop].tQuality);
				dwItemQuality = dwRolled;
			}
			dwRollFlags = 0;
			if (atStack[nTCStackTop].tQuality.aw[4] > 0 && (D2CommonSeedNext(&hUnit->tSeed) & 1023) < atStack[nTCStackTop].tQuality.aw[4])
				dwRollFlags = 4;
			if (atStack[nTCStackTop].tQuality.aw[5] > 0 && (D2CommonSeedNext(&hUnit->tSeed) & 1023) < atStack[nTCStackTop].tQuality.aw[5])
				dwRollFlags |= 16;
			if (!ptGame->fExpansion && D2CommonITEMSGetTypeThrowableNoCheck(nItem))
			{
				if (nQuestTries++ < 10)
				{
					atStack[nTCStackTop].nPicks++;
					continue;
				}
				nItem = D2CommonItemTblsFindItemIndexByCode(' dsl');
			}
			if (nItem < 0)
				continue;
			D2CommonUnitGetPosition(hUnit, &tPos);
			hSpawnRoom = ITEMSFindDropSpot((GAMEROOM *)D2CommonUnitGetPathRoom(hUnit), &tPos, &tSpawn, 1);
			if (!hSpawnRoom)
				continue;
			for (i = 0; i < sizeof(ITEMCREATE) / sizeof(DWORD); i++)
				((DWORD *)&tCreate)[i] = 0;
			tCreate.hSpawner = hUnit;
			tCreate.ptSeed = NULL;
			tCreate.wVersion = ptGame->wField50New;
			tCreate.ptGame = ptGame;
			tCreate.dwClassId = nItem;
			tCreate.dwMode = 3;
			tCreate.nX = tSpawn.nX;
			tCreate.nY = tSpawn.nY;
			tCreate.hRoom = hSpawnRoom;
			tCreate.wCreateFlags = 1;
			tCreate.dwQuality = dwItemQuality;
			tCreate.nLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
			tCreate.dwFileIndex = dwFileIndex;
			if (UnitGetType(hUnit) == UNIT_MONSTER && hUnit->dwClassId == 391)
				tCreate.dwRollFlags = 1;
			tCreate.dwRollFlags |= dwRollFlags;
			hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
			if (!hItem)
				continue;
			if (D2CommonITEMSIsA(hItem, 4) && ptTC->ptEntries[nNode].wSpecial)
				UnitStatSet(hItem, 14, (int)(D2CommonStatsUnitGetValue(hItem, 14) * ptTC->ptEntries[nNode].wSpecial) >> 8);
			if (ptItems)
				ptItems[*pnItems] = hItem;
			(*pnItems)++;
			if (*pnItems >= nMaxItems)
				return;
			if (hKiller && D2CommonITEMSGetType(hItem) == 4)
			{
				nGold = D2CommonStatsGetTotalValue(hKiller, 79) + 100;
				hOwner = AiGetOwner(hKiller);
				if (hOwner)
					nGold += D2CommonStatsGetTotalValue(hOwner, 79);
				UnitStatSet(hItem, 14, (int)(D2CommonStatsUnitGetValue(hItem, 14) * nGold) / 100);
			}
		}
	} while (nTCStackTop);
}

void __fastcall ITEMSDropTreasureClassIndex(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, int nTC, DWORD dwQuality, int nLevel, BOOL fAlways, UNIT **ptItems, int *pnItems, int nMaxItems)
{
	TREASURECLASSREC *ptTC;

	ptTC = (TREASURECLASSREC *)D2CommonMonsterTblsGetTreasureClassRec(nTC);
	if (ptTC)
		ITEMSDropTreasureClass(ptGame, hUnit, hKiller, ptTC, dwQuality, nLevel, fAlways, ptItems, pnItems, nMaxItems);
}
