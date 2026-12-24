#include "Bnclient.h"
#include "FogImports.h"
#include "StormImports.h"
#include "BnConnect.h"

static DWORD sgdwLoginResult = 255;

DWORD sgdwChangePasswordResult = 0;
BNMESSAGEDWORDS sgadwResult = { 0 };
DWORD sgdwCDKeyReplyCode = 0;
DWORD sgdwCreateAccountResult = 0;
BNMESSAGEDWORDS sgafHandled = { 0 };
BNNAME sgszCDKeyText = { 0 };
BOOL sgfCancelled = 0;
DWORD gdwLastAdId = 0;

int __fastcall BnConnectDeframe(BYTE *pbBuffer, int nLength)
{
	BYTE *pbCur;
	WORD wSize;
	int nLeft;

	pbCur = pbBuffer;
	for (;;)
	{
		while (*pbCur != 255 && pbCur - pbBuffer < nLength)
			pbCur++;
		wSize = ((BNHEADER *)pbCur)->wLength;
		nLeft = pbBuffer - pbCur + nLength;
		if ((DWORD)nLeft < sizeof(BNHEADER) || nLeft < (int)wSize)
			break;
		BnConnectDispatch(((BNHEADER *)pbCur)->bMessage, pbCur + sizeof(BNHEADER), wSize - sizeof(BNHEADER));
		pbCur += wSize;
	}
	nLeft = pbBuffer - pbCur + nLength;
	memcpy(pbBuffer, pbCur, nLeft);
	return nLeft;
}

DWORD WINAPI BnConnectPump(LPVOID pArg)
{
	BYTE abBuffer[8196];
	DWORD dwResult;
	DWORD dwLast;
	DWORD dwNow;
	int nFill;
	int nRead;
	BOOL fReadable;

	dwResult = 1;
	if (sglPumps)
		return dwResult;
	InterlockedIncrement(&sglPumps);
	while (!sgfAbort && !sgfConnected)
		Sleep(10);
	dwLast = GetTickCount();
	nFill = 0;
	while (1)
	{
		if (!sgptConnection || sgfAbort || sgptConnection->fClosing)
			break;
		fReadable = FogSafesockCanRead(sgptConnection);
		if (!sgptConnection || sgfAbort || sgptConnection->fClosing)
			break;
		if (fReadable)
		{
			nRead = FogSafesockRecv(sgptConnection, (char *)abBuffer + nFill, 8192 - nFill);
			if (nRead <= 0)
			{
				BnConnectSetCancelled();
				dwResult = 0;
				break;
			}
			nFill = BnConnectDeframe(abBuffer, nRead + nFill);
		}
		dwNow = GetTickCount();
		if (dwNow - dwLast >= 180000)
		{
			BnConnectSendMessage(0, NULL, 0);
			dwLast = dwNow;
		}
	}
	InterlockedDecrement(&sglPumps);
	return dwResult;
}

BOOL __fastcall BnConnectGetPeerName(SOCKADDR *ptAddress, int *pnLength)
{
	if (sgptConnection)
		return FogSafesockGetPeerName(sgptConnection, ptAddress, pnLength);
	return FALSE;
}

int __fastcall BnConnectZero(void)
{
	return BN_VERSION;
}

BOOL __fastcall BnConnectIsConnected(void)
{
	BNERRINFO tReason;

	BnMessQueuePeekReason(&tReason);
	if (!BnConnectIsCancelled() && !tReason.dwReason && sgptConnection)
		return TRUE;
	return FALSE;
}

void __cdecl BnConnectDebugPrint(const char *pszFormat, ...)
{
}

BOOL __fastcall BnConnectSetCancelled(void)
{
	return sgfCancelled = TRUE;
}

BOOL __fastcall BnConnectIsCancelled(void)
{
	return sgfCancelled;
}

DWORD __fastcall BnConnectGetLoginResult(void)
{
	return sgdwLoginResult;
}

char * __fastcall BnConnectGetCDKeyText(void)
{
	return sgszCDKeyText;
}

DWORD __fastcall BnConnectGetCreateAccountResult(void)
{
	return sgdwCreateAccountResult;
}

DWORD __fastcall BnConnectGetChangePasswordResult(void)
{
	return sgdwChangePasswordResult;
}

BOOL __fastcall BnConnectReset(void)
{
	int i;

	for (i = 0; i < NUM_BNMESSAGES; i++)
		sgadwResult[i] = 0;
	for (i = 0; i < NUM_BNMESSAGES; i++)
		sgafHandled[i] = 0;
	sgdwLoginResult = 255;
	sgfCancelled = FALSE;
	BnMessQueueForceReason(0);
	return TRUE;
}

BOOL __fastcall BnConnectWaitMessage(BYTE bMessage)
{
	DWORD dwStart;
	DWORD *pdwHandled;

	dwStart = GetTickCount();
	pdwHandled = &sgafHandled[bMessage];
	while (!*pdwHandled)
	{
		if (sgfCancelled)
		{
			BnMessQueueSetReason(18);
			return FALSE;
		}
		if (GetTickCount() - dwStart > 45000)
		{
			BnMessQueueSetReason(17);
			return FALSE;
		}
		Sleep(10);
	}
	return TRUE;
}

BOOL __fastcall BnConnectIsHandled(BYTE bMessage)
{
	return sgafHandled[bMessage];
}

void __fastcall BnConnectClearMessage(BYTE bMessage)
{
	sgafHandled[bMessage] = 0;
	sgadwResult[bMessage] = 0;
}

DWORD __fastcall BnConnectGetResult(BYTE bMessage)
{
	return sgadwResult[bMessage];
}

void __fastcall BnConnectSetResult(BYTE bMessage, DWORD dwResult)
{
	sgadwResult[bMessage] = dwResult;
}

BOOL __fastcall BnConnectOnKeepalive(BYTE *pbData, DWORD dwLength)
{
	return TRUE;
}

BOOL __fastcall BnConnectOnKeepResult(BYTE *pbData, DWORD dwLength)
{
	sgadwResult[42] = *(DWORD *)pbData;
	return TRUE;
}

BOOL __fastcall BnConnectOnCreateAccountReply(BYTE *pbData, DWORD dwLength)
{
	sgdwCreateAccountResult = *(DWORD *)pbData;
	sgadwResult[61] = TRUE;
	return TRUE;
}

BOOL __fastcall BnConnectOnChangePasswordReply(BYTE *pbData, DWORD dwLength)
{
	sgdwChangePasswordResult = *(DWORD *)pbData;
	sgadwResult[49] = TRUE;
	if (!sgdwChangePasswordResult)
		BnMessQueueSetReason(14);
	return TRUE;
}

BOOL __fastcall BDClientId(BYTE *pbData, DWORD dwLength)
{
	DWORD *pdwData = (DWORD *)pbData;
	DWORD dwId, dwAuthority, dwToken;

	if (!pbData || dwLength < 16)
	{
		BnclientLogPrintf("ERROR BDClientId: invalid response");
		return FALSE;
	}
	dwAuthority = pdwData[1];
	dwId = pdwData[2];
	dwToken = pdwData[3];
	StormSRegSaveValue("Configuration", "Registration Version", 2, pdwData[0]);
	StormSRegSaveValue("Configuration", "Registration Authority", 2, dwAuthority);
	StormSRegSaveValue("Configuration", "Client ID", 2, dwId);
	StormSRegSaveValue("Configuration", "Client Token", 2, dwToken);
	BnclientLogControl(2, 4);
	BnclientLogPrintf("client acknowledged");
	BnclientLogControl(2, -4);
	return TRUE;
}

BOOL __fastcall BnConnectOnKeepNonce(BYTE *pbData, DWORD dwLength)
{
	BnMessQueueSetNonce(*(DWORD *)pbData);
	return TRUE;
}

BOOL __fastcall BnConnectOnCreateGameReply(BYTE *pbData, DWORD dwLength)
{
	if (!*(DWORD *)pbData)
		sgadwResult[28] = TRUE;
	return TRUE;
}

BOOL __fastcall BnConnectOnLogonAcknowledged(BYTE *pbData, DWORD dwLength)
{
	BnMessQueueSetNonce(((DWORD *)pbData)[1]);
	BnclientLogControl(2, 4);
	BnclientLogPrintf("logon acknowledged");
	BnclientLogControl(2, -4);
	return TRUE;
}

BOOL __fastcall BnConnectOnKeepZeroFlag(BYTE *pbData, DWORD dwLength)
{
	sgdwLoginResult = *(DWORD *)pbData == 0;
	return TRUE;
}

BOOL __fastcall BnConnectOnLoginReply(BYTE *pbData, DWORD dwLength)
{
	DWORD dwResult = *(DWORD *)pbData;

	sgdwLoginResult = dwResult;
	switch (dwResult)
	{
	case 0:
		break;
	case 1:
		BnMessQueueSetReason(13);
		break;
	case 2:
		BnMessQueueSetReason(14);
		break;
	case 3:
		BnMessQueueSetReason(15);
		break;
	default:
		BnMessQueueSetReason(18);
		break;
	}
	return TRUE;
}

BOOL __fastcall BnConnectOnVersionVerdict(BYTE *pbData, DWORD dwLength)
{
	FILETIME tNone;
	DWORD dwResult = *(DWORD *)pbData;
	BYTE *pbList;
	DWORD dwList;

	StormSRegSaveData("Patch", "Patches", 130, "", 1);
	if (dwResult == 1)
	{
		pbList = pbData + sizeof(DWORD);
		dwList = dwLength - sizeof(DWORD);
		BnDownloadSetPatchList(pbList, dwList);
		StormSRegSaveData("Patch", "Patches", 130, pbList, dwList);
		tNone.dwLowDateTime = 0;
		tNone.dwHighDateTime = 0;
		BnDownloadFile(BNDL_PATCH, 2, 0, 0, &tNone, (const char *)pbList, NULL);
		sgadwResult[7] = FALSE;
		BnclientLogPrintf("downloading upgrade");
		return TRUE;
	}
	if (dwResult == 2)
	{
		sgadwResult[7] = TRUE;
		BnclientLogPrintf("user has latest version");
		return TRUE;
	}
	if (dwResult == 3)
	{
		BnMessQueueSetReason(1);
		sgadwResult[7] = FALSE;
		BnclientLogPrintf("User must reinstall and patch");
		return TRUE;
	}
	BnMessQueueSetReason(1);
	sgadwResult[7] = FALSE;
	BnclientLogPrintf("user has unknown version");
	return TRUE;
}

BOOL __fastcall BnConnectOnVersionFile(BYTE *pbData, DWORD dwLength)
{
	char *pszFile = (char *)pbData + 8;

	if (strlen(pszFile) + 1 + 8 < dwLength)
		BnDownloadSetVersionText(pszFile + strlen(pszFile) + 1);
	BnDownloadFile(BNDL_VERSION, 3, 0, 0, (const FILETIME *)pbData, pszFile, NULL);
	return TRUE;
}

BOOL __fastcall BnConnectOnEcho(BYTE *pbData, DWORD dwLength)
{
	BnConnectSend(37, pbData, dwLength);
	return TRUE;
}

BOOL __fastcall BnConnectOnCDKeyReply(BYTE *pbData, DWORD dwLength)
{
	DWORD dwResult = *(DWORD *)pbData;

	sgszCDKeyText[0] = 0;
	sgdwCDKeyReplyCode = dwResult;
	sgadwResult[66] = FALSE;
	switch (dwResult)
	{
	case 0:
		sgadwResult[66] = TRUE;
		break;
	case 3:
		BnMessQueueForceReason(3);
		break;
	case 6:
		BnMessQueueForceReason(5);
		break;
	case 5:
		BnMessQueueForceReason(4);
		break;
	case 4:
		BnMessQueueForceReason(6);
		StormSStrCopy(sgszCDKeyText, pbData + sizeof(DWORD), sizeof(sgszCDKeyText));
		BnMessQueueSetInfo(sgszCDKeyText);
		break;
	}
	return TRUE;
}

BOOL __fastcall BnConnectOnServerList(BYTE *pbData, DWORD dwLength)
{
	StormSRegSaveString("Configuration", "Server List", 2, (const char *)pbData + sizeof(DWORD));
	return TRUE;
}

BOOL __fastcall BnConnectOnChannelList(BYTE *pbData, DWORD dwLength)
{
	BnSendStoreChannelList(pbData, dwLength);
	return TRUE;
}

BOOL __fastcall BnConnectOnGameList(BYTE *pbData, DWORD dwLength)
{
	BnSendStoreGameList(pbData, dwLength);
	return TRUE;
}

BOOL __fastcall BnConnectOnNothingSecond(BYTE *pbData, DWORD dwLength)
{
	return TRUE;
}

BOOL __fastcall BnConnectOnEnterChatReply(BYTE *pbData, DWORD dwLength)
{
	BnMessQueueAddText(2, (const char *)pbData);
	BnConnectSetName((const char *)pbData);
	return TRUE;
}

BOOL __fastcall BnConnectOnFileReply(BYTE *pbData, DWORD dwLength)
{
	DWORD dwKind = *(DWORD *)pbData;
	const FILETIME *ptTime = (const FILETIME *)(pbData + 8);
	const char *pszFile = (const char *)(ptTime + 1);
	DWORD dwFlags;

	if (dwKind == BNDL_EXTRAWORK || dwKind == BNDL_EXTRAWORKALWAYS)
		dwFlags = 2;
	else
		dwFlags = 4;
	BnDownloadFile(dwKind, dwFlags | 1, 0, 0, ptTime, pszFile, NULL);
	return TRUE;
}

BOOL __fastcall BnConnectOnAdvertisement(BYTE *pbData, DWORD dwLength)
{
	DWORD dwId = *(DWORD *)pbData;
	const FILETIME *ptTime;
	char *pszFirst;
	char *pszSecond;

	if (dwLength >= 17 && dwId != gdwLastAdId)
	{
		ptTime = (const FILETIME *)(pbData + 8);
		pszFirst = (char *)(ptTime + 1);
		gdwLastAdId = dwId;
		pszSecond = pszFirst + strlen(pszFirst) + 1;
		if (*pszFirst && *pszSecond)
			BnDownloadFile(BNDL_AD, 5, dwId, ((DWORD *)pbData)[1], ptTime, pszFirst, pszSecond);
	}
	return TRUE;
}

BOOL __fastcall BnConnectOnRealmList(BYTE *pbData, DWORD dwLength)
{
	BnSendStoreRealmList(pbData, dwLength);
	return TRUE;
}

BOOL __fastcall BnConnectOnAdUrl(BYTE *pbData, DWORD dwLength)
{
	BnSendStoreAdUrl(pbData, dwLength);
	return TRUE;
}

BOOL __fastcall BnConnectOnRealmLogonReply(BYTE *pbData, DWORD dwLength)
{
	BnSendStoreRealmLogon(pbData, dwLength);
	return TRUE;
}

BOOL __fastcall BnConnectOnCharacterList(BYTE *pbData, DWORD dwLength)
{
	BnSendStoreCharacterList(pbData, dwLength);
	return TRUE;
}

BOOL __fastcall BnConnectOnUserData(BYTE *pbData, DWORD dwLength)
{
	BnSendStoreUserData(pbData, dwLength);
	return TRUE;
}

struct BNAUTHINFO
{
	DWORD		dwLogonType;
	DWORD		dwServerToken;
	DWORD		dwUdpValue;
	FILETIME	tTime;
	char		szFile[1];
};

static inline BOOL BnConnectHasStrings(const BYTE *pbData, DWORD dwLength, DWORD dwOffset, int nStrings)
{
	int nNulls;
	DWORD i;

	if (dwLength < dwOffset + nStrings)
		return FALSE;
	if (pbData[dwLength - 1])
		return FALSE;
	nNulls = 0;
	for (i = dwOffset; i < dwLength - 1; i++)
	{
		if (!pbData[i])
			nNulls++;
	}
	if (nNulls != nStrings - 1)
		return FALSE;
	return TRUE;
}

BOOL __fastcall BnConnectOnAuthInfo(BYTE *pbData, DWORD dwLength)
{
	BNAUTHINFO *ptInfo = (BNAUTHINFO *)pbData;
	FILETIME tTime;
	DWORD dwLogonType;
	DWORD dwServerToken;
	char *pszFile;
	char *pszFormula;

	if (!BnConnectHasStrings(pbData, dwLength, offsetof(BNAUTHINFO, szFile), 2))
	{
		BnConnectDebugPrint("INVALID: AuthInfo");
		return FALSE;
	}
	dwLogonType = ptInfo->dwLogonType;
	dwServerToken = ptInfo->dwServerToken;
	tTime = ptInfo->tTime;
	pszFile = ptInfo->szFile;
	pszFormula = pszFile + StormSStrLen(pszFile) + 1;
	BnMessQueueSetNonce(dwServerToken);
	BnMessQueueSetLogonType(dwLogonType);
	BnDownloadSetVersionText(pszFormula);
	BnDownloadSetVersionFile("");
	BnDownloadFile(BNDL_VERSION, 3, 0, 0, &tTime, pszFile, NULL);
	return TRUE;
}

BOOL __fastcall BnConnectOnAuthCheck(BYTE *pbData, DWORD dwLength)
{
	FILETIME tNone;
	char szList[256];
	DWORD dwResult;
	char *pszInfo;
	DWORD dwList;

	if (!BnConnectHasStrings(pbData, dwLength, sizeof(DWORD), 1))
	{
		BnConnectDebugPrint("INVALID: AuthCheck");
		return FALSE;
	}
	dwResult = *(DWORD *)pbData;
	pszInfo = (char *)pbData + sizeof(DWORD);
	sgszCDKeyText[0] = 0;
	sgadwResult[66] = FALSE;
	StormSRegSaveData("Patch", "Patches", 130, "", 1);
	switch (dwResult & 65295)
	{
	case 0:
		sgadwResult[66] = TRUE;
		sgadwResult[81] = TRUE;
		BnConnectDebugPrint("User has latest version and a valid cdkey");
		break;
	case 256:
		dwList = StormSStrCopy(szList, pszInfo, sizeof(szList) - 2) + 1;
		szList[dwList++] = 0;
		BnDownloadSetPatchList((const BYTE *)szList, dwList);
		StormSRegSaveData("Patch", "Patches", 130, szList, dwList);
		tNone.dwLowDateTime = 0;
		tNone.dwHighDateTime = 0;
		BnDownloadFile(BNDL_PATCH, 2, 0, 0, &tNone, szList, NULL);
		sgadwResult[81] = FALSE;
		BnConnectDebugPrint("Downloading Upgrade");
		break;
	case 257:
		BnMessQueueSetReason(1);
		sgadwResult[81] = FALSE;
		BnConnectDebugPrint("User has unknown version");
		break;
	case 258:
		BnMessQueueSetReason(1);
		sgadwResult[81] = FALSE;
		BnConnectDebugPrint("User must revert to an older version");
		break;
	case 512:
		BnMessQueueForceReason((dwResult & 240) ? 7 : 3);
		BnConnectDebugPrint("User has an invalid cdkey (%d)", dwResult >> 4 & 15);
		break;
	case 513:
		BnMessQueueForceReason((dwResult & 240) ? 10 : 6);
		StormSStrCopy(sgszCDKeyText, pszInfo, sizeof(sgszCDKeyText));
		BnMessQueueSetInfo(sgszCDKeyText);
		BnConnectDebugPrint("CD Key is in use by %s (%d)", sgszCDKeyText, dwResult >> 4 & 15);
		break;
	case 514:
		BnMessQueueForceReason((dwResult & 240) ? 8 : 4);
		BnConnectDebugPrint("CD Key is disabled (%d)", dwResult >> 4 & 15);
		break;
	case 515:
		BnMessQueueForceReason((dwResult & 240) ? 9 : 5);
		BnConnectDebugPrint("CD Key is for another product (%d)", dwResult >> 4 & 15);
		break;
	}
	return TRUE;
}

BOOL __fastcall BnConnectOnAuthAccountCreate(BYTE *pbData, DWORD dwLength)
{
	if (dwLength < sizeof(DWORD))
	{
		BnConnectDebugPrint("INVALID: AuthAccountCreate");
		return FALSE;
	}
	switch (*(DWORD *)pbData)
	{
	case 0:
		sgdwCreateAccountResult = 0;
		BnConnectDebugPrint("Account created");
		break;
	case 4:
		sgdwCreateAccountResult = 4;
		BnConnectDebugPrint("Create failed: Name is in use");
		break;
	case 7:
		sgdwCreateAccountResult = 1;
		BnConnectDebugPrint("Create failed: Name blank");
		break;
	case 8:
		sgdwCreateAccountResult = 2;
		BnConnectDebugPrint("Create failed: Name contains bad characters");
		break;
	case 9:
		sgdwCreateAccountResult = 3;
		BnConnectDebugPrint("Create failed: Name contains bad words");
		break;
	case 10:
		sgdwCreateAccountResult = 6;
		BnConnectDebugPrint("Create failed: Name doesn't have alpha characters");
		break;
	case 11:
		sgdwCreateAccountResult = 7;
		BnConnectDebugPrint("Create failed: Name contains adjacent punctuation");
		break;
	case 12:
		sgdwCreateAccountResult = 8;
		BnConnectDebugPrint("Create failed: Name contains too much punctuation");
		break;
	default:
		sgdwCreateAccountResult = 4;
		BnConnectDebugPrint("Create failed: unknown result");
		break;
	}
	sgadwResult[82] = TRUE;
	return TRUE;
}

BOOL __fastcall BnConnectOnAuthAccountLogon(BYTE *pbData, DWORD dwLength)
{
	if (dwLength < 68)
	{
		BnConnectDebugPrint("INVALID: AuthAccountLogon");
		return FALSE;
	}
	switch (*(DWORD *)pbData)
	{
	case 0:
		BnConnectDebugPrint("Logon requires proof");
		return BnAuthLogonProof(pbData + 4, pbData + 36);
	case 1:
		BnConnectDebugPrint("Logon failed: Account unknown");
		BnMessQueueSetReason(13);
		sgdwLoginResult = 1;
		break;
	case 5:
		BnConnectDebugPrint("Logon requires upgrade");
		if (!BnAuthUpgrade(TRUE))
		{
			BnMessQueueSetReason(18);
			return FALSE;
		}
		break;
	default:
		BnConnectDebugPrint("Logon failed: Unknown result");
		BnMessQueueSetReason(18);
		return FALSE;
	}
	return TRUE;
}

BOOL __fastcall BnConnectOnAuthAccountLogonProof(BYTE *pbData, DWORD dwLength)
{
	if (dwLength < 24)
	{
		BnConnectDebugPrint("INVALID: AuthAccountLogonProof");
		return FALSE;
	}
	switch (*(DWORD *)pbData)
	{
	case 0:
		if (BnAuthCheckServerProof(pbData + 4))
		{
			BnConnectDebugPrint("Logon Proof success");
			sgdwLoginResult = 0;
			return TRUE;
		}
		BnConnectDebugPrint("Logon Proof failed: Server didn't know our password but told us it did!");
		BnMessQueueSetReason(18);
		return FALSE;
	case 2:
		BnConnectDebugPrint("Logon Proof failed: Invalid password");
		BnMessQueueSetReason(14);
		sgdwLoginResult = 2;
		return TRUE;
	default:
		BnConnectDebugPrint("Logon Proof failed: Unknown result");
		BnMessQueueSetReason(18);
		return FALSE;
	}
}

BOOL __fastcall BnConnectOnAuthAccountChange(BYTE *pbData, DWORD dwLength)
{
	if (dwLength < 68)
	{
		BnConnectDebugPrint("INVALID: AuthAccountChange");
		return FALSE;
	}
	switch (*(DWORD *)pbData)
	{
	case 0:
		BnConnectDebugPrint("Change requires proof");
		return BnAuthChangeProof(pbData + 4, pbData + 36);
	case 1:
		BnConnectDebugPrint("Change failed: Account unknown");
		BnMessQueueSetReason(13);
		return TRUE;
	case 5:
		BnConnectDebugPrint("Change requires upgrade");
		return BnAuthUpgrade(FALSE);
	default:
		BnConnectDebugPrint("Change failed: Unknown result");
		BnMessQueueSetReason(18);
		return FALSE;
	}
}

BOOL __fastcall BnConnectOnAuthAccountChangeProof(BYTE *pbData, DWORD dwLength)
{
	DWORD dwResult;

	if (dwLength < 24)
	{
		BnConnectDebugPrint("INVALID: AuthAccountChangeProof");
		return FALSE;
	}
	dwResult = *(DWORD *)pbData;
	BnAuthClearPassword();
	switch (dwResult)
	{
	case 0:
		if (BnAuthCheckServerProof(pbData + 4))
		{
			BnConnectDebugPrint("Change Proof success");
			sgadwResult[85] = TRUE;
			return TRUE;
		}
		BnConnectDebugPrint("Change Proof failed: Server didn't know our password but told us it did!");
		BnMessQueueSetReason(18);
		return FALSE;
	case 2:
		BnConnectDebugPrint("Change Proof failed: Invalid password");
		sgadwResult[85] = TRUE;
		BnMessQueueSetReason(14);
		return TRUE;
	default:
		BnConnectDebugPrint("Change Proof failed: Unknown result");
		BnMessQueueSetReason(18);
		return FALSE;
	}
}

BOOL __fastcall BnConnectOnAuthAccountUpgrade(BYTE *pbData, DWORD dwLength)
{
	DWORD dwToken;

	if (dwLength < 8)
	{
		BnConnectDebugPrint("INVALID: AuthAccountUpgrade");
		return FALSE;
	}
	dwToken = ((DWORD *)pbData)[1];
	if (*(DWORD *)pbData)
	{
		BnConnectDebugPrint("Upgrade Failed: Unknown result");
		BnMessQueueSetReason(18);
		return FALSE;
	}
	BnConnectDebugPrint("Upgrade requires proof");
	BnAuthUpgradeProof(dwToken);
	return TRUE;
}

BOOL __fastcall BnConnectOnAuthAccountUpgradeProof(BYTE *pbData, DWORD dwLength)
{
	if (dwLength < 4)
	{
		BnConnectDebugPrint("INVALID: AuthAccountUpgradeProof");
		return FALSE;
	}
	switch (*(DWORD *)pbData)
	{
	case 0:
		if (BnAuthGetUpgradeCount())
		{
			BnConnectDebugPrint("Upgrade Proof success, logging in");
			return BnAuthLogonResend();
		}
		BnConnectDebugPrint("Upgrade Proof success, password changed");
		BnAuthClearPassword();
		sgdwChangePasswordResult = 0;
		sgadwResult[85] = TRUE;
		return TRUE;
	case 2:
		if (BnAuthGetUpgradeCount())
		{
			BnConnectDebugPrint("Upgrade Proof Failed: Invalid password during logon");
			BnAuthClearPassword();
			sgdwLoginResult = 2;
			BnMessQueueSetReason(14);
			return TRUE;
		}
		BnConnectDebugPrint("Upgrade Proof Failed: Invalid password during change");
		BnAuthClearPassword();
		sgdwChangePasswordResult = 2;
		sgadwResult[85] = TRUE;
		BnMessQueueSetReason(14);
		return TRUE;
	default:
		BnConnectDebugPrint("Upgrade Proof failed: Unknown Result");
		BnMessQueueSetReason(18);
		return FALSE;
	}
}

BOOL __fastcall BnConnectOnExtraWork(BYTE *pbData, DWORD dwLength)
{
	if (pbData && *pbData && dwLength)
		BnDownloadRequestFile((const char *)pbData, BNDL_EXTRAWORK);
	return TRUE;
}

BOOL __fastcall BnConnectOnExtraWorkAlways(BYTE *pbData, DWORD dwLength)
{
	if (pbData && *pbData && dwLength)
		BnDownloadRequestFile((const char *)pbData, BNDL_EXTRAWORKALWAYS);
	return TRUE;
}

static PFNBNRECV sgapfnRecv[NUM_BNMESSAGES] =
{
	 	BnConnectOnKeepalive, NULL, NULL, NULL,
	 	BnConnectOnServerList, BDClientId, BnConnectOnVersionFile, BnConnectOnVersionVerdict,
	 	NULL, BnConnectOnGameList, BnConnectOnEnterChatReply, BnConnectOnChannelList,
	 	NULL, NULL, NULL, BnConnectOnLobbyNotification,
	 	NULL, NULL, NULL, NULL,
	 	NULL, BnConnectOnAdvertisement, NULL, NULL,
	 	NULL, NULL, NULL, NULL,
	 	BnConnectOnCreateGameReply, BnConnectOnLogonAcknowledged, NULL, NULL,
	 	BnConnectOnNothingSecond, NULL, NULL, NULL,
	 	NULL, BnConnectOnEcho, BnConnectOnUserData, NULL,
	 	BnConnectOnKeepNonce, BnConnectOnKeepZeroFlag, BnConnectOnKeepResult, NULL,
	 	NULL, NULL, NULL, NULL,
	 	NULL, BnConnectOnChangePasswordReply, NULL, BnConnectOnFileReply,
	 	BnConnectOnRealmList, NULL, NULL, BnConnectOnCharacterList,
	 	NULL, NULL, BnConnectOnLoginReply, NULL,
	 	NULL, BnConnectOnCreateAccountReply, BnConnectOnRealmLogonReply, NULL,
	 	NULL, BnConnectOnAdUrl, BnConnectOnCDKeyReply, NULL,
	 	NULL, NULL, NULL, NULL,
	 	NULL, NULL, BnConnectOnExtraWork, NULL,
	 	BnConnectOnExtraWorkAlways, NULL, NULL, NULL,
	 	BnConnectOnAuthInfo, BnConnectOnAuthCheck, BnConnectOnAuthAccountCreate, BnConnectOnAuthAccountLogon,
	 	BnConnectOnAuthAccountLogonProof, BnConnectOnAuthAccountChange, BnConnectOnAuthAccountChangeProof, BnConnectOnAuthAccountUpgrade,
	 	BnConnectOnAuthAccountUpgradeProof
};

BOOL __fastcall BnConnectDispatch(BYTE bMessage, BYTE *pbData, DWORD dwLength)
{
	BOOL fResult;
	PFNBNRECV pfnRecv;

	fResult = FALSE;
	if (bMessage < NUM_BNMESSAGES)
	{
		pfnRecv = sgapfnRecv[bMessage];
		if (pfnRecv)
			fResult = pfnRecv(pbData, dwLength);
		sgafHandled[bMessage] = TRUE;
	}
	return fResult;
}
