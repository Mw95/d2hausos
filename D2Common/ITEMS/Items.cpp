#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\ITEMS\\Items.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"

struct D2SEED * __stdcall ITEMSGetItemSeed(HUNIT hItem);
void __stdcall ITEMSDataSetUniqueOrSetRow(HUNIT hItem, DWORD dwValue);

extern const DWORD sgcadwItemSkillStats[];
extern DWORD sgcnItemSkillStats;
extern const DWORD sgcadwItemSkillTabStats[];
extern DWORD sgcnItemSkillTabStats;
void __stdcall LoggingUnpackDword(int nPacked, DWORD *pdwLow, int *pnHigh);
int __stdcall StatsUnitCalcArmorClass(HUNIT hUnit);
DWORD __stdcall ITEMSTestEthereal(HUNIT hItem);
BOOL __stdcall ITEMSIsClassSpecific(HUNIT hItem);
int __stdcall ITEMSGetStaffMods(HUNIT hItem);
BOOL __stdcall ITEMSTestModTypeMagicOrAbove(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeMaxStack(HUNIT hItem);
DWORD __stdcall ITEMSGetNormalCode(HUNIT hItem);
WORD __stdcall ITEMSDataGetVersion(HUNIT hItem);
BOOL __stdcall ITEMSTestHasCharges(HUNIT hItem, BOOL *pfFull);
BOOL __stdcall ITEMSTestTypeHasDurability(HUNIT hItem);
int __stdcall StatsUnitCalcMaxDurability(HUNIT hUnit);
int __stdcall ITEMSGetIndexInSet(HUNIT hItem);
DWORD __fastcall ITEMSCalcPrice(HUNIT hUnit, int nDifficulty, DWORD dwQuestArg, int nVendor, int nType, int nPlayerLevel);

DWORD __stdcall ITEMSGetTypeStackable(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeThrowable(HUNIT hItem);
int __stdcall ITEMSGetClassSpecific(HUNIT hItem);

struct RUNEWORDSTBLDESC
{
	int nSize;
	PTRUNESTXT ptRuneWords;
};
typedef struct RUNEWORDSTBLDESC RUNEWORDSTBLDESC;
RUNEWORDSTBLDESC * __fastcall ItemTblsGetRuneWordDesc(void);

extern "C" void __stdcall FogOrdinal10131(DWORD);
#define FogBitManipByteAlign(ptBuffer) FogOrdinal10131((DWORD)(ptBuffer))

const DWORD sgcadwItemSkillStats[] = { 107, 108, 109, 181, 182, 183, 184, 185, 186, 187 };
const DWORD sgcadwItemSkillTabStats[] = { 188, 189, 190, 191, 192, 193 };
static const int sgcanItemAttackSkillStats[] = { 195, 196, 197 };
extern const int scnItemAttackSkillStats = sizeof(sgcanItemAttackSkillStats) / sizeof(sgcanItemAttackSkillStats[0]);
static const int sgcanItemHitSkillStats[] = { 198, 199, 200 };
extern const int scnItemHitSkillStats = sizeof(sgcanItemHitSkillStats) / sizeof(sgcanItemHitSkillStats[0]);
static const int sgcanItemGetHitSkillStats[] = { 201, 202, 203 };
extern const int scnItemGetHitSkillStats = sizeof(sgcanItemGetHitSkillStats) / sizeof(sgcanItemGetHitSkillStats[0]);
static const int sgcanItemChargedSkillStats[] = { 204, 205, 206, 207, 208, 209, 210, 211, 212, 213 };
extern const int scnItemChargedSkillStats = sizeof(sgcanItemChargedSkillStats) / sizeof(sgcanItemChargedSkillStats[0]);

void __stdcall ITEMSCreateItemData(DWORD dwPool, HUNIT hItem)
{
	PTITEMDATA ptItemData;
	int i;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 489
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataInit. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
#line 490
		D2ASSERT(hItem);
#line 491
		D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	}
#line 494
	ptItemData = (PTITEMDATA)D2ALLOCPOOL(dwPool, sizeof(ITEMDATA));
#line 495
	D2ASSERT(ptItemData);
	for (i = 0; i < (int)(sizeof(ITEMDATA) / sizeof(DWORD)); i++)
		((DWORD *)ptItemData)[i] = 0;
	ptItemData->dwOwnerId = (DWORD)-1;
	hItem->uTypeData = (DWORD)ptItemData;
}

void __stdcall ITEMSFreeItemData(DWORD dwPool, HUNIT hItem)
{
	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 510
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataRelease. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
#line 511
		D2ASSERT(hItem);
#line 512
		D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	}
#line 516
	D2FREEPOOL(dwPool, hItem->uTypeData);
}

int __fastcall ITEMSGetLastSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	DWORD i;

#line 524
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < sgcnItemSkillStats; i++)
	{
		if ((int)D2CommonStatsGetTotalValue(hItem, sgcadwItemSkillStats[i]) <= 0)
			break;
		nLastStat = sgcadwItemSkillStats[i];
	}
	if (pnFreeStat != NULL && i < sgcnItemSkillStats)
		*pnFreeStat = sgcadwItemSkillStats[i];
	return nLastStat;
}

PTSTATLIST __stdcall StatsGetListWithStateOrFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag);
PTSTATLIST __stdcall StatsGetNextListWithFlag(PTSTATLIST ptList, DWORD dwFlag);
DWORD __stdcall StatsGetListState(PTSTATLIST ptList);

int __fastcall ITEMSFindSkillStat(HUNIT hItem, int nSkill)
{
	DWORD i;
	int nStat;
	DWORD dwValue;
	int nLevel;
	DWORD dwSkill;
	PTSTATLIST ptList;

#line 545
	D2ASSERT(hItem);
	for (i = 0; i < sgcnItemSkillStats; i++)
	{
		nStat = sgcadwItemSkillStats[i];
		dwValue = D2CommonStatsGetTotalValue(hItem, nStat);
		if (dwValue == 0)
			return nStat;
		for (ptList = StatsGetListWithStateOrFlag(hItem, 0, 64); ptList != NULL; ptList = StatsGetNextListWithFlag(ptList, 64))
		{
			if (!StatsGetListState(ptList))
				continue;
			dwValue = D2CommonStatsListGetValueB(ptList, nStat);
			nLevel = 0;
			LoggingUnpackDword((int)dwValue, &dwSkill, &nLevel);
			if ((int)dwSkill == nSkill)
				return nStat;
		}
	}
	return -1;
}

int __fastcall ITEMSGetLastSkillTabStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	DWORD i;

#line 587
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < sgcnItemSkillTabStats; i++)
	{
		if ((int)D2CommonStatsGetTotalValue(hItem, sgcadwItemSkillTabStats[i]) <= 0)
			break;
		nLastStat = sgcadwItemSkillTabStats[i];
	}
	if (pnFreeStat != NULL && i < sgcnItemSkillTabStats)
		*pnFreeStat = sgcadwItemSkillTabStats[i];
	return nLastStat;
}

int __fastcall ITEMSGetLastAttackSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	int i;

#line 617
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < scnItemAttackSkillStats; i++)
	{
		if ((int)D2CommonStatsGetTotalValue(hItem, sgcanItemAttackSkillStats[i]) <= 0)
			break;
		nLastStat = sgcanItemAttackSkillStats[i];
	}
	if (pnFreeStat != NULL)
		*pnFreeStat = i < scnItemAttackSkillStats ? sgcanItemAttackSkillStats[i] : -1;
	return nLastStat;
}

int __fastcall ITEMSGetLastHitSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	int i;

#line 648
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < scnItemHitSkillStats; i++)
	{
		if ((int)D2CommonStatsGetTotalValue(hItem, sgcanItemHitSkillStats[i]) <= 0)
			break;
		nLastStat = sgcanItemHitSkillStats[i];
	}
	if (pnFreeStat != NULL)
		*pnFreeStat = i < scnItemHitSkillStats ? sgcanItemHitSkillStats[i] : -1;
	return nLastStat;
}

int __fastcall ITEMSGetLastGetHitSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	int i;

#line 679
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < scnItemGetHitSkillStats; i++)
	{
		if ((int)D2CommonStatsGetTotalValue(hItem, sgcanItemGetHitSkillStats[i]) <= 0)
			break;
		nLastStat = sgcanItemGetHitSkillStats[i];
	}
	if (pnFreeStat != NULL)
		*pnFreeStat = i < scnItemGetHitSkillStats ? sgcanItemGetHitSkillStats[i] : -1;
	return nLastStat;
}

int __fastcall ITEMSGetLastChargedSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	int i;

#line 718
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < scnItemChargedSkillStats; i++)
	{
		if ((int)D2CommonStatsGetTotalValue(hItem, sgcanItemChargedSkillStats[i]) <= 0)
			break;
		nLastStat = sgcanItemChargedSkillStats[i];
	}
	if (pnFreeStat != NULL)
		*pnFreeStat = i < scnItemChargedSkillStats ? sgcanItemChargedSkillStats[i] : -1;
	return nLastStat;
}

BYTE __stdcall ITEMSGetCategory(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 746
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetBodyLocation. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 751
	D2ASSERT(ptItemData);
	return ptItemData->bCategory;
}

void __stdcall ITEMSSetCategory(HUNIT hItem, BYTE bCategory)
{
	PTITEMDATA ptItemData;

#line 760
	D2ASSERT(hItem);
#line 761
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 764
	D2ASSERT(ptItemData);
	ptItemData->bCategory = bCategory;
}

struct D2SEED * __stdcall ITEMSGetItemSeed(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 777
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetHRand. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return NULL;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 782
	D2ASSERT(ptItemData);
	return &ptItemData->tSeed;
}

void __stdcall ITEMSAdvanceItemSeed(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 791
	D2ASSERT(hItem);
#line 792
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 795
	D2ASSERT(ptItemData);
	D2CommonSeedInit(&ptItemData->tSeed);
}

DWORD __stdcall ITEMSGetItemSeedValue(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 804
	D2ASSERT(hItem);
#line 805
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 808
	D2ASSERT(ptItemData);
	return ptItemData->dwSeedValue;
}

void __stdcall ITEMSSetItemSeedValue(HUNIT hItem, DWORD dwSeedValue)
{
	PTITEMDATA ptItemData;

#line 817
	D2ASSERT(hItem);
#line 818
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 821
	D2ASSERT(ptItemData);
	ptItemData->dwSeedValue = dwSeedValue;
}

DWORD __stdcall ITEMSDataGetModType(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 830
	D2ASSERT(hItem);
#line 831
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 834
	D2ASSERT(ptItemData);
	return ptItemData->dwModType;
}

void __stdcall ITEMSDataSetModType(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 843
	D2ASSERT(hItem);
#line 844
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 847
	D2ASSERT(ptItemData);
	ptItemData->dwModType = dwValue;
}

WORD __stdcall ITEMSDataGetMagicPrefixAt(HUNIT hItem, int nIndex)
{
	PTITEMDATA ptItemData;

#line 856
	D2ASSERT(hItem);
#line 857
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 860
	D2ASSERT(ptItemData);
	return ptItemData->awMagicPrefixes[nIndex];
}

void __stdcall ITEMSDataSetMagicPrefixAt(HUNIT hItem, WORD wValue, int nIndex)
{
	PTITEMDATA ptItemData;

#line 869
	D2ASSERT(hItem);
#line 870
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 873
	D2ASSERT(ptItemData);
	ptItemData->awMagicPrefixes[nIndex] = wValue;
}

WORD __stdcall ITEMSDataGetAutoAffix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 882
	D2ASSERT(hItem);
#line 883
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 886
	D2ASSERT(ptItemData);
	return ptItemData->wAutoAffix;
}

void __stdcall ITEMSDataSetAutoAffix(HUNIT hItem, WORD wValue)
{
	PTITEMDATA ptItemData;

#line 895
	D2ASSERT(hItem);
#line 896
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 899
	D2ASSERT(ptItemData);
	ptItemData->wAutoAffix = wValue;
}

WORD __stdcall ITEMSDataGetMagicSuffixAt(HUNIT hItem, int nIndex)
{
	PTITEMDATA ptItemData;

#line 908
	D2ASSERT(hItem);
#line 909
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 912
	D2ASSERT(ptItemData);
	return ptItemData->awMagicSuffixes[nIndex];
}

void __stdcall ITEMSDataSetMagicSuffixAt(HUNIT hItem, WORD wValue, int nIndex)
{
	PTITEMDATA ptItemData;

#line 921
	D2ASSERT(hItem);
#line 922
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 925
	D2ASSERT(ptItemData);
	ptItemData->awMagicSuffixes[nIndex] = wValue;
}

WORD __stdcall ITEMSDataGetRarePrefix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 934
	D2ASSERT(hItem);
#line 935
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 938
	D2ASSERT(ptItemData);
	return ptItemData->wRarePrefix;
}

void __stdcall ITEMSDataSetRarePrefix(HUNIT hItem, WORD wValue)
{
	PTITEMDATA ptItemData;

#line 947
	D2ASSERT(hItem);
#line 948
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 951
	D2ASSERT(ptItemData);
	ptItemData->wRarePrefix = wValue;
}

WORD __stdcall ITEMSDataGetRareSuffix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 960
	D2ASSERT(hItem);
#line 961
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 964
	D2ASSERT(ptItemData);
	return ptItemData->wRareSuffix;
}

void __stdcall ITEMSDataSetRareSuffix(HUNIT hItem, WORD wValue)
{
	PTITEMDATA ptItemData;

#line 973
	D2ASSERT(hItem);
#line 974
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 977
	D2ASSERT(ptItemData);
	ptItemData->wRareSuffix = wValue;
}

#define ITEMSDataTestFlags(hItem, dwMask) ITEMSDataTestFlagsDebug(hItem, dwMask, __LINE__, D2_THIS_FILE)

DWORD __stdcall ITEMSDataTestFlagsDebug(HUNIT hItem, DWORD dwMask, int nLine, const char *pszFile)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataTestFlags. From FILE: %s  LINE: %d", pszFile, nLine);
		return 0;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 995
	D2ASSERT(ptItemData);
	return ptItemData->dwFlags & dwMask;
}

void __stdcall ITEMSDataSetFlags(HUNIT hItem, DWORD dwMask, DWORD fSet)
{
	PTITEMDATA ptItemData;

#line 1004
	D2ASSERT(hItem);
#line 1005
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1008
	D2ASSERT(ptItemData);
	if (fSet)
		ptItemData->dwFlags |= dwMask;
	else
		ptItemData->dwFlags &= ~dwMask;
}

DWORD __stdcall ITEMSDataGetFlags(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1017
	D2ASSERT(hItem);
#line 1018
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1021
	D2ASSERT(ptItemData);
	return ptItemData->dwFlags;
}

DWORD __stdcall ITEMSDataTestCmdFlags(HUNIT hItem, DWORD dwMask)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1034
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataTestCmdFlags. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1039
	D2ASSERT(ptItemData);
	return ptItemData->dwCmdFlags & dwMask;
}

void __stdcall ITEMSDataSetCmdFlags(HUNIT hItem, DWORD dwMask, DWORD fSet)
{
	PTITEMDATA ptItemData;

#line 1048
	D2ASSERT(hItem);
#line 1049
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1052
	D2ASSERT(ptItemData);
	if (fSet)
		ptItemData->dwCmdFlags |= dwMask;
	else
		ptItemData->dwCmdFlags &= ~dwMask;
}

DWORD __stdcall ITEMSDataGetCmdFlags(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1061
	D2ASSERT(hItem);
#line 1062
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1065
	D2ASSERT(ptItemData);
	return ptItemData->dwCmdFlags;
}

DWORD __stdcall ITEMSGetLevelId(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
		return 1;
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1100
	D2ASSERT(ptItemData);
	if ((int)ptItemData->nLevelId < 1)
		ptItemData->nLevelId = 1;
	return ptItemData->nLevelId;
}

void __stdcall ITEMSSetLevelId(HUNIT hItem, DWORD nLevelId)
{
	PTITEMDATA ptItemData;

#line 1128
	D2ASSERT(hItem);
#line 1129
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1132
	D2ASSERT(ptItemData);
	if ((int)nLevelId < 1)
		nLevelId = 1;
	ptItemData->nLevelId = nLevelId;
}

BYTE __stdcall ITEMSDataGetPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1163
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetPage. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 255;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1168
	D2ASSERT(ptItemData);
	return ptItemData->bPage;
}

void __stdcall ITEMSDataSetPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1177
	D2ASSERT(hItem);
#line 1178
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1181
	D2ASSERT(ptItemData);
	ptItemData->bPage = bValue;
}

BYTE __stdcall ITEMSDataGetSwapPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1190
	D2ASSERT(hItem);
#line 1191
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1194
	D2ASSERT(ptItemData);
	return ptItemData->bSwapPage;
}

void __stdcall ITEMSDataSetSwapPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1203
	D2ASSERT(hItem);
#line 1204
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1207
	D2ASSERT(ptItemData);
	ptItemData->bSwapPage = bValue;
}

BYTE __stdcall ITEMSDataGetPreviousPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1217
	D2ASSERT(hItem);
#line 1218
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1221
	D2ASSERT(ptItemData);
	return ptItemData->bPreviousPage;
}

void __stdcall ITEMSDataSetPreviousPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1230
	D2ASSERT(hItem);
#line 1231
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1234
	D2ASSERT(ptItemData);
	ptItemData->bPreviousPage = bValue;
}

char * __stdcall ITEMSGetNameBuffer(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1243
	D2ASSERT(hItem);
#line 1244
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1247
	D2ASSERT(ptItemData);
	return ptItemData->achBuf;
}

void __stdcall ITEMSSetNameBuffer(HUNIT hItem, const char *pszSrc)
{
	PTITEMDATA ptItemData;

#line 1256
	D2ASSERT(hItem);
#line 1257
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1260
	D2ASSERT(ptItemData);
	strcpy(ptItemData->achBuf, pszSrc);
}

BYTE __stdcall ITEMSDataGetEarLevel(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1269
	D2ASSERT(hItem);
#line 1270
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1273
	D2ASSERT(ptItemData);
	return ptItemData->bEarLevel;
}

void __stdcall ITEMSDataSetEarLevel(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1282
	D2ASSERT(hItem);
#line 1283
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1286
	D2ASSERT(ptItemData);
	ptItemData->bEarLevel = bValue;
}

BYTE __stdcall ITEMSDataGetGfxIndex(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1295
	D2ASSERT(hItem);
#line 1296
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1299
	D2ASSERT(ptItemData);
	return ptItemData->bGfxIndex;
}

void __stdcall ITEMSDataSetGfxIndex(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1327
	D2ASSERT(hItem);
#line 1328
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1331
	D2ASSERT(ptItemData);
	ptItemData->bGfxIndex = bValue;
}

struct ITEMMODCOSTREC
{
	DWORD	field_00;
	DWORD	field_04;
};
typedef struct ITEMMODCOSTREC ITEMMODCOSTREC;

extern ITEMMODCOSTREC sgtModCostTbl[];
extern DWORD sgnModCostSize;
ITEMMODCOSTREC sgtModCostTbl[319] =
{
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 8 }, { 1, 8 },
	{ 1, 8 }, { 1, 8 }, { 1, 8 }, { 1, 8 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 2, 100 }, { 0, 0 }, { 2, 100 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 2, 100 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};
DWORD sgnModCostSize = arrsize(sgtModCostTbl);

static DWORD __fastcall ITEMSCostCalcByDefense(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType);
static DWORD __fastcall ITEMSCostCalcPlain(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType);
extern PFNITEMCOSTCALC sgapfnCostCalc[];
extern int sgnCostCalc;
PFNITEMCOSTCALC sgapfnCostCalc[] = { NULL, ITEMSCostCalcByDefense, ITEMSCostCalcPlain };
int sgnCostCalc = arrsize(sgapfnCostCalc);
extern DWORD sgcadwVendorQuests[];
DWORD sgcadwVendorQuests[5] = { 4, 9, 17, 41, 41 };
DWORD sgcnItemSkillStats = arrsize(sgcadwItemSkillStats);
DWORD sgcnItemSkillTabStats = arrsize(sgcadwItemSkillTabStats);

static DWORD sgPotionTierTbl1[5] =
	{ 540110952u, 540176488u, 540242024u, 540307560u, 540373096u };
static int sgnPotionTierCount1 = 5;
static DWORD sgPotionTierTbl2[5] =
	{ 540110957u, 540176493u, 540242029u, 540307565u, 540373101u };
static int sgnPotionTierCount2 = 5;
static DWORD sgPotionTierTbl3[2] =
	{ 543979122u, 544437874u };
static int sgnPotionTierCount3 = 2;

struct ITEMWCLASSREC
{
	DWORD	dwCode;
	WORD	wIndex;
	WORD	unobserved_6;
};
typedef struct ITEMWCLASSREC ITEMWCLASSREC;

static ITEMWCLASSREC sgtWClassTbl[] =
{
	{ 544698210, 1, 0 },
	{ 544434225, 2, 0 },
	{ 544499761, 3, 0 },
	{ 543585395, 4, 0 },
	{ 544434226, 5, 0 },
	{ 544499762, 6, 0 },
	{ 544694904, 7, 0 },
	{ 540111976, 12, 0 },
};
static DWORD sgnWClassTblSize = arrsize(sgtWClassTbl);

DWORD __stdcall ITEMSGetTypeThrowableNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeNoCheck(DWORD dwItemClassIndex);

static BOOL ITEMSTestRepairQuantity(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetType(hItem);
	if (eType >= ptItemTypesTbl->nSize)
		return FALSE;
	if (!ptItemTypesTbl->ptItemTypeStats[eType].repair)
		return FALSE;
	if (ITEMSGetTypeThrowable(hItem) && ITEMSGetTypeStackable(hItem) && !ITEMSTestEthereal(hItem))
		return TRUE;
	return FALSE;
}

static DWORD ITEMSGetRepairByIndex(int eType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1375
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].repair;
}

DWORD __stdcall ITEMSTestRepairable(HUNIT hItem)
{
	DWORD dwRepair;
	BOOL fFull;
	int eType;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1346
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSCanBeRepaired. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	if (!ITEMSDataTestFlags(hItem, 16))
		return 0;
	if (ITEMSTestEthereal(hItem))
		return 0;
	if (ITEMSTestHasCharges(hItem, &fFull) && !fFull)
		return TRUE;
	if (hItem->eType != UNIT_ITEM)
		eType = 1;
	else
		eType = (int)ITEMSGetTypeNoCheck(hItem->dwClassId);
	dwRepair = ITEMSGetRepairByIndex(eType);
	if (!dwRepair)
		return 0;
	if (ITEMSTestRepairQuantity(hItem))
		return TRUE;
	if (ITEMSTestTypeHasDurability(hItem))
		return dwRepair;
	return 0;
}

int __stdcall ITEMSGetShootsByIndex(int eType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1416
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].shoots;
}

int __stdcall ITEMSGetShoots(HUNIT hItem)
{
	if (!hItem)
		return 0;
	return ITEMSGetShootsByIndex(ITEMSGetType(hItem));
}

int __stdcall ITEMSGetQuiverByIndex(int eType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1451
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].quiver;
}

int __stdcall ITEMSGetQuiver(HUNIT hItem)
{
	if (!hItem)
		return 0;
	return ITEMSGetQuiverByIndex(ITEMSGetType(hItem));
}

BOOL __stdcall ITEMSAutoStacksByIndex(int eType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1487
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].autostack;
}

BOOL __stdcall ITEMSAutoStacks(HUNIT hItem)
{
#line 1522
	return ITEMSAutoStacksByIndex(ITEMSGetType(hItem));
}

BOOL __stdcall ITEMSIsReload(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1514
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].reload;
}

BOOL __stdcall ITEMSIsReEquip(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1543
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].reequip;
}

BYTE __stdcall ITEMSGetStorePage(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1569
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	if (ptItemTypesTbl->ptItemTypeStats[eType].storepage == 255)
		return (BYTE)-1;
	return ptItemTypesTbl->ptItemTypeStats[eType].storepage;
}

BYTE __stdcall ITEMSGetVarInvGfx(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1592
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].bVarInvGfx;
}

const char * __stdcall ITEMSGetVarInvGfxFile(HUNIT hItem, int nVariant)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1621
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
#line 1622
	D2ASSERT(ptItemTypesTbl->ptItemTypeStats[eType].bVarInvGfx);
	nVariant = min(max(nVariant, 0), ptItemTypesTbl->ptItemTypeStats[eType].bVarInvGfx - 1);
	return ptItemTypesTbl->ptItemTypeStats[eType].invgfx[nVariant];
}

BOOL __stdcall ITEMSIsMagicOnly(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1655
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].rare;
}

BOOL __stdcall ITEMSIsNormalOnly(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1669
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].magic;
}

BOOL __stdcall ITEMSIsTypeNormal(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1692
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].normal;
}

DWORD __stdcall ITEMSGetTypeWClass(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1701
	D2ASSERT(hItem);
#line 1702
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1705
	D2ASSERT(ptStats);
	return ptStats->wclass;
}

DWORD __stdcall ITEMSGetTypeTwoHandedWClass(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1714
	D2ASSERT(hItem);
#line 1715
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1718
	D2ASSERT(ptStats);
	return ptStats->dwTwoHandedWClass;
}

DWORD __stdcall ITEMSGetTypeCode(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1732
	D2ASSERT(hItem);
#line 1733
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1736
	D2ASSERT(ptStats);
	return ptStats->code;
}

DWORD __stdcall ITEMSGetTypeAlternateGfxOrCode(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1745
	D2ASSERT(hItem);
#line 1746
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1749
	D2ASSERT(ptStats);
	if (ptStats->alternategfx != 0)
		return ptStats->alternategfx;
	return ptStats->code;
}

BYTE __stdcall ITEMSGetTypeComponent(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1758
	D2ASSERT(hItem);
#line 1759
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1762
	D2ASSERT(ptStats);
	return ptStats->component;
}

void __stdcall ITEMSGetTypeInvWidthHeight(HUNIT hItem, BYTE *pbInvWidth, BYTE *pbInvHeight, const char *pszFile, int nLine)
{
	PTITEMTYPEDATA ptStats;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1779
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSGetItemDimensions. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return;
	}
	ptStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1784
	D2ASSERT(ptStats);
	*pbInvWidth = ptStats->invwidth;
	*pbInvHeight = ptStats->invheight;
}

void __stdcall ITEMSGetTypeBodyLocs(HUNIT hItem, BYTE *pbBodyLoc1, BYTE *pbBodyLoc2)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1802
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSGetBodyLocs. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return;
	}
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetType(hItem);
	if (eType >= ptItemTypesTbl->nSize)
	{
#line 1812
		FogErrorManagerLog("would have crashed again at line %d file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	*pbBodyLoc1 = ptItemTypesTbl->ptItemTypeStats[eType].bodyloc1;
	*pbBodyLoc2 = ptItemTypesTbl->ptItemTypeStats[eType].bodyloc2;
}

DWORD __stdcall ITEMSGetType(HUNIT hItem)
{
#line 1834
	D2ASSERT(hItem);
#line 4393
	if (UnitGetType(hItem) != UNIT_ITEM)
		return 1;
	return ITEMSGetTypeNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 1850
	D2ASSERT(ptItemStats);
	return ptItemStats->type;
}

BYTE __stdcall ITEMSGetTypeLevel(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1859
	D2ASSERT(hItem);
#line 1860
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1863
	D2ASSERT(ptStats);
	return ptStats->level;
}

DWORD __stdcall ITEMSMaskFlags(DWORD dwFlagsA, DWORD dwFlagsB)
{
	return dwFlagsA & dwFlagsB;
}

void __stdcall ITEMSSetOrClearFlags(DWORD *pdwFlags, DWORD dwMask, DWORD fSet)
{
	if (fSet)
		*pdwFlags = *pdwFlags | dwMask;
	else
		*pdwFlags = *pdwFlags & ~dwMask;
}

static int __fastcall ITEMSCalcRequiredLevel(HUNIT hItem, HUNIT hUnit);
DWORD __stdcall ITEMSGetTypeHasInv(HUNIT hItem);
int __stdcall ITEMSGetRequiredLevel(HUNIT hItem, HUNIT hUnit);

static int ITEMSSumSocketedStat(HUNIT hItem, int nStat)
{
	PTINVLISTNODE ptNode;
	int nSum;
	DWORD dwInventory;

	nSum = 0;
	if (ITEMSGetTypeHasInv(hItem))
	{
		dwInventory = hItem->ptInventory;
		for (ptNode = (PTINVLISTNODE)D2CommonINVENTORYGetCategoryListHead(dwInventory); ptNode != NULL; ptNode = (PTINVLISTNODE)D2CommonINVENTORYNodeGetNext(ptNode))
		{
			HUNIT hSocketed = (HUNIT)D2CommonINVENTORYNodeGetKeyA(ptNode);
			if (hItem->dwMode == 1)
				nSum += D2CommonStatsUnitGetValue(hSocketed, nStat);
		}
	}
	return nSum;
}

DWORD __stdcall ITEMSTestFitsInventorySpace(HUNIT hItem, HUNIT hOwner, BOOL fSockets, int *pnFitsWidth, int *pnFitsHeight, int *pnFitsCount)
{
	PTITEMTYPEDATA ptItemStats;
	DWORD dwSocketFlag;
	int nStatVal;
	int nWidthScaled, nHeightScaled;
	int nWidthStatResult, nHeightStatResult, nCountStatResult;
	int nSocketSum;
	int nRequiredLevel;
	int fFitsWidth, fFitsHeight, fFitsCount;
	int eType;
	int nClass;

#line 1922
	D2ASSERT(hItem);
#line 1923
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	fFitsWidth = 1;
	fFitsHeight = 1;
	fFitsCount = 1;
	dwSocketFlag = ITEMSDataTestFlags(hItem, 16);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 1930
	D2ASSERT(ptItemStats);

	nHeightScaled = nWidthScaled = 0;
	nStatVal = (int)D2CommonStatsGetTotalValue(hItem, 91);
	if (nStatVal != 0)
	{
		nWidthScaled = ((int)ptItemStats->reqstr * nStatVal) / 100;
		nHeightScaled = ((int)ptItemStats->reqdex * nStatVal) / 100;
	}
#line 1941
	if (ITEMSDataTestFlags(hItem, 4194304))
	{
		nWidthScaled -= 10;
		nHeightScaled -= 10;
	}

	nWidthStatResult = D2CommonStatsUnitGetValue(hOwner, 0);
	if (nWidthStatResult <= 0)
		fFitsWidth = 0;
	else if (nWidthStatResult < (int)ptItemStats->reqstr + nWidthScaled)
		fFitsWidth = 0;
	else if (fSockets && D2CommonStatsTestModifying(hItem))
	{
		nSocketSum = ITEMSSumSocketedStat(hItem, 0);
		nWidthStatResult -= nSocketSum;
		if (nWidthStatResult <= 0)
			fFitsWidth = 0;
		else if (nWidthStatResult < (int)ptItemStats->reqstr + nWidthScaled)
			fFitsWidth = 0;
	}

	nHeightStatResult = D2CommonStatsUnitGetValue(hOwner, 2);
	if (nHeightStatResult <= 0)
		fFitsHeight = 0;
	else if (nHeightStatResult < (int)ptItemStats->reqdex + nHeightScaled)
		fFitsHeight = 0;
	else if (fSockets)
	{
		nSocketSum = ITEMSSumSocketedStat(hItem, 2);
		nHeightStatResult -= nSocketSum;
		if (nHeightStatResult <= 0)
			fFitsHeight = 0;
		if (nHeightStatResult < (int)ptItemStats->reqdex + nHeightScaled)
			fFitsHeight = 0;
	}

	if (dwSocketFlag != 0)
	{
		nRequiredLevel = ITEMSGetRequiredLevel(hItem, hOwner);
		if (nRequiredLevel != -1)
		{
			nCountStatResult = D2CommonStatsUnitGetValue(hOwner, 12);
			if (nCountStatResult < nRequiredLevel)
				fFitsCount = 0;
		}
	}

	if (pnFitsWidth != NULL)
		*pnFitsWidth = fFitsWidth;
	if (pnFitsHeight != NULL)
		*pnFitsHeight = fFitsHeight;
	if (pnFitsCount != NULL)
		*pnFitsCount = fFitsCount;

	if (fFitsWidth && fFitsHeight && fFitsCount && dwSocketFlag != 0)
	{
		eType = ITEMSGetType(hItem);
		if (eType == 18 && D2CommonStatsUnitGetValue(hItem, 70) <= 0)
			return FALSE;
		nClass = ITEMSGetClassSpecific(hItem);
		if (nClass != NUM_PLAYERCLASS)
		{
			if (hOwner->eType == UNIT_MONSTER && (hOwner->dwClassId == 560 || hOwner->dwClassId == 561) && nClass == 4)
				return TRUE;
			if (hOwner->eType != UNIT_PLAYER || nClass != hOwner->dwClassId)
				return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall ITEMSTestUbercodeUnsetNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(dwItemClassIndex);
	if (!ITEMSIsAByIndex(dwItemClassIndex, 50) && !ITEMSIsAByIndex(dwItemClassIndex, 45))
		return FALSE;
	if (ptItemStats->ubercode != ptItemStats->code && ptItemStats->ultracode != ptItemStats->code)
		return FALSE;
	if (ITEMSGetTypeNoCheck(dwItemClassIndex) == 38)
		return FALSE;
	return ptItemStats->quest == 0;
}

BOOL __stdcall ITEMSTestUbercodeUnset(HUNIT hItem)
{
#line 2067
	D2ASSERT(hItem);
#line 2068
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
	return ITEMSTestUbercodeUnsetNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetNormalCode(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

#line 2078
	D2ASSERT(hItem);
#line 2079
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats->normcode)
		return ptItemStats->normcode;
	return ptItemStats->code;
}

static int ITEMSMaxAffixLevel(int nLevel, PTMAGICAFFIXTXT ptAffix, HUNIT hUnit)
{
	if (!ptAffix)
		return nLevel;
	if (ptAffix->Class != 255)
	{
		if (ptAffix->Class == hUnit->dwClassId)
			nLevel = max(nLevel, ptAffix->classlevelreq);
		else
			nLevel = max(nLevel, ptAffix->levelreq);
	}
	else
		nLevel = max(nLevel, ptAffix->levelreq);
	return nLevel;
}

void __stdcall LoggingUnpackDword(int nPacked, DWORD *pdwLow, int *pnHigh);

static int __fastcall ITEMSCalcRequiredLevel(HUNIT hItem, HUNIT hUnit)
{
	int nLevel;
	int nReqLevel;
	int nBonus;
	int nIndex;
	PTMAGICAFFIXTXT ptPrefix;
	PTMAGICAFFIXTXT ptSuffix;
	PTMAGICAFFIXTXT ptAuto;
	PTUNIQUEITEMSTXT ptUniqueMods;
	PTSETITEMSTXT ptSetMods;
	PTITEMSTXT ptItemStats;
	PTINVLISTNODE ptNode;
	HUNIT hSocketed;
	PTSKILLSTXT ptSkill;
	DWORD dwStat;
	DWORD dwModType;
	int i;

	dwModType = ITEMSDataGetModType(hItem);
	nLevel = -1;
	switch (dwModType)
	{
	case 4:
		ptPrefix = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, 0));
		ptSuffix = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, 0));
		ptAuto = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetAutoAffix(hItem));
		nLevel = ITEMSMaxAffixLevel(nLevel, ptPrefix, hUnit);
		nLevel = ITEMSMaxAffixLevel(nLevel, ptSuffix, hUnit);
		nLevel = ITEMSMaxAffixLevel(nLevel, ptAuto, hUnit);
		break;
	case 6:
		for (i = 0; i < 3; i++)
		{
			ptPrefix = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
			ptSuffix = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
			nLevel = ITEMSMaxAffixLevel(nLevel, ptPrefix, hUnit);
			nLevel = ITEMSMaxAffixLevel(nLevel, ptSuffix, hUnit);
		}
		ptAuto = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetAutoAffix(hItem));
		nLevel = ITEMSMaxAffixLevel(nLevel, ptAuto, hUnit);
		break;
	case 8:
		nBonus = 10;
		for (i = 0; i < 3; i++)
		{
			ptPrefix = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
			ptSuffix = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
			nLevel = ITEMSMaxAffixLevel(nLevel, ptPrefix, hUnit);
			nLevel = ITEMSMaxAffixLevel(nLevel, ptSuffix, hUnit);
			if (ptPrefix)
				nBonus += 3;
			if (ptSuffix)
				nBonus += 3;
		}
		nLevel += nBonus;
		break;
	case 7:
		ptUniqueMods = (PTUNIQUEITEMSTXT)D2CommonItemTblsGetUniqueItem(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptUniqueMods)
		{
			if (!(hUnit->dwFlags & 33554432) && ITEMSDataGetVersion(hItem) < 1)
				nLevel = 0;
			else
				nLevel = max(nLevel, ptUniqueMods->levelreq);
		}
		break;
	case 5:
		ptSetMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptSetMods)
		{
			nIndex = ITEMSGetIndexInSet(hItem);
			if (nIndex >= 0)
				nLevel = max(nLevel, ptSetMods->items[nIndex].lvlreq);
		}
		break;
	}
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats && ptItemStats->levelreq > nLevel)
		nLevel = ptItemStats->levelreq;
	if (hItem->ptInventory)
	{
		for (ptNode = (PTINVLISTNODE)D2CommonINVENTORYGetCategoryListHead(hItem->ptInventory); ptNode != NULL; ptNode = (PTINVLISTNODE)D2CommonINVENTORYNodeGetNext(ptNode))
		{
			hSocketed = (HUNIT)D2CommonINVENTORYNodeGetKeyA(ptNode);
			if (!hSocketed)
				break;
			nReqLevel = ITEMSCalcRequiredLevel(hSocketed, hUnit);
			nLevel = max(nReqLevel, nLevel);
		}
	}
	for (i = 0; i < sgcnItemSkillStats; i++)
	{
		dwStat = D2CommonStatsGetTotalValue(hItem, sgcadwItemSkillStats[i]);
		if (dwStat)
		{
			DWORD dwSkill;
			int nSkillLevel;

			LoggingUnpackDword((int)dwStat, &dwSkill, &nSkillLevel);
			ptSkill = (PTSKILLSTXT)D2CommonDataTblsGetSkill(dwSkill);
#line 2248
			D2ASSERT(ptSkill);
			if ((int)ptSkill->reqlevel > nLevel)
				nLevel = ptSkill->reqlevel;
		}
	}
	return nLevel;
}

int __stdcall ITEMSGetRequiredLevel(HUNIT hItem, HUNIT hUnit)
{
	return ITEMSCalcRequiredLevel(hItem, hUnit);
}

DWORD __stdcall ITEMSTestTypeBodyLocEqual(HUNIT hItem, DWORD dwValue)
{
	BYTE bBodyLoc1, bBodyLoc2;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 2283
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSCheckBodyLocation. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	bBodyLoc1 = 0;
	bBodyLoc2 = 0;
	ITEMSGetTypeBodyLocs(hItem, &bBodyLoc1, &bBodyLoc2);
	if (bBodyLoc1 == dwValue || bBodyLoc2 == dwValue)
		return TRUE;
	if ((dwValue == 11 || dwValue == 12) && (bBodyLoc1 == 4 || bBodyLoc2 == 4 || bBodyLoc1 == 5 || bBodyLoc2 == 5))
		return TRUE;
	return FALSE;
}

DWORD __stdcall ITEMSGetTypeThrowableNoCheck(DWORD dwItemClassIndex)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetTypeNoCheck(dwItemClassIndex);
#line 2316
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].throwable;
}

DWORD __stdcall ITEMSGetTypeThrowable(HUNIT hItem)
{
#line 2330
	D2ASSERT(hItem);
#line 2331
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeThrowableNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeMissileType(HUNIT hUnit)
{
	PTITEMTYPEDATA ptStats;

#line 2340
	D2ASSERT(hUnit);
	ptStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hUnit->dwClassId);
	return ptStats->missiletype;
}

BYTE __stdcall ITEMSGetTypeRangeAdder(HUNIT hUnit)
{
	PTITEMTYPEDATA ptStats;

	ptStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hUnit->dwClassId);
	return ptStats->rangeadder;
}

DWORD __stdcall ITEMSTestTypeWClassEqualNoCheck(DWORD dwItemClassIndex, DWORD dwValue)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 2361
	D2ASSERT(ptItemStats);
	return ptItemStats->wclass == dwValue;
}

DWORD __stdcall ITEMSTestTypeWClassEqual(HUNIT hItem, DWORD dwValue)
{
#line 2374
	D2ASSERT(hItem);
#line 2375
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSTestTypeWClassEqualNoCheck(hItem->dwClassId, dwValue);
}

DWORD __stdcall ITEMSGetTypeTwoHandedNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 2385
	D2ASSERT(ptItemStats);
	return ptItemStats->bTwoHanded;
}

DWORD __stdcall ITEMSGetTypeTwoHanded(HUNIT hItem)
{
#line 2394
	D2ASSERT(hItem);
#line 2395
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeTwoHandedNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeStackable(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2404
	D2ASSERT(hItem);
#line 2405
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 2407
	D2ASSERT(ptItemStats);
	return ptItemStats->stackable;
}

DWORD __stdcall ITEMSGetTypeBelt(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemTypeStats;

#line 2416
	D2ASSERT(hItem);
#line 2417
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemTypeStats = ItemTblsGetItemType(ITEMSGetTypeNoCheck(hItem->dwClassId));
#line 2420
	D2ASSERT(ptItemTypeStats);
	return ptItemTypeStats->beltable;
}

DWORD __stdcall ITEMSTestTypeGroupMatch(HUNIT hItem1, HUNIT hItem2)
{
	PTITEMTYPEDATA ptStats1, ptStats2;
	BOOL fFound1, fFound2;
	DWORD dwClass1, dwClass2;
	DWORD i;

	if (hItem1 && hItem2)
	{
		dwClass1 = hItem1->dwClassId;
		dwClass2 = hItem2->dwClassId;
		if (dwClass1 == dwClass2)
			return TRUE;
		ptStats1 = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwClass1);
		ptStats2 = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwClass2);

		fFound1 = FALSE;
		fFound2 = FALSE;
		for (i = 0; i < sgnPotionTierCount1; i++)
		{
			if (!fFound1 && ptStats1->code == sgPotionTierTbl1[i])
				fFound1 = TRUE;
			if (!fFound2 && ptStats2->code == sgPotionTierTbl1[i])
				fFound2 = TRUE;
			if (fFound1 && fFound2)
				return TRUE;
		}

		fFound1 = FALSE;
		fFound2 = FALSE;
		for (i = 0; i < sgnPotionTierCount2; i++)
		{
			if (!fFound1 && ptStats1->code == sgPotionTierTbl2[i])
				fFound1 = TRUE;
			if (!fFound2 && ptStats2->code == sgPotionTierTbl2[i])
				fFound2 = TRUE;
			if (fFound1 && fFound2)
				return TRUE;
		}

		fFound1 = FALSE;
		fFound2 = FALSE;
		for (i = 0; i < sgnPotionTierCount3; i++)
		{
			if (!fFound1 && ptStats1->code == sgPotionTierTbl3[i])
				fFound1 = TRUE;
			if (!fFound2 && ptStats2->code == sgPotionTierTbl3[i])
				fFound2 = TRUE;
			if (fFound1 && fFound2)
				return TRUE;
		}
	}
	return FALSE;
}

DWORD __stdcall ITEMSTestAutobeltOrFits(PTINVENTORY ptInventory, HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2529
	D2ASSERT(hItem);
#line 2530
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 2532
	D2ASSERT(ptItemStats);
	if (!(ptItemStats->autobelt)) {
		if (INVENTORYTestItemFits(ptInventory, hItem) == (DWORD)-1)
			return FALSE; }
	return TRUE;
}

DWORD __stdcall ITEMSGetTypeUseable(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 2552
		FogErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSIsUseable. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 2557
	D2ASSERT(ptItemStats);
	return ptItemStats->useable;
}

DWORD __stdcall ITEMSGetTypeUnique(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2566
	D2ASSERT(hItem);
#line 2567
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 2570
	D2ASSERT(ptItemStats);
	return ptItemStats->unique;
}

DWORD __stdcall ITEMSGetTypeQuest(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2579
	D2ASSERT(hItem);
#line 2580
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 2583
	D2ASSERT(ptItemStats);
	return ptItemStats->quest;
}

DWORD __stdcall ITEMSGetTypeHasInv(HUNIT hItem);
int __stdcall StatsUnitCalcMaxDurability(HUNIT hUnit);
int __stdcall StatsUnitCalcArmorClass(HUNIT hUnit);

static DWORD __fastcall ITEMSCostCalcByDefense(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType)
{
	int nDefense;

#line 2594
	if (ITEMSDataTestFlags(hItem, 16))
		nDefense = StatsUnitCalcArmorClass(hItem);
	else
		nDefense = D2CommonStatsUnitGetBaseValue(hItem, 31);
	if (ptItemStats->maxac - ptItemStats->minac + 1 != 0 && ptItemStats->maxac != 0)
		return (DWORD)(nDefense * dwCost) / (DWORD)ptItemStats->minac;
	return dwCost;
}

static DWORD __fastcall ITEMSCostCalcPlain(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType)
{
	return dwCost;
}

PTITEMSTATCOSTTXT __stdcall ItemTblsGetItemStatCost(int nStat);
PTNPCTXT __stdcall MonsterTblsGetNpc(int nClass);
PTMONSTATS __stdcall MonsterTblsGetStats(int nClass);
void __stdcall ITEMSDecodeSkillTab(int nValue, int *pePlayer, int *pnTab, int *pnLevel);

static BOOL ITEMSTestEar(HUNIT hItem)
{
	if (ITEMSDataGetFlags(hItem) & 65536)
		return TRUE;
	return FALSE;
}

static BOOL ITEMSTestNewVersion(HUNIT hItem)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return TRUE;
	return FALSE;
}

static int ITEMSMax(int nA, int nB)
{
	if (nA > nB)
		return nA;
	return nB;
}

static int ITEMSMin(int nA, int nB)
{
	if (nA < nB)
		return nA;
	return nB;
}

#define ITEMPACK_STATS		329
#define ADD_ITEM_COST_N(nMult, nAdd, nTimes, nSellDivisor) \
	if (*pnBuy * nTimes > 65535 && nMult) \
	{ \
		nBuyAdd += *pnBuy * nTimes / 1024 * nMult + nAdd; \
		nSellAdd += *pnSell * nTimes / nSellDivisor * nMult + nAdd; \
		nRepairAdd += *pnRepair * nTimes / 1024 * nMult + nAdd; \
	} \
	else \
	{ \
		nBuyAdd += nMult * *pnBuy * nTimes / 1024 + nAdd; \
		nSellAdd += nMult * *pnSell * nTimes / nSellDivisor + nAdd; \
		nRepairAdd += nMult * *pnRepair * nTimes / 1024 + nAdd; \
	}
#define ADD_ITEM_COST(nMult, nAdd) \
	if (nBuy > 65535 && nMult) \
	{ \
		nBuyAdd += nBuy / 1024 * nMult + nAdd; \
		nSellAdd += nSell / 1024 * nMult + nAdd; \
		nRepairAdd += nRepair / 1024 * nMult + nAdd; \
	} \
	else \
	{ \
		nBuyAdd += nMult * nBuy / 1024 + nAdd; \
		nSellAdd += nMult * nSell / 1024 + nAdd; \
		nRepairAdd += nMult * nRepair / 1024 + nAdd; \
	}
#define SCALE_ITEM_COST(nCost, nMult, nTest) \
	nCost = nCost > 65535 && nTest ? nCost / 1024 * nMult : ITEMSScaleCost(nCost, nMult);

static int ITEMSScaleCost(int nCost, int nMult)
{
	return nCost * nMult / 1024;
}

static const int sgcanRepairChargeStats[] = { 204, 205, 206, 207, 208, 209, 210, 211, 212, 213 };
extern const int scnRepairChargeStats = sizeof(sgcanRepairChargeStats) / sizeof(sgcanRepairChargeStats[0]);

void __stdcall ITEMSUnpackCastSkill(int nPacked, int *pnSkill, int *pnLevel, int *pnChance);
void __stdcall ITEMSUnpackCharges(int nPacked, int *pnSkill, int *pnLevel, int *pnCharges, int *pnMaxCharges);
int __stdcall ITEMSUnpackByTime(int nPacked, int nPeriod, int *pnPeriod, int *pnMin, int *pnMax);

int ITEMSGetChargesCost(HUNIT hItem, int nCost)
{
	PTSKILLSTXT ptSkill;
	int nSkill, nLevel, nCharges, nMaxCharges;
	int nTotal;
	int nChargeCost;
	int nValue;
	int i;

	nTotal = 0;
	for (i = 0; i < scnRepairChargeStats; i++)
	{
		nValue = D2CommonStatsUnitGetBonusValue(hItem, sgcanRepairChargeStats[i]);
		if (nValue == 0)
			break;
		ITEMSUnpackCharges(nValue, &nSkill, &nLevel, &nCharges, &nMaxCharges);
		if (nCharges < nMaxCharges)
		{
			ptSkill = (PTSKILLSTXT)D2CommonDataTblsGetSkill(nSkill);
			nLevel = (nLevel + ptSkill->reqlevel / 6 * 2 + 2) * 2;
			if (nLevel * nCost > 65535 && ptSkill->cost_mult)
				nChargeCost = nLevel * nCost / 1024 * ptSkill->cost_mult + ptSkill->cost_add;
			else
				nChargeCost = ptSkill->cost_mult * nLevel * nCost / 1024 + ptSkill->cost_add;
			nTotal += (nMaxCharges - nCharges) * nChargeCost / nMaxCharges;
		}
	}
	return nTotal;
}

void ITEMSAddStatCosts(HUNIT hItem, int *pnBuy, int *pnSell, int *pnRepair, DWORD dwDivisor)
{
	PTITEMSTATCOSTTXT ptStatCost;
	PTSKILLSTXT ptSkill;
	int nBuyAdd, nSellAdd, nRepairAdd;
	int nValue;
	int i;

	nBuyAdd = 0;
	nSellAdd = 0;
	nRepairAdd = 0;
	for (i = 0; i < ITEMPACK_STATS; i++)
	{
		nValue = D2CommonStatsUnitGetBonusValue(hItem, i);
		if (nValue == 0)
			continue;
		ptStatCost = ItemTblsGetItemStatCost(i);
		if (ptStatCost->valshift)
			nValue >>= ptStatCost->valshift;
		switch (ptStatCost->encode)
		{
		case 1:
		{
			DWORD dwSkill;
			int nLevel;

			LoggingUnpackDword(nValue, &dwSkill, &nLevel);
			ptSkill = (PTSKILLSTXT)D2CommonDataTblsGetSkill(dwSkill);
			ADD_ITEM_COST_N(ptSkill->cost_mult, ptSkill->cost_add, nLevel * nLevel, 4096)
			break;
		}
		case 2:
		{
			int nSkill, nLevel, nChance;

			ITEMSUnpackCastSkill(nValue, &nSkill, &nLevel, &nChance);
			ptSkill = (PTSKILLSTXT)D2CommonDataTblsGetSkill(nSkill);
			ADD_ITEM_COST_N(ptSkill->cost_mult, ptSkill->cost_add, nLevel, 4096)
			break;
		}
		case 3:
		{
			int nSkill, nLevel, nCharges, nMaxCharges;

			ITEMSUnpackCharges(nValue, &nSkill, &nLevel, &nCharges, &nMaxCharges);
			ptSkill = (PTSKILLSTXT)D2CommonDataTblsGetSkill(nSkill);
			ADD_ITEM_COST_N(ptSkill->cost_mult, ptSkill->cost_add, nLevel, 4096)
			break;
		}
		case 4:
		{
			int nPeriod, nMin, nMax, nMean;

			ITEMSUnpackByTime(nValue, 0, &nPeriod, &nMin, &nMax);
			nMean = (nMin + nMax) / 2;
			ADD_ITEM_COST_N(ptStatCost->multiply, ptStatCost->add, nMean, 1024)
			break;
		}
		case 5:
		{
			int nClass, nTab, nLevel;

			ITEMSDecodeSkillTab(nValue, &nClass, &nTab, &nLevel);
			ADD_ITEM_COST_N(ptStatCost->multiply, ptStatCost->add, nLevel * nLevel, 4096)
			break;
		}
		default:
			ADD_ITEM_COST_N(ptStatCost->multiply, ptStatCost->add, nValue, 1024)
			break;
		}
	}
	*pnBuy += nBuyAdd / dwDivisor;
	*pnSell += nSellAdd / dwDivisor;
	*pnRepair += nRepairAdd / dwDivisor;
}

static int ITEMSGetOldGambleCost(HUNIT hItem)
{
	return ((PTITEMSTXT)D2CommonItemTblsGetItemStats(D2CommonItemTblsFindItemIndexByCode(ITEMSGetNormalCode(hItem))))->gamble_cost;
}

static int ITEMSGetGambleCost(HUNIT hItem, int nPlayerLevel)
{
	PTITEMSTXT ptItemStats;
	PTITEMSTXT ptBetter;
	DWORD dwUberCode, dwUltraCode;
	int nUberIndex, nUltraIndex;
	int nUberChance, nUltraChance;
	int nUberCost, nUltraCost;
	int nTypeLevel;
	int nStack;
	int nLevel;
	int nCost;

	nLevel = nPlayerLevel;
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(D2CommonItemTblsFindItemIndexByCode(ITEMSGetNormalCode(hItem)));
#line 3138
	D2ASSERT(ptItemStats);
	dwUltraCode = ptItemStats->ultracode;
	dwUberCode = ptItemStats->ubercode;
	nUberIndex = 0;
	nUltraIndex = 0;
	nUberChance = 0;
	nUltraChance = 0;
	nUberCost = 0;
	nUltraCost = 0;
	if (ptItemStats->code == 544106866 || ptItemStats->code == 544566625)
		return ptItemStats->gamble_cost;
	nStack = (ptItemStats->minstack + ptItemStats->maxstack) / 2;
	if (nStack < 1)
		nStack = 1;
	nCost = ptItemStats->cost * nStack;
	nTypeLevel = ptItemStats->level;
	if (dwUberCode && ptItemStats->ubercode != 538976304)
	{
		ptBetter = (PTITEMSTXT)D2CommonItemTblsFindItemByCode(dwUberCode, &nUberIndex);
		if (ptBetter)
		{
			nUberChance = (nPlayerLevel - ptBetter->level) * 100 / 2 + 1;
			if (nUberChance < 0)
				nUberChance = 0;
			nUberCost = ptBetter->cost;
		}
	}
	if (dwUltraCode && ptItemStats->ultracode != 538976304)
	{
		ptBetter = (PTITEMSTXT)D2CommonItemTblsFindItemByCode(dwUltraCode, &nUltraIndex);
		if (ptBetter)
		{
			nUltraChance = (nPlayerLevel - ptBetter->level) * 100 / 4 + 1;
			if (nUltraChance < 0)
				nUltraChance = 0;
			nUltraCost = ptBetter->cost;
		}
	}
	nCost = ((10000 - nUltraChance - nUberChance) * nCost + nUltraCost * nUltraChance + nUberCost * nUberChance) / 10000;
	nLevel = ITEMSMax(nLevel, 5);
	return ((max(0, nTypeLevel - 45) - nTypeLevel / 2 + nLevel) * 250 / 3 + nCost) * ((nLevel * 2 + 1) / 3 + 20) / 15;
}

static void ITEMSAddSkillCosts(HUNIT hItem, int *pnBuy, int *pnSell, int *pnRepair, DWORD dwDivisor);

static void ITEMSApplyQuantity(HUNIT hItem, int nQuantity, int *pnBuy, int *pnSell, int *pnRepair)
{
	int nMaxStack;

	if (!ITEMSIsA(hItem, 18) && !ITEMSGetQuiver(hItem))
	{
		*pnBuy *= nQuantity;
		if (ITEMSGetTypeStackable(hItem))
		{
			if (ITEMSTestRepairable(hItem))
			{
				nMaxStack = ITEMSGetTypeMaxStack(hItem);
				if (nQuantity > nMaxStack)
					nQuantity = nMaxStack;
				if (nQuantity < nMaxStack && !D2CommonStatsUnitGetValue(hItem, 253))
					*pnRepair = (nMaxStack - nQuantity) * *pnRepair;
				else
					*pnRepair = 0;
				*pnSell = nMaxStack * *pnSell - *pnRepair;
			}
			else
				*pnSell *= nQuantity;
		}
		else
			*pnSell *= nQuantity;
	}
}

DWORD __fastcall ITEMSCalcPrice(HUNIT hUnit, int nDifficulty, DWORD dwQuestArg, int nVendor, int nType, int nPlayerLevel)
{
	HUNIT hItem = hUnit;
	int nMode = nType;
	PTITEMSTXT ptItemStats;
	PTMONSTATS ptMonStats;
	PTBOOKSTXT ptBookMods;
	PTMAGICAFFIXTXT ptMods;
	PTUNIQUEITEMSTXT ptUniqueMods;
	PTSETITEMSTXT ptSetMods;
	PTNPCTXT ptNpcStats;
	PTINVLISTNODE ptNode;
	HUNIT hSocketed;
	int nBuy, nSell, nRepair;
	int nBuyAdd, nSellAdd, nRepairAdd;
	int nDivisor;
	int nQuantity;
	int nMaxStack;
	int nDefense;
	int nQuality;
	int nIndex;
	int nCost;
	PTITEMSTXT ptSocketStats;
	int nDurability, nMaxDurability;
	BOOL fIdentified;
	BOOL fMagic;
	BYTE fStackable;
	int i, j;

#line 3225
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	if (nMode == 3 && !ITEMSTestRepairable(hItem))
		return 0;
#line 3231
	if (ITEMSDataTestFlags(hItem, 131072))
		return 1;
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	nQuantity = D2CommonStatsUnitGetValue(hItem, 70);
	if (nQuantity <= 0)
		nQuantity = 1;
	if (nMode == 2)
	{
		if (ITEMSTestNewVersion(hItem))
			return ITEMSGetGambleCost(hItem, nPlayerLevel);
		return ITEMSGetOldGambleCost(hItem);
	}
	nBuy = 0;
	nSell = 0;
	nRepair = 0;
	nDivisor = 1;
	if (ITEMSTestEar(hItem))
	{
		nBuy = ITEMSDataGetEarLevel(hItem) * ptItemStats->cost;
		nSell = nBuy;
	}
	else if (ITEMSIsA(hItem, 40))
	{
		ptMonStats = MonsterTblsGetStats(ITEMSDataGetUniqueOrSetRow(hItem));
		nBuy = ptItemStats->cost + (ptMonStats ? ptMonStats->Level[nDifficulty] * 8 : 0);
		nSell = nBuy;
	}
	else if (ITEMSIsA(hItem, 18))
	{
		ptBookMods = (PTBOOKSTXT)D2CommonItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 3278
		D2ASSERT(ptBookMods);
		nBuy = ptBookMods->costpercharge * nQuantity + ptItemStats->cost;
		nSell = nBuy;
	}
	else if (ITEMSGetQuiver(hItem))
	{
		nBuy = ptItemStats->cost * nQuantity / 1024;
		nSell = nBuy;
		nMaxStack = ITEMSGetTypeMaxStack(hItem);
		nRepair = ptItemStats->cost * nMaxStack / 1024;
	}
	else
	{
		fStackable = ITEMSGetTypeStackable(hItem);
		nBuy = ptItemStats->cost;
		nSell = nBuy;
		if (fStackable)
		{
			nRepair = nBuy;
			nMaxStack = ITEMSGetTypeMaxStack(hItem);
			if (nMaxStack > 1)
				nDivisor = nMaxStack;
			else
				nDivisor = 1;
		}
		else
			nRepair = nBuy;
	}
	if (ITEMSIsA(hItem, 50))
	{
		nDefense = D2CommonStatsUnitGetBaseValue(hItem, 31);
		if (ptItemStats->maxac - ptItemStats->minac + 1 != 0 && ptItemStats->maxac != 0)
		{
			nBuy = ptItemStats->cost * nDefense / ptItemStats->maxac;
			nSell = ptItemStats->cost * nDefense / ptItemStats->maxac;
			nRepair = ptItemStats->cost * nDefense / ptItemStats->maxac;
		}
	}
#line 3320
	fIdentified = ITEMSDataTestFlags(hItem, 16);
	fMagic = ITEMSTestModTypeMagicOrAbove(hItem);
	nQuality = ITEMSDataGetModType(hItem);
	if (!fMagic)
		ITEMSAddSkillCosts(hItem, &nBuy, &nSell, &nRepair, nDivisor);
	if (fIdentified)
	{
		nBuyAdd = 0;
		nSellAdd = 0;
		nRepairAdd = 0;
		ptMods = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetAutoAffix(hItem));
		if (ptMods)
		{
			ADD_ITEM_COST(ptMods->multiply, ptMods->add)
		}
		switch (nQuality)
		{
		case 6:
		case 8:
			for (j = 0; j < 3; j++)
			{
				ptMods = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, j));
				if (ptMods)
				{
					ADD_ITEM_COST(ptMods->multiply, ptMods->add)
				}
				ptMods = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, j));
				if (ptMods)
				{
					ADD_ITEM_COST(ptMods->multiply, ptMods->add)
				}
			}
			ITEMSAddStatCosts(hItem, &nBuy, &nSell, &nRepair, nDivisor);
			break;
		case 7:
			ptUniqueMods = (PTUNIQUEITEMSTXT)D2CommonItemTblsGetUniqueItem(ITEMSDataGetUniqueOrSetRow(hItem));
			if (ptUniqueMods)
			{
				ADD_ITEM_COST(ptUniqueMods->cost_mult, ptUniqueMods->cost_add)
				break;
			}
		case 4:
			ptMods = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, 0));
			if (ptMods)
			{
				ADD_ITEM_COST(ptMods->multiply, ptMods->add)
			}
			ptMods = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, 0));
			if (ptMods)
			{
				ADD_ITEM_COST(ptMods->multiply, ptMods->add)
			}
			ITEMSAddStatCosts(hItem, &nBuy, &nSell, &nRepair, nDivisor);
			break;
		case 3:
			ITEMSAddStatCosts(hItem, &nBuy, &nSell, &nRepair, nDivisor);
			break;
		case 5:
			ptSetMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
			nIndex = ITEMSGetIndexInSet(hItem);
			if (nIndex >= 0)
			{
				ADD_ITEM_COST(ptSetMods->items[nIndex].cost_mult, ptSetMods->items[nIndex].cost_add)
			}
			break;
		case 1:
			nBuyAdd = -(nBuy / 2);
			nSellAdd = -(nSell / 2);
			nRepairAdd = -(nRepair / 2);
			break;
		}
		nBuy += nBuyAdd / nDivisor;
		nSell += nSellAdd / nDivisor;
		nRepair += nRepairAdd / nDivisor;
		if (fMagic)
			ITEMSAddSkillCosts(hItem, &nBuy, &nSell, &nRepair, nDivisor);
	}
	nBuyAdd = 0;
	nSellAdd = 0;
	nRepairAdd = 0;
	if (hItem->ptInventory)
	{
		ptNode = (PTINVLISTNODE)D2CommonINVENTORYGetCategoryListHead(hItem->ptInventory);
		while (ptNode)
		{
			hSocketed = (HUNIT)D2CommonINVENTORYNodeGetKeyA(ptNode);
			ptNode = (PTINVLISTNODE)D2CommonINVENTORYNodeGetNext(ptNode);
			if (hSocketed)
			{
				ptSocketStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hSocketed->dwClassId);
				nCost = ptSocketStats->cost / 2;
				nBuyAdd += nCost;
				nSellAdd += nCost;
				nRepairAdd += nCost;
			}
		}
		nBuy += nBuyAdd;
		nSell += nSellAdd;
		nRepair += nRepairAdd;
	}
#line 3509
	if (ITEMSDataTestFlags(hUnit, 4194304))
		nSell /= 4;
	if (ITEMSIsClassSpecific(hItem))
		nSell /= 4;
	switch (nMode)
	{
	case 3:
		if (!ITEMSGetQuiver(hItem) && !ITEMSGetTypeThrowable(hItem) && ITEMSTestTypeHasDurability(hItem))
		{
			nDurability = D2CommonStatsUnitGetValue(hItem, 72);
			nMaxDurability = StatsUnitCalcMaxDurability(hItem);
			if (nMaxDurability && nDurability < nMaxDurability)
			{
				if (D2CommonStatsUnitGetValue(hItem, 252))
				{
					if (nDurability >= nMaxDurability - 1)
						nRepair = 0;
					else
						nRepair = (nMaxDurability - 1) * nRepair / nMaxDurability;
				}
				else
					nRepair = (nMaxDurability - nDurability) * nRepair / nMaxDurability;
			}
			else
				nRepair = 0;
		}
		break;
	case 1:
		if (ITEMSTestEthereal(hItem) && ITEMSTestTypeHasDurability(hItem))
		{
			nMaxDurability = StatsUnitCalcMaxDurability(hItem);
			nDurability = D2CommonStatsUnitGetValue(hItem, 72);
			if (nMaxDurability && nDurability <= 0)
				nSell = 0;
		}
		break;
	}
	ptNpcStats = MonsterTblsGetNpc(nVendor);
#line 3557
	D2ASSERT(ptNpcStats);
	SCALE_ITEM_COST(nBuy, ptNpcStats->sell_mult, ptNpcStats->sell_mult)
	SCALE_ITEM_COST(nSell, ptNpcStats->buy_mult, ptNpcStats->sell_mult)
	SCALE_ITEM_COST(nRepair, ptNpcStats->rep_mult, ptNpcStats->rep_mult)
	for (i = 0; i < 3; i++)
	{
		if (ptNpcStats->questflag[i] && (D2CommonStepTestGridBit(dwQuestArg, ptNpcStats->questflag[i], 0) == 1 || D2CommonStepTestGridBit(dwQuestArg, ptNpcStats->questflag[i], 1) == 1))
		{
			SCALE_ITEM_COST(nBuy, ptNpcStats->questsellmult[i], ptNpcStats->questsellmult[i])
			SCALE_ITEM_COST(nSell, ptNpcStats->questbuymult[i], ptNpcStats->questbuymult[i])
			SCALE_ITEM_COST(nRepair, ptNpcStats->questrepmult[i], ptNpcStats->questrepmult[i])
		}
	}
	ITEMSApplyQuantity(hItem, nQuantity, &nBuy, &nSell, &nRepair);
	if (nMode == 3 && !ITEMSTestEthereal(hItem))
		nRepair += ITEMSGetChargesCost(hItem, 10000);
	if (nSell > ptNpcStats->max_buy[nDifficulty])
		nSell = ptNpcStats->max_buy[nDifficulty];
	switch (nMode)
	{
	case 1:
		if (nSell < 1)
			return 1;
		return nSell;
	case 3:
		return ITEMSMax(1, nRepair);
	}
	if (nBuy < 1)
		return 1;
	return nBuy;
}

static __inline int ITEMSCalcSkillCostBig(int nCost, int nMult, int nAdd, int nDiv, int nLevel)
{
	return (nMult / nDiv * nCost + nAdd) * nLevel;
}

static __inline int ITEMSCalcSkillCost(int nCost, int nMult, int nAdd, int nDiv, int nLevel)
{
	return (nMult * nCost / nDiv + nAdd) * nLevel;
}

static void ITEMSAddSkillCosts(HUNIT hItem, int *pnBuy, int *pnSell, int *pnRepair, DWORD dwDivisor)
{
	PTSKILLSTXT ptSkill;
	int nBuyAdd, nSellAdd, nRepairAdd;
	DWORD dwStat;
	DWORD dwSkill;
	int nLevel;
	int nFactor;
	int i;

	if (ITEMSGetStaffMods(hItem) == NUM_PLAYERCLASS)
		return;
	nBuyAdd = 0;
	nSellAdd = 0;
	nRepairAdd = 0;
	for (i = 0; i < (int)sgcnItemSkillStats; i++)
	{
		dwStat = D2CommonStatsGetTotalValue(hItem, sgcadwItemSkillStats[i]);
		if ((int)dwStat > 0)
		{
			LoggingUnpackDword(dwStat, &dwSkill, &nLevel);
			ptSkill = (PTSKILLSTXT)D2CommonDataTblsGetSkill(dwSkill);
			nFactor = 2 * nLevel - 1;
			if (*pnBuy > 65535 && ptSkill->cost_mult)
			{
				nBuyAdd += ITEMSCalcSkillCostBig(*pnBuy, ptSkill->cost_mult, ptSkill->cost_add, 1024, nFactor);
				nSellAdd += ITEMSCalcSkillCostBig(*pnSell, ptSkill->cost_mult, ptSkill->cost_add, 4096, nFactor);
				nRepairAdd += ITEMSCalcSkillCostBig(*pnRepair, ptSkill->cost_mult, ptSkill->cost_add, 1024, nFactor);
			}
			else
			{
				nBuyAdd += ITEMSCalcSkillCost(*pnBuy, ptSkill->cost_mult, ptSkill->cost_add, 1024, nFactor);
				nSellAdd += ITEMSCalcSkillCost(*pnSell, ptSkill->cost_mult, ptSkill->cost_add, 4096, nFactor);
				nRepairAdd += ITEMSCalcSkillCost(*pnRepair, ptSkill->cost_mult, ptSkill->cost_add, 1024, nFactor);
			}
		}
	}
	*pnBuy += nBuyAdd / dwDivisor;
	*pnSell += nSellAdd / dwDivisor;
	*pnRepair += nRepairAdd / dwDivisor;
}

DWORD __stdcall ITEMSGetPrice(HUNIT hItem, int nDifficulty, DWORD dwQuestArg, int nVendor, int nMode, int nPlayerLevel)
{
	return ITEMSCalcPrice(hItem, nDifficulty, dwQuestArg, nVendor, nMode, nPlayerLevel);
}

DWORD __stdcall ITEMSGetTypeMaxStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 3655
	D2ASSERT(ptItemStats);
	return ptItemStats->maxstack;
}

DWORD __stdcall ITEMSGetTypeMaxStack(HUNIT hItem)
{
	int nMaxStack;

#line 3666
	D2ASSERT(hItem);
#line 3667
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	nMaxStack = ITEMSGetTypeMaxStackNoCheck(hItem->dwClassId);
	nMaxStack += D2CommonStatsUnitGetValue(hItem, 254);
	nMaxStack = min(nMaxStack, 511);
	return nMaxStack;
}

DWORD __stdcall ITEMSGetTypeSpawnStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 3684
	D2ASSERT(ptItemStats);
	return ptItemStats->spawnstack;
}

DWORD __stdcall ITEMSGetTypeSpawnStack(HUNIT hItem)
{
#line 3699
	D2ASSERT(hItem);
#line 3700
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeSpawnStackNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeMinStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 3714
	D2ASSERT(ptItemStats);
	return ptItemStats->minstack;
}

DWORD __stdcall ITEMSGetTypeMinStack(HUNIT hItem)
{
#line 3723
	D2ASSERT(hItem);
#line 3724
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeMinStackNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSTestTypeBitfieldFourthBit(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3733
	D2ASSERT(hItem);
#line 3734
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 3736
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 8;
}

int __stdcall ITEMSGetSpellIcon(HUNIT hItem)
{
	PTBOOKSTXT ptBookMods;
	PTITEMSTXT ptItemStats;
	BYTE bIcon;

#line 3748
	D2ASSERT(hItem);
#line 3749
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	if (ITEMSIsA(hItem, 22) || ITEMSIsA(hItem, 18))
	{
		ptBookMods = (PTBOOKSTXT)D2CommonItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
		if (!ptBookMods)
			return -1;
		bIcon = ptBookMods->spellicon;
	}
	else
	{
		ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 3760
		D2ASSERT(ptItemStats);
		bIcon = ptItemStats->spellicon;
	}
	return bIcon;
}

BYTE __stdcall ITEMSGetTypeDurWarning(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3771
	D2ASSERT(hItem);
#line 3772
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 3774
	D2ASSERT(ptItemStats);
	return ptItemStats->durwarning;
}

BYTE __stdcall ITEMSGetTypeQntWarning(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3783
	D2ASSERT(hItem);
#line 3784
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 3786
	D2ASSERT(ptItemStats);
	return ptItemStats->qntwarning;
}

BYTE __stdcall ITEMSGetTypeStrBonus(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;
	BYTE bBonus;

#line 3795
	D2ASSERT(hItem);
#line 3796
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 3799
	D2ASSERT(ptItemStats);
	bBonus = ptItemStats->strbonus;
	if (bBonus == 1)
		bBonus = 100;
	return bBonus;
}

BYTE __stdcall ITEMSGetTypeDexBonus(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;
	BYTE bBonus;

#line 3812
	D2ASSERT(hItem);
#line 3813
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 3816
	D2ASSERT(ptItemStats);
	bBonus = ptItemStats->dexbonus;
	if (bBonus == 1)
		bBonus = 100;
	return bBonus;
}

DWORD __stdcall ITEMSGetTypeHasInvNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 3830
	D2ASSERT(ptItemStats);
	return ptItemStats->hasinv;
}

DWORD __stdcall ITEMSGetTypeHasInv(HUNIT hItem)
{
#line 3839
	D2ASSERT(hItem);
#line 3840
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
#line 3841
	D2ASSERT(UnitGetClass(hItem) != -1);
	return ITEMSGetTypeHasInvNoCheck(UnitGetClass(hItem));
}

BOOL __stdcall ITEMSTestTypeHasDurability(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3852
	D2ASSERT(hItem);
#line 3853
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 3855
	D2ASSERT(ptItemStats);
	if (ptItemStats->durability > 0 && ptItemStats->nodurability == 0)
	{
		if (StatsUnitCalcMaxDurability(hItem))
			return TRUE;
		return FALSE;
	}
	return FALSE;
}

int __stdcall ITEMSGetStaffMods(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

#line 3870
	D2ASSERT(hItem);
#line 3871
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	if (hItem->eType != UNIT_ITEM)
		eType = 1;
	else
		eType = (int)ITEMSGetTypeNoCheck(hItem->dwClassId);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 3877
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	if (ptItemTypesTbl->ptItemTypeStats[eType].staffmods == 255)
		return NUM_PLAYERCLASS;
	return ptItemTypesTbl->ptItemTypeStats[eType].staffmods;
}

BYTE __stdcall ITEMSGetTypeGemSocketsNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 3903
	D2ASSERT(ptItemStats);
	return ptItemStats->gemsockets;
}

BYTE __stdcall ITEMSGetTypeGemSockets(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;
	int nLevel;
	int nMax;
	int nSockets;

#line 3912
	D2ASSERT(hItem);
#line 3913
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	nSockets = ITEMSGetTypeGemSocketsNoCheck(hItem->dwClassId);
	nLevel = ITEMSGetLevelId(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetType(hItem);
#line 3926
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	if (nLevel <= 25)
		nMax = ptItemTypesTbl->ptItemTypeStats[eType].maxsock1;
	else if (nLevel <= 40)
		nMax = ptItemTypesTbl->ptItemTypeStats[eType].maxsock25;
	else
		nMax = ptItemTypesTbl->ptItemTypeStats[eType].maxsock40;
	nSockets = min(nSockets, nMax);
	return nSockets;
}

BYTE __stdcall ITEMSCurGemSockets(HUNIT hItem)
{
#line 3947
	D2ASSERT(hItem);
#line 3948
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return D2CommonStatsUnitGetValue(hItem, 194);
}

void __stdcall ITEMSAddGemSockets(HUNIT hItem, int nSockets)
{
	BYTE bInvWidth = 0, bInvHeight = 0;
	int nMax;
	int nLimit;
	int nOld;

#line 3971
	D2ASSERT(hItem);
#line 3972
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	nMax = 6;
	ITEMSGetTypeInvWidthHeight(hItem, &bInvWidth, &bInvHeight, D2_THIS_FILE, __LINE__);
	nMax = min(nMax, bInvWidth * bInvHeight);
	if (bInvWidth * bInvHeight == 0)
		return;
	switch (ITEMSDataGetModType(hItem))
	{
	case 5:
	case 7:
		nOld = D2CommonStatsUnitGetValue(hItem, 194);
		if (nOld > 0)
			nSockets = nOld;
		else
			nMax = min(nMax, 1);
		break;
	case 6:
		nMax = min(nMax, 1);
		break;
	case 4:
		nMax = min(nMax, 4);
		break;
	case 8:
		nMax = min(nMax, 3);
		break;
	}
	nLimit = ITEMSGetTypeGemSockets(hItem);
	nMax = min(nMax, nLimit);
	nSockets = max(nSockets, 1);
	nSockets = min(nSockets, nMax);
	ITEMSDataSetFlags(hItem, 2048, TRUE);
	D2CommonStatsUnitSetValue(hItem, 194, nSockets);
}

void __stdcall ITEMSSetGemSockets(HUNIT hItem, int nSockets)
{
	BYTE bInvWidth = 0, bInvHeight = 0;
	int nMax;
	int nLimit;

#line 4032
	D2ASSERT(hItem);
#line 4033
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	nMax = 6;
	ITEMSGetTypeInvWidthHeight(hItem, &bInvWidth, &bInvHeight, D2_THIS_FILE, __LINE__);
	nMax = ITEMSMin(nMax, bInvWidth * bInvHeight);
	if (nMax == 0)
		return;
	nLimit = ITEMSGetTypeGemSockets(hItem);
	nMax = min(nMax, nLimit);
	nSockets = max(nSockets, 1);
	nSockets = min(nSockets, nMax);
	ITEMSDataSetFlags(hItem, 2048, TRUE);
	D2CommonStatsUnitSetValue(hItem, 194, nSockets);
}

int __stdcall ITEMSGemApplyTypeByIndex(DWORD nIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(nIndex);
#line 4065
	D2ASSERT(ptItemStats);
	return ptItemStats->gemapplytype;
}

int __stdcall ITEMSGemApplyType(HUNIT hItem)
{
#line 4086
	D2ASSERT(hItem);
#line 4087
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGemApplyTypeByIndex(hItem->dwClassId);
}

BOOL __stdcall ITEMSIsGem(HUNIT hItem)
{
	return ITEMSIsA(hItem, 53);
}

DWORD __stdcall ITEMSGetRuneWord(HUNIT hItem)
{
	RUNEWORDSTBLDESC *ptRuneWordsTbl;
	PTRUNESTXT ptRuneWord;
	PTITEMSTXT ptItemStats;
	PTINVLISTNODE ptNode;
	HUNIT hRune;
	int anRunes[6];
	int nRunes;
	int nSockets;
	int nQuality;
	int i, j;

	if (!hItem)
		return 0;
	nQuality = ITEMSDataGetModType(hItem);
	if (nQuality >= 4 && nQuality <= 8)
		return 0;
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats->quest)
		return 0;
	if (!hItem->ptInventory)
		return 0;
	ptNode = (PTINVLISTNODE)D2CommonINVENTORYGetCategoryListHead(hItem->ptInventory);
	if (!ptNode)
		return 0;
	nRunes = 0;
	while (ptNode)
	{
		hRune = (HUNIT)D2CommonINVENTORYNodeGetKeyA(ptNode);
		if (!hRune)
			return 0;
		anRunes[nRunes] = hRune->dwClassId;
		nRunes++;
		ptNode = (PTINVLISTNODE)D2CommonINVENTORYNodeGetNext(ptNode);
	}
	nSockets = ITEMSCurGemSockets(hItem);
	if (nSockets != nRunes)
		return 0;
	ptRuneWordsTbl = ItemTblsGetRuneWordDesc();
#line 4159
	D2ASSERT(ptRuneWordsTbl);
	for (i = 0; i < ptRuneWordsTbl->nSize; i++)
	{
		ptRuneWord = &ptRuneWordsTbl->ptRuneWords[i];
		if (!ptRuneWord->complete)
			goto next;
		for (j = 0; j < 6; j++)
		{
			if (ptRuneWord->rune[j] <= 0)
				break;
			if (nRunes < j || anRunes[j] != ptRuneWord->rune[j])
				goto next;
		}
		if (j < nSockets)
			goto next;
		for (j = 0; j < 3 && ptRuneWord->etype[j]; j++)
		{
			if (ITEMSIsA(hItem, ptRuneWord->etype[j]))
				goto next;
		}
		for (j = 0; j < 6 && ptRuneWord->itype[j]; j++)
		{
			if (ITEMSIsA(hItem, ptRuneWord->itype[j]))
				return (DWORD)ptRuneWord;
		}
next:	;
	}
	return 0;
}

BOOL __stdcall ITEMSIsAByIndex(DWORD dwItemClassIndex, int nType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	PTITEMSTXT ptItemStats;
	BOOL fIsA;
	int eType;

	eType = ITEMSGetTypeNoCheck(dwItemClassIndex);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	fIsA = ptItemTypesTbl->pdwEquivBits[ptItemTypesTbl->nEquivWords * eType + (nType >> 5)] & FoggdwBitMasks[nType & 31];
	if (fIsA)
		return fIsA;
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 4217
	D2ASSERT(ptItemStats);
	if (ptItemStats->type2 && ptItemStats->type2 < ptItemTypesTbl->nSize)
		return ptItemTypesTbl->pdwEquivBits[ptItemTypesTbl->nEquivWords * ptItemStats->type2 + (nType >> 5)] & FoggdwBitMasks[nType & 31];
	return FALSE;
}

BOOL __stdcall ITEMSTypeIsA(int eType, int nType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	return ptItemTypesTbl->pdwEquivBits[ptItemTypesTbl->nEquivWords * eType + (nType >> 5)] & FoggdwBitMasks[nType & 31];
}

BOOL __stdcall ITEMSIsA(HUNIT hItem, int nType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	PTITEMSTXT ptItemStats;
	BOOL fIsA;
	int eType;

	if (!hItem)
		return FALSE;
#line 4242
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetTypeNoCheck(hItem->dwClassId);
	fIsA = ptItemTypesTbl->pdwEquivBits[ptItemTypesTbl->nEquivWords * eType + (nType >> 5)] & FoggdwBitMasks[nType & 31];
	if (fIsA)
		return fIsA;
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 4254
	D2ASSERT(ptItemStats);
	if (ptItemStats->type2 && ptItemStats->type2 < ptItemTypesTbl->nSize)
		return ptItemTypesTbl->pdwEquivBits[ptItemTypesTbl->nEquivWords * ptItemStats->type2 + (nType >> 5)] & FoggdwBitMasks[nType & 31];
	return FALSE;
}

DWORD __stdcall ITEMSTestTypeBitfieldFirstBit(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 4270
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 1;
}

DWORD __stdcall ITEMSTestTypeBitfieldSecondBit(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 4280
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 2;
}

DWORD __stdcall ITEMSTestTypeBitfieldThirdBit(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 4290
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 4;
}

BOOL __stdcall ITEMSTestTypeSellableNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 4300
	D2ASSERT(ptItemStats);
	if (!(ptItemStats->quest >= 1)) {
		if (ptItemStats->type != 39)
			return TRUE; }
	return FALSE;
}

DWORD __stdcall ITEMSDataGetUniqueOrSetRow(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 4318
	D2ASSERT(hItem);
#line 4319
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4321
	D2ASSERT(ptItemData);
	return ptItemData->dwUniqueOrSetRow;
}

void __stdcall ITEMSDataSetUniqueOrSetRow(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 4330
	D2ASSERT(hItem);
#line 4331
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4333
	D2ASSERT(ptItemData);
	ptItemData->dwUniqueOrSetRow = dwValue;
}

void __stdcall ITEMSDataGetRealmData(HUNIT hItem, DWORD *pdwLow, DWORD *pdwHigh)
{
	PTITEMDATA ptItemData;

#line 4342
	D2ASSERT(hItem);
#line 4343
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4345
	D2ASSERT(ptItemData);
	*pdwLow = ptItemData->adwRealmData[0];
	*pdwHigh = ptItemData->adwRealmData[1];
}

void __stdcall ITEMSDataSetRealmData(HUNIT hItem, DWORD dwLow, DWORD dwHigh)
{
	PTITEMDATA ptItemData;

#line 4356
	D2ASSERT(hItem);
#line 4357
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4359
	D2ASSERT(ptItemData);
	ptItemData->adwRealmData[0] = dwLow;
	ptItemData->adwRealmData[1] = dwHigh;
}

void __stdcall ITEMSDataSetOwnerId(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 4369
	D2ASSERT(hItem);
#line 4370
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4372
	D2ASSERT(ptItemData);
	ptItemData->dwOwnerId = dwValue;
}

DWORD __stdcall ITEMSDataGetOwnerId(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 4380
	D2ASSERT(hItem);
#line 4381
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4383
	D2ASSERT(ptItemData);
	return ptItemData->dwOwnerId;
}

DWORD __stdcall ITEMSTestHasBodyLoc(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	BYTE bBodyLoc1, bBodyLoc2;
	int eType;

#line 4392
	D2ASSERT(hItem);
#line 4393
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	bBodyLoc1 = 0;
	bBodyLoc2 = 0;
	ITEMSGetTypeBodyLocs(hItem, &bBodyLoc1, &bBodyLoc2);
	if (bBodyLoc1 == 0 && bBodyLoc2 == 0)
		return 0;
	if (hItem->eType != UNIT_ITEM)
		eType = 1;
	else
		eType = (int)ITEMSGetTypeNoCheck(hItem->dwClassId);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 4406
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].body;
}

BOOL __stdcall ITEMSIsClassSpecific(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

#line 4419
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetType(hItem);
#line 4425
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].Class != 255;
}

BOOL __stdcall ITEMSIsClassSpecificByIndex(DWORD dwItemClassIndex)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetTypeNoCheck(dwItemClassIndex);
#line 4442
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].Class != 255;
}

int __stdcall ITEMSGetClassSpecific(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

#line 4454
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetType(hItem);
#line 4460
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	if (ptItemTypesTbl->ptItemTypeStats[eType].Class != 255)
		return ptItemTypesTbl->ptItemTypeStats[eType].Class;
	return NUM_PLAYERCLASS;
}

WORD __stdcall ITEMSGetWClassIndex(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;
	DWORD i;

	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 4494
	D2ASSERT(ptItemStats);
	for (i = 0; i < sgnWClassTblSize; i++)
	{
		if (ptItemStats->wclass == sgtWClassTbl[i].dwCode)
			return sgtWClassTbl[i].wIndex;
	}
	return 0;
}

BOOL __stdcall ITEMSTestTypeTransmogrifyNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(dwItemClassIndex);
#line 4510
	D2ASSERT(ptItemStats);
	return ptItemStats->Transmogrify != 0;
}

BOOL __stdcall ITEMSTestTypeTransmogrify(HUNIT hItem)
{
#line 4523
	D2ASSERT(hItem);
#line 4524
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSTestTypeTransmogrifyNoCheck(hItem->dwClassId);
}

BOOL __stdcall ITEMSTestModTypeMagicOrAbove(HUNIT hItem)
{
	int nModType;

	nModType = ITEMSDataGetModType(hItem);
	if (nModType >= 4 && nModType <= 8)
		return TRUE;
	return FALSE;
}

BOOL __stdcall ITEMSTestSellable(HUNIT hItem)
{
#line 4555
	if (!(ITEMSDataTestFlags(hItem, 4096) != 0)) {
#line 4545
		return ITEMSTestTypeSellableNoCheck(hItem->dwClassId); }
	return FALSE;
}

BYTE __stdcall ITEMSGetTypeHitClass(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 4567
	D2ASSERT(hItem);
#line 4568
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 4570
	D2ASSERT(ptStats);
	return ptStats->bHitClass;
}

BOOL __stdcall ITEMSTestOneOrTwoHanded(HUNIT hPlayer, HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 4579
	D2ASSERT(hItem);
#line 4581
	D2ASSERT(hPlayer);
	if (hPlayer->eType == UNIT_PLAYER && hPlayer->dwClassId == 4)
	{
		ptItemStats = (PTITEMTYPEDATA)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 4589
		D2ASSERT(ptItemStats);
		if (ptItemStats->bOneOrTwoHanded)
			return TRUE;
	}
	return FALSE;
}

#define NUM_ICLASSES		9
#define NUM_ITRANSFORMS		21

static void ITEMSPackTransform(int nClass, int nTransform, BYTE *pbTransform)
{
#line 4623
	D2ASSERT(nClass < NUM_ICLASSES);
#line 4624
	D2ASSERT(nTransform < NUM_ITRANSFORMS);
	*pbTransform = (BYTE)((nTransform & 31) + (nClass << 5));
}

BYTE * __stdcall ITEMSGetColorTransform(HUNIT hUnit, HUNIT hItem, BYTE *pbTransform, BOOL fInventory)
{
	PTITEMSTXT ptItemStats;
	PTITEMSTXT ptGemItemStats;
	PTGEMSTXT ptGemMods;
	PTMAGICAFFIXTXT ptMagicMods;
	PTINVENTORY ptInventory;
	PTUNIQUEITEMSTXT ptUniqueMods;
	PTSETITEMSTXT ptSetItemMods;
	void *pNode;
	HUNIT hGem;
	int i;

	if (hItem == NULL)
		return NULL;
	if (hUnit != NULL)
	{
		if (D2CommonStatsGetState(hUnit, 16) && ITEMSIsA(hItem, 46))
		{
			ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, 9);
		}
		if (D2CommonStatsGetState(hUnit, 31) && ITEMSIsA(hItem, 46))
		{
			ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, 12);
		}
	}
	switch (ITEMSDataGetModType(hItem))
	{
	case 4:
	case 6:
		for (i = 0; i < 3; i++)
		{
			ptMagicMods = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
			if (ptMagicMods && ptMagicMods->transformcolor != 255)
			{
				ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
				ITEMSPackTransform(ptItemStats->Transform, ptMagicMods->transformcolor, pbTransform);
				if (fInventory)
					return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptMagicMods->transformcolor);
				return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
			}
		}
		for (i = 0; i < 3; i++)
		{
			ptMagicMods = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
			if (ptMagicMods && ptMagicMods->transformcolor != 255)
			{
				ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
				ITEMSPackTransform(ptItemStats->Transform, ptMagicMods->transformcolor, pbTransform);
				if (fInventory)
					return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptMagicMods->transformcolor);
				return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
			}
		}
		break;
	case 7:
		ptUniqueMods = (PTUNIQUEITEMSTXT)D2CommonItemTblsGetUniqueItem(ITEMSDataGetUniqueOrSetRow(hItem));
		if (!ptUniqueMods)
			return NULL;
		if (ptUniqueMods->transform)
		{
			ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
			ITEMSPackTransform(ptItemStats->Transform, ptUniqueMods->transformcolor, pbTransform);
			if (fInventory)
			{
				if (!ptUniqueMods->invtransform)
					return NULL;
				return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptUniqueMods->transformcolor);
			}
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptUniqueMods->transformcolor);
		}
		break;
	case 5:
		ptSetItemMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
		if (!ptSetItemMods)
			return NULL;
		if (ptSetItemMods->transform)
		{
			ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
			ITEMSPackTransform(ptItemStats->Transform, ptSetItemMods->transformcolor, pbTransform);
			if (fInventory)
				return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptSetItemMods->transformcolor);
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptSetItemMods->transformcolor);
		}
		break;
	default:
#line 4742
		if (ITEMSGetTypeHasInv(hItem) && ITEMSGetTypeGemSockets(hItem) > 0 && ITEMSDataTestFlags(hItem, 2048))
		{
			ptInventory = (PTINVENTORY)hItem->ptInventory;
			pNode = D2CommonINVENTORYGetCategoryListHead(ptInventory);
			if (pNode != NULL)
			{
				hGem = (HUNIT)D2CommonINVENTORYNodeGetKeyA(pNode);
				if (hGem != NULL && ITEMSIsA(hGem, 20))
				{
					ptGemItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hGem->dwClassId);
#line 4755
					D2ASSERT(ptGemItemStats);
					ptGemMods = (PTGEMSTXT)D2CommonItemTblsGetGem(ptGemItemStats->gemoffset);
					ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
					ITEMSPackTransform(ptItemStats->Transform, ptGemMods->transform, pbTransform);
					if (fInventory)
						return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptGemMods->transform);
					return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptGemMods->transform);
				}
			}
		}
		break;
	}
	ptMagicMods = (PTMAGICAFFIXTXT)D2CommonItemTblsGetMagicAffix(ITEMSDataGetAutoAffix(hItem));
	if (!ptMagicMods || ptMagicMods->transformcolor == 255)
		return NULL;
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
	ITEMSPackTransform(ptItemStats->Transform, ptMagicMods->transformcolor, pbTransform);
	if (fInventory)
		return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptMagicMods->transformcolor);
	return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
}

static BOOL ITEMSTestSetOrMagic(DWORD dwQuality)
{
	return dwQuality == 5 || dwQuality == 4;
}

static BOOL ITEMSTestRareOrUnique(DWORD dwQuality)
{
	return dwQuality == 6 || dwQuality == 8 || dwQuality == 7;
}

static BOOL ITEMSTestHasSocketed(HUNIT hItem)
{
	PTINVLISTNODE ptNode;
	DWORD dwInventory;

	dwInventory = hItem->ptInventory;
	for (ptNode = (PTINVLISTNODE)D2CommonINVENTORYGetCategoryListHead(dwInventory); ptNode != NULL; ptNode = (PTINVLISTNODE)D2CommonINVENTORYNodeGetNext(ptNode))
	{
		if (D2CommonINVENTORYNodeGetKeyA(ptNode))
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall ITEMSTestModifiable(HUNIT hItem)
{
	DWORD dwClass;
	DWORD dwQuality;
	PTITEMSTXT ptItemStats;

	if (ITEMSGetType(hItem) == 4)
		return FALSE;
#line 4812
	if (ITEMSDataTestFlags(hItem, 4096))
		return FALSE;
	dwClass = hItem->dwClassId;
	if (!ITEMSTestTypeBitfieldFirstBit(dwClass))
		return FALSE;
	if (!(hItem->dwFlags & 33554432) && ITEMSGetTypeThrowable(hItem))
		return FALSE;
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(dwClass);
	if (ptItemStats->quest && ITEMSGetTypeCode(hItem) != 543647084)
		return FALSE;
	if (ITEMSTestHasSocketed(hItem))
		return FALSE;
#line 4841
	if (ITEMSDataTestFlags(hItem, 2048))
		return FALSE;
	dwQuality = ITEMSDataGetModType(hItem);
	if (ITEMSTestSetOrMagic(dwQuality) || ITEMSTestRareOrUnique(dwQuality))
		return FALSE;
	return TRUE;
}

static BOOL ITEMSGetTypeCompactSave(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 4865
	D2ASSERT(ptItemStats);
	return ptItemStats->compactsave;
}

BOOL __stdcall ITEMSTestNameable(HUNIT hItem)
{
	if (ITEMSGetType(hItem) == 4)
		return FALSE;
#line 4877
	if (ITEMSDataTestFlags(hItem, 4096))
		return FALSE;
	if (ITEMSGetType(hItem) == 7)
		return FALSE;
	if (ITEMSGetType(hItem) == 5)
		return FALSE;
	if (ITEMSGetType(hItem) == 6)
		return FALSE;
#line 4888
	if (ITEMSDataTestFlags(hItem, 256))
		return FALSE;
	if (ITEMSDataGetFlags(hItem) & 16777216)
		return FALSE;
	if (!ITEMSGetTypeCompactSave(hItem))
		return ((PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId))->Nameable != 0;
	return FALSE;
}

BOOL __stdcall ITEMSTestSocketable(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;
	DWORD dwClass;

	if (ITEMSGetType(hItem) == 4)
		return FALSE;
#line 4918
	if (ITEMSDataTestFlags(hItem, 4096))
		return FALSE;
	dwClass = hItem->dwClassId;
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(dwClass);
	if (ptItemStats->quest && ITEMSGetTypeCode(hItem) != 543647084)
		return FALSE;
#line 4934
	if (ITEMSDataTestFlags(hItem, 256))
		return FALSE;
	if (ITEMSTestHasSocketed(hItem))
		return FALSE;
#line 4940
	if (ITEMSDataTestFlags(hItem, 2048))
		return FALSE;
	if (ITEMSGetTypeGemSockets(hItem))
		return ITEMSCurGemSockets(hItem) == 0;
	return FALSE;
}

DWORD __stdcall ITEMSGetAllRepairCosts(void *pGame, HUNIT hUnit, int nVendor, int nDifficulty, DWORD dwQuestArg, void (__fastcall *pfnRepair)(void *pGame, HUNIT hItem, HUNIT hUnit))
{
	DWORD dwTotal;
	DWORD ptInventory;
	PTINVLISTNODE ptNode;
	PTINVLISTNODE ptNext;
	HUNIT hItem;
	int nCategory;
	int nMaxDurability;
	int nDurability;
	int nMaxStack;
	BOOL fRepair;
	BOOL fFull;

	dwTotal = 0;
	ptInventory = hUnit->ptInventory;
	ptNode = (PTINVLISTNODE)D2CommonINVENTORYGetCategoryListHead(ptInventory);
	while (ptNode != NULL)
	{
		ptNext = (PTINVLISTNODE)D2CommonINVENTORYNodeGetNext(ptNode);
		nCategory = D2CommonINVENTORYNodeGetCategory(ptNode);
		hItem = (HUNIT)D2CommonINVENTORYNodeGetKeyA(ptNode);
		if ((nCategory == 3 || nCategory == 4) && D2CommonINVENTORYFindSlotIndex(ptInventory, hItem))
		{
			fRepair = FALSE;
			if (ITEMSTestRepairable(hItem) && ITEMSTestTypeHasDurability(hItem))
			{
				nMaxDurability = D2CommonStatsUnitCalcMaxDurability(hItem);
				nDurability = D2CommonStatsUnitGetValue(hItem, 72);
				if (nMaxDurability && nDurability != nMaxDurability)
					fRepair = TRUE;
			}
			if (ITEMSTestRepairQuantity(hItem))
			{
				nMaxStack = ITEMSGetTypeMaxStack(hItem);
				if (D2CommonStatsUnitGetValue(hItem, 70) < nMaxStack)
					fRepair = TRUE;
			}
			ITEMSTestHasCharges(hItem, &fFull);
			if (!fFull || fRepair)
			{
				dwTotal += ITEMSCalcPrice(hItem, nDifficulty, dwQuestArg, nVendor, 3, D2CommonStatsUnitGetValue(hUnit, 12));
				if (pfnRepair)
					pfnRepair(pGame, hItem, hUnit);
			}
		}
		ptNode = ptNext;
	}
	return dwTotal;
}

static BOOL __fastcall ITEMSQualityCanStack(int nQuality)
{
	if (nQuality == 0)
		return FALSE;
	if (nQuality > 3 && nQuality <= 8)
		return FALSE;
	return TRUE;
}

BOOL __stdcall ITEMSTestCanStack(HUNIT hItem1, HUNIT hItem2)
{
	if (hItem1->dwClassId == hItem2->dwClassId && ITEMSDataGetModType(hItem1) == ITEMSDataGetModType(hItem2) && ITEMSDataGetUniqueOrSetRow(hItem1) == ITEMSDataGetUniqueOrSetRow(hItem2) && ITEMSGetTypeStackable(hItem1) && ITEMSTestEthereal(hItem1) == ITEMSTestEthereal(hItem2))
	{
		if (ITEMSQualityCanStack(ITEMSDataGetModType(hItem1)))
		{
			if (ITEMSQualityCanStack(ITEMSDataGetModType(hItem2)))
			{
				if (D2CommonStatsUnitGetValue(hItem1, 21) == D2CommonStatsUnitGetValue(hItem2, 21) && D2CommonStatsUnitGetValue(hItem1, 22) == D2CommonStatsUnitGetValue(hItem2, 22) && D2CommonStatsUnitGetValue(hItem1, 23) == D2CommonStatsUnitGetValue(hItem2, 23) && D2CommonStatsUnitGetValue(hItem1, 24) == D2CommonStatsUnitGetValue(hItem2, 24) && D2CommonStatsUnitGetValue(hItem1, 159) == D2CommonStatsUnitGetValue(hItem2, 159) && D2CommonStatsUnitGetValue(hItem1, 160) == D2CommonStatsUnitGetValue(hItem2, 160))
				{
					if (ITEMSCurGemSockets(hItem1) <= 0 && ITEMSCurGemSockets(hItem2) <= 0)
						return TRUE;
				}
			}
		}
	}
	return FALSE;
}

BOOL __stdcall ITEMSValidateQuantity(HUNIT hUnit)
{
	int n;

	if (!(hUnit == NULL)) {
		n = D2CommonStatsUnitGetValue(hUnit, 70);
		if (n >= 0)
			return TRUE;
		if (!D2CommonStatsGetTotalValue(hUnit, 125))
			return FALSE;
		D2CommonStatsUnitSetValue(hUnit, 70, 0);
		return TRUE; }
	return FALSE;
}

BOOL __stdcall ITEMSTestSetComplete(HUNIT hUnit, HUNIT hItem)
{
	return FALSE;
}

DWORD __stdcall ITEMSGetSetCompletionRecord(HUNIT hOwner, HUNIT hItem, DWORD fWithItem)
{
	DWORD dwItems;
	DWORD dwSetId;
	PTSETITEMSTXT ptSetMods;
	PTSETITEMINFO ptSetItemInfo;
	PTINVLISTNODE ptNode;
	HUNIT hEquip;
	PTITEMSTXT ptItemStats;
	int i;

	dwItems = 0;
	if (hItem == NULL)
		return 0;
	if (ITEMSDataGetModType(hItem) != 5)
		return 0;
	dwSetId = ITEMSDataGetUniqueOrSetRow(hItem);
	ptSetMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(dwSetId);
#line 5195
	D2ASSERT(ptSetMods);
	ptSetItemInfo = ptSetMods->items;
#line 5198
	D2ASSERT(ptSetItemInfo);
	if (hOwner->ptInventory != 0)
	{
		for (ptNode = (PTINVLISTNODE)D2CommonINVENTORYGetCategoryListHead(hOwner->ptInventory); ptNode != NULL; ptNode = (PTINVLISTNODE)D2CommonINVENTORYNodeGetNext(ptNode))
		{
			if (D2CommonINVENTORYNodeGetCategory(ptNode) != 3)
				continue;
			hEquip = (HUNIT)D2CommonINVENTORYNodeGetKeyA(ptNode);
			if (hEquip == NULL)
				continue;
			if (!fWithItem && hEquip == hItem)
				continue;
			if (ITEMSDataGetModType(hEquip) != 5)
				continue;
			if (ITEMSDataGetUniqueOrSetRow(hEquip) != dwSetId)
				continue;
			if (ITEMSDataTestFlags(hEquip, 16384))
				continue;
			if (ITEMSDataTestFlags(hEquip, 256))
				continue;
			ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hEquip->dwClassId);
#line 5219
			D2ASSERT(ptItemStats);
			for (i = 0; i < 6; i++)
			{
				if (ptItemStats->code == ptSetItemInfo[i].item)
					dwItems |= 1 << i;
			}
		}
	}
	return dwItems;
}

PTSETITEMINFO __stdcall ITEMSGetSetItemInfo(HUNIT hItem)
{
	PTSETITEMSTXT ptSetMods;
	PTSETITEMINFO ptSetItemInfo;
	PTITEMSTXT ptItemStats;
	int i;

	if (hItem == NULL)
		return NULL;
	if (ITEMSDataGetModType(hItem) != 5)
		return NULL;
	ptSetMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
#line 5247
	D2ASSERT(ptSetMods);
	ptSetItemInfo = ptSetMods->items;
#line 5250
	D2ASSERT(ptSetItemInfo);
	ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 5253
	D2ASSERT(ptItemStats);
	for (i = 0; i < 6; i++)
	{
		if (ptItemStats->code == ptSetItemInfo[i].item)
			return &ptSetItemInfo[i];
	}
	return NULL;
}

BOOL __stdcall ITEMSTestEffectsActive(HUNIT hItem)
{
#line 5276
	if (hItem != NULL && !ITEMSDataTestFlags(hItem, 256)
		&& !ITEMSDataTestFlags(hItem, 16384))
		return TRUE;
	return FALSE;
}

BOOL __stdcall ITEMSTestCharmActive(HUNIT hItem, HUNIT hUnit)
{
	if (!ITEMSTestEffectsActive(hItem))
		return FALSE;
	if (!ITEMSIsA(hItem, 13))
		return FALSE;
	if (ITEMSDataGetPage(hItem) != 0)
		return FALSE;
	return ITEMSTestFitsInventorySpace(hItem, hUnit, FALSE, NULL, NULL, NULL) != 0;
}

DWORD __stdcall ITEMSCountUnidentified(HUNIT hUnit)
{
	DWORD dwNode;
	HUNIT hItem;
	DWORD dwResult;
	int nCount;
	DWORD ptInventory;

	ptInventory = hUnit->ptInventory;
	nCount = 0;
	dwNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(ptInventory);
	while (dwNode != 0)
	{
		hItem = (HUNIT)D2CommonINVENTORYNodeGetKeyA(dwNode);
#line 5320
		if (!ITEMSDataTestFlags(hItem, 16))
#line 4282
		{
			dwResult = D2CommonINVENTORYNodeGetCategory(dwNode);
			if (dwResult == 1)
			{
				if (ITEMSDataGetPage(hItem) == 0 || ITEMSDataGetPage(hItem) == 3)
					nCount++;
			}
			else if (dwResult == 3)
			{
				nCount++;
			}
		}
		dwNode = D2CommonINVENTORYNodeGetNext(dwNode);
	}
	return nCount;
}

DWORD __stdcall ITEMSScaleValueByPlayerClass(HUNIT hUnit, DWORD dwValue)
{
	DWORD dwRes = dwValue;

	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (hUnit->dwClassId)
		{
		case 0:
		case 3:
		case 6:
			dwRes = dwValue + ((int)dwValue >> 1);
			break;
		case 4:
			dwRes = dwValue * 2;
			break;
		}
	}
	return dwRes;
}

DWORD __stdcall ITEMSScaleValueByPlayerClassAlt(HUNIT hUnit, DWORD dwValue)
{
	DWORD dwResult = dwValue;

	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (hUnit->dwClassId)
		{
		case 1:
		case 2:
		case 5:
			dwResult = dwValue * 2;
			break;
		case 0:
		case 3:
		case 6:
			dwResult = dwValue + ((int)dwValue >> 1);
			break;
		}
	}
	return dwResult;
}

WORD __stdcall ITEMSDataGetVersion(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 5404
	D2ASSERT(hItem);
#line 5405
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 5407
	D2ASSERT(ptItemData);
	return ptItemData->wVersion;
}

void __stdcall ITEMSDataSetVersion(HUNIT hItem, WORD wVersion)
{
	PTITEMDATA ptItemData;

#line 5415
	D2ASSERT(hItem);
#line 5416
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 5418
	D2ASSERT(ptItemData);
	ptItemData->wVersion = wVersion;
}

int __stdcall ITEMSGetAttackFrames(HUNIT hControlUnit, HUNIT hItem)
{
	char szCof[8];
	DWORD dwWClass;
	int nLength;
	int nAnimSpeed;
	int nFirstFrame;
	int nSpeed;

#line 5429
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
#line 5430
	D2ASSERT(ITEMSIsA(hItem, ITEMTYPE_WEAPON_TYPE));
#line 5431
	D2ASSERT(hControlUnit);
	nLength = 0;
	nAnimSpeed = 0;
	nFirstFrame = 0;
	dwWClass = ITEMSGetTypeWClass(hItem);
	D2CommonCOMPOSITGetCofName(hControlUnit, hControlUnit->dwClassId, 7, hControlUnit->eType, hControlUnit->ptInventory, szCof, &dwWClass, 0, 0);
	if (!D2CommonAnimTblsGetAnimInfo(szCof, &nLength, &nAnimSpeed, &nFirstFrame))
		return 45;
#line 5456
	D2ASSERT(nLength);
	nSpeed = 100;
	nSpeed += D2CommonStatsGetTotalValue(hItem, 92);
	nSpeed += D2CommonStatsGetTotalValue(hItem, 93);
	nSpeed += D2CommonStatsGetTotalValue(hItem, 94);
	nSpeed += D2CommonStatsUnitGetValue(hItem, 68);
	nAnimSpeed = nSpeed * nAnimSpeed / 100;
	return (nLength << 8) / nAnimSpeed;
}

BOOL __stdcall ITEMSTestHasCharges(HUNIT hItem, BOOL *pfFull)
{
	BOOL fHas;
	int nStat;
	int nValue;
	int nSkill, nLevel, nCharges, nMaxCharges;

	*pfFull = TRUE;
	fHas = FALSE;
	for (nStat = 204; nStat <= 213; nStat++)
	{
		nValue = D2CommonStatsUnitGetValue(hItem, nStat);
		if (nValue == 0)
			break;
		fHas = TRUE;
		ITEMSUnpackCharges(nValue, &nSkill, &nLevel, &nCharges, &nMaxCharges);
		if (nCharges < nMaxCharges)
		{
			*pfFull = FALSE;
			break;
		}
	}
	return fHas;
}

DWORD __stdcall ITEMSTestEthereal(HUNIT hItem)
{
#line 5517
	return ITEMSDataTestFlags(hItem, 4194304);
}

struct ITEMBRIEF
{
	int nClassId;
	WORD wX;
	WORD wY;
	BYTE bMode;
	DWORD dwFlags;
	BYTE bPage;
	BYTE bCategory;
	int nSocketed;
};
typedef struct ITEMBRIEF ITEMBRIEF;

struct BITBUFFER
{
	BYTE *pbData;
	int nLength;
	int nCurByte;
	int nCurBit;
};
typedef struct BITBUFFER BITBUFFER;

#define ITEMPACK_TAG		19786
#define ITEMPACK_EAR_CODE	544366949

PTITEMSTATCOSTTXT __stdcall ItemTblsGetItemStatCost(int nStat);
PTSTATLIST __stdcall StatsGetListWithStateOrFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag);
PTSTATLIST __stdcall StatsGetListWithStateAndFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag);
DWORD __stdcall StatsListGetValueB(PTSTATLIST ptStatsList, int nStat);
int __stdcall StatsListGetEntries(PTSTATLIST ptList, int *pnStats, int *pnValues, int nMax);

static const int sgcanSetBonusStates[] = { 161, 162, 163, 164, 165 };
extern const DWORD scdwTownScrollCode = 543388532;
extern const DWORD scdwIdScrollCode = 543388521;

BOOL __stdcall ITEMSUnpackBrief(BYTE *pbBuffer, int nSize, BOOL fSave, ITEMBRIEF *ptBrief)
{
	BITBUFFER tBuffer;
	int nSocketed;
	DWORD dwFlags;

	nSocketed = 0;
	FogBitManipInitBuffer(&tBuffer, pbBuffer, nSize);
	if (fSave && FogBitManipReadSigned(&tBuffer, 16) != ITEMPACK_TAG)
		return FALSE;
	dwFlags = FogBitManipReadUnsigned(&tBuffer, 32);
	ptBrief->dwFlags = dwFlags;
	FogBitManipReadUnsigned(&tBuffer, 10);
	ptBrief->bMode = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3);
	if (ptBrief->bMode != 3 && ptBrief->bMode != 5)
	{
		ptBrief->bCategory = (BYTE)FogBitManipReadUnsigned(&tBuffer, 4);
		ptBrief->wX = (WORD)FogBitManipReadUnsigned(&tBuffer, 4);
		ptBrief->wY = (WORD)FogBitManipReadUnsigned(&tBuffer, 4);
		ptBrief->bPage = (BYTE)FogBitManipReadUnsigned(&tBuffer, 3) - 1;
	}
	else
	{
		ptBrief->wX = (WORD)FogBitManipReadUnsigned(&tBuffer, 16);
		ptBrief->wY = (WORD)FogBitManipReadUnsigned(&tBuffer, 16);
	}
	if (dwFlags & 65536)
		ptBrief->nClassId = D2CommonItemTblsFindItemIndexByCode(ITEMPACK_EAR_CODE);
	else
		ptBrief->nClassId = D2CommonItemTblsFindItemIndexByCode(FogBitManipReadUnsigned(&tBuffer, 32));
	if (!(dwFlags & 35651584))
		nSocketed = FogBitManipReadUnsigned(&tBuffer, 3);
	ptBrief->nSocketed = nSocketed;
	return TRUE;
}

static BOOL ITEMSUnpackShort(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, DWORD dwVersion);
static int ITEMSUnpackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief, int *pnSocketed, DWORD dwVersion);

int __stdcall ITEMSUnpackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, int *pnSocketed, DWORD dwVersion)
{
	BITBUFFER tBuffer;
	DWORD dwFlags;
	BOOL fBrief;
	int i;

	fBrief = FALSE;
	FogBitManipInitBuffer(&tBuffer, pbBuffer, nSize);
	if (fSave && FogBitManipReadSigned(&tBuffer, 16) != ITEMPACK_TAG)
		return 0;
	dwFlags = FogBitManipReadUnsigned(&tBuffer, 32);
	if (ITEMSMaskFlags(dwFlags, 33554432))
	{
		fBrief = TRUE;
		ITEMSSetOrClearFlags(&dwFlags, 33554432, FALSE);
	}
	ITEMSDataSetFlags(hItem, 0xFFFFFFFF, FALSE);
	ITEMSDataSetFlags(hItem, dwFlags, TRUE);
	ITEMSDataSetFlags(hItem, 524288, FALSE);
	ITEMSSetLevelId(hItem, 1);
	for (i = 0; i < 3; i++)
	{
		ITEMSDataSetMagicPrefixAt(hItem, 0, i);
		ITEMSDataSetMagicSuffixAt(hItem, 0, i);
	}
	ITEMSDataSetRarePrefix(hItem, 0);
	ITEMSDataSetRareSuffix(hItem, 0);
	if (dwFlags & 2097152)
	{
		ITEMSUnpackShort(hItem, &tBuffer, fSave, dwVersion);
		if (pnSocketed)
			*pnSocketed = 0;
	}
	else if (ITEMSUnpackFull(hItem, &tBuffer, fSave, fBrief, pnSocketed, dwVersion) <= 0)
		return 0;
	return FogBitManipGetBytesUsed(&tBuffer);
}

static BOOL ITEMSUnpackShort(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, DWORD dwVersion)
{
	DWORD dwMode;
	DWORD dwCode;
	DWORD dwLow, dwHigh;
	char *pszName;

	ITEMSDataSetVersion(hItem, (WORD)FogBitManipReadUnsigned(ptBuffer, 10));
	dwMode = FogBitManipReadUnsigned(ptBuffer, 3);
	if (dwMode != 3 && dwMode != 5)
	{
		ITEMSSetCategory(hItem, (BYTE)FogBitManipReadUnsigned(ptBuffer, 4));
		D2CommonUnitSetX(hItem, FogBitManipReadUnsigned(ptBuffer, 4));
		D2CommonUnitSetY(hItem, FogBitManipReadUnsigned(ptBuffer, 4));
		ITEMSDataSetPage(hItem, (BYTE)FogBitManipReadUnsigned(ptBuffer, 3) - 1);
	}
	else
	{
		D2CommonUnitSetX(hItem, FogBitManipReadUnsigned(ptBuffer, 16));
		D2CommonUnitSetY(hItem, FogBitManipReadUnsigned(ptBuffer, 16));
	}
	D2CommonUnitSetMode(hItem, dwMode);
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		ITEMSDataSetUniqueOrSetRow(hItem, FogBitManipReadUnsigned(ptBuffer, 3));
		ITEMSDataSetEarLevel(hItem, (BYTE)FogBitManipReadUnsigned(ptBuffer, 7));
		do
			*pszName = (char)FogBitManipReadUnsigned(ptBuffer, 7);
		while (*pszName++);
	}
	else
	{
		dwCode = FogBitManipReadUnsigned(ptBuffer, 32);
		hItem->dwClassId = D2CommonItemTblsFindItemIndexByCode(dwCode);
		if (ITEMSIsA(hItem, 4))
			D2CommonStatsUnitSetValue(hItem, 14, FogBitManipReadUnsigned(ptBuffer, 1) ? FogBitManipReadUnsigned(ptBuffer, 32) : FogBitManipReadUnsigned(ptBuffer, 12));
		if (ITEMSIsA(hItem, 22))
		{
			if (dwCode == scdwTownScrollCode)
				ITEMSDataSetMagicSuffixAt(hItem, 0, 0);
			else if (dwCode == scdwIdScrollCode)
				ITEMSDataSetMagicSuffixAt(hItem, 1, 0);
		}
	}
	if (fSave && dwVersion > 86 && FogBitManipReadUnsigned(ptBuffer, 1))
	{
		dwLow = FogBitManipReadUnsigned(ptBuffer, 32);
		dwHigh = FogBitManipReadUnsigned(ptBuffer, 32);
		ITEMSDataSetRealmData(hItem, dwLow, dwHigh);
	}
	hItem->dwInitSeed = 0;
	D2CommonSeedSet(&hItem->tSeed, 0);
	ITEMSSetLevelId(hItem, 1);
	ITEMSDataSetModType(hItem, 2);
	return TRUE;
}

static void __fastcall ITEMSRaiseBaseStats(HUNIT hItem, int nStatId)
{
	PTITEMSTXT ptItemStats;
	int nItemIndex;
	int nValue;

	ptItemStats = (PTITEMSTXT)D2CommonItemTblsFindItemByCode(ITEMSGetTypeCode(hItem), &nItemIndex);
	switch (nStatId)
	{
	case 16:
	case 31:
		if (ITEMSIsA(hItem, 50) && ptItemStats->maxac != 0)
		{
			nValue = D2CommonStatsUnitGetBaseValue(hItem, 31) + 1;
			if (nValue <= ptItemStats->maxac)
				nValue = ptItemStats->maxac + 1;
			D2CommonStatsUnitSetValue(hItem, 31, nValue);
		}
		break;
	case 17:
	case 22:
		if (ITEMSIsA(hItem, 45))
		{
			if (ptItemStats->maxdam != 0)
				D2CommonStatsUnitSetValue(hItem, 22, D2CommonStatsUnitGetBaseValue(hItem, 22) + 1);
			if (ptItemStats->bTwoHandMaxDam != 0)
				D2CommonStatsUnitSetValue(hItem, 24, D2CommonStatsUnitGetBaseValue(hItem, 24) + 1);
			if (ITEMSGetTypeThrowable(hItem))
				D2CommonStatsUnitSetValue(hItem, 160, D2CommonStatsUnitGetBaseValue(hItem, 160) + 1);
		}
		break;
	case 18:
	case 21:
		if (ITEMSIsA(hItem, 45))
		{
			if (ptItemStats->mindam != 0)
				D2CommonStatsUnitSetValue(hItem, 21, D2CommonStatsUnitGetBaseValue(hItem, 21) + 1);
			if (ptItemStats->bTwoHandMinDam != 0)
				D2CommonStatsUnitSetValue(hItem, 23, D2CommonStatsUnitGetBaseValue(hItem, 23) + 1);
			if (ITEMSGetTypeThrowable(hItem))
				D2CommonStatsUnitSetValue(hItem, 159, D2CommonStatsUnitGetBaseValue(hItem, 159) + 1);
		}
		break;
	}
}

static void ITEMSReadStatBits(BITBUFFER *ptBuffer, PTSTATLIST ptList, PTITEMSTATCOSTTXT ptStatCost, int nStat, int nBits)
{
	int nValue;

	nValue = FogBitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
	D2CommonStatsListSetValueB(ptList, nStat, nValue);
}

static void ITEMSReadStat(BITBUFFER *ptBuffer, PTSTATLIST ptList, int nStat)
{
	PTITEMSTATCOSTTXT ptStatCost;
	int nBits;
	int nValue;

	ptStatCost = ItemTblsGetItemStatCost(nStat);
	nBits = ptStatCost->save_bits;
	nValue = FogBitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
	D2CommonStatsListSetValueB(ptList, nStat, nValue);
}

static int ITEMSReadBaseStat(HUNIT hItem, BITBUFFER *ptBuffer, int nStat)
{
	PTITEMSTATCOSTTXT ptStatCost;
	int nBits;
	int nValue;

	ptStatCost = ItemTblsGetItemStatCost(nStat);
	nBits = ptStatCost->save_bits;
	nValue = FogBitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
	D2CommonStatsUnitSetValue(hItem, nStat, nValue);
	return nValue;
}

static void ITEMSReadStatShift(BITBUFFER *ptBuffer, PTSTATLIST ptList, int nStat, int nBits, int nAdd, BYTE nShift)
{
	int nValue;

	nValue = (FogBitManipReadUnsigned(ptBuffer, nBits) - nAdd) << nShift;
	D2CommonStatsListSetValueB(ptList, nStat, nValue);
}

static int ITEMSUnpackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief, int *pnSocketed, DWORD dwVersion)
{
	PTITEMSTATCOSTTXT ptStatCost;
	PTITEMSTXT ptItemStats;
	UNIQUEITEMMODSDATATBLDESC *ptUniques;
	SETITEMMODSDATATBLDESC *ptSets;
	PTSTATLIST ptList;
	DWORD dwMode;
	DWORD dwLow, dwHigh;
	DWORD dwLists;
	DWORD dwState, dwFlag;
	char *pszName;
	BOOL fError;
	int nSocketed;
	int nClass;
	int nLevel;
	int nLists;
	int nValue;
	int nBits;
	int nAdd;
	BYTE bShift;
	int nStat;
	int nGroup;
	int i;
	MAGICITEMMODSDATATBLDESC *ptAffixTbl;
	int nPrefixFirst;
	int nAutoFirst;
	WORD wAffix;

	fError = FALSE;
	ITEMSDataSetVersion(hItem, (WORD)FogBitManipReadUnsigned(ptBuffer, 10));
	dwMode = FogBitManipReadUnsigned(ptBuffer, 3);
	if (dwMode != 3 && dwMode != 5)
	{
		ITEMSSetCategory(hItem, (BYTE)FogBitManipReadUnsigned(ptBuffer, 4));
		D2CommonUnitSetX(hItem, FogBitManipReadUnsigned(ptBuffer, 4));
		D2CommonUnitSetY(hItem, FogBitManipReadUnsigned(ptBuffer, 4));
		ITEMSDataSetPage(hItem, (BYTE)FogBitManipReadUnsigned(ptBuffer, 3) - 1);
	}
	else
	{
		D2CommonUnitSetX(hItem, FogBitManipReadUnsigned(ptBuffer, 16));
		D2CommonUnitSetY(hItem, FogBitManipReadUnsigned(ptBuffer, 16));
	}
	D2CommonUnitSetMode(hItem, dwMode);
	nClass = D2CommonItemTblsFindItemIndexByCode(FogBitManipReadUnsigned(ptBuffer, 32));
	if (nClass >= 0)
		hItem->dwClassId = nClass;
	if (fBrief)
	{
		ITEMSSetLevelId(hItem, 1);
		ITEMSDataSetModType(hItem, 1);
		return TRUE;
	}
	nSocketed = FogBitManipReadUnsigned(ptBuffer, 3);
	if (pnSocketed)
		*pnSocketed = nSocketed;
	if (fSave)
	{
		hItem->dwInitSeed = FogBitManipReadUnsigned(ptBuffer, 32);
		D2CommonSeedSet(&hItem->tSeed, hItem->dwInitSeed);
	}
	nLevel = FogBitManipReadUnsigned(ptBuffer, 7);
	if (nLevel < 0)
		nLevel = 1;
	ITEMSSetLevelId(hItem, nLevel);
	ITEMSDataSetModType(hItem, FogBitManipReadUnsigned(ptBuffer, 4));
	if (FogBitManipReadUnsigned(ptBuffer, 1))
		ITEMSDataSetGfxIndex(hItem, (BYTE)FogBitManipReadUnsigned(ptBuffer, 3));
	ptAffixTbl = (MAGICITEMMODSDATATBLDESC *)D2CommonItemTblsGetMagicAffixDesc();
	nPrefixFirst = ptAffixTbl->ptPrefixes - ptAffixTbl->ptItemMods;
	nAutoFirst = ptAffixTbl->ptAutoMagic - ptAffixTbl->ptItemMods;
	switch (dwVersion)
	{
	case 72:
	case 73:
	case 80:
	case 81:
	case 82:
		nPrefixFirst -= 661;
		nAutoFirst -= 1262;
		break;
	case 83:
	case 84:
		nPrefixFirst -= 674;
		nAutoFirst -= 1265;
		break;
	case 85:
	case 86:
	case 87:
		nPrefixFirst -= 675;
		nAutoFirst -= 1266;
		break;
	case 88:
		nPrefixFirst -= 729;
		nAutoFirst -= 1440;
		break;
	}
	if (FogBitManipReadUnsigned(ptBuffer, 1))
	{
		wAffix = (WORD)FogBitManipReadUnsigned(ptBuffer, 11);
		if (dwVersion <= 88)
			wAffix = 0;
		else if (dwVersion <= 89)
			wAffix++;
		if (wAffix > 0)
			wAffix += nAutoFirst;
		ITEMSDataSetAutoAffix(hItem, wAffix);
	}
	else
		ITEMSDataSetAutoAffix(hItem, 0);
	switch (ITEMSDataGetModType(hItem))
	{
	case 1:
		ITEMSDataSetUniqueOrSetRow(hItem, FogBitManipReadUnsigned(ptBuffer, 3));
		break;
	case 2:
		if (ITEMSIsA(hItem, 13))
		{
			if (fSave || (ITEMSDataGetFlags(hItem) & 16))
			{
				if (FogBitManipReadUnsigned(ptBuffer, 1))
				{
					wAffix = (WORD)FogBitManipReadUnsigned(ptBuffer, 11);
					if (wAffix > 0)
						wAffix += nPrefixFirst;
					ITEMSDataSetMagicPrefixAt(hItem, wAffix, 0);
				}
				else
					ITEMSDataSetMagicSuffixAt(hItem, (WORD)FogBitManipReadUnsigned(ptBuffer, 11), 0);
			}
		}
		if (ITEMSIsA(hItem, 40) && !ITEMSIsA(hItem, 7))
			ITEMSDataSetUniqueOrSetRow(hItem, FogBitManipReadUnsigned(ptBuffer, 10));
		if (ITEMSIsA(hItem, 22) || ITEMSIsA(hItem, 18))
			ITEMSDataSetMagicSuffixAt(hItem, (WORD)FogBitManipReadUnsigned(ptBuffer, 5), 0);
		break;
	case 3:
		ITEMSDataSetUniqueOrSetRow(hItem, FogBitManipReadUnsigned(ptBuffer, 3));
		break;
	case 6:
	case 8:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			ITEMSDataSetRarePrefix(hItem, (WORD)FogBitManipReadUnsigned(ptBuffer, 8));
			ITEMSDataSetRareSuffix(hItem, (WORD)FogBitManipReadUnsigned(ptBuffer, 8));
		}
		for (i = 0; i < 3; i++)
		{
			if (FogBitManipReadUnsigned(ptBuffer, 1))
			{
				wAffix = (WORD)FogBitManipReadUnsigned(ptBuffer, 11);
				if (dwVersion <= 89)
					wAffix++;
				if (wAffix > 0)
					wAffix += nPrefixFirst;
				ITEMSDataSetMagicPrefixAt(hItem, wAffix, i);
			}
			else
				ITEMSDataSetMagicPrefixAt(hItem, 0, i);
			if (FogBitManipReadUnsigned(ptBuffer, 1))
			{
				wAffix = (WORD)FogBitManipReadUnsigned(ptBuffer, 11);
				if (dwVersion <= 89)
					wAffix++;
				ITEMSDataSetMagicSuffixAt(hItem, wAffix, i);
			}
			else
				ITEMSDataSetMagicSuffixAt(hItem, 0, i);
		}
		break;
	case 4:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			wAffix = (WORD)FogBitManipReadUnsigned(ptBuffer, 11);
			if (wAffix > 0)
				wAffix += nPrefixFirst;
			ITEMSDataSetMagicPrefixAt(hItem, wAffix, 0);
			ITEMSDataSetMagicSuffixAt(hItem, (WORD)FogBitManipReadUnsigned(ptBuffer, 11), 0);
		}
		break;
	case 7:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			ptUniques = ItemTblsGetUniqueItemDesc();
#line 5941
			D2ASSERT(ptUniques);
			nValue = FogBitManipReadUnsigned(ptBuffer, 12);
			if (nValue < 0)
				nValue = -1;
			if (nValue >= ptUniques->nSize)
				nValue = -1;
			ITEMSDataSetUniqueOrSetRow(hItem, nValue);
		}
		break;
	case 5:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			ptSets = ItemTblsGetSetItemDesc();
			nValue = FogBitManipReadUnsigned(ptBuffer, 12);
			if (nValue >= 0 && nValue < ptSets->nSize)
			{
				ITEMSDataSetUniqueOrSetRow(hItem, nValue);
				if (!ITEMSGetSetItemInfo(hItem))
					fError = TRUE;
			}
			else
				fError = TRUE;
		}
		break;
	default:
		fError = TRUE;
		break;
	}
	if (ITEMSDataGetFlags(hItem) & 67108864)
		ITEMSDataSetMagicPrefixAt(hItem, (WORD)FogBitManipReadUnsigned(ptBuffer, 16), 0);
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		ITEMSDataSetUniqueOrSetRow(hItem, FogBitManipReadUnsigned(ptBuffer, 3));
		ITEMSDataSetEarLevel(hItem, (BYTE)FogBitManipReadUnsigned(ptBuffer, 7));
		do
			*pszName = (char)FogBitManipReadUnsigned(ptBuffer, 7);
		while (*pszName++);
	}
	else if (ITEMSDataGetFlags(hItem) & 16777216)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		do
			*pszName = (char)FogBitManipReadUnsigned(ptBuffer, 7);
		while (*pszName++);
	}
	if (fSave && dwVersion > 86 && FogBitManipReadUnsigned(ptBuffer, 1))
	{
		dwLow = FogBitManipReadUnsigned(ptBuffer, 32);
		dwHigh = FogBitManipReadUnsigned(ptBuffer, 32);
		ITEMSDataSetRealmData(hItem, dwLow, dwHigh);
	}
	if (ITEMSIsA(hItem, 50))
	{
		ITEMSReadBaseStat(hItem, ptBuffer, 31);
		ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 6067
		D2ASSERT(ptItemStats);
		D2CommonStatsUnitSetValue(hItem, 20, ptItemStats->block);
		D2CommonStatsUnitSetValue(hItem, 67, -ptItemStats->speed);
		if (ITEMSReadBaseStat(hItem, ptBuffer, 73))
			ITEMSReadBaseStat(hItem, ptBuffer, 72);
	}
	else if (ITEMSIsA(hItem, 45))
	{
		ptItemStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 6091
		D2ASSERT(ptItemStats);
		D2CommonStatsUnitSetValue(hItem, 68, -ptItemStats->speed);
		if (ITEMSDataGetModType(hItem) == 1)
		{
			if (ptItemStats->maxdam)
				D2CommonStatsUnitSetValue(hItem, 22, ptItemStats->maxdam * 3 / 4);
			if (ptItemStats->mindam)
				D2CommonStatsUnitSetValue(hItem, 21, ptItemStats->mindam * 3 / 4);
			if (ptItemStats->bTwoHandMaxDam)
				D2CommonStatsUnitSetValue(hItem, 24, ptItemStats->bTwoHandMaxDam * 3 / 4);
			if (ptItemStats->bTwoHandMinDam)
				D2CommonStatsUnitSetValue(hItem, 23, ptItemStats->bTwoHandMinDam * 3 / 4);
			if (ptItemStats->maxmisdam)
			{
				D2CommonStatsUnitSetValue(hItem, 159, ptItemStats->minmisdam * 3 / 4);
				D2CommonStatsUnitSetValue(hItem, 160, ptItemStats->maxmisdam * 3 / 4);
			}
		}
		else
		{
			D2CommonStatsUnitSetValue(hItem, 22, ptItemStats->maxdam);
			D2CommonStatsUnitSetValue(hItem, 21, ptItemStats->mindam);
			D2CommonStatsUnitSetValue(hItem, 24, ptItemStats->bTwoHandMaxDam);
			D2CommonStatsUnitSetValue(hItem, 23, ptItemStats->bTwoHandMinDam);
			if (ptItemStats->maxmisdam)
			{
				D2CommonStatsUnitSetValue(hItem, 159, ptItemStats->minmisdam);
				D2CommonStatsUnitSetValue(hItem, 160, ptItemStats->maxmisdam);
			}
		}
		if (ITEMSTestEthereal(hItem))
		{
			D2CommonStatsUnitSetValue(hItem, 21, D2CommonStatsUnitGetBaseValue(hItem, 21) * 3 / 2);
			D2CommonStatsUnitSetValue(hItem, 22, D2CommonStatsUnitGetBaseValue(hItem, 22) * 3 / 2);
			D2CommonStatsUnitSetValue(hItem, 23, D2CommonStatsUnitGetBaseValue(hItem, 23) * 3 / 2);
			D2CommonStatsUnitSetValue(hItem, 24, D2CommonStatsUnitGetBaseValue(hItem, 24) * 3 / 2);
			D2CommonStatsUnitSetValue(hItem, 159, D2CommonStatsUnitGetBaseValue(hItem, 159) * 3 / 2);
			D2CommonStatsUnitSetValue(hItem, 160, D2CommonStatsUnitGetBaseValue(hItem, 160) * 3 / 2);
		}
		if (ITEMSReadBaseStat(hItem, ptBuffer, 73))
			ITEMSReadBaseStat(hItem, ptBuffer, 72);
	}
	else if (ITEMSIsA(hItem, 4))
		D2CommonStatsUnitSetValue(hItem, 14, FogBitManipReadUnsigned(ptBuffer, 1) ? FogBitManipReadUnsigned(ptBuffer, 32) : FogBitManipReadUnsigned(ptBuffer, 12));
	if (ITEMSGetTypeStackable(hItem))
		D2CommonStatsUnitSetValue(hItem, 70, dwVersion <= 80 ? FogBitManipReadUnsigned(ptBuffer, 8) : FogBitManipReadUnsigned(ptBuffer, 9));
	if (ITEMSDataGetFlags(hItem) & 2048)
	{
		nBits = ItemTblsGetItemStatCost(194)->save_bits;
		ITEMSSetGemSockets(hItem, FogBitManipReadUnsigned(ptBuffer, nBits));
	}
	if (fSave || (ITEMSDataGetFlags(hItem) & 16))
	{
		nLists = 0;
		dwLists = 0;
		if (dwVersion > 84 && ITEMSDataGetModType(hItem) == 5)
		{
			nLists = 5;
			dwLists = FogBitManipReadUnsigned(ptBuffer, 5);
		}
#line 6189
		if (ITEMSDataTestFlags(hItem, 67108864))
			nLists++;
		for (i = -1; i < nLists; i++)
		{
			if (i < 0)
			{
				dwState = 0;
				dwFlag = 64;
			}
#line 6208
			else if (ITEMSDataTestFlags(hItem, 67108864) && i == nLists - 1)
			{
				dwState = 167;
				dwFlag = 64;
			}
			else
			{
				if (!(dwLists & (1 << i)))
					continue;
				dwState = sgcanSetBonusStates[i];
				dwFlag = 8256;
			}
			ptList = StatsGetListWithStateOrFlag(hItem, dwState, dwFlag);
			if (ptList == NULL)
			{
				ptList = (PTSTATLIST)D2CommonStatsAllocList(hItem->dwMemPool, dwFlag, 0, 4, hItem->dwId);
				D2CommonStatsUnitLinkList(hItem, ptList);
				D2CommonStatsSetListState(ptList, dwState);
			}
			while (TRUE)
			{
				nStat = FogBitManipReadUnsigned(ptBuffer, 9);
				if (nStat == 511 || nStat >= ITEMPACK_STATS)
					break;
				ptStatCost = ItemTblsGetItemStatCost(nStat);
				if (ptStatCost == NULL)
					break;
				bShift = ptStatCost->valshift;
				nAdd = ptStatCost->save_add;
				switch (nStat)
				{
				case 3:
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, nStat, ptStatCost->save_bits);
					if (dwVersion <= 85)
					{
						ptStatCost = ItemTblsGetItemStatCost(7);
						nBits = ptStatCost->save_bits;
						nValue = FogBitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
						D2CommonStatsListSetValueB(ptList, 7, nValue << 8);
					}
					break;
				case 1:
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, nStat, ptStatCost->save_bits);
					if (dwVersion <= 85)
					{
						ITEMSReadStat(ptBuffer, ptList, 9);
					}
					break;
				case 17:
					ITEMSRaiseBaseStats(hItem, nStat);
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, nStat, ptStatCost->save_bits);
					ITEMSRaiseBaseStats(hItem, 18);
					ITEMSReadStat(ptBuffer, ptList, 18);
					break;
				case 48:
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 6;
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, nStat, nBits);
					ptStatCost = ItemTblsGetItemStatCost(49);
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 7;
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, 49, nBits);
					break;
				case 50:
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, nStat, ptStatCost->save_bits);
					ptStatCost = ItemTblsGetItemStatCost(51);
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 7;
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, 51, nBits);
					break;
				case 52:
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, nStat, ptStatCost->save_bits);
					ITEMSReadStat(ptBuffer, ptList, 53);
					break;
				case 54:
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, nStat, ptStatCost->save_bits);
					ptStatCost = ItemTblsGetItemStatCost(55);
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 7;
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, 55, nBits);
					ITEMSReadStat(ptBuffer, ptList, 56);
					break;
				case 57:
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 7;
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, nStat, nBits);
					ptStatCost = ItemTblsGetItemStatCost(58);
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 8;
					ITEMSReadStatBits(ptBuffer, ptList, ptStatCost, 58, nBits);
					ITEMSReadStat(ptBuffer, ptList, 59);
					D2CommonStatsUnitSetValue(hItem, 326, 1);
					break;
				case 134:
					if (dwVersion <= 89)
					{
						FogBitManipReadUnsigned(ptBuffer, 16);
						D2CommonStatsListSetValueB(ptList, nStat, 1);
					}
					else
					{
						nBits = ptStatCost->save_bits;
						nValue = (FogBitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add) << ptStatCost->valshift;
						D2CommonStatsListSetValueB(ptList, nStat, nValue);
					}
					break;
				default:
					nGroup = nStat;
					nBits = ptStatCost->save_bits;
					switch (nStat)
					{
					case 23:
						if (dwVersion <= 89)
							nBits = 5;
						break;
					case 24:
						if (dwVersion <= 89)
							nBits = 6;
						break;
					case 74:
						if (dwVersion <= 89)
						{
							nBits = 5;
							nAdd = 10;
						}
						break;
					case 79:
						if (dwVersion <= 89)
						{
							nBits = 8;
							nAdd = 20;
						}
						break;
					case 80:
						if (dwVersion <= 89)
						{
							nBits = 7;
							nAdd = 20;
						}
						break;
					case 204:
					case 205:
					case 206:
					case 207:
					case 208:
					case 209:
					case 210:
					case 211:
					case 212:
					case 213:
						if (dwVersion <= 73)
							nBits = 29;
						break;
					case 93:
					case 96:
					case 99:
					case 102:
					case 105:
						if (dwVersion <= 87)
							nBits = 6;
						break;
					case 92:
					case 94:
						nGroup = 93;
						break;
					case 95:
					case 97:
						nGroup = 96;
						break;
					case 98:
					case 100:
						nGroup = 99;
						break;
					case 101:
					case 103:
						nGroup = 102;
						break;
					case 104:
					case 106:
						nGroup = 105;
						break;
					}
					ITEMSReadStatShift(ptBuffer, ptList, nGroup, nBits, nAdd, bShift);
					break;
				}
			}
		}
	}
	return fError ? -1 : 1;
}

static int ITEMSPackItemBits(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fSocketed, BOOL fBrief);

int __stdcall ITEMSPackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, BOOL fSocketed, BOOL fBrief)
{
	BITBUFFER tBuffer;

	FogBitManipInitBuffer(&tBuffer, pbBuffer, nSize);
	ITEMSPackItemBits(hItem, &tBuffer, fSave, fSocketed, fBrief);
	return FogBitManipGetBytesUsed(&tBuffer);
}

static void ITEMSWriteBits(BITBUFFER *ptBuffer, int nValue, int nBits);

static int ITEMSClamp(int nValue, int nMin, int nMax)
{
	nValue = ITEMSMin(ITEMSMax(nValue, nMin), nMax);
	return nValue;
}

static void ITEMSPackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief);

static void ITEMSPackShort(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave)
{
	DWORD dwLow, dwHigh;
	DWORD dwCode;
	char *pszName;
	int nGold;

	ITEMSWriteBits(ptBuffer, ITEMSDataGetVersion(hItem), 10);
	ITEMSWriteBits(ptBuffer, hItem->dwMode, 3);
	if (hItem->dwMode != 3 && hItem->dwMode != 5)
	{
		ITEMSWriteBits(ptBuffer, ITEMSGetCategory(hItem), 4);
		ITEMSWriteBits(ptBuffer, ITEMSClamp(D2CommonUnitGetX(hItem), 0, 15), 4);
		ITEMSWriteBits(ptBuffer, ITEMSClamp(D2CommonUnitGetY(hItem), 0, 15), 4);
		ITEMSWriteBits(ptBuffer, (char)(ITEMSDataGetPage(hItem) + 1), 3);
	}
	else
	{
		ITEMSWriteBits(ptBuffer, D2CommonUnitGetX(hItem), 16);
		ITEMSWriteBits(ptBuffer, D2CommonUnitGetY(hItem), 16);
	}
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		ITEMSWriteBits(ptBuffer, ITEMSDataGetUniqueOrSetRow(hItem), 3);
		ITEMSWriteBits(ptBuffer, ITEMSDataGetEarLevel(hItem), 7);
		do
			ITEMSWriteBits(ptBuffer, *pszName, 7);
		while (*pszName++);
	}
	else
	{
		dwCode = ITEMSGetTypeCode(hItem);
		ITEMSWriteBits(ptBuffer, dwCode, 32);
		if (ITEMSIsA(hItem, 4))
		{
			nGold = D2CommonStatsUnitGetValue(hItem, 14);
			ITEMSWriteBits(ptBuffer, nGold >= 4096, 1);
			ITEMSWriteBits(ptBuffer, nGold, nGold >= 4096 ? 32 : 12);
		}
	}
	if (fSave)
	{
		dwLow = 0;
		dwHigh = 0;
		ITEMSDataGetRealmData(hItem, &dwLow, &dwHigh);
		if (dwHigh)
		{
			ITEMSWriteBits(ptBuffer, 1, 1);
			ITEMSWriteBits(ptBuffer, dwLow, 32);
			ITEMSWriteBits(ptBuffer, dwHigh, 32);
		}
		else
			ITEMSWriteBits(ptBuffer, 0, 1);
	}
}

static int ITEMSPackItemBits(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fSocketed, BOOL fBrief)
{
	DWORD dwFlags;
	PTINVLISTNODE ptNode;
	HUNIT hSocketed;

	FogBitManipGetBytesUsed(ptBuffer);
	dwFlags = ITEMSDataGetFlags(hItem);
	dwFlags &= ~524288;
	dwFlags |= 8388608;
	if (ITEMSGetTypeCompactSave(hItem))
		ITEMSSetOrClearFlags(&dwFlags, 2097152, TRUE);
	if (fBrief)
		ITEMSSetOrClearFlags(&dwFlags, 33554432, TRUE);
	if (fSave)
		FogBitManipWrite(ptBuffer, ITEMPACK_TAG, 16);
	else if (!(dwFlags & 16))
		dwFlags &= ~2048;
	FogBitManipWrite(ptBuffer, dwFlags, 32);
	if (dwFlags & 2097152)
		ITEMSPackShort(hItem, ptBuffer, fSave);
	else
		ITEMSPackFull(hItem, ptBuffer, fSave, fBrief);
	if (!fBrief && fSocketed && hItem->ptInventory)
	{
		for (ptNode = (PTINVLISTNODE)D2CommonINVENTORYGetCategoryListHead(hItem->ptInventory); ptNode != NULL; ptNode = (PTINVLISTNODE)D2CommonINVENTORYNodeGetNext(ptNode))
		{
			hSocketed = (HUNIT)D2CommonINVENTORYNodeGetKeyA(ptNode);
			FogBitManipByteAlign(ptBuffer);
			ITEMSPackItemBits(hSocketed, ptBuffer, fSave, fSocketed, FALSE);
		}
	}
	return FogBitManipGetBytesUsed(ptBuffer);
}

static void ITEMSWriteBits(BITBUFFER *ptBuffer, int nValue, int nBits)
{
	int nMax;

	if (nBits != 32)
	{
		nMax = (1 << nBits) - 1;
		nValue = ITEMSMin(ITEMSMax(nValue, 0), nMax);
	}
	FogBitManipWrite(ptBuffer, nValue, nBits);
}

extern int ITEMSCountSocketed(HUNIT hItem);   __inline int ITEMSCountSocketed(HUNIT hItem)
{
	PTINVLISTNODE ptNode;
	int nSocketed;

	nSocketed = 0;
	if (ITEMSGetTypeHasInv(hItem) && hItem->ptInventory)
	{
		for (ptNode = (PTINVLISTNODE)D2CommonINVENTORYGetCategoryListHead(hItem->ptInventory); ptNode != NULL; ptNode = (PTINVLISTNODE)D2CommonINVENTORYNodeGetNext(ptNode))
			nSocketed++;
	}
	return nSocketed;
}

static void ITEMSPackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief)
{
	int anDone[ITEMPACK_STATS];
	int anStats[ITEMPACK_STATS];
	int anValues[ITEMPACK_STATS];
	PTITEMSTATCOSTTXT ptStatCost;
	PTSTATLIST ptList;
	DWORD dwLists;
	char *pszName;
	WORD wSuffix;
	PTRUNESTXT ptRuneWord;
	BOOL fBadModType;
	BOOL fRuneWord;
	int nLists;
	int nStats;
	int nStat;
	int nValue;
	int nBits;
	int nGold;
	int nRow;
	int i, j;
	MAGICITEMMODSDATATBLDESC *ptAffixTbl;
	int nPrefixFirst;
	int nAutoFirst;
	WORD wAffix;

	fBadModType = FALSE;
	ITEMSWriteBits(ptBuffer, ITEMSDataGetVersion(hItem), 10);
	ITEMSWriteBits(ptBuffer, hItem->dwMode, 3);
	if (hItem->dwMode != 3 && hItem->dwMode != 5)
	{
		ITEMSWriteBits(ptBuffer, ITEMSGetCategory(hItem), 4);
		ITEMSWriteBits(ptBuffer, ITEMSClamp(D2CommonUnitGetX(hItem), 0, 15), 4);
		ITEMSWriteBits(ptBuffer, ITEMSClamp(D2CommonUnitGetY(hItem), 0, 15), 4);
		ITEMSWriteBits(ptBuffer, (char)(ITEMSDataGetPage(hItem) + 1), 3);
	}
	else
	{
		ITEMSWriteBits(ptBuffer, D2CommonUnitGetX(hItem), 16);
		ITEMSWriteBits(ptBuffer, D2CommonUnitGetY(hItem), 16);
	}
	if (fBrief)
	{
		FogBitManipWrite(ptBuffer, ITEMSGetNormalCode(hItem), 32);
		return;
	}
	FogBitManipWrite(ptBuffer, ITEMSGetTypeCode(hItem), 32);
	ITEMSWriteBits(ptBuffer, ITEMSCountSocketed(hItem), 3);
	if (fSave)
		FogBitManipWrite(ptBuffer, hItem->dwInitSeed, 32);
	ITEMSWriteBits(ptBuffer, ITEMSMin(ITEMSGetLevelId(hItem), 99), 7);
	ITEMSWriteBits(ptBuffer, ITEMSDataGetModType(hItem), 4);
	ITEMSWriteBits(ptBuffer, ITEMSGetVarInvGfx(hItem) != 0, 1);
	if (ITEMSGetVarInvGfx(hItem))
		ITEMSWriteBits(ptBuffer, ITEMSDataGetGfxIndex(hItem), 3);
	ptAffixTbl = (MAGICITEMMODSDATATBLDESC *)D2CommonItemTblsGetMagicAffixDesc();
	nPrefixFirst = ptAffixTbl->ptPrefixes - ptAffixTbl->ptItemMods;
	nAutoFirst = ptAffixTbl->ptAutoMagic - ptAffixTbl->ptItemMods;
	wAffix = ITEMSDataGetAutoAffix(hItem);
	if (wAffix > nAutoFirst)
		wAffix -= nAutoFirst;
	ITEMSWriteBits(ptBuffer, wAffix != 0, 1);
	if (wAffix)
		ITEMSWriteBits(ptBuffer, wAffix, 11);
	switch (ITEMSDataGetModType(hItem))
	{
	case 1:
		nRow = ITEMSDataGetUniqueOrSetRow(hItem);
		ITEMSWriteBits(ptBuffer, nRow, 3);
		break;
	case 3:
		nRow = ITEMSDataGetUniqueOrSetRow(hItem);
		ITEMSWriteBits(ptBuffer, nRow, 3);
		break;
	case 6:
	case 8:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			ITEMSWriteBits(ptBuffer, ITEMSDataGetRarePrefix(hItem), 8);
			ITEMSWriteBits(ptBuffer, ITEMSDataGetRareSuffix(hItem), 8);
		}
		for (i = 0; i < 3; i++)
		{
			wAffix = ITEMSDataGetMagicPrefixAt(hItem, i);
			if (wAffix > nPrefixFirst)
				wAffix -= nPrefixFirst;
			if (wAffix)
			{
				ITEMSWriteBits(ptBuffer, 1, 1);
				ITEMSWriteBits(ptBuffer, wAffix, 11);
			}
			else
				ITEMSWriteBits(ptBuffer, 0, 1);
			wAffix = ITEMSDataGetMagicSuffixAt(hItem, i);
			if (wAffix)
			{
				ITEMSWriteBits(ptBuffer, 1, 1);
				ITEMSWriteBits(ptBuffer, wAffix, 11);
			}
			else
				ITEMSWriteBits(ptBuffer, 0, 1);
		}
		break;
	case 4:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			wAffix = ITEMSDataGetMagicPrefixAt(hItem, 0);
			wSuffix = ITEMSDataGetMagicSuffixAt(hItem, 0);
			if (wAffix > nPrefixFirst)
				wAffix -= nPrefixFirst;
			ITEMSWriteBits(ptBuffer, wAffix, 11);
			ITEMSWriteBits(ptBuffer, wSuffix, 11);
		}
		break;
	case 5:
	case 7:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			nRow = ITEMSDataGetUniqueOrSetRow(hItem);
			ITEMSWriteBits(ptBuffer, nRow < 0 ? 4095 : nRow, 12);
		}
		break;
	case 2:
	default:
		if (ITEMSDataGetModType(hItem) != 2)
		{
			ITEMSDataSetModType(hItem, 2);
			fBadModType = TRUE;
		}
		if (ITEMSIsA(hItem, 13))
		{
			if (fSave || (ITEMSDataGetFlags(hItem) & 16))
			{
				wAffix = ITEMSDataGetMagicPrefixAt(hItem, 0);
				if (wAffix > nPrefixFirst)
					wAffix -= nPrefixFirst;
				ITEMSWriteBits(ptBuffer, wAffix != 0, 1);
				if (wAffix)
					ITEMSWriteBits(ptBuffer, wAffix, 11);
				else
					ITEMSWriteBits(ptBuffer, ITEMSDataGetMagicSuffixAt(hItem, 0), 11);
			}
		}
		if (ITEMSIsA(hItem, 40) && !ITEMSIsA(hItem, 7))
		{
			nRow = ITEMSDataGetUniqueOrSetRow(hItem);
			ITEMSWriteBits(ptBuffer, nRow, 10);
		}
		if (ITEMSIsA(hItem, 22) || ITEMSIsA(hItem, 18))
			ITEMSWriteBits(ptBuffer, ITEMSDataGetMagicSuffixAt(hItem, 0), 5);
		break;
	}
	if (ITEMSDataGetFlags(hItem) & 67108864)
	{
		ptRuneWord = (PTRUNESTXT)ITEMSGetRuneWord(hItem);
		if (ptRuneWord)
			wAffix = ptRuneWord->wNameString;
		else
			wAffix = 65535;
		ITEMSWriteBits(ptBuffer, wAffix, 16);
	}
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		ITEMSWriteBits(ptBuffer, ITEMSDataGetUniqueOrSetRow(hItem), 3);
		ITEMSWriteBits(ptBuffer, ITEMSDataGetEarLevel(hItem), 7);
		do
			ITEMSWriteBits(ptBuffer, *pszName, 7);
		while (*pszName++);
	}
	else if (ITEMSDataGetFlags(hItem) & 16777216)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		do
			ITEMSWriteBits(ptBuffer, *pszName, 7);
		while (*pszName++);
	}
	if (fSave)
	{
		DWORD dwLow, dwHigh;

		dwLow = 0;
		dwHigh = 0;
		ITEMSDataGetRealmData(hItem, &dwLow, &dwHigh);
		if (dwHigh)
		{
			ITEMSWriteBits(ptBuffer, 1, 1);
			ITEMSWriteBits(ptBuffer, dwLow, 32);
			ITEMSWriteBits(ptBuffer, dwHigh, 32);
		}
		else
			ITEMSWriteBits(ptBuffer, 0, 1);
	}
	if (ITEMSIsA(hItem, 50))
	{
		ptStatCost = ItemTblsGetItemStatCost(31);
		ITEMSWriteBits(ptBuffer, D2CommonStatsUnitGetBaseValue(hItem, 31) + ptStatCost->save_add, ptStatCost->save_bits);
		ptStatCost = ItemTblsGetItemStatCost(73);
		nValue = D2CommonStatsUnitGetBaseValue(hItem, 73);
		ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
		if (nValue)
		{
			ptStatCost = ItemTblsGetItemStatCost(72);
			ITEMSWriteBits(ptBuffer, D2CommonStatsUnitGetValue(hItem, 72) + ptStatCost->save_add, ptStatCost->save_bits);
		}
	}
	else if (ITEMSIsA(hItem, 45))
	{
		ptStatCost = ItemTblsGetItemStatCost(73);
		nValue = D2CommonStatsUnitGetBaseValue(hItem, 73);
		ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
		if (nValue)
		{
			ptStatCost = ItemTblsGetItemStatCost(72);
			ITEMSWriteBits(ptBuffer, D2CommonStatsUnitGetValue(hItem, 72) + ptStatCost->save_add, ptStatCost->save_bits);
		}
	}
	else if (ITEMSIsA(hItem, 4))
	{
		nGold = D2CommonStatsUnitGetValue(hItem, 14);
		ITEMSWriteBits(ptBuffer, nGold >= 4096, 1);
		ITEMSWriteBits(ptBuffer, nGold, nGold >= 4096 ? 32 : 12);
	}
	if (ITEMSGetTypeStackable(hItem))
		ITEMSWriteBits(ptBuffer, D2CommonStatsUnitGetValue(hItem, 70), 9);
	if (ITEMSDataGetFlags(hItem) & 2048)
	{
		ptStatCost = ItemTblsGetItemStatCost(194);
		ITEMSWriteBits(ptBuffer, D2CommonStatsUnitGetBaseValue(hItem, 194), ptStatCost->save_bits);
	}
	if (fSave || (ITEMSDataGetFlags(hItem) & 16))
	{
		nLists = 0;
		if (ITEMSDataGetModType(hItem) == 5)
		{
			dwLists = 0;
			for (i = 0; i < 5; i++)
			{
				ptList = StatsGetListWithStateAndFlag(hItem, sgcanSetBonusStates[i], 8256);
				if (!ptList)
					ptList = StatsGetListWithStateAndFlag(hItem, sgcanSetBonusStates[i], 64);
				if (ptList)
				{
					dwLists += 1 << i;
					nLists = i + 1;
				}
			}
			ITEMSWriteBits(ptBuffer, dwLists, 5);
		}
		fRuneWord = FALSE;
#line 6981
		if (ITEMSDataTestFlags(hItem, 67108864))
		{
			fRuneWord = TRUE;
			nLists++;
		}
		for (i = -1; i < nLists; i++)
		{
			if (i < 0)
				ptList = StatsGetListWithStateAndFlag(hItem, 0, 64);
			else if (fRuneWord && i == nLists - 1)
				ptList = StatsGetListWithStateOrFlag(hItem, 167, 64);
			else
			{
				ptList = StatsGetListWithStateAndFlag(hItem, sgcanSetBonusStates[i], 8256);
				if (ptList == NULL)
					ptList = StatsGetListWithStateAndFlag(hItem, sgcanSetBonusStates[i], 64);
			}
			if (ptList != NULL && !fBadModType)
			{
				memset(anDone, 0, sizeof(anDone));
				nStats = StatsListGetEntries(ptList, anStats, anValues, ITEMPACK_STATS);
				for (j = 0; j < nStats; j++)
				{
					nStat = anStats[j];
					ptStatCost = ItemTblsGetItemStatCost(nStat);
					if (!ptStatCost->save_bits)
						continue;
					nValue = anValues[j] >> ptStatCost->valshift;
					if (nValue != 0 && nValue - anDone[nStat] != 0)
					{
						anDone[nStat] = nValue;
						ITEMSWriteBits(ptBuffer, nStat, 9);
						switch (nStat)
						{
						case 17:
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, nBits);
							ptStatCost = ItemTblsGetItemStatCost(18);
							anDone[18] = StatsListGetValueB(ptList, 18);
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, anDone[18] + ptStatCost->save_add, nBits);
							break;
						case 48:
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, nBits);
							ptStatCost = ItemTblsGetItemStatCost(49);
							anDone[49] = StatsListGetValueB(ptList, 49);
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, anDone[49] + ptStatCost->save_add, nBits);
							break;
						case 50:
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, nBits);
							ptStatCost = ItemTblsGetItemStatCost(51);
							anDone[51] = StatsListGetValueB(ptList, 51);
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, anDone[51] + ptStatCost->save_add, nBits);
							break;
						case 52:
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, nBits);
							ptStatCost = ItemTblsGetItemStatCost(53);
							anDone[53] = StatsListGetValueB(ptList, 53);
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, anDone[53] + ptStatCost->save_add, nBits);
							break;
						case 54:
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, nBits);
							ptStatCost = ItemTblsGetItemStatCost(55);
							anDone[55] = StatsListGetValueB(ptList, 55);
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, anDone[55] + ptStatCost->save_add, nBits);
							ptStatCost = ItemTblsGetItemStatCost(56);
							anDone[56] = StatsListGetValueB(ptList, 56);
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, anDone[56] + ptStatCost->save_add, nBits);
							break;
						case 57:
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, nBits);
							ptStatCost = ItemTblsGetItemStatCost(58);
							anDone[58] = StatsListGetValueB(ptList, 58);
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, anDone[58] + ptStatCost->save_add, nBits);
							ptStatCost = ItemTblsGetItemStatCost(59);
							anDone[59] = StatsListGetValueB(ptList, 59);
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, anDone[59] + ptStatCost->save_add, nBits);
							break;
						case 326:
							break;
						default:
							nBits = ptStatCost->save_bits;
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, nBits);
							break;
						}
					}
				}
			}
			if (i < 0 || ptList != NULL || fRuneWord)
				ITEMSWriteBits(ptBuffer, 511, 9);
		}
	}
}

int __stdcall ITEMSGetIndexInSet(HUNIT hItem)
{
	PTSETITEMSTXT ptMods;
	DWORD dwCode;
	int i;

	if (ITEMSDataGetModType(hItem) == 5)
	{
		dwCode = ITEMSGetTypeCode(hItem);
		ptMods = (PTSETITEMSTXT)D2CommonItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
#line 7233
		D2ASSERT(ptMods);
		for (i = 0; i < ptMods->numitems; i++)
		{
			if (ptMods->items[i].item == dwCode)
				return i;
		}
	}
	return -1;
}
