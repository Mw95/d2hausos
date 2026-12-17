#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Common\\ITEMS\\ItemsMagic.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"

#define MAX_CHOOSE_LIST		512
#define NUM_ITEMSETS		18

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
struct SETITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTSETITEMSTXT	ptItemMods;
};
typedef struct SETITEMMODSDATATBLDESC SETITEMMODSDATATBLDESC;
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

#line 43
	D2ASSERT(*pnCount < MAX_CHOOSE_LIST);
	ptNode = &ptChooseList[*pnCount];
	nNext = *pnCount + 1;
	ptNode->ptStat = ptStat;
	ptNode->nIndex = nIndex;
	*pnCount = nNext;
}

static inline ITEMCHOOSENODE *ITEMSChooseListAt(ITEMCHOOSENODE *ptChooseList, int nCount, int nFindIndex)
{
#line 55
	D2ASSERT(nFindIndex < nCount);
	return &ptChooseList[nFindIndex];
}

int __stdcall ITEMSChooseMagicAffix(HUNIT hItem, BOOL fForce, BOOL fApply, BOOL fPrefix)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	ITEMCHOOSENODE *ptNode;
	MAGICITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	PTMAGICAFFIXTXT ptModData;
	PTMAGICAFFIXTXT ptMod;
	int nBase, nNum, nCount, nLevel, nIndex, nForced, nRoll, i;
	WORD wVersion;
	BOOL fFound;
	D2SEED *ptCoinSeed;

	ptItemModsDataTblDesc = (MAGICITEMMODSDATATBLDESC *)D2CommonItemTblsGetMagicAffixDesc();
#line 87
	D2ASSERT(ptItemModsDataTblDesc);
	if (fPrefix)
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
	else
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
#line 89
	D2ASSERT(ptModData);
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	if (fPrefix)
		nNum = &ptItemModsDataTblDesc->ptItemMods[ptItemModsDataTblDesc->nSize] - ptItemModsDataTblDesc->ptPrefixes;
	else
		nNum = ptItemModsDataTblDesc->ptPrefixes - ptItemModsDataTblDesc->ptSuffixes;
	nIndex = -1;
	nCount = 0;
	ptCoinSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
	nRoll = D2CommonSeedRand(ptCoinSeed, 2);
	wVersion = ITEMSDataGetVersion(hItem);
	if (nRoll || fForce)
	{
		nLevel = D2CommonITEMSGetLevelId(hItem);
		for (i = 0; i < nNum; i++)
		{
			ptMod = &ptModData[i];
#line 108
			D2ASSERT(ptMod);
			if (ptMod->level <= nLevel + 2 && ptMod->spawnable && D2CommonITEMSModsTestMagicFits(hItem, ptMod) && ptMod->version <= wVersion)
				ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
		}
		if (nCount <= 0)
			return -1;
		{
			D2SEED *ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
			int nFindIndex = D2CommonSeedRand(ptSeed, nCount);

			ptChooseNode = ITEMSChooseListAt(atChooseList, nCount, nFindIndex);
		}
#line 126
		D2ASSERT(ptChooseNode);
		nIndex = ptChooseNode->nIndex;
		if (fPrefix)
			nForced = D2CommonITEMSDataGetMagicPrefix(hItem);
		else
			nForced = D2CommonITEMSDataGetMagicSuffix(hItem);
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
#line 154
			D2ASSERT(fFound);
		}
		if (fApply)
			D2CommonITEMSModsApply(0, hItem, ptChooseNode->ptStat, 0, 0);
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
#line 172
	D2ASSERT(ptItemModsDataTblDesc);
	if (fPrefix)
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
	else
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
#line 174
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
#line 189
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
#line 201
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

BOOL __stdcall ITEMSMakeRare(HUNIT hItem, int nLevel)
{
	void *ptSeed;
	DWORD dwSide;
	int nPrefix, nSuffix, nPrefixes, nSuffixes, nMods, nMod, nOld, j;

	nPrefix = ITEMSChooseRareAffix(hItem, TRUE);
	nSuffix = ITEMSChooseRareAffix(hItem, FALSE);
	if (nPrefix == -1 || nSuffix == -1)
		return FALSE;
	D2CommonITEMSDataSetRarePrefix(hItem, nPrefix);
	D2CommonITEMSDataSetRareSuffix(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = D2CommonITEMSGetItemSeed(hItem);
	for (nMods = D2CommonSeedRand(ptSeed, 3) + 4; nMods; nMods--)
	{
		dwSide = SeedNext((D2SEED *)ptSeed) & 1;
		if (nPrefixes != 3 && (nSuffixes == 3 || !dwSide))
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ITEMSChooseMagicAffix(hItem, TRUE, FALSE, TRUE);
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
				nMod = ITEMSChooseMagicAffix(hItem, TRUE, FALSE, FALSE);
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
			D2CommonITEMSModsApply(0, hItem, ptOld, 0, 0);
		}
		nOld = D2CommonITEMSDataGetMagicSuffixAt(hItem, j);
		if (nOld != -1)
		{
			PTMAGICAFFIXTXT ptOld;

			ptOld = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(nOld);
			D2CommonITEMSModsApply(0, hItem, ptOld, 0, 0);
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
#line 351
	D2ASSERT(ptItemStats);
	ptBookModsDataTblDesc = (BOOKITEMMODSDATATBLDESC *)D2CommonItemTblsGetBookDesc();
#line 353
	D2ASSERT(ptBookModsDataTblDesc);
	ptBookMods = ptBookModsDataTblDesc->ptItemMods;
	nIndex = -1;
#line 356
	D2ASSERT(ptBookMods);
	for (i = 0, ptMod = ptBookMods; i < ptBookModsDataTblDesc->nSize; i++, ptMod++)
	{
#line 359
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
	return nIndex;
}

BOOL __stdcall ITEMSMakeSet(HUNIT hItem)
{
	SETITEMMODSDATATBLDESC *ptDataTblDesc;
	PTITEMSTXT ptItemStats;
	PTSETITEMSTXT ptSetMods;
	PTSETITEMINFO ptSetInfo;
	DWORD dwSeed, dwStart, j;
	int nDurability, nMaxDurability, nSet, nItem, nIndex, i;
	WORD wVersion;

	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)D2CommonItemTblsGetSetItemDesc();
#line 584
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 587
	D2ASSERT(ptItemStats);
#line 589
	D2ASSERT(ptDataTblDesc->nSize <= NUM_ITEMSETS);
	dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(hItem));
	dwStart = ITEMSRandom(D2CommonITEMSGetItemSeed(hItem), ptDataTblDesc->nSize);
	if (ITEMSTestFlag80000(hItem))
	{
		nDurability = D2CommonStatsUnitGetValue(hItem, 72);
		nMaxDurability = D2CommonStatsUnitGetBaseValue(hItem, 73);
		D2CommonStatsUnitSetValue(hItem, 72, min(nDurability * 2, 255));
		D2CommonStatsUnitSetValue(hItem, 73, min(nMaxDurability * 2, 255));
	}
	nItem = -1;
	nSet = -1;
	wVersion = ITEMSDataGetVersion(hItem);
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		nIndex = (i + dwStart) % ptDataTblDesc->nSize;
		ptSetMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(nIndex);
		if (ptSetMods->version > wVersion)
			continue;
#line 619
		D2ASSERT(ptSetMods);
		for (j = 0, ptSetInfo = ptSetMods->items; j < 6; j++, ptSetInfo++)
		{
#line 623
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
		D2CommonITEMSModsApply(4, hItem, ptSetMods, nItem, 0);
		return TRUE;
	}
	D2CommonSeedSet(D2CommonITEMSGetItemSeed(hItem), dwSeed);
	if (!ITEMSTestFlag80000(hItem))
#line 646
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
#line 660
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 663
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
#line 681
		D2ASSERT(ptHiqualityMods);
		if (D2CommonITEMSModsTestQualityFits(hItem, ptHiqualityMods))
			break;
		*pbTried = 1;
		if (!ITEMSAnyUntried(abTried, nCount))
		{
			if (!ITEMSTestFlag80000(hItem))
#line 707
				D2FATAL("This is bad! Very bad! Server determines modtype!");
			return FALSE;
		}
	}
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, nIndex);
	D2CommonITEMSModsApply(1, hItem, ptHiqualityMods, 0, 0);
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
	DWORD hList;
	DWORD dwMaxDurability, dwDurability;
	int nDefense;
	BOOL fResult;

	fResult = FALSE;
	ptDataTblDesc = (LOWQUALITYITEMMODSDATATBLDESC *)D2CommonItemTblsGetLowQualityItemDesc();
#line 722
	D2ASSERT(ptDataTblDesc);
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	if (D2CommonITEMSTestTypeHasDurability(hItem))
	{
		if (ITEMSTestFlag80000(hItem))
		{
			ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 730
			D2ASSERT(ptItemStats);
			dwMaxDurability = ptItemStats->durability / 3;
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2);
			dwDurability += dwMaxDurability / 2;
			if (!dwMaxDurability)
			{
				dwMaxDurability = 1;
				dwDurability = dwMaxDurability;
			}
			D2CommonStatsUnitSetValue(hItem, 72, dwDurability);
			D2CommonStatsUnitSetValue(hItem, 73, dwMaxDurability);
		}
		else
			D2CommonSeedRand(&hItem->tSeed, 100);
	}
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 747
	D2ASSERT(ptItemStats);
	hList = D2CommonStatsFindListByMask(hItem, 64);
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON_TYPE))
	{
		D2CommonStatsUnitSetValue(hItem, 22, ITEMSPercent(D2CommonStatsUnitGetBaseValue(hItem, 22), 75, 1));
		D2CommonStatsUnitSetValue(hItem, 21, ITEMSPercent(D2CommonStatsUnitGetBaseValue(hItem, 21), 75, 0));
		if (D2CommonITEMSGetTypeThrowable(hItem))
		{
			D2CommonStatsListSetValueB(hList, 159, ITEMSPercent(D2CommonStatsGetTotalValue(hItem, 159), 75, 0));
			D2CommonStatsListSetValueB(hList, 160, ITEMSPercent(D2CommonStatsGetTotalValue(hItem, 160), 75, 0));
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
	return fResult;
}
