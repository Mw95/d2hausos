#define D2_THIS_FILE "C:\\D2\\3rdParty\\STORM\\SOURCE\\SCOMP.CPP"
#include "Storm.h"
#include "StormTpl.h"

extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

struct SCOMPBUFS
{
	BYTE	*pbDest;
	DWORD	dwDestPos;
	DWORD	dwDestSize;
	BYTE	*pbSource;
	DWORD	dwSourcePos;
	DWORD	dwSourceSize;
};

struct HUFFINSTREAM;
struct HUFFOUTSTREAM;
struct HUFFNODE : TSLinkedNode<HUFFNODE>
{
	DWORD		dwSymbol;
	DWORD		dwWeight;
	HUFFNODE	*ptParent;
	HUFFNODE	*ptChild;
};

typedef TSList<HUFFNODE, TSGetLink<HUFFNODE> > HUFFNODELIST;

struct HUFFTREE
{
	BOOL		fAdaptive;
	DWORD		dwGeneration;
	HUFFNODE	atNodes[515];
	HUFFNODELIST	tFreeNodes;
	HUFFNODELIST	tSortedNodes;
	DWORD		dwNodesUsed;
	HUFFNODE	*aptLeaves[258];

	HUFFTREE();
	inline HUFFNODE *SCompHuffNewNode(int nWhere);
	void SCompHuffTreeAddSymbol(DWORD dwSymbol);
	void SCompHuffTreeBuild(BYTE bType);
	inline void SCompHuffNodeIncrement(HUFFNODE *ptNode);
};

struct HUFFETREE : HUFFTREE
{
	DWORD SCompHuffCompress(HUFFOUTSTREAM *ptStream, const BYTE *pbSource, 	DWORD dwSize, BYTE bType);
	inline void SCompHuffWriteSymbol(HUFFOUTSTREAM *ptStream, DWORD dwSymbol);
};

struct HUFFCACHE
{
	DWORD		dwGeneration;
	DWORD		dwBitCount;
	INT_PTR		field_08;
};

struct HUFFDTREE
{
	HUFFTREE	tTree;
	HUFFCACHE	atCache[128];

	HUFFDTREE();
	inline DWORD SCompHuffDecodeSymbol(HUFFINSTREAM *ptStream);
	DWORD SCompHuffDecompress(BYTE *pbDest, DWORD dwSize, HUFFINSTREAM *ptStream);
};

struct HUFFOUTSTREAM
{
	BYTE	*pbBuffer;
	DWORD	dwBytesLeft;
	BYTE	*pbNext;
	DWORD	dwBits;
	DWORD	dwBitCount;

	HUFFOUTSTREAM * SCompHuffOutStreamInit(BYTE *pbBuffer, DWORD dwSize);
	DWORD SCompHuffOutStreamSize();
	void SCompHuffOutStreamFlush();
	inline void SCompHuffOutStreamBits(DWORD dwBits, DWORD dwCount);
};

struct HUFFINSTREAM
{
	const BYTE	*pbNext;
	DWORD		dwBits;
	DWORD		dwBitCount;

	HUFFINSTREAM * SCompHuffInStreamInit(const BYTE *pbBuffer);
	DWORD SCompHuffInStreamBit();
	inline DWORD SCompHuffInStreamPeek(DWORD dwCount, DWORD dwMask);
	inline void SCompHuffInStreamSkip(DWORD dwCount);
	inline DWORD SCompHuffInStreamBits(DWORD dwCount, DWORD dwMask);
};

#define HUFF_SYMBOL_END     256
#define HUFF_SYMBOL_NEW     257
#define HUFF_CACHE_BITS     7

static const BYTE sgabHuffWeight[9][258] =
{
#include "HuffWeight.inc"
};
#line 305

HUFFINSTREAM *HUFFINSTREAM::SCompHuffInStreamInit(const BYTE *pbBuffer)
{
	HUFFINSTREAM *ptStream = this;
	ptStream->pbNext = pbBuffer;
	ptStream->dwBits = *(const DWORD *)pbBuffer;
	ptStream->pbNext = pbBuffer + sizeof(DWORD);
	ptStream->dwBitCount = 32;
	return ptStream;
}

HUFFOUTSTREAM *HUFFOUTSTREAM::SCompHuffOutStreamInit(BYTE *pbBuffer, DWORD dwSize)
{
	HUFFOUTSTREAM *ptStream = this;
	ptStream->pbNext = pbBuffer;
	ptStream->pbBuffer = pbBuffer;
	ptStream->dwBytesLeft = dwSize;
	ptStream->dwBits = 0;
	ptStream->dwBitCount = 0;
	return ptStream;
}

DWORD HUFFOUTSTREAM::SCompHuffOutStreamSize()
{
	HUFFOUTSTREAM *ptStream = this;
	return ptStream->pbNext - ptStream->pbBuffer;
}

void HUFFOUTSTREAM::SCompHuffOutStreamFlush()
{
	DWORD dwBits;

	while (this->dwBitCount)
	{
		if (this->dwBytesLeft)
		{
			*this->pbNext = (BYTE)this->dwBits;
			this->pbNext++;
			this->dwBytesLeft--;
		}
		this->dwBits >>= 8;
		dwBits = this->dwBitCount;
		if (dwBits > 8)
			dwBits = 8;
		this->dwBitCount -= dwBits;
	}
}

HUFFTREE::HUFFTREE()
{
	this->dwGeneration = 1;
	this->dwNodesUsed = 0;
}

static inline HUFFNODE *SCompHuffListTail(HUFFNODELIST *ptList)
{
	return ptList->Tail();
}

static inline HUFFNODE *SCompHuffNodeNext(HUFFNODE *ptNode)
{
	return ptNode->m_link.Next();
}

inline HUFFNODE *HUFFTREE::SCompHuffNewNode(int nWhere)
{
	HUFFNODE *ptNode;

	ptNode = this->tFreeNodes.Head();
	if (!ptNode)
		ptNode = &this->atNodes[this->dwNodesUsed++];
	this->tSortedNodes.LinkNode(ptNode, nWhere, NULL);
	ptNode->ptParent = NULL;
	ptNode->ptChild = NULL;
	return ptNode;
}

template <class T> inline void SCompSwap(T &tFirst, T &tSecond)
{
	T tKeep = tFirst;

	tFirst = tSecond;
	tSecond = tKeep;
}

inline DWORD HUFFINSTREAM::SCompHuffInStreamBit()
{
	HUFFINSTREAM *ptStream = this;
	DWORD dwBit;

	dwBit = ptStream->dwBits & 1;
	ptStream->dwBits >>= 1;
	if (!--ptStream->dwBitCount)
	{
		ptStream->dwBits = *(const DWORD *)ptStream->pbNext;
		ptStream->pbNext += sizeof(DWORD);
		ptStream->dwBitCount = 32;
	}
	return dwBit;
}

inline void HUFFTREE::SCompHuffNodeIncrement(HUFFNODE *ptNode)
{
	HUFFNODE *ptLast;
	HUFFNODE *ptNext;
	HUFFNODE *ptChild;
	DWORD dwWeight;

	for (; ptNode; ptNode = ptNode->ptParent)
	{
		dwWeight = ++ptNode->dwWeight;
		ptLast = ptNode;
		while ((ptNext = SCompHuffNodeNext(ptLast)) != NULL && ptNext->dwWeight < dwWeight)
			ptLast = ptNext;
		if (ptLast == ptNode)
			continue;
		this->tSortedNodes.LinkNode(ptLast, LINK_BEFORE, ptNode);
		this->tSortedNodes.LinkNode(ptNode, LINK_BEFORE, ptNext);
		ptChild = ptLast->ptParent->ptChild;
		if (ptNode->ptParent->ptChild == ptNode)
			ptNode->ptParent->ptChild = ptLast;
		if (ptChild == ptLast)
			ptLast->ptParent->ptChild = ptNode;
		SCompSwap(ptNode->ptParent, ptLast->ptParent);
		this->dwGeneration++;
	}
}

void HUFFTREE::SCompHuffTreeAddSymbol(DWORD dwSymbol)
{
	HUFFNODE *ptLight;
	HUFFNODE *ptNode;
	DWORD dwLightSymbol;

	ptLight = this->tSortedNodes.Head();
	ptNode = this->SCompHuffNewNode(LINK_AFTER);
	dwLightSymbol = ptLight->dwSymbol;
	ptNode->dwSymbol = dwLightSymbol;
	ptNode->dwWeight = ptLight->dwWeight;
	ptNode->ptParent = ptLight;
	this->aptLeaves[dwLightSymbol] = ptNode;
	ptNode = this->SCompHuffNewNode(LINK_AFTER);
	ptNode->dwSymbol = dwSymbol;
	ptNode->dwWeight = 0;
	ptNode->ptParent = ptLight;
	this->aptLeaves[dwSymbol] = ptNode;
	ptLight->ptChild = ptNode;
	this->SCompHuffNodeIncrement(ptNode);
}

void HUFFTREE::SCompHuffTreeBuild(BYTE bType)
{
	HUFFNODE *ptNode;
	HUFFNODE *ptFirst;
	HUFFNODE *ptSecond;
	HUFFNODE *ptAt;
	DWORD dwMax;
	int nSymbol;

	while ((ptNode = this->tSortedNodes.Head()) != NULL)
	{
		this->tFreeNodes.LinkNode(ptNode, LINK_AFTER, NULL);
	}
	SMemZero(this->aptLeaves, sizeof(this->aptLeaves));
	dwMax = 0;
	for (nSymbol = 0; nSymbol < 256; nSymbol++)
	{
		if (sgabHuffWeight[bType][nSymbol])
		{
			ptNode = this->SCompHuffNewNode(LINK_BEFORE);
			this->aptLeaves[nSymbol] = ptNode;
			ptNode->dwSymbol = nSymbol;
			ptNode->dwWeight = sgabHuffWeight[bType][nSymbol];
			if (ptNode->dwWeight >= dwMax)
			{
				dwMax = ptNode->dwWeight;
			}
			else
			{
				ptAt = this->tSortedNodes.Head();
				while (ptAt != NULL && ptAt->dwWeight < ptNode->dwWeight)
				{
					ptAt = SCompHuffNodeNext(ptAt);
				}
				this->tSortedNodes.LinkNode(ptNode, LINK_BEFORE, ptAt);
			}
		}
	}
	for (; nSymbol < 258; nSymbol++)
	{
		ptNode = this->SCompHuffNewNode(LINK_AFTER);
		this->aptLeaves[nSymbol] = ptNode;
		ptNode->dwSymbol = nSymbol;
		ptNode->dwWeight = 1;
	}
	for (ptFirst = this->tSortedNodes.Head();
		ptFirst != NULL && (ptSecond = SCompHuffNodeNext(ptFirst)) != NULL;
		ptFirst = SCompHuffNodeNext(ptSecond))
	{
		ptNode = this->SCompHuffNewNode(LINK_BEFORE);
		ptNode->dwWeight = ptSecond->dwWeight + ptFirst->dwWeight;
		ptNode->ptChild = ptFirst;
		ptFirst->ptParent = ptNode;
		ptSecond->ptParent = ptNode;
		if (ptNode->dwWeight >= dwMax)
		{
			dwMax = ptNode->dwWeight;
		}
		else
		{
			ptAt = SCompHuffNodeNext(ptSecond);
			while (ptAt != NULL && ptAt->dwWeight < ptNode->dwWeight)
			{
				ptAt = SCompHuffNodeNext(ptAt);
			}
			this->tSortedNodes.LinkNode(ptNode, LINK_BEFORE, ptAt);
		}
	}
	this->dwGeneration = 1;
}

HUFFDTREE::HUFFDTREE()
{
	int nEntry;

	for (nEntry = 0; nEntry < 128; nEntry++)
		this->atCache[nEntry].dwGeneration = 0;
}

inline DWORD HUFFINSTREAM::SCompHuffInStreamPeek(DWORD dwCount, DWORD dwMask)
{
	if (this->dwBitCount <= dwCount)
	{
		this->dwBits |= (DWORD)*(const WORD *)this->pbNext << this->dwBitCount;
		this->dwBitCount += 16;
		this->pbNext += sizeof(WORD);
	}
	return this->dwBits & dwMask;
}

inline void HUFFINSTREAM::SCompHuffInStreamSkip(DWORD dwCount)
{
	this->dwBits >>= dwCount;
	this->dwBitCount -= dwCount;
}

inline DWORD HUFFINSTREAM::SCompHuffInStreamBits(DWORD dwCount, DWORD dwMask)
{
	DWORD dwBits;

	dwBits = this->SCompHuffInStreamPeek(dwCount, dwMask);
	this->SCompHuffInStreamSkip(dwCount);
	return dwBits;
}

inline DWORD HUFFDTREE::SCompHuffDecodeSymbol(HUFFINSTREAM *ptStream)
{
	HUFFCACHE *ptEntry;
	HUFFNODE *ptNode;
	HUFFNODE *ptSeventh;
	DWORD dwLow;
	DWORD dwBits;
	DWORD dwIndex;
	DWORD dwStep;
	BOOL fCached;

	dwLow = ptStream->SCompHuffInStreamPeek(HUFF_CACHE_BITS, 127);
	ptEntry = &this->atCache[dwLow];
	fCached = ptEntry->dwGeneration == this->tTree.dwGeneration;
	if (fCached)
	{
		if (ptEntry->dwBitCount > HUFF_CACHE_BITS)
		{
			ptStream->SCompHuffInStreamSkip(HUFF_CACHE_BITS);
			ptNode = (HUFFNODE *)ptEntry->field_08;
		}
		else
		{
			ptStream->SCompHuffInStreamSkip(ptEntry->dwBitCount);
			return ptEntry->field_08;
		}
	}
	else
		ptNode = SCompHuffListTail(&this->tTree.tSortedNodes);
	dwBits = 0;
	ptSeventh = NULL;
	do
	{
		ptNode = ptNode->ptChild;
		if (ptStream->SCompHuffInStreamBit())
			ptNode = ptNode->m_link.m_next;
		if (++dwBits == HUFF_CACHE_BITS)
			ptSeventh = ptNode;
	} while (ptNode->ptChild);
	if (!fCached)
	{
		if (dwBits > HUFF_CACHE_BITS)
		{
			ptEntry->dwGeneration = this->tTree.dwGeneration;
			ptEntry->dwBitCount = dwBits;
			ptEntry->field_08 = (INT_PTR)ptSeventh;
		}
		else
		{
			dwIndex = (0xFFFFFFFF >> (32 - dwBits)) & dwLow;
			dwStep = 1 << dwBits;
			do
			{
				HUFFCACHE *ptFill = &this->atCache[dwIndex];

				ptFill->dwGeneration = this->tTree.dwGeneration;
				ptFill->dwBitCount = dwBits;
				ptFill->field_08 = ptNode->dwSymbol;
				dwIndex += dwStep;
			} while (dwIndex <= 127);
		}
	}
	return ptNode->dwSymbol;
}

DWORD HUFFDTREE::SCompHuffDecompress(BYTE *pbDest, DWORD dwSize, HUFFINSTREAM *ptStream)
{
	BYTE *pbOut;
	DWORD dwType;

	if (!dwSize)
		return 0;
	dwType = ptStream->SCompHuffInStreamBits(8, 255);
	this->tTree.SCompHuffTreeBuild(dwType);
	this->tTree.fAdaptive = (BYTE)dwType == 0;
	pbOut = pbDest;
	for (;;)
	{
		DWORD dwSymbol = this->SCompHuffDecodeSymbol(ptStream);

		if (dwSymbol == HUFF_SYMBOL_NEW)
		{
			dwSymbol = ptStream->SCompHuffInStreamBits(8, 255);
			this->tTree.SCompHuffTreeAddSymbol(dwSymbol);
			if (!this->tTree.fAdaptive)
				this->tTree.SCompHuffNodeIncrement(this->tTree.aptLeaves[dwSymbol]);
		}
		if (dwSymbol == HUFF_SYMBOL_END)
			return pbOut - pbDest;
		*pbOut++ = (BYTE)dwSymbol;
		if (!--dwSize)
			return pbOut - pbDest;
		if (this->tTree.fAdaptive)
			this->tTree.SCompHuffNodeIncrement(this->tTree.aptLeaves[dwSymbol]);
	}
}

inline void HUFFOUTSTREAM::SCompHuffOutStreamBits(DWORD dwBits, DWORD dwCount)
{
	this->dwBits |= dwBits << this->dwBitCount;
	this->dwBitCount += dwCount;
	while (this->dwBitCount >= 8)
	{
		if (this->dwBytesLeft)
		{
			*this->pbNext = (BYTE)this->dwBits;
			this->pbNext++;
			this->dwBytesLeft--;
		}
		this->dwBits >>= 8;
		this->dwBitCount -= 8;
	}
}

inline void HUFFETREE::SCompHuffWriteSymbol(HUFFOUTSTREAM *ptStream, DWORD dwSymbol)
{
	HUFFNODE *ptNode;
	HUFFNODE *ptParent;
	DWORD dwCode;
	DWORD dwCount;

	dwCode = 0;
	dwCount = 0;
	ptNode = this->aptLeaves[dwSymbol];
	for (ptParent = ptNode->ptParent; ptParent; ptParent = ptParent->ptParent)
	{
		dwCode = dwCode * 2 | (ptParent->ptChild != ptNode);
		ptNode = ptParent;
		dwCount++;
	}
	ptStream->SCompHuffOutStreamBits(dwCode, dwCount);
}

DWORD HUFFETREE::SCompHuffCompress(HUFFOUTSTREAM *ptStream, const BYTE *pbSource,
	DWORD dwSize, BYTE bType)
{
	const BYTE *pbNext;
	DWORD dwSymbol;

	this->SCompHuffTreeBuild(bType);
	this->fAdaptive = bType == 0;
	ptStream->SCompHuffOutStreamBits(bType, 8);
	pbNext = pbSource;
	while (dwSize--)
	{
		dwSymbol = *pbNext++;
		if (!this->aptLeaves[dwSymbol])
		{
			this->SCompHuffWriteSymbol(ptStream, HUFF_SYMBOL_NEW);
			ptStream->SCompHuffOutStreamBits(dwSymbol, 8);
			this->SCompHuffTreeAddSymbol(dwSymbol);
			if (!this->fAdaptive)
				this->SCompHuffNodeIncrement(this->aptLeaves[dwSymbol]);
		}
		else
			this->SCompHuffWriteSymbol(ptStream, dwSymbol);
		if (this->fAdaptive)
			this->SCompHuffNodeIncrement(this->aptLeaves[dwSymbol]);
	}
	this->SCompHuffWriteSymbol(ptStream, HUFF_SYMBOL_END);
	ptStream->SCompHuffOutStreamFlush();
	return ptStream->SCompHuffOutStreamSize();
}

DWORD __cdecl SCompRead(BYTE *pbBuffer, DWORD *pdwSize, void *pParam);
void __cdecl SCompWrite(BYTE *pbBuffer, DWORD *pdwSize, void *pParam);

void __fastcall SCompImplode(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize, int *pnType,
	int nLevel)
{
	CODECCMP *ptWork;
	SCOMPBUFS tBufs;
	DWORD dwType;
	DWORD dwWindow;

#line 1009
	ptWork = (CODECCMP *)SMemAlloc(sizeof(CODECCMP), D2_THIS_FILE, __LINE__, 0);
	tBufs.pbDest = pbDest;
	tBufs.dwDestSize = *pdwDestSize;
	tBufs.pbSource = pbSource;
	tBufs.dwDestPos = 0;
	tBufs.dwSourcePos = 0;
	tBufs.dwSourceSize = dwSize;
	dwType = *pnType == 2;
	if (dwSize >= 3072)
		dwWindow = 4096;
	else if (dwSize < 1536)
		dwWindow = 1024;
	else
		dwWindow = 2048;
	CodecCompress(SCompRead, SCompWrite, ptWork, &tBufs, &dwType, &dwWindow);
#line 1039
	SMemFree(ptWork, D2_THIS_FILE, __LINE__, 0);
	*pdwDestSize = tBufs.dwDestPos;
	*pnType = 0;
}

DWORD __cdecl SCompRead(BYTE *pbBuffer, DWORD *pdwSize, void *pParam)
{
	SCOMPBUFS *ptBufs;
	DWORD dwCount;

	ptBufs = (SCOMPBUFS *)pParam;
	if (*pdwSize < ptBufs->dwSourceSize - ptBufs->dwSourcePos)
		dwCount = *pdwSize;
	else
		dwCount = ptBufs->dwSourceSize - ptBufs->dwSourcePos;
	SMemCopy(pbBuffer, ptBufs->pbSource + ptBufs->dwSourcePos, dwCount);
	ptBufs->dwSourcePos += dwCount;
	return dwCount;
}

void __cdecl SCompWrite(BYTE *pbBuffer, DWORD *pdwSize, void *pParam)
{
	SCOMPBUFS *ptBufs;
	DWORD dwCount;

	ptBufs = (SCOMPBUFS *)pParam;
	if (*pdwSize < ptBufs->dwDestSize - ptBufs->dwDestPos)
		dwCount = *pdwSize;
	else
		dwCount = ptBufs->dwDestSize - ptBufs->dwDestPos;
	SMemCopy(ptBufs->pbDest + ptBufs->dwDestPos, pbBuffer, dwCount);
	ptBufs->dwDestPos += dwCount;
}

void __fastcall SCompExplode(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize)
{
	CODECDCMP *ptWork;
	SCOMPBUFS tBufs;

#line 1052
	ptWork = (CODECDCMP *)SMemAlloc(sizeof(CODECDCMP), D2_THIS_FILE, __LINE__, 0);
	tBufs.pbDest = pbDest;
	tBufs.dwDestPos = 0;
	tBufs.dwDestSize = *pdwDestSize;
	tBufs.pbSource = pbSource;
	tBufs.dwSourcePos = 0;
	tBufs.dwSourceSize = dwSize;
	CodecDecompress(SCompRead, SCompWrite, ptWork, &tBufs);
#line 1070
	SMemFree(ptWork, D2_THIS_FILE, __LINE__, 0);
	*pdwDestSize = tBufs.dwDestPos;
}

static void __fastcall SCompWaveLevel(int nLevel, BYTE *pbShift, int *pnType);
static DWORD __fastcall SCompWaveCompress(BYTE *pbDest, DWORD dwDestSize, const short *psSource, DWORD dwSize,
	DWORD dwChannels, BYTE bShift);

void __fastcall SCompWaveMono(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize, int *pnType,
	int nLevel)
{
	BYTE bShift;

	SCompWaveLevel(nLevel, &bShift, pnType);
	*pdwDestSize = SCompWaveCompress(pbDest, *pdwDestSize, (const short *)pbSource, dwSize, 1, bShift);
}

static void __fastcall SCompWaveLevel(int nLevel, BYTE *pbShift, int *pnType)
{
	if ((DWORD)nLevel > 0)
	{
		if ((DWORD)nLevel > 2)
		{
			if ((DWORD)nLevel == 3)
			{
				*pbShift = 6;
				*pnType = 8;
				return;
			}
		}
		else
		{
			*pbShift = 4;
			*pnType = 6;
			return;
		}
	}
	*pbShift = 5;
	*pnType = 7;
}

static const int sganWaveIndex[32] =
{
	-1, 0, -1, 4, -1, 2, -1, 6,
	-1, 1, -1, 5, -1, 3, -1, 7,
	-1, 1, -1, 5, -1, 3, -1, 7,
	-1, 2, -1, 4, -1, 6, -1, 8,
};
static const DWORD sgadwWaveStep[89] =
{
	7, 8, 9, 10, 11, 12, 13, 14,
	16, 17, 19, 21, 23, 25, 28, 31,
	34, 37, 41, 45, 50, 55, 60, 66,
	73, 80, 88, 97, 107, 118, 130, 143,
	157, 173, 190, 209, 230, 253, 279, 307,
	337, 371, 408, 449, 494, 544, 598, 658,
	724, 796, 876, 963, 1060, 1166, 1282, 1411,
	1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024,
	3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484,
	7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
	15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794,
	32767,
};

struct SCOMPWAVEHEADER
{
	BYTE bZero;
	BYTE bShift;
};

static DWORD __fastcall SCompWaveCompress(
BYTE *pbDest, DWORD dwDestSize, const short *psSource, DWORD dwSize,
	DWORD dwChannels, BYTE bShift)
{
	BYTE *pbStart;
	int anStep[2];
	int anPredicted[2];
	int anSample[2];
	DWORD dwChannel;
	DWORD dwSample;
	DWORD dwSamples;
	int nBudget;
	DWORD dwDiff;
	DWORD dwStep;
	DWORD dwBits;
	DWORD dwSum;
	DWORD dwBit;
	DWORD dwBitMax;
	DWORD dwDelta;
	DWORD dwSign;
	SCOMPWAVEHEADER tHeader;
	int nValue;

	pbStart = pbDest;
	if (dwDestSize < 2)
		return 2;
	tHeader.bZero = 0;
	tHeader.bShift = (BYTE)(bShift - 1);
	*(SCOMPWAVEHEADER *)pbDest = tHeader;
	pbDest += 2;
	if ((int)(pbDest - pbStart + dwChannels * 2) > (int)dwDestSize)
		return (DWORD)(pbDest - pbStart + dwChannels * 2);
	anStep[0] = 44;
	anStep[1] = 44;
	for (dwSample = 0; dwSample < dwChannels; dwSample++)
	{
		anPredicted[dwSample] = *psSource++;
		*(short *)pbDest = (short)anPredicted[dwSample];
		pbDest += 2;
	}
	nBudget = max(0, (int)dwSize / 2 - (int)(pbDest - pbStart));
	dwChannel = dwChannels - 1;
	dwSamples = dwSize >> 1;
	for (dwSample = dwChannels; dwSample < dwSamples; dwSample++)
	{
		if ((int)(pbDest - pbStart + 2) > (int)dwDestSize)
			return (DWORD)(pbDest - pbStart + 2);
		if (dwChannels == 2)
			dwChannel = dwChannel == 0;
		anSample[dwChannel] = *psSource++;
		dwDiff = (DWORD)abs(anSample[dwChannel] - anPredicted[dwChannel]);
		dwStep = sgadwWaveStep[anStep[dwChannel]];
		dwSign = anSample[dwChannel] < anPredicted[dwChannel] ? 64 : 0;
		if (dwDiff < dwStep >> bShift)
		{
			if (anStep[dwChannel])
				anStep[dwChannel]--;
			*pbDest++ = 128;
			continue;
		}
		while (dwDiff > dwStep * 2)
		{
			if (anStep[dwChannel] >= 88 || !nBudget)
				break;
			anStep[dwChannel] += 8;
			if (anStep[dwChannel] > 88)
				anStep[dwChannel] = 88;
			dwStep = sgadwWaveStep[anStep[dwChannel]];
			*pbDest++ = 129;
			nBudget--;
		}
		dwBits = 0;
		dwSum = 0;
		dwBit = 1;
		dwDelta = dwStep >> tHeader.bShift;
		dwBitMax = 32;
		if ((DWORD)(1 << (bShift - 2)) <= 32)
			dwBitMax = 1 << (bShift - 2);
		for (;;)
		{
			if (dwSum + dwStep <= dwDiff)
			{
				dwBits |= dwBit;
				dwSum += dwStep;
			}
			if (dwBit == dwBitMax)
				break;
			dwStep >>= 1;
			dwBit <<= 1;
		}
		dwSum += dwDelta;
		nValue = anPredicted[dwChannel];
		if (dwSign)
		{
			nValue -= (int)dwSum;
			if (nValue < -32768)
				nValue = -32768;
		}
		else
		{
			nValue += (int)dwSum;
			if (nValue > 32767)
				nValue = 32767;
		}
		anPredicted[dwChannel] = nValue;
		*pbDest++ = (BYTE)(dwSign | dwBits);

		anStep[dwChannel] += sganWaveIndex[dwBits & 31];
		if (anStep[dwChannel] < 0)
			anStep[dwChannel] = 0;
		else if (anStep[dwChannel] > 88)
			anStep[dwChannel] = 88;
	}
	return (DWORD)(pbDest - pbStart);
}

static DWORD __fastcall SCompWaveDecompress(BYTE *pbDest, DWORD dwDestSize, const BYTE *pbSource,
	DWORD dwSize, DWORD dwChannels);

void __fastcall SCompWaveDecompMono(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize)
{
	*pdwDestSize = SCompWaveDecompress(pbDest, *pdwDestSize, pbSource, dwSize, 1);
}

static DWORD __fastcall SCompWaveDecompress(BYTE *pbDest, DWORD dwDestSize, const BYTE *pbSource,
	DWORD dwSize, DWORD dwChannels)
{
	BYTE *pbOut;
	const BYTE *pbHead;
	DWORD dwEnd;
	int anStep[2];
	int anPredicted[2];
	DWORD dwChannel;
	DWORD dwStep;
	DWORD dwDelta;
	int nValue;
	BYTE bCode;
	DWORD i;
	BOOL fSameChannel;

	pbOut = pbDest;
	dwEnd = (DWORD)(pbSource + dwSize);
	pbHead = pbSource;
	pbSource += 2;
	anStep[0] = 44;
	anStep[1] = 44;
	for (i = 0; i < dwChannels; i++)
	{
		anPredicted[i] = *(const short *)pbSource;
		pbSource += 2;
		if (dwDestSize < 2)
			return (DWORD)(pbOut - pbDest);
		*(short *)pbOut = (short)anPredicted[i];
		pbOut += 2;
		dwDestSize -= 2;
	}
	dwChannel = dwChannels - 1;
	while ((DWORD)pbSource < dwEnd)
	{
		if (dwChannels == 2)
			dwChannel = dwChannel == 0;
		bCode = *pbSource++;
		if (bCode & 128)
		{
			fSameChannel = FALSE;
			switch (bCode & 127)
			{
			case 0:
				if (anStep[dwChannel])
					anStep[dwChannel]--;
				if (dwDestSize < 2)
					return (DWORD)(pbOut - pbDest);
				*(short *)pbOut = (short)anPredicted[dwChannel];
				pbOut += 2;
				dwDestSize -= 2;
				break;
			case 1:
				anStep[dwChannel] += 8;
				if (anStep[dwChannel] > 88)
					anStep[dwChannel] = 88;
				fSameChannel = TRUE;
				break;
			case 2:
				anStep[dwChannel] -= 8;
				if (anStep[dwChannel] < 0)
					anStep[dwChannel] = 0;
				fSameChannel = TRUE;
				break;
			}
			if (fSameChannel && dwChannels == 2)
				dwChannel = dwChannel == 0;
			continue;
		}
		dwStep = sgadwWaveStep[anStep[dwChannel]];
		dwDelta = dwStep >> pbHead[1];
		if (bCode & 1)
			dwDelta += dwStep;
		if (bCode & 2)
			dwDelta += dwStep >> 1;
		if (bCode & 4)
			dwDelta += dwStep >> 2;
		if (bCode & 8)
			dwDelta += dwStep >> 3;
		if (bCode & 16)
			dwDelta += dwStep >> 4;
		if (bCode & 32)
			dwDelta += dwStep >> 5;
		nValue = anPredicted[dwChannel];
		if (bCode & 64)
		{
			nValue -= (int)dwDelta;
			if (nValue <= -32768)
				nValue = -32768;
		}
		else
		{
			nValue += (int)dwDelta;
			if (nValue >= 32767)
				nValue = 32767;
		}
		anPredicted[dwChannel] = nValue;
		if (dwDestSize < 2)
			return (DWORD)(pbOut - pbDest);
		*(short *)pbOut = (short)nValue;
		pbOut += 2;
		dwDestSize -= 2;
		anStep[dwChannel] += sganWaveIndex[bCode & 31];
		if (anStep[dwChannel] < 0)
			anStep[dwChannel] = 0;
		else if (anStep[dwChannel] > 88)
			anStep[dwChannel] = 88;
	}
	return (DWORD)(pbOut - pbDest);
}

void __fastcall SCompWaveStereo(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize, int *pnType,
	int nLevel)
{
	BYTE bShift;

	SCompWaveLevel(nLevel, &bShift, pnType);
	*pdwDestSize = SCompWaveCompress(pbDest, *pdwDestSize, (const short *)pbSource, dwSize, 2, bShift);
}

void __fastcall SCompWaveDecompStereo(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize)
{
	*pdwDestSize = SCompWaveDecompress(pbDest, *pdwDestSize, pbSource, dwSize, 2);
}

void __fastcall SCompHuffmanCompress(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize,
	int *pnType, int nLevel)
{
	HUFFOUTSTREAM tStream;

	(&tStream)->SCompHuffOutStreamInit(pbDest, *pdwDestSize);
	HUFFETREE tTree;
	*pdwDestSize = (&tTree)->SCompHuffCompress(&tStream, pbSource, dwSize, *(BYTE *)pnType);
}

void __fastcall SCompHuffmanDecompress(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize)
{
	HUFFINSTREAM tStream;

	(&tStream)->SCompHuffInStreamInit(pbSource);
	HUFFDTREE tTree;
	*pdwDestSize = (&tTree)->SCompHuffDecompress(pbDest, *pdwDestSize, &tStream);
}

typedef void (__fastcall *PFNSCOMPCOMPRESS)(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize,
	int *pnType, int nLevel);
typedef void (__fastcall *PFNSCOMPDECOMPRESS)(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource,
	DWORD dwSize);

struct SCOMPMETHOD
{
	DWORD				dwMask;
	PFNSCOMPCOMPRESS	pfnCompress;
};

struct SDCMPMETHOD
{
	DWORD				dwMask;
	PFNSCOMPDECOMPRESS	pfnDecompress;
};

static const SCOMPMETHOD sgatCompMethods[4] =
{
	{ 64, SCompWaveMono },
	{ 128, SCompWaveStereo },
	{ 1, SCompHuffmanCompress },
	{ 8, SCompImplode },
};

static const SDCMPMETHOD sgatDcmpMethods[4] =
{
	{ 64, SCompWaveDecompMono },
	{ 128, SCompWaveDecompStereo },
	{ 1, SCompHuffmanDecompress },
	{ 8, SCompExplode },
};

BOOL __stdcall SCompCompress(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize, DWORD dwMethods,
	int nType, int nLevel)
{
	DWORD dwDestSize;
	DWORD dwOutSize;
	DWORD dwUnmatchedMethods;
	DWORD nCount;
	BYTE *pbAlloc;
	BYTE *pbOut;
	const SCOMPMETHOD *ptMethod;
	DWORD dwInSize;

	dwDestSize = *pdwDestSize;
	VALIDATEBEGIN;
	VALIDATE(pbDest);
	VALIDATE(pdwDestSize);
	VALIDATE(dwDestSize >= dwSize);
	VALIDATE(pbSource);
	VALIDATEEND;
	nCount = 0;
	dwUnmatchedMethods = dwMethods;
	for (ptMethod = sgatCompMethods; (INT_PTR)ptMethod < (INT_PTR)&sgatCompMethods[4]; ptMethod++)
	{
		if (dwMethods & ptMethod->dwMask)
			nCount++;
		dwUnmatchedMethods &= ~ptMethod->dwMask;
	}
	if (dwUnmatchedMethods)
		return FALSE;
	pbAlloc = NULL;
	if (nCount >= 2 || (pbDest + dwSize > pbSource && pbSource + dwSize > pbDest && nCount))
	{
#line 1252
		pbAlloc = (BYTE *)SMemAlloc(dwSize, D2_THIS_FILE, __LINE__, 0);
	}
	dwInSize = dwSize;
	for (ptMethod = sgatCompMethods; (INT_PTR)ptMethod < (INT_PTR)&sgatCompMethods[4]; ptMethod++)
	{
		if (!(dwMethods & ptMethod->dwMask))
			continue;
		nCount--;
		if (nCount & 1)
			pbOut = pbAlloc;
		else
			pbOut = pbDest + 1;
		if (pbOut + dwInSize > pbSource && dwInSize + pbSource > pbOut)
		{
			if (pbOut + dwInSize > pbAlloc && dwInSize + pbAlloc > pbOut)
				pbOut = pbDest + 1;
			else
				pbOut = pbAlloc;
		}
		dwOutSize = dwInSize - 1;
		ptMethod->pfnCompress(pbOut, &dwOutSize, pbSource, dwInSize, &nType, nLevel);
		if (dwOutSize + 1 < dwInSize)
		{
			pbSource = pbOut;
			dwInSize = dwOutSize;
		}
		else
			dwMethods &= ~ptMethod->dwMask;
	}
	if (pbSource != pbDest)
	{
		if (pbSource == pbDest + 1)
		{
			*pbDest = (BYTE)dwMethods;
			dwInSize++;
		}
		else if (dwMethods)
		{
			SMemCopy(pbDest + 1, pbSource, dwInSize);
			dwInSize++;
			*pbDest = (BYTE)dwMethods;
		}
		else
			SMemCopy(pbDest, pbSource, dwInSize);
	}
	*pdwDestSize = dwInSize;
	if (pbAlloc)
	{
#line 1304
		SMemFree(pbAlloc, D2_THIS_FILE, __LINE__, 0);
	}
	return TRUE;
}

BOOL __stdcall SCompDecompress(BYTE *pbDest, DWORD *pdwDestSize, BYTE *pbSource, DWORD dwSize)
{
	DWORD dwDestSize;
	DWORD dwOutSize;
	DWORD dwMethods;
	DWORD dwUnmatchedMethods;
	DWORD nCount;
	BYTE *pbAlloc;
	BYTE *pbOut;
	BYTE *pbIn;
	DWORD dwInSize;
	const SDCMPMETHOD *ptMethod; const PFNSCOMPDECOMPRESS *ppfn;

	VALIDATEBEGIN; dwDestSize = *pdwDestSize;
	VALIDATE(pbDest);
	VALIDATE(dwDestSize >= dwSize);
	VALIDATE(pbSource);
	VALIDATE(dwSize >= 1);
	VALIDATEEND;
	if (dwSize == dwDestSize)
	{
		if (pbDest != pbSource)
			SMemCopy(pbDest, pbSource, dwSize);
		return TRUE;
	}
	nCount = 0;
	dwMethods = *pbSource++;
	dwSize--;
	dwUnmatchedMethods = dwMethods;
	for (ptMethod = &sgatDcmpMethods[3]; (INT_PTR)ptMethod >= (INT_PTR)sgatDcmpMethods; ptMethod--)
	{
		if (dwMethods & ptMethod->dwMask)
			nCount++;
		dwUnmatchedMethods &= ~ptMethod->dwMask;
	}
	if (dwUnmatchedMethods)
		return FALSE;
	pbAlloc = NULL;
	if (nCount >= 2 || (pbDest + dwSize > pbSource && pbSource + dwSize > pbDest && nCount))
	{
#line 1353
		pbAlloc = (BYTE *)SMemAlloc(dwDestSize, D2_THIS_FILE, __LINE__, 0);
	}
	pbIn = pbSource;
	dwInSize = dwSize;
	for (ppfn = &sgatDcmpMethods[3].pfnDecompress; (INT_PTR)ppfn >= (INT_PTR)&sgatDcmpMethods[0].pfnDecompress; ppfn -= 2)
	{
		if (!(((const DWORD *)ppfn)[-1] & dwMethods))
			continue;
		nCount--;
		if (nCount & 1)
			pbOut = pbAlloc;
		else
			pbOut = pbDest;
		if (pbOut + dwInSize > pbIn && dwInSize + pbIn > pbOut)
		{
			if (pbOut + dwInSize > pbAlloc && dwInSize + pbAlloc > pbOut)
				pbOut = pbDest;
			else
				pbOut = pbAlloc;
		}
		dwOutSize = dwDestSize;
		(*ppfn)(pbOut, &dwOutSize, pbIn, dwInSize);
		dwInSize = dwOutSize;
		pbIn = pbOut;
	}
	if (pbIn != pbDest)
		SMemCopy(pbDest, pbIn, dwInSize);
	*pdwDestSize = dwInSize;
	if (pbAlloc)
	{
#line 1384
		SMemFree(pbAlloc, D2_THIS_FILE, __LINE__, 0);
	}
	return TRUE;
}
