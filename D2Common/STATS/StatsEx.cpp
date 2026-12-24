/* The statement logic of this file, StatsListCalcValue and StatsUnitAllocStats follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Stats\\StatsEx.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "../DATATBLS/DataTbls.h"
#include "../UNITS/UnitsLocal.h"

#define STATKEY_MAKE(nStat, nLayer)	(((nStat) << 16) + (nLayer))
#define STATKEY_GETSTAT(nKey)	((nKey) >> 16 & 0xffff)
#define COSTFLAG(ptCost, nFlag)	((ptCost)->abFlags[(nFlag) >> 3] & gdwBitMasks[(nFlag) & 7])

void __fastcall StatsListDestroy(PTSTATLIST ptList);

static __inline int StatArrayFindIndex(STATARRAY *ptArray, int nKey)
{
	STATENTRY *ptEntries;
	int nLow, nHigh, nMid;

	nHigh = ptArray->nEntries;
	nLow = 0;
	ptEntries = ptArray->ptEntries;
	while (nLow < nHigh)
	{
		nMid = nLow + (nHigh - nLow) / 2;
		if (nKey > ptEntries[nMid].nKey)
			nLow = nMid + 1;
		else if (nKey < ptEntries[nMid].nKey)
			nHigh = nMid;
		else
			return nMid;
	}
	return -1;
}

static __inline STATENTRY *StatArrayFindEntry(STATARRAY *ptArray, int nKey)
{
	int nIndex;

	nIndex = StatArrayFindIndex(ptArray, nKey);
	if (nIndex < 0)
		return NULL;
	else
		return &ptArray->ptEntries[nIndex];
}

static __inline int StatArrayFindPlace(STATARRAY *ptArray, int nKey)
{
	STATENTRY *ptEntries;
	int nLow, nHigh, nMid;

	ptEntries = ptArray->ptEntries;
	nLow = 0;
	nHigh = ptArray->nEntries;
	while (nLow < nHigh)
	{
		nMid = nLow + (nHigh - nLow) / 2;
		if (nKey > ptEntries[nMid].nKey)
			nLow = nMid + 1;
		else if (nKey < ptEntries[nMid].nKey)
			nHigh = nMid;
		else
			return -1;
	}
	return nLow;
}

static __inline int StatKeysFindPlace(STATKEYARRAY *ptArray, int nKey)
{
	int *pnKeys;
	int nLow, nHigh, nMid;

	pnKeys = ptArray->pnKeys;
	nHigh = ptArray->nKeys;
	nLow = 0;
	while (nLow < nHigh)
	{
		nMid = (nHigh - nLow) / 2 + nLow;
		if (nKey > pnKeys[nMid])
			nLow = nMid + 1;
		else if (nKey < pnKeys[nMid])
			nHigh = nMid;
		else
			return -1;
	}
	return nLow;
}

static void __fastcall StatsNoteChangedKey(STATS_STRUCT *ptStats, int nKey);

static STATENTRY *StatArrayInsert(struct D2POOLSYSTEM *pMemPool, STATARRAY *ptArray, int nKey)
{
	STATENTRY *ptEntry;
	int nIndex;

	nIndex = StatArrayFindPlace(ptArray, nKey);
	if (nIndex < 0)
		return NULL;
	if (ptArray->nEntries >= ptArray->nMaxEntries)
	{
		ptArray->nMaxEntries += 4;
#line 232
		ptArray->ptEntries = (STATENTRY *)ErrorManagerPoolRealloc(pMemPool, ptArray->ptEntries, ptArray->nMaxEntries * sizeof(STATENTRY), D2_THIS_FILE, __LINE__, 0);
	}
	if (nIndex < ptArray->nEntries)
		memmove(&ptArray->ptEntries[nIndex + 1], &ptArray->ptEntries[nIndex], (ptArray->nEntries - nIndex) * sizeof(STATENTRY));
	ptEntry = &ptArray->ptEntries[nIndex];
	ptEntry->nKey = nKey;
	ptEntry->nValue = 0;
	ptArray->nEntries++;
	return ptEntry;
}

static __inline void StatArrayRemove(struct D2POOLSYSTEM *pMemPool, STATARRAY *ptArray, STATENTRY *ptEntry)
{
	int nIndex;

	nIndex = ptEntry - ptArray->ptEntries;
	if (nIndex >= ptArray->nEntries)
		return;
	if (nIndex < ptArray->nEntries - 1)
		memmove(ptEntry, ptEntry + 1, (ptArray->nEntries - nIndex - 1) * sizeof(STATENTRY));
	ptArray->nEntries--;
	if (ptArray->nMaxEntries - ptArray->nEntries > 8)
	{
		ptArray->nMaxEntries -= 4;
#line 272
		ptArray->ptEntries = (STATENTRY *)ErrorManagerPoolRealloc(pMemPool, ptArray->ptEntries, ptArray->nMaxEntries * sizeof(STATENTRY), D2_THIS_FILE, __LINE__, 0);
	}
}

static __inline STATARRAY *StatsListGetFullArray(PTSTATLIST ptList)
{
	return ptList->dwFlags & STATLIST_FLAG_OWNER ? &((STATS_STRUCT *)ptList)->tFullStats : &ptList->tStats;
}

static __inline int StatsListGetOwnValue(PTSTATLIST ptList, int nKey, PTITEMSTATCOSTTXT ptCost)
{
	STATENTRY *ptEntry;
	int nValue;

	ptEntry = StatArrayFindEntry(&ptList->tStats, nKey);
	if (ptEntry == NULL)
		return 0;
	nValue = ptEntry->nValue;
	if (ptCost != NULL && COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_fmin) && ptList->dwFlags & STATLIST_FLAG_OWNER
		&& ((STATS_STRUCT *)ptList)->hOwner != NULL
		&& (UnitGetType(((STATS_STRUCT *)ptList)->hOwner) == UNIT_PLAYER || UnitGetType(((STATS_STRUCT *)ptList)->hOwner) == UNIT_MONSTER)
		&& nValue < ptCost->minaccr)
		nValue = ptCost->minaccr << ptCost->valshift;
	return nValue;
}

static __inline int StatsListGetFullValue(PTSTATLIST ptList, int nKey, PTITEMSTATCOSTTXT ptCost)
{
	STATENTRY *ptEntry;
	int nValue;

	ptEntry = StatArrayFindEntry(StatsListGetFullArray(ptList), nKey);
	if (ptEntry == NULL)
		return 0;
	nValue = ptEntry->nValue;
	if (ptCost != NULL && COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_fmin) && ptList->dwFlags & STATLIST_FLAG_OWNER
		&& ((STATS_STRUCT *)ptList)->hOwner != NULL
		&& (UnitGetType(((STATS_STRUCT *)ptList)->hOwner) == UNIT_PLAYER || UnitGetType(((STATS_STRUCT *)ptList)->hOwner) == UNIT_MONSTER)
		&& nValue < ptCost->minaccr)
		nValue = ptCost->minaccr << ptCost->valshift;
	return nValue;
}

static __inline int StatsUnitGetOwnValue(HUNIT hUnit, int nStat, WORD wLayer)
{
	PTITEMSTATCOSTTXT ptCost;

	if (hUnit == NULL)
		return 0;
	ptCost = ItemStatCostGetRec(nStat);
	if (ptCost == NULL)
		return 0;
	if (hUnit->ptStats == NULL)
		return 0;
	return StatsListGetOwnValue(&hUnit->ptStats->tGlobalList, STATKEY_MAKE(nStat, wLayer), ptCost);
}

static __inline int StatsUnitGetFullValue(HUNIT hUnit, int nStat, WORD wLayer)
{
	STATS_STRUCT *ptStats;
	PTITEMSTATCOSTTXT ptCost;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return 0;
	ptCost = ItemStatCostGetRec(nStat);
	if (ptCost == NULL)
		return 0;
	return StatsListGetFullValue(&ptStats->tGlobalList, STATKEY_MAKE(nStat, wLayer), ptCost);
}

static __inline int StatsListSumValue(STATS_STRUCT *ptStats, int nKey, PTITEMSTATCOSTTXT ptCost)
{
	PTSTATLIST ptList;
	DWORD dwDamage;
	int nSum;

	nSum = StatsListGetOwnValue(&ptStats->tGlobalList, nKey, NULL);
	dwDamage = COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_damagerelated);
	if (ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER)
	{
		for (ptList = ptStats->ptList; ptList != NULL; ptList = ptList->ptNext)
		{
			if (!dwDamage || !(ptList->dwFlags & STATLIST_FLAG_OFF))
				nSum += StatsListGetFullValue(ptList, nKey, NULL);
		}
	}
	return nSum;
}

static __inline void StatsListSetFullValue(STATS_STRUCT *ptStats, int nKey, int nValue, PTITEMSTATCOSTTXT ptCost, HUNIT hUnit)
{
	STATARRAY *ptArray;
	STATENTRY *ptEntry;
	int nOld;

	ptArray = &ptStats->tFullStats;
	ptEntry = StatArrayFindEntry(ptArray, nKey);
	if (ptEntry == NULL)
	{
		if (!nValue)
			return;
		ptEntry = StatArrayInsert(ptStats->tGlobalList.pMemPool, ptArray, nKey);
	}
	nOld = ptEntry->nValue;
	if (!nValue && !ptCost->keepzero)
		StatArrayRemove(ptStats->tGlobalList.pMemPool, ptArray, ptEntry);
	else
	{
		ptEntry->nValue = nValue;
		if (ptCost->bIsOpByUnit)
			ptStats->tGlobalList.dwFlags |= STATLIST_FLAG_OPS;
	}
	if (nOld != nValue && ptStats->pfnChanged != NULL && COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_fcallback))
		ptStats->pfnChanged(ptStats->pContext, ptStats->hOwner, hUnit, nKey, nOld, nValue);
}

static __inline void StatsListAddFullValue(STATS_STRUCT *ptStats, int nKey, int nDelta, PTITEMSTATCOSTTXT ptCost, HUNIT hUnit)
{
	STATARRAY *ptArray;
	STATENTRY *ptEntry;
	int nOld, nNew;

	ptArray = &ptStats->tFullStats;
	ptEntry = StatArrayFindEntry(ptArray, nKey);
	if (ptEntry == NULL)
		ptEntry = StatArrayInsert(ptStats->tGlobalList.pMemPool, ptArray, nKey);
	nOld = ptEntry->nValue;
	nNew = nOld + nDelta;
	ptEntry->nValue = nNew;
	if (nNew > 0 && ptCost->bIsOpByUnit)
		ptStats->tGlobalList.dwFlags |= STATLIST_FLAG_OPS;
	if (!ptEntry->nValue && !ptCost->keepzero)
		StatArrayRemove(ptStats->tGlobalList.pMemPool, ptArray, ptEntry);
	if (ptStats->pfnChanged != NULL && COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_fcallback))
		ptStats->pfnChanged(ptStats->pContext, ptStats->hOwner, hUnit, nKey, nOld, nNew);
}

int __fastcall StatsListCalcValue(STATS_STRUCT *ptStats, int nKey)
{
	PTITEMSTATCOSTTXT ptCost, ptBaseCost;
	PTCHARSTATSTXT ptCharStats;
	struct ACT *ptAct;
	int nSum, nTotal, nPeriod, nTime, nTime2;
	int i;
	WORD wBaseStat;

	ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(nKey));
	if (ptCost == NULL)
		return 0;
	nSum = StatsListSumValue(ptStats, nKey, ptCost);
	nTotal = nSum;
	if (!ptCost->bIsOpTarget)
		return nTotal;
	for (i = 0; i < 16; i++)
	{
		if (!ptCost->atOps[i].op)
			break;
		switch (ptCost->atOps[i].op)
		{
		case 1:
			if (ptStats->hOwner == NULL)
				break;
			if (UnitGetType(ptStats->hOwner) == UNIT_ITEM)
				nSum = StatsUnitGetOwnValue(ptStats->hOwner, STATKEY_GETSTAT(nKey), 0);
			if (nSum)
			{
				int nValue;

				nValue = StatsListCalcValue(ptStats, STATKEY_MAKE(ptCost->atOps[i].wStat, 0));
				if (nValue)
					nTotal += UnitCalcPercent(nSum, nValue, 100);
			}
			break;
		case 2:
			if (ptStats->tGlobalList.dwSourceType == UNIT_PLAYER || ptStats->tGlobalList.dwSourceType == UNIT_MONSTER)
			{
				wBaseStat = ptCost->atOps[i].wBaseStat;
				if (wBaseStat != 0xffff && (ptBaseCost = ItemStatCostGetRec(wBaseStat)) != NULL)
				{
					int nBase;

					nBase = StatsListGetFullValue(&ptStats->tGlobalList, STATKEY_MAKE(wBaseStat, 0), NULL) >> ptBaseCost->valshift;
					if (nBase > 0)
					{
						int nValue;

						nValue = StatsListCalcValue(ptStats, STATKEY_MAKE(ptCost->atOps[i].wStat, 0));
						if (nValue)
							nTotal += nBase * nValue >> ptCost->atOps[i].op_param;
					}
				}
			}
			break;
		case 3:
			if (ptStats->tGlobalList.dwSourceType == UNIT_PLAYER || ptStats->tGlobalList.dwSourceType == UNIT_MONSTER)
			{
				wBaseStat = ptCost->atOps[i].wBaseStat;
				if (wBaseStat != 0xffff && (ptBaseCost = ItemStatCostGetRec(wBaseStat)) != NULL)
				{
					int nBase;

					nBase = StatsListGetFullValue(&ptStats->tGlobalList, STATKEY_MAKE(wBaseStat, 0), NULL) >> ptBaseCost->valshift;
					if (nBase > 0)
					{
						int nValue;

						nValue = StatsListCalcValue(ptStats, STATKEY_MAKE(ptCost->atOps[i].wStat, 0));
						if (nValue)
							nTotal += UnitCalcPercent(nSum, nBase * nValue >> ptCost->atOps[i].op_param, 100);
					}
				}
			}
			break;
		case 4:
			if (ptStats->tGlobalList.hUnit != NULL && (ptStats->tGlobalList.hUnit->eType == UNIT_PLAYER || ptStats->tGlobalList.hUnit->eType == UNIT_MONSTER))
			{
				wBaseStat = ptCost->atOps[i].wBaseStat;
				if (wBaseStat != 0xffff && (ptBaseCost = ItemStatCostGetRec(wBaseStat)) != NULL)
				{
					int nBase;

					nBase = StatsUnitGetFullValue(ptStats->tGlobalList.hUnit, wBaseStat, 0) >> ptBaseCost->valshift;
					if (nBase > 0)
					{
						int nValue;

						nValue = StatsListCalcValue(ptStats, STATKEY_MAKE(ptCost->atOps[i].wStat, 0));
						if (nValue)
							nTotal += nBase * nValue >> ptCost->atOps[i].op_param;
					}
				}
			}
			break;
		case 5:
			if (ptStats->tGlobalList.hUnit != NULL && (ptStats->tGlobalList.hUnit->eType == UNIT_PLAYER || ptStats->tGlobalList.hUnit->eType == UNIT_MONSTER))
			{
				wBaseStat = ptCost->atOps[i].wBaseStat;
				if (wBaseStat != 0xffff && (ptBaseCost = ItemStatCostGetRec(wBaseStat)) != NULL)
				{
					int nBase;

					nBase = StatsUnitGetFullValue(ptStats->tGlobalList.hUnit, wBaseStat, 0) >> ptBaseCost->valshift;
					if (nBase > 0)
					{
						int nValue;

						nValue = StatsListCalcValue(ptStats, STATKEY_MAKE(ptCost->atOps[i].wStat, 0));
						if (nValue)
							nTotal += UnitCalcPercent(nSum, nBase * nValue >> ptCost->atOps[i].op_param, 100);
					}
				}
			}
			break;
		case 6:
			if (ptStats->hOwner != NULL && (ptAct = (struct ACT *)ptStats->hOwner->hAct) != NULL)
			{
				int nValue;

				nValue = StatsListCalcValue(ptStats, STATKEY_MAKE(ptCost->atOps[i].wStat, 0));
				if (nValue)
				{
					nTime = 0;
					nPeriod = EnvGetCycleValue(ptAct, &nTime);
					nTotal += ITEMSUnpackByTime(nValue, nPeriod, nTime, NULL, NULL, NULL);
				}
			}
			break;
		case 7:
			if (ptStats->hOwner != NULL && (ptAct = (struct ACT *)ptStats->hOwner->hAct) != NULL)
			{
				int nValue;

				nValue = StatsListCalcValue(ptStats, STATKEY_MAKE(ptCost->atOps[i].wStat, 0));
				if (nValue)
				{
					nTime2 = 0;
					nPeriod = EnvGetCycleValue(ptAct, &nTime2);
					nTotal += UnitCalcPercent(nTotal, ITEMSUnpackByTime(nValue, nPeriod, nTime2, NULL, NULL, NULL), 100);
				}
			}
			break;
		case 8:
			if (UnitGetType(ptStats->hOwner) == UNIT_PLAYER && (ptCharStats = CharStatsGetRec(UnitGetClass(ptStats->hOwner))) != NULL)
			{
				int nOpKey, nBase, nValue;

				nOpKey = STATKEY_MAKE(ptCost->atOps[i].wStat, 0);
				nBase = StatsListGetOwnValue(&ptStats->tGlobalList, nOpKey, NULL);
				nValue = StatsListCalcValue(ptStats, nOpKey) - nBase;
				if (nValue)
					nTotal += nValue * ptCharStats->ManaPerMagic << 6;
			}
			break;
		case 9:
			if (UnitGetType(ptStats->hOwner) == UNIT_PLAYER && (ptCharStats = CharStatsGetRec(UnitGetClass(ptStats->hOwner))) != NULL)
			{
				int nOpKey, nBase, nValue;

				nOpKey = STATKEY_MAKE(ptCost->atOps[i].wStat, 0);
				nBase = StatsListGetOwnValue(&ptStats->tGlobalList, nOpKey, NULL);
				nValue = StatsListCalcValue(ptStats, nOpKey) - nBase;
				if (nValue)
				{
					if (STATKEY_GETSTAT(nKey) == STATS_MAXSTAMINA)
						nTotal += nValue * ptCharStats->StaminaPerVitality << 6;
					else
						nTotal += nValue * ptCharStats->LifePerVitality << 6;
				}
			}
			break;
		case 11:
			if (nSum && ptStats->hOwner != NULL && (UnitGetType(ptStats->hOwner) == UNIT_PLAYER || UnitGetType(ptStats->hOwner) == UNIT_MONSTER))
			{
				int nValue;

				nValue = StatsListCalcValue(ptStats, STATKEY_MAKE(ptCost->atOps[i].wStat, 0));
				if (nValue)
					nTotal += UnitCalcPercent(nSum, nValue, 100);
			}
			break;
		case 13:
			if (UnitGetType(ptStats->hOwner) == UNIT_ITEM)
			{
				nSum = StatsUnitGetOwnValue(ptStats->hOwner, STATKEY_GETSTAT(nKey), 0);
				if (nSum)
				{
					int nValue;

					nValue = StatsListCalcValue(ptStats, STATKEY_MAKE(ptCost->atOps[i].wStat, 0));
					if (nValue)
						nTotal += UnitCalcPercent(nSum, nValue, 100);
				}
			}
			break;
		}
	}
	return nTotal;
}

int __fastcall StatsListUpdateOpStat(STATS_STRUCT *ptStats, int nKey, PTITEMSTATCOSTTXT ptCost, HUNIT hUnit)
{
	PTITEMSTATCOSTTXT ptOther;
	BOOL fKeep;
	WORD wStat, wBaseStat;
	int nValue, nOther, nOtherKey;
	int eType;
	int i;

	nValue = StatsListCalcValue(ptStats, nKey);
	if (!ptCost->bIsOpBase)
	{
		StatsListSetFullValue(ptStats, nKey, nValue, ptCost, hUnit);
		return nValue;
	}
	if (!nValue)
		StatsListSetFullValue(ptStats, nKey, 0, ptCost, hUnit);
	fKeep = TRUE;
	for (i = 0; i < 3; i++)
	{
		wStat = ptCost->op_stat[i];
		if (wStat == 0xffff)
			break;
		ptOther = ItemStatCostGetRec(wStat);
		nOtherKey = STATKEY_MAKE(wStat, 0);
		nOther = StatsListUpdateOpStat(ptStats, nOtherKey, ptOther, hUnit);
		StatsListSetFullValue(ptStats, nOtherKey, nOther, ptOther, hUnit);
		if (!nOther)
			continue;
		switch (ptCost->op)
		{
		case 2:
		case 3:
			eType = ptStats->tGlobalList.dwSourceType;
			if (eType == UNIT_PLAYER || eType == UNIT_MONSTER)
			{
				wBaseStat = ptCost->atOps[i].wBaseStat;
				if (wBaseStat != 0xffff && StatsListGetFullValue(&ptStats->tGlobalList, STATKEY_MAKE(wBaseStat, 0), NULL) > 0)
					fKeep = FALSE;
			}
			break;
		case 4:
		case 5:
			if (ptStats->tGlobalList.hUnit != NULL && (ptStats->tGlobalList.hUnit->eType == UNIT_PLAYER || ptStats->tGlobalList.hUnit->eType == UNIT_MONSTER))
			{
				wBaseStat = ptCost->atOps[i].wBaseStat;
				if (wBaseStat != 0xffff && StatsUnitGetFullValue(ptStats->tGlobalList.hUnit, wBaseStat, 0) > 0)
					fKeep = FALSE;
			}
			break;
		case 6:
		case 7:
			eType = ptStats->tGlobalList.dwSourceType;
			if (eType == UNIT_PLAYER || eType == UNIT_MONSTER)
				fKeep = FALSE;
			break;
		case 13:
			if (ptStats->tGlobalList.dwSourceType == UNIT_ITEM)
				fKeep = FALSE;
			break;
		case 0:
		case 8:
		case 9:
		case 10:
		case 11:
			break;
		default:
			fKeep = FALSE;
			break;
		}
	}
	if (fKeep && nValue)
	{
		StatsListSetFullValue(ptStats, nKey, nValue, ptCost, hUnit);
		for (i = 0; i < 64; i++)
		{
			if (ptCost->awOpStats[i] == 0xffff)
				break;
			wStat = ptCost->awOpStats[i];
			ptOther = ItemStatCostGetRec(wStat);
			nOtherKey = STATKEY_MAKE(wStat, 0);
			nOther = StatsListUpdateOpStat(ptStats, nOtherKey, ptOther, hUnit);
			StatsListSetFullValue(ptStats, nOtherKey, nOther, ptOther, hUnit);
		}
	}
	return nValue;
}

void __fastcall StatsListPropagate(PTSTATLIST ptList, int nKey, int nDelta, HUNIT hUnit)
{
	PTITEMSTATCOSTTXT ptCost;
	STATS_STRUCT *ptStats, *ptLast;
	DWORD dwDamage;

	if (!nDelta)
		return;
	ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(nKey));
	if (ptCost == NULL)
		return;
	if (ptList->dwFlags & STATLIST_FLAG_SECOND)
		return;
	dwDamage = COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_damagerelated);
	ptStats = (STATS_STRUCT *)ptList;
	if (!(ptList->dwFlags & STATLIST_FLAG_OWNER))
		ptStats = ptList->ptStats;
	while (ptStats != NULL)
	{
		if (!ptCost->bIsOpBase && !ptCost->bIsOpTarget)
			StatsListAddFullValue(ptStats, nKey, nDelta, ptCost, hUnit);
		else
			StatsListUpdateOpStat(ptStats, nKey, ptCost, hUnit);
		ptLast = ptStats;
		ptStats = ptStats->tGlobalList.ptStats;
		if (ptLast->tGlobalList.dwFlags & STATLIST_FLAG_SECOND)
			return;
		if (dwDamage && ptLast->tGlobalList.dwFlags & STATLIST_FLAG_OFF)
			return;
	}
}

void __stdcall StatsListUnlink(PTSTATLIST ptList)
{
	int anKeys[16];
	PTITEMSTATCOSTTXT ptCost;
	STATS_STRUCT *ptOwner;
	STATARRAY *ptArray;
	STATENTRY *ptEntry, *ptEnd;
	HUNIT hUnit, hOwner;
	DWORD dwOff;
	int nKeys, i;

	if (ptList == NULL)
		return;
	ptOwner = ptList->ptStats;
	if (ptOwner != NULL)
	{
		if (ptOwner->tGlobalList.dwFlags & STATLIST_FLAG_OWNER)
		{
			if (ptOwner->ptList == ptList)
				ptOwner->ptList = ptList->ptNext;
			if (ptOwner->ptListsEx == ptList)
				ptOwner->ptListsEx = ptList->ptNext;
		}
		ptList->ptStats = NULL;
	}
	if (ptList->ptPrev != NULL)
		ptList->ptPrev->ptNext = ptList->ptNext;
	if (ptList->ptNext != NULL)
		ptList->ptNext->ptPrev = ptList->ptPrev;
	ptList->ptNext = NULL;
	ptList->ptPrev = NULL;
	hUnit = ptList->hUnit;
	ptList->hUnit = NULL;
	if (ptList->dwFlags & STATLIST_FLAG_SECOND)
		return;
	hOwner = NULL;
	if (ptList->dwFlags & STATLIST_FLAG_OWNER)
		hOwner = ((STATS_STRUCT *)ptList)->hOwner;
	if (ptList->dwFlags & STATLIST_FLAG_OWNER && ptList->dwFlags & STATLIST_FLAG_OPS)
	{
		nKeys = 0;
		ptEntry = ((STATS_STRUCT *)ptList)->tFullStats.ptEntries;
		ptEnd = &ptEntry[((STATS_STRUCT *)ptList)->tFullStats.nEntries];
		for (; ptEntry < ptEnd; ptEntry++)
		{
			ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(ptEntry->nKey));
			if (ptCost != NULL && ptCost->bIsOpByUnit)
			{
				anKeys[nKeys] = ptEntry->nKey;
				nKeys++;
			}
		}
		for (i = 0; i < nKeys; i++)
		{
			ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(anKeys[i]));
			if (ptCost != NULL)
				StatsListUpdateOpStat((STATS_STRUCT *)ptList, anKeys[i], ptCost, NULL);
		}
	}
	if (ptOwner != NULL)
	{
		dwOff = ptList->dwFlags & STATLIST_FLAG_OFF;
		ptArray = StatsListGetFullArray(ptList);
		ptEntry = ptArray->ptEntries;
		ptEnd = &ptEntry[ptArray->nEntries];
		if (dwOff)
		{
			for (; ptEntry < ptEnd; ptEntry++)
			{
				ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(ptEntry->nKey));
				if (ptCost != NULL && !COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_damagerelated))
					StatsListPropagate(&ptOwner->tGlobalList, ptEntry->nKey, -ptEntry->nValue, hOwner);
			}
		}
		else
		{
			for (; ptEntry < ptEnd; ptEntry++)
				StatsListPropagate(&ptOwner->tGlobalList, ptEntry->nKey, -ptEntry->nValue, hOwner);
		}
	}
	if (hUnit != NULL && ptList->pfnRemoveCallback != NULL)
		ptList->pfnRemoveCallback(hUnit, ptList->dwState, ptList);
}

void __stdcall StatsListFree(PTSTATLIST ptList)
{
	if (ptList != NULL && !(ptList->dwFlags & STATLIST_FLAG_OWNER))
		StatsListDestroy(ptList);
}

/* STAND-IN: dead function (1.14d has it without a caller): 00626cf0 */
void __fastcall StatsListFreeOwner(PTSTATLIST ptList)
{
	if (ptList != NULL && ptList->dwFlags & STATLIST_FLAG_OWNER)
		StatsListDestroy(ptList);
}

static void __fastcall StatsListDestroy(PTSTATLIST ptList)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptChild, ptNext;

	StatsListUnlink(ptList);
	if (ptList->tStats.ptEntries != NULL)
#line 1240
		D2FREEPOOL(ptList->pMemPool, ptList->tStats.ptEntries);
	if (ptList->dwFlags & STATLIST_FLAG_OWNER)
	{
		ptStats = (STATS_STRUCT *)ptList;
		ptNext = ptStats->ptList;
		while ((ptChild = ptNext) != NULL)
		{
			ptNext = ptChild->ptNext;
			ptChild->ptStats = NULL;
			ptChild->hUnit = NULL;
			if (!(ptChild->dwFlags & STATLIST_FLAG_OWNER))
			{
				if (ptStats->ptList == ptChild)
					ptStats->ptList = ptNext;
				StatsListDestroy(ptChild);
				ptNext = ptStats->ptList;
			}
		}
		if (ptStats->tFullStats.ptEntries != NULL)
#line 1267
			D2FREEPOOL(ptList->pMemPool, ptStats->tFullStats.ptEntries);
		if (ptStats->tChangedStats.pnKeys != NULL)
#line 1271
			D2FREEPOOL(ptList->pMemPool, ptStats->tChangedStats.pnKeys);
#line 1274
		D2FREEPOOL(ptList->pMemPool, ptStats->pdwStates);
	}
#line 1282
	D2FREEPOOL(ptList->pMemPool, ptList);
}

void __stdcall StatsUnitFreeStats(HUNIT hUnit)
{
	if (hUnit->ptStats == NULL)
		return;
	if (hUnit->ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER)
		StatsListDestroy(&hUnit->ptStats->tGlobalList);
	hUnit->ptStats = NULL;
}

PTSTATLIST __stdcall StatsAllocList(struct D2POOLSYSTEM *pPool, DWORD dwFlags, DWORD dwExpiry, DWORD dwSourceType, DWORD dwSourceId)
{
	PTSTATLIST ptList;

#line 1386
	ptList = (PTSTATLIST)D2ALLOCPOOL(pPool, sizeof(STATLIST));
	memset(ptList, 0, sizeof(STATLIST));
	ptList->dwSourceType = dwSourceType;
	ptList->dwSourceId = dwSourceId;
	ptList->pMemPool = pPool;
	ptList->dwFlags = dwFlags;
	ptList->dwExpiry = dwExpiry;
	return ptList;
}

void __stdcall StatsUnitAllocStats(HUNIT hUnit, DWORD dwFlags, PFNSTATCHANGED pfnChanged, void *pContext)
{
	STATS_STRUCT *ptStats;
	int nSize;
	struct D2POOLSYSTEM *pPool;

	if (hUnit->ptStats != NULL)
	{
		if (hUnit->ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER)
			StatsListDestroy(&hUnit->ptStats->tGlobalList);
		hUnit->ptStats = NULL;
	}
#line 1414
	ptStats = (STATS_STRUCT *)D2ALLOCPOOL(hUnit->pMemPool, sizeof(STATS_STRUCT));
	memset(ptStats, 0, sizeof(STATS_STRUCT));
	ptStats->tGlobalList.pMemPool = UnitReadPool(hUnit);
	ptStats->tGlobalList.dwSourceType = UnitGetType(hUnit);
	ptStats->tGlobalList.dwSourceId = UnitGetId(hUnit);
	ptStats->tGlobalList.dwFlags = dwFlags & 1 | STATLIST_FLAG_OWNER;
	ptStats->hOwner = hUnit;
	ptStats->pfnChanged = pfnChanged;
	ptStats->pContext = pContext;
	pPool = hUnit->pMemPool;
	nSize = (sgptDataTables->nNumStates + 31) / 32 * 2 * sizeof(DWORD);
#line 1427
	ptStats->pdwStates = (DWORD *)D2ALLOCPOOL(pPool, nSize);
	memset(ptStats->pdwStates, 0, nSize);
	hUnit->ptStats = ptStats;
}

DWORD __stdcall StatsGetListSourceType(PTSTATLIST ptList)
{
	if (ptList == NULL)
		return 6;
	return ptList->dwSourceType;
}

int __stdcall StatsListGetCount(PTSTATLIST ptList)
{
	if (ptList == NULL)
		return 0;
	return ptList->tStats.nEntries;
}

int __stdcall StatsUnitGetFullCount(HUNIT hUnit)
{
	if (hUnit == NULL)
		return 0;
	if (hUnit->ptStats == NULL)
		return 0;
	return hUnit->ptStats->tFullStats.nEntries;
}

DWORD __stdcall StatsGetListSourceId(PTSTATLIST ptList)
{
	if (ptList == NULL)
		return 0;
	return ptList->dwSourceId;
}

void __stdcall StatsSetListState(PTSTATLIST ptList, DWORD dwValue)
{
	if (ptList != NULL)
		ptList->dwState = dwValue;
}

DWORD __stdcall StatsGetListState(PTSTATLIST ptList)
{
	if (ptList == NULL)
		return 0;
	return ptList->dwState;
}

void __stdcall StatsSetListEndFrameSecond(PTSTATLIST ptStatsList, DWORD dwValue)
{
	if (ptStatsList != NULL)
	{
		if ((int)dwValue > 0)
			ptStatsList->dwFlags |= STATLIST_FLAG_EXPIRES;
		ptStatsList->dwExpiry = dwValue;
	}
}

DWORD __stdcall StatsGetGlobalListEndFrame(PTSTATS ptStatsList)
{
	if (ptStatsList == NULL)
		return 0;
	return ptStatsList->tGlobalList.dwExpiry;
}

void __stdcall StatsUnitLinkList(HUNIT hUnit, PTSTATLIST ptList, BOOL fActive)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptOwner;
	STATARRAY *ptArray;
	STATENTRY *ptEntry, *ptEnd;
	PTITEMSTATCOSTTXT ptCost;
	HUNIT hOwner;
	int anKeys[16];
	int nKeys;
	int i;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return;
	StatsListUnlink(ptList);
	for (ptOwner = &ptStats->tGlobalList; ptOwner != NULL; ptOwner = &ptOwner->ptStats->tGlobalList)
	{
		if (ptList == ptOwner)
			return;
	}
	if (ptList->dwFlags & 4)
		ptStats->tGlobalList.dwFlags |= STATLIST_FLAG_EXPIRES;
	if (ptList->dwFlags & STATLIST_FLAG_SECOND)
	{
		ptList->ptNext = ptStats->ptListsEx;
		if (ptStats->ptListsEx != NULL)
			ptStats->ptListsEx->ptPrev = ptList;
		ptList->ptPrev = NULL;
		ptStats->ptListsEx = ptList;
		ptList->ptStats = ptStats;
		ptList->hUnit = hUnit;
		return;
	}
	ptOwner = ptStats->ptList;
	ptList->ptNext = ptOwner;
	if (ptOwner != NULL)
		ptOwner->ptPrev = ptList;
	ptList->ptStats = ptStats;
	ptStats->ptList = ptList;
	ptList->hUnit = hUnit;
	hOwner = NULL;
	if (ptList->dwFlags & STATLIST_FLAG_OWNER)
		hOwner = ((STATS_STRUCT *)ptList)->hOwner;
	if (ptList->dwFlags & STATLIST_FLAG_OWNER && ptList->dwFlags & STATLIST_FLAG_OPS)
	{
		nKeys = 0;
		ptEntry = ((STATS_STRUCT *)ptList)->tFullStats.ptEntries;
		for (ptEnd = &ptEntry[((STATS_STRUCT *)ptList)->tFullStats.nEntries]; ptEntry < ptEnd; ptEntry++)
		{
			ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(ptEntry->nKey));
			if (ptCost != NULL && ptCost->bIsOpByUnit)
			{
				anKeys[nKeys] = ptEntry->nKey;
				nKeys++;
			}
		}
		for (i = 0; i < nKeys; i++)
		{
			ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(anKeys[i]));
			if (ptCost != NULL)
				StatsListUpdateOpStat((STATS_STRUCT *)ptList, anKeys[i], ptCost, NULL);
		}
	}
	ptArray = StatsListGetFullArray(ptList);
	ptEntry = ptArray->ptEntries;
	ptEnd = &ptEntry[ptArray->nEntries];
	if (fActive)
	{
		ptList->dwFlags &= ~STATLIST_FLAG_OFF;
		for (; ptEntry < ptEnd; ptEntry++)
			StatsListPropagate(&ptStats->tGlobalList, ptEntry->nKey, ptEntry->nValue, hOwner);
	}
	else
	{
		ptList->dwFlags |= STATLIST_FLAG_OFF;
		for (; ptEntry < ptEnd; ptEntry++)
		{
			ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(ptEntry->nKey));
			if (ptCost != NULL && !COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_damagerelated))
				StatsListPropagate(&ptStats->tGlobalList, ptEntry->nKey, ptEntry->nValue, hOwner);
		}
	}
}

void __stdcall StatsListAddValue(PTSTATLIST ptStatsList, int eStat, int nValue, WORD wLayer)
{
	STATARRAY *ptArray;
	STATENTRY *ptEntry;
	int *pnValue;
	int nKey;

	if (ptStatsList == NULL || nValue == 0)
		return;
	nKey = STATKEY_MAKE(eStat, wLayer);
	ptArray = &ptStatsList->tStats;
	ptEntry = StatArrayFindEntry(ptArray, nKey);
	if (ptEntry == NULL)
		ptEntry = StatArrayInsert(ptStatsList->pMemPool, ptArray, nKey);
	pnValue = &ptEntry->nValue;
	*pnValue += nValue;
	if (!*pnValue)
		StatArrayRemove(ptStatsList->pMemPool, ptArray, ptEntry);
	StatsListPropagate(ptStatsList, nKey, nValue, NULL);
	if (ptStatsList->dwFlags & STATLIST_FLAG_OWNER && ptStatsList->dwSourceType == UNIT_PLAYER)
		StatsNoteChangedKey((STATS_STRUCT *)ptStatsList, nKey);
}

static void __fastcall StatsNoteChangedKey(STATS_STRUCT *ptStats, int nKey)
{
	PTITEMSTATCOSTTXT ptCost;
	int nPlace;

	if (!(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return;
	switch (STATKEY_GETSTAT(nKey))
	{
	case STATS_HITPOINTS:
	case STATS_MANA:
	case STATS_STAMINA:
	case STATS_EXPERIENCE:
	case STATS_GOLD:
		return;
	}
	ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(nKey));
	if (ptCost == NULL || !COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_saved))
		return;
	nPlace = StatKeysFindPlace(&ptStats->tChangedStats, nKey);
	if (nPlace < 0)
		return;
	if (ptStats->tChangedStats.nKeys >= ptStats->tChangedStats.nMaxKeys)
	{
		ptStats->tChangedStats.nMaxKeys += 4;
#line 354
		ptStats->tChangedStats.pnKeys = (int *)ErrorManagerPoolRealloc(ptStats->tGlobalList.pMemPool, ptStats->tChangedStats.pnKeys, ptStats->tChangedStats.nMaxKeys * sizeof(int), D2_THIS_FILE, __LINE__, 0);
	}
	if (nPlace < ptStats->tChangedStats.nKeys)
		memmove(&ptStats->tChangedStats.pnKeys[nPlace + 1], &ptStats->tChangedStats.pnKeys[nPlace], (ptStats->tChangedStats.nKeys - nPlace) * sizeof(int));
	ptStats->tChangedStats.pnKeys[nPlace] = nKey;
	ptStats->tChangedStats.nKeys++;
}

BOOL __stdcall StatsListSetValueA(PTSTATLIST ptStatsList, int eStat, int nValue, WORD wLayer)
{
	STATARRAY *ptArray;
	STATENTRY *ptEntry;
	int nKey;
	int nDelta;

	if (ptStatsList == NULL)
		return FALSE;
	nKey = STATKEY_MAKE(eStat, wLayer);
	ptArray = &ptStatsList->tStats;
	ptEntry = StatArrayFindEntry(ptArray, nKey);
	if (ptEntry == NULL)
	{
		if (nValue == 0)
			return FALSE;
		ptEntry = StatArrayInsert(ptStatsList->pMemPool, ptArray, nKey);
	}
	nDelta = nValue - ptEntry->nValue;
	if (nDelta == 0)
		return FALSE;
	if (nValue == 0)
		StatArrayRemove(ptStatsList->pMemPool, ptArray, ptEntry);
	else
		ptEntry->nValue = nValue;
	StatsListPropagate(ptStatsList, nKey, nDelta, NULL);
	if (ptStatsList->dwFlags & STATLIST_FLAG_OWNER && ptStatsList->dwSourceType == UNIT_PLAYER)
		StatsNoteChangedKey((STATS_STRUCT *)ptStatsList, nKey);
	return TRUE;
}

void __stdcall StatsListSetValueB(PTSTATLIST ptStatsList, int eStat, int nValue, WORD wLayer)
{
	if (ptStatsList != NULL)
		StatsListSetValueA(ptStatsList, eStat, nValue, wLayer);
}

BOOL __stdcall StatsListSetValueForUnit(PTSTATLIST ptStatsList, int eStat, int nValue, WORD wLayer, HUNIT hUnit)
{
	STATARRAY *ptArray;
	STATENTRY *ptEntry;
	int nKey;
	int nDelta;

	if (ptStatsList == NULL)
		return FALSE;
	nKey = STATKEY_MAKE(eStat, wLayer);
	ptArray = &ptStatsList->tStats;
	ptEntry = StatArrayFindEntry(ptArray, nKey);
	if (ptEntry == NULL)
	{
		if (nValue == 0)
			return FALSE;
		ptEntry = StatArrayInsert(ptStatsList->pMemPool, ptArray, nKey);
	}
	nDelta = nValue - ptEntry->nValue;
	if (nDelta == 0)
		return FALSE;
	if (nValue == 0)
		StatArrayRemove(ptStatsList->pMemPool, ptArray, ptEntry);
	else
		ptEntry->nValue = nValue;
	StatsListPropagate(ptStatsList, nKey, nDelta, hUnit);
	if (ptStatsList->dwFlags & STATLIST_FLAG_OWNER && ptStatsList->dwSourceType == UNIT_PLAYER)
		StatsNoteChangedKey((STATS_STRUCT *)ptStatsList, nKey);
	return TRUE;
}

void __stdcall StatsListSetValueForUnitB(PTSTATLIST ptStatsList, int eStat, int nValue, WORD wLayer, HUNIT hUnit)
{
	if (ptStatsList != NULL)
		StatsListSetValueForUnit(ptStatsList, eStat, nValue, wLayer, hUnit);
}

void __stdcall StatsUnitSetValue(HUNIT hUnit, int eStat, int nValue, WORD wLayer)
{
	if (StatsListSetValueA(&hUnit->ptStats->tGlobalList, eStat, nValue, wLayer) && UnitGetType(hUnit) == UNIT_PLAYER)
		StatsNoteChangedKey(hUnit->ptStats, STATKEY_MAKE(eStat, wLayer));
}

void __stdcall StatsUnitAddValue(HUNIT hUnit, int eStat, int nValue, WORD wLayer)
{
	if (nValue != 0)
		StatsListAddValue(&hUnit->ptStats->tGlobalList, eStat, nValue, wLayer);
}

int __stdcall StatsUnitGetBaseValue(HUNIT hUnit, int eStat, WORD wLayer)
{
	PTITEMSTATCOSTTXT ptCost;

	if (hUnit == NULL)
		return 0;
	ptCost = ItemStatCostGetRec(eStat);
	if (ptCost == NULL)
		return 0;
	if (hUnit->ptStats == NULL)
		return 0;
	return StatsListGetOwnValue(&hUnit->ptStats->tGlobalList, STATKEY_MAKE(eStat, wLayer), ptCost);
}

int __stdcall StatsUnitGetValue(HUNIT hUnit, int eStat, WORD wLayer)
{
	STATS_STRUCT *ptStats;
	PTITEMSTATCOSTTXT ptCost;
	int nValue;

	if (hUnit == NULL)
		return 0;
	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return 0;
	ptCost = ItemStatCostGetRec(eStat);
	if (ptCost == NULL)
		return 0;
	nValue = StatsListGetFullValue(&ptStats->tGlobalList, STATKEY_MAKE(eStat, wLayer), ptCost);
	return nValue;
}

static __inline int StatsListGetOwn(PTSTATLIST ptList, int eStat, WORD wLayer)
{
	PTITEMSTATCOSTTXT ptCost;

	if (ptList == NULL)
		return 0;
	ptCost = ItemStatCostGetRec(eStat);
	if (ptCost == NULL)
		return 0;
	return StatsListGetOwnValue(ptList, STATKEY_MAKE(eStat, wLayer), ptCost);
}

static __inline int StatsListGetFull(PTSTATLIST ptList, int eStat, WORD wLayer)
{
	PTITEMSTATCOSTTXT ptCost;
	int nKey;

	if (ptList == NULL)
		return 0;
	ptCost = ItemStatCostGetRec(eStat);
	if (ptCost == NULL)
		return 0;
	nKey = STATKEY_MAKE(eStat, wLayer);
	return StatsListGetFullValue(ptList, nKey, ptCost);
}

DWORD __stdcall StatsListGetValueA(PTSTATLIST ptStatsList, int nStat, WORD wLayer)
{
	return StatsListGetOwn(ptStatsList, nStat, wLayer);
}

int __stdcall StatsGetTotalValue(HUNIT hUnit, int nStat, WORD wLayer)
{
	return StatsListGetFull(&hUnit->ptStats->tGlobalList, nStat, wLayer);
}

int __stdcall StatsUnitGetBonusValue(HUNIT hUnit, int eStat, WORD wLayer)
{
	STATS_STRUCT *ptStats;
	int nValue;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		nValue = 0;
	else
		nValue = StatsListGetFull(&ptStats->tGlobalList, eStat, wLayer) - StatsListGetOwn(&ptStats->tGlobalList, eStat, wLayer);
	return nValue;
}

void __stdcall StatsUnitFreeStateLists(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList, ptNext;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & 2))
		return;
	for (ptList = ptStats->ptList; ptList != NULL; ptList = ptNext)
	{
		ptNext = ptList->ptNext;
		if (ptList->dwFlags & 4)
		{
			if (ptList->dwState != 0)
				StatsUnitSetActiveStateBit(hUnit, ptList->dwState, FALSE);
			if (!(ptList->dwFlags & STATLIST_FLAG_OWNER))
				StatsListDestroy(ptList);
			ptNext = ptStats->ptList;
		}
	}
	ptStats->tGlobalList.dwFlags &= ~2;
}

DWORD __stdcall StatsContainerGetEntry(STATCONTAINER *ptContainer, int nIndex)
{
	PTSTATLIST ptList;

	ptList = (PTSTATLIST)ptContainer;
	if (ptList == NULL)
		return 0;
	if (nIndex >= ptList->tStats.nEntries)
		return 0;
	return ptList->tStats.ptEntries[nIndex].nValue;
}

void __stdcall StatsListReset(PTSTATLIST ptList)
{
	if (ptList == NULL)
		return;
	while (ptList->tStats.nEntries > 0)
		StatsListSetValueA(ptList, ptList->tStats.ptEntries->wStatId, 0, ptList->tStats.ptEntries->wLayer);
}

PTSTATLIST __stdcall StatsListFindState(PTSTATLIST ptOwner, DWORD dwState)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList;

	ptStats = (STATS_STRUCT *)ptOwner;
	if (ptStats == NULL)
		return NULL;
	if (dwState == 0)
		return NULL;
	if (ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER)
	{
		for (ptList = ptStats->ptList; ptList != NULL; ptList = ptList->ptNext)
		{
			if (ptList->dwState == dwState)
				return ptList;
		}
	}
	if (!(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return NULL;
	for (ptList = ptStats->ptListsEx; ptList != NULL; ptList = ptList->ptNext)
	{
		if (ptList->dwState == dwState)
			return ptList;
	}
	return NULL;
}

PTSTATLIST __stdcall StatsFindListByState(HUNIT hUnit, DWORD dwKey)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return NULL;
	if (!(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return NULL;
	return StatsListFindState(&ptStats->tGlobalList, dwKey);
}

PTSTATLIST __stdcall StatsGetNextListWithFlag(PTSTATLIST ptList, DWORD dwFlag)
{
	if (!ptList)
		return NULL;
	for (ptList = ptList->ptNext; ptList != NULL; ptList = ptList->ptNext)
	{
		if (ptList->dwFlags & dwFlag)
			return ptList;
	}
	return NULL;
}

static __inline PTSTATLIST StatsFindLinkedList(STATS_STRUCT *ptStats, DWORD dwFlags)
{
	PTSTATLIST ptList;

	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return NULL;
	ptList = dwFlags & STATLIST_FLAG_SECOND ? ptStats->ptListsEx : ptStats->ptList;
	dwFlags &= ~STATLIST_FLAG_SECOND;
	for (; ptList != NULL; ptList = ptList->ptNext)
	{
		if (ptList->dwFlags & dwFlags)
			return ptList;
	}
	return NULL;
}

PTSTATLIST __stdcall StatsFindListByMask(HUNIT hUnit, DWORD dwMask)
{
	return StatsFindLinkedList(hUnit->ptStats, dwMask);
}

PTSTATLIST __stdcall StatsGetListWithStateOrFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return NULL;
	if (dwState)
		return StatsListFindState(&ptStats->tGlobalList, dwState);
	return StatsFindLinkedList(ptStats, dwFlag);
}

PTSTATLIST __stdcall StatsGetListWithStateAndFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return NULL;
	ptList = ptStats->ptList;
	if (dwFlag & STATLIST_FLAG_SECOND)
	{
		ptList = ptStats->ptListsEx;
		dwFlag &= ~STATLIST_FLAG_SECOND;
	}
	for (; ptList != NULL; ptList = ptList->ptNext)
	{
		if (ptList->dwState == dwState && (!dwFlag || ptList->dwFlags & dwFlag))
			return ptList;
	}
	return NULL;
}

void __stdcall StatsUnitApplyDye(HUNIT hCloth, HUNIT hDye, BOOL fActive)
{
	STATS_STRUCT *ptStats;
	BYTE bCategory;

	if (hCloth == NULL || hDye == NULL)
		return;
	ptStats = hDye->ptStats;
	if (ptStats == NULL)
		return;
	if (UnitGetType(hDye) == UNIT_ITEM)
	{
		bCategory = ITEMSGetCategory(hDye);
		if (bCategory == 11 || bCategory == 12)
		{
			StatsListUnlink(&ptStats->tGlobalList);
			return;
		}
	}
	if (ptStats->tGlobalList.hUnit == hCloth)
	{
		if (fActive)
		{
			if (ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OFF)
				StatsItemSwitchOn(hCloth, hDye);
		}
		else if (!(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OFF))
			StatsItemSwitchOff(hCloth, hDye);
		return;
	}
	StatsUnitLinkList(hCloth, &ptStats->tGlobalList, fActive);
	ptStats->tGlobalList.hUnit = hCloth;
}

HUNIT __stdcall StatsTestModifying(HUNIT hUnit, BOOL *pfInUse)
{
	STATS_STRUCT *ptStats, *ptOwner;

	if (hUnit == NULL)
	{
		if (pfInUse != NULL)
			*pfInUse = FALSE;
		return NULL;
	}
	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
	{
		if (pfInUse != NULL)
			*pfInUse = FALSE;
		return NULL;
	}
	ptOwner = ptStats->tGlobalList.ptStats;
	if (ptOwner == NULL)
	{
		if (pfInUse != NULL)
			*pfInUse = FALSE;
		return NULL;
	}
	if (!(ptOwner->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
	{
		if (pfInUse != NULL)
			*pfInUse = FALSE;
		return NULL;
	}
	if (pfInUse != NULL)
		*pfInUse = !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OFF);
	return ptOwner->hOwner;
}

void __stdcall StatsUnitCallChanged(HUNIT hUnit, DWORD dwArg, int eStat, PFNSTATCHANGE pfnChangeFunction)
{
	STATS_STRUCT *ptStats;
	STATENTRY *ptEntry;
	int nKey;

	if (hUnit == NULL)
		return;
	ptStats = hUnit->ptStats;
	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return;
	nKey = STATKEY_MAKE(eStat, 0);
	if (StatKeysFindPlace(&ptStats->tChangedStats, nKey) != -1)
		return;
	ptEntry = StatArrayFindEntry(&ptStats->tGlobalList.tStats, nKey);
	if (ptEntry != NULL)
		pfnChangeFunction(hUnit, eStat, ptEntry->nValue, dwArg);
}

void __stdcall StatsUnitCallChangedAll(HUNIT hUnit, DWORD dwArg, PFNSTATCHANGE pfnChangeFunction)
{
	STATS_STRUCT *ptStats;
	STATENTRY *ptEntry;
	int *pnKey;
	int i;

	if (hUnit == NULL || !dwArg && pfnChangeFunction != NULL)
		return;
	ptStats = hUnit->ptStats;
	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return;
	for (i = 0; i < ptStats->tChangedStats.nKeys; i++)
	{
		pnKey = &ptStats->tChangedStats.pnKeys[i];
		ptEntry = StatArrayFindEntry(&ptStats->tGlobalList.tStats, *pnKey);
		if (ptEntry == NULL)
			pfnChangeFunction(hUnit, ((STATENTRY *)pnKey)->wStatId, 0, dwArg);
		else
			pfnChangeFunction(hUnit, ptEntry->wStatId, ptEntry->nValue, dwArg);
	}
}

void __stdcall StatsUnitClearFieldEc(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	if (hUnit == NULL)
		return;
	ptStats = hUnit->ptStats;
	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return;
	if (ptStats->tChangedStats.pnKeys != NULL)
	{
#line 2590
		D2FREEPOOL(ptStats->tGlobalList.pMemPool, ptStats->tChangedStats.pnKeys);
		ptStats->tChangedStats.pnKeys = NULL;
	}
	ptStats->tChangedStats.nMaxKeys = 0;
	ptStats->tChangedStats.nKeys = 0;
}

DWORD __stdcall StatsUnitGetAlignment(HUNIT hUnit)
{
	PTSTATLIST ptList;

	if (hUnit == NULL)
		return 0;
	if (hUnit->ptStats == NULL)
		return 0;
	if (UnitGetType(hUnit) >= UNIT_PLAYER && UnitGetType(hUnit) <= UNIT_MONSTER)
	{
		ptList = StatsFindListByState(hUnit, 105);
		if (ptList != NULL)
			return StatsListGetFull(ptList, STATS_ALIGNMENT, 0);
		return 0;
	}
	return 2;
}

void __stdcall StatsUnitSetHasOverlay(HUNIT hUnit)
{
	if (hUnit != NULL && hUnit->ptStats != NULL)
		hUnit->ptStats->tGlobalList.dwFlags |= 256;
}

BOOL __stdcall StatsTestHasOverlay(HUNIT hUnit)
{
	if (hUnit == NULL)
		return FALSE;
	if (hUnit->ptStats == NULL)
		return FALSE;
	return (hUnit->ptStats->tGlobalList.dwFlags & 256) != 0;
}

DWORD __stdcall StatsListGetValueB(PTSTATLIST ptStatsList, int nStat)
{
	return StatsListGetFull(ptStatsList, nStat, 0);
}

static __inline PTSTATLIST StatsFindLinkedListA(STATS_STRUCT *ptStats, DWORD dwFlags)
{
	PTSTATLIST ptList;

	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return NULL;
	ptList = ptStats->ptList;
	while (ptList != NULL && !(ptList->dwFlags & dwFlags))
		ptList = ptList->ptNext;
	return ptList;
}

void __stdcall StatsUnitClearHasOverlay(HUNIT hUnit)
{
	if (hUnit == NULL)
		return;
	if (hUnit->ptStats == NULL)
		return;
	hUnit->ptStats->tGlobalList.dwFlags &= ~256;
	StatsListReset(StatsFindLinkedListA(hUnit->ptStats, 128));
}

#define STATEFLAG_DISGUISE 16
#define STATE_ISDISGUISE(ptState) ((ptState)->abFlags[STATEFLAG_DISGUISE >> 3] & (BYTE)gdwBitMasks[STATEFLAG_DISGUISE & 7])

static __inline PTSTATESTXT StatesGetRec(int nState)
{
	return nState >= 0 && nState < sgptDataTables->nNumStates ? &sgptDataTables->ptStatesTxt[nState] : NULL;
}

void __stdcall StatsUnitSetStateBit(HUNIT hUnit, int nState, BOOL fSet)
{
	STATS_STRUCT *ptStats;
	PTSTATESTXT ptState;
	DWORD dwOldState;

	if (hUnit == NULL)
		return;
	ptStats = hUnit->ptStats;
	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return;
	dwOldState = ptStats->pdwStates[nState >> 5] & gdwBitMasks[nState & 31];
	if (fSet)
		ptStats->pdwStates[nState >> 5] |= gdwBitMasks[nState & 31];
	else
		ptStats->pdwStates[nState >> 5] &= gdwInvBitMasks[nState & 31];
	if (!(!dwOldState && fSet || dwOldState && !fSet))
		return;
	ptStats->pdwStates[(sgptDataTables->nNumStates + 31) / 32 + (nState >> 5)] |= gdwBitMasks[nState & 31];
	ptState = StatesGetRec(nState);
	if (ptState == NULL)
		return;
	if (fSet)
	{
		if (STATE_ISDISGUISE(ptState))
			hUnit->dwFlags |= 8;
	}
	else if (STATE_ISDISGUISE(ptState) && !StatsUnitTestStateFlag(hUnit, STATEFLAG_DISGUISE))
		hUnit->dwFlags &= ~8;
}

DWORD __stdcall StatsUnitTestStateBit(HUNIT hUnit, int nState)
{
	STATS_STRUCT *ptStats;

	if (hUnit == NULL)
		return 0;
	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return 0;
	if (!(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return 0;
	return ptStats->pdwStates[nState >> 5] & gdwBitMasks[nState & 31];
}

DWORD *__stdcall StatsUnitGetStateRow(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	if (hUnit == NULL)
		return NULL;
	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return NULL;
	if (!(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return NULL;
	return ptStats->pdwStates;
}

DWORD *__stdcall StatsUnitGetChangedStateRow(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	if (hUnit == NULL)
		return NULL;
	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return NULL;
	if (!(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return NULL;
	return ptStats->pdwStates + (sgptDataTables->nNumStates + 31) / 32;
}

void __stdcall StatsUnitExpireLists(HUNIT hUnit, int nFrame)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList, ptNext;
	DWORD dwFlags;

	if (hUnit == NULL)
		return;
	ptStats = hUnit->ptStats;
	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return;
	ptList = ptStats->ptList;
	if (nFrame)
	{
		for (; ptList != NULL; ptList = ptNext)
		{
			dwFlags = ptList->dwFlags;
			ptNext = ptList->ptNext;
			if (dwFlags & STATLIST_FLAG_EXPIRES && (int)ptList->dwExpiry <= nFrame)
			{
				if (!(dwFlags & STATLIST_FLAG_OWNER))
					StatsListDestroy(ptList);
				ptNext = ptStats->ptList;
			}
		}
	}
	else
	{
		for (; ptList != NULL; ptList = ptNext)
		{
			dwFlags = ptList->dwFlags;
			ptNext = ptList->ptNext;
			if (dwFlags & STATLIST_FLAG_EXPIRES)
			{
				--ptList->dwExpiry;
				if ((int)ptList->dwExpiry <= 0)
				{
					if (!(dwFlags & STATLIST_FLAG_OWNER))
						StatsListDestroy(ptList);
					ptNext = ptStats->ptList;
				}
			}
		}
	}
}

int __stdcall StatsUnitGetFullEntries(HUNIT hUnit, PTSTATENTRY ptEntries, int nMax)
{
	PTSTATENTRY ptEntry, ptEnd;
	int nCount;

	if (hUnit == NULL)
		return 0;
	if (hUnit->ptStats == NULL)
		return 0;
	if (!(hUnit->ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return 0;
	nCount = hUnit->ptStats->tFullStats.nEntries < nMax ? hUnit->ptStats->tFullStats.nEntries : nMax;
	ptEntry = hUnit->ptStats->tFullStats.ptEntries;
	for (ptEnd = ptEntry + nCount; ptEntry < ptEnd; ptEntry++)
		*ptEntries++ = *ptEntry;
	return nCount;
}

int __stdcall StatsListGetEntries(PTSTATLIST ptList, PTSTATENTRY ptEntries, int nMax)
{
	PTSTATENTRY ptEntry, ptEnd;
	int nCount;

	if (ptList == NULL)
		return 0;
	nCount = ptList->tStats.nEntries < nMax ? ptList->tStats.nEntries : nMax;
	ptEntry = ptList->tStats.ptEntries;
	for (ptEnd = ptEntry + nCount; ptEntry < ptEnd; ptEntry++)
		*ptEntries++ = *ptEntry;
	return nCount;
}

void __stdcall StatsListAddToList(PTSTATLIST ptList, PTSTATLIST ptAddList)
{
	STATENTRY *ptEntry, *ptEnd;

	if (ptList == NULL || ptAddList == NULL)
		return;
	ptEntry = ptAddList->tStats.ptEntries;
	for (ptEnd = &ptEntry[ptAddList->tStats.nEntries]; ptEntry < ptEnd; ptEntry++)
		StatsListAddValue(ptList, ptEntry->wStatId, ptEntry->nValue, ptEntry->wLayer);
}

void __stdcall StatsSetListRemoveCallback(PTSTATLIST ptStatsList, PFNSTATLISTREMOVED pfnRemove)
{
	if (ptStatsList != NULL)
		ptStatsList->pfnRemoveCallback = pfnRemove;
}

void __stdcall StatsUnitFreeLists(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList, ptNext;

	if (hUnit == NULL)
		return;
	ptStats = hUnit->ptStats;
	if (ptStats == NULL || !(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return;
	for (ptList = ptStats->ptList; ptList != NULL; ptList = ptNext)
	{
		ptNext = ptList->ptNext;
		if (ptList->dwSourceType != UNIT_ITEM && !(ptList->dwFlags & 0x181) && !StatsUnitTestStateKept(hUnit, ptList->dwState))
		{
			if (!(ptList->dwFlags & STATLIST_FLAG_OWNER))
				StatsListDestroy(ptList);
			ptNext = ptStats->ptList;
		}
	}
}

void __stdcall StatsUnitClampToMax(HUNIT hUnit)
{
	int nValue, nMax;

	if (hUnit == NULL || hUnit->ptStats == NULL)
		return;
	nValue = StatsUnitGetValue(hUnit, STATS_STAMINA, 0);
	nMax = StatsUnitCalcMaxStamina(hUnit);
	if (nValue > nMax)
		StatsUnitAddValue(hUnit, STATS_STAMINA, nMax - nValue, 0);
	nValue = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	nMax = StatsUnitCalcMaxMana(hUnit);
	if (nValue > nMax)
		StatsUnitAddValue(hUnit, STATS_MANA, nMax - nValue, 0);
	nValue = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	nMax = StatsUnitCalcMaxHp(hUnit);
	if (nValue > nMax)
		StatsUnitAddValue(hUnit, STATS_HITPOINTS, nMax - nValue, 0);
}

BOOL __stdcall StatsChangeSetInactiveFlag(HUNIT hUnit, DWORD dwState, BOOL fSet)
{
	PTSTATLIST ptList;

	if (dwState)
	{
		ptList = StatsFindListByState(hUnit, dwState);
		if (ptList)
		{
			if (fSet)
			{
				if (!(ptList->dwFlags & 8192))
				{
					StatsListUnlink(ptList);
					ptList->dwFlags |= 8192;
					StatsUnitLinkList(hUnit, ptList, TRUE);
					return TRUE;
				}
			}
			else if (ptList->dwFlags & 8192)
			{
				StatsListUnlink(ptList);
				ptList->dwFlags &= ~8192;
				StatsUnitLinkList(hUnit, ptList, TRUE);
				return TRUE;
			}
		}
	}
	return FALSE;
}

void __stdcall StatsUnitRebuildExport(HUNIT hUnit, HUNIT hItem)
{
	STATENTRY *ptEntry, *ptEnd;
	PTITEMSTATCOSTTXT ptCost, ptOtherCost;
	WORD *pwStat;
	WORD wStat;
	int nKey;
	int nValue;
	int i;

	if (hUnit == NULL || hItem == NULL || UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	if (hItem->ptStats == NULL || !(hItem->ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return;
	ptEntry = hItem->ptStats->tFullStats.ptEntries;
	for (ptEnd = &ptEntry[hItem->ptStats->tFullStats.nEntries]; ptEntry < ptEnd; ptEntry++)
	{
		ptCost = ItemStatCostGetRec(ptEntry->wStatId);
		switch (ptCost->op)
		{
		case 6:
		case 7:
			pwStat = ptCost->op_stat;
			for (i = 0; i < 3; i++, pwStat++)
			{
				wStat = *pwStat;
				if (wStat == 0xffff)
					break;
				ptOtherCost = ItemStatCostGetRec(wStat);
				nKey = STATKEY_MAKE(wStat, 0);
				nValue = StatsListCalcValue(hUnit->ptStats, nKey);
				StatsListSetFullValue(hUnit->ptStats, nKey, nValue, ptOtherCost, hUnit);
			}
			break;
		}
	}
}

void __stdcall StatsUnitUnlinkList(HUNIT hUnit, PTSTATLIST ptListVictim)
{
	StatsListUnlink(ptListVictim);
}

int __stdcall StatsUnitCalcMaxHp(HUNIT hUnit)
{
	return StatsUnitGetValue(hUnit, STATS_MAXHP, 0);
}

int __stdcall StatsUnitCalcMaxMana(HUNIT hUnit)
{
	return StatsUnitGetValue(hUnit, STATS_MAXMANA, 0);
}

int __stdcall StatsUnitCalcMaxStamina(HUNIT hUnit)
{
	return StatsUnitGetValue(hUnit, STATS_MAXSTAMINA, 0);
}

int __stdcall StatsUnitCalcMaxDurability(HUNIT hUnit)
{
	if (!StatsUnitGetOwnValue(hUnit, STATS_MAXDURABILITY, 0))
		return 0;
	return StatsListGetFull(&hUnit->ptStats->tGlobalList, STATS_MAXDURABILITY, 0);
}

int __stdcall StatsUnitCalcMaxDamage(HUNIT hUnit, BOOL fTwoHand)
{
	if (fTwoHand)
		return StatsUnitGetValue(hUnit, STATS_SECONDARY_MAXDAMAGE, 0);
	return StatsUnitGetValue(hUnit, STATS_MAXDAMAGE, 0);
}

int __stdcall StatsUnitCalcMinDamage(HUNIT hUnit, BOOL fTwoHand)
{
	if (fTwoHand)
		return StatsUnitGetValue(hUnit, STATS_SECONDARY_MINDAMAGE, 0);
	return StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0);
}

int __stdcall StatsUnitCalcMaxThrowDamage(HUNIT hUnit)
{
	return StatsUnitGetValue(hUnit, STATS_ITEM_THROW_MAXDAMAGE, 0);
}

int __stdcall StatsUnitCalcMinThrowDamage(HUNIT hUnit)
{
	return StatsUnitGetValue(hUnit, STATS_ITEM_THROW_MINDAMAGE, 0);
}

int __stdcall StatsUnitCalcArmorClass(HUNIT hUnit)
{
	return StatsUnitGetValue(hUnit, STATS_ARMORCLASS, 0);
}

void __stdcall StatsUnitRemoveDye(HUNIT hCloth, HUNIT hDye)
{
	if (hDye == NULL || hDye->ptStats == NULL)
		return;
	StatsListUnlink(&hDye->ptStats->tGlobalList);
}

void __stdcall StatsListSetValuePacked(PTSTATLIST ptStatsList, int eStat, int nVal1, int nVal2)
{
	StatsListSetValueA(ptStatsList, eStat, nVal1, 0);
}

int __stdcall StatsUnitGetExportValue(HUNIT hOwner, HUNIT hUnit, int nStat)
{
	return StatsUnitGetValue(hUnit, nStat, 0);
}

DWORD __stdcall StatsGetListEndFrame(PTSTATLIST ptList)
{
	if (ptList == NULL)
		return 0;
	return ptList->dwExpiry;
}

void __stdcall StatsSetListEndFrame(PTSTATLIST ptStatsList, DWORD dwValue)
{
	if (ptStatsList != NULL)
	{
		if ((int)dwValue > 0)
			ptStatsList->dwFlags |= STATLIST_FLAG_EXPIRES;
		ptStatsList->dwExpiry = dwValue;
	}
}

void __stdcall StatsSetListSkill(PTSTATLIST ptList, DWORD dwSkill)
{
	ptList->dwSkill = dwSkill;
}

DWORD __stdcall StatsGetListSkill(PTSTATLIST ptList)
{
	return ptList->dwSkill;
}

void __stdcall StatsSetListSkillLevel(PTSTATLIST ptList, DWORD dwSkillLevel)
{
	ptList->dwSkillLevel = dwSkillLevel;
}

DWORD __stdcall StatsGetListSkillLevel(PTSTATLIST ptList)
{
	return ptList->dwSkillLevel;
}

static int __fastcall StatsListGetLayers(PTSTATLIST ptList, int nStat, PTSTATENTRY ptEntries, int nMax);

static __inline int StatArrayFindFirst(STATARRAY *ptArray, int nKey)
{
	STATENTRY *ptEntries;
	int nLow, nHigh, nMid;

	nLow = 0;
	nHigh = ptArray->nEntries;
	ptEntries = ptArray->ptEntries;
	while (nLow < nHigh)
	{
		nMid = (nHigh - nLow) / 2 + nLow;
		if (nKey > ptEntries[nMid].nKey)
			nLow = nMid + 1;
		else if (nKey < ptEntries[nMid].nKey)
			nHigh = nMid;
		else
			return nMid;
	}
	return nLow < ptArray->nEntries ? nLow : -1;
}

int __stdcall StatsListGetStatEntries(PTSTATLIST ptList, int nStat, PTSTATENTRY ptEntries, int nMax)
{
	return StatsListGetLayers(ptList, nStat, ptEntries, nMax);
}

static int __fastcall StatsListGetLayers(PTSTATLIST ptList, int nStat, PTSTATENTRY ptEntries, int nMax)
{
	STATARRAY *ptArray;
	STATENTRY *ptEntry;
	int nPlace;
	int nCount;
	int nKey;

	if (ptList == NULL)
		return 0;
	ptArray = StatsListGetFullArray(ptList);
	nPlace = StatArrayFindFirst(ptArray, STATKEY_MAKE(nStat, 0));
	if (nPlace < 0)
		return 0;
	nCount = 0;
	ptEntry = &ptArray->ptEntries[nPlace];
	while (nPlace < ptArray->nEntries)
	{
		nKey = ptEntry->nKey;
		if (ptEntry->wStatId != nStat)
			return nCount;
		if (nCount >= nMax)
			return nCount;
		ptEntries->nKey = nKey;
		ptEntries->nValue = ptEntry->nValue;
		nCount++;
		nPlace++;
		ptEntry++;
		ptEntries++;
	}
	return nCount;
}

int __stdcall StatsUnitGetStatEntries(HUNIT hUnit, int nStat, PTSTATENTRY ptEntries, int nMax)
{
	if (hUnit->ptStats == NULL)
		return 0;
	if (!(hUnit->ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return 0;
	return StatsListGetLayers(&hUnit->ptStats->tGlobalList, nStat, ptEntries, nMax);
}

int __stdcall StatsUnitCalcValue(HUNIT hUnit, int nStat)
{
	if (hUnit->ptStats == NULL)
		return 0;
	if (!(hUnit->ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return 0;
	return StatsListCalcValue(hUnit->ptStats, STATKEY_MAKE(nStat, 0));
}

BOOL __stdcall StatsItemSwitchOn(HUNIT hUnit, HUNIT hItem)
{
	STATS_STRUCT *ptStats, *ptUnitStats;
	STATARRAY *ptArray;
	STATENTRY *ptEntry, *ptEnd;
	PTITEMSTATCOSTTXT ptCost;

	if (hUnit == NULL || hItem == NULL)
		return FALSE;
	ptStats = hItem->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->tGlobalList.hUnit != hUnit)
	{
		StatsUnitApplyDye(hUnit, hItem, TRUE);
		return FALSE;
	}
	ptUnitStats = hUnit->ptStats;
	if (ptUnitStats == NULL || !(ptUnitStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return FALSE;
	if (!(ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OFF))
		return FALSE;
	ptStats->tGlobalList.dwFlags &= ~STATLIST_FLAG_OFF;
	ptArray = StatsListGetFullArray(&ptStats->tGlobalList);
	ptEntry = ptArray->ptEntries;
	for (ptEnd = &ptEntry[ptArray->nEntries]; ptEntry < ptEnd; ptEntry++)
	{
		ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(ptEntry->nKey));
		if (ptCost != NULL && COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_damagerelated))
			StatsListPropagate(&ptUnitStats->tGlobalList, ptEntry->nKey, ptEntry->nValue, hItem);
	}
	return TRUE;
}

BOOL __stdcall StatsItemSwitchOff(HUNIT hUnit, HUNIT hItem)
{
	STATS_STRUCT *ptStats, *ptUnitStats;
	STATARRAY *ptArray;
	STATENTRY *ptEntry, *ptEnd;
	PTITEMSTATCOSTTXT ptCost;

	if (hUnit == NULL || hItem == NULL)
		return FALSE;
	ptStats = hItem->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->tGlobalList.hUnit != hUnit)
	{
		StatsUnitApplyDye(hUnit, hItem, FALSE);
		return FALSE;
	}
	ptUnitStats = hUnit->ptStats;
	if (ptUnitStats == NULL || !(ptUnitStats->tGlobalList.dwFlags & STATLIST_FLAG_OWNER))
		return FALSE;
	if (ptStats->tGlobalList.dwFlags & STATLIST_FLAG_OFF)
		return FALSE;
	ptStats->tGlobalList.dwFlags |= STATLIST_FLAG_OFF;
	ptArray = StatsListGetFullArray(&ptStats->tGlobalList);
	ptEntry = ptArray->ptEntries;
	for (ptEnd = &ptEntry[ptArray->nEntries]; ptEntry < ptEnd; ptEntry++)
	{
		ptCost = ItemStatCostGetRec(STATKEY_GETSTAT(ptEntry->nKey));
		if (ptCost != NULL && COSTFLAG(ptCost, ITEMSTATCOSTTXT_FLAG_damagerelated))
			StatsListPropagate(&ptUnitStats->tGlobalList, ptEntry->nKey, -ptEntry->nValue, hItem);
	}
	return TRUE;
}

#define NUM_EXPORT_STATS 329

struct STATEXPORT
{
	int eStat;
	int eTarget;
	int nValue;
};
