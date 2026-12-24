#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\ITEMS\\Items.cpp"	/* The statement logic of the item type getters and tests, the price, level and charge functions, the colour transforms, the set functions and the pack and unpack functions, ITEMSUnpackFull, ITEMSTestFitsInventorySpace, ITEMSSumSocketedStat, ITEMSUnpackShort, ITEMSPackShort, ITEMSAddSocketedCosts, ITEMSPackFull and ITEMSCalcPrice follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "D2CMP.h"
#include "../MinMax.h"
#include "../DATATBLS/DataTbls.h"
#define SKILLS_GETTER_IN_FILE
#define SETITEMS_GETTER_IN_FILE
#include "../UNITS/UnitsLocal.h"

static __inline DWORD ITEMSUnitMode(HUNIT hUnit)
{
	if (hUnit == NULL)
		return 0;
	return UnitGetMode(hUnit);
}




static __inline int ITEMSUnitType(HUNIT hUnit)
{
	if (hUnit == NULL)
		return 6;
	return UnitGetType(hUnit);
}


static __inline int ITEMSUnitClass(HUNIT hUnit)
{
	if (hUnit == NULL)
		return -1;
	return UnitGetClass(hUnit);
}


__inline BOOL __fastcall ITEMSTestUnitFlag(HUNIT hUnit, DWORD dwFlag);






struct ITEMFORMULA
{
	HUNIT hUnit;
	HUNIT hItem;
};


__inline BOOL __fastcall ITEMSTestSkillHasDesc(int nSkill)
{
	PTSKILLSTXT ptSkill;
	int nDesc;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill != NULL)
	{
		nDesc = ptSkill->skilldesc;
		if (nDesc >= 0 && nDesc < sgptDataTables->nNumSkillDescs)
			return TRUE;
	}
	return FALSE;
}


__inline int __fastcall ItemTypesGetNum(void)
{
	return sgptDataTables->nNumItemTypes;
}


int __fastcall ITEMSFormulaValue(int nValue, void *pUser)
{
	return 0;
}

static int __fastcall ITEMSFormulaMin(int nA, int nB, int nUnused, void *pUser)
{
	return nA < nB ? nA : nB;
}

static int __fastcall ITEMSFormulaMax(int nA, int nB, int nUnused, void *pUser)
{
	return nA > nB ? nA : nB;
}


static int __fastcall ITEMSFormulaRandom(int nLow, int nHigh, int nUnused, void *pUser)
{
	if (pUser == NULL)
		return 0;
	return SeedRollBetween(&((ITEMFORMULA *)pUser)->hUnit->tSeed, nLow, nHigh);
}


static int __fastcall ITEMSFormulaStat(int nStat, int nKind, int nUnused, void *pUser)
{
	HUNIT hUnit;

	if (pUser == NULL)
		return 0;
	hUnit = ((ITEMFORMULA *)pUser)->hUnit;
	if (hUnit == NULL || nStat < 0 || nStat >= sgptDataTables->nNumStats)
		return 0;
	if (nStat == STATS_TOHIT)
		return UnitGetAttackerIndexedValue(hUnit);
	switch (nKind)
	{
	case 1:
		return StatsUnitGetBaseValue(hUnit, nStat, 0);
	case 2:
		return StatsGetTotalValue(hUnit, nStat, 0);
	default:
		return StatsUnitGetValue(hUnit, nStat, 0);
	}
}


static FORMULAFUNCTION satItemFormulaFunctions[4] =
{
	{ ITEMSFormulaMin, 2 },
	{ ITEMSFormulaMax, 2 },
	{ ITEMSFormulaRandom, 2 },
	{ ITEMSFormulaStat, 2 },
};
static int sgnItemFormulaFunctions = 4;


int __stdcall ITEMSCalcFormula(HUNIT hUnit, HUNIT hItem, DWORD nCalc)
{
	ITEMFORMULA tFormula;

	if (sgptDataTables->tItemsCode.pbCode == NULL)
		return 0;
	if (nCalc >= (DWORD)sgptDataTables->tItemsCode.nUsed)
		return 0;
	tFormula.hUnit = hUnit;
	tFormula.hItem = hItem;
	return FogFormulaEval(sgptDataTables->tItemsCode.pbCode + nCalc, sgptDataTables->tItemsCode.nUsed - nCalc, ITEMSFormulaValue, satItemFormulaFunctions, sgnItemFormulaFunctions, &tFormula);
}

void __stdcall ITEMSCreateItemData(struct D2POOLSYSTEM *pPool, HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return;
#line 203
	ptItemData = (PTITEMDATA)D2ALLOCPOOL(pPool, sizeof(ITEMDATA));
	if (!ptItemData)
	{
#line 206
		ErrorManagerHalt("Out of Memory in ITEMSDataInit()", D2_THIS_FILE, __LINE__);
		exit(-1);
	}
	memset(ptItemData, 0, sizeof(ITEMDATA));
	ptItemData->dwOwnerId = -1;
	hItem->uTypeData.ptItemData = ptItemData;
}

void __stdcall ITEMSFreeItemData(struct D2POOLSYSTEM *pPool, HUNIT hItem)
{
	if (UnitGetType(hItem) != UNIT_ITEM)
		return;
	INVENTORYUnlinkItem(hItem);
	if (hItem->uTypeData.ptItemData)
	{
#line 257
		D2FREEPOOL(pPool, hItem->uTypeData.ptItemData);
	}
}


BYTE __stdcall ITEMSGetCategory(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->bCategory;
		else
			return 0;
	}
	else
		return 0;
}

void __stdcall ITEMSSetCategory(HUNIT hItem, BYTE bCategory)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->bCategory = bCategory;
	}
}

struct D2SEED * __stdcall ITEMSGetItemSeed(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return &ptItemData->tSeed;
		else
			return NULL;
	}
	else
		return NULL;
}

void __stdcall ITEMSAdvanceItemSeed(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			SeedInit(&ptItemData->tSeed);
	}
}

DWORD __stdcall ITEMSGetItemSeedValue(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->dwSeedValue;
		else
			return 0;
	}
	else
		return 0;
}

void __stdcall ITEMSSetItemSeedValue(HUNIT hItem, DWORD dwSeedValue)
{
	PTITEMDATA ptItemData;

#line 378
	D2ASSERT(hItem);
#line 379
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = hItem->uTypeData.ptItemData;
#line 382
	D2ASSERT(ptItemData);
	ptItemData->dwSeedValue = dwSeedValue;
}

DWORD __stdcall ITEMSDataGetModType(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (!ptItemData)
			return 2;
		else
			return ptItemData->dwModType;
	}
	else
		return 2;
}

void __stdcall ITEMSDataSetModType(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->dwModType = dwValue;
	}
}

WORD __stdcall ITEMSDataGetMagicPrefixAt(HUNIT hItem, int nIndex)
{
	PTITEMDATA ptItemData;
	WORD wResult;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
		{
			wResult = ptItemData->awMagicPrefixes[nIndex];
			return wResult;
		}
		else
			return 0;
	}
	else
		return 0;
}

void __stdcall ITEMSDataSetMagicPrefixAt(HUNIT hItem, WORD wValue, int nIndex)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->awMagicPrefixes[nIndex] = wValue;
	}
}


WORD __stdcall ITEMSDataGetAutoAffix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->wAutoAffix;
		else
			return 0;
	}
	else
		return 0;
}

void __stdcall ITEMSDataSetAutoAffix(HUNIT hItem, WORD wValue)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->wAutoAffix = wValue;
	}
}

WORD __stdcall ITEMSDataGetMagicSuffixAt(HUNIT hItem, int nIndex)
{
	PTITEMDATA ptItemData;
	WORD wResult;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
		{
			wResult = ptItemData->awMagicSuffixes[nIndex];
			return wResult;
		}
		else
			return 0;
	}
	else
		return 0;
}

void __stdcall ITEMSDataSetMagicSuffixAt(HUNIT hItem, WORD wValue, int nIndex)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->awMagicSuffixes[nIndex] = wValue;
	}
}

WORD __stdcall ITEMSDataGetRarePrefix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->wRarePrefix;
		else
			return 0;
	}
	else
		return 0;
}

void __stdcall ITEMSDataSetRarePrefix(HUNIT hItem, WORD wValue)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->wRarePrefix = wValue;
	}
}

WORD __stdcall ITEMSDataGetRareSuffix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->wRareSuffix;
		else
			return 0;
	}
	else
		return 0;
}

void __stdcall ITEMSDataSetRareSuffix(HUNIT hItem, WORD wValue)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->wRareSuffix = wValue;
	}
}


#define ITEMSDataTestFlags(hItem, dwMask) ITEMSDataTestFlagsDebug(hItem, dwMask, __LINE__, D2_THIS_FILE)

DWORD __stdcall ITEMSDataTestFlagsDebug(HUNIT hItem, DWORD dwMask, int nLine, const char *pszFile)
{
	PTITEMDATA ptItemData;
	DWORD dwFlags;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
		{
			dwFlags = ptItemData->dwFlags;
			return dwFlags & dwMask;
		}
		else
			return 0;
	}
	else
		return 0;
}

void __stdcall ITEMSDataSetFlags(HUNIT hItem, DWORD dwMask, DWORD fSet)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
		{
			if (fSet)
				ptItemData->dwFlags |= dwMask;
			else
				ptItemData->dwFlags &= ~dwMask;
		}
	}
}

DWORD __stdcall ITEMSDataGetFlags(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->dwFlags;
		else
			return 0;
	}
	else
		return 0;
}

DWORD __stdcall ITEMSDataTestCmdFlags(HUNIT hItem, DWORD dwMask)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->dwCmdFlags & dwMask;
		else
			return 0;
	}
	else
		return 0;
}

void __stdcall ITEMSDataSetCmdFlags(HUNIT hItem, DWORD dwMask, DWORD fSet)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
		{
			if (fSet)
				ptItemData->dwCmdFlags |= dwMask;
			else
				ptItemData->dwCmdFlags &= ~dwMask;
		}
	}
}

DWORD __stdcall ITEMSDataGetCmdFlags(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->dwCmdFlags;
		else
			return 0;
	}
	else
		return 0;
}

int __stdcall ITEMSGetLevelId(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (!ptItemData)
			return 1;
		if ((int)ptItemData->nLevelId < 1)
			ptItemData->nLevelId = 1;
		return ptItemData->nLevelId;
	}
	return 1;
}

void __stdcall ITEMSSetLevelId(HUNIT hItem, DWORD nLevelId)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->nLevelId = (int)nLevelId >= 1 ? nLevelId : 1;
	}
}

BYTE __stdcall ITEMSDataGetPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->bPage;
		else
			return 255;
	}
	else
		return 255;
}

void __stdcall ITEMSDataSetPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->bPage = bValue;
	}
}

BYTE __stdcall ITEMSDataGetSwapPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->bSwapPage;
		else
			return 255;
	}
	else
		return 255;
}

void __stdcall ITEMSDataSetSwapPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->bSwapPage = bValue;
	}
}

BYTE __stdcall ITEMSDataGetPreviousPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->bPreviousPage;
		else
			return 255;
	}
	else
		return 255;
}

void __stdcall ITEMSDataSetPreviousPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->bPreviousPage = bValue;
	}
}

char * __stdcall ITEMSGetNameBuffer(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->achBuf;
		else
			return NULL;
	}
	else
		return NULL;
}

void __stdcall ITEMSSetNameBuffer(HUNIT hItem, const char *pszSrc)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			strcpy(ptItemData->achBuf, pszSrc);
	}
}

BYTE __stdcall ITEMSDataGetEarLevel(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->bEarLevel;
		else
			return 1;
	}
	else
		return 1;
}

void __stdcall ITEMSDataSetEarLevel(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->bEarLevel = bValue;
	}
}

BYTE __stdcall ITEMSDataGetGfxIndex(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			return ptItemData->bGfxIndex;
		else
			return 0;
	}
	else
		return 0;
}

void __stdcall ITEMSDataSetGfxIndex(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->bGfxIndex = bValue;
	}
}


static const char *sgpszNoInvGfx = "";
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




static BOOL ITEMSTestRepairQuantity(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (!ptItemType || !ptItemType->repair || UnitGetType(hItem) != UNIT_ITEM || !ITEMSGetTypeThrowableNoCheck(ITEMSGetType(hItem)) || !ITEMSGetTypeStackable(hItem) || ITEMSTestEthereal(hItem))
		return FALSE;
	return TRUE;
}


DWORD __stdcall ITEMSTestRepairable(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;
	PTITEMSTXT ptItemStats;
	BOOL fFull;

	if (!ITEMSDataTestFlags(hItem, ITEMFLAG_IDENTIFIED) || ITEMSDataTestFlags(hItem, ITEMFLAG_ETHEREAL))
		return FALSE;
	if (ITEMSTestHasCharges(hItem, &fFull) && !fFull)
		return TRUE;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (!ptItemType || !ptItemType->repair)
		return FALSE;
	if (ITEMSTestRepairQuantity(hItem))
		return TRUE;
	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats != NULL && ptItemStats->nodurability == 0 && ptItemStats->durability > 0 && StatsUnitCalcMaxDurability(hItem) && StatsUnitGetValue(hItem, STATS_ITEM_INDESCTRUCTIBLE, 0) <= 0)
			return TRUE;
	}
	return FALSE;
}



int __stdcall ITEMSGetShootsByIndex(int eType)
{
	PTITEMTYPESTXT ptItemType;

	ptItemType = ItemTypesGetRec(eType);
	if (!ptItemType)
		return 0;
	return ptItemType->shoots;
}


int __stdcall ITEMSGetShoots(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->shoots;
	return 0;
}


int __stdcall ITEMSGetQuiverByIndex(int eType)
{
	PTITEMTYPESTXT ptItemType;

	ptItemType = ItemTypesGetRec(eType);
	if (!ptItemType)
		return 0;
	return ptItemType->quiver;
}


int __stdcall ITEMSGetQuiver(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->quiver;
	return 0;
}


BOOL __stdcall ITEMSAutoStacksByIndex(int eType)
{
	PTITEMTYPESTXT ptItemType;

	ptItemType = ItemTypesGetRec(eType);
	if (!ptItemType)
		return 0;
	return ptItemType->autostack;
}


BOOL __stdcall ITEMSAutoStacks(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->autostack;
	return 0;
}


BOOL __stdcall ITEMSIsReload(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->reload;
	return 0;
}


BOOL __stdcall ITEMSIsReEquip(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->reequip;
	return 0;
}


BYTE __stdcall ITEMSGetStorePage(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return (BYTE)-1;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType && (BYTE)ptItemType->storepage != 255)
		return ptItemType->storepage;
	return (BYTE)-1;
}


BYTE __stdcall ITEMSGetVarInvGfx(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->bVarInvGfx;
	return 0;
}



const char * __stdcall ITEMSGetVarInvGfxFile(HUNIT hItem, int nVariant)
{
	PTITEMTYPESTXT ptItemType;
	int nMax;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return sgpszNoInvGfx;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
	{
		nMax = ptItemType->bVarInvGfx - 1;
		return ptItemType->invgfx[min(max(nVariant, 0), nMax)];
	}
	return sgpszNoInvGfx;
}


BOOL __stdcall ITEMSIsMagicOnly(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->rare;
	return 0;
}


BOOL __stdcall ITEMSIsNormalOnly(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->magic;
	return 0;
}


BOOL __stdcall ITEMSIsTypeNormal(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 1;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->normal;
	return 1;
}

DWORD __stdcall ITEMSGetTypeWClass(HUNIT hItem)
{
	PTITEMSTXT ptStats;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptStats != NULL)
		return ptStats->wclass;
	return 0;
}

DWORD __stdcall ITEMSGetTypeTwoHandedWClass(HUNIT hItem)
{
	PTITEMSTXT ptStats;

#line 1525
	D2ASSERT(hItem);
#line 1526
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 1529
	D2ASSERT(ptStats);
	return ptStats->dwTwoHandedWClass;
}

DWORD __stdcall ITEMSGetTypeCode(HUNIT hItem)
{
	PTITEMSTXT ptStats;

#line 1543
	D2ASSERT(hItem);
#line 1544
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 1547
	D2ASSERT(ptStats);
	return ptStats->code;
}

DWORD __stdcall ITEMSGetTypeAlternateGfxOrCode(HUNIT hItem)
{
	PTITEMSTXT ptStats;

#line 1556
	D2ASSERT(hItem);
#line 1557
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 1560
	D2ASSERT(ptStats);
	if (ptStats->alternategfx != 0)
		return ptStats->alternategfx;
	return ptStats->code;
}

BYTE __stdcall ITEMSGetTypeComponent(HUNIT hItem)
{
	PTITEMSTXT ptStats;

#line 1569
	D2ASSERT(hItem);
#line 1570
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 1573
	D2ASSERT(ptStats);
	return ptStats->component;
}

void __stdcall ITEMSGetTypeInvWidthHeight(HUNIT hItem, BYTE *pbInvWidth, BYTE *pbInvHeight, const char *pszFile, int nLine)
{
	PTITEMSTXT ptStats;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return;
	ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptStats != NULL)
	{
		*pbInvWidth = ptStats->invwidth;
		*pbInvHeight = ptStats->invheight;
	}
}

void __stdcall ITEMSGetTypeBodyLocs(HUNIT hItem, BYTE *pbBodyLoc1, BYTE *pbBodyLoc2)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
		if (!ptItemType)
		{
			*pbBodyLoc1 = 0;
			*pbBodyLoc2 = 0;
			return;
		}
		*pbBodyLoc1 = ptItemType->bodyloc1;
		*pbBodyLoc2 = ptItemType->bodyloc2;
	}
	else
	{
		*pbBodyLoc1 = 0;
		*pbBodyLoc2 = 0;
	}
}

DWORD __stdcall ITEMSGetType(HUNIT hItem)
{
#line 1640
	D2ASSERT(hItem);
	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	else
		return ITEMSGetTypeNoCheck(UnitGetClass(hItem));
}

DWORD __stdcall ITEMSGetTypeNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 1656
	D2ASSERT(ptItemStats);
	return ptItemStats->type;
}

BYTE __stdcall ITEMSGetTypeLevel(HUNIT hItem)
{
	PTITEMSTXT ptStats;

#line 1665
	D2ASSERT(hItem);
#line 1666
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 1669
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


static void ITEMSSumSocketedStat(int nStat, int *pnSum, HUNIT hItem)
{
	PTINVLISTNODE ptNode;
	HUNIT hSocketed;
	PTINVENTORY ptInventory;

	*pnSum = 0;
	if (hItem != NULL && hItem->eType == UNIT_ITEM && ITEMSGetTypeHasInv(hItem))
	{
		ptInventory = hItem->ptInventory;
		for (ptNode = INVENTORYGetCategoryListHead(ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			hSocketed = INVENTORYNodeGetKeyA(ptNode);
			if (UnitGetMode(hItem) == ITEMMODE_EQUIPPED)
				*pnSum += StatsUnitGetValue(hSocketed, nStat, 0);
		}
	}
}




DWORD __stdcall ITEMSTestFitsInventorySpace(HUNIT hItem, HUNIT hOwner, BOOL fSockets, int *pnFitsWidth, int *pnFitsHeight, int *pnFitsCount)
{
	PTITEMSTXT ptItemStats;
	DWORD dwIdentified;
	int nPercent;
	int nStrReq, nDexReq;
	int nStrAdd, nDexAdd;
	int nStrength, nDexterity;
	int nSocketSum;
	int nNeedS;
	int nRequiredLevel;
	int fFitsWidth, fFitsHeight, fFitsCount;
	int nClass;
	int nNeedD;
	int nMonster;

	if (pnFitsWidth != NULL)
		*pnFitsWidth = 0;
	if (pnFitsHeight != NULL)
		*pnFitsHeight = 0;
	if (pnFitsCount != NULL)
		*pnFitsCount = 0;
	ptItemStats = ITEMSUnitType(hItem) == UNIT_ITEM ? ItemTblsGetItemStats(UnitGetClass(hItem)) : NULL;
	if (ptItemStats == NULL)
		return FALSE;
	fFitsWidth = 1;
	fFitsHeight = 1;
	fFitsCount = 1;
	if (UnitGetType(hItem) == UNIT_ITEM)
	{
		if (hItem->uTypeData.ptItemData)
			dwIdentified = hItem->uTypeData.ptItemData->dwFlags & ITEMFLAG_IDENTIFIED;
		else
			dwIdentified = 0;
	}
	else
		dwIdentified = 0;
	nStrReq = ptItemStats->reqstr;
	nDexReq = ptItemStats->reqdex;
	nStrAdd = 0;
	nDexAdd = 0;
	nPercent = StatsGetTotalValue(hItem, STATS_ITEM_REQ_PERCENT, 0);
	if (nPercent != 0)
	{
		nStrAdd = UnitCalcPercent(nStrReq, nPercent, 100);
		nDexAdd = UnitCalcPercent(nDexReq, nPercent, 100);
	}
	if (ITEMSDataTestFlags(hItem, ITEMFLAG_ETHEREAL))
	{
		nStrAdd -= 10;
		nDexAdd -= 10;
	}

	nStrength = StatsUnitGetValue(hOwner, STATS_STRENGTH, 0);
	if (nStrength <= 0)
		fFitsWidth = 0;
	else
	{
		nNeedS = nStrReq + nStrAdd;
		if (nStrength < nNeedS)
			fFitsWidth = 0;
		else if (fSockets && StatsTestModifying(hItem, NULL))
		{
			ITEMSSumSocketedStat(STATS_STRENGTH, &nSocketSum, hItem);
			nStrength -= nSocketSum;
			if (nStrength <= 0)
				fFitsWidth = 0;
			else if (nStrength < nNeedS)
				fFitsWidth = 0;
		}
	}

	nDexterity = StatsUnitGetValue(hOwner, STATS_DEXTERITY, 0);
	if (nDexterity <= 0)
		fFitsHeight = 0;
	else
	{
		nNeedD = nDexReq + nDexAdd;
		if (nDexterity < nNeedD)
			fFitsHeight = 0;
		else if (fSockets)
		{
			ITEMSSumSocketedStat(STATS_DEXTERITY, &nSocketSum, hItem);
			nDexterity -= nSocketSum;
			if (nDexterity <= 0)
				fFitsHeight = 0;
			if (nDexterity < nNeedD)
				fFitsHeight = 0;
		}
	}

	nRequiredLevel = ITEMSCalcRequiredLevel(hItem, hOwner);
	if (nRequiredLevel != -1 && StatsUnitGetValue(hOwner, STATS_LEVEL, 0) < nRequiredLevel)
		fFitsCount = 0;

	if (pnFitsWidth != NULL)
		*pnFitsWidth = fFitsWidth;
	if (pnFitsHeight != NULL)
		*pnFitsHeight = fFitsHeight;
	if (pnFitsCount != NULL)
		*pnFitsCount = fFitsCount;

	if (fFitsWidth && fFitsHeight && fFitsCount && dwIdentified != 0)
	{
		if (ITEMSGetType(hItem) == ITEMTYPE_TOME && StatsUnitGetValue(hItem, STATS_QUANTITY, 0) <= 0)
			return FALSE;
		nClass = ITEMSGetClassSpecific(hItem);
		if (nClass != NUM_PLAYERCLASS)
		{
		if (hOwner == NULL)
			return FALSE;
		if (UnitGetType(hOwner) == UNIT_MONSTER && nClass == 4)
		{
			nMonster = MonStatsCheckClass(UnitGetClass(hOwner));
			if (nMonster >= 560 && nMonster <= 561)
				return TRUE;
		}
		if (UnitGetType(hOwner) == UNIT_PLAYER && nClass == UnitGetClass(hOwner))
			return TRUE;
			return FALSE;
		}
		return TRUE;
	}
	return FALSE;
}


BOOL __stdcall ITEMSTestUbercodeUnsetNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
	if (!ITEMSIsAByIndex(dwItemClassIndex, ITEMTYPE_ARMOR) && !ITEMSIsAByIndex(dwItemClassIndex, ITEMTYPE_WEAPON))
		return FALSE;
	if (ptItemStats->ubercode != ptItemStats->code && ptItemStats->ultracode != ptItemStats->code)
		return FALSE;
	if (ITEMSGetTypeNoCheck(dwItemClassIndex) == 38)
		return FALSE;
	return ptItemStats->quest == 0;
}

BOOL __stdcall ITEMSTestUbercodeUnset(HUNIT hItem)
{
#line 1911
	D2ASSERT(hItem);
#line 1912
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
	return ITEMSTestUbercodeUnsetNoCheck(UnitGetClass(hItem));
}


DWORD __stdcall ITEMSGetNormalCode(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

#line 1922
	D2ASSERT(hItem);
#line 1923
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats->normcode)
		return ptItemStats->normcode;
	return ptItemStats->code;
}


static __inline int ITEMSMaxLevel(int nLevel, int nReqLevel)
{
	if (nLevel <= nReqLevel)
		return nReqLevel;
	return nLevel;
}

static __inline int ITEMSMaxAffixLevel(int nLevel, PTMAGICAFFIXTXT ptAffix, HUNIT hUnit)
{
	if (ptAffix == NULL)
		return nLevel;
	if ((BYTE)ptAffix->Class != 255)
	{
		if (hUnit != NULL && (BYTE)ptAffix->Class == UnitGetClass(hUnit))
		{
			nLevel = ITEMSMaxLevel(nLevel, ptAffix->classlevelreq);
		}
		else
		{
			nLevel = ITEMSMaxLevel(nLevel, ptAffix->levelreq);
		}
	}
	else
	{
		nLevel = ITEMSMaxLevel(nLevel, ptAffix->levelreq);
	}
	return nLevel;
}





static int __fastcall ITEMSCalcRequiredLevel(HUNIT hItem, HUNIT hUnit)
{
	STATENTRY atSkills[64];
	DWORD dwQuality;
	PTMAGICAFFIXTXT ptPrefix;
	PTMAGICAFFIXTXT ptSuffix;
	PTMAGICAFFIXTXT ptAuto;
	PTUNIQUEITEMSTXT ptUnique;
	PTSETITEMSTXT ptSetItem;
	PTITEMSTXT ptItemStats;
	PTINVLISTNODE ptNode;
	PTSKILLSTXT ptSkill;
	HUNIT hSocketed;
	int nLevel;
	int nReqLevel;
	int nBonus;
	int nMaxLevel;
	int nSkills;
	int i;

	dwQuality = ITEMSDataGetModType(hItem);
	nLevel = 0;
	switch (dwQuality)
	{
	case ITEMQUAL_MAGIC:
		ptPrefix = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, 0));
		ptSuffix = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, 0));
		ptAuto = ItemTblsGetMagicAffix(ITEMSDataGetAutoAffix(hItem));
		nLevel = ITEMSMaxAffixLevel(nLevel, ptPrefix, hUnit);
		nLevel = ITEMSMaxAffixLevel(nLevel, ptSuffix, hUnit);
		nLevel = ITEMSMaxAffixLevel(nLevel, ptAuto, hUnit);
		break;
	case ITEMQUAL_RARE:
		for (i = 0; i < 3; i++)
		{
			ptPrefix = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
			ptSuffix = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
			nLevel = ITEMSMaxAffixLevel(nLevel, ptPrefix, hUnit);
			nLevel = ITEMSMaxAffixLevel(nLevel, ptSuffix, hUnit);
		}
		ptAuto = ItemTblsGetMagicAffix(ITEMSDataGetAutoAffix(hItem));
		nLevel = ITEMSMaxAffixLevel(nLevel, ptAuto, hUnit);
		break;
	case ITEMQUAL_CRAFTED:
		nBonus = 10;
		for (i = 0; i < 3; i++)
		{
			ptPrefix = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
			ptSuffix = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
			nLevel = ITEMSMaxAffixLevel(nLevel, ptPrefix, hUnit);
			nLevel = ITEMSMaxAffixLevel(nLevel, ptSuffix, hUnit);
			if (ptPrefix != NULL)
				nBonus += 3;
			if (ptSuffix != NULL)
				nBonus += 3;
		}
		nLevel += nBonus;
		nMaxLevel = DataTblsGetMaxLevel(0) - 1;
		if (nLevel > nMaxLevel)
			nLevel = nMaxLevel;
		break;
	case ITEMQUAL_UNIQUE:
		if ((int)ITEMSDataGetUniqueOrSetRow(hItem) < 0)
			break;
		ptUnique = UniqueItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptUnique == NULL)
			break;
		if (hUnit == NULL)
		{
			nReqLevel = ptUnique->lvl_req;
			if (nReqLevel >= 0)
				nLevel = nReqLevel;
			break;
		}
		if (ITEMSTestUnitFlag(hUnit, 33554432) || ITEMSDataGetVersion(hItem) >= 1)
		{
			nReqLevel = ptUnique->lvl_req;
			if (nReqLevel >= 0)
				nLevel = nReqLevel;
		}
		break;
	case ITEMQUAL_SET:
		ptSetItem = SetItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptSetItem != NULL)
		{
			nReqLevel = ptSetItem->lvl_req;
			if (nReqLevel >= 0)
				nLevel = nReqLevel;
		}
		break;
	}
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats != NULL)
	{
		nReqLevel = ptItemStats->levelreq;
		if (nReqLevel > nLevel)
			nLevel = nReqLevel;
	}
	if (hItem->ptInventory != NULL)
	{
		for (ptNode = INVENTORYGetCategoryListHead(hItem->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			hSocketed = INVENTORYNodeGetKeyA(ptNode);
			if (!hSocketed)
				break;
			nReqLevel = ITEMSCalcRequiredLevel(hSocketed, hUnit);
			if (nLevel <= nReqLevel)
				nLevel = nReqLevel;
		}
	}
	nSkills = StatsUnitGetStatEntries(hItem, STATS_ITEM_SINGLESKILL, atSkills, arrsize(atSkills));
	for (i = 0; i < nSkills; i++)
	{
		ptSkill = SkillsGetRec(atSkills[i].wLayer);
		if (ptSkill != NULL && ptSkill->reqlevel > nLevel)
			nLevel = ptSkill->reqlevel;
	}
	nSkills = StatsUnitGetStatEntries(hItem, STATS_ITEM_NONCLASSSKILL, atSkills, arrsize(atSkills));
	for (i = 0; i < nSkills; i++)
	{
		ptSkill = SkillsGetRec(atSkills[i].wLayer);
		if (ptSkill == NULL)
			continue;
		if (UnitGetType(hUnit) == UNIT_PLAYER && (signed char)ptSkill->charclass >= 0 && (signed char)ptSkill->charclass < NUM_PLAYERCLASS && (BYTE)UnitGetClass(hUnit) == (signed char)ptSkill->charclass)
		{
			if (ptSkill->reqlevel > nLevel)
				nLevel = ptSkill->reqlevel;
		}
		else
		{
			nReqLevel = ptSkill->reqlevel + 6;
			if (nReqLevel > nLevel)
				nLevel = nReqLevel;
		}
	}
	nLevel += StatsUnitGetValue(hItem, STATS_ITEM_LEVELREQ, 0);
	if (nLevel <= 0)
		nLevel = 0;
	return nLevel;
}

int __stdcall ITEMSGetRequiredLevel(HUNIT hItem, HUNIT hUnit)
{
	return ITEMSCalcRequiredLevel(hItem, hUnit);
}

DWORD __stdcall ITEMSTestTypeBodyLocEqual(HUNIT hItem, DWORD dwValue)
{
	BYTE bBodyLoc1, bBodyLoc2;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ITEMSGetTypeBodyLocs(hItem, &bBodyLoc1, &bBodyLoc2);
		if (bBodyLoc1 == dwValue || bBodyLoc2 == dwValue)
			return TRUE;
		if ((dwValue == 11 || dwValue == 12) && (bBodyLoc1 == BODYLOC_RARM || bBodyLoc2 == BODYLOC_RARM || bBodyLoc1 == BODYLOC_LARM || bBodyLoc2 == BODYLOC_LARM))
			return TRUE;
	}
	else
	{
#line 2168
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSCheckBodyLocation. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
	}
	return FALSE;
}

DWORD __stdcall ITEMSGetTypeThrowableNoCheck(DWORD eType)
{
	PTITEMTYPESTXT ptItemType;

	ptItemType = (int)eType >= 0 && (int)eType < sgptDataTables->nNumItemTypes ? sgptDataTables->ptItemTypesTxt + eType : NULL;
	if (!ptItemType)
		return 0;
	return ptItemType->throwable;
}

DWORD __stdcall ITEMSGetTypeThrowable(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->throwable;
	return 0;
}

DWORD __stdcall ITEMSGetTypeMissileType(HUNIT hUnit)
{
	if (hUnit == NULL || UnitGetType(hUnit) != UNIT_ITEM)
		return -1;
	return (ItemTblsGetItemStats(UnitGetClass(hUnit)))->missiletype;
}

BYTE __stdcall ITEMSGetTypeRangeAdder(HUNIT hUnit)
{
	if (hUnit == NULL || UnitGetType(hUnit) != UNIT_ITEM)
		return 0;
	return (ItemTblsGetItemStats(UnitGetClass(hUnit)))->rangeadder;
}

DWORD __stdcall ITEMSTestTypeWClassEqualNoCheck(DWORD dwItemClassIndex, DWORD dwValue)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 2260
	D2ASSERT(ptItemStats);
	return ptItemStats->wclass == dwValue;
}

DWORD __stdcall ITEMSTestTypeWClassEqual(HUNIT hItem, DWORD dwValue)
{
	if (hItem == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	return ITEMSTestTypeWClassEqualNoCheck(UnitGetClass(hItem), dwValue);
}

DWORD __stdcall ITEMSGetTypeTwoHandedNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 2287
	D2ASSERT(ptItemStats);
	return ptItemStats->bTwoHanded;
}

DWORD __stdcall ITEMSGetTypeTwoHanded(HUNIT hItem)
{
	if (hItem == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	return ITEMSGetTypeTwoHandedNoCheck(UnitGetClass(hItem));
}

DWORD __stdcall ITEMSGetTypeStackable(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

	if (hItem == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return 0;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 2315
	D2ASSERT(ptItemStats);
	return ptItemStats->stackable;
}

DWORD __stdcall ITEMSGetTypeBelt(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->beltable;
	return 0;
}

DWORD __stdcall ITEMSTestTypeGroupMatch(HUNIT hItem1, HUNIT hItem2)
{
	PTITEMSTXT ptStats1, ptStats2;
	BOOL fFound1, fFound2;
	DWORD dwClass1, dwClass2;
	DWORD i;

	if (hItem1 && hItem2)
	{
		dwClass1 = UnitGetClass(hItem1);
		dwClass2 = UnitGetClass(hItem2);
		if (dwClass1 == dwClass2)
			return TRUE;
		ptStats1 = ItemTblsGetItemStats(dwClass1);
		ptStats2 = ItemTblsGetItemStats(dwClass2);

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
	PTITEMSTXT ptItemStats;

#line 2447
	D2ASSERT(hItem);
#line 2448
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 2450
	D2ASSERT(ptItemStats);
	if (!(ptItemStats->autobelt)) {
		if (INVENTORYTestItemFits(ptInventory, hItem) == -1)
			return FALSE; }
	return TRUE;
}

DWORD __stdcall ITEMSGetTypeUseable(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 2470
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSIsUseable. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 2475
	D2ASSERT(ptItemStats);
	return ptItemStats->useable;
}

DWORD __stdcall ITEMSGetTypeUnique(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

#line 2484
	D2ASSERT(hItem);
#line 2485
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 2488
	D2ASSERT(ptItemStats);
	return ptItemStats->unique;
}

DWORD __stdcall ITEMSGetTypeQuest(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

#line 2497
	D2ASSERT(hItem);
#line 2498
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 2501
	D2ASSERT(ptItemStats);
	return ptItemStats->quest;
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



#define ITEMPACK_STATS		511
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
	nCost = nCost > 65535 && nTest ? nCost / 1024 * nMult : nCost * nMult / 1024;



int __fastcall ITEMSGetChargesCost(HUNIT hItem, int nCost)
{
	STATENTRY atCharges[64];
	PTSKILLSTXT ptSkill;
	int nStats;
	int nTotal;
	int nLayer;
	int nSkill, nLevel, nCharges, nMaxCharges;
	int nMult;
	int nChargeCost;
	int i;

	nStats = StatsUnitGetStatEntries(hItem, STATS_CHARGEDSKILL_FIRST, atCharges, arrsize(atCharges));
	nTotal = 0;
	for (i = 0; i < nStats; i++)
	{
		nLayer = atCharges[i].wLayer;
		nSkill = nLayer >> sgptDataTables->nStuffBits;
		nLevel = nLayer & sgptDataTables->nStuffMask;
		nMaxCharges = atCharges[i].nValue >> 8;
		nCharges = atCharges[i].nValue & 255;
		if (nCharges < nMaxCharges)
		{
			ptSkill = SkillsGetRec(nSkill);
			if (ptSkill != NULL)
			{
				nMult = nLevel + ptSkill->reqlevel / 6 * 2 + 2;
				if (nMult * nCost > 65535 && ptSkill->cost_mult)
				{
					nChargeCost = nMult * nCost / 1024 * ptSkill->cost_mult;
					nChargeCost += ptSkill->cost_add;
				}
				else
				{
					nChargeCost = ptSkill->cost_mult * nMult * nCost / 1024;
					nChargeCost += ptSkill->cost_add;
				}
				nTotal += (nMaxCharges - nCharges) * nChargeCost / nMaxCharges;
			}
		}
	}
	return nTotal;
}


void __fastcall ITEMSAddStatCosts(HUNIT hItem, int *pnBuy, int *pnSell, int *pnRepair, DWORD dwDivisor)
{
	STATENTRY atStats[511];
	PTITEMSTATCOSTTXT ptStatCost;
	PTSKILLSTXT ptSkill;
	int nBuyAdd, nSellAdd, nRepairAdd;
	int nStats;
	int nStat;
	int nValue;
	int i;

	nBuyAdd = 0;
	nSellAdd = 0;
	nRepairAdd = 0;
	nStats = StatsUnitGetFullEntries(hItem, atStats, arrsize(atStats));
	for (i = 0; i < nStats; i++)
	{
		nStat = atStats[i].wStatId;
		nValue = StatsUnitGetBonusValue(hItem, nStat, atStats[i].wLayer);
		if (nValue == 0)
			continue;
		ptStatCost = ItemStatCostGetRec(nStat);
		if (ptStatCost == NULL)
			continue;
		if (ptStatCost->valshift)
			nValue >>= ptStatCost->valshift;
		switch (ptStatCost->encode)
		{
		case 1:
			ptSkill = SkillsGetRec(atStats[i].wLayer);
			if (ptSkill != NULL)
			{
				ADD_ITEM_COST_N(ptSkill->cost_mult, ptSkill->cost_add, nValue, 4096)
			}
			break;
		case 2:
		{
			int nLayer, nSkill, nLevel;

			nLayer = atStats[i].wLayer;
			nSkill = nLayer >> sgptDataTables->nStuffBits;
			nLevel = nLayer & sgptDataTables->nStuffMask;
			ptSkill = SkillsGetRec(nSkill);
			ADD_ITEM_COST_N(ptSkill->cost_mult, ptSkill->cost_add, nLevel, 4096)
			break;
		}
		case 3:
		{
			int nLayer, nSkill, nLevel;

			nLayer = atStats[i].wLayer;
			nSkill = nLayer >> sgptDataTables->nStuffBits;
			nLevel = nLayer & sgptDataTables->nStuffMask;
			ptSkill = SkillsGetRec(nSkill);
			ADD_ITEM_COST_N(ptSkill->cost_mult, ptSkill->cost_add, nLevel, 4096)
			break;
		}
		case 4:
		{
			int nPeriod, nMin, nMax, nMean;

			ITEMSUnpackByTime(nValue, 0, 0, &nPeriod, &nMin, &nMax);
			nMean = (nMax + nMin) / 2;
			ADD_ITEM_COST_N(ptStatCost->multiply, ptStatCost->add, nMean, 1024)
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
	return (ItemTblsGetItemStats(ItemTblsFindItemIndexByCode(ITEMSGetNormalCode(hItem))))->gamble_cost;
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
	ptItemStats = ItemTblsGetItemStats(ItemTblsFindItemIndexByCode(ITEMSGetNormalCode(hItem)));
#line 2817
	D2ASSERT(ptItemStats);
	dwUberCode = ptItemStats->ubercode;
	dwUltraCode = ptItemStats->ultracode;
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
		ptBetter = ItemTblsFindItemByCode(dwUberCode, &nUberIndex);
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
		ptBetter = ItemTblsFindItemByCode(dwUltraCode, &nUltraIndex);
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


static void ITEMSAddSocketedCosts(HUNIT hItem, int *pnBuy, int *pnSell, int *pnRepair)
{
	PTINVLISTNODE ptNode;
	HUNIT hSocketed;
	PTITEMSTXT ptSocketStats;
	int nBuyAdd, nSellAdd, nRepairAdd;
	int nCost;

	nBuyAdd = 0;
	nSellAdd = 0;
	nRepairAdd = 0;
	if (hItem->ptInventory)
	{
		ptNode = INVENTORYGetCategoryListHead(hItem->ptInventory);
		while (ptNode)
		{
			hSocketed = INVENTORYNodeGetKeyA(ptNode);
			ptNode = INVENTORYNodeGetNext(ptNode);
			if (hSocketed)
			{
				ptSocketStats = ItemTblsGetItemStats(UnitGetClass(hSocketed));
				nCost = ptSocketStats->cost / 2;
				nBuyAdd += nCost;
				nSellAdd += nCost;
				nRepairAdd += nCost;
			}
		}
		*pnBuy += nBuyAdd;
		*pnSell += nSellAdd;
		*pnRepair += nRepairAdd;
	}
}


DWORD __fastcall ITEMSCalcPrice(HUNIT hPlayer, HUNIT hItem, int nDifficulty, BITBUFFER *ptQuestRecord, int nVendor, int nMode)
{
	int nPlayerLevel;
	int nReduced;
	int nGamble;
	PTITEMSTXT ptItemStats;
	PTMONSTATS ptMonStats;
	PTBOOKSTXT ptBookMods;
	PTMAGICAFFIXTXT ptMods;
	PTUNIQUEITEMSTXT ptUniqueMods;
	PTSETITEMSTXT ptSetMods;
	PTNPCTXT ptNpcStats;
	int nBuy, nSell, nRepair;
	int nBuyAdd, nSellAdd, nRepairAdd;
	int nDivisor;
	int nQuantity;
	int nMaxStack;
	int nDefense;
	int nQuality;
	int nDurability, nMaxDurability;
	BOOL fIdentified;
	BOOL fMagic;
	int i, j;

	if (!hPlayer || ITEMSUnitType(hItem) != UNIT_ITEM)
		return 2147483647;
	nPlayerLevel = StatsUnitGetValue(hPlayer, 12, 0);
	if (nMode == 3 && !ITEMSTestRepairable(hItem))
		return 0;
	if (ITEMSDataTestFlags(hItem, 131072))
		return 1;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	nQuantity = StatsUnitGetValue(hItem, 70, 0);
	if (nQuantity <= 0)
		nQuantity = 1;
	nReduced = StatsUnitGetValue(hPlayer, 87, 0);
	if (nReduced >= 99)
		nReduced = 99;
	if (nMode == 2)
	{
		if (ITEMSDataGetVersion(hItem) >= 1)
		{
			nGamble = ITEMSGetGambleCost(hItem, nPlayerLevel);
			if (nReduced)
				nGamble -= UnitCalcPercent(nGamble, nReduced, 100);
			return nGamble;
		}
		return ITEMSGetOldGambleCost(hItem);
	}
	nBuy = 0;
	nSell = 0;
	nRepair = 0;
	nDivisor = 1;
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		nBuy = ITEMSDataGetEarLevel(hItem) * ptItemStats->cost;
		nSell = nBuy;
	}
	else if (ITEMSIsA(hItem, 40))
	{
		ptMonStats = MonStatsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
		nBuy = ptItemStats->cost + (ptMonStats ? ptMonStats->Level[nDifficulty] * 8 : 0);
		nSell = nBuy;
	}
	else if (ITEMSIsA(hItem, 18))
	{
		ptBookMods = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 2977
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
	else if (ITEMSGetTypeStackable(hItem))
	{
		nBuy = ptItemStats->cost;
		nRepair = nSell = nBuy;
		nDivisor = ITEMSMax(ITEMSGetTypeMaxStack(hItem), 1);
	}
	else
	{
		nRepair = nSell = nBuy = ptItemStats->cost;
	}
	if (ITEMSIsA(hItem, 50))
	{
		nDefense = StatsUnitGetBaseValue(hItem, 31, 0);
		if (ptItemStats->maxac - ptItemStats->minac + 1 != 0 && ptItemStats->maxac)
		{
			nBuy = ptItemStats->cost * nDefense / ptItemStats->maxac;
			nSell = ptItemStats->cost * nDefense / ptItemStats->maxac;
			nRepair = ptItemStats->cost * nDefense / ptItemStats->maxac;
		}
	}
#line 3019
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
		ptMods = ItemTblsGetMagicAffix(ITEMSDataGetAutoAffix(hItem));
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
				ptMods = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, j));
				if (ptMods)
				{
					ADD_ITEM_COST(ptMods->multiply, ptMods->add)
				}
				ptMods = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, j));
				if (ptMods)
				{
					ADD_ITEM_COST(ptMods->multiply, ptMods->add)
				}
			}
			ITEMSAddStatCosts(hItem, &nBuy, &nSell, &nRepair, nDivisor);
			break;
		case 7:
			if ((int)ITEMSDataGetUniqueOrSetRow(hItem) >= 0)
			{
				ptUniqueMods = UniqueItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
				if (ptUniqueMods)
				{
					ADD_ITEM_COST(ptUniqueMods->cost_mult, ptUniqueMods->cost_add)
					break;
				}
			}
		case 4:
			ptMods = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, 0));
			if (ptMods)
			{
				ADD_ITEM_COST(ptMods->multiply, ptMods->add)
			}
			ptMods = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, 0));
			if (ptMods)
			{
				ADD_ITEM_COST(ptMods->multiply, ptMods->add)
			}
			ITEMSAddStatCosts(hItem, &nBuy, &nSell, &nRepair, nDivisor);
			break;
		case 5:
			ptSetMods = SetItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
			if (ptSetMods)
			{
				ADD_ITEM_COST(ptSetMods->cost_mult, ptSetMods->cost_add)
			}
			break;
		case 1:
			nBuyAdd = nBuy / -2;
			nSellAdd = nSell / -2;
			nRepairAdd = nRepair / -2;
			break;
		case 3:
		case 9:
			ITEMSAddStatCosts(hItem, &nBuy, &nSell, &nRepair, nDivisor);
			break;
		}
		nBuy += nBuyAdd / nDivisor;
		nSell += nSellAdd / nDivisor;
		nRepair += nRepairAdd / nDivisor;
		if (fMagic)
			ITEMSAddSkillCosts(hItem, &nBuy, &nSell, &nRepair, nDivisor);
	}
	ITEMSAddSocketedCosts(hItem, &nBuy, &nSell, &nRepair);
	if (ITEMSDataTestFlags(hItem, 4194304))
		nSell /= 4;
	if (ITEMSIsClassSpecific(hItem))
		nSell /= 4;
	switch (nMode)
	{
	case 1:
		if (ITEMSTestEthereal(hItem) && ITEMSTestTypeHasDurability(hItem))
		{
			nMaxDurability = StatsUnitCalcMaxDurability(hItem);
			nDurability = StatsUnitGetValue(hItem, 72, 0);
			if (nMaxDurability && nDurability <= 0)
				nSell = 0;
		}
		break;
	case 3:
		if (!ITEMSGetQuiver(hItem) && !ITEMSGetTypeThrowable(hItem) && ITEMSTestTypeHasDurability(hItem))
		{
			nDurability = StatsUnitGetValue(hItem, 72, 0);
			nMaxDurability = StatsUnitCalcMaxDurability(hItem);
			if (nMaxDurability && nDurability < nMaxDurability)
			{
				if (StatsUnitGetValue(hItem, 252, 0))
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
	}
	ptNpcStats = MonsterTblsGetNpc(nVendor);
#line 3265
	D2ASSERT(ptNpcStats);
	SCALE_ITEM_COST(nBuy, ptNpcStats->sell_mult, ptNpcStats->sell_mult)
	SCALE_ITEM_COST(nSell, ptNpcStats->buy_mult, ptNpcStats->sell_mult)
	SCALE_ITEM_COST(nRepair, ptNpcStats->rep_mult, ptNpcStats->rep_mult)
	for (i = 0; i < 3; i++)
	{
		if (ptNpcStats->questflag[i] && (StepTestGridBit(ptQuestRecord, ptNpcStats->questflag[i], 0) == 1 || StepTestGridBit(ptQuestRecord, ptNpcStats->questflag[i], 1) == 1))
		{
			SCALE_ITEM_COST(nBuy, ptNpcStats->questsellmult[i], ptNpcStats->questsellmult[i])
			SCALE_ITEM_COST(nSell, ptNpcStats->questbuymult[i], ptNpcStats->questbuymult[i])
			SCALE_ITEM_COST(nRepair, ptNpcStats->questrepmult[i], ptNpcStats->questrepmult[i])
		}
	}
	if (!ITEMSIsA(hItem, 18) && !ITEMSGetQuiver(hItem))
	{
		nBuy *= nQuantity;
		if (ITEMSGetTypeStackable(hItem) && ITEMSTestRepairable(hItem))
		{
			nMaxStack = ITEMSGetTypeMaxStack(hItem);
			if (nQuantity > nMaxStack)
				nQuantity = nMaxStack;
			if (nQuantity < nMaxStack && !StatsUnitGetValue(hItem, 253, 0))
				nRepair *= nMaxStack - nQuantity;
			else
				nRepair = 0;
			nSell = nMaxStack * nSell - nRepair;
		}
		else
			nSell *= nQuantity;
	}
	if (nMode == 3 && !ITEMSTestEthereal(hItem))
		nRepair += ITEMSGetChargesCost(hItem, 10000);
	if (nSell > ptNpcStats->max_buy[nDifficulty])
		nSell = ptNpcStats->max_buy[nDifficulty];
	switch (nMode)
	{
	case 1:
		return ITEMSMax(1, nSell);
	case 3:
		if (nReduced)
			nRepair -= UnitCalcPercent(nRepair, nReduced, 100);
		return ITEMSMax(1, nRepair);
	default:
		if (nReduced)
			nBuy -= UnitCalcPercent(nBuy, nReduced, 100);
		return ITEMSMax(1, nBuy);
	}
}

static void ITEMSAddSkillCosts(HUNIT hItem, int *pnBuy, int *pnSell, int *pnRepair, DWORD dwDivisor)
{
	STATENTRY atSkills[64];
	PTSKILLSTXT ptSkill;
	int nBuyAdd, nSellAdd, nRepairAdd;
	int nSkills;
	int nSkill;
	int nLevel;
	int nFactor;
	int i;

	if (ITEMSGetStaffMods(hItem) == NUM_PLAYERCLASS)
		return;
	nBuyAdd = 0;
	nSellAdd = 0;
	nRepairAdd = 0;
	nSkills = StatsUnitGetStatEntries(hItem, STATS_ITEM_SINGLESKILL, atSkills, arrsize(atSkills));
	for (i = 0; i < nSkills; i++)
	{
		nSkill = atSkills[i].wLayer;
		nLevel = atSkills[i].nValue;
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill != NULL)
		{
			nFactor = 2 * nLevel - 1;
			if (*pnBuy > 65535 && ptSkill->cost_mult)
			{
				nBuyAdd += (ptSkill->cost_mult / 1024 * *pnBuy + ptSkill->cost_add) * nFactor;
				nSellAdd += (ptSkill->cost_mult / 4096 * *pnSell + ptSkill->cost_add) * nFactor;
				nRepairAdd += (ptSkill->cost_mult / 1024 * *pnRepair + ptSkill->cost_add) * nFactor;
			}
			else
			{
				nBuyAdd += (ptSkill->cost_mult * *pnBuy / 1024 + ptSkill->cost_add) * nFactor;
				nSellAdd += (ptSkill->cost_mult * *pnSell / 4096 + ptSkill->cost_add) * nFactor;
				nRepairAdd += (ptSkill->cost_mult * *pnRepair / 1024 + ptSkill->cost_add) * nFactor;
			}
		}
	}
	*pnBuy += nBuyAdd / dwDivisor;
	*pnSell += nSellAdd / dwDivisor;
	*pnRepair += nRepairAdd / dwDivisor;
}


__inline BOOL __fastcall ITEMSTestUnitFlag(HUNIT hUnit, DWORD dwFlag)
{
	if (hUnit == NULL)
		return FALSE;
	if (hUnit->dwFlags & dwFlag)
		return TRUE;
	return FALSE;
}


DWORD __stdcall ITEMSGetPrice(HUNIT hPlayer, HUNIT hItem, int nDifficulty, BITBUFFER *ptQuestRecord, int nVendor, int nMode)
{
	return ITEMSCalcPrice(hPlayer, hItem, nDifficulty, ptQuestRecord, nVendor, nMode);
}

DWORD __stdcall ITEMSGetTypeMaxStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 3380
	D2ASSERT(ptItemStats);
	return ptItemStats->maxstack;
}

DWORD __stdcall ITEMSGetTypeMaxStack(HUNIT hItem)
{
	int nMaxStack;

#line 3391
	D2ASSERT(hItem);
#line 3392
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	nMaxStack = ITEMSGetTypeMaxStackNoCheck(UnitGetClass(hItem));
	nMaxStack += StatsUnitGetValue(hItem, STATS_ITEM_EXTRA_STACK, 0);
	nMaxStack = min(nMaxStack, 511);
	return nMaxStack;
}


DWORD __stdcall ITEMSGetTypeSpawnStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 3409
	D2ASSERT(ptItemStats);
	return ptItemStats->spawnstack;
}

DWORD __stdcall ITEMSGetTypeSpawnStack(HUNIT hItem)
{
#line 3424
	D2ASSERT(hItem);
#line 3425
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeSpawnStackNoCheck(UnitGetClass(hItem));
}

DWORD __stdcall ITEMSGetTypeMinStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 3439
	D2ASSERT(ptItemStats);
	return ptItemStats->minstack;
}

DWORD __stdcall ITEMSGetTypeMinStack(HUNIT hItem)
{
#line 3448
	D2ASSERT(hItem);
#line 3449
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeMinStackNoCheck(UnitGetClass(hItem));
}

DWORD __stdcall ITEMSTestTypeBitfieldFourthBit(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

#line 3458
	D2ASSERT(hItem);
#line 3459
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 3461
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 8;
}

int __stdcall ITEMSGetSpellIcon(HUNIT hItem)
{
	PTBOOKSTXT ptBookMods;
	PTITEMSTXT ptItemStats;
	BYTE bIcon;

#line 3473
	D2ASSERT(hItem);
#line 3474
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	if (ITEMSIsA(hItem, ITEMTYPE_SCROLL) || ITEMSIsA(hItem, ITEMTYPE_TOME))
	{
		ptBookMods = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
		if (!ptBookMods)
			return -1;
		bIcon = ptBookMods->spellicon;
	}
	else
	{
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 3485
		D2ASSERT(ptItemStats);
		bIcon = ptItemStats->spellicon;
	}
	return bIcon;
}

BYTE __stdcall ITEMSGetTypeDurWarning(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

#line 3496
	D2ASSERT(hItem);
#line 3497
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 3499
	D2ASSERT(ptItemStats);
	return ptItemStats->durwarning;
}

BYTE __stdcall ITEMSGetTypeQntWarning(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

#line 3508
	D2ASSERT(hItem);
#line 3509
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 3511
	D2ASSERT(ptItemStats);
	return ptItemStats->qntwarning;
}

short __stdcall ITEMSGetTypeStrBonus(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

	if (UnitGetType(hItem) == UNIT_ITEM)
	{
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats != NULL && ptItemStats->strbonus != 1)
			return ptItemStats->strbonus;
	}
	return 100;
}

short __stdcall ITEMSGetTypeDexBonus(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

	if (UnitGetType(hItem) == UNIT_ITEM)
	{
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats != NULL && ptItemStats->dexbonus != 1)
			return ptItemStats->dexbonus;
	}
	return 100;
}

DWORD __stdcall ITEMSGetTypeHasInvNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
	if (ptItemStats == NULL)
		return 0;
	return ptItemStats->hasinv;
}

DWORD __stdcall ITEMSGetTypeHasInv(HUNIT hItem)
{
	DWORD dwItemClassIndex;

	if (UnitGetType(hItem) == UNIT_ITEM)
	{
		dwItemClassIndex = UnitGetClass(hItem);
		return ITEMSGetTypeHasInvNoCheck(dwItemClassIndex);
	}
	return 0;
}


BOOL __stdcall ITEMSTestTypeHasDurability(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;
	int nMaxDurability;
	int nIndestructible;

	if (hItem == NULL)
		return FALSE;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats == NULL)
		return FALSE;
	if (ptItemStats->nodurability != 0 || ptItemStats->durability <= 0)
		return FALSE;
	nMaxDurability = StatsUnitCalcMaxDurability(hItem);
	if (nMaxDurability == 0)
		return FALSE;
	nIndestructible = StatsUnitGetValue(hItem, STATS_ITEM_INDESCTRUCTIBLE, 0);
	if (nIndestructible > 0)
		return FALSE;
	return TRUE;
}


int __stdcall ITEMSGetStaffMods(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return NUM_PLAYERCLASS;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return (BYTE)ptItemType->staffmods;
	return NUM_PLAYERCLASS;
}


BYTE __stdcall ITEMSGetTypeGemSocketsNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
	if (ptItemStats == NULL)
		return 0;
	return ptItemStats->gemsockets;
}


BYTE __stdcall ITEMSGetTypeGemSockets(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;
	int nLevel;
	int nMax;
	int nSockets;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
	{
		nSockets = ITEMSGetTypeGemSocketsNoCheck(UnitGetClass(hItem));
		nLevel = ITEMSGetLevelId(hItem);
		if (nLevel <= 25)
			nMax = ptItemType->maxsock1;
		else if (nLevel <= 40)
			nMax = ptItemType->maxsock25;
		else
			nMax = ptItemType->maxsock40;
		nSockets = min(nSockets, nMax);
		return nSockets;
	}
	return 0;
}


BYTE __stdcall ITEMSCurGemSockets(HUNIT hItem)
{
#line 3723
	D2ASSERT(hItem);
#line 3724
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return StatsUnitGetValue(hItem, STATS_ITEM_NUMSOCKETS, 0);
}


void __stdcall ITEMSAddGemSockets(HUNIT hItem, int nSockets)
{
	BYTE bInvWidth, bInvHeight;
	int nMax;
	int nArea;
	int nOld;
	int nTypeMax;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return;
	nMax = 6;
	bInvWidth = 0;
	bInvHeight = 0;
	ITEMSGetTypeInvWidthHeight(hItem, &bInvWidth, &bInvHeight, D2_THIS_FILE, __LINE__);
	nArea = bInvWidth * bInvHeight;
	if (nArea <= 6)
		nMax = nArea;
	if (nArea == 0)
		return;
	switch ((int)ITEMSDataGetModType(hItem))
	{
	case 5:
	case 7:
		nOld = StatsUnitGetValue(hItem, STATS_ITEM_NUMSOCKETS, 0);
		if (nOld > 0)
			nSockets = nOld;
		else
			nMax = min(nMax, 1);
		break;
	case 6:
		nMax = min(nMax, 2);
		break;
	case 4:
		nMax = min(nMax, 4);
		break;
	case 8:
	case 9:
		nMax = min(nMax, 3);
		break;
	}
	nTypeMax = ITEMSGetTypeGemSockets(hItem);
	nMax = min(nMax, nTypeMax);
	nSockets = D2CommonMin(max(nSockets, 1), nMax);
	if (nSockets > 0)
	{
		ITEMSDataSetFlags(hItem, ITEMFLAG_SOCKETED, TRUE);
		StatsUnitSetValue(hItem, STATS_ITEM_NUMSOCKETS, nSockets, 0);
	}
}


void __stdcall ITEMSSetGemSockets(HUNIT hItem, int nSockets)
{
	BYTE bInvWidth, bInvHeight;
	int nMax;
	int nArea;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return;
	nMax = 6;
	bInvWidth = 0;
	bInvHeight = 0;
	ITEMSGetTypeInvWidthHeight(hItem, &bInvWidth, &bInvHeight, D2_THIS_FILE, __LINE__);
	nArea = bInvWidth * bInvHeight;
	if (nArea <= 6)
		nMax = nArea;
	if (nMax <= 0)
		return;
	nMax = D2CommonMin(nMax, ITEMSGetTypeGemSockets(hItem));
	nSockets = D2CommonMax(nSockets, 1);
	nSockets = D2CommonMin(nSockets, nMax);
	ITEMSDataSetFlags(hItem, ITEMFLAG_SOCKETED, TRUE);
	StatsUnitSetValue(hItem, STATS_ITEM_NUMSOCKETS, nSockets, 0);
}


int __stdcall ITEMSGemApplyTypeByIndex(DWORD nIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(nIndex);
#line 3853
	D2ASSERT(ptItemStats);
	return ptItemStats->gemapplytype;
}


int __stdcall ITEMSGemApplyType(HUNIT hItem)
{
#line 3874
	D2ASSERT(hItem);
#line 3875
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGemApplyTypeByIndex(UnitGetClass(hItem));
}


BOOL __stdcall ITEMSIsGem(HUNIT hItem)
{
	return ITEMSIsA(hItem, ITEMTYPE_SOCKETFILLER);
}


struct RUNESTXT * __stdcall ITEMSGetRuneWord(HUNIT hItem)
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
	if (nQuality >= 4 && nQuality <= 9)
		return 0;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats->quest)
		return 0;
	if (!hItem->ptInventory)
		return 0;
	ptNode = INVENTORYGetCategoryListHead(hItem->ptInventory);
	if (!ptNode)
		return 0;
	nRunes = 0;
	while (ptNode)
	{
		hRune = INVENTORYNodeGetKeyA(ptNode);
		if (!hRune)
			return 0;
		anRunes[nRunes] = UnitGetClass(hRune);
		nRunes++;
		ptNode = INVENTORYNodeGetNext(ptNode);
	}
	nSockets = ITEMSCurGemSockets(hItem);
	if (nSockets != nRunes)
		return 0;
	ptRuneWordsTbl = ItemTblsGetRuneWordDesc();
	if (ptRuneWordsTbl == NULL)
		return 0;
	for (i = 0; i < ptRuneWordsTbl->nSize; i++)
	{
		ptRuneWord = &ptRuneWordsTbl->ptRunes[i];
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
				return ptRuneWord;
		}
next:	;
	}
	return 0;
}




BOOL __stdcall ITEMSIsAByIndex(DWORD dwItemClassIndex, int nType)
{
	PTITEMSTXT ptItemStats;
	int eType;
	int eType2;

	if (nType < 0 || nType >= sgptDataTables->nNumItemTypes)
		return FALSE;
	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
	if (ptItemStats == NULL)
		return FALSE;
	eType = ITEMSGetTypeNoCheck(dwItemClassIndex);
	if (eType < 0 || eType >= sgptDataTables->nNumItemTypes)
		return FALSE;
	if (sgptDataTables->pdwItemTypeEquivBits[sgptDataTables->nItemTypeEquivWords * eType + (nType >> 5)] & gdwBitMasks[nType & 31])
		return TRUE;
	eType2 = ptItemStats->type2;
	if (eType2 != 0 && eType2 < sgptDataTables->nNumItemTypes)
		return sgptDataTables->pdwItemTypeEquivBits[sgptDataTables->nItemTypeEquivWords * eType2 + (nType >> 5)] & gdwBitMasks[nType & 31];
	return FALSE;
}


BOOL __stdcall ITEMSTypeIsA(int eType, int nType)
{
	if (eType >= 0 && eType < sgptDataTables->nNumItemTypes && nType >= 0 && nType < sgptDataTables->nNumItemTypes)
		return sgptDataTables->pdwItemTypeEquivBits[sgptDataTables->nItemTypeEquivWords * eType + (nType >> 5)] & gdwBitMasks[nType & 31];
	return FALSE;
}


BOOL __stdcall ITEMSIsA(HUNIT hItem, int nType)
{
	PTITEMSTXT ptItemStats;
	short eType2;
	int eType;

	if (hItem == NULL)
		return FALSE;
	if (nType < 0 || nType >= sgptDataTables->nNumItemTypes)
		return FALSE;
	eType = ITEMSGetTypeNoCheck(UnitGetClass(hItem));
	if (gdwBitMasks[nType & 31] & sgptDataTables->pdwItemTypeEquivBits[sgptDataTables->nItemTypeEquivWords * eType + (nType >> 5)])
		return TRUE;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats != NULL)
	{
		eType2 = ptItemStats->type2;
		if (eType2 > 0 && eType2 < sgptDataTables->nNumItemTypes)
			return sgptDataTables->pdwItemTypeEquivBits[sgptDataTables->nItemTypeEquivWords * eType2 + (nType >> 5)] & gdwBitMasks[nType & 31];
	}
	return FALSE;
}

DWORD __stdcall ITEMSTestTypeBitfieldFirstBit(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 4131
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 1;
}

DWORD __stdcall ITEMSTestTypeBitfieldSecondBit(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 4141
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 2;
}

DWORD __stdcall ITEMSTestTypeBitfieldThirdBit(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 4151
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 4;
}

BOOL __stdcall ITEMSTestTypeSellableNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 4161
	D2ASSERT(ptItemStats);
	if (!(ptItemStats->quest >= 1)) {
		if (ptItemStats->type != 39)
			return TRUE; }
	return FALSE;
}

DWORD __stdcall ITEMSDataGetUniqueOrSetRow(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 4179
	D2ASSERT(hItem);
#line 4180
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = hItem->uTypeData.ptItemData;
#line 4182
	D2ASSERT(ptItemData);
	return ptItemData->dwUniqueOrSetRow;
}

void __stdcall ITEMSDataSetUniqueOrSetRow(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 4191
	D2ASSERT(hItem);
#line 4192
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = hItem->uTypeData.ptItemData;
#line 4194
	D2ASSERT(ptItemData);
	ptItemData->dwUniqueOrSetRow = dwValue;
}


void __stdcall ITEMSDataGetRealmData(HUNIT hItem, DWORD *pdwLow, DWORD *pdwHigh)
{
	PTITEMDATA ptItemData;

	if (hItem == NULL || UnitGetType(hItem) != UNIT_ITEM)
	{
		*pdwLow = 0;
		*pdwHigh = 0;
		return;
	}
	ptItemData = hItem->uTypeData.ptItemData;
	if (!ptItemData)
	{
		*pdwLow = 0;
		*pdwHigh = 0;
		return;
	}
	*pdwLow = ptItemData->adwRealmData[0];
	*pdwHigh = ptItemData->adwRealmData[1];
}


__inline PTSKILLSTXT __fastcall SkillsGetRec(int nSkill)
{
	if (nSkill >= 0 && nSkill < sgptDataTables->nNumSkills)
		return sgptDataTables->ptSkillsTxt + nSkill;
	else
		return NULL;
}

void __stdcall ITEMSDataSetRealmData(HUNIT hItem, DWORD dwLow, DWORD dwHigh)
{
	PTITEMDATA ptItemData;

	if (ITEMSUnitType(hItem) == UNIT_ITEM)
	{
		ptItemData = hItem->uTypeData.ptItemData;
		if (ptItemData)
			ptItemData->adwRealmData[0] = dwLow, ptItemData->adwRealmData[1] = dwHigh;
	}
}

void __stdcall ITEMSDataSetOwnerId(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 4255
	D2ASSERT(hItem);
#line 4256
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = hItem->uTypeData.ptItemData;
#line 4258
	D2ASSERT(ptItemData);
	ptItemData->dwOwnerId = dwValue;
}

DWORD __stdcall ITEMSDataGetOwnerId(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 4266
	D2ASSERT(hItem);
#line 4267
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = hItem->uTypeData.ptItemData;
#line 4269
	D2ASSERT(ptItemData);
	return ptItemData->dwOwnerId;
}

DWORD __stdcall ITEMSTestHasBodyLoc(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;
	BYTE bBodyLoc1, bBodyLoc2;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return 0;
	ITEMSGetTypeBodyLocs(hItem, &bBodyLoc1, &bBodyLoc2);
	if (bBodyLoc1 == 0 && bBodyLoc2 == 0)
		return 0;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
		return ptItemType->body;
	return 0;
}

BOOL __stdcall ITEMSIsClassSpecificByIndex(DWORD dwItemClassIndex)
{
	PTITEMTYPESTXT ptItemType;

	ptItemType = ItemTypesGetRec(ITEMSGetTypeNoCheck(dwItemClassIndex));
	if (!ptItemType)
		return FALSE;
	return (BYTE)ptItemType->Class < NUM_PLAYERCLASS;
}


BOOL __stdcall ITEMSIsClassSpecific(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return FALSE;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType != NULL)
	{
		if ((BYTE)ptItemType->Class >= NUM_PLAYERCLASS)
			return FALSE;
		return TRUE;
	}
	return FALSE;
}


int __stdcall ITEMSGetClassSpecific(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemType;

	if (ITEMSUnitType(hItem) != UNIT_ITEM)
		return NUM_PLAYERCLASS;
	ptItemType = ItemTypesGetRec(ITEMSGetType(hItem));
	if (ptItemType && (BYTE)ptItemType->Class < NUM_PLAYERCLASS)
		return (BYTE)ptItemType->Class;
	return NUM_PLAYERCLASS;
}

WORD __stdcall ITEMSGetWClassIndex(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;
	DWORD i;

	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 4392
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
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
#line 4408
	D2ASSERT(ptItemStats);
	return ptItemStats->Transmogrify != 0;
}

BOOL __stdcall ITEMSTestTypeTransmogrify(HUNIT hItem)
{
#line 4421
	D2ASSERT(hItem);
#line 4422
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSTestTypeTransmogrifyNoCheck(UnitGetClass(hItem));
}

BOOL __stdcall ITEMSTestModTypeMagicOrAbove(HUNIT hItem)
{
	int nModType;

	nModType = ITEMSDataGetModType(hItem);
	if (nModType >= 4 && nModType <= 9)
		return TRUE;
	return FALSE;
}

BOOL __stdcall ITEMSTestSellable(HUNIT hItem)
{
#line 4454
	if (!ITEMSDataTestFlags(hItem, ITEMFLAG_OWNED))
		return ITEMSTestTypeSellableNoCheck(ITEMSUnitClass(hItem));
	return FALSE;
}

BYTE __stdcall ITEMSGetTypeHitClass(HUNIT hItem)
{
	PTITEMSTXT ptStats;

#line 4466
	D2ASSERT(hItem);
#line 4467
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 4469
	D2ASSERT(ptStats);
	return ptStats->bHitClass;
}

BOOL __stdcall ITEMSTestOneOrTwoHanded(HUNIT hPlayer, HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

#line 4478
	D2ASSERT(hItem);
#line 4480
	D2ASSERT(hPlayer);
	if (UnitGetType(hPlayer) == UNIT_PLAYER && UnitGetClass(hPlayer) == 4)
	{
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 4488
		D2ASSERT(ptItemStats);
		if (ptItemStats->bOneOrTwoHanded)
			return TRUE;
	}
	return FALSE;
}

#define NUM_ICLASSES		9
#define NUM_ITRANSFORMS		21

static BYTE ITEMSPackTransform(int nClass, int nTransform)
{
	if (nClass > 0 && nClass < NUM_ICLASSES && nTransform >= 0 && nTransform < NUM_ITRANSFORMS)
		return (BYTE)((nTransform & 31) + (nClass << 5));
	return 0;
}

BYTE * __stdcall ITEMSGetColorTransform(HUNIT hUnit, HUNIT hItem, BYTE *pbTransform, BOOL fInventory)
{
	PTITEMSTXT ptItemStats;
	PTITEMSTXT ptGemItemStats;
	PTGEMSTXT ptGemMods;
	PTMAGICAFFIXTXT ptMagicMods;
	PTUNIQUEITEMSTXT ptUniqueMods;
	PTSETITEMSTXT ptSetItemMods;
	PTSTATESTXT ptState;
	PTINVENTORY ptInventory;
	PTINVLISTNODE ptNode;
	HUNIT hGem;
	int nState;
	int i;

	if (hItem == NULL)
		return NULL;
	if (hUnit != NULL)
	{

		for (i = 0; i < sgptDataTables->tStatesWithItemType.nCount; i++)
		{
			nState = sgptDataTables->tStatesWithItemType.pwStates[i];
			if (StatsGetState(hUnit, nState))
			{
				ptState = nState >= 0 && nState < sgptDataTables->nNumStates ? &sgptDataTables->ptStatesTxt[nState] : NULL;
				if (ptState != NULL && ptState->itemtrans < NUM_ITRANSFORMS && ITEMSIsA(hItem, ptState->itemtype))
				{
					ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
					if (ptItemStats != NULL)
						return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptState->itemtrans);
				}
			}
		}
	}
	switch (ITEMSDataGetModType(hItem))
	{
	case 4:
	case 6:
		for (i = 0; i < 3; i++)
		{
			ptMagicMods = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
			if (ptMagicMods && ptMagicMods->transformcolor != 255)
			{
				ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
				*pbTransform = ITEMSPackTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
				if (fInventory)
					return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptMagicMods->transformcolor);
				return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
			}
		}
		for (i = 0; i < 3; i++)
		{
			ptMagicMods = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
			if (ptMagicMods && ptMagicMods->transformcolor != 255)
			{
				ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
				*pbTransform = ITEMSPackTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
				if (fInventory)
					return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptMagicMods->transformcolor);
				return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
			}
		}
		break;
	case 7:

		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats == NULL || (int)ITEMSDataGetUniqueOrSetRow(hItem) < 0)
			return NULL;
		ptUniqueMods = UniqueItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptUniqueMods == NULL)
			return NULL;
		if (fInventory)
		{
			if (ptUniqueMods->invtransform < 0)
				return NULL;
			*pbTransform = ITEMSPackTransform(ptItemStats->Transform, ptUniqueMods->chrtransform);
			return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptUniqueMods->invtransform);
		}
		if (ptUniqueMods->chrtransform >= 0)
		{
			*pbTransform = ITEMSPackTransform(ptItemStats->Transform, ptUniqueMods->chrtransform);
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptUniqueMods->chrtransform);
		}
		return NULL;
	case 5:
		ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats == NULL)
			return NULL;
		ptSetItemMods = SetItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptSetItemMods == NULL)
			return NULL;
		if (fInventory)
		{
			if (ptSetItemMods->invtransform < 0)
				return NULL;
			*pbTransform = ITEMSPackTransform(ptItemStats->Transform, ptSetItemMods->chrtransform);
			return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptSetItemMods->invtransform);
		}
		if (ptSetItemMods->chrtransform >= 0)
		{
			*pbTransform = ITEMSPackTransform(ptItemStats->Transform, ptSetItemMods->chrtransform);
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptSetItemMods->chrtransform);
		}
		return NULL;
	default:
		if (ITEMSGetTypeHasInv(hItem) && ITEMSGetTypeGemSockets(hItem) > 0 && ITEMSDataTestFlags(hItem, ITEMFLAG_SOCKETED))
		{
			ptInventory = hItem->ptInventory;
			ptNode = INVENTORYGetCategoryListHead(ptInventory);
			if (ptNode)
			{
				hGem = INVENTORYNodeGetKeyA(ptNode);
				if (hGem != NULL && ITEMSIsA(hGem, ITEMTYPE_GEM))
				{
					ptGemItemStats = ItemTblsGetItemStats(UnitGetClass(hGem));
#line 4692
					D2ASSERT(ptGemItemStats);
					ptGemMods = ItemTblsGetGem(ptGemItemStats->gemoffset);
					ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
					*pbTransform = ITEMSPackTransform(ptItemStats->Transform, (BYTE)ptGemMods->transform);
					if (fInventory)
						return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, (BYTE)ptGemMods->transform);
					return D2CMPPalShiftGetTransform(ptItemStats->Transform, (BYTE)ptGemMods->transform);
				}
			}
		}
		break;
	}
	ptMagicMods = ItemTblsGetMagicAffix(ITEMSDataGetAutoAffix(hItem));
	if (ptMagicMods && ptMagicMods->transformcolor != 255)
	{
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		*pbTransform = ITEMSPackTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
		if (fInventory)
			return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptMagicMods->transformcolor);
		return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
	}
	return NULL;
}

__inline PTSETITEMSTXT __fastcall SetItemsGetRec(int nRow)
{
	if (nRow >= 0 && nRow < sgptDataTables->nNumSetItems)
		return sgptDataTables->ptSetItemsTxt + nRow;
	return NULL;
}



static BOOL ITEMSTestSetOrMagic(DWORD dwQuality)
{
	return dwQuality == ITEMQUAL_SET || dwQuality == ITEMQUAL_MAGIC;
}

static BOOL ITEMSTestRareOrUnique(DWORD dwQuality)
{
	return dwQuality == ITEMQUAL_RARE || dwQuality == ITEMQUAL_CRAFTED || dwQuality == ITEMQUAL_UNIQUE || dwQuality == ITEMQUAL_TEMPERED;
}


static BOOL ITEMSTestHasSocketed(HUNIT hItem)
{
	PTINVLISTNODE ptNode;
	PTINVENTORY ptInventory;

	ptInventory = hItem->ptInventory;
	for (ptNode = INVENTORYGetCategoryListHead(ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		if (INVENTORYNodeGetKeyA(ptNode))
			return TRUE;
	}
	return FALSE;
}


static __inline DWORD ITEMSGetSpawnedFlag(HUNIT hItem)
{
	if (hItem == NULL)
		return 0;
	return (hItem->dwFlags >> 25) & 1;
}

BOOL __stdcall ITEMSTestModifiable(HUNIT hItem)
{
	DWORD dwClass;
	DWORD dwQuality;
	DWORD fSpawned;
	PTITEMSTXT ptItemStats;

	if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
		return FALSE;
#line 4711
	if (ITEMSDataTestFlags(hItem, ITEMFLAG_OWNED))
		return FALSE;
	dwClass = UnitGetClass(hItem);
	if (!ITEMSTestTypeBitfieldFirstBit(dwClass))
		return FALSE;
	fSpawned = ITEMSGetSpawnedFlag(hItem);
	if (!fSpawned && ITEMSGetTypeThrowable(hItem))
		return FALSE;
	ptItemStats = ItemTblsGetItemStats(dwClass);
	if (ptItemStats->quest && ITEMSGetTypeCode(hItem) != 543647084)
		return FALSE;
	if (ITEMSTestHasSocketed(hItem))
		return FALSE;
#line 4740
	if (ITEMSDataTestFlags(hItem, ITEMFLAG_SOCKETED))
		return FALSE;
	dwQuality = ITEMSDataGetModType(hItem);
	if (ITEMSTestSetOrMagic(dwQuality) || ITEMSTestRareOrUnique(dwQuality))
		return FALSE;
	return TRUE;
}


static BOOL ITEMSGetTypeCompactSave(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 4803
	D2ASSERT(ptItemStats);
	return ptItemStats->compactsave;
}


BOOL __stdcall ITEMSTestNameable(HUNIT hItem)
{
	if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
		return FALSE;
#line 4683
	if (ITEMSDataTestFlags(hItem, ITEMFLAG_OWNED))
		return FALSE;
	if (ITEMSGetType(hItem) == ITEMTYPE_EAR)
		return FALSE;
	if (ITEMSGetType(hItem) == ITEMTYPE_BOWQUIVER)
		return FALSE;
	if (ITEMSGetType(hItem) == ITEMTYPE_XBOWQUIVER)
		return FALSE;
#line 4694
	if (ITEMSDataTestFlags(hItem, ITEMFLAG_BROKEN))
		return FALSE;
	if (ITEMSDataGetFlags(hItem) & 16777216)
		return FALSE;
	if (!ITEMSGetTypeCompactSave(hItem))
		return (ItemTblsGetItemStats(UnitGetClass(hItem)))->Nameable != 0;
	return FALSE;
}


BOOL __stdcall ITEMSTestSocketable(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;
	DWORD dwClass;

	if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
		return FALSE;
#line 4724
	if (ITEMSDataTestFlags(hItem, ITEMFLAG_OWNED))
		return FALSE;
	dwClass = UnitGetClass(hItem);
	ptItemStats = ItemTblsGetItemStats(dwClass);
	if (ptItemStats->quest && ITEMSGetTypeCode(hItem) != 543647084)
		return FALSE;
#line 4740
	if (ITEMSDataTestFlags(hItem, ITEMFLAG_BROKEN))
		return FALSE;
	if (ITEMSTestHasSocketed(hItem))
		return FALSE;
#line 4746
	if (ITEMSDataTestFlags(hItem, ITEMFLAG_SOCKETED))
		return FALSE;
	if (ITEMSGetTypeGemSockets(hItem))
		return ITEMSCurGemSockets(hItem) == 0;
	return FALSE;
}




static BOOL ITEMSTestQuantityMissing(HUNIT hItem)
{
	int nMaxStack;

	if (ITEMSTestRepairQuantity(hItem))
	{
		nMaxStack = ITEMSGetTypeMaxStack(hItem);
		if (StatsUnitGetValue(hItem, STATS_QUANTITY, 0) < nMaxStack)
			return TRUE;
	}
	return FALSE;
}

DWORD __stdcall ITEMSGetAllRepairCosts(void *pGame, HUNIT hUnit, int nVendor, int nDifficulty, BITBUFFER *ptQuestRecord, void (__fastcall *pfnRepair)(void *pGame, HUNIT hItem, HUNIT hUnit))
{
	PTINVENTORY ptInventory;
	HUNIT hItem;
	int nTotal;
	int nMaxDurability;
	int nDurability;
	BOOL fRepair;
	BOOL fFull;
	int i;

	if (hUnit == NULL)
		return 0;
	nTotal = 0;
	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return 0;
	for (i = 0; i < 13; i++)
	{
		hItem = INVENTORYGetLocSlot(ptInventory, i);
		if (hItem == NULL)
			continue;
		fRepair = FALSE;
		if (ITEMSTestRepairable(hItem) && ITEMSTestTypeHasDurability(hItem))
		{
			nMaxDurability = StatsUnitCalcMaxDurability(hItem);
			nDurability = StatsUnitGetValue(hItem, STATS_DURABILITY, 0);
			if (nMaxDurability && nDurability != nMaxDurability)
				fRepair = TRUE;
		}
		if (ITEMSTestQuantityMissing(hItem))
			fRepair = TRUE;
		if ((ITEMSTestHasCharges(hItem, &fFull) && !fFull) || fRepair)
		{
			nTotal += ITEMSCalcPrice(hUnit, hItem, nDifficulty, ptQuestRecord, nVendor, 3);
			if (pfnRepair)
				pfnRepair(pGame, hItem, hUnit);
		}
	}
	return nTotal;
}



static BOOL __fastcall ITEMSQualityCanStack(int nQuality)
{
	if (nQuality == 0)
		return FALSE;
	if (nQuality > 3 && nQuality <= 9)
		return FALSE;
	return TRUE;
}

BOOL __stdcall ITEMSTestCanStack(HUNIT hItem1, HUNIT hItem2)
{

	if (ITEMSUnitClass(hItem1) == ITEMSUnitClass(hItem2) && ITEMSDataGetModType(hItem1) == ITEMSDataGetModType(hItem2) && ITEMSDataGetUniqueOrSetRow(hItem1) == ITEMSDataGetUniqueOrSetRow(hItem2) && ITEMSGetTypeStackable(hItem1) && ITEMSTestEthereal(hItem1) == ITEMSTestEthereal(hItem2))
	{
		if (ITEMSQualityCanStack(ITEMSDataGetModType(hItem1)))
		{
			if (ITEMSQualityCanStack(ITEMSDataGetModType(hItem2)))
			{
				if (StatsUnitGetValue(hItem1, STATS_MINDAMAGE, 0) == StatsUnitGetValue(hItem2, STATS_MINDAMAGE, 0) && StatsUnitGetValue(hItem1, STATS_MAXDAMAGE, 0) == StatsUnitGetValue(hItem2, STATS_MAXDAMAGE, 0) && StatsUnitGetValue(hItem1, STATS_SECONDARY_MINDAMAGE, 0) == StatsUnitGetValue(hItem2, STATS_SECONDARY_MINDAMAGE, 0) && StatsUnitGetValue(hItem1, STATS_SECONDARY_MAXDAMAGE, 0) == StatsUnitGetValue(hItem2, STATS_SECONDARY_MAXDAMAGE, 0) && StatsUnitGetValue(hItem1, STATS_ITEM_THROW_MINDAMAGE, 0) == StatsUnitGetValue(hItem2, STATS_ITEM_THROW_MINDAMAGE, 0) && StatsUnitGetValue(hItem1, STATS_ITEM_THROW_MAXDAMAGE, 0) == StatsUnitGetValue(hItem2, STATS_ITEM_THROW_MAXDAMAGE, 0))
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
	if (hUnit != NULL)
	{
		if (StatsUnitGetValue(hUnit, STATS_QUANTITY, 0) > 0)
			return TRUE;
		if (StatsGetTotalValue(hUnit, STATS_ITEM_THROWABLE, 0))
		{
			StatsUnitSetValue(hUnit, STATS_QUANTITY, 0, 0);
			return TRUE;
		}

		if ((int)ITEMSGetTypeMaxStack(hUnit) <= 0)
			return TRUE;
	}
	return FALSE;
}


BOOL __stdcall ITEMSTestSetComplete(HUNIT hUnit, HUNIT hItem)
{
	return FALSE;
}



DWORD __stdcall ITEMSGetSetCompletionRecord(HUNIT hOwner, HUNIT hItem, DWORD fWithItem)
{
	DWORD dwItems;
	PTSETITEMSTXT ptSetMods;
	PTSETITEMSTXT ptEquipMods;
	PTINVENTORY ptInventory;
	PTINVLISTNODE ptNode;
	HUNIT hEquip;

	if (hOwner == NULL || hItem == NULL)
		return 0;
	if (ITEMSDataGetModType(hItem) != ITEMQUAL_SET)
		return 0;
	ptInventory = hOwner->ptInventory;
	if (ptInventory == NULL)
		return 0;
	ptSetMods = SetItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
	if (ptSetMods == NULL)
		return 0;
	if (SetsGetRec(ptSetMods->set) == NULL)
		return 0;
	dwItems = 0;
	for (ptNode = INVENTORYGetCategoryListHead(ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		if (INVENTORYNodeGetCategory(ptNode) != 3)
			continue;
		hEquip = INVENTORYNodeGetKeyA(ptNode);
		if (hEquip == NULL || ITEMSUnitType(hEquip) != UNIT_ITEM)
			continue;
		if (!fWithItem && hEquip == hItem)
			continue;
		if (ITEMSDataGetModType(hEquip) != ITEMQUAL_SET)
			continue;
		if (ITEMSDataTestFlags(hEquip, 16384))
			continue;
		if (ITEMSDataTestFlags(hEquip, ITEMFLAG_BROKEN))
			continue;
		ptEquipMods = SetItemsGetRec(ITEMSDataGetUniqueOrSetRow(hEquip));
		if (ptEquipMods != NULL && ptEquipMods->set == ptSetMods->set)
			dwItems |= 1 << ptEquipMods->nIndexInSet;
	}
	return dwItems;
}


PTSETITEMSTXT __stdcall ITEMSGetSetItemInfo(HUNIT hItem)
{
	if (ITEMSDataGetModType(hItem) != ITEMQUAL_SET)
		return NULL;
	return SetItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
}

BOOL __stdcall ITEMSTestEffectsActive(HUNIT hItem)
{
#line 5223
	if (hItem != NULL && !ITEMSDataTestFlags(hItem, ITEMFLAG_BROKEN)
		&& !ITEMSDataTestFlags(hItem, 16384))
		return TRUE;
	return FALSE;
}


BOOL __stdcall ITEMSTestCharmActive(HUNIT hItem, HUNIT hUnit)
{
	if (!ITEMSTestEffectsActive(hItem))
		return FALSE;
	if (!ITEMSIsA(hItem, ITEMTYPE_CHARM))
		return FALSE;
	if (ITEMSDataGetPage(hItem) != 0)
		return FALSE;
	return ITEMSTestFitsInventorySpace(hItem, hUnit, FALSE, NULL, NULL, NULL) != 0;
}

DWORD __stdcall ITEMSCountUnidentified(HUNIT hUnit)
{
	PTINVLISTNODE ptNode;
	HUNIT hItem;
	DWORD dwResult;
	int nCount;
	PTINVENTORY ptInventory;

	ptInventory = hUnit->ptInventory;
	nCount = 0;
	ptNode = INVENTORYGetCategoryListHead(ptInventory);
	while (ptNode)
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
#line 5181
		if (!ITEMSDataTestFlags(hItem, ITEMFLAG_IDENTIFIED))
		{
			dwResult = INVENTORYNodeGetCategory(ptNode);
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
		ptNode = INVENTORYNodeGetNext(ptNode);
	}
	return nCount;
}

DWORD __stdcall ITEMSScaleValueByPlayerClass(HUNIT hUnit, DWORD dwValue)
{
	DWORD dwRes = dwValue;

	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		switch (UnitGetClass(hUnit))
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
	else
		dwRes = dwValue * 2;
	return dwRes;
}

DWORD __stdcall ITEMSScaleValueByPlayerClassAlt(HUNIT hUnit, DWORD dwValue)
{
	DWORD dwResult = dwValue;

	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		switch (UnitGetClass(hUnit))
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

#line 5351
	D2ASSERT(hItem);
#line 5352
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = hItem->uTypeData.ptItemData;
#line 5354
	D2ASSERT(ptItemData);
	return ptItemData->wVersion;
}


void __stdcall ITEMSDataSetVersion(HUNIT hItem, WORD wVersion)
{
	PTITEMDATA ptItemData;

#line 5362
	D2ASSERT(hItem);
#line 5363
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = hItem->uTypeData.ptItemData;
#line 5365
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

#line 5376
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
#line 5377
	D2ASSERT(ITEMSIsA(hItem, ITEMTYPE_WEAPON_TYPE));
#line 5378
	D2ASSERT(hControlUnit);
	nLength = 0;
	nAnimSpeed = 0;
	nFirstFrame = 0;
	dwWClass = ITEMSGetTypeWClass(hItem);
	COMPOSITGetCofName(hControlUnit, ITEMSUnitClass(hControlUnit), 7, ITEMSUnitType(hControlUnit), hControlUnit->ptInventory, szCof, &dwWClass, 0, 0);
	if (!AnimTblsGetAnimInfo(szCof, &nLength, &nAnimSpeed, &nFirstFrame))
		return 45;
#line 5403
	D2ASSERT(nLength);

	nSpeed = StatsGetTotalValue(hItem, STATS_ITEM_FASTERATTACKRATE, 0) + 100;
	nSpeed += StatsUnitGetValue(hItem, STATS_ATTACKRATE, 0);
	nAnimSpeed = nSpeed * nAnimSpeed / 100;
	return (nLength << 8) / nAnimSpeed;
}


BOOL __stdcall ITEMSTestHasCharges(HUNIT hItem, BOOL *pfFull)
{
	STATENTRY atCharges[64];
	BOOL fHas;
	int nStats;
	int i;

	if (pfFull != NULL)
		*pfFull = TRUE;
	fHas = FALSE;
	nStats = StatsUnitGetStatEntries(hItem, STATS_CHARGEDSKILL_FIRST, atCharges, arrsize(atCharges));
	if (nStats > 0)
	{
		fHas = TRUE;
		if (pfFull != NULL)
		{
			for (i = 0; i < nStats; i++)
			{
				if ((atCharges[i].nValue & 255) < atCharges[i].nValue >> 8)
				{
					*pfFull = FALSE;
					break;
				}
			}
		}
	}
	return fHas;
}


DWORD __stdcall ITEMSTestEthereal(HUNIT hItem)
{
#line 5469
	return ITEMSDataTestFlags(hItem, ITEMFLAG_ETHEREAL);
}



#define ITEMPACK_TAG		19786
#define ITEMPACK_EAR_CODE	544366949



static const int sgcanSetBonusStates[] = { 165, 166, 167, 168, 169 };
extern const DWORD scdwTownScrollCode = 543388532;
extern const DWORD scdwIdScrollCode = 543388521;

BOOL __stdcall ITEMSUnpackBrief(BYTE *pbBuffer, int nSize, BOOL fSave, ITEMBRIEF *ptBrief)
{
	BITBUFFER tBuffer;
	int nSocketed;
	DWORD dwFlags;

	BitManipInitBuffer(&tBuffer, pbBuffer, nSize);
	if (fSave && BitManipReadSigned(&tBuffer, 16) != ITEMPACK_TAG)
		return FALSE;
	dwFlags = BitManipReadUnsigned(&tBuffer, 32);
	ptBrief->dwFlags = dwFlags;
	BitManipReadUnsigned(&tBuffer, 10);
	ptBrief->bMode = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
	if (ptBrief->bMode != 3 && ptBrief->bMode != 5)
	{
		ptBrief->bCategory = (BYTE)BitManipReadUnsigned(&tBuffer, 4);
		ptBrief->wX = (WORD)BitManipReadUnsigned(&tBuffer, 4);
		ptBrief->wY = (WORD)BitManipReadUnsigned(&tBuffer, 4);
		ptBrief->bPage = (BYTE)BitManipReadUnsigned(&tBuffer, 3) - 1;
	}
	else
	{
		ptBrief->wX = (WORD)BitManipReadUnsigned(&tBuffer, 16);
		ptBrief->wY = (WORD)BitManipReadUnsigned(&tBuffer, 16);
	}
	if (dwFlags & ITEMFLAG_EAR)
		ptBrief->nClassId = ItemTblsFindItemIndexByCode(ITEMPACK_EAR_CODE);
	else
		ptBrief->nClassId = ItemTblsFindItemIndexByCode(BitManipReadUnsigned(&tBuffer, 32));
	nSocketed = 0;
	if (!(dwFlags & 35651584))
		nSocketed = BitManipReadUnsigned(&tBuffer, 3);
	ptBrief->nSocketed = nSocketed;
	return TRUE;
}

static int __fastcall ITEMSUnpackShort(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, DWORD dwVersion);
static int __fastcall ITEMSUnpackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief, int *pnSocketed, DWORD dwVersion);



int __stdcall ITEMSUnpackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, int *pnSocketed, DWORD dwVersion, BOOL *pfError)
{
	BITBUFFER tBuffer;
	DWORD dwFlags;
	BOOL fBrief;
	int i;

	fBrief = FALSE;
	BitManipInitBuffer(&tBuffer, pbBuffer, nSize);
	if (fSave && BitManipReadSigned(&tBuffer, 16) != ITEMPACK_TAG)
	{
		*pfError = TRUE;
		return 0;
	}
	*pfError = FALSE;
	dwFlags = BitManipReadUnsigned(&tBuffer, 32);
	if (dwFlags & 33554432)
	{
		fBrief = TRUE;
		dwFlags &= ~33554432;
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
	if (dwFlags & ITEMFLAG_COMPACT)
	{
		i = ITEMSUnpackShort(hItem, &tBuffer, fSave, dwVersion);
		if (pnSocketed)
			*pnSocketed = 0;
		if (i <= 0)
			*pfError = TRUE;
	}
	else if (ITEMSUnpackFull(hItem, &tBuffer, fSave, fBrief, pnSocketed, dwVersion) <= 0)
		*pfError = TRUE;
	return BitManipGetBytesUsed(&tBuffer);
}



static DWORD ITEMSReadBits(BITBUFFER *ptBuffer, int nBits)
{
	return BitManipReadUnsigned(ptBuffer, nBits);
}

static int __fastcall ITEMSUnpackShort(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, DWORD dwVersion)
{
	PTITEMSTATCOSTTXT ptStatsDesc;
	PTITEMSTXT ptItemStats;
	PTSTATLIST ptList;
	DWORD dwMode;
	DWORD dwCode;
	DWORD dwLow, dwHigh;
	char *pszName;
	int nItemIndex;
	int nValue;

	ITEMSDataSetVersion(hItem, (WORD)ITEMSReadBits(ptBuffer, 10));
	dwMode = ITEMSReadBits(ptBuffer, 3);
	if (dwMode != ITEMMODE_ONGROUND && dwMode != ITEMMODE_DROPPING)
	{
		ITEMSSetCategory(hItem, (BYTE)ITEMSReadBits(ptBuffer, 4));
		UnitSetX(hItem, ITEMSReadBits(ptBuffer, 4));
		UnitSetY(hItem, ITEMSReadBits(ptBuffer, 4));
		ITEMSDataSetPage(hItem, (BYTE)ITEMSReadBits(ptBuffer, 3) - 1);
	}
	else
	{
		UnitSetX(hItem, ITEMSReadBits(ptBuffer, 16));
		UnitSetY(hItem, ITEMSReadBits(ptBuffer, 16));
	}
	UnitSetMode(hItem, dwMode);
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		ITEMSDataSetUniqueOrSetRow(hItem, ITEMSReadBits(ptBuffer, 3));
		ITEMSDataSetEarLevel(hItem, (BYTE)ITEMSReadBits(ptBuffer, 7));
		do
			*pszName = (char)ITEMSReadBits(ptBuffer, 7);
		while (*pszName++);
	}
	else
	{
		dwCode = ITEMSReadBits(ptBuffer, 32);
		hItem->dwClassId = ItemTblsFindItemIndexByCode(dwCode);
		if (ITEMSIsA(hItem, ITEMTYPE_GOLD))
		{
			if (ITEMSReadBits(ptBuffer, 1))
				StatsUnitSetValue(hItem, STATS_GOLD, ITEMSReadBits(ptBuffer, 32), 0);
			else
				StatsUnitSetValue(hItem, STATS_GOLD, ITEMSReadBits(ptBuffer, 12), 0);
		}
		if (ITEMSIsA(hItem, ITEMTYPE_SCROLL))
		{
			if (dwCode == scdwTownScrollCode)
				ITEMSDataSetMagicSuffixAt(hItem, 0, 0);
			else if (dwCode == scdwIdScrollCode)
				ITEMSDataSetMagicSuffixAt(hItem, 1, 0);
		}
	}
	if (dwVersion > 92)
	{
		ptItemStats = ItemTblsFindItemByCode(ITEMSGetTypeCode(hItem), &nItemIndex);
		if (ptItemStats == NULL)
			return -1;
		if (ptItemStats->quest && ptItemStats->questdiffcheck)
		{
			ptStatsDesc = ItemStatCostGetRec(STATS_QUESTITEMDIFFICULTY);
#line 5610
			D2ASSERT(ptStatsDesc);
			nValue = ITEMSReadBits(ptBuffer, ptStatsDesc->save_bits[0]) - ptStatsDesc->save_add[0];
			nValue <<= ptStatsDesc->valshift;
			ptList = StatsGetListWithStateOrFlag(hItem, 0, 64);
			if (ptList == NULL)
			{
				ptList = StatsAllocList(UnitReadPool(hItem), 64, 0, 4, UnitGetId(hItem));
				StatsUnitLinkList(hItem, ptList, TRUE);
			}
			StatsListSetValueB(ptList, STATS_QUESTITEMDIFFICULTY, nValue, 0);
		}
	}
	if (fSave && dwVersion > 86 && ITEMSReadBits(ptBuffer, 1))
	{
		dwLow = ITEMSReadBits(ptBuffer, 32);
		dwHigh = ITEMSReadBits(ptBuffer, 32);
		ITEMSDataSetRealmData(hItem, dwLow, dwHigh);
		if (dwVersion > 93)
			ITEMSReadBits(ptBuffer, 32);
	}
	hItem->dwInitSeed = 0;
	SeedSet(&hItem->tSeed, 0);
	ITEMSSetLevelId(hItem, 1);
	ITEMSDataSetModType(hItem, 2);
	return TRUE;
}



static void __fastcall ITEMSRaiseBaseStats(HUNIT hItem, int nStatId)
{
	PTITEMSTXT ptItemStats;
	int nItemIndex;
	int nValue;

	ptItemStats = ItemTblsFindItemByCode(ITEMSGetTypeCode(hItem), &nItemIndex);
	if (ptItemStats == NULL)
		return;
	switch (nStatId)
	{
	case STATS_ITEM_ARMOR_PERCENT:
	case STATS_ARMORCLASS:
		if (ITEMSIsA(hItem, ITEMTYPE_ARMOR) && ptItemStats->maxac != 0)
		{
			nValue = StatsUnitGetBaseValue(hItem, STATS_ARMORCLASS, 0) + 1;
			if (nValue <= ptItemStats->maxac)
				nValue = ptItemStats->maxac + 1;
			StatsUnitSetValue(hItem, STATS_ARMORCLASS, nValue, 0);
		}
		break;
	case STATS_ITEM_MAXDAMAGE_PERCENT:
	case STATS_MAXDAMAGE:
		if (ITEMSIsA(hItem, ITEMTYPE_WEAPON))
		{
			nValue = StatsUnitGetBaseValue(hItem, STATS_MAXDAMAGE, 0);
			if (ptItemStats->maxdam && nValue < ptItemStats->maxdam)
				StatsUnitSetValue(hItem, STATS_MAXDAMAGE, ptItemStats->maxdam, 0);
			nValue = StatsUnitGetBaseValue(hItem, STATS_SECONDARY_MAXDAMAGE, 0);
			if (ptItemStats->bTwoHandMaxDam && nValue < ptItemStats->bTwoHandMaxDam)
				StatsUnitSetValue(hItem, STATS_SECONDARY_MAXDAMAGE, ptItemStats->bTwoHandMaxDam, 0);
			nValue = StatsUnitGetBaseValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, 0);
			if (ITEMSGetTypeThrowable(hItem) && ptItemStats->maxmisdam && nValue < ptItemStats->maxmisdam)
				StatsUnitSetValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, ptItemStats->maxmisdam, 0);
		}
		break;
	case STATS_ITEM_MINDAMAGE_PERCENT:
	case STATS_MINDAMAGE:
		if (ITEMSIsA(hItem, ITEMTYPE_WEAPON))
		{
			nValue = StatsUnitGetBaseValue(hItem, STATS_MINDAMAGE, 0);
			if (ptItemStats->mindam && nValue < ptItemStats->mindam)
				StatsUnitSetValue(hItem, STATS_MINDAMAGE, ptItemStats->mindam, 0);
			nValue = StatsUnitGetBaseValue(hItem, STATS_SECONDARY_MINDAMAGE, 0);
			if (ptItemStats->bTwoHandMinDam && nValue < ptItemStats->bTwoHandMinDam)
				StatsUnitSetValue(hItem, STATS_SECONDARY_MINDAMAGE, ptItemStats->bTwoHandMinDam, 0);
			nValue = StatsUnitGetBaseValue(hItem, STATS_ITEM_THROW_MINDAMAGE, 0);
			if (ITEMSGetTypeThrowable(hItem) && ptItemStats->minmisdam && nValue < ptItemStats->minmisdam)
				StatsUnitSetValue(hItem, STATS_ITEM_THROW_MINDAMAGE, ptItemStats->minmisdam, 0);
		}
		break;
	}
}




static void __fastcall ITEMSReadStat(BITBUFFER *ptBuffer, PTSTATLIST ptList, PTITEMSTATCOSTTXT ptStatCost, int nStat, DWORD dwVersion, int nOld)
{
	int nParamBits;
	int nBits;
	int nAdd;
	int nLayer;
	DWORD dwPacked;

	nLayer = 0;
	nParamBits = ptStatCost->save_param_bits[nOld];
	nBits = ptStatCost->save_bits[nOld];
	nAdd = ptStatCost->save_add[nOld];
	switch (nStat)
	{
	case STATS_SECONDARY_MINDAMAGE:
		if (dwVersion <= 89)
			nBits = 5;
		break;
	case STATS_SECONDARY_MAXDAMAGE:
		if (dwVersion <= 89)
			nBits = 6;
		break;
	case STATS_HPREGEN:
		if (dwVersion <= 89)
		{
			nBits = 5;
			nAdd = 10;
		}
		break;
	case STATS_ITEM_GOLDBONUS:
		if (dwVersion <= 89)
		{
			nBits = 8;
			nAdd = 20;
		}
		break;
	case STATS_ITEM_MAGICBONUS:
		if (dwVersion <= 89)
		{
			nBits = 7;
			nAdd = 20;
		}
		break;
	case STATS_ITEM_FASTERATTACKRATE:
	case STATS_ITEM_FASTERMOVEVELOCITY:
	case STATS_ITEM_FASTERGETHITRATE:
	case STATS_ITEM_FASTERBLOCKRATE:
	case STATS_ITEM_FASTERCASTRATE:
		if (dwVersion <= 87)
			nBits = 6;
		break;
	case STATS_ITEM_LEVELREQ:
	case STATS_ITEM_LEVELREQPCT:
		if (dwVersion < 93)
			nStat = 93;
		break;
	case STATS_LASTBLOCKFRAME:
	case STATS_ITEM_NONCLASSSKILL:
		if (dwVersion < 93)
			nStat = 96;
		break;
	case STATS_STATE:
	case STATS_MONSTER_PLAYERCOUNT:
		if (dwVersion < 93)
			nStat = 99;
		break;
	case STATS_SKILL_POISON_OVERRIDE_LENGTH:
	case STATS_SKILL_BYPASS_UNDEAD:
		if (dwVersion < 93)
			nStat = 102;
		break;
	case STATS_SKILL_BYPASS_DEMONS:
	case STATS_SKILL_BYPASS_BEASTS:
		if (dwVersion < 93)
			nStat = 105;
		break;
	}
	if (nParamBits > 0)
		nLayer = ITEMSReadBits(ptBuffer, nParamBits);
	dwPacked = ITEMSReadBits(ptBuffer, nBits);
	StatsListSetValueB(ptList, nStat, (dwPacked - nAdd) << ptStatCost->valshift, nLayer);
}







static int __fastcall ITEMSUnpackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief, int *pnSocketed, DWORD dwVersion)
{
	PTITEMSTATCOSTTXT ptStatCost;
	PTITEMSTXT ptItemStats;
	PTSETSTXT ptSet;
	PTSETITEMSTXT ptSetItem;
	PTSTATLIST ptList;
	DWORD dwMode;
	DWORD dwCode;
	DWORD dwLow, dwHigh;
	DWORD dwLists;
	DWORD dwState, dwFlag;
	char *pszName;
	BOOL fError;
	BOOL fRuneWord;
	int nSocketed;
	int nClass;
	int nLevel;
	int nLists;
	int nValue;
	int nBits;
	int nOld;
	int nStat, nLast;
	int i;
	MAGICITEMMODSDATATBLDESC *ptAffixTbl;
	int nPrefixFirst;
	int nAutoFirst;
	WORD wAffix;

	fError = FALSE;
	ITEMSDataSetVersion(hItem, (WORD)ITEMSReadBits(ptBuffer, 10));
	dwMode = ITEMSReadBits(ptBuffer, 3);
	if (dwMode != ITEMMODE_ONGROUND && dwMode != ITEMMODE_DROPPING)
	{
		ITEMSSetCategory(hItem, (BYTE)ITEMSReadBits(ptBuffer, 4));
		UnitSetX(hItem, ITEMSReadBits(ptBuffer, 4));
		UnitSetY(hItem, ITEMSReadBits(ptBuffer, 4));
		ITEMSDataSetPage(hItem, (BYTE)ITEMSReadBits(ptBuffer, 3) - 1);
	}
	else
	{
		UnitSetX(hItem, ITEMSReadBits(ptBuffer, 16));
		UnitSetY(hItem, ITEMSReadBits(ptBuffer, 16));
	}
	UnitSetMode(hItem, dwMode);
	dwCode = ITEMSReadBits(ptBuffer, 32);
	nClass = ItemTblsFindItemIndexByCode(dwCode);
	if (nClass >= 0)
		hItem->dwClassId = nClass;
	if (fBrief)
	{
		ITEMSSetLevelId(hItem, 1);
		ITEMSDataSetModType(hItem, 1);
		return TRUE;
	}
	nSocketed = ITEMSReadBits(ptBuffer, 3);
	if (pnSocketed)
		*pnSocketed = nSocketed;
	if (fSave)
	{
		hItem->dwInitSeed = ITEMSReadBits(ptBuffer, 32);
		SeedSet(&hItem->tSeed, hItem->dwInitSeed);
	}
	nLevel = ITEMSReadBits(ptBuffer, 7);
	if (nLevel < 0)
		nLevel = 1;
	ITEMSSetLevelId(hItem, nLevel);
	ITEMSDataSetModType(hItem, ITEMSReadBits(ptBuffer, 4));
	if (ITEMSReadBits(ptBuffer, 1))
		ITEMSDataSetGfxIndex(hItem, (BYTE)ITEMSReadBits(ptBuffer, 3));

	ptAffixTbl = ItemTblsGetMagicAffixDesc();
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
	if (ITEMSReadBits(ptBuffer, 1))
	{
		wAffix = (WORD)ITEMSReadBits(ptBuffer, 11);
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
		ITEMSDataSetUniqueOrSetRow(hItem, ITEMSReadBits(ptBuffer, 3));
		break;
	case 2:
		if (ITEMSIsA(hItem, ITEMTYPE_CHARM))
		{
			if (fSave || (ITEMSDataGetFlags(hItem) & 16))
			{
				if (ITEMSReadBits(ptBuffer, 1))
				{
					wAffix = (WORD)ITEMSReadBits(ptBuffer, 11);
					if (wAffix > 0)
						wAffix += nPrefixFirst;
					ITEMSDataSetMagicPrefixAt(hItem, wAffix, 0);
				}
				else
					ITEMSDataSetMagicSuffixAt(hItem, (WORD)ITEMSReadBits(ptBuffer, 11), 0);
			}
		}
		if (ITEMSIsA(hItem, ITEMTYPE_BODYPART) && !ITEMSIsA(hItem, ITEMTYPE_EAR))
			ITEMSDataSetUniqueOrSetRow(hItem, ITEMSReadBits(ptBuffer, 10));
		if (ITEMSIsA(hItem, ITEMTYPE_SCROLL) || ITEMSIsA(hItem, ITEMTYPE_TOME))
			ITEMSDataSetMagicSuffixAt(hItem, (WORD)ITEMSReadBits(ptBuffer, 5), 0);
		break;
	case 3:
		ITEMSDataSetUniqueOrSetRow(hItem, ITEMSReadBits(ptBuffer, 3));
		break;
	case 6:
	case 8:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			ITEMSDataSetRarePrefix(hItem, (WORD)ITEMSReadBits(ptBuffer, 8));
			ITEMSDataSetRareSuffix(hItem, (WORD)ITEMSReadBits(ptBuffer, 8));
		}
		for (i = 0; i < 3; i++)
		{
			if (ITEMSReadBits(ptBuffer, 1))
			{
				wAffix = (WORD)ITEMSReadBits(ptBuffer, 11);
				if (dwVersion <= 89)
					wAffix++;
				if (wAffix > 0)
					wAffix += nPrefixFirst;
				ITEMSDataSetMagicPrefixAt(hItem, wAffix, i);
			}
			else
				ITEMSDataSetMagicPrefixAt(hItem, 0, i);
			if (ITEMSReadBits(ptBuffer, 1))
			{
				wAffix = (WORD)ITEMSReadBits(ptBuffer, 11);
				if (dwVersion <= 89)
					wAffix++;
				ITEMSDataSetMagicSuffixAt(hItem, wAffix, i);
			}
			else
				ITEMSDataSetMagicSuffixAt(hItem, 0, i);
		}
		break;
	case 9:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			ITEMSDataSetRarePrefix(hItem, (WORD)ITEMSReadBits(ptBuffer, 8));
			ITEMSDataSetRareSuffix(hItem, (WORD)ITEMSReadBits(ptBuffer, 8));
		}
		break;
	case 4:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			wAffix = (WORD)ITEMSReadBits(ptBuffer, 11);
			if (wAffix > 0)
				wAffix += nPrefixFirst;
			ITEMSDataSetMagicPrefixAt(hItem, wAffix, 0);
			ITEMSDataSetMagicSuffixAt(hItem, (WORD)ITEMSReadBits(ptBuffer, 11), 0);
		}
		break;
	case 7:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			nValue = ITEMSReadBits(ptBuffer, 12);
			if (nValue < 0)
				nValue = -1;
			if (nValue >= sgptDataTables->nNumUniqueItems)
				nValue = -1;
			ITEMSDataSetUniqueOrSetRow(hItem, nValue);
		}
		break;
	case 5:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			nValue = ITEMSReadBits(ptBuffer, 12);
			if (dwVersion <= 92)
			{

				ptSet = SetsGetRec(nValue);
				if (ptSet != NULL)
				{
					nValue = -1;
					for (i = 0; i < ptSet->nNumItems; i++)
					{
						if (ptSet->aptItems[i]->item == dwCode)
						{
							nValue = i;
							break;
						}
					}
					if (nValue < 0)
						fError = TRUE;
					else
						ITEMSDataSetUniqueOrSetRow(hItem, ptSet->aptItems[nValue]->nIndex);
				}
				else
					fError = TRUE;
			}
			else
			{
				ptSetItem = SetItemsGetRec(nValue);
				if (ptSetItem != NULL)
					ITEMSDataSetUniqueOrSetRow(hItem, ptSetItem->nIndex);
				else
					fError = TRUE;
			}
		}
		break;
	default:
		fError = TRUE;
		break;
	}
	fRuneWord = FALSE;
	if (ITEMSDataGetFlags(hItem) & 67108864)
	{
		fRuneWord = TRUE;
		ITEMSDataSetMagicPrefixAt(hItem, (WORD)ITEMSReadBits(ptBuffer, 16), 0);
	}
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		ITEMSDataSetUniqueOrSetRow(hItem, ITEMSReadBits(ptBuffer, 3));
		ITEMSDataSetEarLevel(hItem, (BYTE)ITEMSReadBits(ptBuffer, 7));
		do
			*pszName = (char)ITEMSReadBits(ptBuffer, 7);
		while (*pszName++);
	}
	else if (ITEMSDataGetFlags(hItem) & 16777216)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		do
			*pszName = (char)ITEMSReadBits(ptBuffer, 7);
		while (*pszName++);
	}
	if (fSave && dwVersion > 86 && ITEMSReadBits(ptBuffer, 1))
	{
		dwLow = ITEMSReadBits(ptBuffer, 32);
		dwHigh = ITEMSReadBits(ptBuffer, 32);
		if (dwVersion > 93)
			ITEMSReadBits(ptBuffer, 32);
		ITEMSDataSetRealmData(hItem, dwLow, dwHigh);
	}
	nOld = 0;
	if (dwVersion < 93)
		nOld = 1;
	if (ITEMSIsA(hItem, ITEMTYPE_ARMOR))
	{
		ptStatCost = ItemStatCostGetRec(STATS_ARMORCLASS);
		StatsUnitSetValue(hItem, STATS_ARMORCLASS, ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld], 0);
		ptItemStats = ItemTblsGetItemStats(ITEMSUnitClass(hItem));
#line 6287
		D2ASSERT(ptItemStats);
		StatsUnitSetValue(hItem, STATS_TOBLOCK, ptItemStats->block, 0);
		StatsUnitSetValue(hItem, STATS_VELOCITYPERCENT, -ptItemStats->speed, 0);
		ptStatCost = ItemStatCostGetRec(STATS_MAXDURABILITY);
		nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
		StatsUnitSetValue(hItem, STATS_MAXDURABILITY, nValue, 0);
		if (nValue)
		{
			ptStatCost = ItemStatCostGetRec(STATS_DURABILITY);
			nBits = ptStatCost->save_bits[nOld];
			if (dwVersion <= 95)
				nBits = 8;
			StatsUnitSetValue(hItem, STATS_DURABILITY, ITEMSReadBits(ptBuffer, nBits) - ptStatCost->save_add[nOld], 0);
		}
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_WEAPON))
	{
		ptItemStats = ItemTblsGetItemStats(ITEMSUnitClass(hItem));
#line 6310
		D2ASSERT(ptItemStats);
		StatsUnitSetValue(hItem, STATS_ATTACKRATE, -ptItemStats->speed, 0);
		if (ITEMSDataGetModType(hItem) == ITEMQUAL_LOW)
		{
			if (ptItemStats->maxdam)
			{
				nValue = ptItemStats->maxdam * 3 / 4;
				if (nValue < 2)
					nValue = 2;
				StatsUnitSetValue(hItem, STATS_MAXDAMAGE, nValue, 0);
			}
			if (ptItemStats->mindam)
			{
				nValue = ptItemStats->mindam * 3 / 4;
				if (nValue < 1)
					nValue = 1;
				StatsUnitSetValue(hItem, STATS_MINDAMAGE, nValue, 0);
			}
			if (ptItemStats->bTwoHandMaxDam)
			{
				nValue = ptItemStats->bTwoHandMaxDam * 3 / 4;
				if (nValue < 2)
					nValue = 2;
				StatsUnitSetValue(hItem, STATS_SECONDARY_MAXDAMAGE, nValue, 0);
			}
			if (ptItemStats->bTwoHandMinDam)
			{
				nValue = ptItemStats->bTwoHandMinDam * 3 / 4;
				if (nValue < 1)
					nValue = 1;
				StatsUnitSetValue(hItem, STATS_SECONDARY_MINDAMAGE, nValue, 0);
			}
			if (ptItemStats->maxmisdam)
			{
				nValue = ptItemStats->minmisdam * 3 / 4;
				if (nValue < 1)
					nValue = 1;
				StatsUnitSetValue(hItem, STATS_ITEM_THROW_MINDAMAGE, nValue, 0);
				nValue = ptItemStats->maxmisdam * 3 / 4;
				if (nValue < 2)
					nValue = 2;
				StatsUnitSetValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, nValue, 0);
			}
		}
		else
		{
			StatsUnitSetValue(hItem, STATS_MAXDAMAGE, ptItemStats->maxdam, 0);
			StatsUnitSetValue(hItem, STATS_MINDAMAGE, ptItemStats->mindam, 0);
			StatsUnitSetValue(hItem, STATS_SECONDARY_MAXDAMAGE, ptItemStats->bTwoHandMaxDam, 0);
			StatsUnitSetValue(hItem, STATS_SECONDARY_MINDAMAGE, ptItemStats->bTwoHandMinDam, 0);
			if (ptItemStats->maxmisdam)
			{
				StatsUnitSetValue(hItem, STATS_ITEM_THROW_MINDAMAGE, ptItemStats->minmisdam, 0);
				StatsUnitSetValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, ptItemStats->maxmisdam, 0);
			}
		}
		if (ITEMSTestEthereal(hItem))
		{
			StatsUnitSetValue(hItem, STATS_MINDAMAGE, StatsUnitGetBaseValue(hItem, STATS_MINDAMAGE, 0) * 3 / 2, 0);
			StatsUnitSetValue(hItem, STATS_MAXDAMAGE, StatsUnitGetBaseValue(hItem, STATS_MAXDAMAGE, 0) * 3 / 2, 0);
			StatsUnitSetValue(hItem, STATS_SECONDARY_MINDAMAGE, StatsUnitGetBaseValue(hItem, STATS_SECONDARY_MINDAMAGE, 0) * 3 / 2, 0);
			StatsUnitSetValue(hItem, STATS_SECONDARY_MAXDAMAGE, StatsUnitGetBaseValue(hItem, STATS_SECONDARY_MAXDAMAGE, 0) * 3 / 2, 0);
			StatsUnitSetValue(hItem, STATS_ITEM_THROW_MINDAMAGE, StatsUnitGetBaseValue(hItem, STATS_ITEM_THROW_MINDAMAGE, 0) * 3 / 2, 0);
			StatsUnitSetValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, StatsUnitGetBaseValue(hItem, STATS_ITEM_THROW_MAXDAMAGE, 0) * 3 / 2, 0);
		}
		ptStatCost = ItemStatCostGetRec(STATS_MAXDURABILITY);
		nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
		StatsUnitSetValue(hItem, STATS_MAXDURABILITY, nValue, 0);
		if (nValue)
		{
			ptStatCost = ItemStatCostGetRec(STATS_DURABILITY);
			nBits = ptStatCost->save_bits[nOld];
			if (dwVersion <= 95)
				nBits = 8;
			StatsUnitSetValue(hItem, STATS_DURABILITY, ITEMSReadBits(ptBuffer, nBits) - ptStatCost->save_add[nOld], 0);
		}
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_GOLD))
	{
		if (ITEMSReadBits(ptBuffer, 1))
			StatsUnitSetValue(hItem, STATS_GOLD, ITEMSReadBits(ptBuffer, 32), 0);
		else
			StatsUnitSetValue(hItem, STATS_GOLD, ITEMSReadBits(ptBuffer, 12), 0);
	}
	if (ITEMSGetTypeStackable(hItem))
	{
		if (dwVersion <= 80)
			StatsUnitSetValue(hItem, STATS_QUANTITY, ITEMSReadBits(ptBuffer, 8), 0);
		else
			StatsUnitSetValue(hItem, STATS_QUANTITY, ITEMSReadBits(ptBuffer, 9), 0);
	}
	if (ITEMSDataGetFlags(hItem) & 2048)
	{
		ptStatCost = ItemStatCostGetRec(STATS_ITEM_NUMSOCKETS);
		ITEMSSetGemSockets(hItem, ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]));
	}
	if (fSave || (ITEMSDataGetFlags(hItem) & 16))
	{
		nLists = 0;
		dwLists = 0;
		if (dwVersion > 84 && ITEMSDataGetModType(hItem) == ITEMQUAL_SET)
		{
			nLists = 5;
			dwLists = ITEMSReadBits(ptBuffer, 5);
		}
		if (fRuneWord)
			nLists++;
		for (i = -1; i < nLists; i++)
		{
			if (i < 0)
			{
				dwState = 0;
				dwFlag = 64;
			}
			else if (fRuneWord && i == nLists - 1)
			{
				dwState = 171;
				dwFlag = 64;
			}
			else if (dwLists & (1 << i))
			{
				dwState = sgcanSetBonusStates[i];
				dwFlag = 8256;
			}
			else
				continue;
			ptList = StatsGetListWithStateOrFlag(hItem, dwState, dwFlag);
			if (ptList == NULL)
			{
				ptList = StatsAllocList(UnitReadPool(hItem), dwFlag, 0, 4, UnitGetId(hItem));
				StatsUnitLinkList(hItem, ptList, TRUE);
				StatsSetListState(ptList, dwState);
			}
			nLast = -1;
			while (TRUE)
			{
				nStat = ITEMSReadBits(ptBuffer, 9);
				if (nStat == 511)
					break;
				if (nStat == STATS_STRENGTH && nLast == 0)
				{
					fError = TRUE;
					break;
				}
				nLast = nStat;
				if (nStat >= sgptDataTables->nNumStats || nStat < 0)
					break;
				ptStatCost = &sgptDataTables->ptItemStatCostTxt[nStat];
				if (ptStatCost == NULL)
					break;
				switch (nStat)
				{
				case STATS_STRENGTH:
				case STATS_DEXTERITY:
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, nStat, nValue, 0);
					break;
				case STATS_VITALITY:
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_VITALITY, nValue, 0);
					if (dwVersion <= 85)
					{
						ptStatCost = ItemStatCostGetRec(STATS_MAXHP);
						nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
						StatsListSetValueB(ptList, STATS_MAXHP, nValue << 8, 0);
					}
					break;
				case STATS_ENERGY:
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_ENERGY, nValue, 0);
					if (dwVersion <= 85)
					{
						ptStatCost = ItemStatCostGetRec(STATS_MAXMANA);
						nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
						StatsListSetValueB(ptList, STATS_MAXMANA, nValue, 0);
					}
					break;
				case STATS_ITEM_MAXDAMAGE_PERCENT:
					ITEMSRaiseBaseStats(hItem, STATS_ITEM_MAXDAMAGE_PERCENT);
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_ITEM_MAXDAMAGE_PERCENT, nValue, 0);
					ITEMSRaiseBaseStats(hItem, STATS_ITEM_MINDAMAGE_PERCENT);
					ptStatCost = ItemStatCostGetRec(STATS_ITEM_MINDAMAGE_PERCENT);
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_ITEM_MINDAMAGE_PERCENT, nValue, 0);
					break;
				case STATS_FIREMINDAM:
					nBits = ptStatCost->save_bits[nOld];
					if (dwVersion <= 81)
						nBits = 6;
					nValue = ITEMSReadBits(ptBuffer, nBits) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_FIREMINDAM, nValue, 0);
					ptStatCost = ItemStatCostGetRec(STATS_FIREMAXDAM);
					nBits = ptStatCost->save_bits[nOld];
					if (dwVersion <= 81)
						nBits = 7;
					nValue = ITEMSReadBits(ptBuffer, nBits) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_FIREMAXDAM, nValue, 0);
					break;
				case STATS_LIGHTMINDAM:
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_LIGHTMINDAM, nValue, 0);
					ptStatCost = ItemStatCostGetRec(STATS_LIGHTMAXDAM);
					nBits = ptStatCost->save_bits[nOld];
					if (dwVersion <= 81)
						nBits = 7;
					nValue = ITEMSReadBits(ptBuffer, nBits) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_LIGHTMAXDAM, nValue, 0);
					break;
				case STATS_MAGICMINDAM:
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_MAGICMINDAM, nValue, 0);
					ptStatCost = ItemStatCostGetRec(STATS_MAGICMAXDAM);
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_MAGICMAXDAM, nValue, 0);
					break;
				case STATS_COLDMINDAM:
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_COLDMINDAM, nValue, 0);
					ptStatCost = ItemStatCostGetRec(STATS_COLDMAXDAM);
					nBits = ptStatCost->save_bits[nOld];
					if (dwVersion <= 81)
						nBits = 7;
					nValue = ITEMSReadBits(ptBuffer, nBits) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_COLDMAXDAM, nValue, 0);
					ptStatCost = ItemStatCostGetRec(STATS_COLDLENGTH);
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_COLDLENGTH, nValue, 0);
					break;
				case STATS_POISONMINDAM:
					nBits = ptStatCost->save_bits[nOld];
					if (dwVersion <= 81)
						nBits = 7;
					nValue = ITEMSReadBits(ptBuffer, nBits) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_POISONMINDAM, nValue, 0);
					ptStatCost = ItemStatCostGetRec(STATS_POISONMAXDAM);
					nBits = ptStatCost->save_bits[nOld];
					if (dwVersion <= 81)
						nBits = 8;
					nValue = ITEMSReadBits(ptBuffer, nBits) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_POISONMAXDAM, nValue, 0);
					ptStatCost = ItemStatCostGetRec(STATS_POISONLENGTH);
					nValue = ITEMSReadBits(ptBuffer, ptStatCost->save_bits[nOld]) - ptStatCost->save_add[nOld];
					StatsListSetValueB(ptList, STATS_POISONLENGTH, nValue, 0);
					StatsListSetValueB(ptList, STATS_POISON_COUNT, 1, 0);
					break;
				case STATS_ITEM_FREEZE:
					if (dwVersion <= 89)
					{
						ITEMSReadBits(ptBuffer, 16);
						StatsListSetValueB(ptList, STATS_ITEM_FREEZE, 1, 0);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, STATS_ITEM_FREEZE, dwVersion, nOld);
					break;
				case STATS_ITEM_ADDCLASSSKILLS:
					if (dwVersion <= 92)
					{
						nValue = ITEMSReadBits(ptBuffer, 3);
						StatsListSetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, nValue, 0);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, STATS_ITEM_ADDCLASSSKILLS, dwVersion, nOld);
					break;
				case STATS_UNSENTPARAM1:
					if (dwVersion <= 92)
					{
						nValue = ITEMSReadBits(ptBuffer, 3);
						StatsListSetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, nValue, 3);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, STATS_UNSENTPARAM1, dwVersion, nOld);
					break;
				case STATS_ITEM_ADDEXPERIENCE:
					if (dwVersion <= 92)
					{
						nValue = ITEMSReadBits(ptBuffer, 3);
						StatsListSetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, nValue, 2);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, STATS_ITEM_ADDEXPERIENCE, dwVersion, nOld);
					break;
				case STATS_ITEM_HEALAFTERKILL:
					if (dwVersion <= 92)
					{
						nValue = ITEMSReadBits(ptBuffer, 3);
						StatsListSetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, nValue, 1);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, STATS_ITEM_HEALAFTERKILL, dwVersion, nOld);
					break;
				case STATS_ITEM_REDUCEDPRICES:
					if (dwVersion <= 92)
					{
						nValue = ITEMSReadBits(ptBuffer, 3);
						StatsListSetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, nValue, 4);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, STATS_ITEM_REDUCEDPRICES, dwVersion, nOld);
					break;
				case STATS_ATTACK_VS_MONTYPE:
					if (dwVersion <= 92)
					{
						nValue = ITEMSReadBits(ptBuffer, 3);
						StatsListSetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, nValue, 5);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, STATS_ATTACK_VS_MONTYPE, dwVersion, nOld);
					break;
				case STATS_DAMAGE_VS_MONTYPE:
					if (dwVersion <= 92)
					{
						nValue = ITEMSReadBits(ptBuffer, 3);
						StatsListSetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, nValue, 6);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, STATS_DAMAGE_VS_MONTYPE, dwVersion, nOld);
					break;
				case STATS_ITEM_ADDSKILL_TAB:
				case 189:
				case 190:
				case 191:
				case 192:
				case 193:
					if (dwVersion <= 92)
					{
						int nTabClass, nTab, nLevel;

						nValue = ITEMSReadBits(ptBuffer, 10);
						ITEMSDecodeSkillTab(nValue, &nTabClass, &nTab, &nLevel);
						if (nLevel > 7)
							nLevel = 7;
						StatsListSetValueA(ptList, STATS_ITEM_ADDSKILL_TAB, nLevel, nTab + nTabClass * 8);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, nStat, dwVersion, nOld);
					break;
				case STATS_ITEM_ELEMSKILL:
					if (dwVersion <= 92)
					{
						nValue = ITEMSReadBits(ptBuffer, 4);
						StatsListSetValueA(ptList, STATS_ITEM_ELEMSKILL, nValue, 1);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, STATS_ITEM_ELEMSKILL, dwVersion, nOld);
					break;
				case STATS_ITEM_SINGLESKILL:
				case STATS_ITEM_RESTINPEACE:
				case STATS_CURSE_RESISTANCE:
				case STATS_FADE:
				case STATS_ARMOR_OVERRIDE_PERCENT:
				case 183:
				case 184:
				case 185:
				case 186:
				case 187:
					if (dwVersion <= 92)
					{
						PTITEMSTATCOSTTXT ptSkillCost;
						DWORD dwSkill;
						int nLevel;
						int nMax;

						nValue = ITEMSReadBits(ptBuffer, 14);
						LoggingUnpackDword(nValue, &dwSkill, &nLevel);
						nMax = 7;
						ptSkillCost = ItemStatCostGetRec(STATS_ITEM_SINGLESKILL);
						if (ptSkillCost != NULL)
							nMax = (1 << ptSkillCost->save_bits[0]) - 1;
						if (nLevel > 0 && nLevel <= nMax && ITEMSTestSkillHasDesc(dwSkill))
							StatsListSetValueA(ptList, STATS_ITEM_SINGLESKILL, nLevel, dwSkill);
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, nStat, dwVersion, nOld);
					break;
				case STATS_ITEM_SKILLONATTACK:
				case STATS_ITEM_SKILLONKILL:
				case STATS_ITEM_SKILLONDEATH:
					if (dwVersion <= 92)
					{
						int nSkill, nLevel, nChance;

						nValue = ITEMSReadBits(ptBuffer, 21);
						ITEMSUnpackCastSkill(nValue, &nSkill, &nLevel, &nChance);
						StatsListSetValueA(ptList, STATS_ITEM_SKILLONATTACK, nChance, (nSkill << 6) + (nLevel & 63));
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, nStat, dwVersion, nOld);
					break;
				case STATS_ITEM_SKILLONHIT:
				case STATS_ITEM_SKILLONLEVELUP:
				case 200:
					if (dwVersion <= 92)
					{
						int nSkill, nLevel, nChance;

						nValue = ITEMSReadBits(ptBuffer, 21);
						ITEMSUnpackCastSkill(nValue, &nSkill, &nLevel, &nChance);
						StatsListSetValueA(ptList, STATS_ITEM_SKILLONHIT, nChance, (nSkill << 6) + (nLevel & 63));
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, nStat, dwVersion, nOld);
					break;
				case STATS_ITEM_SKILLONGETHIT:
				case 202:
				case 203:
					if (dwVersion <= 92)
					{
						int nSkill, nLevel, nChance;

						nValue = ITEMSReadBits(ptBuffer, 21);
						ITEMSUnpackCastSkill(nValue, &nSkill, &nLevel, &nChance);
						StatsListSetValueA(ptList, STATS_ITEM_SKILLONGETHIT, nChance, (nSkill << 6) + (nLevel & 63));
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, nStat, dwVersion, nOld);
					break;
				case STATS_CHARGEDSKILL_FIRST:
				case 205:
				case 206:
				case 207:
				case 208:
				case 209:
				case 210:
				case 211:
				case 212:
				case STATS_CHARGEDSKILL_LAST:
					if (dwVersion <= 92)
					{
						int nSkill, nLevel, nCharges, nMaxCharges;

						nValue = dwVersion <= 73 ? ITEMSReadBits(ptBuffer, 29) : ITEMSReadBits(ptBuffer, 30);
						ITEMSUnpackCharges(nValue, &nSkill, &nLevel, &nCharges, &nMaxCharges);
						StatsListSetValueA(ptList, STATS_CHARGEDSKILL_FIRST, (nCharges & 255) + (nMaxCharges << 8), (nLevel & (WORD)sgptDataTables->nStuffMask) + (nSkill << sgptDataTables->nStuffBits));
					}
					else
						ITEMSReadStat(ptBuffer, ptList, ptStatCost, nStat, dwVersion, nOld);
					break;
				default:
					ITEMSReadStat(ptBuffer, ptList, ptStatCost, nStat, dwVersion, nOld);
					break;
				}
			}
			if (dwVersion <= 92)
			{

				nValue = StatsListGetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, 0);
				if (nValue > 0 && nValue == (int)StatsListGetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, 1) && nValue == (int)StatsListGetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, 2) && nValue == (int)StatsListGetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, 3) && nValue == (int)StatsListGetValueA(ptList, STATS_ITEM_ADDCLASSSKILLS, 4))
				{
					for (nClass = 0; nClass < 7; nClass++)
						StatsListSetValueB(ptList, STATS_ITEM_ADDCLASSSKILLS, 0, nClass);
					StatsListSetValueB(ptList, STATS_ITEM_ALLSKILLS, nValue, 0);
				}
			}
		}
	}
	return fError ? -1 : 1;
}

static void __fastcall ITEMSPackItemBits(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fSocketed, BOOL fBrief);


int __stdcall ITEMSPackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, BOOL fSocketed, BOOL fBrief)
{
	BITBUFFER tBuffer;

	BitManipInitBuffer(&tBuffer, pbBuffer, nSize);
	ITEMSPackItemBits(hItem, &tBuffer, fSave, fSocketed, fBrief);
	if (tBuffer.fOverflow)
		return 0;
	return BitManipGetBytesUsed(&tBuffer);
}

static void __fastcall ITEMSWriteBits(BITBUFFER *ptBuffer, DWORD nValue, int nBits);


static int ITEMSClamp(int nValue, int nMin, int nMax)
{
	nValue = ITEMSMin(ITEMSMax(nValue, nMin), nMax);
	return nValue;
}

static void __fastcall ITEMSPackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief);


static void ITEMSPackShort(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave)
{
	int nMode;
	int nCategory;
	int nPage;
	int nVersion;
	int nX, nY;
	DWORD dwLow, dwHigh;
	DWORD dwCode;
	PTITEMSTXT ptItemStats;
	PTITEMSTATCOSTTXT ptStatsDesc;
	int nValue;
	char *pszName;
	int nGold;
	int nStat;
	DWORD dwFlags;

	ptItemStats = ItemTblsGetItemStats(ITEMSUnitClass(hItem));
#line 7123
	D2ASSERT(ptItemStats);
	nVersion = ITEMSDataGetVersion(hItem);
	ITEMSWriteBits(ptBuffer, nVersion, 10);
	nMode = ITEMSUnitMode(hItem);
	ITEMSWriteBits(ptBuffer, nMode, 3);
	if (ITEMSUnitMode(hItem) != ITEMMODE_ONGROUND && ITEMSUnitMode(hItem) != ITEMMODE_DROPPING)
	{
		nCategory = ITEMSGetCategory(hItem);
		ITEMSWriteBits(ptBuffer, nCategory, 4);
		nX = UnitReadX(hItem);
		nX = ITEMSClamp(nX, 0, 15);
		ITEMSWriteBits(ptBuffer, nX, 4);
		nY = UnitReadY(hItem);
		nY = ITEMSClamp(nY, 0, 15);
		ITEMSWriteBits(ptBuffer, nY, 4);
		nPage = ITEMSDataGetPage(hItem);
		ITEMSWriteBits(ptBuffer, (char)(nPage + 1), 3);
	}
	else
	{
		ITEMSWriteBits(ptBuffer, UnitReadX(hItem), 16);
		ITEMSWriteBits(ptBuffer, UnitReadY(hItem), 16);
	}
	dwFlags = ITEMSDataGetFlags(hItem);
	if (dwFlags & ITEMFLAG_EAR)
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
		if (ITEMSIsA(hItem, ITEMTYPE_GOLD))
		{
			nGold = StatsUnitGetValue(hItem, STATS_GOLD, 0);
			ITEMSWriteBits(ptBuffer, nGold >= 4096, 1);
			ITEMSWriteBits(ptBuffer, nGold, nGold >= 4096 ? 32 : 12);
		}
	}
	if (ptItemStats->quest != 0 && ptItemStats->questdiffcheck != 0)
	{
		nStat = 356;
		ptStatsDesc = nStat >= 0 && nStat < sgptDataTables->nNumStats ? sgptDataTables->ptItemStatCostTxt + nStat : NULL;
#line 7169
		D2ASSERT(ptStatsDesc);
		nValue = (StatsUnitGetValue(hItem, STATS_QUESTITEMDIFFICULTY, 0) >> ptStatsDesc->valshift) + ptStatsDesc->save_add[0];
		ITEMSWriteBits(ptBuffer, nValue, ptStatsDesc->save_bits[0]);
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
			ITEMSWriteBits(ptBuffer, 0, 32);
		}
		else
			ITEMSWriteBits(ptBuffer, 0, 1);
	}
}

static void __fastcall ITEMSPackItemBits(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fSocketed, BOOL fBrief)
{
	PTITEMSTXT ptItemStats;
	DWORD dwFlags;
	PTINVLISTNODE ptNode;
	HUNIT hSocketed;

	dwFlags = ITEMSDataGetFlags(hItem);
	dwFlags &= ~524288;
	dwFlags |= 8388608;
	ptItemStats = ItemTblsGetItemStats(ITEMSUnitClass(hItem));
#line 4803
	D2ASSERT(ptItemStats);
	if (ptItemStats->compactsave)
		dwFlags |= 2097152;
	if (fBrief)
	{
		dwFlags &= ~4194304;
		dwFlags |= 33554432;
	}
	if (fSave)
		BitManipWrite(ptBuffer, ITEMPACK_TAG, 16);
	else if (!(dwFlags & ITEMFLAG_IDENTIFIED))
		dwFlags &= ~2048;
	BitManipWrite(ptBuffer, dwFlags, 32);
	if (dwFlags & ITEMFLAG_COMPACT)
		ITEMSPackShort(hItem, ptBuffer, fSave);
	else
		ITEMSPackFull(hItem, ptBuffer, fSave, fBrief);
	if (!fBrief && fSocketed && hItem->ptInventory)
	{
		for (ptNode = INVENTORYGetCategoryListHead(hItem->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			hSocketed = INVENTORYNodeGetKeyA(ptNode);
			BitBufferByteAlign(ptBuffer);
			ITEMSPackItemBits(hSocketed, ptBuffer, fSave, fSocketed, FALSE);
		}
	}
	BitManipGetBytesUsed(ptBuffer);
}


static void __fastcall ITEMSWriteBits(BITBUFFER *ptBuffer, DWORD nValue, int nBits)
{

	if (nBits != 32)
		nValue = ITEMSClamp(nValue, 0, (1 << nBits) - 1);
	BitManipWrite(ptBuffer, nValue, nBits);
}


static __inline int ITEMSCountSocketed(HUNIT hItem)
{
	PTINVLISTNODE ptNode;
	int nSocketed;

	nSocketed = 0;
	if (ITEMSGetTypeHasInv(hItem) && hItem->ptInventory)
	{
		for (ptNode = INVENTORYGetCategoryListHead(hItem->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
			nSocketed++;
	}
	return nSocketed;
}

static void __fastcall ITEMSPackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief)
{
	int anDone[ITEMPACK_STATS];
	STATENTRY atStats[ITEMPACK_STATS];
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
	WORD wLayer;
	int nStat;
	int nValue;
	int nGold;
	int nRow;
	int i, j;
	int nListIndex;
	MAGICITEMMODSDATATBLDESC *ptAffixTbl;
	int nPrefixFirst;
	int nAutoFirst;
	WORD wAffix;

	fBadModType = FALSE;
	ITEMSWriteBits(ptBuffer, ITEMSDataGetVersion(hItem), 10);
	ITEMSWriteBits(ptBuffer, hItem->dwMode, 3);
	if (UnitGetMode(hItem) != ITEMMODE_ONGROUND && hItem->dwMode != ITEMMODE_DROPPING)
	{
		ITEMSWriteBits(ptBuffer, ITEMSGetCategory(hItem), 4);
		ITEMSWriteBits(ptBuffer, ITEMSClamp(UnitReadX(hItem), 0, 15), 4);
		ITEMSWriteBits(ptBuffer, ITEMSClamp(UnitReadY(hItem), 0, 15), 4);
		ITEMSWriteBits(ptBuffer, (char)(ITEMSDataGetPage(hItem) + 1), 3);
	}
	else
	{
		ITEMSWriteBits(ptBuffer, UnitReadX(hItem), 16);
		ITEMSWriteBits(ptBuffer, UnitReadY(hItem), 16);
	}


	if (fBrief)
	{
		BitManipWrite(ptBuffer, ITEMSGetNormalCode(hItem), 32);
		return;
	}
	BitManipWrite(ptBuffer, ITEMSGetTypeCode(hItem), 32);
	ITEMSWriteBits(ptBuffer, ITEMSCountSocketed(hItem), 3);
	if (fSave)
		BitManipWrite(ptBuffer, hItem->dwInitSeed, 32);
	ITEMSWriteBits(ptBuffer, ITEMSMin(ITEMSGetLevelId(hItem), 99), 7);
	ITEMSWriteBits(ptBuffer, ITEMSDataGetModType(hItem), 4);
	ITEMSWriteBits(ptBuffer, ITEMSGetVarInvGfx(hItem) != 0, 1);
	if (ITEMSGetVarInvGfx(hItem))
		ITEMSWriteBits(ptBuffer, ITEMSDataGetGfxIndex(hItem), 3);

	ptAffixTbl = ItemTblsGetMagicAffixDesc();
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
	case 9:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			ITEMSWriteBits(ptBuffer, ITEMSDataGetRarePrefix(hItem), 8);
			ITEMSWriteBits(ptBuffer, ITEMSDataGetRareSuffix(hItem), 8);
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
		if (ITEMSDataGetModType(hItem) != ITEMQUAL_NORMAL)
		{
			ITEMSDataSetModType(hItem, 2);
			fBadModType = TRUE;
		}
		if (ITEMSIsA(hItem, ITEMTYPE_CHARM))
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
		if (ITEMSIsA(hItem, ITEMTYPE_BODYPART) && !ITEMSIsA(hItem, ITEMTYPE_EAR))
		{
			nRow = ITEMSDataGetUniqueOrSetRow(hItem);
			ITEMSWriteBits(ptBuffer, nRow, 10);
		}
		if (ITEMSIsA(hItem, ITEMTYPE_SCROLL) || ITEMSIsA(hItem, ITEMTYPE_TOME))
			ITEMSWriteBits(ptBuffer, ITEMSDataGetMagicSuffixAt(hItem, 0), 5);
		break;
	}
	if (ITEMSDataGetFlags(hItem) & 67108864)
	{
		ptRuneWord = ITEMSGetRuneWord(hItem);
		wAffix = ptRuneWord ? ptRuneWord->wNameString : 65535;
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
			ITEMSWriteBits(ptBuffer, 0, 32);
		}
		else
			ITEMSWriteBits(ptBuffer, 0, 1);
	}
	if (ITEMSIsA(hItem, ITEMTYPE_ARMOR))
	{
		ptStatCost = ItemStatCostGetRec(STATS_ARMORCLASS);
		ITEMSWriteBits(ptBuffer, StatsUnitGetBaseValue(hItem, STATS_ARMORCLASS, 0) + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
		ptStatCost = ItemStatCostGetRec(STATS_MAXDURABILITY);
		nValue = StatsUnitGetBaseValue(hItem, STATS_MAXDURABILITY, 0);
		ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
		if (nValue)
		{
			ptStatCost = ItemStatCostGetRec(STATS_DURABILITY);
			ITEMSWriteBits(ptBuffer, StatsUnitGetValue(hItem, STATS_DURABILITY, 0) + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
		}
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_WEAPON))
	{
		ptStatCost = ItemStatCostGetRec(STATS_MAXDURABILITY);
		nValue = StatsUnitGetBaseValue(hItem, STATS_MAXDURABILITY, 0);
		ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
		if (nValue)
		{
			ptStatCost = ItemStatCostGetRec(STATS_DURABILITY);
			ITEMSWriteBits(ptBuffer, StatsUnitGetValue(hItem, STATS_DURABILITY, 0) + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
		}
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_GOLD))
	{
		nGold = StatsUnitGetValue(hItem, STATS_GOLD, 0);
		ITEMSWriteBits(ptBuffer, nGold >= 4096, 1);
		ITEMSWriteBits(ptBuffer, nGold, nGold >= 4096 ? 32 : 12);
	}
	if (ITEMSGetTypeStackable(hItem))
		ITEMSWriteBits(ptBuffer, StatsUnitGetValue(hItem, STATS_QUANTITY, 0), 9);
	if (ITEMSDataGetFlags(hItem) & 2048)
	{
		ptStatCost = ItemStatCostGetRec(STATS_ITEM_NUMSOCKETS);
		ITEMSWriteBits(ptBuffer, StatsUnitGetBaseValue(hItem, STATS_ITEM_NUMSOCKETS, 0), ptStatCost->save_bits[0]);
	}
	if (fSave || (ITEMSDataGetFlags(hItem) & 16))
	{
		nLists = 0;
		if (ITEMSDataGetModType(hItem) == ITEMQUAL_SET)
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
#line 7500
		if (ITEMSDataTestFlags(hItem, ITEMFLAG_RUNEWORD))
		{
			fRuneWord = TRUE;
			nLists++;
		}
		for (nListIndex = -1; nListIndex < nLists; nListIndex++)
		{
			if (nListIndex < 0)
				ptList = StatsGetListWithStateAndFlag(hItem, 0, 64);
			else if (fRuneWord && nListIndex == nLists - 1)
				ptList = StatsGetListWithStateOrFlag(hItem, 171, 64);
			else
			{
				ptList = StatsGetListWithStateAndFlag(hItem, sgcanSetBonusStates[nListIndex], 8256);
				if (ptList == NULL)
					ptList = StatsGetListWithStateAndFlag(hItem, sgcanSetBonusStates[nListIndex], 64);
			}
			if (ptList != NULL && !fBadModType)
			{
				memset(anDone, 0, sizeof(anDone));
				nStats = StatsListGetEntries(ptList, atStats, ITEMPACK_STATS);
				for (j = 0; j < nStats; j++)
				{
					nStat = atStats[j].wStatId;
					wLayer = atStats[j].wLayer;
					ptStatCost = ItemStatCostGetRec(nStat);
					if (!ptStatCost->save_bits[0])
						continue;
					nValue = atStats[j].nValue >> ptStatCost->valshift;
					if (nValue != 0 && nValue - anDone[nStat] != 0)
					{
						ITEMSWriteBits(ptBuffer, nStat, 9);
						switch (nStat)
						{
						case STATS_ITEM_MAXDAMAGE_PERCENT:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							ptStatCost = ItemStatCostGetRec(STATS_ITEM_MINDAMAGE_PERCENT);
							anDone[18] = StatsListGetValueA(ptList, STATS_ITEM_MINDAMAGE_PERCENT, 0);
							ITEMSWriteBits(ptBuffer, anDone[18] + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							break;
						case STATS_FIREMINDAM:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							ptStatCost = ItemStatCostGetRec(STATS_FIREMAXDAM);
							anDone[49] = StatsListGetValueA(ptList, STATS_FIREMAXDAM, 0);
							ITEMSWriteBits(ptBuffer, anDone[49] + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							break;
						case STATS_LIGHTMINDAM:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							ptStatCost = ItemStatCostGetRec(STATS_LIGHTMAXDAM);
							anDone[51] = StatsListGetValueA(ptList, STATS_LIGHTMAXDAM, 0);
							ITEMSWriteBits(ptBuffer, anDone[51] + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							break;
						case STATS_MAGICMINDAM:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							ptStatCost = ItemStatCostGetRec(STATS_MAGICMAXDAM);
							anDone[53] = StatsListGetValueA(ptList, STATS_MAGICMAXDAM, 0);
							ITEMSWriteBits(ptBuffer, anDone[53] + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							break;
						case STATS_COLDMINDAM:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							ptStatCost = ItemStatCostGetRec(STATS_COLDMAXDAM);
							anDone[55] = StatsListGetValueA(ptList, STATS_COLDMAXDAM, 0);
							ITEMSWriteBits(ptBuffer, anDone[55] + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							ptStatCost = ItemStatCostGetRec(STATS_COLDLENGTH);
							anDone[56] = StatsListGetValueA(ptList, STATS_COLDLENGTH, 0);
							ITEMSWriteBits(ptBuffer, anDone[56] + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							break;
						case STATS_POISONMINDAM:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							ptStatCost = ItemStatCostGetRec(STATS_POISONMAXDAM);
							anDone[58] = StatsListGetValueA(ptList, STATS_POISONMAXDAM, 0);
							ITEMSWriteBits(ptBuffer, anDone[58] + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							ptStatCost = ItemStatCostGetRec(STATS_POISONLENGTH);
							anDone[59] = StatsListGetValueA(ptList, STATS_POISONLENGTH, 0);
							ITEMSWriteBits(ptBuffer, anDone[59] + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							break;
						case STATS_POISON_COUNT:
							break;
						default:
							if (ptStatCost->save_param_bits[0] > 0)
								ITEMSWriteBits(ptBuffer, wLayer, ptStatCost->save_param_bits[0]);
							if (ptStatCost->save_bits[0] > 0)
								ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add[0], ptStatCost->save_bits[0]);
							break;
						}
					}
				}
			}
			if (nListIndex < 0 || ptList != NULL || fRuneWord)
				ITEMSWriteBits(ptBuffer, 511, 9);
		}
	}
}


int __stdcall ITEMSGetIndexInSet(HUNIT hItem)
{
	PTSETITEMSTXT ptMods;

	if (ITEMSDataGetModType(hItem) == ITEMQUAL_SET)
	{
		ptMods = SetItemsGetRec(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptMods != NULL)
			return ptMods->nIndexInSet;
	}
	return -1;
}
