#include "FogLocal.h"

static BYTE sgabLengths[256] =
{
	1, 4, 6, 7, 7, 6, 7, 7, 7, 8, 7, 8, 8, 7, 9, 8,
	8, 8, 7, 6, 6, 7, 8, 8, 8, 9, 9, 10, 10, 8, 7, 8,
	8, 10, 10, 10, 10, 9, 10, 10, 9, 10, 10, 10, 10, 10, 10, 11,
	9, 9, 10, 10, 10, 10, 10, 10, 10, 10, 10, 9, 10, 10, 10, 10,
	9, 10, 10, 9, 10, 9, 10, 10, 10, 10, 10, 10, 9, 9, 10, 11,
	9, 8, 9, 10, 11, 9, 9, 10, 9, 10, 10, 10, 11, 10, 10, 10,
	10, 10, 9, 9, 9, 10, 10, 7, 7, 7, 10, 9, 8, 7, 10, 10,
	10, 11, 10, 10, 10, 10, 10, 10, 10, 10, 10, 11, 10, 10, 10, 10,
	7, 10, 10, 10, 11, 11, 11, 11, 11, 10, 10, 11, 11, 11, 11, 10,
	9, 11, 11, 10, 11, 9, 9, 9, 10, 11, 11, 11, 11, 11, 11, 11,
	10, 11, 10, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
	10, 11, 11, 11, 11, 11, 11, 11, 10, 11, 11, 11, 11, 11, 11, 11,
	10, 11, 10, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 10, 11,
	11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
	10, 11, 10, 11, 11, 11, 11, 11, 10, 11, 11, 11, 11, 11, 11, 11,
	10, 11, 11, 11, 11, 11, 11, 11, 10, 11, 11, 11, 11, 11, 11, 6,
};
static DWORD sgadwMasks[16] =
{
	0, 1, 3, 7, 15, 31, 63, 127, 255, 511, 1023, 2047, 4095, 8191, 16383, 32767,
};
static __int64 sgaqwCounts[256] = { 0 };
static BYTE *sgapbDecode[256] = { 0 };
static BYTE sgabDecode[1280] = { 0 };
static BYTE sgabCodes[256] = { 0 };
static __int64 sgqwBytesIn = 0;
static __int64 sgqwBytesOut = 0;

BOOL __fastcall FogHuffmanSetLengths(const BYTE *pbLengths)
{
	int anCount[16];
	BYTE abSymbols[256];
	BYTE abSymbolLengths[256];
	BYTE *pbEntry;
	DWORD dwCode;
	int nLength;
	int nTop;
	int nIndex;
	int nCodes;
	int nCopies;
	int i;
	int j;
	int k;

	memset(anCount, 0, sizeof(anCount));
	for (i = 0; i < 256; i++)
	{
		if (pbLengths[i] <= 0 || pbLengths[i] >= 16)
			return FALSE;
		anCount[pbLengths[i]]++;
	}
	for (i = 15; i > 0; i--)
	{
		nCodes = anCount[i];
		anCount[i] = anCount[0];
		anCount[0] += nCodes;
	}
	for (i = 0; i < 256; i++)
		abSymbols[anCount[pbLengths[i]]++] = (BYTE)i;
	for (i = 0; i < 256; i++)
	{
		abSymbolLengths[i] = pbLengths[abSymbols[i]];
		sgabLengths[i] = pbLengths[i];
	}
	sgabCodes[abSymbols[0]] = 0;
	for (i = 1; i < 256; i++)
		sgabCodes[abSymbols[i]] = (BYTE)((sgabCodes[abSymbols[i - 1]] + 1) >> (abSymbolLengths[i - 1] - abSymbolLengths[i]));
	pbEntry = sgabDecode;
	for (i = 255; i >= 0; i--)
	{
		if (abSymbolLengths[i] <= 8)
		{
			nIndex = sgabCodes[abSymbols[i]] << (8 - abSymbolLengths[i]);
			nCopies = 1u << (8 - abSymbolLengths[i]);
			sgapbDecode[nIndex] = pbEntry;
			pbEntry[0] = 0;
			sgapbDecode[nIndex][1] = abSymbols[i];
			sgapbDecode[nIndex][2] = abSymbolLengths[i];
			pbEntry += 3;
			for (k = 0; k < nCopies; k++)
				sgapbDecode[nIndex + k] = sgapbDecode[nIndex];
		}
		else
		{
			nLength = abSymbolLengths[i];
			dwCode = sgabCodes[abSymbols[i]];
			nTop = dwCode >> (BYTE)(nLength - 8);
			if (!(dwCode & ((1 << (abSymbolLengths[i] - 8)) - 1)))
			{
				nCodes = 1 << (abSymbolLengths[i] - 8);
				sgapbDecode[nTop] = pbEntry;
				*pbEntry++ = (BYTE)(abSymbolLengths[i] - 8);
				for (k = 0, j = i; k < nCodes; j++)
				{
					nCopies = 1 << (nLength - abSymbolLengths[i + k]);
					if (nCopies)
					{
						pbEntry += nCopies * 2;
						do
						{
							sgapbDecode[nTop][k * 2 + 1] = abSymbols[j];
							sgapbDecode[nTop][k * 2 + 2] = abSymbolLengths[j];
							k++;
						} while (--nCopies);
					}
				}
			}
		}
	}
	return TRUE;
}

void __fastcall FogHuffmanReset(void)
{
	int i;

	for (i = 0; i < 256; i++)
		sgaqwCounts[i] = 0;
	sgqwBytesIn = 0;
	sgqwBytesOut = 0;
	FogHuffmanSetLengths(sgabLengths);
}

DWORD __fastcall FogHuffmanTally(const BYTE *pbData, DWORD dwSize)
{
	DWORD dwBits;
	DWORD dwBytes;
	DWORD i;
	BYTE bValue;

	i = 0;
	dwBits = 0;
	for (; i < dwSize; i++)
	{
		bValue = pbData[i];
		sgaqwCounts[bValue]++;
		dwBits += sgabLengths[bValue];
	}
	dwBytes = (dwBits + 7) / 8 + 1;
	if (dwBytes >= 240)
		dwBytes++;
	sgqwBytesIn += dwSize;
	sgqwBytesOut += dwBytes;
	return dwBytes;
}

int __fastcall FogHuffmanEncode(BYTE *pbDst, int nDstSize, const BYTE *pbSrc, int nSize)
{
	BYTE *pbStart;
	BYTE bValue;
	BYTE bBits;
	DWORD dwCode;
	int nLength;
	int nFree;

	pbStart = pbDst;
	bBits = 0;
	nFree = 8;
	while (nSize--)
	{
		bValue = *pbSrc++;
		nLength = sgabLengths[bValue];
		dwCode = sgabCodes[bValue];
		while (nLength >= nFree)
		{
			nLength -= nFree;
			if (!nDstSize--)
				return 0;
			*pbDst++ = (BYTE)(bBits | (dwCode >> nLength));
			bBits = 0;
			nFree = 8;
		}
		if (nLength)
		{
			nFree -= nLength;
			bBits |= (BYTE)(dwCode << nFree);
		}
	}
	if (nFree < 8)
	{
		if (!nDstSize)
			return 0;
		*pbDst++ = bBits;
	}
	return pbDst - pbStart;
}

int __fastcall FogHuffmanDecode(BYTE *pbDst, int nDstSize, const BYTE *pbSrc, DWORD dwSrcSize)
{
	BYTE *pbStart;
	BYTE *pbEntry;
	DWORD dwBits;
	DWORD dwIndex;
	int nShift;
	int nLength;

	pbStart = pbDst;
	dwBits = 0;
	nShift = 32;
	while (1)
	{
		while (nShift >= 8 && dwSrcSize > 0)
		{
			nShift -= 8;
			dwSrcSize--;
			dwBits |= *pbSrc++ << nShift;
		}
		pbEntry = sgapbDecode[dwBits >> 24];
		dwIndex = (dwBits >> (24 - pbEntry[0])) & sgadwMasks[pbEntry[0]];
		nLength = pbEntry[dwIndex * 2 + 2];
		nShift += nLength;
		if (nShift > 32)
			return pbDst - pbStart;
		if (!nDstSize--)
			return 0;
		*pbDst++ = pbEntry[dwIndex * 2 + 1];
		dwBits <<= nLength;
	}
}
