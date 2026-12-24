#ifndef CLIENTSEED_H
#define CLIENTSEED_H
#define ClientSeedNext(ptSeed) ClientSeedNextT((D2SEED *)(ptSeed))
template <class T> __inline DWORD __fastcall ClientSeedNextT(T ptSeed)
{
	ULARGE_INTEGER tNext;

	tNext.QuadPart = (unsigned __int64)ptSeed->dwLow * 1791398085 + ptSeed->dwHigh;
	ptSeed->dwHigh = tNext.HighPart;
	ptSeed->dwLow = tNext.LowPart;
	return ptSeed->dwLow;
}

#define ClientSeedRand(ptSeed, nRange) ClientSeedRandT((D2SEED *)(ptSeed), (nRange))
template <class T> __inline int __fastcall ClientSeedRandT(T ptSeed, int nRange)
{
	DWORD dwRoll;

	if (nRange <= 0)
		return 0;
	if ((DWORD)nRange & ((DWORD)nRange - 1))
	{
		dwRoll = ClientSeedNext(ptSeed);
		return dwRoll % (DWORD)nRange;
	}
	dwRoll = ClientSeedNext(ptSeed);
	return (nRange - 1) & dwRoll;
}

static __inline int ClientSeedBetween(D2SEED *ptSeed, int nLow, int nHigh)
{
	int nRange = nHigh - nLow;

	if (nRange <= 0)
		return nLow;
	if (nRange & (nRange - 1))
		return ClientSeedNext(ptSeed) % (DWORD)nRange + nLow;
	return (ClientSeedNext(ptSeed) & (nRange - 1)) + nLow;
}

#endif
