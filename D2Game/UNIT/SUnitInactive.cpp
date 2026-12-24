/* The statement logic of SUnitInactiveRemoveMonster, SUnitInactiveRestoreRoom, SUnitInactiveSave, SUnitInactiveSaveMonster and SUnitInactiveSaveItem follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\UNIT\\SUnitInactive.cpp"
#include "../D2game.h"
#include "../MONSTER/Monster.h"
#include "../AI/AiThink.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/Objects.h"
#include "../PLAYER/PlayerPets.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a4q2.h"
#include "SUnit.h"
#include "../AI/AiGeneral.h"
#include "SUnitInactive.h"
#include "../MONSTER/MonsterRead.h"
#include "../ITEMS/ItemMode.h"
#include "../MONSTER/MonsterSpawn.h"

static void __fastcall SUnitInactiveRestoreAi(GAME *ptGame, UNIT *hUnit, INACTIVEMONSTER *ptRecord);

#define TARGET_LISTNO_MAX_REGULAR	8
#define TARGET_LISTNO_NULL		11
#define TARGET_LISTNO_9			9
#define UnitGetTargetListNo(hUnit)	((hUnit)->nTargetListNo)

#define MAXIMUM_ATTACHED_ITEMS	4
#define NUM_UNIQUEMODS			9

#define IM_UNIQUE				1
#define IM_FIELD0C				2
#define IM_DEAD					4
#define IM_AIFLAG1				8
#define IM_AIFLAG2				16
#define IM_MINION				32
#define IM_NOCOUNT				64
#define IM_ALIGN1				128
#define IM_ALIGN2				256
#define IM_ALIGN0				512
#define IM_INLIST				1024
#define IM_SUPER				2048

#define UNITFLAG0_RESPAWNED		50331648
#define UNIT_MASK_PET			0x80000000

#define SUPERUNIQUE_6			6
#define AISTATE_A				10

#define SPAWNFLAGS				98
#define SPAWNFLAGS_NOCOUNT		106
#define SPAWNFLAG_FLYING		128
#define SPAWN_RADIUS_NONE		(-1)
#define SPAWN_RADIUS			5
#define FREEAREA_PATTERN		15361

#define FRAMES_LIFEBACK			7500
#define FRAMES_ITEMKEPT			15000

struct INACTIVEITEM
{
 	struct INACTIVEITEM	*ptNext;
 	int			nFrame;
 	DWORD		dwOwnerId;
 	WORD		wSize;
 	BYTE		abData[1024];
};
typedef struct INACTIVEITEM INACTIVEITEM;

struct INACTIVEMONSTER
{
 	int			nX;
 	int			nY;
 	DWORD		dwClassId;
 	DWORD		dwUnitId;
 	DWORD		dwUnitFlags0;
 	DWORD		dwUnitFlags;
 	DWORD		dwFlags;
 	DWORD		dwOwnerId;
 	AIMINION	*pAiList;
 	PRESETFILELIST	*pAiCell;
 	int			nAiKind;

 	DWORD		dwRegionLevel;
 	WORD		wUniqueId;
 	BYTE		abMods[10];
 	WORD		wSuperUnique;
 	BYTE		unobserved_3e[2];
 	int			nExperience;
 	int			nMaxLife;
 	int			nLife;
 	DWORD		dwAiArg1;
 	DWORD		dwAiArg2;
 	int			nFrame;
 	struct INACTIVEMONSTER	*ptNext;
};
typedef struct INACTIVEMONSTER INACTIVEMONSTER;

struct INACTIVEUNIT
{
 	int			nX;
 	int			nY;
 	DWORD		eType;
 	DWORD		dwClassId;
 	DWORD		nMode;
 	int			nFrame;
 	DWORD		dwUnitFlags0;
 	DWORD		dwUnitFlags;
	union
	{
		DWORD	dwUnitId;
		DWORD	dwFrameHigh;
	};
	union
	{
		DWORD	dwObjectFlags;
		DWORD	dwFrameLow;
	};
 	BYTE		bObjectKind;
 	BYTE		unobserved_29[3];
 	DWORD		dwDropItemCode;
 	struct INACTIVEUNIT	*ptNext;
};
typedef struct INACTIVEUNIT INACTIVEUNIT;

struct INACTIVENODE
{
 	int			nX;
 	int			nY;
 	INACTIVEITEM	*ptItems;
 	INACTIVEMONSTER	*ptMonsters;
 	INACTIVEUNIT	*ptUnits;
 	struct INACTIVENODE	*ptNext;
};
typedef struct INACTIVENODE INACTIVENODE;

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

void __fastcall SUnitChangeFlag(UNIT *hUnit, DWORD dwFlag, BOOL bSet);

__inline int SUnitInactiveReadFamily(UNIT *hUnit)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return -1;
	return MonStatsCheckClass(MonStatsGetBaseClass(UnitGetClass(hUnit)));
}

static DWORD sgdwInactiveMarker = 0xDEADDEAD;
static DWORD sgdwInactiveFlagA = 1;
static DWORD sgdwInactiveFlagB = 2;

void __fastcall SUnitInactiveSaveAi(GAME *ptGame, UNIT *hUnit, INACTIVEMONSTER *ptRecord);

static void SUnitInactiveFreeMonster(GAME *ptGame, INACTIVEMONSTER *ptRecord)
{
	if (ptRecord->pAiCell)
		PresetFileListFree(ptGame->pMemPool, ptRecord->pAiCell);
#line 141
	D2FREEPOOL(ptGame->pMemPool, ptRecord);
}

static INACTIVENODE *__fastcall SUnitInactiveRoomNode(GAME *ptGame, GAMEROOM *hRoom, BOOL fCreate);

static void SUnitInactiveTakeNode(GAME *ptGame, GAMEROOM *hRoom, INACTIVEITEM **ppItems, INACTIVEUNIT **ppUnits)
{
	GAMERECT atRect[2];
	INACTIVENODE *ptNode;
	INACTIVENODE *ptPrev;
	DWORD dwAct;

	*ppUnits = NULL;
	*ppItems = NULL;
	dwAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	DungeonRoomCopyRects(hRoom, atRect);
	ptPrev = NULL;
	for (ptNode = ptGame->ptInactive[dwAct]; ptNode; ptNode = ptNode->ptNext)
	{
		if (atRect[0].nX > ptNode->nX)
			goto done;
		if (atRect[0].nX == ptNode->nX && atRect[0].nY == ptNode->nY)
			break;
		ptPrev = ptNode;
	}
	if (ptNode)
	{
		if (ptPrev)
			ptPrev->ptNext = ptNode->ptNext;
		else
			ptGame->ptInactive[dwAct] = ptNode->ptNext;
		*ppUnits = ptNode->ptUnits;
		*ppItems = ptNode->ptItems;
#line 183
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
done:
	;
}

#define ObjSetKind(hUnit, bCharges)	hUnit->uTypeData.ptObjectData->bKind = (bCharges)

static void SUnitInactiveRestoreMonsters(GAME *ptGame, GAMEROOM *hRoom);

void __fastcall SUnitInactiveRestoreRoom(GAME *ptGame, GAMEROOM *hRoom)
{
	INACTIVEITEM *ptItems;
	INACTIVEITEM *ptNextItem;
	INACTIVEITEM *ptItem;
	INACTIVEUNIT *ptNextUnit;
	INACTIVEUNIT *ptInactiveUnitPrev;
	UNIT *hUnit;
	OBJECTSTXT *ptObj;
	DWORD eType;
	int nMode;
	int nEventFrame;
	int nFrameDelta;
	int nCount;
	int nAt;
	BYTE bMax;
	BYTE bCharges;

	SUnitInactiveRestoreMonsters(ptGame, hRoom);
	SUnitInactiveTakeNode(ptGame, hRoom, &ptItems, &ptNextUnit);
	for (ptItem = ptItems; ptItem; ptItem = ptNextItem)
	{
		ptNextItem = ptItem->ptNext;
		if (!ptItem->nFrame || ptGame->nFrame <= ptItem->nFrame)
			SUnitInactiveRestoreItem(ptGame, hRoom, ptItem);
#line 295
		D2FREEPOOL(ptGame->pMemPool, ptItem);
	}
	while (ptNextUnit)
	{
		ptInactiveUnitPrev = ptNextUnit;
		ptNextUnit = ptInactiveUnitPrev->ptNext;
		hUnit = NULL;
		eType = ptInactiveUnitPrev->eType;
		nMode = ptInactiveUnitPrev->nMode;
		if (ptInactiveUnitPrev->dwUnitFlags & UNITFLAG_HELD)
		{
			hUnit = SUnitFind(ptGame, eType, ptInactiveUnitPrev->dwUnitId);
			if (hUnit)
			{
				SUnitReplace(ptGame, hUnit, hRoom, ptInactiveUnitPrev->nX, ptInactiveUnitPrev->nY);
				hUnit->dwFlags0 |= UNITFLAG0_SENT;
				switch (eType)
				{
				case UNIT_PLAYER:
#line 343
					D2ASSERT(ptInactiveUnitPrev->nMode == PMODE_DEAD);
					UnitSetMode(hUnit, PLRMODE_DEAD);
					break;
				case UNIT_OBJECT:
					ObjSetKind(hUnit, ptInactiveUnitPrev->bObjectKind);
					break;
				}
			}
#line 349
			D2FREEPOOL(ptGame->pMemPool, ptInactiveUnitPrev);
			continue;
		}
		if (eType != UNIT_MONSTER)
			hUnit = SUnitSpawnPreset(ptGame, hRoom, eType, ptInactiveUnitPrev->dwClassId, ptInactiveUnitPrev->nX, ptInactiveUnitPrev->nY, nMode, ptInactiveUnitPrev->dwUnitFlags0);
		switch (eType)
		{
		case UNIT_OBJECT:
#line 369
			D2ASSERT(hUnit);
			ptObj = ObjTblsGetObject(UnitGetClass(hUnit));
			if (UnitTestObjectSubclassBitZero(hUnit) && ptInactiveUnitPrev->nFrame)
			{
				nEventFrame = ((WORD)ptInactiveUnitPrev->dwFrameHigh << 16 | (WORD)ptInactiveUnitPrev->dwFrameLow);
				if (nEventFrame > 0)
				{
					if (nEventFrame <= ptGame->nFrame)
						nEventFrame = ptGame->nFrame + 1;
					EventAdd(ptGame, hUnit, EVENT_ACTIVESTATE, nEventFrame, 0, 0);
				}
				ObjSetKind(hUnit, ptInactiveUnitPrev->bObjectKind);
				UnitSetObjectShrine(hUnit, (DWORD)ObjTblsGetShrine(ptInactiveUnitPrev->bObjectKind));
			}
			else if (ptObj->SubClass & 32)
			{
				bMax = ObjectRegenerateMax(ptObj);
				if (ptInactiveUnitPrev->bObjectKind < bMax)
				{
					nFrameDelta = ptObj->Param[0];
#line 396
					D2ASSERT(nFrameDelta);
					if (ptInactiveUnitPrev->nFrame < ptGame->nFrame + nFrameDelta)
					{
						nCount = D2Min((ptGame->nFrame - ptInactiveUnitPrev->nFrame) / nFrameDelta, 1);
						bCharges = nCount + ptInactiveUnitPrev->bObjectKind;
						if (bCharges > bMax)
							bCharges = bMax;
						hUnit->dwMode = (ObjectRegenerateModes() - bCharges / ptObj->Param[2]);
						if (UnitGetMode(hUnit) > 2)
						{
							hUnit->dwMode = 0;
							ObjSetKind(hUnit, bMax);
							break;
						}
					}
					else
						bCharges = ptInactiveUnitPrev->bObjectKind;
					ObjSetKind(hUnit, bCharges);
					if (bCharges < bMax)
					{
						nCount = bMax - bCharges;
						for (nAt = 0; nAt < nCount; nAt++)
							EventAdd(ptGame, hUnit, EVENT_OBJECT_REGENERATE, ptGame->nFrame + (nAt + 1) * nFrameDelta, 0, 0);
					}
				}
			}
			else
			{
				ObjSetKind(hUnit, ptInactiveUnitPrev->bObjectKind);
				hUnit->bObjectFlags = (BYTE)ptInactiveUnitPrev->dwObjectFlags;
				if (ptInactiveUnitPrev->dwDropItemCode)
					hUnit->dwDropItemCode = ptInactiveUnitPrev->dwDropItemCode;
			}
			break;
		}
#line 452
		D2FREEPOOL(ptGame->pMemPool, ptInactiveUnitPrev);
	}
}

static void SUnitInactiveRestoreMonsters(GAME *ptGame, GAMEROOM *hRoom)
{
	INACTIVENODE *ptNode;
	INACTIVEMONSTER *ptInactiveUnitPrev;
	INACTIVEMONSTER *ptNextMonster;
	UNIT *hUnit;
	COLPOINT tPoint;
	BOOL fReleased;
	DWORD dwFlags;
	DWORD dwClassId;
	DWORD dwMode;
	WORD wSpawnFlags;
	int nX;
	int nY;
	int nSpawnX;
	int nSpawnY;
	int nKind;
	int eOldAlign;
	int nList;
	int nRegionLevel;
	int nLevelId;
	BYTE *pbMods;
	BYTE *pbSavedMods;
	int i;

	ptNode = SUnitInactiveRoomNode(ptGame, hRoom, FALSE);
	if (ptNode)
	{
		ptNextMonster = ptNode->ptMonsters;
		fReleased = FALSE;
		if (DungeonRoomGetLevelId(hRoom) == LEVEL_ACT_4_DIABLO_1 && A4Q2MonstersReleased(ptGame))
			fReleased = TRUE;
		while (ptNextMonster)
		{
			ptInactiveUnitPrev = ptNextMonster;
			ptNextMonster = ptInactiveUnitPrev->ptNext;
			dwMode = MONMODE_NEUTRAL;
			nX = ptInactiveUnitPrev->nX;
			nY = ptInactiveUnitPrev->nY;
			dwClassId = ptInactiveUnitPrev->dwClassId;
			dwFlags = ptInactiveUnitPrev->dwFlags;
			if (dwFlags & IM_DEAD)
				dwMode = MONMODE_DEAD;
			else if (fReleased && dwClassId != MONSTER_DIABLO)
			{
				SUnitInactiveFreeMonster(ptGame, ptInactiveUnitPrev);
				continue;
			}
			hUnit = NULL;
			if (ptInactiveUnitPrev->dwUnitFlags & UNITFLAG_HELD)
			{
				hUnit = SUnitFind(ptGame, UNIT_MONSTER, ptInactiveUnitPrev->dwUnitId);
				if (hUnit)
					SUnitReplace(ptGame, hUnit, hRoom, nX, nY);
				AiFreeMinionList(ptGame, ptInactiveUnitPrev->pAiList);
				SUnitInactiveFreeMonster(ptGame, ptInactiveUnitPrev);
				continue;
			}
			wSpawnFlags = SPAWNFLAGS;
			if (dwFlags & IM_NOCOUNT)
				wSpawnFlags = SPAWNFLAGS_NOCOUNT;
			if (MonStatsGetRec(dwClassId)->abFlags[MONSTATS_FLAG_flying >> 3] & gdwBitMasks[MONSTATS_FLAG_flying & 7])
				wSpawnFlags |= SPAWNFLAG_FLYING;
			nKind = 0;
			if (ptInactiveUnitPrev->dwFlags & IM_UNIQUE)
				nKind = 1;
			if (ptInactiveUnitPrev->dwFlags & IM_MINION)
				nKind = 2;
			switch (nKind)
			{
			case 0:
				hUnit = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, dwClassId, dwMode, ptInactiveUnitPrev->dwUnitId, SPAWN_RADIUS_NONE, wSpawnFlags);
				if (hUnit)
					break;
				hUnit = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, dwClassId, dwMode, ptInactiveUnitPrev->dwUnitId, SPAWN_RADIUS, wSpawnFlags);
				if (hUnit)
					break;
				if (MonsterFindSpawnPoint(ptGame, hRoom, NULL, dwClassId, &nSpawnX, &nSpawnY, FALSE))
				{
					hUnit = MonsterSpawnWithArg(ptGame, hRoom, nSpawnX, nSpawnY, dwClassId, dwMode, ptInactiveUnitPrev->dwUnitId, SPAWN_RADIUS_NONE, wSpawnFlags);
					if (hUnit)
						break;
				}
				{
					GAMEROOM *hFreeRoom;

					tPoint.nX = nX;
					tPoint.nY = nY;
					CollisnFindFreeArea(hRoom, &tPoint, 1, FREEAREA_PATTERN, &hFreeRoom);
					if (hFreeRoom)
						hUnit = MonsterSpawnWithArg(ptGame, hFreeRoom, tPoint.nX, tPoint.nY, dwClassId, dwMode, ptInactiveUnitPrev->dwUnitId, SPAWN_RADIUS_NONE, wSpawnFlags);
				}
				break;
			case 1:
				hUnit = MonsterUniqueRecreate(ptGame, hRoom, nX, nY, dwClassId, ptInactiveUnitPrev->dwUnitId, ptInactiveUnitPrev->wUniqueId, ptInactiveUnitPrev->dwFlags & IM_FIELD0C, ptInactiveUnitPrev->dwFlags & IM_SUPER, ptInactiveUnitPrev->wSuperUnique, ptInactiveUnitPrev->abMods);
				break;
			case 2:
				hUnit = MonsterUniqueSpawnWithMods(ptGame, hRoom, nX, nY, dwClassId, ptInactiveUnitPrev->dwUnitId, ptInactiveUnitPrev->abMods);
				break;
			}
			dwFlags = ptInactiveUnitPrev->dwFlags;
			eOldAlign = ALIGNMENT_BAD;
			if (dwFlags & IM_ALIGN2)
				eOldAlign = ALIGNMENT_GOOD;
			if (dwFlags & IM_ALIGN1)
				eOldAlign = ALIGNMENT_NEUTRAL;
			if (hUnit)
			{
				AiRestoreOwner(ptGame, hUnit, ptInactiveUnitPrev->dwOwnerId, 1, dwFlags & IM_AIFLAG1, dwFlags & IM_AIFLAG2, ptInactiveUnitPrev->pAiList);
				StatsUnitSetValue(hUnit, STATS_EXPERIENCE, ptInactiveUnitPrev->nExperience, 0);
				if ((DWORD)(ptGame->nFrame - ptInactiveUnitPrev->nFrame) >= FRAMES_LIFEBACK)
				{
					StatsUnitSetValue(hUnit, STATS_MAXHP, ptInactiveUnitPrev->nMaxLife, 0);
					StatsUnitSetValue(hUnit, STATS_HITPOINTS, ptInactiveUnitPrev->nMaxLife, 0);
				}
				else
				{
					StatsUnitSetValue(hUnit, STATS_MAXHP, ptInactiveUnitPrev->nMaxLife, 0);
					StatsUnitSetValue(hUnit, STATS_HITPOINTS, ptInactiveUnitPrev->nLife, 0);
				}
				AiThinkSet(ptGame, hUnit, MonsterReadAi(hUnit), ptInactiveUnitPrev->nAiKind);

				SUnitInactiveRestoreAi(ptGame, hUnit, ptInactiveUnitPrev);
				if (ptInactiveUnitPrev->dwFlags & IM_INLIST)
				{
					if (eOldAlign == ALIGNMENT_GOOD)
					{ nList = TARGET_LISTNO_MAX_REGULAR; TargetsAddToFurtherList(ptGame, hUnit, 0, nList); }
					else
					{
#line 1674
						D2ASSERT(eOldAlign == ALIGNMENT_NEUTRAL);
						nList = TARGET_LISTNO_9; TargetsAddToFurtherList(ptGame, hUnit, 0, nList);
					}

				}
				pbSavedMods = ptInactiveUnitPrev->abMods;
				pbMods = MonsterUnitGetUniqueMods(hUnit);
				if (pbMods)
				{
					for (i = 0; i < NUM_UNIQUEMODS; i++)
					{
						if (*pbMods != *pbSavedMods)
							MonsterUniqueAddMod(ptGame, hUnit, *pbSavedMods, FALSE);
						pbMods++;
						pbSavedMods++;
					}
				}
				SUnitSetAlignment(hUnit, (BYTE)eOldAlign, TRUE);
				if (ptInactiveUnitPrev->dwUnitFlags & UNITFLAG_200)
					SUnitChangeFlag(hUnit, UNITFLAG_200, TRUE);
				hUnit->dwFlags0 |= (ptInactiveUnitPrev->dwUnitFlags0 & UNITFLAG0_NOTREASURE) | UNITFLAG0_RESPAWNED;
			}
			else
				AiFreeMinionList(ptGame, ptInactiveUnitPrev->pAiList);
			nRegionLevel = ptInactiveUnitPrev->dwRegionLevel;
			nLevelId = DungeonRoomGetLevelId(hRoom);
			MonsterRegionRemove(ptGame->aptMonRegions, nRegionLevel, nLevelId, eOldAlign, dwMode == MONMODE_DEAD, (ptInactiveUnitPrev->dwFlags & IM_NOCOUNT), hUnit);
			SUnitInactiveFreeMonster(ptGame, ptInactiveUnitPrev);
		}
	}
}

UNIT *__fastcall SUnitInactiveRestoreItem(GAME *ptGame, GAMEROOM *hRoom, INACTIVEITEM *ptRecord)
{
	ITEMBRIEF tBrief;
	BYTE *pbData;
	int nSize;
	int nUsed;
	UNIT *hItem;
	void *ptInventory;
	int nSockets;
	int i;
	UNIT *hSocket;

	pbData = ptRecord->abData;
	nSize = ptRecord->wSize;
	ITEMSUnpackBrief(pbData, nSize, TRUE, &tBrief);
	hItem = ITEMSCreateFromBuffer(ptGame, hRoom, pbData, nSize, TRUE, &tBrief, &nUsed, 96);
	if (hItem == NULL)
		return NULL;
	pbData += nUsed;
	nSize -= nUsed;
	if (ptRecord->nFrame && ptRecord->nFrame < ptGame->nFrame + FRAMES_ITEMKEPT)
		hItem->uTypeData.ptItemData->nRemoveFrame = ptGame->nFrame + FRAMES_ITEMKEPT;
	else
		hItem->uTypeData.ptItemData->nRemoveFrame = ptRecord->nFrame;
	if (tBrief.nSockets)
	{
		ptInventory = hItem->ptInventory;
		if (ptInventory == NULL)
			ptInventory = INVENTORYCreate(NULL, hItem);
		nSockets = tBrief.nSockets;
		for (i = 0; i < nSockets; i++)
		{
			ITEMSUnpackBrief(pbData, nSize, TRUE, &tBrief);
			hSocket = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize, TRUE, &tBrief, &nUsed, 96);
			if (hSocket == NULL)
			{
#line 269
				D2WARNMSG("Unable to create item");
				return NULL;
			}
			pbData += nUsed;
			nSize -= nUsed;
			INVENTORYAddItem(ptInventory, hSocket, 1);
			ITEMSModeApplySocketEffects(ptGame, hSocket, hItem);
		}
	}
	return hItem;
}

void __fastcall SUnitInactiveFreeAll(GAME *ptGame)
{
	INACTIVENODE **pptList;
	INACTIVENODE *ptNode;
	INACTIVENODE *ptNextNode;
	INACTIVEUNIT *ptUnit;
	INACTIVEUNIT *ptNextUnit;
	INACTIVEITEM *ptItem;
	INACTIVEITEM *ptNextItem;
	INACTIVEMONSTER *ptMonster;
	INACTIVEMONSTER *ptNextMonster;
	int nAct;

	pptList = ptGame->ptInactive;
	for (nAct = NUM_ACTS; nAct; nAct--, pptList++)
	{
		for (ptNextNode = *pptList; ptNextNode; )
		{
			ptNode = ptNextNode;
			ptNextNode = ptNode->ptNext;
			for (ptNextUnit = ptNode->ptUnits; ptNextUnit; )
			{
				ptUnit = ptNextUnit;
				ptNextUnit = ptUnit->ptNext;
#line 667
				D2FREEPOOL(ptGame->pMemPool, ptUnit);
			}
			for (ptItem = ptNode->ptItems; ptItem; ptItem = ptNextItem)
			{
				ptNextItem = ptItem->ptNext;
#line 677
				D2FREEPOOL(ptGame->pMemPool, ptItem);
			}
			for (ptNextMonster = ptNode->ptMonsters; ptNextMonster; )
			{
				ptMonster = ptNextMonster;
				ptNextMonster = ptMonster->ptNext;
				AiFreeMinionList(ptGame, ptMonster->pAiList);
				SUnitInactiveFreeMonster(ptGame, ptMonster);
			}
#line 684
			D2FREEPOOL(ptGame->pMemPool, ptNode);
		}
	}
}

static __inline void __fastcall SUnitInactiveSave(GAME *ptGame, UNIT *hUnit);

__inline void SUnitInactiveRemoveMonster(GAME *ptGame, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	UNIT *hOwner;
	MONSTATS2TXT *ptStats2;
	DWORD dwMode;
	BOOL fKeep, fDead, fHeld;

	hRoom = UnitGetPathRoom(hUnit);
	dwMode = UnitGetMode(hUnit);
	fKeep = FALSE;
	fDead = FALSE;
	if (SUnitIsDead(hUnit))
		fDead = TRUE;
	fHeld = FALSE;
	if (DrlgGetLevelSaveMonsters(DungeonRoomGetLevelId(hRoom)))
		fKeep = TRUE;
	if (hUnit->dwFlags0 & UNITFLAG0_KEEP)
		fKeep = TRUE;
	if (dwMode == MONMODE_DEAD)
	{
		if (SeedRoll(RoomReadSeed(hRoom), 3))
			fKeep = FALSE;
	}
	if (fDead)
	{
		if (StatsUnitTestStateGroupC(hUnit))
			fKeep = FALSE;
		if (StatsUnitGetAlignment(hUnit) == ALIGNMENT_GOOD)
			fKeep = FALSE;
	}
	if (hUnit->nTargetListNo < TARGET_LISTNO_MAX_REGULAR)
	{
		if (!fDead)
		{
			fKeep = TRUE;
			SUnitSetAlignment(hUnit, ALIGNMENT_BAD, TRUE);
			TargetsRemove(ptGame, hUnit);
		}
		else
			fKeep = FALSE;
	}
	if (fDead && (UnitGetClass(hUnit) == MONSTER_NECROSKELETON || UnitGetClass(hUnit) == MONSTER_NECROMAGE))
		fKeep = FALSE;
	if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_UNIQUE | MONUNIQUE_MINION) && fDead)
		fKeep = FALSE;
	if (UnitReadFlag0(hUnit, UNIT_MASK_PET))
	{
		hOwner = AiGetOwner(hUnit);
		if (hOwner && UnitGetType(hOwner) == UNIT_PLAYER)
			fHeld = PlayerPetsInactivate(ptGame, hOwner, hUnit);
		fKeep = FALSE;
	}
	if (UnitReadFlag0(hUnit, UNITFLAG0_200))
		fKeep = FALSE;
	ptStats2 = MonStats2GetRec(UnitGetClass(hUnit));
	if (ptStats2 == NULL || ptStats2->restore == 0)
		fKeep = FALSE;
	else if (ptStats2->restore == 2)
		fKeep = TRUE;
	if (fHeld)
	{
		SUnitChangeFlag(hUnit, UNITFLAG_HELD, TRUE);
		if (fKeep)
			SUnitInactiveSave(ptGame, hUnit);
		UnitRoomLeave(hUnit);
		return;
	}
	if (fKeep)
		SUnitInactiveSave(ptGame, hUnit);
	SUnitFree(ptGame, hUnit);
}

void __fastcall SUnitInactiveRemoveUnit(GAME *ptGame, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	OBJECTSTXT *ptObj;
	DWORD eType, dwClassId;
	BOOL fKeep;

	hRoom = UnitGetPathRoom(hUnit);
	eType = hUnit->eType;
	dwClassId = UnitGetClass(hUnit);
	fKeep = FALSE;
	if (eType == UNIT_MONSTER)
	{
		SUnitInactiveRemoveMonster(ptGame, hUnit);
		return;
	}
	if (DrlgGetLevelSaveMonsters(DungeonRoomGetLevelId(hRoom)) || (hUnit->dwFlags0 & UNITFLAG0_KEEP))
		fKeep = TRUE;
	switch (eType)
	{
	case UNIT_OBJECT:
		if (dwClassId == OBJECT_PORTAL || dwClassId == OBJECT_PERMANENT_TOWN_PORTAL)
		{
			EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
			goto held;
		}
		ptObj = ObjTblsGetObject(dwClassId);
		if (!ptObj->Restore || (SUnitGetObjectFlags(hUnit) & 2))
			fKeep = FALSE;
		if (ptObj->RestoreVirgins && UnitGetMode(hUnit))
			fKeep = FALSE;
		EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
		break;
	case UNIT_PLAYER:
		if (StatsGetState(hUnit, STATE_PLAYERBODY))
		{
			EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
			goto held;
		}
		break;
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		fKeep = TRUE;
		break;
	default:
		fKeep = FALSE;
		break;
	}
	if (fKeep)
		SUnitInactiveSave(ptGame, hUnit);
	if (eType != UNIT_ITEM)
		SUnitFree(ptGame, hUnit);
	return;

held:
	hUnit->dwFlags |= UNITFLAG_HELD;
	SUnitInactiveSave(ptGame, hUnit);
	UnitRoomLeave(hUnit);
}

static void SUnitInactiveSaveMonster(GAME *ptGame, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	INACTIVEMONSTER *ptRecord;
	INACTIVENODE *ptNode;
	void *hList;
	int nState;
	DWORD dwOwnerId;
	DWORD dwKind;
	BOOL fFlag1;
	BOOL fFlag2;
	AIMINION *ptList;
	int nListNo;
	int nAlign;
	BYTE *pbMods;
	int i;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	for (i = 0; i < sgptDataTables->tStatesCurse.nCount; i++)
	{
		nState = sgptDataTables->tStatesCurse.pwStates[i];
		if (StatsGetState(hUnit, nState))
		{
			hList = StatsFindListByState(hUnit, nState);
			if (hList)
			{
				StatsUnitUnlinkList(hUnit, hList);
				StatsListFree(hList);
			}
		}
	}
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
#line 1321
	ptRecord = (INACTIVEMONSTER *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(INACTIVEMONSTER));
	memset(ptRecord, 0, sizeof(INACTIVEMONSTER));
	ptRecord->dwOwnerId = -1;
	ptRecord->nX = UnitReadX(hUnit);
	ptRecord->nY = UnitReadY(hUnit);
	ptRecord->dwClassId = hUnit->dwClassId;
	ptRecord->nFrame = ptGame->nFrame;
	ptRecord->nAiKind = AiGetKind(MonsterReadAi(hUnit));
	ptRecord->wUniqueId = MonsterUnitGetNameNumber(hUnit);
	SUnitInactiveSaveAi(ptGame, hUnit, ptRecord);
	if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_CHAMPION))
		ptRecord->dwFlags |= IM_FIELD0C;
	if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_SUPER))
	{
		ptRecord->dwFlags |= IM_SUPER;
		ptRecord->wSuperUnique = MonsterUnitGetSuperUnique(hUnit);
	}
	if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_BOSS))
	{
		ptRecord->dwFlags |= IM_UNIQUE;
		QuestsReleasePickedMonster(ptGame, hUnit);
	}
	if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_MINION))
		ptRecord->dwFlags |= IM_MINION;
	if (MonsterTestFlags(hUnit, AIFLAG_02))
		ptRecord->dwFlags |= IM_NOCOUNT;
	nAlign = StatsUnitGetAlignment(hUnit);
	if (nAlign == ALIGNMENT_GOOD)
		ptRecord->dwFlags |= IM_ALIGN2;
	else if (nAlign == ALIGNMENT_BAD)
		ptRecord->dwFlags |= IM_ALIGN0;
	else if (nAlign == 1)
		ptRecord->dwFlags |= IM_ALIGN1;
	nListNo = UnitGetTargetListNo(hUnit);
#line 1386
	D2ASSERT(UnitGetTargetListNo (hUnit) >= TARGET_LISTNO_MAX_REGULAR);
	if (nListNo != TARGET_LISTNO_NULL)
		ptRecord->dwFlags |= IM_INLIST;
	ptRecord->nExperience = StatsUnitGetValue(hUnit, STATS_EXPERIENCE, 0);
	ptRecord->nMaxLife = StatsUnitCalcMaxHp(hUnit);
	ptRecord->nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	ptRecord->dwRegionLevel = MonsterGetLevelId(hUnit);
	pbMods = MonsterUnitGetUniqueMods(hUnit);
	if (pbMods)
	{
		for (i = 0; i < NUM_UNIQUEMODS; i++)
		{
			ptRecord->abMods[i] = *pbMods;
			pbMods++;
		}
	}
	if (UnitGetMode(hUnit) == MONMODE_DEAD || UnitGetMode(hUnit) == MONMODE_DEATH)
		ptRecord->dwFlags |= IM_DEAD;
	AiTakeOwner(hUnit, &dwOwnerId, &dwKind, &fFlag1, &fFlag2, &ptList);
	if (dwOwnerId != -1 && dwKind == 1)
	{
		ptRecord->dwOwnerId = dwOwnerId;
		ptRecord->pAiList = ptList;
		if (fFlag1)
			ptRecord->dwFlags |= IM_AIFLAG1;
		if (fFlag2)
			ptRecord->dwFlags |= IM_AIFLAG2;
	}
	ptRecord->dwUnitId = hUnit->dwId;
	ptRecord->dwUnitFlags0 = hUnit->dwFlags0;
	ptRecord->dwUnitFlags = hUnit->dwFlags;
	ptNode = SUnitInactiveRoomNode(ptGame, hRoom, TRUE);
	ptRecord->ptNext = ptNode->ptMonsters;
	ptNode->ptMonsters = ptRecord;
}

static void SUnitInactiveSaveItem(GAME *ptGame, UNIT *hUnit, INACTIVENODE *ptNode)
{
	INACTIVEITEM tItem;
	INACTIVEITEM *ptItem;
	int nSize;
	void *ptInventory;
	UNIT *hNextGem;
	UNIT *hGem;

	tItem.dwOwnerId = ITEMSDataGetOwnerId(hUnit);
	tItem.ptNext = NULL;
	tItem.wSize = (WORD)ITEMSPackItem(hUnit, tItem.abData, sizeof(tItem.abData), TRUE, TRUE, FALSE);
	tItem.nFrame = ITEMSCalcExpireFrame(ptGame, hUnit);
	nSize = tItem.wSize + 15;
#line 483
	ptItem = (INACTIVEITEM *)D2ALLOCPOOL(ptGame->pMemPool, nSize);
	memcpy(ptItem, &tItem, nSize);
	if (ITEMSGetTypeHasInv(hUnit))
	{
		ptInventory = hUnit->ptInventory;
		if (ptInventory)
		{
			hGem = INVENTORYGetCategoryListHead(ptInventory);
			while (hGem)
			{
				hNextGem = INVENTORYNodeGetNext(hGem);
				hGem = INVENTORYNodeGetKeyA(hGem);
				INVENTORYRemoveItem(ptInventory, hGem);
				SUnitFree(ptGame, hGem);
				hGem = hNextGem;
			}
		}
	}
	SUnitFree(ptGame, hUnit);
	ptItem->ptNext = ptNode->ptItems;
	ptNode->ptItems = ptItem;
}

static __inline void __fastcall SUnitInactiveSave(GAME *ptGame, UNIT *hUnit)
{
	GAMERECT atRect[2];
	GAMEROOM *hRoom;
	INACTIVENODE *ptNode;
	INACTIVENODE *ptPrev;
	INACTIVENODE *ptNew;
	INACTIVEUNIT *ptRecord;
	OBJECTSTXT *ptObj;
	DWORD eType;
	DWORD bAct;
	int nLevel;

	if (hUnit->eType == UNIT_MONSTER)
	{
		SUnitInactiveSaveMonster(ptGame, hUnit);
		return;
	}
	hRoom = UnitGetPathRoom(hUnit);
	nLevel = DungeonRoomGetLevelId(hRoom);
	bAct = DrlgGetActNum(nLevel);
	DungeonRoomCopyRects(hRoom, atRect);
	ptNode = ptGame->ptInactive[bAct];
	ptPrev = NULL;
	for (; ptNode; ptNode = ptNode->ptNext)
	{
		if (atRect[0].nX == ptNode->nX && atRect[0].nY == ptNode->nY)
			break;
		if (atRect[0].nX > ptNode->nX)
			break;
		ptPrev = ptNode;
	}
	if (ptNode == NULL || atRect[0].nX > ptNode->nX)
	{
#line 559
		ptNew = (INACTIVENODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(INACTIVENODE));
		memset(ptNew, 0, sizeof(INACTIVENODE));
		ptNew->nX = atRect[0].nX;
		ptNew->nY = atRect[0].nY;
		ptNew->ptNext = ptNode;
		if (ptPrev)
			ptPrev->ptNext = ptNew;
		else
			ptGame->ptInactive[bAct] = ptNew;
		ptNode = ptNew;
	}
	eType = hUnit->eType;
	if (eType == UNIT_ITEM)
	{
		SUnitInactiveSaveItem(ptGame, hUnit, ptNode);
		return;
	}
#line 581
	ptRecord = (INACTIVEUNIT *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(INACTIVEUNIT));
	memset(ptRecord, 0, sizeof(INACTIVEUNIT));
	ptRecord->nX = UnitReadX(hUnit);
	ptRecord->nY = UnitReadY(hUnit);
	ptRecord->eType = eType;
	ptRecord->dwClassId = hUnit->dwClassId;
	switch (eType)
	{
	case UNIT_PLAYER:
		ptRecord->dwUnitId = hUnit->dwId;
		ptRecord->nMode = hUnit->dwMode;
		break;
	case UNIT_OBJECT:
	{
		ptObj = ObjTblsGetObject(hUnit->dwClassId);
		if (hUnit->dwMode == OBJMODE_OPERATING && !ptObj->CycleAnim[OBJMODE_OPERATING] && ptObj->Mode[OBJMODE_OPENED])
			hUnit->dwMode = OBJMODE_OPENED;
		ptRecord->nMode = hUnit->dwMode;
		if (UnitTestObjectSubclassBitZero(hUnit))
		{
			ptRecord->dwFrameHigh = (DWORD)EventGetFirstFrame(ptGame, hUnit, EVENT_ACTIVESTATE) >> 16;
			ptRecord->dwFrameLow = EventGetFirstFrame(ptGame, hUnit, EVENT_ACTIVESTATE) & 65535;
		}
		else if (hUnit->dwClassId == OBJECT_PORTAL || hUnit->dwClassId == OBJECT_PERMANENT_TOWN_PORTAL || hUnit->dwClassId == OBJECT_DURIELS_LAIR)
			ptRecord->dwUnitId = hUnit->dwId;
		else
			ptRecord->dwObjectFlags = hUnit->bObjectFlags;
		ptRecord->dwDropItemCode = hUnit->dwDropItemCode;
		ptRecord->bObjectKind = hUnit->uTypeData.ptObjectData->bKind;
		break;
	}
	default:
		ptRecord->nMode = hUnit->dwMode;
		break;
	}
	ptRecord->nFrame = ptGame->nFrame;
	ptRecord->dwUnitFlags0 = hUnit->dwFlags0;
	ptRecord->dwUnitFlags = hUnit->dwFlags;
	ptRecord->ptNext = ptNode->ptUnits;
	ptNode->ptUnits = ptRecord;
}

void __fastcall SUnitInactiveRemoveClass(GAME *ptGame, WORD wType, WORD wClassId, BYTE bAct)
{
	INACTIVENODE *ptNode;
	INACTIVEMONSTER *ptMonster;
	INACTIVEMONSTER *ptPrevMonster;
	INACTIVEUNIT *ptUnit;
	INACTIVEUNIT *ptPrevUnit;

	if (wType == UNIT_MONSTER)
	{
		for (ptNode = ptGame->ptInactive[bAct]; ptNode; ptNode = ptNode->ptNext)
		{
			ptPrevMonster = NULL;
			for (ptMonster = ptNode->ptMonsters; ptMonster; ptMonster = ptMonster->ptNext)
			{
				if (ptMonster->dwClassId == wClassId)
				{
					if (ptMonster == ptNode->ptMonsters)
						ptNode->ptMonsters = ptMonster->ptNext;
					else
						ptPrevMonster->ptNext = ptMonster->ptNext;
					AiFreeMinionList(ptGame, ptMonster->pAiList);
					SUnitInactiveFreeMonster(ptGame, ptMonster);
					return;
				}
				ptPrevMonster = ptMonster;
			}
		}
		return;
	}
	for (ptNode = ptGame->ptInactive[bAct]; ptNode; ptNode = ptNode->ptNext)
	{
		ptPrevUnit = NULL;
		for (ptUnit = ptNode->ptUnits; ptUnit; ptUnit = ptUnit->ptNext)
		{
			if (ptUnit->eType == wType && ptUnit->dwClassId == wClassId)
			{
				if (ptUnit == ptNode->ptUnits)
					ptNode->ptUnits = ptUnit->ptNext;
				else
					ptPrevUnit->ptNext = ptUnit->ptNext;
#line 805
				D2FREEPOOL(ptGame->pMemPool, ptUnit);
				return;
			}
			ptPrevUnit = ptUnit;
		}
	}
}

static INACTIVENODE *__fastcall SUnitInactiveFindNode(GAME *ptGame, DWORD dwAct, int nX, int nY, BOOL fCreate)
{
	INACTIVENODE *ptNode;
	INACTIVENODE *ptPrev;
	INACTIVENODE *ptNew;
	BOOL fFound;

	fFound = FALSE;
	ptNode = ptGame->ptInactive[dwAct];
	ptPrev = NULL;
	for (; ptNode; ptNode = ptNode->ptNext)
	{
		if (nX == ptNode->nX && nY == ptNode->nY)
		{
			fFound = TRUE;
			break;
		}
		if (nX > ptNode->nX)
			break;
		ptPrev = ptNode;
	}
	if (!fCreate)
	{
		if (fFound)
			return ptNode;
		else
			return NULL;
	}
	if (!(fFound))
	{
#line 1061
		ptNew = (INACTIVENODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(INACTIVENODE));
		memset(ptNew, 0, sizeof(INACTIVENODE));
		ptNew->nX = nX;
		ptNew->nY = nY;
		ptNew->ptNext = ptNode;
		if (ptPrev)
			ptPrev->ptNext = ptNew; else
			ptGame->ptInactive[dwAct] = ptNew;
		ptNode = ptNew;
	}
	return ptNode;
}

static INACTIVENODE *__fastcall SUnitInactiveRoomNode(GAME *ptGame, GAMEROOM *hRoom, BOOL fCreate)
{
	GAMERECT atRect[2];
	DWORD dwAct;

	DungeonRoomCopyRects(hRoom, atRect);
	dwAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	return SUnitInactiveFindNode(ptGame, dwAct, atRect[0].nX, atRect[0].nY, fCreate);
}

static void __fastcall SUnitInactiveRestoreAi(GAME *ptGame, UNIT *hUnit, INACTIVEMONSTER *ptRecord)
{
	MONSTATS *ptStats;
	AICOMMAND *ptState;
	PRESETFILELIST **ppCell;
	PRESETFILELIST **ppCellOld;
	BYTE bVar;
	int nFamily;
	DWORD dwClassId;

	dwClassId = hUnit->dwClassId;
	ptStats = MonStatsGetRec(dwClassId);
	if ((gdwBitMasks[MONSTATS_FLAG_interact & 7] & ptStats->abFlags[1]) || (gdwBitMasks[MONSTATS_FLAG_npc & 7] & ptStats->abFlags[1]) || (gdwBitMasks[MONSTATS_FLAG_inTown & 7] & ptStats->abFlags[1]))
	{
		ptState = AiFindOrAddCommand(ptGame, hUnit, AISTATE_A, FALSE);
		if (ptState)
		{
			ptState->nArg1 = ptRecord->dwAiArg1;
			ptState->nArg2 = ptRecord->dwAiArg2;
			ptState->nArg3 = 0;
		}
		ppCellOld = &ptRecord->pAiCell;
		ppCell = AiGetCell(hUnit);
		if (*ppCellOld)
			PresetInfoDetachFirstDword(ppCellOld, ppCell);
	}
	if (dwClassId == MONSTER_BLOODRAVEN || dwClassId == MONSTER_DIABLO || ((ptRecord->dwFlags & IM_SUPER) && ptRecord->wSuperUnique == SUPERUNIQUE_6))
	{
		if (ptRecord->dwAiArg1 || ptRecord->dwAiArg2)
		{
			ptState = AiFindOrAddCommand(ptGame, hUnit, AISTATE_A, FALSE);
			if (ptState)
			{
				ptState->nArg1 = ptRecord->dwAiArg1;
				ptState->nArg2 = ptRecord->dwAiArg2;
			}
		}
	}
	nFamily = SUnitInactiveReadFamily(hUnit);
	if (nFamily == 68)
		AiSetParam(hUnit, 3, ptRecord->dwAiArg1);
	else if (nFamily == 543)
		AiSetParam(hUnit, 1, ptRecord->dwAiArg1);
	if (dwClassId == MONSTER_OBLIVIONKNIGHT)
	{
		bVar = (BYTE)ptRecord->dwAiArg1;
		MonsterSetComponent(hUnit, 10, bVar);
		MonsterSetComponent(hUnit, 11, bVar);
	}
	else if (dwClassId == MONSTER_ABYSSKNIGHT)
		MonsterSetComponent(hUnit, 10, (BYTE)ptRecord->dwAiArg1);
	if (ptRecord->dwAiArg1 == sgdwInactiveMarker)
	{
		if (sgdwInactiveFlagA & ptRecord->dwAiArg2)
			hUnit->dwFlags0 |= UNITFLAG0_NOEXP;
		if (sgdwInactiveFlagB & ptRecord->dwAiArg2)
			hUnit->dwFlags0 |= UNITFLAG0_NOTREASURE;
	}
}

void __fastcall SUnitInactiveSaveAi(GAME *ptGame, UNIT *hUnit, INACTIVEMONSTER *ptRecord)
{
	DWORD dwClassId;
	MONSTATS *ptStats;
	AICOMMAND *ptState;
	PRESETFILELIST **ppCell;
	int nFamily;

	dwClassId = hUnit->dwClassId;
	ptStats = MonStatsGetRec(dwClassId);
	if (UnitReadFlag0(hUnit, UNITFLAG0_NOEXP) == TRUE)
	{
		ptRecord->dwAiArg1 = sgdwInactiveMarker;
		ptRecord->dwAiArg2 |= sgdwInactiveFlagA;
	}
	if (UnitReadFlag0(hUnit, UNITFLAG0_NOTREASURE) == TRUE)
	{
		ptRecord->dwAiArg1 = sgdwInactiveMarker;
		ptRecord->dwAiArg2 |= sgdwInactiveFlagB;
	}
	if ((gdwBitMasks[MONSTATS_FLAG_interact & 7] & ptStats->abFlags[1]) || (gdwBitMasks[MONSTATS_FLAG_npc & 7] & ptStats->abFlags[1]) || (gdwBitMasks[MONSTATS_FLAG_inTown & 7] & ptStats->abFlags[1]))
	{
		ptState = AiFindOrAddCommand(ptGame, hUnit, AISTATE_A, FALSE);
		if (ptState && ptState->nArg1)
		{
			ptRecord->dwAiArg1 = ptState->nArg1;
			ptRecord->dwAiArg2 = ptState->nArg2;
		}
		ppCell = AiGetCell(hUnit);
		if (*ppCell)
			PresetInfoDetachFirstDword(ppCell, &ptRecord->pAiCell);
	}
	if (dwClassId == MONSTER_BLOODRAVEN || dwClassId == MONSTER_DIABLO || ((ptRecord->dwFlags & IM_SUPER) && ptRecord->wSuperUnique == SUPERUNIQUE_6))
	{
		ptState = AiFindOrAddCommand(ptGame, hUnit, AISTATE_A, FALSE);
		if (ptState)
		{
			ptRecord->dwAiArg1 = ptState->nArg1;
			ptRecord->dwAiArg2 = ptState->nArg2;
		}
	}
	nFamily = SUnitInactiveReadFamily(hUnit);
	if (nFamily == 68)
		ptRecord->dwAiArg1 = AiGetParam(hUnit, 3);
	else if (nFamily == 543)
		ptRecord->dwAiArg1 = AiGetParam(hUnit, 1);
	if (dwClassId == MONSTER_OBLIVIONKNIGHT)
		ptRecord->dwAiArg1 = MonsterReadComponent(hUnit, 10);
	else if (dwClassId == MONSTER_ABYSSKNIGHT)
		ptRecord->dwAiArg1 = MonsterReadComponent(hUnit, 10);
}

BOOL __fastcall SUnitInactiveFindDeadMonster(GAME *ptGame, GAMEROOM *hRoomNear, int nGameX, int nGameY, DWORD dwClassId)
{
	GAMEROOM *hRoom;
	DWORD dwAct;
	UNIT *hUnit;
	INACTIVENODE *ptNode;
	INACTIVEMONSTER *ptRecord;

#line 1747
	D2ASSERT(ptGame);
	D2ASSERT(hRoomNear);
	D2ASSERT(nGameX && nGameY);
	hRoom = RoomFindAt(hRoomNear, nGameX, nGameY);
	dwAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoomNear));
	if (hRoom == NULL)
		hRoom = DungeonActFindRoomByPoint(ptGame->ptAct[dwAct], nGameX, nGameY);
	if (hRoom)
	{
		for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
		{
			if (UnitGetType(hUnit) == UNIT_MONSTER && UnitGetClass(hUnit) == dwClassId && SUnitIsDead(hUnit))
				return TRUE;
		}
	}
	ptNode = SUnitInactiveFindNode(ptGame, dwAct, nGameX, nGameY, FALSE);
	if (ptNode)
	{
		for (ptRecord = ptNode->ptMonsters; ptRecord; ptRecord = ptRecord->ptNext)
		{
			if (ptRecord->dwClassId == dwClassId && (ptRecord->dwFlags & IM_DEAD))
				return TRUE;
		}
	}
	return FALSE;
}

void __fastcall SUnitInactiveRemoveExpired(GAME *ptGame, int nAct)
{
	INACTIVENODE *ptNode;
	INACTIVEITEM *ptItem;
	INACTIVEITEM *ptPrev;
	INACTIVEITEM *ptNextItem;

	for (ptNode = ptGame->ptInactive[nAct]; ptNode; ptNode = ptNode->ptNext)
	{
		ptPrev = NULL;
		for (ptItem = ptNode->ptItems; ptItem; ptItem = ptNextItem)
		{
			ptNextItem = ptItem->ptNext;
			if (ptItem->nFrame && ptGame->nFrame > ptItem->nFrame)
			{
				if (ptPrev)
					ptPrev->ptNext = ptNextItem;
				else
					ptNode->ptItems = ptNextItem;
#line 1820
				D2FREEPOOL(ptGame->pMemPool, ptItem);
			}
			else
				ptPrev = ptItem;
		}
	}
}

void __fastcall SUnitChangeFlag(UNIT *hUnit, DWORD dwFlag, BOOL bSet)
{
	if (hUnit == NULL)
		return;
	if (bSet)
		hUnit->dwFlags |= dwFlag;
	else
		hUnit->dwFlags &= ~dwFlag;
}
