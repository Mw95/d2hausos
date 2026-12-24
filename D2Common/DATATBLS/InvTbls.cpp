#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\InvTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>

int sgnInventoryInitStats = 0;
static PTINVENTORYTXT sgptInventoryInitStats = NULL;

#define NUM_INVENTORY_PAGE_STATS 16
#define NUM_GAME_RESOLUTIONS 2

void __fastcall InvTblsLoad(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"invLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, inv.Left), NULL},
			{"invRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, inv.Right), NULL},
			{"invTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, inv.Top), NULL},
			{"invBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, inv.Bottom), NULL},
			{"gridRows", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, grid.gridX), NULL},
			{"gridCols", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, grid.gridY), NULL},
			{"gridLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, grid.Left), NULL},
			{"gridRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, grid.Right), NULL},
			{"gridTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, grid.Top), NULL},
			{"gridBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, grid.Bottom), NULL},
			{"gridBoxWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, grid.BoxWidth), NULL},
			{"gridBoxHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, grid.BoxHeight), NULL},
			{"rArmLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[0].Left), NULL},
			{"rArmRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[0].Right), NULL},
			{"rArmTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[0].Top), NULL},
			{"rArmBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[0].Bottom), NULL},
			{"rArmWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[0].Width), NULL},
			{"rArmHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[0].Height), NULL},
			{"torsoLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[1].Left), NULL},
			{"torsoRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[1].Right), NULL},
			{"torsoTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[1].Top), NULL},
			{"torsoBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[1].Bottom), NULL},
			{"torsoWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[1].Width), NULL},
			{"torsoHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[1].Height), NULL},
			{"lArmLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[2].Left), NULL},
			{"lArmRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[2].Right), NULL},
			{"lArmTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[2].Top), NULL},
			{"lArmBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[2].Bottom), NULL},
			{"lArmWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[2].Width), NULL},
			{"lArmHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[2].Height), NULL},
			{"headLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[3].Left), NULL},
			{"headRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[3].Right), NULL},
			{"headTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[3].Top), NULL},
			{"headBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[3].Bottom), NULL},
			{"headWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[3].Width), NULL},
			{"headHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[3].Height), NULL},
			{"neckLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[4].Left), NULL},
			{"neckRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[4].Right), NULL},
			{"neckTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[4].Top), NULL},
			{"neckBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[4].Bottom), NULL},
			{"neckWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[4].Width), NULL},
			{"neckHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[4].Height), NULL},
			{"rHandLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[5].Left), NULL},
			{"rHandRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[5].Right), NULL},
			{"rHandTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[5].Top), NULL},
			{"rHandBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[5].Bottom), NULL},
			{"rHandWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[5].Width), NULL},
			{"rHandHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[5].Height), NULL},
			{"lHandLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[6].Left), NULL},
			{"lHandRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[6].Right), NULL},
			{"lHandTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[6].Top), NULL},
			{"lHandBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[6].Bottom), NULL},
			{"lHandWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[6].Width), NULL},
			{"lHandHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[6].Height), NULL},
			{"beltLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[7].Left), NULL},
			{"beltRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[7].Right), NULL},
			{"beltTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[7].Top), NULL},
			{"beltBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[7].Bottom), NULL},
			{"beltWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[7].Width), NULL},
			{"beltHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[7].Height), NULL},
			{"feetLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[8].Left), NULL},
			{"feetRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[8].Right), NULL},
			{"feetTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[8].Top), NULL},
			{"feetBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[8].Bottom), NULL},
			{"feetWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[8].Width), NULL},
			{"feetHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[8].Height), NULL},
			{"glovesLeft", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[9].Left), NULL},
			{"glovesRight", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[9].Right), NULL},
			{"glovesTop", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[9].Top), NULL},
			{"glovesBottom", EXCEL_TYPE_DWORD, 0, offsetof(INVENTORYTXT, atBodyLocs[9].Bottom), NULL},
			{"glovesWidth", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[9].Width), NULL},
			{"glovesHeight", EXCEL_TYPE_BYTE, 0, offsetof(INVENTORYTXT, atBodyLocs[9].Height), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	sgptInventoryInitStats = (PTINVENTORYTXT)DataTblsAllocAndTokenize(hArchive, "inventory", tDesc, &sgnInventoryInitStats, sizeof(INVENTORYTXT));
#line 111
	D2ASSERT(sgnInventoryInitStats == NUM_INVENTORY_PAGE_STATS * NUM_GAME_RESOLUTIONS);
}

void __fastcall InvTblsFree(void)
{
	DataTblsFreeBlock(sgptInventoryInitStats);
}

static __inline PTINVENTORYTXT InvTblsGetStats(DWORD nIndex)
{
#line 126
	D2ASSERT(sgptInventoryInitStats);
	if (nIndex > (DWORD)sgnInventoryInitStats)
		return NULL;
	return &sgptInventoryInitStats[nIndex];
}

void __stdcall InvTblsGetInvRect(DWORD nIndex, int nResolution, INVRECTTXT *ptRect)
{
	PTINVENTORYTXT ptStats;

	ptStats = InvTblsGetStats(nResolution * NUM_INVENTORY_PAGE_STATS + nIndex);
#line 139
	D2ASSERT(ptStats);
	*ptRect = ptStats->inv;
}

void __stdcall InvTblsGetGrid(DWORD nIndex, int nResolution, INVGRIDTXT *ptGrid)
{
	PTINVENTORYTXT ptStats;

	ptStats = InvTblsGetStats(nResolution * NUM_INVENTORY_PAGE_STATS + nIndex);
#line 150
	D2ASSERT(ptStats);
	*ptGrid = ptStats->grid;
}

void __stdcall InvTblsGetBodyLoc(DWORD nIndex, int nResolution, INVBODYLOCTXT *ptBodyLoc, int nLoc)
{
	PTINVENTORYTXT ptStats;
	INVBODYLOCTXT *ptBodyStats;

	ptStats = InvTblsGetStats(nResolution * NUM_INVENTORY_PAGE_STATS + nIndex);
#line 162
	D2ASSERT(ptStats);
	ptBodyStats = &ptStats->atBodyLocs[nLoc];
#line 164
	D2ASSERT(ptBodyStats);
	*ptBodyLoc = *ptBodyStats;
}
