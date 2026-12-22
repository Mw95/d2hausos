#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\ITEMS\\ItemsMagic.cpp"
#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "Items.h"

#define MAX_CHOOSE_LIST		512
#define MAX_SET_CHOICES		256
#define MAX_MODS			3

#define D2CommonITEMSModsAddSkillStat(hOwner, hItem, nSkill, nLevel, nState, nFlag) \
	D2CommonOrdinal10863((DWORD)(hOwner), (DWORD)(hItem), (DWORD)(nSkill), (DWORD)(nLevel), (DWORD)(nState), (DWORD)(nFlag))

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
		return D2CommonSeedRand(ptSeed, dwMax);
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
	nRand = (int)D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100);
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
		nRand = (int)D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100);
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
			nSkill = (int)D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 5) + nFirst;
		}
		while (nSkill == 73 || nSkill == anUsed[0] || nSkill == anUsed[1] || nSkill == anUsed[2]);
		anUsed[i] = nSkill;
		nSkillLevel = 1;
		nRand = (int)D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100);
		if (nRand >= 90)
			nSkillLevel = 3;
		else if (nRand >= 60)
			nSkillLevel = 2;
		D2CommonITEMSModsAddSkillStat(NULL, hItem, nSkill, nSkillLevel, 0, 64);
	}
}

static void __fastcall ITEMSAddRandomSkillStatsEx(UNIT *hItem, int nLevel, int nFirstSkill, int nSkills, int nBonus);

#line 3363
BOOL __fastcall GameReturnTrue(DWORD dwClientId)
{
	return TRUE;
}

#line 1872
BOOL __fastcall PlrSave2TestPlayer(GAME *ptGame, UNIT *hPlayer)
{
	return TRUE;
}

#line 324
void __fastcall A2Q3Nothing(GAME *ptGame  , UNIT *hUnit )
{
}

#line 146
void __fastcall ITEMSAddRandomSkillStats(UNIT *hItem, ITEMCREATE *ptCreate)
{
	int eClass;
	int nSkills;
	int nFirstSkill;
	int nLevel;

	eClass = D2CommonITEMSGetStaffMods(hItem);
	if (eClass == 7)
		return;
	nFirstSkill = D2CommonSkillsGetFirstByClass(eClass);
	nSkills = D2CommonSkillsGetCountByClass(eClass);
	nLevel = ptCreate->nLevel;
	if (D2CommonITEMSDataGetVersion(hItem) <= 0)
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
	nRand = (int)D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100) + nBonus;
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
	if (nLevel > 36 && D2CommonITEMSDataGetVersion(hItem) >= 100)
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
		nRand = (int)D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100);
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
		if (D2CommonITEMSDataGetModType(hItem) == 1 && nSkillTier >= 4)
		{
			nSkillTier = 4;
		}
		nFirst = nFirstSkill + nSkillTier * 5 - 5;
		do
		{
			nSkill = (int)D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 5) + nFirst;
		}
		while (nSkill == 73 || nSkill == anUsed[0] || nSkill == anUsed[1] || nSkill == anUsed[2]);
		anUsed[i] = nSkill;
		nSkillLevel = 1;
		if (D2CommonITEMSDataGetVersion(hItem) < 100 || D2CommonITEMSDataGetModType(hItem) != 1)
		{
			nRand = (int)D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100) + nBonus / 2;
			if (nRand >= 90)
			{
				nSkillLevel = 3;
			}
			else if (nRand >= 60)
			{
				nSkillLevel = 2;
			}
		}
		D2CommonITEMSModsAddSkillStat(NULL, hItem, nSkill, nSkillLevel, 0, 64);
	}
}

WORD __fastcall ITEMSChooseMagicAffixClassic(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced);
WORD __fastcall ITEMSChooseMagicAffixEx(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced, int nAutoGroup);

WORD __fastcall ITEMSChooseNormalMagicAffix(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced)
{
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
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

	ptItemModsDataTblDesc = (MAGICITEMMODSDATATBLDESC *)D2CommonItemTblsGetMagicAffixDesc();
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
	nRoll = ITEMSRandom((D2SEED *)D2CommonITEMSGetItemSeed(hItem), 2);
	wVersion = D2CommonITEMSDataGetVersion(hItem);
	if (nRoll || fForce)
	{
		nLevel = ITEMSMagicMin(ITEMSMagicMax(D2CommonITEMSGetLevelId(hItem) + 2, 1), 99);
		for (i = 0; i < nNum; i++)
		{
			ptMod = &ptModData[i];
			if (fSpawnable && !ptMod->spawnable)
				continue;
			if (ptMod->version > wVersion)
				continue;
			if (ptMod->level > nLevel)
				continue;
			if (!((BOOL (__stdcall *)(UNIT *, MAGICAFFIXTXT *))D2CommonITEMSModsTestMagicFitsRaw)(hItem, ptMod))
				continue;
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
		}
		if (nCount <= 0)
			return 0;
		{
			D2SEED *ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
			int nFindIndex = D2CommonSeedRand(ptSeed, nCount);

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
			D2CommonITEMSModsApply(0, NULL, hItem, ptChooseNode->ptStat, 0, 0);
	}
	return nIndex + 1;
}

static __inline BOOL ITEMSHasAffixGroup(UNIT *hItem, int nGroup)
{
	MAGICAFFIXTXT *ptMod;
	int i;

	for (i = 0; i < MAX_MODS; i++)
	{
		ptMod = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(D2CommonITEMSDataGetMagicPrefixAt(hItem, i));
		if (!ptMod)
			break;
		if (ptMod->group == nGroup)
			return TRUE;
	}
	for (i = 0; i < MAX_MODS; i++)
	{
		ptMod = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(D2CommonITEMSDataGetMagicSuffixAt(hItem, i));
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

	ptItemModsDataTblDesc = (MAGICITEMMODSDATATBLDESC *)D2CommonItemTblsGetMagicAffixDesc();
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
	nRoll = ITEMSRandom((D2SEED *)D2CommonITEMSGetItemSeed(hItem), 2);
	wVersion = D2CommonITEMSDataGetVersion(hItem);
	nTotal = 0;
	nTypeLevel = D2CommonITEMSGetTypeLevel(hItem);
	if (nRoll || fForce)
	{
		ptChoose = NULL;
		nLevel = D2CommonITEMSGetLevelId(hItem);
		ptStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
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
			if (!ptMod->rare && D2CommonITEMSDataGetModType(hItem) == 6)
				continue;
			if (!ptMod->rare && D2CommonITEMSDataGetModType(hItem) == 8)
				continue;
			if (!((BOOL (__stdcall *)(UNIT *, MAGICAFFIXTXT *))D2CommonITEMSModsTestMagicFitsRaw)(hItem, ptMod))
				continue;
			if (nAutoGroup && nAutoGroup != ptMod->group)
				continue;
			if (!ptMod->frequency)
				continue;
			if (ptMod->classspecific != 255 && D2CommonITEMSGetClassSpecific(hItem) != 7 && ptMod->classspecific != D2CommonITEMSGetClassSpecific(hItem))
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
			nRoll = ITEMSRandom((D2SEED *)D2CommonITEMSGetItemSeed(hItem), nTotal + 1);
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
			D2CommonITEMSModsApply(0, NULL, hItem, ptChoose, 0, 0);
	}
	return nChoose + 1;
}

WORD __fastcall ITEMSChooseMagicAffix(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nForced, int nAutoGroup)
{
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
		return ITEMSChooseMagicAffixEx(hItem, fSpawnable, fForce, fApply, fPrefix, nForced, nAutoGroup);
	return ITEMSChooseMagicAffixClassic(hItem, fSpawnable, fForce, fApply, fPrefix, nForced);
}

__inline BOOL __fastcall ITEMSMakeRareClassic(UNIT *hItem, ITEMCREATE *ptCreate);
WORD __fastcall ITEMSChooseRareAffixClassic(UNIT *hItem, BOOL fPrefix);
WORD __fastcall ITEMSChooseRareAffixEx(UNIT *hItem, BOOL fPrefix);

static __inline WORD ITEMSChooseRareAffix(UNIT *hItem, BOOL fPrefix)
{
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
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
	D2CommonITEMSDataSetRarePrefix(hItem, wPrefix);
	D2CommonITEMSDataSetRareSuffix(hItem, wSuffix);
	nPrefixIndex = 0;
	nSuffixIndex = 0;
	ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
	if (D2CommonITEMSGetType(hItem) == 58)
		nMods = D2CommonSeedRand(ptSeed, 2) + 3;
	else
		nMods = D2CommonSeedRand(ptSeed, 4) + 3;
	for (i = 0; i < nMods; i++)
	{
		if (fPrefixesDone && fSuffixesDone)
			break;
		if (fPrefixesDone)
			fSuffix = TRUE;
		else if (fSuffixesDone)
			fSuffix = FALSE;
		else
			fSuffix = D2CommonSeedNext(ptSeed) & 1;
		if (!fSuffix)
		{
#line 720
			D2ASSERT(nPrefixIndex < MAX_MODS);
			wMod = ITEMSChooseMagicAffixEx(hItem, TRUE, TRUE, FALSE, TRUE, ptCreate->anPrefix[nPrefixIndex], 0);
			if (wMod > 0)
			{
				D2CommonITEMSDataSetMagicPrefixAt(hItem, wMod, nPrefixIndex);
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
				D2CommonITEMSDataSetMagicSuffixAt(hItem, wMod, nSuffixIndex);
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
	D2CommonITEMSDataSetFlags(hItem, 16, 0);
	for (i = 0; i < MAX_MODS; i++)
	{
		ptMod = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(D2CommonITEMSDataGetMagicPrefixAt(hItem, i));
		if (ptMod)
			D2CommonITEMSModsApply(0, NULL, hItem, ptMod, 0, 0);
		ptMod = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(D2CommonITEMSDataGetMagicSuffixAt(hItem, i));
		if (ptMod)
			D2CommonITEMSModsApply(0, NULL, hItem, ptMod, 0, 0);
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

BOOL __fastcall ITEMSMakeRare(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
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

	ptItemModsDataTblDesc = (RAREITEMMODSDATATBLDESC *)D2CommonItemTblsGetRareAffixDesc();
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
		if (D2CommonITEMSModsTestRareFits(hItem, ptMod))
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (!nCount)
		return 0;
	{
		D2SEED *ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
		int nFindIndex = D2CommonSeedRand(ptSeed, nCount);

		ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
	}
	if (!ptChooseNode)
		return 0;
	return ptChooseNode->nIndex + 1;
}

#line 822
__inline BOOL __fastcall ITEMSMakeRareClassic(UNIT *hItem, ITEMCREATE *ptCreate)
{
	void *ptSeed;
	DWORD dwSide;
	DWORD nMods;
	int nPrefixes, nSuffixes, j;
	WORD wPrefix, wSuffix, wMod, wOld;

	wPrefix = ITEMSChooseRareAffix(hItem, TRUE);
	wSuffix = ITEMSChooseRareAffix(hItem, FALSE);
	if (!wPrefix || !wSuffix)
		return FALSE;
	D2CommonITEMSDataSetRarePrefix(hItem, wPrefix);
	D2CommonITEMSDataSetRareSuffix(hItem, wSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = D2CommonITEMSGetItemSeed(hItem);
	if (D2CommonITEMSGetType(hItem) == 58)
		nMods = D2CommonSeedRand(ptSeed, 2) + 3;
	else
		nMods = D2CommonSeedRand(ptSeed, 3) + 4;
	for (; nMods > 0; nMods--)
	{
		dwSide = D2CommonSeedNext(ptSeed) & 1;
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

					wOld = D2CommonITEMSDataGetMagicPrefixAt(hItem, j);
					ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(wMod);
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
						D2CommonITEMSDataSetMagicPrefixAt(hItem, 0, nPrefixes);
						break;
					}
				}
				else
				{
					D2CommonITEMSDataSetMagicPrefixAt(hItem, wMod, nPrefixes);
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

					wOld = D2CommonITEMSDataGetMagicSuffixAt(hItem, j);
					ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(wMod);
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
						D2CommonITEMSDataSetMagicSuffixAt(hItem, 0, nSuffixes);
						break;
					}
				}
				else
				{
					D2CommonITEMSDataSetMagicSuffixAt(hItem, wMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	if (!nPrefixes && !nSuffixes)
		return FALSE;
	D2CommonITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < MAX_MODS; j++)
	{
		MAGICAFFIXTXT *ptOld;

		ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(D2CommonITEMSDataGetMagicPrefixAt(hItem, j));
		if (ptOld)
			D2CommonITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(D2CommonITEMSDataGetMagicSuffixAt(hItem, j));
		if (ptOld)
			D2CommonITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

#line 959
WORD __fastcall ITEMSChooseRareAffixEx(UNIT *hItem, BOOL fPrefix)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	RAREAFFIXTXT *ptModData;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptItemModsDataTblDesc = (RAREITEMMODSDATATBLDESC *)D2CommonItemTblsGetRareAffixDesc();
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
		if (D2CommonITEMSModsTestRareFits(hItem, ptMod))
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (!nCount)
		return 0;
	{
		D2SEED *ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
		int nFindIndex = D2CommonSeedRand(ptSeed, nCount);

		ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
	}
	if (!ptChooseNode)
		return 0;
	return ptChooseNode->nIndex + 1;
}

BOOL __fastcall ITEMSMakeCrafted(UNIT *hItem, ITEMCREATE *ptCreate)
{
	void *ptSeed;
	DWORD dwSide;
	DWORD nMods;
	int nPrefixes, nSuffixes, j;
	int nMin;
	WORD wPrefix, wSuffix, wMod, wOld;

	wPrefix = ITEMSChooseRareAffix(hItem, TRUE);
	wSuffix = ITEMSChooseRareAffix(hItem, FALSE);
	if (!wPrefix || !wSuffix)
		return FALSE;
	D2CommonITEMSDataSetRarePrefix(hItem, wPrefix);
	D2CommonITEMSDataSetRareSuffix(hItem, wSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = D2CommonITEMSGetItemSeed(hItem);
	nMin = 1;
	if (ptCreate->nLevel > 30)
		nMin = 2;
	if (ptCreate->nLevel > 50)
		nMin = 3;
	if (ptCreate->nLevel > 70)
		nMin = 4;
	nMods = D2CommonSeedRand(ptSeed, 5);
	nMods = ITEMSMagicMax(nMin, (int)nMods);
	for (; nMods > 0; nMods--)
	{
		dwSide = D2CommonSeedNext(ptSeed) & 1;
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

					wOld = D2CommonITEMSDataGetMagicPrefixAt(hItem, j);
					ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(wMod);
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
						D2CommonITEMSDataSetMagicPrefixAt(hItem, 0, nPrefixes);
						break;
					}
				}
				else
				{
					D2CommonITEMSDataSetMagicPrefixAt(hItem, wMod, nPrefixes);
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

					wOld = D2CommonITEMSDataGetMagicSuffixAt(hItem, j);
					ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(wOld);
					if (ptOld)
					{
						MAGICAFFIXTXT *ptNew;

						ptNew = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(wMod);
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
						D2CommonITEMSDataSetMagicSuffixAt(hItem, 0, nSuffixes);
						break;
					}
				}
				else
				{
					D2CommonITEMSDataSetMagicSuffixAt(hItem, wMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	D2CommonITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < MAX_MODS; j++)
	{
		MAGICAFFIXTXT *ptOld;

		ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(D2CommonITEMSDataGetMagicPrefixAt(hItem, j));
		if (ptOld)
			D2CommonITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(D2CommonITEMSDataGetMagicSuffixAt(hItem, j));
		if (ptOld)
			D2CommonITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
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

	ptBookModsDataTblDesc = (BOOKITEMMODSDATATBLDESC *)D2CommonItemTblsGetBookDesc();
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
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
	wVersion = D2CommonITEMSDataGetVersion(hItem);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1148
	D2ASSERT(ptItemStats);
	dwCode = ptItemStats->code;
	nLevel = D2CommonITEMSGetLevelId(hItem);
	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)D2CommonItemTblsGetSetItemDesc();
#line 1153
	D2ASSERT(ptDataTblDesc);
	for (i = 0; i < (int)ptDataTblDesc->nSize; i++)
	{
		ptSetMods = (SETITEMSTXT *)D2CommonItemTblsGetSetItem(i);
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
	nRoll = ITEMSRandom((D2SEED *)D2CommonITEMSGetItemSeed(hItem), nTotal);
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
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, nRow);
	D2CommonITEMSDataSetFlags(hItem, 16, 0);
	ptSetMods = (SETITEMSTXT *)D2CommonItemTblsGetSetItem(nSet);
	D2CommonITEMSModsApply(4, NULL, hItem, ptSetMods, atChoices[i].nItem, 0);
	return TRUE;
}

BOOL __fastcall ITEMSMakeSetClassic(UNIT *hItem);

BOOL __fastcall ITEMSMakeSet(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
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

	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)D2CommonItemTblsGetSetItemDesc();
#line 1223
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1226
	D2ASSERT(ptItemStats);
	dwSeed = D2CommonSeedGetLow(D2CommonITEMSGetItemSeed(hItem));
	wVersion = D2CommonITEMSDataGetVersion(hItem);
	nDurability = D2CommonStatsUnitGetValue(hItem, 72);
	nMaxDurability = D2CommonStatsUnitGetBaseValue(hItem, 73);
	D2CommonStatsUnitSetValue(hItem, 72, ITEMSMagicMin(nDurability * 2, 255));
	D2CommonStatsUnitSetValue(hItem, 73, ITEMSMagicMin(nMaxDurability * 2, 255));
	nItem = -1;
	nSet = -1;
	for (i = 0; i < (int)ptDataTblDesc->nSize; i++)
	{
		ptSetMods = (SETITEMSTXT *)D2CommonItemTblsGetSetItem(i);
		if (ptSetMods->version >= 100)
			break;
	}
	nSets = i;
	dwStart = ITEMSRandom((D2SEED *)D2CommonITEMSGetItemSeed(hItem), nSets);
	for (i = 0; i < nSets; i++)
	{
		nIndex = (i + dwStart) % nSets;
		ptSetMods = (SETITEMSTXT *)D2CommonItemTblsGetSetItem(nIndex);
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
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, nSet);
		D2CommonITEMSDataSetFlags(hItem, 16, 0);
		ptSetMods = (SETITEMSTXT *)D2CommonItemTblsGetSetItem(nSet);
		D2CommonITEMSModsApply(4, NULL, hItem, ptSetMods, nItem, 0);
		return TRUE;
	}
	D2CommonSeedSet(D2CommonITEMSGetItemSeed(hItem), dwSeed);
	return FALSE;
}

BOOL __fastcall ITEMSMakeHiQualityEx(UNIT *hItem, ITEMCREATE *ptCreate);

BOOL __fastcall ITEMSMakeHiQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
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

	ptDataTblDesc = (HIQUALITYITEMMODSDATATBLDESC *)D2CommonItemTblsGetQualityItemDesc();
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (!ptDataTblDesc || !ptItemStats)
		return FALSE;
	nCount = ptDataTblDesc->nSize;
	memset(abTried, 0, sizeof(abTried));
	if (D2CommonITEMSGetTypeThrowable(hItem) || ptItemStats->nodurability)
		nCount = 4;
	for (;;)
	{
		nIndex = ITEMSRandom((D2SEED *)D2CommonITEMSGetItemSeed(hItem), nCount);
		pbTried = &abTried[nIndex];
		if (*pbTried)
			continue;
		ptHiqualityMods = (struct QUALITYITEMSTXT *)D2CommonItemTblsGetQualityItem(nIndex);
		if (!ptHiqualityMods)
			return FALSE;
		if (D2CommonITEMSModsTestQualityFits(hItem, ptHiqualityMods))
			break;
		*pbTried = 1;
		if (!ITEMSAnyUntried(abTried, nCount))
			return FALSE;
	}
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, nIndex);
	D2CommonITEMSModsApply(1, NULL, hItem, ptHiqualityMods, 0, 0);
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

	ptDataTblDesc = (LOWQUALITYITEMMODSDATATBLDESC *)D2CommonItemTblsGetLowQualityItemDesc();
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (!ptDataTblDesc)
		return FALSE;
	if (!ptItemStats)
		return FALSE;
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	fResult = FALSE;
	if (D2CommonITEMSTestTypeHasDurability(hItem))
	{
		ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats)
		{
			dwMaxDurability = ptItemStats->durability / 3;
			if (!dwMaxDurability)
				dwMaxDurability = 1;
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2) + dwMaxDurability / 2;
			if (dwDurability <= 0)
				dwDurability = 1;
			D2CommonStatsUnitSetValue(hItem, 72, dwDurability);
			D2CommonStatsUnitSetValue(hItem, 73, dwMaxDurability);
		}
	}
	if (D2CommonITEMSIsA(hItem, 45))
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
	else if (D2CommonITEMSIsA(hItem, 50))
	{
		nDefense = D2CommonStatsUnitGetBaseValue(hItem, 31) * 75 / 100;
		if (nDefense <= 0)
			nDefense = 1;
		D2CommonStatsUnitSetValue(hItem, 31, nDefense);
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

	ptDataTblDesc = (LOWQUALITYITEMMODSDATATBLDESC *)D2CommonItemTblsGetLowQualityItemDesc();
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (!ptDataTblDesc)
		return FALSE;
	if (!ptItemStats)
		return FALSE;
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	fResult = FALSE;
	if (D2CommonITEMSTestTypeHasDurability(hItem))
	{
		ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats)
		{
			dwMaxDurability = ITEMSPercent(ptItemStats->durability, 33, 1);
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2) + dwMaxDurability / 2;
			if (dwDurability <= 0)
				dwDurability = 1;
			D2CommonStatsUnitSetValue(hItem, 72, dwDurability);
			D2CommonStatsUnitSetValue(hItem, 73, dwMaxDurability);
		}
	}
	if (D2CommonITEMSIsA(hItem, 45))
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
	else if (D2CommonITEMSIsA(hItem, 50))
	{
		nDefense = D2CommonStatsUnitGetBaseValue(hItem, 31) * 75 / 100;
		if (nDefense <= 0)
			nDefense = 1;
		D2CommonStatsUnitSetValue(hItem, 31, nDefense);
		fResult = TRUE;
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return fResult;
}

BOOL __fastcall ITEMSMakeLowQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeLowQualityEx(hItem, ptCreate);
	return ITEMSMakeLowQualityClassic(hItem, ptCreate);
}

#define UNIT_ITEM			4
UNIT *__fastcall SUnitGetNextInList(UNIT *ptUnit);
void __fastcall SUnitFree(GAME *ptGame, UNIT *ptUnit);
#line 3813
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
