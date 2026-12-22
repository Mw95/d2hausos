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

#endif
