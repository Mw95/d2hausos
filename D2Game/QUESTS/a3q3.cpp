/* The statement logic of the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "..\\D2Game/Quests/a3q3.cpp"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/ObjMode.h"
#include "QUESTS.h"
#include "a3q3.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUNITNPC.h"

#define A3Q2_CODE_FLAIL2	540173937
#define A3Q2_CODE_EYE		544826737
#define A3Q2_CODE_HEART		544368753
#define A3Q2_CODE_BRAIN		544367217
#define A3Q3_CODE_GOLD		543452263
#define A3Q3_CODE_ITEM		540226407
#define A3Q3_CODE_RING		544106866
#define A3Q4_CODE_BIRD		540291943
#define A3Q4_CODE_FIGURINE	540291946

static QUESTNPCTABLE sgtA3Q3Npcs[8] =
{
	{ { { 253, 571, { 0, 0 }, 1 } }, 1 },
	{ { { 254, 572, { 0, 0 }, 2 }, { 255, 573, { 0, 0 }, 2 }, { 264, 574, { 0, 0 }, 2 },
		{ 252, 575, { 0, 0 }, 2 }, { 253, 576, { 0, 0 }, 2 }, { 245, 577, { 0, 0 }, 2 },
		{ 297, 578, { 0, 0 }, 2 } }, 7 },
	{ { { 254, 579, { 0, 0 }, 2 }, { 255, 580, { 0, 0 }, 2 }, { 264, 581, { 0, 0 }, 2 },
		{ 252, 582, { 0, 0 }, 2 }, { 253, 583, { 0, 0 }, 2 }, { 245, 584, { 0, 0 }, 2 },
		{ 297, 585, { 0, 0 }, 2 } }, 7 },
	{ { { 254, 586, { 0, 0 }, 2 }, { 255, 587, { 0, 0 }, 1 }, { 264, 588, { 0, 0 }, 2 },
		{ 253, 590, { 0, 0 }, 2 }, { 245, 591, { 0, 0 }, 2 }, { 297, 592, { 0, 0 }, 2 } }, 6 },
	{ { { 264, 588, { 0, 0 }, 2 }, { 254, 586, { 0, 0 }, 2 }, { 245, 591, { 0, 0 }, 2 },
		{ 297, 592, { 0, 0 }, 2 } }, 4 },
	{ { { 264, 588, { 0, 0 }, 2 }, { 252, 589, { 0, 0 }, 1 }, { 254, 586, { 0, 0 }, 2 },
		{ 245, 591, { 0, 0 }, 2 }, { 297, 592, { 0, 0 }, 2 } }, 5 },
	{ { { 255, 593, { 0, 0 }, 1 } }, 1 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA3Q3NpcTable[6] = { -1, 0, 1, 2, 3, 4 };

BOOL __fastcall A3Q2CountHeart(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A3Q2CountEye(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A3Q2CountBrain(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A3Q3StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
BYTE __fastcall A3Q3Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
void __fastcall A3Q3PartyFlag(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A3Q3Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A3Q3FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A3Q3SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A3Q3Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q3ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q3NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
static BOOL __fastcall A3Q3FlagGiven(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A3Q3ItemAcquired(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A3Q3Sequence(QUEST *pQuestInfo);
static void __fastcall A3Q3PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q3PlayerDropped(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q3PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
BYTE __fastcall A3Q3Timer(GAME *ptGame, QUEST *pQuest);
void __fastcall A3Q3UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);

void __fastcall A3Q2ObjectOperated(QUEST *pQuest  , UNIT *hLever)
{
	A3Q2RECORD *pQuestRecord;
	UNIT *hObject;
	OBJECTSTXT *ptObjectTxt;

	pQuestRecord = (A3Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bStairsPresent != 1)
		return;
	hObject = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->dwStairsId);
	if (hObject == NULL)
	{
		pQuestRecord->dwStairsMode = 2;
		return;
	}
	UnitSetMode(hObject, pQuestRecord->dwStairsMode);
	if (pQuestRecord->dwStairsMode == 2)
		return;
	pQuestRecord->dwStairsMode = 2;
	ptObjectTxt = ObjTblsGetObject(UnitGetClass(hObject));
	EventAdd(pQuest->ptGame, hObject, EVENT_MODEEND, ((DWORD)ptObjectTxt->FrameCnt[1] >> 8) + pQuest->ptGame->nFrame, 0, 0);
}

void __fastcall A3Q2InitSewerStairs(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A3Q2RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 16);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A3Q2RECORD *)pQuest->pQuestRecord;
	pQuestRecord->bStairsPresent = 1;
	pQuestRecord->dwStairsId = UnitGetId(ptInit->hObject);
	if (!pQuest->bActive)
	{
		UnitSetMode(ptInit->hObject, 2);
		return;
	}
	UnitSetMode(ptInit->hObject, pQuestRecord->dwStairsMode);
}

void __fastcall A3Q2InitSewerLever(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 16);
	if (pQuest && !pQuest->bActive)
		UnitSetMode(ptInit->hObject, 2);
}

void __fastcall A3Q2FlailMade(GAME *ptGame  , UNIT *hUnit )
{
	QUEST *pQuest;
	A3Q2RECORD *pQuestRecord;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecord, 18, 0))
		StepTestGridBit(pRecord, 18, 1);
	pQuest = QuestsFind(ptGame, 16);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A3Q2RECORD *)pQuest->pQuestRecord;
	pQuestRecord->nEyeCount--;
	pQuestRecord->nHeartCount--;
	pQuestRecord->nBrainCount--;
	pQuestRecord->nFlail1Count--;
	pQuestRecord->nFlail2Count++;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005b8740) */
void __fastcall A3Q2Nothing(GAME *ptGame, UNIT *hUnit, int nUnused)
{
}

static __inline void A3Q2CountWithout(GAME *ptGame, UNIT *hUnit, DWORD dwCode)
{
	QUEST *pQuest;

	if (ITEMSFindByType(ptGame, hUnit, dwCode))
		return;
	if (ITEMSFindByType(ptGame, hUnit, A3Q2_CODE_FLAIL2))
		return;
	pQuest = QuestsFind(ptGame, 16);
	if (pQuest)
		((A3Q2RECORD *)pQuest->pQuestRecord)->nDropCount++;
}

BOOL __fastcall A3Q2NoFlail(GAME *ptGame  , UNIT *hUnit )
{
	return ITEMSFindByType(ptGame, hUnit, A3Q2_CODE_FLAIL2) == NULL;
}

int __fastcall A3Q2OperateHeartChest(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A3Q2RECORD *pQuestRecord;
	int nLevel;
	int nGold;
	int i;

	if (!(!QuestsOperateObject(pObjectParam)))
	{
		nGold = SeedRoll(QuestsGetSeed(pObjectParam->ptGame), 5) + 5;
		for (i = 0; i < nGold; i++)
			SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, A3Q3_CODE_GOLD, 2);
		pObjectParam->hObject->dwDropItemCode = A3Q2_CODE_HEART;
		pQuest = QuestsFind(pObjectParam->ptGame, 16);
		if (pQuest)
		{
			pQuestRecord = (A3Q2RECORD *)pQuest->pQuestRecord;
			pQuestRecord->nDropCount = 0;
			SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hPlayer, A3Q2CountHeart);
			for (i = 0; i < pQuestRecord->nDropCount; i++)
			{
				if (ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, TRUE))
				{
					pQuestRecord->bHeartDropped = 1;
					pQuestRecord->nHeartCount++;
				}
			}
		}
		ObjectDropOne(pObjectParam, 4);
		return 0;
	}
	return 0;
}

BOOL __fastcall A3Q2CountHeart(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	A3Q2CountWithout(ptGame, hUnit, A3Q2_CODE_HEART);
	return FALSE;
}

int __fastcall A3Q2OperateEyeChest(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A3Q2RECORD *pQuestRecord;
	int nLevel;
	int nGold;
	int i;

	if (!(!QuestsOperateObject(pObjectParam)))
	{
		nGold = SeedRoll(QuestsGetSeed(pObjectParam->ptGame), 5) + 5;
		for (i = 0; i < nGold; i++)
			SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, A3Q3_CODE_GOLD, 2);
		pObjectParam->hObject->dwDropItemCode = A3Q2_CODE_EYE;
		pQuest = QuestsFind(pObjectParam->ptGame, 16);
		if (pQuest)
		{
			pQuestRecord = (A3Q2RECORD *)pQuest->pQuestRecord;
			pQuestRecord->nDropCount = 0;
			SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hPlayer, A3Q2CountEye);
			for (i = 0; i < pQuestRecord->nDropCount; i++)
			{
				if (ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, TRUE))
				{
					pQuestRecord->bEyeDropped = 1;
					pQuestRecord->nEyeCount++;
				}
			}
		}
		ObjectDropOne(pObjectParam, 4);
		return 0;
	}
	return 0;
}

BOOL __fastcall A3Q2CountEye(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	A3Q2CountWithout(ptGame, hUnit, A3Q2_CODE_EYE);
	return FALSE;
}

int __fastcall A3Q2OperateBrainChest(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A3Q2RECORD *pQuestRecord;
	int nLevel;
	int nGold;
	int i;

	if (!(!QuestsOperateObject(pObjectParam)))
	{
		nGold = SeedRoll(QuestsGetSeed(pObjectParam->ptGame), 5) + 5;
		for (i = 0; i < nGold; i++)
			SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, A3Q3_CODE_GOLD, 2);
		pObjectParam->hObject->dwDropItemCode = A3Q2_CODE_BRAIN;
		pQuest = QuestsFind(pObjectParam->ptGame, 16);
		if (pQuest)
		{
			pQuestRecord = (A3Q2RECORD *)pQuest->pQuestRecord;
			pQuestRecord->nDropCount = 0;
			SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hPlayer, A3Q2CountBrain);
			for (i = 0; i < pQuestRecord->nDropCount; i++)
			{
				if (ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, TRUE))
				{
					pQuestRecord->bBrainDropped = 1;
					pQuestRecord->nBrainCount++;
				}
			}
		}
		ObjectDropOne(pObjectParam, 4);
		return 0;
	}
	return 0;
}

BOOL __fastcall A3Q2CountBrain(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	A3Q2CountWithout(ptGame, hUnit, A3Q2_CODE_BRAIN);
	return FALSE;
}

void __fastcall A3Q2AddFlails(GAME *ptGame, int nCount)
{
	QUEST *pQuest;
	A3Q2RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 16);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A3Q2RECORD *)pQuest->pQuestRecord;
	pQuestRecord->nFlail1Count += nCount;
	pQuestRecord->bFlail1Dropped = 1;
}

BYTE __fastcall A3Q3StatusFilter(QUEST *pQuest  , UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	A3Q3RECORD *pQuestRecord;

	if (!StepTestGridBit(pPlayerRecord, 15, 0))
	{
		*pbStatus = 0;
		return TRUE;
	}
	if (StepTestGridBit(pPlayerRecord, 19, 0))
	{
		if (StepTestGridBit(pPlayerRecord, 19, 13))
			*pbStatus = 13;
		else
			*pbStatus = 11;
		return TRUE;
	}
	pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
	*pbStatus = 0;
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q3_CODE_ITEM))
	{
		*pbStatus = 4;
		return TRUE;
	}
	if (pQuestRecord->bItemLost)
	{
		if (pQuest->ptGame->bGameType == 3)
			*pbStatus = 8;
		else
			*pbStatus = 7;
		return TRUE;
	}
	if (StepTestGridBit(pPlayerRecord, 19, 6))
	{
		if (!StepTestGridBit(pPlayerRecord, 19, 8))
			*pbStatus = 6;
		if (!StepTestGridBit(pPlayerRecord, 19, 7))
			*pbStatus = 5;
		return TRUE;
	}
	if (StepTestGridBit(pPlayerRecord, 19, 4))
	{
		if (pQuestRecord->bItemDropped == 1)
			*pbStatus = 3;
		else
			*pbStatus = 2;
		return TRUE;
	}
	if (StepTestGridBit(pPlayerRecord, 19, 3))
	{
		*pbStatus = 2;
		return TRUE;
	}
	if (StepTestGridBit(pPlayerRecord, 19, 2))
	{
		*pbStatus = 1;
		return TRUE;
	}
	return TRUE;
}

BYTE __fastcall A3Q3Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (StepTestGridBit(pPlayerRecord, 19, 0))
		return FALSE;
	if (nNpcClass == MONSTER_HRATLI)
	{
		if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q3_CODE_ITEM))
			return FALSE;
		if (pQuest->bState == 1) return TRUE;
	}
	if (nNpcClass == MONSTER_ORMUS)
	{
		if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q3_CODE_ITEM))
			return TRUE;
		if (!StepTestGridBit(pPlayerRecord, 19, 6))
			return FALSE;
		if (!StepTestGridBit(pPlayerRecord, 19, 8)) return TRUE;
	}
	if (nNpcClass == MONSTER_ASHEARA)
	{
		if (!StepTestGridBit(pPlayerRecord, 19, 6))
			return FALSE;
		if (!StepTestGridBit(pPlayerRecord, 19, 7)) return TRUE;
	}
	return FALSE;
}

void __fastcall A3Q3PartyFlag(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;

	if (!QuestsFind(ptGame, 17))
		return;
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 19, 0))
		return;
	if (StepTestGridBit(pRecord, 19, 6))
		return;
	if (StepTestGridBit(pRecord, 19, 8))
		return;
	if (StepTestGridBit(pRecord, 19, 7))
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) != 2)
		return;
	QuestRecordSetBit(pRecord, 19, 6);
}

static void __fastcall A3Q3Activate(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q3RECORD *pQuestRecord;
	WORD wNpcClass;

	wNpcClass = (WORD)UnitGetClass(pqParam->hEventUnit);
	pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
	if (wNpcClass == MONSTER_HRATLI)
	{
		if (pQuestRecord->bStatus2Pending != 1)
			return;
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 2, NULL, A3Q3SendStatus, TRUE);
		pQuestRecord->bStatus2Pending = 0;
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q3FlagPlayer);
		return;
	}
	if (wNpcClass == MONSTER_ORMUS && pQuestRecord->bItemHandedIn)
	{
		pQuestRecord->bItemHandedIn = 0;
		pQuestRecord->bOpenGatePending = 1;
	}
}

static BOOL __fastcall A3Q3FlagPlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 19, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 19, 6) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 17);
	if (pQuest == NULL)
		return FALSE;
	if (ITEMSFindByType(ptGame, hUnit, A3Q3_CODE_ITEM))
	{
		QuestRecordSetBit(pRecord, 19, 5);
		return FALSE;
	}
	if (((A3Q3RECORD *)pQuest->pQuestRecord)->bItemDropped)
	{
		QuestRecordSetBit(pRecord, 19, 4);
		if (StepTestGridBit(pRecord, 19, 3))
			return FALSE;
		QuestRecordSetBit(pRecord, 19, 2);
		return FALSE;
	}
	if (pQuest->bState == 2)
		QuestRecordSetBit(pRecord, 19, 3);
	return FALSE;
}

static BOOL __fastcall A3Q3SendStatus(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 19, 0) || StepTestGridBit(pRecord, 19, 15)) && !StepTestGridBit(pRecord, 19, 13) && !StepTestGridBit(pRecord, 19, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 17);
	return FALSE;
}

static void __fastcall A3Q3Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	int nNpcClass;
	int nTable;
	BOOL fNo8;
	BOOL fNo7;
	DWORD dwBit0;
	UNIT *hItem;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	dwBit0 = StepTestGridBit(pRecord, 19, 0);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	if (dwBit0 == 1)
	{
		if (QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)))
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
		return;
	}
	hItem = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q3_CODE_ITEM);
	if (hItem && StepTestGridBit(pRecord, 19, 5) && !StepTestGridBit(pRecord, 19, 8))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
		return;
	}
	if (StepTestGridBit(pRecord, 19, 6))
	{
		fNo8 = !StepTestGridBit(pRecord, 19, 8);
		fNo7 = !StepTestGridBit(pRecord, 19, 7);
		if (nNpcClass == MONSTER_ASHEARA)
		{
			if (fNo7)
			{
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
				return;
			}
		}
		else if (nNpcClass == MONSTER_ORMUS && fNo8)
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
			return;
		}
		else if (fNo7)
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
			return;
		}
		if (fNo8)
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
		return;
	}
	if (StepTestGridBit(pRecord, 19, 5))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
		return;
	}
	if (pQuest->bState >= 4)
		return;
	if (hItem)
		return;
	nTable = sgnA3Q3NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 8)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static void __fastcall A3Q3ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	GAME *ptGame;
	DWORD dwLevelNew;
	DWORD dwLevelOld;
	UNIT *hPlayer;

	dwLevelNew = pqParam->dwLevelOld;
	dwLevelOld = pqParam->dwLevelNew;
	if (dwLevelOld == 78 && pQuest->bActive && !pQuest->bState)
		pQuest->bState = 1;
	if (dwLevelNew != 75)
		return;
	QuestsPlayerLeft(pQuest, pqParam);
	if (pQuest->bState == 2)
	{
		hPlayer = pqParam->hPlayer;
		ptGame = pqParam->ptGame;
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
			return;
		if (StepTestGridBit(pRecord, pQuest->eFilter, 15) == 1)
			return;
#line 482
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q3FlagPlayer);
		return;
	}
	if (pQuest->bState == 5)
		pQuest->bCallbacksEnabled = 0;
}

static void __fastcall A3Q3NpcMessage(QUEST *pQuestInfo  , QUESTPARAM *pqParam )
{
	A3Q3RECORD *pQuestRecord;
	void *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	WORD wParty;
	GAME *ptGame;
	UNIT *hPlayer;
	int nItemLevel;

	wMessage = (WORD)pqParam->dwMessage;
	wNpcClass = (WORD)pqParam->dwNpcClass;
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, 19, 0) == 1)
		return;
	if (wNpcClass == MONSTER_ORMUS)
	{
		if (wMessage == 587)
		{
			if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q3_CODE_ITEM) && StepTestGridBit(pRecord, 19, 5) && !StepTestGridBit(pRecord, 19, 8))
			{
				pQuestRecord = (A3Q3RECORD *)pQuestInfo->pQuestRecord;
				pQuestRecord->bItemHandedIn = 1;
				QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A3Q3_CODE_ITEM);
				((A3Q3RECORD *)pQuestInfo->pQuestRecord)->nItemCount--;
				QuestRecordSetBit(pRecord, 19, 6);
				wParty = SUnitGetParty(pqParam->hPlayer);
				if (wParty != 65535)
					PartyForEach(pQuestInfo->ptGame, wParty, A3Q3PartyFlag, NULL);
				SUnitIterate(pQuestInfo->ptGame, UNIT_PLAYER, NULL, A3Q3FlagGiven);
			}
			if (pQuestInfo->bActive)
				QuestsSetRecordBit(pqParam->ptGame, 19, 13);
			pQuestInfo->bStatusFlags = 0;
			QuestsSetStatus(pQuestInfo, 13, NULL, A3Q3SendStatus, FALSE);
			if (!pQuestInfo->bActive)
				return;
			if (pQuestInfo->bState == 5)
				return;
#line 621
			QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
#line 622
			D2ASSERTCODE(pQuestInfo->pSequence);
			pQuestInfo->pSequence(pQuestInfo);
			return;
		}
		if (wMessage != 593)
			return;
		if (!StepTestGridBit(pRecord, 19, 6))
			return;
		if (StepTestGridBit(pRecord, 19, 8))
			return;
		QuestRecordSetBit(pRecord, 19, 8);
		nItemLevel = 21;
		switch (pqParam->ptGame->bDifficultyLevel)
		{
		case 1:
			nItemLevel = 35;
			break;
		case 2:
			nItemLevel = 75;
			break;
		}
		QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, A3Q3_CODE_RING, nItemLevel, 6, TRUE);
		if (!StepTestGridBit(pRecord, 19, 7))
			return;
		QuestRecordSetBit(pRecord, 19, 13);
		QuestRecordSetBit(pRecord, 19, 0);
		QuestsPlayersAdd(&pQuestInfo->tPlayers, UnitGetId(pqParam->hPlayer));
		return;
	}
	if (wNpcClass == MONSTER_HRATLI)
	{
		if (wMessage != 571)
			return;
#line 659
		QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
		((A3Q3RECORD *)pQuestInfo->pQuestRecord)->bStatus2Pending = 1;
		return;
	}
	if (wNpcClass != MONSTER_ASHEARA)
		return;
	if (wMessage != 589)
		return;
	if (StepTestGridBit(pRecord, 19, 7))
		return;
	QuestRecordSetBit(pRecord, 19, 7);
	SUnitNpcGiveHire(pQuestInfo->ptGame, pqParam->hPlayer, 252);
	if (!StepTestGridBit(pRecord, 19, 8))
		return;
	QuestRecordSetBit(pRecord, 19, 13);
	QuestRecordSetBit(pRecord, 19, 0);
	QuestsPlayersAdd(&pQuestInfo->tPlayers, UnitGetId(pqParam->hPlayer));
}

static BOOL __fastcall A3Q3FlagGiven(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecord, 19, 0) && !StepTestGridBit(pRecord, 19, 6) && !StepTestGridBit(pRecord, 19, 8) && !StepTestGridBit(pRecord, 19, 7) && !ITEMSFindByType(ptGame, hUnit, A3Q3_CODE_ITEM))
		QuestRecordSetBit(pRecord, 19, 14);
	return FALSE;
}

static void __fastcall A3Q3ItemAcquired(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	ITEMSTXT *ptItemStats;
	void *pRecord;
	GAME *ptGame;
	UNIT *hPlayer;

#line 693
	QuestsDebugMessage(pQuest->ptGame, "ginbinn acquired", D2_THIS_FILE, __LINE__);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(pqParam->hEventUnit));
	if (pQuest->bActive && ptItemStats->code == A3Q3_CODE_ITEM)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 4, NULL, A3Q3SendStatus, TRUE);
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (!StepTestGridBit(pRecord, 19, 9))
		{
			QuestRecordSetBit(pRecord, 19, 9);
			SUnitSetEvent(pqParam->hPlayer, 65, pqParam->hPlayer);
		}
#line 710
		QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 3, NULL, A3Q3SendStatus, TRUE);
	}
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q3FlagPlayer);
}

static BYTE __fastcall A3Q3Sequence(QUEST *pQuestInfo  )
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState != 5 && pQuestInfo->bActive)
	{
		if (!pQuestInfo->bState)
			pQuestInfo->bState = 1;
		return TRUE;
	}
	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 732
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static void __fastcall A3Q3PlayerJoined(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q3RECORD *pQuestRecord;

	pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q3_CODE_ITEM))
		pQuestRecord->nItemCount++;
	if (pQuestRecord->bItemLost && pQuestRecord->nItemCount == 1)
		pQuestRecord->bItemLost = 0;
}

static void __fastcall A3Q3PlayerDropped(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q3RECORD *pQuestRecord;

	pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
	if (ITEMSGetTypeCode(pqParam->hEventUnit) != A3Q3_CODE_ITEM)
		return;
	if (--pQuestRecord->nItemCount)
		return;
	if (!pQuestRecord->bItemDropped)
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bState >= 5)
		return;
	pQuestRecord->bItemLost = 1;
}

static void __fastcall A3Q3PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q3RECORD *pQuestRecord;
	void *pRecord;
	UNIT *hItem;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	hItem = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q3_CODE_ITEM);
	pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
	if (hItem)
		pQuestRecord->nItemCount++;
	if (!StepTestGridBit(pRecord, 19, 0))
	{
		if (hItem)
		{
			pQuest->bStatus = 4;
			pQuest->bState = 4;
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q3FlagPlayer);
			return;
		}
		if (StepTestGridBit(pRecord, 19, 6) == 1)
		{
			pQuestRecord->dwAltarMode = 2;
			pQuest->bState = 5;
			if (!StepTestGridBit(pRecord, 19, 7))
			{
				pQuest->bStatus = 5;
				return;
			}
			if (!StepTestGridBit(pRecord, 19, 8))
			{
				pQuest->bStatus = 6;
				return;
			}
			QuestRecordSetBit(pRecord, 19, 0);
			pQuest->bActive = 0;
			return;
		}
		if (StepTestGridBit(pRecord, 19, 5) == 1)
		{
			pQuest->bState = 3;
			pQuest->bStatus = 2;
		}
		if (StepTestGridBit(pRecord, 19, 4) == 1 || StepTestGridBit(pRecord, 19, 3) == 1)
		{
			pQuest->bState = 2;
			pQuest->bStatus = 2;
			return;
		}
		if (StepTestGridBit(pRecord, 19, 2) == 1)
		{
			pQuest->bState = 3;
			pQuest->bStatus = 1;
		}
	}
	else
		pQuestRecord->dwAltarMode = 2;
}

void __fastcall A3Q3Init(QUEST *pQuest  )
{
	A3Q3RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->bState = 0;
	pQuest->ptNpcTables = sgtA3Q3Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->eFilter = 19;
	pQuest->pActiveFilter = A3Q3Active;
	pQuest->bDoneStateMin = 4;
	pQuest->pStatusFilter = A3Q3StatusFilter;
	pQuest->pSequence = A3Q3Sequence;
	pQuest->dwNextQuestId = 15;
	pQuest->pCallback[4] = A3Q3ItemAcquired;
	pQuest->pCallback[0] = A3Q3Talk;
	pQuest->pCallback[11] = A3Q3NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A3Q3ChangedLevel;
	pQuest->pCallback[2] = A3Q3Activate;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A3Q3PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A3Q3PlayerJoined;
	pQuest->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM] = A3Q3PlayerDropped;
#line 916
	pQuestRecord = (A3Q3RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A3Q3RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	memset(pQuestRecord, 0, sizeof(A3Q3RECORD));
	pQuestRecord->dwAltarMode = 0;
}

void __fastcall A3Q3InitGidbinnDecoy(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A3Q3RECORD *pQuestRecord;
	UNIT *hBoss;
	GAME *ptGame;
	GAMEROOM *hRoom;

	pQuest = QuestsFind(ptInit->ptGame, 17);
	if (pQuest && pQuest->bActive)
	{
		pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
		pQuestRecord->bDecoyPresent = 1;
		pQuestRecord->nDecoyX = ptInit->nX;
		pQuestRecord->nDecoyY = ptInit->nY;
		if (!pQuestRecord->bObjectOperated)
			return;
		if (pQuestRecord->bBossSpawned)
			return;
		hRoom = ptInit->hRoom;
		ptGame = ptInit->ptGame;
		pQuestRecord->bSpawningBoss = 1;
		hBoss = MonsterUniqueSpawnBoss(ptGame, hRoom, NULL, 407, TRUE, 0, 0, TRUE);
		if (hBoss)
		{
			pQuestRecord->bObjectOperated = 0;
			pQuestRecord->bBossSpawned = 1;
			pQuestRecord->dwBossId = UnitGetId(hBoss);
		}
		pQuestRecord->bSpawningBoss = 0;
		return;
	}
	if (pQuest)
	{
		UnitSetMode(ptInit->hObject, 2);
		return;
	}
	UnitSetMode(ptInit->hObject, 2);
}

int __fastcall A3Q3OperateObject(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A3Q3RECORD *pQuestRecord;
	OBJECTSTXT *ptObjectTxt;

	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	if (StepTestGridBit(PlayerReadQuestRecord(pObjectParam->ptGame, pObjectParam->hPlayer), 19, 0) || StepTestGridBit(PlayerReadQuestRecord(pObjectParam->ptGame, pObjectParam->hPlayer), 19, 7) || StepTestGridBit(PlayerReadQuestRecord(pObjectParam->ptGame, pObjectParam->hPlayer), 19, 8))
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return 0;
	}
	pQuest = QuestsFind(pObjectParam->ptGame, 17);
	if (pQuest && pQuest->bActive)
	{
		if (!pQuest->bState)
			pQuest->bState = 1;
		pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
		UnitSetMode(pObjectParam->hObject, 1);
		ptObjectTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, ((DWORD)ptObjectTxt->FrameCnt[1] >> 8) + pObjectParam->ptGame->nFrame, 0, 0);
		pQuestRecord->bObjectOperated = 1;
		if (!pQuestRecord->bTimerPending)
		{
			pQuestRecord->bTimerPending = 1;
			QuestsAddTimer(pQuest, A3Q3Timer, 7);
		}
	}
	return 0;
}

BYTE __fastcall A3Q3Timer(GAME *ptGame  , QUEST *pQuest )
{
	A3Q3RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMEROOM **phNear;
	int dwNear;
	DWORD i;
	UNIT *hUnit;
	UNIT *hBoss;

	pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
	pQuestRecord->bTimerPending = 0;
	if (pQuestRecord->bDecoyPresent != 1 || !pQuestRecord->bObjectOperated || pQuestRecord->bBossSpawned || ptGame->ptAct[2] == NULL)
		return TRUE;
	hRoom = DungeonActFindRoomByPoint(ptGame->ptAct[2], pQuestRecord->nDecoyX, pQuestRecord->nDecoyY);
	if (hRoom == NULL)
		return TRUE;
	DungeonRoomGetNear(hRoom, &phNear, &dwNear);
	for (i = 0; i < dwNear; i++)
	{
		for (hUnit = phNear[i]->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
		{
			if (UnitGetType(hUnit) == UNIT_PLAYER)
			{
				pQuestRecord->bSpawningBoss = 1;
				hBoss = MonsterUniqueSpawnBoss(ptGame, hRoom, NULL, 407, TRUE, 0, 0, TRUE);
				if (hBoss)
				{
					pQuestRecord->bObjectOperated = 0;
					pQuestRecord->bBossSpawned = 1;
					pQuestRecord->dwBossId = UnitGetId(hBoss);
				}
				pQuestRecord->bSpawningBoss = 0;
				pQuest->pCallback[8] = A3Q3UnitKilled;
				return TRUE;
			}
		}
	}
	return TRUE;
}

BYTE __fastcall A3Q3IsSpawningBoss(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 17);
	if (pQuest)
		return ((A3Q3RECORD *)pQuest->pQuestRecord)->bSpawningBoss;
	return FALSE;
}

void __fastcall A3Q3UnitKilled(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A3Q3RECORD *pQuestRecord;
	int nLevel;

#line 991
	QuestsDebugMessage(pQuest->ptGame, "killed boss for quest", D2_THIS_FILE, __LINE__);
	pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->bBossSpawned)
		return;
	if (!pQuest->bActive)
		return;
	if (!MonsterUniqueTestFlags(pqParam->hEventUnit, MONUNIQUE_SUPER | MONUNIQUE_CHAMPION | MONUNIQUE_UNIQUE) && !MonsterRegionUnitIsBoss(0, pqParam->hEventUnit))
		return;
	pqParam->hEventUnit->dwDropItemCode = A3Q3_CODE_ITEM;
	if (ITEMSDropFromUnit(pQuest->ptGame, pqParam->hEventUnit, 2, &nLevel, NULL, -1, FALSE))
	{
		pQuestRecord->bItemDropped = 1;
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A3Q3FlagPlayer);
		pQuest->pCallback[8] = NULL;
		return;
	}
	pQuestRecord->bBossSpawned = 0;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005b9c50) */
BYTE __fastcall A3Q3GetBossId(GAME *ptGame, DWORD *pdwBossId)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 17);
	if (pQuest && pQuest->bActive && ((A3Q3RECORD *)pQuest->pQuestRecord)->bBossSpawned)
	{
		*pdwBossId = ((A3Q3RECORD *)pQuest->pQuestRecord)->dwBossId;
		return TRUE;
	}
	return FALSE;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005b9c80) */
void __fastcall A3Q3BossGone(QUEST *pQuest, UNIT *hUnit)
{
	A3Q3RECORD *pQuestRecord;

	pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bBossSpawned == 1 && pQuestRecord->dwBossId == UnitGetId(hUnit))
		pQuestRecord->bBossSpawned = 0;
}

BOOL __fastcall A3Q3GetSpot(GAME *ptGame  , GAMECOORD *ptCoord)
{
	QUEST *pQuest;
	A3Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 17);
	if (pQuest) {
		pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
		if (!pQuestRecord->bOpenGatePending)
			return FALSE;
		ptCoord->dwX = pQuestRecord->nAltarX;
		ptCoord->dwY = pQuestRecord->nAltarY;
		return TRUE; }
	return FALSE;
}

void __fastcall A3Q3OpenGate(GAME *ptGame  )
{
	QUEST *pQuest;
	A3Q3RECORD *pQuestRecord;
	UNIT *hObject;
	OBJECTSTXT *ptObjectTxt;

	pQuest = QuestsFind(ptGame, 17);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
	pQuestRecord->bOpenGatePending = 0;
	hObject = SUnitFind(ptGame, UNIT_OBJECT, pQuestRecord->dwAltarId);
	if (hObject == NULL)
		return;
	UnitSetMode(hObject, 1);
	ptObjectTxt = ObjTblsGetObject(UnitGetClass(hObject));
	EventAdd(ptGame, hObject, EVENT_MODEEND, ((DWORD)ptObjectTxt->FrameCnt[1] >> 8) + ptGame->nFrame + 1, 0, 0);
	pQuestRecord->dwAltarMode = 2;
}

void __fastcall A3Q3InitGidbinnAltar(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A3Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 17);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A3Q3RECORD *)pQuest->pQuestRecord;
	pQuestRecord->dwAltarId = UnitGetId(ptInit->hObject);
	pQuestRecord->nAltarX = ptInit->nX;
	pQuestRecord->nAltarY = ptInit->nY;
	UnitSetMode(ptInit->hObject, pQuestRecord->dwAltarMode);
}

BYTE __fastcall A3Q4Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (StepTestGridBit(pPlayerRecord, 20, 0))
		return FALSE;
	if (StepTestGridBit(pPlayerRecord, 20, 1))
		return FALSE;
	if (nNpcClass == MONSTER_ALKOR)
	{
		if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q4_CODE_BIRD))
			return TRUE;
		if (StepTestGridBit(pPlayerRecord, 20, 1))
			return TRUE;
	}
	if (nNpcClass == MONSTER_MESHIF_264)
	{
		if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q4_CODE_FIGURINE))
			return TRUE;
	}
	if (nNpcClass == MONSTER_DECKARDCAIN_245)
	{
		if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q4_CODE_FIGURINE) && !StepTestGridBit(pPlayerRecord, 20, 2))
			return TRUE;
		if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q4_CODE_BIRD) && !StepTestGridBit(pPlayerRecord, 20, 4))
			return TRUE;
	}
	return FALSE;
}
