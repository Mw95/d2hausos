/* The statement logic of the parsers and callbacks, HoradricCubeParseInput and HoradricCubeParseOutput follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Datatbls\\HoradricCube.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "../hell/Archive.h"
#include "DataTbls.h"
#include "NameToCode.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static PTCUBEMAINTXT sgptCubeRecipes = NULL;
static int sgnNumCubeRecipes = 0;

static __inline DWORD HoradricCubeGetCode(const char *pszText)
{
	DWORD dwCode;

	DataTblsNameToCode(pszText, &dwCode);
	return dwCode;
}

static __inline int HoradricCubeFindName(struct EXCELINDEX *ptIndex, const char *pszName)
{
	if (ptIndex != NULL)
		return ExcelIndexGetIndexFromStr(ptIndex, pszName, 0);
	return -1;
}

static __inline char *HoradricCubeStripQuotes(char *pszText)
{
	char *pszChar;

	if (*pszText == '"')
		pszText++;
	for (pszChar = pszText; *pszChar; pszChar++)
	{
		if (*pszChar == '"')
			*pszChar = 0;
	}
	return pszText;
}

static __inline char *HoradricCubeCut(char *pszText, const char *pszDelim)
{
	char *pszNext;

	pszNext = pszText + strcspn(pszText, pszDelim);
	if (*pszNext)
	{
		*pszNext = 0;
		pszNext++;
	}
	else
		pszNext = NULL;
	return pszNext;
}

static __inline char *HoradricCubeNextToken(char **ppszText, const char *pszDelim)
{
	char *pszToken;

	pszToken = *ppszText;
	*ppszText += strcspn(*ppszText, pszDelim);
	if (**ppszText)
		*(*ppszText)++ = 0;
	else
		*ppszText = NULL;
	return pszToken;
}

static __inline BOOL HoradricCubeFindNamedInput(PTCUBEITEM ptItem, const char *pszText, int *pnClass)
{
	int nIndex;

	nIndex = HoradricCubeFindName(sgtDataTables.ptUniqueItemsIndex, pszText);
	if (nIndex >= 0)
	{
		ItemTblsFindItemByCode(sgtDataTables.ptUniqueItemsTxt[nIndex].code, pnClass);
		ptItem->wFlags |= 65;
		ptItem->bQuality = 7;
		ptItem->wUnique = (WORD)(nIndex + 1);
		ptItem->wClass = (WORD)*pnClass;
		return TRUE;
	}
	nIndex = HoradricCubeFindName(sgtDataTables.ptSetItemsIndex, pszText);
	if (nIndex >= 0)
	{
		ItemTblsFindItemByCode(sgtDataTables.ptSetItemsTxt[nIndex].item, pnClass);
		ptItem->wFlags |= 65;
		ptItem->bQuality = 5;
		ptItem->wUnique = (WORD)(nIndex + 1);
		ptItem->wClass = (WORD)*pnClass;
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall HoradricCubeParseInput(PTCUBEITEM ptItem, char *pszText, int nRow, int nItem);

void __fastcall HoradricCubeReadInput(char *pszText, void *pRecord, int nOffset, int nLength, int nRow, int nColumn)
{
	if (pRecord != NULL && pszText != NULL && *pszText)
		HoradricCubeParseInput(&((PTCUBEMAINTXT)pRecord)->tInput[nOffset], pszText, nRow, nOffset);
}

BOOL __fastcall HoradricCubeParseInput(PTCUBEITEM ptItem, char *pszText, int nRow, int nItem)
{
	char *pszNext;
	char *pszToken;
	char *pszValue;
	int nClass;
	int nIndex;

	pszText = HoradricCubeStripQuotes(pszText);
	if (!*pszText)
		return TRUE;
	pszNext = HoradricCubeCut(pszText, ",");
	if (strlen(pszText) <= 4 && !_stricmp(pszText, "any"))
	{
		ptItem->wFlags |= 1;
		ptItem->wClass = 0xFFFF;
	}
	else if (strlen(pszText) <= 4 && (nIndex = ExcelIndexGetIndexFromCode(sgtDataTables.ptItemTypesIndex, HoradricCubeGetCode(pszText), 0)) >= 0)
	{
		ptItem->wFlags |= 2;
		ptItem->wClass = (WORD)nIndex;
	}
	else if (strlen(pszText) <= 4 && ItemTblsFindItemByCode(HoradricCubeGetCode(pszText), &nClass))
	{
		ptItem->wFlags |= 1;
		ptItem->wClass = (WORD)nClass;
	}
	else if (!HoradricCubeFindNamedInput(ptItem, pszText, &nClass))
		return FALSE;
	while (pszNext)
	{
		pszToken = HoradricCubeNextToken(&pszNext, "=,");
		if (pszToken == NULL)
			return TRUE;
		if (!strcmp(pszToken, "qty"))
		{
			pszValue = HoradricCubeNextToken(&pszNext, ",");
			ptItem->bQuantity = (BYTE)atoi(pszValue);
		}
		else if (!strcmp(pszToken, "low"))
			ptItem->bQuality = 1;
		else if (!strcmp(pszToken, "nor"))
			ptItem->bQuality = 2;
		else if (!strcmp(pszToken, "hiq"))
			ptItem->bQuality = 3;
		else if (!strcmp(pszToken, "mag"))
			ptItem->bQuality = 4;
		else if (!strcmp(pszToken, "set"))
			ptItem->bQuality = 5;
		else if (!strcmp(pszToken, "rar"))
			ptItem->bQuality = 6;
		else if (!strcmp(pszToken, "uni"))
			ptItem->bQuality = 7;
		else if (!strcmp(pszToken, "crf"))
			ptItem->bQuality = 8;
		else if (!strcmp(pszToken, "tmp"))
			ptItem->bQuality = 9;
		else if (!strcmp(pszToken, "nos"))
			ptItem->wFlags |= 4;
		else if (!strcmp(pszToken, "sock"))
			ptItem->wFlags |= 8;
		else if (!strcmp(pszToken, "noe"))
			ptItem->wFlags |= 32;
		else if (!strcmp(pszToken, "eth"))
			ptItem->wFlags |= 16;
		else if (!strcmp(pszToken, "upg"))
			ptItem->wFlags |= 128;
		else if (!strcmp(pszToken, "bas"))
			ptItem->wFlags |= 256;
		else if (!strcmp(pszToken, "exc"))
			ptItem->wFlags |= 512;
		else if (!strcmp(pszToken, "eli"))
			ptItem->wFlags |= 1024;
		else if (!strcmp(pszToken, "nru"))
			ptItem->wFlags |= 2048;
		else
			return TRUE;
	}
	return TRUE;
}

BOOL __fastcall HoradricCubeParseOutput(PTCUBEOUTPUTTXT ptOutput, char *pszText, int nRow, int nItem);

void __fastcall HoradricCubeReadOutput(char *pszText, void *pRecord, int nOffset, int nLength, int nRow, int nColumn)
{
	if (pRecord != NULL && pszText != NULL && *pszText)
		HoradricCubeParseOutput(&((PTCUBEMAINTXT)pRecord)->tOutput[nOffset], pszText, nRow, nOffset);
}

static __inline BOOL HoradricCubeSetOutputByCode(PTCUBEOUTPUTTXT ptOutput, const char *pszText)
{
	DWORD dwCode;
	int nClass;

	if (strlen(pszText) <= 4)
	{
		DataTblsNameToCode(pszText, &dwCode);
		if (ItemTblsFindItemByCode(dwCode, &nClass))
		{
			ptOutput->bType = 252;
			ptOutput->tItem.wClass = (WORD)nClass;
			return TRUE;
		}
	}
	return FALSE;
}

static __inline BOOL HoradricCubeSetOutputByName(PTCUBEOUTPUTTXT ptOutput, const char *pszText)
{
	DWORD dwCode;
	int nIndex;

	if (strlen(pszText) <= 4)
	{
		DataTblsNameToCode(pszText, &dwCode);
		nIndex = ExcelIndexGetIndexFromCode(sgtDataTables.ptItemTypesIndex, dwCode, 0);
		if (nIndex >= 0)
		{
			ptOutput->bType = 253;
			ptOutput->tItem.wClass = (WORD)nIndex;
			return TRUE;
		}
	}
	nIndex = HoradricCubeFindName(sgtDataTables.ptUniqueItemsIndex, pszText);
	if (nIndex >= 0)
	{
		int nClass;

		ItemTblsFindItemByCode(sgtDataTables.ptUniqueItemsTxt[nIndex].code, &nClass);
		ptOutput->tItem.wFlags |= 8;
		ptOutput->bType = 252;
		ptOutput->tItem.bQuality = 7;
		ptOutput->tItem.wUnique = (WORD)(nIndex + 1);
		ptOutput->tItem.wClass = (WORD)nClass;
		ptOutput->ilvl = (BYTE)sgtDataTables.ptUniqueItemsTxt[nIndex].lvl;
		return TRUE;
	}
	return FALSE;
}

static __inline BOOL HoradricCubeSetOutputBySet(PTCUBEOUTPUTTXT ptOutput, const char *pszText)
{
	int nIndex;

	nIndex = HoradricCubeFindName(sgtDataTables.ptSetItemsIndex, pszText);
	if (nIndex >= 0)
	{
		int nClass;

		ItemTblsFindItemByCode(sgtDataTables.ptSetItemsTxt[nIndex].item, &nClass);
		ptOutput->tItem.wFlags |= 8;
		ptOutput->bType = 252;
		ptOutput->tItem.bQuality = 5;
		ptOutput->tItem.wUnique = (WORD)(nIndex + 1);
		ptOutput->tItem.wClass = (WORD)nClass;
		ptOutput->ilvl = (BYTE)sgtDataTables.ptSetItemsTxt[nIndex].lvl;
	}
	return FALSE;
}

BOOL __fastcall HoradricCubeParseOutput(PTCUBEOUTPUTTXT ptOutput, char *pszText, int nRow, int nItem)
{
	char *pszNext;
	char *pszToken;
	char *pszValue;
	WORD *pwPrefix;
	WORD *pwSuffix;

	pszText = HoradricCubeStripQuotes(pszText);
	pszNext = &pszText[strcspn(pszText, ",")];
	if (*pszNext)
	{
		*pszNext = 0;
		pszNext++;
	}
	else
		pszNext = NULL;
	if (!_stricmp(pszText, "Cow Portal"))
		ptOutput->bType = 1;
	else if (!strcmp(pszText, "usetype"))
		ptOutput->bType = 255;
	else if (!strcmp(pszText, "useitem"))
		ptOutput->bType = 254;
	else if (!HoradricCubeSetOutputByCode(ptOutput, pszText) && !HoradricCubeSetOutputByName(ptOutput, pszText) && !HoradricCubeSetOutputBySet(ptOutput, pszText))
	{
		ErrorManagerLog("Couldn't parse horardric cube output!  (Line:%d  Item:%d)\n", nRow, nItem);
		return FALSE;
	}
	if (pszNext == NULL)
		return TRUE;
	pwSuffix = ptOutput->wSuffix;
	pwPrefix = ptOutput->wPrefix;
	do
	{
		pszToken = HoradricCubeNextToken(&pszNext, "=,");
		if (pszToken == NULL)
		{
			ErrorManagerLog("Couldn't parse horardric cube output modifier!  (Line:%d  Item:%d)\n", nRow, nItem);
			return TRUE;
		}
		if (!strcmp(pszToken, "qty"))
		{
			pszValue = HoradricCubeNextToken(&pszNext, ",");
			ptOutput->tItem.bQuantity = (BYTE)atoi(pszValue);
		}
		else if (!strcmp(pszToken, "pre"))
		{
			pszValue = HoradricCubeNextToken(&pszNext, ",");
			*pwPrefix++ = (WORD)atoi(pszValue);
		}
		else if (!strcmp(pszToken, "suf"))
		{
			pszValue = HoradricCubeNextToken(&pszNext, ",");
			*pwSuffix++ = (WORD)atoi(pszValue);
		}
		else if (!strcmp(pszToken, "low"))
			ptOutput->tItem.bQuality = 1;
		else if (!strcmp(pszToken, "nor"))
			ptOutput->tItem.bQuality = 2;
		else if (!strcmp(pszToken, "hiq"))
			ptOutput->tItem.bQuality = 3;
		else if (!strcmp(pszToken, "mag"))
			ptOutput->tItem.bQuality = 4;
		else if (!strcmp(pszToken, "set"))
			ptOutput->tItem.bQuality = 5;
		else if (!strcmp(pszToken, "rar"))
			ptOutput->tItem.bQuality = 6;
		else if (!strcmp(pszToken, "uni"))
			ptOutput->tItem.bQuality = 7;
		else if (!strcmp(pszToken, "crf"))
			ptOutput->tItem.bQuality = 8;
		else if (!strcmp(pszToken, "tmp"))
			ptOutput->tItem.bQuality = 9;
		else if (!strcmp(pszToken, "eth"))
			ptOutput->tItem.wFlags |= 4;
		else if (!strcmp(pszToken, "sock"))
		{
			ptOutput->tItem.wFlags |= 2;
			pszValue = HoradricCubeNextToken(&pszNext, ",");
			ptOutput->tItem.bQuantity = (BYTE)atoi(pszValue);
		}
		else if (!strcmp(pszToken, "mod"))
			ptOutput->tItem.wFlags |= 1;
		else if (!strcmp(pszToken, "uns"))
			ptOutput->tItem.wFlags |= 16;
		else if (!strcmp(pszToken, "rem"))
			ptOutput->tItem.wFlags |= 32;
		else if (!strcmp(pszToken, "reg"))
		{
			ptOutput->tItem.wFlags |= 64;
			ptOutput->bType = 255;
		}
		else if (!strcmp(pszToken, "exc"))
			ptOutput->tItem.wFlags |= 128;
		else if (!strcmp(pszToken, "eli"))
			ptOutput->tItem.wFlags |= 256;
		else if (!strcmp(pszToken, "rep"))
			ptOutput->tItem.wFlags |= 512;
		else if (!strcmp(pszToken, "rch"))
			ptOutput->tItem.wFlags |= 1024;
		else
		{
			ErrorManagerLog("Couldn't parse horardric cube output modifier '%s'!  (Line:%d  Item:%d)\n", pszToken, nRow, nItem);
			return TRUE;
		}
	} while (pszNext);
	return TRUE;
}

void __fastcall HoradricCubeReadParam(char *pszText, void *pRecord, int nOffset, int nLength, int nRow, int nColumn)
{
	int *pnValue = (int *)pRecord;
	int nIndex;

	if (pnValue == NULL || pszText == NULL || !*pszText)
		return;
	if (*pszText == '-' || (*pszText >= '0' && *pszText <= '9'))
	{
		*pnValue = atoi(pszText);
		return;
	}
	nIndex = HoradricCubeFindName(sgtDataTables.ptItemStatCostIndex, pszText);
	if (nIndex >= 0)
	{
		*pnValue = nIndex;
		return;
	}
	*pnValue = 0;
	ErrorManagerLog("Failed to parse '%s' line %d", pszText, nRow);
}

void __fastcall HoradricCubeLoad(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
		{
			{"enabled", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, enabled), NULL},
			{"ladder", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, ladder), NULL},
			{"min diff", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, min_diff), NULL},
			{"op", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, op), NULL},
			{"param", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, param), HoradricCubeReadParam},
			{"value", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, value), NULL},
			{"class", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, playerclass), &sgtDataTables.ptPlayerClassIndex},
			{"numinputs", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, numinputs), NULL},
			{"version", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, version), NULL},
			{"input 1", EXCEL_TYPE_CALLBACK, 0, 0, HoradricCubeReadInput},
			{"input 2", EXCEL_TYPE_CALLBACK, 0, 1, HoradricCubeReadInput},
			{"input 3", EXCEL_TYPE_CALLBACK, 0, 2, HoradricCubeReadInput},
			{"input 4", EXCEL_TYPE_CALLBACK, 0, 3, HoradricCubeReadInput},
			{"input 5", EXCEL_TYPE_CALLBACK, 0, 4, HoradricCubeReadInput},
			{"input 6", EXCEL_TYPE_CALLBACK, 0, 5, HoradricCubeReadInput},
			{"input 7", EXCEL_TYPE_CALLBACK, 0, 6, HoradricCubeReadInput},
			{"output", EXCEL_TYPE_CALLBACK, 0, 0, HoradricCubeReadOutput},
			{"lvl", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[0].lvl), NULL},
			{"plvl", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[0].plvl), NULL},
			{"ilvl", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[0].ilvl), NULL},
			{"mod 1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[0].mod), &sgtDataTables.ptPropertiesIndex},
			{"mod 1 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[0].chance), NULL},
			{"mod 1 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[0].param), NULL},
			{"mod 1 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[0].min), NULL},
			{"mod 1 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[0].max), NULL},
			{"mod 2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[1].mod), &sgtDataTables.ptPropertiesIndex},
			{"mod 2 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[1].chance), NULL},
			{"mod 2 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[1].param), NULL},
			{"mod 2 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[1].min), NULL},
			{"mod 2 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[1].max), NULL},
			{"mod 3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[2].mod), &sgtDataTables.ptPropertiesIndex},
			{"mod 3 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[2].chance), NULL},
			{"mod 3 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[2].param), NULL},
			{"mod 3 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[2].min), NULL},
			{"mod 3 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[2].max), NULL},
			{"mod 4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[3].mod), &sgtDataTables.ptPropertiesIndex},
			{"mod 4 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[3].chance), NULL},
			{"mod 4 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[3].param), NULL},
			{"mod 4 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[3].min), NULL},
			{"mod 4 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[3].max), NULL},
			{"mod 5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[4].mod), &sgtDataTables.ptPropertiesIndex},
			{"mod 5 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[4].chance), NULL},
			{"mod 5 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[4].param), NULL},
			{"mod 5 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[4].min), NULL},
			{"mod 5 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[0].tMod[4].max), NULL},
			{"output b", EXCEL_TYPE_CALLBACK, 0, 1, HoradricCubeReadOutput},
			{"b lvl", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[1].lvl), NULL},
			{"b plvl", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[1].plvl), NULL},
			{"b ilvl", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[1].ilvl), NULL},
			{"b mod 1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[0].mod), &sgtDataTables.ptPropertiesIndex},
			{"b mod 1 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[0].chance), NULL},
			{"b mod 1 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[0].param), NULL},
			{"b mod 1 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[0].min), NULL},
			{"b mod 1 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[0].max), NULL},
			{"b mod 2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[1].mod), &sgtDataTables.ptPropertiesIndex},
			{"b mod 2 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[1].chance), NULL},
			{"b mod 2 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[1].param), NULL},
			{"b mod 2 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[1].min), NULL},
			{"b mod 2 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[1].max), NULL},
			{"b mod 3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[2].mod), &sgtDataTables.ptPropertiesIndex},
			{"b mod 3 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[2].chance), NULL},
			{"b mod 3 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[2].param), NULL},
			{"b mod 3 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[2].min), NULL},
			{"b mod 3 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[2].max), NULL},
			{"b mod 4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[3].mod), &sgtDataTables.ptPropertiesIndex},
			{"b mod 4 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[3].chance), NULL},
			{"b mod 4 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[3].param), NULL},
			{"b mod 4 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[3].min), NULL},
			{"b mod 4 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[3].max), NULL},
			{"b mod 5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[4].mod), &sgtDataTables.ptPropertiesIndex},
			{"b mod 5 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[4].chance), NULL},
			{"b mod 5 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[4].param), NULL},
			{"b mod 5 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[4].min), NULL},
			{"b mod 5 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[1].tMod[4].max), NULL},
			{"output c", EXCEL_TYPE_CALLBACK, 0, 2, HoradricCubeReadOutput},
			{"c lvl", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[2].lvl), NULL},
			{"c plvl", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[2].plvl), NULL},
			{"c ilvl", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[2].ilvl), NULL},
			{"c mod 1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[0].mod), &sgtDataTables.ptPropertiesIndex},
			{"c mod 1 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[0].chance), NULL},
			{"c mod 1 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[0].param), NULL},
			{"c mod 1 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[0].min), NULL},
			{"c mod 1 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[0].max), NULL},
			{"c mod 2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[1].mod), &sgtDataTables.ptPropertiesIndex},
			{"c mod 2 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[1].chance), NULL},
			{"c mod 2 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[1].param), NULL},
			{"c mod 2 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[1].min), NULL},
			{"c mod 2 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[1].max), NULL},
			{"c mod 3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[2].mod), &sgtDataTables.ptPropertiesIndex},
			{"c mod 3 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[2].chance), NULL},
			{"c mod 3 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[2].param), NULL},
			{"c mod 3 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[2].min), NULL},
			{"c mod 3 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[2].max), NULL},
			{"c mod 4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[3].mod), &sgtDataTables.ptPropertiesIndex},
			{"c mod 4 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[3].chance), NULL},
			{"c mod 4 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[3].param), NULL},
			{"c mod 4 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[3].min), NULL},
			{"c mod 4 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[3].max), NULL},
			{"c mod 5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[4].mod), &sgtDataTables.ptPropertiesIndex},
			{"c mod 5 chance", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[4].chance), NULL},
			{"c mod 5 param", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[4].param), NULL},
			{"c mod 5 min", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[4].min), NULL},
			{"c mod 5 max", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, tOutput[2].tMod[4].max), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	char szPath[MAX_PATH];
	HANDLE hFile;

	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\EXCEL", "cubeserver.bin");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
#line 734
		D2WARNMSG("Found cubeserver.bin in data path.  This file should only be on the server\n");
	}
	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\EXCEL", "cubeserver.txt");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
#line 738
		D2WARNMSG("Found cubeserver.txt in data path.  This file should only be on the server\n");
	}
	sgptCubeRecipes = (PTCUBEMAINTXT)DataTblsAllocAndTokenize(hArchive, "cubemain", tDesc, &sgnNumCubeRecipes, sizeof(CUBEMAINTXT));
}

void __fastcall HoradricCubeFree(void)
{
	DataTblsFreeBlock(sgptCubeRecipes);
}

PTCUBEMAINTXT __stdcall HoradricCubeGetRecipe(int nIndex)
{
#line 828
	D2ASSERT(sgptCubeRecipes);
#line 829
	D2ASSERT(nIndex < (int)sgnNumCubeRecipes);
	return &sgptCubeRecipes[nIndex];
}

int __fastcall HoradricCubeGetRecipeCount(void)
{
	return sgnNumCubeRecipes;
}
