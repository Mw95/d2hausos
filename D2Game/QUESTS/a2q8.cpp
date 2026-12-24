#define D2_THIS_FILE "..\\D2Game/Quests/a2q8.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "QUESTS.h"
#include "a2q8.h"

BYTE __fastcall A2Q6IsBegun(GAME *ptGame);
BYTE __fastcall A2Q3IsDone(GAME *ptGame);

static QUESTNPCTABLE sgtA2Q8Npcs[2] =
{
	{ { { 378, 303, { 0, 0 }, 1 } }, 1 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

void __fastcall A2Q8NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A2Q8Talk(QUEST *pQuest, QUESTPARAM *pqParam);
BYTE __fastcall A2Q8Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);

BYTE __fastcall A2Q7Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	void *pRecord;
	GAME *ptGame;

	if (nNpcClass != MONSTER_ACT2GUARD4)
		return FALSE;
	ptGame = pQuest->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (!StepTestGridBit(pRecord, 30, 0) && !StepTestGridBit(pRecord, 30, 13))
		return TRUE;
	if (StepTestGridBit(pRecord, 9, 13) == 1 && !StepTestGridBit(pRecord, 30, 0))
		return TRUE;
	return FALSE;
}

void __fastcall A2Q8Init(QUEST *pQuest  )
{
	A2Q8RECORD *pRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->bState = 0;
	pQuest->bStatus = 0;
	pQuest->pCallback[11] = A2Q8NpcMessage;
	pQuest->pCallback[0] = A2Q8Talk;
	pQuest->ptNpcTables = sgtA2Q8Npcs;
	pQuest->bCallbacksEnabled = 1;
#line 150
	pRecord = (A2Q8RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A2Q8RECORD));
	pQuest->pQuestRecord = pRecord;
	pRecord->field_00 = 0;
	pRecord->field_01 = 0;
	pQuest->eFilter = 31;
	pQuest->pStatusFilter = A2Q8StatusFilter;
	pQuest->pActiveFilter = A2Q8Active;
}

void __fastcall A2Q8NpcMessage(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	UNIT *hPlayer;
	void *pRecord;
	if ((WORD)pqParam->dwNpcClass != 378 || (WORD)pqParam->dwMessage != 303)
		return;
	ptGame = pqParam->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	QuestRecordSetBit(pRecord, 31, 0);
}

void __fastcall A2Q8Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	int nNpcClass;
	void *pRecord;
	GAME *ptGame;

	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	ptGame = pQuest->ptGame;
	pRecord = (UnitGetPlrInfo(pqParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (nNpcClass != MONSTER_ACT2GUARD5)
		return;
	if (A2Q6IsBegun(pQuest->ptGame))
		return;
	if (!A2Q3IsDone(pQuest->ptGame))
		return;
	if (StepTestGridBit(pRecord, 14, 1))
		return;
	if (StepTestGridBit(pRecord, 14, 0))
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, 378, 0);
}

BYTE __fastcall A2Q8StatusFilter(QUEST *pQuest  , UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	return FALSE;
}

BYTE __fastcall A2Q8Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	void *pRecord;
	GAME *ptGame;

	if (nNpcClass != MONSTER_ACT2GUARD5)
		return FALSE;
	ptGame = pQuest->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (A2Q6IsBegun(pQuest->ptGame))
		return FALSE;
	if (!QuestsGetRecordBit(pQuest->ptGame, 11, 13))
		return FALSE;
	if (!StepTestGridBit(pRecord, 14, 1))
	{
		if (!StepTestGridBit(pRecord, 14, 0))
			return TRUE;
	}
	return FALSE;
}
