/* The statement logic of the getters follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DATATBLS\\OverlayTbls.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "DataTbls.h"
#include <stddef.h>

static __inline PTOVERLAYTXT __fastcall OverlayGetRec(int eOverlay)
{
	if (eOverlay >= 0 && eOverlay < sgptDataTables->nNumOverlays)
		return sgptDataTables->ptOverlayTxt + eOverlay;
	return NULL;
}

void __fastcall OverlayTblsLoad(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "overlay", EXCEL_TYPE_ADDNAMEWORD, 0, offsetof(OVERLAYTXT, overlay), &sgtDataTables.ptOverlayIndex },
		{ "Filename", EXCEL_TYPE_STRING, 64, offsetof(OVERLAYTXT, Filename), NULL },
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(OVERLAYTXT, version), NULL },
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

#line 56
	sgtDataTables.ptOverlayIndex = ExcelIndexCreate(D2_THIS_FILE, __LINE__);
	sgtDataTables.ptOverlayTxt = (PTOVERLAYTXT)DataTblsAllocAndTokenize(hArchive, "overlay", tDesc, &sgtDataTables.nNumOverlays, sizeof(OVERLAYTXT));
}

void __fastcall OverlayTblsFree(void)
{
	ExcelIndexFree(sgtDataTables.ptOverlayIndex);
	DataTblsFreeBlock(sgtDataTables.ptOverlayTxt);
	sgtDataTables.ptOverlayTxt = NULL;
}

int __stdcall OverlayTblsGetFrames(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = OverlayGetRec(eOverlay);
	if (ptStats == NULL)
		return 0;
	return ptStats->Frames;
}

int __stdcall OverlayTblsGetPreDraw(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = OverlayGetRec(eOverlay);
	if (ptStats == NULL)
		return 0;
	return ptStats->PreDraw;
}

int __stdcall OverlayTblsGetXoffset(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = OverlayGetRec(eOverlay);
	if (ptStats == NULL)
		return 0;
	return ptStats->Xoffset;
}

int __stdcall OverlayTblsGetYoffset(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = OverlayGetRec(eOverlay);
	if (ptStats == NULL)
		return 0;
	return ptStats->Yoffset;
}

int __stdcall OverlayTblsGetTrans(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = OverlayGetRec(eOverlay);
	if (ptStats == NULL)
		return 0;
	return ptStats->Trans;
}

BOOL __stdcall OverlayTblsGetLight(int eOverlay, int *pnInitRadius, int *pnRadius, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue)
{
	PTOVERLAYTXT ptStats;

	ptStats = OverlayGetRec(eOverlay);
	if (ptStats == NULL)
	{
		*pnInitRadius = 0;
		*pnRadius = 0;
		*pbRed = 0;
		*pbGreen = 0;
		*pbBlue = 0;
		return FALSE;
	}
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

	ptStats = OverlayGetRec(eOverlay);
	if (ptStats == NULL)
		return 0;
	return ptStats->nOneOfN;
}

int __stdcall OverlayTblsGetDir(int eOverlay)
{
	PTOVERLAYTXT ptStats;

	ptStats = OverlayGetRec(eOverlay);
	if (ptStats == NULL)
		return 0;
	return ptStats->Dir;
}
