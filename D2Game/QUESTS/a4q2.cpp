/* The statement logic of the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "..\\D2Game/Quests/a4q2.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Game.h"
#include "../GAME/Level.h"
#include "../GAME/SCmd.h"
#include "../PLAYER/Player.h"
#include "../UNIT/Party.h"
#include "QUESTS.h"
#include "a4q2.h"
#include "../UNIT/SUnit.h"

#define A4Q2_NPC			367
#define A4Q2_NPC2			246
#define A4Q2_MONSTER		243
#define PARTY_NONE			65535

static QUESTNPCTABLE sgtA4Q2Npcs[7] =
{
	{ { { 367, 681, { 0, 0 }, 1 } }, 1 },
	{ { { 367, 683, { 0, 0 }, 2 }, { 246, 682, { 0, 0 }, 2 } }, 2 },
	{ { { 367, 684, { 0, 0 }, 1 }, { 246, 685, { 0, 0 }, 1 } }, 2 },
	{ { { 367, 684, { 0, 0 }, 2 }, { 246, 685, { 0, 0 }, 2 } }, 2 },
	{ { { 367, 20000, { 0, 0 }, 1 }, { 246, 20001, { 0, 0 }, 1 } }, 2 },
	{ { { 367, 20000, { 0, 0 }, 2 }, { 246, 20001, { 0, 0 }, 2 } }, 2 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA4Q2NpcTable[5] = { -1, 0, 1, -1, -1 };

void __fastcall A4Q2CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg);
static BYTE __fastcall A4Q2Sequence(QUEST *pQuestThis);
static void __fastcall A4Q2NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A4Q2FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A4Q2Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A4Q2ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A4Q2SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall A4Q2Activate(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A4Q2PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A4Q2PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A4Q2UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A4Q2FlagInAct(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A4Q2SendFinished(GAME *ptGame, UNIT *hUnit, void *pArg);
static BYTE __fastcall A4Q2Timer(GAME *ptGame, QUEST *pQuest);
static BOOL __fastcall A4Q2WarpPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A4Q2CreditParty(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A4Q2CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg);

BYTE __fastcall A4Q2Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A4Q2_NPC)
	{
		if (!StepTestGridBit(pPlayerRecord, 26, 0) && !StepTestGridBit(pPlayerRecord, 26, 15) && pQuest->bState == 1)
			return TRUE;
		if (!pQuest->ptGame->fExpansion && StepTestGridBit(pPlayerRecord, 26, 0) && StepTestGridBit(pPlayerRecord, 26, 7))
			return TRUE;
		if (pQuest->ptGame->fExpansion && StepTestGridBit(pPlayerRecord, 26, 0) && !StepTestGridBit(pPlayerRecord, 26, 9))
			return TRUE;
	}
	else if (nNpcClass == A4Q2_NPC2)
	{
		if (!pQuest->ptGame->fExpansion && StepTestGridBit(pPlayerRecord, 26, 0) && StepTestGridBit(pPlayerRecord, 26, 6))
			return TRUE;
		if (pQuest->ptGame->fExpansion && StepTestGridBit(pPlayerRecord, 26, 0) && !StepTestGridBit(pPlayerRecord, 26, 8))
			return TRUE;
	}
	return FALSE;
}

void __fastcall A4Q2CreditPartyMember(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;
	void *pRecord;
	GAMEROOM *hRoom;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 26, 0) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) != 3)
		return;
	QuestRecordSetBit(pRecord, 26, 13);
	QuestRecordSetBit(pRecord, 26, 0);
	QuestRecordClearMidBits(pRecord, 26);
	if (!ptGame->fExpansion)
	{
		QuestRecordSetBit(pRecord, 26, 6);
		QuestRecordSetBit(pRecord, 26, 7);
#line 592
		ClientSetStep(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 4, ptGame->bDifficultyLevel);
	}
	pQuest = QuestsFind(ptGame, 23);
	if (pQuest)
		((A4Q2RECORD *)pQuest->pQuestRecord)->nPlayersCredited++;
}

BOOL __fastcall A4Q2MonstersReleased(GAME *ptGame  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 23);
	if (pQuest) {
		return ((A4Q2RECORD *)pQuest->pQuestRecord)->bMonstersReleased; }
	return FALSE;
}

static BYTE __fastcall A4Q2Sequence(QUEST *pQuestThis  )
{
	if (!pQuestThis->bState && pQuestThis->bActive == 1)
	{
#line 145
		QuestsSetState(pQuestThis, 1, D2_THIS_FILE, __LINE__);
	}
	return TRUE;
}

static __inline void A4Q2SetTownWaypointI(GAME *ptGame, UNIT *hPlayer)
{
	WORD *pwWaypoints;
	WORD wIndex;

	if (WaypointGetLevelIndex(109, &wIndex))
	{
		pwWaypoints = PlayerReadWaypoints(ptGame, hPlayer);
		WaypointSetField(pwWaypoints, wIndex);
	}
}

static __inline void A4Q2MakePortalI(A4Q2RECORD *pQuestRecord, QUESTPARAM *pqParam)
{
	GAMEROOM *hSpot;
	GAMECOORD tCoord;
	UNIT *hPortal;

	UnitGetPosition(pqParam->hEventUnit, &tCoord);
	tCoord.dwX += 5;
	hSpot = UnitGetPathRoom(pqParam->hEventUnit);
	QuestsFindSpot(UnitGetPathRoom(pqParam->hEventUnit), &tCoord, 2, 1024, &hSpot, 12);
	if (hSpot == NULL)
		return;
	hPortal = SUnitCreate(UNIT_OBJECT, 566, tCoord.dwX, tCoord.dwY, pqParam->ptGame, hSpot, 1, 1, 0);
	if (hPortal == NULL)
		return;
	pQuestRecord->bPortalPending = 0;
	pQuestRecord->bPortalMade = 1;
	hPortal->dwFlags0 |= 50331648;
}

static void __fastcall A4Q2NpcMessage(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A4Q2RECORD *pQuestRecord;
	GAME *ptGame;
	UNIT *hPlayer;
	WORD wNpcClass;
	WORD wMessage;
	void *pRecord;

	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	if (wNpcClass == A4Q2_NPC)
	{
		if (wMessage == 681)
		{
			pQuestRecord->bTyraelMessageDone = 1;
#line 225
			QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A4Q2FlagPlayer);
			QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
			return;
		}
		if (wMessage == 684)
		{
			hPlayer = pqParam->hPlayer;
			ptGame = pQuest->ptGame;
			pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
			QuestRecordClearBit(pRecord, 26, 7);
			return;
		}
		if (wMessage != 20000)
			return;
		ptGame = pQuest->ptGame;
		if (!ptGame->fExpansion)
			return;
		hPlayer = pqParam->hPlayer;
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		QuestRecordSetBit(pRecord, 26, 9);
		if (!pQuestRecord->bPortalMade)
			A4Q2MakePortalI(pQuestRecord, pqParam);
		return;
	}
	if (wNpcClass != A4Q2_NPC2)
		return;
	if (wMessage == 685)
	{
		hPlayer = pqParam->hPlayer;
		ptGame = pQuest->ptGame;
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		QuestRecordClearBit(pRecord, 26, 6);
		return;
	}
	if (wMessage != 20001)
		return;
	hPlayer = pqParam->hPlayer;
	ptGame = pQuest->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	QuestRecordSetBit(pRecord, 26, 8);
}

static BOOL __fastcall A4Q2FlagPlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 26, 0) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 23);
	if (pQuest == NULL)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 26, 2);
		return FALSE;
	}
	if (pQuest->bState != 3)
		return FALSE;
	if (pQuest->bStatus == 1)
	{
		QuestRecordSetBit(pRecord, 26, 3);
		return FALSE;
	}
	QuestRecordSetBit(pRecord, 26, 4);
	return FALSE;
}

static void __fastcall A4Q2Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	DWORD dwBit0;
	DWORD dwBit13;
	DWORD dwBit7;
	DWORD dwBit6;
	DWORD dwBit9;
	DWORD dwBit8;
	int nNpcClass;
	int nTable;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	dwBit0 = StepTestGridBit(pRecord, pQuest->eFilter, 0);
	dwBit13 = StepTestGridBit(pRecord, pQuest->eFilter, 13);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	dwBit7 = StepTestGridBit(pRecord, 26, 7);
	dwBit6 = StepTestGridBit(pRecord, 26, 6);
	dwBit9 = StepTestGridBit(pRecord, 26, 9);
	dwBit8 = StepTestGridBit(pRecord, 26, 8);
	if (!pQuest->ptGame->fExpansion)
	{
		if (dwBit7 && nNpcClass == A4Q2_NPC)
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 2);
			return;
		}
		if (dwBit6 && nNpcClass == A4Q2_NPC2)
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 2);
			return;
		}
		if (dwBit7)
		{
			if (nNpcClass == A4Q2_NPC2)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
			return;
		}
		if (dwBit6)
		{
			if (nNpcClass == A4Q2_NPC)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
			return;
		}
	}
	if (dwBit0 == 1)
	{
		if (!pQuest->ptGame->fExpansion)
			return;
		if (!dwBit9)
		{
			if (nNpcClass == A4Q2_NPC)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
			else if (nNpcClass == A4Q2_NPC2)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
		}
		if (!dwBit8)
		{
			if (nNpcClass == A4Q2_NPC2)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
			else if (nNpcClass == A4Q2_NPC)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
		}
		return;
	}
	if (pQuest->bState >= 4 && !dwBit13)
		return;
	if (!pQuest->bActive)
		return;
	if (!pQuest->bState)
		return;
	nTable = sgnA4Q2NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 7)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static void __fastcall A4Q2ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	UNIT *hPlayer;

	DWORD dwLevelNew;
	DWORD dwLevelOld;

	dwLevelNew = pqParam->dwLevelOld;
	dwLevelOld = pqParam->dwLevelNew;
	if (dwLevelNew == 103 && pQuest->bState == 2)
	{
		hPlayer = pqParam->hPlayer;
		if (StepTestGridBit(PlayerReadQuestRecord(pqParam->ptGame, hPlayer), pQuest->eFilter, 0) == 1)
			return;
		if (pQuest->bState < 3)
		{
#line 687
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
		}
		if (pQuest->bStatus < 1)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 1, NULL, A4Q2SendStatus, FALSE);
		}
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A4Q2FlagPlayer);
	}
	if (dwLevelOld != 108)
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bState < 3)
	{
#line 703
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	}
	if (pQuest->bStatus < 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A4Q2SendStatus, TRUE);
	}
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A4Q2FlagPlayer);
}

void __fastcall A4Q2Init(QUEST *pQuest  )
{
	A4Q2RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->bState = 0;
	pQuest->pStatusFilter = NULL;
	pQuest->pCallback[8] = A4Q2UnitKilled;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A4Q2ChangedLevel;
	pQuest->pCallback[0] = A4Q2Talk;
	pQuest->pCallback[2] = A4Q2Activate;
	pQuest->pCallback[11] = A4Q2NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A4Q2PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A4Q2PlayerJoined;
	pQuest->ptNpcTables = sgtA4Q2Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->eFilter = 26;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A4Q2Active;
#line 1048
	pQuestRecord = (A4Q2RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A4Q2RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	pQuest->pSequence = A4Q2Sequence;
	memset(pQuestRecord, 0, sizeof(A4Q2RECORD));
}

BOOL __fastcall A4Q2SendStatus(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 26, 0) || StepTestGridBit(pRecord, 26, 15)) && !StepTestGridBit(pRecord, 26, 13) && !StepTestGridBit(pRecord, 26, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 23);
	return FALSE;
}

void __fastcall A4Q2Activate(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A4Q2RECORD *pQuestRecord;
	GAMEROOM *hSpot;
	GAMECOORD tCoord;
	UNIT *hPortal;

	if ((WORD)UnitGetClass(pqParam->hEventUnit) != A4Q2_NPC)
		return;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bTyraelMessageDone == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A4Q2SendStatus, TRUE);
		pQuestRecord->bTyraelMessageDone = 0;
	}
	if (!pQuest->ptGame->fExpansion || !pQuestRecord->bPortalPending || pQuestRecord->bPortalMade)
		return;
	UnitGetPosition(pqParam->hEventUnit, &tCoord);
	tCoord.dwX += 5;
	hSpot = UnitGetPathRoom(pqParam->hEventUnit);
	QuestsFindSpot(UnitGetPathRoom(pqParam->hEventUnit), &tCoord, 2, 1024, &hSpot, 12);
	if (hSpot == NULL)
		return;
	hPortal = SUnitCreate(UNIT_OBJECT, 566, tCoord.dwX, tCoord.dwY, pqParam->ptGame, hSpot, 1, 1, 0);
	if (hPortal == NULL)
		return;
	pQuestRecord->bPortalPending = 0;
	pQuestRecord->bPortalMade = 1;
	hPortal->dwFlags0 |= 50331648;
}

void __fastcall A4Q2PlayerJoined(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	GAME *ptGame;

	ptGame = pqParam->ptGame;
	if (!ptGame->fExpansion)
		return;
	pRecord = PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
	if (!StepTestGridBit(pRecord, 26, 9))
		return;
	if (StepTestGridBit(pRecord, 28, 0))
		return;
	QuestRecordClearBit(pRecord, 26, 9);
}

void __fastcall A4Q2PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	if (pqParam->ptGame->fExpansion && StepTestGridBit(pRecord, 26, 9) && !StepTestGridBit(pRecord, 28, 0))
		QuestRecordClearBit(pRecord, 26, 9);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0))
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 15))
		return;
	if (StepTestGridBit(pRecord, 26, 4) == 1)
	{
		pQuest->bStatus = 2;
		pQuest->bState = 3;
		return;
	}
	if (StepTestGridBit(pRecord, 26, 3) == 1)
	{
		pQuest->bStatus = 1;
		pQuest->bState = 3;
		return;
	}
	if (StepTestGridBit(pRecord, 26, 2) == 1)
	{
		pQuest->bStatus = 1;
		pQuest->bState = 2;
	}
}

static BOOL __fastcall A4Q2FlagInAct(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 26, 0) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 26, 14);
	QuestsSendFlagInAct(hUnit, 23, 0);
	return FALSE;
}

static BOOL __fastcall A4Q2SendFinished(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecordX;
	SCMDQUESTSTATUS tCmd;
	CLIENT *ptClient;

	pRecordX = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecordX, 26, 13))
		return FALSE;
#line 420
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	memset(&tCmd, 0, sizeof(tCmd));
	tCmd.bCmd = 93;
	tCmd.bQuest = 23;
	tCmd.bStatusFlags = 2;
	SCmdSendQuestStatus(ptClient, &tCmd);
	SUnitSetEvent(hUnit, 75, hUnit);
	return FALSE;
}

static __inline void A4Q2WarpToFortress(GAME *ptGame, UNIT *hUnit)
{
	CLIENT *ptClient;
	SCMDQUESTSTATUS tCmd56;

	LevelWarpUnit(ptGame, hUnit, LEVEL_ACT_4_TOWN, 0);
#line 440
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	memset(&tCmd56, 0, sizeof(tCmd56));
	tCmd56.bCmd = 93;
	tCmd56.bQuest = 23;
	tCmd56.bStatusFlags = 1;
	SCmdSendQuestStatus(ptClient, &tCmd56);
}

static BOOL __fastcall A4Q2WarpPlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecordX;
	SCMDQUESTINFO tCmd49;

	PlayerInteractStart(ptGame, hUnit);
	(UnitGetPlrInfo(hUnit))->bBusy = TRUE;
	((A4Q2RECORD *)QuestsFind(ptGame, 23)->pQuestRecord)->hLastWarpedPlayer = hUnit;
	pRecordX = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecordX, 26, 13))
	{
		A4Q2WarpToFortress(ptGame, hUnit);
		return FALSE;
	}
	tCmd49.bCmd = 80;
	tCmd49.wQuest = 23;
#line 474
	SCmdSendQuestCommand(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tCmd49);
	return FALSE;
}

static BYTE __fastcall A4Q2Timer(GAME *ptGame  , QUEST *pQuest )
{
	A4Q2RECORD *pQuestRecord;
	UNIT *hObject;
	UNIT *hMonster;
	GAMEROOM *hRoom;
	int nX;
	int nY;

	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bSpawnPhase)
	{
		pQuestRecord->dwSpawnTicks++;
		if (pQuestRecord->dwSpawnTicks < 10)
			return FALSE;
		if (!pQuestRecord->bSpawnObjectKnown)
			goto lFalse;
		hObject = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->dwSpawnObjectId);
		if (hObject == NULL)
			goto lFalse;
		nY = UnitReadY(hObject);
		nX = UnitReadX(hObject);
		hRoom = UnitGetPathRoom(hObject);
		ptGame = pQuest->ptGame;
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, A4Q2_MONSTER, 1, -1, 0);
		if (hMonster == NULL)
			hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, A4Q2_MONSTER, 1, 5, 0);
		if (hMonster == NULL)
			hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, A4Q2_MONSTER, 1, 10, 0);
		if (hMonster == NULL)
			goto lFalse;
		hMonster->dwFlags0 |= 50331648;
		pQuestRecord->bDiabloSpawned = 1;
		if (hMonster == NULL)
			goto lFalse;
		pQuestRecord->bSpawnPhase = 0;
		pQuestRecord->bTimerPending = 0;
	}
	else if (pQuestRecord->bEndPhase)
	{
		if (pQuestRecord->bDropHostPending && pQuestRecord->dwEndTick + 95000 < GetTickCount())
		{
			pQuestRecord->bTimerPending = 0;
			pQuestRecord->bEndPhase = 0;
			pQuestRecord->bDropHostPending = 0;
			if (!pQuest->ptGame->fExpansion)
				GameDropHost(ptGame, NULL);
			return TRUE;
		}
		if (pQuestRecord->dwEndTick + 90000 < GetTickCount())
		{
			if (pQuestRecord->bWarpPending)
			{
				if (!pQuest->ptGame->fExpansion)
					SUnitIterate(ptGame, UNIT_PLAYER, NULL, A4Q2WarpPlayer);
				pQuestRecord->bWarpPending = 0;
			}
			return FALSE;
		}
		if (pQuestRecord->dwEndTick + 75000 < GetTickCount() && !pQuestRecord->bClientsFlushed)
		{
			pQuestRecord->bClientsFlushed = 1;
			GameFlushClients(ptGame);
		}
	lFalse:
		return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall A4Q2CreditParty(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecordX;
	WORD wParty;

	pRecordX = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecordX, 26, 13))
		return FALSE;
	wParty = SUnitGetParty(hUnit);
	if (wParty == PARTY_NONE)
		return FALSE;
	PartyForEach(ptGame, wParty, A4Q2CreditPartyMember, NULL);
	return FALSE;
}

static BOOL __fastcall A4Q2CreditNear(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	GAMEROOM **phNear;
	void *pRecord;
	GAMEROOM *hRoom;
	int dwNear;
	DWORD i;
	BOOL fNear;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 26, 0) == 1)
		return FALSE;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	pQuest = QuestsFind(ptGame, 23);
	if (pQuest == NULL)
		return FALSE;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	fNear = FALSE;
	if (hRoom == pQuestRecord->hDiabloDeathRoom)
		fNear = TRUE;
	else
	{
		DungeonRoomGetNear(hRoom, &phNear, &dwNear);
		for (i = 0; i < dwNear; i++)
		{
			if (phNear[i] == pQuestRecord->hDiabloDeathRoom)
			{
				fNear = TRUE;
				break;
			}
		}
	}
	if (StepTestGridBit(pRecord, 26, 0))
		return FALSE;
	if (StepTestGridBit(pRecord, 26, 1))
		return FALSE;
	if (!fNear)
		return FALSE;
	QuestRecordSetBit(pRecord, 26, 13);
	QuestRecordSetBit(pRecord, 26, 0);
	QuestRecordClearMidBits(pRecord, 26);
	if (!ptGame->fExpansion)
	{
		QuestRecordSetBit(pRecord, 26, 6);
		QuestRecordSetBit(pRecord, 26, 7);
#line 592
		ClientSetStep(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 4, ptGame->bDifficultyLevel);
	}
	pQuest = QuestsFind(ptGame, 23);
	if (pQuest)
		((A4Q2RECORD *)pQuest->pQuestRecord)->nPlayersCredited++;
	return FALSE;
}

void __fastcall A4Q2UnitKilled(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A4Q2RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	BYTE fDrop;
	int i;

	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	if (UnitGetClass(pqParam->hEventUnit) != A4Q2_MONSTER)
	{
		pQuestRecord->nOtherKills++;
		if (pQuestRecord->nOtherKills != 3)
			return;
		for (i = 0; i < 5; i++)
			if (!pQuestRecord->abSealsOperated[i])
				return;
		A4Q3ReleaseMonsters(pQuest->ptGame, pQuestRecord);
		if (pQuestRecord->bTimerPending)
			return;
		pQuestRecord->dwSpawnTicks = 0;
		pQuestRecord->bSpawnPhase = 1;
		pQuestRecord->bEndPhase = 0;
		pQuestRecord->bTimerPending = 1;
		QuestsAddTimer(pQuest, A4Q2Timer, 1);
		return;
	}
	if (!pQuest->ptGame->fExpansion)
		QuestsSetAll(pQuest->ptGame, 13);
	pQuestRecord->bDiabloKilled = 1;
	fDrop = FALSE;
	hRoom = UnitGetPathRoom(pqParam->hEventUnit);
	if (hRoom == NULL)
		return;
	pQuestRecord->hDiabloDeathRoom = hRoom;
	if (pqParam->hPlayer)
	{
		if (!((A4Q2RECORD *)pQuest->pQuestRecord)->bTimerPending)
		{
			((A4Q2RECORD *)pQuest->pQuestRecord)->bSpawnPhase = 0;
			((A4Q2RECORD *)pQuest->pQuestRecord)->bEndPhase = 1;
			((A4Q2RECORD *)pQuest->pQuestRecord)->bDropHostPending = 1;
			((A4Q2RECORD *)pQuest->pQuestRecord)->bWarpPending = 1;
			((A4Q2RECORD *)pQuest->pQuestRecord)->bClientsFlushed = 0;
			((A4Q2RECORD *)pQuest->pQuestRecord)->bTimerPending = 1;
			((A4Q2RECORD *)pQuest->pQuestRecord)->dwEndTick = GetTickCount();
			QuestsAddTimer(pQuest, A4Q2Timer, 1);
		}
		if (!pQuest->bActive)
			return;
		if (!StepTestGridBit(PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer), 26, 0))
			fDrop = TRUE;
	}
	if (!pQuest->bActive)
		return;
	pQuestRecord->nPlayersCredited = 0;
	QuestsSetStatus(pQuest, 13, NULL, A4Q2SendStatus, TRUE);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A4Q2CreditNear);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A4Q2CreditParty);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A4Q2FlagInAct);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A4Q2SendFinished);
	if (!fDrop)
		return;
	for (i = 0; i < pQuestRecord->nPlayersCredited; i++)
		QuestsDropItem(pQuest, pqParam, 64);
}

#include "../GAME/Event.h"
#include "../MONSTER/MonsterMode.h"
#include "../PLAYER/PlrMsg.h"
#include "../MONSTER/MonsterSpawn.h"
#define A4Q3_LEVEL			108
#define A4Q3_LEVEL_ENTERED	103
#define A4Q3_NPC			246
#define A4Q3_OBJECT			131
#define A4Q3_CODE_HFH		543712872
#define A4Q3_CODE_MSS		544437101
int __fastcall A4Q3OperateObject(OBJOPERATE *pObjectParam);
void __fastcall A4Q3ReleaseMonsters(GAME *ptGame  , A4Q2RECORD *pQuestRecord)
{
	MONMODECHANGE tReq;
	GAMEROOM *hRoom;
	UNIT *hUnit;
	UNIT *hNext;

	if (pQuestRecord->bMonstersReleased)
		return;
	pQuestRecord->bMonstersReleased = 1;
	QuestsSetAll(ptGame, 12);
	for (hRoom = DungeonActGetFirstRoom(ptGame->ptAct[3]); hRoom; hRoom = hRoom->ptActNext)
	{
		if (DungeonRoomGetLevelId(hRoom) != A4Q3_LEVEL)
			continue;
		for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hNext)
		{
			hNext = hUnit->ptRoomNext;
			if (UnitGetType(hUnit) != UNIT_MONSTER)
				continue;
			if (UnitGetClass(hUnit) == 243)
				continue;
			if (SUnitIsDead(hUnit))
				continue;
			if (StatsUnitGetAlignment(hUnit) != 0)
				continue;
			MonsterModeInit(hUnit, MONMODE_DEATH, &tReq);
			MonsterModeSet(ptGame, &tReq, TRUE);
		}
	}
}

void __fastcall A4Q3InitObject(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	int i;

	pQuest = QuestsFind(ptInit->ptGame, 23);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bDiabloSpawned)
		return;
	pQuestRecord->bSpawnObjectKnown = 1;
	pQuestRecord->dwSpawnObjectId = UnitGetId(ptInit->hObject);
	for (i = 0; i < 5; i++)
		if (!pQuestRecord->abSealsOperated[i])
			return;
	if (pQuestRecord->nOtherKills != 3)
		return;
	A4Q3ReleaseMonsters(ptInit->ptGame, pQuestRecord);
	if (pQuestRecord->bTimerPending)
		return;
	pQuestRecord->dwSpawnTicks = 0;
	pQuestRecord->bSpawnPhase = 1;
	pQuestRecord->bEndPhase = 0;
	pQuestRecord->bTimerPending = 1;
	QuestsAddTimer(pQuest, A4Q2Timer, 1);
}

void __fastcall A4Q3InitSeal(OBJINIT *ptInit)
{
}

int __fastcall A4Q3OperateSealFirst(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMECOORD *ptSpot;

	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	pQuest = QuestsFind(pObjectParam->ptGame, 23);
	if (pQuest == NULL)
		return 0;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	ptSpot = &pQuestRecord->tFirstSpawnSpot;
	UnitGetPosition(pObjectParam->hObject, ptSpot);
	pQuestRecord->tFirstSpawnSpot.dwX -= 12;
	pQuestRecord->tFirstSpawnSpot.dwY -= 52;
	hRoom = RoomFindAt(UnitGetPathRoom(pObjectParam->hObject), ptSpot->dwX, ptSpot->dwY);
	if (hRoom == NULL)
		return 0;
	{
		GAMEROOM *hSpotRoom = NULL;

		QuestsFindSpot(hRoom, ptSpot, 3, 16145, &hSpotRoom, 13);
		if (hSpotRoom == NULL)
			return 0;
		if (SUnitCreate(UNIT_OBJECT, A4Q3_OBJECT, ptSpot->dwX, ptSpot->dwY, pObjectParam->ptGame, hSpotRoom, 1, 0, 0))
		{
			DungeonRoomSetHold(hSpotRoom, 0);
			A4Q3OperateObject(pObjectParam);
		}
	}
	return 0;
}

int __fastcall A4Q3OperateSealSecond(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMECOORD *ptSpot;

	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	pQuest = QuestsFind(pObjectParam->ptGame, 23);
	if (pQuest == NULL)
		return 0;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	ptSpot = &pQuestRecord->tSecondSpawnSpot;
	UnitGetPosition(pObjectParam->hObject, ptSpot);
	pQuestRecord->tSecondSpawnSpot.dwX -= 39;
	pQuestRecord->tSecondSpawnSpot.dwY += 33;
	hRoom = RoomFindAt(UnitGetPathRoom(pObjectParam->hObject), ptSpot->dwX, ptSpot->dwY);
	if (hRoom == NULL)
		return 0;
	{
		GAMEROOM *hSpotRoom = NULL;

		QuestsFindSpot(hRoom, ptSpot, 3, 16145, &hSpotRoom, 14);
		if (hSpotRoom == NULL)
			return 0;
		if (SUnitCreate(UNIT_OBJECT, A4Q3_OBJECT, ptSpot->dwX, ptSpot->dwY, pObjectParam->ptGame, hSpotRoom, 1, 0, 0))
		{
			DungeonRoomSetHold(hSpotRoom, 0);
			A4Q3OperateObject(pObjectParam);
		}
	}
	return 0;
}

int __fastcall A4Q3OperateSealThird(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMECOORD *ptSpot;

	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	pQuest = QuestsFind(pObjectParam->ptGame, 23);
	if (pQuest == NULL)
		return 0;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	ptSpot = &pQuestRecord->tThirdSpawnSpot;
	UnitGetPosition(pObjectParam->hObject, ptSpot);
	pQuestRecord->tThirdSpawnSpot.dwX += 32;
	pQuestRecord->tThirdSpawnSpot.dwY += 16;
	hRoom = RoomFindAt(UnitGetPathRoom(pObjectParam->hObject), ptSpot->dwX, ptSpot->dwY);
	if (hRoom == NULL)
		return 0;
	{
		GAMEROOM *hSpotRoom = NULL;

		QuestsFindSpot(hRoom, ptSpot, 3, 16145, &hSpotRoom, 15);
		if (hSpotRoom == NULL)
			return 0;
		if (SUnitCreate(UNIT_OBJECT, A4Q3_OBJECT, ptSpot->dwX, ptSpot->dwY, pObjectParam->ptGame, hSpotRoom, 1, 0, 0))
		{
			DungeonRoomSetHold(hSpotRoom, 0);
			A4Q3OperateObject(pObjectParam);
		}
	}
	return 0;
}

int __fastcall A4Q3OperateObject(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	OBJECTSTXT *ptObjectTxt;
	int i;

	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	UnitSetMode(pObjectParam->hObject, 1);
	ptObjectTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjectTxt->FrameCnt[1] >> 7), 0, 0);
	pQuest = QuestsFind(pObjectParam->ptGame, 23);
	if (pQuest == NULL)
		return 0;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	switch (UnitGetClass(pObjectParam->hObject))
	{
	case OBJECT_SEAL:
		pQuestRecord->abSealsOperated[0] = 1;
		break;
	case OBJECT_DIABLO_SEAL:
		pQuestRecord->abSealsOperated[1] = 1;
		break;
	case OBJECT_SEAL_394:
		pQuestRecord->abSealsOperated[2] = 1;
		break;
	case OBJECT_SEAL_395:
		pQuestRecord->abSealsOperated[3] = 1;
		break;
	case OBJECT_SEAL_396:
		pQuestRecord->abSealsOperated[4] = 1;
		break;
	}
	for (i = 0; i < 5; i++)
		if (!pQuestRecord->abSealsOperated[i])
			return 0;
	if (pQuestRecord->nOtherKills != 3)
		return 0;
	A4Q3ReleaseMonsters(pObjectParam->ptGame, pQuestRecord);
	if (pQuestRecord->bTimerPending)
		return 0;
	pQuestRecord->dwSpawnTicks = 0;
	pQuestRecord->bSpawnPhase = 1;
	pQuestRecord->bEndPhase = 0;
	pQuestRecord->bTimerPending = 1;
	QuestsAddTimer(pQuest, A4Q2Timer, 1);
	return 0;
}

BYTE __fastcall A4Q2IsDiabloKilled(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 23);
	if (pQuest)
		return ((A4Q2RECORD *)pQuest->pQuestRecord)->bDiabloKilled;
	return FALSE;
}

void __fastcall A4Q3ObjectEvent(GAME *ptGame  , UNIT *hObject )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	GAMECOORD tCoord;

	UnitGetPosition(hObject, &tCoord);
	pQuest = QuestsFind(ptGame, 23);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	if (tCoord.dwX == pQuestRecord->tFirstSpawnSpot.dwX && tCoord.dwY == pQuestRecord->tFirstSpawnSpot.dwY)
	{
		int nIndex = sgptDataTables->pwSuperUniqueLookup[36];

		if (!QuestsSpawnPreset(ptGame, hObject, &pQuestRecord->tFirstSpawnSpot, 2, nIndex))
			EventAdd(ptGame, hObject, 7, ptGame->nFrame + 10, 0, 0);
	}
	else if (tCoord.dwX == pQuestRecord->tSecondSpawnSpot.dwX && tCoord.dwY == pQuestRecord->tSecondSpawnSpot.dwY)
	{
		int nIndex = sgptDataTables->pwSuperUniqueLookup[37];

		if (!QuestsSpawnPreset(ptGame, hObject, &pQuestRecord->tSecondSpawnSpot, 2, nIndex))
			EventAdd(ptGame, hObject, 7, ptGame->nFrame + 10, 0, 0);
	}
	else if (tCoord.dwX == pQuestRecord->tThirdSpawnSpot.dwX && tCoord.dwY == pQuestRecord->tThirdSpawnSpot.dwY)
	{
		int nIndex = sgptDataTables->pwSuperUniqueLookup[38];

		if (!QuestsSpawnPreset(ptGame, hObject, &pQuestRecord->tThirdSpawnSpot, 2, nIndex))
			EventAdd(ptGame, hObject, 7, ptGame->nFrame + 10, 0, 0);
	}
}
BOOL __fastcall A4Q3MonsterKilled(GAME *ptGame  )
{
	QUEST *pQuest;

	if (ptGame->fExpansion)
		return FALSE;
	pQuest = QuestsFind(ptGame, 23);
	if (pQuest)
	{
		if (!((A4Q2RECORD *)pQuest->pQuestRecord)->bDiabloKilled)
			return FALSE;
	}
	return TRUE;
}

void __fastcall A4Q3ObjInitAct5Portal(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 23);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->nPortalMode != 2)
	{
		pQuestRecord->nPortalMode = 2;
		UnitSetMode(ptInit->hObject, 1);
		return;
	}
	UnitSetMode(ptInit->hObject, 2);
}

int __fastcall A4Q3OperateAct5Portal(OBJOPERATE *pObjectParam)
{
	void *pRecord;
	void *hRoom;
	CLIENT *ptClient;
	PLRINFO *ptInfo;
	GAME *ptGame;

	ptGame = pObjectParam->ptGame;
	if (!ptGame->fExpansion)
		return 0;
	pRecord = PlayerReadQuestRecord(ptGame, pObjectParam->hPlayer);
	if (!StepTestGridBit(pRecord, 26, 0) && !StepTestGridBit(pRecord, 26, 13))
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return 0;
	}
	hRoom = UnitGetPathRoom(pObjectParam->hPlayer);
	if (hRoom == NULL)
		return 0;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) != 3)
		return 0;
	if (!StepTestGridBit(pRecord, 28, 0))
	{
		QuestRecordSetBit(pRecord, 28, 0);
		QuestRecordSetBit(pRecord, 28, 13);
#line 1370
		ptClient = SUnitGetClient(pObjectParam->hPlayer, D2_THIS_FILE, __LINE__);
		ptInfo = UnitGetPlrInfo(pObjectParam->hPlayer);
		if (ptClient && !PlayerIsBusy(pObjectParam->hPlayer))
		{
			SCMDQUESTSTATUS tCmd;

			SUnitResetInteract(pObjectParam->hPlayer);
			ptInfo->bBusy = TRUE;
			memset(&tCmd, 0, sizeof(tCmd));
			tCmd.bCmd = 93;
			tCmd.bQuest = 23;
			tCmd.bStatusFlags = 2;
			SCmdSendQuestStatus(ptClient, &tCmd);
			SCmdSendVideo(ptClient, 5);
		}
	}
	PlrMsgWarpToLevel(pObjectParam->ptGame, pObjectParam->hPlayer, 109, 5);
	QuestsSendPlayerRecord(pObjectParam->ptGame, pObjectParam->hPlayer);
	A4Q2SetTownWaypointI(pObjectParam->ptGame, pObjectParam->hPlayer);
	return 0;
}
