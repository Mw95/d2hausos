#include "../D2Common.h"
#include "Fog.h"

void __stdcall DungeonCalcSubtileToScreen(int *pnA, int *pnB)
{
	int nA, nB;

	nA = *pnA;
	nB = *pnB;
	*pnA = (nA - nB) * 16;
	*pnB = (nA + nB) * 8;
}

void __stdcall DungeonCalcScaledSubtileToScreen(int *pnA, int *pnB)
{
	int nA, nB;

	nA = *pnA;
	nB = *pnB;
	*pnA = (nA - nB) >> 1;
	*pnB = (nA + nB) >> 2;
}

void __stdcall DungeonCalcScreenToTile(int *pnA, int *pnB)
{
	int nA, nB;

	nA = *pnA;
	nB = *pnB;
	*pnA = (2 * nB + nA) / 160;
	*pnB = (2 * nB - nA) / 160;
}

void __stdcall DungeonCalcTileToScreen(int *pnA, int *pnB)
{
	int nA, nB;

	nA = *pnA;
	nB = *pnB;
	*pnA = (nA - nB) * 80;
	*pnB = ((nA + nB) * 80) >> 1;
}

void __stdcall DungeonCalcScreenToTileFloor(int nA, int nB, int *pnOut1, int *pnOut2)
{
	*pnOut1 = 2 * nB + nA;
	*pnOut2 = 2 * nB - nA;

	if (*pnOut1 < 0) *pnOut1 = *pnOut1 / 160 - 1;
	else *pnOut1 = *pnOut1 / 160;

	if (*pnOut2 < 0) *pnOut2 = *pnOut2 / 160 - 1;
	else *pnOut2 = *pnOut2 / 160;
}

void __stdcall DungeonCalcTileToScreenOffset(int nA, int nB, int *pnOut1, int *pnOut2)
{
	*pnOut1 = (nA - nB) * 80;
	*pnOut2 = (nA + nB) * 40;
	*pnOut1 -= 80;
	*pnOut2 += 80;
}

void __stdcall EnvComputeTileBoundsPair(int nA, int nB, int *pnOutC, int *pnOutD)
{
	*pnOutC = 2 * nB + nA;
	*pnOutD = 2 * nB - nA;

	if (*pnOutC < 0)
		*pnOutC = *pnOutC / 32 - 1;
	else
		*pnOutC = *pnOutC / 32;

	if (*pnOutD < 0)
		*pnOutD = *pnOutD / 32 - 1;
	else
		*pnOutD = *pnOutD / 32;
}

void __stdcall EnvComputeScreenOriginPair(int nA, int nB, int *pnOutC, int *pnOutD)
{
	*pnOutC = (nA - nB) * 16;
	*pnOutD = (nA + nB) * 8;
	*pnOutC = *pnOutC - 16;
	*pnOutD = *pnOutD + 16;
}

void __stdcall EnvTileToSubtilePair(int nA, int nB, int *pnOutA, int *pnOutB)
{
	*pnOutA = nA * 5;
	*pnOutB = nB * 5;
}

void __stdcall EnvSubtileToTilePair(int nA, int nB, int *pnOutA, int *pnOutB)
{
	*pnOutA = nA / 5;
	if (nA < 0)
		*pnOutA -= 1;
	*pnOutB = nB / 5;
	if (nB < 0)
		*pnOutB -= 1;
}

void __stdcall EnvScreenToTilePair(int *pnA, int *pnB)
{
	int nA, nB;

	nA = *pnA;
	nB = *pnB;
	*pnA = (2 * nB + nA) >> 5;
	*pnB = (2 * nB - nA) >> 5;
}

void __stdcall EnvScreenToTilePairRaw(int *pnA, int *pnB)
{
	int nA, nB;

	nA = *pnA;
	nB = *pnB;
	*pnA = 2 * nB + nA;
	*pnB = 2 * nB - nA;
}

void __stdcall EnvTileToSubtile(int *pnA, int *pnB)
{
	*pnA *= 5;
	*pnB *= 5;
}
