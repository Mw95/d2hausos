/* The statement logic of the functions that add skill stats and choose affixes, ITEMSMakeRareClassic and the two set functions and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\ITEMS\\ItemsMagic.cpp"
#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "Items.h"
#include "MinMax.h"
#include "../UNIT/SUnit.h"

#define MAX_CHOOSE_LIST		512
#define MAX_SET_CHOICES		256
#define MAX_MODS			3

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};
typedef struct ITEMCHOOSENODE ITEMCHOOSENODE;

struct SETCHOICE
{
 	int			nIndex;
 	int			nRarity;
};
typedef struct SETCHOICE SETCHOICE;

static __inline void ITEMSMagicListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
	ITEMCHOOSENODE *ptNode;
	int nNext;

	if (*pnCount < MAX_CHOOSE_LIST - 1)
	{
		ptNode = &ptChooseList[*pnCount];
		nNext = *pnCount + 1;
		ptNode->ptStat = ptStat;
		ptNode->nIndex = nIndex;
		*pnCount = nNext;
	}
}

static __inline ITEMCHOOSENODE *ITEMSMagicListAt(ITEMCHOOSENODE *ptChooseList, int nCount, int nFindIndex)
{
	if (nFindIndex < nCount)
		return &ptChooseList[nFindIndex];
	return NULL;
}

static void __fastcall ITEMSAddRandomSkillStatsClassic(UNIT *hItem, int nLevel, int nFirstSkill, int nSkills)
{
	int nCount;
	int nTier;
	int nSkillTier;
	int nFirst;
	int nSkill;
	int nSkillLevel;
	void *hList;
	int anUsed[3];
	int nRand;
	int i;

	anUsed[0] = -1;
	anUsed[1] = -1;
	anUsed[2] = -1;
	nRand = SeedRoll(ITEMSGetItemSeed(hItem), 100);
	if (nRand > 90)
		nCount = 3;
	else if (nRand > 70)
		nCount = 2;
	else if (nRand > 30)
		nCount = 1;
	else
		return;
	nTier = 1;
	if (nLevel > 24)
		nTier = 4;
	else if (nLevel > 18)
		nTier = 3;
	else if (nLevel > 11)
		nTier = 2;
	for (i = 0; i < nCount; i++)
	{
		nRand = SeedRoll(ITEMSGetItemSeed(hItem), 100);
		if (nRand > 80)
			nSkillTier = nTier + 1;
		else if (nRand > 30)
			nSkillTier = nTier;
		else if (nRand > 10)
			nSkillTier = nTier - 1;
		else
			nSkillTier = nTier - 2;
		if (nSkillTier < 1)
			nSkillTier = 1;
		nFirst = nFirstSkill + nSkillTier * 5 - 5;
		do
		{
			nRand = SeedRoll(ITEMSGetItemSeed(hItem), 5);
			nSkill = nFirst + nRand;
		}
		while (nSkill == SKILL_POISON_DAGGER || nSkill == anUsed[0] || nSkill == anUsed[1] || nSkill == anUsed[2]);
		anUsed[i] = nSkill;
		nSkillLevel = 1;
		nRand = SeedRoll(ITEMSGetItemSeed(hItem), 100);
		if (nRand >= 90)
			nSkillLevel = 3;
		else if (nRand >= 60)
			nSkillLevel = 2;
		hList = StatsGetListWithStateAndFlag(hItem, 0, 64);
		if (hList == NULL)
		{
			hList = StatsAllocList(UnitReadMemPool(hItem), 64, 0, 4, UnitGetId(hItem));
			StatsUnitLinkList(hItem, hList, TRUE);
		}
		if (hList != NULL)
			StatsListSetValueB(hList, STATS_ITEM_SINGLESKILL, nSkillLevel, nSkill);
	}
}

static void __fastcall ITEMSAddRandomSkillStatsEx(UNIT *hItem, int nLevel, int nFirstSkill, int nSkills, int nBonus);

void __fastcall ITEMSAddRandomSkillStats(UNIT *hItem, ITEMCREATE *ptCreate)
{
	int eClass;
	int nSkills;
	int nFirstSkill;
	int nLevel;

	eClass = ITEMSGetStaffMods(hItem);
	if (eClass < 0 || eClass >= 7)
		return;
	nSkills = SkillsGetCountByClass(eClass);
	if (nSkills <= 0)
		return;
	nFirstSkill = SkillsGetFirstByClass(eClass, 0);
	nLevel = ptCreate->nLevel;
	if (ITEMSDataGetVersion(hItem) == 0)
		ITEMSAddRandomSkillStatsClassic(hItem, nLevel, nFirstSkill, nSkills);
	else
		ITEMSAddRandomSkillStatsEx(hItem, nLevel, nFirstSkill, nSkills, (ptCreate->dwRollFlags & 32) ? ptCreate->nLevel : 0);
}

static void __fastcall ITEMSAddRandomSkillStatsEx(UNIT *hItem, int nLevel, int nFirstSkill, int nSkills, int nBonus)
{
	int nCount;
	int nTier;
	int nSkillTier;
	int nFirst;
	int nSkill;
	int nSkillLevel;
	int nTries;
	SKILLSTXT *ptSkill;
	void *hList;
	int anUsed[3];
	int nRand;
	int i;

	anUsed[0] = -1;
	anUsed[1] = -1;
	anUsed[2] = -1;
	nRand = SeedRoll(ITEMSGetItemSeed(hItem), 100);
	nRand += nBonus;
	if (nRand > 90)
	{
		nCount = 3;
	}
	else if (nRand > 70)
	{
		nCount = 2;
	}
	else if (nRand > 30 || nBonus)
	{
		nCount = 1;
	}
	else
	{
		return;
	}
	nTier = 1;
	if (nLevel > 36 && ITEMSDataGetVersion(hItem) >= 100)
	{
		nTier = 5;
	}
	else if (nLevel > 24)
	{
		nTier = 4;
	}
	else if (nLevel > 18)
	{
		nTier = 3;
	}
	else if (nLevel > 11)
	{
		nTier = 2;
	}
	for (i = 0; i < nCount; i++)
	{
		nRand = SeedRoll(ITEMSGetItemSeed(hItem), 100);
		if (nRand > 80)
		{
			nSkillTier = nTier + 1;
		}
		else if (nRand > 30)
		{
			nSkillTier = nTier;
		}
		else if (nRand > 10)
		{
			nSkillTier = nTier - 1;
		}
		else
		{
			nSkillTier = nTier - 2;
		}
		if (nSkillTier < 1)
		{
			nSkillTier = 1;
		}
		if (ITEMSDataGetModType(hItem) == 1 && nSkillTier >= 4)
		{
			nSkillTier = 4;
		}
		nFirst = nFirstSkill + nSkillTier * 5 - 5;
		nTries = 6;
		do
		{
			nRand = SeedRoll(ITEMSGetItemSeed(hItem), 5);
			nSkill = nRand + nFirst;
			ptSkill = SkillsGetRec(nSkill);
			if (ptSkill == NULL || ptSkill->itypea[0] <= 0 || ITEMSIsA(hItem, ptSkill->itypea[0]))
			{
				if (nSkill != anUsed[0] && nSkill != anUsed[1] && nSkill != anUsed[2])
				{
					anUsed[i] = nSkill;
					break;
				}
				nTries--;
			}
			else
				nTries--;
		}
		while (nTries > 0);
		nSkillLevel = 1;
		if (ITEMSDataGetVersion(hItem) < 100 || ITEMSDataGetModType(hItem) != 1)
		{
			nRand = SeedRoll(ITEMSGetItemSeed(hItem), 100);
			nRand += nBonus / 2;
			if (nRand >= 90)
			{
				nSkillLevel = 3;
			}
			else if (nRand >= 60)
			{
				nSkillLevel = 2;
			}
		}
		hList = StatsGetListWithStateAndFlag(hItem, 0, 64);
		if (hList == NULL)
		{
			hList = StatsAllocList(UnitReadMemPool(hItem), 64, 0, 4, UnitGetId(hItem));
			StatsUnitLinkList(hItem, hList, TRUE);
		}
		if (hList != NULL)
			StatsListSetValueB(hList, STATS_ITEM_SINGLESKILL, nSkillLevel, nSkill);
	}
}

WORD __fastcall ITEMSChooseMagicAffixClassic(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced);
WORD __fastcall ITEMSChooseMagicAffixEx(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced, int nAutoGroup);

WORD __fastcall ITEMSChooseNormalMagicAffix(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSChooseMagicAffixEx(hItem, fSpawnable, fForce, fApply, fPrefix, nForced, 0);
	return ITEMSChooseMagicAffixClassic(hItem, fSpawnable, fForce, fApply, fPrefix, nForced);
}

WORD __fastcall ITEMSChooseMagicAffixClassic(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	ITEMCHOOSENODE *ptNode;
	MAGICITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	MAGICAFFIXTXT *ptModData;
	MAGICAFFIXTXT *ptMod;
	int nBase, nNum, nCount, nLevel, nIndex, nRoll, i;
	WORD wVersion;
	BOOL fFound;

	ptItemModsDataTblDesc = ItemTblsGetMagicAffixDesc();
	if (ptItemModsDataTblDesc == NULL)
		return 0;
	if (fPrefix)
	{
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
		nNum = ptItemModsDataTblDesc->ptAutoMagic - ptModData;
	}
	else
	{
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
		nNum = ptItemModsDataTblDesc->ptPrefixes - ptModData;
	}
	if (ptModData == NULL)
		return 0;
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	nIndex = -1;
	nCount = 0;
	nRoll = SeedRoll(ITEMSGetItemSeed(hItem), 2);
	wVersion = ITEMSDataGetVersion(hItem);
	if (nRoll || fForce)
	{
		nLevel = D2Min(D2Max(ITEMSGetLevelId(hItem) + 2, 1), 99);
		for (i = 0; i < nNum; i++)
		{
			ptMod = &ptModData[i];
			if (fSpawnable && !ptMod->spawnable)
				continue;
			if (ptMod->version >= 100 && wVersion < 100)
				continue;
			if (ptMod->level > nLevel)
				continue;
			if (!ITEMSModsTestMagicFits(hItem, ptMod))
				continue;
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
		}
		if (nCount <= 0)
			return 0;
		{
			D2SEED *ptSeed = ITEMSGetItemSeed(hItem);
			int nFindIndex = SeedRoll(ptSeed, nCount);

			ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
		}
		if (ptChooseNode == NULL)
			return 0;
		nIndex = ptChooseNode->nIndex;
		if (nForced > 0)
			nForced += nBase;
		if (nForced > 0)
		{
			fFound = FALSE;
			for (i = 0; i < nCount; i++)
			{
				ptNode = &atChooseList[i];
				if (ptNode->nIndex == nForced - 1)
				{
					fFound = TRUE;
					ptChooseNode = ptNode;
					nIndex = ptChooseNode->nIndex;
					break;
				}
			}
			if (!fFound)
				nIndex = -1;
		}
		if (fApply)
			ITEMSModsApply(0, NULL, hItem, ptChooseNode->ptStat, 0, 0);
	}
	return nIndex + 1;
}

static __inline BOOL ITEMSHasAffixGroup(UNIT *hItem, int nGroup)
{
	MAGICAFFIXTXT *ptMod;
	int i;

	for (i = 0; i < MAX_MODS; i++)
	{
		ptMod = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
		if (ptMod == NULL)
			break;
		if (ptMod->group == nGroup)
			return TRUE;
	}
	for (i = 0; i < MAX_MODS; i++)
	{
		ptMod = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
		if (ptMod == NULL)
			break;
		if (ptMod->group == nGroup)
			return TRUE;
	}
	return FALSE;
}

WORD __fastcall ITEMSChooseMagicAffixEx(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced, int nAutoGroup)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	int nChoose;
	MAGICAFFIXTXT *ptChoose;
	ITEMCHOOSENODE *ptChooseNode;
	MAGICITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	MAGICAFFIXTXT *ptModData;
	MAGICAFFIXTXT *ptMod;
	ITEMSTXT *ptStats;
	int nNum, nCount, nLevel, nMaxLevel, nTypeLevel, nMagicLevel, nTotal, nRoll, i;
	int nBase;
	WORD wVersion;
	BOOL fForced;

	ptItemModsDataTblDesc = ItemTblsGetMagicAffixDesc();
	if (ptItemModsDataTblDesc == NULL)
		return 0;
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
	if (ptModData == NULL)
		return 0;
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	nChoose = -1;
	nCount = 0;
	nRoll = SeedRoll(ITEMSGetItemSeed(hItem), 2);
	wVersion = ITEMSDataGetVersion(hItem);
	nTotal = 0;
	nTypeLevel = ITEMSGetTypeLevel(hItem);
	if (nRoll || fForce)
	{
		nLevel = ITEMSGetLevelId(hItem);
		ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptStats == NULL)
			return 0;
		nLevel = D2Max(nLevel, nTypeLevel);
		nMagicLevel = ptStats->magic_lvl;
		if (nMagicLevel)
			nLevel += nMagicLevel;
		else
		{
			nMaxLevel = 99 - nTypeLevel / 2;
			if (nLevel < nMaxLevel)
				nLevel -= nTypeLevel / 2;
			else
				nLevel = 2 * nLevel - nTypeLevel / 2 - nMaxLevel;
		}
		nLevel = D2Min(D2Max(nLevel, 1), 99);
		for (i = 0; i < nNum; i++)
		{
			ptMod = &ptModData[i];
			if (fSpawnable && !ptMod->spawnable)
				continue;
			if (ptMod->version >= 100 && wVersion < 100)
				continue;
			if (nForced > 0 && nForced - 1 == i)
				fForced = TRUE;
			else
			{
				fForced = FALSE;
				if (ptMod->level > nLevel)
					continue;
				if (ptMod->maxlevel && ptMod->maxlevel < nLevel)
					continue;
			}
			if (!ptMod->rare)
			{
				switch ((int)ITEMSDataGetModType(hItem))
				{
				case 6:
				case 8:
				case 9:
					continue;
				}
			}
			if (!ITEMSModsTestMagicFits(hItem, ptMod))
				continue;
			if (nAutoGroup && nAutoGroup != ptMod->group)
				continue;
			if (!ptMod->frequency)
				continue;
			if ((BYTE)ptMod->classspecific != 255 && ITEMSGetClassSpecific(hItem) != 7 && (BYTE)ptMod->classspecific != ITEMSGetClassSpecific(hItem))
				continue;
			if (ITEMSHasAffixGroup(hItem, ptMod->group))
				continue;
			if (fForced)
			{
				nChoose = nBase + i;
				ptChoose = ptMod;
				break;
			}
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
			if (nMagicLevel)
				nTotal += ptMod->frequency * ptMod->level;
			else
				nTotal += ptMod->frequency;
		}
		if (nChoose < 0)
		{
			if (nCount <= 0)
				return 0;
			nRoll = ITEMSRandom(ITEMSGetItemSeed(hItem), nTotal + 1);
			ptChooseNode = NULL;
			for (i = 0; i < nCount; i++)
			{
				ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, i);
				if (ptChooseNode == NULL)
					return 0;
				ptMod = (MAGICAFFIXTXT *)ptChooseNode->ptStat;
				if (nMagicLevel)
					nRoll -= ptMod->frequency * ptMod->level;
				else
					nRoll -= ptMod->frequency;
				if (nRoll < 0)
					break;
			}
			if (ptChooseNode == NULL)
				return 0;
			nChoose = ptChooseNode->nIndex;
			ptChoose = (MAGICAFFIXTXT *)ptChooseNode->ptStat;
		}
		if (fApply)
			ITEMSModsApply(0, NULL, hItem, ptChoose, 0, 0);
	}
	return nChoose + 1;
}

WORD __fastcall ITEMSChooseMagicAffix(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced, int nAutoGroup)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSChooseMagicAffixEx(hItem, fSpawnable, fForce, fApply, fPrefix, nForced, nAutoGroup);
	return ITEMSChooseMagicAffixClassic(hItem, fSpawnable, fForce, fApply, fPrefix, nForced);
}

__inline BOOL __fastcall ITEMSMakeRareClassic(UNIT *hItem, ITEMCREATE *ptCreate);
WORD __fastcall ITEMSChooseRareAffixClassic(UNIT *hItem, BOOL fPrefix);
WORD __fastcall ITEMSChooseRareAffixEx(UNIT *hItem, BOOL fPrefix);

WORD __fastcall ITEMSChooseRareAffix(UNIT *hItem, BOOL fPrefix)
{
	WORD wRow;

	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		wRow = ITEMSChooseRareAffixEx(hItem, fPrefix);
		return wRow;
	}
	wRow = ITEMSChooseRareAffixClassic(hItem, fPrefix);
	return wRow;
}

static const int sganRareMods[8] = { 3, 4, 4, 5, 5, 5, 6, 6 };

static BOOL ITEMSMakeRareEx(UNIT *hItem, ITEMCREATE *ptCreate);
__inline BOOL ITEMSMakeRareEx(UNIT *hItem, ITEMCREATE *ptCreate)
{
	D2SEED *ptSeed;
	MAGICAFFIXTXT *ptMod;
	int nMods, nPrefixIndex, nSuffixIndex, i;
	BOOL fPrefixesDone, fSuffixesDone, fSuffix;
	WORD wPrefix, wSuffix, wMod;

	fSuffixesDone = FALSE;
	fPrefixesDone = FALSE;
	wPrefix = ITEMSChooseRareAffix(hItem, TRUE);
	wSuffix = ITEMSChooseRareAffix(hItem, FALSE);
	if (!wPrefix || !wSuffix)
		return FALSE;
	ITEMSDataSetRarePrefix(hItem, wPrefix);
	ITEMSDataSetRareSuffix(hItem, wSuffix);
	nPrefixIndex = 0;
	nSuffixIndex = 0;
	ptSeed = ITEMSGetItemSeed(hItem);
	if (ITEMSGetType(hItem) == ITEMTYPE_JEWEL)
		nMods = SeedRoll(ptSeed, 2) + 3;
	else
		nMods = sganRareMods[SeedStep(ptSeed) & 7];
	for (i = 0; i < nMods; i++)
	{
		if (fPrefixesDone && fSuffixesDone)
			break;
		if (fPrefixesDone)
			fSuffix = TRUE;
		else if (fSuffixesDone)
			fSuffix = FALSE;
		else
			fSuffix = SeedStep(ptSeed) & 1;
		if (!fSuffix)
		{
#line 797
			D2ASSERT(nPrefixIndex < MAX_MODS);
			wMod = ITEMSChooseMagicAffixEx(hItem, TRUE, TRUE, FALSE, TRUE, ptCreate->anPrefix[nPrefixIndex], 0);
			if (wMod > 0)
			{
				ITEMSDataSetMagicPrefixAt(hItem, wMod, nPrefixIndex);
				nPrefixIndex++;
				if (nPrefixIndex >= MAX_MODS)
					fPrefixesDone = TRUE;
			}
			else
			{
				fPrefixesDone = TRUE;
				i--;
			}
		}
		else
		{
#line 814
			D2ASSERT(nSuffixIndex < MAX_MODS);
			wMod = ITEMSChooseMagicAffixEx(hItem, TRUE, TRUE, FALSE, FALSE, ptCreate->anSuffix[nSuffixIndex], 0);
			if (wMod > 0)
			{
				ITEMSDataSetMagicSuffixAt(hItem, wMod, nSuffixIndex);
				nSuffixIndex++;
				if (nSuffixIndex >= MAX_MODS)
					fSuffixesDone = TRUE;
			}
			else
			{
				fSuffixesDone = TRUE;
				i--;
			}
		}
	}
	if (!nPrefixIndex && !nSuffixIndex)
		return FALSE;
	ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 0);
	for (i = 0; i < MAX_MODS; i++)
	{
		ptMod = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
		if (ptMod)
			ITEMSModsApply(0, NULL, hItem, ptMod, 0, 0);
		ptMod = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
		if (ptMod)
			ITEMSModsApply(0, NULL, hItem, ptMod, 0, 0);
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

BOOL __fastcall ITEMSMakeRare(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (!ITEMSIsMagicOnly(hItem))
		return FALSE;
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeRareEx(hItem, ptCreate);
	return ITEMSMakeRareClassic(hItem, ptCreate);
}

__inline WORD __fastcall ITEMSChooseRareAffixClassic(UNIT *hItem, BOOL fPrefix)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	RAREAFFIXTXT *ptModData;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptItemModsDataTblDesc = ItemTblsGetRareAffixDesc();
	if (fPrefix)
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
	else
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
	if (ptModData == NULL)
		return 0;
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	if (fPrefix)
		nNum = &ptItemModsDataTblDesc->ptItemMods[ptItemModsDataTblDesc->nSize] - ptItemModsDataTblDesc->ptPrefixes;
	else
		nNum = ptItemModsDataTblDesc->ptPrefixes - ptItemModsDataTblDesc->ptSuffixes;
	nCount = 0;
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptModData[i];
		if (ITEMSModsTestRareFits(hItem, ptMod))
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (!nCount)
		return 0;
	{
		D2SEED *ptSeed = ITEMSGetItemSeed(hItem);
		int nFindIndex = SeedRoll(ptSeed, nCount);

		ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
	}
	if (ptChooseNode == NULL)
		return 0;
	return ptChooseNode->nIndex + 1;
}

__inline WORD __fastcall ITEMSChooseRareAffixEx(UNIT *hItem, BOOL fPrefix)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	RAREAFFIXTXT *ptModData;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptItemModsDataTblDesc = ItemTblsGetRareAffixDesc();
	if (fPrefix)
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
	else
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
	if (ptModData == NULL)
		return 0;
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	if (fPrefix)
		nNum = &ptItemModsDataTblDesc->ptItemMods[ptItemModsDataTblDesc->nSize] - ptItemModsDataTblDesc->ptPrefixes;
	else
		nNum = ptItemModsDataTblDesc->ptPrefixes - ptItemModsDataTblDesc->ptSuffixes;
	nCount = 0;
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptModData[i];
		if (ITEMSModsTestRareFits(hItem, ptMod))
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (!nCount)
		return 0;
	{
		D2SEED *ptSeed = ITEMSGetItemSeed(hItem);
		int nFindIndex = SeedRoll(ptSeed, nCount);

		ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
	}
	if (ptChooseNode == NULL)
		return 0;
	return ptChooseNode->nIndex + 1;
}

__inline BOOL __fastcall ITEMSMakeRareClassic(UNIT *hItem, ITEMCREATE *ptCreate)
{
	D2SEED *ptSeed;
	DWORD dwSide;
	DWORD nMods;
	int nPrefixes, nSuffixes, j;
	WORD wPrefix, wSuffix, wMod, wOld;

	wPrefix = ITEMSChooseRareAffix(hItem, TRUE);
	wSuffix = ITEMSChooseRareAffix(hItem, FALSE);
	if (!wPrefix || !wSuffix)
		return FALSE;
	ITEMSDataSetRarePrefix(hItem, wPrefix);
	ITEMSDataSetRareSuffix(hItem, wSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = ITEMSGetItemSeed(hItem);
	if (ITEMSGetType(hItem) == ITEMTYPE_JEWEL)
		nMods = SeedRoll(ptSeed, 2) + 3;
	else
		nMods = SeedRoll(ptSeed, 3) + 4;
	for (; nMods > 0; nMods--)
	{
		dwSide = SeedStep(ptSeed) & 1;
		if (nPrefixes == MAX_MODS)
			dwSide = 1;
		else if (nSuffixes == MAX_MODS)
			dwSide = 0;
		if (!dwSide)
		{
			int nTries;
			int j;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				wMod = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, FALSE, TRUE, 0);
				if (wMod <= 0)
					break;
				fSame = FALSE;
				for (j = 0; j < MAX_MODS; j++)
				{
					MAGICAFFIXTXT *ptOld;

					wOld = ITEMSDataGetMagicPrefixAt(hItem, j);
					ptOld = ItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = ItemTblsGetMagicAffix(wMod);
						if (wMod == wOld || ptNew->group == ptOld->group)
						{
							fSame = TRUE;
							break;
						}
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicPrefixAt(hItem, 0, nPrefixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicPrefixAt(hItem, wMod, nPrefixes);
					nPrefixes++;
					break;
				}
			}
		}
		else
		{
			int nTries;
			int j;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				wMod = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, FALSE, FALSE, 0);
				if (wMod <= 0)
					break;
				fSame = FALSE;
				for (j = 0; j < MAX_MODS; j++)
				{
					MAGICAFFIXTXT *ptOld;

					wOld = ITEMSDataGetMagicSuffixAt(hItem, j);
					ptOld = ItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = ItemTblsGetMagicAffix(wMod);
						if (wMod == wOld || ptNew->group == ptOld->group)
						{
							fSame = TRUE;
							break;
						}
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicSuffixAt(hItem, 0, nSuffixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicSuffixAt(hItem, wMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	if (!nPrefixes && !nSuffixes)
		return FALSE;
	ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 0);
	for (j = 0; j < MAX_MODS; j++)
	{
		MAGICAFFIXTXT *ptOld;

		ptOld = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, j));
		if (ptOld)
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		ptOld = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, j));
		if (ptOld)
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

BOOL __fastcall ITEMSMakeCrafted(UNIT *hItem, ITEMCREATE *ptCreate)
{
	D2SEED *ptSeed;
	DWORD dwSide;
	DWORD nMods;
	int nPrefixes, nSuffixes, j;
	int nMin;
	WORD wPrefix, wSuffix, wMod, wOld;

	wPrefix = ITEMSChooseRareAffix(hItem, TRUE);
	wSuffix = ITEMSChooseRareAffix(hItem, FALSE);
	if (!wPrefix || !wSuffix)
		return FALSE;
	ITEMSDataSetRarePrefix(hItem, wPrefix);
	ITEMSDataSetRareSuffix(hItem, wSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = ITEMSGetItemSeed(hItem);
	nMin = 1;
	if (ptCreate->nLevel > 30)
		nMin = 2;
	if (ptCreate->nLevel > 50)
		nMin = 3;
	if (ptCreate->nLevel > 70)
		nMin = 4;
	nMods = SeedRoll(ptSeed, 5);
	nMods = D2Max(nMin, nMods);
	for (; nMods > 0; nMods--)
	{
		dwSide = SeedStep(ptSeed) & 1;
		if (nPrefixes == MAX_MODS)
			dwSide = 1;
		else if (nSuffixes == MAX_MODS)
			dwSide = 0;
		if (!dwSide)
		{
			int nTries;
			int j;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				wMod = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, FALSE, TRUE, ptCreate->anPrefix[nPrefixes]);
				fSame = FALSE;
				for (j = 0; j < MAX_MODS; j++)
				{
					MAGICAFFIXTXT *ptOld;

					wOld = ITEMSDataGetMagicPrefixAt(hItem, j);
					ptOld = ItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = ItemTblsGetMagicAffix(wMod);
						if (wMod == wOld || ptNew->group == ptOld->group)
						{
							fSame = TRUE;
							break;
						}
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicPrefixAt(hItem, 0, nPrefixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicPrefixAt(hItem, wMod, nPrefixes);
					nPrefixes++;
					break;
				}
			}
		}
		else
		{
			int nTries;
			int j;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				wMod = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, FALSE, FALSE, ptCreate->anSuffix[nSuffixes]);
				fSame = FALSE;
				for (j = 0; j < MAX_MODS; j++)
				{
					MAGICAFFIXTXT *ptOld;

					wOld = ITEMSDataGetMagicSuffixAt(hItem, j);
					ptOld = ItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = ItemTblsGetMagicAffix(wMod);
						if (wMod == wOld || ptNew->group == ptOld->group)
						{
							fSame = TRUE;
							break;
						}
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicSuffixAt(hItem, 0, nSuffixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicSuffixAt(hItem, wMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 0);
	for (j = 0; j < MAX_MODS; j++)
	{
		MAGICAFFIXTXT *ptOld;

		ptOld = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, j));
		if (ptOld)
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		ptOld = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, j));
		if (ptOld)
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

int __fastcall ITEMSFindBook(UNIT *hItem, BOOL fScroll)
{
	BOOKITEMMODSDATATBLDESC *ptBookModsDataTblDesc;
	ITEMSTXT *ptItemStats;
	BOOKSTXT *ptMod;
	int nIndex;
	int i;

	ptBookModsDataTblDesc = ItemTblsGetBookDesc();
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptBookModsDataTblDesc == NULL)
		return -1;
	if (ptItemStats == NULL)
		return ptBookModsDataTblDesc->nSize;
	if (ptBookModsDataTblDesc->ptItemMods == NULL)
		return ptBookModsDataTblDesc->nSize;
	nIndex = -1;
	for (i = 0, ptMod = ptBookModsDataTblDesc->ptItemMods; i < (int)ptBookModsDataTblDesc->nSize; i++, ptMod++)
	{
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

static __inline BOOL ITEMSMakeSetByRarity(UNIT *hItem, ITEMCREATE *ptCreate)
{
	SETCHOICE atChoices[MAX_SET_CHOICES];
	ITEMSTXT *ptItemStats;
	SETITEMSTXT *ptSetItem;
	DWORD dwCode;
	int nLevel, nTotal, nCount, nRoll, nForced, nIndex, nNum, i;
	WORD wVersion;

	nCount = 0;
	nTotal = 0;
	nForced = -1;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats == NULL)
		return FALSE;
	wVersion = ITEMSDataGetVersion(hItem);
	dwCode = ptItemStats->code;
	nLevel = ITEMSGetLevelId(hItem);
	ptSetItem = sgptDataTables->ptSetItemsTxt;
	nNum = sgptDataTables->nNumSetItems;
	for (i = 0; i < nNum; i++, ptSetItem++)
	{
		if (ptSetItem->version >= 100 && wVersion < 100)
			continue;
		if (ptSetItem->lvl > nLevel)
			continue;
		if (dwCode != ptSetItem->item)
			continue;
		if (ptSetItem->set == 29 && !(ptCreate->dwRollFlags & 1))
			continue;
		if (ptCreate->dwFileIndex > 0 && ptCreate->dwFileIndex - 1 == i)
			nForced = i;
		atChoices[nCount].nIndex = i;
		atChoices[nCount].nRarity = ptSetItem->rarity;
		if (!atChoices[nCount].nRarity)
			atChoices[nCount].nRarity = 1;
		nTotal += atChoices[nCount].nRarity;
		nCount++;
	}
	if (nForced >= 0)
		nIndex = nForced;
	else
	{
		if (!nTotal)
			return FALSE;
		nRoll = SeedRoll(ITEMSGetItemSeed(hItem), nTotal);
		nIndex = -1;
		for (i = 0; i < nCount; i++)
		{
			if (nRoll < atChoices[i].nRarity)
			{
				nIndex = i;
				break;
			}
			nRoll -= atChoices[i].nRarity;
		}
		if (nIndex < 0)
			return FALSE;
		nIndex = atChoices[nIndex].nIndex;
	}
	ITEMSDataSetUniqueOrSetRow(hItem, nIndex);
	ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 0);
	ITEMSModsApply(4, NULL, hItem, NULL, 0, 0);
	return TRUE;
}

BOOL __fastcall ITEMSMakeSetClassic(UNIT *hItem);

BOOL __fastcall ITEMSMakeSet(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeSetByRarity(hItem, ptCreate);
	return ITEMSMakeSetClassic(hItem);
}

BOOL __fastcall ITEMSMakeSetClassic(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	SETSTXT *ptSets, *ptSet;
	DWORD dwSeed, dwStart;
	int nDurability, nMaxDurability, nSets, nIndex, i, j;
	WORD wVersion;

	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats == NULL)
		return FALSE;
	dwSeed = SeedGetLow(ITEMSGetItemSeed(hItem));
	wVersion = ITEMSDataGetVersion(hItem);
	nDurability = StatsUnitGetValue(hItem, STATS_DURABILITY, 0);
	nMaxDurability = StatsUnitGetBaseValue(hItem, STATS_MAXDURABILITY, 0);
	StatsUnitSetValue(hItem, STATS_DURABILITY, D2Min(nDurability * 2, 255), 0);
	StatsUnitSetValue(hItem, STATS_MAXDURABILITY, D2Min(nMaxDurability * 2, 255), 0);
	ptSets = sgptDataTables->ptSetsTxt;
	for (i = 0; i < sgptDataTables->nNumSets; i++)
	{
		if (ptSets[i].version >= 100)
			break;
	}
	nSets = i;
	dwStart = SeedRoll(ITEMSGetItemSeed(hItem), nSets);
	nIndex = -1;
	for (i = 0; i < nSets; i++)
	{
		ptSet = &ptSets[(i + dwStart) % nSets];
		if (ptSet->version >= 100 && wVersion < 100)
			continue;
		for (j = 0; j < ptSet->nNumItems; j++)
		{
			if (ptItemStats->code == ptSet->aptItems[j]->item)
			{
				nIndex = ptSet->aptItems[j]->nIndex;
				break;
			}
		}
	}
	if (nIndex != -1)
	{
		ITEMSDataSetUniqueOrSetRow(hItem, nIndex);
		ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 0);
		ITEMSModsApply(4, NULL, hItem, NULL, 0, 0);
		return TRUE;
	}
	SeedSet(ITEMSGetItemSeed(hItem), dwSeed);
	return FALSE;
}

BOOL __fastcall ITEMSMakeHiQualityEx(UNIT *hItem, ITEMCREATE *ptCreate);

BOOL __fastcall ITEMSMakeHiQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeHiQualityEx(hItem, ptCreate);
	return ITEMSMakeHiQualityEx(hItem, ptCreate);
}

static __inline BOOL ITEMSAnyUntried(BYTE *abTried, int nCount)
{
	int j;

	for (j = 0; j < nCount; j++)
		if (!abTried[j])
			return TRUE;
	return FALSE;
}

BOOL __fastcall ITEMSMakeHiQualityEx(UNIT *hItem, ITEMCREATE *ptCreate)
{
	HIQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	struct QUALITYITEMSTXT *ptHiqualityMods;
	BYTE abTried[10];
	BYTE *pbTried;
	int nCount, nIndex;

	ptDataTblDesc = ItemTblsGetQualityItemDesc();
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptDataTblDesc == NULL)
		return FALSE;
	if (ptItemStats == NULL)
		return FALSE;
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
		if (ptHiqualityMods == NULL)
			return FALSE;
		if (ITEMSModsTestQualityFits(hItem, ptHiqualityMods))
			break;
		*pbTried = 1;
		if (!ITEMSAnyUntried(abTried, nCount))
			return FALSE;
	}
	ITEMSDataSetUniqueOrSetRow(hItem, nIndex);
	ITEMSModsApply(1, NULL, hItem, ptHiqualityMods, 0, 0);
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

static __inline int ITEMSPercent(int nValue, int nPercent, int nMin)
{
	nValue = nValue * nPercent / 100;
	if (nValue < nMin)
		nValue = nMin;
	return nValue;
}

BOOL __fastcall ITEMSMakeLowQualityClassic(UNIT *hItem, ITEMCREATE *ptCreate)
{
	LOWQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	DWORD dwMaxDurability, dwDurability;
	int nDefense;
	int nRow;
	BOOL fResult;

	ptDataTblDesc = ItemTblsGetLowQualityItemDesc();
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptDataTblDesc == NULL)
		return FALSE;
	if (ptItemStats == NULL)
		return FALSE;
	nRow = SeedRoll(ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize);
	ITEMSDataSetUniqueOrSetRow(hItem, nRow);
	fResult = FALSE;
	if (ITEMSTestTypeHasDurability(hItem))
	{
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats != NULL)
		{
			dwMaxDurability = ptItemStats->durability / 3;
			if (dwMaxDurability == 0)
				dwMaxDurability = 1;
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2) + dwMaxDurability / 2;
			if (dwDurability <= 0)
				dwDurability = 1;
			StatsUnitSetValue(hItem, STATS_DURABILITY, dwDurability, 0);
			StatsUnitSetValue(hItem, STATS_MAXDURABILITY, dwMaxDurability, 0);
		}
	}
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON))
	{
		StatsUnitSetValue(hItem, STATS_MAXDAMAGE, ITEMSPercent(StatsUnitGetBaseValue(hItem, STATS_MAXDAMAGE, 0), 75, 2), 0);
		StatsUnitSetValue(hItem, STATS_MINDAMAGE, ITEMSPercent(StatsUnitGetBaseValue(hItem, STATS_MINDAMAGE, 0), 75, 1), 0);
		StatsUnitSetValue(hItem, STATS_SECONDARY_MAXDAMAGE, ITEMSPercent(StatsUnitGetBaseValue(hItem, STATS_SECONDARY_MAXDAMAGE, 0), 75, 2), 0);
		StatsUnitSetValue(hItem, STATS_SECONDARY_MINDAMAGE, ITEMSPercent(StatsUnitGetBaseValue(hItem, STATS_SECONDARY_MINDAMAGE, 0), 75, 1), 0);
		if (ITEMSGetTypeThrowable(hItem))
		{
			StatsUnitSetValue(hItem, STATS_ITEM_THROW_MINDAMAGE, ITEMSPercent(StatsGetTotalValue(hItem, STATS_ITEM_THROW_MINDAMAGE, 0), 75, 2), 0);
			StatsUnitSetValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, ITEMSPercent(StatsGetTotalValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, 0), 75, 1), 0);
		}
		fResult = TRUE;
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_ARMOR))
	{
		nDefense = StatsUnitGetBaseValue(hItem, STATS_ARMORCLASS, 0) * 75 / 100;
		if (nDefense <= 0)
			nDefense = 1;
		StatsUnitSetValue(hItem, STATS_ARMORCLASS, nDefense, 0);
		fResult = TRUE;
	}
	return fResult;
}

BOOL __fastcall ITEMSMakeLowQualityEx(UNIT *hItem, ITEMCREATE *ptCreate)
{
	LOWQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	DWORD dwMaxDurability, dwDurability;
	int nDefense;
	BOOL fResult;

	ptDataTblDesc = ItemTblsGetLowQualityItemDesc();
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptDataTblDesc == NULL)
		return FALSE;
	if (ptItemStats == NULL)
		return FALSE;
	ITEMSDataSetUniqueOrSetRow(hItem, SeedRoll(ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	fResult = FALSE;
	if (ITEMSTestTypeHasDurability(hItem))
	{
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats)
		{
			dwMaxDurability = ITEMSPercent(ptItemStats->durability, 33, 1);
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2) + dwMaxDurability / 2;
			if (dwDurability <= 0)
				dwDurability = 1;
			StatsUnitSetValue(hItem, STATS_DURABILITY, dwDurability, 0);
			StatsUnitSetValue(hItem, STATS_MAXDURABILITY, dwMaxDurability, 0);
		}
	}
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON))
	{
		StatsUnitSetValue(hItem, STATS_MAXDAMAGE, ITEMSPercent(StatsUnitGetBaseValue(hItem, STATS_MAXDAMAGE, 0), 75, 2), 0);
		StatsUnitSetValue(hItem, STATS_MINDAMAGE, ITEMSPercent(StatsUnitGetBaseValue(hItem, STATS_MINDAMAGE, 0), 75, 1), 0);
		StatsUnitSetValue(hItem, STATS_SECONDARY_MAXDAMAGE, ITEMSPercent(StatsUnitGetBaseValue(hItem, STATS_SECONDARY_MAXDAMAGE, 0), 75, 2), 0);
		StatsUnitSetValue(hItem, STATS_SECONDARY_MINDAMAGE, ITEMSPercent(StatsUnitGetBaseValue(hItem, STATS_SECONDARY_MINDAMAGE, 0), 75, 1), 0);
		if (ITEMSGetTypeThrowable(hItem))
		{
			StatsUnitSetValue(hItem, STATS_ITEM_THROW_MINDAMAGE, ITEMSPercent(StatsGetTotalValue(hItem, STATS_ITEM_THROW_MINDAMAGE, 0), 75, 2), 0);
			StatsUnitSetValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, ITEMSPercent(StatsGetTotalValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, 0), 75, 1), 0);
		}
		fResult = TRUE;
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_ARMOR))
	{
		nDefense = StatsUnitGetBaseValue(hItem, STATS_ARMORCLASS, 0) * 75 / 100;
		if (nDefense <= 0)
			nDefense = 1;
		StatsUnitSetValue(hItem, STATS_ARMORCLASS, nDefense, 0);
		fResult = TRUE;
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return fResult;
}

BOOL __fastcall ITEMSMakeLowQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeLowQualityEx(hItem, ptCreate);
	return ITEMSMakeLowQualityClassic(hItem, ptCreate);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005c2fe0) */
int __fastcall ITEMSGet43(void)
{
	return 43;
}
