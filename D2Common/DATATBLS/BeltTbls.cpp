#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\BeltTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>

static PTBELTSTXT sgptBeltInitStats;

#define NUM_BELT_STATS 7
#define NUM_GAME_RESOLUTIONS 2

void __fastcall BeltTblsLoad(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"numboxes", EXCEL_TYPE_BYTE, 0, offsetof(BELTSTXT, numboxes), NULL},
			{"box1left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[0].left), NULL},
			{"box1right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[0].right), NULL},
			{"box1top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[0].top), NULL},
			{"box1bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[0].bottom), NULL},
			{"box2left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[1].left), NULL},
			{"box2right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[1].right), NULL},
			{"box2top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[1].top), NULL},
			{"box2bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[1].bottom), NULL},
			{"box3left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[2].left), NULL},
			{"box3right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[2].right), NULL},
			{"box3top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[2].top), NULL},
			{"box3bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[2].bottom), NULL},
			{"box4left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[3].left), NULL},
			{"box4right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[3].right), NULL},
			{"box4top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[3].top), NULL},
			{"box4bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[3].bottom), NULL},
			{"box5left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[4].left), NULL},
			{"box5right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[4].right), NULL},
			{"box5top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[4].top), NULL},
			{"box5bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[4].bottom), NULL},
			{"box6left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[5].left), NULL},
			{"box6right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[5].right), NULL},
			{"box6top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[5].top), NULL},
			{"box6bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[5].bottom), NULL},
			{"box7left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[6].left), NULL},
			{"box7right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[6].right), NULL},
			{"box7top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[6].top), NULL},
			{"box7bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[6].bottom), NULL},
			{"box8left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[7].left), NULL},
			{"box8right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[7].right), NULL},
			{"box8top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[7].top), NULL},
			{"box8bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[7].bottom), NULL},
			{"box9left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[8].left), NULL},
			{"box9right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[8].right), NULL},
			{"box9top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[8].top), NULL},
			{"box9bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[8].bottom), NULL},
			{"box10left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[9].left), NULL},
			{"box10right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[9].right), NULL},
			{"box10top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[9].top), NULL},
			{"box10bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[9].bottom), NULL},
			{"box11left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[10].left), NULL},
			{"box11right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[10].right), NULL},
			{"box11top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[10].top), NULL},
			{"box11bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[10].bottom), NULL},
			{"box12left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[11].left), NULL},
			{"box12right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[11].right), NULL},
			{"box12top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[11].top), NULL},
			{"box12bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[11].bottom), NULL},
			{"box13left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[12].left), NULL},
			{"box13right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[12].right), NULL},
			{"box13top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[12].top), NULL},
			{"box13bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[12].bottom), NULL},
			{"box14left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[13].left), NULL},
			{"box14right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[13].right), NULL},
			{"box14top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[13].top), NULL},
			{"box14bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[13].bottom), NULL},
			{"box15left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[14].left), NULL},
			{"box15right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[14].right), NULL},
			{"box15top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[14].top), NULL},
			{"box15bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[14].bottom), NULL},
			{"box16left", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[15].left), NULL},
			{"box16right", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[15].right), NULL},
			{"box16top", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[15].top), NULL},
			{"box16bottom", EXCEL_TYPE_DWORD, 0, offsetof(BELTSTXT, box[15].bottom), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	int nSize;

	sgptBeltInitStats = (PTBELTSTXT)DataTblsAllocAndTokenize(hArchive, "belts", tDesc, &nSize, sizeof(BELTSTXT));
#line 105
	D2ASSERT(nSize / NUM_GAME_RESOLUTIONS == NUM_BELT_STATS);
}

void __fastcall BeltTblsFree(void)
{
	DataTblsFreeBlock(sgptBeltInitStats);
}

static __inline PTBELTSTXT BeltTblsGetStats(int nIndex)
{
	PTBELTSTXT ptStats;

#line 120
	D2ASSERT(sgptBeltInitStats);
	ptStats = sgptBeltInitStats + nIndex;
#line 121
	D2ASSERT(sgptBeltInitStats + nIndex);
	return ptStats;
}

void __stdcall BeltTblsGetBelt(int nIndex, int nResolution, BELTSTXT *ptBelt)
{
#line 130
	D2ASSERT(sgptBeltInitStats + nIndex);
	*ptBelt = sgptBeltInitStats[nResolution * NUM_BELT_STATS + nIndex];
}

void __stdcall BeltTblsGetBox(int nIndex, int nResolution, BELTBOXTXT *ptBox, int nBox)
{
	PTBELTSTXT ptStats;
	BELTBOXTXT *ptBoxStats;

	ptStats = BeltTblsGetStats(nResolution * NUM_BELT_STATS + nIndex);
	ptBoxStats = &ptStats->box[nBox];
#line 142
	D2ASSERT(ptBoxStats);
	*ptBox = *ptBoxStats;
}
