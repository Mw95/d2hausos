/* The statement logic of DrlgSeedRand follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#ifndef DRLGSEED_H
#define DRLGSEED_H
template <class T> __inline DWORD __fastcall DrlgSeedNext(T *ptSeed)
{
	ULARGE_INTEGER tNext;

	tNext.QuadPart = (unsigned __int64)ptSeed->dwLow * 1791398085 + ptSeed->dwHigh;
	ptSeed->dwHigh = tNext.HighPart;
	ptSeed->dwLow = tNext.LowPart;
	return ptSeed->dwLow;
}

template <class T> __inline int __fastcall DrlgSeedRand(T *ptSeed, int nRange)
{
	DWORD dwRoll;

	if (nRange <= 0)
		return 0;
	if ((DWORD)nRange & ((DWORD)nRange - 1))
	{
		dwRoll = DrlgSeedNext(ptSeed);
		return dwRoll % (DWORD)nRange;
	}
	else
	{
		dwRoll = DrlgSeedNext(ptSeed);
		return (nRange - 1) & dwRoll;
	}
}

#undef SeedNext
#undef SeedRand
#define SeedNext DrlgSeedNext
#define SeedRand DrlgSeedRand
#endif
