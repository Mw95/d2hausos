#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\OverlayTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>

static PTOVERLAYTXT sgptOverlayStats = NULL;
static int sgnNumOverlayStats = 0;

void __fastcall OverlayTblsLoad(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Filename", EXCEL_TYPE_STRING, 64, offsetof(OVERLAYTXT, Filename), NULL },
		{ "Frames", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, Frames), NULL },
		{ "PreDraw", EXCEL_TYPE_BYTE, 0, offsetof(OVERLAYTXT, PreDraw), NULL },
		{ "1ofN", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, nOneOfN), NULL },
		{ "Dir", EXCEL_TYPE_BYTE, 0, offsetof(OVERLAYTXT, Dir), NULL },
		{ "Open", EXCEL_TYPE_BYTE, 0, offsetof(OVERLAYTXT, Open), NULL },
		{ "Beta", EXCEL_TYPE_BYTE, 0, offsetof(OVERLAYTXT, Beta), NULL },
		{ "Xoffset", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, Xoffset), NULL },
		{ "Yoffset", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, Yoffset), NULL },
		{ "Height1", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, Height1), NULL },
		{ "Height2", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, Height2), NULL },
		{ "Height3", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, Height3), NULL },
		{ "Height4", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, Height4), NULL },
		{ "AnimRate", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, AnimRate), NULL },
		{ "LoopWaitTime", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, LoopWaitTime), NULL },
		{ "Trans", EXCEL_TYPE_BYTE, 0, offsetof(OVERLAYTXT, Trans), NULL },
		{ "InitRadius", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, InitRadius), NULL },
		{ "Radius", EXCEL_TYPE_DWORD, 0, offsetof(OVERLAYTXT, Radius), NULL },
		{ "Red", EXCEL_TYPE_BYTE, 0, offsetof(OVERLAYTXT, Red), NULL },
		{ "Green", EXCEL_TYPE_BYTE, 0, offsetof(OVERLAYTXT, Green), NULL },
		{ "Blue", EXCEL_TYPE_BYTE, 0, offsetof(OVERLAYTXT, Blue), NULL },
		{ "NumDirections", EXCEL_TYPE_BYTE, 0, offsetof(OVERLAYTXT, NumDirections), NULL },
		{ "LocalBlood", EXCEL_TYPE_BYTE, 0, offsetof(OVERLAYTXT, LocalBlood), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgptOverlayStats = (PTOVERLAYTXT)DataTblsAllocAndTokenize(hArchive, "overlay", tDesc, (int *)&sgnNumOverlayStats, sizeof(OVERLAYTXT));
	if (sgnNumOverlayStats != NUM_OVERLAY_CLASSES)
#line 55
		D2WARNMSG("Your code does not match your xls data");
}

void __fastcall OverlayTblsFree(void)
{
	DataTblsFreeBlock(sgptOverlayStats);
}

PTOVERLAYTXT __stdcall OverlayTblsGetOverlay(int eOverlay)
{
#line 69
	D2ASSERT(sgptOverlayStats);
#line 70
	D2ASSERT(eOverlay < sgnNumOverlayStats);
	return &sgptOverlayStats[eOverlay];
}

int __stdcall OverlayTblsGetFrames(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = &sgptOverlayStats[eOverlay];
#line 80
	D2ASSERT(ptStats);
	return ptStats->Frames;
}

int __stdcall OverlayTblsGetPreDraw(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = &sgptOverlayStats[eOverlay];
#line 91
	D2ASSERT(ptStats);
	return ptStats->PreDraw;
}

int __stdcall OverlayTblsGetXoffset(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = &sgptOverlayStats[eOverlay];
#line 102
	D2ASSERT(ptStats);
	return ptStats->Xoffset;
}

int __stdcall OverlayTblsGetYoffset(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = &sgptOverlayStats[eOverlay];
#line 113
	D2ASSERT(ptStats);
	return ptStats->Yoffset;
}

int __stdcall OverlayTblsGetTrans(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = &sgptOverlayStats[eOverlay];
#line 124
	D2ASSERT(ptStats);
	return ptStats->Trans;
}

BOOL __stdcall OverlayTblsGetLight(int eOverlay, int *pnInitRadius, int *pnRadius, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue)
{
	PTOVERLAYTXT ptStats;

	ptStats = &sgptOverlayStats[eOverlay];
#line 136
	D2ASSERT(ptStats);
	*pnInitRadius = ptStats->InitRadius;
	*pnRadius = ptStats->Radius;
	*pbRed = ptStats->Red;
	*pbGreen = ptStats->Green;
	*pbBlue = ptStats->Blue;
	return *pnRadius || *pnInitRadius;

}

int __stdcall OverlayTblsGet1ofN(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = &sgptOverlayStats[eOverlay];
#line 153
	D2ASSERT(ptStats);
	return ptStats->nOneOfN;
}

int __stdcall OverlayTblsGetDir(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = &sgptOverlayStats[eOverlay];
#line 164
	D2ASSERT(ptStats);
	return ptStats->Dir;
}
