/* The statement logic of A3Q5IsFlailFree follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "..\\D2Game/Quests/a3q5.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiTatics.h"
#include "../GAME/Event.h"
#include "../ITEMS/Items.h"
#include "../PLAYER/PlrTrade.h"
#include "QUESTS.h"
#include "a3q5.h"
#include "../UNIT/Party.h"
#include "QuestsFX.h"
#include "../UNIT/SUnit.h"
#include "../MONSTER/MonsterSpawn.h"

#define A3Q5_CODE_FLAIL1	540108401
#define A3Q5_CODE_FLAIL2	540173937
#define A3Q5_CODE_EYE		544826737
#define A3Q5_CODE_HEART		544368753
#define A3Q5_CODE_BRAIN		544367217
#define A3Q5_CODE_BOX		544763746

#define A3Q5_MONSTER		366

static QUESTNPCTABLE sgtA3Q5Npcs[8] =
{
	{ { { 255, 594, { 0, 0 }, 1 } }, 1 },
	{ { { 254, 595, { 0, 0 }, 2 }, { 255, 597, { 0, 0 }, 2 }, { 264, 599, { 0, 0 }, 2 },
		{ 252, 601, { 0, 0 }, 2 }, { 253, 603, { 0, 0 }, 2 }, { 245, 605, { 0, 0 }, 2 },
		{ 297, 607, { 0, 0 }, 2 } }, 7 },
	{ { { 254, 596, { 0, 0 }, 2 }, { 255, 598, { 0, 0 }, 2 }, { 264, 600, { 0, 0 }, 2 },
		{ 252, 602, { 0, 0 }, 2 }, { 253, 604, { 0, 0 }, 2 }, { 245, 606, { 0, 0 }, 2 },
		{ 297, 608, { 0, 0 }, 2 } }, 7 },
	{ { { 254, 609, { 0, 0 }, 2 }, { 255, 611, { 0, 0 }, 2 }, { 264, 612, { 0, 0 }, 2 },
		{ 252, 614, { 0, 0 }, 2 }, { 253, 616, { 0, 0 }, 2 }, { 245, 618, { 0, 0 }, 2 },
		{ 297, 619, { 0, 0 }, 2 } }, 7 },
	{ { { 254, 610, { 0, 0 }, 2 }, { 264, 613, { 0, 0 }, 2 }, { 252, 615, { 0, 0 }, 2 },
		{ 253, 617, { 0, 0 }, 2 }, { 297, 620, { 0, 0 }, 2 } }, 5 },
	{ { { 254, 621, { 0, 0 }, 2 }, { 255, 622, { 0, 0 }, 2 }, { 264, 623, { 0, 0 }, 2 },
		{ 252, 624, { 0, 0 }, 2 }, { 253, 625, { 0, 0 }, 2 }, { 245, 626, { 0, 0 }, 1 },
		{ 297, 627, { 0, 0 }, 2 } }, 7 },
	{ { { 254, 621, { 0, 0 }, 2 }, { 255, 622, { 0, 0 }, 2 }, { 264, 623, { 0, 0 }, 2 },
		{ 252, 624, { 0, 0 }, 2 }, { 253, 625, { 0, 0 }, 2 }, { 245, 626, { 0, 0 }, 2 },
		{ 297, 627, { 0, 0 }, 2 } }, 7 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA3Q5NpcTable[8] = { -1, 0, 1, 2, 3, 4, 5, 6 };

BOOL __fastcall A3Q5FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A3Q5SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall A3Q5FlagPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall A3Q5FinishPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A3Q5Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q5ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q5Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q5NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
static BYTE __fastcall A3Q5Sequence(QUEST *pQuestInfo);
static void __fastcall A3Q5PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q5UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A3Q5CreditInAct(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A3Q5FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A3Q5FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A3Q5UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A3Q5CountItems(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A3Q5PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);

BYTE __fastcall A3Q5Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (StepTestGridBit(pPlayerRecord, 21, 0))
		return FALSE;
	if (nNpcClass == MONSTER_ORMUS)
	{
		if (pQuest->bState == 1)
			return TRUE;

	}
	if (nNpcClass == MONSTER_DECKARDCAIN_245 && StepTestGridBit(pPlayerRecord, 21, 4) && !((A3Q5RECORD *)pQuest->pQuestRecord)->bFlailPlaced)
		return TRUE;
	return FALSE;
}

void __fastcall A3Q5AddMonster(GAME *ptGame  , UNIT *hMonster)
{
	QUEST *pQuest;
	A3Q5RECORD *pQuestRecord;
	int i;
	DWORD dwId;

	pQuest = QuestsFind(ptGame, 19);
	if (pQuest == NULL || !pQuest->bActive)
		return;
	pQuestRecord = (A3Q5RECORD *)pQuest->pQuestRecord;
	pQuestRecord->bMonsterAdded = 1;
	if (pQuestRecord->nMonsterCount >= 6)
		return;
	dwId = UnitGetId(hMonster);
	for (i = 0; i < pQuestRecord->nMonsterCount; i++)
	{
		if (pQuestRecord->adwMonsterIds[i] == dwId)
			return;
	}
	pQuestRecord->adwMonsterIds[pQuestRecord->nMonsterCount] = dwId;
	pQuestRecord->nMonsterCount++;
	pQuestRecord->nMonstersLeft = pQuestRecord->nMonsterCount;
	if (pQuest->bState <= 1)
	{
		if (pQuest->bStatus != 1)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 1, NULL, A3Q5SendStatus, TRUE);
		}
	}
	else if (pQuest->bStatus != 3)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 3, NULL, A3Q5SendStatus, TRUE);
	}
	if (QuestsGetRecordBit(pQuest->ptGame, 17, 13) == 1)
	{
#line 630
		QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
	}
	else
	{
#line 634
		QuestsSetState(pQuest, 5, D2_THIS_FILE, __LINE__);
	}
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q5FlagPlayer);
}

BOOL __fastcall A3Q5FlagPlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 21, 0) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 19);
	if (pQuest == NULL)
		return FALSE;
	if (pQuest->bState >= 2 && pQuest->bState <= 3)
		QuestRecordSetBit(pRecord, 21, 2);
	if (((A3Q5RECORD *)pQuest->pQuestRecord)->bMonsterAdded)
		QuestRecordSetBit(pRecord, 21, 3);
	return FALSE;
}

BOOL __fastcall A3Q5SendStatus(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 21, 0) || StepTestGridBit(pRecord, 21, 15)) && !StepTestGridBit(pRecord, 21, 13) && !StepTestGridBit(pRecord, 21, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 19);
	return FALSE;
}

void __fastcall A3Q5FlagPartyMember(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 21, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 21, 4) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 2)
		return;
	if (StepTestGridBit(pRecord, 18, 0))
		QuestRecordSetBit(pRecord, 21, 0);
	else
		QuestRecordSetBit(pRecord, 21, 4);
	QuestRecordSetBit(pRecord, 21, 13);
}

void __fastcall A3Q5FinishPartyMember(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 18, 0) == 1)
	{
		QuestsRemoveItem(ptGame, hUnit, A3Q5_CODE_EYE);
		QuestsRemoveItem(ptGame, hUnit, A3Q5_CODE_HEART);
		QuestsRemoveItem(ptGame, hUnit, A3Q5_CODE_BRAIN);
		QuestsRemoveItem(ptGame, hUnit, A3Q5_CODE_FLAIL1);
		QuestsRemoveItem(ptGame, hUnit, A3Q5_CODE_FLAIL2);
		return;
	}
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) != 2)
		return;
	QuestRecordSetBit(pRecord, 18, 0);
	QuestRecordSetBit(pRecord, 18, 13);
	if (!PlrTradeIsTrading(ptGame, hUnit))
	{
		QuestsRemoveItem(ptGame, hUnit, A3Q5_CODE_EYE);
		QuestsRemoveItem(ptGame, hUnit, A3Q5_CODE_HEART);
		QuestsRemoveItem(ptGame, hUnit, A3Q5_CODE_BRAIN);
		QuestsRemoveItem(ptGame, hUnit, A3Q5_CODE_FLAIL1);
		QuestsRemoveItem(ptGame, hUnit, A3Q5_CODE_FLAIL2);
	}
	if (StepTestGridBit(pRecord, 21, 4) && !StepTestGridBit(pRecord, 21, 0))
		QuestRecordSetBit(pRecord, 21, 0);
}

int __fastcall A3Q5OperateObject(OBJOPERATE *pObjectParam  )
{
	void *pRecordX;
	GAME *ptGame;
	UNIT *hPlayer;
	QUEST *pQuestInfo;
	A3Q5RECORD *pQuestRecord;
	UNIT *hItem;
	UNIT *hMonster;
	OBJECTSTXT *ptObjectTxt;
	WORD wParty;

	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	hItem = INVENTORYFindEquippedMatch(pObjectParam->hPlayer->ptInventory);
	if (hItem == NULL || ITEMSGetTypeCode(hItem) != A3Q5_CODE_FLAIL2)
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return 0;
	}
	pQuestInfo = QuestsFind(pObjectParam->ptGame, 19);
	pQuestRecord = (A3Q5RECORD *)pQuestInfo->pQuestRecord;
	if (++pQuestRecord->nFlailOperations < 2)
		return 0;
	hPlayer = pObjectParam->hPlayer;
	ptGame = pObjectParam->ptGame;
	pRecordX = PlayerReadQuestRecord(ptGame, hPlayer);
	QuestRecordSetBit(pRecordX, 18, 0);
	hPlayer = pObjectParam->hPlayer;
	ptGame = pObjectParam->ptGame;
	pRecordX = PlayerReadQuestRecord(ptGame, hPlayer);
	QuestRecordSetBit(pRecordX, 18, 13);
	QuestsRemoveItem(pObjectParam->ptGame, pObjectParam->hPlayer, A3Q5_CODE_FLAIL2);
	hPlayer = pObjectParam->hPlayer;
	ptGame = pObjectParam->ptGame;
	pRecordX = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecordX, 21, 4))
	{
		hPlayer = pObjectParam->hPlayer;
		ptGame = pObjectParam->ptGame;
		pRecordX = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pRecordX, 21, 0))
		{
			hPlayer = pObjectParam->hPlayer;
			ptGame = pObjectParam->ptGame;
			pRecordX = PlayerReadQuestRecord(ptGame, hPlayer);
			QuestRecordSetBit(pRecordX, 21, 0);
		}
	}
	hMonster = SUnitFind(pObjectParam->ptGame, UNIT_MONSTER, pQuestRecord->dwOrbId);
	if (hMonster)
	{
		AiSetModeAtPoint(pObjectParam->ptGame, hMonster, MONMODE_DEATH, 0, 0);
		QuestsFXOpenStairs(pObjectParam->ptGame, hMonster);
	}
	UnitSetMode(pObjectParam->hObject, 1);
	ptObjectTxt = ObjTblsGetObject(UnitGetClass(pObjectParam->hObject));
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, ((DWORD)ptObjectTxt->FrameCnt[1] >> 8) + pObjectParam->ptGame->nFrame, 0, 0);
	if (pQuestInfo)
	{
		pQuestRecord->bFlailPlaced = 1;
		QuestsSetAll(pQuestInfo->ptGame, 10);
#line 851
		D2ASSERTCODE(pQuestInfo->pSequence);
		pQuestInfo->pSequence(pQuestInfo);
	}
	wParty = SUnitGetParty(pObjectParam->hPlayer);
	if (wParty != 65535)
		PartyForEach(pObjectParam->ptGame, wParty, A3Q5FinishPartyMember, NULL);
	return 0;
}

void __fastcall A3Q5InitStairs(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 19);
	if (((A3Q5RECORD *)pQuest->pQuestRecord)->bFlailPlaced)
		UnitSetMode(ptInit->hObject, 2);
}

void __fastcall A3Q5InitCompellingOrb(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A3Q5RECORD *pQuestRecord;
	UNIT *hMonster;

	pQuest = QuestsFind(ptInit->ptGame, 19);
	pQuestRecord = (A3Q5RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bFlailPlaced)
		UnitSetMode(ptInit->hObject, 2);
	if (pQuestRecord->bOrbSpawned)
		return;
	hMonster = MonsterSpawnAt(ptInit->ptGame, ptInit->hRoom, ptInit->nX, ptInit->nY, A3Q5_MONSTER, 1, 0);
	if (hMonster == NULL)
		return;
	hMonster->dwFlags0 |= 131072;
	pQuestRecord->dwOrbId = UnitGetId(hMonster);
	pQuestRecord->bOrbSpawned = 1;
}

static void __fastcall A3Q5Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	DWORD dwBit0;
	DWORD dwBit13;
	int nNpcClass;
	int nTable;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	dwBit0 = StepTestGridBit(pRecord, 21, 0);
	dwBit13 = StepTestGridBit(pRecord, 21, 13);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 4))
	{
		if (((A3Q5RECORD *)pQuest->pQuestRecord)->bFlailPlaced)
			return;
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
		return;
	}
	if (dwBit0 == 1 && !QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)))
		return;
	if (pQuest->bState >= 6)
	{
		if (dwBit13 == 1)
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
		return;
	}
	if (!pQuest->bActive)
		return;
	nTable = sgnA3Q5NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 8)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static void __fastcall A3Q5ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	GAME *ptGame;
	DWORD dwLevelNew;
	DWORD dwLevelOld;
	UNIT *hPlayer;

	dwLevelNew = pqParam->dwLevelOld;
	dwLevelOld = pqParam->dwLevelNew;
	if (dwLevelOld == 82 && pQuest->bActive && !pQuest->bState)
	{
		pQuest->bState = 1;
		pQuest->pCallback[2] = A3Q5Activate;
	}
	if (dwLevelNew != 75)
		return;
	QuestsPlayerLeft(pQuest, pqParam);
	if (pQuest->bState <= 1 || pQuest->bState > 3)
		return;
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 4) == 1)
		return;
	if (pQuest->bStatus < 3)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 2, NULL, A3Q5SendStatus, FALSE);
	}
	if (QuestsGetRecordBit(pqParam->ptGame, 17, 13) == 1)
	{
#line 395
		QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
	}
	else
	{
#line 399
		QuestsSetState(pQuest, 5, D2_THIS_FILE, __LINE__);
	}
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q5FlagPlayer);
}

static void __fastcall A3Q5Activate(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q5RECORD *pQuestRecord;

	if ((WORD)UnitGetClass(pqParam->hEventUnit) != MONSTER_ORMUS)
		return;
	pQuestRecord = (A3Q5RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bStatus2Pending != 1)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A3Q5SendStatus, TRUE);
	pQuestRecord->bStatus2Pending = 0;
	pQuest->pCallback[2] = NULL;
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q5FlagPlayer);
}

static void __fastcall A3Q5NpcMessage(QUEST *pQuestInfo  , QUESTPARAM *pqParam )
{
	void *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	UNIT *hPlayer;

	wMessage = (WORD)pqParam->dwMessage;
	wNpcClass = (WORD)pqParam->dwNpcClass;
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, 21, 0) == 1)
		return;
	if (wNpcClass == MONSTER_ORMUS)
	{
		if (wMessage != 594)
			return;
		if (QuestsGetRecordBit(pqParam->ptGame, 17, 13) == 1)
		{
#line 432
			QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
		}
		else
		{
#line 436
			QuestsSetState(pQuestInfo, 3, D2_THIS_FILE, __LINE__);
		}
		((A3Q5RECORD *)pQuestInfo->pQuestRecord)->bStatus2Pending = 1;
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	if (wNpcClass != MONSTER_DECKARDCAIN_245)
		return;
	if (wMessage != 626)
		return;
	if (!StepTestGridBit(pRecord, 21, 4))
		return;
	if (StepTestGridBit(pRecord, 18, 0))
	{
		QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A3Q5_CODE_EYE);
		QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A3Q5_CODE_HEART);
		QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A3Q5_CODE_BRAIN);
		QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A3Q5_CODE_FLAIL1);
		QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A3Q5_CODE_FLAIL2);
	}
	if (StepTestGridBit(pRecord, 21, 13) && pQuestInfo->bState != 7)
	{
		QuestsSetRecordBit(pqParam->ptGame, 21, 13);
		pQuestInfo->bStatusFlags = 0;
		QuestsSetStatus(pQuestInfo, 13, NULL, A3Q5SendStatus, FALSE);
#line 462
		QuestsSetState(pQuestInfo, 7, D2_THIS_FILE, __LINE__);
	}
#line 465
	D2ASSERTCODE(pQuestInfo->pSequence);
	pQuestInfo->pSequence(pQuestInfo);
	QuestRecordSetBit(pRecord, 21, 0);
	QuestRecordClearBit(pRecord, 21, 4);
	QuestsPlayersAdd(&pQuestInfo->tPlayers, UnitGetId(pqParam->hPlayer));
	QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
}

static void __fastcall A3Q5PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QuestsPlayerDone(pQuest, pqParam);
}

static BYTE __fastcall A3Q5Sequence(QUEST *pQuestInfo  )
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState != 7 && pQuestInfo->bActive)
		return TRUE;
	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 501
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static void __fastcall A3Q5PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	UNIT *hPlayer;
	A3Q5RECORD *pQuestRecord;
	void *pRecord;

	pQuestRecord = (A3Q5RECORD *)pQuest->pQuestRecord;
	hPlayer = pqParam->hPlayer;
	pRecord = PlayerReadQuestRecord(pqParam->ptGame, hPlayer);
	if (StepTestGridBit(pRecord, 18, 0))
		pQuestRecord->bFlailPlaced = 1;
	if (StepTestGridBit(pRecord, 21, 0) == 1 || StepTestGridBit(pRecord, 21, 4) == 1)
	{
		QuestsSetRecordBit(pQuest->ptGame, 21, 13);
		pQuest->bActive = 0;
		return;
	}
	pQuestRecord->dwStarterDone = StepTestGridBit(pRecord, 17, 0);
	if (StepTestGridBit(pRecord, 21, 2))
	{
		if (StepTestGridBit(pRecord, 21, 3))
		{
			if (pQuestRecord->dwStarterDone)
			{
				pQuest->bState = 4;
				pQuest->bStatus = 3;
				return;
			}
			pQuest->bState = 5;
			pQuest->bStatus = 3;
		}
		else
		{
			if (pQuestRecord->dwStarterDone)
			{
				pQuest->bState = 2;
				pQuest->bStatus = 2;
				return;
			}
			pQuest->bState = 3;
			pQuest->bStatus = 2;
			return;
		}
	}
	else if (StepTestGridBit(pRecord, 21, 3))
	{
		if (pQuestRecord->dwStarterDone)
		{
			pQuest->bState = 4;
			pQuest->bStatus = 3;
			return;
		}
		pQuest->bState = 5;
		pQuest->bStatus = 3;
		return;
	}
}

static void __fastcall A3Q5UnitKilled(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q5RECORD *pQuestRecord;
	int nDropped;
	int nLevel;
	int i;

#line 913
	QuestsDebugMessage(pQuest->ptGame, "killed boss for quest", D2_THIS_FILE, __LINE__);
	pQuestRecord = (A3Q5RECORD *)pQuest->pQuestRecord;
	if (UnitGetClass(pqParam->hEventUnit) == A3Q5_MONSTER)
	{
		UnitSetFlag0(pqParam->hEventUnit, UNITFLAG0_NOTREASURE);
		return;
	}
	if (!pQuestRecord->bFlail1Dropped || !pQuestRecord->bCubeDropped)
	{
		pQuestRecord->nFlail1DropCount = 0;
		pQuestRecord->nCubeDropCount = 0;
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q5CountItems);
	}
	if (!pQuestRecord->bFlail1Dropped)
	{
		nDropped = 0;
		pqParam->hEventUnit->dwDropItemCode = A3Q5_CODE_FLAIL1;
		for (i = 0; i < pQuestRecord->nFlail1DropCount; i++)
		{
			if (ITEMSDropFromUnit(pQuest->ptGame, pqParam->hEventUnit, 7, &nLevel, NULL, -1, FALSE))
				nDropped++;
		}
		if (nDropped)
		{
			pQuestRecord->bFlail1Dropped = 1;
			A3Q2AddFlails(pQuest->ptGame, nDropped);
		}
	}
	else if (!pQuestRecord->bCubeDropped)
	{
		pQuestRecord->bCubeDropped = 1;
		pqParam->hEventUnit->dwDropItemCode = A3Q5_CODE_BOX;
		for (i = 0; i < pQuestRecord->nCubeDropCount; i++)
			ITEMSDropFromUnit(pQuest->ptGame, pqParam->hEventUnit, 2, &nLevel, NULL, -1, FALSE);
	}
	if (!pQuest->bActive)
		return;
	if (pQuestRecord->nMonstersLeft <= 0)
		return;
	if (--pQuestRecord->nMonstersLeft)
		return;
	pQuestRecord->dwField00New = UnitGetId(pqParam->hEventUnit);
	pQuest->bStatusFlags = 0;
	if (pQuestRecord->bFlailPlaced)
	{
#line 972
		QuestsSetState(pQuest, 7, D2_THIS_FILE, __LINE__);
		QuestsSetStatus(pQuest, 13, NULL, A3Q5SendStatus, TRUE);
	}
	else
	{
#line 977
		QuestsSetState(pQuest, 6, D2_THIS_FILE, __LINE__);
		QuestsSetStatus(pQuest, 4, NULL, A3Q5SendStatus, TRUE);
	}
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q5CreditInAct);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A3Q5FlagParty);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A3Q5FlagSeen);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A3Q5UnitEvent);
	QuestsSetRecordBit(pQuest->ptGame, 21, 13);
}

static BOOL __fastcall A3Q5CreditInAct(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	UNIT *hBoss;
	GAMEROOM *hBossRoom;
	GAMEROOM *hPlayerRoom;
	GAMEROOM **phNear;
	int dwNear;
	DWORD i;
	BOOL fNear;
	QUEST *pQuest;
	A3Q5RECORD *pBossRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	if (StepTestGridBit(pRecord, 21, 0))
		return FALSE;
	if (StepTestGridBit(pRecord, 21, 4))
		return FALSE;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) != 2)
		return FALSE;
	pQuest = QuestsFind(ptGame, 19);
	pBossRecord = (A3Q5RECORD *)pQuest->pQuestRecord;
	hBoss = SUnitFind(ptGame, UNIT_MONSTER, pBossRecord->dwField00New);
	if (hBoss == NULL)
		return FALSE;
	hBossRoom = UnitGetPathRoom(hBoss);
	if (hBossRoom == NULL)
		return FALSE;
	fNear = FALSE;
	if (hRoom != hBossRoom)
	{
		hPlayerRoom = UnitGetPathRoom(hUnit);
#line 223
		D2ASSERT(hPlayerRoom);
		DungeonRoomGetNear(hPlayerRoom, &phNear, &dwNear);
		for (i = 0; i < dwNear; i++)
		{
			if (phNear[i] == hBossRoom)
			{
				fNear = TRUE;
				break;
			}
		}
	}
	else
		fNear = TRUE;
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (!fNear)
		return FALSE;
	if (StepTestGridBit(pRecord, 18, 0))
		QuestRecordSetBit(pRecord, 21, 0);
	else
		QuestRecordSetBit(pRecord, 21, 4);
	QuestRecordSetBit(pRecord, 21, 13);
	return FALSE;
}

void __fastcall A3Q5Init(QUEST *pQuest  )
{
	A3Q5RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->bState = 0;
	pQuest->pStatusFilter = NULL;
	pQuest->ptNpcTables = sgtA3Q5Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->pCallback[8] = A3Q5UnitKilled;
	pQuest->pCallback[0] = A3Q5Talk;
	pQuest->pCallback[11] = A3Q5NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A3Q5ChangedLevel;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A3Q5PlayerStarted;
	pQuest->pCallback[10] = A3Q5PlayerLeft;
	pQuest->pSequence = A3Q5Sequence;
	pQuest->dwNextQuestId = 20;
	pQuest->eFilter = 21;
	pQuest->pActiveFilter = A3Q5Active;
	pQuest->bDoneStateMin = 6;
#line 1061
	pQuestRecord = (A3Q5RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A3Q5RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	memset(pQuestRecord, 0, sizeof(A3Q5RECORD));
	memset(pQuest->pQuestRecord, 0, sizeof(A3Q5RECORD));
}

BOOL __fastcall A3Q5FlagParty(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecordX;
	WORD wParty;

	pRecordX = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecordX, 21, 13))
		return FALSE;
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A3Q5FlagPartyMember, NULL);
	return FALSE;
}

BOOL __fastcall A3Q5FlagSeen(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 21, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 21, 4) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 21, 14);
	QuestsSendFlagInAct(hUnit, 19, 0);
	return FALSE;
}

BOOL __fastcall A3Q5UnitEvent(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecordX;
	pRecordX = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecordX, 21, 13))
		SUnitSetEvent(hUnit, 64, hUnit);
	return FALSE;
}

BOOL __fastcall A3Q5CountItems(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;
	A3Q5RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;
	void *pRecord;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL || !(dwLevelId = DungeonRoomGetLevelId(hRoom)) || DrlgGetActNum(dwLevelId) != 2 || !(pQuest = QuestsFind(ptGame, 19)))
		return FALSE;
	pQuestRecord = (A3Q5RECORD *)pQuest->pQuestRecord;
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecord, 18, 0) && !ITEMSFindByType(ptGame, hUnit, A3Q5_CODE_FLAIL1) && !ITEMSFindByType(ptGame, hUnit, A3Q5_CODE_FLAIL2))
		pQuestRecord->nFlail1DropCount++;
	if (!ITEMSFindByType(ptGame, hUnit, A3Q5_CODE_BOX))
		pQuestRecord->nCubeDropCount++;
	return FALSE;
}

BYTE __fastcall A3Q5IsFlailFree(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 19);
	if (pQuest)
		return ((A3Q5RECORD *)pQuest->pQuestRecord)->bFlailPlaced ? FALSE : TRUE;
	return TRUE;
}

BOOL __fastcall A3Q5TestLevel(GAME *ptGame  , UNIT *hUnit )
{
	QUEST *pQuest;
	GAMEROOM *hRoom;

	pQuest = QuestsFind(ptGame, 19);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom && DungeonRoomGetLevelId(hRoom) == 101)
		return FALSE;
	if (pQuest)
		return !((A3Q5RECORD *)pQuest->pQuestRecord)->bFlailPlaced;
	return FALSE;
}

BYTE __fastcall A3Q6Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (!StepTestGridBit(pPlayerRecord, 22, 0) && nNpcClass == MONSTER_ORMUS && pQuest->bState == 1)
		return TRUE;
	if (StepTestGridBit(pPlayerRecord, 22, 11))
		return TRUE;
	return FALSE;
}
