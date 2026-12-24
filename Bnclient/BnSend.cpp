/* The statement logic of BnSendEmail, BnSendResetPassword, BnSendChangeEmail and BnSendCrashReport follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2BNClient\\BnSend.cpp"
#include "Bnclient.h"
#include "Macros.h"
#include "Fog.h"
#include "Storm.h"

static DWORD sgdwRealmLogons = 0;
static BYTE *sgpb0B = 0;
static BYTE *sgpbRealmList = 0;
static BYTE *sgpb09 = 0;
static BNREPLY35 *sgptReply35 = 0;
static BYTE *sgpb26 = 0;
static BYTE *sgpbAdUrl = 0;

struct BNMSG3A
{
	DWORD dwTick;
	DWORD dwNonce;
	BYTE abHash[20];
	char szAccount[256];
};
struct BNHASH3A
{
	DWORD dwTick;
	DWORD dwNonce;
	BYTE abPasswordHash[20];
};

struct BNMSG31
{
	DWORD dwTick;
	DWORD dwNonce;
	BYTE abOldHash[20];
	BYTE abNewHash[20];
	char szAccount[256];
};

struct BNMSG3D
{
	BYTE abHash[20];
	char szAccount[256];
};

struct BNMSG06
{
	DWORD dwPlatform;
	DWORD dwProduct;
	DWORD field_08;
	DWORD field_0c;
};

struct BNMSG07
{
	DWORD dwPlatform;
	DWORD dwProduct;
	DWORD field_08;
	DWORD dwFirst;
	DWORD dwSecond;
	char szText[256];
};

struct BNMSG34
{
	DWORD field_00;
	DWORD field_04;
	char szText[256];
};

struct BNMSG0C
{
	DWORD dwFlags;
	char szChannel[256];
};

struct BNMSG15
{
	DWORD dwPlatform;
	DWORD dwProduct;
	DWORD dwLast;
	DWORD dwTime;
};

struct BNMSG21
{
	DWORD dwPlatform;
	DWORD dwProduct;
	DWORD dwLast;
	char szTexts[1280];
};

struct BNMSG1C
{
	DWORD dwSecondGiven;
	DWORD field_04;
	DWORD field_08;
	DWORD field_0c;
	DWORD field_10;
	char szTexts[256];
};

struct BNMSG09
{
	DWORD field_00;
	DWORD field_04;
	DWORD field_08;
	DWORD field_0c;
	char szTexts[256];
};

struct BNMSG22
{
	DWORD dwProduct;
	DWORD field_04;
	char szTexts[512];
};

struct BNMSG35
{
	DWORD dwCount;
	BYTE abHash[20];
	char szRealm[256];
};
struct BNHASH35
{
	DWORD dwCount;
	DWORD dwNonce;
	BYTE abSecondHash[20];
};

struct BNMSG37
{
	DWORD dwFirst;
	char szText[256];
};

struct BNMSG38
{
	DWORD unset_00;
	DWORD unset_04;
	DWORD field_08;
	char szTexts[256];
};

struct BNMSG12
{
	FILETIME tSystemTime;
	FILETIME tLocalTime;
	LONG lBias;
	LCID dwSystemLcid;
	LCID dwUserLcid;
	DWORD dwUserLangId;
	char szTexts[128];
};

struct BNMSG16
{
	DWORD dwFirst;
	DWORD fSecond;
};

struct BNMSG27
{
	DWORD dwOne;
	DWORD dwCount;
	char szTexts[1];
};
struct BNMSG26
{
	DWORD dwOne;
	DWORD dwCount;
	DWORD dwId;
	char szTexts[1];
};

int __fastcall BnSendVersionResult(DWORD dwFirst, DWORD dwSecond, const char *pszText);
void __fastcall BnSendFreeRealmList(void);
void __fastcall BnSendFreeRealmLogon(void);

BOOL __fastcall BnSendLogin(const char *pszAccount, const char *pszPassword)
{
	BNHASH3A tHashed;
	BNMSG3A tMessage;
	char szPassword[256];
	DWORD dwLength;

	BnConnectClearMessage(58);
	SStrCopy(szPassword, pszPassword, sizeof(szPassword));
	dwLength = SStrLen(szPassword);
	CharLowerBuffA(szPassword, dwLength);
	tHashed.dwTick = GetTickCount();
	tHashed.dwNonce = gdwNonce;
	GridHash(tHashed.abPasswordHash, szPassword, dwLength);
	tMessage.dwTick = tHashed.dwTick;
	tMessage.dwNonce = tHashed.dwNonce;
	GridHash(tMessage.abHash, &tHashed, sizeof(tHashed));
	BnConnectSend(58, &tMessage, SStrCopy(tMessage.szAccount, pszAccount, sizeof(tMessage.szAccount)) + offsetof(BNMSG3A, szAccount) + 1);
	return TRUE;
}

BOOL __fastcall BnSendCreateAccount(const char *pszAccount, const char *pszPassword)
{
	char szPassword[256];
	BNMSG3D tMessage;
	DWORD dwLength;

	SStrCopy(szPassword, pszPassword, sizeof(szPassword));
	dwLength = SStrLen(szPassword);
	CharLowerBuffA(szPassword, dwLength);
	GridHash(tMessage.abHash, szPassword, dwLength);
	BnConnectSend(61, &tMessage, SStrCopy(tMessage.szAccount, pszAccount, sizeof(tMessage.szAccount)) + offsetof(BNMSG3D, szAccount) + 1);
	return TRUE;
}

BOOL __fastcall BnSendChangePassword(const char *pszAccount, const char *pszOldPassword, const char *pszNewPassword)
{
	BNHASH3A tHashed;
	BNMSG31 tMessage;
	char szPassword[256];
	DWORD dwLength;

	SStrCopy(szPassword, pszOldPassword, sizeof(szPassword));
	dwLength = SStrLen(szPassword);
	CharLowerBuffA(szPassword, dwLength);
	tHashed.dwTick = GetTickCount();
	tHashed.dwNonce = gdwNonce;
	GridHash(tHashed.abPasswordHash, szPassword, dwLength);
	SStrCopy(szPassword, pszNewPassword, sizeof(szPassword));
	dwLength = SStrLen(szPassword);
	CharLowerBuffA(szPassword, dwLength);
	tMessage.dwTick = tHashed.dwTick;
	tMessage.dwNonce = tHashed.dwNonce;
	GridHash(tMessage.abOldHash, &tHashed, sizeof(tHashed));
	GridHash(tMessage.abNewHash, szPassword, dwLength);
	BnConnectSend(49, &tMessage, SStrCopy(tMessage.szAccount, pszAccount, sizeof(tMessage.szAccount)) + offsetof(BNMSG31, szAccount) + 1);
	return TRUE;
}

int __fastcall BnSendVersionResult(DWORD dwFirst, DWORD dwSecond, const char *pszText)
{
	BNMSG07 tMessage;
	int i;

	for (i = 0; i < (int)(sizeof(tMessage) / sizeof(DWORD)); i++)
		((DWORD *)&tMessage)[i] = 0;
	tMessage.dwPlatform = BN_PLATFORM;
	tMessage.dwProduct = BN_PRODUCT;
	tMessage.field_08 = BN_VERSION;
	tMessage.dwFirst = dwFirst;
	tMessage.dwSecond = dwSecond;
	SStrCopy(tMessage.szText, pszText, sizeof(tMessage.szText));
	ErrorManagerLog("%x %x, %d %d, %d %s\n", tMessage.dwPlatform, tMessage.dwProduct, tMessage.field_08, tMessage.dwFirst, tMessage.dwSecond, tMessage.szText);
	return BnConnectSend(7, &tMessage, strlen(tMessage.szText) + 1 + offsetof(BNMSG07, szText)) != 0;
}

BOOL __fastcall BnSendVersion(void)
{
	BNMSG06 tMessage;
	DWORD dwFirst;
	DWORD dwSecond;

	BnConnectClearMessage(7);
	BnDownloadSetVersionFile("");
	memset(&tMessage, 0, sizeof(tMessage));
	tMessage.dwPlatform = BN_PLATFORM;
	tMessage.dwProduct = BN_PRODUCT;
	tMessage.field_08 = BN_VERSION;
	BnConnectClearMessage(6);
	if (BnConnectSend(6, &tMessage, sizeof(tMessage)))
	{
		while (!BnDownloadHasVersionFile())
		{
			if (BnConnectIsHandled(7))
				break;
			if (BnConnectIsCancelled())
				return FALSE;
			Sleep(10);
		}
		BnDownloadClearPatchList(101);
		if (!BnConnectIsHandled(7))
		{
			char szText[256] = "";
			if (!BnDownloadCheckRevision(&dwFirst, &dwSecond, szText))
			{
				BnMessQueueSetReason(1);
				return FALSE;
			}
			BnDownloadSetPatchList((const BYTE *)"\0", 2);
			BnSendVersionResult(dwFirst, dwSecond, szText);
			BnConnectWaitMessage(7);
		}
	}
	return FALSE;
}

void __fastcall BnSendStoreRealmList(const BYTE *pbData, DWORD dwLength)
{
	BnSendFreeRealmList();
#line 412
	sgpbRealmList = (BYTE *)D2ALLOC2(dwLength);
	ErrorManagerLog("Storing Realm List.\n");
	memcpy(sgpbRealmList, pbData, dwLength);
}

void __fastcall BnSendStoreAdUrl(const BYTE *pbData, DWORD dwLength)
{
	if (sgpbAdUrl)
#line 439
		SMemFree(sgpbAdUrl, D2_THIS_FILE, __LINE__, 0);
#line 440
	sgpbAdUrl = (BYTE *)SMemAlloc(dwLength, D2_THIS_FILE, __LINE__, 0);
	memcpy(sgpbAdUrl, pbData, dwLength);
}

BYTE * __fastcall BnSendQueryAdUrl(DWORD dwId)
{
	BnConnectClearMessage(65);
	if (!BnConnectSend(65, &dwId, sizeof(dwId)))
	{
		ErrorManagerLog("Failed to query ad URL\n");
		return NULL;
	}
	BnConnectWaitMessage(65);
	if (!sgpbAdUrl)
		return NULL;
	return sgpbAdUrl + sizeof(DWORD);
}

void __fastcall BnSendFreeRealmList(void)
{
	if (sgpbRealmList)
	{
		ErrorManagerLog("Freeing Realm List.\n");
#line 455
		D2FREE2(sgpbRealmList);
	}
	sgpbRealmList = NULL;
}

BYTE *__fastcall BnSendRequestRealmList(void)
{
	BnConnectClearMessage(64);
	if (!BnConnectSend(64, NULL, 0))
	{
		ErrorManagerLog("Failed to send Realm List\n");
		return NULL;
	}
	BnConnectWaitMessage(64);
	return sgpbRealmList;
}

void __fastcall BnSendStoreChannelList(const BYTE *pbData, DWORD dwLength)
{
	BnSendFreeChannelList();
#line 525
	sgpb0B = (BYTE *)D2ALLOC2(dwLength);
	memcpy(sgpb0B, pbData, dwLength);
}

void __fastcall BnSendFreeChannelList(void)
{
	if (sgpb0B)
	{
#line 534
		D2FREE2(sgpb0B);
	}
	sgpb0B = NULL;
}

BYTE *__fastcall BnSendRequestChannelList(BOOL fClassic)
{
	DWORD dwFlags;

	dwFlags = 0;
	if (BnIsExpansion() && !fClassic)
		dwFlags |= 1;
	BnConnectClearMessage(11);
	BnConnectSend(11, &dwFlags, sizeof(dwFlags));
	BnConnectWaitMessage(11);
	return sgpb0B;
}

BOOL __fastcall BnSendJoinChannel(const char *pszChannel, BOOL fForced, BOOL fClassic)
{
	BNMSG0C tMessage;
	int i;

	for (i = 0; i < (int)(sizeof(tMessage) / sizeof(DWORD)); i++)
		((DWORD *)&tMessage)[i] = 0;
	if (pszChannel && *pszChannel)
	{
		tMessage.dwFlags = fForced ? 2 : 0;
		SStrCopy(tMessage.szChannel, pszChannel, sizeof(tMessage.szChannel));
	}
	else
	{
		tMessage.dwFlags = 1;
		if (BnIsExpansion() && !fClassic)
			tMessage.dwFlags |= 4;
		SStrCopy(tMessage.szChannel, "Diablo II", sizeof(tMessage.szChannel));
	}
	BnConnectSend(12, &tMessage, strlen(tMessage.szChannel) + 1 + offsetof(BNMSG0C, szChannel));
	return TRUE;
}

BOOL __fastcall BnSendEscape(BYTE *pbData, DWORD dwLength)
{
	BYTE *pb;

	for (pb = pbData; (DWORD)(pb - pbData) < dwLength; pb++)
	{
		if (pb - pbData == 127)
			return FALSE;
		if (*pb == 0)
		{
			SMemCopy(pb + 2, pb + 1, 128);
			dwLength++;
			*pb = 255;
			pb[1] = 1;
			pb++;
		}
		else if (*pb == 255)
		{
			SMemCopy(pb + 2, pb + 1, 128);
			dwLength++;
			*pb = 255;
			pb[1] = 255;
			pb++;
		}
	}
	return TRUE;
}

BOOL __fastcall BnSendEnterChat(const char *pszFirst, const char *pszSecond, DWORD dwUnused)
{
	DWORD dwProduct;

	dwProduct = BN_PRODUCT;
	BnConnectSend(11, &dwProduct, sizeof(dwProduct));
	char szTexts[512] = "";
	SStrCopy(szTexts, pszFirst, 256);
	SStrCopy(szTexts + strlen(szTexts) + 1, pszSecond, 256);
	return BnConnectSend(10, szTexts, strlen(szTexts) + strlen(szTexts + strlen(szTexts) + 1) + 2) != 0;
}

BOOL __fastcall BnSendLeaveChannel(void)
{
	return BnConnectSend(16, NULL, 0) != 0;
}

BOOL __fastcall BnSendChatLine(const char *pszLine)
{
	WCHAR wszLine[512];
	char szLine[512];
	DWORD dwLength;

	if (!pszLine || !strlen(pszLine))
		return FALSE;
	dwLength = SUniFromWindows1252(wszLine, pszLine, 511);
	if (!dwLength)
		return FALSE;
	wszLine[dwLength] = 0;
	if (SUniUtf16ToUtf8(szLine, 511, wszLine, 511, &dwLength, NULL))
		return FALSE;
	szLine[dwLength] = 0;
	return BnConnectSend(14, szLine, dwLength) != 0;
}

BOOL __fastcall BnSendAdvertisementRequest(void)
{
	BNMSG15 tMessage;

	tMessage.dwPlatform = BN_PLATFORM;
	tMessage.dwProduct = BN_PRODUCT;
	tMessage.dwLast = gdwLastAdId;
	tMessage.dwTime = time(NULL);
	BnConnectSend(21, &tMessage, sizeof(tMessage));
	return TRUE;
}

BOOL __fastcall BnSendForAdvertisement(const char *pszFile, const char *pszText)
{
	BNMSG21 tMessage;

	tMessage.dwPlatform = BN_PLATFORM;
	tMessage.dwProduct = BN_PRODUCT;
	tMessage.dwLast = gdwLastAdId;
	tMessage.szTexts[0] = 0;
	tMessage.szTexts[1] = 0;
	BnConnectSend(33, &tMessage, offsetof(BNMSG21, szTexts) + 2);
	return TRUE;
}

BOOL __fastcall BnSendCreateGame(const char *pszFirst, const char *pszSecond, const char *pszThird, DWORD dwFourth)
{
	BNMSG1C tMessage;
	char *pszText;
	int nLength;

	tMessage.dwSecondGiven = 0;
	tMessage.field_04 = 0;
	tMessage.field_08 = dwFourth;
	tMessage.field_0c = 0;
	tMessage.field_10 = 0;
	if (!pszFirst)
		pszFirst = "";
	if (!pszSecond)
		pszSecond = "";
	if (!pszThird)
		pszThird = "";
	if (*pszSecond)
		tMessage.dwSecondGiven = 1;
	pszText = tMessage.szTexts + SStrCopy(tMessage.szTexts, pszFirst, 256) + 1;
	pszText += SStrCopy(pszText, pszSecond, 256) + 1;
	nLength = SStrCopy(pszText, pszThird, 256) + (pszText - tMessage.szTexts) + offsetof(BNMSG1C, szTexts) + 1;
	BnConnectSend(28, &tMessage, nLength);
	return TRUE;
}

BOOL __fastcall BnSendBareMessage(void)
{
	BnConnectSend(2, NULL, 0);
	return TRUE;
}

BOOL __fastcall BnSendLeaveGame(void)
{
	BnConnectSend(31, NULL, 0);
	return TRUE;
}

BOOL __fastcall BnSendGetCreateGameResult(DWORD *pdwResult)
{
	*pdwResult = BnConnectGetResult(28);
	return BnConnectIsHandled(28);
}

void __fastcall BnSendStoreGameList(const BYTE *pbData, DWORD dwLength)
{
	BnSendFreeGameList();
#line 840
	sgpb09 = (BYTE *)D2ALLOC2(dwLength);
	memcpy(sgpb09, pbData, dwLength);
}

void __fastcall BnSendFreeGameList(void)
{
	if (sgpb09)
	{
#line 908
		D2FREE2(sgpb09);
	}
	sgpb09 = NULL;
}

BYTE *__fastcall BnSendRequestGameList(const char *pszFirst, const char *pszSecond, DWORD dwUnused1, DWORD dwUnused2)
{
	BNMSG09 tMessage;
	char *pszText;
	DWORD dwLength;

	tMessage.field_00 = 0;
	tMessage.field_04 = 0;
	tMessage.field_08 = 0;
	tMessage.field_0c = 25;
	if (pszFirst)
		pszText = tMessage.szTexts + SStrCopy(tMessage.szTexts, pszFirst, 256) + 1;
	else
		pszText = tMessage.szTexts + SStrCopy(tMessage.szTexts, "", 256) + 1;
	if (pszSecond)
		pszText += SStrCopy(pszText, pszSecond, 256) + 1;
	else
		pszText += SStrCopy(pszText, "", 256) + 1;
	dwLength = SStrCopy(pszText, "", 256) + (pszText - tMessage.szTexts) + offsetof(BNMSG09, szTexts) + 1;
	BnConnectClearMessage(9);
	BnConnectSend(9, &tMessage, dwLength);
	BnConnectWaitMessage(9);
	return sgpb09;
}

BOOL __fastcall BnSendProductAndTwoTexts(const char *pszFirst, const char *pszSecond)
{
	BNMSG22 tMessage;
	char *pszText;
	int nLength;

	tMessage.dwProduct = BN_PRODUCT;
	tMessage.field_04 = BN_VERSION;
	pszText = tMessage.szTexts + SStrCopy(tMessage.szTexts, pszFirst, 256) + 1;
	nLength = SStrCopy(pszText, pszSecond, 256) + (pszText - tMessage.szTexts) + offsetof(BNMSG22, szTexts) + 1;
	BnConnectSend(34, &tMessage, nLength);
	return TRUE;
}

void __fastcall BnSendFreeRealmLogon(void)
{
	if (sgptReply35)
	{
#line 980
		D2FREE2(sgptReply35);
	}
	sgptReply35 = NULL;
}

void __fastcall BnSendStoreRealmLogon(const BYTE *pbData, DWORD dwLength)
{
	BnSendFreeRealmLogon();
#line 989
	sgptReply35 = (BNREPLY35 *)D2ALLOC2(dwLength + sizeof(DWORD));
	sgptReply35->dwLength = dwLength;
	memcpy(sgptReply35->abData, pbData, dwLength);
	if (dwLength != 8 && dwLength >= 72)
	{
		BNREPLY35 *ptReply = sgptReply35;
		ptReply->dwRealmPort = ntohs((u_short)ptReply->dwRealmPort);
	}
}

BNREPLY35 *__fastcall BnSendRequestRealmLogon(const char *pszRealm, const char *pszSecond)
{
	BNHASH35 tHashed;
	BNMSG35 tMessage;
	DWORD dwLength;

	if (!pszRealm)
		return NULL;
	tHashed.dwCount = ++sgdwRealmLogons;
	tHashed.dwNonce = gdwNonce;
	GridHash(tHashed.abSecondHash, pszSecond, strlen(pszSecond));
	tMessage.dwCount = sgdwRealmLogons;
	GridHash(tMessage.abHash, &tHashed, sizeof(tHashed));
	dwLength = SStrCopy(tMessage.szRealm, pszRealm, sizeof(tMessage.szRealm)) + 1;
	BnConnectClearMessage(62);
	dwLength += offsetof(BNMSG35, szRealm);
	if (!BnConnectSend(62, &tMessage, dwLength))
		return NULL;
	BnConnectWaitMessage(62);
	return sgptReply35;
}

int __fastcall BnSendLocaleAndTime(void)
{
	SYSTEMTIME tLocal;
	SYSTEMTIME tSystem;
	BNMSG12 tMessage;
	TIME_ZONE_INFORMATION tZone;
	char *pszText;
	int i, nLength;

	for (i = 0; i < (int)(sizeof(tZone) / sizeof(DWORD)); i++)
		((DWORD *)&tZone)[i] = 0;
	GetTimeZoneInformation(&tZone);
	GetSystemTime(&tSystem);
	GetLocalTime(&tLocal);
	SystemTimeToFileTime(&tSystem, &tMessage.tSystemTime);
	SystemTimeToFileTime(&tLocal, &tMessage.tLocalTime);
	tMessage.lBias = tZone.Bias;
	tMessage.dwSystemLcid = GetSystemDefaultLCID();
	tMessage.dwUserLcid = GetUserDefaultLCID();
	tMessage.dwUserLangId = GetUserDefaultLangID();
	tMessage.szTexts[0] = 0;
	GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SABBREVLANGNAME, tMessage.szTexts, 64);
	pszText = tMessage.szTexts + strlen(tMessage.szTexts) + 1;
	GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_ICOUNTRY, pszText, 64);
	pszText += strlen(pszText) + 1;
	GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SABBREVCTRYNAME, pszText, 64);
	pszText += strlen(pszText) + 1;
	GetLocaleInfoA(LOCALE_USER_DEFAULT, LOCALE_SENGCOUNTRY, pszText, 64);
	nLength = strlen(pszText) + (pszText - tMessage.szTexts) + offsetof(BNMSG12, szTexts) + 1;
	return BnConnectSend(18, &tMessage, nLength);
}

BOOL __fastcall BnSendDwordAndFlag(DWORD dwFirst, BOOL fSecond)
{
	BNMSG16 tMessage;

	tMessage.dwFirst = dwFirst;
	tMessage.fSecond = fSecond != 0;
	BnConnectSend(22, &tMessage, sizeof(tMessage));
	return TRUE;
}

int __fastcall BnSendWriteUserData(const char *pszSubject, DWORD dwCount, const char **ppszKeys, const char **ppszValues)
{
	BNMSG27 *ptMessage;
	char *pszText;
	DWORD dwSize;
	DWORD i;
	int nSent;

	dwSize = SStrLen(pszSubject) + 1;
	for (i = 0; i < dwCount; i++)
	{
		dwSize += SStrLen(ppszKeys[i]) + 1;
		dwSize += SStrLen(ppszValues[i]) + 1;
	}
#line 1254
	ptMessage = (BNMSG27 *)D2ALLOC2(dwSize + offsetof(BNMSG27, szTexts));
	ptMessage->dwOne = 1;
	ptMessage->dwCount = dwCount;
	pszText = ptMessage->szTexts;
	pszText += SStrCopy(pszText, pszSubject, 2147483647) + 1;
	for (i = 0; i < dwCount; i++)
		pszText += SStrCopy(pszText, ppszKeys[i], 2147483647) + 1;
	for (i = 0; i < dwCount; i++)
		pszText += SStrCopy(pszText, ppszValues[i], 2147483647) + 1;
	BnConnectClearMessage(39);
	nSent = BnConnectSend(39, ptMessage, pszText - (char *)ptMessage);
#line 1279
	D2FREE2(ptMessage);
	return nSent;
}

void __fastcall BnSendStoreUserData(const BYTE *pbData, DWORD dwLength)
{
	if (sgpb26)
	{
#line 1291
		D2FREE2(sgpb26);
	}
#line 1292
	sgpb26 = (BYTE *)D2ALLOC2(dwLength);
	memcpy(sgpb26, pbData, dwLength);
}

BOOL __fastcall BnSendReadUserData(const char *pszSubject, DWORD dwCount, DWORD dwId, const char **ppszKeys)
{
	BNMSG26 *ptMessage;
	char *pszText;
	DWORD dwSize;
	DWORD i;
	int nSent;

	dwSize = SStrLen(pszSubject) + 1;
	for (i = 0; i < dwCount; i++)
		dwSize += SStrLen(ppszKeys[i]) + 1;
#line 1317
	ptMessage = (BNMSG26 *)D2ALLOC2(dwSize + offsetof(BNMSG26, szTexts));
	ptMessage->dwOne = 1;
	ptMessage->dwCount = dwCount;
	ptMessage->dwId = dwId;
	pszText = ptMessage->szTexts;
	pszText += SStrCopy(pszText, pszSubject, 2147483647) + 1;
	for (i = 0; i < dwCount; i++)
		pszText += SStrCopy(pszText, ppszKeys[i], 2147483647) + 1;
	BnConnectClearMessage(38);
	nSent = BnConnectSend(38, ptMessage, pszText - (char *)ptMessage);
#line 1340
	D2FREE2(ptMessage);
	return nSent != 0;
}

BOOL __fastcall BattleReadUserData(DWORD dwCount, DWORD dwId, char **ppszValues, DWORD *pdwSizes)
{
	BNMSG26 *ptReply;
	const char *pszText;
	DWORD i;

	if (!BnConnectIsHandled(38))
		return FALSE;
	ptReply = (BNMSG26 *)sgpb26;
	if (!ptReply || ptReply->dwOne != 1 || ptReply->dwCount != dwCount || ptReply->dwId != dwId)
	{
		BnConnectDebugPrint("BattleReadUserData: Invalid response from server");
		return FALSE;
	}
	pszText = ptReply->szTexts;
	for (i = 0; i < dwCount; i++)
	{
		if (*pszText)
		{
			strncpy(ppszValues[i], pszText, pdwSizes[i]);
			ppszValues[i][pdwSizes[i]] = 0;
		}
		else
			ppszValues[i][0] = 0;
		pszText += SStrLen(pszText) + 1;
	}
	return TRUE;
}

#define MAXSTRINGLENGTH	256

BOOL __fastcall BnSendEmail(const char *szEmail)
{
	DWORD len;

#line 1400
	D2ASSERT(szEmail);
	len = SStrLen(szEmail) + 1;
#line 1406
	D2ASSERT(len <= MAXSTRINGLENGTH);
	return BnConnectSend(89, szEmail, len) != 0;
}

BOOL __fastcall BnSendResetPassword(const char *szAccountName, const char *szEmail)
{
	char szTexts[512];
	DWORD len;
	DWORD emailLen;

#line 1425
	D2ASSERT(szAccountName);
	D2ASSERT(szAccountName[0]);
	if (!szEmail || !szEmail[0])
		return FALSE;
	len = SStrLen(szAccountName) + 1;
#line 1434
	D2ASSERT(len <= MAXSTRINGLENGTH);
	memcpy(szTexts, szAccountName, len);
	emailLen = SStrLen(szEmail) + 1;
#line 1444
	D2ASSERT(emailLen <= MAXSTRINGLENGTH);
	memcpy(szTexts + len, szEmail, emailLen);
	return BnConnectSend(90, szTexts, len + emailLen) != 0;
}

BOOL __fastcall BnSendChangeEmail(const char *szAccountName, const char *szOldEmail, const char *szNewEmail)
{
	char szTexts[768];
	char *pszText;
	DWORD len;
	DWORD oldEmailLen;
	DWORD newEmailLen;

#line 1464
	D2ASSERT(szAccountName);
	D2ASSERT(szAccountName[0]);
	if (!szOldEmail || !szOldEmail[0] || !szNewEmail || !szNewEmail[0])
		return FALSE;
	len = SStrLen(szAccountName) + 1;
#line 1475
	D2ASSERT(len <= MAXSTRINGLENGTH);
	if (len > MAXSTRINGLENGTH)
		len = MAXSTRINGLENGTH;
	memcpy(szTexts, szAccountName, len);
	pszText = szTexts + len;
	oldEmailLen = SStrLen(szOldEmail) + 1;
#line 1486
	D2ASSERT(oldEmailLen <= MAXSTRINGLENGTH);
	if (oldEmailLen > MAXSTRINGLENGTH)
		oldEmailLen = MAXSTRINGLENGTH;
	memcpy(pszText, szOldEmail, oldEmailLen);
	pszText += oldEmailLen;
	newEmailLen = SStrLen(szNewEmail) + 1;
#line 1497
	D2ASSERT(newEmailLen <= MAXSTRINGLENGTH);
	if (newEmailLen > MAXSTRINGLENGTH)
		newEmailLen = MAXSTRINGLENGTH;
	memcpy(pszText, szNewEmail, newEmailLen);
	return BnConnectSend(91, szTexts, newEmailLen + oldEmailLen + len) != 0;
}

BOOL __fastcall BnSendCrashReport(void)
{
	int nLength;
	BYTE abReport[1500];

	nLength = sizeof(abReport);
	if (!ErrorManagerGetCrashes(abReport, &nLength))
		return FALSE;
	return BnConnectSend(93, abReport, nLength);
}
