#ifndef MINMAX_H
#define MINMAX_H

static __inline int D2Max(int nA, int nB)
{
	return nA > nB ? nA : nB;
}

static __inline int D2Min(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

static __inline int D2Clamp(int nValue, int nLow, int nHigh)
{
	return D2Min(D2Max(nValue, nLow), nHigh);
}

static __inline int D2Abs(int nValue)
{
	return nValue < 0 ? -nValue : nValue;
}

#endif
