/* The statement logic of the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\GAME\\Targets.cpp"
#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "Targets.h"

#define TARGET_LISTNO_MAX_REGULAR 8
#define TARGET_LISTNO_TOTAL 10
#define TARGET_LISTNO_NULL 11

#define UnitGetTargetListNo(hUnit) ((hUnit)->nTargetListNo)

void __fastcall TargetsNewList(GAME *ptGame, UNIT *hUnit, DWORD dwFlags)
{
	int nListNo;
	TARGET *ptTarget;
	TARGET **pptList;

	if (ptGame == NULL || UnitGetType(hUnit) != UNIT_PLAYER || UnitGetTargetListNo(hUnit) != TARGET_LISTNO_NULL)
		return;
	pptList = ptGame->aptTargetList;
	for (nListNo = 0; nListNo < TARGET_LISTNO_MAX_REGULAR; pptList++, nListNo++)
		if (!*pptList)
			break;
	if (ptGame->nNumClients > TARGET_LISTNO_MAX_REGULAR || nListNo >= TARGET_LISTNO_MAX_REGULAR)
		return;
#line 57
	ptTarget = (TARGET *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(TARGET));
	if (ptTarget == NULL)
		return;
	memset(ptTarget, 0, sizeof(TARGET));
	ptTarget->hUnit = hUnit;
	ptTarget->dwFlags = dwFlags;
	*pptList = ptTarget;
	hUnit->nTargetListNo = nListNo;
}

void __fastcall TargetsAddToList(GAME *ptGame, UNIT *hUnit, DWORD dwFlags, int nListNo)
{
	TARGET *ptTargetHead;
	TARGET *ptTargetNew;

	if (ptGame == NULL || hUnit == NULL || UnitGetTargetListNo(hUnit) != TARGET_LISTNO_NULL || nListNo >= TARGET_LISTNO_MAX_REGULAR)
		return;
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptTargetHead = ptGame->aptTargetList[nListNo];
	if (ptTargetHead == NULL || ptTargetHead->hUnit == NULL)
		return;
#line 108
	ptTargetNew = (TARGET *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(TARGET));
	if (ptTargetNew == NULL)
		return;
	memset(ptTargetNew, 0, sizeof(TARGET));
	ptTargetNew->hUnit = hUnit;
	ptTargetNew->dwFlags = dwFlags;
	ptTargetNew->ptNext = ptTargetHead->ptNext;
	ptTargetNew->ptPrev = ptTargetHead;
	if (ptTargetHead->ptNext)
		ptTargetHead->ptNext->ptPrev = ptTargetNew;
	ptTargetHead->ptNext = ptTargetNew;
	hUnit->nTargetListNo = nListNo;
}

void __fastcall TargetsAddToFurtherList(GAME *ptGame, UNIT *hUnit, DWORD dwFlags, int nListNo)
{
	TARGET *ptFirst;
	TARGET *ptTargetNew;

	if (ptGame == NULL || hUnit == NULL || UnitGetTargetListNo(hUnit) != TARGET_LISTNO_NULL || nListNo < TARGET_LISTNO_MAX_REGULAR || nListNo >= TARGET_LISTNO_TOTAL)
		return;
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptFirst = ptGame->aptTargetList[nListNo];
#line 161
	ptTargetNew = (TARGET *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(TARGET));
	if (ptTargetNew == NULL)
		return;
	memset(ptTargetNew, 0, sizeof(TARGET));
	ptTargetNew->hUnit = hUnit;
	ptTargetNew->dwFlags = dwFlags;
	ptGame->aptTargetList[nListNo] = ptTargetNew;
	if (ptFirst)
	{
		ptTargetNew->ptNext = ptFirst;
		ptFirst->ptPrev = ptTargetNew;
	}
	hUnit->nTargetListNo = nListNo;
}

void __fastcall TargetsFreeList(GAME *ptGame, UNIT *hUnit)
{
	int nListNo;
	TARGET *ptTarget;
	TARGET *ptNext;
	UNIT *hTarget;

	if (ptGame == NULL || hUnit == NULL)
		return;
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	nListNo = UnitGetTargetListNo(hUnit);
	if (nListNo == TARGET_LISTNO_NULL)
		return;
	for (ptTarget = ptGame->aptTargetList[nListNo]; ptTarget; ptTarget = ptNext)
	{
		hTarget = ptTarget->hUnit;
		ptNext = ptTarget->ptNext;
		if (hTarget)
			hTarget->nTargetListNo = TARGET_LISTNO_NULL;
#line 232
		D2FREEPOOL(ptGame->pMemPool, ptTarget);
	}
	ptGame->aptTargetList[nListNo] = NULL;
}

void __fastcall TargetsRemove(GAME *ptGame, UNIT *hUnit)
{
	int nListNo;
	TARGET *ptTarget;
	TARGET *ptFirst;

	if (ptGame == NULL || hUnit == NULL)
		return;
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	nListNo = UnitGetTargetListNo(hUnit);
	if (nListNo == TARGET_LISTNO_NULL)
		return;
	ptTarget = ptGame->aptTargetList[nListNo];
	if (ptTarget == NULL)
		return;
	if (nListNo < TARGET_LISTNO_MAX_REGULAR)
	{
		for (ptTarget = ptTarget->ptNext; ptTarget; ptTarget = ptTarget->ptNext)
		{
			if (ptTarget->hUnit == hUnit)
			{
				ptTarget->ptPrev->ptNext = ptTarget->ptNext;
				if (ptTarget->ptNext)
					ptTarget->ptNext->ptPrev = ptTarget->ptPrev;
				break;
			}
		}
	}
	else
	{
		ptFirst = ptTarget;
		for (; ptTarget; ptTarget = ptTarget->ptNext)
		{
			if (ptTarget->hUnit == hUnit)
			{
				if (ptTarget == ptFirst)
				{
					ptGame->aptTargetList[nListNo] = ptTarget->ptNext;
					if (ptTarget->ptNext)
						ptTarget->ptNext->ptPrev = NULL;
				}
				else
				{
					ptTarget->ptPrev->ptNext = ptTarget->ptNext;
					if (ptTarget->ptNext)
						ptTarget->ptNext->ptPrev = ptTarget->ptPrev;
				}
				break;
			}
		}
	}
	if (ptTarget)
#line 322
		D2FREEPOOL(ptGame->pMemPool, ptTarget);
	hUnit->nTargetListNo = TARGET_LISTNO_NULL;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005b1b70) */
void __fastcall TargetsFreeAll(GAME *ptGame)
{
	struct TARGET *ptNode;
	int i;

	if (ptGame == NULL)
		return;
	for (i = 0, ptNode = ptGame->aptTargetList[0]; i < sizeof(ptGame->aptTargetList) / sizeof(ptGame->aptTargetList[0]); i++, ptNode = ptGame->aptTargetList[i])
	{
		if (ptNode && ptNode->hUnit)
			TargetsFreeList(ptGame, ptNode->hUnit);
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005b1bc0, 005b1c00) */
TARGET *__fastcall TargetsFind(UNIT *hUnit, GAME *ptGame)
{
	TARGET *ptTarget;

	if (ptGame == NULL || hUnit == NULL)
		return NULL;
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER)
		return NULL;
	if (hUnit->nTargetListNo == TARGET_LISTNO_NULL)
		return NULL;
	for (ptTarget = ptGame->aptTargetList[hUnit->nTargetListNo]; ptTarget; ptTarget = ptTarget->ptNext)
	{
		if (ptTarget->hUnit == hUnit)
			return ptTarget;
	}
	return NULL;
}

void __fastcall TargetsSetFlag(GAME *ptGame, UNIT *hUnit, DWORD dwFlag, BOOL fSet)
{
	TARGET *ptTarget;

	if (ptGame == NULL || hUnit == NULL)
		return;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		ptTarget = TargetsFind(hUnit, ptGame);
	else if (UnitGetType(hUnit) == UNIT_MONSTER)
		ptTarget = TargetsFind(hUnit, ptGame);
	else
		return;
	if (ptTarget == NULL)
		return;
	if (fSet)
		ptTarget->dwFlags |= dwFlag;
	else
		ptTarget->dwFlags &= ~dwFlag;
}
