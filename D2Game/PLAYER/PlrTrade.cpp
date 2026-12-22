#define D2_THIS_FILE "C:\\Src\\Diablo2\\Source\\D2Game\\Player\\PlrTrade.cpp"
#include <windows.h>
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
#include "../OBJECTS/ObjMode.h"
#include "../QUESTS/a1q4.h"
#include "../QUESTS/a2q3.h"
#include "../QUESTS/a2q4.h"
#include "../QUESTS/a3q3.h"
#include "Player.h"
#include "PlrSave.h"
#include "PlrTrade.h"
#include "../QUESTS/a4q3.h"
#include "../UNIT/SUnit.h"
#include "UnitStat.h"

#define UNIT_PLAYER			0
#define UNIT_OBJECT			2
#define UNIT_ITEM			4
#define STAT_GOLD			14
#define STAT_GOLDBANK		15
#define STAT_QUANTITY		70
#define INVPAGE_TRADE		2
#define INVPAGE_CUBE		3
#define TRADE_DATA_SIZE		8192

#pragma pack(push, 1)
struct PLRTRADEOPENPACKET
{
 	BYTE		bCmd;
 	char		szName[16];
 	DWORD		dwUnitId;
};
#pragma pack(pop)

CLIENT * __fastcall ClientGetNext(CLIENT *ptClient);
void __fastcall SCmdSendSystemMsg(CLIENT *ptClient, const SCMDSYSTEMMSG *pSystemMsg);
void __fastcall SCmdSendTradeEvent(CLIENT *ptClient, BYTE bValue);
void __fastcall SCmdSendTradeName(CLIENT *ptClient, const void *pPacket);
void __fastcall SCmdSendTradeGold(CLIENT *ptClient, DWORD dwGold, BYTE bOwnOffer);
int __fastcall PlrSaveReadItems(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead);
void __fastcall ITEMSModeResetScrollSkill(UNIT *hUnit, UNIT *hItem);

#define CUBE_NUM_INPUTS		7
#define CUBE_NUM_OUTPUTS	1
#define CUBE_NUM_MODS		5
#define CUBE_MAX_ITEMS		48

struct CUBEITEM
{
 	WORD		wFlags;
 	WORD		wClass;
 	WORD		wUnique;
 	BYTE		bQuality;
 	BYTE		bQuantity;
};
typedef struct CUBEITEM CUBEITEM;

struct CUBEINPUTTXT
{
 	char		szText[24];
 	CUBEITEM	tItem;
};
typedef struct CUBEINPUTTXT CUBEINPUTTXT;

struct CUBEMODTXT
{
 	int			mod;
 	short		param;
 	short		min;
 	short		max;
 	BYTE		chance;
 	BYTE		unobserved_b[1];
};
typedef struct CUBEMODTXT CUBEMODTXT;

struct CUBEOUTPUTTXT
{
 	char		szText[24];
 	CUBEITEM	tItem;
 	BYTE		bType;
 	BYTE		lvl;
 	BYTE		plvl;
 	BYTE		ilvl;
 	WORD		wPrefix[3];
 	WORD		wSuffix[3];
 	CUBEMODTXT	tMod[CUBE_NUM_MODS];
};
typedef struct CUBEOUTPUTTXT CUBEOUTPUTTXT;

struct CUBEMAINTXT
{
 	BYTE		enabled;
 	BYTE		min_diff;
 	BYTE		start_day;
 	BYTE		stop_day;
 	BYTE		weekday;
 	BYTE		playerclass;
 	BYTE		numinputs;
 	BYTE		unobserved_7[1];
 	WORD		version;
 	CUBEINPUTTXT	tInput[CUBE_NUM_INPUTS];
 	BYTE		unobserved_ea[2];
 	CUBEOUTPUTTXT	tOutput[CUBE_NUM_OUTPUTS];
};
typedef struct CUBEMAINTXT CUBEMAINTXT;

struct ITEMSTXTTIERS
{
 	BYTE		unobserved_000[324];
 	DWORD		code;
 	DWORD		normcode;
 	DWORD		ubercode;
 	DWORD		ultracode;
};
#define ITEMSTXTTIER(ptItemsTxt)	((struct ITEMSTXTTIERS *)(ptItemsTxt))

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

struct CUBEDATE
{
 	int			nDayOfWeek;
 	int			nMonth;
 	int			nDay;
 	int			nYear;
};
typedef struct CUBEDATE CUBEDATE;

typedef BOOL (__fastcall *PFNCUBEFUNCTION)(GAME *ptGame, UNIT *hUnit);

BOOL __fastcall PlrTradeCubeCowPortal(GAME *ptGame, UNIT *hUnit);

static const PFNCUBEFUNCTION sgapfnCubeFunctions[2] = { NULL, PlrTradeCubeCowPortal };

static BOOL sgfCubeAllRecipes = FALSE;

int __fastcall PlrSaveOperateStash(OBJOPERATE *pObjectParam)
{
	void *hRoom;

	if (pObjectParam->dwClassId == 267)
	{
		hRoom = (void *)D2CommonUnitGetPathRoom(pObjectParam->hPlayer);
		if (hRoom)
			if (D2CommonDungeonRoomIsTown(hRoom))
			{
				hRoom = (void *)D2CommonUnitGetPathRoom(pObjectParam->hObject);
				if (hRoom)
					if (D2CommonDungeonRoomIsTown(hRoom))
					{
						SUnitSetInteract(pObjectParam->hPlayer, 2, pObjectParam->hObject->dwId);
#line 54
						SCmdSendTradeEvent(SUnitGetClient(pObjectParam->hPlayer, D2_THIS_FILE, __LINE__), 16);
						ITEMSModeResetBookSkills(pObjectParam->ptGame, pObjectParam->hPlayer);
					}
			}
	}
	return 0;
}

BOOL __fastcall PlrTradeCubeCheckInput(void *hInventory, CUBEMAINTXT *ptRecipe, int nInput, CUBESETUP *ptSetup, int *anUsed)
{
	CUBEINPUTTXT *ptInput;
	ITEMSTXT *ptInputStats;
	ITEMSTXT *ptItemStats;
	void *ptNode;
	UNIT *hItem;
	DWORD dwCode;
	BOOL fSingle;
	int nCount, nNumber, nItems, nQuantity;

	if (!hInventory)
		return FALSE;
	ptInput = &ptRecipe->tInput[nInput];
	if (!(ptInput->tItem.wFlags & 3))
		return TRUE;
	fSingle = TRUE;
	nCount = 0;
	nNumber = ptInput->tItem.bQuantity;
	if (nNumber <= 0)
		nNumber = 1;
	ptInputStats = NULL;
	if ((ptInput->tItem.wFlags & 1) && ptInput->tItem.wClass != 65535)
		ptInputStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(ptInput->tItem.wClass);
	nItems = 0;
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory); ptNode; )
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (!hItem || D2CommonITEMSDataGetPage(hItem) != INVPAGE_CUBE)
			continue;
		nItems++;
		ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
		if (!ptItemStats)
		{
#line 293
			D2ASSERT(ptItemStats);
			return nCount == nNumber;
		}
		if (ptInput->tItem.wFlags & 1)
		{
			if (ptInput->tItem.wClass != 65535)
			{
				if (ptInput->tItem.wFlags & 128)
				{
					dwCode = D2CommonITEMSGetTypeCode(hItem);
					if (dwCode == ITEMSTXTTIER(ptItemStats)->normcode)
					{
						if (ptInputStats->code != ITEMSTXTTIER(ptItemStats)->normcode)
							continue;
					}
					else if (dwCode == ITEMSTXTTIER(ptItemStats)->ubercode)
					{
						if (ptInputStats->code != ITEMSTXTTIER(ptItemStats)->normcode && ptInputStats->code != ITEMSTXTTIER(ptItemStats)->ubercode)
							continue;
					}
					else if (dwCode == ITEMSTXTTIER(ptItemStats)->ultracode)
					{
						if (ptInputStats->code != ITEMSTXTTIER(ptItemStats)->normcode && ptInputStats->code != ITEMSTXTTIER(ptItemStats)->ubercode && ptInputStats->code != ITEMSTXTTIER(ptItemStats)->ultracode)
							continue;
					}
					else
						continue;
				}
				else if (ptInput->tItem.wClass != hItem->dwClassId)
					continue;
			}
		}
		else if (ptInput->tItem.wFlags & 2)
		{
			if (!D2CommonITEMSIsA(hItem, ptInput->tItem.wClass))
				continue;
		}
		if (ptInput->tItem.bQuality && D2CommonITEMSDataGetModType(hItem) != ptInput->tItem.bQuality)
			continue;
		if ((ptInput->tItem.wFlags & 64) && D2CommonITEMSDataGetUniqueOrSetRow(hItem) != ptInput->tItem.wUnique - 1)
			continue;
		if (ptInput->tItem.wFlags & 4)
		{
			if (D2CommonITEMSCurGemSockets(hItem) > 0)
				continue;
		}
		else if (ptInput->tItem.wFlags & 8)
		{
			if (D2CommonITEMSCurGemSockets(hItem) <= 0)
				continue;
		}
		if (ptInput->tItem.wFlags & 32)
		{
			if (D2CommonITEMSTestEthereal(hItem))
				continue;
		}
		else if (ptInput->tItem.wFlags & 16)
		{
			if (!D2CommonITEMSTestEthereal(hItem))
				continue;
		}
		if (!nInput && (ptRecipe->tOutput[0].tItem.wFlags & 48) && (ptRecipe->tOutput[0].tItem.wFlags & 4) && !D2CommonITEMSGetTypeGemSockets(hItem))
			continue;
		if (nItems < CUBE_MAX_ITEMS && anUsed[nItems - 1])
			continue;
		if (!nInput)
		{
			ptSetup->nLevel = D2CommonITEMSGetLevelId(hItem);
			if (ptRecipe->tOutput[0].tItem.wFlags & 16)
				ptSetup->dwClassId = hItem->dwClassId;
			else if (ptRecipe->tOutput[0].tItem.wFlags & 32)
				ptSetup->hItem = hItem;
		}
		if (nItems < CUBE_MAX_ITEMS)
			anUsed[nItems - 1] = TRUE;
		nQuantity = D2CommonStatsUnitGetValue(hItem, STAT_QUANTITY);
		if (nQuantity)
			nCount += nQuantity;
		else
			nCount++;
		if (D2CommonITEMSGetTypeStackable(hItem))
			fSingle = FALSE;
	}
	if (!fSingle)
		return nCount >= nNumber;
	return nCount == nNumber;
}

WORD __fastcall PlrTradeCubeGetRandomClass(GAME *ptGame, int nLevel, int nType)
{
	WORD awClasses[256];
	ITEMSTATSDATATBLDESC *ptItemStats;
	ITEMSTXT *ptRecord;
	int nClasses, nStart, nEnd, i;

	ptItemStats = (ITEMSTATSDATATBLDESC *)D2CommonItemTblsGetItemStatsDesc();
	nClasses = 0;
#line 455
	D2ASSERT(ptItemStats);
	nStart = ptItemStats->nSize ? D2CommonSeedRand((D2SEED *)&ptGame->ptAct[NUM_ACTS], ptItemStats->nSize) : 0;
	nEnd = nStart - 1;
	if (nEnd < 0)
		nEnd = ptItemStats->nSize - 1;
	for (i = nStart; i != nEnd; )
	{
		if (nClasses >= 256)
			break;
		if (D2CommonITEMSIsAByIndex(i, nType))
		{
			ptRecord = &ptItemStats->ptItemStats[i];
			if (ptRecord->spawnable && ptGame->wField50New >= ptRecord->wVersion && ptRecord->level <= nLevel)
				awClasses[nClasses++] = (WORD)i;
		}
		i++;
		if (i >= ptItemStats->nSize)
			i = 0;
	}
	if (!nClasses)
		return 0;
	return awClasses[D2CommonSeedRand((D2SEED *)&ptGame->ptAct[NUM_ACTS], nClasses)];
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
	if (!ptInventory)
		return 0;
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (hItem && D2CommonITEMSDataGetPage(hItem) == INVPAGE_CUBE)
		{
			dwFlags = 0;
			D2CommonITEMSSetOrClearFlags(&dwFlags, 32, TRUE);
			D2CommonITEMSDataSetPreviousPage(hItem, INVPAGE_CUBE);
			SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
			ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
			nRemoved++;
		}
	}
	return nRemoved;
}

UNIT *__fastcall PlrTradeCubeCreate(GAME *ptGame, UNIT *hUnit, CUBEMAINTXT *ptRecipe, CUBESETUP *ptSetup)
{
	UNIT *ahItem[CUBE_NUM_OUTPUTS];
	BOOL fDone;
	CUBEPROPERTY tProperty;
	ITEMCREATE tCreate;
	CUBEOUTPUTTXT *ptOutput;
	CUBEMODTXT *ptMod;
	CLIENT *ptClient;
	ITEMSTXT *ptItemStats;
	UNIT *hItem, *hInput;
	BOOL bAdded;
	int nItemLevel, nLevel, nClassId, nSockets, nQuantity;
	int i, j;

	fDone = FALSE;
	for (i = 0; i < CUBE_NUM_OUTPUTS; i++)
	{
		ptOutput = &ptRecipe->tOutput[i];
		ahItem[i] = NULL;
		nItemLevel = 0;
		if (ptOutput->lvl)
			nItemLevel = ptOutput->lvl;
		else
		{
			if (ptOutput->plvl)
				nItemLevel = D2CommonStatsUnitGetValue(hUnit, 12) * ptOutput->plvl / 100;
			if (ptOutput->ilvl)
				nItemLevel += ptSetup->nLevel * ptOutput->ilvl / 100;
		}
		nLevel = D2Min(D2Max(nItemLevel, 1), 99);
		if (ptOutput->bType && ptOutput->bType < 2 && sgapfnCubeFunctions[ptOutput->bType])
			fDone = sgapfnCubeFunctions[ptOutput->bType](ptGame, hUnit);
		if (ptOutput->tItem.wFlags & 32)
		{
			hInput = ptSetup->hItem;
			D2CommonITEMSDataSetPage(hInput, 255);
			D2CommonUnitSetMode(hInput, 4);
			ahItem[i] = ITEMSDuplicate(ptGame, hInput, NULL, TRUE);
			D2CommonUnitSetMode(ahItem[i], 4);
			D2CommonITEMSDataSetPage(hInput, INVPAGE_CUBE);
			ptSetup->hItem = NULL;
		}
		else
		{
			if (ptOutput->tItem.wFlags & 16)
				nClassId = ptSetup->dwClassId;
			else if (ptOutput->tItem.wFlags & 1)
				nClassId = ptOutput->tItem.wClass;
			else if (ptOutput->tItem.wFlags & 2)
				nClassId = PlrTradeCubeGetRandomClass(ptGame, nLevel, ptOutput->tItem.wClass);
			else
				goto lbMods;
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.wVersion = ptGame->wField50New;
			tCreate.dwClassId = nClassId;
			tCreate.hSpawner = hUnit;
			tCreate.nX = 0;
			tCreate.nY = 0;
			tCreate.hRoom = NULL;
			tCreate.dwQuality = ptOutput->tItem.bQuality;
			tCreate.dwFileIndex = ptOutput->tItem.wUnique;
			tCreate.ptGame = ptGame;
			tCreate.dwMode = 4;
			tCreate.wCreateFlags = 1;
			tCreate.nLevel = nLevel;
			for (j = 0; j < 3; j++)
				tCreate.anPrefix[j] = ptOutput->wPrefix[j];
			for (j = 0; j < 3; j++)
				tCreate.anSuffix[j] = ptOutput->wSuffix[j];
			if ((ptOutput->tItem.wFlags & 4) && !ptOutput->tItem.bQuantity)
				tCreate.dwRollFlags |= 16;
			else
				tCreate.dwRollFlags |= 8;
			if (ptOutput->tItem.wFlags & 8)
				tCreate.dwRollFlags |= 4;
			else
				tCreate.dwRollFlags |= 2;
			ahItem[i] = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		}
lbMods:
		if (ahItem[i])
		{
			fDone = TRUE;
			for (j = 0; j < CUBE_NUM_MODS; j++)
			{
				ptMod = &ptOutput->tMod[j];
				if (ptMod->mod < 0)
					continue;
				if (ptMod->chance > 0 && ptMod->chance < 100 && (int)D2CommonSeedRand(&ahItem[i]->tSeed, 100) > ptMod->chance)
					continue;
				tProperty.nMod = ptMod->mod;
				tProperty.nParam = ptMod->param;
				tProperty.nMin = ptMod->min;
				tProperty.nMax = ptMod->max;
				D2CommonITEMSModsApplyAffixProperty(ahItem[i], &tProperty, ptGame->fExpansion);
			}
			if (ptOutput->tItem.wFlags & 4)
			{
				if (ptOutput->tItem.bQuantity && !D2CommonStatsUnitGetValue(ahItem[i], 194) && !(D2CommonITEMSDataGetFlags(ahItem[i]) & 2048))
				{
					nSockets = D2CommonITEMSGetTypeGemSockets(ahItem[i]);
					nSockets = min(nSockets, ptOutput->tItem.bQuantity);
					switch ((int)D2CommonITEMSDataGetModType(ahItem[i]))
					{
					case 4:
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
						D2CommonITEMSDataSetFlags(ahItem[i], 2048, TRUE);
						D2CommonITEMSAddGemSockets(ahItem[i], nSockets);
					}
				}
			}
			else if (ptOutput->tItem.bQuantity && D2CommonITEMSGetTypeStackable(ahItem[i]))
			{
				nQuantity = D2CommonITEMSGetTypeMaxStack(ahItem[i]);
				nQuantity = min(nQuantity, ptOutput->tItem.bQuantity);
				D2CommonStatsUnitSetValue(ahItem[i], STAT_QUANTITY, nQuantity);
			}
		}
	}
	if (fDone)
	{
#line 685
		ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
		PlrTradeRemoveCubeItems(ptGame, hUnit, ptClient);
		SUnitSetEvent(hUnit, 4, hUnit);
		for (i = 0; i < CUBE_NUM_OUTPUTS; i++)
		{
			hItem = ahItem[i];
			if (!hItem)
				continue;
			D2CommonITEMSDataSetPage(hItem, INVPAGE_CUBE);
#line 696
			bAdded = ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, hItem->dwId, 0, 0, TRUE, TRUE, NULL);
			D2ASSERT(bAdded);
			D2CommonITEMSDataSetFlags(hItem, 16, TRUE);
			ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
			if (ptItemStats->quest)
			{
				if (ptItemStats->code == 544502632)
					A2Q4StaffMade(ptGame, hUnit);
				else if (ptItemStats->code == 540173937)
					A3Q2FlailMade(ptGame, hUnit);
			}
		}
		return ahItem[0];
	}
	return NULL;
}

void __stdcall PlrTradeCubeGetDate(CUBEDATE *ptDate)
{
	SYSTEMTIME tTime;

	GetLocalTime(&tTime);
	ptDate->nDayOfWeek = tTime.wDayOfWeek + 1;
	ptDate->nMonth = tTime.wMonth;
	ptDate->nDay = tTime.wDay;
	ptDate->nYear = tTime.wYear;
}

void __fastcall PlrSaveSendEventMsg(UNIT *hUnit, BYTE bEvent, char *szName)
{
	SCMDSYSTEMMSG tMsg;

	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bEvent = bEvent;
	tMsg.bColor = 0;
	tMsg.dwArg = 0;
	if (szName)
	{
		StormSStrCopy(tMsg.bPlayerName, szName, 2147483647);
		tMsg.bPlayerName[sizeof(tMsg.bPlayerName) - 1] = 0;
	}
	else
		tMsg.bPlayerName[0] = 0;
#line 1250
	SCmdSendSystemMsg(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tMsg);
}

#define PlrTradeIsInTown(hUnit)	D2CommonDungeonLevelIsTown(D2CommonDungeonRoomGetLevelId(D2CommonUnitGetPathRoom(hUnit)))

void __fastcall PlrSaveRequestTrade(GAME *ptGame, UNIT *hUnit, UNIT *hOther)
{
	PLRINFO *ptOtherInfo, *ptPlrInfo;
	DWORD dwTick;

	if (PlayerIsBusy(hUnit))
		return;
	if (A4Q3MonsterKilled(ptGame))
		return;
	dwTick = GetTickCount();
	ptOtherInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hOther);
	ptPlrInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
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
					SUnitSetInteract(hUnit, 0, hOther->dwId);
					SUnitSetInteract(hOther, 0, hUnit->dwId);
#line 1371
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

static BOOL __fastcall PlrTradeCreate(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *hTrade;

	ptPlayerInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	if (ptPlayerInfo->hTrade)
		return FALSE;
#line 1081
	hTrade = (PLRTRADE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PLRTRADE));
#line 1082
	hTrade->pbData = (BYTE *)D2ALLOCPOOL(ptGame->pMemPool, TRADE_DATA_SIZE);
	hTrade->nSize = PlrSaveWriteItems(ptGame, hUnit, hTrade->pbData, TRADE_DATA_SIZE, FALSE, FALSE);
	hTrade->ptItems = NULL;
	hTrade->dwGoldOffered = 0;
	hTrade->dwChangeTick = 0;
	hTrade->dwStartGold = D2CommonStatsUnitGetValue(hUnit, STAT_GOLD);
	ptPlayerInfo->hTrade = hTrade;
	return TRUE;
}

static void __fastcall PlrTradeFree(GAME *ptGame, UNIT *hUnit);

static __inline void PlrTradeBankI(GAME *ptGame, UNIT *hUnit, WORD wCmd, DWORD dwId, DWORD dwArg)
{
	void *hRoom;
	DWORD dwMax;
	UNIT *hObject;
	DWORD dwBank;
	DWORD dwInteractType, dwInteractId;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwId);
	if (!hObject || hObject->dwClassId != OBJECT_BANK)
		return;
	hRoom = (void *)D2CommonUnitGetPathRoom(hUnit);
	if (!hRoom || !D2CommonDungeonRoomIsTown(hRoom))
		return;
	hRoom = (void *)D2CommonUnitGetPathRoom(hObject);
	if (!hRoom || !D2CommonDungeonRoomIsTown(hRoom))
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
		if ((int)dwArg <= 0 || (int)dwArg > D2CommonStatsUnitGetValue(hUnit, STAT_GOLDBANK))
			return;
		if (D2CommonStatsUnitGetValue(hUnit, STAT_GOLD) + (int)dwArg <= (int)D2CommonUnitCalcGoldLimit(hUnit))
		{
			ITEMSAddGold(ptGame, hUnit, dwArg);
			UnitStatAdd(hUnit, STAT_GOLDBANK, -dwArg);
		}
		else
			SUnitSetEvent(hUnit, 18, hUnit);
		return;
	case 20:
		if ((int)dwArg <= 0 || (int)dwArg > D2CommonStatsUnitGetValue(hUnit, STAT_GOLD))
			return;
		dwMax = D2CommonUnitCalcGoldBankLimit(hUnit);
		dwBank = D2CommonStatsUnitGetValue(hUnit, STAT_GOLDBANK);
		if (dwBank + dwArg > dwMax)
		{
			if (dwBank >= dwMax)
				return;
			UnitStatAdd(hUnit, STAT_GOLDBANK, dwMax - dwBank);
			UnitStatAdd(hUnit, STAT_GOLD, dwBank - dwMax);
			return;
		}
		UnitStatAdd(hUnit, STAT_GOLD, -dwArg);
		UnitStatAdd(hUnit, STAT_GOLDBANK, dwArg);
		return;
	}
	return;
}

static __inline void PlrTradeSendName(UNIT *hTo, UNIT *hFrom, PLRTRADEOPENPACKET *pPacket)
{
	memcpy(pPacket->szName, ClientGetName(SUnitGetClient(hFrom, D2_THIS_FILE, __LINE__)), sizeof(pPacket->szName));
	pPacket->szName[15] = '\0';
	pPacket->dwUnitId = hFrom->dwId;
	SCmdSendTradeName(SUnitGetClient(hTo, D2_THIS_FILE, __LINE__), pPacket);
}

static __inline BOOL PlrTradeCanTakeItems(GAME *ptGame, UNIT *hFrom, UNIT *hTo)
{
	void *ptNode, *ptNext;
	UNIT *hItem;

	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (D2CommonITEMSDataGetPage(hItem) == INVPAGE_TRADE)
			if (!ITEMSModeCanTakeQuestItem(ptGame, hTo, hItem))
				return FALSE;
	}
	return TRUE;
}

static void __fastcall PlrTradeCommit(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
	PLRTRADE *hTrade;
	DWORD dwSum;
	BOOL fFirstFits;

	hTrade = ptPlayerInfo1->hTrade;
	if (hTrade->dwGoldOffered)
	{
		if (D2CommonStatsUnitGetValue(hUnit, STAT_GOLD) < (int)hTrade->dwGoldOffered)
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			return;
		}

		if (((DWORD)D2CommonStatsUnitGetValue(hOther, STAT_GOLD) + hTrade->dwGoldOffered) > D2CommonUnitCalcGoldLimit(hOther))
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
#line 1593
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 10);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 9);
			return;
		}
	}
	hTrade = ptPlayerInfo2->hTrade;
	if (hTrade->dwGoldOffered)
	{
		if (D2CommonStatsUnitGetValue(hOther, STAT_GOLD) < (int)hTrade->dwGoldOffered)
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			return;
		}

		if (((DWORD)D2CommonStatsUnitGetValue(hUnit, STAT_GOLD) + hTrade->dwGoldOffered) > D2CommonUnitCalcGoldLimit(hUnit))
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
#line 1613
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 9);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 10);
			return;
		}
	}
	fFirstFits = FALSE;
	if (!D2CommonINVENTORYTestTradeSpace(ptGame->pMemPool, hUnit, hOther, &fFirstFits))
	{
		ptPlayerInfo1->hTrade->dwGoldOffered = 0;
		ptPlayerInfo2->hTrade->dwGoldOffered = 0;
		if (fFirstFits)
		{
#line 1629
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 9);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 10);
		}
		else
		{
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 10);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 9);
		}
		PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
		return;
	}
	if (PlrTradeCanTakeItems(ptGame, hUnit, hOther))
	{
		if (PlrTradeCanTakeItems(ptGame, hOther, hUnit))
		{
			hUnit->dwFlags |= 8388608;
			hOther->dwFlags |= 8388608;
			ptPlayerInfo1->dwTradeState = 9;
			ptPlayerInfo2->dwTradeState = 9;
			EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
			EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1);
			if (!PlrTradeMoveItems(ptGame, hUnit, hOther))
			{
				PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				return;
			}
			if (!PlrTradeMoveItems(ptGame, hOther, hUnit))
			{
				PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				return;
			}
			hTrade = ptPlayerInfo1->hTrade;
			if (hTrade->dwGoldOffered)
			{
				if (D2CommonStatsUnitGetValue(hUnit, STAT_GOLD) >= (int)hTrade->dwGoldOffered)
					UnitStatAdd(hUnit, STAT_GOLD, -(int)hTrade->dwGoldOffered);
				ITEMSAddGold(ptGame, hOther, hTrade->dwGoldOffered);
			}
			hTrade = ptPlayerInfo2->hTrade;
			if (hTrade->dwGoldOffered)
			{
				if (D2CommonStatsUnitGetValue(hOther, STAT_GOLD) >= (int)hTrade->dwGoldOffered)
					UnitStatAdd(hOther, STAT_GOLD, -(int)hTrade->dwGoldOffered);
				ITEMSAddGold(ptGame, hUnit, hTrade->dwGoldOffered);
			}
			SUnitResetInteract(hUnit);
			SUnitResetInteract(hOther);
			PlrTradeFree(ptGame, hUnit);
			PlrTradeFree(ptGame, hOther);
			ITEMSModeResetBookSkills(ptGame, hUnit);
			ITEMSModeResetBookSkills(ptGame, hOther);
#line 1701
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 13);
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 13);
			return;
		}
	}
	PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
}

int __fastcall PlrTradeCubeCountItems(void *hInventory);
BOOL __fastcall PlrTradeCubeCheckInputs(void *hInventory, CUBEMAINTXT *ptRecipe, CUBESETUP *ptSetup);

static __inline void PlrTradeCubeI(GAME *ptGame, UNIT *hUnit, WORD wCmd)
{
	DWORD dwInteractType, dwInteractId;
	CUBEMAINTXT *ptRecipe;
	int nItems, i;
	CUBEDATE tDate;
	CUBESETUP tSetup;

	switch (wCmd)
	{
	case 23:
		if (SUnitGetInteract(hUnit, &dwInteractType, &dwInteractId) && dwInteractType == UNIT_ITEM)
			SUnitResetInteract(hUnit);
		ITEMSModeResetBookSkills(ptGame, hUnit);
		return;
	case 24:
	{
		static int snNumRecipes = D2CommonHoradricCubeGetRecipeCount();

		nItems = PlrTradeCubeCountItems(hUnit->ptInventory);
		if (!nItems)
			return;
		PlrTradeCubeGetDate(&tDate);
		for (i = 0; i < snNumRecipes; i++)
		{
			ptRecipe = (CUBEMAINTXT *)D2CommonHoradricCubeGetRecipe(i);
			if (!ptRecipe)
				return;
			if (!ptRecipe->enabled)
				if (!sgfCubeAllRecipes)
					continue;
			if (!ptGame->fExpansion)
				if (ptRecipe->version >= 100)
					continue;
			if (ptRecipe->min_diff > ptGame->bDifficultyLevel)
				continue;
			if (ptRecipe->playerclass != 255)
				if (ptRecipe->playerclass != hUnit->dwClassId)
					continue;
			if (ptRecipe->numinputs != nItems)
				continue;
			if (ptRecipe->start_day)
				if ((ptRecipe->start_day > tDate.nDay || ptRecipe->stop_day < tDate.nDay))
					continue;
			if (ptRecipe->weekday)
				if (ptRecipe->weekday != tDate.nDayOfWeek)
					continue;
			memset(&tSetup, 0, sizeof(tSetup));
			if (PlrTradeCubeCheckInputs(hUnit->ptInventory, ptRecipe, &tSetup))
			{
				PlrTradeCubeCreate(ptGame, hUnit, ptRecipe, &tSetup);
				return;
			}
		}
		return;
	}
	}
}

static __inline BOOL PlrTradeIsBusy(GAME *ptGame, UNIT *hUnit, UNIT *hOther)
{
	return INVENTORYModeHasItems(ptGame, hUnit) || INVENTORYModeHasItems(ptGame, hOther);
}

static __inline BOOL PlrTradeQuestCancel(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
	if (A4Q3MonsterKilled(ptGame))
	{
		PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
		return TRUE;
	}
	return FALSE;
}

static __inline void PlrTradeSetAccepted(UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
#line 1408
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
	SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 6);
	ptPlayerInfo1->dwTradeState = 3;
	ptPlayerInfo2->dwTradeState = 3;
}

int __fastcall PlrTradeCommand(GAME *ptGame, UNIT *hUnit, WORD wCmd, DWORD dwArg)
{
	DWORD dwType, dwId;
	UNIT *hOther, *hPlayer;
	PLRINFO *ptPlayerInfo1, *ptPlayerInfo2;
	CLIENT *ptClient;
	DWORD dwGold, dwMax, dwAmount, dwTick;

	if (!hUnit)
		return 1;
	if (SUnitGetInteract(hUnit, &dwType, &dwId))
	{
		if (wCmd >= 18)
			if (wCmd <= 20)
			{
				if (dwType != UNIT_OBJECT)
					return 1;
				PlrTradeBankI(ptGame, hUnit, wCmd, dwId, dwArg);
				return 0;
			}
		if (wCmd < 23 || wCmd > 24)
		{
		if (dwType != UNIT_PLAYER)
		{
#line 1812
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 13);
			return 3;
		}
		hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
		if (hOther)
		{
			ptPlayerInfo1 = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
			ptPlayerInfo2 = (PLRINFO *)D2CommonUnitGetPlrInfo(hOther);
			switch (wCmd)
			{
			case 2:
				if ((ptPlayerInfo1->dwTradeState == 2 || ptPlayerInfo1->dwTradeState == 1))
					if ((ptPlayerInfo2->dwTradeState == 2 || ptPlayerInfo2->dwTradeState == 1))
					{
						PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
						dwTick = GetTickCount();
						ptPlayerInfo2->dwTradeEndTick = dwTick;
						ptPlayerInfo1->dwTradeEndTick = dwTick;
						return 0;
					}
				if (PlrTradeIsBusy(ptGame, hUnit, hOther))
					return 0;
				PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				dwTick = GetTickCount();
				ptPlayerInfo2->dwTradeEndTick = dwTick;
				ptPlayerInfo1->dwTradeEndTick = dwTick;
				return 0;
			case 3:
				if (!INVENTORYModeHasItems(ptGame, hUnit))
					if (!INVENTORYModeHasItems(ptGame, hOther))
					{
						PLRTRADEOPENPACKET tPacket;

						if (PlrTradeQuestCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2))
							return 0;
						if (ptPlayerInfo1->dwTradeState != 2 || ptPlayerInfo2->dwTradeState != 1)
						{
							PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
							return 0;
						}
						PlrTradeSetAccepted(hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
						if (!PlrTradeCreate(ptGame, hUnit))
						{
#line 1873
							SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
							SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 12);
							return 0;
						}
						if (!PlrTradeCreate(ptGame, hOther))
						{
							PlrTradeFree(ptGame, hUnit);
							SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
							SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 12);
							return 0;
						}
						tPacket.bCmd = 120;
#line 1888
						memcpy(tPacket.szName, ClientGetName(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__)), sizeof(tPacket.szName));
						tPacket.szName[15] = '\0';
						tPacket.dwUnitId = hOther->dwId;
						SCmdSendTradeName(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tPacket);
						memcpy(tPacket.szName, ClientGetName(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__)), sizeof(tPacket.szName));
						tPacket.szName[15] = '\0';
						tPacket.dwUnitId = hUnit->dwId;
						SCmdSendTradeName(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), &tPacket);
						return 0;
					}
				PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				return 0;
			case 8:
				if (dwArg > (DWORD)D2CommonStatsUnitGetValue(hUnit, STAT_GOLD))
				{
					if (PlrTradeIsBusy(ptGame, hUnit, hOther))
						return 0;
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
					return 0;
				}
				dwMax = D2CommonUnitCalcGoldLimit(hOther);
				dwGold = D2CommonStatsUnitGetValue(hOther, STAT_GOLD);
				dwAmount = dwArg;
				if (dwGold + dwArg > dwMax)
					dwAmount = dwMax - dwGold;
				if (!ptPlayerInfo1->hTrade)
					return 0;
				ptPlayerInfo1->hTrade->dwGoldOffered = dwAmount;
#line 1935
				SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), dwAmount, 0);
				SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), dwAmount, 1);
				return 0;
			case 4:
				if (!INVENTORYModeHasItems(ptGame, hUnit))
					if (!INVENTORYModeHasItems(ptGame, hOther))
					{
						if (PlrTradeQuestCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2))
							return 0;
						if (ptPlayerInfo1->dwTradeState != 3)
#line 1951
							SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
						else if (D2CommonINVENTORYGetCursorItem(hUnit->ptInventory))
#line 1956
							SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
						else
						{
#line 1963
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
						return 0;
					}
#line 1980
				SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
				return 0;
			case 7:
				if (ptPlayerInfo1->dwTradeState == 4)
					ptPlayerInfo1->dwTradeState = 3;
				if (ptPlayerInfo2->dwTradeState == 4)
					ptPlayerInfo2->dwTradeState = 3;
#line 1993
				SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
				SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 6);
				break;
			}
		}
		else if (!INVENTORYModeHasItems(ptGame, hUnit))
#line 2002
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
		}
		else
		{
			if (dwType != UNIT_ITEM)
				return 3;
			PlrTradeCubeI(ptGame, hUnit, wCmd);
			return 0;
		}
		return 0;
	}
#line 2008
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
	return 0;
}

int __fastcall PlrTradeCubeCountItems(void *hInventory)
{
	void *ptNode;
	UNIT *hItem;
	int nCount;

	nCount = 0;
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory); ptNode; )
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (D2CommonITEMSDataGetPage(hItem) == INVPAGE_CUBE)
			nCount++;
	}
	return nCount;
}

BOOL __fastcall PlrTradeCubeCheckInputs(void *hInventory, CUBEMAINTXT *ptRecipe, CUBESETUP *ptSetup)
{
	int anUsed[CUBE_MAX_ITEMS];
	int i;

	if (!hInventory || !ptRecipe)
		return FALSE;
	memset(anUsed, 0, sizeof(anUsed));
	for (i = 0; i < CUBE_NUM_INPUTS; i++)
	{
		if (!PlrTradeCubeCheckInput(hInventory, ptRecipe, i, ptSetup, anUsed))
			return FALSE;
	}
	return TRUE;
}

static void __fastcall PlrTradeFree(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *hTrade;
	PLRTRADEITEM *ptEntry, *ptNext;

	ptPlayerInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	hTrade = ptPlayerInfo->hTrade;
	if (!hTrade)
		return;
#line 1110
	D2FREEPOOL(ptGame->pMemPool, hTrade->pbData);
	ptEntry = hTrade->ptItems;
	while (ptEntry)
	{
		ptNext = ptEntry->pNext;
		D2FREEPOOL(ptGame->pMemPool, ptEntry);
		ptEntry = ptNext;
	}
	hTrade->ptItems = NULL;
	D2FREEPOOL(ptGame->pMemPool, hTrade);
	ptPlayerInfo->hTrade = NULL;
}

void __fastcall PlrTradeCancel(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
	DWORD dwState;

	D2CommonUnitSetChanged(hUnit, TRUE);
	D2CommonUnitSetChanged(hOther, TRUE);
	hUnit->dwFlags |= 8388608;
	hOther->dwFlags |= 8388608;
	SUnitResetInteract(hUnit);
	SUnitResetInteract(hOther);
	PlrTradeRestoreItems(ptGame, hUnit, TRUE);
	PlrTradeRestoreItems(ptGame, hOther, TRUE);
	PlrTradeFree(ptGame, hUnit);
	PlrTradeFree(ptGame, hOther);
	dwState = 9;
	ptPlayerInfo1->dwTradeState = dwState;
	ptPlayerInfo2->dwTradeState = dwState;
	ITEMSModeResetBookSkills(ptGame, hUnit);
	ITEMSModeResetBookSkills(ptGame, hOther);
#line 1397
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
#line 1398
	SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 12);
	EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
	EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1);
}

void __fastcall PlrTradeRestoreItems(GAME *ptGame, UNIT *hUnit, BOOL fUnused)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *hTrade;
	int nRead;
	int i;
	int nGold;
	DWORD dwMode;
	void *ptNode;
	void *ptNext;
	UNIT *hItem;

	ptPlayerInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	if (!ptPlayerInfo->hTrade)
		return;
#line 1154
	SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 146, 0, hUnit->dwId);
	SUnitForEachPlayer(ptGame, PlrTradeSendUnitGone, hUnit);
	for (ptNode = (void *)D2CommonINVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (!hItem->dwMode)
			ITEMSModeResetScrollSkill(hUnit, hItem);
		D2CommonINVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
		D2CommonITEMSDataSetCmdFlags(hItem, 1, 1);
	}
	ITEMSModeUnequipAll(ptGame, hUnit);
	for (i = 1; i < 13; i++)
		D2CommonINVENTORYClearLocSlot(hUnit->ptInventory, i);
	hTrade = ptPlayerInfo->hTrade;
	PlrSaveReadItems(ptGame, hUnit, hTrade->pbData, 92, TRADE_DATA_SIZE, FALSE, &nRead);
	nGold = D2CommonStatsUnitGetValue(hUnit, STAT_GOLD);
	dwMode = hUnit->dwMode;
	if (nGold <= 0 || !dwMode || dwMode == 17)
		return;
	UnitStatAdd(hUnit, STAT_GOLD, -nGold);
	UnitStatAdd(hUnit, STAT_GOLD, hTrade->dwStartGold);
}

void __fastcall PlrTradeSendUnitGone(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	if (hPlayer == (UNIT *)pArg)
		return;
#line 1135
	SCmdSendUnitTypeId(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), 146, 0, ((UNIT *)pArg)->dwId);
}

void __fastcall PlrTradeReset(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
	ITEMSModeResetBookSkills(ptGame, hUnit);
	ITEMSModeResetBookSkills(ptGame, hOther);
	D2CommonUnitSetChanged(hUnit, TRUE);
	D2CommonUnitSetChanged(hOther, TRUE);
	hUnit->dwFlags |= 8388608;
	hOther->dwFlags |= 8388608;
	ptPlayerInfo1->hTrade->dwGoldOffered = 0;
	ptPlayerInfo2->hTrade->dwGoldOffered = 0;
	PlrTradeRestoreItems(ptGame, hUnit, TRUE);
	PlrTradeRestoreItems(ptGame, hOther, TRUE);
#line 1432
	SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, 0);
#line 1433
	SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, 1);
#line 1434
	SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 0, 0);
#line 1435
	SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 0, 1);
#line 1436
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
#line 1437
	SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 6);
	ptPlayerInfo1->dwTradeState = 5;
	ptPlayerInfo2->dwTradeState = 5;
	ITEMSModeResetBookSkills(ptGame, hUnit);
	ITEMSModeResetBookSkills(ptGame, hOther);
	EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
	EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1);
}

BYTE __fastcall PlrTradeMoveItems(GAME *ptGame, UNIT *hFrom, UNIT *hTo)
{
	CLIENT *ptClient;
	void *ptNode, *ptNext;
	UNIT *hItem, *hNewItem;
	DWORD dwClientFlag;

#line 1472
	dwClientFlag = ClientTestFlags(SUnitGetClient(hFrom, D2_THIS_FILE, __LINE__), 4);
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		if (D2CommonITEMSDataGetPage(hItem) != INVPAGE_TRADE)
			continue;
		hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, FALSE);
		if (!hNewItem)
			continue;
#line 3452
		if (D2CommonITEMSGetType(hNewItem) == 7)
#line 2801
		{
			D2CommonITEMSSetNameBuffer(hNewItem, D2CommonITEMSGetNameBuffer(hItem));
			D2CommonITEMSDataSetEarLevel(hNewItem, D2CommonITEMSDataGetEarLevelRaw((DWORD)hItem));
			D2CommonITEMSDataSetFlags(hNewItem, 32768, dwClientFlag);
		}
#line 1458
		else if (D2CommonITEMSDataTestFlags(hNewItem, 16777216))
			D2CommonITEMSSetNameBuffer(hNewItem, D2CommonITEMSGetNameBuffer(hItem));
		D2CommonUnitSetMode(hNewItem, 4);
		D2CommonITEMSDataSetPage(hNewItem, 0);
#line 1498
		if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hTo, hNewItem->dwId, 0, 0, TRUE, TRUE, NULL))
		{
#line 1500
			SCmdSendTradeEvent(SUnitGetClient(hFrom, D2_THIS_FILE, __LINE__), 10);
			SCmdSendTradeEvent(SUnitGetClient(hTo, D2_THIS_FILE, __LINE__), 9);
			return FALSE;
		}
		if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__) && !ITEMSModeCopySockets(ptGame, hTo, hItem, hNewItem, TRUE))
		{
#line 1508
			SCmdSendTradeEvent(SUnitGetClient(hFrom, D2_THIS_FILE, __LINE__), 10);
			SCmdSendTradeEvent(SUnitGetClient(hTo, D2_THIS_FILE, __LINE__), 9);
			return FALSE;
		}
	}
#line 1520
	ptClient = SUnitGetClient(hFrom, D2_THIS_FILE, __LINE__);
	for (ptNode = D2CommonINVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
		BYTE bPage;
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
		bPage = D2CommonITEMSDataGetPage(hItem);
		if (bPage == 1 || bPage == INVPAGE_TRADE)
		{
			DWORD dwFlags;

			if (bPage == INVPAGE_TRADE)
				ITEMSModeResetScrollSkill(hFrom, hItem);
			dwFlags = 0;
			D2CommonITEMSSetOrClearFlags(&dwFlags, 32, TRUE);
			((DWORD (__stdcall *)(DWORD, BYTE))D2CommonITEMSDataSetPreviousPageRaw)((DWORD)hItem, bPage);
			SCmdSendItemFromGrid(ptClient, hFrom, hItem, dwFlags);
			ITEMSModeRemoveGridItem(ptGame, hFrom, hItem, FALSE);
		}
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
	if (!hOther)
		return;
	SUnitResetInteract(hUnit);
	if (!SUnitGetInteract(hOther, &dwType, &dwId) || dwType != UNIT_PLAYER || dwId != hUnit->dwId)
		return;
	((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->dwTradeState = 9;
	EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
	PlrTradeRestoreItems(ptGame, hUnit, FALSE);
	PlrTradeRestoreItems(ptGame, hOther, TRUE);
	PlrTradeFree(ptGame, hUnit);
	PlrTradeFree(ptGame, hOther);
#line 2042
	SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 12);
	SUnitResetInteract(hOther);
	((PLRINFO *)D2CommonUnitGetPlrInfo(hOther))->dwTradeState = 9;
	EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1);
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
#line 2147
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
		return;
	}
	hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
	if (!hOther)
	{
#line 2155
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
		return;
	}
	hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, FALSE);
	nX = D2CommonUnitGetX(hItem);
	nY = D2CommonUnitGetY(hItem);
	D2CommonUnitSetMode(hNewItem, 4);
	D2CommonITEMSDataSetPage(hNewItem, 1);
#line 2179
	if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hOther, hNewItem->dwId, nX, nY, FALSE, TRUE, NULL))
	{
		ITEMSFree(ptGame, hNewItem);
		ptPlayerInfo1 = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
		ptPlayerInfo2 = (PLRINFO *)D2CommonUnitGetPlrInfo(hOther);
		PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
		return;
	}
#line 2191
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		ITEMSModeCopySockets(ptGame, hOther, hItem, hNewItem, TRUE);
	dwNewItemId = hNewItem->dwId;
	dwItemId = hItem->dwId;
	ptPlayerInfo1 = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	if (ptPlayerInfo1 && ptPlayerInfo1->hTrade)
	{
		hTrade = ptPlayerInfo1->hTrade;
#line 2085
		ptEntry = (PLRTRADEITEM *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PLRTRADEITEM));
		ptEntry->dwItemId = dwItemId;
		ptEntry->dwCopyId = dwNewItemId;
		ptEntry->pNext = hTrade->ptItems;
		hTrade->ptItems = ptEntry;
	}
	ptPlayerInfo1 = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	ptPlayerInfo2 = (PLRINFO *)D2CommonUnitGetPlrInfo(hOther);
	if (ptPlayerInfo1->dwTradeState == 4 || ptPlayerInfo2->dwTradeState == 4)
	{
#line 2205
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

	ptPlayerInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	if (!ptPlayerInfo || !ptPlayerInfo->hTrade)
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
#line 2226
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
		return;
	}
	hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
	if (!hOther)
	{
#line 2235
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 12);
		return;
	}
	dwItemId = hItem->dwId;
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
	ptPlayerInfo1 = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	ptPlayerInfo2 = (PLRINFO *)D2CommonUnitGetPlrInfo(hOther);
	hTrade1 = ptPlayerInfo1->hTrade;
	hTrade2 = ptPlayerInfo2->hTrade;
	dwTick = GetTickCount() + 10000;
	hTrade1->dwChangeTick = dwTick;
	hTrade2->dwChangeTick = dwTick;
#line 2259
	SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 14);
#line 2260
	SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 14);
	if (ptPlayerInfo1->dwTradeState == 4 || ptPlayerInfo2->dwTradeState == 4)
	{
#line 2265
		SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, 0);
#line 2266
		SCmdSendTradeGold(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, 1);
#line 2267
		SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 0, 0);
#line 2268
		SCmdSendTradeGold(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 0, 1);
#line 1408
		SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
#line 1409
		SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 6);
		ptPlayerInfo1->dwTradeState = 3;
		ptPlayerInfo2->dwTradeState = 3;
	}
}

int __fastcall PlrTradeCopyItems(UNIT *hUnit, BYTE *pbBuffer, int nSize)
{
	PLRTRADE *hTrade;

	hTrade = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->hTrade;
	if (!hTrade)
		return 0;
	if (nSize < hTrade->nSize)
		return 0;
	memcpy(pbBuffer, hTrade->pbData, hTrade->nSize);
	return hTrade->nSize;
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

	ptPlayerInfo1 = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	if (SUnitGetInteract(hUnit, &dwType, &dwId))
	{
		if (dwType != UNIT_PLAYER)
			return 1;
		hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
		if (hOther)
		{
			ptPlayerInfo2 = (PLRINFO *)D2CommonUnitGetPlrInfo(hOther);
			if (!ptPlayerInfo2->hTrade)
				return 0;
			if (A4Q3MonsterKilled(ptGame))
				return 0;
			if ((hUnit->dwFlags & 8388608) || (hOther->dwFlags & 8388608))
				return 0;
		#line 2328
			D2ASSERT(ptPlayerInfo1->hTrade != NULL);
			nResult = 1;
			if (ptPlayerInfo1->dwTradeState == 4)
				nResult = 0;
			if (hItem)
			{
				ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
				if (ptItemStats->quest)
				{
					if (ptItemStats->code == 544763746)
					{
						for (ptNode = D2CommonINVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = ptNext)
						{
							ptNext = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
							hNodeItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
							if (D2CommonITEMSDataGetPage(hNodeItem) == INVPAGE_CUBE)
							{
								nResult = 0;
								PlrSaveSendEventMsg(hUnit, 10, NULL);
								break;
							}
						}
					}
					if (ITEMSFindByType(hOther, ptItemStats->code))
						nResult = 0;
				}
#line 2356
				else if (D2CommonITEMSDataTestFlags(hItem, 4096))
#line 3001
					nResult = 0; }
			hUnit->dwFlags |= 4194304;
			ptPlayerInfo1->dwTradeState = 7;
			ptPlayerInfo2->dwTradeState = 7;
			EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
			EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1);
#line 2368
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 6);
#line 2369
			SCmdSendTradeEvent(SUnitGetClient(hOther, D2_THIS_FILE, __LINE__), 6);
			return nResult;
		}
	}
	if ((int)ptPlayerInfo1->dwTradeState <= 4)
		return 1;
	return 0;
}

BOOL __fastcall PlrTradeIsFree(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwType, dwId;
	void *hNode;

	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType == UNIT_PLAYER)
	{
		for (hNode = D2CommonINVENTORYGetCategoryListHead(hUnit->ptInventory); hNode; hNode = (void *)D2CommonINVENTORYNodeGetNext(hNode))
		{
			if (D2CommonINVENTORYNodeGetCategory(hNode) == 2)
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

void __fastcall PlrTradeUpdate(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *hTrade;

	ptPlayerInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hUnit);
	if ((int)ptPlayerInfo->dwTradeState <= 4)
		return;
	if (ptPlayerInfo->dwTradeState == 7)
	{
		ptPlayerInfo->dwTradeState = 8;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
		return;
	}
	hTrade = ptPlayerInfo->hTrade;
	if (ptPlayerInfo->dwTradeState == 8)
	{
		hUnit->dwFlags &= ~4194304;
		if (hTrade->dwChangeTick)
		{
			ptPlayerInfo->dwTradeState = 11;
			EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 125);
			return;
		}
		ptPlayerInfo->dwTradeState = 3;
		return;
	}
	switch (ptPlayerInfo->dwTradeState)
	{
	case 11:
		if (hTrade->dwChangeTick < GetTickCount())
		{
			ptPlayerInfo->dwTradeState = 3;
			hUnit->dwFlags &= ~12582912;
			hTrade->dwChangeTick = 0;
#line 2511
			SCmdSendTradeEvent(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 15);
			return;
		}
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 25);
		break;
	case 9:
		ptPlayerInfo->dwTradeState = 10;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
		break;
	case 10:
		ptPlayerInfo->dwTradeState = 0;
		hUnit->dwFlags &= ~12582912;
		break;
	case 5:
		ptPlayerInfo->dwTradeState = 6;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
		break;
	case 6:
		ptPlayerInfo->dwTradeState = 3;
		hUnit->dwFlags &= ~12582912;
		break;
	}
}
