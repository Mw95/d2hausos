#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\Drlg\\OutSiege.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
#include "D2Macros.h"
#include "Drlg.h"
#include "OutPlaceLocal.h"

#define LEVEL_ID_ACT5_BARRICADE_1 111

struct SIEGEPOINT
{
	int nX;
	int nY;
};
static const SIEGEPOINT sgcatBarricadeOffsets[4] =
{
	{ 0, -160 }, { -96, -64 }, { -64, -96 }, { -160, 0 },
};

struct SIEGEWARP
{
	int nLevelId;
	int nFile;
	BOOL fFar;
	int nDefTall;
	int nDefWide;
};
static const SIEGEWARP sgcatSiegeWarps[3] =
{
	{ 112, 0, 0, 913, 914 }, { 117, 0, 1, 983, 984 }, { 117, 0, 0, 985, 986 },
};
extern const int scnSiegeWarps = sizeof(sgcatSiegeWarps) / sizeof(sgcatSiegeWarps[0]);

static const int sgcanInnerSteps[12][2] =
{
	{ -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 }, { 0, -1 }, { 1, 0 }, { 0, 1 }, { -1, 0 }, { -1, 0 }, { 0, -1 }, { 1, 0 }, { 0, 1 },
};

struct SIEGETILE
{
	int nStyle;
	int nMin;
	int nMax;
	int nDef;
	int nDefTundra;
};
static const SIEGETILE sgcatSiegeTiles[10] =
{
	{ 49, 1, 16, 915, 987 }, { 49, 31, 46, 915, 987 }, { 48, 1, 1, 883, 959 }, { 48, 2, 3, 881, 957 }, { 48, 4, 4, 884, 960 },
	{ 48, 5, 5, 895, 971 }, { 48, 6, 7, 893, 969 }, { 48, 8, 8, 896, 972 }, { 48, 30, 30, 0, 0 }, { 48, 31, 31, -5, -5 },
};
extern const int scnSiegeTiles = sizeof(sgcatSiegeTiles) / sizeof(sgcatSiegeTiles[0]);

struct PRESETCHART
{
	int nLevelId;
	int nDefTall;
	int nDefWide;
	int nFile;
	int unobserved_10;
	int nCount;
	BOOL fMustHave;
};
static const PRESETCHART scppnPresetChart[15] =
{
	{ 111, 955, 956, 0, 25, 1, 1 }, { 112, 955, 956, 0, 25, 1, 1 }, { 117, 955, 956, 1, 25, 1, 1 }, { 112, 953, 953, -1, 25, 1, 1 }, { 117, 954, 954, -1, 25, 1, 1 },
	{ 111, 944, 947, -1, 10, 1, 0 }, { 111, 942, 945, -1, 20, 4, 0 }, { 111, 943, 946, -1, 20, 4, 0 }, { 112, 941, 941, -1, 10, 1, 0 }, { 112, 939, 939, -1, 8, 1, 0 },
	{ 112, 940, 940, -1, 15, 5, 0 }, { 117, 948, 948, -1, 9, 4, 0 }, { 117, 949, 949, -1, 9, 4, 0 }, { 117, 950, 950, -1, 9, 4, 0 }, { 117, 951, 951, -1, 5, 3, 0 },
};
extern const int scnPresetChart = sizeof(scppnPresetChart) / sizeof(scppnPresetChart[0]);

static __inline void sSetBarricadeSize(DRLGCOORDS *ptCoords, int nSide)
{
	switch (nSide)
	{
	case 0:
		ptCoords->nSizeTileX = 64;
		ptCoords->nSizeTileY = 160;
		break;
	case 1:
		ptCoords->nSizeTileX = 160;
		ptCoords->nSizeTileY = 64;
		break;
	}
}

BOOL __fastcall OutSiegePlaceBarricadeA(DRLGCHAINSTATE *ptState)
{
	DRLGCOORDS *ptParent;
	DRLGCOORDS *ptCoords;
	int nSide;

	nSide = SeedNext(&ptState->tSeed) & 1;
	ptState->anSides[ptState->nRow] = nSide;
	ptState->anFirstSides[ptState->nRow] = nSide;
	ptCoords = &ptState->atCoords[ptState->nRow];
	sSetBarricadeSize(ptCoords, nSide);
	ptParent = &ptState->atCoords[ptState->ptTable[ptState->nRow].nParentRow];
	ptCoords->nTileX = ptParent->nTileX - ptCoords->nSizeTileX;
	ptCoords->nTileY = ptParent->nTileY + ptParent->nSizeTileY - ptCoords->nSizeTileY - 16;
	return TRUE;
}

BOOL __fastcall OutSiegePlaceTundra(DRLGCHAINSTATE *ptState)
{
	PTLEVELSREC ptLevelDef;
	int nSide;

	nSide = SeedNext(&ptState->tSeed) & 1;
	ptState->anSides[ptState->nRow] = nSide;
	ptState->anFirstSides[ptState->nRow] = nSide;
	sSetBarricadeSize(&ptState->atCoords[ptState->nRow], nSide);
	ptLevelDef = (PTLEVELSREC)D2CommonLvlTblsGetLevelDef(ptState->nLevelId);
	ptState->atCoords[ptState->nRow].nTileX = ptLevelDef->OffsetX;
	ptState->atCoords[ptState->nRow].nTileY = ptLevelDef->OffsetY;
	return TRUE;
}

BOOL __fastcall OutSiegePlaceBarricadeB(DRLGCHAINSTATE *ptState)
{
	DRLGCOORDS *ptParent;
	DRLGCOORDS *ptCoords;
	int nFirst;
	int nSide;
	int nParent;
	int nParentSide;
	int nIndex;

	nFirst = ptState->anFirstSides[ptState->nRow];
	if (nFirst == -1)
	{
		ptState->anFirstSides[ptState->nRow] = SeedNext(&ptState->tSeed) & 1;
		ptState->anSides[ptState->nRow] = ptState->anFirstSides[ptState->nRow];
	}
	else
	{
		nSide = ptState->anSides[ptState->nRow] == 0;
		if (nSide == nFirst)
			return FALSE;
		ptState->anSides[ptState->nRow] = nSide;
	}
	nParent = ptState->ptTable[ptState->nRow].nParentRow;
	nParentSide = ptState->anSides[nParent];
	ptParent = &ptState->atCoords[nParent];
	ptCoords = &ptState->atCoords[ptState->nRow];
	nSide = ptState->anSides[ptState->nRow];
	sSetBarricadeSize(ptCoords, nSide);
	nIndex = nParentSide * 2 + nSide;
	ptCoords->nTileX = ptParent->nTileX + sgcatBarricadeOffsets[nIndex].nX;
	ptCoords->nTileY = ptParent->nTileY + sgcatBarricadeOffsets[nIndex].nY;
	return TRUE;
}

int __fastcall OutSiegeGetBorderColumn(DRLGLEVEL *ptLevel)
{
	return (ptLevel->nLevelId == 117) + 4;
}

static void __fastcall sPlaceWarps(DRLGLEVEL *ptLevel)
{
	OUTDOORINFO *ptOutdoor;
	int nDef;
	int nX;
	int nY;
	int i;

	ptOutdoor = ptLevel->field_38.pOutdoor;
	for (i = 0; i < scnSiegeWarps; i++)
	{
		if ((int)ptLevel->nLevelId != sgcatSiegeWarps[i].nLevelId)
			continue;
		if (ptLevel->tCoords.nSizeTileX > ptLevel->tCoords.nSizeTileY)
		{
			nDef = sgcatSiegeWarps[i].nDefWide;
			D2CommonLvlTblsGetPrest(nDef);
			nX = sgcatSiegeWarps[i].fFar ? ptOutdoor->tCellRect.nSizeTileX - 2 : 0;
			nY = 2;
		}
		else
		{
			nDef = sgcatSiegeWarps[i].nDefTall;
			D2CommonLvlTblsGetPrest(nDef);
			nX = 2;
			nY = sgcatSiegeWarps[i].fFar ? ptOutdoor->tCellRect.nSizeTileY - 2 : 0;
		}
		OutdoorsStampPreset(ptLevel, nX, nY, nDef, sgcatSiegeWarps[i].nFile, FALSE);
	}
}

static __inline BOOL sTryGate(DRLGLEVEL *ptLevel, OUTDOORINFO *ptOutdoor, int nX, int nY, int nDef)
{
	if (DrlgGridGet(&ptOutdoor->tCellFlagGrid, nX, nY) & 1024)
	{
		OutdoorsStampPreset(ptLevel, nX, nY, nDef, ptLevel->nLevelId == 110 ? 1 : -1, FALSE);
		return TRUE;
	}
	return FALSE;
}

static void __fastcall sPlaceEdgeGates(DRLGLEVEL *ptLevel)
{
	OUTDOORINFO *ptOutdoor;
	int nX;
	int nY;

	ptOutdoor = ptLevel->field_38.pOutdoor;
	for (nX = 0, nY = 0; nX < ptOutdoor->tCellRect.nSizeTileX; nX++)
	{
		if (sTryGate(ptLevel, ptOutdoor, nX, nY, 909))
			break;
	}
	for (nX = 0, nY = ptOutdoor->tCellRect.nSizeTileY - 2; nX < ptOutdoor->tCellRect.nSizeTileX; nX++)
	{
		if (sTryGate(ptLevel, ptOutdoor, nX, nY, 908))
			break;
	}
	for (nX = 0, nY = 0; nY < ptOutdoor->tCellRect.nSizeTileY; nY++)
	{
		if (sTryGate(ptLevel, ptOutdoor, nX, nY, 910))
			break;
	}
	for (nX = ptOutdoor->tCellRect.nSizeTileX - 2, nY = 0; nY < ptOutdoor->tCellRect.nSizeTileY; nY++)
	{
		if (sTryGate(ptLevel, ptOutdoor, nX, nY, 907))
			break;
	}
}

static void __fastcall sMarkSiegeGate(DRLGLEVEL *ptLevel)
{
	OUTDOORINFO *ptOutdoor;
	int nX1;
	int nY1;
	int nX2;
	int nY2;

	ptOutdoor = ptLevel->field_38.pOutdoor;
	nX1 = ptOutdoor->tCellRect.nSizeTileX - 2;
	nY1 = ptOutdoor->tCellRect.nSizeTileY - 4;
	nX2 = ptOutdoor->tCellRect.nSizeTileX - 2;
	nY2 = ptOutdoor->tCellRect.nSizeTileY - 3;
	DrlgGridApply(&ptOutdoor->tCellFlagGrid, nX1, nY1, 1024, 0);
	DrlgGridApply(&ptOutdoor->tCellFlagGrid, nX2, nY2, 1024, 0);
}

static int __fastcall sGetTileDef(DRLGLEVEL *ptLevel, int nStyle, int nSequence)
{
	const SIEGETILE *ptTile;
	BOOL fTundra;
	int i;

#line 387
	D2ASSERT((nStyle == 48) || (nStyle == 49));
	fTundra = ptLevel->nLevelId == 117;
	for (i = 0; i < scnSiegeTiles; i++)
	{
		ptTile = &sgcatSiegeTiles[i];
		if (nStyle == ptTile->nStyle && nSequence >= ptTile->nMin && nSequence <= ptTile->nMax)
		{
			if (fTundra)
				return ptTile->nDefTundra - ptTile->nMin + nSequence;
			return ptTile->nDef - ptTile->nMin + nSequence;
		}
	}
#line 420
	D2ASSERT(0);
	return 0;
}

static BOOL __fastcall sTestTile(DRLGLEVEL *ptLevel, int nX, int nY, int nDest, int nMask, int nCell)
{
	int nStyle;
	int nSequence;
	int nDef;

	nStyle = ((DWORD)nCell >> 20) & 63;
	nSequence = ((DWORD)nCell >> 8) & 255;
	nDef = sGetTileDef(ptLevel, nStyle, nSequence);
	if (nDef == -5)
		return TRUE;
	if (nDef != nDest)
		return FALSE;
	return OutdoorsCellTestOpen(ptLevel, nX, nY) != FALSE;
}

static void __fastcall sRunSiegeSub(DRLGLEVEL *ptLevel)
{
	TILESUBCTX tCtx;
	OUTDOORINFO *ptOutdoor;
	DWORD i;

	if (ptLevel->nLevelId == 110)
		return;
	ptOutdoor = ptLevel->field_38.pOutdoor;
	for (i = 0; i < sizeof(tCtx) / sizeof(DWORD); i++)
		((DWORD *)&tCtx)[i] = 0;
	tCtx.ptLevel = ptLevel;
	tCtx.ptCellRect = &ptOutdoor->tCellRect;
	tCtx.ptDefGrid = &ptOutdoor->tDefGrid;
	tCtx.ptCellFlagGrid = &ptOutdoor->tCellFlagGrid;
	tCtx.pfnCheckCell = sTestTile;
	tCtx.pfnCellClear = OutdoorsCellClear;
	tCtx.pfnCellBlock = OutdoorsCellBlock;
	tCtx.pfnStampPreset = OutdoorsStampPreset;
	tCtx.pfnGetDef = sGetTileDef;
	tCtx.nWildcardIndex = -1;
	tCtx.nType = 12;
	TileSubRun(&tCtx);
}

static void __fastcall sPlaceChart(DRLGLEVEL *ptLevel)
{
	BOOL fTall;
	BOOL fAdded;
	int nDef;
	int nFile;
	int i;
	int j;

	fTall = ptLevel->tCoords.nSizeTileX < ptLevel->tCoords.nSizeTileY;
	for (i = 0; i < scnPresetChart; i++)
	{
		if ((int)ptLevel->nLevelId != scppnPresetChart[i].nLevelId)
			continue;
		nDef = fTall ? scppnPresetChart[i].nDefTall : scppnPresetChart[i].nDefWide;
		nFile = scppnPresetChart[i].nFile;
		fAdded = FALSE;
		for (j = 0; j < scppnPresetChart[i].nCount; j++)
			fAdded = OutdoorsPlacePreset(ptLevel, nDef, nFile, 0, 15);
#line 536
		D2ASSERT(fAdded || !scppnPresetChart[i].fMustHave);
	}
}

static __inline BOOL sTryPrison(DRLGLEVEL *ptLevel, int nX, int nY)
{
	int nDef;

	nDef = OutdoorsGetMarkedDef(ptLevel, nX, nY);
	if (nDef >= 915 && nDef <= 922)
	{
		OutdoorsStampPreset(ptLevel, nX, nY, nDef + 16, -1, FALSE);
		return TRUE;
	}
	return FALSE;
}

static void __fastcall sPlacePrisons(DRLGLEVEL *ptLevel)
{
	OUTDOORINFO *ptLevelData;
	int nPlaced;
	int nStartX;
	int nStartY;
	int nX;
	int nY;
	int i;
	int j;
	int k;

	if (ptLevel->nLevelId != 111)
		return;
	ptLevelData = ptLevel->field_38.pOutdoor;
#line 563
	D2ASSERT(ptLevelData);
	for (i = 0, nPlaced = 0; i < 90 && nPlaced < 3; i++)
	{
		nX = (int)SeedRand(&ptLevel->tSeed, ptLevelData->tCellRect.nSizeTileX / 2) * 2;
		nY = (int)SeedRand(&ptLevel->tSeed, ptLevelData->tCellRect.nSizeTileY / 2) * 2;
		if (sTryPrison(ptLevel, nX, nY))
			nPlaced++;
	}
	nStartX = (int)SeedRand(&ptLevel->tSeed, ptLevelData->tCellRect.nSizeTileX / 2) * 2;
	nStartY = (int)SeedRand(&ptLevel->tSeed, ptLevelData->tCellRect.nSizeTileY / 2) * 2;
	for (j = 0; j < ptLevelData->tCellRect.nSizeTileY && nPlaced < 3; j++)
	{
		for (k = 0; k < ptLevelData->tCellRect.nSizeTileX && nPlaced < 3; k++)
		{
			nX = (nStartX + k) % ptLevelData->tCellRect.nSizeTileX;
			nY = (nStartY + j) % ptLevelData->tCellRect.nSizeTileY;
			if (sTryPrison(ptLevel, nX, nY))
				nPlaced++;
		}
	}
	if (nPlaced < 3)
#line 600
		D2WARNMSG("Could not place enough prisons for quest 2. Please include seed in bug report.");
}

static void __fastcall sPlaceSiegeEnd(DRLGLEVEL *ptDrlgLevel)
{
	OUTDOORINFO *ptLevelData;
	PTLVLPRESTTXT ptPresetDef;
	int nX;
	int nY;

#line 622
	D2ASSERT(ptDrlgLevel);
#line 623
	D2ASSERTMSG(ptDrlgLevel->nLevelId == LEVEL_ID_ACT5_BARRICADE_1, "ptDrlgLevel->eLevelId == LEVEL_ID_ACT5_BARRICADE_1");
	ptLevelData = ptDrlgLevel->field_38.pOutdoor;
#line 626
	D2ASSERT(ptLevelData);
	ptPresetDef = (PTLVLPRESTTXT)D2CommonLvlTblsGetPrest(880);
#line 630
	D2ASSERT(ptPresetDef);
	nX = ptLevelData->tCellRect.nSizeTileX - ptPresetDef->SizeX / 8;
	nY = ptLevelData->tCellRect.nSizeTileY - ptPresetDef->SizeY / 8;
	OutdoorsStampPreset(ptDrlgLevel, nX, nY, 880, -1, FALSE);
	OutdoorsStampPreset(ptDrlgLevel, nX, nY - 2, 896, -1, FALSE);
}

static __inline void sBuildSiege(DRLGLEVEL *ptDrlgLevel)
{
	OUTDOORINFO *ptLevelData;
	PTLVLPRESTTXT ptPresetDef;
	int nSize;
	int nX;
	int i;

	ptLevelData = ptDrlgLevel->field_38.pOutdoor;
#line 649
	D2ASSERT(ptLevelData);
	ptPresetDef = (PTLVLPRESTTXT)D2CommonLvlTblsGetPrest(865);
#line 652
	D2ASSERT(ptPresetDef);
	nSize = ptPresetDef->SizeX / 8;
	nX = ptLevelData->tCellRect.nSizeTileX - nSize;
	for (i = 0; i < 15; i++)
	{
#line 659
		D2ASSERTMSG(nX >= 0, "Siege Level is the wrong size");
		OutdoorsStampPreset(ptDrlgLevel, nX, 0, 865 + i, 0, FALSE);
		nX -= nSize;
	}
}

static __inline void sStampOutline(DRLGLEVEL *ptLevel)
{
	OUTDOORINFO *ptOutdoor;
	DRLGVERTEX *ptVertex;
	DRLGVERTEX *ptNext;
	int nColumn;
	int nDX;
	int nDY;
	int nNextDX;
	int nNextDY;
	int nAbsX;
	int nAbsY;
	int nNextX;
	int nNextY;
	int nDef;
	int x;
	int y;

	ptOutdoor = ptLevel->field_38.pOutdoor;
	ptVertex = ptOutdoor->ptOutline;
	ptNext = ptVertex->ptNext;
	nColumn = OutSiegeGetBorderColumn(ptLevel);
	do
	{
		DrlgVerGetStep(ptVertex, &nDX, &nDY);
		DrlgVerGetStep(ptNext, &nNextDX, &nNextDY);
		nAbsX = nDX >= 0 ? nDX : -nDX;
		nAbsY = nDY >= 0 ? nDY : -nDY;
		x = ptVertex->nX & ~1;
		y = ptVertex->nY & ~1;
		nNextX = ptNext->nX & ~1;
		nNextY = ptNext->nY & ~1;
		nDef = OutdoorsGetEdgeDef(nDX, nDY, nColumn);
		if (!(ptVertex->dwFlags & 2))
		{
			while (x != nNextX || y != nNextY)
			{
				x += nDX * 2;
				y += nDY * 2;
				OutdoorsStampPreset(ptLevel, x, y, nDef, -1, FALSE);
				DrlgGridApply(&ptOutdoor->tCellFlagGrid, x, y, 1, 0);
			}
		}
		if (ptVertex->dwFlags & 1)
		{
			x = (max(ptVertex->nX, ptNext->nX) - nAbsX * 4) & ~1;
			y = (max(ptVertex->nY, ptNext->nY) - nAbsY * 4) & ~1;
			DrlgGridApply(&ptOutdoor->tCellFlagGrid, x, y, 1024, 0);
			DrlgGridApply(&ptOutdoor->tCellFlagGrid, x + nAbsX * 2, y + nAbsY * 2, 1024, 0);
		}
		nDef = OutdoorsGetCornerDef(nDX * 2, nDY * 2, nNextDX * 2, nNextDY * 2, nColumn);
		if (nDef)
		{
			OutdoorsStampPreset(ptLevel, nNextX, nNextY, nDef, -1, FALSE);
			DrlgGridApply(&ptOutdoor->tCellFlagGrid, nNextX, nNextY, 1, 0);
		}
		ptVertex = ptNext;
		ptNext = ptNext->ptNext;
	}
	while (ptVertex != ptOutdoor->ptOutline);
	if (ptLevel->nLevelId == 111)
		sMarkSiegeGate(ptLevel);
}

static __inline void sStampInnerLine(DRLGLEVEL *ptLevel)
{
	OUTDOORINFO *ptOutdoor;
	BOOL fTundra;
	int nRight;
	int nBottom;
	int nOuterDef;
	int nInnerDef;
	int nDef;
	int x;
	int y;

	ptOutdoor = ptLevel->field_38.pOutdoor;
	nRight = ptOutdoor->tCellRect.nSizeTileX - 2;
	nBottom = ptOutdoor->tCellRect.nSizeTileY - 2;
	x = nRight;
	y = 0;
	fTundra = ptLevel->nLevelId == 117;
	nOuterDef = fTundra ? 957 : 881;
	nInnerDef = fTundra ? 969 : 893;
	while (x != 0 || y != nBottom)
	{
		nDef = DrlgGridGet(&ptOutdoor->tDefGrid, x, y);
		OutdoorsStampPreset(ptLevel, x, y, nDef - nOuterDef + nInnerDef, -1, FALSE);
		x += sgcanInnerSteps[nDef - nOuterDef][0] * 2;
		y += sgcanInnerSteps[nDef - nOuterDef][1] * 2;
	}
	OutdoorsStampPreset(ptLevel, nRight, 0, fTundra ? 982 : 906, -1, FALSE);
	OutdoorsStampPreset(ptLevel, 0, nBottom, fTundra ? 981 : 905, -1, FALSE);
}

void __fastcall OutSiegeGenerate(DRLGLEVEL *ptLevel)
{
	if (ptLevel->nLevelId == 110)
	{
		sBuildSiege(ptLevel);
		return;
	}
	OutdoorsMarkOutline(ptLevel);
	sStampOutline(ptLevel);
	sStampInnerLine(ptLevel);
	sPlaceEdgeGates(ptLevel);
	sPlaceWarps(ptLevel);
	if (ptLevel->nLevelId == 111)
		sPlaceSiegeEnd(ptLevel);
	sRunSiegeSub(ptLevel);
	sPlacePrisons(ptLevel);
	sPlaceChart(ptLevel);
}
