#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\ITEMS\\ItemsMagic.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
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
DWORD __fastcall SeedNext(D2SEED *ptSeed);
void __stdcall ITEMSModsApply(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, DWORD nIndex, BOOL fRemove);
BOOL __stdcall ITEMSModsTestMagicFits(HUNIT hItem, PTMAGICAFFIXTXT ptMod);
void __fastcall ITEMSModsApplySetBonuses(HUNIT hOwner, HUNIT hItem, DWORD nState);
int __stdcall ITEMSGetClassSpecific(HUNIT hItem);
int __stdcall ITEMSGetIndexInSet(HUNIT hItem);
PTSETITEMINFO __stdcall ITEMSGetSetItemInfo(HUNIT hItem);
DWORD __stdcall ITEMSGetSetCompletionRecord(HUNIT hOwner, HUNIT hItem, DWORD fWithItem);
BOOL __stdcall StatsChangeSetInactiveFlag(HUNIT hUnit, DWORD dwState, BOOL fSet);
void __stdcall StatsUnitRebuildExport(HUNIT hUnit, HUNIT hItem);
BYTE __stdcall ITEMSGetTypeLevel(HUNIT hItem);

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
		return D2CommonSeedRand(ptSeed, dwMax);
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

	ptItemModsDataTblDesc = (MAGICITEMMODSDATATBLDESC *)D2CommonItemTblsGetMagicAffixDesc();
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
	nRoll = ITEMSRandom(D2CommonITEMSGetItemSeed(hItem), 2);
	wVersion = ITEMSDataGetVersion(hItem);
	nTotal = 0;
	nTypeLevel = ITEMSGetTypeLevel(hItem);
	if (nRoll || fForce)
	{
		nMagicLevel = 0;
		nLevel = D2CommonITEMSGetLevelId(hItem);
		if (wVersion >= 1)
		{
			ptStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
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
		nRoll = ITEMSRandom(D2CommonITEMSGetItemSeed(hItem), (wVersion < 1 ? nCount - 1 : nTotal) + 1);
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
		nForced = fPrefix ? D2CommonITEMSDataGetMagicPrefix(hItem) : D2CommonITEMSDataGetMagicSuffix(hItem);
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
						D2CommonITEMSDataSetMagicPrefix(hItem, nIndex);
					else
						D2CommonITEMSDataSetMagicSuffix(hItem, nIndex);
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

	ptItemModsDataTblDesc = (RAREITEMMODSDATATBLDESC *)D2CommonItemTblsGetRareAffixDesc();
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
		if (D2CommonITEMSModsTestRareFits(hItem, ptMod))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (!nCount)
		return -1;
	{
		D2SEED *ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
		int nFindIndex = D2CommonSeedRand(ptSeed, nCount);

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
	D2CommonITEMSDataSetRarePrefix(hItem, nPrefix);
	D2CommonITEMSDataSetRareSuffix(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
	if (ITEMSIsA(hItem, 58))
		nMods = D2CommonSeedRand(ptSeed, 1) + 3;
	else
		nMods = D2CommonSeedRand(ptSeed, 3) + 4;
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
					nOld = D2CommonITEMSDataGetMagicPrefixAt(hItem, j);
					if (nOld != -1)
					{
						PTMAGICAFFIXTXT ptOld, ptNew;

						ptOld = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nOld);
						ptNew = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						D2CommonITEMSDataSetMagicPrefixAt(hItem, -1, nPrefixes);
						break;
					}
				}
				else
				{
					D2CommonITEMSDataSetMagicPrefixAt(hItem, nMod, nPrefixes);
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
					nOld = D2CommonITEMSDataGetMagicSuffixAt(hItem, j);
					if (nOld != -1)
					{
						PTMAGICAFFIXTXT ptOld, ptNew;

						ptOld = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nOld);
						ptNew = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						D2CommonITEMSDataSetMagicSuffixAt(hItem, -1, nSuffixes);
						break;
					}
				}
				else
				{
					D2CommonITEMSDataSetMagicSuffixAt(hItem, nMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	if (!nPrefixes && !nSuffixes)
		return FALSE;
	if (ITEMSTestFlag80000(hItem))
		D2CommonITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < 3; j++)
	{
		nOld = D2CommonITEMSDataGetMagicPrefixAt(hItem, j);
		if (nOld != -1)
		{
			PTMAGICAFFIXTXT ptOld;

			ptOld = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
		nOld = D2CommonITEMSDataGetMagicSuffixAt(hItem, j);
		if (nOld != -1)
		{
			PTMAGICAFFIXTXT ptOld;

			ptOld = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
	}
	D2CommonITEMSAddRandomSkillStatsByType(hItem, nLevel);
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
	D2CommonITEMSDataSetRarePrefix(hItem, nPrefix);
	D2CommonITEMSDataSetRareSuffix(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
	nMin = 1;
	if (nLevel > 30)
		nMin = 2;
	if (nLevel > 60)
		nMin = 3;
	if (nLevel > 90)
		nMin = 4;
	nMods = D2CommonSeedRand(ptSeed, 5);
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
					nOld = D2CommonITEMSDataGetMagicPrefixAt(hItem, j);
					if (nOld != -1)
					{
						PTMAGICAFFIXTXT ptOld, ptNew;

						ptOld = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nOld);
						ptNew = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						D2CommonITEMSDataSetMagicPrefixAt(hItem, -1, nPrefixes);
						break;
					}
				}
				else
				{
					D2CommonITEMSDataSetMagicPrefixAt(hItem, nMod, nPrefixes);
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
					nOld = D2CommonITEMSDataGetMagicSuffixAt(hItem, j);
					if (nOld != -1)
					{
						PTMAGICAFFIXTXT ptOld, ptNew;

						ptOld = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nOld);
						ptNew = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						D2CommonITEMSDataSetMagicSuffixAt(hItem, -1, nSuffixes);
						break;
					}
				}
				else
				{
					D2CommonITEMSDataSetMagicSuffixAt(hItem, nMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	if (ITEMSTestFlag80000(hItem))
		D2CommonITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < 3; j++)
	{
		nOld = D2CommonITEMSDataGetMagicPrefixAt(hItem, j);
		if (nOld != -1)
		{
			PTMAGICAFFIXTXT ptOld;

			ptOld = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
		nOld = D2CommonITEMSDataGetMagicSuffixAt(hItem, j);
		if (nOld != -1)
		{
			PTMAGICAFFIXTXT ptOld;

			ptOld = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
	}
	D2CommonITEMSAddRandomSkillStatsByType(hItem, nLevel);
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

	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 651
	D2ASSERT(ptItemStats);
	ptBookModsDataTblDesc = (BOOKITEMMODSDATATBLDESC *)D2CommonItemTblsGetBookDesc();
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

	if (D2CommonITEMSDataGetModType(hItem) != 5)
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
	dwSetId = D2CommonITEMSDataGetUniqueOrSetRow(hItem);
	if (!D2CommonItemTblsGetSetItem(dwSetId))
		return FALSE;
	nFree = -1;
	for (i = 0; i < 6; i++)
	{
		nUnitState = sgcanSetUnitStates[i];
#line 796
		D2ASSERT(nUnitState);
		ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, nUnitState);
		if (ptList)
		{
			if (dwSetId == D2CommonStatsListGetValueB(ptList, 71))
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
		ptList = (PTSTATLIST)D2CommonStatsAllocList(hUnit->dwMemPool, 0, 0, hItem->eType, hItem->dwId);
		D2CommonStatsUnitLinkList(hUnit, ptList);
		D2CommonStatsSetListState(ptList, nUnitState);
	}
	else if (nMode == 0)
		D2CommonStatsListReset(ptList);
	switch (nMode)
	{
	case 1:
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
		break;
	case 0:
		D2CommonStatsListAddValue(ptList, 71, dwSetId);
		ITEMSModsApplySetBonuses(hUnit, hItem, nUnitState);
		break;
	}
	return TRUE;
}

static DWORD ITEMSGetWornSetItems(HUNIT hUnit, HUNIT hItem)
{
	DWORD dwNode;

	dwNode = (DWORD)D2CommonINVENTORYListFindNode(hUnit->ptInventory, hItem);
	if (!dwNode)
		return 0;
	if (D2CommonINVENTORYNodeGetCategory(dwNode) != 3)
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
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 911
	D2ASSERT(ptItemStats);
	dwCode = ptItemStats->code;
	nLevel = D2CommonITEMSGetLevelId(hItem);
	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)D2CommonItemTblsGetSetItemDesc();
#line 916
	D2ASSERT(ptDataTblDesc);
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		ptSetMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(i);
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
	nRoll = ITEMSRandom(D2CommonITEMSGetItemSeed(hItem), nTotal);
	for (i = 0; i < nCount; i++)
	{
		if (nRoll < atChoices[i].nRarity)
			break;
		nRoll -= atChoices[i].nRarity;
	}
	if (i >= nCount)
		return FALSE;
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, atChoices[i].nSet);
	D2CommonITEMSDataSetFlags(hItem, 16, 0);
	ptSetMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(atChoices[i].nSet);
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
	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)D2CommonItemTblsGetSetItemDesc();
#line 987
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 990
	D2ASSERT(ptItemStats);
	dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(hItem));
	wVersion = ITEMSDataGetVersion(hItem);
	nDurability = D2CommonStatsUnitGetValue(hItem, 72);
	nMaxDurability = D2CommonStatsUnitGetBaseValue(hItem, 73);
	D2CommonStatsUnitSetValue(hItem, 72, min(nDurability * 2, 255));
	D2CommonStatsUnitSetValue(hItem, 73, min(nMaxDurability * 2, 255));
	nItem = -1;
	nSet = -1;
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		ptSetMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(i);
		if (ptSetMods->version >= 100)
			break;
	}
	nSets = i;
	dwStart = ITEMSRandom(D2CommonITEMSGetItemSeed(hItem), nSets);
	for (i = 0; i < nSets; i++)
	{
		nIndex = (i + dwStart) % nSets;
		ptSetMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(nIndex);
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
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, nSet);
		if (ITEMSTestFlag80000(hItem))
			D2CommonITEMSDataSetFlags(hItem, 16, 0);
		ptSetMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(nSet);
		ITEMSModsApply(4, NULL, hItem, ptSetMods, nItem, 0);
		return TRUE;
	}
	D2CommonSeedSet(D2CommonITEMSGetItemSeed(hItem), dwSeed);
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

	ptDataTblDesc = (HIQUALITYITEMMODSDATATBLDESC *)D2CommonItemTblsGetQualityItemDesc();
#line 1068
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1071
	D2ASSERT(ptItemStats);
	nCount = ptDataTblDesc->nSize;
	memset(abTried, 0, sizeof(abTried));
	if (D2CommonITEMSGetTypeThrowable(hItem) || ptItemStats->nodurability)
		nCount = 4;
	for (;;)
	{
		nIndex = ITEMSRandom(D2CommonITEMSGetItemSeed(hItem), nCount);
		pbTried = &abTried[nIndex];
		if (*pbTried)
			continue;
		ptHiqualityMods = (PTQUALITYITEMSTXT)D2CommonItemTblsGetQualityItem(nIndex);
#line 1089
		D2ASSERT(ptHiqualityMods);
		if (D2CommonITEMSModsTestQualityFits(hItem, ptHiqualityMods))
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
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, nIndex);
	ITEMSModsApply(1, NULL, hItem, ptHiqualityMods, 0, 0);
	D2CommonITEMSAddRandomSkillStatsByType(hItem, nLevel);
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
	ptDataTblDesc = (LOWQUALITYITEMMODSDATATBLDESC *)D2CommonItemTblsGetLowQualityItemDesc();
#line 1130
	D2ASSERT(ptDataTblDesc);
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	if (D2CommonITEMSTestTypeHasDurability(hItem))
	{
		if (ITEMSTestFlag80000(hItem))
		{
			ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1138
			D2ASSERT(ptItemStats);
			dwMaxDurability = ptItemStats->durability / 3;
			if (!dwMaxDurability)
				dwMaxDurability = 1;
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2) + dwMaxDurability / 2;
			if (dwDurability <= 0)
				dwDurability = 1;
			D2CommonStatsUnitSetValue(hItem, 72, dwDurability);
			D2CommonStatsUnitSetValue(hItem, 73, dwMaxDurability);
		}
		else
			D2CommonSeedRand(&hItem->tSeed, 100);
	}
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1155
	D2ASSERT(ptItemStats);
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON_TYPE))
	{
		D2CommonStatsUnitSetValue(hItem, 22, ITEMSPercent(D2CommonStatsUnitGetBaseValue(hItem, 22), 75, 1));
		D2CommonStatsUnitSetValue(hItem, 21, ITEMSPercent(D2CommonStatsUnitGetBaseValue(hItem, 21), 75, 0));
		D2CommonStatsUnitSetValue(hItem, 24, ITEMSPercent(D2CommonStatsUnitGetBaseValue(hItem, 24), 75, 1));
		D2CommonStatsUnitSetValue(hItem, 23, ITEMSPercent(D2CommonStatsUnitGetBaseValue(hItem, 23), 75, 0));
		if (D2CommonITEMSGetTypeThrowable(hItem))
		{
			D2CommonStatsUnitSetValue(hItem, 159, ITEMSPercent(D2CommonStatsGetTotalValue(hItem, 159), 75, 0));
			D2CommonStatsUnitSetValue(hItem, 160, ITEMSPercent(D2CommonStatsGetTotalValue(hItem, 160), 75, 0));
		}
		fResult = TRUE;
	}
	else if (ITEMSIsA(hItem, 50))
	{
		nDefense = D2CommonStatsUnitGetBaseValue(hItem, 31) * 75 / 100;
		if (nDefense <= 0)
			nDefense = 1;
		D2CommonStatsUnitSetValue(hItem, 31, nDefense);
		fResult = TRUE;
	}
	if (ITEMSDataGetVersion(hItem) >= 1)
		D2CommonITEMSAddRandomSkillStatsByType(hItem, D2CommonITEMSGetLevelId(hItem));
	return fResult;
}
