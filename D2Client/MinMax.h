#ifndef MINMAX_H
#define MINMAX_H

static __inline int D2Max(int nA, int nB)
{
	int nMax;

	if (nA > nB)
		nMax = nA;
	else
		nMax = nB;
	return nMax;
}

static __inline int D2Min(int nA, int nB)
{
	int nMin;

	if (nA < nB)
		nMin = nA;
	else
		nMin = nB;
	return nMin;
}

#endif
