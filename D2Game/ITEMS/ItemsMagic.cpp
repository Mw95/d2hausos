#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\ITEMS\\ItemsMagic.cpp"
#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "Items.h"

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
 	int			nSet;
 	int			nItem;
 	int			nRarity;
};
typedef struct SETCHOICE SETCHOICE;

static __inline DWORD ITEMSRandom(D2SEED *ptSeed, DWORD dwMax)
{
	if (dwMax)
		return SeedRand(ptSeed, dwMax);
	return 0;
}

static __inline int ITEMSMagicMax(int nA, int nB)
{
	return nA > nB ? nA : nB;
}

static __inline int ITEMSMagicMin(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

static __inline void ITEMSMagicListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
	ITEMCHOOSENODE *ptNode;
	int nNext;

	if (*pnCount < MAX_CHOOSE_LIST)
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
	int anUsed[3];
	int nRand;
	int i;

	anUsed[0] = -1;
	anUsed[1] = -1;
	anUsed[2] = -1;
	nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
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
		nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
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
			nSkill = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 5) + nFirst;
		}
		while (nSkill == 73 || nSkill == anUsed[0] || nSkill == anUsed[1] || nSkill == anUsed[2]);
		anUsed[i] = nSkill;
		nSkillLevel = 1;
		nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
		if (nRand >= 90)
			nSkillLevel = 3;
		else if (nRand >= 60)
			nSkillLevel = 2;
		ITEMSModsAddSkillStat(NULL, hItem, nSkill, nSkillLevel, 0, 64);
	}
}

static void __fastcall ITEMSAddRandomSkillStatsEx(UNIT *hItem, int nLevel, int nFirstSkill, int nSkills, int nBonus);

BOOL __fastcall INVENTORYModeCanSaveItem(DWORD dwClientId)
{
	return TRUE;
}

BOOL __fastcall PlrSave2TestPlayer(GAME *ptGame, UNIT *hPlayer)
{
	return TRUE;
}

void __fastcall INVENTORYModeOnItemLoaded(GAME *ptGame  , UNIT *hUnit )
{
}

void __fastcall ITEMSAddRandomSkillStats(UNIT *hItem, ITEMCREATE *ptCreate)
{
	int eClass;
	int nSkills;
	int nFirstSkill;
	int nLevel;

	eClass = ITEMSGetStaffMods(hItem);
	if (eClass == 7)
		return;
	nFirstSkill = SkillsGetFirstByClass(eClass);
	nSkills = SkillsGetCountByClass(eClass);
	nLevel = ptCreate->nLevel;
	if (ITEMSDataGetVersion(hItem) <= 0)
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
	int anUsed[3];
	int nRand;
	int i;

	anUsed[0] = -1;
	anUsed[1] = -1;
	anUsed[2] = -1;
	nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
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
		nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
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
		do
		{
			nSkill = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 5) + nFirst;
		}
		while (nSkill == 73 || nSkill == anUsed[0] || nSkill == anUsed[1] || nSkill == anUsed[2]);
		anUsed[i] = nSkill;
		nSkillLevel = 1;
		if (ITEMSDataGetVersion(hItem) < 100 || ITEMSDataGetModType(hItem) != 1)
		{
			nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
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
		ITEMSModsAddSkillStat(NULL, hItem, nSkill, nSkillLevel, 0, 64);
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

	ptItemModsDataTblDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
	if (!ptItemModsDataTblDesc)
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
	if (!ptModData)
		return 0;
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	nIndex = -1;
	nCount = 0;
	nRoll = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), 2);
	wVersion = ITEMSDataGetVersion(hItem);
	if (nRoll || fForce)
	{
		nLevel = ITEMSMagicMin(ITEMSMagicMax(ITEMSGetLevelId(hItem) + 2, 1), 99);
		for (i = 0; i < nNum; i++)
		{
			ptMod = &ptModData[i];
			if (fSpawnable && !ptMod->spawnable)
				continue;
			if (ptMod->version > wVersion)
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
			D2SEED *ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
			int nFindIndex = SeedRand(ptSeed, nCount);

			ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
		}
		if (!ptChooseNode)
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
		ptMod = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
		if (!ptMod)
			break;
		if (ptMod->group == nGroup)
			return TRUE;
	}
	for (i = 0; i < MAX_MODS; i++)
	{
		ptMod = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
		if (!ptMod)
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

	ptItemModsDataTblDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
	if (!ptItemModsDataTblDesc)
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
	if (!ptModData)
		return 0;
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	nChoose = -1;
	nCount = 0;
	nRoll = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), 2);
	wVersion = ITEMSDataGetVersion(hItem);
	nTotal = 0;
	nTypeLevel = ITEMSGetTypeLevel(hItem);
	if (nRoll || fForce)
	{
		ptChoose = NULL;
		nLevel = ITEMSGetLevelId(hItem);
		ptStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 457
		D2ASSERT(ptStats);
		nLevel = ITEMSMagicMax(nLevel, nTypeLevel);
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
			if (!ptMod->rare && ITEMSDataGetModType(hItem) == 8)
				continue;
			if (!ITEMSModsTestMagicFits(hItem, ptMod))
				continue;
			if (nAutoGroup && nAutoGroup != ptMod->group)
				continue;
			if (!ptMod->frequency)
				continue;
			if (ptMod->classspecific != 255 && ITEMSGetClassSpecific(hItem) != 7 && ptMod->classspecific != ITEMSGetClassSpecific(hItem))
				continue;
			if (ITEMSHasAffixGroup(hItem, ptMod->group))
				continue;
			if (nForced > 0 && nForced - 1 == i)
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
		if (nCount <= 0)
			return 0;
		if (nChoose < 0)
		{
			nRoll = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nTotal + 1);
			ptChooseNode = NULL;
			for (i = 0; i < nCount; i++)
			{
				ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, i);
				if (!ptChooseNode)
					return 0;
				ptMod = (MAGICAFFIXTXT *)ptChooseNode->ptStat;
				if (nMagicLevel)
					nRoll -= ptMod->frequency * ptMod->level;
				else
					nRoll -= ptMod->frequency;
				if (nRoll < 0)
					break;
			}
			if (!ptChooseNode)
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

static __inline WORD ITEMSChooseRareAffix(UNIT *hItem, BOOL fPrefix)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSChooseRareAffixEx(hItem, fPrefix);
	return ITEMSChooseRareAffixClassic(hItem, fPrefix);
}

static __inline BOOL ITEMSMakeRareEx(UNIT *hItem, ITEMCREATE *ptCreate)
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
	ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
	if (ITEMSGetType(hItem) == 58)
		nMods = SeedRand(ptSeed, 2) + 3;
	else
		nMods = SeedRand(ptSeed, 4) + 3;
	for (i = 0; i < nMods; i++)
	{
		if (fPrefixesDone && fSuffixesDone)
			break;
		if (fPrefixesDone)
			fSuffix = TRUE;
		else if (fSuffixesDone)
			fSuffix = FALSE;
		else
			fSuffix = SeedNext(ptSeed) & 1;
		if (!fSuffix)
		{
#line 720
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
#line 737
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
	ITEMSDataSetFlags(hItem, 16, 0);
	for (i = 0; i < MAX_MODS; i++)
	{
		ptMod = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
		if (ptMod)
			ITEMSModsApply(0, NULL, hItem, ptMod, 0, 0);
		ptMod = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
		if (ptMod)
			ITEMSModsApply(0, NULL, hItem, ptMod, 0, 0);
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

BOOL __fastcall ITEMSMakeRare(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeRareEx(hItem, ptCreate);
	return ITEMSMakeRareClassic(hItem, ptCreate);
}

WORD __fastcall ITEMSChooseRareAffixClassic(UNIT *hItem, BOOL fPrefix)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	RAREAFFIXTXT *ptModData;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptItemModsDataTblDesc = (RAREITEMMODSDATATBLDESC *)ItemTblsGetRareAffixDesc();
	if (fPrefix)
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
	else
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
	if (!ptItemModsDataTblDesc)
		return 0;
	if (!ptModData)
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
		D2SEED *ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
		int nFindIndex = SeedRand(ptSeed, nCount);

		ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
	}
	if (!ptChooseNode)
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
	ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
	if (ITEMSGetType(hItem) == 58)
		nMods = SeedRand(ptSeed, 2) + 3;
	else
		nMods = SeedRand(ptSeed, 3) + 4;
	for (; nMods > 0; nMods--)
	{
		dwSide = SeedNext(ptSeed) & 1;
		if (nPrefixes != MAX_MODS && (nSuffixes == MAX_MODS || !dwSide))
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
					ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(wMod);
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
					ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(wMod);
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
	ITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < MAX_MODS; j++)
	{
		MAGICAFFIXTXT *ptOld;

		ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, j));
		if (ptOld)
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, j));
		if (ptOld)
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

WORD __fastcall ITEMSChooseRareAffixEx(UNIT *hItem, BOOL fPrefix)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	RAREAFFIXTXT *ptModData;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptItemModsDataTblDesc = (RAREITEMMODSDATATBLDESC *)ItemTblsGetRareAffixDesc();
	if (fPrefix)
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
	else
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
	if (!ptItemModsDataTblDesc)
		return 0;
	if (!ptModData)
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
		D2SEED *ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
		int nFindIndex = SeedRand(ptSeed, nCount);

		ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
	}
	if (!ptChooseNode)
		return 0;
	return ptChooseNode->nIndex + 1;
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
	ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
	nMin = 1;
	if (ptCreate->nLevel > 30)
		nMin = 2;
	if (ptCreate->nLevel > 50)
		nMin = 3;
	if (ptCreate->nLevel > 70)
		nMin = 4;
	nMods = SeedRand(ptSeed, 5);
	nMods = ITEMSMagicMax(nMin, (int)nMods);
	for (; nMods > 0; nMods--)
	{
		dwSide = SeedNext(ptSeed) & 1;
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
					ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(wMod);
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
					ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(wMod);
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
	ITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < MAX_MODS; j++)
	{
		MAGICAFFIXTXT *ptOld;

		ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, j));
		if (ptOld)
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, j));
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

	ptBookModsDataTblDesc = (BOOKITEMMODSDATATBLDESC *)ItemTblsGetBookDesc();
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptBookModsDataTblDesc)
		return -1;
	if (!ptItemStats)
		return ptBookModsDataTblDesc->nSize;
	if (!ptBookModsDataTblDesc->ptItemMods)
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
	SETITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	SETITEMSTXT *ptSetMods;
	DWORD dwCode;
	int nLevel, nTotal, nCount, nRoll, nForced, nSet, nRow, i, j;
	WORD wVersion;

	nCount = 0;
	nTotal = 0;
	nForced = -1;
	wVersion = ITEMSDataGetVersion(hItem);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1148
	D2ASSERT(ptItemStats);
	dwCode = ptItemStats->code;
	nLevel = ITEMSGetLevelId(hItem);
	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)ItemTblsGetSetItemDesc();
#line 1153
	D2ASSERT(ptDataTblDesc);
	for (i = 0; i < (int)ptDataTblDesc->nSize; i++)
	{
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(i);
		if (ptSetMods->version > wVersion || ptSetMods->level > nLevel)
			continue;
		if (i == 29 && !(ptCreate->dwRollFlags & 1))
			continue;
		for (j = 0; j < 6; j++)
		{
			if (dwCode == ptSetMods->atItems[j].code)
			{
				if (ptCreate->dwFileIndex > 0 && ptCreate->dwFileIndex - 1 == i)
					nForced = i;
				atChoices[nCount].nSet = i;
				atChoices[nCount].nItem = j;
				atChoices[nCount].nRarity = ptSetMods->atItems[j].rarity;
				if (!atChoices[nCount].nRarity)
					atChoices[nCount].nRarity = 1;
				nTotal += atChoices[nCount].nRarity;
				nCount++;
			}
		}
	}
	if (!nTotal)
		return FALSE;
	nRoll = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nTotal);
	for (i = 0; i < nCount; i++)
	{
		if (nRoll < atChoices[i].nRarity)
			break;
		nRoll -= atChoices[i].nRarity;
	}
	if (i >= nCount)
		return FALSE;
	nSet = atChoices[i].nSet;
	nRow = nSet;
	if (nForced >= 0)
		nRow = nForced;
	ITEMSDataSetUniqueOrSetRow(hItem, nRow);
	ITEMSDataSetFlags(hItem, 16, 0);
	ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(nSet);
	ITEMSModsApply(4, NULL, hItem, ptSetMods, atChoices[i].nItem, 0);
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
	SETITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	SETITEMSTXT *ptSetMods;
	SETITEMINFO *ptSetInfo;
	DWORD dwSeed, dwStart, j;
	int nDurability, nMaxDurability, nSets, nSet, nItem, nIndex, i;
	WORD wVersion;

	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)ItemTblsGetSetItemDesc();
#line 1223
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1226
	D2ASSERT(ptItemStats);
	dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(hItem));
	wVersion = ITEMSDataGetVersion(hItem);
	nDurability = StatsUnitGetValue(hItem, 72);
	nMaxDurability = StatsUnitGetBaseValue(hItem, 73);
	StatsUnitSetValue(hItem, 72, ITEMSMagicMin(nDurability * 2, 255));
	StatsUnitSetValue(hItem, 73, ITEMSMagicMin(nMaxDurability * 2, 255));
	nItem = -1;
	nSet = -1;
	for (i = 0; i < (int)ptDataTblDesc->nSize; i++)
	{
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(i);
		if (ptSetMods->version >= 100)
			break;
	}
	nSets = i;
	dwStart = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nSets);
	for (i = 0; i < nSets; i++)
	{
		nIndex = (i + dwStart) % nSets;
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(nIndex);
		if (ptSetMods->version > wVersion)
			continue;
#line 1262
		D2ASSERT(ptSetMods);
		for (j = 0, ptSetInfo = ptSetMods->atItems; j < 6; j++, ptSetInfo++)
		{
#line 1266
			D2ASSERT(ptSetInfo);
			if (ptItemStats->code == ptSetInfo->code)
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
		ITEMSDataSetFlags(hItem, 16, 0);
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(nSet);
		ITEMSModsApply(4, NULL, hItem, ptSetMods, nItem, 0);
		return TRUE;
	}
	SeedSet((D2SEED *)ITEMSGetItemSeed(hItem), dwSeed);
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

	ptDataTblDesc = (HIQUALITYITEMMODSDATATBLDESC *)ItemTblsGetQualityItemDesc();
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptDataTblDesc || !ptItemStats)
		return FALSE;
	nCount = ptDataTblDesc->nSize;
	memset(abTried, 0, sizeof(abTried));
	if (ITEMSGetTypeThrowable(hItem) || ptItemStats->nodurability)
		nCount = 4;
	for (;;)
	{
		nIndex = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nCount);
		pbTried = &abTried[nIndex];
		if (*pbTried)
			continue;
		ptHiqualityMods = (struct QUALITYITEMSTXT *)ItemTblsGetQualityItem(nIndex);
		if (!ptHiqualityMods)
			return FALSE;
		if (ITEMSModsTestQualityFits(hItem, (ITEMMODSREC3 *)ptHiqualityMods))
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
	BOOL fResult;

	ptDataTblDesc = (LOWQUALITYITEMMODSDATATBLDESC *)ItemTblsGetLowQualityItemDesc();
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptDataTblDesc)
		return FALSE;
	if (!ptItemStats)
		return FALSE;
	ITEMSDataSetUniqueOrSetRow(hItem, SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	fResult = FALSE;
	if (ITEMSTestTypeHasDurability(hItem))
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats)
		{
			dwMaxDurability = ptItemStats->durability / 3;
			if (!dwMaxDurability)
				dwMaxDurability = 1;
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2) + dwMaxDurability / 2;
			if (dwDurability <= 0)
				dwDurability = 1;
			StatsUnitSetValue(hItem, 72, dwDurability);
			StatsUnitSetValue(hItem, 73, dwMaxDurability);
		}
	}
	if (ITEMSIsA(hItem, 45))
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
	return fResult;
}

BOOL __fastcall ITEMSMakeLowQualityEx(UNIT *hItem, ITEMCREATE *ptCreate)
{
	LOWQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	DWORD dwMaxDurability, dwDurability;
	int nDefense;
	BOOL fResult;

	ptDataTblDesc = (LOWQUALITYITEMMODSDATATBLDESC *)ItemTblsGetLowQualityItemDesc();
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptDataTblDesc)
		return FALSE;
	if (!ptItemStats)
		return FALSE;
	ITEMSDataSetUniqueOrSetRow(hItem, SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	fResult = FALSE;
	if (ITEMSTestTypeHasDurability(hItem))
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats)
		{
			dwMaxDurability = ITEMSPercent(ptItemStats->durability, 33, 1);
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2) + dwMaxDurability / 2;
			if (dwDurability <= 0)
				dwDurability = 1;
			StatsUnitSetValue(hItem, 72, dwDurability);
			StatsUnitSetValue(hItem, 73, dwMaxDurability);
		}
	}
	if (ITEMSIsA(hItem, 45))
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
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return fResult;
}

BOOL __fastcall ITEMSMakeLowQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeLowQualityEx(hItem, ptCreate);
	return ITEMSMakeLowQualityClassic(hItem, ptCreate);
}

#define UNIT_ITEM			4
UNIT *__fastcall SUnitGetNextInList(UNIT *ptUnit);
void __fastcall SUnitFree(GAME *ptGame, UNIT *ptUnit);
void __fastcall ITEMSFreeAll(GAME *ptGame)
{
	UNIT *hUnit, *hNext;
	int i;

	for (i = 0; i < 128; i++)
	{
		for (hNext = ptGame->pUnitList[UNIT_ITEM][i]; hNext; )
		{
			hUnit = hNext;
			hNext = SUnitGetNextInList(hUnit);
			SUnitFree(ptGame, hUnit);
		}
	}
}
