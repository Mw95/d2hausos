/* The statement logic of the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "..\\D2Game/Quests/a5q1.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlrIntro.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "QUESTS.h"
#include "a5q1.h"

#define A5Q1_NPC	511

void __fastcall A5Q1Start(QUEST *pQuest);

struct A5Q1RECORD
{
 	PRESETFILELIST	*pPathInfo;
 	GAMEROOM	*hDeathRoom;
 	BYTE		bNpcMessageDone;
 	BYTE		unobserved_09[16 - 9];
 	DWORD		dwNpcId;
 	BYTE		unobserved_14;
 	BYTE		bNpcSpawned;
 	BYTE		bRewardMessageDone;
 	BYTE		bPathGiven;
};
typedef struct A5Q1RECORD A5Q1RECORD;

static QUESTNPCTABLE sgtA5Q0Npcs[4] =
{
	{ { { 512, 20014, { 0, 0 }, 0 }, { 513, 20037, { 0, 0 }, 0 }, { 514, 20053, { 0, 0 }, 0 }, { 515, 20065, { 0, 0 }, 0 }, { 520, 20003, { 0, 0 }, 0 } }, 5 },
	{ { { 512, 20014, { 0, 0 }, 0 }, { 513, 20039, { 0, 0 }, 0 }, { 514, 20054, { 0, 0 }, 0 }, { 515, 20067, { 0, 0 }, 0 }, { 520, 20003, { 0, 0 }, 0 } }, 5 },
	{ { { 512, 20014, { 0, 0 }, 0 }, { 513, 20038, { 0, 0 }, 0 }, { 514, 20055, { 0, 0 }, 0 }, { 515, 20066, { 0, 0 }, 0 }, { 520, 20003, { 0, 0 }, 0 } }, 5 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static QUESTNPCTABLE sgtA5Q1Npcs[8] =
{
	{ { { 511, 20077, { 0, 0 }, 0 } }, 1 },
	{ { { 511, 20078, { 0, 0 }, 2 }, { 520, 20079, { 0, 0 }, 2 }, { 512, 20080, { 0, 0 }, 2 }, { 513, 20081, { 0, 0 }, 2 }, { 514, 20082, { 0, 0 }, 2 }, { 515, 20083, { 0, 0 }, 2 } }, 6 },
	{ { { 511, 20084, { 0, 0 }, 2 }, { 520, 20085, { 0, 0 }, 2 }, { 512, 20086, { 0, 0 }, 2 }, { 513, 20087, { 0, 0 }, 2 }, { 514, 20088, { 0, 0 }, 2 }, { 515, 20089, { 0, 0 }, 2 } }, 6 },
	{ { { 511, 20090, { 0, 0 }, 0 }, { 520, 20091, { 0, 0 }, 2 }, { 512, 20092, { 0, 0 }, 2 }, { 513, 20093, { 0, 0 }, 2 }, { 514, 20094, { 0, 0 }, 2 }, { 515, 20095, { 0, 0 }, 2 } }, 6 },
	{ { { 511, 20090, { 0, 0 }, 2 }, { 520, 20091, { 0, 0 }, 2 }, { 512, 20092, { 0, 0 }, 2 }, { 513, 20093, { 0, 0 }, 2 }, { 514, 20094, { 0, 0 }, 2 }, { 515, 20095, { 0, 0 }, 2 } }, 6 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA5Q1NpcTable[6] = { -1, 0, 1, 2, 3, 4 };

void __fastcall A5Q0NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A5Q0Talk(QUEST *pQuest, QUESTPARAM *pqParam);
BYTE __fastcall A5Q0StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
BYTE __fastcall A5Q0Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
static BYTE __fastcall A5Q1StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
static void __fastcall A5Q1Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q1SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q1NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q1FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q1Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q1UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q1CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q1FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q1FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q1UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q1ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A5Q1Sequence(QUEST *pQuestInfo);
static void __fastcall A5Q1PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q1PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);

void __fastcall A5Q0Init(QUEST *pQuest)
{
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[0] = A5Q0Talk;
	pQuest->pCallback[11] = A5Q0NpcMessage;
	pQuest->ptNpcTables = sgtA5Q0Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
	pQuest->bStatus = 0;
	pQuest->pQuestRecord = NULL;
	pQuest->eFilter = 41;
	pQuest->pStatusFilter = A5Q0StatusFilter;
	pQuest->pActiveFilter = A5Q0Active;
}

void __fastcall A5Q0NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUEST *pFirst;
	int nNpcClass;
	WORD wMessage;

	nNpcClass = pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	switch (nNpcClass)
	{
	case 520:
		if (wMessage == 20003)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case 512:
		if (wMessage == 20014)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case 513:
		if (wMessage == 20039 || wMessage == 20038 || wMessage == 20037)
		{
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
			pFirst = QuestsFind(pqParam->ptGame, 31);
			if (pFirst)
				A5Q1Start(pFirst);
		}
		break;
	case 514:
		if (wMessage == 20054 || wMessage == 20053 || wMessage == 20055)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case 515:
		if (wMessage == 20067 || wMessage == 20066 || wMessage == 20065)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	}
}

void __fastcall A5Q0Talk(QUEST *pQuest, QUESTPARAM *pqParam)
{
	int nNpcClass;
	DWORD dwPlayerClass;
	DWORD dwClassA;
	DWORD dwClassB;

	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	dwPlayerClass = UnitGetClass(pqParam->hPlayer);
	dwClassA = 7;
	dwClassB = 7;
	switch (nNpcClass)
	{
	case 513:
		dwClassA = 4;
		dwClassB = 1;
		break;
	case 514:
		dwClassA = 6;
		dwClassB = 2;
		break;
	case 515:
		dwClassA = 5;
		dwClassB = 3;
		break;
	case 512:
	case 520:
		break;
	default:
		return;
	}
	if (PlrIntroTestMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass))
		return;
	if (dwPlayerClass == dwClassA)
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 1);
	else if (dwPlayerClass == dwClassB)
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 2);
	else
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 0);
}

BYTE __fastcall A5Q0StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	*pbStatus = 0;
	return FALSE;
}

BYTE __fastcall A5Q0Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == 513 && !PlrIntroTestMet(hPlayer, pQuest->ptGame, nNpcClass))
		return TRUE;
	return FALSE;
}

void __fastcall A5Q1CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 35, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 35, 1) == 1)
		return;
	if (StepTestGridBit(pRecord, 35, 13) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 4)
		return;
	QuestRecordSetBit(pRecord, 35, 1);
	QuestRecordSetBit(pRecord, 35, 13);
}

BYTE __fastcall A5Q1Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A5Q1_NPC)
	{
		if (StepTestGridBit(pPlayerRecord, pQuest->eFilter, 1) && !StepTestGridBit(pPlayerRecord, pQuest->eFilter, 5))
			return TRUE;
		if (pQuest->bActive && pQuest->bState == 1 && !StepTestGridBit(pPlayerRecord, pQuest->eFilter, 0) && !StepTestGridBit(pPlayerRecord, pQuest->eFilter, 1))
			return TRUE;
	}
	return FALSE;
}

static BYTE __fastcall A5Q1StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	*pbStatus = 0;
	if (!StepTestGridBit(pPlayerRecord, 35, 1) && !StepTestGridBit(pPlayerRecord, 35, 13))
	{
		if (!pQuest->bActive)
			return TRUE;
		if (StepTestGridBit(pPlayerRecord, 35, 0))
			return TRUE;
		if (StepTestGridBit(pPlayerRecord, 35, 14))
		{
			*pbStatus = 12;
			return TRUE;
		}
		if (pQuest->bState < 5)
			*pbStatus = pQuest->bStatus;
		return TRUE;
	}
	if (StepTestGridBit(pPlayerRecord, pQuest->eFilter, 5))
	{
		*pbStatus = 4;
		return TRUE;
	}
	*pbStatus = 3;
	return TRUE;
}

static void __fastcall A5Q1Activate(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q1RECORD *pQuestRecord;

	if ((WORD)UnitGetClass(pqParam->hEventUnit) != A5Q1_NPC)
		return;
	pQuestRecord = (A5Q1RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bNpcMessageDone == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q1SendStatus, TRUE);
		pQuestRecord->bNpcMessageDone = 0;
	}
	if (pQuestRecord->bRewardMessageDone == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 4, NULL, A5Q1SendStatus, TRUE);
		pQuestRecord->bRewardMessageDone = 0;
	}
}

static BOOL __fastcall A5Q1SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 35, 0) || StepTestGridBit(pRecord, 35, 15)) && !StepTestGridBit(pRecord, 35, 13) && !StepTestGridBit(pRecord, 35, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 31);
	return FALSE;
}

static void __fastcall A5Q1NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam)
{
	A5Q1RECORD *pQuestRecord;
	void *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	UNIT *hPlayer;

	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	pQuestRecord = (A5Q1RECORD *)pQuestInfo->pQuestRecord;
	if (wNpcClass != A5Q1_NPC)
		return;
	hPlayer = pqParam->hPlayer;
	ptGame = pQuestInfo->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (wMessage == 20077)
	{
		pQuestRecord->bNpcMessageDone = 1;
#line 248
		QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
		SUnitIterate(pQuestInfo->ptGame, UNIT_PLAYER, NULL, A5Q1FlagPlayer);
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	if (wMessage == 20090 && StepTestGridBit(pRecord, pQuestInfo->eFilter, 1) == 1)
	{
		pQuestRecord->bRewardMessageDone = 1;
		QuestRecordClearMidBits(pRecord, pQuestInfo->eFilter);
		QuestRecordSetBit(pRecord, pQuestInfo->eFilter, 5);
		if (StepTestGridBit(pRecord, pQuestInfo->eFilter, 13) && pQuestInfo->bState != 5)
		{
#line 264
			QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
#line 265
			D2ASSERTCODE(pQuestInfo->pSequence);
			pQuestInfo->pSequence(pQuestInfo);
			pQuestInfo->bStatusFlags = 0;
			QuestsSetStatus(pQuestInfo, 13, NULL, A5Q1SendStatus, TRUE);
		}
		QuestsPlayersAdd(&pQuestInfo->tPlayers, UnitGetId(pqParam->hPlayer));
	}
}

static BOOL __fastcall A5Q1FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 35, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 35, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 31);
	if (pQuest == NULL)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 35, 2);
		return FALSE;
	}
	if (pQuest->bState != 3)
		return FALSE;
	if (pQuest->bStatus == 2)
	{
		QuestRecordSetBit(pRecord, 35, 4);
		return FALSE;
	}
	QuestRecordSetBit(pRecord, 35, 3);
	return FALSE;
}

static void __fastcall A5Q1Talk(QUEST *pQuest, QUESTPARAM *pqParam)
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
		if (!StepTestGridBit(pRecord, pQuest->eFilter, 5))
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
		return;
	}
	if (dwBit0 == 1)
		return;
	if (pQuest->bState >= 4 && !dwBit13)
		return;
	if (!pQuest->bActive)
		return;
	nTable = sgnA5Q1NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 8)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static void __fastcall A5Q1PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QuestsPlayersRemove(&pQuest->tPlayers, UnitGetId(pqParam->hPlayer));
}

static void __fastcall A5Q1UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
	GAMEROOM *hRoom;

	if (!pQuest->bActive)
		return;
	hRoom = UnitGetPathRoom(pqParam->hEventUnit);
	if (hRoom == NULL)
		return;
	((A5Q1RECORD *)pQuest->pQuestRecord)->hDeathRoom = hRoom;
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q1CreditNear);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A5Q1FlagParty);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A5Q1FlagSeen);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A5Q1UnitEvent);
	QuestsSetRecordBit(pQuest->ptGame, 35, 13);
	QuestsSetAll(pQuest->ptGame, 15);
	if (pQuest->bStatus >= 3)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 3, NULL, A5Q1SendStatus, TRUE);
}

static BOOL __fastcall A5Q1CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	A5Q1RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMEROOM **phNear;
	int dwNear;
	DWORD i;
	BYTE fNear;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom && !StepTestGridBit(pRecord, 35, 0))
	{
		pQuestRecord = (A5Q1RECORD *)QuestsFind(ptGame, 31)->pQuestRecord;
		fNear = FALSE;
		if (hRoom == pQuestRecord->hDeathRoom)
			fNear = TRUE;
		else
		{
			DungeonRoomGetNear(hRoom, &phNear, &dwNear);
			for (i = 0; i < dwNear; i++)
			{
				if (phNear[i] == pQuestRecord->hDeathRoom)
				{
					fNear = TRUE;
					break;
				}
			}
		}
		pRecord = PlayerReadQuestRecord(ptGame, hUnit);
		if (fNear)
		{
			QuestRecordSetBit(pRecord, 35, 1);
			QuestRecordSetBit(pRecord, 35, 13);
		}
	}
	return FALSE;
}

static BOOL __fastcall A5Q1FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	WORD wParty;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecord, 35, 13))
		return FALSE;
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A5Q1CreditPartyMember, NULL);
	return FALSE;
}

static BOOL __fastcall A5Q1FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 35, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 35, 1) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 35, 13) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 35, 14);
	QuestsSendFlagInAct(hUnit, 31, 0);
	return FALSE;
}

static BOOL __fastcall A5Q1UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 35, 13))
		SUnitSetEvent(hUnit, 80, hUnit);
	return FALSE;
}

static void __fastcall A5Q1ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam)
{
	void *pRecord;
	GAME *ptGame;
	UNIT *hPlayer;
	int nLevelOld;
	int nLevelNew;

	nLevelOld = pqParam->dwLevelOld;
	nLevelNew = pqParam->dwLevelNew;
	if (nLevelNew >= 110 && nLevelNew <= 112)
	{
		if (!pQuest->bActive)
			return;
		if (pQuest->bState == 1 || pQuest->bState == 2)
		{
#line 553
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q1FlagPlayer);
		}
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
#line 575
	QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	if (!pQuest->bStatus)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q1SendStatus, TRUE);
	}
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q1FlagPlayer);
}

static BYTE __fastcall A5Q1Sequence(QUEST *pQuestInfo)
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState != 5 && pQuestInfo->bActive)
		return TRUE;
	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 626
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

void __fastcall A5Q1Start(QUEST *pQuest)
{
	if (!pQuest->bState && pQuest->bActive)
		pQuest->bState = 1;
}

static void __fastcall A5Q1PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) || StepTestGridBit(pRecord, pQuest->eFilter, 15) || StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
	{
		pQuest->bStatus = 5;
		return;
	}
	if (StepTestGridBit(pRecord, pQuest->eFilter, 4) == 1)
	{
		pQuest->bStatus = 2;
		pQuest->bState = 3;
		return;
	}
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
		return;
	}
	if (PlrIntroTestMet(pqParam->hPlayer, pqParam->ptGame, 513) && !pQuest->bState && pQuest->bActive)
		pQuest->bState = 1;
}

void __fastcall A5Q1Init(QUEST *pQuest)
{
	A5Q1RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[10] = A5Q1PlayerLeft;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A5Q1ChangedLevel;
	pQuest->pCallback[8] = A5Q1UnitKilled;
	pQuest->pCallback[0] = A5Q1Talk;
	pQuest->pCallback[2] = A5Q1Activate;
	pQuest->pCallback[11] = A5Q1NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A5Q1PlayerStarted;
	pQuest->ptNpcTables = sgtA5Q1Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 723
	pQuestRecord = (A5Q1RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A5Q1RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	pQuest->eFilter = 35;
	pQuest->pStatusFilter = A5Q1StatusFilter;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A5Q1Active;
	pQuest->pSequence = A5Q1Sequence;
	pQuest->dwNextQuestId = 32;
	memset(pQuestRecord, 0, sizeof(A5Q1RECORD));
}

void __fastcall A5Q1SetDone(GAME *ptGame, UNIT *hUnit)
{
	void *pRecord;
	QUEST *pQuestInfo;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	QuestRecordSetBit(pRecord, 35, 0);
	QuestRecordClearBit(pRecord, 35, 1);
	if (StepTestGridBit(pRecord, 35, 15))
		return;
	pQuestInfo = QuestsFind(ptGame, 31);
#line 750
	D2ASSERT(pQuestInfo != NULL);
}

void __fastcall A5Q1ObjInitGreeting(OBJINIT *ptInit)
{
}

void __fastcall A5Q1ObjInitNpc(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q1RECORD *pQuestRecord;
	GAMECOORD tCoord;
	GAMEROOM *hRoom;
	UNIT *hNpc;

	pQuest = QuestsFind(ptInit->ptGame, 31);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A5Q1RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bNpcSpawned)
		return;
	tCoord.dwX = ptInit->nX;
	tCoord.dwY = ptInit->nY;
	QuestsFindSpot(ptInit->hRoom, &tCoord, 2, 256, &hRoom, 16);
	if (hRoom == NULL)
		return;
	hNpc = MonsterSpawn(ptInit->ptGame, hRoom, tCoord.dwX, tCoord.dwY, A5Q1_NPC, 1, 5, 0);
	if (hNpc == NULL)
		return;
	pQuestRecord->bNpcSpawned = 1;
	pQuestRecord->dwNpcId = UnitGetId(hNpc);
	hNpc->dwFlags0 |= 50331648;
	if (pQuestRecord->pPathInfo && pQuestRecord->pPathInfo->pArray && !pQuestRecord->bPathGiven)
	{
		PresetInfoDetachFirstDword(&pQuestRecord->pPathInfo, AiGetCell(hNpc));
		pQuestRecord->bPathGiven = 1;
	}
}

void __fastcall A5Q1MonsterSeen(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 31);
	if (pQuest == NULL)
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bStatus >= 2)
		return;
	if (MonsterUnitGetSuperUnique(hUnit) != 42)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A5Q1SendStatus, TRUE);
}

void __fastcall A5Q1ObjectPreset(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pSource)
{
	QUEST *pQuest;
	A5Q1RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptGame, 31);
	if (pQuest == NULL || pSource == NULL)
		return;
	pQuestRecord = (A5Q1RECORD *)pQuest->pQuestRecord;
	pQuestRecord->pPathInfo = PresetFileListClone(pQuest->ptGame->pMemPool, pSource);
	if (!pQuestRecord->bNpcSpawned)
		return;
	hNpc = SUnitFind(pQuest->ptGame, UNIT_MONSTER, pQuestRecord->dwNpcId);
	if (hNpc && pQuestRecord->pPathInfo && pQuestRecord->pPathInfo->pArray && !pQuestRecord->bPathGiven)
	{
		PresetInfoDetachFirstDword(&pQuestRecord->pPathInfo, AiGetCell(hNpc));
		pQuestRecord->bPathGiven = 1;
	}
}
