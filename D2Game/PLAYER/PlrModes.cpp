#include <windows.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\PLAYER\\PlrModes.cpp"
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
#include "../QUESTS/a2q2.h"
#include "../UNIT/Party.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../UNIT/SUNITNPC.h"
#include "../AI/AiGeneral.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillSor.h"
#include "UnitStat.h"
void __fastcall ITEMSModeEventExpire(GAME *ptGame, UNIT *hUnit);
#define UNIT_PLAYER			0
#define ITEM_MODE_INVBODY	1
#define ITEM_MODE_HAND		4
#define ITEMTYPE_GOLD		4
#define UnitGetType(hUnit)	((hUnit)->eType)
#define UnitGetMode(hUnit)	((hUnit)->dwMode)
#define UnitGetId(hUnit)	((hUnit)->dwId)
#define ITEMSGetType(hItem)	D2CommonITEMSGetTypeRaw((DWORD)(hItem))

BOOL __fastcall PlrCanBeInterrupted(GAME *ptGame, UNIT *hUnit, BOOL bCheckSkill, BOOL bCheckChance);
void __fastcall ClientSetLifeManaUnit(CLIENT *ptClient, UNIT *hUnit);
void __fastcall ClientChangeFlags(CLIENT *ptClient, WORD wMask, BOOL bSet);
void __fastcall SCmdSendAllCorpse(GAME *ptGame, DWORD dwUnitId, DWORD dwBodyId, BYTE bAdd);
void __fastcall SCmdSendUnitModeAt(CLIENT *ptClient, BYTE bCmd, BYTE bTOU, DWORD dwUnitId, BYTE bMode, WORD wX, WORD wY, BYTE bHitClass, BYTE bLife);
void __fastcall SUnitDmgAddExpNoScale(GAME *ptGame, UNIT *hPlayer, int nExp);
void __fastcall ArenaUnitKilled(GAME *ptGame, UNIT *hKiller, UNIT *hUnit);
void __fastcall ClientsSetExpLoss(CLIENT *ptClient, int nExpLoss);
int __fastcall ClientsGetExpLoss(CLIENT *ptClient);
void __fastcall SUnitMsgSendQueued(UNIT *hUnit, CLIENT *ptClient);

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

static const PFNPLRMODEEVENT scpfnEventFunctions[14] =
{
	PlrModeEventUpdateMode,
	PlrModeEventEndMode,
	NULL,
	PlrModeEventRegenerate,
	NULL,
	SkillsActiveStates,
	PlrModeEventChat,
	NULL,
	SkillsEventPeriodic,
	SkillsEventAura,
	NULL,
	PlrModeEventPeriodic,
	ITEMSModeEventExpire,
	PlrTradeUpdate,
};

static DWORD sgdwPlrModeWearModes[3] = { 7, 8, 11 };
static int sgnPlrModeWearModes = 3;
static PFNPLRMODEDO sgpfnDoMode[40] =
{
	PlrModeUpdateNone,      PlrModeUpdateNone,      PlrModeUpdateMove,      PlrModeUpdateMove,
	PlrModeUpdateAnim,      PlrModeUpdateNone,      PlrModeUpdateMove,      PlrModeUpdateSkill,
	PlrModeUpdateSkill,     PlrModeUpdateAnim,      PlrModeUpdateSkill,     PlrModeUpdateSkill,
	PlrModeUpdateSkill,    PlrModeUpdateSkill,     PlrModeUpdateSkill,     PlrModeUpdateSkill,
	PlrModeUpdateSkill,    PlrModeUpdateNone,      PlrModeUpdateSkill,     PlrModeUpdateMove,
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

#define PLRMODE_REFUSE(ptGame, hUnit) \
	{ \
		if (hUnit->dwMode == 1) \
		{ \
			PlrModeStartXY(ptGame, hUnit, NULL, 1, 0, 0, TRUE); \
			return TRUE; \
		} \
		return FALSE; \
	}

BOOL __fastcall PlrCanBeInterrupted(GAME *ptGame, UNIT *hUnit, BOOL bCheckSkill, BOOL bCheckChance)
{
	void *hSkill;
	SKILLSTXT *ptSkillsTxt;
	int nChance;

	if (D2CommonStatsGetState(hUnit, 54))
		return FALSE;
	if (!hUnit->dwMode || hUnit->dwMode == 17)
		return FALSE;
	if (!bCheckSkill)
		return TRUE;
	if (bCheckChance)
	{
		hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
		if (!hSkill)
			return TRUE;
#line 172
		ptSkillsTxt = (SKILLSTXT *)D2CommonDataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill));
#line 271
		if (ptSkillsTxt->Interrupt)
		{
			if (D2CommonStatsGetState(hUnit, 42))
			{
				DWORD hStateList = D2CommonStatsFindListByState(hUnit, 42);
				nChance = D2CommonStatsListGetValueA(hStateList, 164);
				if ((int)D2CommonSeedRand(&hUnit->tSeed, 100) < nChance)
					PLRMODE_REFUSE(ptGame, hUnit);
			}
			if (D2CommonStatsGetState(hUnit, 15))
				PLRMODE_REFUSE(ptGame, hUnit);
		}
		else
			PLRMODE_REFUSE(ptGame, hUnit);
	}
	return TRUE;
}

void __fastcall PlrModeStartNeutral(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
	GAMEROOM *hRoom;

	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hPlayer);
	if (hRoom)
	{
		if (D2CommonDungeonRoomIsTown(hRoom))
			nMode = 5;
		else
			nMode = 1;
	}
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitSetMode(ptGame, hPlayer, nMode);
	D2CommonUnitSetSkillThirdCached(hPlayer, 0);
}

int __fastcall PlrModeUpdateNone(GAME *ptGame, UNIT *hPlayer)
{
	return 1;
}

void __fastcall PlrModeStartMoveToUnit(GAME *ptGame, UNIT *hPlayer, int nMode, UNIT *hTarget)
{
	void *ptPath;

#line 289
	D2ASSERT(ptGame);
	ptPath = hPlayer->ptPath;
	if (nMode == 19 && UnitGetMode(hPlayer) == 19)
		return;
	D2CommonPathSetTarget(ptPath, hTarget);
	PlrModeStartMove(ptGame, hPlayer, nMode);
}

void __fastcall PlrModeStartMove(GAME *ptGame, UNIT *hPlayer, int nMode)
{
	void *ptPath;

#line 239
	D2ASSERT(ptGame);
	ptPath = hPlayer->ptPath;
	D2CommonPathRestoreType(ptPath);
	switch (nMode)
	{
	case 3:
		if (D2CommonStatsUnitGetValue(hPlayer, 10))
			break;
	case 2:
	case 6:
		if (D2CommonDungeonRoomIsTown(D2CommonUnitGetPathRoom(hPlayer)))
			nMode = 6;
		else
			nMode = 2;
		break;
	case 19:
		D2CommonPathSetType(ptPath, 8);
		D2CommonPathSetSquareCountdown(ptPath, 5);
		break;
	}
	D2CommonPathCompute(ptPath, hPlayer, 0);
	D2CommonUnitSetSkillThirdCached(hPlayer, 0);
	if (!D2CommonPathGetStepCount(ptPath))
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
#line 303
	D2ASSERT(ptGame);
	D2CommonPathSetTargetCoord(hPlayer->ptPath, nX, nY);
	PlrModeStartMove(ptGame, hPlayer, nMode);
}

int __fastcall PlrModeUpdateMove(GAME *ptGame, UNIT *hPlayer)
{
	void *pInventory;
	CHARSTATSTXT *ptCharStats;
	UNIT *hArmor;
	ITEMSTXT *ptItemsTxt;
	int nDrain;
	int nBonus;
	int nStep;
	int nSkill;
	void *ptSkill;
	DWORD dwMode;
	DWORD dwTick;
	PLRINFO *ptInfo;
	BYTE bTrail;
	BYTE bPrev;
	int nPrevX;
	int nPrevY;
	int nX;
	int nY;

	SUnitUpdateTarget(ptGame, hPlayer);
	if (D2CommonStatsGetState(hPlayer, 13))
		SkillsBlazeStep(ptGame, hPlayer);
	if (UnitGetMode(hPlayer) == 3)
	{
#line 326
		D2ASSERT(hPlayer);
		if (!D2CommonDungeonRoomIsTown(D2CommonUnitGetPathRoom(hPlayer)))
		{
			ptCharStats = (CHARSTATSTXT *)D2CommonDataTblsGetCharStats(hPlayer->dwClassId);
			nDrain = ptCharStats->RunDrain * 2;
			pInventory = hPlayer->ptInventory;
			hArmor = (UNIT *)D2CommonINVENTORYGetLocSlot(pInventory, 3);
			if (hArmor)
			{
				ptItemsTxt = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hArmor->dwClassId);
				nDrain *= ptItemsTxt->speed / 10 + 1;
			}
			nBonus = (int)D2CommonStatsGetTotalValue(hPlayer, 154);
			if (nBonus)
				nDrain += nBonus * nDrain / -100;
			if (nDrain < 1)
				nDrain = 1;
			D2CommonStatsUnitAddValue(hPlayer, 10, -nDrain);
			if (D2CommonStatsUnitGetValue(hPlayer, 10) < 0)
			{
				D2CommonStatsUnitSetValue(hPlayer, 10, 0);
				PlrModeStartMove(ptGame, hPlayer, 2);
			}
		}
	}
	nStep = SUnitStepAnim(ptGame, hPlayer);
	dwTick = GetTickCount();
	ptInfo = (PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer);
	if (dwTick > ptInfo->dwTrailTick + 25)
	{
		bTrail = ptInfo->bTrail;
		if (!bTrail)
			bPrev = PLR_TRAIL_POINTS - 1;
		else
			bPrev = bTrail - 1;
		nX = D2CommonUnitGetX(hPlayer);
		nY = D2CommonUnitGetY(hPlayer);
		nPrevX = ptInfo->atTrail[bPrev].nX;
		nPrevY = ptInfo->atTrail[bPrev].nY;
		if (D2CommonPathDistanceSquared(nX, nY, nPrevX, nPrevY) > 45)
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
		if (hPlayer->dwKeptCmdPending)
		{
			nSkill = hPlayer->nKeptCmd;
			if (nSkill >= 0)
			{
				ptSkill = (void *)D2CommonSkillsFindByKeyAnyItem(hPlayer, nSkill);
				if (ptSkill)
				{
					dwMode = D2CommonSkillsGetNodeModeIfAny(hPlayer, ptSkill);
					PlrModeStartID(ptGame, hPlayer, ptSkill, (int)dwMode, hPlayer->dwKeptTargetType, hPlayer->dwKeptTargetId, FALSE);
					nStep = 1;
				}
				else
					PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
				hPlayer->dwKeptCmdPending = 0;
			}
			else
			{
				PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
				PlrMsgInteract(hPlayer, hPlayer->dwKeptTargetType, hPlayer->dwKeptTargetId, nSkill == -2, ptGame);
				hPlayer->dwKeptCmdPending = 0;
			}
		}
		else
			PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
	}
	return nStep;
}

extern void PlrModeDropGold(GAME *ptGame, UNIT *hUnit, UNIT *hPlayer, int nGold);
__inline void PlrModeDropGold(GAME *ptGame, UNIT *hUnit, UNIT *hPlayer, int nGold)
{
	COLPOINT tCoord;
	UNIT *hGold;

	D2CommonUnitGetPosition(hUnit, &tCoord);
	hGold = ITEMSDropOtherItem(ptGame, (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit), &tCoord, ITEMTYPE_GOLD, TRUE, hPlayer);
	if (hGold)
	{
#line 483
		D2ASSERT(ITEMSGetType(hGold) == ITEMTYPE_GOLD);
		UnitStatSet(hGold, 14, nGold);
		D2CommonITEMSDataSetOwnerId(hGold, hPlayer->dwId);
	}
}

static void __fastcall PlrModeRemoveBodyItem(GAME *ptGame, int nLoc, UNIT *hItem, UNIT *hPlayer)
{
	void *hInventory;
	BOOL fSetComplete;
	UNIT *hRemove;

	hInventory = hPlayer->ptInventory;
	fSetComplete = D2CommonITEMSTestSetComplete(hPlayer, hItem);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 500
	D2ASSERT(hRemove);
#line 501
	D2ASSERT(hItem == hRemove);
	D2CommonINVENTORYClearLocSlot(hInventory, nLoc);
	if (D2CommonITEMSGetType(hItem) == 19)
		ITEMSModeDropBeltOverflow(ptGame, hPlayer, NULL);
	hItem->dwFlags0 &= ~2;
	ITEMSModeRemoveEffects(ptGame, hItem, hPlayer, FALSE, TRUE);
	D2CommonITEMSDataSetFlags(hItem, 32, 1);
	D2CommonITEMSDataSetCmdFlags(hItem, 1, 1);
	D2CommonITEMSDataSetCmdFlags(hItem, 16, 1);
	(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hPlayer, hItem, FALSE);
	D2CommonUnitSetChanged(hPlayer, 1);
}

static __inline void PlrModeClearCursorItem(UNIT *hPlayer, UNIT *hItem)
{
	void *hInventory;
	CLIENT *ptClient;

	hInventory = hPlayer->ptInventory;
#line 530
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	SCmdSendCursorCleared(ptClient, hPlayer);
	D2CommonINVENTORYSetCursorItem(hInventory, 0);
	D2CommonITEMSDataSetCmdFlags(hItem, 1, 1);
	(void)D2CommonINVENTORYAddDeltaNode(hInventory, hItem);
	D2CommonUnitSetChanged(hPlayer, 1);
}

UNIT * __fastcall PlrModeCreateCorpse(GAME *ptGame, UNIT *hPlayer, int nX, int nY, GAMEROOM *hRoom)
{
	void *hInventory;
	void *hBodyInventory;
	void *hTrackInventory;
	void *ptNode;
	void *ptNext;
	DWORD dwCorpseId;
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

	hTrackInventory = hPlayer->ptInventory;
	for (ptNode = D2CommonINVENTORYGetTrackedListHead(hTrackInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)D2CommonINVENTORYNodeGetTrackedNext(ptNode);
		dwCorpseId = D2CommonINVENTORYNodeGetTrackedKey(ptNode);
		if (!SUnitFind(ptGame, UNIT_PLAYER, dwCorpseId))
			D2CommonINVENTORYRemoveTrackedNode(hTrackInventory, dwCorpseId, 1);
	}
	hInventory = hPlayer->ptInventory;
	if ((DWORD)D2CommonINVENTORYGetTrackedListCount(hInventory) > 0)
	{
		void *hDropInventory;
		int nDropLoc;

		hDropInventory = hPlayer->ptInventory;
		for (nDropLoc = -1; nDropLoc < 13; nDropLoc++)
		{
			COLPOINT tCoord;
			COLPOINT tSpawn;
			if (nDropLoc == -1)
				hItem = (UNIT *)D2CommonINVENTORYGetCursorItem(hDropInventory);
			else
				hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hDropInventory, nDropLoc);
			if (!hItem)
				continue;
			if (nDropLoc == -1)
			{
#line 564
				D2ASSERT(UnitGetMode(hItem) == ITEM_MODE_HAND);
				PlrModeClearCursorItem(hPlayer, hItem);
			}
			else
			{
#line 570
				D2ASSERT(UnitGetMode(hItem) == ITEM_MODE_INVBODY);
				PlrModeRemoveBodyItem(ptGame, nDropLoc, hItem, hPlayer);
			}
			hCopy = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
			D2CommonUnitGetPosition(hPlayer, &tCoord);
			hDropRoom = ITEMSFindDropSpot((GAMEROOM *)D2CommonUnitGetPathRoom(hPlayer), &tCoord, &tSpawn, 1);
			if (!hDropRoom)
			{
#line 585
				D2ASSERT(0);
			}
			D2CommonUnitInitPosition(0, hCopy, hDropRoom, tSpawn.nX, tSpawn.nY);
			D2CommonUnitSetCollision(hCopy, hDropRoom, tSpawn.nX, tSpawn.nY);
			D2CommonAddUnitToRoom(hCopy, hDropRoom);
			hCopy->dwFlags0 |= 2;
			D2CommonUnitSetMode(hCopy, 3);
			D2CommonITEMSDataSetFlags(hCopy, 8192, 1);
			hCopy->dwFlags0 |= 33554432;
			QuestsItemDropped(ptGame, hPlayer, hCopy);
		}
		nGold = D2CommonStatsUnitGetValue(hPlayer, 14);
		UnitStatSet(hPlayer, 14, 0);
		PlayerDropGold(ptGame, hPlayer, hPlayer->dwId, nGold);
		return NULL;
	}

#line 644
	D2ASSERTMSG(hRoom, (char *)FogDataArraysSprintf(szMessage, "Server tried to place a player in an invalid room %d %d", nX, nY));
	hRoom = (GAMEROOM *)D2CommonDungeonFindRoomGame(hRoom, nX, nY);
#line 646
	D2ASSERTMSG(hRoom, (char *)FogDataArraysSprintf(szMessage, "Server tried to place a player in an invalid room %d %d", nX, nY));
	hDeadBody = SUnitCreate(UNIT_PLAYER, (int)hPlayer->dwClassId, nX, nY, ptGame, hRoom, 1, 17, 0);
#line 650
	D2ASSERT(hDeadBody);
#line 651
	D2ASSERT(hRoom);
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	hDeadBody->dwFlags0 &= ~4;
	SUnitSetClient(hDeadBody, ptClient);
	D2CommonUnitSetPlayerName(hDeadBody, ClientGetName(ptClient));
	SUnitInitSeed(hDeadBody, (D2SEED *)&ptGame->ptAct[NUM_ACTS]);
	D2CommonUnitSetMode(hDeadBody, 17);
	D2CommonStatsUnitSetActiveStateBit(hDeadBody, 7, 1);
	hDeadBody->dwFlags |= 4096;
	hDeadBody->dwFlags0 |= 2;
	nExp = ClientsGetExpLoss(ptClient) / 2;
	ClientsSetExpLoss(ptClient, 0);
	D2CommonStatsUnitSetValue(hDeadBody, 13, nExp);
	D2CommonINVENTORYAppendTrackedNode(hInventory, hDeadBody->dwId, 0, 1);
	hBodyInventory = hDeadBody->ptInventory;
#line 671
	D2ASSERT(UnitGetId(hDeadBody) != UnitGetId(hPlayer));
	D2CommonINVENTORYSetOwnerId(hBodyInventory, hPlayer->dwId);
	for (nLoc = -1; nLoc < 13; nLoc++)
	{
		COLPOINT tCoord;
		COLPOINT tSpawn;
		if (nLoc == -1)
			hItem = (UNIT *)D2CommonINVENTORYGetCursorItem(hInventory);
		else
			hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, nLoc);
		if (!hItem)
			continue;
		if (nLoc == -1)
		{
#line 691
			D2ASSERT(UnitGetMode(hItem) == ITEM_MODE_HAND);
			PlrModeClearCursorItem(hPlayer, hItem);
		}
		else
		{
#line 698
			D2ASSERT(UnitGetMode(hItem) == ITEM_MODE_INVBODY);
			PlrModeRemoveBodyItem(ptGame, nLoc, hItem, hPlayer);
		}
		D2CommonITEMSDataSetPageRaw((DWORD)hItem, 0);
		hCopy = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
		if (nLoc == -1)
		{
			nRecord = D2CommonUnitGetInvRecordIndex(hDeadBody, 0, ptGame->fExpansion);
#line 715
			if (D2CommonINVENTORYPlaceItemRaw((DWORD)hBodyInventory, (DWORD)hCopy, nRecord, 0, 0, (DWORD)D2_THIS_FILE, __LINE__) && D2CommonINVENTORYAddItem(hBodyInventory, hCopy, 1))
			{
				hCopy->dwFlags0 &= ~2;
				D2CommonUnitSetMode(hCopy, 0);
				hCopy->dwFlags0 &= ~33554432;
				D2CommonITEMSDataSetCmdFlags(hCopy, 2, 1);
				(void)D2CommonINVENTORYAddDeltaNode(hBodyInventory, hCopy);
				D2CommonUnitSetChanged(hDeadBody, 1);
				QuestsItemAcquired(ptGame, hDeadBody, hCopy);
				continue;
			}
		}
		else if (D2CommonINVENTORYSetLocSlot(hBodyInventory, hCopy, nLoc))
		{
			nType = 3;
			if (nLoc == 11 || nLoc == 12)
				nType = 4;
			if (D2CommonINVENTORYAddItem(hBodyInventory, hCopy, nType))
			{
				D2CommonITEMSSetCategory(hCopy, nLoc);
				hCopy->dwFlags0 &= ~2;
				D2CommonUnitSetMode(hCopy, 1);
				D2CommonITEMSDataSetPage(hCopy, 255);
				D2CommonITEMSDataSetCmdFlags(hCopy, 8, 1);
				hCopy->dwFlags0 &= ~33554432;
				(void)D2CommonINVENTORYAddDeltaNode(hBodyInventory, hCopy);
				D2CommonUnitSetChanged(hDeadBody, 1);
				QuestsItemAcquired(ptGame, hDeadBody, hCopy);
				continue;
			}
		}
		D2CommonUnitGetPosition(hPlayer, &tCoord);
		hDropRoom = ITEMSFindDropSpot((GAMEROOM *)D2CommonUnitGetPathRoom(hPlayer), &tCoord, &tSpawn, 1);
		if (!hDropRoom)
		{
#line 785
			D2WARN("lost item");
		}
		else
		{
			D2CommonUnitInitPosition(0, hCopy, hDropRoom, tSpawn.nX, tSpawn.nY);
			D2CommonUnitSetCollision(hCopy, hDropRoom, tSpawn.nX, tSpawn.nY);
			D2CommonAddUnitToRoom(hCopy, hDropRoom);
			hCopy->dwFlags0 |= 2;
		}
		hCopy->dwFlags0 |= 4096;
		D2CommonUnitSetMode(hCopy, 3);
		QuestsItemDropped(ptGame, hPlayer, hCopy);
	}
	nGold = D2CommonStatsUnitGetValue(hPlayer, 14);
	UnitStatSet(hPlayer, 14, 0);
	if (nGold > 0)
		PlrModeDropGold(ptGame, hDeadBody, hPlayer, nGold);
	SCmdSendAllCorpse(ptGame, hPlayer->dwId, hDeadBody->dwId, 1);
	return hDeadBody;
}

static BOOL __fastcall PlrModeCanPickupCorpse(GAME *ptGame, UNIT *hPlayer, UNIT *hDeadBody)
{
	void *pInventory;
	DWORD dwOwnerId;
	UNIT *hOwner;

#line 815
	D2ASSERT(hPlayer);
#line 816
	D2ASSERT(hDeadBody);
#line 817
	D2ASSERT(UnitGetType(hPlayer) == UNIT_PLAYER);
	pInventory = hDeadBody->ptInventory;
	dwOwnerId = D2CommonINVENTORYGetOwnerId(pInventory);
	if (hPlayer->dwId == dwOwnerId)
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

	if (!D2CommonStatsGetState(hDeadBody, 7))
		return;
	if (!PlrModeCanPickupCorpse(ptGame, hPlayer, hDeadBody))
		return;
	pInventory = hDeadBody->ptInventory;
	dwOwnerId = D2CommonINVENTORYGetOwnerId(pInventory);
	if (hPlayer->dwId == dwOwnerId)
	{
		nExp = D2CommonStatsUnitGetValue(hDeadBody, 13);
		if (nExp)
		{
			D2CommonStatsUnitSetValue(hDeadBody, 13, 0);
			SUnitDmgAddExpNoScale(ptGame, hPlayer, nExp);
		}
	}
	if (ITEMSTransferDeadBodyItemsToPlayer(ptGame, hPlayer, hDeadBody))
	{
		D2CommonINVENTORYRemoveTrackedNode(hPlayer->ptInventory, hDeadBody->dwId, 1);
		D2CommonDungeonRoomAddNode(D2CommonUnitGetPathRoom(hDeadBody), hDeadBody->eType, hDeadBody->dwId);
		SCmdSendAllCorpse(ptGame, hPlayer->dwId, hDeadBody->dwId, 0);
		D2CommonUnitClearCollision(hDeadBody);
		SUnitFree(ptGame, hDeadBody);
		SUnitSetEvent(hPlayer, 92, hPlayer);
		return;
	}
	SUnitSetEvent(hPlayer, 22, hPlayer);
}

void __fastcall PlrModeStartDeath(GAME *ptGame, UNIT *hPlayer, int nMode, UNIT *hTarget)
{

	UNIT *hOwner;

	if (hPlayer->dwClassId == 5)
	{
		if (D2CommonStatsGetState(hPlayer, 139))
		{
			D2CommonSkillsEndWolfForm(hPlayer);
			PlrModeStartXY(ptGame, hPlayer, NULL, 1, 0, 0, TRUE);
			return;
		}
		if (D2CommonStatsGetState(hPlayer, 140))
		{
			D2CommonSkillsEndBearForm(hPlayer);
			PlrModeStartXY(ptGame, hPlayer, NULL, 1, 0, 0, TRUE);
			return;
		}
	}
	PlayerDeathPenalty(ptGame, hPlayer, hTarget);
	SUnitSetMode(ptGame, hPlayer, 0);
#line 930
	CLIENT *t31 = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	ClientChangeFlags(t31, 8, TRUE);
	SUnitResetAnim(hPlayer);
	D2CommonStatsUnitSetValue(hPlayer, 6, 0);
	D2CommonStatsUnitFreeLists(hPlayer);
	D2CommonStatsUnitCommitPendingFlags(hPlayer, 0);
#line 462
	CLIENT *t22 = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	ClientSetLifeManaUnit(t22, NULL);
	D2CommonPathReplaceCollisionMask(hPlayer, 1);
	EventRemoveByType(ptGame, hPlayer, 8);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
	if (!D2CommonStatsGetState(hPlayer, 7))
		hPlayer->dwFlags0 &= ~2;
	if (hPlayer && hTarget && hPlayer->eType == UNIT_PLAYER && hPlayer != hTarget) {
		if (hTarget->eType == UNIT_PLAYER)
			ITEMSDropEar(ptGame, hPlayer);
		else if (hTarget->eType == 1) {
			hOwner = AiGetOwner(hTarget);
			if (hOwner && hOwner->eType == UNIT_PLAYER && hOwner != hPlayer)
				ITEMSDropEar(ptGame, hPlayer);
		} }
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
	GAMEROOM *hRoom;
	int nUnitY;

	PlrModeCreateCorpse(ptGame, hPlayer, (int)D2CommonUnitGetX(hPlayer), (int)D2CommonUnitGetY(hPlayer), (GAMEROOM *)D2CommonUnitGetPathRoom(hPlayer));
	PlayerPetsClearAll(ptGame, hPlayer);
#line 970
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	ClientChangeFlags(ptClient, 8, TRUE);
	if (!ptEventCallbackTable || ClientTestFlags(ptClient, 4))
#line 976
		PlrSaveCharacter(ptGame, hPlayer, ClientGetName(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__)), FALSE);
	SUnitSetMode(ptGame, hPlayer, 17);
	SUnitResetAnim(hPlayer);
	D2CommonStatsUnitSetValue(hPlayer, 6, 0);
	D2CommonStatsUnitFreeLists(hPlayer);
	D2CommonStatsUnitCommitPendingFlags(hPlayer, 0);
#line 462
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	ClientSetLifeManaUnit(ptClient, NULL);
	D2CommonPathReplaceCollisionMask(hPlayer, 1);
	EventRemoveByType(ptGame, hPlayer, 8);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
}

void __fastcall PlrModeStartBlock(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
#line 989
	D2ASSERT(hPlayer);
	SUnitSetMode(ptGame, hPlayer, nMode);
	SUnitResetAnim(hPlayer);
	D2CommonUnitSetSkillThirdCached(hPlayer, 0);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
}

int __fastcall PlrModeUpdateAnim(GAME *ptGame, UNIT *hPlayer)
{
	D2CommonUnitStepAnimState(hPlayer);
	if (D2CommonUnitTestAnimComplete(hPlayer))
		return 2;
	else
		return 1;
}

void __fastcall PlrModeStartGetHit(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
#line 1016
	D2ASSERT(hPlayer);
	SUnitSetMode(ptGame, hPlayer, nMode);
	SUnitResetAnim(hPlayer);
	D2CommonUnitSetSkillThirdCached(hPlayer, 0);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
}

void __fastcall PlrModeStartSkillXY(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
	D2CommonPathSetTargetCoord(hPlayer->ptPath, nX, nY);
	SUnitSetMode(ptGame, hPlayer, nMode);
	D2CommonUnitSetTarget(hPlayer, 0);
	SUnitResetAnim(hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitSetStandingEvent(ptGame, hPlayer);
	hPlayer->dwFlags0 &= ~64;
	SkillsStart(ptGame, hPlayer);
}

void __fastcall PlrModeStartSkillID(GAME *ptGame, UNIT *hPlayer, int nMode, UNIT *hTarget)
{
	SUnitSetMode(ptGame, hPlayer, nMode);
#line 1094
	D2ASSERT(hTarget);
	D2CommonUnitSetTarget(hPlayer, hTarget);
	SUnitResetAnim(hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitSetStandingEvent(ptGame, hPlayer);
	hPlayer->dwFlags0 &= ~64;
	SkillsStart(ptGame, hPlayer);
}

void __fastcall PlrModeWearWeapons(GAME *ptGame, UNIT *hUnit)
{
	void *hInventory;
	UNIT *hItem;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 4);
	if (hItem)
		PlrModeWearItem(ptGame, hUnit, hItem);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 5);
	if (hItem)
		PlrModeWearItem(ptGame, hUnit, hItem);
}

void __fastcall PlrModeWearItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	DWORD dwType;
	BYTE bLoc, bSlot;
	BOOL fWear;
	BOOL fReload;
	DWORD i;
	UNIT *hSame;
	DWORD dwLastId;
	UNIT *hLast;
	void *hInventory;
	int nResult;

	if (!D2CommonITEMSGetTypeStackable(hItem) && !D2CommonITEMSGetTypeThrowable(hItem) && !D2CommonStatsGetTotalValue(hItem, 125))
		return;
	if (D2CommonStatsUnitGetValue(hItem, 70) > 0)
		return;
	if (D2CommonStatsGetTotalValue(hItem, 125))
	{
		D2CommonStatsUnitSetValue(hItem, 70, 0);
		return;
	}
	if (D2CommonITEMSIsWeapon(hItem) && D2CommonITEMSTestModTypeMagicOrAbove(hItem))
	{
#line 1170
		if (D2CommonITEMSDataTestFlags(hItem, 256))
			return;
		ITEMSModeBreakItem(ptGame, hUnit, hItem);
		return;
	}
	fWear = D2CommonITEMSIsReload(hItem);
#line 1180
	dwType = D2CommonITEMSGetType(hItem);
#line 1143
	bLoc = D2CommonITEMSGetCategory(hItem);
	fReload = D2CommonITEMSIsReEquip(hItem);
	D2CommonUnitSetMode(hUnit, 1);
	ITEMSModeUnequipToCursor(ptGame, hUnit, bLoc, TRUE, &nResult);
	D2CommonITEMSDataSetCmdFlags(hItem, 1, 1);
	if (fWear)
	{
		hSame = (UNIT *)D2CommonINVENTORYFindGridItemByType(hUnit->ptInventory, dwType, 0);
		if (hSame && hItem->dwClassId == hSame->dwClassId)
		{
			if (!D2CommonINVENTORYGetLocSlot(hUnit->ptInventory, bLoc) && ITEMSModeEquipFromGrid(ptGame, hUnit, hSame->dwId, bLoc))
				return;
		}
	}
	if (!fReload)
		return;
	{
		int nLoc;
		nLoc = bLoc;
		dwLastId = D2CommonUnitGetPlayerWeaponId(hUnit);
		if (!dwLastId)
			return;
		hLast = SUnitFind(ptGame, 4, dwLastId);
		hInventory = hUnit->ptInventory;
		if (hLast && hInventory && !D2CommonITEMSDataGetPage(hLast) && D2CommonINVENTORYTestHasItem(hInventory, hLast) && ITEMSModeFindBodyLoc(hUnit, hLast, &nLoc, FALSE))
		{
			bSlot = (BYTE)nLoc;
			if (D2CommonINVENTORYGetLocSlot(hInventory, nLoc))
			{
				FogErrorManagerLog("sRestoreWeapon: trying to restore weapon to already occupied spot!  location: %d", bSlot);
#line 1133
				D2ASSERT(0);
			}
			ITEMSModeEquipFromGrid(ptGame, hUnit, dwLastId, bSlot);
		}
	}
	D2CommonUnitSetPlayerWeaponId(hUnit, 0);
}

void __fastcall PlrModeBreakItems(GAME *ptGame, UNIT *hUnit)
{
	void *hInventory;
	void *ptNode;
	UNIT *hItem;
	BOOL fModeSet;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory);
	fModeSet = FALSE;
	while (ptNode)
	{
		if (D2CommonINVENTORYNodeGetCategory(ptNode) == 3)
		{
			hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
#line 1264
			if (D2CommonITEMSIsWeapon(hItem) && D2CommonITEMSTestTypeHasDurability(hItem) && D2CommonStatsUnitGetValue(hItem, 72) <= 0 && !D2CommonITEMSDataTestFlags(hItem, 256))
#line 1230
			{
				if (!fModeSet)
				{
					D2CommonUnitSetMode(hUnit, 1);
					fModeSet = TRUE;
				}
				ITEMSModeBreakItem(ptGame, hUnit, hItem);
				ptNode = D2CommonINVENTORYGetCategoryListHead(hInventory);
				continue;
			}
		}
		ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
	}
}

int __fastcall PlrModeUpdateSkill(GAME *ptGame, UNIT *hPlayer)
{
	void *ptSkill;
	DWORD dwFlags;
	BOOL fRun;
	BOOL fWorn;
	DWORD dwPathKind;
	SKILLSTXT *ptSkillsTxt;
	int i;

	ptSkill = (void *)D2CommonUnitGetSkillThirdCached(hPlayer);
	dwFlags = D2CommonSkillsGetNodeFlags(ptSkill);
	fRun = TRUE;
	if (dwFlags & 1)
	{
		SUnitUpdateTarget(ptGame, hPlayer);
		if (SUnitStepAnim(ptGame, hPlayer) == 2)
		{
			dwFlags |= 2;
			D2CommonSkillsSetNodeFlags(ptSkill, dwFlags);
			SkillsUse(ptGame, hPlayer);
			fRun = FALSE;
		}
	}
	dwPathKind = hPlayer->bAnimEvent;
	if (fRun && !(hPlayer->dwFlags0 & 64) && (dwPathKind == 1 || dwPathKind == 2))
		SkillsUse(ptGame, hPlayer);
	if (SUnitIsDead(hPlayer))
		return 2;
	D2CommonUnitStepAnimState(hPlayer);
	if (!(!D2CommonUnitTestAnimComplete(hPlayer)))
	{
		SUnitClearModeEvents(ptGame, hPlayer);
		fWorn = FALSE;
		for (i = 0; i < sgnPlrModeWearModes; i++)
			if (UnitGetMode(hPlayer) == sgdwPlrModeWearModes[i])
			{
				PlrModeWearWeapons(ptGame, hPlayer);
				PlrModeBreakItems(ptGame, hPlayer);
				fWorn = TRUE;
				break;
			}
		if (ptSkill && !fWorn)
		{
#line 1355
			ptSkillsTxt = (SKILLSTXT *)D2CommonDataTblsGetSkill(D2CommonSkillsGetNodeType(ptSkill));
#line 1288
			if (ptSkillsTxt && ptSkillsTxt->Durability)
			{
				PlrModeWearWeapons(ptGame, hPlayer);
				PlrModeBreakItems(ptGame, hPlayer);
			}
		}
		return 2;
	}
	return 1;
}

#line 5043
void __fastcall ITEMSModeEventExpire(GAME *ptGame, UNIT *hUnit)
{
	D2CommonStatsUnitExpireLists(hUnit, ptGame->nFrame);
}

#line 1299
void __fastcall PlrModeEventRegenerate(GAME *ptGame, UNIT *hPlayer)
{
	int nRegen;
	int nLife;
	int nMax;
	void *ptList;
	int nStamina;
	int nShift;
	int nAdd;
	int nBonus;
	int nMana;
	int nRate;
	int nDivisor;
	CHARSTATSTXT *ptPlayerInitStats;

	EventAdd(ptGame, hPlayer, 3, ptGame->nFrame + 1);
	if (SUnitIsDead(hPlayer))
		return;
	nRegen = D2CommonStatsUnitGetValue(hPlayer, 74);
	if (nRegen)
	{
		nLife = D2CommonStatsUnitGetValue(hPlayer, 6);
		nMax = D2CommonStatsUnitCalcMaxHp(hPlayer);
		nLife += nRegen;
		if (nLife > nMax)
		{
			nLife = nMax;
			ptList = (void *)D2CommonStatsFindListByState(hPlayer, 100);
			if (ptList)
			{
				D2CommonStatsUnitUnlinkList(hPlayer, ptList);
				D2CommonStatsListFree(ptList);
			}
		}
		if (nLife < 256)
			nLife = 256;
		D2CommonStatsUnitSetValue(hPlayer, 6, nLife);
	}
	nStamina = D2CommonStatsUnitGetValue(hPlayer, 10);
	nShift = 8;
	switch (UnitGetMode(hPlayer))
	{
	case 6:
		nShift = 9;
		goto regenerate;
	case 2:
		nShift = 9;
		if (!(nStamina & 0xFFFFFF00))
			break;
		goto regenerate;
	case 1:
	case 5:
	regenerate:
		nMax = D2CommonStatsUnitCalcMaxStamina(hPlayer);
		if (nStamina < nMax)
		{
			nAdd = nMax >> nShift;
			nBonus = D2CommonStatsUnitGetValue(hPlayer, 28);
			if (nBonus)
				nAdd += nBonus * nAdd / 100;
			nStamina += nAdd;
			if (nStamina > nMax)
				nStamina = nMax;
			D2CommonStatsUnitSetValue(hPlayer, 10, nStamina);
		}
		break;
	}
	nMana = D2CommonStatsUnitGetValue(hPlayer, 8);
	nMax = D2CommonStatsUnitCalcMaxMana(hPlayer);
	nAdd = 0;
	if (!D2CommonStatsGetState(hPlayer, 85))
	{
		ptPlayerInitStats = (CHARSTATSTXT *)D2CommonDataTblsGetCharStats(hPlayer->dwClassId);
#line 1514
		D2ASSERT(ptPlayerInitStats);
		nDivisor = ptPlayerInitStats->ManaRegen * 25;
		if (!nDivisor)
			nDivisor = 7500;
		if (nMax / nDivisor < 1)
			nRate = 1;
		else
			nRate = nMax / nDivisor;
		nBonus = D2CommonStatsUnitGetValue(hPlayer, 27);
		if (hPlayer->dwClassId == 1 && D2CommonStatsGetState(hPlayer, 70))
		{
			D2CommonDataTblsGetSkill(SKILL_WARMTH);
			nBonus += D2CommonSkillsCalcParamOneByLevel(SKILL_WARMTH, D2CommonSkillsCalcNodeLevel(hPlayer, D2CommonSkillsFindByKeyAnyItem(hPlayer, 37), 1));
		}
		nAdd = (nBonus + 100) * nRate / 100;
	}
	nAdd += D2CommonStatsUnitGetValue(hPlayer, 26);
	if (nMax <= nMana && nAdd > 0)
	{
		ptList = (void *)D2CommonStatsFindListByState(hPlayer, 106);
		if (ptList)
		{
			D2CommonStatsUnitUnlinkList(hPlayer, ptList);
			D2CommonStatsListFree(ptList);
		}
	}
	if (nAdd > nMax - nMana)
		nAdd = nMax - nMana;
	if (nAdd < -nMana)
		nAdd = -nMana;
	D2CommonStatsUnitAddValue(hPlayer, 8, nAdd);
}

void __fastcall PlrModeEventEndMode(GAME *ptGame, UNIT *hPlayer)
{
	switch (UnitGetMode(hPlayer))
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

void __fastcall PlrModeEventUpdateMode(GAME *ptGame, UNIT *hPlayer)
{
	DWORD dwMode;

#line 1612
	D2ASSERT(ptGame);
	dwMode = UnitGetMode(hPlayer);
#line 1618
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnDoMode[dwMode]), "sgpfnDoMode[UnitGetMode(hPlayer)]");
	if (sgpfnDoMode[dwMode](ptGame, hPlayer) == 2)
		PlrModeEventEndMode(ptGame, hPlayer);
}

void __fastcall PlrModeSendUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, BOOL fNoItems)
{
	UNIT *hPlayer;

	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit->dwFlags & 65536)
		PlrModeSendPosition(hUnit, ptClient, TRUE);
	else if ((hUnit->dwFlags & 2048) && hUnit != hPlayer)
		PlrModeSendPosition(hUnit, ptClient, FALSE);
	if (!fNoItems && (hUnit->dwFlags & 1))
	{
		INVENTORYModeSendItems(ptGame, hUnit, ptClient, NULL);
		SCmdSendItemsRefreshed(ptClient, hUnit);
		SCmdSendEquipmentChecked(ptClient, hUnit, 0);
	}
	if (hUnit->dwFlags0 & 1)
		PlrMsgSendMode(ptGame, hUnit, ptClient);
	SUnitMsgSendQueued(hUnit, ptClient);
	if (hUnit->dwFlags0 & 1024)
		SUnitNpcSendUnitEvent(hUnit, ptClient);
	if (hUnit->dwFlags0 & 256)
		SUnitMsgSendChat(hUnit, ptClient);
	if (hUnit->dwFlags0 & 32768)
		PlrModeSendLife(hUnit, ptClient);
	if (D2CommonStatsUnitTestAnyActiveState(hUnit))
		SUnitMsgSendStates(hUnit, ptClient, 0);
	if (D2CommonStatsTestHasOverlay(hUnit))
		SUnitMsgSendOverlay(hUnit, ptClient);
	D2CommonStatsUnitCallChanged(hUnit, hPlayer, 67, PlrMsgStatChanged);
	D2CommonStatsUnitCallChanged(hUnit, hPlayer, 68, PlrMsgStatChanged);
	D2CommonStatsUnitCallChanged(hUnit, hPlayer, 12, PlrMsgStatChanged);
}

void __fastcall PlrModeStartXY(GAME *ptGame, UNIT *hPlayer, void *ptSkill, int nMode, int nX, int nY, BOOL fForce)
{
	const PLRMODESTARTCHART *cptStartChart;
	BOOL fCanStart;

#line 1712
	D2ASSERT(ptGame);
	fCanStart = PlrModeCanStart(hPlayer, nMode);
	if (!fCanStart)
		return;
	if (!fForce && !PlrCanBeInterrupted(ptGame, hPlayer, nMode, TRUE))
		return;
	cptStartChart = &sgtStartChart[nMode];
#line 1727
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)cptStartChart->pfnStartXY), "cptStartChart->pfnStartXY");
	if (ptSkill)
		D2CommonUnitSetSkillThirdCached(hPlayer, ptSkill);
	cptStartChart->pfnStartXY(ptGame, hPlayer, nMode, nX, nY);
}

static BOOL PlrModeIsSequenceSkill(int nSkill)
{
	switch (nSkill)
	{
	case 41:
	case 230:
	case 266:
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall PlrModeCanStart(UNIT *hPlayer, int nMode)
{
	void *ptSkill;

	if (hPlayer->ptInventory && D2CommonINVENTORYGetCursorItem(hPlayer->ptInventory) && nMode != 0)
	{
		if (nMode != 17)
			return FALSE;
	}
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
	case 0:
	case 4:
	case 9:
	case 12:
	case 17:
		return FALSE;
	case 7:
	case 8:
	case 10:
	case 11:
		if ((hPlayer->nAnimPos >> 8) + 3 < (hPlayer->nAnimLength >> 8) && nMode != 4 && nMode != 9)
			return FALSE;
		return TRUE;
	case 13:
		if (!hPlayer->dwClassId)
			return FALSE;
		break;
	case 15:
		if (hPlayer->dwClassId == 5)
			return FALSE;
		break;
	case 18:
		ptSkill = (void *)D2CommonUnitGetSkillThirdCached(hPlayer);
#line 109
		return ptSkill && PlrModeIsSequenceSkill(D2CommonSkillsGetNodeType(ptSkill));
#line 1721
	}
	return TRUE;
}

void __fastcall PlrModeStartID(GAME *ptGame, UNIT *hPlayer, void *ptSkill, int nMode, DWORD dwType, DWORD dwId, BOOL fForce)
{
	UNIT *hTarget;
	const PLRMODESTARTCHART *cptStartChart;

#line 1762
	D2ASSERT(ptGame);
	hTarget = SUnitFind(ptGame, dwType, dwId);
	if (!hTarget)
	{
#line 1767
		D2CommonLoggingWrite(1, 2, 4, 4, D2_THIS_FILE, __LINE__, "StartModeID: Bad Target");
		return;
	}
	if (!PlrModeCanStart(hPlayer, nMode))
		return;
	if (!fForce && !PlrCanBeInterrupted(ptGame, hPlayer, nMode, TRUE))
		return;
	hPlayer->nKeptCmd = 0;
	hPlayer->dwKeptCmdPending = 0;
	cptStartChart = &sgtStartChart[nMode];
#line 1792
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)cptStartChart->pfnStartID), "cptStartChart->pfnStartID");
	if (ptSkill)
		D2CommonUnitSetSkillThirdCached(hPlayer, ptSkill);
	cptStartChart->pfnStartID(ptGame, hPlayer, nMode, hTarget);
}

#line 1798
void __fastcall PlrModeEventPeriodic(GAME *ptGame, UNIT *hPlayer)
{
#line 1835
	D2ASSERT(ptGame);
#line 1836
	D2ASSERT(hPlayer);
	PartySendLives(ptGame, hPlayer);
	PlayerPetsSendLife(ptGame, hPlayer);
	EventAdd(ptGame, hPlayer, 11, ptGame->nFrame + 30);
}

void __fastcall PlrModeEvent(GAME *ptGame, UNIT *hPlayer, int eEventType)
{
#line 1873
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)scpfnEventFunctions[eEventType]), "scpfnEventFunctions[eEventType]");
	scpfnEventFunctions[eEventType](ptGame, hPlayer);
}
