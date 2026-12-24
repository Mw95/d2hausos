/* The statement logic of PlrModeEventChat, the functions of shrines, chests, barrels, portals, waypoints and traps, ObjectModeOperate and ObjectModeOperateInRange, ObjectModeObeliskUse, ObjectModeRollPowerup and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\OBJECTS\\ObjMode.cpp"

#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/Level.h"
#include "../GAME/SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterUnique.h"
#include "Objects.h"
#include "ObjMode.h"
#include "objrgn.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrModes.h"
#include "../PLAYER/PlrMsg.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q3.h"
#include "../QUESTS/a1q4.h"
#include "../QUESTS/a1q5.h"
#include "../QUESTS/a2q3.h"
#include "../QUESTS/a2q4.h"
#include "../QUESTS/a2q5.h"
#include "../QUESTS/a2q6.h"
#include "../QUESTS/a3q1.h"
#include "../QUESTS/a3q2.h"
#include "../QUESTS/a3q3.h"
#include "../QUESTS/a3q5.h"
#include "../QUESTS/a4q3.h"
#include "../QUESTS/a5q3.h"
#include "../QUESTS/a5q5.h"
#include "../QUESTS/a5q6.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../UNIT/SUNITNPC.h"
#include "../SKILLS/Skills.h"
#include "Fog.h"
#include "../UNIT/PlayerList.h"
#include "../QUESTS/a4q2.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../PLAYER/PlrTrade.h"
#define UNIT_PLAYER_TYPE	0

static BOOL __fastcall ObjectModeCreateGem(GAME *ptGame, UNIT *hPlayer, int nItemIndex, UNIT *hOldItem);
static void __fastcall ObjectModeTrapSetOff(OBJOPERATE *pObjectParam, BYTE bTrapType);

#define NUM_EVENTS			15
#define OBJECT_TRAPPEDFIREBOLT			2
#define OBJECT_PARAM_WELL_REGEN_PER_MODE	2

void __fastcall ObjectModeEventQuest(GAME *ptGame, UNIT *hObject);
void __fastcall ObjectEvalUpdate(GAME *ptGame, UNIT *hObject);
void __fastcall ObjectEvalOpenRedPortal(GAME *ptGame, UNIT *hObject);
struct TREASURECLASSREC;
static const PFNOBJEVENT scpfnEventFunctions[NUM_EVENTS] =
{
	ObjectModeEventProximity,
	ObjectModeEventEndOperate,
	ObjectModeEventRegenerate,
	ObjectModeEventCycle,
	ObjectModeEventTrap,
	ObjectModeEventShrineReset,
	PlrModeEventChat,
	ObjectModeEventQuest,
	ObjectEvalUpdate,
	ObjectModeEventDrop,
	ObjectModeEventDelayedDrop,
	ObjectEvalOpenRedPortal,
	NULL,
};

static PFNOBJTRAP sgObjectTrapHandlers[] =
{
	NULL,
	ObjectModeTrapChainLightning,
	ObjectModeTrapFireBolt,
	ObjectModeTrapPoison,
	ObjectModeTrapNova,
	ObjectModeTrapFire,
	ObjectModeTrapFireBolt,
	ObjectModeTrapFire,
	ObjectModeTrapRegionMonster,
	ObjectModeTrapRegionMonster,
};
static int sgnObjectTrapHandlers = arrsize(sgObjectTrapHandlers);
int __fastcall ObjectModeOperateTimedGate(OBJOPERATE *pObjectParam);
int __fastcall ObjectModeOperateCasketBoss(OBJOPERATE *pObjectParam);
static PFNOBJECTOPERATE sgOperateFunctionTable[NUM_OPERATE_FUNCTIONS] =
{
	NULL,
	ObjectModeOperateCasket,
	ObjectModeOperateShrine,
	ObjectModeOperateUrn,
	ObjectModeOperateChest,
	ObjectModeOperateBarrel,
	A1Q5OperateObject,
	ObjectModeOperateExplodingBarrel,
	ObjectModeOperateDoor,
	A1Q4OperateStone,
	A1Q4OperateObject,
	ObjectModeOperateBrazier,
	A1Q4OperateTree,
	ObjectModeOperateTorch,
	ObjectModeOperateCrate,
	ObjectModeOperateTownPortal,
	ObjectModeOperateTrapDoor,
	ObjectModeOperateObelisk,
	ObjectModeOperateSecretDoor,
	ObjectModeOperateArmorStand,
	ObjectModeOperateWeaponRack,
	A1Q3OperateObject,
	ObjectModeOperateWell,
	ObjectModeOperateWaypoint,
	A2Q3OperateObject,
	A2Q6OperateObject,
	ObjectModeOperateBookshelf,
	ObjectModeOperateTeleportPad,
	A3Q1OperateObject,
	ObjectModeOperateSlimeDoor,
	ObjectModeOperateCow,
	A3Q3OperateObject,
	PlrSaveOperateStash,
	ObjectModeOperateWirt,
	ObjectModeOperateSanctuaryPortal,
	NULL,
	NULL,
	NULL,
	NULL,
	A2Q2OperateBox,
	A2Q2OperateScroll,
	A2Q2OperateShaft,
	A2Q4OperateTome,
	ObjectModeOperateLevelPortal,
	A3Q2OperateTiles,
	A3Q2OperateObject,
	ObjectModeOperateHellgate,
	ObjectModeOperateStairs,
	ObjectModeOperateTreasureChest,
	A4Q3OperateHellforge,
	ObjectModeOperateStairsR,
	ObjectModeOperateDelayedDrop,
	A4Q3OperateObject,
	A3Q5OperateObject,
	A4Q3OperateSealFirst,
	A4Q3OperateSealSecond,
	A4Q3OperateSealThird,
	A3Q2OperateHeartChest,
	A3Q2OperateEyeChest,
	A3Q2OperateBrainChest,
	NULL,
	ObjectModeOperateTimedGate,
	A5Q5OperateStatueA,
	A5Q5OperateStatueB,
	A5Q5OperateStatueC,
	A5Q5OperateAltar,
	A5Q5OperateDoor,
	A5Q3OperateFrozenNpc,
	ObjectModeOperateCasketBoss,
	A5Q5OperateSign,
	A5Q6OperatePortal,
	A5Q5OperateGate,
	A5Q6OperateLastPortal,
	A4Q3OperateAct5Portal,
};

struct SHRINECHART
{
 	PFNSHRINE	pfnHandler;
 	int			nStat;
 	int			nState;
};
typedef struct SHRINECHART SHRINECHART;

#define NUM_SHRINES	24
static const SHRINECHART sgcptShrineChart[NUM_SHRINES] =
{
	{ NULL,                          -1,   0 },
	{ ObjectModeShrineRefill,           -1,   0 },
	{ ObjectModeShrineRefillLife,       -1,   0 },
	{ ObjectModeShrineRefillMana,       -1,   0 },
	{ ObjectModeShrineLifeToMana,       -1,   0 },
	{ ObjectModeShrineManaToLife,       -1,   0 },
	{ ObjectModeShrineStat,             171, 128 },
	{ ObjectModeShrineCombat,           -1,   129 },
	{ ObjectModeShrineStat,             39, 131 },
	{ ObjectModeShrineStat,             43, 132 },
	{ ObjectModeShrineStat,             41, 130 },
	{ ObjectModeShrineStat,             45, 133 },
	{ ObjectModeShrineSkill,            11, 134 },
	{ ObjectModeShrineStat,             27, 135 },
	{ ObjectModeShrineStatDouble,       162, 136 },
	{ ObjectModeShrineStat,             85,  137 },
	{ ObjectModeShrineReverse,          -1,   0 },
	{ ObjectModeShrinePortal,           -1,   0 },
	{ ObjectModeShrineGem,              -1,   0 },
	{ ObjectModeShrineExploding,        -1,   0 },
	{ ObjectModeShrineMonster,          -1,   0 },
	{ ObjectModeShrineItemsOpm,         -1,   0 },
	{ ObjectModeShrineItemsGpm,         -1,   0 },
	{ NULL,                          -1,   0 },
};
static int sgnShrineChartSize = arrsize(sgcptShrineChart);

struct OBJACTLEVELS
{
 	int			nStart;
 	int			nEnd;
};
typedef struct OBJACTLEVELS OBJACTLEVELS;
static const OBJACTLEVELS sgatActLevels[5] =
{
	{ 2, 37 },
	{ 41, 73 },
	{ 76, 102 },
	{ 104, 108 },
	{ 109, 132 },
};

__inline DWORD MonStats2ReadMode(int nClass, int nMode)
{
	MONSTATS2TXT *ptStats2;

	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abModes[nMode >> 3] & gdwBitMasks[nMode & 7];
}

void __fastcall ObjectEvalUpdate(GAME *ptGame, UNIT *hObject)
{
	WORD wMode;
	int nEnv;
	OBJECTSTXT *ptTypeData;

	wMode = (WORD)UnitGetMode(hObject);
	if (UnitGetClass(hObject) == OBJECT_FISSURE)
	{
		switch (wMode)
		{
		case 0:
		case 2:
			break;
		default:
			return;
		}
		EventAdd(ptGame, hObject, EVENT_PERIODIC, SeedRoll(ObjectRgnGetSeed(ptGame, UnitGetPathRoom(hObject)), 250) + ptGame->nFrame + 25, 0, 0);
		UnitSetMode(hObject, 1);
		ptTypeData = ObjTblsGetObject(UnitGetClass(hObject));
		EventAdd(ptGame, hObject, EVENT_MODEEND, ((DWORD)ptTypeData->FrameCnt[1] >> 8) + ptGame->nFrame + 1, 0, 0);
		return;
	}
	nEnv = EnvGetCycleValue(ptGame->ptAct[0], NULL);
	switch (nEnv)
	{
	case 0:
		if (wMode == 2 || wMode == 1)
			UnitSetMode(hObject, 0);
		EventAdd(ptGame, hObject, EVENT_PERIODIC, ptGame->nFrame + 1000, 0, 0);
		return;
	case 1:
	case 2:
	case 3:
		if (wMode == 0)
		{
			UnitSetMode(hObject, 1);
			ptTypeData = ObjTblsGetObject(UnitGetClass(hObject));
			EventAdd(ptGame, hObject, EVENT_MODEEND, ((DWORD)ptTypeData->FrameCnt[1] >> 8) + ptGame->nFrame + 1, 0, 0);
		}
		EventAdd(ptGame, hObject, EVENT_PERIODIC, ptGame->nFrame + 1000, 0, 0);
		return;
	}
	EventAdd(ptGame, hObject, EVENT_PERIODIC, ptGame->nFrame + 600, 0, 0);
}

void __fastcall ObjectEvalOpenRedPortal(GAME *ptGame, UNIT *hObject)
{
	int nLevelId;
	int nDest;
	UNIT *hPortal;
	BYTE bFlags;

	nLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(hObject));
	nDest = 127;
	switch (nLevelId)
	{
	case 111:
		nDest = 125;
		break;
	case 112:
		nDest = 126;
		break;
	}
	hPortal = SkillsOpenPortalEnd(ptGame, hObject, nDest, nLevelId);
	if (hPortal)
	{
		bFlags = (BYTE)(UnitGetObjectFlags(hPortal) | 3);
		UnitSetObjectFlags(hPortal, bFlags);
	}
	DungeonRoomSetHold(UnitGetPathRoom(hObject), 0);
	DungeonRoomSetHold(UnitGetPathRoom(hPortal), 0);
}

void __fastcall ObjectModeEventEndOperate(GAME *ptGame, UNIT *hObject)
{
	OBJECTSTXT *ptTxt;

	if ((WORD)UnitGetMode(hObject) == OBJMODE_OPERATING)
	{
		ptTxt = ObjTblsGetObject(UnitGetClass(hObject));
		if (ptTxt->Mode[2])
		{
			hObject->dwMode = 2;
			if (!ptTxt->HasCollision[2])
				UnitClearCollision(hObject);
		}
	}
}

void __fastcall ObjectModeEventShrineReset(GAME *ptGame, UNIT *hObject)
{
	if (UnitTestObjectSubclassBitZero(hObject))
	{
		UnitRoomAddToChangedList(hObject);
		UnitSetFlag0(hObject, 1);
		UnitSetMode(hObject, 0);
		hObject->uTypeData.ptObjectData->dwShrineUser = 0;
	}
}

void __fastcall ObjectModeEventRegenerate(GAME *ptGame, UNIT *hObject)
{
	BYTE bLeft;
	OBJECTSTXT *ptTypeData;
	BYTE bMax;

	bLeft = hObject->uTypeData.ptObjectData->bKind;
	ptTypeData = UnitGetObjectClassInfoPtr(hObject);

	if (bLeft / ptTypeData->Param[OBJECT_PARAM_WELL_REGEN_PER_MODE] >= ObjectRegenerateModes())
	{
#line 204
		D2ASSERT(bLeft/ptTypeData->Param[OBJECT_PARAM_WELL_REGEN_PER_MODE] < ObjectRegenerateModes());
		return;
	}
	hObject->uTypeData.ptObjectData->bKind = bLeft + 1;
	if (ObjectRegenerateMax(ptTypeData) - bLeft < 0)
	{
		hObject->uTypeData.ptObjectData->bKind = ObjectRegenerateMax(ptTypeData);
#line 211
		D2ASSERT(ObjectRegenerateMax( ptTypeData ) - bLeft >= 0);
		return;
	}
	bMax = ObjectRegenerateMax(ptTypeData);
	bLeft = bLeft + 1;
	if (bLeft <= bMax && bLeft % (BYTE)(bMax / ObjectRegenerateModes()) == 0)
		UnitSetMode(hObject, ObjectRegenerateModes() - bLeft / ptTypeData->Param[OBJECT_PARAM_WELL_REGEN_PER_MODE]);
	UnitRoomAddToChangedList(hObject);
	hObject->dwFlags0 |= 1;
}

void __fastcall PlrModeEventChat(GAME *ptGame, UNIT *hPlayer)
{
	void *ptChatNode;
	DWORD dwFrame;

	if (hPlayer == NULL)
		return;
	ptChatNode = hPlayer->ptChatNode;
	if (ptChatNode == NULL)
		return;
	dwFrame = ChatNodeGetEndFrame(ptChatNode);
	if (dwFrame <= (DWORD)ptGame->nFrame)
	{
		ChatNodeFree(ptGame->pMemPool, ptChatNode);
		hPlayer->ptChatNode = NULL;
		UnitRoomAddToChangedList(hPlayer);
		hPlayer->dwFlags0 |= 256;
		return;
	}
	EventAdd(ptGame, hPlayer, EVENT_CHAT, dwFrame, 0, 0);
}

static __inline void ObjectModeHurtNearPlayers(GAME *ptGame, UNIT *hObject)
{
	GAMEROOM *hRoom;
	OBJECTSTXT *ptTxt;
	COLPOINT tCoord;
	UNIT *hUnit;
	DWORD dwType;
	DWORD dwMode;

	hRoom = UnitGetPathRoom(hObject);
	ptTxt = ObjTblsGetObject(UnitGetClass(hObject));
	UnitGetPosition(hObject, &tCoord);
	for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
	{
		dwType = UnitGetType(hUnit);
		dwMode = UnitGetMode(hUnit);
		if (dwType == UNIT_PLAYER && dwMode != 17 && UnitGetProximityMetric(hObject, hUnit) <= (ptTxt->Param[0] + 1))
			ObjectEvalDamageEnemy(ptGame, hObject, hUnit, TRUE);
	}
}

void __fastcall ObjectModeEventProximity(GAME *ptGame, UNIT *hObject)
{
	D2SEED *ptSeed;

	if (hObject != NULL && UnitGetMode(hObject) == OBJMODE_OPERATING)
		hObject->dwMode = 2;
	ptSeed = ObjectRgnGetSeed(ptGame, UnitGetPathRoom(hObject));
	ObjectModeHurtNearPlayers(ptGame, hObject);
	EventAdd(ptGame, hObject, EVENT_MODEFRAME, SeedRoll(ptSeed, 35) + ptGame->nFrame + 15, 0, 0);
}

void __fastcall ObjectModeEventTrap(GAME *ptGame, UNIT *hObject)
{
	int nLevelId;
	BYTE bAttributes;

	nLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(hObject));
	bAttributes = hObject->uTypeData.ptObjectData->bKind & 127;
	if (bAttributes >= sgnObjectTrapHandlers)
		return;
	if (bAttributes == 8)
	{
		if (nLevelId >= 75)
		{
#line 337
			D2ASSERTCODE(sgObjectTrapHandlers[OBJECT_TRAPPEDFIREBOLT]);
			sgObjectTrapHandlers[OBJECT_TRAPPEDFIREBOLT](ptGame, hObject);
			return;
		}
	}
	else if (bAttributes == 3)
	{
		if (nLevelId < 40 && nLevelId != 25)
		{
#line 348
			D2ASSERTCODE(sgObjectTrapHandlers[OBJECT_TRAPPEDFIREBOLT]);
			sgObjectTrapHandlers[OBJECT_TRAPPEDFIREBOLT](ptGame, hObject);
			return;
		}
	}
	else if (bAttributes == 1 || bAttributes == 4)
	{
		if (nLevelId < 40)
		{
#line 358
			D2ASSERTCODE(sgObjectTrapHandlers[OBJECT_TRAPPEDFIREBOLT]);
			sgObjectTrapHandlers[OBJECT_TRAPPEDFIREBOLT](ptGame, hObject);
			return;
		}
	}
#line 363
	D2ASSERTCODE(sgObjectTrapHandlers[bAttributes]);
	sgObjectTrapHandlers[bAttributes](ptGame, hObject);
}

void __fastcall ObjectModeEventCycle(GAME *ptGame, UNIT *hObject)
{
	DWORD dwMode;
	GAMEROOM *hRoom;
	BOOL fArmed;
	COLPOINT tCoord;
	UNIT *hUnit;
	DWORD dwType;
	DWORD dwUnitMode;
	int nTouched;
	BOOL fWarned;

	dwMode = UnitGetMode(hObject);
	hRoom = UnitGetPathRoom(hObject);
	fArmed = FALSE;
	switch (hObject->uTypeData.ptObjectData->bKind)
	{
	case 0:
		break;
	case 1:
		fArmed = TRUE;
		break;
	case 2:
		if (dwMode)
		{
			UnitSetMode(hObject, 0);
			hObject->uTypeData.ptObjectData->bKind = 0;
		}
	default:
		EventAdd(ptGame, hObject, 3, ptGame->nFrame + 15, 0, 0);
		return;
	}
	UnitGetPosition(hObject, &tCoord);
	fWarned = FALSE;
	nTouched = 0;
	for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
	{
		dwType = UnitGetType(hUnit);
		dwUnitMode = UnitGetMode(hUnit);
		if (dwType == UNIT_PLAYER && dwUnitMode != 17 && UnitGetProximityMetric(hObject, hUnit) <= 0)
		{
			if (fArmed)
			{
				ObjectEvalDamageEnemy(ptGame, hObject, hUnit, FALSE);
				nTouched = 1;
			}
			else
			{
				SUnitSetEvent(hObject, 13, NULL);
				fWarned = TRUE;
			}
		}
	}
	if (fWarned)
	{
		hObject->uTypeData.ptObjectData->bKind = 1;
		EventAdd(ptGame, hObject, 3, ptGame->nFrame + 25, 0, 0);
		return;
	}
	if (fArmed)
	{
		if (nTouched == 1)
		{
			hObject->uTypeData.ptObjectData->bKind = 2;
			UnitSetMode(hObject, 1);
		}
		else
			hObject->uTypeData.ptObjectData->bKind = 0;
		EventAdd(ptGame, hObject, 3, ptGame->nFrame + ((DWORD)(ObjTblsGetObject(UnitGetClass(hObject)))->FrameCnt[1] >> 8) + 1, 0, 0);
		return;
	}
	EventAdd(ptGame, hObject, 3, ptGame->nFrame + 15, 0, 0);
}

void __fastcall ObjectModeEventQuest(GAME *ptGame, UNIT *hObject)
{
	QuestsObjectOperate(ptGame, hObject);
}

void __fastcall ObjectModeEventDrop(GAME *ptGame, UNIT *hObject)
{
	DWORD dwMode;
	OBJECTSTXT *ptTxt;
	OBJOPERATE tOperate;
	BYTE bCount;

	dwMode = UnitGetMode(hObject);
	ptTxt = ObjTblsGetObject(UnitGetClass(hObject));
	switch (dwMode)
	{
	case 1:
		EventAdd(ptGame, hObject, EVENT_AURA, ptGame->nFrame + 10, 0, 0);
		break;
	case 2:
		bCount = hObject->uTypeData.ptObjectData->bKind + 1;
		hObject->uTypeData.ptObjectData->bKind = bCount;
		if (bCount > 1)
		{
			tOperate.ptGame = ptGame;
			tOperate.hObject = hObject;
			tOperate.hPlayer = NULL;
			tOperate.ptSeed = ObjectRgnGetSeed(ptGame, UnitGetPathRoom(hObject));
			tOperate.dwClassId = UnitGetClass(hObject);
			if (ObjectDropOne(&tOperate, 0))
			{
				UnitSetMode(hObject, 3);
				EventAdd(ptGame, hObject, EVENT_AURA, ptGame->nFrame + ((DWORD)ptTxt->FrameCnt[3] >> 8) + 1, 0, 0);
			}
			break;
		}
		ObjectRgnGetSeed(ptGame, UnitGetPathRoom(hObject));
		ObjectModeHurtNearPlayers(ptGame, hObject);
		EventAdd(ptGame, hObject, EVENT_AURA, ptGame->nFrame + 25, 0, 0);
		break;
	case 3:
		UnitSetMode(hObject, 4);
		break;
	}
}

void __fastcall ObjectModeEvent(GAME *ptGame, UNIT *hUnit, int eEventType)
{
#line 560
	D2ASSERTCODE(scpfnEventFunctions[eEventType]);
	scpfnEventFunctions[eEventType](ptGame, hUnit);
}

void __fastcall ObjectModeSendState(UNIT *hObject, CLIENT *ptClient)
{
	BYTE bSubClass;
	BYTE *pbShrine;
	BYTE bCode;
	DWORD dwUser;

	SCmdSendUnitModeValue(ptClient, S2C_UNIT_MODE_DWORD, UNIT_OBJECT, UnitGetId(hObject), 3, (BYTE)UnitReadFlag0(hObject, 2), (WORD)hObject->dwMode);
	bSubClass = (ObjTblsGetObject(UnitGetClass(hObject)))->SubClass;
	if (!bSubClass)
		return;
	if (bSubClass & 4)
	{
		SCmdSendObject(ptClient, hObject);
		return;
	}
	if (UnitGetMode(hObject) == OBJMODE_OPERATING && (bSubClass & 1))
	{
		pbShrine = (BYTE *)UnitGetObjectShrine(hObject);
		bCode = 0;
		if (pbShrine)
			bCode = *pbShrine;
		dwUser = hObject->uTypeData.ptObjectData->dwShrineUser;
		if (dwUser)
			SCmdSendTargetPoint(ptClient, 2, UnitGetId(hObject), 0, 0, dwUser - 1, 0, bCode, 0);
	}
}

void __fastcall ObjectModeSendToClient(GAME *ptGame, UNIT *hObject, CLIENT *ptClient)
{
	if (UnitReadFlag0(hObject, 1))
		ObjectModeSendState(hObject, ptClient);
	if (UnitReadFlag0(hObject, 1024))
		SUnitNpcSendUnitEvent(hObject, ptClient);
	if (UnitReadFlag0(hObject, 256))
		SUnitMsgSendChat(hObject, ptClient);
	if (UnitReadFlag(hObject, 1))
		INVENTORYModeSendItems(ptGame, hObject, ptClient, NULL);
	SUnitMsgSendQueued(hObject, ptClient);
}

static __inline void ObjectModeWarpToPad(UNIT *hPad, UNIT *hPlayer, GAMEROOM *hDest)
{
	COLPOINT tPoint;
	GAMERECT atRect[2];

	UnitGetPosition(hPad, &tPoint);
	if (!CollisnFindSpawnPointNear(hDest, &tPoint, 3, 7177, 0))
		return;
	if (!SUnitMoveToRoom(SUnitGetGame(hPlayer), hPlayer, hDest, tPoint.nX, tPoint.nY, 0, 0))
		return;
	DungeonRoomCopyRects(hDest, atRect);
#line 849
	SCmdSendRoom(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), DungeonRoomGetLevelId(hDest), (WORD)atRect[1].nX, (WORD)atRect[1].nY);
	UnitRoomAddToChangedList(hPlayer);
	UnitSetFlag(hPlayer, 65536);
}

int __fastcall ObjectModeOperateTeleportPad(OBJOPERATE *pObjectParam)
{
	GAMEROOM *hRoom;
	UNIT *hUnit;
	DWORD dwClassId;
	GAMEROOM **phNear;
	int dwNear;
	DWORD i;

	hRoom = UnitGetPathRoom(pObjectParam->hObject);
	if (hRoom == NULL)
		return 0;
	dwClassId = UnitGetClass(pObjectParam->hObject);
	for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
	{
		if (UnitGetType(hUnit) == UNIT_OBJECT && hUnit != pObjectParam->hObject && UnitGetClass(hUnit) == dwClassId)
		{
			ObjectModeWarpToPad(hUnit, pObjectParam->hPlayer, hRoom);
			return 0;
		}
	}
	DungeonRoomGetNear(hRoom, &phNear, &dwNear);
	for (i = 0; i < dwNear; i++)
	{
		if (phNear[i] == hRoom)
			continue;
		for (hUnit = phNear[i]->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
		{
			if (UnitGetType(hUnit) == UNIT_OBJECT && hUnit != pObjectParam->hObject && UnitGetClass(hUnit) == dwClassId)
			{
				ObjectModeWarpToPad(hUnit, pObjectParam->hPlayer, phNear[i]);
				return 0;
			}
		}
	}
	return 0;
}

int __fastcall ObjectModeOperateCow(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptObjTxt;
	if (!UnitGetMode(pObjectParam->hObject))
	{
		ObjectEvalDamageEnemy(pObjectParam->ptGame, pObjectParam->hObject, pObjectParam->hPlayer, FALSE);
		ObjectEvalDamageEnemy(pObjectParam->ptGame, pObjectParam->hObject, pObjectParam->hPlayer, TRUE);
		UnitSetMode(pObjectParam->hObject, 1);
		ptObjTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjTxt->FrameCnt[1] >> 8) + 1, 0, 0);
	}
	return 0;
}

int __fastcall ObjectModeOperateDoor(OBJOPERATE *pObjectParam)
{
	GAMEROOM *hRoom;
	COLPOINT tCoord;
	int nSizeX;
	int nSizeY;
	DWORD dwTick;
	DWORD dwMode;

	hRoom = UnitGetPathRoom(pObjectParam->hObject);
	UnitGetPosition(pObjectParam->hObject, &tCoord);
	nSizeX = UnitGetSizeX(pObjectParam->hObject);
	nSizeY = UnitGetSizeY(pObjectParam->hObject);
	dwTick = GetTickCount();
	dwMode = UnitGetMode(pObjectParam->hObject);
	if (dwTick < pObjectParam->hObject->dwOperateTick + 500)
		return 1;
	switch (dwMode)
	{
	case 6:
		if (!ITEMSModeUseKey(pObjectParam->ptGame, pObjectParam->hPlayer))
		{
			SUnitSetEvent(pObjectParam->hPlayer, 22, pObjectParam->hPlayer);
			return 1;
		}
	case 0:
		UnitClearCollision(pObjectParam->hObject);
		UnitSetMode(pObjectParam->hObject, 2);
		pObjectParam->hObject->dwOperateTick = dwTick;
		return 1;
	case 2:
	case 5:
		if (!CollisnTestArea(hRoom, tCoord.nX, tCoord.nY, nSizeX, nSizeY, 33152))
		{
			UnitSetCollision(pObjectParam->hObject, hRoom, tCoord.nX, tCoord.nY);
			UnitSetMode(pObjectParam->hObject, 0);
			pObjectParam->hObject->dwOperateTick = dwTick;
			return 1;
		}
		if (!CollisnTestArea(hRoom, tCoord.nX, tCoord.nY, nSizeX, nSizeY, 32768))
		{
			if (dwMode == 5)
				return 1;
			UnitSetMode(pObjectParam->hObject, 5);
			pObjectParam->hObject->dwOperateTick = dwTick;
			return 1;
		}
		UnitSetMode(pObjectParam->hObject, 4);
		pObjectParam->hObject->dwOperateTick = dwTick;
		return 1;
	}
	return 1;
}

int __fastcall ObjectModeOperateTrapDoor(OBJOPERATE *pObjectParam)
{
	COLPOINT tCoord;
	UNIT *hUnit;

	UnitGetPathRoom(pObjectParam->hObject);
	UnitGetPosition(pObjectParam->hObject, &tCoord);
	UnitGetSizeX(pObjectParam->hObject);
	UnitGetSizeY(pObjectParam->hObject);
	switch (UnitGetMode(pObjectParam->hObject))
	{
	case OBJMODE_NEUTRAL:
		UnitSetMode(pObjectParam->hObject, 2);
		break;
	case OBJMODE_OPENED:
		for (hUnit = (UnitGetPathRoom(pObjectParam->hObject))->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
		{
			if (UnitGetType(hUnit) == UNIT_ROOMTILE)
				break;
		}
#line 1022
		D2ASSERT(hUnit);
		SUnitWarp(pObjectParam->ptGame, pObjectParam->hPlayer, hUnit);
		break;
	}
	return 1;
}

int __fastcall ObjectModeOperateStairs(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptObjTxt;
	GAMEROOM *hRoom;
	COLPOINT tCoord;
	UNIT *hUnit;
	GAMEROOM **phNear;
	int dwNear;
	DWORD i;

	hRoom = UnitGetPathRoom(pObjectParam->hObject);
	UnitGetPosition(pObjectParam->hObject, &tCoord);
	UnitGetSizeX(pObjectParam->hObject);
	UnitGetSizeY(pObjectParam->hObject);
	switch (UnitGetMode(pObjectParam->hObject))
	{
	case OBJMODE_NEUTRAL:
		UnitSetMode(pObjectParam->hObject, 1);
		ptObjTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjTxt->FrameCnt[1] >> 8) + 1, 0, 0);
		break;
	case OBJMODE_OPENED:
		for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
		{
			if (UnitGetType(hUnit) == UNIT_ROOMTILE)
			{
				SUnitWarp(pObjectParam->ptGame, pObjectParam->hPlayer, hUnit);
				return 1;
			}
		}
#line 1069
		D2ASSERT(hRoom);
		DungeonRoomGetNear(hRoom, &phNear, &dwNear);
		for (i = 0; i < dwNear; i++)
		{
			if (phNear[i] == hRoom)
				continue;
			for (hUnit = phNear[i]->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
			{
				if (UnitGetType(hUnit) == UNIT_ROOMTILE)
				{
					SUnitWarp(pObjectParam->ptGame, pObjectParam->hPlayer, hUnit);
					return 1;
				}
			}
		}
		break;
	}
	return 1;
}

int __fastcall ObjectModeOperateTimedGate(OBJOPERATE *pObjectParam)
{
	GAMEROOM *hRoom;
	COLPOINT tCoord;
	int nSizeX;
	int nSizeY;
	DWORD dwTick;
	DWORD dwMode;
	OBJECTSTXT *ptTxt;

	hRoom = UnitGetPathRoom(pObjectParam->hObject);
	UnitGetPosition(pObjectParam->hObject, &tCoord);
	nSizeX = UnitGetSizeX(pObjectParam->hObject);
	nSizeY = UnitGetSizeY(pObjectParam->hObject);
	dwTick = GetTickCount();
	dwMode = UnitGetMode(pObjectParam->hObject);
	if (dwTick < pObjectParam->hObject->dwOperateTick + 500)
		return 1;
	ptTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	switch (dwMode)
	{
	case 0:
		UnitClearCollision(pObjectParam->hObject);
		UnitSetMode(pObjectParam->hObject, 1);
		pObjectParam->hObject->dwOperateTick = dwTick;
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, ((DWORD)ptTxt->FrameCnt[1] >> 8) + pObjectParam->ptGame->nFrame + 1, 0, 0);
		break;
	case 2:
		UnitSetCollision(pObjectParam->hObject, hRoom, tCoord.nX, tCoord.nY);
		UnitSetMode(pObjectParam->hObject, 0);
		pObjectParam->hObject->dwOperateTick = dwTick;
		break;
	}
	return 1;
}

int __fastcall ObjectModeOperateStairsR(OBJOPERATE *pObjectParam)
{
	WORD wMode = (WORD)UnitGetMode(pObjectParam->hObject);

	if (wMode == 0)
		return 0;
	if (wMode == 2)
		return ObjectModeOperateStairs(pObjectParam);
	return 0;
}

int __fastcall ObjectModeOperateSlimeDoor(OBJOPERATE *pObjectParam)
{
	DWORD dwMode;
	int fSelectable;

	if (!UnitGetMode(pObjectParam->hObject))
	{
		UnitSetMode(pObjectParam->hObject, 1);
		UnitClearCollision(pObjectParam->hObject);
		dwMode = UnitGetMode(pObjectParam->hObject);
		fSelectable = (ObjTblsGetObject(pObjectParam->dwClassId))->Selectable[dwMode];
		if (pObjectParam->hObject != NULL)
		{
			if (fSelectable)
				pObjectParam->hObject->dwFlags0 |= 2;
			else
				pObjectParam->hObject->dwFlags0 &= ~2;
		}
		if ((ObjTblsGetObject(pObjectParam->dwClassId))->Mode[2])
			EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)(ObjTblsGetObject(pObjectParam->dwClassId))->FrameCnt[1] >> 8) + 1, 0, 0);
	}
	return 1;
}

static void __fastcall ObjectModeSpawnRegionMonster(OBJOPERATE *pObjectParam, int nClass, int nMode);

void __fastcall ObjectModeTrapRegionMonster(GAME *ptGame, UNIT *hObject)
{
	OBJOPERATE tOperate;
	int nCount;
	int nClass;

	tOperate.ptSeed = ObjectRgnGetSeed(ptGame, UnitGetPathRoom(hObject));
	tOperate.hObject = hObject;
	tOperate.ptGame = ptGame;
	nCount = (SeedStep(tOperate.ptSeed) & 1) + 1;
	nClass = ObjectRgnGetMonClass(&tOperate);
	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return;
	for (; nCount > 0; nCount--)
		ObjectModeSpawnRegionMonster(&tOperate, nClass, 8);
}

static void __fastcall ObjectModeSpawnRegionMonster(OBJOPERATE *pObjectParam, int nClass, int nMode)
{
	GAMEROOM *hRoom;
	UNIT *hMonster;

	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return;
	hRoom = UnitGetPathRoom(pObjectParam->hObject);
	if (nClass == 234 && hRoom && !DrlgGetActNum(DungeonRoomGetLevelId(hRoom)))
		return;
	hMonster = MonsterSpawnFromPopulation(pObjectParam->ptGame, pObjectParam->hObject, nClass, nMode, -1, 0);
	if (hMonster)
		return;
	hMonster = MonsterSpawnFromPopulation(pObjectParam->ptGame, pObjectParam->hObject, nClass, nMode, 1, 0);
	if (hMonster)
		return;
	MonsterSpawnFromPopulation(pObjectParam->ptGame, pObjectParam->hObject, nClass, nMode, 3, 0);
}

void __fastcall ObjectModeTrapFire(GAME *ptGame, UNIT *hObject)
{
	COLPOINT tCoord;
	GAMEROOM *hRoom;
	UNIT *hFire;
	GAMERECT atRect[2];
	int nX;

	UnitGetPosition(hObject, &tCoord);
	hRoom = UnitGetPathRoom(hObject);
	hFire = SUnitCreate(UNIT_OBJECT, 162, tCoord.nX, tCoord.nY, ptGame, hRoom, 1, 1, 0);
	if (hFire)
		SUnitSetObjectFlags(hFire, 2);
	DungeonRoomCopyRects(hRoom, atRect);
	nX = tCoord.nX + 1;
	if (nX >= atRect[0].nX && nX < atRect[0].nX + atRect[0].nWidth)
	{
		hFire = SUnitCreate(UNIT_OBJECT, 160, nX, tCoord.nY, ptGame, UnitGetPathRoom(hObject), 1, 1, 0);
		SUnitSetObjectFlags(hFire, 2);
	}
}

static __inline void ObjectModeSpawnTrapMonster(GAME *ptGame, UNIT *hObject, int nMonster)
{
	GAMEROOM *hRoom;
	COLPOINT tPoint;

	UnitGetPosition(hObject, &tPoint);
	if (!MonsterSpawnAt(ptGame, UnitGetPathRoom(hObject), tPoint.nX, tPoint.nY, nMonster, 1, 136))
	{
		CollisnFindFreeArea(UnitGetPathRoom(hObject), &tPoint, 0, 16145, &hRoom);
		if (hRoom)
			MonsterSpawn(ptGame, hRoom, tPoint.nX, tPoint.nY, nMonster, 1, 3, 8);
	}
}

void __fastcall ObjectModeTrapChainLightning(GAME *ptGame, UNIT *hObject)
{
	ObjectModeSpawnTrapMonster(ptGame, hObject, 330);
}

void __fastcall ObjectModeTrapFireBolt(GAME *ptGame, UNIT *hObject)
{
	ObjectModeSpawnTrapMonster(ptGame, hObject, 326);
}

void __fastcall ObjectModeTrapPoison(GAME *ptGame, UNIT *hObject)
{
	ObjectModeSpawnTrapMonster(ptGame, hObject, 329);
}

void __fastcall ObjectModeTrapNova(GAME *ptGame, UNIT *hObject)
{
	ObjectModeSpawnTrapMonster(ptGame, hObject, 369);
}

void __fastcall ObjectModeOperateTowerChest(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptTxt;
	COLPOINT tCoord;
	DWORD dwCode;
	int nLevel;

	if (UnitGetMode(pObjectParam->hObject))
		return;
	ptTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	UnitGetPosition(pObjectParam->hObject, &tCoord);
	ObjectDropOne(pObjectParam, 4);
	ObjectDropOne(pObjectParam, 4);
	ObjectDropOne(pObjectParam, 4);
	dwCode = ITEMSGetHealingPotion(pObjectParam->hObject);
#line 1412
	D2ASSERT(dwCode);
	pObjectParam->hObject->dwDropItemCode = dwCode;
	ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, TRUE);
	ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, TRUE);
	dwCode = ITEMSGetManaPotion(pObjectParam->hObject);
#line 1417
	D2ASSERT(dwCode);
	pObjectParam->hObject->dwDropItemCode = dwCode;
	ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, TRUE);
	ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, TRUE);
	if (ptTxt->Mode[1])
	{
		UnitSetMode(pObjectParam->hObject, 1);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptTxt->FrameCnt[1] >> 8) + 1, 0, 0);
	}
	else
		UnitSetMode(pObjectParam->hObject, 2);
	UnitClearFlag0(pObjectParam->hObject, 2);
}

static void __fastcall ObjectModeTrapSetOff(OBJOPERATE *pObjectParam, BYTE bTrapType)
{
	int nClass;
	GAMEROOM *hRoom;

	if (bTrapType >= sgnObjectTrapHandlers || !sgObjectTrapHandlers[bTrapType])
		return;
#line 1372
	D2ASSERTCODE(sgObjectTrapHandlers[bTrapType]);
	if (sgObjectTrapHandlers[bTrapType] == ObjectModeTrapRegionMonster)
	{
		nClass = ObjectRgnGetMonClass(pObjectParam);
		hRoom = UnitGetPathRoom(pObjectParam->hObject);
		if (nClass == 234 && hRoom && !DrlgGetActNum(DungeonRoomGetLevelId(hRoom)))
			return;
	}
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 4, pObjectParam->ptGame->nFrame + 35, 0, 0);
	SUnitSetEvent(pObjectParam->hObject, 13, NULL);
}

int __fastcall ObjectModeOperateChest(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptTxt;
	int nExtra;
	BOOL fUnlocked;
	BYTE bAttributes;
	DWORD dwTries;
	COLPOINT tCoord;
	BOOL fSpecial;
	int nMode;
	int nRoll;
	int nKept;
	int nMade;
	int i;
	int nGold;
	UNIT *hItem;
	DWORD dwKept;
	DWORD j;

	if (UnitGetMode(pObjectParam->hObject))
		return 1;
	DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
	ptTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	nExtra = 0;
	bAttributes = pObjectParam->hObject->uTypeData.ptObjectData->bKind;
	if (bAttributes & 128)
	{
		fUnlocked = TRUE;
		if (UnitGetClass(pObjectParam->hPlayer) != 6)
			fUnlocked = ITEMSModeUseKey(pObjectParam->ptGame, pObjectParam->hPlayer);
		if (!fUnlocked)
		{
			SUnitSetEvent(pObjectParam->hPlayer, 22, pObjectParam->hPlayer);
			return 1;
		}
		SUnitSetEvent(pObjectParam->hPlayer, 11, pObjectParam->hPlayer);
#line 1476
		SUnitNpcSendUnitEvent(pObjectParam->hPlayer, SUnitGetClient(pObjectParam->hPlayer, D2_THIS_FILE, __LINE__));
		nExtra = 1;
	}
	dwTries = nExtra + 1;
	UnitGetPosition(pObjectParam->hObject, &tCoord);
	fSpecial = FALSE;
	if (SUnitGetObjectFlags(pObjectParam->hObject) & 1)
	{
		fSpecial = TRUE;
		if (SeedRoll(pObjectParam->ptSeed, 100) < 5)
			nMode = 6;
		else
			nMode = 4;
	}
	else
		nMode = 0;
	if (UnitGetClass(pObjectParam->hObject) == OBJECT_SPARKLYCHEST)
	{
		nKept = 0;
		nMade = 0;
		nRoll = SeedRoll(pObjectParam->ptSeed, 10000);
		if (nRoll < 200)
		{
			hItem = ObjectDropOne(pObjectParam, 7);
			if (hItem)
			{
				if (ITEMSTestModTypeMagicOrAbove(hItem))
					goto done;
				hItem = ObjectDropOne(pObjectParam, 7);
				if (hItem && ITEMSTestModTypeMagicOrAbove(hItem))
					goto done;
			}
		}
		else if (nRoll < 600)
		{
			hItem = ObjectDropOne(pObjectParam, 5);
			if (hItem)
			{
				if (ITEMSTestModTypeMagicOrAbove(hItem))
					goto done;
				hItem = ObjectDropOne(pObjectParam, 5);
				if (hItem && ITEMSTestModTypeMagicOrAbove(hItem))
					goto done;
			}
		}
		else if (nRoll < 1200)
		{
			hItem = ObjectDropOne(pObjectParam, 6);
			if (hItem)
			{
				if (ITEMSTestModTypeMagicOrAbove(hItem))
					goto done;
				hItem = ObjectDropOne(pObjectParam, 6);
				if (hItem && ITEMSTestModTypeMagicOrAbove(hItem))
					goto done;
			}
		}
		else if (nRoll < 3200)
		{
			for (i = 0; ; )
			{
				hItem = ObjectDropOne(pObjectParam, 4);
				if (hItem)
				{
					if (ITEMSTestModTypeMagicOrAbove(hItem))
						nKept++;
					nMade++;
				}
				if (nKept >= 3 || ++i >= 10)
					break;
			}
			if (!nMade) ; else
				goto done;
		}
		else if (nRoll < 6200)
		{
			for (i = 0; ; )
			{
				hItem = ObjectDropOne(pObjectParam, 4);
				if (hItem)
				{
					if (ITEMSTestModTypeMagicOrAbove(hItem))
						nKept++;
					else
						nMade++;
				}
				if (nKept >= 2 || ++i >= 10)
					break;
			}
			if (!nMade)
			{
				if (ObjectDropOne(pObjectParam, 0))
					nMade = 1;
			}
			else if (nMade >= 7)
				goto done;
			for (nGold = 7 - nMade; nGold > 0; nGold--)
				SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, 543452263, 0);
			goto done;
		}
		for (i = 0; i < 10; i++)
		{
			hItem = ObjectDropOne(pObjectParam, 4);
			if (hItem)
			{
				if (ITEMSTestModTypeMagicOrAbove(hItem))
					break;
				nMade++;
			}
		}
		if (nMade < 4)
		{
			for (i = 4 - nMade; i > 0; i--)
				ObjectDropOne(pObjectParam, 0);
		}
		for (i = 5; i; i--)
			SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, 543452263, 0);
		for (i = 2; i; i--)
			SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, 540242024, 0);
		for (i = 2; i; i--)
			SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, 540242029, 0);
	}
	else
	{
		if (SeedRoll(pObjectParam->ptSeed, 100) < 25 && !fSpecial && !(bAttributes & 128))
			goto done;
		dwKept = 0;
		for (j = 0; j < dwTries; j++)
		{
			hItem = ObjectDropOne(pObjectParam, nMode);
			if (hItem && ITEMSTestModTypeMagicOrAbove(hItem))
				dwKept++;
		}
		if (fSpecial && !dwKept)
		{
			for (j = 0; j < 10; j++)
			{
				hItem = ObjectDropOne(pObjectParam, nMode);
				if (hItem && ITEMSTestModTypeMagicOrAbove(hItem))
					break;
			}
		}
	}
done:
	if (ptTxt->Mode[1])
	{
		UnitSetMode(pObjectParam->hObject, 1);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptTxt->FrameCnt[1] >> 8) + 1, 0, 0);
	}
	else
		UnitSetMode(pObjectParam->hObject, 2);
	UnitClearFlag0(pObjectParam->hObject, 2);
	if (pObjectParam->hObject->dwDropItemCode)
		{
			int nLevel;
			ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, TRUE);
		}
	ObjectModeTrapSetOff(pObjectParam, bAttributes & 127);
	return 1;
}

int __fastcall ObjectModeOperateObelisk(OBJOPERATE *pObjectParam)
{
	UNIT *hTrade;
	CLIENT *ptClient;
	void *hInventory;
	void *hNode;
	UNIT *hItem;
	SCMDITEMSTATE tPacket;
	BOOL fFound;

	hTrade = SUnitGetInteractUnit(pObjectParam->ptGame, pObjectParam->hPlayer);
#line 1756
	ptClient = SUnitGetClient(pObjectParam->hPlayer, D2_THIS_FILE, __LINE__);
	switch (UnitGetMode(pObjectParam->hObject))
	{
	case OBJMODE_NEUTRAL:
		if (PlayerIsBusy(pObjectParam->hPlayer) == 1)
			break;
		hInventory = (pObjectParam->hPlayer)->ptInventory;
#line 1731
		D2ASSERT(hInventory);
		fFound = FALSE;
		for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode; hNode = INVENTORYNodeGetNext(hNode))
		{
			hItem = INVENTORYNodeGetKeyA(hNode);
			if (ITEMSIsA(hItem, ITEMTYPE_GEM))
			{
				fFound = TRUE;
				break;
			}
		}
		if (!fFound)
		{
			SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
			return 1;
		}
		SUnitSetInteract(pObjectParam->hPlayer, 2, UnitGetId(pObjectParam->hObject));
		UnitSetMode(pObjectParam->hObject, 3);
		tPacket.bCmd = 88;
		tPacket.dwUnitId = UnitGetId(pObjectParam->hObject);
		tPacket.bState = 0;
		SCmdSendUseItemState(ptClient, &tPacket);
		break;
	case OBJMODE_SPECIAL1:
		if (hTrade == pObjectParam->hObject)
		{
			SUnitResetInteract(pObjectParam->hPlayer);
			UnitSetMode(pObjectParam->hObject, 1);
			return 1;
		}
		break;
	}
	return 1;
}

void __fastcall ObjectModeShrineRefillLife(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	int nLife;
	int nDelta;

	nLife = StatsUnitGetValue(pObjectParam->hPlayer, STATS_HITPOINTS, 0);
	nDelta = StatsUnitCalcMaxHp(pObjectParam->hPlayer) - nLife;
	if (nDelta)
		StatsUnitAddValue(pObjectParam->hPlayer, STATS_HITPOINTS, nDelta, 0);
}

void __fastcall ObjectModeShrineRefillMana(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	int nMana;
	int nDelta;

	nMana = StatsUnitGetValue(pObjectParam->hPlayer, STATS_MANA, 0);
	nDelta = StatsUnitCalcMaxMana(pObjectParam->hPlayer) - nMana;
	if (nDelta)
		StatsUnitAddValue(pObjectParam->hPlayer, STATS_MANA, nDelta, 0);
}

void __fastcall ObjectModeShrineRefill(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	int nValue;
	int nDelta;

	nValue = StatsUnitGetValue(pObjectParam->hPlayer, STATS_HITPOINTS, 0);
	nDelta = StatsUnitCalcMaxHp(pObjectParam->hPlayer) - nValue;
	if (nDelta)
		StatsUnitAddValue(pObjectParam->hPlayer, STATS_HITPOINTS, nDelta, 0);
	nValue = StatsUnitGetValue(pObjectParam->hPlayer, STATS_MANA, 0);
	nDelta = StatsUnitCalcMaxMana(pObjectParam->hPlayer) - nValue;
	if (nDelta)
		StatsUnitAddValue(pObjectParam->hPlayer, STATS_MANA, nDelta, 0);
}

void __fastcall ObjectModeShrineLifeToMana(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	DWORD dwTaken;

	dwTaken = StatsUnitGetValue(pObjectParam->hPlayer, STATS_HITPOINTS, 0) >> 8;
	dwTaken = ((ptShrineData->Arg0 * dwTaken) / 100) << 8;
	StatsUnitAddValue(pObjectParam->hPlayer, STATS_HITPOINTS, -(int)dwTaken, 0);
	StatsUnitAddValue(pObjectParam->hPlayer, STATS_MANA, (ptShrineData->Arg1 * dwTaken) / 100, 0);
}

void __fastcall ObjectModeShrineManaToLife(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	DWORD dwTaken;

	dwTaken = StatsUnitGetValue(pObjectParam->hPlayer, STATS_MANA, 0);
	dwTaken = (ptShrineData->Arg0 * dwTaken) / 100;
	StatsUnitAddValue(pObjectParam->hPlayer, STATS_MANA, -(int)dwTaken, 0);
	StatsUnitAddValue(pObjectParam->hPlayer, STATS_HITPOINTS, (ptShrineData->Arg1 * dwTaken) / 100, 0);
}

void __fastcall ObjectModeShrineReverse(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	char *pszName;

	pszName = (char *)UnitGetPlrInfo(pObjectParam->hPlayer);
	if (pszName)
		strncpy(pszName, _strrev(pszName), 16);
}

void __fastcall ObjectModeShrinePortal(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	GAMEROOM *hRoom;
	COLPOINT tPoint;
	BYTE bAct;
	DWORD dwTownLevelId;

	hRoom = UnitGetPathRoom(pObjectParam->hPlayer);
	UnitGetPosition(pObjectParam->hPlayer, &tPoint);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	dwTownLevelId = DungeonActGetTownLevelId(bAct);
	if (CollisnFindSpawnPointNear(UnitGetPathRoom(pObjectParam->hPlayer), &tPoint, 3, 7177, 0))
		SkillsOpenPortal(pObjectParam->ptGame, pObjectParam->hPlayer, hRoom, tPoint.nX + 5, tPoint.nY + 5, dwTownLevelId, 0, 59, 0);
}

static BOOL __fastcall ObjectModeCreateGem(GAME *ptGame, UNIT *hPlayer, int nItemIndex, UNIT *hOldItem)
{
	DWORD dwFlags;
	COLPOINT tSpawn;
	COLPOINT tCoord;
	GAMEROOM *hRoom;
	ITEMCREATE tCreate;
	UNIT *hItem;
	BOOL bResult;

	bResult = FALSE;
	UnitGetPosition(hPlayer, &tCoord);
	hRoom = ITEMSFindDropSpot(UnitGetPathRoom(hPlayer), &tCoord, &tSpawn, 1);
	if (hRoom)
	{
		memset(&tCreate, 0, sizeof(ITEMCREATE));
		tCreate.hSpawner = NULL;
		tCreate.ptSeed = NULL;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.dwClassId = nItemIndex;
		tCreate.ptGame = ptGame;
		tCreate.dwMode = 3;
		tCreate.nX = tSpawn.nX;
		tCreate.nY = tSpawn.nY;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 2;
		tCreate.hRoom = hRoom;
		tCreate.nLevel = ITEMSGetUnitLevel(hPlayer, LEVEL_ID_NONE);
		hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		StatsUnitSetValue(hItem, STATS_QUANTITY, 1, 0);
		UnitRoomAddToChangedList(hItem);
		UnitSetFlag0(hItem, 1);
		bResult = TRUE;
		if (hOldItem)
		{
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, TRUE);
			ITEMSDataSetPreviousPage(hOldItem, ITEMSDataGetPage(hOldItem));
#line 2047
			SCmdSendItemFromGrid(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hPlayer, hOldItem, dwFlags);
			ITEMSModeRemoveGridItem(ptGame, hPlayer, hOldItem, FALSE);
		}
	}
	return bResult;
}

void __fastcall ObjectModeShrineGem(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	void *hInventory;
	UNIT *hItem;
	BOOL fDone;
	DWORD dwBetterGem;
	int nBetterGemIndex;
	DWORD dwCode;
	int nNewGemIndex;

	hInventory = (pObjectParam->hPlayer)->ptInventory;
	hItem = INVENTORYFindGridItemByType(hInventory, 20, 0);
	fDone = FALSE;
	while (hItem)
	{
		if (fDone)
			return;
		dwBetterGem = (ItemTblsGetItemStats(UnitGetClass(hItem)))->BetterGem;
		if (dwBetterGem != 544108398)
		{
			nBetterGemIndex = ItemTblsFindItemIndexByCode(dwBetterGem);
#line 2067
			D2ASSERT(nBetterGemIndex != -1);
			if (ObjectModeCreateGem(pObjectParam->ptGame, pObjectParam->hPlayer, nBetterGemIndex, hItem))
			{
				fDone = TRUE;
				hItem = NULL;
			}
		}
		hItem = INVENTORYFindGridItemByType(hInventory, 20, hItem);
	}
	if (fDone)
		return;
	switch (SeedRoll(&(pObjectParam->hPlayer)->tSeed, 6))
	{
	case 0:
		dwCode = 544695143;
		break;
	case 1:
		dwCode = 544367463;
		break;
	case 2:
		dwCode = 543646567;
		break;
	case 3:
		dwCode = 543318887;
		break;
	case 4:
		dwCode = 544826215;
		break;
	default:
		dwCode = 544629607;
		break;
	}
	nNewGemIndex = ItemTblsFindItemIndexByCode(dwCode);
#line 2108
	D2ASSERT(nNewGemIndex != -1);
	ObjectModeCreateGem(pObjectParam->ptGame, pObjectParam->hPlayer, nNewGemIndex, NULL);
}

void __fastcall ObjectModeShrineExploding(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	GAMEROOM *hRoom;
	int nX;
	int nY;
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	UNIT *hUnit;
	int nLife;
	int i;
	int nOuter;
	int nInner;
	MISSILECREATE tCreate;
	int nLevel;

	hRoom = UnitGetPathRoom(pObjectParam->hObject);
	nX = UnitReadX(pObjectParam->hObject);
	nY = UnitReadY(pObjectParam->hObject);
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.nY = nY;
	tArgs.nDistance = ptShrineData->Arg1;
	tArgs.dwFlags = 1411;
	tArgs.nX = nX;
	UnitFindsInit(pObjectParam->ptGame->pMemPool, &tFind, hRoom, nX, nY, ptShrineData->Arg1, (DWORD)ObjectModeShrineExplodingTest, &tArgs);
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		hUnit = tFind.phUnitsArray[i];
		if (hUnit && (UnitGetType(hUnit) == UNIT_MONSTER || UnitGetType(hUnit) == UNIT_PLAYER) && !SUnitIsDead(hUnit))
		{
			nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) >> 8;
			StatsUnitAddValue(hUnit, STATS_HITPOINTS, (ptShrineData->Arg0 * nLife / -100) << 8, 0);
		}
	}
	UnitFindsFreeArray(&tFind);
	for (nOuter = 1; nOuter < 5; nOuter++)
	{
		for (nInner = 1; nInner < 5; nInner++)
		{
			memset(&tCreate, 0, sizeof(MISSILECREATE));
			tCreate.dwFlags = 3;
			tCreate.nX = UnitReadX(pObjectParam->hObject);
			tCreate.nY = UnitReadY(pObjectParam->hObject);
			if (nOuter & 1)
				tCreate.nDX = nOuter * 5;
			else
				tCreate.nDX = nOuter * -5;
			if (nInner & 1)
				tCreate.nDY = nInner * 5;
			else
				tCreate.nDY = nInner * -5;
			tCreate.hSource = pObjectParam->hPlayer;
			tCreate.eMissile = 62;
			nLevel = StatsUnitGetValue(pObjectParam->hPlayer, STATS_LEVEL, 0) / 5;
			if (nLevel < 1)
				nLevel = 1;
			else if (nLevel > 8)
				nLevel = 8;
			tCreate.nLevel = nLevel;
			MissilesCreate(pObjectParam->ptGame, &tCreate);
		}
	}
}

BOOL __fastcall ObjectModeShrineExplodingTest(UNIT *hUnit)
{
	BOOL bResult = TRUE;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		if (MonsterUnitTestFieldC(hUnit))
			bResult = FALSE;
	}
	else if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		if (!UnitGetMode(hUnit) || UnitGetMode(hUnit) == 17)
			bResult = FALSE;
	}
	else
		bResult = FALSE;
	return bResult;
}

void __fastcall ObjectModeShrineMonster(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	UNIT *hMonster;

	hMonster = UnitFindsFindNearestUnit(pObjectParam->hPlayer, (UnitReadX(pObjectParam->hPlayer)), (UnitReadY(pObjectParam->hPlayer)), 0, (int (__fastcall *)(UNIT *,unsigned long))ObjectModeShrineMonsterTest);
	if (hMonster)
		MonsterUniqueMakeUnique(pObjectParam->ptGame, hMonster);
}

BOOL __fastcall ObjectModeShrineMonsterTest(UNIT *hUnit, UNIT *hPlayer)
{
	MONSTATS2TXT *ptStats2;
	MONSTERDATA *ptMonster;
	MONSTATS *ptStats;

	if (hUnit == hPlayer)
		return FALSE;
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (StatsUnitsTestSameAlignment(hPlayer, hUnit) == 1)
		return FALSE;
	if (StatsUnitGetAlignment(hUnit))
		return FALSE;
	if (MonsterUnitTestFieldC(hUnit))
		return FALSE;
	if (UnitGetMode(hUnit) != 1 && UnitGetMode(hUnit) != 2)
		return FALSE;
	if (!MonStats2ReadMode(UnitGetClass(hUnit), MONMODE_WALK))
		return FALSE;
	ptStats2 = MonStats2GetRec(UnitGetClass(hUnit));
	if (ptStats2 == NULL || !ptStats2->Height)
		return FALSE;
	ptMonster = UnitReadMonsterData(hUnit);
	ptStats = ptMonster != NULL ? ptMonster->ptMonStats : NULL;
	if (ptStats == NULL)
		return FALSE;
	if (MonsterRegionUnitIsBoss(ptStats, hUnit))
		return FALSE;
	if (MonsterUnitTestBoss(hUnit))
		return FALSE;
	return !MonsterUniqueTestFlags(hUnit, 31);
}

void __fastcall ObjectModeShrineItemsOpm(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	D2SEED *ptSeed;
	int nCount;
	int i;
	int nItemIndex;
	COLPOINT tSpawn;
	int anDY[6];
	int anDX[6];
	COLPOINT tCoord;
	GAMEROOM *hRoom;
	UNIT *hItem;
	int nLevel;

	ptSeed = &pObjectParam->hObject->tSeed;
	nCount = ptShrineData->Arg0 + SeedRoll(ptSeed, ptShrineData->Arg1 - ptShrineData->Arg0);

	for (i = 0; i < nCount; i++)
	{
		nItemIndex = ItemTblsFindItemIndexByCode(544043119);
#line 2210
		D2ASSERT(nItemIndex != -1);
		UnitGetPosition(pObjectParam->hPlayer, &tCoord);
		hRoom = ITEMSFindDropSpot(UnitGetPathRoom(pObjectParam->hPlayer), &tCoord, &tSpawn, 1);
		if (hRoom)
		{
			ITEMCREATE tCreate;
			memset(&tCreate, 0, sizeof(ITEMCREATE));
			tCreate.hSpawner = NULL;
			tCreate.ptSeed = NULL;
			tCreate.ptGame = pObjectParam->ptGame;
			tCreate.wVersion = pObjectParam->ptGame->wField50New;
			tCreate.dwMode = 3;
			tCreate.dwClassId = nItemIndex;
			tCreate.nX = tSpawn.nX;
			tCreate.nY = tSpawn.nY;
			tCreate.hRoom = hRoom;
			tCreate.wCreateFlags = 1;
			tCreate.dwQuality = 0;
			tCreate.nLevel = ITEMSGetUnitLevel(pObjectParam->hPlayer, LEVEL_ID_NONE);
			tCreate.nForceQuantity = 1;
			hItem = ITEMSCreateFromRecord(pObjectParam->ptGame, &tCreate, FALSE);
			StatsUnitSetValue(hItem, STATS_QUANTITY, 1, 0);
			UnitRoomAddToChangedList(hItem);
			UnitSetFlag0(hItem, 1);
		}
	}
	anDX[0] = -6;
	anDX[1] = -6;
	anDX[2] = 0;
	anDX[3] = 0;
	anDX[4] = 6;
	anDX[5] = 6;
	anDY[0] = 6;
	anDY[1] = -6;
	anDY[2] = 6;
	anDY[3] = -6;
	anDY[4] = 6;
	anDY[5] = -6;
	for (i = 0; i < 6; i++)
	{
		MISSILECREATE tMissile;
		memset(&tMissile, 0, sizeof(MISSILECREATE));
		tMissile.dwFlags = 1312;
		tMissile.nX = UnitReadX(pObjectParam->hObject);
		tMissile.nY = UnitReadY(pObjectParam->hObject);
		tMissile.nDX = anDX[i] + tMissile.nX;
		tMissile.nDY = anDY[i] + tMissile.nY;
		tMissile.hSource = pObjectParam->hPlayer;
		tMissile.hSpawnLocation = pObjectParam->hObject;
		tMissile.field_24 = 1;
		tMissile.eMissile = 45;
		nLevel = StatsUnitGetValue(pObjectParam->hPlayer, STATS_LEVEL, 0) / 5;
		if (nLevel < 1)
			nLevel = 1;
		else if (nLevel > 8)
			nLevel = 8;
		tMissile.nLevel = nLevel;
		MissilesCreate(pObjectParam->ptGame, &tMissile);
	}
}

void __fastcall ObjectModeShrineItemsGpm(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	D2SEED *ptSeed;
	int nCount;
	int i;
	int nItemIndex;
	COLPOINT tSpawn;
	int anDY[6];
	int anDX[6];
	COLPOINT tCoord;
	GAMEROOM *hRoom;
	UNIT *hItem;
	int nLevel;

	ptSeed = &pObjectParam->hObject->tSeed;
	nCount = ptShrineData->Arg0 + SeedRoll(ptSeed, ptShrineData->Arg1 - ptShrineData->Arg0);

	for (i = 0; i < nCount; i++)
	{
		nItemIndex = ItemTblsFindItemIndexByCode(544043111);
#line 2276
		D2ASSERT(nItemIndex != -1);
		UnitGetPosition(pObjectParam->hPlayer, &tCoord);
		hRoom = ITEMSFindDropSpot(UnitGetPathRoom(pObjectParam->hPlayer), &tCoord, &tSpawn, 1);
		if (hRoom)
		{
			ITEMCREATE tCreate;
			memset(&tCreate, 0, sizeof(ITEMCREATE));
			tCreate.hSpawner = NULL;
			tCreate.ptSeed = NULL;
			tCreate.ptGame = pObjectParam->ptGame;
			tCreate.wVersion = pObjectParam->ptGame->wField50New;
			tCreate.dwMode = 3;
			tCreate.dwClassId = nItemIndex;
			tCreate.nX = tSpawn.nX;
			tCreate.nY = tSpawn.nY;
			tCreate.hRoom = hRoom;
			tCreate.wCreateFlags = 1;
			tCreate.dwQuality = 0;
			tCreate.nLevel = ITEMSGetUnitLevel(pObjectParam->hPlayer, LEVEL_ID_NONE);
			tCreate.nForceQuantity = 1;
			hItem = ITEMSCreateFromRecord(pObjectParam->ptGame, &tCreate, FALSE);
			StatsUnitSetValue(hItem, STATS_QUANTITY, 1, 0);
			UnitRoomAddToChangedList(hItem);
			UnitSetFlag0(hItem, 1);
		}
	}
	anDX[0] = -6;
	anDX[1] = -6;
	anDX[2] = 0;
	anDX[3] = 0;
	anDX[4] = 6;
	anDX[5] = 6;
	anDY[0] = 6;
	anDY[1] = -6;
	anDY[2] = 6;
	anDY[3] = -6;
	anDY[4] = 6;
	anDY[5] = -6;
	for (i = 0; i < 6; i++)
	{
		MISSILECREATE tMissile;
		memset(&tMissile, 0, sizeof(MISSILECREATE));
		tMissile.dwFlags = 1312;
		tMissile.nX = UnitReadX(pObjectParam->hObject);
		tMissile.nY = UnitReadY(pObjectParam->hObject);
		tMissile.nDX = anDX[i] + tMissile.nX;
		tMissile.nDY = anDY[i] + tMissile.nY;
		tMissile.hSource = pObjectParam->hPlayer;
		tMissile.hSpawnLocation = pObjectParam->hObject;
		tMissile.field_24 = 1;
		tMissile.eMissile = 48;
		nLevel = StatsUnitGetValue(pObjectParam->hPlayer, STATS_LEVEL, 0) / 5;
		if (nLevel < 1)
			nLevel = 1;
		else if (nLevel > 8)
			nLevel = 8;
		tMissile.nLevel = nLevel;
		MissilesCreate(pObjectParam->ptGame, &tMissile);
	}
}

int __fastcall ObjectModeShrineCalcBonus(SHRINESTXT *ptShrineData, int nStat, int nArg, UNIT *hUnit);

void __fastcall ObjectModeShrineCombat(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	const SHRINECHART *ptChart;
	int nBonus;
	void *hList;
#line 2481
	D2ASSERT(ptShrineData->bCode < sgnShrineChartSize);
	ptChart = &sgcptShrineChart[ptShrineData->bCode];
	nBonus = ObjectModeShrineCalcBonus(ptShrineData, STATS_TOHIT, ptShrineData->Arg0, pObjectParam->hPlayer);
	{
		SKILLSTATE tState;
		memset(&tState, 0, sizeof(SKILLSTATE));
		tState.hSource = pObjectParam->hObject;
		tState.hTarget = pObjectParam->hPlayer;
		tState.nSkill = 0;
		tState.nLevel = 0;
		tState.nDuration = ptShrineData->nDurationInFrames;
		tState.dwStatId = 25;
		tState.nStatValue = ptShrineData->Arg1;
		tState.dwState = ptChart->nState;
		tState.pfnRemove = 0;
		hList = SkillsSetState(&tState);
	}
	StatsListSetValueA(hList, STATS_TOHIT, nBonus, 0);
}

#define SKILLS_TOHIT(ptSkillsTxt)	((ptSkillsTxt)->ToHit)

static __inline int ObjectModeShrineAttackRating(UNIT *hUnit, UNIT *hWeapon)
{
	void *hSkill;
	int nRating;
	int nPercent;
	CHARSTATSTXT *ptStats;
	void *ptInventory;

	hSkill = SkillsFindByKey(hUnit, 0, -1);
	nRating = UnitGetAttackerIndexedValue(hUnit);
#line 2387
	D2WARN(hSkill);
	if (hWeapon == NULL)
	{
		ptInventory = hUnit->ptInventory;
		hWeapon = INVENTORYFindEquippedMatch(ptInventory);
	}
	if (hWeapon && ITEMSGetType(hWeapon) == ITEMTYPE_THROWNPOTION)
		nRating = 0;
	nPercent = SkillsGetItemSkillValueAny(hUnit, hWeapon, hSkill, 0);
	nPercent += StatsGetTotalValue(hUnit, STATS_ITEM_TOHIT_PERCENT, 0);
	nRating += (SKILLS_TOHIT(SkillsGetNodeTypeRecord(hSkill)) + nPercent) * nRating / 100;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		ptStats = CharStatsGetRec(UnitGetClass(hUnit));
		if (ptStats)
			nRating += ptStats->ToHitFactor;
	}
	return nRating;
}

static __inline BOOL ObjectModeShrineTwoHandedW(UNIT *hUnit, UNIT *hWeapon)
{
	if (UnitGetActiveWeapon(hUnit, 1) || hWeapon)
		return INVENTORYTestCanEquipSlot(hUnit, hUnit->ptInventory) == 2;
	return FALSE;
}

int __fastcall ObjectModeShrineCalcBonus(SHRINESTXT *ptShrineData, int nStat, int nArg, UNIT *hUnit)
{
	UNIT *hWeapon;
	int nBonus;
	int nValue;

	hWeapon = NULL;
	if (hUnit && hUnit->ptInventory)
		hWeapon = INVENTORYFindEquippedMatch(hUnit->ptInventory);
	switch (nStat)
	{
	case 39:
	case 41:
	case 43:
	case 45:
	case 11:
	case 27:
	case 85:
	case 171:
		return nArg;
	case 19:
		nBonus = ObjectModeShrineAttackRating(hUnit, hWeapon) * nArg / 100;
		break;
	case 21:
		if (ObjectModeShrineTwoHandedW(hUnit, hWeapon))
			nValue = StatsUnitGetValue(hUnit, STATS_SECONDARY_MINDAMAGE, 0);
		else
			nValue = StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0);
		nBonus = nValue * nArg / 100;
		break;
	default:
		nBonus = StatsUnitGetValue(hUnit, nStat, 0) * nArg / 100;
		break;
	}
	return nBonus;
}

void __fastcall ObjectModeShrineStatDouble(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	int idx;
	const SHRINECHART *ptChart;
	int nBonus;
	int nMax;

	idx = ptShrineData->bCode;
#line 2519
	D2ASSERT(ptShrineData->bCode < sgnShrineChartSize);
	ptChart = &sgcptShrineChart[idx];
	nMax = StatsUnitCalcMaxStamina(pObjectParam->hPlayer);
	StatsUnitSetValue(pObjectParam->hPlayer, STATS_STAMINA, nMax, 0);
	nBonus = ObjectModeShrineCalcBonus(ptShrineData, ptChart->nStat, ptShrineData->Arg0, pObjectParam->hPlayer);
	{
		SKILLSTATE tState;
		void *hList;
		memset(&tState, 0, sizeof(SKILLSTATE));
		tState.hSource = pObjectParam->hObject;
		tState.hTarget = pObjectParam->hPlayer;
		tState.nSkill = 0;
		tState.nLevel = 0;
		tState.nDuration = ptShrineData->nDurationInFrames;
		tState.dwStatId = ptChart->nStat;
		tState.nStatValue = nBonus;
		tState.dwState = ptChart->nState;
		tState.pfnRemove = ObjectModeShrineStatDoubleEnd;
		hList = SkillsSetState(&tState);
		StatsListSetValueA(hList, STATS_STAMINA, nBonus + nBonus, 0);
		StatsListSetValueA(hList, STATS_STAMINARECOVERYBONUS, 1000, 0);
	}
}

void __fastcall ObjectModeShrineStatDoubleEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	int nMax;

	SkillsStateRemove(hUnit, dwState, ptList);
	nMax = StatsUnitCalcMaxStamina(hUnit);
	StatsUnitSetValue(hUnit, STATS_STAMINA, nMax, 0);
}

void __fastcall ObjectModeShrineStat(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	int idx;
	const SHRINECHART *ptChart;
	int nBonus;
	idx = ptShrineData->bCode;
#line 2537
	D2ASSERT(ptShrineData->bCode < sgnShrineChartSize);
	ptChart = &sgcptShrineChart[idx];
	if (ptChart->nStat != -1)
		nBonus = ObjectModeShrineCalcBonus(ptShrineData, ptChart->nStat, ptShrineData->Arg0, pObjectParam->hPlayer);
	else
		nBonus = 0;
	{
		SKILLSTATE tState;
		memset(&tState, 0, sizeof(SKILLSTATE));
		tState.hSource = pObjectParam->hObject;
		tState.hTarget = pObjectParam->hPlayer;
		tState.nSkill = 0;
		tState.nLevel = 0;
		tState.nDuration = ptShrineData->nDurationInFrames;
		tState.dwStatId = ptChart->nStat;
		tState.nStatValue = nBonus;
		tState.dwState = ptChart->nState;
		tState.pfnRemove = 0;
		SkillsSetState(&tState);
	}
}

void __fastcall ObjectModeShrineSkill(OBJOPERATE *pObjectParam, SHRINESTXT *ptShrineData)
{
	SKILLSTATE tState;

	memset(&tState, 0, sizeof(SKILLSTATE));
	tState.hSource = pObjectParam->hObject;
	tState.hTarget = pObjectParam->hPlayer;
	tState.nSkill = 0;
	tState.nLevel = 0;
	tState.nDuration = ptShrineData->nDurationInFrames;
	tState.dwStatId = 11;
	tState.nStatValue = 0;
	tState.dwState = sgcptShrineChart[ptShrineData->bCode].nState;
	tState.pfnRemove = ObjectModeShrineSkillEnd;
	SkillsSetState(&tState);
	SkillsRefreshUnit(pObjectParam->hPlayer);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00583bc0) */
void __fastcall ObjectModeRefreshUnit(UNIT *hUnit)
{
	SkillsRefreshUnit(hUnit);
}

void __fastcall ObjectModeShrineSkillEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	SkillsStateRemove(hUnit, dwState, ptList);
	SkillsRefreshUnit(hUnit);
}

int __fastcall ObjectModeOperateShrine(OBJOPERATE *pObjectParam)
{
	void *ptNode;
	UNIT *hObject;
	UNIT *hPlayer;
	OBJECTDATA *ptData;
	char szText[20];
	SHRINESTXT *ptShrineData;
	int idx;
	OBJECTSTXT *ptTxt;

	hObject = pObjectParam->hObject;
	hPlayer = pObjectParam->hPlayer;
	ptData = hObject->uTypeData.ptObjectData;
	if (ptData->dwShrineUser)
		return 0;
	if (UnitGetMode(hObject))
		return 0;
	ptData->dwShrineUser = UnitGetId(hPlayer) + 1;
	UnitRoomAddToChangedList(hObject);
	UnitSetFlag0(hObject, 1);
	UnitSetMode(hObject, 1);
	if (pObjectParam->hObject != NULL && pObjectParam->hObject->ptChatNode)
		ChatNodeFree(pObjectParam->ptGame->pMemPool, pObjectParam->hObject->ptChatNode);
	wsprintfA(szText, "%d", (WORD)(pObjectParam->hObject->uTypeData.ptObjectData->bKind + 3683));
	ptNode = ChatNodeNew(pObjectParam->ptGame->pMemPool, szText, pObjectParam->ptGame->nFrame);
	if (ptNode)
	{
		if (pObjectParam->hObject != NULL)
			pObjectParam->hObject->ptChatNode = ptNode;
		UnitRoomAddToChangedList(pObjectParam->hObject);
		UnitSetFlag0(pObjectParam->hObject, 256);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 6, pObjectParam->ptGame->nFrame + 300, 0, 0);
	}
	ptShrineData = (SHRINESTXT *)UnitGetObjectShrine(hObject);
	idx = ptShrineData->bCode;
	if (idx >= 0 && idx < sgnShrineChartSize && sgcptShrineChart[idx].pfnHandler)
	{
#line 2637
		D2ASSERTCODE(sgcptShrineChart[idx].pfnHandler);
		sgcptShrineChart[idx].pfnHandler(pObjectParam, ptShrineData);
	}
	else
		ObjectModeShrineRefill(pObjectParam, ptShrineData);
	if (ptShrineData->bResetTimeInMinutes)
		EventAdd(pObjectParam->ptGame, hObject, EVENT_ACTIVESTATE, ptShrineData->bResetTimeInMinutes * 1200 + pObjectParam->ptGame->nFrame + 1, 0, 0);
	if (UnitGetMode(hObject) == OBJMODE_OPERATING)
	{
		ptTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		if (!ptTxt->CycleAnim[1] && ptTxt->Mode[2])
			EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, ((DWORD)ptTxt->FrameCnt[1] >> 8) + pObjectParam->ptGame->nFrame + 1, 0, 0);
	}
	return 1;
}

int __fastcall ObjectModeOperateCasket(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptTxt;

	if (UnitGetMode(pObjectParam->hObject))
		return 1;
	if (!ObjectDropOne(pObjectParam, 0))
		return 1;
	DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
	UnitSetMode(pObjectParam->hObject, 1);
	UnitClearFlag0(pObjectParam->hObject, 2);
	ptTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptTxt->FrameCnt[1] >> 8) + 1, 0, 0);
	if (SeedRoll(pObjectParam->ptSeed, 10000) & 0xffffe000)
		ObjectModeSpawnRegionMonster(pObjectParam, ObjectRgnGetMonClass(pObjectParam), 8);
	if (!ptTxt->HasCollision[1])
		UnitClearCollision(pObjectParam->hObject);
	ObjectModeTrapSetOff(pObjectParam, pObjectParam->hObject->uTypeData.ptObjectData->bKind & 127);
	return 1;
}

int __fastcall ObjectModeOperateCasketBoss(OBJOPERATE *pObjectParam)
{
	int nLevelId;
	OBJECTSTXT *ptTxt;
	MONREGION *ptRegion;
	int nSlots;
	int i;
	int nClass;

	if (UnitGetMode(pObjectParam->hObject))
		return 1;
	if (!ObjectDropOne(pObjectParam, 0))
		return 1;
	nLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
	UnitSetMode(pObjectParam->hObject, 1);
	UnitClearFlag0(pObjectParam->hObject, 2);
	ptTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptTxt->FrameCnt[1] >> 8) + 1, 0, 0);
	if (SeedRoll(pObjectParam->ptSeed, 255) <= (DWORD)ptTxt->Param[7])
	{
		ptRegion = MonsterRegionGet(pObjectParam->ptGame->aptMonRegions, nLevelId);
		nSlots = ptRegion->bNumLevelSlots;
		for (i = 0; i < nSlots; i++)
		{
			nClass = ptRegion->atSlots[i].nClass;
			if (MonStats2ReadMode(nClass, MONMODE_WALK))
			{
				MonsterUniqueSpawnBoss(pObjectParam->ptGame, UnitGetPathRoom(pObjectParam->hObject), NULL, nClass, 1, 0, 0, TRUE);
				break;
			}
		}
	}
	if (!ptTxt->HasCollision[1])
		UnitClearCollision(pObjectParam->hObject);
	ObjectModeTrapSetOff(pObjectParam, pObjectParam->hObject->uTypeData.ptObjectData->bKind & 127);
	return 1;
}

int __fastcall ObjectModeOperateWirt(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptObjTxt;
	int nLevel;

	if (UnitGetMode(pObjectParam->hObject))
		return 1;
	pObjectParam->hObject->dwDropItemCode = 543647084;
	if (ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, FALSE))
	{
		UnitSetMode(pObjectParam->hObject, 1);
		ptObjTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjTxt->FrameCnt[1] >> 8) + 1, 0, 0);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 7, pObjectParam->ptGame->nFrame + 10, 0, 0);
	}
	return 1;
}

UNIT *__fastcall ObjectModeRollDrop(OBJOPERATE *pObjectParam);

int __fastcall ObjectModeOperateUrn(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptTxt;

	if (UnitGetMode(pObjectParam->hObject))
		return 1;
	DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
	UnitSetMode(pObjectParam->hObject, 1);
	UnitClearFlag0(pObjectParam->hObject, 2);
	ptTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptTxt->FrameCnt[1] >> 8) + 1, 0, 0);
	ObjectModeRollDrop(pObjectParam);
	if (!ptTxt->HasCollision[1])
		UnitClearCollision(pObjectParam->hObject);
	ObjectModeTrapSetOff(pObjectParam, pObjectParam->hObject->uTypeData.ptObjectData->bKind & 127);
	return 1;
}

int __fastcall ObjectModeOperateCrate(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptTxt;

	if (UnitGetMode(pObjectParam->hObject))
		return 1;
	ObjectDropOne(pObjectParam, 0);
	DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
	ptTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	UnitSetMode(pObjectParam->hObject, 1);
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptTxt->FrameCnt[1] >> 8) + 1, 0, 0);
	UnitClearFlag0(pObjectParam->hObject, 2);
	if (!ptTxt->HasCollision[1])
		UnitClearCollision(pObjectParam->hObject);
	ObjectModeTrapSetOff(pObjectParam, pObjectParam->hObject->uTypeData.ptObjectData->bKind & 127);
	return 1;
}

void __fastcall ObjectModeEventDelayedDrop(GAME *ptGame, UNIT *hObject)
{
	OBJOPERATE tOperate;

	tOperate.ptGame = ptGame;
	tOperate.hObject = hObject;
	tOperate.ptSeed = ObjectRgnGetSeed(ptGame, UnitGetPathRoom(hObject));
	tOperate.hPlayer = SUnitFind(ptGame, UNIT_PLAYER, ObjectEvalGetLinkValue(hObject));
	ObjectDropOne(&tOperate, 0);
}

int __fastcall ObjectModeOperateDelayedDrop(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptTxt;

	if (UnitGetMode(pObjectParam->hObject))
		return 1;
	UnitSetMode(pObjectParam->hObject, 1);
	UnitClearFlag0(pObjectParam->hObject, 2);
	ptTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptTxt->FrameCnt[1] >> 8) + 1, 0, 0);
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 10, pObjectParam->ptGame->nFrame + ptTxt->Param[1] + 1, 0, 0);
	if (!ptTxt->HasCollision[1])
		UnitClearCollision(pObjectParam->hObject);
	ObjectModeTrapSetOff(pObjectParam, pObjectParam->hObject->uTypeData.ptObjectData->bKind & 127);
	ObjectEvalSetLinkValue(pObjectParam->hObject, UnitGetId(pObjectParam->hPlayer));
	return 1;
}

int __fastcall ObjectModeOperateSecretDoor(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptObjTxt;
	if (!UnitGetMode(pObjectParam->hObject))
	{
		UnitSetMode(pObjectParam->hObject, 1);
		UnitClearFlag0(pObjectParam->hObject, 2);
		ptObjTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjTxt->FrameCnt[1] >> 8) + 1, 0, 0);
		UnitClearCollision(pObjectParam->hObject);
	}
	return 1;
}

int __fastcall ObjectModeOperateBookshelf(OBJOPERATE *pObjectParam)
{
	int nLevel;
	COLPOINT tCoord;

	if (!UnitGetMode(pObjectParam->hObject))
	{
		UnitSetMode(pObjectParam->hObject, 2);
		UnitClearFlag0(pObjectParam->hObject, 2);
		UnitGetPosition(pObjectParam->hObject, &tCoord);
		if (SeedRoll(pObjectParam->ptSeed, 20) > 12)
		{
			if (SeedStep(pObjectParam->ptSeed) & 1)
				pObjectParam->hObject->dwDropItemCode = 543908457;
			else
				pObjectParam->hObject->dwDropItemCode = 543908468;
		}
		else
		{
			if (SeedStep(pObjectParam->ptSeed) & 1)
				pObjectParam->hObject->dwDropItemCode = 543388521;
			else
				pObjectParam->hObject->dwDropItemCode = 543388532;
		}
		ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, FALSE);
	}
	return 1;
}

int __fastcall ObjectModeOperateArmorStand(OBJOPERATE *pObjectParam)
{
	COLPOINT tCoord;

	if (!UnitGetMode(pObjectParam->hObject))
	{
		UnitGetPosition(pObjectParam->hObject, &tCoord);
		ITEMSDropArmor(pObjectParam->ptGame, UnitGetPathRoom(pObjectParam->hObject), &tCoord, -1, FALSE, NULL);
		UnitSetMode(pObjectParam->hObject, 2);
		UnitClearFlag0(pObjectParam->hObject, 2);
	}
	return 1;
}

int __fastcall ObjectModeOperateWeaponRack(OBJOPERATE *pObjectParam)
{
	COLPOINT tCoord;

	if (!UnitGetMode(pObjectParam->hObject))
	{
		UnitGetPosition(pObjectParam->hObject, &tCoord);
		ITEMSDropWeapon(pObjectParam->ptGame, UnitGetPathRoom(pObjectParam->hObject), &tCoord, -1, FALSE, NULL);
		UnitSetMode(pObjectParam->hObject, 2);
		UnitClearFlag0(pObjectParam->hObject, 2);
	}
	return 1;
}

/* FIT: written for the fold order of the link: no caller and no witness; the number of shrine kinds in the table of this file */
int ObjectModeGetNumShrines(void)
{
	return sgnShrineChartSize;
}

int __fastcall ObjectModeOperateBarrel(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptObjTxt;
	void *ptSkill;

	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
	if (UnitGetType(pObjectParam->hPlayer) == UNIT_PLAYER)
	{
		ptSkill = SkillsFindByKey(pObjectParam->hPlayer, SKILL_KICK, -1);
		if (ptSkill)
		{
			UnitSetTarget(pObjectParam->hPlayer, pObjectParam->hObject);
			PlrModeStartID(pObjectParam->ptGame, pObjectParam->hPlayer, ptSkill, SkillsGetNodeMode(ptSkill), UNIT_OBJECT, UnitGetId(pObjectParam->hObject), 0);
		}
	}
	UnitSetMode(pObjectParam->hObject, 1);
	UnitClearFlag0(pObjectParam->hObject, 2);
	UnitClearCollision(pObjectParam->hObject);
	if (SeedRoll(pObjectParam->ptSeed, 10000) & 0xffffe000)
		ObjectModeSpawnRegionMonster(pObjectParam, ObjectRgnGetMonClass(pObjectParam), 8);
	ObjectModeRollDrop(pObjectParam);
	ptObjTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjTxt->FrameCnt[1] >> 8) + 1, 0, 0);
	return 0;
}

int __fastcall ObjectModeOperateExplodingBarrel(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptObjTxt;
	OBJOPERATE tOperate;
	COLPOINT tCoord;
	UNIT *hUnit;
	DWORD dwUMode;
	DWORD dwUType;

	if (!UnitGetMode(pObjectParam->hObject))
	{
		UnitSetMode(pObjectParam->hObject, 1);
		UnitClearFlag0(pObjectParam->hObject, 2);
		tOperate = *pObjectParam;
		UnitGetPosition(pObjectParam->hObject, &tCoord);
		for (hUnit = (UnitGetPathRoom(pObjectParam->hObject))->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
		{
			dwUType = UnitGetType(hUnit);
			dwUMode = UnitGetMode(hUnit);
			if (hUnit == pObjectParam->hObject || dwUType == UNIT_ROOMTILE)
				continue;
			if (dwUType == UNIT_PLAYER)
			{
				if (dwUMode != 17 && UnitUtilIsWithinRange(hUnit, &tCoord, 3))
					ObjectEvalDamageEnemy(pObjectParam->ptGame, pObjectParam->hObject, hUnit, FALSE);
			}
			else if (dwUType == UNIT_MONSTER)
			{
				if (dwUMode != 12 && UnitUtilIsWithinRange(hUnit, &tCoord, 3))
					ObjectEvalDamageEnemy(pObjectParam->ptGame, pObjectParam->hObject, hUnit, FALSE);
			}
			else if (dwUType == UNIT_OBJECT && UnitGetClass(hUnit) == 11 && !UnitGetMode(hUnit) && UnitGetProximityMetric(pObjectParam->hObject, hUnit) <= 2)
			{
				tOperate.hObject = hUnit;
				ObjectModeOperateExplodingBarrel(&tOperate);
			} }
		UnitClearCollision(pObjectParam->hObject);
		ptObjTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjTxt->FrameCnt[1] >> 8) + 1, 0, 0);
		return 0; }
	return 0;
}

int __fastcall ObjectModeOperateTorch(OBJOPERATE *pObjectParam)
{
	switch (UnitGetMode(pObjectParam->hObject))
	{
	case OBJMODE_NEUTRAL:
		UnitSetMode(pObjectParam->hObject, 1);
		break;
	case OBJMODE_OPERATING:
		UnitSetMode(pObjectParam->hObject, 0);
		break;
	}
	return 0;
}

int __fastcall ObjectModeOperateBrazier(OBJOPERATE *pObjectParam)
{
	switch (UnitGetMode(pObjectParam->hObject))
	{
	case OBJMODE_NEUTRAL:
		UnitSetMode(pObjectParam->hObject, 1);
		UnitClearFlag0(pObjectParam->hObject, 2);
		break;
	case OBJMODE_OPERATING:
	case OBJMODE_OPENED:
		UnitSetMode(pObjectParam->hObject, 0);
		break;
	}
	return 1;
}

int __fastcall ObjectModeOperate(GAME *ptGame, UNIT *hPlayer, WORD UnitType, DWORD dwUnitId, int *pnResult)
{
	UNIT *hObject;
	DWORD dwClassId;
	OBJECTSTXT *ptTypeData;
	OBJOPERATE tObjectParam;

	*pnResult = TRUE;
	hObject = SUnitFind(ptGame, UnitType, dwUnitId);
	dwClassId = UnitGetClass(hObject);
	ptTypeData = UnitGetObjectClassInfoPtr(hObject);
	if (UnitGetType(hPlayer) == UNIT_PLAYER)
	{
		void *pInventory;
		DWORD dwType;
		DWORD dwId;

		if (SUnitGetInteract(hPlayer, &dwType, &dwId))
			return 0;
		if ((UnitGetPlrInfo(hPlayer))->bBusy)
			return 0;
		pInventory = hPlayer->ptInventory;
		if (INVENTORYGetCursorItem(pInventory) && dwClassId != 267)
			return 0;
	}
	if (ptTypeData->bOperateFunction < NUM_OPERATE_FUNCTIONS && sgOperateFunctionTable[ptTypeData->bOperateFunction])
	{
		tObjectParam.ptGame = ptGame;
		tObjectParam.hObject = hObject;
		tObjectParam.hPlayer = hPlayer;
		tObjectParam.ptSeed = ObjectRgnGetSeed(ptGame, UnitGetPathRoom(hObject));
		tObjectParam.dwClassId = dwClassId;
		return sgOperateFunctionTable[ptTypeData->bOperateFunction](&tObjectParam);
	}
#line 3289
	D2ASSERT(ptTypeData->bOperateFunction < arrsize(sgOperateFunctionTable));
#line 3290
	D2ASSERT(sgOperateFunctionTable[ptTypeData->bOperateFunction] != NULL);
	return 0;
}

int __fastcall ObjectModeOperateInRange(GAME *ptGame, UNIT *hUnit, DWORD dwUnitType, DWORD dwUnitId)
{
	UNIT *hObject;
	DWORD dwClassId;
	int nResult;

	hObject = SUnitFind(ptGame, (WORD)dwUnitType, dwUnitId);
	if (hObject == NULL)
		return 0;
	dwClassId = UnitGetClass(hObject);
	if (hUnit)
	{
		if (UnitGetType(hUnit) == UNIT_MONSTER && !(ObjTblsGetObject(dwClassId))->MonsterOK)
			return 1;
		if (!UnitIsNearObject(hUnit, hObject))
			return 1;
	}
	nResult = 1;
	ObjectModeOperate(ptGame, hUnit, (WORD)dwUnitType, dwUnitId, &nResult);
	return nResult;
}

void __fastcall ObjectModeDoorUpdate(GAME *ptGame, UNIT *hUnit, DWORD dwObjectId)
{
	UNIT *hObject;
	GAMEROOM *hRoom;
	COLPOINT tCoord;
	int nSizeX;
	int nSizeY;
	DWORD dwMode;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwObjectId);
#line 3352
	D2ASSERT(hObject != NULL);
	hRoom = UnitGetPathRoom(hObject);
	UnitGetPosition(hObject, &tCoord);
	nSizeX = UnitGetSizeX(hObject);
	nSizeY = UnitGetSizeY(hObject);
	dwMode = UnitGetMode(hObject);
	switch (dwMode)
	{
	case 0:
		(void)CollisnTestArea(hRoom, tCoord.nX, tCoord.nY, nSizeX, nSizeY, 33152);
		break;
	case 2:
	case 5:
		if (!CollisnTestArea(hRoom, tCoord.nX, tCoord.nY, nSizeX, nSizeY, 33152))
		{
			if (dwMode == 2)
				break;
			UnitSetMode(hObject, 2);
			break;
		}
		if (dwMode == 5)
			break;
		UnitSetMode(hObject, 5);
		break;
	}
}

int __fastcall ObjectModeOperateSanctuaryPortal(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptObjTxt;
	DWORD dwLevelId;

	dwLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
	if (!UnitGetMode(pObjectParam->hObject))
	{
		UnitSetMode(pObjectParam->hObject, 1);
		ptObjTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjTxt->FrameCnt[1] >> 8) + 1, 0, 0);
		return 0;
	}
	if (dwLevelId == 74)
	{
		LevelWarpUnit(pObjectParam->ptGame, pObjectParam->hPlayer, LEVEL_ACT_2_BASEMENT_3, 0);
		A2Q4LevelObjects(pObjectParam->ptGame, LEVEL_ACT_2_ARCANE);
		return 0;
	}
	if (dwLevelId == 54)
	{
		LevelWarpUnit(pObjectParam->ptGame, pObjectParam->hPlayer, LEVEL_ACT_2_ARCANE, 11);
		A2Q4LevelObjects(pObjectParam->ptGame, LEVEL_ACT_2_BASEMENT_3);
	}
	return 0;
}

int __fastcall ObjectModeOperateHellgate(OBJOPERATE *pObjectParam)
{
	DWORD dwLevelId;
	GAME *ptGame;
	UNIT *hPlayer;
	WORD *pwHistory;
	void *pQuestRecord;
	WORD wIndex;

	dwLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
	if (UnitGetMode(pObjectParam->hObject))
	{
		hPlayer = pObjectParam->hPlayer;
		ptGame = pObjectParam->ptGame;
		pQuestRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pQuestRecord, 22, 13))
		{
			hPlayer = pObjectParam->hPlayer;
			ptGame = pObjectParam->ptGame;
			pQuestRecord = PlayerReadQuestRecord(ptGame, hPlayer);
			if (!StepTestGridBit(pQuestRecord, 22, 0))
				return 0;
		}
		QuestsObjectLevel(pObjectParam->ptGame, pObjectParam->hPlayer, dwLevelId, pObjectParam->hObject);
		if (dwLevelId == 102)
		{
			hPlayer = pObjectParam->hPlayer;
			ptGame = pObjectParam->ptGame;
			pwHistory = (UnitGetPlrInfo(hPlayer))->apwWaypoints[
				ptGame->bDifficultyLevel];
			if (WaypointGetLevelIndex(LEVEL_ACT_4_TOWN, &wIndex))
				WaypointSetField(pwHistory, wIndex);
			LevelWarpUnit(pObjectParam->ptGame, pObjectParam->hPlayer, LEVEL_ACT_4_TOWN, 0);
		}
	}
	return 0;
}

void ObjectModeForgetPlayer(GAME *ptGame, UNIT *hPlayer, UNIT *hObject)
{
	OBJLINKNODE *ptNode;

	if (UnitGetClass(hObject) != OBJECT_STEEG_STONE)
		return;
	ptNode = ((OBJLINKS *)UnitGetObjectLinks(hObject))->ptFirst;
	if (hPlayer && (ptNode == NULL || SUnitFind(ptGame, UNIT_PLAYER, ptNode->dwUnitId) != hPlayer))
		return;
	if (ptNode)
		ptNode->dwUnitId = -1;
}

/* 1.10: where a portal leads: to its other end or to the start of its level; FALSE when the player lacks the quest
 * (0 = none asked). FIT: the function itself is not in the binary; the refusal behind its call gives 1.10's shared copy */
static __inline BOOL ObjectModePortalGetDest(OBJOPERATE *pObjectParam, UNIT *hTarget, void *pQuestRecord, int nQuest, GAMEROOM **phRoom, COLPOINT *ptPoint)
{
	int nLevelId;
	int nX0;
	int nY0;

	if (nQuest > 0 && !StepTestGridBit(pQuestRecord, nQuest, 0))
		return FALSE;
	if (hTarget == NULL)
	{
		nLevelId = pObjectParam->hObject->uTypeData.ptObjectData->bKind;
		*phRoom = DungeonGetActStartRoom(pObjectParam->ptGame->ptAct[DrlgGetActNum(nLevelId)], nLevelId, 0, &nX0, &nY0, 3);
		ptPoint->nX = nX0;
		ptPoint->nY = nY0;
	}
	else
	{
		ptPoint->nX = UnitReadX(hTarget);
		ptPoint->nY = UnitReadY(hTarget);
		*phRoom = UnitGetPathRoom(hTarget);
	}
	return TRUE;
}

int __fastcall ObjectModeOperateTownPortal(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptObjTxt;
	GAMEROOM *hRoom;
	UNIT *hTarget;
	void *pQuestRecord;
	LEVELSREC *ptLevel;
	int nPortalId;
	int nQuest;

	COLPOINT tPoint;
	GAMEROOM *hRoomDest;
	BYTE bFlags;
	GAMEROOM *hRoomFree;
	int nX;
	int nY;
	BOOL fRet;
	CLIENT *ptClient;
	int nClassId;
	int nFrame;
	void *hList;
	DWORD dwOwner;
	UNIT *hPlayer;
	UNIT *hOwner;

	if (PlayerIsBusy(pObjectParam->hPlayer))
		return 0;
	if (PlayerPetsTestAnyPlayer(pObjectParam->ptGame, pObjectParam->hPlayer) && UnitGetId(pObjectParam->hPlayer) != (DWORD)ObjectEvalGetLinkValue(pObjectParam->hObject))
		return 0;
	if (PlayerListGetHostileTick(pObjectParam->hPlayer, NULL) + 5000 > GetTickCount())
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return 0;
	}
	dwOwner = ObjectEvalGetLinkValue(pObjectParam->hObject);
	hPlayer = pObjectParam->hPlayer;
	if (dwOwner != -1 && dwOwner != UnitGetId(hPlayer))
	{
		if (SUnitGetParty(hPlayer) == (WORD)-1)
		{
			SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
			return 0;
		}
		hOwner = SUnitFind(pObjectParam->ptGame, UNIT_PLAYER, dwOwner);
		if (hOwner && SUnitGetParty(hPlayer) != SUnitGetParty(hOwner))
		{
			SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
			return 0;
		}
	}
#line 3715
	D2ASSERT(UnitGetType ( pObjectParam->hPlayer ) == UNIT_PLAYER);
	hTarget = SUnitGetPortalTarget(pObjectParam->ptGame, pObjectParam->hObject);
	if (hTarget && hTarget->eType != UNIT_OBJECT)
		hTarget = NULL;
	pQuestRecord = NULL;
	nQuest = 0;
	if (UnitGetPathRoom(pObjectParam->hObject))
	{
		pQuestRecord = PlayerReadQuestRecord(pObjectParam->ptGame, pObjectParam->hPlayer);
		if (pQuestRecord == NULL)
		{
			SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
			return 0;
		}
		ptLevel = LvlTblsGetLevelDef(pObjectParam->hObject->uTypeData.ptObjectData->bKind);
		if (ptLevel == NULL)
		{
			SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
			return 0;
		}
		if (pObjectParam->dwClassId == OBJECTCLASS_TOWNPORTAL)
		{
			nPortalId = PlayerGetPortalId(pObjectParam->hPlayer);
			if (nPortalId != (int)UnitGetId(pObjectParam->hObject) && hTarget && nPortalId != (int)hTarget->dwId)
			{
				if (pObjectParam->ptGame->fExpansion)
					nQuest = ptLevel->QuestFlagEx;
				else
					nQuest = ptLevel->QuestFlag;
			}
		}
	}
	if (!ObjectModePortalGetDest(pObjectParam, hTarget, pQuestRecord, nQuest, &hRoomDest, &tPoint))
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return 0;
	}
	bFlags = UnitGetObjectFlags(pObjectParam->hObject) | 5;
	UnitSetObjectFlags(pObjectParam->hObject, bFlags);
	if (DungeonRoomIsTown(UnitGetPathRoom(pObjectParam->hPlayer)))
	{
		QuestsLevelChange(pObjectParam->ptGame, DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hPlayer)), DungeonRoomGetLevelId(hRoomDest), pObjectParam->hPlayer);
	}
	hRoomFree = CollisnFindSpawnPointNear(hRoomDest, &tPoint, UnitGetSizeX(pObjectParam->hPlayer), 7177, 0);
	if (hRoomFree == NULL)
		return 0;
	nX = tPoint.nX;
	nY = tPoint.nY;
	fRet = SUnitMoveToRoom(pObjectParam->ptGame, pObjectParam->hPlayer, hRoomFree, nX, nY, 0, 0);
#line 3837
	D2ASSERT(fRet);
#line 3839
	ptClient = SUnitGetClient(pObjectParam->hPlayer, D2_THIS_FILE, __LINE__);
	SUnitSetEvent(pObjectParam->hPlayer, 8, NULL);
	PlrModeStartXY(pObjectParam->ptGame, pObjectParam->hPlayer, NULL, 2, nX + 5, nY + 5, FALSE);
	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, (BYTE)UnitGetType(pObjectParam->hPlayer), UnitGetId(pObjectParam->hPlayer), 1, (WORD)(nX + 5), (WORD)(nY + 5), 0, 0);
	nClassId = UnitGetClass(pObjectParam->hObject);
	if (hTarget && (WORD)nClassId != 60)
	{
		if (PlayerGetPortalId(pObjectParam->hPlayer) == hTarget->dwId)
		{
			hRoom = UnitGetPathRoom(pObjectParam->hObject);
			DungeonRoomAddNode(hRoom, UNIT_OBJECT, UnitGetId(pObjectParam->hObject));
			SUnitFree(pObjectParam->ptGame, pObjectParam->hObject);
			DungeonRoomSetHold(hRoom, TRUE);
			A5Q5PortalClosed(pObjectParam->ptGame, hTarget);
			hRoom = UnitGetPathRoom(hTarget);
			DungeonRoomAddNode(hRoom, UNIT_OBJECT, UnitGetId(hTarget));
			SUnitFree(pObjectParam->ptGame, hTarget);
			DungeonRoomSetHold(hRoom, TRUE);
		}
	}
	else if (pObjectParam->hObject != NULL && pObjectParam->hObject->dwMode == 1)
	{
		ptObjTxt = ObjTblsGetObject((WORD)nClassId);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 1, pObjectParam->ptGame->nFrame + ((DWORD)ptObjTxt->FrameCnt[1] >> 8) + 1, 0, 0);
	}
	nFrame = pObjectParam->ptGame->nFrame + 75;
	hList = StatsAllocList(pObjectParam->ptGame->pMemPool, 2, nFrame, 0, UnitGetType(pObjectParam->hPlayer));
	if (hList)
	{
		EventAdd(pObjectParam->ptGame, pObjectParam->hPlayer, 12, nFrame, 0, 0);
		StatsUnitSetActiveStateBit(pObjectParam->hPlayer, 102, TRUE);
		StatsSetListState(hList, 102);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(pObjectParam->hPlayer, hList, TRUE);
	}
	return 0;
}

int __fastcall ObjectModeOperateLevelPortal(OBJOPERATE *pObjectParam)
{
	BYTE bFlags;
	int nLevelId;
	int nX;
	int nY;
	BYTE bAct;
	GAMEROOM *hRoomDest;
	COLPOINT tPoint;
	GAMEROOM *hRoomFree;
	BOOL fRet;

#line 3934
	D2ASSERT(UnitGetType ( pObjectParam->hPlayer ) == UNIT_PLAYER);
	bFlags = UnitGetObjectFlags(pObjectParam->hObject) | 5;
	UnitSetObjectFlags(pObjectParam->hObject, bFlags);
	nLevelId = 0;
	switch (UnitGetClass(pObjectParam->hObject))
	{
	case OBJECT_DURIELS_LAIR:
		nLevelId = 73;
		break;
	case OBJECT_GUILD_PORTAL:
		nLevelId = pObjectParam->hObject->uTypeData.ptObjectData->bKind;
		break;
	}
	nX = 0;
	nY = 0;
	bAct = DrlgGetActNum(nLevelId);
#line 3958
	D2ASSERT(bAct < NUM_ACTS);
	hRoomDest = DungeonGetActStartRoom(pObjectParam->ptGame->ptAct[bAct], nLevelId, 0, &nX, &nY, UnitGetSizeX(pObjectParam->hPlayer));
#line 3960
	D2ASSERT(hRoomDest);
	tPoint.nX = nX;
	tPoint.nY = nY;
	hRoomFree = CollisnFindSpawnPointNear(hRoomDest, &tPoint, UnitGetSizeX(pObjectParam->hPlayer), 7177, 0);
	if (hRoomFree)
	{
		fRet = SUnitMoveToRoom(pObjectParam->ptGame, pObjectParam->hPlayer, hRoomFree, tPoint.nX, tPoint.nY, 0, 0);
#line 3972
		D2ASSERT(fRet);
	}
	return 0;
}

int __fastcall ObjectModeOperateWaypoint(OBJOPERATE *pObjectParam)
{
	OBJECTSTXT *ptObjTxt;
	DWORD dwLevelId;
	GAME *ptGame;
	UNIT *hPlayer;
	WORD *pwHistory;
	WORD wIndex;
	SCMDWAYPOINTS tPacket;

	dwLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
	hPlayer = pObjectParam->hPlayer;
	ptGame = pObjectParam->ptGame;
	pwHistory = (UnitGetPlrInfo(hPlayer))->apwWaypoints[
		ptGame->bDifficultyLevel];
	if (WaypointGetLevelIndex(dwLevelId, &wIndex))
		WaypointSetField(pwHistory, wIndex);
	if (UnitGetMode(pObjectParam->hObject) == OBJMODE_NEUTRAL)
	{
		UnitSetMode(pObjectParam->hObject, 1);
		ptObjTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjTxt->FrameCnt[1] >> 8) + 1, 0, 0);
		return 1;
	}
	else if (UnitGetMode(pObjectParam->hObject) == OBJMODE_OPENED || UnitGetMode(pObjectParam->hObject) == OBJMODE_OPERATING)
	{
		if (!PlayerIsBusy(pObjectParam->hPlayer))
		{
			if (PlayerListGetHostileTick(pObjectParam->hPlayer, NULL) + 10000 > GetTickCount())
			{
				SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
				return 0;
			}
			tPacket.bCmd = 99;
			tPacket.dwObjectId = UnitGetId(pObjectParam->hObject);
			WaypointExportHistory(pwHistory, tPacket.awHistory);
#line 4036
			SCmdSendWaypoints(SUnitGetClient(pObjectParam->hPlayer, D2_THIS_FILE, __LINE__), &tPacket);
			SUnitSetInteract(pObjectParam->hPlayer, 2, UnitGetId(pObjectParam->hObject));
		}
	}
	return 1;
}

void __fastcall ObjectModeWaypointTravel(GAME *ptGame, UNIT *hPlayer, DWORD dwObjectId, WORD wLevelId)
{
	UNIT *hObject;
	OBJECTSTXT *ptTxt;
	int nLevelId;
	int nObjectLevel;
	WORD *pwHistory;
	WORD wIndex;
	DWORD dwArrival;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	CLIENT *ptClient;
	DWORD dwUnitId;
	COLPOINT tCoord;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwObjectId);
	if (hObject == NULL)
		return;
	ptTxt = UnitGetObjectClassInfoPtr(hObject);
	if (ptTxt == NULL || ptTxt->bOperateFunction >= NUM_OPERATE_FUNCTIONS || sgOperateFunctionTable[ptTxt->bOperateFunction] != ObjectModeOperateWaypoint)
		return;
	nLevelId = wLevelId;
	nObjectLevel = DungeonRoomGetLevelId(UnitGetPathRoom(hObject));
	SUnitResetInteract(hPlayer);
	if (nObjectLevel == nLevelId)
		return;
	if (!wLevelId)
		return;
	pwHistory = (UnitGetPlrInfo(hPlayer))->apwWaypoints[ptGame->bDifficultyLevel];
	if (!WaypointGetLevelIndex(nLevelId, &wIndex))
		return;
	if (!WaypointTestField(pwHistory, wIndex))
		return;
	if (DungeonLevelIsTown(nLevelId) || nLevelId == 46 || nLevelId == 74)
		dwArrival = 13;
	else
		dwArrival = 0;
	LevelWarpUnit(ptGame, hPlayer, nLevelId, dwArrival);
	hRoom = UnitGetPathRoom(hPlayer);
	if (hRoom && hRoom == DungeonGetWarpRoom(ptGame->ptAct[DrlgGetActNum(nLevelId)], nLevelId, dwArrival, &nX, &nY))
	{
#line 4129
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		dwUnitId = UnitGetId(hPlayer);
		UnitGetPosition(hPlayer, &tCoord);
		PlrModeStartXY(ptGame, hPlayer, NULL, 2, tCoord.nX, tCoord.nY, FALSE);
		SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, UNIT_PLAYER, dwUnitId, 1, (WORD)(tCoord.nX + 3), (WORD)(tCoord.nY + 3), 0, 0);
	}
	ObjectRgnAddNode(ptGame, hPlayer, hRoom);
}

BOOL __fastcall ObjectModePowerupMaxMana(GAME *ptGame, UNIT *hUnit, int nValue)
{
	int nMana;

	nMana = StatsUnitCalcMaxMana(hUnit) + (nValue << 8);
	StatsUnitSetValue(hUnit, STATS_MANA, nMana, 0);
	StatsUnitSetValue(hUnit, STATS_MAXMANA, nMana, 0);
	return TRUE;
}

BOOL __fastcall ObjectModePowerupEnergy(GAME *ptGame, UNIT *hUnit, int nValue)
{
	StatsUnitAddValue(hUnit, STATS_ENERGY, nValue, 0);
	return TRUE;
}

BOOL __fastcall ObjectModePowerupDexterity(GAME *ptGame, UNIT *hUnit, int nValue)
{
	StatsUnitAddValue(hUnit, STATS_DEXTERITY, nValue, 0);
	return TRUE;
}

typedef struct OBJPOWERUP OBJPOWERUP;

typedef BOOL (__fastcall *PFNOBJPOWERUP)(GAME *ptGame, UNIT *hPlayer, int nValue);
struct OBJPOWERUP
{
 	PFNOBJPOWERUP	pPowerup;
 	DWORD		dwChance;
 	int			nValue;
};

static OBJPOWERUP sgObeliskPowerup[] =
{
	{ ObjectModePowerupMaxMana,    100, 1 },
	{ ObjectModePowerupMaxMana,    100, 1 },
	{ ObjectModePowerupMaxMana,    100, 2 },
	{ ObjectModePowerupEnergy,      5, 1 },
	{ ObjectModePowerupEnergy,      10, 1 },
	{ ObjectModePowerupEnergy,      15, 1 },
	{ ObjectModePowerupDexterity,      5, 1 },
	{ ObjectModePowerupDexterity,      10, 1 },
	{ ObjectModePowerupDexterity,      15, 1 },
	{ ObjectModePowerupVitality,  5, 1 },
	{ ObjectModePowerupVitality,  10, 1 },
	{ ObjectModePowerupVitality,  15, 1 },
	{ ObjectModePowerupStrength,  5, 1 },
	{ ObjectModePowerupStrength,  10, 1 },
	{ ObjectModePowerupStrength,  15, 1 },
	{ ObjectModePowerupLife,   100, 1 },
	{ ObjectModePowerupLife,   100, 1 },
	{ ObjectModePowerupLife,   100, 2 },
	{ ObjectModePowerupNewSkills,  3, 1 },
	{ ObjectModePowerupNewSkills,  6, 1 },
	{ ObjectModePowerupNewSkills,  10, 1 },
};
static int sgnObeliskPowerups = arrsize(sgObeliskPowerup);

BOOL __fastcall ObjectModePowerupVitality(GAME *ptGame, UNIT *hPlayer, int nValue)
{
	StatsUnitAddValue(hPlayer, STATS_VITALITY, nValue, 0);
	return TRUE;
}

BOOL __fastcall ObjectModePowerupStrength(GAME *ptGame, UNIT *hPlayer, int nValue)
{
	StatsUnitAddValue(hPlayer, 0, nValue, 0);
	return TRUE;
}

BOOL __fastcall ObjectModePowerupLife(GAME *ptGame, UNIT *hPlayer, int nValue)
{
	int nLife;

	nLife = StatsUnitCalcMaxHp(hPlayer) + (nValue << 8);
	StatsUnitSetValue(hPlayer, STATS_HITPOINTS, nLife, 0);
	StatsUnitSetValue(hPlayer, STATS_MAXHP, nLife, 0);
	return TRUE;
}

BOOL __fastcall ObjectModePowerupNewSkills(GAME *ptGame, UNIT *hPlayer, int nValue)
{
	StatsUnitAddValue(hPlayer, STATS_NEWSKILLS, nValue, 0);
	return TRUE;
}

static __inline int ObjectModeRollPowerup(GAME *ptGame, BYTE bSubType, UNIT *hPlayer)
{
	if (bSubType < sgnObeliskPowerups && SeedRoll(&hPlayer->tSeed, 100) < sgObeliskPowerup[bSubType].dwChance)
	{
#line 4260
		D2ASSERTCODE(sgObeliskPowerup[bSubType].pPowerup);
		return sgObeliskPowerup[bSubType].pPowerup(ptGame, hPlayer, sgObeliskPowerup[bSubType].nValue);
	}
	return 0;
}

int __fastcall ObjectModeObeliskUse(GAME *ptGame, DWORD dwPlayerId, DWORD dwObjectId, DWORD dwItemId, WORD wCall)
{
	UNIT *hObject;
	UNIT *hPlayer;
	UNIT *hItem;
	CLIENT *ptClient;
	SCMDITEMSTATE tPacket;
	ITEMSTXT *ptItemTxt;
	OBJECTSTXT *ptObjTxt;
	DWORD dwMode;
	BOOL fAccepted;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwObjectId);
	hPlayer = SUnitFind(ptGame, UNIT_PLAYER_TYPE, dwPlayerId);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hPlayer && hObject)
	{
#line 4324
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		tPacket.bCmd = 88;
		tPacket.dwUnitId = dwObjectId;
		dwMode = UnitGetMode(hObject);
		switch (wCall)
		{
		case 2:
			if (dwMode == 3)
			{
				tPacket.bState = 1;
				SCmdSendUseItemState(ptClient, &tPacket);
				UnitSetMode(hObject, 0);
				SUnitResetInteract(hPlayer);
				return 1;
			}
			tPacket.bState = 1;
			SCmdSendUseItemState(ptClient, &tPacket);
			UnitSetMode(hObject, 0);
			SUnitResetInteract(hPlayer);
			return 1;
		case 3:
			ptItemTxt = ItemTblsGetItemStats(UnitGetClass(hItem));
			fAccepted = TRUE;
			if (UnitGetClass(hObject) == OBJECT_ORIFICE)
			{
				if (ptItemTxt->code != 544502632)
				{
					tPacket.bState = 4;
					SCmdSendUseItemState(ptClient, &tPacket);
					break;
				}
			}
			else
				fAccepted = ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem);
			if (!fAccepted)
			{
				tPacket.bState = 4;
				SCmdSendUseItemState(ptClient, &tPacket);
				return 1;
			}
			tPacket.bState = 5;
			SUnitResetInteract(hPlayer);
			if (UnitGetClass(hObject) == OBJECT_ORIFICE)
				tPacket.bResult = 1;
			else
			{
				tPacket.bResult = (BYTE)ObjectModeRollPowerup(ptGame, ptItemTxt->subtype, hPlayer);
			}
			SCmdSendUseItemState(ptClient, &tPacket);
			if (tPacket.bResult == 1)
			{
				UnitSetMode(hObject, 1);
				ptObjTxt = ObjTblsGetObject(UnitGetClass(hObject));
				if (UnitGetClass(hObject) == OBJECT_ORIFICE)
				{
					UnitSetMode(hObject, 2);
					A2Q6ObjectUsed(ptGame, hPlayer, hObject);
					return 1;
				}
				EventAdd(ptGame, hObject, 1, ((DWORD)ptObjTxt->FrameCnt[1] >> 8) + ptGame->nFrame + 1, 0, 0);
				break;
			}
			UnitSetMode(hObject, 0);
			return 1;
		}
		return 1;
	}
#line 4280
	D2ASSERT(hPlayer != NULL || hObject != NULL);
	return 1;
}

UNIT *__fastcall ObjectModeReleasePlayer(GAME *ptGame, UNIT *hPlayer, UNIT *hObject)
{
	WORD wClass;

	wClass = (WORD)UnitGetClass(hObject);
	if (wClass == 80 || wClass == 90)
		ObjectModeObeliskUse(ptGame, UnitGetId(hPlayer), UnitGetId(hObject), 0, 2);
	else if (wClass == 337)
	{
		ObjectModeForgetPlayer(ptGame, hPlayer, hObject);
	}
	else if (wClass == 152)
		UnitSetMode(hObject, 0);
	return SUnitResetInteract(hPlayer);
}

void __fastcall ObjectModeReset(GAME *ptGame, UNIT *hObject)
{
	if (UnitGetClass(hObject) == OBJECT_STEEG_STONE)
		ObjectModeForgetPlayer(ptGame, NULL, hObject);
	else
		UnitSetMode(hObject, 0);
}

void __fastcall ObjectModeTownPortalLink(GAME *ptGame, UNIT *hPlayer, DWORD dwPortalId, DWORD dwParam2  )
{
	UNIT *hSrcPortal;
	UNIT *hDstPortal;
	UNIT *hOtherPortal;
	BYTE bFlags;

#line 4492
	D2ASSERT(ptGame);
	hSrcPortal = SUnitFind(ptGame, UNIT_OBJECT, dwPortalId);
	if (UnitGetClass(hSrcPortal) != OBJECT_PORTAL)
		return;
	if (UnitTestObjectFlags(hSrcPortal, 1))
		return;
	hDstPortal = SUnitGetPortalTarget(ptGame, hSrcPortal);
	if (hDstPortal == NULL)
		return;
#line 4505
	D2ASSERT(UnitGetClass(hDstPortal) == OBJECTCLASS_TOWNPORTAL);
#line 4507
	D2ASSERT((BYTE)dwParam2 <= 255);
	hSrcPortal->uTypeData.ptObjectData->bKind = (BYTE)dwParam2;
	bFlags = (BYTE)(UnitGetObjectFlags(hSrcPortal) | 1);
	UnitSetObjectFlags(hSrcPortal, bFlags);
	UnitSetMode(hSrcPortal, 3);
	DungeonRoomAddNode(UnitGetPathRoom(hDstPortal), 2, UnitGetId(hDstPortal));
	SUnitFree(ptGame, hDstPortal);
	hOtherPortal = SkillsOpenPortalEnd(ptGame, hSrcPortal, dwParam2, DungeonRoomGetLevelId(UnitGetPathRoom(hSrcPortal)));
#line 4522
	D2ASSERT(hOtherPortal);
	bFlags = (BYTE)(UnitGetObjectFlags(hOtherPortal) | 3);
	UnitSetObjectFlags(hOtherPortal, bFlags);
}

void __fastcall ObjectModeWellHealPet(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, void *pArg);

int __fastcall ObjectModeOperateWell(OBJOPERATE *ptOperate)
{
	OBJECTSTXT *ptTxt;
	BYTE bCharges;
	UNIT *hPlayer;
	GAME *ptGame;
	BOOL fRestored;
	DWORD dwMax;
	DWORD dwValue;
	DWORD dwFlags;
	DWORD dwNew;
	void *ptList;
	BYTE bMax;
	int nCharges;
	BYTE bStep;

	ptTxt = UnitGetObjectClassInfoPtr(ptOperate->hObject);
	bCharges = ptOperate->hObject->uTypeData.ptObjectData->bKind;
	if (!bCharges)
		return 0;
	hPlayer = ptOperate->hPlayer;
	ptGame = ptOperate->ptGame;
	fRestored = FALSE;
	dwMax = StatsUnitCalcMaxHp(hPlayer);
	dwValue = StatsUnitGetValue(hPlayer, STATS_HITPOINTS, 0);
	dwFlags = ptTxt->Param[3];
	if (dwValue < dwMax && (dwFlags & 2))
	{
		dwNew = (ptTxt->Param[1] * dwMax >> 8) + dwValue;
		if (dwNew > dwMax)
			dwNew = dwMax;
		StatsUnitSetValue(hPlayer, STATS_HITPOINTS, dwNew, 0);
		PlrMsgStatChanged(hPlayer, STATS_HITPOINTS, dwNew, hPlayer);
		fRestored = TRUE;
	}
	dwMax = StatsUnitCalcMaxMana(hPlayer);
	dwValue = StatsUnitGetValue(hPlayer, STATS_MANA, 0);
	if (dwValue < dwMax && (dwFlags & 1))
	{
		dwNew = (ptTxt->Param[1] * dwMax >> 8) + dwValue;
		if (dwNew > dwMax)
			dwNew = dwMax;
		StatsUnitSetValue(hPlayer, STATS_MANA, dwNew, 0);
		PlrMsgStatChanged(hPlayer, STATS_MANA, dwNew, hPlayer);
		fRestored = TRUE;
	}
	dwMax = StatsUnitCalcMaxStamina(hPlayer);
	dwValue = StatsUnitGetValue(hPlayer, STATS_STAMINA, 0);
	if (dwValue < dwMax)
	{
		dwNew = (ptTxt->Param[1] * dwMax >> 8) + dwValue;
		if (dwNew > dwMax)
			dwNew = dwMax;
		StatsUnitSetValue(hPlayer, STATS_STAMINA, dwNew, 0);
		PlrMsgStatChanged(hPlayer, STATS_STAMINA, dwNew, hPlayer);
		fRestored = TRUE;
	}
	ptList = StatsFindListByState(hPlayer, STATE_POISON);
	if (ptList)
	{
		StatsUnitUnlinkList(hPlayer, ptList);
		StatsListFree(ptList);
		fRestored = TRUE;
	}
	ptList = StatsFindListByState(hPlayer, STATE_FREEZE);
	if (ptList)
	{
		StatsUnitUnlinkList(hPlayer, ptList);
		StatsListFree(ptList);
		fRestored = TRUE;
	}
	if (SUnitNpcCureStates(hPlayer))
		fRestored = TRUE;
	PlayerPetsForEach(ptGame, hPlayer, ObjectModeWellHealPet, &fRestored);
	if (!fRestored)
		return 0;
	bCharges--;
	bMax = ObjectRegenerateMax(ptTxt);
	if (bCharges <= bMax)
	{
		nCharges = bCharges;
		bStep = (BYTE)(bMax / ObjectRegenerateModes());
		if (!(nCharges % bStep))
			UnitSetMode(ptOperate->hObject, ObjectRegenerateModes() - nCharges / ptTxt->Param[2]);
	}
	ptOperate->hObject->uTypeData.ptObjectData->bKind = bCharges;
	EventAdd(ptOperate->ptGame, ptOperate->hObject, EVENT_RUN_AI, ptTxt->Param[0] + ptOperate->ptGame->nFrame + 1, 0, 0);
	return 0;
}

void __fastcall ObjectModeWellHealPet(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, void *pArg)
{
	int nLife;
	int nMax;
	void *ptList;

	nLife = StatsUnitGetValue(hPet, STATS_HITPOINTS, 0);
	nMax = StatsUnitCalcMaxHp(hPet);
	if (nLife < nMax)
	{
		StatsUnitSetValue(hPet, STATS_HITPOINTS, nMax, 0);
		*(BYTE *)pArg = 1;
	}
	ptList = StatsFindListByState(hPet, STATE_POISON);
	if (ptList)
	{
		StatsUnitUnlinkList(hPet, ptList);
		StatsListFree(ptList);
	}
	ptList = StatsFindListByState(hPet, STATE_FREEZE);
	if (ptList)
	{
		StatsUnitUnlinkList(hPet, ptList);
		StatsListFree(ptList);
	}
	SUnitNpcCureStates(hPet);
}

int __fastcall ObjectModeOperateTreasureChest(OBJOPERATE *ptOperate)
{
	OBJECTSTXT *ptTxt;

	if (UnitGetMode(ptOperate->hObject) != 0)
		return 0;
	ptTxt = ObjTblsGetObject(UnitGetClass(ptOperate->hObject));
	if (SeedRoll(ptOperate->ptSeed, 100) < 90)
	{
		if (ObjectDropOne(ptOperate, 0))
			UnitSetMode(ptOperate->hObject, 5);
		return 0;
	}
	UnitSetMode(ptOperate->hObject, 1);
	EventAdd(ptOperate->ptGame, ptOperate->hObject, EVENT_MODEEND, ((DWORD)ptTxt->FrameCnt[1] >> 8) + ptOperate->ptGame->nFrame + 1, 0, 0);
	EventAdd(ptOperate->ptGame, ptOperate->hObject, EVENT_AURA, ptOperate->ptGame->nFrame + 20, 0, 0);
	return 0;
}

UNIT * __fastcall SkillsDropItem(GAME *ptGame, UNIT *hUnit, DWORD dwCode, DWORD dwQuality)
{
	ITEMCREATE tCreate;
	COLPOINT tCoord;
	COLPOINT tSpawn;
	GAMEROOM *hRoom;
	int nIndex;

	nIndex = ItemTblsFindItemIndexByCode(dwCode);
	if (!(nIndex == -1)) {
		UnitGetPosition(hUnit, &tCoord);
		hRoom = ITEMSFindDropSpot(UnitGetPathRoom(hUnit), &tCoord, &tSpawn, 1);
		if (hRoom)
		{
		memset(&tCreate, 0, sizeof(ITEMCREATE));
		tCreate.hSpawner = hUnit;
		tCreate.ptSeed = NULL;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = nIndex;
		tCreate.dwMode = 3;
		tCreate.nX = tSpawn.nX;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hRoom;
		tCreate.dwQuality = dwQuality;
		tCreate.wCreateFlags = 1;
		tCreate.nLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		}
	}
	return NULL;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00585a80) */
UNIT * __fastcall ObjectModeDropClass(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwQuality)
{
	ITEMCREATE tCreate;
	COLPOINT tCoord;
	COLPOINT tSpawn;
	GAMEROOM *hRoom;

	if (nClass < 0)
		return NULL;
	UnitGetPosition(hUnit, &tCoord);
	hRoom = ITEMSFindDropSpot(UnitGetPathRoom(hUnit), &tCoord, &tSpawn, 1);
	if (hRoom == NULL)
		return NULL;
	memset(&tCreate, 0, sizeof(ITEMCREATE));
	tCreate.hSpawner = hUnit;
	tCreate.ptSeed = NULL;
	tCreate.wVersion = ptGame->wField50New;
	tCreate.ptGame = ptGame;
	tCreate.dwClassId = nClass;
	tCreate.dwMode = 3;
	tCreate.nX = tSpawn.nX;
	tCreate.nY = tSpawn.nY;
	tCreate.hRoom = hRoom;
	tCreate.dwQuality = dwQuality;
	tCreate.wCreateFlags = 1;
	tCreate.nLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
	return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
}

UNIT *__fastcall ObjectDropOne(OBJOPERATE *pObjectParam, int nArg)
{
	GAME *ptGame;
	GAMEROOM *hRoom;
	int nLevelId;
	BYTE bAct;
	OBJECTSTXT *ptTypeData;
	int nMonLvl;
	int nStart;
	int nEnd;
	int nRange;
	int nThird;
	int nIndex;
	struct TREASURECLASSREC *ptTC;
	UNIT *ahItems[6];
	int nItems;

#line 4802
	D2ASSERT(pObjectParam->hObject);
	ptGame = SUnitGetGame(pObjectParam->hObject);
#line 4804
	D2ASSERT(ptGame);
	ptTypeData = UnitGetObjectClassInfoPtr(pObjectParam->hObject);
#line 4806
	D2ASSERT(ptTypeData);
	hRoom = UnitGetPathRoom(pObjectParam->hObject);
	if (hRoom == NULL)
		return NULL;
	nLevelId = DungeonRoomGetLevelId(hRoom);
	bAct = DrlgGetActNum(nLevelId);
	nMonLvl = LvlTblsGetMonLvl(nLevelId, ptGame->bDifficultyLevel, ptGame->fExpansion);
	nStart = LvlTblsGetMonLvl(sgatActLevels[bAct].nStart, ptGame->bDifficultyLevel, ptGame->fExpansion);
	nEnd = LvlTblsGetMonLvl(sgatActLevels[bAct].nEnd, ptGame->bDifficultyLevel, ptGame->fExpansion);
	nRange = nEnd - nStart;
	if (nRange < 0)
		nRange = -nRange;
	nThird = (nRange + 1) / 3;
	if (nMonLvl < nStart + nThird)
		nIndex = 0;
	else if (nMonLvl < nStart + 2 * nThird)
		nIndex = 1;
	else
		nIndex = 2;
	ptTC = MonsterTblsGetChestTreasureClass(ptGame->bDifficultyLevel, bAct, nIndex);
	if (ptTC == NULL)
		return NULL;
	nItems = 0;
	memset(ahItems, 0, sizeof(ahItems));
	ITEMSDropTreasureClass(ptGame, pObjectParam->hObject, pObjectParam->hPlayer, ptTC, nArg, nIndex, FALSE, ahItems, &nItems, 6);
	return ahItems[0];
}

UNIT *__fastcall ObjectModeRollDrop(OBJOPERATE *pObjectParam)
{
	if ((DWORD)SeedRoll(pObjectParam->ptSeed, 100) <= 20)
		return ObjectDropOne(pObjectParam, 0);
	return NULL;
}
