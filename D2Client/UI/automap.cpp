/* The statement logic of UIAutomapAddRoomUnits, UIAutomapDrawUnit and UIAutomapGetUnitColor follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UI\\automap.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "MonInlines.h"
#include "../UNIT/UnitRead.h"

static AUTOMAPPAIR sgatCelGroupPairs[49] =
{
	{ 0 },
	{ 1 },
	{ 2 },
	{ 3 },
	{ 6, 1 },
	{ 7, 1 },
	{ 8, 1 },
	{ 11, 2 },
	{ 12, 2 },
	{ 13, 3 },
	{ 14, 3 },
	{ 20, 4 },
	{ 38, 4 },
	{ 21, 5 },
	{ 39, 5 },
	{ 46, 6 },
	{ 47, 6 },
	{ 48, 6 },
	{ 49, 6 },
	{ 51, 7 },
	{ 52, 7 },
	{ 53, 7 },
	{ 54, 7 },
	{ 60, 8 },
	{ 70, 8 },
	{ 61, 9 },
	{ 71, 9 },
	{ 120, 10 },
	{ 169, 10 },
	{ 171, 10 },
	{ 121, 11 },
	{ 170, 11 },
	{ 172, 11 },
	{ 257, 12 },
	{ 258, 12 },
	{ 259, 12 },
	{ 266, 13 },
	{ 267, 13 },
	{ 337, 14 },
	{ 338, 14 },
	{ 472, 15 },
	{ 473, 15 },
	{ 474, 15 },
	{ 475, 15 },
	{ 520, 16 },
	{ 521, 16 },
	{ 522, 16 },
	{ 533, 17 },
	{ 534, 17 },
};
static int sgnAutomapScale = 10;
static BOOL sgfAutomapCenters = 1;
static BOOL sgfAutomapParty = 1;
static BOOL sgfAutomapPartyNames = 1;
static int sganCelGroups[2048] = {0};
static int sgnAutomapMode = 0;
static WORD *sgpwSaveCursor = 0;
static AUTOMAPBLOCK *sgptAutomapCellBlocks = 0;
static int sgnAutomapCellCount = 0;
static AUTOMAPLEVEL *sgptAutomapLevels = 0;
static AUTOMAPLEVEL *sgptAutomapLevelShown = 0;
static HCELFILE sgahAutomapMaps[4] = { 0 };
typedef RECT T_sgtAutomapRect;
#define sgtAutomapRect (*(T_sgtAutomapRect *)sgalAutomapRect)
static DWORD sgadwNumMapFrames[4] = {0};
static int sgnAutomapOffsetX = 0;
static int sgnAutomapOffsetY = 0;
static int sgnAutomapCenterX = 0;
static int sgnAutomapCenterY = 0;
static int sgnAutomapDrawX = 0;
static int sgnAutomapDrawY = 0;
static BOOL sgfAutomapRevealAll = 0;
static int sgnAutomapWaitFrames = 0;
static int sgnAutomapFades = 0;
static int sgnAutomapLastFades = 0;
static BYTE sgabAutomapColors[11] = {0};
static int sgnAutomapTextY = 0;
static int sgnAutomapBoxLeft = 0;
static int sgnAutomapBoxTop = 0;
static LONG sgalAutomapRect[4] = { 0 };
static int sgnAutomapTop = 0;
static int sgnAutomapLeftX = 0;
static BOOL sgfAutomapLeft = 0;
static BOOL sgfAutomapLeftA = 0;
static BOOL sgfAutomapLeftB = 0;
static BOOL sgfAutomapTrade = 0;
static BOOL sgfAutomapWasLeft = 0;
static int sgnAutomapLastX = 0;
static int sgnAutomapLastY = 0;
static int sgnAutomapPlayerX = 0;
static int sgnAutomapPlayerY = 0;

static void __fastcall UIAutomapSaveLevel(void);
static void __fastcall UIAutomapWriteLevelRecord(AUTOMAPSAVE *ptSave);

#include <limits.h>
static void __fastcall UIAutomapDrawRosterPlayer(ROSTERINFO *ptRoster);

#define BALANCE_LHIGH	(-1)
#define BALANCE_MHIGH	1

static const int sganTownSkippedCels[12] =
	{ 0, 10, 15, 16, 19, 20, 25, 30, 35, 36, 39, -1 };

static const int sganUnitMarkCross[13][2] =
{
	{ 0, -1 }, { 2, -2 }, { 4, -1 }, { 2, 0 }, { 4, 1 }, { 2, 2 }, { 0, 1 }, { -2, 2 }, { -4, 1 }, { -2, 0 },
	{ -4, -1 }, { -2, -2 }, { 0, -1 },
};

#define AUTOMAP_LOCAL_BUFFER_MAX	300
enum
{
	strautomapdif = 4183,
};

AUTOMAPCELL * __fastcall UIAutomapAllocCell(void);
static void __fastcall UIAutomapSaveLevel(void);
static void __fastcall UIAutomapWriteLevelRecord(AUTOMAPSAVE *ptSave);
static HANDLE __fastcall UIAutomapOpenSlotFile(void);
static inline void __fastcall UIAutomapCalcTreeSaveSize(AUTOMAPCELL *ptCell, DWORD *pdwSize);
static inline void __fastcall UIAutomapWriteTreeCells(AUTOMAPCELL *ptCell);
static void __fastcall UIAutomapLoadLevel(void);
static int __fastcall UIAutomapAddCell(AUTOMAPCELL *ptNew, AUTOMAPCELL **ppRoot);
static inline void __fastcall UIAutomapRotateTreeLess(AUTOMAPCELL **ppRoot);
static inline void __fastcall UIAutomapRotateTreeMore(AUTOMAPCELL **ppRoot);
static void __fastcall UIAutomapAddRoom(GAMEROOM *hRoom, BOOL fAll, AUTOMAPLEVEL *ptLevel);
static void __fastcall UIAutomapAddTile(DRLGTILE *ptTile, ROOM *ptDrlgRoom, AUTOMAPCELL **ppRoot);
static void __fastcall UIAutomapAddObject(UNIT *ptUnit, int nCelNum, AUTOMAPCELL **ppRoot);
static void __fastcall UIAutomapDrawTree(AUTOMAPCELL *ptCell, AUTOMAPDRAW *ptDraw);
static void __fastcall UIAutomapDrawUnits(void);
static BOOL __fastcall UIAutomapGetUnitColor(UNIT *ptUnit, BYTE *pbColor);
static __inline void __fastcall UIAutomapDrawName(const char *pszName, int nX, int nY, BYTE bColor);
static void __fastcall UIAutomapDrawCross(int nX, int nY, BYTE bColor);
static void __fastcall UIAutomapDrawGameName(void);
static void __fastcall UIAutomapDrawExpansion(void);
static void __fastcall UIAutomapDrawLevelName(void);
static void __fastcall UIAutomapDrawVersion(void);
static void __fastcall UIAutomapDrawLocalAddress(void);
static void __fastcall UIAutomapDrawDifficulty(void);

void __stdcall UIAutomapOnDownKey(_PARAMS *ptMsg)
{
	sgnAutomapOffsetY += 16;
}

void __stdcall UIAutomapOnUpKey(_PARAMS *ptMsg)
{
	sgnAutomapOffsetY -= 16;
}

void __stdcall UIAutomapOnLeftKey(_PARAMS *ptMsg)
{
	sgnAutomapOffsetX -= 16;
}

void __stdcall UIAutomapOnEndKey(_PARAMS *ptMsg)
{
}

void __stdcall UIAutomapOnRightKey(_PARAMS *ptMsg)
{
	sgnAutomapOffsetX += 16;
}

static void __fastcall UIAutomapCalcRect(void);
static void __fastcall UIAutomapLoadCels(void);

static __inline void UIAutomapCalcOffset(void)
{
	switch (sgnAutomapMode)
	{
	case 1:
		sgnAutomapOffsetX = gnScreenWidth / 3 - sgnAutomapLeftX - 16;
		sgnAutomapOffsetY = gnScreenHeight / 3 - sgnAutomapTop - 16;
		break;
	default:
		sgnAutomapOffsetX = 0;
		sgnAutomapOffsetY = 0;
		break;
	}
}

void __fastcall UIAutomapResetOffset(DWORD dwArg)
{
	if (sgfAutomapCenters != FALSE || dwArg != 0)
	{
		UIAutomapCalcRect();
		UIAutomapCalcOffset();
	}
}

static void __fastcall UIAutomapCalcRect(void)
{
	if (sgfAutomapTrade != PartyTestIconsShown() && sgnAutomapMode == 1)
	{
		sgfAutomapTrade = PartyTestIconsShown();
		UIAutomapCalcRect();
		UIAutomapCalcOffset();
		return;
	}
	if (sgfAutomapWasLeft != sgfAutomapLeft && sgnAutomapMode == 1)
	{
		sgfAutomapWasLeft = sgfAutomapLeft;
		UIAutomapCalcRect();
		UIAutomapCalcOffset();
		return;
	}
	if (sgfAutomapLeft != FALSE)
	{
		sgnAutomapLeftX = 0;
		sgnAutomapTop = PartyTestIconsShown() ? 96 : 0;
	}
	else
	{
		sgnAutomapLeftX = gnScreenWidth * 2 / 3;
		sgnAutomapTop = 78;
	}
	sgnAutomapBoxLeft = sgnAutomapLeftX;
	sgnAutomapBoxTop = sgnAutomapTop;
	switch (sgnAutomapMode)
	{
	case 1:
		sgtAutomapRect.left = sgnAutomapLeftX - 8;
		sgtAutomapRect.top = sgnAutomapTop;
		sgtAutomapRect.right = gnScreenWidth / 3 + sgnAutomapLeftX;
		sgtAutomapRect.bottom = gnScreenHeight / 3 + sgnAutomapTop;
		break;
	default:
		sgtAutomapRect.left = -16;
		sgtAutomapRect.top = -16;
		sgtAutomapRect.right = gnScreenWidth;
		sgtAutomapRect.bottom = gnScreenHeight;
		break;
	}
}

int __fastcall UIAutomapGetFades(void)
{
	if (sgnAutomapMode == 1 && sgnAutomapFades == 1)
		sgnAutomapFades = sgnAutomapLastFades ? 0 : 2;
	return sgnAutomapFades;
}

int __fastcall UIAutomapSetFades(int nValue)
{
	if (sgnAutomapMode == 1 && nValue == 1)
	{
		sgnAutomapFades = 1;
		nValue = sgnAutomapLastFades ? 0 : 2;
	}
	SRegSaveValue("Diablo II", "AutoMapFade", 0, nValue);
	sgnAutomapLastFades = nValue;
	sgnAutomapFades = nValue;
	return nValue;
}

BOOL __fastcall UIAutomapGetCenters(void)
{
	return sgfAutomapCenters;
}

BOOL __fastcall UIAutomapSetCenters(BOOL fValue)
{
	SRegSaveValue("Diablo II", "AutoMap Centers", 0, fValue);
	sgfAutomapCenters = fValue;
	return fValue;
}

BOOL __fastcall UIAutomapGetLeft(void)
{
	return sgfAutomapLeft;
}

BOOL __fastcall UIAutomapSetLeft(BOOL fValue)
{
	SRegSaveValue("Diablo II", "AutoMap Left", 0, fValue);
	sgfAutomapLeftA = fValue;
	sgfAutomapLeftB = fValue;
	sgfAutomapLeft = fValue;
	return fValue;
}

BOOL __fastcall UIAutomapGetParty(void)
{
	return sgfAutomapParty;
}

BOOL __fastcall UIAutomapSetParty(BOOL fValue)
{
	SRegSaveValue("Diablo II", "AutoMap Party", 0, fValue);
	sgfAutomapParty = fValue;
	return fValue;
}

BOOL __fastcall UIAutomapGetPartyNames(void)
{
	return sgfAutomapPartyNames;
}

BOOL __fastcall UIAutomapSetPartyNames(BOOL fValue)
{
	SRegSaveValue("Diablo II", "AutoMap Party Names", 0, fValue);
	sgfAutomapPartyNames = fValue;
	return fValue;
}

AUTOMAPCELL * __fastcall UIAutomapAllocCell(void)
{
	int nCell;

	int nBlock;
	AUTOMAPBLOCK *ptBlock, *ptPrev;
	int i;

	ptPrev = NULL;
	ptBlock = sgptAutomapCellBlocks;
	nBlock = sgnAutomapCellCount / 512;
	nCell = sgnAutomapCellCount % 512;
	i = 0;
	sgnAutomapCellCount++;
	while (ptBlock != NULL)
	{
		if (!(i >= nBlock))
		{
			ptPrev = ptBlock;
			ptBlock = ptBlock->ptNext;
			i++;
		}
		else
			break;
	}
	if (ptBlock == NULL)
	{
#line 861
		ptBlock = (AUTOMAPBLOCK *)D2ALLOC2(sizeof(AUTOMAPBLOCK));
		for (i = 0; i < (int)(sizeof(AUTOMAPBLOCK) / sizeof(DWORD)); i++)
			((DWORD *)ptBlock)[i] = 0;
		if (ptPrev != NULL)
			ptPrev->ptNext = ptBlock;
		else
			sgptAutomapCellBlocks = ptBlock;
	}
	AUTOMAPCELL *ptCell = &ptBlock->atCell[nCell];
	memset(ptCell, 0, sizeof(AUTOMAPCELL));
	return ptCell;
}

static inline void UIAutomapFreeCells(void)
{
	AUTOMAPBLOCK *ptBlock;
	AUTOMAPBLOCK *ptNext;

	UIAutomapSaveLevel();
	if (sgptAutomapLevelShown == NULL)
		return;
	ptBlock = sgptAutomapCellBlocks;
	while (ptBlock != NULL)
	{
		ptNext = ptBlock;
		ptBlock = ptBlock->ptNext;
#line 1310
		D2FREE2(ptNext);
	}
	sgptAutomapCellBlocks = NULL;
	sgnAutomapCellCount = 0;
	sgptAutomapLevelShown->ptFloorCells = NULL;
	sgptAutomapLevelShown->ptWallCells = NULL;
	sgptAutomapLevelShown->ptUnitCells = NULL;
	sgptAutomapLevelShown->ptExtraCells = NULL;
}

static inline AUTOMAPLEVEL *UIAutomapLevelShow(DWORD dwLayer)
{
	AUTOMAPLEVEL *ptLevel;
	AUTOMAPLEVEL *ptNew;
	int i;

	for (ptLevel = sgptAutomapLevels; ptLevel != NULL; ptLevel = ptLevel->ptNext)
	{
		if (ptLevel->dwLayer == dwLayer)
			break;
	}
	if (ptLevel == NULL)
	{
#line 1517
		ptNew = (AUTOMAPLEVEL *)D2ALLOC2(sizeof(AUTOMAPLEVEL));
		for (i = 0; i < (int)(sizeof(AUTOMAPLEVEL) / sizeof(DWORD)); i++)
			((DWORD *)ptNew)[i] = 0;
		ptNew->dwLayer = dwLayer;
		ptNew->ptNext = sgptAutomapLevels;
		sgptAutomapLevels = ptNew;
		ptLevel = ptNew;
	}
	if (ptLevel != sgptAutomapLevelShown)
	{
		UIAutomapFreeCells();
		sgptAutomapLevelShown = ptLevel;
		UIAutomapLoadLevel();
	}
	return ptLevel;
}

void __fastcall UIAutomapUpdate(void)
{
	GAMEROOM **pptNear;
	int nNumNear;
	UNIT *hUnit;
	GAMEROOM *hRoom;
	AUTOMAPLEVEL *ptLevel;
	DWORD dwLayer;
	int nDX;
	int nDY;
	int nDist;
	DWORD i;

	if (sgnAutomapWaitFrames != 0)
	{
		sgnAutomapWaitFrames--;
		return;
	}
	hUnit = UnitGetPlayer();
#line 1686
	D2ASSERT(hUnit);
	sgnAutomapPlayerX = UnitGetScreenX(hUnit);
	sgnAutomapPlayerY = UnitGetScreenY(hUnit);
	nDX = sgnAutomapLastX - sgnAutomapPlayerX;
	if (nDX < 0)
		nDX = -nDX;
	nDY = sgnAutomapLastY - sgnAutomapPlayerY;
	if (nDY < 0)
		nDY = -nDY;
	if (nDX > nDY)
		nDist = (nDY + nDX * 2) / 2;
	else
		nDist = (nDX + nDY * 2) / 2;
	if (nDist < 80)
		return;
	sgnAutomapLastX = sgnAutomapPlayerX;
	sgnAutomapLastY = sgnAutomapPlayerY;
	hRoom = (GAMEROOM *)UnitGetControlRoom();
	if (hRoom == NULL)
		return;
	pptNear = NULL;
	nNumNear = 0;
	DungeonRoomGetNear(hRoom, &pptNear, &nNumNear);
	dwLayer = (LvlTblsGetLevelDef(DungeonRoomGetLevelId(hRoom)))->Layer;
	ptLevel = UIAutomapLevelShow(dwLayer);
	for (i = 0; i < nNumNear; i++)
	{
		if (dwLayer == (DWORD)(LvlTblsGetLevelDef(DungeonRoomGetLevelId(pptNear[i])))->Layer)
			UIAutomapAddRoom(pptNear[i], FALSE, ptLevel);
	}
}

static void __fastcall UIAutomapSaveLevel(void)
{
	if (sgptAutomapLevelShown == NULL)
		return;
	{ AUTOMAPSAVE tSave = { 0 };
	tSave.dwLayer = sgptAutomapLevelShown->dwLayer;
	tSave.dwMapStyle = sgptAutomapLevelShown->dwMapStyle;
	tSave.dwObjectSeed = sgptGameSeeds->dwObjectSeed;
	UIAutomapCalcTreeSaveSize(sgptAutomapLevelShown->ptFloorCells, &tSave.dwFloorSize);
	UIAutomapCalcTreeSaveSize(sgptAutomapLevelShown->ptWallCells, &tSave.dwWallsSize);
	UIAutomapCalcTreeSaveSize(sgptAutomapLevelShown->ptUnitCells, &tSave.dwUnitsSize);
	UIAutomapCalcTreeSaveSize(sgptAutomapLevelShown->ptExtraCells, &tSave.dwExtraSize);
	if (tSave.dwFloorSize == 0 && tSave.dwWallsSize == 0 && tSave.dwUnitsSize == 0 && tSave.dwExtraSize == 0)
		return;
	if (tSave.dwFloorSize != 0)
	{
#line 1258
		sgpwSaveCursor = (WORD *)D2ALLOC2(tSave.dwFloorSize);
		tSave.apwCells[0] = sgpwSaveCursor;
		UIAutomapWriteTreeCells(sgptAutomapLevelShown->ptFloorCells);
	}
	if (tSave.dwWallsSize != 0)
	{
#line 1265
		sgpwSaveCursor = (WORD *)D2ALLOC2(tSave.dwWallsSize);
		tSave.apwCells[1] = sgpwSaveCursor;
		UIAutomapWriteTreeCells(sgptAutomapLevelShown->ptWallCells);
	}
	if (tSave.dwUnitsSize != 0)
	{
#line 1272
		sgpwSaveCursor = (WORD *)D2ALLOC2(tSave.dwUnitsSize);
		tSave.apwCells[2] = sgpwSaveCursor;
		UIAutomapWriteTreeCells(sgptAutomapLevelShown->ptUnitCells);
	}
	if (tSave.dwExtraSize != 0)
	{
#line 1279
		sgpwSaveCursor = (WORD *)D2ALLOC2(tSave.dwExtraSize);
		tSave.apwCells[3] = sgpwSaveCursor;
		UIAutomapWriteTreeCells(sgptAutomapLevelShown->ptExtraCells);
	}
	UIAutomapWriteLevelRecord(&tSave);
	if (tSave.apwCells[0] != 0)
	{
#line 1289
		D2FREE2(tSave.apwCells[0]);
	}
	if (tSave.apwCells[1] != 0)
	{
#line 1290
		D2FREE2(tSave.apwCells[1]);
	}
	if (tSave.apwCells[2] != 0)
	{
#line 1291
		D2FREE2(tSave.apwCells[2]);
	}
	if (tSave.apwCells[3] != 0)
	{
#line 1292
		D2FREE2(tSave.apwCells[3]);
	}
	}
}

static void __fastcall UIAutomapWriteLevelRecord(AUTOMAPSAVE *ptSave)
{
	DWORD dwDone;
	DWORD dwPos;
	DWORD dwEnd;
	DWORD dwLast;
	HANDLE hFile;
	int i;

	hFile = UIAutomapOpenSlotFile();
	if (hFile == INVALID_HANDLE_VALUE)
		return;
	DWORD adwIndex[100] = { 0 };
	dwDone = 0;
	SafesockReadFile(hFile, adwIndex, sizeof(adwIndex), &dwDone, 0);
	if (dwDone != sizeof(adwIndex))
	{
		for (i = 0; i < 100; i++)
			adwIndex[i] = 0;
		SafesockSetFilePointer(hFile, 0, 0, 0);
		SafesockWriteFile(hFile, adwIndex, sizeof(adwIndex), &dwDone, 0);
	}
	dwPos = adwIndex[ptSave->dwLayer];
	dwEnd = GetFileSize(hFile, NULL);
	if (dwPos != 0)
	{
		do
		{
			SafesockSetFilePointer(hFile, dwPos, 0, 0);
			dwLast = dwPos;
			SafesockReadFile(hFile, &dwPos, sizeof(dwPos), &dwDone, 0);
		}
		while (dwPos != 0);
		SafesockSetFilePointer(hFile, dwLast, 0, 0);
		SafesockWriteFile(hFile, &dwEnd, sizeof(dwEnd), &dwDone, 0);
	}
	else
		adwIndex[ptSave->dwLayer] = dwEnd;
	SafesockSetFilePointer(hFile, 0, 0, 0);
	SafesockWriteFile(hFile, adwIndex, sizeof(adwIndex), &dwDone, 0);
	SafesockSetFilePointer(hFile, dwEnd, 0, 0);
	dwEnd = 0;
	SafesockWriteFile(hFile, &dwEnd, sizeof(dwEnd), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwLayer, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwMapStyle, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwObjectSeed, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwFloorSize, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwWallsSize, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwUnitsSize, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwExtraSize, sizeof(DWORD), &dwDone, 0);
	if (ptSave->dwFloorSize != 0)
		SafesockWriteFile(hFile, ptSave->apwCells[0], ptSave->dwFloorSize, &dwDone, 0);
	if (ptSave->dwWallsSize != 0)
		SafesockWriteFile(hFile, ptSave->apwCells[1], ptSave->dwWallsSize, &dwDone, 0);
	if (ptSave->dwUnitsSize != 0)
		SafesockWriteFile(hFile, ptSave->apwCells[2], ptSave->dwUnitsSize, &dwDone, 0);
	if (ptSave->dwExtraSize != 0)
		SafesockWriteFile(hFile, ptSave->apwCells[3], ptSave->dwExtraSize, &dwDone, 0);
	SafesockCloseHandle(hFile);
}

static HANDLE __fastcall UIAutomapOpenSlotFile(void)
{
	DWORD dwDone;
	char szDirectory[MAX_PATH] = "";
	char szPath[MAX_PATH] = "";
	char szRealmDirectory[MAX_PATH] = "";
	HANDLE hFile;
	int nSlot;
	BOOL fNew;
	BOOL fWrite;

	SafesockGetSavePath(szDirectory, MAX_PATH);
	hFile = INVALID_HANDLE_VALUE;
	if (gszRealm[0] != 0)
	{
		SStrPrintf(szRealmDirectory, MAX_PATH, "%s%s\\", szDirectory, gszRealm);
		SafesockCreateDirectories(szRealmDirectory);
		SStrPrintf(szPath, MAX_PATH, "%s%s.map", szRealmDirectory, gszPlrName);
		hFile = SafesockCreateFile(szPath, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
		if (hFile != INVALID_HANDLE_VALUE)
			SStrCopy(szDirectory, szRealmDirectory, MAX_PATH);
	}
	if (hFile == INVALID_HANDLE_VALUE)
	{
		sprintf(szPath, "%s%s.map", szDirectory, gszPlrName);
		hFile = SafesockCreateFile(szPath, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
		if (hFile == INVALID_HANDLE_VALUE)
			return INVALID_HANDLE_VALUE;
	}
	AUTOMAPHEAD tHead = { 0 };
	dwDone = 0;
	SafesockReadFile(hFile, &tHead, sizeof(tHead), &dwDone, 0);
	fNew = TRUE;
	if (dwDone == sizeof(tHead))
		fNew = tHead.dwVersion != 12;
	fWrite = FALSE;
	if (fNew != FALSE)
	{
		tHead.dwVersion = 12;
		tHead.nNextSlot = 1;
		tHead.adwSlotSeeds[0] = sgptGameSeeds->dwSeed;
		for (nSlot = 0; nSlot < 4; nSlot++)
		{
			sprintf(szPath, "%s%s.ma%d", szDirectory, gszPlrName, nSlot);
			SafesockDeleteFile(szPath);
		}
		nSlot = 0;
		fWrite = TRUE;
	}
	else
	{
		for (nSlot = 0; nSlot < 4; nSlot++)
		{
			if (tHead.adwSlotSeeds[nSlot] == sgptGameSeeds->dwSeed)
				break;
		}
		if (nSlot == 4)
		{
			nSlot = tHead.nNextSlot;
			tHead.nNextSlot = (nSlot + 1) % 4;
			tHead.adwSlotSeeds[nSlot] = sgptGameSeeds->dwSeed;
			sprintf(szPath, "%s%s.ma%d", szDirectory, gszPlrName, nSlot);
			SafesockDeleteFile(szPath);
			fWrite = TRUE;
		}
	}
	if (fWrite != FALSE)
	{
		SafesockSetFilePointer(hFile, 0, 0, 0);
		SafesockWriteFile(hFile, &tHead, sizeof(tHead), &dwDone, 0);
	}
	SafesockCloseHandle(hFile);
	sprintf(szPath, "%s%s.ma%d", szDirectory, gszPlrName, nSlot);
	return SafesockCreateFile(szPath, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
}

static inline void __fastcall UIAutomapCalcTreeSaveSize(AUTOMAPCELL *ptCell, DWORD *pdwSize)
{
	if (ptCell == NULL)
		return;
	UIAutomapCalcTreeSaveSize(ptCell->ptLess, pdwSize);
	if (ptCell->dwFromFile == 0)
		*pdwSize += 6;
	UIAutomapCalcTreeSaveSize(ptCell->ptMore, pdwSize);
}

static inline void __fastcall UIAutomapWriteTreeCells(AUTOMAPCELL *ptCell)
{
	if (ptCell == NULL)
		return;
	UIAutomapWriteTreeCells(ptCell->ptLess);
	if (ptCell->dwFromFile == 0)
	{
		*sgpwSaveCursor = (WORD)ptCell->sCelNum;
		sgpwSaveCursor++;
		*sgpwSaveCursor = (WORD)ptCell->sPixelX;
		sgpwSaveCursor++;
		*sgpwSaveCursor = (WORD)ptCell->sPixelY;
		sgpwSaveCursor++;
	}
	UIAutomapWriteTreeCells(ptCell->ptMore);
}

static inline void UIAutomapLoadCell(short sCelNum, short sPixelX, short sPixelY, AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptCell;

	ptCell = UIAutomapAllocCell();
	ptCell->sCelNum = sCelNum;
	ptCell->sPixelX = sPixelX;
	ptCell->dwFromFile = 1;
	ptCell->sPixelY = sPixelY;
	UIAutomapAddCell(ptCell, ppRoot);
}

static inline void UIAutomapCutChain(void *hFile, DWORD dwPos, DWORD *adwIndex)
{
	DWORD dwWritten;

	dwWritten = 0;
	if (dwPos != 0)
	{
		SafesockSetFilePointer(hFile, dwPos, 0, 0);
		dwPos = 0;
		SafesockWriteFile(hFile, &dwPos, sizeof(DWORD), &dwWritten, 0);
	}
	else
	{
		adwIndex[sgptAutomapLevelShown->dwLayer] = 0;
		SafesockSetFilePointer(hFile, 0, 0, 0);
		SafesockWriteFile(hFile, adwIndex, 100 * sizeof(DWORD), &dwWritten, 0);
	}
}

static void __fastcall UIAutomapLoadLevel(void)
{
	DWORD dwBytes;
	DWORD dwNext;
	DWORD dwPos;
	HANDLE hFile;
	short *pwBuf;
	DWORD dwWords;
	DWORD i;

	if (sgptAutomapLevelShown == NULL)
		return;
	hFile = UIAutomapOpenSlotFile();
	if (hFile == INVALID_HANDLE_VALUE)
		return;
	DWORD adwIndex[100] = { 0 };

	dwBytes = 0;
	SafesockReadFile(hFile, adwIndex, sizeof(adwIndex), &dwBytes, 0);
	if (dwBytes == sizeof(adwIndex))
	{
		dwPos = 0;
		dwNext = adwIndex[sgptAutomapLevelShown->dwLayer];
		while (dwNext != 0)
		{
			AUTOMAPSAVE tAutoData = { 0 };

			SafesockSetFilePointer(hFile, dwNext, 0, 0);
			SafesockReadFile(hFile, &dwNext, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwLayer, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwMapStyle, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwObjectSeed, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwFloorSize, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwWallsSize, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwUnitsSize, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwExtraSize, sizeof(DWORD), &dwBytes, 0);
			if (tAutoData.dwLayer != sgptAutomapLevelShown->dwLayer)
			{
				UIAutomapCutChain(hFile, dwPos, adwIndex);
				break;
			}
			if (tAutoData.dwFloorSize != 0)
			{
#line 1397
				pwBuf = (short *)D2ALLOC2(tAutoData.dwFloorSize);
				dwWords = tAutoData.dwFloorSize >> 1;
				SafesockReadFile(hFile, pwBuf, tAutoData.dwFloorSize, &dwBytes, 0);
#line 1402
				D2ASSERT(dwBytes == tAutoData.dwFloorSize);
				for (i = 0; i < dwWords; i += 3)
				{
					if (pwBuf[i] >= (int)sgadwNumMapFrames[0])
					{
						UIAutomapCutChain(hFile, dwPos, adwIndex);
						break;
					}
					UIAutomapLoadCell(pwBuf[i], pwBuf[i + 1], pwBuf[i + 2], &sgptAutomapLevelShown->ptFloorCells);
				}
#line 1414
				D2FREE2(pwBuf);
			}
			if (tAutoData.dwWallsSize != 0)
			{
				pwBuf = (short *)D2ALLOC2(tAutoData.dwWallsSize);
				dwWords = tAutoData.dwWallsSize >> 1;
				SafesockReadFile(hFile, pwBuf, tAutoData.dwWallsSize, &dwBytes, 0);
#line 1423
				D2ASSERT(dwBytes == tAutoData.dwWallsSize);
				for (i = 0; i < dwWords; i += 3)
				{
					if (pwBuf[i] >= (int)sgadwNumMapFrames[0])
					{
						UIAutomapCutChain(hFile, dwPos, adwIndex);
						break;
					}
					UIAutomapLoadCell(pwBuf[i], pwBuf[i + 1], pwBuf[i + 2], &sgptAutomapLevelShown->ptWallCells);
				}
#line 1435
				D2FREE2(pwBuf);
			}
			if (tAutoData.dwUnitsSize != 0)
			{
				if (tAutoData.dwObjectSeed == sgptGameSeeds->dwObjectSeed)
				{
#line 1442
					pwBuf = (short *)D2ALLOC2(tAutoData.dwUnitsSize);
					dwWords = tAutoData.dwUnitsSize >> 1;
					SafesockReadFile(hFile, pwBuf, tAutoData.dwUnitsSize, &dwBytes, 0);
#line 1447
					D2ASSERT(dwBytes == tAutoData.dwUnitsSize);
					for (i = 0; i < dwWords; i += 3)
					{
						if (pwBuf[i] >= (int)sgadwNumMapFrames[0])
						{
							UIAutomapCutChain(hFile, dwPos, adwIndex);
							break;
						}
						UIAutomapLoadCell(pwBuf[i], pwBuf[i + 1], pwBuf[i + 2], &sgptAutomapLevelShown->ptUnitCells);
					}
#line 1459
					D2FREE2(pwBuf);
				}
				else
					SafesockSetFilePointer(hFile, tAutoData.dwUnitsSize, 0, 1);
			}
			if (tAutoData.dwExtraSize != 0)
			{
#line 1469
				pwBuf = (short *)D2ALLOC2(tAutoData.dwExtraSize);
				dwWords = tAutoData.dwExtraSize >> 1;
				SafesockReadFile(hFile, pwBuf, tAutoData.dwExtraSize, &dwBytes, 0);
#line 1474
				D2ASSERT(dwBytes == tAutoData.dwExtraSize);
				for (i = 0; i < dwWords; i += 3)
				{
					if (pwBuf[i] >= (int)sgadwNumMapFrames[tAutoData.dwMapStyle])
					{
						UIAutomapCutChain(hFile, dwPos, adwIndex);
						break;
					}
					UIAutomapLoadCell(pwBuf[i], pwBuf[i + 1], pwBuf[i + 2], &sgptAutomapLevelShown->ptExtraCells);
				}
#line 1486
				D2FREE2(pwBuf);
			}
			dwPos = dwNext;
		}
	}
	SafesockCloseHandle(hFile);
}

static inline AUTOMAPCELL *UIAutomapBalanceLessHigh(AUTOMAPCELL *ptRoot)
{
	AUTOMAPCELL *ptLess;
	AUTOMAPCELL *ptPivot;

	ptLess = ptRoot->ptLess;
#line 601
	D2ASSERT(ptLess->sBalence == BALANCE_LHIGH || ptLess->sBalence == BALANCE_MHIGH);
	if (ptLess->sBalence == BALANCE_LHIGH)
	{
		ptRoot->sBalence = 0;
		ptLess->sBalence = 0;
		UIAutomapRotateTreeMore(&ptRoot);
	}
	else
	{
		ptPivot = ptLess->ptMore;
		switch (ptPivot->sBalence)
		{
		case BALANCE_LHIGH:
			ptRoot->sBalence = BALANCE_MHIGH;
			ptLess->sBalence = 0;
			break;
		case 0:
			ptRoot->sBalence = 0;
			ptLess->sBalence = 0;
			break;
		case BALANCE_MHIGH:
			ptRoot->sBalence = 0;
			ptLess->sBalence = BALANCE_LHIGH;
			break;
		}
		ptPivot->sBalence = 0;
		UIAutomapRotateTreeLess(&ptRoot->ptLess);
		UIAutomapRotateTreeMore(&ptRoot);
	}
	return ptRoot;
}

static inline AUTOMAPCELL *UIAutomapBalanceMoreHigh(AUTOMAPCELL *ptRoot)
{
	AUTOMAPCELL *ptMore;
	AUTOMAPCELL *ptPivot;

	ptMore = ptRoot->ptMore;
#line 660
	D2ASSERT(ptMore->sBalence == BALANCE_LHIGH || ptMore->sBalence == BALANCE_MHIGH);
	if (ptMore->sBalence == BALANCE_MHIGH)
	{
		ptRoot->sBalence = 0;
		ptMore->sBalence = 0;
		UIAutomapRotateTreeLess(&ptRoot);
	}
	else
	{
		ptPivot = ptMore->ptLess;
		switch (ptPivot->sBalence)
		{
		case BALANCE_LHIGH:
			ptRoot->sBalence = 0;
			ptMore->sBalence = BALANCE_MHIGH;
			break;
		case 0:
			ptRoot->sBalence = 0;
			ptMore->sBalence = 0;
			break;
		case BALANCE_MHIGH:
			ptRoot->sBalence = BALANCE_LHIGH;
			ptMore->sBalence = 0;
			break;
		}
		ptPivot->sBalence = 0;
		UIAutomapRotateTreeMore(&ptRoot->ptMore);
		UIAutomapRotateTreeLess(&ptRoot);
	}
	return ptRoot;
}

static inline void UIAutomapInitLeaf(AUTOMAPCELL *ptCell)
{
	ptCell->ptLess = NULL;
	ptCell->ptMore = NULL;
	ptCell->sBalence = 0;
}

static int __fastcall UIAutomapAddCell(AUTOMAPCELL *ptNew, AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptRoot;
	int nCmp;
	int nGroup;
	int nGrew;

	ptRoot = *ppRoot;
	if (ptRoot != NULL)
	{
		nCmp = ptNew->sPixelY - ptRoot->sPixelY;
		if (nCmp == 0)
			nCmp = ptNew->sPixelX - ptRoot->sPixelX;
		if (nCmp == 0)
		{
			nGroup = sganCelGroups[ptNew->sCelNum];
			if (nGroup != -1 && nGroup != sganCelGroups[ptRoot->sCelNum])
				nCmp = ptNew->sCelNum - ptRoot->sCelNum;
		}
		if (nCmp < 0)
		{
			nGrew = UIAutomapAddCell(ptNew, &ptRoot->ptLess);
			if (nGrew != 0)
			{
				switch (ptRoot->sBalence)
				{
				case BALANCE_LHIGH:
					ptRoot = UIAutomapBalanceLessHigh(ptRoot);
					nGrew = 0;
					break;
				case 0:
					ptRoot->sBalence = BALANCE_LHIGH;
					break;
				case BALANCE_MHIGH:
					ptRoot->sBalence = 0;
					nGrew = 0;
					break;
				}
			}
		}
		else if (nCmp > 0)
		{
			nGrew = UIAutomapAddCell(ptNew, &ptRoot->ptMore);
			if (nGrew != 0)
			{
				switch (ptRoot->sBalence)
				{
				case BALANCE_LHIGH:
					ptRoot->sBalence = 0;
					nGrew = 0;
					break;
				case 0:
					ptRoot->sBalence = BALANCE_MHIGH;
					break;
				case BALANCE_MHIGH:
					ptRoot = UIAutomapBalanceMoreHigh(ptRoot);
					nGrew = 0;
					break;
				}
			}
		}
		else
			nGrew = 0;
	}
	else
	{
		ptRoot = ptNew;
		UIAutomapInitLeaf(ptNew);
		nGrew = 1;
	}
	*ppRoot = ptRoot;
	return nGrew;
}

static inline void __fastcall UIAutomapRotateTreeLess(AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptRoot;
	AUTOMAPCELL *ptMore;

	ptRoot = *ppRoot;
#line 563
	D2ASSERT(ptRoot != NULL);
	D2ASSERT(ptRoot->ptMore != NULL);
	ptMore = ptRoot->ptMore;
	ptRoot->ptMore = ptMore->ptLess;
	ptMore->ptLess = ptRoot;
	*ppRoot = ptMore;
}

static inline void __fastcall UIAutomapRotateTreeMore(AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptRoot;
	AUTOMAPCELL *ptLess;

	ptRoot = *ppRoot;
#line 580
	D2ASSERT(ptRoot != NULL);
	D2ASSERT(ptRoot->ptLess != NULL);
	ptLess = ptRoot->ptLess;
	ptRoot->ptLess = ptLess->ptMore;
	ptLess->ptMore = ptRoot;
	*ppRoot = ptLess;
}

static __inline DWORD UnitIsOnAutomap(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	return (ptUnit->dwFlags0 >> 28) & 1;
}

static __inline DWORD UnitIsAutomapDone(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	return (ptUnit->dwFlags0 >> 29) & 1;
}

static __inline void UIAutomapAddRoomUnits(GAMEROOM *hRoom, AUTOMAPCELL **ppRoot)
{
	UNIT *ptUnit;
	OBJECTSTXT *ptStats;
	PTMONSTATS2TXT ptMonStats2;
	DWORD fShown;
	DWORD dwType;
	BYTE bAct;
	int nClass;

	for (ptUnit = hRoom->ptUnitFirst; ptUnit != NULL; ptUnit = ptUnit->ptRoomNext)
	{
		fShown = UnitIsOnAutomap(ptUnit);
		dwType = UnitGetType(ptUnit);
		if (sgfAutomapRevealAll == FALSE)
		{
			if (fShown == FALSE)
				continue;
			if (UnitIsAutomapDone(ptUnit) != 0)
				continue;
		}
		if (ptUnit != NULL)
			ptUnit->dwFlags0 |= 536870912;
		switch (dwType)
		{
		case UNIT_OBJECT:
			nClass = UnitGetClass(ptUnit);
			ptStats = (OBJECTSTXT *)ObjTblsGetObject(nClass);
			if (ptStats->AutoMap == 0)
				break;
			switch (nClass)
			{
			case 267:
				bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
				if (bAct == 2 || bAct == 3)
					UIAutomapAddObject(ptUnit, ptStats->AutoMap, ppRoot);
				break;
			case 366:
				if (UnitGetMode(ptUnit) == 2)
					UIAutomapAddObject(ptUnit, ptStats->AutoMap, ppRoot);
				break;
			case 402:
				if (DungeonRoomGetLevelId(hRoom) == 74)
					UIAutomapAddObject(ptUnit, ptStats->AutoMap, ppRoot);
				break;
			default:
				UIAutomapAddObject(ptUnit, ptStats->AutoMap, ppRoot);
				break;
			}
			break;
		case UNIT_MONSTER:
			if (ptUnit == NULL)
				break;
			ptMonStats2 = MonStatsGetMonStats2(ptUnit->dwClassId);
			if (ptMonStats2 != NULL && ptMonStats2->automapCel != 0)
				UIAutomapAddObject(ptUnit, ptMonStats2->automapCel, ppRoot);
			break;
		}
	}
}

static void __fastcall UIAutomapAddRoom(GAMEROOM *hRoom, BOOL fAll, AUTOMAPLEVEL *ptLevel)
{
	DWORD dwCount;
	ROOM *ptDrlgRoom;
	DRLGTILE *ptTile;
	DWORD i;

	dwCount = 0;
	ptDrlgRoom = (ROOM *)DungeonRoomGetDrlgRoom(hRoom);
	ptTile = (DRLGTILE *)DungeonRoomGetSecondTileArray(hRoom, &dwCount);
	for (i = 0; i < dwCount; i++)
	{
		if (!(ptTile[i].dwFlags & 8) && ((ptTile[i].dwFlags & 131072) || sgfAutomapRevealAll != FALSE || fAll != FALSE))
			UIAutomapAddTile(&ptTile[i], ptDrlgRoom, &ptLevel->ptFloorCells);
	}
	ptTile = (DRLGTILE *)DungeonRoomGetFirstTileArray(hRoom, &dwCount);
	for (i = 0; i < dwCount; i++)
	{
		if (!(ptTile[i].dwFlags & 8) && ((ptTile[i].dwFlags & 131072) || sgfAutomapRevealAll != FALSE || fAll != FALSE))
			UIAutomapAddTile(&ptTile[i], ptDrlgRoom, &ptLevel->ptWallCells);
	}
	UIAutomapAddRoomUnits(hRoom, &ptLevel->ptUnitCells);
}

static void __fastcall UIAutomapAddTile(DRLGTILE *ptTile, ROOM *ptDrlgRoom, AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptCell;
	int nPixelX;
	int nPixelY;
	int nCelNum;
	DWORD dwLevelType;
	DWORD dwTile;
	DWORD dwStyle;

	if (ptTile->dwFlags & 262144)
		return;
	ptTile->dwFlags |= 262144;
	dwLevelType = DrlgGetLevelType(ptDrlgRoom->ptLevel->nLevelId);
	dwTile = D2CMPTileGetBaseTile((D2TILE *)ptTile->pTile);
	dwStyle = D2CMPTileGetStyle((D2TILE *)ptTile->pTile);
	nCelNum = LvlTblsGetAutomapCel(dwLevelType, dwTile, dwStyle, D2CMPTileGetSequence((D2TILE *)ptTile->pTile));
	if (nCelNum == -1)
		return;
	ptCell = UIAutomapAllocCell();
	nPixelX = ptTile->nX + ptDrlgRoom->tCoords.nTileX;
	nPixelY = ptTile->nY + ptDrlgRoom->tCoords.nTileY;
	DungeonCalcTileToScreen(&nPixelX, &nPixelY);
	nPixelX /= 10;
	nPixelY /= 10;
#line 913
	D2ASSERT(nPixelX >= SHRT_MIN && nPixelX <= SHRT_MAX);
	D2ASSERT(nPixelY >= SHRT_MIN && nPixelY <= SHRT_MAX);
	D2ASSERT(nCelNum >= SHRT_MIN && nCelNum <= SHRT_MAX);
	if (ptTile->nOrientation >= 16)
		nPixelY += 24;
	ptCell->sCelNum = (short)nCelNum;
	ptCell->sPixelX = (short)nPixelX;
	ptCell->sPixelY = (short)nPixelY;
	UIAutomapAddCell(ptCell, ppRoot);
}

static void __fastcall UIAutomapAddObject(UNIT *ptUnit, int nCelNum, AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptCell;
	int nPixelX;
	int nPixelY;

	ptCell = UIAutomapAllocCell();
	nPixelX = (int)UnitGetScreenX(ptUnit) / 10 + 1;
	nPixelY = (int)UnitGetScreenY(ptUnit) / 10 - 3;
#line 965
	D2ASSERT(nPixelX >= SHRT_MIN && nPixelX <= SHRT_MAX);
	D2ASSERT(nPixelY >= SHRT_MIN && nPixelY <= SHRT_MAX);
	D2ASSERT(nCelNum >= SHRT_MIN && nCelNum <= SHRT_MAX);
	ptCell->sCelNum = (short)nCelNum;
	ptCell->sPixelX = (short)nPixelX;
	ptCell->sPixelY = (short)nPixelY;
	UIAutomapAddCell(ptCell, ppRoot);
}

void __fastcall UIAutomapSetSkipFrames(void)
{
	sgnAutomapWaitFrames = 2;
}

void __stdcall UIAutomapOnRoomBuilt(GAMEROOM *hRoom)
{
	AUTOMAPLEVEL *ptLevel;
	DWORD dwShown;

	if (sgptAutomapLevelShown != NULL)
		dwShown = sgptAutomapLevelShown->dwLayer;
	else
		dwShown = -1;
	ptLevel = UIAutomapLevelShow((LvlTblsGetLevelDef(DungeonRoomGetLevelId(hRoom)))->Layer);
	UIAutomapAddRoom(hRoom, TRUE, ptLevel);
	if (dwShown != -1)
		UIAutomapLevelShow(dwShown);
}

void __stdcall AutoMapAddTown(int nLevel, int nFile, int nX, int nY)
{
	AUTOMAPLEVEL *ptLevel;
	AUTOMAPCELL *ptCell;
	const int *pnSkip;
	const int *pn;
	DWORD dwShown;
	BOOL fSkip;
	int nCols;
	int nRows;
	int nStepX;
	int nStepY;
	int nOffX;
	int nOffY;
	int nCelNum;
	int nPixelX;
	int nPixelY;
	int nLeft;
	int nRow;
	int nCol;

	if (sgptAutomapLevelShown != NULL)
		dwShown = sgptAutomapLevelShown->dwLayer;
	else
		dwShown = -1;
	ptLevel = UIAutomapLevelShow((LvlTblsGetLevelDef(nLevel))->Layer);
	if (nLevel != 40)
	{
		if (nLevel != 103)
		{
#line 1873
			D2ASSERTMSG(nLevel == 109, "AutoMapAddTown() - Why are you calling this function here???");
			pnSkip = NULL;
			ptLevel->dwMapStyle = 3;
			switch (sgnAutomapMode)
			{
			case 1:
				nCols = 3;
				nRows = 2;
				nOffX = -20;
				nOffY = -155;
				nStepX = 180;
				nStepY = 170;
				break;
			default:
				nCols = 3;
				nRows = 2;
				nOffX = -20;
				nOffY = -155;
				nStepX = 180;
				nStepY = 170;
				break;
			}
			nCelNum = 0;
		}
		else
		{
			pnSkip = NULL;
			ptLevel->dwMapStyle = 2;
			switch (sgnAutomapMode)
			{
			case 1:
				nCols = 2;
				nRows = 2;
				nOffX = -3;
				nOffY = -50;
				nStepX = 136;
				nStepY = 90;
				break;
			default:
				nCols = 2;
				nRows = 2;
				nOffX = -3;
				nOffY = -50;
				nStepX = 136;
				nStepY = 90;
				break;
			}
			nCelNum = 0;
		}
	}
	else
	{
		ptLevel->dwMapStyle = 1;
		pnSkip = sganTownSkippedCels;
		switch (sgnAutomapMode)
		{
		case 1:
			nCols = 5;
			nRows = 4;
			nOffX = 53;
			nOffY = -81;
			nStepX = 160;
			nStepY = 100;
			break;
		default:
			nCols = 5;
			nRows = 4;
			nOffX = 53;
			nOffY = -81;
			nStepX = 160;
			nStepY = 100;
			break;
		}
		nCelNum = nFile == 1 ? 0 : 20;
	}
	DungeonCalcTileToScreen(&nX, &nY);
	nX /= 10;
	nY /= 10;
	nLeft = nStepX * nCols / 2 + nOffX;
	nPixelY = nY - nStepY * nRows / 2 - nOffY;
	for (nRow = 0; nRow < nRows; nRow++)
	{
		nPixelX = nX - nLeft;
		for (nCol = 0; nCol < nCols; nCol++)
		{
			fSkip = FALSE;
			if (pnSkip != NULL)
			{
				pn = pnSkip; while (1)
				{ if (*pn == -1) break;
					if (*pn == nCelNum)
					{
						fSkip = TRUE;
						break;
					}
				pn++; }
			}
			if (fSkip == FALSE)
			{
#line 1911
				D2ASSERT(nPixelX >= SHRT_MIN && nPixelX <= SHRT_MAX);
				D2ASSERT(nPixelY >= SHRT_MIN && nPixelY <= SHRT_MAX);
				D2ASSERT(nCelNum >= SHRT_MIN && nCelNum <= SHRT_MAX);
				ptCell = UIAutomapAllocCell();
				ptCell->dwFromFile = 0;
				ptCell->sCelNum = (short)nCelNum;
				ptCell->sPixelX = (short)nPixelX;
				ptCell->sPixelY = (short)nPixelY;
				UIAutomapAddCell(ptCell, &ptLevel->ptExtraCells);
			}
			nCelNum++;
			nPixelX += nStepX;
		}
		nPixelY += nStepY;
	}
	if (dwShown != -1)
		UIAutomapLevelShow(dwShown);
}

struct D2CLIPRECT
{
	int nLeft;
	int nRight;
	int nTop;
	int nBottom;
};

void __fastcall UIAutomapDraw(void)
{
	AUTOMAPDRAW tDraw;
	DWORD dwGameType;
	DWORD dwFont;
	int nShift;
	int nCenterX;
	int nCenterY;

	if (ghAct == NULL || UnitGetPlayer() == NULL || UnitGetPathRoom(UnitGetPlayer()) == NULL)
		return;
	UIAutomapCalcRect();
	if (sgptAutomapLevelShown != NULL)
	{
		nShift = 0;
		switch (ScrollGetSplit())
		{
		case 1:
			if (sgnAutomapMode != 1)
				nShift = -(gnScreenWidth / 4);
			if (sgfAutomapLeft == FALSE)
			{
				sgfAutomapLeftA = sgfAutomapLeft;
				sgfAutomapLeft = TRUE;
			}
			break;
		case 2:
			if (sgnAutomapMode != 1)
				nShift = gnScreenWidth / 4;
			if (sgfAutomapLeft != FALSE)
			{
				sgfAutomapLeftA = sgfAutomapLeft;
				sgfAutomapLeft = FALSE;
			}
			break;
		default:
			if (sgfAutomapLeft != sgfAutomapLeftA)
				sgfAutomapLeft = sgfAutomapLeftA;
			if (sgfAutomapLeft != sgfAutomapLeftB)
				sgfAutomapLeft = sgfAutomapLeftB;
			break;
		}
		nCenterX = ScrollGetX() / sgnAutomapScale - gnViewWidth / 2 - nShift;
		nCenterY = ScrollGetY() / sgnAutomapScale - gnVisibleHeight / 2;
		sgnAutomapCenterX = nCenterX;
		sgnAutomapCenterY = nCenterY;
		sgnAutomapDrawX = nCenterX + sgnAutomapOffsetX + 40;
		sgnAutomapDrawY = nCenterY + sgnAutomapOffsetY + 15;
		switch (sgnAutomapMode)
		{
		case 1:
			tDraw.hCelFile = sgahAutomapMaps[0];
			tDraw.nLeft = sgnAutomapLeftX - 8;
			tDraw.nTop = sgnAutomapTop - 16;
			tDraw.nRight = gnViewWidth / 3 + sgnAutomapLeftX + 8;
			tDraw.nBottom = gnVisibleHeight / 3 + sgnAutomapTop + 16;
			tDraw.nFadeOffsetX = 4;
			tDraw.nFadeOffsetY = 8;
			sgnAutomapScale = 20;
			break;
		default:
			tDraw.hCelFile = sgahAutomapMaps[0];
			tDraw.nLeft = -16;
			tDraw.nTop = -32;
			tDraw.nRight = gnViewWidth + 16;
			tDraw.nBottom = gnVisibleHeight + 32;
			tDraw.nFadeOffsetX = 8;
			tDraw.nFadeOffsetY = 16;
			sgnAutomapScale = 10;
			break;
		}
		UIAutomapDrawTree(sgptAutomapLevelShown->ptFloorCells, &tDraw);
		UIAutomapDrawTree(sgptAutomapLevelShown->ptWallCells, &tDraw);
		UIAutomapDrawTree(sgptAutomapLevelShown->ptUnitCells, &tDraw);
		switch (sgnAutomapMode)
		{
		case 1:
			switch (sgptAutomapLevelShown->dwMapStyle)
			{
			case 1:
				tDraw.hCelFile = sgahAutomapMaps[1];
				tDraw.nLeft = sgnAutomapLeftX - 160;
				tDraw.nTop = sgnAutomapTop - 100;
				tDraw.nRight = gnViewWidth / 3 + sgnAutomapLeftX + 160;
				tDraw.nBottom = gnVisibleHeight / 3 + sgnAutomapTop + 100;
				tDraw.nFadeOffsetX = 80;
				tDraw.nFadeOffsetY = 50;
				break;
			case 2:
				tDraw.hCelFile = sgahAutomapMaps[2];
				tDraw.nLeft = sgnAutomapLeftX - 136;
				tDraw.nTop = sgnAutomapTop - 90;
				tDraw.nRight = gnViewWidth / 3 + sgnAutomapLeftX + 136;
				tDraw.nBottom = gnVisibleHeight / 3 + sgnAutomapTop + 90;
				tDraw.nFadeOffsetX = 68;
				tDraw.nFadeOffsetY = 45;
				break;
			case 3:
				tDraw.hCelFile = sgahAutomapMaps[3];
				tDraw.nLeft = sgnAutomapLeftX - 180;
				tDraw.nTop = sgnAutomapTop - 170;
				tDraw.nRight = gnViewWidth / 3 + sgnAutomapLeftX + 180;
				tDraw.nBottom = gnVisibleHeight / 3 + sgnAutomapTop + 170;
				tDraw.nFadeOffsetX = 90;
				tDraw.nFadeOffsetY = 85;
				break;
			default:
				tDraw.hCelFile = sgahAutomapMaps[0];
				tDraw.nLeft = sgnAutomapLeftX - 8;
				tDraw.nTop = sgnAutomapTop - 16;
				tDraw.nRight = gnViewWidth / 3 + sgnAutomapLeftX + 8;
				tDraw.nBottom = gnVisibleHeight / 3 + sgnAutomapTop + 16;
				tDraw.nFadeOffsetX = 4;
				tDraw.nFadeOffsetY = 8;
				break;
			}
			sgnAutomapScale = 20;
			break;
		default:
			switch (sgptAutomapLevelShown->dwMapStyle)
			{
			case 1:
				tDraw.hCelFile = sgahAutomapMaps[1];
				tDraw.nLeft = -160;
				tDraw.nTop = -100;
				tDraw.nRight = gnViewWidth + 160;
				tDraw.nBottom = gnVisibleHeight + 100;
				tDraw.nFadeOffsetX = 80;
				tDraw.nFadeOffsetY = 50;
				break;
			case 2:
				tDraw.hCelFile = sgahAutomapMaps[2];
				tDraw.nLeft = -136;
				tDraw.nTop = -90;
				tDraw.nRight = gnViewWidth + 136;
				tDraw.nBottom = gnVisibleHeight + 90;
				tDraw.nFadeOffsetX = 68;
				tDraw.nFadeOffsetY = 45;
				break;
			case 3:
				tDraw.hCelFile = sgahAutomapMaps[3];
				tDraw.nLeft = -180;
				tDraw.nTop = -170;
				tDraw.nRight = gnViewWidth + 180;
				tDraw.nBottom = gnVisibleHeight + 170;
				tDraw.nFadeOffsetX = 90;
				tDraw.nFadeOffsetY = 85;
				break;
			default:
				tDraw.hCelFile = sgahAutomapMaps[0];
				tDraw.nLeft = -16;
				tDraw.nTop = -32;
				tDraw.nRight = gnViewWidth + 16;
				tDraw.nBottom = gnVisibleHeight + 32;
				tDraw.nFadeOffsetX = 8;
				tDraw.nFadeOffsetY = 16;
				break;
			}
			sgnAutomapScale = 10;
			break;
		}
		UIAutomapDrawTree(sgptAutomapLevelShown->ptExtraCells, &tDraw);
	}
	UIAutomapDrawUnits();
	sgnAutomapTextY = 24;
	dwGameType = GameGetGameType();
	dwFont = D2WinFontSet(1);
	UIAutomapDrawGameName();
	UIAutomapDrawLevelName();
	UIAutomapDrawVersion();
	UIAutomapDrawDifficulty();
	if (dwGameType == 6 || dwGameType == 8)
		UIAutomapDrawLocalAddress();
	if (GameIsExpansion() != FALSE)
		UIAutomapDrawExpansion();
	D2WinFontSet(dwFont);
}

static void __fastcall UIAutomapDrawTree(AUTOMAPCELL *ptCell, AUTOMAPDRAW *ptDraw)
{
	D2CLIPRECT tClip;
	DWORD dwMode;
	int nShift;
	int nX;
	int nY;
	int nFadeX;
	int nFadeY;
	int nCenterY;
	int nT;
	int nDX;
	int nDY;
	int nDist;
	int i;

	while (ptCell != NULL)
	{
		nShift = 0;
		switch (ScrollGetSplit())
		{
		case 1:
			nShift = -(gnScreenWidth / 4);
			break;
		case 2:
			nShift = gnScreenWidth / 4;
			break;
		}
		nX = ptCell->sPixelX * 10 / sgnAutomapScale - sgnAutomapDrawX;
		nY = ptCell->sPixelY * 10 / sgnAutomapScale - sgnAutomapDrawY;
		if (nY >= ptDraw->nTop)
			UIAutomapDrawTree(ptCell->ptLess, ptDraw);
		if (nY >= ptDraw->nTop && nY <= ptDraw->nBottom && nX >= ptDraw->nLeft && nX <= ptDraw->nRight)
		{
		D2CELCONTEXT tContext;

		for (i = 0; i < (int)(sizeof(D2CELCONTEXT) / sizeof(DWORD)); i++)
			((DWORD *)&tContext)[i] = 0;
		dwMode = 5;
		tContext.dwFrame = (int)ptCell->sCelNum;
		tContext.hCelFile = ptDraw->hCelFile;
		tContext.dwDirection = 0;
		if (sgnAutomapMode == 1 && sgnAutomapFades == 1)
			sgnAutomapFades = sgnAutomapLastFades ? 0 : 2;
		switch (sgnAutomapFades)
		{
		case 1:
			if (ptDraw->hCelFile == sgahAutomapMaps[0] && sgnAutomapMode == 0)
			{
				nFadeX = ptDraw->nFadeOffsetX + nX;
				nFadeY = ptDraw->nFadeOffsetY + nY;
				nCenterY = gnVisibleHeight / 2 - 10;
				if (nFadeX >= gnViewWidth / 2 + nShift - 140 && nFadeX <= gnViewWidth / 2 + nShift + 140 && nFadeY >= gnVisibleHeight / 2 - 150 && nFadeY <= gnVisibleHeight / 2 + 130)
				{
					nT = gnViewWidth / 2 + nShift - nFadeX;
					nDX = ClientAbs(nT);
					nDY = nCenterY - nFadeY;
					if (nDY < 0)
						nDY = -nDY;
					if (nDX > nDY)
						nDist = (nDY + nDX * 2) / 2;
					else
						nDist = (nDX + nDY * 2) / 2;
					if (nDist < 150)
					{
						dwMode = 2;
						if (nDist < 100)
						{
							dwMode = 1;
							if (nDist < 50)
								dwMode = 0;
						}
					}
				}
			}
			break;
		case 2:
			dwMode = 1;
			break;
		case 3:
			switch (UnitGetPlayer()->bAct)
			{
			case 0:
			case 2:
				switch (sgnAutomapMode)
				{
				case 1:
					dwMode = 1;
					break;
				default:
					dwMode = 2;
					break;
				}
				break;
			}
			break;
		}
		switch (sgnAutomapMode)
		{
		case 1:
			if (sgfAutomapLeft != FALSE)
			{
				tClip.nLeft = 0;
				tClip.nTop = (PartyTestIconsShown() ? 96 : 0) - 21;
			}
			else
			{
				tClip.nLeft = gnScreenWidth - 281;
				tClip.nTop = 78 - 21;
			}
			tClip.nRight = tClip.nLeft + 279;
			tClip.nBottom = tClip.nTop + 225;
			break;
		default:
			tClip.nLeft = 0;
			tClip.nRight = gnScreenWidth - 1;
			tClip.nTop = 0;
			tClip.nBottom = gnScreenHeight - 1;
			break;
		}
		D2GfxScaleDrawSpriteClipped(&tContext, nX, nY, &tClip, dwMode);
		}
		if (nY > ptDraw->nBottom)
			break;
		ptCell = ptCell->ptMore;
	}
}

/* FIT: inline size: the two casts of the place; without them UIAutomapDrawUnits expands a call that 1.10 keeps */
static __inline void UIAutomapDrawLabel(const Unicode *pwszText, int nX, int nY, BYTE bColor)
{
	D2WinFontDrawText(pwszText, (DWORD)(nX - (int)(DWORD)D2WinFontGetTextWidth(pwszText) / 2), nY - 10, bColor, 0);
}

static __inline BOOL UIAutomapIsPartyMate(UNIT *ptUnit)
{
	WORD wParty;

	wParty = FriendlyGetUnitParty(UnitGetPlayer());
	return wParty != 65535 && wParty == FriendlyGetUnitParty(ptUnit);
}

static inline void UIAutomapDrawUnit(UNIT *ptUnit)
{
	const Unicode *pwszName;
	DWORD eType;
	UNIT *ptOwner;
	BYTE bColor;
	int nX;
	int nY;

	eType = UnitGetType(ptUnit);
	bColor = 0;
	if (eType == UNIT_PLAYER && UnitIsDead(ptUnit) != FALSE && StatsGetState(ptUnit, 7) == 0)
		return;
	if (UIAutomapGetUnitColor(ptUnit, &bColor) == FALSE)
		return;
	nX = UnitGetScreenX(ptUnit);
	nY = UnitGetScreenY(ptUnit);
	nX = nX / sgnAutomapScale - sgnAutomapDrawX + 8;
	nY = nY / sgnAutomapScale - sgnAutomapDrawY - 8;
	if (nX < sgtAutomapRect.left || nX > sgtAutomapRect.right || nY < sgtAutomapRect.top || nY > sgtAutomapRect.bottom)
		return;
	switch (eType)
	{
	case UNIT_OBJECT:
		if (sgfAutomapPartyNames != FALSE && ptUnit != NULL && ptUnit->dwClassId == 267)
		{
			DWORD dwFont = D2WinFontSet(6);
			pwszName = StrGetStringByIndex(3315);
			UIAutomapDrawLabel(pwszName, nX, nY, bColor);
			D2WinFontSet(dwFont);
			return;
		}
		UIAutomapDrawCross(nX, nY, bColor);
		return;
	case UNIT_MONSTER:
		UIAutomapDrawCross(nX, nY, bColor);
		if (sgfAutomapPartyNames == FALSE)
			return;
		if (MonStatsTestClassFlag(UnitGetClass(ptUnit), MONSTATS_FLAG_interact) != 0)
		{
			DWORD dwFont = D2WinFontSet(6);
			pwszName = UnitGetName(ptUnit);
			UIAutomapDrawLabel(pwszName, nX, nY, 4);
			D2WinFontSet(dwFont);
		}
		if (sgfAutomapPartyNames == FALSE || sgfAutomapParty == FALSE)
			return;
		{
			DWORD eShownType = UnitGetType(ptUnit);
			int nShownClass = UnitGetClass(ptUnit);
			int nShownMode = UnitGetMode(ptUnit);
#line 2581
			SkillsClearFlagIfMatched(ptUnit, &eShownType, &nShownClass, &nShownMode, D2_THIS_FILE, __LINE__);
			if (eShownType != UNIT_PLAYER)
				return;
			if (StatsUnitTestStateFlag(ptUnit, 37) == FALSE)
				return;
			ptOwner = UnitFindReferenced(ptUnit);
			if (ptOwner == NULL || UnitGetType(ptOwner) != UNIT_PLAYER)
				return;
			if (UIAutomapIsPartyMate(ptUnit) != FALSE)
				return;
			UIAutomapDrawName(UnitGetPlrInfo(ptOwner)->szName, nX, nY, 1);
		}
		return;
	case UNIT_PLAYER:
		if (sgfAutomapParty != FALSE || bColor != sgabAutomapColors[3])
			UIAutomapDrawCross(nX, nY, bColor);
		if (sgfAutomapPartyNames == FALSE || sgfAutomapParty == FALSE || ptUnit == UnitGetPlayer())
			return;
		if (bColor == sgabAutomapColors[3])
		{
			if (sgfAutomapParty != FALSE)
				UIAutomapDrawName(UnitGetPlrInfo(ptUnit)->szName, nX, nY, 2);
		}
		else
			UIAutomapDrawName(UnitGetPlrInfo(ptUnit)->szName, nX, nY, 1);
		return;
	}
}

static void __fastcall UIAutomapDrawUnits(void)
{
	ROSTERINFO *ptRoster;
	ROSTERINFO *ptOther;
	GAMEROOM **pptNear;
	UNIT *ptUnit;
	UNIT *ptPlayer;
	int nNear;
	int nRooms;
	WORD wParty;
	int i;

	ptRoster = RosterGetNext(NULL);
	ptPlayer = UnitGetPlayer();
	pptNear = NULL;
	nNear = 0;
	DungeonRoomGetNear(UnitGetPathRoom(ptPlayer), &pptNear, &nNear);
	nRooms = nNear;
	for (i = 0; i < nRooms; i++)
	{
		for (ptUnit = pptNear[i]->ptUnitFirst; ptUnit != NULL; ptUnit = ptUnit->ptRoomNext)
			UIAutomapDrawUnit(ptUnit);
	}
	wParty = RosterGetSharedParty(ptRoster);
	if (wParty != 65535 && sgfAutomapParty != FALSE)
	{
		for (ptOther = RosterGetNext(ptRoster); ptOther != NULL; ptOther = RosterGetNext(ptOther))
		{
			if (UnitGetFromId(RosterGetUnitId(ptOther), UNIT_PLAYER) == NULL && wParty == RosterGetSharedParty(ptOther))
				UIAutomapDrawRosterPlayer(ptOther);
		}
	}
}

static BOOL __fastcall UIAutomapGetUnitColor(UNIT *ptUnit, BYTE *pbColor)
{
	DWORD eShownType;
	int nShownClass;
	int nShownMode;
	WORD wParty;
	DWORD dwLevel;

	switch (UnitGetType(ptUnit))
	{
	case UNIT_PLAYER:
		if (UnitGetMode(ptUnit) == 17)
		{
			if (ptUnit->ptInventory == NULL || INVENTORYGetOwnerId(ptUnit->ptInventory) != ptUnit->dwId)
				break;
			*pbColor = sgabAutomapColors[2];
			return TRUE;
		}
		if (ptUnit == UnitGetPlayer())
		{
			*pbColor = sgabAutomapColors[0];
			return TRUE;
		}
		wParty = FriendlyGetUnitParty(UnitGetPlayer());
		if (wParty != 65535 && wParty == FriendlyGetUnitParty(ptUnit))
		{
			*pbColor = sgabAutomapColors[3];
			return TRUE;
		}
		*pbColor = sgabAutomapColors[1];
		return TRUE;
	case UNIT_MONSTER:
		if (UnitGetMode(ptUnit) == 12)
			break;
		if (UnitIsClientMade(ptUnit) != 0)
			return FALSE;
		if (MonStatsTestClassFlag(UnitGetClass(ptUnit), MONSTATS_FLAG_interact) != 0)
		{
			if (UnitGetClass(ptUnit) == 537 || UnitGetClass(ptUnit) == 538 || UnitGetClass(ptUnit) == 539)
				return FALSE;
			*pbColor = sgabAutomapColors[6];
			return TRUE;
		}
		eShownType = UnitGetType(ptUnit);
		nShownClass = UnitGetClass(ptUnit);
		nShownMode = UnitGetMode(ptUnit);
#line 2349
		SkillsClearFlagIfMatched(ptUnit, &eShownType, &nShownClass, &nShownMode, D2_THIS_FILE, __LINE__);
		if (eShownType == UNIT_PLAYER && StatsUnitTestStateFlag(ptUnit, 37) != FALSE && UnitFindReferenced(ptUnit) != NULL)
		{
			wParty = FriendlyGetUnitParty(UnitGetPlayer());
			if (wParty != 65535 && wParty == FriendlyGetUnitParty(ptUnit))
			{
				*pbColor = sgabAutomapColors[4];
				return TRUE;
			}
			*pbColor = sgabAutomapColors[1];
			return TRUE;
		}
		switch (RosterPetsGetOwnerRelation(UnitGetId(ptUnit)))
		{
		case 0:
		case 3:
			return FALSE;
		case 1:
			if (UnitHasLifeBarOnly(ptUnit) != 0)
			{
				*pbColor = sgabAutomapColors[4];
				return TRUE;
			}
			*pbColor = sgabAutomapColors[4];
			return TRUE;
		case 2:
			if (sgfAutomapParty == FALSE)
				return FALSE;
			*pbColor = sgabAutomapColors[5];
			return TRUE;
		}
		return TRUE;
	case UNIT_OBJECT:
		switch (UnitGetClass(ptUnit))
		{
		case 59:
			*pbColor = sgabAutomapColors[8];
			return TRUE;
		case 60:
			dwLevel = DungeonRoomGetLevelId(UnitGetPathRoom(ptUnit));
			if (dwLevel == 125 || dwLevel == 126 || dwLevel == 127 || dwLevel == 111 || dwLevel == 112 || dwLevel == 117)
				return FALSE;
			*pbColor = sgabAutomapColors[8];
			return TRUE;
		case 267:
			*pbColor = 0;
			return TRUE;
		}
		break;
	}
	return FALSE;
}

/* FIT: inline size: the casts of the last two calls; without them UIAutomapDrawUnits expands a call that 1.10 keeps */
static __inline void __fastcall UIAutomapDrawName(const char *pszName, int nX, int nY, BYTE bColor)
{
	DWORD dwFont;

	if (strlen(pszName) == 0)
		return;
	if (bColor >= 13)
		bColor = 0;
	dwFont = D2WinFontSet(6);
	Unicode wszName[23];
	memset(wszName, 0, sizeof(wszName));

	Unicode::toUnicode((Unicode *)(WCHAR *)wszName, pszName, 23);
	D2WinFontDrawText(wszName, (DWORD)(nX - (int)(DWORD)D2WinFontGetTextWidth(wszName) / 2), (DWORD)(nY - 10), bColor, 0);
	D2WinFontSet(dwFont);
}

static void __fastcall UIAutomapDrawCross(int nX, int nY, BYTE bColor)
{
	DWORD i;

	if (sgnAutomapMode == 1)
	{
		nX--;
		nY += 5;
	}
	for (i = 0; i < 12; i++)
		D2GfxScaleDrawLine(nX + sganUnitMarkCross[i][0] * 2, nY + sganUnitMarkCross[i][1] * 2, nX + sganUnitMarkCross[i + 1][0] * 2, nY + sganUnitMarkCross[i + 1][1] * 2, bColor, 255);
}

static void __fastcall UIAutomapDrawRosterPlayer(ROSTERINFO *ptRoster)
{
	DWORD dwLevel;
	int nX;
	int nY;
	BYTE bAct;
	DWORD i;

	nX = 0;
	nY = 0;
	dwLevel = DungeonRoomGetLevelId(UnitGetPathRoom(UnitGetPlayer()));
	bAct = DrlgGetActNum(RosterGetLevelId(ptRoster));
	if (DrlgGetActNum(dwLevel) != bAct)
		return;
	RosterGetPosition(ptRoster, &nX, &nY);
	DungeonCalcSubtileToScreen(&nX, &nY);
	nX = (int)nX / sgnAutomapScale - sgnAutomapDrawX + 8;
	nY = (int)nY / sgnAutomapScale - sgnAutomapDrawY - 8;
	if ((int)nX < sgtAutomapRect.left || (int)nX > sgtAutomapRect.right || (int)nY < sgtAutomapRect.top || (int)nY > sgtAutomapRect.bottom)
		return;
	for (i = 0; i < 12; i++)
		D2GfxScaleDrawLine(nX + sganUnitMarkCross[i][0] * 2, nY + sganUnitMarkCross[i][1] * 2, nX + sganUnitMarkCross[i + 1][0] * 2, nY + sganUnitMarkCross[i + 1][1] * 2, sgabAutomapColors[3], 255);
	if (sgfAutomapPartyNames != FALSE)
		UIAutomapDrawName(RosterGetName(ptRoster), nX, nY, 2);
}

static void __fastcall UIAutomapDrawGameName(void)
{
	char szText[25];
	Unicode wszName[25];
	Unicode wszLine[50];
	const char *pszGameName;
	const char *pszServerIp;
	const char *pszPassword;

	pszGameName = ClientGetGameName();
	pszServerIp = ClientGetServerIp();
	if (pszGameName == NULL && pszServerIp == NULL)
		return;
	if (pszGameName != NULL)
	{
		sprintf(szText, "%s", pszGameName);
		Unicode::toUnicode(wszName, szText, 25);
		Unicode::strcpy(wszLine, StrGetStringByIndex(4181));
		Unicode::strcat(wszLine, wszName);
		D2WinFontDrawText(wszLine, gnViewWidth - D2WinFontGetTextWidth(wszLine) - 16, sgnAutomapTextY, 4, 0);
		sgnAutomapTextY += 16;
	}
	pszPassword = ClientGetGamePassword();
	if (pszPassword != NULL)
	{
		sprintf(szText, "%s", pszPassword);
		Unicode::toUnicode(wszName, szText, 25);
		Unicode::strcpy(wszLine, StrGetStringByIndex(4182));
		Unicode::strcat(wszLine, wszName);
		D2WinFontDrawText(wszLine, gnViewWidth - D2WinFontGetTextWidth(wszLine) - 16, sgnAutomapTextY, 4, 0);
		sgnAutomapTextY += 16;
	}
}

static void __fastcall UIAutomapDrawExpansion(void)
{
	Unicode wszText[50];

	Unicode::strcpy(wszText, StrGetStringByIndex(22730));
	D2WinFontDrawText(wszText, gnViewWidth - D2WinFontGetTextWidth(wszText) - 16, sgnAutomapTextY, 4, 0);
	sgnAutomapTextY += 16;
}

static void __fastcall UIAutomapDrawLevelName(void)
{
	const Unicode *pwszLevel;
	GAMEROOM *hRoom;

	hRoom = UnitGetControlRoom();
	if (hRoom != NULL)
	{
		pwszLevel = UIGetLevelName(DungeonRoomGetLevelId(hRoom));
		D2WinFontDrawText(pwszLevel, gnViewWidth - D2WinFontGetTextWidth(pwszLevel) - 16, sgnAutomapTextY, 4, 0);
		sgnAutomapTextY += 16;
	}
}

static void __fastcall UIAutomapDrawVersion(void)
{
	char szVersion[100];
	Unicode wszVersion[100];
	int nVersion;
	int nBuild;
	int nWidth;

	if (GameGetComInt() != NULL)
	{
		nVersion = GameGetComInt()->field_58();
		if (sgptInitParams->bBuild != 0)
		{
			nBuild = GameGetComInt()->pfnGetBuild();
			sprintf(szVersion, "v %d.%02d %d", nVersion / 100 + 1, nVersion % 100, nBuild);
		}
		else
			sprintf(szVersion, "v %d.%02d", nVersion / 100 + 1, nVersion % 100);
		Unicode::toUnicode(wszVersion, szVersion, 100);
		nWidth = D2WinFontGetTextWidth(wszVersion);
		D2WinFontDrawText(wszVersion, gnViewWidth - nWidth - 16, sgnAutomapTextY, 4, 0);
	}
	sgnAutomapTextY += 16;
}

static void __fastcall UIAutomapDrawLocalAddress(void)
{
	Unicode wszText[AUTOMAP_LOCAL_BUFFER_MAX];

	Unicode::toUnicode(wszText, SafesockGetLocalAddress(), AUTOMAP_LOCAL_BUFFER_MAX);
	D2WinFontDrawText(wszText, gnViewWidth - D2WinFontGetTextWidth(wszText) - 16, sgnAutomapTextY, 4, 0);
	sgnAutomapTextY += 16;
}

static void __fastcall UIAutomapDrawDifficulty(void)
{

	const Unicode *pwszDifficulty;
	WORD wStringId;

	switch (GameGetDifficulty())
	{
	case 1:
		wStringId = 5155;
		break;
	case 2:
		wStringId = 5154;
		break;
	default:
		return;
	}
	Unicode wszText[AUTOMAP_LOCAL_BUFFER_MAX];

#line 2878
	D2ASSERT(Unicode::strlen(StrGetStringByIndex(strautomapdif)) + Unicode::strlen(StrGetStringByIndex(wStringId)) + 3 < AUTOMAP_LOCAL_BUFFER_MAX);

	pwszDifficulty = StrGetStringByIndex(wStringId);

	Unicode::sprintf(AUTOMAP_LOCAL_BUFFER_MAX, wszText, (StrGetStringByIndex(strautomapdif)), pwszDifficulty);
	D2WinFontDrawText(wszText, gnViewWidth - D2WinFontGetTextWidth(wszText) - 16, sgnAutomapTextY, 4, 0);
	sgnAutomapTextY += 16;
}

void __fastcall UIAutomapInit(void)
{
	char szPath[MAX_PATH] = "";
	DWORD dwValue = 0;
	int i;

	UIAutomapLoadCels();
	for (i = 0; i < 2048; i++)
		sganCelGroups[i] = -1;
	for (i = 0; i < (int)(sizeof(sgatCelGroupPairs) / sizeof(sgatCelGroupPairs[0])); i++)
		sganCelGroups[sgatCelGroupPairs[i].nCelNum] = sgatCelGroupPairs[i].nGroup;
	dwValue = 0;
	SRegLoadValue("Diablo II", "AutoMapFade", 0, &dwValue);
	sgnAutomapFades = dwValue;
	dwValue = 1;
	SRegLoadValue("Diablo II", "AutoMap Centers", 0, &dwValue);
	sgfAutomapCenters = dwValue;
	dwValue = 1;
	SRegLoadValue("Diablo II", "AutoMap Party", 0, &dwValue);
	sgfAutomapParty = dwValue;
	dwValue = 1;
	SRegLoadValue("Diablo II", "AutoMap Party Names", 0, &dwValue);
	sgfAutomapPartyNames = dwValue;
	dwValue = 1;
	SRegLoadValue("Diablo II", "AutoMap Left", 0, &dwValue);
	sgfAutomapLeft = dwValue;
	sgfAutomapLeftA = dwValue;
	sgfAutomapLeftB = dwValue;
}

static void __fastcall UIAutomapLoadCels(void)
{
	char szPath[MAX_PATH] = "";
	int i;

	for (i = 0; i < 4; i++)
	{
		if (sgahAutomapMaps[i] != 0)
			ArchiveFreeCel(sgahAutomapMaps[i]);
		sgahAutomapMaps[i] = 0;
	}
	switch (sgnAutomapMode)
	{
	case 1:
		sprintf(szPath, "%s\\UI\\AutoMap\\MaxiMapS", "DATA\\GLOBAL");
		sgahAutomapMaps[0] = ArchiveLoadCel(szPath, 0);
		sgadwNumMapFrames[0] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[0]);
		sprintf(szPath, "%s\\UI\\AutoMap\\Act2MapS", "DATA\\GLOBAL");
		sgahAutomapMaps[1] = ArchiveLoadCel(szPath, 0);
		sgadwNumMapFrames[1] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[1]);
		sprintf(szPath, "%s\\UI\\AutoMap\\Act4MapS", "DATA\\GLOBAL");
		sgahAutomapMaps[2] = ArchiveLoadCel(szPath, 0);
		sgadwNumMapFrames[2] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[2]);
		sprintf(szPath, "%s\\UI\\AutoMap\\ExTnMapS", "DATA\\GLOBAL");
		sgahAutomapMaps[3] = ArchiveLoadCel(szPath, 0);
		sgadwNumMapFrames[3] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[3]);
		break;
	default:
		sprintf(szPath, "%s\\UI\\AutoMap\\MaxiMap", "DATA\\GLOBAL");
		sgahAutomapMaps[0] = ArchiveLoadCel(szPath, 0);
		sgadwNumMapFrames[0] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[0]);
		sprintf(szPath, "%s\\UI\\AutoMap\\Act2Map", "DATA\\GLOBAL");
		sgahAutomapMaps[1] = ArchiveLoadCel(szPath, 0);
		sgadwNumMapFrames[1] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[1]);
		sprintf(szPath, "%s\\UI\\AutoMap\\Act4Map", "DATA\\GLOBAL");
		sgahAutomapMaps[2] = ArchiveLoadCel(szPath, 0);
		sgadwNumMapFrames[2] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[2]);
		if (FogIsExpansion() != FALSE)
		{
			sprintf(szPath, "%s\\UI\\AutoMap\\ExTnMap", "DATA\\GLOBAL");
			sgahAutomapMaps[3] = ArchiveLoadCel(szPath, 0);
			sgadwNumMapFrames[3] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[3]);
		}
		else
		{
			sgahAutomapMaps[3] = 0;
			sgadwNumMapFrames[3] = 0;
		}
		break;
	}
}

void __fastcall UIAutomapShutdown(void)
{
	AUTOMAPLEVEL *ptLevel;
	AUTOMAPLEVEL *ptNext;
	int i;

	UIAutomapFreeCells();
	for (i = 0; i < 4; i++)
	{
		if (sgahAutomapMaps[i] != 0)
			ArchiveFreeCel(sgahAutomapMaps[i]);
		sgahAutomapMaps[i] = NULL;
	}
	ptLevel = sgptAutomapLevels;
	while (ptLevel != NULL)
	{
		ptNext = ptLevel;
		ptLevel = ptLevel->ptNext;
#line 3098
		D2FREE2(ptNext);
	}
	sgptAutomapLevels = NULL;
	sgptAutomapLevelShown = NULL;
}

void __fastcall UIAutomapSetColors(void)
{
	sgabAutomapColors[0] = D2WinPaletteGetColor(0, 0, 255);
	sgabAutomapColors[1] = D2WinPaletteGetColor(255, 0, 0);
	sgabAutomapColors[2] = D2WinPaletteGetColor(255, 0, 255);
	sgabAutomapColors[3] = D2WinPaletteGetColor(0, 255, 0);
	sgabAutomapColors[4] = D2WinPaletteGetColor(68, 112, 116);
	sgabAutomapColors[5] = D2WinPaletteGetColor(72, 160, 52);
	sgabAutomapColors[6] = D2WinPaletteGetColor(244, 244, 244);
	sgabAutomapColors[7] = D2WinPaletteGetColor(128, 128, 128);
	sgabAutomapColors[8] = D2WinPaletteGetColor(244, 244, 0);
	sgabAutomapColors[9] = D2WinPaletteGetColor(0, 0, 255);
	sgabAutomapColors[10] = D2WinPaletteGetColor(0, 255, 0);
}

int __fastcall UIAutomapGetMode(void)
{
	return sgnAutomapMode;
}

void __fastcall UIAutomapSetMode(int nMode)
{
	if (nMode == sgnAutomapMode)
		return;
	sgnAutomapMode = nMode;
	sgnAutomapScale = 10;
	switch (nMode)
	{
	case 1:
		sgnAutomapScale = 20;
		break;
	}
	UIAutomapLoadCels();
	UIAutomapCalcRect();
	UIAutomapCalcOffset();
}
