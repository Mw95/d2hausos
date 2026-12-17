#define D2_THIS_FILE "C:\\D2\\Source\\Fog\\Src\\Excel\\Excel.cpp"
#include "../FogLocal.h"
#include "../FogLocalAsync.h"
#include "../FogLocalSafesock.h"
#include "D2Macros.h"
  typedef int ExcelPadA01; typedef int ExcelPadA02; typedef int ExcelPadA03; typedef int ExcelPadA04; typedef int ExcelPadA05; typedef int ExcelPadA06; typedef int ExcelPadA07; typedef int ExcelPadA08; typedef int ExcelPadA09; typedef int ExcelPadA10; typedef int ExcelPadA11; typedef int ExcelPadA12; typedef int ExcelPadA13; typedef int ExcelPadA14; typedef int ExcelPadA15; typedef int ExcelPadA16; typedef int ExcelPadA17; typedef int ExcelPadA18; typedef int ExcelPadA19; typedef int ExcelPadA20; typedef int ExcelPadA21; typedef int ExcelPadA22; typedef int ExcelPadA23; typedef int ExcelPadA24; typedef int ExcelPadA25; typedef int ExcelPadA26; typedef int ExcelPadA27;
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

struct EXCELFIELD
{
	char *pszName;
	DWORD nType;
	DWORD nSize;
	DWORD nOffset;
	void *pReserved;
};

struct EXCELNAME
{
	EXCELNAME *pNext;
	DWORD dwHash;
	EXCELFIELD *ptData;
};

extern "C" DWORD __stdcall StormOrdinal494(DWORD, DWORD);
#define StormSMemZero(pDest, dwBytes) StormOrdinal494((DWORD)(pDest), (DWORD)(dwBytes))
extern "C" DWORD __stdcall StormOrdinal502(DWORD, DWORD, DWORD);
#define StormSStrHash(pszString, dwFlags, dwSeed) \
	StormOrdinal502((DWORD)(pszString), (DWORD)(dwFlags), (DWORD)(dwSeed))
extern "C" DWORD __stdcall StormOrdinal509(DWORD, DWORD, DWORD);
#define StormSStrCmpI(pszString1, pszString2, dwMaxChars) \
	((int)StormOrdinal509((DWORD)(pszString1), (DWORD)(pszString2), (DWORD)(dwMaxChars)))
static inline DWORD ExcelHashBucket(DWORD dwHash)
{
	return (((((dwHash & 16711680) ^ (dwHash >> 8)) >> 8) ^ (dwHash & 65280)) >> 8) ^ (dwHash & 255);
}
extern "C" DWORD __stdcall StormOrdinal508(DWORD, DWORD, DWORD);
#define StormSStrCmp(pszString1, pszString2, dwMaxChars) \
	((int)StormOrdinal508((DWORD)(pszString1), (DWORD)(pszString2), (DWORD)(dwMaxChars)))

void __stdcall ExcelClose(EXCELFILE *file);

EXCELFILE *__stdcall ExcelOpen(char *pData, int nSize)
{
	EXCELFILE *file;
	char *data;
	char *end;
	char *row;
	char ch;

	data = pData;
	end = pData + nSize;
#line 71
	file = (EXCELFILE *)D2ALLOCPOOL(NULL, sizeof(EXCELFILE));
#line 73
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
#line 86
			D2ASSERT(*data == SYM_EOL);
#line 88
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
#line 97
	D2ASSERT(file->nCellCount <= EXCELMAXCELLS);
#line 99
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
#line 111
				D2ASSERT(*data == SYM_EOL);
#line 113
				data++;
				file->nRowCount++;
				break;
			}
		}
		if (!StormSStrCmp(row, "Expansion", 10))
		{
			file->nRowCount--;
			StormSMemCopy(row, data, end - data);
			end -= data - row;
			data = row;
		}
	}
	return file;
}

void __stdcall ExcelClose(EXCELFILE *file)
{
#line 148
	D2FREE2(file->pData);
#line 149
	D2FREEPOOL(NULL, file);
#line 151
}

DWORD __stdcall ExcelGetRowCount(EXCELFILE *file)
{
	return file->nRowCount;
}

  typedef int ExcelPadB01; typedef int ExcelPadB02; typedef int ExcelPadB03; typedef int ExcelPadB04; typedef int ExcelPadB05; typedef int ExcelPadB06; typedef int ExcelPadB07; typedef int ExcelPadB08; typedef int ExcelPadB09; typedef int ExcelPadB10; typedef int ExcelPadB11; typedef int ExcelPadB12; typedef int ExcelPadB13; typedef int ExcelPadB14; typedef int ExcelPadB15; typedef int ExcelPadB16; typedef int ExcelPadB17; typedef int ExcelPadB18; typedef int ExcelPadB19; typedef int ExcelPadB20; typedef int ExcelPadB21; typedef int ExcelPadB22; typedef int ExcelPadB23; typedef int ExcelPadB24; typedef int ExcelPadB25; typedef int ExcelPadB26; typedef int ExcelPadB27; typedef int ExcelPadB28; typedef int ExcelPadB29; typedef int ExcelPadB30; typedef int ExcelPadB31; typedef int ExcelPadB32; typedef int ExcelPadB33; typedef int ExcelPadB34; typedef int ExcelPadB35; typedef int ExcelPadB36; typedef int ExcelPadB37; typedef int ExcelPadB38; typedef int ExcelPadB39; typedef int ExcelPadB40; typedef int ExcelPadB41; typedef int ExcelPadB42; typedef int ExcelPadB43; typedef int ExcelPadB44; typedef int ExcelPadB45; typedef int ExcelPadB46; typedef int ExcelPadB47; typedef int ExcelPadB48; typedef int ExcelPadB49; typedef int ExcelPadB50; typedef int ExcelPadB51;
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
#line 190
				D2ASSERT(ptData->nType == EXCEL_TYPE_BYTE_OR);
#line 192
			}
		}
	}
	StormSMemZero(aptBuckets, sizeof(aptBuckets));
	for (ptData = ptFields; ptData->nType; ptData++)
	{
#line 198
		D2ASSERT(nameCount < EXCELMAXCELLS);
#line 200
		ptName = &atNames[nameCount++];
		pszName = ptData->pszName;
		dwHash = StormSStrHash(pszName, 0, 0);
		ptName->dwHash = dwHash;
		ptName->ptData = ptData;
		dwBucket = ExcelHashBucket(dwHash);
		ptName->pNext = aptBuckets[dwBucket];
		aptBuckets[dwBucket] = ptName;
	}
	data = file->pData;
	for (i = 0; i < file->nCellCount; i++)
	{
		dwHash = StormSStrHash(data, 0, 0);
		for (ptName = aptBuckets[ExcelHashBucket(dwHash)]; ptName; ptName = ptName->pNext)
		{
			if (ptName->dwHash == dwHash && !StormSStrCmpI(data, ptName->ptData->pszName, 2147483647))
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
	for (i = 0; i < nameCount; i++)
	{
		if (atNames[i].dwHash)
			pwColumns[nColumns++] = (WORD)(atNames[i].ptData - ptFields);
	}
	return nColumns;
}

void __stdcall ExcelReadRecords(EXCELFILE *file, EXCELFIELD *ptFields, BYTE *pMem, DWORD nMemHgt, DWORD nMemSpan)
{
	WORD awColumns[EXCELMAXCELLS];
	EXCELFIELD *ptData;
	char *data;
	char *cell;
	BYTE *dst;
	BYTE *end;
	char acCode[4];
	int nColumns;
	int row;
	int col;
	int n;
	int i;

#line 272
	D2ASSERT(nMemHgt > 0);
#line 273
	D2ASSERT(nMemSpan > 0);
#line 275
	nColumns = ExcelMapColumns(awColumns, file, ptFields);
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
				*(DWORD *)acCode = 0;
				for (i = 0; *data && i < 4; i++, data++)
					acCode[i] = *data;
				while (*data)
					data++;
				data++;
				dst[0] = acCode[0] ? acCode[0] : ' ';
				dst[1] = acCode[1] ? acCode[1] : ' ';
				dst[2] = acCode[2] ? acCode[2] : ' ';
				dst[3] = acCode[3] ? acCode[3] : ' ';
				break;
			case 2:
			case 3:
			case 4:
			case 5:
			case 6:
			case 8:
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
				case 8:
					*(int *)dst = n;
					break;
				case 3:
					*(WORD *)dst = (WORD)n;
					break;
				case 4:
				case 6:
					*dst = (BYTE)n;
					break;
				case 5:
					if (cell + 1 != data)
						*dst = (BYTE)n;
					break;
				}
				break;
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
			case 2:
				*(DWORD *)dst = 0;
				break;
			case 8:
				*(DWORD *)dst = 0;
				break;
			case 9:
				*(DWORD *)dst = 0;
				break;
			case 3:
				*(WORD *)dst = 0;
				break;
			case 1:
				*dst = 0;
				break;
			case 4:
			case 5:
			case 6:
				*dst = 0;
				break;
			case 7:
				*dst = 0;
				break;
			default:
				__assume(0);
			}
		}
#line 529
		D2ASSERT(*data == SYM_EOL);
#line 531
		data++;
		pMem += nMemSpan;
	}
}

extern "C" void *__stdcall ExcelIndexCreate(void)
{
	return NULL;
}

extern "C" int __stdcall ExcelIndexGetIndexFromCode(void *pIndex, DWORD dwCode, int nUnused)
{
	return -1;
}

extern "C" int __stdcall ExcelIndexGetCodeFromIndex(void *pIndex, int nIndex, int nUnused)
{
	return -1;
}

extern "C" int __stdcall ExcelIndexGetIndexFromStr(void *pIndex, const char *pszStr, int nUnused)
{
	return -1;
}

extern "C" BOOL __stdcall ExcelIndexAddCode(void *pIndex, DWORD dwCode)
{
	return FALSE;
}

extern "C" int __stdcall ExcelIndexAddStr(void *pIndex, const char *pszStr)
{
	return -1;
}

extern "C" void __stdcall ExcelIndexFree(void *pIndex)
{
}
