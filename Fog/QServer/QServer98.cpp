#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\Fog\\Src\\QServer\\QServer98.cpp"
#include "FogLocal.h"
#include <winsock.h>
#include <stdio.h>
#include "QServer.h"
#include "D2Macros.h"

static DWORD __stdcall sServeThread(void *pContext);

BOOL __fastcall QServer98Start(QSERVER *ptServer, u_short nPort)
{
	SOCKET hSocket;
	SOCKADDR_IN tAddress;
	BOOL fNoDelay;
	BOOL fKeepAlive;
	u_long dwNonBlocking;

	ptServer->nAddressLimit = 1;
	hSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (hSocket == INVALID_SOCKET)
		return FALSE;
	ptServer->ahListenSockets[0] = hSocket;
	fNoDelay = TRUE;
	setsockopt(hSocket, IPPROTO_TCP, TCP_NODELAY, (const char *)&fNoDelay, sizeof(fNoDelay));
	fKeepAlive = TRUE;
	setsockopt(hSocket, SOL_SOCKET, SO_KEEPALIVE, (const char *)&fKeepAlive, sizeof(fKeepAlive));
	dwNonBlocking = 1;
	ioctlsocket(hSocket, FIONBIO, &dwNonBlocking);
	memset(&tAddress, 0, sizeof(tAddress));
	tAddress.sin_family = AF_INET;
	tAddress.sin_port = htons(nPort);
	ptServer->anPorts[0] = nPort;
	if (bind(ptServer->ahListenSockets[0], (SOCKADDR *)&tAddress, sizeof(tAddress)) == SOCKET_ERROR)
	{
		SafesockCloseSocket(hSocket);
		return FALSE;
	}
	if (listen(hSocket, 25) == SOCKET_ERROR)
		SafesockCloseSocket(hSocket);
	ptServer->hMsgEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
	ptServer->ahThreads[0] = CreateThread(NULL, 0, sServeThread, ptServer, 0, &ptServer->adwThreadIds[0]);
	QServerNoteThread(ptServer->adwThreadIds[0], ptServer->ahThreads[0]);
	return TRUE;
}

void __fastcall QServer98Stop(QSERVER *ptServer)
{
#line 96
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 49
	ptServer->afStopThread[0] = TRUE;
	LeaveCriticalSection(&ptServer->tLock);
	WaitForSingleObject(ptServer->ahThreads[0], 2000);
}

BOOL __fastcall QServer98Send(QSERVER *ptServer, QSCLIENT *ptClient, const BYTE *pbData, int nBytes)
{
	if (send(ptClient->hSocket, (const char *)pbData, nBytes, 0) == SOCKET_ERROR)
	{
		WSAGetLastError();
		return FALSE;
	}
	return TRUE;
}

#define QSERVER98_FD_SET(hSocket, ptSet)	\
	do { \
		u_int i; \
		for (i = 0; i < (ptSet)->fd_count; i++) \
		{ \
			if ((ptSet)->fd_array[i] == (hSocket)) \
				break; \
		} \
		if (i == (ptSet)->fd_count) \
		{ \
			if ((ptSet)->fd_count < FD_SETSIZE) \
			{ \
				(ptSet)->fd_array[i] = (hSocket); \
				(ptSet)->fd_count++; \
			} \
		} \
	} while (0)

static __inline void QServer98AddClient(QSERVER *ptServer, SOCKET hSocket, DWORD dwAddress)
{
	QSCLIENT *ptClient;

	ptClient = QSrvAddClient(ptServer, hSocket, dwAddress);
	if (ptServer->pfnAccept)
	{
#line 136
		ptServer->pfnAccept(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
	}
}

static DWORD __stdcall sServeThread(void *pContext)
{
	QSERVER *ptServer;
	QSCLIENT *ptClient;
	QSCLIENT *ptNext;
	fd_set tRead;
	fd_set tExcept;
	struct timeval tTimeout;
	SOCKADDR_IN tAddress;
	char szMessage[100];
	BYTE abDiscard[READ_BUFFER_SIZE];
	SOCKET hSocket;
	SOCKET hAccepted;
	DWORD nBucket;
	int nSkip;
	int nSockets;
	int nResult;
	int nSize;
	DWORD nTries;
	int nError;

	ptServer = (QSERVER *)pContext;
	nBucket = 0;
	nSkip = 0;
	while (1)
	{
		QServerAgeBlocks(ptServer);
		tRead.fd_count = 0;
		tExcept.fd_count = 0;
#line 163
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 171
		QSERVER98_FD_SET(ptServer->ahListenSockets[0], &tRead);
		QSERVER98_FD_SET(ptServer->ahListenSockets[0], &tExcept);
		nSockets = 1;
		ptClient = ptServer->pptClients[nBucket];
		for (; ptClient && nSkip--; ptClient = ptClient->ptNextClient)
			;
		while (nSockets < FD_SETSIZE)
		{
			if (nSockets > ptServer->nNumClients)
				break;
			if (!ptClient)
			{
				nSkip = 0;
				do
				{
					ptClient = ptServer->pptClients[nBucket];
					nBucket = (nBucket + 1) % ptServer->dwClientLists;
				} while (!ptClient);
			}
#line 183
			FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 191
			QSERVER98_FD_SET(ptClient->hSocket, &tRead);
			QSERVER98_FD_SET(ptClient->hSocket, &tExcept);
			ptNext = ptClient->ptNextClient;
#line 188
			FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 195
			ptClient = ptNext;
			nSockets++;
			nSkip++;
		}
		tTimeout.tv_sec = 0;
		tTimeout.tv_usec = 100000 / (ptServer->nNumClients / FD_SETSIZE + 1);
		LeaveCriticalSection(&ptServer->tLock);
		nResult = select(0, &tRead, NULL, &tExcept, &tTimeout);
		if (!nResult)
		{
#line 202
			FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 206
			if (ptServer->afStopThread[0])
			{
				ptServer->afStopThread[0] = FALSE;
				LeaveCriticalSection(&ptServer->tLock);
				OutputDebugStringA("Server thread close #1\n");
				QServerEndThread(0);
				ExitThread(0);
			}
			LeaveCriticalSection(&ptServer->tLock);
			continue;
		}
		if (nResult == SOCKET_ERROR)
			continue;
		while (tExcept.fd_count > 0)
			tExcept.fd_count--;
		while (tRead.fd_count > 0)
		{
			hSocket = tRead.fd_array[--tRead.fd_count];
			if (hSocket == ptServer->ahListenSockets[0])
			{
				int nLength;

				memset(&tAddress, 0, sizeof(tAddress));
				nLength = sizeof(tAddress);
				nTries = 0;
				while (1)
				{
					WSASetLastError(0);
#line 242
					FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 235
					hAccepted = accept(ptServer->ahListenSockets[0], (SOCKADDR *)&tAddress, &nLength);
					if (hAccepted != INVALID_SOCKET)
						break;
					nError = WSAGetLastError();
					if (nError == WSAEWOULDBLOCK)
					{
						if (++nTries > 100)
						{
#line 288
							FogErrorManagerHalt("EWOULDBLOCK 100 times", D2_THIS_FILE, __LINE__);
							exit(-1);
						}
					}
					else
					{
						sprintf(szMessage, "Accept failed.  Error %d", nError);
#line 299
						FogErrorManagerHalt(szMessage, D2_THIS_FILE, __LINE__);
						exit(-1);
					}
					LeaveCriticalSection(&ptServer->tLock);
				}
				if (QServerIsBlocked(ptServer, tAddress.sin_addr))
					SafesockCloseSocket(hAccepted);
				else if (QServerAddressFull(ptServer, &tAddress.sin_addr.s_addr))
				{
#line 257
					QSBanByAddr(ptServer, &tAddress.sin_addr.s_addr, D2_THIS_FILE, __LINE__);
					SafesockCloseSocket(hAccepted);
				}
				else if (!QServerAllowConnect(ptServer, &tAddress.sin_addr.s_addr))
				{
					QServerTrace("HACK", "[HACKLIST] sServerThread(spamming server with reconnects)");
#line 267
					QServerBlockAddress(ptServer, tAddress.sin_addr, D2_THIS_FILE, __LINE__);
					SafesockCloseSocket(hAccepted);
				}
				else
					QServer98AddClient(ptServer, hAccepted, tAddress.sin_addr.s_addr);
				LeaveCriticalSection(&ptServer->tLock);
				continue;
			}
			ptClient = QServerFindSocket(ptServer, hSocket);
#line 313
			FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 277
			if (ptClient)
			{
#line 317
				FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 280
				nSize = ptClient->nMsgBuffSize;
#line 319
				D2ASSERT(nSize >= 0 && nSize < READ_BUFFER_SIZE);
				nResult = recv(hSocket, (char *)ptClient->abMsgBuff + nSize, READ_BUFFER_SIZE - nSize, 0);
#line 322
				FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 322
				if (nResult == SOCKET_ERROR || !nResult)
				{
#line 330
					QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
				}
				else
				{
#line 333
					FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
#line 335
					ptClient->nMsgBuffSize += nResult;
					FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
					QServerParse(ptServer, ptClient);
					SetEvent(ptServer->hMsgEvent);
				}
			}
			else
			{
				nResult = recv(hSocket, (char *)abDiscard, READ_BUFFER_SIZE, 0);
				ErrorManagerLogTo("", "[sServeThread]  Socket %d has no connection (recv() = %d)", hSocket, nResult);
			}
			LeaveCriticalSection(&ptServer->tLock);
		}
	}
}
