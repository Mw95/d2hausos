#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\Datatbls\\HoradricCube.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../hell/Archive.h"
#include "DataTbls.h"
#include <stddef.h>

static PTCUBEMAINTXT sgptCubeRecipes = NULL;
static int sgnNumCubeRecipes = 0;

void __fastcall HoradricCubeLoad(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"enabled", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, enabled), NULL},
			{"min difficulty", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, min_difficulty), NULL},
			{"start day", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, start_day), NULL},
			{"stop day", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, stop_day), NULL},
			{"day of week", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, day_of_week), NULL},
			{"numinputs", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, numinputs), NULL},
			{"playerclass", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, playerclass), &sgtDataTables.ptPlayerClassIndex},
			{"expansion", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, expansion), NULL},
			{"require a", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, require[0]), &sgtDataTables.ptCubeTypeIndex},
			{"code a", EXCEL_TYPE_CODE, 4, offsetof(CUBEMAINTXT, code[0]), NULL},
			{"number of a", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, number_of[0]), NULL},
			{"modifier a", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, modifier[0]), &sgtDataTables.ptCubeModIndex},
			{"param1 a", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param1[0]), NULL},
			{"param2 a", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param2[0]), NULL},
			{"sockets a", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, sockets[0]), NULL},
			{"gem 1 a", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[0][0]), &sgtDataTables.ptItemTypesIndex},
			{"gem 2 a", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[1][0]), &sgtDataTables.ptItemTypesIndex},
			{"gem 3 a", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[2][0]), &sgtDataTables.ptItemTypesIndex},
			{"gem 4 a", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[3][0]), &sgtDataTables.ptItemTypesIndex},
			{"gem 5 a", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[4][0]), &sgtDataTables.ptItemTypesIndex},
			{"gem 6 a", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[5][0]), &sgtDataTables.ptItemTypesIndex},
			{"require b", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, require[1]), &sgtDataTables.ptCubeTypeIndex},
			{"code b", EXCEL_TYPE_CODE, 4, offsetof(CUBEMAINTXT, code[1]), NULL},
			{"number of b", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, number_of[1]), NULL},
			{"modifier b", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, modifier[1]), &sgtDataTables.ptCubeModIndex},
			{"param1 b", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param1[1]), NULL},
			{"param2 b", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param2[1]), NULL},
			{"sockets b", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, sockets[1]), NULL},
			{"gem 1 b", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[0][1]), &sgtDataTables.ptItemTypesIndex},
			{"gem 2 b", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[1][1]), &sgtDataTables.ptItemTypesIndex},
			{"gem 3 b", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[2][1]), &sgtDataTables.ptItemTypesIndex},
			{"gem 4 b", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[3][1]), &sgtDataTables.ptItemTypesIndex},
			{"gem 5 b", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[4][1]), &sgtDataTables.ptItemTypesIndex},
			{"gem 6 b", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[5][1]), &sgtDataTables.ptItemTypesIndex},
			{"require c", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, require[2]), &sgtDataTables.ptCubeTypeIndex},
			{"code c", EXCEL_TYPE_CODE, 4, offsetof(CUBEMAINTXT, code[2]), NULL},
			{"number of c", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, number_of[2]), NULL},
			{"modifier c", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, modifier[2]), &sgtDataTables.ptCubeModIndex},
			{"param1 c", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param1[2]), NULL},
			{"param2 c", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param2[2]), NULL},
			{"sockets c", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, sockets[2]), NULL},
			{"gem 1 c", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[0][2]), &sgtDataTables.ptItemTypesIndex},
			{"gem 2 c", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[1][2]), &sgtDataTables.ptItemTypesIndex},
			{"gem 3 c", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[2][2]), &sgtDataTables.ptItemTypesIndex},
			{"gem 4 c", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[3][2]), &sgtDataTables.ptItemTypesIndex},
			{"gem 5 c", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[4][2]), &sgtDataTables.ptItemTypesIndex},
			{"gem 6 c", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[5][2]), &sgtDataTables.ptItemTypesIndex},
			{"require d", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, require[3]), &sgtDataTables.ptCubeTypeIndex},
			{"code d", EXCEL_TYPE_CODE, 4, offsetof(CUBEMAINTXT, code[3]), NULL},
			{"number of d", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, number_of[3]), NULL},
			{"modifier d", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, modifier[3]), &sgtDataTables.ptCubeModIndex},
			{"param1 d", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param1[3]), NULL},
			{"param2 d", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param2[3]), NULL},
			{"sockets d", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, sockets[3]), NULL},
			{"gem 1 d", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[0][3]), &sgtDataTables.ptItemTypesIndex},
			{"gem 2 d", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[1][3]), &sgtDataTables.ptItemTypesIndex},
			{"gem 3 d", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[2][3]), &sgtDataTables.ptItemTypesIndex},
			{"gem 4 d", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[3][3]), &sgtDataTables.ptItemTypesIndex},
			{"gem 5 d", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[4][3]), &sgtDataTables.ptItemTypesIndex},
			{"gem 6 d", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[5][3]), &sgtDataTables.ptItemTypesIndex},
			{"require e", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, require[4]), &sgtDataTables.ptCubeTypeIndex},
			{"code e", EXCEL_TYPE_CODE, 4, offsetof(CUBEMAINTXT, code[4]), NULL},
			{"number of e", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, number_of[4]), NULL},
			{"modifier e", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, modifier[4]), &sgtDataTables.ptCubeModIndex},
			{"param1 e", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param1[4]), NULL},
			{"param2 e", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param2[4]), NULL},
			{"sockets e", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, sockets[4]), NULL},
			{"gem 1 e", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[0][4]), &sgtDataTables.ptItemTypesIndex},
			{"gem 2 e", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[1][4]), &sgtDataTables.ptItemTypesIndex},
			{"gem 3 e", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[2][4]), &sgtDataTables.ptItemTypesIndex},
			{"gem 4 e", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[3][4]), &sgtDataTables.ptItemTypesIndex},
			{"gem 5 e", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[4][4]), &sgtDataTables.ptItemTypesIndex},
			{"gem 6 e", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[5][4]), &sgtDataTables.ptItemTypesIndex},
			{"require f", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, require[5]), &sgtDataTables.ptCubeTypeIndex},
			{"code f", EXCEL_TYPE_CODE, 4, offsetof(CUBEMAINTXT, code[5]), NULL},
			{"number of f", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, number_of[5]), NULL},
			{"modifier f", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, modifier[5]), &sgtDataTables.ptCubeModIndex},
			{"param1 f", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param1[5]), NULL},
			{"param2 f", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, param2[5]), NULL},
			{"sockets f", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, sockets[5]), NULL},
			{"gem 1 f", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[0][5]), &sgtDataTables.ptItemTypesIndex},
			{"gem 2 f", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[1][5]), &sgtDataTables.ptItemTypesIndex},
			{"gem 3 f", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[2][5]), &sgtDataTables.ptItemTypesIndex},
			{"gem 4 f", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[3][5]), &sgtDataTables.ptItemTypesIndex},
			{"gem 5 f", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[4][5]), &sgtDataTables.ptItemTypesIndex},
			{"gem 6 f", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, gem[5][5]), &sgtDataTables.ptItemTypesIndex},
			{"function", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, function), NULL},
			{"product a", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, product[0]), NULL},
			{"product code a", EXCEL_TYPE_CODE, 4, offsetof(CUBEMAINTXT, product_code[0]), NULL},
			{"uses a", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, uses[0]), NULL},
			{"mods a", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, mods[0]), NULL},
			{"fixedlevel a", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, fixedlevel[0]), NULL},
			{"playerlevel pct a", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, playerlevel_pct[0]), NULL},
			{"itemlevel pct a", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, itemlevel_pct[0]), NULL},
			{"pmod1a", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, pmod1[0]), &sgtDataTables.ptCubeModIndex},
			{"pmod2a", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, pmod2[0]), &sgtDataTables.ptCubeModIndex},
			{"psocketsa", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, psockets[0]), NULL},
			{"mod1a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, mod[0][0]), &sgtDataTables.ptPropertiesIndex},
			{"mod2a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, mod[0][1]), &sgtDataTables.ptPropertiesIndex},
			{"mod3a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, mod[0][2]), &sgtDataTables.ptPropertiesIndex},
			{"mod4a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, mod[0][3]), &sgtDataTables.ptPropertiesIndex},
			{"mod5a", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, mod[0][4]), &sgtDataTables.ptPropertiesIndex},
			{"mod1achance", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modchance[0][0]), NULL},
			{"mod2achance", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modchance[0][1]), NULL},
			{"mod3achance", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modchance[0][2]), NULL},
			{"mod4achance", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modchance[0][3]), NULL},
			{"mod5achance", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modchance[0][4]), NULL},
			{"mod1aparam", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modparam[0][0]), NULL},
			{"mod2aparam", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modparam[0][1]), NULL},
			{"mod3aparam", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modparam[0][2]), NULL},
			{"mod4aparam", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modparam[0][3]), NULL},
			{"mod5aparam", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modparam[0][4]), NULL},
			{"mod1amin", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmin[0][0]), NULL},
			{"mod2amin", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmin[0][1]), NULL},
			{"mod3amin", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmin[0][2]), NULL},
			{"mod4amin", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmin[0][3]), NULL},
			{"mod5amin", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmin[0][4]), NULL},
			{"mod1amax", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmax[0][0]), NULL},
			{"mod2amax", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmax[0][1]), NULL},
			{"mod3amax", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmax[0][2]), NULL},
			{"mod4amax", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmax[0][3]), NULL},
			{"mod5amax", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmax[0][4]), NULL},
			{"product b", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, product[1]), NULL},
			{"product code b", EXCEL_TYPE_CODE, 4, offsetof(CUBEMAINTXT, product_code[1]), NULL},
			{"uses b", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, uses[1]), NULL},
			{"mods b", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, mods[1]), NULL},
			{"fixedlevel b", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, fixedlevel[1]), NULL},
			{"playerlevel pct b", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, playerlevel_pct[1]), NULL},
			{"itemlevel pct b", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, itemlevel_pct[1]), NULL},
			{"pmod1b", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, pmod1[1]), &sgtDataTables.ptCubeModIndex},
			{"pmod2b", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CUBEMAINTXT, pmod2[1]), &sgtDataTables.ptCubeModIndex},
			{"psocketsb", EXCEL_TYPE_BYTE, 0, offsetof(CUBEMAINTXT, psockets[1]), NULL},
			{"mod1b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, mod[1][0]), &sgtDataTables.ptPropertiesIndex},
			{"mod2b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, mod[1][1]), &sgtDataTables.ptPropertiesIndex},
			{"mod3b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, mod[1][2]), &sgtDataTables.ptPropertiesIndex},
			{"mod4b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, mod[1][3]), &sgtDataTables.ptPropertiesIndex},
			{"mod5b", EXCEL_TYPE_NAMETODWORD, 0, offsetof(CUBEMAINTXT, mod[1][4]), &sgtDataTables.ptPropertiesIndex},
			{"mod1bchance", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modchance[1][0]), NULL},
			{"mod2bchance", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modchance[1][1]), NULL},
			{"mod3bchance", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modchance[1][2]), NULL},
			{"mod4bchance", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modchance[1][3]), NULL},
			{"mod5bchance", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modchance[1][4]), NULL},
			{"mod1bparam", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modparam[1][0]), NULL},
			{"mod2bparam", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modparam[1][1]), NULL},
			{"mod3bparam", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modparam[1][2]), NULL},
			{"mod4bparam", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modparam[1][3]), NULL},
			{"mod5bparam", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modparam[1][4]), NULL},
			{"mod1bmin", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmin[1][0]), NULL},
			{"mod2bmin", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmin[1][1]), NULL},
			{"mod3bmin", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmin[1][2]), NULL},
			{"mod4bmin", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmin[1][3]), NULL},
			{"mod5bmin", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmin[1][4]), NULL},
			{"mod1bmax", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmax[1][0]), NULL},
			{"mod2bmax", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmax[1][1]), NULL},
			{"mod3bmax", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmax[1][2]), NULL},
			{"mod4bmax", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmax[1][3]), NULL},
			{"mod5bmax", EXCEL_TYPE_DWORD, 0, offsetof(CUBEMAINTXT, modmax[1][4]), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	char szPath[MAX_PATH];
	HANDLE hFile;

	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\EXCEL", "cubeserver.bin");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
#line 269
		D2ASSERT(0);
	}
	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\EXCEL", "cubeserver.txt");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
#line 278
		D2ASSERT(0);
	}
	sgptCubeRecipes = (PTCUBEMAINTXT)DataTblsAllocAndTokenize(hArchive, "cubemain", tDesc, &sgnNumCubeRecipes, sizeof(CUBEMAINTXT));
}

void __fastcall HoradricCubeFree(void)
{
	DataTblsFreeBlock(sgptCubeRecipes);
}

PTCUBEMAINTXT __stdcall HoradricCubeGetRecipe(int nIndex)
{
#line 299
	D2ASSERT(sgptCubeRecipes);
#line 300
	D2ASSERT(nIndex < (int) sgnNumCubeRecipes);
	return &sgptCubeRecipes[nIndex];
}

int __fastcall HoradricCubeGetRecipeCount(void)
{
	return sgnNumCubeRecipes;
}
