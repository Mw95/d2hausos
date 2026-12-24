#include "D2VidTst.h"

struct LOCALEINFO
{
	WORD wLanguage;
	DWORD dwCodePage;
};

#define LOCALE_COUNT 13

static LOCALEINFO sgatLocales[LOCALE_COUNT] = {
	{ 0x0409, 1252 },
	{ 0x040a, 1252 },
	{ 0x0407, 1252 },
	{ 0x040c, 1252 },
	{ 0x0416, 1252 },
	{ 0x0410, 1252 },
	{ 0x0411, 932 },
	{ 0x0412, 949 },
	{ 0x0804, 936 },
	{ 0x0404, 950 },
	{ 0x0415, 1250 },
	{ 0x0419, 1251 },
	{ 0x0409, 1252 },
};

static WORD sgwLanguage = sgatLocales[0].wLanguage;
static DWORD sgdwCodePage = sgatLocales[0].dwCodePage;

WORD __fastcall LocaleSet(BYTE nLocale)
{
	if (nLocale < LOCALE_COUNT)
	{
		sgwLanguage = sgatLocales[nLocale].wLanguage;
		sgdwCodePage = sgatLocales[nLocale].dwCodePage;
	}
	return sgwLanguage;
}

HWND __fastcall LocaleCreateDialog(HINSTANCE hInstance, LPCSTR pszTemplate, HWND hParent, DLGPROC pfnDialog)
{
	DLGTEMPLATE *ptTemplate;

	ptTemplate = (DLGTEMPLATE *)LocaleFindResource(hInstance, RT_DIALOG, pszTemplate);
	if (ptTemplate)
		return CreateDialogIndirectParamA(hInstance, ptTemplate, hParent, pfnDialog, 0);
	return CreateDialogParamA(hInstance, pszTemplate, hParent, pfnDialog, 0);
}

void *__fastcall LocaleFindResource(HINSTANCE hInstance, LPCSTR pszType, LPCSTR pszName)
{
	HRSRC hResource;
	HGLOBAL hData;

	hResource = FindResourceExA(hInstance, pszType, pszName, sgwLanguage);
	if (!hResource)
	{
		hResource = FindResourceExA(hInstance, pszType, pszName, 0);
		if (!hResource)
			return NULL;
	}
	hData = LoadResource(hInstance, hResource);
	if (!hData)
		return NULL;
	return LockResource(hData);
}

int __fastcall LocaleDialogBox(HINSTANCE hInstance, LPCSTR pszTemplate, HWND hParent, DLGPROC pfnDialog)
{
	DLGTEMPLATE *ptTemplate;

	ptTemplate = (DLGTEMPLATE *)LocaleFindResource(hInstance, RT_DIALOG, pszTemplate);
	if (ptTemplate)
		return DialogBoxIndirectParamA(hInstance, ptTemplate, hParent, pfnDialog, 0);
	return DialogBoxParamA(hInstance, pszTemplate, hParent, pfnDialog, 0);
}

HCURSOR __fastcall LocaleLoadCursor(HINSTANCE hInstance, LPCSTR pszCursor)
{
	return LoadCursorA(hInstance, pszCursor);
}

int __fastcall LocaleLoadString(HINSTANCE hInstance, UINT uId, char *pszBuffer, int nBufferMax)
{
	WORD *pwString;
	int nLength;
	int nSkip;

	pwString = (WORD *)LocaleFindResource(hInstance, RT_STRING, MAKEINTRESOURCEA((uId >> 4) + 1));
	if (!pwString)
		return LoadStringA(hInstance, uId, pszBuffer, nBufferMax);
	for (nSkip = uId & 15; nSkip--; )
		pwString += *pwString + 1;
	nLength = *pwString++;
	nLength = WideCharToMultiByte(sgdwCodePage, WC_COMPOSITECHECK, pwString, nLength, pszBuffer, nBufferMax - 1, NULL, NULL);
	if (!nLength)
		return LoadStringA(hInstance, uId, pszBuffer, nBufferMax);
	pszBuffer[nLength] = '\0';
	return nLength;
}
