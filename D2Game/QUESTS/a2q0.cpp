#define D2_THIS_FILE "..\\D2Game/Quests/a2q0.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../PLAYER/PlrIntro.h"
#include "QUESTS.h"
#include "a1q4.h"
#include "a2q0.h"
#include "a2q1.h"

static QUESTNPCTABLE sgtA2IntroNpcs[3] =
{
	{ { { 199, 203, { 0, 0 }, 0 }, { 198, 190, { 0, 0 }, 0 }, { 176, 221, { 0, 0 }, 0 },
		{ 200, 230, { 0, 0 }, 0 }, { 210, 241, { 0, 0 }, 0 }, { 178, 263, { 0, 0 }, 0 },
		{ 175, 215, { 0, 0 }, 0 }, { 202, 274, { 0, 0 }, 0 }, { 177, 285, { 0, 0 }, 0 } }, 9 },
	{ { { 199, 204, { 0, 0 }, 0 }, { 198, 190, { 0, 0 }, 0 }, { 176, 221, { 0, 0 }, 0 },
		{ 200, 231, { 0, 0 }, 0 }, { 210, 242, { 0, 0 }, 0 }, { 178, 264, { 0, 0 }, 0 },
		{ 175, 215, { 0, 0 }, 0 }, { 202, 274, { 0, 0 }, 0 }, { 177, 286, { 0, 0 }, 0 } }, 9 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static QUESTNPCTABLE sgtA2Q0Npcs[3] =
{
	{ { { 201, 253, { 0, 0 }, 0 } }, 1 },
	{ { { 244, 125, { 0, 0 }, 0 } }, 1 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

void __fastcall A2Q0Met(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A2Q0Talk(QUEST *pQuest, QUESTPARAM *pqParam);
BYTE __fastcall A2Q0Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
BYTE __fastcall A2Q0IntroStatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);

void __fastcall A1Q6IntroInit(QUEST *pQuest  )
{
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[0] = A2Q0IntroTalk;
	pQuest->pCallback[11] = A2Q0IntroMet;
	pQuest->ptNpcTables = sgtA2IntroNpcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
	pQuest->bStatus = 0;
	pQuest->pQuestRecord = NULL;
	pQuest->eFilter = 41;
	pQuest->pStatusFilter = A2Q0IntroStatusFilter;
	pQuest->pActiveFilter = A2Q0IntroActive;
}

void __fastcall A2Q0IntroMet(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	int nNpcClass;
	WORD wMessage;

	nNpcClass = pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	switch (nNpcClass)
	{
	case MONSTER_ELZIX:
		if (wMessage == 204 || wMessage == 203)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case MONSTER_GEGLASH:
		if (wMessage == 231 || wMessage == 230)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case MONSTER_MESHIF:
		if (wMessage == 242 || wMessage == 241)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case MONSTER_FARA:
		if (wMessage == 264 || wMessage == 263)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case MONSTER_DROGNAN:
		if (wMessage == 286 || wMessage == 285)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case MONSTER_GREIZ:
		if (wMessage == 190)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case MONSTER_WARRIV_175:
		if (wMessage == 215)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case MONSTER_LYSANDER:
		if (wMessage == 274)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	}
}

void __fastcall A2Q0IntroTalk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	UNIT *hPlayer;
	int nNpcClass;
	int nPlayerClass;
	int nFavoured;

	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	hPlayer = pqParam->hPlayer;
	nPlayerClass = UnitGetClass(hPlayer);
	nFavoured = 7;
	switch (nNpcClass)
	{
	case MONSTER_ELZIX:
		nFavoured = 2;
		break;
	case MONSTER_GEGLASH:
		nFavoured = 4;
		break;
	case MONSTER_MESHIF:
		nFavoured = 0;
		break;
	case MONSTER_FARA:
		nFavoured = 3;
		break;
	case MONSTER_DROGNAN:
		nFavoured = 1;
		break;
	case MONSTER_WARRIV_175:
	case MONSTER_GREIZ:
	case MONSTER_LYSANDER:
		break;
	default:
		return;
	}
	if (PlrIntroTestMet(hPlayer, pqParam->ptGame, nNpcClass))
		return;
	if (nPlayerClass == nFavoured)
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 1);
	else
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 0);
}

BYTE __fastcall A2Q0IntroStatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	*pbStatus = 0;
	return FALSE;
}

BYTE __fastcall A2Q0IntroActive(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	return FALSE;
}

BYTE __fastcall A2Q0StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);

void __fastcall A2Q0Init(QUEST *pQuest  )
{
	QUESTPLAYERS *pPlayers;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->bState = 0;
	pQuest->bStatus = 0;
	pQuest->pQuestRecord = NULL;
	pQuest->pCallback[11] = A2Q0Met;
	pQuest->pCallback[0] = A2Q0Talk;
	pQuest->pCallback[10] = A2Q0PlayerLeft;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A2Q0PlayerStarted;
	pQuest->ptNpcTables = sgtA2Q0Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->eFilter = 8;
	pQuest->pStatusFilter = A2Q0StatusFilter;
	pQuest->pActiveFilter = A2Q0Active;
#line 172
	pPlayers = (QUESTPLAYERS *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(QUESTPLAYERS));
	pQuest->pQuestRecord = pPlayers;
	QuestsPlayersClear(pPlayers);
}

void __fastcall A2Q0Met(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	void *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	QUESTPLAYERS *pPlayers;

	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	if (wNpcClass == MONSTER_JERHYN)
	{
		if (wMessage != 253)
			return;
		ptGame = pqParam->ptGame;
		pRecord = PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
		QuestRecordSetBit(pRecord, 8, 0);
		QuestsSetRecordBit(pqParam->ptGame, 8, 13);
		return;
	}
	if (wNpcClass == MONSTER_DECKARDCAIN_244 && wMessage == 125)
	{
		pPlayers = (QUESTPLAYERS *)pQuest->pQuestRecord;
		QuestsPlayersAdd(pPlayers, UnitGetId(pqParam->hPlayer));
	}
}

void __fastcall A2Q0Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	int nNpcClass;
	void *pRecord;
	QUESTPLAYERS *pPlayers;

	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	if (nNpcClass == MONSTER_JERHYN)
	{
		if (!StepTestGridBit(pRecord, 8, 0))
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 0);
		return;
	}
	if (nNpcClass != MONSTER_DECKARDCAIN_244)
		return;
	pPlayers = (QUESTPLAYERS *)pQuest->pQuestRecord;
	if (StepTestGridBit(pRecord, 4, 14) != 1)
		return;
	if (QuestsPlayersFind(pPlayers, UnitGetId(pqParam->hPlayer)))
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, 244, 1);
	A1Q4RemovePlayer(pQuest->ptGame, pqParam->hPlayer);
}

BYTE __fastcall A2Q0StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	return FALSE;
}

BYTE __fastcall A2Q0Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer  , void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == MONSTER_JERHYN && !StepTestGridBit(pPlayerRecord, 8, 0))
		return TRUE;
	return FALSE;
}
