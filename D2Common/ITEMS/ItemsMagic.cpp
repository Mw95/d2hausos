#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\ITEMS\\ItemsMagic.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"

#define MAX_CHOOSE_LIST		512
#define MAX_SET_CHOICES		256

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};
typedef struct ITEMCHOOSENODE ITEMCHOOSENODE;

struct MAGICITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTMAGICAFFIXTXT	ptItemMods;
 	PTMAGICAFFIXTXT	ptSuffixes;
 	PTMAGICAFFIXTXT	ptPrefixes;
 	PTMAGICAFFIXTXT	ptAutoMagic;
};
typedef struct MAGICITEMMODSDATATBLDESC MAGICITEMMODSDATATBLDESC;
struct RAREITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTRAREAFFIXTXT	ptItemMods;
 	PTRAREAFFIXTXT	ptSuffixes;
 	PTRAREAFFIXTXT	ptPrefixes;
};
typedef struct RAREITEMMODSDATATBLDESC RAREITEMMODSDATATBLDESC;
struct HIQUALITYITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTQUALITYITEMSTXT	ptItemMods;
};
typedef struct HIQUALITYITEMMODSDATATBLDESC HIQUALITYITEMMODSDATATBLDESC;
struct BOOKITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTBOOKSTXT	ptItemMods;
};
typedef struct BOOKITEMMODSDATATBLDESC BOOKITEMMODSDATATBLDESC;
struct LOWQUALITYITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTLOWQUALITYITEMSTXT	ptItemMods;
};
typedef struct LOWQUALITYITEMMODSDATATBLDESC LOWQUALITYITEMMODSDATATBLDESC;

DWORD ITEMSTestFlag80000(HUNIT hItem);
void __fastcall ITEMSModsApplySetBonuses(HUNIT hOwner, HUNIT hItem, DWORD nState);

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

static int ITEMSMagicMax(int nA, int nB)
{
	return nA > nB ? nA : nB;
}

static int ITEMSMagicMin(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

static inline DWORD ITEMSRandom(void *ptSeed, DWORD dwMax)
{
	if (dwMax)
		return SeedRand((struct D2SEED *)ptSeed, dwMax);
	return 0;
}

static inline void ITEMSChooseListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
	ITEMCHOOSENODE *ptNode;
	int nNext;

#line 44
	D2ASSERT(*pnCount < MAX_CHOOSE_LIST);
	ptNode = &ptChooseList[*pnCount];
	nNext = *pnCount + 1;
	ptNode->ptStat = ptStat;
	ptNode->nIndex = nIndex;
	*pnCount = nNext;
}

static inline ITEMCHOOSENODE *ITEMSChooseListAt(ITEMCHOOSENODE *ptChooseList, int nCount, int nFindIndex)
{
#line 56
	D2ASSERT(nFindIndex < nCount);
	return &ptChooseList[nFindIndex];
}

int __stdcall ITEMSChooseMagicAffix(HUNIT hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nAutoGroup)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	ITEMCHOOSENODE *ptNode;
	MAGICITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	PTMAGICAFFIXTXT ptModData;
	PTMAGICAFFIXTXT ptMod;
	PTITEMSTXT ptStats;
	int nBase, nNum, nCount, nLevel, nTypeLevel, nMagicLevel, nTotal, nIndex, nForced, nRoll, i;
	WORD wVersion;
	BOOL fFound;

	ptItemModsDataTblDesc = ItemTblsGetMagicAffixDesc();
#line 94
	D2ASSERT(ptItemModsDataTblDesc);
	if (nAutoGroup)
	{
		ptModData = ptItemModsDataTblDesc->ptAutoMagic;
		nNum = &ptItemModsDataTblDesc->ptItemMods[ptItemModsDataTblDesc->nSize] - ptModData;
	}
	else if (fPrefix)
	{
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
		nNum = ptItemModsDataTblDesc->ptAutoMagic - ptModData;
	}
	else
	{
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
		nNum = ptItemModsDataTblDesc->ptPrefixes - ptModData;
	}
#line 109
	D2ASSERT(ptModData);
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	nIndex = -1;
	nCount = 0;
	nRoll = ITEMSRandom(ITEMSGetItemSeed(hItem), 2);
	wVersion = ITEMSDataGetVersion(hItem);
	nTotal = 0;
	nTypeLevel = ITEMSGetTypeLevel(hItem);
	if (nRoll || fForce)
	{
		nMagicLevel = 0;
		nLevel = ITEMSGetLevelId(hItem);
		if (wVersion >= 1)
		{
			ptStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 131
			D2ASSERT(ptStats);
			nLevel = max(nLevel, nTypeLevel);
			nMagicLevel = ptStats->magic_lvl;
			if (nMagicLevel)
				nLevel += nMagicLevel;
			else
				nLevel += max(0, nTypeLevel - 45) - nTypeLevel / 2;
		}
		else
			nLevel += 2;
		nLevel = ITEMSMagicMin(ITEMSMagicMax(nLevel, 1), 99);
		for (i = 0; i < nNum; i++)
		{
			ptMod = &ptModData[i];
			if (fSpawnable && !ptMod->spawnable)
				continue;
			if (ptMod->version > wVersion)
				continue;
			if (ptMod->level > nLevel)
				continue;
			if (ptMod->maxlevel && ptMod->maxlevel < nLevel)
				continue;
			if (!ptMod->rare && ITEMSDataGetModType(hItem) == 6)
				continue;
			if (!ITEMSModsTestMagicFits(hItem, ptMod))
				continue;
			if (nAutoGroup && nAutoGroup != ptMod->group)
				continue;
			if (wVersion >= 1 && !ptMod->frequency)
				continue;
			if (ptMod->classspecific != 255 && ITEMSGetClassSpecific(hItem) != NUM_PLAYERCLASS && ptMod->classspecific != ITEMSGetClassSpecific(hItem))
				continue;
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
			if (wVersion >= 1)
			{
				if (nMagicLevel)
					nTotal += ptMod->frequency * ptMod->level;
				else
					nTotal += ptMod->frequency;
			}
		}
		if (nCount <= 0)
			return -1;
		nRoll = ITEMSRandom(ITEMSGetItemSeed(hItem), (wVersion < 1 ? nCount - 1 : nTotal) + 1);
		ptChooseNode = NULL;
		for (i = 0; i < nCount; i++)
		{
			ptChooseNode = ITEMSChooseListAt(atChooseList, nCount, i);
			ptMod = (PTMAGICAFFIXTXT)ptChooseNode->ptStat;
			if (nMagicLevel)
				nRoll -= ptMod->frequency * ptMod->level;
			else
				nRoll -= ptMod->frequency;
			if (wVersion < 1)
				nRoll--;
			if (nRoll < 0)
				break;
		}
#line 251
		D2ASSERT(ptChooseNode);
		nIndex = ptChooseNode->nIndex;
		nForced = fPrefix ? ITEMSDataGetMagicPrefix(hItem) : ITEMSDataGetMagicSuffix(hItem);
		if (ITEMSTestFlag80000(hItem) && nForced != -1)
			nForced += nBase;
		if (nForced != -1)
		{
			fFound = FALSE;
			for (i = 0; i < nCount; i++)
			{
				ptNode = &atChooseList[i];
				if (ptNode->nIndex == nForced)
				{
					fFound = TRUE;
					ptChooseNode = ptNode;
					nIndex = ptChooseNode->nIndex;
					if (fPrefix)
						ITEMSDataSetMagicPrefix(hItem, nIndex);
					else
						ITEMSDataSetMagicSuffix(hItem, nIndex);
					break;
				}
			}
			if (!fFound)
				nIndex = -1;
		}
		if (fApply)
			ITEMSModsApply(0, NULL, hItem, ptChooseNode->ptStat, 0, 0);
	}
	return nIndex;
}

int __stdcall ITEMSChooseRareAffix(HUNIT hItem, BOOL fPrefix)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	PTRAREAFFIXTXT ptModData;
	PTRAREAFFIXTXT ptMod;
	int nBase, nNum, nCount, i;

	ptItemModsDataTblDesc = ItemTblsGetRareAffixDesc();
#line 299
	D2ASSERT(ptItemModsDataTblDesc);
	if (fPrefix)
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
	else
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
#line 301
	D2ASSERT(ptModData);
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	if (fPrefix)
		nNum = &ptItemModsDataTblDesc->ptItemMods[ptItemModsDataTblDesc->nSize] - ptItemModsDataTblDesc->ptPrefixes;
	else
		nNum = ptItemModsDataTblDesc->ptPrefixes - ptItemModsDataTblDesc->ptSuffixes;
	nCount = 0;
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptModData[i];
#line 316
		D2ASSERT(ptMod);
		if (ITEMSModsTestRareFits(hItem, ptMod))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (!nCount)
		return -1;
	{
		D2SEED *ptSeed = ITEMSGetItemSeed(hItem);
		int nFindIndex = SeedRand(ptSeed, nCount);

		ptChooseNode = ITEMSChooseListAt(atChooseList, nCount, nFindIndex);
	}
#line 328
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

BOOL __stdcall ITEMSMakeRare(HUNIT hItem, int nLevel)
{
	D2SEED *ptSeed;
	DWORD dwSide;
	DWORD nMods;
	int nPrefix, nSuffix, nPrefixes, nSuffixes, nMod, nOld, j;

	nPrefix = ITEMSChooseRareAffix(hItem, TRUE);
	nSuffix = ITEMSChooseRareAffix(hItem, FALSE);
	if (nPrefix == -1 || nSuffix == -1)
		return FALSE;
	ITEMSDataSetRarePrefix(hItem, nPrefix);
	ITEMSDataSetRareSuffix(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = ITEMSGetItemSeed(hItem);
	if (ITEMSIsA(hItem, 58))
		nMods = SeedRand(ptSeed, 1) + 3;
	else
		nMods = SeedRand(ptSeed, 3) + 4;
	for (; nMods > 0; nMods--)
	{
		dwSide = SeedNext(ptSeed) & 1;
		if (nPrefixes != 3 && (nSuffixes == 3 || !dwSide))
		{
			int nTries, j;
			BOOL fSame;

			nTries = 0;
			while (TRUE)
			{
				fSame = FALSE;
				nMod = ITEMSChooseMagicAffix(hItem, TRUE, TRUE, FALSE, TRUE, 0);
				if (nMod < 0)
					break;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicPrefixAt(hItem, j);
					if (nOld != -1)
					{
						PTMAGICAFFIXTXT ptOld, ptNew;

						ptOld = ItemTblsGetMagicAffix(nOld);
						ptNew = ItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicPrefixAt(hItem, -1, nPrefixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicPrefixAt(hItem, nMod, nPrefixes);
					nPrefixes++;
					break;
				}
			}
		}
		else
		{
			int nTries, j;
			BOOL fSame;

			nTries = 0;
			while (TRUE)
			{
				fSame = FALSE;
				nMod = ITEMSChooseMagicAffix(hItem, TRUE, TRUE, FALSE, FALSE, 0);
				if (nMod < 0)
					break;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
					if (nOld != -1)
					{
						PTMAGICAFFIXTXT ptOld, ptNew;

						ptOld = ItemTblsGetMagicAffix(nOld);
						ptNew = ItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicSuffixAt(hItem, -1, nSuffixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicSuffixAt(hItem, nMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	if (!nPrefixes && !nSuffixes)
		return FALSE;
	if (ITEMSTestFlag80000(hItem))
		ITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < 3; j++)
	{
		nOld = ITEMSDataGetMagicPrefixAt(hItem, j);
		if (nOld != -1)
		{
			PTMAGICAFFIXTXT ptOld;

			ptOld = ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
		nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
		if (nOld != -1)
		{
			PTMAGICAFFIXTXT ptOld;

			ptOld = ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
	}
	ITEMSAddRandomSkillStatsByType(hItem, nLevel);
	return TRUE;
}

BOOL __stdcall ITEMSMakeCrafted(HUNIT hItem, int nLevel)
{
	D2SEED *ptSeed;
	DWORD dwSide;
	DWORD nMods;
	int nPrefix, nSuffix, nPrefixes, nSuffixes, nMod, nOld, j;
	int nMin;

	nPrefix = ITEMSChooseRareAffix(hItem, TRUE);
	nSuffix = ITEMSChooseRareAffix(hItem, FALSE);
	if (nPrefix == -1 || nSuffix == -1)
		return FALSE;
	ITEMSDataSetRarePrefix(hItem, nPrefix);
	ITEMSDataSetRareSuffix(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = ITEMSGetItemSeed(hItem);
	nMin = 1;
	if (nLevel > 30)
		nMin = 2;
	if (nLevel > 60)
		nMin = 3;
	if (nLevel > 90)
		nMin = 4;
	nMods = SeedRand(ptSeed, 5);
	nMods = max(nMin, (int)nMods);
	for (; nMods > 0; nMods--)
	{
		dwSide = SeedNext(ptSeed) & 1;
		if (nPrefixes != 3 && (nSuffixes == 3 || !dwSide))
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ITEMSChooseMagicAffix(hItem, TRUE, TRUE, FALSE, TRUE, 0);
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicPrefixAt(hItem, j);
					if (nOld != -1)
					{
						PTMAGICAFFIXTXT ptOld, ptNew;

						ptOld = ItemTblsGetMagicAffix(nOld);
						ptNew = ItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicPrefixAt(hItem, -1, nPrefixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicPrefixAt(hItem, nMod, nPrefixes);
					nPrefixes++;
					break;
				}
			}
		}
		else
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ITEMSChooseMagicAffix(hItem, TRUE, TRUE, FALSE, FALSE, 0);
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
					if (nOld != -1)
					{
						PTMAGICAFFIXTXT ptOld, ptNew;

						ptOld = ItemTblsGetMagicAffix(nOld);
						ptNew = ItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicSuffixAt(hItem, -1, nSuffixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicSuffixAt(hItem, nMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	if (ITEMSTestFlag80000(hItem))
		ITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < 3; j++)
	{
		nOld = ITEMSDataGetMagicPrefixAt(hItem, j);
		if (nOld != -1)
		{
			PTMAGICAFFIXTXT ptOld;

			ptOld = ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
		nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
		if (nOld != -1)
		{
			PTMAGICAFFIXTXT ptOld;

			ptOld = ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
	}
	ITEMSAddRandomSkillStatsByType(hItem, nLevel);
	return TRUE;
}

int __stdcall ITEMSFindBook(HUNIT hItem, BOOL fScroll)
{
	PTITEMSTXT ptItemStats;
	BOOKITEMMODSDATATBLDESC *ptBookModsDataTblDesc;
	PTBOOKSTXT ptBookMods;
	PTBOOKSTXT ptMod;
	int nIndex;
	int i;

	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 651
	D2ASSERT(ptItemStats);
	ptBookModsDataTblDesc = ItemTblsGetBookDesc();
#line 653
	D2ASSERT(ptBookModsDataTblDesc);
	ptBookMods = ptBookModsDataTblDesc->ptItemMods;
	nIndex = -1;
#line 656
	D2ASSERT(ptBookMods);
	for (i = 0, ptMod = ptBookMods; i < ptBookModsDataTblDesc->nSize; i++, ptMod++)
	{
#line 659
		D2ASSERT(ptMod);
		if (fScroll)
		{
			if (ptItemStats->code == ptMod->scrollspellcode)
			{
				nIndex = i;
				break;
			}
		}
		else
		{
			if (ptItemStats->code == ptMod->bookspellcode)
			{
				nIndex = i;
				break;
			}
		}
	}
	if (nIndex < 0)
		nIndex = ptBookModsDataTblDesc->nSize;
	return nIndex;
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
#line 725
	D2ASSERT(ptSetItemInfo);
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
	dwSetId = ITEMSDataGetUniqueOrSetRow(hItem);
	if (!ItemTblsGetSetItem(dwSetId))
		return FALSE;
	nFree = -1;
	for (i = 0; i < 6; i++)
	{
		nUnitState = sgcanSetUnitStates[i];
#line 796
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

BOOL __stdcall ITEMSUpdateSet(HUNIT hUnit, HUNIT hItem, int nMode)
{
#line 858
	D2ASSERT(hUnit);
#line 859
	D2ASSERT(hItem);
	if (ITEMSUpdateSetLists(hItem, ITEMSGetWornSetItems(hUnit, hItem)))
		StatsUnitRebuildExport(hUnit, hItem);
	return ITEMSUpdateSetBonuses(hUnit, hItem, nMode) != 0;
}

struct SETCHOICE
{
	int nSet;
	int nItem;
	int nRarity;
};
typedef struct SETCHOICE SETCHOICE;

static BOOL ITEMSMakeSetByRarity(HUNIT hItem, DWORD dwFlags)
{
	SETCHOICE atChoices[MAX_SET_CHOICES];
	SETITEMMODSDATATBLDESC *ptDataTblDesc;
	PTITEMSTXT ptItemStats;
	PTSETITEMSTXT ptSetMods;
	DWORD dwCode;
	int nLevel, nTotal, nCount, nRoll, i, j;
	WORD wVersion;

	nCount = 0;
	nTotal = 0;
	wVersion = ITEMSDataGetVersion(hItem);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 911
	D2ASSERT(ptItemStats);
	dwCode = ptItemStats->code;
	nLevel = ITEMSGetLevelId(hItem);
	ptDataTblDesc = ItemTblsGetSetItemDesc();
#line 916
	D2ASSERT(ptDataTblDesc);
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		ptSetMods = ItemTblsGetSetItem(i);
		if (ptSetMods->version > wVersion || ptSetMods->level > nLevel)
			continue;
		if (i == 29 && !(dwFlags & 1))
			continue;
		for (j = 0; j < 6; j++)
		{
			if (dwCode == ptSetMods->items[j].item)
			{
				atChoices[nCount].nSet = i;
				atChoices[nCount].nItem = j;
				atChoices[nCount].nRarity = ptSetMods->items[j].rarity;
				if (!atChoices[nCount].nRarity)
					atChoices[nCount].nRarity = 1;
				nTotal += atChoices[nCount].nRarity;
				nCount++;
			}
		}
	}
	if (!nTotal)
		return FALSE;
	nRoll = ITEMSRandom(ITEMSGetItemSeed(hItem), nTotal);
	for (i = 0; i < nCount; i++)
	{
		if (nRoll < atChoices[i].nRarity)
			break;
		nRoll -= atChoices[i].nRarity;
	}
	if (i >= nCount)
		return FALSE;
	ITEMSDataSetUniqueOrSetRow(hItem, atChoices[i].nSet);
	ITEMSDataSetFlags(hItem, 16, 0);
	ptSetMods = ItemTblsGetSetItem(atChoices[i].nSet);
	ITEMSModsApply(4, NULL, hItem, ptSetMods, atChoices[i].nItem, 0);
	return TRUE;
}

BOOL __stdcall ITEMSMakeSet(HUNIT hItem, DWORD dwFlags)
{
	SETITEMMODSDATATBLDESC *ptDataTblDesc;
	PTITEMSTXT ptItemStats;
	PTSETITEMSTXT ptSetMods;
	PTSETITEMINFO ptSetInfo;
	DWORD dwSeed, dwStart, j;
	int nDurability, nMaxDurability, nSets, nSet, nItem, nIndex, i;
	WORD wVersion;

	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeSetByRarity(hItem, dwFlags);
	ptDataTblDesc = ItemTblsGetSetItemDesc();
#line 987
	D2ASSERT(ptDataTblDesc);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 990
	D2ASSERT(ptItemStats);
	dwSeed = SeedGetLow(ITEMSGetItemSeed(hItem));
	wVersion = ITEMSDataGetVersion(hItem);
	nDurability = StatsUnitGetValue(hItem, 72);
	nMaxDurability = StatsUnitGetBaseValue(hItem, 73);
	StatsUnitSetValue(hItem, 72, min(nDurability * 2, 255));
	StatsUnitSetValue(hItem, 73, min(nMaxDurability * 2, 255));
	nItem = -1;
	nSet = -1;
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		ptSetMods = ItemTblsGetSetItem(i);
		if (ptSetMods->version >= 100)
			break;
	}
	nSets = i;
	dwStart = ITEMSRandom(ITEMSGetItemSeed(hItem), nSets);
	for (i = 0; i < nSets; i++)
	{
		nIndex = (i + dwStart) % nSets;
		ptSetMods = ItemTblsGetSetItem(nIndex);
		if (ptSetMods->version > wVersion)
			continue;
#line 1027
		D2ASSERT(ptSetMods);
		for (j = 0, ptSetInfo = ptSetMods->items; j < 6; j++, ptSetInfo++)
		{
#line 1031
			D2ASSERT(ptSetInfo);
			if (ptItemStats->code == ptSetInfo->item)
			{
				nItem = j;
				nSet = nIndex;
				break;
			}
		}
	}
	if (nItem != -1)
	{
		ITEMSDataSetUniqueOrSetRow(hItem, nSet);
		if (ITEMSTestFlag80000(hItem))
			ITEMSDataSetFlags(hItem, 16, 0);
		ptSetMods = ItemTblsGetSetItem(nSet);
		ITEMSModsApply(4, NULL, hItem, ptSetMods, nItem, 0);
		return TRUE;
	}
	SeedSet(ITEMSGetItemSeed(hItem), dwSeed);
	if (!ITEMSTestFlag80000(hItem))
#line 1054
		D2FATAL("This is bad! Very bad! Server determines modtype!");
	return FALSE;
}

static inline BOOL ITEMSAnyUntried(BYTE *abTried, int nCount)
{
	int j;

	for (j = 0; j < nCount; j++)
		if (!abTried[j])
			return TRUE;
	return FALSE;
}

BOOL __stdcall ITEMSMakeHiQuality(HUNIT hItem, int nLevel)
{
	HIQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	PTITEMSTXT ptItemStats;
	PTQUALITYITEMSTXT ptHiqualityMods;
	BYTE abTried[10];
	BYTE *pbTried;
	int nCount, nIndex;

	ptDataTblDesc = ItemTblsGetQualityItemDesc();
#line 1068
	D2ASSERT(ptDataTblDesc);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 1071
	D2ASSERT(ptItemStats);
	nCount = ptDataTblDesc->nSize;
	memset(abTried, 0, sizeof(abTried));
	if (ITEMSGetTypeThrowable(hItem) || ptItemStats->nodurability)
		nCount = 4;
	for (;;)
	{
		nIndex = ITEMSRandom(ITEMSGetItemSeed(hItem), nCount);
		pbTried = &abTried[nIndex];
		if (*pbTried)
			continue;
		ptHiqualityMods = ItemTblsGetQualityItem(nIndex);
#line 1089
		D2ASSERT(ptHiqualityMods);
		if (ITEMSModsTestQualityFits((DWORD)hItem, (struct ITEMMODSREC3 *)ptHiqualityMods))
			break;
		*pbTried = 1;
		if (!ITEMSAnyUntried(abTried, nCount))
		{
			if (!ITEMSTestFlag80000(hItem))
#line 1115
				D2FATAL("This is bad! Very bad! Server determines modtype!");
			return FALSE;
		}
	}
	ITEMSDataSetUniqueOrSetRow(hItem, nIndex);
	ITEMSModsApply(1, NULL, hItem, ptHiqualityMods, 0, 0);
	ITEMSAddRandomSkillStatsByType(hItem, nLevel);
	return TRUE;
}

extern int ITEMSPercent(int nValue, int nPercent, int nMin);   __inline int ITEMSPercent(int nValue, int nPercent, int nMin)
{
	nValue = nValue * nPercent / 100;
	if (nValue < nMin)
		nValue = nMin;
	return nValue;
}

BOOL __stdcall ITEMSMakeLowQuality(HUNIT hItem)
{
	LOWQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	PTITEMSTXT ptItemStats;
	DWORD dwMaxDurability, dwDurability;
	int nDefense;
	BOOL fResult;

	fResult = FALSE;
	ptDataTblDesc = ItemTblsGetLowQualityItemDesc();
#line 1130
	D2ASSERT(ptDataTblDesc);
	ITEMSDataSetUniqueOrSetRow(hItem, SeedRand(ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	if (ITEMSTestTypeHasDurability(hItem))
	{
		if (ITEMSTestFlag80000(hItem))
		{
			ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 1138
			D2ASSERT(ptItemStats);
			dwMaxDurability = ptItemStats->durability / 3;
			if (!dwMaxDurability)
				dwMaxDurability = 1;
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2) + dwMaxDurability / 2;
			if (dwDurability <= 0)
				dwDurability = 1;
			StatsUnitSetValue(hItem, 72, dwDurability);
			StatsUnitSetValue(hItem, 73, dwMaxDurability);
		}
		else
			SeedRand((struct D2SEED *)&hItem->tSeed, 100);
	}
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 1155
	D2ASSERT(ptItemStats);
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON_TYPE))
	{
		StatsUnitSetValue(hItem, 22, ITEMSPercent(StatsUnitGetBaseValue(hItem, 22), 75, 1));
		StatsUnitSetValue(hItem, 21, ITEMSPercent(StatsUnitGetBaseValue(hItem, 21), 75, 0));
		StatsUnitSetValue(hItem, 24, ITEMSPercent(StatsUnitGetBaseValue(hItem, 24), 75, 1));
		StatsUnitSetValue(hItem, 23, ITEMSPercent(StatsUnitGetBaseValue(hItem, 23), 75, 0));
		if (ITEMSGetTypeThrowable(hItem))
		{
			StatsUnitSetValue(hItem, 159, ITEMSPercent(StatsGetTotalValue(hItem, 159), 75, 0));
			StatsUnitSetValue(hItem, 160, ITEMSPercent(StatsGetTotalValue(hItem, 160), 75, 0));
		}
		fResult = TRUE;
	}
	else if (ITEMSIsA(hItem, 50))
	{
		nDefense = StatsUnitGetBaseValue(hItem, 31) * 75 / 100;
		if (nDefense <= 0)
			nDefense = 1;
		StatsUnitSetValue(hItem, 31, nDefense);
		fResult = TRUE;
	}
	if (ITEMSDataGetVersion(hItem) >= 1)
		ITEMSAddRandomSkillStatsByType(hItem, ITEMSGetLevelId(hItem));
	return fResult;
}
