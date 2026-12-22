#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\mods.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
typedef int ModsPad01; typedef int ModsPad02; typedef int ModsPad03; typedef int ModsPad04; typedef int ModsPad05; typedef int ModsPad06; typedef int ModsPad07; typedef int ModsPad08; typedef int ModsPad09; typedef int ModsPad10; typedef int ModsPad11; typedef int ModsPad12; typedef int ModsPad13; typedef int ModsPad14; typedef int ModsPad15; typedef int ModsPad16; typedef int ModsPad17; typedef int ModsPad18; typedef int ModsPad19; typedef int ModsPad20; typedef int ModsPad21; typedef int ModsPad22; typedef int ModsPad23; typedef int ModsPad24; typedef int ModsPad25; typedef int ModsPad26; typedef int ModsPad27; typedef int ModsPad28; typedef int ModsPad29; typedef int ModsPad30; typedef int ModsPad31;
#define ITEMSGetType(hItem)	D2CommonITEMSGetTypeRaw((DWORD)(hItem))
#define ITEMTYPE_GEM		20
#define ITEMTYPE_SOCKETFILLER_TYPE	53
#define ITEMTYPE_RUNE		74
#define ITEMSIsA(hItem, nType)	D2CommonITEMSIsA(hItem, nType)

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

struct MODSKILL
{
 	DWORD		nSkill;
 	int			nLevels;
};

struct MODSKILLTAB
{
 	int			nClass;
 	int			nTab;
 	int			nLevels;
};

static MODSTAT sgatModStats[152] =
{
	{ -1, 2 },
	{ 91, 3, 3532, 3532, 2 },
	{ 252, 10, 21241, 21241 },
	{ 253, 2, 21243, 21243 },
	{ 75, 1, 3507, 3507, 2 },
	{ 254, 2, 21239, 21239 },
	{ 125, 2, 3575, 3575 },
	{ 89, 0, 3530, 3530, 1 },
	{ 240, 6, 10946, 10946, 1 },
	{ 80, 1, 10946, 10946, 1 },
	{ 239, 6, 10945, 10945, 1 },
	{ 79, 1, 10945, 10945, 1 },
	{ 114, 1, 3545, 3545, 1 },
	{ 238, 8, 3494, 3494, 2 },
	{ 128, 2, 3534, 3534, 2 },
	{ 78, 2, 3494, 3494, 2 },
	{ 139, 0, 3603, 3603, 1 },
	{ 138, 0, 3580, 3580, 1 },
	{ 155, 1, 10950, 10950, 1 },
	{ 110, 1, 3542, 3542, 2 },
	{ 118, 2, 3550, 3550 },
	{ 153, 2, 3600, 3600 },
	{ 35, 2, 3518, 3518, 2 },
	{ 34, 2, 3519, 3519, 2 },
	{ 148, 1, 3587, 3587, 2 },
	{ 144, 1, 3583, 3583, 2 },
	{ 142, 1, 3581, 3581, 2 },
	{ 146, 1, 3585, 3585, 2 },
	{ 236, 5, 10046, 10046, 1 },
	{ 145, 0, 3584, 3584, 1 },
	{ 234, 5, 3588, 3588, 1 },
	{ 149, 0, 3588, 3588, 1 },
	{ 235, 5, 3582, 3582, 1 },
	{ 143, 0, 3582, 3582, 1 },
	{ 147, 0, 3586, 3586, 1 },
	{ 233, 6, 3486, 3486, 2 },
	{ 45, 3, 3486, 3486, 2 },
	{ 232, 6, 3484, 3484, 2 },
	{ 41, 3, 3484, 3484, 2 },
	{ 230, 6, 3483, 3483, 2 },
	{ 43, 3, 3483, 3483, 2 },
	{ 231, 6, 3482, 3482, 2 },
	{ 39, 3, 3482, 3482, 2 },
	{ 37, 3, 3485, 3485, 2 },
	{ 36, 1, 3519, 3519, 2 },
	{ 46, 3, 3599, 3599, 1 },
	{ 42, 3, 3597, 3597, 1 },
	{ 44, 3, 3596, 3596, 1 },
	{ 40, 3, 3595, 3595, 1 },
	{ 38, 3, 3598, 3598, 1 },
	{ 241, 6, 3544, 3544, 2 },
	{ 28, 1, 3544, 3544, 2 },
	{ 154, 1, 10020, 10020, 1 },
	{ 242, 5, 10001, 3578, 1 },
	{ 11, 0, 10001, 3578, 1 },
	{ 27, 1, 3555, 3555, 2 },
	{ 217, 5, 3477, 3477, 1 },
	{ 77, 1, 3506, 3506, 2 },
	{ 9, 0, 3477, 3477, 1 },
	{ 74, 0, 3510, 3521, 2 },
	{ 216, 5, 3493, 3493, 1 },
	{ 76, 1, 3505, 3505, 2 },
	{ 7, 0, 3493, 3493, 1 },
	{ 222, 5, 3476, 3476, 1 },
	{ 1, 0, 3476, 3476, 1 },
	{ 223, 5, 3475, 3475, 1 },
	{ 3, 0, 3475, 3475, 1 },
	{ 221, 5, 3474, 3474, 1 },
	{ 2, 0, 3474, 3474, 1 },
	{ 220, 5, 3473, 3473, 1 },
	{ 0, 0, 3473, 3473, 1 },
	{ 152, 2, 3594, 3594 },
	{ 32, 0, 3601, 3601, 1 },
	{ 33, 0, 3602, 3602, 1 },
	{ 31, 0, 3481, 3481, 1 },
	{ 214, 5, 3481, 3481, 1 },
	{ 215, 7, 3520, 3520, 1 },
	{ 16, 3, 3520, 3520, 1 },
	{ 120, 0, 3552, 3552, 1 },
	{ 81, 2, 3497, 3497 },
	{ 150, 1, 10949, 10949, 2 },
	{ 134, 11, 3536, 3536, 2 },
	{ 112, 4, 10947, 10947, 2 },
	{ 113, 11, 10951, 10951, 2 },
	{ 117, 2, 3549, 3549 },
	{ 248, 5, 3577, 3577, 1 },
	{ 135, 1, 3537, 3537, 1 },
	{ 250, 6, 3591, 3591, 1 },
	{ 141, 1, 3591, 3591, 1 },
	{ 247, 5, 3537, 3537, 1 },
	{ 136, 1, 3577, 3577, 1 },
	{ 60, 1, 3524, 3524, 1 },
	{ 62, 1, 3523, 3523, 1 },
	{ 229, 5, 3556, 3556, 1 },
	{ 58, 0, 3556, 3556, 1 },
	{ 57, 0, 3557, 3557, 1 },
	{ 59, 0, 3557, 3557, 1 },
	{ 226, 5, 3491, 3491, 1 },
	{ 55, 0, 3491, 3491, 1 },
	{ 54, 0, 3492, 3492, 1 },
	{ 228, 5, 3489, 3489, 1 },
	{ 51, 0, 3489, 3489, 1 },
	{ 50, 0, 3490, 3490, 1 },
	{ 227, 5, 3487, 3487, 1 },
	{ 49, 0, 3487, 3487, 1 },
	{ 48, 0, 3488, 3488, 1 },
	{ 52, 0, 3618, 3618, 1 },
	{ 53, 0, 3618, 3618, 1 },
	{ 246, 5, 3559, 3559, 1 },
	{ 124, 0, 3559, 3559, 1 },
	{ 244, 7, 3554, 3554, 1 },
	{ 122, 3, 3554, 3554, 1 },
	{ 245, 5, 3558, 3558, 1 },
	{ 123, 0, 3558, 3558, 1 },
	{ 243, 7, 3553, 3553, 1 },
	{ 121, 3, 3553, 3553, 1 },
	{ 151, 2, 3593, 3593 },
	{ 224, 5, 3480, 3480, 1 },
	{ 19, 0, 3480, 3480, 1 },
	{ 225, 6, 10948, 10948, 1 },
	{ 119, 1, 10948, 10948, 1 },
	{ 116, 1, 3589, 3589, 1 },
	{ 115, 2, 3547, 3547 },
	{ 249, 5, 3579, 3579, 1 },
	{ 137, 0, 3579, 3579, 1 },
	{ 111, 0, 3576, 3576, 2 },
	{ 24, 0, 3478, 3478, 1 },
	{ 23, 0, 3479, 3479, 1 },
	{ 218, 5, 3478, 3478, 1 },
	{ 22, 0, 3478, 3478, 1 },
	{ 21, 0, 3479, 3479, 1 },
	{ 219, 7, 3508, 3508, 1 },
	{ 17, 2, 3508, 3508 },
	{ 18, 2, 3509, 3509 },
	{ 157, 2, 3608, 3608 },
	{ 156, 2, 3607, 3607 },
	{ 158, 2, 3609, 3609 },
	{ 20, 1, 3531, 3531, 1 },
	{ 102, 1, 3573, 3573, 1 },
	{ 99, 1, 3564, 3564, 1 },
	{ 105, 1, 3570, 3570, 1 },
	{ 93, 1, 3561, 3561, 1 },
	{ 96, 1, 3567, 3567, 1 },
	{ 83, 0, 3525, 3525, 1 },
	{ 84, 0, 3526, 3526, 1 },
	{ 85, 0, 3527, 3527, 1 },
	{ 86, 0, 3528, 3528, 1 },
	{ 87, 0, 3529, 3529, 1 },
	{ 179, 0, 21205, 21205, 1 },
	{ 180, 0, 21206, 21206, 1 },
	{ 126, 0, 3533, 3533, 1 },
	{ 127, 0, 3535, 3535, 1 },
};
static int sgnModStats = 152;
static MODSTAT sgatModWeaponClasses[6] =
{
	{ 0, 0, 3498, 3498, 2 },
	{ 1, 0, 3500, 3500, 2 },
	{ 2, 0, 3499, 3499, 2 },
	{ 3, 0, 3501, 3501, 2 },
	{ 9, 0, 3502, 3502, 2 },
	{ 7, 0, 3503, 3503, 2 },
};
static DWORD sgnModWeaponClasses = 6;
static const int sganModSkillStats[10] = { 107, 108, 109, 181, 182, 183, 184, 185, 186, 187 };
static const WORD sgawModSkillClassStrings[NUM_PLAYERCLASS] = { 10917, 10918, 10919, 10920, 10921, 10922, 10923 };
static const WORD sgawModSkillTabStrings[NUM_PLAYERCLASS][3] =
{
	{ 10056, 10055, 10054 },
	{ 10068, 10067, 10066 },
	{ 10062, 10061, 10060 },
	{ 10059, 10058, 10057 },
	{ 10064, 10065, 10063 },
	{ 10069, 10070, 10071 },
	{ 10072, 10073, 10074 },
};
static const int sganModAttackSkillStats[3] = { 195, 196, 197 };
extern const int gcModAttackSkillStats = 3;
static const int sganModHitSkillStats[3] = { 198, 199, 200 };
extern const int gcModHitSkillStats = 3;
static const int sganModStruckSkillStats[3] = { 201, 202, 203 };
extern const int gcModStruckSkillStats = 3;
static const int sganModChargedSkillStats[10] = { 204, 205, 206, 207, 208, 209, 210, 211, 212, 213 };
extern const int gcModChargedSkillStats = 10;
static const DWORD sgadwModsSetStates[6] = { 161, 162, 163, 164, 165, 166 };
static const int sgcanModsSetItemCount[64] =
{
	0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
	1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
};

void __fastcall UIModsWriteItemStatLines(UNIT *ptItem, WORD *pwszOut, DWORD dwMax, BOOL fNewLines, const WORD *pwszInsert);
BOOL __fastcall UIModsWriteModLine(UNIT *hUnit, int nMod, int nValue, BOOL fResistAll, BOOL fSkillsAll, WORD *pwszLine);
void __fastcall UIModsReadRanges(UNIT *hUnit, DWORD hList, MODRANGE *atRange);
int __fastcall UIModsWriteRangeLine(MODRANGE *ptRange, int nStat, WORD *pwszText);

void __fastcall UIModsWriteSkillLines(UNIT *ptItem, WORD *pwszText, int nMax)
{
	Unicode wszLine[128];
	Unicode wszValue[128];
	char szNumber[11];
	MODSKILL atSkills[10];
	const Unicode *pwszEnd, *pwszPlus, *pwszTo, *pwszSpace;
	const Unicode *pwszSkill;
	DWORD dwValue;
	DWORD nSkill;
	int nLevels;
	int nPlayerClass;
	int nSkills;
	int i, j;

	pwszEnd = (const Unicode *)D2LangStrGetStringByIndex(3998);
	pwszPlus = (const Unicode *)D2LangStrGetStringByIndex(4002);
	pwszTo = (const Unicode *)D2LangStrGetStringByIndex(4003);
	pwszSpace = (const Unicode *)D2LangStrGetStringByIndex(3995);
	nSkills = 0;
	for (i = 0; i < 10; i++)
	{
		dwValue = D2CommonStatsGetTotalValue(ptItem, sganModSkillStats[i]);
		if (!dwValue)
			continue;
		D2CommonLoggingUnpackDword(dwValue, &nSkill, &nLevels);
		for (j = 0; j < nSkills; j++)
		{
			if (atSkills[j].nSkill == nSkill)
				break;
		}
		if (j < nSkills)
			atSkills[j].nLevels += nLevels;
		else
		{
			atSkills[j].nSkill = nSkill;
			atSkills[j].nLevels = nLevels;
			nSkills++;
		}
	}
	for (i = 0; i < nSkills; i++)
	{
		wszValue[0] = wszLine[0] = 0;
		nSkill = atSkills[i].nSkill;
		nLevels = atSkills[i].nLevels;
		pwszSkill = (const Unicode *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 0));
		Unicode wszNumber[10];
		StormSStrPrintf(szNumber, 10, "%i", nLevels);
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
		Unicode::strcat(wszLine, pwszSpace);
		nPlayerClass = NUM_PLAYERCLASS;
		if (D2CommonSkillsGetPlayerClass(nSkill, &nPlayerClass))
		{
			if (nPlayerClass < 0 || nPlayerClass >= NUM_PLAYERCLASS)
			{
				Unicode::strcat(wszLine, pwszEnd);
				Unicode::strcat((Unicode *)pwszText, wszLine);
				return;
			}
			if (sgawModSkillClassStrings[nPlayerClass])
				Unicode::strcat(wszLine, (const Unicode *)D2LangStrGetStringByIndex(sgawModSkillClassStrings[nPlayerClass]));
		}
		Unicode::strcat(wszLine, pwszEnd);
		Unicode::strcat((Unicode *)pwszText, wszLine);
	}
}

void __fastcall UIModsWriteSkillTabLines(UNIT *ptItem, WORD *pwszText, int nMax)
{
	Unicode wszLine[256];
	Unicode wszValue[256];
	MODSKILLTAB atTabs[6];
	const Unicode *pwszEnd, *pwszSpace;
	DWORD dwValue;
	int nClass, nTab, nLevels;
	int nTabs;
	int i, j;

	pwszEnd = (const Unicode *)D2LangStrGetStringByIndex(3998);
	pwszSpace = (const Unicode *)D2LangStrGetStringByIndex(3995);
	nTabs = 0;
	for (i = 0; i < 6; i++)
	{
		dwValue = D2CommonStatsGetTotalValue(ptItem, 188 + i);
		if (!dwValue)
			continue;
		D2CommonITEMSDecodeSkillTab(dwValue, &nClass, &nTab, &nLevels);
		for (j = 0; j < nTabs; j++)
		{
			if (atTabs[j].nClass == nClass && atTabs[j].nTab == nTab)
				break;
		}
		if (j < nTabs)
			atTabs[j].nLevels += nLevels;
		else
		{
			atTabs[j].nClass = nClass;
			atTabs[j].nTab = nTab;
			atTabs[j].nLevels = nLevels;
			nTabs++;
		}
	}
	for (i = 0; i < nTabs; i++)
	{
		wszValue[0] = wszLine[0] = 0;
		nClass = atTabs[i].nClass;
		nTab = atTabs[i].nTab;
		nLevels = atTabs[i].nLevels;
		if (sgawModSkillTabStrings[nClass][nTab])
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(sgawModSkillTabStrings[nClass][nTab]), nLevels);
		Unicode::strcat(wszLine, pwszSpace);
		Unicode::strcat(wszLine, (const Unicode *)D2LangStrGetStringByIndex(sgawModSkillClassStrings[nClass]));
		Unicode::strcat(wszLine, pwszEnd);
		Unicode::strcat((Unicode *)pwszText, wszLine);
	}
}

static inline void UIModsWeaponClass(UNIT *ptItem, WORD *pwszText)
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

	pwszEnd = (const Unicode *)D2LangStrGetStringByIndex(3998);
	pwszSpace = (const Unicode *)D2LangStrGetStringByIndex(3995);
	pwszPlus = (const Unicode *)D2LangStrGetStringByIndex(4002);
	dwClass = D2CommonITEMSDataGetUniqueOrSetRow(ptItem);
	for (i = 0; i < sgnModWeaponClasses; i++)
	{
		ptMod = &sgatModWeaponClasses[i];
		if ((DWORD)ptMod->nStat != dwClass)
			continue;
		wszLine[0] = 0;
		wszValue[0] = 0;
		nValue = D2CommonStatsUnitGetValue(ptItem, 71);
		if (ptMod->nStat == 8 || ptMod->nStat == 9)
			nValue >>= 8;
		if (ptMod->nStat == 6 || ptMod->nStat == 7)
			nValue >>= 8;
		if (ptMod->nStat == 10 || ptMod->nStat == 11)
			nValue >>= 8;
		pwszName = NULL;
		if (nValue > 0)
			pwszName = (const Unicode *)D2LangStrGetStringByIndex(ptMod->wPositive);
		else if (nValue < 0)
			pwszName = (const Unicode *)D2LangStrGetStringByIndex(ptMod->wNegative);
		if (!nValue)
			continue;
		Unicode wszNumber[10];
		StormSStrPrintf(szNumber, 10, "%i", nValue);
		Unicode::toUnicode(wszNumber, szNumber, 9);
		switch (ptMod->nType)
		{
		case 0:
			if (nValue > 0)
			{
				Unicode::strcpy(wszValue, pwszPlus);
				Unicode::strcat(wszValue, wszNumber);
			}
			else if (nValue < 0)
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
#line 393
				D2ASSERT(0);
			}
			break;
		default:
#line 397
			D2ASSERT(0);
		}
		Unicode::strcat(wszLine, pwszEnd);
		Unicode::strcat((Unicode *)pwszText, wszLine);
	}
}

inline WORD * __fastcall UIModsWriteUndeadDamageLine(UNIT *ptItem, WORD *pwszText, int nMax)
{
	Unicode wszLine[128];
	char szNumber[11];
	const Unicode *pwszEnd, *pwszSpace, *pwszPercent;

	pwszEnd = (const Unicode *)D2LangStrGetStringByIndex(3998);
	pwszSpace = (const Unicode *)D2LangStrGetStringByIndex(3995);
	pwszPercent = (const Unicode *)D2LangStrGetStringByIndex(4001);
	Unicode wszNumber[10];
	StormSStrPrintf(szNumber, 10, "%i", 150);
	Unicode::toUnicode(wszNumber, szNumber, 9);
	Unicode::strcat(wszLine, wszNumber);
	Unicode::strcat(wszLine, pwszPercent);
	Unicode::strcat(wszLine, pwszSpace);
	Unicode::strcat(wszLine, (const Unicode *)D2LangStrGetStringByIndex(4098));
	Unicode::strcat(wszLine, pwszEnd);
	return (WORD *)Unicode::strcat((Unicode *)pwszText, wszLine);
}

void __fastcall UIModsWriteRuneMods(UNIT *hItem, GEMSTXT *ptGemMods, int nApplyType, WORD *pwszText, int nMax, const WORD *pwszInsert)
{
	DWORD ptList;
	int i;

	D2CommonITEMSModsApply(5, NULL, hItem, ptGemMods, nApplyType, FALSE);
	for (i = 0; i < 3; i++)
	{
		if (ptGemMods->weaponmod[i].nModOffset == 242)
		{
			Unicode::strcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(21240));
			break;
		}
	}
	Unicode wszMods[256];
	wszMods[0] = 0;
	UIModsWriteItemStatLines(hItem, (WORD *)wszMods, nMax, TRUE, pwszInsert);
	Unicode::strcat(pwszText, wszMods);
	ptList = D2CommonStatsGetListWithStateOrFlag(hItem, 0, 64);
	if (ptList)
	{
		D2CommonStatsUnitUnlinkList(hItem, ptList);
		D2CommonStatsListFree(ptList);
	}
	if (pwszText[Unicode::strlen((Unicode *)pwszText) - 1] == '\n')
		pwszText[Unicode::strlen((Unicode *)pwszText) - 1] = 0;
}

void __fastcall UIModsWriteGemMods(UNIT *hItem, GEMSTXT *ptGemMods, int nApplyType, WORD *pwszText, int nMax, const WORD *pwszInsert)
{
	DWORD ptList;
	int i;
	const Unicode *pwszSocketable;

	D2CommonITEMSModsApply(2, NULL, hItem, ptGemMods, nApplyType, FALSE);
	for (i = 0; i < 3; i++)
	{
		if (ptGemMods->weaponmod[i].nModOffset == 242)
		{
			pwszSocketable = (const Unicode *)D2LangStrGetStringByIndex(21240);
			Unicode::strcat((Unicode *)pwszText, pwszSocketable);
			break;
		}
	}
	UIModsWriteItemStatLines(hItem, pwszText, nMax, FALSE, pwszInsert);
	ptList = D2CommonStatsGetListWithStateOrFlag(hItem, 0, 64);
	if (ptList)
	{
		D2CommonStatsUnitUnlinkList(hItem, ptList);
		D2CommonStatsListFree(ptList);
	}
	if (pwszText[Unicode::strlen((const Unicode *)pwszText) - 1] == '\n')
		pwszText[Unicode::strlen((const Unicode *)pwszText) - 1] = 0;
}

void __fastcall UIModsWriteGemEffectText(UNIT *hItem, WORD *pwszText, int nMax)
{
	Unicode wszName[256];
	const ITEMSTXT *ptItemStats;
	GEMSTXT *ptGemMods;

#line 697
	D2ASSERT(ITEMSIsA(hItem, ITEMTYPE_SOCKETFILLER_TYPE));
	ptItemStats = (const ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 699
	D2ASSERT(ptItemStats);
	pwszText[0] = 0;
	if (ITEMSIsA(hItem, ITEMTYPE_GEM))
	{
		ptGemMods = (GEMSTXT *)D2CommonItemTblsGetGem(ptItemStats->gemoffset);
#line 706
		D2ASSERT(ptGemMods);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(10987));
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(3995));
		UIModsWriteGemMods(hItem, ptGemMods, 2, pwszText, nMax, (WORD *)wszName);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(10986));
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(3995));
		UIModsWriteGemMods(hItem, ptGemMods, 1, pwszText, nMax, (WORD *)wszName);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(10989));
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(3995));
		UIModsWriteGemMods(hItem, ptGemMods, 1, pwszText, nMax, (WORD *)wszName);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(10988));
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(3995));
		UIModsWriteGemMods(hItem, ptGemMods, 0, pwszText, nMax, (WORD *)wszName);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_RUNE))
	{
		ptGemMods = (GEMSTXT *)D2CommonItemTblsGetGem(ptItemStats->gemoffset);
#line 740
		D2ASSERT(ptGemMods);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(10987));
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(3995));
		UIModsWriteRuneMods(hItem, ptGemMods, 2, pwszText, nMax, (WORD *)wszName);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(10986));
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(3995));
		UIModsWriteRuneMods(hItem, ptGemMods, 1, pwszText, nMax, (WORD *)wszName);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(10989));
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(3995));
		UIModsWriteRuneMods(hItem, ptGemMods, 1, pwszText, nMax, (WORD *)wszName);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
		wszName[0] = 0;
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(10988));
		Unicode::strcat(wszName, (const Unicode *)D2LangStrGetStringByIndex(3995));
		UIModsWriteRuneMods(hItem, ptGemMods, 0, pwszText, nMax, (WORD *)wszName);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(3998));
	}
}

void __fastcall UIModsWriteCastLines(DWORD hList, WORD *pwszText, int nMax, const int *panStats, int nStats, const Unicode *pwszFormat, BOOL *pfWritten, BOOL fNewLines)
{
	const Unicode *pwszEnd, *pwszSpace, *pwszComma;
	const Unicode *pwszSkill;
	DWORD dwValue;
	DWORD dwSkill;
	int nSkill;
	int nLevel, nChance;
	int i;

	if (!FogIsExpansion())
		return;

	pwszEnd = (const Unicode *)D2LangStrGetStringByIndex(3998);
	pwszSpace = (const Unicode *)D2LangStrGetStringByIndex(3995);
	pwszComma = (const Unicode *)D2LangStrGetStringByIndex(3852);
	for (i = 0; i < nStats; i++)
	{
		dwValue = D2CommonStatsListGetValueA(hList, panStats[i]);
		D2CommonITEMSUnpackCastSkill(dwValue, &dwSkill, &nLevel, &nChance);
		nSkill = dwSkill;
		if (!nSkill)
			continue;
		Unicode wszLine[128];
		pwszSkill = (const Unicode *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 0));
		if (*pfWritten && !fNewLines)
		{
			Unicode::strcat(wszLine, pwszComma);
			Unicode::strcat(wszLine, pwszSpace);
		}
		*pfWritten = TRUE;
		Unicode::sprintf(nMax, wszLine, pwszFormat, nChance, 0, nLevel, pwszSkill);
		Unicode::strcat((Unicode *)pwszText, wszLine);
		if (fNewLines)
			Unicode::strcat((Unicode *)pwszText, pwszEnd);
	}
}

void __fastcall UIModsWriteChargeLines(DWORD hList, WORD *pwszText, int nMax, BOOL *pfWritten, BOOL fNewLines)
{
	const WORD *pwszEnd, *pwszSpace, *pwszCharges, *pwszLevel, *pwszComma;
	char szNumber[128];
	DWORD dwValue;
	DWORD dwSkill;
	int nSkill;
	int nLevel, nCharges, nMaxCharges;
	int i;

	if (!FogIsExpansion())
		return;

	pwszEnd = (const WORD *)D2LangStrGetStringByIndex(3998);
	pwszSpace = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszCharges = (const WORD *)D2LangStrGetStringByIndex(21251);
	pwszLevel = (const WORD *)D2LangStrGetStringByIndex(21249);
	pwszComma = (const WORD *)D2LangStrGetStringByIndex(3852);
	for (i = 0; i < gcModChargedSkillStats; i++)
	{
		dwValue = D2CommonStatsListGetValueA(hList, sganModChargedSkillStats[i]);
		D2CommonITEMSUnpackCharges(dwValue, &dwSkill, &nLevel, &nCharges, &nMaxCharges);
		nSkill = dwSkill;
		if (!nSkill)
			continue;
		Unicode wszLine[128];
		Unicode wszValue[128];
		if (*pfWritten && !fNewLines)
		{
			Unicode::strcat(wszLine, pwszComma);
			Unicode::strcat(wszLine, pwszSpace);
		}
		*pfWritten = TRUE;
		Unicode::strcat(wszLine, pwszLevel);
		Unicode::strcat(wszLine, pwszSpace);
		StormSStrPrintf(szNumber, 128, "%i", nLevel);
		Unicode::toUnicode(wszValue, szNumber, 9);
		Unicode::strcat(wszLine, wszValue);
		Unicode::strcat(wszLine, pwszSpace);
		Unicode::strcat(wszLine, (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 0)));
		Unicode::strcat(wszLine, pwszSpace);
		Unicode::sprintf(128, wszValue, (const Unicode *)pwszCharges, nCharges, nMaxCharges);
		Unicode::strcat(wszLine, wszValue);
		Unicode::strcat(pwszText, wszLine);
		if (fNewLines)
			Unicode::strcat(pwszText, pwszEnd);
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

void __fastcall UIModsWriteByTimeLines(DWORD hList, WORD *pwszText, int nMax, BOOL *pfWritten, BOOL fNewLines)
{
	const Unicode *pwszEnd;
	const ITEMSTATCOSTTXT *ptStat;
	WORD awPeriod[4];
	DWORD dwPacked;
	int nPeriod, nValue, nMinValue, nMaxValue;
	int nStat;
	int i;

	if (!FogIsExpansion())
		return;

	pwszEnd = (const Unicode *)D2LangStrGetStringByIndex(3998);
	awPeriod[0] = 21235;
	awPeriod[1] = 21237;
	awPeriod[2] = 21234;
	awPeriod[3] = 21236;
	for (nStat = 0; nStat < 329; nStat++)
	{
		ptStat = (const ITEMSTATCOSTTXT *)D2CommonItemTblsGetItemStatCost(nStat);
		if (!ptStat->bytime)
			continue;
		dwPacked = D2CommonStatsListGetValueA(hList, nStat);
		if (!dwPacked)
			continue;
		nPeriod = 0;
		if (ghAct)
			nPeriod = D2CommonEnvGetCycleValue(ghAct);
		nValue = D2CommonITEMSUnpackByTime(dwPacked, nPeriod, &nPeriod, &nMinValue, &nMaxValue);
		if (!ghAct)
			nValue = nMinValue;
		nPeriod = UIModsClampPeriod(nPeriod);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)D2LangStrGetStringByIndex(awPeriod[nPeriod]));
		Unicode::strcat((Unicode *)pwszText, pwszEnd);
		for (i = 0; i < sgnModStats; i++)
		{
			if (sgatModStats[i].nStat == ptStat->target_stat)
			{
				Unicode wszLine[256];
				if (UIModsWriteModLine(NULL, i, nValue, FALSE, FALSE, (WORD *)wszLine))
				{
					Unicode::strcat((Unicode *)pwszText, wszLine);
					break;
				}
			}
		}
		if (fNewLines)
			Unicode::strcat((Unicode *)pwszText, pwszEnd);
	}
}

BOOL __fastcall UIModsWriteModLine(UNIT *hUnit, int nMod, int nValue, BOOL fResistAll, BOOL fSkillsAll, WORD *pwszLine)
{
	Unicode wszValue[256];
	Unicode wszNumber[10];
	char szNumber[11];
	const Unicode *pwszPercent, *pwszSpace, *pwszPlus;
	const Unicode *pwszName;
	const Unicode *pwszText;
	int nShown;
	int nLevel;
	const ITEMSTATCOSTTXT *ptStat;

	wszValue[0] = 0;
	pwszLine[0] = 0;
	pwszPercent = (const Unicode *)D2LangStrGetStringByIndex(4001);
	pwszSpace = (const Unicode *)D2LangStrGetStringByIndex(3995);
	pwszPlus = (const Unicode *)D2LangStrGetStringByIndex(4002);
	ptStat = (const ITEMSTATCOSTTXT *)D2CommonItemTblsGetItemStatCost(sgatModStats[nMod].nStat);
	if (ptStat->perlevel)
	{
		nLevel = D2CommonStatsUnitGetValue(UnitGetPlayer(), 12);
		nShown = nLevel * nValue >> ptStat->perlevelshift;
	}
	else
		nShown = nValue;
	switch (sgatModStats[nMod].nStat)
	{
	case 6: case 7: case 8: case 9: case 10: case 11: case 216: case 217:
		nShown >>= 8;
		break;
	case 122:
		if (hUnit && hUnit->eType == UNIT_ITEM && D2CommonITEMSIsA(hUnit, 57))
			nShown += 50;
		break;
	case 39:
		if (fResistAll)
		{
			Unicode::sprintf(256, (Unicode *)pwszLine, (const Unicode *)D2LangStrGetStringByIndex(10024), nShown);
			return TRUE;
		}
		break;
	case 41: case 43: case 45:
		if (fResistAll)
			return FALSE;
		break;
	case 83:
		if (fSkillsAll)
		{
			Unicode::sprintf(256, (Unicode *)pwszLine, (const Unicode *)D2LangStrGetStringByIndex(10025), nShown);
			return TRUE;
		}
		break;
	case 84: case 85: case 86: case 87: case 179: case 180:
		if (fSkillsAll)
			return FALSE;
		break;
	}
	if (nShown >= 0)
		pwszName = (const Unicode *)D2LangStrGetStringByIndex(sgatModStats[nMod].wPositive);
	else
		pwszName = (const Unicode *)D2LangStrGetStringByIndex(sgatModStats[nMod].wNegative);
	StormSStrPrintf(szNumber, 10, "%i", nShown);
	Unicode::toUnicode(wszNumber, szNumber, 9);
	switch (sgatModStats[nMod].nType)
	{
	case 0: case 5: case 11:
		if (nShown > 0)
		{
			if (sgatModStats[nMod].nType != 11 || nShown > 1)
			{
				Unicode::strcpy(wszValue, pwszPlus);
				Unicode::strcat(wszValue, wszNumber);
			}
		}
		else
			Unicode::strcpy(wszValue, wszNumber);
		if (sgatModStats[nMod].nOrder == 1)
		{
			Unicode::strcpy((Unicode *)pwszLine, wszValue);
			Unicode::strcat((Unicode *)pwszLine, pwszSpace);
			Unicode::strcat((Unicode *)pwszLine, pwszName);
		}
		else if (sgatModStats[nMod].nOrder == 2)
		{
			Unicode::strcpy((Unicode *)pwszLine, pwszName);
			Unicode::strcat((Unicode *)pwszLine, pwszSpace);
			Unicode::strcat((Unicode *)pwszLine, wszValue);
		}
		break;
	case 3: case 7:
		if (sgatModStats[nMod].nOrder == 1)
		{
			if (nShown >= 0)
				Unicode::strcpy((Unicode *)pwszLine, pwszPlus);
			else
				pwszLine[0] = 0;
			Unicode::strcat((Unicode *)pwszLine, wszNumber);
			Unicode::strcat((Unicode *)pwszLine, pwszPercent);
			Unicode::strcat((Unicode *)pwszLine, pwszSpace);
			Unicode::strcat((Unicode *)pwszLine, pwszName);
		}
		else if (sgatModStats[nMod].nOrder == 2)
		{
			Unicode::strcpy((Unicode *)pwszLine, pwszName);
			Unicode::strcat((Unicode *)pwszLine, pwszSpace);
			if (nShown >= 0)
				Unicode::strcat((Unicode *)pwszLine, pwszPlus);
			Unicode::strcat((Unicode *)pwszLine, wszNumber);
			Unicode::strcat((Unicode *)pwszLine, pwszPercent);
		}
		else
			Unicode::strcpy((Unicode *)pwszLine, pwszName);
		break;
	case 1: case 6:
		if (sgatModStats[nMod].nOrder == 1)
		{
			Unicode::strcpy((Unicode *)pwszLine, wszNumber);
			Unicode::strcat((Unicode *)pwszLine, pwszPercent);
			Unicode::strcat((Unicode *)pwszLine, pwszSpace);
			Unicode::strcat((Unicode *)pwszLine, pwszName);
		}
		else if (sgatModStats[nMod].nOrder == 2)
		{
			Unicode::strcpy((Unicode *)pwszLine, pwszName);
			Unicode::strcat((Unicode *)pwszLine, pwszSpace);
			Unicode::strcat((Unicode *)pwszLine, wszNumber);
			Unicode::strcat((Unicode *)pwszLine, pwszPercent);
		}
		else
			Unicode::strcpy((Unicode *)pwszLine, pwszName);
		break;
	case 2: case 8:
		if (sgatModStats[nMod].nOrder == 1)
		{
			Unicode::strcpy((Unicode *)pwszLine, wszNumber);
			Unicode::strcat((Unicode *)pwszLine, pwszSpace);
			Unicode::strcat((Unicode *)pwszLine, pwszName);
		}
		else if (sgatModStats[nMod].nOrder == 2)
		{
			Unicode::strcpy((Unicode *)pwszLine, pwszName);
			Unicode::strcat((Unicode *)pwszLine, pwszSpace);
			Unicode::strcat((Unicode *)pwszLine, wszNumber);
		}
		else
			Unicode::strcpy((Unicode *)pwszLine, pwszName);
		break;
	case 4: case 9:
		StormSStrPrintf(szNumber, 10, "%i", nShown * 100 / 128);
		Unicode::toUnicode(wszNumber, szNumber, 9);
		if (sgatModStats[nMod].nOrder == 1)
		{
			Unicode::strcpy((Unicode *)pwszLine, wszNumber);
			Unicode::strcat((Unicode *)pwszLine, pwszPercent);
			Unicode::strcat((Unicode *)pwszLine, pwszSpace);
			Unicode::strcat((Unicode *)pwszLine, pwszName);
		}
		else if (sgatModStats[nMod].nOrder == 2)
		{
			Unicode::strcpy((Unicode *)pwszLine, pwszName);
			Unicode::strcat((Unicode *)pwszLine, pwszSpace);
			Unicode::strcat((Unicode *)pwszLine, wszNumber);
			Unicode::strcat((Unicode *)pwszLine, pwszPercent);
		}
		else
			Unicode::strcpy((Unicode *)pwszLine, pwszName);
		break;
	case 10:
		if (nShown > 0)
		{
			nShown = 2500 / nShown;
			if (nShown <= 30)
			{
				pwszText = (const Unicode *)D2LangStrGetStringByIndex(21241);
				Unicode::sprintf(128, (Unicode *)pwszLine, pwszText, 1);
			}
			else
			{
				pwszText = (const Unicode *)D2LangStrGetStringByIndex(21242);
				Unicode::sprintf(128, (Unicode *)pwszLine, pwszText, 1, (nShown + 12) / 25);
			}
		}
		else
		{
			pwszText = (const Unicode *)D2LangStrGetStringByIndex(21241);
			Unicode::sprintf(128, (Unicode *)pwszLine, pwszText, 25);
		}
		break;
	}
	if (sgatModStats[nMod].nType >= 5 && sgatModStats[nMod].nType <= 9)
	{
		pwszText = (const Unicode *)D2LangStrGetStringByIndex(11004);
		Unicode::strcat((Unicode *)pwszLine, pwszSpace);
		Unicode::strcat((Unicode *)pwszLine, pwszText);
	}
	return TRUE;
}

void __fastcall UIModsWriteStatLines(UNIT *hUnit, WORD *pwszOut, int nMax, BOOL fItem, int nState, int nState2, DWORD dwFlag, BOOL fNewLines)
{
	Unicode wszLine[128];
	Unicode wszValue[128];
	MODRANGE atRange[7];
	const Unicode *pwszEnd, *pwszSpace, *pwszComma;
	const Unicode *pwszText;
	const ITEMSTXT *ptItemStats;
	DWORD hList;
	DWORD ptList;
	void *ptNode;
	UNIT *hOther;
	BOOL fResistAll, fSkillsAll;
	BOOL fWritten;
	int nValue;
	DWORD dwValue;
	int i;

	if (ITEMSGetType(hUnit) == 11)
	{
		UIModsWeaponClass(hUnit, pwszOut);
		return;
	}
	ptList = D2CommonStatsGetListWithStateAndFlag(hUnit, nState, dwFlag);
	if (!ptList)
		return;
	hList = D2CommonStatsAllocList(hUnit->dwMemPool, 0, 0, hUnit->eType, hUnit->dwId);
	D2CommonStatsListAddToList(hList, ptList);
	if (nState2)
	{
		ptList = D2CommonStatsGetListWithStateAndFlag(hUnit, nState2, dwFlag);
		if (ptList)
			D2CommonStatsListAddToList(hList, ptList);
	}
	if (hUnit->eType == UNIT_ITEM && hUnit->ptInventory)
	{
		ptNode = D2CommonINVENTORYGetCategoryListHead(hUnit->ptInventory);
		while (ptNode)
		{
			hOther = (UNIT *)D2CommonINVENTORYNodeGetKeyA(ptNode);
			if (!hOther)
				break;
			ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode);
			ptList = D2CommonStatsGetListWithStateAndFlag(hOther, nState, dwFlag);
			if (ptList)
				D2CommonStatsListAddToList(hList, ptList);
		}
	}
	if (hUnit->eType == UNIT_ITEM)
	{
		UIModsWriteSkillLines(hUnit, pwszOut, nMax);
		UIModsWriteSkillTabLines(hUnit, pwszOut, nMax);
	}
	pwszEnd = (const Unicode *)D2LangStrGetStringByIndex(3998);
	pwszSpace = (const Unicode *)D2LangStrGetStringByIndex(3995);
	pwszComma = (const Unicode *)D2LangStrGetStringByIndex(3852);
	if (fItem && D2CommonITEMSIsA(hUnit, 57) && !D2CommonStatsGetTotalValue(hUnit, 122))
	{
		UIModsWriteUndeadDamageLine(hUnit, (WORD *)wszValue, nMax);
		Unicode::strcat((Unicode *)pwszOut, wszValue);
	}
	fResistAll = FALSE;
	dwValue = D2CommonStatsListGetValueA(hList, 39);
	if (dwValue && dwValue == D2CommonStatsListGetValueA(hList, 41) && dwValue == D2CommonStatsListGetValueA(hList, 43) && dwValue == D2CommonStatsListGetValueA(hList, 45))
		fResistAll = TRUE;
	fSkillsAll = FALSE;
	dwValue = D2CommonStatsListGetValueA(hList, 83);
	if (dwValue && dwValue == D2CommonStatsListGetValueA(hList, 84) && dwValue == D2CommonStatsListGetValueA(hList, 85) && dwValue == D2CommonStatsListGetValueA(hList, 86) && dwValue == D2CommonStatsListGetValueA(hList, 87) && dwValue == D2CommonStatsListGetValueA(hList, 179) && dwValue == D2CommonStatsListGetValueA(hList, 180))
		fSkillsAll = TRUE;
	UIModsReadRanges(hUnit, hList, atRange);
	fWritten = FALSE;
	for (i = 0; i < sgnModStats; i++)
	{
		if (sgatModStats[i].nStat == -1)
			continue;
		nValue = (int)D2CommonStatsListGetValueA(hList, sgatModStats[i].nStat);
		if (!nValue)
			continue;
		if (UIModsWriteRangeLine(atRange, sgatModStats[i].nStat, pwszOut))
			continue;
		if (!UIModsWriteModLine(hUnit, i, nValue, fResistAll, fSkillsAll, (WORD *)wszLine))
			continue;
		switch (sgatModStats[i].nStat)
		{
		case 23:
			if (D2CommonStatsListGetValueA(hList, 21))
				continue;
			break;
		case 24:
			if (D2CommonStatsListGetValueA(hList, 22))
				continue;
			break;
		}
		if (fNewLines)
			Unicode::strcat(wszLine, pwszEnd);
		if (fWritten && !fNewLines)
		{
			Unicode::strcat((Unicode *)pwszOut, pwszComma);
			Unicode::strcat((Unicode *)pwszOut, pwszSpace);
		}
		fWritten = TRUE;
		Unicode::strcat((Unicode *)pwszOut, wszLine);
	}
	UIModsWriteChargeLines(hList, pwszOut, nMax, &fWritten, fNewLines);
	if (FogIsExpansion())
	{
		pwszText = (const Unicode *)D2LangStrGetStringByIndex(21885);
		UIModsWriteCastLines(hList, pwszOut, nMax, sganModAttackSkillStats, gcModAttackSkillStats, pwszText, &fWritten, fNewLines);
		pwszText = (const Unicode *)D2LangStrGetStringByIndex(21886);
		UIModsWriteCastLines(hList, pwszOut, nMax, sganModHitSkillStats, gcModHitSkillStats, pwszText, &fWritten, fNewLines);
		pwszText = (const Unicode *)D2LangStrGetStringByIndex(21887);
		UIModsWriteCastLines(hList, pwszOut, nMax, sganModStruckSkillStats, gcModStruckSkillStats, pwszText, &fWritten, fNewLines);
	}
	UIModsWriteByTimeLines(hList, pwszOut, nMax, &fWritten, fNewLines);
	if (hUnit->eType == UNIT_ITEM)
	{
		ptItemStats = (const ITEMSTXT *)D2CommonItemTblsGetItemStats(hUnit->dwClassId);
		if (!ptItemStats->nodurability && ptItemStats->durability && !D2CommonStatsUnitCalcMaxDurability(hUnit))
		{
			pwszText = (const Unicode *)D2LangStrGetStringByIndex(21240);
			if (fWritten && !fNewLines)
			{
				Unicode::strcat((Unicode *)pwszOut, pwszComma);
				Unicode::strcat((Unicode *)pwszOut, pwszSpace);
			}
			fWritten = TRUE;
			Unicode::strcat((Unicode *)pwszOut, pwszText);
			if (fNewLines)
				Unicode::strcat((Unicode *)pwszOut, pwszEnd);
		}
	}
	D2CommonStatsListFree(hList);
}

void __fastcall UIModsReadRanges(UNIT *hUnit, DWORD hList, MODRANGE *atRange)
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
		case 48: atRange[4].nMin = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 49: atRange[4].nMax = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 50: atRange[3].nMin = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 51: atRange[3].nMax = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 52: atRange[6].nMin = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 53: atRange[6].nMax = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 54: atRange[2].nMin = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 55: atRange[2].nMax = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 57: atRange[5].nMin = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 58: atRange[5].nMax = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 59:
			atRange[5].nLength = (int)D2CommonStatsListGetValueA(hList, nStat);
			atRange[5].nCount = D2CommonStatsUnitGetValue(hUnit, 326);
			break;
		case 21:
			atRange[0].nMin = (int)D2CommonStatsListGetValueA(hList, nStat);
			if (!atRange[0].nMin)
				atRange[0].nMin = (int)D2CommonStatsListGetValueA(hList, 23);
			break;
		case 22:
			atRange[0].nMax = (int)D2CommonStatsListGetValueA(hList, nStat);
			if (!atRange[0].nMax)
				atRange[0].nMax = (int)D2CommonStatsListGetValueA(hList, 24);
			break;
		case 18: atRange[1].nMin = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		case 17: atRange[1].nMax = (int)D2CommonStatsListGetValueA(hList, nStat); break;
		}
	}
	for (i = 0; i < 7; i++)
	{
		if (atRange[i].nMin > 0 && atRange[i].nMax > 0)
			atRange[i].fBoth = TRUE;
	}
}

void __fastcall UIModsWriteItemStatLines(UNIT *ptItem, WORD *pwszOut, DWORD dwMax, BOOL fArg8, const WORD *pwszInsert)
{
	Unicode wszText[1024];
	const Unicode *pwszEnd;
	const Unicode *pwszF0c;
	int nLength;
	int i;

	wszText[0] = 0;
	UIModsWriteStatLines(ptItem, (WORD *)wszText, 1024, TRUE, 0, 167, 64, fArg8);
	if (!pwszInsert)
	{
		Unicode::strcat((Unicode *)pwszOut, wszText);
		return;
	}
	nLength = Unicode::strlen(wszText);
	if (!nLength)
	{
		Unicode::strcat((Unicode *)pwszOut, wszText);
		return;
	}
	for (i = nLength - 2; i > 0; i--)
	{
		if (((WORD *)wszText)[i] == '\n')
			break;
	}
	if (i <= 0)
	{
		Unicode::strcat((Unicode *)pwszOut, (const Unicode *)pwszInsert);
		Unicode::strcat((Unicode *)pwszOut, wszText);
		return;
	}
	pwszEnd = (const Unicode *)D2LangStrGetStringByIndex(3998);
	pwszF0c = (const Unicode *)D2LangStrGetStringByIndex(3852);
	((WORD *)wszText)[i] = 0;
	Unicode::strcat((Unicode *)pwszOut, wszText);
	Unicode::strcat((Unicode *)pwszOut, pwszEnd);
	Unicode::strcat((Unicode *)pwszOut, (const Unicode *)pwszInsert);
	if (((WORD *)wszText)[nLength - 1] == '\n')
		((WORD *)wszText)[nLength - 1] = 0;
	Unicode::strcat((Unicode *)pwszOut, (const Unicode *)&((WORD *)wszText)[i + 1]);
	Unicode::strcat((Unicode *)pwszOut, pwszF0c);
	Unicode::strcat((Unicode *)pwszOut, pwszEnd);
}

void __fastcall UIModsWriteSetItemLines(UNIT *ptUnit, UNIT *ptItem, WORD *pwszText, int nMax)
{
	SETITEMINFO *ptSetItemInfo;
	DWORD dwItems;
	int nItems;
	int nIndex;
	int nState;
	int i;

	if (D2CommonITEMSDataGetModType(ptItem) != 5)
		return;
	ptSetItemInfo = (SETITEMINFO *)D2CommonITEMSGetSetItemInfo((DWORD)ptItem);
	if (!ptSetItemInfo)
		return;
	switch (ptSetItemInfo->add)
	{
	case 2:
		dwItems = D2CommonITEMSGetSetCompletionRecord((DWORD)ptUnit, (DWORD)ptItem, 1);
		nItems = (dwItems >= 64 ? 0 : sgcanModsSetItemCount[dwItems]) - 1;
		for (i = 0; i < nItems; i++)
			UIModsWriteStatLines(ptItem, pwszText, nMax, FALSE, sgadwModsSetStates[i], 0, 0, TRUE);
		break;
	case 1:
		dwItems = D2CommonITEMSGetSetCompletionRecord((DWORD)ptUnit, (DWORD)ptItem, 0);
		nIndex = D2CommonITEMSGetIndexInSet((DWORD)ptItem);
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

void __fastcall UIModsWriteSetBonusLines(UNIT *ptPlayer, UNIT *ptItem, WORD *pwszText, int nMax)
{
	DWORD dwSet;
	DWORD ptList;
	int i;

	if (D2CommonITEMSDataGetModType(ptItem) != 5)
		return;
	dwSet = D2CommonITEMSDataGetUniqueOrSetRow(ptItem);
	for (i = 0; i < 6; i++)
	{
		ptList = (DWORD)D2CommonStatsFindListByState(ptPlayer, sgadwModsSetStates[i]);
		if (ptList && dwSet == D2CommonStatsListGetValueA(ptList, 71))
		{
			UIModsWriteStatLines(ptPlayer, pwszText, nMax, FALSE, sgadwModsSetStates[i], 0, 0, TRUE);
			return;
		}
	}
}

int __fastcall UIModsWriteRangeLine(MODRANGE *ptRange, int nStat, WORD *pwszText)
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
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3612), nMax);
		else
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3613), nMin, nMax);
		nResult = 1;
		break;
	case 54:
		if (!ptRange[2].fBoth)
			return 0;
		nMin = ptRange[2].nMin;
		nMax = ptRange[2].nMax;
		if (nMin >= nMax)
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3614), nMax);
		else
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3615), nMin, nMax);
		nResult = 1;
		break;
	case 50:
		if (!ptRange[3].fBoth)
			return 0;
		nMin = ptRange[3].nMin;
		nMax = ptRange[3].nMax;
		if (nMin >= nMax)
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3616), nMax);
		else
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3617), nMin, nMax);
		nResult = 1;
		break;
	case 52:
		if (!ptRange[6].fBoth)
			return 0;
		nMin = ptRange[6].nMin;
		nMax = ptRange[6].nMax;
		if (nMin >= nMax)
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3618), nMax);
		else
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3619), nMin, nMax);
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
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3620), ptRange[5].nMax, ptRange[5].nLength / 25);
		else
			Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3621), ptRange[5].nMin, ptRange[5].nMax, ptRange[5].nLength / 25);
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
		Unicode::sprintf(256, wszLine, (const Unicode *)D2LangStrGetStringByIndex(3623), nMin, nMax);
		nResult = 1;
		break;
	case 18:
		pwszPercent = (const Unicode *)D2LangStrGetStringByIndex(4001);
		pwszSpace = (const Unicode *)D2LangStrGetStringByIndex(3995);
		pwszPlus = (const Unicode *)D2LangStrGetStringByIndex(4002);
		Unicode wszNumber[10];
		StormSStrPrintf(szNumber, 10, "%i", ptRange[1].nMin);
		Unicode::toUnicode(wszNumber, szNumber, 9);
		if (!ptRange[1].fBoth)
			return 0;
		Unicode::strcpy(wszLine, pwszPlus);
		Unicode::strcat(wszLine, wszNumber);
		Unicode::strcat(wszLine, pwszPercent);
		Unicode::strcat(wszLine, pwszSpace);
		Unicode::strcat(wszLine, (const Unicode *)D2LangStrGetStringByIndex(10023));
		nResult = 1;
		break;
	}
	if (nResult)
		Unicode::strcat((Unicode *)pwszText, wszLine);
	return nResult;
}
