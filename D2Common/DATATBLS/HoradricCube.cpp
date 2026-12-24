#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\Datatbls\\HoradricCube.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../hell/Archive.h"
#include "DataTbls.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static PTCUBEMAINTXT sgptCubeRecipes = NULL;
static int sgnNumCubeRecipes = 0;

static __inline DWORD HoradricCubeTextCode(const char *pszText)
{
	DWORD dwCode;
	char *pszCode;

	pszCode = (char *)&dwCode;
	pszCode[0] = pszText[0];
	if (!pszCode[0])
		pszCode[0] = ' ';
	pszCode[1] = pszText[1];
	if (!pszCode[1])
		pszCode[1] = ' ';
	pszCode[2] = pszText[2];
	if (!pszCode[2])
		pszCode[2] = ' ';
	pszCode[3] = pszText[3];
	if (!pszCode[3])
		pszCode[3] = ' ';
	return dwCode;
}

static __inline void HoradricCubeStripQuotes(char **ppszText)
{
	char *pszChar;

	if (**ppszText == '"')
		(*ppszText)++;
	for (pszChar = *ppszText; *pszChar; pszChar++)
	{
		if (*pszChar == '"')
			*pszChar = 0;
	}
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

static __inline void HoradricCubeSetNamed(PTCUBEITEM ptItem, int nQuality, int nUnique, int nClass)
{
	ptItem->bQuality = (BYTE)nQuality;
	ptItem->wUnique = (WORD)nUnique;
	ptItem->wClass = (WORD)nClass;
}

static __inline BOOL HoradricCubeParseInput(PTCUBEINPUTTXT ptInput)
{
	UNIQUEITEMMODSDATATBLDESC *ptUniques;
	SETITEMMODSDATATBLDESC *ptSets;
	char *pszText;
	char *pszNext;
	char *pszToken;
	char *pszValue;
	int nClass;
	int nIndex;
	BOOL fFound;
	int k;
	int n;

	fFound = FALSE;
	pszText = ptInput->szText;
	HoradricCubeStripQuotes(&pszText);
	if (!*pszText)
		return FALSE;
	pszNext = pszText;
	pszText = HoradricCubeNextToken(&pszNext, ",");
	if (strlen(pszText) <= 4 && !_stricmp(pszText, "any"))
	{
		ptInput->tItem.wFlags |= 1;
		ptInput->tItem.wClass = 65535;
	}
	else if (strlen(pszText) <= 4 && (nIndex = FogExcelIndexGetIndexFromCode(sgtDataTables.ptItemTypesIndex, HoradricCubeTextCode(pszText), 0)) >= 0)
	{
		ptInput->tItem.wFlags |= 2;
		ptInput->tItem.wClass = (WORD)nIndex;
	}
	else if (strlen(pszText) <= 4 && ItemTblsFindItemByCode(HoradricCubeTextCode(pszText), &nClass))
	{
		ptInput->tItem.wFlags |= 1;
		ptInput->tItem.wClass = (WORD)nClass;
	}
	else
	{
		ptUniques = ItemTblsGetUniqueItemDesc();
		for (k = 0; k < ptUniques->nSize; k++)
		{
			if (!_strnicmp(ptUniques->ptItemMods[k].name, pszText, 24))
			{
				ItemTblsFindItemByCode(ptUniques->ptItemMods[k].code, &nClass);
				fFound = TRUE;
				ptInput->tItem.wFlags |= 65;
				HoradricCubeSetNamed(&ptInput->tItem, 7, k + 1, nClass);
			}
		}
		if (!fFound)
		{
			ptSets = ItemTblsGetSetItemDesc();
			for (k = 0; k < ptSets->nSize; k++)
			{
				for (n = 0; n < 6; n++)
				{
					if (!_strnicmp(ptSets->ptItemMods[k].items[n].itemsuffix, pszText, 24))
					{
						ItemTblsFindItemByCode(ptSets->ptItemMods[k].items[n].item, &nClass);
						fFound = TRUE;
						ptInput->tItem.wFlags |= 65;
						HoradricCubeSetNamed(&ptInput->tItem, 5, k + 1, nClass);
					}
				}
			}
		}
		if (!fFound)
			return FALSE;
	}
	while (pszNext)
	{
		pszToken = HoradricCubeNextToken(&pszNext, "=,");
		if (pszToken == NULL)
			break;
		if (!strcmp(pszToken, "qty"))
		{
			pszValue = HoradricCubeNextToken(&pszNext, ",");
			ptInput->tItem.bQuantity = (BYTE)atoi(pszValue);
		}
		else if (!strcmp(pszToken, "low"))
			ptInput->tItem.bQuality = 1;
		else if (!strcmp(pszToken, "nor"))
			ptInput->tItem.bQuality = 2;
		else if (!strcmp(pszToken, "hiq"))
			ptInput->tItem.bQuality = 3;
		else if (!strcmp(pszToken, "mag"))
			ptInput->tItem.bQuality = 4;
		else if (!strcmp(pszToken, "set"))
			ptInput->tItem.bQuality = 5;
		else if (!strcmp(pszToken, "rar"))
			ptInput->tItem.bQuality = 6;
		else if (!strcmp(pszToken, "uni"))
			ptInput->tItem.bQuality = 7;
		else if (!strcmp(pszToken, "crf"))
			ptInput->tItem.bQuality = 8;
		else if (!strcmp(pszToken, "nos"))
			ptInput->tItem.wFlags |= 4;
		else if (!strcmp(pszToken, "sock"))
			ptInput->tItem.wFlags |= 8;
		else if (!strcmp(pszToken, "noe"))
			ptInput->tItem.wFlags |= 32;
		else if (!strcmp(pszToken, "eth"))
			ptInput->tItem.wFlags |= 16;
		else if (!strcmp(pszToken, "upg"))
			ptInput->tItem.wFlags |= 128;
		else
			pszNext = NULL;
	}
	return TRUE;
}

static __inline BOOL HoradricCubeParseOutput(PTCUBEOUTPUTTXT ptOutput)
{
	UNIQUEITEMMODSDATATBLDESC *ptUniques;
	SETITEMMODSDATATBLDESC *ptSets;
	char *pszText;
	char *pszNext;
	char *pszToken;
	char *pszValue;
	int nClass;
	int nIndex;
	BOOL fFound;
	int k;
	int n;
	int nPrefix;
	int nSuffix;

	fFound = FALSE;
	pszText = ptOutput->szText;
	HoradricCubeStripQuotes(&pszText);
	pszNext = pszText;
	pszText = HoradricCubeNextToken(&pszNext, ",");
	if (!_stricmp(pszText, "Cow Portal"))
		ptOutput->bType = 1;
	else if (!strcmp(pszText, "usetype"))
		ptOutput->tItem.wFlags |= 16;
	else if (!strcmp(pszText, "useitem"))
		ptOutput->tItem.wFlags |= 32;
	else if (strlen(pszText) <= 4 && ItemTblsFindItemByCode(HoradricCubeTextCode(pszText), &nClass))
	{
		ptOutput->tItem.wFlags |= 1;
		ptOutput->tItem.wClass = (WORD)nClass;
	}
	else if (strlen(pszText) <= 4 && (nIndex = FogExcelIndexGetIndexFromCode(sgtDataTables.ptItemTypesIndex, HoradricCubeTextCode(pszText), 0)) >= 0)
	{
		ptOutput->tItem.wFlags |= 2;
		ptOutput->tItem.wClass = (WORD)nIndex;
	}
	else
	{
		ptUniques = ItemTblsGetUniqueItemDesc();
		for (k = 0; k < ptUniques->nSize; k++)
		{
			if (!_strnicmp(ptUniques->ptItemMods[k].name, pszText, 24))
			{
				ItemTblsFindItemByCode(ptUniques->ptItemMods[k].code, &nClass);
				fFound = TRUE;
				ptOutput->tItem.wFlags |= 65;
				HoradricCubeSetNamed(&ptOutput->tItem, 7, k + 1, nClass);
			}
		}
		if (!fFound)
		{
			ptSets = ItemTblsGetSetItemDesc();
			for (k = 0; k < ptSets->nSize; k++)
			{
				for (n = 0; n < 6; n++)
				{
					if (!_strnicmp(ptSets->ptItemMods[k].items[n].itemsuffix, pszText, 24))
					{
						ItemTblsFindItemByCode(ptSets->ptItemMods[k].items[n].item, &nClass);
						ptOutput->tItem.wFlags |= 65;
						HoradricCubeSetNamed(&ptOutput->tItem, 5, k + 1, nClass);
						fFound = TRUE;
					}
				}
			}
		}
		if (!fFound)
			return FALSE;
	}
	nPrefix = 0;
	nSuffix = 0;
	while (pszNext)
	{
		pszToken = HoradricCubeNextToken(&pszNext, "=,");
		if (pszToken == NULL)
			break;
		if (!strcmp(pszToken, "qty"))
		{
			pszValue = HoradricCubeNextToken(&pszNext, ",");
			ptOutput->tItem.bQuantity = (BYTE)atoi(pszValue);
		}
		else if (!strcmp(pszToken, "pre"))
		{
			pszValue = HoradricCubeNextToken(&pszNext, ",");
			ptOutput->wPrefix[nPrefix] = (WORD)atoi(pszValue);
			nPrefix++;
		}
		else if (!strcmp(pszToken, "suf"))
		{
			pszValue = HoradricCubeNextToken(&pszNext, ",");
			ptOutput->wSuffix[nSuffix] = (WORD)atoi(pszValue);
			nSuffix++;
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
		else if (!strcmp(pszToken, "eth"))
			ptOutput->tItem.wFlags |= 8;
		else if (!strcmp(pszToken, "sock"))
		{
			ptOutput->tItem.wFlags |= 4;
			pszValue = HoradricCubeNextToken(&pszNext, ",");
			ptOutput->tItem.bQuantity = (BYTE)atoi(pszValue);
		}
		else
			pszNext = NULL;
	}
	return TRUE;
}

void __fastcall HoradricCubeLoad(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"enabled", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, enabled), NULL},
			{"min diff", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, min_diff), NULL},
			{"start day", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, start_day), NULL},
			{"stop day", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, stop_day), NULL},
			{"weekday", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, weekday), NULL},
			{"class", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, playerclass), &sgtDataTables.ptPlayerClassIndex},
			{"numinputs", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, numinputs), NULL},
			{"version", EXCEL_TYPE_WORD, 0, offsetof(CUBEMAINTXT, version), NULL},
			{"input 1", EXCEL_TYPE_STRING, 23, offsetof(CUBEMAINTXT, tInput[0].szText), NULL},
			{"input 2", EXCEL_TYPE_STRING, 23, offsetof(CUBEMAINTXT, tInput[1].szText), NULL},
			{"input 3", EXCEL_TYPE_STRING, 23, offsetof(CUBEMAINTXT, tInput[2].szText), NULL},
			{"input 4", EXCEL_TYPE_STRING, 23, offsetof(CUBEMAINTXT, tInput[3].szText), NULL},
			{"input 5", EXCEL_TYPE_STRING, 23, offsetof(CUBEMAINTXT, tInput[4].szText), NULL},
			{"input 6", EXCEL_TYPE_STRING, 23, offsetof(CUBEMAINTXT, tInput[5].szText), NULL},
			{"input 7", EXCEL_TYPE_STRING, 23, offsetof(CUBEMAINTXT, tInput[6].szText), NULL},
			{"output", EXCEL_TYPE_STRING, 23, offsetof(CUBEMAINTXT, tOutput[0].szText), NULL},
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
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	char szPath[MAX_PATH];
	HANDLE hFile;
	PTCUBEMAINTXT ptRecipe;
	int i;
	int j;

	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\EXCEL", "cubeserver.bin");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
#line 490
		D2WARNMSG("Found cubeserver.bin in data path.  This file should only be on the server\n");
	}
	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\EXCEL", "cubeserver.txt");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
#line 494
		D2WARNMSG("Found cubeserver.txt in data path.  This file should only be on the server\n");
	}
	sgptCubeRecipes = (PTCUBEMAINTXT)DataTblsAllocAndTokenize(hArchive, "cubemain", tDesc, &sgnNumCubeRecipes, sizeof(CUBEMAINTXT));
	for (i = 0; i < sgnNumCubeRecipes; i++)
	{
		ptRecipe = &sgptCubeRecipes[i];
		for (j = 0; j < CUBE_NUM_INPUTS; j++)
			HoradricCubeParseInput(&ptRecipe->tInput[j]);
		for (j = 0; j < CUBE_NUM_OUTPUTS; j++)
			HoradricCubeParseOutput(&ptRecipe->tOutput[j]);
	}
}

void __fastcall HoradricCubeFree(void)
{
	DataTblsFreeBlock(sgptCubeRecipes);
}

PTCUBEMAINTXT __stdcall HoradricCubeGetRecipe(int nIndex)
{
#line 536
	D2ASSERT(sgptCubeRecipes);
#line 537
	D2ASSERT(nIndex < (int)sgnNumCubeRecipes);
	return &sgptCubeRecipes[nIndex];
}

int __fastcall HoradricCubeGetRecipeCount(void)
{
	return sgnNumCubeRecipes;
}
