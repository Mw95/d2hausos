/* The statement logic of A2Q3IsObjectOperated and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "..\\D2Game/Quests/a2q3.cpp"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/Items.h"
#include "../OBJECTS/ObjMode.h"
#include "QUESTS.h"
#include "a2q3.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"

#define A2Q2_CODE_STAFF		544502632
#define A2Q2_CODE_BOX		544763746
#define A2Q2_CODE_SCROLL	540111476
#define A2Q2_CODE_AMULET	544237942
#define A2Q2_CODE_SHAFT		543585133
#define A2Q2_CODE_GOLD		543452263

static QUESTNPCTABLE sgtA2Q3Npcs[6] =
{
	{ { { 176, 344, { 0, 0 }, 2 }, { 175, 343, { 0, 0 }, 2 }, { 198, 341, { 0, 0 }, 2 },
		{ 199, 342, { 0, 0 }, 2 }, { 177, 348, { 0, 0 }, 1 }, { 202, 347, { 0, 0 }, 2 },
		{ 244, 350, { 0, 0 }, 2 }, { 210, 349, { 0, 0 }, 2 }, { 200, 345, { 0, 0 }, 2 },
		{ 201, 340, { 0, 0 }, 2 }, { 178, 346, { 0, 0 }, 2 } }, 11 },
	{ { { 176, 344, { 0, 0 }, 2 }, { 175, 343, { 0, 0 }, 2 }, { 198, 341, { 0, 0 }, 2 },
		{ 199, 342, { 0, 0 }, 2 }, { 177, 348, { 0, 0 }, 2 }, { 202, 347, { 0, 0 }, 2 },
		{ 244, 350, { 0, 0 }, 2 }, { 210, 349, { 0, 0 }, 2 }, { 200, 345, { 0, 0 }, 2 },
		{ 201, 340, { 0, 0 }, 2 }, { 178, 346, { 0, 0 }, 2 } }, 11 },
	{ { { 176, 361, { 0, 0 }, 2 }, { 175, 353, { 0, 0 }, 2 }, { 198, 352, { 0, 0 }, 2 },
		{ 199, 359, { 0, 0 }, 2 }, { 177, 358, { 0, 0 }, 2 }, { 202, 357, { 0, 0 }, 2 },
		{ 244, 360, { 0, 0 }, 2 }, { 210, 355, { 0, 0 }, 2 }, { 201, 351, { 0, 0 }, 2 },
		{ 200, 354, { 0, 0 }, 2 }, { 178, 356, { 0, 0 }, 2 } }, 11 },
	{ { { 176, 368, { 0, 0 }, 1 }, { 175, 366, { 0, 0 }, 1 }, { 198, 363, { 0, 0 }, 1 },
		{ 199, 364, { 0, 0 }, 1 }, { 177, 371, { 0, 0 }, 1 }, { 202, 370, { 0, 0 }, 1 },
		{ 244, 372, { 0, 0 }, 1 }, { 210, 367, { 0, 0 }, 1 }, { 200, 365, { 0, 0 }, 1 },
		{ 201, 362, { 0, 0 }, 1 } }, 10 },
	{ { { 176, 368, { 0, 0 }, 2 }, { 175, 366, { 0, 0 }, 2 }, { 198, 363, { 0, 0 }, 2 },
		{ 201, 362, { 0, 0 }, 2 }, { 199, 364, { 0, 0 }, 2 }, { 177, 371, { 0, 0 }, 2 },
		{ 202, 370, { 0, 0 }, 2 }, { 210, 367, { 0, 0 }, 2 }, { 200, 365, { 0, 0 }, 2 },
		{ 178, 369, { 0, 0 }, 2 } }, 10 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA2Q3NpcTable[6] = { -1, 0, 1, 2, 3, 0 };

BOOL __fastcall A2Q2CountScroll(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A2Q2CountShaft(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A2Q2CountBox(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall A2Q3PartyCredit(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A2Q3Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
BOOL __fastcall A2Q3SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A2Q3SendAltCycle(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A2Q3NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
static void __fastcall A2Q3PlayerDone(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q3Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A2Q3ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A2Q3Timer(GAME *ptGame, QUEST *pQuest);
static BYTE __fastcall A2Q3Sequence(QUEST *pQuestInfo);
static BOOL __fastcall A2Q3UpdatePlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A2Q3PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A2Q3FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A2Q3CreditParty(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A2Q3SendUsualCycle(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A2Q3CreditInLevel(GAME *ptGame, UNIT *hUnit, void *pArg);
static BYTE __fastcall A2Q3DoneTimer(GAME *ptGame, QUEST *pQuest);
static BOOL __fastcall A2Q3PlayerEvent(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A2Q3CountAmulet(GAME *ptGame, UNIT *hUnit, void *pArg);

void __fastcall A2Q6ForceStatus(QUEST *pQuest, char bClear);

void __fastcall A2Q2PlayerJoined(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A2Q2RECORD *pRecord;

	pRecord = (A2Q2RECORD *)pQuest->pQuestRecord;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_SHAFT))
		pRecord->nShaftCount++;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_AMULET))
		pRecord->nAmuletCount++;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_BOX))
		pRecord->nCubeCount++;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A2Q2_CODE_STAFF))
		pRecord->nStaffCount++;
	if (!pRecord->bMissingReported)
		return;
	if (pRecord->nStaffCount <= 0)
	{
		if (!pRecord->nCubeCount || !pRecord->nAmuletCount || !pRecord->nShaftCount)
			return;
	}
	A2Q6ForceStatus(pQuest, TRUE);
}

void __fastcall A2Q2PlayerDropped(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A2Q2RECORD *pRecord;
	QUEST *pQuest10;
	BOOL fMissing;

	pRecord = (A2Q2RECORD *)pQuest->pQuestRecord;
	switch (ITEMSGetTypeCode(pqParam->hEventUnit))
	{
	case A2Q2_CODE_AMULET:
		pRecord->nAmuletCount--;
		break;
	case A2Q2_CODE_SHAFT:
		pRecord->nShaftCount--;
		break;
	case A2Q2_CODE_STAFF:
		pRecord->nStaffCount--;
		break;
	case A2Q2_CODE_BOX:
		pRecord->nCubeCount--;
		break;
	}
	if (pRecord->bMissingReported || pRecord->nStaffCount)
		return;
	fMissing = FALSE;
	if (pRecord->bCubeDropped && !pRecord->nCubeCount)
		fMissing = TRUE;
	else
	{
		if (!pRecord->nAmuletCount)
		{
			pQuest10 = QuestsFind(pQuest->ptGame, 10);
			if (pQuest10 && ((A2Q3RECORD *)pQuest10->pQuestRecord)->bObjectOperated)
				fMissing = TRUE;
		}
		if (!fMissing && pRecord->bShaftDropped && !pRecord->nShaftCount)
			fMissing = TRUE;
	}
	if (!fMissing)
		return;
	A2Q6ForceStatus(pQuest, FALSE);
	pRecord->bMissingReported = 1;
}

void __fastcall A2Q2AddAmulets(QUEST *pQuest, int nCount)
{
	QUEST *pQuest9;

	pQuest9 = QuestsFind(pQuest->ptGame, 9);
	if (pQuest9 == NULL)
		return;
	((A2Q2RECORD *)pQuest9->pQuestRecord)->nAmuletCount += nCount;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; live until 1.06b (the cube), and 1.14d still has it in act 2, uncalled */
BOOL __fastcall A2Q3NoStaff(GAME *ptGame, UNIT *hUnit)
{
	return !ITEMSFindByType(ptGame, hUnit, A2Q2_CODE_STAFF);
}

int __fastcall A2Q2OperateScroll(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A2Q2RECORD *pRecord;
	int nLevel;
	int nGold;
	int i;

	if (QuestsOperateObject(pObjectParam))
	{
		pObjectParam->hObject->dwDropItemCode = A2Q2_CODE_SCROLL;
		pQuest = QuestsFind(pObjectParam->ptGame, 9);
		if (pQuest)
		{
			pRecord = (A2Q2RECORD *)pQuest->pQuestRecord;
			pRecord->nDropCount = 0;
			SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hPlayer, A2Q2CountScroll);
			for (i = 0; i < pRecord->nDropCount; i++)
				ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 7, &nLevel, NULL, -1, TRUE);
		}
		ObjectDropOne(pObjectParam, 4);
		nGold = SeedRoll(QuestsGetSeed(pObjectParam->ptGame), 5) + 5;
		for (i = 0; i < nGold; i++)
			SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, A2Q2_CODE_GOLD, 2);
	}
	return 0;
}

BOOL __fastcall A2Q2CountScroll(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	QUEST *pQuest;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 10, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 10, 3))
		return FALSE;
	pQuest = QuestsFind(ptGame, 9);
	if (pQuest)
		((A2Q2RECORD *)pQuest->pQuestRecord)->nDropCount++;
	return FALSE;
}

int __fastcall A2Q2OperateShaft(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A2Q2RECORD *pRecord;
	UNIT *hItem;
	int nLevel;
	int nGold;
	int i;

	if (!(!QuestsOperateObject(pObjectParam)))
	{
		pObjectParam->hObject->dwDropItemCode = A2Q2_CODE_SHAFT;
		pQuest = QuestsFind(pObjectParam->ptGame, 9);
		if (pQuest)
		{
			pRecord = (A2Q2RECORD *)pQuest->pQuestRecord;
			pRecord->nDropCount = 0;
			SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hPlayer, A2Q2CountShaft);
			for (i = 0; i < pRecord->nDropCount; i++)
			{
				hItem = ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 7, &nLevel, NULL, -1, TRUE);
				if (hItem)
				{
					ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, TRUE);
					pRecord->bShaftDropped = 1;
					pRecord->nShaftCount++;
				}
			}
		}
		ObjectDropOne(pObjectParam, 4);
		nGold = SeedRoll(QuestsGetSeed(pObjectParam->ptGame), 5) + 5;
		for (i = 0; i < nGold; i++)
			SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, A2Q2_CODE_GOLD, 2);
	}
	return 0;
}

BOOL __fastcall A2Q2CountShaft(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 10, 0))
		return FALSE;
	if (ITEMSFindByType(ptGame, hUnit, A2Q2_CODE_SHAFT))
		return FALSE;
	if (ITEMSFindByType(ptGame, hUnit, A2Q2_CODE_STAFF))
		return FALSE;
	pQuest = QuestsFind(ptGame, 9);
	if (pQuest)
		((A2Q2RECORD *)pQuest->pQuestRecord)->nDropCount++;
	return FALSE;
}

int __fastcall A2Q2OperateBox(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A2Q2RECORD *pRecord;
	int nLevel;
	int nGold;
	int i;

	if (!(!QuestsOperateObject(pObjectParam)))
	{
		pObjectParam->hObject->dwDropItemCode = A2Q2_CODE_BOX;
		pQuest = QuestsFind(pObjectParam->ptGame, 9);
		if (pQuest)
		{
			pRecord = (A2Q2RECORD *)pQuest->pQuestRecord;
			pRecord->nDropCount = 0;
			SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hPlayer, A2Q2CountBox);
			for (i = 0; i < pRecord->nDropCount; i++)
			{
				if (ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, TRUE))
				{
					pRecord->bCubeDropped = 1;
					pRecord->nCubeCount++;
				}
			}
		}
		ObjectDropOne(pObjectParam, 4);
		nGold = SeedRoll(QuestsGetSeed(pObjectParam->ptGame), 5) + 5;
		for (i = 0; i < nGold; i++)
			SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, A2Q2_CODE_GOLD, 2);
	}
	return 0;
}

BOOL __fastcall A2Q2CountBox(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;

	if (ITEMSFindByType(ptGame, hUnit, A2Q2_CODE_BOX))
		return FALSE;
	pQuest = QuestsFind(ptGame, 9);
	if (pQuest)
		((A2Q2RECORD *)pQuest->pQuestRecord)->nDropCount++;
	return FALSE;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00599f10) */
void __fastcall A2Q2GetCubes(GAME *ptGame, int *pnCubes, BYTE *pbDropped)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 9);
	if (pQuest)
	{
		*pnCubes = ((A2Q2RECORD *)pQuest->pQuestRecord)->nCubeCount;
		*pbDropped = ((A2Q2RECORD *)pQuest->pQuestRecord)->bCubeDropped;
	}
	*pnCubes = 0;
	*pbDropped = TRUE;
}

void __fastcall A2Q2InitCube(OBJINIT *ptInit)
{
}

void __fastcall A2Q2InitStaff(OBJINIT *ptInit)
{
}

void __fastcall A2Q2InitScroll(OBJINIT *ptInit)
{
}

void __fastcall A2Q3PartyCredit(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 11, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 11, 1) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 1)
		return;
	QuestRecordSetBit(pRecord, 11, 13);
	QuestRecordSetBit(pRecord, 11, 1);
}

BYTE __fastcall A2Q3Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (StepTestGridBit(pPlayerRecord, pQuest->eFilter, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pPlayerRecord, pQuest->eFilter, 1) == 1)
	{
		if (nNpcClass == MONSTER_ATMA || nNpcClass == MONSTER_WARRIV_175 || nNpcClass == MONSTER_GREIZ || nNpcClass == MONSTER_ELZIX || nNpcClass == MONSTER_DROGNAN || nNpcClass == MONSTER_LYSANDER || nNpcClass == MONSTER_DECKARDCAIN_244 || nNpcClass == MONSTER_MESHIF || nNpcClass == MONSTER_GEGLASH || nNpcClass == MONSTER_JERHYN)
			return TRUE;
	}
	if (nNpcClass == MONSTER_DROGNAN && pQuest->bState == 1)
		return TRUE;
	return FALSE;
}

static __inline BOOL A2Q3StartCycle(QUEST *pQuest)
{
	GAME *ptGame;

	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 1, NULL, A2Q3SendStatus, TRUE);
	if (!pQuest->bState)
	{
#line 529
		QuestsSetState(pQuest, 1, D2_THIS_FILE, __LINE__);
	}
	ptGame = pQuest->ptGame;
	if (ptGame->ptAct[1])
	{
		EnvSetAltCycle(ptGame->ptAct[1]);
		SUnitIterate(ptGame, UNIT_PLAYER, NULL, A2Q3SendAltCycle);
		return TRUE;
	}
	((A2Q3RECORD *)pQuest->pQuestRecord)->bAltCyclePending = 1;
	return FALSE;
}

void __fastcall A2Q3ObjInit(QUEST *pQuest  , OBJINIT *ptInit )
{
	A2Q3RECORD *pRecord;

	pRecord = (A2Q3RECORD *)pQuest->pQuestRecord;
	pRecord->bObjectKnown = 1;
	pRecord->dwObjectId = UnitGetId(ptInit->hObject);
	if (pQuest->bActive == 1)
	{
		if (pQuest->bState <= 1)
		{
			if (!A2Q3StartCycle(pQuest))
				pRecord->bAltCyclePending = 1;
			else
				pRecord->bAltCycleOn = 1;
			pQuest->bState = 3;
			pQuest->bStatusFlags = 0;
		}
		if (!pQuest->bStatus)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 2, NULL, A2Q3SendStatus, TRUE);
		}
	}
	UnitSetMode(ptInit->hObject, pRecord->dwObjectMode);
}

BOOL __fastcall A2Q3SendStatus(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 11, 0) || StepTestGridBit(pRecord, 11, 15)) && !StepTestGridBit(pRecord, 11, 13) && !StepTestGridBit(pRecord, 11, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 10);
	return FALSE;
}

BOOL __fastcall A2Q3SendAltCycle(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	CLIENT *ptClient;
	BYTE bAct;
	SCMDQUESTSTATUS tCmd;
	SCMDENVPACKET tEnv;

#line 322
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	bAct = ClientGetAct(ptClient);
	if (bAct == 1)
	{
		tEnv.bCmd = S2C_ROOM_OP;
		tEnv.dwCycle = 5;
		tEnv.dwAngle = 0;
		tEnv.bAlt = bAct;
		SCmdSendEnv(ptClient, &tEnv);
		memset(&tCmd, 0, sizeof(tCmd));
		tCmd.bCmd = 93;
		tCmd.bQuest = 10;
		tCmd.bStatusFlags = 16;
		SCmdSendQuestStatus(ptClient, &tCmd);
	}
	return FALSE;
}

static void __fastcall A2Q3NpcMessage(QUEST *pQuestInfo  , QUESTPARAM *pqParam )
{
	int nMessage;
	void *pRecord;
	GAME *ptGame;

	nMessage = (WORD)pqParam->dwMessage;
	switch (nMessage)
	{
	case 348:
	case 362:
	case 363:
	case 364:
	case 365:
	case 366:
	case 367:
	case 368:
	case 369:
	case 370:
	case 371:
	case 372:
		break;
	default:
		return;
	}
	if (nMessage == 348)
	{
		if (!pQuestInfo->bActive)
			return;
		if (pqParam->dwNpcClass != 177)
			return;
		if (pQuestInfo->bStatus == 1)
		{
			pQuestInfo->bStatusFlags = 0;
			QuestsSetStatus(pQuestInfo, 2, NULL, A2Q3SendStatus, FALSE);
		}
		if (pQuestInfo->bState != 1)
			return;
#line 205
		QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
		SUnitIterate(pQuestInfo->ptGame, UNIT_PLAYER, NULL, A2Q3UpdatePlayer);
		return;
	}
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
	if (pQuestInfo->bState != 5 && pQuestInfo->bActive == 1 && StepTestGridBit(pRecord, pQuestInfo->eFilter, 13))
	{
		pQuestInfo->bStatusFlags = 0;
		QuestsSetStatus(pQuestInfo, 13, NULL, A2Q3SendStatus, FALSE);
#line 220
		QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
		D2ASSERTCODE(pQuestInfo->pSequence);
		pQuestInfo->pSequence(pQuestInfo);
	}
	QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
	if (!StepTestGridBit(pRecord, pQuestInfo->eFilter, 1))
		return;
	QuestRecordSetBit(pRecord, 11, 0);
	QuestRecordClearBit(pRecord, 11, 1);
	QuestsPlayersAdd(&pQuestInfo->tPlayers, UnitGetId(pqParam->hPlayer));
	if (!pQuestInfo->bActive)
		QuestsSetRecordBit(pQuestInfo->ptGame, 11, 13);
}

static void __fastcall A2Q3PlayerDone(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A2Q3RECORD *pRecord;

	QuestsPlayerDone(pQuest, pqParam);
	pRecord = (A2Q3RECORD *)pQuest->pQuestRecord;
	QuestsPlayersRemove(&pRecord->tPlayers, UnitGetId(pqParam->hPlayer));
}

static void __fastcall A2Q3Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	void *pRecord;
	int nNpcClass;
	int nTable;

	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	if (StepTestGridBit(pRecord, 11, 1))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
		return;
	}
	if (StepTestGridBit(pRecord, 11, 14))
		return;
	if (QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)) == 1)
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
		return;
	}
	if (!pQuest->bState || !pQuest->bActive)
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
		return;
	if (pQuest->bState >= 4)
		return;
	nTable = sgnA2Q3NpcTable[pQuest->bState];
	if (nTable == -1 || (unsigned int)nTable >= 6)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}
static void __fastcall A2Q3ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	DWORD dwLevelNew;
	DWORD dwLevelOld;
	A2Q3RECORD *pRecord;
	D2SEED *pSeed;

	dwLevelNew = pqParam->dwLevelNew;
	dwLevelOld = pqParam->dwLevelOld;
	pRecord = (A2Q3RECORD *)pQuest->pQuestRecord;
	if ((dwLevelNew == 44 || dwLevelNew == 45) && !pQuest->bState && pQuest->bActive == 1 && !pRecord->bTimerPending)
	{
		pSeed = QuestsGetSeed(pQuest->ptGame);
		QuestsAddTimer(pQuest, A2Q3Timer, SeedRoll(pSeed, 2) + 15);
		pRecord->bTimerPending = 1;
	}
	if (dwLevelNew == 40 && pRecord->bAltCyclePending == 1)
	{
		if (A2Q3StartCycle(pQuest))
		{
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q3UpdatePlayer);
			pRecord->bAltCyclePending = 0;
		}
	}
	if (dwLevelOld != 40)
		return;
	QuestsPlayerLeft(pQuest, pqParam);
	if (pQuest->bState == 2)
	{
#line 624
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	}
}

static BYTE __fastcall A2Q3Timer(GAME *ptGame  , QUEST *pQuest )
{
	A2Q3RECORD *pRecord;

	pRecord = (A2Q3RECORD *)pQuest->pQuestRecord;
	pRecord->bTimerPending = 0;
	if (!pRecord->bAltCycleOn)
	{
		if (!A2Q3StartCycle(pQuest))
			pRecord->bAltCyclePending = 1;
		else
		{
			pRecord->bAltCycleOn = 1;
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q3UpdatePlayer);
		}
	}
	return TRUE;
}

static BYTE __fastcall A2Q3Sequence(QUEST *pQuestInfo  )
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState != 5 && pQuestInfo->bActive)
		return TRUE;
	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 677
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static BOOL __fastcall A2Q3UpdatePlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	QUEST *pQuest;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 11, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 11, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 10);
	if (pQuest == NULL)
		return FALSE;
	if (pQuest->bState >= 1)
		QuestRecordSetBit(pRecord, 11, 2);
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 11, 3);
		return FALSE;
	}
	if (pQuest->bState == 3)
		QuestRecordSetBit(pRecord, 11, 4);
	return FALSE;
}

static void __fastcall A2Q3PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	void *pRecord;
	UNIT *hPlayer;
	A2Q3RECORD *pQuestRecord;

	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
	if (StepTestGridBit(pRecord, 11, 0) == 1 || StepTestGridBit(pRecord, 11, 1) == 1)
	{
		QuestsSetRecordBit(pQuest->ptGame, 11, 13);
		return;
	}
	if (StepTestGridBit(pRecord, 11, 2) != 1)
		return;
	hPlayer = pqParam->hPlayer;
	pQuestRecord = (A2Q3RECORD *)pQuest->pQuestRecord;
	if (!A2Q3StartCycle(pQuest))
	{ SCMDQUESTSTATUS tCmd;
		pQuestRecord->bAltCyclePending = 1;
		memset(&tCmd, 0, sizeof(tCmd));
		tCmd.bCmd = 93;
		tCmd.bQuest = 10;
		tCmd.bStatusFlags = 1;
#line 736
		SCmdSendQuestStatus(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), &tCmd);
	}
	else
		pQuestRecord->bAltCycleOn = 1;
	if (StepTestGridBit(pRecord, 11, 4))
	{
		pQuest->bStatus = 2;
		pQuest->bState = 3;
		return;
	}
	if (StepTestGridBit(pRecord, 11, 3))
	{
		pQuest->bStatus = 2;
		pQuest->bState = 2;
		return;
	}
	pQuest->bStatus = 1;
	pQuest->bState = 1;
}

void __fastcall A2Q3Init(QUEST *pQuest  )
{
	A2Q3RECORD *pRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->bState = 0;
	pQuest->pCallback[0] = A2Q3Talk;
	pQuest->pCallback[11] = A2Q3NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A2Q3ChangedLevel;
	pQuest->pCallback[10] = A2Q3PlayerDone;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A2Q3PlayerStarted;
	pQuest->ptNpcTables = sgtA2Q3Npcs;
	pQuest->bCallbacksEnabled = 1;
#line 803
	pRecord = (A2Q3RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A2Q3RECORD));
	pQuest->eFilter = 11;
	pQuest->dwNextQuestId = 11;
	pQuest->pQuestRecord = pRecord;
	pQuest->pStatusFilter = NULL;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A2Q3Active;
	pQuest->pSequence = A2Q3Sequence;
	memset(pRecord, 0, sizeof(A2Q3RECORD));
	pRecord->dwObjectMode = 0;
	QuestsPlayersClear(&pRecord->tPlayers);
}

static BOOL __fastcall A2Q3FlagPlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 11, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 11, 1) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 11, 14);
	QuestsSendFlagInAct(hUnit, 10, 0);
	return FALSE;
}

static BOOL __fastcall A2Q3CreditParty(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecordX;
	WORD wParty;

	pRecordX = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecordX, 11, 13))
	{
		wParty = SUnitGetParty(hUnit);
		if (wParty != 65535)
			PartyForEach(ptGame, wParty, A2Q3PartyCredit, NULL);
	}
	return FALSE;
}

static BOOL __fastcall A2Q3SendUsualCycle(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	CLIENT *ptClient;
	SCMDENVPACKET tEnv;

#line 357
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	if (ClientGetAct(ptClient) == 1)
	{
		tEnv.bCmd = S2C_ROOM_OP;
		tEnv.dwCycle = 2;
		tEnv.dwAngle = 0;
		tEnv.bAlt = 0;
		SCmdSendEnv(ptClient, &tEnv);
	}
	return FALSE;
}

static BOOL __fastcall A2Q3CreditInLevel(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	QUEST *pQuest;
	A2Q3RECORD *pQuestRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	hRoom = UnitGetPathRoom(hUnit);
	pQuest = QuestsFind(ptGame, 10);
	if (hRoom == NULL || pQuest == NULL)
		return FALSE;
	pQuestRecord = (A2Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->dwObjectLevelId != DungeonRoomGetLevelId(hRoom))
		return FALSE;
	if (StepTestGridBit(pRecord, 11, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 11, 15) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 11, 13);
	QuestRecordSetBit(pRecord, 11, 1);
	return FALSE;
}

static BYTE __fastcall A2Q3DoneTimer(GAME *ptGame  , QUEST *pQuest )
{
	A2Q3RECORD *pRecord;

	pRecord = (A2Q3RECORD *)pQuest->pQuestRecord;
	if (pQuest->bState == 4)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 3, NULL, A2Q3SendStatus, TRUE);
	}
	pRecord->field_06 = 0;
	return TRUE;
}

static BOOL __fastcall A2Q3PlayerEvent(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecordX;
	pRecordX = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecordX, 11, 13))
		SUnitSetEvent(hUnit, 52, hUnit);
	return FALSE;
}

static BOOL __fastcall A2Q3CountAmulet(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;
	void *pRecord;

	if (ITEMSFindByType(ptGame, hUnit, A2Q2_CODE_AMULET))
		return FALSE;
	if (ITEMSFindByType(ptGame, hUnit, A2Q2_CODE_STAFF))
		return FALSE;
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 10, 0))
		return FALSE;
	pQuest = QuestsFind(ptGame, 10);
	if (pQuest)
		((A2Q3RECORD *)pQuest->pQuestRecord)->nDropCount++;
	return FALSE;
}

int __fastcall A2Q3OperateObject(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A2Q3RECORD *pQuestRecord;
	GAME *ptGame;
	UNIT *hPlayer;
	void *pRecord;
	UNIT *hItem;
	int nLevel;
	int nObjectLevel;
	int nGold;
	int nDropped;
	int i;

	pQuest = QuestsFind(pObjectParam->ptGame, 10);
	if (pQuest == NULL)
		return 0;
	hPlayer = pObjectParam->hPlayer;
	ptGame = pObjectParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, 11, 1) == 1 || StepTestGridBit(pRecord, 11, 0) == 1)
	{
		if (StepTestGridBit(pRecord, 10, 0) == 1 || ITEMSFindByType(pObjectParam->ptGame, pObjectParam->hPlayer, A2Q2_CODE_AMULET) || ITEMSFindByType(pObjectParam->ptGame, pObjectParam->hPlayer, A2Q2_CODE_STAFF))
		{
			SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
			return 0;
		}
	}
	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	pQuestRecord = (A2Q3RECORD *)pQuest->pQuestRecord;
	if (!pQuest->bActive)
	{
		UnitSetMode(pObjectParam->hObject, 1);
		pQuestRecord->dwObjectMode = 2;
		pQuestRecord->nDropCount = 0;
		pQuestRecord->bObjectOperated = 1;
		SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hPlayer, A2Q3CountAmulet);
		nObjectLevel = DungeonRoomGetLevelId(UnitGetPathRoom(pObjectParam->hObject));
		nDropped = 0;
		pObjectParam->hObject->dwDropItemCode = A2Q2_CODE_AMULET;
		for (i = 0; i < pQuestRecord->nDropCount; i++)
		{
			hItem = ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 7, &nObjectLevel, NULL, -1, FALSE);
			if (hItem)
			{
				ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, TRUE);
				nDropped++;
			}
		}
		ObjectDropOne(pObjectParam, 4);
		nGold = SeedRoll(QuestsGetSeed(pObjectParam->ptGame), 5) + 5;
		for (i = 0; i < nGold; i++)
			SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, A2Q2_CODE_GOLD, 2);
		A2Q2AddAmulets(pQuest, nDropped);
		return 0;
	}
	pQuestRecord->hObjectRoom = UnitGetPathRoom(pObjectParam->hObject);
	pQuestRecord->dwObjectLevelId = DungeonRoomGetLevelId(pQuestRecord->hObjectRoom);
	UnitSetMode(pObjectParam->hObject, 1);
	pQuestRecord->dwObjectMode = 2;
	pQuestRecord->bObjectKnown = 1;
	pQuestRecord->dwObjectId = UnitGetId(pObjectParam->hObject);
	pQuestRecord->bObjectOperated = 1;
	if (pQuest->bActive)
	{
		ptGame = pQuest->ptGame;
		if (ptGame->ptAct[1])
		{
			((A2Q3RECORD *)pQuest->pQuestRecord)->bAltCycleOn = 0;
			EnvSetUsualCycle(ptGame->ptAct[1]);
			SUnitIterate(ptGame, UNIT_PLAYER, NULL, A2Q3SendUsualCycle);
		}
#line 991
		QuestsDebugMessage(pQuest->ptGame, "Finished quest", D2_THIS_FILE, __LINE__);
		QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
		QuestsSetAll(pQuest->ptGame, 6);
	}
	pQuestRecord->nDropCount = 0;
	SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hPlayer, A2Q3CountAmulet);
	if (pQuest->bActive)
	{
		if (!StepTestGridBit(pRecord, 11, 0))
		{
			QuestRecordSetBit(pRecord, 11, 1);
			QuestRecordSetBit(pRecord, 11, 13);
			QuestRecordClearBit(pRecord, 11, 14);
		}
		SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hObject, A2Q3CreditInLevel);
		SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hObject, A2Q3CreditParty);
		SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hObject, A2Q3PlayerEvent);
		QuestsSetRecordBit(pObjectParam->ptGame, pQuest->eFilter, 13);
	}
	nLevel = DungeonRoomGetLevelId(pQuestRecord->hObjectRoom);
	nDropped = 0;
	pObjectParam->hObject->dwDropItemCode = A2Q2_CODE_AMULET;
	for (i = 0; i < pQuestRecord->nDropCount; i++)
	{
		hItem = ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 7, &nLevel, NULL, -1, FALSE);
		if (hItem)
		{
			ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, TRUE);
			nDropped++;
		}
	}
	A2Q2AddAmulets(pQuest, nDropped);
	ObjectDropOne(pObjectParam, 4);
	nGold = SeedRoll(QuestsGetSeed(pObjectParam->ptGame), 5) + 5;
	for (i = 0; i < nGold; i++)
		SkillsDropItem(pObjectParam->ptGame, pObjectParam->hObject, A2Q2_CODE_GOLD, 2);
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A2Q3FlagPlayer);
	QuestsAddTimer(pQuest, A2Q3DoneTimer, 10);
	return 0;
}

BYTE __fastcall A2Q3IsDone(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 10);
	if (pQuest && pQuest->bActive)
	{
		if (pQuest->bState >= 4)
			return TRUE;
		return FALSE;
	}
	return TRUE;
}

void __fastcall A2Q3ActLoaded(GAME *ptGame  , BYTE bAct)
{
	QUEST *pQuest;
	A2Q3RECORD *pRecord;

	if (bAct != 1)
		return;
	pQuest = QuestsFind(ptGame, 10);
	if (pQuest == NULL)
		return;
	pRecord = (A2Q3RECORD *)pQuest->pQuestRecord;
	if (pRecord->bAltCyclePending != 1)
		return;
	EnvSetAltCycle(ptGame->ptAct[1]);
	pRecord->bAltCyclePending = 0;
	pRecord->bAltCycleOn = 1;
}

BYTE __fastcall A2Q3IsObjectOperated(QUEST *pQuest)
{
	QUEST *pQuest10;

	pQuest10 = QuestsFind(pQuest->ptGame, 10);
	if (pQuest10)
		return ((A2Q3RECORD *)pQuest10->pQuestRecord)->bObjectOperated;
	return FALSE;
}
