#ifndef D2RE_D2DIRECT3D_D3DMINMAX_H
#define D2RE_D2DIRECT3D_D3DMINMAX_H

static __inline int D3DIntMin(int nA, int nB)
{
	return nB < nA ? nB : nA;
}

static __inline int D3DIntMax(int nA, int nB)
{
	return nA < nB ? nB : nA;
}

#endif
