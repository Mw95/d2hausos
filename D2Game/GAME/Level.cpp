/* The statement logic of the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\GAME\\Level.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "Arena.h"
#include "Clients.h"
#include "Level.h"
#include "SCmd.h"
#include "../ITEMS/Items.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/Monster.h"
#include "../QUESTS/a2q3.h"
#include "../MONSTER/MonsterMsg.h"
#include "../OBJECTS/ObjMode.h"
#include "../OBJECTS/Objects.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrModes.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../UNIT/sunitproxy.h"
#include "../ITEMS/ItemMode.h"
#include "D2Net.h"

#define NUM_LEVEL_IDS		133

struct DUNGEONROOMNODE
{
 	DWORD		dwType;
 	DWORD		dwUnitId;
 	struct DUNGEONROOMNODE	*pNext;
};

static __inline void LevelSendChangedUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	DWORD eType;
	BOOL fSent;

#line 21
	D2ASSERT(hUnit);
	eType = UnitGetType(hUnit);
	fSent = FALSE;
	if (UnitReadFlag0(hUnit, UNITFLAG0_SENT) && ClientGetPlayerUnit(ptClient, FALSE) != hUnit)
	{
		if (eType == UNIT_MISSILE)
			return;
		SUnitMsgSendUnit(ptGame, hUnit, ptClient);
		fSent = TRUE;
	}
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		PlrModeSendUnit(ptGame, hUnit, ptClient, fSent);
		break;
	case UNIT_MONSTER:
		MonsterModeUpdateClient(ptGame, hUnit, ptClient, fSent);
		break;
	case UNIT_OBJECT:
		ObjectModeSendToClient(ptGame, hUnit, ptClient);
		break;
	case UNIT_ITEM:
		INVENTORYModeSendChangedItem(hUnit, ptClient);
		break;
	}
}

static __inline void LevelSendRoomUnits(GAME *ptGame, GAMEROOM *hRoom, CLIENT *ptClient)
{
	UNIT *hUnit;
	UNIT *hNext;

#line 68
	D2ASSERT(hRoom);
	for (hUnit = hRoom->ptUnitChanged; hUnit; hUnit = hNext)
	{
		hNext = hUnit->ptChangedNext;
		LevelSendChangedUnit(ptGame, hUnit, ptClient);
	}
}

void __fastcall LevelSendNearUnits(GAME *ptGame, GAMEROOM *hRoom, CLIENT *ptClient)
{
	GAMEROOM **pptNear;
	int dwNumNear;
	DWORD i;

	if (!(ptGame->ptAct[ClientGetAct(ptClient)])->dwUnitsChanged)
		return;
#line 87
	D2ASSERT(hRoom);
	DungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		LevelSendRoomUnits(ptGame, pptNear[i], ptClient);
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0053a6f0): its assert lines 98 and 117 stand between 87 and 132, which are 1.10's */
void __fastcall SUnitSendNewToClient(UNIT *hUnit, CLIENT *ptClient);

static __inline void LevelSendRoomNewUnits(GAMEROOM *hRoom, CLIENT *ptClient)
{
	UNIT *hUnit;

#line 98
	D2ASSERT(hRoom);
	for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
		SUnitSendNewToClient(hUnit, ptClient);
}

void __fastcall LevelSendNearNewUnits(GAMEROOM *hRoom, CLIENT *ptClient)
{
	GAMEROOM **pptNear;
	int dwNumNear;
	DWORD i;

#line 117
	D2ASSERT(hRoom);
	DungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
		LevelSendRoomNewUnits(pptNear[i], ptClient);
}

void __fastcall LevelSendNearRemovals(GAMEROOM *hRoom, CLIENT *ptClient)
{
	GAMEROOM **pptNear;
	int dwNumNear;
	DWORD i;
	UNIT *hUnit;
	DWORD dwType;
	DWORD dwUnitId;
	DUNGEONROOMNODE *pNode;

#line 132
	D2ASSERT(hRoom);
	DungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
#line 136
	D2ASSERT(hUnit);
	dwType = UnitGetType(hUnit);
	dwUnitId = UnitGetId(hUnit);
	for (i = 0; i < dwNumNear; i++)
	{
		for (pNode = DungeonRoomGetNodes(pptNear[i]); pNode; pNode = pNode->pNext)
		{
			if (pNode->dwType != dwType || pNode->dwUnitId != dwUnitId)
				SCmdSendUnitRemove(ptClient, S2C_UNIT_DESPAWN, (BYTE)pNode->dwType, pNode->dwUnitId);
		}
	}
}

void __fastcall LevelFreeRoomNodes(GAME *ptGame)
{
	ACT **pptAct;
	ACT *ptAct;
	GAMEROOM *hRoom;
	int nActs;

	pptAct = ptGame->ptAct;
	for (nActs = NUM_ACTS; nActs; nActs--, pptAct++)
	{
		ptAct = *pptAct;
		if (ptAct == NULL || !ptAct->dwRoomNodesAdded)
			continue;
		for (hRoom = DungeonActGetFirstRoom(ptAct); hRoom; hRoom = hRoom->ptActNext)
			DungeonRoomFreeNodes(hRoom);
		ptAct->dwRoomNodesAdded = 0;
	}
}

void __fastcall LevelRoomEnterView(GAME *ptGame, GAMEROOM *hRoom, CLIENT *ptClient)
{
	GAMERECT atRect[2];
	UNIT *hUnit;
	UNIT *hPlayer;

#line 207
	D2ASSERT(hRoom);
	DungeonRoomCopyRects(hRoom, atRect);
	SCmdSendRoom(ptClient, DungeonRoomGetLevelId(hRoom), (WORD)atRect[1].nX, (WORD)atRect[1].nY);
	DungeonRoomAddClient(hRoom, ptClient);
	if (hRoom->nNumClients <= 1)
	{
		for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
			switch (UnitGetType(hUnit)) { case UNIT_MONSTER:
				MonsterRestartAi(ptGame, hUnit); break; }
	}
	hUnit = hRoom->ptUnitFirst;
	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	for (; hUnit; hUnit = hUnit->ptRoomNext)
		if (hPlayer != hUnit)
			SUnitMsgSendUnit(ptGame, hUnit, ptClient);
}

void __fastcall LevelRoomLeaveView(GAME *ptGame, GAMEROOM *hRoom, CLIENT *ptClient)
{
	GAMERECT atRect[2];
	UNIT *hUnit;

#line 260
	D2ASSERT(hRoom);
	for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
		SUnitMsgSendRemove(hUnit, ptClient);
	DungeonRoomRemoveClient(hRoom, ptClient);
	if (!hRoom->nNumClients)
	{
		for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
			switch (UnitGetType(hUnit)) { case UNIT_MONSTER:
				MonsterRemoveEvents(ptGame, hUnit); break; }
	}
	DungeonRoomCopyRects(hRoom, atRect);
	SCmdSendRoomLeave(ptClient, DungeonRoomGetLevelId(hRoom), (WORD)atRect[1].nX, (WORD)atRect[1].nY);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0053aaa0, 0053ab10): its assert lines 305 and 321 stand between 1.10's 87 and 334, and the file has kept its numbers */
void __fastcall PlayerClearTarget(GAME *ptGame, UNIT *hPlayer, UNIT *hTarget);
void __fastcall MonsterClearTarget(GAME *ptGame, UNIT *hMonster, UNIT *hTarget);

static __inline void LevelClearTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		PlayerClearTarget(ptGame, hUnit, hTarget);
		break;
	case UNIT_MONSTER:
		MonsterClearTarget(ptGame, hUnit, hTarget);
		break;
	}
}

void __fastcall LevelClearRoomTargets(GAME *ptGame, GAMEROOM *hRoom, UNIT *hTarget)
{
	UNIT *hUnit;

#line 305
	D2ASSERT(hRoom);
	for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
		LevelClearTarget(ptGame, hUnit, hTarget);
}

void __fastcall LevelClearNearTargets(GAME *ptGame, GAMEROOM *hRoom, UNIT *hTarget)
{
	GAMEROOM **pptNear;
	int dwNumNear;
	DWORD i;

#line 321
	D2ASSERT(hRoom);
	DungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
		LevelClearRoomTargets(ptGame, pptNear[i], hTarget);
}

void __fastcall LevelRemoveClientNear(GAMEROOM *hRoom, CLIENT *ptClient)
{
	GAMEROOM **pptNear;
	int dwNumNear;
	DWORD i;

#line 334
	D2ASSERT(hRoom);
	DungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
		DungeonRoomRemoveClient(pptNear[i], ptClient);
}

void __fastcall LevelSendActInit(GAME *ptGame, CLIENT *ptClient)
{
	BYTE bAct;
	ACT **pptAct;
	DWORD dwLevelId;
	SCMDENVPACKET tPacket;
	int nCycle;
	int nAngle;
	BOOL fAlt;

	bAct = ClientGetAct(ptClient);
	pptAct = &ptGame->ptAct[bAct];
	dwLevelId = DungeonActGetInitialLevelId(*pptAct);
	SCmdSendLoadAct(ptClient, S2C_LEVEL_LOAD, bAct, ptGame->dwSeed, ptGame->dwObjRegionSeed, (WORD)dwLevelId);
	EnvGetState(*pptAct, &nCycle, &nAngle, &fAlt);
	tPacket.bCmd = S2C_ROOM_OP;
	tPacket.dwCycle = nCycle;
	tPacket.dwAngle = nAngle;
	tPacket.bAlt = (BYTE)fAlt;
	SCmdSendEnv(ptClient, &tPacket);
}

void __fastcall LevelChangeAct(GAME *ptGame, CLIENT *ptClient, DWORD dwLevelId, DWORD dwArg)
{
	BYTE bNewAct;
	UNIT *hUnit;
	GAMEROOM *hRoom;
	GAMEROOM *hOldRoom;
	void *ptPath;
	int nX;
	int nY;
	BOOL fRet;
	COLPOINT tCoord;

	if (ArenaTestNoActChange(ptGame))
		return;
	bNewAct = DrlgGetActNum(dwLevelId);
#line 415
	D2ASSERT(bNewAct != ptClient->bAct);
	LevelLoadAct(ptGame, bNewAct);
	ClientSetState(ptClient, 5);
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
#line 431
	D2ASSERT(hUnit);
	if (!ptGame->fExpansion && UnitGetType(hUnit) == UNIT_PLAYER)
		PlayerPetsClearAll(ptGame, hUnit);
	SkillsEndWolfForm(hUnit);
	hRoom = DungeonGetActStartRoom(ptGame->ptAct[bNewAct], dwLevelId, dwArg, &nX, &nY, UnitGetSizeX(hUnit));
	if (hRoom == NULL)
		return;
	tCoord.nX = nX;
	tCoord.nY = nY;
	hRoom = CollisnFindSpawnPointStep(hRoom, &tCoord, UnitGetSizeX(hUnit), 7305, 5);
	if (hRoom == NULL)
		return;
	nX = tCoord.nX;
	nY = tCoord.nY;
	ptPath = hUnit->ptPath;
	hOldRoom = UnitGetPathRoom(hUnit);
	fRet = StepTeleportUnit(ptPath, hUnit, 0, 0, 0);
#line 465
	D2ASSERT(fRet);
	SUnitUpdateClients(ptGame, hUnit, hOldRoom);
	fRet = StepTeleportUnit(ptPath, hUnit, hRoom, nX, nY);
#line 470
	D2ASSERT(fRet);
	ClientSetRoom(ptClient, NULL);
	SCmdSendCmd(ptClient, S2C_ACT_LEAVE);
	ClientSetAct(ptClient, bNewAct);
	hUnit->bAct = bNewAct;
	hUnit->ptAct = ptGame->ptAct[bNewAct];
	LevelSendActInit(ptGame, ptClient);
	ClientSetRoom(ptClient, hRoom);
	UnitRoomAddToChangedList(hUnit);
	hUnit->dwFlags |= UNITFLAG_TELEPORTED;
	SUnitUpdateClients(ptGame, hUnit, NULL);
	UnitRoomAddToChangedList(hUnit);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		PlayerPetsWarp(ptGame, hUnit, UnitReadX(hUnit), UnitReadY(hUnit));
}

void __fastcall LevelWarpUnit(GAME *ptGame, UNIT *hUnit, DWORD dwLevelId, DWORD dwArg)
{
	BYTE bAct;
	CLIENT *hClient;
	GAMEROOM *hRoom;
	DWORD dwOldLevelId;
	int nX;
	int nY;

	bAct = DrlgGetActNum(dwLevelId);
#line 506
	hClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
#line 507
	D2ASSERT(hClient);
	dwOldLevelId = 0;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom)
		dwOldLevelId = DungeonRoomGetLevelId(hRoom);
	if (bAct != ClientGetAct(hClient))
	{
		SUnitProxyChangeLevel(ptGame, hUnit, dwOldLevelId, dwLevelId);
		LevelChangeAct(ptGame, hClient, dwLevelId, dwArg);
		return;
	}
	hRoom = DungeonGetActStartRoom(ptGame->ptAct[bAct], dwLevelId, dwArg, &nX, &nY, UnitGetSizeX(hUnit));
	if (hRoom)
		SUnitMoveToRoom(ptGame, hUnit, hRoom, nX, nY, 0, 0);
}

static __inline void LevelInitActI(GAME *ptGame, char bAct)
{
	int eLevelId;

	if (ArenaTestNoActChange(ptGame))
		eLevelId = ArenaGetLevelId(ptGame);
	else
		eLevelId = DungeonActGetTownLevelId(bAct);
	ptGame->ptAct[(BYTE)bAct] = DungeonNewAct(bAct, ptGame->dwSeed, 0, ptGame, ptGame->bDifficultyLevel, ptGame->pMemPool, eLevelId, 0, 0);
	A2Q3ActLoaded(ptGame, bAct);
}

void __fastcall LevelLoadAct(GAME *ptGame, BYTE bAct)
{
	if (ptGame->ptAct[bAct] == NULL)
		LevelInitActI(ptGame, bAct);
}

void __fastcall LevelFreeGameUnits(GAME *ptGame)
{
	GameFreeMonsterUnits(ptGame);
	ObjectFreeAll(ptGame);
	PlayerFreeAll(ptGame);
	ITEMSFreeAll(ptGame);
	MissilesFreeAll(ptGame);
	SUnitFreeTiles(ptGame);
}

void __fastcall LevelUpdateChangedUnits(GAME *ptGame)
{
	ACT **pptAct;
	GAMEROOM *hRoom;
	UNIT *hUnit;
	int nActs;

	pptAct = ptGame->ptAct;
	for (nActs = NUM_ACTS; nActs; nActs--, pptAct++)
	{
		if (!*pptAct || !(*pptAct)->dwUnitsChanged)
			continue;
		for (hRoom = DungeonActGetFirstRoom(*pptAct); hRoom; hRoom = hRoom->ptActNext)
		{
			for (hUnit = hRoom->ptUnitChanged; hUnit; hUnit = hUnit->ptChangedNext)
				SUnitReset(ptGame, hUnit);
			UnitRoomClearChangedList(hRoom);
		}
		(*pptAct)->dwUnitsChanged = 0;
	}
	ArenaClearTagSendFlag(ptGame);
}

#pragma pack(push, 1)
struct LEVELSYSPACKET
{
	BYTE		bCmd;
	char		szName[16];
	BYTE		unobserved_11[49 - 17];
	WORD		wNumPlayers;
	WORD		wGameId;
};
#pragma pack(pop)

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0053b090), line 660 */
int __fastcall LevelCountRooms(GAME *ptGame, BYTE bAct)
{
	GAMEROOM *hRoom;
	int nRooms;

#line 660
	D2ASSERT(bAct < NUM_ACTS);
	hRoom = DungeonActGetFirstRoom(ptGame->ptAct[bAct]);
	nRooms = 0;
	for (; hRoom; hRoom = hRoom->ptActNext)
		nRooms++;
	return nRooms;
}

DWORD __fastcall LevelSendSysPlayer(DWORD dwClientId, WORD wGameId, WORD wNumPlayers, const char *szName)
{
	LEVELSYSPACKET tPacket;

	tPacket.wGameId = wGameId;
	tPacket.bCmd = 177;
	tPacket.wNumPlayers = wNumPlayers;
	SStrCopy(tPacket.szName, szName, 16);
	return D2NetServerSend(0, dwClientId, (const BYTE *)&tPacket, sizeof(tPacket));
}
