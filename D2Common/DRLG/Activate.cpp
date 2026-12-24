/* The statement logic of sRoomEnterRing, sRoomHoldNear and sRoomHold follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DRLG\\Activate.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "Drlg.h"

static DWORD sgdwClientCount = 0;
static DWORD sgdwClientBuilt = 0;
static DWORD sgdwServerCount = 0;
static DWORD sgdwServerBuilt = 0;

typedef void (__fastcall *PFNROOMSTATE)(ROOM *ptRoom);

static __inline void sRoomUnlink(ROOM *ptRoom)
{
	if (ptRoom->ptRingPrev && ptRoom->ptRingNext)
	{
		ptRoom->ptRingPrev->ptRingNext = ptRoom->ptRingNext;
		ptRoom->ptRingNext->ptRingPrev = ptRoom->ptRingPrev;
		ptRoom->ptRingPrev = NULL;
		ptRoom->ptRingNext = NULL;
	}
}

static __inline void sRoomLink(ROOM *ptRoom, BYTE bRing)
{
	ROOM *ptHead;

	ptHead = &ptRoom->ptDrlgLevel->ptDrlg->atRings[bRing];
	ptRoom->ptRingNext = ptHead;
	ptRoom->ptRingPrev = ptHead->ptRingPrev;
	ptHead->ptRingPrev->ptRingNext = ptRoom;
	ptHead->ptRingPrev = ptRoom;
	ptRoom->bRing = bRing;
}

static __inline BOOL sRoomIsFree(ROOM *ptRoom, int nLast)
{
	int i;

	for (i = 0; i <= nLast; i++)
	{
		if (ptRoom->awHoldCounts[i])
			return FALSE;
	}
	return TRUE;
}

static __inline void sRoomBuildGameRoom(struct D2POOLSYSTEM *pPool, ROOM *ptRoom)
{
	DRLGACTCTX *ptAct;

	ptAct = ptRoom->ptDrlgLevel->ptDrlg;
	if (!ptRoom->nNumNear)
		DrlgRoomBuildNear(pPool, ptRoom);
	RoomTileBuildA(ptRoom);
	RoomTileBuildB(ptRoom);
	DrlgRoomNewGameRoom(ptAct, ptRoom);
	ptAct->bNumTickBuilds++;
	ptAct->dwNumRoomsBuilt++;
}

static void __fastcall sRoomEnterRelinkOnly(ROOM *ptRoom)
{
	if (ptRoom->bRing)
	{
		sRoomUnlink(ptRoom);
		sRoomLink(ptRoom, 0);
	}
}

static void __fastcall sRoomEnterBuildGameRoom(ROOM *ptRoom)
{
	DRLGACTCTX *ptAct;

	if (!ptRoom->ptGameRoom && !(ptRoom->dwFlags & 1048576))
	{
		ptAct = ptRoom->ptDrlgLevel->ptDrlg;
		sRoomBuildGameRoom(ptAct->pMemPool, ptRoom);
		ptAct->bTicksToUpdate = DrlgTestClient(ptAct) ? 5 : 7;
	}
	if (ptRoom->bRing > 1)
	{
		sRoomUnlink(ptRoom);
		sRoomLink(ptRoom, 1);
	}
}

static void __fastcall sRoomEnterIfTilesSet(ROOM *ptRoom)
{
	if (!(ptRoom->dwFlags & 16777216))
		return;
	if (ptRoom->dwKind == 2 && !(ptRoom->dwFlags & 33554432))
		return;
	if (ptRoom->bRing <= 2)
		return;
	sRoomUnlink(ptRoom);
	sRoomLink(ptRoom, 2);
	if (ptRoom->awHoldCounts[1])
		sRoomEnterBuildGameRoom(ptRoom);
}

static void __fastcall sRoomEnterInitTiles(ROOM *ptRoom)
{
	if (!(ptRoom->dwFlags & 16777216))
		RoomTileInit(ptRoom);
	if (ptRoom->dwKind == 2 && !(ptRoom->dwFlags & 33554432))
		PresetRoomLoadUnits(ptRoom);
	if (ptRoom->bRing > 3)
	{
		sRoomUnlink(ptRoom);
		sRoomLink(ptRoom, 3);
	}
}

static __inline void sRoomSettle(ROOM *ptRoom)
{
	BYTE bRing;

	if (ptRoom->bRing < 4 && ptRoom->awHoldCounts[ptRoom->bRing])
		return;
	for (bRing = 0; bRing < 4; bRing++)
	{
		if (ptRoom->awHoldCounts[bRing])
			break;
	}
	if (ptRoom->bRing != bRing)
	{
		sRoomUnlink(ptRoom);
		if (bRing < 4)
			sRoomLink(ptRoom, bRing);
	}
	ptRoom->bRing = bRing;
}

static void __fastcall sRoomLeaveSettleA(ROOM *ptRoom)
{
	sRoomSettle(ptRoom);
}

static void __fastcall sRoomLeaveSettleB(ROOM *ptRoom)
{
	sRoomSettle(ptRoom);
}

static void __fastcall sRoomLeaveSettleC(ROOM *ptRoom)
{
	sRoomSettle(ptRoom);
}

static void __fastcall sRoomLeaveUnloadIfFree(ROOM *ptRoom)
{
	if (ptRoom->bRing == 4)
		return;
	sRoomSettle(ptRoom);
	if (ptRoom->bRing == 4 && DrlgTestClient(ptRoom->ptDrlgLevel->ptDrlg))
		RoomTileUnload(ptRoom, FALSE);
}

static PFNROOMSTATE sgpfnRoomStates[8] =
{
	sRoomEnterRelinkOnly, sRoomEnterBuildGameRoom, sRoomEnterIfTilesSet, sRoomEnterInitTiles,
	sRoomLeaveSettleA, sRoomLeaveSettleB, sRoomLeaveSettleC, sRoomLeaveUnloadIfFree,
};

static __inline void sRoomEnterRing(ROOM *ptRoom, int nRing)
{
	if (ptRoom->bRing >= nRing && sRoomIsFree(ptRoom, nRing))
		sgpfnRoomStates[nRing](ptRoom);
}

static void __fastcall sRoomHoldNear(struct D2POOLSYSTEM *pPool, ROOM *ptRoom, BYTE bDistance);
static void __fastcall sRoomReleaseNear(ROOM *ptRoom, BYTE bDistance);

static __inline void sRoomHold(ROOM *ptRoom, BYTE bRing)
{
	sRoomHoldNear(ptRoom->ptDrlgLevel->ptDrlg->pMemPool, ptRoom, bRing + 1);
	sRoomEnterRing(ptRoom, bRing);
	ptRoom->awHoldCounts[bRing]++;
}

void __fastcall DrlgRoomEnterClient(DRLGACTCTX *ptAct, DWORD nLevelId, int nX, int nY, ROOM *ptHint)
{
	DRLGLEVEL *ptLevel;
	ROOM *ptRoom;

	ptLevel = DrlgGetLevel(ptAct, nLevelId);
	if (ptHint && ptHint->ptDrlgLevel->eLevelId != nLevelId)
		ptHint = NULL;
	ptRoom = DrlgActFindRoom(nX, nY, ptAct, ptHint, ptLevel);
	if (ptRoom->awHoldCounts[1])
		return;
	sRoomHold(ptRoom, 1);
}

static void __fastcall sRoomHoldNear(struct D2POOLSYSTEM *pPool, ROOM *ptRoom, BYTE bDistance)
{
	ROOM *ptNear;
	int i;

	if (!ptRoom->nNumNear)
		DrlgRoomBuildNear(pPool, ptRoom);
	if (bDistance < 3)
	{
		for (i = 0; i < ptRoom->nNumNear; i++)
		{
			ptNear = ptRoom->pptVisibleRooms[i];
			sRoomHoldNear(pPool, ptNear, bDistance + 1);
			sRoomEnterRing(ptNear, bDistance);
			ptNear->awHoldCounts[bDistance]++;
		}
	}
	else
	{
		for (i = 0; i < ptRoom->nNumNear; i++)
		{
			ptNear = ptRoom->pptVisibleRooms[i];
			sRoomEnterRing(ptNear, bDistance);
			ptNear->awHoldCounts[bDistance]++;
		}
	}
}

void __fastcall DrlgRoomLeaveClient(DRLGACTCTX *ptAct, DWORD nLevelId, int nX, int nY, ROOM *ptHint)
{
	DRLGLEVEL *ptLevel;
	ROOM *ptRoom;

	ptLevel = DrlgGetLevel(ptAct, nLevelId);
	if (ptHint && ptHint->ptDrlgLevel->eLevelId != nLevelId)
		ptHint = NULL;
	ptRoom = DrlgActFindRoom(nX, nY, ptAct, ptHint, ptLevel);
	if (!ptRoom || !ptRoom->awHoldCounts[1])
		return;
	ptRoom->awHoldCounts[1]--;
	sgpfnRoomStates[5](ptRoom);
	sRoomReleaseNear(ptRoom, 2);
}

static void __fastcall sRoomReleaseNear(ROOM *ptRoom, BYTE bDistance)
{
	ROOM *ptNear;
	int i;

	for (i = 0; i < ptRoom->nNumNear; i++)
	{
		ptNear = ptRoom->pptVisibleRooms[i];
		if (ptNear)
		{
			ptNear->awHoldCounts[bDistance]--;
			sgpfnRoomStates[4 + bDistance](ptNear);
			if (bDistance < 3)
				sRoomReleaseNear(ptNear, bDistance + 1);
		}
	}
}

void __fastcall DrlgRoomSwitch(ROOM *ptFrom, ROOM *ptTo)
{
	if (ptFrom == ptTo)
		return;
	if (ptTo)
	{
		sRoomHold(ptTo, 0);
	}
	if (ptFrom && ptFrom->awHoldCounts[0])
	{
		ptFrom->awHoldCounts[0]--;
		sgpfnRoomStates[4](ptFrom);
		sRoomReleaseNear(ptFrom, 1);
	}
}

GAMEROOM *__fastcall DrlgRoomBuild(ROOM *ptRoom)
{
	if (!(ptRoom->dwFlags & 16777216))
		RoomTileInit(ptRoom);
	if (!(ptRoom->dwFlags & 33554432) && ptRoom->dwKind == 2)
		PresetRoomLoadUnits(ptRoom);
	if (!(ptRoom->dwFlags & 1048576))
		sRoomBuildGameRoom(ptRoom->ptDrlgLevel->ptDrlg->pMemPool, ptRoom);
	return ptRoom->ptGameRoom;
}

GAMEROOM *__fastcall DrlgLevelGetRoom(DRLGACTCTX *ptAct, int nX, int nY)
{
	ROOM *ptRoom;

	ptRoom = DrlgActFindRoom(nX, nY, ptAct, NULL, NULL);
	if (ptRoom)
		return DrlgRoomBuild(ptRoom);
	return NULL;
}

void __fastcall DrlgActInitRooms(DRLGACTCTX *ptAct)
{
	DWORD i;

	for (i = 0; i < 4; i++)
	{
		ptAct->atRings[i].ptRingNext = &ptAct->atRings[i];
		ptAct->atRings[i].ptRingPrev = &ptAct->atRings[i];
		ptAct->atRings[i].bRing = (BYTE)i;
	}
}

GAMEROOM *__fastcall DrlgActGetFirstActiveRoom(DRLGACTCTX *ptAct)
{
	ROOM *ptRoom;

	ptRoom = ptAct->atRings[0].ptRingNext;
	if (ptRoom == &ptAct->atRings[0] || !ptRoom)
	{
		ptRoom = ptAct->atRings[1].ptRingNext;
		if (ptRoom == &ptAct->atRings[1] || !ptRoom)
			return NULL;
	}
	return ptRoom->ptGameRoom;
}

static __inline BOOL sRoomIsInRing(ROOM *ptRoom, int nRing)
{
	if (ptRoom->bRing == nRing)
		return TRUE;
	return FALSE;
}

GAMEROOM *__fastcall DrlgActGetNextActiveRoom(DRLGACTCTX *ptAct, ROOM *ptRoom)
{
	BYTE bRing;
	ROOM *ptNext;

	bRing = ptRoom->bRing;
	ptNext = ptRoom->ptRingNext;
	if (sRoomIsInRing(ptRoom, 0) && ptNext == &ptAct->atRings[bRing])
	{
		ptNext = ptAct->atRings[1].ptRingNext;
		if (ptNext == &ptAct->atRings[1])
			return NULL;
	}
	if (ptNext)
		return ptNext->ptGameRoom;
	return NULL;
}

void __fastcall DrlgGetBuiltCounts(DWORD *pdwClientBuilt, DWORD *pdwClientCount, DWORD *pdwServerBuilt, DWORD *pdwServerCount)
{
	*pdwClientBuilt = sgdwClientBuilt;
	*pdwClientCount = sgdwClientCount;
	*pdwServerBuilt = sgdwServerBuilt;
	*pdwServerCount = sgdwServerCount;
}

void __stdcall DrlgActUpdateRooms(DRLGACTCTX *ptAct)
{
	ROOM *ptStart;
	ROOM *ptRoom;

	if (DrlgTestClient(ptAct))
	{
		sgdwClientBuilt = ptAct->dwNumRoomsBuilt;
		sgdwClientCount = ptAct->dwNumRoomsUnloaded;
	}
	else
	{
		sgdwServerBuilt = ptAct->dwNumRoomsBuilt;
		sgdwServerCount = ptAct->dwNumRoomsUnloaded;
	}
	if (ptAct->bNumTickBuilds > 1)
	{
		ptAct->bNumTickBuilds = 0;
		return;
	}
	if (--ptAct->bTicksToUpdate)
		return;
	ptAct->bTicksToUpdate = DrlgTestClient(ptAct) ? 5 : 7;
	if (!ptAct->ptRingCursor || ptAct->ptRingCursor->bRing != 2)
		ptAct->ptRingCursor = ptAct->atRings[2].ptRingNext;
	ptStart = ptAct->ptRingCursor;
	if (!ptStart)
		return;
	ptRoom = ptStart;
	do
	{
		if (!(ptRoom->dwFlags & 1048576) && ptRoom != &ptAct->atRings[2] && !ptRoom->ptGameRoom)
			sRoomBuildGameRoom(ptAct->pMemPool, ptRoom);
		ptRoom = ptRoom->ptRingNext;
	} while (ptRoom != ptStart && ptAct->bNumTickBuilds < 1);
	ptAct->ptRingCursor = ptRoom;
	ptAct->bNumTickBuilds = 0;
}

BOOL __fastcall DrlgRoomCanRelease(ROOM *ptRoom)
{
	ROOM *ptOther;
	int nLevelId;

	if (ptRoom->dwFlags & 4194304)
		return FALSE;
#line 743
	D2ASSERT(!DrlgTestClient (DrlgRoomGetDrlg (ptRoom)));
	if (ptRoom->bRing <= 1)
		return FALSE;
	nLevelId = ptRoom->ptDrlgLevel->eLevelId;
	if (DrlgLevelIsTown(nLevelId) || nLevelId == 120)
	{
		for (ptOther = ptRoom->ptDrlgLevel->ptRoomFirst; ptOther; ptOther = ptOther->ptLevelNext)
		{
			if (ptOther->bRing <= 1)
				return FALSE;
		}
	}
	return TRUE;
}

void __fastcall DrlgRoomSetHold(ROOM *ptRoom, BOOL fClear)
{
	if (fClear)
		ptRoom->dwFlags &= ~4194304;
	else
		ptRoom->dwFlags |= 4194304;
}

BYTE __fastcall DrlgRoomGetState(ROOM *ptRoom)
{
	return ptRoom->bRing;
}
