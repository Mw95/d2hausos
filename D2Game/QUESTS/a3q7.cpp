#define D2_THIS_FILE "..\\D2Game/Quests/a3q7.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "QUESTS.h"
#include "a3q7.h"
#include "../UNIT/SUnit.h"
#include "../MONSTER/MonsterSpawn.h"

#define A3Q7_MONSTER 368
#define A3Q7_OBJECT 131

static int sgnA3Q7Spots[8][2] =
	{
		{-3, -3},
		{-3, 0},
		{-3, 3},
		{0, -3},
		{0, 3},
		{3, -3},
		{3, 0},
		{-3, 3},
};

void __fastcall A3Q7PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
BYTE __fastcall A3Q7Timer(GAME *ptGame, QUEST *pQuest);
BOOL __fastcall A3Q7FlagInAct(GAME *ptGame, UNIT *hUnit, void *pArg);

void __fastcall A3Q7ObjectsDone(GAME *ptGame, UNIT *hObject)
{
	QUEST *pQuest = NULL;
	A3Q6RECORD *pQuestRecord;
	UNIT *hFound;

	pQuest = QuestsFind(ptGame, 20);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A3Q6RECORD *)pQuest->pQuestRecord;
	pQuestRecord->dwHellgateMode = 2;
	pQuestRecord->dwBridgeMode = 2;
	if (pQuestRecord->bHellgatePresent)
	{
		hFound = SUnitFind(ptGame, UNIT_OBJECT, pQuestRecord->dwHellgateId);
		if (hFound)
			UnitSetMode(hFound, 1);
	}
	if (!pQuestRecord->bBridgePresent)
		return;
	hFound = SUnitFind(ptGame, UNIT_OBJECT, pQuestRecord->dwBridgeId);
	if (hFound)
		UnitSetMode(hFound, 2);
}

BOOL __fastcall A3Q7GetSpot(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord)
{
	QUEST *pQuest = NULL;
	A3Q7RECORD *pQuestRecord;
	BOOL bBlocked;

	pQuest = QuestsFind(ptGame, 28);
	if (pQuest)
	{
		pQuestRecord = (A3Q7RECORD *)pQuest->pQuestRecord;
		if (!pQuestRecord->bSpotSet)
			return FALSE;
		*ptCoord = pQuestRecord->tSpot;
		bBlocked = FALSE;
		if (!pQuestRecord->bSpotMoved)
		{
			ptCoord->dwY -= 20;
			pQuestRecord->bSpotMoved = 1;
			bBlocked = UnitTestLineBlockedToPoint(hUnit, ptCoord->dwX, ptCoord->dwY, 15361);
			if (!bBlocked)
				pQuestRecord->tSpot = *ptCoord;
			else
			{
				ptCoord->dwY += 9;
				bBlocked = UnitTestLineBlockedToPoint(hUnit, ptCoord->dwX, ptCoord->dwY, 15361);
				if (!bBlocked)
					pQuestRecord->tSpot = *ptCoord;
				else
				{
					ptCoord->dwX += 2;
					bBlocked = UnitTestLineBlockedToPoint(hUnit, ptCoord->dwX, ptCoord->dwY, 15361);
					if (!bBlocked)
					{
						pQuestRecord->tSpot = *ptCoord;
						return TRUE;
					}
					ptCoord->dwX -= 4;
					bBlocked = UnitTestLineBlockedToPoint(hUnit, ptCoord->dwX, ptCoord->dwY, 15361);
					if (!bBlocked)
					{
						pQuestRecord->tSpot = *ptCoord;
						return TRUE;
					}
					*ptCoord = pQuestRecord->tSpot;
					ptCoord->dwY -= 8;
					bBlocked = UnitTestLineBlockedToPoint(hUnit, ptCoord->dwX, ptCoord->dwY, 15361);
					if (!bBlocked)
						pQuestRecord->tSpot = *ptCoord;
				}
			}
		}
		if (!bBlocked)
			return TRUE;
		ptCoord->dwY += 5;
		pQuestRecord->tSpot = *ptCoord;
		return TRUE;
	}
	return FALSE;
}

void __fastcall A3Q7InitDarkWandererStart(OBJINIT *ptInit)
{
	QUEST *pQuest = NULL;
	A3Q7RECORD *pQuestRecord;
	GAMEROOM *hRoom;

	pQuest = QuestsFind(ptInit->ptGame, 28);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A3Q7RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bDarkWandererPending)
	{
		pQuestRecord->tSpot.dwX = ptInit->nX + 7;
		pQuestRecord->tSpot.dwY = ptInit->nY;
		hRoom = RoomFindAt(ptInit->hRoom, pQuestRecord->tSpot.dwX, pQuestRecord->tSpot.dwY);
		if (MonsterSpawn(ptInit->ptGame, hRoom, pQuestRecord->tSpot.dwX, pQuestRecord->tSpot.dwY, A3Q7_MONSTER, 1, -1, 0))
			pQuestRecord->bDarkWandererPending = 0;
	}
	pQuestRecord->bSpotSet = 1;
}

BYTE __fastcall A3Q7StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);

BYTE __fastcall A3Q7Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);

void __fastcall A3Q7Init(QUEST *pQuest)
{
	A3Q7RECORD *pQuestRecord;

	memset(pQuest->pCallback, 0, (NUM_QUESTCALLBACKS) * sizeof(pQuest->pCallback[0]));
	pQuest->ptNpcTables = NULL;
	pQuest->bState = 0;
	pQuest->bStatus = 0;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A3Q7PlayerStarted;
	pQuest->bCallbacksEnabled = 1;
#line 185
	pQuestRecord = (A3Q7RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A3Q7RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	memset(pQuestRecord, 0, sizeof(A3Q7RECORD));
	pQuest->eFilter = 16;
	pQuest->pStatusFilter = A3Q7StatusFilter;
	pQuest->pActiveFilter = A3Q7Active;
	((A3Q7RECORD *)pQuest->pQuestRecord)->bDarkWandererPending = 1;
}

BYTE __fastcall A3Q7StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	return FALSE;
}

BYTE __fastcall A3Q7Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	return FALSE;
}

void __fastcall A3Q7PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	void *pRecordX;
	GAME *ptGame;
	DWORD dwDone;
	UNIT *hPlayer;

	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecordX = PlayerReadQuestRecord(ptGame, hPlayer);
	dwDone = StepTestGridBit(pRecordX, 32, 0);
	if (dwDone != 1)
		return;
	QuestsSetRecordBit(pQuest->ptGame, 32, 13);
	((A3Q7RECORD *)pQuest->pQuestRecord)->bDarkWandererPending = 0;
}

void __fastcall A3Q7StartTimer(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest = NULL;
	A3Q7RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 28);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A3Q7RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bTimerDone)
		return;
	if (pQuestRecord->bTimerPending)
		return;
	pQuestRecord->bTimerPending = 1;
	pQuestRecord->dwMonsterId = UnitGetId(hUnit);
	QuestsAddTimer(pQuest, A3Q7Timer, 2);
}

BYTE __fastcall A3Q7Timer(GAME *ptGame, QUEST *pQuest)
{
	D2SEED *ptSeed;
	A3Q7RECORD *pQuestRecord;
	UNIT *hUnit;
	GAMEROOM *hRoom;
	GAMEROOM *hSpotRoom;
	GAMECOORD tCoord;
	GAMECOORD tSpot;
	DWORD dwRow;

	pQuestRecord = (A3Q7RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->bTimerDone)
	{
		SUnitIterate(ptGame, UNIT_PLAYER, NULL, A3Q7FlagInAct);
		pQuestRecord->bTimerDone = 1;
		pQuestRecord->bTimerPending = 0;
		hUnit = SUnitFind(ptGame, UNIT_MONSTER, pQuestRecord->dwMonsterId);
		if (hUnit)
		{
			ptSeed = QuestsGetSeed(ptGame);
			dwRow = SeedRoll(ptSeed, 2);
			hRoom = UnitGetPathRoom(hUnit);
			UnitGetPosition(hUnit, &tCoord);
			for (; dwRow < 8; dwRow++)
			{
				tSpot = tCoord;
				tSpot.dwX += sgnA3Q7Spots[dwRow][0];
				tSpot.dwY += sgnA3Q7Spots[dwRow][1];
				QuestsFindSpot(hRoom, &tSpot, 3, 16145, &hSpotRoom, 11);
				if (hSpotRoom)
					SUnitCreate(UNIT_OBJECT, A3Q7_OBJECT, tSpot.dwX, tSpot.dwY, ptGame, hSpotRoom, 1, 0, 0);
			}
		}
	}
	return TRUE;
}

BOOL __fastcall A3Q7FlagInAct(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	DWORD dwLevelId;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 32, 0))
		return FALSE;
	if (!UnitGetPathRoom(hUnit))
		return FALSE;
	dwLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(hUnit));
	if (!dwLevelId)
		return FALSE;
	if (DrlgGetActNum(dwLevelId) != 2)
		return FALSE;
	QuestRecordSetBit(pRecord, 32, 0);
	return FALSE;
}
