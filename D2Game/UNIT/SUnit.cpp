/* The statement logic of the functions that schedule, rewind and delay the mode events, SUnitSetModeFrame and SUnitSeedItem, SUnitSetNextInList and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include <stdio.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\UNIT\\SUnit.cpp"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMsg.h"
#include "../OBJECTS/ObjMode.h"
#include "../OBJECTS/Objects.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrModes.h"
#include "../QUESTS/QUESTS.h"
#include "Party.h"
#include "PlayerList.h"
#include "SUnit.h"
#include "SUnitDmg.h"
#include "SUnitEvent.h"
#include "../MONSTER/MonsterRead.h"
#include "SUnitMsg.h"
#include "sunitproxy.h"
#include "../AI/AiGeneral.h"
#include "../MISSILES/Missiles.h"
#include "Fog.h"

#define NUM_UNITTYPE		6
#define NUM_UNITBUCKETS		128
#define TARGET_LISTNO_NULL	11
#define PARTY_NONE			65535
#define OBJECT_PRESET_INVALID	573
#define NUM_ALIGNMENT		3
#define UNIT_MASK_PET		0x80000000
#define UnitTestFlag(hUnit, dwMask)	((hUnit)->dwFlags0 & (dwMask))
#define PLAYERLIST_HOSTILE	8
#define INVNODE_EQUIPPED	3

static DWORD sgdwSeedSalt = GetTickCount();

static const int scpnTypeOffsetTable[NUM_UNITTYPE] =
	{ 4384, 4896, 5408, 6432, 5920, 0 };

static __inline UNIT **SUnitGetListHead(GAME *ptGame, int eTOU, DWORD dwId);

static void SUnitDropInteract(GAME *ptGame, UNIT *ptUnit)
{
	MONSTERDATA *ptMonster;
	UNIT *hOther;
	DWORD dwOtherType;
	DWORD dwOtherId;

	dwOtherId = ptUnit->dwInteractId;
	dwOtherType = ptUnit->dwInteractType;
	if (ptUnit->bInteract)
	{
		hOther = SUnitFind(ptGame, dwOtherType, dwOtherId);
		if (hOther)
		{
			switch (UnitGetType(hOther))
			{
			case UNIT_MONSTER:
				ptMonster = UnitReadMonsterData(hOther);
				MonsterAIRemoveThreat(ptGame, ptUnit, ptMonster == NULL ? NULL : ptMonster->pptThreats);
				SUnitProxyRemovePlayer(ptGame, ptUnit, hOther);
				break;
			case UNIT_OBJECT:
				ObjectModeReset(ptGame, hOther);
				break;
			}
			ptUnit->dwInteractId = -1;
			ptUnit->dwInteractType = NUM_UNITTYPE;
			ptUnit->bInteract = 0;
		}
	}
}

static void SUnitLeaveRoom(GAME *ptGame, UNIT *ptUnit);

static void SUnitFreePath(GAME *ptGame, UNIT *ptUnit)
{
	if (ptUnit->ptPath)
	{
		PathFreePool(ptGame->pMemPool, ptUnit->ptPath);
		ptUnit->ptPath = NULL;
	}
}

void __fastcall SUnitFree(GAME *ptGame  , UNIT *ptUnit  )
{
	UNIT **pptHead;
	UNIT *ptUnitCurr;
	UNIT *ptUnitPrev;

#line 84
	D2ASSERT(ptGame != 0);
#line 87
	D2ASSERT(ptUnit);
#line 92
	D2ASSERT(ptUnit->eType < NUM_UNITTYPE);
	SUnitLeaveRoom(ptGame, ptUnit);
	pptHead = SUnitGetListHead(ptGame, ptUnit->eType, ptUnit->dwId);
	ptUnitPrev = NULL;
	for (ptUnitCurr = *pptHead; ptUnitCurr; ptUnitCurr = ptUnitCurr->ptListNext)
	{
		if (ptUnitCurr == ptUnit)
			break;
		ptUnitPrev = ptUnitCurr;
	}
	if (ptUnitCurr)
	{
		if (ptUnitPrev == NULL)
			*pptHead = ptUnitCurr->ptListNext;
		else
			ptUnitPrev->ptListNext = ptUnitCurr->ptListNext;
	}
	if (ptUnit->pQuestLinks)
	{
		QuestsFreeUnitLinks(ptGame, ptUnit->pQuestLinks);
		ptUnit->pQuestLinks = NULL;
	}
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		TargetsFreeList(ptGame, ptUnit);
		PlayerRemovePortal(ptGame, ptUnit);
		PartyRemovePlayer(ptGame, ptUnit);
		PlayerFreeUnit(ptGame, ptUnit);
		SUnitFreePath(ptGame, ptUnit);
		break;
	case UNIT_MONSTER:
		TargetsRemove(ptGame, ptUnit);
		SUnitFreePath(ptGame, ptUnit);
		MonsterUnitFree(ptGame, ptUnit);
		break;
	case UNIT_OBJECT:
		ObjectFreeUnit(ptGame, ptUnit);
		UnitFreeAuxBlock(ptUnit);
#line 159
		D2FREEPOOL(ptGame->pMemPool, ptUnit->uTypeData.ptObjectData);
		break;
	case UNIT_MISSILE:
		SUnitFreePath(ptGame, ptUnit);
		MissilesUnitFree(ptGame, ptUnit);
		break;
	case UNIT_ITEM:
		ITEMSUnitFree(ptGame, ptUnit);
		ITEMSFreeItemData(ptGame->pMemPool, ptUnit);
		UnitFreeAuxBlock(ptUnit);
		break;
	case UNIT_ROOMTILE:
		UnitFreeAuxBlock(ptUnit);
		break;
	}
	SUnitEventFree(ptGame, ptUnit);
	SUnitMsgFreeQueue(ptUnit);
	UnitFree(ptUnit);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall SUnitSetNextInList(UNIT *ptUnit, UNIT *ptNext)
{
#line 206
	D2ASSERT(ptUnit);
	ptUnit->ptListNext = ptNext;
}

UNIT *__fastcall SUnitGetNextInList(UNIT *ptUnit  )
{
#line 217
	D2ASSERT(ptUnit);
	return ptUnit->ptListNext;
}

void __fastcall SUnitUpdateClients(GAME *ptGame  , UNIT *ptUnit , GAMEROOM *hPrevRoom)
{
	GAMEROOM *hRoom;
	GAMEROOM *hActRoom;
	GAMEROOM *hLastRoom;
	void *hPath;
	MONSTERDATA *ptMonster;
	DWORD dwLevelId;
	BYTE bAct;
	CLIENT **phClientsCurr;
	CLIENT **phClientsPrev;
	DWORD nClientsCurr;
	DWORD nClientsPrev;
	DWORD i;
	DWORD j;

	if (!UnitGetRoomChanged(ptUnit))
		return;
	hRoom = UnitGetPathRoom(ptUnit);
	if (hPrevRoom == NULL)
	{
		hPath = ptUnit->ptPath;
		hLastRoom = PathGetPrevRoom(hPath);
		dwLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(ptUnit));
		if (dwLevelId)
		{
			bAct = DrlgGetActNum(dwLevelId);
			for (hActRoom = DungeonActGetFirstRoom(ptGame->ptAct[bAct]); hActRoom; hActRoom = hActRoom->ptActNext)
			{
				if (hActRoom == hLastRoom)
				{
					hPrevRoom = hLastRoom;
					goto found;
				}
			}
		}
		PathClearPrevRoom(hPath);
		hPrevRoom = NULL;
	}
found:
	if (hPrevRoom && hRoom == hPrevRoom)
		return;
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		ptMonster = UnitReadMonsterData(ptUnit);
		if (ptMonster)
			ptMonster->ptArea = NULL;
	}
	phClientsCurr = NULL;
	nClientsCurr = 0;
	if (hRoom)
	{
		phClientsCurr = hRoom->phClients;
		nClientsCurr = hRoom->nNumClients;
	}
	phClientsPrev = NULL;
	nClientsPrev = 0;
	if (hPrevRoom)
	{
		phClientsPrev = hPrevRoom->phClients;
		nClientsPrev = hPrevRoom->nNumClients;
	}
	i = 0;
	j = 0;
	while (i < nClientsCurr && j < nClientsPrev)
	{
#line 257
		D2ASSERT(phClientsCurr);
#line 258
		D2ASSERT(phClientsPrev);
		if (phClientsCurr[i] < phClientsPrev[j])
		{
			if (ptUnit != ClientGetPlayerUnit(phClientsCurr[i], FALSE))
				SUnitMsgSendUnit(ptGame, ptUnit, phClientsCurr[i]);
			i++;
		}
		else if (phClientsCurr[i] > phClientsPrev[j])
		{
			if (ptUnit != ClientGetPlayerUnit(phClientsPrev[j], FALSE))
				SUnitMsgSendRemove(ptUnit, phClientsPrev[j]);
			j++;
		}
		else
		{
			i++;
			j++;
		}
	}
	while (i < nClientsCurr)
	{
#line 278
		D2ASSERT(phClientsCurr);
		if (ptUnit != ClientGetPlayerUnit(phClientsCurr[i], FALSE))
			SUnitMsgSendUnit(ptGame, ptUnit, phClientsCurr[i]);
		i++;
	}
	while (j < nClientsPrev)
	{
#line 284
		D2ASSERT(phClientsPrev);
		if (ptUnit != ClientGetPlayerUnit(phClientsPrev[j], FALSE))
			SUnitMsgSendRemove(ptUnit, phClientsPrev[j]);
		j++;
	}
	PathSetLeftRoom(ptUnit->ptPath, FALSE);
}

void __fastcall SUnitFreeTiles(GAME *ptGame  )
{
	UNIT *ptNext;
	UNIT *ptUnit;

#line 296
	D2ASSERT(ptGame);
	for (ptNext = ptGame->ptRoomTileList; ptNext; )
	{
		ptUnit = ptNext;
		ptNext = ptUnit->ptListNext;
		SUnitFree(ptGame, ptUnit);
	}
	ptGame->ptRoomTileList = NULL;
}

void __fastcall SUnitWarp(GAME *ptGame  , UNIT *hTarget  , UNIT *hTile)
{
	LVLWARPTXT *ptWarpDef;
	UNIT *hDestTile;
	GAMEROOM *hTileRoom;
	GAMEROOM *hRoom;
	GAMEROOM *hSpawnRoom;
	COLPOINT tPoint;
	CLIENT *ptClient;
	int nX;
	int nY;
	int nWalkX;
	int nWalkY;
	DWORD dwLevelId;
	DWORD dwDestLevelId;
	BYTE bLife;
	BOOL fRet;

#line 324
	D2ASSERT(ptGame);
#line 325
	D2ASSERT(hTarget);
	hTileRoom = UnitGetPathRoom(hTile);
	hDestTile = DungeonRoomGetWarpUnit(hTileRoom, UnitGetClass(hTile), &ptWarpDef);
	if (hDestTile == NULL)
		return;
	hRoom = UnitGetPathRoom(hDestTile);
	tPoint.nX = UnitReadX(hDestTile);
	tPoint.nY = UnitReadY(hDestTile);
#line 343
	D2ASSERT(UnitGetType( hTarget ) == UNIT_PLAYER);
	hSpawnRoom = CollisnFindSpawnPointNear(hRoom, &tPoint, UnitGetSizeX(hTarget), 7177, 1);
	if (hSpawnRoom == NULL)
		return;
	dwLevelId = DungeonRoomGetLevelId(hTileRoom);
	dwDestLevelId = DungeonRoomGetLevelId(hSpawnRoom);
	if (dwDestLevelId == LEVEL_ACT_2_DURIELS_LAIR || dwDestLevelId == LEVEL_ACT_5_BAAL_TEMPLE_1 || dwDestLevelId == LEVEL_ACT_5_WORLD_STONE || dwDestLevelId == LEVEL_ACT_5_ICE_CAVE_3 || dwDestLevelId == LEVEL_ACT_3_MEPHISTO_1)
	{
		if (QuestsWarpBlocked(ptGame, hTarget, dwLevelId, dwDestLevelId))
			return;
	}
	nX = tPoint.nX;
	nY = tPoint.nY;
	fRet = SUnitMoveToRoom(ptGame, hTarget, hRoom, nX, nY, 0, 0);
	if (!fRet)
		return;
	ptClient = SUnitGetClient(hTarget, D2_THIS_FILE, __LINE__);
	nWalkX = ptWarpDef->ExitWalkX + nX;
	nWalkY = ptWarpDef->ExitWalkY + nY;
	PlrModeStartXY(ptGame, hTarget, NULL, 2, nWalkX, nWalkY, FALSE);
	bLife = (BYTE)UnitCalcLifePercent(hTarget);
	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, (BYTE)UnitGetType(hTarget), UnitGetId(hTarget), 1, (WORD)nWalkX, (WORD)nWalkY, 0, bLife);
}

void __fastcall SUnitInitSeed(UNIT *ptUnit  , D2SEED *ptSeed)
{
#line 410
	D2ASSERT(ptUnit);
	SeedInit(&ptUnit->tSeed);
	if (ptSeed)
		ptUnit->dwInitSeed = SeedStep(ptSeed);
	else
		ptUnit->dwInitSeed = SeedInvent(sgdwSeedSalt++ * 2);
	SeedSet(&ptUnit->tSeed, ptUnit->dwInitSeed);
}

void __fastcall SUnitSeedItem(UNIT *hItem, D2SEED *ptSeed);
void __fastcall SUnitSeedItem(UNIT *hItem, D2SEED *ptSeed)
{
	DWORD dwSeed;
	DWORD dwItemSeed;

	ITEMSAdvanceItemSeed(hItem);
	dwSeed = SeedStep(ptSeed);
	ITEMSSetItemSeedValue(hItem, dwSeed);
	dwItemSeed = ITEMSGetItemSeedValue(hItem);
	SeedSet(ITEMSGetItemSeed(hItem), dwItemSeed);
}

DWORD SUnitDrawId(GAME *ptGame, int eTOU)
{
	DWORD dwUnitId;

#line 447
	D2ASSERT(eTOU < NUM_UNITTYPE);
	dwUnitId = ptGame->adwUnitIds[eTOU] + 1;
	if (dwUnitId == -1)
		dwUnitId = 1;
	ptGame->adwUnitIds[eTOU] = dwUnitId;
	return dwUnitId;
}

UNIT *__fastcall SUnitCreate(DWORD eType, DWORD dwClassId, int nX, int nY, GAME *ptGame  , GAMEROOM *hRoom, WORD wFlags, DWORD dwMode, DWORD dwUnitId)
{
	UNIT *ptUnit;
	OBJECTDATA *ptObjectData;
	MONSTATS *ptMonStats;
	DWORD dwId;
	BYTE bAct;

	switch (eType)
	{
	case UNIT_PLAYER:
		if (dwClassId >= 7)
			return NULL;
		break;
	case UNIT_MONSTER:
		ptMonStats = MonStatsGetRec(dwClassId);
		if (ptMonStats == NULL)
			return NULL;
		if (!(ptMonStats->abFlags[MONSTATS_FLAG_enabled >> 3] & gdwBitMasks[MONSTATS_FLAG_enabled & 7]))
			return NULL;
		break;
	}
	ptUnit = UnitAlloc(ptGame->pMemPool, eType);
	if (ptUnit == NULL)
		return NULL;
	ptUnit->eType = eType;
	ptUnit->dwClassId = dwClassId;
	ptUnit->pMemPool = ptGame->pMemPool;
	ptUnit->ptGame = ptGame;
	if (ptGame->fExpansion)
		ptUnit->dwFlags |= UNITFLAG_EXPANSION;
	else
		ptUnit->dwFlags &= ~UNITFLAG_EXPANSION;
	ptUnit->dwFlags |= 67108864;
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	ptUnit->bAct = bAct;
	ptUnit->ptAct = ptGame->ptAct[bAct];
	ptUnit->pQuestLinks = NULL;
	if (eType != UNIT_PLAYER)
	{
		SUnitInitSeed(ptUnit, &ptGame->tSeed);
		if (eType == UNIT_ITEM)
		{
			ITEMSCreateItemData(ptGame->pMemPool, ptUnit);
			SUnitSeedItem(ptUnit, &ptGame->tSeed);
		}
	}
	ptUnit->dwFlags0 |= 16;
	ptUnit->nTargetListNo = TARGET_LISTNO_NULL;
	if (eType == UNIT_MONSTER && (wFlags & 2))
		dwId = dwUnitId;
	else
		dwId = SUnitDrawId(ptGame, eType);
	switch (eType)
	{
	case UNIT_PLAYER:
		PlayerInitUnit(ptGame, ptUnit, dwId);
		if (dwMode != PLRMODE_DEAD)
			TargetsNewList(ptGame, ptUnit, 0);
		break;
	case UNIT_MONSTER:
		ptUnit->dwMode = dwMode;
		MonsterInitUnit(ptGame, hRoom, ptUnit, dwId);
		break;
	case UNIT_OBJECT:
#line 603
		ptObjectData = (OBJECTDATA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(OBJECTDATA));
		ptUnit->uTypeData.ptObjectData = ptObjectData;
		memset(ptObjectData, 0, sizeof(OBJECTDATA));
		ptUnit->uTypeData.ptObjectData->ptTypeData = ObjTblsGetObject(dwClassId);
		ptUnit->dwMode = dwMode;
		UnitAllocAuxBlock(ptUnit);
		ObjectInitUnit(ptGame, ptUnit, dwId, hRoom, nX, nY);
		break;
	case UNIT_ITEM:
		ptUnit->dwMode = dwMode;
		UnitAllocAuxBlock(ptUnit);
		ITEMSInitUnit(ptUnit, ptGame, dwId, (DWORD)hRoom);
		break;
	case UNIT_MISSILE:
		ptUnit->dwMode = dwMode;
		MissilesUnitInit(ptGame, ptUnit, dwId);
		break;
	case UNIT_ROOMTILE:
		UnitAllocAuxBlock(ptUnit);
		ptUnit->dwId = dwId;
		ptUnit->dwFlags0 |= 2;
		break;
	}
	if (wFlags & 1)
	{
		SUnitPlace(ptUnit, nX, nY, ptGame, hRoom, TRUE);
		switch (eType)
		{
		case UNIT_PLAYER:
			if (UnitGetMode(ptUnit) == PLRMODE_DEAD || UnitGetMode(ptUnit) == PLRMODE_DEATH)
			{
				PathClearCollisionByType(ptUnit, 1);
				PathSetCollisionPatternByUnit(ptUnit, 5);
				PathSetCollisionMask(ptUnit->ptPath, 32768);
			}
			break;
		case UNIT_MONSTER:
			if (MonsterUnitTestFieldC(ptUnit) && !MonStats2ReadFlag(dwClassId, MONSTATS2TXT_FLAG_deadCol))
			{
				PathClearCollisionByType(ptUnit, 1);
				PathSetCollisionPatternByUnit(ptUnit, 5);
				PathSetCollisionMask(ptUnit->ptPath, 32768);
			}
			break;
		}
	}
	return ptUnit;
}

DWORD __fastcall SUnitGetBucketNumber(DWORD dwId)
{
	return dwId & (NUM_UNITBUCKETS - 1);
}

__inline UNIT **__fastcall SUnitGetBucket(int eTOU, GAME *ptGame, DWORD dwId)
{
	return eTOU < 0 || eTOU >= UNIT_ROOMTILE ? NULL : (UNIT **)((BYTE *)ptGame + scpnTypeOffsetTable[eTOU] + SUnitGetBucketNumber(dwId) * sizeof(UNIT *));
}

static __inline UNIT **SUnitGetListHead(GAME *ptGame  , int eTOU  , DWORD dwId)
{
	if (eTOU == UNIT_ROOMTILE)
		return &ptGame->ptRoomTileList;
	return SUnitGetBucket(eTOU, ptGame, dwId);
}

UNIT *__fastcall SUnitFind(GAME *ptGame  , DWORD eType, DWORD dwId)
{
	UNIT *ptUnit;

#line 713
	D2ASSERT(ptGame);
	for (ptUnit = *SUnitGetListHead(ptGame, eType, dwId); ptUnit; ptUnit = ptUnit->ptListNext)
	{
		if (ptUnit->dwId == dwId)
			return ptUnit;
	}
	return NULL;
}

UNIT *__fastcall SUnitGetOwner(GAME *ptGame  , UNIT *ptUnit  )
{
	if (!UnitReadFlag(ptUnit, 1024))
		return NULL;
	return SUnitFind(ptGame, ptUnit->dwLinkedUnitType, ptUnit->dwLinkedUnitId);
}

UNIT *__fastcall SUnitGetLastAttacker(GAME *ptGame  , UNIT *ptUnit  )
{
#line 791
	D2ASSERT(ptUnit);
	if (!(ptUnit->dwFlags & UNITFLAG_OWNED))
		return NULL;
	return SUnitFind(ptGame, ptUnit->dwLastAttackerType, ptUnit->dwLastAttackerId);
}

extern void SUnitListInsert(GAME *ptGame  , UNIT *ptUnit );
__inline void SUnitListInsert(GAME *ptGame  , UNIT *ptUnit )
{
	UNIT **pptHead;
	UNIT *ptUnitCurr;
	UNIT *ptUnitPrev;

	pptHead = SUnitGetListHead(ptGame, ptUnit->eType, ptUnit->dwId);
	ptUnitPrev = NULL;
	for (ptUnitCurr = *pptHead; ptUnitCurr; ptUnitCurr = ptUnitCurr->ptListNext)
	{
		if (ptUnitCurr->dwId <= UnitGetId(ptUnit))
			break;
		ptUnitPrev = ptUnitCurr;
	}
	if (ptUnitCurr && ptUnitCurr->dwId == UnitGetId(ptUnit))
	{
		char szMessage[256];

#line 844
		D2ASSERTMSG(FALSE, DataArraysSprintf(szMessage, "Tried to add a duplicate unit - Type:%d Class:%d Id:%u\n", ptUnit->eType, ptUnit->dwClassId, ptUnit->dwId));
	}
	ptUnit->ptListNext = ptUnitCurr;
	if (ptUnitPrev)
		ptUnitPrev->ptListNext = ptUnit;
	else
		*pptHead = ptUnit;
}

void __fastcall SUnitPlace(UNIT *ptUnit  , int nX, int nY, GAME *ptGame  , GAMEROOM *hRoom, BOOL bNoFlag)
{
	OBJECTSTXT *ptObjTxt;
	GAMEROOM *hPathRoom;
	BYTE bAct;

#line 1013
	D2ASSERT(ptGame);
#line 1017
	D2ASSERT(ptUnit);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	ptUnit->bAct = bAct;
	ptUnit->ptAct = ptGame->ptAct[bAct];
	switch (UnitGetType(ptUnit))
	{
	case UNIT_PLAYER:
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, ptUnit, 0);
		PlayerStartMode(ptGame, ptUnit, nX, nY);
		break;
	case UNIT_MONSTER:
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, ptUnit, 0);
		MonsterStartMode(ptGame, ptUnit, nX, nY, bNoFlag);
		hPathRoom = UnitGetPathRoom(ptUnit);
		if (hPathRoom && hPathRoom->nNumClients)
			MonsterRestartAi(ptGame, ptUnit);
		else
			SUnitReset(ptGame, ptUnit);
		break;
	case UNIT_OBJECT:
		ptObjTxt = ObjTblsGetObject(ptUnit->dwClassId);
		UnitInitPosition(ptUnit, hRoom, nX, nY);
		if (ptObjTxt->HasCollision[ptUnit->dwMode])
			UnitSetCollision(ptUnit, hRoom, nX, nY);
#line 1046
		D2ASSERT(hRoom);
		AddUnitToRoom(ptUnit, hRoom);
		break;
	case UNIT_ITEM:
		if (UnitGetMode(ptUnit) == 3)
		{
			UnitInitPosition(ptUnit, hRoom, nX, nY);
			UnitSetCollision(ptUnit, hRoom, nX, nY);
			if (hRoom)
				UnitRoomAddUnit(ptUnit, hRoom, FALSE);
		}
		break;
	case UNIT_MISSILE:
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, ptUnit, 0);
		break;
	case UNIT_ROOMTILE:
		UnitInitPosition(ptUnit, hRoom, nX, nY);
		UnitSetCollision(ptUnit, hRoom, nX, nY);
#line 1078
		D2ASSERT(hRoom);
		AddUnitToRoom(ptUnit, hRoom);
		break;
	default:
#line 1083
		D2ASSERT(0);
	}
	SUnitListInsert(ptGame, ptUnit);
	if (UnitGetPathRoom(ptUnit))
		UnitRoomAddToChangedList(ptUnit);
	if (!bNoFlag)
		UnitSetRoomChanged(ptUnit, 1);
}

void __fastcall SUnitReplace(GAME *ptGame  , UNIT *hUnit  , GAMEROOM *hRoom, int nX, int nY)
{
	OBJECTSTXT *ptObjTxt;
	GAMEROOM *hPathRoom;
	BYTE bAct;

#line 1104
	D2ASSERT(ptGame);
#line 1105
	D2ASSERT(hUnit);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	hUnit->bAct = bAct;
	hUnit->ptAct = ptGame->ptAct[bAct];
	hUnit->dwFlags &= ~256;
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		PathFreePool(ptGame->pMemPool, hUnit->ptPath);
		hUnit->ptPath = NULL;
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, hUnit, 0);
		PlayerStartMode(ptGame, hUnit, nX, nY);
		if (UnitGetMode(hUnit) == PLRMODE_DEAD || UnitGetMode(hUnit) == PLRMODE_DEATH)
		{
			PathClearCollisionByType(hUnit, 1);
			PathSetCollisionPatternByUnit(hUnit, 5);
			PathSetCollisionMask(hUnit->ptPath, 32768);
		}
		break;
	case UNIT_MONSTER:
		PathFreePool(ptGame->pMemPool, hUnit->ptPath);
		hUnit->ptPath = NULL;
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, hUnit, 0);
		MonsterStartMode(ptGame, hUnit, nX, nY, 0);
		hPathRoom = UnitGetPathRoom(hUnit);
		if (hPathRoom && hPathRoom->nNumClients)
			MonsterRestartAi(ptGame, hUnit);
		else
			SUnitReset(ptGame, hUnit);
		if (MonsterUnitTestFieldC(hUnit))
		{
			PathClearCollisionByType(hUnit, 1);
			PathSetCollisionPatternByUnit(hUnit, 5);
			PathSetCollisionMask(hUnit->ptPath, 32768);
		}
		break;
	case UNIT_OBJECT:
		ptObjTxt = ObjTblsGetObject(hUnit->dwClassId);
		UnitInitPosition(hUnit, hRoom, nX, nY);
		if (ptObjTxt->HasCollision[hUnit->dwMode])
			UnitSetCollision(hUnit, hRoom, nX, nY);
		AddUnitToRoom(hUnit, hRoom);
		break;
	case UNIT_ITEM:
		if (UnitGetMode(hUnit) == 3)
		{
			UnitInitPosition(hUnit, hRoom, nX, nY);
			UnitSetCollision(hUnit, hRoom, nX, nY);
			AddUnitToRoom(hUnit, hRoom);
			hUnit->uTypeData.ptItemData->nRemoveFrame = ITEMSCalcExpireFrame(ptGame, hUnit);
		}
		break;
	case UNIT_MISSILE:
		PathFreePool(ptGame->pMemPool, hUnit->ptPath);
		hUnit->ptPath = NULL;
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, hUnit, 0);
		break;
	case UNIT_ROOMTILE:
		UnitInitPosition(hUnit, hRoom, nX, nY);
		UnitSetCollision(hUnit, hRoom, nX, nY);
		AddUnitToRoom(hUnit, hRoom);
		break;
	default:
#line 1182
		D2FATAL("Illegal unit type");
	}
	if (UnitGetPathRoom(hUnit))
		UnitRoomAddToChangedList(hUnit);
	UnitSetRoomChanged(hUnit, 1);
}

void __fastcall SUnitSetClient(UNIT *hUnit, CLIENT *ptClient)
{
	UNIT *ptUnit = hUnit;

#line 1198
	D2ASSERT(ptUnit);
#line 1199
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	(UnitGetPlrInfo(ptUnit))->ptClient = ptClient;
}

CLIENT *__fastcall SUnitGetClient(UNIT *ptUnit, const char *szFile, int nLine)
{
	if (UnitGetType(ptUnit) == UNIT_PLAYER)
	{
		PLRINFO *ptInfo = UnitGetPlrInfo(ptUnit);
		return ptInfo->ptClient;
	}
	return NULL;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005531e0): LevelSendNearNewUnits is its only user */
void __fastcall ClientUnitEntered(CLIENT *ptClient, UNIT *hUnit);

void __fastcall SUnitSendNewToClient(UNIT *hUnit, CLIENT *ptClient)
{
	if (!UnitGetRoomChanged(hUnit) || UnitReadFlag0(hUnit, UNITFLAG0_SENT))
		return;
	ClientUnitEntered(ptClient, hUnit);
}

void __fastcall SUnitReset(GAME *ptGame  , UNIT *ptUnit  )
{
#line 1257
	D2ASSERT(ptUnit);
	StatsUnitClearFieldEc(ptUnit);
	SUnitMsgFreeQueue(ptUnit);
	ptUnit->dwFlags0 &= ~17;
	UnitSetRoomChanged(ptUnit, 0);
	ptUnit->dwFlags0 &= ~33792;
	ptUnit->dwFlags &= 0xFFDEE7FF;
	StatsUnitClearActiveStates(ptUnit);
	INVENTORYModeResetItems(ptGame, ptUnit);
	if (StatsTestHasOverlay(ptUnit))
		StatsUnitClearHasOverlay(ptUnit);
	if (StatsTestHasOverlay(ptUnit))
		StatsUnitClearHasOverlay(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_PLAYER:
		StatsUnitSetValue(ptUnit, STATS_LASTEXP, -1, 0);
		ptUnit->dwFlags0 &= ~256;
		ArenaUnitClear(ptGame, ptUnit);
		break;
	case UNIT_OBJECT:
		ptUnit->dwFlags0 &= ~256;
		break;
	case UNIT_MONSTER:
		ptUnit->dwFlags0 &= ~256;
		if (UnitReadFlag0(ptUnit, 2048))
		{
			ptUnit->dwFlags0 &= ~2048;
			MonsterSetFlags(ptUnit, 1, FALSE);
		}
		ptUnit->dwFlags &= ~UNITFLAG_TELEPORTED;
		break;
	case UNIT_ITEM:
		ptUnit->dwFlags0 &= ~4096;
		if (UnitGetType(ptUnit) == UNIT_ITEM)
		{
			ITEMSDataSetFlags(ptUnit, 32, 0);
			ITEMSDataSetFlags(ptUnit, 8192, 0);
		}
		break;
	}
}

void __fastcall SUnitSetEvent(UNIT *ptUnit  , WORD wEvent, UNIT *hOther)
{
#line 1320
	D2ASSERT(ptUnit);
	ptUnit->wEvent = wEvent;
	ptUnit->hEventUnit = hOther;
	UnitRoomAddToChangedList(ptUnit);
	ptUnit->dwFlags0 |= 1024;
}

void __fastcall SUnitResetAnim(UNIT *ptUnit  )
{
	BOOL bSequence;

#line 1330
	D2ASSERT(ptUnit);
	ptUnit->bAnimEvent = 0;
	bSequence = FALSE;
	if (UnitGetType(ptUnit) == UNIT_PLAYER && UnitGetMode(ptUnit) == 18)
		bSequence = TRUE;
	if ((UnitGetType(ptUnit) == UNIT_MONSTER && UnitGetMode(ptUnit) == 14) || bSequence)
	{
		if (OverlayTblsGetAnimSequence(ptUnit))
		{
			UnitInitAnimState(ptUnit);
#line 1345
			UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
			return;
		}
	}
	ptUnit->hAnimSequence = NULL;
	ptUnit->nAnimPos = 0;
	if (ptUnit->ptPath)
#line 1353
		UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
	else
		UnitSetAnimRecord(ptUnit, ptUnit->eType, ptUnit->dwClassId, ptUnit->dwMode);
	ptUnit->nAnimLength = ptUnit->ptAnimRecord->dwFrames << 8;
}

UNIT *__fastcall SUnitSpawnPreset(GAME *ptGame  , GAMEROOM *hRoom, int eType, int nClass, int nX, int nY, DWORD dwMode, DWORD dwUnused)
{
	UNIT *hUnit;
	ITEMCREATE tCreate;

	hUnit = NULL;
	switch (eType)
	{
	case UNIT_MONSTER:
		hUnit = MonsterSpawnClass(ptGame, hRoom, nClass, nX, nY, dwMode);
		UnitSetFlag0(hUnit, 50331648);
		return hUnit;
	case UNIT_OBJECT:
		if (nClass > OBJECT_PRESET_INVALID)
		{
			hUnit = ObjectPresetCreate(ptGame, hRoom, nClass, nX, nY, dwMode);
			UnitSetFlag0(hUnit, 50331648);
			return hUnit;
		}
		if (nClass == OBJECT_PRESET_INVALID)
		{
			ErrorManagerLog(" could not place object due to invalid preset data\n");
			return NULL;
		}
	default:
		hUnit = SUnitCreate(eType, nClass, nX, nY, ptGame, hRoom, 1, dwMode, 0);
		if (eType == UNIT_ITEM)
		{
			if (hUnit == NULL)
				return hUnit;
			memset(&tCreate, 0, sizeof(ITEMCREATE));
			tCreate.dwQuality = 2;
			tCreate.nLevel = DungeonRoomGetLevelId(hRoom);
			if (!ITEMSInitStats(ptGame, &hUnit, &tCreate, TRUE))
			{
				SUnitFree(ptGame, hUnit);
				return NULL;
			}
		}
		break;
	}
	UnitSetFlag0(hUnit, 50331648);
	return hUnit;
}

void __fastcall SUnitSpawnRoomPreset(GAME *ptGame, GAMEROOM *hRoom, PRESETUNIT *ptPreset)
{
	GAMERECT atRects[2];
	UNIT *hUnit;
	PRESETFILELIST **pPathCell;
	int nX;
	int nY;

	DungeonRoomCopyRects(hRoom, atRects);
	nX = ptPreset->nX + atRects[0].nX;
	nY = ptPreset->nY + atRects[0].nY;
	hUnit = SUnitSpawnPreset(ptGame, hRoom, ptPreset->nUnitType, ptPreset->nClassId, nX, nY, ptPreset->nMode, 0);
	if (hUnit == NULL)
		return;
	if (ptPreset->nUnitType == UNIT_MONSTER)
	{
		PRESETFILELIST **ppPath = &ptPreset->ptPath;
		pPathCell = AiGetCell(hUnit);
		if (*ppPath)
			PresetInfoDetachFirstDword(ppPath, pPathCell);
	}
	else if (ptPreset->nUnitType == UNIT_OBJECT)
		QuestsObjectPreset(ptGame, hUnit, ptPreset->ptPath);
}

void __fastcall SUnitSpawnRoomPresets(GAME *ptGame  , GAMEROOM *hRoom)
{
	PRESETUNIT *ptFirst;
	PRESETUNIT *ptPreset;

	if (ptGame == NULL)
		return;
	ptFirst = DungeonRoomGetPresetUnits(hRoom);
	for (ptPreset = ptFirst; ptPreset; ptPreset = ptPreset->ptNext)
	{
		if (ptPreset->nUnitType == UNIT_MONSTER || (ptPreset->dwFlags & 1))
			continue;
		SUnitSpawnRoomPreset(ptGame, hRoom, ptPreset);
	}
	for (ptPreset = ptFirst; ptPreset; ptPreset = ptPreset->ptNext)
	{
		if (ptPreset->nUnitType != UNIT_MONSTER || (ptPreset->dwFlags & 1))
			continue;
		SUnitSpawnRoomPreset(ptGame, hRoom, ptPreset);
	}
}

void __fastcall SUnitUpdateTarget(GAME *ptGame  , UNIT *hUnit  )
{
	void *hPath;
	DWORD dwTargetType;
	DWORD dwTargetId;
	UNIT *hTarget;

#line 1597
	D2ASSERT(hUnit);
#line 1598
	D2ASSERT(ptGame);
	hPath = hUnit->ptPath;
#line 1601
	D2ASSERT(hPath);
	if (!PathGetTarget(hPath))
		return;
	PathGetTargetSnapshot(hPath, &dwTargetType, &dwTargetId);
	hTarget = SUnitFind(ptGame, dwTargetType, dwTargetId);
	if (hTarget != PathGetTarget(hPath))
		PathSetTarget(hPath, 0);
	if (UnitGetType(hTarget) == UNIT_ITEM && (UnitGetMode(hTarget) == 2 || UnitGetMode(hTarget) == 1))
		PathSetTarget(hPath, 0);
}

UNIT *__stdcall SUnitGetTarget(GAME *ptGame  , UNIT *hUnit  )
{
	UNIT *hTarget;

	SUnitUpdateTarget(ptGame, hUnit);
	hTarget = PathGetTarget(hUnit->ptPath);
	return hTarget == hUnit ? NULL : hTarget;
}

int __fastcall SUnitStepAnim(GAME *ptGame  , UNIT *hUnit  )
{
	int nRet;

#line 1643
	D2ASSERT(ptGame);
	SUnitUpdateTarget(ptGame, hUnit);
	nRet = StepUnitWalk(hUnit, 1024) ? 1 : 2;
	if (UnitGetRoomChanged(hUnit))
		SUnitUpdateClients(ptGame, hUnit, NULL);
	return nRet;
}

void __fastcall SUnitSetMode(GAME *ptGame  , UNIT *hUnit  , DWORD dwMode)
{
	SUnitDmgFreeHeld(ptGame, hUnit);
	UnitSetMode(hUnit, dwMode);
}

void __fastcall SUnitLinkPortals(UNIT *ptFirst  , UNIT *ptSecond )
{
	GAMERECT atRects[2];
	GAMEROOM *hRoom;

#line 1680
	D2ASSERT(ptFirst);
#line 1682
	D2ASSERT(ptSecond);
	ptFirst->uTypeData.ptObjectData->nLinkedX = UnitReadX(ptSecond);
	ptFirst->uTypeData.ptObjectData->nLinkedY = UnitReadY(ptSecond);
	ptSecond->uTypeData.ptObjectData->nLinkedX = UnitReadX(ptFirst);
	ptSecond->uTypeData.ptObjectData->nLinkedY = UnitReadY(ptFirst);
	hRoom = UnitGetPathRoom(ptSecond);
	if (hRoom)
	{
		DungeonRoomCopyRects(hRoom, atRects);
		ptFirst->uTypeData.ptObjectData->nTargetX = atRects[1].nX;
		ptFirst->uTypeData.ptObjectData->nTargetY = atRects[1].nY;
	}
	hRoom = UnitGetPathRoom(ptFirst);
	if (hRoom)
	{
		DungeonRoomCopyRects(hRoom, atRects);
		ptSecond->uTypeData.ptObjectData->nTargetX = atRects[1].nX;
		ptSecond->uTypeData.ptObjectData->nTargetY = atRects[1].nY;
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005536e0) */
void __fastcall SUnitSetPortalTarget(UNIT *ptPortal, GAMEROOM *hRoom, int nX, int nY)
{
	GAMERECT atRects[2];

	ptPortal->uTypeData.ptObjectData->nLinkedX = nX;
	ptPortal->uTypeData.ptObjectData->nLinkedY = nY;
	DungeonRoomCopyRects(hRoom, atRects);
	ptPortal->uTypeData.ptObjectData->nTargetX = atRects[1].nX;
	ptPortal->uTypeData.ptObjectData->nTargetY = atRects[1].nY;
}

UNIT *__fastcall SUnitGetPortalTarget(GAME *ptGame  , UNIT *ptPortal )
{
	DWORD dwAct;
	int nX;
	int nY;
	BYTE bLevel;
	GAMEROOM *hRoom;

#line 1735
	D2ASSERT(ptPortal);
	bLevel = ptPortal->uTypeData.ptObjectData->bKind;
	dwAct = DrlgGetActNum(bLevel);
	nX = ptPortal->uTypeData.ptObjectData->nTargetX;
	nY = ptPortal->uTypeData.ptObjectData->nTargetY;
	if (!DungeonActFindRoomByPoint(ptGame->ptAct[dwAct], nX, nY))
	{
		hRoom = DungeonActGetLevelRoom(ptGame->ptAct[dwAct], nX, nY);
		if (hRoom)
			GameRespawnRoom(ptGame, hRoom);
	}
	return SUnitFind(ptGame, ptPortal->dwLinkedUnitType, ptPortal->dwLinkedUnitId);
}

UNIT *__fastcall SUnitIterate(GAME *ptGame  , DWORD eType, void *pArg, PFNSUNITITERATE pfnIterate  )
{
	UNIT **pptList;
	UNIT *ptUnit;
	int i;

#line 1775
	D2ASSERT(ptGame);
#line 1776
	D2ASSERT(pfnIterate);
	if (eType == UNIT_PLAYER)
		pptList = ptGame->pUnitList[UNIT_PLAYER];
	else if (eType == UNIT_MONSTER)
		pptList = ptGame->pUnitList[UNIT_MONSTER];
	else
		return NULL;
#line 1796
	D2ASSERTCODE(pfnIterate);
	for (i = 0; i < NUM_UNITBUCKETS; pptList++, i++)
	{
		for (ptUnit = *pptList; ptUnit; ptUnit = SUnitGetNextInList(ptUnit))
		{
			if (!StatsGetState(ptUnit, STATE_PLAYERBODY) && pfnIterate(ptGame, ptUnit, pArg) == 1)
				return ptUnit;
		}
	}
	return NULL;
}

void __fastcall SUnitForEachPlayer(GAME *ptGame  , PFNSUNITCALLBACK pfnIterate , void *pArg)
{
	UNIT *ptUnit;
	UNIT **pptList;
	int i;

	pptList = ptGame->pUnitList[UNIT_PLAYER];
#line 1827
	D2ASSERT(ptGame && pfnIterate);
	for (i = 0; i < NUM_UNITBUCKETS; pptList++, i++)
	{
		for (ptUnit = *pptList; ptUnit; ptUnit = SUnitGetNextInList(ptUnit))
		{
			if (!StatsGetState(ptUnit, STATE_PLAYERBODY))
				pfnIterate(ptGame, ptUnit, pArg);
		}
	}
}

void __fastcall UnitSetEventList(UNIT *ptUnit  , struct EVENT *ptEvents)
{
	if (ptUnit)
		ptUnit->hUnitEvents = ptEvents;
}

struct EVENT *__fastcall UnitGetEventList(UNIT *ptUnit  )
{
	return ptUnit == NULL ? NULL : ptUnit->hUnitEvents;
}

void __fastcall SUnitClearModeEvents(GAME *ptGame  , UNIT *hUnit  )
{
	EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
	EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
}

void __fastcall SUnitScheduleModeEvents(GAME *ptGame  , UNIT *hUnit  )
{
	struct UNITANIMREC *ptAnimRec;
	int nEventFrame;
	int nPos;
	int nLast;
	int nAnimRate;
	int nAnimLength;
	int nAnimFrame;
	int nHits;
	DWORD dwEvent;

	nEventFrame = ptGame->nFrame;
	nPos = UnitGetWClassModeValue(hUnit) << 8;
	if (hUnit->hAnimSequence)
	{
		nAnimRate = hUnit->nSeqRate;
		nAnimLength = hUnit->nSeqLength;
	}
	else
	{
		nAnimRate = hUnit->nAnimRate;
		nAnimLength = hUnit->nAnimLength;
	}
	if (!nAnimRate)
	{
		EventAdd(ptGame, hUnit, EVENT_MODEEND, ptGame->nFrame + 1, 0, 0);
		return;
	}
	ptAnimRec = hUnit->ptAnimRecord;
	nHits = 0;
	nAnimFrame = nPos >> 8;
	while (nPos + nAnimRate < nAnimLength)
	{
		nEventFrame++;
		nPos += nAnimRate;
		for (nLast = nPos >> 8; nAnimFrame <= nLast && nAnimFrame < 144; nAnimFrame++)
		{
			if (hUnit->hAnimSequence)
				TokTblsGetFrameClass(hUnit->hAnimSequence, nAnimFrame << 8, &dwEvent);
			else
				dwEvent = ptAnimRec->abFrameEvents[nAnimFrame];
			if (dwEvent)
			{
				switch (dwEvent)
				{
				case 1:
				case 2:
				case 4:
					EventAdd(ptGame, hUnit, EVENT_MODEFRAME, nEventFrame, dwEvent, nHits);
					nHits++;
					break;
				case 3:
					EventAdd(ptGame, hUnit, EVENT_MODEFRAME, nEventFrame, dwEvent, 0);
					break;
				}
			}
		}
	}
	if (nEventFrame == ptGame->nFrame)
		nEventFrame++;
	nEventFrame++;
	EventAdd(ptGame, hUnit, EVENT_MODEEND, nEventFrame, 0, 0);
	hUnit->nAnimPos = ptGame->nFrame << 8;
}

void __fastcall SUnitRewindModeEvents(GAME *ptGame, UNIT *hUnit, int nPercent)
{
	int nFrame;
	int nStart;
	struct UNITANIMREC *ptAnimRec;
	int nPos;
	int nAnimRate;
	int nAnimLength;
	int nAnimFrame;
	int nEvent;
	int nLast;

	EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
	EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
	nFrame = ptGame->nFrame;
	nStart = (nFrame - (hUnit->nAnimPos >> 8)) * (100 - nPercent) / 100;
	hUnit->nAnimPos = (nFrame - nStart) << 8;
	if (hUnit->hAnimSequence)
	{
		nAnimRate = hUnit->nSeqRate;
		nAnimLength = hUnit->nSeqLength;
	}
	else
	{
		nAnimRate = hUnit->nAnimRate;
		nAnimLength = hUnit->nAnimLength;
	}
	if (!nAnimRate)
	{
		EventAdd(ptGame, hUnit, EVENT_MODEEND, ptGame->nFrame + 1, 0, 0);
		return;
	}
	ptAnimRec = hUnit->ptAnimRecord;
	nAnimFrame = nStart - 1;
	nPos = nStart << 8;
	while (nPos + nAnimRate < nAnimLength)
	{
		nFrame++;
		nPos += nAnimRate;
		for (nLast = nPos >> 8; nAnimFrame <= nLast; nAnimFrame++)
		{
			if (hUnit->hAnimSequence)
				TokTblsGetFrameClass(hUnit->hAnimSequence, nAnimFrame << 8, (DWORD *)&nEvent);
			else
				nEvent = ptAnimRec->abFrameEvents[nAnimFrame];
			if (nEvent > 0 && nEvent <= 4)
				EventAdd(ptGame, hUnit, EVENT_MODEFRAME, nFrame, nEvent, 0);
		}
	}
	if (nFrame == ptGame->nFrame)
		nFrame++;
	nFrame++;
	EventAdd(ptGame, hUnit, EVENT_MODEEND, nFrame, 0, 0);
}

void __fastcall SUnitDelayModeEvents(GAME *ptGame, UNIT *hUnit, int nFrames)
{
	int nFrame;
	int nStart;
	struct UNITANIMREC *ptAnimRec;
	int nPos;
	int nAnimRate;
	int nAnimLength;
	int nAnimFrame;
	int nEvent;
	int nLast;

	if (nFrames <= 0)
		return;
	EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
	EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
	nFrame = ptGame->nFrame;
	nStart = nFrame - (hUnit->nAnimPos >> 8) - nFrames;
	hUnit->nAnimPos = (nFrame - nStart) << 8;
	if (hUnit->hAnimSequence)
	{
		nAnimRate = hUnit->nSeqRate;
		nAnimLength = hUnit->nSeqLength;
	}
	else
	{
		nAnimRate = hUnit->nAnimRate;
		nAnimLength = hUnit->nAnimLength;
	}
	if (!nAnimRate)
	{
		EventAdd(ptGame, hUnit, EVENT_MODEEND, ptGame->nFrame + 1, 0, 0);
		return;
	}
	ptAnimRec = hUnit->ptAnimRecord;
	nAnimFrame = nStart - 1;
	nPos = nStart << 8;
	while (nPos + nAnimRate < nAnimLength)
	{
		nFrame++;
		nPos += nAnimRate;
		for (nLast = nPos >> 8; nAnimFrame <= nLast; nAnimFrame++)
		{
			if (hUnit->hAnimSequence)
				TokTblsGetFrameClass(hUnit->hAnimSequence, nAnimFrame << 8, (DWORD *)&nEvent);
			else
				nEvent = ptAnimRec->abFrameEvents[nAnimFrame];
			if (nEvent > 0 && nEvent <= 4)
				EventAdd(ptGame, hUnit, EVENT_MODEFRAME, nFrame, nEvent, 0);
		}
	}
	if (nFrame == ptGame->nFrame)
		nFrame++;
	nFrame++;
	EventAdd(ptGame, hUnit, EVENT_MODEEND, nFrame, 0, 0);
}

void __fastcall SUnitSetModeFrame(GAME *ptGame, UNIT *hUnit, int nStart)
{
	int nFrame;
	struct UNITANIMREC *ptAnimRec;
	int nPos;
	int nAnimRate;
	int nAnimLength;
	int nAnimFrame;
	int nEvent;
	int nLast;

	EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
	EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
	nFrame = ptGame->nFrame;
	hUnit->nAnimPos = (nFrame - nStart) << 8;
	if (hUnit->hAnimSequence)
	{
		nAnimRate = hUnit->nSeqRate;
		nAnimLength = hUnit->nSeqLength;
	}
	else
	{
		nAnimRate = hUnit->nAnimRate;
		nAnimLength = hUnit->nAnimLength;
	}
	if (!nAnimRate)
	{
		EventAdd(ptGame, hUnit, EVENT_MODEEND, ptGame->nFrame + 1, 0, 0);
		return;
	}
	ptAnimRec = hUnit->ptAnimRecord;
	nAnimFrame = nStart - 1;
	nPos = nStart << 8;
	while (nPos + nAnimRate < nAnimLength)
	{
		nFrame++;
		nPos += nAnimRate;
		for (nLast = nPos >> 8; nAnimFrame <= nLast; nAnimFrame++)
		{
			if (hUnit->hAnimSequence)
				TokTblsGetFrameClass(hUnit->hAnimSequence, nAnimFrame << 8, (DWORD *)&nEvent);
			else
				nEvent = ptAnimRec->abFrameEvents[nAnimFrame];
			if (nEvent > 0 && nEvent <= 4)
				EventAdd(ptGame, hUnit, EVENT_MODEFRAME, nFrame, nEvent, 0);
		}
	}
	if (nFrame == ptGame->nFrame)
		nFrame++;
	nFrame++;
	EventAdd(ptGame, hUnit, EVENT_MODEEND, nFrame, 0, 0);
}

void __fastcall SUnitSetStandingEvent(GAME *ptGame  , UNIT *hUnit  )
{
	EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
	EventAddPersistent(ptGame, hUnit, EVENT_MODEFRAME, 0, 0);
}

void __fastcall SUnitGetInfo(UNIT *ptUnit  , GAMEUNITINFO *ptInfo  )
{
	PLRINFO *ptPlrInfo;

#line 2279
	D2ASSERT(ptInfo);
#line 2280
	D2ASSERT(ptUnit);
	if (UnitGetType(ptUnit) == UNIT_PLAYER && (ptPlrInfo = UnitGetPlrInfo(ptUnit)) != NULL)
		strcpy(ptInfo->szDesc, ptPlrInfo->szName);
	else
		ptInfo->szDesc[0] = 0;
	ptInfo->eType = ptUnit->eType;
	ptInfo->dwClassId = ptUnit->dwClassId;
	ptInfo->dwUnitId = ptUnit->dwId;
	ptInfo->dwMode = ptUnit->dwMode;
	ptInfo->dwX = UnitReadX(ptUnit);
	ptInfo->dwY = UnitReadY(ptUnit);
	ptInfo->dwLinkedUnitType = ptUnit->dwLinkedUnitType;
	ptInfo->dwLinkedUnitId = ptUnit->dwLinkedUnitId;
}

UNIT *__fastcall SUnitGetInteractUnit(GAME *ptGame  , UNIT *hUnit  )
{
	if (!hUnit->bInteract)
		return NULL;
	return SUnitFind(ptGame, hUnit->dwInteractType, hUnit->dwInteractId);
}

static __inline void SUnitFreeItem(GAME *ptGame, UNIT *hItem)
{
	if ((int)UnitGetType(hItem) < NUM_UNITTYPE)
		SUnitFree(ptGame, hItem);
}

void __fastcall SUnitFreeInventory(GAME *ptGame  , UNIT *hUnit  )
{
	void *hInventory;
	void *hNode;
	void *hNext;
	UNIT *hItem;
	UNIT *hRemovedItem;
	BYTE bPage;
	int nRecord;
	int nSlot;

#line 2323
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = INVENTORYNodeGetNext(hNode);
		hItem = INVENTORYNodeGetKeyA(hNode);
#line 2342
		D2ASSERT(hItem);
		if (UnitGetType(hItem) == UNIT_ITEM)
		{
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
			if (INVENTORYNodeGetCategory(hNode) == INVNODE_EQUIPPED)
			{
				nSlot = INVENTORYFindSlotIndex(hInventory, hItem);
				INVENTORYClearLocSlot(hInventory, nSlot);
			}
			else if (ITEMSTestCharmActive(hItem, hUnit))
			{
				bPage = ITEMSDataGetPage(hItem);
				nRecord = UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);
#line 2368
				INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitReadX(hItem), UnitReadY(hItem), nRecord, 0, bPage);
			}
		}
		hRemovedItem = INVENTORYRemoveItem(hInventory, hItem);
#line 2372
		D2ASSERT(hRemovedItem);
		SUnitFreeItem(ptGame, hItem);
	}
	hItem = INVENTORYGetCursorItem(hInventory);
	if (hItem)
		SUnitFreeItem(ptGame, hItem);
}

GAME *__fastcall SUnitGetGame(UNIT *hUnit  )
{
#line 2404
	D2ASSERT(hUnit);
	return hUnit->ptGame;
}

void __fastcall SUnitSetPetId(UNIT *hUnit  , DWORD dwValue)
{
#line 2413
	D2ASSERT(hUnit);
	hUnit->uTypeData.ptPlrInfo->dwPetId = dwValue;
}

DWORD __fastcall SUnitGetPetId(UNIT *hUnit  )
{
#line 2423
	D2ASSERT(hUnit);
	return hUnit->uTypeData.ptPlrInfo->dwPetId;
}

void __fastcall SUnitSetObjectFlags(UNIT *hUnit  , BYTE bValue)
{
#line 2434
	D2ASSERT(hUnit);
	hUnit->bObjectFlags = bValue;
}

BYTE __fastcall SUnitGetObjectFlags(UNIT *hUnit  )
{
#line 2443
	D2ASSERT(hUnit);
	return hUnit->bObjectFlags;
}

BOOL __stdcall SUnitGetInteract(UNIT *hUnit  , DWORD *pdwType, DWORD *pdwUnitId)
{
	*pdwUnitId = hUnit->dwInteractId;
	*pdwType = hUnit->dwInteractType;
	return hUnit->bInteract;
}

void __stdcall SUnitSetInteract(UNIT *hUnit  , DWORD dwType, DWORD dwUnitId)
{
	char szMessage[80];
	PLRINFO *ptPlrInfo;

	if (hUnit->bInteract)
	{
		if (UnitGetType(hUnit) == UNIT_PLAYER && (ptPlrInfo = UnitGetPlrInfo(hUnit)) != NULL)
			sprintf(szMessage, "Player %s attempted to operate while busy\n", ptPlrInfo->szName);
		return;
	}
	hUnit->dwInteractId = dwUnitId;
	hUnit->dwInteractType = dwType;
	hUnit->bInteract = 1;
}

UNIT *__stdcall SUnitResetInteract(UNIT *hUnit  )
{
	hUnit->dwInteractId = -1;
	hUnit->dwInteractType = NUM_UNITTYPE;
	hUnit->bInteract = 0;
	return hUnit;
}

BOOL __fastcall SUnitIsDead(UNIT *hUnit  )
{
	if (hUnit == NULL)
		return TRUE;
	if (UnitReadFlag0(hUnit, UNITFLAG_TELEPORTED))
		return TRUE;
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		if (UnitGetMode(hUnit) && UnitGetMode(hUnit) != PLRMODE_DEAD)
			return FALSE;
		return TRUE;
	case UNIT_MONSTER:
		if (UnitGetMode(hUnit) && UnitGetMode(hUnit) != MONMODE_DEAD)
			return FALSE;
		return TRUE;
	}
	return TRUE;
}

__inline BOOL SUnitTestHostile(UNIT *hUnit, UNIT *hOther)
{
	return PlayerListTestFlag(hUnit, hOther, PLAYERLIST_HOSTILE);
}

BOOL __fastcall SUnitIsHostile(GAME *ptGame  , UNIT *hUnit , UNIT *hOther)
{
	UNIT *hOwner;

	if (hUnit)
	{
		if (UnitGetType(hUnit) == UNIT_MONSTER)
		{
			hOwner = AiGetOwner(hUnit);
			if (hOwner)
				hUnit = hOwner;
		}
		else if (UnitGetType(hUnit) == UNIT_MISSILE)
		{
			hOwner = SUnitGetOwner(ptGame, hUnit);
			if (hOwner)
				hUnit = hOwner;
		}
	}
	while (UnitGetType(hOther) == UNIT_MONSTER)
	{
		hOwner = AiGetOwner(hOther);
		if (hOwner == NULL || hOwner == hOther)
			break;
		hOther = hOwner;
	}
	if (hUnit == hOther)
		return FALSE;
	if (UnitGetType(hUnit) == UNIT_PLAYER && UnitGetType(hOther) == UNIT_PLAYER)
		return SUnitTestHostile(hUnit, hOther);
	return !StatsUnitsTestSameAlignment(hUnit, hOther);
}

BOOL __fastcall SUnitIsTargetPet(GAME *ptGame  , UNIT *hUnit , UNIT *hOther, int nSkill)
{
	SKILLSTXT *ptSkill;
	DWORD dwOwnerId;
	DWORD dwOwnerType;

	if (hUnit == NULL || hOther == NULL)
		return FALSE;
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hOther) != UNIT_MONSTER)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || !(ptSkill->abFlags[SKILLSTXT_FLAG_TargetPet >> 3] & gdwBitMasks[SKILLSTXT_FLAG_TargetPet & 7]))
		return FALSE;
	AiGetOwnerId(hOther, &dwOwnerId, &dwOwnerType);
	if (dwOwnerType != UNIT_PLAYER || dwOwnerId != UnitGetId(hUnit))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SUnitIsTargetAlly(GAME *ptGame  , UNIT *hUnit , UNIT *hOther, int nSkill)
{
	SKILLSTXT *ptSkill;
	DWORD dwType;
	DWORD dwUnitId;
	WORD wParty;

	if (hUnit == NULL || hOther == NULL || UnitGetType(hUnit) != UNIT_PLAYER)
		return FALSE;
	dwType = UnitGetType(hOther);
	if (dwType != UNIT_PLAYER && dwType != UNIT_MONSTER)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || !(ptSkill->abFlags[SKILLSTXT_FLAG_TargetAlly >> 3] & gdwBitMasks[SKILLSTXT_FLAG_TargetAlly & 7]))
		return FALSE;
	dwUnitId = UnitGetId(hOther);
	if (dwType == UNIT_MONSTER)
	{
		AiGetOwnerId(hOther, &dwUnitId, &dwType);
		if (dwUnitId == -1 || dwType != UNIT_PLAYER)
			return FALSE;
	}
	wParty = SUnitGetParty(hUnit);
	if (wParty == PARTY_NONE)
		return FALSE;
	hOther = SUnitFind(ptGame, dwType, dwUnitId);
	if (hOther == NULL)
		return FALSE;
	return wParty == SUnitGetParty(hOther);
}

BOOL __fastcall SUnitIsAlly(GAME *ptGame  , UNIT *hUnit , UNIT *hOther)
{
	UNIT *hOwner;
	DWORD wParty;
	DWORD wOtherParty;

	if (UnitGetType(hUnit) == UNIT_MONSTER && (hOwner = AiGetOwner(hUnit)) != NULL)
		hUnit = hOwner;
	if (UnitGetType(hOther) == UNIT_MONSTER && (hOwner = AiGetOwner(hOther)) != NULL)
		hOther = hOwner;
	if (hUnit == hOther)
		return TRUE;
	if (UnitGetType(hUnit) == UNIT_PLAYER && UnitGetType(hOther) == UNIT_PLAYER)
	{
		wParty = SUnitGetParty(hUnit);
		wOtherParty = SUnitGetParty(hOther);
		return wParty == wOtherParty && wOtherParty != PARTY_NONE;
	}
	return StatsUnitsTestSameAlignment(hUnit, hOther);
}

void __fastcall SUnitSetAlignment(UNIT *hUnit  , BYTE bAlignNew, BOOL fRegion)
{
	void *hList;
	int eAlignOld;
	int eAlignNew  ;
	GAMEROOM *hRoom;

	eAlignNew = bAlignNew;
	eAlignOld = ALIGNMENT_UNSET;
	if (hUnit == NULL)
		return;
#line 2797
	D2ASSERT(eAlignNew < NUM_ALIGNMENT);
	if (UnitGetClass(hUnit) != MONSTER_HYDRA && UnitGetClass(hUnit) != MONSTER_HYDRA2 && UnitGetClass(hUnit) != MONSTER_HYDRA3 && eAlignNew == ALIGNMENT_BAD && UnitReadFlag0(hUnit, UNIT_MASK_PET))
		return;
	hList = StatsFindListByState(hUnit, STATE_ALIGNMENT);
	if (hList == NULL)
	{
		hList = StatsAllocList(hUnit != NULL ? hUnit->pMemPool : NULL, 0, 0, hUnit->eType, UnitGetId(hUnit));
#line 2815
		D2WARN(hList);
		if (hList)
		{
			StatsSetListState(hList, STATE_ALIGNMENT);
			StatsUnitLinkList(hUnit, hList, TRUE);
			StatsUnitSetActiveStateBit(hUnit, STATE_ALIGNMENT, TRUE);
		}
	}
	else
		eAlignOld = StatsListGetValueA(hList, STATS_ALIGNMENT, 0);
	StatsListSetValueB(hList, STATS_ALIGNMENT, eAlignNew, 0);
	StatsUnitSetActiveStateValue(hUnit, STATE_ALIGNMENT, TRUE);
	if (UnitGetType(hUnit) != UNIT_MONSTER || hUnit->ptGame == NULL)
		return;
	if (fRegion)
		MonsterRegionModeChange(hUnit->ptGame->aptMonRegions, hUnit, eAlignOld, eAlignNew);
	if (eAlignOld == eAlignNew)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	if (eAlignNew == ALIGNMENT_GOOD)
		DungeonRoomIncPlayerUnits(hRoom);
	else if (eAlignOld == ALIGNMENT_GOOD)
		DungeonRoomDecPlayerUnits(hRoom);
	if (!MonsterUnitTestFieldC(hUnit))
		PathResetCollisionPattern(hUnit);
}

void __fastcall SUnitSetStateEndLinked(UNIT *hUnit  , BOOL bSet)
{
	DAMAGE tDamage;
	GAME *ptGame;
	UNIT *hOwner;

	StatsUnitSetActiveStateBit(hUnit, STATE_UNINTERRUPTABLE, bSet);
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return;
	if (!bSet && StatsGetState(hUnit, STATE_DEATH_DELAY))
	{
		StatsUnitSetActiveStateBit(hUnit, STATE_DEATH_DELAY, bSet);
		hOwner = SUnitGetLastAttacker(ptGame, hUnit);
		if (hOwner)
		{
			memset(&tDamage, 0, sizeof(DAMAGE));
			tDamage.wFlags |= 2;
			SUnitDmgReact(ptGame, hOwner, hUnit, &tDamage);
		}
		else
			SUnitDmgKill(ptGame, hUnit, NULL, 1);
	}
	if (UnitGetType(hUnit) == UNIT_MONSTER)
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
}

BOOL __fastcall SUnitForgetWarpPoint(GAME *ptGame, UNIT *hUnit, BYTE eEventType, DWORD dwArg1, DWORD dwArg2)
{
	PLRINFO *ptInfo;

	if (hUnit == NULL || UnitGetType(hUnit) != UNIT_PLAYER)
		return FALSE;
	ptInfo = UnitGetPlrInfo(hUnit);
	if (ptInfo == NULL)
		return FALSE;
	ptInfo->tWarp.nX = 0;
	ptInfo->tWarp.nY = 0;
	EventRemoveByFunction(ptGame, hUnit, EVENT_WARP_POINT, SUnitForgetWarpPoint);
	return TRUE;
}

BOOL __fastcall SUnitMoveToRoom(GAME *ptGame  , UNIT *hUnit , GAMEROOM *hRoom, int nX, int nY, BOOL bExact, BOOL bTeleported)
{
	GAMEROOM *hUnitRoom;
	void *hPath;
	GAMECOORD tPoint;
	GAMERECT atRects[2];
	CLIENT *ptClient;
	PLRINFO *ptInfo;
	BYTE bTrail;

#line 2908
	D2ASSERT(hUnit);
	hUnitRoom = UnitGetPathRoom(hUnit);
	hPath = hUnit->ptPath;
#line 2912
	D2ASSERT(hPath);
	tPoint.dwX = nX;
	tPoint.dwY = nY;
	if (hRoom == NULL)
	{
		hRoom = RoomFindAt(hUnitRoom, tPoint.dwX, tPoint.dwY);
		if (hRoom == NULL)
			return FALSE;
	}
	if (!bExact)
		hRoom = CollisnFindSpawnPointNear(hRoom, &tPoint, UnitGetSizeX(hUnit), 7177, 0);
	if (hRoom == NULL)
		return FALSE;
	if (!StepTeleportUnit(hPath, hUnit, hRoom, tPoint.dwX, tPoint.dwY))
		return FALSE;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
		DungeonRoomCopyRects(hRoom, atRects);
		SCmdSendRoom(ptClient, DungeonRoomGetLevelId(hRoom), (WORD)atRects[1].nX, (WORD)atRects[1].nY);
		if (bTeleported)
		{
			UnitRoomAddToChangedList(hUnit);
			hUnit->dwFlags |= UNITFLAG_CHANGELEVEL;
		}
		else
		{
			UnitRoomAddToChangedList(hUnit);
			hUnit->dwFlags |= UNITFLAG_TELEPORTED;
		}
		SUnitUpdateClients(ptGame, hUnit, NULL);
		ptInfo = UnitGetPlrInfo(hUnit);
		bTrail = ptInfo->bTrail;
		ptInfo->tWarp.nX = tPoint.dwX;
		ptInfo->tWarp.nY = tPoint.dwY;
		ptInfo->dwTrailTick = GetTickCount();
		ptInfo->atTrail[bTrail].nX = tPoint.dwX;
		ptInfo->atTrail[bTrail].nY = tPoint.dwY;
		ptInfo->bTrail++;
		if (ptInfo->bTrail >= PLR_TRAIL_POINTS)
			ptInfo->bTrail = 0;
		EventAddFunction(ptGame, hUnit, EVENT_WARP_POINT, ptGame->nFrame + 50, SUnitForgetWarpPoint, 0, 0);
		PlayerPetsWarp(ptGame, hUnit, tPoint.dwX, tPoint.dwY);
		return TRUE;
	}
	if (bTeleported)
	{
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags |= UNITFLAG_CHANGELEVEL;
	}
	else
	{
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags |= UNITFLAG_TELEPORTED;
	}
	SUnitUpdateClients(ptGame, hUnit, NULL);
	return TRUE;
}

WORD __fastcall SUnitGetParty(UNIT *hUnit  )
{
	if (hUnit && hUnit->ptGame && UnitGetType(hUnit) == UNIT_PLAYER)
		return PartyGetId(hUnit->ptGame, hUnit);
	return PARTY_NONE;
}

static void SUnitLeaveRoom(GAME *ptGame, UNIT *ptUnit)
{
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		SUnitDropInteract(ptGame, ptUnit);
	case UNIT_MONSTER:
		PathClearIfExists(ptUnit);
		break;
	case UNIT_OBJECT:
		PathClearIfExists(ptUnit);
		break;
	case UNIT_MISSILE:
		PathClearIfExists(ptUnit);
		break;
	}
	UnitRoomRemoveUnit(ptUnit);
}

BOOL __fastcall SUnitDmgSetFlag(DAMAGE *ptDamage, DWORD dwFlag)
{
	if (ptDamage->dwHitClass & 240)
		return FALSE;
	ptDamage->dwHitClass |= dwFlag;
	return TRUE;
}
