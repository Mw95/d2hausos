#include "../D2game.h"
#define D2_THIS_FILE "..\\D2Game/Quests/a2q4.cpp"
#include "D2Macros.h"
#include "../AI/AiTatics.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "QUESTS.h"
#include "a2q4.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../SKILLS/Skills.h"

#include "../AI/AiUtil.h"
#include "../MONSTER/MonsterSpawn.h"

BYTE __fastcall A2Q6IsBegun(GAME *ptGame);
BYTE __fastcall A2Q6IsAtStart(GAME *ptGame);
BYTE __fastcall A2Q6IsTombFound(GAME *ptGame);

#define A2Q2_CODE_STAFF		544502632
#define A2Q2_CODE_BOX		544763746
#define A2Q2_CODE_SCROLL	540111476
#define A2Q2_CODE_AMULET	544237942
#define A2Q2_CODE_SHAFT		543585133

BYTE __fastcall A2Q1IsDone(GAME *ptGame);
BYTE __fastcall A2Q6IsBegun(GAME *ptGame);

static QUESTNPCTABLE sgtA2Q4Npcs[12] =
{
	{ { { 177, 373, { 0, 0 }, 1 } }, 1 },
	{ { { 177, 373, { 0, 0 }, 2 }, { 201, 377, { 0, 0 }, 1 } }, 2 },
	{ { { 176, 380, { 0, 0 }, 2 }, { 175, 381, { 0, 0 }, 2 }, { 198, 375, { 0, 0 }, 2 },
		{ 199, 376, { 0, 0 }, 2 }, { 177, 383, { 0, 0 }, 2 }, { 202, 382, { 0, 0 }, 2 },
		{ 244, 378, { 0, 0 }, 2 }, { 201, 377, { 0, 0 }, 2 }, { 210, 384, { 0, 0 }, 2 },
		{ 200, 379, { 0, 0 }, 2 }, { 178, 374, { 0, 0 }, 2 } }, 11 },
	{ { { 176, 393, { 0, 0 }, 2 }, { 175, 394, { 0, 0 }, 2 }, { 198, 387, { 0, 0 }, 2 },
		{ 199, 385, { 0, 0 }, 2 }, { 177, 388, { 0, 0 }, 2 }, { 201, 386, { 0, 0 }, 2 },
		{ 202, 389, { 0, 0 }, 2 }, { 244, 395, { 0, 0 }, 2 }, { 210, 392, { 0, 0 }, 2 },
		{ 200, 391, { 0, 0 }, 2 }, { 178, 390, { 0, 0 }, 2 } }, 11 },
	{ { { 176, 406, { 0, 0 }, 1 }, { 175, 403, { 0, 0 }, 1 }, { 198, 397, { 0, 0 }, 1 },
		{ 199, 400, { 0, 0 }, 1 }, { 201, 398, { 0, 0 }, 1 }, { 177, 399, { 0, 0 }, 1 },
		{ 202, 405, { 0, 0 }, 1 }, { 244, 407, { 0, 0 }, 1 }, { 210, 402, { 0, 0 }, 1 },
		{ 200, 401, { 0, 0 }, 1 }, { 178, 404, { 0, 0 }, 1 } }, 11 },
	{ { { 175, 403, { 0, 0 }, 2 }, { 198, 397, { 0, 0 }, 2 }, { 199, 400, { 0, 0 }, 2 },
		{ 201, 398, { 0, 0 }, 2 }, { 177, 399, { 0, 0 }, 2 }, { 202, 405, { 0, 0 }, 2 },
		{ 244, 407, { 0, 0 }, 2 }, { 210, 402, { 0, 0 }, 2 }, { 200, 401, { 0, 0 }, 2 },
		{ 178, 404, { 0, 0 }, 2 } }, 10 },
	{ { { 331, 185, { 0, 0 }, 1 } }, 1 },
	{ { { 331, 186, { 0, 0 }, 1 } }, 1 },
	{ { { 331, 187, { 0, 0 }, 1 } }, 1 },
	{ { { 331, 188, { 0, 0 }, 1 } }, 1 },
	{ { { 331, 189, { 0, 0 }, 1 } }, 1 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA2Q4NpcTable[8] = { -1, 0, 1, 2, 3, 4, 0, 0 };

BOOL __fastcall A2Q4SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A2Q4UpdatePlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall A2Q4PartyCredit(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A2Q4Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
static void __fastcall A2Q4Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q4NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q4Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q4ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q4SpawnMonster(QUEST *pQuest, UNIT *hObject, GAMEROOM *hRoom, GAMECOORD *ptCoord);
static BYTE __fastcall A2Q4Sequence(QUEST *pQuestInfo);
static void __fastcall A2Q4PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A2Q4FindNear(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A2Q4FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A2Q4CreditInLevel(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A2Q4ReturnFalse(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A2Q4PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);

BYTE __fastcall A2Q4Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	A2Q4RECORD *pQuestRecord;

	if (StepTestGridBit(pPlayerRecord, 12, 0) == 1)
		return FALSE;
	if (nNpcClass == MONSTER_KAELAN)
	{
		if (StepTestGridBit(pPlayerRecord, 12, 1) == 1)
			return FALSE;
		pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
		switch (pQuestRecord->wBlockerMode)
		{
		case 0:
			if (!StepTestGridBit(pPlayerRecord, 12, 7))
				return TRUE;
			break;
		case 2:
			if (pQuestRecord->bBlockerMode0To2 && !StepTestGridBit(pPlayerRecord, 12, 8))
				return TRUE;
			break;
		}
		return FALSE;
	}
	if (nNpcClass == MONSTER_DROGNAN)
	{
		if (pQuest->bState == 1 && !StepTestGridBit(pPlayerRecord, 12, 1) && !StepTestGridBit(pPlayerRecord, 12, 0))
			return TRUE;
	}
	else if (nNpcClass == MONSTER_JERHYN)
	{
		if (pQuest->bState == 2 && !StepTestGridBit(pPlayerRecord, 12, 1) && !StepTestGridBit(pPlayerRecord, 12, 0))
			return TRUE;
	}
	return FALSE;
}

static void __fastcall A2Q4PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QuestsPlayerDone(pQuest, pqParam);
}

BOOL __fastcall A2Q4SendStatus(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 12, 0) || StepTestGridBit(pRecord, 12, 15)) && !StepTestGridBit(pRecord, 12, 13) && !StepTestGridBit(pRecord, 12, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 11);
	return FALSE;
}

BOOL __fastcall A2Q4UpdatePlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	QUEST *pQuest;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 12, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 12, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 11);
	if (pQuest == NULL)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 12, 2);
		return FALSE;
	}
	if (pQuest->bState == 3)
	{
		QuestRecordSetBit(pRecord, 12, 3);
		return FALSE;
	}
	if (pQuest->bState == 4)
	{
		if (pQuest->bStatus == 2 || pQuest->bStatus == 3)
			QuestRecordSetBit(pRecord, 12, 4);
		else if (pQuest->bStatus == 4)
			QuestRecordSetBit(pRecord, 12, 5);
	}
	return FALSE;
}

BOOL __fastcall A2Q4ObjectOpen(GAME *ptGame  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 11);
	if (pQuest && ((A2Q4RECORD *)pQuest->pQuestRecord)->wBlockerMode == 2)
		return TRUE;
	return FALSE;
}

void __fastcall A2Q4PartyCredit(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevel;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 12, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 12, 1) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	dwLevel = DungeonRoomGetLevelId(hRoom);
	if (!dwLevel)
		return;
	if (DrlgGetActNum(dwLevel) != 1)
		return;
	QuestRecordSetBit(pRecord, 12, 13);
	QuestRecordSetBit(pRecord, 12, 1);
	QuestRecordSetBit(pRecord, 12, 0);
	QuestRecordClearMidBits(pRecord, 12);
	QuestRecordSetBit(pRecord, 12, 8);
	QuestRecordSetBit(pRecord, 12, 7);
}

static void __fastcall A2Q4Activate(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A2Q4RECORD *pRecord;

	if ((WORD)UnitGetClass(pqParam->hEventUnit) != MONSTER_DROGNAN)
		return;
	pRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (pRecord->bStatus2Pending != 1)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A2Q4SendStatus, TRUE);
	pRecord->bStatus2Pending = 0;
	pQuest->pCallback[2] = NULL;
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q4UpdatePlayer);
}

static void __fastcall A2Q4NpcMessage(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	WORD wNpcClass;
	WORD wMessage;
	A2Q4RECORD *pQuestRecord;
	GAME *ptGame;
	void *pRecord;
	GAMECOORD tCoord;
	GAMEROOM *hRoom;
	UNIT *hObject;
	UNIT *hPlayer;

	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	if (pQuest == NULL)
		return;
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	ptGame = pqParam->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord
		= PlayerReadQuestRecord(ptGame, hPlayer);
	if (wNpcClass == MONSTER_KAELAN)
	{
		switch (wMessage)
		{
		case 186:
			QuestRecordSetBit(pRecord, 12, 7);
			break;
		case 187:
		case 188:
		case 189:
			QuestRecordSetBit(pRecord, 12, 8);
			break;
		}
		return;
	}
	if (wMessage == 406 || wMessage == 403 || wMessage == 397 || wMessage == 400 || wMessage == 398 || wMessage == 399 || wMessage == 405 || wMessage == 407 || wMessage == 402 || wMessage == 401 || wMessage == 404)
	{
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		if (StepTestGridBit(pRecord, 12, 1))
		{
			QuestRecordClearBit(pRecord, 12, 1);
			QuestsPlayersAdd(&pQuest->tPlayers, UnitGetId(pqParam->hPlayer));
		}
	}
	if (wMessage == 396)
	{
		if (pQuest->bActive && pQuest->bStatus < 5)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 5, NULL, A2Q4SendStatus, FALSE);
		}
		if (!pQuestRecord->bPortalToLevel46Opened && UnitGetPathRoom(pqParam->hPlayer) == pQuestRecord->hTomeRoom)
		{
			hRoom = NULL;
			UnitGetPosition(pqParam->hPlayer, &tCoord);
			QuestsFindSpot(pQuestRecord->hTomeRoom, &tCoord, 2, 48657, &hRoom, 8);
			if (hRoom && SkillsOpenPortal(pQuest->ptGame, pqParam->hPlayer, hRoom, tCoord.dwX, tCoord.dwY, LEVEL_ACT_2_VALLEY_OF_THE_KINGS, 0, 60, 0))
			{
				pQuestRecord->bPortalToLevel46Opened = 1;
				QuestsSetRecordBit(pqParam->ptGame, pQuest->eFilter, 13);
			}
		}
	}
	if (wNpcClass == MONSTER_DROGNAN)
	{
		if (wMessage != 373)
			return;
#line 466
		QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
		pQuestRecord->bStatus2Pending = 1;
		pQuestRecord->bBlockerMode2Set = 1;
		if (!pQuestRecord->wBlockerMode)
			pQuestRecord->bBlockerMode0To2 = 1;
		pQuestRecord->wBlockerMode = 2;
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q4UpdatePlayer);
		if (pQuestRecord->bBlockerCreated == 1)
		{
			hObject = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->dwBlockerId);
			if (hObject)
			{
				UnitSetMode(hObject, 2);
				UnitClearCollision(hObject);
			}
		}
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	if (wNpcClass == MONSTER_JERHYN && wMessage == 377)
	{
#line 474
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 3, NULL, A2Q4SendStatus, TRUE);
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q4UpdatePlayer);
	}
}

static void __fastcall A2Q4Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	void *pRecord;
	int nNpcClass;
	D2SEED *ptSeed;
	int nTable;

	ptGame = pqParam->ptGame;
	pRecord
		= PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	if (nNpcClass == MONSTER_KAELAN)
	{
		ptSeed = QuestsGetSeed(pQuest->ptGame);
		if (((A2Q4RECORD *)pQuest->pQuestRecord)->bBlockerMode2Set)
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, SeedRoll(ptSeed, 3) + 8);
		else
			QuestsNpcTable(pQuest, pqParam->pTextList, 331, 7);
		return;
	}
	if (StepTestGridBit(pRecord, 12, 1))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
		return;
	}
	if (QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
		return;
	}
	if (!pQuest->bState)
		return;
	if (!pQuest->bActive)
		return;
	if (StepTestGridBit(pRecord, 12, 0) == 1)
		return;
	if (pQuest->bState >= 5 && !StepTestGridBit(pRecord, 12, 13))
		return;
	nTable = sgnA2Q4NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 12)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static __inline THREATNODE **A2Q4ReadThreats(UNIT *hUnit)
{
	if (UnitGetType(hUnit) == UNIT_MONSTER && hUnit->uTypeData.ptMonsterData != NULL)
		return hUnit->uTypeData.ptMonsterData->pptThreats;
	return NULL;
}

static void __fastcall A2Q4ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	BYTE fState;
	A2Q4RECORD *pQuestRecord;
	UNIT *hMonster;
	UNIT *hObject;
	GAMECOORD tCoord;
	void *pRecord;
	int nLevel;
	int nOldLevel;

	nLevel = pqParam->dwLevelNew;
	nOldLevel = pqParam->dwLevelOld;
	if (nLevel == 74)
	{
		fState = FALSE;
		if (pQuest->bState < 4)
		{
			fState = TRUE;
#line 663
			QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
		}
		if (pQuest->bStatus < 4)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 4, NULL, A2Q4SendStatus, TRUE);
		}
		else if (!fState)
			return;
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q4UpdatePlayer);
		return;
	}
	if (nLevel == 50)
	{
		QuestRecordSetBit(PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer), 12, 8);
		QuestRecordSetBit(PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer), 12, 7);
	}
	if (nOldLevel != 40)
		return;
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bFirstJerhynOut == 1)
	{
		hMonster = SUnitFind(pQuest->ptGame, UNIT_MONSTER, pQuestRecord->dwFirstJerhynId);
		if (hMonster == NULL)
			pQuestRecord->bFirstJerhynOut = 0;
		else if (MonsterAIHasThreats(UnitGetType(hMonster) == UNIT_MONSTER && hMonster->uTypeData.ptMonsterData != NULL ? hMonster->uTypeData.ptMonsterData->pptThreats : NULL))
			MonsterAIClearThreats(pQuest->ptGame, hMonster, NULL);
		else
		{
			GameUnitGone(hMonster, pQuest->ptGame);
			pQuestRecord->bFirstJerhynOut = 0;
		}
	}
	if (!pQuestRecord->bJerhynSpawned && pQuestRecord->bBlockerCreated)
	{
		hObject = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->dwBlockerId);
		if (hObject)
		{
			UnitGetPosition(hObject, &tCoord);
			A2Q4SpawnMonster(pQuest, hObject, UnitGetPathRoom(hObject), &tCoord);
		}
	}
	QuestsPlayerLeft(pQuest, pqParam);
	{ UNIT *hPlayer = pqParam->hPlayer; GAME *ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer); }
	if (StepTestGridBit(pRecord, 12, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 12, 1) == 1)
		return;
	if (pQuest->bState != 3)
		return;
#line 734
	QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q4UpdatePlayer);
}

static void __fastcall A2Q4SpawnMonster(QUEST *pQuest  , UNIT *hObject , GAMEROOM *hRoom, GAMECOORD *ptCoord)
{
	A2Q4RECORD *pQuestRecord;
	UNIT *hMonster;
	GAMEROOM *hSpotRoom;

	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bFirstJerhynOut == 1)
	{
		hMonster = SUnitFind(pQuest->ptGame, UNIT_MONSTER, pQuestRecord->dwFirstJerhynId);
		if (hMonster)
		{
			if (MonsterAIHasThreats(A2Q4ReadThreats(hMonster)))
			{
				MonsterAIClearThreats(pQuest->ptGame, hMonster, NULL);
				return;
			}
			GameUnitGone(hMonster, pQuest->ptGame);
			pQuestRecord->bFirstJerhynOut = 0;
		}
	}
	if (pQuestRecord->bJerhynSpawned == 1)
		return;
	if (A2Q6IsBegun(pQuest->ptGame))
		ptCoord->dwX += 15;
	else
		ptCoord->dwX -= 10;
	ptCoord->dwY -= 3;
	hSpotRoom = RoomFindAt(hRoom, ptCoord->dwX, ptCoord->dwY);
	QuestsFindSpot(hRoom, ptCoord, 3, 256, &hSpotRoom, 9);
	hMonster = MonsterSpawn(pQuest->ptGame, hSpotRoom, ptCoord->dwX, ptCoord->dwY, 201, 1, -1, 0);
	if (hMonster == NULL)
	{
		hMonster = MonsterSpawn(pQuest->ptGame, hSpotRoom, ptCoord->dwX, ptCoord->dwY, 201, 1, 2, 0);
		if (hMonster == NULL)
			return;
	}
	hMonster->dwFlags0 |= 50331648;
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	pQuestRecord->bJerhynSpawned = 1;
	if (pQuestRecord->bJerhynSpawnSpotSet)
		return;
	pQuestRecord->bJerhynSpawnSpotSet = 1;
	pQuestRecord->nJerhynSpawnX = ptCoord->dwX;
	pQuestRecord->nJerhynSpawnY = ptCoord->dwY;
}

static void A2Q4NextSequence(QUEST *pQuestInfo)
{
	QUEST *pNextQuest;

	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest == NULL)
		return;
#line 846
	D2ASSERTCODE(pQuestInfo->pSequence);
	pNextQuest->pSequence(pNextQuest);
}

static BYTE __fastcall A2Q4Sequence(QUEST *pQuestInfo  )
{
	if (!pQuestInfo->bState && pQuestInfo->bActive == 1)
	{
#line 858
		QuestsSetState(pQuestInfo, 1, D2_THIS_FILE, __LINE__);
		A2Q4NextSequence(pQuestInfo);
	}
	return TRUE;
}

static void __fastcall A2Q4PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	void *pRecord;
	A2Q4RECORD *pQuestRecord;

	ptGame = pqParam->ptGame;
	pRecord
		= PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (StepTestGridBit(pRecord, 11, 0))
	{
		pQuestRecord->bBlockerMode2Set = 1;
		pQuestRecord->wBlockerMode = 2;
	}
	if (StepTestGridBit(pRecord, 12, 0) == 1 || StepTestGridBit(pRecord, 12, 1) == 1)
	{
		QuestsSetRecordBit(pQuest->ptGame, 12, 13);
		pQuestRecord->bBlockerMode2Set = 1;
		pQuestRecord->wBlockerMode = 2;
		return;
	}
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_STAFF))
	{
		pQuest->bStatus = 1;
		pQuest->bState = 1;
	}
	if (StepTestGridBit(pRecord, 12, 5) == 1)
	{
		pQuest->bStatus = 4;
		pQuest->bState = 4;
		pQuestRecord->bBlockerMode2Set = 1;
		pQuestRecord->wBlockerMode = 2;
	}
	else if (StepTestGridBit(pRecord, 12, 4) == 1)
	{
		pQuest->bStatus = 3;
		pQuest->bState = 4;
		pQuestRecord->bBlockerMode2Set = 1;
		pQuestRecord->wBlockerMode = 2;
	}
	else if (StepTestGridBit(pRecord, 12, 3) == 1)
	{
		pQuest->bStatus = 3;
		pQuest->bState = 3;
		pQuestRecord->bBlockerMode2Set = 1;
		pQuestRecord->wBlockerMode = 2;
	}
	else if (StepTestGridBit(pRecord, 12, 2) == 1)
	{
		pQuest->bStatus = 2;
		pQuest->bState = 2;
		pQuestRecord->bBlockerMode2Set = 1;
		pQuestRecord->wBlockerMode = 2;
	}
	if (StepTestGridBit(pRecord, 10, 0) == 1)
	{
		pQuestRecord->bBlockerMode2Set = 1;
		pQuestRecord->wBlockerMode = 2;
	}
}

void __fastcall A2Q4Init(QUEST *pQuest  )
{
	A2Q4RECORD *pRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->ptNpcTables = sgtA2Q4Npcs;
	pQuest->pCallback[0] = A2Q4Talk;
	pQuest->pCallback[11] = A2Q4NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A2Q4ChangedLevel;
	pQuest->pCallback[10] = A2Q4PlayerLeft;
	pQuest->pCallback[2] = A2Q4Activate;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A2Q4PlayerStarted;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 989
	pQuest->pQuestRecord = D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A2Q4RECORD));
	pQuest->eFilter = 12;
	pQuest->pStatusFilter = NULL;
	pQuest->bDoneStateMin = 5;
	pQuest->pActiveFilter = A2Q4Active;
	pQuest->pSequence = A2Q4Sequence;
	pQuest->dwNextQuestId = 13;
	QuestsPlayersClear(&pQuest->tPlayers);
	pRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	memset(pRecord, 0, sizeof(A2Q4RECORD));
	pRecord->field_00 = 0;
	pRecord->field_01 = 0;
	pRecord->field_02 = 0;
	pRecord->field_03 = 0;
	pRecord->bStatus2Pending = 0;
}

void __fastcall A2Q4ObjectSpawned(GAME *ptGame  , GAMEROOM *hRoom, int nX, int nY)
{
}

void __fastcall A2Q4BlockerSpawned(GAME *ptGame  , GAMEROOM *hRoom, int nX, int nY)
{
}

void __fastcall A2Q4ObjInitMonster(QUEST *pQuest  , OBJINIT *ptInit )
{
	A2Q4RECORD *pQuestRecord;
	GAMECOORD tCoord;
	GAMEROOM *hRoom;
	UNIT *hMonster;

	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bJerhynSpawned)
		return;
	if (QuestsGetRecordBit(pQuest->ptGame, 8, 13))
		return;
	if (QuestsGetRecordBit(pQuest->ptGame, 12, 13))
		return;
	if (A2Q6IsBegun(pQuest->ptGame))
		return;
	hRoom = ptInit->hRoom;
	tCoord.dwX = ptInit->nX;
	tCoord.dwY = ptInit->nY;
	QuestsFindSpot(ptInit->hRoom, &tCoord, 2, 256, &hRoom, 10);
	hMonster = MonsterSpawn(pQuest->ptGame, hRoom, tCoord.dwX, tCoord.dwY, 201, 1, -1, 0);
	if (hMonster == NULL)
		return;
	pQuestRecord->bFirstJerhynOut = 1;
	pQuestRecord->dwFirstJerhynId = UnitGetId(hMonster);
}

void __fastcall A2Q4ObjInitNpc(QUEST *pQuest  , OBJINIT *ptInit )
{
	A2Q4RECORD *pQuestRecord;
	GAMECOORD tCoord;
	GAMEROOM *hRoom;

	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (QuestsGetRecordBit(pQuest->ptGame, 14, 13) != 1)
	{
		hRoom = ptInit->hRoom;
		pQuestRecord->tKaelanSpot.dwX = ptInit->nX + 1;
		pQuestRecord->tKaelanSpot.dwY = ptInit->nY;
		MonsterSpawnAt(pQuest->ptGame, hRoom, pQuestRecord->tKaelanSpot.dwX, pQuestRecord->tKaelanSpot.dwY, 331, 1, 0);
	}
	EventAdd(ptInit->ptGame, ptInit->hObject, 7, ptInit->ptGame->nFrame + 1, 0, 0);
	tCoord.dwX = ptInit->nX;
	tCoord.dwY = ptInit->nY;
	if (pQuestRecord->bJerhynSpawned)
		return;
	if (!QuestsGetRecordBit(pQuest->ptGame, 8, 13) && !QuestsGetRecordBit(pQuest->ptGame, 9, 13))
	{
		if (!A2Q6IsBegun(pQuest->ptGame))
			return;
	}
	A2Q4SpawnMonster(pQuest, ptInit->hObject, ptInit->hRoom, &tCoord);
}

BOOL __fastcall A2Q4TakeArrived(GAME *ptGame  , UNIT *hUnit)
{
	QUEST *pQuest;
	A2Q4RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 11);
	if (pQuest == NULL)
		return FALSE;
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bJerhynArrived != 1 || pQuestRecord->bArrivalTaken)
		return FALSE;
	pQuestRecord->bArrivalTaken = 1;
	return TRUE;
}

void __fastcall A2Q4OperateObject(QUEST *pQuest  , UNIT *hObject )
{
	A2Q4RECORD *pQuestRecord;
	GAMECOORD tCoord;
	UNIT *hCreated;

	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	UnitGetPosition(hObject, &tCoord);
	if (pQuestRecord->bBlockerMode2Set)
		return;
	if (pQuestRecord->bBlockerCreated)
		return;
	pQuestRecord->wBlockerMode = 0;
	pQuestRecord->nBlockerX = tCoord.dwX - 2;
	pQuestRecord->nBlockerY = tCoord.dwY - 1;
	hCreated = SUnitCreate(UNIT_OBJECT, 318, pQuestRecord->nBlockerX, pQuestRecord->nBlockerY, pQuest->ptGame, UnitGetPathRoom(hObject), 1, 0, 0);
	if (hCreated == NULL)
	{
		pQuestRecord->nBlockerY = tCoord.dwY;
		hCreated = SUnitCreate(UNIT_OBJECT, 318, pQuestRecord->nBlockerX, pQuestRecord->nBlockerY, pQuest->ptGame, UnitGetPathRoom(hObject), 1, 0, 0);
		if (hCreated == NULL)
			return;
	}
	hCreated->dwFlags0 |= 50331648;
	pQuestRecord->bBlockerCreated = 1;
	pQuestRecord->dwBlockerId = UnitGetId(hCreated);
}

void __fastcall A2Q4ObjInitCreated(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A2Q4RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 11);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	UnitSetMode(ptInit->hObject, pQuestRecord->wBlockerMode);
	pQuestRecord->dwBlockerId = UnitGetId(ptInit->hObject);
	if (pQuestRecord->wBlockerMode == 2)
		UnitClearCollision(ptInit->hObject);
}

BOOL __fastcall A2Q4NotWaiting(GAME *ptGame  )
{
	QUEST *pQuest;
	BYTE bNotWaiting;

	pQuest = QuestsFind(ptGame, 11);
	if (pQuest && ((A2Q4RECORD *)pQuest->pQuestRecord)->bJerhynSpawned && !A2Q1IsDone(pQuest->ptGame) && !A2Q6IsTombFound(pQuest->ptGame) && pQuest->bActive == 1 && pQuest->bState < 2)
		bNotWaiting = FALSE;
	else
		bNotWaiting = TRUE;
	return bNotWaiting == TRUE;
}

BOOL __fastcall A2Q4ObjectIdle(GAME *ptGame  )
{
	QUEST *pQuest;
	A2Q4RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 11);
	if (!(pQuest == NULL))
	{
		pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
		if (pQuestRecord->bKaelanSpotSet || pQuestRecord->bKaelanWalking)
			return FALSE;
		return pQuestRecord->wBlockerMode == 2;
	}
	return TRUE;
}

BOOL __fastcall A2Q4GetSpot(GAME *ptGame  , GAMECOORD *ptCoord)
{
	QUEST *pQuest;
	A2Q4RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 11);
	if (pQuest == NULL)
		return FALSE;
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bKaelanSpotSet)
	{
		ptCoord->dwX = pQuestRecord->tKaelanSpot.dwX;
		ptCoord->dwY = pQuestRecord->tKaelanSpot.dwY;
		return TRUE;
	}
	if (pQuestRecord->bKaelanWalking)
	{
		*ptCoord = pQuestRecord->tKaelanSpot;

		ptCoord->dwY -= 4;
		return TRUE;
	}
	return FALSE;
}

void __fastcall A2Q4MonsterThink(GAME *ptGame  , UNIT *hUnit , DWORD *pdwIdle, DWORD *pdwBusy)
{
	QUEST *pQuest;
	A2Q4RECORD *pQuestRecord;
	UNIT *hObject;
	GAMECOORD tCoord;
	GAMEROOM *hRoom;

	pQuest = QuestsFind(ptGame, 11);
	if (pQuest == NULL || !pQuest->bActive)
	{
		*pdwIdle = 1;
		*pdwBusy = 0;
		return;
	}
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->bJerhynSpawned)
	{
		*pdwIdle = 1;
		*pdwBusy = 0;
		return;
	}
	if (QuestsGetRecordBit(ptGame, 12, 13) || QuestsGetRecordBit(ptGame, 14, 13) || A2Q6IsBegun(ptGame))
	{
		*pdwIdle = 1;
		*pdwBusy = 0;
		return;
	}
	if (pQuestRecord->bJerhynPlaced)
	{
		*pdwIdle = 1;
		*pdwBusy = 0;
		return;
	}
	if (A2Q6IsAtStart(ptGame))
		pQuestRecord->bQuest13State1Seen = 1;
	if (pQuestRecord->bQuest13State1Seen == 1)
	{
		if (!pQuestRecord->bJerhynWalking || pQuestRecord->bJerhynArrived)
		{
			pQuestRecord->bPlayerNear = 0;
			pQuestRecord->dwNearPlayerId = 0;
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q4FindNear);
			if (pQuestRecord->bPlayerNear)
			{
				AiWalkToPoint(ptGame, hUnit, pQuestRecord->nBlockerX, pQuestRecord->nBlockerY);
				pQuestRecord->bJerhynWalking = 1;
				pQuestRecord->bQuest13State1Seen = 0;
				*pdwIdle = 0;
				*pdwBusy = 0;
				return;
			}
			*pdwIdle = 0;
			*pdwBusy = 1;
			return;
		}
		*pdwIdle = 0;
		*pdwBusy = 1;
		if (pQuestRecord->bBlockerCreated != 1)
			return;
		if ((DWORD)AiThinkPointDistance(hUnit, pQuestRecord->nBlockerX, pQuestRecord->nBlockerY) <= 2)
		{
			hObject = SUnitFind(ptGame, UNIT_OBJECT, pQuestRecord->dwBlockerId);
			if (hObject == NULL)
			{
				*pdwIdle = 0;
				*pdwBusy = 1;
				return;
			}
			UnitGetPosition(hObject, &tCoord);
			tCoord.dwX += 4;
			hRoom = UnitGetPathRoom(hObject);
			if (!(CollisnFindSpawnPointNear(hRoom, &tCoord, 1, 15361, 0) || CollisnFindSpawnPointNear(hRoom, &tCoord, 2, 15361, 0) || CollisnFindSpawnPointNear(hRoom, &tCoord, 3, 15361, 0)))
			{
				*pdwIdle = 0;
				*pdwBusy = 1;
				return;
			}
			if (!SUnitMoveToRoom(ptGame, hUnit, hRoom, tCoord.dwX, tCoord.dwY, 0, 0))
			{
				*pdwIdle = 0;
				*pdwBusy = 1;
				return;
			}
			pQuestRecord->bJerhynArrived = 1;
			pQuestRecord->bJerhynPlaced = 1;
			return;
		}
		pQuestRecord->bKaelanWalking = 1;
		pQuestRecord->bKaelanSpotSet = 0;
		AiWalkToPoint(ptGame, hUnit, pQuestRecord->nBlockerX, pQuestRecord->nBlockerY);
		*pdwBusy = 0;
		return;
	}
	*pdwIdle = 1;
	*pdwBusy = 0;
}

BOOL __fastcall A2Q4FindNear(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	A2Q4RECORD *pQuestRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 14, 0) == 1)
		return FALSE;
	if (!(StepTestGridBit(pRecord, 14, 1) == 1)) {
		pQuestRecord = (A2Q4RECORD *)QuestsFind(ptGame, 11)->pQuestRecord;
		if ((DWORD)AiThinkPointDistance(hUnit, pQuestRecord->nBlockerX, pQuestRecord->nBlockerY) > 30)
			return FALSE;
		pQuestRecord->bPlayerNear = 1;
		pQuestRecord->dwNearPlayerId = UnitGetId(hUnit);
		return TRUE; }
	return FALSE;
}

int __fastcall A2Q4OperateTome(OBJOPERATE *pObjectParam  )
{
	OBJECTSTXT *ptObjectTxt;
	QUEST *pQuest;
	A2Q4RECORD *pQuestRecord;

	if (!UnitGetMode(pObjectParam->hObject))
	{
		UnitSetMode(pObjectParam->hObject, 1);
		ptObjectTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjectTxt->FrameCnt[1] >> 8), 0, 0);
	}
	pQuest = QuestsFind(pObjectParam->ptGame, 11);
	if (pQuest == NULL)
		return 0;
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	QuestsSendUnitMessage(pObjectParam->hPlayer, pObjectParam->hObject, 396);
	pQuestRecord->hTomeRoom = UnitGetPathRoom(pObjectParam->hObject);
	if (!pQuest->bActive)
		return 0;
	if (pQuest->bState != 5)
	{
#line 1517
		QuestsSetState(pQuest, 5, D2_THIS_FILE, __LINE__);
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q4CreditInLevel);
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q4FlagSeen);
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q4ReturnFalse);
	}
	return 0;
}

BOOL __fastcall A2Q4FlagSeen(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 12, 0) != 1 && StepTestGridBit(pRecord, 12, 1) != 1)
		QuestRecordSetBit(pRecord, 12, 14);
	return FALSE;
}

BOOL __fastcall A2Q4CreditInLevel(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	WORD wParty;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 12, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 12, 1) == 1)
		return FALSE;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	if (DungeonRoomGetLevelId(hRoom) != 74)
		return FALSE;
	QuestRecordSetBit(pRecord, 12, 13);
	QuestRecordSetBit(pRecord, 12, 1);
	QuestRecordSetBit(pRecord, 12, 0);
	QuestRecordClearMidBits(pRecord, 12);
	QuestRecordSetBit(pRecord, 12, 8);
	QuestRecordSetBit(pRecord, 12, 7);
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A2Q4PartyCredit, NULL);
	return FALSE;
}

BOOL __fastcall A2Q4ReturnFalse(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecordX;
	pRecordX = PlayerReadQuestRecord(ptGame, hUnit);
	StepTestGridBit(pRecordX, 12, 13);
	return FALSE;
}

void __fastcall A2Q4ObjInitLevel(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	DWORD dwLevel;
	A2Q4RECORD *pQuestRecord;
	OBJECTSTXT *ptObjectTxt;

	pQuest = QuestsFind(ptInit->ptGame, 11);
	if (pQuest == NULL)
		return;
	dwLevel = DungeonRoomGetLevelId(ptInit->hRoom);
	pQuestRecord = (A2Q4RECORD *)pQuest->pQuestRecord;
	if (dwLevel == 74)
	{
		UnitSetMode(ptInit->hObject, pQuestRecord->wArcanePortalMode);
		if (pQuestRecord->wArcanePortalMode != 1)
			return;
		pQuestRecord->wArcanePortalMode = 2;
		ptObjectTxt = ObjTblsGetObject(UnitGetClass(ptInit->hObject));
		EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_MODEEND, ptInit->ptGame->nFrame + ((DWORD)ptObjectTxt->FrameCnt[1] >> 8) + 1, 0, 0);
		return;
	}
	else if (dwLevel == 54)
	{
		UnitSetMode(ptInit->hObject, pQuestRecord->wBasementPortalMode);
		if (pQuestRecord->wBasementPortalMode != 1)
			return;
		pQuestRecord->wBasementPortalMode = 2;
		ptObjectTxt = ObjTblsGetObject(UnitGetClass(ptInit->hObject));
	}
	else
		return;
	EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_MODEEND, ptInit->ptGame->nFrame + ((DWORD)ptObjectTxt->FrameCnt[1] >> 8) + 1, 0, 0);
}
