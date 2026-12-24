#define D2CRT_INLINE_SQRT
#include "D2Client.h"

DWORD __fastcall SoundSongRollBelow(DWORD nRange)
{
	D2SEED *ptSeed;

	ptSeed = &UnitGetPlayer()->tSeed;
	return ClientSeedRand(ptSeed, nRange);
}

DWORD __fastcall SoundSongRollBetween(DWORD dwFrom, DWORD dwTo)
{
	return SoundSongRollBelow(dwTo - dwFrom + 1) + dwFrom;
}

int __fastcall SoundSongRollSigned(int nRange)
{
	return SoundSongRollBelow((2 * nRange + 1)) - nRange;
}

long double __stdcall SoundSongCalcDistance(float flX, float flY)
{
	return sqrt(flX * flX + flY * flY);
}

float __stdcall ClientCalcLengthSquared(float fX, float fY)
{
	return fX * fX + fY * fY;
}

int __fastcall ClientCalcCircularDistance(int nA, int nB, int nCount)
{
	int nRemA, nRemB;
	int nDist1, nDist2, nDist3;

	if (!(nCount & (nCount - 1)))
	{
		nRemA = nA & (nCount - 1);
		nRemB = nB & (nCount - 1);
	}
	else
	{
		nRemA = nA % nCount;
		nRemB = nB % nCount;
	}
	nDist1 = ClientAbs(nRemB - nRemA);
	nDist2 = ClientAbs(nRemB - nRemA - nCount);
	nDist3 = ClientAbs(nRemA - nRemB - nCount);
	return ((ClientMin(nDist1, nDist2)) < nDist3) ? (ClientMin(nDist1, nDist2)) : nDist3;
}
