/* The statement logic of A5Q2Active, A5Q2PortalStep and A5Q2FindPrison follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "..\\D2Game/Quests/a5q2.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "QUESTS.h"
#include "a5q2.h"

#define A5Q2_NPC		515
#define A5Q2_PRISONER	534
#define A5Q2_DOOR		434
#define A5Q2_PRISONS	3
#define A5Q2_ROWSIZE	5

struct A5Q2RECORD
{
 	QUESTPLAYERS	tPlayers;
 	BYTE		bNpcMessageDone;
 	BYTE		unobserved_85;
 	BYTE		abSpawned[A5Q2_PRISONS];
 	BYTE		unobserved_89[140 - 137];
 	GAMECOORD	atPrisonSpot[A5Q2_PRISONS];
 	int			nSpawned;
 	int			nKilled;
 	int			nRescued;
 	DWORD		adwPrisonerIds[A5Q2_PRISONS][A5Q2_ROWSIZE];
 	DWORD		adwPortalIds[A5Q2_PRISONS];
 	BYTE		abPortalMade[A5Q2_PRISONS];
 	BYTE		unobserved_fb;
 	int			anPortalSteps[A5Q2_PRISONS];
 	BYTE		abRowDone[A5Q2_PRISONS];
 	BYTE		abPortalClosing[A5Q2_PRISONS];
 	BYTE		abOpened[A5Q2_PRISONS];
 	BYTE		unobserved_111[276 - 273];
 	int			anRowCount[A5Q2_PRISONS];
 	DWORD		adwFreedIds[A5Q2_PRISONS * A5Q2_ROWSIZE];
 	int			nFreed;
};
typedef struct A5Q2RECORD A5Q2RECORD;

static QUESTNPCTABLE sgtA5Q2Npcs[12] =
{
	{ { { 515, 20096, { 0, 0 }, 0 } }, 1 },
	{ { { 511, 20100, { 0, 0 }, 2 }, { 520, 20098, { 0, 0 }, 2 }, { 512, 20099, { 0, 0 }, 2 }, { 513, 20101, { 0, 0 }, 2 }, { 514, 20102, { 0, 0 }, 2 }, { 515, 20097, { 0, 0 }, 2 } }, 6 },
	{ { { 511, 20107, { 0, 0 }, 2 }, { 520, 20105, { 0, 0 }, 2 }, { 512, 20106, { 0, 0 }, 2 }, { 513, 20108, { 0, 0 }, 2 }, { 514, 20109, { 0, 0 }, 2 }, { 515, 20103, { 0, 0 }, 2 } }, 6 },
	{ { { 511, 20113, { 0, 0 }, 2 }, { 520, 20111, { 0, 0 }, 2 }, { 512, 20112, { 0, 0 }, 2 }, { 513, 20114, { 0, 0 }, 2 }, { 514, 20115, { 0, 0 }, 2 }, { 515, 20110, { 0, 0 }, 0 } }, 6 },
	{ { { 511, 20113, { 0, 0 }, 2 }, { 520, 20111, { 0, 0 }, 2 }, { 512, 20112, { 0, 0 }, 2 }, { 513, 20114, { 0, 0 }, 2 }, { 514, 20115, { 0, 0 }, 2 }, { 515, 20110, { 0, 0 }, 2 } }, 6 },
	{ { { 515, 20104, { 0, 0 }, 2 } }, 1 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA5Q2NpcTable[6] = { -1, 0, 1, 2, 3, 4 };

static DWORD sgdwA5Q2RewardRunes[3 + 31] =
{
	540487794, 540553330, 540618866,
	540094578, 540160114, 540225650, 540291186, 540356722, 540422258, 540487794, 540553330, 540618866, 540029298, 540094834, 540160370, 540225906, 540291442, 540356978, 540422514, 540488050, 540553586, 540619122, 540029554, 540095090, 540160626, 540226162, 540291698, 540357234, 540422770, 540488306, 540553842, 540619378, 540029810, 540095346,
};

static void __fastcall A5Q2Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q2SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q2NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q2FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q2Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q2PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q2UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q2FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q2ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A5Q2Sequence(QUEST *pQuestInfo);
static void __fastcall A5Q2PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q2PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
int __fastcall A5Q2SpawnPrisoners(QUEST *pQuest, OBJINIT *ptInit, int nPrison);
BOOL __fastcall A5Q2FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A5Q2UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg);

extern int A5Q2FindPrison(QUEST *pQuest, UNIT *hUnit);

static void A5Q2CountKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q2RECORD *pQuestRecord;
	int nPrison;

	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	nPrison = A5Q2FindPrison(pQuest, pqParam->hEventUnit);
	if (nPrison >= 0)
	{
		pQuestRecord->anRowCount[nPrison]++;
		if (pQuestRecord->anRowCount[nPrison] >= A5Q2_ROWSIZE)
			pQuestRecord->abRowDone[nPrison] = 1;
	}
}

void __fastcall A5Q2CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 36, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 36, 1) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 4)
		return;
	QuestRecordSetBit(pRecord, 36, 13);
	QuestRecordSetBit(pRecord, 36, 1);
	pQuest = QuestsFind(ptGame, 32);
	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->nRescued == 15)
	{
		QuestRecordSetBit(pRecord, 36, 5);
		return;
	}
	if (pQuestRecord->nRescued == 14)
	{
		QuestRecordSetBit(pRecord, 36, 6);
		return;
	}
	QuestRecordSetBit(pRecord, 36, 7);
}

int A5Q2FindPrison(QUEST *pQuest, UNIT *hUnit)
{
	A5Q2RECORD *pQuestRecord;
	DWORD dwUnitId;
	int i;
	int j;

	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	dwUnitId = UnitGetId(hUnit);
	for (i = 0; i < A5Q2_PRISONS; i++)
	{
		for (j = 0; j < A5Q2_ROWSIZE; j++)
		{
			if (dwUnitId == pQuestRecord->adwPrisonerIds[i][j])
				return i;
		}
	}
	return -1;
}

BYTE __fastcall A5Q2Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A5Q2_NPC)
	{
		if (pQuest->bState == 1)
		{
			if (!StepTestGridBit(pPlayerRecord, pQuest->eFilter, 0) && !StepTestGridBit(pPlayerRecord, pQuest->eFilter, 1))
				return TRUE;
			return FALSE;
		}
		if (StepTestGridBit(pPlayerRecord, pQuest->eFilter, 1))
			return TRUE;
	}
	else if (nNpcClass == A5Q2_PRISONER)
	{
		if (!StepTestGridBit(pPlayerRecord, 36, 0) && !StepTestGridBit(pPlayerRecord, 36, 1))
			return TRUE;
	}
	return FALSE;
}

static void __fastcall A5Q2Activate(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q2RECORD *pQuestRecord;

	if ((WORD)UnitGetClass(pqParam->hEventUnit) != A5Q2_NPC)
		return;
	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bNpcMessageDone != 1)
		return;
	if (pQuestRecord->nKilled >= 5)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 1, NULL, A5Q2SendStatus, TRUE);
	pQuestRecord->bNpcMessageDone = 0;
	pQuest->pCallback[2] = NULL;
}

static BOOL __fastcall A5Q2SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 36, 0) || StepTestGridBit(pRecord, 36, 15)) && !StepTestGridBit(pRecord, 36, 13) && !StepTestGridBit(pRecord, 36, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 32);
	return FALSE;
}

static void __fastcall A5Q2NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam)
{
	A5Q2RECORD *pQuestRecord;
	void *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	UNIT *hPlayer;
	BYTE fCreated;
	int nItems;
	int i;

	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	pQuestRecord = (A5Q2RECORD *)pQuestInfo->pQuestRecord;
	if (wNpcClass != A5Q2_NPC)
		return;
	hPlayer = pqParam->hPlayer;
	ptGame = pQuestInfo->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (wMessage == 20096)
	{
		pQuestRecord->bNpcMessageDone = 1;
#line 256
		QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
		SUnitIterate(pQuestInfo->ptGame, UNIT_PLAYER, NULL, A5Q2FlagPlayer);
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	if (wMessage == 20110 && StepTestGridBit(pRecord, pQuestInfo->eFilter, 1) == 1)
	{
		fCreated = FALSE;
		if (StepTestGridBit(pRecord, pQuestInfo->eFilter, 13))
		{
			if (pQuestInfo->bState != 5)
			{
#line 296
				QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
#line 297
				D2ASSERTCODE(pQuestInfo->pSequence);
				pQuestInfo->pSequence(pQuestInfo);
				pQuestInfo->bStatusFlags = 0;
				QuestsSetStatus(pQuestInfo, 13, NULL, A5Q2SendStatus, FALSE);
			}
			pQuestInfo->pCallback[2] = NULL;
		}
		nItems = 3;
		if (StepTestGridBit(pRecord, 36, 6))
			nItems = 2;
		else if (StepTestGridBit(pRecord, 36, 7))
			nItems = 1;
		for (i = 0; i < nItems; i++)
		{
			if (QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, sgdwA5Q2RewardRunes[i], 0, 2, TRUE))
				fCreated = TRUE;
		}
		if (fCreated)
		{
			SCMDQUESTSTATUS tCmd;

			QuestRecordSetBit(pRecord, pQuestInfo->eFilter, 0);
			QuestRecordClearBit(pRecord, pQuestInfo->eFilter, 1);
			QuestRecordClearMidBits(pRecord, pQuestInfo->eFilter);
			QuestsPlayersAdd(&pQuestInfo->tPlayers, UnitGetId(pqParam->hPlayer));
			memset(&tCmd, 0, sizeof(tCmd));
			tCmd.bCmd = 93;
			tCmd.bQuest = 32;
			tCmd.bStatusFlags = 2;
#line 334
			SCmdSendQuestStatus(SUnitGetClient(pqParam->hPlayer, D2_THIS_FILE, __LINE__), &tCmd);
		}
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
	}
}

static BOOL __fastcall A5Q2FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 36, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 36, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 32);
	if (pQuest == NULL)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 36, 2);
		return FALSE;
	}
	if (pQuest->bState == 3)
		QuestRecordSetBit(pRecord, 36, 3);
	return FALSE;
}

static void __fastcall A5Q2Talk(QUEST *pQuest, QUESTPARAM *pqParam)
{
	void *pRecord;
	DWORD dwBit0;
	DWORD dwBit13;
	int nNpcClass;
	int nTable;

	pRecord = PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer);
	dwBit0 = StepTestGridBit(pRecord, pQuest->eFilter, 0);
	dwBit13 = StepTestGridBit(pRecord, pQuest->eFilter, 13);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
		return;
	}
	if (QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)) == 1)
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
		return;
	}
	if (dwBit0 == 1)
		return;
	if (pQuest->bState >= 4 && !dwBit13)
		return;
	if (!pQuest->bActive)
		return;
	nTable = sgnA5Q2NpcTable[pQuest->bState];
	if (sgnA5Q2NpcTable[pQuest->bState] == 2 && nNpcClass == A5Q2_NPC)
	{
		if (StepTestGridBit(pRecord, 36, 4))
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
			return;
		}
	}
	else if (nTable == -1 || (DWORD)nTable >= 12)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static void __fastcall A5Q2PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q2RECORD *pQuestRecord;

	QuestsPlayersRemove(&pQuest->tPlayers, UnitGetId(pqParam->hPlayer));
	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	QuestsPlayersRemove(&pQuestRecord->tPlayers, UnitGetId(pqParam->hPlayer));
}

static void __fastcall A5Q2UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q2RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMEROOM **phNear;
	int dwNear;
	DWORD i;
	int j;
	UNIT *hUnit;

	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	if (!pQuest->bActive)
		return;
	if (UnitGetClass(pqParam->hEventUnit) == A5Q2_DOOR)
	{
		DungeonRoomSetHold(UnitGetPathRoom(pqParam->hEventUnit), FALSE);
		hRoom = UnitGetPathRoom(pqParam->hEventUnit);
		if (hRoom)
		{
			DungeonRoomGetNear(hRoom, &phNear, &dwNear);
			for (i = 0; i < dwNear; i++)
			{
				for (hUnit = phNear[i]->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
				{
					if (UnitGetType(hUnit) == UNIT_MONSTER && UnitGetClass(hUnit) == A5Q2_PRISONER && UnitGetMode(hUnit) != 12 && UnitGetMode(hUnit) != 0 && UnitGetProximityMetric(hUnit, pqParam->hEventUnit) < 15)
					{
						pQuestRecord->adwFreedIds[pQuestRecord->nFreed] = UnitGetId(hUnit);
						pQuestRecord->nFreed++;
						pQuestRecord->nRescued++;
					}
				}
			}
		}
	}
	else
	{
		for (j = 0; j < pQuestRecord->nFreed; j++)
		{
			if (UnitGetId(pqParam->hEventUnit) == pQuestRecord->adwFreedIds[j])
			{
				A5Q2CountKilled(pQuest, pqParam);
				return;
			}
		}
		pQuestRecord->nKilled++;
	}
	if (pQuestRecord->nKilled >= 5 && pQuest->bStatus != 12)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 12, NULL, A5Q2SendStatus, TRUE);
		pQuestRecord->bNpcMessageDone = 0;
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, pqParam->hPlayer, A5Q2FlagSeen);
	}
	A5Q2CountKilled(pQuest, pqParam);
}

static BOOL __fastcall A5Q2FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 36, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 36, 1) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 36, 13) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 36, 14);
	QuestsSendFlagInAct(hUnit, 32, 0);
	return FALSE;
}

static void __fastcall A5Q2ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam)
{
	void *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;
	int nLevelOld;
	int nLevelNew;
	BYTE fChanged;

	nLevelOld = pqParam->dwLevelOld;
	nLevelNew = pqParam->dwLevelNew;
	if (nLevelNew >= 111 && nLevelNew <= 112 && pQuest->bActive && ((A5Q2RECORD *)pQuest->pQuestRecord)->nKilled < 5)
	{
		fChanged = FALSE;
		if (pQuest->bState == 1 || pQuest->bState == 2)
		{
#line 632
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
			fChanged = TRUE;
		}
		if (!pQuest->bStatus)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 1, NULL, A5Q2SendStatus, TRUE);
			pQuest->pCallback[2] = NULL;
			fChanged = TRUE;
		}
		if (fChanged)
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q2FlagPlayer);
		return;
	}
	if (nLevelOld != 109)
		return;
	QuestsPlayerLeft(pQuest, pqParam);
	if (pQuest->bState != 2)
		return;
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
		return;
#line 660
	QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q2FlagPlayer);
	if (!pQuest->bStatus && pQuest->bActive && ((A5Q2RECORD *)pQuest->pQuestRecord)->nKilled < 5)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q2SendStatus, TRUE);
		pQuest->pCallback[2] = NULL;
	}
}

static BYTE __fastcall A5Q2Sequence(QUEST *pQuestInfo)
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState != 5 && pQuestInfo->bActive)
	{
		if (!pQuestInfo->bState)
			pQuestInfo->bState = 1;
		return TRUE;
	}
	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 717
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static void __fastcall A5Q2PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam)
{
	void *pRecord;
	GAME *ptGame;
	UNIT *hPlayer;

	ptGame = pqParam->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	QuestRecordClearBit(pRecord, 36, 4);
}

static void __fastcall A5Q2PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	UNIT *hPlayer;
	void *pRecord;

	hPlayer = pqParam->hPlayer;
	pRecord = PlayerReadQuestRecord(pqParam->ptGame, hPlayer);
	QuestRecordClearBit(pRecord, pQuest->eFilter, 4);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0))
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 15))
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 3) == 1)
	{
		pQuest->bStatus = 1;
		pQuest->bState = 3;
		return;
	}
	if (StepTestGridBit(pRecord, pQuest->eFilter, 2) == 1)
	{
		pQuest->bStatus = 1;
		pQuest->bState = 2;
	}
}

void __fastcall A5Q2Init(QUEST *pQuest)
{
	A5Q2RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[10] = A5Q2PlayerLeft;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A5Q2ChangedLevel;
	pQuest->pCallback[8] = A5Q2UnitKilled;
	pQuest->pCallback[0] = A5Q2Talk;
	pQuest->pCallback[2] = A5Q2Activate;
	pQuest->pCallback[11] = A5Q2NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A5Q2PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A5Q2PlayerJoined;
	pQuest->ptNpcTables = sgtA5Q2Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 803
	pQuestRecord = (A5Q2RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A5Q2RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	pQuest->eFilter = 36;
	pQuest->pStatusFilter = NULL;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A5Q2Active;
	pQuest->pSequence = A5Q2Sequence;
	pQuest->dwNextQuestId = 33;
	memset(pQuestRecord, 0, sizeof(A5Q2RECORD));
	QuestsPlayersClear(&pQuestRecord->tPlayers);
}

int __fastcall A5Q2SpawnPrisoners(QUEST *pQuest, OBJINIT *ptInit, int nPrison)
{
	A5Q2RECORD *pQuestRecord;
	UNIT *hMonster;
	int nSpawned;
	int i;

	nSpawned = 0;
	if (pQuest && pQuest->bActive)
	{
		for (i = 0; i < 25; i++)
		{
			hMonster = MonsterSpawn(pQuest->ptGame, ptInit->hRoom, ptInit->nX, ptInit->nY, A5Q2_PRISONER, 1, 5, 0);
			if (hMonster)
			{
				hMonster->dwFlags0 |= 50331648;
				pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
				pQuestRecord->adwPrisonerIds[nPrison][nSpawned] = UnitGetId(hMonster);
				nSpawned++;
				QuestsAttachUnit(pQuest->ptGame, hMonster, 32);
				if (nSpawned >= A5Q2_ROWSIZE)
					break;
			}
		}
	}
	return nSpawned;
}

void __fastcall A5Q2ObjInitPrison(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;
	int i;
	int j;

	pQuest = QuestsFind(ptInit->ptGame, 32);
	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	if (!pQuest->bActive)
		return;
	if (pQuest->bState < 2)
	{
#line 860
		QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
	}
	if (!pQuest->bStatus && pQuestRecord->nKilled < 5)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q2SendStatus, TRUE);
	}
	for (i = 0; i < A5Q2_PRISONS; i++)
	{
		if (!pQuestRecord->abSpawned[i])
		{
			for (j = 0; j < i; j++)
			{
				if (pQuestRecord->atPrisonSpot[j].dwX == (DWORD)ptInit->nX && pQuestRecord->atPrisonSpot[j].dwY == (DWORD)ptInit->nY)
					return;
			}
			pQuestRecord->atPrisonSpot[i].dwX = ptInit->nX;
			pQuestRecord->atPrisonSpot[i].dwY = ptInit->nY;
			pQuestRecord->nSpawned += A5Q2SpawnPrisoners(pQuest, ptInit, i);
			pQuestRecord->abSpawned[i] = 1;
			pQuestRecord->abOpened[i] = 0;
			return;
		}
	}
}

BOOL __fastcall A5Q2RowStarted(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;
	int nPrison;

	pQuest = QuestsFind(ptGame, 32);
	if (pQuest && pQuest->bActive)
	{
		pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
		nPrison = A5Q2FindPrison(pQuest, hUnit);
		if (nPrison >= 0 && pQuestRecord->anRowCount[nPrison])
			return TRUE;
	}
	return FALSE;
}

void __fastcall A5Q2PrisonerSaved(GAME *ptGame, UNIT *hUnused, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;
	int nPrison;

	pQuest = QuestsFind(ptGame, 32);
	if (pQuest && pQuest->bActive)
	{
		pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
		nPrison = A5Q2FindPrison(pQuest, hUnit);
		if (nPrison >= 0)
		{
			pQuestRecord->anRowCount[nPrison]++;
			if (pQuestRecord->anRowCount[nPrison] >= A5Q2_ROWSIZE)
				pQuestRecord->abRowDone[nPrison] = 1;
		}
	}
}

void __fastcall A5Q2OpenPortal(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;
	void *pRecord;
	UNIT *hPortal;
	int nPrison;

	pQuest = QuestsFind(ptGame, 32);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	nPrison = A5Q2FindPrison(pQuest, hUnit);
	if (nPrison < 0)
		return;
	if (pQuestRecord->abOpened[nPrison] != 1)
	{
		GAMECOORD tCoord;
		GAMEROOM *hRoom;
		GAMEROOM *hNearRoom;
		GAMEROOM **phNear;
		int dwNear;
		DWORD i;
		UNIT *hDoor;
		BYTE fDoor;

		tCoord.dwX = pQuestRecord->atPrisonSpot[nPrison].dwX + 12;
		tCoord.dwY = pQuestRecord->atPrisonSpot[nPrison].dwY;
		hRoom = UnitGetPathRoom(hUnit);
		hNearRoom = UnitGetPathRoom(hPlayer);
		fDoor = FALSE;
		if (hNearRoom == NULL)
			return;
		DungeonRoomGetNear(hNearRoom, &phNear, &dwNear);
		for (i = 0; i < dwNear; i++)
		{
			for (hDoor = phNear[i]->ptUnitFirst; hDoor; hDoor = hDoor->ptRoomNext)
			{
				if (UnitGetType(hDoor) == UNIT_MONSTER && UnitGetClass(hDoor) == A5Q2_DOOR && UnitGetMode(hDoor) == 12 && UnitGetProximityMetric(hDoor, hUnit) < 15)
				{
					hRoom = UnitGetPathRoom(hDoor);
					UnitGetPosition(hDoor, &tCoord);
					fDoor = TRUE;
					tCoord.dwX += 2;
					break;
				}
			}
		}
		if (!fDoor)
			return;
		pQuestRecord->abOpened[nPrison] = 1;
		hRoom = RoomFindAt(hRoom, tCoord.dwX, tCoord.dwY);
		hPortal = SUnitCreate(UNIT_OBJECT, 189, tCoord.dwX, tCoord.dwY, pQuest->ptGame, hRoom, 1, 1, 0);
		if (hPortal == NULL)
			hPortal = SUnitCreate(UNIT_OBJECT, 189, tCoord.dwX - 2, tCoord.dwY, pQuest->ptGame, hRoom, 1, 1, 0);
		if (hPortal == NULL && hRoom)
		{
			GAMEROOM *hSpotRoom;

			hSpotRoom = hRoom;
			QuestsFindSpot(hRoom, &tCoord, 2, 32768, &hSpotRoom, 17);
			if (hSpotRoom)
				hPortal = SUnitCreate(UNIT_OBJECT, 189, tCoord.dwX, tCoord.dwY, pQuest->ptGame, hSpotRoom, 1, 1, 0);
			else
				hPortal = SUnitCreate(UNIT_OBJECT, 189, tCoord.dwX, tCoord.dwY, pQuest->ptGame, hRoom, 1, 1, 0);
		}
		if (hPortal)
		{
			pQuestRecord->abPortalMade[nPrison] = 1;
			pQuestRecord->adwPortalIds[nPrison] = UnitGetId(hPortal);
			EventAdd(pQuest->ptGame, hPortal, 7, pQuest->ptGame->nFrame + 25, 0, 0);
			DungeonRoomSetHold(UnitGetPathRoom(hPortal), FALSE);
		}
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (pQuestRecord->nSpawned == pQuestRecord->nRescued + pQuestRecord->nKilled && pQuestRecord->abSpawned[0] && pQuestRecord->abSpawned[1] && pQuestRecord->abSpawned[2])
		{
			if (pQuestRecord->nRescued > 11)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 3, NULL, A5Q2SendStatus, TRUE);
				if (!StepTestGridBit(pRecord, 36, 0) && !StepTestGridBit(pRecord, 36, 1))
				{
					QuestRecordSetBit(pRecord, 36, 13);
					QuestRecordSetBit(pRecord, 36, 1);
					if (pQuestRecord->nRescued == 15)
						QuestRecordSetBit(pRecord, 36, 5);
					else if (pQuestRecord->nRescued == 14)
						QuestRecordSetBit(pRecord, 36, 6);
					else
						QuestRecordSetBit(pRecord, 36, 7);
				}
				SUnitIterate(ptGame, UNIT_PLAYER, hPlayer, A5Q2FlagParty);
				SUnitIterate(ptGame, UNIT_PLAYER, hPlayer, A5Q2FlagSeen);
				SUnitIterate(ptGame, UNIT_PLAYER, hPlayer, A5Q2UnitEvent);
			}
			else
				SUnitIterate(ptGame, UNIT_PLAYER, hPlayer, A5Q2FlagSeen);
			return;
		}
		QuestRecordSetBit(pRecord, 36, 4);
		if (pQuestRecord->nKilled < 5)
		{
			pQuest->bStatusFlags = 32;
			QuestsSetStatus(pQuest, 2, NULL, A5Q2SendStatus, TRUE);
		}
		pQuestRecord->bNpcMessageDone = 0;
	}
}

BOOL __fastcall A5Q2FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	WORD wParty;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecord, 36, 13))
		return FALSE;
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A5Q2CreditPartyMember, NULL);
	return FALSE;
}

BOOL __fastcall A5Q2UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 36, 13))
		SUnitSetEvent(hUnit, 81, hUnit);
	return FALSE;
}

int __fastcall A5Q2GetPrisonersLeft(QUEST *pQuest)
{
	A5Q2RECORD *pQuestRecord;
	int nLeft;
	int i;

	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	nLeft = 0;
	for (i = 0; i < A5Q2_PRISONS; i++)
	{
		if (!pQuestRecord->abSpawned[i])
			nLeft += A5Q2_ROWSIZE;
	}
	nLeft += pQuestRecord->nSpawned - pQuestRecord->nRescued - pQuestRecord->nKilled;
	if (nLeft < 0)
		nLeft = 0;
	return nLeft;
}

void __fastcall A5Q2PortalStep(QUEST *pQuest, UNIT *hPortal)
{
	A5Q2RECORD *pQuestRecord;
	DWORD dwPortalId = UnitGetId(hPortal);
	int i = 0;

	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	for (; i < A5Q2_PRISONS; i++)
	{
		if (dwPortalId == pQuestRecord->adwPortalIds[i])
		{
			switch (UnitGetMode(hPortal))
			{
			case OBJMODE_OPERATING:
				UnitSetMode(hPortal, 2);
				break;
			case OBJMODE_OPENED:
				if (pQuestRecord->abRowDone[i] == 1)
					pQuestRecord->anPortalSteps[i]++;
				if (pQuestRecord->anPortalSteps[i] > 5)
					pQuestRecord->abPortalClosing[i] = 1;
				if (pQuestRecord->abPortalClosing[i])
					UnitSetMode(hPortal, 3);
				break;
			case OBJMODE_SPECIAL1:
				UnitSetMode(hPortal, 4);
				break;
			}
			EventAdd(pQuest->ptGame, hPortal, 7, pQuest->ptGame->nFrame + 25, 0, 0);
			return;
		}
	}
}

BOOL __fastcall A5Q2GetPortal(GAME *ptGame, UNIT *hUnit, UNIT **phPortal)
{
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;
	UNIT *hPortal;
	int nPrison;

	pQuest = QuestsFind(ptGame, 32);
	if (pQuest)
	{
		pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
		nPrison = A5Q2FindPrison(pQuest, hUnit);
		if (nPrison >= 0 && pQuestRecord->abPortalMade[nPrison])
		{
			hPortal = SUnitFind(ptGame, UNIT_OBJECT, pQuestRecord->adwPortalIds[nPrison]);
			if (hPortal)
			{
				*phPortal = hPortal;
				return TRUE;
			}
		}
	}
	return FALSE;
}

void __fastcall A5Q2PrisonersSeen(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 32);
	if (pQuest == NULL)
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bStatus == 5)
		return;
	if (((A5Q2RECORD *)pQuest->pQuestRecord)->nKilled >= 5)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 5, NULL, A5Q2SendStatus, TRUE);
}

BOOL __fastcall A5Q2PrisonDoorDead(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit)
{
	CLIENT *ptClient;
	GAMEROOM *hRoom;
	GAMEROOM **phNear;
	int dwNear;
	DWORD i;
	UNIT *hDoor;

	if (hPlayer == NULL)
	{
		if (ptGame->bGameType == 3)
		{
			ptClient = ClientsGetFirst(ptGame);
			if (ptClient)
				hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
		}
		if (hPlayer == NULL)
			hPlayer = hUnit;
	}
	hRoom = UnitGetPathRoom(hPlayer);
	if (hRoom)
	{
		DungeonRoomGetNear(hRoom, &phNear, &dwNear);
		for (i = 0; i < dwNear; i++)
		{
			for (hDoor = phNear[i]->ptUnitFirst; hDoor; hDoor = hDoor->ptRoomNext)
			{
				if (UnitGetType(hDoor) == UNIT_MONSTER && UnitGetClass(hDoor) == A5Q2_DOOR && UnitGetMode(hDoor) == 12)
					return TRUE;
			}
		}
	}
	return FALSE;
}
