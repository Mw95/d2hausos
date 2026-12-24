/* The statement logic of the functions that start, test, update and end the modes, those of the corpse and those that regenerate life, stamina and mana, PlrModeGetKeptPending and PlrModeUpdateMove follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include <windows.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\PLAYER\\PlrModes.cpp"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "Player.h"
#include "PlayerPets.h"
#define D2_PLRMODES_CPP
#include "PlrModes.h"
#include "PlrMsg.h"
#include "PlrSave.h"
#include "PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/Party.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitMsg.h"
#include "../AI/AiGeneral.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillSor.h"
#include "UnitStat.h"
#include "../GAME/Arena.h"
#include "MinMax.h"
#include "../MONSTER/MonsterMode.h"

static void __fastcall PlrModeWearItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);

static void __fastcall PlrModeStartMove(GAME *ptGame, UNIT *hPlayer, int nMode);

static BOOL __fastcall PlrModeCanStart(GAME *ptGame, UNIT *hPlayer, int nMode);

typedef void (__fastcall *PFNGAMEUNIT)(GAME *ptGame, UNIT *hUnit);

struct PLRMODESTARTCHART
{
	PFNPLRMODESTARTXY	pfnStartXY;
	PFNPLRMODESTARTID	pfnStartID;
};
static const PLRMODESTARTCHART sgtStartChart[20] =
{
	{ NULL,                     PlrModeStartDeath },
	{ PlrModeStartNeutral,      NULL },
	{ PlrModeStartMoveTo,       PlrModeStartMoveToUnit },
	{ PlrModeStartMoveTo,       PlrModeStartMoveToUnit },
	{ PlrModeStartGetHit,        NULL },
	{ PlrModeStartNeutral,      NULL },
	{ PlrModeStartMoveTo,       PlrModeStartMoveToUnit },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartBlock,        NULL },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartDead,         NULL },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartMoveTo,       PlrModeStartMoveToUnit },
};

void __fastcall PlrModeEventChatEnd(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2);

static const PFNPLRMODEEVENT scpfnEventFunctions[15] =
{
	PlrModeEventUpdateMode,
	PlrModeEventEndMode,
	NULL,
	PlrModeEventRegenerate,
	NULL,
	SkillsActiveStates,
	PlrModeEventChatEnd,
	NULL,
	SkillsEventPeriodic,
	SkillsEventAura,
	NULL,
	PlrModeEventPeriodic,
	MonsterModeEventStateEnd,
	PlrTradeUpdate,
	NULL,
};
extern const int gnPlrModeEventFunctions = sizeof(scpfnEventFunctions) / sizeof(scpfnEventFunctions[0]);

static PFNPLRMODEDO sgpfnDoMode[40] =
{
	PlrModeUpdateDead,      PlrModeUpdateNeutral,      PlrModeUpdateMove,      PlrModeUpdateMove,
	PlrModeUpdateGetHit,      PlrModeUpdateNeutral,      PlrModeUpdateMove,      PlrModeUpdateSkill,
	PlrModeUpdateSkill,     PlrModeUpdateGetHit,      PlrModeUpdateSkill,     PlrModeUpdateSkill,
	PlrModeUpdateSkill,    PlrModeUpdateSkill,     PlrModeUpdateSkill,     PlrModeUpdateSkill,
	PlrModeUpdateSkill,    PlrModeUpdateDead,      PlrModeUpdateSkill,     PlrModeUpdateMove,
	NULL,                               NULL,
	(PFNPLRMODEDO)PlrModeStartMoveToUnit,  (PFNPLRMODEDO)PlrModeStartMoveToUnit,
	NULL,                               NULL,
	(PFNPLRMODEDO)PlrModeStartMoveToUnit,  (PFNPLRMODEDO)PlrModeStartSkillID,
	(PFNPLRMODEDO)PlrModeStartSkillID,     NULL,
	(PFNPLRMODEDO)PlrModeStartSkillID,     (PFNPLRMODEDO)PlrModeStartSkillID,
	(PFNPLRMODEDO)PlrModeStartSkillID,     (PFNPLRMODEDO)PlrModeStartSkillID,
	(PFNPLRMODEDO)PlrModeStartSkillID,     (PFNPLRMODEDO)PlrModeStartSkillID,
	(PFNPLRMODEDO)PlrModeStartSkillID,     NULL,
	(PFNPLRMODEDO)PlrModeStartSkillID,     (PFNPLRMODEDO)PlrModeStartMoveToUnit,
};

BOOL PlrModeTestEndEvent(GAME *ptGame, UNIT *hUnit)
{
	return ptGame->nFrame <= EventGetFirstFrame(ptGame, hUnit, 1) + 5;
}

#define PLRMODE_STAND(ptGame, hUnit) \
		if (UnitGetMode(hUnit) == 1) \
		{ \
			PlrModeStartXY(ptGame, hUnit, NULL, 1, 0, 0, TRUE); \
			return TRUE; \
		}

BOOL __fastcall PlrCanBeInterrupted(GAME *ptGame, UNIT *hUnit, int nMode, BOOL bCheckSkill, void *ptNewSkill)
{
	void *hSkill;
	SKILLSTXT *ptSkillsTxt;
	void *ptList;
	int nChance;

	if (StatsGetState(hUnit, STATE_UNINTERRUPTABLE))
		return FALSE;
	if (UnitGetMode(hUnit) == 0 || UnitGetMode(hUnit) == 17)
		return FALSE;
	if (!nMode)
		return TRUE;
	if (bCheckSkill)
	{
		hSkill = UnitGetSkillThirdCached(hUnit);
		if (hSkill == NULL)
			return TRUE;
#line 185
		ptSkillsTxt = SkillsGetRec(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__));
		if (ptSkillsTxt == NULL)
			return TRUE;
		if (ptNewSkill == hSkill && (ptSkillsTxt->srvdofunc == 67 || ptSkillsTxt->srvdofunc == 76))
			return TRUE;
		if (ptSkillsTxt->abFlags[3] & gdwBitMasks[7])
		{
			if (StatsGetState(hUnit, STATE_CONCENTRATION))
			{
				ptList = StatsFindListByState(hUnit, STATE_CONCENTRATION);
				nChance = StatsListGetValueA(ptList, STATS_SKILL_CONCENTRATION, 0);
				if (SeedRoll(&hUnit->tSeed, 100) < nChance)
				{
					PLRMODE_STAND(ptGame, hUnit);
					return FALSE;
				}
			}
			if (StatsGetState(hUnit, STATE_CONCENTRATE))
			{
				PLRMODE_STAND(ptGame, hUnit);
				return FALSE;
			}
		}
		else
		{
			PLRMODE_STAND(ptGame, hUnit);
			switch (nMode)
			{
			case 7:
			case 8:
			case 10:
			case 11:
			case 13:
			case 18:
				if (PlrModeTestEndEvent(ptGame, hUnit))
					return TRUE;
				break;
			}
			return FALSE;
		}
	}
	return TRUE;
}

void __fastcall PlrModeStartNeutral(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(hPlayer);
	if (hRoom)
	{
		if (DungeonRoomIsTown(hRoom))
			nMode = 5;
		else
			nMode = 1;
	}
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitSetMode(ptGame, hPlayer, nMode);
	UnitSetSkillThirdCached(hPlayer, 0);
}

int __fastcall PlrModeUpdateDead(GAME *ptGame, UNIT *hPlayer, DWORD dwArg1, DWORD dwArg2)
{
	return 1;
}

int __fastcall PlrModeUpdateNeutral(GAME *ptGame, UNIT *hPlayer, DWORD dwArg1, DWORD dwArg2)
{
	return 1;
}

void __fastcall PlrModeStartMoveToUnit(GAME *ptGame, UNIT *hPlayer, int nMode, UNIT *hTarget)
{
	void *ptPath;

#line 366
	D2ASSERT(ptGame);
	ptPath = hPlayer->ptPath;
	if (nMode == 19 && UnitGetMode(hPlayer) == PLRMODE_KNOCK_BACK)
		return;
	PathSetTarget(ptPath, hTarget);
	PlrModeStartMove(ptGame, hPlayer, nMode);
}

static void __fastcall PlrModeStartMove(GAME *ptGame, UNIT *hPlayer, int nMode)
{
	void *ptPath;

#line 312
	D2ASSERT(ptGame);
	ptPath = hPlayer->ptPath;
	PathRestoreType(ptPath);
	switch (nMode)
	{
	case 3:
		if (StatsUnitGetValue(hPlayer, STATS_STAMINA, 0))
			break;
	case 2:
	case 6:
		if (DungeonRoomIsTown(UnitGetPathRoom(hPlayer)))
			nMode = 6;
		else
			nMode = 2;
		break;
	case 19:
		PathSetType(ptPath, 8);
		PathSetSquareCountdown(ptPath, 5);
		break;
	}
	PathCompute(ptPath, hPlayer, 0);
	UnitSetSkillThirdCached(hPlayer, 0);
	if (!PathGetStepCount(ptPath))
	{
		PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
		return;
	}
	SUnitSetMode(ptGame, hPlayer, nMode);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitSetStandingEvent(ptGame, hPlayer);
}

void __fastcall PlrModeStartMoveTo(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
#line 380
	D2ASSERT(ptGame);
	PathSetTargetCoord(hPlayer->ptPath, nX, nY);
	PlrModeStartMove(ptGame, hPlayer, nMode);
}

static __inline BOOL PlrModeDrainStamina(UNIT *hPlayer)
{
	CHARSTATSTXT *ptCharStats;
	UNIT *hArmor;
	ITEMSTXT *ptItemsTxt;
	int nDrain;
	int nBonus;

	if (hPlayer == NULL)
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(hPlayer)))
		return TRUE;
	ptCharStats = CharStatsGetRec(UnitGetClass(hPlayer));
	if (ptCharStats == NULL)
		return FALSE;
	nDrain = ptCharStats->RunDrain * 2;
	if (hPlayer->ptInventory == NULL)
		return FALSE;
	hArmor = INVENTORYGetLocSlot(hPlayer->ptInventory, BODYLOC_TORSO);
	if (hArmor)
	{
		ptItemsTxt = ItemTblsGetItemStats(UnitGetClass(hArmor));
		if (ptItemsTxt)
			nDrain *= ptItemsTxt->speed / 10 + 1;
	}
	nBonus = StatsGetTotalValue(hPlayer, STATS_ITEM_STAMINADRAINPCT, 0);
	if (nBonus)
		nDrain += nBonus * nDrain / -100;
	if (nDrain < 1)
		nDrain = 1;
	StatsUnitAddValue(hPlayer, STATS_STAMINA, -nDrain, 0);
	if (StatsUnitGetValue(hPlayer, STATS_STAMINA, 0) <= 0)
	{
		StatsUnitSetValue(hPlayer, STATS_STAMINA, 0, 0);
		return FALSE;
	}
	return TRUE;
}

__inline void __fastcall PlrModeSetKeptPending(UNIT *hPlayer, DWORD fPending)
{
	if (hPlayer == NULL)
		return;
	if (UnitGetType(hPlayer) != UNIT_PLAYER)
		return;
	if (hPlayer->uTypeData.ptPlrInfo == NULL)
		return;
	hPlayer->uTypeData.ptPlrInfo->dwKeptCmdPending = fPending;
}

__inline void __fastcall PlrModeSetKeptCmd(UNIT *hPlayer, int nCmd)
{
	if (UnitGetType(hPlayer) == UNIT_PLAYER && hPlayer->uTypeData.ptPlrInfo)
		hPlayer->uTypeData.ptPlrInfo->nKeptCmd = nCmd;
}

__inline BOOL __fastcall PlrModeGetKeptPending(UNIT *hPlayer)
{
	switch (UnitGetType(hPlayer))
	{
	case UNIT_PLAYER:
		if (hPlayer->uTypeData.ptPlrInfo != NULL)
			return hPlayer->uTypeData.ptPlrInfo->dwKeptCmdPending;
		break;
	}
	return 0;
}

__inline int __fastcall PlrModeGetKeptCmd(UNIT *hPlayer)
{
	if (hPlayer == NULL || UnitGetType(hPlayer) != UNIT_PLAYER)
		return 0;
	if (hPlayer->uTypeData.ptPlrInfo == NULL)
		return 0;
	return hPlayer->uTypeData.ptPlrInfo->nKeptCmd;
}

__inline DWORD __fastcall PlrModeGetKeptType(UNIT *hPlayer)
{
	if (hPlayer == NULL || UnitGetType(hPlayer) != UNIT_PLAYER)
		return 0;
	if (hPlayer->uTypeData.ptPlrInfo == NULL)
		return 0;
	return hPlayer->uTypeData.ptPlrInfo->dwKeptTargetType;
}

__inline DWORD __fastcall PlrModeGetKeptId(UNIT *hPlayer)
{
	if (hPlayer == NULL || UnitGetType(hPlayer) != UNIT_PLAYER)
		return 0;
	if (hPlayer->uTypeData.ptPlrInfo == NULL)
		return 0;
	return hPlayer->uTypeData.ptPlrInfo->dwKeptTargetId;
}

int __fastcall PlrModeUpdateMove(GAME *ptGame, UNIT *hPlayer, DWORD dwArg1, DWORD dwArg2)
{
	int nStep;
	int nSkill;
	void *ptSkill;
	int nMode;
	DWORD dwTick;
	PLRINFO *ptInfo;
	BYTE bTrail;
	BYTE bPrev;
	int nPrevX;
	int nPrevY;
	int nX;
	int nY;

	SUnitUpdateTarget(ptGame, hPlayer);
	if (StatsGetState(hPlayer, STATE_BLAZE))
		SkillsBlazeStep(ptGame, hPlayer);
	if (UnitGetMode(hPlayer) == PLRMODE_RUN && !PlrModeDrainStamina(hPlayer))
		PlrModeStartMove(ptGame, hPlayer, 2);
	nStep = SUnitStepAnim(ptGame, hPlayer);
	dwTick = GetTickCount();
	ptInfo = UnitGetPlrInfo(hPlayer);
	if (dwTick > ptInfo->dwTrailTick + 25)
	{
		bTrail = ptInfo->bTrail;
		bPrev = bTrail == 0 ? PLR_TRAIL_POINTS - 1 : bTrail - 1;
		nX = UnitReadX(hPlayer);
		nY = UnitReadY(hPlayer);
		nPrevX = ptInfo->atTrail[bPrev].nX;
		nPrevY = ptInfo->atTrail[bPrev].nY;
		if (PathDistanceSquared(nX, nY, nPrevX, nPrevY) > 45)
		{
			ptInfo->atTrail[bTrail].nX = nX;
			ptInfo->atTrail[bTrail].nY = nY;
			ptInfo->dwTrailTick = dwTick;
			ptInfo->bTrail++;
			if (ptInfo->bTrail >= PLR_TRAIL_POINTS)
				ptInfo->bTrail = 0;
		}
	}
	if (nStep == 2)
	{
		if (PlrModeGetKeptPending(hPlayer))
		{
			nSkill = PlrModeGetKeptCmd(hPlayer);
			if (nSkill >= 0)
			{
				ptSkill = SkillsFindByKeyAnyItem(hPlayer, nSkill);
				if (ptSkill)
				{
					nMode = SkillsGetNodeModeIfAny(hPlayer, ptSkill);
					PlrModeStartID(ptGame, hPlayer, ptSkill, nMode, PlrModeGetKeptType(hPlayer), PlrModeGetKeptId(hPlayer), FALSE);
					nStep = 1;
				}
				else
					PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
				PlrModeSetKeptPending(hPlayer, 0);
			}
			else
			{
				PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
				PlrMsgInteract(hPlayer, PlrModeGetKeptType(hPlayer), PlrModeGetKeptId(hPlayer), nSkill == -2, ptGame);
				PlrModeSetKeptPending(hPlayer, 0);
			}
		}
		else
			PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
	}
	return nStep;
}

static __inline void PlrModeDropGold(GAME *ptGame, UNIT *hUnit, UNIT *hPlayer, int nGold)
{
	COLPOINT tCoord;
	UNIT *hGold;

	UnitGetPosition(hUnit, &tCoord);
	hGold = ITEMSDropOtherItem(ptGame, UnitGetPathRoom(hUnit), &tCoord, ITEMTYPE_GOLD, TRUE, hPlayer);
	if (hGold)
	{
#line 586
		D2ASSERT(ITEMSGetType(hGold) == ITEMTYPE_GOLD);
		UnitStatSet(hGold, STATS_GOLD, nGold);
		ITEMSDataSetOwnerId(hGold, UnitGetId(hPlayer));
	}
}

static void __fastcall PlrModeRemoveBodyItem(GAME *ptGame, int nLoc, UNIT *hItem, UNIT *hPlayer)
{
	void *hInventory;
	BOOL fSetComplete;
	UNIT *hRemove;

	hInventory = hPlayer->ptInventory;
	fSetComplete = ITEMSTestSetComplete(hPlayer, hItem);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 603
	D2ASSERT(hRemove);
#line 604
	D2ASSERT(hItem == hRemove);
	INVENTORYClearLocSlot(hInventory, nLoc);
	if (ITEMSGetType(hItem) == ITEMTYPE_BELT)
		ITEMSModeDropBeltOverflow(ptGame, hPlayer, NULL);
	UnitClearFlag0(hItem, 2);
	ITEMSModeRemoveEffects(ptGame, hItem, hPlayer, FALSE, TRUE);
	ITEMSDataSetFlags(hItem, 32, 1);
	ITEMSDataSetCmdFlags(hItem, 1, 1);
	ITEMSDataSetCmdFlags(hItem, 16, 1);
	(void)INVENTORYAddDeltaNode(hInventory, hItem);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hPlayer, hItem, FALSE);
	UnitSetChanged(hPlayer, 1);
}

static __inline void __fastcall PlrModeClearCursorItem(GAME *ptGame, UNIT *hItem, UNIT *hPlayer)
{
	struct INVENTORY *hInventory;
	CLIENT *ptClient;

	hInventory = hPlayer->ptInventory;
#line 633
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	SCmdSendCursorCleared(ptClient, hPlayer);
	INVENTORYSetCursorItem(hInventory, 0);
	ITEMSDataSetCmdFlags(hItem, 1, 1);
	(void)INVENTORYAddDeltaNode(hInventory, hItem);
	UnitSetChanged(hPlayer, 1);
}

static __inline void PlrModeForgetCorpses(GAME *ptGame, UNIT *hPlayer)
{
	void *hInventory;
	void *ptNode;
	void *ptNext;
	DWORD dwCorpseId;

	hInventory = hPlayer->ptInventory;
	if (hInventory == NULL)
		return;
	for (ptNode = INVENTORYGetTrackedListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = INVENTORYNodeGetTrackedNext(ptNode);
		dwCorpseId = (DWORD)INVENTORYNodeGetTrackedKey(ptNode);
		if (!SUnitFind(ptGame, UNIT_PLAYER, dwCorpseId))
			INVENTORYRemoveTrackedNode(hInventory, dwCorpseId, 1);
	}
}

static __inline void PlrModeDropEverything(GAME *ptGame, UNIT *hPlayer)
{
	void *hInventory;
	UNIT *hItem;
	UNIT *hCopy;
	GAMEROOM *hDropRoom;
	COLPOINT tCoord;
	COLPOINT tSpawn;
	int nLoc;
	int nGold;

	hInventory = hPlayer->ptInventory;
	for (nLoc = -1; nLoc < 13; nLoc++)
	{
		if (nLoc == -1)
			hItem = INVENTORYGetCursorItem(hInventory);
		else
			hItem = INVENTORYGetLocSlot(hInventory, nLoc);
		if (hItem == NULL)
			continue;
		if (nLoc == -1)
		{
			PlrModeClearCursorItem(ptGame, hItem, hPlayer);
		}
		else
		{
#line 676
			D2ASSERT(UnitGetMode(hItem) == ITEM_MODE_INVBODY);
			PlrModeRemoveBodyItem(ptGame, nLoc, hItem, hPlayer);
		}
		hCopy = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
		UnitGetPosition(hPlayer, &tCoord);
		hDropRoom = ITEMSFindDropSpot(UnitGetPathRoom(hPlayer), &tCoord, &tSpawn, 1);
		ITEMSPlaceInRoom(ptGame, hPlayer, hCopy, hDropRoom, tSpawn.nX, tSpawn.nY);
	}
	nGold = StatsUnitGetValue(hPlayer, STATS_GOLD, 0);
	UnitStatSet(hPlayer, STATS_GOLD, 0);
	PlayerDropGold(ptGame, hPlayer, UnitGetId(hPlayer), nGold);
}

UNIT * __fastcall PlrModeCreateCorpse(GAME *ptGame, UNIT *hPlayer, int nX, int nY, GAMEROOM *hRoom)
{
	void *hInventory;
	void *hBodyInventory;
	int nLoc;
	UNIT *hItem;
	UNIT *hCopy;
	UNIT *hDeadBody;
	GAMEROOM *hDropRoom;
	CLIENT *ptClient;
	int nGold;
	int nRecord;
	int nExp;
	int nType;
	char szMessage[128];

	PlrModeForgetCorpses(ptGame, hPlayer);
	hInventory = hPlayer->ptInventory;
	if (INVENTORYGetTrackedListCount(hInventory) > 15)
	{
		PlrModeDropEverything(ptGame, hPlayer);
		return NULL;
	}

#line 761
	D2ASSERTMSG(hRoom, DataArraysSprintf(szMessage, "Server tried to place a player in an invalid room %d %d", nX, nY));
	hRoom = RoomFindAt(hRoom, nX, nY);
#line 763
	D2ASSERTMSG(hRoom, DataArraysSprintf(szMessage, "Server tried to place a player in an invalid room %d %d", nX, nY));
	hDeadBody = SUnitCreate(UNIT_PLAYER, UnitGetClass(hPlayer), nX, nY, ptGame, hRoom, 1, 17, 0);
#line 767
	D2ASSERT(hDeadBody);
#line 769
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	UnitClearFlag0(hDeadBody, UNITFLAG0_TARGET);
	SUnitSetClient(hDeadBody, ptClient);
	UnitSetPlayerName(hDeadBody, ClientGetName(ptClient));
	SUnitInitSeed(hDeadBody, &ptGame->tSeed);
	UnitSetMode(hDeadBody, 17);
	StatsUnitSetActiveStateBit(hDeadBody, STATE_PLAYERBODY, 1);
	hDeadBody->dwFlags |= 4096;
	hDeadBody->dwFlags0 |= 2;
	nExp = UnitCalcPercent(ClientsGetExpLoss(ptClient), 75, 100);
	ClientsSetExpLoss(ptClient, 0);
	StatsUnitSetValue(hDeadBody, STATS_EXPERIENCE, nExp, 0);
	INVENTORYAppendTrackedNode(hInventory, UnitGetId(hDeadBody), 0, 1);
	hBodyInventory = hDeadBody->ptInventory;
#line 789
	D2ASSERT(UnitGetId(hDeadBody) != UnitGetId(hPlayer));
	INVENTORYSetOwnerId(hBodyInventory, UnitGetId(hPlayer));
	for (nLoc = -1; nLoc < 13; nLoc++)
	{
		COLPOINT tCoord;
		COLPOINT tSpawn;
		if (nLoc == -1)
			hItem = INVENTORYGetCursorItem(hInventory);
		else
			hItem = INVENTORYGetLocSlot(hInventory, nLoc);
		if (hItem == NULL)
			continue;
		if (nLoc == -1)
		{
			PlrModeClearCursorItem(ptGame, hItem, hPlayer);
		}
		else
		{
#line 820
			D2ASSERT(UnitGetMode(hItem) == ITEM_MODE_INVBODY);
			PlrModeRemoveBodyItem(ptGame, nLoc, hItem, hPlayer);
		}
		ITEMSDataSetPage(hItem, 0);
		hCopy = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
		if (nLoc == -1)
		{
			nRecord = UnitGetInvRecordIndex(hDeadBody, 0, ptGame->fExpansion);
#line 836
			if (INVENTORYPlaceItem(hBodyInventory, hCopy, nRecord, 0, 0, D2_THIS_FILE, __LINE__) && INVENTORYAddItem(hBodyInventory, hCopy, 1))
			{
				UnitClearFlag0(hCopy, 2);
				UnitSetMode(hCopy, 0);
				UnitClearFlag0(hCopy, UNITFLAG0_KEEP);
				ITEMSDataSetCmdFlags(hCopy, 2, 1);
				(void)INVENTORYAddDeltaNode(hBodyInventory, hCopy);
				UnitSetChanged(hDeadBody, 1);
				QuestsItemAcquired(ptGame, hDeadBody, hCopy);
				continue;
			}
		}
		else if (INVENTORYSetLocSlot(hBodyInventory, hCopy, nLoc))
		{
			nType = 3;
			if (nLoc == BODYLOC_RARM_SWITCH || nLoc == BODYLOC_LARM_SWITCH)
				nType = 4;
			if (INVENTORYAddItem(hBodyInventory, hCopy, nType))
			{
				ITEMSSetCategory(hCopy, nLoc);
				UnitClearFlag0(hCopy, 2);
				UnitSetMode(hCopy, 1);
				ITEMSDataSetPage(hCopy, 255);
				ITEMSDataSetCmdFlags(hCopy, 8, 1);
				UnitClearFlag0(hCopy, UNITFLAG0_KEEP);
				(void)INVENTORYAddDeltaNode(hBodyInventory, hCopy);
				UnitSetChanged(hDeadBody, 1);
				QuestsItemAcquired(ptGame, hDeadBody, hCopy);
				continue;
			}
		}
		UnitGetPosition(hPlayer, &tCoord);
		hDropRoom = ITEMSFindDropSpot(UnitGetPathRoom(hPlayer), &tCoord, &tSpawn, 1);
		ITEMSPlaceInRoom(ptGame, hPlayer, hCopy, hDropRoom, tSpawn.nX, tSpawn.nY);
	}
	nGold = StatsUnitGetValue(hPlayer, STATS_GOLD, 0);
	UnitStatSet(hPlayer, STATS_GOLD, 0);
	if (nGold > 0)
		PlrModeDropGold(ptGame, hDeadBody, hPlayer, nGold);
	SCmdSendAllCorpse(ptGame, UnitGetId(hPlayer), UnitGetId(hDeadBody), 1);
	return hDeadBody;
}

static BOOL __fastcall PlrModeCanPickupCorpse(GAME *ptGame, UNIT *hPlayer, UNIT *hDeadBody)
{
	void *pInventory;
	DWORD dwOwnerId;
	UNIT *hOwner;

#line 904
	D2ASSERT(hPlayer);
#line 905
	D2ASSERT(hDeadBody);
#line 906
	D2ASSERT(UnitGetType(hPlayer) == UNIT_PLAYER);
	pInventory = hDeadBody->ptInventory;
	dwOwnerId = INVENTORYGetOwnerId(pInventory);
	if (UnitGetId(hPlayer) == dwOwnerId)
		return TRUE;
	hOwner = SUnitFind(ptGame, UNIT_PLAYER, dwOwnerId);
	if (hOwner)
		return PlayerListTestFlag(hOwner, hPlayer, 1);
	return FALSE;
}

void __fastcall PlrModePickupCorpse(GAME *ptGame, UNIT *hPlayer, UNIT *hDeadBody)
{
	void *pInventory;
	DWORD dwOwnerId;
	int nExp;

	if (!StatsGetState(hDeadBody, STATE_PLAYERBODY))
		return;
	if (!PlrModeCanPickupCorpse(ptGame, hPlayer, hDeadBody))
		return;
	pInventory = hDeadBody->ptInventory;
	dwOwnerId = INVENTORYGetOwnerId(pInventory);
	if (UnitGetId(hPlayer) == dwOwnerId)
	{
		nExp = StatsUnitGetValue(hDeadBody, STATS_EXPERIENCE, 0);
		if (nExp)
		{
			StatsUnitSetValue(hDeadBody, STATS_EXPERIENCE, 0, 0);
			SUnitDmgAddExpNoScale(ptGame, hPlayer, nExp);
		}
	}
	if (ITEMSTransferDeadBodyItemsToPlayer(ptGame, hPlayer, hDeadBody))
	{
		INVENTORYRemoveTrackedNode(hPlayer->ptInventory, UnitGetId(hDeadBody), 1);
		DungeonRoomAddNode(UnitGetPathRoom(hDeadBody), UnitGetType(hDeadBody), UnitGetId(hDeadBody));
		SCmdSendAllCorpse(ptGame, UnitGetId(hPlayer), UnitGetId(hDeadBody), 0);
		UnitClearCollision(hDeadBody);
		SUnitFree(ptGame, hDeadBody);
		SUnitSetEvent(hPlayer, 93, hPlayer);
		return;
	}
	SUnitSetEvent(hPlayer, 23, hPlayer);
}

static __inline void __fastcall PlrModeMakeDead(GAME *ptGame, UNIT *hPlayer)
{
	StatsUnitSetValue(hPlayer, STATS_HITPOINTS, 0, 0);
	StatsUnitFreeLists(hPlayer);
	StatsUnitCommitPendingFlags(hPlayer, 0);
#line 564
	ClientSetLifeManaUnit(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), NULL);
	PathReplaceCollisionMask(hPlayer, 1);
	EventRemoveByType(ptGame, hPlayer, EVENT_PERIODIC, 0);
	EventRemoveByType(ptGame, hPlayer, EVENT_AURA, 0);
	SUnitClearModeEvents(ptGame, hPlayer);
}

static BOOL PlrModeKilledByPlayer(UNIT *hPlayer, UNIT *hKiller)
{
	UNIT *hOwner;

	if (hPlayer == NULL || hKiller == NULL || UnitGetType(hPlayer) != UNIT_PLAYER || hPlayer == hKiller)
		return FALSE;
	if (UnitGetType(hKiller) == UNIT_PLAYER)
		return TRUE;
	if (UnitGetType(hKiller) != UNIT_MONSTER)
		return FALSE;
	hOwner = AiGetOwner(hKiller);
	return UnitGetType(hOwner) == UNIT_PLAYER && hOwner != hPlayer;
}

void __fastcall PlrModeStartDeath(GAME *ptGame, UNIT *hPlayer, int nMode, UNIT *hTarget)
{
	CLIENT *ptClient;

	if (SkillsEndWolfForm(hPlayer))
	{
		PlrModeStartXY(ptGame, hPlayer, NULL, 1, 0, 0, TRUE);
		return;
	}
	PlayerDeathPenalty(ptGame, hPlayer, hTarget);
	SUnitSetMode(ptGame, hPlayer, PLRMODE_DEATH);
#line 1006
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	ClientChangeFlags(ptClient, 8, TRUE);
	SUnitResetAnim(hPlayer);
	PlrModeMakeDead(ptGame, hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
	if (!StatsGetState(hPlayer, STATE_PLAYERBODY))
		UnitClearFlag0(hPlayer, 2);
	if (PlrModeKilledByPlayer(hPlayer, hTarget))
		ITEMSDropEar(ptGame, hPlayer);
	if (hTarget)
	{
		PlrMsgSendKilled(ptGame, hTarget, hPlayer);
		ArenaUnitKilled(ptGame, hTarget, hPlayer);
	}
	PlayerInteractEnd(ptGame, hPlayer);
}

static __inline void __fastcall PlrModeStartDead(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
	CLIENT *ptClient;

	PlrModeCreateCorpse(ptGame, hPlayer, UnitReadX(hPlayer), UnitReadY(hPlayer), UnitGetPathRoom(hPlayer));
	PlayerPetsClearAll(ptGame, hPlayer);
#line 1047
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	ClientChangeFlags(ptClient, 8, TRUE);
	if (ptEventCallbackTable == NULL || ClientTestFlags(ptClient, 4))
#line 1053
		PlrSaveCharacter(ptGame, hPlayer, ClientGetName(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__)), FALSE);
	SUnitSetMode(ptGame, hPlayer, PLRMODE_DEAD);
	SUnitResetAnim(hPlayer);
	PlrModeMakeDead(ptGame, hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
}

void __fastcall PlrModeStartBlock(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
#line 1066
	D2ASSERT(hPlayer);
	SUnitSetMode(ptGame, hPlayer, nMode);
	SUnitResetAnim(hPlayer);
	UnitSetSkillThirdCached(hPlayer, 0);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
}

int __fastcall PlrModeUpdateGetHit(GAME *ptGame, UNIT *hPlayer, DWORD dwArg1, DWORD dwArg2)
{
	return 1;
}

void __fastcall PlrModeStartGetHit(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
#line 1107
	D2ASSERT(hPlayer);
	SUnitSetMode(ptGame, hPlayer, nMode);
	SUnitResetAnim(hPlayer);
	UnitSetSkillThirdCached(hPlayer, 0);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
}

void __fastcall PlrModeStartSkillXY(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
	PathSetTargetCoord(hPlayer->ptPath, nX, nY);
	SUnitSetMode(ptGame, hPlayer, nMode);
	UnitSetTarget(hPlayer, 0);
	SUnitResetAnim(hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
	UnitClearFlag0(hPlayer, UNITFLAG0_SKILLDONE);
	SkillsStart(ptGame, hPlayer);
}

void __fastcall PlrModeStartSkillID(GAME *ptGame, UNIT *hPlayer, int nMode, UNIT *hTarget)
{
	SUnitSetMode(ptGame, hPlayer, nMode);
#line 1186
	D2ASSERT(hTarget);
	UnitSetTarget(hPlayer, hTarget);
	SUnitResetAnim(hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
	UnitClearFlag0(hPlayer, UNITFLAG0_SKILLDONE);
	SkillsStart(ptGame, hPlayer);
}

struct KEPTSKILLS
{
	int nRightSkill;
	int nLeftSkill;
	int nRightItemId;
	int nLeftItemId;
};

static __inline void PlrModeKeepSkills(UNIT *hPlayer, KEPTSKILLS *ptKept)
{
	void *hSkill;

	hSkill = UnitGetLeftSkill(hPlayer);
	if (hSkill)
	{
		ptKept->nLeftItemId = SkillsGetNodeItemId(hSkill);
#line 1357
		ptKept->nLeftSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	}
	else
	{
		ptKept->nLeftItemId = -1;
		ptKept->nLeftSkill = 0;
	}
	hSkill = UnitGetRightSkill(hPlayer);
	if (hSkill)
	{
		ptKept->nRightItemId = SkillsGetNodeItemId(hSkill);
#line 1369
		ptKept->nRightSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	}
	else
	{
		ptKept->nRightItemId = -1;
		ptKept->nRightSkill = 0;
	}
}

static __inline void __fastcall PlrModeRestoreSkills(UNIT *hPlayer, KEPTSKILLS *ptKept)
{
	void *hSkill;

	if (ptKept->nLeftSkill)
	{
		hSkill = SkillsFindByKey(hPlayer, ptKept->nLeftSkill, ptKept->nLeftItemId);
		if (hSkill && hSkill != UnitGetLeftSkill(hPlayer))
		{
			switch (SkillsTestUsable(hPlayer, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsSetCurrent(hPlayer, TRUE, ptKept->nLeftSkill, ptKept->nLeftItemId);
				break;
			}
		}
	}
	if (ptKept->nRightSkill)
	{
		hSkill = SkillsFindByKey(hPlayer, ptKept->nRightSkill, ptKept->nRightItemId);
		if (hSkill && hSkill != UnitGetRightSkill(hPlayer))
		{
			switch (SkillsTestUsable(hPlayer, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsSetCurrent(hPlayer, FALSE, ptKept->nRightSkill, ptKept->nRightItemId);
				break;
			}
		}
	}
}

void __fastcall PlrModeWearWeapons(GAME *ptGame, UNIT *hUnit)
{
	void *hInventory;
	UNIT *hItem;
	KEPTSKILLS tKept;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	PlrModeKeepSkills(hUnit, &tKept);
	hItem = INVENTORYGetLocSlot(hInventory, BODYLOC_RARM);
	if (hItem)
		PlrModeWearItem(ptGame, hUnit, hItem);
	hItem = INVENTORYGetLocSlot(hInventory, BODYLOC_LARM);
	if (hItem)
		PlrModeWearItem(ptGame, hUnit, hItem);
	PlrModeRestoreSkills(hUnit, &tKept);
}

static __inline void PlrModeRestoreWeapon(GAME *ptGame, UNIT *hUnit, BYTE bLoc)
{
	int nLoc;
	DWORD dwLastId;
	UNIT *hLast;
	void *hInventory;

	nLoc = bLoc;
	dwLastId = UnitGetPlayerWeaponId(hUnit);
	if (!dwLastId)
		return;
	hLast = SUnitFind(ptGame, UNIT_ITEM, dwLastId);
	hInventory = hUnit->ptInventory;
	if (hLast && hInventory && !ITEMSDataGetPage(hLast) && INVENTORYTestHasItem(hInventory, hLast) && ITEMSModeFindBodyLoc(hUnit, hLast, &nLoc, FALSE))
	{
		bLoc = (BYTE)nLoc;
		if (INVENTORYGetLocSlot(hInventory, nLoc))
		{
			ErrorManagerLog("sRestoreWeapon: trying to restore weapon to already occupied spot!  location: %d", bLoc);
#line 1227
			D2ASSERT(0);
		}
		ITEMSModeEquipFromGrid(ptGame, hUnit, dwLastId, bLoc);
	}
	UnitSetPlayerWeaponId(hUnit, 0);
}

static void __fastcall PlrModeWearItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	DWORD dwType;
	BYTE bLoc;
	BOOL fWear;
	BOOL fReload;
	UNIT *hSame;
	int nResult;

	if (!ITEMSGetTypeStackable(hItem) && !ITEMSGetTypeThrowable(hItem) && !StatsGetTotalValue(hItem, STATS_ITEM_THROWABLE, 0))
		return;
	if (StatsUnitGetValue(hItem, STATS_QUANTITY, 0) > 0)
		return;
	if (StatsGetTotalValue(hItem, STATS_ITEM_THROWABLE, 0))
	{
		StatsUnitSetValue(hItem, STATS_QUANTITY, 0, 0);
		return;
	}
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON) && ITEMSTestModTypeMagicOrAbove(hItem))
	{
#line 1268
		if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
			ITEMSModeBreakItem(ptGame, hUnit, hItem);
		return;
	}
	fWear = ITEMSIsReload(hItem);
	dwType = ITEMSGetType(hItem);
	bLoc = ITEMSGetCategory(hItem);
	fReload = ITEMSIsReEquip(hItem);
	UnitSetMode(hUnit, 1);
	ITEMSModeUnequipToCursor(ptGame, hUnit, bLoc, TRUE, &nResult);
	ITEMSDataSetCmdFlags(hItem, 1, 1);
	if (fWear)
	{
		hSame = INVENTORYFindGridItemByType(hUnit->ptInventory, dwType, NULL);
		while (TRUE)
		{
			if (hSame == NULL)
				break;
#line 1298
			if (UnitGetClass(hItem) == UnitGetClass(hSame) && !ITEMSDataTestFlagsDebug(hSame, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
				break;
			hSame = INVENTORYFindGridItemByType(hUnit->ptInventory, dwType, hSame);
		}
		if (hSame && UnitGetClass(hItem) == UnitGetClass(hSame))
		{
			if (!INVENTORYGetLocSlot(hUnit->ptInventory, bLoc) && ITEMSModeEquipFromGrid(ptGame, hUnit, UnitGetId(hSame), bLoc))
				return;
		}
	}
	if (fReload)
		PlrModeRestoreWeapon(ptGame, hUnit, bLoc);
}

void __fastcall PlrModeBreakItems(GAME *ptGame, UNIT *hUnit)
{
	void *hInventory;
	void *ptNode;
	UNIT *hItem;
	BOOL fModeSet;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	ptNode = INVENTORYGetCategoryListHead(hInventory);
	fModeSet = FALSE;
	while (ptNode)
	{
		if (INVENTORYNodeGetCategory(ptNode) == 3)
		{
			hItem = INVENTORYNodeGetKeyA(ptNode);
#line 1480
			if (ITEMSIsA(hItem, ITEMTYPE_WEAPON) && ITEMSTestTypeHasDurability(hItem) && StatsUnitGetValue(hItem, STATS_DURABILITY, 0) <= 0 && !ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
			{
				if (!fModeSet)
				{
					UnitSetMode(hUnit, 1);
					fModeSet = TRUE;
				}
				ITEMSModeBreakItem(ptGame, hUnit, hItem);
				ptNode = INVENTORYGetCategoryListHead(hInventory);
				continue;
			}
		}
		ptNode = INVENTORYNodeGetNext(ptNode);
	}
}

int __fastcall PlrModeUpdateSkill(GAME *ptGame, UNIT *hPlayer, DWORD dwArg1, DWORD dwArg2)
{
	void *ptSkill;
	DWORD dwFlags;

	ptSkill = UnitGetSkillThirdCached(hPlayer);
	if (ptSkill == NULL)
		return 2;
	UnitSetAnimSequencePos(hPlayer, dwArg2);
	dwFlags = SkillsGetNodeFlags(ptSkill);
	if (dwFlags & 1)
	{
		SUnitUpdateTarget(ptGame, hPlayer);
		if (SUnitStepAnim(ptGame, hPlayer) == 2)
		{
			SkillsSetNodeFlags(ptSkill, dwFlags | 2);
			SkillsUse(ptGame, hPlayer);
			goto done;
		}
	}
	if (!UnitReadFlag0(hPlayer, UNITFLAG0_SKILLDONE) && (dwArg1 == 1 || dwArg1 == 2))
		SkillsUse(ptGame, hPlayer);
done:
	return SUnitIsDead(hPlayer) ? 2 : 1;
}

BYTE PlrModeCalcLifeShare(UNIT *hPlayer)
{
	int nLife;
	int nMax;

	if (hPlayer == NULL)
		return 128;
	nLife = StatsUnitGetValue(hPlayer, STATS_HITPOINTS, 0) >> 8;
	nMax = StatsUnitCalcMaxHp(hPlayer) >> 8;
	if (nMax > 0 && nLife < nMax)
		return (BYTE)((nLife << 7) / nMax);
	return 128;
}

static __inline void PlrModeRegenLife(UNIT *hPlayer)
{
	int nRegen;
	int nLife;
	int nMax;
	int nStep;
	void *ptList;
	BYTE bOld;
	BYTE bNew;

	nRegen = StatsUnitGetValue(hPlayer, STATS_HPREGEN, 0);
	if (!nRegen)
		return;
	nLife = StatsUnitGetValue(hPlayer, STATS_HITPOINTS, 0);
	nMax = StatsUnitCalcMaxHp(hPlayer);
	nLife += nRegen;
	if (nLife > nMax)
	{
		nLife = nMax;
		ptList = StatsFindListByState(hPlayer, STATE_HEALTHPOT);
		if (ptList)
		{
			StatsUnitUnlinkList(hPlayer, ptList);
			StatsListFree(ptList);
		}
	}
	if (nLife < 256)
		nLife = 256;
	StatsUnitSetValue(hPlayer, STATS_HITPOINTS, nLife, 0);
	bOld = (BYTE)StatsUnitGetValue(hPlayer, STATS_LAST_SENT_HP_PCT, 0);
	bNew = PlrModeCalcLifeShare(hPlayer);
	nStep = bOld - bNew;
	nStep = D2Abs(nStep);
	if (nStep > 4)
	{
		SUnitMsgLifeShare(hPlayer, bNew);
		StatsUnitSetValue(hPlayer, STATS_LAST_SENT_HP_PCT, bNew, 0);
	}
}

static __inline void PlrModeRegenStamina(UNIT *hPlayer)
{
	int nStamina;
	int nShift;
	int nBonus;
	int nMax;
	int nAdd;

	nStamina = StatsUnitGetValue(hPlayer, STATS_STAMINA, 0);
	nShift = 8;
	nBonus = StatsUnitGetValue(hPlayer, STATS_STAMINARECOVERYBONUS, 0);
	switch (UnitGetMode(hPlayer))
	{
	case PLRMODE_NEUTRAL:
	case PLRMODE_TOWN_NEUTRAL:
		break;
	case PLRMODE_TOWN_WALK:
		nShift = 9;
		break;
	case PLRMODE_WALK:
		nShift = 9;
		if (nStamina & 0xFFFFFF00)
			break;
		return;
	default:
		if (nBonus < 1000)
			return;
		break;
	}
	nMax = StatsUnitCalcMaxStamina(hPlayer);
	if (nStamina >= nMax)
		return;
	nAdd = nMax >> nShift;
	if (nBonus)
		nAdd += nBonus * nAdd / 100;
	nStamina += nAdd;
	if (nStamina > nMax)
		nStamina = nMax;
	StatsUnitSetValue(hPlayer, STATS_STAMINA, nStamina, 0);
}

static __inline void PlrModeRegenMana(UNIT *hPlayer)
{
	CHARSTATSTXT *ptCharStats;
	void *ptList;
	int nMana;
	int nMax;
	int nAdd;
	int nRate;
	int nDivisor;
	int nPercent;

	if (hPlayer == NULL)
		return;
	nMana = StatsUnitGetValue(hPlayer, STATS_MANA, 0);
	nMax = StatsUnitCalcMaxMana(hPlayer);
	nAdd = 0;
	if (!StatsGetState(hPlayer, STATE_NOMANAREGEN))
	{
		ptCharStats = CharStatsGetRec(UnitGetClass(hPlayer));
		if (ptCharStats == NULL)
			return;
		nDivisor = ptCharStats->ManaRegen * 25;
		if (!nDivisor)
			nDivisor = 7500;
		nRate = nMax / nDivisor;
		if (nRate < 1)
			nRate = 1;
		nPercent = StatsUnitGetValue(hPlayer, STATS_MANARECOVERYBONUS, 0) + 100;
		nAdd = UnitCalcPercent(nRate, nPercent, 100);
	}
	nAdd += StatsUnitGetValue(hPlayer, STATS_MANARECOVERY, 0);
	if (nMax <= nMana && nAdd > 0)
	{
		ptList = StatsFindListByState(hPlayer, STATE_MANAPOT);
		if (ptList)
		{
			StatsUnitUnlinkList(hPlayer, ptList);
			StatsListFree(ptList);
		}
	}
	if (nAdd > nMax - nMana)
		nAdd = nMax - nMana;
	if (nAdd < -nMana)
		nAdd = -nMana;
	if (nAdd)
		StatsUnitAddValue(hPlayer, STATS_MANA, nAdd, 0);
}

void __fastcall PlrModeEventRegenerate(GAME *ptGame, UNIT *hPlayer, DWORD dwArg1, DWORD dwArg2)
{
	EventAdd(ptGame, hPlayer, EVENT_REGENERATE, ptGame->nFrame + 1, dwArg1, dwArg2);
	if (!SUnitIsDead(hPlayer))
	{
		PlrModeRegenLife(hPlayer);
		PlrModeRegenStamina(hPlayer);
		PlrModeRegenMana(hPlayer);
	}
}

void __fastcall PlrModeEventEndMode(GAME *ptGame, UNIT *hPlayer, DWORD dwArg1, DWORD dwArg2)
{
	void *ptSkill;
	SKILLSTXT *ptSkillsTxt;
	int nMode;

	nMode = UnitGetMode(hPlayer);
	switch (nMode)
	{
	case 7:
	case 8:
	case 11:
		PlrModeWearWeapons(ptGame, hPlayer);
		PlrModeBreakItems(ptGame, hPlayer);
		break;
	default:
		ptSkill = UnitGetSkillThirdCached(hPlayer);
		if (ptSkill == NULL)
			break;
#line 1880
		ptSkillsTxt = SkillsGetRec(SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__));
		if (ptSkillsTxt && (ptSkillsTxt->abFlags[2] & gdwBitMasks[2]))
		{
			PlrModeWearWeapons(ptGame, hPlayer);
			PlrModeBreakItems(ptGame, hPlayer);
		}
		break;
	}
	switch (nMode)
	{
	case 0:
		PlrModeStartDead(ptGame, hPlayer, 17, 0, 0);
		return;
	case 19:
		PlrModeStartXY(ptGame, hPlayer, NULL, 4, -1, 0, FALSE);
		return;
	}
	PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
}

void __fastcall PlrModeEventUpdateMode(GAME *ptGame, UNIT *hPlayer, DWORD dwArg1, DWORD dwArg2)
{
	DWORD dwMode;

	dwMode = UnitGetMode(hPlayer);
	if (sgpfnDoMode[UnitGetMode(hPlayer)] && sgpfnDoMode[dwMode](ptGame, hPlayer, dwArg1, dwArg2) == 2)
		PlrModeEventEndMode(ptGame, hPlayer, dwArg1, dwArg2);
}

void __fastcall PlrModeSendUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, BOOL fNoItems)
{
	UNIT *hPlayer;

	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	if (UnitReadFlag(hUnit, 65536))
		PlrModeSendPosition(hUnit, ptClient, TRUE);
	else if (UnitReadFlag(hUnit, 2048) && hUnit != hPlayer)
		PlrModeSendPosition(hUnit, ptClient, FALSE);
	if (!fNoItems && UnitReadFlag(hUnit, 1))
	{
		INVENTORYModeSendItems(ptGame, hUnit, ptClient, NULL);
		SCmdSendItemsRefreshed(ptClient, hUnit);
		SCmdSendEquipmentChecked(ptClient, hUnit, 0);
	}
	if (UnitReadFlag0(hUnit, 1))
		PlrMsgSendMode(ptGame, hUnit, ptClient);
	SUnitMsgSendQueued(hUnit, ptClient);
	if (UnitReadFlag0(hUnit, 1024))
		SUnitNpcSendUnitEvent(hUnit, ptClient);
	if (UnitReadFlag0(hUnit, 256))
		SUnitMsgSendChat(hUnit, ptClient);
	if (UnitReadFlag0(hUnit, UNITFLAG0_8000))
		PlrModeSendLife(hUnit, ptClient);
	if (StatsUnitTestAnyActiveState(hUnit))
		SUnitMsgSendStates(hUnit, ptClient, 0);
	if (StatsTestHasOverlay(hUnit))
		SUnitMsgSendOverlay(hUnit, ptClient);
	StatsUnitCallChanged(hUnit, hPlayer, STATS_VELOCITYPERCENT, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	StatsUnitCallChanged(hUnit, hPlayer, STATS_ATTACKRATE, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	StatsUnitCallChanged(hUnit, hPlayer, STATS_LEVEL, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	StatsUnitCallChanged(hUnit, hPlayer, 0, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	StatsUnitCallChanged(hUnit, hPlayer, STATS_DEXTERITY, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
}

void __fastcall PlrModeStartXY(GAME *ptGame, UNIT *hPlayer, void *ptSkill, int nMode, int nX, int nY, BOOL fForce)
{
	const PLRMODESTARTCHART *cptStartChart;

#line 2020
	D2ASSERT(ptGame);
	if (!PlrModeCanStart(ptGame, hPlayer, nMode))
		return;
	if (!fForce && !PlrCanBeInterrupted(ptGame, hPlayer, nMode, TRUE, ptSkill))
		return;
	cptStartChart = &sgtStartChart[nMode];
#line 2033
	D2ASSERTCODE(cptStartChart->pfnStartXY);
	if (ptSkill)
		UnitSetSkillThirdCached(hPlayer, ptSkill);
	cptStartChart->pfnStartXY(ptGame, hPlayer, nMode, nX, nY);
}

static __inline BOOL PlrModeSequenceCanStop(GAME *ptGame, UNIT *hPlayer)
{
	void *ptSkill;
	SKILLSTXT *ptSkillsTxt;

	ptSkill = UnitGetSkillThirdCached(hPlayer);
	if (ptSkill)
	{
		ptSkillsTxt = SkillsGetNodeTypeRecord(ptSkill);
		if (ptSkillsTxt && ptSkillsTxt->seqinput > 0)
			return TRUE;
	}
	return PlrModeTestEndEvent(ptGame, hPlayer);
}

static BOOL __fastcall PlrModeCanStart(GAME *ptGame, UNIT *hPlayer, int nMode)
{
	if (hPlayer->ptInventory && INVENTORYGetCursorItem(hPlayer->ptInventory) && nMode != 0 && nMode != 17)
		return FALSE;
	switch (nMode)
	{
	case 0:
	case 1:
	case 5:
	case 17:
		return TRUE;
	}
	switch (UnitGetMode(hPlayer))
	{
	case PLRMODE_ATTACK1:
	case PLRMODE_ATTACK2:
	case PLRMODE_CAST:
	case PLRMODE_THROW:
		if (PlrModeTestEndEvent(ptGame, hPlayer) || nMode == 4 || nMode == 9)
			break;
	case PLRMODE_DEATH:
	case PLRMODE_GET_HIT:
	case PLRMODE_BLOCK:
	case PLRMODE_DEAD:
		return FALSE;
	case PLRMODE_KICK:
		return PlrModeTestEndEvent(ptGame, hPlayer);
	case PLRMODE_SKILL1:
		if (!UnitGetClass(hPlayer))
			return FALSE;
		break;
	case PLRMODE_SKILL3:
		if (UnitGetClass(hPlayer) == PLRCLASS_DRUID)
			return FALSE;
		break;
	case PLRMODE_SEQUENCE:
		return PlrModeSequenceCanStop(ptGame, hPlayer);
	}
	return TRUE;
}

void __fastcall PlrModeStartID(GAME *ptGame, UNIT *hPlayer, void *ptSkill, int nMode, DWORD dwType, DWORD dwId, BOOL fForce)
{
	UNIT *hTarget;
	const PLRMODESTARTCHART *cptStartChart;

#line 2068
	D2ASSERT(ptGame);
	hTarget = SUnitFind(ptGame, dwType, dwId);
	if (hTarget == NULL)
	{
#line 2073
		LoggingWrite(1, 2, 4, 4, D2_THIS_FILE, __LINE__, "StartModeID: Bad Target");
		return;
	}
	if (!PlrModeCanStart(ptGame, hPlayer, nMode) || (!fForce && !PlrCanBeInterrupted(ptGame, hPlayer, nMode, TRUE, ptSkill)))
		return;
	PlrModeSetKeptCmd(hPlayer, 0);
	PlrModeSetKeptPending(hPlayer, 0);
	cptStartChart = &sgtStartChart[nMode];
#line 2098
	D2ASSERTCODE(cptStartChart->pfnStartID);
	if (ptSkill)
		UnitSetSkillThirdCached(hPlayer, ptSkill);
	cptStartChart->pfnStartID(ptGame, hPlayer, nMode, hTarget);
}

void __fastcall PlrModeEventChatEnd(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	void *ptChatNode;
	DWORD dwFrame;

	if (hUnit == NULL)
		return;
	ptChatNode = hUnit->ptChatNode;
	if (ptChatNode == NULL)
		return;
	dwFrame = ChatNodeGetEndFrame(ptChatNode);
	if (dwFrame <= (DWORD)ptGame->nFrame)
	{
		ChatNodeFree(ptGame->pMemPool, ptChatNode);
		hUnit->ptChatNode = NULL;
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags0 |= 256;
		return;
	}
	EventAdd(ptGame, hUnit, EVENT_CHAT, dwFrame, 0, 0);
}

void __fastcall PlrModeEventPeriodic(GAME *ptGame, UNIT *hPlayer, DWORD dwArg1, DWORD dwArg2)
{
	PartySendLives(ptGame, hPlayer);
	PlayerPetsSendLife(ptGame, hPlayer);
	EventAdd(ptGame, hPlayer, 11, ptGame->nFrame + 30, 0, 0);
}

void __fastcall PlrModeEvent(GAME *ptGame, UNIT *hPlayer, int eEventType, DWORD dwArg1, DWORD dwArg2)
{
	PFNPLRMODEEVENT pfnEvent;

	if (eEventType < 0 || eEventType >= 15)
		return;
	pfnEvent = scpfnEventFunctions[eEventType];
	if (pfnEvent)
		pfnEvent(ptGame, hPlayer, dwArg1, dwArg2);
}
