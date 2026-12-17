#ifndef D2RE_D2GLIDE_GLMINMAX_H
#define D2RE_D2GLIDE_GLMINMAX_H

static __inline int GlideMin(int nA, int nB)
{
	return nB < nA ? nB : nA;
}

static __inline int GlideMax(int nA, int nB)
{
	return nA < nB ? nB : nA;
}

#endif
