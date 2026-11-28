#include "Storm.h"
#include <float.h>
#include "StormTpl.h"

#define SRGN_AND			1
#define SRGN_OR				2
#define SRGN_XOR			3
#define SRGN_DIFF			4
#define SRGN_SPLIT			5
#define SRGN_PARAM			6

#define SOURCE_NEW			1
#define SOURCE_OVERLAP		2
#define SOURCE_NOAREA		65536

struct RECTF
{
	float		flLeft;
	float		flTop;
	float		flRight;
	float		flBottom;
};

struct _SOURCE
{
	RECTF		tRect;
	DWORD		dwParam;
	DWORD		dwSequence;
	DWORD		dwFlags;
};

struct _FOUNDPARAM
{
	DWORD		dwParam;
	DWORD		dwSequence;
};

template <class T> inline T *SRgnArrayNew(TSGrowableArray<T> *ptArray)
{
	return ptArray->AddEmpty();
}
template <class T> inline void SRgnArraySetCount(TSGrowableArray<T> *ptArray, DWORD dwCount)
{
	ptArray->SetCount(dwCount);
}

typedef TSGrowableArray<_SOURCE> SOURCEARRAY;
typedef TSGrowableArray<RECTF> RECTFARRAY;
typedef TSGrowableArray<_FOUNDPARAM> FOUNDARRAY;

struct RGN : TSHashObject<RGN, HASHKEY_NONE>
{
	SOURCEARRAY	tSources;
	RECTFARRAY	tRects;
	FOUNDARRAY	tFoundParams;
	RECTF		tFoundRect;
	DWORD		dwSequence;
	BOOL		fRectsDirty;
};

typedef struct HREGION__ { int unused; } *HREGION;
typedef struct HLOCKEDREGION__ { int unused; } *HLOCKEDREGION;

static TSExportTableSync<RGN, HREGION, HLOCKEDREGION, CCritSect, 1> sgtRgnTable;

void __fastcall SRgnReset(RGN *ptRgn);
void __fastcall SRgnCombineSource(SOURCEARRAY *ptSources, DWORD dwFirst, DWORD dwCount, BOOL fOverlap,
	const RECTF *prc, DWORD dwParam, DWORD dwOrder);
void __fastcall SRgnCompactSources(SOURCEARRAY *ptSources);
void __fastcall SRgnApplyMode(SOURCEARRAY *ptSources, int nMode);
void __fastcall SRgnFindParams(RGN *ptRgn, const RECTF *prc);
void __fastcall SRgnBuildRects(RGN *ptRgn);
void __fastcall SRgnRectfArrayMerge(RECTFARRAY *ptRects);
void __fastcall SRgnRectfArrayAddClipped(RECTFARRAY *ptRects, DWORD dwFirst, DWORD dwCount,
	const RECTF *prc);
int __cdecl SRgnCompareParams(const void *p1, const void *p2);
int __cdecl SRgnCompareRects(const void *p1, const void *p2);

static __inline BOOL SRgnRectfIsSet(const RECTF *prc)
{
	return prc->flLeft < prc->flRight && prc->flTop < prc->flBottom;
}

static __inline BOOL SRgnRectfMeets(const RECTF *prc, const RECTF *prcOther)
{
	return prc->flLeft < prcOther->flRight && prc->flTop < prcOther->flBottom
		&& prc->flRight > prcOther->flLeft && prc->flBottom > prcOther->flTop;
}

static __inline BOOL SRgnRectfEqual(const RECTF *prc, const RECTF *prcOther)
{
	return prc->flLeft == prcOther->flLeft && prc->flTop == prcOther->flTop
		&& prc->flRight == prcOther->flRight && prc->flBottom == prcOther->flBottom;
}

static __inline void SRgnRectfClear(RECTF *prc)
{
	prc->flLeft = FLT_MAX;
	prc->flTop = FLT_MAX;
	prc->flRight = FLT_MAX;
	prc->flBottom = FLT_MAX;
}

static __inline void SRgnSourceClear(SOURCEARRAY *ptSources, DWORD dwIndex)
{
	_SOURCE *ptSource = &(*ptSources)[dwIndex];

	SRgnRectfClear(&ptSource->tRect);
	ptSource->dwParam = 0;
	ptSource->dwSequence = (DWORD)-1;
	ptSource->dwFlags = 0;
}

static __inline void SRgnAddSource(SOURCEARRAY *ptSources, const RECTF *prc, DWORD dwParam, DWORD dwOrder,
	DWORD dwFlags)
{
	_SOURCE *ptSource;

	ptSource = SRgnArrayNew(ptSources);
	ptSource->tRect = *prc;
	ptSource->dwParam = dwParam;
	ptSource->dwSequence = dwOrder;
	ptSource->dwFlags = dwFlags;
}

static __inline void SRgnAddRect(RECTFARRAY *ptRects, const RECTF *prc)
{
	RECTF *prcNew = SRgnArrayNew(ptRects);

	*prcNew = *prc;
}

static __inline void SRgnDeleteRect(RECTFARRAY *ptRects, DWORD dwIndex)
{
	RECTF *prc = &(*ptRects)[dwIndex];

	SRgnRectfClear(prc);
}

void __stdcall SRgnClear(HANDLE hRgn)
{
	RGN *ptRgn;
	int nLocked;

	VALIDATEBEGIN;
	VALIDATE(hRgn);
	VALIDATEENDVOID;
	ptRgn = sgtRgnTable.Lock((DWORD)(INT_PTR)hRgn, &nLocked, FALSE);
	if (ptRgn)
		SRgnReset(ptRgn);
	sgtRgnTable.Unlock(nLocked);
}

void __fastcall SRgnReset(RGN *ptRgn)
{
	ptRgn->tSources.RemoveAll();
	ptRgn->tRects.RemoveAll();
	ptRgn->tFoundParams.RemoveAll();
	SRgnRectfClear(&ptRgn->tFoundRect);
	ptRgn->dwSequence = 0;
	ptRgn->fRectsDirty = FALSE;
}

void __stdcall SRgnCombineRectf(HANDLE hRgn, const RECTF *prc, DWORD dwParam, int nMode)
{
	RGN *ptRgn;
	int nLocked;

	VALIDATEBEGIN;
	VALIDATE(hRgn);
	VALIDATE(prc);
	VALIDATE(nMode >= SRGN_AND);
	VALIDATE(nMode <= SRGN_PARAM);
	VALIDATEENDVOID;
	ptRgn = sgtRgnTable.Lock((DWORD)(INT_PTR)hRgn, &nLocked, FALSE);
	if (ptRgn)
	{
		if (nMode == SRGN_OR || nMode == SRGN_PARAM)
		{
			if (SRgnRectfIsSet(prc))
				SRgnAddSource(&ptRgn->tSources, prc, dwParam, ++ptRgn->dwSequence,
					nMode == SRGN_PARAM ? SOURCE_NOAREA : 0);
		}
		else
		{
			if (SRgnRectfIsSet(prc))
				SRgnCombineSource(&ptRgn->tSources, 0, ptRgn->tSources.Count(), FALSE, prc, dwParam,
					++ptRgn->dwSequence);
			SRgnApplyMode(&ptRgn->tSources, nMode);
			SRgnCompactSources(&ptRgn->tSources);
		}
		ptRgn->fRectsDirty = TRUE;
		SRgnRectfClear(&ptRgn->tFoundRect);
	}
	sgtRgnTable.Unlock(nLocked);
}

void __fastcall SRgnCombineSource(SOURCEARRAY *ptSources, DWORD dwFirst, DWORD dwCount, BOOL fOverlap,
	const RECTF *prc, DWORD dwParam, DWORD dwOrder)
{
	BOOL fOverlaps = fOverlap;

	for (DWORD i = dwFirst; i < dwCount; i++)
	{
		const RECTF *prcSource = &(*ptSources)[i].tRect;

		if (SRgnRectfMeets(prc, prcSource))
		{
			if (SRgnRectfEqual(prc, prcSource))
			{
				(*ptSources)[i].dwFlags |= SOURCE_OVERLAP;
				fOverlaps = TRUE;
				continue;
			}

			const RECTF *aprc[2] = {prc, prcSource};
			int nMinLeft = aprc[0]->flLeft > aprc[1]->flLeft;
			int nMaxLeft = aprc[1]->flLeft > aprc[0]->flLeft;
			int nMinTop = aprc[0]->flTop > aprc[1]->flTop;
			int nMaxTop = aprc[1]->flTop > aprc[0]->flTop;
			int nMinRight = aprc[0]->flRight > aprc[1]->flRight;
			int nMaxRight = aprc[1]->flRight > aprc[0]->flRight;
			int nMinBottom = aprc[0]->flBottom > aprc[1]->flBottom;
			int nMaxBottom = aprc[1]->flBottom > aprc[0]->flBottom;
			RECTF atPart[5] = {{aprc[nMinTop]->flLeft, aprc[nMinTop]->flTop, aprc[nMinTop]->flRight,
			                    aprc[nMaxTop]->flTop},
			                   {aprc[nMaxBottom]->flLeft, aprc[nMinBottom]->flBottom, aprc[nMaxBottom]->flRight,
			                    aprc[nMaxBottom]->flBottom},
			                   {aprc[nMinLeft]->flLeft, aprc[nMaxTop]->flTop, aprc[nMaxLeft]->flLeft,
			                    aprc[nMinBottom]->flBottom},
			                   {aprc[nMinRight]->flRight, aprc[nMaxTop]->flTop, aprc[nMaxRight]->flRight,
			                    aprc[nMinBottom]->flBottom},
			                   {aprc[nMaxLeft]->flLeft, aprc[nMaxTop]->flTop, aprc[nMinRight]->flRight,
			                    aprc[nMinBottom]->flBottom}};

			BOOL afIn[5][2];
			{
				for (DWORD k = 0; k < 5; k++)
					if (!SRgnRectfIsSet(&atPart[k]))
						afIn[k][0] = afIn[k][1] = FALSE;
					else
						for (DWORD j = 0; j < 2; j++)
							afIn[k][j] = SRgnRectfMeets(&atPart[k], aprc[j]);
			}

			for (DWORD k = 0; k < 5; k++)
			{
				if (afIn[k][0])
					SRgnCombineSource(ptSources, i + 1, dwCount, fOverlaps || afIn[k][1], &atPart[k], dwParam,
						dwOrder);
				if (afIn[k][1])
					SRgnAddSource(ptSources, &atPart[k], (*ptSources)[i].dwParam, (*ptSources)[i].dwSequence,
						((*ptSources)[i].dwFlags & ~(SOURCE_NEW | SOURCE_OVERLAP))
						| (afIn[k][0] ? SOURCE_OVERLAP : 0));
			}

			SRgnSourceClear(ptSources, i);
			return;
		}
	}

	SRgnAddSource(ptSources, prc, dwParam, dwOrder, SOURCE_NEW | (fOverlaps ? SOURCE_OVERLAP : 0));
}

void __fastcall SRgnCompactSources(SOURCEARRAY *ptSources)
{
	DWORD i = 0;
	DWORD dwCount;

	for (dwCount = ptSources->Count(); i < dwCount; dwCount = ptSources->Count())
		if (!SRgnRectfIsSet(&(*ptSources)[i].tRect))
		{
			(*ptSources)[i] = (*ptSources)[dwCount - 1];
			SRgnArraySetCount(ptSources, dwCount - 1);
		}
		else
			++i;
}

void __fastcall SRgnApplyMode(SOURCEARRAY *ptSources, int nMode)
{
	_SOURCE *ptSource;
	DWORD dwDrop;
	DWORD i;

	for (i = 0; i < ptSources->m_count; i++)
	{
		ptSource = &ptSources->m_data[i];
		switch (nMode)
		{
		case SRGN_AND:
			dwDrop = (~ptSource->dwFlags >> 1) & 1;
			break;
		case SRGN_SPLIT:
			dwDrop = ptSource->dwFlags & SOURCE_NEW;
			break;
		case SRGN_DIFF:
			dwDrop = ptSource->dwFlags & (SOURCE_NEW | SOURCE_OVERLAP);
			break;
		case SRGN_XOR:
			dwDrop = ptSource->dwFlags & SOURCE_OVERLAP;
			break;
		default:
			dwDrop = 0;
			break;
		}
		if (dwDrop)
			SRgnSourceClear(ptSources, i);
		ptSource->dwFlags = 0;
	}
}

void __stdcall SRgnCombineRect(HANDLE hRgn, const RECT *prc, DWORD dwParam, int nMode)
{
	RECTF rcf;

	VALIDATEBEGIN;
	VALIDATE(prc);
	VALIDATEENDVOID;
	rcf.flLeft = (float)prc->left;
	rcf.flTop = (float)prc->top;
	rcf.flRight = (float)prc->right;
	rcf.flBottom = (float)prc->bottom;
	SRgnCombineRectf(hRgn, &rcf, dwParam, nMode);
}

void __stdcall SRgnCreate(HANDLE *phRgn, DWORD dwReserved)
{
	RGN *ptRgn;
	int nLocked;

	VALIDATEBEGIN;
	if (!phRgn)
		VALIDATE(0);
	else
		*phRgn = NULL;
	VALIDATE(!dwReserved);
	VALIDATEENDVOID;
	ptRgn = sgtRgnTable.NewLock((DWORD *)phRgn, &nLocked);
	SRgnReset(ptRgn);
	sgtRgnTable.Unlock(nLocked);
}

void __stdcall SRgnDelete(HANDLE hRgn)
{
	VALIDATEBEGIN;
	VALIDATE(hRgn);
	VALIDATEENDVOID;
	sgtRgnTable.Delete((DWORD)(INT_PTR)hRgn);
}

void __fastcall SRgnTableDestroy(void)
{
	sgtRgnTable.Destroy();
}

void __stdcall SRgnDuplicate(HANDLE hRgn, HANDLE *phNew, DWORD dwReserved)
{
	RGN *ptSource;
	RGN *ptRgn;
	int nSourceLocked;
	int nLocked;

	VALIDATEBEGIN;
	if (!phNew)
		VALIDATE(0);
	else
		*phNew = NULL;
	VALIDATE(hRgn);
	VALIDATE(!dwReserved);
	VALIDATEENDVOID;
	ptSource = sgtRgnTable.Lock((DWORD)(INT_PTR)hRgn, &nSourceLocked, FALSE);
	if (!ptSource)
		return;
	ptRgn = sgtRgnTable.NewLock((DWORD *)phNew, &nLocked);
	*ptRgn = *ptSource;
	sgtRgnTable.Unlock(nLocked);
	sgtRgnTable.Unlock(nSourceLocked);
}

void __stdcall SRgnGetBoundingRectf(HANDLE hRgn, RECTF *prc)
{
	RGN *ptRgn;
	int nLocked;

	VALIDATEBEGIN;
	VALIDATE(hRgn);
	VALIDATE(prc);
	VALIDATEENDVOID;
	prc->flLeft = FLT_MAX;
	prc->flTop = FLT_MAX;
	prc->flRight = FLT_MIN;
	prc->flBottom = FLT_MIN;
	ptRgn = sgtRgnTable.Lock((DWORD)(INT_PTR)hRgn, &nLocked, FALSE);
	if (!ptRgn)
		return;

	_SOURCE *ptSources = ptRgn->tSources.Ptr();
	DWORD dwSources = ptRgn->tSources.Count();

	for (DWORD i = 0; i < dwSources; ++i)
		if (!(ptSources[i].dwFlags & SOURCE_NOAREA))
		{
			prc->flLeft = min(prc->flLeft, ptSources[i].tRect.flLeft);
			prc->flTop = min(prc->flTop, ptSources[i].tRect.flTop);
			prc->flRight = max(prc->flRight, ptSources[i].tRect.flRight);
			prc->flBottom = max(prc->flBottom, ptSources[i].tRect.flBottom);
		}
	sgtRgnTable.Unlock(nLocked);

	if (!SRgnRectfIsSet(prc))
		SMemZero(prc, sizeof(RECTF));
}

void __stdcall SRgnGetBoundingRect(HANDLE hRgn, RECT *prc)
{
	RECTF rcf;

	VALIDATEBEGIN;
	VALIDATE(prc);
	VALIDATEENDVOID;
	SRgnGetBoundingRectf(hRgn, &rcf);
	prc->left = (LONG)rcf.flLeft;
	prc->top = (LONG)rcf.flTop;
	prc->right = (LONG)rcf.flRight;
	prc->bottom = (LONG)rcf.flBottom;
}

void __stdcall SRgnGetRectParamsf(HANDLE hRgn, const RECTF *prc, DWORD *pdwCount, DWORD *pdwParams)
{
	RGN *ptRgn;
	int nLocked;

	VALIDATEBEGIN;
	VALIDATE(hRgn);
	VALIDATE(prc);
	VALIDATE(pdwCount);
	VALIDATEENDVOID;
	if (!SRgnRectfIsSet(prc))
	{
		*pdwCount = 0;
		return;
	}
	ptRgn = sgtRgnTable.Lock((DWORD)(INT_PTR)hRgn, &nLocked, FALSE);
	if (!ptRgn)
	{
		*pdwCount = 0;
		return;
	}
	if (ptRgn->fRectsDirty)
	{
		SRgnBuildRects(ptRgn);
		ptRgn->fRectsDirty = FALSE;
	}
	SRgnFindParams(ptRgn, prc);

	if (pdwParams)
		*pdwCount = min(*pdwCount, ptRgn->tFoundParams.Count());
	else
		*pdwCount = ptRgn->tFoundParams.Count();
	if (pdwParams)
	{
		_FOUNDPARAM *ptFound = ptRgn->tFoundParams.Ptr();

		for (DWORD i = 0; i < *pdwCount; ++i)
			*pdwParams++ = (ptFound++)->dwParam;
	}
	sgtRgnTable.Unlock(nLocked);
}

void __fastcall SRgnFindParams(RGN *ptRgn, const RECTF *prc)
{
	if (SRgnRectfEqual(prc, &ptRgn->tFoundRect))
		return;
	ptRgn->tFoundParams.RemoveAll();
	DWORD dwSources = ptRgn->tSources.Count();
	DWORD dwFound = 0;
	for (DWORD i = 0; i < dwSources; ++i)
		if (SRgnRectfMeets(prc, &ptRgn->tSources[i].tRect))
		{
			DWORD dwOrder = ptRgn->tSources[i].dwSequence;
			BOOL fFound = FALSE;
			for (DWORD j = 0; j < dwFound; ++j)
			{
				_FOUNDPARAM *ptCheck = &ptRgn->tFoundParams[j];
				if (ptCheck->dwSequence == dwOrder)
				{
					fFound = TRUE;
					break;
				}
			}
			if (!fFound)
			{
				_FOUNDPARAM *ptParam = SRgnArrayNew(&ptRgn->tFoundParams);
				ptParam->dwParam = ptRgn->tSources[i].dwParam;
				ptParam->dwSequence = dwOrder;
				++dwFound;
			}
		}
	qsort(ptRgn->tFoundParams.Ptr(), ptRgn->tFoundParams.Count(), sizeof(_FOUNDPARAM), SRgnCompareParams);
	ptRgn->tFoundRect = *prc;
}

void __fastcall SRgnBuildRects(RGN *ptRgn)
{
	DWORD dwSources = ptRgn->tSources.Count();
	DWORD dwRects;

	ptRgn->tRects.RemoveAll();

	{
		_SOURCE *ptSources = ptRgn->tSources.Ptr();

		for (DWORD i = 0; i < dwSources; ++i)
			if (!(ptSources[i].dwFlags & SOURCE_NOAREA))
				SRgnRectfArrayAddClipped(&ptRgn->tRects, 0, ptRgn->tRects.Count(), &ptSources[i].tRect);
	}

	SRgnRectfArrayMerge(&ptRgn->tRects);
	qsort(ptRgn->tRects.Ptr(), ptRgn->tRects.Count(), sizeof(RECTF), SRgnCompareRects);

	for (dwRects = ptRgn->tRects.Count(); dwRects; dwRects = ptRgn->tRects.Count())
	{
		if (SRgnRectfIsSet(&ptRgn->tRects[--dwRects]))
			break;
		SRgnArraySetCount(&ptRgn->tRects, dwRects);
	}
}

void __fastcall SRgnRectfArrayMerge(RECTFARRAY *ptRects)
{
	for (DWORD i = 1; i < ptRects->Count(); i++)
		for (DWORD j = 0; j < i; j++)
		{
			RECTF *aprc[2] = {&(*ptRects)[i], &(*ptRects)[j]};

			if (aprc[0]->flLeft == aprc[1]->flLeft && aprc[0]->flRight == aprc[1]->flRight
				&& (aprc[0]->flTop == aprc[1]->flBottom || aprc[1]->flTop == aprc[0]->flBottom))
			{
				aprc[0]->flTop = min(aprc[0]->flTop, aprc[1]->flTop);
				aprc[0]->flBottom = max(aprc[0]->flBottom, aprc[1]->flBottom);
				SRgnRectfClear(aprc[1]);
				break;
			}

			if (aprc[0]->flLeft != aprc[1]->flRight && aprc[1]->flLeft != aprc[0]->flRight)
				continue;

			if (aprc[0]->flTop == aprc[1]->flTop && aprc[0]->flBottom == aprc[1]->flBottom)
			{
				aprc[0]->flLeft = min(aprc[0]->flLeft, aprc[1]->flLeft);
				aprc[0]->flRight = max(aprc[0]->flRight, aprc[1]->flRight);
				SRgnRectfClear(aprc[1]);
				break;
			}

			else if (aprc[0]->flTop < aprc[1]->flBottom && aprc[1]->flTop < aprc[0]->flBottom)
			{
				RECTF atPart[5] = {{aprc[0]->flLeft, aprc[0]->flTop, aprc[0]->flRight, aprc[1]->flTop},
				                   {aprc[1]->flLeft, aprc[1]->flTop, aprc[1]->flRight, aprc[0]->flTop},
				                   {aprc[0]->flLeft, aprc[1]->flBottom, aprc[0]->flRight, aprc[0]->flBottom},
				                   {aprc[1]->flLeft, aprc[0]->flBottom, aprc[1]->flRight, aprc[1]->flBottom},
				                   {min(aprc[0]->flLeft, aprc[1]->flLeft), max(aprc[0]->flTop, aprc[1]->flTop),
				                    max(aprc[0]->flRight, aprc[1]->flRight),
				                    min(aprc[0]->flBottom, aprc[1]->flBottom)}};

				for (DWORD k = 0; k < 5; k++)
					if (SRgnRectfIsSet(&atPart[k]))
						SRgnAddRect(ptRects, &atPart[k]);
				SRgnDeleteRect(ptRects, i);
				SRgnDeleteRect(ptRects, j);
				break;
			}
		}
}

void __fastcall SRgnRectfArrayAddClipped(RECTFARRAY *ptRects, DWORD dwFirst, DWORD dwCount,
	const RECTF *prc)
{
	for (DWORD i = dwFirst; i < dwCount; i++)
	{
		const RECTF *prcOther = &(*ptRects)[i];

		if (SRgnRectfMeets(prc, prcOther))
		{
			RECTF atPart[4] = {{prc->flLeft, prc->flTop, prc->flRight, prcOther->flTop},
			                   {prc->flLeft, prcOther->flBottom, prc->flRight, prc->flBottom},
			                   {prc->flLeft, max(prc->flTop, prcOther->flTop), prcOther->flLeft,
			                    min(prc->flBottom, prcOther->flBottom)},
			                   {prcOther->flRight, max(prc->flTop, prcOther->flTop), prc->flRight,
			                    min(prc->flBottom, prcOther->flBottom)}};

			for (DWORD k = 0; k < 4; k++)
				if (SRgnRectfIsSet(&atPart[k]))
					SRgnRectfArrayAddClipped(ptRects, i + 1, dwCount, &atPart[k]);
			return;
		}
	}
	SRgnAddRect(ptRects, prc);
}

int __cdecl SRgnCompareParams(const void *p1, const void *p2)
{
	return (int)(((const _FOUNDPARAM *)p1)->dwSequence - ((const _FOUNDPARAM *)p2)->dwSequence);
}

int __cdecl SRgnCompareRects(const void *p1, const void *p2)
{
	const RECTF *prc1 = (const RECTF *)p1;
	const RECTF *prc2 = (const RECTF *)p2;
	float fDiff;

	if (prc1->flBottom == prc2->flBottom)
		fDiff = prc1->flLeft - prc2->flLeft;
	else
		fDiff = prc1->flBottom - prc2->flBottom;
	if (fDiff > 0.0f)
		return 1;
	if (fDiff < 0.0f)
		return -1;
	return 0;
}

void __stdcall SRgnGetRectParams(HANDLE hRgn, const RECT *prc, DWORD *pdwCount, DWORD *pdwParams)
{
	RECTF rcf;

	VALIDATEBEGIN;
	VALIDATE(prc);
	VALIDATEENDVOID;
	rcf.flLeft = (float)prc->left;
	rcf.flTop = (float)prc->top;
	rcf.flRight = (float)prc->right;
	rcf.flBottom = (float)prc->bottom;
	SRgnGetRectParamsf(hRgn, &rcf, pdwCount, pdwParams);
}

void __stdcall SRgnGetRectsf(HANDLE hRgn, DWORD *pdwCount, RECTF *prcRects)
{
	RGN *ptRgn;
	int nLocked;

	VALIDATEBEGIN;
	VALIDATE(hRgn);
	VALIDATE(pdwCount);
	VALIDATEENDVOID;
	ptRgn = sgtRgnTable.Lock((DWORD)(INT_PTR)hRgn, &nLocked, FALSE);
	if (!ptRgn)
	{
		*pdwCount = 0;
		return;
	}

	if (ptRgn->fRectsDirty)
	{
		SRgnBuildRects(ptRgn);
		ptRgn->fRectsDirty = FALSE;
	}

	if (prcRects)
		*pdwCount = min(*pdwCount, ptRgn->tRects.Count());
	else
		*pdwCount = ptRgn->tRects.Count();
	if (prcRects)
		SMemCopy(prcRects, ptRgn->tRects.Ptr(), *pdwCount * sizeof(RECTF));
	sgtRgnTable.Unlock(nLocked);
}

void __stdcall SRgnGetRects(HANDLE hRgn, DWORD *pdwCount, RECT *prcRects)
{
	RECTF *prcf;
	DWORD i;

	SRgnGetRectsf(hRgn, pdwCount, (RECTF *)prcRects);
	if (!prcRects)
		return;
	for (i = 0; i < *pdwCount; i++)
	{
		prcf = (RECTF *)&prcRects[i];
		float flTop = prcf->flTop;
		float flBottom = prcf->flBottom;
		prcRects[i].left = (LONG)prcf->flLeft;
		prcRects[i].top = (LONG)flTop;
		prcRects[i].right = (LONG)prcf->flRight;
		prcRects[i].bottom = (LONG)flBottom;
	}
}

BOOL __stdcall SRgnIsPointInRegionf(HANDLE hRgn, float fX, float fY)
{
	RGN *ptRgn;
	int nLocked;

	VALIDATEBEGIN;
	VALIDATE(hRgn);
	VALIDATEEND;
	ptRgn = sgtRgnTable.Lock((DWORD)(INT_PTR)hRgn, &nLocked, FALSE);
	if (!ptRgn)
		return FALSE;

	_SOURCE *ptSources = ptRgn->tSources.Ptr();
	DWORD dwSources = ptRgn->tSources.Count();
	BOOL fIn = FALSE;

	for (DWORD i = 0; i < dwSources; ++i)
		if (!(ptSources[i].dwFlags & SOURCE_NOAREA)
			&& fX >= ptSources[i].tRect.flLeft && fY >= ptSources[i].tRect.flTop
			&& fX < ptSources[i].tRect.flRight && fY < ptSources[i].tRect.flBottom)
		{
			fIn = TRUE;
			break;
		}
	sgtRgnTable.Unlock(nLocked);
	return fIn;
}

BOOL __stdcall SRgnIsPointInRegion(HANDLE hRgn, int nX, int nY)
{
	return SRgnIsPointInRegionf(hRgn, (float)nX, (float)nY);
}

BOOL __stdcall SRgnIsRectInRegionf(HANDLE hRgn, const RECTF *prc)
{
	RGN *ptRgn;
	int nLocked;

	VALIDATEBEGIN;
	VALIDATE(hRgn);
	VALIDATE(prc);
	VALIDATEEND;
	ptRgn = sgtRgnTable.Lock((DWORD)(INT_PTR)hRgn, &nLocked, FALSE);
	if (!ptRgn)
		return FALSE;

	_SOURCE *ptSources = ptRgn->tSources.Ptr();
	DWORD dwSources = ptRgn->tSources.Count();
	BOOL fIn = FALSE;

	for (DWORD i = 0; i < dwSources; ++i)
		if (!(ptSources[i].dwFlags & SOURCE_NOAREA) && SRgnRectfMeets(prc, &ptSources[i].tRect))
		{
			fIn = TRUE;
			break;
		}
	sgtRgnTable.Unlock(nLocked);
	return fIn;
}

BOOL __stdcall SRgnIsRectInRegion(HANDLE hRgn, const RECT *prc)
{
	RECTF rcf;

	VALIDATEBEGIN;
	VALIDATE(prc);
	VALIDATEEND;
	rcf.flLeft = (float)prc->left;
	rcf.flTop = (float)prc->top;
	rcf.flRight = (float)prc->right;
	rcf.flBottom = (float)prc->bottom;
	return SRgnIsRectInRegionf(hRgn, &rcf);
}

void __stdcall SRgnOffsetf(HANDLE hRgn, float fX, float fY)
{
	RGN *ptRgn;
	int nLocked;

	VALIDATEBEGIN;
	VALIDATE(hRgn);
	VALIDATEENDVOID;
	ptRgn = sgtRgnTable.Lock((DWORD)(INT_PTR)hRgn, &nLocked, FALSE);
	if (!ptRgn)
		return;

	_SOURCE *ptSources = ptRgn->tSources.Ptr();
	DWORD dwSources = ptRgn->tSources.Count();

	for (DWORD i = 0; i < dwSources; ++i)
	{
		ptSources[i].tRect.flLeft += fX;
		ptSources[i].tRect.flTop += fY;
		ptSources[i].tRect.flRight += fX;
		ptSources[i].tRect.flBottom += fY;
	}

	ptRgn->fRectsDirty = TRUE;
	SRgnRectfClear(&ptRgn->tFoundRect);
	sgtRgnTable.Unlock(nLocked);
}

void __stdcall SRgnOffset(HANDLE hRgn, int nX, int nY)
{
	SRgnOffsetf(hRgn, (float)nX, (float)nY);
}
