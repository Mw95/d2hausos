/* The statement logic of the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\GAME\\Arena.cpp"
#include "../D2game.h"
#include "../StormNew.h"
#include "D2Macros.h"
#include "Arena.h"
#include "Clients.h"
#include "SCmd.h"

static __inline ARENA *ArenaGetChecked(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 39
	D2ASSERT(ptArena);
	return ptArena;
}

void __fastcall ArenaNew(GAME *ptGame, WORD wUnused, DWORD dwFlags, BYTE bType)
{
	ARENA *ptArena;

#line 50
	ptArena = (ARENA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(ARENA));
	memset(ptArena, 0, sizeof(ARENA));
	ptGame->ptArena = ptArena;
	ptArena->dwFlags = dwFlags & 3242439;
	ptArena->bType = bType;
}

void __fastcall ArenaFree(GAME *ptGame)
{
	if (ptGame->ptArena)
	{
#line 64
		D2FREEPOOL(ptGame->pMemPool, ptGame->ptArena);
		ptGame->ptArena = NULL;
	}
}

void __fastcall ArenaUnitNew(GAME *ptGame, UNIT *hUnit)
{
	ARENAUNIT *ptArenaUnit;
	PLRINFO *ptPlayerInfo;

#line 71
	ptArenaUnit = (ARENAUNIT *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(ARENAUNIT));
	memset(ptArenaUnit, 0, sizeof(ARENAUNIT));
	ptPlayerInfo = UnitGetPlrInfo(hUnit);
#line 74
	D2ASSERT(ptPlayerInfo);
	ptPlayerInfo->ptArenaUnit = ptArenaUnit;
}

void __fastcall ArenaUnitFree(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;

	ptPlayerInfo = UnitGetPlrInfo(hUnit);
#line 82
	D2ASSERT(ptPlayerInfo);
	if (ptPlayerInfo->ptArenaUnit)
	{
#line 87
		D2FREEPOOL(ptGame->pMemPool, ptPlayerInfo->ptArenaUnit);
		ptPlayerInfo->ptArenaUnit = NULL;
	}
}

DWORD __fastcall ArenaGetLevelId(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 99
	D2ASSERT(ptArena);
	return ptArena->dwLevelId;
}

static __inline DWORD ArenaGetScoreType(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 108
	D2ASSERT(ptArena);
	return ptArena->dwScoreType;
}

#define NUM_ARENA_SCORES	7

static void __fastcall ArenaAddScore(GAME *ptGame, UNIT *hDestUnit, UNIT *hSrcUnit, int eScore);

void __fastcall ArenaUnitKilled(GAME *ptGame, UNIT *hKiller, UNIT *hUnit)
{
	ARENAUNIT *ptArenaUnit;
	PLRINFO *ptPlrInfo;

	if (ptGame->ptArena == NULL)
		return;
	switch (UnitGetType(hKiller))
	{
	case UNIT_PLAYER:
		ptPlrInfo = UnitGetPlrInfo(hKiller);
		ptArenaUnit = ptPlrInfo->ptArenaUnit;
#line 172
		D2ASSERT(ptArenaUnit);
		if (hKiller == hUnit)
		{
			ArenaAddScore(ptGame, hKiller, hKiller, 0);
			return;
		}
		if (UnitGetType(hUnit) == UNIT_PLAYER)
		{
			ArenaAddScore(ptGame, hKiller, hUnit, 1);
			ArenaAddScore(ptGame, hKiller, hUnit, 2);
			ArenaAddScore(ptGame, hUnit, hKiller, 4);
			ArenaAddScore(ptGame, hUnit, hKiller, 5);
		}
		else if (UnitGetType(hUnit) == UNIT_MONSTER)
			ArenaAddScore(ptGame, hKiller, hUnit, 3);
		break;
	case UNIT_MONSTER:
		if (UnitGetType(hUnit) == UNIT_PLAYER)
			ArenaAddScore(ptGame, hUnit, hKiller, 6);
		break;
	}
}

static void __fastcall ArenaAddScore(GAME *ptGame, UNIT *hDestUnit, UNIT *hSrcUnit, int eScore)
{
	ARENAUNIT *ptArenaUnit;
	ARENAUNIT *ptSrcArenaUnit;
	ARENA *ptArena;
	int *pnScores;
	PLRINFO *ptInfo;

#line 115
	D2ASSERT(UnitGetType ( hDestUnit ) == UNIT_PLAYER);
	ptArenaUnit = (UnitGetPlrInfo(hDestUnit))->ptArenaUnit;
#line 119
	D2ASSERT(ptArenaUnit);
	pnScores = (int *)ArenaGetArena(ArenaGetScoreType(ptGame));
#line 125
	D2ASSERT(eScore < NUM_ARENA_SCORES);
	switch (eScore)
	{
	case 0:
	case 1:
	case 3:
	case 4:
	case 6:
		ptArenaUnit->nScore += pnScores[eScore];
		break;
	case 2:
	case 5:
		ptInfo = UnitGetPlrInfo(hSrcUnit);
		ptSrcArenaUnit = ptInfo->ptArenaUnit;
#line 140
		D2ASSERT(ptSrcArenaUnit);
		ptArenaUnit->nScore += pnScores[eScore] * ptSrcArenaUnit->nScore / 100;
		break;
	}
	ptArenaUnit->fSendScore = 1;
	ptArena = ptGame->ptArena;
#line 148
	D2ASSERT(ptArena);
	ptArena->dwFlags |= 1024;
	UnitRoomAddToChangedList(hSrcUnit);
}

void __fastcall ArenaUnitClear(GAME *ptGame, UNIT *hUnit)
{
	ARENAUNIT *ptArenaUnit;

#line 197
	D2ASSERT(UnitGetType ( hUnit ) == UNIT_PLAYER);
	ptArenaUnit = (UnitGetPlrInfo(hUnit))->ptArenaUnit;
#line 201
	D2ASSERT(ptArenaUnit);
	ptArenaUnit->fSendScore = 0;
}

void __fastcall ArenaClearTagSendFlag(GAME *ptGame)
{
	if (ptGame->ptArena)
		ptGame->ptArena->dwFlags &= ~1024;
}

static __inline DWORD ArenaUnitGetTagGate(UNIT *hUnit)
{
	ARENAUNIT *ptArenaUnit;

	ptArenaUnit = (UnitGetPlrInfo(hUnit))->ptArenaUnit;
#line 219
	D2ASSERT(ptArenaUnit);
	return ptArenaUnit->fSendScore;
}

static __inline WORD ArenaUnitGetTag(UNIT *hUnit);
static __inline WORD ArenaUnitGetTag(UNIT *hUnit)
{
	ARENAUNIT *ptArenaUnit;

	ptArenaUnit = (UnitGetPlrInfo(hUnit))->ptArenaUnit;
#line 229
	D2ASSERT(ptArenaUnit);
	return (WORD)ptArenaUnit->nScore;
}

void __fastcall ArenaSendTagsToClient(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hUnit;
	UNIT *hOwnUnit;
	CLIENT *ptOther;

	if (ptGame->ptArena == NULL || !(ptGame->ptArena->dwFlags & 1024))
		return;
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit && ArenaUnitGetTagGate(hUnit))
		SCmdSendArenaTag(ptClient, hUnit->dwId, ArenaUnitGetTag(hUnit));
	if (!ClientTestSeesOtherTags(ptClient))
		return;
	hOwnUnit = ClientGetPlayerUnit(ptClient, FALSE);
	for (ptOther = ptGame->ptClientList; ptOther; ptOther = ptOther->ptNextInGame)
	{
		hUnit = ClientGetPlayerUnit(ptOther, FALSE);
		if (ptOther->dwState == 4 && hUnit && hUnit != hOwnUnit && ArenaUnitGetTagGate(hUnit))
			SCmdSendArenaTag(ptClient, hUnit->dwId, ArenaUnitGetTag(hUnit));
	}
}

void __fastcall ArenaSendTagsOnJoin(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hUnit;
	CLIENT *ptOther;

	ClientGetPlayerUnit(ptClient, FALSE);
	for (ptOther = ptGame->ptClientList; ptOther; ptOther = ptOther->ptNextInGame)
	{
		hUnit = ClientGetPlayerUnit(ptOther, FALSE);
		if (ptOther->dwState == 4 && hUnit)
			SCmdSendArenaTag(ptClient, hUnit->dwId, ArenaUnitGetTag(hUnit));
	}
	hUnit = ClientGetPlayerUnit(ptClient, TRUE);
	if (ptClient->dwState != 4 && hUnit)
		SCmdSendArenaTag(ptClient, hUnit->dwId, ArenaUnitGetTag(hUnit));
}

DWORD __fastcall ArenaTestRequiredFlag(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	if (ptArena->dwFlags & 4)
		return TRUE;
	return FALSE;
}

DWORD __fastcall ArenaTestNoActChange(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	if (ptArena->dwFlags & 2)
		return TRUE;
	return FALSE;
}

DWORD __fastcall ArenaHasGuild(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	if (ptArena->dwFlags & 0x10000)
		return TRUE;
	return FALSE;
}

DWORD __fastcall ArenaGetFlags(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 313
	D2ASSERT(ptArena);
	return ptArena->dwFlags;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0053fd70, 0053fda0): lines 323 and 333 behind ArenaGetFlags' 313, which is 1.10's */
DWORD __fastcall ArenaTestFlags(GAME *ptGame, DWORD dwFlags)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 323
	D2ASSERT(ptArena);
	return ptArena->dwFlags & dwFlags;
}

void __fastcall ArenaSetFlags(GAME *ptGame, DWORD dwFlags, BOOL fSet)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 333
	D2ASSERT(ptArena);
	if (fSet)
		ptArena->dwFlags |= dwFlags;
	else
		ptArena->dwFlags &= ~dwFlags;
}

BOOL __fastcall ArenaUnitAlwaysFalse(GAME *ptGame, UNIT *hUnit)
{
	return FALSE;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0053fe00, 0053fe40), in the row of the other readers */
DWORD __fastcall ArenaTestFlag40(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	return (ptArena->dwFlags >> 6) & 1;
}

DWORD __fastcall ArenaTestFlag80(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	return (ptArena->dwFlags >> 7) & 1;
}

DWORD __fastcall ArenaTestCharTemplate(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	return (ptArena->dwFlags >> 8) & 1;
}

DWORD __fastcall ArenaGetType(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 370
	D2ASSERT(ptArena);
	return ptArena->bType;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0053fed0), in the row of the other readers */
DWORD __fastcall ArenaTestFlag200(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	return (ptArena->dwFlags >> 9) & 1;
}
