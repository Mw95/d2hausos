#include "Storm.h"

#define SMEMTRACE
#define SMEMTRACELOG	0

struct MEMBLOCK;

struct MEMHEAP
{
	MEMHEAP		*ptNext;
	DWORD		dwHeapId;
	DWORD		dwList;
	DWORD		dwSignature;
	BOOL		fNewest;
	DWORD		dwBlocksInUse;
	DWORD		dwBytesInUse;
	BYTE		*pbFirstBlock;
	BYTE		*pbBlocksEnd;
	DWORD		dwNumAdjacentFree;
	DWORD		dwGranularity;
	DWORD		dwCommitted;
	DWORD		dwReserved;
	DWORD		dwLargeBytes;
	MEMBLOCK	*aptFreeLists[9];
	int			nLine;
	char		szFileName[1];
};

struct MEMBLOCK
{
	WORD		wSize;
	BYTE		bSlack;
	BYTE		bFlags;
	union
	{
		DWORD		dwSignature;
		WORD		awSignature[2];
		MEMBLOCK	*ptNext;
	}			u04;
};
struct MEMLARGE
{
	DWORD		dwBytes;
	MEMBLOCK	*ptBlock;
	MEMBLOCK	tBlock;
};

struct MEMLARGEREF
{
	MEMBLOCK	field_00;
	BYTE		*pbData;
};

typedef CRITICAL_SECTION MEMCRITS[256];
typedef MEMHEAP *MEMHEAPS[256];
typedef BOOL MEMEMPTY[256];

static BOOL sgfMemCacheValid = TRUE;
static DWORD sgdwMemHeapLast = 0x80000000;

static MEMCRITS sgaMemCrit = { 0 };
static BOOL sgfMemDebug = 0;
static MEMHEAPS sgaptMemHeaps = { 0 };
static BOOL sgfMemProtect = 0;
static MEMEMPTY sgafMemListEmpty = { 0 };
static BOOL sgfMemFill = 0;
static DWORD sgdwMemPageSize = 0;
static BOOL sgfMemReady = 0;
static BOOL sgfMemShowErrors = 0;
static MEMHEAP *sgptMemEmptyHeap = 0;
static DWORD sgdwMemCacheText = 0;
static int sgnMemCacheLine = 0;
static const char *sgpszMemCacheFile = 0;
static DWORD sgdwMemCacheId = 0;

static void __fastcall SMemFatal(DWORD dwErrCode, const char *pszName, int nLine);
static MEMHEAP *__fastcall sMemHeapCreate(const char *pszName, int nLine, DWORD dwId, DWORD dwList, DWORD dwGranularity, DWORD dwCommit, DWORD dwReserve);
static void __fastcall SMemReleaseEmpty(void);
static void __fastcall SMemHeapRelease(MEMHEAP **pptLink);
static void *__fastcall sMemHeapAlloc(int *pnList, MEMHEAP *ptHeap, DWORD dwFlags, DWORD dwBytes);
static void *__fastcall SMemBlockAlloc(MEMHEAP *ptHeap, DWORD dwBytes, BYTE bFlags);
static void __fastcall SMemHeapRebuildLists(MEMHEAP *ptHeap);
static void __fastcall SMemGetPageSize(void);
static void __fastcall SMemBlockInit(MEMHEAP *ptHeap, MEMBLOCK *ptBlock, DWORD dwSize, DWORD dwSlack, BYTE bFlags);
static void __fastcall SMemBlockFree(MEMHEAP *ptHeap, MEMBLOCK *ptBlock);
static BOOL __fastcall SMemHeapCommit(MEMHEAP *ptHeap, DWORD dwEnd);
static void __fastcall SMemBlockSplit(MEMHEAP *ptHeap, MEMBLOCK *ptBlock, DWORD *pdwSize, DWORD *pdwSlack);
static MEMHEAP **__fastcall sMemHeapDestroy(MEMHEAP **pptLink);
static BOOL __fastcall SMemError(DWORD dwErrCode, const char *pszName, int nLine);
static BOOL __fastcall SMemCheckPtr(void *pMemory, BOOL fReport, const char *pszName, int nLine);
static void __fastcall SMemBlockSizes(MEMBLOCK *ptBlock, void *pMemory, DWORD *pdwSize, DWORD *pdwOverhead);
static void __fastcall SMemFreeBlock(MEMHEAP *ptHeap, void *pMemory, MEMBLOCK *ptBlock);
static void *__fastcall SMemBlockReAlloc(int *pnList, MEMHEAP *ptHeap, void *pMemory, MEMBLOCK *ptBlock, DWORD dwBytes, DWORD dwFlags);
static BOOL __fastcall SMemBlockGrow(MEMHEAP *ptHeap, MEMBLOCK *ptBlock, DWORD dwOld, DWORD dwBytes);
static void __fastcall SMemBlockShrink(MEMHEAP *ptHeap, MEMBLOCK *ptBlock, DWORD dwOld, DWORD dwBytes);

static inline DWORD SMemListOf(DWORD dwSize)
{
	if ((dwSize & 0xFFFFFFE0) < 256)
		return dwSize >> 5;
	return 8;
}

extern MEMBLOCK *SMemPtrBlock(void *pMemory);   __inline MEMBLOCK *SMemPtrBlock(void *pMemory)
{
	MEMBLOCK *ptBlock;

	if (!pMemory)
		return NULL;
	ptBlock = (MEMBLOCK *)pMemory - 1;
	if (ptBlock->bFlags & 8)
		ptBlock = ((MEMLARGE *)(ptBlock - 1))->ptBlock;
	return ptBlock;
}

static inline MEMHEAP *SMemBlockHeap(MEMBLOCK *ptBlock)
{
	return (MEMHEAP *)((DWORD)ptBlock->u04.awSignature[0] << 16);
}

static inline void *SMemBlockData(MEMBLOCK *ptBlock)
{
	void *pMemory;

	if (!ptBlock)
		return NULL;
	pMemory = ptBlock + 1;
	if (ptBlock->bFlags & 4)
		pMemory = ((MEMLARGEREF *)ptBlock)->pbData;
	return pMemory;
}

static inline DWORD SMemCallerId(const char *pszFile, int nLine)
{
	DWORD dwText;
	DWORD dwId;

	dwText = pszFile ? *(const DWORD *)pszFile : 0;
	if (sgfMemCacheValid && pszFile == sgpszMemCacheFile && nLine == sgnMemCacheLine)
	{
		if (dwText != sgdwMemCacheText)
			sgfMemCacheValid = FALSE;
		else
			return sgdwMemCacheId;
	}
	dwId = (pszFile ? SStrHash(pszFile, 1, nLine) : 0) & 2147483647;
	if (!dwId)
		dwId = 1;
	sgdwMemCacheText = dwText;
	sgpszMemCacheFile = pszFile;
	sgnMemCacheLine = nLine;
	sgdwMemCacheId = dwId;
	return dwId;
}

static inline MEMHEAP *SMemLockHeap(DWORD dwHeap, int *pnList, BOOL fMustExist)
{
	MEMHEAP *ptHeap;
	int nList;

	nList = dwHeap & 255;
	EnterCriticalSection(&sgaMemCrit[nList]);
	*pnList = nList;
	ptHeap = sgaptMemHeaps[nList];
	while (ptHeap)
		if (ptHeap->dwHeapId == dwHeap)
			return ptHeap;
		else
			ptHeap = ptHeap->ptNext;
	if (fMustExist)
	{
		LeaveCriticalSection(&sgaMemCrit[nList]);
		*pnList = -1;
	}
	return NULL;
}

void *__stdcall SMemAlloc(DWORD dwBytes, const char *pszFile, int nLine, DWORD dwFlags)
{
	DWORD dwId;
	int nList;
	MEMHEAP *ptHeap;
	void *pMemory;

	if (!sgfMemReady)
	{
		SMemFatal(0x8510007D, "SMemAlloc()", -1);
		return NULL;
	}
	SMEMTRACE(SMEMTRACELOG, "SMemAlloc()");
	dwId = SMemCallerId(pszFile, nLine);
	ptHeap = SMemLockHeap(dwId, &nList, FALSE);
	if (!ptHeap)
		ptHeap = sMemHeapCreate(pszFile, nLine, dwId, nList, 4096, 4096, 65536);
	pMemory = sMemHeapAlloc(&nList, ptHeap, dwFlags, dwBytes);
	if (nList != -1)
	{
		LeaveCriticalSection(&sgaMemCrit[nList]);
		nList = -1;
	}
	if (sgptMemEmptyHeap && sgptMemEmptyHeap != ptHeap)
		SMemReleaseEmpty();
	return pMemory;
}

static void __fastcall SMemFatal(DWORD dwErrCode, const char *pszName, int nLine)
{
	SErrDisplayError(dwErrCode, pszName, nLine, NULL, FALSE, 1);
	ExitProcess(1);
}

static MEMHEAP *__fastcall sMemHeapCreate(const char *pszName, int nLine, DWORD dwId, DWORD dwList, DWORD dwGranularity, DWORD dwCommit, DWORD dwReserve)
{
	MEMHEAP *ptHeap;
	DWORD dwLength;
	DWORD dwHeader;
	int i;
	MEMBLOCK tBlock;
	MEMBLOCK *ptFast;

	ptHeap = (MEMHEAP *)VirtualAlloc(NULL, dwReserve, MEM_RESERVE, PAGE_NOACCESS);
	if (!ptHeap)
		SMemFatal(ERROR_NOT_ENOUGH_MEMORY, pszName, nLine);
	if (!VirtualAlloc(ptHeap, dwCommit, MEM_COMMIT, PAGE_READWRITE))
		SMemFatal(ERROR_NOT_ENOUGH_MEMORY, pszName, nLine);
	dwLength = (pszName ? SStrLen(pszName) : 0) + 1;
	dwHeader = dwLength + 99;
	if (dwHeader & 3)
		dwHeader += 4 - (dwHeader & 3);
	ptHeap->dwHeapId = dwId;
	ptHeap->ptNext = sgaptMemHeaps[dwList];
	ptHeap->pbFirstBlock = (BYTE *)ptHeap + dwHeader;
	ptHeap->pbBlocksEnd = (BYTE *)ptHeap + dwHeader;
	ptHeap->dwGranularity = dwGranularity;
	ptHeap->dwCommitted = dwCommit;
	ptHeap->dwReserved = dwReserve;
	ptHeap->nLine = nLine;
	ptHeap->dwList = dwList;
	ptHeap->fNewest = TRUE;
	ptHeap->dwNumAdjacentFree = 0;
	for (i = 0; i < 9; i++)
		ptHeap->aptFreeLists[i] = NULL;
	if (pszName)
		SMemCopy(ptHeap->szFileName, pszName, dwLength);
	else
		ptHeap->szFileName[0] = 0;
	tBlock.u04.awSignature[0] = (WORD)((DWORD)ptHeap >> 16);
	tBlock.u04.awSignature[1] = 28525;
	ptFast = &tBlock;
	ptHeap->dwSignature = ptFast->u04.dwSignature;
	sgaptMemHeaps[dwList] = ptHeap;
	return ptHeap;
}

static void __fastcall SMemReleaseEmpty(void)
{
	DWORD nList;
	MEMHEAP **pptLink;
	MEMHEAP *ptHeap;

	sgptMemEmptyHeap = NULL;
	for (nList = 0; nList < 256; nList++)
	{
		if (!sgafMemListEmpty[nList])
			continue;
		EnterCriticalSection(&sgaMemCrit[nList]);
		sgafMemListEmpty[nList] = FALSE;
		pptLink = &sgaptMemHeaps[nList];
		while (*pptLink)
		{
			ptHeap = *pptLink;
			if (!ptHeap->dwBlocksInUse && ptHeap->dwHeapId < 0x80000000)
				SMemHeapRelease(pptLink);
			else
				pptLink = &ptHeap->ptNext;
		}
		LeaveCriticalSection(&sgaMemCrit[nList]);
	}
}

static void __fastcall SMemHeapRelease(MEMHEAP **pptLink)
{
	MEMHEAP *ptHeap;

	ptHeap = *pptLink;
	*pptLink = ptHeap->ptNext;
	VirtualFree(ptHeap, 0, MEM_RELEASE);
}

static inline void *SMemHeapAllocServe(int *pnList, MEMHEAP *ptHeap, DWORD dwFlags, DWORD dwBytes, const char *pszFunction)
{
	void *pMemory;
	BYTE bFlags;

	pMemory = NULL;
	if (ptHeap)
	{
		bFlags = 0;
		if (dwFlags & 67108864)
			bFlags = 64;
		if (dwFlags & 134217728)
			bFlags |= 128;
		pMemory = SMemBlockAlloc(ptHeap, dwBytes, bFlags);
	}
	if (!pMemory)
	{
		if (*pnList != -1)
		{
			LeaveCriticalSection(&sgaMemCrit[*pnList]);
			*pnList = -1;
		}
		if (ptHeap->szFileName[0])
			SMemFatal(ERROR_NOT_ENOUGH_MEMORY, ptHeap->szFileName, ptHeap->nLine);
		else
			SMemFatal(ERROR_NOT_ENOUGH_MEMORY, pszFunction, -1);
	}
	if (dwFlags & 8)
	{
		SMemZero(pMemory, dwBytes);
		return pMemory;
	}
	if (sgfMemFill)
		SMemFill(pMemory, dwBytes, 238);
	return pMemory;
}

static void *__fastcall sMemHeapAlloc(int *pnList, MEMHEAP *ptHeap, DWORD dwFlags, DWORD dwBytes)
{
	if (dwBytes > 2147483647)
	{
		if (*pnList != -1)
		{
			LeaveCriticalSection(&sgaMemCrit[*pnList]);
			*pnList = -1;
		}
		SMemFatal(ERROR_NOT_ENOUGH_MEMORY, ptHeap->szFileName, ptHeap->nLine);
		return NULL;
	}
	return SMemHeapAllocServe(pnList, ptHeap, dwFlags, dwBytes, "SMemHeapAlloc()");
}

static inline void SMemBlockLayout(DWORD *pdwSize, DWORD *pdwSlack, BOOL *pfLarge, BOOL *pfGuard, DWORD dwBytes)
{
	*pfLarge = sgfMemProtect || dwBytes > 65159;
	*pfGuard = sgfMemDebug && !*pfLarge;
	dwBytes = (*pfLarge ? 4 : dwBytes) + (*pfGuard ? 2 : 0) + 8;
	*pdwSize = dwBytes + ((0 - (dwBytes & 7)) & 7);
	*pdwSlack = *pdwSize - dwBytes;
}

static void *__fastcall SMemBlockAlloc(MEMHEAP *ptHeap, DWORD dwBytes, BYTE bFlags)
{
	BOOL fLarge;
	BOOL fGuard;
	BOOL fPrevFree;
	BOOL fReserve;
	DWORD dwSize;
	DWORD dwSlack;
	DWORD dwList;
	DWORD dwBest;
	DWORD dwEnough;
	DWORD dwExcess;
	DWORD dwEnd;
	DWORD dwReserve;
	DWORD dwLarge;
	DWORD dwPad;
	MEMBLOCK **pptList;
	DWORD dwIndex;
	MEMBLOCK **pptBest;
	MEMBLOCK *ptBlock;
	MEMBLOCK *ptNext;
	MEMHEAP *ptNew;
	MEMLARGE *ptLarge;
	BYTE *pbRegion;
	BYTE **ppbEnd;

	SMemBlockLayout(&dwSize, &dwSlack, &fLarge, &fGuard, dwBytes);
	dwList = SMemListOf(dwSize);
	if (ptHeap->dwNumAdjacentFree >= 4 && !ptHeap->aptFreeLists[dwList])
		SMemHeapRebuildLists(ptHeap);
	pptBest = NULL;
	dwBest = 2147483647;
	if (!ptHeap->aptFreeLists[dwList])
	{
		dwIndex = dwList + 1;
		pptList = &ptHeap->aptFreeLists[dwList];
		while (1)
		{
			if (dwIndex >= 9)
				break;
			pptList++;
			dwIndex++;
			if (*pptList)
				break;
		}
		ptBlock = *pptList;
	}
	else
	{
		pptList = &ptHeap->aptFreeLists[dwList];
		ptBlock = *pptList;
	}
	if (ptBlock)
	{
		dwEnough = 16;
		do
		{
			dwExcess = ptBlock->wSize - dwSize;
			if (dwExcess < dwBest)
			{
				dwBest = dwExcess;
				pptBest = pptList;
				if (dwExcess < dwEnough)
					break;
				dwEnough += 4;
			}
			pptList = &(*pptList)->u04.ptNext;
			ptBlock = *pptList;
		} while (ptBlock);
	}

	fPrevFree = FALSE;
	if (pptBest)
	{
		ptBlock = *pptBest;
		fPrevFree = (ptBlock->bFlags & 16) != 0;
		*pptBest = ptBlock->u04.ptNext;
		ptNext = (MEMBLOCK *)((BYTE *)ptBlock + ptBlock->wSize);
		if (ptHeap->dwNumAdjacentFree && (fPrevFree || ((BYTE *)ptNext != ptHeap->pbBlocksEnd && (ptNext->bFlags & 2))))
			ptHeap->dwNumAdjacentFree--;
		SMemBlockSplit(ptHeap, ptBlock, &dwSize, &dwSlack);
	}
	else
	{
		ppbEnd = &ptHeap->pbBlocksEnd;
		dwEnd = *ppbEnd - (BYTE *)ptHeap + dwSize;
		if (dwEnd > ptHeap->dwReserved)
		{
			dwReserve = ptHeap->dwReserved < 268435456 ? ptHeap->dwReserved * 2 : ptHeap->dwReserved;
			ptNew = sMemHeapCreate(ptHeap->szFileName, ptHeap->nLine, ptHeap->dwHeapId, ptHeap->dwList, dwReserve >> 3, dwReserve >> 3, dwReserve);
			if (!ptNew)
				return NULL;
			ptHeap->fNewest = FALSE;
			ptHeap = ptNew;
			ppbEnd = &ptHeap->pbBlocksEnd;
			dwEnd = *ppbEnd - (BYTE *)ptHeap + dwSize;
		}
		if (dwEnd > ptHeap->dwCommitted && !SMemHeapCommit(ptHeap, dwEnd))
			return NULL;
		ptBlock = (MEMBLOCK *)*ppbEnd;
		*ppbEnd = (BYTE *)ptBlock + dwSize;
	}

	ptHeap->dwBlocksInUse++;
	ptHeap->dwBytesInUse += dwBytes;
	SMemBlockInit(ptHeap, ptBlock, dwSize, dwSlack, (fPrevFree ? 16 : 0) | (fLarge ? 4 : 0) | (fGuard != 0) | bFlags);
	if (fLarge)
	{
		((MEMLARGEREF *)ptBlock)->pbData = NULL;
		if (!sgdwMemPageSize)
			SMemGetPageSize();
		dwLarge = dwBytes + sizeof(MEMLARGE);
		dwPad = 0;
		pbRegion = NULL;
		if (sgfMemDebug || sgfMemProtect)
		{
			dwPad = sgdwMemPageSize - (dwLarge & (sgdwMemPageSize - 1));
			if (sgfMemProtect)
			{
				dwPad &= sgdwMemPageSize - 1;
				fReserve = TRUE;
			}
			else
			{
				dwPad &= sgdwMemPageSize - 4;
				fReserve = FALSE;
			}
			if (fReserve)
				pbRegion = (BYTE *)VirtualAlloc(NULL, dwLarge + dwPad + 4, MEM_RESERVE, PAGE_NOACCESS);
		}
		pbRegion = (BYTE *)VirtualAlloc(pbRegion, dwLarge + dwPad, MEM_COMMIT, PAGE_READWRITE);
		if (!pbRegion)
		{
			SMemBlockFree(ptHeap, ptBlock);
			return NULL;
		}
		pbRegion += dwPad;
		ptLarge = (MEMLARGE *)pbRegion;
		ptLarge->dwBytes = dwBytes;
		ptLarge->ptBlock = ptBlock;
		ptLarge->tBlock.wSize = (WORD)((dwBytes + 65535) >> 16);
		ptLarge->tBlock.bSlack = 0;
		ptLarge->tBlock.bFlags = 12;
		ptLarge->tBlock.u04.dwSignature = ptHeap->dwSignature;
		ptLarge++;
		((MEMLARGEREF *)ptBlock)->pbData = (BYTE *)ptLarge;
		ptHeap->dwLargeBytes += dwBytes;
		return ptLarge;
	}
	return ptBlock + 1;
}

static void __fastcall SMemHeapRebuildLists(MEMHEAP *ptHeap)
{
	MEMBLOCK **apptTail[9];
	MEMBLOCK *ptBlock;
	MEMBLOCK *ptFree;
	DWORD dwList;
	int i;

	for (i = 0; i < 9; i++)
		apptTail[i] = &ptHeap->aptFreeLists[i];
	ptFree = NULL;
	for (ptBlock = (MEMBLOCK *)ptHeap->pbFirstBlock; (BYTE *)ptBlock != ptHeap->pbBlocksEnd; ptBlock = (MEMBLOCK *)((BYTE *)ptBlock + ptBlock->wSize))
	{
		if (!(ptBlock->bFlags & 2))
			continue;
		ptBlock->u04.ptNext = NULL;
		if (ptFree)
		{
			if ((BYTE *)ptBlock == (BYTE *)ptFree + ptFree->wSize && (DWORD)ptBlock->wSize + ptFree->wSize <= 65535)
			{
				ptFree->wSize += ptBlock->wSize;
				continue;
			}
			dwList = SMemListOf(ptFree->wSize);
			*apptTail[dwList] = ptFree;
			apptTail[dwList] = &ptFree->u04.ptNext;
		}
		ptFree = ptBlock;
	}
	if (ptFree)
	{
		dwList = SMemListOf(ptFree->wSize);
		*apptTail[dwList] = ptFree;
		apptTail[dwList] = &ptFree->u04.ptNext;
	}
	for (i = 0; i < 9; i++)
		*apptTail[i] = NULL;
	ptHeap->dwNumAdjacentFree = 0;
}

static void __fastcall SMemGetPageSize(void)
{
	SYSTEM_INFO tInfo;
	DWORD dwSize;

	GetSystemInfo(&tInfo);
	dwSize = 1;
	sgdwMemPageSize = dwSize;
	if (tInfo.dwPageSize > dwSize)
	{
		do
			dwSize <<= 1;
		while (dwSize < tInfo.dwPageSize);
		sgdwMemPageSize = dwSize;
	}
}

static void __fastcall SMemBlockInit(MEMHEAP *ptHeap, MEMBLOCK *ptBlock, DWORD dwSize, DWORD dwSlack, BYTE bFlags)
{
	ptBlock->bSlack = (BYTE)dwSlack;
	ptBlock->wSize = (WORD)dwSize;
	ptBlock->bFlags = bFlags;
	ptBlock->u04.dwSignature = ptHeap->dwSignature;
	if (bFlags & 1)
		*(WORD *)((BYTE *)ptBlock + dwSize - dwSlack - 2) = 4785;
}

static void __fastcall SMemBlockFree(MEMHEAP *ptHeap, MEMBLOCK *ptBlock)
{
	BYTE *pbData;
	DWORD dwBytes;
	DWORD dwList;
	MEMBLOCK *ptNext;
	int i;

	if (ptBlock->bFlags & 4)
	{
		pbData = ((MEMLARGEREF *)ptBlock)->pbData;
		if (pbData)
		{
			dwBytes = ((MEMLARGE *)pbData - 1)->dwBytes;
			ptHeap->dwLargeBytes -= dwBytes;
			VirtualFree((void *)((DWORD)((MEMLARGE *)pbData - 1) & ~(sgdwMemPageSize - 1)), 0, MEM_RELEASE);
		}
		else
			dwBytes = 0;
	}
	else
	{
		dwBytes = ptBlock->wSize - ptBlock->bSlack - 8;
		if (ptBlock->bFlags & 1)
			dwBytes -= 2;
	}
	ptHeap->dwBlocksInUse--;
	ptHeap->dwBytesInUse -= dwBytes;
	ptBlock->bSlack = 0;
	ptBlock->bFlags = (ptBlock->bFlags & 16) | 2;
	ptNext = (MEMBLOCK *)((BYTE *)ptBlock + ptBlock->wSize);
	if (ptHeap->pbBlocksEnd == (BYTE *)ptNext)
	{
		ptBlock->u04.ptNext = NULL;
		ptHeap->pbBlocksEnd = (BYTE *)ptBlock;
	}
	else
	{
		ptNext->bFlags |= 16;
		dwList = SMemListOf(ptBlock->wSize);
		ptBlock->u04.ptNext = ptHeap->aptFreeLists[dwList];
		ptHeap->aptFreeLists[dwList] = ptBlock;
		if ((ptBlock->bFlags & 16) || (ptNext->bFlags & 2))
			ptHeap->dwNumAdjacentFree++;
	}
	if (!ptHeap->dwBlocksInUse)
	{
		ptHeap->pbBlocksEnd = ptHeap->pbFirstBlock;
		for (i = 0; i < 9; i++)
			ptHeap->aptFreeLists[i] = NULL;
		ptHeap->dwNumAdjacentFree = 0;
		if (ptHeap->dwHeapId < 0x80000000)
		{
			sgafMemListEmpty[ptHeap->dwList] = TRUE;
			sgptMemEmptyHeap = ptHeap;
		}
	}
}

static BOOL __fastcall SMemHeapCommit(MEMHEAP *ptHeap, DWORD dwEnd)
{
	DWORD dwMore;

	dwMore = dwEnd - ptHeap->dwCommitted;
	if (dwMore & (ptHeap->dwGranularity - 1))
		dwMore += ptHeap->dwGranularity - (dwMore & (ptHeap->dwGranularity - 1));
	if (ptHeap->dwCommitted + dwMore > ptHeap->dwReserved)
		dwMore = ptHeap->dwReserved - ptHeap->dwCommitted;
	if (!VirtualAlloc((BYTE *)ptHeap + ptHeap->dwCommitted, dwMore, MEM_COMMIT, PAGE_READWRITE))
		return FALSE;
	ptHeap->dwCommitted += dwMore;
	return TRUE;
}

static void __fastcall SMemBlockSplit(MEMHEAP *ptHeap, MEMBLOCK *ptBlock, DWORD *pdwSize, DWORD *pdwSlack)
{
	DWORD dwRest;
	DWORD dwList;
	MEMBLOCK *ptNext;
	MEMBLOCK *ptRest;

	ptNext = (MEMBLOCK *)((BYTE *)ptBlock + ptBlock->wSize);
	dwRest = ptBlock->wSize - *pdwSize;
	if ((BYTE *)ptNext == ptHeap->pbBlocksEnd)
	{
		ptHeap->pbBlocksEnd = (BYTE *)ptBlock + *pdwSize;
		return;
	}
	if (dwRest >= 16)
	{
		ptRest = (MEMBLOCK *)((BYTE *)ptBlock + *pdwSize);
		ptRest->wSize = (WORD)dwRest;
		ptRest->bSlack = 0;
		ptRest->bFlags = 2;
		dwList = SMemListOf(dwRest & 65535);
		ptRest->u04.ptNext = ptHeap->aptFreeLists[dwList];
		ptHeap->aptFreeLists[dwList] = ptRest;
		return;
	}
	ptNext->bFlags &= ~16;
	*pdwSize += dwRest;
	*pdwSlack += dwRest;
}

BOOL __fastcall SMemDestroy(void)
{
	DWORD nList;
	MEMHEAP **pptLink;
	MEMHEAP *ptHeap;

	if (!sgfMemReady)
		return TRUE;
	sgfMemReady = FALSE;
	for (nList = 0; nList < 256; nList++)
	{
		EnterCriticalSection(&sgaMemCrit[nList]);
		pptLink = &sgaptMemHeaps[nList];
		sgafMemListEmpty[nList] = FALSE;
		while (*pptLink)
		{
			ptHeap = *pptLink;
			if (ptHeap->dwBlocksInUse)
				pptLink = sMemHeapDestroy(pptLink);
			else
			{
				if (ptHeap->fNewest && ptHeap->dwHeapId >= 0x80000000)
					SErrReportUnreleasedHandle("HSHEAP");
				SMemHeapRelease(pptLink);
			}
		}
		LeaveCriticalSection(&sgaMemCrit[nList]);
		DeleteCriticalSection(&sgaMemCrit[nList]);
	}
	return TRUE;
}

static MEMHEAP **__fastcall sMemHeapDestroy(MEMHEAP **pptLink)
{
	char szText[200];
	MEMHEAP *ptHeap;
	MEMBLOCK *ptBlock;
	MEMBLOCK *ptNext;
	BYTE bFlags;
	BOOL fKeep;

	fKeep = FALSE;
	ptHeap = *pptLink;
	ptBlock = (MEMBLOCK *)ptHeap->pbFirstBlock;
	while ((BYTE *)ptBlock < ptHeap->pbBlocksEnd)
	{
		bFlags = ptBlock->bFlags;
		ptNext = (MEMBLOCK *)((BYTE *)ptBlock + ptBlock->wSize);
		if (bFlags & 130)
		{
			fKeep |= bFlags & 128;
			ptBlock = ptNext;
		}
		else
		{
			if (!(bFlags & 64))
			{
				if (!sgdwStormMemoryLeaks)
					SMemError(0x8510007E, ptHeap->szFileName, ptHeap->nLine);
				else
				{
					wsprintfA(szText, "Storm Error : memory never released -- %s, %i\n", ptHeap->szFileName, ptHeap->nLine);
					OutputDebugStringA(szText);
				}
			}
			SMemBlockFree(ptHeap, ptBlock);
			ptBlock = ptNext;
		}
	}
	if (!fKeep)
	{
		SMemHeapRelease(pptLink);
		return pptLink;
	}
	return &ptHeap->ptNext;
}

static BOOL __fastcall SMemError(DWORD dwErrCode, const char *pszName, int nLine)
{
	SErrSetLastError(dwErrCode);
	BOOL fResult;

	fResult = sgfMemShowErrors;
	if (fResult)
		fResult = SErrDisplayError(dwErrCode, pszName, nLine, NULL, TRUE, 1);
	return fResult;
}

BOOL __stdcall SMemDumpState(PFNMEMDUMP pfnCallback, void *pParam)
{
	DWORD dwHeap;
	MEMHEAPINFO tInfo;
	char szLine[256];

	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemDumpState()", -1);
		return FALSE;
	}
	VALIDATEBEGIN;
	VALIDATE(pfnCallback);
	VALIDATEEND;
	tInfo.dwInfoSize = sizeof(MEMHEAPINFO);
	dwHeap = 0;
	if (SMemFindNextHeap(0, &dwHeap, &tInfo))
		do
		{
			wsprintfA(szLine, "%s:%d  blocks=%u  %uk/%uk/%uk", tInfo.szFileName, tInfo.nLine, tInfo.dwBlocksInUse, (tInfo.dwBytesRequested + 512) >> 10, (tInfo.dwBytesCommitted + 512) >> 10, (tInfo.dwBytesReserved + 512) >> 10);
			pfnCallback(pParam, szLine);
		}
		while (SMemFindNextHeap(dwHeap, &dwHeap, &tInfo));
	return TRUE;
}

BOOL __stdcall SMemFindNextBlock(DWORD dwHeap, void *pPrev, void **ppNext, MEMBLOCKINFO *ptInfo)
{
	MEMBLOCK *ptPrev;
	MEMBLOCK *ptBlock;
	MEMBLOCK *ptLast;
	MEMHEAP *ptHeap;
	MEMHEAP *ptLater;
	BOOL fFound;
	void *pMemory;

	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemFindNextBlock()", -1);
		return FALSE;
	}
	VALIDATEBEGIN;
	VALIDATE(dwHeap);
	VALIDATE(ppNext);
	VALIDATE(ptInfo);
	VALIDATE(ptInfo->dwInfoSize == sizeof(MEMBLOCKINFO));
	VALIDATEEND;
	SMemZero(&ptInfo->pMemory, sizeof(MEMBLOCKINFO) - 4);
	EnterCriticalSection(&sgaMemCrit[dwHeap & 255]);
	ptPrev = SMemPtrBlock(pPrev);
	ptLast = NULL;
	ptBlock = NULL;
	fFound = FALSE;
	ptHeap = sgaptMemHeaps[dwHeap & 255];
	while (ptHeap && ptHeap->ptNext)
		ptHeap = ptHeap->ptNext;
	while (ptHeap && !fFound)
	{
		if (ptHeap->dwHeapId == dwHeap)
		{
			ptBlock = (MEMBLOCK *)ptHeap->pbFirstBlock;
			while ((BYTE *)ptBlock != ptHeap->pbBlocksEnd)
			{
				if (ptLast == ptPrev)
				{
					fFound = TRUE;
					break;
				}
				ptLast = ptBlock;
				ptBlock = (MEMBLOCK *)((BYTE *)ptBlock + ptBlock->wSize);
			}
		}
		if (ptHeap == sgaptMemHeaps[dwHeap & 255])
			break;
		ptLater = ptHeap;
		ptHeap = sgaptMemHeaps[dwHeap & 255];
		while (ptHeap->ptNext != ptLater)
			ptHeap = ptHeap->ptNext;
	}
	if (!fFound)
	{
		*ppNext = NULL;
		LeaveCriticalSection(&sgaMemCrit[dwHeap & 255]);
		return FALSE;
	}
	pMemory = SMemBlockData(ptBlock);
	*ppNext = pMemory;
	ptInfo->pMemory = pMemory;
	ptInfo->fInUse = !(ptBlock->bFlags & 2);
	ptInfo->fValid = SMemCheckPtr(pMemory, FALSE, NULL, 0);
	SMemBlockSizes(ptBlock, pMemory, &ptInfo->dwSize, &ptInfo->dwOverhead);
	LeaveCriticalSection(&sgaMemCrit[dwHeap & 255]);
	return TRUE;
}

static BOOL __fastcall SMemCheckPtr(void *pMemory, BOOL fReport, const char *pszName, int nLine)
{
	MEMBLOCK *ptBlock;
	BYTE bFlags;

	if (!pMemory)
	{
		if (fReport)
			SMemError(0x85100081, pszName, nLine);
		return FALSE;
	}
	ptBlock = (MEMBLOCK *)pMemory - 1;
	if (ptBlock->u04.awSignature[1] != 28525)
	{
		if (fReport)
			SMemError(0x8510007C, pszName, nLine);
		return FALSE;
	}
	bFlags = ptBlock->bFlags;
	if (bFlags & 2)
	{
		if (fReport)
			SMemError(0x8510007A, pszName, nLine);
		return FALSE;
	}
	if ((bFlags & 1) && *(WORD *)((BYTE *)ptBlock + ptBlock->wSize - ptBlock->bSlack - 2) != 4785 && fReport)
		SMemError(0x8510007B, pszName, nLine);
	return TRUE;
}

static void __fastcall SMemBlockSizes(MEMBLOCK *ptBlock, void *pMemory, DWORD *pdwSize, DWORD *pdwOverhead)
{
	if (ptBlock->bFlags & 4)
	{
		*pdwSize = ((MEMLARGE *)pMemory - 1)->dwBytes;
		*pdwOverhead = ptBlock->bSlack + 28;
		return;
	}
	*pdwOverhead = ptBlock->bSlack + 8;
	if (ptBlock->bFlags & 1)
		*pdwOverhead += 2;
	*pdwSize = ptBlock->wSize - *pdwOverhead;
}

BOOL __stdcall SMemFindNextHeap(DWORD dwPrev, DWORD *pdwNext, MEMHEAPINFO *ptInfo)
{
	DWORD dwList;
	DWORD dwLast;
	MEMHEAP *ptHeap;

	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemFindNextHeap()", -1);
		return FALSE;
	}
	VALIDATEBEGIN;
	VALIDATE(pdwNext);
	VALIDATE(ptInfo);
	VALIDATE(ptInfo->dwInfoSize == sizeof(MEMHEAPINFO));
	VALIDATEEND;
	SMemZero(&ptInfo->dwHeapId, sizeof(MEMHEAPINFO) - 4);
	dwList = 0;
	if (dwPrev)
		dwList = dwPrev & 255;
	dwLast = 0;
	ptHeap = NULL;
	for (; dwList < 256; dwList++)
	{
		EnterCriticalSection(&sgaMemCrit[dwList]);
		ptHeap = sgaptMemHeaps[dwList];
		while (ptHeap)
		{
			if (ptHeap->fNewest)
			{
				if (dwLast == dwPrev && ptHeap->dwHeapId != dwPrev)
					break;
				dwLast = ptHeap->dwHeapId;
			}
			ptHeap = ptHeap->ptNext;
		}
		if (ptHeap)
			break;
		LeaveCriticalSection(&sgaMemCrit[dwList]);
	}
	if (!ptHeap)
	{
		*pdwNext = 0;
		return FALSE;
	}
	*pdwNext = ptHeap->dwHeapId;
	ptInfo->dwHeapId = ptHeap->dwHeapId;
	ptInfo->nLine = ptHeap->nLine;
	ptInfo->field_11C = 2147483647;
	SStrCopy(ptInfo->szFileName, ptHeap->szFileName, sizeof ptInfo->szFileName);
	for (; ptHeap; ptHeap = ptHeap->ptNext)
		if (ptHeap->dwHeapId == *pdwNext)
		{
			ptInfo->dwBytesCommitted += ptHeap->dwCommitted + ptHeap->dwLargeBytes;
			ptInfo->dwBytesReserved += ptHeap->dwReserved + ptHeap->dwLargeBytes;
			ptInfo->dwBlocksInUse += ptHeap->dwBlocksInUse;
			ptInfo->dwBytesRequested += ptHeap->dwBytesInUse;
		}
	LeaveCriticalSection(&sgaMemCrit[dwList]);
	return TRUE;
}

BOOL __stdcall SMemFree(void *pMemory, const char *pszFile, int nLine, DWORD dwFlags)
{
	MEMBLOCK *ptBlock;
	MEMHEAP *ptHeap;
	int nList;

	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemFree()", -1);
		return FALSE;
	}
	if (!SMemCheckPtr(pMemory, TRUE, pszFile, nLine))
		return FALSE;
	ptBlock = SMemPtrBlock(pMemory);
	ptHeap = SMemBlockHeap(ptBlock);
	EnterCriticalSection(&sgaMemCrit[ptHeap->dwList]);
	SMEMTRACE(SMEMTRACELOG, "SMemFree()");
	nList = ptHeap->dwList;
	SMemFreeBlock(ptHeap, pMemory, ptBlock);
	if (nList != -1)
		LeaveCriticalSection(&sgaMemCrit[nList]);
	return ptHeap != NULL;
}

static void __fastcall SMemFreeBlock(MEMHEAP *ptHeap, void *pMemory, MEMBLOCK *ptBlock)
{
	if (sgfMemFill && !(ptBlock->bFlags & 4))
		SMemFill(pMemory, ptBlock->wSize - (ptBlock->bFlags & 1) * 2 - ptBlock->bSlack - 8, 221);
	SMemBlockFree(ptHeap, ptBlock);
}

DWORD __stdcall SMemGetHeapByCaller(const char *pszFile, int nLine)
{
	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemGetHeapByCaller()", -1);
		return 0;
	}
	return SMemCallerId(pszFile, nLine);
}

DWORD __stdcall SMemGetHeapByPtr(void *pMemory)
{
	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemGetHeapByPtr()", -1);
		return 0;
	}
	if (!SMemCheckPtr(pMemory, FALSE, NULL, 0))
		return 0;
	return SMemBlockHeap(SMemPtrBlock(pMemory))->dwHeapId;
}

DWORD __stdcall SMemGetSize(void *pMemory, const char *pszFile, int nLine)
{
	DWORD dwSize;
	DWORD dwOverhead;

	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemGetSize()", -1);
		return (DWORD)-1;
	}
	if (!SMemCheckPtr(pMemory, TRUE, pszFile, nLine))
		return (DWORD)-1;
	SMemBlockSizes(SMemPtrBlock(pMemory), pMemory, &dwSize, &dwOverhead);
	return dwSize;
}

void *__stdcall SMemHeapAlloc(DWORD dwHeap, DWORD dwFlags, DWORD dwBytes)
{
	int nList;
	MEMHEAP *ptHeap;
	void *pMemory;

	if (!sgfMemReady)
	{
		SMemFatal(0x8510007D, "SMemHeapAlloc()", -1);
		return NULL;
	}
	ptHeap = SMemLockHeap(dwHeap, &nList, TRUE);
	if (!ptHeap)
		SMemFatal(ERROR_INVALID_HANDLE, "SMemHeapAlloc()", -1);
	SMEMTRACE(SMEMTRACELOG, "SMemHeapAlloc()");
	pMemory = sMemHeapAlloc(&nList, ptHeap, dwFlags, dwBytes);
	if (nList != -1)
	{
		LeaveCriticalSection(&sgaMemCrit[nList]);
		nList = -1;
	}
	if (sgptMemEmptyHeap && sgptMemEmptyHeap != ptHeap)
		SMemReleaseEmpty();
	return pMemory;
}

DWORD __stdcall SMemHeapCreate(DWORD dwOptions, DWORD dwInitialSize, DWORD dwMaximumSize)
{
	int nList;

	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemHeapCreate()", -1);
		return 0;
	}
	if (dwOptions)
	{
		SMemError(ERROR_INVALID_PARAMETER, "SMemHeapCreate()", -1);
		return 0;
	}
	if (dwInitialSize & 4095)
		dwInitialSize += 4096 - (dwInitialSize & 4095);
	if (dwInitialSize <= 4096)
		dwInitialSize = 4096;
	for (;;)
	{
		if (!++sgdwMemHeapLast)
			sgdwMemHeapLast = 0x80000000;
		nList = -1;
		if (!SMemLockHeap(sgdwMemHeapLast, &nList, TRUE))
			break;
		if (nList != -1)
			LeaveCriticalSection(&sgaMemCrit[nList]);
	}
	nList = sgdwMemHeapLast & 255;
	EnterCriticalSection(&sgaMemCrit[nList]);
	sMemHeapCreate(NULL, 0, sgdwMemHeapLast, nList, 4096, dwInitialSize, 65536);
	LeaveCriticalSection(&sgaMemCrit[nList]);
	if (!sgdwMemHeapLast)
		SMemError(ERROR_NOT_ENOUGH_MEMORY, "SMemHeapCreate()", -1);
	return sgdwMemHeapLast;
}

BOOL __stdcall SMemHeapDestroy(DWORD dwHeap)
{
	int nList;
	BOOL fFound;
	MEMHEAP **pptLink;

	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemHeapDestroy()", -1);
		return FALSE;
	}
	nList = dwHeap & 255;
	EnterCriticalSection(&sgaMemCrit[nList]);
	fFound = FALSE;
	for (pptLink = &sgaptMemHeaps[nList]; *pptLink; )
	{
		if ((*pptLink)->dwHeapId == dwHeap)
		{
			fFound = TRUE;
			pptLink = sMemHeapDestroy(pptLink);
		}
		else
			pptLink = &(*pptLink)->ptNext;
	}
	LeaveCriticalSection(&sgaMemCrit[nList]);
	return fFound;
}

BOOL __stdcall SMemHeapFree(DWORD dwHeap, DWORD dwFlags, void *pMemory)
{
	MEMBLOCK *ptBlock;
	MEMHEAP *ptHeap;
	int nList;

	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemHeapFree()", -1);
		return FALSE;
	}
	if (!SMemCheckPtr(pMemory, TRUE, NULL, 0))
		return FALSE;
	ptBlock = SMemPtrBlock(pMemory);
	if (SMemBlockHeap(ptBlock)->dwHeapId != dwHeap)
		return FALSE;
	ptHeap = SMemBlockHeap(ptBlock);
	EnterCriticalSection(&sgaMemCrit[ptHeap->dwList]);
	SMEMTRACE(SMEMTRACELOG, "SMemHeapFree()");
	nList = ptHeap->dwList;
	SMemFreeBlock(ptHeap, pMemory, ptBlock);
	if (nList != -1)
		LeaveCriticalSection(&sgaMemCrit[nList]);
	return ptHeap != NULL;
}

void *__stdcall SMemHeapReAlloc(DWORD dwHeap, DWORD dwFlags, void *pMemory, DWORD dwBytes)
{
	MEMBLOCK *ptBlock;
	MEMHEAP *ptHeap;
	int nList;
	void *pNew;

	if (!sgfMemReady)
	{
		SMemFatal(0x8510007D, "SMemHeapReAlloc()", -1);
		return NULL;
	}
	if (!pMemory || !SMemCheckPtr(pMemory, TRUE, NULL, 0))
		return SMemHeapAlloc(dwHeap, dwFlags, dwBytes);
	ptBlock = SMemPtrBlock(pMemory);
	if (SMemBlockHeap(ptBlock)->dwHeapId != dwHeap)
		return NULL;
	ptHeap = SMemBlockHeap(ptBlock);
	EnterCriticalSection(&sgaMemCrit[ptHeap->dwList]);
	SMEMTRACE(SMEMTRACELOG, "SMemHeapReAlloc()");
	nList = ptHeap->dwList;
	pNew = SMemBlockReAlloc(&nList, ptHeap, pMemory, ptBlock, dwBytes, dwFlags);
	if (nList != -1)
		LeaveCriticalSection(&sgaMemCrit[nList]);
	return pNew;
}

static void *__fastcall SMemBlockReAlloc(int *pnList, MEMHEAP *ptHeap, void *pMemory, MEMBLOCK *ptBlock, DWORD dwBytes, DWORD dwFlags)
{
	DWORD dwOld;
	DWORD dwOverhead;
	BYTE *pbNew;

	SMemBlockSizes(ptBlock, pMemory, &dwOld, &dwOverhead);
	if (!(ptBlock->bFlags & 4))
	{
		if (dwBytes < dwOld)
			SMemBlockShrink(ptHeap, ptBlock, dwOld, dwBytes);
		else if (dwBytes <= dwOld || !SMemBlockGrow(ptHeap, ptBlock, dwOld, dwBytes))
			goto move;
		pbNew = (BYTE *)pMemory;
		if (pMemory)
			goto done;
	}
move:
	if (dwFlags & 16)
		return NULL;
	pbNew = (BYTE *)sMemHeapAlloc(pnList, ptHeap, 0, dwBytes);
	if (pbNew && dwOld && dwBytes)
		SMemCopy(pbNew, pMemory, dwOld < dwBytes ? dwOld : dwBytes);
	SMemFreeBlock(ptHeap, pMemory, ptBlock);
	if (!pbNew)
		return NULL;
done:
	if (dwBytes > dwOld)
	{
		if (dwFlags & 8)
		{
			SMemZero(pbNew + dwOld, dwBytes - dwOld);
			return pbNew;
		}
		if (sgfMemFill)
			SMemFill(pbNew + dwOld, dwBytes - dwOld, 238);
	}
	return pbNew;
}

static BOOL __fastcall SMemBlockGrow(MEMHEAP *ptHeap, MEMBLOCK *ptBlock, DWORD dwOld, DWORD dwBytes)
{
	BOOL fLarge;
	BOOL fGuard;
	DWORD dwSize;
	DWORD dwSlack;
	DWORD dwHave;
	DWORD dwExtra;
	DWORD dwNeed;
	DWORD dwFree;
	DWORD dwTotal;
	DWORD dwEnd;
	BYTE *pbEnd;
	MEMBLOCK *ptNext;

	fLarge = sgfMemProtect || dwBytes > 65159;
	fGuard = sgfMemDebug && !fLarge;
	{
		DWORD dwUser = fLarge ? 4 : dwBytes;
		DWORD dwOverhead = 8 + (fGuard ? 2 : 0);
		dwSlack = dwUser + dwOverhead;
	}
	dwSize = dwSlack + ((0 - (dwSlack & 7)) & 7);
	dwSlack = dwSize - dwSlack;
	if (dwSize > 65535 || fLarge)
		return FALSE;
	dwHave = ptBlock->wSize;
	if (dwSize <= dwHave)
	{
		dwExtra = dwHave - dwSize;
		dwSize += dwExtra;
		dwSlack += dwExtra;
	}
	else
	{
		dwNeed = dwSize - dwHave;
		pbEnd = (BYTE *)ptBlock + dwSize;
		ptNext = (MEMBLOCK *)((BYTE *)ptBlock + dwHave);
		dwFree = 0;
		while (dwFree < dwNeed && (BYTE *)ptNext != ptHeap->pbBlocksEnd)
		{
			if (!(ptNext->bFlags & 2))
				return FALSE;
			dwFree += ptNext->wSize;
			ptNext = (MEMBLOCK *)((BYTE *)ptNext + ptNext->wSize);
		}
		dwTotal = dwHave + (dwFree > dwNeed ? dwFree : dwNeed);
		if (dwTotal > 65535)
			return FALSE;
		if (dwFree < dwNeed)
		{
			dwEnd = pbEnd - (BYTE *)ptHeap;
			if (dwEnd > ptHeap->dwCommitted)
			{
				if (dwEnd > ptHeap->dwReserved || !SMemHeapCommit(ptHeap, dwEnd))
					return FALSE;
			}
			ptHeap->pbBlocksEnd = pbEnd;
		}
		ptBlock->wSize = (WORD)dwTotal;
		SMemBlockSplit(ptHeap, ptBlock, &dwSize, &dwSlack);
		ptBlock->wSize = (WORD)dwSize;
		if (pbEnd != ptHeap->pbBlocksEnd)
		{
			((MEMBLOCK *)pbEnd)->bFlags &= ~16;
			if ((((MEMBLOCK *)pbEnd)->bFlags & 2) && ptHeap->dwNumAdjacentFree)
				ptHeap->dwNumAdjacentFree--;
		}
		SMemHeapRebuildLists(ptHeap);
	}
	SMemBlockInit(ptHeap, ptBlock, dwSize, dwSlack, (ptBlock->bFlags & ~1) | (fGuard != 0));
	ptHeap->dwBytesInUse += dwBytes - dwOld;
	return TRUE;
}

static void __fastcall SMemBlockShrink(MEMHEAP *ptHeap, MEMBLOCK *ptBlock, DWORD dwOld, DWORD dwBytes)
{
	BOOL fLarge;
	BOOL fGuard;
	DWORD dwData;
	DWORD dwSize;
	DWORD dwSlack;
	BYTE bFlags;
	DWORD dwUser;
	DWORD dwOverhead;

	fLarge = sgfMemProtect || dwBytes > 65159;
	fGuard = sgfMemDebug && !fLarge;
	dwUser = fLarge ? 4 : dwBytes;
	dwOverhead = 8 + (fGuard ? 2 : 0);
	if (fLarge)
	{
	}
	dwData = dwUser + dwOverhead;
	dwSize = dwData + ((0 - (dwData & 7)) & 7);
	dwSlack = dwSize - dwData;
	bFlags = (ptBlock->bFlags & ~1) | (fGuard != 0);
	SMemBlockSplit(ptHeap, ptBlock, &dwSize, &dwSlack);
	SMemBlockInit(ptHeap, ptBlock, dwSize, dwSlack, bFlags);
	ptHeap->dwBytesInUse += dwBytes - dwOld;
}

DWORD __stdcall SMemHeapSize(DWORD dwHeap, DWORD dwFlags, void *pMemory)
{
	MEMBLOCK *ptBlock;
	DWORD dwSize;
	DWORD dwOverhead;

	if (!sgfMemReady)
	{
		SMemError(0x8510007D, "SMemHeapSize()", -1);
		return (DWORD)-1;
	}
	if (!SMemCheckPtr(pMemory, TRUE, NULL, 0))
		return (DWORD)-1;
	ptBlock = SMemPtrBlock(pMemory);
	if (SMemBlockHeap(ptBlock)->dwHeapId != dwHeap)
		return (DWORD)-1;
	SMemBlockSizes(ptBlock, pMemory, &dwSize, &dwOverhead);
	return dwSize;
}

void __fastcall SMemInitialize(void)
{
	DWORD nList;

	if (sgfMemReady)
		return;
	SRegLoadValue("Internal", "Debug Memory", 0, (DWORD *)&sgfMemDebug);
	SRegLoadValue("Internal", "Protect Memory", 0, (DWORD *)&sgfMemProtect);
	for (nList = 0; nList < 256; nList++)
		InitializeCriticalSection(&sgaMemCrit[nList]);
	sgfMemReady = TRUE;
}

void *__stdcall SMemReAlloc(void *pMemory, DWORD dwBytes, const char *pszFile, int nLine, DWORD dwFlags)
{
	MEMBLOCK *ptBlock;
	MEMHEAP *ptHeap;
	int nList;
	void *pNew;

	if (!sgfMemReady)
	{
		SMemFatal(0x8510007D, "SMemReAlloc()", -1);
		return NULL;
	}
	if (!pMemory || !SMemCheckPtr(pMemory, TRUE, pszFile, nLine))
		return SMemAlloc(dwBytes, pszFile, nLine, dwFlags);
	ptBlock = SMemPtrBlock(pMemory);
	ptHeap = SMemBlockHeap(ptBlock);
	EnterCriticalSection(&sgaMemCrit[ptHeap->dwList]);
	SMEMTRACE(SMEMTRACELOG, "SMemReAlloc()");
	nList = ptHeap->dwList;
	pNew = SMemBlockReAlloc(&nList, ptHeap, pMemory, ptBlock, dwBytes, dwFlags);
	if (nList != -1)
		LeaveCriticalSection(&sgaMemCrit[nList]);
	return pNew;
}

void __stdcall SMemSetDebugFlags(DWORD dwFlags, BYTE bMask)
{
	if (bMask & 1)
		sgfMemDebug = dwFlags & 1;
	if (bMask & 8)
		sgfMemFill = (dwFlags >> 3) & 1;
	if (bMask & 4)
		sgfMemProtect = (dwFlags >> 2) & 1;
	if (bMask & 2)
		sgfMemShowErrors = (dwFlags >> 1) & 1;
}

int __stdcall SMemCmp(const void *p1, const void *p2, DWORD dwBytes)
{
	return memcmp(p1, p2, dwBytes);
}

void __stdcall SMemCopy(void *pDest, const void *pSource, DWORD dwBytes)
{
	memcpy(pDest, pSource, dwBytes);
}

void __stdcall SMemFill(void *pDest, DWORD dwBytes, BYTE bValue)
{
	memset(pDest, bValue, dwBytes);
}

void *__stdcall SMemMove(void *pDest, const void *pSource, DWORD dwBytes)
{
	return memmove(pDest, pSource, dwBytes);
}

void __stdcall SMemZero(void *pDest, DWORD dwBytes)
{
	memset(pDest, 0, dwBytes);
}
