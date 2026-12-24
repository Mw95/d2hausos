/* The statement logic of A1Q4ForceDone and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include <stdio.h>
#include "../D2game.h"
#define D2_THIS_FILE "..\\D2Game/Quests/a1q4.cpp"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMode.h"
#include "QUESTS.h"
#include "a1q4.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../SKILLS/Skills.h"
#include "../MONSTER/MonsterSpawn.h"
#include "a1q3.h"

static void __fastcall A1Q4SpawnNpc(GAME *ptGame  , GAMEROOM *hRoom, int nX, int nY);

#define A1Q4_CODE_SCROLL	544435042
#define A1Q4_CODE_DECIPHERED	543452002
#define A1Q4_CODE_RING		544106866
#define A1Q4_CODE_POTION	544436342

static int sgnA1Q4NpcTable[8] = { -1, 0, 1, 2, 3, 4, 5, 6 };
static QUESTNPCTABLE sgtA1Q4Npcs[11] =
{
	{ { { 148, 97, { 0, 0 }, 1 } }, 1 },
	{ { { 148, 99, { 0, 0 }, 2 }, { 150, 98, { 0, 0 }, 2 }, { 154, 100, { 0, 0 }, 2 },
		{ 147, 102, { 0, 0 }, 2 }, { 155, 101, { 0, 0 }, 2 } }, 5 },
	{ { { 150, 105, { 0, 0 }, 2 }, { 155, 107, { 0, 0 }, 2 }, { 154, 103, { 0, 0 }, 2 },
		{ 148, 104, { 0, 0 }, 2 }, { 147, 106, { 0, 0 }, 2 } }, 5 },
	{ { { 150, 108, { 0, 0 }, 2 }, { 155, 111, { 0, 0 }, 2 }, { 154, 109, { 0, 0 }, 2 },
		{ 148, 112, { 0, 0 }, 0 }, { 147, 110, { 0, 0 }, 2 } }, 5 },
	{ { { 150, 113, { 0, 0 }, 2 }, { 155, 116, { 0, 0 }, 2 }, { 154, 114, { 0, 0 }, 2 },
		{ 148, 117, { 0, 0 }, 2 }, { 147, 115, { 0, 0 }, 2 } }, 5 },
	{ { { 150, 119, { 0, 0 }, 2 }, { 155, 122, { 0, 0 }, 2 }, { 154, 121, { 0, 0 }, 2 },
		{ 265, 123, { 0, 0 }, 1 }, { 148, 118, { 0, 0 }, 1 }, { 147, 120, { 0, 0 }, 2 } }, 6 },
	{ { { 265, 125, { 0, 0 }, 1 } }, 1 },
	{ { { 265, 123, { 0, 0 }, 2 }, { 148, 118, { 0, 0 }, 2 }, { 147, 120, { 0, 0 }, 2 } }, 3 },
	{ { { 265, 125, { 0, 0 }, 2 } }, 1 },
	{ { { 146, 124, { 0, 0 }, 1 } }, 1 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

void __fastcall A1Q4ThreatDropped(UNIT *hUnit);
void __fastcall A1Q4DrawOrder(QUEST *pQuest);
void __fastcall A1Q4PartyCredit(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A1Q4SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A1Q4CreditInLevel(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A1Q4FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A1Q4FindInLevel(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A1Q4StoneTimer(GAME *ptGame, QUEST *pQuest);
BOOL __fastcall A1Q4UpdatePlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A1Q4PlayerDropped(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A1Q4ResetTree(QUEST *pQuest);
static void __fastcall A1Q4Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A1Q4NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
static void __fastcall A1Q4Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A1Q4PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A1Q4PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A1Q4ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A1Q4FlagStarted(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A1Q4ItemAcquired(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A1Q4ResetUnlessStonesDone(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A1Q4Sequence(QUEST *pQuestInfo);
static void __fastcall A1Q4PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A1Q4UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);

static __inline void A1Q4QuestStarted(QUEST *pQuest)
{
#line 599
	QuestsDebugMessage(pQuest->ptGame, "Started quest", D2_THIS_FILE, __LINE__);
}

BOOL __fastcall A1Q4FreeCain(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	MONMODECHANGE tModeChange;
	QUEST *pQuest;

	if (UnitGetClass(hUnit) == 146)
	{
		if (MonsterAIHasThreats(UnitGetType(hUnit) == UNIT_MONSTER && hUnit->uTypeData.ptMonsterData != NULL ? hUnit->uTypeData.ptMonsterData->pptThreats : NULL))
		{
			MonsterAIClearThreats(ptGame, hUnit, A1Q4ThreatDropped);
			return TRUE;
		}
		MonsterModeInit(hUnit, MONMODE_DEATH, &tModeChange);
		MonsterModeSet(ptGame, &tModeChange, TRUE);
		pQuest = QuestsFind(ptGame, 4);
		if (pQuest)
			((A1Q4RECORD *)pQuest->pQuestRecord)->bCainFreed = 1;
		return TRUE;
	}
	return FALSE;
}

void __fastcall A1Q4ThreatDropped(UNIT *hUnit  )
{
	SCMDQUESTSTATUS tCmd;

	memset(&tCmd, 0, sizeof(tCmd));
	tCmd.bCmd = 93;
	tCmd.bStatusFlags = 1;
	tCmd.bQuest = 4;
#line 613
	SCmdSendQuestStatus(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tCmd);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall A1Q4ForceDone(GAME *ptGame)
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 4);
	if (pQuest)
	{
		pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
		if (pQuestRecord->bDoneSet)
			return;
		A1Q4SetDone(pQuest, 1, 0);
#line 849
		QuestsSetState(pQuest, 6, D2_THIS_FILE, __LINE__);
		pQuestRecord->bDoneSet = 1;
		return;
	}
#line 855
	D2WARN(0);
}

void __fastcall A1Q4DrawOrder(QUEST *pQuest  )
{
	char szText[80];
	int anClass[5];
	A1Q4RECORD *pQuestRecord;
	D2SEED *ptSeed;
	int nSlot;
	int nDrawn;

	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	anClass[0] = 17;
	anClass[1] = 18;
	anClass[2] = 19;
	anClass[3] = 20;
	anClass[4] = 21;
	memset(pQuestRecord->awOrder, 0, sizeof(pQuestRecord->awOrder));
	nDrawn = 0;
	pQuestRecord->wNumStonesTouched = 0;
	ptSeed = QuestsGetSeed(pQuest->ptGame);
	while (nDrawn < 5)
	{
		nSlot = SeedBetween(ptSeed, 0, 5);
		if (!pQuestRecord->awOrder[nSlot])
		{
			sprintf(szText, "stone %d is class %d", nSlot, anClass[nDrawn]);
#line 1329
			QuestsDebugMessage(pQuest->ptGame, szText, D2_THIS_FILE, __LINE__);
			pQuestRecord->awOrder[nSlot] = (WORD)anClass[nDrawn];
			nDrawn++;
		}
	}
}

void __fastcall A1Q4UnitAttached(GAME *ptGame  , QUEST *pQuest , UNIT *hUnit  )
{
	A1Q4RECORD *pQuestRecord;

	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	pQuestRecord->bInvisibleObjectPresent = 1;
	pQuestRecord->dwInvisibleObjectId = UnitGetId(hUnit);
}

BYTE __fastcall A1Q4Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer  , void *pPlayerRecord, DWORD dwUnused)
{
	A1Q4RECORD *pQuestRecord;
	DWORD dwCredited;
	DWORD dwDone;
	DWORD dwStarted;

	dwCredited = StepTestGridBit(pPlayerRecord, 4, 13);
	dwDone = StepTestGridBit(pPlayerRecord, 4, 0);
	dwStarted = StepTestGridBit(pPlayerRecord, 4, 1);
	if (nNpcClass == MONSTER_AKARA)
	{
		if (pQuest->bState == 4 && !dwDone && !dwStarted && ITEMSFindByType(SUnitGetGame(hPlayer), hPlayer, A1Q4_CODE_SCROLL))
			return TRUE;
		if (pQuest->bState == 1 && !dwDone && !dwStarted)
			return TRUE;
		if (pQuest->bState == 6 && dwCredited == 1 && !dwDone)
			return TRUE;
		if (dwStarted)
			return TRUE;

	}
	if (nNpcClass == MONSTER_DECKARDCAIN_265)
	{
		pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
		if (QuestsPlayersFind(&pQuestRecord->tPlayers1, UnitGetId(hPlayer)) == 1)
			return TRUE;
		if (QuestsPlayersFind(&pQuestRecord->tPlayers2, UnitGetId(hPlayer)))
			return FALSE;
		if (dwCredited)
			return TRUE;
	}
	return FALSE;
}

void __fastcall A1Q4PartyCredit(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	int nLevelId;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 4, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 4, 1) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	nLevelId = DungeonRoomGetLevelId(hRoom);
	if (!nLevelId)
		return;
	if (DrlgGetActNum(nLevelId))
		return;
	QuestRecordSetBit(pRecord, 4, 13);
	QuestRecordSetBit(pRecord, 4, 1);
	QuestsSendPlayerRecord(ptGame, hUnit);
}

BYTE __fastcall A1Q4CainTimer(GAME *ptGame  , QUEST *pQuest )
{
	SUnitIterate(pQuest->ptGame, UNIT_MONSTER, NULL, A1Q4FreeCain);
	((A1Q4RECORD *)pQuest->pQuestRecord)->bCainTimerPending = 0;
	return TRUE;
}

void __fastcall A1Q4ObjectEvent(GAME *ptGame  , UNIT *hObject)
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMEROOM *hSpotRoom;
	GAMECOORD tSpot;
	UNIT *hMonster;
	UNIT *hPlayer;
	int nX;
	int nY;

	pQuest = QuestsFind(ptGame, 4);
	if (pQuest)
	{
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	if (!pQuest->bActive)
		return;
	if (pQuestRecord->bQuestDone == 1)
		return;
	pQuestRecord->dwGibbetMode = 3;
	UnitSetMode(hObject, 3);
	nX = UnitReadX(hObject) + 3;
	nY = UnitReadY(hObject) + 3;
	hRoom = UnitGetPathRoom(hObject);
	hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, 146, 1, -1, 0);
	if (hMonster == NULL)
	{
		tSpot.dwX = nX;
		tSpot.dwY = nY;
		QuestsFindSpot(hRoom, &tSpot, 2, 256, &hSpotRoom, 3);
		if (hSpotRoom)
			hMonster = MonsterSpawn(ptGame, hSpotRoom, tSpot.dwX, tSpot.dwY, 146, 1, -1, 0);
	}
	if (hMonster)
	{
		hMonster->dwFlags0 |= 50331648;
		hPlayer = SUnitFind(ptGame, UNIT_PLAYER, pQuestRecord->dwGibbetPlayerId);
		if (hPlayer)
			SUnitSetEvent(hPlayer, 48, NULL);
	}
	else
	{
#line 1718
		QuestsDebugMessage(ptGame, "Cain not created, look in town, dammit\n", D2_THIS_FILE, __LINE__);
		pQuestRecord->hTristramPlayer = NULL;
		SUnitIterate(ptGame, UNIT_PLAYER, hObject, A1Q4FindInLevel);
		if (pQuestRecord->hTristramPlayer && !pQuestRecord->bTownPortalOpened)
		{
			if (SkillsOpenPortal(ptGame, pQuestRecord->hTristramPlayer, hRoom, nX + 3, nY + 3, LEVEL_ACT_1_TOWN, 0, 59, 0))
				pQuestRecord->bTownPortalOpened = 1;
		}
		if (!pQuestRecord->bTownCainMade)
			pQuestRecord->bTownCainWanted = 1;
		pQuestRecord->bCainNotCreated = 1;
	}
	SUnitIterate(ptGame, UNIT_PLAYER, hObject, A1Q4CreditInLevel);
	SUnitIterate(ptGame, UNIT_PLAYER, hObject, A1Q4FlagPlayer);
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 6, NULL, A1Q4SendStatus, TRUE);
		return;
	}
#line 1678
	D2WARN(0);
}

BOOL __fastcall A1Q4SendStatus(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 4, 0) || StepTestGridBit(pRecord, 4, 15)) && !StepTestGridBit(pRecord, 4, 13) && !StepTestGridBit(pRecord, 4, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 4);
	return FALSE;
}

BOOL __fastcall A1Q4CreditInLevel(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	WORD wParty;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 4, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 4, 1) == 1)
		return FALSE;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	if (DungeonRoomGetLevelId(hRoom) != 38)
		return FALSE;
	QuestRecordSetBit(pRecord, 4, 13);
	QuestRecordSetBit(pRecord, 4, 1);
	QuestsSendPlayerRecord(ptGame, hUnit);
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A1Q4PartyCredit, NULL);
	return FALSE;
}

BOOL __fastcall A1Q4FlagPlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 4, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 4, 1) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 4, 14);
	QuestsSendFlagInAct(hUnit, 4, 0);
	return FALSE;
}

BOOL __fastcall A1Q4FindInLevel(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	GAMEROOM *hRoom;
	QUEST *pQuest;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom) {
		if (DungeonRoomGetLevelId(hRoom) != 38)
			return FALSE;
		pQuest = QuestsFind(ptGame, 4);
		if (pQuest == NULL)
			return FALSE;
		((A1Q4RECORD *)pQuest->pQuestRecord)->hTristramPlayer = hUnit;
		return TRUE; }
	return FALSE;
}

int __fastcall A1Q4OperateObject(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;
	OBJECTSTXT *ptObjectTxt;
	void *pRecord;
	GAME *ptGame;
	UNIT *hPlayer;
	WORD wParty;

	pQuest = QuestsFind(pObjectParam->ptGame, 4);
	pQuestRecord = NULL;
	if (pQuest)
	{
		pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
		if (!pQuest->bActive || pQuestRecord->bQuestDone == 1 || pQuest->bState >= 6)
			return 0;
	}
	hPlayer = pObjectParam->hPlayer;
	ptGame = pObjectParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, 4, 1) || StepTestGridBit(pRecord, 4, 0))
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return 0;
	}
	ptObjectTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	if (!UnitGetMode(pObjectParam->hObject))
	{
		UnitSetMode(pObjectParam->hObject, 1);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjectTxt->FrameCnt[1] >> 8), 0, 0);
		if (pQuestRecord)
		{
			pQuestRecord->dwGibbetMode = 3;
			pQuestRecord->dwGibbetPlayerId = UnitGetId(pObjectParam->hPlayer);
		}
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 7, pObjectParam->ptGame->nFrame + 17, 0, 0);
		DungeonRoomSetHold(UnitGetPathRoom(pObjectParam->hObject), 0);
		QuestRecordSetBit(pRecord, 4, 13);
		QuestRecordSetBit(pRecord, 4, 1);
		QuestsSendPlayerRecord(pObjectParam->ptGame, pObjectParam->hPlayer);
		wParty = SUnitGetParty(pObjectParam->hPlayer);
		if (wParty != 65535)
			PartyForEach(pObjectParam->ptGame, wParty, A1Q4PartyCredit, NULL);
	}
	return 0;
}

void __fastcall A1Q4StoneInit(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;
	int nClass;

	pQuest = QuestsFind(ptInit->ptGame, 4);
	if (pQuest)
	{
	nClass = UnitGetClass(ptInit->hObject);
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	if (pQuest->bActive && !pQuestRecord->bDoneBefore)
	{
		if (pQuestRecord->bStonesOpenOnStart)
		{
			UnitSetMode(ptInit->hObject, 2);
			return;
		}
		if (pQuestRecord->bQuestDone)
		{
			UnitSetMode(ptInit->hObject, 2);
			return;
		}
		int nStone = nClass - 17;
		if (pQuestRecord->abStones[nStone] == 1)
		{
			pQuestRecord->abStones[nStone] = 0;
			UnitSetMode(ptInit->hObject, 0);
		}
		return;
	}
	pQuestRecord->bDoneBefore = 0;
	if (!pQuestRecord->bStonePortalOpened && nClass == 17)
	{
		pQuestRecord->dwAlphaStoneId = UnitGetId(ptInit->hObject);
		if (!pQuestRecord->bStonePortalTimerPending)
		{
			pQuestRecord->bStonePortalTimerPending = 1;
			QuestsAddTimer(pQuest, A1Q4StoneTimer, 1);
		}
	}
	UnitSetMode(ptInit->hObject, 2);
	return; }
	if (UnitGetMode(ptInit->hObject) != OBJMODE_OPENED)
		UnitSetMode(ptInit->hObject, 2);
}

BYTE __fastcall A1Q4StoneTimer(GAME *ptGame  , QUEST *pQuest )
{
	A1Q4RECORD *pQuestRecord;
	UNIT *hStone;

	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	hStone = SUnitFind(ptGame, UNIT_OBJECT, pQuestRecord->dwAlphaStoneId);
	if (hStone)
	{
		if (SkillsOpenPortal(ptGame, NULL, UnitGetPathRoom(hStone), UnitReadX(hStone) + 4, UnitReadY(hStone) + 4, LEVEL_ACT_1_TRISTRAM, 0, 60, 1))
		{
			pQuestRecord->bStonePortalOpened = 1;
			pQuestRecord->bStonePortalTimerPending = 0;
			return TRUE;
		}
		return FALSE;
	}
	pQuestRecord->bStonePortalTimerPending = 0;
	return TRUE;
}

void __fastcall A1Q4CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	int nLevel;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 4, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 4, 1) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	nLevel = DungeonRoomGetLevelId(hRoom);
	if (!nLevel)
		return;
	if (DrlgGetActNum(nLevel))
		return;
	QuestRecordSetBit(pRecord, 4, 4);
}

int __fastcall A1Q4OperateStone(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuestInfo;
	A1Q4RECORD *pQuestRecord;
	void *pRecord;
	UNIT *hObject;
	UNIT *hStone;
	UNIT *hPortal;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	GAMEROOM **phNear;
	int dwNear;
	DWORD j;
	UNIT *hNext;
	int nCount;
	int i;
	GAME *ptGame;
	UNIT *hPlayer;
	WORD wParty;

	pQuestInfo = QuestsFind(pObjectParam->ptGame, 4);
#line 1889
	D2ASSERT(pQuestInfo != NULL);
	pQuestRecord = (A1Q4RECORD *)pQuestInfo->pQuestRecord;
	if (!pQuestRecord->bOrderDrawn)
	{
		pQuestRecord->bOrderDrawn = 1;
		A1Q4DrawOrder(pQuestInfo);
	}
	hPlayer = pObjectParam->hPlayer;
	ptGame = pObjectParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, 4, 0) == 1 || StepTestGridBit(pRecord, 4, 1) == 1)
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return 0;
	}
	if (!ITEMSFindByType(pObjectParam->ptGame, pObjectParam->hPlayer, A1Q4_CODE_DECIPHERED))
	{
		if (!(pQuestRecord->wNoScrollTouches % 64))
		{
			if (!StepTestGridBit(pRecord, 4, 3) && !StepTestGridBit(pRecord, 4, 4))
				SUnitSetEvent(pObjectParam->hPlayer, 39, pObjectParam->hPlayer);
		}
		pQuestRecord->wNoScrollTouches++;
		return 0;
	}
	if (!pQuestInfo->bActive)
		return 0;
	if (pQuestInfo->bState >= 6)
		return 0;
	hObject = NULL;
	if (pQuestRecord->bInvisibleObjectPresent == 1)
	{
		hObject = SUnitFind(pObjectParam->ptGame, UNIT_OBJECT, pQuestRecord->dwInvisibleObjectId);
		if (!pQuestRecord->bScrollDeciphered && hObject && UnitGetClass(hObject) == OBJECT_INVISIBLE_OBJECT)
		{
			if (!pQuestInfo->bState && pQuestInfo->bActive == 1)
			{
				A1Q4QuestStarted(pQuestInfo);
#line 1939
				QuestsSetState(pQuestInfo, 1, D2_THIS_FILE, __LINE__);
			}
			if (!ITEMSFindByType(pObjectParam->ptGame, pObjectParam->hPlayer, A1Q4_CODE_DECIPHERED))
				return 0;
		}
	}
	if (pQuestRecord->bStonesDone == 1)
		return 0;
	if (pQuestInfo->bState != 5)
	{
		if (!pQuestInfo->bState && pQuestInfo->bActive == 1)
		{
			A1Q4QuestStarted(pQuestInfo);
#line 1957
			QuestsSetState(pQuestInfo, 1, D2_THIS_FILE, __LINE__);
		}
		if (!ITEMSFindByType(pObjectParam->ptGame, pObjectParam->hPlayer, A1Q4_CODE_DECIPHERED))
			return 0;
		pQuestInfo->bState = 5;
	}
	if ((WORD)pObjectParam->dwClassId != pQuestRecord->awOrder[pQuestRecord->wNumStonesTouched])
		return 0;
	pQuestRecord->adwStones[pQuestRecord->wNumStonesTouched] = UnitGetId(pObjectParam->hObject);
	pQuestRecord->wNumStonesTouched++;
	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	nCount = pQuestRecord->wNumStonesTouched;
	if (nCount < 0)
		return 0;
	if (nCount > 4)
	{
		GAMECOORD tCoord;

		if (nCount != 5)
			return 0;
	UnitSetMode(pObjectParam->hObject, 1);
	if (hObject)
		UnitSetMode(hObject, 6);
	pQuestRecord->bStonesDone = 1;
	QuestsRemoveItem(pObjectParam->ptGame, pObjectParam->hPlayer, A1Q4_CODE_DECIPHERED);
	pQuestRecord->nScrollsHeld--;
	tCoord.dwX = 0;
	tCoord.dwY = 0;
	for (i = 0; i < 5; i++)
	{
		if (pQuestRecord->awOrder[i] == 21)
		{
			hStone = SUnitFind(pObjectParam->ptGame, UNIT_OBJECT, pQuestRecord->adwStones[i]);
			if (hStone && UnitGetClass(hStone) == 21)
				UnitGetPosition(hStone, &tCoord);
		}
	}
	if (!tCoord.dwX)
	{
		DungeonRoomGetNear(UnitGetPathRoom(pObjectParam->hObject), &phNear, &dwNear);
		for (j = 0; j < dwNear; j++)
		{
			for (hStone = phNear[j]->ptUnitFirst; hStone; hStone = hNext)
			{
				hNext = hStone->ptRoomNext;
				if (UnitGetType(hStone) == UNIT_OBJECT && UnitGetClass(hStone) == 21)
				{
					UnitGetPosition(hStone, &tCoord);
					j = dwNear;
					break;
				}
			}
		}
	}
	if (tCoord.dwX)
	{
		nX = tCoord.dwX + 6;
		nY = tCoord.dwY - 3;
		hPortal = SkillsCreateMissileAt(pObjectParam->ptGame, pObjectParam->hPlayer, 0, 1, MISSILE_CAIRNSTONES, nX, nY);
		if (hPortal)
		{
			hRoom = UnitGetPathRoom(hPortal);
			DungeonRoomSetHold(hRoom, 0);
		}
	}
	if (pQuestInfo->bStatus < 4)
	{
		pQuestInfo->bStatusFlags = 0;
		QuestsSetStatus(pQuestInfo, 4, pObjectParam->hPlayer, A1Q4SendStatus, TRUE);
		wParty = SUnitGetParty(pObjectParam->hPlayer);
		if (wParty != 65535)
			PartyForEach(pObjectParam->ptGame, wParty, A1Q4CreditPartyMember, NULL);
		QuestRecordSetBit(pRecord, 4, 4);
	}
		QuestsSetAll(pQuestInfo->ptGame, 1);
	}
	else
	{
		UnitSetMode(pObjectParam->hObject, 1);
		if (hObject)
			UnitSetMode(hObject, pQuestRecord->wNumStonesTouched + 1);
	}
	return 0;
}

static void __fastcall A1Q4PlayerDropped(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A1Q4RECORD *pQuestRecord;
	DWORD dwCode;

	if (!pQuest->bActive)
		return;
	if (pQuest->bState == 6)
		return;
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	dwCode = ITEMSGetTypeCode(pqParam->hEventUnit);
	if (dwCode == A1Q4_CODE_DECIPHERED || dwCode == A1Q4_CODE_SCROLL)
		pQuestRecord->nScrollsHeld--;
	if (pQuestRecord->nScrollsHeld)
		return;
	if (pQuest->bState > 5)
		return;
	if (pQuestRecord->bStonesDone == 1)
		return;
	if (pQuestRecord->bTreePresent != 1)
		return;
#line 1015
	QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	A1Q4ResetTree(pQuest);
}

int __fastcall A1Q4OperateTree(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuestInfo;
	A1Q4RECORD *pQuestRecord;
	void *pRecord;
	UNIT *hItem;
	int nLevel;
	GAME *ptGame;
	UNIT *hPlayer;

	pQuestInfo = QuestsFind(pObjectParam->ptGame, 4);
#line 2088
	D2ASSERT(pQuestInfo != NULL);
	if (!pQuestInfo->bActive)
	{
		UnitSetMode(pObjectParam->hObject, 1);
		return 0;
	}
	if (pQuestInfo->bState >= 6)
		return 0;
	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	hPlayer = pObjectParam->hPlayer;
	ptGame = pObjectParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, 4, 0) == 1)
		return 0;
	if (StepTestGridBit(pRecord, 4, 1) == 1)
		return 0;
	if (ITEMSFindByType(pObjectParam->ptGame, pObjectParam->hPlayer, A1Q4_CODE_DECIPHERED) || ITEMSFindByType(pObjectParam->ptGame, pObjectParam->hPlayer, A1Q4_CODE_SCROLL))
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return 0;
	}
	pQuestRecord = (A1Q4RECORD *)pQuestInfo->pQuestRecord;
	SUnitSetEvent(pObjectParam->hPlayer, 45, NULL);
	pObjectParam->hObject->dwDropItemCode = A1Q4_CODE_SCROLL;
	A1Q4QuestStarted(pQuestInfo);
#line 2123
	QuestsSetState(pQuestInfo, 4, D2_THIS_FILE, __LINE__);
	hItem = ITEMSDropFromUnit(pObjectParam->ptGame, pObjectParam->hObject, 2, &nLevel, NULL, -1, FALSE);
	if (hItem)
	{
		pQuestInfo->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM] = A1Q4PlayerDropped;
		pQuestInfo->bStatusFlags = 0;
		QuestsSetStatus(pQuestInfo, 2, pObjectParam->hPlayer, A1Q4SendStatus, TRUE);
		pQuestRecord->bScrollItemIdSet = 1;
		pQuestRecord->dwScrollItemId = UnitGetId(hItem);
		pQuestRecord->dwTreeMode = 1;
		pQuestRecord->bScrollObtained = 1;
		pQuestRecord->nScrollsHeld++;
		UnitSetMode(pObjectParam->hObject, 1);
	}
	pQuestRecord->bTreePresent = 1;
	pQuestRecord->dwTreeId = UnitGetId(pObjectParam->hObject);
	return 0;
}

static void __fastcall A1Q4ResetTree(QUEST *pQuest  )
{
	A1Q4RECORD *pQuestRecord;
	UNIT *hObject;

	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bTreePresent == 1)
	{
		hObject = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->dwTreeId);
		if (hObject && UnitGetClass(hObject) == OBJECT_INIFUSS)
			UnitSetMode(hObject, 0);
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A1Q4SendStatus, TRUE);
#line 919
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
		pQuestRecord->dwTreeMode = 0;
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A1Q4UpdatePlayer);
		return;
	}
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 1, NULL, A1Q4SendStatus, TRUE);
#line 927
	QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	pQuestRecord->dwTreeMode = 0;
}

BOOL __fastcall A1Q4UpdatePlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	QUEST *pQuest;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 4, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 4, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 4);
	if (pQuest == NULL)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 4, 2);
		return FALSE;
	}
	if (pQuest->bState >= 3 && pQuest->bState <= 5)
		QuestRecordSetBit(pRecord, 4, 3);
	return FALSE;
}

void __fastcall A1Q4SendOrder(GAME *ptGame  , UNIT *hUnit )
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;
	SCMDQUESTINFO Cmd;
	CLIENT *ptClient;
	int idx;

	pQuest = QuestsFind(ptGame, 4);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->bOrderDrawn)
	{
		pQuestRecord->bOrderDrawn = 1;
		A1Q4DrawOrder(pQuest);
	}
	Cmd.bCmd = 80;
	Cmd.wQuest = 4;
#line 2169
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	for (idx = 0; idx < 5; idx++)
	{
		Cmd.wOrder[idx] = pQuestRecord->awOrder[idx] - 17;
#line 2175
		D2ASSERT(Cmd.wOrder[idx]<5);
	}
	SCmdSendQuestCommand(ptClient, &Cmd);
}

static void __fastcall A1Q4Activate(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A1Q4RECORD *pQuestRecord;
	WORD wNpcClass;

	wNpcClass = (WORD)UnitGetClass(pqParam->hEventUnit);
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	if (wNpcClass == MONSTER_AKARA)
	{
		if (pQuestRecord->bStatus1Pending == 1)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 1, pqParam->hPlayer, A1Q4SendStatus, TRUE);
			pQuestRecord->bStatus1Pending = 0;
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A1Q4UpdatePlayer);
		}
		if (pQuestRecord->bStatus3Pending == 1)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 3, pqParam->hPlayer, A1Q4SendStatus, TRUE);
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A1Q4UpdatePlayer);
			pQuestRecord->bStatus3Pending = 0;
		}
		return;
	}
	if (wNpcClass == MONSTER_DECKARDCAIN)
		pQuestRecord->bCainActivated = 1;
}

static void __fastcall A1Q4NpcMessage(QUEST *pQuestInfo  , QUESTPARAM *pqParam )
{
	A1Q4RECORD *pQuestRecord;
	WORD wNpcClass;
	WORD wMessage;
	void *pRecord;
	UNIT *hItem;
	GAME *ptGame;
	UNIT *hPlayer;
	int nLevel;
	int nQuality;

	pQuestRecord = (A1Q4RECORD *)pQuestInfo->pQuestRecord;
	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	ptGame = pqParam->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (wNpcClass == MONSTER_AKARA)
	{
		if (wMessage == 97)
		{
			pQuestRecord->bStatus1Pending = 1;
#line 333
			QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
			QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
			return;
		}
		if (wMessage == 112)
		{
			if (!ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_SCROLL))
				return;
			QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_SCROLL);
			hItem = QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_DECIPHERED, 0, 2, TRUE);
			if (hItem)
			{
			pQuestRecord->bStatus3Pending = 1;
			pQuestRecord->bScrollItemIdSet = 1;
			pQuestRecord->bScrollDeciphered = 1;
			pQuestRecord->dwScrollItemId = UnitGetId(hItem);
#line 351
			QuestsDebugMessage(pQuestInfo->ptGame, "deciphered scroll", D2_THIS_FILE, __LINE__);
#line 352
			QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
			pQuestInfo->bStatusFlags = 0;
			QuestsSetStatus(pQuestInfo, 3, pqParam->hPlayer, A1Q4SendStatus, FALSE);
			return;
			}
			pQuestRecord->nScrollsHeld--;
			return;
		}
		if (wMessage != 118)
			return;
		if (!StepTestGridBit(pRecord, 4, 1))
			return;
		QuestRecordSetBit(pRecord, 4, 0);
		QuestRecordClearBit(pRecord, 4, 1);
		QuestsPlayersAdd(&pQuestInfo->tPlayers, UnitGetId(pqParam->hPlayer));
		QuestsSendPlayerRecord(pQuestInfo->ptGame, pqParam->hPlayer);
		nLevel = 7;
		nQuality = 4;
		switch (pqParam->ptGame->bDifficultyLevel)
		{
		case 1:
			nQuality = 6;
			nLevel = 30;
			break;
		case 2:
			nQuality = 6;
			nLevel = 60;
			break;
		}
		QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_RING, nLevel, nQuality, TRUE);
		QuestsSendFlag(pqParam->hPlayer, 4);
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		if (StepTestGridBit(pRecord, 4, 13))
		{
			if (pQuestInfo->bStatus != 13)
				pQuestInfo->bStatus = 13;
			if (pQuestInfo->bState != 6)
			{
#line 399
				QuestsSetState(pQuestInfo, 6, D2_THIS_FILE, __LINE__);
			}
			if (!QuestsGetRecordBit(pqParam->ptGame, 4, 13))
			{
				QuestsSetRecordBit(pQuestInfo->ptGame, 4, 13);
#line 404
				D2ASSERTCODE(pQuestInfo->pSequence);
				pQuestInfo->pSequence(pQuestInfo);
			}
		}
		if (pQuestRecord->bCreditedPlayerSeen == 1)
			QuestsSetRecordBit(pQuestInfo->ptGame, 4, 13);
		return;
	}
	if (wNpcClass != MONSTER_DECKARDCAIN_265)
		return;
	if (wMessage == 125)
	{
		QuestsPlayersAdd(&pQuestInfo->tPlayers, UnitGetId(pqParam->hPlayer));
		QuestsPlayersRemove(&pQuestRecord->tPlayers1, UnitGetId(pqParam->hPlayer));
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	if (wMessage == 126 || wMessage == 123)
	{
		QuestsPlayersAdd(&pQuestRecord->tPlayers2, UnitGetId(pqParam->hPlayer));
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
	}
}

static void __fastcall A1Q4Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A1Q4RECORD *pQuestRecord;
	UNIT *hScroll;
	int nNpcClass;
	void *pRecord;
	DWORD dwStarted;
	DWORD dwCredited;
	int nTable;
	GAME *ptGame;
	UNIT *hPlayer;

	hScroll = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_SCROLL);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	if (nNpcClass == MONSTER_DECKARDCAIN)
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 9);
	if (pQuestRecord->bStonesDone == 1 && ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_DECIPHERED))
	{
		QuestsRemoveItem(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_DECIPHERED);
		pQuestRecord->nScrollsHeld--;
	}
	dwStarted = StepTestGridBit(pRecord, 4, 1);
	dwCredited = StepTestGridBit(pRecord, 4, 13);
	if (nNpcClass == MONSTER_DECKARDCAIN_265 && !QuestsPlayersFind(&pQuestRecord->tPlayers2, UnitGetId(pqParam->hPlayer)) && dwCredited)
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
		return;
	}
	if (dwStarted)
	{
		if (nNpcClass == MONSTER_DECKARDCAIN_265)
		{
			if (QuestsPlayersFind(&pQuestRecord->tPlayers2, UnitGetId(pqParam->hPlayer)))
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 7);
			else
				QuestsNpcTable(pQuest, pqParam->pTextList, 265, 5);
			return;
		}
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
		return;
	}
	if (QuestsPlayersFind(&pQuestRecord->tPlayers1, UnitGetId(pqParam->hPlayer)) == 1)
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
		return;
	}
	if (QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)) == 1 && nNpcClass == MONSTER_DECKARDCAIN_265 && !QuestsPlayersFind(&pQuestRecord->tPlayers2, UnitGetId(pqParam->hPlayer)))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, 265, 5);
		return;
	}
	if (QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)) == 1)
	{
		if (StepTestGridBit(pRecord, 4, 14))
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 8);
		else if (StepTestGridBit(pRecord, 4, 0))
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 7);
		return;
	}
	if (StepTestGridBit(pRecord, 4, 14))
		return;
	if (!pQuest->bState)
		return;
	if (StepTestGridBit(pRecord, 4, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 4, 15))
		return;
	if (hScroll == NULL && pQuest->bState == 4)
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 2);
		return;
	}
	if (hScroll)
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
		return;
	}
	if (pQuest->bState >= 6)
		return;
	nTable = sgnA1Q4NpcTable[pQuest->bState];
	if (nTable != -1 && (DWORD)nTable < 11)
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static void __fastcall A1Q4PlayerJoined(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A1Q4RECORD *pQuestRecord;
	UNIT *hDeciphered;
	UNIT *hScroll;

	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	hDeciphered = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_DECIPHERED);
	hScroll = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_SCROLL);
	if (hDeciphered)
		pQuestRecord->nScrollsHeld++;
	if (hScroll)
		pQuestRecord->nScrollsHeld++;
}

static void __fastcall A1Q4PlayerLeft(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A1Q4RECORD *pQuestRecord;

	QuestsPlayerDone(pQuest, pqParam);
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	QuestsPlayersRemove(&pQuestRecord->tPlayers1, UnitGetId(pqParam->hPlayer));
	QuestsPlayersRemove(&pQuestRecord->tPlayers2, UnitGetId(pqParam->hPlayer));
}

static void __fastcall A1Q4ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A1Q4RECORD *pQuestRecord;
	int nLevelNew;
	int nLevelOld;
	void *pRecord;
	UNIT *hObject;
	int nY;
	GAME *ptGame;
	UNIT *hPlayer;

	nLevelNew = pqParam->dwLevelNew;
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	nLevelOld = pqParam->dwLevelOld;
	if (nLevelNew == 38 && !pQuestRecord->bTownCainMade && !pQuestRecord->bQuestDone && pQuest->bState >= 6)
	{
		A1Q4QuestStarted(pQuest);
#line 1058
		QuestsSetState(pQuest, 5, D2_THIS_FILE, __LINE__);
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 4, pqParam->hPlayer, A1Q4SendStatus, FALSE);
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A1Q4UpdatePlayer);
	}
	if (nLevelOld == 1)
	{
		QuestsPlayerLeft(pQuest, pqParam);
		QuestsPlayersRemove(&pQuestRecord->tPlayers1, UnitGetId(pqParam->hPlayer));
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
			return;
		if (StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
			return;
		if (pQuest->bState == 2)
		{
#line 1078
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
		}
	}
	if (nLevelNew == 1)
	{
		pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
		if (!pQuestRecord->bCainStartPresent)
			return;
		hObject = SUnitFind(pqParam->ptGame, UNIT_OBJECT, pQuestRecord->dwCainStartId);
		if (hObject == NULL)
			return;
		if (pQuestRecord->bTownCainWanted != 1)
			return;
		if (pQuestRecord->bTownCainMade)
			return;
		nY = UnitReadY(hObject);

		A1Q4SpawnNpc(pqParam->ptGame, UnitGetPathRoom(hObject), (UnitReadX(hObject)), nY);
		return;
	}
	if (nLevelNew != 40)
		return;
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
		return;
	if (pQuestRecord->bQuestDone)
		return;
	if (pQuest->bState >= 6)
		return;
	A1Q4QuestStarted(pQuest);
	A1Q4SetDone(pQuest, 0, 1);
#line 1112
	QuestsSetState(pQuest, 7, D2_THIS_FILE, __LINE__);
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 5, pqParam->hPlayer, A1Q4SendStatus, TRUE);
	QuestsSetRecordBit(pQuest->ptGame, 4, 13);
	SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A1Q4FlagStarted);
	pQuestRecord->dwTreeMode = 1;
}

static void __fastcall A1Q4SpawnNpc(GAME *ptGame  , GAMEROOM *hRoom, int nX, int nY)
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;
	RECT atRect[2];
	GAMECOORD tCoord;
	GAMEROOM *hSpotRoom;
	UNIT *hMonster;
	int i;

	pQuest = QuestsFind(ptGame, 4);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	hSpotRoom = hRoom;
	DungeonRoomCopyRects(hRoom, atRect);
	tCoord.dwX = nX;
	tCoord.dwY = nY;
	for (i = 0; i <= 20; i++)
	{
		if ((int)tCoord.dwX >= atRect[0].left && (int)tCoord.dwY >= atRect[0].top && (int)tCoord.dwX < atRect[0].right + atRect[0].left - 1 && (int)tCoord.dwY < atRect[0].bottom + atRect[0].top - 1)
			goto found;
		tCoord.dwX++;
		tCoord.dwY++;
	}
	tCoord.dwX = nY;
found:
	QuestsFindSpot(hRoom, &tCoord, 2, 256, &hSpotRoom, 1);
	if (hSpotRoom == NULL)
	{
		hSpotRoom = hRoom;
		tCoord.dwX = nX;
		tCoord.dwY = nY;
	}
	hMonster = MonsterSpawn(ptGame, hSpotRoom, tCoord.dwX, tCoord.dwY, 265, 1, 5, 0);
	if (hMonster == NULL)
	{
		for (i = 0; i < 20; )
		{
			tCoord.dwX++;
			tCoord.dwY++;
			hSpotRoom = RoomFindAt(hSpotRoom, tCoord.dwX, tCoord.dwY);
			if (hSpotRoom == NULL)
			{
				hSpotRoom = hRoom;
				tCoord.dwX = nX;
				tCoord.dwY = nY;
			}
			QuestsFindSpot(hSpotRoom, &tCoord, 2, 256, &hSpotRoom, 2);
			if (hSpotRoom == NULL)
			{
				hSpotRoom = hRoom;
				tCoord.dwX = nX;
				tCoord.dwY = nY;
			}
			i++;
			hMonster = MonsterSpawn(ptGame, hSpotRoom, tCoord.dwX, tCoord.dwY, 265, 1, 10, 0);
			if (hMonster)
				break;
		}
		if (hMonster == NULL)
		{
			hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, 265, 1, 15, 0);
			if (hMonster == NULL)
				return;
		}
	}
	hMonster->dwFlags0 |= 50331648;
	pQuestRecord->bTownCainMade = 1;
	pQuestRecord->bTownCainWanted = 0;
	pQuestRecord->dwTownCainId = UnitGetId(hMonster);
}

static BOOL __fastcall A1Q4FlagStarted(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecord, 4, 0) && !StepTestGridBit(pRecord, 4, 1))
	{
		QuestRecordSetBit(pRecord, 4, 14);
		pQuest = QuestsFind(ptGame, 4);
		pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
		QuestsPlayersAdd(&pQuestRecord->tPlayers1, UnitGetId(hUnit));
	}
	return FALSE;
}

static void __fastcall A1Q4ItemAcquired(QUEST *pQuest  , QUESTPARAM *pqParam )
{
#line 1222
	QuestsDebugMessage(pQuest->ptGame, "cairn stone item acquired", D2_THIS_FILE, __LINE__);
	if (pQuest->bActive)
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A1Q4UpdatePlayer);
}

static void __fastcall A1Q4ResetUnlessStonesDone(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	if (((A1Q4RECORD *)pQuest->pQuestRecord)->bStonesDone == 1)
		return;
	if (pQuest->bState > 5)
		return;
#line 1281
	QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	A1Q4ResetTree(pQuest);
}

static BYTE __fastcall A1Q4Sequence(QUEST *pQuestInfo  )
{
	QUEST *pNextQuest;

	if (!pQuestInfo->bState && pQuestInfo->bActive == 1)
	{
		A1Q4QuestStarted(pQuestInfo);
#line 2193
		QuestsSetState(pQuestInfo, 1, D2_THIS_FILE, __LINE__);
		return TRUE;
	}
	if (pQuestInfo->bState != 6 && pQuestInfo->bActive)
		return TRUE;
	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 2201
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

void __fastcall A1Q4SetCreditedPlayerSeen(GAME *ptGame);
void __fastcall A1Q4SetTownCainWanted(GAME *ptGame);

static void __fastcall A1Q4PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A1Q4RECORD *pQuestRecord;
	void *pRecord;
	UNIT *hDeciphered;
	UNIT *hScroll;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	if (StepTestGridBit(pRecord, 4, 0) == 1)
	{
		A1Q4SetTownCainWanted(pQuest->ptGame);
		QuestsSetRecordBit(pQuest->ptGame, 4, 13);
		pQuestRecord->dwGibbetMode = 3;
		pQuestRecord->bDoneBefore = 1;
		pQuestRecord->bStonesOpenOnStart = 1;
	}
	else if (StepTestGridBit(pRecord, 4, 15) == 1)
	{
		A1Q4SetTownCainWanted(pQuest->ptGame);
		A1Q4SetCreditedPlayerSeen(pQuest->ptGame);
		pQuestRecord->dwGibbetMode = 3;
		pQuestRecord->bDoneBefore = 1;
		pQuestRecord->bStonesOpenOnStart = 1;
	}
	else if (StepTestGridBit(pRecord, 4, 4) == 1)
	{
		pQuest->bStatus = 4;
		pQuest->bState = 5;
		pQuestRecord->bDoneBefore = 1;
		pQuestRecord->bScrollDeciphered = 1;
		pQuestRecord->bStonesOpenOnStart = 1;
		pQuestRecord->bScrollObtained = 1;
		pQuestRecord->dwTreeMode = 1;
	}
	else if (StepTestGridBit(pRecord, 4, 3) == 1)
	{
		pQuest->bStatus = 1;
		pQuest->bState = 3;
	}
	else if (StepTestGridBit(pRecord, 4, 2) == 1)
	{
		pQuest->bStatus = 1;
		pQuest->bState = 2;
	}
	hDeciphered = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_DECIPHERED);
	hScroll = ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A1Q4_CODE_SCROLL);
	if (hDeciphered)
		pQuestRecord->nScrollsHeld++;
	if (hScroll)
		pQuestRecord->nScrollsHeld++;
	if (hDeciphered)
	{
		pQuest->bState = 5;
		pQuest->bStatus = 3;
		pQuestRecord->bScrollDeciphered = 1;
		pQuestRecord->bScrollObtained = 1;
		pQuestRecord->dwTreeMode = 1;
		return;
	}
	if (hScroll)
	{
		pQuestRecord->bScrollObtained = 1;
		pQuest->bState = 4;
		pQuest->bStatus = 2;
		pQuestRecord->dwTreeMode = 1;
	}
}

static BOOL A1Q4TestPlayerBit(GAME *ptGame, UNIT *hPlayer, int nBit)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	return StepTestGridBit(pRecord, 4, nBit);
}

static BOOL A1Q4TestQuestBit(GAME *ptGame, UNIT *hPlayer, int nQuest, int nBit)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	return StepTestGridBit(pRecord, nQuest, nBit);
}

static void A1Q4SetPlayerBit(GAME *ptGame, UNIT *hPlayer, int nBit)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	QuestRecordSetBit(pRecord, 4, nBit);
}

static BOOL __fastcall A1Q4FlagInLevel39(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A1Q4UnitKilled(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	int nLevel;
	int i;

	if (pqParam->hPlayer)
	{
		if (A1Q4TestPlayerBit(pqParam->ptGame, pqParam->hPlayer, 10))
			return;
		if (pqParam->ptGame->fExpansion)
		{
			if (!A1Q4TestQuestBit(pqParam->ptGame, pqParam->hPlayer, 40, 0))
				return;
		}
		else if (!A1Q4TestQuestBit(pqParam->ptGame, pqParam->hPlayer, 26, 0))
			return;
		A1Q4SetPlayerBit(pqParam->ptGame, pqParam->hPlayer, 10);
	}
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A1Q4FlagInLevel39);
	QuestsDropItem(pQuest, pqParam, 64);
	pqParam->hEventUnit->dwDropItemCode = A1Q4_CODE_POTION;
	for (i = 0; i < 8; i++)
		ITEMSDropFromUnit(pqParam->ptGame, pqParam->hEventUnit, 0, &nLevel, NULL, -1, FALSE);
}

void __fastcall A1Q4Init(QUEST *pQuest  )
{
	A1Q4RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A1Q4ChangedLevel;
	pQuest->pCallback[4] = A1Q4ItemAcquired;
	pQuest->pCallback[6] = A1Q4ResetUnlessStonesDone;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A1Q4PlayerJoined;
	pQuest->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM] = A1Q4PlayerDropped;
	pQuest->pCallback[8] = A1Q4UnitKilled;
	pQuest->ptNpcTables = sgtA1Q4Npcs;
	pQuest->eFilter = 4;
	pQuest->bStatus = 0;
	pQuest->bCallbacksEnabled = 1;
	pQuest->pStatusFilter = NULL;
	pQuest->bDoneStateMin = 6;
	pQuest->pActiveFilter = A1Q4Active;
	pQuest->pCallback[0] = A1Q4Talk;
	pQuest->pCallback[11] = A1Q4NpcMessage;
	pQuest->pCallback[10] = A1Q4PlayerLeft;
	pQuest->pCallback[2] = A1Q4Activate;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A1Q4PlayerStarted;
	pQuest->pSequence = A1Q4Sequence;
	pQuest->dwNextQuestId = 3;
#line 2399
	pQuestRecord = (A1Q4RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A1Q4RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	memset(pQuestRecord, 0, sizeof(A1Q4RECORD));
	pQuestRecord->wNumStonesTouched = 0;
	pQuestRecord->bOrderDrawn = 0;
	pQuestRecord->bScrollDeciphered = 0;
	pQuestRecord->bScrollItemIdSet = 0;
	pQuestRecord->wNoScrollTouches = 0;
	pQuestRecord->dwInvisibleObjectId = 0;
	pQuestRecord->bInvisibleObjectPresent = 0;
	pQuestRecord->dwTreeId = 0;
	pQuestRecord->dwScrollItemId = 0;
	pQuestRecord->bTreePresent = 0;
	pQuestRecord->bCainTimerPending = 0;
	pQuestRecord->dwTreeMode = 0;
	pQuestRecord->dwGibbetMode = 0;
	pQuestRecord->bQuestDone = 0;
	pQuestRecord->abStones[0] = 0;
	pQuestRecord->abStones[1] = 0;
	pQuestRecord->abStones[2] = 0;
	pQuestRecord->abStones[3] = 0;
	pQuestRecord->abStones[4] = 0;
	pQuestRecord->bTownCainMade = 0;
	pQuestRecord->bTownCainWanted = 0;
	pQuestRecord->bCainFreed = 0;
	pQuestRecord->bCainNotCreated = 0;
	pQuestRecord->bStatus1Pending = 0;
	pQuestRecord->bStatus3Pending = 0;
	QuestsPlayersClear(&pQuestRecord->tPlayers1);
	QuestsPlayersClear(&pQuestRecord->tPlayers2);
}

static BOOL __fastcall A1Q4FlagInLevel39(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom && DungeonRoomGetLevelId(hRoom) == 39)
		A1Q4SetPlayerBit(ptGame, hUnit, 10);
	return FALSE;
}

void __fastcall A1Q4SetCreditedPlayerSeen(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 4);
	if (pQuest == NULL)
		return;
	((A1Q4RECORD *)pQuest->pQuestRecord)->bCreditedPlayerSeen = 1;
}

void __fastcall A1Q4SetTownCainWanted(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 4);
	if (pQuest == NULL)
		return;
	((A1Q4RECORD *)pQuest->pQuestRecord)->bTownCainWanted = 1;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00593f80), line 2461 */
BOOL __fastcall A1Q4IsCainNotCreated(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 4);
#line 2461
	D2ASSERT(pQuest);
	return ((A1Q4RECORD *)pQuest->pQuestRecord)->bCainNotCreated;
}

void __fastcall A1Q4TreeObjInit(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 4);
	if (pQuest)
	{
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	pQuestRecord->bTreePresent = 1;
	if (!pQuest->bActive || pQuestRecord->bQuestDone)
		pQuestRecord->dwTreeMode = 1;
	UnitSetMode(ptInit->hObject, pQuestRecord->dwTreeMode);
	return;
	}
	if (UnitGetMode(ptInit->hObject) != OBJMODE_OPENED)
		UnitSetMode(ptInit->hObject, 2);
}

void __fastcall A1Q4AttachObjInit(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 4);
	if (pQuest)
	{
		QuestsAttachUnit(pQuest->ptGame, ptInit->hObject, 4);
		return;
	}
	if (UnitGetMode(ptInit->hObject) != OBJMODE_OPENED)
		UnitSetMode(ptInit->hObject, 2);
}

void __fastcall A1Q4CairnObjInit(QUEST *pQuest  , OBJINIT *ptInit )
{
	A1Q4RECORD *pQuestRecord;

	if (pQuest == NULL)
		return;
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	UnitSetMode(ptInit->hObject, pQuestRecord->dwGibbetMode);
	pQuestRecord->bGibbetPresent = 1;
	pQuestRecord->dwGibbetId = UnitGetId(ptInit->hObject);
}

void __fastcall A1Q4RemovePlayer(GAME *ptGame  , UNIT *hUnit )
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 4);
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	QuestsPlayersRemove(&pQuestRecord->tPlayers1, UnitGetId(hUnit));
}

void __fastcall A1Q4EnteredLevel(GAME *ptGame  , UNIT *hUnit )
{
	void *pRecord;
	QUEST *pQuest;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	pQuest = QuestsFind(ptGame, 4);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
		return;
	if (((A1Q4RECORD *)pQuest->pQuestRecord)->bQuestDone)
		return;
	if (pQuest->bState >= 6)
		return;
	A1Q4QuestStarted(pQuest);
	A1Q4SetDone(pQuest, 0, 1);
#line 2557
	QuestsSetState(pQuest, 7, D2_THIS_FILE, __LINE__);
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 5, hUnit, A1Q4SendStatus, TRUE);
	QuestsSetRecordBit(ptGame, 4, 13);
	SUnitIterate(ptGame, UNIT_PLAYER, NULL, A1Q4FlagStarted);
}

void __fastcall A1Q4NpcObjInit(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 4);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	pQuestRecord->dwCainStartId = UnitGetId(ptInit->hObject);
	pQuestRecord->bCainStartPresent = 1;
	pQuestRecord->nCainStartX = ptInit->nX;
	pQuestRecord->nCainStartY = ptInit->nY;
	if (pQuestRecord->bTownCainWanted == 1 && !pQuestRecord->bTownCainMade)
		A1Q4SpawnNpc(ptInit->ptGame, ptInit->hRoom, ptInit->nX, ptInit->nY);
}

BOOL __fastcall A1Q4CastAtSpot(GAME *ptGame  , UNIT *hUnit )
{
	GAMEROOM *hRoom;
	GAMEROOM *hSpotRoom;
	GAMECOORD tCoord;

	if (!QuestsGetRecordBit(ptGame, 4, 11) && !A1Q4TestPlayerBit(ptGame, hUnit, 10) && ((!ptGame->fExpansion && A1Q4TestQuestBit(ptGame, hUnit, 26, 0)) || (ptGame->fExpansion && A1Q4TestQuestBit(ptGame, hUnit, 40, 0))))
	{
		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom && DungeonRoomGetLevelId(hRoom) == 1)
		{
			hSpotRoom = NULL;
			UnitGetPosition(hUnit, &tCoord);
			QuestsFindSpot(hRoom, &tCoord, 3, 1024, &hSpotRoom, 4);
			if (hSpotRoom && SkillsOpenPortal(ptGame, hUnit, hSpotRoom, tCoord.dwX, tCoord.dwY, LEVEL_ACT_1_MOO_MOO_FARM, 0, 60, 0))
			{
				QuestsSetRecordBit(ptGame, 4, 11);
				return TRUE;
			}
		}
	}
	SUnitSetEvent(hUnit, 20, hUnit);
	return FALSE;
}

void __fastcall A1Q4EventObjInit(OBJINIT *ptInit  )
{
	UnitSetMode(ptInit->hObject, 1);
	EventAdd(ptInit->ptGame, ptInit->hObject, 7, ptInit->ptGame->nFrame + 25, 0, 0);
}

void __fastcall A1Q4OperateEvent(QUEST *pQuest  , UNIT *hObject )
{
	A1Q4RECORD *pQuestRecord;

	switch (UnitGetMode(hObject))
	{
	case OBJMODE_OPERATING:
		UnitSetMode(hObject, 2);
		break;
	case OBJMODE_OPENED:
		pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
		if (DungeonRoomGetLevelId(UnitGetPathRoom(hObject)) == 1)
		{
			if (++pQuestRecord->nTownPortalTicks > 5)
				pQuestRecord->bTownCainArrived = 1;
			if (pQuestRecord->bTownCainArrived)
				UnitSetMode(hObject, 3);
		}
		else if (pQuestRecord->bCainArrived)
			UnitSetMode(hObject, 3);
		break;
	case OBJMODE_SPECIAL1:
		UnitSetMode(hObject, 4);
		break;
	}
	EventAdd(pQuest->ptGame, hObject, 7, pQuest->ptGame->nFrame + 25, 0, 0);
}

BOOL __fastcall A1Q4GetCainWalkSpot(GAME *ptGame  , UNIT *hUnit , GAMECOORD *ptCoord)
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 4);
	if (pQuest == NULL || !pQuest->bActive)
		return FALSE;
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->bTownCainPortalMade || pQuestRecord->bTownCainArrived)
		return FALSE;
	ptCoord->dwX = pQuestRecord->tCainWalkSpot.dwX;
	ptCoord->dwY = pQuestRecord->tCainWalkSpot.dwY;
	return TRUE;
}

BOOL __fastcall A1Q4CreateObject(GAME *ptGame  , UNIT *hUnit )
{
	QUEST *pQuest;
	A1Q4RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	UNIT *hObject;

	pQuest = QuestsFind(ptGame, 4);
	if (pQuest == NULL)
		return TRUE;
	pQuestRecord = (A1Q4RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bCainPortalMade)
		return TRUE;
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), pQuestRecord->tCainPortalSpot.dwX, pQuestRecord->tCainPortalSpot.dwY);
	if (hRoom == NULL)
	{
		pQuestRecord->tCainPortalSpot.dwX += 3;
		pQuestRecord->tCainPortalSpot.dwY += 3;
		return TRUE;
	}
	hObject = SUnitCreate(UNIT_OBJECT, 189, pQuestRecord->tCainPortalSpot.dwX, pQuestRecord->tCainPortalSpot.dwY, ptGame, hRoom, 1, 1, 0);
	if (hObject)
	{
		pQuestRecord->bCainPortalMade = 1;
		pQuestRecord->dwCainPortalId = UnitGetId(hObject);
	}
	return TRUE;
}
/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005946d0), and the line numbers of the file are 1.10's; the field, new in 1.07, has no other user */
void __fastcall A1Q4SetField(GAME *ptGame, UNIT *hUnit, DWORD dwId)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 4);
	if (pQuest == NULL)
		return;
	((A1Q4RECORD *)pQuest->pQuestRecord)->field_b0 = dwId;
}
