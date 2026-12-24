/* The statement logic of PathWFBuildLine (its loop) follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Path\\PathWF.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "PathLocal.h"
#define WF_MAX_STEPS	201

struct PATHDIROFFSET
{
	int			nX;
	int			nY;
};
static const struct PATHDIROFFSET sgcanWFDirOffsets[16] =
{
	{ 0, -1 }, { 1, -1 }, { 1, 0 }, { 1, 1 }, { 0, 1 }, { -1, 1 }, { -1, 0 }, { -1, -1 },
	{ 0, -1 }, { 1, -1 }, { 1, 0 }, { 1, 1 }, { 0, 1 }, { -1, 1 }, { -1, 0 }, { -1, -1 },
};

static const int sgcanWFDeltaDirection[9] =
{
	7, 0, 1, 6, -1, 2, 5, 4, 3,
};

static const int sgcanWFTurnA1[16] = { 6, 6, 0, 0, 2, 2, 4, 4, 6, 6, 0, 0, 2, 2, 4, 4 };
static const int sgcanWFTurnA2[16] = { 2, 2, 4, 4, 6, 6, 0, 0, 2, 2, 4, 4, 6, 6, 0, 0 };
static const int sgcanWFTurnB1[16] = { 2, 2, 4, 4, 6, 6, 0, 0, 2, 2, 4, 4, 6, 6, 0, 0 };
static const int sgcanWFTurnB2[16] = { 6, 0, 0, 2, 2, 4, 4, 6, 6, 0, 0, 2, 2, 4, 4, 6 };

struct WFPATH
{
 	int			nDir;
 	int			nLoopLen;
 	struct TARGETCOORD	tCur;
 	struct TARGETCOORD	tNext;
 	BOOL		fLastTry;
 	const int	*pnTurnFree;
 	const int	*pnTurnBlocked;
 	int			nMeet;
 	BOOL		fDone;
 	struct TARGETCOORD	atSteps[WF_MAX_STEPS];
};
typedef struct WFPATH WFPATH, *PTWFPATH;

static __inline BOOL PathWFTestNext(PTWFPATH ptPath, struct TARGETCOORD tCur, GAMEROOM *hRoom, DWORD dwPattern, DWORD dwMask)
{
	int nDir;

	nDir = ptPath->nDir;
	ptPath->tNext.wX = (WORD)(tCur.wX + sgcanWFDirOffsets[nDir].nX);
	ptPath->tNext.wY = (WORD)(tCur.wY + sgcanWFDirOffsets[nDir].nY);
	return CollisnTestPatternAny(hRoom, ptPath->tNext.wX, ptPath->tNext.wY, dwPattern, dwMask);
}

static __inline const int *PathWFBlockedTurns(PTWFPATH ptPath, int nHit)
{
	if (nHit > 0)
		return ptPath->pnTurnBlocked;
	return ptPath->pnTurnBlocked;
}

static __inline BOOL PathWFStep(PTPATHINFO ptPathInfo, PTWFPATH ptPath)
{
	GAMEROOM *hRoom;
	DWORD dwPattern;
	DWORD dwMask;
	struct TARGETCOORD tCur;
	BOOL fBlocked;

	hRoom = ptPathInfo->hRoomStart;
	dwPattern = ptPathInfo->dwCollisionPattern;
	dwMask = ptPathInfo->dwCollisionTestMask;
#line 290
	D2ASSERT((UnitGetType(ptPathInfo->ptPath->hUnit) == UNIT_PLAYER) || (UnitGetType(ptPathInfo->ptPath->hUnit) == UNIT_MONSTER));

	ptPath->fLastTry = FALSE;
	tCur.wX = ptPath->tCur.wX;
	tCur.wY = ptPath->tCur.wY;
	fBlocked = PathWFTestNext(ptPath, tCur, hRoom, dwPattern, dwMask);
	if (!fBlocked)
		return TRUE;
	ptPath->nDir = PathWFBlockedTurns(ptPath, fBlocked)[ptPath->nDir];
	fBlocked = PathWFTestNext(ptPath, tCur, hRoom, dwPattern, dwMask);
	if (!fBlocked)
		return TRUE;
	ptPath->nDir = PathWFBlockedTurns(ptPath, fBlocked)[ptPath->nDir];
	fBlocked = PathWFTestNext(ptPath, tCur, hRoom, dwPattern, dwMask);
	if (!fBlocked)
		return TRUE;
	ptPath->nDir = PathWFBlockedTurns(ptPath, fBlocked)[ptPath->nDir];
	ptPath->fLastTry = TRUE;
	if (!PathWFTestNext(ptPath, tCur, hRoom, dwPattern, dwMask))
		return TRUE;
	return FALSE;
}

static __inline void PathWFSplice(struct TARGETCOORD *ptLine, int *pnIndex, int nAt, int *pnCount, PTWFPATH ptPath)
{
	int nShift;
	int nLast;

	nShift = *pnIndex - nAt + ptPath->nLoopLen - 1;
	nLast = nAt + nShift;
	memmove(&ptLine[nLast + 1], &ptLine[nAt + 1], (*pnCount - (nAt + 1)) * sizeof(DWORD));
	memcpy(&ptLine[*pnIndex], ptPath->atSteps, ptPath->nLoopLen * sizeof(DWORD));
	*pnCount += nShift;
	*pnIndex = nLast + 1;
}

static __inline int PathWFDistanceSq(struct TARGETCOORD tFrom, struct TARGETCOORD tTo)
{
	int nDX, nDY;

	nDX = tFrom.wX - tTo.wX;
	nDY = tFrom.wY - tTo.wY;
	return nDY * nDY + nDX * nDX;
}

int __fastcall PathWFAroundObstacle(PTPATHINFO ptPathInfo, struct TARGETCOORD tFrom, struct TARGETCOORD *ptLine, int *pnIndex, int *pnCount, int nMaxLength, int nLineDir)
{
	PTWFPATH ptOther;
	PTWFPATH ptCurrPath;
	WFPATH tLeft = { 0, 0, { 0, 0 }, { 0, 0 }, FALSE, sgcanWFTurnA1, sgcanWFTurnB1, 0, FALSE, { 0 } };
	WFPATH tRight = { 0, 0, { 0, 0 }, { 0, 0 }, FALSE, sgcanWFTurnA2, sgcanWFTurnB2, 0, FALSE, { 0 } };
	PTWFPATH ptSwap;
	struct TARGETCOORD tBlocked;
	int nDir;
	int nAhead;
	int nStart;
	int i;
	int nDistLeft, nDistRight, nDistStart;

	ptOther = &tRight;
	ptCurrPath = &tLeft;
	tBlocked = ptLine[*pnIndex];
	nDir = sgcanWFDeltaDirection[(tBlocked.wY - tFrom.wY) * 3 - tFrom.wX + tBlocked.wX +
		4];
	tLeft.nDir = nDir + 1;
	tRight.nDir = nDir + 7;
	tRight.tCur = tFrom;
	tLeft.tCur = tFrom;

	do
	{
		if (!ptCurrPath->fDone)
		{
			if (PathWFStep(ptPathInfo, ptCurrPath))
			{
				if (ptCurrPath->nLoopLen > 0)
				{
					nAhead = 0;
					switch (nLineDir)
					{
					case 0:
						nAhead = tFrom.wY - ptCurrPath->tNext.wY;
						break;
					case 1:
						nAhead = ptCurrPath->tNext.wX - tFrom.wX;
						break;
					case 2:
						nAhead = ptCurrPath->tNext.wY - tFrom.wY;
						break;
					case 3:
						nAhead = tFrom.wX - ptCurrPath->tNext.wX;
						break;
					}
					if (nAhead > 0)
					{
						nAhead += *pnIndex - 1;
						if (nAhead < *pnCount && ptCurrPath->tNext.wX == ptLine[nAhead].wX && ptCurrPath->tNext.wY == ptLine[nAhead].wY)
						{
#line 443
							D2ASSERT(ptCurrPath->nLoopLen < nMaxLength);
							ptCurrPath->atSteps[ptCurrPath->nLoopLen] = ptCurrPath->tNext;
							ptCurrPath->nLoopLen++;
							ptCurrPath->atSteps[ptCurrPath->nLoopLen].wX = 0;
							PathWFSplice(ptLine, pnIndex, nAhead, pnCount, ptCurrPath);
							return ptCurrPath->nLoopLen;
						}
					}
				}

				if (ptOther->nLoopLen > 1)
				{
					if (ptCurrPath->nMeet != 0)
					{
						if (ptCurrPath->tNext.wX == ptOther->atSteps[ptCurrPath->nMeet - 2].wX && ptCurrPath->tNext.wY == ptOther->atSteps[ptCurrPath->nMeet - 2].wY)
						{
							ptLine[*pnIndex].wX = 0;
							*pnCount = *pnIndex;
							return 0;
						}
						ptCurrPath->nMeet = 0;
					}
					if (ptCurrPath->tNext.wX == ptOther->tCur.wX && ptCurrPath->tNext.wY == ptOther->tCur.wY)
						ptCurrPath->nMeet = ptOther->nLoopLen;
				}
				ptCurrPath->atSteps[ptCurrPath->nLoopLen] = ptCurrPath->tNext;
				ptCurrPath->nLoopLen++;
				ptCurrPath->tCur = ptCurrPath->tNext;
				ptCurrPath->nDir = ptCurrPath->pnTurnFree[ptCurrPath->nDir];
				if (ptCurrPath->nLoopLen >= nMaxLength - *pnCount - 1)
					ptCurrPath->fDone = TRUE;
			}
			else
				ptCurrPath->fDone = TRUE;
		}
		if (ptCurrPath->nMeet == 0)
		{
			ptSwap = ptCurrPath;
			ptCurrPath = ptOther;
			ptOther = ptSwap;
		}
	} while (!(tLeft.fDone || tRight.fDone));

	if (nMaxLength > 80)
	{
		ptLine[*pnIndex].wX = 0;
		*pnCount = *pnIndex;
		return 0;
	}
	nDistLeft = PathWFDistanceSq(tLeft.atSteps[tLeft.nLoopLen - 1], ptPathInfo->tTargetCoord);
	nDistRight = PathWFDistanceSq(tRight.atSteps[tRight.nLoopLen - 1], ptPathInfo->tTargetCoord);
	nDistStart = PathWFDistanceSq(ptPathInfo->tStartCoord, ptPathInfo->tTargetCoord);
	if (nDistRight <= nDistLeft)
	{
		if (nDistStart < nDistRight)
			return 0;
		nStart = *pnIndex;
		if (tRight.nLoopLen > 0)
		{
			for (i = 0; i < tRight.nLoopLen; i++)
				ptLine[nStart + i] = tRight.atSteps[i];
		}
		*pnIndex += tRight.nLoopLen;
	}
	else
	{
		if (nDistStart < nDistLeft)
			return 0;
		nStart = *pnIndex;
		if (tLeft.nLoopLen > 0)
		{
			for (i = 0; i < tLeft.nLoopLen; i++)
				ptLine[nStart + i] = tLeft.atSteps[i];
		}
		*pnIndex += tLeft.nLoopLen;
	}
	*pnCount = *pnIndex;
	ptLine[*pnIndex].wX = 0;
	return ptCurrPath->nLoopLen;
}

int __fastcall PathWFTurningSquares(struct TARGETCOORD tStart, struct TARGETCOORD *ptSteps, struct TARGETCOORD *ptLine, int nCount)
{
	int nPrevDX, nPrevDY;
	int nDX, nDY;
	int nRun;
	int nOut;
	int i;

	if (nCount < 2)
	{
		if (nCount == 1)
		{
			*ptSteps = *ptLine;
			return 1;
		}
		return 0;
	}
	i = 0;
	nOut = 0;
	nPrevDX = ptLine[0].wX - tStart.wX;
	nPrevDY = ptLine[0].wY - tStart.wY;
	nRun = 0;
	for (; i < nCount - 1; i++)
	{
		nDX = ptLine[i + 1].wX - ptLine[i].wX;
		nDY = ptLine[i + 1].wY - ptLine[i].wY;
		if (nDX == nPrevDX && nDY == nPrevDY)
			nRun++;
		else if (nRun > 0)
		{
			ptSteps[nOut++] = ptLine[i];
			nRun = 0;
		}
		else if (nPrevDX == nDX || nPrevDY == nDY)
		{
			ptSteps[nOut++] = ptLine[i];
			nRun = 0;
		}
		else
		{
			nRun = 1;
			nDX = -2;
		}
		nPrevDY = nDY;
		nPrevDX = nDX;
	}
	if (i < nCount)
		ptSteps[nOut++] = ptLine[i];
	return nOut;
}

static int PathWFBuildLine(struct TARGETCOORD tFrom, struct TARGETCOORD tTo, int nMax, int *pnLineDir, struct TARGETCOORD *ptLine)
{
	int nDX, nDY;
	int nStepX, nStepY;
	WORD wX, wY;
	int nCount;
	int nError;
	int nLeft;

	nMax--;
	*pnLineDir = 0;
	nDX = tTo.wX - tFrom.wX;
	nDY = tTo.wY - tFrom.wY;
	nCount = 0;
	if (nDX < 0)
	{
		nDX = -nDX;
		nStepX = -1;
	}
	else
		nStepX = 1;
	if (nDY < 0)
	{
		nDY = -nDY;
		nStepY = -1;
	}
	else
		nStepY = 1;
	if (nDX == 0)
	{
		if (nDY > 0)
		{
			wY = tFrom.wY;
			*pnLineDir = nStepY > 0 ? 2 : 0;
			if (nDY > nMax)
			{
				ptLine[-1].wX = 0;
				return 0;
			}
			for (nLeft = nDY; nLeft != 0; nLeft--)
			{
				wY += (WORD)nStepY;
				ptLine[nCount].wX = tFrom.wX;
				ptLine[nCount].wY = wY;
				nCount++;
			}
		}
	}
	else
	{
		wX = tFrom.wX;
		wY = tFrom.wY;
		if (nDY == 0)
		{
			*pnLineDir = nStepX > 0 ? 1 : 3;
			if (nDX > nMax)
			{
				ptLine[-1].wX = 0;
				return 0;
			}
			for (nLeft = nDX; nLeft != 0; nLeft--)
			{
				wX += (WORD)nStepX;
				ptLine[nCount].wX = wX;
				ptLine[nCount].wY = tFrom.wY;
				nCount++;
			}
		}
		else if (nDX >= nDY)
		{
			*pnLineDir = nStepX > 0 ? 1 : 3;
			if (nDX > nMax)
			{
				ptLine[-1].wX = 0;
				return 0;
			}
			nError = 0;
			for (nLeft = nDX; nLeft != 0; nLeft--)
			{
				wX += (WORD)nStepX;
				nError += nDY;
				if (nError >= nDX)
				{
					nError -= nDX;
					wY += (WORD)nStepY;
				}
				ptLine[nCount].wX = wX;
				ptLine[nCount].wY = wY;
				nCount++;
			}
		}
		else
		{
			*pnLineDir = nStepY > 0 ? 2 : 0;
			if (nDY > nMax)
			{
				ptLine[-1].wX = 0;
				return 0;
			}
			nError = 0;
			for (nLeft = nDY; nLeft != 0; nLeft--)
			{
				wY += (WORD)nStepY;
				nError += nDX;
				if (nError >= nDY)
				{
					nError -= nDY;
					wX += (WORD)nStepX;
				}
				ptLine[nCount].wX = wX;
				ptLine[nCount].wY = wY;
				nCount++;
			}
		}
	}
	ptLine[nCount].wX = 0;
	return nCount;
}

int __fastcall PathWFFindLineDetour(PTPATHINFO ptPathInfo)
{
	PTPATH ptPath;
	struct TARGETCOORD atLine[MAXPATHLEN];
	struct TARGETCOORD tStart;
	struct TARGETCOORD tFrom;
	struct TARGETCOORD tTarget;
	GAMEROOM *hRoom;
	DWORD dwPattern;
	DWORD dwMask;
	int nReach;
	int nLineDir;
	int nCount;
	int i;

	ptPath = ptPathInfo->ptPath;
#line 685
	D2ASSERT((UnitGetType(ptPathInfo->ptPath->hUnit) == UNIT_PLAYER) || (UnitGetType(ptPathInfo->ptPath->hUnit) == UNIT_MONSTER));

	hRoom = ptPathInfo->hRoomStart;
	dwPattern = ptPathInfo->dwCollisionPattern;
	dwMask = ptPathInfo->dwCollisionTestMask;
	i = 0;
	tStart = ptPathInfo->tStartCoord;
	tTarget = ptPathInfo->tTargetCoord;
	tFrom = tStart;
	nReach = ptPath->bDistMax;
	if (ptPath->hTarget != NULL && ptPath->bDistMax < 40)
		nReach = 40;
	nCount = PathWFBuildLine(tStart, tTarget, nReach, &nLineDir, atLine);
	if (nCount <= 2)
		return 0;
	for (; i < nCount; i++)
	{
		if (CollisnTestPatternAny(hRoom, atLine[i].wX, atLine[i].wY, dwPattern, dwMask) && !PathWFAroundObstacle(ptPathInfo, tFrom, atLine, &i, &nCount, nReach - i, nLineDir))
			return PathWFTurningSquares(tStart, ptPath->atSteps, atLine, i);
		tFrom = atLine[i];
	}
	if (nCount == 0)
		return 0;
	return PathWFTurningSquares(tStart, ptPath->atSteps, atLine, nCount);
}
