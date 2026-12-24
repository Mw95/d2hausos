/* The statement logic of ITEMSUnpackByTime follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\INVENTORY\\InvList.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "../DATATBLS/DataTbls.h"

void __stdcall LoggingUnpackDword(int nPacked, DWORD *pdwLow, int *pnHigh)
{
	*pdwLow = nPacked & 511;
	*pnHigh = (nPacked >> 9) & 31;
}

void __stdcall ITEMSUnpackCharges(int nPacked, int *pnSkill, int *pnLevel, int *pnCharges, int *pnMaxCharges)
{
	*pnSkill = nPacked & 511;
	*pnLevel = (nPacked >> 9) & 31;
	*pnCharges = (nPacked >> 14) & 255;
	*pnMaxCharges = (nPacked >> 22) & 255;
}

static __inline int ITEMSAbs(int nValue)
{
	if (nValue < 0)
		return -nValue;
	return nValue;
}

static __inline int ITEMSClamp(int nValue, int nMin, int nMax)
{
	nValue = nValue > nMin ? nValue : nMin;
	if (nValue >= nMax)
		return nMax;
	return nValue;
}

#define STATLIST_CHARGES 0x40

BOOL __stdcall ITEMSGetCharges(HUNIT hItem, int nSkill, int nLevel, int *pnCharges, PTSTATLIST *pptStatList)
{
	PTSTATLIST ptStatList;
	PTINVLISTNODE ptNode;
	HUNIT hChild;
	int nLayer;
	int nValue;

	if (pnCharges != NULL)
		*pnCharges = 0;
	if (pptStatList != NULL)
		*pptStatList = NULL;
	if (hItem == NULL || hItem->eType != UNIT_ITEM)
		return FALSE;
	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return FALSE;
	if (nLevel <= 0 || nLevel > 63)
		return FALSE;
	nLayer = (nSkill << sgptDataTables->nStuffBits) + (nLevel & sgptDataTables->nStuffMask);
	for (ptStatList = StatsFindListByMask(hItem, STATLIST_CHARGES); ptStatList != NULL; ptStatList = StatsGetNextListWithFlag(ptStatList, STATLIST_CHARGES))
	{
		nValue = StatsListGetValueA(ptStatList, STATS_CHARGEDSKILL_FIRST, nLayer);
		if (nValue != 0)
		{
			if (pnCharges != NULL)
				*pnCharges = nValue & 255;
			if (pptStatList != NULL)
				*pptStatList = ptStatList;
			return TRUE;
		}
	}
	if (hItem->ptInventory != 0)
	{
		for (ptNode = INVENTORYGetCategoryListHead(hItem->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			hChild = INVENTORYNodeGetKeyA(ptNode);
			if (ITEMSGetCharges(hChild, nSkill, nLevel, pnCharges, pptStatList))
				return TRUE;
		}
	}
	return FALSE;
}

BOOL __stdcall ITEMSSetCharges(HUNIT hItem, int nSkill, int nLevel, int nCharges)
{
	PTSTATLIST ptStatList;
	PTINVLISTNODE ptNode;
	HUNIT hChild;
	int nLayer;
	int nMaxCharges;

	if (hItem == NULL)
		return FALSE;
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	nLayer = (nSkill << sgptDataTables->nStuffBits) + (nLevel & sgptDataTables->nStuffMask);
	for (ptStatList = StatsFindListByMask(hItem, STATLIST_CHARGES); ptStatList != NULL; ptStatList = StatsGetNextListWithFlag(ptStatList, STATLIST_CHARGES))
	{
		nMaxCharges = StatsListGetValueA(ptStatList, STATS_CHARGEDSKILL_FIRST, nLayer);
		if (nMaxCharges != 0)
		{
			nMaxCharges >>= 8;
			if (nMaxCharges > 0 && nMaxCharges <= 255)
			{
				nCharges = nCharges <= 0 ? 0 : nCharges;
				if (nCharges >= nMaxCharges)
					nCharges = nMaxCharges;
				StatsListSetValueForUnitB(ptStatList, STATS_CHARGEDSKILL_FIRST, (nMaxCharges << 8) + (nCharges & 255), nLayer, hItem);
				return TRUE;
			}
			return FALSE;
		}
	}
	if (hItem->ptInventory != 0)
	{
		for (ptNode = INVENTORYGetCategoryListHead(hItem->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			hChild = INVENTORYNodeGetKeyA(ptNode);
			if (ITEMSSetCharges(hChild, nSkill, nLevel, nCharges))
				return TRUE;
		}
	}
	return FALSE;
}

int __stdcall ITEMSUnpackByTime(int nPacked, int nPeriod, int nTime, int *pnPeriod, int *pnMin, int *pnMax)
{
	int nStatPeriod, nMin, nMax, nDistance;

	nStatPeriod = nPacked & 3;
	nMin = ((nPacked >> 2) & 1023) - 256;
	nMax = ((nPacked >> 12) & 1023) - 256;
	if (pnPeriod)
		*pnPeriod = nStatPeriod;
	if (pnMin)
		*pnMin = nMin;
	if (pnMax)
		*pnMax = nMax;
	nDistance = (ITEMSAbs(nTime - nStatPeriod * 90) + 7) / 15 * 15;
	nDistance = ITEMSClamp(nDistance, 0, 359);
	if (nDistance > 180)
		nDistance = 360 - nDistance;
	return nMax - (nMax - nMin) * nDistance / 180;
}

int __stdcall ITEMSPackSkill(int nSkill, int nLevel)
{
	return (nLevel << 9) + nSkill;
}

void __stdcall ITEMSUnpackCastSkill(int nPacked, int *pnSkill, int *pnLevel, int *pnChance)
{
	*pnSkill = nPacked & 511;
	*pnLevel = (nPacked >> 9) & 31;
	*pnChance = (nPacked >> 14) & 127;
}

int __stdcall ITEMSPackCastSkill(int nSkill, int nLevel, int nChance)
{
	return (((nChance << 5) + nLevel) << 9) + nSkill;
}
