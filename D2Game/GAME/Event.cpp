/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\GAME\\Event.cpp"
#include "D2Macros.h"
#include <stdio.h>
#define D2_EVENT_CPP
#include "Event.h"
#include "../ITEMS/ItemMode.h"
#include "../MISSILES/MissMode.h"
#include "../MONSTER/MonsterMode.h"
#include "../OBJECTS/ObjMode.h"
#include "../PLAYER/PlrModes.h"
#include "../UNIT/SUnit.h"
#include "Fog.h"

#define NUM_EVENTS				15

DWORD gadwEventUnread[2];	/* STAND-IN: dead data: 1.10 has 8 bytes of .bss that nothing refers to between Clients.obj's and Game.obj's (0x6fd447f0); which object they are in is not known */
#define EVENT_LIST_NONE			(-1)
#define EVENT_UNREGISTERED_FLAG	2

#define EVENT_FLAG_RUNNING		1
#define EVENT_FLAG_PERSISTENT	4
#define EVENT_FLAG_REMOVE		8
#define EVENT_FRAMES			64
#define EVENT_LISTS				5
#define EVENTS_PER_HEADER		600
#define EVENT_LIST_PLAYER		0
#define EVENT_LIST_MONSTER		1
#define EVENT_LIST_MISSILE		2
#define EVENT_LIST_OBJECT		3
#define EVENT_LIST_ITEM			4

struct EVENT
{
	BYTE		eEventType;
	WORD		wFlags;
	int			nFrame;
	UNIT		*hUnit;
	DWORD		dwUnitId;
	DWORD		eUnitType;
	DWORD		dwArg1;
	DWORD		dwArg2;
	struct EVENT	*ptNext;
	struct EVENT	*ptPrev;
	struct EVENT	*ptUnitNext;
	struct EVENT	*ptUnitPrev;
	PFNUNITEVENT	pfnEvent;
};
typedef struct EVENT EVENT;

struct EVENTHEADER
{
	EVENT		atEvents[EVENTS_PER_HEADER];
	EVENT		*ptFree;
	struct EVENTHEADER	*ptNext;
};
typedef struct EVENTHEADER EVENTHEADER;

struct GAMEEVENTLIST
{
	int			nSlot;
	EVENT		*aptFrame[EVENT_LISTS][EVENT_FRAMES];
	EVENT		*aptFrameTail[EVENT_LISTS][EVENT_FRAMES];
	EVENT		*aptPersistent[EVENT_LISTS];
	EVENT		*ptCurrent;
	EVENTHEADER	*ptHeader;
};
typedef struct GAMEEVENTLIST GAMEEVENTLIST;

static const int sgnEventListIndex[6] =
{
	EVENT_LIST_PLAYER, EVENT_LIST_MONSTER, EVENT_LIST_OBJECT, EVENT_LIST_MISSILE, EVENT_LIST_ITEM,
	EVENT_LIST_NONE,
};

__inline EVENT **EventGetSlot(GAME *ptGame, DWORD eUnitType, int nFrame)
{
	GAMEEVENTLIST *ptGameEventList;
	int nList;

	nList = sgnEventListIndex[eUnitType];
	ptGameEventList = (GAMEEVENTLIST *)ptGame->hEvents;
	if (nFrame == -1)
		return &ptGameEventList->aptPersistent[nList];
	return &ptGameEventList->aptFrame[nList][nFrame % EVENT_FRAMES];
}

__inline EVENT **EventGetSlotTail(GAME *ptGame, DWORD eUnitType, int nFrame)
{
	if (nFrame == -1)
		return NULL;
	return &((GAMEEVENTLIST *)ptGame->hEvents)->aptFrameTail[sgnEventListIndex[eUnitType]][nFrame % EVENT_FRAMES];
}

__inline EVENTHEADER *EventHeaderNew(GAME *ptGame)
{
	EVENTHEADER *ptHeader;
	EVENT *ptEvent;
	int i;

#line 169
	ptHeader = (EVENTHEADER *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(EVENTHEADER));
	if (ptHeader == NULL)
		return NULL;
	memset(ptHeader, 0, sizeof(EVENTHEADER));
	ptEvent = ptHeader->atEvents;
	ptHeader->ptFree = ptEvent;
	for (i = 0; i < EVENTS_PER_HEADER - 1; i++)
	{
		ptEvent->ptNext = ptEvent + 1;
		ptEvent++;
	}
	ptEvent->ptNext = NULL;
	return ptHeader;
}

__inline EVENT *EventListAlloc(GAME *ptGame, GAMEEVENTLIST *ptGameEventList)
{
	EVENTHEADER *ptHeader;
	EVENT *ptEvent;

	for (ptHeader = ptGameEventList->ptHeader; ptHeader; ptHeader = ptHeader->ptNext)
	{
		if (ptHeader->ptFree)
			break;
	}
	if (ptHeader == NULL)
	{
		ptHeader = EventHeaderNew(ptGame);
		ptHeader->ptNext = ptGameEventList->ptHeader->ptNext;
		ptGameEventList->ptHeader->ptNext = ptHeader;
	}
	ptEvent = ptHeader->ptFree;
	ptHeader->ptFree = ptEvent->ptNext;
	memset(ptEvent, 0, sizeof(EVENT));
	return ptEvent;
}

static void EventListRelease(GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent)
{
	EVENTHEADER *ptHeader;

	ptHeader = ptGameEventList->ptHeader;
	ptEvent->ptNext = ptHeader->ptFree;
	ptEvent->ptPrev = NULL;
	ptHeader->ptFree = ptEvent;
	ptEvent->wFlags = EVENT_UNREGISTERED_FLAG;
}

__inline EVENT *EventNew(GAME *ptGame, UNIT *hUnit)
{
	EVENT *ptEvent;
	EVENT *ptUnitEvents;
	DWORD dwUnitId;

	ptEvent = EventListAlloc(ptGame, (GAMEEVENTLIST *)ptGame->hEvents);
	ptEvent->hUnit = hUnit;
	ptUnitEvents = UnitGetEventList(hUnit);
	ptEvent->ptUnitNext = ptUnitEvents;
	if (ptUnitEvents)
		ptUnitEvents->ptUnitPrev = ptEvent;
	ptEvent->ptUnitPrev = NULL;
	UnitSetEventList(hUnit, ptEvent);
	ptEvent->eUnitType = UnitGetType(hUnit);
	dwUnitId = UnitGetId(hUnit);
	ptEvent->wFlags &= ~EVENT_UNREGISTERED_FLAG;
	ptEvent->dwUnitId = dwUnitId;
	return ptEvent;
}

static void __fastcall EventRemove(GAME *ptGame, EVENT *ptEvent);

void __fastcall EventRemoveByType(GAME *ptGame, UNIT *hUnit, int eEventType, DWORD dwArg)
{
	EVENT *ptEvent;
	EVENT *ptNext;

	for (ptEvent = UnitGetEventList(hUnit); ptEvent; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptUnitNext;
		if (ptEvent->eEventType == eEventType && (!dwArg || ptEvent->dwArg1 == dwArg))
			EventRemove(ptGame, ptEvent);
	}
}

static void __fastcall EventRemove(GAME *ptGame, EVENT *ptEvent)
{
	GAMEEVENTLIST *ptGameEventList;
	EVENT **pptTail;

	ptGameEventList = (GAMEEVENTLIST *)ptGame->hEvents;
	if (ptEvent->wFlags & EVENT_FLAG_RUNNING)
	{
		ptEvent->wFlags |= EVENT_FLAG_REMOVE;
		return;
	}
	if (ptEvent == ptGameEventList->ptCurrent)
		ptGameEventList->ptCurrent = ptEvent->ptNext;
	if (ptEvent->ptPrev)
		ptEvent->ptPrev->ptNext = ptEvent->ptNext;
	else
		*EventGetSlot(ptGame, ptEvent->eUnitType, ptEvent->nFrame) = ptEvent->ptNext;
	if (ptEvent->ptNext)
		ptEvent->ptNext->ptPrev = ptEvent->ptPrev;
	else
	{
		pptTail = EventGetSlotTail(ptGame, ptEvent->eUnitType, ptEvent->nFrame);
		if (pptTail && *pptTail == ptEvent)
			*pptTail = ptEvent->ptPrev;
	}
	if (ptEvent->hUnit)
	{
		if (ptEvent->ptUnitNext)
			ptEvent->ptUnitNext->ptUnitPrev = ptEvent->ptUnitPrev;
		if (ptEvent->ptUnitPrev)
			ptEvent->ptUnitPrev->ptUnitNext = ptEvent->ptUnitNext;
		else
			UnitSetEventList(ptEvent->hUnit, ptEvent->ptUnitNext);
	}
	EventListRelease(ptGameEventList, ptEvent);
}

void __fastcall EventRemoveByFunction(GAME *ptGame, UNIT *hUnit, int eEventType, PFNUNITEVENT pfnEvent)
{
	EVENT *ptEvent;
	EVENT *ptNext;

	for (ptEvent = UnitGetEventList(hUnit); ptEvent; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptUnitNext;
		if (ptEvent->eEventType == eEventType && pfnEvent == ptEvent->pfnEvent)
			EventRemove(ptGame, ptEvent);
	}
}

void __fastcall EventUnitFree(GAME *ptGame, UNIT *hUnit)
{
	EVENT *ptEvent;
	EVENT *ptNext;

	for (ptEvent = UnitGetEventList(hUnit); ptEvent; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptUnitNext;
		EventRemove(ptGame, ptEvent);
		ptEvent->hUnit = NULL;
	}
	UnitSetEventList(hUnit, NULL);
}

void __fastcall EventUnitInit(GAME *ptGame, UNIT *hUnit)
{
	if (UnitGetEventList(hUnit))
		EventUnitFree(ptGame, hUnit);
	UnitSetEventList(hUnit, NULL);
}

void __fastcall EventListFree(GAME *ptGame)
{
	GAMEEVENTLIST *ptGameEventList;
	EVENTHEADER *ptHeader;
	EVENTHEADER *ptNext;

	ptGameEventList = (GAMEEVENTLIST *)ptGame->hEvents;
	if (ptGameEventList == NULL)
		return;
	for (ptHeader = ptGameEventList->ptHeader; ptHeader; ptHeader = ptNext)
	{
		ptNext = ptHeader->ptNext;
#line 788
		D2FREEPOOL(ptGame->pMemPool, ptHeader);
	}
#line 791
	D2FREEPOOL(ptGame->pMemPool, ptGameEventList);
	ptGame->hEvents = NULL;
}

void __fastcall EventListCreate(GAME *ptGame)
{
	GAMEEVENTLIST *ptGameEventList;

	if (ptGame->hEvents)
		EventListFree(ptGame);
#line 807
	ptGameEventList = (GAMEEVENTLIST *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(GAMEEVENTLIST));
	memset(ptGameEventList, 0, sizeof(GAMEEVENTLIST));
	ptGameEventList->ptHeader = EventHeaderNew(ptGame);
	ptGame->hEvents = ptGameEventList;
}

static void __fastcall EventRunPlayers(GAME *ptGame, GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent, BOOL bFrame);
static void __fastcall EventRunMonsters(GAME *ptGame, GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent, BOOL bFrame);
static void __fastcall EventRunObjects(GAME *ptGame, GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent, BOOL bFrame);
static void __fastcall EventRunMissiles(GAME *ptGame, GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent, BOOL bFrame);
static void __fastcall EventRunItems(GAME *ptGame, GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent, BOOL bFrame);

void __fastcall EventListRun(GAME *ptGame)
{
	GAMEEVENTLIST *ptGameEventList;

	ptGameEventList = (GAMEEVENTLIST *)ptGame->hEvents;
	ptGameEventList->nSlot = ptGame->nFrame % EVENT_FRAMES;
	EventRunMissiles(ptGame, ptGameEventList, ptGameEventList->aptPersistent[EVENT_LIST_MISSILE], FALSE);
	EventRunMissiles(ptGame, ptGameEventList, ptGameEventList->aptFrame[EVENT_LIST_MISSILE][ptGameEventList->nSlot], TRUE);
	EventRunPlayers(ptGame, ptGameEventList, ptGameEventList->aptPersistent[EVENT_LIST_PLAYER], FALSE);
	EventRunPlayers(ptGame, ptGameEventList, ptGameEventList->aptFrame[EVENT_LIST_PLAYER][ptGameEventList->nSlot], TRUE);
	EventRunMonsters(ptGame, ptGameEventList, ptGameEventList->aptPersistent[EVENT_LIST_MONSTER], FALSE);
	EventRunMonsters(ptGame, ptGameEventList, ptGameEventList->aptFrame[EVENT_LIST_MONSTER][ptGameEventList->nSlot], TRUE);
	EventRunObjects(ptGame, ptGameEventList, ptGameEventList->aptPersistent[EVENT_LIST_OBJECT], FALSE);
	EventRunObjects(ptGame, ptGameEventList, ptGameEventList->aptFrame[EVENT_LIST_OBJECT][ptGameEventList->nSlot], TRUE);
	EventRunItems(ptGame, ptGameEventList, ptGameEventList->aptPersistent[EVENT_LIST_ITEM], FALSE);
	EventRunItems(ptGame, ptGameEventList, ptGameEventList->aptFrame[EVENT_LIST_ITEM][ptGameEventList->nSlot], TRUE);
}

static void __fastcall EventRunPlayers(GAME *ptGame, GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent, BOOL bFrame)
{
	ptGameEventList->ptCurrent = NULL;
	if (bFrame)
	{
		for (; ptEvent; ptEvent = ptGameEventList->ptCurrent)
		{
			ptGameEventList->ptCurrent = ptEvent->ptNext;
			if (ptEvent->nFrame != ptGame->nFrame)
				continue;
			ptEvent->wFlags |= EVENT_FLAG_RUNNING;
			if (ptEvent->pfnEvent)
				ptEvent->pfnEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
			else
				PlrModeEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
			ptEvent->wFlags &= ~EVENT_FLAG_RUNNING;
			EventRemove(ptGame, ptEvent);
		}
		return;
	}
	for (; ptEvent; ptEvent = ptGameEventList->ptCurrent)
	{
		ptGameEventList->ptCurrent = ptEvent->ptNext;
		ptEvent->wFlags |= EVENT_FLAG_RUNNING;
		if (ptEvent->pfnEvent)
			ptEvent->pfnEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
		else
			PlrModeEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
		ptEvent->wFlags &= ~EVENT_FLAG_RUNNING;
		if (ptEvent->wFlags & EVENT_FLAG_REMOVE)
			EventRemove(ptGame, ptEvent);
	}
}

static void __fastcall EventRunMonsters(GAME *ptGame, GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent, BOOL bFrame)
{
	ptGameEventList->ptCurrent = NULL;
	if (bFrame)
	{
		for (; ptEvent; ptEvent = ptGameEventList->ptCurrent)
		{
			ptGameEventList->ptCurrent = ptEvent->ptNext;
			if (ptEvent->nFrame != ptGame->nFrame)
				continue;
			ptEvent->wFlags |= EVENT_FLAG_RUNNING;
			if (ptEvent->pfnEvent)
				ptEvent->pfnEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
			else
				MonsterModeProcessEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
			ptEvent->wFlags &= ~EVENT_FLAG_RUNNING;
			EventRemove(ptGame, ptEvent);
		}
		return;
	}
	for (; ptEvent; ptEvent = ptGameEventList->ptCurrent)
	{
		ptGameEventList->ptCurrent = ptEvent->ptNext;
		ptEvent->wFlags |= EVENT_FLAG_RUNNING;
		if (ptEvent->pfnEvent)
			ptEvent->pfnEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
		else
			MonsterModeProcessEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
		ptEvent->wFlags &= ~EVENT_FLAG_RUNNING;
		if (ptEvent->wFlags & EVENT_FLAG_REMOVE)
			EventRemove(ptGame, ptEvent);
	}
}

static void __fastcall EventRunObjects(GAME *ptGame, GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent, BOOL bFrame)
{
	ptGameEventList->ptCurrent = NULL;
	if (bFrame)
	{
		for (; ptEvent; ptEvent = ptGameEventList->ptCurrent)
		{
			ptGameEventList->ptCurrent = ptEvent->ptNext;
			if (ptEvent->nFrame != ptGame->nFrame)
				continue;
			ptEvent->wFlags |= EVENT_FLAG_RUNNING;
			if (ptEvent->pfnEvent)
				ptEvent->pfnEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
			else
				ObjectModeEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType);
			ptEvent->wFlags &= ~EVENT_FLAG_RUNNING;
			EventRemove(ptGame, ptEvent);
		}
		return;
	}
	for (; ptEvent; ptEvent = ptGameEventList->ptCurrent)
	{
		ptGameEventList->ptCurrent = ptEvent->ptNext;
		ptEvent->wFlags |= EVENT_FLAG_RUNNING;
		if (ptEvent->pfnEvent)
			ptEvent->pfnEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
		else
			ObjectModeEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType);
		ptEvent->wFlags &= ~EVENT_FLAG_RUNNING;
		if (ptEvent->wFlags & EVENT_FLAG_REMOVE)
			EventRemove(ptGame, ptEvent);
	}
}

static void __fastcall EventRunMissiles(GAME *ptGame, GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent, BOOL bFrame)
{
	ptGameEventList->ptCurrent = NULL;
	if (bFrame)
	{
		for (; ptEvent; ptEvent = ptGameEventList->ptCurrent)
		{
			ptGameEventList->ptCurrent = ptEvent->ptNext;
			if (ptEvent->nFrame != ptGame->nFrame)
				continue;
			ptEvent->wFlags |= EVENT_FLAG_RUNNING;
			if (ptEvent->pfnEvent)
				ptEvent->pfnEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
			else
				MissModeRun(ptGame, ptEvent->hUnit, ptEvent->eEventType);
			ptEvent->wFlags &= ~EVENT_FLAG_RUNNING;
			EventRemove(ptGame, ptEvent);
		}
		return;
	}
	for (; ptEvent; ptEvent = ptGameEventList->ptCurrent)
	{
		ptGameEventList->ptCurrent = ptEvent->ptNext;
		ptEvent->wFlags |= EVENT_FLAG_RUNNING;
		if (ptEvent->pfnEvent)
			ptEvent->pfnEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
		else
			MissModeRun(ptGame, ptEvent->hUnit, ptEvent->eEventType);
		ptEvent->wFlags &= ~EVENT_FLAG_RUNNING;
		if (ptEvent->wFlags & EVENT_FLAG_REMOVE)
			EventRemove(ptGame, ptEvent);
	}
}

static void __fastcall EventRunItems(GAME *ptGame, GAMEEVENTLIST *ptGameEventList, EVENT *ptEvent, BOOL bFrame)
{
	ptGameEventList->ptCurrent = NULL;
	if (bFrame)
	{
		for (; ptEvent; ptEvent = ptGameEventList->ptCurrent)
		{
			ptGameEventList->ptCurrent = ptEvent->ptNext;
			if (ptEvent->nFrame != ptGame->nFrame)
				continue;
			ptEvent->wFlags |= EVENT_FLAG_RUNNING;
			if (ptEvent->pfnEvent)
				ptEvent->pfnEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
			else
				ITEMSModeRunEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType);
			ptEvent->wFlags &= ~EVENT_FLAG_RUNNING;
			EventRemove(ptGame, ptEvent);
		}
		return;
	}
	for (; ptEvent; ptEvent = ptGameEventList->ptCurrent)
	{
		ptGameEventList->ptCurrent = ptEvent->ptNext;
		ptEvent->wFlags |= EVENT_FLAG_RUNNING;
		if (ptEvent->pfnEvent)
			ptEvent->pfnEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType, ptEvent->dwArg1, ptEvent->dwArg2);
		else
			ITEMSModeRunEvent(ptGame, ptEvent->hUnit, ptEvent->eEventType);
		ptEvent->wFlags &= ~EVENT_FLAG_RUNNING;
		if (ptEvent->wFlags & EVENT_FLAG_REMOVE)
			EventRemove(ptGame, ptEvent);
	}
}

int __fastcall EventGetFirstFrame(GAME *ptGame, UNIT *hUnit, int eEventType)
{
	EVENT *ptEvent;
	EVENT *ptNext;
	int nFrame;

	ptEvent = UnitGetEventList(hUnit);
	nFrame = 0;
	for (; ptEvent; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptUnitNext;
		if (ptEvent->eEventType == eEventType && ptEvent->nFrame > 0 && (ptEvent->nFrame < nFrame || !nFrame))
			nFrame = ptEvent->nFrame;
	}
	return nFrame;
}

__inline void EventAddPersistentBody(GAME *ptGame, UNIT *hUnit, int eEventType, PFNUNITEVENT pfnEvent, DWORD dwArg1, DWORD dwArg2)
{
	EVENT *ptEvent;
	EVENT **pptList;
	EVENT *ptHead;

	if (eEventType >= NUM_EVENTS)
		return;
	ptEvent = EventNew(ptGame, hUnit);
	ptEvent->eEventType = eEventType;
	ptEvent->nFrame = -1;
	ptEvent->wFlags |= EVENT_FLAG_PERSISTENT;
	ptEvent->dwArg1 = dwArg1;
	ptEvent->dwArg2 = dwArg2;
	ptEvent->pfnEvent = pfnEvent;
	pptList = EventGetSlot(ptGame, UnitGetType(hUnit), -1);
	ptHead = *pptList;
	ptEvent->ptNext = ptHead;
	ptEvent->ptPrev = NULL;
	if (ptHead)
		ptHead->ptPrev = ptEvent;
	*pptList = ptEvent;
}

static void __fastcall EventAddBody(GAME *ptGame, UNIT *hUnit, int eEventType, int nEventFrame, PFNUNITEVENT pfnEvent, DWORD dwArg1, DWORD dwArg2);

void __fastcall EventAdd(GAME *ptGame, UNIT *hUnit, int eEventType, int nEventFrame, DWORD dwArg1, DWORD dwArg2)
{
	EventAddBody(ptGame, hUnit, eEventType, nEventFrame, NULL, dwArg1, dwArg2);
}

static void __fastcall EventAddBody(GAME *ptGame, UNIT *hUnit, int eEventType, int nEventFrame, PFNUNITEVENT pfnEvent, DWORD dwArg1, DWORD dwArg2)
{
	EVENT *ptEvent;
	EVENT **pptSlot;
	EVENT *ptTail;

	if (eEventType >= NUM_EVENTS)
		return;
	if (nEventFrame == -1)
	{
		EventAddPersistent(ptGame, hUnit, eEventType, dwArg1, dwArg2);
		return;
	}
	if (nEventFrame <= ptGame->nFrame)
		nEventFrame = ptGame->nFrame + 1;
	if (UnitGetType(hUnit) == UNIT_MONSTER && eEventType == EVENT_RUN_AI && StatsGetState(hUnit, STATE_UNINTERRUPTABLE))
		SUnitSetStateEndLinked(hUnit, FALSE);
	ptEvent = EventNew(ptGame, hUnit);
	ptEvent->eEventType = eEventType;
	ptEvent->nFrame = nEventFrame;
	ptEvent->dwArg1 = dwArg1;
	ptEvent->dwArg2 = dwArg2;
	ptEvent->pfnEvent = pfnEvent;
	pptSlot = EventGetSlotTail(ptGame, ptEvent->eUnitType, nEventFrame);
	ptEvent->ptNext = NULL;
	ptTail = *pptSlot;
	ptEvent->ptPrev = ptTail;
	if (ptTail)
		ptTail->ptNext = ptEvent;
	*pptSlot = ptEvent;
	pptSlot = EventGetSlot(ptGame, ptEvent->eUnitType, ptEvent->nFrame);
	if (!*pptSlot)
		*pptSlot = ptEvent;
}

void __fastcall EventAddPersistent(GAME *ptGame, UNIT *hUnit, int eEventType, DWORD dwArg1, DWORD dwArg2)
{
	EventAddPersistentBody(ptGame, hUnit, eEventType, NULL, dwArg1, dwArg2);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00541680, behind EventAddPersistent); it calls EventHeaderNew, whose copy 1.10 has behind EventAddBody, so it stands behind that one */
void __fastcall EventAddPersistentFunction(GAME *ptGame, UNIT *hUnit, int eEventType, PFNUNITEVENT pfnEvent, DWORD dwArg1, DWORD dwArg2)
{
	EventAddPersistentBody(ptGame, hUnit, eEventType, pfnEvent, dwArg1, dwArg2);
}

void __fastcall EventAddFunction(GAME *ptGame, UNIT *hUnit, int eEventType, int nEventFrame, PFNUNITEVENT pfnEvent, DWORD dwArg1, DWORD dwArg2)
{
	EventAddBody(ptGame, hUnit, eEventType, nEventFrame, pfnEvent, dwArg1, dwArg2);
}

/* FIT: written for the fold order of the link: no caller and no witness; the first persistent event in the list of the unit's kind */
EVENT *__fastcall EventGetFirstPersistent(GAME *ptGame, UNIT *hUnit)
{
	int nType;

	nType = UnitGetType(hUnit);
	if (nType >= 6)
		return NULL;
	return ((GAMEEVENTLIST *)ptGame->hEvents)->aptPersistent[sgnEventListIndex[nType]];
}
