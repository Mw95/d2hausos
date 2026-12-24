#include "Bnclient.h"
#include "Fog.h"
#include "Storm.h"
#include "BnConnect.h"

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
		fReadable = SafesockCanRead(sgptConnection);
		if (!sgptConnection || sgfAbort || sgptConnection->fClosing)
			break;
		if (fReadable)
		{
			nRead = SafesockRecv(sgptConnection, (char *)abBuffer + nFill, 8192 - nFill);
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
		return SafesockGetPeerName(sgptConnection, ptAddress, pnLength);
	return FALSE;
}

BOOL __fastcall BnConnectGetSocketName(SOCKADDR *ptAddress, int *pnLength)
{
	if (sgptConnection)
		return SafesockGetSocketName(sgptConnection, ptAddress, pnLength);
	return FALSE;
}

int __fastcall BnConnectZero(void)
{
	return BN_VERSION;
}

char __fastcall BnConnectGetVersionChar(void)
{
	return 39;
}

BOOL __fastcall BnConnectIsConnected(void)
{
	BNERRINFO tReason;

	BnMessQueuePeekReason(&tReason);
	if (!BnConnectIsCancelled() && !tReason.dwReason && sgptConnection)
		return TRUE;
	return FALSE;
}

BOOL __fastcall BnConnectGetEmailWanted(void)
{
	return sgfEmailWanted;
}

void __fastcall BnConnectSetEmailWanted(BOOL fWanted)
{
	sgfEmailWanted = fWanted;
}

void __cdecl BnConnectDebugPrint(const char *pszFormat, ...)
{
}
