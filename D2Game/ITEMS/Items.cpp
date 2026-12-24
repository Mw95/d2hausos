/* The statement logic of the functions that choose, make, drop, find and wear items, the treasure class functions and the functions up to ITEMSRemoveRuneWord, ITEMSApplyQuality, ITEMSDropTreasureClass, ITEMSInitStats, ITEMSTreasurePlayers, ITEMSMakeNormalClassic, ITEMSFindDiminished, ITEMSGetItemTypeRow, ITEMSRollTreasureQuality, ITEMSRemoveExpired and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\ITEMS\\Items.cpp"
#define SEEDROLL_BODY_LATE
#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../GAME/Event.h"
#include "../INVENTORY/InvMode.h"
#include "ItemMode.h"
#include "Items.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "../PLAYER/PlrModes.h"
#include "../AI/AiGeneral.h"
#include "UnitStat.h"
#include "../PLAYER/Player.h"
#include "../MONSTER/MonsterRead.h"
static int __fastcall ITEMSChooseItem(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28);

#define MAX_CHOOSE_LIST		1024
#define BASE_GOLD_RAND		65
#define NUM_ITEMSETS		18

#define ITEMTYPE_ANY		-1
#define ITEMCODE_GOLD		543452263
#define ITEMCODE_EAR		544366949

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

struct TREASUREQUALITY
{
 	WORD		aw[6];
};
typedef struct TREASUREQUALITY TREASUREQUALITY;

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

static BYTE sgbGoldIndexGuardB;
static int sgnGoldIndexB;

static ITEMSUNIQUECHOICE sgatItemsUniqueChoices[MAX_UNIQUE_ITEMS] = { 0 };
static int sgnItemsGoldIndex = 0;

static DWORD sgadwItemsHealingPotions[] = { 540110952, 540176488, 540242024, 540307560 };
static DWORD sgnItemsHealingPotions = arrsize(sgadwItemsHealingPotions);
static DWORD sgadwItemsManaPotions[] = { 540110957, 540176493, 540242029, 540307565 };
static DWORD sgnItemsManaPotions = arrsize(sgadwItemsManaPotions);
static const DWORD sgadwItemsQualities[6] = { ITEMQUAL_UNIQUE, ITEMQUAL_RARE, ITEMQUAL_SET, ITEMQUAL_MAGIC, ITEMQUAL_HIQUALITY, ITEMQUAL_NORMAL };
extern const int gnItemsQualities = arrsize(sgadwItemsQualities);
extern const int PLACEHOLDER_UnreferencedData_6fd2ae74[10] = { 100, 100, 50, 33, 25, 20, 16, 14, 12, 9 }; /* STAND-IN: dead data: 1.10 has these ten ints at 0x6fd27e34 (1.07: 0x6fd2ae74) and nothing refers to them; what they are is not known */

static __inline int ITEMSGetNumItems()
{
	ITEMSTATSDATATBLDESC *ptDesc;

	ptDesc = ItemTblsGetItemStatsDesc();
	if (ptDesc == NULL)
		return 0;
	return ptDesc->nSize;
}

__inline UNIQUEITEMSTXT *__fastcall ITEMSGetUniqueRow(int nIndex)
{
	UNIQUEITEMSTXT *ptRow;

	if (nIndex >= 0 && nIndex < sgptDataTables->nNumUniqueItems)
		ptRow = &sgptDataTables->ptUniqueItemsTxt[nIndex];
	else
		ptRow = NULL;
	return ptRow;
}

__inline void ITEMSChooseListAdd(int *pnCount, ITEMCHOOSENODE *ptChooseList, int nIndex, void *ptStat)
{
	if (*pnCount >= MAX_CHOOSE_LIST - 1)
		return;
	ptChooseList[*pnCount].ptStat = ptStat;
	ptChooseList[*pnCount].nIndex = nIndex;
	(*pnCount)++;
}

static ITEMCHOOSENODE *ITEMSChooseListAt(ITEMCHOOSENODE *ptChooseList, int nCount, int nFindIndex)
{
	if (nFindIndex > nCount)
		return NULL;
	return &ptChooseList[nFindIndex];
}

static inline ITEMCHOOSENODE *ITEMSChooseListPick(D2SEED *ptSeed, ITEMCHOOSENODE *ptChooseList, int nCount)
{
	return ITEMSChooseListAt(ptChooseList, nCount, SeedRoll(ptSeed, nCount));
}

void __fastcall ITEMSInitUnit(UNIT *hItem, GAME *ptGame, DWORD dwUnitId, DWORD dwUnused)
{
	ITEMSTXT *ptItemStats;

	if (hItem != NULL)
	{
		hItem->dwId = dwUnitId;
		hItem->dwFlags0 = (hItem->dwFlags0 & ~8) | 2;
	}
	ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 1);
	StatsUnitAllocStats(hItem, 0, NULL, NULL);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats->quest)
		QuestsAttachUnit(ptGame, hItem, ptItemStats->quest - 1);
	EventUnitInit(ptGame, hItem);
}

GAMEROOM *__fastcall ITEMSFindDropSpot(GAMEROOM *hRoom, COLPOINT *ptCoord, COLPOINT *ptSpawn, int nSize)
{
	int nX, nY;

	nX = ptCoord->nX + 2;
	nY = ptCoord->nY + 3;
	if (RoomFindAt(hRoom, nX, nY))
	{
		ptSpawn->nX = nX;
		ptSpawn->nY = nY;
	}
	else
	{
		ptSpawn->nX = ptCoord->nX;
		ptSpawn->nY = ptCoord->nY;
	}
	return CollisnFindSpawnPointField(hRoom, ptSpawn, ptCoord, nSize, 15873, 2049, 1);
}

static inline BOOL ITEMSCanSpawn(D2SEED *ptSeed, ITEMSTXT *ptStat, int nLevelId, int nType, BOOL fNoRarity)
{
	BYTE bAct;
	int nChance;

	if (nLevelId <= 0)
		nLevelId = 1;
	if (ptStat->spawnable <= 0 || ptStat->quest || ptStat->level > nLevelId)
		return FALSE;
	if (!fNoRarity)
	{
		bAct = DrlgGetActNum(nLevelId);
		nChance = ptStat->rarity - bAct;
		if (nChance > 0 && SeedRoll(ptSeed, nChance))
			return FALSE;
	}
	if (nType != ITEMTYPE_ANY && ptStat->type != nType)
		return FALSE;
	return TRUE;
}

int __fastcall ITEMSChooseArmor(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	int nBase, nNum, nCount, i;

	ptDesc = ItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptArmorStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = ptDesc->ptMiscStart - ptItemStats;
	nCount = 0;
	if (ptItemStats == NULL)
		return -1;
	for (i = 0; i < nNum; i++)
	{
		if (ITEMSCanSpawn(ptSeed, &ptItemStats[i], nLevelId, nType, fNoRarity) && (ptGame->fExpansion || ptItemStats[i].version < 100))
			ITEMSChooseListAdd(&nCount, atChooseList, nBase + i, &ptItemStats[i]);
	}
	ptChooseNode = ITEMSChooseListPick(ptSeed, atChooseList, nCount);
	if (ptChooseNode == NULL)
		return -1;
	return ptChooseNode->nIndex;
}

int __fastcall ITEMSChooseWeapon(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	int nBase, nNum, nCount, i;

	ptDesc = ItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptWeaponsStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = ptDesc->ptArmorStart - ptItemStats;
	nCount = 0;
	if (ptItemStats == NULL)
		return -1;
	for (i = 0; i < nNum; i++)
	{
		if (ITEMSCanSpawn(ptSeed, &ptItemStats[i], nLevelId, nType, fNoRarity) && (ptGame->fExpansion || ptItemStats[i].version < 100))
			ITEMSChooseListAdd(&nCount, atChooseList, nBase + i, &ptItemStats[i]);
	}
	ptChooseNode = ITEMSChooseListPick(ptSeed, atChooseList, nCount);
	if (ptChooseNode == NULL)
		return -1;
	return ptChooseNode->nIndex;
}

int __fastcall ITEMSChooseOtherItem(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	int nBase, nNum, nCount, i;

	ptDesc = ItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptMiscStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = &ptDesc->ptItemStats[ptDesc->nSize] - ptItemStats;
	nCount = 0;
	if (ptItemStats == NULL)
		return -1;
	for (i = 0; i < nNum; i++)
	{
		if ((fType28 || ptItemStats[i].type != 40) && ITEMSCanSpawn(ptSeed, &ptItemStats[i], nLevelId, nType, fNoRarity) && (ptGame->fExpansion || ptItemStats[i].version < 100))
			ITEMSChooseListAdd(&nCount, atChooseList, nBase + i, &ptItemStats[i]);
	}
	ptChooseNode = ITEMSChooseListPick(ptSeed, atChooseList, nCount);
	if (ptChooseNode == NULL)
		return -1;
	return ptChooseNode->nIndex;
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
WORD __fastcall ITEMSChooseRareAffix(UNIT *hItem, BOOL fPrefix);
static BOOL __fastcall ITEMSMakeCharm(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate);

static BOOL __fastcall ITEMSIsUniqueInGame(GAME *ptGame, int nClass)
{
	if (ptGame == NULL)
		return FALSE;
	if (nClass < 0 || nClass > MAX_UNIQUE_ITEMS)
		return TRUE;
	return ptGame->adwUniqueItems[nClass >> 5] & gdwBitMasks[nClass & 31];
}

static BOOL __fastcall ITEMSAddUniqueToGame(GAME *ptGame, UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	UNIQUEITEMSTXT *ptUnique;
	int nIndex;

	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats != NULL)
	{
		nIndex = ITEMSDataGetUniqueOrSetRow(hItem);
		ptUnique = ITEMSGetUniqueRow(nIndex);
		if (ptUnique != NULL)
		{
			if (ptUnique->abFlags[0] & gdwBitMasks[UNIQUEITEMSTXT_FLAG_nolimit])
				return TRUE;
			if ((ptItemStats->quest || ITEMSDataGetModType(hItem) != ITEMQUAL_UNIQUE || !ITEMSIsUniqueInGame(ptGame, ITEMSDataGetUniqueOrSetRow(hItem))) && nIndex <= MAX_UNIQUE_ITEMS)
			{
				ptGame->adwUniqueItems[nIndex >> 5] |= gdwBitMasks[nIndex & 31];
				return TRUE;
			}
		}
	}
	return FALSE;
}

static BOOL __fastcall ITEMSMakeMagic(UNIT **phItem, ITEMCREATE *ptCreate)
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
		ITEMSDataSetMagicPrefixAt(*phItem, wPrefix, 0);
		if (!wPrefix)
			fForceSuffix = TRUE;
	}
	if (fForceSuffix || ptCreate->anSuffix[0] >= 0)
	{
		if (ptCreate->anSuffix[0] > 0)
			fForceSuffix = TRUE;
		wSuffix = ITEMSChooseNormalMagicAffix(*phItem, TRUE, fForceSuffix, TRUE, FALSE, ptCreate->anSuffix[0]);
		ITEMSDataSetMagicSuffixAt(*phItem, wSuffix, 0);
	}
	if (!wPrefix && !wSuffix)
		return FALSE;
	ITEMSDataSetFlags(*phItem, ITEMFLAG_IDENTIFIED, 0);
	ITEMSAddRandomSkillStats(*phItem, ptCreate);
	return TRUE;
}

static void __fastcall ITEMSAddSockets(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	int nSockets, nChance, nAdd;

	if ((int)ITEMSDataGetModType(hItem) < ITEMQUAL_NORMAL)
		return;
	if (!ITEMSGetTypeHasInv(hItem) || ITEMSGetTypeStackable(hItem) || !ITEMSGetTypeGemSockets(hItem))
		return;
	nSockets = ITEMSGetTypeGemSockets(hItem);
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
	if (ITEMSDataGetVersion(hItem) < 100 && ITEMSIsA(hItem, ITEMTYPE_BODYARMOR))
		return;
	nChance = SeedRoll(ITEMSGetItemSeed(hItem), 100);
	if (ptCreate->dwRollFlags & 8)
		return;
	if (ptCreate->dwRollFlags & 16)
		nChance = 0;
	if ((ptCreate->dwFlags & 2048) || nChance < 33)
	{
		ITEMSDataSetFlags(hItem, ITEMFLAG_SOCKETED, 1);
		if (ITEMSDataGetVersion(hItem) >= 1)
			nAdd = ITEMSGetItemSeedValue(hItem) % nSockets + 1;
		else
		{
			if (nSockets > 3)
				nSockets = 3;
			if (ITEMSIsA(hItem, ITEMTYPE_HELM) && nSockets > 2)
				nSockets = 2;
			nAdd = nSockets;
		}
		ITEMSAddGemSockets(hItem, nAdd);
	}
}

static void __fastcall ITEMSRollEthereal(UNIT *hItem, ITEMCREATE *ptCreate)
{
	BOOL fEthereal;
	int nDurability;

	if (ptCreate->dwRollFlags & 2)
		return;
	if (!ITEMSIsA(hItem, ITEMTYPE_WEAPON) && !ITEMSIsA(hItem, ITEMTYPE_ARMOR))
		return;
	if (!ITEMSTestTypeHasDurability(hItem))
		return;
	switch (ITEMSDataGetModType(hItem))
	{
	case ITEMQUAL_LOW:
	case ITEMQUAL_SET:
		return;
	}
	if (ITEMSGetTypeQuest(hItem))
		return;
	fEthereal = FALSE;
	if (SeedRoll(ITEMSGetItemSeed(hItem), 100) < 5)
		fEthereal = TRUE;
	if (ptCreate->dwFlags & 4194304)
		fEthereal = TRUE;
	if ((ptCreate->dwRollFlags & 4) || fEthereal)
	{
		ITEMSModsCalcEtherealMods(hItem);
		if (ITEMSTestTypeHasDurability(hItem))
		{
			nDurability = StatsUnitGetBaseValue(hItem, STATS_MAXDURABILITY, 0) / 2 + 1;
			StatsUnitSetValue(hItem, STATS_MAXDURABILITY, nDurability, 0);
			nDurability = StatsUnitGetValue(hItem, STATS_MAXDURABILITY, 0);
			StatsUnitSetValue(hItem, STATS_DURABILITY, nDurability, 0);
		}
	}
}

static __inline void __fastcall ITEMSMakeNormalClassic(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	int nFileIdx;

	switch (ITEMSGetType(hItem))
	{
	case 13:
		ITEMSMakeCharm(ptGame, hItem, ptCreate);
		return;
	case 40:
		nFileIdx = ptCreate->dwFileIndex;
		if (ptCreate->hSpawner)
			nFileIdx = UnitGetClass(ptCreate->hSpawner);
		ITEMSDataSetUniqueOrSetRow(hItem, nFileIdx);
		return;
	case 7:
		nFileIdx = ptCreate->dwFileIndex;
		if (ptCreate->hSpawner)
			nFileIdx = UnitGetClass(ptCreate->hSpawner);
		ITEMSDataSetUniqueOrSetRow(hItem, nFileIdx);
		ITEMSDataSetFlags(hItem, ITEMFLAG_EAR, 1);
		return;
	case 22:
		ITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, TRUE), 0);
		return;
	case 18:
		ITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, FALSE), 0);
		return;
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	ITEMSAddSockets(ptGame, hItem, ptCreate);
}

static __inline void ITEMSCodeToString(char *psz, DWORD dwCode)
{
	BYTE *pb;

	pb = (BYTE *)&dwCode;
	psz[0] = pb[0] == ' ' ? 0 : pb[0];
	psz[1] = pb[1] == ' ' ? 0 : pb[1];
	psz[2] = pb[2] == ' ' ? 0 : pb[2];
	psz[3] = 0;
}

static BOOL __fastcall ITEMSMakeCharm(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	BOOL fNeedSuffix;
	WORD wPrefix, wSuffix;

	fNeedSuffix = FALSE;
	wPrefix = 0;
	wSuffix = 0;
	if (ptCreate->anPrefix[0] > 0)
	{
		wPrefix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE, ptCreate->anPrefix[0]);
		ITEMSDataSetMagicPrefixAt(hItem, wPrefix, 0);
	}
	else if (ptCreate->anSuffix[0] <= 0)
	{
		wSuffix = ITEMSChooseNormalMagicAffix(hItem, TRUE, FALSE, TRUE, TRUE, ptCreate->anSuffix[0]);
		ITEMSDataSetMagicPrefixAt(hItem, wSuffix, 0);
		if (!wSuffix)
			fNeedSuffix = TRUE;
	}
	if (ptCreate->anSuffix[0] > 0)
	{
		wSuffix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE, ptCreate->anSuffix[0]);
		ITEMSDataSetMagicSuffixAt(hItem, wSuffix, 0);
	}
	else if (ptCreate->anPrefix[0] <= 0)
	{
		wPrefix = ITEMSChooseNormalMagicAffix(hItem, TRUE, fNeedSuffix, TRUE, FALSE, ptCreate->anPrefix[0]);
		ITEMSDataSetMagicSuffixAt(hItem, wPrefix, 0);
	}
	if (!wPrefix && !wSuffix)
	{
		char szCode[4];

		ITEMSCodeToString(szCode, ITEMSGetTypeCode(hItem));
		ErrorManagerLog("Couldn't assign random magic modifiers to charm (code:%s, level:%d)\n", szCode, ITEMSGetTypeLevel(hItem));
	}
#line 876
	D2ASSERT(wPrefix != 0 || wSuffix != 0);
	ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 0);
	return TRUE;
}

static __inline void __fastcall ITEMSMakeNormalEx(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	int nFileIdx;

	if (ITEMSIsA(hItem, ITEMTYPE_CHARM))
		ITEMSMakeCharm(ptGame, hItem, ptCreate);
	if (ITEMSIsA(hItem, ITEMTYPE_BODYPART))
	{
		nFileIdx = ptCreate->dwFileIndex;
		if (ptCreate->hSpawner)
			nFileIdx = UnitGetClass(ptCreate->hSpawner);
		ITEMSDataSetUniqueOrSetRow(hItem, nFileIdx);
	}
	if (ITEMSIsA(hItem, ITEMTYPE_EAR))
	{
		nFileIdx = ptCreate->dwFileIndex;
		if (ptCreate->hSpawner)
			nFileIdx = UnitGetClass(ptCreate->hSpawner);
		ITEMSDataSetUniqueOrSetRow(hItem, nFileIdx);
		ITEMSDataSetFlags(hItem, ITEMFLAG_EAR, 1);
	}
	if (ITEMSIsA(hItem, ITEMTYPE_SCROLL))
		ITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, TRUE), 0);
	if (ITEMSIsA(hItem, ITEMTYPE_TOME))
		ITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, FALSE), 0);
	ITEMSAddRandomSkillStats(hItem, ptCreate);
}

static void __fastcall ITEMSMakeNormal(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (!ITEMSDataGetVersion(hItem))
		ITEMSMakeNormalClassic(ptGame, hItem, ptCreate);
	else
		ITEMSMakeNormalEx(ptGame, hItem, ptCreate);
}

static inline BOOL ITEMSMakeUnique(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	ITEMSTXT *ptItemStats;
	UNIQUEITEMSTXT *ptUnique;
	int nDurability, nMaxDurability;
	WORD wVersion;
	int nCount, nTotal, nRoll, nIndex, nForced;
	int i;

	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats == NULL)
		return FALSE;
	wVersion = ITEMSDataGetVersion(hItem);
	if (ITEMSTestTypeHasDurability(hItem) && !wVersion)
	{
		nDurability = StatsUnitGetValue(hItem, STATS_DURABILITY, 0);
		nMaxDurability = StatsUnitGetBaseValue(hItem, STATS_MAXDURABILITY, 0);
		StatsUnitSetValue(hItem, STATS_DURABILITY, min(nDurability * 5, 255), 0);
		StatsUnitSetValue(hItem, STATS_MAXDURABILITY, min(nMaxDurability * 5, 255), 0);
	}
	if (ptCreate->dwRecreate)
	{
		ptUnique = ITEMSGetUniqueRow(ptCreate->dwFileIndex);
		if (ptUnique == NULL)
			return FALSE;
		ITEMSDataSetUniqueOrSetRow(hItem, ptCreate->dwFileIndex);
		if (ptUnique->code != ptItemStats->code)
			return TRUE;
		ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 0);
		ITEMSModsApply(3, 0, hItem, 0, 0, 0);
		return TRUE;
	}
	ptUnique = sgptDataTables->ptUniqueItemsTxt;
	if (!wVersion)
	{
		for (i = 0; i < sgptDataTables->nNumUniqueItems; i++, ptUnique++)
		{
			if (ptUnique->version < 100 && (ptUnique->abFlags[0] & gdwBitMasks[UNIQUEITEMSTXT_FLAG_enabled]) && (ptGame->bGameType || ptGame->fLadder || !(ptUnique->abFlags[0] & gdwBitMasks[UNIQUEITEMSTXT_FLAG_ladder])) && ptItemStats->code == ptUnique->code && (!ITEMSIsUniqueInGame(ptGame, i) || ptItemStats->quest))
			{
				ITEMSDataSetUniqueOrSetRow(hItem, i);
				ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 0);
				ITEMSModsApply(3, 0, hItem, 0, 0, 0);
				return TRUE;
			}
		}
		return FALSE;
	}
	nCount = 0;
	nTotal = 0;
	nForced = -1;
	for (i = 0; i < sgptDataTables->nNumUniqueItems; i++, ptUnique++)
	{
		if (ptUnique->version >= 100 && wVersion < 100)
			continue;
		if (!(ptUnique->abFlags[0] & gdwBitMasks[UNIQUEITEMSTXT_FLAG_enabled]) || ptItemStats->code != ptUnique->code)
			continue;
		if (!GameHasLadderRules(ptGame) && (ptUnique->abFlags[0] & gdwBitMasks[UNIQUEITEMSTXT_FLAG_ladder]))
			continue;
		if (ptUnique->lvl > ITEMSGetLevelId(hItem))
			continue;
		if (ptCreate->dwFileIndex > 0 && ptCreate->dwFileIndex - 1 == i)
			nForced = i;
		sgatItemsUniqueChoices[nCount].nIndex = i;
		sgatItemsUniqueChoices[nCount].nSum = nTotal;
		nCount++;
		nTotal += max(1, ptUnique->rarity);
	}
	if (nCount <= 0)
	{
		if (ITEMSGetTypeUnique(hItem))
			return TRUE;
		ITEMSDataSetUniqueOrSetRow(hItem, -1);
		return FALSE;
	}
	nIndex = nForced;
	if (nIndex < 0)
	{
		nRoll = SeedRoll(ITEMSGetItemSeed(hItem), nTotal);
		for (i = 1; i < nCount; i++)
		{
			if (nRoll < sgatItemsUniqueChoices[i].nSum)
				break;
		}
		nIndex = sgatItemsUniqueChoices[i - 1].nIndex;
	}
	if (ptItemStats->quest || !ITEMSIsUniqueInGame(ptGame, nIndex))
	{
		ptUnique = ITEMSGetUniqueRow(nIndex);
		if (ptUnique == NULL || ptItemStats->code != ptUnique->code)
			return FALSE;
		ITEMSDataSetUniqueOrSetRow(hItem, nIndex);
		if (ITEMSAddUniqueToGame(ptGame, hItem))
		{
			ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 0);
			ITEMSModsApply(3, 0, hItem, 0, 0, 0);
			return TRUE;
		}
	}
	ITEMSDataSetUniqueOrSetRow(hItem, -1);
	return FALSE;
}

static int __fastcall ITEMSRollQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	GAME *ptGame;
	ITEMRATIOTXT *ptRatio;
	ITEMSTXT *ptItemStats;
	int nChance, nQuality, nLevel, nVersion;
	DWORD i;
	D2SEED *ptSeed;

	if (ITEMSDataGetVersion(hItem) >= 1 && ptCreate->dwQuality)
		return ptCreate->dwQuality;
	ptGame = SUnitGetGame(hItem);
#line 1143
	D2ASSERT(ptGame);
	nVersion = ITEMSDataGetVersion(hItem) < 1 ? 0 : 100;
	ptRatio = ItemTblsGetItemRatio(UnitGetClass(hItem), ptGame->bDifficultyLevel, nVersion);
#line 1147
	D2ASSERT(ptRatio);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 1150
	D2ASSERT(ptItemStats);
	if (ptItemStats->quest)
		return ITEMQUAL_NORMAL;
	nChance = 0;
	nLevel = ptCreate->nLevel;
	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		if (ITEMSIsA(hItem, 52))
			nLevel = 1;
		else
		{
			nLevel -= ptItemStats->level;
			if (nLevel < 1)
				nLevel = 1;
		}
	}
	nQuality = ITEMQUAL_LOW;
	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		for (i = 0; i < gnItemsQualities; i++)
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
			ptSeed = ITEMSGetItemSeed(hItem);
			if (!SeedRoll(ptSeed, nChance))
				return nQuality;
		}
	}
	else
	{
		for (i = 0; i < gnItemsQualities; i++)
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
			if (!ITEMSRandom(ITEMSGetItemSeed(hItem), nChance))
				return nQuality;
		}
	}
	if (ptCreate->dwRollFlags & 64)
		return ITEMQUAL_HIQUALITY;
	return ITEMQUAL_LOW;
}

static void __fastcall ITEMSClearMods(UNIT **phItem)
{
	int i;

	for (i = 0; i < 3; i++)
	{
		ITEMSDataSetMagicPrefixAt(*phItem, 0, i);
		ITEMSDataSetMagicSuffixAt(*phItem, 0, i);
	}
	ITEMSDataSetRarePrefix(*phItem, 0);
	ITEMSDataSetRareSuffix(*phItem, 0);
	ITEMSDataSetUniqueOrSetRow(*phItem, -1);
}

static void __fastcall ITEMSMakeNormalSeeded(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD dwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, dwSeed);
	SeedSet(ITEMSGetItemSeed(*phItem), dwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
	ptCreate->dwQuality = ITEMQUAL_NORMAL;
	ITEMSMakeNormal(ptGame, *phItem, ptCreate);
}

static BOOL __fastcall ITEMSTryHiQuality(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, *pdwSeed);
	SeedSet(ITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_HIQUALITY);
	ptCreate->dwQuality = ITEMQUAL_HIQUALITY;
	*pdwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
	return ITEMSMakeHiQuality(*phItem, ptCreate);
}

#include "../SeedRoll.inl"

static BOOL __fastcall ITEMSTryMagic(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, *pdwSeed);
	SeedSet(ITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
	ptCreate->dwQuality = ITEMQUAL_MAGIC;
	*pdwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
	return ITEMSMakeMagic(phItem, ptCreate);
}

static BOOL __fastcall ITEMSTryRare(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, *pdwSeed);
	SeedSet(ITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_RARE);
	ptCreate->dwQuality = ITEMQUAL_RARE;
	*pdwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
	return ITEMSMakeRare(*phItem, ptCreate);
}

BOOL __fastcall ITEMSApplyQuality(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate)
{
	int nClassId;
	ITEMSTXT *ptItemStats;
	DWORD dwSeed;
	int i;
	DWORD dwQuality, dwAutoPrefix;
	void *ptMagicMods;
	int nDurability, nMaxDurability;
	WORD wAffix, wPrefix, wSuffix;

	if (UnitGetType(*phItem) != UNIT_ITEM)
		return FALSE;
	nClassId = UnitGetClass(*phItem);
	ptItemStats = ItemTblsGetItemStats(nClassId);
	if (!ptItemStats)
		return FALSE;

	ITEMSDataSetAutoAffix(*phItem, 0);
	for (i = 0; i < 3; i++)
	{
		ITEMSDataSetMagicPrefixAt(*phItem, 0, i);
		ITEMSDataSetMagicSuffixAt(*phItem, 0, i);
	}
	ITEMSDataSetRarePrefix(*phItem, 0);
	ITEMSDataSetRareSuffix(*phItem, 0);
	dwQuality = ITEMSRollQuality(*phItem, ptCreate);
	if (ptCreate->dwQuality)
	{
		dwQuality = ptCreate->dwQuality;
	}
	ITEMSDataSetModType(*phItem, dwQuality);
	if (ITEMSIsNormalOnly(*phItem))
	{
		if (ITEMSGetTypeQuest(*phItem))
		{
			ITEMSDataSetModType(*phItem, ITEMQUAL_UNIQUE);
		}
		else if (!ITEMSTestModTypeMagicOrAbove(*phItem))
		{
			ITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
		}
	}
	if (!ITEMSIsMagicOnly(*phItem) && ITEMSDataGetModType(*phItem) == ITEMQUAL_RARE)
	{
		ITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
	}
	if (ITEMSGetTypeUnique(*phItem))
	{
		ITEMSDataSetModType(*phItem, ITEMQUAL_UNIQUE);
	}
	if (ITEMSIsTypeNormal(*phItem))
	{
		ITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
	}
	switch (ITEMSDataGetModType(*phItem))
	{
	case ITEMQUAL_LOW:
		dwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
		if (!ITEMSMakeLowQuality(*phItem, ptCreate))
		{
			ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		}
		break;
	case ITEMQUAL_NORMAL:
		ITEMSMakeNormal(ptGame, *phItem, ptCreate);
		break;
	case ITEMQUAL_HIQUALITY:
		ITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
		if (!ITEMSMakeHiQuality(*phItem, ptCreate))
		{
			ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		}
		break;
	case ITEMQUAL_RARE:
		ITEMSDataSetRarePrefix(*phItem, 0);
		ITEMSDataSetRareSuffix(*phItem, 0);
		dwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
		if (!ITEMSMakeRare(*phItem, ptCreate))
		{
			if (!ITEMSTryMagic(ptGame, ptCreate, phItem, &dwSeed) && !ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
				ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		}
		break;
	case ITEMQUAL_MAGIC:
		dwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
		if (!ITEMSMakeMagic(phItem, ptCreate))
		{
			if (!ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
				ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		}
		break;
	case ITEMQUAL_UNIQUE:
		ITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
		if (!ITEMSMakeUnique(ptGame, *phItem, ptCreate))
		{
			if (ITEMSTestTypeHasDurability(*phItem) && ITEMSDataGetVersion(*phItem) >= 1)
			{
				nDurability = StatsUnitGetValue(*phItem, STATS_DURABILITY, 0);
				nMaxDurability = StatsUnitGetBaseValue(*phItem, STATS_MAXDURABILITY, 0);
				nDurability = D2Min(nDurability * 3, 255);
				StatsUnitSetValue(*phItem, STATS_DURABILITY, nDurability, 0);
				nMaxDurability = D2Min(nMaxDurability * 3, 255);
				StatsUnitSetValue(*phItem, STATS_MAXDURABILITY, nMaxDurability, 0);
			}
			if (!ITEMSTryRare(ptGame, ptCreate, phItem, &dwSeed) && !ITEMSTryMagic(ptGame, ptCreate, phItem, &dwSeed) && !ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
				ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		}
		break;
	case ITEMQUAL_CRAFTED:
		ITEMSDataSetRarePrefix(*phItem, 0);
		ITEMSDataSetRareSuffix(*phItem, 0);
		dwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
		if (!ITEMSMakeCrafted(*phItem, ptCreate))
		{
			ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		}
		break;
	case ITEMQUAL_TEMPERED:
		ITEMSDataSetRarePrefix(*phItem, 0);
		ITEMSDataSetRareSuffix(*phItem, 0);
		dwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
		wPrefix = ITEMSChooseRareAffix(*phItem, TRUE);
		wSuffix = ITEMSChooseRareAffix(*phItem, FALSE);
		if (wPrefix && wSuffix)
		{
			ITEMSDataSetRarePrefix(*phItem, wPrefix);
			ITEMSDataSetRareSuffix(*phItem, wSuffix);
		}
		else
		{
			ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		}
		break;
	case ITEMQUAL_SET:
		ITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = SeedGetLow(ITEMSGetItemSeed(*phItem));
		if (!ITEMSMakeSet(*phItem, ptCreate))
		{
			if (ITEMSTestTypeHasDurability(*phItem) && ITEMSDataGetVersion(*phItem) >= 1)
			{
				nDurability = StatsUnitGetValue(*phItem, STATS_DURABILITY, 0);
				nMaxDurability = StatsUnitGetBaseValue(*phItem, STATS_MAXDURABILITY, 0);
				nDurability = D2Min(nDurability * 2, 255);
				StatsUnitSetValue(*phItem, STATS_DURABILITY, nDurability, 0);
				nMaxDurability = D2Min(nMaxDurability * 2, 255);
				StatsUnitSetValue(*phItem, STATS_MAXDURABILITY, nMaxDurability, 0);
			}
			if (!ITEMSTryMagic(ptGame, ptCreate, phItem, &dwSeed) && !ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
				ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		}
		break;
	default:
		return FALSE;
	}
	if ((int)ITEMSDataGetModType(*phItem) <= 0 || (int)ITEMSDataGetModType(*phItem) >= 10)
		return FALSE;
	if (ITEMSDataGetVersion(*phItem) >= 100)
		ITEMSRollEthereal(*phItem, ptCreate);
	switch ((int)ITEMSDataGetModType(*phItem))
	{
	case ITEMQUAL_LOW:
	case ITEMQUAL_NORMAL:
	case ITEMQUAL_HIQUALITY:
		ITEMSAddSockets(ptGame, *phItem, ptCreate);
		break;
	}
	if (ITEMSDataGetVersion(*phItem) >= 100)
	{
		switch (ITEMSDataGetModType(*phItem))
		{
		case ITEMQUAL_LOW:
		case ITEMQUAL_NORMAL:
		case ITEMQUAL_HIQUALITY:
		case ITEMQUAL_MAGIC:
		case ITEMQUAL_RARE:
		case ITEMQUAL_CRAFTED:
		case ITEMQUAL_TEMPERED:
			dwAutoPrefix = ptItemStats->auto_prefix;
			if (dwAutoPrefix)
			{
				wAffix = ITEMSChooseMagicAffix(*phItem, FALSE, TRUE, FALSE, 1, 0, dwAutoPrefix);
				if (wAffix > 0)
				{
					ITEMSDataSetAutoAffix(*phItem, wAffix);
					ptMagicMods = ItemTblsGetMagicAffix(wAffix);
					ITEMSModsApply(0, 0, *phItem, ptMagicMods, 0, 0);
				}
			}
			break;
		}
	}
	return TRUE;
}

static inline void ITEMSInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 453
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEMSRandom(&hItem->tSeed, nMaxAC - nMinAC + 1) + nMinAC;
#line 458
	D2ASSERT(nACValue <= nMaxAC);
	StatsUnitSetValue(hItem, STATS_ARMORCLASS, nACValue, 0);
}

static inline void ITEMSInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;

	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 471
	D2ASSERT(ptItemStats);
	if (ptItemStats->maxdam)
		StatsUnitSetValue(hItem, STATS_MAXDAMAGE, ptItemStats->maxdam, 0);
	if (ptItemStats->mindam)
		StatsUnitSetValue(hItem, STATS_MINDAMAGE, ptItemStats->mindam, 0);
	if (ptItemStats->bTwoHandMinDam)
		StatsUnitSetValue(hItem, STATS_SECONDARY_MINDAMAGE, ptItemStats->bTwoHandMinDam, 0);
	if (ptItemStats->bTwoHandMaxDam)
		StatsUnitSetValue(hItem, STATS_SECONDARY_MAXDAMAGE, ptItemStats->bTwoHandMaxDam, 0);
	if (ptItemStats->maxmisdam)
	{
		StatsUnitSetValue(hItem, STATS_ITEM_THROW_MINDAMAGE, ptItemStats->minmisdam, 0);
		StatsUnitSetValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, ptItemStats->maxmisdam, 0);
	}
}

static inline void ITEMSInitGfx(UNIT *hItem)
{
	if (ITEMSGetVarInvGfx(hItem))
		ITEMSDataSetGfxIndex(hItem, ITEMSRandom(&hItem->tSeed, ITEMSGetVarInvGfx(hItem)));
}

static inline void ITEMSSetQuantity(UNIT *hItem, int nQuantity)
{
	StatsUnitSetValue(hItem, STATS_QUANTITY, nQuantity, 0);
}

BOOL __fastcall ITEMSInitStats(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate, BOOL fQuality)
{
	ITEMSTXT *ptItemStats;
	int nGold, nQuantity, nMin, nMax, nSpawn, nAmount;
	DWORD nDurability, nMaxDurability;
	BOOL fResult;

	if (ITEMSGetType(*phItem) == ITEMTYPE_GOLD)
	{
		nGold = 1;
		if (ptCreate != NULL)
		{
			nAmount = ptCreate->nLevel;
			nAmount += SeedRoll(&(*phItem)->tSeed, nAmount * 5);
			nGold = nAmount <= 0 ? 1 : nAmount;
			if (ptCreate->nForceQuantity > 0)
				nGold = ptCreate->nForceQuantity;
		}
		UnitStatSet(*phItem, STATS_GOLD, nGold);
	}
	else if (ITEMSGetQuiver(*phItem))
	{
		nMin = ITEMSGetTypeMinStack(*phItem);
		nQuantity = ITEMSRandom(&(*phItem)->tSeed, ITEMSGetTypeMaxStack(*phItem) - nMin) + nMin;
		if (nQuantity < 1)
			nQuantity = 1;
		if (ptCreate != NULL && ptCreate->nForceQuantity > 0)
			nQuantity = ptCreate->nForceQuantity;
		ITEMSSetQuantity(*phItem, nQuantity);
	}
	else
	{
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(*phItem));
#line 1659
		D2ASSERT(ptItemStats);
		if (ITEMSIsA(*phItem, ITEMTYPE_ARMOR))
		{
			StatsUnitSetValue(*phItem, STATS_TOBLOCK, ptItemStats->block, 0);
			StatsUnitSetValue(*phItem, STATS_VELOCITYPERCENT, -ptItemStats->speed, 0);
			nMaxDurability = ptItemStats->durability;
			nDurability = nMaxDurability / 2;
			nDurability += ITEMSRandom(&(*phItem)->tSeed, nDurability);
			StatsUnitSetValue(*phItem, STATS_DURABILITY, D2Min(nDurability, 255), 0);
			StatsUnitSetValue(*phItem, STATS_MAXDURABILITY, D2Min(nMaxDurability, 255), 0);
			ITEMSInitArmorClass(*phItem);
		}
		else if (ITEMSIsA(*phItem, ITEMTYPE_WEAPON))
		{
			if (ITEMSGetTypeStackable(*phItem))
			{
				nMin = ITEMSGetTypeMinStack(*phItem);
				nQuantity = ITEMSRandom(&(*phItem)->tSeed, ITEMSGetTypeMaxStack(*phItem) - nMin) + nMin;
				if (ptCreate != NULL && ptCreate->nForceQuantity > 0)
					nQuantity = ptCreate->nForceQuantity;
				if (nQuantity < 1)
					nQuantity = 1;
				if (ITEMSTestModTypeMagicOrAbove(*phItem))
					nQuantity = 1;
				ITEMSSetQuantity(*phItem, nQuantity);
			}
			nMaxDurability = ptItemStats->durability;
			nDurability = nMaxDurability / 2;
			nDurability += ITEMSRandom(&(*phItem)->tSeed, nDurability);
			StatsUnitSetValue(*phItem, STATS_DURABILITY, D2Min(nDurability, 255), 0);
			StatsUnitSetValue(*phItem, STATS_MAXDURABILITY, D2Min(nMaxDurability, 255), 0);
			ITEMSInitWeaponDamage(*phItem);
			StatsUnitSetValue(*phItem, STATS_ATTACKRATE, -ptItemStats->speed, 0);
		}
		else
		{
			if (ITEMSGetTypeStackable(*phItem))
			{
				nMin = ITEMSGetTypeMinStack(*phItem);
				nMax = ITEMSGetTypeMaxStack(*phItem);
				nSpawn = ITEMSGetTypeSpawnStack(*phItem);
				if (nSpawn < nMin || !nSpawn)
					nSpawn = D2Max(nMin, nMax);
				nQuantity = ITEMSRandom(&(*phItem)->tSeed, nSpawn - nMin) + nMin;
				if (ptCreate != NULL && ptCreate->nForceQuantity > 0)
					nQuantity = ptCreate->nForceQuantity;
				if (ITEMSTestModTypeMagicOrAbove(*phItem) || nQuantity < 1)
					nQuantity = 1;
				ITEMSSetQuantity(*phItem, nQuantity);
			}
			if (ITEMSGetType(*phItem) == ITEMTYPE_ELIXIR)
				ITEMSRollElixirKind(*phItem);
		}
	}
	ITEMSInitGfx(*phItem);
	fResult = TRUE;
	if (fQuality && ptCreate != NULL)
	{
		ITEMSTXT *ptRecord;
		void *ptStats;

		fResult = ITEMSApplyQuality(ptGame, phItem, ptCreate);
		ptRecord = ItemTblsGetItemStats(UnitGetClass(*phItem));
		if (ptRecord != NULL && ptRecord->quest && ptRecord->questdiffcheck)
		{
			ptStats = StatsGetListWithStateOrFlag(*phItem, 0, 64);
			if (ptStats == NULL)
			{
				ptStats = StatsAllocList(UnitReadMemPool(*phItem), 64, 0, UNIT_ITEM, UnitGetId(*phItem));
				StatsUnitLinkList(*phItem, ptStats, TRUE);
			}
			StatsListSetValueB(ptStats, STATS_QUESTITEMDIFFICULTY, ptGame->bDifficultyLevel, 0);
			ITEMSDataSetFlags(*phItem, ITEMFLAG_IDENTIFIED, 1);
		}
	}
	return fResult;
}

typedef UNIT *(__fastcall *PFNSUNITCREATEW)(DWORD, DWORD, int, int, GAME *, GAMEROOM *, WORD, DWORD, DWORD);
#define SUnitCreateW ((PFNSUNITCREATEW)SUnitCreate)

UNIT *__fastcall ITEMSCreateFromBuffer(GAME *ptGame, GAMEROOM *hRoom, BYTE *pbData, int nSize, BOOL fSave, ITEMBRIEF *ptBrief, int *pnUsed, int nVersion)
{
	UNIT *hNewItem;
	BOOL fError;

	if (ptGame == NULL)
		return NULL;
	if ((int)ptBrief->dwClassId < 0 || (int)ptBrief->dwClassId >= ITEMSGetNumItems())
	{
		*pnUsed = 0;
		return NULL;
	}
	hNewItem = SUnitCreate(UNIT_ITEM, ptBrief->dwClassId, ptBrief->wX, ptBrief->wY, ptGame, hRoom, 1, ptBrief->bMode, 0);
	if (hNewItem == NULL)
		return NULL;
	*pnUsed = ITEMSUnpackItem(hNewItem, pbData, nSize, fSave, 0, nVersion, &fError);
	if (!*pnUsed || fError)
	{
		SUnitFree(ptGame, hNewItem);
		return NULL;
	}
	ITEMSDataSetFlags(hNewItem, 524288, 1);
	ITEMSDataSetFlags(hNewItem, 8192, 0);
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
		ptItemTxt = ItemTblsGetItemStats(ptCreate->dwClassId);
		if (!ptItemTxt)
			return NULL;
		if (ptItemTxt->version >= 100)
			return NULL;
	}
	ptItemStats = ItemTblsGetItemStatsDesc();
#line 1989
	D2ASSERT(ptItemStats);
	if ((int)ptCreate->dwClassId < 0 || (int)ptCreate->dwClassId >= ptItemStats->nSize)
		return NULL;
	hNewItem = SUnitCreateW(UNIT_ITEM, ptCreate->dwClassId, ptCreate->nX, ptCreate->nY, ptCreate->ptGame, ptCreate->hRoom, ptCreate->wCreateFlags, ptCreate->dwMode, 0);
#line 2014
	D2ASSERT(hNewItem);
	ITEMSDataSetFlags(hNewItem, 524288, 1);
	ITEMSDataSetVersion(hNewItem, ptCreate->wVersion);
	if (fSeeds || ptCreate->dwRecreate)
	{
		hNewItem->dwInitSeed = ptCreate->dwSeed;
		SeedSet(&hNewItem->tSeed, ptCreate->dwSeed);
		ITEMSSetItemSeedValue(hNewItem, ptCreate->dwItemSeed);
		SeedSet(ITEMSGetItemSeed(hNewItem), ptCreate->dwItemSeed);
	}
	if (ptCreate->nLevel <= 0)
		ptCreate->nLevel = 1;
	ITEMSSetLevelId(hNewItem, ptCreate->nLevel);
	if (!ptCreate->dwRecreate)
		ITEMSDataSetFlags(hNewItem, 8192, 1);
	ITEMSDataSetPage(hNewItem, 255);
	if (!ITEMSInitStats(ptGame, &hNewItem, ptCreate, TRUE))
	{
		SUnitFree(ptGame, hNewItem);
		return NULL;
	}
	if (ptCreate->dwRecreate)
	{
		ITEMSDataSetFlags(hNewItem, ITEMFLAG_IDENTIFIED, ITEMSMaskFlags(ptCreate->dwFlags, 16));
		ITEMSDataSetFlags(hNewItem, ITEMFLAG_OWNED, ITEMSMaskFlags(ptCreate->dwFlags, 4096));
		if (!ITEMSDataGetVersion(hNewItem) && !ITEMSIsA(hNewItem, ITEMTYPE_BODYARMOR) && ITEMSMaskFlags(ptCreate->dwFlags, 2048) && !ITEMSMaskFlags(ITEMSDataGetFlags(hNewItem), 2048))
		{
			if (ITEMSGetTypeGemSockets(hNewItem))
				ITEMSAddGemSockets(hNewItem, ITEMSGetItemSeedValue(hNewItem) % ITEMSGetTypeGemSockets(hNewItem) + 1);
			else
				ITEMSDataSetFlags(hNewItem, ITEMFLAG_SOCKETED, 0);
		}
		ITEMSDataSetFlags(hNewItem, ITEMFLAG_SOCKETED, ITEMSMaskFlags(ptCreate->dwFlags, 2048));
		ITEMSDataSetFlags(hNewItem, ITEMFLAG_BROKEN, ITEMSMaskFlags(ptCreate->dwFlags, 256));
		ITEMSDataSetFlags(hNewItem, 131072, ITEMSMaskFlags(ptCreate->dwFlags, 131072));
		if (ITEMSGetType(hNewItem) == ITEMTYPE_GOLD)
			UnitStatSet(hNewItem, STATS_GOLD, ptCreate->nQuantity);
		else
			StatsUnitSetValue(hNewItem, STATS_QUANTITY, ptCreate->nQuantity, 0);
		ptCreate->nMaxDurability = min(ptCreate->nMaxDurability, 255);
		ptCreate->nDurability = min(ptCreate->nDurability, ptCreate->nMaxDurability);
		StatsUnitSetValue(hNewItem, STATS_DURABILITY, ptCreate->nDurability, 0);
		StatsUnitSetValue(hNewItem, STATS_MAXDURABILITY, ptCreate->nMaxDurability, 0);
	}
	if (ITEMSGetType(hNewItem) == ITEMTYPE_EAR)
	{
		if (ptCreate->dwRecreate)
		{
			ITEMSSetNameBuffer(hNewItem, ptCreate->szName);
			ITEMSDataSetEarLevel(hNewItem, ptCreate->bEarLevel);
			ITEMSDataSetFlags(hNewItem, 32768, ITEMSMaskFlags(ptCreate->dwFlags, 32768));
		}
		else
		{
			if (ptCreate->hSpawner == NULL || UnitGetType(ptCreate->hSpawner) != UNIT_PLAYER)
			{
				SUnitFree(ptGame, hNewItem);
				return NULL;
			}
			ptPlayerInfo = UnitGetPlrInfo(ptCreate->hSpawner);
			if (ptPlayerInfo == NULL)
			{
				SUnitFree(ptGame, hNewItem);
				return NULL;
			}
			ITEMSSetNameBuffer(hNewItem, (const char *)ptPlayerInfo);
			ITEMSDataSetEarLevel(hNewItem, StatsUnitGetValue(ptCreate->hSpawner, STATS_LEVEL, 0));
#line 2133
			hClient = SUnitGetClient(ptCreate->hSpawner, D2_THIS_FILE, __LINE__);
			if (hClient != NULL)
				ITEMSDataSetFlags(hNewItem, 32768, ClientTestFlags(hClient, 4));
		}
	}
	if (ITEMSMaskFlags(ITEMSDataGetFlags(hNewItem), 16777216))
	{
		if (ptCreate->dwRecreate)
			ITEMSSetNameBuffer(hNewItem, ptCreate->szName);
		else
		{
			ptPlayerInfo = UnitGetPlrInfo(ptCreate->hSpawner);
#line 2151
			D2ASSERT(ptPlayerInfo);
			ITEMSSetNameBuffer(hNewItem, (const char *)ptPlayerInfo);
		}
	}
	ITEMSStartRepair(ptGame, hNewItem);
	ITEMSStartReplenish(ptGame, hNewItem);
	return hNewItem;
}

static int __fastcall ITEMSChooseItem(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28)
{
	int nItemIndex;
	int nGoldChance, nArmorChance, nWeaponChance, nWeaponLimit;
	int &snGoldIndex = sgnGoldIndexB;

	if (!(sgbGoldIndexGuardB & 1))
	{
		sgbGoldIndexGuardB |= 1;
		snGoldIndex = ItemTblsFindItemIndexByCode(ITEMCODE_GOLD);
	}
	nItemIndex = snGoldIndex;
#line 376
	D2ASSERT(snGoldIndex != -1);
#line 379
	D2ASSERT(nItemIndex != 0);
#line 380
	D2ASSERT(nLevelId <= BASE_GOLD_RAND);
	nGoldChance = BASE_GOLD_RAND - nLevelId;
	nWeaponChance = (nLevelId >> 1) + 10;
	if (nLevelId % 2)
		nWeaponChance++;
	nArmorChance = (nLevelId >> 1) + nGoldChance + 5;
	nWeaponLimit = nArmorChance + nWeaponChance;
	nWeaponChance = SeedRoll(ptSeed, 100);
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
#line 438
		D2ASSERT(0);
		nItemIndex = 0;
	}
	return nItemIndex;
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

	eLevelId = DungeonRoomGetLevelId(hRoom);
	nLevel = LvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
	if (nLevel > 1)
		nLevel--;
	if (nLevel >= 65)
		nLevel = 64;
	if (hRoom)
		ptSeed = &hRoom->tSeed;
	else
		ptSeed = NULL;
	nItemIndex = ITEMSChooseItem(ptGame, ptSeed, nLevel, ITEMTYPE_ANY, FALSE, FALSE);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(ITEMCREATE));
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

UNIT *__fastcall ITEMSDropGold(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord)
{
	ITEMCREATE tCreate;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	UNIT *hItem;
	int eLevelId;
	int nLevel;

	eLevelId = DungeonRoomGetLevelId(hRoom);
	nLevel = LvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &hRoom->tSeed;
	else
		ptSeed = NULL;
	if (!sgnItemsGoldIndex)
		ItemTblsFindItemByCode(ITEMCODE_GOLD, &sgnItemsGoldIndex);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(ITEMCREATE));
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
			ITEMSDataSetFlags(hItem, 8192, 0);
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

	eLevelId = DungeonRoomGetLevelId(hRoom);
	nLevel = LvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &hRoom->tSeed;
	else
		ptSeed = NULL;
	nItemIndex = ITEMSChooseArmor(ptGame, ptSeed, nLevel, nType, fNoRarity);
	if (nItemIndex < 0)
		return NULL;
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(ITEMCREATE));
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
	int nLevel, nItemIndex, nTries;

	eLevelId = DungeonRoomGetLevelId(hRoom);
	nLevel = LvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &hRoom->tSeed;
	else
		ptSeed = NULL;
	for (nTries = 0; nTries < 6; nTries++)
	{
		nItemIndex = ITEMSChooseWeapon(ptGame, ptSeed, nLevel, nType, fNoRarity);
		if (nItemIndex >= 0 && ITEMSTestTypeBitfieldSecondBit(nItemIndex))
			break;
	}
	if (nItemIndex < 0)
		return NULL;
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(ITEMCREATE));
		tCreate.hSpawner = hSpawner;
		tCreate.ptSeed = ptSeed;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.ptGame = ptGame;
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

UNIT *__fastcall ITEMSDropOtherItem(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner)
{
	ITEMCREATE tCreate;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	int eLevelId;
	int nLevel, nItemIndex;
	BOOL fMonster;

	eLevelId = DungeonRoomGetLevelId(hRoom);
	if (eLevelId == LEVEL_ID_NONE || DungeonRoomIsTown(hRoom))
		nLevel = 1;
	else
	{
		nLevel = LvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
		if (nLevel > 1)
			nLevel--;
	}
	if (hRoom)
		ptSeed = &hRoom->tSeed;
	else
		ptSeed = NULL;
	fMonster = FALSE;
	if (UnitGetType(hSpawner) == UNIT_MONSTER)
		fMonster = TRUE;
	nItemIndex = ITEMSChooseOtherItem(ptGame, ptSeed, nLevel, nType, fNoRarity, fMonster);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(ITEMCREATE));
		tCreate.hSpawner = hSpawner;
		tCreate.ptSeed = ptSeed;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = nItemIndex;
		tCreate.dwMode = 3;
		tCreate.nX = tSpawn.nX;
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

#line 2436
	D2ASSERT(ptGame);
	ptSeed = &hUnit->tSeed;
	fMonster = FALSE;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
		fMonster = TRUE;
	*pnLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
	if (!hUnit->dwDropItemCode)
	{
		nItemIndex = ITEMSChooseItem(ptGame, ptSeed, *pnLevel, nType, fNoRarity, fMonster);
		if (dwQuality == ITEMQUAL_MAGIC)
		{
			nTries = 0;
			ptItemStats = ItemTblsGetItemStats(nItemIndex);
			while (!ptItemStats || !(ptItemStats->bitfield1 & 1))
			{
				if (nTries > 10)
					nItemIndex = ITEMSChooseWeapon(ptGame, &hUnit->tSeed, *pnLevel, nType, fNoRarity);
				else
					nItemIndex = ITEMSChooseItem(ptGame, &hUnit->tSeed, *pnLevel, nType, fNoRarity, fMonster);
				ptItemStats = ItemTblsGetItemStats(nItemIndex);
				nTries++;
			}
		}
	}
	else
	{
		nItemIndex = ItemTblsFindItemIndexByCode(hUnit->dwDropItemCode);
#line 2471
		D2ASSERT(nItemIndex != -1);
	}
	UnitGetPosition(hUnit, &tPos);
	hRoom = UnitGetPathRoom(hUnit);
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(ITEMCREATE));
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
	if (nLevel <= 0)
		nLevel = 1;
	memset(&tCreate, 0, sizeof(ITEMCREATE));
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
	if (hItem != NULL)
		ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 1);
	return hItem;
}

void __fastcall ITEMSUnitFree(GAME *ptGame, UNIT *hUnit)
{
	if (ITEMSGetTypeHasInv(hUnit))
	{
		SUnitFreeInventory(ptGame, hUnit);
		INVENTORYDestroy(hUnit->ptInventory);
	}
	EventUnitFree(ptGame, hUnit);
}

void __fastcall ITEMSFreeAll(GAME *ptGame)
{
	UNIT *hUnit;
	int i;

	for (i = 0; i < 128; i++)
	{
		hUnit = ptGame->pUnitList[UNIT_MISSILE][i];
		while (hUnit)
		{
			if (UnitGetMode(hUnit) != 6)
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
	for (hNode = INVENTORYGetCategoryListHead(ptInventory); hNode; hNode = INVENTORYNodeGetNext(hNode))
	{
		if (INVENTORYNodeGetKeyA(hNode) == pArg)
		{
			INVENTORYRemoveItem(ptInventory, pArg);
			return;
		}
	}
	hCursor = INVENTORYGetCursorItem(ptInventory);
	if (hCursor && hCursor == pArg)
	{
		INVENTORYSetCursorItem(ptInventory, 0);
	}
}

BOOL __fastcall ITEMSIsInInventory(UNIT *hUnit, UNIT *hItem, void *hOtherInventory)
{
	void *hInventory;
	void *pNode;

	hInventory = hUnit->ptInventory;
#line 2669
	D2ASSERT(hInventory);
	if (hOtherInventory)
		hInventory = hOtherInventory;
	if (hItem == INVENTORYGetCursorItem(hInventory))
		return TRUE;
	for (pNode = INVENTORYGetCategoryListHead(hInventory); pNode; pNode = INVENTORYNodeGetNext(pNode))
	{
		if (hItem == INVENTORYNodeGetKeyA(pNode))
			return TRUE;
	}
	return FALSE;
}

/* FIT: the test of the page is 1.14d's, not decided for 1.10. STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00558070) */
UNIT *__fastcall ITEMSFindUnique(UNIT *hUnit, int nIndex)
{
	void *hInventory;
	void *hNode;
	UNIT *hItem;

	if (!hUnit)
		return NULL;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return NULL;
	hItem = INVENTORYGetCursorItem(hInventory);
	if (hItem && UnitGetType(hItem) == UNIT_ITEM && ITEMSDataGetModType(hItem) == ITEMQUAL_UNIQUE && ITEMSDataGetUniqueOrSetRow(hItem) == nIndex)
		return hItem;
	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode; hNode = INVENTORYNodeGetNext(hNode))
	{
		hItem = INVENTORYNodeGetKeyA(hNode);
		if (hItem && UnitGetType(hItem) == UNIT_ITEM && ITEMSDataGetModType(hItem) == ITEMQUAL_UNIQUE && ITEMSDataGetUniqueOrSetRow(hItem) == nIndex && ITEMSDataGetPage(hItem) != 1)
			return hItem;
	}
	return NULL;
}

UNIT *__fastcall ITEMSFindByType(GAME *ptGame, UNIT *hUnit, DWORD dwType)
{
	void *hInventory;
	void *hNode;
	UNIT *hItem;
	ITEMSTXT *ptItemStats;

	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return NULL;
	hItem = INVENTORYGetCursorItem(hInventory);
	if (hItem != NULL && dwType == ITEMSGetTypeCode(hItem))
	{
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats == NULL || !ptItemStats->quest || ptGame->bDifficultyLevel <= StatsUnitGetValue(hItem, STATS_QUESTITEMDIFFICULTY, 0))
			return hItem;
	}
	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode != NULL; hNode = INVENTORYNodeGetNext(hNode))
	{
		hItem = INVENTORYNodeGetKeyA(hNode);
		if (dwType == ITEMSGetTypeCode(hItem) && ITEMSDataGetPage(hItem) != 1)
		{
			ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
			if (ptItemStats == NULL || !ptItemStats->quest || !ptItemStats->questdiffcheck || ptGame->bDifficultyLevel <= StatsUnitGetValue(hItem, STATS_QUESTITEMDIFFICULTY, 0))
				return hItem;
		}
	}
	return NULL;
}

int __fastcall ITEMSGetUnitLevel(UNIT *hUnit, int eLevelId)
{
	GAME *ptGame;
	int nLevel;

	if (hUnit != NULL)
	{
		if (UnitGetType(hUnit) == UNIT_MONSTER)
		{
			nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
			if (nLevel <= 1)
				return 1;
			return nLevel;
		}
		if (UnitGetType(hUnit) == UNIT_PLAYER)
		{
			nLevel = StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0);
			if (nLevel <= 1)
				return 1;
			return nLevel;
		}
		eLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(hUnit));
	}
	else if (eLevelId == LEVEL_ID_NONE)
		return 1;
	ptGame = SUnitGetGame(hUnit);
	nLevel = LvlTblsGetMonLvl(eLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
	if (nLevel <= 1)
		return 1;
	return nLevel;
}

#define SCmdSendItemStat ((int (__fastcall *)(CLIENT *, UNIT *, BYTE, int, DWORD, WORD))SCmdSendItemStat)

void __fastcall ITEMSWear(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	BOOL fArmor, fWeapon;
	int nChance;
	int nDurability, nMaxDurability, nQuantity;

	fArmor = ITEMSIsA(hItem, ITEMTYPE_ARMOR);
	fWeapon = ITEMSIsA(hItem, ITEMTYPE_WEAPON);
	if (!fArmor && !fWeapon)
		return;
	if (!ITEMSTestTypeHasDurability(hItem))
		return;
	nChance = 4;
	if (fArmor)
		nChance = 10;
	else if (ITEMSGetTypeThrowable(hItem))
	{
		if (!ptGame->fExpansion)
			return;
		nChance = 10;
	}
	if (SeedRoll(&hUnit->tSeed, 100) >= nChance)
		return;
	nDurability = StatsUnitGetValue(hItem, STATS_DURABILITY, 0) - 1;
	if (nDurability > 0)
	{
		nMaxDurability = StatsUnitCalcMaxDurability(hItem);
		if (nDurability >= nMaxDurability)
			nDurability = nMaxDurability;
		ITEMSStartRepair(ptGame, hItem);
		StatsUnitSetValue(hItem, STATS_DURABILITY, nDurability, 0);
#line 3089
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_DURABILITY, nDurability, 0);
		return;
	}
#line 3094
	if (!fWeapon && !ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
	{
		ITEMSModeBreakItem(ptGame, hUnit, hItem);
		return;
	}
	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		nQuantity = StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
		if (nQuantity > 1)
		{
			nQuantity--;
			StatsUnitSetValue(hItem, STATS_QUANTITY, nQuantity, 0);
#line 3111
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_QUANTITY, nQuantity, 0);
			nDurability = StatsUnitCalcMaxDurability(hItem);
			StatsUnitSetValue(hItem, STATS_DURABILITY, nDurability, 0);
#line 3114
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_DURABILITY, nDurability, 0);
		}
		else
		{
			StatsUnitSetValue(hItem, STATS_DURABILITY, 0, 0);
#line 3119
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_DURABILITY, 0, 0);
			StatsUnitSetValue(hItem, STATS_QUANTITY, 0, 0);
#line 3122
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_QUANTITY, nQuantity, 0);
			PlrModeWearWeapons(ptGame, hUnit);
		}
		if ((int)ITEMSGetTypeMaxStack(hItem) > 0)
			ITEMSStartRepair(ptGame, hItem);
		return;
	}
	StatsUnitSetValue(hItem, STATS_DURABILITY, 0, 0);
#line 3134
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_DURABILITY, 0, 0);
}

void __fastcall ITEMSFillCreate(GAME *ptGame, ITEMCREATE *ptCreate, UNIT *hItem)
{
	int nQuantity;

	memset(ptCreate, 0, sizeof(ITEMCREATE));
	ptCreate->ptGame = ptGame;
	ptCreate->wVersion = ITEMSDataGetVersion(hItem);
	ptCreate->nLevel = ITEMSGetLevelId(hItem);
	if (ptCreate->nLevel <= 0)
		ptCreate->nLevel = 1;
	ptCreate->dwClassId = UnitGetClass(hItem);
	ptCreate->dwMode = UnitGetMode(hItem);
	ptCreate->dwQuality = ITEMSDataGetModType(hItem);
	ptCreate->nX = UnitReadX(hItem);
	ptCreate->nY = UnitReadY(hItem);
	if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
		ptCreate->nQuantity = StatsUnitGetValue(hItem, STATS_GOLD, 0);
	else if (ITEMSGetTypeStackable(hItem))
	{
		nQuantity = StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
#line 3168
		D2ASSERT(nQuantity >= 0);
		ptCreate->nQuantity = nQuantity;
	}
	ptCreate->wCreateFlags = 1;
	ptCreate->ptSeed = &hItem->tSeed;
	ptCreate->dwSeed = hItem->dwInitSeed;
	ptCreate->dwItemSeed = ITEMSGetItemSeedValue(hItem);
	ptCreate->dwFileIndex = ITEMSDataGetUniqueOrSetRow(hItem);
	ptCreate->dwFlags = ITEMSDataGetFlags(hItem);
	ptCreate->nDurability = StatsUnitGetValue(hItem, STATS_DURABILITY, 0);
	ptCreate->nMaxDurability = StatsUnitGetBaseValue(hItem, STATS_MAXDURABILITY, 0);
	ptCreate->dwFileIndex = ITEMSDataGetUniqueOrSetRow(hItem);
	ptCreate->dwRecreate = 0;
	if (ITEMSGetType(hItem) == ITEMTYPE_EAR)
	{
		strcpy(ptCreate->szName, ITEMSGetNameBuffer(hItem));
		ptCreate->bEarLevel = ITEMSDataGetEarLevel(hItem);
	}
#line 3192
	else if (ITEMSDataTestFlagsDebug(hItem, 16777216, __LINE__, D2_THIS_FILE))
		strcpy(ptCreate->szName, ITEMSGetNameBuffer(hItem));
}

int __fastcall ITEMSCalcExpireFrame(GAME *ptGame, UNIT *hItem);

/* FIT (name ours): the load in ITEMSRemoveExpired has the register of a reader that takes NULL; the field read directly, a plain reader and four with a type test give another one */
__inline ITEMDATA *ITEMSReadExpireData(UNIT *hItem)
{
	if (hItem == NULL)
		return NULL;
	return hItem->uTypeData.ptItemData;
}

void __fastcall ITEMSPlaceInRoom(GAME *ptGame, UNIT *hUnit, UNIT *hItem, GAMEROOM *hRoom, int nX, int nY);
void ITEMSPlaceInRoomInline(GAME *ptGame, UNIT *hUnit, UNIT *hItem, GAMEROOM *hRoom, int nX, int nY);

void __fastcall ITEMSDropGoldPiles(GAME *ptGame, UNIT *hUnit, DWORD dwGold)
{
	COLPOINT tPos, tSpawn;
	GAMEROOM *hRoom;
	UNIT *hGold;
	DWORD dwAll, dwTotal;
	int nPile;
	int nGoldIndex;

	if (!ItemTblsFindItemByCode(ITEMCODE_GOLD, &nGoldIndex))
		return;
	hRoom = UnitGetPathRoom(hUnit);
	dwTotal = 0;
	dwAll = dwGold;
	while (dwTotal < dwAll)
	{
		if (dwGold > 2000000000)
			nPile = 2000000000;
		else
			nPile = dwGold;
		dwTotal += nPile;
		dwGold -= nPile;
		UnitGetPosition(hUnit, &tPos);
		hRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
		if (hRoom != NULL)
		{
			hGold = ITEMSCreate(hUnit, nGoldIndex, ptGame, 4, ITEMQUAL_NORMAL, 1, 1, 1, FALSE, 0, 0);
			if (hGold != NULL)
			{
				UnitStatSet(hGold, STATS_GOLD, nPile);
				ITEMSPlaceInRoomInline(ptGame, hUnit, hGold, hRoom, tSpawn.nX, tSpawn.nY);
			}
		}
	}
}

void __fastcall ITEMSAddGold(GAME *ptGame, UNIT *hUnit, DWORD dwAmount)
{
	DWORD dwMax, dwGold;

	dwMax = UnitCalcGoldLimit(hUnit);
	dwGold = StatsUnitGetValue(hUnit, STATS_GOLD, 0);
	if (dwGold == dwMax)
	{
		ITEMSDropGoldPiles(ptGame, hUnit, dwAmount);
		return;
	}
	if (dwGold + dwAmount > dwMax)
	{
		UnitStatAdd(hUnit, STATS_GOLD, dwMax - dwGold);
		ITEMSDropGoldPiles(ptGame, hUnit, dwGold - dwMax + dwAmount);
		return;
	}
	UnitStatAdd(hUnit, STATS_GOLD, dwAmount);
}

void __fastcall ITEMSDropEar(GAME *ptGame, UNIT *hUnit)
{
	COLPOINT tPos, tSpawn;
	GAMEROOM *hRoom;
	UNIT *hEar;
	int nEarIndex;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return;
	if (!ItemTblsFindItemByCode(ITEMCODE_EAR, &nEarIndex))
		return;
	UnitGetPosition(hUnit, &tPos);
	hRoom = UnitGetPathRoom(hUnit);
	hRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
	if (!hRoom)
		return;
	hEar = ITEMSCreate(hUnit, nEarIndex, ptGame, 4, ITEMQUAL_NORMAL, 1, 1, StatsUnitGetValue(hUnit, STATS_LEVEL, 0), FALSE, 0, 0);
	if (hEar == NULL)
		return;
	ITEMSPlaceInRoomInline(ptGame, NULL, hEar, hRoom, tSpawn.nX, tSpawn.nY);
}

DWORD __fastcall ITEMSGetHealingPotion(UNIT *hUnit)
{
	GAMEROOM *hRoom;
	GAME *ptGame;
	BYTE bAct;

	hRoom = UnitGetPathRoom(hUnit);
#line 3320
	D2ASSERT(hRoom);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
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

	hRoom = UnitGetPathRoom(hUnit);
#line 3351
	D2ASSERT(hRoom);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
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

	hRoom = UnitGetPathRoom(hItem);
	pbData = abBuffer;
	nSize = ITEMSPackItem(hItem, abBuffer, sizeof(abBuffer), TRUE, TRUE, FALSE);
	ITEMSUnpackBrief(abBuffer, nSize, TRUE, &tBrief);
	hNewItem = ITEMSCreateFromBuffer(ptGame, hRoom, pbData, nSize, TRUE, &tBrief, &nUsed, 96);
	if (!hNewItem)
		return NULL;
	pbData += nUsed;
	nSize -= nUsed;
	ITEMSDataSetFlags(hNewItem, 524288, 1);
	ITEMSDataSetFlags(hNewItem, 8192, 0);
	if (fSockets && tBrief.nSockets)
	{
		nSockets = tBrief.nSockets;
		for (i = 0; i < nSockets; i++)
		{
			ITEMSUnpackBrief(pbData, nSize, TRUE, &tBrief);
			hNewItemItem = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize, TRUE, &tBrief, &nUsed, 96);
			if (!hNewItemItem)
				return NULL;
			pbData += nUsed;
			nSize -= nUsed;
			UnitSetMode(hNewItemItem, 4);
			if (!ITEMSModeSocketGem(ptGame, hNewItem, UnitGetId(hNewItemItem), UnitGetId(hNewItem), &nResult, FALSE, TRUE, FALSE))
			{
#line 3438
				D2ASSERT(0);
			}
			ITEMSDataSetFlags(hNewItemItem, 524288, 1);
			ITEMSDataSetFlags(hNewItemItem, 8192, 0);
			ITEMSDataSetCmdFlags(hNewItemItem, 1, 0);
		}
	}
	ITEMSDataSetFlags(hItem, 134217728, 1);
	ITEMSStartRepair(ptGame, hNewItem);
	ITEMSStartReplenish(ptGame, hNewItem);
	INVENTORYModeClearItemFlags(ptGame, hNewItem);
	ITEMSDataSetCmdFlags(hNewItem, 1, 0);
	return hNewItem;
}

void __fastcall ITEMSStartRepair(GAME *ptGame, UNIT *hItem)
{
	int nRate, nFrames, nFrame;

	nRate = StatsUnitGetValue(hItem, STATS_ITEM_REPLENISH_DURABILITY, 0);
	if (nRate)
	{
		nFrame = EventGetFirstFrame(ptGame, hItem, 3);
		if (!nFrame)
		{
			nFrames = 2500 / nRate + 1;
			nFrame = ptGame->nFrame + nFrames;
			EventAdd(ptGame, hItem, EVENT_REGENERATE, nFrame, 0, 0);
		}
	}
}

void __fastcall ITEMSStartReplenish(GAME *ptGame, UNIT *hItem)
{
	int nRate, nFrames, nFrame;

	nRate = StatsUnitGetValue(hItem, STATS_ITEM_REPLENISH_QUANTITY, 0);
	if (nRate)
	{
		nFrame = EventGetFirstFrame(ptGame, hItem, 3);
		if (!nFrame)
		{
			nFrames = 2500 / nRate + 1;
			nFrame = ptGame->nFrame + nFrames;
			EventAdd(ptGame, hItem, EVENT_REGENERATE, nFrame, 0, 0);
		}
	}
}

static inline int ITEMSTreasurePlayers(GAME *ptGame, UNIT *hUnit, UNIT *hKiller)
{
	UNIT *hPlayer;
	int nPlayers, nMade;

	hPlayer = hKiller;
	if (hPlayer != NULL && UnitGetType(hPlayer) != UNIT_PLAYER)
		hPlayer = AiGetOwner(hKiller);
	nPlayers = 1;
	if (UnitGetType(hPlayer) == UNIT_PLAYER)
		nPlayers = PartyCountLivingInLevel(ptGame, hPlayer);
	nPlayers = D2Min(D2Max(nPlayers, 1), 8);
	nPlayers += (PlayerCountAlive(ptGame) - nPlayers) / 2;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		nMade = StatsUnitGetValue(hUnit, STATS_MONSTER_PLAYERCOUNT, 0);
		if (nMade < 1)
			nMade = 1;
		if (nPlayers >= nMade)
			nPlayers = nMade;
	}
	return nPlayers;
}

static inline int ITEMSTreasureNoDrop(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, int nNoDrop, int nTotal)
{
	double dChance, dNoDrop;
	int nPlayers, i;

	nPlayers = ITEMSTreasurePlayers(ptGame, hUnit, hKiller);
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

static inline int ITEMSGetFindStat(UNIT *hUnit)
{
	UNIT *hOwner;
	int nValue;

	if (hUnit == NULL)
		return 0;
	switch ((int)UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		nValue = StatsGetTotalValue(hUnit, STATS_ITEM_MAGICBONUS, 0);
		hOwner = AiGetOwner(hUnit);
		if (hOwner != NULL)
			nValue += StatsGetTotalValue(hOwner, STATS_ITEM_MAGICBONUS, 0);
		return nValue;
	}
	return 0;
}

static __inline ITEMTYPESTXT *ITEMSGetItemTypeRow(int eType)
{
	if (eType >= 0 && eType < sgptDataTables->nNumItemTypes)
		return sgptDataTables->ptItemTypesTxt + eType;
	return NULL;
}

int ITEMSFindDiminished(int nFind, int nFactor, int nScale)
{
	if (nFind <= 110)
		return nFind;
	nFind -= 100;
	nScale *= nFind;
	nFind += nFactor;
	return nScale / nFind + 100;
}

static inline DWORD ITEMSRollTreasureQuality(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, int nItem, int nLevel, TREASUREQUALITY *ptQuality)
{
	ITEMSTXT *ptItemStats;
	ITEMTYPESTXT *ptItemType;
	ITEMRATIOTXT *ptRatio;
	int nFind, nChance, nDiv;
	BOOL fFind;

	fFind = FALSE;
	ptItemStats = ItemTblsGetItemStats(nItem);
	if (ptItemStats == NULL)
		return 0;
	ptItemType = ITEMSGetItemTypeRow(ITEMSGetTypeNoCheck(nItem));
	if (ptItemType == NULL)
		return 0;
	if (ptItemType->normal)
		return ITEMQUAL_NORMAL;
	if (ptItemStats->unique)
		return ITEMQUAL_UNIQUE;
	if (ptItemType->magic && ptItemStats->quest)
		return ITEMQUAL_UNIQUE;
	ptRatio = ItemTblsGetItemRatio(nItem, ptGame->bDifficultyLevel, 100);
#line 3623
	D2ASSERT(ptRatio);
	nLevel -= ptItemStats->level;
	nFind = ITEMSGetFindStat(hKiller);
	if (nFind == 0 || nFind > -100)
	{
		if (nFind)
			fFind = TRUE;
		nFind += 100;
		nChance = (ptRatio->Unique - nLevel / ptRatio->UniqueDivisor) * 128;
		if (fFind)
		{
			nDiv = ITEMSFindDiminished(nFind, 250, 250);
			if (nDiv)
				nChance = nChance * 100 / nDiv;
		}
		nChance = max(nChance, ptRatio->UniqueMin);
		nChance -= nChance * ptQuality->aw[3] / 1024;
		if (nChance <= 0)
			return ITEMQUAL_UNIQUE;
		if (ITEMSRandom(&hUnit->tSeed, nChance) < 128)
			return ITEMQUAL_UNIQUE;
		nChance = (ptRatio->Set - nLevel / ptRatio->SetDivisor) * 128;
		if (fFind)
		{
			nDiv = ITEMSFindDiminished(nFind, 500, 500);
			if (nDiv)
				nChance = nChance * 100 / nDiv;
		}
		nChance = max(nChance, ptRatio->SetMin);
		nChance -= nChance * ptQuality->aw[2] / 1024;
		if (nChance <= 0)
			return ITEMQUAL_SET;
		if (ITEMSRandom(&hUnit->tSeed, nChance) < 128)
			return ITEMQUAL_SET;
		if (ptItemType->rare)
		{
			nChance = (ptRatio->Rare - nLevel / ptRatio->RareDivisor) * 128;
			if (fFind)
			{
				nDiv = ITEMSFindDiminished(nFind, 600, 600);
				if (nDiv)
					nChance = nChance * 100 / nDiv;
			}
			nChance = max(nChance, ptRatio->RareMin);
			nChance -= nChance * ptQuality->aw[1] / 1024;
			if (nChance <= 0)
				return ITEMQUAL_RARE;
			if (ITEMSRandom(&hUnit->tSeed, nChance) < 128)
				return ITEMQUAL_RARE;
		}
		if (ptItemType->magic)
			return ITEMQUAL_MAGIC;
		nChance = (ptRatio->Magic - nLevel / ptRatio->MagicDivisor) * 128;
		if (fFind)
			nChance = nChance * 100 / nFind;
		nChance = max(nChance, ptRatio->MagicMin);
		nChance -= nChance * ptQuality->aw[0] / 1024;
		if (nChance <= 0)
			return ITEMQUAL_MAGIC;
		if (ITEMSRandom(&hUnit->tSeed, nChance) < 128)
			return ITEMQUAL_MAGIC;
	}
	nChance = (ptRatio->HiQuality - nLevel / ptRatio->HiQualityDivisor) * 128;
	if (nChance <= 0)
		return ITEMQUAL_HIQUALITY;
	if (ITEMSRandom(&hUnit->tSeed, nChance) < 128)
		return ITEMQUAL_HIQUALITY;
	nChance = (ptRatio->Normal - nLevel / ptRatio->NormalDivisor) * 128;
	if (nChance <= 0)
		return ITEMQUAL_NORMAL;
	if (ITEMSRandom(&hUnit->tSeed, nChance) < 128)
		return ITEMQUAL_NORMAL;
	return ITEMQUAL_LOW;
}

static inline UNIT *ITEMSTreasureCreate(int nItem, UNIT *hUnit, GAME *ptGame, DWORD dwQuality, DWORD dwFileIndex, DWORD dwRollFlags)
{
	ITEMCREATE tCreate;
	COLPOINT tPos, tSpawn;
	GAMEROOM *hSpawnRoom;

	if (nItem < 0)
		return NULL;
	UnitGetPosition(hUnit, &tPos);
	hSpawnRoom = ITEMSFindDropSpot(UnitGetPathRoom(hUnit), &tPos, &tSpawn, 1);
	if (hSpawnRoom == NULL)
		return NULL;
	memset(&tCreate, 0, sizeof(ITEMCREATE));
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
	tCreate.dwQuality = dwQuality;
	tCreate.nLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
	tCreate.dwFileIndex = dwFileIndex;
	if (UnitGetType(hUnit) == UNIT_MONSTER && UnitGetClass(hUnit) == 391)
		tCreate.dwRollFlags = 1;
	tCreate.dwRollFlags |= dwRollFlags;
	return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00558990) */
void __fastcall ITEMSNothing(GAME *ptGame, UNIT *hUnit)
{
}

static inline void ITEMSApplyGoldFind(UNIT *hItem, UNIT *hKiller)
{
	UNIT *hOwner;
	int nFind;

	if (hKiller == NULL || hItem == NULL)
		return;
	if (ITEMSGetType(hItem) != ITEMTYPE_GOLD)
		return;
	nFind = StatsGetTotalValue(hKiller, STATS_ITEM_GOLDBONUS, 0) + 100;
	hOwner = AiGetOwner(hKiller);
	if (hOwner != NULL)
		nFind += StatsGetTotalValue(hOwner, STATS_ITEM_GOLDBONUS, 0);
	UnitStatSet(hItem, STATS_GOLD, (StatsUnitGetValue(hItem, STATS_GOLD, 0) * nFind) / 100);
}

void __fastcall ITEMSDropTreasureClass(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, TREASURECLASSREC *ptTC, DWORD dwQuality, int nLevel, BOOL fAlways, UNIT **ptItems, int *pnItems, int nMaxItems)
{
	TREASURECLASSSTACK atStack[MAX_TREASURECLASS_STACK];
	TREASURECLASSREC *ptNewTC;
	ITEMSTXT *ptItemStats;
	UNIT *hItem;
	BOOL fExpansion;
	DWORD dwItemQuality;
	DWORD dwRolled;
	int nItems, nTCStackTop, nOldTop, nPicks, nLeft, nLow, nHigh, nTotal, nNoDrop, nRoll, nNode;
	WORD wItem;
	int nRange;
	double dChance, dNoDrop;
	int nPlayers, i;
	int nQuestTries;
	DWORD dwFileIndex, dwRollFlags;

	fExpansion = ptGame->fExpansion;
	nQuestTries = 0;
#line 3796
	D2ASSERT(ptTC);
	if (!pnItems)
		pnItems = &nItems;
	*pnItems = 0;
	if (!ptItems && nMaxItems <= 0)
		nMaxItems = 6;
#line 3806
	D2ASSERT(!ptItems || nMaxItems);
	atStack[0].ptTC = ptTC;
	atStack[0].nPicks = ABS(ptTC->nPicks);
	atStack[0].nPicks = max(atStack[0].nPicks, 1);
	atStack[0].tQuality = *(TREASUREQUALITY *)ptTC->awQuality;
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
				{
					nPlayers = ITEMSTreasurePlayers(ptGame, hUnit, hKiller);
					if (nPlayers > 1)
					{
						dChance = (double)nNoDrop / (double)(nNoDrop + nTotal);
						dNoDrop = dChance;
						for (i = 1; i < nPlayers; i++)
							dNoDrop *= dChance;
						dNoDrop = 1.0 - dNoDrop;
						if (dNoDrop != 0.0)
							nNoDrop = (int)((1.0 - dNoDrop) * nTotal / dNoDrop);
						else
							nNoDrop = 0;
					}
				}
				if (!fAlways)
					nRange = nNoDrop + nTotal;
				nRoll = SeedRoll(&hUnit->tSeed, nRange);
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
				nRoll = ABS(ptTC->nPicks);
				nRoll -= nPicks;
				if (nRoll >= nTotal)
					break;
			}
			nLeft = nPicks - 1;
			atStack[nTCStackTop].nPicks = nLeft;
			if (fExpansion)
			{
				nLow = 0;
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
				for (nNode = 0; nNode < ptTC->nNumEntries; nNode++)
				{
					if (!(ptTC->ptEntries[nNode].bFlags & TCNODE_EXPANSION) && (nNode >= ptTC->nNumEntries - 1 || ptTC->ptEntries[nNode + 1].nClassicProb > nRoll))
						break;
				}
			}
			if (nNode >= ptTC->nNumEntries)
				continue;
			if (ptTC->ptEntries[nNode].bFlags & TCNODE_TREASURECLASS)
			{
				ptNewTC = MonsterTblsGetTreasureClassRec(ptTC->ptEntries[nNode].wIndex, 0);
				nOldTop = nTCStackTop;
				if (nLeft > 0)
					nTCStackTop++;
#line 3972
				D2ASSERT(nTCStackTop < MAX_TREASURECLASS_STACK);
				atStack[nTCStackTop].ptTC = ptNewTC;
				atStack[nTCStackTop].nPicks = ABS(ptNewTC->nPicks);
				atStack[nTCStackTop].nPicks = max(atStack[nTCStackTop].nPicks, 1);
				for (int j = 0; j < 6; j++)
				{
					if (!atStack[nOldTop].tQuality.aw[j])
						atStack[nTCStackTop].tQuality.aw[j] = ptNewTC->awQuality[j];
					else if (ptNewTC->awQuality[j] > atStack[nOldTop].tQuality.aw[j])
						atStack[nTCStackTop].tQuality.aw[j] = ptNewTC->awQuality[j];
					else
						atStack[nTCStackTop].tQuality.aw[j] = atStack[nOldTop].tQuality.aw[j];
				}
				continue;
			}
			wItem = ptTC->ptEntries[nNode].wIndex;
			if (wItem == 65535)
				continue;
			if (!fExpansion)
			{
				ptItemStats = ItemTblsGetItemStats(wItem);
				if (!ptItemStats)
					continue;
				if (ptItemStats->version >= 100)
					continue;
				for (int j = 0; j < 6; j++)
				{
					if (ptTC->ptEntries[nNode].awQuality[j] > atStack[nTCStackTop].tQuality.aw[j])
						atStack[nTCStackTop].tQuality.aw[j] = ptTC->ptEntries[nNode].awQuality[j];
				}
			}
			dwFileIndex = 0;
			if (ptTC->ptEntries[nNode].bFlags & TCNODE_UNIQUE)
			{
				dwItemQuality = ITEMQUAL_UNIQUE;
				dwFileIndex = ptTC->ptEntries[nNode].wSpecial + 1;
			}
			else if (ptTC->ptEntries[nNode].bFlags & TCNODE_SET)
			{
				dwItemQuality = ITEMQUAL_SET;
				dwFileIndex = ptTC->ptEntries[nNode].wSpecial + 1;
			}
			else if (dwQuality)
				dwItemQuality = dwQuality;
			else
			{
				dwRolled = ITEMSRollTreasureQuality(ptGame, hUnit, hKiller, wItem, nLevel, &atStack[nTCStackTop].tQuality);
				dwItemQuality = dwRolled;
			}
			dwRollFlags = 0;
			if (atStack[nTCStackTop].tQuality.aw[4] > 0 && (SeedStep(&hUnit->tSeed) & 1023) < atStack[nTCStackTop].tQuality.aw[4])
				dwRollFlags = 4;
			if (atStack[nTCStackTop].tQuality.aw[5] > 0 && (SeedStep(&hUnit->tSeed) & 1023) < atStack[nTCStackTop].tQuality.aw[5])
				dwRollFlags |= 16;
			if (!ptGame->fExpansion && ITEMSGetTypeThrowableNoCheck(ITEMSGetTypeNoCheck(wItem)))
			{
				if (nQuestTries++ < 10)
				{
					atStack[nTCStackTop].nPicks++;
					continue;
				}
				wItem = ItemTblsFindItemIndexByCode(' dsl');
			}
			hItem = ITEMSTreasureCreate(wItem, hUnit, ptGame, dwItemQuality, dwFileIndex, dwRollFlags);
			if (!hItem)
				continue;
			if (ITEMSIsA(hItem, 4) && ptTC->ptEntries[nNode].wSpecial)
			{
				UnitStatSet(hItem, 14, (StatsUnitGetValue(hItem, 14, 0) * ptTC->ptEntries[nNode].wSpecial) >> 8);
			}
			if (ptItems)
				ptItems[*pnItems] = hItem;
			(*pnItems)++;
			if (*pnItems >= nMaxItems)
				return;
			ITEMSApplyGoldFind(hItem, hKiller);
		}
	} while (nTCStackTop);
}

void __fastcall ITEMSDropTreasureClassIndex(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, WORD nTC, DWORD dwQuality, int nLevel, BOOL fAlways, UNIT **ptItems, int *pnItems, int nMaxItems)
{
	TREASURECLASSREC *ptTC;
	MONSTATS *ptMonster;
	int nMonsterLevel;

	nMonsterLevel = 0;
	if (ptGame->fExpansion && ptGame->bDifficultyLevel > 0 && UnitGetType(hUnit) == UNIT_MONSTER)
	{
		ptMonster = MonStatsGetRec(UnitGetClass(hUnit));
		if (ptMonster != NULL && !(gdwBitMasks[MONSTATS_FLAG_noRatio] & ptMonster->abFlags[0]) && !(gdwBitMasks[MONSTATS_FLAG_boss] & ptMonster->abFlags[0]))
			nMonsterLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	}
	ptTC = MonsterTblsGetTreasureClassRec(nTC, nMonsterLevel);
	if (ptTC != NULL)
		ITEMSDropTreasureClass(ptGame, hUnit, hKiller, ptTC, dwQuality, nLevel, fAlways, ptItems, pnItems, nMaxItems);
}

int __fastcall ITEMSCalcExpireFrame(GAME *ptGame, UNIT *hItem)
{
	int nQuality, nGold;

	if (ITEMSGetTypeQuest(hItem))
		return 0;
	nQuality = ITEMSDataGetModType(hItem);
	if (nQuality != ITEMQUAL_MAGIC)
	{
		if (nQuality > ITEMQUAL_MAGIC && nQuality <= ITEMQUAL_TEMPERED)
			return ptGame->nFrame + 45000;
		if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
		{
			nGold = StatsUnitGetValue(hItem, STATS_GOLD, 0);
			if (nGold > 10000)
				return ptGame->nFrame + 45000;
			return ptGame->nFrame + 15000;
		}
		if (ITEMSIsGem(hItem))
			return ptGame->nFrame + 30000;
		return ptGame->nFrame + 15000;
	}
	return ptGame->nFrame + 30000;
}

void ITEMSPlaceInRoomInline(GAME *ptGame, UNIT *hUnit, UNIT *hItem, GAMEROOM *hRoom, int nX, int nY)
{
	if (hRoom == NULL)
		return;
	UnitInitPosition(hItem, hRoom, nX, nY);
	UnitSetCollision(hItem, hRoom, nX, nY);
	AddUnitToRoom(hItem, hRoom);
	UnitSetFlag0(hItem, 4098);
	UnitSetMode(hItem, ITEMMODE_ONGROUND);
	ITEMSDataSetPage(hItem, 255);
	UnitSetFlag0(hItem, UNITFLAG0_KEEP);
	hItem->uTypeData.ptItemData->nRemoveFrame = ITEMSCalcExpireFrame(ptGame, hItem);
	if (hUnit != NULL)
		QuestsItemDropped(ptGame, hUnit, hItem);
}

void __fastcall ITEMSFreeOnGround(GAME *ptGame, UNIT *hItem)
{
	GAMEROOM *hRoom;

	if (!hItem)
		return;
	hRoom = UnitGetPathRoom(hItem);
	if (hRoom)
	{
		DungeonRoomAddNode(hRoom, UnitGetType(hItem), UnitGetId(hItem));
		UnitClearCollision(hItem);
		UnitRoomRemoveUnit(hItem);
	}
	hItem->dwFlags0 &= ~2;
	ITEMSFree(ptGame, hItem);
}

void __fastcall ITEMSPlaceInRoom(GAME *ptGame, UNIT *hUnit, UNIT *hItem, GAMEROOM *hRoom, int nX, int nY)
{
	ITEMSPlaceInRoomInline(ptGame, hUnit, hItem, hRoom, nX, nY);
}

void __fastcall ITEMSRemoveExpired(GAME *ptGame, int nAct)
{
	GAMEROOM *hRoom;
	UNIT *hUnit, *hItem;
	ITEMDATA *ptItemData;
	int nFrame, nRemoveFrame;

	if (ptGame->ptAct[nAct] == NULL)
		return;
	nFrame = ptGame->nFrame;
	for (hRoom = DungeonActGetFirstRoom(ptGame->ptAct[nAct]); hRoom != NULL; hRoom = hRoom->ptActNext)
	{
		hUnit = hRoom->ptUnitFirst;
		while (hUnit != NULL)
		{
			hItem = hUnit;
			hUnit = hUnit->ptRoomNext;
			if (UnitGetType(hItem) != UNIT_ITEM)
				continue;
			ptItemData = ITEMSReadExpireData(hItem);
			nRemoveFrame = ptItemData->nRemoveFrame;
			if (nRemoveFrame == 0 || nRemoveFrame > nFrame)
				continue;
			ITEMSFreeOnGround(ptGame, hItem);
		}
	}
}

void __fastcall ITEMSRemoveRuneWord(GAME *ptGame, UNIT *hItem)
{
	void *ptStats;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return;
	if (!(ITEMSDataGetFlags(hItem) & 67108864))
		return;
	ITEMSDataSetFlags(hItem, ITEMFLAG_RUNEWORD, 0);
	ITEMSDataSetMagicPrefixAt(hItem, 0, 0);
	ptStats = StatsGetListWithStateOrFlag(hItem, 171, 64);
	if (ptStats == NULL)
		return;
	StatsUnitUnlinkList(hItem, ptStats);
	StatsListFree(ptStats);
}
