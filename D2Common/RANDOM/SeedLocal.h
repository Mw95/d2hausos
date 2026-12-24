#ifndef MATCH_SEEDLOCAL_H
#define MATCH_SEEDLOCAL_H

static __inline DWORD SeedRollNext(D2SEED *ptSeed)
{
	unsigned __int64 qwNext;

	qwNext = (unsigned __int64)ptSeed->dwLow * 1791398085 + ptSeed->dwHigh;
	ptSeed->dwLow = (DWORD)qwNext;
	ptSeed->dwHigh = (DWORD)(qwNext >> 32);
	return ptSeed->dwLow;
}

static __inline DWORD SeedRollRange(D2SEED *ptSeed, int nRange)
{
	if (nRange <= 0)
		return 0;
	if (nRange & (nRange - 1))
		return SeedRollNext(ptSeed) % (DWORD)nRange;
	return SeedRollNext(ptSeed) & (nRange - 1);
}

static __inline int SeedRollBetween(D2SEED *ptSeed, int nLow, int nHigh)
{
	if (nLow >= nHigh)
		return nLow;
	return SeedRollRange(ptSeed, nHigh - nLow + 1) + nLow;
}

#endif
