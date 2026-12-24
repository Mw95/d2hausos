#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\Fog\\Src\\Excel\\Excel.cpp"
#include "../FogLocal.h"
#include "../FogLocalAsync.h"
#include "../FogLocalSafesock.h"
#include "D2Macros.h"
#include <limits.h>
#include <string.h>

extern "C" int __stdcall ExcelIndexGetIndexFromCode(struct EXCELINDEX *hIndex, DWORD dwCode, int nUnused);
extern "C" int __stdcall ExcelIndexAddCode(struct EXCELINDEX *hIndex, DWORD dwCode);
extern "C" int __stdcall ExcelIndexGetIndexFromStr(struct EXCELINDEX *hIndex, const char *pszStr, int nUnused);
extern "C" int __stdcall ExcelIndexAddStr(struct EXCELINDEX *hIndex, const char *pszStr);
#define EXCELMAXCELLS 280
#define SYM_TAB '\t'
#define SYM_CR '\r'
#define SYM_EOL '\n'
#define EXCEL_TYPE_BYTE_OR 5
#define EXCELNOCOLUMN 32767

struct EXCELFILE
{
	char *pData;
	char *pFirstRow;
	DWORD nRowCount;
	DWORD nCellCount;
};

typedef int (__fastcall *EXCELVALUEPROC)(const char *pszText);
typedef void (__fastcall *EXCELFIELDPROC)(const char *pszText, void *pRecord, DWORD nOffset, DWORD nSize, int row, int col);

struct EXCELFIELD
{
	char *pszName;
	DWORD nType;
	DWORD nSize;
	DWORD nOffset;
	union
	{
		struct EXCELINDEX **phIndex;
		EXCELVALUEPROC pfnValue;
		EXCELFIELDPROC pfnField;
	};
};

struct EXCELCODE
{
	union
	{
		DWORD dwCode;
		char acCode[4];
	};
	int nIndex;
};

struct EXCELNODE
{
	char szName[32];
	int nIndex;
	EXCELNODE *ptLess;
	EXCELNODE *ptMore;
};

struct EXCELINDEX
{
	int nSize;
	int nMax;
	EXCELCODE *pTbl;
	EXCELNODE *pStrTbl;
};

struct EXCELNAME
{
	EXCELNAME *pNext;
	DWORD dwHash;
	EXCELFIELD *ptData;
};

static inline DWORD ExcelHashBucket(DWORD dwHash)
{
	return (((((dwHash & 16711680) ^ (dwHash >> 8)) >> 8) ^ (dwHash & 65280)) >> 8) ^ (dwHash & 255);
}

void __stdcall BitManipSetBit(BYTE *pBits, int nBit);
void __stdcall BitManipClearBit(BYTE *pBits, int nBit);
void __fastcall FogStringLower(char *pszString, int nLength);
void *__fastcall ErrorManagerPoolRealloc(D2POOLSYSTEM *pPool, void *pMemory, int nSize, const char *pszFile, int nLine, int nUnused);
void __stdcall ExcelClose(EXCELFILE *file);
int __fastcall ExcelIndexGetOrAddStr(struct EXCELINDEX *hIndex, const char *pszStr);

static const char *sgpszNoName = "???";

EXCELFILE *__stdcall ExcelOpen(char *pData, int nSize)
{
	EXCELFILE *file;
	char *data;
	char *end;
	char *row;
	char ch;

	data = pData;
	end = pData + nSize;
#line 77
	file = (EXCELFILE *)D2ALLOCPOOL(NULL, sizeof(EXCELFILE));
	file->pData = pData;
	file->pFirstRow = NULL;
	file->nRowCount = 0;
	file->nCellCount = 0;
	while (data < end)
	{
		ch = *data++;
		if (ch == SYM_TAB)
		{
			data[-1] = 0;
			file->nCellCount++;
		}
		else if (ch == SYM_CR)
		{
			data[-1] = 0;
#line 92
			D2ASSERT(*data == SYM_EOL);
			data++;
			file->nCellCount++;
			break;
		}
	}
	if (data >= end)
	{
		ExcelClose(file);
		return NULL;
	}
#line 103
	D2ASSERT(file->nCellCount <= EXCELMAXCELLS);
	file->pFirstRow = data;
	while (data < end)
	{
		row = data;
		while (data < end)
		{
			ch = *data++;
			if (ch == SYM_TAB)
				data[-1] = 0;
			else if (ch == SYM_CR)
			{
				data[-1] = 0;
#line 117
				D2ASSERT(*data == SYM_EOL);
				data++;
				file->nRowCount++;
				break;
			}
		}
		if (!SStrCmp(row, "Expansion", 10))
		{
			file->nRowCount--;
			SMemCopy(row, data, end - data);
			end -= data - row;
			data = row;
		}
	}
	return file;
}

void __stdcall ExcelClose(EXCELFILE *file)
{
#line 154
	D2FREE2(file->pData);
#line 155
	D2FREEPOOL(NULL, file);
}

DWORD __stdcall ExcelGetRowCount(EXCELFILE *file)
{
	return file->nRowCount;
}

static __inline void ExcelPadCode(char *pszCode, const char *pszText)
{
	if (!pszText[0])
	{
		pszCode[0] = ' ';
		pszCode[1] = ' ';
		pszCode[2] = ' ';
		pszCode[3] = ' ';
	}
	else
	{
		pszCode[0] = pszText[0];
		if (!pszText[1])
		{
			pszCode[1] = ' ';
			pszCode[2] = ' ';
			pszCode[3] = ' ';
		}
		else
		{
			pszCode[1] = pszText[1];
			if (!pszText[2])
			{
				pszCode[2] = ' ';
				pszCode[3] = ' ';
			}
			else
			{
				pszCode[2] = pszText[2];
				if (!pszText[3])
					pszCode[3] = ' ';
				else
					pszCode[3] = pszText[3];
			}
		}
	}
}

static int __stdcall ExcelMapColumns(WORD *pwColumns, EXCELFILE *file, EXCELFIELD *ptFields)
{
	EXCELNAME *aptBuckets[256];
	EXCELNAME atNames[EXCELMAXCELLS];
	EXCELFIELD *ptData;
	EXCELNAME *ptName;
	const char *pszName;
	char *data;
	DWORD nameCount;
	DWORD dwHash;
	DWORD dwBucket;
	DWORD i;
	int nColumns;

	nameCount = 0;
	nColumns = 0;
	for (ptData = ptFields; ptData->nType; ptData++)
	{
		if (ptData->nType == EXCEL_TYPE_BYTE_OR)
		{
			for (i = 1; i < ptData->nSize; i++)
			{
				ptData++;
#line 196
				D2ASSERT(ptData->nType == EXCEL_TYPE_BYTE_OR);
			}
		}
	}
	SMemZero(aptBuckets, sizeof(aptBuckets));
	for (ptData = ptFields; ptData->nType; ptData++)
	{
#line 204
		D2ASSERT(nameCount < EXCELMAXCELLS);
		ptName = &atNames[nameCount++];
		pszName = ptData->pszName;
		dwHash = SStrHash(pszName, 0, 0);
		ptName->dwHash = dwHash;
		ptName->ptData = ptData;
		dwBucket = ExcelHashBucket(dwHash);
		ptName->pNext = aptBuckets[dwBucket];
		aptBuckets[dwBucket] = ptName;
	}
	data = file->pData;
	for (i = 0; i < file->nCellCount; i++)
	{
		dwHash = SStrHash(data, 0, 0);
		for (ptName = aptBuckets[ExcelHashBucket(dwHash)]; ptName; ptName = ptName->pNext)
		{
			if (ptName->dwHash == dwHash && !SStrCmpI(data, ptName->ptData->pszName, 2147483647))
				break;
		}
		if (ptName)
		{
			ptName->dwHash = 0;
			pwColumns[nColumns++] = (WORD)(ptName->ptData - ptFields);
		}
		else
			pwColumns[nColumns++] = EXCELNOCOLUMN;
		while (*data)
			data++;
		data++;
	}
	ptName = atNames;
	for (i = 0; i < nameCount; i++, ptName++)
	{
		if (ptName->dwHash)
			pwColumns[nColumns++] = (WORD)(ptName->ptData - ptFields);
	}
	return nColumns;
}

void __stdcall ExcelReadRecords(EXCELFILE *file, EXCELFIELD *ptFields, BYTE *pMem, DWORD nMemHgt, DWORD nMemSpan)
{
	WORD awColumns[EXCELMAXCELLS];
	EXCELFIELD *ptData;
	char *data;
	char *cell;
	char *name;
	BYTE *dst;
	BYTE *end;
	BYTE *pFirst;
	char acText[32];
	DWORD dwKey;
	BOOL fKeys;
	int nColumns;
	int nIndex;
	int row;
	int col;
	int n;
	int i;

#line 274
	D2ASSERT(nMemHgt > 0);
#line 275
	D2ASSERT(nMemSpan > 0);
	nColumns = ExcelMapColumns(awColumns, file, ptFields);
	fKeys = FALSE;
	for (col = 0; col < (int)file->nCellCount; col++)
	{
		if (awColumns[col] == EXCELNOCOLUMN)
			continue;
		switch (ptFields[awColumns[col]].nType)
		{
		case 10:
		case 12:
		case 14:
		case 16:
		case 17:
		case 18:
			fKeys = TRUE;
			break;
		}
	}
	pFirst = pMem;
	if (fKeys)
	{
		data = file->pFirstRow;
		for (row = 0; row < (int)file->nRowCount; row++)
		{
			for (col = 0; col < (int)file->nCellCount; col++)
			{
				if (awColumns[col] == EXCELNOCOLUMN)
				{
					while (*data)
						data++;
					data++;
					continue;
				}
				ptData = &ptFields[awColumns[col]];
				dst = pMem + ptData->nOffset;
				switch (ptData->nType)
				{
				case 10:
				case 12:
				case 14:
					*(DWORD *)acText = 0;
					for (i = 0; *data && i < 4; i++, data++)
						acText[i] = *data;
					while (*data)
						data++;
					data++;
					ExcelPadCode((char *)&dwKey, acText);
					nIndex = ExcelIndexAddCode(*ptData->phIndex, dwKey);
					switch (ptData->nType)
					{
					case 10:
						*(DWORD *)dst = dwKey;
						break;
					case 12:
#line 342
						D2ASSERT(nIndex <= UCHAR_MAX);
						*dst = (BYTE)dwKey;
						break;
					case 14:
#line 346
						D2ASSERT(nIndex <= USHRT_MAX);
						*(WORD *)dst = (WORD)dwKey;
						break;
					}
					break;
				case 16:
					cell = (char *)dst;
					end = dst + ptData->nSize - 1;
					while (*data && dst < end)
						*dst++ = *data++;
					*dst = 0;
					while (*data)
						data++;
					data++;
					ExcelIndexAddStr(*ptData->phIndex, cell);
					break;
				case 17:
				case 18:
				{
					char szName[32];

					name = szName;
					while (*data && name < szName + sizeof(szName) - 1)
						*name++ = *data++;
					*name = 0;
					while (*data)
						data++;
					data++;
					nIndex = ExcelIndexGetOrAddStr(*ptData->phIndex, szName);
					dst = pMem + ptData->nOffset;
					if (ptData->nType == 17)
						*(WORD *)dst = (WORD)nIndex;
					else
						*(int *)dst = nIndex;
					break;
				}
				default:
					while (*data)
						data++;
					data++;
					break;
				}
			}
#line 389
			D2ASSERT(*data == SYM_EOL);
			data++;
			pMem += nMemSpan;
		}
	}
	pMem = pFirst;
	data = file->pFirstRow;
	for (row = 0; row < (int)file->nRowCount; row++)
	{
		for (col = 0; col < (int)file->nCellCount; col++)
		{
			if (awColumns[col] == EXCELNOCOLUMN)
			{
				while (*data)
					data++;
				data++;
				continue;
			}
			cell = data;
			ptData = &ptFields[awColumns[col]];
			dst = pMem + ptData->nOffset;
			end = dst + ptData->nSize;
			switch (ptData->nType)
			{
			case 1:
			case 7:
				while (*data && dst < end)
					*dst++ = *data++;
				while (*data)
					data++;
				data++;
				*dst = 0;
				break;
			case 9:
				*(DWORD *)acText = 0;
				for (i = 0; *data && i < 4; i++, data++)
					acText[i] = *data;
				while (*data)
					data++;
				data++;
				ExcelPadCode((char *)dst, acText);
				break;
			case 10:
			case 12:
			case 14:
			case 16:
			case 17:
			case 18:
				while (*data)
					data++;
				data++;
				break;
			case 11:
			case 13:
			case 15:
				*(DWORD *)acText = 0;
				for (i = 0; *data && i < 4; i++, data++)
					acText[i] = *data;
				while (*data)
					data++;
				data++;
				ExcelPadCode((char *)&dwKey, acText);
				nIndex = ExcelIndexGetIndexFromCode(*ptData->phIndex, dwKey, TRUE);
				switch (ptData->nType)
				{
				case 11:
					*(int *)dst = nIndex;
					break;
				case 13:
					*dst = (BYTE)nIndex;
					break;
				case 15:
					*(WORD *)dst = (WORD)nIndex;
					break;
				}
				break;
			case 19:
			case 20:
			case 21:
				name = acText;
				while (*data && name < acText + sizeof(acText) - 1)
					*name++ = *data++;
				*name = 0;
				while (*data)
					data++;
				data++;
				nIndex = ExcelIndexGetIndexFromStr(*ptData->phIndex, acText, TRUE);
				switch (ptData->nType)
				{
				case 19:
					*(int *)dst = nIndex;
					break;
				case 20:
					*(WORD *)dst = (WORD)nIndex;
					break;
				case 21:
					*dst = (BYTE)nIndex;
					break;
				}
				break;
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 8:
			case 26:
				if (*data == '-')
					data++;
				n = 0;
				while (*data)
					n = n * 10 + *data++ - '0';
				if (*cell == '-')
					n = -n;
				data++;
				switch (ptData->nType)
				{
				case 2:
					*(int *)dst = n;
					break;
				case 8:
					*(int *)dst = n;
					break;
				case 3:
					*(WORD *)dst = (WORD)n;
					break;
				case 4:
					*dst = (BYTE)n;
					break;
				case 6:
					*dst = (BYTE)n;
					break;
				case 5:
					if (cell + 1 != data)
						*dst = (BYTE)n;
					break;
				case 26:
					if (n)
						BitManipSetBit(dst, ptData->nSize);
					else
						BitManipClearBit(dst, ptData->nSize);
					break;
				}
				break;
			case 22:
			{
				char szValue[256];

				name = szValue;
				while (*data && name < szValue + sizeof(szValue))
					*name++ = *data++;
				while (*data)
					data++;
				data++;
				*name = 0;
				if (ptData->pfnValue)
					*(WORD *)dst = (WORD)ptData->pfnValue(szValue);
				break;
			}
			case 23:
			case 24:
			case 25:
			{
				char szField[256];

				name = szField;
				while (*data && name < szField + sizeof(szField))
					*name++ = *data++;
				while (*data)
					data++;
				data++;
				*name = 0;
				if (ptData->pfnField)
					ptData->pfnField(szField, pMem, ptData->nOffset, ptData->nSize, row, col);
				break;
			}
			default:
				__assume(0);
			}
		}
		for (; col < nColumns; col++)
		{
			ptData = &ptFields[awColumns[col]];
			dst = pMem + ptData->nOffset;
			switch (ptData->nType)
			{
			case 1:
				*dst = 0;
				break;
			case 2:
				*(DWORD *)dst = 0;
				break;
			case 3:
				*(WORD *)dst = 0;
				break;
			case 4:
				*dst = 0;
				break;
			case 5:
				*dst = 0;
				break;
			case 6:
				*dst = 0;
				break;
			case 7:
				*dst = 0;
				break;
			case 8:
				*(DWORD *)dst = 0;
				break;
			case 9:
				*(DWORD *)dst = 0;
				break;
			case 10:
				*(DWORD *)dst = 0;
				break;
			case 11:
				*(int *)dst = -1;
				break;
			case 12:
				*dst = 0;
				break;
			case 13:
				*dst = (BYTE)-1;
				break;
			case 14:
				*(WORD *)dst = 0;
				break;
			case 15:
				*(WORD *)dst = (WORD)-1;
				break;
			case 16:
				*dst = 0;
				break;
			case 17:
				*(WORD *)dst = 0;
				break;
			case 18:
				*(DWORD *)dst = 0;
				break;
			case 19:
				*(DWORD *)dst = (DWORD)-1;
				break;
			case 20:
				*(WORD *)dst = (WORD)-1;
				break;
			case 21:
				*dst = (BYTE)-1;
				break;
			case 22:
				*(WORD *)dst = 0;
				break;
			case 23:
			case 24:
			case 25:
				if (ptData->pfnField)
					ptData->pfnField(NULL, pMem, ptData->nOffset, ptData->nSize, row, col);
				break;
			case 26:
				break;
			default:
				__assume(0);
			}
		}
#line 646
		D2ASSERT(*data == SYM_EOL);
		data++;
		pMem += nMemSpan;
	}
}

extern "C" EXCELINDEX *__stdcall ExcelIndexCreate(const char *pszFile, int nLine)
{
	EXCELINDEX *ptIndex;

	ptIndex = (EXCELINDEX *)ErrorManagerPoolAlloc(NULL, sizeof(EXCELINDEX), pszFile, nLine, 0);
	memset(ptIndex, 0, sizeof(EXCELINDEX));
	return ptIndex;
}

static void __fastcall ExcelIndexFreeNode(EXCELNODE *pNode)
{
	if (pNode->ptLess)
		ExcelIndexFreeNode(pNode->ptLess);
	if (pNode->ptMore)
		ExcelIndexFreeNode(pNode->ptMore);
#line 838
	D2FREEPOOL(NULL, pNode);
}

extern "C" void __stdcall ExcelIndexFree(EXCELINDEX *hIndex)
{
	if (hIndex)
	{
		if (hIndex->pStrTbl)
			ExcelIndexFreeNode(hIndex->pStrTbl);
		if (hIndex->pTbl)
#line 861
			D2FREEPOOL(NULL, hIndex->pTbl);
#line 864
		D2FREEPOOL(NULL, hIndex);
	}
}

static __inline void ExcelCodeToText(DWORD dwCode, char *pszCode)
{
	const char *pcCode = (const char *)&dwCode;

	pszCode[0] = pcCode[0] != ' ' ? pcCode[0] : 0;
	pszCode[1] = pcCode[1] != ' ' ? pcCode[1] : 0;
	pszCode[2] = pcCode[2] != ' ' ? pcCode[2] : 0;
	pszCode[3] = pcCode[3] != ' ' ? pcCode[3] : 0;
	pszCode[4] = 0;
}

#define EXCEL_FIRST_CODE 0x202020a0

extern "C" int __stdcall ExcelIndexGetIndexFromCode(EXCELINDEX *hIndex, DWORD dwCode, BOOL fLog)
{
	EXCELCODE *pTbl;
	int min;
	int max;
	int mid;

	min = 0;
	max = hIndex->nSize;
	pTbl = hIndex->pTbl;
	if (!max || !pTbl)
		ErrorManagerLog("Invalid index for linked field");
	while (min < max)
	{
		mid = min + (max - min) / 2;
		if (dwCode > pTbl[mid].dwCode)
			min = mid + 1;
		else if (dwCode < pTbl[mid].dwCode)
			max = mid;
		else
			return pTbl[mid].nIndex;
	}
	if (fLog && dwCode > EXCEL_FIRST_CODE)
	{
		char szCode[5];

		ExcelCodeToText(dwCode, szCode);
		ErrorManagerLog("Failed to find code '%s' in index", szCode);
	}
	return -1;
}

extern "C" BOOL __stdcall ExcelIndexGetCodeFromIndex(EXCELINDEX *hIndex, int nIndex, char *pszCode)
{
	EXCELCODE *pTbl;
	int i;

	pTbl = hIndex->pTbl;
	if (pTbl && nIndex >= 0 && nIndex < hIndex->nSize)
	{
		for (i = 0; i < hIndex->nSize; i++)
		{
			if (nIndex == pTbl[i].nIndex)
			{
				pszCode[0] = pTbl[i].acCode[0] != ' ' ? pTbl[i].acCode[0] : 0;
				pszCode[1] = pTbl[i].acCode[1] != ' ' ? pTbl[i].acCode[1] : 0;
				pszCode[2] = pTbl[i].acCode[2] != ' ' ? pTbl[i].acCode[2] : 0;
				pszCode[3] = pTbl[i].acCode[3] != ' ' ? pTbl[i].acCode[3] : 0;
				pszCode[4] = 0;
				return TRUE;
			}
		}
	}
	return FALSE;
}

extern "C" int __stdcall ExcelIndexAddCode(EXCELINDEX *hIndex, DWORD dwCode)
{
	EXCELINDEX *ptIndex;
	EXCELCODE *pTbl;
	DWORD dwNewCode;
	int nMax;
	int nIndex;
	int min;
	int max;
	int mid;

#line 973
	D2ASSERT(hIndex);
	ptIndex = hIndex;
	dwNewCode = dwCode;
#line 980
	D2ASSERT(!ptIndex->pStrTbl);
	if (ptIndex->nMax <= ptIndex->nSize)
	{
		nMax = ptIndex->nMax + 64;
#line 987
		ptIndex->pTbl = (EXCELCODE *)ErrorManagerPoolRealloc(NULL, ptIndex->pTbl, nMax * sizeof(EXCELCODE), D2_THIS_FILE, __LINE__, 0);
		memset(&ptIndex->pTbl[ptIndex->nMax], 0, 64 * sizeof(EXCELCODE));
		ptIndex->nMax = nMax;
	}
retry:
	min = 0;
	max = ptIndex->nSize;
	pTbl = ptIndex->pTbl;
	while (min < max)
	{
		mid = min + (max - min) / 2;
		if (dwCode > pTbl[mid].dwCode)
			min = mid + 1;
		else if (dwCode < pTbl[mid].dwCode)
			max = mid;
		else
		{
			if (dwCode == dwNewCode && dwCode > EXCEL_FIRST_CODE)
			{
				char szCode[5];

				ExcelCodeToText(dwCode, szCode);
				ErrorManagerLog("Duplicate code index '%s'", szCode);
			}
			dwCode++;
			goto retry;
		}
	}
	if (min < ptIndex->nSize)
		memmove(&pTbl[min + 1], &pTbl[min], (ptIndex->nSize - min) * sizeof(EXCELCODE));
	ptIndex->pTbl[min].dwCode = dwCode;
	ptIndex->pTbl[min].nIndex = ptIndex->nSize;
	nIndex = ptIndex->pTbl[min].nIndex;
	ptIndex->nSize++;
	return nIndex;
}

static const char *__fastcall ExcelIndexFindName(EXCELNODE *pNode, int nIndex)
{
	const char *pszName;

	if (!pNode)
		return sgpszNoName;
	if (pNode->nIndex == nIndex)
		return pNode->szName;
	if (pNode->ptLess)
	{
		pszName = ExcelIndexFindName(pNode->ptLess, nIndex);
		if (pszName != sgpszNoName)
			return pszName;
	}
	if (pNode->ptMore)
	{
		pszName = ExcelIndexFindName(pNode->ptMore, nIndex);
		if (pszName != sgpszNoName)
			return pszName;
	}
	return sgpszNoName;
}

extern "C" const char *__stdcall ExcelIndexGetStrFromIndex(EXCELINDEX *hIndex, int nIndex, BOOL fLog)
{
	const char *pszName;

	if (!hIndex)
	{
		if (fLog)
			ErrorManagerLog("null index");
		return sgpszNoName;
	}
	if (nIndex < 0 || nIndex >= hIndex->nSize)
	{
		if (fLog)
			ErrorManagerLog("index out of bounds");
		return sgpszNoName;
	}
	pszName = ExcelIndexFindName(hIndex->pStrTbl, nIndex);
	if (!pszName || pszName == sgpszNoName)
	{
		if (fLog)
		{
			ErrorManagerLog("index out of bounds");
			return sgpszNoName;
		}
	}
	return pszName;
}

extern "C" int __stdcall ExcelIndexGetIndexFromStr(EXCELINDEX *hIndex, const char *pszStr, BOOL fLog)
{
	EXCELINDEX *ptIndex;
	EXCELNODE *pNode;
	char szName[32];
	int n;

	ptIndex = hIndex;
	SStrCopy(szName, pszStr, sizeof(szName));
	FogStringLower(szName, sizeof(szName));
	pNode = ptIndex->pStrTbl;
#line 1129
	D2ASSERT(!ptIndex->nSize || pNode);
	while (pNode)
	{
		n = strcmp(szName, pNode->szName);
		if (!n)
			return pNode->nIndex;
		if (n < 0)
			pNode = pNode->ptLess;
		else
			pNode = pNode->ptMore;
	}
	if (fLog && *pszStr && *pszStr != '*')
		ErrorManagerLog("Failed to find string '%s' in index", pszStr);
	return -1;
}

static void __fastcall ExcelIndexAddNode(EXCELNODE **ppNode, EXCELNODE *pNew)
{
	int n;

	if (!*ppNode)
	{
		*ppNode = pNew;
		return;
	}
	n = strcmp(pNew->szName, (*ppNode)->szName);
	if (n < 0)
		ExcelIndexAddNode(&(*ppNode)->ptLess, pNew);
	else if (n > 0)
		ExcelIndexAddNode(&(*ppNode)->ptMore, pNew);
	else
	{
		ErrorManagerLog("Duplicate string index '%s'", pNew->szName);
#line 1175
		D2FREEPOOL(NULL, pNew);
	}
}

extern "C" int __stdcall ExcelIndexAddStr(EXCELINDEX *hIndex, const char *pszStr)
{
	EXCELINDEX *ptIndex;
	EXCELNODE *pNode;

#line 1186
	D2ASSERT(hIndex);
	ptIndex = hIndex;
#line 1190
	D2ASSERT(!ptIndex->pTbl);
#line 1193
	pNode = (EXCELNODE *)D2ALLOCPOOL(NULL, sizeof(EXCELNODE));
	memset(pNode, 0, sizeof(EXCELNODE));
	SStrCopy(pNode->szName, pszStr, sizeof(pNode->szName));
	FogStringLower(pNode->szName, sizeof(pNode->szName));
	pNode->nIndex = ptIndex->nSize;
	ExcelIndexAddNode(&ptIndex->pStrTbl, pNode);
	return ptIndex->nSize++;
}

int __fastcall ExcelIndexGetOrAddStr(EXCELINDEX *hIndex, const char *pszStr)
{
	EXCELINDEX *ptIndex;
	EXCELNODE *pNode;
	int nIndex;

#line 1212
	D2ASSERT(hIndex);
	ptIndex = hIndex;
#line 1216
	D2ASSERT(!ptIndex->pTbl);
	nIndex = ExcelIndexGetIndexFromStr(hIndex, pszStr, FALSE);
	if (nIndex >= 0)
		return nIndex;
#line 1225
	pNode = (EXCELNODE *)D2ALLOCPOOL(NULL, sizeof(EXCELNODE));
	memset(pNode, 0, sizeof(EXCELNODE));
	SStrCopy(pNode->szName, pszStr, sizeof(pNode->szName));
	FogStringLower(pNode->szName, sizeof(pNode->szName));
	pNode->nIndex = ptIndex->nSize;
	ExcelIndexAddNode(&ptIndex->pStrTbl, pNode);
	return ptIndex->nSize++;
}
