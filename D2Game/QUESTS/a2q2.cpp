/* The statement logic of the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "..\\D2Game/Quests/a2q2.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../ITEMS/Items.h"
#include "QUESTS.h"
#include "a2q1.h"
#include "a2q2.h"
#include "a2q3.h"
#include "a2q4.h"
#include "../UNIT/SUnit.h"

#define A2Q2_CODE_STAFF		544502632
#define A2Q2_CODE_BOX		544763746
#define A2Q2_CODE_SCROLL	540111476
#define A2Q2_CODE_AMULET	544237942
#define A2Q2_CODE_SHAFT		543585133

static QUESTNPCTABLE sgtA2Q2Npcs[11] =
{
	{ { { 244, 335, { 0, 0 }, 0 } }, 1 },
	{ { { 244, 336, { 0, 0 }, 0 } }, 1 },
	{ { { 244, 337, { 0, 0 }, 0 } }, 1 },
	{ { { 244, 338, { 0, 0 }, 0 } }, 1 },
	{ { { 244, 339, { 0, 0 }, 0 } }, 1 },
	{ { { 244, 339, { 0, 0 }, 2 } }, 1 },
	{ { { 244, 335, { 0, 0 }, 2 } }, 1 },
	{ { { 244, 336, { 0, 0 }, 2 } }, 1 },
	{ { { 244, 337, { 0, 0 }, 2 } }, 1 },
	{ { { 244, 338, { 0, 0 }, 2 } }, 1 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

void __fastcall A2Q2NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A2Q2Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q2UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A2Q2ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A2Q2ItemAcquired(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A2Q2NeedsStatus(GAME *ptGame, UNIT *hUnit);
void __fastcall A2Q2ItemDropped(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A2Q2PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q2PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);

#undef D2_THIS_FILE
#define D2_THIS_FILE "..\\D2Game/Quests/a2q4.cpp"
void __fastcall A2Q4StaffMade(GAME *ptGame  , UNIT *hUnit )
{
	QUEST *pQuest;
	A2Q2RECORD *pStaffRecord;
	void *pRecord;
	A2Q4RECORD *pQuestRecord;
	UNIT *hObject;

	pQuest = QuestsFind(ptGame, 9);
	if (pQuest)
	{
		pStaffRecord = (A2Q2RECORD *)pQuest->pQuestRecord;
		pStaffRecord->bStaffMade = 1;
		pStaffRecord->dwStaffMakerId = UnitGetId(hUnit);
		pStaffRecord->nShaftCount--;
		pStaffRecord->nAmuletCount--;
		pStaffRecord->nStaffCount++;
	}
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	QuestsSendPlayerRecord(ptGame, hUnit);
	QuestRecordSetBit(pRecord, 10, 11);
	pQuest = QuestsFind(ptGame, 11);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (pQuest->bActive)
	{
		if (!pQuest->bState)
		{
#line 959
			QuestsSetState(pQuest, 1, D2_THIS_FILE, __LINE__);
		}
		if (pQuest->bStatus)
			return;
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A2Q4SendStatus, TRUE);
		return;
	}
	pQuestRecord->bBlockerMode2Set = 1;
	if (!pQuestRecord->wBlockerMode)
		pQuestRecord->bBlockerMode0To2 = 1;
	pQuestRecord->wBlockerMode = 2;
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q4UpdatePlayer);
	if (pQuestRecord->bBlockerCreated != 1)
		return;
	hObject = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->dwBlockerId);
	if (hObject == NULL)
		return;
	UnitSetMode(hObject, 2);
	UnitClearCollision(hObject);
}

BYTE __fastcall A2Q2StatusFilter(QUEST *pQuest  , UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	UNIT *hScroll;
	UNIT *hShaft;
	UNIT *hBox;
	UNIT *hAmulet;
	UNIT *hStaff;
	DWORD dwBit3;
	A2Q2RECORD *pQuestRecord;

	if (!StepTestGridBit(pPlayerRecord, 7, 0))
	{
		*pbStatus = 0;
		return TRUE;
	}
	if (!StepTestGridBit(pPlayerRecord, 10, 0) && !StepTestGridBit(pPlayerRecord, 10, 1))
	{
	*pbStatus = 0;
	hScroll = ITEMSFindByType(pQuest->ptGame, hPlayer, A2Q2_CODE_SCROLL);
	hShaft = ITEMSFindByType(pQuest->ptGame, hPlayer, A2Q2_CODE_SHAFT);
	hBox = ITEMSFindByType(pQuest->ptGame, hPlayer, A2Q2_CODE_BOX);
	hAmulet = ITEMSFindByType(pQuest->ptGame, hPlayer, A2Q2_CODE_AMULET);
	hStaff = ITEMSFindByType(pQuest->ptGame, hPlayer, A2Q2_CODE_STAFF);
	dwBit3 = StepTestGridBit(pPlayerRecord, 10, 3);
	if (hShaft && hBox && hAmulet)
	{
		if (StepTestGridBit(pPlayerRecord, 10, 6))
		{
			*pbStatus = 3;
			return TRUE;
		}
		if (dwBit3)
			*pbStatus = 2;
		else
			*pbStatus = 4;
		return TRUE;
	}
	if (hStaff)
	{
		if (StepTestGridBit(pPlayerRecord, 10, 10))
			*pbStatus = 5;
		else
			*pbStatus = 6;
		return TRUE;
	}
	if (hScroll && !StepTestGridBit(pPlayerRecord, 10, 3))
	{
		*pbStatus = 1;
		return TRUE;
	}
	pQuestRecord = (A2Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bCubeDropped && !pQuestRecord->nCubeCount || !pQuestRecord->nAmuletCount && A2Q3IsObjectOperated(pQuest) || pQuestRecord->bShaftDropped && !pQuestRecord->nShaftCount)
		*pbStatus = 9;
	if (dwBit3)
	{
		*pbStatus = 2;
		return TRUE;
	}
	if (hAmulet || hShaft || hBox)
		*pbStatus = 4;
	}
	else
	{
		if (!StepTestGridBit(pPlayerRecord, 14, 0))
		{
			if (StepTestGridBit(pPlayerRecord, 10, 10))
				*pbStatus = 5;
			else
				*pbStatus = 6;
			return TRUE;
		}
		if (StepTestGridBit(pPlayerRecord, 10, 13))
			*pbStatus = 13;
		else
			*pbStatus = 11;
	}
	return TRUE;
}

#undef D2_THIS_FILE
#define D2_THIS_FILE "..\\D2Game/Quests/a2q2.cpp"

void __fastcall A2Q2Init(QUEST *pQuest  )
{
	A2Q2RECORD *pRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->ptNpcTables = sgtA2Q2Npcs;
	pQuest->bCallbacksEnabled = 1;
#line 1005
	pRecord = (A2Q2RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A2Q2RECORD));
	pQuest->pQuestRecord = pRecord;
	pQuest->eFilter = 10;
	pQuest->pStatusFilter = A2Q2StatusFilter;
	pQuest->bDoneStateMin = 0;
	pQuest->pActiveFilter = A2Q2Active;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A2Q2ChangedLevel;
	pQuest->pCallback[0] = A2Q2Talk;
	pQuest->pCallback[11] = A2Q2NpcMessage;
	pQuest->pCallback[10] = A2Q2PlayerLeft;
	pQuest->pCallback[4] = A2Q2ItemAcquired;
	pQuest->pCallback[5] = A2Q2ItemDropped;
	pQuest->pCallback[8] = A2Q2UnitKilled;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A2Q2PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A2Q2PlayerJoined;
	pQuest->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM] = A2Q2PlayerDropped;
	memset(pRecord, 0, sizeof(A2Q2RECORD));
	pQuest->bStatus = 13;
}

void __fastcall A2Q2NpcMessage(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	void *pRecord;

	UNIT *hPlayerX;
	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	ptGame = pqParam->ptGame;
	hPlayerX = pqParam->hPlayer;
	pRecord
		= PlayerReadQuestRecord(ptGame, hPlayerX);
	if (wNpcClass != MONSTER_DECKARDCAIN_244)
		return;
	switch (wMessage)
	{
	case 335:
		QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_SCROLL);
		QuestRecordSetBit(pRecord, 10, 3);
		break;
	case 336:
		pQuest->bStatusFlags = 0;
		QuestRecordSetBit(pRecord, 10, 4);
		QuestRecordSetBit(pRecord, 10, 3);
		break;
	case 337:
		pQuest->bStatusFlags = 0;
		QuestRecordSetBit(pRecord, 10, 5);
		QuestRecordSetBit(pRecord, 10, 3);
		break;
	case 338:
		pQuest->bStatusFlags = 0;
		QuestRecordSetBit(pRecord, 10, 6);
		QuestRecordSetBit(pRecord, 10, 3);
		break;
	case 339:
		QuestRecordClearBit(pRecord, 10, 1);
		QuestRecordSetBit(pRecord, 10, 3);
		QuestsPlayersAdd(&pQuest->tPlayers, UnitGetId(pqParam->hPlayer));
		QuestRecordSetBit(pRecord, 10, 10);
		QuestRecordSetBit(pRecord, 10, 4);
		QuestRecordSetBit(pRecord, 10, 6);
		QuestRecordSetBit(pRecord, 10, 5);
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		break;
	}
}

void __fastcall A2Q2Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	void *pRecord;
	DWORD dwBit13;
	DWORD dwDone;
	BYTE bItem;
	DWORD dwClass;

	ptGame = pqParam->ptGame;
	pRecord
		= PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
	dwBit13 = StepTestGridBit(pRecord, 10, 13);
	dwDone = StepTestGridBit(pRecord, 10, 0);
	dwClass = UnitGetClass(pqParam->hEventUnit);
	if (dwClass != 244)
		return;
	if (StepTestGridBit(pRecord, 10, 1))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, dwClass, 4);
		return;
	}
	if (A2Q2ItemState(pQuest, pqParam->hPlayer, &bItem) && bItem != 255)
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, dwClass, bItem);
		return;
	}
	if (QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, dwClass, 5);
		return;
	}
	if (dwDone == 1 && (!dwBit13 || dwBit13 == 1))
		return;
	if (bItem > 9 && StepTestGridBit(pRecord, 10, 3))
		bItem = 6;
	if (bItem > 9)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, dwClass, bItem);
}

void __fastcall A2Q2ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	if (pqParam->dwLevelOld == 40)
		QuestsPlayerLeft(pQuest, pqParam);
}

static void __fastcall A2Q2PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QuestsPlayerDone(pQuest, pqParam);
}

static void A2Q2PieceAcquired(QUEST *pQuest, QUESTPARAM *pqParam, DWORD dwBit3)
{
	GAME *ptQuestGame;
	UNIT *hPlayer;

	if (!dwBit3)
	{
		pQuest->bStatus = 6;
		hPlayer = pqParam->hPlayer;
		ptQuestGame = pQuest->ptGame;
		if (A2Q2NeedsStatus(ptQuestGame, hPlayer))
			QuestsSendStatus(ptQuestGame, hPlayer, 9);
	}
	else
	{
		pQuest->bStatus = 2;
		hPlayer = pqParam->hPlayer;
		ptQuestGame = pQuest->ptGame;
		if (A2Q2NeedsStatus(ptQuestGame, hPlayer))
			QuestsSendStatus(ptQuestGame, hPlayer, 9);
	}
}

BYTE __fastcall A2Q1IsDone(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 8);
	if (pQuest && pQuest->bActive)
	{
		if (pQuest->bState == 5)
			return TRUE;
		return FALSE;
	}
	return TRUE;
}

void __fastcall A2Q2ItemAcquired(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	ITEMSTXT *ptItemStats;
	GAME *ptGame;
	DWORD dwBit3;
	GAME *ptQuestGame;
	UNIT *hPlayer;

	ptItemStats = ItemTblsGetItemStats(UnitGetClass(pqParam->hEventUnit));
	ptGame = pqParam->ptGame;
	dwBit3 = StepTestGridBit(PlayerReadQuestRecord(ptGame, pqParam->hPlayer), 10, 3);
	pQuest->bStatusFlags = 0;
	if (pQuest->bAct == DrlgGetActNum(DungeonRoomGetLevelId(UnitGetPathRoom(pqParam->hPlayer))))
		A2Q2NeedsStatus(pqParam->ptGame, pqParam->hPlayer);
	if (ptItemStats->code == A2Q2_CODE_SCROLL && !dwBit3)
	{
		pQuest->bStatus = 1;
		hPlayer = pqParam->hPlayer;
		ptQuestGame = pQuest->ptGame;
		if (A2Q2NeedsStatus(ptQuestGame, hPlayer))
			QuestsSendStatus(ptQuestGame, hPlayer, 9);
	}
	else if (ptItemStats->code == A2Q2_CODE_AMULET)
	{
		if (dwBit3)
		{
			pQuest->bStatus = 2;
			hPlayer = pqParam->hPlayer;
			ptQuestGame = pQuest->ptGame;
			if (A2Q2NeedsStatus(ptQuestGame, hPlayer))
				QuestsSendStatus(ptQuestGame, hPlayer, 9);
		}
		else
		{
			pQuest->bStatus = 6;
			hPlayer = pqParam->hPlayer;
			ptQuestGame = pQuest->ptGame;
			if (A2Q2NeedsStatus(ptQuestGame, hPlayer))
				QuestsSendStatus(ptQuestGame, hPlayer, 9);
		}
	}
	else if (ptItemStats->code == A2Q2_CODE_BOX)
		A2Q2PieceAcquired(pQuest, pqParam, dwBit3);
	else if (ptItemStats->code == A2Q2_CODE_SHAFT)
		A2Q2PieceAcquired(pQuest, pqParam, dwBit3);
}

BOOL __fastcall A2Q2NeedsStatus(GAME *ptGame  , UNIT *hUnit )
{
	PLRINFO *ptInfo;
	QUESTBITARRAY *pRecord;

	ptInfo = UnitGetPlrInfo(hUnit);
	pRecord = ptInfo->apQuestRecords[ptGame->bDifficultyLevel];
	if ((StepTestGridBit(pRecord, 10, 0) || StepTestGridBit(pRecord, 10, 15)) && !StepTestGridBit(pRecord, 10, 13) && !StepTestGridBit(pRecord, 10, 14))
		return FALSE;
	return TRUE;
}

void __fastcall A2Q2ItemDropped(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	ITEMSTXT *ptItemStats;
	GAME *ptGame;
	void *pRecord;
	UNIT *hPlayer;

	ptItemStats = ItemTblsGetItemStats(UnitGetClass(pqParam->hEventUnit));
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord
		= PlayerReadQuestRecord(ptGame, hPlayer);
	if (ptItemStats->code == A2Q2_CODE_AMULET && StepTestGridBit(pRecord, 10, 4))
		QuestRecordClearBit(pRecord, 10, 4);
	if (ptItemStats->code == A2Q2_CODE_BOX && StepTestGridBit(pRecord, 10, 6))
		QuestRecordClearBit(pRecord, 10, 6);
	if (ptItemStats->code == A2Q2_CODE_SHAFT && StepTestGridBit(pRecord, 10, 5))
		QuestRecordClearBit(pRecord, 10, 5);
}

void __fastcall A2Q2PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	void *pRecord;
	UNIT *hShaft;
	UNIT *hBox;
	UNIT *hAmulet;
	UNIT *hStaff;
	A2Q2RECORD *pQuestRecord;
	QUEST *pQuest13;

	ptGame = pqParam->ptGame;
	pRecord
		= PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
	hShaft = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_SHAFT);
	hBox = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_BOX);
	hAmulet = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_AMULET);
	hStaff = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_STAFF);
	pQuestRecord = (A2Q2RECORD *)pQuest->pQuestRecord;
	if (hShaft)
		pQuestRecord->nShaftCount++;
	if (hAmulet)
		pQuestRecord->nAmuletCount++;
	if (hBox)
		pQuestRecord->nCubeCount++;
	if (hStaff)
		pQuestRecord->nStaffCount++;
	if (StepTestGridBit(pRecord, 10, 0))
		return;
	pQuest13 = QuestsFind(pqParam->ptGame, 13);
	if (pQuest13 == NULL)
		return;
	if (!pQuest13->bActive)
		return;
	if (((A2Q6RECORD *)pQuest13->pQuestRecord)->bObjectsFound)
		return;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_STAFF))
		return;
	if (hShaft && hBox && hAmulet)
		return;
	if (hShaft == NULL)
		QuestRecordClearBit(pRecord, 10, 5);
	if (hBox == NULL)
		QuestRecordClearBit(pRecord, 10, 6);
	if (hAmulet == NULL)
		QuestRecordClearBit(pRecord, 10, 4);
}

static void __fastcall A2Q2UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
}
