#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\CUnitEvent.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "UNIT/UnitEvent.h"

void __fastcall UnitEventFreeAll(UNIT *ptUnit)
{
	UNITEVENT *ptEvent;
	UNITEVENT *ptNext;

	if (!ptUnit)
		return;
	for (ptEvent = (UNITEVENT *)ptUnit->ptEventHandlers; ptEvent; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptNext;
#line 47
		D2FREEPOOL(ptUnit->ptMemPool, ptEvent);
	}
	ptUnit->ptEventHandlers = NULL;
}

UNITEVENT *__fastcall UnitEventAdd(UNIT *ptUnit, int nEvent, DWORD dwArg1, DWORD dwArg2, PFNUNITEVENT pfnCallback, DWORD dwType, DWORD dwState)
{
	UNITEVENT *ptEvent;

	if (!ptUnit)
		return NULL;
#line 72
	ptEvent = (UNITEVENT *)D2ALLOCPOOL(ptUnit->ptMemPool, sizeof(UNITEVENT));
	memset(ptEvent, 0, sizeof(UNITEVENT));
	ptEvent->nEvent = nEvent;
	ptEvent->dwArg1 = dwArg1;
	ptEvent->dwArg2 = dwArg2;
	ptEvent->pfnCallback = pfnCallback;
	ptEvent->ptNext = (UNITEVENT *)ptUnit->ptEventHandlers;
	ptEvent->dwType = dwType;
	ptEvent->dwState = dwState;
	if (ptUnit->ptEventHandlers)
		((UNITEVENT *)ptUnit->ptEventHandlers)->ptPrev = ptEvent;
	ptUnit->ptEventHandlers = ptEvent;
	return ptEvent;
}

void __fastcall UnitEventFree(UNIT *ptUnit, DWORD dwType, DWORD dwState)
{
	UNITEVENT *ptEvent;
	UNITEVENT *ptNext;

	if (!ptUnit)
		return;
	for (ptEvent = (UNITEVENT *)ptUnit->ptEventHandlers; ptEvent; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptNext;
		if (ptEvent->dwType == dwType && ptEvent->dwState == dwState)
		{
			if (ptEvent->ptPrev)
				ptEvent->ptPrev->ptNext = ptEvent->ptNext;
			else
				ptUnit->ptEventHandlers = ptEvent->ptNext;
			if (ptEvent->ptNext)
				ptEvent->ptNext->ptPrev = ptEvent->ptPrev;
#line 128
			D2FREEPOOL(ptUnit->ptMemPool, ptEvent);
		}
	}
}

int __fastcall UnitEventRun(int nEvent, UNIT *ptUnit, UNIT *ptOther, DWORD dwArg)
{
	UNITEVENT *ptEvent;
	UNITEVENT *ptNext;
	int nResult;

	if (!ptUnit)
		return 0;
	nResult = 0;
	for (ptEvent = (UNITEVENT *)ptUnit->ptEventHandlers; ptEvent; ptEvent = ptNext)
	{
		ptNext = ptEvent->ptNext;
		if (ptEvent->nEvent == nEvent)
			nResult = ptEvent->pfnCallback(nEvent, ptUnit, ptOther, dwArg, ptEvent->dwArg1, ptEvent->dwArg2);
	}
	return nResult;
}
