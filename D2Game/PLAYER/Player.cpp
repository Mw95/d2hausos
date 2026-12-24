/* The statement logic of the start item functions, those of the corpses, PlayerIsBusy, PlayerNewIntros and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\PLAYER\\Player.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../OBJECTS/ObjMode.h"
#include "Player.h"
#include "PlayerPets.h"
#include "PlrIntro.h"
#include "PlrModes.h"
#include "PlrTrade.h"
#include "../UNIT/Party.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUNITNPC.h"
#include "../QUESTS/a5q5.h"
#include "../AI/AiGeneral.h"
inline void __fastcall UnitStatSet(UNIT *hUnit, int nStat, int nValue);

#define PLAYER_MAX_GOLD_DROP	2000000000
#define ITEMCODE_BOX			544763746
#define PLAYER_NUM_ACTS			4
#define PLAYER_NUM_CLASSES		5
#define PLAYER_NUM_INITITEMS	10

void __fastcall PlayerCountAliveEach(GAME *ptGame, UNIT *hPlayer, void *pArg);

void __fastcall PlayerNewIntros(GAME *ptGame, UNIT *hPlayer)
{
	PLRINFO *ptPlrInfo;
	int i;

	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	if (ptPlrInfo)
	{
		for (i = 0; i < 3; i++)
			ptPlrInfo->ptIntro[i] = PlrIntroNew(ptGame);
		ptPlrInfo->dwBoughtItemId = 0;
	}
}

void __fastcall PlayerInitUnit(GAME *ptGame, UNIT *hUnit  , DWORD dwUnitId)
{
#line 71
	D2ASSERT(hUnit);
	hUnit->dwId = dwUnitId;
	hUnit->dwFlags0 |= 14;
	INVENTORYCreate(NULL, hUnit);
	hUnit->ptSkills = SkillsAllocNode(ptGame->pMemPool);
	SkillsRebuildCaches(hUnit);
	StatsUnitAllocStats(hUnit, 0, ITEMSModeStatChanged, ptGame);
	UnitCreatePlrInfo(hUnit);
	PlayerNewIntros(ptGame, hUnit);
	SUnitSetClient(hUnit, 0);
	EventUnitInit(ptGame, hUnit);
	ArenaUnitNew(ptGame, hUnit);
	PlayerPetsNew(ptGame, hUnit);
	SUnitSetAlignment(hUnit, 2, TRUE);
}

static __inline void PlayerFreeCorpses(GAME *ptGame, UNIT *hPlayer)
{
	void *ptNode;
	UNIT *hUnit;
	GAMEROOM *hRoom;

	for (ptNode = INVENTORYGetTrackedListHead(hPlayer->ptInventory); ptNode; ptNode = INVENTORYNodeGetTrackedNext(ptNode))
	{
		hUnit = SUnitFind(ptGame, UNIT_PLAYER, (DWORD)(INVENTORYNodeGetTrackedKey(ptNode)));
		if (hUnit)
		{
			hRoom = UnitGetPathRoom(hUnit);
			if (hRoom)
				DungeonRoomAddNode(hRoom, UnitGetType(hUnit), UnitGetId(hUnit));
			SUnitFree(ptGame, hUnit);
		}
	}
}

static __inline void PlayerFreeHpTrack(GAME *ptGame, PLRINFO *ptPlrInfo)
{
	HPTRACK *ptTrack;
	HPTRACK *ptNext;

	for (ptTrack = ptPlrInfo->ptHpTrack; ptTrack; ptTrack = ptNext)
	{
		ptNext = ptTrack->ptNext;
#line 43
		D2FREEPOOL(ptGame->pMemPool, ptTrack);
	}
	ptPlrInfo->ptHpTrack = NULL;
}

void PlayerFreeIntros(GAME *ptGame, UNIT *hPlayer)
{
	PLRINFO *ptPlrInfo;
	int i;

	ptPlrInfo = UnitGetPlrInfo(hPlayer);
	if (ptPlrInfo)
	{
		PlayerFreeHpTrack(ptGame, ptPlrInfo);
		for (i = 0; i < 3; i++)
		{
			PlrIntroFree(ptGame, ptPlrInfo->ptIntro[i]);
			ptPlrInfo->ptIntro[i] = NULL;
		}
	}
}

void __fastcall PlayerFreeUnit(GAME *ptGame, UNIT *hPlayer)
{
	PlayerPetsFree(ptGame, hPlayer);
	PartyRemovePlayer(ptGame, hPlayer);
	PlayerListFree(ptGame, hPlayer);
	SUnitDmgFreeHeld(ptGame, hPlayer);
	PlayerFreeCorpses(ptGame, hPlayer);
	SUnitFreeInventory(ptGame, hPlayer);
	INVENTORYDestroy(hPlayer->ptInventory);
	ArenaUnitFree(ptGame, hPlayer);
	PlayerFreeIntros(ptGame, hPlayer);
	UnitFreePlrInfo(ptGame->pMemPool, hPlayer);
	if (hPlayer->ptChatNode)
		ChatNodeFree(ptGame->pMemPool, hPlayer->ptChatNode);
	EventUnitFree(ptGame, hPlayer);
}

void __fastcall PlayerFreeAll(GAME *ptGame)
{
	UNIT *hUnit;
	UNIT *hNext;
	int i;

	for (i = 0; i < 128; i++)
	{
		for (hUnit = ptGame->pUnitList[UNIT_PLAYER][i]; hUnit; )
		{
			hNext = hUnit;
			hUnit = SUnitGetNextInList(hNext);
			SUnitFree(ptGame, hNext);
		}
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00534ab0): LevelClearRoomTargets is its only user */
void __fastcall PlayerClearTarget(GAME *ptGame, UNIT *hPlayer, UNIT *hTarget)
{
	if (hTarget == SUnitGetTarget(ptGame, hPlayer))
		UnitSetTarget(hPlayer, NULL);
}

void __fastcall PlayerStartMode(GAME *ptGame, UNIT *hUnit, DWORD dwX, DWORD dwY)
{
	PlrModeStartXY(ptGame, hUnit, NULL, 1, dwX, dwY, TRUE);
	EventAdd(ptGame, hUnit, EVENT_REGENERATE, ptGame->nFrame + 1, 0, 0);
	EventAdd(ptGame, hUnit, 11, ptGame->nFrame + 250, 0, 0);
}

static __inline BOOL __fastcall PlayerItemToInventory(UNIT *hItem, UNIT *hPlayer, GAME *ptGame, BOOL fAnywhere)
{
#line 180
	D2ASSERT(hItem);
#line 181
	D2ASSERT(hPlayer);
	ITEMSDataSetPage(hItem, 0);
#line 186
	if (ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hPlayer, UnitGetId(hItem), UnitReadX(hItem), UnitReadY(hItem), fAnywhere, TRUE, NULL))
		return TRUE;
	return FALSE;
}

static __inline BOOL __fastcall PlayerEquipNewItem(UNIT *hItem, UNIT *hPlayer, GAME *ptGame)
{
	int nResult;
	DWORD dwItemId;

#line 198
	D2ASSERT(hItem);
#line 199
	D2ASSERT(hPlayer);
	dwItemId = UnitGetId(hItem);
	return ITEMSModeEquipCursorItem(ptGame, hPlayer, dwItemId, ITEMSGetCategory(hItem), TRUE, &nResult) != 0;
}

static BOOL PlayerItemToBelt(GAME *ptGame, UNIT *hPlayer  , UNIT *hItem  )
{
	int nResult;

#line 216
	D2ASSERT(hItem);
#line 217
	D2ASSERT(hPlayer);
	return ITEMSModePutInBelt(ptGame, hPlayer, UnitGetId(hItem), UnitReadX(hItem), TRUE, &nResult);
}

#define PlayerItemFill(hItem) if (ITEMSIsA(hItem, 5)) StatsUnitSetValue(hItem, STATS_QUANTITY, 250, 0); else StatsUnitSetValue(hItem, STATS_DURABILITY, StatsUnitCalcMaxDurability(hItem), 0)

static __inline UNIT *PlayerCreateStartItem(GAME *ptGame, UNIT *hPlayer, CHARSTATSTXT *ptPlrStats, int nIndex, DWORD dwClass)
{
	UNIT *hNewItem;
	void *ptList;
	int nLevel;
	int nMaxStack;

	if (hPlayer == NULL)
		return NULL;
	nLevel = ITEMSGetUnitLevel(hPlayer, LEVEL_ID_NONE);
	hNewItem = ITEMSCreate(hPlayer, dwClass, ptGame, 4, 2, 1, 1, nLevel, FALSE, 0, 0);
	ptList = StatsGetListWithStateAndFlag(hNewItem, 0, 64);
	if (ptList)
	{
		StatsUnitUnlinkList(hNewItem, ptList);
		StatsListFree(ptList);
	}
	if (nIndex == 0 && ptPlrStats->StartSkill >= 0 && ptPlrStats->StartSkill < sgptDataTables->nNumSkills)
	{
		ptList = StatsGetListWithStateAndFlag(hNewItem, 0, 64);
		if (ptList == NULL)
		{
			ptList = StatsAllocList(UnitReadMemPool(hNewItem), 64, 0, UNIT_ITEM, UnitGetId(hNewItem));
			StatsUnitLinkList(hNewItem, ptList, 1);
		}
		StatsListSetValueB(ptList, STATS_ITEM_SINGLESKILL, 1, ptPlrStats->StartSkill);
	}
	if (ITEMSGetTypeStackable(hNewItem))
	{
		nMaxStack = ITEMSGetTypeMaxStack(hNewItem);
		StatsUnitSetValue(hNewItem, STATS_QUANTITY, nMaxStack, 0);
	}
	return hNewItem;
}

void __fastcall PlayerAddStartItem(GAME *ptGame, UNIT *hPlayer, CHARSTATSTXT *ptPlrStats, int nIndex, INITITEM *ptInitItem)
{
	UNIT *hItem;
	int nClass;
	int i;

	if (!ItemTblsFindItemByCode(ptInitItem->dwCode, &nClass))
		return;
	for (i = 0; i < ptInitItem->bCount; i++)
	{
		hItem = PlayerCreateStartItem(ptGame, hPlayer, ptPlrStats, nIndex, nClass);
		ITEMSDataSetFlags(hItem, 131072, 1);
		ITEMSSetCategory(hItem, ptInitItem->bLoc);
		if (ITEMSGetTypeBelt(hItem))
		{
			if (!PlayerItemToBelt(ptGame, hPlayer, hItem))
				PlayerItemToInventory(hItem, hPlayer, ptGame, TRUE);
		}
		else if (ptInitItem->bLoc)
		{
			if (!PlayerEquipNewItem(hItem, hPlayer, ptGame))
				PlayerItemToInventory(hItem, hPlayer, ptGame, TRUE);
			PlayerItemFill(hItem);
		}
		else
		{
			PlayerItemToInventory(hItem, hPlayer, ptGame, TRUE);
			PlayerItemFill(hItem);
			if (ITEMSIsA(hItem, ITEMTYPE_BOWQUIVER))
				StatsUnitSetValue(hItem, STATS_QUANTITY, 100, 0);
		}
	}
}

void __fastcall PlayerAddStartItems(UNIT *hPlayer, GAME *ptGame, BYTE bType)
{
	CHARSTATSTXT *ptPlrStats;
	int i;

	ptPlrStats = CharStatsGetRec(UnitGetClass(hPlayer));
	if (ptPlrStats == NULL)
		return;
	for (i = 0; i < PLAYER_NUM_INITITEMS; i++)
		PlayerAddStartItem(ptGame, hPlayer, ptPlrStats, i, (INITITEM *)&ptPlrStats->item1 + i);
}

void __fastcall PlayerSendItems(UNIT *hPlayer, CLIENT *ptClient)
{
	void *hInventory;
	void *ptNode;
	UNIT *hItem;

	hInventory = hPlayer->ptInventory;
#line 390
	D2ASSERT(hInventory);
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (INVENTORYNodeGetCategory(ptNode) == 3)
			SCmdSendItemEquip(ptClient, hPlayer, hItem, 0);
		else if (hPlayer == ClientGetPlayerUnit(ptClient, FALSE) && INVENTORYNodeGetCategory(ptNode) == 1)
			SCmdSendItemToGrid(ptClient, hPlayer, hItem, 0);
		else if (hPlayer == ClientGetPlayerUnit(ptClient, FALSE) && INVENTORYNodeGetCategory(ptNode) == 2)
			SCmdSendItemToBelt(ptClient, hPlayer, hItem, 0);
	}
}

BOOL __fastcall PlayerIsBusy(UNIT *hUnit)
{
	void *pInventory;
	DWORD dwType;
	DWORD dwUnitId;

	if (hUnit == NULL || UnitGetType(hUnit) != UNIT_PLAYER)
		return FALSE;
	if (SUnitGetInteract(hUnit, &dwType, &dwUnitId))
		return TRUE;
	pInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(pInventory))
		return TRUE;
	return (UnitGetPlrInfo(hUnit))->bBusy;
}

void __fastcall PlayerClearBusy(UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;

	ptPlayerInfo = UnitGetPlrInfo(hUnit);
#line 454
	D2ASSERT(ptPlayerInfo->bBusy != FALSE);
	ptPlayerInfo->bBusy = FALSE;
}

void __fastcall PlayerInteractEnd(GAME *ptGame, UNIT *hUnit)
{
	ITEMSTXT *ptItemsTxt;
	UNIT *hTarget;
	DWORD dwType;
	DWORD dwUnitId;

	if (SUnitGetInteract(hUnit, &dwType, &dwUnitId))
	{
		hTarget = SUnitFind(ptGame, dwType, dwUnitId);
		if (hTarget)
		{
			switch (dwType)
			{
			case UNIT_MONSTER:
				SUnitNpcLeave(ptGame, hUnit, hTarget);
				break;
			case UNIT_OBJECT:
				ObjectModeReleasePlayer(ptGame, hUnit, hTarget);
				break;
			case UNIT_PLAYER:
				PlrTradeInteractEnd(ptGame, hUnit);
				break;
			case UNIT_ITEM:
				ptItemsTxt = ItemTblsGetItemStats(UnitGetClass(hTarget));
				if (ptItemsTxt->code == ITEMCODE_BOX)
					PlrTradeEndInteract(ptGame, hUnit);
				break;
			}
		}
	}
	A5Q5PlayerDied(ptGame, hUnit);
}

void __fastcall PlayerInteractStart(GAME *ptGame, UNIT *hUnit)
{
	ITEMSTXT *ptItemsTxt;
	UNIT *hTarget;
	DWORD dwType;
	DWORD dwUnitId;

	if (SUnitGetInteract(hUnit, &dwType, &dwUnitId))
	{
		hTarget = SUnitFind(ptGame, dwType, dwUnitId);
		if (hTarget)
		{
			switch (dwType)
			{
			case UNIT_MONSTER:
				SUnitNpcLeave(ptGame, hUnit, hTarget);
#line 513
				SCmdSendInteractionStop(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 98, 1, UnitGetId(hTarget), 0);
				return;
			case UNIT_OBJECT:
				ObjectModeReleasePlayer(ptGame, hUnit, hTarget);
#line 517
				SCmdSendInteractionStop(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 98, 2, UnitGetId(hTarget), 0);
				return;
			case UNIT_PLAYER:
				PlrTradeCommand(ptGame, hUnit, 6, 0);
				return;
			case UNIT_ITEM:
				ptItemsTxt = ItemTblsGetItemStats(UnitGetClass(hTarget));
				if (ptItemsTxt->code != ITEMCODE_BOX)
					return;
				PlrTradeEndInteract(ptGame, hUnit);
#line 528
				SCmdSendInteractionStop(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 98, 4, UnitGetId(hTarget), 0);
				return;
			}
		}
	}
#line 534
	SCmdSendInteractionStop(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 98, 6, 0, 0);
}

void __fastcall PlayerPlaceDeadBody(GAME *ptGame, GAMEROOM *hRoom  , DWORD dwUnitId, COLPOINT *ptCoord)
{
	UNIT *hDeadBody;
	int nItem;

#line 542
	D2ASSERT(hRoom);
	(void)CollisnFindSpawnPointStep(hRoom, ptCoord, 2, 39961, 4);
	hDeadBody = SUnitFind(ptGame, UNIT_PLAYER, dwUnitId);
	if (hDeadBody == NULL)
		return;
	StepPlaceUnit(hDeadBody->ptPath, hDeadBody, hRoom, ptCoord->nX, ptCoord->nY);
	hDeadBody->dwFlags0 |= 2;
	UnitSetMode(hDeadBody, 17);
	hDeadBody->dwFlags0 &= ~8;
	StatsUnitSetActiveStateBit(hDeadBody, STATE_PLAYERBODY, 1);
	hDeadBody->dwFlags0 |= 16;
	EventRemoveByType(ptGame, hDeadBody, EVENT_REGENERATE, 0);
	EventRemoveByType(ptGame, hDeadBody, 4, 0);
	EventRemoveByType(ptGame, hDeadBody, EVENT_CHAT, 0);
	nItem = INVENTORYGetOwnerId(hDeadBody->ptInventory);
	if (nItem != -1)
		SCmdSendAllCorpse(ptGame, nItem, dwUnitId, 1);
}

void __fastcall PlayerSetPortalId(UNIT *hPlayer  , DWORD dwPortalId)
{
	PLRINFO *ptPlayerInfo;

#line 575
	D2ASSERT(hPlayer);
	ptPlayerInfo = UnitGetPlrInfo(hPlayer);
#line 578
	D2ASSERT(ptPlayerInfo);
	ptPlayerInfo->dwPortalId = dwPortalId;
}

DWORD __fastcall PlayerGetPortalId(UNIT *hPlayer  )
{
	PLRINFO *ptPlayerInfo;

#line 588
	D2ASSERT(hPlayer);
	ptPlayerInfo = UnitGetPlrInfo(hPlayer);
#line 591
	D2ASSERT(ptPlayerInfo);
	return ptPlayerInfo->dwPortalId;
}

void __fastcall PlayerRemovePortal(GAME *ptGame, UNIT *hPlayer  )
{
	PLRINFO *ptPlayerInfo;
	UNIT *hPortal;
	UNIT *hOther;
	GAMEROOM *hRoom;

#line 601
	D2ASSERT(hPlayer);
	ptPlayerInfo = UnitGetPlrInfo(hPlayer);
#line 604
	D2ASSERT(ptPlayerInfo);
	hPortal = SUnitFind(ptGame, UNIT_OBJECT, ptPlayerInfo->dwPortalId);
	if (hPortal == NULL || UnitGetClass(hPortal) != OBJECT_PORTAL)
		return;
	A5Q5PortalClosed(ptGame, hPortal);
	hOther = SUnitGetPortalTarget(ptGame, hPortal);
	hRoom = UnitGetPathRoom(hPortal);
	if (hRoom)
		DungeonRoomAddNode(hRoom, UNIT_OBJECT, UnitGetId(hPortal));
	SUnitFree(ptGame, hPortal);
	DungeonRoomSetHold(hRoom, 1);
	if (hOther == NULL)
		return;
	A5Q5PortalClosed(ptGame, hOther);
	hRoom = UnitGetPathRoom(hOther);
	if (hRoom)
		DungeonRoomAddNode(hRoom, UNIT_OBJECT, UnitGetId(hOther));
	SUnitFree(ptGame, hOther);
	DungeonRoomSetHold(hRoom, 1);
}

BOOL __fastcall PlayerDropGold(GAME *ptGame, UNIT *hPlayer, DWORD dwUnitId, int nAmount)
{
	COLPOINT tCoord;
	UNIT *hGold;
	DWORD dwPile;

	if (SUnitFind(ptGame, UNIT_PLAYER, dwUnitId) != hPlayer)
		return FALSE;
	if (nAmount > StatsUnitGetValue(hPlayer, STATS_GOLD, 0))
		return FALSE;
	if (nAmount < 0)
		return FALSE;
	if (nAmount > UnitCalcGoldLimit(hPlayer))
		return FALSE;
	if ((DWORD)nAmount <= 0)
		return TRUE;
	UnitGetPosition(hPlayer, &tCoord);
	dwPile = nAmount;
	if (dwPile > PLAYER_MAX_GOLD_DROP)
		dwPile = PLAYER_MAX_GOLD_DROP;
	hGold = ITEMSDropOtherItem(ptGame, UnitGetPathRoom(hPlayer), &tCoord, 4, TRUE, hPlayer);
	if (hGold == NULL)
		return TRUE;
	UnitStatSet(hGold, STATS_GOLD, dwPile);
	if (UnitGetType(hPlayer) == UNIT_PLAYER)
		UnitSetLinkedUnit(hGold, hPlayer);
	UnitStatSet(hPlayer, STATS_GOLD, StatsUnitGetValue(hPlayer, STATS_GOLD, 0) - nAmount);
	return TRUE;
}

int __fastcall PlayerInteract(GAME *ptGame, UNIT *hPlayer, DWORD dwArg)
{
	UNIT *hTarget;
	DWORD dwType;
	DWORD dwUnitId;

	if (SUnitGetInteract(hPlayer, &dwType, &dwUnitId))
	{
		hTarget = SUnitFind(ptGame, dwType, dwUnitId);
		if (hTarget == NULL)
		{
			SUnitResetInteract(hPlayer);
			return 0;
		}
		switch (dwType)
		{
		case UNIT_PLAYER:
			return PlrTradeCanAddItem(ptGame, hPlayer, (UNIT *)dwArg);
		case UNIT_MONSTER:
			return MonsterAIThreatTold(hTarget, hPlayer);
		}
	}
	else if ((UnitGetPlrInfo(hPlayer))->bBusy)
	{
		return 0;
	}
	return PlrTradeCanAddItem(ptGame, hPlayer, (UNIT *)dwArg);
}

BOOL __fastcall PlayerSetClientPair(GAME *ptGame, UNIT *hPlayer, int nIndex, DWORD dwSkillId, DWORD dwHand, DWORD dwUnitId)
{
	CLIENT *ptClient;

#line 745
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	if (ptClient == NULL)
		return FALSE;
	ClientSetPair(ptClient, nIndex, dwSkillId, dwHand, dwUnitId);
	return TRUE;
}

static int sgnPlayersOverride;

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005356f0, 00535730) */
struct PLAYERLEVELARG
{
	int			nCount;
	DWORD		dwLevelId;
};

void __fastcall PlayerCountInLevelEach(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	PLAYERLEVELARG *ptArg = (PLAYERLEVELARG *)pArg;

	if (DungeonRoomGetLevelId(UnitGetPathRoom(hPlayer)) == ptArg->dwLevelId && hPlayer && UnitGetMode(hPlayer) != PLRMODE_DEATH && UnitGetMode(hPlayer) != PLRMODE_DEAD)
		ptArg->nCount++;
}

int __fastcall PlayerCountInLevel(GAME *ptGame, DWORD dwLevelId)
{
	PLAYERLEVELARG tArg;

	memset(&tArg, 0, sizeof(tArg));
	tArg.dwLevelId = dwLevelId;
	SUnitForEachPlayer(ptGame, PlayerCountInLevelEach, &tArg);
	return tArg.nCount;
}

void __fastcall PlayerSetPlayersOverride(int nPlayers)
{
	if (nPlayers >= 0 && nPlayers <= 8)
		sgnPlayersOverride = nPlayers;
}

int __fastcall PlayerCountAlive(GAME *ptGame)
{
	int nCount;

	nCount = 0;
	SUnitForEachPlayer(ptGame, PlayerCountAliveEach, &nCount);
	if (ptGame->bGameType > 0 && ptGame->bGameType <= 3 && sgnPlayersOverride > nCount)
		return sgnPlayersOverride;
	return nCount;
}

void __fastcall PlayerCountAliveEach(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	if (!SUnitIsDead(hPlayer))
		(*(int *)pArg)++;
}

static void PlayerLoseGold(GAME *ptGame, UNIT *hPlayer, UNIT *hKiller)
{
	int nLevel;
	int nGold;
	int nGoldBank;
	int nTotal;
	int nPercent;
	int nLoss;
	int nKept;
	int nRemain;
	BOOL fKilledByPlayer;
	UNIT *hOwner;

	nLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
	nGold = StatsUnitGetValue(hPlayer, STATS_GOLD, 0);
	nGoldBank = StatsUnitGetValue(hPlayer, STATS_GOLDBANK, 0);
	nTotal = nGoldBank + nGold;
	if (nLevel < 20)
		nPercent = nLevel;
	else
		nPercent = 20;
	nKept = nLevel * 500;
	nLoss = nPercent * nTotal / 100;
	nRemain = nTotal - nLoss;
	fKilledByPlayer = FALSE;
	if (hKiller && hKiller != hPlayer)
	{
		if (UnitGetType(hKiller) == UNIT_PLAYER)
			fKilledByPlayer = TRUE;
		else if (UnitGetType(hKiller) == UNIT_MONSTER)
		{
			hOwner = AiGetOwner(hKiller);
			if (UnitGetType(hOwner) == UNIT_PLAYER)
				fKilledByPlayer = TRUE;
		}
	}
	if (ptGame->bGameType == 3)
	{
		if (nRemain < nKept)
		{
			nLoss = nTotal - nKept;
			if (nLoss < 0)
				nLoss = 0;
		}
		if (nLoss > nGold)
			nLoss = nGold;
	}
	if (fKilledByPlayer)
	{
		if (nLoss > nGold)
		{
			UnitStatSet(hPlayer, STATS_GOLDBANK, nGoldBank - nLoss + nGold);
			UnitStatSet(hPlayer, STATS_GOLD, nLoss);
		}
		PlayerDropGold(ptGame, hPlayer, UnitGetId(hPlayer), nLoss);
	}
	else
	{
		if (nLoss <= nGold)
			{
				nRemain = nGold - nLoss;
				PlayerDropGold(ptGame, hPlayer, UnitGetId(hPlayer), nRemain);
			}
		else if (ptGame->bGameType != 3)
			UnitStatSet(hPlayer, STATS_GOLDBANK, nGoldBank - nLoss + nGold);
		UnitStatSet(hPlayer, STATS_GOLD, 0);
	}
	UnitStatSet(hPlayer, STATS_GOLDLOST, nLoss);

}

static void PlayerLoseExperience(GAME *ptGame, UNIT *hPlayer)
{
	DIFFICULTYLEVELSTXT *ptDifficulty;
	int nLevel;
	DWORD dwClass;
	DWORD dwLevelExp;
	DWORD dwSpan;
	DWORD dwExp;
	int nExpLoss;

	ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	dwClass = UnitGetClass(hPlayer);
	nLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
	if (nLevel <= 1)
		return;
	dwLevelExp = DataTblsGetExperience(dwClass, nLevel - 1);
	dwSpan = DataTblsGetExperience(dwClass, nLevel) - dwLevelExp;
	dwExp = StatsUnitGetValue(hPlayer, STATS_EXPERIENCE, 0);
	nExpLoss = (ptDifficulty->DeathExpPenalty * dwSpan) / 100;
	if (!nExpLoss)
		return;
	dwExp -= nExpLoss;
	if (dwExp <= dwLevelExp)
	{
		nExpLoss += dwExp - dwLevelExp;
		if (nExpLoss < 0)
			nExpLoss = 0;
		dwExp = dwLevelExp + 1;
	}
#line 954
	ClientsSetExpLoss(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), nExpLoss);
	StatsUnitSetValue(hPlayer, STATS_EXPERIENCE, dwExp, 0);
}

void __fastcall PlayerDeathPenalty(GAME *ptGame, UNIT *hPlayer, UNIT *hKiller)
{
	UNIT *hOwner;

	PlayerLoseGold(ptGame, hPlayer, hKiller);
	if (hKiller)
	{
		if (UnitGetType(hKiller) == UNIT_PLAYER)
			return;
		hOwner = AiGetOwner(hKiller);
		if (UnitGetType(hOwner) == UNIT_PLAYER)
			return;
	}
	PlayerLoseExperience(ptGame, hPlayer);
}

struct PETTESTARG
{
	BOOL bFound;
	UNIT *hPlayer;
};
typedef struct PETTESTARG PETTESTARG;

void __fastcall PlayerPetsTestAnyPlayerEach(GAME *ptGame, UNIT *hUnit, void *pArg);

BOOL __fastcall PlayerPetsTestAnyPlayer(GAME *ptGame, UNIT *hPlayer)
{
	PETTESTARG tArg;

	if (ptGame == NULL || UnitGetType(hPlayer) != UNIT_PLAYER)
		return FALSE;
	memset(&tArg, 0, sizeof(tArg));
	tArg.hPlayer = hPlayer;
	tArg.bFound = FALSE;
	SUnitForEachPlayer(ptGame, PlayerPetsTestAnyPlayerEach, &tArg);
	return tArg.bFound;
}

void __fastcall PlayerPetsTestAnyPlayerEach(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	PETTESTARG *ptArg = (PETTESTARG *)pArg;

	if (PlayerListTestFlag(ptArg->hPlayer, hUnit, 8))
		ptArg->bFound = TRUE;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00535b50, 00535b80): the counterpart of PlayerPetsTestAnyPlayer */
void __fastcall PlayerTestHostileEach(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	PETTESTARG *ptArg = (PETTESTARG *)pArg;

	if (PlayerListTestFlag(hUnit, ptArg->hPlayer, 8))
		ptArg->bFound = TRUE;
}

BOOL __fastcall PlayerTestHostile(GAME *ptGame, UNIT *hPlayer)
{
	PETTESTARG tArg;

	if (ptGame == NULL || UnitGetType(hPlayer) != UNIT_PLAYER)
		return FALSE;
	memset(&tArg, 0, sizeof(tArg));
	tArg.hPlayer = hPlayer;
	tArg.bFound = FALSE;
	SUnitForEachPlayer(ptGame, PlayerTestHostileEach, &tArg);
	return tArg.bFound;
}

UNIT *__fastcall PlayerGetSkillWeapon(UNIT *hUnit)
{
	void *ptInventory;
	void *hSkill;
	SKILLSTXT *ptSkill;
	UNIT *hWeapon;
	UNIT *hFirst;
	UNIT *hSecond;
	int nLoc;
	BOOL fPrimary;
	DWORD dwSecond;

	if (hUnit == NULL)
		return NULL;
	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return NULL;
	INVENTORYGetWeapon(ptInventory, &hWeapon, &nLoc, &fPrimary);
	if (UnitIsBarbarian(hUnit))
	{
		hSkill = UnitGetSkillThirdCached(hUnit);
		if (hSkill == NULL)
			return hWeapon;
		ptSkill = SkillsGetNodeTypeRecord(hSkill);
		if (ptSkill == NULL)
			return hWeapon;
		hFirst = NULL;
		switch (ptSkill->weapsel)
		{
		case 2:
			dwSecond = SkillsGetNodeFlags(hSkill) & 8192;
			hFirst = INVENTORYGetBodyLocItem(ptInventory, COMPOSIT_RIGHTHAND);
			hSecond = INVENTORYGetBodyLocItem(ptInventory, COMPOSIT_LEFTHAND);
			if (hFirst == NULL || !ITEMSIsA(hFirst, ITEMTYPE_WEAPON) || (hSecond != NULL && ITEMSIsA(hSecond, ITEMTYPE_WEAPON) && dwSecond))
				hFirst = hSecond;
			break;
		case 3:
			if ((hUnit->nSeqPos >> 8) % 2)
				hFirst = INVENTORYGetBodyLocItem(ptInventory, COMPOSIT_LEFTHAND);
			else
				hFirst = INVENTORYGetBodyLocItem(ptInventory, COMPOSIT_RIGHTHAND);
			break;
		case 4:
			hWeapon = NULL;
			break;
		default:
			hFirst = INVENTORYGetBodyLocItem(ptInventory, COMPOSIT_RIGHTHAND);
			if (hFirst != NULL && ITEMSIsA(hFirst, ITEMTYPE_WEAPON))
				break;
		case 1:
			hFirst = INVENTORYGetBodyLocItem(ptInventory, COMPOSIT_LEFTHAND);
			break;
		}
		if (ITEMSIsA(hFirst, ITEMTYPE_WEAPON) && ITEMSTestEffectsActive(hFirst))
			return hFirst;
	}
	return hWeapon;
}

static __inline void PlayerSetWeaponStats(UNIT *hUnit, UNIT *hWeapon, BOOL bActive)
{
	if (hWeapon != NULL && StatsTestModifying(hWeapon, 0))
		StatsUnitApplyDye(hUnit, hWeapon, bActive);
}

void __fastcall PlayerApplyWeaponStats(UNIT *hUnit, BOOL bThrown)
{
	UNIT *hWeapon;
	UNIT *hFirst;
	UNIT *hSecond;

	if (bThrown)
	{
		hFirst = INVENTORYFindEquippedMatch(hUnit->ptInventory);
		PlayerSetWeaponStats(hUnit, hFirst, 0);
		hSecond = INVENTORYGetSecondWeapon(hUnit->ptInventory);
		if (hSecond != NULL && hSecond != hFirst)
			PlayerSetWeaponStats(hUnit, hSecond, 0);
	}
	if (!UnitIsBarbarian(hUnit))
		return;
	hWeapon = PlayerGetSkillWeapon(hUnit);
	hFirst = INVENTORYFindEquippedMatch(hUnit->ptInventory);
	if (hWeapon == NULL)
		PlayerSetWeaponStats(hUnit, hFirst, 1);
	else if (hWeapon == hFirst)
	{
		hSecond = INVENTORYGetSecondWeapon(hUnit->ptInventory);
		if (StatsTestModifying(hFirst, 0))
			StatsUnitApplyDye(hUnit, hFirst, 1);
		PlayerSetWeaponStats(hUnit, hSecond, 0);
	}
	else
	{
		if (StatsTestModifying(hWeapon, 0))
			StatsUnitApplyDye(hUnit, hWeapon, 1);
		PlayerSetWeaponStats(hUnit, hFirst, 0);
	}
}

void __fastcall PlayerRestoreWeaponStats(UNIT *hUnit, BOOL bThrown)
{
	UNIT *hFirst;
	UNIT *hSecond;

	if (!bThrown)
		return;
	hFirst = INVENTORYFindEquippedMatch(hUnit->ptInventory);
	PlayerSetWeaponStats(hUnit, hFirst, 1);
	hSecond = INVENTORYGetSecondWeapon(hUnit->ptInventory);
	if (hSecond != NULL && hSecond != hFirst)
		PlayerSetWeaponStats(hUnit, hSecond, 0);
}

#include "UnitStat.h"
