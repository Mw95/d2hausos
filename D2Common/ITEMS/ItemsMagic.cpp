#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\ITEMS\\ItemsMagic.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "../DATATBLS/DataTbls.h"
#include "../UNITS/UnitsLocal.h"

static const int sgcanSetUnitStates[] = { 165, 166, 167, 168, 169, 170 };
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
	PTSETITEMSTXT ptSetItemInfo;
	int nIndex;
	int nState;
	int nCount;
	int i;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (ITEMSDataGetModType(hItem) != ITEMQUAL_SET)
		return FALSE;
	ptSetItemInfo = ITEMSGetSetItemInfo(hItem);
	if (!ptSetItemInfo)
		return FALSE;
	switch (ptSetItemInfo->add_func)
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
	PTSETITEMSTXT ptSetItem;
	DWORD nUnitState;
	int nSet;
	int nFree;
	int i;

	if (nMode > 1)
		return FALSE;
	if (hUnit == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (ITEMSDataGetModType(hItem) != ITEMQUAL_SET)
		return FALSE;
	if (UnitGetType(hUnit) == UNIT_ITEM && ITEMSTestModTypeMagicOrAbove(hUnit))
		return FALSE;
	ptSetItem = SetItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
	if (ptSetItem == NULL)
		return FALSE;
	nSet = ptSetItem->set;
	if (nSet < 0 || nSet >= sgptDataTables->nNumSets)
		return FALSE;
	nFree = -1;
	for (i = 0; i < 6; i++)
	{
		nUnitState = sgcanSetUnitStates[i];
		ptList = StatsFindListByState(hUnit, nUnitState);
		if (ptList != NULL)
		{
			if (nSet == (int)StatsListGetValueA(ptList, STATS_VALUE, 0))
				break;
			ptList = NULL;
		}
		else if (nFree < 0)
			nFree = i;
	}
	if (ptList == NULL)
	{
		if (nMode == 1)
			return FALSE;
		if (nFree < 0)
			return FALSE;
		nUnitState = sgcanSetUnitStates[nFree];
		ptList = StatsAllocList(UnitReadPool(hUnit), 0, 0, UnitGetType(hItem), UnitGetId(hItem));
		StatsUnitLinkList(hUnit, ptList, TRUE);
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
		StatsListAddValue(ptList, STATS_VALUE, nSet, 0);
		ITEMSModsApplySetBonuses(hUnit, hItem, nUnitState);
		break;
	}
	return TRUE;
}

static DWORD ITEMSGetWornSetItems(HUNIT hUnit, HUNIT hItem)
{
	PTINVLISTNODE ptNode;

	ptNode = INVENTORYListFindNode(hUnit->ptInventory, hItem);
	if (!ptNode)
		return 0;
	if (INVENTORYNodeGetCategory(ptNode) != 3)
		return 0;
	return ITEMSGetSetCompletionRecord(hUnit, hItem, TRUE);
}

BOOL __stdcall ITEMSUpdateSet(HUNIT hUnit, HUNIT hItem, int nMode, BOOL fForceLists)
{
	DWORD dwWorn;

	if (hUnit == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (hUnit->ptInventory == 0)
		return FALSE;
	dwWorn = ITEMSGetWornSetItems(hUnit, hItem);
	if (fForceLists || !nMode)
		ITEMSUpdateSetLists(hItem, dwWorn);
	ITEMSUpdateSetBonuses(hUnit, hItem, nMode);
	return TRUE;
}
