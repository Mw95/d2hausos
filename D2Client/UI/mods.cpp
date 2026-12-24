/* The statement logic of UIModsWriteStatLines, UIModsWriteModLine, UIModsCalcShownValue, UIModsTestGroup, UIModsGetMonType, UIModsWriteRuneMods, UIModsWriteGemMods, UIModsWriteSetBonusLines and UIModsWriteSkillLines follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UI\\mods.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "D2Macros.h"

#define ITEMTYPE_GEM		20
#define ITEMTYPE_SOCKETFILLER_TYPE	53
#define ITEMTYPE_RUNE		74

struct MODSTAT
{
 	int			nStat;
 	int			nType;
 	WORD		wPositive;
 	WORD		wNegative;
 	DWORD		nOrder;
};

struct MODRANGE
{
 	int			nMin;
 	int			nMax;
 	int			nLength;
 	int			nCount;
 	BOOL		fBoth;
 	BOOL		fDone;
};

struct MODENTRY
{
	WORD		nLayer;
	WORD		nStat;
	int			nValue;
};

static MODSTAT sgatModStats[143] =
{
	{ -1, 3 },
	{ 91, 4, 3532, 3532, 2 },
	{ 252, 11, 21241, 21241, 0 },
	{ 253, 3, 21243, 21243, 0 },
	{ 75, 2, 3507, 3507, 2 },
	{ 254, 3, 21239, 21239, 0 },
	{ 125, 3, 3575, 3575, 0 },
	{ 89, 1, 3530, 3530, 1 },
	{ 240, 7, 11033, 11033, 1 },
	{ 80, 2, 11033, 11033, 1 },
	{ 239, 7, 11032, 11032, 1 },
	{ 79, 2, 11032, 11032, 1 },
	{ 114, 2, 3545, 3545, 1 },
	{ 238, 9, 3494, 3494, 2 },
	{ 128, 3, 3534, 3534, 2 },
	{ 78, 3, 3494, 3494, 2 },
	{ 139, 1, 3603, 3603, 1 },
	{ 138, 1, 3580, 3580, 1 },
	{ 155, 2, 11037, 11037, 1 },
	{ 110, 2, 3542, 3542, 2 },
	{ 118, 3, 3550, 3550, 0 },
	{ 153, 3, 3600, 3600, 0 },
	{ 35, 3, 3518, 3518, 2 },
	{ 34, 3, 3519, 3519, 2 },
	{ 148, 2, 3587, 3587, 2 },
	{ 144, 2, 3583, 3583, 2 },
	{ 142, 2, 3581, 3581, 2 },
	{ 146, 2, 3585, 3585, 2 },
	{ 236, 6, 10046, 10046, 1 },
	{ 145, 1, 3584, 3584, 1 },
	{ 234, 6, 3588, 3588, 1 },
	{ 149, 1, 3588, 3588, 1 },
	{ 235, 6, 3582, 3582, 1 },
	{ 143, 1, 3582, 3582, 1 },
	{ 147, 1, 3586, 3586, 1 },
	{ 233, 7, 3486, 3486, 2 },
	{ 45, 4, 3486, 3486, 2 },
	{ 232, 7, 3484, 3484, 2 },
	{ 41, 4, 3484, 3484, 2 },
	{ 230, 7, 3483, 3483, 2 },
	{ 43, 4, 3483, 3483, 2 },
	{ 231, 7, 3482, 3482, 2 },
	{ 39, 4, 3482, 3482, 2 },
	{ 37, 4, 3485, 3485, 2 },
	{ 36, 2, 3519, 3519, 2 },
	{ 46, 4, 3599, 3599, 1 },
	{ 42, 4, 3597, 3597, 1 },
	{ 44, 4, 3596, 3596, 1 },
	{ 40, 4, 3595, 3595, 1 },
	{ 38, 4, 3598, 3598, 1 },
	{ 241, 7, 3544, 3544, 2 },
	{ 28, 2, 3544, 3544, 2 },
	{ 154, 2, 10020, 10020, 1 },
	{ 242, 6, 10001, 3578, 1 },
	{ 11, 1, 10001, 3578, 1 },
	{ 27, 2, 3555, 3555, 2 },
	{ 217, 6, 3477, 3477, 1 },
	{ 77, 2, 3506, 3506, 2 },
	{ 9, 1, 3477, 3477, 1 },
	{ 74, 1, 3510, 3521, 2 },
	{ 216, 6, 3493, 3493, 1 },
	{ 76, 2, 3505, 3505, 2 },
	{ 7, 1, 3493, 3493, 1 },
	{ 222, 6, 3476, 3476, 1 },
	{ 1, 1, 3476, 3476, 1 },
	{ 223, 6, 3475, 3475, 1 },
	{ 3, 1, 3475, 3475, 1 },
	{ 221, 6, 3474, 3474, 1 },
	{ 2, 1, 3474, 3474, 1 },
	{ 220, 6, 3473, 3473, 1 },
	{ 0, 1, 3473, 3473, 1 },
	{ 32, 1, 3601, 3601, 1 },
	{ 33, 1, 3602, 3602, 1 },
	{ 31, 1, 3481, 3481, 1 },
	{ 214, 6, 3481, 3481, 1 },
	{ 215, 8, 3520, 3520, 1 },
	{ 16, 4, 3520, 3520, 1 },
	{ 120, 1, 3552, 3552, 1 },
	{ 81, 3, 3497, 3497, 0 },
	{ 150, 2, 11036, 11036, 2 },
	{ 134, 12, 3536, 3536, 2 },
	{ 112, 5, 11034, 11034, 2 },
	{ 113, 12, 11038, 11038, 2 },
	{ 117, 3, 3549, 3549, 0 },
	{ 248, 6, 3577, 3577, 1 },
	{ 135, 2, 3537, 3537, 1 },
	{ 250, 7, 3591, 3591, 1 },
	{ 141, 2, 3591, 3591, 1 },
	{ 247, 6, 3537, 3537, 1 },
	{ 136, 2, 3577, 3577, 1 },
	{ 60, 2, 3524, 3524, 1 },
	{ 62, 2, 3523, 3523, 1 },
	{ 229, 6, 3556, 3556, 1 },
	{ 58, 1, 3556, 3556, 1 },
	{ 57, 1, 3557, 3557, 1 },
	{ 59, 1, 3557, 3557, 1 },
	{ 226, 6, 3491, 3491, 1 },
	{ 55, 1, 3491, 3491, 1 },
	{ 54, 1, 3492, 3492, 1 },
	{ 228, 6, 3489, 3489, 1 },
	{ 51, 1, 3489, 3489, 1 },
	{ 50, 1, 3490, 3490, 1 },
	{ 227, 6, 3487, 3487, 1 },
	{ 49, 1, 3487, 3487, 1 },
	{ 48, 1, 3488, 3488, 1 },
	{ 52, 1, 3618, 3618, 1 },
	{ 53, 1, 3618, 3618, 1 },
	{ 246, 6, 3559, 3559, 1 },
	{ 124, 1, 3559, 3559, 1 },
	{ 244, 8, 3554, 3554, 1 },
	{ 122, 4, 3554, 3554, 1 },
	{ 245, 6, 3558, 3558, 1 },
	{ 123, 1, 3558, 3558, 1 },
	{ 243, 8, 3553, 3553, 1 },
	{ 121, 4, 3553, 3553, 1 },
	{ 224, 6, 3480, 3480, 1 },
	{ 19, 1, 3480, 3480, 1 },
	{ 225, 7, 11035, 11035, 1 },
	{ 119, 2, 11035, 11035, 1 },
	{ 116, 2, 3589, 3589, 1 },
	{ 115, 3, 3547, 3547, 0 },
	{ 249, 6, 3579, 3579, 1 },
	{ 137, 1, 3579, 3579, 1 },
	{ 111, 1, 3576, 3576, 2 },
	{ 24, 1, 3478, 3478, 1 },
	{ 23, 1, 3479, 3479, 1 },
	{ 218, 6, 3478, 3478, 1 },
	{ 22, 1, 3478, 3478, 1 },
	{ 21, 1, 3479, 3479, 1 },
	{ 219, 8, 3508, 3508, 1 },
	{ 17, 3, 3508, 3508, 0 },
	{ 18, 3, 3509, 3509, 0 },
	{ 157, 3, 3608, 3608, 0 },
	{ 156, 3, 3607, 3607, 0 },
	{ 158, 3, 3609, 3609, 0 },
	{ 20, 2, 3531, 3531, 1 },
	{ 102, 2, 3573, 3573, 1 },
	{ 99, 2, 3564, 3564, 1 },
	{ 105, 2, 3570, 3570, 1 },
	{ 93, 2, 3561, 3561, 1 },
	{ 96, 2, 3567, 3567, 1 },
	{ 126, 1, 3533, 3533, 1 },
	{ 127, 1, 3535, 3535, 1 },
};
static int sgnModStats = 143;
static MODSTAT sgatModWeaponClasses[6] =
{
	{ 0, 1, 3498, 3498, 2 },
	{ 1, 1, 3500, 3500, 2 },
	{ 2, 1, 3499, 3499, 2 },
	{ 3, 1, 3501, 3501, 2 },
	{ 9, 1, 3502, 3502, 2 },
	{ 7, 1, 3503, 3503, 2 },
};
static DWORD sgnModWeaponClasses = 6;
static const WORD sgawModPeriodStrings[4] = { 21235, 21237, 21234, 21236 };
static const DWORD sgadwModsSetStates[6] = { 165, 166, 167, 168, 169, 170 };
static const int sgcanModsSetItemCount[64] =
{
	0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
	1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
};

BOOL __fastcall UIModsWriteModLine(UNIT *ptItem, STATLIST *ptList, int nStat, int nLayer, int nValue, Unicode *pwszOut);
static inline void UIModsReadRanges(UNIT *hUnit, STATLIST *hList, MODRANGE *atRange);
static int __fastcall UIModsWriteRangeLine(MODRANGE *ptRange, int nStat, Unicode *pwszText);

static __inline D2POOLSYSTEM *UnitReadMemPool(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	return ptUnit->ptMemPool;
}

PTMONTYPETXT UIModsGetMonType(int nRow)
{
	if (nRow >= 0 && nRow < sgptDataTables->nNumMonProps)
		return &sgptDataTables->ptMonTypeTxt[nRow];
	return sgptDataTables->ptMonTypeTxt;
}

/* STAND-IN: dead function: live until 1.09d (the skill lines of an item); 1.10 calls it no more. Evidence: D2Common's import order (#11010 and #11270 are named here first); 1.14d has it at this place */
void __fastcall UIModsWriteSkillLines(UNIT *ptItem, Unicode *pwszText, int nMax, DWORD dwFlag, int nStat)
{
	Unicode wszLine[128];
	Unicode wszValue[128];
	char szNumber[11];
	MODENTRY atSkills[128];
	const Unicode *pwszEnd, *pwszPlus, *pwszTo, *pwszSpace;
	const Unicode *pwszSkill;
	const CHARSTATSTXT *ptClass;
	int nSkill;
	int nLevels;
	int nPlayerClass;
	int nSkills;
	int i;

	pwszEnd = StrGetStringByIndex(3998);
	pwszPlus = StrGetStringByIndex(4002);
	pwszTo = StrGetStringByIndex(4003);
	pwszSpace = StrGetStringByIndex(3995);
	nSkills = StatsUnitGetStatEntries(ptItem, nStat, atSkills, 128);
	for (i = 0; i < nSkills; i++)
	{
		wszValue[0] = wszLine[0] = 0;
		nSkill = atSkills[i].nLayer;
		nLevels = atSkills[i].nValue;
		pwszSkill = StrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 0));
		Unicode wszNumber[10];
		SStrPrintf(szNumber, 10, "%i", nLevels);
		Unicode::toUnicode(wszNumber, szNumber, 9);
		if (nLevels > 0)
		{
			Unicode::strcpy(wszValue, pwszPlus);
			Unicode::strcat(wszValue, wszNumber);
		}
		else
			Unicode::strcpy(wszValue, wszNumber);
		Unicode::strcpy(wszLine, wszValue);
		Unicode::strcat(wszLine, pwszSpace);
		Unicode::strcat(wszLine, pwszTo);
		Unicode::strcat(wszLine, pwszSpace);
		Unicode::strcat(wszLine, pwszSkill);
		if (nStat == 107)
		{
			Unicode::strcat(wszLine, pwszSpace);
			nPlayerClass = NUM_PLAYERCLASS;
			if (SkillsGetPlayerClass(nSkill, &nPlayerClass))
			{
				if (nPlayerClass < 0 || nPlayerClass >= NUM_PLAYERCLASS || (ptClass = DataTblsGetCharStats(nPlayerClass)) == NULL)
				{
					Unicode::strcat(wszLine, pwszEnd);
					Unicode::strcat(pwszText, wszLine);
					return;
				}
				Unicode::strcat(wszLine, StrGetStringByIndex(ptClass->StrClassOnly));
			}
		}
		Unicode::strcat(wszLine, pwszEnd);
		Unicode::strcat(pwszText, wszLine);
	}
}

static inline void UIModsWeaponClass(UNIT *ptItem, Unicode *pwszText)
{
	Unicode wszLine[128];
	Unicode wszValue[128];
	char szNumber[11];
	const Unicode *pwszEnd, *pwszSpace, *pwszPlus;
	const Unicode *pwszName;
	const MODSTAT *ptMod;
	DWORD dwClass;
	int nValue;
	DWORD i;

	pwszEnd = StrGetStringByIndex(3998);
	pwszSpace = StrGetStringByIndex(3995);
	pwszPlus = StrGetStringByIndex(4002);
	dwClass = ITEMSDataGetUniqueOrSetRow(ptItem);
	for (i = 0; i < sgnModWeaponClasses; i++)
	{
		ptMod = &sgatModWeaponClasses[i];
		if ((DWORD)ptMod->nStat != dwClass)
			continue;
		wszLine[0] = 0;
		wszValue[0] = 0;
		nValue = StatsUnitGetValue(ptItem, 71, 0);
		if (ptMod->nStat == 8 || ptMod->nStat == 9)
			nValue >>= 8;
		if (ptMod->nStat == 6 || ptMod->nStat == 7)
			nValue >>= 8;
		if (ptMod->nStat == 10 || ptMod->nStat == 11)
			nValue >>= 8;
		pwszName = NULL;
		if (nValue > 0)
			pwszName = StrGetStringByIndex(ptMod->wPositive);
		else if (nValue < 0)
			pwszName = StrGetStringByIndex(ptMod->wNegative);
		if (!nValue)
			continue;
		Unicode wszNumber[10];
		SStrPrintf(szNumber, 10, "%i", nValue);
		Unicode::toUnicode(wszNumber, szNumber, 9);
		switch (ptMod->nType)
		{
		case 1:
			if (nValue > 0)
			{
				Unicode::strcpy(wszValue, pwszPlus);
				Unicode::strcat(wszValue, wszNumber);
			}
			else if (nValue < 0)	/* FIT: both arms alike; equal with the compilers of 1.09d and 1.10 */
				Unicode::strcpy(wszValue, wszNumber);
			else
				Unicode::strcpy(wszValue, wszNumber);
			if (ptMod->nOrder == 2)
			{
				Unicode::strcpy(wszLine, pwszName);
				Unicode::strcat(wszLine, pwszSpace);
				Unicode::strcat(wszLine, wszValue);
			}
			else
			{
#line 317
				D2ASSERT(0);
			}
			break;
		default:
#line 321
			D2ASSERT(0);
		}
		Unicode::strcat(wszLine, pwszEnd);
		Unicode::strcat(pwszText, wszLine);
	}
}

Unicode * __fastcall UIModsWriteUndeadDamageLine(UNIT *ptItem, Unicode *pwszText, int nMax)
{
	Unicode wszLine[128];
	char szNumber[11];
	const Unicode *pwszPlus, *pwszEnd, *pwszSpace, *pwszPercent;

	pwszPlus = StrGetStringByIndex(4002);
	pwszEnd = StrGetStringByIndex(3998);
	pwszSpace = StrGetStringByIndex(3995);
	pwszPercent = StrGetStringByIndex(4001);
	Unicode wszNumber[10];
	SStrPrintf(szNumber, 10, "%i", 50);
	Unicode::toUnicode(wszNumber, szNumber, 9);
	Unicode::strcat(wszLine, pwszPlus);
	Unicode::strcat(wszLine, wszNumber);
	Unicode::strcat(wszLine, pwszPercent);
	Unicode::strcat(wszLine, pwszSpace);
	Unicode::strcat(wszLine, StrGetStringByIndex(3554));
	Unicode::strcat(wszLine, pwszEnd);
	return Unicode::strcat(pwszText, wszLine);
}

void __fastcall UIModsWriteRuneMods(UNIT *hItem, GEMSTXT *ptGemMods, int nApplyType, Unicode *pwszText, int nMax, const Unicode *pwszInsert)
{
	STATLIST *ptList;
	Unicode *pwLast;

	ITEMSModsApply(5, NULL, hItem, ptGemMods, nApplyType, FALSE);
	Unicode wszMods[1024];
	wszMods[0] = 0;
	UIModsWriteItemStatLines(hItem, wszMods, nMax, TRUE, pwszInsert);
	Unicode::strcat(pwszText, wszMods);
	ptList = StatsGetListWithStateOrFlag(hItem, 0, 64);
	if (ptList)
	{
		StatsUnitUnlinkList(hItem, ptList);
		StatsListFree(ptList);
	}
	pwLast = &pwszText[Unicode::strlen(pwszText) - 1];
	if (*pwLast == '\n')
		pwszText[Unicode::strlen(pwszText) - 1].wUnit = 0;
}

__inline void __fastcall UIModsWriteGemMods(UNIT *hItem, GEMSTXT *ptGemMods, int nApplyType, Unicode *pwszText, int nMax, const Unicode *pwszInsert)	/* FIT: `__inline`, so that no copy is left; the word is chosen for the fold order, external fits as well */
{
	STATLIST *ptList;
	Unicode *pwLast;

	ITEMSModsApply(2, NULL, hItem, ptGemMods, nApplyType, FALSE);
	UIModsWriteItemStatLines(hItem, pwszText, nMax, FALSE, pwszInsert);
	ptList = StatsGetListWithStateOrFlag(hItem, 0, 64);
	if (ptList)
	{
		StatsUnitUnlinkList(hItem, ptList);
		StatsListFree(ptList);
	}
	pwLast = &pwszText[Unicode::strlen(pwszText) - 1];
	if (*pwLast == '\n')
		pwszText[Unicode::strlen(pwszText) - 1].wUnit = 0;
}

void __fastcall UIModsWriteGemEffectText(UNIT *hItem, Unicode *pwszText, int nMax)
{
	Unicode wszName[256];
	const ITEMSTXT *ptItemStats;
	GEMSTXT *ptGemMods;

#line 538
	D2ASSERT(ITEMSIsA(hItem, ITEMTYPE_SOCKETFILLER_TYPE));
	ptItemStats = (const ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(hItem));
#line 540
	D2ASSERT(ptItemStats);
	pwszText[0].wUnit = 0;
	if (ITEMSIsA(hItem, ITEMTYPE_GEM))
	{
		ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
#line 547
		D2ASSERT(ptGemMods);
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, StrGetStringByIndex(11074));
		Unicode::strcat(wszName, StrGetStringByIndex(3995));
		UIModsWriteGemMods(hItem, ptGemMods, 2, pwszText, nMax, wszName);
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, StrGetStringByIndex(11073));
		Unicode::strcat(wszName, StrGetStringByIndex(3995));
		UIModsWriteGemMods(hItem, ptGemMods, 1, pwszText, nMax, wszName);
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, StrGetStringByIndex(11076));
		Unicode::strcat(wszName, StrGetStringByIndex(3995));
		UIModsWriteGemMods(hItem, ptGemMods, 1, pwszText, nMax, wszName);
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, StrGetStringByIndex(11075));
		Unicode::strcat(wszName, StrGetStringByIndex(3995));
		UIModsWriteGemMods(hItem, ptGemMods, 0, pwszText, nMax, wszName);
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_RUNE))
	{
		ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
#line 581
		D2ASSERT(ptGemMods);
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, StrGetStringByIndex(11074));
		Unicode::strcat(wszName, StrGetStringByIndex(3995));
		UIModsWriteRuneMods(hItem, ptGemMods, 2, pwszText, nMax, wszName);
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, StrGetStringByIndex(11073));
		Unicode::strcat(wszName, StrGetStringByIndex(3995));
		UIModsWriteRuneMods(hItem, ptGemMods, 1, pwszText, nMax, wszName);
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, StrGetStringByIndex(11076));
		Unicode::strcat(wszName, StrGetStringByIndex(3995));
		UIModsWriteRuneMods(hItem, ptGemMods, 1, pwszText, nMax, wszName);
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, StrGetStringByIndex(11075));
		Unicode::strcat(wszName, StrGetStringByIndex(3995));
		UIModsWriteRuneMods(hItem, ptGemMods, 0, pwszText, nMax, wszName);
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
		Unicode::strcat(pwszText, StrGetStringByIndex(3998));
	}
}

void __fastcall UIModsWriteStatLines(UNIT *hUnit, Unicode *pwszOut, int nMax, BOOL fItem, int nState, int nState2, DWORD dwFlag, BOOL fNewLines)
{
	Unicode wszLine[128];
	Unicode wszDamage[128];
	MODRANGE atRange[7];
	const Unicode *pwszEnd, *pwszSpace, *pwszComma;
	const Unicode *pwszText;
	const ITEMSTXT *ptItemStats;
	STATLIST *hList;
	STATLIST *ptList;
	void *ptNode;
	UNIT *hOther;
	BOOL fWritten;
	int nEntries;
	int nStat, nLayer, nValue;
	int i, j;

	if (ITEMSGetType(hUnit) == 11)
	{
		UIModsWeaponClass(hUnit, pwszOut);
		return;
	}
	ptList = StatsGetListWithStateAndFlag(hUnit, nState, dwFlag);
	if (!ptList)
		return;
	hList = StatsAllocList(UnitReadMemPool(hUnit), 0, 0, UnitGetType(hUnit), UnitGetId(hUnit));
	StatsListAddToList(hList, ptList);
	if (nState2)
	{
		ptList = StatsGetListWithStateAndFlag(hUnit, nState2, dwFlag);
		if (ptList)
			StatsListAddToList(hList, ptList);
	}
	if (UnitGetType(hUnit) == UNIT_ITEM && hUnit->ptInventory)
	{
		ptNode = INVENTORYGetCategoryListHead(hUnit->ptInventory);
		while (ptNode)
		{
			hOther = INVENTORYNodeGetKeyA(ptNode);
			if (!hOther)
				break;
			ptNode = (void *)INVENTORYNodeGetNext(ptNode);
			ptList = StatsGetListWithStateAndFlag(hOther, nState, dwFlag);
			if (ptList)
				StatsListAddToList(hList, ptList);
		}
	}
	pwszEnd = StrGetStringByIndex(3998);
	pwszSpace = StrGetStringByIndex(3995);
	pwszComma = StrGetStringByIndex(3852);
	if (fItem && ITEMSIsA(hUnit, 57) && !StatsGetTotalValue(hUnit, 122, 0))
	{
		UIModsWriteUndeadDamageLine(hUnit, wszDamage, 128);
		Unicode::strcat(pwszOut, wszDamage);
	}
	UIModsReadRanges(hUnit, hList, atRange);
	fWritten = FALSE;
	for (i = 0; i < sgptDataTables->nNumDescStats; i++)
	{
		MODENTRY atEntries[511];
		nStat = sgptDataTables->pnDescStats[i];
		if (nStat < 0 || nStat >= sgptDataTables->nNumStats)
			continue;
		nEntries = StatsListGetStatEntries(hList, nStat, atEntries, 511);
		for (j = 0; j < nEntries; j++)
		{
			nValue = atEntries[j].nValue;
			nLayer = atEntries[j].nLayer;
			if (!nValue)
				continue;
			if (UIModsWriteRangeLine(atRange, nStat, pwszOut))
				continue;
			if (!UIModsWriteModLine(hUnit, hList, nStat, nLayer, nValue, wszLine))
				continue;
			switch (nStat)
			{
			case 23:
				if (StatsListGetValueA(hList, 21, 0))
					continue;
				break;
			case 24:
				if (StatsListGetValueA(hList, 22, 0))
					continue;
				break;
			}
			if (fNewLines)
				Unicode::strcat(wszLine, pwszEnd);
			if (fWritten && !fNewLines)
			{
				Unicode::strcat(pwszOut, pwszComma);
				Unicode::strcat(pwszOut, pwszSpace);
			}
			fWritten = TRUE;
			Unicode::strcat(pwszOut, wszLine);
		}
	}
	if (UnitGetType(hUnit) == UNIT_ITEM)
	{
		ptItemStats = (const ITEMSTXT *)ItemTblsGetItemStats(UnitGetClass(hUnit));
		if (!ptItemStats->nodurability && ptItemStats->durability && StatsUnitGetValue(hUnit, 152, 0) <= 0 && !StatsUnitCalcMaxDurability(hUnit))
		{
			pwszText = StrGetStringByIndex(21240);
			if (fWritten && !fNewLines)
			{
				Unicode::strcat(pwszOut, pwszComma);
				Unicode::strcat(pwszOut, pwszSpace);
			}
			UITextAppend(pwszOut, pwszText);
			if (fNewLines)
				UITextAppend(pwszOut, pwszEnd);
		}
	}
	StatsListFree(hList);
}

static inline void UIModsReadRanges(UNIT *hUnit, STATLIST *hList, MODRANGE *atRange)
{
	int nStat;
	int i;

	memset(atRange, 0, 7 * sizeof(MODRANGE));
	for (i = 0; i < sgnModStats; i++)
	{
		nStat = sgatModStats[i].nStat;
		if (nStat == -1)
			continue;
		switch (nStat)
		{
		case 48: atRange[4].nMin = StatsListGetValueA(hList, nStat, 0); break;
		case 49: atRange[4].nMax = StatsListGetValueA(hList, nStat, 0); break;
		case 50: atRange[3].nMin = StatsListGetValueA(hList, nStat, 0); break;
		case 51: atRange[3].nMax = StatsListGetValueA(hList, nStat, 0); break;
		case 52: atRange[6].nMin = StatsListGetValueA(hList, nStat, 0); break;
		case 53: atRange[6].nMax = StatsListGetValueA(hList, nStat, 0); break;
		case 54: atRange[2].nMin = StatsListGetValueA(hList, nStat, 0); break;
		case 55: atRange[2].nMax = StatsListGetValueA(hList, nStat, 0); break;
		case 57: atRange[5].nMin = StatsListGetValueA(hList, nStat, 0); break;
		case 58: atRange[5].nMax = StatsListGetValueA(hList, nStat, 0); break;
		case 59:
			atRange[5].nLength = StatsListGetValueA(hList, nStat, 0);
			atRange[5].nCount = StatsUnitGetValue(hUnit, 326, 0);
			break;
		case 21:
			atRange[0].nMin = StatsListGetValueA(hList, nStat, 0);
			if (!atRange[0].nMin)
				atRange[0].nMin = StatsListGetValueA(hList, 23, 0);
			break;
		case 22:
			atRange[0].nMax = StatsListGetValueA(hList, nStat, 0);
			if (!atRange[0].nMax)
				atRange[0].nMax = StatsListGetValueA(hList, 24, 0);
			break;
		case 18: atRange[1].nMin = StatsListGetValueA(hList, nStat, 0); break;
		case 17: atRange[1].nMax = StatsListGetValueA(hList, nStat, 0); break;
		}
	}
	for (i = 0; i < 7; i++)
	{
		if (atRange[i].nMin > 0 && atRange[i].nMax > 0)
			atRange[i].fBoth = TRUE;
	}
}

static inline int UIModsClampPeriod(int nPeriod)
{
	if (nPeriod <= 0)
		return 0;
	if (nPeriod >= 3)
		return 3;
	return nPeriod;
}

static inline int UIModsCalcShownValue(int nValue, const ITEMSTATCOSTTXT *ptStat, UNIT *ptItem, int nStat)
{
	const ITEMSTATCOSTTXT *ptBase;
	int nBase;

	if (ptStat->op >= 2 && ptStat->op <= 5)
	{
		nBase = ptStat->op_base;
		ptBase = DataTblsGetItemStatCost(nBase);
		if (ptBase == NULL)
			return 0;
		nBase = StatsUnitGetValue(UnitGetPlayer(), nBase, 0) >> ptBase->valshift;
		nValue = nBase * nValue >> ptStat->op_param;
	}
	nValue >>= ptStat->valshift;
	if (nStat == 122 && UnitGetType(ptItem) == UNIT_ITEM && ITEMSIsA(ptItem, 57))
		nValue += 50;
	return nValue;
}

static inline BOOL UIModsTestGroup(UNIT *ptItem, STATLIST *ptList, int nStat, int nShown, const ITEMSTATCOSTTXT *ptStat, BOOL *pfLast)
{
	const ITEMSTATCOSTTXT *ptOther;
	int i;

	if (!ptStat->dgrp)
		return FALSE;
	for (i = sgptDataTables->nNumStats - 1; i >= 0; i--)
	{
		ptOther = DataTblsGetItemStatCost(i);
		if (ptOther == NULL)
			return FALSE;
		if (ptStat->dgrp == ptOther->dgrp)
		{
			*pfLast = i == nStat;
			if (nShown != UIModsCalcShownValue(StatsListGetValueA(ptList, i, 0), ptOther, ptItem, i))
				return FALSE;
		}
	}
	return TRUE;
}

BOOL __fastcall UIModsWriteModLine(UNIT *ptItem, STATLIST *ptList, int nStat, int nLayer, int nValue, Unicode *pwszOut)
{
	char szNumber[10];
	const ITEMSTATCOSTTXT *ptStat;
	const Unicode *pwszText, *pwszPercent, *pwszSpace, *pwszPlus;
	int nFunc, nOrder;
	WORD wSecond;
	BOOL fLast, fGroup;

	pwszOut[0].wUnit = 0;
	ptStat = DataTblsGetItemStatCost(nStat);
	if (ptStat == NULL)
		return FALSE;
	nValue = UIModsCalcShownValue(nValue, ptStat, ptItem, nStat);
	fLast = TRUE;
	fGroup = UIModsTestGroup(ptItem, ptList, nStat, nValue, ptStat, &fLast);
	if (fGroup && !fLast)
		return FALSE;
	nFunc = ptStat->descfunc;
	nOrder = ptStat->descval;
	wSecond = ptStat->descstr2;
	if (fGroup)
	{
		nFunc = ptStat->dgrpfunc;
		nOrder = ptStat->dgrpval;
		wSecond = ptStat->dgrpstr2;
		if (nValue >= 0)
			pwszText = StrGetStringByIndex(ptStat->dgrpstrpos);
		else
			pwszText = StrGetStringByIndex(ptStat->dgrpstrneg);
	}
	else
	{
		if (nValue >= 0)
			pwszText = StrGetStringByIndex(ptStat->descstrpos);
		else
			pwszText = StrGetStringByIndex(ptStat->descstrneg);
	}
	SStrPrintf(szNumber, 10, "%i", nValue);
	Unicode wszNumber[10];
	Unicode::toUnicode(wszNumber, szNumber, 9);
	pwszPercent = StrGetStringByIndex(4001);
	pwszSpace = StrGetStringByIndex(3995);
	pwszPlus = StrGetStringByIndex(4002);
	switch (nFunc)
	{
	case 1:
	case 6:
	case 12:
		{
			Unicode wszValue[256];

			wszValue[0] = 0;
			if (nValue > 0)
			{
				if (nFunc == 12)
				{
					if (nValue > 1)
					{
						Unicode::strcpy(wszValue, pwszPlus);
						Unicode::strcat(wszValue, wszNumber);
					}
				}
				else
				{
					Unicode::strcpy(wszValue, pwszPlus);
					Unicode::strcat(wszValue, wszNumber);
				}
			}
			else
				Unicode::strcpy(wszValue, wszNumber);
			if (nOrder == 1)
			{
				Unicode::strcpy(pwszOut, wszValue);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, pwszText);
			}
			else if (nOrder == 2)
			{
				Unicode::strcpy(pwszOut, pwszText);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, wszValue);
			}
			break;
		}
	case 4:
	case 8:
		if (nOrder == 1)
		{
			if (nValue >= 0)
				Unicode::strcpy(pwszOut, pwszPlus);
			else
				pwszOut[0].wUnit = 0;
			Unicode::strcat(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszPercent);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszText);
		}
		else if (nOrder == 2)
		{
			Unicode::strcpy(pwszOut, pwszText);
			Unicode::strcat(pwszOut, pwszSpace);
			if (nValue >= 0)
				Unicode::strcat(pwszOut, pwszPlus);
			Unicode::strcat(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszPercent);
		}
		else
			Unicode::strcpy(pwszOut, pwszText);
		break;
	case 20:
	case 21:
		nValue = -nValue;
		SStrPrintf(szNumber, 10, "%i", nValue);
		Unicode::toUnicode(wszNumber, szNumber, 9);
		if (nOrder == 1)
		{
			if (nValue >= 0)
				Unicode::strcpy(pwszOut, pwszPlus);
			else
				pwszOut[0].wUnit = 0;
			Unicode::strcat(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszPercent);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszText);
		}
		else if (nOrder == 2)
		{
			Unicode::strcpy(pwszOut, pwszText);
			Unicode::strcat(pwszOut, pwszSpace);
			if (nValue >= 0)
				Unicode::strcat(pwszOut, pwszPlus);
			Unicode::strcat(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszPercent);
		}
		else
			Unicode::strcpy(pwszOut, pwszText);
		break;
	case 2:
	case 7:
		if (nOrder == 1)
		{
			Unicode::strcpy(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszPercent);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszText);
		}
		else if (nOrder == 2)
		{
			Unicode::strcpy(pwszOut, pwszText);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszPercent);
		}
		else
			Unicode::strcpy(pwszOut, pwszText);
		break;
	case 3:
	case 9:
		if (nOrder == 1)
		{
			Unicode::strcpy(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszText);
		}
		else if (nOrder == 2)
		{
			Unicode::strcpy(pwszOut, pwszText);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, wszNumber);
		}
		else
			Unicode::strcpy(pwszOut, pwszText);
		break;
	case 5:
	case 10:
		SStrPrintf(szNumber, 10, "%i", nValue * 100 / 128);
		Unicode::toUnicode(wszNumber, szNumber, 9);
		if (nOrder == 1)
		{
			Unicode::strcpy(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszPercent);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszText);
		}
		else if (nOrder == 2)
		{
			Unicode::strcpy(pwszOut, pwszText);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszPercent);
		}
		else
			Unicode::strcpy(pwszOut, pwszText);
		break;
	case 11:
		if (nValue > 0)
		{
			int nTime = 2500 / nValue;

			if (nTime <= 30)
			{
				const Unicode *pwszFormat = StrGetStringByIndex(21241);

				Unicode::sprintf(128, pwszOut, pwszFormat, 1);
			}
			else
			{
				const Unicode *pwszFormat = StrGetStringByIndex(21242);

				Unicode::sprintf(128, pwszOut, pwszFormat, 1, (nTime + 12) / 25);
			}
		}
		else
		{
			const Unicode *pwszFormat = StrGetStringByIndex(21241);

			Unicode::sprintf(128, pwszOut, pwszFormat, 25);
		}
		break;
	case 13:
		{
			Unicode wszValue[256];
			const CHARSTATSTXT *ptClass;
			const Unicode *pwszSkills;

			wszValue[0] = 0;
			if (nValue > 0)
			{
				Unicode::strcpy(wszValue, pwszPlus);
				Unicode::strcat(wszValue, wszNumber);
			}
			else if (nValue < 0)
				Unicode::strcpy(wszValue, wszNumber);
			else
				return FALSE;
			ptClass = DataTblsGetCharStats(nLayer);
			if (ptClass == NULL)
				return FALSE;
			pwszSkills = StrGetStringByIndex(ptClass->StrAllSkills);
			if (nOrder == 1)
			{
				Unicode::strcpy(pwszOut, wszValue);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, pwszSkills);
			}
			else if (nOrder == 2)
			{
				Unicode::strcpy(pwszOut, pwszSkills);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, wszValue);
			}
			break;
		}
	case 14:
		{
			int nClass = nLayer >> 3;
			int nTab = nLayer & 7;
			const CHARSTATSTXT *ptClass = DataTblsGetCharStats(nClass);

			if (ptClass == NULL)
				return FALSE;
			if (nTab < 0 || nTab >= 3)
				return FALSE;
			Unicode::sprintf(256, pwszOut, StrGetStringByIndex(ptClass->StrSkillTab[nTab]), nValue);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, StrGetStringByIndex(ptClass->StrClassOnly));
			break;
		}
	case 15:
		{
			int nSkill = nLayer >> sgptDataTables->nStuffBits;
			int nLevel = nLayer & sgptDataTables->nStuffMask;

			if (nSkill <= 0 || nSkill >= sgptDataTables->nNumSkills)
				return FALSE;
			Unicode::sprintf(256, pwszOut, StrGetStringByIndex(ptStat->descstrpos), nValue, 0, nLevel, StrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 0)));
			break;
		}
	case 16:
		{
			const Unicode *pwszSkill = StrGetStringByIndex(UISkillDescGetNameStringIndex(nLayer, 0));

			if (pwszSkill == NULL)
				return FALSE;
			Unicode::sprintf(256, pwszOut, pwszText, nValue, pwszSkill);
			break;
		}
	case 17:
	case 18:
		{
			Unicode wszValue[256];
			int nPeriod, nTime, nMinValue, nMaxValue;
			int nNow;

			wszValue[0] = 0;
			nPeriod = 0;
			nTime = 0;
			if (ghAct)
				nPeriod = EnvGetCycleValue(ghAct, &nTime);
			nNow = ITEMSUnpackByTime(nValue, nPeriod, nTime, &nPeriod, &nMinValue, &nMaxValue);
			if (!ghAct)
				nNow = nMinValue;
			nPeriod = UIModsClampPeriod(nPeriod);
			Unicode::strcat(pwszOut, StrGetStringByIndex(sgawModPeriodStrings[nPeriod]));
			Unicode::strcat(pwszOut, StrGetStringByIndex(3998));
			SStrPrintf(szNumber, 10, "%i", nNow);
			Unicode::toUnicode(wszNumber, szNumber, 9);
			if (nNow >= 0)
			{
				Unicode::strcpy(wszValue, pwszPlus);
				Unicode::strcat(wszValue, wszNumber);
			}
			else if (nValue < 0)
				Unicode::strcpy(wszValue, wszNumber);
			if (nFunc == 18)
				Unicode::strcat(wszValue, pwszPercent);
			if (nOrder == 1)
			{
				Unicode::strcat(pwszOut, wszValue);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, pwszText);
			}
			else if (nOrder == 2)
			{
				Unicode::strcat(pwszOut, pwszText);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, wszValue);
			}
			break;
		}
	case 19:
		Unicode::sprintf(256, pwszOut, pwszText, nValue);
		break;
	case 22:
		{
			const MONTYPETXT *ptMonType;

			if (nOrder == 1)
			{
				if (nValue >= 0)
					Unicode::strcpy(pwszOut, pwszPlus);
				else
					pwszOut[0].wUnit = 0;
				Unicode::strcat(pwszOut, wszNumber);
				Unicode::strcat(pwszOut, pwszPercent);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, pwszText);
			}
			else if (nOrder == 2)
			{
				Unicode::strcpy(pwszOut, pwszText);
				Unicode::strcat(pwszOut, pwszSpace);
				if (nValue >= 0)
					Unicode::strcat(pwszOut, pwszPlus);
				Unicode::strcat(pwszOut, wszNumber);
				Unicode::strcat(pwszOut, pwszPercent);
			}
			else
				Unicode::strcpy(pwszOut, pwszText);
			ptMonType = UIModsGetMonType(nLayer);
			if (ptMonType == NULL)
				break;
			Unicode::strcat(pwszOut, StrGetStringByIndex(3997));
			Unicode::strcat(pwszOut, StrGetStringByIndex(3995));
			Unicode::strcat(pwszOut, StrGetStringByIndex(ptMonType->strplur));
			break;
		}
	case 23:
		{
			const MONSTATS *ptMonStats = DataTblsGetMonStats(nLayer);

			if (ptMonStats == NULL)
				return FALSE;
			if (nOrder == 1)
			{
				Unicode::strcpy(pwszOut, wszNumber);
				Unicode::strcat(pwszOut, pwszPercent);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, pwszText);
			}
			else if (nOrder == 2)
			{
				Unicode::strcpy(pwszOut, pwszText);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, wszNumber);
				Unicode::strcat(pwszOut, pwszPercent);
			}
			else
				Unicode::strcpy(pwszOut, pwszText);
			Unicode::strcat(pwszOut, StrGetStringByIndex(3995));
			Unicode::strcat(pwszOut, StrGetStringByIndex(ptMonStats->NameStr));
			break;
		}
	case 24:
		{
			int nSkill = nLayer >> sgptDataTables->nStuffBits;
			int nLevel = nLayer & sgptDataTables->nStuffMask;
			int nMaxCharges = nValue >> 8;
			int nCharges = nValue & 255;
			const Unicode *pwszSkill;

			pwszSkill = StrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 0));
			if (pwszSkill == NULL)
				break;
			Unicode wszValue[256];
			wszValue[0] = 0;
			Unicode::strcat(pwszOut, StrGetStringByIndex(21249));
			Unicode::strcat(pwszOut, pwszSpace);
			SStrPrintf(szNumber, 10, "%i", nLevel);
			Unicode::toUnicode(wszNumber, szNumber, 9);
			Unicode::strcat(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszSkill);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::sprintf(128, wszValue, pwszText, nCharges, nMaxCharges);
			Unicode::strcat(pwszOut, wszValue);
			break;
		}
	case 25:
	case 26:
		{
			Unicode wszValue[256];

			nValue = -nValue;
			wszValue[0] = 0;
			if (nValue > 0)
			{
				Unicode::strcpy(wszValue, pwszPlus);
				Unicode::strcat(wszValue, wszNumber);
			}
			else
				Unicode::strcpy(wszValue, wszNumber);
			if (nOrder == 1)
			{
				Unicode::strcpy(pwszOut, wszValue);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, pwszText);
			}
			else if (nOrder == 2)
			{
				Unicode::strcpy(pwszOut, pwszText);
				Unicode::strcat(pwszOut, pwszSpace);
				Unicode::strcat(pwszOut, wszValue);
			}
			break;
		}
	case 27:
		{
			const Unicode *pwszTo, *pwszSkill;
			const CHARSTATSTXT *ptClass;
			int nClass;

			pwszTo = StrGetStringByIndex(4003);
			if (pwszTo == NULL)
				break;
			if (!nValue)
				break;
			pwszSkill = StrGetStringByIndex(UISkillDescGetNameStringIndex(nLayer, 0));
			if (pwszSkill == NULL)
				break;
			if (nValue > 0)
			{
				Unicode::strcat(pwszOut, pwszPlus);
				Unicode::strcat(pwszOut, wszNumber);
			}
			else
				Unicode::strcpy(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszTo);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszSkill);
			Unicode::strcat(pwszOut, pwszSpace);
			nClass = NUM_PLAYERCLASS;
			if (!SkillsGetPlayerClass(nLayer, &nClass))
				break;
			if (nClass < 0 || nClass >= NUM_PLAYERCLASS)
				break;
			ptClass = DataTblsGetCharStats(nClass);
			if (ptClass == NULL)
				break;
			Unicode::strcat(pwszOut, StrGetStringByIndex(ptClass->StrClassOnly));
			break;
		}
	case 28:
		{
			const SKILLSTXT *ptSkill;
			const Unicode *pwszTo, *pwszSkill;
			UNIT *ptPlayer;
			int nLevels;

			nLevels = nValue;
			if (!nValue)
				break;
			ptSkill = DataTblsGetSkills(nLayer);
			if (ptSkill == NULL)
				break;
			ptPlayer = ptItem;
			if (UnitGetType(ptPlayer) != UNIT_PLAYER)
				ptPlayer = UnitGetPlayer();
			if (ptSkill->charclass == UnitGetClass(ptPlayer) && nValue > 3)
				nLevels = 3;
			pwszTo = StrGetStringByIndex(4003);
			if (pwszTo == NULL)
				break;
			pwszSkill = StrGetStringByIndex(UISkillDescGetNameStringIndex(nLayer, 0));
			if (pwszSkill == NULL)
				break;
			SStrPrintf(szNumber, 10, "%i", nLevels);
			Unicode::toUnicode(wszNumber, szNumber, 9);
			if (nLevels > 0)
			{
				Unicode::strcpy(pwszOut, pwszPlus);
				Unicode::strcat(pwszOut, wszNumber);
			}
			else
				Unicode::strcpy(pwszOut, wszNumber);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszTo);
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszSkill);
			break;
		}
	default:
		return FALSE;
	}
	if (nFunc >= 6 && (nFunc <= 10 || nFunc == 21))
	{
		if (wSecond != 5382)
		{
			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, StrGetStringByIndex(wSecond));
		}
		else
		{
			const Unicode *pwszSecond = StrGetStringByIndex(11091);

			Unicode::strcat(pwszOut, pwszSpace);
			Unicode::strcat(pwszOut, pwszSecond);
		}
	}
	return TRUE;
}

void __fastcall UIModsWriteItemStatLines(UNIT *ptItem, Unicode *pwszOut, DWORD dwMax, BOOL fArg8, const Unicode *pwszInsert)
{
	Unicode wszText[1024];
	const Unicode *pwszEnd;
	const Unicode *pwszF0c;
	int nLength;
	int i;

	wszText[0] = 0;
	UIModsWriteStatLines(ptItem, wszText, 1024, TRUE, 0, 171, 64, fArg8);
	if (!pwszInsert)
	{
		Unicode::strcat(pwszOut, wszText);
		return;
	}
	nLength = Unicode::strlen(wszText);
	if (!nLength)
	{
		Unicode::strcat(pwszOut, wszText);
		return;
	}
	for (i = nLength - 2; i > 0; i--)
	{
		if ((wszText)[i] == '\n')
			break;
	}
	if (i <= 0)
	{
		Unicode::strcat(pwszOut, pwszInsert);
		Unicode::strcat(pwszOut, wszText);
		return;
	}
	pwszEnd = StrGetStringByIndex(3998);
	pwszF0c = StrGetStringByIndex(3852);
	(wszText)[i] = 0;
	Unicode::strcat(pwszOut, wszText);
	Unicode::strcat(pwszOut, pwszEnd);
	Unicode::strcat(pwszOut, pwszInsert);
	if ((wszText)[nLength - 1] == '\n')
		(wszText)[nLength - 1] = 0;
	Unicode::strcat(pwszOut, &(wszText)[i + 1]);
	Unicode::strcat(pwszOut, pwszF0c);
	Unicode::strcat(pwszOut, pwszEnd);
}

void __fastcall UIModsWriteSetItemLines(UNIT *ptUnit, UNIT *ptItem, Unicode *pwszText, int nMax)
{
	SETITEMSTXT *ptSetItemInfo;
	DWORD dwItems;
	int nItems;
	int nIndex;
	int nState;
	int i;

	if (UnitGetType(ptItem) != UNIT_ITEM)
		return;
	if (ITEMSDataGetModType(ptItem) != 5)
		return;
	ptSetItemInfo = (SETITEMSTXT *)ITEMSGetSetItemInfo(ptItem);
	if (!ptSetItemInfo)
		return;
	switch (ptSetItemInfo->add_func)
	{
	case 2:
		dwItems = ITEMSGetSetCompletionRecord(ptUnit, ptItem, 1);
		nItems = (dwItems >= 64 ? 0 : sgcanModsSetItemCount[dwItems]) - 1;
		for (i = 0; i < nItems; i++)
			UIModsWriteStatLines(ptItem, pwszText, nMax, FALSE, sgadwModsSetStates[i], 0, 0, TRUE);
		break;
	case 1:
		dwItems = ITEMSGetSetCompletionRecord(ptUnit, ptItem, 0);
		nIndex = ITEMSGetIndexInSet(ptItem);
		for (i = 0; i < 6; i++)
		{
			nState = i;
			if (i == nIndex)
				continue;
			if (i > nIndex)
				nState = i - 1;
			if (dwItems & (1 << i))
				UIModsWriteStatLines(ptItem, pwszText, nMax, FALSE, sgadwModsSetStates[nState], 0, 0, TRUE);
		}
		break;
	}
}

void __fastcall UIModsWriteSetBonusLines(UNIT *ptPlayer, UNIT *ptItem, Unicode *pwszText, int nMax)
{
	const SETITEMSTXT *ptSetItem;
	STATLIST *ptList;
	int i;

	if (ITEMSDataGetModType(ptItem) != 5)
		return;
	ptSetItem = DataTblsGetSetItems(ITEMSDataGetUniqueOrSetRow(ptItem));
	if (ptSetItem == NULL)
		return;
	for (i = 0; i < 6; i++)
	{
		ptList = StatsFindListByState(ptPlayer, sgadwModsSetStates[i]);
		if (ptList && ptSetItem->set == (int)StatsListGetValueA(ptList, 71, 0))
		{
			UIModsWriteStatLines(ptPlayer, pwszText, nMax, FALSE, sgadwModsSetStates[i], 0, 0, TRUE);
			return;
		}
	}
}

static int __fastcall UIModsWriteRangeLine(MODRANGE *ptRange, int nStat, Unicode *pwszText)
{
	Unicode wszLine[256];
	const Unicode *pwszPercent, *pwszSpace, *pwszPlus;
	char szNumber[11];
	int nMin, nMax;
	int nResult;

	nResult = 0;
	memset(wszLine, 0, sizeof(wszLine));
	switch (nStat)
	{
	case 49:
		return ptRange[4].fBoth;
	case 55:
		return ptRange[2].fBoth;
	case 51:
		return ptRange[3].fBoth;
	case 53:
		return ptRange[6].fBoth;
	case 58:
	case 59:
		return ptRange[5].fBoth;
	case 17:
		return ptRange[1].fBoth;
	case 48:
		if (!ptRange[4].fBoth)
			return 0;
		nMin = ptRange[4].nMin;
		nMax = ptRange[4].nMax;
		if (nMin >= nMax)
			Unicode::sprintf(256, wszLine, StrGetStringByIndex(3612), nMax);
		else
			Unicode::sprintf(256, wszLine, StrGetStringByIndex(3613), nMin, nMax);
		nResult = 1;
		break;
	case 54:
		if (!ptRange[2].fBoth)
			return 0;
		nMin = ptRange[2].nMin;
		nMax = ptRange[2].nMax;
		if (nMin >= nMax)
			Unicode::sprintf(256, wszLine, StrGetStringByIndex(3614), nMax);
		else
			Unicode::sprintf(256, wszLine, StrGetStringByIndex(3615), nMin, nMax);
		nResult = 1;
		break;
	case 50:
		if (!ptRange[3].fBoth)
			return 0;
		nMin = ptRange[3].nMin;
		nMax = ptRange[3].nMax;
		if (nMin >= nMax)
			Unicode::sprintf(256, wszLine, StrGetStringByIndex(3616), nMax);
		else
			Unicode::sprintf(256, wszLine, StrGetStringByIndex(3617), nMin, nMax);
		nResult = 1;
		break;
	case 52:
		if (!ptRange[6].fBoth)
			return 0;
		nMin = ptRange[6].nMin;
		nMax = ptRange[6].nMax;
		if (nMin >= nMax)
			Unicode::sprintf(256, wszLine, StrGetStringByIndex(3618), nMax);
		else
			Unicode::sprintf(256, wszLine, StrGetStringByIndex(3619), nMin, nMax);
		nResult = 1;
		break;
	case 57:
		if (!ptRange[5].fBoth)
			return 0;
		if (ptRange[5].nCount <= 0)
			ptRange[5].nCount = 1;
		ptRange[5].nLength /= ptRange[5].nCount;
		ptRange[5].nMin = (ptRange[5].nMin * ptRange[5].nLength + 128) >> 8;
		ptRange[5].nMax = (ptRange[5].nMax * ptRange[5].nLength + 128) >> 8;
		if (ptRange[5].nMin >= ptRange[5].nMax)
			Unicode::sprintf(256, wszLine, StrGetStringByIndex(3620), ptRange[5].nMax, ptRange[5].nLength / 25);
		else
			Unicode::sprintf(256, wszLine, StrGetStringByIndex(3621), ptRange[5].nMin, ptRange[5].nMax, ptRange[5].nLength / 25);
		nResult = 1;
		break;
	case 24:
		if (ptRange[0].fDone)
			return 1;
		return ptRange[0].fBoth;
	case 21:
	case 22:
	case 23:
		if (ptRange[0].fDone)
		{
			nResult = 1;
			break;
		}
		if (!ptRange[0].fBoth)
			return 0;
		nMin = ptRange[0].nMin;
		nMax = ptRange[0].nMax;
		if (nMin >= nMax)
		{
			ptRange[0].fDone = FALSE;
			ptRange[0].fBoth = FALSE;
			return 0;
		}
		ptRange[0].fDone = TRUE;
		Unicode::sprintf(256, wszLine, StrGetStringByIndex(3623), nMin, nMax);
		nResult = 1;
		break;
	case 18:
		pwszPercent = StrGetStringByIndex(4001);
		pwszSpace = StrGetStringByIndex(3995);
		pwszPlus = StrGetStringByIndex(4002);
		Unicode wszNumber[10];
		SStrPrintf(szNumber, 10, "%i", ptRange[1].nMin);
		Unicode::toUnicode(wszNumber, szNumber, 9);
		if (!ptRange[1].fBoth)
			return 0;
		Unicode::strcpy(wszLine, pwszPlus);
		Unicode::strcat(wszLine, wszNumber);
		Unicode::strcat(wszLine, pwszPercent);
		Unicode::strcat(wszLine, pwszSpace);
		Unicode::strcat(wszLine, StrGetStringByIndex(10023));
		nResult = 1;
		break;
	}
	if (nResult)
		Unicode::strcat(pwszText, wszLine);
	return nResult;
}
