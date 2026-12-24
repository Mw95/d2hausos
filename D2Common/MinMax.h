#ifndef MATCH_MINMAX_H
#define MATCH_MINMAX_H

static __inline int D2CommonMin(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

static __inline int D2CommonMax(int nA, int nB)
{
	return nA > nB ? nA : nB;
}

static __inline int D2CommonAbs(int n)
{
	return n < 0 ? -n : n;
}

#endif
