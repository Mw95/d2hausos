/* The statement logic of the functions of the cube, PlrTradeRestoreInventory, PlrTradeCanAddItem, PlrTradeCopyName, PlrTradeMoveItems, PlrTradeCommand, PlrTradeCubeCheckInput and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\Player\\PlrTrade.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../QUESTS/a1q4.h"
#include "../QUESTS/a3q3.h"
#include "Player.h"
#include "PlrSave.h"
#include "PlrTrade.h"
#include "../UNIT/SUnit.h"
#include "../QUESTS/a2q2.h"
#include "../QUESTS/a4q2.h"
inline void __fastcall UnitStatAdd(UNIT *hUnit, int nStat, int nValue);
static void __fastcall PlrTradeSendUnitGone(GAME *ptGame, UNIT *hPlayer, void *pArg);

static void __fastcall PlrTradeReset(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2);

static BYTE __fastcall PlrTradeMoveItems(GAME *ptGame, UNIT *hFrom, UNIT *hTo);

#define CUBEOUT_ITEM		0xFC
#define CUBEOUT_TYPE		0xFD
#define CUBEOUT_USEITEM		0xFE
#define CUBEOUT_USETYPE		0xFF
#define CODE_NONE		0x20202020
#define INVPAGE_TRADE		2
#define INVPAGE_CUBE		3
#define TRADE_DATA_SIZE		8192
#define SAVE_VERSION		96

WORD __fastcall ITEMSChooseRareAffix(UNIT *hItem, BOOL fPrefix);

#define CUBE_MAX_ITEMS		48

struct CUBESETUP
{
 	UNIT		*hItem;
 	DWORD		dwClassId;
 	int			nLevel;
};
typedef struct CUBESETUP CUBESETUP;

struct CUBEPROPERTY
{
 	int			nMod;
 	int			nParam;
 	int			nMin;
 	int			nMax;
};
typedef struct CUBEPROPERTY CUBEPROPERTY;

typedef BOOL (__fastcall *PFNCUBEFUNCTION)(GAME *ptGame, UNIT *hUnit);

BOOL __fastcall PlrTradeCubeCowPortal(GAME *ptGame, UNIT *hUnit);

static const PFNCUBEFUNCTION sgapfnCubeFunctions[2] = { NULL, PlrTradeCubeCowPortal };

static DWORD sgdwTradeUnread = 0;	/* STAND-IN: dead data: 4 bytes of 1.10's .bss that nothing refers to (0x6fd4dc2c) */
static BOOL sgfCubeAllRecipes = FALSE;

int __fastcall PlrSaveOperateStash(OBJOPERATE *pObjectParam)
{
	void *hRoom;

	if (pObjectParam->dwClassId == 267)
	{
		hRoom = UnitGetPathRoom(pObjectParam->hPlayer);
		if (hRoom)
			if (DungeonRoomIsTown(hRoom))
			{
				hRoom = UnitGetPathRoom(pObjectParam->hObject);
				if (hRoom)
					if (DungeonRoomIsTown(hRoom))
					{
						SUnitSetInteract(pObjectParam->hPlayer, 2, UnitGetId(pObjectParam->hObject));
#line 84
						SCmdSendTradeEvent(SUnitGetClient(pObjectParam->hPlayer, D2_THIS_FILE, __LINE__), 16);
						ITEMSModeResetBookSkills(pObjectParam->ptGame, pObjectParam->hPlayer);
					}
			}
	}
	return 0;
}

#define CUBETESTSTAT(ptRow, hUnit, pfnGet, op) \
	if (ptRow->param >= 0 && ptRow->param <= sgptDataTables->nNumStats) \
	{ \
		nValue = ptRow->value; \
		ptStat = ItemStatCostGetRec(ptRow->param); \
		if (ptStat == NULL) \
			continue; \
		nValue >>= ptStat->valshift; \
		if (pfnGet(hUnit, ptRow->param, 0) op nValue) \
			continue; \
	} \
	break;

BOOL __fastcall PlrTradeCubeCheckInput(GAME *ptGame, void *hInventory, CUBEMAINTXT *ptRecipe, int nInput, CUBESETUP *ptSetup, int *anUsed)
{
	CUBEITEM *ptIn;
	ITEMSTXT *ptInputStats;
	ITEMSTXT *ptItemStats;
	ITEMSTXT *ptUpgradeStats;
	ITEMSTATCOSTTXT *ptStat;
	void *ptNode;
	UNIT *hItem;
	DWORD dwCode;
	BOOL fSingle;
	int nCount, nNumber, nItems, nValue, nClassId, i;

	if (hInventory == NULL)
		return FALSE;
	ptIn = &ptRecipe->tInput[nInput];
	if (!(ptIn->wFlags & 3))
		return TRUE;
	fSingle = TRUE;
	nCount = 0;
	nNumber = ptIn->bQuantity;
	if (nNumber <= 0)
		nNumber = 1;
	ptInputStats = NULL;
	if ((ptIn->wFlags & 1) && ptIn->wClass != 0xFFFF)
		ptInputStats = ItemTblsGetItemStats(ptIn->wClass);
	nItems = 0;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; )
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNode = INVENTORYNodeGetNext(ptNode);
		if (hItem == NULL || ITEMSDataGetPage(hItem) != INVPAGE_CUBE)
			continue;
		nItems++;
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats == NULL)
			continue;
		dwCode = ITEMSGetTypeCode(hItem);
		if (ptIn->wFlags & 1)
		{
			if (ptIn->wClass != 0xFFFF)
			{
				if (ptIn->wFlags & 128)
				{
					if (dwCode == ptItemStats->normcode)
					{
						if (ptInputStats->code != ptItemStats->normcode)
							continue;
					}
					else if (dwCode == ptItemStats->ubercode)
					{
						if (ptInputStats->code != ptItemStats->normcode && ptInputStats->code != ptItemStats->ubercode)
							continue;
					}
					else if (dwCode == ptItemStats->ultracode)
					{
						if (ptInputStats->code != ptItemStats->normcode && ptInputStats->code != ptItemStats->ubercode && ptInputStats->code != ptItemStats->ultracode)
							continue;
					}
					else
						continue;
				}
				else if (ptIn->wClass != UnitGetClass(hItem))
					continue;
			}
		}
		else if (ptIn->wFlags & 2)
		{
			if (!ITEMSIsA(hItem, ptIn->wClass))
				continue;
		}
		if (ptIn->bQuality && ITEMSDataGetModType(hItem) != ptIn->bQuality)
		{
			if (ptIn->bQuality == 9)
				StatsUnitGetFullCount(hItem);
			continue;
		}
		if ((ptIn->wFlags & 64) && ITEMSDataGetUniqueOrSetRow(hItem) != ptIn->wUnique - 1)
			continue;
		if (ptIn->wFlags & 4)
		{
			if (ITEMSCurGemSockets(hItem) > 0)
				continue;
		}
		else if (ptIn->wFlags & 8)
		{
			if (ITEMSCurGemSockets(hItem) <= 0)
				continue;
		}
		if (ptIn->wFlags & 32)
		{
			if (ITEMSTestEthereal(hItem))
				continue;
		}
		else if (ptIn->wFlags & 16)
		{
			if (!ITEMSTestEthereal(hItem))
				continue;
		}
		if (ptIn->wFlags & 0x100)
		{
			if (dwCode != ptItemStats->normcode)
				continue;
		}
		else if (ptIn->wFlags & 0x200)
		{
			if (dwCode != ptItemStats->ubercode)
				continue;
		}
		else if (ptIn->wFlags & 0x400)
		{
			if (dwCode != ptItemStats->ultracode)
				continue;
		}
		if ((ptIn->wFlags & 0x800) && (ITEMSDataGetFlags(hItem) & 0x4000000))
			continue;
		if (ptRecipe->op == 28 && ptItemStats->quest && ptItemStats->questdiffcheck && StatsUnitGetValue(hItem, STATS_QUESTITEMDIFFICULTY, 0) < ptGame->bDifficultyLevel)
			continue;
		if (!nInput && (ptRecipe->tOutput[0].bType == CUBEOUT_USETYPE || ptRecipe->tOutput[0].bType == CUBEOUT_USEITEM) && (ptRecipe->tOutput[0].tItem.wFlags & 2) && !ITEMSGetTypeGemSockets(hItem))
			continue;
		if (nItems < CUBE_MAX_ITEMS && anUsed[nItems - 1])
			continue;
		if (!nInput)
		{
			if (ptRecipe->op)
			{
				switch (ptRecipe->op)
				{
				case 15:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetValue, <)
				case 16:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetValue, >)
				case 17:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetValue, ==)
				case 18:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetValue, !=)
				case 19:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetBaseValue, <)
				case 20:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetBaseValue, >)
				case 21:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetBaseValue, ==)
				case 22:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetBaseValue, !=)
				case 23:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetBonusValue, <)
				case 24:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetBonusValue, >)
				case 25:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetBonusValue, ==)
				case 26:
					CUBETESTSTAT(ptRecipe, hItem, StatsUnitGetBonusValue, !=)
				case 27:
					if (ITEMSDataGetUniqueOrSetRow(hItem) == ptRecipe->value)
						continue;
					break;
				}
			}
			for (i = 0; i < CUBE_NUM_OUTPUTS; i++)
			{
				ptSetup[i].nLevel = ITEMSGetLevelId(hItem);
				if (ptRecipe->tOutput[0].tItem.wFlags & 1)
					ptSetup[i].hItem = hItem;
				if (ptRecipe->tOutput[0].bType == CUBEOUT_USETYPE)
				{
					ptSetup[i].hItem = hItem;
					ptSetup[i].dwClassId = UnitGetClass(hItem);
					if (ptRecipe->tOutput[0].tItem.wFlags & 128)
					{
						if (ptItemStats->ubercode != CODE_NONE)
						{
							nClassId = ExcelIndexGetIndexFromCode(sgptDataTables->ptItemsIndex, ptItemStats->ubercode, 0);
							if (nClassId >= 0)
							{
								ptUpgradeStats = ItemTblsGetItemStats(nClassId);
								if (ptUpgradeStats && (ptGame->fExpansion || ptUpgradeStats->version < 100))
									ptSetup[i].dwClassId = nClassId;
							}
						}
					}
					else if (ptRecipe->tOutput[0].tItem.wFlags & 0x100)
					{
						if (ptItemStats->ultracode != CODE_NONE)
						{
							nClassId = ExcelIndexGetIndexFromCode(sgptDataTables->ptItemsIndex, ptItemStats->ultracode, 0);
							if (nClassId >= 0)
							{
								ptUpgradeStats = ItemTblsGetItemStats(nClassId);
								if (ptUpgradeStats && (ptGame->fExpansion || ptUpgradeStats->version < 100))
									ptSetup[i].dwClassId = nClassId;
							}
						}
					}
				}
				else if (ptRecipe->tOutput[0].bType == CUBEOUT_USEITEM)
				{
					ptSetup[i].hItem = hItem;
					ptSetup[i].dwClassId = -1;
					if (ptRecipe->tOutput[0].tItem.wFlags & 128)
					{
						if (ptItemStats->ubercode != CODE_NONE)
						{
							nClassId = ExcelIndexGetIndexFromCode(sgptDataTables->ptItemsIndex, ptItemStats->ubercode, 0);
							if (nClassId >= 0)
							{
								ptUpgradeStats = ItemTblsGetItemStats(nClassId);
								if (ptUpgradeStats && (ptGame->fExpansion || ptUpgradeStats->version < 100))
									ptSetup[i].dwClassId = nClassId;
							}
						}
					}
					else if (ptRecipe->tOutput[0].tItem.wFlags & 0x100)
					{
						if (ptItemStats->ultracode != CODE_NONE)
						{
							nClassId = ExcelIndexGetIndexFromCode(sgptDataTables->ptItemsIndex, ptItemStats->ultracode, 0);
							if (nClassId >= 0)
							{
								ptUpgradeStats = ItemTblsGetItemStats(nClassId);
								if (ptUpgradeStats && (ptGame->fExpansion || ptUpgradeStats->version < 100))
									ptSetup[i].dwClassId = nClassId;
							}
						}
					}
				}
			}
		}
		if (nItems < CUBE_MAX_ITEMS)
			anUsed[nItems - 1] = TRUE;
		nCount++;
		if (ITEMSGetTypeStackable(hItem))
			fSingle = FALSE;
	}
	if (!fSingle)
		return nCount >= nNumber;
	return nCount == nNumber;
}

static BOOL PlrTradeCubeCheckInputs(GAME *ptGame, void *hInventory, CUBEMAINTXT *ptRecipe, CUBESETUP *ptSetup)
{
	int anUsed[CUBE_MAX_ITEMS];
	int i;

	if (hInventory == NULL || ptRecipe == NULL)
		return FALSE;
	memset(anUsed, 0, sizeof(anUsed));
	for (i = 0; i < CUBE_NUM_INPUTS; i++)
	{
		if (!PlrTradeCubeCheckInput(ptGame, hInventory, ptRecipe, i, ptSetup, anUsed))
			return FALSE;
	}
	return TRUE;
}

WORD __fastcall PlrTradeCubeGetRandomClass(GAME *ptGame, int nLevel, int nType)
{
	WORD awClasses[256];
	ITEMSTATSDATATBLDESC *ptItemStats;
	ITEMSTXT *ptRecord;
	int nClasses, nStart, nEnd, i;

	ptItemStats = ItemTblsGetItemStatsDesc();
	nClasses = 0;
#line 813
	D2ASSERT(ptItemStats);
	nStart = SeedRoll(&ptGame->tSeed, ptItemStats->nSize);
	nEnd = nStart - 1;
	if (nEnd < 0)
		nEnd = ptItemStats->nSize - 1;
	for (i = nStart; i != nEnd; )
	{
		if (nClasses >= 256)
			break;
		if (ITEMSIsAByIndex(i, nType))
		{
			ptRecord = &ptItemStats->ptItemStats[i];
			if (ptRecord->spawnable && (ptRecord->version < 100 || ptGame->wField50New >= 100) && ptRecord->level <= nLevel)
				awClasses[nClasses++] = (WORD)i;
		}
		i++;
		if (i >= ptItemStats->nSize)
			i = 0;
	}
	if (!nClasses)
		return 0;
	return awClasses[SeedRoll(&ptGame->tSeed, nClasses)];
}

BOOL __fastcall PlrTradeCubeCowPortal(GAME *ptGame, UNIT *hUnit)
{
	return A1Q4CastAtSpot(ptGame, hUnit);
}

static __inline int PlrTradeRemoveCubeItems(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	void *ptInventory;
	void *ptNode, *ptNext;
	UNIT *hItem;
	DWORD dwFlags;
	int nRemoved;

	nRemoved = 0;
	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return 0;
	for (ptNode = INVENTORYGetCategoryListHead(ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNext = INVENTORYNodeGetNext(ptNode);
		if (hItem && ITEMSDataGetPage(hItem) == INVPAGE_CUBE)
		{
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, TRUE);
			ITEMSDataSetPreviousPage(hItem, INVPAGE_CUBE);
			SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
			ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
			nRemoved++;
		}
	}
	return nRemoved;
}

__inline void UnitSetClassId(UNIT *ptUnit, int nClassId)
{
	if (ptUnit != NULL)
		ptUnit->dwClassId = nClassId;
}

UNIT *__fastcall PlrTradeCubeCreate(GAME *ptGame, UNIT *hUnit, CUBEMAINTXT *ptRecipe, CUBESETUP *ptSetup)
{
	UNIT *ahRemoved[18];
	UNIT *ahItem[CUBE_NUM_OUTPUTS];
	BOOL afUnsocket[CUBE_NUM_OUTPUTS];
	CUBEPROPERTY tProperty;
	ITEMCREATE tCreate;
	CUBEOUTPUTTXT *ptOutput;
	CUBEMODTXT *ptMod;
	CLIENT *ptClient;
	ITEMSTXT *ptItemStats;
	UNIT *hItem, *hInput, *hNew, *hSocketed;
	void *ptNode, *ptNext;
	BOOL fDone, fMods;
	WORD wPrefix, wSuffix, wUnique;
	BYTE bQuality;
	int nRemoved, nItemLevel, nLevel, nClassId, nRow, nUniqueRow, nSockets, nQuantity, nMaxDurability;
	int i, j;

	nRemoved = 0;
	fDone = FALSE;
	fMods = TRUE;
	memset(ahItem, 0, sizeof(ahItem));
	memset(afUnsocket, 0, sizeof(afUnsocket));
	for (i = 0; i < CUBE_NUM_OUTPUTS; i++)
	{
		ptOutput = &ptRecipe->tOutput[i];
		ahItem[i] = NULL;
		if (ptOutput->tItem.wFlags & 48)
			afUnsocket[i] = TRUE;
		nItemLevel = 0;
		if (ptOutput->lvl)
			nItemLevel = ptOutput->lvl;
		else
		{
			if (ptOutput->plvl)
				nItemLevel += UnitCalcPercent(StatsUnitGetValue(hUnit, STATS_LEVEL, 0), ptOutput->plvl, 100);
			if (ptOutput->ilvl)
				nItemLevel += UnitCalcPercent(ptSetup[i].nLevel, ptOutput->ilvl, 100);
		}
		nLevel = D2Clamp(nItemLevel, 1, DataTblsGetMaxLevel(0));
		if (ptOutput->bType && ptOutput->bType < 2 && sgapfnCubeFunctions[ptOutput->bType])
			fDone = sgapfnCubeFunctions[ptOutput->bType](ptGame, hUnit);
		if (ptOutput->tItem.wFlags & 1)
		{
			hInput = ptSetup[i].hItem;
			ITEMSDataSetPage(hInput, 255);
			UnitSetMode(hInput, 4);
			hNew = ITEMSDuplicate(ptGame, hInput, NULL, afUnsocket[i] == FALSE);
			nClassId = 0;
			if (ptOutput->bType == CUBEOUT_USEITEM)
			{
				if ((int)ptSetup[i].dwClassId >= 0)
					nClassId = ptSetup[i].dwClassId;
			}
			else if (ptOutput->bType == CUBEOUT_USETYPE)
				nClassId = ptSetup[i].dwClassId;
			else if (ptOutput->bType == CUBEOUT_ITEM)
				nClassId = ptOutput->tItem.wClass;
			else if (ptOutput->bType == CUBEOUT_TYPE)
				nClassId = PlrTradeCubeGetRandomClass(ptGame, nLevel, ptOutput->tItem.wClass);
			UnitSetClassId(hNew, nClassId);
			ITEMSInitStats(ptGame, &hNew, NULL, FALSE);
			ahItem[i] = hNew;
			UnitSetMode(hNew, 4);
			ITEMSDataSetPage(hInput, INVPAGE_CUBE);
		}
		else if (ptOutput->bType == CUBEOUT_USEITEM)
		{
			hInput = ptSetup[i].hItem;
			ITEMSDataSetPage(hInput, 255);
			UnitSetMode(hInput, 4);
			hItem = ITEMSDuplicate(ptGame, hInput, NULL, afUnsocket[i] == FALSE);
			ahItem[i] = hItem;
			UnitSetMode(hItem, ITEMMODE_CURSOR);
			ITEMSDataSetPage(hInput, INVPAGE_CUBE);
			if (ptOutput->tItem.bQuality == 9)
			{
				wPrefix = ITEMSChooseRareAffix(hItem, TRUE);
				wSuffix = ITEMSChooseRareAffix(hItem, FALSE);
				if (wPrefix && wSuffix)
				{
					ITEMSDataSetModType(hItem, 9);
					ITEMSDataSetRarePrefix(hItem, wPrefix);
					ITEMSDataSetRareSuffix(hItem, wSuffix);
				}
				else
					fMods = FALSE;
			}
		}
		else
		{
			bQuality = ptOutput->tItem.bQuality;
			wUnique = ptOutput->tItem.wUnique;
			nUniqueRow = -1;
			if (ptOutput->bType == CUBEOUT_USETYPE)
			{
				nClassId = ptSetup[i].dwClassId;
				if (ptOutput->tItem.wFlags & 64)
				{
					hInput = ptSetup[i].hItem;
					if (hInput)
					{
						bQuality = (BYTE)ITEMSDataGetModType(hInput);
						nRow = ITEMSDataGetUniqueOrSetRow(hInput);
						wUnique = (WORD)(nRow + 1);
						nLevel = ITEMSGetLevelId(hInput);
						if (bQuality == 7 && !(ptGame->adwUniqueItems[nRow >> 5] & gdwBitMasks[nRow & 31]))
							nUniqueRow = nRow;
					}
				}
			}
			else if (ptOutput->bType == CUBEOUT_ITEM)
				nClassId = ptOutput->tItem.wClass;
			else if (ptOutput->bType == CUBEOUT_TYPE)
				nClassId = PlrTradeCubeGetRandomClass(ptGame, nLevel, ptOutput->tItem.wClass);
			else
				goto lbMade;
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.ptGame = ptGame;
			tCreate.hSpawner = hUnit;
			tCreate.dwClassId = nClassId;
			tCreate.dwMode = 4;
			tCreate.nX = 0;
			tCreate.nY = 0;
			tCreate.hRoom = NULL;
			tCreate.wVersion = ptGame->wField50New;
			tCreate.wCreateFlags = 1;
			tCreate.dwQuality = bQuality;
			tCreate.dwFileIndex = wUnique;
			tCreate.nLevel = nLevel;
			for (j = 0; j < 3; j++)
				tCreate.anPrefix[j] = ptOutput->wPrefix[j];
			for (j = 0; j < 3; j++)
				tCreate.anSuffix[j] = ptOutput->wSuffix[j];
			if ((ptOutput->tItem.wFlags & 2) && !ptOutput->tItem.bQuantity)
				tCreate.dwRollFlags |= 16;
			else
				tCreate.dwRollFlags |= 8;
			if (ptOutput->tItem.wFlags & 4)
				tCreate.dwRollFlags |= 4;
			else
				tCreate.dwRollFlags |= 2;
			ahItem[i] = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
			if (nUniqueRow >= 0)
				ptGame->adwUniqueItems[nUniqueRow >> 5] &= gdwInvBitMasks[nUniqueRow & 31];
		}
lbMade:
		hItem = ahItem[i];
		if (hItem)
		{
			fDone = TRUE;
			if (afUnsocket[i])
			{
				ITEMSRemoveRuneWord(ptGame, hItem);
				if ((ptOutput->tItem.wFlags & 32) && ptSetup[i].hItem && ptSetup[i].hItem->ptInventory)
				{
					for (ptNode = INVENTORYGetCategoryListHead(ptSetup[i].hItem->ptInventory); ptNode; ptNode = ptNext)
					{
						ptNext = INVENTORYNodeGetNext(ptNode);
						hInput = INVENTORYNodeGetKeyA(ptNode);
						if (hInput)
						{
							hSocketed = ITEMSDuplicate(ptGame, hInput, NULL, TRUE);
							if (hSocketed)
							{
								ITEMSDataSetPage(hSocketed, 255);
								UnitSetMode(hSocketed, 4);
								ahRemoved[nRemoved++] = hSocketed;
							}
						}
					}
				}
			}
			if (fMods)
			{
				for (j = 0; j < CUBE_NUM_MODS; j++)
				{
					ptMod = &ptOutput->tMod[j];
					if (ptMod->mod < 0)
						continue;
					if (ptMod->chance > 0 && ptMod->chance < 100 && SeedRoll(&hItem->tSeed, 100) > ptMod->chance)
						continue;
					tProperty.nMod = ptMod->mod;
					tProperty.nParam = (short)ptMod->param;
					tProperty.nMin = (short)ptMod->min;
					tProperty.nMax = (short)ptMod->max;
					ITEMSModsApplyAffixProperty(hItem, &tProperty, ptGame->fExpansion);
				}
			}
			if (ptOutput->tItem.wFlags & 0x200)
			{
				if (ITEMSGetTypeStackable(hItem) && ptOutput->tItem.bQuantity > 0)
				{
					nQuantity = ITEMSGetTypeMaxStack(hItem);
					nQuantity = min(nQuantity, ptOutput->tItem.bQuantity);
					StatsUnitSetValue(hItem, STATS_QUANTITY, nQuantity, 0);
				}
#line 1164
				if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
					ITEMSModeRepairItem(ptGame, hUnit, hItem);
				else
				{
					nMaxDurability = StatsUnitGetValue(hItem, STATS_MAXDURABILITY, 0);
					if (StatsUnitGetBaseValue(hItem, STATS_DURABILITY, 0) < nMaxDurability)
						StatsUnitSetValue(hItem, STATS_DURABILITY, nMaxDurability, 0);
				}
			}
			if (ptOutput->tItem.wFlags & 0x400)
				ITEMSModeRestoreCharges(ptGame, hUnit, hItem);
			if (ptOutput->tItem.wFlags & 2)
			{
				if (ptOutput->tItem.bQuantity && !StatsUnitGetValue(hItem, STATS_ITEM_NUMSOCKETS, 0) && !(ITEMSDataGetFlags(hItem) & 2048))
				{
					nSockets = ITEMSGetTypeGemSockets(hItem);
					nSockets = min(nSockets, ptOutput->tItem.bQuantity);
					switch (ITEMSDataGetModType(hItem))
					{
					case 4:
					case 9:
						if (nSockets > 3)
							nSockets = 3;
						break;
					case 5:
					case 6:
					case 7:
					case 8:
						if (nSockets > 1)
							nSockets = 1;
						break;
					}
					if (nSockets > 0)
					{
						ITEMSDataSetFlags(hItem, ITEMFLAG_SOCKETED, TRUE);
						ITEMSAddGemSockets(hItem, nSockets);
					}
				}
			}
			else if (ptOutput->tItem.bQuantity && ITEMSGetTypeStackable(hItem))
			{
				nQuantity = ITEMSGetTypeMaxStack(hItem);
				nQuantity = min(nQuantity, ptOutput->tItem.bQuantity);
				StatsUnitSetValue(hItem, STATS_QUANTITY, nQuantity, 0);
			}
		}
	}
	if (fDone)
	{
#line 1238
		ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
		PlrTradeRemoveCubeItems(ptGame, hUnit, ptClient);
		SUnitSetEvent(hUnit, 4, hUnit);
		for (i = 0; i < CUBE_NUM_OUTPUTS; i++)
		{
			if (ahItem[i] == NULL)
				continue;
			ITEMSDataSetPage(ahItem[i], INVPAGE_CUBE);
#line 1251
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(ahItem[i]), 0, 0, TRUE, TRUE, NULL))
			{
				SUnitFree(ptGame, ahItem[i]);
				continue;
			}
			ITEMSDataSetFlags(ahItem[i], ITEMFLAG_IDENTIFIED, TRUE);
			ptItemStats = ItemTblsGetItemStats(UnitGetClass(ahItem[i]));
			if (ptItemStats->quest)
			{
				if (ptItemStats->code == 544502632)
					A2Q4StaffMade(ptGame, hUnit);
				else if (ptItemStats->code == 540173937)
					A3Q2FlailMade(ptGame, hUnit);
			}
		}
		for (i = 0; i < nRemoved; i++)
		{
			hItem = ahRemoved[i];
			if (hItem == NULL)
				continue;
			ITEMSDataSetPage(hItem, INVPAGE_CUBE);
#line 1284
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hItem), 0, 0, TRUE, TRUE, NULL))
				SUnitFree(ptGame, hItem);
			else
				ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, TRUE);
		}
		return ahItem[0];
	}
	return NULL;
}

void __fastcall PlrTradeFree(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *hTrade;
	PLRTRADEITEM *ptEntry, *ptNext;

	ptPlayerInfo = UnitGetPlrInfo(hUnit);
	hTrade = ptPlayerInfo->hTrade;
	if (hTrade == NULL)
		return;
#line 1918
	D2FREEPOOL(ptGame->pMemPool, hTrade->pbData);
	ptEntry = hTrade->ptItems;
	while (ptEntry != NULL)
	{
		ptNext = ptEntry->pNext;
		D2FREEPOOL(ptGame->pMemPool, ptEntry);
		ptEntry = ptNext;
	}
	hTrade->ptItems = NULL;
	D2FREEPOOL(ptGame->pMemPool, hTrade);
	ptPlayerInfo->hTrade = NULL;
}

static void __fastcall PlrTradeSendUnitGone(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	if (hPlayer == pArg)
		return;
#line 1943
	SCmdSendUnitTypeId(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), 146, 0, UnitGetId((UNIT *)pArg));
}

void __fastcall PlrTradeRestoreInventory(GAME *ptGame, UNIT *hUnit, BOOL fUnused)
{
	void *ptNode;
	UNIT *hItem;

	if (!(UnitGetPlrInfo(hUnit))->hTrade)
		return;
#line 1963
	SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 146, 0, UnitGetId(hUnit));
	SUnitForEachPlayer(ptGame, PlrTradeSendUnitGone, hUnit);
	for (ptNode = INVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; )
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNode = INVENTORYNodeGetNext(ptNode);
		if (UnitGetType(hItem) == UNIT_ITEM)
		{
			if (!UnitGetMode(hItem))
				ITEMSModeResetScrollSkill(hUnit, hItem);
			INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
			ITEMSDataSetCmdFlags(hItem, 1, 1);
		}
	}
	hItem = INVENTORYGetCursorItem(hUnit->ptInventory);
	if (hItem)
	{
		if (UnitGetType(hItem) == UNIT_ITEM)
		{
			INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
			ITEMSDataSetCmdFlags(hItem, 1, 1);
		}
		else
			ErrorManagerLogTo("", "[sPlayerRestoreInventoryCopy] Deleted/non-item in hand");
	}
	ITEMSModeUnequipAll(ptGame, hUnit);
	PlrTradeRestoreItems(ptGame, hUnit);
}

void __fastcall PlrTradeRestoreItems(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *ptTradeRecord;
	int nRead;
	int i;
	int nGold;
	DWORD dwMode;

	ptPlayerInfo = UnitGetPlrInfo(hUnit);
#line 2010
	D2ASSERT(ptPlayerInfo);
	for (i = 1; i < 13; i++)
		INVENTORYClearLocSlot(hUnit->ptInventory, i);
	ptTradeRecord = ptPlayerInfo->hTrade;
#line 2018
	D2ASSERT(ptTradeRecord);
	PlrSaveReadItems(ptGame, hUnit, ptTradeRecord->pbData, SAVE_VERSION, TRADE_DATA_SIZE, FALSE, &nRead);
	nGold = StatsUnitGetValue(hUnit, STATS_GOLD, 0);
	dwMode = UnitGetMode(hUnit);
	if (nGold <= 0 || !dwMode || dwMode == 17)
		return;
	UnitStatAdd(hUnit, STATS_GOLD, -nGold);
	UnitStatAdd(hUnit, STATS_GOLD, ptTradeRecord->dwStartGold);
}

void __fastcall PlrSaveSendEventMsg(UNIT *hUnit, BYTE bEvent, char *szName)
{
	GAMEPLAYERMSG tMsg;

	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bEvent = bEvent;
	tMsg.bColor = 0;
	tMsg.dwArg = 0;
	if (szName)
	{
		SStrCopy((char *)tMsg.bPlayerName, szName, 2147483647);
		tMsg.bPlayerName[sizeof(tMsg.bPlayerName) - 1] = 0;
	}
	else
		tMsg.bPlayerName[0] = 0;
#line 2085
	SCmdSendSystemMsg(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tMsg);
}

#define PlrTradeIsInTown(hUnit)	DungeonLevelIsTown(DungeonRoomGetLevelId(UnitGetPathRoom(hUnit)))

void __fastcall PlrSaveRequestTrade(GAME *ptGame, UNIT *hUnit, UNIT *hOther)
{
	PLRINFO *ptOtherInfo, *ptPlrInfo;
	DWORD dwTick;

	if (PlayerIsBusy(hUnit))
		return;
	if (A4Q3MonsterKilled(ptGame))
		return;
	dwTick = GetTickCount();
	ptOtherInfo = UnitGetPlrInfo(hOther);
	ptPlrInfo = UnitGetPlrInfo(hUnit);
	if (PlayerIsBusy(hOther))
	{
		if (dwTick - ptPlrInfo->dwTradeMsgTick > 1000)
		{
			PlrSaveSendEventMsg(hUnit, 8, ptOtherInfo->szName);
			ptPlrInfo->dwTradeMsgTick = dwTick;
			return;
		}
	}
	else if (dwTick - ptOtherInfo->dwTradeEndTick < 5000)
	{
		if (ptPlrInfo->dwTradeMsgTick + 1000 < dwTick)
		{
			ptPlrInfo->dwTradeMsgTick = dwTick;
			PlrSaveSendEventMsg(hUnit, 9, ptOtherInfo->szName);
			return;
		}
	}
	else if (!ptPlrInfo->dwTradeState)
		if (!ptOtherInfo->dwTradeState)
		{
			if (dwTick - ptPlrInfo->dwTradeEndTick < 5000)
			{
				if (dwTick > ptPlrInfo->dwTradeMsgTick + 1000)
				{
					PlrSaveSendEventMsg(hUnit, 9, NULL);
					ptPlrInfo->dwTradeMsgTick = dwTick;
					return;
				}
			}
			else
			{
				if (PlrTradeIsInTown(hUnit) && PlrTradeIsInTown(hOther))
				{
					SUnitSetInteract(hUnit, 0, UnitGetId(hOther));
					SUnitSetInteract(hOther, 0, UnitGetId(hUnit));
#line 2206
					SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0);
					SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 1);
					ptPlrInfo->dwTradeState = 1;
					ptOtherInfo->dwTradeState = 2;
					return;
				}
				SUnitResetInteract(hUnit);
				SUnitResetInteract(hOther);
			}
		}
}

void __fastcall PlrTradeCancel(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2, DWORD dwState)
{
	UnitSetChanged(hUnit, TRUE);
	UnitSetChanged(hOther, TRUE);
	UnitSetFlag(hUnit, 8388608);
	UnitSetFlag(hOther, 8388608);
	SUnitResetInteract(hUnit);
	SUnitResetInteract(hOther);
	PlrTradeRestoreInventory(ptGame, hUnit, TRUE);
	PlrTradeRestoreInventory(ptGame, hOther, TRUE);
	PlrTradeFree(ptGame, hUnit);
	PlrTradeFree(ptGame, hOther);
	ptPlayerInfo1->dwTradeState = dwState;
	ptPlayerInfo2->dwTradeState = 9;
	ITEMSModeResetBookSkills(ptGame, hUnit);
	ITEMSModeResetBookSkills(ptGame, hOther);
#line 2240
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
	SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 12);
	EventRemoveByType(ptGame, hUnit, 13, 0);
	EventRemoveByType(ptGame, hOther, 13, 0);
	EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1, 0, 0);
	EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1, 0, 0);
}

static __inline void PlrTradeSetAccepted(UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
#line 2253
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
	SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 6);
	ptPlayerInfo1->dwTradeState = 3;
	ptPlayerInfo2->dwTradeState = 3;
}

static bool __fastcall PlrTradeCreate(GAME *ptGame, UNIT *hUnit);

void __fastcall PlrTradeFree(GAME *ptGame, UNIT *hUnit);

static __inline void PlrTradeBankI(GAME *ptGame, UNIT *hUnit, WORD wCmd, DWORD dwId, DWORD dwArg)
{
	void *hRoom;
	DWORD dwMax;
	UNIT *hObject;
	DWORD dwBank;
	DWORD dwInteractType, dwInteractId;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwId);
	if (hObject == NULL || UnitGetClass(hObject) != OBJECT_BANK)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL || !DungeonRoomIsTown(hRoom))
		return;
	hRoom = UnitGetPathRoom(hObject);
	if (hRoom == NULL || !DungeonRoomIsTown(hRoom))
		return;
	switch (wCmd)
	{
	case 18:
		if (SUnitGetInteract(hUnit, &dwInteractType, &dwInteractId))
			if (dwInteractType == UNIT_OBJECT)
				SUnitResetInteract(hUnit);
		ITEMSModeResetBookSkills(ptGame, hUnit);
		return;
	case 19:
		if ((int)dwArg <= 0 || (int)dwArg > StatsUnitGetValue(hUnit, STATS_GOLDBANK, 0))
			return;
		if (StatsUnitGetValue(hUnit, STATS_GOLD, 0) + (int)dwArg <= UnitCalcGoldLimit(hUnit))
		{
			ITEMSAddGold(ptGame, hUnit, dwArg);
			UnitStatAdd(hUnit, STATS_GOLDBANK, -dwArg);
		}
		else
			SUnitSetEvent(hUnit, 19, hUnit);
		return;
	case 20:
		if ((int)dwArg <= 0 || (int)dwArg > StatsUnitGetValue(hUnit, STATS_GOLD, 0))
			return;
		dwMax = UnitCalcGoldBankLimit(hUnit);
		dwBank = StatsUnitGetValue(hUnit, STATS_GOLDBANK, 0);
		if (dwBank + dwArg > dwMax)
		{
			if (dwBank >= dwMax)
				return;
			UnitStatAdd(hUnit, STATS_GOLDBANK, dwMax - dwBank);
			UnitStatAdd(hUnit, STATS_GOLD, dwBank - dwMax);
			return;
		}
		UnitStatAdd(hUnit, STATS_GOLD, -dwArg);
		UnitStatAdd(hUnit, STATS_GOLDBANK, dwArg);
		return;
	}
	return;
}

#line 2312
static __inline void PlrTradeSendName(UNIT *hTo, UNIT *hFrom, SCMDTRADENAME *pPacket)
{
	memcpy(pPacket->szName, ClientGetName(SUnitGetClient(hFrom, D2_THIS_FILE, __LINE__)), sizeof(pPacket->szName));
	pPacket->szName[15] = '\0';
	pPacket->dwUnitId = UnitGetId(hFrom);
	SCmdSendTradeName(SUnitGetClient(hTo, D2_THIS_FILE, __LINE__), pPacket);
}

static __inline BOOL PlrTradeCanTakeItems(GAME *ptGame, UNIT *hFrom, UNIT *hTo)
{
	void *ptNode, *ptNext;
	UNIT *hItem;

	for (ptNode = INVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode != NULL; ptNode = ptNext)
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNext = INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hItem) == INVPAGE_TRADE)
			if (ITEMSModeCanTakeQuestItem(ptGame, hTo, hItem) == FALSE)
				return FALSE;
	}
	return TRUE;
}

static void __fastcall PlrTradeCommit(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
	PLRTRADE *hTrade;
	BOOL fFirstFits;

	hTrade = ptPlayerInfo1->hTrade;
	if (hTrade->dwGoldOffered != 0)
	{
		if (StatsUnitGetValue(hUnit, STATS_GOLD, 0) < (int)hTrade->dwGoldOffered)
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			return;
		}
		else if ((StatsUnitGetValue(hOther, STATS_GOLD, 0) + hTrade->dwGoldOffered) > UnitCalcGoldLimit(hOther))
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
#line 2436
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 10);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 9);
			return;
		}
	}
	hTrade = ptPlayerInfo2->hTrade;
	if (hTrade->dwGoldOffered != 0)
	{
		if (StatsUnitGetValue(hOther, STATS_GOLD, 0) < (int)hTrade->dwGoldOffered)
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			return;
		}
		else if ((StatsUnitGetValue(hUnit, STATS_GOLD, 0) + hTrade->dwGoldOffered) > UnitCalcGoldLimit(hUnit))
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
#line 2456
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 9);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 10);
			return;
		}
	}
	fFirstFits = FALSE;
	if (INVENTORYTestTradeSpace(ptGame->pMemPool, hUnit, hOther, &fFirstFits) == FALSE)
	{
		ptPlayerInfo1->hTrade->dwGoldOffered = 0;
		ptPlayerInfo2->hTrade->dwGoldOffered = 0;
		if (fFirstFits != FALSE)
		{
#line 2472
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 9);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 10);
		}
		else
		{
#line 2477
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 10);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 9);
		}
		PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
		return;
	}
	if (PlrTradeCanTakeItems(ptGame, hUnit, hOther) != FALSE)
	{
		if (PlrTradeCanTakeItems(ptGame, hOther, hUnit) != FALSE)
		{
			UnitSetFlag(hUnit, 8388608);
			UnitSetFlag(hOther, 8388608);
			ptPlayerInfo1->dwTradeState = 9;
			ptPlayerInfo2->dwTradeState = 9;
			EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1, 0, 0);
			EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1, 0, 0);
			if (PlrTradeMoveItems(ptGame, hUnit, hOther) == FALSE)
			{
				PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				return;
			}
			if (PlrTradeMoveItems(ptGame, hOther, hUnit) == FALSE)
			{
				PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				return;
			}
			hTrade = ptPlayerInfo1->hTrade;
			if (hTrade->dwGoldOffered != 0)
			{
				if (StatsUnitGetValue(hUnit, STATS_GOLD, 0) >= (int)hTrade->dwGoldOffered)
					UnitStatAdd(hUnit, STATS_GOLD, -(int)hTrade->dwGoldOffered);
				ITEMSAddGold(ptGame, hOther, hTrade->dwGoldOffered);
			}
			hTrade = ptPlayerInfo2->hTrade;
			if (hTrade->dwGoldOffered != 0)
			{
				if (StatsUnitGetValue(hOther, STATS_GOLD, 0) >= (int)hTrade->dwGoldOffered)
					UnitStatAdd(hOther, STATS_GOLD, -(int)hTrade->dwGoldOffered);
				ITEMSAddGold(ptGame, hUnit, hTrade->dwGoldOffered);
			}
			SUnitResetInteract(hUnit);
			SUnitResetInteract(hOther);
			PlrTradeFree(ptGame, hUnit);
			PlrTradeFree(ptGame, hOther);
			ITEMSModeResetBookSkills(ptGame, hUnit);
			ITEMSModeResetBookSkills(ptGame, hOther);
#line 2547
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 13);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 13);
			return;
		}
	}
	PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
}

static void __fastcall PlrTradeCubeTransmute(GAME *ptGame, UNIT *hUnit);

static __inline void PlrTradeCubeI(GAME *ptGame, UNIT *hUnit, WORD wCmd)
{
	DWORD dwInteractType, dwInteractId;

	switch (wCmd)
	{
	case 23:
		if (SUnitGetInteract(hUnit, &dwInteractType, &dwInteractId) && dwInteractType == UNIT_ITEM)
			SUnitResetInteract(hUnit);
		ITEMSModeResetBookSkills(ptGame, hUnit);
		return;
	case 24:
		PlrTradeCubeTransmute(ptGame, hUnit);
		return;
	}
}

int __fastcall PlrTradeCommand(GAME *ptGame, UNIT *hUnit, WORD wCmd, DWORD dwArg)
{
	DWORD dwType, dwId;
	UNIT *hOther;
	PLRINFO *ptPlayerInfo1, *ptPlayerInfo2;
	DWORD dwGold, dwMax, dwTick;

	if (hUnit == NULL)
		return 1;
	if (SUnitGetInteract(hUnit, &dwType, &dwId))
	{
		if (wCmd >= 18 && wCmd <= 20)
			{
				if (dwType != UNIT_OBJECT)
					return 1;
				PlrTradeBankI(ptGame, hUnit, wCmd, dwId, dwArg);
				return 0;
			}
		if (wCmd >= 23 && wCmd <= 24)
		{
			if (dwType != UNIT_ITEM)
				return 3;
			PlrTradeCubeI(ptGame, hUnit, wCmd);
			return 0;
		}
		if (dwType != UNIT_PLAYER)
		{
#line 2692
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 13);
			return 3;
		}
		hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
		if (hOther)
		{
			ptPlayerInfo1 = UnitGetPlrInfo(hUnit);
			ptPlayerInfo2 = UnitGetPlrInfo(hOther);
			switch (wCmd)
			{
			case 2:
				if ((ptPlayerInfo1->dwTradeState != 2 && ptPlayerInfo1->dwTradeState != 1) || (ptPlayerInfo2->dwTradeState != 2 && ptPlayerInfo2->dwTradeState != 1))
				{
					if (INVENTORYModeHasItems(ptGame, hUnit) || INVENTORYModeHasItems(ptGame, hOther))
						return 0;
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2, 9);
					dwTick = GetTickCount();
					ptPlayerInfo2->dwTradeEndTick = dwTick;
					ptPlayerInfo1->dwTradeEndTick = dwTick;
				}
				else
				{
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2, 9);
					dwTick = GetTickCount();
					ptPlayerInfo2->dwTradeEndTick = dwTick;
					ptPlayerInfo1->dwTradeEndTick = dwTick;
				}
				break;
			case 3:
				if (!INVENTORYModeHasItems(ptGame, hUnit))
					if (!INVENTORYModeHasItems(ptGame, hOther))
					{
						SCMDTRADENAME tPacket;

						if (A4Q3MonsterKilled(ptGame))
						{
							PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2, 9);
							return 0;
						}
						if (ptPlayerInfo1->dwTradeState != 2 || ptPlayerInfo2->dwTradeState != 1)
						{
							PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2, 12);
							return 0;
						}
						PlrTradeSetAccepted(hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
						if (!PlrTradeCreate(ptGame, hUnit))
						{
#line 2744
							SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
							SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 12);
							return 0;
						}
						if (!PlrTradeCreate(ptGame, hOther))
						{
							PlrTradeFree(ptGame, hUnit);
#line 2752
							SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
							SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 12);
							return 0;
						}
						tPacket.bCmd = 120;
#line 2761
						memcpy(tPacket.szName, ClientGetName(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__)), sizeof(tPacket.szName));
						tPacket.szName[15] = '\0';
						tPacket.dwUnitId = UnitGetId(hOther);
						SCmdSendTradeName(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tPacket);
						memcpy(tPacket.szName, ClientGetName(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__)), sizeof(tPacket.szName));
						tPacket.szName[15] = '\0';
						tPacket.dwUnitId = UnitGetId(hUnit);
						SCmdSendTradeName(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), &tPacket);
						return 0;
					}
				if (ptPlayerInfo1->dwTradeState == 7)
					ptPlayerInfo1->dwTradeState = 14;
				else if (ptPlayerInfo1->dwTradeState == 8)
					ptPlayerInfo1->dwTradeState = 15;
				else
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2, 12);
				return 0;
			case 8:
				if (dwArg > (DWORD)StatsUnitGetValue(hUnit, STATS_GOLD, 0))
				{
					if (INVENTORYModeHasItems(ptGame, hUnit) || INVENTORYModeHasItems(ptGame, hOther))
						return 0;
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2, 9);
					return 0;
				}
				dwMax = UnitCalcGoldLimit(hOther);
				dwGold = StatsUnitGetValue(hOther, STATS_GOLD, 0);
				if (dwGold + dwArg > dwMax)
					dwArg = dwMax - dwGold;
				if (ptPlayerInfo1->hTrade == NULL)
					return 0;
				ptPlayerInfo1->hTrade->dwGoldOffered = dwArg;
#line 2838
				SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), dwArg, 0);
				SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), dwArg, 1);
				return 0;
			case 4:
				if (!INVENTORYModeHasItems(ptGame, hUnit))
					if (!INVENTORYModeHasItems(ptGame, hOther))
					{
						if (A4Q3MonsterKilled(ptGame))
						{
							PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2, 9);
							return 0;
						}
						if (ptPlayerInfo1->dwTradeState != 3)
#line 2853
							SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
						else if (INVENTORYGetCursorItem(hUnit->ptInventory))
#line 2858
							SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
						else
						{
#line 2863
							SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 5);
							if (ptPlayerInfo1->dwTradeState != 3)
								return 0;
							ptPlayerInfo1->dwTradeState = 4;
							if (ptPlayerInfo2->dwTradeState != 4)
								return 0;
							PlrTradeCommit(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
							dwTick = GetTickCount();
							ptPlayerInfo2->dwTradeEndTick = dwTick;
							ptPlayerInfo1->dwTradeEndTick = dwTick;
						}
						break;
					}
#line 2881
				SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
				return 0;
			case 7:
				if (ptPlayerInfo1->dwTradeState == 4)
					ptPlayerInfo1->dwTradeState = 3;
				if (ptPlayerInfo2->dwTradeState == 4)
					ptPlayerInfo2->dwTradeState = 3;
#line 2896
				SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
				SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 6);
				break;
			}
		}
		else if (!INVENTORYModeHasItems(ptGame, hUnit))
#line 2905
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
		return 0;
	}
#line 2911
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
	return 0;
}

static int PlrTradeCubeCountItems(void *hInventory)
{
	void *ptNode;
	UNIT *hItem;
	int nCount;

	nCount = 0;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; )
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNode = INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hItem) == INVPAGE_CUBE)
			nCount++;
	}
	return nCount;
}

struct CUBEDATE
{
	int			nDayOfWeek;
	int			nMonth;
	int			nDay;
	int			nYear;
};
typedef struct CUBEDATE CUBEDATE;

static __inline void PlrTradeCubeGetDate(CUBEDATE *ptDate)
{
	SYSTEMTIME tTime;

	GetLocalTime(&tTime);
	ptDate->nDayOfWeek = tTime.wDayOfWeek + 1;
	ptDate->nMonth = tTime.wMonth;
	ptDate->nDay = tTime.wDay;
	ptDate->nYear = tTime.wYear;
}

static void __fastcall PlrTradeCubeTransmute(GAME *ptGame, UNIT *hUnit)
{
	CUBEDATE tDate;
	CUBESETUP atSetup[CUBE_NUM_OUTPUTS];
	CUBEMAINTXT *ptRecipe;
	ITEMSTATCOSTTXT *ptStat;
	int nRecipes, nItems, nValue, i;

	if (hUnit == NULL)
		return;
	nRecipes = HoradricCubeGetRecipeCount();
	nItems = PlrTradeCubeCountItems(hUnit->ptInventory);
	if (nItems <= 0)
		return;
	PlrTradeCubeGetDate(&tDate);
	for (i = 0; i < nRecipes; i++)
	{
		ptRecipe = HoradricCubeGetRecipe(i);
		if (ptRecipe == NULL)
			return;
		if (!ptRecipe->enabled && !sgfCubeAllRecipes)
			continue;
		if (!ptGame->fExpansion && ptRecipe->version >= 100)
			continue;
		if (ptGame->bGameType == 0 && !ptGame->fLadder && ptRecipe->ladder)
			continue;
		if (ptRecipe->min_diff > ptGame->bDifficultyLevel)
			continue;
		if ((BYTE)ptRecipe->playerclass != 255 && (BYTE)ptRecipe->playerclass != UnitGetClass(hUnit))
			continue;
		if (ptRecipe->numinputs != nItems)
			continue;
		switch (ptRecipe->op)
		{
		case 1:
			if (ptRecipe->param > tDate.nDay || ptRecipe->value < tDate.nDay)
				continue;
			break;
		case 2:
			if (ptRecipe->value != tDate.nDayOfWeek)
				continue;
			break;
		case 3:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetValue, <)
		case 4:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetValue, >)
		case 5:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetValue, ==)
		case 6:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetValue, !=)
		case 7:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetBaseValue, <)
		case 8:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetBaseValue, >)
		case 9:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetBaseValue, ==)
		case 10:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetBaseValue, !=)
		case 11:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetBonusValue, <)
		case 12:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetBonusValue, >)
		case 13:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetBonusValue, ==)
		case 14:
			CUBETESTSTAT(ptRecipe, hUnit, StatsUnitGetBonusValue, !=)
		}
		memset(atSetup, 0, sizeof(atSetup));
		if (PlrTradeCubeCheckInputs(ptGame, hUnit->ptInventory, ptRecipe, atSetup))
		{
			PlrTradeCubeCreate(ptGame, hUnit, ptRecipe, atSetup);
			return;
		}
	}
}

static bool __fastcall PlrTradeCreate(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *ptTradeRecord;

	ptPlayerInfo = UnitGetPlrInfo(hUnit);
	if (ptPlayerInfo->hTrade == NULL)
	{
#line 1890
		ptTradeRecord = (PLRTRADE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PLRTRADE));
		ptTradeRecord->pbData = (BYTE *)D2ALLOCPOOL(ptGame->pMemPool, TRADE_DATA_SIZE);
		ptTradeRecord->nSaveLen = PlrSaveWriteItems(ptGame, hUnit, ptTradeRecord->pbData, TRADE_DATA_SIZE, FALSE, FALSE);
#line 1893
		D2ASSERT(ptTradeRecord->nSaveLen > 0);
		ptTradeRecord->ptItems = NULL;
		ptTradeRecord->dwGoldOffered = 0;
		ptTradeRecord->dwChangeTick = 0;
		ptTradeRecord->dwStartGold = StatsUnitGetValue(hUnit, STATS_GOLD, 0);
		ptPlayerInfo->hTrade = ptTradeRecord;
		return true;
	}
	return false;
}

#include "UnitStat.h"

static void __fastcall PlrTradeReset(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
	ITEMSModeResetBookSkills(ptGame, hUnit);
	ITEMSModeResetBookSkills(ptGame, hOther);
	UnitSetChanged(hUnit, TRUE);
	UnitSetChanged(hOther, TRUE);
	UnitSetFlag(hUnit, 8388608);
	UnitSetFlag(hOther, 8388608);
	ptPlayerInfo1->hTrade->dwGoldOffered = 0;
	ptPlayerInfo2->hTrade->dwGoldOffered = 0;
	PlrTradeRestoreInventory(ptGame, hUnit, TRUE);
	PlrTradeRestoreInventory(ptGame, hOther, TRUE);
#line 2280
	SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, 0);
	SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, 1);
	SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 0, 0);
	SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 0, 1);
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
	SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 6);
	ptPlayerInfo1->dwTradeState = 5;
	ptPlayerInfo2->dwTradeState = 5;
	ITEMSModeResetBookSkills(ptGame, hUnit);
	ITEMSModeResetBookSkills(ptGame, hOther);
	EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1, 0, 0);
	EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1, 0, 0);
}

static __inline void PlrTradeCopyName(UNIT *hItem, UNIT *hNewItem, DWORD dwHardcore)
{
	if (ITEMSGetType(hNewItem) == ITEMTYPE_EAR)
	{
		ITEMSSetNameBuffer(hNewItem, ITEMSGetNameBuffer(hItem));
		ITEMSDataSetEarLevel(hNewItem, ITEMSDataGetEarLevel(hItem));
		ITEMSDataSetFlags(hNewItem, 32768, dwHardcore);
	}
#line 2308
	else if (ITEMSDataTestFlagsDebug(hNewItem, 16777216, __LINE__, D2_THIS_FILE))
		ITEMSSetNameBuffer(hNewItem, ITEMSGetNameBuffer(hItem));
}

static BYTE __fastcall PlrTradeMoveItems(GAME *ptGame, UNIT *hFrom, UNIT *hTo)
{
	CLIENT *ptClient;
	void *ptNode;
	UNIT *hItem, *hNewItem;
	DWORD dwClientFlag;

#line 2322
	dwClientFlag = ClientTestFlags(SUnitGetClient(hFrom, D2_THIS_FILE, __LINE__), 4);
	ptNode = INVENTORYGetCategoryListHead(hFrom->ptInventory);
	while (ptNode)
	{
		void *ptNext;

		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNext = INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hItem) == INVPAGE_TRADE)
		{
			hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, FALSE);
			if (hNewItem)
			{
				PlrTradeCopyName(hItem, hNewItem, dwClientFlag);
				UnitSetMode(hNewItem, ITEMMODE_CURSOR);
				ITEMSDataSetPage(hNewItem, 0);
#line 2342
				if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hTo, UnitGetId(hNewItem), 0, 0, TRUE, TRUE, NULL))
				{
#line 2344
					SCmdSendTradeEvent(SUnitGetClient(hFrom, D2_THIS_FILE, __LINE__), 10);
					SCmdSendTradeEvent(SUnitGetClient(hTo, D2_THIS_FILE, __LINE__), 9);
					return FALSE;
				}
#line 2348
				if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__) && !ITEMSModeCopySockets(ptGame, hTo, hItem, hNewItem, TRUE))
				{
#line 2352
					SCmdSendTradeEvent(SUnitGetClient(hFrom, D2_THIS_FILE, __LINE__), 10);
					SCmdSendTradeEvent(SUnitGetClient(hTo, D2_THIS_FILE, __LINE__), 9);
					return FALSE;
				}
			}
		}
		ptNode = ptNext;
	}
#line 2363
	ptClient = SUnitGetClient(hFrom, D2_THIS_FILE, __LINE__);
	ptNode = INVENTORYGetCategoryListHead(hFrom->ptInventory);
	while (ptNode)
	{
		void *ptNext;

		ptNext = INVENTORYNodeGetNext(ptNode);
		BYTE bPage;
		hItem = INVENTORYNodeGetKeyA(ptNode);
		bPage = ITEMSDataGetPage(hItem);
		if (bPage == 1 || bPage == INVPAGE_TRADE)
		{
			DWORD dwFlags;

			if (bPage == INVPAGE_TRADE)
				ITEMSModeResetScrollSkill(hFrom, hItem);
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, TRUE);
			ITEMSDataSetPreviousPage(hItem, bPage);
			SCmdSendItemFromGrid(ptClient, hFrom, hItem, dwFlags);
			ITEMSModeRemoveGridItem(ptGame, hFrom, hItem, FALSE);
		}
		ptNode = ptNext;
	}
	return TRUE;
}

void __fastcall PlrTradeLeave(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwType, dwId;
	UNIT *hOther;

	if (!SUnitGetInteract(hUnit, &dwType, &dwId) || dwType != UNIT_PLAYER)
		return;
	hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
	if (hOther == NULL)
		return;
	SUnitResetInteract(hUnit);
	if (!SUnitGetInteract(hOther, &dwType, &dwId) || dwType != UNIT_PLAYER || dwId != UnitGetId(hUnit))
		return;
	(UnitGetPlrInfo(hUnit))->dwTradeState = 9;
	EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1, 0, 0);
	PlrTradeRestoreInventory(ptGame, hUnit, FALSE);
	PlrTradeRestoreInventory(ptGame, hOther, TRUE);
	PlrTradeFree(ptGame, hUnit);
	PlrTradeFree(ptGame, hOther);
#line 2946
	SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 12);
	SUnitResetInteract(hOther);
	(UnitGetPlrInfo(hOther))->dwTradeState = 9;
	EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1, 0, 0);
}

void __fastcall PlrTradeInteractEnd(GAME *ptGame, UNIT *hUnit)
{
	PlrTradeLeave(ptGame, hUnit);
}

void __fastcall PlrTradeEndInteract(GAME *ptGame, UNIT *hUnit)
{
	SUnitResetInteract(hUnit);
	ITEMSModeResetBookSkills(ptGame, hUnit);
}

void __fastcall PlrTradeAddItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	DWORD dwType, dwId;
	UNIT *hOther, *hNewItem;
	DWORD dwItemId, dwNewItemId;
	int nX, nY;
	PLRTRADE *hTrade;
	PLRTRADEITEM *ptEntry;
	PLRINFO *ptPlayerInfo1, *ptPlayerInfo2;

	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType != UNIT_PLAYER)
	{
#line 3052
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
		return;
	}
	hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
	if (hOther == NULL)
	{
#line 3060
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
		return;
	}
	hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, FALSE);
	nX = UnitReadX(hItem);
	nY = UnitReadY(hItem);
	UnitSetMode(hNewItem, ITEMMODE_CURSOR);
	ITEMSDataSetPage(hNewItem, 1);
#line 3072
	if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hOther, UnitGetId(hNewItem), nX, nY, FALSE, TRUE, NULL))
	{
		ITEMSFree(ptGame, hNewItem);
		ptPlayerInfo1 = UnitGetPlrInfo(hUnit);
		ptPlayerInfo2 = UnitGetPlrInfo(hOther);
		PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2, 9);
		return;
	}
#line 3084
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		ITEMSModeCopySockets(ptGame, hOther, hItem, hNewItem, TRUE);
	dwNewItemId = UnitGetId(hNewItem);
	dwItemId = UnitGetId(hItem);
	ptPlayerInfo1 = UnitGetPlrInfo(hUnit);
	if (ptPlayerInfo1 && ptPlayerInfo1->hTrade)
	{
		hTrade = ptPlayerInfo1->hTrade;
#line 2990
		ptEntry = (PLRTRADEITEM *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PLRTRADEITEM));
		ptEntry->dwItemId = dwItemId;
		ptEntry->dwCopyId = dwNewItemId;
		ptEntry->pNext = hTrade->ptItems;
		hTrade->ptItems = ptEntry;
	}
	ptPlayerInfo1 = UnitGetPlrInfo(hUnit);
	ptPlayerInfo2 = UnitGetPlrInfo(hOther);
	if (ptPlayerInfo1->dwTradeState == 4 || ptPlayerInfo2->dwTradeState == 4)
	{
#line 3098
		SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, 0);
		SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, 1);
		SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 0, 0);
		SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 0, 1);
		PlrTradeSetAccepted(hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
	}
}

static __inline PLRTRADEITEM *PlrTradeGetItemsI(UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;

	ptPlayerInfo = UnitGetPlrInfo(hUnit);
	if (ptPlayerInfo == NULL || ptPlayerInfo->hTrade == NULL)
		return NULL;
	return ptPlayerInfo->hTrade->ptItems;
}

void __fastcall PlrTradeRemoveItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	DWORD dwType, dwId;
	UNIT *hOther;
	DWORD dwItemId;
	PLRTRADEITEM *ptEntry;
	PLRINFO *ptPlayerInfo1, *ptPlayerInfo2;
	PLRTRADE *hTrade1, *hTrade2;
	DWORD dwTick;

	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType != UNIT_PLAYER)
	{
#line 3119
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
		return;
	}
	hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
	if (hOther == NULL)
	{
#line 3127
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
		return;
	}
	dwItemId = UnitGetId(hItem);
	for (ptEntry = PlrTradeGetItemsI(hUnit); ptEntry; ptEntry = ptEntry->pNext)
	{
		if (ptEntry->dwItemId == dwItemId)
		{
			int nResult;
			dwId = ptEntry->dwCopyId;
			if (ITEMSModeTakeToCursor(ptGame, hOther, dwId, &nResult, 1, TRUE, NULL, TRUE))
			{
				ptEntry = PlrTradeGetItemsI(hUnit);
				while (ptEntry)
					ptEntry = ptEntry->pNext;
			}
			break;
		}
	}
	ptPlayerInfo1 = UnitGetPlrInfo(hUnit);
	ptPlayerInfo2 = UnitGetPlrInfo(hOther);
	hTrade1 = ptPlayerInfo1->hTrade;
	hTrade2 = ptPlayerInfo2->hTrade;
	dwTick = GetTickCount() + 10000;
	hTrade1->dwChangeTick = dwTick;
	hTrade2->dwChangeTick = dwTick;
#line 3148
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 14);
	SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 14);
	if (ptPlayerInfo1->dwTradeState == 4 || ptPlayerInfo2->dwTradeState == 4)
	{
#line 3154
		SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, 0);
		SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, 1);
		SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 0, 0);
		SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 0, 1);
		PlrTradeSetAccepted(hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
	}
}

int __fastcall PlrTradeCopyItems(UNIT *hUnit, BYTE *pbBuffer, int nSize)
{
	PLRTRADE *hTrade;

	hTrade = (UnitGetPlrInfo(hUnit))->hTrade;
	if (hTrade == NULL)
		return 0;
	if (nSize < hTrade->nSaveLen)
		return 0;
	memcpy(pbBuffer, hTrade->pbData, hTrade->nSaveLen);
	return hTrade->nSaveLen;
}

static __inline BOOL PlrTradeIsCarryOne(UNIT *hItem)
{
	UNIQUEITEMSTXT *ptUnique;
	int nRow;

	if (UnitGetType(hItem) != UNIT_ITEM || ITEMSDataGetModType(hItem) != 7 || ITEMSDataGetUniqueOrSetRow(hItem) < 0)
		return FALSE;
	nRow = ITEMSDataGetUniqueOrSetRow(hItem);
	ptUnique = nRow >= 0 && nRow < sgptDataTables->nNumUniqueItems ? sgptDataTables->ptUniqueItemsTxt + nRow : NULL;
	if (ptUnique == NULL || !(ptUnique->abFlags[0] & gdwBitMasks[UNIQUEITEMSTXT_FLAG_carry1]))
		return FALSE;
	return TRUE;
}

int __fastcall PlrTradeCanAddItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	PLRINFO *ptPlayerInfo1, *ptPlayerInfo2;
	DWORD dwType, dwId;
	UNIT *hOther;
	ITEMSTXT *ptItemStats;
	void *ptNode, *ptNext;
	int nResult;
	UNIT *hNodeItem;

	ptPlayerInfo1 = UnitGetPlrInfo(hUnit);
	if (SUnitGetInteract(hUnit, &dwType, &dwId))
	{
		if (dwType != UNIT_PLAYER)
			return 1;
		hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
		if (hOther)
		{
			ptPlayerInfo2 = UnitGetPlrInfo(hOther);
			if (ptPlayerInfo2->hTrade == NULL)
				return 0;
			if (A4Q3MonsterKilled(ptGame))
				return 0;
			if (UnitReadFlag(hUnit, 8388608) || UnitReadFlag(hOther, 8388608))
				return 0;
		#line 3215
			D2ASSERT(ptPlayerInfo1->hTrade != NULL);
			nResult = 1;
			if (ptPlayerInfo1->dwTradeState == 4)
				nResult = 0;
			if (UnitGetType(hItem) == UNIT_ITEM)
			{
				ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
				if (ptItemStats->quest)
				{
					if (ptItemStats->code == 544763746)
					{
						for (ptNode = INVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = ptNext)
						{
							ptNext = INVENTORYNodeGetNext(ptNode);
							hNodeItem = INVENTORYNodeGetKeyA(ptNode);
							if (ITEMSDataGetPage(hNodeItem) == INVPAGE_CUBE)
							{
								nResult = 0;
								PlrSaveSendEventMsg(hUnit, 10, NULL);
								break;
							}
						}
					}
					if (ITEMSFindByType(ptGame, hOther, ptItemStats->code))
						nResult = 0;
				}
#line 3243
				else if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_OWNED, __LINE__, D2_THIS_FILE))
					nResult = 0;
				else if (PlrTradeIsCarryOne(hItem))
					nResult = 0;
				else
					ITEMSDataGetModType(hItem);
			}
			UnitSetFlag(hUnit, 4194304);
			ptPlayerInfo1->dwTradeState = 7;
			ptPlayerInfo2->dwTradeState = 7;
			EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1, 0, 0);
			EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1, 0, 0);
#line 3264
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 6);
			return nResult;
		}
	}
	if ((int)ptPlayerInfo1->dwTradeState <= 4)
		return TRUE;
	return FALSE;
}

BOOL __fastcall PlrTradeIsFree(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwType, dwId;
	void *hNode;

	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType == UNIT_PLAYER)
	{
		for (hNode = INVENTORYGetCategoryListHead(hUnit->ptInventory); hNode; hNode = INVENTORYNodeGetNext(hNode))
		{
			if (INVENTORYNodeGetCategory(hNode) == 2)
				return FALSE;
		}
	}
	return TRUE;
}

BOOL __fastcall PlrTradeIsTrading(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwType, dwId;

	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType == UNIT_PLAYER && SUnitFind(ptGame, UNIT_PLAYER, dwId))
		return TRUE;
	return FALSE;
}

void __fastcall PlrTradeUpdate(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	PLRINFO *ptPlayerInfo, *ptOtherInfo;
	PLRTRADE *hTrade;
	CLIENT *ptClient;
	UNIT *hOther;
	DWORD dwType, dwId, dwTick;

	ptPlayerInfo = UnitGetPlrInfo(hUnit);
	if ((int)ptPlayerInfo->dwTradeState <= 4)
		return;
	if (ptPlayerInfo->dwTradeState == 7)
	{
		ptPlayerInfo->dwTradeState = 8;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1, 0, 0);
		return;
	}
	if (ptPlayerInfo->dwTradeState == 14)
	{
		ptPlayerInfo->dwTradeState = 15;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1, 0, 0);
		return;
	}
	hTrade = ptPlayerInfo->hTrade;
	if (ptPlayerInfo->dwTradeState == 8)
	{
		UnitClearFlag(hUnit, 4194304);
		if (hTrade->dwChangeTick)
		{
			ptPlayerInfo->dwTradeState = 11;
			EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 125, 0, 0);
			return;
		}
		ptPlayerInfo->dwTradeState = 3;
		return;
	}
	if (ptPlayerInfo->dwTradeState == 15)
	{
		UnitClearFlag(hUnit, 4194304);
		ptPlayerInfo->dwTradeState = 16;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 5, 0, 0);
		return;
	}
	if (ptPlayerInfo->dwTradeState == 16)
	{
		if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType == UNIT_PLAYER)
		{
			hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
			if (hOther)
			{
				ptPlayerInfo = UnitGetPlrInfo(hUnit);
				ptOtherInfo = UnitGetPlrInfo(hOther);
				if ((ptPlayerInfo->dwTradeState == 2 || ptPlayerInfo->dwTradeState == 1) && (ptOtherInfo->dwTradeState == 2 || ptOtherInfo->dwTradeState == 1))
				{
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo, ptOtherInfo, 12);
					dwTick = GetTickCount();
					ptOtherInfo->dwTradeEndTick = dwTick;
					ptPlayerInfo->dwTradeEndTick = dwTick;
					return;
				}
				if (!INVENTORYModeHasItems(ptGame, hUnit) && !INVENTORYModeHasItems(ptGame, hOther))
				{
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo, ptOtherInfo, 12);
					dwTick = GetTickCount();
					ptOtherInfo->dwTradeEndTick = dwTick;
					ptPlayerInfo->dwTradeEndTick = dwTick;
					return;
				}
			}
		}
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 5, 0, 0);
		return;
	}
	switch (ptPlayerInfo->dwTradeState)
	{
	case 11:
		if (hTrade->dwChangeTick < GetTickCount())
		{
			ptPlayerInfo->dwTradeState = 3;
			UnitClearFlag(hUnit, 12582912);
			hTrade->dwChangeTick = 0;
#line 3457
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 15);
			return;
		}
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 25, 0, 0);
		break;
	case 9:
		ptPlayerInfo->dwTradeState = 10;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1, 0, 0);
		break;
	case 10:
		ptPlayerInfo->dwTradeState = 0;
		UnitClearFlag(hUnit, 12582912);
		break;
	case 5:
		ptPlayerInfo->dwTradeState = 6;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1, 0, 0);
		break;
	case 6:
		ptPlayerInfo->dwTradeState = 3;
		UnitClearFlag(hUnit, 12582912);
		break;
	case 12:
		ErrorManagerLogTo("TRADE", "  time: %d", ptGame->nFrame);
		ptPlayerInfo->dwTradeState = 13;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 4, 0, 0);
		break;
	case 13:
		ErrorManagerLogTo("TRADE", "  time: %d", ptGame->nFrame);
		ptPlayerInfo->dwTradeState = 0;
		UnitClearFlag(hUnit, 12582912);
		ptPlayerInfo = UnitGetPlrInfo(hUnit);
		ptClient = ptPlayerInfo->ptClient;
		GameLog(3, "[HACKLIST]  PlayerTradeUpdate: Player %s caught in bad trade state", ptPlayerInfo->szName);
#line 3519
		GameRemoveClient(ptGame, ptClient->dwClientId, D2_THIS_FILE, __LINE__);
		break;
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00568d10) */
void __fastcall PlrTradeRestore(GAME *ptGame, UNIT *hUnit)
{
	PlrTradeCreate(ptGame, hUnit);
	UnitSetChanged(hUnit, TRUE);
	PlrTradeRestoreInventory(ptGame, hUnit, TRUE);
	PlrTradeFree(ptGame, hUnit);
	ITEMSModeResetBookSkills(ptGame, hUnit);
	EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1, 0, 0);
}
