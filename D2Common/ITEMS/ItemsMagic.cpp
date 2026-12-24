#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\ITEMS\\ItemsMagic.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"


static const int sgcanSetUnitStates[] = { 161, 162, 163, 164, 165, 166 };
static const int sgcanSetItemCount[64] =
{
	0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
	1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
};

static int ITEMSCountSetItems(DWORD dwItems)
{
	if (dwItems >= 64)
		return 0;
	return sgcanSetItemCount[dwItems];
}

BOOL ITEMSUpdateSetLists(HUNIT hItem, DWORD dwItems)
{
	PTSETITEMINFO ptSetItemInfo;
	int nIndex;
	int nState;
	int nCount;
	int i;

	if (ITEMSDataGetModType(hItem) != 5)
		return FALSE;
	ptSetItemInfo = ITEMSGetSetItemInfo(hItem);
	if (!ptSetItemInfo)
		return FALSE;
	switch (ptSetItemInfo->add)
	{
	case 0:
		return FALSE;
	case 2:
		nCount = ITEMSCountSetItems(dwItems) - 1;
		for (i = 0; i < nCount; i++)
			StatsChangeSetInactiveFlag(hItem, sgcanSetUnitStates[i], FALSE);
		for (i = nCount; i < 5; i++)
			StatsChangeSetInactiveFlag(hItem, sgcanSetUnitStates[i], TRUE);
		break;
	case 1:
		nIndex = ITEMSGetIndexInSet(hItem);
		for (i = 0; i < 6; i++)
		{
			nState = i;
			if (i == nIndex)
				continue;
			if (i > nIndex)
				nState--;
			if (dwItems & (1 << i))
				StatsChangeSetInactiveFlag(hItem, sgcanSetUnitStates[nState], FALSE);
			else
				StatsChangeSetInactiveFlag(hItem, sgcanSetUnitStates[nState], TRUE);
		}
		break;
	}
	return TRUE;
}


BOOL ITEMSUpdateSetBonuses(HUNIT hUnit, HUNIT hItem, int nMode)
{
	PTSTATLIST ptList;
	DWORD dwSetId;
	DWORD nUnitState;
	int nFree;
	int i;

	if (nMode > 1)
		return FALSE;
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (ITEMSDataGetModType(hItem) != 5)
		return FALSE;
	if (hUnit->eType == UNIT_ITEM && ITEMSTestModTypeMagicOrAbove(hUnit))
		return FALSE;
	dwSetId = ITEMSDataGetUniqueOrSetRow(hItem);
	if (!ItemTblsGetSetItem(dwSetId))
		return FALSE;
	nFree = -1;
	for (i = 0; i < 6; i++)
	{
		nUnitState = sgcanSetUnitStates[i];
#line 167
		D2ASSERT(nUnitState);
		ptList = StatsFindListByState(hUnit, nUnitState);
		if (ptList)
		{
			if (dwSetId == StatsListGetValueB(ptList, 71))
				break;
			ptList = NULL;
		}
		else if (nFree < 0)
			nFree = i;
	}
	if (!ptList)
	{
		if (nMode == 1)
			return FALSE;
		if (nFree < 0)
			return FALSE;
		nUnitState = sgcanSetUnitStates[nFree];
		ptList = StatsAllocList(hUnit->dwMemPool, 0, 0, hItem->eType, hItem->dwId);
		StatsUnitLinkList(hUnit, ptList);
		StatsSetListState(ptList, nUnitState);
	}
	else if (nMode == 0)
		StatsListReset(ptList);
	switch (nMode)
	{
	case 1:
		StatsUnitUnlinkList(hUnit, ptList);
		StatsListFree(ptList);
		break;
	case 0:
		StatsListAddValue(ptList, 71, dwSetId);
		ITEMSModsApplySetBonuses(hUnit, hItem, nUnitState);
		break;
	}
	return TRUE;
}

static DWORD ITEMSGetWornSetItems(HUNIT hUnit, HUNIT hItem)
{
	DWORD dwNode;

	dwNode = (DWORD)INVENTORYListFindNode((void *)hUnit->ptInventory, hItem);
	if (!dwNode)
		return 0;
	if (INVENTORYNodeGetCategory((PTINVLISTNODE)dwNode) != 3)
		return 0;
	return ITEMSGetSetCompletionRecord(hUnit, hItem, TRUE);
}

BOOL __stdcall ITEMSUpdateSet(HUNIT hUnit, HUNIT hItem, int nMode, BOOL fForceLists)
{
	DWORD dwWorn;

#line 228
	D2ASSERT(hUnit);
#line 229
	D2ASSERT(hItem);
	dwWorn = ITEMSGetWornSetItems(hUnit, hItem);
	if (fForceLists || !nMode)
	{
		if (ITEMSUpdateSetLists(hItem, dwWorn))
			StatsUnitRebuildExport(hUnit, hItem);
	}
	ITEMSUpdateSetBonuses(hUnit, hItem, nMode);
	return TRUE;
}
