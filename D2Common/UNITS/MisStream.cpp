/* The statement logic of MisStreamCreate and MisStreamFree follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Units\\MisStream.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "UnitsLocal.h"

struct MISSTREAM
{
	HUNIT *phUnits;
	int nUnits;
};
typedef struct MISSTREAM MISSTREAM, *PTMISSTREAM;

void __stdcall MisStreamCreate(HUNIT hMissile)
{
	PTMISSTREAM ptStream;

	if (MissileGetStream(hMissile) == NULL)
	{
#line 46
		ptStream = (PTMISSTREAM)D2ALLOCPOOL(UnitReadPool(hMissile), sizeof(MISSTREAM));
		memset(ptStream, 0, sizeof(MISSTREAM));
		MissileSetStream(hMissile, ptStream);
	}
}

void __stdcall MisStreamFree(HUNIT hMissile)
{
	PTMISSTREAM ptStream;

	ptStream = MissileGetStream(hMissile);
	if (ptStream != NULL)
	{
		if (ptStream->phUnits != NULL)
#line 59
			D2FREEPOOL(UnitReadPool(hMissile), ptStream->phUnits);
#line 60
		D2FREEPOOL(UnitReadPool(hMissile), ptStream);
	}
}

static BOOL __fastcall sTestAnyUnit(HUNIT hUnit, void *pParam)
{
	return TRUE;
}

void __stdcall MisStreamHitUnits(HUNIT hMissile, DWORD dwPattern, int nSize, PFNMISSTREAMHIT pfnHit)
{
	PTPATH ptPath;
	struct TARGETCOORD *ptSteps;
	PTGAMEROOM hRoom;
	HUNIT hUnit;
	int nSteps;
	int nX;
	int nY;
	int i;

	ptPath = hMissile->ptPath;
	PathSetType(ptPath, 16);
	PathCompute(ptPath, hMissile, FALSE);
	nSteps = PathGetSteps(ptPath, &ptSteps);
	hRoom = UnitGetPathRoom(hMissile);
	for (i = 0; i < nSteps; i++)
	{
		nX = ptSteps[i].wX;
		nY = ptSteps[i].wY;
		if (CollisnTestSize(hRoom, nX, nY, nSize, dwPattern))
		{
			hUnit = UnitUtilFindUnitAtPoint(hRoom, nX, nY, sTestAnyUnit, NULL, nSize);
			if (hUnit != NULL)
			{
#line 113
				D2ASSERTCODE(pfnHit);
				pfnHit(hMissile, hUnit);
			}
		}
	}
}

void __stdcall MisStreamUpdate(void *pGame, HUNIT hMissile, int nRange, int nStepRange, PFNMISSTREAMCREATE pfnCreate, PFNMISSTREAMFREE pfnFree)
{
	PTPATH ptPath;
	struct TARGETCOORD *ptSteps;
	PTMISSTREAM ptStream;
	BOOL fExtra;
	int nSteps;
	int nNeeded;
	int nUnits;
	int nSkip;
	int nSkipped;
	int nExtra;
	int nPhase;
	int nLeft;
	int nX;
	int nY;
	BYTE bDirection;
	int nCount;
	int i;
	int j;

	ptPath = hMissile->ptPath;
	PathSetType(ptPath, 16);
	PathCompute(ptPath, hMissile, FALSE);
	nSteps = PathGetSteps(ptPath, &ptSteps);
	if (nSteps == 0 || nSteps == 1)
		return;
	ptStream = MissileGetStream(hMissile);
#line 138
	D2ASSERT(ptStream);
	fExtra = FALSE;
	nNeeded = nRange / nStepRange;
	nUnits = nSteps - 1;
	nSteps--;
	if (nSteps < nNeeded)
	{
		nUnits = nNeeded;
		fExtra = TRUE;
	}
	if (ptStream->nUnits == 0)
	{
		ptStream->nUnits = nUnits;
#line 151
		ptStream->phUnits = (HUNIT *)D2ALLOCPOOL(UnitReadPool(hMissile), nUnits * sizeof(HUNIT));
		memset(ptStream->phUnits, 0, nUnits * sizeof(HUNIT));
	}
	else if (ptStream->nUnits < nUnits)
	{
#line 154
		ptStream->phUnits = (HUNIT *)ErrorManagerPoolRealloc(UnitReadPool(hMissile), ptStream->phUnits, nUnits * sizeof(HUNIT), D2_THIS_FILE, __LINE__, 0);
	}
	nSkip = nSteps / nNeeded;
	nExtra = 0;
	if (fExtra)
		nExtra = (nNeeded - nSteps) * 4 / nSteps;
	nPhase = 4;
	nLeft = nRange;
#line 169
	D2ASSERTCODE(pfnCreate);
	nSkipped = 0;
	for (i = 0; i < nSteps; i++)
	{
		nX = ptSteps[i].wX;
		nY = ptSteps[i].wY;
		bDirection = (BYTE)StepGetSquareDirection(ptSteps[i + 1].wX, ptSteps[i + 1].wY, nX, nY);
		if (nSkipped >= nSkip && nRange != 0)
		{
			nSkipped = 1;
			ptStream->phUnits[i] = pfnCreate(hMissile, ptStream->phUnits[i], nX, nY, nLeft, 1, bDirection);
			nLeft -= nStepRange;
			if (fExtra)
			{
				nCount = nExtra / 4;
				if (nPhase < nExtra % 4)
					nCount++;
				nPhase--;
				if (nPhase <= 0)
					nPhase = 4;
				for (j = 0; j < nCount; j++)
				{
					ptStream->phUnits[i] = pfnCreate(pGame, ptStream->phUnits[i], nX, nY, nLeft, 2, bDirection);
					nLeft -= nStepRange;
				}
			}
		}
		else
		{
			nSkipped++;
			ptStream->phUnits[i] = pfnCreate(pGame, ptStream->phUnits[i], nX, nY, nLeft, 0, bDirection);
		}
	}
	for (; i < ptStream->nUnits; i++)
	{
		pfnFree(ptStream->phUnits[i]);
		ptStream->phUnits[i] = NULL;
	}
}
