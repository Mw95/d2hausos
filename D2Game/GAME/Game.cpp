#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\GAME\\Game.cpp"	/* The statement logic of GameInitSeed, GameInitNewRooms, GamePopulateRoom, GameDescribeMonster, GameDescribeItem, GameEnterAct, GameBroadcastThread and GameStartBroadcast follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */

#include <stdio.h>
#include "../D2game.h"
#include "../StormTableMembers.h"
#include "D2Macros.h"
#include "Arena.h"
#include "CCmd.h"
#include "Clients.h"
#include "Event.h"
#include "Game.h"
#include "Level.h"
#include "SCmd.h"
#include "Task.h"
#include "../MONSTER/MonsterMsg.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../OBJECTS/Objects.h"
#include "../OBJECTS/objrgn.h"
#include "../PLAYER/PlrSave.h"
#include "../PLAYER/PlrMsg.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/Party.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitInactive.h"
#include "../UNIT/sunitproxy.h"
#include "D2Net.h"
#include "D2Lang.h"
#include "Fog.h"

#define GAME_MAXNAMETRIES	100
#define GAME_NUMCLASSES		7
#define GAME_UNITTYPES		5
#define GAME_UNITBUCKETS	128
#define GAME_HEARTBEAT		45000
#define MAX_UPDATES			55u

static GAMEHANDLES hGameArray;
#define RESERVED_SLOT ((DWORD)-1)
static GAME *sgptFirstGame;
static BOOL sgbHeartbeat = TRUE;
static WORD sgwNextGameId = 1;
static DWORD sgdwGameSeed = 0xFFFFFFFF;
static int sgnUnread64 = 100;
static BOOL sgbFixedRate = TRUE;
static DWORD sgdwMeasuredFps = 25;
static CRITICAL_SECTION sgtGameListLock = { 0 };
static GAMEDATATBL *sgptGameDataTbl = NULL;

static DWORD sgdwExportValue = 0;
static DWORD sgdwExportValueReset = 0;
static DWORD sgdwStartAct = 0;
static DWORD sgdwMaxPoolSize = 0;
static BOOL sgbSendUpdates = FALSE;
EVENTCALLBACKTABLE *ptEventCallbackTable = NULL;
static BOOL sgfEventCallbacks = FALSE;
static LONG sglWatchdogConnections = 0; static DWORD PLACEHOLDER_UnreferencedData_6fd7476c = 0; /* STAND-IN: dead data: an unreferenced .bss dword of 1.04b's Game.obj (1.09: sglWatchdogConnections, new, sits in front of it; on this line to keep __LINE__) */
static DWORD sgdwPoolTick = 0;
static DWORD sgdwLastFrameTime = 0;
static DWORD sgdwLastSendTime = 0;

typedef void (__fastcall *PFNGETDESCRIPTION)(char *szOut, DWORD dwClassId);

static WORD GameNextId(void);
BOOL GameNameInUse(const char *szName);
void __fastcall GameSetUniqueName(GAME *ptGame, char *szName, DWORD dwUnused);
void __stdcall GameDropClient(DWORD dwClientId, const char *pszFile, int nLine);
void GameReportPlayers(GAME *ptGame);
void GameEndClient(DWORD dwClientId);
CLIENT *__fastcall ClientsNew(GAME *ptGame, DWORD dwClientId, BYTE bClass, const char *szName, const char *szAccount, DWORD dwTokenResult, BYTE bArg, DWORD dwUnused1, DWORD dwUnused2);
void __fastcall GameLeaveClient(GAME *ptGame, CLIENT *ptClient, DWORD bReason);
static void __fastcall GameSendClientData(GAME *ptGame, CLIENT *ptClient);
void __fastcall GameOnEndGame(DWORD dwClientId, BOOL bNotify);
static void GameCountFrame(GAME *ptGame);
static void GameCheckHeartbeats(GAME *ptGame, BOOL *pbDropped);
static void __fastcall GameUpdateClients(GAME *ptGame);
static void __fastcall GameReleaseRooms(GAME *ptGame);
static void __fastcall GameReleaseRoomUnits(GAME *ptGame, GAMEROOM *hRoom);
static void __fastcall GameSendClientUpdates(GAME *ptGame, CLIENT *ptClient, BOOL bUpdate, DWORD dwUnused);
void __fastcall GameClose(DWORD dwGame);
void __fastcall GameFree(DWORD dwGame, GAME *ptGame);
void __fastcall GameForEachClient(GAME *ptsGame, void (__fastcall *pfn)(CLIENT *, void *), void *pArg);
void __fastcall GameDescribePlayer(char *szOut, DWORD dwClassId);
void __fastcall GameDescribeMonster(char *szOut, DWORD dwClassId);
void __fastcall GameDescribeObject(char *szOut, DWORD dwClassId);
void __fastcall GameDescribeItem(char *szOut, DWORD dwClassId);
void __fastcall GameDescribeMissile(char *szOut, DWORD dwClassId);
static void __fastcall GameClientUnitGone(CLIENT *ptClient, UNIT *hUnit);
void __fastcall GameFindHostClient(CLIENT *ptClient, CLIENT **pptFound);
void __fastcall GameFindFirstClient(CLIENT *ptClient, CLIENT **pptFound);



static void __fastcall GameNoCloseGame(DWORD dwGameId, DWORD dwProduct, DWORD nPlayers, DWORD dwSeconds)
{
}

static void __fastcall GameNoLeaveGame(DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4, DWORD dw5, DWORD dw6, DWORD dw7, DWORD dw8, DWORD dw9, DWORD dw10, DWORD dw11, DWORD dw12, DWORD dw13, DWORD dw14, DWORD dw15)
{
}

static void __fastcall GameNoGetCharacter(DWORD *pdwDatabase, char *szName, DWORD dwClientId, char *szAccount)
{
}

static void __fastcall GameNoSaveCharacter(DWORD *pdwDatabase, const char *pszName, const char *pszAccount, BYTE *pbData, int nLength, DWORD dwTokenResult)
{
}

static void __cdecl GameNoLogMessage(int nLevel, const char *pszFormat, ...)
{
}

static void __fastcall GameNoEnterGame(DWORD dwGameId, char *szName, DWORD dwClass, DWORD dwLevel, DWORD dwFlags)
{
}

static BOOL __fastcall GameNoFindPlayerToken(char *szName, DWORD dwToken, DWORD dwGameId, char *szAccount, DWORD *pdwResult, DWORD *pdwArg1, DWORD *pdwArg2)
{
	return FALSE;
}

static void __fastcall GameNoSaveGuild(DWORD dw1, DWORD dw2, DWORD dw3)
{
}

static void __fastcall GameNoUnlockCharacter(DWORD *pdwDatabase, char *szName, char *szAccount)
{
}

static void __fastcall GameNoGuildEvent(DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)
{
}

static void __fastcall GameNoReportPlayer(char *szName, DWORD dwClass, DWORD dwLevel, __int64 nExperience, DWORD dwFlags, DWORD *pdwField158)
{
}

static void __fastcall GameNoLevelUp(DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)
{
}

static void __fastcall GameNoGetWatcherInfo(WATCHERINFO *ptInfo)
{
}

static DWORD __fastcall GameNoNewDatabaseGame(void)
{
	return 0;
}

static void __fastcall GameNoRelockCharacter(DWORD *pdwDatabase, char *szName, char *szAccount)
{
}

static const DWORD sgadwNoCommonData[20] = { 0 };

static void *__fastcall GameNoCommonHook(void)
{
	return (void *)sgadwNoCommonData;
}

static void __fastcall GameNoSlot40(DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)
{
}

static void __fastcall GameNoSlot44(DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4, DWORD dw5, DWORD dw6)
{
}

EVENTCALLBACKTABLE gtNoEventCallbacks =
{
	GameNoCloseGame,
	(PFNLEAVEGAME)GameNoLeaveGame,
	(void *)GameNoGetCharacter,
	(void *)GameNoSaveCharacter,
	(PFNSERVERLOGMESSAGE)GameNoLogMessage,
	(void *)GameNoEnterGame,
	(void *)GameNoFindPlayerToken,
	(PFNSAVEDATABASEGUILD)GameNoSaveGuild,
	(void *)GameNoUnlockCharacter,
	(void *)GameNoGuildEvent,
	(void *)GameNoReportPlayer,
	(void *)GameNoLevelUp,
	(PFNGETWATCHERINFO)GameNoGetWatcherInfo,
	(void *)GameNoNewDatabaseGame,
	(void *)GameNoRelockCharacter,
	(void *)GameNoCommonHook,
	(void *)GameNoSlot40,
	(void *)GameNoSlot44,
};
static int sgnFps = 25;
static PFNGETDESCRIPTION sgpfnGetDescription[GAME_UNITTYPES] =
{
	GameDescribePlayer,
	GameDescribeMonster,
	GameDescribeObject,
	GameDescribeItem,
	GameDescribeMissile,
};

void __cdecl GameLog(int nLevel, const char *pszFormat, ...)
{
	char szMessage[4096];
	va_list pArgs;

	va_start(pArgs, pszFormat);
	vsprintf(szMessage, pszFormat, pArgs);
	va_end(pArgs);

	if (ptEventCallbackTable && ptEventCallbackTable->fpServerLogMessage)
	{
		ptEventCallbackTable->fpServerLogMessage(nLevel, "%s", szMessage);
		return;
	}
	switch (nLevel)
	{
	case 1:
		ErrorManagerLog("%s", szMessage);
		break;
	}
}

BOOL __cdecl GameServerInit(void)
{
	int i;

	SRegLoadValue("Diablo II", "PlayerPos", 0, (DWORD *)&sgbSendUpdates);
	for (i = 0; i < GAME_MAXGAMES; i++)
		hGameArray[i] = 0;
	InitializeCriticalSection(&sgtGameListLock);
	ClientsInitLists();
	D2NetServerSetUnusedHook((void (__fastcall *)(unsigned long,const char *,int))GameDropClient);
	SUnitProxyInit();
	return TRUE;
}

BOOL __cdecl GameListFree(void)
{
	ClientsTermLists();
	DeleteCriticalSection(&sgtGameListLock);
	SUnitProxyFreeVendors();
	sgwNextGameId = 1;
	sgptGameDataTbl = NULL;
	sgdwStartAct = 0;
	return TRUE;
}

#line 243
DWORD __fastcall GameFindById(WORD wGameId)
{
	DWORD dwGame;
	DWORD dwFound;

	dwFound = 0;
	FogEnterCriticalSection(&sgtGameListLock, __LINE__);
	dwGame = hGameArray[wGameId - 1];
	if (dwGame && dwGame != -1)
		dwFound = dwGame;
	LeaveCriticalSection(&sgtGameListLock);
	return dwFound;
}



DWORD __fastcall GameFindByName(const char *szName)
{
	GAME *ptGame;
	DWORD dwGame;
	int i;

	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		if (!SStrCmpI(ptGame->szGameName, szName, 2147483647))
		{
			GameUnlock(ptGame);
			return dwGame;
		}
		GameUnlock(ptGame);
	}
	return 0;
}

void __stdcall GameSetDataTable(GAMEDATATBL *ptGameDataTbl  , void *phGameList  )
{
#line 299
	D2ASSERT(ptGameDataTbl);
	sgptGameDataTbl = ptGameDataTbl;
#line 301
	D2ASSERT(phGameList);
}

void __stdcall GameSetEventCallbacks(EVENTCALLBACKTABLE *ptTable)
{
	if (ptTable)
	{
		ptEventCallbackTable = ptTable;
		sgfEventCallbacks = TRUE;
		D2ComSetSlotHook(ptTable->fpCommonHook);
	}
	else
	{
		ptEventCallbackTable = NULL;
		sgfEventCallbacks = FALSE;
	}
}


void GameEnterAct(GAME *ptGame, CLIENT *ptClient)
{
#line 403
	D2ASSERT(ptClient);
	LevelLoadAct(ptGame, ptClient->bAct);
	LevelSendActInit(ptGame, ptClient);
	ClientSetState(ptClient, 2);
	GameLog(6, "[SERVER]  SrvSendActInit:        Sent act init to client %d '%s' for game %d '%s'", ptClient->dwClientId, ptClient->szName, ptGame->wGameId, ptGame->szGameName);
}

DWORD __stdcall GameSetSeed(DWORD dwSeed)
{
	sgdwGameSeed = dwSeed;
	return dwSeed;
}

DWORD __cdecl GameGetFirstSeed(void)
{
	GAME *ptGame;
	DWORD dwSeed;

	ptGame = GameLockFirst();
	if (!ptGame)
		return 0;
	dwSeed = ptGame->dwSeed;
	GameUnlockFirst();
	return dwSeed;
}

void __fastcall GameSetUniqueName(GAME *ptGame, char *szName, DWORD dwUnused)
{
	char szNewName[16];
	int nGame;

	if (!GameNameInUse(szName))
	{
		SStrCopy(ptGame->szGameName, szName, 2147483647);
		return;
	}
	if (15 - strlen(szName) < 3)
		szName[11] = '\0';
	nGame = 0;
	sprintf(szNewName, "%s~%d", szName, nGame++);
	while (GameNameInUse(szNewName) && nGame < GAME_MAXNAMETRIES)
		sprintf(szNewName, "%s~%d", szName, nGame++);
#line 556
	D2ASSERT(nGame < 100);
	SStrCopy(ptGame->szGameName, szNewName, 2147483647);
}

BOOL __fastcall GameCheckCreatePacket(DWORD dwClientId, SRVPACKET *ptPacket)
{
	BYTE bClass;
	DWORD dwFlags;
	char *szGameName;
	char *szPlayer;
	char szInGame[16];

	bClass = ptPacket->tCreate.bClass;
	szGameName = ptPacket->tCreate.szGameName;
	szPlayer = ptPacket->tCreate.szPlrName;
	dwFlags = ptPacket->tCreate.dwFlags;
	if (ptEventCallbackTable && ptPacket->tCreate.bGameType)
		goto lFalse;
	if (!CCmdStringIsTerminated(szPlayer, 16))
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  CLIENTID:%d  ERROR: Invalid player name", dwClientId);
		GameLog(6, "[SERVER]  SrvVerifyCreateNewGame: *** Invalid player name for client %d '%s' ***", dwClientId, szPlayer);
		return FALSE;
	}
	if (ptPacket->tCreate.bLocale > 13)
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  CLIENTID:%d  ERROR: Invalid locale code", dwClientId);
		GameLog(6, "[SERVER]  SrvVerifyCreateNewGame: *** Invalid locale code for client %d '%s' ***", dwClientId, szPlayer);
		return FALSE;
	}
	if (!CCmdStringIsTerminated(szGameName, 16))
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  PLAYER:%s  ERROR: Invalid game name", szGameName);
		GameLog(6, "[SERVER]  SrvVerifyCreateNewGame: *** Invalid game name '%s' for client %d '%s' ***", szGameName, dwClientId, szPlayer);
		return FALSE;
	}
	if (!(dwFlags & 6))
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  PLAYER:%s  GAME:%s  FLAGS:%x  " "ERROR: Invalid Game Flags", szPlayer, szGameName, dwFlags);
		return FALSE;
	}
	if (!ClientsIdIsFree(dwClientId, szInGame))
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  PLAYER:%s  GAME:%s  ERROR: Client already in a game", szPlayer, szGameName);
		GameLog(6, "[SERVER]  SrvVerifyCreateNewGame: *** Client %d '%s' already in game '%s' ***", dwClientId, szPlayer, szInGame);
		return FALSE;
	}
	if (!ClientsNameIsFree(szPlayer, szInGame))
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  PLAYER:%s  GAME:%s  ERROR: Client already in a game", szPlayer, szGameName);
		GameLog(6, "[SERVER]  SrvVerifyCreateNewGame: *** Client %d '%s' already in game '%s' ***", dwClientId, szPlayer, szInGame);
lFalse:
		return FALSE;
	}
	if (bClass >= GAME_NUMCLASSES)
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  PLAYER:%s  GAME:%s  CLASS:%d  " "ERROR: Invalid player class", szPlayer, szGameName, bClass);
		GameLog(6, "[SERVER]  SrvVerifyCreateNewGame: *** Invalid player class %d for client %d '%s' ***", bClass, dwClientId, szPlayer);
		return FALSE;
	}
	return TRUE;
}

BOOL GameNameInUse(const char *szName)
{
	GAME *ptGame;
	int i;

	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		if (!hGameArray[i] || hGameArray[i] == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(hGameArray[i]);
		if (!ptGame)
			continue;
		if (SStrCmpI(szName, ptGame->szGameName, 16) == 0)
		{
			GameUnlock(ptGame);
			return TRUE;
		}
		GameUnlock(ptGame);
	}
	return FALSE;
}






#line 337
__inline void GameSetHandle(WORD wGameId, DWORD dwGame)
{
	FogEnterCriticalSection(&sgtGameListLock, __LINE__);
	if (hGameArray[wGameId - 1] == RESERVED_SLOT)
		hGameArray[wGameId - 1] = dwGame;
	else
	{
#line 345
		D2ASSERT(hGameArray[wGameId-1] == RESERVED_SLOT);
	}
	LeaveCriticalSection(&sgtGameListLock);
}

__inline void GameInitSeed(GAME *ptGame)
{
	LARGE_INTEGER tCounter;


	if (sgdwGameSeed == -1)
	{
		ptGame->dwSeedFixed = 0;
		QueryPerformanceCounter(&tCounter);
		SeedInit(&ptGame->tSeed);
		SeedSet(&ptGame->tSeed, SeedInvent(tCounter.LowPart));
		ptGame->dwSeed = SeedInvent(SeedStep(&ptGame->tSeed));
	}
	else
	{
		ptGame->dwSeedFixed = 1;
		ptGame->dwSeed = sgdwGameSeed;
		SeedInit(&ptGame->tSeed);
		SeedSet(&ptGame->tSeed, sgdwGameSeed);
	}
}


void __stdcall GameSetExportValue(DWORD dwValue)
{
	sgdwExportValueReset = 0;
	sgdwExportValue = dwValue;
}

static WORD GameNextId(void);
BOOL __stdcall GameCreate(char *szGameName, char *szField36, char *szField46, DWORD dwFlags, BYTE bField47, BYTE bField48, BYTE bField4a, WORD *pwGameId)
{
	GAME *ptGame;
	DWORD dwGame;
	WORD wGameId;
	int nLock;

	if (sgptGameDataTbl == NULL)
		return FALSE;
	wGameId = GameNextId();
	if (!wGameId)
	{
		GameLog(6, "[SERVER]  SrvCreateNewEmptyGame: *** Out of game slots! ***");
		return FALSE;
	}
	ptGame = sgptGameDataTbl->CreateLocked(&dwGame, &nLock);
	sgptGameDataTbl->ReleaseLock(nLock);
#line 722
	D2ASSERT(ptGame);
#line 725
	ptGame->_ptLock = (CRITICAL_SECTION *)D2ALLOCPOOL(NULL, sizeof(CRITICAL_SECTION));
	InitializeCriticalSection(ptGame->_ptLock);
	MemPoolSystemInit(&ptGame->pMemPool, szGameName, 32768, 4096);
	memset(ptGame->pUnitList[0], 0, sizeof(ptGame->pUnitList[0]));
	memset(ptGame->pUnitList[1], 0, sizeof(ptGame->pUnitList[1]));
	memset(ptGame->pUnitList[2], 0, sizeof(ptGame->pUnitList[2]));
	memset(ptGame->pUnitList[3], 0, sizeof(ptGame->pUnitList[3]));
	memset(ptGame->pUnitList[4], 0, sizeof(ptGame->pUnitList[4]));
	memset(ptGame->adwUniqueItems, 0, sizeof(ptGame->adwUniqueItems));
	ptGame->field_20 = 1;
	ptGame->wGameId = wGameId;
	GameSetUniqueName(ptGame, szGameName, 0);
	SStrCopy(ptGame->szField36, szField36, 16);
	SStrCopy(ptGame->szField46New, szField46, 32);
	ptGame->bField47 = bField47;
	ptGame->bField48 = bField48;
	ptGame->bField4a = bField4a;
	if (dwFlags & 1048576)
		ptGame->fExpansion = TRUE;
	else
		ptGame->fExpansion = FALSE;
	ptGame->wField50New = ptGame->fExpansion ? 101 : 2;
	if (dwFlags & 2097152)
		ptGame->fLadder = TRUE;
	else
		ptGame->fLadder = FALSE;
	ptGame->adwUnitIds[UNIT_PLAYER] = 0;
	ptGame->adwUnitIds[UNIT_MONSTER] = 0;
	ptGame->adwUnitIds[UNIT_OBJECT] = 0;
	ptGame->adwUnitIds[UNIT_MISSILE] = 0;
	ptGame->adwUnitIds[UNIT_ITEM] = 0;
	ptGame->adwUnitIds[UNIT_ROOMTILE] = 0;
	ptGame->bDifficultyLevel = (BYTE)((dwFlags >> 12) & 7);
	GameInitSeed(ptGame);
	EventListCreate(ptGame);
	ArenaNew(ptGame, 0, dwFlags, 0);
	ClientsInitGame(ptGame);
	PartySystemCreate(ptGame);
	MonsterRegionsInit(ptGame);
	ptGame->dwObjRegionSeed = ObjectRgnCreate(ptGame);
	SUnitProxyAlloc(ptGame);
	QuestsInit(ptGame);
	GameSetHandle(wGameId, dwGame);
	ptGame->dwMessageTick = AsyncDataGetTime();
	if (ptGame->dwMessageTick <= 1)
		ptGame->dwMessageTick = 2;
	TaskQueueGame(&ptGame->tTask, TASK_PROCESSGAME, dwGame);
	ptGame->dwRate = GetTickCount();
	*pwGameId = ptGame->wGameId;
	return TRUE;
}

#line 362
static WORD GameNextId(void)
{
	WORD wStart;
	WORD wGameId;

	FogEnterCriticalSection(&sgtGameListLock, __LINE__);
	wStart = sgwNextGameId;
	wGameId = sgwNextGameId++;
	if (sgwNextGameId > GAME_MAXGAMES)
		sgwNextGameId = 1;
	while (hGameArray[wGameId - 1])
	{
		wGameId = sgwNextGameId++;
		if (sgwNextGameId > GAME_MAXGAMES)
			sgwNextGameId = 1;
		if (wGameId == wStart)
		{
			LeaveCriticalSection(&sgtGameListLock);
			return 0;
		}
	}
	hGameArray[wGameId - 1] = RESERVED_SLOT;
	LeaveCriticalSection(&sgtGameListLock);
	return wGameId;
}


DWORD __stdcall GameReceiveData(DWORD dwClientId, BYTE *pbData, WORD wLength, WORD wTotal, DWORD dwResult, DWORD dwUnused6, DWORD *pdwField158, DWORD dwTokenResult)
{
	GAME *ptGame;
	CLIENT *ptClient;

	if (wTotal)
	{
		if (!ClientsAppendData(dwClientId, pbData, wLength, wTotal, dwResult == 0, 1, dwUnused6))
			return TRUE;
	}
	if (dwResult)
	{
#line 910
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	if (!wTotal)
	{
		ErrorManagerLog("Character size was zero");
#line 921
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	ptGame = GameLockByClient(dwClientId);
	if (!ptGame)
	{
		GameLog(6, "[SERVER]  SrvRecvDatabaseCharacter: *** Failed SrvLockGame for client %d ***", dwClientId);
		return FALSE;
	}
	ptClient = ClientsFindInGame(ptGame, dwClientId);
	if (!ptClient)
	{
		GameLog(6, "[SERVER]  SrvRecvDatabaseCharacter: *** Failed ClientGetFromId for client %d in game %d '%s' ***", dwClientId, ptGame->wGameId, ptGame->szGameName);
		GameUnlock(ptGame);
		return FALSE;
	}
	if (ptClient->dwTokenResult != dwTokenResult)
	{
		GameUnlock(ptGame);
#line 1005
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	ptClient->adwField158New[0] = pdwField158[0];
	ptClient->adwField158New[1] = pdwField158[1];
	GameUnlock(ptGame);
	SCmdSendCmd(ptClient, S2C_PING_CHALLENGE);
	GameLog(6, "[SERVER]  SrvRecvDatabaseCharacter: Sent ACTINITDONE for client %d '%s'", dwClientId, ptClient->szName);
	return wTotal;
}

void __fastcall GameReceivePing(DWORD dwClientId, DWORD dwTick, DWORD dwDelay)
{
	ClientsUpdatePing(dwClientId, dwTick, dwDelay);
}

void __fastcall GameCreateFromPacket(DWORD dwClientId, char *szGameName, BYTE bGameType, BYTE bClass, char *szPlrName, WORD wArena, DWORD dwFlags, BYTE bArenaType, BYTE bUnused1, BYTE bUnused2, BYTE bDifficulty, BYTE bLocale, DWORD dwUnused3, DWORD dwUnused4)
{
	GAME *ptGame;
	CLIENT *ptClient;
	DWORD dwGame;
	int nLock;
	WORD wGameId;

	if (sgptGameDataTbl == NULL)
		return;
	ptGame = sgptGameDataTbl->CreateLocked(&dwGame, &nLock);
	sgptGameDataTbl->ReleaseLock(nLock);
	if (ptGame == NULL)
		return;
#line 1085
	ptGame->_ptLock = (CRITICAL_SECTION *)D2ALLOCPOOL(NULL, sizeof(CRITICAL_SECTION));
	InitializeCriticalSection(ptGame->_ptLock);
	ptGame->pMemPool = NULL;
	memset(ptGame->pUnitList[0], 0, sizeof(ptGame->pUnitList[0]));
	memset(ptGame->pUnitList[1], 0, sizeof(ptGame->pUnitList[1]));
	memset(ptGame->pUnitList[2], 0, sizeof(ptGame->pUnitList[2]));
	memset(ptGame->pUnitList[3], 0, sizeof(ptGame->pUnitList[3]));
	memset(ptGame->pUnitList[4], 0, sizeof(ptGame->pUnitList[4]));
	memset(ptGame->adwUniqueItems, 0, sizeof(ptGame->adwUniqueItems));
	ptGame->field_20 = 1;
	ptGame->wGameId = GameNextId();
	GameSetUniqueName(ptGame, szGameName, dwClientId);
	ptGame->bGameType = bGameType;
	ptGame->adwUnitIds[UNIT_PLAYER] = 0;
	ptGame->adwUnitIds[UNIT_MONSTER] = 0;
	ptGame->adwUnitIds[UNIT_OBJECT] = 0;
	ptGame->adwUnitIds[UNIT_MISSILE] = 0;
	ptGame->adwUnitIds[UNIT_ITEM] = 0;
	ptGame->adwUnitIds[UNIT_ROOMTILE] = 0;
	ptGame->bDifficultyLevel = bDifficulty;
	ptGame->bField47 = bArenaType;
	if (dwFlags & 1048576)
		ptGame->fExpansion = TRUE;
	else
		ptGame->fExpansion = FALSE;
	ptGame->wField50New = ptGame->fExpansion ? 101 : 2;
	if (dwFlags & 2097152)
		ptGame->fLadder = TRUE;
	else
		ptGame->fLadder = FALSE;
	GameInitSeed(ptGame);
	EventListCreate(ptGame);
	ArenaNew(ptGame, wArena, dwFlags, bArenaType);
	ClientsInitGame(ptGame);
	ptClient = ClientsNew(ptGame, dwClientId, bClass, szPlrName, "", 0, bLocale, dwUnused3, dwUnused4);
	D2NetServerSetValue(dwClientId, dwGame);
	if (ptGame->bGameType == 1)
		ClientSetHost(ptClient);
	PartySystemCreate(ptGame);
	MonsterRegionsInit(ptGame);
	ptGame->dwObjRegionSeed = ObjectRgnCreate(ptGame);
	SUnitProxyAlloc(ptGame);
	QuestsInit(ptGame);
	wGameId = ptGame->wGameId;
	GameSetHandle(wGameId, dwGame);
	SCmdSendGameFlags(ptClient, S2C_SET_ENVIRONMENT_STATE, ptGame);
	SCmdSendCmd(ptClient, S2C_IGNORED_00);
	ClientSetState(ptClient, 1);
	GameLog(6, "[SERVER]  sSrvSendGameInit:      Sent game init to client %d '%s' for game %d '%s'", ptClient->dwClientId, ptClient->szName, ptGame->wGameId, ptGame->szGameName);
	ClientSetAct(ptClient, (BYTE)sgdwStartAct);
	ptGame->dwMessageTick = AsyncDataGetTime();
	if (ptGame->dwMessageTick <= 1)
		ptGame->dwMessageTick = 2;
	TaskQueueGame(&ptGame->tTask, TASK_PROCESSGAME, dwGame);

	if (ptEventCallbackTable && ptEventCallbackTable->fpGetDatabaseCharacter)
	{
#line 1203
		D2ASSERT(!"This is not supposed to happen!");
	}
	else
		SCmdSendCmd(ptClient, S2C_PING_CHALLENGE);
}

void __fastcall GameExchangePlayers(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hNewUnit;
	CLIENT *ptOther;
	UNIT *hUnit;
	void *pNode;
	DWORD dwItem;

	hNewUnit = ClientGetPlayerUnit(ptClient, FALSE);
#line 1266
	D2ASSERT(hNewUnit);
	for (ptOther = ptGame->ptClientList; ptOther; ptOther = ptOther->ptNextInGame)
	{
		if (ptOther == ptClient)
			continue;
		hUnit = ClientGetPlayerUnit(ptOther, FALSE);
		if (!hUnit)
			continue;
		SCmdSendPlayer(ptClient, hUnit, ptOther);
		SCmdSendPlayer(ptOther, hNewUnit, ptClient);
		if (!hUnit->ptInventory)
			continue;
		for (pNode = INVENTORYGetTrackedListHead(hUnit->ptInventory); pNode; pNode = INVENTORYNodeGetTrackedNext(pNode))
		{
			dwItem = (DWORD)INVENTORYNodeGetTrackedKey(pNode);
			if (dwItem != -1)
				SCmdSendCorpse(ptClient, UnitGetId(hUnit), dwItem, 1);
		}
	}
	SCmdSendPlayer(ptClient, hNewUnit, ptClient);
	ArenaSendTagsOnJoin(ptGame, ptClient);
}

void __fastcall GameSendRosterRemoveToAll(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hUnit;
	CLIENT *ptOther;

	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (!hUnit)
		return;
	for (ptOther = ptGame->ptClientList; ptOther; ptOther = ptOther->ptNextInGame)
		if (ptOther->dwState == 4)
			SCmdSendRosterRemove(ptOther, UnitGetId(hUnit));
}

BOOL __fastcall GameValidateJoinAct(DWORD dwClientId)
{
	if (!ClientsIsInState(dwClientId, STATE_FREEZE))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINACT>  CLIENT:%d  ERROR: Invalid state to join act.", dwClientId);
		GameLog(6, "[SERVER]  SrvVerifyJoinAct:      *** Client %d in invalid state ***", dwClientId);
		return FALSE;
	}
	return TRUE;
}

void __stdcall GameDropClient(DWORD dwClientId, const char *pszFile, int nLine)
{
	GAME *ptGame;

	ptGame = GameLockByClient(dwClientId);
	if (ptGame)
	{
		if (ClientsIsInGame(ptGame, dwClientId))
			ClientsRemove(ptGame, dwClientId, TRUE);
		GameUnlock(ptGame);
	}
	D2NetServerHackList(dwClientId, pszFile, nLine);
}

void __fastcall GameRemoveClient(GAME *ptGame, DWORD dwClientId, const char *pszFile, int nLine)
{
	if (ptGame && ClientsIsInGame(ptGame, dwClientId))
		ClientsRemove(ptGame, dwClientId, TRUE);
	D2NetServerHackList(dwClientId, pszFile, nLine);
}

void __fastcall GameOnJoinAct(DWORD dwClientId)
{
	GAME *ptGame;
	CLIENT *ptClient;
	int nError;

	ptGame = GameLockByClient(dwClientId);
	if (!ptGame)
		return;
	ptClient = ClientsFindInGame(ptGame, dwClientId);
	nError = ClientLoadCharacter(ptClient, ptGame, 1, 0, 0, 0);
	if (nError)
	{
		SCmdSendJoinError(dwClientId, nError);
		ClientsRemove(ptGame, dwClientId, TRUE);
#line 1434
		D2NetServerHackList(dwClientId, D2_THIS_FILE, __LINE__);
		GameUnlock(ptGame);
		return;
	}
	GameEnterAct(ptGame, ptClient);
	ClientPlacePlayer(ptClient, ClientGetPlayerUnit(ptClient, TRUE), ptGame, NULL, 0, 0);
	ClientSetState(ptClient, 3);
	GameUnlock(ptGame);
}

static __inline BOOL GameIsValidPlayerName(const char *psz)
{
	int nLength;
	BOOL bSeparator;

	bSeparator = FALSE;
	nLength = 0;
	while (nLength < 16)
	{
		switch (*psz++)
		{
		case '\0':
			return nLength != 0;
		case '\'':
		case '-':
		case '_':
			if (bSeparator || !nLength || !*psz)
				return FALSE;
			bSeparator = TRUE;
		case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G': case 'H': case 'I': case 'J':
		case 'K': case 'L': case 'M': case 'N': case 'O': case 'P': case 'Q': case 'R': case 'S': case 'T':
		case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z':
		case 'a': case 'b': case 'c': case 'd': case 'e': case 'f': case 'g': case 'h': case 'i': case 'j':
		case 'k': case 'l': case 'm': case 'n': case 'o': case 'p': case 'q': case 'r': case 's': case 't':
		case 'u': case 'v': case 'w': case 'x': case 'y': case 'z':
			break;
		default:
			return FALSE;
		}
		nLength++;
	}
	return FALSE;
}

BOOL __fastcall GameJoin(DWORD dwClientId, WORD wGameId, BYTE bClass, char *szCharName, DWORD dwToken, char *szName, DWORD *pdwResult, BYTE bLocale, DWORD *pdwArg1, DWORD *pdwArg2)
{
	char *szPlayer;
	char szInGame[16];

	szPlayer = szCharName;
	if (!CCmdStringIsTerminated(szPlayer, 16))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  CLIENT:%d  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Player Name", dwClientId, wGameId, dwToken);
		GameLog(6, "[SERVER]  SrvVerifyJoinGame:     *** Invalid player name for client %d '%s' ***", dwClientId, szPlayer);
		return FALSE;
	}
	if (bLocale >= 13)
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  CLIENT:%d  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Locale Enum", dwClientId, wGameId, dwToken);
		GameLog(6, "[SERVER]  SrvVerifyJoinGame:     *** Invalid locale enum for client %d '%s' ***", dwClientId, szPlayer);
		return FALSE;
	}
	if (!ClientsIdIsFree(dwClientId, szInGame))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Already in a Game", szName, szPlayer, wGameId, dwToken);
		GameLog(6, "[SERVER]  SrvVerifyJoinGame:     *** Client %d '%s' already in game '%s' ***", dwClientId, szPlayer, szInGame);
		return FALSE;
	}
	if (!ClientsNameIsFree(szPlayer, szInGame))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Already in a Game", szName, szPlayer, wGameId, dwToken);
		GameLog(6, "[SERVER]  SrvVerifyJoinGame:     *** Client %d '%s' already in game '%s' ***", dwClientId, szPlayer, szInGame);
		return FALSE;
	}
	if (!GameFindById(wGameId))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Game ID", szName, szPlayer, wGameId, dwToken);
		GameLog(6, "[SERVER]  SrvVerifyJoinGame:     *** Invalid gameId %d given to client %d '%s' ***", wGameId, dwClientId, szPlayer);
		return FALSE;
	}
	if (bClass >= GAME_NUMCLASSES)
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Player Class", szName, szPlayer, wGameId, dwToken);
		GameLog(6, "[SERVER]  SrvVerifyJoinGame:     *** Invalid player class %d for client %d '%s' ***", bClass, dwClientId, szPlayer);
		return FALSE;
	}
	if (!GameIsValidPlayerName(szCharName))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Player Name", szName, szCharName, wGameId, dwToken);
		GameLog(6, "[SERVER]  SrvVerifyJoinGame:     *** Invalid player name for client %d '%s' ***", dwClientId, szPlayer);
		return FALSE;
	}
	if (!(ptEventCallbackTable))
		return TRUE;
#line 1630
	D2ASSERTCODE(ptEventCallbackTable->fpFindPlayerToken);
	if (!((BOOL (__fastcall *)(char *, DWORD, int, char *, DWORD *, DWORD *, DWORD *))ptEventCallbackTable->fpFindPlayerToken)(szCharName, dwToken, wGameId, szName, pdwResult, pdwArg1, pdwArg2))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Token", szName, szCharName, wGameId, dwToken);
		GameLog(6, "[SERVER]  SrvVerifyJoinGame:     *** Invalid player token %d for client %d '%s' ***", dwToken, dwClientId, szPlayer);
		return FALSE;

	}
	return TRUE;
}

void __fastcall GameJoinDone(DWORD dwClientId, WORD wGameId, BYTE bClass, char *szCharName, char *szName, DWORD dwResult, BYTE bLocale, DWORD dwArg1, DWORD dwArg2)
{
	GAME *ptGame;
	CLIENT *ptClient;
	DWORD dwGame;

	if (sgptGameDataTbl == NULL)
		return;
	dwGame = GameFindById(wGameId);
	if (!dwGame)
	{
		GameLog(6, "[SERVER]  SrvJoinGame:           *** Game %d does not exist (client %d '%s') ***", wGameId, dwClientId, szCharName);
		return;
	}
	ptGame = GameLockByHandle(dwGame);
	if (!ptGame)
	{
		GameLog(6, "[SERVER]  SrvJoinGame:           *** Failed to lock game %d (client %d '%s') ***", wGameId, dwClientId, szCharName);
		return;
	}
	D2NetServerSetValue(dwClientId, dwGame);
	ptClient = ClientsNew(ptGame, dwClientId, bClass, szCharName, szName, dwResult, bLocale, dwArg1, dwArg2);
	if (!ptClient)
	{

		if (ptEventCallbackTable && ptEventCallbackTable->fpUnlockDatabaseCharacter)
		{
			GameLog(6, "[SERVER]  SrvJoinGame:           *** Unable to add client %d '%s' to game %d (unlocking character)", dwClientId, szCharName, wGameId);
#line 1702
			D2ASSERTCODE(ptEventCallbackTable->fpUnlockDatabaseCharacter);
			((PFNUNLOCKDATABASECHARACTER)ptEventCallbackTable->fpUnlockDatabaseCharacter)(&ptGame->dwDatabase, szCharName, szName);
		}
		GameUnlock(ptGame);
		GameEndClient(dwClientId);
		return;
	}
	SCmdSendGameFlags(ptClient, S2C_SET_ENVIRONMENT_STATE, ptGame);
	SCmdSendCmd(ptClient, S2C_IGNORED_00);
	ClientSetState(ptClient, 1);
	GameLog(6, "[SERVER]  sSrvSendGameInit:      Sent game init to client %d '%s' for game %d '%s'", ptClient->dwClientId, ptClient->szName, ptGame->wGameId, ptGame->szGameName);
	ptClient->bAct = (BYTE)sgdwStartAct;
	GameLog(6, "[SERVER]  SrvJoinGame:           client %d '%s' joined game %d '%s'", dwClientId, szCharName, wGameId, ptGame->szGameName);
	GameUnlock(ptGame);
	if (ptEventCallbackTable && ptEventCallbackTable->fpGetDatabaseCharacter)
	{
#line 1732
		D2ASSERTCODE(ptEventCallbackTable->fpGetDatabaseCharacter);
		((PFNGETDATABASECHARACTER)ptEventCallbackTable->fpGetDatabaseCharacter)(&ptClient->dwDatabase, szCharName, dwClientId, szName);
		ClientSetDataRequested(ptClient);
	}
	else
		SCmdSendCmd(ptClient, S2C_PING_CHALLENGE);
}

void __fastcall GameFree(DWORD dwGame, GAME *ptGame)
{
	CRITICAL_SECTION *ptLock;
	int i;

	if (ptGame)
		GameLog(6, "[SERVER]  SrvFreeGame:           freeing game %d '%s'", ptGame->wGameId, ptGame->szGameName);
#line 1757
	FogEnterCriticalSection(&sgtGameListLock, __LINE__);
	for (i = 0; i < GAME_MAXGAMES; i++)
		if (hGameArray[i] == dwGame)
			hGameArray[i] = 0;
	LeaveCriticalSection(&sgtGameListLock);
	MonsterRegionsFree(ptGame->pMemPool, ptGame->aptMonRegions);
	ObjectRgnFree(ptGame);
	QuestsFree(ptGame);
	SUnitProxyFree(ptGame);
	ClientsFreeAll(ptGame);
	LevelFreeGameUnits(ptGame);
	SUnitInactiveFreeAll(ptGame);
	EventListFree(ptGame);
	PartySystemFree(ptGame);
	ArenaFree(ptGame);
	for (i = 0; i < NUM_ACTS; i++)
	{
		if (ptGame->ptAct[i])
		{
			DungeonFreeAct(ptGame->ptAct[i]);
			ptGame->ptAct[i] = NULL;
		}
	}
	if (ptGame->pMemPool)
		MemPoolSystemDestroy(ptGame->pMemPool);
	LeaveCriticalSection(ptGame->_ptLock);
	ptLock = ptGame->_ptLock;
	ptGame->_ptLock = NULL;
	DeleteCriticalSection(ptLock);
#line 1960
	D2FREEPOOL(NULL, ptLock);
}

BOOL __fastcall GameValidateEndGame(DWORD dwClientId)
{
	if (!ClientsIsInState(dwClientId, STATE_RESISTCOLD))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_ENDGAME>  CLTID:%d  REASON:Tried to end game they weren't in.", dwClientId);
		GameLog(6, "[SERVER]  SrvVerifyEndGame:      *** Client %d not in a game? ***", dwClientId);
		return FALSE;
	}
	return TRUE;
}


void __fastcall GameSaveClientAndReport(CLIENT *ptLeaving, GAME *ptGame)
{
	CLIENT *ptClient;
	CLIENT *ptNext;
	UNIT *hUnit;
	void **ppfnReport;

	if (!ptLeaving)
		return;
	hUnit = ClientGetPlayerUnit(ptLeaving, FALSE);
	if (!hUnit)
		return;
	if (!PlrSaveCharacter(ptGame, hUnit, ClientGetName(ptLeaving), TRUE))
		return;
	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		hUnit = ClientGetPlayerUnit(ptClient, FALSE);
		if (!hUnit)
			continue;
		if (ptClient != ptLeaving)
			PlrSaveCharacter(ptGame, hUnit, ClientGetName(ptClient), FALSE);
		if (!ptEventCallbackTable)
			continue;
		ppfnReport = &ptEventCallbackTable->pfnReportPlayer;
		if (!*ppfnReport)
			continue;
		((PFNCALLBACK28)*ppfnReport)(ClientGetName(ptClient), UnitGetClass(hUnit), StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0), (DWORD)StatsUnitGetBaseValue(hUnit, STATS_EXPERIENCE, 0), ClientGetFlags(ptClient), ptClient->adwField158New);
	}
}


void GameReportPlayers(GAME *ptGame);
void GameReportPlayers(GAME *ptGame)
{
	CLIENT *ptClient;
	CLIENT *ptNext;
	UNIT *hUnit;

	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		hUnit = ClientGetPlayerUnit(ptClient, FALSE);
		if (!hUnit)
			continue;
		PlrSaveCharacter(ptGame, hUnit, ClientGetName(ptClient), FALSE);
		if (!ptEventCallbackTable)
			continue;
		if (!ptEventCallbackTable->pfnReportPlayer)
			continue;
		((PFNCALLBACK28)ptEventCallbackTable->pfnReportPlayer)(ClientGetName(ptClient), UnitGetClass(hUnit), StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0), (DWORD)StatsUnitGetBaseValue(hUnit, STATS_EXPERIENCE, 0), ClientGetFlags(ptClient), ptClient->adwField158New);
	}
}

void __fastcall GameLeaveClient(GAME *ptGame, CLIENT *ptClient, DWORD bReason)
{
	DWORD dwClientId;
	GAMEPLAYERMSG tMsg;

	if (ptClient == NULL)
		return;
	dwClientId = ClientGetId(ptClient);
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bEvent = bReason;
	tMsg.bColor = 4;
	tMsg.dwArg = 0;
	ClientGetAccount(ptClient, tMsg.szAccount);
	tMsg.szAccount[15] = '\0';
	SStrCopy((char *)tMsg.bPlayerName, ClientGetName(ptClient), 16);
	PlrMsgSendSystemMsgAll(ptGame, &tMsg);
	GameLog(6, "[SERVER]  SrvDisconnectClient:   disconnect client %d '%s' from game %d '%s'", dwClientId, (char *)tMsg.bPlayerName, ptGame->wGameId, ptGame->szGameName);
	ClientsRemove(ptGame, ClientGetId(ptClient), TRUE);
	SCmdSendSysGameEnd(dwClientId);
	D2NetServerClose(dwClientId);
}

void __fastcall GameOnDisconnect(DWORD dwClientId, DWORD bReason)
{
	GAME *ptGame;
	CLIENT *ptClient;

	if (!dwClientId)
		return;
	ptGame = GameLockByClient(dwClientId);
	if (ptGame)
	{
		ptClient = ClientsFindInGame(ptGame, dwClientId);
		GameLeaveClient(ptGame, ptClient, bReason);
		GameUnlock(ptGame);
	}
	else
		GameLog(6, "[SERVER]  SrvDisconnectClientById: *** failed to disconnect client %d ***", dwClientId);
}


BOOL __stdcall GameDisconnectByName(const char *szName, DWORD bReason)
{
	DWORD dwClientId;

	dwClientId = ClientsGetIdByName(szName);
	if (!dwClientId)
		return FALSE;
	GameOnDisconnect(dwClientId, bReason);
	return TRUE;
}

void __stdcall GameKickClient(DWORD dwClientId)
{
	GAME *ptGame;
	CLIENT *ptClient;
	GAMEPLAYERMSG tMsg;

	if (!dwClientId)
		return;
	ptGame = GameLockByClient(dwClientId);
	if (!ptGame)
		return;
	ptClient = ClientsFindInGame(ptGame, dwClientId);
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bEvent = 0;
	tMsg.bColor = 4;
	tMsg.dwArg = 0;
	tMsg.szAccount[0] = '\0';
	SStrCopy((char *)tMsg.bPlayerName, ClientGetName(ptClient), 16);
	PlrMsgSendSystemMsgAll(ptGame, &tMsg);
	ClientsRemove(ptGame, ClientGetId(ptClient), TRUE);
	GameUnlock(ptGame);
}

static void GameFlushClientData(GAME *ptGame, CLIENT *ptClient)
{
	if (ptGame->bGameType == 1 || ptGame->bGameType == 2)
		while (ClientTestDataSending(ptClient))
			GameSendClientData(ptGame, ptClient);
}

void __fastcall GameFlushClients(GAME *ptGame)
{
	CLIENT *ptClient;
	CLIENT *ptNext;
	UNIT *hUnit;

	if (ptGame->bGameType != 1 && ptGame->bGameType != 2)
		return;
	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		hUnit = ClientGetPlayerUnit(ptClient, FALSE);
		if (!hUnit)
			continue;
		PlrSaveCharacter(ptGame, hUnit, ClientGetName(ptClient), FALSE);
		GameFlushClientData(ptGame, ptClient);
	}
}

static void __fastcall GameSendClientData(GAME *ptGame, CLIENT *ptClient)
{
	GAMEDATAPIECE *ptPiece;
	BYTE *pbFrom;
	BYTE *pbTo;
	int nLength;
	int i;

	if (!ClientTestDataSending(ptClient))
		return;
	if (ptClient->dwSendDelay)
	{
		ptClient->dwSendDelay--;
		return;
	}
	ptClient->dwSendDelay = 5;
	if (!ptClient->pbBuffer)
		return;
	pbFrom = ptClient->pbBuffer + ptClient->dwBufferSent;
	nLength = ptClient->nOpenSize - ptClient->dwBufferSent;
	if (nLength >= 255)
		nLength = 255;
#line 2002
	ptPiece = (GAMEDATAPIECE *)D2ALLOCPOOL(ptClient->ptGame->pMemPool, sizeof(GAMEDATAPIECE));
	ptPiece->bCmd = 178;
	ptPiece->bLength = (BYTE)nLength;
	if (!ptClient->dwBufferSent)
		ptPiece->bFirst = 1;
	else
		ptPiece->bFirst = 0;
	ptPiece->dwTotal = ptClient->nOpenSize;
	pbTo = ptPiece->abData;
	for (i = 0; i < nLength; i++)
		*pbTo++ = *pbFrom++;
	if (D2NetServerSend(0, ptClient->dwClientId, (const BYTE *)ptPiece, nLength + 7))
	{
		ptClient->dwBufferSent += nLength;
		if (ptClient->dwBufferSent == (DWORD)ptClient->nOpenSize)
			ClientFreeBuffer(ptClient);
		ptClient->nSendErrors = 0;
	}
	else
		ptClient->nSendErrors++;
#line 2040
	D2FREEPOOL(ptClient->ptGame->pMemPool, ptPiece);
	if (ptClient->nSendErrors >= 3)
	{
		ClientFreeBuffer(ptClient);
		GameLeaveClient(ptGame, ptClient, 0);
	}
}

void __fastcall GameOnEndGame(DWORD dwClientId, BOOL bNotify)
{
	GAME *ptGame;
	CLIENT *ptClient;
	DWORD dwAll;
	GAMEPLAYERMSG tMsg;

	ptGame = GameLockByClient(dwClientId);
	if (!ptGame)
	{
		GameLog(6, "[SERVER]  SrvEndGame: Client %d was not in any game", dwClientId);
		return;
	}
	ptClient = ClientsFindInGame(ptGame, dwClientId);
	dwAll = ClientIsHost(ptClient);
	if (dwAll || ptGame->bGameType)
		GameReportPlayers(ptGame);
	while (ptClient)
	{
		SCmdSendCmd(ptClient, S2C_ACT_LEAVE);
		GameFlushClientData(ptGame, ptClient);
		SCmdSendCmd(ptClient, S2C_UI_STATE_GATE);
		SCmdSendSysGameEnd(dwClientId);
		GameSendClientUpdates(ptGame, ptClient, FALSE, 0);
		memset(&tMsg, 0, sizeof(tMsg));
		tMsg.bCmd = S2C_ROSTER_EVENT;
		tMsg.bEvent = 3;
		tMsg.bColor = 4;
		tMsg.dwArg = 0;
		ClientGetAccount(ptClient, tMsg.szAccount);
		tMsg.szAccount[15] = '\0';
		SStrCopy((char *)tMsg.bPlayerName, ClientGetName(ptClient), 16);
		ClientsRemove(ptGame, dwClientId, !dwAll);
		if (bNotify)
			PlrMsgSendSystemMsgAll(ptGame, &tMsg);
		GameLog(6, "[SERVER]  SrvEndGame: Disconnect %d '%s' from game %d '%s'", dwClientId, (char *)tMsg.bPlayerName, ptGame->wGameId, ptGame->szGameName);
		if (dwAll)
		{
			ptClient = ClientsGetFirst(ptGame);
			if (ptClient)
				dwClientId = ClientGetId(ptClient);
		}
		else
			ptClient = NULL;
	}
	GameUnlock(ptGame);
	if (ptGame->bGameType == 1 || ptGame->bGameType == 2)
		Sleep(100);
	D2NetServerClose(dwClientId);
}

void __fastcall GameDropHost(GAME *ptsGame, CLIENT *ptClient)
{
	CLIENT *ptFound;

	ptFound = NULL;
	GameForEachClient(ptsGame, (void (__fastcall *)(CLIENT *, void *))GameFindHostClient, &ptFound);
	if (ptFound)
	{
		GameOnEndGame(ClientGetId(ptFound), 0);
		return;
	}
	if (!ptClient)
	{
		ptFound = NULL;
		GameForEachClient(ptsGame, (void (__fastcall *)(CLIENT *, void *))GameFindFirstClient, &ptFound);
		if (ptFound)
			GameOnEndGame(ClientGetId(ptFound), 0);
		return;
	}
	GameOnEndGame(ClientGetId(ptClient), 0);
}

void __fastcall GameFindHostClient(CLIENT *ptClient, CLIENT **pptFound)
{
	if (ClientIsHost(ptClient))
		*pptFound = ptClient;
}

void __fastcall GameFindFirstClient(CLIENT *ptClient, CLIENT **pptFound)
{
	if (!*pptFound)
		*pptFound = ptClient;
}

void GameEndClient(DWORD dwClientId)
{
	SCmdSendSysGameEnd(dwClientId);
	D2NetServerClose(dwClientId);
}

BOOL __fastcall GameValidateDisconnect(DWORD dwClientId)
{
	char szName[16];

	if (!ClientsIdIsFree(dwClientId, szName))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_DISCONNECT>  CLTID:%d  REASON:Not in game", dwClientId);
		return FALSE;
	}
	return TRUE;
}

#pragma pack(push, 1)
struct WATCHDOGMSG
{
	DWORD		hSocket;
	BYTE		bCmd;
	BYTE		bType;
};

struct WATCHERINFOMSG
{
	BYTE		bType;
	DWORD		adwStats[10];
	char		szDescription[128];
	DWORD		adwCounts[6];
	DWORD		adwField0C0New[8];
	DWORD		dwField0E0New;
	DWORD		adwField0BCNew[4];
	WORD		wField0CCNew;
	BYTE		abField0CENew[20];
	DWORD		adwField10BNew[4];
	BYTE		abUnused[74];
};
#pragma pack(pop)

void __fastcall GameWatchdogMessage(WATCHDOGMSG *ptMsg, int nLength)
{
	DWORD hSocket;
	BYTE abReply[16];
	char szAddress[16];
	WATCHERINFOMSG tPacket;
	WATCHERINFO tInfo;
	int nSize;

	if (!ptEventCallbackTable)
		return;
	hSocket = ptMsg->hSocket;
	switch (ptMsg->bType)
	{
	case 250:
		D2NetServerGetAddress(hSocket, szAddress, sizeof(szAddress));
		InterlockedIncrement(&sglWatchdogConnections);
		abReply[0] = 250;
		D2NetServerSend(2, hSocket, abReply, sizeof(abReply));
		return;
	case 251:
		D2NetServerGetAddress(hSocket, szAddress, sizeof(szAddress));
		abReply[0] = 251;
		D2NetServerSend(2, hSocket, abReply, sizeof(abReply));
		D2NetServerClose(hSocket);
		InterlockedDecrement(&sglWatchdogConnections);
		return;
	case 252:
		D2NetServerGetAddress(hSocket, szAddress, sizeof(szAddress));
		abReply[0] = 252;
		D2NetServerSend(2, hSocket, abReply, sizeof(abReply));
		return;
	case 1:
	case 253:
		if (!ptEventCallbackTable->pfnGetWatcherInfo || !ptEventCallbackTable->fpServerLogMessage)
			return;
		ptEventCallbackTable->pfnGetWatcherInfo(&tInfo);
		tPacket.bType = ptMsg->bType;
		tPacket.adwStats[0] = tInfo.adwStats[0];
		tPacket.adwStats[1] = tInfo.adwStats[1];
		tPacket.adwStats[2] = tInfo.adwStats[2];
		tPacket.adwStats[3] = tInfo.adwStats[3];
		tPacket.adwStats[4] = tInfo.adwStats[4];
		tPacket.adwStats[5] = tInfo.adwStats[5];
		tPacket.adwStats[6] = tInfo.adwStats[6];
		tPacket.adwStats[7] = tInfo.adwStats[7];
		tPacket.adwStats[8] = tInfo.adwStats[8];
		tPacket.adwStats[9] = tInfo.adwStats[9];
		SStrCopy(tPacket.szDescription, tInfo.szDescription, sizeof(tPacket.szDescription));
		tPacket.adwCounts[0] = tInfo.adwCounts[0];
		tPacket.adwField10BNew[0] = tInfo.adwCounts[1];
		tPacket.adwField10BNew[1] = tInfo.adwCounts[2];
		tPacket.adwField10BNew[2] = tInfo.adwCounts[4] - sglWatchdogConnections;
		tPacket.adwField10BNew[3] = tInfo.adwCounts[5];
		tPacket.adwCounts[1] = tInfo.adwCounts[1] + tInfo.adwCounts[2];
		tPacket.adwCounts[2] = tInfo.adwCounts[3];
		tPacket.adwCounts[3] = tInfo.adwCounts[5] + tPacket.adwField10BNew[2];
		tPacket.adwCounts[4] = tInfo.adwCounts[6];
		tPacket.adwCounts[5] = tInfo.dwCount5;
		memcpy(tPacket.adwField0C0New, tInfo.adwField0C0New, sizeof(tPacket.adwField0C0New));
		tPacket.dwField0E0New = tInfo.dwField0E0New;
		tPacket.adwField0BCNew[0] = tInfo.dwInfo0BC;
		tPacket.adwField0BCNew[1] = tInfo.dwInfo0C0;
		tPacket.adwField0BCNew[2] = tInfo.dwInfo0C4;
		tPacket.adwField0BCNew[3] = tInfo.dwInfo0C8;
		tPacket.wField0CCNew = tInfo.wInfo0CC;
		memcpy(tPacket.abField0CENew, tInfo.abInfo0CE, sizeof(tPacket.abField0CENew));
		memset(tPacket.abUnused, 0, sizeof(tPacket.abUnused));
		switch (tPacket.bType)
		{
		case 1:
			nSize = sizeof(tPacket);
			break;
		default:
			nSize = 189;
			break;
		}
		D2NetServerSend(2, hSocket, (const BYTE *)&tPacket, nSize);
		return;
	}
}


void __stdcall GameProcessMessages(void)
{
	BYTE abMessage[512];
	int nLength;

	while (1)
	{
		nLength = D2NetServerReceiveSystemMessage(abMessage, sizeof(abMessage));
		if (nLength == -1)
			break;
		ProcessCltSysMessage((SRVMSG *)abMessage, nLength);
	}
	while (1)
	{
		nLength = D2NetServerReceiveClientCommand(abMessage, sizeof(abMessage));
		if (nLength == -1)
			break;
		ProcessClientMessage((SRVMSG *)abMessage, nLength);
	}
	while (1)
	{
		nLength = D2NetServerReceiveOtherMessage(abMessage, sizeof(abMessage));
		if (nLength == -1)
			break;
		GameWatchdogMessage((WATCHDOGMSG *)abMessage, nLength);
	}
}


__inline void GamePopulateRoom(GAME *ptGame, GAMEROOM *hRoom)
{
	SUnitSpawnRoomPresets(ptGame, hRoom);
	SUnitInactiveRestoreRoom(ptGame, hRoom);
	ObjectPopulateRoom(ptGame, hRoom);
	MonsterPopulateRoom(ptGame, hRoom);
}

void __fastcall GameRespawnRoom(GAME *ptGame, GAMEROOM *hRoom)
{
	MonsterSpawnCritter(ptGame, hRoom);
	if (!(hRoom->dwFlags & 1))
	{
		GamePopulateRoom(ptGame, hRoom);
		hRoom->dwFlags |= 1;
		DungeonRoomSetPopulated(hRoom, 1);
		return;
	}
	if (!DungeonRoomTestPopulated(hRoom))
	{
		SUnitInactiveRestoreRoom(ptGame, hRoom);
		DungeonRoomSetPopulated(hRoom, 1);
	}
}




void __fastcall GameUpdateEnvironment(GAME *ptGame)
{
	SCMDENVPACKET tPacket;
	CLIENT *ptClient;
	UNIT *hUnit;
	int nCycle;
	int nAngle;
	BOOL fAlt;
	int i;

	for (i = 0; i < NUM_ACTS; i++)
	{
		if (!ptGame->ptAct[i] || !EnvTickCycle(ptGame->ptAct[i], i))
			continue;
		EnvGetState(ptGame->ptAct[i], &nCycle, &nAngle, &fAlt);
		tPacket.bCmd = S2C_ROOM_OP;
		tPacket.dwCycle = nCycle;
		tPacket.dwAngle = nAngle;
		tPacket.bAlt = (BYTE)fAlt;
		for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptClient->ptNextInGame)
		{
			hUnit = ClientGetPlayerUnit(ptClient, FALSE);
			if (!hUnit)
				continue;
			ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
			if (ptClient->dwState == 4 && ptClient->bAct == i)
				SCmdSendEnv(ptClient, &tPacket);
		}
	}
}


extern void GameInitNewRooms(GAME *ptGame);
static __inline void GameInitNewRooms(GAME *ptGame)
{
	GAMEROOM *hRoom;
	int i;

	for (i = 0; i < NUM_ACTS; i++)
	{
		if (!ptGame->ptAct[i] || !ptGame->ptAct[i]->dwRoomsAdded)
		{
			continue;
		}
		for (hRoom = DungeonActGetFirstRoom(ptGame->ptAct[i]); hRoom; hRoom = hRoom->ptActNext)
		{
			GameRespawnRoom(ptGame, hRoom);
		}
		ptGame->ptAct[i]->dwRoomsAdded = 0;
	}
}

static __inline void GameRemoveExpiredItems(GAME *ptGame)
{
	int i;

	for (i = 0; i < NUM_ACTS; i++)
	{
		ITEMSRemoveExpired(ptGame, i);
		SUnitInactiveRemoveExpired(ptGame, i);
	}
}

void __fastcall GameUpdate(GAME *ptGame)
{
	int i;

	GameCountFrame(ptGame);
	GameInitNewRooms(ptGame);
	EventListRun(ptGame);
	GameUpdateClients(ptGame);
	LevelUpdateChangedUnits(ptGame);
	LevelFreeRoomNodes(ptGame);
	if (!(ptGame->nFrame % 20))
		QuestsUpdateTimers(ptGame);
	if (!(ptGame->nFrame % 12))
		GameReleaseRooms(ptGame);
	if (!(ptGame->nFrame % 11))
	{
		for (i = 0; i < NUM_ACTS; i++)
			if (ptGame->ptAct[i])
				DungeonActFreeIdleLevels(ptGame->ptAct[i]);
	}
	if (!(ptGame->nFrame % 1500))
		GameRemoveExpiredItems(ptGame);
}

static void __fastcall GameUpdateClients(GAME *ptGame)
{
	CLIENT *ptClient;
	CLIENT *ptNext;
	UNIT *hUnit;
	BOOL bReport;
	BOOL bDropped;
	GAMEPLAYERMSG tMsg;
	char szAccount[256];

	bReport = FALSE;
	bDropped = FALSE;
	if (!(ptGame->nFrame % 8192))
	{
		bReport = TRUE;
	}
	if (!ArenaTestRequiredFlag(ptGame))
	{
#line 2944
		D2FATAL("This should never happen! [sUpdateClients]");
	}
	GameCheckHeartbeats(ptGame, &bDropped);
	if (bReport && !bDropped)
	{
		GameReportPlayers(ptGame);
	}
	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		switch (ptClient->dwState)
		{
		case 3:
			ClientUpdateRoom(ptGame, ptClient);
			if (!DungeonRoomNearAllFlagged(ptClient->hRoom))
			{
				break;
			}
			if (!ClientGetPlayerUnit(ptClient, FALSE))
			{
				break;
			}
			SCmdSendCmd(ptClient, S2C_ACT_ENTER);
			ClientSetState(ptClient, 4);
			{
				UNIT *hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
				if (hPlayer)
				{
					ITEMSModeCheckEquipment(ptGame, hPlayer, FALSE, TRUE);
				}
			}
			GameExchangePlayers(ptGame, ptClient);
			PlayerListAddPlayer(ptGame, ClientGetPlayerUnit(ptClient, TRUE));
			if (ptEventCallbackTable)
			{
				hUnit = ClientGetPlayerUnit(ptClient, FALSE);
				if (hUnit)
				{
					if (ptEventCallbackTable->fpEnterGame)
						((PFNENTERGAME)ptEventCallbackTable->fpEnterGame)(ptGame->wGameId, ptClient->szName, UnitGetClass(hUnit), StatsUnitGetValue(hUnit, STATS_LEVEL, 0), ptClient->wFlags);
				}
			}

			memset(&tMsg, 0, sizeof(tMsg));
			tMsg.bCmd = S2C_ROSTER_EVENT;
			tMsg.bEvent = 2;
			tMsg.bColor = 4;
			tMsg.dwArg = 0;
			tMsg.szAccount[0] = '\0';
			ClientGetAccount(ptClient, szAccount);
			if (strlen(szAccount))
			{
				SStrCopy(tMsg.szAccount, szAccount, 16);
				tMsg.szAccount[15] = '\0';
			}
			SStrCopy((char *)tMsg.bPlayerName, ptClient->szName, 16);
			PlrMsgSendSystemMsgAll(ptGame, &tMsg);
			break;
		case 4:
			ClientUpdateRoom(ptGame, ptClient);
			break;
		case 5:
			ClientUpdateRoom(ptGame, ptClient);
			if (DungeonRoomNearAllFlagged(ptClient->hRoom))
			{
				SCmdSendCmd(ptClient, S2C_ACT_ENTER);
				ClientSetState(ptClient, 4);
				UNIT *hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
				if (hPlayer)
				{
					ITEMSModeCheckEquipment(ptGame, hPlayer, FALSE, TRUE);
				}
			}
			break;
		}
	}
}

static __inline void GameCountFrame(GAME *ptGame)
{
	DWORD dwTick;
	DWORD dwElapsed;
	DWORD dwPoolSize;

	ptGame->nFrame++;
	if (ptGame->dwAbendTest == 1)
		*(BYTE *)0 = 0;
	else if (ptGame->dwAbendTest == 2)
		*(BYTE *)0xC0000001 = 0;
	else if (ptGame->dwAbendTest == 3)
	{
#line 3176
		D2ASSERT(0);
	}
	else if (ptGame->dwAbendTest == 4)
	{
#line 3180
		ErrorManagerAlloc(1879048192, D2_THIS_FILE, __LINE__, 0);
	}
	GameUpdateEnvironment(ptGame);
	dwTick = GetTickCount();
	dwElapsed = dwTick - ptGame->dwSecondTick;
	if (dwElapsed >= 1000)
	{
		ptGame->dwFramesPerSecond = ptGame->dwFrames * 1000 / dwElapsed;
		ptGame->dwFrames = 0;
		ptGame->dwSecondTick = dwTick;
		sgdwMeasuredFps = ptGame->dwFramesPerSecond;
		dwPoolSize = MemPoolSystemGetSize(ptGame->pMemPool);
		if (dwTick - sgdwPoolTick > 10000)
		{
			sgdwPoolTick = dwTick;
			sgdwMaxPoolSize = dwPoolSize;
		}
		else if (dwPoolSize > sgdwMaxPoolSize)
			sgdwMaxPoolSize = dwPoolSize;
	}
	ptGame->dwFrames++;
}

static __inline void __fastcall GameReleaseRooms(GAME *ptGame)
{
	GAMEROOM *hRoom;
	GAMEROOM *hNext;
	int i;

	for (i = 0; i < NUM_ACTS; i++)
	{
		if (!ptGame->ptAct[i])
			continue;
		for (hRoom = DungeonActGetFirstRoom(ptGame->ptAct[i]); hRoom; hRoom = hNext)
		{
			hNext = hRoom->ptActNext;
			if ((int)DungeonRoomTickEmptyCounter(hRoom) <= 10)
				continue;
			if (!DungeonRoomCanRelease(ptGame->ptAct[i], hRoom))
				continue;
			GameReleaseRoomUnits(ptGame, hRoom);
			DungeonActRemoveRoom(ptGame->ptAct[i], hRoom);
		}
	}
}

static void __fastcall GameReleaseRoomUnits(GAME *ptGame, GAMEROOM *hRoom)
{
	UNIT *hUnit;
	UNIT *hNext;

	for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hNext)
	{
		hNext = hUnit->ptRoomNext;
		SUnitInactiveRemoveUnit(ptGame, hUnit);
	}
}


static __inline void GameCheckHeartbeats(GAME *ptGame, BOOL *pbDropped)
{
	CLIENT *ptClient;
	CLIENT *ptNext;
	DWORD dwNow;
	BOOL fHardcore;

	if (!sgbHeartbeat)
		return;
	*pbDropped = FALSE;
	dwNow = GetTickCount();
	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;

		fHardcore = ClientTestFlags(ptClient, 4);
		if (dwNow <= ptClient->dwTick)
			continue;
		if (!(fHardcore && dwNow - ptClient->dwTick > 10000 && ptClient->nPings > 10) && dwNow - ptClient->dwTick <= GAME_HEARTBEAT)
			continue;
		if (!ptEventCallbackTable)
			continue;
		PlrSaveCharacter(ptGame, ClientGetPlayerUnit(ptClient, FALSE), ClientGetName(ptClient), FALSE);
		*pbDropped = TRUE;
		GameLog(6, "[DISCONNECT]  PLAYER:%s  REASON:Heartbeat Timeout", ClientGetName(ptClient));
		GameLeaveClient(ptGame, ptClient, 0);
	}
	if (*pbDropped)
		GameReportPlayers(ptGame);
}

static int sgnUpdateMillis = 1000 / sgnFps;

static __inline void GameStartFrame(DWORD dwNow, int nDelta, BOOL bLimit);
static __inline void GameStartFrame(DWORD dwNow, int nDelta, BOOL bLimit)
{
	nDelta -= sgnUpdateMillis;
	if (bLimit && (DWORD)nDelta >= (DWORD)sgnUpdateMillis)
		nDelta = sgnUpdateMillis;
	sgdwLastFrameTime = dwNow - nDelta;
}

DWORD __stdcall GameUpdateAll(BOOL bLimit)
{
	LARGE_INTEGER aliTime[2];
	GAME *ptGame;
	DWORD dwGame;
	DWORD dwNow;
	int nDelta;
	BOOL bAny;
	int i;

	bAny = FALSE;
	QueryPerformanceCounter(&aliTime[1]);
	dwNow = timeGetTime() & 2147483647;
	if (!sgdwLastFrameTime)
		sgdwLastFrameTime = dwNow;
	nDelta = dwNow - sgdwLastFrameTime;
	if (nDelta < sgnUpdateMillis)
		return 0;
	GameStartFrame(dwNow, nDelta, bLimit);
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame || dwGame == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		bAny = TRUE;
		if (!sgbFixedRate)
		{
			if (ptGame->dwRateTick)
			{
				ptGame->dwRate = ((dwNow - ptGame->dwRateTick) << 10) / sgnUpdateMillis;
				if (ptGame->dwRate < 10)
					ptGame->dwRate = 10;
				else if (ptGame->dwRate > 2048)
					ptGame->dwRate = 2048;
			}
			ptGame->dwRateTick = dwNow;
		}
		else
			ptGame->dwRate = 1024;
		GameUpdate(ptGame);
		GameUnlock(ptGame);
	}
	if (bAny)
	{
		QueryPerformanceCounter(&aliTime[0]);
		aliTime[1].QuadPart = aliTime[0].QuadPart - aliTime[1].QuadPart;
	}
	else
		aliTime[1].QuadPart = 0;
	return aliTime[1].LowPart;
}


static void GameSendClientState(CLIENT *ptClient)
{
	UNIT *hControl;
	DWORD *pdwUsed;
	BOOL fRoom;

	pdwUsed = (DWORD *)ClientGetQueueHead(ptClient);
	fRoom = FALSE;
	hControl = ClientGetPlayerUnit(ptClient, FALSE);
	if (!hControl)
		return;
	if (pdwUsed && (int)ptClient->dwUpdateFrames >= 10)
		fRoom = TRUE;
	if ((int)ptClient->dwUpdateFrames >= 20)
		fRoom = TRUE;
#line 3409
	D2ASSERT(UnitGetType ( hControl ) == UNIT_PLAYER);
	if (PlrMsgSendLifeMana(hControl, hControl, fRoom))
		ptClient->dwUpdateFrames = 0;
}

static void GameSendClientNear(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hControl;
	DWORD *pdwUsed;
	int nUpdateSize;

	pdwUsed = (DWORD *)ClientGetQueueHead(ptClient);
	if (!pdwUsed)
		return;
	hControl = ClientGetPlayerUnit(ptClient, FALSE);
	if (!hControl || (int)ptClient->dwUpdateFrames < 10)
		return;
#line 3429
	D2ASSERT(UnitGetType ( hControl ) == UNIT_PLAYER);
	nUpdateSize = (499 - (int)*pdwUsed) / 9;
	if (nUpdateSize > 0)
	{
#line 3439
		D2ASSERT(nUpdateSize <= MAX_UPDATES);
		ClientUpdateNearPlayers(ptClient, nUpdateSize);
		SCmdSendNearList(ptClient);
	}
}

static void __fastcall GameSendClientUpdates(GAME *ptGame, CLIENT *ptClient, BOOL bUpdate, DWORD dwUnused)
{
	CLIENTNODE178 *ptNode;
	int nSent;
	BOOL bError;

#line 3459
	D2ASSERT(ptGame);
#line 3460
	D2ASSERT(ptClient);
	if (bUpdate && ptClient->dwState == 4)
	{
		if (sgbSendUpdates)
			GameSendClientNear(ptGame, ptClient);
		GameSendClientState(ptClient);
	}
	if (ptGame->bGameType == 1 || ptGame->bGameType == 2)
		GameSendClientData(ptGame, ptClient);
	bError = FALSE;
	nSent = 0;
	while (!bError)
	{
		ptNode = ClientQueuePop(ptClient);
		if (!ptNode || !ptNode->nUsed)
			return;
		if (D2NetServerSend(1, ptClient->dwClientId, ptNode->abData, ptNode->nUsed) > 0)
		{
			ptNode->nUsed = 0;
			ptNode->ptNext = ptClient->ptFreeNodes;
			ptClient->ptFreeNodes = ptNode;
			ptClient->nSendErrors = 0;
			nSent++;
		}
		else
		{
			D2NetGetLastError();
			ptClient->nSendErrors++;
			bError = TRUE;
			ClientQueuePushFront(ptClient, ptNode);
			if (ptClient->nSendErrors >= 3)
			{
				GameLeaveClient(ptGame, ptClient, 0);
				return;
			}
		}
		if ((ptGame->bGameType == 1 || ptGame->bGameType == 2) && nSent >= 3)
			return;
	}
}

void __fastcall GameSendAllClientUpdates(GAME *ptGame, DWORD dwArg)
{
	CLIENT *ptClient;
	CLIENT *ptNext;

	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		GameSendClientUpdates(ptGame, ptClient, TRUE, dwArg);
	}
}

DWORD __stdcall GameSendAll(BOOL fUpdated, BOOL fFinal)
{
	LARGE_INTEGER aliTime[2];
	GAME *ptGame;
	DWORD dwGame;
	DWORD dwNow;
	BOOL bAny;
	int i;

	bAny = FALSE;
	QueryPerformanceCounter(&aliTime[1]);
	dwNow = GetTickCount();
	if (!fUpdated && !fFinal)
	{
		if (dwNow - sgdwLastSendTime < 40)
			return 0;
		sgdwLastSendTime = dwNow;
	}
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame || dwGame == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		bAny = TRUE;
		GameSendAllClientUpdates(ptGame, fUpdated);
		if (!ptGame->nNumClients)
		{
			if (!ptGame->dwEmptyTick)
				ptGame->dwEmptyTick = dwNow;
			if (dwNow - ptGame->dwEmptyTick > 300000 || (ptGame->nFrame > 1500 && ptGame->nFrame < 7500))
			{
				GameLog(6, "[SERVER]  Deleting game from SrvSendAllMsgs()");
				GameUnlock(ptGame);
				GameClose(dwGame);
				continue;
			}
		}
		else
			ptGame->dwEmptyTick = 0;
		GameUnlock(ptGame);
	}
	if (bAny)
	{
		QueryPerformanceCounter(&aliTime[0]);
		aliTime[1].QuadPart = aliTime[0].QuadPart - aliTime[1].QuadPart;
	}
	else
		aliTime[1].QuadPart = 0;
	return aliTime[1].LowPart;
}

GAME * __fastcall GameLockByClient(DWORD dwClientId)
{
	GAME *ptGame;

	ptGame = GameLockByHandle(D2NetServerGetValue(dwClientId));
	if (ptGame)
	{
		if (ClientsIsInGame(ptGame, dwClientId))
			return ptGame;
		GameUnlock(ptGame);
		return NULL;
	}
	return NULL;
}

void __fastcall GameUnlock(GAME *ptGame)
{
#line 3752
	D2ASSERT(ptGame);
#line 3753
	D2ASSERT(ptGame->_ptLock != NULL);
	LeaveCriticalSection(ptGame->_ptLock);
}

void __fastcall GameClose(DWORD dwGame)
{
	GAME *ptGame;
	int nLock;

	if (sgptGameDataTbl == NULL)
		return;
	ptGame = sgptGameDataTbl->Lock(dwGame, &nLock, TRUE);
	if (!ptGame)
		return;
	if (ptEventCallbackTable && ptEventCallbackTable->fpCloseGame)
	{
#line 3777
		D2ASSERTCODE(ptEventCallbackTable->fpCloseGame);
		((PFNCLOSEGAME)ptEventCallbackTable->fpCloseGame)(ptGame->wGameId, ptGame->fExpansion ? 'D2XP' : 'D2DV', ptGame->adwUnitIds[UNIT_PLAYER], ptGame->nFrame / 25);
	}
#line 3794
	D2ASSERT(ptGame->_ptLock != NULL);
	FogEnterCriticalSection(ptGame->_ptLock, __LINE__);
	GameFree(dwGame, ptGame);
	sgptGameDataTbl->DeleteLocked(ptGame, nLock);
}

GAME * __fastcall GameLockByHandle(DWORD dwGame)
{
	GAME *ptGame;
	int nLock;
	CRITICAL_SECTION *ptLock;

	ptGame = NULL;
	if (sgptGameDataTbl == NULL)
		return NULL;
	ptGame = sgptGameDataTbl->Lock(dwGame, &nLock, FALSE);
	if (ptGame != NULL)
	{
#line 4021
		D2ASSERT(ptGame != NULL);
		D2ASSERT(ptGame->_ptLock != NULL);
		ptLock = ptGame->_ptLock;
#line 4041
		FogEnterCriticalSection(ptLock, __LINE__);
		sgptGameDataTbl->ReleaseLock(nLock);
	}
	return ptGame;
}

void __fastcall GameSendGameList(DWORD dwClientId)
{
	GAME *ptGame;
	DWORD dwGame;
	WORD wGameId;
	WORD wNumClients;
	char szName[16];
	int i;

	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame || dwGame == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		wNumClients = (WORD)ptGame->nNumClients;
		wGameId = ptGame->wGameId;
		SStrCopy(szName, ptGame->szGameName, 2147483647);
		GameUnlock(ptGame);
		LevelSendSysPlayer(dwClientId, wGameId, wNumClients, szName);
	}
	LevelSendSysPlayer(dwClientId, 65535, 0, "");
}

BOOL __fastcall GameCanListGames(DWORD dwClientId)
{
	return TRUE;
}

BOOL __fastcall GameCanReceiveSave(DWORD dwClientId)
{
	return TRUE;
}

BOOL __fastcall GameReceiveDataChunk(DWORD dwClientId, SRVPACKET *ptPacket)
{
	return ClientsAppendData(dwClientId, ptPacket->t5.abData, ptPacket->t5.bLength, ptPacket->t5.dwTotalSize, FALSE, 0, 0);
}

void __cdecl GameCloseAll(void)
{
	GAME *ptGame;
	CLIENT *ptClient;
	CLIENT *ptNext;
	UNIT *hUnit;
	DWORD dwGame;
	int i;

	TaskFreeQueues();
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame || dwGame == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(dwGame);
#line 4155
		D2ASSERT(ptGame);
		for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
		{
			ptNext = ptClient->ptNextInGame;
			SCmdSendSysGameEnd(ptClient->dwClientId);
			hUnit = ClientGetPlayerUnit(ptClient, FALSE);
			PlrSaveCharacter(ptGame, hUnit, ClientGetName(ptClient), TRUE);
			GameFlushClientData(ptGame, ptClient);
			SCmdSendPumpEndNow(ptClient->dwClientId);
			ClientsRemove(ptGame, ptClient->dwClientId, FALSE);
		}
		GameUnlock(ptGame);
		GameClose(dwGame);
	}
}

int __cdecl GameGetCount(void)
{
	int nGames;
	int i;

	nGames = 0;
	for (i = 0; i < GAME_MAXGAMES; i++)
		if (hGameArray[i] && hGameArray[i] != RESERVED_SLOT)
			nGames++;
	return nGames;
}


int __stdcall GameGetExpansionCount(void)
{
	int i;
	GAME *ptGame;
	int nCount;

	nCount = 0;
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		if (!hGameArray[i] || hGameArray[i] == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(hGameArray[i]);
		if (!ptGame)
			continue;
		if (ptGame->fExpansion)
			nCount++;
		GameUnlock(ptGame);
	}
	return nCount;
}


int __stdcall GameGetExpansionClientCount(void)
{
	return ClientsCountExpansion();
}


void __stdcall GameGetClientCounts(WORD *pwCounts, int nMax)
{
	int i;
	GAME *ptGame;
	int nClients;

	memset(pwCounts, 0, (nMax + 1) * sizeof(WORD));
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		if (!hGameArray[i] || hGameArray[i] == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(hGameArray[i]);
		if (!ptGame)
			continue;
		nClients = ptGame->nNumClients;
		GameUnlock(ptGame);
		if (nClients > nMax)
			nClients = nMax;
		pwCounts[nClients]++;
	}
}



void __stdcall GameGetAgeCounts(WORD *pwCounts, int nMax)
{
	int i;
	GAME *ptGame;
	int nSeconds;
	int nSlot;

	memset(pwCounts, 0, nMax * sizeof(WORD));
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		if (!hGameArray[i] || hGameArray[i] == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(hGameArray[i]);
		if (!ptGame)
			continue;
		nSeconds = ptGame->nFrame / 25;
		GameUnlock(ptGame);
		nSlot = nSeconds / 300;
		if (nSlot >= nMax)
			nSlot = nMax - 1;
		pwCounts[nSlot]++;
	}
}

DWORD __cdecl GameGetFps(void)
{
	return sgdwMeasuredFps;
}

void __stdcall GameGetMemoryInfo(DWORD *pdwPoolSize, DWORD *pdwMaxPoolSize)
{
	*pdwPoolSize = MemPoolSystemGetSize(NULL);
	*pdwMaxPoolSize = sgdwMaxPoolSize;
}

int __stdcall GameGetNumClients(WORD wGameId)
{
	GAME *ptGame;
	int nNumClients;

	ptGame = GameLockByHandle(GameFindById(wGameId));
#line 4345
	D2ASSERT(ptGame);
	nNumClients = ptGame->nNumClients;
	GameUnlock(ptGame);
	return nNumClients;
}

static __inline int GameCountListUnitsI(UNIT **ppList)
{
	UNIT *hUnit;
	int nUnits;
	int j;

	nUnits = 0;
	for (j = 0; j < GAME_UNITBUCKETS; j++)
	{
		hUnit = ppList[j];
		if (hUnit)
		{
			nUnits++;
			for (hUnit = SUnitGetNextInList(hUnit); hUnit; hUnit = SUnitGetNextInList(hUnit))
				nUnits++;
		}
	}
	return nUnits;
}


BOOL __stdcall GameGetInfo(WORD wGameId, GAMEINFO *ptInfo)
{
	GAME *ptGame;
	UNIT **ppList;

	ptGame = GameLockByHandle(GameFindById(wGameId));
	if (!ptGame)
		return FALSE;
	ptInfo->dwGameId = ptGame->wGameId;
	ptInfo->dwSeed = ptGame->dwSeed;
	ptInfo->nNumClients = ptGame->nNumClients;
	ptInfo->dwNextPlayerId = ptGame->adwUnitIds[UNIT_PLAYER];
	ptInfo->adwField2c[0] = ptGame->adwUnitIds[UNIT_MONSTER];
	ptInfo->adwField2c[1] = ptGame->adwUnitIds[UNIT_OBJECT];
	ptInfo->adwField2c[2] = ptGame->adwUnitIds[UNIT_MISSILE];
	ptInfo->adwField2c[3] = ptGame->adwUnitIds[UNIT_ITEM];
	ptInfo->adwField2c[4] = ptGame->adwUnitIds[UNIT_ROOMTILE];
	ppList = ptGame->pUnitList[0];
	ptInfo->anUnits[0] = GameCountListUnitsI(ppList);
	ppList = ptGame->pUnitList[1];
	ptInfo->anUnits[1] = GameCountListUnitsI(ppList);
	ppList = ptGame->pUnitList[2];
	ptInfo->anUnits[2] = GameCountListUnitsI(ppList);
	ppList = ptGame->pUnitList[3];
	ptInfo->anUnits[3] = GameCountListUnitsI(ppList);
	ppList = ptGame->pUnitList[4];
	ptInfo->anUnits[4] = GameCountListUnitsI(ppList);
	if (ptGame->adwStats[17])
	{
		ptInfo->adwPercent[0] = ptGame->adwStats[2] * 100 / ptGame->adwStats[17];
		ptInfo->adwPercent[1] = ptGame->adwStats[5] * 100 / ptGame->adwStats[17];
		ptInfo->adwPercent[2] = ptGame->adwStats[6] * 100 / ptGame->adwStats[17];
		ptInfo->adwPercent[3] = ptGame->adwStats[1] * 100 / ptGame->adwStats[17];
		ptInfo->adwPercent[4] = ptGame->adwStats[15] * 100 / ptGame->adwStats[17];
		ptInfo->dwStatBase = ptGame->adwStats[17];
		if (ptGame->adwStats[17] > 200 && ptInfo->dwStatBase)
			memset(ptGame->adwStats, 0, sizeof(ptGame->adwStats));
	}
	SStrCopy(ptInfo->szGameName, ptGame->szGameName, 16);
	ptInfo->dwMinutes = (GetTickCount() - ptGame->dwRate) / 1000 / 60;
	ptInfo->nFrames100 = ptGame->nFrame / 100;
	ptInfo->dwFramesPerSecond = ptGame->dwFramesPerSecond;
	ptInfo->bField47 = ptGame->bField47;
	ptInfo->bField48 = ptGame->bField48;
	ptInfo->bField4a = ptGame->bField4a;
	SStrCopy(ptInfo->szField36, ptGame->szField36, 16);
	SStrCopy(ptInfo->szField84New, ptGame->szField46New, 32);
	ptInfo->dwArenaFlags = ArenaGetFlags(ptGame);
	ptInfo->pMemPool = ptGame->pMemPool;
	GameUnlock(ptGame);
	return TRUE;
}



void __stdcall GameExportEmpty1(void)
{
}

void __stdcall GameExportEmpty2(void)
{
}

int __stdcall GameGetIds(WORD *pwIds, int nMax)
{
	GAME *ptGame;
	DWORD dwGame;
	int nIds;
	int i;

	nIds = 0;
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		if (nIds >= nMax)
			break;
		dwGame = hGameArray[i];
		if (!dwGame || dwGame == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		pwIds[nIds++] = ptGame->wGameId;
		GameUnlock(ptGame);
	}
	return nIds;
}

int __stdcall GameCountPlayers(WORD wGameId)
{
	GAME *ptGame;
	UNIT **ppList;
	int nPlayers;

	ptGame = GameLockByHandle(GameFindById(wGameId));
	nPlayers = 0;
	if (ptGame)
	{
		ppList = ptGame->pUnitList[UNIT_PLAYER];
		nPlayers = GameCountListUnitsI(ppList);
		GameUnlock(ptGame);
	}
	return nPlayers;
}

int __stdcall GameGetPlayerInfo(WORD wGameId, GAMEUNITINFO *ptInfo, int nMax)
{
	GAME *ptGame;
	UNIT *hUnit;
	int nPlayers;

	ptGame = GameLockByHandle(GameFindById(wGameId));
	nPlayers = 0;
	if (ptGame)
	{
		int i;

		for (i = 0; i < GAME_UNITBUCKETS; i++)
		{
			if (nPlayers >= nMax)
				break;
			for (hUnit = ptGame->pUnitList[UNIT_PLAYER][i]; hUnit && nPlayers < nMax; hUnit = SUnitGetNextInList(hUnit))
			{
				SUnitGetInfo(hUnit, &ptInfo[nPlayers++]);
			} }
		GameUnlock(ptGame); }
	return nPlayers;
}

DWORD __stdcall GameExportEcho(DWORD dwValue)
{
	return dwValue;
}

void __fastcall GameDescribePlayer(char *szOut, DWORD dwClassId)
{
	switch (dwClassId)
	{
	case 0:
		strcpy(szOut, "Amazon");
		return;
	case 1:
		strcpy(szOut, "Sorceress");
		return;
	case 2:
		strcpy(szOut, "Necromancer");
		return;
	case 3:
		strcpy(szOut, "Paladin");
		return;
	case 4:
		strcpy(szOut, "Barbarian");
		return;
	case 5:
		strcpy(szOut, "Druid");
		return;
	case 6:
		strcpy(szOut, "Assassin");
		return;
	default:
		strcpy(szOut, "Invalid Class");
		return;
	}
}

void __fastcall GameDescribeMonster(char *szOut, DWORD dwClassId)
{
	MONSTATS *ptStats;
	const Unicode *pwszName;

	ptStats = MonStatsGetRec(dwClassId);
	if (ptStats)
	{
		pwszName = StrGetStringByIndex(ptStats->NameStr);
		Unicode::unicode2Win(szOut, pwszName, 64);
	}
	else
		sprintf(szOut, "Monster %d", dwClassId);
}

void __fastcall GameDescribeObject(char *szOut, DWORD dwClassId)
{
	const char *szText;

	szText = (const char *)ObjTblsGetObject(dwClassId);
	if (szText)
		strcpy(szOut, szText);
	else
		sprintf(szOut, "Object %d", dwClassId);
}

void __fastcall GameDescribeItem(char *szOut, DWORD dwClassId)
{
	ITEMSTXT *ptItemsTxt;
	const Unicode *pwszName;

	ptItemsTxt = ItemTblsGetItemStats(dwClassId);
	if (ptItemsTxt)
	{
		pwszName = StrGetStringByIndex(ptItemsTxt->namestr);
		Unicode::unicode2Win(szOut, pwszName, 64);
	}
	else
		sprintf(szOut, "Item %d", dwClassId);
}

void __fastcall GameDescribeMissile(char *szOut, DWORD dwClassId)
{
	sprintf(szOut, "Missile %d", dwClassId);
}

static void GameCountUnitClass(GAMEUNITCLASS *ptHead, DWORD dwClassId)
{
	GAMEUNITCLASS *ptList;
	GAMEUNITCLASS *ptClass;

	ptList = ptHead;
#line 4561
	D2ASSERT(ptList);
	for (; ptList; ptList = ptList->ptNext)
		if (ptList->dwClassId == dwClassId)
		{
			ptList->nCount++;
			return;
		}
#line 4578
	ptClass = (GAMEUNITCLASS *)D2ALLOCPOOL(NULL, sizeof(GAMEUNITCLASS));
	if (ptClass)
	{
		memset(ptClass, 0, sizeof(GAMEUNITCLASS));
		ptClass->dwClassId = dwClassId;
		ptClass->field_08 = 0;
		ptClass->nCount = 1;
		ptClass->ptNext = ptHead->ptNext;
		ptHead->ptNext = ptClass;
	}
}

void __stdcall GameCountUnitClasses(WORD wGameId, GAMEUNITCLASS *ptHead, int eType  )
{
	GAME *ptGame;
	GAMEUNITCLASS *ptClass;
	UNIT **phUnits;
	UNIT *hUnit;
	int i;

	ptGame = GameLockByHandle(GameFindById(wGameId));
	phUnits = NULL;
	if (!ptGame)
		return;
	switch (eType)
	{
	case 0:
		phUnits = ptGame->pUnitList[0];
		break;
	case 1:
		phUnits = ptGame->pUnitList[1];
		break;
	case 2:
		phUnits = ptGame->pUnitList[2];
		break;
	case 3:
		phUnits = ptGame->pUnitList[3];
		break;
	case 4:
		phUnits = ptGame->pUnitList[4];
		break;
	}
	for (i = 0; i < GAME_UNITBUCKETS; i++)
	{
		for (hUnit = phUnits[i]; hUnit; hUnit = SUnitGetNextInList(hUnit))
			GameCountUnitClass(ptHead, UnitGetClass(hUnit));
	}
	GameUnlock(ptGame);
#line 4739
	D2ASSERTCODE(sgpfnGetDescription[eType]);
	for (ptClass = ptHead->ptNext; ptClass; ptClass = ptClass->ptNext)
		sgpfnGetDescription[eType](ptClass->szDesc, ptClass->dwClassId);
}

int __stdcall GameGetUnitInfo(WORD wGameId, int nCount, GAMEUNITINFO *ptInfo, DWORD *peTOUs  , DWORD *pdwIds)
{
	GAME *ptGame;
	UNIT *hUnit;
	int nFound;
	int i;

	ptGame = GameLockByHandle(GameFindById(wGameId));
	nFound = 0;
	if (!ptGame)
		return 0;
	for (i = 0; i < nCount; i++)
	{
		hUnit = SUnitFind(ptGame, peTOUs[i], pdwIds[i]);
		if (!hUnit)
			continue;
		SUnitGetInfo(hUnit, &ptInfo[nFound]);
		if (peTOUs[i])
		{
#line 4773
			D2ASSERTCODE(sgpfnGetDescription[peTOUs[i]]);
			sgpfnGetDescription[peTOUs[i]](ptInfo[nFound].szDesc, UnitGetClass(hUnit));
		}
		nFound++;
	}
	GameUnlock(ptGame);
	return nFound;
}

void __stdcall GameCountAllUnits(GAMECENSUS *ptCensus)
{
	GAME *ptGame;
	UNIT *hUnit;
	DWORD dwGame;
	int i;
	int j;

	memset(ptCensus, 0, sizeof(GAMECENSUS));

	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame || dwGame == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		for (j = 0; j < GAME_UNITBUCKETS; j++)
		{
			for (hUnit = ptGame->pUnitList[1][j]; hUnit; hUnit = SUnitGetNextInList(hUnit))
				ptCensus->nMonsters++;
			for (hUnit = ptGame->pUnitList[UNIT_PLAYER][j]; hUnit; hUnit = SUnitGetNextInList(hUnit))
				ptCensus->nPlayers++;
		}
		GameUnlock(ptGame);
		ptCensus->nGames++;
	}
}

void __stdcall GameBroadcast(BOOL bEvent, DWORD dwArg, char *szText)
{
	GAME *ptGame;
	GAMEPLAYERMSG tMsg;
	char szBuffer[256];
	DWORD dwGame;
	int i;

	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame || dwGame == RESERVED_SLOT)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (ptGame)
		{
			switch (bEvent)
			{
			default:
				if (strlen(szText) > 255)
				{
					strncpy(szBuffer, szText, 255);
					szBuffer[255] = '\0';
					PlrMsgSendTextAll(ptGame, szBuffer, 1);
				}
				else
					PlrMsgSendTextAll(ptGame, szText, 1);
				break;
			case 1:
				memset(&tMsg, 0, sizeof(tMsg));
				tMsg.bCmd = S2C_ROSTER_EVENT;
				tMsg.bEvent = 15;
				tMsg.bColor = 4;
				tMsg.dwArg = dwArg;
				tMsg.szAccount[0] = '\0';
				PlrMsgSendSystemMsgAll(ptGame, &tMsg);
				break;
			}
		}
		GameUnlock(ptGame);
	}
}

void __stdcall GameSendText(WORD wGameId, char *szText)
{
	GAME *ptGame;

	ptGame = GameLockByHandle(GameFindById(wGameId));
#line 5015
	D2ASSERT(ptGame);
	szText[255] = '\0';
	if (!strncmp("<ABEND> ", szText, 8))
		ptGame->dwAbendTest = szText[8] & 15;
	PlrMsgSendTextAll(ptGame, szText, 1);
	GameUnlock(ptGame);
}

void __fastcall GameForEachClient(GAME *ptsGame  , void (__fastcall *pfn)(CLIENT *, void *)  , void *pArg)
{
	CLIENT *ptClient;

#line 5035
	D2ASSERT(ptsGame);
#line 5036
	D2ASSERTCODE(pfn);
	for (ptClient = ptsGame->ptClientList; ptClient; ptClient = ptClient->ptNextInGame)
		if (ptClient->dwState == 4)
			pfn(ptClient, pArg);
}

GAME * __fastcall GameLockFirst(void)
{
	GAME *ptGame;

	{
		DWORD dwGame = GameFindById(1);
		ptGame = GameLockByHandle(dwGame);
	}
	sgptFirstGame = ptGame;
	return ptGame;
}

void __fastcall GameUnlockFirst(void)
{
	GameUnlock(sgptFirstGame);
}

int __stdcall GameSetFps(int nFps)
{
	int nFrameMs;

	nFrameMs = 1000 / nFps;
	sgnFps = nFps;
	sgnUpdateMillis = nFrameMs;
	return nFrameMs;
}

DWORD __stdcall GameSetStartAct(DWORD dwAct)
{
	sgdwStartAct = dwAct;
	return dwAct;
}

void __fastcall GameUnitGone(UNIT *hUnit, GAME *ptsGame)
{
	GameForEachClient(ptsGame, (void (__fastcall *)(CLIENT *, void *))GameClientUnitGone, hUnit);
	SUnitFree(ptsGame, hUnit);
}

void __fastcall GameClientUnitGone(CLIENT *ptClient, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	GAMEROOM **phClientRooms;
	int nRooms;
	DWORD i;

	if (!hUnit)
		return;
	hRoom = UnitGetPathRoom(hUnit);
#line 5105
	D2ASSERT(ptClient->hRoom);
	DungeonRoomGetNear(ptClient->hRoom, &phClientRooms, &nRooms);
	for (i = 0; i < nRooms; i++)
	{
#line 5110
		D2ASSERT(phClientRooms[i]);
		if (hRoom == phClientRooms[i])
		{
			SCmdSendUnitRemove(ptClient, S2C_UNIT_DESPAWN, (BYTE)UnitGetType(hUnit), UnitGetId(hUnit));
			return;
		}
	}
}

/* STAND-IN: dead functions: 1.14d still has them behind GameClientUnitGone without a caller; 1.10's import order and Rich header need one KERNEL32 import more that no live function names (CreateThread); dropped by the link */
struct GAMETHREADTEXT
{
	DWORD		bEvent;
	DWORD		dwArg;
	char		szText[256];
};

static DWORD __stdcall GameBroadcastThread(void *pArg)
{
	struct GAMETHREADTEXT *ptText;

	ptText = (struct GAMETHREADTEXT *)pArg;
	GameBroadcast(ptText->bEvent, ptText->dwArg, ptText->szText);
	return 1;
}

void __fastcall GameStartBroadcast(BOOL bEvent, DWORD dwArg, char *szText)
{
	struct GAMETHREADTEXT *ptText;
	DWORD dwThreadId;

#line 5204
	ptText = (struct GAMETHREADTEXT *)D2ALLOC2(sizeof(struct GAMETHREADTEXT));
	if (!ptText)
		return;
	ptText->bEvent = bEvent;
	ptText->dwArg = dwArg;
	strncpy(ptText->szText, szText, 255);
	ptText->szText[255] = '\0';
	CreateThread(NULL, 0, GameBroadcastThread, ptText, 0, &dwThreadId);
}
