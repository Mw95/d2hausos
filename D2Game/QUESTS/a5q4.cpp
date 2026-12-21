#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Quests\\a5q4.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/Level.h"
#include "../GAME/SCmd.h"
#include "../SKILLS/Skills.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "QUESTS.h"
#include "a5q4.h"

#define A5Q4_NPC 512
#define A5Q4_LEVEL 121

static QUESTNPCTABLE sgtA5Q4Npcs[8] =
	{
		{{{512, 20137, {0, 0}, 0}}, 1},
		{{{511, 20141, {0, 0}, 2}, {520, 20139, {0, 0}, 2}, {513, 20140, {0, 0}, 2}, {515, 20142, {0, 0}, 2}}, 4},
		{{{511, 20145, {0, 0}, 2}, {520, 20144, {0, 0}, 2}, {512, 20143, {0, 0}, 2}, {513, 20146, {0, 0}, 2}, {515, 20147, {0, 0}, 2}}, 5},
		{{{511, 20150, {0, 0}, 2}, {520, 20149, {0, 0}, 2}, {512, 20148, {0, 0}, 0}, {513, 20151, {0, 0}, 2}, {515, 20152, {0, 0}, 2}}, 5},
		{{{511, 20150, {0, 0}, 2}, {520, 20149, {0, 0}, 2}, {512, 20148, {0, 0}, 2}, {513, 20151, {0, 0}, 2}, {515, 20152, {0, 0}, 2}}, 5},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
};

static int sgnA5Q4NpcTable[6] = {-1, 0, 1, 2, 3, 4};

void __fastcall A5Q2PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);

BYTE __fastcall A5Q4StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
void __fastcall A5Q4Activate(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A5Q4SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A5Q4Sequence(QUEST *pQuestInfo);
void __fastcall A5Q4NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A5Q4FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall A5Q4Talk(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A5Q4UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A5Q4CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A5Q4FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A5Q4FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A5Q4UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A5Q4Timer(GAME *ptGame, QUEST *pQuest);
void __fastcall A5Q4PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A5Q4ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);

static __inline void *A5Q4RecordI(GAME *ptGame, UNIT *hPlayer)
{
	return ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
}

static __inline BOOL A5Q4OpenTownPortal(QUEST *pQuest, UNIT *hUnit)
{
	A5Q4RECORD *pQuestRecord;

	pQuestRecord = (A5Q4RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bPortalOpened)
		return FALSE;
	if (!SkillsOpenPortal(pQuest->ptGame, NULL, (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit), D2CommonUnitGetX(hUnit) + 10, D2CommonUnitGetY(hUnit) + 5, A5Q4_LEVEL, NULL, 60, TRUE))
		return FALSE;
	pQuestRecord->bPortalOpened = 1;
	pQuestRecord->bPortalPending = 0;
	return TRUE;
}

static __inline BYTE A5Q4NextSequence(QUEST *pQuestInfo)
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState < 4 && pQuestInfo->bActive)
	{
		if (!pQuestInfo->bState)
#line 255
			QuestsSetState(pQuestInfo, 1, D2_THIS_FILE, __LINE__);
		return TRUE;
	}
	pNextQuest = QuestsFind(pQuestInfo->ptGame, (int)pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 246
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

void __fastcall A5Q4CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (D2CommonStepTestGridBit(pRecord, 38, 0) == 1)
		return;
	if (D2CommonStepTestGridBit(pRecord, 38, 14) == 1)
		return;
	if (D2CommonStepTestGridBit(pRecord, 38, 1) == 1)
		return;
	if (D2CommonStepTestGridBit(pRecord, 38, 13) == 1)
		return;
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	dwLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (D2CommonGetActNum(dwLevelId) != 4)
		return;
	if (!D2CommonStepTestGridBit(pRecord, 37, 0) && !D2CommonStepTestGridBit(pRecord, 37, 1))
		return;
	if (D2CommonStepTestGridBit(pRecord, 38, 0))
		return;
	if (D2CommonStepTestGridBit(pRecord, 38, 1))
		return;
	D2CommonQuestRecordSetBit(pRecord, 38, 1);
	D2CommonQuestRecordSetBit(pRecord, 38, 13);
}

BYTE __fastcall A5Q4Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A5Q4_NPC)
	{
		if (pQuest->bState == 1)
		{
			if ((D2CommonStepTestGridBit(pPlayerRecord, 37, 0) || D2CommonStepTestGridBit(pPlayerRecord, 37, 1)) && !D2CommonStepTestGridBit(pPlayerRecord, pQuest->eFilter, 0) && !D2CommonStepTestGridBit(pPlayerRecord, pQuest->eFilter, 1))
				return TRUE;
			return FALSE;
		}
		if (D2CommonStepTestGridBit(pPlayerRecord, pQuest->eFilter, 13) && !D2CommonStepTestGridBit(pPlayerRecord, 38, 4))
			return TRUE;
	}
	return FALSE;
}

void __fastcall A5Q4PortalEvent(GAME *ptGame, UNIT *hObject)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 34);
	if (!pQuest)
		return;
	if (!((A5Q4RECORD *)pQuest->pQuestRecord)->bPortalPending)
		return;
	if (A5Q4OpenTownPortal(pQuest, hObject))
		return;
	EventAdd(ptGame, hObject, 7, ptGame->nFrame + 12);
}

void __fastcall A5Q4Init(QUEST *pQuest)
{
	A5Q4RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[10] = A5Q2PlayerLeft;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A5Q4ChangedLevel;
	pQuest->pCallback[8] = A5Q4UnitKilled;
	pQuest->pCallback[0] = A5Q4Talk;
	pQuest->pCallback[2] = A5Q4Activate;
	pQuest->pCallback[11] = A5Q4NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A5Q4PlayerStarted;
	pQuest->ptNpcTables = sgtA5Q4Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 781
	pQuestRecord = (A5Q4RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A5Q4RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	pQuest->eFilter = 38;
	pQuest->pStatusFilter = A5Q4StatusFilter;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A5Q4Active;
	pQuest->pSequence = A5Q4Sequence;
	pQuest->dwNextQuestId = 35;
	for (i = 0; i < (int)(sizeof(A5Q4RECORD) / sizeof(DWORD)); i++)
		((DWORD *)pQuestRecord)[i] = 0;
	QuestsPlayersClear(&pQuestRecord->tPlayers);
}

BYTE __fastcall A5Q4StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	*pbStatus = 0;
	if (D2CommonStepTestGridBit(pPlayerRecord, 38, 0))
		return TRUE;
	if (D2CommonStepTestGridBit(pPlayerRecord, 38, 1) || D2CommonStepTestGridBit(pPlayerRecord, 38, 13))
	{
		*pbStatus = D2CommonStepTestGridBit(pPlayerRecord, 38, 4) ? 5 : 4;
		return TRUE;
	}
	if (!pQuest->bActive)
		return TRUE;
	if (D2CommonStepTestGridBit(pPlayerRecord, 38, 14))
	{
		*pbStatus = 12;
		return TRUE;
	}
	if (pQuest->bState < 4)
		*pbStatus = pQuest->bStatus;
	return TRUE;
}

void __fastcall A5Q4Activate(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q4RECORD *pQuestRecord;

	if ((WORD)pqParam->hEventUnit->dwClassId != A5Q4_NPC)
		return;
	pQuestRecord = (A5Q4RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bNpcMessageDone == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q4SendStatus, TRUE);
		pQuestRecord->bNpcMessageDone = 0;
	}
	if (pQuestRecord->bPortalPending && !pQuestRecord->bPortalOpened)
		A5Q4OpenTownPortal(pQuest, pqParam->hEventUnit);
}

BOOL __fastcall A5Q4SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if ((D2CommonStepTestGridBit(pRecord, 38, 0) || D2CommonStepTestGridBit(pRecord, 38, 15)) && !D2CommonStepTestGridBit(pRecord, 38, 13) && !D2CommonStepTestGridBit(pRecord, 38, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 34);
	return FALSE;
}

BYTE __fastcall A5Q4Sequence(QUEST *pQuestInfo)
{
	return A5Q4NextSequence(pQuestInfo);
}

void __fastcall A5Q4NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q4RECORD *pQuestRecord;
	WORD wMessage;

	wMessage = (WORD)pqParam->field_18;
	pQuestRecord = (A5Q4RECORD *)pQuest->pQuestRecord;
	if ((WORD)pqParam->field_14 != A5Q4_NPC)
		return;
	if (wMessage == 20137)
	{
		if (!pQuest->bActive)
			return;
#line 283
		QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
		pQuestRecord->bNpcMessageDone = 1;
		pQuestRecord->bPortalPending = 1;
		SUnitIterate(pQuest->ptGame, 0, NULL, A5Q4FlagPlayer);
		return;
	}
	if (wMessage != 20148)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, pQuest->bStatus, NULL, A5Q4SendStatus, TRUE);
	D2CommonQuestRecordSetBit(A5Q4RecordI(pQuest->ptGame, pqParam->hPlayer), 38, 4);
	if (!D2CommonStepTestGridBit(A5Q4RecordI(pQuest->ptGame, pqParam->hPlayer), 38, 13))
	{
		if (pQuest->bActive)
			return;
		if (!D2CommonStepTestGridBit(A5Q4RecordI(pQuest->ptGame, pqParam->hPlayer), 38, 1))
			return;
	}
#line 298
	QuestsSetState(pQuest, 5, D2_THIS_FILE, __LINE__);
	A5Q4NextSequence(pQuest);
}

BOOL __fastcall A5Q4FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	void *pRecord;

	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (!D2CommonStepTestGridBit(pRecord, 37, 0) && !D2CommonStepTestGridBit(pRecord, 37, 1))
		return FALSE;
	if (D2CommonStepTestGridBit(pRecord, 38, 0) == 1)
		return FALSE;
	if (D2CommonStepTestGridBit(pRecord, 38, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 34);
	if (!pQuest)
		return FALSE;
	if (pQuest->bState == 2)
	{
		D2CommonQuestRecordSetBit(pRecord, 38, 2);
		return FALSE;
	}
	if (pQuest->bState == 3)
		D2CommonQuestRecordSetBit(pRecord, 38, 3);
	return FALSE;
}

void __fastcall A5Q4Talk(QUEST *pQuest, QUESTPARAM *pqParam)
{
	void *pRecord;
	DWORD dwBit0;
	DWORD dwBit13;
	int nNpcClass;
	int nTable;
	GAME *ptGame = pQuest->ptGame;

	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(pqParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	dwBit0 = D2CommonStepTestGridBit(pRecord, pQuest->eFilter, 0);
	dwBit13 = D2CommonStepTestGridBit(pRecord, pQuest->eFilter, 13);
	nNpcClass = (int)pqParam->hEventUnit->dwClassId;
	if (!D2CommonStepTestGridBit(pRecord, 37, 0) && !D2CommonStepTestGridBit(pRecord, 37, 1))
		return;
	if (nNpcClass == A5Q4_NPC && pQuest->bState == 1)
	{
		if (D2CommonStepTestGridBit(pRecord, pQuest->eFilter, 1))
			return;
		if (D2CommonStepTestGridBit(pRecord, pQuest->eFilter, 0))
			return;
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 0);
		return;
	}
	if (D2CommonStepTestGridBit(pRecord, pQuest->eFilter, 1))
	{
		if (!D2CommonStepTestGridBit(pRecord, 38, 4))
		{
			QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			return;
		}
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 4);
		return;
	}
	if (QuestsHasPlayer(pQuest, pqParam->hPlayer->dwId) == 1)
	{
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 4);
		return;
	}
	if (dwBit0 == 1)
		return;
	if (pQuest->bState >= 4 && !dwBit13)
		return;
	if (!pQuest->bActive)
		return;
	nTable = sgnA5Q4NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 8)
		return;
	QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, nTable);
}

#line 402
void __fastcall A5Q2PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QuestsPlayersRemove(&pQuest->tPlayers, pqParam->hPlayer->dwId);
	QuestsPlayersRemove(&((A5Q2RECORD *)pQuest->pQuestRecord)->tPlayers, pqParam->hPlayer->dwId);
}

#line 380
void __fastcall A5Q4UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q4RECORD *pQuestRecord;
	GAMEROOM *hRoom;

	if (!pQuest->bActive)
		return;
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(pqParam->hEventUnit);
	if (!hRoom)
		return;
	pQuestRecord = (A5Q4RECORD *)pQuest->pQuestRecord;
	pQuestRecord->hDeathRoom = hRoom;
	SUnitIterate(pQuest->ptGame, 0, NULL, A5Q4CreditNear);
	SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q4FlagParty);
	SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q4FlagSeen);
	SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q4UnitEvent);
	QuestsSetRecordBit(pQuest->ptGame, 38, 13);
	QuestsSetAll(pQuest->ptGame, 17);
#line 583
	QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
	if (!pQuestRecord->bTimerSet)
	{
		pQuestRecord->bTimerSet = 1;
		QuestsAddTimer(pQuest, A5Q4Timer, 8);
	}
}

BOOL __fastcall A5Q4CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	A5Q4RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMEROOM **phNear;
	DWORD dwNear;
	DWORD i;
	BYTE fNear;
	void *pRecord;

	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
	if (hRoom && !D2CommonStepTestGridBit(pRecord, 38, 14) && !D2CommonStepTestGridBit(pRecord, 38, 0))
	{
		pQuestRecord = (A5Q4RECORD *)QuestsFind(ptGame, 34)->pQuestRecord;
		fNear = FALSE;
		if (hRoom == pQuestRecord->hDeathRoom)
			fNear = TRUE;
		else
		{
			D2CommonDungeonRoomGetNear(hRoom, &phNear, &dwNear);
			for (i = 0; i < dwNear; i++)
			{
				if (phNear[i] == pQuestRecord->hDeathRoom)
				{
					fNear = TRUE;
					break;
				}
			}
		}
		pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
		if (fNear && (D2CommonStepTestGridBit(pRecord, 37, 0) || D2CommonStepTestGridBit(pRecord, 37, 1)) && !D2CommonStepTestGridBit(pRecord, 38, 0) && !D2CommonStepTestGridBit(pRecord, 38, 1))
		{
			D2CommonQuestRecordSetBit(pRecord, 38, 1);
			D2CommonQuestRecordSetBit(pRecord, 38, 13);
		}
	}
	return FALSE;
}

BOOL __fastcall A5Q4FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	WORD wParty;

	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (!D2CommonStepTestGridBit(pRecord, 38, 13))
		return FALSE;
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A5Q4CreditPartyMember, NULL);
	return FALSE;
}

BOOL __fastcall A5Q4FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (D2CommonStepTestGridBit(pRecord, 38, 0) == 1)
		return FALSE;
	if (D2CommonStepTestGridBit(pRecord, 38, 1) == 1)
		return FALSE;
	if (D2CommonStepTestGridBit(pRecord, 38, 13) == 1)
		return FALSE;
	D2CommonQuestRecordSetBit(pRecord, 38, 14);
	QuestsSendFlagInAct(hUnit, 34, 0);
	return FALSE;
}

BOOL __fastcall A5Q4UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (D2CommonStepTestGridBit(pRecord, 38, 13))
		SUnitSetEvent(hUnit, 81, hUnit);
	return FALSE;
}

BYTE __fastcall A5Q4Timer(GAME *ptGame, QUEST *pQuest)
{
	A5Q4RECORD *pQuestRecord;

	pQuestRecord = (A5Q4RECORD *)pQuest->pQuestRecord;
	if (pQuest->bStatus != 4)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 4, NULL, A5Q4SendStatus, TRUE);
	}
	pQuestRecord->bTimerSet = 0;
	return TRUE;
}

void __fastcall A5Q4PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q4RECORD *pQuestRecord;
	void *pRecord;
	WORD *pwWaypoints;
	DWORD dwIndex;
	UNIT *hPlayer;
	GAME *ptGame;

	pQuestRecord = (A5Q4RECORD *)pQuest->pQuestRecord;
	if (!pQuest->bActive)
	{
		pQuest->bState = 5;
		ptGame = pqParam->ptGame;
		pwWaypoints = ((PLRINFO *)D2CommonUnitGetPlrInfo(pqParam->hPlayer))->apwWaypoints[ptGame->bDifficultyLevel];
		if (!D2CommonWaypointGetLevelIndex(123, &dwIndex))
			return;
		if (D2CommonWaypointTestField(pwWaypoints, dwIndex))
			return;
		pQuestRecord->bAiPortalPending = 1;
		return;
	}
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (D2CommonStepTestGridBit(pRecord, pQuest->eFilter, 1))
		return;
	if (D2CommonStepTestGridBit(pRecord, 38, 3))
	{
		pQuestRecord->bPortalPending = 1;
		QuestsSetStatus(pQuest, 2, NULL, A5Q4SendStatus, TRUE);
#line 705
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
		return;
	}
	if (D2CommonStepTestGridBit(pRecord, pQuest->eFilter, 2))
	{
		pQuestRecord->bPortalPending = 1;
		QuestsSetStatus(pQuest, 1, NULL, A5Q4SendStatus, TRUE);
#line 711
		QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
	}
}

void __fastcall A5Q4ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q4RECORD *pQuestRecord;
	int nLevelOld;
	int nLevelNew;

	nLevelOld = (int)pqParam->field_14;
	nLevelNew = (int)pqParam->field_18;
	pQuestRecord = (A5Q4RECORD *)pQuest->pQuestRecord;
	if (nLevelOld == 109 && pQuest->bState == 2)
	{
#line 748
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
		SUnitIterate(pQuest->ptGame, 0, NULL, A5Q4FlagPlayer);
	}
	if (nLevelNew == A5Q4_LEVEL && pQuest->bStatus == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 2, NULL, A5Q4SendStatus, TRUE);
		pQuestRecord->bNpcMessageDone = 0;
	}
}

void __fastcall A5Q4RewardTaken(GAME *ptGame, UNIT *hPlayer)
{
	void *pRecord;

	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	D2CommonQuestRecordSetBit(pRecord, 38, 0);
	D2CommonQuestRecordClearBit(pRecord, 38, 1);
	D2CommonStepTestGridBit(pRecord, 38, 15);
}

void __fastcall A5Q4NpcSeen(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 34);
	if (!pQuest || !pQuest->bActive || pQuest->bStatus >= 3)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 3, NULL, A5Q4SendStatus, TRUE);
}

void __fastcall A5Q4OpenPortal(GAME *ptGame, UNIT *hUnit)
{
	A5Q4RECORD *pQuestRecord;

	pQuestRecord = (A5Q4RECORD *)QuestsFind(ptGame, 34)->pQuestRecord;
	if (!pQuestRecord->bAiPortalPending)
		return;
	if (D2CommonGetActNum(D2CommonDungeonRoomGetLevelId(D2CommonUnitGetPathRoom(hUnit))) != 4)
		return;
	if (SkillsOpenPortal(ptGame, NULL, (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit), D2CommonUnitGetX(hUnit) + 10, D2CommonUnitGetY(hUnit) + 5, A5Q4_LEVEL, NULL, 60, TRUE))
		pQuestRecord->bAiPortalPending = 0;
}
