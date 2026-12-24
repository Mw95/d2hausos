/* The statement logic of PartyCountMembers and PartyShareGold follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\UNIT\\Party.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/SCmd.h"
#include "../PLAYER/PartyScreen.h"
#include "Friendly.h"
#include "Party.h"
#include "SUnit.h"
#include "UnitStat.h"

#define PARTY_NONE			65535

static void __fastcall PartyAddLevel(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall PartyCountLiving(GAME *ptGame, UNIT *hUnit, void *pArg);

void __fastcall PartySystemCreate(GAME *ptGame  )
{
	PARTYSYSTEM *ptSystem;

#line 24
	D2ASSERT(ptGame);
#line 25
	D2ASSERT(!ptGame->hParty);
#line 26
	ptSystem = (PARTYSYSTEM *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PARTYSYSTEM));
#line 27
	D2ASSERT(ptSystem);
	memset(ptSystem, 0, sizeof(PARTYSYSTEM));
	ptSystem->wNextId = 3;
	ptGame->hParty = ptSystem;
}

void __fastcall PartySystemFree(GAME *ptGame  )
{
	PARTYSYSTEM *ptSystem;
	PARTY *ptParty;
	PARTY *ptNextParty;
	PARTYMEMBER *ptMember;
	PARTYMEMBER *ptNextMember;

#line 46
	D2ASSERT(ptGame);
	ptSystem = ptGame->hParty;
	if (!ptSystem)
		return;
	for (ptParty = ptSystem->pFirst; ptParty; ptParty = ptNextParty)
	{
		ptNextParty = ptParty->pNext;
		for (ptMember = ptParty->pMembers; ptMember; ptMember = ptNextMember)
		{
			ptNextMember = ptMember->pNext;
#line 63
			D2FREEPOOL(ptGame->pMemPool, ptMember);
		}
#line 67
		D2FREEPOOL(ptGame->pMemPool, ptParty);
	}
#line 71
	D2FREEPOOL(ptGame->pMemPool, ptSystem);
	ptGame->hParty = NULL;
}

static __inline BOOL PartyTestId(PARTYSYSTEM *ptSystem, WORD wId)
{
	PARTY *ptParty;

	for (ptParty = ptSystem->pFirst; ptParty; ptParty = ptParty->pNext)
		if (ptParty->wId == wId)
			return TRUE;
	return FALSE;
}

static __inline WORD PartyDrawId(GAME *ptGame)
{
	PARTYSYSTEM *ptSystem;
	WORD wId;

	ptSystem = ptGame->hParty;
	wId = ptSystem->wNextId;
	if (wId < 3)
		wId = 3;
	while (PartyTestId(ptSystem, wId))
	{
		wId++;
		if (wId < 3)
			wId = 3;
	}
	ptSystem->wNextId = wId + 1;
	return wId;
}

WORD __fastcall PartyCreate(GAME *ptGame  )
{
	PARTYSYSTEM *ptSystem;
	PARTY *ptParty;

	ptSystem = ptGame->hParty;
#line 127
	D2ASSERT(ptSystem);
#line 128
	ptParty = (PARTY *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PARTY));
#line 129
	D2ASSERT(ptParty);
	memset(ptParty, 0, sizeof(PARTY));
	ptParty->wId = PartyDrawId(ptGame);
	ptParty->pNext = ptSystem->pFirst;
	ptSystem->pFirst = ptParty;
	return ptParty->wId;
}

static __inline void PartyDelete(GAME *ptGame, PARTY *ptParty  )
{
	PARTYMEMBER *ptMember;
	PARTYMEMBER *ptNextMember;
	UNIT *hUnit;

#line 149
	D2ASSERT(ptParty);
	for (ptMember = ptParty->pMembers; ptMember; ptMember = ptNextMember)
	{
		hUnit = SUnitFind(ptGame, UNIT_PLAYER, ptMember->dwUnitId);
		if (!hUnit)
		{
#line 154
			D2WARN(hUnit);
		}
		else
		{
			PartyScreenReset(ptGame, hUnit);
			SCmdSendParty(hUnit, hUnit);
		}
		ptNextMember = ptMember->pNext;
#line 162
		D2FREEPOOL(ptGame->pMemPool, ptMember);
	}
#line 165
	D2FREEPOOL(ptGame->pMemPool, ptParty);
}

void PartyRemove(GAME *ptGame, WORD wParty)
{
	PARTYSYSTEM *ptSystem;
	PARTY *ptParty;
	PARTY *ptPrev;

	ptSystem = ptGame->hParty;
	ptPrev = NULL;
#line 180
	D2ASSERT(ptSystem);
	for (ptParty = ptSystem->pFirst; ptParty; ptParty = ptParty->pNext)
	{
		if (ptParty->wId == wParty)
		{
			if (ptPrev)
				ptPrev->pNext = ptParty->pNext;
			else
				ptSystem->pFirst = ptParty->pNext;
			PartyDelete(ptGame, ptParty);
			return;
		}
		ptPrev = ptParty;
	}
}

static __inline PARTY *PartyFind(GAME *ptGame, WORD wParty)
{
	PARTYSYSTEM *ptSystem;
	PARTY *ptParty;

	ptSystem = ptGame->hParty;
#line 210
	D2ASSERT(ptSystem);
	for (ptParty = ptSystem->pFirst; ptParty; ptParty = ptParty->pNext)
		if (ptParty->wId == wParty)
			return ptParty;
	return NULL;
}

BOOL __fastcall PartyAddPlayer(GAME *ptGame  , WORD wParty, UNIT *hPlayer  )
{
	PARTY *ptParty;
	PARTYMEMBER *ptNode;
	PARTYMEMBER *ptMember;
	UNIT *hUnit;
	DWORD dwUnitId;

	ptParty = PartyFind(ptGame, wParty);
	dwUnitId = UnitGetId(hPlayer);
	if (ptParty && UnitGetType (hPlayer) == UNIT_PLAYER) {
	for (ptMember = ptParty->pMembers; ptMember; ptMember = ptMember->pNext)
		if (ptMember->dwUnitId == dwUnitId)
			return TRUE;
#line 264
	ptNode = (PARTYMEMBER *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PARTYMEMBER));
#line 265
	D2ASSERT(ptNode);
	memset(ptNode, 0, sizeof(PARTYMEMBER));
	ptNode->dwUnitId = dwUnitId;
	ptNode->pNext = ptParty->pMembers;
	ptParty->pMembers = ptNode;
	SCmdSendAllParty(ptGame, hPlayer);
	for (ptMember = ptNode->pNext; ptMember; ptMember = ptMember->pNext)
	{
		hUnit = SUnitFind(ptGame, UNIT_PLAYER, ptMember->dwUnitId);
		if (hUnit)
		{
			FriendlyClearHostile(ptGame, hPlayer, hUnit);
			FriendlyClearHostile(ptGame, hUnit, hPlayer);
		}
	}
	return TRUE;
	}
#line 254
	D2ASSERT(ptParty);
#line 255
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
	return TRUE;
}

int __fastcall PartyCountMembers(GAME *ptGame, WORD wParty)
{
	PARTY *ptParty;
	PARTYMEMBER *ptMember;
	int nMembers;

	ptParty = PartyFind(ptGame, wParty);
	nMembers = 0;
	if (!ptParty)
		return -1;
	for (ptMember = ptParty->pMembers; ptMember; ptMember = ptMember->pNext)
		nMembers++;
	return nMembers;
}

void __fastcall PartyRemovePlayer(GAME *ptGame  , UNIT *hPlayer )
{
	PARTY *ptParty;
	PARTYMEMBER *ptMember;
	PARTYMEMBER *ptPrev;
	DWORD dwUnitId;
	WORD wParty;

	ptPrev = NULL;
	dwUnitId = UnitGetId(hPlayer);
#line 304
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
	wParty = PartyGetId(ptGame, hPlayer);
	if (wParty == PARTY_NONE)
		return;
	ptParty = PartyFind(ptGame, wParty);
#line 312
	D2ASSERT(ptParty);
	for (ptMember = ptParty->pMembers; ptMember != NULL; ptMember = ptMember->pNext)
	{
		if (ptMember->dwUnitId == dwUnitId)
		{
			if (ptPrev)
				ptPrev->pNext = ptMember->pNext;
			else
				ptParty->pMembers = ptMember->pNext;
			PartyScreenReset(ptGame, hPlayer);
			SCmdSendParty(hPlayer, hPlayer);
#line 328
			D2FREEPOOL(ptGame->pMemPool, ptMember);
			break;
		}
		ptPrev = ptMember;
	}
	if (PartyCountMembers(ptGame, wParty) > 1)
		return;
	PartyRemove(ptGame, wParty);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; live until 1.09d, and 1.14d still has it between PartyShareGold and PartySendLives, uncalled */
int __fastcall PartyGetLevelSum(GAME *ptGame, UNIT *hUnit)
{
	int nLevels;

	nLevels = 0;
	if (SUnitGetParty(hUnit) == PARTY_NONE)
		return StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	PartyForEachInLevel(ptGame, hUnit, PartyAddLevel, &nLevels);
	return nLevels;
}

int PartyCountLivingInLevel(GAME *ptGame, UNIT *hUnit)
{
	int nLiving;

	nLiving = 0;
	PartyForEachInLevel(ptGame, hUnit, PartyCountLiving, &nLiving);
	return nLiving;
}

void __fastcall PartyCountLiving(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	if (!hUnit)
		return;
	if (SUnitIsDead(hUnit))
		return;
	(*(int *)pArg)++;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the callback of PartyGetLevelSum, live until 1.09d; 1.14d still has it, three lines behind PartyCountLiving */
static void __fastcall PartyAddLevel(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	if (SUnitIsDead(hUnit))
		return;
	*(int *)pArg += StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
}

void __fastcall PartyForEach(GAME *ptGame  , WORD wParty, PFNPARTYCALLBACK pfnCallback, void *pArg)
{
	PARTY *ptParty;
	PARTYMEMBER *ptMember;
	UNIT *hPlayer;

	ptParty = PartyFind(ptGame, wParty);
	if (!ptParty || wParty == PARTY_NONE)
		return;
	for (ptMember = ptParty->pMembers; ptMember; ptMember = ptMember->pNext)
	{
		hPlayer = SUnitFind(ptGame, UNIT_PLAYER, ptMember->dwUnitId);
		if (hPlayer)
			pfnCallback(ptGame, hPlayer, pArg);
	}
}

void __fastcall PartyForEachInLevel(GAME *ptGame  , UNIT *hUnit , PFNPARTYCALLBACK pfnCallback, void *pArg)
{
	PARTY *ptParty;
	PARTYMEMBER *ptMember;
	UNIT *hMember;
	GAMEROOM *hRoom;
	DWORD dwLevelId;
	WORD wParty;

	hRoom = UnitGetPathRoom(hUnit);
	if (!hRoom)
	{
		pfnCallback(ptGame, hUnit, pArg);
		return;
	}
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	wParty = SUnitGetParty(hUnit);
	if (wParty == PARTY_NONE)
	{
		pfnCallback(ptGame, hUnit, pArg);
		return;
	}
	ptParty = PartyFind(ptGame, wParty);
	if (!ptParty)
		return;
	for (ptMember = ptParty->pMembers; ptMember; ptMember = ptMember->pNext)
	{
		hMember = SUnitFind(ptGame, UNIT_PLAYER, ptMember->dwUnitId);
		if (!hMember)
			continue;
		hRoom = UnitGetPathRoom(hMember);
		if (hRoom && DungeonRoomGetLevelId(hRoom) == dwLevelId)
			pfnCallback(ptGame, hMember, pArg);
	}
}

extern int PartyCountLivingInLevel(GAME *ptGame, UNIT *hUnit);

static __inline void PartyCalcGold(UNIT *hUnit, int nGold, int *pnGive, int *pnLeft)
{
	int nMax;
	int nHeld;
	int nTotal;

	nMax = UnitCalcGoldLimit(hUnit);
	nHeld = StatsUnitGetValue(hUnit, STATS_GOLD, 0);
	nTotal = nHeld + nGold;
	*pnLeft = 0;
	*pnGive = nGold;
	if (nTotal > nMax)
	{
		*pnGive = nMax - nHeld;
		*pnLeft = nGold - *pnGive;
	}
}

int __fastcall PartyShareGold(GAME *ptGame  , UNIT *hUnit , int nGold)
{
	PARTY *ptParty;
	PARTYMEMBER *ptMember;
	UNIT *hMember;
	GAMEROOM *hRoom;
	DWORD dwLevelId;
	int nLiving;
	int nShare;
	int nGive;
	int nLeft;

	nLiving = PartyCountLivingInLevel(ptGame, hUnit);
	if (nLiving <= 1)
	{
		nGive = 0;
		nLeft = 0;
		PartyCalcGold(hUnit, nGold, &nGive, &nLeft);
		UnitStatAdd(hUnit, STATS_GOLD, nGive);
		return nLeft;
	}
	ptParty = PartyFind(ptGame, SUnitGetParty(hUnit));
	if (!ptParty)
	{
		nGive = 0;
		nLeft = 0;
		PartyCalcGold(hUnit, nGold, &nGive, &nLeft);
		UnitStatAdd(hUnit, STATS_GOLD, nGive);
		return nLeft;
	}
	nShare = nGold / nLiving;
	dwLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(hUnit));
	for (ptMember = ptParty->pMembers; ptMember; ptMember = ptMember->pNext)
	{
		hMember = SUnitFind(ptGame, UNIT_PLAYER, ptMember->dwUnitId);
		if (!hMember || hMember == hUnit)
			continue;
		hRoom = UnitGetPathRoom(hMember);
		if (!hRoom)
			continue;
		if (DungeonRoomGetLevelId(hRoom) != dwLevelId)
			continue;
		if (!hUnit || UnitGetMode(hUnit) == PLRMODE_DEATH || UnitGetMode(hUnit) == PLRMODE_DEAD)
			continue;
		nGive = 0;
		nLeft = 0;
		PartyCalcGold(hMember, nShare, &nGive, &nLeft);
		UnitStatAdd(hMember, STATS_GOLD, nGive);
		nGold += nLeft - nShare;
	}
	nGive = 0;
	nLeft = 0;
	PartyCalcGold(hUnit, nGold, &nGive, &nLeft);
	UnitStatAdd(hUnit, STATS_GOLD, nGive);
	return nLeft;
}

void __fastcall PartySendLives(GAME *ptGame  , UNIT *hUnit )
{
	PARTY *ptParty;
	PARTYMEMBER *ptMember;
	UNIT *hMember;
	CLIENT *ptClient;
	WORD wParty;

#line 591
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	wParty = SUnitGetParty(hUnit);
	if (wParty == PARTY_NONE)
		return;
	ptParty = PartyFind(ptGame, wParty);
	if (!ptParty)
		return;
	for (ptMember = ptParty->pMembers; ptMember; ptMember = ptMember->pNext)
	{
		hMember = SUnitFind(ptGame, UNIT_PLAYER, ptMember->dwUnitId);
		if (hMember && hMember != hUnit)
			SCmdSendLife(ptClient, hMember);
	}
}

WORD __fastcall PartyGetId(GAME *ptGame  , UNIT *hPlayer )
{
	PARTY *ptParty;
	PARTYMEMBER *ptMember;
	DWORD dwUnitId;

	dwUnitId = UnitGetId(hPlayer);
	if (hPlayer->ptInventory)
		dwUnitId = INVENTORYGetOwnerId(hPlayer->ptInventory);
#line 635
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
#line 636
	D2ASSERT(ptGame);
	if (ptGame->hParty)
		for (ptParty = ptGame->hParty->pFirst; ptParty; ptParty = ptParty->pNext)
			for (ptMember = ptParty->pMembers; ptMember; ptMember = ptMember->pNext)
				if (ptMember->dwUnitId == dwUnitId)
					return ptParty->wId;
	return PARTY_NONE;
}
