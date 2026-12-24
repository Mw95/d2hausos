/* The statement logic of the functions that load the COFs and picture sets, the overlay functions and the functions that draw units, their shadows, colours, overlays and sets and GfxUnitLoadSetAhead follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\ENGINE\\Gfx.cpp"
#define UnitTestFlags_IN_FILE
#define DataTblsGetMonStats2_IN_FILE
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "D2Macros.h"
#include "UNIT/UnitRead.h"
#include "Engine.h"

static __inline BOOL GfxMonsterHasMode(int nClass, int nMode)
{
	PTMONSTATS2TXT ptMonStats2;

	ptMonStats2 = MonStatsGetMonStats2(nClass);
	if (ptMonStats2 == NULL)
		return FALSE;
	return ptMonStats2->abModes[nMode >> 3] & gdwBitMasks[nMode & 7];
}

static DWORD sgadwPlayerSetModes[8] = { 5, 6, 1, 2, 3, 7, 10, 4 };
static DWORD sgdwNumPlayerSetModes = 8;
static DWORD sgadwMonsterSetModes[15] = { 12, 0, 1, 2, 15, 4, 3, 5, 7, 6, 13, 8, 9, 10, 11 };
static DWORD sgdwNumMonsterSetModes = 15;
static char *sgapszCofFileNames[5] =
{
	"cmncof_a1.d2", "cmncof_a2.d2", "cmncof_a3.d2", "cmncof_a4.d2", "cmncof_a6.d2",
};
static DWORD sgadwModeCodePairs[2] = { 538994791, 13 };
static DWORD sgdwNumModeCodePairs = 1;
static GFXCOFHASH sgtPlayerCofHash = { 0 };
static GFXCLASSSETS sgatPlayerClassSets[7] = { 0 };
static GFXCOFHASH sgtActCofHash = { 0 };
static GFXCLASSSETS *sgptMonsterClassSets = NULL;
static BYTE sgabLifeColors[4] = { 0 };
DWORD sgdwNearSetsTick = 0;
static DWORD sgdwGfxMemory = 0;
static DWORD sgdwCofMemory = 0;
static DWORD sgdwCofMemoryMax = 0;
static DWORD sgdwLevelSets = 0;
static BOOL sgfUnitDrawColorsMade = 0;
DWORD sgdwNeedPlayDisc = 0;
BYTE sgbGfxUnused10179580 = 0;   /* STAND-IN: dead data */
static void __fastcall GfxUnitUpdateStateOverlayTurn(UNIT *ptUnit, GFXINFO *ptGfxInfo, GFXOVERLAY *ptOverlay);
static void __fastcall GfxUnitRemoveOverlay(UNIT *ptUnit, GFXOVERLAY *ptOverlay);
static __inline GFXCOFDATA *__fastcall GfxLoadCofFile(GFXCOFHASH *ptHash, const char *pszFile);
static BOOL __fastcall GfxUnitRemoveCofNode(UNIT *ptUnit, GFXCOFDATA *ptCofData);
static __inline void GfxMonsterLoadModeSet(UNIT *ptUnit, DWORD dwMode);
static BOOL __fastcall GfxMonsterLoadSet(UNIT *hUnit, DWORD dwMode);
static BOOL __fastcall GfxObjectLoadSet(UNIT *hUnit, DWORD dwMode);
void __fastcall GfxUnitFreeCofNodes(UNIT *ptUnit);
static BYTE __fastcall GfxUnitGetDrawColor(UNIT *ptUnit);
static void __fastcall GfxUnitDrawOverlays(UNIT *ptUnit, DWORD dwLight, BOOL fPreDraw, int nX, int nY, BOOL fPerspectiveOff);
void __fastcall GfxFreePlayerCofTable(void);
static inline void __fastcall GfxLoadNearSetsAhead(DWORD dwArg);
#define MAX_COFDATA_FILENAME		8
static inline void GfxPlayerSet(UNIT *hUnit, DWORD dwMode);
BOOL __fastcall GfxUnitHasOverlay(UNIT *ptUnit, DWORD dwOverlay)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlayCurr;

#line 492
	D2ASSERT(ptGfxInfo);
	for (ptOverlayCurr = ptGfxInfo->ptOverlay; ptOverlayCurr != NULL; ptOverlayCurr = ptOverlayCurr->ptNext)
	{
		if ((DWORD)ptOverlayCurr->eClass == dwOverlay)
			return TRUE;
	}
	return FALSE;
}

void __fastcall GfxUnitSetTimedOverlayCount(UNIT *ptUnit, int eClass, int nCount)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlayCurr;

#line 512
	D2ASSERT(ptGfxInfo);
	for (ptOverlayCurr = ptGfxInfo->ptOverlay; ptOverlayCurr != NULL; ptOverlayCurr = ptOverlayCurr->ptNext)
	{
		if (ptOverlayCurr->eClass == eClass)
		{
#line 608
			D2ASSERT(ptOverlayCurr->eType == OVERLAY_TIMED);
			ptOverlayCurr->field_08 = nCount;
		}
	}
}

void __fastcall GfxDrawOverlayAt(UNIT *ptUnit, int nOverlay, int nX, int nY)
{
	D2CELCONTEXT tCelContext;
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlay;
	PTOVERLAYTXT ptOverlayTxt;
	DWORD dwOut;
	int nFrame;
	int nPass;
	BOOL fDraw;

	if (ptGfxInfo == NULL)
		return;
	ptOverlay = ptGfxInfo->ptOverlay;
	if (ptOverlay == NULL)
		return;
	for (nPass = 0; nPass < 2; nPass++)
	{
		for (; ptOverlay != NULL; ptOverlay = ptOverlay->ptNext)
		{
			fDraw = TRUE;
			if (ptOverlay->dwPreDraw != 0 && nPass == 0)
				fDraw = FALSE;
			if (ptOverlay->dwPreDraw == 0 && nPass != 0)
				fDraw = FALSE;
			if (ptOverlay->eType == 6 && ptOverlay->field_08 == 0)
				fDraw = FALSE;
			if (ptOverlay->eType == 8 && ptOverlay->dwShown == 0)
				fDraw = FALSE;
			if (ptOverlay->eClass == nOverlay && fDraw != FALSE)
			{
				nFrame = ptOverlay->nAnimPos >> 8;
				ptOverlayTxt = DataTblsGetOverlay(ptOverlay->eClass);
				if (ptOverlayTxt == NULL)
					return;
				memset(&tCelContext, 0, sizeof(tCelContext));
				tCelContext.dwOverlayClass = nOverlay;
				if (GFXUTILUnitGetCelContext(&tCelContext, NULL, 0, UnitGetPathFlagByte(ptUnit), nFrame, &dwOut, 1, -1) == 0)
					return;
				if (nFrame < ptOverlay->nAnimLength >> 8)
					D2GfxScaleDrawCel(&tCelContext, ptOverlay->dwXoffset + nX, ptOverlay->dwYoffset + nY, -128, ptOverlayTxt->Trans, NULL);
			}
		}
	}
}

void __fastcall GfxUnitUpdateOverlays(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlay;
	DWORD dwTick;
	BOOL fEnd;
	int nFirst;
	int nSecond;
	int nState;
	int nRest;

#line 768
	D2ASSERT(ptGfxInfo);
	dwTick = GetTickCount();
	for (;;)
	{
		for (ptOverlay = ptGfxInfo->ptOverlay; ptOverlay != NULL; ptOverlay = ptOverlay->ptNext)
		{
			if (ptOverlay->dwUpdateTick != dwTick)
				break;
		}
		if (ptOverlay == NULL)
			return;
		ptOverlay->dwUpdateTick = dwTick;
		fEnd = FALSE;
		switch (ptOverlay->eType)
		{
		case 0:
			if (UnitGetShownMode(ptUnit) != ptOverlay->field_08)
				fEnd = TRUE;
			break;
		case 2:
			if (ptOverlay->field_08 == 0)
				fEnd = TRUE;
			break;
		case 1:
			nFirst = ptOverlay->field_08;
			if (nFirst == 0)
				fEnd = TRUE;
			ptOverlay->field_08 = nFirst - 1;
			break;
		case 6:
			if (ptOverlay->field_08 == 0)
			{
				if (GetTickCount() - ptOverlay->dwLoopEndTick < ptOverlay->dwLoopWaitTime)
					continue;
				ptOverlay->field_08 = 1;
			}
			break;
		case 8:
			if (StatsGetState(ptUnit, ptOverlay->nState) == 0)
				fEnd = TRUE;
			else if (ptOverlay->dwShown != 0)
			{
				if (ptOverlay->field_08 >= 50)
					GfxUnitUpdateStateOverlayTurn(ptUnit, ptGfxInfo, ptOverlay);
				else
					ptOverlay->field_08++;
			}
			break;
		}
		if (fEnd != FALSE)
		{
			GfxUnitRemoveOverlay(ptUnit, ptOverlay);
			continue;
		}
		ptOverlay->nAnimPos += ptOverlay->nAnimRate;
		if (ptOverlay->nAnimPos < ptOverlay->nAnimLength)
			continue;
		switch (ptOverlay->eType)
		{
		default:
			break;
		case 5:
			ptOverlay->nAnimRate = 0;
			ptOverlay->nAnimPos = ptOverlay->nAnimLength - 1;
			ptOverlay->field_08 = 1;
			break;
		case 2:
			ptOverlay->field_08 = 0;
			break;
		case 4:
			nFirst = ptOverlay->field_08;
			nSecond = ptOverlay->nSecondClass;
			GfxUnitRemoveOverlay(ptUnit, ptOverlay);
			if (nFirst != -1)
				GfxUnitAddOverlay(ptUnit, nFirst, 3, 0, 0, 0, 0, 0);
			if (nSecond != -1)
				GfxUnitAddOverlay(ptUnit, nSecond, 3, 0, 0, 0, 0, 0);
			break;
		case 9:
			nSecond = ptOverlay->nSecondClass;
			nFirst = ptOverlay->field_08;
			nState = ptOverlay->nNextState;
			GfxUnitRemoveOverlay(ptUnit, ptOverlay);
			if (StatsGetState(ptUnit, nState) == 0)
				break;
			if (nFirst != -1)
				GfxUnitAddOverlay(ptUnit, nFirst, 8, 0, nState, 0, 0, 0);
			if (nSecond != -1)
				GfxUnitAddOverlay(ptUnit, nSecond, 8, 0, nState, 0, 0, 0);
			break;
		case 1:
		case 3:
		case 8:
			ptOverlay->nAnimPos -= ptOverlay->nAnimLength;
			break;
		case 6:
			nRest = ptOverlay->nAnimPos - ptOverlay->nAnimLength;
			ptOverlay->field_08 = 0;
			ptOverlay->nAnimPos = nRest;
			ptOverlay->dwLoopEndTick = GetTickCount();
			break;
		case 7:
			GfxUnitRemoveOverlay(ptUnit, ptOverlay);
			GfxUnitAddOverlay(ptUnit, 140, 4, 0, 141, 142, 0, 0);
			break;
		}
	}
}

static void __fastcall GfxUnitUpdateStateOverlayTurn(UNIT *ptUnit, GFXINFO *ptGfxInfo, GFXOVERLAY *ptOverlay)
{
	int nState = ptOverlay->nState;
	BOOL fHas;
	GFXOVERLAY *ptCurr;
	int nNext;
	int nLowest;

	fHas = StatsGetState(ptUnit, nState);
	if (fHas != FALSE)
		StatsUnitSetActiveStateBit(ptUnit, nState, 0);
	if (StatsUnitTestOverlayGroup(ptUnit) == FALSE)
	{
		ptOverlay->field_08 = 0;
		if (fHas != FALSE)
			StatsUnitSetActiveStateBit(ptUnit, nState, 1);
	}
	if (fHas != FALSE)
		StatsUnitSetActiveStateBit(ptUnit, nState, 1);
	for (ptCurr = ptGfxInfo->ptOverlay; ptCurr != NULL; ptCurr = ptCurr->ptNext)
	{
		if (ptCurr->nState == nState && ptCurr->eType == 8)
		{
			ptCurr->dwShown = 0;
			ptCurr->field_08 = -1;
		}
	}
	nNext = 0;
	nLowest = 0;
	for (ptCurr = ptGfxInfo->ptOverlay; ptCurr != NULL; ptCurr = ptCurr->ptNext)
	{
		if (ptCurr->eType == 8)
		{
			if ((nNext == 0 || ptCurr->nState < nNext) && ptCurr->nState > nState)
				nNext = ptCurr->nState;
			if (nLowest == 0 || ptCurr->nState < nLowest)
				nLowest = ptCurr->nState;
		}
	}
	if (nNext == 0)
		nNext = nLowest;
	for (ptCurr = ptGfxInfo->ptOverlay; ptCurr != NULL; ptCurr = ptCurr->ptNext)
	{
		if (ptCurr->nState == nNext && ptCurr->eType == 8)
		{
			ptCurr->dwShown = 1;
			ptCurr->field_08 = 0;
		}
	}
}

static void __fastcall GfxUnitRemoveOverlay(UNIT *ptUnit, GFXOVERLAY *ptOverlay)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlayCurr;
	GFXOVERLAY *ptPrev;

#line 449
	D2ASSERT(ptGfxInfo);
	ptPrev = NULL;
	for (ptOverlayCurr = ptGfxInfo->ptOverlay; ptOverlayCurr != NULL; ptOverlayCurr = ptOverlayCurr->ptNext)
	{
		if (ptOverlayCurr == ptOverlay)
			break;
		ptPrev = ptOverlayCurr;
	}
	if (ptOverlayCurr == NULL)
		return;
	if (ptOverlayCurr->ptLight != NULL)
	{
		DLightMapDestroyLight(ptOverlayCurr->ptLight);
		ptOverlayCurr->ptLight = NULL;
	}
	if (ptPrev != NULL)
		ptPrev->ptNext = ptOverlayCurr->ptNext;
	else
		ptGfxInfo->ptOverlay = ptOverlayCurr->ptNext;
	if (ptOverlayCurr->eType == 8)
		GfxUnitUpdateStateOverlayTurn(ptUnit, ptGfxInfo, ptOverlayCurr);
#line 483
	D2FREE2(ptOverlayCurr);
}

BYTE * __fastcall GfxUnitFindCofData(UNIT *ptUnit, DWORD dwMode)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;

	if (ptGfxInfo == NULL)
		return NULL;
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode != NULL; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (ptUnitCofNode->dwMode == dwMode)
			return ptUnitCofNode->ptCofData->lpbData;
	}
	return NULL;
}

GFXCOFNODE * __fastcall GfxUnitFindCofNode(UNIT *ptUnit, DWORD dwWClassToken, DWORD dwMode)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;

#line 942
	D2ASSERT(ptGfxInfo);
	if (dwMode == 0xFFFFFFFF)
		dwMode = UnitGetShownMode(ptUnit);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode != NULL; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (ptUnitCofNode->dwMode == dwMode)
		{
			if (ptUnitCofNode->dwWClassToken == dwWClassToken)
				return ptUnitCofNode;
		}
	}
	return NULL;
}

static inline DWORD GfxCofHash(const char *pszFileName)
{
	DWORD dwHash;

#line 121
	D2ASSERT(strlen(pszFileName) < MAX_COFDATA_FILENAME);
	dwHash = SStrHash(pszFileName, 1, 0);
	return ((((((dwHash & 33488896) ^ (dwHash >> 8)) >> 8) ^ (dwHash & 130816)) >> 8) ^ (dwHash & 511));
}

static __inline void __fastcall GfxCofName(const char *pszPath, char *pszName)
{
	const char *psz;
	int nLength;
	int nPath;

	nPath = strlen(pszPath);
	if (pszPath[nPath - 4] == '.')
	{
		psz = &pszPath[nPath - 4];
		nLength = 0;
		while (*psz != '\\')
		{
			psz--;
			nLength++;
		}
		nLength--;
		psz++;
		strncpy(pszName, psz, nLength);
		pszName[nLength] = 0;
	}
}

static inline GFXCOFDATA *GfxCofFind(GFXCOFHASH *ptHash, const char *pszFileName)
{
	char szName[MAX_PATH] = {0};
	GFXCOFDATA *ptCofData;
	DWORD dwHash;

	GfxCofName(pszFileName, szName);
	_strlwr(szName);
	dwHash = GfxCofHash(szName);
	for (ptCofData = ptHash->aptCofData[dwHash]; ptCofData != NULL; ptCofData = ptCofData->ptNext)
	{
		if (((const DWORD *)szName)[0] == ((const DWORD *)ptCofData->szFileName)[0] && ((const DWORD *)szName)[1] == ((const DWORD *)ptCofData->szFileName)[1])
			return ptCofData;
	}
	return NULL;
}

GFXCOFNODE * __fastcall GfxUnitLoadCofNode(UNIT *ptUnit, DWORD dwWClassToken, DWORD dwMode)
{
	DWORD eType;
	int nClassId;
	int nShownMode;

	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nShownMode = UnitGetAnimMode(ptUnit);
#line 1280
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nShownMode, D2_THIS_FILE, __LINE__);
	if (dwMode == 0xFFFFFFFF)
		dwMode = nShownMode;
	if (eType == UNIT_MONSTER)
	{
		GfxMonsterLoadModeSet(ptUnit, dwMode);
		return GfxUnitFindCofNode(ptUnit, dwWClassToken, dwMode);
	}
	if (eType == UNIT_PLAYER)
	{
		GfxPlayerSet(ptUnit, dwMode);
		return GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	}
	if (eType == UNIT_OBJECT)
	{
		GfxObjectLoadSet(ptUnit, dwMode);
		return GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	}
	return NULL;
}

static inline BOOL GfxCofNodeMissing(UNIT *ptUnit, DWORD dwWClassToken, DWORD dwMode, BYTE **plpbData)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;

#line 1010
	D2ASSERT(ptGfxInfo);
	if (dwMode == 0xFFFFFFFF)
		dwMode = UnitGetShownMode(ptUnit);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode != NULL; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (ptUnitCofNode->dwMode == dwMode)
		{
			if (ptUnitCofNode->dwWClassToken == dwWClassToken)
				return FALSE;
			*plpbData = GfxUnitFindCofData(ptUnit, dwMode);
			if (GfxUnitRemoveCofNode(ptUnit, ptUnitCofNode->ptCofData) == FALSE)
			{
#line 1032
				D2ASSERT(0);
			}
			return TRUE;
		}
	}
	return TRUE;
}

static BYTE * __fastcall GfxUnitLoadCof(UNIT *ptUnit, BYTE **plpbData, DWORD dwMode)
{
	char szPath[MAX_PATH] = {0};
	DWORD dwWClassToken;
	GFXINFO *ptGfxInfo;
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFHASH *ptHash;
	GFXCOFDATA *ptCofData;

	dwWClassToken = 0;
	if (GFXUTILUnitHasSets(ptUnit) == FALSE)
		return NULL;
	COMPOSITGetCofNameForUnit(ptUnit, szPath, &dwWClassToken, 1, 1, UnitGetShownInventory(ptUnit, NULL), dwMode);
	if (szPath[0] == 0)
		return NULL;
	ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	if (ptGfxInfo == NULL)
		return NULL;
	if (GfxCofNodeMissing(ptUnit, dwWClassToken, dwMode, plpbData) != FALSE)
	{
#line 1078
		ptUnitCofNode = (GFXCOFNODE *)D2ALLOC2(sizeof(GFXCOFNODE));
		D2ASSERT(ptUnitCofNode);
		memset(ptUnitCofNode, 0, sizeof(GFXCOFNODE));
		ptHash = UnitGetShownType(ptUnit) == UNIT_PLAYER ? &sgtPlayerCofHash : &sgtActCofHash;
		ptCofData = GfxCofFind(ptHash, szPath);
		if (ptCofData == NULL)
		{
			ptCofData = GfxLoadCofFile(ptHash, szPath);
			if (ptCofData == NULL)
			{
				ErrorManagerLog("Could not add cof file: %s", szPath);
				return NULL;
			}
		}
		ptUnitCofNode->dwMode = dwMode;
		ptUnitCofNode->dwWClassToken = dwWClassToken;
		ptUnitCofNode->ptCofData = ptCofData;
		ptUnitCofNode->ptNext = ptGfxInfo->ptCofNode;
		ptGfxInfo->ptCofNode = ptUnitCofNode;
	}
	return GfxUnitFindCofData(ptUnit, dwMode);
}

static __inline GFXCOFDATA * __fastcall GfxLoadCofFile(GFXCOFHASH *ptHash, const char *pszFile)
{
	char szName[MAX_PATH] = {0};
	GFXCOFDATA *ptNewNode;
	GFXCOFHEADER *swapCofHeader;
	DWORD dwHash;

	GfxCofName(pszFile, szName);
	_strlwr(szName);
	if (GfxCofFind(ptHash, szName) == NULL)
	{
#line 219
		ptNewNode = (GFXCOFDATA *)D2ALLOC2(28);
		memset(ptNewNode, 0, 28);
		ptNewNode->dwFlags |= 1;
		strcpy(ptNewNode->szFileName, szName);
		ptNewNode->lpbData = (BYTE *)ArchiveAllocBufferAndRead(D2WinArchiveGetArchive(), pszFile, &ptNewNode->dwSize, D2_THIS_FILE, __LINE__);
		if (ptNewNode->lpbData != NULL)
		{
			swapCofHeader = (GFXCOFHEADER *)ptNewNode->lpbData;
#line 238
			D2ASSERT(swapCofHeader->bNumDirections <= 64);
			dwHash = GfxCofHash(szName);
			ptNewNode->ptNext = ptHash->aptCofData[dwHash];
			ptHash->aptCofData[dwHash] = ptNewNode;
			sgdwCofMemory += ptNewNode->dwSize + 28;
			return ptNewNode;
		}
	}
	return NULL;
}

static BOOL __fastcall GfxUnitRemoveCofNode(UNIT *ptUnit, GFXCOFDATA *ptCofData)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFNODE *ptPrev;
	GFXCOFNODE *ptNext;

#line 970
	D2ASSERT(ptGfxInfo);
	ptPrev = NULL;
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode != NULL; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (ptUnitCofNode->ptCofData == ptCofData)
		{
			ptNext = ptUnitCofNode->ptNext;
#line 978
			D2FREE2(ptUnitCofNode);
			if (ptPrev == NULL)
				ptGfxInfo->ptCofNode = ptNext;
			else
				ptPrev->ptNext = ptNext;
			return TRUE;
		}
		ptPrev = ptUnitCofNode;
	}
	return FALSE;
}

static __inline void GfxMonsterLoadModeSet(UNIT *ptUnit, DWORD dwMode)
{
	DWORD eType;
	int nClassId;
	int nShownMode;

	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nShownMode = UnitGetAnimMode(ptUnit);
#line 1175
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nShownMode, D2_THIS_FILE, __LINE__);
	if (dwMode == 14)
		dwMode = nShownMode;
	if (GfxMonsterHasMode(nClassId, dwMode) == FALSE)
		return;
	if (dwMode == 12)
	{
		GfxUnitFreeCofNodes(ptUnit);
		GfxUnitSetAllModesLoaded(ptUnit, 0);
		GfxMonsterLoadSet(ptUnit, 12);
	}
	else
	{
		if (dwMode == 14)
			dwMode = nShownMode;
		GfxMonsterLoadSet(ptUnit, dwMode);
	}
}

static BOOL __fastcall GfxMonsterLoadSet(UNIT *hUnit, DWORD dwMode)
{
	BYTE *lpbPrev;
	DWORD eType;
	int nClassId;
	int nShownMode;
	char szMessage[256];

	eType = EngineReadType(hUnit);
	nClassId = EngineReadClassId(hUnit);
	nShownMode = UnitGetAnimMode(hUnit);
#line 1124
	SkillsClearFlagIfMatched(hUnit, &eType, &nClassId, &nShownMode, D2_THIS_FILE, __LINE__);
	if (GfxMonsterHasMode(nClassId, dwMode) != FALSE)
	{
		if (GFXUTILUnitGetModeLoaded(hUnit, dwMode) != 0)
			return FALSE;
		if (GfxUnitLoadCof(hUnit, &lpbPrev, dwMode) == FALSE)
			return FALSE;
		GFXUTILUnitSetModeLoaded(hUnit, dwMode, 1);
		return TRUE;
	}
#line 1158
	D2FATAL(DataArraysSprintf(szMessage, "[GFX.CPP] Mode (%i) is not used by monster (%i)", dwMode, nClassId));
	return FALSE;
}

static BOOL __fastcall GfxObjectLoadSet(UNIT *hUnit, DWORD dwMode)
{
	OBJECTSTXT *ptStats;
	BYTE *lpbCofData;
	BYTE *lpbPrev;
	DWORD eType;
	int nClassId;
	int nShownMode;
	char szMessage[256];

	eType = EngineReadType(hUnit);
	nClassId = EngineReadClassId(hUnit);
	nShownMode = UnitGetAnimMode(hUnit);
#line 1213
	SkillsClearFlagIfMatched(hUnit, &eType, &nClassId, &nShownMode, D2_THIS_FILE, __LINE__);
	ptStats = ObjTblsGetObject(nClassId);
#line 1217
	D2ASSERT(ptStats);
	if (ptStats->Mode[dwMode] == 1)
	{
		if (GFXUTILUnitGetModeLoaded(hUnit, dwMode) != 0)
			return FALSE;
		lpbCofData = GfxUnitLoadCof(hUnit, &lpbPrev, dwMode);
#line 1235
		D2ASSERT(lpbCofData);
		GFXUTILUnitSetModeLoaded(hUnit, dwMode, 1);
		return TRUE;
	}
#line 1243
	D2FATAL(DataArraysSprintf(szMessage, "[GFX.CPP] Mode (%i) is not used by object (%i)", dwMode, nClassId));
	return FALSE;
}

static inline void GfxPlayerSet(UNIT *hUnit, DWORD dwMode)
{
	BYTE *lpbPrev = NULL;
	BYTE *lpbCofData;

	lpbCofData = GfxUnitLoadCof(hUnit, &lpbPrev, dwMode);
	if (lpbCofData != NULL)
		GFXUTILUnitSetModeLoaded(hUnit, dwMode, 1);
}

void __fastcall GfxInit(DWORD dwBytes)
{
	DWORD dwSize;

	sgdwNearSetsTick = 0;
	sgdwCofMemoryMax = dwBytes;
	memset(&sgtPlayerCofHash, 0, sizeof(sgtPlayerCofHash));
	memset(&sgtActCofHash, 0, sizeof(sgtActCofHash));
	memset(sgatPlayerClassSets, 0, sizeof(sgatPlayerClassSets));
	dwSize = sgptDataTables->nMonsterStats * sizeof(GFXCLASSSETS);
#line 2009
	sgptMonsterClassSets = (GFXCLASSSETS *)ErrorManagerPoolAlloc(0, dwSize, D2_THIS_FILE, __LINE__, 0);
	memset(sgptMonsterClassSets, 0, dwSize);
	sgdwNeedPlayDisc = D2WinArchiveNeedPlayDisc();
	GFXUTILInitTokenCodes();
}

static void __fastcall GfxLoadCofTable(GFXCOFHASH *ptHash, const char *pszFile)
{
	GFXCOFDATA *ptCofData;
	GFXCOFHEADER *swapCofHeader;
	BYTE *lpb;
	DWORD dwLeft;
	DWORD dwHash;

	if (ptHash->fLoaded != FALSE)
		return;
	ptHash->lpbFileData = (BYTE *)ArchiveAllocBufferAndRead(D2WinArchiveGetArchive(),
#line 269
		pszFile, &ptHash->dwFileSize, D2_THIS_FILE, __LINE__);
	D2ASSERT(ptHash->lpbFileData);
	lpb = ptHash->lpbFileData;
	dwLeft = ptHash->dwFileSize;
	sgdwCofMemory += dwLeft;
	while (dwLeft != 0)
	{
		ptCofData = (GFXCOFDATA *)lpb;
		if (ptCofData->dwFlags != 0)
			ptCofData->dwFlags = 0;
		swapCofHeader = (GFXCOFHEADER *)(lpb + sizeof(GFXCOFDATA));
#line 296
		D2ASSERT(swapCofHeader->bNumDirections <= 64);
		lpb += sizeof(GFXCOFDATA);
		ptCofData->lpbData = lpb;
		dwHash = GfxCofHash(ptCofData->szFileName);
		ptCofData->ptNext = ptHash->aptCofData[dwHash];
		ptHash->aptCofData[dwHash] = ptCofData;
		lpb += ptCofData->dwSize;
		dwLeft -= sizeof(GFXCOFDATA) + ptCofData->dwSize;
	}
	ptHash->fLoaded = TRUE;
}

void __fastcall GfxShutdown(void)
{
	GfxFreePlayerCofTable();
	GfxFreeActCofTable();
	if (sgptMonsterClassSets != NULL)
	{
#line 2033
		ErrorManagerPoolFree(0, sgptMonsterClassSets, D2_THIS_FILE, __LINE__, 0);
		sgptMonsterClassSets = NULL;
	}
}

DWORD __fastcall GfxCreateUnitInfo(void)
{
	GFXINFO *ptGfxInfo;
	DWORD *pdw;
	int i;

	ptGfxInfo = (GFXINFO *)D2ALLOC2(sizeof(GFXINFO));
	D2ASSERT(ptGfxInfo);
	pdw = (DWORD *)ptGfxInfo;
	for (i = 0; i < 15; i++)
		pdw[i] = 0;
	ptGfxInfo->dwFirstShift = 2;
	ptGfxInfo->dwShift = 2;
	return (DWORD)ptGfxInfo;
}

static __inline void GfxFreeOverlays(GFXINFO *ptGfxInfo)
{
	GFXOVERLAY *ptOverlay;
	GFXOVERLAY *ptNext;

	for (ptOverlay = ptGfxInfo->ptOverlay; ptOverlay != NULL; ptOverlay = ptNext)
	{
		ptNext = ptOverlay->ptNext;
		if (ptOverlay->ptLight != NULL)
			DLightMapDestroyLight(ptOverlay->ptLight);
#line 1676
		D2FREE2(ptOverlay);
	}
}

void __fastcall GfxDestroyUnitInfo(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFNODE *ptNext;

#line 2060
	D2ASSERT(ptGfxInfo);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode != NULL; ptUnitCofNode = ptNext)
	{
		ptNext = ptUnitCofNode->ptNext;
#line 2066
		D2FREE2(ptUnitCofNode);
	}
	GfxFreeOverlays(ptGfxInfo);
#line 2072
	D2FREE2(ptGfxInfo);
}

void __fastcall GfxUnitFreeCofNodes(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFNODE *ptNext;

#line 2082
	D2ASSERT(ptGfxInfo);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode != NULL; ptUnitCofNode = ptNext)
	{
		ptNext = ptUnitCofNode->ptNext;
#line 2088
		D2FREE2(ptUnitCofNode);
	}
	ptGfxInfo->ptCofNode = NULL;
}

void __fastcall GfxUnitFreeCofNodesKeepDeath(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFNODE *ptNext;
	GFXCOFNODE *ptPrev;

#line 2101
	D2ASSERT(ptGfxInfo);
	ptPrev = NULL;
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode != NULL; ptUnitCofNode = ptNext)
	{
		ptNext = ptUnitCofNode->ptNext;
		if (ptUnitCofNode->dwMode == 0 || ptUnitCofNode->dwMode == 17)
		{
			ptPrev = ptUnitCofNode;
			continue;
		}
		D2FREE2(ptUnitCofNode);
		if (ptPrev == NULL)
			ptGfxInfo->ptCofNode = ptNext;
		else
			ptPrev->ptNext = ptNext;
	}
}

static inline void GfxSplitX(int *pnX)
{
	switch (ScrollGetSplit())
	{
	case 1:
		*pnX -= gnScreenWidth / 4;
		break;
	case 2:
		*pnX += gnScreenWidth / 4;
		break;
	}
}

static __inline DWORD UnitHasNoShadow(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	return (ptUnit->dwFlags0 >> 5) & 1;
}

BOOL __fastcall GfxUnitDrawShadowCel(UNIT *ptUnit)
{
	D2CELCONTEXT tCelContext;
	DWORD eType;
	int nClassId;
	int nMode;
	DWORD dwOut;
	DWORD dwCount;
	DWORD dwFrame;
	BOOL fPerspective;
	int nXOffset;
	int nYOffset;
	int nX;
	int nY;
	OBJECTSTXT *ptStats;
	BYTE bDirection;

	if (UnitHasNoShadow(ptUnit) != 0 || StatsGetState(ptUnit, 146) != 0)
		return FALSE;
	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 2151
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	fPerspective = D2GfxGetPerspective();
	nXOffset = 0;
	nYOffset = 0;
	if (eType == UNIT_OBJECT)
	{
		ptStats = ObjTblsGetObject(nClassId);
#line 2162
		D2ASSERT(ptStats);
		if (ptStats->Draw == 0 || ptStats->BlocksLight[nMode] == 0)
			return FALSE;
		nXOffset = ptStats->Xoffset;
		nYOffset = ptStats->Yoffset;
	}
	nX = nXOffset - ScrollGetOffsetX() + ParticleGetAcrossWhole(ptUnit) + (int)UnitGetScreenX(ptUnit);
	nY = nYOffset - ScrollGetOffsetY() + ParticleGetDownWhole(ptUnit) + (int)UnitGetScreenY(ptUnit);
	if (fPerspective != FALSE)
	{
		GfxSplitX(&nX);
		nY += 16;
	}
	if (GfxUnitTestOnScreen(ptUnit, nX, nY, 0, TRUE) == FALSE)
		return FALSE;
	bDirection = UnitGetPathFlagByte(ptUnit);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, bDirection, dwFrame, &dwOut, 1, 0xFFFFFFFF) == 0)
		return FALSE;
	D2GfxScaleDrawSpriteShadow(&tCelContext, nX, nY);
	return TRUE;
}

BOOL __fastcall GfxUnitDrawShadow(UNIT *ptUnit)
{
	D2CELCONTEXT tCelContext;
	DWORD eType;
	int nClassId;
	int nMode;
	DWORD dwIndex;
	DWORD dwOut;
	DWORD dwNumFrames;
	DWORD dwCount;
	DWORD dwDirectionIndex;
	int nMax;
	DWORD dwDirection;
	DWORD dwFrame;
	BOOL fOption;
	BOOL fSwitched;
	BOOL fPerspective;
	int nX;
	int nY;
	int nDrawX;
	int nDrawY;
	int nHalf;
	int nTileX;
	int nTileY;
	DWORD dwWClassToken;
	BYTE *lpbCofData;
	GFXCOFHEADER *ptCofHeader;
	BYTE *lpbCompByte;
	int eComponent;
	DWORD i;
	OBJECTSTXT *ptStats;

	if (UnitHasNoShadow(ptUnit) != 0 || StatsGetState(ptUnit, 146) != 0)
		return FALSE;
	if (GFXUTILUnitHasSets(ptUnit) == FALSE)
	{
		GfxUnitDrawShadowCel(ptUnit);
		return TRUE;
	}
	fSwitched = FALSE;
	fOption = D2GfxGetPerspectiveAllowed();
	if (fOption != FALSE && D2GfxGetPerspective() != FALSE && ptUnit == UnitGetPlayer() && UnitGetShownType(ptUnit) == UNIT_PLAYER)
	{
		D2GfxSetPerspectiveAllowed(FALSE);
		fSwitched = TRUE;
	}
	fPerspective = D2GfxGetPerspective();
	if (fPerspective != FALSE)
	{
		nHalf = ParticleGetUp(ptUnit) / 2;
		nTileX = UnitGetXFixed(ptUnit) - nHalf;
		nTileY = UnitGetYFixed(ptUnit) - nHalf;
		if (D2GfxScaleTestPerspectiveRange(nTileX, nTileY) == FALSE)
		{
			if (fSwitched != FALSE)
				D2GfxSetPerspectiveAllowed(fOption);
			return FALSE;
		}
		D2GfxScaleProjectPoint(nTileX, nTileY, 0, &nX, &nY);
		nX += ScrollGetOffsetX();
		nY += ScrollGetOffsetY() + 16;
	}
	else
	{
		nHalf = ParticleGetScreenHeight(ptUnit) / 2;
		nX = UnitGetScreenX(ptUnit) + nHalf;
		nY = UnitGetScreenY(ptUnit) + nHalf;
	}
	if (fSwitched != FALSE)
		nY -= 8;
	nX += ParticleGetScreenX(ptUnit);
	nY += ParticleGetScreenY(ptUnit);
	nDrawX = nX - ScrollGetOffsetX() - 2;
	nDrawY = nY - ScrollGetOffsetY();
	if (UnitGetType(ptUnit) == UNIT_OBJECT)
	{
		ptStats = ObjTblsGetObject(UnitGetClass(ptUnit));
		nDrawX += ptStats->Xoffset;
		nDrawY += ptStats->Yoffset;
	}
	if (fPerspective != FALSE)
		GfxSplitX(&nDrawX);
	if (GfxUnitTestOnScreen(ptUnit, nDrawX, nDrawY, 0, TRUE) == FALSE)
	{
		if (fSwitched != FALSE)
			D2GfxSetPerspectiveAllowed(fOption);
		return FALSE;
	}
	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 2334
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	dwWClassToken = COMPOSITGetUnitWeaponClass(ptUnit, UnitGetShownInventory(ptUnit, NULL), &dwIndex, nMode, 0);
	if (GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF) == NULL && GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF) == NULL)
		return FALSE;
	lpbCofData = GfxUnitFindCofData(ptUnit, nMode);
	if (lpbCofData == NULL)
	{
#line 2359
		ErrorManagerLog("Unable to get cof file for unit type:%d  class:%d  mode:%d in file:%s  line:%d", eType, nClassId, nMode, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
	dwDirection = UnitGetPathFlagByte(ptUnit);
	GFXUTILUnitFindFrame(ptUnit, eType, nClassId, nMode, &dwDirection, &dwDirectionIndex, &dwNumFrames, ptCofHeader->bNumDirections, TRUE);
	lpbCompByte = GFXUTILCofGetFrameComponents(lpbCofData, dwDirectionIndex, dwFrame);
#line 2372
	D2ASSERT(lpbCompByte);
	nMax = 0;
	if (GFXUTILUnitCountComponentCels(ptUnit, ptCofHeader, lpbCompByte, &nMax, dwDirection, dwFrame) <= 0)
	{
		if (fSwitched != FALSE)
			D2GfxSetPerspectiveAllowed(fOption);
		return FALSE;
	}
	for (i = 0; i < ptCofHeader->bNumLayers; i++)
	{
		eComponent = lpbCompByte[i];
#line 2390
		D2ASSERT(eComponent < NUM_COMPONENTS);
		if (GFXUTILCofTestLayerShadow(lpbCofData, eComponent) == 0)
			continue;
		memset(&tCelContext, 0, sizeof(tCelContext));
		if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, dwDirection, dwFrame, &dwOut, eComponent, 0xFFFFFFFF) != 0)
			D2GfxScaleDrawSpriteShadow(&tCelContext, nDrawX, nDrawY);
	}
	if (fSwitched != FALSE)
		D2GfxSetPerspectiveAllowed(fOption);
	return TRUE;
}

BOOL __fastcall GfxUnitDrawColorCel(UNIT *ptUnit)
{
	D2CELCONTEXT tCelContext;
	DWORD eType;
	int nClassId;
	int nMode;
	DWORD dwOut;
	DWORD dwCount;
	DWORD dwFrame;
	int nXOffset = 0;
	int nYOffset = 0;
	BOOL fPerspective;
	OBJECTSTXT *ptStats;
	int nX;
	int nY;
	BYTE bDirection;
	BYTE bColor;

	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 2476
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	fPerspective = D2GfxGetPerspective();
	if (eType == UNIT_OBJECT)
	{
		ptStats = ObjTblsGetObject(nClassId);
#line 2484
		D2ASSERT(ptStats);
		if (ptStats->Draw == 0 || ptStats->BlocksLight[nMode] == 0)
			return FALSE;
		nXOffset = ptStats->Xoffset;
		nYOffset = ptStats->Yoffset;
	}
	nX = nXOffset - ScrollGetOffsetX() + UnitGetScreenX(ptUnit);
	nY = nYOffset - ScrollGetOffsetY() + UnitGetScreenY(ptUnit);
	if (fPerspective != FALSE)
		GfxSplitX(&nX);
	if (GfxUnitTestOnScreen(ptUnit, nX, nY, 0, FALSE) == FALSE)
		return FALSE;
	bColor = GfxUnitGetDrawColor(ptUnit);
	bDirection = UnitGetPathFlagByte(ptUnit);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, bDirection, dwFrame, &dwOut, 1, 0xFFFFFFFF) == 0)
		return FALSE;
	D2GfxWindowDrawCelOutline(&tCelContext, nX, nY, bColor);
	return TRUE;
}

static BYTE __fastcall GfxUnitGetDrawColor(UNIT *ptUnit)
{
	DWORD eType;
	int nClassId;
	int nMode;
	MONSTATS *ptMonStats;
	int nMaxLife;
	int nPercent;

	if (sgfUnitDrawColorsMade == FALSE)
	{
		sgabLifeColors[0] = D2WinPaletteGetColor(0, 192, 0);
		sgabLifeColors[1] = D2WinPaletteGetColor(224, 224, 0);
		sgabLifeColors[2] = D2WinPaletteGetColor(224, 0, 0);
		sgabLifeColors[3] = D2WinPaletteGetColor(0, 0, 192);
		sgfUnitDrawColorsMade = TRUE;
	}
	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 2439
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	if (eType == UNIT_MONSTER)
	{
		ptMonStats = DataTblsGetMonStats(nClassId);
		if (ptMonStats->abFlags[MONSTATS_FLAG_interact >> 3] & gdwBitMasks[MONSTATS_FLAG_interact & 7])
			return sgabLifeColors[3];
		nMaxLife = StatsUnitCalcMaxHp(ptUnit);
		if (nMaxLife != 0)
		{
			nPercent = 100 * StatsUnitGetValue(ptUnit, 6, 0) / nMaxLife;
			if (nPercent < 33)
				return sgabLifeColors[2];
			if (nPercent < 66)
				return sgabLifeColors[1];
		}
	}
	return sgabLifeColors[0];
}

BOOL __fastcall GfxUnitDrawColor(UNIT *ptUnit)
{
	D2CELCONTEXT tCelContext;
	DWORD eType;
	int nClassId;
	int nMode;
	DWORD dwNumFrames;
	DWORD dwIndex;
	DWORD dwCount;
	int nMax;
	DWORD dwDirectionIndex;
	DWORD dwDirection;
	DWORD dwFrame;
	int nX;
	int nY;
	BOOL fPerspective = D2GfxGetPerspective();
	int nHeight;
	BYTE bColor;
	DWORD dwWClassToken;
	BYTE *lpbCofData;
	GFXCOFHEADER *ptCofHeader;
	BYTE *lpbCompByte;
	int eComponent;
	DWORD i;

	if (ptUnit == NULL || (int)ptUnit->eType < UNIT_PLAYER || (int)ptUnit->eType > UNIT_OBJECT)
	{
		GfxUnitDrawColorCel(ptUnit);
		return TRUE;
	}
	if (fPerspective != FALSE)
	{
		nHeight = ParticleGetScreenHeight(ptUnit);
		D2GfxScaleProjectPoint(UnitGetXFixed(ptUnit), UnitGetYFixed(ptUnit), nHeight, &nX, &nY);
		GfxSplitX(&nX);
		nY += 16;
		nX += ParticleGetScreenX(ptUnit);
		nY += ParticleGetScreenY(ptUnit);
	}
	else
	{
		nX = UnitGetScreenX(ptUnit) - ScrollGetOffsetX() + ParticleGetScreenX(ptUnit);
		nY = UnitGetScreenY(ptUnit) - ScrollGetOffsetY() + ParticleGetScreenY(ptUnit);
		nY += ParticleGetScreenHeight(ptUnit);
	}
	if (GfxUnitTestOnScreen(ptUnit, nX, nY, 0, FALSE) == FALSE)
		return FALSE;
	bColor = GfxUnitGetDrawColor(ptUnit);
	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 2597
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	dwDirection = UnitGetPathFlagByte(ptUnit);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	dwWClassToken = COMPOSITGetUnitWeaponClass(ptUnit, UnitGetShownInventory(ptUnit, NULL), &dwIndex, nMode, 0);
	if (GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF) == NULL && GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF) == NULL)
		return FALSE;
	lpbCofData = GfxUnitFindCofData(ptUnit, nMode);
	if (lpbCofData == NULL)
	{
#line 2622
		ErrorManagerLog("Unable to get cof file for unit type:%d  class:%d  mode:%d in file:%s  line:%d", eType, nClassId, nMode, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
	GFXUTILUnitFindFrame(ptUnit, eType, nClassId, nMode, &dwDirection, &dwDirectionIndex, &dwNumFrames, ptCofHeader->bNumDirections, TRUE);
	lpbCompByte = GFXUTILCofGetFrameComponents(lpbCofData, dwDirectionIndex, dwFrame);
#line 2634
	D2ASSERT(lpbCompByte);
	nMax = 0;
	if (GFXUTILUnitCountComponentCels(ptUnit, ptCofHeader, lpbCompByte, &nMax, dwDirection, dwFrame) > 0)
	{
		for (i = 0; i < ptCofHeader->bNumLayers; i++)
		{
			DWORD dwOut;

			eComponent = lpbCompByte[i];
			if (GFXUTILUnitTestComponentSelect(ptUnit, eComponent) == 0)
				continue;
			memset(&tCelContext, 0, sizeof(tCelContext));
			if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, dwDirection, dwFrame, &dwOut, eComponent, 0xFFFFFFFF) != 0)
				D2GfxWindowDrawCelOutline(&tCelContext, nX, nY, bColor);
		}
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall GfxItemDrawInPanel(UNIT *hItem, int nX, int nY)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	BYTE bTransform;
	DWORD dwPile;
	DWORD dwGold;
	DWORD dwDrawMode;
	BYTE *pbColors;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	dwPile = 0;
	if (ITEMSGetType(hItem) == 4)
	{
		dwGold = StatsUnitGetValue(hItem, 14, 0);
		if (dwGold >= 100)
		{
			if (dwGold < 500)
				dwPile = 1;
			else
				dwPile = dwGold < 5000 ? 2 : 3;
		}
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (GFXUTILUnitGetCelContext(&tCelContext, hItem, 0, dwPile, 0, &dwOut, 1, 0xFFFFFFFF) == 0)
		return FALSE;
	if (D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1) == FALSE)
		return FALSE;
	if (GFXUTILCelTestOnScreen(tCelContext.hCel, nX, D2CMPCelGetHeight(tCelContext.hCel) + nY, 0) == FALSE)
		return FALSE;
	pbColors = ITEMSGetColorTransform(0, hItem, &bTransform, 1);
	dwDrawMode = 5;
#line 2742
	if (ITEMSDataTestFlags(hItem, 4194304) != 0)
		dwDrawMode = 1;
	D2GfxScaleDrawCel(&tCelContext, nX, D2CMPCelGetHeight(tCelContext.hCel) + nY, 0xFFFFFFFF, dwDrawMode, pbColors);
	GfxUnitDrawOverlays(hItem, 255, 0, ((D2CMPCelGetWidth(tCelContext.hCel) >> 1) + nX), ((D2CMPCelGetHeight(tCelContext.hCel) >> 1) + nY), 0);
	return TRUE;
}

static void __fastcall GfxUnitDrawOverlays(UNIT *ptUnit, DWORD dwLight, BOOL fPreDraw, int nX, int nY, BOOL fPerspectiveOff)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlay;
	OVERLAYTXT *ptStats;
	BOOL fPerspective;
	BOOL fDraw;
	int nPlaceX;
	int nPlaceY;
	int nFrame;

#line 627
	D2ASSERT(ptGfxInfo);
	fPerspective = D2GfxGetPerspective();
	ptOverlay = ptGfxInfo->ptOverlay;
	if (ptOverlay == NULL)
		return;
	if (fPerspective != FALSE && (UnitGetType(ptUnit) != UNIT_ITEM || UnitGetAnimMode(ptUnit) == 3))
	{
		D2GfxScaleProjectPoint(UnitGetXFixed(ptUnit), UnitGetYFixed(ptUnit), 0, &nX, &nY);
		GfxSplitX(&nX);
		nPlaceX = nX;
		nPlaceY = nY + 16;
	}
	else
	{
		nPlaceX = UnitGetScreenX(ptUnit) - ScrollGetOffsetX();
		nPlaceY = UnitGetScreenY(ptUnit) - ScrollGetOffsetY();
		if (UnitGetType(ptUnit) == UNIT_ITEM && nX != -1 && nY != -1)
		{
			nPlaceX = nX;
			nPlaceY = nY;
		}
	}
	nPlaceX += ParticleGetScreenX(ptUnit);
	nPlaceY += ParticleGetScreenY(ptUnit);
	nPlaceY += ParticleGetScreenHeight(ptUnit);
	if (fPerspectiveOff != FALSE)
		nPlaceY -= 8;
	for (; ptOverlay != NULL; ptOverlay = ptOverlay->ptNext)
	{
		fDraw = TRUE;
		if (ptOverlay->dwPreDraw != 0 && fPreDraw == FALSE)
			fDraw = FALSE;
		if (ptOverlay->dwPreDraw == 0 && fPreDraw != FALSE)
			fDraw = FALSE;
		if (ptOverlay->eType == 6 && ptOverlay->field_08 == 0)
			fDraw = FALSE;
		if (ptOverlay->eType == 8 && ptOverlay->dwShown == 0)
			fDraw = FALSE;
		if (fDraw == FALSE)
			continue;
		D2CELCONTEXT tCelContext;

		nFrame = ptOverlay->nAnimPos >> 8;
		ptStats = DataTblsGetOverlay(ptOverlay->eClass);
#line 723
		D2ASSERT(ptStats);
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.dwOverlayClass = ptOverlay->eClass;
		if (GFXUTILUnitGetCelContext(&tCelContext, NULL, 0, UnitGetPathFlagByte(ptUnit), (DWORD)nFrame, (DWORD *)&nX, 1, 0xFFFFFFFF) == 0)
			return;
		if (nFrame < (ptOverlay->nAnimLength >> 8))
		{
			if (ptStats->LocalBlood != 0 && GameGetColor() != FALSE)
				PalShiftGetGreenBlood();
			D2GfxScaleDrawCel(&tCelContext, nPlaceX + ptOverlay->dwXoffset, nPlaceY + ptOverlay->dwYoffset, dwLight, ptStats->Trans, 0);
		}
	}
}

static DWORD GfxUnitHighlightLight(DWORD dwLight)
{
	int nLow = (BYTE)dwLight * 2;

	return nLow <= 64 ? 64 : nLow >= 255 ? 255 : nLow;
}

static inline BOOL GfxUnitDrawSets(UNIT *ptUnit, DWORD dwLight, int nX, int nY, DWORD dwArg5, DWORD dwWithOverlays)	/* FIT: inline size: the tests are short in here, the rest of the file writes them out: GfxUnitDraw */
{
	DWORD eType;
	int nClassId;
	int nMode;
	DWORD dwIndex;
	DWORD dwNumFrames;
	DWORD dwCount;
	DWORD dwFrame;
	DWORD dwDirectionIndex;
	DWORD dwDirection;
	UNIT *ptRider;
	int nDrawX;
	int nDrawY;
	int nScroll;
	BOOL fPersp;
	BOOL fOption;
	BOOL fSwitched;
	BOOL fOrder;
	BOOL fColors;
	BOOL fSelected;
	BOOL fOwnMode;
	DWORD dwWClassToken;
	DWORD dwTileX;
	DWORD dwTileY;
	BYTE *pbShift;
	BYTE *pbDraw;
	BYTE *lpbCofData;
	GFXCOFHEADER *ptCofHeader;
	BYTE *lpbCompByte;
	int eComponent;
	int i;
	PTMONSTATS2TXT ptMonStats2;

	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 1321
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	nDrawX = nX - ScrollGetOffsetX();
	nDrawY = nY - ScrollGetOffsetY();
	fPersp = D2GfxGetPerspective();
	nScroll = ScrollGetSplit();
	if (fPersp)
	{
		switch (nScroll)
		{
		case 1:
			nDrawX -= gnScreenWidth / 4;
			break;
		case 2:
			nDrawX += gnScreenWidth / 4;
			break;
		}
	}
	fSwitched = FALSE;
	fOption = D2GfxGetPerspectiveAllowed();
	if (fOption && fPersp && ptUnit == UnitGetPlayer() && eType == UNIT_PLAYER)
	{
		D2GfxSetPerspectiveAllowed(FALSE);
		fSwitched = TRUE;
		fPersp = FALSE;
	}
	if (!GfxUnitTestOnScreen(ptUnit, nDrawX, nDrawY, 1, FALSE))
	{
		if (fSwitched)
			D2GfxSetPerspectiveAllowed(fOption);
		return FALSE;
	}
	if (dwWithOverlays)
		GfxUnitDrawOverlays(ptUnit, dwLight, TRUE, -1, -1, fSwitched);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	pbShift = NULL;
	if (ptUnit->field_8c)
		pbShift = D2WinPaletteGetHueRamp(ptUnit->field_8c - 1);
	dwWClassToken = COMPOSITGetUnitWeaponClass(ptUnit, UnitGetShownInventory(ptUnit, NULL), &dwIndex, nMode, 0);
	if (!GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF) && !GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF))
		return FALSE;
	lpbCofData = GfxUnitFindCofData(ptUnit, nMode);
	if (!lpbCofData)
	{
#line 1398
		ErrorManagerLog("Unable to get cof file for unit type:%d  class:%d  mode:%d in file:%s  line:%d", eType, nClassId, nMode, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
	if (!pbShift)
		pbShift = PalShiftFindTable(ptUnit);
	fSelected = UnitTestSelectedUnit(ptUnit);
	dwDirection = UnitGetPathFlagByte(ptUnit);
	GFXUTILUnitFindFrame(ptUnit, eType, nClassId, nMode, &dwDirection, &dwDirectionIndex, &dwNumFrames, ptCofHeader->bNumDirections, TRUE);
	lpbCompByte = GFXUTILCofGetFrameComponents(lpbCofData, dwDirectionIndex, dwFrame);
#line 1418
	D2ASSERT(lpbCompByte);
	fOrder = FALSE;
	if (eType == UNIT_OBJECT && (ObjTblsGetObject(UnitGetClass(ptUnit)))->OrderFlag[nMode] == 1)
		fOrder = TRUE;
	fColors = TRUE;
	if (StatsUnitTestNoColors(ptUnit))
	{
		if (ptUnit != UnitGetPlayer())
			fColors = FALSE;
		else if (!ClientDisplayIs3D())
			fColors = FALSE;
	}
	for (i = 0; i < ptCofHeader->bNumLayers; i++)
	{
		D2CELCONTEXT tCelContext;
		DWORD dwOut;
		int nDrawMode;

		eComponent = lpbCompByte[i];
		pbDraw = pbShift;
		if (eComponent == 15)
		{
			pbDraw = NULL;
			if (eType == UNIT_MONSTER)
			{
				ptMonStats2 = MonStatsGetMonStats2(ptUnit->dwClassId);
				if (ptMonStats2 && ptMonStats2->localBlood && GameGetColor())
					pbDraw = (BYTE *)PalShiftGetGreenBlood();
			}
		}
		else if (eComponent == 14)
		{
			ptRider = UnitFindReferenced(ptUnit);
			if (ptRider && (ptRider->eType == UNIT_MISSILE || StatsGetState(ptRider, 143)))
				UnitGfxDraw(ptRider, dwLight, TRUE);
			continue;
		}
		memset(&tCelContext, 0, sizeof(tCelContext));
		dwOut = 0xFFFFFFFF;
		if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, dwDirection, dwFrame, &dwOut, eComponent, 0xFFFFFFFF))
			continue;
		nDrawMode = 5;
		fOwnMode = GFXUTILUnitGetOwnDrawMode(ptUnit, eComponent, &nDrawMode, dwOut);
		if (fColors && (eType != UNIT_PLAYER || ptUnit->field_8c != 108))
			pbDraw = GFXUTILUnitGetComponentColors(ptUnit, eComponent, pbDraw);
		if (GFXUTILCofHasLayerDrawMode(lpbCofData, eComponent))
		{
			if (dwArg5)
				nDrawMode = 1;
			else if (!fOwnMode)
				nDrawMode = GFXUTILCofGetLayerDrawMode(lpbCofData, eComponent);
			if (fPersp && fOrder)
			{
				dwTileX = UnitGetXFixed(ptUnit);
				dwTileY = UnitGetYFixed(ptUnit);
				D2GfxScaleDrawCelPerspective(&tCelContext, dwTileX, dwTileY, dwLight, nDrawMode, nScroll, pbDraw);
			}
			else
				D2GfxScaleDrawCel(&tCelContext, nDrawX, nDrawY, dwLight, nDrawMode, pbDraw);
		}
		else if (!fSelected && !fOwnMode && !dwArg5)
		{
			if (fPersp && fOrder)
			{
				dwTileX = UnitGetXFixed(ptUnit);
				dwTileY = UnitGetYFixed(ptUnit);
				D2GfxScaleDrawCelPerspective(&tCelContext, dwTileX, dwTileY, dwLight, 5, nScroll, pbDraw);
				continue;
			}
			else
				D2GfxScaleDrawCel(&tCelContext, nDrawX, nDrawY, dwLight, 5, pbDraw);
		}
		else
		{
			if (dwArg5)
				nDrawMode = 1;
			else if (!fOwnMode && fSelected)
			{
				nDrawMode = 7;
				dwLight = dwLight & 0xFFFFFF00 | GfxUnitHighlightLight(dwLight);
			}
			D2GfxScaleDrawCel(&tCelContext, nDrawX, nDrawY, dwLight, nDrawMode, pbDraw);
		}
	}
	if (dwWithOverlays)
		GfxUnitDrawOverlays(ptUnit, dwLight, FALSE, -1, -1, fSwitched);
	if (fSwitched)
		D2GfxSetPerspectiveAllowed(fOption);
	return TRUE;
}

BOOL __fastcall GfxUnitDraw(UNIT *ptUnit, DWORD dwLight, int nX, int nY, DWORD dwArg5, DWORD dwWithOverlays)
{
	D2CELCONTEXT tCelContext;
	DWORD eType;
	int nClassId;
	int nMode;
	DWORD dwCount;
	DWORD dwFrame;
	DWORD dwDirection;
	BYTE bDirection;
	DWORD dwOut;
	BYTE bTransform;
	BOOL fPerspective = D2GfxGetPerspective();
	OBJECTSTXT *ptStats;
	PTMISSILESTXT ptMissile;
	int nOffsetX;
	int nOffsetY;
	int nDrawX;
	int nDrawY;
	BOOL fSelected;
	DWORD dwGold;
	DWORD dwHue;
	BYTE *pbShift;
	BYTE *pbColors;
	int nDrawMode;
	int k;

	if (UnitGetType(ptUnit) == 5)
		return FALSE;
	if (UnitUpdateDrawColorCount(ptUnit) != FALSE)
		GfxUnitDrawColor(ptUnit);
	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 2788
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	nOffsetX = 0;
	nOffsetY = 0;
	nX += ParticleGetScreenX(ptUnit);
	nY += ParticleGetScreenY(ptUnit);
	nY += ParticleGetScreenHeight(ptUnit);
	if (eType == UNIT_OBJECT)
	{
		ptStats = ObjTblsGetObject(nClassId);
#line 2801
		D2ASSERT(ptStats);
		if (ptStats->Draw == 0)
			return FALSE;
		nOffsetX = ptStats->Xoffset;
		nOffsetY = ptStats->Yoffset;
		nX += ptStats->Xoffset;
		nY += ptStats->Yoffset;
	}
	if (GFXUTILUnitHasSets(ptUnit) != FALSE)
		return GfxUnitDrawSets(ptUnit, dwLight, nX, nY, dwArg5, dwWithOverlays);
	bDirection = UnitGetPathFlagByte(ptUnit);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	dwHue = ptUnit->field_8c;
	pbShift = NULL;
	if (dwHue != 0 && ptUnit != UnitGetPlayer())
		pbShift = D2WinPaletteGetHueRamp(dwHue - 1);
	dwDirection = bDirection;
	if (eType == UNIT_ITEM && ITEMSGetType(ptUnit) == 4)
	{
		dwGold = StatsUnitGetValue(ptUnit, 14, 0);
		if (dwGold < 100)
			dwDirection = 0;
		else if (dwGold < 500)
			dwDirection = 1;
		else
			dwDirection = dwGold < 5000 ? 2 : 3;
	}
	for (k = 0; k < (int)(sizeof(tCelContext) / sizeof(DWORD)); k++)
		((DWORD *)&tCelContext)[k] = 0;
	if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, dwDirection, dwFrame, &dwOut, 1, 0xFFFFFFFF) == 0)
		return FALSE;
	if (D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1) == FALSE)
		return FALSE;
	nDrawX = nOffsetX + nX - ScrollGetOffsetX();
	nDrawY = nY + nOffsetY - ScrollGetOffsetY();
	if (fPerspective != FALSE)
		GfxSplitX(&nDrawX);
	fSelected = SelectFindSelectedUnit() == ptUnit;
	if (fSelected != FALSE)
		dwLight = dwLight & 0xFFFFFF00 | GfxUnitHighlightLight(dwLight);
	if (eType == UNIT_MISSILE)
	{
		ptMissile = DataTblsGetMissiles(ptUnit->dwClassId);
		nDrawMode = 5;
		if (ptMissile->Trans == 1)
			nDrawMode = 3;
		if (ptMissile->Trans == 2)
			nDrawMode = 4;
		if (fSelected != FALSE)
			nDrawMode = 7;
		if (ptMissile->LocalBlood != 0 && GameGetColor() != FALSE)
			pbShift = (BYTE *)PalShiftGetGreenBlood();
		D2GfxScaleDrawCel(&tCelContext, nDrawX, nDrawY, dwLight, nDrawMode, pbShift);
		return TRUE;
	}
	nDrawMode = 5;
	if (fSelected != 0)
		nDrawMode = 7;
	if (eType == UNIT_ITEM)
	{
		pbColors = ITEMSGetColorTransform(0, ptUnit, &bTransform, 0);
		if (pbColors != NULL)
			pbShift = pbColors;
	}
	D2GfxScaleDrawCel(&tCelContext, nDrawX, nDrawY, dwLight, nDrawMode, pbShift);
	if (dwWithOverlays != 0)
		GfxUnitDrawOverlays(ptUnit, dwLight, FALSE, -1, -1, FALSE);
	return TRUE;
}

void __fastcall GfxDrawRect(int nX, int nY, int nWidth, int nHeight, BYTE bColor, DWORD dwEnvIndex)
{
	D2GfxScaleFillSpan(nX, nY, nWidth + nX, nHeight + nY, bColor, dwEnvIndex);
}

void __fastcall GfxUnitFreeSetsAndFlags(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo;
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFNODE *ptNext;
	int eComponent;
	int i;

	for (eComponent = 0; eComponent < NUM_COMPONENTS; eComponent++)
	{
#line 1627
		D2ASSERT(eComponent < NUM_COMPONENTS);
		for (i = 0; i < NUM_COMPONENTS; i++)
			GFXUTILUnitSetModeLoaded(ptUnit, i, 0);
		ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
#line 1636
		D2ASSERT(ptGfxInfo);
		for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode != NULL; ptUnitCofNode = ptNext)
		{
			ptNext = ptUnitCofNode->ptNext;
#line 1641
			D2FREE2(ptUnitCofNode);
		}
		ptGfxInfo->ptCofNode = NULL;
	}
}

void __fastcall GfxUnitSetAllModesLoaded(UNIT *ptUnit, BYTE bLoaded)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	int i;

#line 2990
	D2ASSERT(ptGfxInfo);
	for (i = 0; i < 20; i++)
		ptGfxInfo->atComponent[i].bLoaded = bLoaded;
}

void __fastcall GfxUpdateNearSets(DWORD dwArg)
{
	if (sgdwLevelSets == 0 && GetTickCount() < sgdwNearSetsTick + 600)
		return;
	GfxLoadNearSetsAhead(dwArg);
	sgdwNearSetsTick = GetTickCount();
}

static inline void GfxLoadSetAheadFailed(DWORD dwLoadCels, UNIT *ptUnit, DWORD dwMode, DWORD dwWeaponClass, DWORD dwWClassToken)
{
	char szMessage[256];

	sprintf(szMessage, "sAsyncLoadBlock failed on async:%d unittype:%d unitclass:%d unitmode:%d weaponclass:%d wclass:%d\n", dwLoadCels, UnitGetType(ptUnit), UnitGetClass(ptUnit), dwMode, dwWeaponClass, dwWClassToken);
	ErrorManagerLog(szMessage);
}

static DWORD __fastcall GfxUnitLoadSetAhead(UNIT *ptUnit, DWORD dwMode, DWORD dwLoadCels)
{
	DWORD dwNumFrames;
	DWORD dwIndex;
	DWORD dwDirection;
	DWORD dwFrame;
	DWORD dwResult = 1;
	DWORD dwKey;
	DWORD eType;
	int nClassId;
	int nShownMode;
	GFXCOFNODE *ptUnitCofNode;
	BYTE *lpbCofData;
	DWORD nNumDirections;
	GFXCOFHEADER *ptCofHeader;
	BYTE *lpbCompByte;
	int eComponent;
	int i;

	dwKey = COMPOSITGetUnitWeaponClass(ptUnit, UnitGetShownInventory(ptUnit, NULL), &dwIndex, dwMode, 0);
	ptUnitCofNode = GfxUnitFindCofNode(ptUnit, dwKey, dwMode);
	if (ptUnitCofNode == NULL)
	{
		ptUnitCofNode = GfxUnitLoadCofNode(ptUnit, dwKey, dwMode);
		if (ptUnitCofNode == NULL)
		{
			GfxLoadSetAheadFailed(dwLoadCels, ptUnit, dwMode, dwIndex, dwKey);
			return 0;
		}
	}
	lpbCofData = GfxUnitFindCofData(ptUnit, dwMode);
	if (lpbCofData == NULL)
	{
#line 1719
		ErrorManagerLog("Unable to get cof file for unit type:%d  class:%d  mode:%d in file:%s  line:%d", UnitGetType(ptUnit), UnitGetClass(ptUnit), UnitGetAnimMode(ptUnit), D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
	D2ASSERT(ptCofHeader);
	nNumDirections = ptCofHeader->bNumDirections;
	dwFrame = 0;
	dwDirection = UnitGetPathFlagByte(ptUnit);
	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nShownMode = UnitGetAnimMode(ptUnit);
#line 1733
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nShownMode, D2_THIS_FILE, __LINE__);
	GFXUTILUnitFindFrame(ptUnit, eType, nClassId, dwMode, &dwDirection, &dwFrame, &dwNumFrames, nNumDirections, FALSE);
	lpbCompByte = GFXUTILCofGetFrameComponents(lpbCofData, dwFrame, 0);
#line 1742
	D2ASSERT(lpbCompByte);
	for (i = 0; i < ptCofHeader->bNumLayers; i++)
	{
		D2CELCONTEXT tCelContext;
		DWORD dwOut;
		eComponent = lpbCompByte[i];
#line 1749
		D2ASSERT(eComponent < NUM_COMPONENTS);
		memset(&tCelContext, 0, sizeof(tCelContext));
		if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, UnitGetPathFlagByte(ptUnit), 0, &dwOut, (BYTE)eComponent, dwMode) == 0)
			continue;
		if (D2CMPSpriteCacheGetContextCel(&tCelContext, dwLoadCels, dwLoadCels) != FALSE)
			continue;
		tCelContext.hCelFile = NULL;
		if (D2CMPSpriteCacheLoadContext(&tCelContext) == FALSE)
			return 0xFFFFFFFF;
		if (!(tCelContext.dwFlags & 4))
			dwResult = 0;
	}
	return dwResult;
}

static void __fastcall GfxUnitLoadMonsterSetAhead(UNIT *ptUnit, DWORD dwMode, DWORD dwLoadCels)
{
	DWORD eType;
	int nClassId;
	int nShownMode;

	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nShownMode = UnitGetAnimMode(ptUnit);
#line 1794
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nShownMode, D2_THIS_FILE, __LINE__);
	if (nClassId >= sgptDataTables->nMonsterStats || sgptMonsterClassSets[nClassId].adwLoaded[dwMode] != 0)
		return;
	if (sgptMonsterClassSets[nClassId].adwRequested[dwMode] == 0)
	{
		if (GfxUnitLoadSetAhead(ptUnit, dwMode, dwLoadCels) != 1)
		{
			sgptMonsterClassSets[nClassId].adwRequested[dwMode] = 0;
			sgptMonsterClassSets[nClassId].adwLoaded[dwMode] = 0;
		}
		else
			sgptMonsterClassSets[nClassId].adwRequested[dwMode] = 1;
	}
	else if (D2CMPSpriteCacheIsLoading(eType, dwMode, nClassId) == FALSE)
		sgptMonsterClassSets[nClassId].adwLoaded[dwMode] = 1;
}

PARTICLE * __fastcall GfxUnitGetParticle(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);

	if (ptGfxInfo != NULL)
		return ptGfxInfo->ptParticle;
	return NULL;
}

void __fastcall GfxUnitSetParticle(UNIT *ptUnit, PARTICLE *ptParticle)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);

	if (ptGfxInfo != NULL)
		ptGfxInfo->ptParticle = ptParticle;
}

static __inline void GfxOverlaySetShown(GFXOVERLAY *ptOverlay, GFXOVERLAY *ptCurr, int nState)
{
	for (; ptCurr != NULL; ptCurr = ptCurr->ptNext)
	{
		if (ptCurr->eType == 8 && ptCurr != ptOverlay)
		{
			if (ptCurr->nState == nState)
			{
				ptOverlay->dwShown = ptCurr->dwShown;
				ptOverlay->field_08 = ptCurr->field_08;
				return;
			}
			if (ptCurr->dwShown != 0)
			{
				ptOverlay->dwShown = 0;
				return;
			}
		}
	}
	ptOverlay->dwShown = 1;
	ptOverlay->field_08 = 0;
}

static __inline BOOL GfxUnitTestNoOverlay(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return FALSE;
	if (UnitTestFlags(ptUnit, 262144) != FALSE)
		return TRUE;
	return ptUnit->eType == UNIT_MONSTER && MonStats2TestFlag(ptUnit->dwClassId, 2);
}

void __fastcall GfxUnitAddOverlay(UNIT *ptUnit, DWORD dwOverlay, DWORD dwType, DWORD dwFrameRange, DWORD dwArg5, DWORD dwArg6, DWORD dwArg7, DWORD dwRateRange)
{
	PTOVERLAYTXT ptStats;
	UNIT *ptPlayer;
	GFXOVERLAY *ptOverlay;
	GFXINFO *ptGfxInfo;

	ptStats = DataTblsGetOverlay(dwOverlay);
	if (ptStats == NULL)
		return;
	if (FogIsExpansion() == FALSE && (short)ptStats->version >= 100)
		return;
	ptPlayer = UnitGetPlayer();
	if (GfxUnitTestNoOverlay(ptUnit) != FALSE)
		return;
	if (dwType == 8 && GfxUnitHasOverlay(ptUnit, dwOverlay) != FALSE)
		return;
	if ((int)dwOverlay < 140 || ((int)dwOverlay > 142 && dwOverlay != 158))
		GfxUnitRemoveOverlayClass(ptUnit, ptStats->PreDraw, dwOverlay);
#line 3132
	ptOverlay = (GFXOVERLAY *)D2ALLOC2(sizeof(GFXOVERLAY));
	D2ASSERT(ptOverlay);
	memset(ptOverlay, 0, sizeof(GFXOVERLAY));
	ptOverlay->eType = dwType;
	ptOverlay->eClass = dwOverlay;
	ptOverlay->nAnimLength = GFXUTILGetOverlayAnimLength(ptUnit, ptOverlay);
	switch (dwType)
	{
	case 2:
		ptOverlay->field_08 = 1;
		break;
	case 6:
		ptOverlay->nAnimPos = ClientSeedRand(&ptPlayer->tSeed, ptOverlay->nAnimLength);
		break;
	default:
		ptOverlay->field_08 = dwArg5;
		ptOverlay->nSecondClass = dwArg6;
		ptOverlay->nNextState = dwArg7;
		break;
	}
	ptOverlay->dwXoffset = ptStats->Xoffset;
	ptOverlay->dwYoffset = ptStats->Yoffset;
	switch ((int)UnitGetOverlayHeightClass(ptUnit))
	{
	case -1:
		ptOverlay->dwYoffset += 75;
		break;
	case 0:
		ptOverlay->dwYoffset += ptStats->Height1;
		break;
	case 1:
		ptOverlay->dwYoffset += ptStats->Height2;
		break;
	case 2:
		ptOverlay->dwYoffset += ptStats->Height3;
		break;
	case 3:
		ptOverlay->dwYoffset += ptStats->Height4;
		break;
	}
	if (ptStats->Radius != 0)
	{
		ptOverlay->ptLight = DLightMapCreateLight(ptUnit, 1, ptStats->InitRadius, 255, ptStats->Red, ptStats->Green, ptStats->Blue);
		if (ptStats->Radius != ptStats->InitRadius)
			DLightMapSetRadius(ptOverlay->ptLight, ptStats->Radius);
	}
	ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
#line 3182
	D2ASSERT(ptGfxInfo);
	ptOverlay->dwPreDraw = ptStats->PreDraw;
	ptOverlay->ptNext = ptGfxInfo->ptOverlay;
	ptGfxInfo->ptOverlay = ptOverlay;
	if (ptOverlay->eType == 8)
	{
		ptOverlay->nState = dwArg5;
		GfxOverlaySetShown(ptOverlay, ptGfxInfo->ptOverlay, dwArg5);
	}
	if (dwFrameRange != 0)
		ptOverlay->nAnimPos = ClientSeedRand(&ptPlayer->tSeed, dwFrameRange << 8);
	ptOverlay->nAnimRate = ptStats->AnimRate << 4;
	if (dwRateRange != 0)
		ptOverlay->nAnimRate += ClientSeedRand(&ptPlayer->tSeed, dwRateRange << 4);
	ptOverlay->dwLoopWaitTime = ptStats->LoopWaitTime;
}

__inline BOOL __fastcall UnitTestFlags(UNIT *ptUnit, DWORD dwMask)
{
	if (ptUnit == NULL)
		return FALSE;
	else
		return (ptUnit->dwFlags & dwMask) != 0;
}

void __fastcall GfxUnitRemoveOverlayClass(UNIT *ptUnit, DWORD dwUnused2, DWORD dwOverlay)
{
	GFXINFO *ptGfxInfo;
	PTOVERLAYTXT ptStats;
	int eClass = dwOverlay;
	GFXOVERLAY *ptOverlayCurr;
	GFXOVERLAY *hNext;

	if (ptUnit == NULL)
		return;
	ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	if (ptGfxInfo == NULL)
		return;
	ptStats = DataTblsGetOverlay(eClass);
#line 3229
	D2ASSERT(ptStats);
	for (ptOverlayCurr = ptGfxInfo->ptOverlay; ptOverlayCurr != NULL; ptOverlayCurr = hNext)
	{
		hNext = ptOverlayCurr->ptNext;
		if (ptOverlayCurr->eClass == eClass || ((ptOverlayCurr->eType == 4 || ptOverlayCurr->eType == 9) && (ptOverlayCurr->field_08 == eClass || ptOverlayCurr->nSecondClass == eClass)))
		{
			GfxUnitRemoveOverlay(ptUnit, ptOverlayCurr);
			return;
		}
	}
}

void __fastcall GfxUnitRemoveAllOverlays(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlayCurr;
	GFXOVERLAY *ptNext;

#line 3267
	D2ASSERT(ptGfxInfo);
	for (ptOverlayCurr = ptGfxInfo->ptOverlay; ptOverlayCurr != NULL; ptOverlayCurr = ptNext)
	{
		ptNext = ptOverlayCurr->ptNext;
		GfxUnitRemoveOverlay(ptUnit, ptOverlayCurr);
	}
}

void __fastcall GfxInfoSetFirstShift(DWORD dwGfx, DWORD dwFirstShift)
{
	GFXINFO *ptInfo = (GFXINFO *)dwGfx;

#line 3288
	D2ASSERT(ptInfo);
	ptInfo->dwFirstShift = dwFirstShift;
}

DWORD __fastcall GfxInfoGetFirstShift(DWORD dwGfx)
{
	GFXINFO *ptInfo = (GFXINFO *)dwGfx;

#line 3301
	D2ASSERT(ptInfo);
	return ptInfo->dwFirstShift;
}

void __fastcall GfxInfoSetShift(DWORD dwGfx, DWORD dwShift)
{
	GFXINFO *ptInfo = (GFXINFO *)dwGfx;

#line 3313
	D2ASSERT(ptInfo);
	ptInfo->dwShift = dwShift;
}

DWORD __fastcall GfxInfoGetShift(DWORD dwGfx)
{
	GFXINFO *ptInfo = (GFXINFO *)dwGfx;

#line 3326
	D2ASSERT(ptInfo);
	return ptInfo->dwShift;
}

void __fastcall GfxUnitLoadSet(UNIT *ptUnit, DWORD dwArg2)
{
	DWORD eType;
	int nClassId;
	int nMode;

	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	switch (eType)
	{
	case UNIT_PLAYER:
		GfxPlayerSet(ptUnit, nMode);
		return;
	case UNIT_MONSTER:
		GfxMonsterLoadModeSet(ptUnit, nMode);
		return;
	case UNIT_OBJECT:
		GfxObjectLoadSet(ptUnit, nMode);
		return;
	}
#line 3354
	D2ASSERT(0);
}

static inline void GfxPlayerSetsNone(UNIT *hUnit)
{
	DWORD i;

	for (i = 0; i < 20; i++)
		GFXUTILUnitSetModeLoaded(hUnit, i, 0);
}

static __inline void GfxMonsterSetsNone(UNIT *hUnit)
{
	int i;

	for (i = 0; i < 16; i++)
		GFXUTILUnitSetModeLoaded(hUnit, i, 0);
}

static inline void GfxObjectSetsNone(UNIT *hUnit)
{
	int i;

	for (i = 0; i < 8; i++)
		GFXUTILUnitSetModeLoaded(hUnit, i, 0);
}

void __fastcall GfxUnitSetTypeModesNotLoaded(UNIT *ptUnit, int nArg2)
{
	if (nArg2 >= 16)
		return;
	switch (UnitGetShownType(ptUnit))
	{
	case UNIT_PLAYER:
		GfxPlayerSetsNone(ptUnit);
		return;
	case UNIT_MONSTER:
		GfxMonsterSetsNone(ptUnit);
		return;
	case UNIT_OBJECT:
		GfxObjectSetsNone(ptUnit);
		return;
	default:
#line 3378
		D2ASSERT(0);
	}
}

void __fastcall GfxUnitLoadCelOffsets(UNIT *ptUnit, DWORD dwComponent, int *pnX, int *pnY)
{
	D2CELCONTEXT tCelContext;
	PATH *hPath = ptUnit->ptPath;
	DWORD eType;
	int nClassId;
	int nMode;
	DWORD dwIndex;
	DWORD dwOut;
	DWORD dwWClassToken;
	BYTE *lpbCofData;

	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 3393
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	dwWClassToken = COMPOSITGetUnitWeaponClass(ptUnit, UnitGetShownInventory(ptUnit, NULL), &dwIndex, nMode, 0);
	if (GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF) == NULL && GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF) == NULL)
		return;
	lpbCofData = GfxUnitFindCofData(ptUnit, nMode);
	if (lpbCofData == NULL)
	{
#line 3413
		ErrorManagerLog("Unable to get cof file for unit type:%d  class:%d  mode:%d in file:%s  line:%d", eType, nClassId, nMode, D2_THIS_FILE, __LINE__);
		return;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, PathGetFacing(hPath), ptUnit->nAnimPos >> 8, &dwOut, (BYTE)dwComponent, 0xFFFFFFFF) == 0)
		return;
	if (D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1) == FALSE)
		return;
#line 3436
	D2ASSERT(tCelContext.hCel);
	*pnX = D2CMPCelGetOffsetX(tCelContext.hCel);
	*pnY = D2CMPCelGetOffsetY(tCelContext.hCel);
}

BOOL __fastcall GfxUnitTestPointOnPicture(UNIT *ptUnit, int nUnitX, int nUnitY, int nX, int nY)
{
	DWORD dwIndex;
	DWORD dwWClassToken;
	DWORD eType;
	int nClassId;
	int nMode;
	BYTE *lpbCofData;
	GFXCOFHEADER *ptCofHeader;

	dwWClassToken = COMPOSITGetUnitWeaponClass(ptUnit, UnitGetShownInventory(ptUnit, NULL), &dwIndex, 0xFFFFFFFF, 1);
	if (GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF) == NULL)
		GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 3458
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	lpbCofData = GfxUnitFindCofData(ptUnit, nMode);
	if (lpbCofData == NULL)
		return FALSE;
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
#line 3478
	D2ASSERT(ptCofHeader);
	if (nX >= ptCofHeader->nLeft + nUnitX - 16 && nX < ptCofHeader->nRight + nUnitX + 16 && nY >= ptCofHeader->nTop + nUnitY - 16 && nY < ptCofHeader->nBottom + nUnitY + 16)
		return TRUE;
	return FALSE;
}

BOOL __fastcall GfxUnitTestOnScreen(UNIT *ptUnit, int nX, int nY, DWORD dwUnused4, BOOL fShadow)
{
	int nLeft;
	int nWidth;
	int nHeight;
	DWORD eType;
	int nClassId;
	int nMode;
	DWORD dwIndex;
	DWORD dwWClassToken;
	BYTE *lpbCofData;
	GFXCOFHEADER *ptCofHeader;

	dwUnused4;
	dwWClassToken = COMPOSITGetUnitWeaponClass(ptUnit, UnitGetShownInventory(ptUnit, NULL), &dwIndex, 0xFFFFFFFF, 1);
	if (GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF) == NULL)
		GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 3508
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	lpbCofData = GfxUnitFindCofData(ptUnit, nMode);
	if (lpbCofData == NULL)
		return FALSE;
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
#line 3527
	D2ASSERT(ptCofHeader);
	nWidth = gnScreenWidth;
	nHeight = gnScreenHeight;
	nLeft = ptCofHeader->nLeft + nX;
	if (fShadow != FALSE)
		nLeft -= (ptCofHeader->nBottom - ptCofHeader->nTop) / 2;
	if (nLeft >= nWidth - 1)
		return FALSE;
	if (ptCofHeader->nRight + nX < 0)
		return FALSE;
	if (ptCofHeader->nBottom + nY < 0)
		return FALSE;
	else
		return ptCofHeader->nTop + nY < nHeight - 1;
}

void __fastcall GfxLoadActCofTable(BYTE bAct)
{
	char szPath[MAX_PATH];

	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL", sgapszCofFileNames[bAct]);
	GfxLoadCofTable(&sgtActCofHash, szPath);
}

void __fastcall GfxLoadPlayerCofTable(void)
{
}

static inline void GfxCofHashFreeSets(GFXCOFHASH *ptHash)
{
	GFXCOFDATA *ptCofData;
	GFXCOFDATA *ptNext;
	DWORD i;

	for (i = 0; i < 512; i++)
	{
		for (ptCofData = ptHash->aptCofData[i]; ptCofData != NULL; ptCofData = ptNext)
		{
			ptNext = ptCofData->ptNext;
			if ((BYTE)ptCofData->dwFlags & 1)
			{
				sgdwCofMemory -= ptCofData->dwSize + 28;
#line 3632
				D2FREE2(ptCofData->lpbData);
				D2FREE2(ptCofData);
			}
		}
	}
}

void __fastcall GfxFreePlayerCofTable(void)
{
	GfxCofHashFreeSets(&sgtPlayerCofHash);
	sgdwCofMemory -= sgtPlayerCofHash.dwFileSize;
	if (sgtPlayerCofHash.lpbFileData != NULL)
#line 3652
		D2FREE2(sgtPlayerCofHash.lpbFileData);
	memset(&sgtPlayerCofHash, 0, sizeof(sgtPlayerCofHash));
}

void __fastcall GfxFreeActCofTable(void)
{
	GfxCofHashFreeSets(&sgtActCofHash);
	sgdwCofMemory -= sgtActCofHash.dwFileSize;
	if (sgtActCofHash.lpbFileData != NULL)
#line 3669
		D2FREE2(sgtActCofHash.lpbFileData);
	memset(&sgtActCofHash, 0, sizeof(sgtActCofHash));
}

__inline PTMONSTATS2TXT DataTblsGetMonStats2(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumMonStats2)
		return NULL;
	return &sgptDataTables->ptMonStats2Txt[nRow];
}

#define CODECHAR(dw, i) (((char *)&(dw))[i] == ' ' ? 0 : ((char *)&(dw))[i])

static void __fastcall GfxMonsterCofPath(MONSTATS *ptUnused1, int nClass, DWORD dwMode, DWORD *pdwWClass, char *pszPath)
{
	MONSTATS *ptMonStats;
	PTMONSTATS2TXT ptMonStats2;
	TOKENTXT *ptToken;
	DWORD dwToken;
	DWORD dwModeCode;
	DWORD k;
	char szMode[4];
	char szWClass[4];
	char szToken[4];

	ptMonStats = DataTblsGetMonStats(nClass);
	if (ptMonStats == NULL)
		return;
	ptMonStats2 = DataTblsGetMonStats2(ptMonStats->MonStatsEx);
	if (ptMonStats2 == NULL)
		return;
	dwToken = ptMonStats->Code;
	ptToken = (TOKENTXT *)TokTblsGetMonsterToken(dwMode, 1);
#line 3706
	D2ASSERT(ptToken);
	dwModeCode = ptToken->token;
	if (dwMode != 0 && dwMode != 12)
		*pdwWClass = *(DWORD *)&ptMonStats2->BaseW;
	else if (ptMonStats2->abFlags[2] & gdwBitMasks[0])
		*pdwWClass = *(DWORD *)&ptMonStats2->BaseW;
	else
		*pdwWClass = 543716456;
	for (k = 0; k < sgdwNumModeCodePairs; k++)
	{
		if (dwMode == sgadwModeCodePairs[2 * k + 1])
			dwModeCode = sgadwModeCodePairs[2 * k];
	}
	szWClass[3] = 0;
	szToken[3] = 0;
	szMode[3] = 0;
	szWClass[0] = CODECHAR(*pdwWClass, 0);
	szWClass[1] = CODECHAR(*pdwWClass, 1);
	szWClass[2] = CODECHAR(*pdwWClass, 2);
	szToken[0] = CODECHAR(dwToken, 0);
	szToken[1] = CODECHAR(dwToken, 1);
	szToken[2] = CODECHAR(dwToken, 2);
	szMode[0] = CODECHAR(dwModeCode, 0);
	szMode[1] = CODECHAR(dwModeCode, 1);
	szMode[2] = CODECHAR(dwModeCode, 2);
	wsprintfA(pszPath, "%s\\%s\\COF\\%s%s%s.COF", "DATA\\GLOBAL\\MONSTERS", szToken, szToken, szMode, szWClass);
}

static __inline void GfxLoadMonsterClassSet(MONSTATS *ptMonStats, DWORD dwMode, GFXMONSLOT *ptSlot, DWORD dwLoadCels)
{
	char szPath[MAX_PATH] = {0};
	DWORD dwWClass;
	GFXCOFDATA *ptCofData;
	BYTE *lpbCofData;
	GFXCOFHEADER *ptCofHeader;
	BYTE *lpbCompByte;
	int eComponent;
	DWORD j;
	int i;

	GfxMonsterCofPath(ptMonStats, ptSlot->nClass, dwMode, &dwWClass, szPath);
	ptCofData = GfxCofFind(&sgtActCofHash, szPath);
	if (ptCofData == NULL)
	{
		ptCofData = GfxLoadCofFile(&sgtActCofHash, szPath);
		if (ptCofData == NULL)
		{
			char szText[MAX_PATH];

#line 3767
			D2FATAL(DataArraysSprintf(szText, "Could not add cof file: %s", szPath));
		}
	}
	lpbCofData = ptCofData->lpbData;
#line 3772
	D2ASSERT(lpbCofData);
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
	D2ASSERT(ptCofHeader);
	lpbCompByte = GFXUTILCofGetFrameComponents(lpbCofData, 0, 0);
#line 3779
	D2ASSERT(lpbCompByte);
	for (i = 0; i < ptCofHeader->bNumLayers; i++)
	{
		eComponent = lpbCompByte[i];
#line 3786
		D2ASSERT(eComponent < NUM_COMPONENTS);
		if (ptSlot->bTotalVariations != 0)
		{
			for (j = 0; j < ptSlot->bTotalVariations; j++)
			{
				D2CELCONTEXT tCelContext;

				memset(&tCelContext, 0, sizeof(tCelContext));
				if (GFXUTILPopSlotGetCelContext(&tCelContext, 0, 0, eComponent, dwMode, dwWClass, ptCofData, (MONPOPSLOT *)ptSlot, ptMonStats, j) != 0)
				{
					if (dwLoadCels != 0)
					{
						if (D2CMPSpriteCacheGetContextCel(&tCelContext, 1, 1) == FALSE)
						{
							tCelContext.hCelFile = NULL;
							D2CMPSpriteCacheLoadContext(&tCelContext);
						}
					}
					else
						D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 0);
				}
			}
		}
		else
		{
			D2CELCONTEXT tCelContext;

			memset(&tCelContext, 0, sizeof(tCelContext));
			if (GFXUTILPopSlotGetCelContext(&tCelContext, 0, 0, eComponent, dwMode, dwWClass, ptCofData, (MONPOPSLOT *)ptSlot, ptMonStats, 0) != 0)
			{
				if (dwLoadCels != 0)
				{
					if (D2CMPSpriteCacheGetContextCel(&tCelContext, 1, 1) == FALSE)
					{
						tCelContext.hCelFile = NULL;
						D2CMPSpriteCacheLoadContext(&tCelContext);
					}
				}
				else
					D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 0);
			}
		}
	}
}

void __fastcall GfxLoadMonsterClassSets(int eClass, DWORD dwLoadCels)
{
	GFXMONSLOT tSlot;
	MONSTATS *ptMonStats;
	PTMONSTATS2TXT ptMonStats2;
	int nMode;
	int i;

	ptMonStats = DataTblsGetMonStats(eClass);
	if (ptMonStats == NULL)
		return;
	ptMonStats2 = MonStatsGetMonStats2(eClass);
	if (ptMonStats2 == NULL)
		return;
	for (i = 0; i < (int)sgdwNumMonsterSetModes; i++)
	{
		nMode = sgadwMonsterSetModes[i];
		if (ptMonStats2->abModes[nMode >> 3] & gdwBitMasks[nMode & 7])
		{
			memset(&tSlot, 0, sizeof(tSlot));
			tSlot.nClass = (short)eClass;
			GfxLoadMonsterClassSet(ptMonStats, nMode, &tSlot, dwLoadCels);
		}
	}
}

void __fastcall GfxLoadLevelSets(BYTE bAct)
{
	sgdwLevelSets = 1;
	GfxUpdateNearSets(0);
	GfxUpdateNearSets(1);
	sgdwLevelSets = 0;
}

static void __fastcall GfxUnitLoadMonsterModesAhead(UNIT *ptUnit, DWORD dwLoadCels)
{
	int nClassId;
	PTMONSTATS2TXT ptMonStats2;
	DWORD dwMode;
	DWORD k;

	nClassId = UnitGetShownClass(ptUnit);
	ptMonStats2 = MonStatsGetMonStats2(nClassId);
	if (ptMonStats2 == NULL)
		return;
	for (k = 0; k < sgdwNumMonsterSetModes; k++)
	{
		dwMode = sgadwMonsterSetModes[k];
		if ((ptMonStats2->abModes[dwMode >> 3] & gdwBitMasks[dwMode & 7]) != 0)
			GfxUnitLoadMonsterSetAhead(ptUnit, dwMode, dwLoadCels);
	}
}

static void __fastcall GfxUnitLoadPlayerSetAhead(UNIT *ptUnit, DWORD dwMode, DWORD dwLoadCels)
{
	DWORD eType;
	int nClassId;
	int nShownMode;

	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nShownMode = UnitGetAnimMode(ptUnit);
#line 1865
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nShownMode, D2_THIS_FILE, __LINE__);
	if (sgatPlayerClassSets[nClassId].adwLoaded[dwMode] != 0)
		return;
	if (sgatPlayerClassSets[nClassId].adwRequested[dwMode] == 0)
	{
		if (GfxUnitLoadSetAhead(ptUnit, dwMode, dwLoadCels) != 1)
		{
			sgatPlayerClassSets[nClassId].adwRequested[dwMode] = 0;
			sgatPlayerClassSets[nClassId].adwLoaded[dwMode] = 0;
		}
		else
			sgatPlayerClassSets[nClassId].adwRequested[dwMode] = 1;
	}
	else if (D2CMPSpriteCacheIsLoading(eType, dwMode, nClassId) == FALSE)
		sgatPlayerClassSets[nClassId].adwLoaded[dwMode] = 1;
}

static void __fastcall GfxUnitLoadPlayerModesAhead(UNIT *ptUnit, DWORD dwLoadCels)
{
	DWORD k;

	for (k = 0; k < sgdwNumPlayerSetModes; k++)
		GfxUnitLoadPlayerSetAhead(ptUnit, sgadwPlayerSetModes[k], dwLoadCels);
}

static inline void __fastcall GfxLoadNearSetsAhead(DWORD dwArg)
{
	GAMEROOM **pptNear;
	int nNumNear;
	GAMEROOM *hRoom;
	UNIT *ptPlayer;
	UNIT *ptUnit;
	DWORD dwRooms;
	DWORD eType;
	int nClassId;
	int nMode;
	DWORD i;
	DWORD dwLoading;	/* FIT: inline size; without the variable GfxUnitLoadMonsterModesAhead is expanded */

	ptPlayer = UnitGetPlayer();
	hRoom = UnitGetPathRoom(ptPlayer);
	if (hRoom == NULL)
		return;
	DungeonRoomGetNear(hRoom, &pptNear, &nNumNear);
	dwRooms = 0;
	for (i = 0; i < nNumNear; i++)
	{
		if (sgdwLevelSets != 0)
		{
			if (dwArg == 0 || sgdwNeedPlayDisc != 0)
			{
				if ((dwRooms++ & 31) != 0)
					UIDrawLoadingScreen(1);
			}
		}
		if (sgdwLevelSets == 0 && (DWORD)D2CMPSpriteCacheCountLoading() >= 30)
			return;
		for (ptUnit = pptNear[i]->ptUnitFirst; ptUnit != NULL; ptUnit = ptUnit->ptRoomNext)
		{
			eType = UnitGetType(ptUnit);
			nClassId = EngineReadClassId(ptUnit);
			nMode = UnitGetAnimMode(ptUnit);
#line 1954
			SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
			if (eType == UNIT_MONSTER)
			{
				if (nClassId < sgptDataTables->nMonsterStats && (nMode != 12 || sgptMonsterClassSets[nClassId].adwLoaded[12] == 0))
					GfxUnitLoadMonsterModesAhead(ptUnit, dwArg);
			}
			else if (eType == UNIT_PLAYER)
			{
				if (sgdwNeedPlayDisc != 0)
					dwArg = 0;
				GfxUnitLoadPlayerModesAhead(ptUnit, dwArg);
			}
			if (sgdwLevelSets == 0)
			{
				dwLoading = D2CMPSpriteCacheCountLoading();
				if (dwLoading >= 30)
					return;
			}
		}
	}
}

void __fastcall GfxPlayerRevive(UNIT *ptUnit)
{
	if (UnitIsDead(ptUnit) == FALSE && UnitGetType(ptUnit) == UNIT_PLAYER)
		PlayerOnMode(7, ptUnit, NULL, 1);
}

DWORD __fastcall GfxGetMemory(void)
{
	return sgdwGfxMemory;
}

DWORD __fastcall GfxGetCofMemory(void)
{
	return sgdwCofMemory;
}

DWORD __fastcall GfxGetCofMemoryMax(void)
{
	return sgdwCofMemoryMax;
}

void __fastcall GfxNoOpFirst(void)
{
}

void __fastcall GfxNoOpSecond(void)
{
}

static inline int GfxClassBase(int eClass)
{
	int nRunCount;
	int nRunIndex;

#line 4025
	D2ASSERT(eClass < NUM_MONSTERCLASS);
	MonsterTblsGetRun(eClass, &nRunCount, &nRunIndex);
	return eClass - nRunIndex;
}

GFXCLASSSETS * __fastcall GfxGetMonsterClassSets(DWORD dwClass)
{
	return &sgptMonsterClassSets[dwClass];
}

void __fastcall GfxUnitLoadAllMonsterSets(UNIT *ptUnit)
{
	DWORD eType;
	int nClassId;
	int nMode;
	DWORD dwLoadCels;

	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
#line 4197
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, D2_THIS_FILE, __LINE__);
	switch (eType)
	{
	case UNIT_MONSTER:
		if (nClassId < sgptDataTables->nMonsterStats)
		{
			sgptMonsterClassSets[nClassId].adwLoaded[nMode] = 0;
			sgptMonsterClassSets[nClassId].adwRequested[nMode] = 0;
			dwLoadCels = 1;
			if (UnitGetPathRoom(ptUnit) == NULL || D2GfxWindowUpdateMinimized() != FALSE || UIIsLoading() != 0)
				dwLoadCels = 0;
			GfxUnitLoadMonsterModesAhead(ptUnit, dwLoadCels);
		}
		break;
	}
}
