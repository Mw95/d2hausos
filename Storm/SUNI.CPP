/* The statement logic of SUniToCodePage follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "Storm.h"

#define UNI_NOLIMIT		2147483647
#define UNI_REPLACEMENT		0xFFFD

static const DWORD sgadwUniUtf8Offsets[6] = { 0x00000000, 0x00003080, 0x000E2080, 0x03C82080, 0xFA082080, 0x82082080 };

static const BYTE sgabUniUtf8Trail[256] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
	2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5,
};

static const DWORD sgadwUniUtf8Mark[7] = { 0x00, 0x00, 0xC0, 0xE0, 0xF0, 0xF8, 0xFC };

static const WCHAR sgawUniWindows1252[256] =
{
	0x0000, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F,
	0x0010, 0x0011, 0x0012, 0x0013, 0x0014, 0x0015, 0x0016, 0x0017, 0x0018, 0x0019, 0x001A, 0x001B, 0x001C, 0x001D, 0x001E, 0x001F,
	0x0020, 0x0021, 0x0022, 0x0023, 0x0024, 0x0025, 0x0026, 0x0027, 0x0028, 0x0029, 0x002A, 0x002B, 0x002C, 0x002D, 0x002E, 0x002F,
	0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038, 0x0039, 0x003A, 0x003B, 0x003C, 0x003D, 0x003E, 0x003F,
	0x0040, 0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047, 0x0048, 0x0049, 0x004A, 0x004B, 0x004C, 0x004D, 0x004E, 0x004F,
	0x0050, 0x0051, 0x0052, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057, 0x0058, 0x0059, 0x005A, 0x005B, 0x005C, 0x005D, 0x005E, 0x005F,
	0x0060, 0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067, 0x0068, 0x0069, 0x006A, 0x006B, 0x006C, 0x006D, 0x006E, 0x006F,
	0x0070, 0x0071, 0x0072, 0x0073, 0x0074, 0x0075, 0x0076, 0x0077, 0x0078, 0x0079, 0x007A, 0x007B, 0x007C, 0x007D, 0x007E, 0x007F,
	0x20AC, 0xFFFF, 0x201A, 0x0192, 0x201E, 0x2026, 0x2020, 0x2021, 0x02C6, 0x2030, 0x0160, 0x2039, 0x0152, 0xFFFF, 0x017D, 0xFFFF,
	0xFFFF, 0x2018, 0x2019, 0x201C, 0x201D, 0x2022, 0x2013, 0x2014, 0x02DC, 0x2122, 0x0161, 0x203A, 0x0153, 0xFFFF, 0x017E, 0x0178,
	0x00A0, 0x00A1, 0x00A2, 0x00A3, 0x00A4, 0x00A5, 0x00A6, 0x00A7, 0x00A8, 0x00A9, 0x00AA, 0x00AB, 0x00AC, 0x00AD, 0x00AE, 0x00AF,
	0x00B0, 0x00B1, 0x00B2, 0x00B3, 0x00B4, 0x00B5, 0x00B6, 0x00B7, 0x00B8, 0x00B9, 0x00BA, 0x00BB, 0x00BC, 0x00BD, 0x00BE, 0x00BF,
	0x00C0, 0x00C1, 0x00C2, 0x00C3, 0x00C4, 0x00C5, 0x00C6, 0x00C7, 0x00C8, 0x00C9, 0x00CA, 0x00CB, 0x00CC, 0x00CD, 0x00CE, 0x00CF,
	0x00D0, 0x00D1, 0x00D2, 0x00D3, 0x00D4, 0x00D5, 0x00D6, 0x00D7, 0x00D8, 0x00D9, 0x00DA, 0x00DB, 0x00DC, 0x00DD, 0x00DE, 0x00DF,
	0x00E0, 0x00E1, 0x00E2, 0x00E3, 0x00E4, 0x00E5, 0x00E6, 0x00E7, 0x00E8, 0x00E9, 0x00EA, 0x00EB, 0x00EC, 0x00ED, 0x00EE, 0x00EF,
	0x00F0, 0x00F1, 0x00F2, 0x00F3, 0x00F4, 0x00F5, 0x00F6, 0x00F7, 0x00F8, 0x00F9, 0x00FA, 0x00FB, 0x00FC, 0x00FD, 0x00FE, 0x00FF,
};

static const WCHAR sgawUniMacRoman[256] =
{
	0x0000, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F,
	0x0010, 0x0011, 0x0012, 0x0013, 0x0014, 0x0015, 0x0016, 0x0017, 0x0018, 0x0019, 0x001A, 0x001B, 0x001C, 0x001D, 0x001E, 0x001F,
	0x0020, 0x0021, 0x0022, 0x0023, 0x0024, 0x0025, 0x0026, 0x0027, 0x0028, 0x0029, 0x002A, 0x002B, 0x002C, 0x002D, 0x002E, 0x002F,
	0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038, 0x0039, 0x003A, 0x003B, 0x003C, 0x003D, 0x003E, 0x003F,
	0x0040, 0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047, 0x0048, 0x0049, 0x004A, 0x004B, 0x004C, 0x004D, 0x004E, 0x004F,
	0x0050, 0x0051, 0x0052, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057, 0x0058, 0x0059, 0x005A, 0x005B, 0x005C, 0x005D, 0x005E, 0x005F,
	0x0060, 0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067, 0x0068, 0x0069, 0x006A, 0x006B, 0x006C, 0x006D, 0x006E, 0x006F,
	0x0070, 0x0071, 0x0072, 0x0073, 0x0074, 0x0075, 0x0076, 0x0077, 0x0078, 0x0079, 0x007A, 0x007B, 0x007C, 0x007D, 0x007E, 0x007F,
	0x00C4, 0x00C5, 0x00C7, 0x00C9, 0x00D1, 0x00D6, 0x00DC, 0x00E1, 0x00E0, 0x00E2, 0x00E4, 0x00E3, 0x00E5, 0x00E7, 0x00E9, 0x00E8,
	0x00EA, 0x00EB, 0x00ED, 0x00EC, 0x00EE, 0x00EF, 0x00F1, 0x00F3, 0x00F2, 0x00F4, 0x00F6, 0x00F5, 0x00FA, 0x00F9, 0x00FB, 0x00FC,
	0x2020, 0x00B0, 0x00A2, 0x00A3, 0x00A7, 0x2022, 0x00B6, 0x00DF, 0x00AE, 0x00A9, 0x2122, 0x00B4, 0x00A8, 0x2260, 0x00C6, 0x00D8,
	0x221E, 0x00B1, 0x2264, 0x2265, 0x00A5, 0x00B5, 0x2202, 0x2211, 0x220F, 0x03C0, 0x222B, 0x00AA, 0x00BA, 0x2126, 0x00E6, 0x00F8,
	0x00BF, 0x00A1, 0x00AC, 0x221A, 0x0192, 0x2248, 0x2206, 0x00AB, 0x00BB, 0x2026, 0x00A0, 0x00C0, 0x00C3, 0x00D5, 0x0152, 0x0153,
	0x2013, 0x2014, 0x201C, 0x201D, 0x2018, 0x2019, 0x00F7, 0x25CA, 0x00FF, 0x0178, 0x2044, 0x00A4, 0x2039, 0x203A, 0xFB01, 0xFB02,
	0x2021, 0x00B7, 0x201A, 0x201E, 0x2030, 0x00C2, 0x00CA, 0x00C1, 0x00CB, 0x00C8, 0x00CD, 0x00CE, 0x00CF, 0x00CC, 0x00D3, 0x00D4,
	0xFFFF, 0x00D2, 0x00DA, 0x00DB, 0x00D9, 0x0131, 0x02C6, 0x02DC, 0x00AF, 0x02D8, 0x02D9, 0x02DA, 0x00B8, 0x02DD, 0x02DB, 0x02C7,
};

static const WCHAR sgawUniOem437[256] =
{
	0x0000, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F,
	0x0010, 0x0011, 0x0012, 0x0013, 0x0014, 0x0015, 0x0016, 0x0017, 0x0018, 0x0019, 0x001A, 0x001B, 0x001C, 0x001D, 0x001E, 0x001F,
	0x0020, 0x0021, 0x0022, 0x0023, 0x0024, 0x0025, 0x0026, 0x0027, 0x0028, 0x0029, 0x002A, 0x002B, 0x002C, 0x002D, 0x002E, 0x002F,
	0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038, 0x0039, 0x003A, 0x003B, 0x003C, 0x003D, 0x003E, 0x003F,
	0x0040, 0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047, 0x0048, 0x0049, 0x004A, 0x004B, 0x004C, 0x004D, 0x004E, 0x004F,
	0x0050, 0x0051, 0x0052, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057, 0x0058, 0x0059, 0x005A, 0x005B, 0x005C, 0x005D, 0x005E, 0x005F,
	0x0060, 0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067, 0x0068, 0x0069, 0x006A, 0x006B, 0x006C, 0x006D, 0x006E, 0x006F,
	0x0070, 0x0071, 0x0072, 0x0073, 0x0074, 0x0075, 0x0076, 0x0077, 0x0078, 0x0079, 0x007A, 0x007B, 0x007C, 0x007D, 0x007E, 0x007F,
	0x00C7, 0x00FC, 0x00E9, 0x00E2, 0x00E4, 0x00E0, 0x00E5, 0x00E7, 0x00EA, 0x00EB, 0x00E8, 0x00EF, 0x00EE, 0x00EC, 0x00C4, 0x00C5,
	0x00C9, 0x00E6, 0x00C6, 0x00F4, 0x00F6, 0x00F2, 0x00FB, 0x00F9, 0x00FF, 0x00D6, 0x00DC, 0x00A2, 0x00A3, 0x00A5, 0x20A7, 0x0192,
	0x00E1, 0x00ED, 0x00F3, 0x00FA, 0x00F1, 0x00D1, 0x00AA, 0x00BA, 0x00BF, 0x2310, 0x00AC, 0x00BD, 0x00BC, 0x00A1, 0x00AB, 0x00BB,
	0x2591, 0x2592, 0x2593, 0x2502, 0x2524, 0x2561, 0x2562, 0x2556, 0x2555, 0x2563, 0x2551, 0x2557, 0x255D, 0x255C, 0x255B, 0x2510,
	0x2514, 0x2534, 0x252C, 0x251C, 0x2500, 0x253C, 0x255E, 0x255F, 0x255A, 0x2554, 0x2569, 0x2566, 0x2560, 0x2550, 0x256C, 0x2567,
	0x2568, 0x2564, 0x2565, 0x2559, 0x2558, 0x2552, 0x2553, 0x256B, 0x256A, 0x2518, 0x250C, 0x2588, 0x2584, 0x258C, 0x2590, 0x2580,
	0x03B1, 0x00DF, 0x0393, 0x03C0, 0x03A3, 0x03C3, 0x00B5, 0x03C4, 0x03A6, 0x0398, 0x03A9, 0x03B4, 0x221E, 0x03C6, 0x03B5, 0x2229,
	0x2261, 0x00B1, 0x2265, 0x2264, 0x2320, 0x2321, 0x00F7, 0x2248, 0x00B0, 0x2219, 0x00B7, 0x221A, 0x207F, 0x00B2, 0x25A0, 0x00A0,
};

static int __fastcall SUniUtf8Seek(const char *pszString, int nPos, int nStep);
static int __fastcall SUniToCodePage(const WCHAR *pwTable, char *pszDest, const WCHAR *pwszSource, DWORD dwMaxLength);
static int __fastcall SUniFromCodePage(const WCHAR *pwTable, WCHAR *pwszDest, const char *pszSource, DWORD dwMaxLength);

int __stdcall SUniUtf16ToUtf8Length(const WCHAR *pwszSource, DWORD dwMaxLength, DWORD *pdwRead)
{
	const WCHAR *pwStart;
	const WCHAR *pwEnd;
	DWORD dwChar;
	DWORD dwLow;
	int nBytes;

	if (!dwMaxLength || !pwszSource)
	{
		if (pdwRead)
			*pdwRead = 0;
		return -1;
	}
	pwStart = pwszSource;
	pwEnd = dwMaxLength == UNI_NOLIMIT ? (const WCHAR *)0xFFFFFFFF : pwszSource + dwMaxLength;
	nBytes = 0;
	for (;;)
	{
		if (pwszSource >= pwEnd)
		{
			nBytes = -1;
			break;
		}
		dwChar = *pwszSource++;
		if (dwChar >= 0xD800 && dwChar <= 0xDBFF)
		{
			if (pwszSource >= pwEnd)
			{
				nBytes = -1;
				break;
			}
			dwLow = *pwszSource;
			if (dwLow >= 0xDC00 && dwLow <= 0xDFFF)
			{
				dwChar = ((dwChar - 0xD800) << 10) + (dwLow - 0xDC00) + 0x10000;
				pwszSource++;
			}
		}
		if (dwChar < 0x80)
		{
			nBytes++;
			if (!dwChar)
				break;
		}
		else if (dwChar < 0x800)
			nBytes += 2;
		else if (dwChar < 0x10000)
			nBytes += 3;
		else if (dwChar < 0x200000)
			nBytes += 4;
		else if (dwChar < 0x4000000)
			nBytes += 5;
		else if (dwChar <= 0x7FFFFFFF)
			nBytes += 6;
		else
			nBytes += 2;
	}
	if (pdwRead)
		*pdwRead = pwszSource - pwStart;
	return nBytes;
}

int __stdcall SUniUtf16ToUtf8(char *pszDest, DWORD dwDestLength, const WCHAR *pwszSource, DWORD dwMaxLength, DWORD *pdwWritten, DWORD *pdwRead)
{
	const WCHAR *pwStart;
	const WCHAR *pwEnd;
	char *pchStart;
	char *pchOutEnd;
	DWORD dwChar;
	DWORD dwLow;
	DWORD dwBytes;
	int nUnits;
	int nResult;

	pwStart = pwszSource;
	pchStart = pszDest;
	pwEnd = dwMaxLength == UNI_NOLIMIT ? (const WCHAR *)0xFFFFFFFF : pwszSource + dwMaxLength;
	pchOutEnd = pszDest + dwDestLength;
	nResult = 0;
	for (;;)
	{
		if (pwszSource >= pwEnd)
		{
			nResult = -1;
			break;
		}
		dwChar = *pwszSource;
		nUnits = 1;
		if (dwChar >= 0xD800 && dwChar <= 0xDBFF)
		{
			if (pwszSource + 1 >= pwEnd)
			{
				nResult = -1;
				break;
			}
			dwLow = pwszSource[1];
			if (dwLow >= 0xDC00 && dwLow <= 0xDFFF)
			{
				dwChar = ((dwChar - 0xD800) << 10) + (dwLow - 0xDC00) + 0x10000;
				nUnits = 2;
			}
		}
		if (dwChar < 0x80)
		{
			dwBytes = 1;
			if (!dwChar)
			{
				if (pszDest < pchOutEnd)
				{
					*pszDest++ = (char)dwChar;
					break;
				}
				nResult = 1;
				break;
			}
		}
		else if (dwChar < 0x800)
			dwBytes = 2;
		else if (dwChar < 0x10000)
			dwBytes = 3;
		else if (dwChar < 0x200000)
			dwBytes = 4;
		else if (dwChar < 0x4000000)
			dwBytes = 5;
		else if (dwChar <= 0x7FFFFFFF)
			dwBytes = 6;
		else
		{
			dwBytes = 2;
			dwChar = UNI_REPLACEMENT;
		}
		if (pszDest + dwBytes > pchOutEnd)
		{
			nResult = dwBytes;
			break;
		}
		pszDest += dwBytes;
		switch (dwBytes)
		{
			case 6:
				*--pszDest = (char)((dwChar | 0x80) & 0xBF);
				dwChar >>= 6;
			case 5:
				*--pszDest = (char)((dwChar | 0x80) & 0xBF);
				dwChar >>= 6;
			case 4:
				*--pszDest = (char)((dwChar | 0x80) & 0xBF);
				dwChar >>= 6;
			case 3:
				*--pszDest = (char)((dwChar | 0x80) & 0xBF);
				dwChar >>= 6;
			case 2:
				*--pszDest = (char)((dwChar | 0x80) & 0xBF);
				dwChar >>= 6;
			case 1:
				*--pszDest = (char)(dwChar | sgadwUniUtf8Mark[dwBytes]);
		}
		pszDest += dwBytes;
		pwszSource += nUnits;
	}
	if (pdwRead)
		*pdwRead = pwszSource - pwStart;
	if (pdwWritten)
		*pdwWritten = pszDest - pchStart;
	return nResult;
}

int __stdcall SUniUtf8ToUtf16Length(const char *pszSource, DWORD dwMaxLength, DWORD *pdwRead)
{
	const char *pchStart;
	const char *pchEnd;
	DWORD dwChar;
	int nTrail;
	int nUnits;

	if (!dwMaxLength || !pszSource)
	{
		if (pdwRead)
			*pdwRead = 0;
		return -1;
	}
	pchStart = pszSource;
	pchEnd = dwMaxLength == UNI_NOLIMIT ? (const char *)0xFFFFFFFF : pszSource + dwMaxLength;
	nUnits = 0;
	for (;;)
	{
		if (pszSource >= pchEnd)
		{
			nUnits = -1;
			break;
		}
		nTrail = sgabUniUtf8Trail[*pszSource];
		if (pszSource + nTrail >= pchEnd)
		{
			nUnits = -1 - nTrail;
			break;
		}
		dwChar = 0;
		switch (nTrail)
		{
			case 5:
				dwChar += *pszSource++;
				dwChar <<= 6;
			case 4:
				dwChar += *pszSource++;
				dwChar <<= 6;
			case 3:
				dwChar += *pszSource++;
				dwChar <<= 6;
			case 2:
				dwChar += *pszSource++;
				dwChar <<= 6;
			case 1:
				dwChar += *pszSource++;
				dwChar <<= 6;
			case 0:
				dwChar += *pszSource++;
		}
		dwChar -= sgadwUniUtf8Offsets[nTrail];
		if (dwChar <= 0xFFFF)
		{
			nUnits++;
			if (!dwChar)
				break;
		}
		else if (dwChar > 0x10FFFF)
			nUnits++;
		else
			nUnits += 2;
	}
	if (pdwRead)
		*pdwRead = pszSource - pchStart;
	return nUnits;
}

int __stdcall SUniUtf8ToUtf16(WCHAR *pwszDest, DWORD dwDestLength, const BYTE *pbSource, DWORD dwMaxLength, DWORD *pdwWritten, DWORD *pdwRead)
{
	const BYTE *pbStart;
	const BYTE *pbEnd;
	WCHAR *pwStart;
	WCHAR *pwOutEnd;
	DWORD dwChar;
	int nTrail;
	int nRead;
	int nResult;

	pbStart = pbSource;
	pwStart = pwszDest;
	pbEnd = dwMaxLength == UNI_NOLIMIT ? (const BYTE *)0xFFFFFFFF : pbSource + dwMaxLength;
	pwOutEnd = pwszDest + dwDestLength;
	nResult = 0;
	for (;;)
	{
		if (pbSource >= pbEnd)
		{
			nResult = -1;
			break;
		}
		nTrail = sgabUniUtf8Trail[*pbSource];
		if (pbSource + nTrail >= pbEnd)
		{
			nResult = -1 - nTrail;
			break;
		}
		nRead = 0;
		dwChar = 0;
		switch (nTrail)
		{
			case 5:
				dwChar += pbSource[nRead++];
				dwChar <<= 6;
			case 4:
				dwChar += pbSource[nRead++];
				dwChar <<= 6;
			case 3:
				dwChar += pbSource[nRead++];
				dwChar <<= 6;
			case 2:
				dwChar += pbSource[nRead++];
				dwChar <<= 6;
			case 1:
				dwChar += pbSource[nRead++];
				dwChar <<= 6;
			case 0:
				dwChar += pbSource[nRead++];
		}
		dwChar -= sgadwUniUtf8Offsets[nTrail];
		if (pwszDest >= pwOutEnd)
		{
			nResult = 1;
			break;
		}
		if (dwChar <= 0xFFFF)
		{
			*pwszDest++ = (WCHAR)dwChar;
			if (!dwChar)
				break;
		}
		else if (dwChar > 0x10FFFF)
			*pwszDest++ = UNI_REPLACEMENT;
		else
		{
			if (pwszDest + 1 >= pwOutEnd)
			{
				nResult = 1;
				break;
			}
			dwChar -= 0x10000;
			*pwszDest++ = (WCHAR)((dwChar >> 10) + 0xD800);
			*pwszDest++ = (WCHAR)((dwChar & 0x3FF) + 0xDC00);
		}
		pbSource += nRead;
	}
	if (pdwRead)
		*pdwRead = pbSource - pbStart;
	if (pdwWritten)
		*pdwWritten = pwszDest - pwStart;
	return nResult;
}

DWORD __stdcall SUniGetUtf8Char(const BYTE *pbString, int *pnBytes)
{
	DWORD dwChar;
	BYTE bNext;
	int nTrail;
	int nIndex;

	if (pnBytes)
		*pnBytes = 0;
	if (!pbString)
		return 0xFFFFFFFF;
	dwChar = *pbString++;
	if (!dwChar)
		return 0xFFFFFFFF;
	if (pnBytes)
		(*pnBytes)++;
	if ((dwChar & 0xFE) == 0xFC)
	{
		dwChar &= 1;
		nTrail = 5;
	}
	else if ((dwChar & 0xFC) == 0xF8)
	{
		dwChar &= 3;
		nTrail = 4;
	}
	else if ((dwChar & 0xF8) == 0xF0)
	{
		dwChar &= 7;
		nTrail = 3;
	}
	else if ((dwChar & 0xF0) == 0xE0)
	{
		dwChar &= 15;
		nTrail = 2;
	}
	else if ((dwChar & 0xE0) == 0xC0)
	{
		dwChar &= 31;
		nTrail = 1;
	}
	else if ((dwChar & 0x80) == 0x80)
		return 0x80000000;
	else
		return dwChar;
	for (nIndex = 0; nIndex < nTrail; nIndex++)
	{
		bNext = *pbString++;
		if (!bNext)
			return 0xFFFFFFFF;
		if (pnBytes)
			(*pnBytes)++;
		if ((bNext & 0xC0) != 0x80)
			return 0x80000000;
		dwChar = (dwChar << 6) | (bNext & 0x3F);
	}
	return dwChar;
}

char *__stdcall SUniPutUtf8Char(DWORD dwChar, char *pszDest)
{
	if (pszDest)
	{
		if (dwChar < 0x80)
		{
			*pszDest++ = (char)dwChar;
			*pszDest = 0;
		}
		else if (dwChar < 0x800)
		{
			*pszDest++ = (char)((dwChar >> 6) | 0xC0);
			*pszDest++ = (char)((dwChar & 0x3F) | 0x80);
			*pszDest = 0;
		}
		else if (dwChar < 0x10000)
		{
			*pszDest++ = (char)((dwChar >> 12) | 0xE0);
			*pszDest++ = (char)(((dwChar >> 6) & 0x3F) | 0x80);
			*pszDest++ = (char)((dwChar & 0x3F) | 0x80);
			*pszDest = 0;
		}
		else if (dwChar < 0x200000)
		{
			*pszDest++ = (char)((dwChar >> 18) | 0xF0);
			*pszDest++ = (char)(((dwChar >> 12) & 0x3F) | 0x80);
			*pszDest++ = (char)(((dwChar >> 6) & 0x3F) | 0x80);
			*pszDest++ = (char)((dwChar & 0x3F) | 0x80);
			*pszDest = 0;
		}
		else if (dwChar < 0x400000)
		{
			*pszDest++ = (char)((dwChar >> 24) | 0xF8);
			*pszDest++ = (char)(((dwChar >> 18) & 0x3F) | 0x80);
			*pszDest++ = (char)(((dwChar >> 12) & 0x3F) | 0x80);
			*pszDest++ = (char)(((dwChar >> 6) & 0x3F) | 0x80);
			*pszDest++ = (char)((dwChar & 0x3F) | 0x80);
			*pszDest = 0;
		}
		else if (dwChar < 0x80000000)
		{
			*pszDest++ = (char)((dwChar >> 30) | 0xFC);
			*pszDest++ = (char)(((dwChar >> 24) & 0x3F) | 0x80);
			*pszDest++ = (char)(((dwChar >> 18) & 0x3F) | 0x80);
			*pszDest++ = (char)(((dwChar >> 12) & 0x3F) | 0x80);
			*pszDest++ = (char)(((dwChar >> 6) & 0x3F) | 0x80);
			*pszDest++ = (char)((dwChar & 0x3F) | 0x80);
			*pszDest = 0;
		}
		else
			*pszDest = 0;
	}
	return pszDest;
}

int __stdcall SUniUtf8CharStart(const char *pszString, int nPos)
{
	return SUniUtf8Seek(pszString, nPos, -1);
}

static int __fastcall SUniUtf8Seek(const char *pszString, int nPos, int nStep)
{
	while (nPos > 0 && pszString[nPos] && (pszString[nPos] & 0xC0) == 0x80)
		nPos += nStep;
	return nPos;
}

int __stdcall SUniUtf8CharNext(const char *pszString, int nPos)
{
	return SUniUtf8Seek(pszString, nPos + 1, 1);
}

int __stdcall SUniToWindows1252(char *pszDest, const WCHAR *pwszSource, DWORD dwMaxLength)
{
	return SUniToCodePage(sgawUniWindows1252, pszDest, pwszSource, dwMaxLength);
}

static int __fastcall SUniToCodePage(const WCHAR *pwTable, char *pszDest, const WCHAR *pwszSource, DWORD dwMaxLength)
{
	char *pchOut;
	int nIndex;
	WCHAR wch;

	if (!dwMaxLength)
		return 0;
	pchOut = pszDest;
	wch = *pwszSource;
	while (wch)
	{
		if (!dwMaxLength)
			break;
		if (wch < 256 && wch == pwTable[wch])
			*pchOut++ = (char)*pwszSource;
		else
		{
			for (nIndex = 255; nIndex > 0; nIndex--)
				if (wch == pwTable[nIndex])
					break;
			*pchOut++ = (char)(nIndex ? nIndex : '?');
		}
		pwszSource++;
		dwMaxLength--;
		wch = *pwszSource;
	}
	if (dwMaxLength)
		*pchOut++ = 0;
	return pchOut - pszDest;
}

int __stdcall SUniToMacRoman(char *pszDest, const WCHAR *pwszSource, DWORD dwMaxLength)
{
	return SUniToCodePage(sgawUniMacRoman, pszDest, pwszSource, dwMaxLength);
}

int __stdcall SUniToOem437(char *pszDest, const WCHAR *pwszSource, DWORD dwMaxLength)
{
	return SUniToCodePage(sgawUniOem437, pszDest, pwszSource, dwMaxLength);
}

int __stdcall SUniFromWindows1252(WCHAR *pwszDest, const char *pszSource, DWORD dwMaxLength)
{
	return SUniFromCodePage(sgawUniWindows1252, pwszDest, pszSource, dwMaxLength);
}

static int __fastcall SUniFromCodePage(const WCHAR *pwTable, WCHAR *pwszDest, const char *pszSource, DWORD dwMaxLength)
{
	WCHAR *pwOut;

	if (!dwMaxLength)
		return 0;
	pwOut = pwszDest;
	while (*pszSource)
	{
		if (!dwMaxLength)
			break;
		*pwOut++ = pwTable[(BYTE)*pszSource++];
		dwMaxLength--;
	}
	if (dwMaxLength)
		*pwOut++ = 0;
	return pwOut - pwszDest;
}

int __stdcall SUniFromMacRoman(WCHAR *pwszDest, const char *pszSource, DWORD dwMaxLength)
{
	return SUniFromCodePage(sgawUniMacRoman, pwszDest, pszSource, dwMaxLength);
}

int __stdcall SUniFromOem437(WCHAR *pwszDest, const char *pszSource, DWORD dwMaxLength)
{
	return SUniFromCodePage(sgawUniOem437, pwszDest, pszSource, dwMaxLength);
}
