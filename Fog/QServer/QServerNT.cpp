#define D2_THIS_FILE "C:\\Src\\Diablo2\\Source\\Fog\\Src\\QServer\\QServerNT.cpp"
#include "FogLocal.h"
#include <winsock.h>
#include "QServer.h"
#include "D2Macros.h"

#define QSERVER_BACKLOG 250
#define QSERVER_RECREATE_TICKS (4 * 24 * 60 * 60 * 1000)
#define QSERVER_RECREATE_ACCEPTS 25000
static DWORD __stdcall QServerNTAcceptThread(void *pContext);
static DWORD __stdcall sAcceptWorkThread(void *pContext);
static DWORD __stdcall QServerNTReadThread(void *pContext);
static BOOL __fastcall QServerNTProcess(QSERVER *ptServer, int nConnection, DWORD dwMilliseconds);
static BOOL __fastcall QServerNTRead(QSERVER *ptServer, QSCLIENT *ptClient, BOOL fLog);
static BOOL __fastcall QServerNTWrite(QSERVER *ptServer, QSCLIENT *ptClient);
static __inline void QServerNTQueue(QSCLIENT *ptClient, const BYTE *pbData, DWORD dwBytes);
static SOCKET __fastcall sQSNTAccept(QSERVER *ptServer, int nConnection, SOCKADDR_IN *ptAddress, int *pnLength, __int64 *pqwStamps);
static __inline void QServerNTAcceptWork(QSERVER *ptServer, int nConnection, SOCKET hNewSocket, SOCKADDR_IN *ptAddress);
LONG WINAPI ErrorManagerExceptionFilter(EXCEPTION_POINTERS *ptException);
void QServerNTRemoveFromQueue(QSCLIENT *ptClient);

BOOL __fastcall QServerNTStart(QSERVER *ptServer, int nPort)
{
	WSADATA tWsaData;

	ptServer->nAddressLimit = 1;
	if (WSAStartup(257, &tWsaData))
		return FALSE;
	return QServerNTAddPort(ptServer, nPort);
}

static __inline BOOL s_GrabConn(QSERVER *ptServer, int nConnection, const char *pszCaller)
{
	const DWORD dwTimeout = 500;
	DWORD dwStartTick;

	dwStartTick = GetTickCount();
	while (InterlockedIncrement(&ptServer->alConnectionUse[nConnection]) > 1)
	{
		Sleep(0);
		InterlockedDecrement(&ptServer->alConnectionUse[nConnection]);
		if (GetTickCount() - dwStartTick >= dwTimeout)
		{
			ErrorManagerLogTo("ERR", "s_GrabConn %d failed after %d ms - (%s)", nConnection, dwTimeout, pszCaller);
			return FALSE;
		}
	}
	return TRUE;
}

SOCKET __fastcall s_CreateServerSocket(int nPort, int nBacklog)
{
	SOCKET hSocket;
	SOCKADDR_IN tAddress;
	BOOL fNoDelay;
	BOOL fKeepAlive;
	BOOL fReuseAddress;
	struct linger tLinger;
	u_long dwNonBlocking;

	hSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (hSocket == INVALID_SOCKET)
	{
		ErrorManagerLog("[SERVER]  s_CreateServerSocket failed on socket() - err=%d", WSAGetLastError());
		return INVALID_SOCKET;
	}
	fNoDelay = TRUE;
	setsockopt(hSocket, IPPROTO_TCP, TCP_NODELAY, (const char *)&fNoDelay, sizeof(fNoDelay));
	fKeepAlive = TRUE;
	setsockopt(hSocket, SOL_SOCKET, SO_KEEPALIVE, (const char *)&fKeepAlive, sizeof(fKeepAlive));
	tLinger.l_onoff = 1;
	tLinger.l_linger = 0;
	setsockopt(hSocket, SOL_SOCKET, SO_LINGER, (const char *)&tLinger, sizeof(tLinger));
	fReuseAddress = TRUE;
	setsockopt(hSocket, SOL_SOCKET, SO_REUSEADDR, (const char *)&fReuseAddress, sizeof(fReuseAddress));
	dwNonBlocking = 1;
	ioctlsocket(hSocket, FIONBIO, &dwNonBlocking);
	memset(&tAddress, 0, sizeof(tAddress));
	tAddress.sin_family = AF_INET;
	tAddress.sin_port = htons(nPort);
	if (bind(hSocket, (SOCKADDR *)&tAddress, sizeof(tAddress)) == SOCKET_ERROR)
	{
		ErrorManagerLog("[SERVER]  s_CreateServerSocket failed on bind() - err=%d", WSAGetLastError());
		SafesockCloseSocket(hSocket);
		return INVALID_SOCKET;
	}
	if (listen(hSocket, nBacklog) == SOCKET_ERROR)
	{
		ErrorManagerLog("[SERVER]  s_CreateServerSocket failed on listen() - err=%d", WSAGetLastError());
		SafesockCloseSocket(hSocket);
		return INVALID_SOCKET;
	}
	return hSocket;
}

SOCKET __fastcall QServerNTAddPort(QSERVER *ptServer, int nPort)
{
	HANDLE hPort;
	SOCKET hSocket;
	QSTHREADARG *ptArg;
	int nConnection;

	hPort = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 0);
#line 180
	D2ASSERT(hPort);
	hSocket = s_CreateServerSocket(nPort, QSERVER_BACKLOG);
	if (hSocket == INVALID_SOCKET)
		return 0;
	nConnection = ptServer->nNumConnections++;
	ptServer->ahPorts[nConnection] = hPort;
	ptServer->anPorts[nConnection] = nPort;
	ptServer->ahListenSockets[nConnection] = hSocket;
	ptServer->adwConnectionValues[nConnection] = 1;
	ptServer->alConnectionUse[nConnection] = 0;
#line 200
	ptArg = (QSTHREADARG *)D2ALLOC2(sizeof(QSTHREADARG));
	ptArg->ptServer = ptServer;
	ptArg->nConnection = nConnection;
	ptServer->ahThreads[nConnection] = CreateThread(NULL, 0, QServerNTAcceptThread, ptArg, 0, &ptServer->adwThreadIds[nConnection]);
	QServerNoteThread(ptServer->adwThreadIds[nConnection], ptServer->ahThreads[nConnection]);
	ErrorManagerLog("Created accept thread ID: %04x for NetServer", ptServer->adwThreadIds[nConnection]);
	if (!ptServer->fAcceptLock)
	{
		InitializeCriticalSection(&ptServer->tAcceptLock);
		ptServer->fAcceptLock = TRUE;
	}
#line 219
	ptArg = (QSTHREADARG *)D2ALLOC2(sizeof(QSTHREADARG));
	ptArg->ptServer = ptServer;
	ptArg->nConnection = nConnection;
	ptServer->ahAcceptWorkThreads[nConnection] = CreateThread(NULL, 0, sAcceptWorkThread, ptArg, 0, &ptServer->adwAcceptWorkThreadIds[nConnection]);
	QServerNoteThread(ptServer->adwAcceptWorkThreadIds[nConnection], ptServer->ahAcceptWorkThreads[nConnection]);
	ErrorManagerLog("Created accept-work thread ID: %04x for NetServer", ptServer->adwAcceptWorkThreadIds[nConnection]);
	if (ptServer->readInThread)
	{
#line 236
		ptArg = (QSTHREADARG *)D2ALLOC2(sizeof(QSTHREADARG));
		ptArg->ptServer = ptServer;
		ptArg->nConnection = nConnection;
		ptServer->ahReadThreads[nConnection] = CreateThread(NULL, 0, QServerNTReadThread, ptArg, 0, &ptServer->adwReadThreadIds[nConnection]);
		QServerNoteThread(ptServer->adwReadThreadIds[nConnection], ptServer->ahReadThreads[nConnection]);
		ErrorManagerLog("Created Thread ID: %04x for Read", ptServer->adwReadThreadIds[nConnection]);
	}
	return hSocket;
}

void __fastcall QSNTResetPort(QSERVER *ptServer, int nPort)
{
	SOCKET hSocket;
	int nError;
	int i;

	for (i = 0; i < QSERVER_CONNECTIONS; i++)
	{
		if (i != 0)
			continue;
		if (!s_GrabConn(ptServer, i, "QSNTResetPort-1"))
			continue;
		if (ptServer->ahListenSockets[i] != INVALID_SOCKET && (nPort == -1 || nPort == ptServer->anPorts[i]))
		{
			hSocket = ptServer->ahListenSockets[i];
			ptServer->ahListenSockets[i] = INVALID_SOCKET;
			if (hSocket != INVALID_SOCKET)
			{
				if (shutdown(hSocket, 2))
				{
					nError = GetLastError();
					if (nError != WSAENOTCONN)
						ErrorManagerLogTo("", "[QSResetPort] shutdown err = %d", nError);
				}
				if (closesocket(hSocket))
					ErrorManagerLogTo("", "[QSResetPort] closesocket err = %d", GetLastError());
			}
		}
		InterlockedDecrement(&ptServer->alConnectionUse[i]);
	}
}

void __fastcall QServerNTStop(QSERVER *ptServer)
{
	HANDLE ahHandles[3 * QSERVER_CONNECTIONS];
	int nHandles;
	int i;

#line 329
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	nHandles = 0;
	for (i = 0; i < QSERVER_CONNECTIONS; i++)
	{
		if (ptServer->ahThreads[i])
			ahHandles[nHandles++] = ptServer->ahThreads[i];
		ptServer->afStopThread[i] = TRUE;
		if (ptServer->ahAcceptWorkThreads[i])
			ahHandles[nHandles++] = ptServer->ahAcceptWorkThreads[i];
		ptServer->afStopAcceptWorkThread[i] = TRUE;
		if (ptServer->readInThread && ptServer->ahReadThreads[i])
			ahHandles[nHandles++] = ptServer->ahReadThreads[i];
		ptServer->afStopReadThread[i] = TRUE;
	}
	LeaveCriticalSection(&ptServer->tLock);
	if (nHandles > 0)
		WaitForMultipleObjects(nHandles, ahHandles, TRUE, 1000);
	for (i = 0; i < QSERVER_CONNECTIONS; i++)
	{
		if (ptServer->ahThreads[i])
		{
			CloseHandle(ptServer->ahThreads[i]);
			ptServer->ahThreads[i] = NULL;
			ptServer->adwThreadIds[i] = 0;
		}
		if (ptServer->ahAcceptWorkThreads[i])
		{
			CloseHandle(ptServer->ahAcceptWorkThreads[i]);
			ptServer->ahAcceptWorkThreads[i] = NULL;
			ptServer->adwAcceptWorkThreadIds[i] = 0;
		}
		DeleteCriticalSection(&ptServer->tAcceptLock);
		memset(&ptServer->tAcceptLock, 0, sizeof(ptServer->tAcceptLock));
		if (ptServer->readInThread && ptServer->ahReadThreads[i])
		{
			CloseHandle(ptServer->ahReadThreads[i]);
			ptServer->ahReadThreads[i] = NULL;
			ptServer->adwReadThreadIds[i] = 0;
		}
	}
}

static __inline void QServerNTAddStepTimes(QSSTATS *ptStats, __int64 *pqwStamps)
{
	__int64 *pqwStepTime;
	int i;

	pqwStepTime = (__int64 *)ptStats->adwStepTime;
	for (i = 1; i < QSSTATS_STAMPS; i++)
	{
		if (!pqwStamps[i])
			pqwStamps[i] = pqwStamps[i - 1];
	}
	for (i = QSSTATS_STAMPS - 1; i > 0; i--)
		pqwStepTime[i] += pqwStamps[i] - pqwStamps[i - 1];
}

static __inline void QServerNTPutAccept(QSERVER *ptServer, int nConnection, SOCKET hSocket, SOCKADDR_IN *ptAddress)
{
	QSACCEPT *ptAccept;

#line 590
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tAcceptLock);
	ptAccept = ptServer->ptFreeAccepts;
	if (!ptAccept)
#line 595
		ptAccept = (QSACCEPT *)D2ALLOC2(sizeof(QSACCEPT));
	else
		ptServer->ptFreeAccepts = ptAccept->ptNext;
	ptAccept->tAddress = *ptAddress;
	ptAccept->hSocket = hSocket;
	ptAccept->ptNext = ptServer->aptAccepts[nConnection];
	ptServer->aptAccepts[nConnection] = ptAccept;
	LeaveCriticalSection(&ptServer->tAcceptLock);
}

static __inline BOOL QServerNTGetAccept(QSERVER *ptServer, int nConnection, SOCKET *phSocket, SOCKADDR_IN *ptAddress)
{
	QSACCEPT *ptAccept;
	BOOL fFound;

	fFound = FALSE;
	*phSocket = INVALID_SOCKET;
#line 721
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tAcceptLock);
	ptAccept = ptServer->aptAccepts[nConnection];
	if (ptAccept)
	{
		ptServer->aptAccepts[nConnection] = ptAccept->ptNext;
		fFound = TRUE;
		*phSocket = ptAccept->hSocket;
		*ptAddress = ptAccept->tAddress;
		ptAccept->ptNext = ptServer->ptFreeAccepts;
		ptServer->ptFreeAccepts = ptAccept;
	}
	LeaveCriticalSection(&ptServer->tAcceptLock);
	return fFound;
}

static DWORD __stdcall QServerNTAcceptThread(void *pContext)
{
	QSTHREADARG *ptArg;
	QSERVER *ptServer;
	fd_set tRead;
	struct timeval tTimeout;
	SOCKADDR_IN tAddress;
	__int64 aqwStamps[QSSTATS_STAMPS];
	LARGE_INTEGER qwStart;
	LARGE_INTEGER qwEnd;
	LARGE_INTEGER tNext;
	SOCKET hSocket;
	SOCKET hNewSocket;
	DWORD dwNow;
	DWORD dwRecreateTick;
	DWORD dwRecreateAccepts;
	DWORD dwAccepts;
	int nConnection;
	int nResult;
	int nLength;
	int nError;

	ptArg = (QSTHREADARG *)pContext;
	ptServer = ptArg->ptServer;
	nConnection = ptArg->nConnection;
#line 399
	D2FREE2(ptArg);
	ErrorManagerLog("Started sAcceptThread:conn=%d socket=%d", nConnection, ptServer->ahListenSockets[nConnection]);
	dwRecreateTick = GetTickCount();
	dwRecreateAccepts = 0;
	dwAccepts = 0;
	tNext.HighPart = GetTickCount();
	while (1)
	{
		if (ptServer->afStopThread[nConnection])
		{
#line 437
			FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
			ptServer->afStopThread[nConnection] = FALSE;
			LeaveCriticalSection(&ptServer->tLock);
			break;
		}
		dwNow = GetTickCount();
		if (abs((int)(tNext.HighPart - dwNow)) > 2000)
			tNext.HighPart = dwNow;
		if ((int)(tNext.HighPart - dwNow) > 0)
		{
			Sleep(10);
			continue;
		}
		if (nConnection == 0)
		{
			if (dwNow - dwRecreateTick >= QSERVER_RECREATE_TICKS || dwAccepts - dwRecreateAccepts >= QSERVER_RECREATE_ACCEPTS)
			{
				ErrorManagerLogTo("", "Recreating listener %d (%d accepts, %d sec)", nConnection, dwAccepts - dwRecreateAccepts, (dwNow - dwRecreateTick) / 1000);
				if (!s_GrabConn(ptServer, nConnection, "sAcceptThread-1"))
					dwRecreateTick = dwNow - QSERVER_RECREATE_TICKS;
				else
				{
					dwRecreateTick = GetTickCount();
					dwRecreateAccepts = dwAccepts;
					hSocket = ptServer->ahListenSockets[nConnection];
					ptServer->ahListenSockets[nConnection] = INVALID_SOCKET;
					if (hSocket != INVALID_SOCKET)
					{
						nError = shutdown(hSocket, 2);
						if (nError)
						{
							nError = GetLastError();
							if (nError != WSAENOTCONN)
								ErrorManagerLogTo("", "[sAcceptThread] shutdown err = %d", nError);
						}
						nError = closesocket(hSocket);
						if (nError)
						{
							nError = GetLastError();
							ErrorManagerLogTo("", "[sAcceptThread] closesocket err = %d", nError);
						}
					}
					hSocket = s_CreateServerSocket(ptServer->anPorts[nConnection], QSERVER_BACKLOG);
					if (hSocket == INVALID_SOCKET)
						ErrorManagerLogTo("", "[sAcceptThread] Could not recreate socket err =%d", GetLastError());
					ptServer->ahListenSockets[nConnection] = hSocket;
					InterlockedDecrement(&ptServer->alConnectionUse[nConnection]);
				}
			}
		}
		if (ptServer->ahListenSockets[nConnection] == INVALID_SOCKET)
		{
			if (dwNow - dwRecreateTick > 5000)
				dwRecreateTick = dwNow - QSERVER_RECREATE_TICKS;
			Sleep(10);
			continue;
		}
		if (nConnection == 0)
		{
			QServerAgeBlocks(ptServer);
			CriticalSectionTimerDump();
		}
		tRead.fd_array[0] = ptServer->ahListenSockets[nConnection];
		tRead.fd_count = 1;
		tTimeout.tv_sec = 0;
		tTimeout.tv_usec = 0;
		nResult = select(0, &tRead, NULL, NULL, &tTimeout);
		if (nResult == SOCKET_ERROR)
			break;
		if (nResult)
		{
			QueryPerformanceCounter(&qwStart);
			hNewSocket = sQSNTAccept(ptServer, nConnection, &tAddress, &nLength, aqwStamps);
			dwAccepts++;
			QueryPerformanceCounter(&qwEnd);
#line 571
			FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
			*(__int64 *)ptServer->atStats[nConnection].adwAcceptTime += qwEnd.QuadPart - qwStart.QuadPart;
			QServerNTAddStepTimes(&ptServer->atStats[nConnection], aqwStamps);
			LeaveCriticalSection(&ptServer->tStatsLock);
			if (hNewSocket != INVALID_SOCKET)
				QServerNTPutAccept(ptServer, nConnection, hNewSocket, &tAddress);
			tNext.QuadPart += ((__int64)1000 << 32) / 250;
		}
		else
			Sleep(20);
	}
	QServerEndThread(0);
	return TRUE;
}

static DWORD __stdcall sAcceptWorkThread(void *pContext)
{
	QSTHREADARG *ptArg;
	QSERVER *ptServer;
	SOCKET hNewSocket;
	int nConnection;

	ptArg = (QSTHREADARG *)pContext;
	ptServer = ptArg->ptServer;
	nConnection = ptArg->nConnection;
#line 699
	D2FREE2(ptArg);
	ErrorManagerLog("Started sAcceptWorkThread:conn=%d", nConnection);
	while (1)
	{
		SOCKADDR_IN tAddress;

		if (ptServer->afStopAcceptWorkThread[nConnection])
		{
#line 711
			FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
			ptServer->afStopAcceptWorkThread[nConnection] = FALSE;
			LeaveCriticalSection(&ptServer->tLock);
			QServerEndThread(0);
			return TRUE;
		}
		if (QServerNTGetAccept(ptServer, nConnection, &hNewSocket, &tAddress))
			QServerNTAcceptWork(ptServer, nConnection, hNewSocket, &tAddress);
		else
			Sleep(20);
	}
}

BOOL __fastcall QServerNTSend(QSERVER *ptServer, QSCLIENT *ptClient, const BYTE *pbData, DWORD dwBytes)
{
	int nClientId;
	int nSent;

#line 875
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 666
	ptClient->dwWriteTime = AsyncDataGetTime();
	if (ptClient->ptSendQueue)
		QServerNTQueue(ptClient, pbData, dwBytes);
	else
	{
		if (ptClient->hSocket == INVALID_SOCKET)
		{
			nClientId = ptClient->clientID;
#line 906
			FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 907
			QServerCloseClient(ptServer, nClientId, D2_THIS_FILE, __LINE__);
			QServerClientRelease(ptServer, ptClient);
			return FALSE;
		}
		nSent = send(ptClient->hSocket, (const char *)pbData, dwBytes, 0);
		if (nSent == SOCKET_ERROR)
		{
			if (WSAGetLastError() != WSAEWOULDBLOCK)
			{
				nClientId = ptClient->clientID;
#line 923
				FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 927
				QServerCloseClient(ptServer, nClientId, D2_THIS_FILE, __LINE__);
				return FALSE;
			}
			nSent = 0;
		}
		if ((DWORD)nSent < dwBytes)
		{
			QServerNTQueue(ptClient, pbData + nSent, dwBytes - nSent);
			QServerNTWrite(ptServer, ptClient);
		}
	}
#line 978
	FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 939
	return TRUE;
}

static DWORD __stdcall QServerNTReadThread(void *pContext)
{
	QSTHREADARG *ptArg;
	QSERVER *ptServer;
	int nConnection;
	DWORD dwSleep;

	ptArg = (QSTHREADARG *)pContext;
	ptServer = ptArg->ptServer;
	nConnection = ptArg->nConnection;
#line 1052
	D2FREE2(ptArg);
#line 1053
	D2ASSERT(ptServer->readInThread);
#line 1052
	ErrorManagerLog("Started sReadThread:conn=%d", nConnection);
	while (1)
	{
		if (ptServer->afStopReadThread[nConnection])
			break;
		dwSleep = 20;
		if (InterlockedIncrement(&ptServer->alConnectionUse[nConnection]) == 1 && ptServer->ahListenSockets[nConnection] != INVALID_SOCKET)
		{
			QServerNTProcess(ptServer, nConnection, 50);
			dwSleep = 0;
		}
		InterlockedDecrement(&ptServer->alConnectionUse[nConnection]);
		if (dwSleep)
			Sleep(dwSleep);
	}
#line 1060
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 1060
	ptServer->afStopReadThread[nConnection] = FALSE;
	LeaveCriticalSection(&ptServer->tLock);
	QServerEndThread(0);
	return TRUE;
}

BOOL __fastcall QServerNTPump(QSERVER *ptServer, DWORD dwMilliseconds)
{
	int i;

	if (ptServer->readInThread)
		return TRUE;
	for (i = 0; i < QSERVER_CONNECTIONS; i++)
	{
		if (InterlockedIncrement(&ptServer->alConnectionUse[i]) == 1 && ptServer->ahListenSockets[i] != INVALID_SOCKET)
			QServerNTProcess(ptServer, i, dwMilliseconds);
		InterlockedDecrement(&ptServer->alConnectionUse[i]);
	}
	return TRUE;
}

static BOOL __fastcall QServerNTProcess(QSERVER *ptServer, int nConnection, DWORD dwMilliseconds)
{
	QSCLIENT *ptClient;
	QSCLIENT *ptOwner;
	const char *pszType;
	DWORD dwStart;
	DWORD dwBytes;
	DWORD dwKey;
	DWORD dwTag;
	DWORD dwError;
	BOOL fResult;
	BOOL fOk;
	BOOL fRead;
	BOOL fWrite;

	fResult = FALSE;
	dwStart = GetTickCount();
	while (TRUE)
	{
		OVERLAPPED *ptOverlapped;

		if (dwStart - GetTickCount() > 100)
			break;
		ptClient = NULL;
		fOk = GetQueuedCompletionStatus(ptServer->ahPorts[nConnection], &dwBytes, &dwKey, &ptOverlapped, dwMilliseconds);
		fRead = FALSE;
		fWrite = FALSE;
		if (fOk || ptOverlapped)
		{
			ptClient = QServerFindClient(ptServer, dwKey);
			if (!ptClient)
			{
				QServerTrace("REF", "GQCS0 NULL ptClient  nClientId=%d", dwKey);
				dwMilliseconds = 0;
				continue;
			}
			if (ptClient->lRefCount < 1 || ptClient->lRefCount >= 3)
				QServerTrace("REF", "GQCS1 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
			ptOwner = NULL;
			dwTag = *(DWORD *)(ptOverlapped + 1);
			fRead = (dwTag & 1) == 1;
			fWrite = (dwTag & 3) == 2;
			if (fRead)
				ptOwner = CONTAINING_RECORD(ptOverlapped, QSCLIENT, tReadOverlapped);
			else if (fWrite)
				ptOwner = CONTAINING_RECORD(ptOverlapped, QSCLIENT, tWriteOverlapped);
			if (ptClient != ptOwner)
				QServerTrace("", "GQCS1b nClientId %d does not match overlapped ptClient 0x%08X %d", dwKey, ptClient, dwTag);
		}
		dwError = GetLastError();
		if (fOk)
		{
			if (!dwBytes)
			{
				if (fRead)
					pszType = "READ";
				else if (fWrite)
					pszType = "WRITE";
				else
					pszType = "*UNKNOWN*";
				QServerTrace("QSRV", "[NTRdQ]          0 bytes on client %d refcount=%d %s", ptClient->clientID, ptClient->lRefCount, pszType);
				if (ptClient->hSocket != INVALID_SOCKET)
				{
#line 1242
					QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
#line 1224
				}
				if (ptClient->lRefCount != 1)
					QServerTrace("REF", "GQCS2b client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
				QServerClientRelease(ptServer, ptClient);
			}
			else if (fWrite)
			{
				QServerNTRemoveFromQueue(ptClient);
#line 1267
				FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 1233
				if (!ptClient->fClosing)
					QServerNTWrite(ptServer, ptClient);
#line 1273
				FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 1236
				QServerClientRelease(ptServer, ptClient);
			}
			else if (fRead)
			{
#line 1286
				FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 1237
				ptClient->readOverlappedTag &= ~4;
				ptClient->nMsgBuffSize += dwBytes;
				ptClient->dwReadTime = AsyncDataGetTime();
#line 1293
				FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 1241
				QServerParse(ptServer, ptClient);
				fResult = TRUE;
				if (!ptClient->fClosing)
					QServerNTRead(ptServer, ptClient, FALSE);
				QServerClientRelease(ptServer, ptClient);
			}
			else
			{
				ErrorManagerLog("WARNING: IO Completion on unknown overlapped structure.");
				ErrorManagerLog("  IOCP = 0x%08X/0x%08X, ptClient = 0x%08X/0x%08X.", CONTAINING_RECORD(ptOverlapped, QSCLIENT, tReadOverlapped), ptOverlapped, ptClient, &ptClient->tReadOverlapped);
				QServerTrace("QSRV", "WARNING: IO Completion on unknown overlapped structure.");
				QServerTrace("QSRV", "  IOCP = 0x%08X/0x%08X, ptClient = 0x%08X/0x%08X.", CONTAINING_RECORD(ptOverlapped, QSCLIENT, tReadOverlapped), ptOverlapped, ptClient, &ptClient->tReadOverlapped);
			}
		}
		else if (ptOverlapped && ptClient)
		{
			QServerTrace("QSRV", "[NTRdQ]          I/O err %d on client %d refcount=%d", dwError, ptClient->clientID, ptClient->lRefCount);
			if (ptClient->lRefCount <= 1)
				QServerTrace("REF", "GQCS3 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 1336
			QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
#line 1325
			if (ptClient->lRefCount != 1)
				QServerTrace("REF", "GQCS4 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
			QServerClientRelease(ptServer, ptClient);
		}
		else
		{
			if (dwError == WAIT_TIMEOUT)
				break;
#line 1347
			D2ASSERT(0);
#line 1336
		}
		dwMilliseconds = 0;
	}
	return fResult;
}

static BOOL __fastcall QServerNTRead(QSERVER *ptServer, QSCLIENT *ptClient, BOOL fLog)
{
	BYTE *pbBuffer;
	DWORD dwBuffLeft;
	DWORD dwError;
	int nClientId;
	BOOL fResult;

#line 1368
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
	pbBuffer = ptClient->abMsgBuff + ptClient->nMsgBuffSize;
	dwBuffLeft = READ_BUFFER_SIZE - ptClient->nMsgBuffSize;
	if (dwBuffLeft <= 0)
	{
		if (fLog)
			ErrorManagerLogTo("READ", "[sQSNTRead] dwBuffLeft <= 0");
		if (ptClient->lRefCount != 1)
			QServerTrace("REF", "QR1 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 1382
		QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
#line 1384
		FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
		return FALSE;
	}
#line 1390
	D2ASSERT((ptClient->readOverlappedTag & 4) == 0);
	ptClient->readOverlappedTag |= 4;
#line 1393
	D2ASSERT(!ptClient->tReadOverlapped.hEvent);
	if (ptClient->hSocket == INVALID_SOCKET)
	{
		if (fLog)
			ErrorManagerLogTo("READ", "[sQSNTRead] client %d: ptClient->hSocket == INVALID_SOCKET", ptClient->clientID);
		nClientId = ptClient->clientID;
#line 1406
		FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
		QServerCloseClient(ptServer, nClientId, D2_THIS_FILE, __LINE__);
		QServerClientRelease(ptServer, ptClient);
		return FALSE;
	}
	QServerClientAddRef(ptServer, ptClient);
	fResult = ReadFile((HANDLE)ptClient->hSocket, pbBuffer, dwBuffLeft, &ptClient->dwBytesRead, &ptClient->tReadOverlapped);
	if (!fResult)
	{
		dwError = GetLastError();
		if (dwError == ERROR_IO_PENDING)
			fResult = TRUE;
	}
	if (fResult)
	{
#line 1449
		FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
		return fResult;
	}
	if (fLog)
		ErrorManagerLogTo("READ", "[sQSNTRead] client %d (%s): ReadFile() err = %d", ptClient->clientID, inet_ntoa(*(struct in_addr *)&ptClient->dwAddress), dwError);
	if (ptClient->lRefCount <= 1)
		QServerTrace("REF", "QR2 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
	QServerClientRelease(ptServer, ptClient);
	if (ptClient->lRefCount != 1)
		QServerTrace("REF", "QR3 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 1443
	QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
	return FALSE;
}

static __inline void QServerNTQueue(QSCLIENT *ptClient, const BYTE *pbData, DWORD dwBytes)
{
	QSSENDBUF *ptBuffer;
	QSSENDBUF *ptTail;

#line 1459
	ptBuffer = (QSSENDBUF *)D2ALLOC2(dwBytes + sizeof(QSSENDBUF));
	memcpy(ptBuffer + 1, pbData, dwBytes);
	ptBuffer->dwDataSize = dwBytes;
	ptBuffer->ptNext = NULL;
	if (!ptClient->ptSendQueue)
		ptClient->ptSendQueue = ptBuffer;
	else
	{
		for (ptTail = ptClient->ptSendQueue; ptTail->ptNext; ptTail = ptTail->ptNext)
			;
		ptTail->ptNext = ptBuffer;
	}
}

static SOCKET __fastcall sQSNTAccept(QSERVER *ptServer, int nConnection, SOCKADDR_IN *ptAddress, int *pnLength, __int64 *pqwStamps)
{
	EXCEPTION_RECORD tExceptionRecord;
	CONTEXT tExceptionContext;
	EXCEPTION_POINTERS tPointers;
	EXCEPTION_POINTERS *ptInfo;
	DWORD dwCode;
	SOCKET hNewSocket;

	memset(pqwStamps, 0, QSSTATS_STAMPS * sizeof(__int64));
	QueryPerformanceCounter((LARGE_INTEGER *)&pqwStamps[0]);
	*pnLength = sizeof(SOCKADDR_IN);
	memset(ptAddress, 0, sizeof(SOCKADDR_IN));
#line 1526
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
	ptServer->atStats[nConnection].dwAccepts++;
	LeaveCriticalSection(&ptServer->tStatsLock);
	hNewSocket = 0;
	dwCode = 0;
	tPointers.ExceptionRecord = &tExceptionRecord;
	tPointers.ContextRecord = &tExceptionContext;
	__try
	{
		hNewSocket = accept(ptServer->ahListenSockets[nConnection], (SOCKADDR *)ptAddress, pnLength);
	}
	__except (dwCode = GetExceptionCode(), ptInfo = GetExceptionInformation(), tExceptionRecord = *ptInfo->ExceptionRecord, tExceptionContext = *ptInfo->ContextRecord, EXCEPTION_EXECUTE_HANDLER)
	{
		ErrorManagerLogTo("", "");
		ErrorManagerLogTo("", "******** sQSNTAccept() caught accept exception %08X *********", dwCode);
		ErrorManagerLogTo("", "");
		__try
		{
			if (dwCode != 0xe0000002)
				ErrorManagerExceptionFilter(&tPointers);
		}
		__except (EXCEPTION_EXECUTE_HANDLER)
		{
			ErrorManagerLogTo("", "sQSNTAccept() exception handler: logging failed");
		}
		__try
		{
			ErrorManagerLogTo("", "Trying to recreate server socket for connection %d", nConnection);
			if (s_GrabConn(ptServer, nConnection, "sQSNTAccept-1"))
			{
				SOCKET hSocket;
				int nError;

				hSocket = ptServer->ahListenSockets[nConnection];
				ptServer->ahListenSockets[nConnection] = INVALID_SOCKET;
				nError = shutdown(hSocket, 2);
				if (nError)
				{
					nError = GetLastError();
					if (nError != WSAENOTCONN)
						ErrorManagerLogTo("", "shutdown err =%d", nError);
				}
				nError = closesocket(hSocket);
				if (nError)
				{
					nError = GetLastError();
					ErrorManagerLogTo("", "closesocket err =%d", nError);
				}
				hSocket = s_CreateServerSocket(ptServer->anPorts[nConnection], QSERVER_BACKLOG);
				if (hSocket == INVALID_SOCKET)
					return 0;
				ptServer->ahListenSockets[nConnection] = hSocket;
				InterlockedDecrement(&ptServer->alConnectionUse[nConnection]);
			}
		}
		__except (EXCEPTION_EXECUTE_HANDLER)
		{
			InterlockedDecrement(&ptServer->alConnectionUse[nConnection]);
			ErrorManagerLogTo("", "crashed while trying to recreate server socket");
		}
	}
	QueryPerformanceCounter((LARGE_INTEGER *)&pqwStamps[1]);
	if (hNewSocket == INVALID_SOCKET)
	{
		DWORD dwError;

#line 1607
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
		ptServer->atStats[nConnection].dwAcceptErrors++;
		LeaveCriticalSection(&ptServer->tStatsLock);
		dwError = WSAGetLastError();
		return INVALID_SOCKET;
	}
	return hNewSocket;
}

static __inline void QServerNTAcceptWork(QSERVER *ptServer, int nConnection, SOCKET hNewSocket, SOCKADDR_IN *ptAddress)
{
	__int64 aqwStamps[QSSTATS_STAMPS];
	QSCLIENT *ptClient;
	u_long dwNonBlocking;
	const char *pszReason;
	int nReason;

	memset(aqwStamps, 0, sizeof(aqwStamps));
#line 1646
	D2ASSERT(hNewSocket != INVALID_SOCKET);
	nReason = 0;
	if (QServerIsBlocked(ptServer, ptAddress->sin_addr))
		nReason = 1;
	QueryPerformanceCounter((LARGE_INTEGER *)&aqwStamps[2]);
	if (!nReason && QServerAddressFull(ptServer, &ptAddress->sin_addr.s_addr))
	{
#line 1665
		QSBanByAddr(ptServer, &ptAddress->sin_addr.s_addr, D2_THIS_FILE, __LINE__);
		nReason = 2;
	}
	QueryPerformanceCounter((LARGE_INTEGER *)&aqwStamps[3]);
	if (!nReason && !QServerAllowConnect(ptServer, &ptAddress->sin_addr.s_addr) && !QServerIsFiltered(ptServer, ptAddress->sin_addr))
	{
#line 1674
		QServerBlockAddress(ptServer, ptAddress->sin_addr, D2_THIS_FILE, __LINE__);
		nReason = 3;
	}
	QueryPerformanceCounter((LARGE_INTEGER *)&aqwStamps[4]);
	if (nReason)
	{
#line 1681
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
		ptServer->atStats[nConnection].dwRejects++;
		LeaveCriticalSection(&ptServer->tStatsLock);
		if (nReason == 2 || nReason == 3)
		{
			if (nReason == 1)
				pszReason = "user on hack list";
			else if (nReason == 2)
				pszReason = "user logged on twice";
			else
				pszReason = "user spamming with reconnects";
			QServerTrace("HACK", "[sQSNTAccept]               *** Deleted socket %d (%s) - %s ***", hNewSocket, inet_ntoa(ptAddress->sin_addr), pszReason);
		}
		SafesockCloseSocket(hNewSocket);
	}
	else
	{
		ptClient = QSrvAddClient(ptServer, hNewSocket, ptAddress->sin_addr.s_addr);
		ptClient->nConnection = nConnection;
		QueryPerformanceCounter((LARGE_INTEGER *)&aqwStamps[5]);
		dwNonBlocking = 1;
		ioctlsocket(hNewSocket, FIONBIO, &dwNonBlocking);
#line 1715
		D2ASSERT(ptClient->hSocket == hNewSocket);
		CreateIoCompletionPort((HANDLE)hNewSocket, ptServer->ahPorts[nConnection], ptClient->clientID, 0);
		QueryPerformanceCounter((LARGE_INTEGER *)&aqwStamps[6]);
		if (!QServerNTRead(ptServer, ptClient, TRUE))
		{
#line 1724
			FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
			ptServer->atStats[nConnection].dwReadFails++;
			LeaveCriticalSection(&ptServer->tStatsLock);
		}
		else
		{
			QueryPerformanceCounter((LARGE_INTEGER *)&aqwStamps[7]);
			if (ptServer->pfnAccept)
			{
#line 1736
				ptServer->pfnAccept(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
			}
			QueryPerformanceCounter((LARGE_INTEGER *)&aqwStamps[8]);
#line 1739
			FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
			ptServer->atStats[nConnection].dwAccepted++;
			LeaveCriticalSection(&ptServer->tStatsLock);
		}
	}
	aqwStamps[0] = aqwStamps[2];
	QServerNTAddStepTimes(&ptServer->atStats[nConnection], aqwStamps);
}

static BOOL __fastcall QServerNTWrite(QSERVER *ptServer, QSCLIENT *ptClient)
{
	DWORD dwWritten;
	DWORD dwError;
	BOOL fResult;
	QSSENDBUF *ptBuffer;

	if (!ptClient->ptSendQueue)
		return TRUE;
	QServerClientAddRef(ptServer, ptClient);
	ptBuffer = ptClient->ptSendQueue;
#line 1767
	D2ASSERT(ptClient->hSocket != INVALID_SOCKET);
#line 1621
	fResult = WriteFile((HANDLE)ptClient->hSocket, ptBuffer + 1, ptBuffer->dwDataSize, &dwWritten, &ptClient->tWriteOverlapped);
	dwError = GetLastError();
	if (!fResult && dwError != ERROR_IO_PENDING)
	{
		if (ptClient->lRefCount <= 1)
			QServerTrace("REF", "QW1 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
		QServerClientRelease(ptServer, ptClient);
		if (ptClient->lRefCount != 1)
			QServerTrace("REF", "QW2 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 1782
		QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
#line 1641
		return FALSE;
	}
	if (dwError == ERROR_IO_PENDING)
	{
		if (ptClient->writeOverlappedTag & 4)
			ErrorManagerLogTo("", "[sQSNTWriteFromQueue] Two writes in progress at the same time");
		ptClient->writeOverlappedTag |= 4;
	}
	return TRUE;
}

void QServerNTRemoveFromQueue(QSCLIENT *ptClient)
{
	QSSENDBUF *ptBuffer;

#line 1811
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 1652
	ptBuffer = ptClient->ptSendQueue;
	if (!ptBuffer)
		ErrorManagerLogTo("", "[sQSNTRemoveFromQueue] ptClient->ptWriteHead is NULL!");
	else
		ptClient->ptSendQueue = ptBuffer->ptNext;
	ptClient->writeOverlappedTag &= ~4;
#line 1828
	FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 1659
	if (ptBuffer)
#line 1859
		D2FREE2(ptBuffer);
#line 1782
}
