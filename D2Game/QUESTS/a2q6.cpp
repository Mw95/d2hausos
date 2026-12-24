/* The statement logic of A2Q6IsNotStarted, A2Q6IsAtStart, A2Q6IsTombFound and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "..\\D2Game/Quests/a2q6.cpp"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/Items.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlrTrade.h"
#include "QUESTS.h"
#include "a2q6.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../SKILLS/Skills.h"

#define A2Q2_CODE_STAFF		544502632
#define A2Q2_CODE_AMULET	544237942
#define A2Q2_CODE_SHAFT		543585133

static QUESTNPCTABLE sgtA2Q6Npcs[8] =
{
	{ { { 201, 430, { 0, 0 }, 1 } }, 1 },
	{ { { 176, 434, { 0, 0 }, 2 }, { 175, 433, { 0, 0 }, 2 }, { 198, 441, { 0, 0 }, 2 },
		{ 199, 432, { 0, 0 }, 2 }, { 201, 431, { 0, 0 }, 2 }, { 177, 439, { 0, 0 }, 2 },
		{ 202, 438, { 0, 0 }, 2 }, { 244, 440, { 0, 0 }, 2 }, { 210, 436, { 0, 0 }, 2 },
		{ 200, 435, { 0, 0 }, 2 }, { 178, 437, { 0, 0 }, 2 } }, 11 },
	{ { { 251, 302, { 0, 0 }, 1 } }, 1 },
	{ { { 176, 445, { 0, 0 }, 2 }, { 175, 446, { 0, 0 }, 2 }, { 198, 451, { 0, 0 }, 2 },
		{ 199, 443, { 0, 0 }, 2 }, { 177, 449, { 0, 0 }, 2 }, { 201, 442, { 0, 0 }, 1 },
		{ 251, 302, { 0, 0 }, 1 }, { 202, 444, { 0, 0 }, 2 }, { 244, 452, { 0, 0 }, 2 },
		{ 210, 450, { 0, 0 }, 2 }, { 200, 448, { 0, 0 }, 2 }, { 178, 447, { 0, 0 }, 2 } }, 12 },
	{ { { 176, 445, { 0, 0 }, 2 }, { 175, 446, { 0, 0 }, 2 }, { 198, 451, { 0, 0 }, 2 },
		{ 199, 443, { 0, 0 }, 2 }, { 177, 449, { 0, 0 }, 2 }, { 201, 442, { 0, 0 }, 2 },
		{ 251, 302, { 0, 0 }, 1 }, { 202, 444, { 0, 0 }, 2 }, { 244, 452, { 0, 0 }, 2 },
		{ 200, 448, { 0, 0 }, 2 }, { 178, 447, { 0, 0 }, 2 } }, 11 },
	{ { { 210, 450, { 0, 0 }, 1 } }, 1 },
	{ { { 176, 445, { 0, 0 }, 1 }, { 175, 446, { 0, 0 }, 1 }, { 177, 449, { 0, 0 }, 1 },
		{ 202, 444, { 0, 0 }, 1 }, { 244, 452, { 0, 0 }, 1 }, { 178, 447, { 0, 0 }, 1 } }, 6 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA2Q6NpcTable[6] = { -1, 0, 1, 2, 3, 4 };

static DWORD sgadwA2Q6Classes[7] =
{
	313, 312, 308, 310, 311, 309, 307,
};

void __fastcall A2Q6PartyFlag(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A2Q6Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
static void __fastcall A2Q6Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q6Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A2Q6SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A2Q6UpdatePlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A2Q6NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
static BOOL __fastcall A2Q6CreditInLevel(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A2Q6CreditParty(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A2Q6FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A2Q6UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A2Q6Timer(GAME *ptGame, QUEST *pQuest);
static BOOL __fastcall A2Q6KilledInLevel(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A2Q6ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A2Q6Sequence(QUEST *pQuestInfo);
static void __fastcall A2Q6PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q6PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
DWORD __fastcall A2Q6NextClass(QUEST *pQuest);
BYTE __fastcall A2Q6ObjectTimer(GAME *ptGame, QUEST *pQuest);
void __fastcall A2Q6PartyDone(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall A2Q6NearPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A2Q6PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);

UNIT * __fastcall A2Q6EventAll(GAME *ptGame  )
{
	return SUnitIterate(ptGame, UNIT_PLAYER, NULL, A2Q6Event);
}

BOOL __fastcall A2Q6Event(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecordX;
	pRecordX = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecordX, 14, 13))
		SUnitSetEvent(hUnit, 54, hUnit);
	return FALSE;
}

void __fastcall A2Q6PartyCredit(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;

	if (!QuestsFind(ptGame, 13))
		return;
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 14, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 14, 3) == 1)
		return;
	if (StepTestGridBit(pRecord, 14, 4) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) != 1)
		return;
	QuestRecordSetBit(pRecord, 14, 13);
	QuestRecordSetBit(pRecord, 14, 3);
#line 386
	ClientSetStep(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 2, ptGame->bDifficultyLevel);
}

BYTE __fastcall A2Q6StatusFilter(QUEST *pQuest  , UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	A2Q6RECORD *pQuestRecord;

	if (!StepTestGridBit(pPlayerRecord, 7, 0))
	{
		*pbStatus = 0;
		return TRUE;
	}
	pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bForcedStatus)
	{
		*pbStatus = (BYTE)pQuestRecord->nForcedStatus;
		return TRUE;
	}
	*pbStatus = 0;
	if (StepTestGridBit(pPlayerRecord, 14, 0))
		return TRUE;
	if (StepTestGridBit(pPlayerRecord, 14, 3) == 1)
	{
		*pbStatus = 5;
		return TRUE;
	}
	if (StepTestGridBit(pPlayerRecord, 14, 4) == 1)
	{
		*pbStatus = 6;
		return TRUE;
	}
	if (!pQuest->bActive)
		return TRUE;
	if (StepTestGridBit(pPlayerRecord, 14, 5) == 1)
	{
		*pbStatus = pQuest->bStatus;
		return TRUE;
	}
	if (pQuest->bState < 3)
	{
		*pbStatus = pQuest->bStatus;
		return TRUE;
	}
	*pbStatus = 12;
	return TRUE;
}

void __fastcall A2Q6PartyFlag(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;

	if (!QuestsFind(ptGame, 13))
		return;
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 14, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 14, 3) == 1)
		return;
	if (StepTestGridBit(pRecord, 14, 4) == 1)
		return;
	if (StepTestGridBit(pRecord, 14, 5) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) != 1)
		return;
	QuestRecordSetBit(pRecord, 14, 5);
}

BYTE __fastcall A2Q6Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	A2Q6RECORD *pQuestRecord;

	if (nNpcClass == MONSTER_JERHYN)
	{
		if (StepTestGridBit(pPlayerRecord, 14, 0) == 1)
			return FALSE;
		if (pQuest->bState == 1 && !StepTestGridBit(pPlayerRecord, 14, 3) && !StepTestGridBit(pPlayerRecord, 14, 4))
			return TRUE;
		if (StepTestGridBit(pPlayerRecord, 14, 3) == 1)
			return TRUE;
	}
	else if (nNpcClass == MONSTER_MESHIF)
	{
		if (StepTestGridBit(pPlayerRecord, 14, 4) == 1)
			return TRUE;
	}
	else if (nNpcClass == MONSTER_TYRAEL)
	{
		pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
		if (pQuest->bActive == 1 && pQuestRecord->bDurielKilled == 1 && !pQuestRecord->bTownPortalOpened)
			return TRUE;
	}
	else if (StepTestGridBit(pPlayerRecord, 14, 13))
	{
		if (nNpcClass == MONSTER_ATMA)
		{
			if (!StepTestGridBit(pPlayerRecord, 14, 6))
				return TRUE;
		}
		else if (nNpcClass == MONSTER_WARRIV_175)
		{
			if (!StepTestGridBit(pPlayerRecord, 14, 7))
				return TRUE;
		}
		else if (nNpcClass == MONSTER_DROGNAN)
		{
			if (!StepTestGridBit(pPlayerRecord, 14, 8))
				return TRUE;
		}
		else if (nNpcClass == MONSTER_LYSANDER)
		{
			if (!StepTestGridBit(pPlayerRecord, 14, 9))
				return TRUE;
		}
		else if (nNpcClass == MONSTER_DECKARDCAIN_244)
		{
			if (!StepTestGridBit(pPlayerRecord, 14, 10))
				return TRUE;
		}
		else if (nNpcClass == MONSTER_FARA)
		{
			if (!StepTestGridBit(pPlayerRecord, 14, 11))
				return TRUE;
		}
	}
	return FALSE;
}

static void __fastcall A2Q6Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	int nNpcClass;
	DWORD dwDone;
	DWORD dwBit13;
	int nTable;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	if (nNpcClass == MONSTER_TYRAEL)
	{
		if (((A2Q6RECORD *)pQuest->pQuestRecord)->dwTyraelDoorMode == 2)
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 2);
		return;
	}
	if (StepTestGridBit(pRecord, 14, 13))
	{
		if (nNpcClass == MONSTER_ATMA)
		{
			if (!StepTestGridBit(pRecord, 14, 6))
			{
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
				return;
			}
		}
		else if (nNpcClass == MONSTER_WARRIV_175)
		{
			if (!StepTestGridBit(pRecord, 14, 7))
			{
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
				return;
			}
		}
		else if (nNpcClass == MONSTER_DROGNAN)
		{
			if (!StepTestGridBit(pRecord, 14, 8))
			{
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
				return;
			}
		}
		else if (nNpcClass == MONSTER_LYSANDER)
		{
			if (!StepTestGridBit(pRecord, 14, 9))
			{
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
				return;
			}
		}
		else if (nNpcClass == MONSTER_DECKARDCAIN_244)
		{
			if (!StepTestGridBit(pRecord, 14, 10))
			{
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
				return;
			}
		}
		else if (nNpcClass == MONSTER_FARA)
		{
			if (!StepTestGridBit(pRecord, 14, 11))
			{
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
				return;
			}
		}
	}
	if (StepTestGridBit(pRecord, 14, 3))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
		return;
	}
	if (StepTestGridBit(pRecord, 14, 4))
	{
		if (nNpcClass == MONSTER_MESHIF)
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
			return;
		}
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
		return;
	}
	if (QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
		return;
	}
	if (!pQuest->bState)
		return;
	dwDone = StepTestGridBit(pRecord, 14, 0);
	dwBit13 = StepTestGridBit(pRecord, 14, 13);
	if (dwDone == 1 && !dwBit13)
		return;
	if (pQuest->bState >= 4 && !dwBit13)
		return;
	nTable = sgnA2Q6NpcTable[pQuest->bState];
	if (sgnA2Q6NpcTable[pQuest->bState] == 1 && nNpcClass == MONSTER_DROGNAN)
	{
		if (QuestsGetRecordBit(pQuest->ptGame, 12, 13) == (DWORD)nTable)
			return;
	}
	else if (nTable == -1 || (DWORD)nTable >= 8)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static void __fastcall A2Q6PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QuestsPlayerDone(pQuest, pqParam);
}

static void __fastcall A2Q6Activate(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A2Q6RECORD *pQuestRecord;
	WORD wNpcClass;

	wNpcClass = (WORD)UnitGetClass(pqParam->hEventUnit);
	pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
	if (wNpcClass == MONSTER_TYRAEL)
	{
		if (pQuestRecord->bStatus4Pending != 1)
			return;
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 4, NULL, A2Q6SendStatus, TRUE);
		pQuestRecord->bStatus4Pending = 0;
		pQuest->pCallback[2] = NULL;
		return;
	}
	if (wNpcClass != MONSTER_JERHYN)
		return;
	if (pQuestRecord->bStatus1Pending == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A2Q6SendStatus, TRUE);
		pQuestRecord->bStatus1Pending = 0;
		pQuest->pCallback[2] = NULL;
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q6UpdatePlayer);
	}
	else if (pQuestRecord->bStatus6Pending == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 6, NULL, A2Q6SendStatus, TRUE);
		pQuestRecord->bStatus6Pending = 0;
		pQuest->pCallback[2] = NULL;
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q6UpdatePlayer);
	}
}

static BOOL __fastcall A2Q6SendStatus(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 14, 0) || StepTestGridBit(pRecord, 14, 15)) && !StepTestGridBit(pRecord, 14, 13) && !StepTestGridBit(pRecord, 14, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 13);
	return FALSE;
}

static BOOL __fastcall A2Q6UpdatePlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	QUEST *pQuest;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 14, 0) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 13);
	if (pQuest && pQuest->bState >= 2)
		QuestRecordSetBit(pRecord, 14, 2);
	return FALSE;
}

static void __fastcall A2Q6NpcMessage(QUEST *pQuestInfo  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	void *pRecord;
	A2Q6RECORD *pQuestRecord;
	WORD wNpcClass;
	WORD wMessage;
	QUEST *pNextQuest;

	ptGame = pqParam->ptGame;
	pRecord
		= PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
	pQuestRecord = (A2Q6RECORD *)pQuestInfo->pQuestRecord;
	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	if (wNpcClass == MONSTER_TYRAEL)
	{
		if (pQuestInfo->bActive && wMessage == 302 && !pQuestRecord->bTownPortalOpened)
		{
			pQuestRecord->bPortalSpotWanted = 1;
			if (SkillsOpenPortal(pQuestInfo->ptGame, pqParam->hPlayer, UnitGetPathRoom(pqParam->hPlayer), UnitReadX(pqParam->hPlayer), UnitReadY(pqParam->hPlayer), LEVEL_ACT_2_TOWN, 0, 59, 0))
			{
#line 577
				QuestsSetState(pQuestInfo, 4, D2_THIS_FILE, __LINE__);
				SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A2Q6CreditInLevel);
				SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A2Q6CreditParty);
				SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A2Q6FlagPlayer);
				pQuestRecord->bTownPortalOpened = 1;
				pQuestRecord->bStatus4Pending = 1;
				pQuestInfo->pCallback[2] = A2Q6Activate;
			}
			pQuestRecord->bPortalSpotWanted = 0;
		}
	}
	else if (wNpcClass == MONSTER_JERHYN)
	{
		if (wMessage == 430)
		{
			QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
#line 596
			QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
			pNextQuest = QuestsFind(pQuestInfo->ptGame, 10);
			pQuestRecord->bStatus1Pending = 1;
			pQuestInfo->pCallback[2] = A2Q6Activate;
			if (pNextQuest == NULL)
				return;
#line 602
			D2ASSERTCODE(pQuestInfo->pSequence);
			pNextQuest->pSequence(pNextQuest);
			return;
		}
		if (wMessage != 442)
			return;
		if (!StepTestGridBit(pRecord, 14, 3))
			return;
		if (StepTestGridBit(pRecord, 14, 13))
		{
#line 620
			QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
		}
		pQuestRecord->bStatus6Pending = 1;
		pQuestInfo->pCallback[2] = A2Q6Activate;
		QuestRecordSetBit(pRecord, 14, 4);
		QuestRecordClearBit(pRecord, 14, 3);
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	else if (wNpcClass == MONSTER_MESHIF)
	{
		if (wMessage != 450)
			return;
		if (!StepTestGridBit(pRecord, 14, 4))
			return;
		if (StepTestGridBit(pRecord, 10, 0))
		{
			QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_STAFF);
			QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_AMULET);
			QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_SHAFT);
		}
		if (StepTestGridBit(pRecord, 14, 13))
		{
			QuestsSetRecordBit(pQuestInfo->ptGame, 14, 13);
#line 644
			QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
			pQuestInfo->bStatusFlags = 0;
			QuestsSetStatus(pQuestInfo, 13, NULL, A2Q6SendStatus, TRUE);
		}
		QuestRecordSetBit(pRecord, 14, 0);
		QuestsSendPlayerRecord(pQuestInfo->ptGame, pqParam->hPlayer);
		QuestRecordClearBit(pRecord, 14, 4);
		QuestsPlayersAdd(&pQuestInfo->tPlayers, UnitGetId(pqParam->hPlayer));
		return;
	}
	switch (wMessage)
	{
	case 445:
		QuestRecordSetBit(pRecord, 14, 6);
		break;
	case 446:
		QuestRecordSetBit(pRecord, 14, 7);
		break;
	case 449:
		QuestRecordSetBit(pRecord, 14, 8);
		break;
	case 444:
		QuestRecordSetBit(pRecord, 14, 9);
		break;
	case 452:
		QuestRecordSetBit(pRecord, 14, 10);
		break;
	case 447:
		QuestRecordSetBit(pRecord, 14, 11);
		break;
	}
}

static BOOL __fastcall A2Q6CreditInLevel(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	QUEST *pQuestInfo;
	BYTE bInLevel;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	pQuestInfo = QuestsFind(ptGame, 13);
#line 401
	D2ASSERT(pQuestInfo != NULL);
	if (pQuestInfo == NULL)
		return FALSE;
	bInLevel = FALSE;
	if (DungeonRoomGetLevelId(hRoom) == 73)
		bInLevel = TRUE;
	if (StepTestGridBit(pRecord, 14, 13))
		return FALSE;
	if (StepTestGridBit(pRecord, 14, 3))
		return FALSE;
	if (StepTestGridBit(pRecord, 14, 4))
		return FALSE;
	if (!bInLevel)
		return FALSE;
	QuestRecordSetBit(pRecord, 14, 13);
	QuestRecordSetBit(pRecord, 14, 3);
#line 386
	ClientSetStep(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 2, ptGame->bDifficultyLevel);
	return FALSE;
}

static BOOL __fastcall A2Q6CreditParty(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecordX;
	WORD wParty;

	pRecordX = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecordX, 14, 13))
	{
		wParty = SUnitGetParty(hUnit);
		if (wParty != 65535)
			PartyForEach(ptGame, wParty, A2Q6PartyCredit, NULL);
	}
	return FALSE;
}

static BOOL __fastcall A2Q6FlagPlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 14, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 14, 3) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 14, 4) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 14, 14);
	QuestsSendFlagInAct(hUnit, 13, 0);
	return FALSE;
}

static void __fastcall A2Q6UnitKilled(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A2Q6RECORD *pQuestRecord;
	UNIT *hObject;
	OBJECTSTXT *ptObjectTxt;
	GAME *ptGame;
	void *pRecord;
	WORD wParty;

#line 773
	QuestsDebugMessage(pQuest->ptGame, "killed duriel for quest", D2_THIS_FILE, __LINE__);
	if (pQuest->bActive)
	{
#line 776
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
		QuestsAddTimer(pQuest, A2Q6Timer, 8);
		if (pqParam->hPlayer)
		{
			ptGame = pqParam->ptGame;
			pRecord = PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
			if (!StepTestGridBit(pRecord, 14, 0) && !StepTestGridBit(pRecord, 14, 3) && !StepTestGridBit(pRecord, 14, 4) && !StepTestGridBit(pRecord, 14, 5))
			{
				QuestRecordSetBit(pRecord, 14, 5);
				wParty = SUnitGetParty(pqParam->hPlayer);
				if (wParty != 65535)
					PartyForEach(pqParam->ptGame, wParty, A2Q6PartyFlag, NULL);
				QuestsDropItem(pQuest, pqParam, 61);
			}
		}
	}
	pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
	pQuest->pCallback[2] = NULL;
	pQuest->pCallback[8] = NULL;
	pQuestRecord->bDurielKilled = 1;
	pQuestRecord->hDurielRoom = UnitGetPathRoom(pqParam->hEventUnit);
	QuestsSetAll(pQuest->ptGame, 8);
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q6KilledInLevel);
	if (pQuestRecord->bTyraelDoorPresent)
	{
		hObject = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->dwTyraelDoorId);
		if (hObject)
		{
			UnitSetMode(hObject, 1);
			ptObjectTxt = ObjTblsGetObject(UnitGetClass(hObject));
			EventAdd(pQuest->ptGame, hObject, EVENT_MODEEND, ((DWORD)ptObjectTxt->FrameCnt[1] >> 8) + pQuest->ptGame->nFrame, 0, 0);
		}
	}
	pQuestRecord->dwTyraelDoorMode = 2;
}

static BYTE __fastcall A2Q6Timer(GAME *ptGame  , QUEST *pQuest )
{
	A2Q6RECORD *pQuestRecord;

	pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
	if (pQuest->bStatus != 5 && pQuest->bStatus != 4 && pQuest->bStatus != 3)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 3, NULL, A2Q6SendStatus, TRUE);
	}
	pQuestRecord->field_00 = 0;
	return TRUE;
}

static BOOL __fastcall A2Q6KilledInLevel(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	WORD wParty;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	if (DungeonRoomGetLevelId(hRoom) != 73)
		return FALSE;
	if (StepTestGridBit(pRecord, 14, 0) || StepTestGridBit(pRecord, 14, 3) || StepTestGridBit(pRecord, 14, 4) || StepTestGridBit(pRecord, 14, 5))
		return FALSE;
	QuestRecordSetBit(pRecord, 14, 5);
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A2Q6PartyFlag, NULL);
	return FALSE;
}

static void __fastcall A2Q6ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	int nLevel;
	A2Q6RECORD *pQuestRecord;
	DWORD dwLevel;

	nLevel = pqParam->dwLevelNew;
	if (nLevel < 40 || nLevel >= 75)
		return;
	if (pqParam->dwLevelOld == 40)
		QuestsPlayerLeft(pQuest, pqParam);
	if (!pQuest->bActive)
		return;
	pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->bDurielKilled)
	{
		if (!pQuestRecord->dwDrawnLevelId)
			pQuestRecord->dwDrawnLevelId = DungeonActGetDrawnLevel(pqParam->ptGame->ptAct[1]);
		dwLevel = pQuestRecord->dwDrawnLevelId;
		if (!dwLevel)
			return;
		if ((DWORD)nLevel == dwLevel)
		{
			if (pQuest->bState == 2)
				return;
#line 881
			QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
			if (pQuest->bStatus <= 1)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 2, NULL, A2Q6SendStatus, FALSE);
			}
			A2Q6UpdatePlayer(pqParam->ptGame, pqParam->hPlayer, NULL);
			return;
		}
		if (nLevel == 46)
		{
			if (!pQuest->bState)
			{
#line 897
				QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
				A2Q6UpdatePlayer(pqParam->ptGame, pqParam->hPlayer, NULL);
			}
			if (!pQuest->bStatus)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 1, NULL, A2Q6SendStatus, TRUE);
			}
			return;
		}
	}
	if (nLevel != 73)
		return;
	if (pQuest->bState > 1)
		return;
#line 912
	QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
	if (pQuest->bStatus > 1)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A2Q6SendStatus, FALSE);
	A2Q6UpdatePlayer(pqParam->ptGame, pqParam->hPlayer, NULL);
}

static BYTE __fastcall A2Q6Sequence(QUEST *pQuestInfo  )
{
	QUEST *pNextQuest;

	if (!pQuestInfo->bState && pQuestInfo->bActive == 1)
	{
#line 1001
		QuestsSetState(pQuestInfo, 1, D2_THIS_FILE, __LINE__);
	}
	pNextQuest = QuestsFind(pQuestInfo->ptGame, 10);
	if (!(pNextQuest == NULL))
	{
#line 1006
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return TRUE;
}

static void __fastcall A2Q6PlayerJoined(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	UNIT *hPlayer;
	void *pRecord;

	ptGame = pqParam->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	QuestRecordClearBit(pRecord, 10, 9);
}

static void __fastcall A2Q6PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	GAME *ptGame = pqParam->ptGame;

	pRecord = (UnitGetPlrInfo(pqParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	QuestRecordClearBit(pRecord, 10, 9);
	if (StepTestGridBit(pRecord, 10, 0))
	{
		((A2Q6RECORD *)pQuest->pQuestRecord)->bQuest10Finished = 1;
		((A2Q6RECORD *)pQuest->pQuestRecord)->bOpenPending = 1;
	}
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) || StepTestGridBit(pRecord, pQuest->eFilter, 15))
	{
		((A2Q6RECORD *)pQuest->pQuestRecord)->bFinishedPlayerSeen = 1;
		return;
	}
	if (StepTestGridBit(pRecord, 14, 2) == 1)
	{
		pQuest->bStatus = 1;
		pQuest->bState = 2;
		return;
	}
	if (StepTestGridBit(pRecord, 14, 3) == 1)
	{
		pQuest->bStatus = 5;
		pQuest->bState = 5;
		return;
	}
	if (StepTestGridBit(pRecord, 14, 4) == 1)
	{
		pQuest->bStatus = 6;
		pQuest->bState = 5;
	}
}

void __fastcall A2Q6Init(QUEST *pQuest  )
{
	A2Q6RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A2Q6ChangedLevel;
	pQuest->pCallback[0] = A2Q6Talk;
	pQuest->pCallback[11] = A2Q6NpcMessage;
	pQuest->pCallback[10] = A2Q6PlayerLeft;
	pQuest->pCallback[2] = A2Q6Activate;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A2Q6PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A2Q6PlayerJoined;
	pQuest->pCallback[8] = A2Q6UnitKilled;
	pQuest->ptNpcTables = sgtA2Q6Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 1090
	pQuestRecord = (A2Q6RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A2Q6RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	pQuest->eFilter = 14;
	pQuest->pStatusFilter = A2Q6StatusFilter;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A2Q6Active;
	pQuest->pSequence = A2Q6Sequence;
	memset(pQuestRecord, 0, sizeof(A2Q6RECORD));
	pQuestRecord->bDurielKilled = 0;
	pQuestRecord->field_02 = 0;
	pQuestRecord->bPortalTimerPending = 0;
	pQuestRecord->dwTyraelDoorMode = 0;
	pQuestRecord->field_1c = 0;
	pQuestRecord->dwDrawnLevelId = 0;
}

void __fastcall A2Q6SendLevel(GAME *ptGame  , UNIT *hUnit )
{
	QUEST *pQuest;
	CLIENT *ptClient;
	DWORD dwLevel;
	SCMDQUESTINFO Cmd;

	pQuest = QuestsFind(ptGame, 13);
	Cmd.bCmd = 80;
	Cmd.wQuest = 13;
#line 1119
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwLevel = DungeonActGetDrawnLevel(ptGame->ptAct[1]);
	if (!dwLevel)
		Cmd.wOrder[0] = 0;
	else
	{
		Cmd.wOrder[0] = (WORD)(dwLevel - 66);
		((A2Q6RECORD *)pQuest->pQuestRecord)->dwDrawnLevelId = dwLevel;
	}
	SCmdSendQuestCommand(ptClient, &Cmd);
}

DWORD __fastcall A2Q6NextClass(QUEST *pQuest  )
{
	DWORD dwLevel;
	A2Q6RECORD *pQuestRecord;
	int nSkip;
	int i;
	int j;
	int n;

	dwLevel = DungeonActGetDrawnLevel(pQuest->ptGame->ptAct[1]);
	if (dwLevel)
	{
		pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
		nSkip = dwLevel - 66;
		if (!pQuestRecord->bClassesFilled)
		{
			j = 0;
			pQuestRecord->bClassesFilled = 1;
			i = 0;
			for (n = 0; n < 7; n++)
			{
				if (i == nSkip)
					i++;
				else if (i < 7 && j < 6)
					pQuestRecord->adwClasses[j++] = sgadwA2Q6Classes[i++];
			}
		}
		if (pQuestRecord->wClassIndex == 6)
			pQuestRecord->wClassIndex = 0;
		return pQuestRecord->adwClasses[pQuestRecord->wClassIndex++];
	}
	return 307;
}

BYTE __fastcall A2Q6IsBegun(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 13);
	if (pQuest && pQuest->bActive && pQuest->bState < 2)
		return FALSE;
	return TRUE;
}

BYTE __fastcall A2Q6IsAtStart(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 13);
	if (pQuest && pQuest->bActive && pQuest->bState == 1)
		return TRUE;
	return FALSE;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0059d800), and the line numbers of the file are 1.10's */
BYTE __fastcall A2Q6IsStarted(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 13);
	if (pQuest && pQuest->bActive && (pQuest->bState == 1 || !pQuest->bState))
		return FALSE;
	return TRUE;
}

DWORD __fastcall A2Q6GetClass(GAME *ptGame  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 13);
	if (pQuest) {
		return A2Q6NextClass(pQuest); }
	return 307;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0059d850) */
BYTE __fastcall A2Q6IsPortalFound(QUESTPARAM *pqParam)
{
	QUEST *pQuest;

	pQuest = QuestsFind(pqParam->ptGame, 13);
	if (pQuest && pQuest->bActive)
		return ((A2Q6RECORD *)pQuest->pQuestRecord)->bObjectsFound;
	return TRUE;
}

void __fastcall A2Q6OperateTiles(OBJOPERATE *pObjectParam  )
{
	UNIT *hUnit;

	for (hUnit = (UnitGetPathRoom(pObjectParam->hObject))->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
	{
		if (UnitGetType(hUnit) == UNIT_ROOMTILE)
			SUnitWarp(pObjectParam->ptGame, pObjectParam->hPlayer, hUnit);
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0059da10) */
int __fastcall A2Q6OperateStairs(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;

	pQuest = QuestsFind(pObjectParam->ptGame, 13);
	if (pQuest && pQuest->bActive == 1 && !((A2Q6RECORD *)pQuest->pQuestRecord)->bObjectsFound)
		return 0;
	if (pObjectParam->hObject && UnitGetMode(pObjectParam->hObject) == OBJMODE_OPENED)
		A2Q6OperateTiles(pObjectParam);
	return 0;
}

void __fastcall A2Q6InitRecordedObject(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A2Q6RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 13);
	if (pQuest)
	{
		pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
		pQuestRecord->bRecordedObjectPresent = 1;
		pQuestRecord->dwRecordedObjectId = UnitGetId(ptInit->hObject);
		if (!pQuest->bActive)
		{
			UnitSetMode(ptInit->hObject, 2);
			return;
		}
		if (pQuestRecord->bObjectsFound == 1)
		{
			UnitSetMode(ptInit->hObject, 2);
			return;
		}
		if (pQuestRecord->bOpenPending == 1)
			UnitSetMode(ptInit->hObject, 2);
		else
			UnitSetMode(ptInit->hObject, 0);
	}
	else
		UnitSetMode(ptInit->hObject, 2);
}

void __fastcall A2Q6InitTyraelDoor(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A2Q6RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 13);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
	pQuestRecord->bTyraelDoorPresent = 1;
	pQuestRecord->dwTyraelDoorId = UnitGetId(ptInit->hObject);
	if (!pQuest->bActive)
		UnitSetMode(ptInit->hObject, 2);
	else
		UnitSetMode(ptInit->hObject, pQuestRecord->dwTyraelDoorMode);
}

BOOL __fastcall A2Q6TestLevel(GAME *ptGame  , UNIT *hUnit )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 13);
	if (pQuest && pQuest->bActive)
		return !((A2Q6RECORD *)pQuest->pQuestRecord)->bObjectsFound;
	return FALSE;
}

void __fastcall A2Q6InitOrifice(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A2Q6RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 13);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
	pQuestRecord->bOrificePresent = 1;
	pQuestRecord->dwOrificeId = UnitGetId(ptInit->hObject);
	if (pQuestRecord->bQuest10Finished && !pQuestRecord->bPortalTimerPending && !pQuestRecord->bObjectsFound)
	{
		QuestsAddTimer(pQuest, A2Q6ObjectTimer, 1);
		pQuestRecord->bPortalTimerPending = 1;
		UnitSetMode(ptInit->hObject, 2);
		return;
	}
	if (pQuestRecord->bObjectsFound)
		UnitSetMode(ptInit->hObject, 2);
}

BYTE __fastcall A2Q6ObjectTimer(GAME *ptGame  , QUEST *pQuest )
{
	int nCount;
	A2Q6RECORD *pQuestRecord;
	UNIT *hObject;
	UNIT *hCreated;
	OBJECTSTXT *ptObjectTxt;
	int nX;
	int nY;
	GAMEROOM *hRoom;

	nCount = 0;
	pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bOpenPending == 1)
	{
		if (pQuestRecord->bRecordedObjectPresent)
		{
			hObject = SUnitFind(ptGame, UNIT_OBJECT, pQuestRecord->dwRecordedObjectId);
			if (hObject)
			{
				nCount = 1;
				if (!UnitGetMode(hObject))
				{
					if (pQuestRecord->bQuest10Finished)
						UnitSetMode(hObject, 2);
					else
					{
						UnitSetMode(hObject, 1);
						ptObjectTxt = ObjTblsGetObject(UnitGetClass(hObject));
						EventAdd(pQuest->ptGame, hObject, EVENT_MODEEND, ((DWORD)ptObjectTxt->FrameCnt[1] >> 8) + pQuest->ptGame->nFrame, 0, 0);
					}
				}
			}
		}
		if (pQuestRecord->bOrificePresent)
		{
			hObject = SUnitFind(ptGame, UNIT_OBJECT, pQuestRecord->dwOrificeId);
			if (hObject)
			{
				nX = UnitReadX(hObject) - 13;
				nY = UnitReadY(hObject) + 3;

				hRoom = RoomFindAt((UnitGetPathRoom(hObject)), nX, nY);
				if (hRoom)
				{
					hCreated = SUnitCreate(UNIT_OBJECT, 100, nX, nY, ptGame, hRoom, 1, 1, 0);
					if (hCreated)
					{
						nCount++;
						if (pQuestRecord->bQuest10Finished)
							UnitSetMode(hCreated, 2);
						else
						{
							UnitSetMode(hCreated, 1);
							DungeonRoomSetHold(UnitGetPathRoom(hObject), 1);
							DungeonRoomSetHold(hRoom, 1);
						}
					}
				}
			}
		}
		if (!nCount)
			return FALSE;
		pQuestRecord->bObjectsFound = 1;
		pQuestRecord->bOpenPending = 0;
	}
	pQuestRecord->bPortalTimerPending = 0;
	return TRUE;
}

void __fastcall A2Q6PartyDone(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 10, 0) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) != 1)
		return;
	QuestRecordSetBit(pRecord, 10, 0);
	QuestRecordSetBit(pRecord, 10, 13);
	if (PlrTradeIsTrading(ptGame, hUnit))
		return;
	QuestsRemoveItem(ptGame, hUnit, A2Q2_CODE_STAFF);
	QuestsRemoveItem(ptGame, hUnit, A2Q2_CODE_AMULET);
	QuestsRemoveItem(ptGame, hUnit, A2Q2_CODE_SHAFT);
}

int __fastcall A2Q6OperateObject(OBJOPERATE *pObjectParam  )
{
	UNIT *hTrade;
	CLIENT *ptClient;
	SCMDITEMSTATE tPacket;

	if (!QuestsFind(pObjectParam->ptGame, 13))
		return 0;
	hTrade = SUnitGetInteractUnit(pObjectParam->ptGame, pObjectParam->hPlayer);
#line 1589
	ptClient = SUnitGetClient(pObjectParam->hPlayer, D2_THIS_FILE, __LINE__);
	switch (UnitGetMode(pObjectParam->hObject))
	{
	case OBJMODE_NEUTRAL:
		if (PlayerIsBusy(pObjectParam->hPlayer) == 1)
			return 1;
		if (!ITEMSFindByType(pObjectParam->ptGame, pObjectParam->hPlayer, A2Q2_CODE_STAFF))
		{
			SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
			return 1;
		}
		SUnitSetInteract(pObjectParam->hPlayer, 2, UnitGetId(pObjectParam->hObject));
		UnitSetMode(pObjectParam->hObject, 1);
		tPacket.bCmd = 88;
		tPacket.dwUnitId = UnitGetId(pObjectParam->hObject);
		tPacket.bState = 0;
		SCmdSendUseItemState(ptClient, &tPacket);
		return 0;
	case OBJMODE_OPERATING:
		if (hTrade != pObjectParam->hObject)
			return 0;
		SUnitResetInteract(pObjectParam->hPlayer);
		UnitSetMode(pObjectParam->hObject, 2);
		return 0;
	}
	return 0;
}

void __fastcall A2Q6ObjectUsed(GAME *ptGame  , UNIT *hPlayer, UNIT *hObject)
{
	WORD wParty;
	MISSILESTXT *ptMissile;
	int nInterval;
	QUEST *pQuest;
	A2Q6RECORD *pQuestRecord;
	GAMEROOM *hRoomObject;
	GAMEROOM *hRoomPortal;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	QuestRecordSetBit(pRecord, 10, 0);
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	QuestRecordSetBit(pRecord, 10, 13);
	QuestsRemoveItem(ptGame, hPlayer, A2Q2_CODE_STAFF);
	QuestsRemoveItem(ptGame, hPlayer, A2Q2_CODE_AMULET);
	QuestsRemoveItem(ptGame, hPlayer, A2Q2_CODE_SHAFT);
	wParty = SUnitGetParty(hPlayer);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A2Q6PartyDone, NULL);
	QuestsSetAll(ptGame, 3);
	ptMissile = MissilesGetRec(MISSILE_HORADRICSTAFF);
	nInterval = (ptMissile->nRange - 75) / 20;
	pQuest = QuestsFind(ptGame, 13);
	pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
	pQuestRecord->bOpenPending = 1;
	pQuestRecord->bStaffPlaced = 1;
	if (!pQuestRecord->bPortalTimerPending)
	{
		QuestsAddTimer(pQuest, A2Q6ObjectTimer, nInterval);
		pQuestRecord->bPortalTimerPending = 1;
	}
	UnitSetMode(hObject, 1);
	hRoomObject = UnitGetPathRoom(hObject);
#line 1670
	D2ASSERT(hRoomObject);

	hRoomPortal = RoomFindAt(hRoomObject, UnitReadX(hObject) - 13, UnitReadY(hObject) + 3);
	DungeonRoomSetHold(hRoomObject, 0);
	if (hRoomPortal)
		DungeonRoomSetHold(hRoomPortal, 0);
}

BOOL __fastcall A2Q6MonsterTest(GAME *ptGame  , UNIT *hUnit )
{
	QUEST *pQuest;
	A2Q6RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 13);
	if (pQuest) {
		pQuestRecord = (A2Q6RECORD *)pQuest->pQuestRecord;
		if (pQuestRecord->bFinishedPlayerSeen)
			return TRUE;
		if (!pQuestRecord->bTownPortalOpened)
			return FALSE;
		pQuestRecord->bPlayerNear = 0;
		pQuestRecord->hTyrael = hUnit;
		SUnitForEachPlayer(ptGame, A2Q6NearPlayer, pQuestRecord);
		return !pQuestRecord->bPlayerNear; }
	return FALSE;
}

void __fastcall A2Q6NearPlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	if ((int)UnitGetProximityMetric(hUnit, ((A2Q6RECORD *)pArg)->hTyrael) < 12)
		((A2Q6RECORD *)pArg)->bPlayerNear = 1;
}

BYTE __fastcall A2Q6IsTombFound(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 13);
	if (pQuest && pQuest->bActive && pQuest->bState < 4)
		return FALSE;
	return TRUE;
}

BOOL __fastcall A2Q6PortalSpot(GAME *ptGame  , GAMECOORD *ptCoord, GAMEROOM **phRoom)
{
	QUEST *pQuest;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	void *dwRoom;

	pQuest = QuestsFind(ptGame, 13);
	if (pQuest) {
		if (((A2Q6RECORD *)pQuest->pQuestRecord)->bPortalSpotWanted != 1)
			return FALSE;
		hRoom = DungeonGetActStartRoom(ptGame->ptAct[1], LEVEL_ACT_2_TOWN, 12, &nX, &nY, 3);
		if (hRoom == NULL)
			return FALSE;
		GameRespawnRoom(ptGame, hRoom);
		dwRoom = CollisnFindSpawnPointStep(hRoom, ptCoord, 3, 48657, 7);
		if (!dwRoom)
			return FALSE;
		ptCoord->dwX = nX;
		ptCoord->dwY = nY;
		*phRoom = (GAMEROOM *)dwRoom;
		return TRUE; }
	return FALSE;
}
void __fastcall A2Q6ForceStatus(QUEST *pQuest, char bClear)
{
	QUEST *pQuest13;
	A2Q6RECORD *pQuestRecord;

	pQuest13 = QuestsFind(pQuest->ptGame, 13);
	if (pQuest13 == NULL || !pQuest13->bActive)
		return;
	pQuestRecord = (A2Q6RECORD *)pQuest13->pQuestRecord;
	if (pQuestRecord->bStaffPlaced == 1)
		return;
	if (!bClear)
	{
		if (pQuest13->ptGame->bGameType == 3)
		{
			pQuestRecord->bForcedStatus = 1;
			pQuestRecord->nForcedStatus = 8;
		}
		else
		{
			pQuestRecord->bForcedStatus = 1;
			pQuestRecord->nForcedStatus = 9;
		}
	}
	else
		pQuestRecord->bForcedStatus = 0;
}
