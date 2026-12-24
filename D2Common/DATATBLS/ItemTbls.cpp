/* The statement logic of the loaders and free functions of item stat costs, unique items, set items and gems, the items' formula callbacks and the item type test follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DATATBLS\\ItemTbls.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "Storm.h"
#include "D2Lang.h"
#include "../hell/Archive.h"
#include "DataTbls.h"
#include <stddef.h>
#include <stdlib.h>
#include "../RANDOM/SeedLocal.h"	/* FIT: not used; the number of names (ItemTblsLoadMagicAffixes, ItemTblsLoadRareAffixes) */

#define MAX_STATS 511
#define MAX_TABLE_ROWS 0x7FFF
#ifndef ITEMS_EXPANSION_VERSION_BASE
#define ITEMS_PRE_EXPANSION_VERSION 0
#define ITEMS_EXPANSION_VERSION_BASE 100
#endif
#define STRING_NAME_MISSING 5383
#define NUM_STAT_OPS 14
#define FORMULA_FUNCTION_STAT 3
#define FORMULA_CODE_STEP 0x400
#define NUM_OP_STATS 3
#define NUM_BASE_STATS 64
#define NUM_TARGET_OPS 16

struct ITEMSTATSDATATBLDESC
{
 	int			nSize;
 	PTITEMSTXT	ptItemStats;
 	PTITEMSTXT	ptWeaponsStart;
 	int			nWeapons;
 	PTITEMSTXT	ptArmorStart;
 	int			nArmor;
 	PTITEMSTXT	ptMiscStart;
 	int			nMisc;
 	WORD		*pwIndexOldToCurrent;
};
typedef struct ITEMSTATSDATATBLDESC ITEMSTATSDATATBLDESC;

struct GAMBLEDATATBLDESC
{
 	int			nSize;
 	int			*pnItems;
 	int			anLevelStart[100];
};
typedef struct GAMBLEDATATBLDESC GAMBLEDATATBLDESC;
static ITEMSTATSDATATBLDESC sgtItemStatsDataTblDesc = { 0 };
static GEMITEMMODSDATATBLDESC sgtGemItemModsDataTblDesc = { 0 };
static LOWQUALITYITEMMODSDATATBLDESC sgtLowQualityItemModsDataTblDesc = { 0 };
static BOOKITEMMODSDATATBLDESC sgtBookItemModsDataTblDesc = { 0 };
static RAREITEMMODSDATATBLDESC sgtRareItemModsDataTblDesc = { 0 };
static ITEMRATIODATATBLDESC sgtItemRatioDataTblDesc = { 0 };
static GAMBLEDATATBLDESC sgtGambleDataTblDesc = { 0 };
static MAGICITEMMODSDATATBLDESC sgtMagicItemModsDataTblDesc = { 0 };
static RUNEWORDSTBLDESC sgtRuneWordsTblDesc = { 0 };
static HIQUALITYITEMMODSDATATBLDESC sgtHiqualityItemModsDataTblDesc = { 0 };
int __fastcall ItemTblsFindFormulaFunction(const char *pszName)
{
	if (SStrCmpI(pszName, "min", 32) == 0)
		return 0;
	if (SStrCmpI(pszName, "max", 32) == 0)
		return 1;
	if (SStrCmpI(pszName, "rand", 32) == 0)
		return 2;
	if (SStrCmpI(pszName, "stat", 32) == 0)
		return FORMULA_FUNCTION_STAT;
	return -1;
}

int __fastcall ItemTblsGetFormulaParams(int nFunction)
{
	return 2;
}

int __fastcall ItemTblsFindFormulaName(const char *pszName, int *pbConst, int nLastOp, int nLastFunction)
{
	int nIndex;

	if (nLastOp != 1 || nLastFunction != FORMULA_FUNCTION_STAT)
		return 0;
	if (sgtDataTables.ptItemStatCostIndex)
	{
		nIndex = ExcelIndexGetIndexFromStr(sgtDataTables.ptItemStatCostIndex, pszName, 0);
		if (nIndex >= 0)
		{
			*pbConst = TRUE;
			return nIndex;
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
	if (SStrCmpI(pszName, "accr", 32) == 0)
	{
		*pbConst = FALSE;
		return 0;
	}
	*pbConst = FALSE;
	return 0;
}

void __fastcall ItemTblsCompileItemsCode(char *pszText, void *pRecord, int nOffset, int nLength, int nRow, int nColumn)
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
		nCodeSize = FogFormulaCompile(pszText, abCode, sizeof(abCode), ItemTblsFindFormulaFunction, ItemTblsGetFormulaParams, ItemTblsFindFormulaName);
		if (nCodeSize <= 0)
		{
			*(int *)((BYTE *)pRecord + nOffset) = -1;
			return;
		}
		*(int *)((BYTE *)pRecord + nOffset) = DataTblsAppendFormulaCode(&sgtDataTables.tItemsCode.pbCode, &sgtDataTables.tItemsCode.nUsed, &sgtDataTables.tItemsCode.nSize, abCode, nCodeSize);
	}
}

void __fastcall ItemTblsLoadItems(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(ITEMSTXT, code), &sgtDataTables.ptItemsIndex },
		{ "namestr", EXCEL_TYPE_CALLWORD, 0, offsetof(ITEMSTXT, namestr), DataTblsFindStringId },
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, version), NULL },
		{ "compactsave", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, compactsave), NULL },
		{ "type", EXCEL_TYPE_CODETOWORD, 0, offsetof(ITEMSTXT, type), &sgtDataTables.ptItemTypesIndex },
		{ "type2", EXCEL_TYPE_CODETOWORD, 0, offsetof(ITEMSTXT, type2), &sgtDataTables.ptItemTypesIndex },
		{ "hit class", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMSTXT, bHitClass), &sgtDataTables.ptHitClassIndex },
		{ "gemapplytype", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, gemapplytype), NULL },
		{ "levelreq", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, levelreq), NULL },
		{ "magic lvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, magic_lvl), NULL },
		{ "auto prefix", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, auto_prefix), NULL },
		{ "gamble cost", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, gamble_cost), NULL },
		{ "alternategfx", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, alternategfx), NULL },
		{ "spawnable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, spawnable), NULL },
		{ "rarity", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, rarity), NULL },
		{ "level", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, level), NULL },
		{ "mindam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, mindam), NULL },
		{ "maxdam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, maxdam), NULL },
		{ "2handmindam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bTwoHandMinDam), NULL },
		{ "2handmaxdam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bTwoHandMaxDam), NULL },
		{ "minmisdam", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, minmisdam), NULL },
		{ "maxmisdam", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, maxmisdam), NULL },
		{ "minac", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, minac), NULL },
		{ "maxac", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, maxac), NULL },
		{ "block", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, block), NULL },
		{ "absorbs", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, absorbs), NULL },
		{ "rangeadder", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, rangeadder), NULL },
		{ "speed", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, speed), NULL },
		{ "strbonus", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, strbonus), NULL },
		{ "dexbonus", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, dexbonus), NULL },
		{ "reqstr", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, reqstr), NULL },
		{ "reqdex", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, reqdex), NULL },
		{ "invwidth", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, invwidth), NULL },
		{ "invheight", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, invheight), NULL },
		{ "stackable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, stackable), NULL },
		{ "minstack", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, minstack), NULL },
		{ "maxstack", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, maxstack), NULL },
		{ "spawnstack", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, spawnstack), NULL },
		{ "flippyfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, flippyfile), NULL },
		{ "invfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, invfile), NULL },
		{ "uniqueinvfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, uniqueinvfile), NULL },
		{ "setinvfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, setinvfile), NULL },
		{ "durability", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, durability), NULL },
		{ "nodurability", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, nodurability), NULL },
		{ "missile", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, missile), NULL },
		{ "component", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, component), NULL },
		{ "cost", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, cost), NULL },
		{ "normcode", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, normcode), NULL },
		{ "ubercode", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, ubercode), NULL },
		{ "ultracode", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, ultracode), NULL },
		{ "wclass", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, wclass), NULL },
		{ "2handedwclass", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, dwTwoHandedWClass), NULL },
		{ "1or2handed", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bOneOrTwoHanded), NULL },
		{ "BetterGem", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, BetterGem), NULL },
		{ "rArm", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, rArm), NULL },
		{ "lArm", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, lArm), NULL },
		{ "torso", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, torso), NULL },
		{ "legs", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, legs), NULL },
		{ "rspad", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, rspad), NULL },
		{ "lspad", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, lspad), NULL },
		{ "2handed", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bTwoHanded), NULL },
		{ "useable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, useable), NULL },
		{ "subtype", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, subtype), NULL },
		{ "dropsound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTXT, dropsound), &sgtDataTables.ptSoundsIndex },
		{ "dropsfxframe", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, dropsfxframe), NULL },
		{ "usesound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTXT, usesound), &sgtDataTables.ptSoundsIndex },
		{ "unique", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, unique), NULL },
		{ "quest", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, quest), NULL },
		{ "questdiffcheck", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, questdiffcheck), NULL },
		{ "transparent", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, transparent), NULL },
		{ "transtbl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, transtbl), NULL },
		{ "lightradius", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, lightradius), NULL },
		{ "belt", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, belt), NULL },
		{ "autobelt", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, autobelt), NULL },
		{ "missiletype", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, missiletype), NULL },
		{ "spellicon", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, spellicon), NULL },
		{ "durwarning", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, durwarning), NULL },
		{ "qntwarning", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, qntwarning), NULL },
		{ "hasinv", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, hasinv), NULL },
		{ "gemsockets", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, gemsockets), NULL },
		{ "gemoffset", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, gemoffset), NULL },
		{ "pSpell", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, pSpell), NULL },
		{ "state", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTXT, state), &sgtDataTables.ptStatesIndex },
		{ "cstate1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTXT, cstate[0]), &sgtDataTables.ptStatesIndex },
		{ "cstate2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTXT, cstate[1]), &sgtDataTables.ptStatesIndex },
		{ "len", EXCEL_TYPE_FORMULA, 0, offsetof(ITEMSTXT, len), ItemTblsCompileItemsCode },
		{ "stat1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTXT, stat[0]), &sgtDataTables.ptItemStatCostIndex },
		{ "calc1", EXCEL_TYPE_FORMULA, 0, offsetof(ITEMSTXT, calc[0]), ItemTblsCompileItemsCode },
		{ "stat2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTXT, stat[1]), &sgtDataTables.ptItemStatCostIndex },
		{ "calc2", EXCEL_TYPE_FORMULA, 0, offsetof(ITEMSTXT, calc[1]), ItemTblsCompileItemsCode },
		{ "stat3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTXT, stat[2]), &sgtDataTables.ptItemStatCostIndex },
		{ "calc3", EXCEL_TYPE_FORMULA, 0, offsetof(ITEMSTXT, calc[2]), ItemTblsCompileItemsCode },
		{ "spelldesc", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, spelldesc), NULL },
		{ "spelldescstr", EXCEL_TYPE_CALLWORD, 0, offsetof(ITEMSTXT, spelldescstr), DataTblsFindStringId },
		{ "spelldesccalc", EXCEL_TYPE_FORMULA, 0, offsetof(ITEMSTXT, spelldesccalc), ItemTblsCompileItemsCode },
		{ "SkipName", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, SkipName), NULL },
		{ "bitfield1", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, bitfield1), NULL },
		{ "CharsiMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[2]), NULL },
		{ "CharsiMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[2]), NULL },
		{ "CharsiMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[2]), NULL },
		{ "CharsiMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[2]), NULL },
		{ "CharsiMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[2]), NULL },
		{ "GheedMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[1]), NULL },
		{ "GheedMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[1]), NULL },
		{ "GheedMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[1]), NULL },
		{ "GheedMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[1]), NULL },
		{ "GheedMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[1]), NULL },
		{ "AkaraMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[0]), NULL },
		{ "AkaraMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[0]), NULL },
		{ "AkaraMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[0]), NULL },
		{ "AkaraMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[0]), NULL },
		{ "AkaraMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[0]), NULL },
		{ "FaraMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[3]), NULL },
		{ "FaraMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[3]), NULL },
		{ "FaraMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[3]), NULL },
		{ "FaraMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[3]), NULL },
		{ "FaraMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[3]), NULL },
		{ "LysanderMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[4]), NULL },
		{ "LysanderMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[4]), NULL },
		{ "LysanderMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[4]), NULL },
		{ "LysanderMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[4]), NULL },
		{ "LysanderMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[4]), NULL },
		{ "DrognanMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[5]), NULL },
		{ "DrognanMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[5]), NULL },
		{ "DrognanMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[5]), NULL },
		{ "DrognanMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[5]), NULL },
		{ "DrognanMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[5]), NULL },
		{ "HraltiMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[6]), NULL },
		{ "HraltiMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[6]), NULL },
		{ "HraltiMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[6]), NULL },
		{ "HraltiMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[6]), NULL },
		{ "HraltiMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[6]), NULL },
		{ "AlkorMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[7]), NULL },
		{ "AlkorMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[7]), NULL },
		{ "AlkorMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[7]), NULL },
		{ "AlkorMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[7]), NULL },
		{ "AlkorMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[7]), NULL },
		{ "OrmusMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[8]), NULL },
		{ "OrmusMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[8]), NULL },
		{ "OrmusMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[8]), NULL },
		{ "OrmusMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[8]), NULL },
		{ "OrmusMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[8]), NULL },
		{ "ElzixMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[9]), NULL },
		{ "ElzixMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[9]), NULL },
		{ "ElzixMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[9]), NULL },
		{ "ElzixMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[9]), NULL },
		{ "ElzixMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[9]), NULL },
		{ "AshearaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[10]), NULL },
		{ "AshearaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[10]), NULL },
		{ "AshearaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[10]), NULL },
		{ "AshearaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[10]), NULL },
		{ "AshearaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[10]), NULL },
		{ "CainMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[11]), NULL },
		{ "CainMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[11]), NULL },
		{ "CainMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[11]), NULL },
		{ "CainMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[11]), NULL },
		{ "CainMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[11]), NULL },
		{ "HalbuMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[12]), NULL },
		{ "HalbuMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[12]), NULL },
		{ "HalbuMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[12]), NULL },
		{ "HalbuMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[12]), NULL },
		{ "HalbuMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[12]), NULL },
		{ "JamellaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[13]), NULL },
		{ "JamellaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[13]), NULL },
		{ "JamellaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[13]), NULL },
		{ "JamellaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[13]), NULL },
		{ "JamellaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[13]), NULL },
		{ "MalahMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[14]), NULL },
		{ "MalahMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[14]), NULL },
		{ "MalahMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[14]), NULL },
		{ "MalahMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[14]), NULL },
		{ "MalahMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[14]), NULL },
		{ "LarzukMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[15]), NULL },
		{ "LarzukMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[15]), NULL },
		{ "LarzukMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[15]), NULL },
		{ "LarzukMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[15]), NULL },
		{ "LarzukMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[15]), NULL },
		{ "DrehyaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[16]), NULL },
		{ "DrehyaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[16]), NULL },
		{ "DrehyaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[16]), NULL },
		{ "DrehyaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[16]), NULL },
		{ "DrehyaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[16]), NULL },
		{ "Transmogrify", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, Transmogrify), NULL },
		{ "TMogType", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, TMogType), NULL },
		{ "TMogMin", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, TMogMin), NULL },
		{ "TMogMax", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, TMogMax), NULL },
		{ "Transform", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Transform), NULL },
		{ "InvTrans", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, InvTrans), NULL },
		{ "PermStoreItem", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, PermStoreItem), NULL },
		{ "multibuy", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, multibuy), NULL },
		{ "NightmareUpgrade", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, NightmareUpgrade), NULL },
		{ "HellUpgrade", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, HellUpgrade), NULL },
		{ "Nameable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Nameable), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTITEMSTXT ptWeapons;
	PTITEMSTXT ptArmor;
	PTITEMSTXT ptMisc;
	PTITEMSTXT ptStats;
	int nOld;
	int i;

#line 392
	sgtDataTables.ptItemsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	ptWeapons = (PTITEMSTXT)DataTblsAllocAndTokenize(hArchive, "weapons", tDesc, &sgtItemStatsDataTblDesc.nWeapons, sizeof(ITEMSTXT));
	ptArmor = (PTITEMSTXT)DataTblsAllocAndTokenize(hArchive, "armor", tDesc, &sgtItemStatsDataTblDesc.nArmor, sizeof(ITEMSTXT));
	ptMisc = (PTITEMSTXT)DataTblsAllocAndTokenize(hArchive, "misc", tDesc, &sgtItemStatsDataTblDesc.nMisc, sizeof(ITEMSTXT));
	sgtItemStatsDataTblDesc.nSize = sgtItemStatsDataTblDesc.nWeapons + sgtItemStatsDataTblDesc.nArmor + sgtItemStatsDataTblDesc.nMisc;
#line 399
	ptStats = (PTITEMSTXT)D2ALLOCPOOL(NULL, sgtItemStatsDataTblDesc.nSize * sizeof(ITEMSTXT));
	sgtItemStatsDataTblDesc.ptItemStats = ptStats;
	sgtItemStatsDataTblDesc.ptWeaponsStart = ptStats;
	memcpy(ptStats, ptWeapons, sgtItemStatsDataTblDesc.nWeapons * sizeof(ITEMSTXT));
	ptStats += sgtItemStatsDataTblDesc.nWeapons;
	sgtItemStatsDataTblDesc.ptArmorStart = ptStats;
	memcpy(ptStats, ptArmor, sgtItemStatsDataTblDesc.nArmor * sizeof(ITEMSTXT));
	ptStats += sgtItemStatsDataTblDesc.nArmor;
	sgtItemStatsDataTblDesc.ptMiscStart = ptStats;
	memcpy(ptStats, ptMisc, sgtItemStatsDataTblDesc.nMisc * sizeof(ITEMSTXT));
	DataTblsFreeBlock(ptWeapons);
	DataTblsFreeBlock(ptArmor);
	DataTblsFreeBlock(ptMisc);
	DataTblsLoadFormulaCode(hArchive, "itemscode", &sgtDataTables.tItemsCode.pbCode, &sgtDataTables.tItemsCode.nUsed, &sgtDataTables.tItemsCode.nSize);
	if (!sgtDataTables.bCompileTables)
	{
		for (i = 0; i < sgtItemStatsDataTblDesc.nSize; i++)
			ExcelIndexAddCode(sgtDataTables.ptItemsIndex, sgtItemStatsDataTblDesc.ptItemStats[i].code);
	}
#line 431
	sgtItemStatsDataTblDesc.pwIndexOldToCurrent = (WORD *)D2ALLOCPOOL(NULL, sgtItemStatsDataTblDesc.nSize * sizeof(WORD));
	memset(sgtItemStatsDataTblDesc.pwIndexOldToCurrent, 0, sgtItemStatsDataTblDesc.nSize * sizeof(WORD));
	nOld = 0;
	for (i = 0, ptStats = sgtItemStatsDataTblDesc.ptItemStats; i < sgtItemStatsDataTblDesc.nSize; ptStats++, i++)
	{
		if (ptStats->version == 0)
			sgtItemStatsDataTblDesc.pwIndexOldToCurrent[nOld++] = (WORD)i;
	}
}

void __fastcall ItemTblsFreeItems(void)
{
	ExcelIndexFree(sgtDataTables.ptItemsIndex);
	if (sgtItemStatsDataTblDesc.ptItemStats)
	{
#line 456
		D2FREEPOOL(NULL, sgtItemStatsDataTblDesc.ptItemStats);
	}
	if (sgtItemStatsDataTblDesc.pwIndexOldToCurrent)
	{
#line 459
		D2FREEPOOL(NULL, sgtItemStatsDataTblDesc.pwIndexOldToCurrent);
	}
	sgtItemStatsDataTblDesc.ptItemStats = NULL;
}

ITEMSTATSDATATBLDESC * __fastcall ItemTblsGetItemStatsDesc(void)
{
	return &sgtItemStatsDataTblDesc;
}

DWORD __stdcall ItemTblsGetItemIndex(int nIndex)
{
	if (nIndex >= sgtItemStatsDataTblDesc.nSize)
		return -1;
	if (nIndex < 0)
		return -1;
#line 482
	D2ASSERT(sgtItemStatsDataTblDesc.pwIndexOldToCurrent);
	return sgtItemStatsDataTblDesc.pwIndexOldToCurrent[nIndex];
}

PTITEMSTXT __stdcall ItemTblsGetItemStats(DWORD nIndex)
{
	if (nIndex >= sgtItemStatsDataTblDesc.nSize)
		return NULL;
#line 495
	D2ASSERT(sgtItemStatsDataTblDesc.ptItemStats);
	return &sgtItemStatsDataTblDesc.ptItemStats[nIndex];
}

PTITEMSTXT __stdcall ItemTblsFindItemByCode(DWORD dwCode, int *pnIndex)
{
	int nIndex;

	nIndex = ExcelIndexGetIndexFromCode(sgtDataTables.ptItemsIndex, dwCode, 0);
	if (nIndex < 0)
	{
		*pnIndex = 0;
		return NULL;
	}
	*pnIndex = nIndex;
	return &sgtItemStatsDataTblDesc.ptItemStats[nIndex];
}

int __stdcall ItemTblsFindItemIndexByCode(DWORD dwCode)
{
	return ExcelIndexGetIndexFromCode(sgtDataTables.ptItemsIndex, dwCode, 0);
}

void __fastcall ItemTblsReadParam(char *pszText, BYTE *pbRecord, int nOffset, int nLength, int nRow, int nColumn)
{
	int *pnField;
	int nId;

	if (!pbRecord)
		return;
	pnField = (int *)(pbRecord + nOffset);
	if (pszText && pszText[0])
	{
		if (pszText[0] == '-' || (pszText[0] >= '0' && pszText[0] <= '9'))
		{
			*pnField = atoi(pszText);
			return;
		}
		if (sgtDataTables.ptSkillsIndex)
		{
			nId = ExcelIndexGetIndexFromStr(sgtDataTables.ptSkillsIndex, pszText, 0);
			if (nId >= 0)
			{
				*pnField = nId;
				return;
			}
		}
		if (sgtDataTables.ptMonTypeIndex)
		{
			nId = ExcelIndexGetIndexFromStr(sgtDataTables.ptMonTypeIndex, pszText, 0);
			if (nId >= 0)
			{
				*pnField = nId;
				return;
			}
		}
		if (sgtDataTables.ptStatesIndex)
		{
			nId = ExcelIndexGetIndexFromStr(sgtDataTables.ptStatesIndex, pszText, 0);
			if (nId >= 0)
			{
				*pnField = nId;
				return;
			}
		}
		*pnField = 0;
		ErrorManagerLog("Failed to parse '%s' line %d", pszText, nRow);
		return;
	}
	*pnField = 0;
}

void __fastcall ItemTblsLoadMagicAffixes(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "name", EXCEL_TYPE_STRING, 31, 0, NULL },
		{ "spawnable", EXCEL_TYPE_BYTE, 0, 84, NULL },
		{ "level", EXCEL_TYPE_DWORD, 0, 88, NULL },
		{ "group", EXCEL_TYPE_DWORD, 0, 92, NULL },
		{ "version", EXCEL_TYPE_WORD, 0, 34, NULL },
		{ "divide", EXCEL_TYPE_DWORD, 0, 132, NULL },
		{ "multiply", EXCEL_TYPE_DWORD, 0, 136, NULL },
		{ "add", EXCEL_TYPE_DWORD, 0, 140, NULL },
		{ "rare", EXCEL_TYPE_BYTE, 0, 100, NULL },
		{ "maxlevel", EXCEL_TYPE_DWORD, 0, 96, NULL },
		{ "levelreq", EXCEL_TYPE_BYTE, 0, 101, NULL },
		{ "classspecific", EXCEL_TYPE_CODETOBYTE, 0, 102, &sgtDataTables.ptPlayerClassIndex },
		{ "class", EXCEL_TYPE_CODETOBYTE, 0, 103, &sgtDataTables.ptPlayerClassIndex },
		{ "classlevelreq", EXCEL_TYPE_BYTE, 0, 104, NULL },
		{ "itype1", EXCEL_TYPE_CODETOWORD, 0, 106, &sgtDataTables.ptItemTypesIndex },
		{ "itype2", EXCEL_TYPE_CODETOWORD, 0, 108, &sgtDataTables.ptItemTypesIndex },
		{ "itype3", EXCEL_TYPE_CODETOWORD, 0, 110, &sgtDataTables.ptItemTypesIndex },
		{ "itype4", EXCEL_TYPE_CODETOWORD, 0, 112, &sgtDataTables.ptItemTypesIndex },
		{ "itype5", EXCEL_TYPE_CODETOWORD, 0, 114, &sgtDataTables.ptItemTypesIndex },
		{ "itype6", EXCEL_TYPE_CODETOWORD, 0, 116, &sgtDataTables.ptItemTypesIndex },
		{ "itype7", EXCEL_TYPE_CODETOWORD, 0, 118, &sgtDataTables.ptItemTypesIndex },
		{ "etype1", EXCEL_TYPE_CODETOWORD, 0, 120, &sgtDataTables.ptItemTypesIndex },
		{ "etype2", EXCEL_TYPE_CODETOWORD, 0, 122, &sgtDataTables.ptItemTypesIndex },
		{ "etype3", EXCEL_TYPE_CODETOWORD, 0, 124, &sgtDataTables.ptItemTypesIndex },
		{ "etype4", EXCEL_TYPE_CODETOWORD, 0, 126, &sgtDataTables.ptItemTypesIndex },
		{ "etype5", EXCEL_TYPE_CODETOWORD, 0, 128, &sgtDataTables.ptItemTypesIndex },
		{ "transformcolor", EXCEL_TYPE_CODETOBYTE, 0, 86, &sgtDataTables.ptColorsIndex },
		{ "frequency", EXCEL_TYPE_BYTE, 0, 130, NULL },
		{ "mod1code", EXCEL_TYPE_NAMETODWORD, 0, 36, &sgtDataTables.ptPropertiesIndex },
		{ "mod1param", EXCEL_TYPE_FORMULA, 0, 40, ItemTblsReadParam },
		{ "mod1min", EXCEL_TYPE_DWORD, 0, 44, NULL },
		{ "mod1max", EXCEL_TYPE_DWORD, 0, 48, NULL },
		{ "mod2code", EXCEL_TYPE_NAMETODWORD, 0, 52, &sgtDataTables.ptPropertiesIndex },
		{ "mod2param", EXCEL_TYPE_FORMULA, 0, 56, ItemTblsReadParam },
		{ "mod2min", EXCEL_TYPE_DWORD, 0, 60, NULL },
		{ "mod2max", EXCEL_TYPE_DWORD, 0, 64, NULL },
		{ "mod3code", EXCEL_TYPE_NAMETODWORD, 0, 68, &sgtDataTables.ptPropertiesIndex },
		{ "mod3param", EXCEL_TYPE_FORMULA, 0, 72, ItemTblsReadParam },
		{ "mod3min", EXCEL_TYPE_DWORD, 0, 76, NULL },
		{ "mod3max", EXCEL_TYPE_DWORD, 0, 80, NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	int nSuffixes;
	int nPrefixes;
	int nAutoMagic;
	PTMAGICAFFIXTXT ptSuffixes;
	PTMAGICAFFIXTXT ptPrefixes;
	PTMAGICAFFIXTXT ptAutoMagic;
	Unicode *pString;
	int i;

	ptSuffixes = (PTMAGICAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "magicsuffix", tDesc, &nSuffixes, sizeof(MAGICAFFIXTXT));
	ptPrefixes = (PTMAGICAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "magicprefix", tDesc, &nPrefixes, sizeof(MAGICAFFIXTXT));
	ptAutoMagic = (PTMAGICAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "automagic", tDesc, &nAutoMagic, sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.nSize = nAutoMagic + nPrefixes + nSuffixes;
#line 661
	sgtMagicItemModsDataTblDesc.ptItemMods = (PTMAGICAFFIXTXT)D2ALLOCPOOL(NULL, sgtMagicItemModsDataTblDesc.nSize * sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.ptSuffixes = sgtMagicItemModsDataTblDesc.ptItemMods;
	memcpy(sgtMagicItemModsDataTblDesc.ptSuffixes, ptSuffixes, nSuffixes * sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.ptPrefixes = &sgtMagicItemModsDataTblDesc.ptSuffixes[nSuffixes];
	memcpy(sgtMagicItemModsDataTblDesc.ptPrefixes, ptPrefixes, nPrefixes * sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.ptAutoMagic = &sgtMagicItemModsDataTblDesc.ptPrefixes[nPrefixes];
	memcpy(sgtMagicItemModsDataTblDesc.ptAutoMagic, ptAutoMagic, nAutoMagic * sizeof(MAGICAFFIXTXT));
	DataTblsFreeBlock(ptSuffixes);
	DataTblsFreeBlock(ptPrefixes);
	DataTblsFreeBlock(ptAutoMagic);
	pString = NULL;
	for (i = 0; i < sgtMagicItemModsDataTblDesc.nSize; i++)
		sgtMagicItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtMagicItemModsDataTblDesc.ptItemMods[i].name, &pString);
}

void __fastcall ItemTblsFreeMagicAffixes(void)
{
	if (sgtMagicItemModsDataTblDesc.ptItemMods)
	{
#line 693
		D2FREEPOOL(NULL, sgtMagicItemModsDataTblDesc.ptItemMods);
	}
	sgtMagicItemModsDataTblDesc.ptItemMods = NULL;
}

MAGICITEMMODSDATATBLDESC * __fastcall ItemTblsGetMagicAffixDesc(void)
{
	return &sgtMagicItemModsDataTblDesc;
}

PTMAGICAFFIXTXT __stdcall ItemTblsGetMagicAffix(int nIndex)
{
#line 710
	D2ASSERT(sgtMagicItemModsDataTblDesc.ptItemMods);
	if (nIndex <= sgtMagicItemModsDataTblDesc.nSize && nIndex > 0)
		return &sgtMagicItemModsDataTblDesc.ptItemMods[nIndex - 1];
	return NULL;
}

void __fastcall ItemTblsLoadRareAffixes(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "name", EXCEL_TYPE_STRING, 31, 38, NULL },
		{ "version", EXCEL_TYPE_WORD, 0, 14, NULL },
		{ "itype1", EXCEL_TYPE_CODETOWORD, 0, 16, &sgtDataTables.ptItemTypesIndex },
		{ "itype2", EXCEL_TYPE_CODETOWORD, 0, 18, &sgtDataTables.ptItemTypesIndex },
		{ "itype3", EXCEL_TYPE_CODETOWORD, 0, 20, &sgtDataTables.ptItemTypesIndex },
		{ "itype4", EXCEL_TYPE_CODETOWORD, 0, 22, &sgtDataTables.ptItemTypesIndex },
		{ "itype5", EXCEL_TYPE_CODETOWORD, 0, 24, &sgtDataTables.ptItemTypesIndex },
		{ "itype6", EXCEL_TYPE_CODETOWORD, 0, 26, &sgtDataTables.ptItemTypesIndex },
		{ "itype7", EXCEL_TYPE_CODETOWORD, 0, 28, &sgtDataTables.ptItemTypesIndex },
		{ "etype1", EXCEL_TYPE_CODETOWORD, 0, 30, &sgtDataTables.ptItemTypesIndex },
		{ "etype2", EXCEL_TYPE_CODETOWORD, 0, 32, &sgtDataTables.ptItemTypesIndex },
		{ "etype3", EXCEL_TYPE_CODETOWORD, 0, 34, &sgtDataTables.ptItemTypesIndex },
		{ "etype4", EXCEL_TYPE_CODETOWORD, 0, 36, &sgtDataTables.ptItemTypesIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	int nSuffixes;
	int nPrefixes;
	PTRAREAFFIXTXT ptSuffixes;
	PTRAREAFFIXTXT ptPrefixes;
	Unicode *pString;
	int i;

	ptSuffixes = (PTRAREAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "raresuffix", tDesc, &nSuffixes, sizeof(RAREAFFIXTXT));
	ptPrefixes = (PTRAREAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "rareprefix", tDesc, &nPrefixes, sizeof(RAREAFFIXTXT));
	sgtRareItemModsDataTblDesc.nSize = nSuffixes + nPrefixes;
#line 754
	sgtRareItemModsDataTblDesc.ptItemMods = (PTRAREAFFIXTXT)D2ALLOCPOOL(NULL, sgtRareItemModsDataTblDesc.nSize * sizeof(RAREAFFIXTXT));
	sgtRareItemModsDataTblDesc.ptSuffixes = sgtRareItemModsDataTblDesc.ptItemMods;
	memcpy(sgtRareItemModsDataTblDesc.ptSuffixes, ptSuffixes, nSuffixes * sizeof(RAREAFFIXTXT));
	sgtRareItemModsDataTblDesc.ptPrefixes = &sgtRareItemModsDataTblDesc.ptSuffixes[nSuffixes];
	memcpy(sgtRareItemModsDataTblDesc.ptPrefixes, ptPrefixes, nPrefixes * sizeof(RAREAFFIXTXT));
	DataTblsFreeBlock(ptSuffixes);
	DataTblsFreeBlock(ptPrefixes);
	pString = NULL;
	for (i = 0; i < sgtRareItemModsDataTblDesc.nSize; i++)
		sgtRareItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtRareItemModsDataTblDesc.ptItemMods[i].name, &pString);
}

void __fastcall ItemTblsFreeRareAffixes(void)
{
	if (sgtRareItemModsDataTblDesc.ptItemMods)
	{
#line 777
		D2FREEPOOL(NULL, sgtRareItemModsDataTblDesc.ptItemMods);
	}
	sgtRareItemModsDataTblDesc.ptItemMods = NULL;
}

RAREITEMMODSDATATBLDESC * __fastcall ItemTblsGetRareAffixDesc(void)
{
	return &sgtRareItemModsDataTblDesc;
}

PTRAREAFFIXTXT __stdcall ItemTblsGetRareAffix(int nIndex)
{
	if (nIndex <= sgtRareItemModsDataTblDesc.nSize && nIndex > 0)
	{
#line 797
		D2ASSERT(sgtRareItemModsDataTblDesc.ptItemMods);
		return &sgtRareItemModsDataTblDesc.ptItemMods[nIndex - 1];
	}
	return NULL;
}

void __fastcall ItemTblsLoadUniqueItems(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "index", EXCEL_TYPE_STRING, 31, offsetof(UNIQUEITEMSTXT, index), NULL },
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(UNIQUEITEMSTXT, version), NULL },
		{ "enabled", EXCEL_TYPE_BIT, 0, offsetof(UNIQUEITEMSTXT, abFlags), NULL },
		{ "ladder", EXCEL_TYPE_BIT, 3, offsetof(UNIQUEITEMSTXT, abFlags), NULL },
		{ "code", EXCEL_TYPE_CODE, 0, offsetof(UNIQUEITEMSTXT, code), NULL },
		{ "rarity", EXCEL_TYPE_WORD, 0, offsetof(UNIQUEITEMSTXT, rarity), NULL },
		{ "lvl", EXCEL_TYPE_WORD, 0, offsetof(UNIQUEITEMSTXT, lvl), NULL },
		{ "lvl req", EXCEL_TYPE_WORD, 0, offsetof(UNIQUEITEMSTXT, lvl_req), NULL },
		{ "nolimit", EXCEL_TYPE_BIT, 1, offsetof(UNIQUEITEMSTXT, abFlags), NULL },
		{ "carry1", EXCEL_TYPE_BIT, 2, offsetof(UNIQUEITEMSTXT, abFlags), NULL },
		{ "chrtransform", EXCEL_TYPE_CODETOBYTE, 0, offsetof(UNIQUEITEMSTXT, chrtransform), &sgtDataTables.ptColorsIndex },
		{ "invtransform", EXCEL_TYPE_CODETOBYTE, 0, offsetof(UNIQUEITEMSTXT, invtransform), &sgtDataTables.ptColorsIndex },
		{ "flippyfile", EXCEL_TYPE_STRING, 31, offsetof(UNIQUEITEMSTXT, flippyfile), NULL },
		{ "invfile", EXCEL_TYPE_STRING, 31, offsetof(UNIQUEITEMSTXT, invfile), NULL },
		{ "cost mult", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, cost_mult), NULL },
		{ "cost add", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, cost_add), NULL },
		{ "dropsound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(UNIQUEITEMSTXT, dropsound), &sgtDataTables.ptSoundsIndex },
		{ "dropsfxframe", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUEITEMSTXT, dropsfxframe), NULL },
		{ "usesound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(UNIQUEITEMSTXT, usesound), &sgtDataTables.ptSoundsIndex },
		{ "prop1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par1", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].param), ItemTblsReadParam },
		{ "min1", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].nModMin), NULL },
		{ "max1", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].nModMax), NULL },
		{ "prop2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par2", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].param), ItemTblsReadParam },
		{ "min2", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].nModMin), NULL },
		{ "max2", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].nModMax), NULL },
		{ "prop3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par3", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].param), ItemTblsReadParam },
		{ "min3", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].nModMin), NULL },
		{ "max3", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].nModMax), NULL },
		{ "prop4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par4", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].param), ItemTblsReadParam },
		{ "min4", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].nModMin), NULL },
		{ "max4", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].nModMax), NULL },
		{ "prop5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par5", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].param), ItemTblsReadParam },
		{ "min5", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].nModMin), NULL },
		{ "max5", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].nModMax), NULL },
		{ "prop6", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par6", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].param), ItemTblsReadParam },
		{ "min6", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].nModMin), NULL },
		{ "max6", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].nModMax), NULL },
		{ "prop7", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par7", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].param), ItemTblsReadParam },
		{ "min7", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].nModMin), NULL },
		{ "max7", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].nModMax), NULL },
		{ "prop8", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par8", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].param), ItemTblsReadParam },
		{ "min8", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].nModMin), NULL },
		{ "max8", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].nModMax), NULL },
		{ "prop9", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par9", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].param), ItemTblsReadParam },
		{ "min9", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].nModMin), NULL },
		{ "max9", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].nModMax), NULL },
		{ "prop10", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par10", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].param), ItemTblsReadParam },
		{ "min10", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].nModMin), NULL },
		{ "max10", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].nModMax), NULL },
		{ "prop11", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[10].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par11", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[10].param), ItemTblsReadParam },
		{ "min11", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[10].nModMin), NULL },
		{ "max11", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[10].nModMax), NULL },
		{ "prop12", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[11].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par12", EXCEL_TYPE_FORMULA, 0, offsetof(UNIQUEITEMSTXT, itemmod[11].param), ItemTblsReadParam },
		{ "min12", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[11].nModMin), NULL },
		{ "max12", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[11].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTUNIQUEITEMSTXT ptUnique;
	Unicode *pString;
	int i;

#line 888
	sgtDataTables.ptUniqueItemsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptUniqueItemsTxt = (PTUNIQUEITEMSTXT)DataTblsAllocAndTokenize(hArchive, "uniqueitems", tDesc, &sgtDataTables.nNumUniqueItems, sizeof(UNIQUEITEMSTXT));
	if (sgtDataTables.nNumUniqueItems >= MAX_TABLE_ROWS)
#line 890
		ErrorManagerWarn("uniqueitems table exceeded maximum number of entries.", D2_THIS_FILE, __LINE__);
	for (i = 0; i < sgtDataTables.nNumUniqueItems; i++)
	{
		ptUnique = &sgtDataTables.ptUniqueItemsTxt[i];
		ptUnique->nIndex = i;
		ExcelIndexAddStr(sgtDataTables.ptUniqueItemsIndex, ptUnique->index);
		pString = NULL;
		ptUnique->wNameString = StrGetStringIdByKey(ptUnique->index, &pString);
		if (ptUnique->wNameString == 0)
			ptUnique->wNameString = STRING_NAME_MISSING;
	}
}

void __fastcall ItemTblsFreeUniqueItems(void)
{
	ExcelIndexFree(sgtDataTables.ptUniqueItemsIndex);
	DataTblsFreeBlock(sgtDataTables.ptUniqueItemsTxt);
	sgtDataTables.nNumUniqueItems = 0;
}

void __fastcall ItemTblsLoadSetItems(HD2ARCHIVE hArchive)
{
	EXCELFIELD tSetsDesc[] =
	{
		{ "index", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(SETSTXT, index), &sgtDataTables.ptSetsIndex },
		{ "name", EXCEL_TYPE_CALLWORD, 0, offsetof(SETSTXT, name), DataTblsFindStringId },
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(SETSTXT, version), NULL },
		{ "pcode2a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, pmod[0][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam2a", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, pmod[0][0].param), ItemTblsReadParam },
		{ "pmin2a", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[0][0].nModMin), NULL },
		{ "pmax2a", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[0][0].nModMax), NULL },
		{ "pcode2b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, pmod[0][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam2b", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, pmod[0][1].param), ItemTblsReadParam },
		{ "pmin2b", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[0][1].nModMin), NULL },
		{ "pmax2b", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[0][1].nModMax), NULL },
		{ "pcode3a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, pmod[1][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam3a", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, pmod[1][0].param), ItemTblsReadParam },
		{ "pmin3a", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[1][0].nModMin), NULL },
		{ "pmax3a", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[1][0].nModMax), NULL },
		{ "pcode3b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, pmod[1][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam3b", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, pmod[1][1].param), ItemTblsReadParam },
		{ "pmin3b", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[1][1].nModMin), NULL },
		{ "pmax3b", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[1][1].nModMax), NULL },
		{ "pcode4a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, pmod[2][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam4a", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, pmod[2][0].param), ItemTblsReadParam },
		{ "pmin4a", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[2][0].nModMin), NULL },
		{ "pmax4a", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[2][0].nModMax), NULL },
		{ "pcode4b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, pmod[2][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam4b", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, pmod[2][1].param), ItemTblsReadParam },
		{ "pmin4b", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[2][1].nModMin), NULL },
		{ "pmax4b", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[2][1].nModMax), NULL },
		{ "pcode5a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, pmod[3][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam5a", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, pmod[3][0].param), ItemTblsReadParam },
		{ "pmin5a", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[3][0].nModMin), NULL },
		{ "pmax5a", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[3][0].nModMax), NULL },
		{ "pcode5b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, pmod[3][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam5b", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, pmod[3][1].param), ItemTblsReadParam },
		{ "pmin5b", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[3][1].nModMin), NULL },
		{ "pmax5b", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, pmod[3][1].nModMax), NULL },
		{ "fcode1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, fmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam1", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, fmod[0].param), ItemTblsReadParam },
		{ "fmin1", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[0].nModMin), NULL },
		{ "fmax1", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[0].nModMax), NULL },
		{ "fcode2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, fmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam2", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, fmod[1].param), ItemTblsReadParam },
		{ "fmin2", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[1].nModMin), NULL },
		{ "fmax2", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[1].nModMax), NULL },
		{ "fcode3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, fmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam3", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, fmod[2].param), ItemTblsReadParam },
		{ "fmin3", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[2].nModMin), NULL },
		{ "fmax3", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[2].nModMax), NULL },
		{ "fcode4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, fmod[3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam4", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, fmod[3].param), ItemTblsReadParam },
		{ "fmin4", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[3].nModMin), NULL },
		{ "fmax4", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[3].nModMax), NULL },
		{ "fcode5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, fmod[4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam5", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, fmod[4].param), ItemTblsReadParam },
		{ "fmin5", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[4].nModMin), NULL },
		{ "fmax5", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[4].nModMax), NULL },
		{ "fcode6", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, fmod[5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam6", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, fmod[5].param), ItemTblsReadParam },
		{ "fmin6", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[5].nModMin), NULL },
		{ "fmax6", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[5].nModMax), NULL },
		{ "fcode7", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, fmod[6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam7", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, fmod[6].param), ItemTblsReadParam },
		{ "fmin7", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[6].nModMin), NULL },
		{ "fmax7", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[6].nModMax), NULL },
		{ "fcode8", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETSTXT, fmod[7].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam8", EXCEL_TYPE_FORMULA, 0, offsetof(SETSTXT, fmod[7].param), ItemTblsReadParam },
		{ "fmin8", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[7].nModMin), NULL },
		{ "fmax8", EXCEL_TYPE_DWORD, 0, offsetof(SETSTXT, fmod[7].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTSETITEMSTXT ptItem;
	PTSETSTXT ptSet;
	Unicode *pString;
	int i;

#line 1008
	sgtDataTables.ptSetsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptSetsTxt = (PTSETSTXT)DataTblsAllocAndTokenize(hArchive, "sets", tSetsDesc, &sgtDataTables.nNumSets, sizeof(SETSTXT));
	if (sgtDataTables.nNumSets >= MAX_TABLE_ROWS)
#line 1010
		ErrorManagerWarn("sets table exceeded maximum number of entries.", D2_THIS_FILE, __LINE__);

	EXCELFIELD tSetItemsDesc[] =
	{
		{ "index", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, index), NULL },
		{ "item", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, item), NULL },
		{ "set", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SETITEMSTXT, set), &sgtDataTables.ptSetsIndex },
		{ "lvl", EXCEL_TYPE_WORD, 0, offsetof(SETITEMSTXT, lvl), NULL },
		{ "lvl req", EXCEL_TYPE_WORD, 0, offsetof(SETITEMSTXT, lvl_req), NULL },
		{ "rarity", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, rarity), NULL },
		{ "cost mult", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, cost_mult), NULL },
		{ "cost add", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, cost_add), NULL },
		{ "chrtransform", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SETITEMSTXT, chrtransform), &sgtDataTables.ptColorsIndex },
		{ "invtransform", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SETITEMSTXT, invtransform), &sgtDataTables.ptColorsIndex },
		{ "flippyfile", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, flippyfile), NULL },
		{ "invfile", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, invfile), NULL },
		{ "dropsound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SETITEMSTXT, dropsound), &sgtDataTables.ptSoundsIndex },
		{ "dropsfxframe", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, dropsfxframe), NULL },
		{ "usesound", EXCEL_TYPE_NAMETOWORD, 0, offsetof(SETITEMSTXT, usesound), &sgtDataTables.ptSoundsIndex },
		{ "add func", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, add_func), NULL },
		{ "prop1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par1", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, itemmod[0].param), ItemTblsReadParam },
		{ "min1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0].nModMin), NULL },
		{ "max1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0].nModMax), NULL },
		{ "prop2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par2", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, itemmod[1].param), ItemTblsReadParam },
		{ "min2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1].nModMin), NULL },
		{ "max2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1].nModMax), NULL },
		{ "prop3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par3", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, itemmod[2].param), ItemTblsReadParam },
		{ "min3", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2].nModMin), NULL },
		{ "max3", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2].nModMax), NULL },
		{ "prop4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par4", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, itemmod[3].param), ItemTblsReadParam },
		{ "min4", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3].nModMin), NULL },
		{ "max4", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3].nModMax), NULL },
		{ "prop5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par5", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, itemmod[4].param), ItemTblsReadParam },
		{ "min5", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4].nModMin), NULL },
		{ "max5", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4].nModMax), NULL },
		{ "prop6", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par6", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, itemmod[5].param), ItemTblsReadParam },
		{ "min6", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5].nModMin), NULL },
		{ "max6", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5].nModMax), NULL },
		{ "prop7", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par7", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, itemmod[6].param), ItemTblsReadParam },
		{ "min7", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[6].nModMin), NULL },
		{ "max7", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[6].nModMax), NULL },
		{ "prop8", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[7].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par8", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, itemmod[7].param), ItemTblsReadParam },
		{ "min8", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[7].nModMin), NULL },
		{ "max8", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[7].nModMax), NULL },
		{ "prop9", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[8].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "par9", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, itemmod[8].param), ItemTblsReadParam },
		{ "min9", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[8].nModMin), NULL },
		{ "max9", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[8].nModMax), NULL },
		{ "aprop1a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, amod[0][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "apar1a", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, amod[0][0].param), ItemTblsReadParam },
		{ "amin1a", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[0][0].nModMin), NULL },
		{ "amax1a", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[0][0].nModMax), NULL },
		{ "aprop1b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, amod[0][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "apar1b", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, amod[0][1].param), ItemTblsReadParam },
		{ "amin1b", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[0][1].nModMin), NULL },
		{ "amax1b", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[0][1].nModMax), NULL },
		{ "aprop2a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, amod[1][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "apar2a", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, amod[1][0].param), ItemTblsReadParam },
		{ "amin2a", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[1][0].nModMin), NULL },
		{ "amax2a", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[1][0].nModMax), NULL },
		{ "aprop2b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, amod[1][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "apar2b", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, amod[1][1].param), ItemTblsReadParam },
		{ "amin2b", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[1][1].nModMin), NULL },
		{ "amax2b", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[1][1].nModMax), NULL },
		{ "aprop3a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, amod[2][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "apar3a", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, amod[2][0].param), ItemTblsReadParam },
		{ "amin3a", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[2][0].nModMin), NULL },
		{ "amax3a", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[2][0].nModMax), NULL },
		{ "aprop3b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, amod[2][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "apar3b", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, amod[2][1].param), ItemTblsReadParam },
		{ "amin3b", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[2][1].nModMin), NULL },
		{ "amax3b", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[2][1].nModMax), NULL },
		{ "aprop4a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, amod[3][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "apar4a", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, amod[3][0].param), ItemTblsReadParam },
		{ "amin4a", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[3][0].nModMin), NULL },
		{ "amax4a", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[3][0].nModMax), NULL },
		{ "aprop4b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, amod[3][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "apar4b", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, amod[3][1].param), ItemTblsReadParam },
		{ "amin4b", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[3][1].nModMin), NULL },
		{ "amax4b", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[3][1].nModMax), NULL },
		{ "aprop5a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, amod[4][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "apar5a", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, amod[4][0].param), ItemTblsReadParam },
		{ "amin5a", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[4][0].nModMin), NULL },
		{ "amax5a", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[4][0].nModMax), NULL },
		{ "aprop5b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, amod[4][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "apar5b", EXCEL_TYPE_FORMULA, 0, offsetof(SETITEMSTXT, amod[4][1].param), ItemTblsReadParam },
		{ "amin5b", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[4][1].nModMin), NULL },
		{ "amax5b", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, amod[4][1].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

#line 1115
	sgtDataTables.ptSetItemsIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptSetItemsTxt = (PTSETITEMSTXT)DataTblsAllocAndTokenize(hArchive, "setitems", tSetItemsDesc, &sgtDataTables.nNumSetItems, sizeof(SETITEMSTXT));
	if (sgtDataTables.nNumSetItems >= MAX_TABLE_ROWS)
#line 1117
		ErrorManagerWarn("setitems table exceeded maximum number of entries.", D2_THIS_FILE, __LINE__);
	for (i = 0; i < sgtDataTables.nNumSetItems; i++)
	{
		ptItem = &sgtDataTables.ptSetItemsTxt[i];
		ptItem->nIndex = i;
		ExcelIndexAddStr(sgtDataTables.ptSetItemsIndex, ptItem->index);
		pString = NULL;
		ptItem->wNameString = StrGetStringIdByKey(ptItem->index, &pString);
		if (ptItem->wNameString == 0)
			ptItem->wNameString = STRING_NAME_MISSING;
		if (ptItem->set >= 0 && ptItem->set < sgtDataTables.nNumSets)
		{
			ptSet = &sgtDataTables.ptSetsTxt[ptItem->set];
			if (ptSet->nNumItems >= (int)arrsize(ptSet->aptItems))
				ErrorManagerLog("Error: too many items in set %d", ptSet->index);
			else
			{
				ptItem->version = ptSet->version;
				ptItem->nIndexInSet = ptSet->nNumItems;
				ptSet->aptItems[ptItem->nIndexInSet] = ptItem;
				ptSet->nNumItems++;
			}
		}
	}
}

void __fastcall ItemTblsFreeSetItems(void)
{
	ExcelIndexFree(sgtDataTables.ptSetsIndex);
	ExcelIndexFree(sgtDataTables.ptSetItemsIndex);
	DataTblsFreeBlock(sgtDataTables.ptSetItemsTxt);
	DataTblsFreeBlock(sgtDataTables.ptSetsTxt);
	sgtDataTables.nNumSets = 0;
	sgtDataTables.nNumSetItems = 0;
}

void __fastcall ItemTblsLoadQualityItems(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "nummods", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, nummods), NULL },
		{ "mod1code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "mod2code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "mod1param", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].param), NULL },
		{ "mod1min", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].nModMin), NULL },
		{ "mod1max", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].nModMax), NULL },
		{ "mod2param", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].param), NULL },
		{ "mod2min", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].nModMin), NULL },
		{ "mod2max", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].nModMax), NULL },
		{ "effect1", EXCEL_TYPE_STRING, 31, offsetof(QUALITYITEMSTXT, effect1), NULL },
		{ "effect2", EXCEL_TYPE_STRING, 31, offsetof(QUALITYITEMSTXT, effect2), NULL },
		{ "armor", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, armor), NULL },
		{ "weapon", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, weapon), NULL },
		{ "shield", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, shield), NULL },
		{ "scepter", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, scepter), NULL },
		{ "wand", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, wand), NULL },
		{ "staff", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, staff), NULL },
		{ "bow", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, bow), NULL },
		{ "boots", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, boots), NULL },
		{ "gloves", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, gloves), NULL },
		{ "belt", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, belt), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	Unicode *pString;
	int i;

	sgtHiqualityItemModsDataTblDesc.ptItemMods = (PTQUALITYITEMSTXT)DataTblsAllocAndTokenize(hArchive, "qualityitems", tDesc, &sgtHiqualityItemModsDataTblDesc.nSize, sizeof(QUALITYITEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtHiqualityItemModsDataTblDesc.nSize; i++)
	{
		if (sgtHiqualityItemModsDataTblDesc.ptItemMods[i].effect1[0])
			sgtHiqualityItemModsDataTblDesc.ptItemMods[i].wEffect1String = StrGetStringIdByKey(sgtHiqualityItemModsDataTblDesc.ptItemMods[i].effect1, &pString);
		if (sgtHiqualityItemModsDataTblDesc.ptItemMods[i].effect2[0])
			sgtHiqualityItemModsDataTblDesc.ptItemMods[i].wEffect2String = StrGetStringIdByKey(sgtHiqualityItemModsDataTblDesc.ptItemMods[i].effect2, &pString);
	}
}

void __fastcall ItemTblsFreeQualityItems(void)
{
	DataTblsFreeBlock(sgtHiqualityItemModsDataTblDesc.ptItemMods);
}

HIQUALITYITEMMODSDATATBLDESC * __fastcall ItemTblsGetQualityItemDesc(void)
{
	return &sgtHiqualityItemModsDataTblDesc;
}

PTQUALITYITEMSTXT __stdcall ItemTblsGetQualityItem(int nIndex)
{
	PTQUALITYITEMSTXT ptRow;

	if (nIndex < sgtHiqualityItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 1262
		D2ASSERT(sgtHiqualityItemModsDataTblDesc.ptItemMods);
		ptRow = sgtHiqualityItemModsDataTblDesc.ptItemMods + nIndex;
#line 1263
		D2ASSERT((sgtHiqualityItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadGems(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "name", EXCEL_TYPE_STRING, 31, offsetof(GEMSTXT, name), NULL },
		{ "letter", EXCEL_TYPE_STRING, 5, offsetof(GEMSTXT, letter), NULL },
		{ "code", EXCEL_TYPE_CODETODWORD, 0, offsetof(GEMSTXT, code), &sgtDataTables.ptItemsIndex },
		{ "transform", EXCEL_TYPE_BYTE, 0, offsetof(GEMSTXT, transform), NULL },
		{ "nummods", EXCEL_TYPE_BYTE, 0, offsetof(GEMSTXT, bNumProperties), NULL },
		{ "weaponmod1code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, weaponmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "weaponmod1param", EXCEL_TYPE_FORMULA, 0, offsetof(GEMSTXT, weaponmod[0].param), ItemTblsReadParam },
		{ "weaponmod1min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[0].nModMin), NULL },
		{ "weaponmod1max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[0].nModMax), NULL },
		{ "weaponmod2code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, weaponmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "weaponmod2param", EXCEL_TYPE_FORMULA, 0, offsetof(GEMSTXT, weaponmod[1].param), ItemTblsReadParam },
		{ "weaponmod2min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[1].nModMin), NULL },
		{ "weaponmod2max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[1].nModMax), NULL },
		{ "weaponmod3code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, weaponmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "weaponmod3param", EXCEL_TYPE_FORMULA, 0, offsetof(GEMSTXT, weaponmod[2].param), ItemTblsReadParam },
		{ "weaponmod3min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[2].nModMin), NULL },
		{ "weaponmod3max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[2].nModMax), NULL },
		{ "helmmod1code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, helmmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "helmmod1param", EXCEL_TYPE_FORMULA, 0, offsetof(GEMSTXT, helmmod[0].param), ItemTblsReadParam },
		{ "helmmod1min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[0].nModMin), NULL },
		{ "helmmod1max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[0].nModMax), NULL },
		{ "helmmod2code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, helmmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "helmmod2param", EXCEL_TYPE_FORMULA, 0, offsetof(GEMSTXT, helmmod[1].param), ItemTblsReadParam },
		{ "helmmod2min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[1].nModMin), NULL },
		{ "helmmod2max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[1].nModMax), NULL },
		{ "helmmod3code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, helmmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "helmmod3param", EXCEL_TYPE_FORMULA, 0, offsetof(GEMSTXT, helmmod[2].param), ItemTblsReadParam },
		{ "helmmod3min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[2].nModMin), NULL },
		{ "helmmod3max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[2].nModMax), NULL },
		{ "shieldmod1code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, shieldmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "shieldmod1param", EXCEL_TYPE_FORMULA, 0, offsetof(GEMSTXT, shieldmod[0].param), ItemTblsReadParam },
		{ "shieldmod1min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[0].nModMin), NULL },
		{ "shieldmod1max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[0].nModMax), NULL },
		{ "shieldmod2code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, shieldmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "shieldmod2param", EXCEL_TYPE_FORMULA, 0, offsetof(GEMSTXT, shieldmod[1].param), ItemTblsReadParam },
		{ "shieldmod2min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[1].nModMin), NULL },
		{ "shieldmod2max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[1].nModMax), NULL },
		{ "shieldmod3code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, shieldmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "shieldmod3param", EXCEL_TYPE_FORMULA, 0, offsetof(GEMSTXT, shieldmod[2].param), ItemTblsReadParam },
		{ "shieldmod3min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[2].nModMin), NULL },
		{ "shieldmod3max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[2].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	Unicode *pString;
	int i;

	sgtGemItemModsDataTblDesc.ptItemMods = (PTGEMSTXT)DataTblsAllocAndTokenize(hArchive, "gems", tDesc, &sgtGemItemModsDataTblDesc.nSize, sizeof(GEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtGemItemModsDataTblDesc.nSize; i++)
	{
		char szCode[4];

		szCode[0] = ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[0] == ' ' ? 0 : ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[0];
		szCode[1] = ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[1] == ' ' ? 0 : ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[1];
		szCode[2] = ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[2] == ' ' ? 0 : ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[2];
		szCode[3] = 0;
		sgtGemItemModsDataTblDesc.ptItemMods[i].wCodeString = StrGetStringIdByKey(szCode, &pString);
	}
	for (i = 0; i < sgtGemItemModsDataTblDesc.nSize; i++)
	{
		sgtItemStatsDataTblDesc.ptItemStats[i].gemoffset = -1;
		if (sgtGemItemModsDataTblDesc.ptItemMods[i].code >= 0)
			sgtItemStatsDataTblDesc.ptItemStats[sgtGemItemModsDataTblDesc.ptItemMods[i].code].gemoffset = i;
	}
}

void __fastcall ItemTblsFreeGems(void)
{
	DataTblsFreeBlock(sgtGemItemModsDataTblDesc.ptItemMods);
}

GEMITEMMODSDATATBLDESC * __fastcall ItemTblsGetGemDesc(void)
{
	return &sgtGemItemModsDataTblDesc;
}

PTGEMSTXT __stdcall ItemTblsGetGem(int nIndex)
{
	PTGEMSTXT ptRow;

	if (nIndex < sgtGemItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 1375
		D2ASSERT(sgtGemItemModsDataTblDesc.ptItemMods);
		ptRow = sgtGemItemModsDataTblDesc.ptItemMods + nIndex;
#line 1376
		D2ASSERT((sgtGemItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadBooks(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "name", EXCEL_TYPE_CALLWORD, 0, offsetof(BOOKSTXT, name), DataTblsFindStringId },
		{ "scrollspellcode", EXCEL_TYPE_CODE, 0, offsetof(BOOKSTXT, scrollspellcode), NULL },
		{ "bookspellcode", EXCEL_TYPE_CODE, 0, offsetof(BOOKSTXT, bookspellcode), NULL },
		{ "pSpell", EXCEL_TYPE_DWORD, 0, offsetof(BOOKSTXT, pSpell), NULL },
		{ "scrollskill", EXCEL_TYPE_NAMETODWORD, 0, offsetof(BOOKSTXT, scrollskill), &sgtDataTables.ptSkillsIndex },
		{ "bookskill", EXCEL_TYPE_NAMETODWORD, 0, offsetof(BOOKSTXT, bookskill), &sgtDataTables.ptSkillsIndex },
		{ "spellicon", EXCEL_TYPE_BYTE, 0, offsetof(BOOKSTXT, spellicon), NULL },
		{ "basecost", EXCEL_TYPE_DWORD, 0, offsetof(BOOKSTXT, basecost), NULL },
		{ "costpercharge", EXCEL_TYPE_DWORD, 0, offsetof(BOOKSTXT, costpercharge), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgtBookItemModsDataTblDesc.ptItemMods = (PTBOOKSTXT)DataTblsAllocAndTokenize(hArchive, "books", tDesc, &sgtBookItemModsDataTblDesc.nSize, sizeof(BOOKSTXT));
}

void __fastcall ItemTblsFreeBooks(void)
{
	DataTblsFreeBlock(sgtBookItemModsDataTblDesc.ptItemMods);
}

BOOKITEMMODSDATATBLDESC * __fastcall ItemTblsGetBookDesc(void)
{
	return &sgtBookItemModsDataTblDesc;
}

PTBOOKSTXT __stdcall ItemTblsGetBook(int nIndex)
{
	PTBOOKSTXT ptRow;

	if (nIndex < sgtBookItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 1432
		D2ASSERT(sgtBookItemModsDataTblDesc.ptItemMods);
		ptRow = sgtBookItemModsDataTblDesc.ptItemMods + nIndex;
#line 1433
		D2ASSERT((sgtBookItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadLowQualityItems(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Name", EXCEL_TYPE_STRING, 31, offsetof(LOWQUALITYITEMSTXT, Name), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	Unicode *pString;
	int i;

	sgtLowQualityItemModsDataTblDesc.ptItemMods = (PTLOWQUALITYITEMSTXT)DataTblsAllocAndTokenize(hArchive, "lowqualityitems", tDesc, &sgtLowQualityItemModsDataTblDesc.nSize, sizeof(LOWQUALITYITEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtLowQualityItemModsDataTblDesc.nSize; i++)
		sgtLowQualityItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtLowQualityItemModsDataTblDesc.ptItemMods[i].Name, &pString);
}

void __fastcall ItemTblsFreeLowQualityItems(void)
{
	DataTblsFreeBlock(sgtLowQualityItemModsDataTblDesc.ptItemMods);
}

LOWQUALITYITEMMODSDATATBLDESC * __fastcall ItemTblsGetLowQualityItemDesc(void)
{
	return &sgtLowQualityItemModsDataTblDesc;
}

PTLOWQUALITYITEMSTXT __stdcall ItemTblsGetLowQualityItem(int nIndex)
{
	PTLOWQUALITYITEMSTXT ptRow;

	if (nIndex < sgtLowQualityItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 1484
		D2ASSERT(sgtLowQualityItemModsDataTblDesc.ptItemMods);
		ptRow = sgtLowQualityItemModsDataTblDesc.ptItemMods + nIndex;
#line 1485
		D2ASSERT((sgtLowQualityItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

PTITEMRATIOTXT __fastcall ItemTblsLoadItemRatio(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Version", EXCEL_TYPE_WORD, 0, offsetof(ITEMRATIOTXT, Version), NULL },
		{ "Uber", EXCEL_TYPE_BYTE, 0, offsetof(ITEMRATIOTXT, Uber), NULL },
		{ "Class Specific", EXCEL_TYPE_BYTE, 0, offsetof(ITEMRATIOTXT, Class_Specific), NULL },
		{ "Unique", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, Unique), NULL },
		{ "UniqueDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, UniqueDivisor), NULL },
		{ "UniqueMin", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, UniqueMin), NULL },
		{ "Rare", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, Rare), NULL },
		{ "RareDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, RareDivisor), NULL },
		{ "RareMin", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, RareMin), NULL },
		{ "Set", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, Set), NULL },
		{ "SetDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, SetDivisor), NULL },
		{ "SetMin", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, SetMin), NULL },
		{ "Magic", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, Magic), NULL },
		{ "MagicDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, MagicDivisor), NULL },
		{ "MagicMin", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, MagicMin), NULL },
		{ "HiQuality", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, HiQuality), NULL },
		{ "HiQualityDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, HiQualityDivisor), NULL },
		{ "Normal", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, Normal), NULL },
		{ "NormalDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, NormalDivisor), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgtItemRatioDataTblDesc.ptItemMods = (PTITEMRATIOTXT)DataTblsAllocAndTokenize(hArchive, "itemratio", tDesc, &sgtItemRatioDataTblDesc.nSize, sizeof(ITEMRATIOTXT));
	return sgtItemRatioDataTblDesc.ptItemMods;
}

void __fastcall ItemTblsFreeItemRatio(void)
{
	DataTblsFreeBlock(sgtItemRatioDataTblDesc.ptItemMods);
}

ITEMRATIODATATBLDESC * __fastcall ItemTblsGetItemRatioDesc(void)
{
	return &sgtItemRatioDataTblDesc;
}

PTITEMRATIOTXT __stdcall ItemTblsGetItemRatio(DWORD dwItemClassIndex, DWORD dwUnused, WORD wVersion)
{
	BOOL bClassSpecific;
	BOOL bUber;
	int nVersion;
	int nFound;
	int i;

	nFound = -1;
	nVersion = -1;
	bClassSpecific = ITEMSIsClassSpecificByIndex(dwItemClassIndex);
	bUber = ITEMSTestUbercodeUnsetNoCheck(dwItemClassIndex);
#line 1561
	D2ASSERT(wVersion == ITEMS_PRE_EXPANSION_VERSION || wVersion == ITEMS_EXPANSION_VERSION_BASE);
	for (i = 0; i < sgtItemRatioDataTblDesc.nSize; i++)
	{
		if (bClassSpecific == sgtItemRatioDataTblDesc.ptItemMods[i].Class_Specific && bUber == sgtItemRatioDataTblDesc.ptItemMods[i].Uber && sgtItemRatioDataTblDesc.ptItemMods[i].Version <= wVersion && sgtItemRatioDataTblDesc.ptItemMods[i].Version >= nVersion)
		{
			nVersion = sgtItemRatioDataTblDesc.ptItemMods[i].Version;
			nFound = i;
		}
	}
	if (nFound < 0)
		return NULL;
	return &sgtItemRatioDataTblDesc.ptItemMods[nFound];
}

struct STATDESCSORT
{
	short nStat;
	short nPriority;
};
typedef struct STATDESCSORT STATDESCSORT;

int __cdecl ItemTblsCompareDescPriority(const void *pA, const void *pB)
{
	if (((const STATDESCSORT *)pA)->nPriority < ((const STATDESCSORT *)pB)->nPriority)
		return -1;
	return ((const STATDESCSORT *)pA)->nPriority != ((const STATDESCSORT *)pB)->nPriority;
}

void __fastcall ItemTblsLoadItemStatCost(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "stat", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(ITEMSTATCOSTTXT, stat), &sgtDataTables.ptItemStatCostIndex },
		{ "send bits", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, send_bits), NULL },
		{ "send param bits", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, send_param_bits), NULL },
		{ "divide", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, divide), NULL },
		{ "multiply", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, multiply), NULL },
		{ "add", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, add), NULL },
		{ "valshift", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, valshift), NULL },
		{ "minaccr", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, minaccr), NULL },
		{ "save bits", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, save_bits[0]), NULL },
		{ "save add", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, save_add[0]), NULL },
		{ "save param bits", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, save_param_bits[0]), NULL },
		{ "1.09-save bits", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, save_bits[1]), NULL },
		{ "1.09-save add", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, save_add[1]), NULL },
		{ "encode", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, encode), NULL },
		{ "send other", EXCEL_TYPE_BIT, 0, offsetof(ITEMSTATCOSTTXT, abFlags), NULL },
		{ "signed", EXCEL_TYPE_BIT, 1, offsetof(ITEMSTATCOSTTXT, abFlags), NULL },
		{ "updateanimrate", EXCEL_TYPE_BIT, 9, offsetof(ITEMSTATCOSTTXT, abFlags), NULL },
		{ "fmin", EXCEL_TYPE_BIT, 10, offsetof(ITEMSTATCOSTTXT, abFlags), NULL },
		{ "damagerelated", EXCEL_TYPE_BIT, 2, offsetof(ITEMSTATCOSTTXT, abFlags), NULL },
		{ "itemspecific", EXCEL_TYPE_BIT, 3, offsetof(ITEMSTATCOSTTXT, abFlags), NULL },
		{ "direct", EXCEL_TYPE_BIT, 4, offsetof(ITEMSTATCOSTTXT, abFlags), NULL },
		{ "fcallback", EXCEL_TYPE_BIT, 11, offsetof(ITEMSTATCOSTTXT, abFlags), NULL },
		{ "saved", EXCEL_TYPE_BIT, 12, offsetof(ITEMSTATCOSTTXT, abFlags), NULL },
		{ "csvsigned", EXCEL_TYPE_BIT, 13, offsetof(ITEMSTATCOSTTXT, abFlags), NULL },
		{ "csvbits", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, csvbits), NULL },
		{ "csvparam", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, csvparam), NULL },
		{ "maxstat", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTATCOSTTXT, maxstat), &sgtDataTables.ptItemStatCostIndex },
		{ "itemevent1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTATCOSTTXT, itemevent[0]), &sgtDataTables.ptEventsIndex },
		{ "itemeventfunc1", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTATCOSTTXT, itemeventfunc[0]), NULL },
		{ "itemevent2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTATCOSTTXT, itemevent[1]), &sgtDataTables.ptEventsIndex },
		{ "itemeventfunc2", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTATCOSTTXT, itemeventfunc[1]), NULL },
		{ "descpriority", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTATCOSTTXT, descpriority), NULL },
		{ "descfunc", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, descfunc), NULL },
		{ "descval", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, descval), NULL },
		{ "descstrpos", EXCEL_TYPE_CALLWORD, 0, offsetof(ITEMSTATCOSTTXT, descstrpos), DataTblsFindStringId },
		{ "descstrneg", EXCEL_TYPE_CALLWORD, 0, offsetof(ITEMSTATCOSTTXT, descstrneg), DataTblsFindStringId },
		{ "descstr2", EXCEL_TYPE_CALLWORD, 0, offsetof(ITEMSTATCOSTTXT, descstr2), DataTblsFindStringId },
		{ "dgrp", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTATCOSTTXT, dgrp), NULL },
		{ "dgrpfunc", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, dgrpfunc), NULL },
		{ "dgrpval", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, dgrpval), NULL },
		{ "dgrpstrpos", EXCEL_TYPE_CALLWORD, 0, offsetof(ITEMSTATCOSTTXT, dgrpstrpos), DataTblsFindStringId },
		{ "dgrpstrneg", EXCEL_TYPE_CALLWORD, 0, offsetof(ITEMSTATCOSTTXT, dgrpstrneg), DataTblsFindStringId },
		{ "dgrpstr2", EXCEL_TYPE_CALLWORD, 0, offsetof(ITEMSTATCOSTTXT, dgrpstr2), DataTblsFindStringId },
		{ "keepzero", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, keepzero), NULL },
		{ "op", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, op), NULL },
		{ "op base", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTATCOSTTXT, op_base), &sgtDataTables.ptItemStatCostIndex },
		{ "op param", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, op_param), NULL },
		{ "op stat1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTATCOSTTXT, op_stat[0]), &sgtDataTables.ptItemStatCostIndex },
		{ "op stat2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTATCOSTTXT, op_stat[1]), &sgtDataTables.ptItemStatCostIndex },
		{ "op stat3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(ITEMSTATCOSTTXT, op_stat[2]), &sgtDataTables.ptItemStatCostIndex },
		{ "stuff", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, stuff), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	STATDESCSORT atSort[MAX_STATS];
	PTITEMSTATCOSTTXT ptStats;
	PTITEMSTATCOSTTXT ptStat;
	PTITEMSTATCOSTTXT ptBase;
	int nTarget;
	int nStat;
	int i;
	int j;

#line 1712
	sgtDataTables.ptItemStatCostIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptItemStatCostTxt = (PTITEMSTATCOSTTXT)DataTblsAllocAndTokenize(hArchive, "itemstatcost", tDesc, &sgtDataTables.nNumStats, sizeof(ITEMSTATCOSTTXT));
#line 1714
	D2ASSERT(sgtDataTables.nNumStats <= MAX_STATS);
	sgtDataTables.nStuffBits = sgtDataTables.ptItemStatCostTxt->stuff;
	if (sgtDataTables.nStuffBits <= 0 || sgtDataTables.nStuffBits > 8)
		sgtDataTables.nStuffBits = 6;
	sgtDataTables.nStuffMask = (1 << sgtDataTables.nStuffBits) - 1;

	ptStats = sgtDataTables.ptItemStatCostTxt;
	for (nStat = 0; nStat < sgtDataTables.nNumStats; nStat++)
	{
		for (i = 0; i < NUM_BASE_STATS; i++)
			ptStats->awOpStats[i] = -1;
		ptStats++;
	}

	ptStat = sgtDataTables.ptItemStatCostTxt;
	for (nStat = 0; nStat < sgtDataTables.nNumStats; nStat++)
	{
		if (ptStat->op > 0 && ptStat->op < NUM_STAT_OPS)
		{
			if (ptStat->op_base < sgtDataTables.nNumStats)
			{
				ptBase = &sgtDataTables.ptItemStatCostTxt[ptStat->op_base];
				ptBase->bIsOpBase = TRUE;
				for (i = 0; i < NUM_BASE_STATS; i++)
				{
					if (ptBase->awOpStats[i] >= sgtDataTables.nNumStats)
						break;
				}
				if (i < NUM_BASE_STATS)
					ptBase->awOpStats[i] = nStat;
				else if (sgtDataTables.bCompileTables)
					ErrorManagerLog("Error: greater than %d ops applied to target %s\n", NUM_OP_STATS, ExcelIndexGetStrFromIndex(sgtDataTables.ptItemStatCostIndex, ptStat->op_base, 0));
				if (ptStat->op == 4 || ptStat->op == 5)
					ptStat->bIsOpByUnit = TRUE;
			}
			for (i = 0; i < NUM_OP_STATS; i++)
			{
				nTarget = ptStat->op_stat[i];
				if (nTarget >= sgtDataTables.nNumStats)
					break;
				ptStat->bIsOpBase = TRUE;
				for (j = 0; j < NUM_TARGET_OPS; j++)
				{
					if (!sgtDataTables.ptItemStatCostTxt[nTarget].atOps[j].op)
						break;
				}
				if (j >= NUM_TARGET_OPS)
				{
					if (sgtDataTables.bCompileTables)
						ErrorManagerLog("Error: greater than %d ops applied to target %s\n", NUM_TARGET_OPS, ExcelIndexGetStrFromIndex(sgtDataTables.ptItemStatCostIndex, sgtDataTables.ptItemStatCostTxt[nTarget].stat, 0));
				}
				else
				{
					sgtDataTables.ptItemStatCostTxt[nTarget].atOps[j].wStat = nStat;
					sgtDataTables.ptItemStatCostTxt[nTarget].atOps[j].op = ptStat->op;
					sgtDataTables.ptItemStatCostTxt[nTarget].atOps[j].wBaseStat = ptStat->op_base;
					sgtDataTables.ptItemStatCostTxt[nTarget].atOps[j].op_param = ptStat->op_param;
					sgtDataTables.ptItemStatCostTxt[nTarget].bIsOpTarget = TRUE;
					if (nStat == STATS_MAXHP || nTarget == STATS_MAXHP)
					{
						sgtDataTables.ptItemStatCostTxt[nStat].abFlags[0] |= gdwBitMasks[6];
						sgtDataTables.ptItemStatCostTxt[nStat].abFlags[0] |= gdwBitMasks[5];
					}
					else if (nStat == STATS_MAXMANA || nTarget == STATS_MAXMANA)
					{
						sgtDataTables.ptItemStatCostTxt[nStat].abFlags[0] |= gdwBitMasks[7];
						sgtDataTables.ptItemStatCostTxt[nStat].abFlags[0] |= gdwBitMasks[5];
					}
					else if (nStat == STATS_MAXSTAMINA || nTarget == STATS_MAXSTAMINA)
					{
						sgtDataTables.ptItemStatCostTxt[nStat].abFlags[1] |= gdwBitMasks[0];
						sgtDataTables.ptItemStatCostTxt[nStat].abFlags[0] |= gdwBitMasks[5];
					}
				}
			}
			ptStat++;
		}
		else
		{
			ptStat->op = 0;
			ptStat++;
		}
	}

	sgtDataTables.nNumDescStats = 0;
	for (nStat = 0; nStat < sgtDataTables.nNumStats; nStat++)
	{
		if (sgtDataTables.ptItemStatCostTxt[nStat].descfunc)
		{
			atSort[sgtDataTables.nNumDescStats].nStat = nStat;
			atSort[sgtDataTables.nNumDescStats].nPriority = sgtDataTables.ptItemStatCostTxt[nStat].descpriority;
			sgtDataTables.nNumDescStats++;
		}
	}
	qsort(atSort, sgtDataTables.nNumDescStats, sizeof(STATDESCSORT), ItemTblsCompareDescPriority);
#line 1856
	sgtDataTables.pnDescStats = (short *)D2ALLOCPOOL(NULL, sgtDataTables.nNumDescStats * sizeof(short));
	for (i = 0; i < sgtDataTables.nNumDescStats; i++)
		sgtDataTables.pnDescStats[i] = atSort[i].nStat;
}

void __fastcall ItemTblsFreeItemStatCost(void)
{
	if (sgtDataTables.ptItemStatCostTxt)
		DataTblsFreeBlock(sgtDataTables.ptItemStatCostTxt);
	sgtDataTables.ptItemStatCostTxt = NULL;
	if (sgtDataTables.ptItemStatCostIndex)
		ExcelIndexFree(sgtDataTables.ptItemStatCostIndex);
	sgtDataTables.ptItemStatCostIndex = NULL;
	sgtDataTables.nNumStats = 0;
	if (sgtDataTables.pnDescStats)
	{
#line 1883
		D2FREEPOOL(NULL, sgtDataTables.pnDescStats);
	}
	sgtDataTables.nNumDescStats = 0;
}

void __fastcall ItemTblsLoadProperties(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(PROPERTIESTXT, code), &sgtDataTables.ptPropertiesIndex },
		{ "set1", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, set[0]), NULL },
		{ "val1", EXCEL_TYPE_WORD, 0, offsetof(PROPERTIESTXT, val[0]), NULL },
		{ "func1", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, func[0]), NULL },
		{ "stat1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(PROPERTIESTXT, stat[0]), &sgtDataTables.ptItemStatCostIndex },
		{ "set2", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, set[1]), NULL },
		{ "val2", EXCEL_TYPE_WORD, 0, offsetof(PROPERTIESTXT, val[1]), NULL },
		{ "func2", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, func[1]), NULL },
		{ "stat2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(PROPERTIESTXT, stat[1]), &sgtDataTables.ptItemStatCostIndex },
		{ "set3", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, set[2]), NULL },
		{ "val3", EXCEL_TYPE_WORD, 0, offsetof(PROPERTIESTXT, val[2]), NULL },
		{ "func3", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, func[2]), NULL },
		{ "stat3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(PROPERTIESTXT, stat[2]), &sgtDataTables.ptItemStatCostIndex },
		{ "set4", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, set[3]), NULL },
		{ "val4", EXCEL_TYPE_WORD, 0, offsetof(PROPERTIESTXT, val[3]), NULL },
		{ "func4", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, func[3]), NULL },
		{ "stat4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(PROPERTIESTXT, stat[3]), &sgtDataTables.ptItemStatCostIndex },
		{ "set5", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, set[4]), NULL },
		{ "val5", EXCEL_TYPE_WORD, 0, offsetof(PROPERTIESTXT, val[4]), NULL },
		{ "func5", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, func[4]), NULL },
		{ "stat5", EXCEL_TYPE_NAMETOWORD, 0, offsetof(PROPERTIESTXT, stat[4]), &sgtDataTables.ptItemStatCostIndex },
		{ "set6", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, set[5]), NULL },
		{ "val6", EXCEL_TYPE_WORD, 0, offsetof(PROPERTIESTXT, val[5]), NULL },
		{ "func6", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, func[5]), NULL },
		{ "stat6", EXCEL_TYPE_NAMETOWORD, 0, offsetof(PROPERTIESTXT, stat[5]), &sgtDataTables.ptItemStatCostIndex },
		{ "set7", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, set[6]), NULL },
		{ "val7", EXCEL_TYPE_WORD, 0, offsetof(PROPERTIESTXT, val[6]), NULL },
		{ "func7", EXCEL_TYPE_BYTE, 0, offsetof(PROPERTIESTXT, func[6]), NULL },
		{ "stat7", EXCEL_TYPE_NAMETOWORD, 0, offsetof(PROPERTIESTXT, stat[6]), &sgtDataTables.ptItemStatCostIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

#line 1934
	sgtDataTables.ptPropertiesIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptPropertiesTxt = (PTPROPERTIESTXT)DataTblsAllocAndTokenize(hArchive, "properties", tDesc, &sgtDataTables.nNumProperties, sizeof(PROPERTIESTXT));
}

void __fastcall ItemTblsFreeProperties(void)
{
	DataTblsFreeBlock(sgtDataTables.ptPropertiesTxt);
	ExcelIndexFree(sgtDataTables.ptPropertiesIndex);
}

static int __cdecl ItemTblsCompareGambleLevel(const void *pA, const void *pB);

void __fastcall ItemTblsLoadGamble(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "code", EXCEL_TYPE_CODE, 0, offsetof(GAMBLETXT, code), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	PTGAMBLETXT ptGamble;
	PTITEMSTXT ptItemStats;
	int nLevel;
	int nId;
	int i;

	ptGamble = (PTGAMBLETXT)DataTblsAllocAndTokenize(hArchive, "gamble", tDesc, &sgtGambleDataTblDesc.nSize, sizeof(GAMBLETXT));
	if (sgtGambleDataTblDesc.nSize)
	{
#line 2003
		sgtGambleDataTblDesc.pnItems = (int *)D2ALLOCPOOL(NULL, sgtGambleDataTblDesc.nSize * sizeof(int));
		for (i = 0; i < sgtGambleDataTblDesc.nSize; i++)
		{
			ptItemStats = ItemTblsFindItemByCode(ptGamble[i].code, &nId);
#line 2008
			D2ASSERT(ptItemStats != NULL);
			ptGamble[i].dwLevel = ptItemStats->level;
			ptGamble[i].nIndex = nId;
		}
		qsort(ptGamble, sgtGambleDataTblDesc.nSize, sizeof(GAMBLETXT), ItemTblsCompareGambleLevel);
	}
	else
		sgtGambleDataTblDesc.pnItems = NULL;
	for (i = 0; i < sgtGambleDataTblDesc.nSize; i++)
		sgtGambleDataTblDesc.pnItems[i] = ptGamble[i].nIndex;
	sgtGambleDataTblDesc.anLevelStart[0] = 2;
	for (nLevel = 1; nLevel < 100; nLevel++)
	{
		sgtGambleDataTblDesc.anLevelStart[nLevel] = sgtGambleDataTblDesc.nSize;
		for (i = 0; i < sgtGambleDataTblDesc.nSize; i++)
		{
			if (nLevel < (int)ptGamble[i].dwLevel)
			{
				sgtGambleDataTblDesc.anLevelStart[nLevel] = i;
				break;
			}
		}
	}
	DataTblsFreeBlock(ptGamble);
}

static int __cdecl ItemTblsCompareGambleLevel(const void *pA, const void *pB)
{
	if (((PTGAMBLETXT)pA)->dwLevel > ((PTGAMBLETXT)pB)->dwLevel)
		return 1;
	if (((PTGAMBLETXT)pA)->dwLevel < ((PTGAMBLETXT)pB)->dwLevel)
		return -1;
	return 0;
}

void __fastcall ItemTblsFreeGamble(void)
{
	if (sgtGambleDataTblDesc.pnItems)
	{
#line 2053
		D2FREEPOOL(NULL, sgtGambleDataTblDesc.pnItems);
		sgtGambleDataTblDesc.pnItems = NULL;
		sgtGambleDataTblDesc.nSize = 0;
	}
}

int * __fastcall ItemTblsGetGambleItems(void)
{
	return &sgtGambleDataTblDesc.nSize;
}

BOOL __fastcall ItemTblsTypeIsA(int eType, int nType)
{
	int anTypeStack[128];
	PTITEMTYPESTXT ptItemType;
	int nStackIndex;
	int nCurrent;

	if (nType <= 0)
		return TRUE;
	if (eType <= 0 || eType >= sgtDataTables.nNumItemTypes)
		return FALSE;
	anTypeStack[0] = eType;
	nStackIndex = 1;
	do
	{
		nCurrent = anTypeStack[--nStackIndex];
		if (nType == nCurrent)
			return TRUE;
		if (nCurrent >= sgtDataTables.nNumItemTypes)
		{
#line 2096
			ErrorManagerLog("Invalid item type at line %d of file %s", __LINE__, D2_THIS_FILE);
			return FALSE;
		}
		if (nStackIndex > 124)
			return FALSE;
		ptItemType = &sgtDataTables.ptItemTypesTxt[nCurrent];
		if (ptItemType->equiv1 > 0)
		{
			anTypeStack[nStackIndex++] = ptItemType->equiv1;
			if (ptItemType->equiv2)
				anTypeStack[nStackIndex++] = ptItemType->equiv2;
		}
	} while (nStackIndex);
	return FALSE;
}

void __fastcall ItemTblsLoadItemTypes(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(ITEMTYPESTXT, code), &sgtDataTables.ptItemTypesIndex },
		{ "equiv1", EXCEL_TYPE_CODETOWORD, 0, offsetof(ITEMTYPESTXT, equiv1), &sgtDataTables.ptItemTypesIndex },
		{ "equiv2", EXCEL_TYPE_CODETOWORD, 0, offsetof(ITEMTYPESTXT, equiv2), &sgtDataTables.ptItemTypesIndex },
		{ "repair", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, repair), NULL },
		{ "body", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, body), NULL },
		{ "bodyloc1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, bodyloc1), &sgtDataTables.ptBodyLocsIndex },
		{ "bodyloc2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, bodyloc2), &sgtDataTables.ptBodyLocsIndex },
		{ "shoots", EXCEL_TYPE_CODETOWORD, 0, offsetof(ITEMTYPESTXT, shoots), &sgtDataTables.ptItemTypesIndex },
		{ "quiver", EXCEL_TYPE_CODETOWORD, 0, offsetof(ITEMTYPESTXT, quiver), &sgtDataTables.ptItemTypesIndex },
		{ "throwable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, throwable), NULL },
		{ "reload", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, reload), NULL },
		{ "reequip", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, reequip), NULL },
		{ "autostack", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, autostack), NULL },
		{ "magic", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, magic), NULL },
		{ "rare", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, rare), NULL },
		{ "normal", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, normal), NULL },
		{ "charm", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, charm), NULL },
		{ "gem", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, gem), NULL },
		{ "beltable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, beltable), NULL },
		{ "maxsock1", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, maxsock1), NULL },
		{ "maxsock25", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, maxsock25), NULL },
		{ "maxsock40", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, maxsock40), NULL },
		{ "treasureclass", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, treasureclass), NULL },
		{ "rarity", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, rarity), NULL },
		{ "staffmods", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, staffmods), &sgtDataTables.ptPlayerClassIndex },
		{ "costformula", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, costformula), NULL },
		{ "class", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, Class), &sgtDataTables.ptPlayerClassIndex },
		{ "storepage", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, storepage), &sgtDataTables.ptStorePageIndex },
		{ "varinvgfx", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, bVarInvGfx), NULL },
		{ "invgfx1", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[0]), NULL },
		{ "invgfx2", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[1]), NULL },
		{ "invgfx3", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[2]), NULL },
		{ "invgfx4", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[3]), NULL },
		{ "invgfx5", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[4]), NULL },
		{ "invgfx6", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[5]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int i, j;
	int nTotalWords;
	DWORD *pdwRow;

#line 2170
	sgtDataTables.ptItemTypesIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptItemTypesTxt = (PTITEMTYPESTXT)DataTblsAllocAndTokenize(hArchive, "itemtypes", tDesc, &sgtDataTables.nNumItemTypes, sizeof(ITEMTYPESTXT));
	if (!sgtDataTables.bCompileTables && gbReadBinTables)
	{
		for (i = 0; i < sgtDataTables.nNumItemTypes; i++)
			ExcelIndexAddCode(sgtDataTables.ptItemTypesIndex, sgtDataTables.ptItemTypesTxt[i].code);
	}
	sgtDataTables.nItemTypeEquivWords = (sgtDataTables.nNumItemTypes + 31) / 32;
	nTotalWords = sgtDataTables.nItemTypeEquivWords * sgtDataTables.nNumItemTypes;
#line 2185
	sgtDataTables.pdwItemTypeEquivBits = (DWORD *)D2ALLOCPOOL(NULL, nTotalWords * sizeof(DWORD));
	memset(sgtDataTables.pdwItemTypeEquivBits, 0, nTotalWords * sizeof(DWORD));
	for (i = 0; i < sgtDataTables.nNumItemTypes; i++)
	{
		pdwRow = &sgtDataTables.pdwItemTypeEquivBits[i * sgtDataTables.nItemTypeEquivWords];
		for (j = 0; j < sgtDataTables.nNumItemTypes; j++)
		{
			if (ItemTblsTypeIsA(i, j))
				pdwRow[j >> 5] |= gdwBitMasks[j & 31];
		}
	}
}

void __fastcall ItemTblsFreeItemTypes(void)
{
#line 2205
	D2FREEPOOL(NULL, sgtDataTables.pdwItemTypeEquivBits);
	DataTblsFreeBlock(sgtDataTables.ptItemTypesTxt);
	ExcelIndexFree(sgtDataTables.ptItemTypesIndex);
}

void __fastcall ItemTblsLoadRunes(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "name", EXCEL_TYPE_STRING, 63, offsetof(RUNESTXT, name), NULL },
		{ "rune name", EXCEL_TYPE_STRING, 63, offsetof(RUNESTXT, rune_name), NULL },
		{ "complete", EXCEL_TYPE_BYTE, 0, offsetof(RUNESTXT, complete), NULL },
		{ "server", EXCEL_TYPE_BYTE, 0, offsetof(RUNESTXT, server), NULL },
		{ "itype1", EXCEL_TYPE_CODETOWORD, 0, offsetof(RUNESTXT, itype[0]), &sgtDataTables.ptItemTypesIndex },
		{ "itype2", EXCEL_TYPE_CODETOWORD, 0, offsetof(RUNESTXT, itype[1]), &sgtDataTables.ptItemTypesIndex },
		{ "itype3", EXCEL_TYPE_CODETOWORD, 0, offsetof(RUNESTXT, itype[2]), &sgtDataTables.ptItemTypesIndex },
		{ "itype4", EXCEL_TYPE_CODETOWORD, 0, offsetof(RUNESTXT, itype[3]), &sgtDataTables.ptItemTypesIndex },
		{ "itype5", EXCEL_TYPE_CODETOWORD, 0, offsetof(RUNESTXT, itype[4]), &sgtDataTables.ptItemTypesIndex },
		{ "itype6", EXCEL_TYPE_CODETOWORD, 0, offsetof(RUNESTXT, itype[5]), &sgtDataTables.ptItemTypesIndex },
		{ "etype1", EXCEL_TYPE_CODETOWORD, 0, offsetof(RUNESTXT, etype[0]), &sgtDataTables.ptItemTypesIndex },
		{ "etype2", EXCEL_TYPE_CODETOWORD, 0, offsetof(RUNESTXT, etype[1]), &sgtDataTables.ptItemTypesIndex },
		{ "etype3", EXCEL_TYPE_CODETOWORD, 0, offsetof(RUNESTXT, etype[2]), &sgtDataTables.ptItemTypesIndex },
		{ "rune1", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[0]), &sgtDataTables.ptItemsIndex },
		{ "rune2", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[1]), &sgtDataTables.ptItemsIndex },
		{ "rune3", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[2]), &sgtDataTables.ptItemsIndex },
		{ "rune4", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[3]), &sgtDataTables.ptItemsIndex },
		{ "rune5", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[4]), &sgtDataTables.ptItemsIndex },
		{ "rune6", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[5]), &sgtDataTables.ptItemsIndex },
		{ "t1code1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param1", EXCEL_TYPE_FORMULA, 0, offsetof(RUNESTXT, t1[0].param), ItemTblsReadParam },
		{ "t1min1", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[0].nModMin), NULL },
		{ "t1max1", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[0].nModMax), NULL },
		{ "t1code2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param2", EXCEL_TYPE_FORMULA, 0, offsetof(RUNESTXT, t1[1].param), ItemTblsReadParam },
		{ "t1min2", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[1].nModMin), NULL },
		{ "t1max2", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[1].nModMax), NULL },
		{ "t1code3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param3", EXCEL_TYPE_FORMULA, 0, offsetof(RUNESTXT, t1[2].param), ItemTblsReadParam },
		{ "t1min3", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[2].nModMin), NULL },
		{ "t1max3", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[2].nModMax), NULL },
		{ "t1code4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param4", EXCEL_TYPE_FORMULA, 0, offsetof(RUNESTXT, t1[3].param), ItemTblsReadParam },
		{ "t1min4", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[3].nModMin), NULL },
		{ "t1max4", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[3].nModMax), NULL },
		{ "t1code5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param5", EXCEL_TYPE_FORMULA, 0, offsetof(RUNESTXT, t1[4].param), ItemTblsReadParam },
		{ "t1min5", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[4].nModMin), NULL },
		{ "t1max5", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[4].nModMax), NULL },
		{ "t1code6", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param6", EXCEL_TYPE_FORMULA, 0, offsetof(RUNESTXT, t1[5].param), ItemTblsReadParam },
		{ "t1min6", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[5].nModMin), NULL },
		{ "t1max6", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[5].nModMax), NULL },
		{ "t1code7", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param7", EXCEL_TYPE_FORMULA, 0, offsetof(RUNESTXT, t1[6].param), ItemTblsReadParam },
		{ "t1min7", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[6].nModMin), NULL },
		{ "t1max7", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[6].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	char szPath[MAX_PATH];
	HANDLE hFile;
	Unicode *pString;
	int i;

#line 2293
	sgtDataTables.ptRunesIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", "runessrv", ".txt");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
		ArchiveCloseFile(hArchive, hFile);
#line 2298
		ErrorManagerWarn("Found runessrv.txt in archive - This file should only be in server builds.", D2_THIS_FILE, __LINE__);
	}
	wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", "runessrv", ".bin");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
		ArchiveCloseFile(hArchive, hFile);
#line 2302
		ErrorManagerWarn("Found runessrv.bin in archive - This file should only be in server builds.", D2_THIS_FILE, __LINE__);
	}
	wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", "runessrv", ".xls");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
		ArchiveCloseFile(hArchive, hFile);
#line 2306
		ErrorManagerWarn("Found runessrv.xls in archive - This file should only be in server builds.", D2_THIS_FILE, __LINE__);
	}
	sgtRuneWordsTblDesc.ptRunes = (PTRUNESTXT)DataTblsAllocAndTokenize(hArchive, "runes", tDesc, &sgtRuneWordsTblDesc.nSize, sizeof(RUNESTXT));
	pString = NULL;
	for (i = 0; i < sgtRuneWordsTblDesc.nSize; i++)
		sgtRuneWordsTblDesc.ptRunes[i].wNameString = StrGetStringIdByKey(sgtRuneWordsTblDesc.ptRunes[i].name, &pString);
}

void __fastcall ItemTblsFreeRunes(void)
{
	DataTblsFreeBlock(sgtRuneWordsTblDesc.ptRunes);
	ExcelIndexFree(sgtDataTables.ptRunesIndex);
}

RUNEWORDSTBLDESC * __fastcall ItemTblsGetRuneWordDesc(void)
{
	return &sgtRuneWordsTblDesc;
}

void __stdcall ItemTblsSetRuneWord(int nIndex, PTRUNESTXT ptRune)
{
	BYTE *pbTable;
	int nSize;

	if (sgtRuneWordsTblDesc.nSize <= nIndex)
	{
		pbTable = (BYTE *)sgtRuneWordsTblDesc.ptRunes;
		nSize = (nIndex + 1) * sizeof(RUNESTXT);
		if (gbReadBinTables)
		{
			pbTable -= 4;
			nSize += 4;
		}
#line 2385
		pbTable = (BYTE *)ErrorManagerPoolRealloc(NULL, pbTable, nSize, D2_THIS_FILE, __LINE__, 0);
		if (gbReadBinTables)
		{
			*(int *)pbTable = nIndex + 1;
			pbTable += 4;
		}
		sgtRuneWordsTblDesc.ptRunes = (PTRUNESTXT)pbTable;
		memset(&sgtRuneWordsTblDesc.ptRunes[sgtRuneWordsTblDesc.nSize], 0, (nIndex - sgtRuneWordsTblDesc.nSize) * sizeof(RUNESTXT));
		sgtRuneWordsTblDesc.nSize = nIndex + 1;
	}
	sgtRuneWordsTblDesc.ptRunes[nIndex] = *ptRune;
}

PTRUNESTXT __stdcall ItemTblsGetRuneWord(int nIndex)
{
#line 2408
	D2ASSERT(nIndex > 0 && nIndex < (int)sgtRuneWordsTblDesc.nSize);
	return &sgtRuneWordsTblDesc.ptRunes[nIndex];
}
