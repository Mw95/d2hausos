#include "Bnclient.h"
#include "StormImports.h"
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
	248, 255, 26, 139, 97, 153, 24, 3, 33, 134, 182, 140, 160, 146, 181, 85,
	126, 151, 108, 120, 199, 50, 18, 217, 18, 22, 246, 101, 133, 35, 199, 135,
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

BOOL __fastcall BnAuthSendInfo(void)
{
	BNMSG50 tMessage;
	char szAbbr[64];
	SYSTEMTIME tSystem;
	SYSTEMTIME tLocal;
	FILETIME tSystemTime;
	FILETIME tLocalTime;
	int i;

	for (i = 0; i < (int)(sizeof(tMessage) / sizeof(DWORD)); i++)
		((DWORD *)&tMessage)[i] = 0;
	tMessage.dwProtocol = 0;
	tMessage.dwPlatform = BN_PLATFORM;
	tMessage.dwProduct = BN_PRODUCT;
	tMessage.dwVersion = BN_VERSION;
	tMessage.dwLanguage = 0;
	tMessage.dwLocalIp = 0;
	GetSystemTime(&tSystem);
	GetLocalTime(&tLocal);
	SystemTimeToFileTime(&tSystem, &tSystemTime);
	SystemTimeToFileTime(&tLocal, &tLocalTime);
	tMessage.lBias = (LONG)((*(__int64 *)&tSystemTime - *(__int64 *)&tLocalTime) / 600000000);
	tMessage.dwLcid = GetUserDefaultLCID();
	tMessage.dwLangId = GetUserDefaultLangID();
	GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SABBREVCTRYNAME, szAbbr, sizeof(szAbbr));
	szAbbr[3] = 0;
	memcpy(tMessage.szCountryAbbr, szAbbr, sizeof(tMessage.szCountryAbbr));
	GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SENGCOUNTRY, tMessage.szCountry, sizeof(tMessage.szCountry));
	BnConnectSend(80, &tMessage, StormSStrLen(tMessage.szCountry) + offsetof(BNMSG50, szCountry) + 1);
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
		pszText = tMessage.tExpansion.szTexts + StormSStrCopy(tMessage.tExpansion.szTexts, szExeInfo, sizeof(tMessage.tExpansion.szTexts)) + 1;
		tMessage.dwKeys = 2;
		BnCDKeyFill(&tMessage.tExpansion.atKeys[0], sgdwClientToken, FALSE);
		BnCDKeyFill(&tMessage.tExpansion.atKeys[1], sgdwClientToken, TRUE);
		StormSStrCopy(pszText, GridGetOwner(), tMessage.tExpansion.szTexts + sizeof(tMessage.tExpansion.szTexts) - pszText);
	}
	else
	{
		pszText = tMessage.tClassic.szTexts + StormSStrCopy(tMessage.tClassic.szTexts, szExeInfo, sizeof(tMessage.tClassic.szTexts)) + 1;
		tMessage.dwKeys = 1;
		BnCDKeyFill(&tMessage.tClassic.tKey, sgdwClientToken, FALSE);
		StormSStrCopy(pszText, GridGetOwner(), tMessage.tClassic.szTexts + sizeof(tMessage.tClassic.szTexts) - pszText);
	}
	GridFreeCDKey();
	BnConnectSend(81, &tMessage, StormSStrLen(pszText) + (pszText - (char *)&tMessage) + 1);
	return TRUE;
}

BOOL __fastcall BnAuthLogon(const char *pszAccount, const char *pszPassword)
{
	char szAccount[256];
	char szPassword[256];
	BNMSG53 tMessage;

	sgdwUpgrades = 0;
	StormSStrCopy(sgszAccount, pszAccount, sizeof(sgszAccount));
	StormSMemZero(&sgtLogon, sizeof(sgtLogon));
	StormSStrCopy(szAccount, pszAccount, sizeof(szAccount));
	StormSStrUpper(szAccount);
	StormSStrCopy(szPassword, pszPassword, sizeof(szPassword));
	StormSStrUpper(szPassword);
	sgtSrp.InitLogon(&sgtLogon, szAccount, szPassword);
	StormSMemCopy(tMessage.abPublic, sgtLogon.abPublic, sizeof(tMessage.abPublic));
	BnConnectSend(83, &tMessage, StormSStrCopy(tMessage.szAccount, pszAccount, sizeof(tMessage.szAccount)) + offsetof(BNMSG53, szAccount) + 1);
	return TRUE;
}

BOOL __fastcall BnAuthLogonResend(void)
{
	BNMSG53 tMessage;

	StormSMemCopy(tMessage.abPublic, sgtLogon.abPublic, sizeof(tMessage.abPublic));
	BnConnectSend(83, &tMessage, StormSStrCopy(tMessage.szAccount, sgszAccount, sizeof(tMessage.szAccount)) + offsetof(BNMSG53, szAccount) + 1);
	return TRUE;
}

BOOL __fastcall BnAuthLogonProof(const BYTE *pbSalt, const BYTE *pbPublic)
{
	BNMSG54 tMessage;
	BOOL fValid;

	fValid = sgtSrp.LogonProof(&sgtLogon, pbSalt, pbPublic);
	StormSMemZero(sgtLogon.szPassword, sizeof(sgtLogon.szPassword));
	if (fValid)
	{
		StormSMemCopy(tMessage.abProof, sgtLogon.abProof, sizeof(tMessage.abProof));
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

	StormSStrCopy(szAccount, pszAccount, sizeof(szAccount));
	StormSStrUpper(szAccount);
	StormSStrCopy(szPassword, pszPassword, sizeof(szPassword));
	StormSStrUpper(szPassword);
	sgtSrp.MakeVerifier(szAccount, szPassword, tMessage.tVerifier.abSalt, tMessage.tVerifier.abVerifier);
	BnConnectSend(82, &tMessage, StormSStrCopy(tMessage.szAccount, pszAccount, 2147483647) + offsetof(BNMSG52, szAccount) + 1);
	return TRUE;
}

BOOL __fastcall BnAuthChange(const char *pszAccount, const char *pszOldPassword, const char *pszNewPassword)
{
	char szAccount[256];
	char szNewPassword[256];
	char szOldPassword[256];
	BNMSG53 tMessage;

	sgdwUpgrades = 0;
	StormSMemZero(&sgtLogon, sizeof(sgtLogon));
	StormSStrCopy(szAccount, pszAccount, sizeof(szAccount));
	StormSStrUpper(szAccount);
	StormSStrCopy(szOldPassword, pszOldPassword, sizeof(szOldPassword));
	StormSStrUpper(szOldPassword);
	StormSStrCopy(szNewPassword, pszNewPassword, sizeof(szNewPassword));
	StormSStrUpper(szNewPassword);
	sgtSrp.MakeVerifier(szAccount, szNewPassword, sgabVerifier, sgabVerifier + 32);
	sgtSrp.InitLogon(&sgtLogon, szAccount, szOldPassword);
	StormSMemCopy(tMessage.abPublic, sgtLogon.abPublic, sizeof(tMessage.abPublic));
	BnConnectSend(85, &tMessage, StormSStrCopy(tMessage.szAccount, pszAccount, sizeof(tMessage.szAccount)) + offsetof(BNMSG53, szAccount) + 1);
	return FALSE;
}

BOOL __fastcall BnAuthChangeProof(const BYTE *pbSalt, const BYTE *pbPublic)
{
	BNMSG56 tMessage;
	BOOL fValid;

	fValid = sgtSrp.LogonProof(&sgtLogon, pbSalt, pbPublic);
	StormSMemZero(sgtLogon.szPassword, sizeof(sgtLogon.szPassword));
	if (fValid)
	{
		StormSMemCopy(tMessage.abProof, sgtLogon.abProof, sizeof(tMessage.abProof));
		StormSMemCopy(&tMessage.tVerifier, sgabVerifier, sizeof(tMessage.tVerifier));
		StormSMemZero(sgabVerifier, sizeof(sgabVerifier));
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
	CharLowerBuffA(szPassword, StormSStrCopy(szPassword, sgtLogon.szPassword, sizeof(szPassword)));
	GridHash(tHashed.abPasswordHash, szPassword, StormSStrLen(szPassword));
	tMessage.dwTick = tHashed.dwTick;
	GridHash(tMessage.abHash, &tHashed, sizeof(tHashed));
	StormSMemCopy(&tMessage.tVerifier, sgabVerifier, sizeof(tMessage.tVerifier));
	StormSMemZero(sgabVerifier, sizeof(sgabVerifier));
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
	StormSMemZero(sgtLogon.szPassword, sizeof(sgtLogon.szPassword));
}
