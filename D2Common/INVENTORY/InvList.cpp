#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\INVENTORY\\InvList.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
#include "D2Macros.h"

void __stdcall StatsListSetValueB(PTSTATLIST ptStatsList, int eStat, int nValue);
PTSTATLIST __stdcall StatsGetListWithStateOrFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag);

struct INVLISTNODE
{
	DWORD field_00;
	HUNIT hItem;
	DWORD field_08;
	DWORD field_0c;
	struct INVLISTNODE *ptNext;
};
typedef struct INVLISTNODE INVLISTNODE, *PTINVLISTNODE;

PTINVLISTNODE __stdcall INVENTORYNodeGetNext(PTINVLISTNODE ptNode)
{
#line 22
	D2ASSERT(ptNode);
	return ptNode->ptNext;
}

HUNIT __stdcall INVENTORYNodeGetKeyA(PTINVLISTNODE ptNode)
{
#line 32
	D2ASSERT(ptNode);
	return ptNode->hItem;
}

DWORD __stdcall INVENTORYNodeGetItemId(PTINVLISTNODE ptNode)
{
#line 42
	D2ASSERT(ptNode);
	return ptNode->field_08;
}

DWORD __stdcall INVENTORYNodeGetCategory(PTINVLISTNODE ptNode)
{
#line 52
	D2ASSERT(ptNode);
	return ptNode->field_0c;
}

DWORD __stdcall INVENTORYNodeSetAcceptedIfWeapon(PTINVLISTNODE ptNode, DWORD dwValue)
{
	DWORD dwValid;

#line 63
	D2ASSERT(ptNode);
	dwValid = ITEMSIsA(ptNode->hItem, 45);
	if (dwValid)
		ptNode->field_00 = dwValue;
	return dwValid;
}

DWORD __stdcall INVENTORYNodeGetAccepted(PTINVLISTNODE ptNode)
{
#line 75
	D2ASSERT(ptNode);
	return ptNode->field_00;
}

PTINVLISTNODE __stdcall INVENTORYListFindNode(void *ptContainer, HUNIT hItem)
{
	PTINVLISTNODE ptNode;

	ptNode = (PTINVLISTNODE)D2CommonINVENTORYGetCategoryListHead(ptContainer);
	while (ptNode != NULL)
	{
		if (ptNode->hItem == hItem)
			return ptNode;
		ptNode = ptNode->ptNext;
	}
	return NULL;
}

HUNIT __stdcall INVENTORYNodeGetKeyB(PTINVLISTNODE ptNode)
{
#line 100
	D2ASSERT(ptNode);
	return ptNode->hItem;
}

DWORD __stdcall INVENTORYNodeGetDeltaItemId(PTINVLISTNODE ptNode)
{
#line 110
	D2ASSERT(ptNode);
	return ptNode->field_00;
}

DWORD __stdcall INVENTORYNodeGetTrackedNext(PTINVLISTNODE ptNode)
{
#line 120
	D2ASSERT(ptNode);
	return ptNode->field_0c;
}

HUNIT __stdcall INVENTORYNodeGetTrackedKey(PTINVLISTNODE ptNode)
{
#line 130
	D2ASSERT(ptNode);
	return ptNode->hItem;
}

DWORD __stdcall INVENTORYNodeGetTrackedData(PTINVLISTNODE ptNode)
{
#line 140
	D2ASSERT(ptNode);
	return ptNode->field_08;
}

DWORD __stdcall INVENTORYNodeGetTrackedFlag(PTINVLISTNODE ptNode)
{
#line 150
	D2ASSERT(ptNode);
	return ptNode->field_00;
}

void __stdcall LoggingUnpackDword(int nPacked, DWORD *pdwLow, int *pnHigh)
{
	*pdwLow = (DWORD)nPacked & 511;
	*pnHigh = (nPacked >> 9) & 31;
}

void __stdcall ITEMSUnpackCharges(int nPacked, int *pnSkill, int *pnLevel, int *pnCharges, int *pnMaxCharges)
{
	*pnSkill = nPacked & 511;
	*pnLevel = (nPacked >> 9) & 31;
	*pnCharges = (nPacked >> 14) & 255;
	*pnMaxCharges = (nPacked >> 22) & 255;
}

BOOL __stdcall ITEMSSetCharges(HUNIT hItem, int nStatId, int nPacked, int nCharges, DWORD dwState, DWORD dwFlags)
{
	PTSTATLIST ptStatList;

	ptStatList = StatsGetListWithStateOrFlag(hItem, dwState, dwFlags);
	if (ptStatList == NULL)
		return FALSE;
	StatsListSetValueB(ptStatList, nStatId, nPacked & ~(255 << 14) | nCharges << 14);
	return TRUE;
}

extern int ITEMSAbs(int nValue);   __inline int ITEMSAbs(int nValue)
{
	if (nValue < 0)
		return -nValue;
	return nValue;
}

int __stdcall ITEMSUnpackByTime(int nPacked, int nPeriod, int *pnPeriod, int *pnMin, int *pnMax)
{
	int nStatPeriod, nMin, nMax, nDistance;

	nStatPeriod = nPacked & 3;
	nMin = ((nPacked >> 2) & 1023) - 256;
	nMax = ((nPacked >> 12) & 1023) - 256;
	nDistance = ITEMSAbs(nPeriod - nStatPeriod);
	if (nDistance > 2)
		nDistance = 1;
	if (pnPeriod)
		*pnPeriod = nStatPeriod;
	if (pnMin)
		*pnMin = nMin;
	if (pnMax)
		*pnMax = nMax;
	return nMax - (nMax - nMin) * nDistance / 2;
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
