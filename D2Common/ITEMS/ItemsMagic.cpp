#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Common\\ITEMS\\ItemsMagic.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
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

	ptItemModsDataTblDesc = ItemTblsGetMagicAffixDesc();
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
	ptCoinSeed = ITEMSGetItemSeed(hItem);
	nRoll = SeedRand(ptCoinSeed, 2);
	wVersion = ITEMSDataGetVersion(hItem);
	if (nRoll || fForce)
	{
		nLevel = ITEMSGetLevelId(hItem);
		for (i = 0; i < nNum; i++)
		{
			ptMod = &ptModData[i];
#line 108
			D2ASSERT(ptMod);
			if (ptMod->level <= nLevel + 2 && ptMod->spawnable && ITEMSModsTestMagicFits((DWORD)hItem, (struct ITEMMODSREC1 *)ptMod) && ptMod->version <= wVersion)
				ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
		}
		if (nCount <= 0)
			return -1;
		{
			D2SEED *ptSeed = ITEMSGetItemSeed(hItem);
			int nFindIndex = SeedRand(ptSeed, nCount);

			ptChooseNode = ITEMSChooseListAt(atChooseList, nCount, nFindIndex);
		}
#line 126
		D2ASSERT(ptChooseNode);
		nIndex = ptChooseNode->nIndex;
		if (fPrefix)
			nForced = ITEMSDataGetMagicPrefix(hItem);
		else
			nForced = ITEMSDataGetMagicSuffix(hItem);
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
#line 154
			D2ASSERT(fFound);
		}
		if (fApply)
			ITEMSModsApply(0, hItem, ptChooseNode->ptStat, 0, 0);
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
		if (ITEMSModsTestRareFits((DWORD)hItem, (struct ITEMMODSREC2 *)ptMod))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (!nCount)
		return -1;
	{
		D2SEED *ptSeed = ITEMSGetItemSeed(hItem);
		int nFindIndex = SeedRand(ptSeed, nCount);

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
	ITEMSDataSetRarePrefix(hItem, nPrefix);
	ITEMSDataSetRareSuffix(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = ITEMSGetItemSeed(hItem);
	for (nMods = SeedRand((struct D2SEED *)ptSeed, 3) + 4; nMods; nMods--)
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
				nMod = ITEMSChooseMagicAffix(hItem, TRUE, FALSE, FALSE);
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
			ITEMSModsApply(0, hItem, ptOld, 0, 0);
		}
		nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
		if (nOld != -1)
		{
			PTMAGICAFFIXTXT ptOld;

			ptOld = ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, hItem, ptOld, 0, 0);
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
#line 351
	D2ASSERT(ptItemStats);
	ptBookModsDataTblDesc = ItemTblsGetBookDesc();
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

	ptDataTblDesc = ItemTblsGetSetItemDesc();
#line 584
	D2ASSERT(ptDataTblDesc);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 587
	D2ASSERT(ptItemStats);
#line 589
	D2ASSERT(ptDataTblDesc->nSize <= NUM_ITEMSETS);
	dwSeed = SeedGetLow(ITEMSGetItemSeed(hItem));
	dwStart = ITEMSRandom(ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize);
	if (ITEMSTestFlag80000(hItem))
	{
		nDurability = StatsUnitGetValue(hItem, 72);
		nMaxDurability = StatsUnitGetBaseValue(hItem, 73);
		StatsUnitSetValue(hItem, 72, min(nDurability * 2, 255));
		StatsUnitSetValue(hItem, 73, min(nMaxDurability * 2, 255));
	}
	nItem = -1;
	nSet = -1;
	wVersion = ITEMSDataGetVersion(hItem);
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		nIndex = (i + dwStart) % ptDataTblDesc->nSize;
		ptSetMods = ItemTblsGetSetItem(nIndex);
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
		ITEMSDataSetUniqueOrSetRow(hItem, nSet);
		if (ITEMSTestFlag80000(hItem))
			ITEMSDataSetFlags(hItem, 16, 0);
		ptSetMods = ItemTblsGetSetItem(nSet);
		ITEMSModsApply(4, hItem, ptSetMods, nItem, 0);
		return TRUE;
	}
	SeedSet(ITEMSGetItemSeed(hItem), dwSeed);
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

	ptDataTblDesc = ItemTblsGetQualityItemDesc();
#line 660
	D2ASSERT(ptDataTblDesc);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 663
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
#line 681
		D2ASSERT(ptHiqualityMods);
		if (ITEMSModsTestQualityFits((DWORD)hItem, (struct ITEMMODSREC3 *)ptHiqualityMods))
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
	ITEMSDataSetUniqueOrSetRow(hItem, nIndex);
	ITEMSModsApply(1, hItem, ptHiqualityMods, 0, 0);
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
	DWORD hList;
	DWORD dwMaxDurability, dwDurability;
	int nDefense;
	BOOL fResult;

	fResult = FALSE;
	ptDataTblDesc = ItemTblsGetLowQualityItemDesc();
#line 722
	D2ASSERT(ptDataTblDesc);
	ITEMSDataSetUniqueOrSetRow(hItem, SeedRand(ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	if (ITEMSTestTypeHasDurability(hItem))
	{
		if (ITEMSTestFlag80000(hItem))
		{
			ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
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
			StatsUnitSetValue(hItem, 72, dwDurability);
			StatsUnitSetValue(hItem, 73, dwMaxDurability);
		}
		else
			SeedRand((struct D2SEED *)&hItem->tSeed, 100);
	}
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 747
	D2ASSERT(ptItemStats);
	hList = (DWORD)StatsFindListByMask(hItem, 64);
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON_TYPE))
	{
		StatsUnitSetValue(hItem, 22, ITEMSPercent(StatsUnitGetBaseValue(hItem, 22), 75, 1));
		StatsUnitSetValue(hItem, 21, ITEMSPercent(StatsUnitGetBaseValue(hItem, 21), 75, 0));
		if (ITEMSGetTypeThrowable(hItem))
		{
			StatsListSetValueB((PTSTATLIST)hList, 159, ITEMSPercent(StatsGetTotalValue(hItem, 159), 75, 0));
			StatsListSetValueB((PTSTATLIST)hList, 160, ITEMSPercent(StatsGetTotalValue(hItem, 160), 75, 0));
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
	return fResult;
}
