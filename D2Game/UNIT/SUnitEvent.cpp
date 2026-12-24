/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\UNIT\\SUnitEvent.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "SUnitEvent.h"

#define SUNITEVENT_RUNNING	1
#define SUNITEVENT_REMOVE	2

struct SUNITEVENTREC
{
	BYTE		bEvent;
	BYTE		unobserved_1;
	WORD		wFlags;
	DWORD		dwKey;
	DWORD		dwOwner;
	int			nSkill;
	int			nLevel;
	PFNSUNITEVENT pfnEvent;
	struct SUNITEVENTREC *ptPrev;
	struct SUNITEVENTREC *ptNext;
};
#define SUNITEVENTS(hUnit)	(*(struct SUNITEVENTREC **)&(hUnit)->ptEventHandlers)

void __fastcall SUnitEventFree(GAME *ptGame, UNIT *hUnit)
{
	struct SUNITEVENTREC *ptEvent;
	struct SUNITEVENTREC *ptNext;

	if (hUnit == NULL)
		return;
	for (ptEvent = SUNITEVENTS(hUnit); ptEvent != NULL; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptNext;
#line 61
		D2FREEPOOL(ptGame->pMemPool, ptEvent);
	}
	SUNITEVENTS(hUnit) = NULL;
}

struct SUNITEVENT *__fastcall SUnitEventAdd(GAME *ptGame, UNIT *hUnit, BYTE eEvent, int nSkill, int nLevel, PFNSUNITEVENT pfnEvent, DWORD dwKey, DWORD dwOwner)
{
	struct SUNITEVENTREC *ptEvent;

	if (hUnit == NULL)
		return NULL;
#line 87
	ptEvent = (struct SUNITEVENTREC *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(struct SUNITEVENTREC));
	memset(ptEvent, 0, sizeof(*ptEvent));
	ptEvent->bEvent = eEvent;
	ptEvent->nSkill = nSkill;
	ptEvent->nLevel = nLevel;
	ptEvent->pfnEvent = pfnEvent;
	ptEvent->ptNext = SUNITEVENTS(hUnit);
	ptEvent->dwKey = dwKey;
	ptEvent->dwOwner = dwOwner;
	if (SUNITEVENTS(hUnit) != NULL)
		SUNITEVENTS(hUnit)->ptPrev = ptEvent;
	SUNITEVENTS(hUnit) = ptEvent;
	return (struct SUNITEVENT *)ptEvent;
}

static __inline void SUnitEventUnlink(UNIT *hUnit, struct SUNITEVENTREC *ptEvent)
{
	if (ptEvent->ptPrev != NULL)
		ptEvent->ptPrev->ptNext = ptEvent->ptNext;
	else
		SUNITEVENTS(hUnit) = ptEvent->ptNext;
	if (ptEvent->ptNext != NULL)
		ptEvent->ptNext->ptPrev = ptEvent->ptPrev;
}

void __fastcall SUnitEventRemove(GAME *ptGame, UNIT *hUnit, DWORD dwKey, DWORD dwOwner)
{
	struct SUNITEVENTREC *ptEvent;
	struct SUNITEVENTREC *ptNext;

	if (hUnit == NULL)
		return;
	for (ptEvent = SUNITEVENTS(hUnit); ptEvent != NULL; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptNext;
		if (ptEvent->dwKey == dwKey && ptEvent->dwOwner == dwOwner)
		{
			if (ptEvent->wFlags & SUNITEVENT_RUNNING)
				ptEvent->wFlags |= SUNITEVENT_REMOVE;
			else
			{
				SUnitEventUnlink(hUnit, ptEvent);
#line 149
				D2FREEPOOL(ptGame->pMemPool, ptEvent);
			}
		}
	}
}

struct SUNITEVENT *__fastcall SUnitEventFind(GAME *ptGame, UNIT *hUnit, DWORD dwKey, DWORD dwOwner, int nSkill)
{
	struct SUNITEVENTREC *ptEvent;
	struct SUNITEVENTREC *ptNext;

	if (hUnit == NULL)
		return NULL;
	for (ptEvent = SUNITEVENTS(hUnit); ptEvent != NULL; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptNext;
		if (ptEvent->dwKey == dwKey && ptEvent->dwOwner == dwOwner && ptEvent->nSkill == nSkill)
			return (struct SUNITEVENT *)ptEvent;
	}
	return NULL;
}

BOOL __fastcall SUnitEventRun(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage)
{
	struct SUNITEVENTREC *ptEvent;
	struct SUNITEVENTREC *ptNext;
	BOOL bResult;

	if (hUnit == NULL)
		return FALSE;
	bResult = FALSE;
	for (ptEvent = SUNITEVENTS(hUnit); ptEvent != NULL; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptNext;
		if (ptEvent->bEvent == eEvent)
		{
			ptEvent->wFlags |= SUNITEVENT_RUNNING;
			bResult = ptEvent->pfnEvent(ptGame, eEvent, hUnit, hOther, ptDamage, ptEvent->nSkill, ptEvent->nLevel);
			ptNext = ptEvent->ptNext;
			ptEvent->wFlags &= ~SUNITEVENT_RUNNING;
			if ((ptEvent->wFlags & SUNITEVENT_REMOVE) || !ptEvent->dwKey)
			{
				SUnitEventUnlink(hUnit, ptEvent);
#line 235
				D2FREEPOOL(ptGame->pMemPool, ptEvent);
			}
		}
	}
	return bResult;
}
