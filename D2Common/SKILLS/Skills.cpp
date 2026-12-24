/* The statement logic of all functions that 1.10 changed follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\SKILLS\\Skills.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "../MinMax.h"
#include "../UNITS/UnitsLocal.h"
#include "../DUNGEON/FindRoomLocal.h"
#include "SkillsLocal.h"
#include <string.h>
#include <stddef.h>	/* FIT: only NULL; the number of names (SkillsTestUsable) */

struct SKILLFORMULA
{
	HUNIT hUnit;
	int nSkill;
	int nLevel;
};

static PTSKILL __fastcall SkillsSearchNode(HUNIT hUnit, int nSkillId);
static void __fastcall SkillsRemoveSkill(HUNIT hUnit, DWORD nSkillId, BOOL fDecrement, const char *pszFile, int nLine);
static int __fastcall SkillsGetLevelBonus(HUNIT hUnit, PTSKILL ptSkill);

static __inline PTSKILLSTXT SkillsNodeRec(PTSKILL ptSkill)
{
	return ptSkill->ptType;
}

static __inline int SkillsReadNodeId(PTSKILL ptSkill)
{
	if (ptSkill == NULL)
		return 0;
	return ptSkill->ptType->skill;
}

__inline PTSKILL __fastcall SkillsFindNode(HUNIT hUnit, int nSkillId, int nItemId)
{
	PTSKILLHEAD ptInfo;
	PTSKILL ptNode;

	ptInfo = hUnit->field_c8;
	if (ptInfo == NULL)
		return NULL;
	ptNode = ptInfo->ptFirst;
	if (ptNode == NULL)
		return NULL;
	for (; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->ptType->skill == nSkillId && ptNode->nItemId == nItemId)
			return ptNode;
	}
	return NULL;
}

__inline PTSKILL __fastcall SkillsFindNodeAnyItem(HUNIT hUnit, int nSkillId)
{
	return SkillsSearchNode(hUnit, nSkillId);
}

static __inline int SkillsReadLevel(HUNIT hUnit, PTSKILL ptSkill, BOOL fBonus)
{
	int nLevel;
	int nMax;

	if (hUnit == NULL || ptSkill == NULL)
		return 0;
	nLevel = ptSkill->dwSkillLevel;
	if (fBonus && ptSkill->nItemId == -1)
		nLevel += SkillsGetLevelBonus(hUnit, ptSkill);
	nMax = DataTblsGetMaxLevel(0);
	nLevel = D2CommonMin(D2CommonMax(nLevel, 0), nMax);
	return nLevel;
}

static __inline PTSKILLDESCTXT SkillDescGetRec(int nDesc)
{
	return nDesc >= 0 && nDesc < sgptDataTables->nNumSkillDescs ? sgptDataTables->ptSkillDescTxt + nDesc : NULL;
}

static __inline PTSKILLDESCTXT SkillsGetDescRec(int nSkill)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return NULL;
	return SkillDescGetRec(ptRec->skilldesc);
}

static __inline int SkillsGetMaxLevel(int nSkill)
{
	int nMax;

	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return 20;
	nMax = sgptDataTables->ptSkillsTxt[nSkill].maxlvl;
	if (nMax <= 0)
		return 20;
	return nMax;
}

__inline short __fastcall SkillsGetPassiveSkill(int nIndex)
{
	if (nIndex >= 0 && nIndex < sgptDataTables->nNumPassiveSkills)
		return sgptDataTables->pnPassiveSkills[nIndex];
	return -1;
}

DWORD __fastcall RandomNothingZero(void)
{
	return 0;
}

void __stdcall SkillsNothing(DWORD dwUnused1)
{
}

DWORD __stdcall SkillsLookupKeyAFromKeyB(DWORD nSkillId)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 0;
	if (ptRec->passivestate <= 0)
		return 0;
	return ptRec->passivestate;
}

static int __fastcall SkillsFormulaMin(int nA, int nB, int nUnused, void *pUser);
static int __fastcall SkillsFormulaMax(int nA, int nB, int nUnused, void *pUser);
static int __fastcall SkillsFormulaRandom(int nLow, int nHigh, int nUnused, void *pUser);
static int __fastcall SkillsFormulaSkillLevelValue(int nSkill, int nValue, int nUnused, void *pUser);
static int __fastcall SkillsFormulaMissile(int nMissile, int nValue, int nUnused, void *pUser);
static int __fastcall SkillsFormulaStat(int nStat, int nKind, int nUnused, void *pUser);
static int __fastcall SkillsFormulaSkill(int nSkill, int nLevelValue, int nValue, void *pUser);

static FORMULAFUNCTION satFormulaFunctions[7] =
{
	{ SkillsFormulaMin, 2 },
	{ SkillsFormulaMax, 2 },
	{ SkillsFormulaRandom, 2 },
	{ SkillsFormulaSkillLevelValue, 2 },
	{ SkillsFormulaMissile, 2 },
	{ SkillsFormulaStat, 2 },
	{ SkillsFormulaSkill, 3 },
};
static int sgnFormulaFunctions = 7;

static __inline int SkillsReadParam(int nSkill, int nParam)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	return ptRec->Param[nParam];
}

static __inline int SkillsReadLevelParam(int nSkill, int nLevel, int nParam)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	return ptRec->Param[nParam] + (nLevel - 1) * ptRec->Param[nParam + 1];
}

int __stdcall SkillsCalcFormulaValue(HUNIT hUnit, BYTE bValue, int nSkill, int nLevel)
{
	PTSKILLSTXT ptRec;
	PTSKILLDESCTXT ptDesc;
	PTMISSILESTXT ptMissile;
	PTSKILL ptSkill;
	int nMissile;
	int nIndex;
	int nResult;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	switch (bValue)
	{
	case 0:
		nResult = SkillsReadLevelParam(nSkill, nLevel, 0);
		break;
	case 1:
		nResult = SkillsCalcCurveParamOne(nLevel, nSkill);
		break;
	case 2:
		nResult = SkillsReadLevelParam(nSkill, nLevel, 2);
		break;
	case 3:
		nResult = SkillsCalcCurveParamThree(nLevel, nSkill);
		break;
	case 4:
		nResult = SkillsReadLevelParam(nSkill, nLevel, 4);
		break;
	case 5:
		nResult = SkillsCalcCurveParamFive(nLevel, nSkill);
		break;
	case 6:
		nResult = SkillsReadLevelParam(nSkill, nLevel, 6);
		break;
	case 7:
		nResult = SkillsCalcCurveValue(nLevel, ptRec->Param[6], ptRec->Param[7]);
		break;
	case 8:
		nResult = SkillsReadParam(nSkill, 0);
		break;
	case 9:
		nResult = SkillsReadParam(nSkill, 1);
		break;
	case 10:
		nResult = SkillsReadParam(nSkill, 2);
		break;
	case 11:
		nResult = SkillsReadParam(nSkill, 3);
		break;
	case 12:
		nResult = SkillsReadParam(nSkill, 4);
		break;
	case 13:
		nResult = SkillsReadParam(nSkill, 5);
		break;
	case 14:
		nResult = ptRec->Param[6];
		break;
	case 15:
		nResult = ptRec->Param[7];
		break;
	case 16:
		nResult = nLevel;
		break;
	case 17:
		nResult = SkillsCalcEMinByLevel(hUnit, nSkill, nLevel, FALSE) >> 8;
		break;
	case 18:
		nResult = SkillsCalcEMaxByLevel(hUnit, nSkill, nLevel, FALSE) >> 8;
		break;
	case 19:
		nResult = SkillsCalcELenByLevel(hUnit, nSkill, nLevel, FALSE);
		break;
	case 20:
		nResult = SkillsCalcToHitByLevel(hUnit, nSkill, nLevel);
		break;
	case 21:
		if (nLevel <= 0)
		{
			nResult = 0;
			break;
		}
		nResult = ((nLevel - 1) * ptRec->lvlmana + ptRec->mana) << ptRec->manashift >> 8;
		break;
	case 22:
		if (nLevel <= 0)
		{
			nResult = 0;
			break;
		}
		nResult = 25 * ((nLevel - 1) * ptRec->lvlmana + ptRec->mana) / 2 << ptRec->manashift >> 8;
		break;
	case 23:
		nResult = SkillsGetDifficultyTableEntry(hUnit, nSkill, nLevel, 0);
		break;
	case 24:
		nResult = SkillsGetDifficultyTableEntry(hUnit, nSkill, nLevel, 1);
		break;
	case 25:
		nResult = SkillsGetDifficultyTableEntry(hUnit, nSkill, nLevel, 2);
		break;
	case 26:
	case 29:
	case 32:
		if (nLevel <= 0)
		{
			nResult = 0;
			break;
		}
		nIndex = (bValue - 26) / 3;
		ptDesc = SkillsGetDescRec(nSkill);
		if (ptDesc == NULL)
		{
			nResult = 0;
			break;
		}
		nMissile = ptDesc->descmissile[nIndex];
		if (MissilesGetRec(nMissile) == NULL)
		{
			nResult = 0;
			break;
		}
		nResult = MissileCalcEMin(NULL, hUnit, nMissile, nLevel) >> 8;
		break;
	case 27:
	case 30:
	case 33:
		if (nLevel <= 0)
		{
			nResult = 0;
			break;
		}
		nIndex = (bValue - 27) / 3;
		ptDesc = SkillsGetDescRec(nSkill);
		if (ptDesc == NULL)
		{
			nResult = 0;
			break;
		}
		nMissile = ptDesc->descmissile[nIndex];
		if (MissilesGetRec(nMissile) == NULL)
		{
			nResult = 0;
			break;
		}
		nResult = MissileCalcEMax(NULL, hUnit, nMissile, nLevel) >> 8;
		break;
	case 28:
	case 31:
	case 34:
		if (nLevel <= 0)
		{
			nResult = 0;
			break;
		}
		nIndex = (bValue - 28) / 3;
		ptDesc = SkillsGetDescRec(nSkill);
		if (ptDesc == NULL)
		{
			nResult = 0;
			break;
		}
		nMissile = ptDesc->descmissile[nIndex];
		if (MissilesGetRec(nMissile) == NULL)
		{
			nResult = 0;
			break;
		}
		nResult = MissileGetELevLen(NULL, hUnit, nMissile, nLevel);
		break;
	case 35:
	case 36:
	case 37:
		ptDesc = SkillsGetDescRec(nSkill);
		if (ptDesc != NULL)
		{
			ptMissile = MissilesGetRec(ptDesc->descmissile[bValue - 35]);
			if (ptMissile != NULL)
			{
				nResult = nLevel * ptMissile->LevRange + ptMissile->nRange;
				break;
			}
		}
		nResult = 0;
		break;
	case 38:
		nResult = SkillsCalcEMinByLevel(hUnit, nSkill, nLevel, FALSE);
		break;
	case 39:
		nResult = SkillsCalcEMaxByLevel(hUnit, nSkill, nLevel, FALSE);
		break;
	case 40:
		if (hUnit == NULL)
		{
			nResult = 0;
			break;
		}
		nResult = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
		break;
	case 41:
		if (hUnit == NULL)
		{
			nResult = 0;
			break;
		}
		ptSkill = SkillsFindNodeAnyItem(hUnit, nSkill);
		if (ptSkill == NULL)
		{
			nResult = 0;
			break;
		}
		nResult = SkillsReadLevel(hUnit, ptSkill, FALSE);
		break;
	case 42:
		if (nLevel <= 0)
		{
			nResult = 0;
			break;
		}
		nResult = ((nLevel - 1) * ptRec->lvlmana + ptRec->mana) << ptRec->manashift;
		break;
	case 43:
	case 45:
	case 47:
		if (nLevel <= 0)
		{
			nResult = 0;
			break;
		}
		nIndex = (bValue - 43) / 3;
		ptDesc = SkillsGetDescRec(nSkill);
		if (ptDesc == NULL)
		{
			nResult = 0;
			break;
		}
		nMissile = ptDesc->descmissile[nIndex];
		if (MissilesGetRec(nMissile) == NULL)
		{
			nResult = 0;
			break;
		}
		nResult = MissileCalcEMin(NULL, hUnit, nMissile, nLevel);
		break;
	case 44:
	case 46:
	case 48:
		if (nLevel <= 0)
		{
			nResult = 0;
			break;
		}
		nIndex = (bValue - 44) / 3;
		ptDesc = SkillsGetDescRec(nSkill);
		if (ptDesc == NULL)
		{
			nResult = 0;
			break;
		}
		nMissile = ptDesc->descmissile[nIndex];
		if (MissilesGetRec(nMissile) == NULL)
		{
			nResult = 0;
			break;
		}
		nResult = MissileCalcEMax(NULL, hUnit, nMissile, nLevel);
		break;
	case 49:
		nResult = SkillsCalcEMinByLevel(hUnit, nSkill, nLevel, TRUE) >> 8;
		break;
	case 50:
		nResult = SkillsCalcEMaxByLevel(hUnit, nSkill, nLevel, TRUE) >> 8;
		break;
	case 51:
		nResult = SkillsCalcELenByLevel(hUnit, nSkill, nLevel, TRUE);
		break;
	case 52:
		nResult = SkillsCalcEMinByLevel(hUnit, nSkill, nLevel, TRUE);
		break;
	case 53:
		nResult = SkillsCalcEMaxByLevel(hUnit, nSkill, nLevel, TRUE);
		break;
	case 54:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->auralencalc, nSkill, nLevel);
		break;
	case 55:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->calc[0], nSkill, nLevel);
		break;
	case 56:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->calc[1], nSkill, nLevel);
		break;
	case 57:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->calc[2], nSkill, nLevel);
		break;
	case 58:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->calc[3], nSkill, nLevel);
		break;
	case 59:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->aurarangecalc, nSkill, nLevel);
		break;
	case 60:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->aurastatcalc[0], nSkill, nLevel);
		break;
	case 61:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->aurastatcalc[1], nSkill, nLevel);
		break;
	case 62:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->aurastatcalc[2], nSkill, nLevel);
		break;
	case 63:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->aurastatcalc[3], nSkill, nLevel);
		break;
	case 64:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->aurastatcalc[4], nSkill, nLevel);
		break;
	case 65:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->aurastatcalc[5], nSkill, nLevel);
		break;
	case 66:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->passivecalc[0], nSkill, nLevel);
		break;
	case 67:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->passivecalc[1], nSkill, nLevel);
		break;
	case 68:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->passivecalc[2], nSkill, nLevel);
		break;
	case 69:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->passivecalc[3], nSkill, nLevel);
		break;
	case 70:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->passivecalc[4], nSkill, nLevel);
		break;
	case 71:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->petmax, nSkill, nLevel);
		break;
	case 72:
		nResult = SkillsCalcSkillsFormula(hUnit, ptRec->skpoints, nSkill, nLevel);
		break;
	default:
		nResult = 0;
		break;
	}
	return nResult;
}

static int __fastcall SkillsFormulaValue(int nValue, void *pUser)
{
	SKILLFORMULA *ptFormula;

	ptFormula = (SKILLFORMULA *)pUser;
	if (ptFormula == NULL)
		return 0;
	return SkillsCalcFormulaValue(ptFormula->hUnit, nValue, ptFormula->nSkill, ptFormula->nLevel);
}

static int __fastcall SkillsFormulaMin(int nA, int nB, int nUnused, void *pUser)
{
	return nA < nB ? nA : nB;
}

static int __fastcall SkillsFormulaMax(int nA, int nB, int nUnused, void *pUser)
{
	return nA > nB ? nA : nB;
}

static int __fastcall SkillsFormulaRandom(int nLow, int nHigh, int nUnused, void *pUser)
{
	if (pUser == NULL)
		return 0;
	return SeedRollBetween(&((SKILLFORMULA *)pUser)->hUnit->tSeed, nLow, nHigh);
}

static int __fastcall SkillsFormulaSkillLevelValue(int nSkill, int nValue, int nUnused, void *pUser)
{
	SKILLFORMULA *ptFormula;
	PTSKILL ptSkill;
	int nLevel;

	ptFormula = (SKILLFORMULA *)pUser;
	if (ptFormula == NULL)
		return 0;
	nLevel = 0;
	if (ptFormula->hUnit != NULL)
	{
		ptSkill = SkillsFindNodeAnyItem(ptFormula->hUnit, nSkill);
		if (ptSkill != NULL)
			nLevel = SkillsReadLevel(ptFormula->hUnit, ptSkill, TRUE);
	}
	return SkillsCalcFormulaValue(ptFormula->hUnit, nValue, nSkill, nLevel);
}

static int __fastcall SkillsFormulaMissile(int nMissile, int nValue, int nUnused, void *pUser)
{
	SKILLFORMULA *ptFormula;

	ptFormula = (SKILLFORMULA *)pUser;
	if (ptFormula == NULL)
		return 0;
	return MissileCalcFormulaValue(NULL, ptFormula->hUnit, nValue, nMissile, ptFormula->nLevel);
}

static int __fastcall SkillsFormulaStat(int nStat, int nKind, int nUnused, void *pUser)
{
	HUNIT hUnit;

	if (pUser == NULL)
		return 0;
	hUnit = ((SKILLFORMULA *)pUser)->hUnit;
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

static int __fastcall SkillsFormulaSkill(int nSkill, int nLevelValue, int nValue, void *pUser)
{
	SKILLFORMULA *ptFormula;

	ptFormula = (SKILLFORMULA *)pUser;
	if (ptFormula == NULL)
		return 0;
	return SkillsCalcFormulaValue(ptFormula->hUnit, nValue, nSkill, SkillsCalcFormulaValue(ptFormula->hUnit, nLevelValue, ptFormula->nSkill, ptFormula->nLevel));
}

int __stdcall SkillsCalcSkillsFormula(HUNIT hUnit, int nCalc, int nSkill, int nLevel)
{
	SKILLFORMULA tFormula;

	if (sgptDataTables->tSkillsCode.pbCode == NULL)
		return 0;
	if ((DWORD)nCalc >= (DWORD)sgptDataTables->tSkillsCode.nUsed)
		return 0;
	tFormula.hUnit = hUnit;
	tFormula.nSkill = nSkill;
	tFormula.nLevel = nLevel;
	return FogFormulaEval(sgptDataTables->tSkillsCode.pbCode + nCalc, sgptDataTables->tSkillsCode.nUsed - nCalc, SkillsFormulaValue, satFormulaFunctions, sgnFormulaFunctions, &tFormula);
}

int __stdcall SkillsCalcSkillDescFormula(HUNIT hUnit, int nCalc, int nSkill, int nLevel)
{
	SKILLFORMULA tFormula;

	if (sgptDataTables->tSkillDescCode.pbCode == NULL)
		return 0;
	if ((DWORD)nCalc >= (DWORD)sgptDataTables->tSkillDescCode.nUsed)
		return 0;
	tFormula.hUnit = hUnit;
	tFormula.nSkill = nSkill;
	tFormula.nLevel = nLevel;
	return FogFormulaEval(sgptDataTables->tSkillDescCode.pbCode + nCalc, sgptDataTables->tSkillDescCode.nUsed - nCalc, SkillsFormulaValue, satFormulaFunctions, sgnFormulaFunctions, &tFormula);
}

static __inline PTSTATLIST SkillsGetPassiveList(int nLevel, HUNIT hUnit, int nState)
{
	PTSTATLIST ptList;

	ptList = StatsFindListByState(hUnit, nState);
	if (nLevel)
	{
		if (ptList == NULL)
		{
			ptList = StatsAllocList(UnitReadPool(hUnit), 0, 0, UnitGetType(hUnit), UnitGetId(hUnit));
			StatsSetListState(ptList, nState);
			StatsUnitLinkList(hUnit, ptList, TRUE);
		}
		return ptList;
	}
	if (ptList != NULL)
	{
		StatsUnitUnlinkList(hUnit, ptList);
		StatsListFree(ptList);
	}
	return NULL;
}

void __stdcall SkillsUpdatePassive(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLSTXT ptRec;
	PTSKILL ptSkill;
	PTSTATLIST ptList;
	int nLevel;
	int nValue;
	int i;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return;
	if (ptRec->passivestate <= 0 || ptRec->passivestate >= sgptDataTables->nNumStates)
		return;
	ptSkill = SkillsFindByKeyAnyItem(hUnit, nSkillId);
	if (ptSkill == NULL)
	{
		SkillsGetPassiveList(0, hUnit, ptRec->passivestate);
		return;
	}
	if (ptRec->aurastate > 0 && StatsGetState(hUnit, ptRec->aurastate))
	{
		SkillsGetPassiveList(0, hUnit, ptRec->passivestate);
		return;
	}
	nLevel = SkillsReadLevel(hUnit, ptSkill, TRUE);
	ptList = SkillsGetPassiveList(nLevel, hUnit, ptRec->passivestate);
	if (ptList == NULL)
		return;
	if ((int)StatsListGetValueA(ptList, STATS_MODIFIERLIST_LEVEL, 0) == nLevel)
		return;
	for (i = 0; i < 5; i++)
	{
		if (ptRec->passivestat[i] < 0 || ptRec->passivestat[i] >= sgptDataTables->nNumStats)
			break;
		nValue = SkillsCalcSkillsFormula(hUnit, ptRec->passivecalc[i], nSkillId, nLevel);
		if (ptRec->passiveitype <= 0)
			StatsListSetValueB(ptList, ptRec->passivestat[i], nValue, 0);
		else
			StatsListSetValueB(ptList, ptRec->passivestat[i], nValue, ptRec->passiveitype);
	}
	StatsListSetValueB(ptList, STATS_MODIFIERLIST_SKILL, nSkillId, 0);
	StatsListSetValueB(ptList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
	StatsUnitSetActiveStateValue(hUnit, ptRec->passivestate, TRUE);
}

void __stdcall SkillsRefreshPassives(HUNIT hUnit)
{
	PTSKILLSTXT ptRec;
	int nSkill;
	int nCount;
	int i;

	nCount = sgptDataTables->nNumPassiveSkills;
	for (i = 0; i < nCount; i++)
	{
		nSkill = SkillsGetPassiveSkill(i);
		ptRec = SkillsGetRec(nSkill);
		if (ptRec != NULL && ptRec->passivestate > 0 && SkillsFindNodeAnyItem(hUnit, nSkill) != NULL && StatsGetState(hUnit, ptRec->passivestate))
			SkillsUpdatePassive(hUnit, nSkill);
	}
}

static PTSKILL __fastcall SkillsSearchNode(HUNIT hUnit, int nSkillId)
{
	PTSKILLHEAD ptInfo;
	PTSKILL ptNode;
	PTSKILL ptBest;

	ptInfo = hUnit->field_c8;
	if (ptInfo == NULL)
		return NULL;
	ptNode = ptInfo->ptFirst;
	if (ptNode == NULL)
		return NULL;
	ptBest = NULL;
	for (; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->ptType->skill == nSkillId)
		{
			if (ptBest == NULL)
				ptBest = ptNode;
			else if (ptNode->nItemId == -1)
				ptBest = ptNode;
			else if (ptBest->nItemId != -1 && (int)ptNode->dwSkillLevel > (int)ptBest->dwSkillLevel)
				ptBest = ptNode;
		}
	}
	return ptBest;
}

DWORD __stdcall SkillsGetNodeModeIfAny(DWORD dwUnit, PTSKILL ptSkill)
{
	if (dwUnit != 0 && ptSkill != 0)
		return ptSkill->dwAnimMode;
	return 0;
}

DWORD __stdcall SkillsGetNodeShiver(HSKILL hSkill)
{
	return TRUE;
}

DWORD __stdcall SkillsGetNodeRange(HSKILL hSkill)
{
	if (hSkill == NULL)
		return 0;
	if (hSkill->ptType == NULL)
		return 0;
	return SkillsNodeRec(hSkill)->range;
}

PTSKILLHEAD __stdcall SkillsAllocNode(struct D2POOLSYSTEM *pPool)
{
	PTSKILLHEAD ptInfo;

#line 891
	ptInfo = (PTSKILLHEAD)D2ALLOCPOOL(pPool, 24);
	memset(ptInfo, 0, 24);
	ptInfo->pPool = (struct D2POOLSYSTEM *)pPool;
	return ptInfo;
}

void __stdcall SkillsRebuildCaches(HUNIT hUnit)
{
	PTCHARSTATSTXT ptChar;
	PTSKILL ptNode;
	int i;

	if (hUnit->field_c8 != NULL)
	{
		for (ptNode = hUnit->field_c8->ptFirst; ptNode != NULL; ptNode = ptNode->ptNext)
		{
			if (ptNode->ptType->skill == SKILL_ATTACK && ptNode->nItemId == -1)
				goto selected;
		}
	}
	ptChar = CharStatsGetRec(UnitGetClass(hUnit));
	if (ptChar == NULL)
		return;
	SkillsAddSkill(hUnit, SKILL_ATTACK);
	for (i = 0; i < 10; i++)
	{
		if (ptChar->Skill[i] >= 0 && ptChar->Skill[i] < sgptDataTables->nNumSkills)
			SkillsAddSkill(hUnit, ptChar->Skill[i]);
	}
selected:
	if (UnitGetLeftSkill(hUnit) == NULL)
		SkillsCacheLeftSkill(hUnit, SKILL_ATTACK, -1);
	if (UnitGetRightSkill(hUnit) == NULL)
		SkillsCacheRightSkill(hUnit, SKILL_ATTACK, -1);
}

PTSKILL __stdcall SkillsNodeGetNext(PTSKILL ptSkill)
{
	if (ptSkill == NULL)
		return NULL;
	return ptSkill->ptNext;
}

PTSKILL __stdcall SkillsHeadGetFirst(PTSKILLHEAD ptInfo)
{
	if (ptInfo == NULL)
		return 0;
	return ptInfo->ptFirst;
}

PTSKILL __fastcall SkillsHeadGetLeftSkill(PTSKILLHEAD ptInfo)
{
#line 995
	D2ASSERT(ptInfo);
	return ptInfo->ptLeftSkill;
}

PTSKILL __fastcall SkillsHeadGetRightSkill(PTSKILLHEAD ptInfo)
{
#line 1030
	D2ASSERT(ptInfo);
	return ptInfo->ptRightSkill;
}

void __fastcall SkillsHeadSetThirdCached(PTSKILLHEAD ptInfo, PTSKILL ptSkill)
{
	if (ptInfo != NULL)
		ptInfo->ptUsedSkill = ptSkill;
}

PTSKILL __fastcall SkillsHeadGetThirdCached(PTSKILLHEAD ptInfo)
{
	if (ptInfo == NULL)
		return NULL;
	return ptInfo->ptUsedSkill;
}

PTSKILL __fastcall SkillsFindByKey(HUNIT hUnit, DWORD dwKey, int nItemId)
{
	return SkillsFindNode(hUnit, dwKey, nItemId);
}

PTSKILL __fastcall SkillsFindByKeyAnyItem(HUNIT hUnit, DWORD dwKey)
{
	return SkillsFindNodeAnyItem(hUnit, dwKey);
}

void __stdcall SkillsDecrementSkill(HUNIT hUnit, DWORD nSkillId, const char *pszFile, int nLine)
{
	SkillsRemoveSkill(hUnit, nSkillId, TRUE, pszFile, nLine);
}

static void __fastcall SkillsRemoveSkill(HUNIT hUnit, DWORD nSkillId, BOOL fDecrement, const char *pszFile, int nLine)
{
	PTSKILLHEAD ptInfo;
	PTSKILL ptSkill;
	PTSKILL ptPrev;
	DWORD dwState;

	if (hUnit == NULL)
	{
		ErrorManagerLog("sSkillsRemoveSkill(): NULL unit  FILE:%s  LINE:%d", pszFile, nLine);
		return;
	}
	ptInfo = hUnit->field_c8;
	if (ptInfo == NULL)
	{
		ErrorManagerLog("sSkillsRemoveSkill(): NULL skillinfo  (TYPE:%d  CLASS:%d)  FILE:%s  LINE:%d", UnitGetType(hUnit), UnitGetClass(hUnit), pszFile, nLine);
		return;
	}
	ptSkill = ptInfo->ptFirst;
	if (ptSkill == NULL)
	{
		ErrorManagerLog("sSkillsRemoveSkill(): NULL skilllist  (TYPE:%d  CLASS:%d)  FILE:%s  LINE:%d", UnitGetType(hUnit), UnitGetClass(hUnit), pszFile, nLine);
		return;
	}
	dwState = SkillsLookupKeyAFromKeyB(nSkillId);
	if (dwState != 0)
		StatsUnitSetActiveStateBit(hUnit, dwState, FALSE);
	if (ptInfo->ptLeftSkill != NULL && (int)nSkillId == SkillsReadNodeId(ptInfo->ptLeftSkill) && ptInfo->ptLeftSkill->nItemId == -1)
		SkillsCacheLeftSkill(hUnit, SKILL_ATTACK, -1);
	if (ptInfo->ptRightSkill != NULL && (int)nSkillId == SkillsReadNodeId(ptInfo->ptRightSkill) && ptInfo->ptRightSkill->nItemId == -1)
		SkillsCacheRightSkill(hUnit, SKILL_ATTACK, -1);
	if (ptInfo->ptUsedSkill != NULL && (int)nSkillId == ptInfo->ptUsedSkill->ptType->skill && ptInfo->ptUsedSkill->nItemId == -1)
		ptInfo->ptUsedSkill = NULL;
	for (ptPrev = NULL; ptSkill != NULL; ptPrev = ptSkill, ptSkill = ptSkill->ptNext)
	{
		if (ptSkill->ptType->skill == (int)nSkillId && ptSkill->nItemId == -1)
		{
			if (!fDecrement || (int)--ptSkill->dwSkillLevel <= 0)
			{
				if (ptPrev != NULL)
					ptPrev->ptNext = ptSkill->ptNext;
				else
					ptInfo->ptFirst = ptSkill->ptNext;
#line 1182
				D2FREEPOOL(hUnit->pMemPool, ptSkill);
			}
			break;
		}
	}
	SkillsUpdatePassive(hUnit, nSkillId);
}

PTSKILL __stdcall SkillsExchangeSelected(HUNIT hUnit, PTSKILL ptNewSelected)
{
	PTSKILL ptOld;

	if (hUnit == NULL)
		return NULL;
	if (hUnit->field_c8 == NULL)
		return NULL;
	ptOld = hUnit->field_c8->ptSelected;
	hUnit->field_c8->ptSelected = ptNewSelected;
	return ptOld;
}

PTSKILL __stdcall SkillsGetSelectedUnsafe(HUNIT hUnit)
{
	if (hUnit == NULL)
		return NULL;
	if (hUnit->field_c8 == NULL)
		return NULL;
	return hUnit->field_c8->ptSelected;
}

void __stdcall SkillsFreeList(HUNIT hUnit)
{
	PTSKILLHEAD ptHead;
	PTSKILL ptNode;
	PTSKILL ptNext;

	if (hUnit == NULL)
		return;
	ptHead = hUnit->field_c8;
	if (ptHead == NULL)
		return;
	ptNode = ptHead->ptFirst;
	while (ptNode != NULL)
	{
		ptNext = ptNode->ptNext;
#line 1271
		D2FREEPOOL(hUnit->pMemPool, ptNode);
		ptNode = ptNext;
	}
#line 1274
	D2FREEPOOL(hUnit->pMemPool, ptHead);
	hUnit->field_c8 = NULL;
}

PTSKILL __stdcall SkillsAddSkill(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLSTXT ptRec;
	PTSKILLHEAD ptInfo;
	PTSKILL ptSkill;
	PTSKILL ptLast;
	DWORD dwState;

	if (hUnit == NULL)
		return NULL;
	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return NULL;
	dwState = SkillsLookupKeyAFromKeyB(nSkillId);
	if (dwState != 0)
		StatsUnitSetActiveStateBit(hUnit, dwState, TRUE);
	for (ptSkill = UnitGetFirstSkill(hUnit); ptSkill != NULL; ptSkill = ptSkill->ptNext)
	{
		if (SkillsNodeRec(ptSkill) == ptRec && ptSkill->nItemId == -1)
			break;
	}
	if (ptSkill == NULL)
	{
		ptInfo = hUnit->field_c8;
		if (ptInfo == NULL)
			return NULL;
#line 1323
		ptSkill = (PTSKILL)D2ALLOCPOOL(ptInfo->pPool, sizeof(SKILL));
		memset(ptSkill, 0, sizeof(SKILL));
		ptSkill->ptType = ptRec;
		if (UnitGetType(hUnit) == UNIT_MONSTER)
			ptSkill->dwAnimMode = ptRec->monanim;
		else if (UnitGetType(hUnit) == UNIT_PLAYER && UnitGetClass(hUnit) == 6 && nSkillId == SKILL_LEFT_HAND_SWING)
			ptSkill->dwAnimMode = 16;
		else
			ptSkill->dwAnimMode = ptRec->anim;
		ptSkill->dwSkillLevel = 1;
		ptSkill->nItemId = -1;
		ptSkill->ptNext = NULL;
		if (ptInfo->ptFirst != NULL)
		{
			for (ptLast = ptInfo->ptFirst; ptLast->ptNext != NULL; ptLast = ptLast->ptNext)
				;
			ptLast->ptNext = ptSkill;
		}
		else
		{
			ptInfo->ptFirst = ptSkill;
		}
		SkillsUpdatePassive(hUnit, nSkillId);
		return ptSkill;
	}
	if ((int)ptSkill->dwSkillLevel < SkillsGetMaxLevel(nSkillId) || UnitGetType(hUnit) == UNIT_MONSTER)
		ptSkill->dwSkillLevel++;
	SkillsUpdatePassive(hUnit, nSkillId);
	return ptSkill;
}

void __stdcall SkillsSetSkillLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fRemove, const char *pszFile, int nLine)
{
	PTSKILL ptSkill;

	if (nLevel == 0)
	{
		if (fRemove)
		{
			SkillsRemoveSkill(hUnit, nSkillId, FALSE, pszFile, nLine);
		}
		else
		{
			ptSkill = SkillsFindByKey(hUnit, nSkillId, -1);
			if (ptSkill == NULL)
			{
				SkillsAddSkill(hUnit, nSkillId);
				ptSkill = SkillsFindByKey(hUnit, nSkillId, -1);
				if (ptSkill == NULL)
					return;
			}
			ptSkill->dwSkillLevel = 0;
		}
	}
	else
	{
		ptSkill = SkillsFindByKey(hUnit, nSkillId, -1);
		if (ptSkill == NULL)
			ptSkill = SkillsAddSkill(hUnit, nSkillId);
		if (ptSkill != NULL)
			ptSkill->dwSkillLevel = nLevel;
	}
	SkillsUpdatePassive(hUnit, nSkillId);
}

static __inline void __stdcall SkillsChangeItemSkill(HUNIT hUnit, int nItemId, int nSkill, int nLevel, int nCharges, BOOL fRemove)
{
	PTSKILLSTXT ptRec;
	PTSKILLHEAD ptInfo;
	PTSKILL ptLeft;
	PTSKILL ptRight;
	PTSKILL ptPrev;
	PTSKILL ptSkill;
	int nLeft;
	int nRight;
	unsigned int i;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return;
	if (nLevel <= 0)
		return;
	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return;
	ptInfo = hUnit->field_c8;
	if (ptInfo == NULL)
		return;
	if (fRemove)
	{
		ptRight = ptInfo->ptRightSkill;
		ptLeft = ptInfo->ptLeftSkill;
		nRight = ptRight->ptType->skill;
		nLeft = ptLeft->ptType->skill;
		if (nSkill == nLeft && ptLeft->nItemId == nItemId)
			SkillsCacheLeftSkill(hUnit, SKILL_ATTACK, -1);
		if (nSkill == nRight && ptRight->nItemId == nItemId)
			SkillsCacheRightSkill(hUnit, SKILL_ATTACK, -1);
#line 1476
		if (ptInfo->ptUsedSkill != NULL && nSkill == (int)SkillsGetNodeType(ptInfo->ptUsedSkill, D2_THIS_FILE, __LINE__))
			ptInfo->ptUsedSkill = NULL;
		ptPrev = NULL;
		ptSkill = ptInfo->ptFirst;
		while (ptSkill != NULL && (ptSkill->nItemId != nItemId || SkillsNodeRec(ptSkill) != ptRec))
		{
			ptPrev = ptSkill;
			ptSkill = ptSkill->ptNext;
		}
		if (ptSkill != NULL)
		{
			if (ptPrev != NULL)
				ptPrev->ptNext = ptSkill->ptNext;
			else
				ptInfo->ptFirst = ptSkill->ptNext;
#line 1497
			D2FREEPOOL(hUnit->pMemPool, ptSkill);
		}
		return;
	}
	ptPrev = NULL;
	ptSkill = ptInfo->ptFirst;
	while (ptSkill != NULL && (ptSkill->nItemId != nItemId || SkillsNodeRec(ptSkill) != ptRec))
	{
		ptPrev = ptSkill;
		ptSkill = ptSkill->ptNext;
	}
	if (ptSkill != NULL)
	{
		ptSkill->dwSkillLevel = nLevel;
		ptSkill->nCharges = nCharges;
		return;
	}
#line 1519
	ptSkill = (PTSKILL)D2ALLOCPOOL(ptInfo->pPool, sizeof(SKILL));
	for (i = 0; i < sizeof(SKILL) / sizeof(DWORD); i++)
		((DWORD *)ptSkill)[i] = 0;
	ptSkill->ptType = ptRec;
	switch (ptRec->anim)
	{
	case 7:
	case 8:
	case 10:
	case 11:
	case 18:
		ptSkill->dwAnimMode = ptRec->anim;
		break;
	default:
		ptSkill->dwAnimMode = 10;
		break;
	}
	ptSkill->dwSkillLevel = nLevel;
	ptSkill->nCharges = nCharges;
	ptSkill->nItemId = nItemId;
	ptSkill->ptNext = NULL;
	if (ptPrev != NULL)
		ptPrev->ptNext = ptSkill;
	else
		ptInfo->ptFirst = ptSkill;
}

void __stdcall SkillsUpdateItemSkills(HUNIT hUnit, int nItemId, int nSkill, int nLevel, int nCharges, BOOL fRemove)
{
	SkillsChangeItemSkill(hUnit, nItemId, nSkill, nLevel, nCharges, fRemove);
}

int __stdcall SkillsGetNodeItemId(HSKILL hSkill)
{
#line 1575
	D2ASSERT(hSkill);
	return hSkill->nItemId;
}

BOOL __stdcall SkillsGetNodeItemData(HSKILL hSkill, int *pnItemId, DWORD *pnSkillId, DWORD *pnLevel, int *pnCharges)
{
#line 1585
	D2ASSERT(hSkill);
	if (hSkill->nItemId == -1)
		return FALSE;
	if (pnItemId != NULL)
		*pnItemId = hSkill->nItemId;
	if (pnSkillId != NULL)
		*pnSkillId = hSkill->ptType->skill;
	if (pnLevel != NULL)
		*pnLevel = hSkill->dwSkillLevel;
	if (pnCharges != NULL)
		*pnCharges = hSkill->nCharges;
	return TRUE;
}

BOOL __stdcall SkillsSetNodeCharges(HSKILL hSkill, int nCharges)
{
#line 1607
	D2ASSERT(hSkill);
	if (hSkill->nItemId == -1)
		return FALSE;
	hSkill->nCharges = nCharges;
	return TRUE;
}

void __stdcall SkillsCacheLeftSkill(HUNIT hUnit, DWORD nSkillId, int nItemId)
{
	PTSKILLSTXT ptTable;
	PTSKILL ptNode;
	BOOL fFound;

	ptTable = SkillsGetRec(nSkillId);
#line 1623
	D2ASSERT(ptTable);
	ptNode = UnitGetFirstSkill(hUnit);
	fFound = FALSE;
	while (ptNode != NULL && !fFound)
	{
		if (SkillsNodeRec(ptNode) == ptTable && ptNode->nItemId == nItemId)
			fFound = TRUE;
		else
			ptNode = ptNode->ptNext;
	}
	if (fFound)
		hUnit->field_c8->ptLeftSkill = ptNode;
}

void __stdcall SkillsCacheRightSkill(HUNIT hUnit, DWORD nSkillId, int nItemId)
{
	PTSKILLSTXT ptTable;
	PTSKILL ptNode;
	BOOL fFound;

	ptTable = SkillsGetRec(nSkillId);
#line 1646
	D2ASSERT(ptTable);
	ptNode = UnitGetFirstSkill(hUnit);
	fFound = FALSE;
	while (ptNode != NULL && !fFound)
	{
		if (SkillsNodeRec(ptNode) == ptTable && ptNode->nItemId == nItemId)
			fFound = TRUE;
		else
			ptNode = ptNode->ptNext;
	}
	if (fFound)
		hUnit->field_c8->ptRightSkill = ptNode;
}

DWORD __stdcall SkillsGetNodeType(PTSKILL ptSkill, const char *pszFile, int nLine)
{
	if (ptSkill == NULL)
	{
		ErrorManagerLog("Null skill passed to SkillsGetType() from FILE:%s  LINE:%d", pszFile, nLine);
		return 0;
	}
	return ptSkill->ptType->skill;
}

DWORD __fastcall SkillsGetNodeSlot(HUNIT hUnit, PTSKILL ptSkill)
{
	PTMONSTATS ptStats;
	int nSkill;
	int nClass;
	int i;

	if (hUnit == NULL || ptSkill == NULL)
		return 0;
	nClass = UnitGetClass(hUnit);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		return SkillsNodeRec(ptSkill)->seqnum;
	nSkill = ptSkill->ptType->skill;
	if (nSkill == SKILL_DIABLO_PRISON)
		return 0;
	ptStats = MonStatsGetRec(nClass);
	for (i = 0; i < 8; i++)
	{
		if (ptStats->Skill[i] == nSkill)
			return ptStats->anSkSequence[i];
	}
	return 0;
}

static HUNIT __fastcall SkillsGetOtherHand(PTINVENTORY ptInventory, int nLoc);
static BOOL __fastcall SkillsTestMana(HUNIT hUnit, PTSKILL ptSkill);
static BOOL __fastcall SkillsTestCharges(HUNIT hUnit, PTSKILL ptSkill);
static BOOL __fastcall SkillsTestItemTypes(HUNIT hItem, HUNIT hOther, PTSKILLSTXT ptRec, int nHand);
static BOOL __fastcall SkillsTestRestrict(HUNIT hUnit, PTSKILL ptSkill);
static BOOL __fastcall SkillsTestStartMana(HUNIT hUnit, PTSKILL ptSkill);
static BOOL __fastcall SkillsTestDelay(HUNIT hUnit, PTSKILL ptSkill);

static __inline BOOL SkillsTestQuantity(HUNIT hUnit, PTSKILL ptSkill)
{
	PTSKILLSTXT ptRec;
	PTINVENTORY ptInventory;
	HUNIT hWeapon;
	int nLoc;
	BOOL fPrimary;
	BOOL fResult;

	if (hUnit == NULL || ptSkill == NULL)
		return FALSE;
	ptRec = SkillsNodeRec(ptSkill);
	ptInventory = hUnit->ptInventory;
	if (ptRec != NULL && SkillsTestFlag(ptRec, SKILLSTXT_FLAG_scroll))
	{
		if (ptInventory == NULL)
			return FALSE;
		return (int)ptSkill->dwCount > 0;
	}
#line 1823
	switch (SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__))
	{
	case SKILL_THROW:
		fResult = FALSE;
		if (ptInventory == NULL)
			return FALSE;
		if (UnitIsBarbarian(hUnit))
		{
			if (INVENTORYGetWeapon(ptInventory, &hWeapon, &nLoc, &fPrimary))
			{
				if (!fPrimary)
					hWeapon = SkillsGetOtherHand(ptInventory, nLoc);
				if (hWeapon != NULL)
				{
					fResult = ITEMSGetTypeThrowable(hWeapon);
					if (!fResult)
						fResult = StatsGetTotalValue(hWeapon, STATS_ITEM_THROWABLE, 0);
				}
			}
		}
		else if (INVENTORYGetWeapon(ptInventory, &hWeapon, &nLoc, &fPrimary) && fPrimary)
		{
			fResult = ITEMSGetTypeThrowable(hWeapon);
			if (!fResult)
				fResult = StatsGetTotalValue(hWeapon, STATS_ITEM_THROWABLE, 0);
		}
		return fResult;
	case SKILL_LEFT_HAND_THROW:
		fResult = FALSE;
		if (ptInventory == NULL)
			return FALSE;
		if (INVENTORYGetWeapon(ptInventory, &hWeapon, &nLoc, &fPrimary))
		{
			if (fPrimary)
			{
				hUnit = SkillsGetOtherHand(ptInventory, nLoc);
				if (hUnit != NULL)
				{
					fResult = ITEMSGetTypeThrowable(hUnit);
					if (!fResult)
						fResult = StatsGetTotalValue(hUnit, STATS_ITEM_THROWABLE, 0);
				}
			}
			else
			{
				fResult = ITEMSGetTypeThrowable(hWeapon);
				if (!fResult)
					fResult = StatsGetTotalValue(hWeapon, STATS_ITEM_THROWABLE, 0);
			}
		}
		return fResult;
	case SKILL_LEFT_HAND_SWING:
		if (ptInventory == NULL)
			return FALSE;
		if (!UnitIsBarbarian(hUnit))
			return FALSE;
		fResult = FALSE;
		if (INVENTORYGetWeapon(ptInventory, &hWeapon, &nLoc, &fPrimary))
		{
			if (fPrimary)
			{
				hUnit = SkillsGetOtherHand(ptInventory, nLoc);
				if (hUnit != NULL)
					fResult = ITEMSIsA(hUnit, ITEMTYPE_WEAPON);
			}
			else
			{
				fResult = ITEMSIsA(hWeapon, ITEMTYPE_WEAPON);
			}
		}
		return fResult;
	}
	return TRUE;
}

static __inline BOOL SkillsTestWeapons(HUNIT hUnit, PTSKILL ptSkill)
{
	PTSKILLSTXT ptRec;
	PTINVENTORY ptInventory;
	HUNIT hRight;
	HUNIT hLeft;
	HUNIT hActive;

	if (ptSkill == NULL)
		return FALSE;
	ptRec = SkillsNodeRec(ptSkill);
	if (ptRec == NULL)
		return FALSE;
	if (ptRec->etypea[0] <= 0 && ptRec->itypea[0] <= 0)
		return TRUE;
	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return FALSE;
	hRight = INVENTORYGetLocSlot(ptInventory, 4);
	hLeft = INVENTORYGetLocSlot(ptInventory, 5);
	if (ptRec->skill == SKILL_LEFT_HAND_THROW || ptRec->skill == SKILL_LEFT_HAND_SWING)
	{
		hActive = INVENTORYFindEquippedMatch(ptInventory);
		if (hActive == hRight)
			hRight = NULL;
		else if (hActive == hLeft)
			hLeft = NULL;
	}
	if (SkillsTestItemTypes(hRight, hLeft, ptRec, 0))
		return SkillsTestItemTypes(hLeft, hRight, ptRec, 1);
	if (SkillsTestItemTypes(hRight, hLeft, ptRec, 1))
		return SkillsTestItemTypes(hLeft, hRight, ptRec, 0);
	return FALSE;
}

int __stdcall SkillsTestUsable(HUNIT hUnit, PTSKILL ptSkill)
{
#line 2262
	D2ASSERT(ptSkill);
	if (SkillsNodeRec(ptSkill) == NULL || !SkillsTestFlag(SkillsNodeRec(ptSkill), SKILLSTXT_FLAG_InGame))
		return 3;
	if (SkillsReadLevel(hUnit, ptSkill, TRUE) == 0)
		return 7;
	if (SkillsTestFlag(SkillsNodeRec(ptSkill), SKILLSTXT_FLAG_aura))
		return 6;
	if (SkillsTestFlag(SkillsNodeRec(ptSkill), SKILLSTXT_FLAG_passive))
		return 5;
	if (!SkillsTestQuantity(hUnit, ptSkill))
		return 2;
	if (!SkillsTestWeapons(hUnit, ptSkill))
		return 2;
	if (!SkillsTestMana(hUnit, ptSkill))
		return 1;
	if (!SkillsTestRestrict(hUnit, ptSkill))
		return 4;
	if (!SkillsTestStartMana(hUnit, ptSkill))
		return 1;
	if (!SkillsTestCharges(hUnit, ptSkill))
		return 2;
	return SkillsTestDelay(hUnit, ptSkill) ? 0 : 8;
}

static BOOL __fastcall SkillsTestMana(HUNIT hUnit, PTSKILL ptSkill)
{
	PTSKILLSTXT ptData;
	int nLevel;
	int nCost;

	if (SkillsGetNodeItemId(ptSkill) != -1)
		return ptSkill->nCharges > 0;
	ptData = SkillsNodeRec(ptSkill);
	nLevel = SkillsReadLevel(hUnit, ptSkill, TRUE) - 1;
#line 1755
	D2ASSERT(ptData);
	if (nLevel < 0)
		nLevel = 0;
	nCost = (ptData->lvlmana * nLevel + ptData->mana) << ptData->manashift;
	if (StatsGetState(hUnit, STATE_BLOOD_MANA))
		return StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) >= nCost;
	if (ptData->srvdofunc == 116 && StatsUnitTestMatchState(hUnit))
		return TRUE;
	return StatsUnitGetValue(hUnit, STATS_MANA, 0) >= nCost;
}

static HUNIT __fastcall SkillsGetOtherHand(PTINVENTORY ptInventory, int nLoc)
{
	HUNIT hOther;

	if (nLoc == BODYLOC_LARM)
		hOther = INVENTORYGetLocSlot(ptInventory, 4);
	else
		hOther = INVENTORYGetLocSlot(ptInventory, 5);
	return hOther;
}

static BOOL __fastcall SkillsTestCharges(HUNIT hUnit, PTSKILL ptSkill)
{
	PTINVENTORY ptInventory;
	PTINVLISTNODE ptNode;
	HUNIT hItem;
	int nSkill;
	int nLayer;

	if (hUnit == NULL || ptSkill == NULL)
		return FALSE;
	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return TRUE;
	if (ptSkill->nItemId == -1)
		return TRUE;
	nSkill = ptSkill->ptType->skill;
	nLayer = (SkillsReadLevel(hUnit, ptSkill, FALSE) & 63) + (nSkill << 6);
	for (ptNode = INVENTORYGetCategoryListHead(ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (hItem != NULL && UnitGetId(hItem) == (DWORD)ptSkill->nItemId)
			return (StatsUnitGetValue(hItem, STATS_CHARGEDSKILL_FIRST, nLayer) & 255) > 0;
	}
	return TRUE;
}

static BOOL __fastcall SkillsTestItemTypes(HUNIT hItem, HUNIT hOther, PTSKILLSTXT ptRec, int nHand)
{
	short nType;
	int i;

	if (hItem == NULL)
	{
		if (ptRec->etypea[nHand * 2] <= 0 && ptRec->itypea[nHand * 3] <= 0)
			return TRUE;
		if ((ptRec->itypea[0] == ITEMTYPE_WEAPON || ptRec->itypea[0] == ITEMTYPE_MELEE || ptRec->itypea[0] == ITEMTYPE_HANDTOHAND) && ptRec->itypeb[0] <= 0 && !ITEMSIsA(NULL, ITEMTYPE_WEAPON) && !ITEMSIsA(hOther, ITEMTYPE_WEAPON))
			return TRUE;
		if (ptRec->itypea[0] == ITEMTYPE_HANDTOHAND && ptRec->itypeb[0] <= 0 && !ITEMSIsA(NULL, ITEMTYPE_WEAPON) && !ITEMSIsA(hOther, ITEMTYPE_WEAPON))
			return TRUE;
		return FALSE;
	}
	for (i = 0; i < 2; i++)
	{
		nType = ptRec->etypea[nHand * 2 + i];
		if (nType <= 0)
			break;
		if (ITEMSIsA(hItem, nType))
			return FALSE;
	}
	for (i = 0; i < 3; i++)
	{
		nType = ptRec->itypea[nHand * 3 + i];
		if (nType <= 0)
			return i == 0;
		if (ITEMSIsA(hItem, nType))
		{
#line 2045
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE) ||
				ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
				return ptRec->skill == SKILL_ATTACK;
			if (ITEMSGetShoots(hItem))
			{
				if (SkillsTestFlag(ptRec, SKILLSTXT_FLAG_noammo))
					return TRUE;
				if (ptRec->skill == SKILL_ATTACK && StatsGetTotalValue(hItem, STATS_ITEM_MAGICARROW, 0))
					return TRUE;
				if (hOther == NULL)
					return FALSE;
				if (!ITEMSIsA(hOther, ITEMSGetShoots(hItem)))
					return FALSE;
				if (ptRec->skill == SKILL_ATTACK && StatsGetTotalValue(hOther, STATS_ITEM_MAGICARROW, 0))
					return TRUE;
				if (!ITEMSGetTypeMaxStack(hOther))
					return TRUE;
				if (StatsUnitGetValue(hOther, STATS_QUANTITY, 0) <= 0)
					return FALSE;
			}
			return TRUE;
		}
	}
	return FALSE;
}

static BOOL __fastcall SkillsTestRestrict(HUNIT hUnit, PTSKILL ptSkill)
{
	PTSKILLSTXT ptRec;
	int nState;
	int i;

	if (hUnit == NULL || ptSkill == NULL)
		return FALSE;
	ptRec = SkillsNodeRec(ptSkill);
	if (ptRec == NULL)
		return FALSE;
	switch (ptRec->restrict)
	{
	case 0:
		return !StatsUnitTestFormState(hUnit);
	case 1:
		return TRUE;
	case 2:
		if (!StatsUnitTestFormState(hUnit))
			return FALSE;
		for (i = 0; i < 3; i++)
		{
			nState = ptRec->state[i];
			if (nState < 0)
				return FALSE;
			if (StatsGetState(hUnit, nState))
				return TRUE;
		}
		return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall SkillsTestStartMana(HUNIT hUnit, PTSKILL ptSkill)
{
	if (UnitGetType(hUnit) == UNIT_PLAYER && ptSkill->ptType->startmana > 0 && StatsUnitGetValue(hUnit, STATS_MANA, 0) < ptSkill->ptType->startmana << 8 && !StatsGetState(hUnit, STATE_INFERNO))
		return FALSE;
	return TRUE;
}

static BOOL __fastcall SkillsTestDelay(HUNIT hUnit, PTSKILL ptSkill)
{
	PTSKILLSTXT ptRec;
	int nLevel;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return TRUE;
	if (!StatsGetState(hUnit, STATE_SKILLDELAY))
		return TRUE;
	ptRec = ptSkill != NULL ? ptSkill->ptType : NULL;
	if (ptRec == NULL)
		return TRUE;
	nLevel = SkillsReadLevel(hUnit, ptSkill, TRUE);
	if (SkillsCalcSkillsFormula(hUnit, ptRec->Delay, SkillsReadNodeId(ptSkill), nLevel) <= 0)
		return TRUE;
	return FALSE;
}

struct SKILLSTXT * __fastcall SkillsGetNodeTypeRecord(PTSKILL ptSkill)
{
	if (ptSkill == NULL)
		return NULL;
	return ptSkill->ptType;
}

DWORD __stdcall SkillsGetComboFlags(HUNIT hUnit)
{
	int nBonus;

	nBonus = 0;
	if (StatsGetState(hUnit, STATE_SHRINE_SKILL))
		nBonus = 2;
	return nBonus;
}

static int __fastcall SkillsGetLevelBonus(HUNIT hUnit, PTSKILL ptSkill)
{
	PTSKILLSTXT ptRec;
	PTSKILLDESCTXT ptDesc;
	int nSkill;
	int nClass;
	int nBonus;
	int nMore;

	if (ptSkill == NULL)
		return 0;
	ptRec = SkillsNodeRec(ptSkill);
	if (ptRec == NULL)
		return 0;
	nSkill = ptRec->skill;
	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return 0;
	nBonus = ptSkill->dwSkillBonus;
	nBonus += SkillsGetComboFlags(hUnit) + StatsUnitGetValue(hUnit, STATS_ITEM_ALLSKILLS, 0);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		nClass = UnitGetClass(hUnit);
		if (ptRec->charclass == nClass)
		{
			nBonus += StatsUnitGetValue(hUnit, STATS_ITEM_ADDCLASSSKILLS, nClass);
			ptDesc = SkillsGetDescRec(nSkill);
			if (ptDesc->skillpage)
			{
				int nTab = UnitGetClass(hUnit) * 8 + ptDesc->skillpage - 1;

				nBonus += StatsUnitGetValue(hUnit, STATS_ITEM_ADDSKILL_TAB, nTab);
			}
			nMore = StatsUnitGetValue(hUnit, STATS_ITEM_NONCLASSSKILL, nSkill);
			if (nMore > 3)
				nMore = 3;
			nBonus += nMore;
		}
		else
		{
			nBonus += StatsUnitGetValue(hUnit, STATS_ITEM_NONCLASSSKILL, nSkill);
		}
	}
	else if ((int)ptSkill->dwSkillLevel <= 0)
	{
		nBonus += StatsUnitGetValue(hUnit, STATS_ITEM_NONCLASSSKILL, nSkill);
	}
	else
	{
		nMore = StatsUnitGetValue(hUnit, STATS_ITEM_NONCLASSSKILL, nSkill);
		if (nMore)
		{
			if (nMore > 3)
				nMore = 3;
			nBonus += nMore;
		}
	}
	if (ptRec->EType > 0)
		nBonus += StatsUnitGetValue(hUnit, STATS_ITEM_ELEMSKILL, ptRec->EType);
	return nBonus + StatsUnitGetValue(hUnit, STATS_ITEM_SINGLESKILL, nSkill);
}

DWORD __stdcall SkillsCalcNodeLevel(HUNIT hUnit, HSKILL hSkill, DWORD fCombine)
{
	return SkillsReadLevel(hUnit, hSkill, fCombine);
}

DWORD __stdcall SkillsGetBonusByKey(HUNIT hUnit, DWORD dwKey)
{
	PTSKILL ptSkill;

	if (hUnit == NULL)
		return 0;
	ptSkill = SkillsFindByKey(hUnit, dwKey, -1);
	if (ptSkill != NULL && ptSkill->nItemId == -1)
		return SkillsGetLevelBonus(hUnit, ptSkill);
	return 0;
}

void __stdcall SkillsSetSkillBonus(HUNIT hUnit, DWORD nSkillId, int nBonus)
{
	PTSKILL ptSkill;

	if (hUnit == NULL)
		return;
	ptSkill = SkillsFindByKey(hUnit, nSkillId, -1);
	if (ptSkill == NULL)
	{
		if (nBonus <= 0)
			return;
		ptSkill = SkillsAddSkill(hUnit, nSkillId);
		if (ptSkill == NULL)
			return;
#line 2487
		SkillsSetSkillLevel(hUnit, nSkillId, 0, FALSE, D2_THIS_FILE, __LINE__);
	}
	if (ptSkill->nItemId == -1)
	{
		ptSkill->dwSkillBonus = nBonus;
		SkillsUpdatePassive(hUnit, nSkillId);
	}
}

void __stdcall SkillsAdjustBonusByKey(HUNIT hUnit, DWORD dwKey, int nDelta)
{
	PTSKILL ptSkill;

	ptSkill = SkillsFindByKey(hUnit, dwKey, -1);
	if (ptSkill == NULL)
	{
		if (nDelta <= 0)
			return;
		ptSkill = SkillsAddSkill(hUnit, dwKey);
		if (ptSkill == NULL)
			return;
#line 2523
		SkillsSetSkillLevel(hUnit, dwKey, 0, FALSE, D2_THIS_FILE, __LINE__);
	}
	if (ptSkill->nItemId == -1)
	{
		ptSkill->dwSkillBonus += nDelta;
		if ((int)ptSkill->dwSkillBonus < 0)
			ptSkill->dwSkillBonus = 0;
	}
}

void __stdcall SkillsSetNodeMode(PTSKILL ptSkill, DWORD dwValue)
{
	if (ptSkill != NULL && (int)dwValue >= 0 && (int)dwValue <= 32)
		ptSkill->dwAnimMode = dwValue;
}

DWORD __stdcall SkillsGetNodeMode(PTSKILL ptSkill)
{
	if (ptSkill == NULL)
		return 0;
	return ptSkill->dwAnimMode;
}

DWORD __stdcall SkillsGetNodeScratchA(PTSKILL ptSkill)
{
#line 2576
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchA;
}

void __stdcall SkillsSetNodeScratchA(PTSKILL ptSkill, DWORD dwValue)
{
#line 2585
	D2ASSERT(ptSkill);
	ptSkill->dwScratchA = dwValue;
}

DWORD __stdcall SkillsGetNodeScratchB(PTSKILL ptSkill)
{
#line 2594
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchB;
}

void __stdcall SkillsSetNodeScratchB(PTSKILL ptSkill, DWORD dwValue)
{
#line 2603
	D2ASSERT(ptSkill);
	ptSkill->dwScratchB = dwValue;
}

void __stdcall SkillsResetNode(PTSKILL ptSkill)
{
#line 2612
	D2ASSERT(ptSkill);
	ptSkill->dwScratchA = 0;
	ptSkill->dwScratchB = 0;
}

DWORD __stdcall SkillsGetNodeScratchC(PTSKILL ptSkill)
{
#line 2623
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchC;
}

DWORD __stdcall SkillsGetNodeScratchD(PTSKILL ptSkill)
{
#line 2632
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchD;
}

DWORD __stdcall SkillsGetNodeScratchE(PTSKILL ptSkill)
{
#line 2641
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchE;
}

DWORD __stdcall SkillsGetNodeScratchF(PTSKILL ptSkill)
{
#line 2650
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchF;
}

void __stdcall SkillsSetNodeScratchC(PTSKILL ptSkill, DWORD dwValue)
{
#line 2659
	D2ASSERT(ptSkill);
	ptSkill->dwScratchC = dwValue;
}

void __stdcall SkillsSetNodeScratchD(PTSKILL ptSkill, DWORD dwValue)
{
#line 2668
	D2ASSERT(ptSkill);
	ptSkill->dwScratchD = dwValue;
}

void __stdcall SkillsSetNodeScratchE(PTSKILL ptSkill, DWORD dwValue)
{
#line 2677
	D2ASSERT(ptSkill);
	ptSkill->dwScratchE = dwValue;
}

void __stdcall SkillsSetNodeScratchF(PTSKILL ptSkill, DWORD dwValue)
{
#line 2686
	D2ASSERT(ptSkill);
	ptSkill->dwScratchF = dwValue;
}

void __stdcall SkillsSetNodeFlags(PTSKILL ptSkill, DWORD dwValue)
{
#line 2695
	D2ASSERT(ptSkill);
	ptSkill->dwFlags = dwValue;
}

DWORD __stdcall SkillsGetNodeFlags(HSKILL hSkill)
{
	if (hSkill)
		return hSkill->dwFlags;
	return 0;
}

int __stdcall SkillsGetTypeReqLevel(int nSkillId)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 2147483647;
	return ptRec->reqlevel;
}

DWORD __stdcall SkillsCalcReqLevel(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLSTXT ptRec;
	PTSKILL ptSkill;
	int nReqLevel;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 2147483647;
	nReqLevel = ptRec->reqlevel;
	ptSkill = SkillsFindByKey(hUnit, nSkillId, -1);
	if (ptSkill != NULL)
		nReqLevel += ptSkill->dwSkillLevel;
	return nReqLevel;
}

static __inline BOOL SkillsTestHasSkill(HUNIT hUnit, PTSKILLSTXT ptRequired)
{
	PTSKILL ptSkills;

	ptSkills = UnitGetFirstSkill(hUnit);
#line 2717
	D2ASSERT(ptSkills);
	do
	{
		if (SkillsNodeRec(ptSkills) == ptRequired)
			return TRUE;
		ptSkills = ptSkills->ptNext;
	} while (ptSkills != NULL);
	return FALSE;
}

int __fastcall SkillsGetLevelByKey(HUNIT hUnit, int nSkillId)
{
	PTSKILL ptSkill;

	if (hUnit == NULL)
		return 0;
	ptSkill = SkillsFindByKey(hUnit, nSkillId, -1);
	return ptSkill == NULL ? 0 : ptSkill->dwSkillLevel;
}

BOOL __stdcall SkillsTestPrerequisites(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLSTXT ptRec;
	PTSKILLSTXT ptRequired;
	int nLevel;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return FALSE;
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	if ((int)SkillsCalcReqLevel(hUnit, nSkillId) > nLevel)
		return FALSE;
	if (ptRec->reqskill1 < 0)
	{
		if ((int)SkillsCalcReqLevel(hUnit, nSkillId) > nLevel)
			return FALSE;
	}
	else
	{
		ptRequired = SkillsGetRec(ptRec->reqskill1);
		if (ptRequired == NULL)
			return FALSE;
		if (!SkillsTestHasSkill(hUnit, ptRequired))
			return FALSE;
		if (SkillsGetLevelByKey(hUnit, ptRec->reqskill1) <= 0)
			return FALSE;
	}
	if (ptRec->reqskill2 >= 0)
	{
		ptRequired = SkillsGetRec(ptRec->reqskill2);
		if (ptRequired == NULL)
			return FALSE;
		if (!SkillsTestHasSkill(hUnit, ptRequired))
			return FALSE;
		if (SkillsGetLevelByKey(hUnit, ptRec->reqskill2) <= 0)
			return FALSE;
	}
	if (ptRec->reqskill3 >= 0)
	{
		ptRequired = SkillsGetRec(ptRec->reqskill3);
		if (ptRequired == NULL)
			return FALSE;
		if (!SkillsTestHasSkill(hUnit, ptRequired))
			return FALSE;
		if (SkillsGetLevelByKey(hUnit, ptRec->reqskill3) <= 0)
			return FALSE;
	}
	return TRUE;
}

BOOL __stdcall SkillsTestStatRequirements(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLSTXT ptRec;
	int nLevel;
	int nValue;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return FALSE;
	if (!SkillsTestFlag(ptRec, SKILLSTXT_FLAG_InGame))
		return FALSE;
	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	if ((int)SkillsCalcReqLevel(hUnit, nSkillId) > nLevel)
		return FALSE;
	nValue = StatsUnitGetValue(hUnit, STATS_STRENGTH, 0);
	if (ptRec->reqstr > nValue)
		return FALSE;
	nValue = StatsUnitGetValue(hUnit, STATS_DEXTERITY, 0);
	if (ptRec->reqdex > nValue)
		return FALSE;
	nValue = StatsUnitGetValue(hUnit, STATS_ENERGY, 0);
	if (ptRec->reqint > nValue)
		return FALSE;
	nValue = StatsUnitGetValue(hUnit, STATS_VITALITY, 0);
	return ptRec->reqvit <= nValue;
}

PTSKILLSTXT __stdcall DataTblsGetSkill(int nSkill);

int __stdcall SkillsCalcParamOneByLevel(DWORD nSkillId, int nLevel) /* FIT: uncalled, linked out; chosen for the fold order, no witness in 1.10; text of 1.03 - 1.09d */
{
	PTSKILLSTXT ptRec;

	ptRec = DataTblsGetSkill(nSkillId);
	if (ptRec != NULL)
		return ptRec->Param[0] + ptRec->Param[1] * (nLevel - 1);
	return 0;
}

int __stdcall SkillsCalcToHitByLevel(HUNIT hUnit, DWORD nSkillId, int nLevel)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	if (ptRec->ToHitCalc != -1)
		return SkillsCalcSkillsFormula(hUnit, ptRec->ToHitCalc, nSkillId, nLevel);
	return ptRec->ToHit + (nLevel - 1) * ptRec->LevToHit;
}

DWORD __stdcall SkillsSumNodeBonus(HUNIT hUnit, DWORD dwKey)
{
	PTSKILL ptSkill;

	if (hUnit != NULL)
	{
		ptSkill = SkillsFindByKeyAnyItem(hUnit, dwKey);
		return ptSkill != NULL ? SkillsReadLevel(hUnit, ptSkill, TRUE) : 0;
	}
	return 0;
}

int __stdcall SkillsCalcManaCost(DWORD nSkillId, int nLevel)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 0;
	return ((nLevel - 1) * ptRec->lvlmana + ptRec->mana) << ptRec->manashift;
}

int __fastcall SkillsCalcLevelSteps(int nLevel, const int *pnSteps)
{
	if (nLevel <= 1 || pnSteps == NULL)
		return 0;
	if (nLevel > 28)
		return (nLevel - 28) * pnSteps[4] + (pnSteps[3] + pnSteps[2]) * 6 + pnSteps[1] * 8 + pnSteps[0] * 7;
	if (nLevel > 22)
		return (nLevel - 22) * pnSteps[3] + pnSteps[2] * 6 + pnSteps[1] * 8 + pnSteps[0] * 7;
	if (nLevel > 16)
		return (nLevel - 16) * pnSteps[2] + pnSteps[1] * 8 + pnSteps[0] * 7;
	if (nLevel > 8)
		return (nLevel - 8) * pnSteps[1] + pnSteps[0] * 7;
	else
		return (nLevel - 1) * pnSteps[0];
}

static __inline int SkillsCalcKick(HUNIT hUnit, BOOL fMin)
{
	int nDamage;

	if (UnitGetType(hUnit) == UNIT_PLAYER)
		nDamage = StatsUnitGetValue(hUnit, STATS_DEXTERITY, 0) + StatsUnitGetValue(hUnit, STATS_STRENGTH, 0) - 20;
	else
		nDamage = StatsUnitGetValue(hUnit, STATS_LEVEL, 0) * 3;
	if (nDamage < 1)
		nDamage = 1;
	if (fMin)
		return nDamage / 4 << 8;
	return nDamage / 3 << 8;
}

int __stdcall SkillsCalcValueA(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fWeapon)
{
	PTSKILLSTXT ptRec;
	HUNIT hWeapon;
	int nDamage;
	int nPercent;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 1;
	if (SkillsTestFlag(ptRec, SKILLSTXT_FLAG_Kick))
		return SkillsCalcKick(hUnit, TRUE);
	nDamage = 0;
	if (ptRec->SrcDam && fWeapon)
	{
		hWeapon = UnitGetActiveWeapon(hUnit, FALSE);
		if (hWeapon != NULL)
		{
			if (INVENTORYTestCanEquipSlot(hUnit, hUnit->ptInventory) == 2)
				nDamage = StatsUnitCalcMinDamage(hWeapon, TRUE);
			else
				nDamage = StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0);
		}
		else
		{
			nDamage = StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0);
		}
		nDamage = nDamage * ptRec->SrcDam / 128;
	}
	nDamage += SkillsCalcLevelSteps(nLevel, ptRec->MinLevDam) + ptRec->MinDam;
	if (ptRec->DmgSymPerCalc != -1)
	{
		nPercent = SkillsCalcSkillsFormula(hUnit, ptRec->DmgSymPerCalc, nSkillId, nLevel);
		if (nPercent)
			nDamage += UnitCalcPercent(nDamage, nPercent, 100);
	}
	return nDamage << ptRec->HitShift;
}

int __stdcall SkillsCalcValueB(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fWeapon)
{
	PTSKILLSTXT ptRec;
	HUNIT hWeapon;
	int nDamage;
	int nPercent;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 2;
	nDamage = 0;
	if (SkillsTestFlag(ptRec, SKILLSTXT_FLAG_Kick))
		return SkillsCalcKick(hUnit, FALSE);
	if (ptRec->SrcDam && fWeapon)
	{
		hWeapon = UnitGetActiveWeapon(hUnit, FALSE);
		if (hWeapon != NULL)
		{
			if (INVENTORYTestCanEquipSlot(hUnit, hUnit->ptInventory) == 2)
				nDamage = StatsUnitCalcMaxDamage(hWeapon, STATS_SECONDARY_MAXDAMAGE);
			else
				nDamage = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE, 0);
		}
		else
		{
			nDamage = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE, 0);
		}
		nDamage = nDamage * ptRec->SrcDam / 128;
	}
	nDamage += SkillsCalcLevelSteps(nLevel, ptRec->MaxLevDam) + ptRec->MaxDam;
	if (ptRec->DmgSymPerCalc != -1)
	{
		nPercent = SkillsCalcSkillsFormula(hUnit, ptRec->DmgSymPerCalc, nSkillId, nLevel);
		if (nPercent)
			nDamage += UnitCalcPercent(nDamage, nPercent, 100);
	}
	return nDamage << ptRec->HitShift;
}

static int __fastcall SkillsCalcMastery(HUNIT hUnit, int eType, int nDamage);

int __stdcall SkillsCalcEMinByLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fMastery)
{
	PTSKILLSTXT ptRec;
	int nDamage;
	int nPercent;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	nDamage = (SkillsCalcLevelSteps(nLevel, ptRec->EMinLev) + ptRec->EMin) << ptRec->HitShift;
	if (ptRec->EDmgSymPerCalc != -1 && (nDamage > 256 || ptRec->EMinLev[0] != 0))
	{
		nPercent = SkillsCalcSkillsFormula(hUnit, ptRec->EDmgSymPerCalc, nSkillId, nLevel);
		if (nPercent)
			nDamage += UnitCalcPercent(nDamage, nPercent, 100);
	}
	if (fMastery && hUnit != NULL)
		nDamage += SkillsCalcMastery(hUnit, ptRec->EType, nDamage);
	return nDamage;
}

static int __fastcall SkillsCalcMastery(HUNIT hUnit, int eType, int nDamage)
{
	int nPercent;

	switch (eType)
	{
	case ELEMENT_FIRE:
		nPercent = StatsUnitGetValue(hUnit, STATS_PASSIVE_FIRE_MASTERY, 0);
		if (nPercent)
			return UnitCalcPercent(nDamage, nPercent, 100);
		break;
	case ELEMENT_LIGHTNING:
		nPercent = StatsUnitGetValue(hUnit, STATS_PASSIVE_LTNG_MASTERY, 0);
		if (nPercent)
			return UnitCalcPercent(nDamage, nPercent, 100);
		break;
	case ELEMENT_COLD:
	case ELEMENT_FREEZE:
		nPercent = StatsUnitGetValue(hUnit, STATS_PASSIVE_COLD_MASTERY, 0);
		if (nPercent)
			return UnitCalcPercent(nDamage, nPercent, 100);
		break;
	case ELEMENT_POISON:
		nPercent = StatsUnitGetValue(hUnit, STATS_PASSIVE_POIS_MASTERY, 0);
		if (nPercent)
			return UnitCalcPercent(nDamage, nPercent, 100);
		break;
	}
	return 0;
}

int __stdcall SkillsCalcEMaxByLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fMastery)
{
	PTSKILLSTXT ptRec;
	int nDamage;
	int nPercent;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	nDamage = (SkillsCalcLevelSteps(nLevel, ptRec->EMaxLev) + ptRec->EMax) << ptRec->HitShift;
	if (ptRec->EDmgSymPerCalc != -1)
	{
		nPercent = SkillsCalcSkillsFormula(hUnit, ptRec->EDmgSymPerCalc, nSkillId, nLevel);
		if (nPercent)
			nDamage += UnitCalcPercent(nDamage, nPercent, 100);
	}
	if (fMastery && hUnit != NULL)
		nDamage += SkillsCalcMastery(hUnit, ptRec->EType, nDamage);
	return nDamage;
}

int __stdcall SkillsCalcELenByLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fMastery)
{
	PTSKILLSTXT ptRec;
	int nLength;
	int nSteps;
	int nPercent;
	const int *pnSteps;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	pnSteps = ptRec->ELevLen;
	if (nLevel > 16)
		nSteps = 7 * pnSteps[0] + 8 * pnSteps[1] + (nLevel - 16) * pnSteps[2];
	else if (nLevel > 8)
		nSteps = 7 * pnSteps[0] + (nLevel - 8) * pnSteps[1];
	else
		nSteps = (nLevel - 1) * pnSteps[0];
	nLength = ptRec->ELen + nSteps;
	if (ptRec->ELenSymPerCalc != -1)
	{
		nPercent = SkillsCalcSkillsFormula(hUnit, ptRec->ELenSymPerCalc, nSkillId, nLevel);
		if (nPercent)
			nLength += UnitCalcPercent(nLength, nPercent, 100);
	}
	return nLength;
}

DWORD __stdcall SkillsNothingZero(DWORD dwUnused)
{
	return 0;
}

int __stdcall SkillsGetTypeCharClass(DWORD nSkillId)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL || ptRec->charclass < 0)
		return NUM_PLAYERCLASS;
	return ptRec->charclass;
}

BOOL __stdcall SkillsGetPlayerClass(DWORD nSkillId, int *pnPlayerClass)
{
#line 3430
	D2ASSERT(pnPlayerClass);
	*pnPlayerClass = SkillsGetTypeCharClass(nSkillId);
	return *pnPlayerClass != NUM_PLAYERCLASS;
}

DWORD __stdcall SkillsGetNodeCount(PTSKILL ptSkill)
{
#line 3473
	D2ASSERT(ptSkill);
	return ptSkill->dwCount;
}

void __stdcall SkillsSetNodeCount(PTSKILL ptSkill, DWORD dwValue)
{
#line 3482
	D2ASSERT(ptSkill);
	ptSkill->dwCount = dwValue;
}

static const DWORD scadwIndexTable[16] =
{
	0, 1, 2, 4, 7, 8, 9, 10, 13, 14, 15, 16, 17, 19, 18, 3,
};
static const DWORD scadwModeTable[20] =
{
	0, 1, 2, 15, 3, 1, 2, 4, 5, 6, 7, 4, 11, 8, 9, 10, 11, 12, 14, 13,
};

int __stdcall SkillsGetModeOfPlayerMode(int nMode, int nClass)
{
	int nMonMode;

	nMonMode = scadwModeTable[nMode];
	for (;;)
	{
		if (MonStats2TestMode(MonStats2GetRec(nClass), nMonMode))
			return nMonMode;
		switch (nMonMode)
		{
		case 1:
			return nMonMode;
		case 15:
			nMonMode = 2;
			break;
		case 9:
		case 10:
		case 11:
			nMonMode = 8;
			break;
		case 5:
		case 7:
			nMonMode = 4;
			break;
		case 6:
			nMonMode = 3;
			break;
		default:
			nMonMode = 1;
			break;
		}
	}
}

static __inline int SkillsGetPlayerModeOfMode(int nClassId, int nMode)
{
	if (nClassId == 6 && nMode == 4)
		return 12;
	return scadwIndexTable[nMode];
}

static __inline PTSTATESTXT SkillsGetStateRec(int nState)
{
	if (nState >= 0 && nState < sgptDataTables->nNumStates)
		return sgptDataTables->ptStatesTxt + nState;
	return NULL;
}

void __stdcall SkillsClearFlagIfMatched(HUNIT hUnit, DWORD *peType, int *pnClass, int *pnMode, const char *pszFile, int nLine)
{
	PTSTATESTXT ptState;
	int nState;
	int i;
	int nPlayer;
	int nMonster;

	if (hUnit == NULL || !UnitReadFlag(hUnit, 8))
		return;
	for (i = 0; i < sgptDataTables->tStatesDisguise.nCount; i++)
	{
		nState = sgptDataTables->tStatesDisguise.pwStates[i];
		if (!StatsGetState(hUnit, nState))
			continue;
		ptState = SkillsGetStateRec(nState);
		if (ptState == NULL)
			continue;
		switch (ptState->gfxtype)
		{
		case 2:
			*peType = UNIT_PLAYER;
			nPlayer = ptState->gfxclass;
			*pnClass = nPlayer;
			if (UnitGetType(hUnit) == UNIT_MONSTER)
				*pnMode = SkillsGetPlayerModeOfMode(nPlayer, *pnMode);
			return;
		case 1:
			*peType = UNIT_MONSTER;
			nMonster = ptState->gfxclass;
			*pnClass = nMonster;
			if (UnitGetType(hUnit) == UNIT_PLAYER)
				*pnMode = SkillsGetModeOfPlayerMode(*pnMode, nMonster);
			return;
		}
	}
}

void __stdcall SkillsUpdateNodeSeed(HUNIT hUnit, DWORD dwMode, DWORD dwKey)
{
	PTSKILL ptSkill;
	int nX;
	DWORD dwValue;

	ptSkill = SkillsFindByKey(hUnit, dwKey, -1);
	if (dwMode != 0)
	{
		dwValue = (UnitGetType(hUnit) << 16) + UnitGetId(hUnit);
	}
	else
	{
		nX = PathGetTargetX(hUnit->ptPath);
		dwValue = nX + 3 * PathGetTargetY(hUnit->ptPath);
	}
	if (SkillsGetNodeScratchC(ptSkill) == dwValue)
		SkillsSetNodeScratchD(ptSkill, SkillsGetNodeScratchD(ptSkill) + 7);
	else
		SkillsSetNodeScratchD(ptSkill, dwValue);
	SkillsSetNodeScratchC(ptSkill, dwValue);
	SeedSet(&hUnit->tSeed, SkillsGetNodeScratchD(ptSkill));
}

DWORD __stdcall SkillsGetNodeRangeForUnit(HUNIT hUnit, HSKILL hSkill)
{
	int nRange;
	int nHand;

	if (hSkill == NULL)
		return 0;
	if (hSkill->ptType == NULL)
		return 0;
	nRange = SkillsNodeRec(hSkill)->range;
	if (nRange == 3)
	{
		nHand = COMPOSITIsRangedAttack(hUnit) ? 2 : 1;
		if (UnitGetType(hUnit) == UNIT_PLAYER && nHand != 1 && StatsUnitTestStateFlag(hUnit, 38))
			return 1;
		return nHand;
	}
	return nRange;
}

static __inline DWORD SkillsTestCorpse(HUNIT hUnit, BOOL fDying)
{
	DWORD dwSelectable;

	dwSelectable = 0;
	if (UnitGetType(hUnit) == UNIT_MONSTER && (UnitGetMode(hUnit) == MONMODE_DEAD || (fDying && UnitGetMode(hUnit) == MONMODE_DEATH)) && !StatsUnitTestStateGroupC(hUnit))
		dwSelectable = MonStats2TestFlag(MonStats2GetRec(UnitGetClass(hUnit)), 7);
	return dwSelectable;
}

BOOL __stdcall SkillsUnitTestGuardF(HUNIT hUnit, DWORD dwGate)
{
	if (!SkillsTestCorpse(hUnit, dwGate))
		return FALSE;
	return MonStatsGetRec(UnitGetClass(hUnit))->nVelocity != 0;
}

BOOL __stdcall SkillsUnitTestGuardD(HUNIT hUnit)
{
	if (!SkillsTestCorpse(hUnit, FALSE))
		return FALSE;
	return UnitTestMonsterSoft(hUnit) != 0;
}

BOOL __stdcall SkillsUnitTestGuardA(HUNIT hUnit)
{
	if (!SkillsTestCorpse(hUnit, FALSE))
		return FALSE;
	return TRUE;
}

BOOL __stdcall SkillsUnitTestGuardE(HUNIT hUnit)
{
	if (!SkillsTestCorpse(hUnit, FALSE))
		return FALSE;
	return UnitTestMonsterSoft(hUnit) != 0;
}

BOOL __stdcall SkillsUnitTestGuardB(HUNIT hUnit)
{
	if (!SkillsTestCorpse(hUnit, FALSE))
		return FALSE;
	return TRUE;
}

BOOL __stdcall SkillsUnitTestGuardC(HUNIT hUnit)
{
	if (!SkillsTestCorpse(hUnit, FALSE))
		return FALSE;
	return TRUE;
}

int __stdcall SkillsGetItemSkillValue(HUNIT hUnit, HUNIT hItem, PTSKILL ptSkill, int nKind, BOOL *pfFound)
{
	STATENTRY atEntries[32];
	PTSKILLSTXT ptRec;
	int nStat;
	int nEntries;
	int nBest;
	int i;

	if (pfFound != NULL)
		*pfFound = FALSE;
	if (ptSkill == NULL)
	{
		ptSkill = UnitGetSkillThirdCached(hUnit);
		if (ptSkill == NULL)
			return 0;
	}
	if (!ITEMSGetTypeThrowable(hItem) || ptSkill == NULL)
		return 0;
	ptRec = SkillsNodeRec(ptSkill);
	if (ptRec == NULL || ptRec->itypea[0] <= 0 || !ITEMSTypeIsA(ptRec->itypea[0], ITEMTYPE_THROWNWEAPON) || ptRec->range != 2)
		return 0;
	switch (nKind)
	{
	case 0:
		nStat = STATS_PASSIVE_MASTERY_THROW_TH;
		break;
	case 1:
		nStat = STATS_PASSIVE_MASTERY_THROW_DMG;
		break;
	case 2:
		nStat = STATS_PASSIVE_MASTERY_THROW_CRIT;
		break;
	default:
		return 0;
	}
	nEntries = StatsUnitGetStatEntries(hUnit, nStat, atEntries, 32);
	nBest = 0;
	for (i = 0; i < nEntries; i++)
	{
		if (ITEMSIsA(hItem, atEntries[i].wLayer) && atEntries[i].nValue > nBest)
			nBest = atEntries[i].nValue;
	}
	if (pfFound != NULL)
		*pfFound = TRUE;
	return nBest;
}

int __stdcall SkillsGetItemSkillValueAny(HUNIT hUnit, HUNIT hItem, PTSKILL ptSkill, int nKind)
{
	STATENTRY atEntries[32];
	BOOL fFound;
	int nStat;
	int nEntries;
	int nBest;
	int i;

	if (hUnit == NULL || hItem == NULL)
		return 0;
	if (ptSkill == NULL)
		ptSkill = UnitGetSkillThirdCached(hUnit);
	fFound = FALSE;
	nBest = SkillsGetItemSkillValue(hUnit, hItem, ptSkill, nKind, &fFound);
	if (fFound)
		return nBest;
	switch (nKind)
	{
	case 0:
		nStat = STATS_PASSIVE_MASTERY_MELEE_TH;
		break;
	case 1:
		nStat = STATS_PASSIVE_MASTERY_MELEE_DMG;
		break;
	case 2:
		nStat = STATS_PASSIVE_MASTERY_MELEE_CRIT;
		break;
	default:
		return 0;
	}
	nEntries = StatsUnitGetStatEntries(hUnit, nStat, atEntries, 32);
	nBest = 0;
	for (i = 0; i < nEntries; i++)
	{
		if (ITEMSIsA(hItem, atEntries[i].wLayer) && atEntries[i].nValue > nBest)
			nBest = atEntries[i].nValue;
	}
	return nBest;
}

int __stdcall SkillsGetDifficultyTableEntry(HUNIT hUnit, int nSkill, int nLevel, int nKind)
{
	PTSKILLSTXT ptRec;
	WORD wMelee;
	WORD wThrow;
	int i;

	ptRec = SkillsGetRec(nSkill);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	switch (nKind)
	{
	case 0:
		wMelee = STATS_PASSIVE_MASTERY_MELEE_TH;
		wThrow = STATS_PASSIVE_MASTERY_THROW_TH;
		break;
	case 1:
		wMelee = STATS_PASSIVE_MASTERY_MELEE_DMG;
		wThrow = STATS_PASSIVE_MASTERY_THROW_DMG;
		break;
	case 2:
		wMelee = STATS_PASSIVE_MASTERY_MELEE_CRIT;
		wThrow = STATS_PASSIVE_MASTERY_THROW_CRIT;
		break;
	default:
		return 0;
	}
	for (i = 0; i < 5; i++)
	{
		if (ptRec->passivestat[i] == wMelee || ptRec->passivestat[i] == wThrow)
			break;
	}
	if (i >= 5)
		return 0;
	return SkillsCalcSkillsFormula(hUnit, ptRec->passivecalc[i], nSkill, nLevel);
}

BOOL __stdcall SkillsAddFieldA(int nX, int nY, int nTargetX, int nTargetY, GAMEROOM *hRoom, DWORD dwPattern)
{
	COLPOINT tFrom;
	COLPOINT tTo;

	tFrom.nX = nX;
	tFrom.nY = nY;
	tTo.nX = nTargetX;
	tTo.nY = nTargetY;
	return !CollisnTestLine(hRoom, &tFrom, &tTo, dwPattern);
}

BOOL __stdcall SkillsAddFieldB(int nX, int nY, HUNIT hTarget, DWORD dwPattern)
{
	return SkillsAddFieldA(nX, nY, UnitReadX(hTarget), UnitReadY(hTarget), UnitGetPathRoom(hTarget), dwPattern);
}

int __stdcall SkillsCalcManaPoints(DWORD nSkillId, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMana;

	ptSkill = SkillsGetRec(nSkillId);
#line 4087
	D2ASSERT(ptSkill);
	nMana = ((nLevel - 1) * ptSkill->lvlmana + ptSkill->mana) << ptSkill->manashift >> 8;
	if (nMana < 0)
		nMana = 0;
	return nMana;
}

int __stdcall SkillsCalcCountPercent(int nCount)
{
	return (100 * (nCount + 1)) / (nCount + 8);
}

int __stdcall SkillsCalcCurveValue(int nLevel, int nMin, int nMax)
{
	int nQ;
	int nResult;

	nQ = (110 * nLevel) / (nLevel + 6);
	nResult = nMin + (nQ * (nMax - nMin)) / 100;
	if (nResult > nMax) return nMax; return nResult;
}

int __stdcall SkillsCalcCurveParamOne(int nLevel, DWORD nSkillId)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	return SkillsCalcCurveValue(nLevel, ptRec->Param[0], ptRec->Param[1]);
}

int __stdcall SkillsCalcCurveParamThree(int nLevel, DWORD nSkillId)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	return SkillsCalcCurveValue(nLevel, ptRec->Param[2], ptRec->Param[3]);
}

int __stdcall SkillsCalcCurveParamFive(int nLevel, DWORD nSkillId)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	return SkillsCalcCurveValue(nLevel, ptRec->Param[4], ptRec->Param[5]);
}

static __inline BOOL SkillsTestSpotOutside(HUNIT hUnit, int nX, int nY)
{
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return FALSE;
	if (DungeonRoomIsTown(hRoom))
		return FALSE;
	return TRUE;
}

BOOL __stdcall SkillsGetFieldPastTarget(HUNIT hUnit, HUNIT hTarget, int *pnX, int *pnY)
{
	GAMEROOM *hRoom;
	int nUnitX;
	int nUnitY;
	int nTargetX;
	int nTargetY;
	int nDistance;
	int nX;
	int nY;
	int nPattern;

	if (hTarget != NULL && UnitTestPositionClear(hUnit, hTarget, 0))
		return FALSE;
	nUnitX = UnitReadX(hUnit);
	nUnitY = UnitReadY(hUnit);
	if (hTarget != NULL)
	{
		nTargetX = UnitReadX(hTarget);
		nTargetY = UnitReadY(hTarget);
	}
	else
	{
		nTargetX = PathGetTargetX(hUnit->ptPath);
		nTargetY = PathGetTargetY(hUnit->ptPath);
	}
	nDistance = UnitUtilGetDistance(hUnit, nTargetX, nTargetY);
	if (nDistance == 0)
		return FALSE;
	nX = 2 * (nTargetX - nUnitX) / nDistance + nTargetX;
	nY = 2 * (nTargetY - nUnitY) / nDistance + nTargetY;
	hRoom = UnitGetPathRoom(hUnit);
#line 4265
	D2ASSERT(hRoom);
	nPattern = PathGetCollisionPatternByUnit(hUnit);
	if (CollisnTestPatternAny(hRoom, nX, nY, nPattern, 7177))
	{
		COLPOINT tSpot;

		tSpot.nX = nTargetX;
		tSpot.nY = nTargetY;
		hRoom = CollisnFindSpawnPointNear(hRoom, &tSpot, UnitGetSizeX(hUnit), 7177, FALSE);
		if (hRoom == NULL)
			return FALSE;
		nX = tSpot.nX;
		nY = tSpot.nY;
	}
	if (!SkillsAddFieldA(UnitReadX(hUnit), UnitReadY(hUnit), nX, nY, hRoom, 2052))
		return FALSE;
	*pnX = nX;
	*pnY = nY;
	if (!SkillsTestSpotOutside(hUnit, nX, nY))
		return FALSE;
	return TRUE;
}

int __stdcall SkillsGetRangedAttackCost(HUNIT hUnit, int *pnLevel)
{
	int nClass;
	int nLevel;

	if (hUnit == NULL)
		return 0;
	if (UnitGetType(hUnit) != UNIT_PLAYER)
	{
		nLevel = StatsGetTotalValue(hUnit, STATS_ITEM_MAGICARROW, 0);
		if (nLevel > 0)
		{
			if (pnLevel != NULL)
				*pnLevel = nLevel;
			return 27;
		}
		nLevel = StatsGetTotalValue(hUnit, STATS_ITEM_EXPLOSIVEARROW, 0);
		if (nLevel > 0)
		{
			if (pnLevel != NULL)
				*pnLevel = nLevel;
			return 41;
		}
		return 0;
	}
	nClass = UnitGetItemFlagsWord(hUnit);
	if (nClass == 1)
	{
		nLevel = StatsGetTotalValue(hUnit, STATS_ITEM_MAGICARROW, 0);
		if (nLevel > 0)
		{
			if (pnLevel != NULL)
				*pnLevel = nLevel;
			return 27;
		}
		nLevel = StatsGetTotalValue(hUnit, STATS_ITEM_EXPLOSIVEARROW, 0);
		if (nLevel > 0)
		{
			if (pnLevel != NULL)
				*pnLevel = nLevel;
			return 41;
		}
		return 0;
	}
	if (nClass == 7)
	{
		nLevel = StatsGetTotalValue(hUnit, STATS_ITEM_MAGICARROW, 0);
		if (nLevel > 0)
		{
			if (pnLevel != NULL)
				*pnLevel = nLevel;
			return 27;
		}
		nLevel = StatsGetTotalValue(hUnit, STATS_ITEM_EXPLOSIVEARROW, 0);
		if (nLevel > 0)
		{
			if (pnLevel != NULL)
				*pnLevel = nLevel;
			return 41;
		}
		return 31;
	}
	return -1;
}

DWORD __stdcall SkillsTestIdFlag(DWORD nSkillId)
{
	PTSKILLSTXT ptRec;

	ptRec = SkillsGetRec(nSkillId);
	if (ptRec == NULL)
		return 0;
	return SkillsTestFlag(ptRec, SKILLSTXT_FLAG_enhanceable);
}

int __stdcall SkillsGetFormLength(HUNIT hUnit)
{
	return 0;
}

int __stdcall SkillsGetFormLifePercent(HUNIT hUnit)
{
	return 0;
}

void __stdcall SkillsSetWolfForm(HUNIT hUnit, PTSTATLIST ptList, int nLevel)
{
}

BOOL __stdcall SkillsEndWolfForm(HUNIT hUnit)
{
	PTSTATLIST ptList;
	short nState;
	int i;

	if (!StatsUnitTestMatchState(hUnit))
		return FALSE;
	for (i = 0; i < sgptDataTables->tStatesDisguise.nCount; i++)
	{
		nState = sgptDataTables->tStatesDisguise.pwStates[i];
		if (StatsGetState(hUnit, nState))
		{
			ptList = StatsFindListByState(hUnit, nState);
			if (ptList != NULL)
			{
				StatsUnitUnlinkList(hUnit, ptList);
				StatsListFree(ptList);
			}
			StatsUnitSetActiveStateBit(hUnit, nState, FALSE);
		}
	}
	return TRUE;
}

void __stdcall SkillsSetBearForm(HUNIT hUnit, PTSTATLIST ptList, int nLevel)
{
}

void __stdcall SkillsEndBearForm(HUNIT hUnit)
{
}

void __stdcall SkillsSetLifeState(HUNIT hUnit, PTSTATLIST ptList, int nPercent)
{
}

void __stdcall SkillsEndLifeState(HUNIT hUnit)
{
}

int __stdcall SkillsGetFirstByClass(int eClass, int nIndex)
{
	if (eClass < 0 || eClass >= NUM_PLAYERCLASS || nIndex < 0 || nIndex >= sgptDataTables->pnClassSkillCount[eClass])
		return -1;
	return sgptDataTables->pnClassSkills[eClass * sgptDataTables->nMaxClassSkills + nIndex];
}

int __stdcall SkillsGetCountByClass(int eClass)
{
	if (eClass < 0 || eClass >= NUM_PLAYERCLASS)
		return 0;
	return sgptDataTables->pnClassSkillCount[eClass];
}

int __stdcall SkillsAdjustAttackRateToForm(HUNIT hPlayer)
{
	HUNIT hItem;
	int nAttackFrames;

	if (UnitGetType(hPlayer) != UNIT_PLAYER || !StatsUnitTestMatchState(hPlayer))
		return 0;
	nAttackFrames = 19;
	hItem = UnitGetActiveWeapon(hPlayer, FALSE);
	if (hItem != NULL)
	{
		nAttackFrames = ITEMSGetAttackFrames(hPlayer, hItem);
		if (nAttackFrames <= 0)
			return 0;
	}
	return (hPlayer->nAnimLength & ~255) / nAttackFrames;
}

int __stdcall SkillsCalcStateDamage(HUNIT hUnit, int nSkill)
{
	PTSTATLIST ptList;
	int nPercent;

	if (!StatsGetState(hUnit, STATE_CONCENTRATION))
		return 0;
	ptList = StatsFindListByState(hUnit, STATE_CONCENTRATION);
	if (ptList == NULL)
		return 0;
	nPercent = StatsListGetValueA(ptList, STATS_DAMAGEPERCENT, 0);
	return nPercent * SkillsReadParam(nSkill, 0) / 8;
}

int __stdcall SkillsCalcMaulValue(int nValue)
{
	return TRUE;
}

int __stdcall SkillsGetMaulBase(DWORD dwUnused)
{
	return TRUE;
}

void __stdcall SkillsCalcKickDamage(HUNIT hUnit, int *pnMin, int *pnMax, int *pnPercent)
{
	PTINVENTORY ptInventory;
	PTITEMSTXT ptItem;
	HUNIT hWeapon;
	HUNIT hSecond;
	HUNIT hBoots;
	int nKick;
	int nMin;
	int nMax;
	int nPercent;
	int nBonus;
	int nHand;
	int nMaxPercent;

	if (hUnit == NULL)
		return;
	nKick = StatsGetTotalValue(hUnit, STATS_ITEM_KICKDAMAGE, 0);
	*pnMin += nKick;
	*pnMax += nKick;
	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return;
	hWeapon = INVENTORYFindEquippedMatch(ptInventory);
	hSecond = NULL;
	if (hWeapon != NULL)
	{
		nHand = ITEMSGetCategory(hWeapon);
		hSecond = INVENTORYGetLocSlot(ptInventory, nHand == 4 ? 5 : 4);
	}
	if (ITEMSIsA(hWeapon, ITEMTYPE_WEAPON) && ITEMSTestEffectsActive(hWeapon) && StatsTestModifying(hWeapon, NULL))
		StatsUnitApplyDye(hUnit, hWeapon, FALSE);
	else
		hWeapon = NULL;
	if (hSecond != NULL && hSecond != hWeapon && ITEMSIsA(hSecond, ITEMTYPE_WEAPON) && ITEMSTestEffectsActive(hSecond) && StatsTestModifying(hSecond, NULL))
		StatsUnitApplyDye(hUnit, hSecond, FALSE);
	hBoots = INVENTORYGetLocSlot(ptInventory, 9);
	if (UnitGetType(hBoots) == UNIT_ITEM)
	{
		ptItem = ItemTblsGetItemStats(UnitGetClass(hBoots));
		if (ptItem != NULL)
		{
			nMin = ptItem->mindam + nKick;
			nMax = ptItem->maxdam + nKick;
			nPercent = 0;
			nBonus = ITEMSGetTypeStrBonus(hBoots);
			if (nBonus)
				nPercent += UnitCalcPercent(StatsUnitGetValue(hUnit, STATS_STRENGTH, 0), nBonus, 100);
			nBonus = ITEMSGetTypeDexBonus(hBoots);
			if (nBonus)
				nPercent += UnitCalcPercent(StatsUnitGetValue(hUnit, STATS_DEXTERITY, 0), nBonus, 100);
			nPercent += StatsUnitGetValue(hUnit, STATS_DAMAGEPERCENT, 0);
			if (nPercent <= -90)
				nPercent = -90;
			nMaxPercent = StatsUnitGetValue(hUnit, STATS_ITEM_MAXDAMAGE_PERCENT, 0);
			if (nMin >= nMax)
				nMax = nMin;
			*pnPercent += nMaxPercent + nPercent;
			*pnMin += nMin;
			*pnMax += nMax;
		}
	}
	if (hWeapon != NULL)
		StatsUnitApplyDye(hUnit, hWeapon, TRUE);
}
