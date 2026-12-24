/* The statement logic of the formula functions and their compile callbacks, the loaders and free functions of skills, states and pet types, the unit names and the experience getters follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DATATBLS\\DataTbls.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "Storm.h"
#include "D2Lang.h"
#include "../UNITS/UnitsLocal.h"
#include "DataTbls.h"
#include "NameToCode.h"
#include <stddef.h>
#include <stdio.h>
#include "../UNITS/UnitRead.h"

DATATABLES sgtDataTables;
extern "C" PTDATATABLES sgptDataTables = &sgtDataTables;
BOOL gbReadBinTables = TRUE;

#define STRING_ID_MISSING 5382
#define NUM_CLASSES 7
#define FORMULA_CODE_STEP 1024
#define MAX_TABLE_ROWS 32767

WORD __fastcall DataTblsFindStringId(char *pszKey)
{
	WORD wStringId;
	Unicode *pString;

	wStringId = StrGetStringIdByKey(pszKey, &pString);
	if (wStringId == 0)
	{
		if (pszKey[0])
			ErrorManagerLog("Couldn't find string hash: %s", pszKey);
		wStringId = STRING_ID_MISSING;
	}
	return wStringId;
}

void __fastcall DataTblsResolveNames(void *pRecords, int nRows, int nStride, int nKeyOffset, int nNameOffset, int nNameLength)
{
	Unicode wszName[512];
	Unicode wszKey[512];
	Unicode wszOpen[16];
	Unicode wszClose[16];
	Unicode *pwszString;
	char *pszKey;
	Unicode *pwszDest;
	int i;

	Unicode::toUnicode(wszOpen, "<", 16);
	Unicode::toUnicode(wszClose, ">", 16);
	for (i = 0; i < nRows; i++)
	{
		pszKey = (char *)pRecords + nKeyOffset;
		pwszDest = (Unicode *)((BYTE *)pRecords + nNameOffset);
		memset(pwszDest, 0, nNameLength);
		pwszString = StrGetStringByKey(pszKey);
		if (pwszString == NULL)
		{
			Unicode::strcpy(wszName, wszOpen);
			Unicode::toUnicode(wszKey, pszKey, nNameLength - 1);
			Unicode::strcat(wszName, wszKey);
			Unicode::strcat(wszName, wszClose);
			Unicode::strncpy(pwszDest, wszName, nNameLength);
		}
		else
			Unicode::strncpy(pwszDest, pwszString, nNameLength);
		pRecords = (BYTE *)pRecords + nStride;
	}
}

DWORD __stdcall DataTblsGetCompCode(int nIndex)
{
	if (nIndex >= sgtDataTables.nNumCompCodes)
		return 0;
	return sgtDataTables.ptCompCodeTxt[nIndex].code;
}

int __stdcall DataTblsGetExpRatio(int nLevel)
{
	if (sgtDataTables.ptExperienceTxt == NULL)
		return 0;
	if (nLevel <= 0)
		return sgtDataTables.ptExperienceTxt[0].ExpRatio;
	if (nLevel > sgtDataTables.ptExperienceTxt[0].Amazon)
		return 0;
	return sgtDataTables.ptExperienceTxt[nLevel + 1].ExpRatio;
}

DWORD __stdcall DataTblsGetExperience(int nClass, int nLevel)
{
	if (nClass < 0 || nClass >= NUM_CLASSES)
		nClass = 0;
	return (&sgtDataTables.ptExperienceTxt[nLevel + 1].Amazon)[nClass];
}

int __stdcall DataTblsGetMaxLevel(int nClass)
{
	if (nClass < 0 || nClass >= NUM_CLASSES)
		nClass = 0;
	return (&sgtDataTables.ptExperienceTxt[0].Amazon)[nClass];
}

int __stdcall DataTblsGetLevelFromExperience(int nClass, DWORD dwExperience)
{
	PTEXPERIENCETXT ptExperience;
	int nMaxLevel;
	int nLevel;

	if (nClass < 0 || nClass >= NUM_CLASSES)
		nClass = 0;
	ptExperience = sgtDataTables.ptExperienceTxt;
	nMaxLevel = DataTblsGetMaxLevel(nClass);
	nLevel = 0;
	while (dwExperience >= (DWORD)(&ptExperience[nLevel + 1].Amazon)[nClass] && nLevel < nMaxLevel)
		nLevel++;
	return nLevel;
}

extern void *__fastcall DataTblsLoadExcelFile(HD2ARCHIVE hArchive, const char *pszName, const char *pszExt, int *pnSize);

void __fastcall DataTblsLoadFormulaCode(HD2ARCHIVE hArchive, const char *pszName, BYTE **ppbCode, int *pnUsed, int *pnSize)
{
	int nFileSize;

	if (sgtDataTables.bCompileTables && *ppbCode)
	{
		char szPath[MAX_PATH];
		FILE *ptFile;

		wsprintfA(szPath, "%s\\%s.bin", "DATA\\GLOBAL\\EXCEL", pszName);
		ptFile = fopen(szPath, "wb");
		if (ptFile)
		{
			fwrite(*ppbCode, *pnUsed, 1, ptFile);
			fclose(ptFile);
		}
#line 627
		D2FREEPOOL(NULL, *ppbCode);
	}
	*ppbCode = (BYTE *)DataTblsLoadExcelFile(hArchive, pszName, ".bin", &nFileSize);
	*pnSize = nFileSize;
	*pnUsed = nFileSize;
}

int __fastcall DataTblsAppendFormulaCode(BYTE **ppbCode, int *pnUsed, int *pnSize, const BYTE *pbCode, int nCodeSize)
{
	int nStart;

	while (*pnUsed + nCodeSize >= *pnSize)
	{
		*pnSize += FORMULA_CODE_STEP;
		if (*pnSize >= 2147483647)
			return 0;
#line 656
		*ppbCode = (BYTE *)ErrorManagerPoolRealloc(NULL, *ppbCode, *pnSize, D2_THIS_FILE, __LINE__, 0);
	}
	nStart = *pnUsed;
	memcpy(*ppbCode + nStart, pbCode, nCodeSize);
	*pnUsed += nCodeSize;
	return nStart;
}

enum
{
	FORMULA_FUNCTION_MIN,
	FORMULA_FUNCTION_MAX,
	FORMULA_FUNCTION_RAND,
	FORMULA_FUNCTION_SKILL,
	FORMULA_FUNCTION_MISS,
	FORMULA_FUNCTION_STAT,
	FORMULA_FUNCTION_SKLVL,
};

int __fastcall DataTblsFindFormulaFunction(const char *pszName)
{
	if (SStrCmpI(pszName, "min", 32) == 0)
		return FORMULA_FUNCTION_MIN;
	if (SStrCmpI(pszName, "max", 32) == 0)
		return FORMULA_FUNCTION_MAX;
	if (SStrCmpI(pszName, "rand", 32) == 0)
		return FORMULA_FUNCTION_RAND;
	if (SStrCmpI(pszName, "skill", 32) == 0)
		return FORMULA_FUNCTION_SKILL;
	if (SStrCmpI(pszName, "miss", 32) == 0)
		return FORMULA_FUNCTION_MISS;
	if (SStrCmpI(pszName, "stat", 32) == 0)
		return FORMULA_FUNCTION_STAT;
	if (SStrCmpI(pszName, "sklvl", 32) == 0)
		return FORMULA_FUNCTION_SKLVL;
	return -1;
}

int __fastcall DataTblsGetFormulaParams(int nFunction)
{
	return nFunction == FORMULA_FUNCTION_SKLVL ? 3 : 2;
}

int __fastcall DataTblsFindFormulaName(const char *pszName, int *pbConst, int nLastOp, int nLastFunction)
{
	DWORD dwCode;
	int nRow;

	if (nLastOp == 1)
	{
		switch (nLastFunction)
		{
		case FORMULA_FUNCTION_SKILL:
			if (sgtDataTables.ptSkillsIndex)
			{
				nRow = ExcelIndexGetIndexFromStr(sgtDataTables.ptSkillsIndex, pszName, 0);
				if (nRow >= 0)
				{
					*pbConst = TRUE;
					return nRow;
				}
			}
			DataTblsNameToCode(pszName, &dwCode);
			nRow = ExcelIndexGetIndexFromCode(sgtDataTables.ptSkillCalcIndex, dwCode, 1);
			*pbConst = FALSE;
			return nRow;
		case FORMULA_FUNCTION_MISS:
			if (sgtDataTables.ptMissilesIndex)
			{
				nRow = ExcelIndexGetIndexFromStr(sgtDataTables.ptMissilesIndex, pszName, 0);
				if (nRow >= 0)
				{
					*pbConst = TRUE;
					return nRow;
				}
			}
			DataTblsNameToCode(pszName, &dwCode);
			nRow = ExcelIndexGetIndexFromCode(sgtDataTables.ptMissCalcIndex, dwCode, 1);
			*pbConst = FALSE;
			return nRow;
		case FORMULA_FUNCTION_STAT:
			if (sgtDataTables.ptItemStatCostIndex)
			{
				nRow = ExcelIndexGetIndexFromStr(sgtDataTables.ptItemStatCostIndex, pszName, 0);
				if (nRow >= 0)
				{
					*pbConst = TRUE;
					return nRow;
				}
			}
			if (SStrCmpI(pszName, "base", 32) == 0)
			{
				*pbConst = FALSE;
				return 1;
			}
			if (SStrCmpI(pszName, "mod", 32) == 0)
			{
				*pbConst = FALSE;
				return 2;
			}
			SStrCmpI(pszName, "accr", 32);
			*pbConst = FALSE;
			return 0;
		case FORMULA_FUNCTION_SKLVL:
			if (sgtDataTables.ptSkillsIndex)
			{
				nRow = ExcelIndexGetIndexFromStr(sgtDataTables.ptSkillsIndex, pszName, 0);
				if (nRow >= 0)
				{
					*pbConst = TRUE;
					return nRow;
				}
			}
			DataTblsNameToCode(pszName, &dwCode);
			nRow = ExcelIndexGetIndexFromCode(sgtDataTables.ptSkillCalcIndex, dwCode, 1);
			*pbConst = FALSE;
			return nRow;
		}
	}
	DataTblsNameToCode(pszName, &dwCode);
	nRow = ExcelIndexGetIndexFromCode(sgtDataTables.ptSkillCalcIndex, dwCode, 1);
	*pbConst = FALSE;
	return nRow;
}

void __fastcall DataTblsCompileSkillsCode(char *pszText, void *pRecord, int nOffset, int nLength, int nRow, int nColumn)
{
	BYTE abCode[FORMULA_CODE_STEP];
	int nCodeSize;

	if (pRecord)
	{
		if (pszText == NULL)
		{
			*(int *)((BYTE *)pRecord + nOffset) = -1;
			return;
		}
		nCodeSize = FogFormulaCompile(pszText, abCode, sizeof(abCode), DataTblsFindFormulaFunction, DataTblsGetFormulaParams, DataTblsFindFormulaName);
		if (nCodeSize <= 0)
		{
			*(int *)((BYTE *)pRecord + nOffset) = -1;
			return;
		}
		*(int *)((BYTE *)pRecord + nOffset) = DataTblsAppendFormulaCode(&sgtDataTables.tSkillsCode.pbCode, &sgtDataTables.tSkillsCode.nUsed, &sgtDataTables.tSkillsCode.nSize, abCode, nCodeSize);
	}
}

void __fastcall DataTblsCompileSkillDescCode(char *pszText, void *pRecord, int nOffset, int nLength, int nRow, int nColumn)
{
	BYTE abCode[FORMULA_CODE_STEP];
	int nCodeSize;

	if (pRecord)
	{
		if (pszText == NULL)
		{
			*(int *)((BYTE *)pRecord + nOffset) = -1;
			return;
		}
		nCodeSize = FogFormulaCompile(pszText, abCode, sizeof(abCode), DataTblsFindFormulaFunction, DataTblsGetFormulaParams, DataTblsFindFormulaName);
		if (nCodeSize <= 0)
		{
			*(int *)((BYTE *)pRecord + nOffset) = -1;
			return;
		}
		*(int *)((BYTE *)pRecord + nOffset) = DataTblsAppendFormulaCode(&sgtDataTables.tSkillDescCode.pbCode, &sgtDataTables.tSkillDescCode.nUsed, &sgtDataTables.tSkillDescCode.nSize, abCode, nCodeSize);
	}
}

static __inline int DataTblsGetClass(PTSKILLSTXT ptSkill)
{
	if (ptSkill->charclass < 0)
		return NUM_CLASSES;
	return ptSkill->charclass;
}

static void sLoadSkills(HD2ARCHIVE hArchive)
{
	struct EXCELINDEX *ptRangeIndex = NULL;
	struct EXCELINDEX *ptMonStatsIndex = NULL;
	struct EXCELINDEX *ptSkillDescIndex = NULL;
	void *pMonStatsNames = NULL;
	void *pSkillDescNames = NULL;
	int i;
	PTSKILLSTXT ptSkill;
	PTPETTYPETXT ptPetType;
	EXCELFIELD tSkillDescDesc[] =
		{
			{"skilldesc", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(SKILLDESCTXT, skilldesc), &sgtDataTables.ptSkillDescIndex},
			{"skillpage", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, skillpage), NULL},
			{"skillrow", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, skillrow), NULL},
			{"skillcolumn", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, skillcolumn), NULL},
			{"ListRow", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, ListRow), NULL},
			{"ListPool", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, ListPool), NULL},
			{"iconcel", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, iconcel), NULL},
			{"str name", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, str_name), DataTblsFindStringId},
			{"str short", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, str_short), DataTblsFindStringId},
			{"str long", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, str_long), DataTblsFindStringId},
			{"str alt", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, str_alt), DataTblsFindStringId},
			{"str mana", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, str_mana), DataTblsFindStringId},
			{"descdam", EXCEL_TYPE_WORD, 0, offsetof(SKILLDESCTXT, descdam), NULL},
			{"descatt", EXCEL_TYPE_WORD, 0, offsetof(SKILLDESCTXT, descatt), NULL},
			{"ddam calc1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, ddam_calc[0]), DataTblsCompileSkillDescCode},
			{"ddam calc2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, ddam_calc[1]), DataTblsCompileSkillDescCode},
			{"p1dmelem", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLDESCTXT, p1dmelem), &sgtDataTables.ptElemTypesIndex},
			{"p1dmmin", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, p1dmmin), DataTblsCompileSkillDescCode},
			{"p1dmmax", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, p1dmmax), DataTblsCompileSkillDescCode},
			{"p2dmelem", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLDESCTXT, p2dmelem), &sgtDataTables.ptElemTypesIndex},
			{"p2dmmin", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, p2dmmin), DataTblsCompileSkillDescCode},
			{"p2dmmax", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, p2dmmax), DataTblsCompileSkillDescCode},
			{"p3dmelem", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLDESCTXT, p3dmelem), &sgtDataTables.ptElemTypesIndex},
			{"p3dmmin", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, p3dmmin), DataTblsCompileSkillDescCode},
			{"p3dmmax", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, p3dmmax), DataTblsCompileSkillDescCode},
			{"descmissile1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLDESCTXT, descmissile[0]), &sgtDataTables.ptMissilesIndex},
			{"descmissile2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLDESCTXT, descmissile[1]), &sgtDataTables.ptMissilesIndex},
			{"descmissile3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLDESCTXT, descmissile[2]), &sgtDataTables.ptMissilesIndex},
			{"descline1", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, descline[0]), NULL},
			{"desctexta1", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctexta[0]), DataTblsFindStringId},
			{"desctextb1", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctextb[0]), DataTblsFindStringId},
			{"desccalca1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalca[0]), DataTblsCompileSkillDescCode},
			{"desccalcb1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalcb[0]), DataTblsCompileSkillDescCode},
			{"descline2", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, descline[1]), NULL},
			{"desctexta2", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctexta[1]), DataTblsFindStringId},
			{"desctextb2", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctextb[1]), DataTblsFindStringId},
			{"desccalca2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalca[1]), DataTblsCompileSkillDescCode},
			{"desccalcb2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalcb[1]), DataTblsCompileSkillDescCode},
			{"descline3", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, descline[2]), NULL},
			{"desctexta3", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctexta[2]), DataTblsFindStringId},
			{"desctextb3", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctextb[2]), DataTblsFindStringId},
			{"desccalca3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalca[2]), DataTblsCompileSkillDescCode},
			{"desccalcb3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalcb[2]), DataTblsCompileSkillDescCode},
			{"descline4", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, descline[3]), NULL},
			{"desctexta4", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctexta[3]), DataTblsFindStringId},
			{"desctextb4", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctextb[3]), DataTblsFindStringId},
			{"desccalca4", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalca[3]), DataTblsCompileSkillDescCode},
			{"desccalcb4", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalcb[3]), DataTblsCompileSkillDescCode},
			{"descline5", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, descline[4]), NULL},
			{"desctexta5", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctexta[4]), DataTblsFindStringId},
			{"desctextb5", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctextb[4]), DataTblsFindStringId},
			{"desccalca5", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalca[4]), DataTblsCompileSkillDescCode},
			{"desccalcb5", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalcb[4]), DataTblsCompileSkillDescCode},
			{"descline6", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, descline[5]), NULL},
			{"desctexta6", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctexta[5]), DataTblsFindStringId},
			{"desctextb6", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, desctextb[5]), DataTblsFindStringId},
			{"desccalca6", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalca[5]), DataTblsCompileSkillDescCode},
			{"desccalcb6", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, desccalcb[5]), DataTblsCompileSkillDescCode},
			{"dsc2line1", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc2line[0]), NULL},
			{"dsc2texta1", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc2texta[0]), DataTblsFindStringId},
			{"dsc2textb1", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc2textb[0]), DataTblsFindStringId},
			{"dsc2calca1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc2calca[0]), DataTblsCompileSkillDescCode},
			{"dsc2calcb1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc2calcb[0]), DataTblsCompileSkillDescCode},
			{"dsc2line2", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc2line[1]), NULL},
			{"dsc2texta2", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc2texta[1]), DataTblsFindStringId},
			{"dsc2textb2", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc2textb[1]), DataTblsFindStringId},
			{"dsc2calca2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc2calca[1]), DataTblsCompileSkillDescCode},
			{"dsc2calcb2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc2calcb[1]), DataTblsCompileSkillDescCode},
			{"dsc2line3", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc2line[2]), NULL},
			{"dsc2texta3", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc2texta[2]), DataTblsFindStringId},
			{"dsc2textb3", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc2textb[2]), DataTblsFindStringId},
			{"dsc2calca3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc2calca[2]), DataTblsCompileSkillDescCode},
			{"dsc2calcb3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc2calcb[2]), DataTblsCompileSkillDescCode},
			{"dsc2line4", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc2line[3]), NULL},
			{"dsc2texta4", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc2texta[3]), DataTblsFindStringId},
			{"dsc2textb4", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc2textb[3]), DataTblsFindStringId},
			{"dsc2calca4", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc2calca[3]), DataTblsCompileSkillDescCode},
			{"dsc2calcb4", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc2calcb[3]), DataTblsCompileSkillDescCode},
			{"dsc3line1", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc3line[0]), NULL},
			{"dsc3texta1", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3texta[0]), DataTblsFindStringId},
			{"dsc3textb1", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3textb[0]), DataTblsFindStringId},
			{"dsc3calca1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calca[0]), DataTblsCompileSkillDescCode},
			{"dsc3calcb1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calcb[0]), DataTblsCompileSkillDescCode},
			{"dsc3line2", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc3line[1]), NULL},
			{"dsc3texta2", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3texta[1]), DataTblsFindStringId},
			{"dsc3textb2", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3textb[1]), DataTblsFindStringId},
			{"dsc3calca2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calca[1]), DataTblsCompileSkillDescCode},
			{"dsc3calcb2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calcb[1]), DataTblsCompileSkillDescCode},
			{"dsc3line3", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc3line[2]), NULL},
			{"dsc3texta3", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3texta[2]), DataTblsFindStringId},
			{"dsc3textb3", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3textb[2]), DataTblsFindStringId},
			{"dsc3calca3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calca[2]), DataTblsCompileSkillDescCode},
			{"dsc3calcb3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calcb[2]), DataTblsCompileSkillDescCode},
			{"dsc3line4", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc3line[3]), NULL},
			{"dsc3texta4", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3texta[3]), DataTblsFindStringId},
			{"dsc3textb4", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3textb[3]), DataTblsFindStringId},
			{"dsc3calca4", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calca[3]), DataTblsCompileSkillDescCode},
			{"dsc3calcb4", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calcb[3]), DataTblsCompileSkillDescCode},
			{"dsc3line5", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc3line[4]), NULL},
			{"dsc3texta5", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3texta[4]), DataTblsFindStringId},
			{"dsc3textb5", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3textb[4]), DataTblsFindStringId},
			{"dsc3calca5", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calca[4]), DataTblsCompileSkillDescCode},
			{"dsc3calcb5", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calcb[4]), DataTblsCompileSkillDescCode},
			{"dsc3line6", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc3line[5]), NULL},
			{"dsc3texta6", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3texta[5]), DataTblsFindStringId},
			{"dsc3textb6", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3textb[5]), DataTblsFindStringId},
			{"dsc3calca6", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calca[5]), DataTblsCompileSkillDescCode},
			{"dsc3calcb6", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calcb[5]), DataTblsCompileSkillDescCode},
			{"dsc3line7", EXCEL_TYPE_BYTE, 0, offsetof(SKILLDESCTXT, dsc3line[6]), NULL},
			{"dsc3texta7", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3texta[6]), DataTblsFindStringId},
			{"dsc3textb7", EXCEL_TYPE_CALLWORD, 0, offsetof(SKILLDESCTXT, dsc3textb[6]), DataTblsFindStringId},
			{"dsc3calca7", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calca[6]), DataTblsCompileSkillDescCode},
			{"dsc3calcb7", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLDESCTXT, dsc3calcb[6]), DataTblsCompileSkillDescCode},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	EXCELFIELD tSkillsDesc[] =
		{
			{"skill", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(SKILLSTXT, skill), &sgtDataTables.ptSkillsIndex},
			{"charclass", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLSTXT, charclass), &sgtDataTables.ptPlayerClassIndex},
			{"skilldesc", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, skilldesc), &ptSkillDescIndex},
			{"srvstfunc", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, srvstfunc), NULL},
			{"srvdofunc", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, srvdofunc), NULL},
			{"srvprgfunc1", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, srvprgfunc[0]), NULL},
			{"srvprgfunc2", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, srvprgfunc[1]), NULL},
			{"srvprgfunc3", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, srvprgfunc[2]), NULL},
			{"prgcalc1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, prgcalc[0]), DataTblsCompileSkillsCode},
			{"prgcalc2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, prgcalc[1]), DataTblsCompileSkillsCode},
			{"prgcalc3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, prgcalc[2]), DataTblsCompileSkillsCode},
			{"prgdam", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, prgdam), NULL},
			{"srvmissile", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, srvmissile), &sgtDataTables.ptMissilesIndex},
			{"srvmissilea", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, srvmissilea), &sgtDataTables.ptMissilesIndex},
			{"srvmissileb", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, srvmissileb), &sgtDataTables.ptMissilesIndex},
			{"srvmissilec", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, srvmissilec), &sgtDataTables.ptMissilesIndex},
			{"srvoverlay", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, srvoverlay), &sgtDataTables.ptOverlayIndex},
			{"lob", EXCEL_TYPE_BIT, 1, offsetof(SKILLSTXT, abFlags), NULL},
			{"decquant", EXCEL_TYPE_BIT, 0, offsetof(SKILLSTXT, abFlags), NULL},
			{"immediate", EXCEL_TYPE_BIT, 15, offsetof(SKILLSTXT, abFlags), NULL},
			{"aurafilter", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, aurafilter), NULL},
			{"aurastate", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, aurastate), &sgtDataTables.ptStatesIndex},
			{"auratargetstate", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, auratargetstate), &sgtDataTables.ptStatesIndex},
			{"auralencalc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, auralencalc), DataTblsCompileSkillsCode},
			{"aurarangecalc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, aurarangecalc), DataTblsCompileSkillsCode},
			{"aurastat1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, aurastat[0]), &sgtDataTables.ptItemStatCostIndex},
			{"aurastatcalc1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, aurastatcalc[0]), DataTblsCompileSkillsCode},
			{"aurastat2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, aurastat[1]), &sgtDataTables.ptItemStatCostIndex},
			{"aurastatcalc2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, aurastatcalc[1]), DataTblsCompileSkillsCode},
			{"aurastat3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, aurastat[2]), &sgtDataTables.ptItemStatCostIndex},
			{"aurastatcalc3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, aurastatcalc[2]), DataTblsCompileSkillsCode},
			{"aurastat4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, aurastat[3]), &sgtDataTables.ptItemStatCostIndex},
			{"aurastatcalc4", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, aurastatcalc[3]), DataTblsCompileSkillsCode},
			{"aurastat5", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, aurastat[4]), &sgtDataTables.ptItemStatCostIndex},
			{"aurastatcalc5", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, aurastatcalc[4]), DataTblsCompileSkillsCode},
			{"aurastat6", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, aurastat[5]), &sgtDataTables.ptItemStatCostIndex},
			{"aurastatcalc6", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, aurastatcalc[5]), DataTblsCompileSkillsCode},
			{"auraevent1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, auraevent[0]), &sgtDataTables.ptEventsIndex},
			{"auraeventfunc1", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, auraeventfunc[0]), NULL},
			{"auraevent2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, auraevent[1]), &sgtDataTables.ptEventsIndex},
			{"auraeventfunc2", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, auraeventfunc[1]), NULL},
			{"auraevent3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, auraevent[2]), &sgtDataTables.ptEventsIndex},
			{"auraeventfunc3", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, auraeventfunc[2]), NULL},
			{"auratgtevent", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, auratgtevent), &sgtDataTables.ptEventsIndex},
			{"auratgteventfunc", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, auratgteventfunc), NULL},
			{"passivestate", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, passivestate), &sgtDataTables.ptStatesIndex},
			{"passiveitype", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, passiveitype), &sgtDataTables.ptItemTypesIndex},
			{"passivestat1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, passivestat[0]), &sgtDataTables.ptItemStatCostIndex},
			{"passivecalc1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, passivecalc[0]), DataTblsCompileSkillsCode},
			{"passivestat2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, passivestat[1]), &sgtDataTables.ptItemStatCostIndex},
			{"passivecalc2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, passivecalc[1]), DataTblsCompileSkillsCode},
			{"passivestat3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, passivestat[2]), &sgtDataTables.ptItemStatCostIndex},
			{"passivecalc3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, passivecalc[2]), DataTblsCompileSkillsCode},
			{"passivestat4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, passivestat[3]), &sgtDataTables.ptItemStatCostIndex},
			{"passivecalc4", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, passivecalc[3]), DataTblsCompileSkillsCode},
			{"passivestat5", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, passivestat[4]), &sgtDataTables.ptItemStatCostIndex},
			{"passivecalc5", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, passivecalc[4]), DataTblsCompileSkillsCode},
			{"passiveevent", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, passiveevent), &sgtDataTables.ptEventsIndex},
			{"passiveeventfunc", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, passiveeventfunc), NULL},
			{"summon", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, summon), &ptMonStatsIndex},
			{"pettype", EXCEL_TYPE_NAMETOBYTE, 0, offsetof(SKILLSTXT, pettype), &sgtDataTables.ptPetTypeIndex},
			{"summode", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLSTXT, summode), &sgtDataTables.ptMonModeIndex},
			{"petmax", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, petmax), DataTblsCompileSkillsCode},
			{"sumskill1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, sumskill[0]), &sgtDataTables.ptSkillsIndex},
			{"sumsk1calc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, sumsk1calc), DataTblsCompileSkillsCode},
			{"sumskill2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, sumskill[1]), &sgtDataTables.ptSkillsIndex},
			{"sumsk2calc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, sumsk2calc), DataTblsCompileSkillsCode},
			{"sumskill3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, sumskill[2]), &sgtDataTables.ptSkillsIndex},
			{"sumsk3calc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, sumsk3calc), DataTblsCompileSkillsCode},
			{"sumskill4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, sumskill[3]), &sgtDataTables.ptSkillsIndex},
			{"sumsk4calc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, sumsk4calc), DataTblsCompileSkillsCode},
			{"sumskill5", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, sumskill[4]), &sgtDataTables.ptSkillsIndex},
			{"sumsk5calc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, sumsk5calc), DataTblsCompileSkillsCode},
			{"sumumod", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, sumumod), NULL},
			{"sumoverlay", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, sumoverlay), &sgtDataTables.ptOverlayIndex},
			{"cltmissile", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, cltmissile), &sgtDataTables.ptMissilesIndex},
			{"cltmissilea", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, cltmissilea), &sgtDataTables.ptMissilesIndex},
			{"cltmissileb", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, cltmissileb), &sgtDataTables.ptMissilesIndex},
			{"cltmissilec", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, cltmissilec), &sgtDataTables.ptMissilesIndex},
			{"cltmissiled", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, cltmissiled), &sgtDataTables.ptMissilesIndex},
			{"cltstfunc", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, cltstfunc), NULL},
			{"cltdofunc", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, cltdofunc), NULL},
			{"cltprgfunc1", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, cltprgfunc[0]), NULL},
			{"cltprgfunc2", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, cltprgfunc[1]), NULL},
			{"cltprgfunc3", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, cltprgfunc[2]), NULL},
			{"stsuccessonly", EXCEL_TYPE_BIT, 12, offsetof(SKILLSTXT, abFlags), NULL},
			{"stsound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, stsound), &sgtDataTables.ptSoundsIndex},
			{"stsoundclass", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, stsoundclass), &sgtDataTables.ptSoundsIndex},
			{"stsounddelay", EXCEL_TYPE_BIT, 13, offsetof(SKILLSTXT, abFlags), NULL},
			{"weaponsnd", EXCEL_TYPE_BIT, 14, offsetof(SKILLSTXT, abFlags), NULL},
			{"dosound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, dosound), &sgtDataTables.ptSoundsIndex},
			{"dosound a", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, dosound_a), &sgtDataTables.ptSoundsIndex},
			{"dosound b", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, dosound_b), &sgtDataTables.ptSoundsIndex},
			{"tgtsound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, tgtsound), &sgtDataTables.ptSoundsIndex},
			{"tgtoverlay", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, tgtoverlay), &sgtDataTables.ptOverlayIndex},
			{"castoverlay", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, castoverlay), &sgtDataTables.ptOverlayIndex},
			{"cltoverlaya", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, cltoverlaya), &sgtDataTables.ptOverlayIndex},
			{"cltoverlayb", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, cltoverlayb), &sgtDataTables.ptOverlayIndex},
			{"prgsound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, prgsound), &sgtDataTables.ptSoundsIndex},
			{"prgoverlay", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, prgoverlay), &sgtDataTables.ptOverlayIndex},
			{"cltcalc1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, cltcalc[0]), DataTblsCompileSkillsCode},
			{"cltcalc2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, cltcalc[1]), DataTblsCompileSkillsCode},
			{"cltcalc3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, cltcalc[2]), DataTblsCompileSkillsCode},
			{"warp", EXCEL_TYPE_BIT, 38, offsetof(SKILLSTXT, abFlags), NULL},
			{"anim", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLSTXT, anim), &sgtDataTables.ptPlrModeIndex},
			{"seqtrans", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLSTXT, seqtrans), &sgtDataTables.ptPlrModeIndex},
			{"monanim", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLSTXT, monanim), &sgtDataTables.ptMonModeIndex},
			{"seqnum", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, seqnum), NULL},
			{"seqinput", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, seqinput), NULL},
			{"range", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLSTXT, range), &ptRangeIndex},
			{"weapsel", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, weapsel), NULL},
			{"itypea1", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, itypea[0]), &sgtDataTables.ptItemTypesIndex},
			{"itypea2", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, itypea[1]), &sgtDataTables.ptItemTypesIndex},
			{"itypea3", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, itypea[2]), &sgtDataTables.ptItemTypesIndex},
			{"etypea1", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, etypea[0]), &sgtDataTables.ptItemTypesIndex},
			{"etypea2", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, etypea[1]), &sgtDataTables.ptItemTypesIndex},
			{"itypeb1", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, itypeb[0]), &sgtDataTables.ptItemTypesIndex},
			{"itypeb2", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, itypeb[1]), &sgtDataTables.ptItemTypesIndex},
			{"itypeb3", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, itypeb[2]), &sgtDataTables.ptItemTypesIndex},
			{"etypeb1", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, etypeb[0]), &sgtDataTables.ptItemTypesIndex},
			{"etypeb2", EXCEL_TYPE_CODETOWORD, 0, offsetof(SKILLSTXT, etypeb[1]), &sgtDataTables.ptItemTypesIndex},
			{"maxlvl", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, maxlvl), NULL},
			{"progressive", EXCEL_TYPE_BIT, 2, offsetof(SKILLSTXT, abFlags), NULL},
			{"finishing", EXCEL_TYPE_BIT, 3, offsetof(SKILLSTXT, abFlags), NULL},
			{"prgstack", EXCEL_TYPE_BIT, 7, offsetof(SKILLSTXT, abFlags), NULL},
			{"InTown", EXCEL_TYPE_BIT, 8, offsetof(SKILLSTXT, abFlags), NULL},
			{"ResultFlags", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, ResultFlags), NULL},
			{"HitFlags", EXCEL_TYPE_INT, 0, offsetof(SKILLSTXT, HitFlags), NULL},
			{"HitClass", EXCEL_TYPE_INT, 0, offsetof(SKILLSTXT, HitClass), NULL},
			{"Kick", EXCEL_TYPE_BIT, 9, offsetof(SKILLSTXT, abFlags), NULL},
			{"passive", EXCEL_TYPE_BIT, 4, offsetof(SKILLSTXT, abFlags), NULL},
			{"aura", EXCEL_TYPE_BIT, 5, offsetof(SKILLSTXT, abFlags), NULL},
			{"periodic", EXCEL_TYPE_BIT, 6, offsetof(SKILLSTXT, abFlags), NULL},
			{"perdelay", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, perdelay), DataTblsCompileSkillsCode},
			{"general", EXCEL_TYPE_BIT, 35, offsetof(SKILLSTXT, abFlags), NULL},
			{"scroll", EXCEL_TYPE_BIT, 36, offsetof(SKILLSTXT, abFlags), NULL},
			{"ItemEffect", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, itemeffect), NULL},
			{"ItemCltEffect", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, ItemCltEffect), NULL},
			{"ItemTgtDo", EXCEL_TYPE_BIT, 29, offsetof(SKILLSTXT, abFlags), NULL},
			{"ItemCheckStart", EXCEL_TYPE_BIT, 33, offsetof(SKILLSTXT, abFlags), NULL},
			{"ItemCltCheckStart", EXCEL_TYPE_BIT, 34, offsetof(SKILLSTXT, abFlags), NULL},
			{"ItemTarget", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, ItemTarget), NULL},
			{"ItemCastSound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, ItemCastSound), &sgtDataTables.ptSoundsIndex},
			{"ItemCastOverlay", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, ItemCastOverlay), &sgtDataTables.ptOverlayIndex},
			{"InGame", EXCEL_TYPE_BIT, 10, offsetof(SKILLSTXT, abFlags), NULL},
			{"lineofsight", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, LineOfSight), NULL},
			{"attackrank", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, AttackRank), NULL},
			{"noammo", EXCEL_TYPE_BIT, 16, offsetof(SKILLSTXT, abFlags), NULL},
			{"enhanceable", EXCEL_TYPE_BIT, 17, offsetof(SKILLSTXT, abFlags), NULL},
			{"durability", EXCEL_TYPE_BIT, 18, offsetof(SKILLSTXT, abFlags), NULL},
			{"UseAttackRate", EXCEL_TYPE_BIT, 19, offsetof(SKILLSTXT, abFlags), NULL},
			{"SelectProc", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, SelectProc), NULL},
			{"TargetableOnly", EXCEL_TYPE_BIT, 20, offsetof(SKILLSTXT, abFlags), NULL},
			{"SearchEnemyXY", EXCEL_TYPE_BIT, 21, offsetof(SKILLSTXT, abFlags), NULL},
			{"SearchEnemyNear", EXCEL_TYPE_BIT, 22, offsetof(SKILLSTXT, abFlags), NULL},
			{"SearchOpenXY", EXCEL_TYPE_BIT, 23, offsetof(SKILLSTXT, abFlags), NULL},
			{"TargetCorpse", EXCEL_TYPE_BIT, 24, offsetof(SKILLSTXT, abFlags), NULL},
			{"TargetPet", EXCEL_TYPE_BIT, 25, offsetof(SKILLSTXT, abFlags), NULL},
			{"TargetAlly", EXCEL_TYPE_BIT, 26, offsetof(SKILLSTXT, abFlags), NULL},
			{"TargetItem", EXCEL_TYPE_BIT, 27, offsetof(SKILLSTXT, abFlags), NULL},
			{"AttackNoMana", EXCEL_TYPE_BIT, 28, offsetof(SKILLSTXT, abFlags), NULL},
			{"leftskill", EXCEL_TYPE_BIT, 30, offsetof(SKILLSTXT, abFlags), NULL},
			{"interrupt", EXCEL_TYPE_BIT, 31, offsetof(SKILLSTXT, abFlags), NULL},
			{"TgtPlaceCheck", EXCEL_TYPE_BIT, 32, offsetof(SKILLSTXT, abFlags), NULL},
			{"repeat", EXCEL_TYPE_BIT, 11, offsetof(SKILLSTXT, abFlags), NULL},
			{"skpoints", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, skpoints), DataTblsCompileSkillsCode},
			{"reqlevel", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, reqlevel), NULL},
			{"reqstr", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, reqstr), NULL},
			{"reqdex", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, reqdex), NULL},
			{"reqint", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, reqint), NULL},
			{"reqvit", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, reqvit), NULL},
			{"reqskill1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, reqskill1), &sgtDataTables.ptSkillsIndex},
			{"reqskill2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, reqskill2), &sgtDataTables.ptSkillsIndex},
			{"reqskill3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, reqskill3), &sgtDataTables.ptSkillsIndex},
			{"delay", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, Delay), DataTblsCompileSkillsCode},
			{"usemanaondo", EXCEL_TYPE_BIT, 37, offsetof(SKILLSTXT, abFlags), NULL},
			{"startmana", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, startmana), NULL},
			{"minmana", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, minmana), NULL},
			{"manashift", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, manashift), NULL},
			{"mana", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, mana), NULL},
			{"lvlmana", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, lvlmana), NULL},
			{"Param1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[0]), NULL},
			{"Param2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[1]), NULL},
			{"Param3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[2]), NULL},
			{"Param4", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[3]), NULL},
			{"Param5", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[4]), NULL},
			{"Param6", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[5]), NULL},
			{"Param7", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[6]), NULL},
			{"Param8", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[7]), NULL},
			{"calc1", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, calc[0]), DataTblsCompileSkillsCode},
			{"calc2", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, calc[1]), DataTblsCompileSkillsCode},
			{"calc3", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, calc[2]), DataTblsCompileSkillsCode},
			{"calc4", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, calc[3]), DataTblsCompileSkillsCode},
			{"ToHit", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ToHit), NULL},
			{"LevToHit", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, LevToHit), NULL},
			{"ToHitCalc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, ToHitCalc), DataTblsCompileSkillsCode},
			{"HitShift", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, HitShift), NULL},
			{"SrcDam", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, SrcDam), NULL},
			{"MinDam", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MinDam), NULL},
			{"MinLevDam1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MinLevDam[0]), NULL},
			{"MinLevDam2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MinLevDam[1]), NULL},
			{"MinLevDam3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MinLevDam[2]), NULL},
			{"MinLevDam4", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MinLevDam[3]), NULL},
			{"MinLevDam5", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MinLevDam[4]), NULL},
			{"MaxDam", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MaxDam), NULL},
			{"MaxLevDam1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MaxLevDam[0]), NULL},
			{"MaxLevDam2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MaxLevDam[1]), NULL},
			{"MaxLevDam3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MaxLevDam[2]), NULL},
			{"MaxLevDam4", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MaxLevDam[3]), NULL},
			{"MaxLevDam5", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MaxLevDam[4]), NULL},
			{"DmgSymPerCalc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, DmgSymPerCalc), DataTblsCompileSkillsCode},
			{"EType", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLSTXT, EType), &sgtDataTables.ptElemTypesIndex},
			{"EMin", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMin), NULL},
			{"EMinLev1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMinLev[0]), NULL},
			{"EMinLev2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMinLev[1]), NULL},
			{"EMinLev3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMinLev[2]), NULL},
			{"EMinLev4", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMinLev[3]), NULL},
			{"EMinLev5", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMinLev[4]), NULL},
			{"EMax", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMax), NULL},
			{"EMaxLev1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMaxLev[0]), NULL},
			{"EMaxLev2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMaxLev[1]), NULL},
			{"EMaxLev3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMaxLev[2]), NULL},
			{"EMaxLev4", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMaxLev[3]), NULL},
			{"EMaxLev5", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMaxLev[4]), NULL},
			{"EDmgSymPerCalc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, EDmgSymPerCalc), DataTblsCompileSkillsCode},
			{"ELen", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELen), NULL},
			{"ELevLen1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELevLen[0]), NULL},
			{"ELevLen2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELevLen[1]), NULL},
			{"ELevLen3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELevLen[2]), NULL},
			{"ELenSymPerCalc", EXCEL_TYPE_FORMULA, 0, offsetof(SKILLSTXT, ELenSymPerCalc), DataTblsCompileSkillsCode},
			{"restrict", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, restrict), NULL},
			{"state1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, state[0]), &sgtDataTables.ptStatesIndex},
			{"state2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, state[1]), &sgtDataTables.ptStatesIndex},
			{"state3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SKILLSTXT, state[2]), &sgtDataTables.ptStatesIndex},
			{"aitype", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, aitype), NULL},
			{"aibonus", EXCEL_TYPE_WORD, 0, offsetof(SKILLSTXT, aibonus), NULL},
			{"cost mult", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, cost_mult), NULL},
			{"cost add", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, cost_add), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	if (sgtDataTables.bCompileTables)
	{
		int nRows;

#line 1309
		ptRangeIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		ExcelIndexAddCode(ptRangeIndex, 'enon');
		ExcelIndexAddCode(ptRangeIndex, ' h2h');
		ExcelIndexAddCode(ptRangeIndex, ' gnr');
		ExcelIndexAddCode(ptRangeIndex, 'htob');
		ExcelIndexAddCode(ptRangeIndex, ' col');
		EXCELFIELD tMonStatsNamesDesc[] =
			{
				{"Id", EXCEL_TYPE_ADDNAMEWORD, 0, 0, &ptMonStatsIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 1322
		ptMonStatsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		pMonStatsNames = DataTblsAllocAndTokenize(hArchive, "monstats", tMonStatsNamesDesc, &nRows, sizeof(short));
		EXCELFIELD tSkillDescNamesDesc[] =
			{
				{"skilldesc", EXCEL_TYPE_ADDNAMEWORD, 0, 0, &ptSkillDescIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 1331
		ptSkillDescIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		pSkillDescNames = DataTblsAllocAndTokenize(hArchive, "skilldesc", tSkillDescNamesDesc, &nRows, sizeof(short));
	}
#line 1338
	sgtDataTables.ptSkillsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptSkillsTxt = (PTSKILLSTXT)DataTblsAllocAndTokenize(hArchive, "skills", tSkillsDesc, &sgtDataTables.nNumSkills, sizeof(SKILLSTXT));
	if (sgtDataTables.nNumSkills >= MAX_TABLE_ROWS)
#line 1340
		ErrorManagerWarn("Skills table exceeded maximum number of entries.", D2_THIS_FILE, __LINE__);
	sgtDataTables.nNumPassiveSkills = 0;
#line 1344
	sgtDataTables.ptSkillDescIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptSkillDescTxt = (PTSKILLDESCTXT)DataTblsAllocAndTokenize(hArchive, "skilldesc", tSkillDescDesc, &sgtDataTables.nNumSkillDescs, sizeof(SKILLDESCTXT));
	if (sgtDataTables.nNumSkillDescs >= MAX_TABLE_ROWS)
#line 1346
		ErrorManagerWarn("SkillDesc table exceeded maximum number of entries.", D2_THIS_FILE, __LINE__);
	if (sgtDataTables.bCompileTables)
	{
		ExcelIndexFree(ptRangeIndex);
		ExcelIndexFree(ptMonStatsIndex);
		DataTblsFreeBlock(pMonStatsNames);
		ExcelIndexFree(ptSkillDescIndex);
		DataTblsFreeBlock(pSkillDescNames);
	}
	DataTblsLoadFormulaCode(hArchive, "skillscode", &sgtDataTables.tSkillsCode.pbCode, &sgtDataTables.tSkillsCode.nUsed, &sgtDataTables.tSkillsCode.nSize);
	DataTblsLoadFormulaCode(hArchive, "skilldesccode", &sgtDataTables.tSkillDescCode.pbCode, &sgtDataTables.tSkillDescCode.nUsed, &sgtDataTables.tSkillDescCode.nSize);
#line 1364
	sgtDataTables.pnClassSkillCount = (int *)D2ALLOCPOOL(NULL, NUM_CLASSES * sizeof(int));
	memset(sgtDataTables.pnClassSkillCount, 0, NUM_CLASSES * sizeof(int));
	for (i = 0; i < sgtDataTables.nNumSkills; i++)
	{
		ptSkill = &sgtDataTables.ptSkillsTxt[i];
		if (DataTblsGetClass(ptSkill) < NUM_CLASSES)
			sgtDataTables.pnClassSkillCount[ptSkill->charclass]++;
		if (ptSkill->passivestate >= 0)
			sgtDataTables.nNumPassiveSkills++;
	}
	sgtDataTables.nMaxClassSkills = 0;
	for (i = 0; i < NUM_CLASSES; i++)
	{
		if (sgtDataTables.pnClassSkillCount[i] > sgtDataTables.nMaxClassSkills)
			sgtDataTables.nMaxClassSkills = sgtDataTables.pnClassSkillCount[i];
	}
#line 1396
	sgtDataTables.pnClassSkills = (short *)D2ALLOCPOOL(NULL, sgtDataTables.nMaxClassSkills * NUM_CLASSES * sizeof(short));
	memset(sgtDataTables.pnClassSkills, 0, sgtDataTables.nMaxClassSkills * NUM_CLASSES * sizeof(short));
	memset(sgtDataTables.pnClassSkillCount, 0, NUM_CLASSES * sizeof(int));
#line 1400
	sgtDataTables.pnPassiveSkills = (short *)D2ALLOCPOOL(NULL, sgtDataTables.nNumPassiveSkills * sizeof(short));
	memset(sgtDataTables.pnPassiveSkills, 0, sgtDataTables.nNumPassiveSkills * sizeof(short));
	sgtDataTables.nNumPassiveSkills = 0;
	for (i = 0; i < sgtDataTables.nNumSkills; i++)
	{
		ptSkill = &sgtDataTables.ptSkillsTxt[i];
		if (DataTblsGetClass(ptSkill) < NUM_CLASSES)
		{
			sgtDataTables.pnClassSkills[ptSkill->charclass * sgtDataTables.nMaxClassSkills + sgtDataTables.pnClassSkillCount[ptSkill->charclass]] = (short)i;
			sgtDataTables.pnClassSkillCount[ptSkill->charclass]++;
		}
		if (ptSkill->passivestate >= 0)
		{
			sgtDataTables.pnPassiveSkills[sgtDataTables.nNumPassiveSkills] = (short)i;
			sgtDataTables.nNumPassiveSkills++;
		}
	}
	for (i = 0; i < sgtDataTables.nNumSkills; i++)
	{
		if (sgtDataTables.ptSkillsTxt[i].pettype >= 0 && sgtDataTables.ptSkillsTxt[i].pettype < sgtDataTables.nNumPetTypes)
		{
			ptPetType = &sgtDataTables.ptPetTypeTxt[sgtDataTables.ptSkillsTxt[i].pettype];
			if (ptPetType->nNumSkills < 15)
			{
				ptPetType->anSkills[ptPetType->nNumSkills] = (short)i;
				ptPetType->nNumSkills++;
			}
		}
	}
}

void __fastcall DataTblsLoadSkills(HD2ARCHIVE hArchive)
{
	sLoadSkills(hArchive);
}

void __fastcall DataTblsFreeSkills(void)
{
	if (sgtDataTables.pnClassSkillCount)
	{
#line 1462
		D2FREEPOOL(NULL, sgtDataTables.pnClassSkillCount);
		sgtDataTables.pnClassSkillCount = NULL;
	}
	if (sgtDataTables.pnClassSkills)
	{
#line 1468
		D2FREEPOOL(NULL, sgtDataTables.pnClassSkills);
		sgtDataTables.pnClassSkills = NULL;
	}
	sgtDataTables.nMaxClassSkills = 0;
	if (sgtDataTables.pnPassiveSkills)
	{
#line 1475
		D2FREEPOOL(NULL, sgtDataTables.pnPassiveSkills);
		sgtDataTables.pnPassiveSkills = NULL;
	}
	sgtDataTables.nNumPassiveSkills = 0;
	if (sgtDataTables.tSkillsCode.pbCode)
	{
#line 1482
		D2FREEPOOL(NULL, sgtDataTables.tSkillsCode.pbCode);
		sgtDataTables.tSkillsCode.pbCode = NULL;
	}
	sgtDataTables.tSkillsCode.nUsed = 0;
	sgtDataTables.tSkillsCode.nSize = 0;
	if (sgtDataTables.tSkillDescCode.pbCode)
	{
#line 1490
		D2FREEPOOL(NULL, sgtDataTables.tSkillDescCode.pbCode);
		sgtDataTables.tSkillDescCode.pbCode = NULL;
	}
	sgtDataTables.tSkillDescCode.nUsed = 0;
	sgtDataTables.tSkillDescCode.nSize = 0;
	DataTblsFreeBlock(sgtDataTables.ptSkillsTxt);
	ExcelIndexFree(sgtDataTables.ptSkillsIndex);
	sgtDataTables.nNumSkills = 0;
	DataTblsFreeBlock(sgtDataTables.ptSkillDescTxt);
	ExcelIndexFree(sgtDataTables.ptSkillDescIndex);
	sgtDataTables.nNumSkillDescs = 0;
}

PTCHARSTATSTXT __fastcall DataTblsGetCharStatsTxt(void)
{
	return sgtDataTables.ptCharStatsTxt;
}

PTSKILLSTXT __stdcall DataTblsGetSkill(int nSkill) /* FIT: uncalled, linked out; chosen for the fold order, no witness in 1.10; text of 1.03 - 1.09d */
{
	return &sgtDataTables.ptSkillsTxt[nSkill];
}

PTANIMDATATBL __fastcall DataTblsGetAnimData(void)
{
	return sgtDataTables.ptAnimData;
}

PTDIFFICULTYLEVELSTXT __stdcall DataTblsGetDifficultyLevel(int nDifficultyLevel)
{
	int nMaxLevel;

	nMaxLevel = sgtDataTables.nNumDifficultyLevels - 1;
	nDifficultyLevel = max(nDifficultyLevel, 0);
	return &sgtDataTables.ptDifficultyLevelsTxt[min(nDifficultyLevel, nMaxLevel)];
}

void DataTblsFillStateFlags(DWORD *pdwFlags, int nFlag)
{
	PTSTATESTXT ptStates;
	int i;

	ptStates = sgtDataTables.ptStatesTxt;
	for (i = 0; i < sgtDataTables.nNumStates; ptStates++, i++)
	{
		if (ptStates->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7])
			pdwFlags[i >> 5] |= gdwBitMasks[i & 31];
	}
}

void DataTblsListStatesByFlag(short **ppwStates, short *pnCount, int nFlag)
{
	PTSTATESTXT ptStates;
	int i;

#line 1609
	*ppwStates = (short *)D2ALLOCPOOL(NULL, sgtDataTables.nNumStates * sizeof(short));
	memset(*ppwStates, 0, sgtDataTables.nNumStates * sizeof(short));
	ptStates = sgtDataTables.ptStatesTxt;
	*pnCount = 0;
	for (i = 0; i < sgtDataTables.nNumStates; i++)
	{
		if (ptStates[i].abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7])
		{
			(*ppwStates)[*pnCount] = (short)i;
			(*pnCount)++;
		}
	}
}

void DataTblsListStatesWithItemType(short **ppwStates, short *pnCount, int nOffset)
{
	PTSTATESTXT ptStates;
	int i;

#line 1632
	*ppwStates = (short *)D2ALLOCPOOL(NULL, sgtDataTables.nNumStates * sizeof(short));
	memset(*ppwStates, 0, sgtDataTables.nNumStates * sizeof(short));
	ptStates = sgtDataTables.ptStatesTxt;
	*pnCount = 0;
	for (i = 0; i < sgtDataTables.nNumStates; i++)
	{
		if (*(short *)((char *)&ptStates[i] + nOffset) > 0)
		{
			(*ppwStates)[*pnCount] = (short)i;
			(*pnCount)++;
		}
	}
}

void __fastcall DataTblsLoadStates(HD2ARCHIVE hArchive)
{
	EXCELFIELD tStatesDesc[] =
		{
			{"state", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(STATESTXT, state), &sgtDataTables.ptStatesIndex},
			{"group", EXCEL_TYPE_WORD, 0, offsetof(STATESTXT, group), NULL},
			{"nosend", EXCEL_TYPE_BIT, 0, offsetof(STATESTXT, abFlags), NULL},
			{"hide", EXCEL_TYPE_BIT, 2, offsetof(STATESTXT, abFlags), NULL},
			{"transform", EXCEL_TYPE_BIT, 3, offsetof(STATESTXT, abFlags), NULL},
			{"aura", EXCEL_TYPE_BIT, 1, offsetof(STATESTXT, abFlags), NULL},
			{"pgsv", EXCEL_TYPE_BIT, 4, offsetof(STATESTXT, abFlags), NULL},
			{"active", EXCEL_TYPE_BIT, 5, offsetof(STATESTXT, abFlags), NULL},
			{"remhit", EXCEL_TYPE_BIT, 6, offsetof(STATESTXT, abFlags), NULL},
			{"damblue", EXCEL_TYPE_BIT, 7, offsetof(STATESTXT, abFlags), NULL},
			{"damred", EXCEL_TYPE_BIT, 8, offsetof(STATESTXT, abFlags), NULL},
			{"attblue", EXCEL_TYPE_BIT, 9, offsetof(STATESTXT, abFlags), NULL},
			{"attred", EXCEL_TYPE_BIT, 10, offsetof(STATESTXT, abFlags), NULL},
			{"curse", EXCEL_TYPE_BIT, 11, offsetof(STATESTXT, abFlags), NULL},
			{"curable", EXCEL_TYPE_BIT, 12, offsetof(STATESTXT, abFlags), NULL},
			{"plrstaydeath", EXCEL_TYPE_BIT, 13, offsetof(STATESTXT, abFlags), NULL},
			{"monstaydeath", EXCEL_TYPE_BIT, 14, offsetof(STATESTXT, abFlags), NULL},
			{"bossstaydeath", EXCEL_TYPE_BIT, 15, offsetof(STATESTXT, abFlags), NULL},
			{"disguise", EXCEL_TYPE_BIT, 16, offsetof(STATESTXT, abFlags), NULL},
			{"bossinv", EXCEL_TYPE_BIT, 37, offsetof(STATESTXT, abFlags), NULL},
			{"meleeonly", EXCEL_TYPE_BIT, 38, offsetof(STATESTXT, abFlags), NULL},
			{"restrict", EXCEL_TYPE_BIT, 17, offsetof(STATESTXT, abFlags), NULL},
			{"blue", EXCEL_TYPE_BIT, 18, offsetof(STATESTXT, abFlags), NULL},
			{"armblue", EXCEL_TYPE_BIT, 19, offsetof(STATESTXT, abFlags), NULL},
			{"rfblue", EXCEL_TYPE_BIT, 20, offsetof(STATESTXT, abFlags), NULL},
			{"rcblue", EXCEL_TYPE_BIT, 21, offsetof(STATESTXT, abFlags), NULL},
			{"rlblue", EXCEL_TYPE_BIT, 22, offsetof(STATESTXT, abFlags), NULL},
			{"rpblue", EXCEL_TYPE_BIT, 23, offsetof(STATESTXT, abFlags), NULL},
			{"stambarblue", EXCEL_TYPE_BIT, 24, offsetof(STATESTXT, abFlags), NULL},
			{"armred", EXCEL_TYPE_BIT, 25, offsetof(STATESTXT, abFlags), NULL},
			{"rfred", EXCEL_TYPE_BIT, 26, offsetof(STATESTXT, abFlags), NULL},
			{"rcred", EXCEL_TYPE_BIT, 27, offsetof(STATESTXT, abFlags), NULL},
			{"rlred", EXCEL_TYPE_BIT, 28, offsetof(STATESTXT, abFlags), NULL},
			{"rpred", EXCEL_TYPE_BIT, 29, offsetof(STATESTXT, abFlags), NULL},
			{"exp", EXCEL_TYPE_BIT, 30, offsetof(STATESTXT, abFlags), NULL},
			{"shatter", EXCEL_TYPE_BIT, 31, offsetof(STATESTXT, abFlags), NULL},
			{"life", EXCEL_TYPE_BIT, 32, offsetof(STATESTXT, abFlags), NULL},
			{"udead", EXCEL_TYPE_BIT, 33, offsetof(STATESTXT, abFlags), NULL},
			{"green", EXCEL_TYPE_BIT, 34, offsetof(STATESTXT, abFlags), NULL},
			{"nooverlays", EXCEL_TYPE_BIT, 35, offsetof(STATESTXT, abFlags), NULL},
			{"notondead", EXCEL_TYPE_BIT, 39, offsetof(STATESTXT, abFlags), NULL},
			{"noclear", EXCEL_TYPE_BIT, 36, offsetof(STATESTXT, abFlags), NULL},
			{"overlay1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, overlay[0]), &sgtDataTables.ptOverlayIndex},
			{"overlay2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, overlay[1]), &sgtDataTables.ptOverlayIndex},
			{"overlay3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, overlay[2]), &sgtDataTables.ptOverlayIndex},
			{"overlay4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, overlay[3]), &sgtDataTables.ptOverlayIndex},
			{"pgsvoverlay", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, pgsvoverlay), &sgtDataTables.ptOverlayIndex},
			{"castoverlay", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, castoverlay), &sgtDataTables.ptOverlayIndex},
			{"removerlay", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, removerlay), &sgtDataTables.ptOverlayIndex},
			{"stat", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, stat), &sgtDataTables.ptItemStatCostIndex},
			{"setfunc", EXCEL_TYPE_WORD, 0, offsetof(STATESTXT, setfunc), NULL},
			{"remfunc", EXCEL_TYPE_WORD, 0, offsetof(STATESTXT, remfunc), NULL},
			{"missile", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, missile), &sgtDataTables.ptMissilesIndex},
			{"skill", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, skill), &sgtDataTables.ptSkillNamesIndex},
			{"colorpri", EXCEL_TYPE_BYTE, 0, offsetof(STATESTXT, colorpri), NULL},
			{"colorshift", EXCEL_TYPE_BYTE, 0, offsetof(STATESTXT, colorshift), NULL},
			{"light-r", EXCEL_TYPE_BYTE, 0, offsetof(STATESTXT, light_r), NULL},
			{"light-g", EXCEL_TYPE_BYTE, 0, offsetof(STATESTXT, light_g), NULL},
			{"light-b", EXCEL_TYPE_BYTE, 0, offsetof(STATESTXT, light_b), NULL},
			{"onsound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, onsound), &sgtDataTables.ptSoundsIndex},
			{"offsound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, offsound), &sgtDataTables.ptSoundsIndex},
			{"itemtype", EXCEL_TYPE_CODETOWORD, 0, offsetof(STATESTXT, itemtype), &sgtDataTables.ptItemTypesIndex},
			{"itemtrans", EXCEL_TYPE_CODETOBYTE, 0, offsetof(STATESTXT, itemtrans), &sgtDataTables.ptColorsIndex},
			{"gfxtype", EXCEL_TYPE_BYTE, 0, offsetof(STATESTXT, gfxtype), NULL},
			{"gfxclass", EXCEL_TYPE_WORD, 0, offsetof(STATESTXT, gfxclass), NULL},
			{"cltevent", EXCEL_TYPE_NAMETOWORD, 0, offsetof(STATESTXT, cltevent), &sgtDataTables.ptEventsIndex},
			{"clteventfunc", EXCEL_TYPE_WORD, 0, offsetof(STATESTXT, clteventfunc), NULL},
			{"cltactivefunc", EXCEL_TYPE_WORD, 0, offsetof(STATESTXT, cltactivefunc), NULL},
			{"srvactivefunc", EXCEL_TYPE_WORD, 0, offsetof(STATESTXT, srvactivefunc), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	DWORD dwRowSize;
	int i;

#line 1733
	sgtDataTables.ptStatesIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptStatesTxt = (PTSTATESTXT)DataTblsAllocAndTokenize(hArchive, "states", tStatesDesc, &sgtDataTables.nNumStates, sizeof(STATESTXT));
	if (sgtDataTables.nNumStates >= 256)
#line 1735
		ErrorManagerWarn("Exceeded maximum allowable number of states", D2_THIS_FILE, __LINE__);
	dwRowSize = (sgtDataTables.nNumStates + 31) / 32 * sizeof(DWORD);
#line 1740
	sgtDataTables.pdwStateFlags = (DWORD *)D2ALLOCPOOL(NULL, dwRowSize * NUM_STATE_FLAGS);
	memset(sgtDataTables.pdwStateFlags, 0, dwRowSize * NUM_STATE_FLAGS);
	for (i = 0; i < NUM_STATE_FLAGS; i++)
	{
		sgtDataTables.apdwStateFlags[i] = sgtDataTables.pdwStateFlags + i * (dwRowSize / sizeof(DWORD));
		DataTblsFillStateFlags(sgtDataTables.apdwStateFlags[i], i);
	}
	DataTblsListStatesByFlag(&sgtDataTables.tStatesPgsv.pwStates, &sgtDataTables.tStatesPgsv.nCount, STATESTXT_FLAG_pgsv);
	DataTblsListStatesByFlag(&sgtDataTables.tStatesCurse.pwStates, &sgtDataTables.tStatesCurse.nCount, STATESTXT_FLAG_curse);
	DataTblsListStatesByFlag(&sgtDataTables.tStatesDisguise.pwStates, &sgtDataTables.tStatesDisguise.nCount, STATESTXT_FLAG_disguise);
	DataTblsListStatesByFlag(&sgtDataTables.tStatesActive.pwStates, &sgtDataTables.tStatesActive.nCount, STATESTXT_FLAG_active);
	DataTblsListStatesWithItemType(&sgtDataTables.tStatesWithItemType.pwStates, &sgtDataTables.tStatesWithItemType.nCount, offsetof(STATESTXT, itemtype));
}

void __fastcall DataTblsFreeStates(void)
{
	if (sgtDataTables.pdwStateFlags)
	{
#line 1766
		D2FREEPOOL(NULL, sgtDataTables.pdwStateFlags);
		sgtDataTables.pdwStateFlags = NULL;
	}
	if (sgtDataTables.tStatesPgsv.pwStates)
	{
#line 1771
		D2FREEPOOL(NULL, sgtDataTables.tStatesPgsv.pwStates);
		sgtDataTables.tStatesPgsv.pwStates = NULL;
	}
	if (sgtDataTables.tStatesCurse.pwStates)
	{
#line 1776
		D2FREEPOOL(NULL, sgtDataTables.tStatesCurse.pwStates);
		sgtDataTables.tStatesCurse.pwStates = NULL;
	}
	if (sgtDataTables.tStatesDisguise.pwStates)
	{
#line 1781
		D2FREEPOOL(NULL, sgtDataTables.tStatesDisguise.pwStates);
		sgtDataTables.tStatesDisguise.pwStates = NULL;
	}
	if (sgtDataTables.tStatesActive.pwStates)
	{
#line 1786
		D2FREEPOOL(NULL, sgtDataTables.tStatesActive.pwStates);
		sgtDataTables.tStatesActive.pwStates = NULL;
	}
	memset(sgtDataTables.apdwStateFlags, 0, sizeof(sgtDataTables.apdwStateFlags));
	DataTblsFreeBlock(sgtDataTables.ptStatesTxt);
	ExcelIndexFree(sgtDataTables.ptStatesIndex);
}

static __inline int DataTblsClamp(int nValue, int nMin, int nMax)
{
	int n;
	n = nValue > nMin ? nValue : nMin;
	return n < nMax ? n : nMax;
}

void __fastcall DataTblsLoadPetTypes(HD2ARCHIVE hArchive)
{
	EXCELFIELD tPetTypeDesc[] =
		{
			{"pet type", EXCEL_TYPE_ADDNAMEDWORD, 0, offsetof(PETTYPETXT, pet_type), &sgtDataTables.ptPetTypeIndex},
			{"group", EXCEL_TYPE_WORD, 0, offsetof(PETTYPETXT, group), NULL},
			{"basemax", EXCEL_TYPE_WORD, 0, offsetof(PETTYPETXT, basemax), NULL},
			{"warp", EXCEL_TYPE_BIT, 0, offsetof(PETTYPETXT, abFlags), NULL},
			{"range", EXCEL_TYPE_BIT, 1, offsetof(PETTYPETXT, abFlags), NULL},
			{"partysend", EXCEL_TYPE_BIT, 2, offsetof(PETTYPETXT, abFlags), NULL},
			{"unsummon", EXCEL_TYPE_BIT, 3, offsetof(PETTYPETXT, abFlags), NULL},
			{"automap", EXCEL_TYPE_BIT, 4, offsetof(PETTYPETXT, abFlags), NULL},
			{"drawhp", EXCEL_TYPE_BIT, 5, offsetof(PETTYPETXT, abFlags), NULL},
			{"icontype", EXCEL_TYPE_BYTE, 0, offsetof(PETTYPETXT, icontype), NULL},
			{"baseicon", EXCEL_TYPE_STRING, 32, offsetof(PETTYPETXT, baseicon), NULL},
			{"mclass1", EXCEL_TYPE_WORD, 0, offsetof(PETTYPETXT, mclass[0]), NULL},
			{"micon1", EXCEL_TYPE_STRING, 32, offsetof(PETTYPETXT, micon[0]), NULL},
			{"mclass2", EXCEL_TYPE_WORD, 0, offsetof(PETTYPETXT, mclass[1]), NULL},
			{"micon2", EXCEL_TYPE_STRING, 32, offsetof(PETTYPETXT, micon[1]), NULL},
			{"mclass3", EXCEL_TYPE_WORD, 0, offsetof(PETTYPETXT, mclass[2]), NULL},
			{"micon3", EXCEL_TYPE_STRING, 32, offsetof(PETTYPETXT, micon[2]), NULL},
			{"mclass4", EXCEL_TYPE_WORD, 0, offsetof(PETTYPETXT, mclass[3]), NULL},
			{"micon4", EXCEL_TYPE_STRING, 32, offsetof(PETTYPETXT, micon[3]), NULL},
			{"name", EXCEL_TYPE_CALLWORD, 0, offsetof(PETTYPETXT, name), DataTblsFindStringId},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

#line 1831
	sgtDataTables.ptPetTypeIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptPetTypeTxt = (PTPETTYPETXT)DataTblsAllocAndTokenize(hArchive, "pettype", tPetTypeDesc, &sgtDataTables.nNumPetTypes, sizeof(PETTYPETXT));
	if (sgtDataTables.nNumPetTypes >= 256)
#line 1833
		ErrorManagerWarn("Pet types table exceeded maximum number of entries.", D2_THIS_FILE, __LINE__);
	sgtDataTables.nNumPetTypes = DataTblsClamp(sgtDataTables.nNumPetTypes, 0, 256);
}

void __fastcall DataTblsFreePetTypes(void)
{
	DataTblsFreeBlock(sgtDataTables.ptPetTypeTxt);
	ExcelIndexFree(sgtDataTables.ptPetTypeIndex);
}

static __inline PTCHARSTATSTXT DataTblsGetCharStatsChecked(int nClass)
{
	if (nClass >= 0 && nClass < sgptDataTables->nNumCharStats)
		return &sgptDataTables->ptCharStatsTxt[nClass];
	return NULL;
}

static __inline void DataTblsGetPlayerClassName(char *pszOut, int nClass)
{
	PTCHARSTATSTXT ptCharStats;

	ptCharStats = DataTblsGetCharStatsChecked(nClass);
	if (ptCharStats)
	{
		char *pszName = ptCharStats->Class;

		if (pszName[0])
		{
			strcpy(pszOut, pszName);
			return;
		}
	}
	sprintf(pszOut, "player %d", nClass);
}

static __inline void DataTblsGetMonsterClassName(char *pszOut, int nClass)
{
	struct MONSTATS *ptMonStats;
	Unicode *pwszName;

	ptMonStats = MonStatsGetRec(nClass);
	if (ptMonStats == NULL || ptMonStats->NameStr == STRING_ID_MISSING)
		sprintf(pszOut, "monster %d", nClass);
	else
	{
		pwszName = StrGetStringByIndex(ptMonStats->NameStr);
		Unicode::unicode2Win(pszOut, pwszName, 64);
	}
}

static __inline void DataTblsGetObjectClassName(char *pszOut, int nClass)
{
	PTOBJECTSTXT ptObject;

	ptObject = ObjTblsGetObject(nClass);
	if (ptObject && ptObject->Name[0])
		strcpy(pszOut, ptObject->Name);
	else
		sprintf(pszOut, "object %d", nClass);
}

static __inline void DataTblsGetItemClassName(char *pszOut, int nClass)
{
	PTITEMSTXT ptItem;
	Unicode *pwszName;

	ptItem = ItemTblsGetItemStats(nClass);
	if (ptItem && ptItem->namestr != STRING_ID_MISSING)
	{
		pwszName = StrGetStringByIndex(ptItem->namestr);
		Unicode::unicode2Win(pszOut, pwszName, 64);
	}
	else
		sprintf(pszOut, "item %d", nClass);
}

char *__stdcall DataTblsGetUnitName(PTUNIT hUnit, char *pszOut)
{
	pszOut[0] = 0;
	if (hUnit == NULL)
	{
		printf(pszOut, "NULL Unit");
		return pszOut;
	}
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		DataTblsGetPlayerClassName(pszOut, UnitGetClass(hUnit));
		break;
	case UNIT_MONSTER:
		DataTblsGetMonsterClassName(pszOut, UnitGetClass(hUnit));
		break;
	case UNIT_OBJECT:
		DataTblsGetObjectClassName(pszOut, UnitGetClass(hUnit));
		break;
	case UNIT_MISSILE:
		sprintf(pszOut, "missile %d", UnitGetClass(hUnit));
		break;
	case UNIT_ITEM:
		DataTblsGetItemClassName(pszOut, UnitGetClass(hUnit));
		break;
	default:
		printf(pszOut, "Invalid Unit");
		break;
	}
	return pszOut;
}

char *__stdcall DataTblsGetUnitClassName(int nUnitType, short nClass, char *pszOut)
{
	pszOut[0] = 0;
	switch (nUnitType)
	{
	case 0:
		DataTblsGetPlayerClassName(pszOut, nClass);
		break;
	case 1:
		DataTblsGetMonsterClassName(pszOut, nClass);
		break;
	case 2:
		DataTblsGetObjectClassName(pszOut, nClass);
		break;
	case 3:
		sprintf(pszOut, "missile %d", nClass);
		break;
	case 4:
		DataTblsGetItemClassName(pszOut, nClass);
		break;
	default:
		printf(pszOut, "Invalid Unit Type");
		break;
	}
	return pszOut;
}

void __stdcall DataTblsWriteBinFile(const char *pszName, void *pRecords, int nSize, int nRows)
{
	char szPath[MAX_PATH];
	FILE *ptFile;

	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\EXCEL", pszName);
	ptFile = fopen(szPath, "wb");
	if (ptFile)
	{
		fwrite(&nRows, sizeof(nRows), 1, ptFile);
		fwrite(pRecords, nSize, 1, ptFile);
		fclose(ptFile);
	}
}

void *__fastcall DataTblsLoadExcelFile(HD2ARCHIVE hArchive, const char *pszName, const char *pszExt, int *pnSize)
{
	char szPath[MAX_PATH];

	wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", pszName, pszExt);
#line 2047
	return ArchiveAllocBufferAndRead(hArchive, szPath, (DWORD *)pnSize, D2_THIS_FILE, __LINE__);
}

void *__stdcall DataTblsAllocAndTokenize(HD2ARCHIVE hArchive, char *pszName, PTEXCELFIELD pDescriptors, int *pnRows, int nStride)
{
	int nSize = 0;
	BYTE *pbData;
	struct EXCELFILE *hExcel;
	int nRows;
	int nByteSize;
	BYTE *pRecords;
	char szBinName[256];

	if (sgtDataTables.bCompileTables)
	{
		if (_stricmp(pszName, "leveldefs") == 0)
		{
			ErrorManagerLog("Translating data from: %s", "levels");
			pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, "levels", ".txt", &nSize);
		}
		else
		{
			ErrorManagerLog("Translating data from: %s", pszName);
			pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, pszName, ".txt", &nSize);
		}
#line 2190
		D2ASSERT(pbData);
		hExcel = ExcelOpen((char *)pbData, nSize);
		nRows = ExcelGetRowCount(hExcel);
		nByteSize = nRows * nStride;
#line 2197
		pRecords = (BYTE *)D2ALLOCPOOL(NULL, nByteSize);
		memset(pRecords, 0, nByteSize);
		ExcelReadRecords(hExcel, pDescriptors, pRecords, nRows, nStride);
		ExcelClose(hExcel);
		strcpy(szBinName, pszName);
		strcat(szBinName, ".bin");
		DataTblsWriteBinFile(szBinName, pRecords, nByteSize, nRows);
#line 2210
		D2FREEPOOL(NULL, pRecords);
	}
	if (gbReadBinTables)
		pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, pszName, ".bin", &nSize);
	else if (_stricmp(pszName, "leveldefs") == 0)
		pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, "levels", ".txt", &nSize);
	else
		pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, pszName, ".txt", &nSize);
#line 2227
	D2ASSERT(pbData);
	if (gbReadBinTables)
	{
		nRows = *(int *)pbData;
		pRecords = pbData + 4;
	}
	else
	{
		hExcel = ExcelOpen((char *)pbData, nSize);
		nRows = ExcelGetRowCount(hExcel);
		nByteSize = nRows * nStride;
#line 2256
		pRecords = (BYTE *)D2ALLOCPOOL(NULL, nByteSize);
		memset(pRecords, 0, nByteSize);
		ExcelReadRecords(hExcel, pDescriptors, pRecords, nRows, nStride);
		ExcelClose(hExcel);
	}
	if (pnRows)
		*pnRows = nRows;
	return pRecords;
}

void __stdcall DataTblsSetReady(BOOL bReady)
{
	sgtDataTables.bCompileTables = !bReady;
}

void __stdcall DataTblsFreeBlock(void *pbBuffer)
{
	BYTE *pbData;

	if (pbBuffer)
	{
		if (gbReadBinTables)
		{
			pbData = (BYTE *)pbBuffer - 4;
#line 2288
			D2FREEPOOL(NULL, pbData);
		}
		else
#line 2290
			D2FREEPOOL(NULL, pbBuffer);
	}
}

static __inline void DataTblsFreeCodeTables(void)
{
	DataTblsFreeBlock(sgtDataTables.ptCompCodeTxt);
	ExcelIndexFree(sgtDataTables.ptCompCodeIndex);
	if (sgtDataTables.bCompileTables)
	{
		DataTblsFreeBlock(sgtDataTables.ptPlayerClassTxt);
		ExcelIndexFree(sgtDataTables.ptPlayerClassIndex);
		DataTblsFreeBlock(sgtDataTables.ptBodyLocsTxt);
		ExcelIndexFree(sgtDataTables.ptBodyLocsIndex);
		DataTblsFreeBlock(sgtDataTables.ptStorePageTxt);
		ExcelIndexFree(sgtDataTables.ptStorePageIndex);
		DataTblsFreeBlock(sgtDataTables.ptElemTypesTxt);
		ExcelIndexFree(sgtDataTables.ptElemTypesIndex);
		DataTblsFreeBlock(sgtDataTables.ptHitClassTxt);
		ExcelIndexFree(sgtDataTables.ptHitClassIndex);
		DataTblsFreeBlock(sgtDataTables.ptColorsTxt);
		ExcelIndexFree(sgtDataTables.ptColorsIndex);
		DataTblsFreeBlock(sgtDataTables.ptHireDescTxt);
		ExcelIndexFree(sgtDataTables.ptHireDescIndex);
		DataTblsFreeBlock(sgtDataTables.ptMonModeTxt);
		ExcelIndexFree(sgtDataTables.ptMonModeIndex);
		DataTblsFreeBlock(sgtDataTables.ptPlrModeTxt);
		ExcelIndexFree(sgtDataTables.ptPlrModeIndex);
		DataTblsFreeBlock(sgtDataTables.pnMonAiTxt);
		ExcelIndexFree(sgtDataTables.ptMonAiIndex);
		DataTblsFreeBlock(sgtDataTables.pnMonPlaceTxt);
		ExcelIndexFree(sgtDataTables.ptMonPlaceIndex);
		DataTblsFreeBlock(sgtDataTables.ptSkillCalcTxt);
		ExcelIndexFree(sgtDataTables.ptSkillCalcIndex);
		DataTblsFreeBlock(sgtDataTables.ptMissCalcTxt);
		ExcelIndexFree(sgtDataTables.ptMissCalcIndex);
		DataTblsFreeBlock(sgtDataTables.pnSkillNamesTxt);
		ExcelIndexFree(sgtDataTables.ptSkillNamesIndex);
		DataTblsFreeBlock(sgtDataTables.pnEventsTxt);
		ExcelIndexFree(sgtDataTables.ptEventsIndex);
	}
}

void __stdcall DataTblsFreeAll(void)
{
	DataTblsFreeCodeTables();
	DataTblsFreeBlock(sgtDataTables.ptCharStatsTxt);
	MissileTblsFree();
	OverlayTblsFree();
	DataTblsFreeSkills();
	ItemTblsFreeItemStatCost();
	DataTblsFreeStates();
	DataTblsFreePetTypes();
	ItemTblsFreeItems();
	ItemTblsFreeProperties();
	ItemTblsFreeMagicAffixes();
	ItemTblsFreeRareAffixes();
	ItemTblsFreeUniqueItems();
	ItemTblsFreeSetItems();
	ItemTblsFreeQualityItems();
	ItemTblsFreeLowQualityItems();
	ItemTblsFreeGems();
	ItemTblsFreeBooks();
	ItemTblsFreeItemRatio();
	ItemTblsFreeGamble();
	ItemTblsFreeItemTypes();
	MonsterTblsFreeMonTypes();
	TokTblsFree();
	DataTblsFreeBlock(sgtDataTables.ptExperienceTxt);
	AnimTblsFree(sgtDataTables.ptAnimData);
	MonsterTblsFreeAll();
	LvlTblsFreeLevels();
	LvlTblsFreeLevelDefs();
	LvlTblsFreeLvlTypes();
	LvlTblsFreeLvlPrest();
	LvlTblsFreeLvlWarp();
	LvlTblsFreeLvlMaze();
	LvlTblsFreeLvlTypeFiles();
	LvlTblsFreeLvlSub();
	LvlTblsFreeAutomap();
	ObjTblsFreeObjects();
	ObjTblsFreeObjGroup();
	ObjTblsFreeShrines();
	InvTblsFree();
	ItemTblsFreeRunes();
	FieldTblsFree();
	BeltTblsFree();
	MonsterTblsFreeMonItemPercent();
	ArenaFreeArena();
	HoradricCubeFree();
	ArenaFreeCharTemplate();
	TransformTblsFree();
	DataTblsFreeBlock(sgtDataTables.ptDifficultyLevelsTxt);
}

void __fastcall DataTblsLoadCodeTables(HD2ARCHIVE hArchive);
void __fastcall DataTblsLoadCharStats(HD2ARCHIVE hArchive);
static void __fastcall DataTblsLoadDifficultyLevels(HD2ARCHIVE hArchive);

static __inline void DataTblsLoadExperience(HD2ARCHIVE hArchive)
{
	EXCELFIELD tExperienceDesc[] =
		{
			{"Amazon", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Amazon), NULL},
			{"Sorceress", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Sorceress), NULL},
			{"Necromancer", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Necromancer), NULL},
			{"Paladin", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Paladin), NULL},
			{"Barbarian", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Barbarian), NULL},
			{"Druid", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Druid), NULL},
			{"Assassin", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Assassin), NULL},
			{"ExpRatio", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, ExpRatio), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	sgtDataTables.ptExperienceTxt = (PTEXPERIENCETXT)DataTblsAllocAndTokenize(hArchive, "experience", tExperienceDesc, NULL, sizeof(EXPERIENCETXT));
}

void __stdcall DataTblsLoadAll(HD2ARCHIVE hArchive, DWORD dwLoadFiles, DWORD dwLoadSubFiles)
{
	DataTblsLoadCodeTables(hArchive);
	ItemTblsLoadItemTypes(hArchive);
	MonsterTblsLoadMonTypes(hArchive);
	MonsterTblsLoadSounds(hArchive);
	DataTblsLoadPetTypes(hArchive);
	OverlayTblsLoad(hArchive);
	ItemTblsLoadItemStatCost(hArchive);
	ItemTblsLoadProperties(hArchive);
	MissileTblsLoad(hArchive);
	DataTblsLoadStates(hArchive);
	sLoadSkills(hArchive);
	DataTblsLoadCharStats(hArchive);
	ArenaLoadArena(hArchive);
	ArenaLoadCharTemplate(hArchive);
	ItemTblsLoadItems(hArchive);
	ItemTblsLoadMagicAffixes(hArchive);
	ItemTblsLoadRareAffixes(hArchive);
	ItemTblsLoadUniqueItems(hArchive);
	ItemTblsLoadSetItems(hArchive);
	ItemTblsLoadGems(hArchive);
	ItemTblsLoadBooks(hArchive);
	ItemTblsLoadQualityItems(hArchive);
	ItemTblsLoadLowQualityItems(hArchive);
	ItemTblsLoadRunes(hArchive);
	ItemTblsLoadItemRatio(hArchive);
	ItemTblsLoadGamble(hArchive);
	TokTblsLoadPlrTypeModes(hArchive);
	TokTblsLoadMonTypeModes(hArchive);
	TokTblsLoadObjTypeModes(hArchive);
	TokTblsLoadComposit(hArchive);
	TokTblsLoadArmType(hArchive);
	DataTblsLoadExperience(hArchive);
	sgtDataTables.ptAnimData = AnimTblsLoad(hArchive);
	MonsterTblsLoadAll(hArchive);
	LvlTblsLoadLevels(hArchive);
	LvlTblsLoadLevelDefs(hArchive);
	LvlTblsLoadLvlTypes(hArchive);
	if (dwLoadFiles)
		LvlTblsLoadLvlTypeFiles(hArchive);
	LvlTblsLoadLvlPrest(hArchive, dwLoadFiles);
	LvlTblsLoadLvlWarp(hArchive);
	LvlTblsLoadLvlMaze(hArchive);
	LvlTblsLoadLvlSub(hArchive, dwLoadFiles, dwLoadSubFiles);
	LvlTblsLoadAutomap(hArchive);
	ObjTblsLoadObjects(hArchive);
	ObjTblsLoadObjGroup(hArchive);
	ObjTblsLoadShrines(hArchive);
	InvTblsLoad(hArchive);
	FieldTblsLoadFile(hArchive);
	BeltTblsLoad(hArchive);
	MonsterTblsLoadMonItemPercent(hArchive);
	TransformTblsLoad(hArchive);
	HoradricCubeLoad(hArchive);
	DataTblsLoadDifficultyLevels(hArchive);
	MonsterTblsFreeSounds();
}

void __fastcall DataTblsLoadCodeTables(HD2ARCHIVE hArchive)
{
	EXCELFIELD tCompCodeDesc[] =
		{
			{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptCompCodeIndex},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

#line 113
	sgtDataTables.ptCompCodeIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptCompCodeTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "compcode", tCompCodeDesc, &sgtDataTables.nNumCompCodes, sizeof(CODETXT));
	if (sgtDataTables.bCompileTables)
	{
		int nRows;
		EXCELFIELD tPlayerClassDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptPlayerClassIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 130
		sgtDataTables.ptPlayerClassIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptPlayerClassTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "playerclass", tPlayerClassDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tBodyLocsDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptBodyLocsIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 142
		sgtDataTables.ptBodyLocsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptBodyLocsTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "bodylocs", tBodyLocsDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tStorePageDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptStorePageIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 154
		sgtDataTables.ptStorePageIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptStorePageTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "storepage", tStorePageDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tElemTypesDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptElemTypesIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 166
		sgtDataTables.ptElemTypesIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptElemTypesTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "elemtypes", tElemTypesDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tHitClassDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptHitClassIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 182
		sgtDataTables.ptHitClassIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptHitClassTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "hitclass", tHitClassDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tColorsDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptColorsIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 194
		sgtDataTables.ptColorsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptColorsTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "colors", tColorsDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tHireDescDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptHireDescIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 206
		sgtDataTables.ptHireDescIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptHireDescTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "hiredesc", tHireDescDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tMonModeDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptMonModeIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 218
		sgtDataTables.ptMonModeIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptMonModeTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "monmode", tMonModeDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tPlrModeDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptPlrModeIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 230
		sgtDataTables.ptPlrModeIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptPlrModeTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "plrmode", tPlrModeDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tMonAiDesc[] =
			{
				{"AI", EXCEL_TYPE_ADDNAMEWORD, 0, 0, &sgtDataTables.ptMonAiIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 242
		sgtDataTables.ptMonAiIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.pnMonAiTxt = (short *)DataTblsAllocAndTokenize(hArchive, "monai", tMonAiDesc, &sgtDataTables.nNumMonAi, sizeof(short));
		EXCELFIELD tMonPlaceDesc[] =
			{
				{"code", EXCEL_TYPE_ADDNAMEWORD, 0, 0, &sgtDataTables.ptMonPlaceIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 254
		sgtDataTables.ptMonPlaceIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.pnMonPlaceTxt = (short *)DataTblsAllocAndTokenize(hArchive, "monplace", tMonPlaceDesc, &sgtDataTables.nNumMonPlaces, sizeof(short));
		EXCELFIELD tSkillCalcDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptSkillCalcIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 266
		sgtDataTables.ptSkillCalcIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptSkillCalcTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "skillcalc", tSkillCalcDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tMissCalcDesc[] =
			{
				{"code", EXCEL_TYPE_ADDCODE, 0, 0, &sgtDataTables.ptMissCalcIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 278
		sgtDataTables.ptMissCalcIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.ptMissCalcTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "misscalc", tMissCalcDesc, &nRows, sizeof(CODETXT));
		EXCELFIELD tSkillNamesDesc[] =
			{
				{"skill", EXCEL_TYPE_ADDNAMEWORD, 0, 0, &sgtDataTables.ptSkillNamesIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 289
		sgtDataTables.ptSkillNamesIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.pnSkillNamesTxt = (short *)DataTblsAllocAndTokenize(hArchive, "skills", tSkillNamesDesc, &nRows, sizeof(short));
		EXCELFIELD tEventsDesc[] =
			{
				{"event", EXCEL_TYPE_ADDNAMEWORD, 0, 0, &sgtDataTables.ptEventsIndex},
				{"end", EXCEL_TYPE_END, 0, 0, NULL},
		};
#line 301
		sgtDataTables.ptEventsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
		sgtDataTables.pnEventsTxt = (short *)DataTblsAllocAndTokenize(hArchive, "events", tEventsDesc, &nRows, sizeof(short));
	}
}

void __fastcall DataTblsLoadCharStats(HD2ARCHIVE hArchive)
{
	EXCELFIELD tCharStatsDesc[] =
		{
			{"class", EXCEL_TYPE_STRING, 15, offsetof(CHARSTATSTXT, Class), NULL},
			{"str", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, str), NULL},
			{"dex", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, dex), NULL},
			{"vit", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, vit), NULL},
			{"int", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, Int), NULL},
			{"stamina", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, stamina), NULL},
			{"hpadd", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, hpadd), NULL},
			{"PercentStr", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentStr), NULL},
			{"PercentDex", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentDex), NULL},
			{"PercentVit", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentVit), NULL},
			{"PercentInt", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentInt), NULL},
			{"ManaRegen", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, ManaRegen), NULL},
			{"ToHitFactor", EXCEL_TYPE_DWORD, 0, offsetof(CHARSTATSTXT, ToHitFactor), NULL},
			{"WalkVelocity", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, WalkVelocity), NULL},
			{"RunVelocity", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, RunVelocity), NULL},
			{"RunDrain", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, RunDrain), NULL},
			{"LifePerLevel", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, LifePerLevel), NULL},
			{"StaminaPerLevel", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, StaminaPerLevel), NULL},
			{"ManaPerLevel", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, ManaPerLevel), NULL},
			{"LifePerVitality", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, LifePerVitality), NULL},
			{"StaminaPerVitality", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, StaminaPerVitality), NULL},
			{"ManaPerMagic", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, ManaPerMagic), NULL},
			{"BlockFactor", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, BlockFactor), NULL},
			{"basewclass", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, basewclass), NULL},
			{"StrAllSkills", EXCEL_TYPE_CALLWORD, 0, offsetof(CHARSTATSTXT, StrAllSkills), DataTblsFindStringId},
			{"StrSkillTab1", EXCEL_TYPE_CALLWORD, 0, offsetof(CHARSTATSTXT, StrSkillTab[0]), DataTblsFindStringId},
			{"StrSkillTab2", EXCEL_TYPE_CALLWORD, 0, offsetof(CHARSTATSTXT, StrSkillTab[1]), DataTblsFindStringId},
			{"StrSkillTab3", EXCEL_TYPE_CALLWORD, 0, offsetof(CHARSTATSTXT, StrSkillTab[2]), DataTblsFindStringId},
			{"StrClassOnly", EXCEL_TYPE_CALLWORD, 0, offsetof(CHARSTATSTXT, StrClassOnly), DataTblsFindStringId},
			{"StartSkill", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, StartSkill), &sgtDataTables.ptSkillsIndex},
			{"Skill 1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, Skill[0]), &sgtDataTables.ptSkillsIndex},
			{"Skill 2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, Skill[1]), &sgtDataTables.ptSkillsIndex},
			{"Skill 3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, Skill[2]), &sgtDataTables.ptSkillsIndex},
			{"Skill 4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, Skill[3]), &sgtDataTables.ptSkillsIndex},
			{"Skill 5", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, Skill[4]), &sgtDataTables.ptSkillsIndex},
			{"Skill 6", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, Skill[5]), &sgtDataTables.ptSkillsIndex},
			{"Skill 7", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, Skill[6]), &sgtDataTables.ptSkillsIndex},
			{"Skill 8", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, Skill[7]), &sgtDataTables.ptSkillsIndex},
			{"Skill 9", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, Skill[8]), &sgtDataTables.ptSkillsIndex},
			{"Skill 10", EXCEL_TYPE_NAMETOWORD, 0, offsetof(CHARSTATSTXT, Skill[9]), &sgtDataTables.ptSkillsIndex},
			{"StatPerLevel", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, StatPerLevel), NULL},
			{"item1loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item1loc), &sgtDataTables.ptBodyLocsIndex},
			{"item2loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item2loc), &sgtDataTables.ptBodyLocsIndex},
			{"item3loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item3loc), &sgtDataTables.ptBodyLocsIndex},
			{"item4loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item4loc), &sgtDataTables.ptBodyLocsIndex},
			{"item5loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item5loc), &sgtDataTables.ptBodyLocsIndex},
			{"item6loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item6loc), &sgtDataTables.ptBodyLocsIndex},
			{"item7loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item7loc), &sgtDataTables.ptBodyLocsIndex},
			{"item8loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item8loc), &sgtDataTables.ptBodyLocsIndex},
			{"item9loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item9loc), &sgtDataTables.ptBodyLocsIndex},
			{"item10loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item10loc), &sgtDataTables.ptBodyLocsIndex},
			{"item1", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item1), NULL},
			{"item1count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item1count), NULL},
			{"item2", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item2), NULL},
			{"item2count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item2count), NULL},
			{"item3", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item3), NULL},
			{"item3count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item3count), NULL},
			{"item4", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item4), NULL},
			{"item4count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item4count), NULL},
			{"item5", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item5), NULL},
			{"item5count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item5count), NULL},
			{"item6", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item6), NULL},
			{"item6count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item6count), NULL},
			{"item7", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item7), NULL},
			{"item7count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item7count), NULL},
			{"item8", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item8), NULL},
			{"item8count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item8count), NULL},
			{"item9", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item9), NULL},
			{"item9count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item9count), NULL},
			{"item10", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item10), NULL},
			{"item10count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item10count), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	sgtDataTables.ptCharStatsTxt = (PTCHARSTATSTXT)DataTblsAllocAndTokenize(hArchive, "charstats", tCharStatsDesc, &sgtDataTables.nNumCharStats, sizeof(CHARSTATSTXT));
	DataTblsResolveNames(sgtDataTables.ptCharStatsTxt, sgtDataTables.nNumCharStats, sizeof(CHARSTATSTXT), offsetof(CHARSTATSTXT, Class), offsetof(CHARSTATSTXT, wszClassName), 16);
}

static void __fastcall DataTblsLoadDifficultyLevels(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDifficultyLevelsDesc[] =
		{
			{"ResistPenalty", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, ResistPenalty), NULL},
			{"DeathExpPenalty", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, DeathExpPenalty), NULL},
			{"UberCodeOddsNormal", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UberCodeOddsNormal), NULL},
			{"UberCodeOddsGood", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UberCodeOddsGood), NULL},
			{"UltraCodeOddsNormal", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UltraCodeOddsNormal), NULL},
			{"UltraCodeOddsGood", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UltraCodeOddsGood), NULL},
			{"LifeStealDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, LifeStealDivisor), NULL},
			{"ManaStealDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, ManaStealDivisor), NULL},
			{"MonsterSkillBonus", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, MonsterSkillBonus), NULL},
			{"MonsterFreezeDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, MonsterFreezeDivisor), NULL},
			{"MonsterColdDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, MonsterColdDivisor), NULL},
			{"AiCurseDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, AiCurseDivisor), NULL},
			{"UniqueDamageBonus", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UniqueDamageBonus), NULL},
			{"ChampionDamageBonus", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, ChampionDamageBonus), NULL},
			{"HireableBossDamagePercent", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, HireableBossDamagePercent), NULL},
			{"MonsterCEDamagePercent", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, MonsterCEDamagePercent), NULL},
			{"StaticFieldMin", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, StaticFieldMin), NULL},
			{"GambleRare", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, GambleRare), NULL},
			{"GambleSet", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, GambleSet), NULL},
			{"GambleUnique", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, GambleUnique), NULL},
			{"GambleUber", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, GambleUber), NULL},
			{"GambleUltra", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, GambleUltra), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	sgtDataTables.ptDifficultyLevelsTxt = (PTDIFFICULTYLEVELSTXT)DataTblsAllocAndTokenize(hArchive, "difficultylevels", tDifficultyLevelsDesc, &sgtDataTables.nNumDifficultyLevels, sizeof(DIFFICULTYLEVELSTXT));
#line 1565
	D2ASSERT(sgtDataTables.nNumDifficultyLevels == NUM_DIFFICULTY_LEVELS);
}
