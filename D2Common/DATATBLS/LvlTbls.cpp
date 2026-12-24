/* The statement logic of the loaders of levels and level presets, the portal list, the range tests of the getters, the monster level and LvlTblsGetNumLvlPrests follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DATATBLS\\LvlTbls.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "D2CMP.h"
#include "D2Lang.h"
#include "DataTbls.h"
#include <stddef.h>

extern LPCRITICAL_SECTION gptSubsFilesCS;

struct AUTOMAPRANGE
{
 	int			nStart;
 	int			nEnd;
};
typedef struct AUTOMAPRANGE AUTOMAPRANGE;
#define MAX_LEVEL_ID		1024
#define NUM_LEVEL_TYPES		36
#define NUM_BASE_TILES		20
typedef AUTOMAPRANGE AUTOMAPRANGES[NUM_LEVEL_TYPES];
static AUTOMAPRANGES sgtAutomapRanges = { 0 };
static PTLVLTYPESTXT sgptDrlgLevelTypeDefs = NULL;
int *gpnPortalLevels = NULL;
static int sgnPortalLevels = 0;
int gnLvlTypes = 0;
static PTLVLWARPTXT sgptWarpDefs = NULL;
static int sgnWarpDefs = 0;
static PTLVLMAZETXT sgptMazeDefs = NULL;
static int sgnMazeDefs = 0;
static PTLVLSUBTXT sgptTileSubs = NULL;
int gnLvlSub = 0;
static int *sgpnTileSubsTypeStart = NULL;
struct D2FINDTILEKEY ***gpptLvlTypeTiles = NULL;
PTPRESETDS1 *gpptPresetFiles = NULL;
static PTPRESETDS1 *sgpptSubsFiles = NULL;
static PTAUTOMAPSUB sgptAutomapSubs = NULL;
static int sgnAutomapSubs = 0;
static D2SEED sgtAutomapSeed;
static D2SEED *sgptAutomapSeed = &sgtAutomapSeed;

static const char sgcszLevelTypeNames[NUM_LEVEL_TYPES][16] =
{
	"None", "1 Town", "1 Wilderness", "1 Cave", "1 Crypt", "1 Monestary", "1 Courtyard", "1 Barracks",
	"1 Jail", "1 Cathedral", "1 Catacombs", "1 Tristram", "2 Town", "2 Sewer", "2 Harem", "2 Basement",
	"2 Desert", "2 Tomb", "2 Lair", "2 Arcane", "3 Town", "3 Jungle", "3 Kurast", "3 Spider", "3 Dungeon",
	"3 Sewer", "4 Town", "4 Mesa", "4 Lava", "5 Town", "5 Siege", "5 Barricade", "5 Temple", "5 Ice", "5 Baal", "5 Lava",
};
static const char sgcszBaseTileNames[NUM_BASE_TILES][8] =
{
	"fl", "wl", "wr", "wtlr", "wtll", "wtr", "wbl", "wbr", "wld", "wrd", "wle", "wre", "co", "sh", "tr", "rf", "ld", "rd", "fd", "fi",
};

#define LEVEL_TYPE_NONE		0

__inline int __fastcall LvlTblsGetNumLvlPrests(void)
{
	return sgptDataTables->nNumLvlPrests;
}

void __fastcall LvlTblsLoadLevels(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Id", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Id), NULL },
		{ "Pal", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Pal), NULL },
		{ "Act", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Act), NULL },
		{ "Teleport", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Teleport), NULL },
		{ "Rain", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Rain), NULL },
		{ "Mud", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Mud), NULL },
		{ "NoPer", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, NoPer), NULL },
		{ "IsInside", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, IsInside), NULL },
		{ "DrawEdges", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, DrawEdges), NULL },
		{ "WarpDist", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, WarpDist), NULL },
		{ "MonLvl1", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, MonLvl[0]), NULL },
		{ "MonLvl2", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, MonLvl[1]), NULL },
		{ "MonLvl3", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, MonLvl[2]), NULL },
		{ "MonLvl1Ex", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, MonLvlEx[0]), NULL },
		{ "MonLvl2Ex", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, MonLvlEx[1]), NULL },
		{ "MonLvl3Ex", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, MonLvlEx[2]), NULL },
		{ "MonDen", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, MonDen[0]), NULL },
		{ "MonDen(N)", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, MonDen[1]), NULL },
		{ "MonDen(H)", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, MonDen[2]), NULL },
		{ "MonUMin", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonUMin[0]), NULL },
		{ "MonUMax", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonUMax[0]), NULL },
		{ "MonUMin(N)", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonUMin[1]), NULL },
		{ "MonUMax(N)", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonUMax[1]), NULL },
		{ "MonUMin(H)", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonUMin[2]), NULL },
		{ "MonUMax(H)", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonUMax[2]), NULL },
		{ "MonWndr", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonWndr), NULL },
		{ "MonSpcWalk", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonSpcWalk), NULL },
		{ "ObjGrp0", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[0]), NULL },
		{ "ObjGrp1", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[1]), NULL },
		{ "ObjGrp2", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[2]), NULL },
		{ "ObjGrp3", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[3]), NULL },
		{ "ObjGrp4", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[4]), NULL },
		{ "ObjGrp5", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[5]), NULL },
		{ "ObjGrp6", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[6]), NULL },
		{ "ObjGrp7", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[7]), NULL },
		{ "ObjPrb0", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[0]), NULL },
		{ "ObjPrb1", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[1]), NULL },
		{ "ObjPrb2", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[2]), NULL },
		{ "ObjPrb3", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[3]), NULL },
		{ "ObjPrb4", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[4]), NULL },
		{ "ObjPrb5", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[5]), NULL },
		{ "ObjPrb6", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[6]), NULL },
		{ "ObjPrb7", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[7]), NULL },
		{ "Quest", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Quest), NULL },
		{ "NumMon", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, NumMon), NULL },
		{ "mon1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[0]), &sgtDataTables.ptMonStatsIndex },
		{ "mon2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[1]), &sgtDataTables.ptMonStatsIndex },
		{ "mon3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[2]), &sgtDataTables.ptMonStatsIndex },
		{ "mon4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[3]), &sgtDataTables.ptMonStatsIndex },
		{ "mon5", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[4]), &sgtDataTables.ptMonStatsIndex },
		{ "mon6", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[5]), &sgtDataTables.ptMonStatsIndex },
		{ "mon7", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[6]), &sgtDataTables.ptMonStatsIndex },
		{ "mon8", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[7]), &sgtDataTables.ptMonStatsIndex },
		{ "mon9", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[8]), &sgtDataTables.ptMonStatsIndex },
		{ "mon10", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[9]), &sgtDataTables.ptMonStatsIndex },
		{ "mon11", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[10]), &sgtDataTables.ptMonStatsIndex },
		{ "mon12", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[11]), &sgtDataTables.ptMonStatsIndex },
		{ "mon13", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[12]), &sgtDataTables.ptMonStatsIndex },
		{ "mon14", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[13]), &sgtDataTables.ptMonStatsIndex },
		{ "mon15", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[14]), &sgtDataTables.ptMonStatsIndex },
		{ "mon16", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[15]), &sgtDataTables.ptMonStatsIndex },
		{ "mon17", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[16]), &sgtDataTables.ptMonStatsIndex },
		{ "mon18", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[17]), &sgtDataTables.ptMonStatsIndex },
		{ "mon19", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[18]), &sgtDataTables.ptMonStatsIndex },
		{ "mon20", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[19]), &sgtDataTables.ptMonStatsIndex },
		{ "mon21", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[20]), &sgtDataTables.ptMonStatsIndex },
		{ "mon22", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[21]), &sgtDataTables.ptMonStatsIndex },
		{ "mon23", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[22]), &sgtDataTables.ptMonStatsIndex },
		{ "mon24", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[23]), &sgtDataTables.ptMonStatsIndex },
		{ "mon25", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, mon[24]), &sgtDataTables.ptMonStatsIndex },
		{ "rangedspawn", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, rangedspawn), NULL },
		{ "nmon1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[0]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[1]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[2]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[3]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon5", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[4]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon6", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[5]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon7", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[6]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon8", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[7]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon9", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[8]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon10", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[9]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon11", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[10]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon12", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[11]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon13", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[12]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon14", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[13]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon15", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[14]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon16", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[15]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon17", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[16]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon18", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[17]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon19", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[18]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon20", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[19]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon21", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[20]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon22", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[21]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon23", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[22]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon24", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[23]), &sgtDataTables.ptMonStatsIndex },
		{ "nmon25", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, nmon[24]), &sgtDataTables.ptMonStatsIndex },
		{ "umon1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[0]), &sgtDataTables.ptMonStatsIndex },
		{ "umon2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[1]), &sgtDataTables.ptMonStatsIndex },
		{ "umon3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[2]), &sgtDataTables.ptMonStatsIndex },
		{ "umon4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[3]), &sgtDataTables.ptMonStatsIndex },
		{ "umon5", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[4]), &sgtDataTables.ptMonStatsIndex },
		{ "umon6", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[5]), &sgtDataTables.ptMonStatsIndex },
		{ "umon7", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[6]), &sgtDataTables.ptMonStatsIndex },
		{ "umon8", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[7]), &sgtDataTables.ptMonStatsIndex },
		{ "umon9", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[8]), &sgtDataTables.ptMonStatsIndex },
		{ "umon10", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[9]), &sgtDataTables.ptMonStatsIndex },
		{ "umon11", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[10]), &sgtDataTables.ptMonStatsIndex },
		{ "umon12", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[11]), &sgtDataTables.ptMonStatsIndex },
		{ "umon13", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[12]), &sgtDataTables.ptMonStatsIndex },
		{ "umon14", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[13]), &sgtDataTables.ptMonStatsIndex },
		{ "umon15", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[14]), &sgtDataTables.ptMonStatsIndex },
		{ "umon16", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[15]), &sgtDataTables.ptMonStatsIndex },
		{ "umon17", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[16]), &sgtDataTables.ptMonStatsIndex },
		{ "umon18", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[17]), &sgtDataTables.ptMonStatsIndex },
		{ "umon19", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[18]), &sgtDataTables.ptMonStatsIndex },
		{ "umon20", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[19]), &sgtDataTables.ptMonStatsIndex },
		{ "umon21", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[20]), &sgtDataTables.ptMonStatsIndex },
		{ "umon22", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[21]), &sgtDataTables.ptMonStatsIndex },
		{ "umon23", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[22]), &sgtDataTables.ptMonStatsIndex },
		{ "umon24", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[23]), &sgtDataTables.ptMonStatsIndex },
		{ "umon25", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, umon[24]), &sgtDataTables.ptMonStatsIndex },
		{ "cmon1", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, cmon[0]), &sgtDataTables.ptMonStatsIndex },
		{ "cmon2", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, cmon[1]), &sgtDataTables.ptMonStatsIndex },
		{ "cmon3", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, cmon[2]), &sgtDataTables.ptMonStatsIndex },
		{ "cmon4", EXCEL_TYPE_NAMETOWORD, 0, offsetof(LEVELDATAREC, cmon[3]), &sgtDataTables.ptMonStatsIndex },
		{ "cpct1", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, cpct[0]), NULL },
		{ "cpct2", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, cpct[1]), NULL },
		{ "cpct3", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, cpct[2]), NULL },
		{ "cpct4", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, cpct[3]), NULL },
		{ "camt1", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, camt[0]), NULL },
		{ "camt2", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, camt[0]), NULL },
		{ "camt3", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, camt[0]), NULL },
		{ "camt4", EXCEL_TYPE_WORD, 0, offsetof(LEVELDATAREC, camt[0]), NULL },
		{ "Themes", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, Themes), NULL },
		{ "FloorFilter", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, FloorFilter), NULL },
		{ "BlankScreen", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, BlankScreen), NULL },
		{ "SoundEnv", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, SoundEnv), NULL },
		{ "Waypoint", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Waypoint), NULL },
		{ "LevelName", EXCEL_TYPE_STRING, 39, offsetof(LEVELDATAREC, LevelName), NULL },
		{ "LevelWarp", EXCEL_TYPE_STRING, 39, offsetof(LEVELDATAREC, LevelWarp), NULL },
		{ "EntryFile", EXCEL_TYPE_STRING, 39, offsetof(LEVELDATAREC, EntryFile), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTLEVELDATAREC ptLevel;
	int i;
	int j;
	int k;

	sgtDataTables.ptLevelsTxt = (PTLEVELDATAREC)DataTblsAllocAndTokenize(hArchive, "levels", tDesc, &sgtDataTables.nLevelData, sizeof(LEVELDATAREC));
#line 199
	D2ASSERT(sgtDataTables.nLevelData < MAX_LEVEL_ID);
	for (i = 0; i < sgtDataTables.nLevelData; i++)
	{
		ptLevel = &sgtDataTables.ptLevelsTxt[i];
		memset(ptLevel->wszLevelName, 0, sizeof(ptLevel->wszLevelName));
		memset(ptLevel->wszLevelWarp, 0, sizeof(ptLevel->wszLevelWarp));
		Unicode::strncpy((Unicode *)ptLevel->wszLevelName, StrGetStringByKey(ptLevel->LevelName), 40);
		ptLevel->wszLevelName[39] = 0;
		Unicode::strncpy((Unicode *)ptLevel->wszLevelWarp, StrGetStringByKey(ptLevel->LevelWarp), 40);
		ptLevel->wszLevelWarp[39] = 0;
		for (j = 0; j < sgtDataTables.nLevelData; j++)
		{
			for (k = 0; k < 25; k++)
			{
				if (ptLevel->mon[k] < 0)
					break;
			}
			ptLevel->bNumMon = k;
			for (k = 0; k < 25; k++)
			{
				if (ptLevel->nmon[k] < 0)
					break;
			}
			ptLevel->bNumNMon = k;
			for (k = 0; k < 25; k++)
			{
				if (ptLevel->umon[k] < 0)
					break;
			}
			ptLevel->bNumUMon = k;
		}
	}
}

PTLEVELDATAREC __stdcall LvlTblsGetLevelData(int eLevelID)
{
	return eLevelID > 0 && eLevelID < sgptDataTables->nLevelData ? &sgptDataTables->ptLevelsTxt[eLevelID] : NULL;
}

BYTE __stdcall LvlTblsGetRain(int eLevelID)
{
	if (eLevelID > 0 && eLevelID < sgptDataTables->nLevelData)
		return sgptDataTables->ptLevelsTxt[eLevelID].Rain;
	return 0;
}

BYTE __stdcall LvlTblsGetNoPer(int eLevelID)
{
	if (eLevelID > 0 && eLevelID < sgptDataTables->nLevelData)
		return sgptDataTables->ptLevelsTxt[eLevelID].NoPer;
	return 0;
}

BYTE __stdcall LvlTblsGetMud(int eLevelID)
{
	if (eLevelID > 0 && eLevelID < sgptDataTables->nLevelData)
		return sgptDataTables->ptLevelsTxt[eLevelID].Mud;
	return 0;
}

void __fastcall LvlTblsFreeLevels(void)
{
	if (sgptDataTables->ptLevelsTxt)
		DataTblsFreeBlock(sgptDataTables->ptLevelsTxt);
	sgptDataTables->nLevelData = 0;
}

DWORD __stdcall LvlTblsGetMonLvl(int eLevelID, BYTE bDifficultyLevel, BOOL fExpansion)
{
	PTLEVELDATAREC ptLevel;

	if (bDifficultyLevel >= NUM_DIFFICULTY_LEVELS)
		return 1;
	ptLevel = LvlTblsGetLevelData(eLevelID);
	if (ptLevel == NULL)
		return 1;
	if (fExpansion)
		return ptLevel->MonLvlEx[bDifficultyLevel];
	return ptLevel->MonLvl[bDifficultyLevel];
}

int * __fastcall LvlTblsGetPortalLevels(int *pnCount)
{
	*pnCount = sgnPortalLevels;
	return gpnPortalLevels;
}

static __inline void LvlTblsFindPortalLevels(PTLEVELSREC ptLevels)
{
	PTLEVELSREC ptLevel;
	int nPortalIndex;
	int i;

	sgnPortalLevels = 0;
	ptLevel = ptLevels;
	for (i = 0; i < sgptDataTables->nLevelData; ptLevel++, i++)
	{
		if (ptLevel->Portal)
			sgnPortalLevels++;
	}
	if (sgnPortalLevels)
	{
#line 364
		gpnPortalLevels = (int *)D2ALLOCPOOL(NULL, sgnPortalLevels * sizeof(int));
		memset(gpnPortalLevels, 0, sgnPortalLevels * sizeof(int));
	}
	nPortalIndex = 0;
	ptLevel = ptLevels;
	for (i = 0; i < sgptDataTables->nLevelData; ptLevel++, i++)
	{
		if (ptLevel->Portal)
		{
#line 375
			D2ASSERT(nPortalIndex < sgnPortalLevels);
			gpnPortalLevels[nPortalIndex++] = i;
		}
	}
}

void __fastcall LvlTblsLoadLevelDefs(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "QuestFlag", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, QuestFlag), NULL },
		{ "QuestFlagEx", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, QuestFlagEx), NULL },
		{ "Layer", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Layer), NULL },
		{ "SizeX", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SizeX[0]), NULL },
		{ "SizeY", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SizeY[0]), NULL },
		{ "SizeX(N)", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SizeX[1]), NULL },
		{ "SizeY(N)", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SizeY[1]), NULL },
		{ "SizeX(H)", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SizeX[2]), NULL },
		{ "SizeY(H)", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SizeY[2]), NULL },
		{ "OffsetX", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, OffsetX), NULL },
		{ "OffsetY", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, OffsetY), NULL },
		{ "Depend", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Depend), NULL },
		{ "DrlgType", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, DrlgType), NULL },
		{ "LevelType", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, LevelType), NULL },
		{ "SubType", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SubType), NULL },
		{ "SubTheme", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SubTheme), NULL },
		{ "SubWaypoint", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SubWaypoint), NULL },
		{ "SubShrine", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SubShrine), NULL },
		{ "Vis0", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[0]), NULL },
		{ "Vis1", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[1]), NULL },
		{ "Vis2", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[2]), NULL },
		{ "Vis3", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[3]), NULL },
		{ "Vis4", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[4]), NULL },
		{ "Vis5", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[5]), NULL },
		{ "Vis6", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[6]), NULL },
		{ "Vis7", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[7]), NULL },
		{ "Warp0", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[0]), NULL },
		{ "Warp1", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[1]), NULL },
		{ "Warp2", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[2]), NULL },
		{ "Warp3", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[3]), NULL },
		{ "Warp4", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[4]), NULL },
		{ "Warp5", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[5]), NULL },
		{ "Warp6", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[6]), NULL },
		{ "Warp7", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[7]), NULL },
		{ "Intensity", EXCEL_TYPE_BYTE, 0, offsetof(LEVELSREC, Intensity), NULL },
		{ "Red", EXCEL_TYPE_BYTE, 0, offsetof(LEVELSREC, Red), NULL },
		{ "Green", EXCEL_TYPE_BYTE, 0, offsetof(LEVELSREC, Green), NULL },
		{ "Blue", EXCEL_TYPE_BYTE, 0, offsetof(LEVELSREC, Blue), NULL },
		{ "Portal", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Portal), NULL },
		{ "Position", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Position), NULL },
		{ "SaveMonsters", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SaveMonsters), NULL },
		{ "LOSDraw", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, LOSDraw), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgtDataTables.ptLevelDefsTxt = (PTLEVELSREC)DataTblsAllocAndTokenize(hArchive, "leveldefs", tDesc, NULL, sizeof(LEVELSREC));
	LvlTblsFindPortalLevels(sgtDataTables.ptLevelDefsTxt);
}

void __fastcall LvlTblsFreeLevelDefs(void)
{
	if (sgtDataTables.ptLevelDefsTxt)
		DataTblsFreeBlock(sgtDataTables.ptLevelDefsTxt);
	if (gpnPortalLevels)
	{
#line 473
		D2FREEPOOL(NULL, gpnPortalLevels);
	}
}

PTLEVELSREC __fastcall LvlTblsGetLevelDef(int eLevelID)
{
	return eLevelID >= 0 && eLevelID < sgptDataTables->nLevelData ? &sgtDataTables.ptLevelDefsTxt[eLevelID] : NULL;
}

void __fastcall LvlTblsLoadLvlTypes(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "File 1", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[0]), NULL },
		{ "File 2", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[1]), NULL },
		{ "File 3", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[2]), NULL },
		{ "File 4", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[3]), NULL },
		{ "File 5", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[4]), NULL },
		{ "File 6", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[5]), NULL },
		{ "File 7", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[6]), NULL },
		{ "File 8", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[7]), NULL },
		{ "File 9", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[8]), NULL },
		{ "File 10", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[9]), NULL },
		{ "File 11", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[10]), NULL },
		{ "File 12", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[11]), NULL },
		{ "File 13", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[12]), NULL },
		{ "File 14", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[13]), NULL },
		{ "File 15", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[14]), NULL },
		{ "File 16", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[15]), NULL },
		{ "File 17", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[16]), NULL },
		{ "File 18", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[17]), NULL },
		{ "File 19", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[18]), NULL },
		{ "File 20", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[19]), NULL },
		{ "File 21", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[20]), NULL },
		{ "File 22", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[21]), NULL },
		{ "File 23", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[22]), NULL },
		{ "File 24", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[23]), NULL },
		{ "File 25", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[24]), NULL },
		{ "File 26", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[25]), NULL },
		{ "File 27", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[26]), NULL },
		{ "File 28", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[27]), NULL },
		{ "File 29", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[28]), NULL },
		{ "File 30", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[29]), NULL },
		{ "File 31", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[30]), NULL },
		{ "File 32", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[31]), NULL },
		{ "Act", EXCEL_TYPE_BYTE, 0, offsetof(LVLTYPESTXT, Act), NULL },
		{ "Expansion", EXCEL_TYPE_DWORD, 0, offsetof(LVLTYPESTXT, Expansion), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	char szPath[60];
	PTLVLTYPESTXT ptLvlTypes;
	char *pszFile;
	int nLength;
	int k;
	int i;
	DWORD j;

	sgptDrlgLevelTypeDefs = (PTLVLTYPESTXT)DataTblsAllocAndTokenize(hArchive, "lvltypes", tDesc, &gnLvlTypes, sizeof(LVLTYPESTXT));
	ptLvlTypes = sgptDrlgLevelTypeDefs;
	for (i = 0; i < gnLvlTypes; ptLvlTypes++, i++)
	{
		for (j = 0; j < 32; j++)
		{
			pszFile = ptLvlTypes->File[j];
			nLength = strlen(pszFile);
			if (nLength != 0)
			{
				for (k = 0; k < nLength; k++)
				{
					if (pszFile[k] == '/')
						pszFile[k] = '\\';
				}
			}
			if (nLength > 1)
			{
				wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\TILES", pszFile);
				strcpy(pszFile, szPath);
			}
		}
	}
}

void __fastcall LvlTblsFreeLvlTypes(void)
{
	DataTblsFreeBlock(sgptDrlgLevelTypeDefs);
}

PTLVLTYPESTXT __stdcall LvlTblsGetLevelTypeDef(int nType)
{
#line 593
	D2ASSERT(sgptDrlgLevelTypeDefs);
	return &sgptDrlgLevelTypeDefs[nType];
}

BOOL __stdcall LvlTblsTestLevelTypeAct(int nType, BYTE bAct)
{
	PTLVLTYPESTXT ptType;

	ptType = LvlTblsGetLevelTypeDef(nType);
	if (ptType && ptType->Act == bAct)
		return TRUE;
	return FALSE;
}

void __stdcall LvlTblsGetLevelTypeFile(int nType, int nFile, char *pszFile)
{
	PTLVLTYPESTXT ptType;

	ptType = LvlTblsGetLevelTypeDef(nType);
	pszFile[0] = '\0';
	if (ptType && nFile < (int)arrsize(ptType->File))
		strcpy(pszFile, ptType->File[nFile]);
}

void __fastcall LvlTblsLoadLvlPrest(HD2ARCHIVE hArchive, BOOL fLoadFiles)
{
	EXCELFIELD tDesc[] =
	{
		{ "Def", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Def), NULL },
		{ "LevelId", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, LevelId), NULL },
		{ "Populate", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Populate), NULL },
		{ "Logicals", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Logicals), NULL },
		{ "Outdoors", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Outdoors), NULL },
		{ "Animate", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Animate), NULL },
		{ "KillEdge", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, KillEdge), NULL },
		{ "FillBlanks", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, FillBlanks), NULL },
		{ "SizeX", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, SizeX), NULL },
		{ "SizeY", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, SizeY), NULL },
		{ "AutoMap", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, AutoMap), NULL },
		{ "Scan", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Scan), NULL },
		{ "Pops", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Pops), NULL },
		{ "PopPad", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, PopPad), NULL },
		{ "Files", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Files), NULL },
		{ "File1", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[0]), NULL },
		{ "File2", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[1]), NULL },
		{ "File3", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[2]), NULL },
		{ "File4", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[3]), NULL },
		{ "File5", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[4]), NULL },
		{ "File6", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[5]), NULL },
		{ "Dt1Mask", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Dt1Mask), NULL },
		{ "Expansion", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Expansion), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	char szPath[60];
	int nAllocSize;
	PTLVLPRESTTXT ptRow;
	char *pszFile;
	int nLength;
	int k;
	int i;
	DWORD j;
	BOOL fExpansion;

	sgtDataTables.ptLvlPrestTxt = (PTLVLPRESTTXT)DataTblsAllocAndTokenize(hArchive, "lvlprest", tDesc, &sgtDataTables.nNumLvlPrests, sizeof(LVLPRESTTXT));
	if (fLoadFiles)
	{
		nAllocSize = sgptDataTables->nNumLvlPrests * 6 * sizeof(PTPRESETDS1);
#line 679
		gpptPresetFiles = (PTPRESETDS1 *)D2ALLOC2(nAllocSize);
		memset(gpptPresetFiles, 0, nAllocSize);
	}
	ptRow = sgtDataTables.ptLvlPrestTxt;
	fExpansion = FogIsExpansion();
	for (i = 0; i < LvlTblsGetNumLvlPrests(); i++, ptRow++)
	{
		if (!fExpansion && ptRow->Expansion)
			continue;
		for (j = 0; j < 6; j++)
		{
			pszFile = ptRow->File[j];
			nLength = strlen(pszFile);
			if (nLength != 0)
				for (k = 0; k < nLength; k++)
				{
					if (pszFile[k] == '/')
						pszFile[k] = '\\';
				}
			if (nLength > 1)
			{
				wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\TILES", pszFile);
				strcpy(pszFile, szPath);
			}
			if (fLoadFiles && strlen(pszFile) > 1)
				PresetLoadFile(&gpptPresetFiles[i * 6 + j], NULL, pszFile);
		}
	}
}

void __fastcall LvlTblsFreeLvlPrest(void)
{
	int i;

	if (gpptPresetFiles)
	{
		for (i = 0; i < sgptDataTables->nNumLvlPrests * 6; i++)
		{
			if (gpptPresetFiles[i])
				PresetFreeFile(&gpptPresetFiles[i]);
		}
#line 722
		D2FREE2(gpptPresetFiles);
		gpptPresetFiles = NULL;
	}
	if (sgtDataTables.ptLvlPrestTxt)
		DataTblsFreeBlock(sgtDataTables.ptLvlPrestTxt);
}

PTLVLPRESTTXT __stdcall LvlTblsGetPrest(int nIndex)
{
	return nIndex >= 0 && nIndex < sgptDataTables->nNumLvlPrests ? &sgtDataTables.ptLvlPrestTxt[nIndex] : NULL;
}

PTLVLPRESTTXT __fastcall LvlTblsGetPrestByLevel(int nLevelId)
{
	int i;

	for (i = 0; i < LvlTblsGetNumLvlPrests(); i++)
	{
		if (sgtDataTables.ptLvlPrestTxt[i].LevelId == nLevelId)
			return &sgtDataTables.ptLvlPrestTxt[i];
	}
	return NULL;
}

void __fastcall LvlTblsLoadLvlWarp(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Id", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, Id), NULL },
		{ "SelectX", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, SelectX), NULL },
		{ "SelectY", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, SelectY), NULL },
		{ "SelectDX", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, SelectDX), NULL },
		{ "SelectDY", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, SelectDY), NULL },
		{ "ExitWalkX", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, ExitWalkX), NULL },
		{ "ExitWalkY", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, ExitWalkY), NULL },
		{ "OffsetX", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, OffsetX), NULL },
		{ "OffsetY", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, OffsetY), NULL },
		{ "LitVersion", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, LitVersion), NULL },
		{ "Tiles", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, Tiles), NULL },
		{ "Direction", EXCEL_TYPE_STRING, 1, offsetof(LVLWARPTXT, Direction), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int nSize;

	sgptWarpDefs = (PTLVLWARPTXT)DataTblsAllocAndTokenize(hArchive, "lvlwarp", tDesc, &nSize, sizeof(LVLWARPTXT));
	sgnWarpDefs = nSize;
}

void __fastcall LvlTblsFreeLvlWarp(void)
{
	DataTblsFreeBlock(sgptWarpDefs);
}

PTLVLWARPTXT __fastcall LvlTblsGetWarpDef(int nWarp, char cDirection)
{
	PTLVLWARPTXT ptWarp;
	int i;

#line 811
	D2ASSERT(sgptWarpDefs);
	ptWarp = sgptWarpDefs;
	for (i = 0; i < sgnWarpDefs; ptWarp++, i++)
	{
		if (ptWarp->Id == nWarp && (cDirection == 'b' || ptWarp->Direction[0] == 'b' || ptWarp->Direction[0] == cDirection))
			return ptWarp;
	}
#line 826
	D2ASSERTMSG(FALSE, "Error in DRLG related to stairs that connect levels");
	return NULL;
}

PTLVLMAZETXT __fastcall LvlTblsLoadLvlMaze(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "Level", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, Level), NULL },
		{ "Rooms", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, Rooms[0]), NULL },
		{ "Rooms(N)", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, Rooms[1]), NULL },
		{ "Rooms(H)", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, Rooms[2]), NULL },
		{ "SizeX", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, SizeX), NULL },
		{ "SizeY", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, SizeY), NULL },
		{ "Merge", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, Merge), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgptMazeDefs = (PTLVLMAZETXT)DataTblsAllocAndTokenize(hArchive, "lvlmaze", tDesc, &sgnMazeDefs, sizeof(LVLMAZETXT));
	return sgptMazeDefs;
}

void __fastcall LvlTblsFreeLvlMaze(void)
{
	DataTblsFreeBlock(sgptMazeDefs);
}

PTLVLMAZETXT __fastcall LvlTblsGetMazeDef(int nLevelId)
{
	int ii;

#line 867
	D2ASSERT(sgptMazeDefs);
	for (ii = 0; ii < sgnMazeDefs; ii++)
	{
		if (sgptMazeDefs[ii].Level == nLevelId)
			return &sgptMazeDefs[ii];
	}
#line 876
	D2ASSERT(ii < sgnMazeDefs);
}

void __fastcall LvlTblsLoadLvlSub(HD2ARCHIVE hArchive, BOOL fLoadFiles, BOOL fLoadFiles2)
{
	EXCELFIELD tDesc[] =
	{
		{ "Type", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Type), NULL },
		{ "File", EXCEL_TYPE_STRING, 59, offsetof(LVLSUBTXT, File), NULL },
		{ "CheckAll", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, CheckAll), NULL },
		{ "BordType", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, BordType), NULL },
		{ "GridSize", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, GridSize), NULL },
		{ "Dt1Mask", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Dt1Mask), NULL },
		{ "Prob0", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Prob[0]), NULL },
		{ "Trials0", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Trials[0]), NULL },
		{ "Max0", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Max[0]), NULL },
		{ "Prob1", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Prob[1]), NULL },
		{ "Trials1", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Trials[1]), NULL },
		{ "Max1", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Max[1]), NULL },
		{ "Prob2", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Prob[2]), NULL },
		{ "Trials2", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Trials[2]), NULL },
		{ "Max2", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Max[2]), NULL },
		{ "Prob3", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Prob[3]), NULL },
		{ "Trials3", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Trials[3]), NULL },
		{ "Max3", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Max[3]), NULL },
		{ "Prob4", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Prob[4]), NULL },
		{ "Trials4", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Trials[4]), NULL },
		{ "Max4", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Max[4]), NULL },
		{ "Expansion", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Expansion), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	char szPath[60];
	int nMaxType;
	int nType;
	char *pszFile;
	int nLength;
	int k;
	int i;
	int ii;
	PTLVLSUBTXT ptLvlSub;
	BOOL fExpansion;

	nMaxType = 0;
	sgptTileSubs = (PTLVLSUBTXT)DataTblsAllocAndTokenize(hArchive, "lvlsub", tDesc, &gnLvlSub, sizeof(LVLSUBTXT));
	for (i = 0; i < gnLvlSub; i++)
	{
		if (sgptTileSubs[i].Type > nMaxType)
			nMaxType = sgptTileSubs[i].Type;
	}
	if (nMaxType)
	{
#line 934
		sgpnTileSubsTypeStart = (int *)D2ALLOCPOOL(NULL, (nMaxType + 1) * sizeof(int));
		memset(sgpnTileSubsTypeStart, 0, (nMaxType + 1) * sizeof(int));
		nType = 0;
		for (i = 0; i < gnLvlSub; i++)
		{
			if (sgptTileSubs[i].Type != nType)
			{
				nType = sgptTileSubs[i].Type;
				sgpnTileSubsTypeStart[nType] = i;
			}
		}
	}
	if (!fLoadFiles)
	{
#line 950
		D2ASSERT(gptSubsFilesCS == FALSE);
#line 952
		gptSubsFilesCS = (LPCRITICAL_SECTION)D2ALLOC2(sizeof(CRITICAL_SECTION));
		InitializeCriticalSection(gptSubsFilesCS);
	}
	if (fLoadFiles || fLoadFiles2)
	{
#line 958
		sgpptSubsFiles = (PTPRESETDS1 *)D2ALLOC2(gnLvlSub * sizeof(PTPRESETDS1));
		memset(sgpptSubsFiles, 0, gnLvlSub * sizeof(PTPRESETDS1));
	}
	ptLvlSub = sgptTileSubs;
	fExpansion = FogIsExpansion();
	for (ii = 0; ii < gnLvlSub; ii++, ptLvlSub++)
	{
		pszFile = ptLvlSub->File;
		nLength = strlen(pszFile);
		if (nLength != 0)
			for (k = 0; k < nLength; k++)
			{
				if (pszFile[k] == '/')
					pszFile[k] = '\\';
			}
		if (nLength > 1)
		{
			wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\TILES", pszFile);
			strcpy(pszFile, szPath);
		}
		if ((fExpansion || !ptLvlSub->Expansion) && (fLoadFiles || fLoadFiles2))
		{
			PresetLoadFile(&sgpptSubsFiles[ii], NULL, pszFile);
#line 977
			D2ASSERT(sgpptSubsFiles[ii]->nClusters);
		}
	}
}

void __fastcall LvlTblsFreeLvlSub(void)
{
	int i;

	if (sgpptSubsFiles)
	{
		for (i = 0; i < gnLvlSub; i++)
		{
			if (sgpptSubsFiles[i])
				PresetFreeFile(&sgpptSubsFiles[i]);
		}
#line 993
		D2FREE2(sgpptSubsFiles);
		sgpptSubsFiles = NULL;
	}
	if (sgptTileSubs)
	{
		for (i = 0; i < gnLvlSub; i++)
			TileSubFreeRow(&sgptTileSubs[i]);
		DataTblsFreeBlock(sgptTileSubs);
		sgptTileSubs = NULL;
	}
	if (sgpnTileSubsTypeStart)
	{
#line 1009
		D2FREEPOOL(NULL, sgpnTileSubsTypeStart);
		sgpnTileSubsTypeStart = NULL;
	}
	if (gptSubsFilesCS)
	{
		DeleteCriticalSection(gptSubsFilesCS);
#line 1016
		D2FREE2(gptSubsFilesCS);
		gptSubsFilesCS = NULL;
	}
}

PTLVLSUBTXT __fastcall LvlTblsGetTileSubs(int nType)
{
#line 1026
	D2ASSERT(nType >= 0);
#line 1027
	D2ASSERT(sgptTileSubs);
#line 1028
	D2ASSERT(sgpnTileSubsTypeStart);
	return &sgptTileSubs[sgpnTileSubsTypeStart[nType]];
}

void __fastcall LvlTblsLoadLvlTypeFiles(HD2ARCHIVE hArchive)
{
	struct D2FINDTILEKEY ***pptTiles;
	char *pszFile;
	int i;
	int j;
	int nSize;
	BOOL fExpansion;

#line 1057
	D2ASSERT(sgptDrlgLevelTypeDefs);
#line 1060
	nSize = gnLvlTypes * 4096; gpptLvlTypeTiles = (struct D2FINDTILEKEY ***)D2ALLOCPOOL(NULL, nSize);
	memset(gpptLvlTypeTiles, 0, nSize);
	pptTiles = gpptLvlTypeTiles;
	fExpansion = FogIsExpansion();
	for (i = 0; i < gnLvlTypes; i++)
	{
		for (j = 0; j < 32; j++)
		{
			pszFile = sgptDrlgLevelTypeDefs[i].File[j];
			if (!strcmp(pszFile, "0"))
				break;
			if (fExpansion || !sgptDrlgLevelTypeDefs[i].Expansion)
				D2CMPTileLibraryAddProject(pptTiles, pszFile);
		}
		pptTiles += 1024;
	}
}

void __fastcall LvlTblsFreeLvlTypeFiles(void)
{
	if (gpptLvlTypeTiles)
	{
#line 1099
		D2FREEPOOL(NULL, gpptLvlTypeTiles);
	}
}

static __inline int LvlTblsGetLevelType(const char *pszName)
{
	int ii;

	if (pszName[0] == '0')
		return 0;
	for (ii = 0; ii < NUM_LEVEL_TYPES; ii++)
	{
		if (!strcmp(pszName, sgcszLevelTypeNames[ii]))
			return ii;
	}
#line 1206
	D2ASSERT(ii < NUM_LEVEL_TYPES);
	return ii;
}

static __inline int LvlTblsGetBaseTile(const char *pszName)
{
	int ii;

	if (pszName[0] == '0')
		return 0;
	for (ii = 0; ii < NUM_BASE_TILES; ii++)
	{
		if (!strcmp(pszName, sgcszBaseTileNames[ii]))
			return ii;
	}
#line 1249
	D2ASSERT(ii < NUM_BASE_TILES);
	return ii;
}

void __fastcall LvlTblsLoadAutomap(HD2ARCHIVE hArchive)
{
	SeedInit(sgptAutomapSeed);
	SeedSet(sgptAutomapSeed, 0);
	EXCELFIELD tDesc[] =
	{
		{ "LevelName", EXCEL_TYPE_STRING, 15, offsetof(AUTOMAPTXT, LevelName), NULL },
		{ "TileName", EXCEL_TYPE_STRING, 7, offsetof(AUTOMAPTXT, TileName), NULL },
		{ "Style", EXCEL_TYPE_BYTE, 0, offsetof(AUTOMAPTXT, Style), NULL },
		{ "StartSequence", EXCEL_TYPE_BYTE, 0, offsetof(AUTOMAPTXT, StartSequence), NULL },
		{ "EndSequence", EXCEL_TYPE_BYTE, 0, offsetof(AUTOMAPTXT, EndSequence), NULL },
		{ "Cel1", EXCEL_TYPE_DWORD, 0, offsetof(AUTOMAPTXT, Cel[0]), NULL },
		{ "Cel2", EXCEL_TYPE_DWORD, 0, offsetof(AUTOMAPTXT, Cel[1]), NULL },
		{ "Cel3", EXCEL_TYPE_DWORD, 0, offsetof(AUTOMAPTXT, Cel[2]), NULL },
		{ "Cel4", EXCEL_TYPE_DWORD, 0, offsetof(AUTOMAPTXT, Cel[3]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int nSize;
	PTAUTOMAPTXT ptAutomap;
	PTAUTOMAPSUB ptSubs;
	int nType;
	int ii;
	int k;

	ptAutomap = (PTAUTOMAPTXT)DataTblsAllocAndTokenize(hArchive, "automap", tDesc, &nSize, sizeof(AUTOMAPTXT));
#line 1288
	ptSubs = (PTAUTOMAPSUB)D2ALLOCPOOL(NULL, nSize * sizeof(AUTOMAPSUB));
	memset(ptSubs, 0, nSize * sizeof(AUTOMAPSUB));
	for (ii = 0; ii < nSize; ii++)
	{
		ptSubs[ii].nLevelType = LvlTblsGetLevelType(ptAutomap[ii].LevelName);
		ptSubs[ii].nTile = LvlTblsGetBaseTile(ptAutomap[ii].TileName);
		ptSubs[ii].bStyle = ptAutomap[ii].Style;
		ptSubs[ii].bStartSequence = ptAutomap[ii].StartSequence;
		ptSubs[ii].bEndSequence = ptAutomap[ii].EndSequence;
		ptSubs[ii].anCels[0] = ptAutomap[ii].Cel[0];
		ptSubs[ii].anCels[1] = ptAutomap[ii].Cel[1];
		ptSubs[ii].anCels[2] = ptAutomap[ii].Cel[2];
		ptSubs[ii].anCels[3] = ptAutomap[ii].Cel[3];
		ptSubs[ii].nCelNum = 0;
		for (k = 0; k < 4; k++)
		{
			if (ptSubs[ii].anCels[k] == -1)
				break;
			ptSubs[ii].nCelNum++;
		}
#line 1310
		D2ASSERT(ptSubs[ii].nCelNum);
	}
	DataTblsFreeBlock(ptAutomap);
	sgnAutomapSubs = nSize;
	sgptAutomapSubs = ptSubs;
	for (k = 0; k < NUM_LEVEL_TYPES; k++)
	{
		sgtAutomapRanges[k].nStart = -1;
		sgtAutomapRanges[k].nEnd = -1;
	}
	for (ii = 0; ii < nSize; )
	{
		nType = ptSubs[ii].nLevelType;
		sgtAutomapRanges[nType].nStart = ii;
		while (ii + 1 < nSize && nType == ptSubs[ii + 1].nLevelType)
			ii++;
		ii++;
		sgtAutomapRanges[nType].nEnd = ii;
	}
#line 1337
	D2ASSERT(ii <= nSize);
}

#include "../DRLG/DrlgSeed.h"

int __fastcall LvlTblsGetAutomapCel(int eLevelType, int nTile, int nStyle, int nSequence)
{
	int nStart;
	int nEnd;
	int i;
	PTAUTOMAPSUB ptSub;

	if (eLevelType == LEVEL_TYPE_NONE)
		return -1;
	nStart = sgtAutomapRanges[eLevelType].nStart;
	nEnd = sgtAutomapRanges[eLevelType].nEnd;
	if (nStart == -1)
		return -1;
#line 1356
	D2ASSERT(nEnd != -1);
	for (i = nStart; i < nEnd; i++)
	{
		ptSub = &sgptAutomapSubs[i];
		if (ptSub->nLevelType == eLevelType && ptSub->nTile == nTile && (ptSub->bStyle == 255 || ptSub->bStyle == nStyle) && (ptSub->bStartSequence == 255 || (ptSub->bStartSequence <= nSequence && ptSub->bEndSequence >= nSequence)))
		{
			return sgptAutomapSubs[i].anCels[SeedRand(sgptAutomapSeed, sgptAutomapSubs[i].nCelNum)];
		}
	}
	return -1;
}

void __fastcall LvlTblsFreeAutomap(void)
{
	if (sgptAutomapSubs)
	{
#line 1378
		D2FREEPOOL(NULL, sgptAutomapSubs);
	}
	sgptAutomapSubs = NULL;
}
