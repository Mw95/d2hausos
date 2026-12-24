/* The statement logic of SStrHash, SStrHash64, SStrHashBlock and SStrHashPath follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\3rdParty\\STORM\\SOURCE\\SSTR.CPP"
#include "Storm.h"

typedef double STRPOWERS[200];

static DWORD sgdwStrScan = 0;
static STRPOWERS sgadStrPowers = { 0 };

static const DWORD sgadwStrHashMix[16] =
{
	1215178478, 0xDCAA16B3, 0xE1918EEF, 539865051, 874282439, 473322243, 1089416503, 1711103561,
	0xD6057177, 0x904ECE93, 473432655, 0x98FD323B, 0xE3061AE7, 0xA39B0FA1, 0x9797F25F, 0xE4444563,
};

static const unsigned __int64 sgaqwStrHashMix[16] =
{
	0x486E26EEDCAA16B3, 0xE1918EEF202DAFDB, 0x341C7DC71C365303, 0x40EF2D3765FD5E49,
	0xD6057177904ECE93, 0x1C38024F98FD323B, 0xE3061AE7A39B0FA1, 0x9797F25FE4444563,
	0xCD2EC20C8DC1B898, 0x31759633799A306D, 0x8C2063852E6E9627, 0x79237D9973922C66,
	0x8728628D28628824, 0x8F1F7E9625887795, 0x296E3281389C0D60, 0x6F4893CA61636542,
};

char *__stdcall SStrChr(const char *pszString, char chFind)
{
	const char *pchScan;
	char ch;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEEND;
	pchScan = pszString;
	ch = *pchScan;
	while (ch)
	{
		if (ch == chFind)
			return (char *)pchScan;
		ch = *++pchScan;
	}
	return NULL;
}

char *__stdcall SStrChrR(const char *pszString, char chFind)
{
	const char *pchScan;
	const char *pchFound;
	char ch;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEEND;
	pchScan = pszString;
	pchFound = NULL;
	if (*pchScan)
	{
		ch = *pchScan;
		do
		{
			if (ch == chFind)
				pchFound = pchScan;
			ch = *++pchScan;
		}
		while (ch);
	}
	return (char *)pchFound;
}

char *__stdcall SStrChrAnyDirection(const char *pszString, char chFind, BOOL fReverse)
{
	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEEND;
	if (fReverse)
		return SStrChrR(pszString, chFind);
	return SStrChr(pszString, chFind);
}

int __stdcall SStrCmp(const char *pszString1, const char *pszString2, DWORD dwMaxLength)
{
	VALIDATEBEGIN;
	VALIDATE(pszString1);
	VALIDATE(pszString2);
	VALIDATEENDVAL(pszString1 - pszString2);
	return strncmp(pszString1, pszString2, dwMaxLength);
}

int __stdcall SStrCmpI(const char *pszString1, const char *pszString2, DWORD dwMaxLength)
{
	VALIDATEBEGIN;
	VALIDATE(pszString1);
	VALIDATE(pszString2);
	VALIDATEENDVAL(pszString1 - pszString2);
	return _strnicmp(pszString1, pszString2, dwMaxLength);
}

DWORD __stdcall SStrCopy(char *pszDest, const char *pszSource, DWORD dwMaxLength)
{
	DWORD dwEnd;
	DWORD dwSource;
	int nIndex;
	DWORD dwChars;
	DWORD dwTest;
	DWORD dwMask;
	char ch;
	BOOL fDone;
	BOOL fFull;

	VALIDATEBEGIN;
	VALIDATE(pszDest);
	VALIDATE(pszSource);
	VALIDATEEND;
	if (!dwMaxLength)
		return 0;
	dwSource = (DWORD)pszSource;
	dwEnd = (DWORD)pszDest + dwMaxLength - 1;
	nIndex = (int)((DWORD)pszDest - dwEnd);
	fDone = FALSE;
	while ((dwSource & 3) && nIndex)
	{
		ch = *(const char *)dwSource;
		dwSource++;
		*(char *)(dwEnd + nIndex) = ch;
		if (!ch)
		{
			fDone = TRUE;
			break;
		}
		nIndex++;
	}
	if (!fDone)
	{
		nIndex += 3;
		if (nIndex < 0)
		{
			dwMask = 0xFFFFFFFF;
			dwChars = *(const DWORD *)dwSource;
			dwEnd -= 3;
			dwSource += 4;
			dwMask -= dwChars;
			dwTest = (dwChars + 2130640639) ^ dwMask;
			dwMask |= dwChars;
			dwTest &= 0x81010101;
			fFull = FALSE;
			while (!dwTest)
			{
				*(DWORD *)(dwEnd + nIndex) = dwChars;
				nIndex += 4;
				if (nIndex >= 0)
				{
					fFull = TRUE;
					break;
				}
				dwChars = *(const DWORD *)dwSource;
				dwSource += 4;
				dwMask -= dwChars;
				dwTest = (dwChars + 2130640639) ^ dwMask;
				dwMask |= dwChars;
				dwTest &= 0x81010101;
			}
			if (!fFull)
			{
				while (dwChars & 255)
				{
					if (!((const BYTE *)&dwChars)[1])
					{
						*(WORD *)(dwEnd + nIndex) = (WORD)dwChars;
						nIndex++;
						fDone = TRUE;
						break;
					}
					if (!(dwChars & 16711680))
					{
						*(WORD *)(dwEnd + nIndex) = (WORD)dwChars;
						*(char *)(dwEnd + nIndex + 2) = 0;
						nIndex += 2;
						fDone = TRUE;
						break;
					}
					*(DWORD *)(dwEnd + nIndex) = dwChars;
					if (!(dwChars & 0xFF000000))
					{
						nIndex += 3;
						fDone = TRUE;
						break;
					}
					nIndex += 4;
					sgdwStrScan = dwTest;
					if (nIndex >= 0)
					{
						fFull = TRUE;
						break;
					}
					dwChars = *(const DWORD *)dwSource;
					dwSource += 4;
				}
				if (!fDone && !fFull)
				{
					*(char *)(dwEnd + nIndex) = (char)dwChars;
					fDone = TRUE;
				}
			}
			if (fFull)
				dwEnd += 3;
		}
		if (!fDone)
		{
			nIndex -= 3;
			while (nIndex)
			{
				ch = *(const char *)dwSource;
				dwSource++;
				*(char *)(dwEnd + nIndex) = ch;
				if (!ch)
				{
					fDone = TRUE;
					break;
				}
				nIndex++;
			}
			if (!fDone)
				*(char *)dwEnd = 0;
		}
	}
	return dwEnd + nIndex - (DWORD)pszDest;
}

char *__stdcall SStrDup(const char *pszString)
{
	DWORD dwBytes;
	char *pszCopy;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEEND;
	dwBytes = SStrLen(pszString) + 1;
#line 498
	pszCopy = (char *)SMemAlloc(dwBytes, D2_THIS_FILE, __LINE__, 0);
	SMemCopy(pszCopy, pszString, dwBytes);
	return pszCopy;
}

void __fastcall SStrInit(void)
{
	SStrInitPowers();
}

void __fastcall SStrInitPowers(void)
{
	double *pdValue;
	double *pdRow;
	int nPower;
	int nDigit;
	long double ldScale;

	pdValue = sgadStrPowers;
	for (nPower = -1; nPower > -21; nPower--)
	{
		nDigit = 0;
		ldScale = pow(10.0, (double)nPower);
		pdRow = pdValue;
		for (; nDigit < 10; nDigit++, pdRow++)
			*pdRow = (double)((long double)nDigit * ldScale);
		pdValue = pdRow;
	}
}

void __fastcall SStrDestroy(void)
{
}

DWORD __stdcall SStrLen(const char *pszString)
{
	const char *pchScan;
	DWORD dwChars;
	DWORD dwTest;
	DWORD dwMask;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEEND;
	dwMask = 0xFFFFFFFF;
	pchScan = pszString;
	while ((DWORD)pchScan & 3)
	{
		if (!*pchScan)
			goto done;
		pchScan++;
	}
	for (;;)
	{
		do
		{
			dwChars = *(const DWORD *)pchScan;
			pchScan += 4;
			dwMask -= dwChars;
			dwTest = (dwChars + 2130640639) ^ dwMask;
			dwMask |= dwChars;
			dwTest &= 0x81010101;
		} while (!dwTest);
		if (!(dwChars & 255))
		{
			pchScan -= 4;
			break;
		}
		if (!((const BYTE *)&dwChars)[1])
		{
			pchScan -= 3;
			break;
		}
		if (!(dwChars & 16711680))
		{
			pchScan -= 2;
			break;
		}
		if (!(dwChars & 0xFF000000))
		{
			pchScan--;
			break;
		}
		sgdwStrScan = dwTest;
	}
done:
	return pchScan - pszString;
}

DWORD __stdcall SStrAppend(char *pszDest, const char *pszSource, DWORD dwMaxLength)
{
	DWORD dwMask;
	DWORD dwEnd;
	int nIndex;
	DWORD dwChars;
	DWORD dwTest;
	char ch;
	const char *pchScan;
	BOOL fDone;
	BOOL fFull;

	VALIDATEBEGIN;
	VALIDATE(pszDest);
	VALIDATE(pszSource);
	VALIDATEEND;
	if (!dwMaxLength)
		return 0;
	dwMask = 0xFFFFFFFF;
	pchScan = pszDest;
	dwEnd = (DWORD)pszDest + dwMaxLength - 1;
	if (dwMaxLength != 2147483647)
		*(char *)dwEnd = 0;
	fDone = FALSE;
	while ((DWORD)pchScan & 3)
	{
		if (!*pchScan)
		{
			fDone = TRUE;
			break;
		}
		pchScan++;
	}
	if (!fDone)
	{
		for (;;)
		{
			dwChars = *(const DWORD *)pchScan;
			pchScan += 4;
			dwMask -= dwChars;
			dwTest = (dwChars + 2130640639) ^ dwMask;
			dwMask |= dwChars;
			dwTest &= 0x81010101;
			if (!dwTest)
				continue;
			if (!(dwChars & 255))
			{
				pchScan -= 4;
				break;
			}
			if (!((const BYTE *)&dwChars)[1])
			{
				pchScan -= 3;
				break;
			}
			if (!(dwChars & 16711680))
			{
				pchScan -= 2;
				break;
			}
			if (!(dwChars & 0xFF000000))
			{
				pchScan--;
				break;
			}
			sgdwStrScan = dwTest;
		}
	}
	nIndex = (int)((DWORD)pchScan - dwEnd);
	fDone = FALSE;
	while (((DWORD)pszSource & 3) && nIndex)
	{
		ch = *pszSource;
		pszSource++;
		*(char *)(dwEnd + nIndex) = ch;
		if (!ch)
		{
			fDone = TRUE;
			break;
		}
		nIndex++;
	}
	if (!fDone)
	{
		nIndex += 3;
		if (nIndex < 0)
		{
			dwChars = *(const DWORD *)pszSource;
			dwEnd -= 3;
			pszSource += 4;
			dwMask -= dwChars;
			dwTest = (dwChars + 2130640639) ^ dwMask;
			dwMask |= dwChars;
			dwTest &= 0x81010101;
			fFull = FALSE;
			while (!dwTest)
			{
				*(DWORD *)(dwEnd + nIndex) = dwChars;
				nIndex += 4;
				if (nIndex >= 0)
				{
					fFull = TRUE;
					break;
				}
				dwChars = *(const DWORD *)pszSource;
				pszSource += 4;
				dwMask -= dwChars;
				dwTest = (dwChars + 2130640639) ^ dwMask;
				dwMask |= dwChars;
				dwTest &= 0x81010101;
			}
			if (!fFull)
			{
				while (dwChars & 255)
				{
					if (!((const BYTE *)&dwChars)[1])
					{
						*(WORD *)(dwEnd + nIndex) = (WORD)dwChars;
						nIndex++;
						fDone = TRUE;
						break;
					}
					if (!(dwChars & 16711680))
					{
						*(WORD *)(dwEnd + nIndex) = (WORD)dwChars;
						*(char *)(dwEnd + nIndex + 2) = 0;
						nIndex += 2;
						fDone = TRUE;
						break;
					}
					*(DWORD *)(dwEnd + nIndex) = dwChars;
					if (!(dwChars & 0xFF000000))
					{
						nIndex += 3;
						fDone = TRUE;
						break;
					}
					nIndex += 4;
					sgdwStrScan = dwTest;
					if (nIndex >= 0)
					{
						fFull = TRUE;
						break;
					}
					dwChars = *(const DWORD *)pszSource;
					pszSource += 4;
				}
				if (!fDone && !fFull)
				{
					*(char *)(dwEnd + nIndex) = (char)dwChars;
					fDone = TRUE;
				}
			}
			if (fFull)
				dwEnd += 3;
		}
		if (!fDone)
		{
			nIndex -= 3;
			while (nIndex)
			{
				ch = *pszSource;
				pszSource++;
				*(char *)(dwEnd + nIndex) = ch;
				if (!ch)
				{
					fDone = TRUE;
					break;
				}
				nIndex++;
			}
			if (!fDone)
				*(char *)dwEnd = 0;
		}
	}
	return dwEnd + nIndex - (DWORD)pszDest;
}

static int __fastcall SStrFormatV(char *pszDest, DWORD dwMaxLength, const char *pszFormat, va_list pArgs)
{
	DWORD dwResult;

	if (dwMaxLength)
	{
		if (dwMaxLength != 2147483647)
		{
			dwResult = _vsnprintf(pszDest, dwMaxLength, pszFormat, pArgs);
			if (dwResult >= dwMaxLength)
			{
				dwResult = dwMaxLength - 1;
				pszDest[dwResult] = 0;
			}
			return dwResult;
		}
		return vsprintf(pszDest, pszFormat, pArgs);
	}
	return 0;
}

int __cdecl SStrPrintf(char *pszDest, DWORD dwMaxLength, const char *pszFormat, ...)
{
	va_list pArgs;

	VALIDATEBEGIN;
	VALIDATE(pszDest);
	VALIDATE(pszFormat);
	VALIDATEEND;
	va_start(pArgs, pszFormat);
	return SStrFormatV(pszDest, dwMaxLength, pszFormat, pArgs);
}

int __cdecl SStrVPrintf(char *pszDest, DWORD dwMaxLength, const char *pszFormat, va_list pArgs)
{
	VALIDATEBEGIN;
	VALIDATE(pszDest);
	VALIDATE(pszFormat);
	VALIDATEEND;
	return SStrFormatV(pszDest, dwMaxLength, pszFormat, pArgs);
}

DWORD __stdcall SStrToInt(const char *pszString);

long double __stdcall SStrToDouble(const char *pszString)
{
	BOOL fNegative;
	const char *pszScan;
	const char *pchMark;
	DWORD dwDigits;
	DWORD dwDigit;
	int nPower;
	int nIndex;
	double dValue;
	BOOL fDone;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEENDVAL(0.0);
	pszScan = pszString;
	fNegative = *pszScan == '-';
	if (fNegative)
		pszScan++;
	dwDigits = (DWORD)((signed char)*pszScan - '0');
	dValue = 0.0;
	fDone = FALSE;
	pchMark = pszScan;
	if (dwDigits < 10)
	{
		pszScan++;
		dwDigit = (DWORD)((signed char)*pszScan - '0');
		if (dwDigit < 10)
		{
			do
			{
				dwDigits = dwDigits * 10 + dwDigit;
				pszScan++;
				if (dwDigits >= 429496729)
				{
					dValue = pow(10.0, (double)(int)(pszScan - pchMark)) * dValue + (double)(__int64)dwDigits;
					dwDigits = 0;
					pchMark = pszScan;
				}
				dwDigit = (DWORD)((signed char)*pszScan - '0');
			}
			while (dwDigit < 10);
			if (dValue != 0.0)
			{
				dValue = pow(10.0, (double)(int)(pszScan - pchMark)) * dValue + (double)(__int64)dwDigits;
				fDone = TRUE;
			}
		}
	}
	else
		dwDigits = 0;
	if (!fDone)
		dValue = (double)(__int64)dwDigits;
	if (*pszScan == '.')
	{
		pszScan++;
		dwDigit = (DWORD)((signed char)*pszScan - '0');
		if (dwDigit < 10)
		{
			nIndex = 0;
			nPower = -1;
			do
			{
				pszScan++;
				if (nPower <= -21)
					dValue = pow(10.0, (double)nPower) * (double)(__int64)dwDigit + dValue;
				else
					dValue += sgadStrPowers[nIndex + dwDigit];
				nPower--;
				nIndex += 10;
				dwDigit = (DWORD)((signed char)*pszScan - '0');
			}
			while (dwDigit < 10);
		}
	}
	if (*pszScan == 'e' || *pszScan == 'E')
	{
		pszScan++;
		if (*pszScan == '+')
			pszScan++;
		dValue = pow(10.0, (double)(int)SStrToInt(pszScan)) * dValue;
	}
	if (fNegative)
		dValue = -dValue;
	return dValue;
}

float __stdcall SStrToFloat(const char *pszString)
{
	BOOL fNegative;
	const char *pszScan;
	const char *pchMark;
	DWORD dwDigits;
	DWORD dwDigit;
	int nPower;
	int nIndex;
	double dValue;
	BOOL fDone;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEENDVAL(0.0f);
	pszScan = pszString;
	fNegative = *pszScan == '-';
	if (fNegative)
		pszScan++;
	dwDigits = (DWORD)((signed char)*pszScan - '0');
	dValue = 0.0;
	fDone = FALSE;
	pchMark = pszScan;
	if (dwDigits < 10)
	{
		pszScan++;
		dwDigit = (DWORD)((signed char)*pszScan - '0');
		if (dwDigit < 10)
		{
			do
			{
				dwDigits = dwDigits * 10 + dwDigit;
				pszScan++;
				if (dwDigits >= 429496729)
				{
					dValue = pow(10.0, (double)(int)(pszScan - pchMark)) * dValue + (double)(__int64)dwDigits;
					dwDigits = 0;
					pchMark = pszScan;
				}
				dwDigit = (DWORD)((signed char)*pszScan - '0');
			}
			while (dwDigit < 10);
			if (dValue != 0.0)
			{
				dValue = pow(10.0, (double)(int)(pszScan - pchMark)) * dValue + (double)(__int64)dwDigits;
				fDone = TRUE;
			}
		}
	}
	else
		dwDigits = 0;
	if (!fDone)
		dValue = (double)(__int64)dwDigits;
	if (*pszScan == '.')
	{
		pszScan++;
		dwDigit = (DWORD)((signed char)*pszScan - '0');
		if (dwDigit < 10)
		{
			nIndex = 0;
			nPower = -1;
			do
			{
				pszScan++;
				if (nPower <= -21)
					dValue = pow(10.0, (double)nPower) * (double)(__int64)dwDigit + dValue;
				else
					dValue += sgadStrPowers[nIndex + dwDigit];
				nPower--;
				nIndex += 10;
				dwDigit = (DWORD)((signed char)*pszScan - '0');
			}
			while (dwDigit < 10);
		}
	}
	if (*pszScan == 'e' || *pszScan == 'E')
	{
		pszScan++;
		if (*pszScan == '+')
			pszScan++;
		dValue = pow(10.0, (double)(int)SStrToInt(pszScan)) * dValue;
	}
	if (fNegative)
		dValue = -dValue;
	return dValue;
}

DWORD __stdcall SStrToInt(const char *pszString)
{
	BOOL fNegative;
	const char *pszScan;
	DWORD dwValue;
	DWORD dwDigit;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEEND;
	pszScan = pszString;
	fNegative = (*pszScan == '-');
	if (fNegative)
		pszScan++;
	dwValue = (DWORD)((signed char)*pszScan - '0');
	if (dwValue < 10)
	{
		pszScan++;
		dwDigit = (DWORD)((signed char)*pszScan - '0');
		while (dwDigit < 10)
		{
			dwValue = dwValue * 10 + dwDigit;
			pszScan++;
			dwDigit = (DWORD)((signed char)*pszScan - '0');
		}
	}
	else
		dwValue = 0;
	if (fNegative)
		dwValue = (DWORD)-(int)dwValue;
	return dwValue;
}

__int64 __stdcall SStrToInt64(const char *pszString)
{
	BOOL fNegative;
	const char *pchMark;
	DWORD dwDigits;
	DWORD dwDigit;
	__int64 nValue;
	__int64 nResult;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEEND;
	fNegative = *pszString == '-';
	if (fNegative)
		pszString++;
	dwDigits = (DWORD)((signed char)*pszString - '0');
	nValue = 0;
	pchMark = pszString;
	if (dwDigits < 10)
	{
		dwDigit = (DWORD)((signed char)*++pszString - '0');
		if (dwDigit < 10)
		{
			do
			{
				dwDigits = dwDigits * 10 + dwDigit;
				pszString++;
				if (dwDigits >= 429496729)
				{
					nValue = (__int64)(pow(10.0, (double)(int)(pszString - pchMark)) + 0.5) * nValue
						+ dwDigits;
					dwDigits = 0;
					pchMark = pszString;
				}
				dwDigit = (DWORD)((signed char)*pszString - '0');
			}
			while (dwDigit < 10);
		}
	}
	else
		dwDigits = 0;
	if (nValue)
		nResult = (__int64)(pow(10.0, (double)(int)(pszString - pchMark)) + 0.5) * nValue + dwDigits;
	else
		nResult = dwDigits;
	if (fNegative)
		nResult = -nResult;
	return nResult;
}

DWORD __stdcall SStrToUnsigned(const char *pszString)
{
	DWORD dwValue;
	DWORD dwDigit;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEEND;
	dwValue = (DWORD)((signed char)*pszString - '0');
	if (dwValue < 10)
	{
		pszString++;
		dwDigit = (DWORD)((signed char)*pszString - '0');
		while (dwDigit < 10)
		{
			dwValue = dwValue * 10 + dwDigit;
			pszString++;
			dwDigit = (DWORD)((signed char)*pszString - '0');
		}
		return dwValue;
	}
	return 0;
}

void __stdcall SStrTokenize(const char **ppszString, char *pszBuffer, DWORD dwBufferChars, const char *pszWhitespace, BOOL *pfQuoted)
{
	BOOL fQuotes;
	BOOL fInQuotes;
	BOOL fQuoted;
	const char *pszScan;
	DWORD dwCount;
	char ch;

	VALIDATEBEGIN;
	VALIDATE(ppszString);
	VALIDATE(*ppszString);
	*__pnValid &= ((pszBuffer || !dwBufferChars) ? -1 : 0)
		& (pszWhitespace ? -1 : 0);   /* STAND-IN: validate flag; the two last terms combined at mask level, as SBMP / SGDI */
	VALIDATEENDVOID;
	fQuotes = SStrChr(pszWhitespace, '"') != NULL;
	pszScan = *ppszString;
	fInQuotes = FALSE;
	fQuoted = FALSE;
	if (*pszScan)
	{
		while (1)
		{
			if (!SStrChr(pszWhitespace, *pszScan))
				break;
			if (fQuotes && *pszScan == '"')
			{
				fInQuotes = TRUE;
				pszScan++;
				fQuoted = TRUE;
				break;
			}
			pszScan++;
			if (!*pszScan)
				break;
		}
	}
	dwCount = 0;
	while ((ch = *pszScan) != 0)
		if (fQuotes && ch == '"')
		{
			if (dwCount && !fInQuotes)
				break;
			fQuoted = TRUE;
			fInQuotes = !fInQuotes;
			pszScan++;
			if (!fInQuotes)
				break;
		}
		else if (fInQuotes || !SStrChr(pszWhitespace, ch))
		{
			if (dwCount + 1 < dwBufferChars)
				pszBuffer[dwCount++] = ch;
			pszScan++;
		}
		else
		{
			pszScan++;
			break;
		}
	if (dwCount < dwBufferChars)
		pszBuffer[dwCount] = 0;
	*ppszString = pszScan;
	if (pfQuoted)
		*pfQuoted = fQuoted;
}

DWORD __stdcall SStrHash(const char *pszString, DWORD dwFlags, DWORD dwSeed)
{
	DWORD dwHash;
	DWORD dwMix;
	DWORD dwChar;
	const BYTE *pbScan;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEEND;
	dwHash = dwSeed;
	if (!dwHash)
		dwHash = 2146271213;
	dwMix = 0xEEEEEEEE;
	pbScan = (const BYTE *)pszString;
	if ((BYTE)dwFlags & 1)
	{
		while ((dwChar = *pbScan) != 0)
		{
			pbScan++;
			dwHash += dwMix;
			dwHash ^= sgadwStrHashMix[dwChar >> 4] - sgadwStrHashMix[dwChar & 15];
			dwMix += dwChar + (dwMix << 5) + dwHash + 3;
		}
	}
	else
	{
		while ((dwChar = *pbScan) != 0)
		{
			pbScan++;
			if (dwChar >= 'a' && dwChar <= 'z')
				dwChar -= 32;
			if (dwChar == '/')
				dwChar = '\\';
			dwHash += dwMix;
			dwHash ^= sgadwStrHashMix[dwChar >> 4] - sgadwStrHashMix[dwChar & 15];
			dwMix += dwChar + (dwMix << 5) + dwHash + 3;
		}
	}
	if (!dwHash)
		dwHash = 1;
	return dwHash;
}

unsigned __int64 __stdcall SStrHash64(const char *pszString, DWORD dwFlags, unsigned __int64 qwSeed)
{
	unsigned __int64 qwHash;
	unsigned __int64 qwMix;
	DWORD dwChar;
	const BYTE *pbScan;

	VALIDATEBEGIN;
	VALIDATE(pszString);
	VALIDATEEND;
	if (!qwSeed)
		qwSeed = 0x7FED7FED7FED7FED;
	qwHash = qwSeed;
	qwMix = 0xEEEEEEEEEEEEEEEE;
	pbScan = (const BYTE *)pszString;
	if ((BYTE)dwFlags & 1)
	{
		while ((dwChar = *pbScan) != 0)
		{
			pbScan++;
			qwHash += qwMix;
			qwHash ^= sgaqwStrHashMix[dwChar >> 4] - sgaqwStrHashMix[dwChar & 15];
			qwMix = qwMix * 33 + dwChar + qwHash + 3;
		}
	}
	else
	{
		while ((dwChar = *pbScan) != 0)
		{
			pbScan++;
			if (dwChar >= 'a' && dwChar <= 'z')
				dwChar -= 32;
			if (dwChar == '/')
				dwChar = '\\';
			qwHash += qwMix;
			qwHash ^= sgaqwStrHashMix[dwChar >> 4] - sgaqwStrHashMix[dwChar & 15];
			qwMix = qwMix * 33 + dwChar + qwHash + 3;
		}
	}
	if (!qwHash)
		qwHash = 1;
	return qwHash;
}

#define SSTRMIX(a, b, c) \
	(a -= b, a -= c, a ^= c >> 13, \
	b -= c, b -= a, b ^= a << 8, \
	c -= a, c -= b, c ^= b >> 13, \
	a -= b, a -= c, a ^= c >> 12, \
	b -= c, b -= a, b ^= a << 16, \
	c -= a, c -= b, c ^= b >> 5, \
	a -= b, a -= c, a ^= c >> 3, \
	b -= c, b -= a, b ^= a << 10, \
	c -= a, c -= b, c ^= b >> 15)

DWORD __fastcall SStrHashBlock(const BYTE *pbData, DWORD dwBytes, DWORD dwSeed)
{
	DWORD dwA;
	DWORD dwB;
	DWORD dwC;
	DWORD dwLeft;

	dwLeft = dwBytes;
	dwA = dwB = 0x9E3779B9;
	dwC = dwSeed;
	while (dwLeft >= 12)
	{
		dwA += pbData[0] + ((DWORD)pbData[1] << 8) + ((DWORD)pbData[2] << 16) + ((DWORD)pbData[3] << 24);
		dwB += pbData[4] + ((DWORD)pbData[5] << 8) + ((DWORD)pbData[6] << 16) + ((DWORD)pbData[7] << 24);
		dwC += pbData[8] + ((DWORD)pbData[9] << 8) + ((DWORD)pbData[10] << 16) + ((DWORD)pbData[11] << 24);
		SSTRMIX(dwA, dwB, dwC);
		pbData += 12;
		dwLeft -= 12;
	}
	dwC += dwBytes;
	switch (dwLeft)
	{
		case 11: dwC += (DWORD)pbData[10] << 24;
		case 10: dwC += (DWORD)pbData[9] << 16;
		case 9: dwC += (DWORD)pbData[8] << 8;
		case 8: dwB += (DWORD)pbData[7] << 24;
		case 7: dwB += (DWORD)pbData[6] << 16;
		case 6: dwB += (DWORD)pbData[5] << 8;
		case 5: dwB += pbData[4];
		case 4: dwA += (DWORD)pbData[3] << 24;
		case 3: dwA += (DWORD)pbData[2] << 16;
		case 2: dwA += (DWORD)pbData[1] << 8;
		case 1: dwA += pbData[0];
	}
	SSTRMIX(dwA, dwB, dwC);
	return dwC;
}

DWORD __stdcall SStrHashPath(const char *pszString)
{
	const BYTE *pbScan;
	DWORD dwChar;
	DWORD dwLength;
	BYTE *pbOut;
	BYTE abName[1024];

	pbScan = (const BYTE *)pszString;
	pbOut = abName;
	for (dwLength = 0; (dwChar = *pbScan++) != 0 && dwLength < 1023; dwLength++)
	{
		if (dwChar >= 'a' && dwChar <= 'z')
			dwChar -= 32;
		else if (dwChar == '/')
			dwChar = '\\';
		*pbOut++ = (BYTE)dwChar;
	}
	*pbOut = 0;
	return SStrHashBlock(abName, dwLength, 0);
}

void __stdcall SStrUpper(char *pszString)
{
	_strupr(pszString);
}

void __stdcall SStrLower(char *pszString)
{
	_strlwr(pszString);
}
