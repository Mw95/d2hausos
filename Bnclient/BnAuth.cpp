/* The statement logic of BnAuthSendInfo follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "Bnclient.h"
#include "Storm.h"
#include "SRP/SRP.h"

struct BNVERIFIER
{
	BYTE	abSalt[32];
	BYTE	abVerifier[32];
};

struct BNMSG50
{
	DWORD	dwProtocol;
	DWORD	dwPlatform;
	DWORD	dwProduct;
	DWORD	dwVersion;
	DWORD	dwLanguage;
	DWORD	dwLocalIp;
	LONG	lBias;
	LCID	dwLcid;
	DWORD	dwLangId;
	char	szCountryAbbr[4];
	char	szCountry[256];
};

struct BNMSG51
{
	DWORD	dwClientToken;
	DWORD	dwExeVersion;
	DWORD	dwExeHash;
	DWORD	dwKeys;
	BOOL	fSpawn;
	union
	{
		struct
		{
			BNKEYRECORD	tKey;
			char		szTexts[512];
		} tClassic;
		struct
		{
			BNKEYRECORD	atKeys[2];
			char		szTexts[512];
		} tExpansion;
	};
};

struct BNMSG52
{
	BNVERIFIER	tVerifier;
	char		szAccount[256];
};

struct BNMSG53
{
	BYTE	abPublic[32];
	char	szAccount[256];
};

struct BNMSG54
{
	BYTE	abProof[20];
};

struct BNMSG56
{
	BYTE		abProof[20];
	BNVERIFIER	tVerifier;
};

struct BNHASH58
{
	DWORD	dwTick;
	DWORD	dwToken;
	BYTE	abPasswordHash[20];
};

struct BNMSG58
{
	DWORD		dwTick;
	BYTE		abHash[20];
	BNVERIFIER	tVerifier;
};

static BYTE sgabGenerator[] = { 47 };
static DWORD sgdwGeneratorBytes = sizeof(sgabGenerator);
static BYTE sgabModulus[] =
{
	0x87, 0xc7, 0x23, 0x85, 0x65, 0xf6, 0x16, 0x12, 0xd9, 0x12, 0x32, 0xc7, 0x78, 0x6c, 0x97, 0x7e,
	0x55, 0xb5, 0x92, 0xa0, 0x8c, 0xb6, 0x86, 0x21, 0x03, 0x18, 0x99, 0x61, 0x8b, 0x1a, 0xff, 0xf8,
};
static DWORD sgdwModulusBytes = sizeof(sgabModulus);

static SRP sgtSrp;
static char sgszAccount[256] = {0};
static DWORD sgdwUpgrades = 0;
static DWORD sgdwClientToken = 0;
static SRPLOGON sgtLogon = {0};
static BYTE sgabVerifier[64] = {0};

void __fastcall BnAuthInit(void)
{
	sgtSrp.Init(sgdwGeneratorBytes, sgabGenerator, sgdwModulusBytes, sgabModulus);
	sgtSrp.InitRandom(GetTickCount());
}

void __fastcall BnAuthRelease(void)
{
	sgtSrp.Release();
}

static inline DWORD BnAuthGetUILanguage(void)
{
	HMODULE hKernel;
	LANGID (WINAPI *pfnGetLanguage)(void);
	LANGID wLanguage;

	hKernel = LoadLibraryA("kernel32.dll");
	if (hKernel)
	{
		pfnGetLanguage = (LANGID (WINAPI *)(void))GetProcAddress(hKernel, "GetSystemDefaultUILanguage");
		if (pfnGetLanguage)
		{
			wLanguage = pfnGetLanguage();
			FreeLibrary(hKernel);
			return wLanguage;
		}
		FreeLibrary(hKernel);
	}
	return GetSystemDefaultLangID();
}

BOOL __fastcall BnAuthSendInfo(void)
{
	BNMSG50 tMessage;
	char szAbbr[64];
	SYSTEMTIME tSystem;
	SYSTEMTIME tLocal;
	FILETIME tSystemTime;
	FILETIME tLocalTime;
	SOCKADDR_IN tAddress;
	int nAddress;
	int i;

	for (i = 0; i < (int)(sizeof(tMessage) / sizeof(DWORD)); i++)
		((DWORD *)&tMessage)[i] = 0;
	tMessage.dwProtocol = 0;
	tMessage.dwPlatform = BN_PLATFORM;
	tMessage.dwProduct = BN_PRODUCT;
	tMessage.dwVersion = BN_VERSION;
	StrGetLanguageName((char *)&tMessage.dwLanguage, 3);
	nAddress = sizeof(tAddress);
	tMessage.dwLocalIp = BnConnectGetSocketName((SOCKADDR *)&tAddress, &nAddress) ? tAddress.sin_addr.s_addr : 0;
	GetSystemTime(&tSystem);
	GetLocalTime(&tLocal);
	SystemTimeToFileTime(&tSystem, &tSystemTime);
	SystemTimeToFileTime(&tLocal, &tLocalTime);
	tMessage.lBias = (LONG)((*(__int64 *)&tSystemTime - *(__int64 *)&tLocalTime) / 600000000);
	tMessage.dwLcid = GetUserDefaultLCID();
	tMessage.dwLangId = BnAuthGetUILanguage();
	GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SABBREVCTRYNAME, szAbbr, sizeof(szAbbr));
	szAbbr[3] = 0;
	memcpy(tMessage.szCountryAbbr, szAbbr, sizeof(tMessage.szCountryAbbr));
	GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SENGCOUNTRY, tMessage.szCountry, sizeof(tMessage.szCountry));
	BnConnectSend(80, &tMessage, SStrLen(tMessage.szCountry) + offsetof(BNMSG50, szCountry) + 1);
	return TRUE;
}

BOOL __fastcall BnAuthSendCheck(void)
{
	BNMSG51 tMessage;
	char szExeInfo[256];
	char *pszText;

	memset(&tMessage, 0, sizeof(tMessage));
	sgdwClientToken += GetTickCount() + time(NULL);
	tMessage.dwClientToken = sgdwClientToken;
	while (!BnDownloadHasVersionFile())
	{
		if (BnConnectIsCancelled())
			return FALSE;
		Sleep(10);
	}
	if (!BnDownloadCheckRevision(&tMessage.dwExeVersion, &tMessage.dwExeHash, szExeInfo))
	{
		BnMessQueueSetReason(1);
		return FALSE;
	}
	tMessage.fSpawn = FALSE;
	GridLoadCDKey();
	if (BnIsExpansion())
	{
		pszText = tMessage.tExpansion.szTexts + SStrCopy(tMessage.tExpansion.szTexts, szExeInfo, sizeof(tMessage.tExpansion.szTexts)) + 1;
		tMessage.dwKeys = 2;
		BnCDKeyFill(&tMessage.tExpansion.atKeys[0], sgdwClientToken, FALSE);
		BnCDKeyFill(&tMessage.tExpansion.atKeys[1], sgdwClientToken, TRUE);
		SStrCopy(pszText, GridGetOwner(), tMessage.tExpansion.szTexts + sizeof(tMessage.tExpansion.szTexts) - pszText);
	}
	else
	{
		pszText = tMessage.tClassic.szTexts + SStrCopy(tMessage.tClassic.szTexts, szExeInfo, sizeof(tMessage.tClassic.szTexts)) + 1;
		tMessage.dwKeys = 1;
		BnCDKeyFill(&tMessage.tClassic.tKey, sgdwClientToken, FALSE);
		SStrCopy(pszText, GridGetOwner(), tMessage.tClassic.szTexts + sizeof(tMessage.tClassic.szTexts) - pszText);
	}
	GridFreeCDKey();
	BnConnectSend(81, &tMessage, SStrLen(pszText) + (pszText - (char *)&tMessage) + 1);
	return TRUE;
}

BOOL __fastcall BnAuthLogon(const char *pszAccount, const char *pszPassword)
{
	char szAccount[256];
	char szPassword[256];
	BNMSG53 tMessage;

	sgdwUpgrades = 0;
	SStrCopy(sgszAccount, pszAccount, sizeof(sgszAccount));
	SMemZero(&sgtLogon, sizeof(sgtLogon));
	SStrCopy(szAccount, pszAccount, sizeof(szAccount));
	SStrUpper(szAccount);
	SStrCopy(szPassword, pszPassword, sizeof(szPassword));
	SStrUpper(szPassword);
	sgtSrp.InitLogon(&sgtLogon, szAccount, szPassword);
	SMemCopy(tMessage.abPublic, sgtLogon.abPublic, sizeof(tMessage.abPublic));
	BnConnectSend(83, &tMessage, SStrCopy(tMessage.szAccount, pszAccount, sizeof(tMessage.szAccount)) + offsetof(BNMSG53, szAccount) + 1);
	return TRUE;
}

BOOL __fastcall BnAuthLogonResend(void)
{
	BNMSG53 tMessage;

	SMemCopy(tMessage.abPublic, sgtLogon.abPublic, sizeof(tMessage.abPublic));
	BnConnectSend(83, &tMessage, SStrCopy(tMessage.szAccount, sgszAccount, sizeof(tMessage.szAccount)) + offsetof(BNMSG53, szAccount) + 1);
	return TRUE;
}

BOOL __fastcall BnAuthLogonProof(const BYTE *pbSalt, const BYTE *pbPublic)
{
	BNMSG54 tMessage;
	BOOL fValid;

	fValid = sgtSrp.LogonProof(&sgtLogon, pbSalt, pbPublic);
	SMemZero(sgtLogon.szPassword, sizeof(sgtLogon.szPassword));
	if (fValid)
	{
		SMemCopy(tMessage.abProof, sgtLogon.abProof, sizeof(tMessage.abProof));
		BnConnectSend(84, &tMessage, sizeof(tMessage));
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall BnAuthCreate(const char *pszAccount, const char *pszPassword)
{
	char szAccount[256];
	char szPassword[256];
	BNMSG52 tMessage;

	SStrCopy(szAccount, pszAccount, sizeof(szAccount));
	SStrUpper(szAccount);
	SStrCopy(szPassword, pszPassword, sizeof(szPassword));
	SStrUpper(szPassword);
	sgtSrp.MakeVerifier(szAccount, szPassword, tMessage.tVerifier.abSalt, tMessage.tVerifier.abVerifier);
	BnConnectSend(82, &tMessage, SStrCopy(tMessage.szAccount, pszAccount, 2147483647) + offsetof(BNMSG52, szAccount) + 1);
	return TRUE;
}

BOOL __fastcall BnAuthChange(const char *pszAccount, const char *pszOldPassword, const char *pszNewPassword)
{
	char szAccount[256];
	char szNewPassword[256];
	char szOldPassword[256];
	BNMSG53 tMessage;

	sgdwUpgrades = 0;
	SMemZero(&sgtLogon, sizeof(sgtLogon));
	SStrCopy(szAccount, pszAccount, sizeof(szAccount));
	SStrUpper(szAccount);
	SStrCopy(szOldPassword, pszOldPassword, sizeof(szOldPassword));
	SStrUpper(szOldPassword);
	SStrCopy(szNewPassword, pszNewPassword, sizeof(szNewPassword));
	SStrUpper(szNewPassword);
	sgtSrp.MakeVerifier(szAccount, szNewPassword, sgabVerifier, sgabVerifier + 32);
	sgtSrp.InitLogon(&sgtLogon, szAccount, szOldPassword);
	SMemCopy(tMessage.abPublic, sgtLogon.abPublic, sizeof(tMessage.abPublic));
	BnConnectSend(85, &tMessage, SStrCopy(tMessage.szAccount, pszAccount, sizeof(tMessage.szAccount)) + offsetof(BNMSG53, szAccount) + 1);
	return FALSE;
}

BOOL __fastcall BnAuthChangeProof(const BYTE *pbSalt, const BYTE *pbPublic)
{
	BNMSG56 tMessage;
	BOOL fValid;

	fValid = sgtSrp.LogonProof(&sgtLogon, pbSalt, pbPublic);
	SMemZero(sgtLogon.szPassword, sizeof(sgtLogon.szPassword));
	if (fValid)
	{
		SMemCopy(tMessage.abProof, sgtLogon.abProof, sizeof(tMessage.abProof));
		SMemCopy(&tMessage.tVerifier, sgabVerifier, sizeof(tMessage.tVerifier));
		SMemZero(sgabVerifier, sizeof(sgabVerifier));
		BnConnectSend(86, &tMessage, sizeof(tMessage));
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall BnAuthUpgrade(BOOL fCount)
{
	if (fCount && ++sgdwUpgrades > 1)
		return FALSE;
	sgtSrp.MakeVerifier(sgtLogon.szName, sgtLogon.szPassword, sgabVerifier, sgabVerifier + 32);
	BnConnectSend(87, NULL, 0);
	return TRUE;
}

BOOL __fastcall BnAuthUpgradeProof(DWORD dwToken)
{
	BNHASH58 tHashed;
	BNMSG58 tMessage;
	char szPassword[256];

	tHashed.dwTick = GetTickCount();
	tHashed.dwToken = dwToken;
	CharLowerBuffA(szPassword, SStrCopy(szPassword, sgtLogon.szPassword, sizeof(szPassword)));
	GridHash(tHashed.abPasswordHash, szPassword, SStrLen(szPassword));
	tMessage.dwTick = tHashed.dwTick;
	GridHash(tMessage.abHash, &tHashed, sizeof(tHashed));
	SMemCopy(&tMessage.tVerifier, sgabVerifier, sizeof(tMessage.tVerifier));
	SMemZero(sgabVerifier, sizeof(sgabVerifier));
	BnConnectSend(88, &tMessage, sizeof(tMessage));
	return FALSE;
}

BOOL __fastcall BnAuthCheckServerProof(const BYTE *pbProof)
{
	return sgtSrp.CheckServerProof(&sgtLogon, pbProof);
}

DWORD __fastcall BnAuthGetUpgradeCount(void)
{
	return sgdwUpgrades;
}

void __fastcall BnAuthClearPassword(void)
{
	SMemZero(sgtLogon.szPassword, sizeof(sgtLogon.szPassword));
}
