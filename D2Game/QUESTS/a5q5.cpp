/* The statement logic of the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "..\\D2Game/Quests/a5q5.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterMode.h"
#include "../PLAYER/Player.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitInactive.h"
#include "QUESTS.h"
#include "a2q6.h"
#include "a5q5.h"

#define A5Q5_NPC		515
#define A5Q5_LEVEL		120

static QUESTNPCTABLE sgtA5Q5Npcs[9] =
{
	{ { { 515, 20153, { 0, 0 }, 0 } }, 1 },
	{ { { 511, 20157, { 0, 0 }, 2 }, { 520, 20155, { 0, 0 }, 2 }, { 513, 20158, { 0, 0 }, 2 }, { 515, 20154, { 0, 0 }, 2 }, { 512, 20156, { 0, 0 }, 2 } }, 5 },
	{ { { 511, 20162, { 0, 0 }, 2 }, { 520, 20160, { 0, 0 }, 2 }, { 512, 20161, { 0, 0 }, 2 }, { 513, 20163, { 0, 0 }, 2 }, { 515, 20159, { 0, 0 }, 2 } }, 5 },
	{ { { 511, 20167, { 0, 0 }, 2 }, { 520, 20165, { 0, 0 }, 2 }, { 512, 20166, { 0, 0 }, 2 }, { 513, 20168, { 0, 0 }, 2 }, { 515, 20164, { 0, 0 }, 2 } }, 5 },
	{ { { 537, 20002, { 0, 0 }, 0 }, { 538, 20002, { 0, 0 }, 0 }, { 539, 20002, { 0, 0 }, 0 } }, 3 },
	{ { { 511, 20167, { 0, 0 }, 0 }, { 520, 20165, { 0, 0 }, 0 }, { 512, 20166, { 0, 0 }, 0 }, { 513, 20168, { 0, 0 }, 0 }, { 515, 20164, { 0, 0 }, 0 } }, 5 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA5Q5NpcTable[7] = { -1, 0, 1, 2, 3, 4, 0 };

void __fastcall PlrEvalLevelUp(GAME *ptGame, UNIT *hPlayer);

static void __fastcall A5Q5ResetAncients(GAME *ptGame, QUEST *pQuest, A5Q5RECORD *pQuestRecord);
static void __fastcall A5Q5Reward(GAME *ptGame, UNIT *hPlayer);
BYTE __fastcall A5Q5Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
static void __fastcall A5Q5Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q5SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q5NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q5FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q5Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q5UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A5Q5Timer(GAME *ptGame, QUEST *pQuest);
static BOOL __fastcall A5Q5FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q5CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q5ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A5Q5Sequence(QUEST *pQuestInfo);
static void __fastcall A5Q5PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A5Q5RemovePortal(GAME *ptGame, UNIT *hPlayer, void *pArg);
BOOL __fastcall A5Q5CountPlayers(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q5PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);

static __inline void A5Q5PutToSleep(GAME *ptGame, QUEST *pQuest)
{
	((A5Q5RECORD *)pQuest->pQuestRecord)->bActivatable = 0;
	((A5Q5RECORD *)pQuest->pQuestRecord)->bStarted = 0;
	A5Q5ResetAncients(ptGame, pQuest, (A5Q5RECORD *)pQuest->pQuestRecord);
}

void __fastcall A5Q5SpawnAncient(QUEST *pQuest, UNIT *hObject)
{
	A5Q5RECORD *pQuestRecord;
	GAMECOORD tCoord;
	UNIT *hMonster;
	int nStatue;
	int nClass;

	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (UnitGetMode(hObject) == OBJMODE_SPECIAL2)
		return;
	if (pQuestRecord->nSpawned >= A5Q5_STATUES)
		return;
	switch (UnitGetClass(hObject))
	{
	case OBJECT_STATUE:
		nStatue = 1;
		nClass = sgptDataTables->pwSuperUniqueLookup[45];
		break;
	case OBJECT_STATUE_475:
		nStatue = 0;
		nClass = sgptDataTables->pwSuperUniqueLookup[43];
		break;
	case OBJECT_STATUE_476:
		nStatue = 2;
		nClass = sgptDataTables->pwSuperUniqueLookup[44];
		break;
	default:
		return;
	}
	if (pQuestRecord->nPortals > 0)
	{
		A5Q5ResetAncients(pQuest->ptGame, pQuest, pQuestRecord);
		return;
	}
	UnitGetPosition(hObject, &tCoord);
	hMonster = QuestsSpawnPreset(pQuest->ptGame, hObject, &tCoord, 2, nClass);
	if (hMonster == NULL)
	{
		EventAdd(pQuest->ptGame, hObject, 7, pQuest->ptGame->nFrame + 10, 0, 0);
		return;
	}
	if (UnitGetMode(hObject) != OBJMODE_SPECIAL2)
	{
		UnitSetMode(hObject, 4);
		pQuestRecord->anStatueModes[nStatue] = 4;
	}
	pQuestRecord->abAncientAlive[pQuestRecord->nSpawned] = 1;
	pQuestRecord->adwAncientIds[pQuestRecord->nSpawned] = UnitGetId(hMonster);
	pQuestRecord->nSpawned++;
	pQuestRecord->nLeft++;
	pQuestRecord->bAncientsUp = 1;
}

static void __fastcall A5Q5ResetAncients(GAME *ptGame, QUEST *pQuest, A5Q5RECORD *pQuestRecord)
{
	MONMODECHANGE tModeChange;
	UNIT *hMonster;
	UNIT *hObject;
	DWORD dwId;
	int i;

	for (i = 0; i < A5Q5_STATUES; i++)
	{
		if (!pQuestRecord->abAncientAlive[i])
			continue;
		dwId = pQuestRecord->adwAncientIds[i];
		hMonster = SUnitFind(ptGame, UNIT_MONSTER, dwId);
		if (hMonster)
		{
			if (StatsGetState(hMonster, STATE_UNINTERRUPTABLE))
				SUnitSetStateEndLinked(hMonster, FALSE);
			if (UnitGetPathRoom(hMonster))
			{
				MonsterModeInit(hMonster, MONMODE_DEAD, &tModeChange);
				MonsterModeSet(ptGame, &tModeChange, TRUE);
				DungeonRoomAddNode(UnitGetPathRoom(hMonster), 1, dwId);
				UnitClearCollision(hMonster);
				UnitRoomRemoveUnit(hMonster);
			}
			pQuestRecord->nSpawned--;
			pQuestRecord->nLeft--;
		}
		else
			SUnitInactiveRemoveClass(ptGame, 1, (WORD)(540 + i), 4);
		pQuestRecord->abAncientAlive[i] = 0;
	}
	pQuestRecord->bAncientsUp = 0;
	for (i = 0; i < A5Q5_STATUES; i++)
	{
		pQuestRecord->abStatueWaking[i] = 0;
		hObject = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->adwStatueIds[i]);
		if (hObject)
			UnitSetMode(hObject, 0);
		pQuestRecord->anStatueModes[i] = 0;
	}
	pQuestRecord->nAltarMode = 0;
	hObject = SUnitFind(ptGame, UNIT_OBJECT, pQuestRecord->dwAltarId);
	if (hObject)
		UnitSetMode(hObject, 0);
}

void __fastcall A5Q5CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 39, 0))
		return;
	if (StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0) < (ptGame->bDifficultyLevel + 1) * 20)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 4)
		return;
	QuestRecordSetBit(pRecord, 39, 0);
	QuestRecordSetBit(pRecord, 39, 13);
	A5Q5Reward(ptGame, hUnit);
}

static void __fastcall A5Q5Reward(GAME *ptGame, UNIT *hPlayer)
{
	DWORD dwExperience;
	DWORD dwNeeded;
	int nStep;
	int nMaxLevel;
	int nLevel;
	int nNext;
	DWORD dwClassId;

	QuestsSendPlayerRecord(ptGame, hPlayer);
	dwExperience = 1400000;
	switch (ptGame->bDifficultyLevel)
	{
	case 1:
		dwExperience = 20000000;
		break;
	case 2:
		dwExperience = 40000000;
		break;
	}
	dwClassId = UnitGetClass(hPlayer);
	nMaxLevel = DataTblsGetMaxLevel(dwClassId);
	nLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
	if (nLevel >= nMaxLevel)
		return;
	nStep = DataTblsGetExperience(dwClassId, nLevel + 1) - DataTblsGetExperience(dwClassId, nLevel);
	if ((int)dwExperience > nStep)
		dwExperience = nStep;
	while (nLevel < nMaxLevel && dwExperience)
	{
		nNext = StatsUnitGetBaseValue(hPlayer, STATS_NEXTEXP, 0);
		dwNeeded = nNext - StatsUnitGetBaseValue(hPlayer, STATS_EXPERIENCE, 0);
		if (dwExperience >= dwNeeded)
		{
			StatsUnitSetValue(hPlayer, STATS_EXPERIENCE, nNext, 0);
			StatsUnitSetValue(hPlayer, STATS_LASTEXP, dwNeeded, 0);
			PlrEvalLevelUp(ptGame, hPlayer);
			dwExperience -= dwNeeded;
			nLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
		}
		else
		{
			dwExperience += StatsUnitGetBaseValue(hPlayer, STATS_EXPERIENCE, 0);
			StatsUnitSetValue(hPlayer, STATS_EXPERIENCE, dwExperience, 0);
			dwExperience = 0;
		}
	}
}

BYTE __fastcall A5Q5Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A5Q5_NPC && pQuest->bState == 1)
	{
		if (!StepTestGridBit(pPlayerRecord, pQuest->eFilter, 0))
			return TRUE;
		return FALSE;
	}
	return FALSE;
}

static void __fastcall A5Q5Activate(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q5RECORD *pQuestRecord;

	if ((WORD)UnitGetClass(pqParam->hEventUnit) != A5Q5_NPC)
		return;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bNpcMessageDone == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q5SendStatus, TRUE);
		pQuestRecord->bNpcMessageDone = 0;
	}
}

static BOOL __fastcall A5Q5SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 39, 0) || StepTestGridBit(pRecord, 39, 15)) && !StepTestGridBit(pRecord, 39, 13) && !StepTestGridBit(pRecord, 39, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 35);
	return FALSE;
}

static void __fastcall A5Q5NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q5RECORD *pQuestRecord;
	UNIT *ahStatues[A5Q5_STATUES];
	WORD wNpcClass;
	WORD wMessage;
	int i;

	wMessage = (WORD)pqParam->dwMessage;
	wNpcClass = (WORD)pqParam->dwNpcClass;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (wMessage == 20153)
	{
		if (wNpcClass == A5Q5_NPC)
		{
			if (!pQuest->bActive || pQuest->bState != 1)
				return;
#line 413
			QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
			if (pQuest->bStatus != 1)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 1, NULL, A5Q5SendStatus, TRUE);
			}
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q5FlagPlayer);
			pQuestRecord->bNpcMessageDone = 1;
			return;
		}
	}
	else if (wMessage == 20002)
	{
		if (pQuest->bActive && pQuest->bState < 4 && pQuest->bStatus != 3)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 3, NULL, A5Q5SendStatus, TRUE);
		}
		if (pQuestRecord->nPortals > 0)
			return;
		for (i = 0; i < A5Q5_STATUES; i++)
		{
			if (pQuestRecord->anStatueModes[i])
				return;
		}
		for (i = 0; i < A5Q5_STATUES; i++)
		{
			ahStatues[i] = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->adwStatueIds[i]);
			if (ahStatues[i] == NULL)
				return;
			DungeonRoomSetHold(UnitGetPathRoom(ahStatues[i]), 0);
		}
		for (i = 0; i < A5Q5_STATUES; i++)
		{
			UnitSetMode(ahStatues[i], 3);
			UnitClearCollision(ahStatues[i]);
			EventAdd(pQuest->ptGame, ahStatues[i], 7, pQuest->ptGame->nFrame + 20, 0, 0);
			pQuestRecord->anStatueModes[i] = 3;
		}
		pQuestRecord->nSpawned = 0;
		pQuestRecord->nLeft = 0;
		pQuestRecord->bStarted = 1;
		pQuestRecord->bActivatable = 1;
		return;
	}
	else if (wMessage == 20169)
	{
		QuestRecordSetBit(PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer), 39, 4);
		return;
	}
	switch (wNpcClass)
	{
	case 511:
		if (wMessage == 20167)
			QuestRecordSetBit(PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 5);
		break;
	case 520:
		if (wMessage == 20165)
			QuestRecordSetBit(PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 6);
		break;
	case 512:
		if (wMessage == 20166)
			QuestRecordSetBit(PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 7);
		break;
	case 513:
		if (wMessage == 20168)
			QuestRecordSetBit(PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 8);
		break;
	case 515:
		if (wMessage == 20164)
			QuestRecordSetBit(PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 9);
		break;
	}
}

static BOOL __fastcall A5Q5FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 39, 0) == 1)
		return FALSE;
	if (StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0) < (ptGame->bDifficultyLevel + 1) * 20)
		return FALSE;
	pQuest = QuestsFind(ptGame, 35);
	if (pQuest == NULL)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 39, 2);
		return FALSE;
	}
	if (pQuest->bState == 3)
		QuestRecordSetBit(pRecord, 39, 3);
	return FALSE;
}

static void __fastcall A5Q5Talk(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q5RECORD *pQuestRecord;
	void *pRecord;
	DWORD dwBit0;
	DWORD dwBit13;
	int nNpcClass;
	int nTable;

	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	pRecord = PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer);
	dwBit0 = StepTestGridBit(pRecord, pQuest->eFilter, 0);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	if (!pQuest->bActive)
		return;
	if (dwBit0)
	{
		dwBit13 = StepTestGridBit(pRecord, pQuest->eFilter, 13);
		switch (nNpcClass)
		{
		case 511:
			if (!StepTestGridBit(pRecord, pQuest->eFilter, 5))
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
			else if (dwBit13)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
			break;
		case 520:
			if (!StepTestGridBit(pRecord, pQuest->eFilter, 6))
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
			else if (dwBit13)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
			break;
		case 512:
			if (!StepTestGridBit(pRecord, pQuest->eFilter, 7))
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
			else if (dwBit13)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
			break;
		case 513:
			if (!StepTestGridBit(pRecord, pQuest->eFilter, 8))
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
			else if (dwBit13)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
			break;
		case 515:
			if (!StepTestGridBit(pRecord, pQuest->eFilter, 9))
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
			else if (dwBit13)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
			break;
		}
		return;
	}
	if (nNpcClass >= 537 && nNpcClass <= 539 && !pQuestRecord->bStarted)
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
	nTable = sgnA5Q5NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 9)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static void __fastcall A5Q5PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QuestsPlayersRemove(&pQuest->tPlayers, UnitGetId(pqParam->hPlayer));
}

static void __fastcall A5Q5UnitKilled(QUEST *pQuestInfo, QUESTPARAM *pqParam)
{
	A5Q5RECORD *pQuestRecord;
	MISSILECREATE tCreate;
	QUEST *pNextQuest;
	UNIT *hStatue;
	UNIT *hMissile;
	DWORD dwStatueId;
	void *pRecord;

	pQuestRecord = (A5Q5RECORD *)pQuestInfo->pQuestRecord;
	if (!pQuestRecord->bActivatable || !pQuestRecord->bStarted || pQuestRecord->nPortals)
		return;
	if (!pQuestRecord->bTimerSet)
	{
		pQuestRecord->bTimerSet = 1;
		QuestsAddTimer(pQuestInfo, A5Q5Timer, 2);
	}
	switch (UnitGetClass(pqParam->hEventUnit))
	{
	case 540:
		pQuestRecord->abStatueWaking[2] = 1;
		dwStatueId = pQuestRecord->adwStatueIds[2];
		break;
	case 541:
		pQuestRecord->abStatueWaking[0] = 1;
		dwStatueId = pQuestRecord->adwStatueIds[0];
		break;
	case 542:
		pQuestRecord->abStatueWaking[1] = 1;
		dwStatueId = pQuestRecord->adwStatueIds[1];
		break;
	default:
		return;
	}
	hStatue = SUnitFind(pQuestInfo->ptGame, UNIT_OBJECT, dwStatueId);
	if (hStatue)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 1056;
		tCreate.eMissile = 541;
		tCreate.hSource = pqParam->hEventUnit;
		tCreate.hSpawnLocation = pqParam->hEventUnit;
		tCreate.nDX = UnitReadX(hStatue);
		tCreate.nDY = UnitReadY(hStatue);
		tCreate.nLevel = 1;
		hMissile = MissilesCreate(pQuestInfo->ptGame, &tCreate);
		if (hMissile)
			MissileSetScratchFirst(hMissile, dwStatueId);
	}
	QuestsSetAll(pQuestInfo->ptGame, 18);
	pQuestRecord->nLeft--;
	if (pQuestRecord->nLeft)
		return;
	pQuestRecord->bDone = 1;
	if (!pQuestInfo->bActive)
		return;
	if (pqParam->hPlayer)
	{
		pRecord = PlayerReadQuestRecord(pQuestInfo->ptGame, pqParam->hPlayer);
		if (!StepTestGridBit(pRecord, 39, 0) && StatsUnitGetBaseValue(pqParam->hPlayer, STATS_LEVEL, 0) >= (pQuestInfo->ptGame->bDifficultyLevel + 1) * 20)
		{
			QuestRecordSetBit(pRecord, 39, 0);
			QuestRecordSetBit(pRecord, 39, 13);
			A5Q5Reward(pqParam->ptGame, pqParam->hPlayer);
		}
	}
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A5Q5CreditNear);
	SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A5Q5FlagSeen);
#line 842
	QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
	SUnitCreate(UNIT_OBJECT, 561, UnitReadX(pqParam->hEventUnit), UnitReadY(pqParam->hEventUnit), pqParam->ptGame, UnitGetPathRoom(pqParam->hEventUnit), 1, 0, 0);
	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 855
		D2ASSERTCODE(pQuestInfo->pSequence);
		pNextQuest->pSequence(pNextQuest);
	}
	if (pQuestInfo->bStatus != 13)
	{
		pQuestInfo->bStatusFlags = 0;
		QuestsSetStatus(pQuestInfo, 13, NULL, A5Q5SendStatus, TRUE);
	}
}

static BYTE __fastcall A5Q5Timer(GAME *ptGame, QUEST *pQuest)
{
	A5Q5RECORD *pQuestRecord;
	UNIT *hStatue;
	OBJECTSTXT *ptObjectTxt;
	BYTE fMissing;
	int i;

	fMissing = FALSE;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->nPortals && pQuestRecord->bActivatable)
	{
		for (i = 0; i < A5Q5_STATUES; i++)
		{
			if (!pQuestRecord->abStatueWaking[i])
				continue;
			hStatue = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->adwStatueIds[i]);
			if (hStatue)
			{
				UnitSetMode(hStatue, 1);
				ptObjectTxt = ObjTblsGetObject(UnitGetClass(hStatue));
				EventAdd(ptGame, hStatue, EVENT_MODEEND, ptGame->nFrame + ((DWORD)ptObjectTxt->FrameCnt[1] >> 8), 0, 0);
				pQuestRecord->abStatueWaking[i] = 0;
				pQuestRecord->anStatueModes[i] = 2;
			}
			else
				fMissing = TRUE;
		}
		if (fMissing)
			return FALSE;
	}
	pQuestRecord->bTimerSet = 0;
	return TRUE;
}

static BOOL __fastcall A5Q5FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 39, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 39, 13) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 39, 14);
	QuestsSendFlagInAct(hUnit, 35, 0);
	return FALSE;
}

static BOOL __fastcall A5Q5CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuestInfo;
	GAMEROOM *hRoom;
	void *pRecord;
	WORD wParty;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	pQuestInfo = QuestsFind(ptGame, 35);
#line 725
	D2ASSERT(pQuestInfo != NULL);
	if (StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0) < (ptGame->bDifficultyLevel + 1) * 20)
		return FALSE;
	if (DungeonRoomGetLevelId(hRoom) != A5Q5_LEVEL)
		return FALSE;
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, pQuestInfo->eFilter, 0))
		return FALSE;
	QuestRecordSetBit(pRecord, pQuestInfo->eFilter, 13);
	QuestRecordSetBit(pRecord, pQuestInfo->eFilter, 0);
	A5Q5Reward(ptGame, hUnit);
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A5Q5CreditPartyMember, NULL);
	return FALSE;
}

static void __fastcall A5Q5ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q5RECORD *pQuestRecord;
	void *pRecord;
	UNIT *hPlayer;
	UNIT *hDoor;
	GAME *ptGame;
	int nLevelOld;
	int nLevelNew;
	BYTE fChanged;

	nLevelOld = pqParam->dwLevelOld;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	nLevelNew = pqParam->dwLevelNew;
	if (nLevelOld == 109)
	{
		QuestsPlayerLeft(pQuest, pqParam);
		if (!pQuest->bActive)
			return;
		if (pQuest->bState == 2)
		{
			hPlayer = pqParam->hPlayer;
			ptGame = pqParam->ptGame;
			pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
			if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
				return;
#line 899
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
			if (pQuest->bStatus != 1)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 1, NULL, A5Q5SendStatus, TRUE);
			}
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q5FlagPlayer);
		}
	}
	if (nLevelNew != A5Q5_LEVEL)
		return;
	fChanged = FALSE;
	if (pQuest->bStatus < 2 && pQuest->bState > 2)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 2, NULL, A5Q5SendStatus, TRUE);
		fChanged = TRUE;
	}
	if (pQuest->bState < 3)
	{
#line 919
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
		fChanged = TRUE;
	}
	if (fChanged)
		SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q5FlagPlayer);
	if (!pQuestRecord->bDone && pQuestRecord->bDoorPending)
	{
		hDoor = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->dwDoorId);
		if (hDoor && !pQuestRecord->nDoorMode)
		{
			pQuestRecord->nDoorMode = 2;
			UnitSetMode(hDoor, 1);
		}
	}
}

static BYTE __fastcall A5Q5Sequence(QUEST *pQuestInfo)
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
#line 981
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static void __fastcall A5Q5PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	void *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;

	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (!StepTestGridBit(pRecord, pQuest->eFilter, 0) && !StepTestGridBit(pRecord, pQuest->eFilter, 15))
	{
		if (StepTestGridBit(pRecord, pQuest->eFilter, 3) == 1)
		{
			pQuest->bStatus = 1;
			pQuest->bState = 3;
			return;
		}
		if (StepTestGridBit(pRecord, pQuest->eFilter, 2) == 1)
		{
			pQuest->bStatus = 1;
			pQuest->bState = 2;
		}
		return;
	}
	((A5Q5RECORD *)pQuest->pQuestRecord)->bDoorOpen = 1;
}

void __fastcall A5Q5Init(QUEST *pQuest)
{
	A5Q5RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[10] = A5Q5PlayerLeft;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A5Q5ChangedLevel;
	pQuest->pCallback[8] = A5Q5UnitKilled;
	pQuest->pCallback[0] = A5Q5Talk;
	pQuest->pCallback[2] = A5Q5Activate;
	pQuest->pCallback[11] = A5Q5NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A5Q5PlayerStarted;
	pQuest->ptNpcTables = sgtA5Q5Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 1053
	pQuestRecord = (A5Q5RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A5Q5RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	pQuest->eFilter = 39;
	pQuest->pStatusFilter = NULL;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A5Q5Active;
	pQuest->pSequence = A5Q5Sequence;
	pQuest->dwNextQuestId = 36;
	memset(pQuestRecord, 0, sizeof(A5Q5RECORD));
}

void __fastcall A5Q5PortalOpened(GAME *ptGame, UNIT *hPortal)
{
	QUEST *pQuest;

	if (DungeonRoomGetLevelId(UnitGetPathRoom(hPortal)) != A5Q5_LEVEL)
		return;
	pQuest = QuestsFind(ptGame, 35);
	if (((A5Q5RECORD *)pQuest->pQuestRecord)->bDone)
		return;
	((A5Q5RECORD *)pQuest->pQuestRecord)->nPortals++;
	A5Q5PutToSleep(ptGame, pQuest);
}

void __fastcall A5Q5PortalClosed(GAME *ptGame, UNIT *hPortal)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;

	if (DungeonRoomGetLevelId(UnitGetPathRoom(hPortal)) != A5Q5_LEVEL)
		return;
	pQuest = QuestsFind(ptGame, 35);
	((A5Q5RECORD *)pQuest->pQuestRecord)->nPortals--;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->nPortals && pQuestRecord->bStarted)
		pQuestRecord->bActivatable = 1;
}

BOOL __fastcall A5Q5NotActivatable(GAME *ptGame)
{
	return !((A5Q5RECORD *)QuestsFind(ptGame, 35)->pQuestRecord)->bActivatable;
}

void __fastcall A5Q5MonsterSpawned(GAME *ptGame, UNIT *hUnit)
{
}

int __fastcall A5Q5GetPortals(GAME *ptGame)
{
	return ((A5Q5RECORD *)QuestsFind(ptGame, 35)->pQuestRecord)->nPortals;
}

BOOL __fastcall A5Q5IsActivatable(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 35);
	if (pQuest && ((A5Q5RECORD *)pQuest->pQuestRecord)->bActivatable)
		return TRUE;
	return FALSE;
}

BOOL __fastcall A5Q5AncientsBeaten(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 35);
	if (pQuest && ((A5Q5RECORD *)pQuest->pQuestRecord)->bAncientsUp && !((A5Q5RECORD *)pQuest->pQuestRecord)->nLeft)
		return TRUE;
	return FALSE;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0058d030), and the line numbers of the file are 1.10's */
UNIT *__fastcall A5Q5FindAncient(GAME *ptGame, int nClass)
{
	A5Q5RECORD *pQuestRecord;
	UNIT *hAncient;
	int i;

	pQuestRecord = (A5Q5RECORD *)QuestsFind(ptGame, 35)->pQuestRecord;
	for (i = 0; i < pQuestRecord->nSpawned; i++)
	{
		hAncient = SUnitFind(ptGame, UNIT_MONSTER, pQuestRecord->adwAncientIds[i]);
		if (UnitGetClass(hAncient) == nClass)
			return hAncient;
	}
	return NULL;
}

BOOL __fastcall A5Q5SummitClosed(GAME *ptGame, UNIT *hPlayer, int nLevelId)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 35);
	if (!pQuest->bActive)
		return FALSE;
	return !((A5Q5RECORD *)pQuest->pQuestRecord)->bDone;
}

static __inline void A5Q5SetStatueMode(A5Q5RECORD *pQuestRecord, UNIT *hObject)
{
	int nStatue;

	switch (UnitGetClass(hObject))
	{
	case OBJECT_STATUE:
		nStatue = 1;
		break;
	case OBJECT_STATUE_475:
		nStatue = 0;
		break;
	case OBJECT_STATUE_476:
		nStatue = 2;
		break;
	default:
		return;
	}
	UnitSetMode(hObject, pQuestRecord->anStatueModes[nStatue]);
}

void __fastcall A5Q5ObjInitStatueA(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 35);
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	pQuestRecord->adwStatueIds[0] = UnitGetId(ptInit->hObject);
	A5Q5SetStatueMode(pQuestRecord, ptInit->hObject);
}

void __fastcall A5Q5ObjInitStatueB(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 35);
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	pQuestRecord->adwStatueIds[1] = UnitGetId(ptInit->hObject);
	A5Q5SetStatueMode(pQuestRecord, ptInit->hObject);
}

void __fastcall A5Q5ObjInitStatueC(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 35);
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	pQuestRecord->adwStatueIds[2] = UnitGetId(ptInit->hObject);
	A5Q5SetStatueMode(pQuestRecord, ptInit->hObject);
}

BOOL __fastcall A5Q5OperateStatueA(OBJOPERATE *pObjectParam)
{
	SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
	return FALSE;
}

BOOL __fastcall A5Q5OperateStatueB(OBJOPERATE *pObjectParam)
{
	SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
	return FALSE;
}

BOOL __fastcall A5Q5OperateStatueC(OBJOPERATE *pObjectParam)
{
	SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
	return FALSE;
}

void __fastcall A5Q5ObjInitAltar(OBJINIT *ptInit)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 35);
	if (pQuest == NULL)
		return;
	((A5Q5RECORD *)pQuest->pQuestRecord)->dwAltarId = UnitGetId(ptInit->hObject);
	UnitSetMode(ptInit->hObject, ((A5Q5RECORD *)pQuest->pQuestRecord)->nAltarMode);
}

void __fastcall A5Q5ObjInitDoor(OBJINIT *ptInit)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 35);
	if (pQuest == NULL)
		return;
	if (((A5Q5RECORD *)pQuest->pQuestRecord)->bDoorOpen)
	{
		UnitSetMode(ptInit->hObject, 2);
		return;
	}
	UnitSetMode(ptInit->hObject, 0);
}

void __fastcall A5Q5RemovePortals(GAME *ptGame)
{
	SUnitIterate(ptGame, UNIT_PLAYER, NULL, A5Q5RemovePortal);
}

BOOL __fastcall A5Q5OperateAltar(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;
	UNIT *hObject;

	pQuest = QuestsFind(pObjectParam->ptGame, 35);
	if (pQuest == NULL)
		return FALSE;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (UnitGetMode(pObjectParam->hObject))
		return FALSE;
	if (!pQuest->bActive)
	{
		if (pQuestRecord->nPortals > 0)
			A5Q5RemovePortals(pObjectParam->ptGame);
		QuestsSendUnitMessage(pObjectParam->hPlayer, pObjectParam->hObject, 20002);
	}
	else if (pQuest->bState < 4)
	{
		if (pQuestRecord->nPortals > 0)
			A5Q5RemovePortals(pObjectParam->ptGame);
		QuestsSendUnitMessage(pObjectParam->hPlayer, pObjectParam->hObject, 20002);
		if (pQuest->bState < 2)
#line 1439
			QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
		if (pQuest->bStatus != 3)
			QuestsSetStatus(pQuest, 3, NULL, A5Q5SendStatus, TRUE);
	}
	hObject = pObjectParam->hObject;
	if (!UnitGetMode(hObject))
	{
		UnitSetMode(hObject, 1);
		pQuestRecord->nAltarMode = 2;
	}
	return FALSE;
}

BOOL __fastcall A5Q5RemovePortal(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	UNIT *hPortal;

	hPortal = SUnitFind(ptGame, UNIT_OBJECT, PlayerGetPortalId(hPlayer));
	if (hPortal && DungeonRoomGetLevelId(UnitGetPathRoom(hPortal)) == A5Q5_LEVEL)
		PlayerRemovePortal(ptGame, hPlayer);
	return FALSE;
}

BOOL __fastcall A5Q5OperateDoor(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;
	OBJECTSTXT *pObjectTxt;
	void *pRecord;

	pQuest = QuestsFind(pObjectParam->ptGame, 35);
	if (pQuest == NULL)
		return FALSE;
	pRecord = PlayerReadQuestRecord(pObjectParam->ptGame, pObjectParam->hPlayer);
	if (!StepTestGridBit(pRecord, pQuest->eFilter, 0) && !StepTestGridBit(pRecord, pQuest->eFilter, 1))
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return FALSE;
	}
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (pQuest->bActive && !pQuestRecord->bDone)
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return FALSE;
	}
	if (pQuestRecord->bAncientsUp && !pQuestRecord->bDone)
	{
		SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		return FALSE;
	}
	pObjectTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	switch (UnitGetMode(pObjectParam->hObject))
	{
	case OBJMODE_NEUTRAL:
		UnitSetMode(pObjectParam->hObject, 1);
		DungeonRoomSetHold(UnitGetPathRoom(pObjectParam->hObject), 0);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, ((DWORD)pObjectTxt->FrameCnt[1] >> 8) + pObjectParam->ptGame->nFrame, 0, 0);
		break;
	case OBJMODE_OPENED:
		A2Q6OperateTiles(pObjectParam);
		DungeonRoomSetHold(UnitGetPathRoom(pObjectParam->hObject), 1);
		break;
	}
	return FALSE;
}

void __fastcall A5Q5PlayerDied(GAME *ptGame, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	if (DungeonRoomGetLevelId(hRoom) != A5Q5_LEVEL)
		return;
	pQuest = QuestsFind(ptGame, 35);
	if (pQuest == NULL || !pQuest->bActive)
		return;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->nPortals || pQuestRecord->bDone || !pQuestRecord->bActivatable)
		return;
	pQuestRecord->nPlayers = 0;
	SUnitIterate(ptGame, UNIT_PLAYER, NULL, A5Q5CountPlayers);
	if (pQuestRecord->nPlayers)
		return;
	A5Q5PutToSleep(ptGame, pQuest);
}

BOOL __fastcall A5Q5CountPlayers(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom && DungeonRoomGetLevelId(hRoom) == A5Q5_LEVEL && UnitGetMode(hUnit) && UnitGetMode(hUnit) != 17)
		((A5Q5RECORD *)QuestsFind(ptGame, 35)->pQuestRecord)->nPlayers++;
	return FALSE;
}

BOOL __fastcall A5Q5OperateSign(OBJOPERATE *pObjectParam)
{
	if (StepTestGridBit(PlayerReadQuestRecord(pObjectParam->ptGame, pObjectParam->hPlayer), 39, 0) && !StepTestGridBit(PlayerReadQuestRecord(pObjectParam->ptGame, pObjectParam->hPlayer), 39, 4))
		QuestsSendUnitMessage(pObjectParam->hPlayer, pObjectParam->hObject, 20169);
	return FALSE;
}

void __fastcall A5Q5ObjInitGate(OBJINIT *ptInit)
{
	A5Q5RECORD *pQuestRecord;

	pQuestRecord = (A5Q5RECORD *)QuestsFind(ptInit->ptGame, 35)->pQuestRecord;
	pQuestRecord->bDoorPending = 1;
	pQuestRecord->dwDoorId = UnitGetId(ptInit->hObject);
	UnitSetMode(ptInit->hObject, pQuestRecord->nDoorMode);
	if (!pQuestRecord->bDone && pQuestRecord->nDoorMode != 2)
	{
		pQuestRecord->nDoorMode = 2;
		UnitSetMode(ptInit->hObject, 1);
	}
}

BOOL __fastcall A5Q5OperateGate(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;
	UNIT *hObject;

	pQuest = QuestsFind(pObjectParam->ptGame, 35);
	if (pQuest == NULL)
		return FALSE;
	hObject = pObjectParam->hObject;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	switch (UnitGetMode(hObject))
	{
	case OBJMODE_OPENED:
		if (!pQuestRecord->bDone)
			SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
		else if (pQuestRecord->bAncientsUp)
		{
			UnitSetMode(hObject, 0);
			pQuestRecord->nDoorMode = 0;
		}
	case OBJMODE_OPERATING:
		if (!pQuestRecord->bDone)
		{
			SUnitSetEvent(pObjectParam->hPlayer, 19, pObjectParam->hPlayer);
			UnitSetMode(pObjectParam->hObject, 2);
			break;
		}
		pQuestRecord->nDoorMode = 0;
		UnitSetMode(pObjectParam->hObject, 0);
		break;
	case OBJMODE_NEUTRAL:
		if (!pQuestRecord->bDone)
		{
			UnitSetMode(hObject, 1);
			pQuestRecord->nDoorMode = 2;
			break;
		}
		A2Q6OperateTiles(pObjectParam);
		break;
	}
	return FALSE;
}
