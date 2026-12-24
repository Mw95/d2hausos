/* The statement logic of UnitRoomAddUnit follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\UNITS\\UnitRoom.cpp"
#define D2_FOG_ASSERT_PROTOTYPE
#include "../D2Common.h"
#include "Macros.h"
#include "UnitsLocal.h"

#define DungeonTestRoomGame(hRoom, nX, nY) \
	((nX) >= (hRoom)->tRect.nX && (nX) < (hRoom)->tRect.nX + (hRoom)->tRect.nWidth && \
	(nY) >= (hRoom)->tRect.nY && (nY) < (hRoom)->tRect.nY + (hRoom)->tRect.nHeight)

static __inline void UnitRoomAssertInRoom(PTUNIT hUnit, PTGAMEROOM hRoom)
{
	GAMERECT atCopy[2];
	int nX, nY;
	PTUNIT ptWalk;

	DungeonRoomCopyRects(hRoom, atCopy);
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
#line 44
	D2ASSERT(DungeonTestRoomGame ( hRoom, nX, nY));
	for (ptWalk = hRoom->ptUnitFirst; ptWalk != NULL; ptWalk = ptWalk->ptRoomNext)
	{
#line 52
		D2ASSERTMSG(hUnit != ptWalk, "Unit being added to a room it is already in");
	}
}

static void UnitRoomAssertChangedListUnit(PTUNIT hUnit)
{
#line 115
	D2ASSERT(hUnit);
}

BOOL __stdcall UnitRoomAddUnit(PTUNIT ptUnit, PTGAMEROOM hRoom, BOOL fAssert)
{
	PTUNIT *pptUnitFirst;
	PTGAMEROOM hPathRoom;
	DWORD dwFlags;

#line 64
	D2ASSERT(ptUnit);
#line 65
	D2ASSERT(hRoom);

	UnitRoomAssertInRoom(ptUnit, hRoom);

	pptUnitFirst = DungeonRoomGetUnitListHead(hRoom);
#line 79
	D2ASSERT(pptUnitFirst);
	ptUnit->ptRoomNext = *pptUnitFirst;
	*pptUnitFirst = ptUnit;

	hPathRoom = UnitGetPathRoom(ptUnit);
	if (hPathRoom != NULL && !DungeonRoomTestSkipsChangedList(hPathRoom))
	{
		dwFlags = ptUnit->dwFlags0;
		if (!(dwFlags & 8192))
		{
			ptUnit->dwFlags0 = dwFlags | 8192;
			pptUnitFirst = DungeonRoomGetChangedListHead(hPathRoom, TRUE);
#line 134
			D2ASSERT(pptUnitFirst);
			ptUnit->ptChangedNext = *pptUnitFirst;
			*pptUnitFirst = ptUnit;
		}
	}

	switch (UnitGetType(ptUnit))
	{
	case UNIT_PLAYER:
		DungeonRoomIncPlayerUnits(hRoom);
		break;
	case UNIT_MONSTER:
		if (StatsUnitGetAlignment(ptUnit) == 2)
			DungeonRoomIncPlayerUnits(hRoom);
		break;
	}
	return TRUE;
}

void __stdcall AddUnitToRoom(PTUNIT ptUnit, PTGAMEROOM hRoom)
{
	UnitRoomAddUnit(ptUnit, hRoom, TRUE);
}

void __stdcall UnitRoomAddToChangedList(PTUNIT hUnit)
{
	PTGAMEROOM hRoom;
	PTUNIT *pptUnitFirst;
	DWORD dwFlags;
	DWORD dwResult;

	UnitRoomAssertChangedListUnit(hUnit);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	dwResult = DungeonRoomTestSkipsChangedList(hRoom);
	if (dwResult)
		return;
	dwFlags = hUnit->dwFlags0;
	if (dwFlags & 8192)
		return;
	hUnit->dwFlags0 = dwFlags | 8192;
	pptUnitFirst = DungeonRoomGetChangedListHead(hRoom, TRUE);
#line 134
	D2ASSERT(pptUnitFirst);
	hUnit->ptChangedNext = *pptUnitFirst;
	*pptUnitFirst = hUnit;
}

void __stdcall UnitRoomSortByTileY(PTGAMEROOM ptRoom)
{
	PTUNIT *pptUnitFirst;
	PTUNIT ptPrev, ptCur, ptNext;
	BOOL fMoved;
	int nY;

	pptUnitFirst = DungeonRoomGetUnitListHead(ptRoom);
	ptPrev = NULL;
	ptCur = *pptUnitFirst;
	if (ptCur == NULL)
		return;
	ptNext = ptCur->ptRoomNext;
	do
	{
		fMoved = FALSE;
		while (ptNext != NULL)
		{
			nY = UnitGetScreenY(ptCur);
			if (nY > (int)UnitGetScreenY(ptNext))
			{
				if (ptPrev != NULL)
					ptPrev->ptRoomNext = ptNext;
				else
					*pptUnitFirst = ptNext;
				ptCur->ptRoomNext = ptNext->ptRoomNext;
				ptPrev = ptNext;
				ptNext->ptRoomNext = ptCur;
				ptNext = ptCur->ptRoomNext;
				fMoved = TRUE;
			}
			else
			{
				ptPrev = ptCur;
				ptCur = ptNext;
				ptNext = ptNext->ptRoomNext;
			}
		}
	} while (fMoved);
}

void __stdcall UnitRoomLeave(PTUNIT ptUnit)
{
	PTUNITAUXBLOCK ptPath;

#line 202
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		ptPath = ptUnit->ptStaticPath;
		if (ptPath->hRoom != NULL)
			UnitRoomRemoveUnit(ptUnit);
		ptPath->hRoom = NULL;
		return;
	}
	StepLeaveRoom(ptUnit->ptPath);
}

void __stdcall UnitRoomClearChangedList(PTGAMEROOM ptRoom)
{
	PTUNIT *pptChangedFirst;
	PTUNIT ptCur, ptNext;

	pptChangedFirst = DungeonRoomGetChangedListHead(ptRoom, FALSE);
	ptCur = *pptChangedFirst;
	while (ptCur != NULL)
	{
		ptNext = ptCur->ptChangedNext;
		ptCur->dwFlags0 &= ~8192;
		ptCur->ptChangedNext = NULL;
		ptCur = ptNext;
	}
	*pptChangedFirst = NULL;
}

void __stdcall UnitRoomRemoveUnit(PTUNIT hUnit)
{
	PTUNIT ptUnit = hUnit;
	PTGAMEROOM hRoom;
	PTUNIT *pptUnitFirst;
	PTUNIT ptPrev, ptCur;
	BOOL fFound = FALSE;

#line 237
	D2ASSERT(hUnit);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
	{
#line 245
		D2ASSERT(! ptUnit->ptRoomNext);
		return;
	}

	pptUnitFirst = DungeonRoomGetUnitListHead(hRoom);
	ptPrev = NULL;
	ptCur = *pptUnitFirst;
	while (ptCur != NULL && ptCur != hUnit)
	{
		ptPrev = ptCur;
		ptCur = ptCur->ptRoomNext;
	}
	if (ptCur != NULL)
	{
		fFound = TRUE;
		if (ptPrev == NULL)
			*pptUnitFirst = ptCur->ptRoomNext;
		else
			ptPrev->ptRoomNext = ptCur->ptRoomNext;
		ptCur->ptRoomNext = NULL;

		switch (UnitGetType(hUnit)) {
		case UNIT_MONSTER:
			if (StatsUnitGetAlignment(hUnit) != 2)
				break;
		case UNIT_PLAYER:
			DungeonRoomDecPlayerUnits(hRoom);
		}
	}

	UnitRoomRemoveFromChangedList(hUnit);
	hUnit->dwFlags0 &= ~8192;
	if (fFound)
		UnitClearPathRoom(hUnit);
}

void __stdcall UnitRoomRemoveFromChangedList(PTUNIT hUnit)
{
	PTUNIT ptUnit = hUnit;
	PTGAMEROOM hRoom;
	PTUNIT *pptChangedFirst;
	PTUNIT ptPrev, ptCur;

#line 293
	D2ASSERT(hUnit);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
	{
#line 304
		D2ASSERT(! ptUnit->ptChangedNext);
		return;
	}

	pptChangedFirst = DungeonRoomGetChangedListHead(hRoom, FALSE);
	ptPrev = NULL;
	ptCur = *pptChangedFirst;
	while (ptCur != NULL)
	{
		if (ptCur == hUnit)
			break;
		ptPrev = ptCur;
		ptCur = ptCur->ptChangedNext;
	}
	if (ptCur != NULL)
	{
		if (ptPrev == NULL)
			*pptChangedFirst = ptCur->ptChangedNext;
		else
			ptPrev->ptChangedNext = ptCur->ptChangedNext;
		ptCur->ptChangedNext = NULL;
	}
}

BOOL __stdcall UnitRoomTestUnitInRoom(PTGAMEROOM ptRoom, PTUNIT hUnit)
{
	PTUNIT *pptUnitFirst;
	PTUNIT ptCur;

#line 332
	D2ASSERT(hUnit);
	if (ptRoom == NULL)
		return FALSE;
	pptUnitFirst = DungeonRoomGetUnitListHead(ptRoom);
	ptCur = *pptUnitFirst;
	while (ptCur != hUnit) {
		ptCur = ptCur->ptRoomNext;
		if (ptCur == NULL)
			return FALSE;
	}
	return TRUE;
}
