/* The statement logic of ChatDlgKeyDecode with its helpers follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Multi\\Src\\CDKey.cpp"
#include "D2Multi.h"

static const BYTE sgabKeyDigits[256] =
{
#include "BnCDKeyDigits.inc"
};

int __fastcall ChatDlgKeyDigit(BYTE bChar);
int __fastcall ChatDlgHexValue(char c);
DWORD __fastcall ChatDlgHexDigit(DWORD dwValue);
BOOL __fastcall ChatDlgKeyIsText(const BYTE *pbText);
void __fastcall ChatDlgKeyUnpack(char *pszKey, DWORD *pdwChecksum);

BOOL __fastcall ChatDlgKeyDecode(const char *pszKey, DWORD *pdwProduct, DWORD *pdwValue)
{
	char szKey[20];
	DWORD dwChecksum;
	DWORD dwFold;
	DWORD dwMask;
	DWORD i;
	int n;
	int j;
	char c;

	*pdwProduct = 0;
	*pdwValue = 0;
	strcpy(szKey, pszKey);
	if (!ChatDlgKeyIsText((BYTE *)szKey))
		return FALSE;
	ChatDlgKeyUnpack(szKey, &dwChecksum);
	dwFold = 3;
	for (i = 0; i < 16; i++)
		dwFold += dwFold * 2 ^ ChatDlgHexValue(szKey[i]);
	if ((dwFold & 255) != dwChecksum)
		return FALSE;
	for (n = 15; n >= 0; n--)
	{
		j = (n + 7) & 15;
		c = szKey[n];
		szKey[n] = szKey[j];
		szKey[j] = c;
	}
	dwMask = 330078017;
	for (n = 15; n >= 0; n--)
	{
		c = (char)toupper(szKey[n]);
		szKey[n] = c;
		if (c <= '7')
		{
			szKey[n] = (char)((dwMask & 7) ^ c);
			dwMask >>= 3;
		}
		else if (c < 'A')
			szKey[n] = (char)((n & 1) ^ c);
	}
	{
		char szProduct[3];
		char szValue[7];

		lstrcpynA(szProduct, szKey, sizeof(szProduct));
		lstrcpynA(szValue, szKey + 2, sizeof(szValue));
		*pdwProduct = strtoul(szProduct, NULL, 16);
		*pdwValue = strtoul(szValue, NULL, 16);
	}
	return TRUE;
}

int __fastcall ChatDlgKeyDigit(BYTE bChar)
{
	return (char)sgabKeyDigits[bChar];
}

int __fastcall ChatDlgHexValue(char c)
{
	c = (char)tolower(c);
	return c >= 'a' ? c - 'a' + 10 : c - '0';
}

DWORD __fastcall ChatDlgHexDigit(DWORD dwValue)
{
	dwValue &= 15;
	if (dwValue >= 10)
		dwValue += 'A' - 10;
	else
		dwValue += '0';
	return dwValue;
}

BOOL __fastcall ChatDlgKeyIsText(const BYTE *pbText)
{
	BYTE bChar;

	while (*pbText)
	{
		bChar = *pbText++;
		if (sgabKeyDigits[bChar] > 23)
			return FALSE;
	}
	return TRUE;
}

void __fastcall ChatDlgKeyUnpack(char *pszKey, DWORD *pdwChecksum)
{
	DWORD dwBit;
	DWORD dwPair;
	DWORD i;

	*pdwChecksum = 0;
	dwBit = 1;
	for (i = 0; i < 16; i += 2)
	{
		dwPair = ChatDlgKeyDigit(pszKey[i]) * 24 + ChatDlgKeyDigit(pszKey[i + 1]);
		if (dwPair >= 256)
		{
			dwPair -= 256;
			*pdwChecksum |= dwBit;
		}
		pszKey[i] = (char)ChatDlgHexDigit(dwPair >> 4);
		pszKey[i + 1] = (char)ChatDlgHexDigit(dwPair);
		dwBit <<= 1;
	}
}
