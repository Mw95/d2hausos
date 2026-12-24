/* The statement logic of Unicode::strncmp follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Lang\\Unicode\\STRSUP.CPP"
#include "D2Lang.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Macros.h"
#include "Storm.h"
#include "Fog.h"
#include <stdarg.h>

int __fastcall Unicode::strcmp(const Unicode *pszStr1, const Unicode *pszStr2)
{
	unsigned short wFirst;
	unsigned short wSecond;

	while (pszStr1->wUnit && pszStr2->wUnit && pszStr1->wUnit == pszStr2->wUnit)
	{
		pszStr1++;
		pszStr2++;
	}
	wFirst = pszStr1->wUnit;
	wSecond = pszStr2->wUnit;
	if (wSecond > wFirst)
		return -1;
	return wSecond < wFirst;
}
int __fastcall Unicode::strncmp(const Unicode *pszStr1, const Unicode *pszStr2, unsigned int nCount)
{
	unsigned short wFirst;
	unsigned short wSecond;

	while (pszStr1->wUnit && pszStr2->wUnit && nCount--)
	{
		wFirst = (pszStr1++)->wUnit;
		wSecond = (pszStr2++)->wUnit;
		if (wFirst != wSecond)
			return wFirst < wSecond ? -1 : 1;
	}
	return 0;
}
int __fastcall Unicode::stricmp(const Unicode *pszStr1, const Unicode *pszStr2)
{
	unsigned short wUp1;
	unsigned short wUp2;

	while (pszStr1->wUnit && pszStr2->wUnit)
	{
		wUp1 = UNICODE_TOUPPER(pszStr1->wUnit);
		wUp2 = UNICODE_TOUPPER(pszStr2->wUnit);
		if (wUp1 != wUp2)
			return wUp1 < wUp2 ? -1 : 1;
		pszStr1++;
		pszStr2++;
	}
	if (pszStr1->wUnit)
		return 1;
	return pszStr2->wUnit ? -1 : 0;
}
int __fastcall Unicode::strnicmp(const Unicode *pszStr1, const Unicode *pszStr2, unsigned int nCount)
{
	Unicode tUp1;
	Unicode tUp2;

	tUp1 = pszStr1->toUpper();
	tUp2 = pszStr2->toUpper();
	while (pszStr1->wUnit)
	{
		if (!pszStr2->wUnit || !nCount--)
			break;
		if (tUp1.wUnit != tUp2.wUnit)
			break;
		tUp1 = (pszStr1++)->toUpper();
		tUp2 = (pszStr2++)->toUpper();
	}
	if (tUp1.wUnit < tUp2.wUnit)
		return -1;
	return tUp2.wUnit < tUp1.wUnit;
}
Unicode * __fastcall Unicode::strchr(const Unicode *pszStr, Unicode tChar)
{
	while (pszStr->wUnit && pszStr->wUnit != tChar)
		pszStr++;
	if (!pszStr->wUnit)
		return NULL;
	return (Unicode *)pszStr;
}
Unicode * __fastcall Unicode::strcat(Unicode *pszDst, const Unicode *pszSrc)
{
	Unicode *pszCur = pszDst;

	while (pszCur->wUnit)
		pszCur++;
	do
	{
		*pszCur = *pszSrc;
		pszCur++;
	} while ((pszSrc++)->wUnit);
	return pszDst;
}
Unicode * __fastcall Unicode::strncat(Unicode *pszDst, const Unicode *pszSrc, int nCount)
{
	Unicode *pszCur = pszDst;
	unsigned short wUnit;

	while (pszCur->wUnit)
		pszCur++;
	while (nCount-- && (wUnit = pszSrc->wUnit) != 0)
	{
		pszCur->wUnit = wUnit;
		pszCur++;
		pszSrc++;
	}
	pszCur->wUnit = 0;
	return pszDst;
}
Unicode * __fastcall Unicode::strncpy(Unicode *pszDst, const Unicode *pszSrc, int nCount)
{
	Unicode *pszCur = pszDst;
	unsigned short wUnit;

	while (nCount-- && (wUnit = pszSrc->wUnit) != 0)
	{
		pszCur->wUnit = wUnit;
		pszCur++;
		pszSrc++;
	}
	while (nCount != -1)
	{
		pszCur->wUnit = 0;
		pszCur++;
		nCount--;
	}
	return pszDst;
}
Unicode * __fastcall Unicode::strcpy(Unicode *pszDst, const Unicode *pszSrc)
{
	Unicode *pszCur = pszDst;

	do
	{
		*pszCur = *pszSrc;
		pszCur++;
	} while ((pszSrc++)->wUnit);
	return pszDst;
}
int __fastcall Unicode::strlen(const Unicode *pszStr)
{
	int nLength = 0;

	if (!pszStr)
		return 0;
	while (pszStr->wUnit)
	{
		pszStr++;
		nLength++;
	}
	return nLength;
}
Unicode * __fastcall Unicode::strstri(const Unicode *pszStr, const Unicode *pszSub)
{
	Unicode tCur;
	int nMatched;

	if (!pszStr || !pszSub)
		return NULL;
	tCur = *pszStr;
	for (;;)
	{
		while (!Unicode::compare(tCur, *pszSub))
		{
			tCur = *(++pszStr);
			if (!tCur.wUnit)
				return NULL;
		}
		nMatched = 0;
		while (Unicode::compare(*pszStr, *pszSub) && pszStr->wUnit && pszSub->wUnit)
		{
			pszStr++;
			pszSub++;
			nMatched++;
		}
		if (!pszSub->wUnit)
			return (Unicode *)(pszStr - nMatched);
		if (!pszStr->wUnit)
			return NULL;
		pszStr = pszStr - nMatched + 1;
		pszSub -= nMatched;
	}
}
Unicode * __fastcall Unicode::strstr(const Unicode *pszStr, const Unicode *pszSub)
{
	int nMatched;

	if (!pszStr || !pszSub)
		return NULL;
	while (1)
	{
		while (*pszStr != *pszSub && *pszStr)
			pszStr++;
		if (!pszStr->wUnit)
			return NULL;
		nMatched = 0;
		while (*pszStr == *pszSub && *pszStr && *pszSub)
		{
			pszStr++;
			pszSub++;
			nMatched++;
		}
		if (!pszSub->wUnit)
			return (Unicode *)(pszStr - nMatched);
		if (!pszStr->wUnit)
			return NULL;
		pszStr = pszStr - nMatched + 1;
		pszSub -= nMatched;
	}
}
void __cdecl Unicode::sprintf(int nMax, Unicode *pszDst, const Unicode *pszFormat, ...)
{
	va_list pArgs;
	DWORD dwArg;
	WORD wPercent[4];
	char szNumber[16];
	const Unicode *puCurrent;
	const Unicode *puFound;
	const Unicode *pszArg;
	Unicode tSpec;
	int nLen;
	int nArgLen;

	if (!pszFormat)
		return;
	dwArg = *(DWORD *)(&pszFormat + 1);
	nLen = 0;
	pszDst->wUnit = 0;
	puCurrent = NULL;
	if (!*pszFormat)
		return;
	wPercent[0] = '%';
	wPercent[1] = 0;
	va_start(pArgs, pszFormat);
	do
	{
		tSpec = 0;
		puFound = strstr(pszFormat, (Unicode *)wPercent);
		if (puFound)
		{
			puCurrent = puFound;
			tSpec = puCurrent[1];
		}
		while (pszFormat != puCurrent && *pszFormat)
		{
			if (nLen >= nMax)
			{
				pszDst[-1].wUnit = 0;
				return;
			}
			*pszDst++ = *pszFormat++;
			nLen++;
		}
		if (nLen >= nMax)
		{
			pszDst[-1].wUnit = 0;
			return;
		}
		if (!pszFormat->wUnit)
		{
			pszDst->wUnit = 0;
			return;
		}
#line 269
		D2ASSERT(puCurrent);
		switch (tSpec)
		{
		case 'd':
		case 'u':
		{
			Unicode wNumber[15];
			if (tSpec == 'd')
				_itoa((int)dwArg, szNumber, 10);
			else
				_ultoa(dwArg, szNumber, 10);
			toUnicode(wNumber, szNumber, 15);
			nArgLen = strlen(wNumber);
			if (nArgLen + nLen + 1 >= nMax)
				return;
			strcpy(pszDst, wNumber);
			nLen += nArgLen;
			pszDst += nArgLen;
		}
			break;
		case 's':
			pszArg = (const Unicode *)dwArg;
			nArgLen = strlen(pszArg);
			if (nArgLen && nArgLen + nLen + 1 < nMax)
			{
				strcpy(pszDst, pszArg);
				pszDst += nArgLen;
				nLen += nArgLen;
				break;
			}
			strncat(pszDst, pszArg, nMax - nLen - 1);
			return;
		case '%':
			if (nLen + 1 >= nMax)
				return;
			strcpy(pszDst, (Unicode *)wPercent);
			pszDst++;
			nLen++;
			break;
		case 0:
			strcpy(pszDst, (Unicode *)wPercent);
			return;
		default:
#line 340
			ErrorManagerHalt("Unknown format specifier in Unicode::sprintf", D2_THIS_FILE, __LINE__);
			exit(-1);
		}
		pszFormat += 2;
		pArgs += sizeof(DWORD);
		dwArg = *(DWORD *)pArgs;
	} while (*pszFormat);
}
