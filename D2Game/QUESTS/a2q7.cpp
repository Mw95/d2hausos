/* The statement logic of A2Q7Talk follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "..\\D2Game/Quests/a2q7.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "QUESTS.h"
#include "a2q7.h"
#include "a2q8.h"

static QUESTNPCTABLE sgtA2Q7Npcs[6] =
{
	{ { { 377, 59, { 0, 0 }, 1 } }, 1 },
	{ { { 377, 60, { 0, 0 }, 1 } }, 1 },
	{ { { 377, 61, { 0, 0 }, 1 } }, 1 },
	{ { { 377, 62, { 0, 0 }, 1 } }, 1 },
	{ { { 377, 63, { 0, 0 }, 1 } }, 1 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

void __fastcall A2Q7NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A2Q7NpcActivated(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A2Q7Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q7UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);

BYTE __fastcall A2Q7StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);

void __fastcall A2Q7Init(QUEST *pQuest  )
{
	A2Q7RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[0] = A2Q7Talk;
	pQuest->bState = 0;
	pQuest->bStatus = 0;
	pQuest->pCallback[11] = A2Q7NpcMessage;
	pQuest->pCallback[8] = A2Q7UnitKilled;
	pQuest->ptNpcTables = sgtA2Q7Npcs;
	pQuest->bCallbacksEnabled = 1;
#line 194
	pQuestRecord = (A2Q7RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A2Q7RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	pQuestRecord->field_00 = 0;
	pQuest->eFilter = 30;
	pQuest->pStatusFilter = A2Q7StatusFilter;
	pQuest->pActiveFilter = A2Q7Active;
}

void __fastcall A2Q7NpcMessage(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	WORD wMessage;
	void *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;

	if ((WORD)pqParam->dwNpcClass != 377)
		return;
	hPlayer = pqParam->hPlayer;
	wMessage = (WORD)pqParam->dwMessage;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (wMessage != 59 && wMessage != 60)
	{
		QuestRecordSetBit(pRecord, 30, 0);
		return;
	}
	QuestRecordSetBit(pRecord, 30, 13);
	pQuest->pCallback[2] = A2Q7NpcActivated;
}

void __fastcall A2Q7NpcActivated(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A2Q7RECORD *pQuestRecord;

	if ((WORD)UnitGetClass(pqParam->hEventUnit) != MONSTER_ACT2GUARD4)
		return;
	pQuestRecord = (A2Q7RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->field_00 != 1)
		return;
	pQuestRecord->field_00 = 0;
	pQuest->pCallback[2] = NULL;
}

void __fastcall A2Q7Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	QUEST *pQuest8;
	DWORD nClass;

	nClass = UnitGetClass(pqParam->hEventUnit);
	if (nClass != 377)
		return;
	if (nClass != 377)
		return;
	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	if (!StepTestGridBit(pRecord, 30, 0))
	{
		if (StepTestGridBit(pRecord, 9, 0) || StepTestGridBit(pRecord, 9, 13) || StepTestGridBit(pRecord, 9, 1) || QuestsGetRecordBit(pqParam->ptGame, 9, 13))
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, 377, SeedRoll(&pqParam->hPlayer->tSeed, 3) + 2);
			return;
		}
		pQuest8 = QuestsFind(pQuest->ptGame, 8);
		if (pQuest8 && !pQuest8->bActive)
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, 377, SeedRoll(&pqParam->hPlayer->tSeed, 3) + 2);
			return;
		}
		if (!StepTestGridBit(pRecord, 30, 13))
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, 377, SeedRoll(&pqParam->hPlayer->tSeed, 2));
			return;
		}
	}
	QuestsNpcTable(pQuest, pqParam->pTextList, 377, SeedRoll(&pqParam->hPlayer->tSeed, 3) + 2);
}

static void __fastcall A2Q7UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
}

BYTE __fastcall A2Q7StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	return FALSE;
}
