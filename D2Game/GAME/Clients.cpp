#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\GAME\\Clients.cpp"
#include <stdio.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "Arena.h"
#include "Clients.h"
#include "Level.h"
#include "SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/ItemMode.h"
#include "Game.h"
#include "../PLAYER/PlrMsg.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrSave.h"
#include "../PLAYER/PlrModes.h"
#include "../PLAYER/PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/sunitproxy.h"
#include "../UNIT/SUNITNPC.h"
#include "../SKILLS/Skills.h"
#include "Fog.h"
#include "../QUESTS/a5q3.h"
#include "../UNIT/SUnitMsg.h"

static CLIENTBUCKETS sgptGlobalClient = { 0 };
static CRITICAL_SECTION sgtGlobalClientByNameLock = { 0 };
static CLIENTBUCKETS sgptGlobalClientByName = { 0 };
static CRITICAL_SECTION sgtGlobalClientLock = { 0 };
static BOOL sgfClientLists = FALSE;

struct CLIENTCOORD
{
	int		nX;
	int		nY;
};

static void __fastcall ClientChangeRoom(CLIENT *ptClient, GAMEROOM *hRoomNew);
BYTE __fastcall ClientGetAct(CLIENT *ptClient);
void __fastcall ClientSetState(CLIENT *ptClient, DWORD dwState);

void __fastcall ClientsInitLists(void)
{
	InitializeCriticalSection(&sgtGlobalClientLock);
#line 68
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	memset(sgptGlobalClient, 0, sizeof(sgptGlobalClient));
	LeaveCriticalSection(&sgtGlobalClientLock);
	InitializeCriticalSection(&sgtGlobalClientByNameLock);
#line 74
	FogEnterCriticalSection(&sgtGlobalClientByNameLock, __LINE__);
	memset(sgptGlobalClientByName, 0, sizeof(sgptGlobalClientByName));
	LeaveCriticalSection(&sgtGlobalClientByNameLock);
	sgfClientLists = TRUE;
}

void __fastcall ClientsTermLists(void)
{
	DeleteCriticalSection(&sgtGlobalClientLock);
	DeleteCriticalSection(&sgtGlobalClientByNameLock);
	sgfClientLists = FALSE;
}

int __fastcall ClientsCountExpansion(void)
{
	CLIENT *ptClient;
	int nCount;
	int i;

	nCount = 0;
	if (!sgfClientLists)
		return 0;
#line 175
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	for (i = 0; i < CLIENT_NUMBUCKETS; i++)
	{
		for (ptClient = sgptGlobalClient[i]; ptClient; ptClient = ptClient->ptSrvNext)
		{
			if (ptClient->wFlags & 32)
				nCount++;
		}
	}
	LeaveCriticalSection(&sgtGlobalClientLock);
	return nCount;
}

CLIENT * __fastcall ClientsFindInGame(GAME *ptGame, DWORD dwClientId)
{
	CLIENT *ptClient;

#line 228
	D2ASSERT(ptGame);
	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptClient->ptNextInGame)
		if (ptClient->dwClientId == dwClientId)
			return ptClient;
	return NULL;
}

UNIT * __stdcall ClientGetPlayerUnit(CLIENT *ptClient, BOOL bNoCheck)
{
	UNIT *hUnit;

#line 246
	D2ASSERT(ptClient);
	if (ptClient->dwFlags & 1)
		return ptClient->hPlayerUnit;
	if (bNoCheck)
		return ptClient->hPlayerUnit;
	if (ptClient->hPlayerUnit == NULL)
		return NULL;
	hUnit = SUnitFind(ptClient->ptGame, ptClient->dwUnitType, ptClient->dwUnitId);
	if (hUnit == NULL)
		ptClient->hPlayerUnit = hUnit;
	return hUnit;
}

void __fastcall ClientSetPlayerUnit(CLIENT *ptClient, UNIT *hUnit)
{
#line 271
	D2ASSERT(ptClient);
	if (hUnit)
	{
		ptClient->dwUnitType = UnitGetType(hUnit);
		ptClient->dwUnitId = UnitGetId(hUnit);
		ptClient->hPlayerUnit = hUnit;
	}
	else
		ptClient->hPlayerUnit = NULL;
}

void __fastcall ClientPlacePlayer(CLIENT *ptClient, UNIT *hUnit, GAME *ptGame, GAMEROOM *hRoom, int nX, int nY)
{
	BYTE bAct;
	int nRoomX;
	int nRoomY;
	DWORD dwLevelId;
	GAMERECT atRect[2];
	void *pNode;
	DWORD dwKey;
	DWORD dwField;
	UNIT *hOther;
	CLIENTCOORD tCoord;
	DWORD dwGolemItem;
	UNIT *hGolemItem;
	void *hSkill;
	int nLevel;

	if (ptGame == NULL || hUnit == NULL || ptClient == NULL)
		return;
	bAct = ClientGetAct(ptClient);
	if (hRoom == NULL)
	{
		dwLevelId = DungeonActGetInitialLevelId(ptGame->ptAct[bAct]);
		hRoom = DungeonGetActStartRoom(ptGame->ptAct[bAct], dwLevelId, 0, &nRoomX, &nRoomY, UnitGetSizeX(hUnit));
#line 412
		D2ASSERT(hRoom);
		DungeonRoomCopyRects(hRoom, atRect);
		SCmdSendRoom(ptClient, DungeonRoomGetLevelId(hRoom), atRect[1].nX, atRect[1].nY);
	}
	else
	{
		nRoomX = nX;
		nRoomY = nY;
	}
	if (hRoom != ptClient->hRoom)
		ClientChangeRoom(ptClient, hRoom);
	ptClient->hRoom = hRoom;
	SUnitPlace(hUnit, nRoomX, nRoomY, ptGame, hRoom, 0);
	ptClient->dwFlags &= ~1;
	SCmdSendUnit(ptClient, S2C_UNIT_WARP, UnitGetType(hUnit), UnitGetId(hUnit), nRoomX, nRoomY, 1);
	SCmdSendMonRegionSeed(ptClient, ptGame->dwMonRegionSeed);
	for (pNode = INVENTORYGetTrackedListHead(hUnit->ptInventory); pNode; )
	{
		dwKey = (DWORD)INVENTORYNodeGetTrackedKey(pNode);
		if (!INVENTORYNodeGetTrackedFlag(pNode))
		{
			dwField = INVENTORYNodeGetTrackedData(pNode);
			pNode = INVENTORYNodeGetTrackedNext(pNode);
			INVENTORYRemoveTrackedNode(hUnit->ptInventory, dwKey, 0);
			if (dwKey && (WORD)dwField)
				SUnitNpcRestoreHire(ptGame, hUnit, (WORD)dwField, dwKey, 65535, 0, FALSE);
		}
		else
		{
			hOther = SUnitFind(ptGame, UNIT_PLAYER, dwKey);
			if (hOther)
			{
				DWORD dwTownLevelId;
				int nTownX;
				int nTownY;

				dwTownLevelId = DungeonActGetTownLevelId(bAct);
				nTownX = 0;
				nTownY = 0;
				hRoom = DungeonGetActStartRoom(ptGame->ptAct[bAct], dwTownLevelId, 0, &nTownX, &nTownY, UnitGetSizeX(hOther));
				tCoord.nX = nTownX;
				tCoord.nY = nTownY;
				PlayerPlaceDeadBody(ptGame, hRoom, dwKey, (COLPOINT *)&tCoord);
			}
			pNode = INVENTORYNodeGetTrackedNext(pNode);
		}
	}
	SUnitNpcFetchHireling(ptGame, hUnit);
	dwGolemItem = ptClient->dwField42cNew;
	if (dwGolemItem && dwGolemItem != -1)
	{
		hGolemItem = SUnitFind(ptGame, UNIT_ITEM, dwGolemItem);
		if (hGolemItem)
		{
			hSkill = SkillsFindByKeyAnyItem(hUnit, 90);
			if (hSkill)
			{
				nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
				UnitSetX(hGolemItem, UnitReadX(hUnit));
				UnitSetY(hGolemItem, UnitReadY(hUnit));
				UnitSetTarget(hUnit, hGolemItem);
				SkillsDispatch(ptGame, hUnit, SKILL_IRONGOLEM, nLevel, 1, 0, 0);
			}
		}
		ptClient->dwField42cNew = -1;
	}
}

void __fastcall ClientMarkNew(CLIENT *ptClient)
{
#line 513
	D2ASSERT(ptClient);
	ptClient->dwFlags |= 1;
}

static __inline DWORD ClientsUnitType(UNIT *hUnit) { return UnitGetType(hUnit); }
static __inline void ClientSendControlUnit(CLIENT *ptClient, UNIT *hUnit)
{
	DWORD dwType;
	DWORD dwId;

	dwType = UnitGetType(hUnit);
	dwId = UnitGetId(hUnit);
	SCmdSendUnitTypeId(ptClient, S2C_SET_CONTROL_UNIT, dwType, dwId);
}

int __fastcall ClientLoadCharacter(CLIENT *ptClient, GAME *ptGame, DWORD dwArg, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	UNIT *hUnit;
	int nError;
	int i;
	CLIENTHOTKEY *ptHotkey;
	PLRINFO *ptPlrInfo;

	hUnit = NULL;
#line 570
	D2ASSERT(ptGame);
#line 573
	D2ASSERT(ptClient);
	ptClient->dwFlags |= 1;
	nError = PlrSaveLoadCharacter(ptGame, ptClient, ptClient->szName, dwArg, &hUnit, dwArg2, dwArg3, dwArg4);
	if (nError)
	{
		ErrorManagerLogTo("", "[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:%d=%s", ptClient->szName, nError, "nError");
		ptClient->hPlayerUnit = NULL;
		return nError;
	}
	if (ptClient->wFlags & 32)
	{
		if (!ptGame->fExpansion)
		{
			ErrorManagerLog("[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:SYSERROR_NOTEXPANSIONGAME\n", ptClient->szName);
			ptClient->hPlayerUnit = NULL;
			return 24;
		}
	}
	else if (ptGame->fExpansion)
	{
		ErrorManagerLog("[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:SYSERROR_EXPANSIONGAME\n", ptClient->szName);
		ptClient->hPlayerUnit = NULL;
		return 23;
	}
	if (ptClient->wFlags & 64)
	{
		if (!ptGame->fLadder)
		{
			ErrorManagerLog("[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:SYSERROR_NOTLADDERGAME\n", ptClient->szName);
			ptClient->hPlayerUnit = NULL;
			return 26;
		}
	}
	else if (ptGame->fLadder)
	{
		ErrorManagerLog("[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:SYSERROR_LADDERGAME\n", ptClient->szName);
		ptClient->hPlayerUnit = NULL;
		return 25;
	}
	if (ptClient->wFlags & 4)
	{
		if (ptClient->wFlags & 8)
		{
			ErrorManagerLogTo("", "[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:SYSERROR_DEADHARDCORE", ptClient->szName);
			ptClient->hPlayerUnit = NULL;
			return 21;
		}
		if (!(ArenaGetFlags(ptGame) & 2048))
		{
			ErrorManagerLogTo("", "[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:SYSERROR_HARDCOREJOINSOFTCORE", ptClient->szName);
			ptClient->hPlayerUnit = NULL;
			return 20;
		}
	}
	else if (ArenaGetFlags(ptGame) & 2048)
	{
		ErrorManagerLogTo("", "[PLAYER LOAD]  ClientAddPlayerToGame()  Error Loading:%s  Error:SYSERROR_SOFTCOREJOINHARDCORE", ptClient->szName);
		ptClient->hPlayerUnit = NULL;
		return 19;
	}
	ClientSendControlUnit(ptClient, hUnit);
	SCmdSendDword(ptClient, S2C_CMD_H58, UnitGetPlayerLevelBits(hUnit));
	StatsUnitCallChangedAll(hUnit, hUnit, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	if (UnitReadFlag(hUnit, 1))
	{
		INVENTORYModeSendItems(ptGame, hUnit, ptClient, NULL);
		UnitSetFlag(hUnit, 2097152);
	}
	for (i = 0; i < 16; i++)
	{
		ptHotkey = &ptClient->atHotkeys[i];
		if (ptHotkey->nSkill >= 0 && ptHotkey->nSkill < sgptDataTables->nNumSkills)
			SCmdSendPair(ptClient, i, ptHotkey->nSkill, ptHotkey->bHand, ptHotkey->dwItemId);
	}
	ptPlrInfo = UnitGetPlrInfo(hUnit);
	if (ptPlrInfo)
	{
		SCmdSendCurrentSkill(ptClient, (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), TRUE, (WORD)ptPlrInfo->dwLeftSkillId, ptPlrInfo->dwLeftItemIdx);
		SCmdSendCurrentSkill(ptClient, (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), FALSE, (WORD)ptPlrInfo->dwRightSkillId, ptPlrInfo->dwRightItemIdx);
	}
	StatsUnitCallChangedAll(hUnit, hUnit, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	PlrMsgSendLifeMana(hUnit, hUnit, TRUE);
	INVENTORYModeResetItems(ptGame, hUnit);
	if (ptGame->fExpansion)
		A5Q3AddResistBonus(ptGame, hUnit);
	return 0;
}

CLIENT * __fastcall ClientsNew(GAME *ptGame, DWORD dwClientId, BYTE bClass, const char *szName, const char *szAccount, DWORD dwTokenResult, BYTE bLocale, DWORD dwUnused1, DWORD dwUnused2)
{
	CLIENT *ptClient;
	int i;
	int nKey;
	int nType;

	if (!sgfClientLists || ptGame == NULL)
		return NULL;
	if (ptGame->nNumClients < 8)
	{
#line 759
		ptClient = (CLIENT *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(CLIENT));
		memset(ptClient, 0, sizeof(CLIENT));
		ptClient->dwClientId = dwClientId;
		ptClient->dwTick = GetTickCount() + 180000;
		ptClient->ptGame = ptGame;
		if (ArenaTestCharTemplate(ptGame))
		{
			ptClient->bCharTemplate = bClass;
			nType = ArenaGetType(ptGame);
			ptClient->bClass = (BYTE)ArenaGetCharTemplateClass(bClass, nType);
		}
		else
			ptClient->bClass = bClass;
		SStrCopy(ptClient->szName, szName, 2147483647);
		SStrCopy(ptClient->szAccount, szAccount, 2147483647);
		ptClient->dwTokenResult = dwTokenResult;
	ptClient->dwDatabase = 0;
		ptClient->dwLocale = bLocale;
		ClientSetState(ptClient, 0);
		ptClient->dwQueueHead = 0;
		ptClient->dwQueueTail = 0;
		ptClient->ptFreeNodes = NULL;
		for (i = 0; i < 16; i++)
		{
			ptClient->atHotkeys[i].nSkill = -1;
			ptClient->atHotkeys[i].bHand = 0;
			ptClient->atHotkeys[i].dwItemId = -1;
		}
		ptClient->ptNextInGame = ptGame->ptClientList;
		ptGame->ptClientList = ptClient;
		nKey = (BYTE)dwClientId;
#line 831
		FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
		ptClient->ptSrvNext = sgptGlobalClient[nKey];
		sgptGlobalClient[nKey] = ptClient;
		LeaveCriticalSection(&sgtGlobalClientLock);
		nKey = (BYTE)StringPackHash(szName);
#line 838
		FogEnterCriticalSection(&sgtGlobalClientByNameLock, __LINE__);
		ptClient->ptSrvByNameNext = sgptGlobalClientByName[nKey];
		sgptGlobalClientByName[nKey] = ptClient;
		LeaveCriticalSection(&sgtGlobalClientByNameLock);
		ptGame->nNumClients++;
		GameLog(6, "[CLIENT]  ClientAddToGame:       Added client %d '%s' to game %d '%s'", dwClientId, szName, ptGame->wGameId, ptGame->szGameName);
		return ptClient;
	}
	GameLog(6, "[CLIENT]  ClientAddToGame:       Couldn't add client %d '%s' to full game %d '%s'", dwClientId, szName, ptGame->wGameId, ptGame->szGameName);
	return NULL;
}

void __fastcall ClientsInitGame(GAME *ptGame)
{
	ptGame->nNumClients = 0;
	ptGame->ptClientList = NULL;
	if (ptEventCallbackTable && ptEventCallbackTable->fpNewDatabaseGame)
		ptGame->dwDatabase = ((PFNNEWDATABASEGAME)ptEventCallbackTable->fpNewDatabaseGame)();
}

void __fastcall ClientUpdateSummary(CLIENT *ptClient, BYTE *pbOut)
{
	BYTE abColors[16];
	BYTE abGfx[16];
	BYTE abUnused[16];
	BYTE *pbSummary;
	UNIT *hUnit;
	DWORD dwClassId;
	DWORD dwMode;
	WORD wFlags;
	BYTE bLevel;
	BYTE bEmblemIcon;
	BYTE bEmblemColor1;
	BYTE bEmblemColor2;
	BOOL bBadLevel;
	BOOL bBadClass;
	BOOL bBadFlags;
	BOOL bBadLength;
	int i;

	pbSummary = pbOut;
	D2QSSocketWriteSevenBitPair(pbOut, 10);
	pbOut += 2;
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit == NULL)
		return;
	bLevel = (BYTE)StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	dwClassId = UnitGetClass(hUnit);
	memset(abGfx, 255, sizeof(abGfx));
	INVENTORYWriteSaveHeaderItems(hUnit, abGfx, abUnused);
	SMemCopy(pbOut, abGfx, 11);
	pbOut[11] = (BYTE)dwClassId < 7 ? (BYTE)dwClassId + 1 : 1;
	memset(abColors, 255, sizeof(abColors));
	INVENTORYWriteSaveHeaderItems(hUnit, abUnused, abColors);
	for (i = 0; i < 16; i++)
	{
		if (!abColors[i])
			abColors[i] = 255;
	}
	SMemCopy((pbOut + 12), abColors, 11);
	pbOut[23] = (bLevel > 0 && bLevel <= 99) ? bLevel : 1;
	dwMode = UnitGetMode(hUnit);
	wFlags = ptClient->wFlags;
	if ((dwMode == 17 || dwMode == 0) && (wFlags & 4))
		wFlags |= 8;
	else
		wFlags &= ~8;
	D2QSSocketWriteSevenBitPair(pbOut + 24, wFlags);
	D2QSSocketWriteSevenBitPair(pbOut + 26, ptClient->wGuildFlags);
	bEmblemIcon = ptClient->abGuildEmblem[0];
	bEmblemColor1 = ptClient->abGuildEmblem[1];
	bEmblemColor2 = ptClient->abGuildEmblem[2];
	if (!bEmblemIcon)
		bEmblemIcon = 255;
	if (!bEmblemColor1)
		bEmblemColor1 = 255;
	if (!bEmblemColor2)
		bEmblemColor2 = 255;
	pbOut[28] = bEmblemIcon;
	pbOut[29] = bEmblemColor1;
	pbOut[30] = bEmblemColor2;
	*(DWORD *)(pbOut + 31) = ptClient->dwGuildTag;
	bBadLevel = bLevel < 1 || bLevel > 99;
	bBadClass = (BYTE)dwClassId >= 7;
	bBadFlags = (wFlags & 1) || (wFlags & 2) || (wFlags & 16);
	bBadLength = SStrLen((const char *)pbSummary) != 33;
	if (bBadLevel || bBadClass || bBadFlags || bBadLength)
		*pbSummary = 0;
}

/* STAND-IN: dead function: no caller in 1.10 (no live function has its line 975), dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall ClientReadGfx(CLIENT *ptClient, UNIT *hUnit, BYTE *pbOut, DWORD nSize)
{
	BYTE abUnused[16];

#line 975
	D2ASSERT(nSize >= 16 && hUnit);
	memset(pbOut, 255, 16);
	INVENTORYWriteSaveHeaderItems(hUnit, pbOut, abUnused);
}

/* STAND-IN: dead function: no caller in 1.10 (no live function has its line 986), dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall ClientReadColors(CLIENT *ptClient, UNIT *hUnit, BYTE *pbOut, DWORD nSize)
{
	BYTE abUnused[16];

#line 986
	D2ASSERT(nSize >= 16 && hUnit);
	memset(pbOut, 255, 16);
	INVENTORYWriteSaveHeaderItems(hUnit, abUnused, pbOut);
}

void __fastcall ClientsRemove(GAME *ptGame, DWORD dwClientId, BOOL fReport)
{
	char szName[16];
	int nKey;
	CLIENT *ptSrvClient;
	CLIENT *ptPrev;
	CLIENT *ptClient;
	UNIT *hUnit;
	GAMEROOM *hRoom;
	__int64 nExperience;
	DWORD wClass;
	DWORD dwLevel;
	CLIENTNODE178 *ptNode;

#line 1205
	D2ASSERT(ptGame);
	ptClient = ClientsFindInGame(ptGame, dwClientId);
	if (ptClient)
		ClientUpdateSummary(ptClient, ptClient->uSummary.abSummary);
	if (fReport == TRUE)
		GameSaveClientAndReport(ClientsFindInGame(ptGame, dwClientId), ptGame);
	nKey = (BYTE)dwClientId;
	szName[0] = 0;
	if (sgfClientLists)
	{
#line 1273
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	ptPrev = sgptGlobalClient[nKey];
	if (ptPrev)
	{
		if (ptPrev->dwClientId == dwClientId)
		{
			strcpy(szName, ptPrev->szName);
			sgptGlobalClient[nKey] = ptPrev->ptSrvNext;
		}
		else
		{
			ptSrvClient = sgptGlobalClient[nKey];
			while (ptSrvClient->ptSrvNext->dwClientId != dwClientId)
				ptSrvClient = ptSrvClient->ptSrvNext;
#line 1285
			D2ASSERT(ptSrvClient->ptSrvNext);
			strcpy(szName, ptSrvClient->ptSrvNext->szName);
			ptSrvClient->ptSrvNext = ptSrvClient->ptSrvNext->ptSrvNext;
		}
	}
	LeaveCriticalSection(&sgtGlobalClientLock);
	}
	ptClient = NULL;
	ptPrev = ptGame->ptClientList;
	if (ptPrev)
	{
		if (ptPrev->dwClientId == dwClientId)
		{
			ptClient = ptPrev;
			ptGame->ptClientList = ptClient->ptNextInGame;
		}
		else
		{
			for (; ptPrev->ptNextInGame->dwClientId != dwClientId; ptPrev = ptPrev->ptNextInGame)
				;
			ptClient = ptPrev->ptNextInGame;
			ptPrev->ptNextInGame = ptClient->ptNextInGame;
		}
	}
	if (sgfClientLists)
	{
	nKey = (BYTE)StringPackHash(szName);
#line 1313
	FogEnterCriticalSection(&sgtGlobalClientByNameLock, __LINE__);
	if (sgptGlobalClientByName[nKey])
	{
	if (!SStrCmpI(sgptGlobalClientByName[nKey]->szName, szName, 16))
		sgptGlobalClientByName[nKey] = sgptGlobalClientByName[nKey]->ptSrvByNameNext;
	else
	{
		ptSrvClient = sgptGlobalClientByName[nKey];
#line 1331
		D2ASSERT(ptSrvClient->ptSrvByNameNext);
		while (SStrCmpI(ptSrvClient->ptSrvByNameNext->szName, szName, 16))
		{
			ptSrvClient = ptSrvClient->ptSrvByNameNext;
			if (ptSrvClient->ptSrvByNameNext == NULL)
				break;
		}
		if (ptSrvClient->ptSrvByNameNext)
			ptSrvClient->ptSrvByNameNext = ptSrvClient->ptSrvByNameNext->ptSrvByNameNext;
	}
	}
	LeaveCriticalSection(&sgtGlobalClientByNameLock);
	}
	if (ptClient == NULL)
	{
		GameLog(6, "[CLIENT]  ClientRemoveFromGame:  *** Can't find client %d to remove from game %d '%s' ***", dwClientId, ptGame->wGameId, ptGame->szGameName);
		return;
	}
	GameSendRosterRemoveToAll(ptGame, ptClient);
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit)
	{
		nExperience = StatsUnitGetBaseValue(hUnit, STATS_EXPERIENCE, 0);
		wClass = UnitGetClass(hUnit);
		dwLevel = StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0);
		PartyRemovePlayer(ptGame, hUnit);
		PlayerPetsFree(ptGame, hUnit);
		SUnitProxyPlayerLeft(ptGame, hUnit);
		QuestsPlayerDropped(ptGame, hUnit);
		PlrTradeLeave(ptGame, hUnit);
		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom)
			DungeonRoomAddNode(hRoom, UnitGetType(hUnit), UnitGetId(hUnit));
		SUnitFree(ptClient->ptGame, hUnit);
		DungeonRoomSwitch(hRoom, NULL);
		DungeonRoomChangeLevel(hRoom, NULL);
		if (ptEventCallbackTable)
		{
#line 1436
			D2ASSERTCODE(ptEventCallbackTable->fpLeaveGame);
			if (ptEventCallbackTable->fpLeaveGame)
				ptEventCallbackTable->fpLeaveGame(&ptClient->dwDatabase, ptGame->wGameId, wClass, dwLevel, nExperience, ptClient->wFlags, ptClient->szName, ptClient->uSummary.abSummary, ptClient->dwDataRequested, 0, 0, ptClient->szAccount, ptClient->dwTokenResult, ptClient->adwField158New);
			GameLog(6, "[SERVER]  ClientRemoveFromGame:  save and remove client %d '%s' from game %d '%s'%s", ptClient->dwClientId, ptClient->szName, ptGame->wGameId, ptGame->szGameName, ptClient->dwDataRequested ? " (and unlock character)" : "(don't unlock character)");
		}
	}
	else
	{
		if (ptEventCallbackTable)
		{
			ptClient->uSummary.abSummary[0] = 0;
#line 1469
			D2ASSERTCODE(ptEventCallbackTable->fpLeaveGame);
			if (ptEventCallbackTable->fpLeaveGame)
				ptEventCallbackTable->fpLeaveGame(&ptClient->dwDatabase, ptGame->wGameId, 0, 0, 0, 0, ptClient->szName, ptClient->uSummary.abSummary, ptClient->dwDataRequested, 0, 0, ptClient->szAccount, ptClient->dwTokenResult, ptClient->adwField158New);
		}
		GameLog(6, "[SERVER]  ClientRemoveFromGame:  no HUNIT to save for client %d '%s' from game %d '%s'%s", ptClient->dwClientId, ptClient->szName, ptGame->wGameId, ptGame->szGameName, ptClient->dwDataRequested ? " (but unlock character)" : "(don't unlock character)");
	}
	if (ptClient->hRoom)
		LevelRemoveClientNear(ptClient->hRoom, ptClient);
	if (ptClient->pbBuffer)
	{
#line 1501
		D2FREEPOOL(ptClient->ptGame->pMemPool, ptClient->pbBuffer);
		ptClient->pbBuffer = NULL;
	}
	GameLog(6, "[SERVER]  ClientRemoveFromGame: Disconnect %d '%s'", ptClient->dwClientId, ptClient->szName);
	while (ptClient->ptFreeNodes)
	{
		ptNode = ptClient->ptFreeNodes;
		ptClient->ptFreeNodes = ptNode->ptNext;
#line 1515
		D2FREEPOOL(NULL, ptNode);
	}
#line 1518
	D2FREEPOOL(ptClient->ptGame->pMemPool, ptClient);
	ptGame->nNumClients--;
}

void __fastcall ClientsFreeAll(GAME *ptGame)
{
	CLIENT *ptClient;
	CLIENT *ptNext;

	for (ptNext = ptGame->ptClientList; ptNext; )
	{
		ptClient = ptNext;
		ptNext = ptClient->ptNextInGame;
#line 1533
		D2FREEPOOL(ptGame->pMemPool, ptClient);
	}
}

static void __fastcall ClientChangeRoom(CLIENT *ptClient, GAMEROOM *hRoomNew)
{
	GAMEROOM *hRoomOld;
	GAMEROOM **phOldNear;
	int nOldNear;
	GAMEROOM **phNewNear;
	int nNewNear;
	int i;
	int j;
	DWORD dwLevelId;
	DWORD dwBits;

	if (ptClient == NULL || ptClient->ptGame == NULL)
		return;
	hRoomOld = ptClient->hRoom;
	if (hRoomOld == hRoomNew)
		return;
	DungeonRoomSwitch(hRoomOld, hRoomNew);
	DungeonRoomChangeLevel(hRoomOld, hRoomNew);
	phNewNear = NULL;
	nNewNear = 0;
	if (hRoomNew)
		DungeonRoomGetNear(hRoomNew, &phNewNear, &nNewNear);
	phOldNear = NULL;
	nOldNear = 0;
	if (hRoomOld)
		DungeonRoomGetNear(hRoomOld, &phOldNear, &nOldNear);
	for (i = 0; i < nNewNear; i++)
	{
		for (j = 0; j < nOldNear; j++)
			if (phNewNear[i] == phOldNear[j])
				break;
		if (j >= nOldNear)
			LevelRoomEnterView(ptClient->ptGame, phNewNear[i], ptClient);
	}
	for (i = 0; i < nOldNear; i++)
	{
		for (j = 0; j < nNewNear; j++)
			if (phOldNear[i] == phNewNear[j])
				break;
		if (j >= nNewNear)
		{
			LevelRoomLeaveView(ptClient->ptGame, phOldNear[i], ptClient);
			if (ptClient->hRoom == phOldNear[i])
				PlrModeSendUnit(ptClient->ptGame, ClientGetPlayerUnit(ptClient, FALSE), ptClient, FALSE);
		}
	}
	ptClient->hRoom = hRoomNew;
	if (hRoomNew && ptClient->hPlayerUnit)
	{
		dwLevelId = DungeonRoomGetLevelId(hRoomNew);
		dwBits = UnitGetPlayerLevelBits(ptClient->hPlayerUnit);
		dwBits |= DungeonGetPortalLevelBit(dwLevelId);
		UnitSetPlayerLevelBits(ptClient->hPlayerUnit, dwBits);
	}
}

struct CLIENTNEARENTRY
{
	UNIT		*hUnit;
	DWORD		dwDistance;
	DWORD		nNext;
};

static __inline void ClientAddNear(CLIENT *ptClient, UNIT *hNear, int nX, int nY, DWORD dwMaxNear, DWORD *pdwMaxDistance, CLIENTNEARENTRY *ptEntries)
{
	int nDeltaX;
	int nDeltaY;
	int nAbsX;
	int nAbsY;
	DWORD dwDistance;
	DWORD nPrev;
	DWORD nSlot;
	DWORD nBefore;

	if (UnitGetType(hNear) != UNIT_PLAYER)
		return;
	nDeltaX = nX - UnitReadX(hNear);
	if (nDeltaX < 0)
		nAbsX = -nDeltaX;
	else
		nAbsX = nDeltaX;
	nDeltaY = nY - UnitReadY(hNear);
	nAbsY = nDeltaY < 0 ? -nDeltaY : nDeltaY;
	dwDistance = nAbsY + nAbsX;
	if (ptClient->nNear >= dwMaxNear && dwDistance >= *pdwMaxDistance)
		return;
	nPrev = 0;
	while (ptEntries[nPrev].nNext)
	{
		if (dwDistance <= ptEntries[ptEntries[nPrev].nNext].dwDistance)
			break;
		nPrev = ptEntries[nPrev].nNext;
	}
	if (ptClient->nNear == dwMaxNear)
	{
		nBefore = 0;
		while (ptEntries[ptEntries[nBefore].nNext].nNext)
			nBefore = ptEntries[nBefore].nNext;
		nSlot = ptEntries[nBefore].nNext;
		if (ptClient->nNear && dwDistance >= ptEntries[nSlot].dwDistance)
			return;
		if (ptClient->nNear == 1)
			*pdwMaxDistance = dwDistance;
		else
			*pdwMaxDistance = ptEntries[nBefore].dwDistance;
		ptEntries[nBefore].nNext = 0;
	}
	else
	{
		nSlot = ptClient->nNear;
		ptClient->nNear++;
	}
	if (!nPrev && dwDistance < ptEntries[0].dwDistance)
	{
		if (ptClient->nNear - 1)
		{
			ptEntries[nSlot].nNext = ptEntries[0].nNext;
			ptEntries[nSlot].hUnit = ptEntries[0].hUnit;
			ptEntries[nSlot].dwDistance = ptEntries[0].dwDistance;
		}
		ptEntries[0].nNext = nSlot;
		nSlot = 0;
	}
	else
	{
		ptEntries[nSlot].nNext = ptEntries[nPrev].nNext;
		ptEntries[nPrev].nNext = nSlot;
	}
	ptEntries[nSlot].dwDistance = dwDistance;
	ptEntries[nSlot].hUnit = hNear;
	if (dwDistance > *pdwMaxDistance)
		*pdwMaxDistance = dwDistance;
}

static __inline void __fastcall ClientStoreNear(CLIENT *ptClient, CLIENTNEARENTRY *ptEntries)
{
	CLIENTNEARENTRY *ptEntry;

	ptEntry = ptEntries;
	ptClient->nNear = 0;
	do
	{
		ptClient->atNear[ptClient->nNear].bType = (BYTE)UnitGetType(ptEntry->hUnit);
		ptClient->atNear[ptClient->nNear].dwUnitId = UnitGetId(ptEntry->hUnit);
		ptClient->atNear[ptClient->nNear].wX = (WORD)UnitReadX(ptEntry->hUnit);
		ptClient->atNear[ptClient->nNear].wY = (WORD)UnitReadY(ptEntry->hUnit);
		ptClient->nNear++;
		ptEntry = &ptEntries[ptEntry->nNext];
	}
	while (ptEntry->nNext);
}

void __fastcall ClientUpdateNearPlayers(CLIENT *ptClient, DWORD dwMaxNear)
{
	GAMEROOM **phRoom;
	int dwNumRooms;
	UNIT *hUnit;
	int nX;
	int nY;
	DWORD dwMaxDistance;
	DWORD i;
	CLIENTNEARENTRY atEntry[55];

#line 1777
	D2ASSERT(ptClient->hRoom);
	DungeonRoomGetNear(ptClient->hRoom, &phRoom, &dwNumRooms);
#line 1779
	D2ASSERT(phRoom);
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit == NULL)
		return;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	dwMaxDistance = 0;
	ptClient->nNear = 0;
	atEntry[0].nNext = 0;
	atEntry[0].dwDistance = 0;
	for (i = 0; i < dwNumRooms; i++)
	{
		for (hUnit = phRoom[i]->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
			ClientAddNear(ptClient, hUnit, nX, nY, dwMaxNear, &dwMaxDistance, atEntry);
	}
	ClientStoreNear(ptClient, atEntry);
}

void __fastcall ClientUpdateRoom(GAME *ptGame, CLIENT *ptClient)
{
	GAMEROOM *hRoom;
	GAMEROOM *hPathRoom;
	UNIT *hUnit;
	DWORD dwLevelOld;
	DWORD dwLevelNew;

	if (ptGame == NULL || ptClient == NULL)
		return;
	hRoom = ptClient->hRoom;
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit == NULL)
		return;
	hPathRoom = UnitGetPathRoom(hUnit);
	LevelSendNearRemovals(hRoom, ptClient);
	LevelSendNearUnits(ptGame, hRoom, ptClient);
	StatsUnitCallChangedAll(hUnit, hUnit, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	if (UnitReadFlag(hUnit, 2097152))
	{
		ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, TRUE);
		ITEMSModeRefreshItems(ptGame, hUnit, TRUE);
	}
	ptClient->dwUpdateFrames++;
	if (hRoom != hPathRoom)
	{
		dwLevelOld = DungeonRoomGetLevelId(hRoom);
		dwLevelNew = DungeonRoomGetLevelId(hPathRoom);
		if (dwLevelOld != dwLevelNew)
		{
			QuestsLevelChange(ptGame, dwLevelOld, dwLevelNew, hUnit);
			SUnitProxyChangeLevel(ptGame, hUnit, dwLevelOld, dwLevelNew);
		}
		ClientChangeRoom(ptClient, hPathRoom);
	}
	ArenaSendTagsToClient(ptGame, ptClient);
	if (UnitGetPathRoom(hUnit))
		UnitRoomAddToChangedList(hUnit);
}

BOOL __fastcall ClientsIsInGame(GAME *ptGame, DWORD dwClientId)
{
	CLIENT *ptClient;

	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptClient->ptNextInGame)
		if (ptClient->dwClientId == dwClientId)
			return TRUE;
	return FALSE;
}

void __fastcall ClientSetRoom(CLIENT *ptClient, GAMEROOM *hRoom)
{
#line 1919
	D2ASSERT(ptClient);
	if (hRoom != ptClient->hRoom)
		ClientChangeRoom(ptClient, hRoom);
	ptClient->hRoom = hRoom;
}

/* STAND-IN: dead function: no caller in 1.10 (no live function has its line 1934), dropped by the link; 1.14d still has it here (00538230, 0053a280): the lines from 1951 to 2565 of 1.14d are 32 more than 1.10's, here too */
GAMEROOM *__fastcall ClientGetRoom(CLIENT *ptClient)
{
#line 1934
	D2ASSERT(ptClient);
	return ptClient->hRoom;
}

void __fastcall ClientSetLifeManaUnit(CLIENT *ptClient, UNIT *hUnit)
{
#line 1966
	D2ASSERT(ptClient);
	if (hUnit == NULL)
	{
		ptClient->dwFlags &= ~2;
		return;
	}
	ptClient->dwField150Type = UnitGetType(hUnit);
	ptClient->dwField150Id = UnitGetId(hUnit);
	ptClient->dwFlags |= 2;
}

BYTE __fastcall ClientGetAct(CLIENT *ptClient)
{
#line 1983
	D2ASSERT(ptClient);
	return ptClient->bAct;
}

void __fastcall ClientSetAct(CLIENT *ptClient, BYTE bAct)
{
#line 1994
	D2ASSERT(ptClient);
#line 1995
	D2ASSERT(bAct < NUM_ACTS);
	ptClient->bAct = bAct;
}

void __fastcall ClientSetDataRequested(CLIENT *ptClient)
{
#line 2005
	D2ASSERT(ptClient);
	ptClient->dwDataRequested = TRUE;
}

DWORD __fastcall ClientGetChecksum(CLIENT *ptClient)
{
#line 2015
	D2ASSERT(ptClient);
	return ptClient->dwChecksum;
}

void __fastcall ClientSetChecksum(CLIENT *ptClient, DWORD dwValue)
{
#line 2026
	D2ASSERT(ptClient);
	ptClient->dwChecksum = dwValue;
}

/* STAND-IN: dead function: no caller in 1.10 (no live function has its line 2038), dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
BYTE __fastcall ClientGetSaveAct(CLIENT *ptClient)
{
#line 2038
	D2ASSERT(ptClient);
	return ptClient->bSaveAct;
}

/* STAND-IN: dead function: no caller in 1.10 (no live function has its line 2050), dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall ClientSetSaveAct(CLIENT *ptClient, BYTE bAct)
{
#line 2050
	D2ASSERT(ptClient);
	ptClient->bSaveAct = bAct;
}

/* STAND-IN: dead function: no caller in 1.10 (a call would stay: too large to be expanded; SUnitSendNewToClient, which calls it, is dropped as well), dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall ClientUnitEntered(CLIENT *ptClient, UNIT *hUnit)
{
	void __fastcall SUnitMsgSendUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient);
	GAME *ptGame;
	GAMEROOM *hRoom;
	GAMEROOM **phClientRooms;
	int nRooms;
	DWORD i;

	ptGame = ptClient->ptGame;
	if (hUnit == ClientGetPlayerUnit(ptClient, FALSE))
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
#line 2075
	D2ASSERT(ptClient->hRoom);
	DungeonRoomGetNear(ptClient->hRoom, &phClientRooms, &nRooms);
	for (i = 0; i < nRooms; i++)
	{
#line 2080
		D2ASSERT(phClientRooms[i]);
		if (hRoom == phClientRooms[i])
			return;
	}
	SUnitMsgSendUnit(ptGame, hUnit, ptClient);
}

/* STAND-IN: dead function: no caller in 1.10 (a call would stay: too large to be expanded), dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall ClientUnitLeft(CLIENT *ptClient, UNIT *hUnit)
{
	void __fastcall SUnitMsgSendRemove(UNIT *hUnit, CLIENT *ptClient);
	GAMEROOM *hRoom;
	GAMEROOM **phClientRooms;
	int nRooms;
	DWORD i;

#line 2099
	D2ASSERT(ptClient);
	hRoom = UnitGetPathRoom(hUnit);
#line 2105
	D2ASSERT(ptClient->hRoom);
	DungeonRoomGetNear(ptClient->hRoom, &phClientRooms, &nRooms);
	for (i = 0; i < nRooms; i++)
	{
#line 2110
		D2ASSERT(phClientRooms[i]);
		if (hRoom == phClientRooms[i])
			return;
	}
	SUnitMsgSendRemove(hUnit, ptClient);
}

DWORD __fastcall ClientGetId(CLIENT *ptClient)
{
#line 2128
	D2ASSERT(ptClient);
	return ptClient->dwClientId;
}

DWORD __fastcall ClientGetSaveField34(CLIENT *ptClient)
{
	return 0xFFFFFFFF;
}

void __fastcall GuildsClientCreated(CLIENT *ptClient, int nRank, BOOL fNew)
{
}

void __fastcall ClientNothing(CLIENT *ptClient)
{
}

DWORD __fastcall ClientGetClass(CLIENT *ptClient)
{
#line 2200
	D2ASSERT(ptClient);
	return ptClient->bClass;
}

void __fastcall ClientSetClass(CLIENT *ptClient, DWORD dwClass)
{
	ptClient->bClass = (BYTE)dwClass;
}

void __fastcall ClientSetFlags(CLIENT *ptClient, WORD wFlags)
{
	ptClient->wFlags = wFlags;
}

DWORD __fastcall ClientGetFlags(CLIENT *ptClient)
{
	return ptClient->wFlags;
}

void __fastcall ClientChangeFlags(CLIENT *ptClient, WORD wMask, BOOL bSet)
{
	if (bSet)
		ptClient->wFlags |= wMask;
	else
		ptClient->wFlags &= ~wMask;
}

DWORD __fastcall ClientTestFlags(CLIENT *ptClient, WORD wMask)
{
	return ptClient->wFlags & wMask;
}

void __fastcall ClientSetStep(CLIENT *ptClient, int nAct, int nDifficulty)
{
	int nActs;
	WORD *pwFlags;

	if (ptClient->wFlags & 32)
		nActs = 5;
	else
		nActs = 4;
	if (nAct + nDifficulty * nActs < (((BYTE *)&ptClient->wFlags)[1] & 31))
		return;
	pwFlags = &ptClient->wFlags;
	*pwFlags = (WORD)(((nAct + nDifficulty * nActs) << 8) | (*pwFlags & 57599));
}

void __fastcall ClientSetState(CLIENT *ptClient, DWORD dwState)
{
#line 2387
	D2ASSERT(ptClient);
	ptClient->dwState = dwState;
}

void __fastcall ClientSetField42c(CLIENT *ptClient, DWORD dwValue)
{
#line 2398
	D2ASSERT(ptClient);
	ptClient->dwField42cNew = dwValue;
}

/* STAND-IN: dead function: no caller in 1.10 (no live function has its line 2409), dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
DWORD __fastcall ClientGetField42c(CLIENT *ptClient)
{
#line 2409
	D2ASSERT(ptClient);
	return ptClient->dwField42cNew;
}

void __fastcall ClientSetSaveField2c(CLIENT *ptClient, DWORD dwValue)
{
#line 2420
	D2ASSERT(ptClient);
	ptClient->dwSaveField2c = dwValue;
}

DWORD __fastcall ClientGetSaveField2c(CLIENT *ptClient)
{
#line 2431
	D2ASSERT(ptClient);
	return ptClient->dwSaveField2c;
}

GAME * __fastcall ClientGetGame(CLIENT *ptClient)
{
#line 2442
	D2ASSERT(ptClient);
	return ptClient->ptGame;
}

BOOL __fastcall ClientSeesUnit(UNIT *hUnit, CLIENT *ptClient)
{
	GAMEROOM *hRoom;
	DWORD i;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	{
		CLIENT **phClients = hRoom->phClients;
		DWORD n = hRoom->nNumClients;
		for (i = 0; i < n; i++)
			if (phClients[i] == ptClient)
				return TRUE;
	}
	return FALSE;
}

char * __fastcall ClientGetName(CLIENT *ptClient)
{
#line 2509
	D2ASSERT(ptClient);
	return ptClient->szName;
}

/* STAND-IN: dead function: no caller in 1.10 (no live function has its line 2519), dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall ClientSetSeesOtherTags(CLIENT *ptClient, BOOL fSees)
{
#line 2519
	D2ASSERT(ptClient);
	if (fSees)
	{
		if (!(ptClient->dwFlags & 4))
			ArenaSendTagsOnJoin(ptClient->ptGame, ptClient);
		ptClient->dwFlags |= 4;
	}
	else
		ptClient->dwFlags &= ~4;
}

DWORD __fastcall ClientTestSeesOtherTags(CLIENT *ptClient)
{
#line 2533
	D2ASSERT(ptClient);
	if (ptClient->dwFlags & 4)
		return TRUE;
	return FALSE;
}

BYTE __fastcall ClientGetCharTemplate(CLIENT *ptClient)
{
#line 2545
	D2ASSERT(ptClient);
	return ptClient->bCharTemplate;
}

BOOL __fastcall ClientsIsInState(DWORD dwClientId, DWORD dwState)
{
	CLIENT *ptClient;
	BOOL bResult;

	if (!sgfClientLists)
		return FALSE;
	bResult = FALSE;
#line 2562
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	for (ptClient = sgptGlobalClient[(BYTE)dwClientId]; ptClient; ptClient = ptClient->ptSrvNext)
		if (ptClient->dwClientId == dwClientId)
		{
			bResult = ptClient->dwState == dwState;
			break;
		}
	LeaveCriticalSection(&sgtGlobalClientLock);
	return bResult;
}

void __fastcall ClientsUpdatePing(DWORD dwClientId, DWORD dwTick, DWORD dwDelay)
{
	GAME *ptGame;
	CLIENT *ptClient;
	DWORD dwNow;
	int nPings;
	int i;
	ULONGLONG ullSum;
	__int64 nTotal;
	int nKey;

	ptGame = GameLockByClient(dwClientId);
	if (ptGame)
	{
		for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptClient->ptNextInGame)
			if (ptClient->dwClientId == dwClientId)
		{
			dwNow = GetTickCount();
			ptClient->adwPing[ptClient->nPings & 15] = dwNow - dwTick - dwDelay;
			ullSum = 0;
			ptClient->nPings++;
			if ((int)ptClient->nPings > 16)
				nPings = 16;
			else
				nPings = ptClient->nPings;
			for (i = 0; i < nPings; i++)
				ullSum += ptClient->adwPing[i];
			ptClient->nPingAverage = ullSum / nPings;
			SCmdSendPing(ptClient, dwTick);
			ptClient->dwTick = dwNow;
			break;
		}
		GameUnlock(ptGame);
		return;
	}
	if (!sgfClientLists)
		return;
	nKey = (BYTE)dwClientId;
#line 2642
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	for (ptClient = sgptGlobalClient[nKey]; ptClient; ptClient = ptClient->ptSrvNext)
		if (ptClient->dwClientId == dwClientId)
		{
			DWORD dwNow2;

			dwNow2 = GetTickCount();
			if (ptClient->nPings < 10)
			{
				nTotal = ptClient->nPingAverage * ptClient->nPings;
				ptClient->nPings++;
				ptClient->nPingAverage = (nTotal + (int)(dwNow2 - dwTick - dwDelay)) / ptClient->nPings;
			}
			SCmdSendPing(ptClient, dwTick);
			ptClient->dwTick = dwNow2;
			ptClient->nPings++;
			break;
		}
	LeaveCriticalSection(&sgtGlobalClientLock);
}

BOOL __fastcall ClientsIdIsFree(DWORD dwClientId, char *pszName)
{
	CLIENT *ptClient;
	BOOL bFree;

	if (!sgfClientLists)
		return TRUE;
	bFree = TRUE;
#line 2686
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	for (ptClient = sgptGlobalClient[(BYTE)dwClientId]; ptClient && bFree; ptClient = ptClient->ptSrvNext)
		if (ptClient->dwClientId == dwClientId)
		{
			if (pszName)
				SStrCopy(pszName, ptClient->szName, 16);
			bFree = FALSE;
		}
	LeaveCriticalSection(&sgtGlobalClientLock);
	return bFree;
}

DWORD __fastcall ClientsGetIdByName(const char *szName)
{
	CLIENT *ptClient;
	DWORD dwClientId;
	int nKey;

	dwClientId = 0;
	nKey = (BYTE)StringPackHash(szName);
#line 2713
	FogEnterCriticalSection(&sgtGlobalClientByNameLock, __LINE__);
	for (ptClient = sgptGlobalClientByName[nKey]; ptClient && !dwClientId; ptClient = ptClient->ptSrvByNameNext)
		if (!SStrCmpI(ptClient->szName, szName, 16))
			dwClientId = ptClient->dwClientId;
	LeaveCriticalSection(&sgtGlobalClientByNameLock);
	return dwClientId;
}

BOOL __fastcall ClientsNameIsFree(const char *szName, char *pszName)
{
	CLIENT *ptClient;
	BOOL bFree;
	int nKey;

	bFree = TRUE;
	nKey = (BYTE)StringPackHash(szName);
#line 2737
	FogEnterCriticalSection(&sgtGlobalClientByNameLock, __LINE__);
	for (ptClient = sgptGlobalClientByName[nKey]; ptClient; ptClient = ptClient->ptSrvByNameNext)
		if (!SStrCmpI(ptClient->szName, szName, 16))
		{
			if (pszName)
				SStrCopy(pszName, ptClient->szName, 16);
			bFree = FALSE;
			break;
		}
	LeaveCriticalSection(&sgtGlobalClientByNameLock);
	return bFree;
}

BOOL __fastcall ClientsAppendData(DWORD dwClientId, const BYTE *pbData, int nSize, int nTotalSize, BOOL fDataRequested, DWORD dwUnused6, DWORD dwUnused7)
{
	CLIENT *ptClient;
	BOOL bDone;
	BYTE *pbDst;

	bDone = FALSE;
	if (!sgfClientLists)
		return FALSE;
#line 2780
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	for (ptClient = sgptGlobalClient[(BYTE)dwClientId]; ptClient; ptClient = ptClient->ptSrvNext)
		if (ptClient->dwClientId == dwClientId)
		{
			if (!ptClient->nOpenSize)
			{
#line 2788
				pbDst = ptClient->pbBuffer = (BYTE *)D2ALLOCPOOL(ptClient->ptGame->pMemPool, nTotalSize);
			}
			else
				pbDst = ptClient->pbBuffer + ptClient->nOpenSize;
#line 2793
			D2ASSERT(ptClient->nOpenSize + nSize <= nTotalSize);
			memcpy(pbDst, pbData, nSize);
			ptClient->nOpenSize += nSize;
			ptClient->dwDataRequested = fDataRequested;
			if (ptClient->nOpenSize == nTotalSize)
			{
				ptClient->dwFlags |= 8;
				ptClient->dwChecksum = PlrSaveComputeChecksum((SAVE2HEADER *)ptClient->pbBuffer, ptClient->nOpenSize);
				GameLog(7, "[LOAD]   CKSUM:%08X len:%-4d %s", ptClient->dwChecksum, ptClient->nOpenSize, ptClient->szName);
				bDone = TRUE;
			}
			break;
		}
	LeaveCriticalSection(&sgtGlobalClientLock);
	return bDone;
}

BYTE * __fastcall ClientGetBuffer(CLIENT *ptClient)
{
#line 2829
	D2ASSERT(ptClient);
	return ptClient->pbBuffer;
}

int __fastcall ClientGetBufferUsed(CLIENT *ptClient)
{
#line 2839
	D2ASSERT(ptClient);
	return ptClient->nOpenSize;
}

void __fastcall ClientSetBuffer(CLIENT *ptClient, const BYTE *pbData, int nSize)
{
#line 2849
	D2ASSERT(ptClient);
	if (ptClient->nOpenSize != nSize || ptClient->pbBuffer)
	{
		if (ptClient->pbBuffer)
		{
#line 2854
			D2FREEPOOL(ptClient->ptGame->pMemPool, ptClient->pbBuffer);
		}
#line 2856
		ptClient->pbBuffer = (BYTE *)D2ALLOCPOOL(ptClient->ptGame->pMemPool, nSize);
		ptClient->nOpenSize = nSize;
	}
	memcpy(ptClient->pbBuffer, pbData, nSize);
}

void __fastcall ClientFreeBuffer(CLIENT *ptClient)
{
#line 2869
	D2ASSERT(ptClient);
	if (ptClient->pbBuffer)
	{
#line 2872
		D2FREEPOOL(ptClient->ptGame->pMemPool, ptClient->pbBuffer);
		ptClient->pbBuffer = NULL;
	}
	ptClient->nOpenSize = 0;
	ptClient->dwBufferSent = 0;
	ptClient->dwSendDelay = 0;
	ptClient->dwFlags &= ~16;
}

void __fastcall ClientSetDataSending(CLIENT *ptClient)
{
#line 2889
	D2ASSERT(ptClient);
	ptClient->dwSendDelay = 5;
	ptClient->dwBufferSent = 0;
	ptClient->dwFlags |= 16;
}

DWORD __fastcall ClientTestDataSending(CLIENT *ptClient)
{
#line 2902
	D2ASSERT(ptClient);
	if ((ptClient->dwFlags & 16) && ptClient->pbBuffer)
		return TRUE;
	return FALSE;
}

void __fastcall ClientSetHost(CLIENT *ptClient)
{
#line 2919
	D2ASSERT(ptClient);
	ptClient->dwFlags |= 32;
}

DWORD __fastcall ClientIsHost(CLIENT *ptClient)
{
#line 2930
	D2ASSERT(ptClient);
	if (ptClient->dwFlags & 32)
		return TRUE;
	return FALSE;
}

CLIENT * __fastcall ClientsGetFirst(GAME *ptGame)
{
	return ptGame->ptClientList;
}

CLIENT * __fastcall ClientsGetNext(CLIENT *ptClient)
{
	return ptClient->ptNextInGame;
}

void __fastcall ClientSetPair(CLIENT *ptClient, int nIndex, int nSkillId, DWORD dwHand, DWORD dwItemId)
{
	if (ptClient)
	{
		ptClient->atHotkeys[nIndex].nSkill = nSkillId;
		ptClient->atHotkeys[nIndex].bHand = (BYTE)dwHand;
		ptClient->atHotkeys[nIndex].dwItemId = dwItemId;
	}
}

void __fastcall ClientGetPair(CLIENT *ptClient, int nIndex, int *pnSkillId, DWORD *pdwHand, DWORD *pdwItemId)
{
	if (ptClient)
	{
		*pnSkillId = ptClient->atHotkeys[nIndex].nSkill;
		*pdwHand = ptClient->atHotkeys[nIndex].bHand;
		*pdwItemId = ptClient->atHotkeys[nIndex].dwItemId;
	}
}

WORD __fastcall ClientGetGuildField(CLIENT *ptClient)
{
	return ptClient->wGuildFlags;
}

void __fastcall ClientSetGuildField(CLIENT *ptClient, WORD wValue)
{
	ptClient->wGuildFlags = wValue;
}

void __fastcall ClientGetGuildTag(CLIENT *ptClient, DWORD *pdwValue)
{
	*pdwValue = ptClient->dwGuildTag;
}

void __fastcall ClientSetGuildTag(CLIENT *ptClient, const DWORD *pdwValue)
{
	ptClient->dwGuildTag = *pdwValue;
}

void __fastcall ClientGetGuildName(CLIENT *ptClient, char *pszOut)
{
	strcpy(pszOut, ptClient->szGuildName);
}

void __fastcall ClientSetGuildName(CLIENT *ptClient, const char *pszValue)
{
	strcpy(ptClient->szGuildName, pszValue);
}

void __fastcall ClientGetGuildEmblem(CLIENT *ptClient, BYTE *pbEmblemIcon, BYTE *pbEmblemColor1, BYTE *pbEmblemColor2)
{
	*pbEmblemIcon = ptClient->abGuildEmblem[0];
	*pbEmblemColor1 = ptClient->abGuildEmblem[1];
	*pbEmblemColor2 = ptClient->abGuildEmblem[2];
}

void __fastcall ClientSetGuildEmblem(CLIENT *ptClient, BYTE bEmblemIcon, BYTE bEmblemColor1, BYTE bEmblemColor2)
{
	ptClient->abGuildEmblem[0] = bEmblemIcon;
	ptClient->abGuildEmblem[1] = bEmblemColor1;
	ptClient->abGuildEmblem[2] = bEmblemColor2;
}

void __fastcall ClientsSetExpLoss(CLIENT *ptClient, int nExpLoss)
{
#line 3094
	D2ASSERT(nExpLoss >= 0);
	ptClient->nExpLoss = nExpLoss;
}

int __fastcall ClientsGetExpLoss(CLIENT *ptClient)
{
	return ptClient->nExpLoss;
}

BYTE __fastcall ClientsGetWeaponSwitch(CLIENT *ptClient)
{
	return ptClient->bWeaponSwitch;
}

void __fastcall ClientsSetWeaponSwitch(CLIENT *ptClient, BYTE bSwitch)
{
	ptClient->bWeaponSwitch = bSwitch;
}

void __fastcall ClientQueueAppend(CLIENT *ptClient, CLIENTNODE178 *ptNode)
{
	CLIENTNODE178 *ptTail;

	ptNode->ptNext = NULL;
	ptTail = (CLIENTNODE178 *)ptClient->dwQueueTail;
	if (ptTail == NULL)
	{
		ptClient->dwQueueHead = (DWORD)ptNode;
		ptClient->dwQueueTail = (DWORD)ptNode;
		return;
	}
	ptTail->ptNext = ptNode;
	ptClient->dwQueueTail = (DWORD)ptNode;
}

void __fastcall ClientQueuePushFront(CLIENT *ptClient, CLIENTNODE178 *ptNode)
{
	ptNode->ptNext = NULL;
	if (!ptClient->dwQueueHead)
	{
		ptNode->ptNext = (CLIENTNODE178 *)ptClient->dwQueueHead;
		ptClient->dwQueueHead = (DWORD)ptNode;
		return;
	}
	ptClient->dwQueueHead = (DWORD)ptNode;
	ptClient->dwQueueTail = (DWORD)ptNode;
}

CLIENTNODE178 * __fastcall ClientQueuePop(CLIENT *ptClient)
{
	CLIENTNODE178 *ptNode;

	ptNode = (CLIENTNODE178 *)ptClient->dwQueueHead;
	if ((CLIENTNODE178 *)ptClient->dwQueueTail == ptNode)
	{
		ptClient->dwQueueTail = 0;
		ptClient->dwQueueHead = 0;
	}
	if (ptNode)
		ptClient->dwQueueHead = (DWORD)ptNode->ptNext;
	return ptNode;
}

CLIENTNODE178 * __fastcall ClientGetQueueTail(CLIENT *ptClient)
{
	return (CLIENTNODE178 *)ptClient->dwQueueTail;
}

CLIENTNODE178 * __fastcall ClientGetQueueHead(CLIENT *ptClient)
{
	return (CLIENTNODE178 *)ptClient->dwQueueHead;
}

void __fastcall ClientGetAccount(CLIENT *ptClient, char *szOut)
{
	SStrCopy(szOut, ptClient->szAccount, 50);
}

void __fastcall ClientGetTokenResult(CLIENT *ptClient, DWORD *pdwOut)
{
	*pdwOut = ptClient->dwTokenResult;
}

void __fastcall ClientGetDatabase(CLIENT *ptClient, DWORD *pdwOut)
{
	*pdwOut = ptClient->dwDatabase;
}

void __fastcall ClientSetDatabase(CLIENT *ptClient, DWORD dwDatabase)
{
	ptClient->dwDatabase = dwDatabase;
}

CLIENTSENTSTATS * __fastcall ClientGetSentStats(CLIENT *hClient)
{
#line 3272
	D2ASSERT(hClient);
	return &hClient->tSent;
}

void __fastcall ClientMarkLongMove(GAME *ptGame, UNIT *hUnit)
{
	CLIENT *ptClient;
	int i;

#line 3283
	D2ASSERT(UnitGetType (hUnit) == UNIT_PLAYER);
#line 3285
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
#line 3286
	D2ASSERT(ptClient);
	for (i = 0; i < 5; i++)
	{
		if (!ptClient->adwField380New[i] || ptGame->nFrame - ptClient->adwField380New[i] > 2250)
		{
			ptClient->adwField380New[i] = ptGame->nFrame;
			return;
		}
	}
}

BOOL __fastcall ClientLongMovesFull(GAME *ptGame, UNIT *hUnit)
{
	CLIENT *ptClient;
	int i;

#line 3301
	D2ASSERT(UnitGetType (hUnit) == UNIT_PLAYER);
#line 3303
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
#line 3304
	D2ASSERT(ptClient);
	for (i = 0; i < 5; i++)
	{
		if (!ptClient->adwField380New[i] || ptGame->nFrame - ptClient->adwField380New[i] > 2250)
			return FALSE;
	}
	return TRUE;
}

/* STAND-IN: dead function: no caller in 1.10 (no live function has their lines 3320 and 1945), dropped by the link; 1.14d still has it here (00539470) */
DWORD __fastcall ClientGetLocale(CLIENT *ptClient)
{
#line 3320
	D2ASSERT(ptClient);
	return ptClient->dwLocale;
}

UNIT *__fastcall ClientGetLifeManaUnit(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hUnit;

#line 1945
	D2ASSERT(ptClient);
	if (!(ptClient->dwFlags & 2))
		return NULL;
	hUnit = SUnitFind(ptGame, ptClient->dwField150Type, ptClient->dwField150Id);
	if (hUnit)
	{
		if (ClientSeesUnit(hUnit, ptClient))
			return hUnit;
		hUnit = NULL;
	}
	ptClient->dwFlags &= ~2;
	return hUnit;
}

/* STAND-IN: dead function: no caller in 1.10 (a call would stay: too large to be expanded), dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall ClientChangeClass(CLIENT *ptClient, DWORD dwClass)
{
	UNIT *hUnit;
	GAMEROOM *hRoom;
	GAME *ptGame;
	int nX;
	int nY;

#line 2354
	D2ASSERT(ptClient);
	ptClient->bClass = (BYTE)dwClass;
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	hRoom = UnitGetPathRoom(hUnit);
	ptClient->bClass = (BYTE)dwClass;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	ptGame = ptClient->ptGame;
	DungeonRoomAddNode(UnitGetPathRoom(hUnit), UnitGetType(hUnit), UnitGetId(hUnit));
	SUnitFree(ptGame, hUnit);
	ClientLoadCharacter(ptClient, ptGame, 0, (DWORD)hRoom, nX, nY);
	ClientPlacePlayer(ptClient, ptClient->hPlayerUnit, ptGame, hRoom, nX, nY);
	ptClient->dwFlags &= ~1;
	if (hRoom != ptClient->hRoom)
		ClientChangeRoom(ptClient, hRoom);
	ptClient->hRoom = hRoom;
}
