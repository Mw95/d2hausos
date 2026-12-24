#define D2_THIS_FILE "C:\\Src\\Diablo2\\Source\\D2Game\\GAME\\Clients.cpp"
#include <stdio.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "../D2HELL/CRC.h"
#include "Arena.h"
#include "Clients.h"
#include "Event.h"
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
#include "../GUILDS/Guilds.h"
#include "../SKILLS/SkillNec.h"
#include "Fog.imports.h"

typedef void (__fastcall *PFNLEAVEGAMEDB)(DWORD *pdwDatabase, DWORD dwGameId, WORD wClass, DWORD dwLevel, __int64 nExperience, WORD wFlags, const char *pszName, BYTE *pbSummary, DWORD dwUnlock, DWORD dwUnused1, DWORD dwUnused2, const char *pszAccount, DWORD dwTokenResult, DWORD *pdwField158);

static CLIENTBUCKETS sgptGlobalClient = { 0 };
static CRITICAL_SECTION sgtGlobalClientByNameLock = { 0 };
static CLIENTBUCKETS sgptGlobalClientByName = { 0 };
static CRITICAL_SECTION sgtGlobalClientLock = { 0 };

struct CLIENTCOORD
{
	int		nX;
	int		nY;
};

void __fastcall ClientChangeRoom(CLIENT *ptClient, GAMEROOM *hRoomNew);
BYTE __fastcall ClientGetAct(CLIENT *ptClient);
void __fastcall ClientSetState(CLIENT *ptClient, DWORD dwState);
void __fastcall GameReportPlayers(GAME *ptGame);
void __fastcall GameSaveClientAndReport(CLIENT *ptClient, GAME *ptGame);
void __fastcall SUnitNpcFetchHireling(GAME *ptGame, UNIT *hPlayer);
void __fastcall A5Q3AddResistBonus(GAME *ptGame, UNIT *hUnit);

void __fastcall ClientsInitLists(void)
{
	int i;

	InitializeCriticalSection(&sgtGlobalClientLock);
#line 57
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	for (i = 0; i < CLIENT_NUMBUCKETS; i++)
		sgptGlobalClient[i] = NULL;
	LeaveCriticalSection(&sgtGlobalClientLock);
	InitializeCriticalSection(&sgtGlobalClientByNameLock);
#line 63
	FogEnterCriticalSection(&sgtGlobalClientByNameLock, __LINE__);
	for (i = 0; i < CLIENT_NUMBUCKETS; i++)
		sgptGlobalClientByName[i] = NULL;
	LeaveCriticalSection(&sgtGlobalClientByNameLock);
}

void __fastcall ClientsTermLists(void)
{
	DeleteCriticalSection(&sgtGlobalClientLock);
	DeleteCriticalSection(&sgtGlobalClientByNameLock);
}

BOOL __fastcall ClientsGetNameById(DWORD dwClientId, char *pszName)
{
	CLIENT *ptClient;

#line 86
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	for (ptClient = sgptGlobalClient[(BYTE)dwClientId]; ptClient; ptClient = ptClient->ptSrvNext)
	{
		if (ptClient->dwClientId == dwClientId)
		{
			SStrCopy(pszName, ptClient->szName, 16);
			LeaveCriticalSection(&sgtGlobalClientLock);
			return TRUE;
		}
	}
	LeaveCriticalSection(&sgtGlobalClientLock);
	return FALSE;
}

int __fastcall ClientsCountExpansion(void)
{
	CLIENT *ptClient;
	int nCount;
	int i;

	nCount = 0;
#line 110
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

#line 134
	D2ASSERT(ptGame);
	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptClient->ptNextInGame)
		if (ptClient->dwClientId == dwClientId)
			return ptClient;
	return NULL;
}

UNIT * __stdcall ClientGetPlayerUnit(CLIENT *ptClient, BOOL bNoCheck)
{
	UNIT *hUnit;

#line 152
	D2ASSERT(ptClient);
	if (ptClient->dwFlags & 1)
		return ptClient->hPlayerUnit;
	if (bNoCheck)
		return ptClient->hPlayerUnit;
	if (!ptClient->hPlayerUnit)
		return NULL;
	hUnit = SUnitFind(ptClient->ptGame, ptClient->dwUnitType, ptClient->dwUnitId);
	if (!hUnit)
		ptClient->hPlayerUnit = hUnit;
	return hUnit;
}

void __fastcall ClientSetPlayerUnit(CLIENT *ptClient, UNIT *hUnit)
{
#line 176
	D2ASSERT(ptClient);
	if (hUnit)
	{
		ptClient->dwUnitType = hUnit->eType;
		ptClient->dwUnitId = hUnit->dwId;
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
	INVLISTNODE *pNode;
	DWORD dwKey;
	DWORD dwField;
	UNIT *hOther;
	CLIENTCOORD tCoord;
	DWORD dwGolemItem;
	UNIT *hGolemItem;
	SKILL *hSkill;
	int nLevel;

#line 190
	D2ASSERT(hUnit);
#line 191
	D2ASSERT(ptGame);
	bAct = ClientGetAct(ptClient);
	if (!hRoom)
	{
		dwLevelId = DungeonActGetInitialLevelId(ptGame->ptAct[bAct]);
		hRoom = (GAMEROOM *)DungeonGetActStartRoom(ptGame->ptAct[bAct], dwLevelId, 0, &nRoomX, &nRoomY, UnitGetSizeX(hUnit));
#line 212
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
	SCmdSendUnit(ptClient, S2C_UNIT_WARP, (BYTE)hUnit->eType, hUnit->dwId, nRoomX, nRoomY, 1);
	SCmdSendMonRegionSeed(ptClient, ptGame->dwMonRegionSeed);
	for (pNode = (INVLISTNODE *)INVENTORYGetTrackedListHead(hUnit->ptInventory); pNode; )
	{
		dwKey = (DWORD)(UNIT *)INVENTORYNodeGetTrackedKey(pNode);
		if (!INVENTORYNodeGetTrackedFlag(pNode))
		{
			dwField = INVENTORYNodeGetTrackedData(pNode);
			pNode = (INVLISTNODE *)INVENTORYNodeGetTrackedNext(pNode);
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
				hRoom = (GAMEROOM *)DungeonGetActStartRoom(ptGame->ptAct[bAct], dwTownLevelId, 0, &nTownX, &nTownY, UnitGetSizeX(hOther));
				tCoord.nX = nTownX;
				tCoord.nY = nTownY;
				PlayerPlaceDeadBody(ptGame, hRoom, dwKey, (COLPOINT *)&tCoord);
			}
			pNode = (INVLISTNODE *)INVENTORYNodeGetTrackedNext(pNode);
		}
	}
	SUnitNpcFetchHireling(ptGame, hUnit);
	dwGolemItem = ptClient->dwField42cNew;
	if (dwGolemItem && dwGolemItem != (DWORD)-1)
	{
		hGolemItem = SUnitFind(ptGame, 4, dwGolemItem);
		if (hGolemItem)
		{
			hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, 90);
			if (hSkill)
			{
				nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
				UnitSetX(hGolemItem, UnitGetX(hUnit));
				UnitSetY(hGolemItem, UnitGetY(hUnit));
				UnitSetTarget(hUnit, hGolemItem);
				SkillsNecUse(ptGame, hUnit, 90, nLevel);
			}
		}
		ptClient->dwField42cNew = (DWORD)-1;
	}
}

void __fastcall ClientMarkNew(CLIENT *ptClient)
{
#line 313
	D2ASSERT(ptClient);
	ptClient->dwFlags |= 1;
}

static __inline DWORD ClientsUnitType(UNIT *hUnit) { return hUnit->eType; }
int __fastcall ClientLoadCharacter(CLIENT *ptClient, GAME *ptGame, DWORD dwArg, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	UNIT *hUnit;
	int nError;
	int i;
	CLIENTHOTKEY *ptHotkey;

	hUnit = NULL;
#line 366
	D2ASSERT(ptGame);
#line 369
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
	SCmdSendUnitTypeId(ptClient, S2C_SET_CONTROL_UNIT, ClientsUnitType(hUnit), hUnit->dwId);
	for (i = 0; i < 16; i++)
	{
		ptHotkey = &ptClient->atHotkeys[i];
		if (ptHotkey->bSkill != 255)
			SCmdSendPair(ptClient, i, ptHotkey->bSkill, ptHotkey->bHand, ptHotkey->dwItemId);
	}
	SCmdSendDword(ptClient, S2C_CMD_H58, UnitGetPlayerLevelBits(hUnit));
	if (hUnit->dwFlags & 1)
	{
		INVENTORYModeSendItems(ptGame, hUnit, ptClient, NULL);
		hUnit->dwFlags |= 2097152;
	}
	StatsUnitCallChangedAll(hUnit, hUnit, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	PlrMsgSendLifeMana(hUnit, hUnit, TRUE);
	INVENTORYModeResetItems(ptGame, hUnit);
	if (ptGame->fExpansion)
		A5Q3AddResistBonus(ptGame, hUnit);
	return 0;
}

CLIENT * __fastcall ClientsNew(GAME *ptGame, DWORD dwClientId, BYTE bClass, const char *szName, const char *szAccount, DWORD dwTokenResult, BYTE bLocale)
{
	CLIENT *ptClient;
	int i;
	int nKey;
	int nType;

#line 479
	D2ASSERT(ptGame);
	if (ptGame->nNumClients < 8)
	{
#line 489
		ptClient = (CLIENT *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(CLIENT));
		for (i = 0; i < (int)(sizeof(CLIENT) / sizeof(DWORD)); i++)
			((DWORD *)ptClient)[i] = 0;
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
			ptClient->atHotkeys[i].bSkill = 255;
			ptClient->atHotkeys[i].bHand = 0;
		}
		ptClient->ptNextInGame = ptGame->ptClientList;
		ptGame->ptClientList = ptClient;
		nKey = (BYTE)dwClientId;
#line 536
		FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
		ptClient->ptSrvNext = sgptGlobalClient[nKey];
		sgptGlobalClient[nKey] = ptClient;
		LeaveCriticalSection(&sgtGlobalClientLock);
		nKey = (BYTE)StringPackHash(szName);
#line 543
		FogEnterCriticalSection(&sgtGlobalClientByNameLock, __LINE__);
		ptClient->ptSrvByNameNext = sgptGlobalClientByName[nKey];
		sgptGlobalClientByName[nKey] = ptClient;
		LeaveCriticalSection(&sgtGlobalClientByNameLock);
		ptGame->nNumClients++;
		GameLog(5, "[CLIENT]  ClientAddToGame:       Added client %d '%s' to game %d '%s'", dwClientId, szName, ptGame->wGameId, ptGame->szGameName);
		return ptClient;
	}
	GameLog(5, "[CLIENT]  ClientAddToGame:       Couldn't add client %d '%s' to full game %d '%s'", dwClientId, szName, ptGame->wGameId, ptGame->szGameName);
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
	BYTE abGfx[16];
	BYTE abColors[16];
	BYTE abUnused[16];
	UNIT *hUnit;
	WORD wFlags;
	BYTE bEmblemIcon;
	BYTE bEmblemColor1;
	BYTE bEmblemColor2;
	int i;

	D2QSSocketWriteSevenBitPair(pbOut, 9);
	pbOut += 2;
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (!hUnit)
		return;
	for (i = 0; i < 4; i++)
		((DWORD *)abGfx)[i] = 0xFFFFFFFF;
	INVENTORYWriteSaveHeaderItems(hUnit, abGfx, abUnused);
	SMemCopy(pbOut, abGfx, 11);
	pbOut[11] = (BYTE)hUnit->dwClassId + 1;
	for (i = 0; i < 4; i++)
		((DWORD *)abColors)[i] = 0xFFFFFFFF;
	INVENTORYWriteSaveHeaderItems(hUnit, abUnused, abColors);
	SMemCopy((pbOut + 12), abColors, 11);
	pbOut[23] = (BYTE)StatsUnitGetValue(hUnit, 12);
	wFlags = ptClient->wFlags;
	if ((hUnit->dwMode == 17 || hUnit->dwMode == 0) && (wFlags & 4))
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
	WORD wClass;
	DWORD dwLevel;
	CLIENTNODE178 *ptNode;

#line 689
	D2ASSERT(ptGame);
	if (fReport == TRUE)
		GameSaveClientAndReport(ClientsFindInGame(ptGame, dwClientId), ptGame);
	nKey = (BYTE)dwClientId;
	szName[0] = 0;
#line 700
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	ptSrvClient = sgptGlobalClient[nKey];
	if (ptSrvClient)
	{
		if (ptSrvClient->dwClientId == dwClientId)
		{
			strcpy(szName, ptSrvClient->szName);
			sgptGlobalClient[nKey] = ptSrvClient->ptSrvNext;
		}
		else
		{
			while (ptSrvClient->ptSrvNext->dwClientId != dwClientId)
				ptSrvClient = ptSrvClient->ptSrvNext;
#line 712
			D2ASSERT(ptSrvClient->ptSrvNext);
			strcpy(szName, ptSrvClient->ptSrvNext->szName);
			ptSrvClient->ptSrvNext = ptSrvClient->ptSrvNext->ptSrvNext;
		}
	}
	LeaveCriticalSection(&sgtGlobalClientLock);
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
	nKey = (BYTE)StringPackHash(szName);
#line 737
	FogEnterCriticalSection(&sgtGlobalClientByNameLock, __LINE__);
#line 738
	D2ASSERT(sgptGlobalClientByName[nKey]);
	if (!SStrCmpI(sgptGlobalClientByName[nKey]->szName, szName, 16))
		sgptGlobalClientByName[nKey] = sgptGlobalClientByName[nKey]->ptSrvByNameNext;
	else
	{
		ptSrvClient = sgptGlobalClientByName[nKey];
#line 747
		D2ASSERT(ptSrvClient->ptSrvByNameNext);
		while (SStrCmpI(ptSrvClient->ptSrvByNameNext->szName, szName, 16))
		{
			ptSrvClient = ptSrvClient->ptSrvByNameNext;
			if (!ptSrvClient->ptSrvByNameNext)
				break;
		}
		if (ptSrvClient->ptSrvByNameNext)
			ptSrvClient->ptSrvByNameNext = ptSrvClient->ptSrvByNameNext->ptSrvByNameNext;
	}
	LeaveCriticalSection(&sgtGlobalClientByNameLock);
	if (!ptClient)
	{
		GameLog(5, "[CLIENT]  ClientRemoveFromGame:  *** Can't find client %d to remove from game %d '%s' ***", dwClientId, ptGame->wGameId, ptGame->szGameName);
		return;
	}
	GameSendRosterRemoveToAll(ptGame, ptClient);
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit)
	{
		nExperience = StatsUnitGetBaseValue(hUnit, 13);
		wClass = (WORD)hUnit->dwClassId;
		dwLevel = StatsUnitGetBaseValue(hUnit, 12);
		PartyRemovePlayer(ptGame, hUnit);
		PlayerPetsFree(ptGame, hUnit);
		ClientUpdateSummary(ptClient, ptClient->uSummary.abSummary);
		SUnitProxyPlayerLeft(ptGame, hUnit);
		QuestsPlayerDropped(ptGame, hUnit);
		PlrTradeLeave(ptGame, hUnit);
		hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
		if (hRoom)
			DungeonRoomAddNode(hRoom, hUnit->eType, hUnit->dwId);
		SUnitFree(ptClient->ptGame, hUnit);
		DungeonRoomSwitch(hRoom, NULL);
		DungeonRoomChangeLevel(hRoom, NULL);
		if (ptEventCallbackTable)
		{
#line 818
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpLeaveGame), "ptEventCallbackTable->fpLeaveGame");
			if (ptEventCallbackTable->fpLeaveGame && ptClient->fLoadComplete)
				((PFNLEAVEGAMEDB)ptEventCallbackTable->fpLeaveGame)(&ptClient->dwDatabase, ptGame->wGameId, wClass, dwLevel, nExperience, ptClient->wFlags, ptClient->szName, ptClient->uSummary.abSummary, ptClient->dwDataRequested, 0, 0, ptClient->szAccount, ptClient->dwTokenResult, ptClient->adwField158New);
			GameLog(5, "[SERVER]  ClientRemoveFromGame:  save and remove client %d '%s' from game %d '%s'%s", ptClient->dwClientId, ptClient->szName, ptGame->wGameId, ptGame->szGameName, ptClient->dwDataRequested ? " (and unlock character)" : "(don't unlock character)");
		}
	}
	else
	{
		if (ptEventCallbackTable)
		{
			ptClient->uSummary.abSummary[0] = 0;
#line 847
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpLeaveGame), "ptEventCallbackTable->fpLeaveGame");
			if (ptEventCallbackTable->fpLeaveGame && ptClient->fLoadComplete)
				((PFNLEAVEGAMEDB)ptEventCallbackTable->fpLeaveGame)(&ptClient->dwDatabase, ptGame->wGameId, 0, 0, 0, 0, ptClient->szName, ptClient->uSummary.abSummary, ptClient->dwDataRequested, 0, 0, ptClient->szAccount, ptClient->dwTokenResult, ptClient->adwField158New);
		}
		GameLog(5, "[SERVER]  ClientRemoveFromGame:  no HUNIT to save for client %d '%s' from game %d '%s'%s", ptClient->dwClientId, ptClient->szName, ptGame->wGameId, ptGame->szGameName, ptClient->dwDataRequested ? " (but unlock character)" : "(don't unlock character)");
	}
	if (ptClient->hRoom)
		LevelRemoveClientNear(ptClient->hRoom, ptClient);
	if (ptClient->pbBuffer)
	{
#line 875
		D2FREEPOOL(ptClient->ptGame->pMemPool, ptClient->pbBuffer);
		ptClient->pbBuffer = NULL;
	}
	GameLog(5, "[SERVER]  ClientRemoveFromGame: Disconnect %d '%s'", ptClient->dwClientId, ptClient->szName);
	while (ptClient->ptFreeNodes)
	{
		ptNode = ptClient->ptFreeNodes;
		ptClient->ptFreeNodes = ptNode->ptNext;
#line 889
		D2FREEPOOL(NULL, ptNode);
	}
#line 892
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
#line 906
		D2FREEPOOL(ptGame->pMemPool, ptClient);
	}
}

void __fastcall ClientChangeRoom(CLIENT *ptClient, GAMEROOM *hRoomNew)
{
	GAMEROOM *hRoomOld;
	GAMEROOM **phOldNear;
	DWORD dwOldNear;
	GAMEROOM **phNewNear;
	DWORD dwNewNear;
	DWORD i;
	DWORD j;
	DWORD dwLevelId;
	DWORD dwBits;

#line 931
	D2ASSERT(ptClient);
#line 932
	D2ASSERT(ptClient->ptGame);
	hRoomOld = ptClient->hRoom;
	phNewNear = NULL;
	phOldNear = NULL;
	dwNewNear = 0;
	dwOldNear = 0;
#line 944
	D2ASSERT(hRoomOld != hRoomNew);
	DungeonRoomSwitch(hRoomOld, hRoomNew);
	DungeonRoomChangeLevel(hRoomOld, hRoomNew);
	if (hRoomNew)
		DungeonRoomGetNear(hRoomNew, &phNewNear, &dwNewNear);
	if (hRoomOld)
		DungeonRoomGetNear(hRoomOld, &phOldNear, &dwOldNear);
	for (i = 0; i < dwNewNear; i++)
	{
		for (j = 0; j < dwOldNear; j++)
			if (phNewNear[i] == phOldNear[j])
				break;
		if (j >= dwOldNear)
			LevelRoomEnterView(ptClient->ptGame, phNewNear[i], ptClient);
	}
	for (i = 0; i < dwOldNear; i++)
	{
		for (j = 0; j < dwNewNear; j++)
			if (phOldNear[i] == phNewNear[j])
				break;
		if (j >= dwNewNear)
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

static __inline int ClientsAbs(int n)
{
	if (n < 0)
		return -n;
	else
		return n;
}

void __fastcall ClientUpdateNearPlayers(CLIENT *ptClient, DWORD dwMaxNear)
{
	GAMEROOM **phRoom;
	DWORD dwNumRooms;
	UNIT *hUnit;
	UNIT *hNear;
	int nX;
	int nY;
	DWORD dwDistance;
	DWORD dwMaxDistance;
	DWORD dwCount;
	DWORD nPrev;
	DWORD nSlot;
	DWORD nBefore;
	DWORD nIndex;
	DWORD i;
	CLIENTNEARENTRY atEntry[55];

#line 1112
	D2ASSERT(ptClient->hRoom);
	DungeonRoomGetNear(ptClient->hRoom, &phRoom, &dwNumRooms);
#line 1114
	D2ASSERT(phRoom);
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (!hUnit)
		return;
	nX = UnitGetX(hUnit);
	nY = UnitGetY(hUnit);
	dwMaxDistance = 0;
	ptClient->nNear = 0;
	atEntry[0].nNext = 0;
	atEntry[0].dwDistance = 0;
	for (i = 0; i < dwNumRooms; i++)
	{
		for (hNear = phRoom[i]->ptUnitFirst; hNear; hNear = hNear->ptRoomNext)
		{
			if (hNear->eType != UNIT_PLAYER)
				continue;
			dwDistance = ClientsAbs(nX - (int)UnitGetX(hNear))
				+ ClientsAbs(nY - (int)UnitGetY(hNear));
			dwCount = ptClient->nNear;
			if (dwCount >= dwMaxNear && dwDistance >= dwMaxDistance)
				continue;
			nPrev = 0;
			while (atEntry[nPrev].nNext)
			{
				if (dwDistance <= atEntry[atEntry[nPrev].nNext].dwDistance)
					break;
				nPrev = atEntry[nPrev].nNext;
			}
			if (dwCount == dwMaxNear)
			{
				nBefore = 0;
				while (atEntry[atEntry[nBefore].nNext].nNext)
					nBefore = atEntry[nBefore].nNext;
				nSlot = atEntry[nBefore].nNext;
				if (dwCount && dwDistance >= atEntry[nSlot].dwDistance)
					continue;
				if (dwCount == 1)
					dwMaxDistance = dwDistance;
				else
					dwMaxDistance = atEntry[nBefore].dwDistance;
				atEntry[nBefore].nNext = 0;
			}
			else
			{
				nSlot = dwCount;
				ptClient->nNear = dwCount + 1;
			}
			if (!nPrev && dwDistance < atEntry[0].dwDistance)
			{
				if (ptClient->nNear - 1)
				{
					atEntry[nSlot].nNext = atEntry[0].nNext;
					atEntry[nSlot].hUnit = atEntry[0].hUnit;
					atEntry[nSlot].dwDistance = atEntry[0].dwDistance;
				}
				atEntry[0].nNext = nSlot;
				nSlot = 0;
			}
			else
			{
				atEntry[nSlot].nNext = atEntry[nPrev].nNext;
				atEntry[nPrev].nNext = nSlot;
			}
			atEntry[nSlot].dwDistance = dwDistance;
			atEntry[nSlot].hUnit = hNear;
			if (dwDistance > dwMaxDistance)
				dwMaxDistance = dwDistance;
		}
	}
	nIndex = 0;
	ptClient->nNear = 0;
	do
	{
		hNear = atEntry[nIndex].hUnit;
		ptClient->atNear[ptClient->nNear].bType = (BYTE)hNear->eType;
		ptClient->atNear[ptClient->nNear].dwUnitId = hNear->dwId;
		ptClient->atNear[ptClient->nNear].wX = (WORD)UnitGetX(hNear);
		ptClient->atNear[ptClient->nNear].wY = (WORD)UnitGetY(hNear);
		ptClient->nNear++;
		nIndex = atEntry[nIndex].nNext;
	}
	while (atEntry[nIndex].nNext);
}

void __fastcall ClientUpdateRoom(GAME *ptGame, CLIENT *ptClient)
{
	GAMEROOM *hRoom;
	GAMEROOM *hPathRoom;
	UNIT *hUnit;
	DWORD dwLevelOld;
	DWORD dwLevelNew;

#line 1150
	D2ASSERT(ptGame);
#line 1151
	D2ASSERT(ptClient);
	hRoom = ptClient->hRoom;
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (!hUnit)
		return;
	hPathRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	LevelSendNearRemovals(hRoom, ptClient);
	LevelSendNearUnits(ptGame, hRoom, ptClient);
	StatsUnitCallChangedAll(hUnit, hUnit, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	if (hUnit->dwFlags & 2097152)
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
#line 1236
	D2ASSERT(ptClient);
	if (hRoom != ptClient->hRoom)
		ClientChangeRoom(ptClient, hRoom);
	ptClient->hRoom = hRoom;
}

void __fastcall ClientSetLifeManaUnit(CLIENT *ptClient, UNIT *hUnit)
{
#line 1283
	D2ASSERT(ptClient);
	if (!hUnit)
	{
		ptClient->dwFlags &= ~2;
		return;
	}
	ptClient->dwField150Type = hUnit->eType;
	ptClient->dwField150Id = hUnit->dwId;
	ptClient->dwFlags |= 2;
}

BYTE __fastcall ClientGetAct(CLIENT *ptClient)
{
#line 1300
	D2ASSERT(ptClient);
	return ptClient->bAct;
}

void __fastcall ClientSetAct(CLIENT *ptClient, BYTE bAct)
{
#line 1311
	D2ASSERT(ptClient);
#line 1312
	D2ASSERT(bAct < NUM_ACTS);
	ptClient->bAct = bAct;
}

void __fastcall ClientSetDataRequested(CLIENT *ptClient)
{
#line 1322
	D2ASSERT(ptClient);
	ptClient->dwDataRequested = TRUE;
}

DWORD __fastcall ClientGetChecksum(CLIENT *ptClient)
{
#line 1332
	D2ASSERT(ptClient);
	return ptClient->dwChecksum;
}

void __fastcall ClientSetChecksum(CLIENT *ptClient, DWORD dwValue)
{
#line 1343
	D2ASSERT(ptClient);
	ptClient->dwChecksum = dwValue;
}

BYTE __fastcall ClientGetSaveAct(CLIENT *ptClient)
{
#line 1355
	D2ASSERT(ptClient);
	return ptClient->unobserved_165[0];
}

void __fastcall ClientSetSaveAct(CLIENT *ptClient, BYTE bAct)
{
#line 1367
	D2ASSERT(ptClient);
	ptClient->unobserved_165[0] = bAct;
}

void __fastcall ClientUnitEntered(CLIENT *ptClient, UNIT *hUnit)
{
	void __fastcall SUnitMsgSendUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient);
	GAME *ptGame;
	GAMEROOM *hRoom;
	GAMEROOM **phClientRooms;
	DWORD nRooms;
	DWORD i;

	ptGame = ptClient->ptGame;
	if (hUnit == ClientGetPlayerUnit(ptClient, FALSE))
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
#line 1392
	D2ASSERT(ptClient->hRoom);
	DungeonRoomGetNear(ptClient->hRoom, &phClientRooms, &nRooms);
	for (i = 0; i < nRooms; i++)
	{
#line 1397
		D2ASSERT(phClientRooms[i]);
		if (hRoom == phClientRooms[i])
			return;
	}
	SUnitMsgSendUnit(ptGame, hUnit, ptClient);
}

void __fastcall ClientUnitLeft(CLIENT *ptClient, UNIT *hUnit)
{
	void __fastcall SUnitMsgSendRemove(UNIT *hUnit, CLIENT *ptClient);
	GAMEROOM *hRoom;
	GAMEROOM **phClientRooms;
	DWORD nRooms;
	DWORD i;

#line 1416
	D2ASSERT(ptClient);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 1422
	D2ASSERT(ptClient->hRoom);
	DungeonRoomGetNear(ptClient->hRoom, &phClientRooms, &nRooms);
	for (i = 0; i < nRooms; i++)
	{
#line 1427
		D2ASSERT(phClientRooms[i]);
		if (hRoom == phClientRooms[i])
			return;
	}
	SUnitMsgSendRemove(hUnit, ptClient);
}

extern BOOL __fastcall ClientIsNearRoom(CLIENT *ptClient, GAMEROOM *hRoom);
DWORD __fastcall ClientGetId(CLIENT *ptClient)
{
#line 1445
	D2ASSERT(ptClient);
	return ptClient->dwClientId;
}

DWORD __fastcall ClientGetSaveField34(CLIENT *ptClient)
{
	return 0xFFFFFFFF;
}

DWORD __fastcall ClientGetClass(CLIENT *ptClient)
{
#line 1517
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
	if (nAct + nDifficulty * nActs < ((ptClient->wFlags >> 8) & 31))
		return;
	pwFlags = &ptClient->wFlags;
	*pwFlags = (WORD)(((nAct + nDifficulty * nActs) << 8) | (*pwFlags & 57599));
}

void __fastcall ClientChangeClass(CLIENT *ptClient, DWORD dwClass)
{
	UNIT *hUnit;
	GAMEROOM *hRoom;
	GAME *ptGame;
	int nX;
	int nY;

#line 1671
	D2ASSERT(ptClient);
	ptClient->bClass = (BYTE)dwClass;
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	ptClient->bClass = (BYTE)dwClass;
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	ptGame = ptClient->ptGame;
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hUnit), hUnit->eType, hUnit->dwId);
	SUnitFree(ptGame, hUnit);
	ClientLoadCharacter(ptClient, ptGame, 0, (DWORD)hRoom, nX, nY);
	ClientPlacePlayer(ptClient, ptClient->hPlayerUnit, ptGame, hRoom, nX, nY);
	ptClient->dwFlags &= ~1;
	if (hRoom != ptClient->hRoom)
		ClientChangeRoom(ptClient, hRoom);
	ptClient->hRoom = hRoom;
}

void __fastcall ClientSetState(CLIENT *ptClient, DWORD dwState)
{
#line 1708
	D2ASSERT(ptClient);
	ptClient->dwState = dwState;
}

void __fastcall ClientSetField42c(CLIENT *ptClient, DWORD dwValue)
{
#line 1719
	D2ASSERT(ptClient);
	ptClient->dwField42cNew = dwValue;
}

DWORD __fastcall ClientGetField42c(CLIENT *ptClient)
{
#line 1730
	D2ASSERT(ptClient);
	return ptClient->dwField42cNew;
}

void __fastcall ClientSetSaveField2c(CLIENT *ptClient, DWORD dwValue)
{
#line 1741
	D2ASSERT(ptClient);
	ptClient->dwSaveField2c = dwValue;
}

DWORD __fastcall ClientGetSaveField2c(CLIENT *ptClient)
{
#line 1752
	D2ASSERT(ptClient);
	return ptClient->dwSaveField2c;
}

GAME * __fastcall ClientGetGame(CLIENT *ptClient)
{
#line 1763
	D2ASSERT(ptClient);
	return ptClient->ptGame;
}

BOOL __fastcall ClientSeesUnit(UNIT *hUnit, CLIENT *ptClient)
{
	GAMEROOM *hRoom;
	DWORD i;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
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
#line 1830
	D2ASSERT(ptClient);
	return ptClient->szName;
}

void __fastcall ClientSetSeesOtherTags(CLIENT *ptClient, BOOL fSees)
{
#line 1840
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
#line 1854
	D2ASSERT(ptClient);
	if (ptClient->dwFlags & 4)
		return TRUE;
	return FALSE;
}

BYTE __fastcall ClientGetCharTemplate(CLIENT *ptClient)
{
#line 1866
	D2ASSERT(ptClient);
	return ptClient->bCharTemplate;
}

BOOL __fastcall ClientsIsInState(DWORD dwClientId, DWORD dwState)
{
	CLIENT *ptClient;
	BOOL bResult;

	bResult = FALSE;
#line 1879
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
	nKey = (BYTE)dwClientId;
#line 1953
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

	bFree = TRUE;
#line 1992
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
#line 2019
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
#line 2043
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

BOOL __fastcall ClientsAppendData(DWORD dwClientId, const BYTE *pbData, int nLength, int nTotal, BOOL fDataRequested, DWORD dwUnused6, DWORD dwUnused7)
{
	CLIENT *ptClient;
	BOOL bDone;
	BYTE *pbDst;

	bDone = FALSE;
#line 2081
	FogEnterCriticalSection(&sgtGlobalClientLock, __LINE__);
	for (ptClient = sgptGlobalClient[(BYTE)dwClientId]; ptClient; ptClient = ptClient->ptSrvNext)
		if (ptClient->dwClientId == dwClientId)
		{
			if (!ptClient->nBufferUsed)
			{
#line 2089
				pbDst = ptClient->pbBuffer = (BYTE *)D2ALLOCPOOL(ptClient->ptGame->pMemPool, nTotal);
			}
			else
				pbDst = ptClient->pbBuffer + ptClient->nBufferUsed;
			memcpy(pbDst, pbData, nLength);
			ptClient->nBufferUsed += nLength;
			ptClient->dwDataRequested = fDataRequested;
			if (ptClient->nBufferUsed == nTotal)
			{
				ptClient->dwFlags |= 8;
				ptClient->dwChecksum = CRCCompute(ptClient->pbBuffer, ptClient->nBufferUsed);
				GameLog(6, "[LOAD]       '%s' len %d CKSUM:%08X", ptClient->szName, ptClient->nBufferUsed, ptClient->dwChecksum);
				bDone = TRUE;
			}
			break;
		}
	LeaveCriticalSection(&sgtGlobalClientLock);
	return bDone;
}

BYTE * __fastcall ClientGetBuffer(CLIENT *ptClient)
{
#line 2127
	D2ASSERT(ptClient);
	return ptClient->pbBuffer;
}

int __fastcall ClientGetBufferUsed(CLIENT *ptClient)
{
#line 2137
	D2ASSERT(ptClient);
	return ptClient->nBufferUsed;
}

void __fastcall ClientSetBuffer(CLIENT *ptClient, const BYTE *pbData, int nSize)
{
#line 2147
	D2ASSERT(ptClient);
	if (ptClient->nBufferUsed != nSize || ptClient->pbBuffer)
	{
		if (ptClient->pbBuffer)
		{
#line 2152
			D2FREEPOOL(ptClient->ptGame->pMemPool, ptClient->pbBuffer);
		}
#line 2154
		ptClient->pbBuffer = (BYTE *)D2ALLOCPOOL(ptClient->ptGame->pMemPool, nSize);
		ptClient->nBufferUsed = nSize;
	}
	memcpy(ptClient->pbBuffer, pbData, nSize);
}

void __fastcall ClientFreeBuffer(CLIENT *ptClient)
{
#line 2167
	D2ASSERT(ptClient);
	if (ptClient->pbBuffer)
	{
#line 2170
		D2FREEPOOL(ptClient->ptGame->pMemPool, ptClient->pbBuffer);
		ptClient->pbBuffer = NULL;
	}
	ptClient->nBufferUsed = 0;
	ptClient->dwBufferSent = 0;
	ptClient->dwSendDelay = 0;
	ptClient->dwFlags &= ~16;
}

void __fastcall ClientSetDataSending(CLIENT *ptClient)
{
#line 2187
	D2ASSERT(ptClient);
	ptClient->dwSendDelay = 5;
	ptClient->dwBufferSent = 0;
	ptClient->dwFlags |= 16;
}

DWORD __fastcall ClientTestDataSending(CLIENT *ptClient)
{
#line 2200
	D2ASSERT(ptClient);
	if (ptClient->dwFlags & 16)
		return TRUE;
	return FALSE;
}

void __fastcall ClientSetHost(CLIENT *ptClient)
{
#line 2214
	D2ASSERT(ptClient);
	ptClient->dwFlags |= 32;
}

DWORD __fastcall ClientIsHost(CLIENT *ptClient)
{
#line 2225
	D2ASSERT(ptClient);
	if (ptClient->dwFlags & 32)
		return TRUE;
	return FALSE;
}

CLIENT * __fastcall ClientsGetFirst(GAME *ptGame)
{
	return ptGame->ptClientList;
}

void __fastcall ClientSetPair(CLIENT *ptClient, int nIndex, int nSkillId, DWORD dwHand, DWORD dwItemId)
{
#line 2265
	D2ASSERT(ptClient);
	if (nSkillId >= 221)
		nSkillId -= 65;
	ptClient->atHotkeys[nIndex].bSkill = (BYTE)nSkillId;
	ptClient->atHotkeys[nIndex].bHand = (BYTE)dwHand;
	ptClient->atHotkeys[nIndex].dwItemId = dwItemId;
}

void __fastcall ClientGetPair(CLIENT *ptClient, int nIndex, int *pnSkillId, DWORD *pdwHand, DWORD *pdwItemId)
{
#line 2285
	D2ASSERT(ptClient);
	*pnSkillId = ptClient->atHotkeys[nIndex].bSkill;
	*pdwHand = ptClient->atHotkeys[nIndex].bHand;
	*pdwItemId = ptClient->atHotkeys[nIndex].dwItemId;
	if (*pnSkillId >= 156 && *pnSkillId < 217)
		*pnSkillId += 65;
	else if (*pnSkillId == 255)
		*pnSkillId = -1;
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

void __fastcall ClientSetGuildEmblem(CLIENT *ptClient, BYTE bEmblemIcon, BYTE bEmblemColor1, BYTE bEmblemColor2)
{
	ptClient->abGuildEmblem[0] = bEmblemIcon;
	ptClient->abGuildEmblem[1] = bEmblemColor1;
	ptClient->abGuildEmblem[2] = bEmblemColor2;
}

void __fastcall ClientsSetExpLoss(CLIENT *ptClient, int nExpLoss)
{
#line 2389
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
