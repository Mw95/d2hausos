/* The statement logic of the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "..\\D2Game/Quests/a3q1.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../ITEMS/Items.h"
#include "QUESTS.h"
#include "a3q1.h"
#include "a3q5.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../MONSTER/MonsterSpawn.h"

#define A3Q1_CODE_BOOK		543318626
#define A3Q2_CODE_FLAIL1	540108401
#define A3Q2_CODE_FLAIL2	540173937
#define A3Q2_CODE_EYE		544826737
#define A3Q2_CODE_HEART		544368753
#define A3Q2_CODE_BRAIN		544367217

static QUESTNPCTABLE sgtA3Q1Npcs[6] =
{
	{ { { 254, 549, { 0, 0 }, 1 } }, 1 },
	{ { { 254, 550, { 0, 0 }, 2 }, { 255, 551, { 0, 0 }, 2 }, { 264, 552, { 0, 0 }, 2 },
		{ 252, 553, { 0, 0 }, 2 }, { 253, 554, { 0, 0 }, 2 }, { 245, 555, { 0, 0 }, 2 },
		{ 297, 556, { 0, 0 }, 2 } }, 7 },
	{ { { 254, 557, { 0, 0 }, 2 }, { 255, 558, { 0, 0 }, 2 }, { 264, 559, { 0, 0 }, 2 },
		{ 252, 560, { 0, 0 }, 2 }, { 253, 561, { 0, 0 }, 2 }, { 245, 562, { 0, 0 }, 2 },
		{ 297, 563, { 0, 0 }, 2 } }, 7 },
	{ { { 254, 564, { 0, 0 }, 1 }, { 255, 565, { 0, 0 }, 2 }, { 264, 566, { 0, 0 }, 2 },
		{ 252, 567, { 0, 0 }, 2 }, { 253, 568, { 0, 0 }, 2 }, { 245, 569, { 0, 0 }, 2 },
		{ 297, 570, { 0, 0 }, 2 } }, 7 },
	{ { { 245, 569, { 0, 0 }, 2 }, { 297, 570, { 0, 0 }, 2 } }, 2 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA3Q1NpcTable[6] = { -1, 0, 1, 2, 3, 4 };

BYTE __fastcall A3Q1Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
static BOOL __fastcall A3Q1SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A3Q1Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q1NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
BOOL __fastcall A3Q1FlagStarted(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A3Q1CreditInAct(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A3Q1Reward(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A3Q1FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall A3Q1Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q1ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q1ItemAcquired(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q1ItemDropped(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q1PlayerDropped(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q1PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q1PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A3Q1Sequence(QUEST *pQuestInfo);
static BYTE __fastcall A3Q1StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
void __fastcall A3Q1PartyHasBook(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A3Q1PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005b7120), and the line numbers of the file are 1.10's */
BOOL __fastcall A3Q0GetSpot(GAME *ptGame, GAMECOORD *ptCoord)
{
	QUEST *pQuest;
	A3Q0RECORD *pRecord;

	pQuest = QuestsFind(ptGame, 14);
	if (pQuest)
	{
		pRecord = (A3Q0RECORD *)pQuest->pQuestRecord;
		if (pRecord->bSpotSet == 1 && pRecord->bHratliFound)
		{
			ptCoord->dwX = pRecord->nSpotX;
			ptCoord->dwY = pRecord->nSpotY;
			return TRUE;
		}
	}
	return FALSE;
}

void __fastcall A3Q1ObjInit(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A3Q0RECORD *pRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptInit->ptGame, 14);
	if (pQuest == NULL)
		return;
	pRecord = (A3Q0RECORD *)pQuest->pQuestRecord;
	pRecord->bSpotSet = 1;
	pRecord->nSpotX = ptInit->nX;
	pRecord->nSpotY = ptInit->nY;
	if (!QuestsGetRecordBit(ptInit->ptGame, 16, 13))
		return;
	if (pRecord->bSpotHratliSpawned)
		return;
	if (pRecord->bHratliSpawned && SUnitFind(ptInit->ptGame, UNIT_MONSTER, pRecord->dwHratliId))
	{
		pRecord->bHratliFound = 1;
		return;
	}
	hNpc = MonsterSpawn(ptInit->ptGame, ptInit->hRoom, ptInit->nX, ptInit->nY, 253, 1, -1, 0);
	if (hNpc == NULL)
		return;
	pRecord->dwHratliId = UnitGetId(hNpc);
	pRecord->bSpotHratliSpawned = 1;
	hNpc->dwFlags0 |= 50331648;
	if (pRecord->pPathInfo && pRecord->pPathInfo->pArray && !pRecord->bPathGiven)
	{
		PresetInfoDetachFirstDword(&pRecord->pPathInfo, AiGetCell(hNpc));
		pRecord->bPathGiven = 1;
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005b7230), and the line numbers of the file are 1.10's; the only writer of pPathInfo, which A3Q1ObjInit reads */
void __fastcall A3Q0ObjectPreset(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pSource)
{
	QUEST *pQuest;
	A3Q0RECORD *pRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptGame, 14);
	if (pQuest == NULL)
		return;
	pRecord = (A3Q0RECORD *)pQuest->pQuestRecord;
	pRecord->pPathInfo = pSource;
	if (!pRecord->bSpotHratliSpawned)
		return;
	hNpc = SUnitFind(pQuest->ptGame, UNIT_MONSTER, pRecord->dwHratliId);
	if (hNpc && pRecord->pPathInfo && pRecord->pPathInfo->pArray && !pRecord->bPathGiven)
	{
		PresetInfoDetachFirstDword(&pRecord->pPathInfo, AiGetCell(hNpc));
		pRecord->bPathGiven = 1;
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005b72a0) */
void __fastcall A3Q0Nothing(GAME *ptGame, UNIT *hUnit, int nUnused)
{
}

BYTE __fastcall A3Q1Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == MONSTER_ALKOR)
	{
		if (pQuest->bState == 1 && !StepTestGridBit(pPlayerRecord, 17, 0) && !StepTestGridBit(pPlayerRecord, 17, 15))
			return TRUE;
		if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q1_CODE_BOOK))
			return TRUE;
	}
	return FALSE;
}

void __fastcall A3Q1ObjectMode(QUEST *pQuest  , OBJINIT *ptInit )
{
	if (pQuest == NULL)
		return;
	if (!pQuest->bActive)
		UnitSetMode(ptInit->hObject, 2);
	else
		UnitSetMode(ptInit->hObject, ((A3Q1RECORD *)pQuest->pQuestRecord)->dwObjectMode);
}

static BOOL __fastcall A3Q1SendStatus(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 17, 0) || StepTestGridBit(pRecord, 17, 15)) && !StepTestGridBit(pRecord, 17, 13) && !StepTestGridBit(pRecord, 17, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 15);
	return FALSE;
}

static void __fastcall A3Q1Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	DWORD dwDone;
	DWORD dwBit13;
	int nNpcClass;
	int nTable;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	dwDone = StepTestGridBit(pRecord, 17, 0);
	dwBit13 = StepTestGridBit(pRecord, 17, 13);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	if (dwDone == 1 && !dwBit13)
		return;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q1_CODE_BOOK))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
		return;
	}
	if (dwDone == 1)
	{
		if (QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)))
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
		return;
	}
	if (!pQuest->bActive)
		return;
	if (pQuest->bState >= 4)
		return;
	nTable = sgnA3Q1NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 6)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static void __fastcall A3Q1NpcMessage(QUEST *pQuestInfo  , QUESTPARAM *pqParam )
{
	A3Q1RECORD *pQuestRecord;
	void *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	UNIT *hPlayer;

	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	pQuestRecord = (A3Q1RECORD *)pQuestInfo->pQuestRecord;
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, 17, 0) == 1)
		return;
	if (wNpcClass != MONSTER_ALKOR)
		return;
	if (wMessage == 549)
	{
#line 417
		QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
		pQuestInfo->bStatusFlags = 0;
		QuestsSetStatus(pQuestInfo, 1, NULL, A3Q1SendStatus, TRUE);
		SUnitIterate(pQuestInfo->ptGame, UNIT_PLAYER, NULL, A3Q1FlagStarted);
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	if (wMessage != 564)
		return;
	QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
	if (StepTestGridBit(pRecord, 17, 0))
		return;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q1_CODE_BOOK))
	{
		QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A3Q1_CODE_BOOK);
		pQuestRecord->bBookHandedIn = 1;
		pQuestRecord->dwHandedInById = UnitGetId(pqParam->hPlayer);
		pQuestInfo->pCallback[2] = A3Q1Activate;
	}
	if (pQuestRecord->bRewardPending == 1)
	{
		SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A3Q1CreditInAct);
		pQuestRecord->bRewardPending = 0;
		SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A3Q1Reward);
		SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A3Q1FlagSeen);
	}
	pQuestInfo->bStatusFlags = 0;
	QuestsSetStatus(pQuestInfo, 13, NULL, A3Q1SendStatus, FALSE);
	QuestsPlayersAdd(&pQuestInfo->tPlayers, UnitGetId(pqParam->hPlayer));
	if (!StepTestGridBit(pRecord, 17, 13))
		return;
	if (!pQuestInfo->bActive)
		return;
	QuestsSetRecordBit(pqParam->ptGame, 17, 13);
	if (pQuestInfo->bState == 5)
		return;
#line 457
	QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
#line 458
	D2ASSERTCODE(pQuestInfo->pSequence);
	pQuestInfo->pSequence(pQuestInfo);
}

int __fastcall A3Q1OperateObject(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A3Q1RECORD *pRecord;
	int nLevel;

	pQuest = QuestsFind(pObjectParam->ptGame, 15);
	if (pQuest == NULL)
		return 0;
	if (!pQuest->bActive)
		return 0;
	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	if (StepTestGridBit(PlayerReadQuestRecord(pObjectParam->ptGame, pObjectParam->hPlayer), 17, 0) == 1)
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return 0;
	}
	pObjectParam->hObject->dwDropItemCode = A3Q1_CODE_BOOK;
	if (!ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, FALSE))
		return 0;
	UnitSetMode(pObjectParam->hObject, 2);
	pRecord = (A3Q1RECORD *)pQuest->pQuestRecord;
	pRecord->bBookInGame = 1;
	pRecord->bObjectOperated = 1;
	pRecord->nBookCount++;
	pRecord->dwObjectMode = 2;
	pRecord->dwObjectId = UnitGetId(pObjectParam->hObject);
	pQuest->pCallback[0] = A3Q1Talk;
	pQuest->pCallback[11] = A3Q1NpcMessage;
	if (pQuest->bState != 3)
	{
#line 699
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	}
	if (pQuest->bStatus != 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A3Q1SendStatus, FALSE);
	}
	return 0;
}

BOOL __fastcall A3Q1FlagStarted(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	QUEST *pQuest;
	int dwState;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 17, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 17, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 15);
	if (pQuest == NULL)
		return FALSE;
	dwState = pQuest->bState;
	switch (dwState)
	{
	case 2:
		QuestRecordSetBit(pRecord, 17, 2);
		break;
	case 3:
		QuestRecordSetBit(pRecord, 17, 2);
		break;
	}
	return FALSE;
}

BOOL __fastcall A3Q1CreditInAct(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 17, 0))
		return FALSE;
	if (StepTestGridBit(pRecord, 17, 1))
		return FALSE;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) != 2)
		return FALSE;
	QuestRecordSetBit(pRecord, 17, 13);
	QuestRecordSetBit(pRecord, 17, 0);
	QuestRecordSetBit(pRecord, 17, 1);
	QuestsSendPlayerRecord(ptGame, hUnit);
	return FALSE;
}

BOOL __fastcall A3Q1Reward(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 17, 1) == 1)
	{
		StatsUnitAddValue(hUnit, STATS_STATPTS, 5, 0);
		QuestsSendFlag(hUnit, 15);
		QuestRecordClearBit(pRecord, 17, 1);
	}
	return FALSE;
}

static void __fastcall A3Q1PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QuestsPlayerDone(pQuest, pqParam);
}

BOOL __fastcall A3Q1FlagSeen(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 17, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 17, 1) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 17, 14);
	return FALSE;
}

void __fastcall A3Q1Activate(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q1RECORD *pQuestRecord;
	int nClass;

	if ((WORD)UnitGetClass(pqParam->hEventUnit) != MONSTER_ALKOR)
		return;
	pQuestRecord = (A3Q1RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bBookHandedIn != 1)
		return;
	if (UnitGetId(pqParam->hPlayer) != pQuestRecord->dwHandedInById)
		return;
	nClass = UnitGetClass(pqParam->hPlayer);
	if (nClass != 6 && nClass != 5)
		SUnitSetEvent(pqParam->hPlayer, 67, pqParam->hPlayer);
	pQuestRecord->bBookHandedIn = 0;
}

static void __fastcall A3Q1ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;
	DWORD dwLevelNew;
	DWORD dwLevelOld;

	dwLevelNew = pqParam->dwLevelOld;
	dwLevelOld = pqParam->dwLevelNew;
	if (dwLevelOld == 79 && pQuest->bActive && pQuest->bState < 1)
		pQuest->bState = 1;
	if (dwLevelNew != 75)
		return;
	QuestsPlayerLeft(pQuest, pqParam);
	if (pQuest->bState != 2)
		return;
	ptGame = pQuest->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
		return;
	if (pQuest->bStatus != 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A3Q1SendStatus, TRUE);
	}
#line 358
	QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q1FlagStarted);
}

static void __fastcall A3Q1ItemAcquired(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q1RECORD *pQuestRecord;

	pQuestRecord = (A3Q1RECORD *)pQuest->pQuestRecord;
	if (!pQuest->bActive)
		return;
#line 609
	QuestsDebugMessage(pQuest->ptGame, "tome acquired", D2_THIS_FILE, __LINE__);
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A3Q1SendStatus, TRUE);
#line 620
	QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
	QuestsPlayersAdd(&pQuestRecord->tPlayers, UnitGetId(pqParam->hPlayer));
}

static void __fastcall A3Q1ItemDropped(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q1RECORD *pQuestRecord;

	pQuestRecord = (A3Q1RECORD *)pQuest->pQuestRecord;
	QuestsPlayersRemove(&pQuestRecord->tPlayers, UnitGetId(pqParam->hPlayer));
	if (!pQuest->bActive)
		return;
#line 641
	QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 1, NULL, A3Q1SendStatus, TRUE);
}

static void __fastcall A3Q1PlayerDropped(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q1RECORD *pQuestRecord;

	pQuestRecord = (A3Q1RECORD *)pQuest->pQuestRecord;
	if (--pQuestRecord->nBookCount)
		return;
	if (!pQuest->bActive)
		return;
	if (!pQuestRecord->bBookInGame)
		return;
	if (pQuest->bState > 3)
		return;
	pQuestRecord->bBookLost = 1;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 8, NULL, A3Q1SendStatus, TRUE);
}

static void __fastcall A3Q1PlayerJoined(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q1RECORD *pQuestRecord;

	pQuestRecord = (A3Q1RECORD *)pQuest->pQuestRecord;
	if (!ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q1_CODE_BOOK))
		return;
	if (++pQuestRecord->nBookCount != 1)
		return;
	if (!pQuest->bActive)
		return;
	if (!pQuestRecord->bBookLost)
		return;
	pQuestRecord->bBookLost = 0;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A3Q1SendStatus, TRUE);
}

static void __fastcall A3Q1PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q1RECORD *pQuestRecord;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	if (StepTestGridBit(pRecord, 17, 0) == 1)
	{
		QuestsSetRecordBit(pQuest->ptGame, 17, 13);
		return;
	}
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q1_CODE_BOOK))
	{
		pQuest->bState = 4;
		pQuest->bStatus = 2;
		pQuestRecord = (A3Q1RECORD *)pQuest->pQuestRecord;
		pQuestRecord->dwObjectMode = 2;
		pQuestRecord->bBookInGame = 1;
		pQuestRecord->nBookCount++;
		QuestsPlayersAdd(&pQuestRecord->tPlayers, UnitGetId(pqParam->hPlayer));
		return;
	}
	if (StepTestGridBit(pRecord, 17, 3) == 1)
	{
		pQuest->bStatus = 1;
		pQuest->bState = 3;
		return;
	}
	if (StepTestGridBit(pRecord, 17, 2) == 1)
	{
		pQuest->bStatus = 1;
		pQuest->bState = 2;
	}
}

static BYTE __fastcall A3Q1Sequence(QUEST *pQuestInfo  )
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState != 5 && pQuestInfo->bActive)
		return TRUE;
	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 808
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static BYTE __fastcall A3Q1StatusFilter(QUEST *pQuest  , UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	A3Q1RECORD *pQuestRecord;
	WORD wParty;
	GAMEROOM *hRoom;

	if (!StepTestGridBit(pPlayerRecord, 15, 0))
	{
		*pbStatus = 0;
		return TRUE;
	}
	if (StepTestGridBit(pPlayerRecord, 17, 0))
	{
		if (StepTestGridBit(pPlayerRecord, 17, 13))
			*pbStatus = 13;
		else
			*pbStatus = 11;
		return TRUE;
	}
	*pbStatus = 0;
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q1_CODE_BOOK))
	{
		*pbStatus = 2;
		return TRUE;
	}
	pQuestRecord = (A3Q1RECORD *)pQuest->pQuestRecord;
	wParty = SUnitGetParty(hPlayer);
	if (wParty != 65535)
	{
		pQuestRecord->bPartyHasBook = 0;
		PartyForEach(pQuest->ptGame, wParty, A3Q1PartyHasBook, NULL);
		if (pQuestRecord->bPartyHasBook)
		{
			*pbStatus = 2;
			return TRUE;
		}
	}
	if (pQuest->bActive)
	{
		if (pQuest->bState <= 3)
		{
			*pbStatus = 1;
			if (pQuestRecord->bBookInGame == 1 && !pQuestRecord->nBookCount)
			{
				if (pQuest->ptGame->bGameType != 3)
					*pbStatus = 9;
				else
					*pbStatus = 8;
				return TRUE;
			}
		}
		else
		{
			*pbStatus = 12;
			hRoom = UnitGetPathRoom(hPlayer);
			if (hRoom && DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) == 2 && pQuestRecord->nBookCount)
				*pbStatus = 1;
		}
	}
	return TRUE;
}

void __fastcall A3Q1Init(QUEST *pQuest  )
{
	A3Q1RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->bState = 0;
	pQuest->ptNpcTables = sgtA3Q1Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->eFilter = 17;
	pQuest->bDoneStateMin = 4;
	pQuest->pStatusFilter = A3Q1StatusFilter;
	pQuest->pActiveFilter = A3Q1Active;
	pQuest->pSequence = A3Q1Sequence;
	pQuest->dwNextQuestId = 19;
#line 941
	pQuestRecord = (A3Q1RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A3Q1RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	pQuest->pCallback[4] = A3Q1ItemAcquired;
	pQuest->pCallback[5] = A3Q1ItemDropped;
	pQuest->pCallback[0] = A3Q1Talk;
	pQuest->pCallback[11] = A3Q1NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A3Q1ChangedLevel;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A3Q1PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A3Q1PlayerJoined;
	pQuest->pCallback[10] = A3Q1PlayerLeft;
	pQuest->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM] = A3Q1PlayerDropped;
	memset(pQuestRecord, 0, sizeof(A3Q1RECORD));
	pQuestRecord->bObjectOperated = 0;
	pQuestRecord->bBookInGame = 0;
	pQuestRecord->bRewardPending = 1;
	QuestsPlayersClear(&pQuestRecord->tPlayers);
}

void __fastcall A3Q1PartyHasBook(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	if (ITEMSFindByType(ptGame, hUnit, A3Q1_CODE_BOOK))
		((A3Q1RECORD *)QuestsFind(ptGame, 15)->pQuestRecord)->bPartyHasBook = 1;
}

BYTE __fastcall A3Q2Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	int nHeld;

	if (nNpcClass != MONSTER_DECKARDCAIN_245)
		return FALSE;
	if (pQuest->bState >= 1 && !StepTestGridBit(pPlayerRecord, 18, 2))
		return TRUE;
	nHeld = 0;
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q2_CODE_FLAIL1))
	{
		nHeld = 1;
		if (!StepTestGridBit(pPlayerRecord, 18, 5))
			return TRUE;
	}
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q2_CODE_EYE))
	{
		nHeld++;
		if (!StepTestGridBit(pPlayerRecord, 18, 3))
			return TRUE;
	}
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q2_CODE_HEART))
	{
		nHeld++;
		if (!StepTestGridBit(pPlayerRecord, 18, 6))
			return TRUE;
	}
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q2_CODE_BRAIN))
	{
		nHeld++;
		if (!StepTestGridBit(pPlayerRecord, 18, 4))
			return TRUE;
	}
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q2_CODE_FLAIL2) && !StepTestGridBit(pPlayerRecord, 18, 7))
	{
		if (A3Q5IsFlailFree(pQuest->ptGame))
			return TRUE;
	}
	if (nHeld == 4 && !StepTestGridBit(pPlayerRecord, 18, 5))
		return TRUE;
	return FALSE;
}
