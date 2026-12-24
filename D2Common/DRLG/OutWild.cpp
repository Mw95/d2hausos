/* The statement logic of OutWildGenerate, sPlaceDecoration, sPlaceFills, sMarkConcaveRuns, sIsCorner and sPlaceFeatures follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\DRLG\\OutWild.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "Drlg.h"
#include "OutWildLocal.h"
#include "DrlgSeed.h"

static __inline void sFindTownEdge(DRLGLEVEL *ptLevel, int nX, int *pnX, int *pnY)
{
	OUTDOORINFO *pOutdoor;
	int nY;
	int nDef;
	DWORD nFile;

	pOutdoor = ptLevel->field_38.pOutdoor;
	for (nY = 1; nY < pOutdoor->tCellRect.nSizeTileX - 1; nY++)
	{
		nDef = DrlgGridGet(&pOutdoor->tDefGrid, nX, nY);
		nFile = ((DWORD)DrlgGridGet(&pOutdoor->tCellFlagGrid, nX, nY) >> 16) & 15;
		if (nDef == 28 && nFile == 1)
		{
			*pnX = nX;
			*pnY = nY;
			return;
		}
	}
	*pnX = -1;
	*pnY = -1;
}

void __fastcall OutRoomFindTownEdge(DRLGLEVEL *ptLevel, int *pnX, int *pnY)
{
	sFindTownEdge(ptLevel, ptLevel->field_38.pOutdoor->tCellRect.nSizeTileX / 2 - 1, pnX, pnY);
}

void __fastcall OutRoomFindTownEdgeRight(DRLGLEVEL *ptLevel, int *pnX, int *pnY)
{
	sFindTownEdge(ptLevel, ptLevel->field_38.pOutdoor->tCellRect.nSizeTileX - 2, pnX, pnY);
}

static BOOL __fastcall sTestColumn(DRLGLEVEL *ptLevel, int nX);
static void __fastcall sPlaceColumn(DRLGLEVEL *ptLevel, int nX);
static __inline BOOL __fastcall sIsConcave(DRLGVERTEX *ptVertex);
static __inline BOOL __fastcall sEndsRun(DRLGVERTEX *ptVertex);
static BOOL __fastcall sTryTower(DRLGLEVEL *ptLevel, int nX, int nY);
static __inline void __fastcall sPlaceTownEdges(DRLGLEVEL *ptLevel);
static __inline void __fastcall sPlaceFills(DRLGLEVEL *ptLevel);

static __inline int sCaveEntrancePreset(DRLGLEVEL *ptLevel)
{
	if (ptLevel->eLevelId == 2)
		return 52;
	return 51;
}

static __inline BOOL sIsCorner(DRLGVERTEX *ptVertex, DRLGVERTEX *ptPrev)
{
	DRLGVERTEX *ptNext;

	ptNext = ptVertex->ptNext;
	if ((ptVertex->nX < ptNext->nX && ptPrev->nY > ptVertex->nY && !(ptVertex->dwFlags & 1) && !(ptPrev->dwFlags & 1)) || (ptVertex->nY > ptNext->nY && ptPrev->nX > ptVertex->nX && !(ptVertex->dwFlags & 1) && !(ptPrev->dwFlags & 1)))
		return TRUE;
	return FALSE;
}

static __inline void sMarkConcaveRuns(DRLGLEVEL *ptLevel)
{
	OUTDOORINFO *ptOutdoor;
	DRLGVERTEX *ptVertex;
	DRLGVERTEX *ptPrev;
	DRLGVERTEX *ptNext;
	DRLGVERTEX *ptStart;
	DRLGVERTEX *ptLast;
	BOOL fWrapped;

	ptOutdoor = ptLevel->field_38.pOutdoor;
	fWrapped = FALSE;
	ptVertex = ptOutdoor->ptOutline;
	ptPrev = ptVertex;
	while (ptPrev->ptNext != ptVertex)
		ptPrev = ptPrev->ptNext;
	for (;;)
	{
		if (sIsCorner(ptVertex, ptPrev))
		{
			ptStart = ptVertex;
			ptLast = NULL;
			do
			{
				if (ptVertex == ptOutdoor->ptOutline)
					fWrapped = TRUE;
				if (sEndsRun(ptVertex))
					break;
				if (sIsConcave(ptVertex))
					ptLast = ptVertex;
				ptVertex = ptVertex->ptNext;
			}
			while (ptVertex != ptStart);
			if (ptLast)
			{
				for (ptNext = ptStart; ptNext != ptLast; ptNext = ptNext->ptNext)
					ptNext->bConcaveRun = 1;
				ptNext->bConcaveRun = 1;
				ptOutdoor->dwFlags |= 32;
			}
		}
		ptPrev = ptVertex;
		ptVertex = ptVertex->ptNext;
		if (fWrapped || ptVertex == ptOutdoor->ptOutline)
			break;
	}
}

static __inline void sPlaceFeatures(DRLGLEVEL *ptLevel)
{
	OUTDOORINFO *ptOutdoor;
	BOOL fAdded;
	int nRand;
	int nX;
	int nY;
	int nFarX;
	int nFarY;

	if (ptLevel->eLevelId == 39)
		return;
	ptOutdoor = ptLevel->field_38.pOutdoor;
	if (ptOutdoor->dwFlags & 12)
	{
		nX = ptOutdoor->tCellRect.nSizeTileX - 2;
		if (sTestColumn(ptLevel, nX))
			sPlaceColumn(ptLevel, nX);
	}
	if ((ptOutdoor->dwFlags & 32) && !(ptOutdoor->dwFlags & 64))
	{
		fAdded = FALSE;
		if (SeedNext(&ptLevel->tSeed) & 1)
		{
			for (nX = 0; nX < ptOutdoor->tCellRect.nSizeTileY; nX++)
			{
				if (fAdded)
					break;
				for (nY = 0; nY < ptOutdoor->tCellRect.nSizeTileX; nY++)
				{
					if (fAdded)
						break;
					fAdded = sTryTower(ptLevel, nX, nY);
				}
			}
		}
		else
		{
			for (nY = 0; nY < ptOutdoor->tCellRect.nSizeTileY; nY++)
			{
				if (fAdded)
					break;
				for (nX = 0; nX < ptOutdoor->tCellRect.nSizeTileX; nX++)
				{
					if (fAdded)
						break;
					fAdded = sTryTower(ptLevel, nX, nY);
				}
			}
		}
#line 404
		D2WARN(fAdded);
	}
	if ((ptOutdoor->dwFlags & 28) && !(ptOutdoor->dwFlags & 64))
	{
		nFarX = ptOutdoor->tCellRect.nSizeTileX - (ptOutdoor->dwFlags & 16 ? 4 : 5);
		nFarY = ptOutdoor->tCellRect.nSizeTileY - 4;
		nRand = SeedNext(&ptLevel->tSeed) & 3;
		nX = nRand % 2 ? 3 : nFarX;
		nY = nRand / 2 ? 3 : nFarY;
		OutdoorsStampPreset(ptLevel, nX, nY, sCaveEntrancePreset(ptLevel), -1, FALSE);
		ptOutdoor->dwFlags |= 64;
	}
}

void __fastcall OutWildGenerate(DRLGLEVEL *ptLevel)
{
	if (ptLevel->eLevelId != 2 && ptLevel->eLevelId != 3 && ptLevel->eLevelId != 17)
		sMarkConcaveRuns(ptLevel);
	OutdoorsMarkOutline(ptLevel);
	OutdoorsMarkInterior(ptLevel);
	if ((int)ptLevel->eLevelId >= 2 && (int)ptLevel->eLevelId <= 7)
	{
		OutdoorsRunLvlSubPass(ptLevel, 0, 4);
		sPlaceFeatures(ptLevel);
		OutdoorsRunLvlSubPass(ptLevel, 1, 4);
		OutdoorsRunLvlSubPass(ptLevel, 2, 4);
		sPlaceTownEdges(ptLevel);
		OutdoorsRunLvlSubPass(ptLevel, 3, 4);
		OutdoorsBuildEntries(ptLevel);
	}
	if (ptLevel->eLevelId == 39)
	{
		OutdoorsRunLvlSubPass(ptLevel, 0, 4);
		OutdoorsRunLvlSubPass(ptLevel, 1, 4);
		OutdoorsRunLvlSubPass(ptLevel, 2, 4);
		OutdoorsRunLvlSubPass(ptLevel, 3, 4);
	}
	if ((int)ptLevel->eLevelId >= 3 && (int)ptLevel->eLevelId <= 6)
		OutdoorsPlaceWaypoint(ptLevel);
	if ((int)ptLevel->eLevelId >= 2 && (int)ptLevel->eLevelId <= 7)
		OutdoorsPlaceShrines(ptLevel, 5);
	sPlaceFills(ptLevel);
}

static BOOL __fastcall sTestColumn(DRLGLEVEL *ptLevel, int nX)
{
	OUTDOORINFO *ptOutdoor;
	int y;

	ptOutdoor = ptLevel->field_38.pOutdoor;
	for (y = 0; y < ptOutdoor->tCellRect.nSizeTileY; y++)
	{
		if (DrlgGridGet(&ptOutdoor->tCellFlagGrid, nX, y) & 2)
			return FALSE;
		if (DrlgGridGet(&ptOutdoor->tCellFlagGrid, nX + 1, y) & 2)
			return FALSE;
	}
	return TRUE;
}

static const int sgcanColumnFiles[12][2] =
{
	{ 2, 2 }, { 0, 3 }, { 1, 1 }, { 3, 0 }, { 0, 2 }, { 0, 1 },
	{ 1, 0 }, { 2, 0 }, { 2, 3 }, { 1, 3 }, { 3, 1 }, { 3, 2 },
};

static void __fastcall sPlaceColumn(DRLGLEVEL *ptLevel, int nX)
{
	OUTDOORINFO *ptOutdoor;
	OUTDOORINFO *ptBridgeOutdoor;
	int nFlags;
	int nDef;
	int nFile;
	int nBridge;
	int nRows;
	int nRand;
	int y;
	int i;

	ptOutdoor = ptLevel->field_38.pOutdoor;
	for (y = 0; y < ptOutdoor->tCellRect.nSizeTileY; y++)
	{
		nFlags = DrlgGridGet(&ptOutdoor->tCellFlagGrid, nX, y);
		nDef = DrlgGridGet(&ptOutdoor->tDefGrid, nX, y);
		if (nDef)
		{
			if (nDef == 7 && (nFlags & 983040) == 196608)
				nFile = 3;
			else
				nFile = sgcanColumnFiles[nDef - 4][0];
		}
		else
			nFile = nFlags & 256 ? 0 : 3;
		OutdoorsStampPreset(ptLevel, nX, y, 26, nFile, FALSE);
		nFlags = DrlgGridGet(&ptOutdoor->tCellFlagGrid, nX + 1, y);
		nDef = DrlgGridGet(&ptOutdoor->tDefGrid, nX + 1, y);
		if (nDef)
		{
			if (nDef == 7 && (nFlags & 983040) == 196608)
				nFile = 3;
			else
				nFile = sgcanColumnFiles[nDef - 4][1];
		}
		else
			nFile = nFlags & 256 ? 0 : 3;
		OutdoorsStampPreset(ptLevel, nX + 1, y, 27, nFile, FALSE);
	}
	if (!(ptOutdoor->dwFlags & 20))
		return;
	ptBridgeOutdoor = ptLevel->field_38.pOutdoor;
	nBridge = ptBridgeOutdoor->dwFlags & 4;
	nRows = ptBridgeOutdoor->tCellRect.nSizeTileY - 2;
	nRand = SeedRand(&ptLevel->tSeed, nRows);
	for (y = 0; y < nRows; y++)
	{
		i = (y + nRand) % nRows + 1;
		if (nBridge)
		{
			if (!OutdoorsCellIsFree(ptLevel, nX - 1, i))
				continue;
		}
		else
		{
			if (!OutdoorsCellIsFree(ptLevel, nX - 1, i))
				continue;
			if (!OutdoorsCellIsFree(ptLevel, nX + 2, i))
				continue;
		}
		if ((DrlgGridGet(&ptBridgeOutdoor->tCellFlagGrid, nX, i) & 983040) == 196608 && (DrlgGridGet(&ptBridgeOutdoor->tCellFlagGrid, nX + 1, i) & 983040) == 196608)
		{
			OutdoorsStampPreset(ptLevel, nX, i, 28, 1, FALSE);
			OutdoorsStampPreset(ptLevel, nX + 1, i, 28, nBridge ? 3 : 2, FALSE);
			return;
		}
	}
}

static __inline BOOL __fastcall sIsConcave(DRLGVERTEX *ptVertex)
{
	DRLGVERTEX *ptNext;

	ptNext = ptVertex->ptNext;
	if ((ptVertex->nX < ptVertex->ptNext->nX && ptVertex->ptNext->nY < ptVertex->ptNext->ptNext->nY && !(ptVertex->dwFlags & 1) && !(ptVertex->ptNext->dwFlags & 1)) || (ptVertex->nY > ptNext->nY && ptNext->nX < ptNext->ptNext->nX && !(ptVertex->dwFlags & 1) && !(ptNext->dwFlags & 1)))
		return TRUE;
	return FALSE;
}

static __inline BOOL __fastcall sEndsRun(DRLGVERTEX *ptVertex)
{
	DRLGVERTEX *ptNext;

	ptNext = ptVertex->ptNext;
	if (ptVertex->nY < ptNext->nY)
		return TRUE;
	if (ptVertex->nX > ptNext->nX)
		return TRUE;
	if (ptVertex->dwFlags & 1)
		return TRUE;
	if (ptNext->dwFlags & 1)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall sTryTower(DRLGLEVEL *ptLevel, int nX, int nY)
{
	OUTDOORINFO *ptOutdoor;

	ptOutdoor = ptLevel->field_38.pOutdoor;
	switch (DrlgGridGet(&ptOutdoor->tDefGrid, nX, nY))
	{
	case 16:
		OutdoorsStampPreset(ptLevel, nX, nY, 25, -1, FALSE);
		ptOutdoor->dwFlags |= 64;
		return TRUE;
	case 17:
		OutdoorsStampPreset(ptLevel, nX, nY, 24, -1, FALSE);
		ptOutdoor->dwFlags |= 64;
		return TRUE;
	}
	return FALSE;
}

static __inline void __fastcall sPlaceTownEdges(DRLGLEVEL *ptLevel)
{
	OUTDOORINFO *ptOutdoor;
	BOOL fAdded;
	int nX;
	int y;
	BOOL fFree;
	DRLGCOORDS *ptTownCoords;

	if (ptLevel->eLevelId == 39)
		return;
	ptOutdoor = ptLevel->field_38.pOutdoor;
	if (ptOutdoor->dwFlags & 16)
	{
		nX = ptOutdoor->tCellRect.nSizeTileX / 2 - 1;
		fFree = TRUE;
		for (y = 0; y < ptOutdoor->tCellRect.nSizeTileY; y++)
		{
			if (DrlgGridGet(&ptOutdoor->tCellFlagGrid, nX, y) & 2)
			{
				fFree = FALSE;
				break;
			}
			if (DrlgGridGet(&ptOutdoor->tCellFlagGrid, nX + 1, y) & 2)
			{
				fFree = FALSE;
				break;
			}
		}
		if (fFree)
			sPlaceColumn(ptLevel, nX);
	}
	if (ptOutdoor->dwFlags & 128)
		OutdoorsStampPreset(ptLevel, 0, 0, 3, 1, FALSE);
	if (ptOutdoor->dwFlags & 256)
		OutdoorsStampPreset(ptLevel, ptOutdoor->tCellRect.nSizeTileX - 7, 0, 3, 2, FALSE);
	if (ptOutdoor->dwFlags & 512)
		OutdoorsStampPreset(ptLevel, 0, 1, 2, 1, FALSE);
	if (ptOutdoor->dwFlags & 1024)
		OutdoorsStampPreset(ptLevel, 0, ptOutdoor->tCellRect.nSizeTileY - 6, 2, 1, FALSE);
	if (ptOutdoor->dwFlags & 64)
		return;
	if (ptLevel->eLevelId == 2)
	{
		ptTownCoords = &DrlgGetLevel(ptLevel->ptDrlg, LEVEL_ACT_1_TOWN)->tCoords;
		fAdded = OutdoorsPlaceFarthest(ptLevel, ptTownCoords, 52, -1, 1, 15);
	}
	else
		fAdded = OutdoorsPlacePreset(ptLevel, 51, -1, 1, 15);
#line 485
	D2WARN(fAdded);
	ptOutdoor->dwFlags |= 64;
}

static __inline DWORD sSeedBits(D2SEED *ptSeed, DWORD dwMask)
{
	return SeedNext(ptSeed) & dwMask;
}

static __inline void __fastcall sPlaceDecoration(DRLGLEVEL *ptLevel, int nPreset, BOOL fBoth)
{
	if (sSeedBits(&ptLevel->tSeed, 3))
	{
		OutdoorsPlacePresetNear(ptLevel, nPreset, -1);
		if (fBoth && sSeedBits(&ptLevel->tSeed, 1))
			OutdoorsPlacePresetNear(ptLevel, 49, -1);
	}
	else
	{
		OutdoorsPlacePresetNear(ptLevel, nPreset, -1);
		OutdoorsPlacePresetNear(ptLevel, nPreset, -1);
	}
}

static __inline void __fastcall sPlaceFills(DRLGLEVEL *ptLevel)
{
	switch (ptLevel->eLevelId)
	{
	case 2:
		OutdoorsPlacePresetNear(ptLevel, 46, -1);
		sPlaceDecoration(ptLevel, 47, FALSE);
		OutdoorsPlacePreset(ptLevel, 29, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 30, -1, 0, 15);
		return;
	case 3:
		sPlaceDecoration(ptLevel, 48, TRUE);
		OutdoorsPlacePreset(ptLevel, 44, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 29, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 30, -1, 0, 15);
		return;
	case 4:
		OutdoorsPlacePresetNear(ptLevel, 160, -1);
		OutdoorsPlacePresetNear(ptLevel, 45, -1);
		OutdoorsPlacePreset(ptLevel, 162, -1, 0, 15);
		sPlaceDecoration(ptLevel, 47, TRUE);
		sPlaceDecoration(ptLevel, 42, FALSE);
		OutdoorsPlacePreset(ptLevel, 31, -1, 0, 15);
		return;
	case 5:
		OutdoorsPlacePreset(ptLevel, 161, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 41, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 40, -1, 0, 15);
		sPlaceDecoration(ptLevel, 48, TRUE);
		sPlaceDecoration(ptLevel, 43, FALSE);
		OutdoorsPlacePreset(ptLevel, 29, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 30, -1, 0, 15);
		return;
	case 6:
		OutdoorsPlacePreset(ptLevel, 163, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 38, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 39, -1, 0, 15);
		sPlaceDecoration(ptLevel, 47, TRUE);
		sPlaceDecoration(ptLevel, 42, FALSE);
		OutdoorsPlacePreset(ptLevel, 29, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 30, -1, 0, 15);
		return;
	case 7:
		sPlaceDecoration(ptLevel, 48, TRUE);
		sPlaceDecoration(ptLevel, 43, FALSE);
		OutdoorsPlacePreset(ptLevel, 31, -1, 0, 15);
		return;
	case 17:
		OutdoorsStampPreset(ptLevel, 1, 1, 108, -1, FALSE);
		return;
	case 39:
		OutdoorsPlacePreset(ptLevel, 50, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 46, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 31, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 38, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 39, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 29, -1, 0, 15);
		OutdoorsPlacePreset(ptLevel, 30, -1, 0, 15);
		return;
	default:
		return;
	}
}
