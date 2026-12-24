/* The statement logic of PlayerListJoin follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\UNIT\\PlayerList.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/SCmd.h"
#include "Party.h"
#include "SUnit.h"
#include "PlayerList.h"

#define PARTY_NONE			65535

static inline PLAYERLIST *PlayerListGet(UNIT *hPlayer  , UNIT *hUnit)
{
	PLRINFO *ptInfo;
	PLAYERLIST *ptList;
	DWORD dwId;

	ptInfo = UnitGetPlrInfo(hPlayer);
	dwId = UnitGetId(hUnit);
	if (hPlayer == hUnit)
		return NULL;
	for (ptList = ptInfo->ptPlayerList; ptList; ptList = ptList->pNext)
		if (ptList->dwUnitId == dwId)
			return ptList;
	return NULL;
}

void __fastcall PlayerListFree(GAME *ptGame  , UNIT *hPlayer  )
{
	PLRINFO *ptInfo;
	PLAYERLIST *ptList;
	PLAYERLIST *ptNext;

	ptInfo = UnitGetPlrInfo(hPlayer);
	SUnitForEachPlayer(ptGame, PlayerListRemoveUnit, hPlayer);
	for (ptList = ptInfo->ptPlayerList; ptList; ptList = ptNext)
	{
		ptNext = ptList->pNext;
#line 78
		D2FREEPOOL(ptGame->pMemPool, ptList);
	}
	ptInfo->ptPlayerList = NULL;
}

void __fastcall PlayerListRemoveUnit(GAME *ptGame  , UNIT *hPlayer , void *pArg)
{
	PLRINFO *ptInfo;
	PLAYERLIST *ptList;
	PLAYERLIST *ptPrev;
	DWORD dwUnitId;

	ptInfo = UnitGetPlrInfo(hPlayer);
	ptPrev = NULL;
	dwUnitId = UnitGetId((UNIT *)pArg);
	if (hPlayer == pArg)
		return;
	for (ptList = ptInfo->ptPlayerList; ptList; ptList = ptList->pNext)
	{
		if (ptList->dwUnitId == dwUnitId)
		{
			if (ptPrev)
				ptPrev->pNext = ptList->pNext;
			else
				ptInfo->ptPlayerList = ptList->pNext;
#line 151
			D2FREEPOOL(ptGame->pMemPool, ptList);
			return;
		}
		ptPrev = ptList;
	}
}

void __fastcall PlayerListAdd(GAME *ptGame  , UNIT *hPlayer  , UNIT *hUnit)
{
	PLRINFO *ptInfo;
	PLAYERLIST *ptList;

	ptInfo = UnitGetPlrInfo(hPlayer);
	if (hPlayer == hUnit)
		return;
	if (StatsGetState(hUnit, STATE_PLAYERBODY))
		return;
	if (StatsGetState(hPlayer, STATE_PLAYERBODY))
		return;
	if (PlayerListGet(hPlayer, hUnit))
		return;
#line 109
	ptList = (PLAYERLIST *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PLAYERLIST));
	memset(ptList, 0, sizeof(PLAYERLIST));
	ptList->dwUnitId = UnitGetId(hUnit);
	ptList->dwField08New = 0;
	if (SUnitGetParty(hUnit) == PARTY_NONE)
		ptList->dwState = 0;
	else
		ptList->dwState = 1;
	ptList->pNext = ptInfo->ptPlayerList;
	ptInfo->ptPlayerList = ptList;
}

void __fastcall PlayerListSetFlag(GAME *ptGame  , UNIT *hPlayer , UNIT *hUnit, DWORD dwFlag, BOOL bSet)
{
	PLAYERLIST *ptList;

	ptList = PlayerListGet(hPlayer, hUnit);
	if (hPlayer == hUnit)
		return;
	if (ptList == NULL)
		return;
	if (bSet)
		ptList->dwFlags |= dwFlag;
	else
		ptList->dwFlags &= ~dwFlag;
	SCmdSendAllRelation(ptGame, UnitGetId(hPlayer), UnitGetId(hUnit), (WORD)ptList->dwFlags);
}

DWORD __fastcall PlayerListTestFlag(UNIT *hPlayer  , UNIT *hUnit, DWORD dwMask)
{
	PLAYERLIST *ptList;

	ptList = PlayerListGet(hPlayer, hUnit);
	if (hPlayer != hUnit && ptList)
		return ptList->dwFlags & dwMask;
	return 0;
}

WORD __fastcall PlayerListGetFlags(UNIT *hPlayer  , UNIT *hUnit)
{
	PLAYERLIST *ptList;

	ptList = PlayerListGet(hPlayer, hUnit);
	if (hPlayer != hUnit && ptList)
		return (WORD)ptList->dwFlags;
	return 0;
}

void __fastcall PlayerListSetState(UNIT *hPlayer  , UNIT *hUnit, DWORD dwState)
{
	PLAYERLIST *ptList;

	ptList = PlayerListGet(hPlayer, hUnit);
	if (hPlayer != hUnit && ptList)
		ptList->dwState = dwState;
}

WORD __fastcall PlayerListGetState(UNIT *hPlayer  , UNIT *hUnit)
{
	PLAYERLIST *ptList;

	ptList = PlayerListGet(hPlayer, hUnit);
	if (hPlayer == hUnit)
		return 1;
	if (ptList)
		return (WORD)ptList->dwState;
	return 0;
}

void __fastcall PlayerListSendState(UNIT *hPlayer  , UNIT *hUnit)
{
	PLAYERLIST *ptList;

	ptList = PlayerListGet(hPlayer, hUnit);
	if (UnitGetId(hPlayer) == UnitGetId(hUnit))
		return;
	if (ptList == NULL)
		return;
#line 267
	SCmdSendRosterState(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), UnitGetId(hUnit), (BYTE)ptList->dwState);
}

void __fastcall PlayerListSendFlags(GAME *ptGame  , UNIT *hPlayer , UNIT *hUnit)
{
	PLAYERLIST *ptList;

	ptList = PlayerListGet(hPlayer, hUnit);
	if (ptList)
		SCmdSendAllRelation(ptGame, UnitGetId(hPlayer), UnitGetId(hUnit), (WORD)ptList->dwFlags);
}

void __fastcall PlayerListAddPlayer(GAME *ptGame  , UNIT *hPlayer )
{
#line 335
	D2ASSERT(hPlayer);
	SUnitForEachPlayer(ptGame, PlayerListJoin, hPlayer);
}

void __fastcall PlayerListJoin(GAME *ptGame  , UNIT *hUnit, void *pArg)
{
	UNIT *hPlayer;
	PLAYERLIST *ptList;
	DWORD dwUnitId;

	hPlayer = (UNIT *)pArg;
	dwUnitId = UnitGetId(hUnit);
	PlayerListAdd(ptGame, hUnit, hPlayer);
	PlayerListAdd(ptGame, hPlayer, hUnit);
	SCmdSendParty(hPlayer, hUnit);
	PlayerListSetState(hUnit, hPlayer, 0);
	if (SUnitGetParty(hUnit) == PARTY_NONE)
		PlayerListSetState(hPlayer, hUnit, 0);
	else
		PlayerListSetState(hPlayer, hUnit, STATE_FREEZE);
	PlayerListSendState(hPlayer, hUnit);
	PlayerListSendState(hUnit, hPlayer);
	for (ptList = (UnitGetPlrInfo(hUnit))->ptPlayerList; ptList; ptList = ptList->pNext)
		SCmdSendRelation(hPlayer, dwUnitId, ptList->dwUnitId, (WORD)ptList->dwFlags);
}

void __fastcall PlayerListRefresh(GAME *ptGame  , UNIT *hPlayer )
{
	PLAYERLIST *ptList;
	UNIT *hUnit;
	PLRINFO *ptInfo;

	ptInfo = UnitGetPlrInfo(hPlayer);
	for (ptList = ptInfo->ptPlayerList; ptList; ptList = ptList->pNext)
	{
		if (ptList->dwState != 2)
			continue;
		hUnit = SUnitFind(ptGame, UNIT_PLAYER, ptList->dwUnitId);
		if (hUnit == NULL)
			continue;
		ptList->dwState = PartyGetId(ptGame, hUnit) != PARTY_NONE;
		PlayerListSendState(hPlayer, hUnit);
	}
}

DWORD __fastcall PlayerListGetHostileTick(UNIT *hPlayer  , UNIT *hUnit)
{
	PLAYERLIST *ptList;
	PLRINFO *ptInfo;

	if (hUnit == NULL)
	{
		ptInfo = UnitGetPlrInfo(hPlayer);
		if (ptInfo)
			return ptInfo->dwLastHostileTick;
	}
	ptList = PlayerListGet(hPlayer, hUnit);
	if (ptList == NULL)
		return 0;
	return ptList->dwField08New;
}

void __fastcall PlayerListSetHostileTick(UNIT *hPlayer  , UNIT *hUnit, DWORD dwTick)
{
	PLAYERLIST *ptList;
	PLRINFO *ptInfo;

	ptList = PlayerListGet(hPlayer, hUnit);
	if (ptList)
		ptList->dwField08New = dwTick;
	ptInfo = UnitGetPlrInfo(hPlayer);
	if (ptInfo)
		ptInfo->dwLastHostileTick = GetTickCount();
}
