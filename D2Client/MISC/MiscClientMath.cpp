#include "D2Client.h"

#line 8
extern int ClientMathAbs(int n);   __inline int ClientMathAbs(int n)
{
	return n < 0 ? -n : n;
}

#line 3
float __stdcall ClientCalcLengthSquared(float fX, float fY)
{
	return fX * fX + fY * fY;
}

#line 13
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
	nDist1 = ClientMathAbs(nRemB - nRemA);
	nDist2 = ClientMathAbs(nRemB - nRemA - nCount);
	nDist3 = ClientMathAbs(nRemA - nRemB - nCount);
	return ((nDist1 < nDist2 ? nDist1 : nDist2) < nDist3) ? (nDist1 < nDist2 ? nDist1 : nDist2) : nDist3;
}
