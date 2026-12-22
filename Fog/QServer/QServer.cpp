#define D2_THIS_FILE "C:\\Src\\Diablo2\\Source\\Fog\\Src\\QServer\\QServer.cpp"
#include "FogLocal.h"
#include <winsock.h>
#include <stdlib.h>
#include <string.h>
#include "StormImports.h"
#include "QServer.h"
#include "D2Macros.h"

static DWORD sgdwClientHashSize = 16;
static DWORD sgdwClientHashMask = 15;
static DWORD sgdwAddressHashSize = 17;
static DWORD sgdwBlockHashSize = 1;
extern "C" DWORD gadwQServerMasks[33] =
{
	0, 128, 192, 224, 240, 248, 252, 254, 255,
	33023, 49407, 57599, 61695, 63743, 64767, 65279, 65535,
	8454143, 12648447, 14745599, 15794175, 16318463, 16580607, 16711679, 16777215,
	0x80ffffff, 0xc0ffffff, 0xe0ffffff, 0xf0ffffff, 0xf8ffffff, 0xfcffffff, 0xfeffffff, 0xffffffff,
};
static BOOL sgfReadInThread; static DWORD sgdwHackSizeTick; static DWORD sgadwQServerUnused[2];

void __fastcall QServerRemoveClient(QSERVER *ptServer, int nClientId);
void __fastcall QServerFreeClient(QSCLIENT *ptClient);
void QServerFreeBlocks(QSERVER *ptServer);
static __inline void QServerAddAddress(QSERVER *ptServer, DWORD *pdwAddress);
static BOOL __fastcall QServerReleaseAddress(QSERVER *ptServer, DWORD *pdwAddress);
static __inline void QServerExpireRates(QSERVER *ptServer, DWORD dwNow);
static __inline void QServerFreeRates(QSERVER *ptServer);
static void __fastcall QServerKick(QSERVER *ptServer, int nClientId, const char *pszFile, int nLine);
BOOL __stdcall QServerFlushMessages(QSERVER *ptServer);
BOOL __stdcall QServerBroadcast(QSERVER *ptServer, const BYTE *pbData, int nBytes);

void __stdcall QServerSetConfig(QSCONFIG *ptConfig)
{
	sgdwClientHashSize = ptConfig->dwClientHashSize;
	sgdwClientHashMask = sgdwClientHashSize - 1;
	sgdwAddressHashSize = ptConfig->dwAddressHashSize;
	sgdwBlockHashSize = ptConfig->dwBlockHashSize;
	sgfReadInThread = ptConfig->fReadInThread;
}

QSERVER *__stdcall QSInit(int nMode, int nNumMsgLists, int nPort, BOOL fForce98, QSPARSE pfnParse, QSCLIENTHOOK pfnAccept, QSCLIENTHOOK pfnClose, QSLOCALSEND pfnLocalSend)
{
	QSERVER *ptServer;
	WSADATA tWsaData;
	int i;

#line 144
	ptServer = (QSERVER *)D2ALLOC2(sizeof(QSERVER));
	memset(ptServer, 0, sizeof(QSERVER));
	ptServer->dwClientHashSize = sgdwClientHashSize;
	ptServer->dwClientHashMask = sgdwClientHashMask;
	ptServer->dwAddressHashSize = sgdwAddressHashSize;
	ptServer->readInThread = sgfReadInThread;
	ptServer->dwClientLists = sgdwClientHashSize;
#line 155
	ptServer->pptClients = (QSCLIENT **)D2ALLOC2(sgdwClientHashSize * sizeof(QSCLIENT *));
	memset(ptServer->pptClients, 0, sgdwClientHashSize * sizeof(QSCLIENT *));
#line 158
	ptServer->ptClientLocks = (CRITICAL_SECTION *)D2ALLOC2(sgdwClientHashSize * sizeof(CRITICAL_SECTION));
	memset(ptServer->ptClientLocks, 0, sgdwClientHashSize * sizeof(CRITICAL_SECTION));
	for (i = 0; i < (int)sgdwClientHashSize; i++)
		InitializeCriticalSection(&ptServer->ptClientLocks[i]);
	ptServer->dwAddressClientLists = sgdwClientHashSize;
#line 165
	ptServer->pptAddressClients = (QSCLIENT **)D2ALLOC2(sgdwClientHashSize * sizeof(QSCLIENT *));
	memset(ptServer->pptAddressClients, 0, sgdwClientHashSize * sizeof(QSCLIENT *));
	InitializeCriticalSection(&ptServer->tAddressClientLock);
	ptServer->dwAddressLists = sgdwAddressHashSize;
#line 171
	ptServer->pptAddresses = (QSADDRESS **)D2ALLOC2(sgdwAddressHashSize * sizeof(QSADDRESS *));
	memset(ptServer->pptAddresses, 0, sgdwAddressHashSize * sizeof(QSADDRESS *));
	ptServer->dwBlockLists = sgdwBlockHashSize;
#line 176
	ptServer->pptBlocks = (QSBLOCK **)D2ALLOC2(sgdwBlockHashSize * sizeof(QSBLOCK *));
	memset(ptServer->pptBlocks, 0, sgdwBlockHashSize * sizeof(QSBLOCK *));
	QServerTrace("QSRV", "[QSInit]       Allocated TQSERVER = 0x%08X", ptServer);
	ptServer->pfnParse = pfnParse;
	ptServer->pfnAccept = pfnAccept;
	ptServer->nNumClients = 0;
	ptServer->ptRateHead = NULL;
	ptServer->ptRateTail = NULL;
	ptServer->pfnClose = pfnClose;
	ptServer->pfnLocalSend = pfnLocalSend;
	ptServer->dwLastAgeTick = (DWORD)-1;
	ptServer->nNumBlocks = 0;
	ptServer->fBlockAddresses = TRUE;
	InitializeCriticalSection(&ptServer->tBlockLock);
	InitializeCriticalSection(&ptServer->tStatsLock);
	for (i = 0; i < QSERVER_CONNECTIONS; i++)
		ptServer->ahListenSockets[i] = INVALID_SOCKET;
#line 212
	ptServer->pptMsgHeads = (QSMSG **)D2ALLOC2(nNumMsgLists * sizeof(QSMSG *));
	for (i = 0; i < nNumMsgLists; i++)
		ptServer->pptMsgHeads[i] = NULL;
#line 216
	ptServer->pptMsgTails = (QSMSG **)D2ALLOC2(nNumMsgLists * sizeof(QSMSG *));
	for (i = 0; i < nNumMsgLists; i++)
		ptServer->pptMsgTails[i] = NULL;
	ptServer->nNumMsgLists = nNumMsgLists;
	ptServer->ptFreeMsgs = NULL;
	ptServer->ptFreeBlocks = NULL;
	InitializeCriticalSection(&ptServer->tLock);
	if (FogStringIsWindowsNT() && !fForce98)
		ptServer->fUseNT = TRUE;
	else
		ptServer->fUseNT = FALSE;
	ptServer->nMode = nMode;
	if (QServerIsLocal(ptServer))
		return ptServer;
	if (WSAStartup(257, &tWsaData))
		return ptServer;
	if (ptServer->fUseNT)
		QServerNTStart(ptServer, nPort);
	else
		QServer98Start(ptServer, nPort);
	return ptServer;
}

SOCKET __stdcall QSAddPort(QSERVER *ptServer, int nPort)
{
	if (ptServer->fUseNT)
		return QServerNTAddPort(ptServer, nPort);
#line 288
	D2ASSERT(!"QSAddPort only valid for fUseNT");
	return 0;
}

void __fastcall QSResetPort(QSERVER *ptServer, int nPort)
{
	if (ptServer->fUseNT)
	{
		QSNTResetPort(ptServer, nPort);
		return;
	}
#line 303
	D2ASSERT(!"QSResetPort only valid for fUseNT");
}

DWORD __stdcall QServerSetConnectionValue(QSERVER *ptServer, int nConnection, DWORD dwValue)
{
	DWORD dwOld;

	dwOld = ptServer->adwConnectionValues[nConnection];
	if (dwValue)
		ptServer->adwConnectionValues[nConnection] = dwValue;
	return dwOld;
}

static __inline BOOL QServerTestValid(QSERVER *ptServer)
{
	if (ptServer == NULL)
		return FALSE;
	return TRUE;
}

BOOL __stdcall QServerDestroy(QSERVER *ptServer, const BYTE *pbData, int nBytes)
{
	QSMSG *ptNextMsg;
	QSBLOCK *ptNextBlock;
	QSMSG *ptMsg;
	QSBLOCK *ptBlock;
	int i;

	if (!QServerTestValid(ptServer))
		return TRUE;
	if (pbData)
		QServerBroadcast(ptServer, pbData, nBytes);
	if (!QServerIsLocal(ptServer))
	{
		if (ptServer->fUseNT)
			QServerNTStop(ptServer);
		else
			QServer98Stop(ptServer);
	}
	QServerFreeRates(ptServer);
	QServerFreeBlocks(ptServer);
	QServerFlushMessages(ptServer);
	for (i = 0; i < QSERVER_CONNECTIONS; i++)
	{
		if (ptServer->ahListenSockets[i] != INVALID_SOCKET)
		{
			SafesockCloseSocket(ptServer->ahListenSockets[i]);
			ptServer->ahListenSockets[i] = INVALID_SOCKET;
		}
	}
	WSACleanup();
#line 372
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 359
	DeleteCriticalSection(&ptServer->tLock);
#line 378
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tBlockLock);
#line 361
	DeleteCriticalSection(&ptServer->tBlockLock);
#line 381
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
#line 363
	DeleteCriticalSection(&ptServer->tStatsLock);
	while (ptServer->ptFreeMsgs)
	{
		ptMsg = ptServer->ptFreeMsgs;
		ptNextMsg = ptMsg->ptNext;
#line 392
		D2FREE2(ptMsg);
		ptServer->ptFreeMsgs = ptNextMsg;
	}
	while (ptServer->ptFreeBlocks)
	{
		ptBlock = ptServer->ptFreeBlocks;
		ptNextBlock = ptBlock->ptNext;
#line 398
		D2FREE2(ptBlock);
		ptServer->ptFreeBlocks = ptNextBlock;
	}
#line 402
	D2FREE2(ptServer->pptMsgHeads);
	D2FREE2(ptServer->pptMsgTails);
#line 407
	D2FREE2(ptServer->pptAddresses);
#line 409
	D2FREE2(ptServer->pptAddressClients);
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tAddressClientLock);
	DeleteCriticalSection(&ptServer->tAddressClientLock);
#line 413
	D2FREE2(ptServer->pptClients);
	for (i = 0; i < (int)sgdwClientHashSize; i++)
	{
#line 417
		FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[i]);
#line 417
		DeleteCriticalSection(&ptServer->ptClientLocks[i]);
	}
#line 420
	D2FREE2(ptServer->ptClientLocks);
#line 423
	D2FREE2(ptServer);
	return TRUE;
}

BOOL __stdcall QServerFlushMessages(QSERVER *ptServer)
{
	QSMSG *ptMsg;
	QSMSG *ptNext;
	int i;

	for (i = 0; i < ptServer->nNumMsgLists; i++)
	{
#line 436
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 443
		ptMsg = ptServer->pptMsgHeads[i];
		ptServer->pptMsgHeads[i] = NULL;
		ptServer->pptMsgTails[i] = NULL;
		LeaveCriticalSection(&ptServer->tLock);
		while (ptMsg)
		{
			ptNext = ptMsg;
			ptMsg = ptMsg->ptNext;
#line 449
			D2FREE2(ptNext);
		}
	}
	return TRUE;
}

int __stdcall QServerGetNumClients(QSERVER *ptServer)
{
	if (!ptServer)
		return 0;
	return ptServer->nNumClients;
}

BOOL __stdcall QServerIsLocal(QSERVER *ptServer)
{
	if (!ptServer)
		return FALSE;
	return ptServer->nMode == 1 || ptServer->nMode == 2;
}

void __stdcall QServerSetAddressLimit(QSERVER *ptServer, DWORD dwLimit)
{
	if (!ptServer)
		return;
	if (dwLimit <= 0)
		dwLimit = 1;
#line 507
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 476
	ptServer->nAddressLimit = dwLimit;
	LeaveCriticalSection(&ptServer->tLock);
}

BOOL __stdcall QServerBroadcast(QSERVER *ptServer, const BYTE *pbData, int nBytes)
{
	QSCLIENT *ptClient;
	DWORD i;

	for (i = 0; i < ptServer->dwClientHashSize; i++)
	{
#line 537
		FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[i]);
#line 488
		ptClient = ptServer->pptClients[i];
		while (ptClient)
		{
			if (!ptClient->fClosing)
			{
				if (ptServer->fUseNT)
					QServerNTSend(ptServer, ptClient, pbData, nBytes);
				else
					QServer98Send(ptServer, ptClient, pbData, nBytes);
			}
			ptClient = ptClient->ptNextClient;
		}
		LeaveCriticalSection(&ptServer->ptClientLocks[i]);
	}
	return TRUE;
}

DWORD __stdcall QServerWait(QSERVER *ptServer, DWORD dwMilliseconds)
{
	if (ptServer->fUseNT)
		return 0;
	return WaitForSingleObject(ptServer->hMsgEvent, dwMilliseconds);
}

QSCLIENT *__fastcall QSrvAddClient(QSERVER *ptServer, SOCKET hSocket, DWORD dwAddress)
{
	QSCLIENT *ptClient;
	int nClientId;
	DWORD dwBucket;
	DWORD dwTime;

#line 579
	ptClient = (QSCLIENT *)D2ALLOC2(sizeof(QSCLIENT));
	memset(ptClient, 0, sizeof(QSCLIENT));
#line 590
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 582
	nClientId = ++ptServer->nLastClientId;
	LeaveCriticalSection(&ptServer->tLock);
	ptClient->clientID = nClientId;
	ptClient->hSocket = hSocket;
	ptClient->dwAddress = dwAddress;
	ptClient->dwFloodTick = 0;
	ptClient->dwFloodCount = 0;
	ptClient->ptSendQueue = NULL;
	ptClient->readOverlappedTag = 1;
	ptClient->writeOverlappedTag = 2;
	dwTime = AsyncDataGetTime();
	ptClient->dwCreateTime = dwTime;
	ptClient->dwReadTime = dwTime;
	ptClient->dwWriteTime = dwTime;
	ptClient->dwSpareTime = dwTime;
	InitializeCriticalSection(&ptClient->tLock);
	dwBucket = ptServer->dwClientHashMask & nClientId;
#line 638
	FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 600
	ptClient->ptNextClient = ptServer->pptClients[dwBucket];
	ptServer->pptClients[dwBucket] = ptClient;
	LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
#line 644
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tAddressClientLock);
#line 604
	dwBucket = ptServer->dwClientHashMask & dwAddress;
	ptClient->ptNextAddress = ptServer->pptAddressClients[dwBucket];
	ptServer->pptAddressClients[dwBucket] = ptClient;
	LeaveCriticalSection(&ptServer->tAddressClientLock);
#line 651
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 609
	QServerAddAddress(ptServer, &dwAddress);
	InterlockedIncrement(&ptClient->lRefCount);
	ptServer->nNumClients++;
	LeaveCriticalSection(&ptServer->tLock);
	QServerTrace("QSRV", "[QSrvAddClient]  Added client %d %s on socket %d", ptClient->clientID, inet_ntoa(*(struct in_addr *)&ptClient->dwAddress), ptClient->hSocket);
	return ptClient;
}

void __fastcall QServerCloseClient(QSERVER *ptServer, int nClientId, const char *pszFile, int nLine)
{
	QSCLIENT *ptClient;
	int nResult;

	ptClient = QServerFindClient(ptServer, nClientId);
	if (!ptClient)
		return;
	if (ptClient->fClosing)
		return;
	ptClient->fClosing = TRUE;
	nResult = SafesockCloseSocket(ptClient->hSocket);
	ptClient->hSocket = INVALID_SOCKET;
	if (nResult)
		ErrorManagerLogTo("", "[QSrvCloseRemoteConnection] *** closesocket() err = %d ***", WSAGetLastError());
	QServerClientRelease(ptServer, ptClient);
	if (nResult == SOCKET_ERROR)
		WSAGetLastError();
}

QSCLIENT *__fastcall QServerFindClient(QSERVER *ptServer, int nClientId)
{
	QSCLIENT *ptClient;
	DWORD dwBucket;

	dwBucket = ptServer->dwClientHashMask & nClientId;
#line 799
	FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 646
	for (ptClient = ptServer->pptClients[dwBucket]; ptClient; ptClient = ptClient->ptNextClient)
	{
		if (ptClient->clientID == nClientId)
			break;
	}
	LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
	return ptClient;
}

QSCLIENT *__fastcall QServerFindSocket(QSERVER *ptServer, SOCKET hSocket)
{
	QSCLIENT *ptClient;
	DWORD i;

	ptClient = NULL;
	for (i = 0; i < ptServer->dwClientHashSize; i++)
	{
#line 829
		FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[i]);
#line 664
		for (ptClient = ptServer->pptClients[i]; ptClient; ptClient = ptClient->ptNextClient)
		{
			if (ptClient->hSocket == hSocket)
				break;
		}
		if (ptClient)
			break;
		LeaveCriticalSection(&ptServer->ptClientLocks[i]);
	}
	if (ptClient)
		LeaveCriticalSection(&ptServer->ptClientLocks[i]);
	return ptClient;
}

void __fastcall QServerClientAddRef(QSERVER *ptServer, QSCLIENT *ptClient)
{
	InterlockedIncrement(&ptClient->lRefCount);
}

void __fastcall QServerClientRelease(QSERVER *ptServer, QSCLIENT *ptClient)
{
	LONG lRefCount;

	lRefCount = InterlockedDecrement(&ptClient->lRefCount);
	if (lRefCount == 0)
	{
		if (ptServer->pfnClose)
#line 878
			ptServer->pfnClose(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
		QServerRemoveClient(ptServer, ptClient->clientID);
		QServerFreeClient(ptClient);
	}
}

void __fastcall QServerFreeClient(QSCLIENT *ptClient)
{
	QSSENDBUF *ptBuffer;
	QSSENDBUF *ptNext;

#line 895
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 1018
	if (ptClient->lRefCount)
		QServerTrace("REF", "DC1 client %d refcount= %d", ptClient->clientID, ptClient->lRefCount);
	if (ptClient->ptNextClient)
	{
		QServerTrace("REF", "DC2 0x%08X ptClient->ptNextClient = %08X", ptClient, ptClient->ptNextClient);
		QServerTrace("QSRV", "  ptClient->ptNextClient =  %08X", ptClient->ptNextClient);
	}
	ptBuffer = ptClient->ptSendQueue;
	while (ptBuffer)
	{
		ptNext = ptBuffer;
		ptBuffer = ptBuffer->ptNext;
#line 925
		D2FREE2(ptNext);
	}
	ptClient->ptSendQueue = NULL;
#line 930
	FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
	DeleteCriticalSection(&ptClient->tLock);
	memset(&ptClient->tLock, 0, sizeof(ptClient->tLock));
#line 935
	D2FREE2(ptClient);
}

void __fastcall QServerRemoveClient(QSERVER *ptServer, int nClientId)
{
	QSCLIENT **pptHead;
	QSCLIENT *ptList;
	QSCLIENT *ptHead;
	QSCLIENT *ptPrev;
	QSCLIENT *ptEntry;
	DWORD *pdwAddress;
	DWORD dwBucket;

	dwBucket = ptServer->dwClientHashMask & nClientId;
#line 946
	FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 901
	ptList = ptServer->pptClients[dwBucket];
	ptPrev = NULL;
	for (; ptList != NULL; ptList = ptList->ptNextClient)
	{
		if (ptList->clientID == nClientId)
			break;
		ptPrev = ptList;
	}
	if (ptList == NULL)
	{
		QServerTrace("", "[sRemoveClient]  Couldn't remove TCLIENT id = %d", nClientId);
		QServerTrace("QSRV", "[sRemoveClient]  Couldn't remove TCLIENT id = %d", nClientId);
#line 964
		FOG_LEAVE_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 915
		return;
	}
#line 970
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 919
	ptServer->nNumClients--;
#line 972
	FOG_LEAVE_CRITICAL_SECTION(&ptServer->tLock);
#line 921
	if (ptList != ptServer->pptClients[dwBucket])
		ptPrev->ptNextClient = ptList->ptNextClient;
	else
		ptServer->pptClients[dwBucket] = ptList->ptNextClient;
	ptList->ptNextClient = NULL;
#line 983
	FOG_LEAVE_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 985
	D2ASSERT(nClientId == ptList->clientID);
	pdwAddress = &ptList->dwAddress;
	QServerTrace("QSRV", "[sRemoveClient]  Remove client %d %s refcount=%d life=%d", nClientId, inet_ntoa(*(struct in_addr *)pdwAddress), ptList->lRefCount, AsyncDataGetTime() - ptList->dwCreateTime);
#line 996
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tAddressClientLock);
#line 989
	dwBucket = *pdwAddress & ptServer->dwClientHashMask;
	pptHead = &ptServer->pptAddressClients[dwBucket];
	ptHead = ptServer->pptAddressClients[dwBucket];
	ptEntry = ptServer->pptAddressClients[dwBucket];
	ptPrev = NULL;
	for (; ptEntry != NULL; ptEntry = ptEntry->ptNextAddress)
	{
		if (ptEntry->clientID == nClientId)
			break;
		ptPrev = ptEntry;
	}
	if (ptEntry == NULL)
		QServerTrace("", "[sRemoveClient]  Couldn't remove TCLIENT %d %s from IP-hash", nClientId, inet_ntoa(*(struct in_addr *)pdwAddress));
	else if (ptEntry != ptHead)
		ptPrev->ptNextAddress = ptEntry->ptNextAddress;
	else
		*pptHead = ptEntry->ptNextAddress;
#line 1016
	FOG_LEAVE_CRITICAL_SECTION(&ptServer->tAddressClientLock);
#line 1019
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 1008
	QServerReleaseAddress(ptServer, pdwAddress);
#line 1027
	FOG_LEAVE_CRITICAL_SECTION(&ptServer->tLock);
#line 1010
}

void QServerTraceHackSize(int nSize)
{
	DWORD dwNow;

	dwNow = GetTickCount();
	if (dwNow - sgdwHackSizeTick > 2000)
	{
		QServerTrace("HACK", "[HACKLIST]  Hacklist size is %d", nSize);
		sgdwHackSizeTick = dwNow;
	}
}

void __fastcall QServerAgeBlocks(QSERVER *ptServer)
{
	QSBLOCK *ptBlock;
	QSBLOCK *ptPrev;
	QSBLOCK *ptNext;
	DWORD dwNow;
	DWORD dwElapsed;
	DWORD dwSeconds;
	DWORD i;
	BOOL fChanged;

	if (ptServer->dwLastAgeTick == (DWORD)-1)
		ptServer->dwLastAgeTick = GetTickCount();
	dwNow = GetTickCount();
	dwElapsed = dwNow - ptServer->dwLastAgeTick;
	if (dwElapsed < 1000)
		return;
	dwSeconds = dwElapsed / 1000;
	fChanged = FALSE;
#line 1078
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tBlockLock);
#line 974
	ptServer->dwLastAgeTick = dwNow;
	for (i = 0; i < ptServer->dwBlockLists; i++)
	{
		ptPrev = NULL;
		for (ptBlock = ptServer->pptBlocks[i]; ptBlock; ptBlock = ptNext)
		{
			ptNext = ptBlock->ptNext;
			if (ptBlock->dwBlockSeconds)
			{
				if (ptBlock->dwBlockSeconds > dwSeconds)
					ptBlock->dwBlockSeconds -= dwSeconds;
				else
				{
					ptBlock->dwBlockSeconds = 0;
					if (dwSeconds < QSERVER_BLOCK_TICKS)
						ptBlock->dwLifeSeconds = QSERVER_BLOCK_TICKS - dwSeconds;
					else
						ptBlock->dwLifeSeconds = 0;
					ptBlock->dwLifeSeconds += dwSeconds;
				}
			}
			if (ptBlock->dwLifeSeconds)
			{
				if (ptBlock->dwLifeSeconds > dwSeconds)
					ptBlock->dwLifeSeconds -= dwSeconds;
				else
				{
					if (ptPrev)
					{
						ptPrev->ptNext = ptBlock->ptNext;
						ptBlock->ptNext = ptServer->ptFreeBlocks;
						ptServer->ptFreeBlocks = ptBlock;
						ptBlock = ptPrev;
					}
					else
					{
						ptServer->pptBlocks[i] = ptServer->pptBlocks[i]->ptNext;
						ptBlock->ptNext = ptServer->ptFreeBlocks;
						ptServer->ptFreeBlocks = ptBlock;
						ptBlock = NULL;
					}
					ptServer->nNumBlocks--;
					fChanged = TRUE;
				}
			}
			ptPrev = ptBlock;
		}
	}
	LeaveCriticalSection(&ptServer->tBlockLock);
	if (fChanged)
		QServerTraceHackSize(ptServer->nNumBlocks);
}

void __fastcall QServerBlockAddress(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSBLOCK *ptBlock;
	DWORD dwBucket;

	if (!ptServer->fBlockAddresses)
		return;
	if (QServerIsFiltered(ptServer, tAddress))
		return;
	if (ptServer->pfnBlockHook)
		ptServer->pfnBlockHook(tAddress.s_addr, pszFile, nLine);
#line 1167
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tBlockLock);
#line 1039
	dwBucket = tAddress.s_addr % ptServer->dwBlockLists;
	for (ptBlock = ptServer->pptBlocks[dwBucket]; ptBlock; ptBlock = ptBlock->ptNext)
	{
		if (ptBlock->dwAddress == tAddress.s_addr)
		{
			ptBlock->dwBlockSeconds = QSERVER_BLOCK_TICKS;
			LeaveCriticalSection(&ptServer->tBlockLock);
			return;
		}
	}
	if (ptServer->ptFreeBlocks)
	{
		ptBlock = ptServer->ptFreeBlocks;
		ptServer->ptFreeBlocks = ptBlock->ptNext;
	}
	else
	{
#line 1187
		ptBlock = (QSBLOCK *)D2ALLOC2(sizeof(QSBLOCK));
#line 1200
	}
	ptBlock->dwAddress = tAddress.s_addr;
	ptBlock->dwLifeSeconds = QSERVER_BLOCK_TICKS;
	ptBlock->dwBlockSeconds = 0;
	ptBlock->ptNext = ptServer->pptBlocks[dwBucket];
	ptServer->pptBlocks[dwBucket] = ptBlock;
	ptServer->nNumBlocks++;
	LeaveCriticalSection(&ptServer->tBlockLock);
	QServerTraceHackSize(ptServer->nNumBlocks);
}

void __fastcall QServerUnblockAddress(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSBLOCK *ptBlock;
	QSBLOCK *ptPrev;
	QSBLOCK *ptNext;
	DWORD dwBucket;

	if (!ptServer->fBlockAddresses)
		return;
#line 1212
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tBlockLock);
#line 1221
	ptPrev = NULL;
	dwBucket = tAddress.s_addr % ptServer->dwBlockLists;
	for (ptBlock = ptServer->pptBlocks[dwBucket]; ptBlock; ptBlock = ptNext)
	{
		ptNext = ptBlock->ptNext;
		if (ptBlock->dwAddress == tAddress.s_addr)
		{
			if (ptPrev)
			{
				ptPrev->ptNext = ptNext;
#line 1225
				D2FREE2(ptBlock);
#line 1236
				ptBlock = ptPrev;
			}
			else
			{
				ptServer->pptBlocks[dwBucket] = ptServer->pptBlocks[dwBucket]->ptNext;
#line 1232
				D2FREE2(ptBlock);
#line 1243
				ptBlock = NULL;
			}
			ptServer->nNumBlocks--;
		}
		ptPrev = ptBlock;
	}
	LeaveCriticalSection(&ptServer->tBlockLock);
	QServerTraceHackSize(ptServer->nNumBlocks);
}

BOOL __fastcall QServerIsBlocked(QSERVER *ptServer, struct in_addr tAddress)
{
	QSBLOCK *ptBlock;

#line 1256
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tBlockLock);
#line 1258
	for (ptBlock = ptServer->pptBlocks[tAddress.s_addr % ptServer->dwBlockLists]; ptBlock; ptBlock = ptBlock->ptNext)
	{
		if (ptBlock->dwAddress == tAddress.s_addr)
		{
			if (!ptBlock->dwBlockSeconds)
				break;
			ptBlock->dwBlockSeconds = QSERVER_BLOCK_TICKS;
			LeaveCriticalSection(&ptServer->tBlockLock);
			return TRUE;
		}
	}
	LeaveCriticalSection(&ptServer->tBlockLock);
	return FALSE;
}

BOOL __fastcall QServerAddressFull(QSERVER *ptServer, DWORD *pdwAddress)
{
	QSADDRESS *ptAddress;
	DWORD dwAddress;
	DWORD dwBucket;
	int nConnections;

	if (ptServer->nAddressLimit < 0)
		return FALSE;
	dwAddress = *pdwAddress;
	dwBucket = dwAddress % ptServer->dwAddressHashSize;
#line 1288
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 1285
	for (ptAddress = ptServer->pptAddresses[dwBucket]; ptAddress; ptAddress = ptAddress->ptNext)
	{
		if (ptAddress->dwAddress == dwAddress)
		{
			nConnections = ptAddress->nNumConnections;
			LeaveCriticalSection(&ptServer->tLock);
			return nConnections >= ptServer->nAddressLimit;
		}
	}
	LeaveCriticalSection(&ptServer->tLock);
	return FALSE;
}

BOOL __fastcall QServerAllowConnect(QSERVER *ptServer, DWORD *pdwAddress)
{
	QSRATE *ptRate;
	DWORD dwAddress;
	DWORD dwTick;
	DWORD dwLimit;

	if (ptServer->nAddressLimit < 1)
		return TRUE;
	dwAddress = *pdwAddress;
	dwTick = GetTickCount();
	dwLimit = ptServer->nAddressLimit * 2 + 3;
	QServerExpireRates(ptServer, GetTickCount());
#line 1329
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 1312
	for (ptRate = ptServer->ptRateHead; ptRate; ptRate = ptRate->ptNext)
	{
		if (ptRate->dwAddress != dwAddress)
			continue;
		if (dwTick - ptRate->dwWindowTick < 15000)
		{
			if (++ptRate->dwNumConnects > dwLimit)
			{
				LeaveCriticalSection(&ptServer->tLock);
				return FALSE;
			}
		}
		else
		{
			ptRate->dwWindowTick = dwTick;
			ptRate->dwNumConnects = 1;
		}
	}
#line 1356
	ptRate = (QSRATE *)D2ALLOC2(sizeof(QSRATE));
	ptRate->dwAddress = dwAddress;
	ptRate->dwWindowTick = dwTick;
	ptRate->dwNumConnects = 1;
	ptRate->ptNext = NULL;
	if (!ptServer->ptRateHead)
	{
		ptServer->ptRateHead = ptRate;
		ptServer->ptRateTail = ptRate;
	}
	else
	{
		ptServer->ptRateTail->ptNext = ptRate;
		ptServer->ptRateTail = ptRate;
	}
	LeaveCriticalSection(&ptServer->tLock);
	return TRUE;
}

BOOL __fastcall QSBanByAddr(QSERVER *ptServer, DWORD *pdwAddress, const char *pszFile, int nLine)
{
	QSCLIENT *ptClient;
	DWORD dwAddress;
	DWORD dwBucket;

	dwAddress = *pdwAddress;
	dwBucket = ptServer->dwClientHashMask & dwAddress;
#line 1386
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tAddressClientLock);
#line 1385
	for (ptClient = ptServer->pptAddressClients[dwBucket]; ptClient; ptClient = ptClient->ptNextAddress)
	{
		if (ptClient->dwAddress == dwAddress)
			break;
	}
	LeaveCriticalSection(&ptServer->tAddressClientLock);
	if (!ptClient)
		return TRUE;
	if (QServerIsFiltered(ptServer, *(struct in_addr *)&ptClient->dwAddress))
		return TRUE;
	QServerTrace("HACK", "[HACKLIST]  Client %d at %s banned via QSBanByAddr()", ptClient->clientID, inet_ntoa(*(struct in_addr *)pdwAddress));
#line 1405
	QServerKick(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
#line 1405
	return TRUE;
}

int __stdcall QServerCountMessages(QSERVER *ptServer, int nMsgType)
{
	QSMSG *ptMsg;
	int nCount;

	if (nMsgType >= ptServer->nNumMsgLists)
		return -1;
	nCount = 0;
#line 1423
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 1418
	for (ptMsg = ptServer->pptMsgHeads[nMsgType]; ptMsg; ptMsg = ptMsg->ptNext)
		nCount++;
	LeaveCriticalSection(&ptServer->tLock);
	return nCount;
}

int __stdcall QServerGetMessage(QSERVER *ptServer, int nMsgType, BYTE *pbBuffer, DWORD dwBuffSize)
{
	QSMSG *ptMsg;
	int nCopy;
	int nBytes;

	if (nMsgType >= ptServer->nNumMsgLists)
		return -1;
	if (dwBuffSize > MAX_MSG_SIZE)
		dwBuffSize = MAX_MSG_SIZE;
#line 1452
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 1435
	ptMsg = ptServer->pptMsgHeads[nMsgType];
	if (!ptMsg)
	{
		LeaveCriticalSection(&ptServer->tLock);
		nBytes = -1;
	}
	else
	{
		ptServer->pptMsgHeads[nMsgType] = ptMsg->ptNext;
		if (ptServer->pptMsgTails[nMsgType] == ptMsg)
			ptServer->pptMsgTails[nMsgType] = NULL;
		LeaveCriticalSection(&ptServer->tLock);
		nCopy = ptMsg->nDataSize + sizeof(ptMsg->nClientId);
		if (nCopy > (int)dwBuffSize)
			nCopy = dwBuffSize;
		memcpy(pbBuffer, ptMsg, nCopy);
		nBytes = ptMsg->nDataSize;
		memset(ptMsg, 0, sizeof(QSMSG));
#line 1527
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 1454
		ptMsg->ptNext = ptServer->ptFreeMsgs;
		ptServer->ptFreeMsgs = ptMsg;
		LeaveCriticalSection(&ptServer->tLock);
	}
	return nBytes;
}
extern int sgnQServerPad01; extern int sgnQServerPad02;
BOOL QServerSpamCheck(QSERVER *ptServer, QSCLIENT *ptClient, int nFlood)
{
	DWORD dwTick;

	dwTick = GetTickCount();
#line 2398
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 1439
	ptClient->dwFloodCount += nFlood;
#line 2401
	FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 1441
	if (ptClient->dwFloodCount > 1000)
	{
		if (QServerIsFiltered(ptServer, *(struct in_addr *)&ptClient->dwAddress))
			return TRUE;
		return FALSE;
	}
	if (dwTick - ptClient->dwFloodTick > 1000)
	{
#line 2419
		FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 1446
		ptClient->dwFloodTick = dwTick;
		if (ptClient->dwFloodCount >= 200)
			ptClient->dwFloodCount -= 200;
		else
			ptClient->dwFloodCount = 0;
#line 2426
		FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 1452
	}
	return TRUE;
}
void __fastcall QServerParse(QSERVER *ptServer, QSCLIENT *ptClient)
{
	QSMSG *ptMsg;
	int nPacketSize;
	int nHeaderSize;
	int nMsgType;
	int nFlood;
	int nBytes;
	int nResult;

	while (1)
	{
		nHeaderSize = 0;
		nPacketSize = 0;
		nMsgType = 0;
		nFlood = 0;
		if (!ptServer->pfnParse)
			return;
#line 1554
		FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 1512
		nBytes = ptClient->nMsgBuffSize;
#line 1558
		FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 1514
		nResult = ptServer->pfnParse(ptClient->abMsgBuff, nBytes, &nPacketSize, &nHeaderSize, &nMsgType, &nFlood, ptClient->clientID, ptClient->dwOwner);
		switch (nResult)
		{
		case 3:
			return;
		case 4:
			QServerTrace("HACK", "[HACKLIST]  User %d at %s dropped due to PACKET_INVALID in QSrvProcessMsg", ptClient->clientID, inet_ntoa(*(struct in_addr *)&ptClient->dwAddress));
#line 1583
			QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
#line 1583
			return;
		case 2:
			if (!QServerSpamCheck(ptServer, ptClient, nFlood))
			{
				QServerTrace("HACK", "[HACKLIST]  User at %s banned due to sQSSpamCheck in QSrvProcessMsg", inet_ntoa(*(struct in_addr *)&ptClient->dwAddress));
#line 1592
				QServerKick(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
#line 1592
				return;
			}
			break;
		}
		if (nResult != 5)
		{
			if (ptServer->ptFreeMsgs)
			{
#line 1613
				FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 1601
				ptMsg = ptServer->ptFreeMsgs;
				if (ptMsg)
					ptServer->ptFreeMsgs = ptMsg->ptNext;
				else
				{
#line 1619
					ptMsg = (QSMSG *)D2ALLOC2(sizeof(QSMSG));
#line 1619
				}
				LeaveCriticalSection(&ptServer->tLock);
			}
			else
			{
#line 1628
				ptMsg = (QSMSG *)D2ALLOC2(sizeof(QSMSG));
#line 1628
			}
			nBytes = nPacketSize - nHeaderSize;
			if (nBytes > 0)
			{
#line 1641
				FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 1633
				memcpy(ptMsg->abData, ptClient->abMsgBuff + nHeaderSize, nBytes);
#line 1644
				FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 1635
			}
			else
				*(BYTE *)&ptMsg->nClientId = 0;
			ptMsg->nDataSize = nBytes;
			ptMsg->dwArrivalTick = GetTickCount();
			ptMsg->ptNext = NULL;
			ptMsg->nClientId = ptClient->clientID;
#line 1680
			D2ASSERT(nMsgType < ptServer->nNumMsgLists);
#line 1663
			FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 1681
			if (!ptServer->pptMsgTails[nMsgType])
				ptServer->pptMsgHeads[nMsgType] = ptMsg;
			else
				ptServer->pptMsgTails[nMsgType]->ptNext = ptMsg;
			ptServer->pptMsgTails[nMsgType] = ptMsg;
			LeaveCriticalSection(&ptServer->tLock);
		}
#line 1690
		FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 1689
		ptClient->nMsgBuffSize -= nPacketSize;
#line 1692
		D2ASSERT(nPacketSize + ptClient->nMsgBuffSize <= READ_BUFFER_SIZE);
#line 1692
		memmove(ptClient->abMsgBuff, ptClient->abMsgBuff + nPacketSize, ptClient->nMsgBuffSize);
#line 1695
		FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 1694
	}
}

BOOL __stdcall QServerPump(QSERVER *ptServer, DWORD dwMilliseconds)
{
	if (ptServer->fUseNT)
		return QServerNTPump(ptServer, dwMilliseconds);
	return QServerWait(ptServer, dwMilliseconds) == WAIT_OBJECT_0;
}

int __stdcall QServerSend(QSERVER *ptServer, int nClientId, const BYTE *pbData, int nBytes)
{
	QSCLIENT *ptClient;

	if (QServerIsLocal(ptServer) && ptServer->pfnLocalSend)
		return ptServer->pfnLocalSend(ptServer, pbData, nBytes);
	ptClient = QServerFindClient(ptServer, nClientId);
	return (!ptClient || ptClient->fClosing) ? FALSE : ptServer->fUseNT ? QServerNTSend(ptServer, ptClient, pbData, nBytes) : QServer98Send(ptServer, ptClient, pbData, nBytes);
}

void __stdcall QServerGetAddressString(QSERVER *ptServer, int nClientId, char *pszAddress, int nSize)
{
	QSCLIENT *ptClient;
	DWORD dwBucket;
	char *pszIP;

	dwBucket = ptServer->dwClientHashMask & nClientId;
#line 1754
	FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 1722
	for (ptClient = ptServer->pptClients[dwBucket]; ptClient; ptClient = ptClient->ptNextClient)
	{
		if (ptClient->clientID == nClientId)
		{
			pszIP = inet_ntoa(*(struct in_addr *)&ptClient->dwAddress);
			StormSStrCopy(pszAddress, pszIP, nSize);
			LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
			return;
		}
	}
	LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
	*pszAddress = 0;
}

DWORD __stdcall QServerGetAddress(QSERVER *ptServer, int nClientId)
{
	QSCLIENT *ptClient;
	DWORD dwBucket;
	DWORD dwAddress;

	dwBucket = ptServer->dwClientHashMask & nClientId;
#line 1779
	FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 1744
	for (ptClient = ptServer->pptClients[dwBucket]; ptClient; ptClient = ptClient->ptNextClient)
	{
		if (ptClient->clientID == nClientId)
		{
			dwAddress = ptClient->dwAddress;
			LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
			return dwAddress;
		}
	}
	LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
	return 0;
}

DWORD __stdcall QServerGetPeerAddress(QSERVER *ptServer, int nClientId)
{
	QSCLIENT *ptClient;
	SOCKADDR_IN tAddress;
	SOCKET hSocket;
	DWORD dwBucket;
	int nLength;

	dwBucket = ptServer->dwClientHashMask & nClientId;
#line 1802
	FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 1768
	for (ptClient = ptServer->pptClients[dwBucket]; ptClient; ptClient = ptClient->ptNextClient)
	{
		if (ptClient->clientID == nClientId)
		{
			hSocket = ptClient->hSocket;
			LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
			nLength = sizeof(tAddress);
			getpeername(hSocket, (SOCKADDR *)&tAddress, &nLength);
			return tAddress.sin_addr.s_addr;
		}
	}
	LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
	return 0;
}

SOCKET __stdcall QServerGetSocket(QSERVER *ptServer, int nClientId)
{
	QSCLIENT *ptClient;
	DWORD dwBucket;
	SOCKET hSocket;

	dwBucket = ptServer->dwClientHashMask & nClientId;
#line 1833
	FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 1792
	for (ptClient = ptServer->pptClients[dwBucket]; ptClient; ptClient = ptClient->ptNextClient)
	{
		if (ptClient->clientID == nClientId)
		{
			hSocket = ptClient->hSocket;
			LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
			return hSocket;
		}
	}
	LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
	return 0;
}

static __inline BOOL QServerBlocksAddresses(QSERVER *ptServer)
{
	if (!ptServer->fBlockAddresses)
		return FALSE;
	return TRUE;
}

void __stdcall QSHackList(QSERVER *ptServer, int nClientId, const char *pszFile, int nLine)
{
	QSCLIENT *ptClient;
	struct in_addr tAddress;
	DWORD dwBucket;

	if (!QServerBlocksAddresses(ptServer))
		return;
	dwBucket = ptServer->dwClientHashMask & nClientId;
#line 1863
	FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 1819
	for (ptClient = ptServer->pptClients[dwBucket]; ptClient; ptClient = ptClient->ptNextClient)
	{
		if (ptClient->clientID == nClientId)
			break;
	}
	LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
	if (!ptClient)
	{
		QServerTrace("HACK", "[HACKLIST]  Couldn't hacklist client %d (closed) from FILE:%s  LINE:%d", nClientId, pszFile, nLine);
		return;
	}
	tAddress = *(struct in_addr *)&ptClient->dwAddress;
	QServerTrace("HACK", "[HACKLIST]  IP:%s  QSHackList() from FILE:%s  LINE:%d", inet_ntoa(tAddress), pszFile, nLine);
	QServerCloseClient(ptServer, nClientId, pszFile, nLine);
	QServerBlockAddress(ptServer, tAddress, pszFile, nLine);
}

void __stdcall QSHackListIP(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSCLIENT *ptClient;
	DWORD dwBucket;

	if (!QServerBlocksAddresses(ptServer))
		return;
	dwBucket = ptServer->dwClientHashMask & tAddress.s_addr;
#line 1907
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tAddressClientLock);
#line 1850
	for (ptClient = ptServer->pptAddressClients[dwBucket]; ptClient; ptClient = ptClient->ptNextAddress)
	{
		if (ptClient->dwAddress == tAddress.s_addr)
			break;
	}
	LeaveCriticalSection(&ptServer->tAddressClientLock);
	if (ptClient)
	{
		QServerCloseClient(ptServer, ptClient->clientID, pszFile, nLine);
	}
	else
		QServerTrace("HACK", "[HACKLIST]  Client %s is already closed", inet_ntoa(tAddress));
	QServerTrace("HACK", "[HACKLIST]  IP:%s  QSHackListIP() from FILE:%s  LINE:%d", inet_ntoa(tAddress), pszFile, nLine);
	QServerBlockAddress(ptServer, tAddress, pszFile, nLine);
}

void __stdcall QSHackUnlistIP(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine)
{
	if (!ptServer->fBlockAddresses)
		return;
	QServerTrace("HACK", "[HACKLIST]  IP:%s  QSHackUnlistIP() from FILE:%s  LINE:%d", inet_ntoa(tAddress), pszFile, nLine);
	QServerUnblockAddress(ptServer, tAddress, pszFile, nLine);
}

void __stdcall QSHackListSize(QSERVER *ptServer, const char *pszFile, int nLine)
{
	if (!ptServer->fBlockAddresses)
		return;
	QServerTrace("HACK", "[HACKLIST]  Size:%s  QSHackListSize() from FILE:%s  LINE:%d", ptServer->nNumBlocks, pszFile, nLine);
}

void __stdcall QServerClose(QSERVER *ptServer, int nClientId, const char *pszFile, int nLine)
{
	QServerCloseClient(ptServer, nClientId, pszFile, nLine);
}

void __stdcall QSDisconnectIP(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSCLIENT *ptClient;
	DWORD dwBucket;
	CRITICAL_SECTION *ptLock;

	ptLock = &ptServer->tAddressClientLock;
	dwBucket = ptServer->dwClientHashMask & tAddress.s_addr;
#line 1990
	FOG_ENTER_CRITICAL_SECTION(ptLock);
#line 1910
	for (ptClient = ptServer->pptAddressClients[dwBucket]; ptClient; ptClient = ptClient->ptNextAddress)
	{
		if (ptClient->dwAddress == tAddress.s_addr)
			break;
	}
	LeaveCriticalSection(ptLock);
	if (ptClient)
	{
		QServerCloseClient(ptServer, ptClient->clientID, pszFile, nLine);
	}
	else
		QServerTrace("HACK", "[HACKLIST]  Client %s is already closed", inet_ntoa(tAddress));
	QServerTrace("HACK", "[HACKLIST]  IP:%s  QSDisconnectIP() from FILE:%s  LINE:%d", inet_ntoa(tAddress), pszFile, nLine);
}

void __stdcall QServerSetBlockHook(QSERVER *hServer, QSADDRESSHOOK pfnHook)
{
#line 2013
	D2ASSERT(hServer != NULL);
	hServer->pfnBlockHook = pfnHook;
}

QSADDRESSHOOK __stdcall QServerSetUnusedHook(QSERVER *ptServer, QSADDRESSHOOK pfnHook)
{
	ptServer->pfnUnusedHook = pfnHook;
	return pfnHook;
}

void __stdcall QServerSetClientValue(QSERVER *ptServer, int nClientId, DWORD dwValue)
{
	QSCLIENT *ptClient;

	if (!nClientId)
		return;
	ptClient = QServerFindClient(ptServer, nClientId);
	if (ptClient)
		ptClient->dwOwner = dwValue;
}

DWORD __stdcall QServerGetClientValue(QSERVER *ptServer, int nClientId)
{
	QSCLIENT *ptClient;

	if (!nClientId)
		return 0;
	ptClient = QServerFindClient(ptServer, nClientId);
	return !ptClient ? 0 : ptClient->dwOwner;
}

static void __fastcall QServerKick(QSERVER *ptServer, int nClientId, const char *pszFile, int nLine)
{
	QSCLIENT *ptClient;
	DWORD dwBucket;
	DWORD dwAddress;

	if (ptServer->fBlockAddresses == FALSE)
		return;
	dwBucket = ptServer->dwClientHashMask & nClientId;
#line 2172
	FOG_ENTER_CRITICAL_SECTION(&ptServer->ptClientLocks[dwBucket]);
#line 1976
	ptClient = ptServer->pptClients[dwBucket];
	dwAddress = 0;
	while (ptClient != NULL)
	{
		if (ptClient->clientID == nClientId)
		{
			dwAddress = ptClient->dwAddress;
			break;
		}
		ptClient = ptClient->ptNextClient;
		if (ptClient == NULL)
			break;
	}
	LeaveCriticalSection(&ptServer->ptClientLocks[dwBucket]);
	QServerCloseClient(ptServer, nClientId, pszFile, nLine);
	if (dwAddress != 0)
		QServerBlockAddress(ptServer, *(struct in_addr *)&dwAddress, pszFile, nLine);
}

void QServerFreeBlocks(QSERVER *ptServer)
{
	QSBLOCK *ptBlock;
	QSBLOCK *ptNext;
	DWORD i;

#line 2128
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tBlockLock);
#line 1977
	for (i = 0; i < ptServer->dwBlockLists; i++)
	{
		ptBlock = ptServer->pptBlocks[i];
		while (ptBlock)
		{
			ptNext = ptBlock;
			ptBlock = ptBlock->ptNext;
#line 2137
			D2FREE2(ptNext);
#line 2139
		}
		ptServer->pptBlocks[i] = NULL;
	}
	ptServer->nNumBlocks = 0;
	LeaveCriticalSection(&ptServer->tBlockLock);
}

static __inline void QServerAddAddress(QSERVER *ptServer, DWORD *pdwAddress)
{
	QSADDRESS *ptAddress;
	DWORD dwBucket;

	dwBucket = *pdwAddress % ptServer->dwAddressHashSize;
	for (ptAddress = ptServer->pptAddresses[dwBucket]; ptAddress; ptAddress = ptAddress->ptNext)
	{
		if (ptAddress->dwAddress == *pdwAddress)
		{
			ptAddress->nNumConnections++;
			return;
		}
	}
#line 2228
	ptAddress = (QSADDRESS *)D2ALLOC2(sizeof(QSADDRESS));
#line 2230
	ptAddress->dwAddress = *pdwAddress;
	ptAddress->nNumConnections = 1;
	ptAddress->ptNext = ptServer->pptAddresses[dwBucket];
	ptServer->pptAddresses[dwBucket] = ptAddress;
}

static BOOL __fastcall QServerReleaseAddress(QSERVER *ptServer, DWORD *pdwAddress)
{
	QSADDRESS *ptAddress;
	QSADDRESS *ptPrev;
	DWORD dwAddress;
	DWORD dwBucket;

	dwAddress = *pdwAddress;
	dwBucket = dwAddress % ptServer->dwAddressHashSize;
	ptPrev = NULL;
	for (ptAddress = ptServer->pptAddresses[dwBucket]; ptAddress != NULL; ptAddress = ptAddress->ptNext)
	{
		if (ptAddress->dwAddress == dwAddress)
		{
			if (--ptAddress->nNumConnections <= 0)
			{
				if (ptPrev != NULL)
					ptPrev->ptNext = ptAddress->ptNext;
				else
					ptServer->pptAddresses[dwBucket] = ptAddress->ptNext;
#line 2267
				D2FREE2(ptAddress);
#line 2269
			}
			return TRUE;
		}
		ptPrev = ptAddress;
	}
	return FALSE;
}

static __inline void QServerExpireRates(QSERVER *ptServer, DWORD dwNow)
{
	QSRATE *ptRate;
	QSRATE *ptPrev;

#line 2325
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 2283
	while (ptServer->ptRateHead && dwNow - ptServer->ptRateHead->dwWindowTick > 15000)
	{
		ptRate = ptServer->ptRateHead;
		ptServer->ptRateHead = ptRate->ptNext;
#line 2331
		D2FREE2(ptRate);
	}
	ptPrev = ptServer->ptRateHead;
	if (!ptPrev)
	{
		LeaveCriticalSection(&ptServer->tLock);
		return;
	}
	ptRate = ptPrev->ptNext;
	while (ptRate)
	{
		if (dwNow - ptRate->dwWindowTick > 15000)
		{
			ptPrev->ptNext = ptRate->ptNext;
#line 2350
			D2FREE2(ptRate);
			ptRate = ptPrev->ptNext;
		}
		else
		{
			ptPrev = ptRate;
			ptRate = ptRate->ptNext;
		}
	}
	LeaveCriticalSection(&ptServer->tLock);
}

static __inline void QServerFreeRates(QSERVER *ptServer)
{
	QSRATE *ptRate;
	QSRATE *ptFree;

#line 2373
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 2368
	ptRate = ptServer->ptRateHead;
	while (ptRate)
	{
		ptFree = ptRate;
		ptRate = ptRate->ptNext;
#line 2379
		D2FREE2(ptFree);
#line 2379
	}
	ptServer->ptRateHead = NULL;
	LeaveCriticalSection(&ptServer->tLock);
}

void __stdcall QServerValidate(QSERVER *ptServer, const char *pszFile, int nLine)
{
}

BOOL __stdcall QServerInject(QSERVER *ptServer, BYTE *pbData, int nBytes, int nClientId)
{
	QSMSG *ptMsg;
	int nPacketSize;
	int nHeaderSize;
	int nMsgType;
	int nFlood;
	int nResult;

	nHeaderSize = 0;
	nPacketSize = 0;
	nMsgType = 0;
	nFlood = 0;
	nResult = ptServer->pfnParse(pbData, nBytes, &nPacketSize, &nHeaderSize, &nMsgType, &nFlood, 0, 0);
	if (nResult != 2 && nResult != 1)
		return FALSE;
	if (ptServer->ptFreeMsgs)
	{
#line 2461
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 2407
		ptMsg = ptServer->ptFreeMsgs;
		if (ptMsg)
			ptServer->ptFreeMsgs = ptMsg->ptNext;
		else
		{
#line 2467
			ptMsg = (QSMSG *)D2ALLOC2(sizeof(QSMSG));
#line 2467
		}
		LeaveCriticalSection(&ptServer->tLock);
	}
	else
	{
#line 2476
		ptMsg = (QSMSG *)D2ALLOC2(sizeof(QSMSG));
#line 2476
	}
	memcpy(ptMsg->abData, pbData + nHeaderSize, nBytes - nHeaderSize);
	ptMsg->nDataSize = nBytes - nHeaderSize;
	ptMsg->dwArrivalTick = GetTickCount();
	ptMsg->ptNext = NULL;
	ptMsg->nClientId = nClientId;
	if (nMsgType < ptServer->nNumMsgLists)
	{
#line 2495
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 2485
		if (!ptServer->pptMsgTails[nMsgType])
			ptServer->pptMsgHeads[nMsgType] = ptMsg;
		else
			ptServer->pptMsgTails[nMsgType]->ptNext = ptMsg;
		ptServer->pptMsgTails[nMsgType] = ptMsg;
		LeaveCriticalSection(&ptServer->tLock);
	}
	return TRUE;
}

BOOL __stdcall QServerSetBlocking(QSERVER *ptServer, BOOL fBlocking)
{
	ptServer->fBlockAddresses = fBlocking;
	return fBlocking;
}

int __stdcall QServerGetNumMessages(QSERVER *ptServer)
{
	QSMSG *ptMsg;
	int nCount;
	int i;

	nCount = 0;
	if (!ptServer)
		return 0;
#line 2633
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 2511
	for (i = 0; i < ptServer->nNumMsgLists; i++)
	{
		for (ptMsg = ptServer->pptMsgHeads[i]; ptMsg; ptMsg = ptMsg->ptNext)
			nCount++;
	}
	LeaveCriticalSection(&ptServer->tLock);
	return nCount;
}

void __stdcall QServerNothing(struct QSERVER *ptServer)
{
}

void __stdcall QServerNothing2(struct QSERVER *ptServer, DWORD dwValue)
{
}

void __fastcall QServerAddFilter(QSERVER *ptServer, int nBits, DWORD dwAddress)
{
	int i;

	if (ptServer->nNumFilters >= QSERVER_FILTERS)
		return;
	for (i = 0; i < ptServer->nNumFilters; i++)
	{
		if (ptServer->atFilters[i].tNet.s_addr == dwAddress)
			return;
	}
	ptServer->atFilters[ptServer->nNumFilters].tNet.s_addr = dwAddress;
	ptServer->atFilters[ptServer->nNumFilters].nBits = nBits;
	ptServer->nNumFilters++;
}

BOOL __fastcall QServerIsFiltered(QSERVER *ptServer, struct in_addr tAddress)
{
	struct in_addr tNet;
	int i;

	for (i = 0; i < ptServer->nNumFilters; i++)
	{
		tNet = ptServer->atFilters[i].tNet;
		if ((gadwQServerMasks[ptServer->atFilters[i].nBits] & tAddress.s_addr) == tNet.s_addr)
			return TRUE;
	}
	return FALSE;
}

void __fastcall QServerGetStats(QSERVER *ptServer, QSSTATS *ptStats, int nConnections)
{
	int i;

#line 3045
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
#line 2567
	memcpy(ptStats, ptServer->atStats, nConnections * sizeof(QSSTATS));
	LeaveCriticalSection(&ptServer->tStatsLock);
	for (i = 0; i < nConnections; i++)
		ptStats[i].dwConnectionValue = ptServer->adwConnectionValues[i];
}
