#define D2_THIS_FILE "C:\\D2\\Source\\D2Net\\SRC\\Client.cpp"
#include <string.h>
#include "D2Net.h"
#include "FogImports.h"
#include "StormImports.h"
#include "D2Macros.h"

struct D2NETCLIENT
{
	BYTE abBuffer[1976];
	DWORD dwBufferedBytes;
};

static CRITICAL_SECTION sgtClientLock;
static D2NETMSG *sgptQueue0;
static SOCKADDR_IN sgtServerAddr;
static D2NETMSG *sgptQueue1;
static D2NETCLIENT *sgptClient;
static HANDLE sghReceiveThread;
static SOCKET sghSocket;
static HANDLE sghConnectThread;
static WSADATA sgtWsaData;
static DWORD sgdwThreadId;
static BOOL sgfClientStop;
static DWORD sgdwClientState;

DWORD WINAPI ClientReceiveThread(void *pParam);

void __fastcall ClientSetState(DWORD dwState)
{
	if (!D2NetIsLocal())
	{
#line 65
		FOG_ENTER_CRITICAL_SECTION(&sgtClientLock);
		sgdwClientState = dwState;
		LeaveCriticalSection(&sgtClientLock);
	}
}

DWORD WINAPI D2NetGetRemoteConnection(void)
{
	DWORD dwState;

	if (D2NetIsLocal())
		return 1;
	if (!sgptClient)
		return 0;
#line 81
	FOG_ENTER_CRITICAL_SECTION(&sgtClientLock);
	dwState = sgdwClientState;
	LeaveCriticalSection(&sgtClientLock);
	return dwState;
}

DWORD WINAPI ClientConnectThread(void *pParam)
{
	sgfClientStop = FALSE;
	if (WSAStartup(257, &sgtWsaData))
	{
#line 102
		D2FATAL("WSAStartup");
	}
	sghSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (sghSocket == INVALID_SOCKET)
	{
		WSAGetLastError();
#line 108
		D2FATAL("Socket");
	}
	memset(&sgtServerAddr, 0, sizeof(sgtServerAddr));
	sgtServerAddr.sin_family = AF_INET;
	sgtServerAddr.sin_port = htons(4000);
	sgtServerAddr.sin_addr.s_addr = inet_addr(SafesockResolve((const char *)pParam));
	if (connect(sghSocket, (SOCKADDR *)&sgtServerAddr, sizeof(sgtServerAddr)) == SOCKET_ERROR)
		sghSocket = 0;
	return 1;
}

int WINAPI ClientPollConnect(void)
{
	if (D2NetIsLocal())
		return 2;
	if (!WaitForSingleObject(sghConnectThread, 100))
	{
		if (sghSocket)
		{
			ClientSetState(1);
			sghReceiveThread = CreateThread(NULL, 0, ClientReceiveThread, NULL, 0, &sgdwThreadId);
			SetThreadPriority(sghReceiveThread, THREAD_PRIORITY_ABOVE_NORMAL);
			return 2;
		}
		return 0;
	}
	return 1;
}

DWORD WINAPI D2NetClientInit(int nMode, const char *pszHost)
{
	sgptQueue1 = NULL;
	sgptQueue0 = NULL;
	InitializeCriticalSection(&sgtClientLock);
#line 194
	sgptClient = (D2NETCLIENT *)D2ALLOC2(sizeof(D2NETCLIENT));
	memset(sgptClient, 0, sizeof(D2NETCLIENT));
	D2NetSetMode(nMode);
	if (D2NetIsLocal())
	{
		D2NetLocalAck();
		return TRUE;
	}
	sghConnectThread = CreateThread(NULL, 0, ClientConnectThread, (void *)pszHost, 0, &sgdwThreadId);
	return (DWORD)(INT_PTR)sghConnectThread;
}

int WINAPI D2NetClientClose(void)
{
	int nResult;

#line 214
	FOG_ENTER_CRITICAL_SECTION(&sgtClientLock);
	if (sgptClient)
	{
#line 215
		D2FREE2(sgptClient);
	}
	sgptClient = NULL;
	sgfClientStop = TRUE;
	LeaveCriticalSection(&sgtClientLock);
	WaitForSingleObject(sghReceiveThread, 6000);
	D2NetFlush(&sgtClientLock, &sgptQueue0);
	D2NetFlush(&sgtClientLock, &sgptQueue1);
#line 231
	FOG_ENTER_CRITICAL_SECTION(&sgtClientLock);
	DeleteCriticalSection(&sgtClientLock);
	nResult = D2NetIsLocal();
	if (!nResult)
	{
		nResult = SafesockCloseSocket(sghSocket);
		sghSocket = 0;
		if (nResult == SOCKET_ERROR)
			return WSAGetLastError();
	}
	return nResult;
}

int WINAPI ClientReceiveGameMessage(BYTE *pbBuffer, DWORD dwSize)
{
	return D2NetDequeue(&sgtClientLock, &sgptQueue1, pbBuffer, dwSize);
}

int WINAPI D2NetGetCltSysMsg(BYTE *pbBuffer, DWORD dwSize)
{
	return D2NetDequeue(&sgtClientLock, &sgptQueue0, pbBuffer, dwSize);
}

void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		StormSMemFree(pMemory, "delete", -1, 0);
}

void *__cdecl operator new(unsigned int nSize)
{
	return StormSMemAlloc(nSize, "new", -1, 0);
}

DWORD WINAPI ClientReceiveThread(void *pParam)
{
	fd_set tRead;
	fd_set tExcept;
	struct timeval tTimeout;
	D2NETMSG *ptMsg;
	D2NETMSG *ptTail;
	BOOL fStop;
	int nResult;
	int nMsgSize;
	WORD wMsgSize;
	int nSize;
	BYTE bCmd;
	DWORD dwOffset;

	while (1)
	{
#line 383
		FOG_ENTER_CRITICAL_SECTION(&sgtClientLock);
		fStop = sgfClientStop;
		LeaveCriticalSection(&sgtClientLock);
		if (fStop)
		{
			OutputDebugStringA("Client thread close #2\n");
			ExitThread(0);
		}
		FD_ZERO(&tRead);
		FD_SET(sghSocket, &tRead);
		FD_ZERO(&tExcept);
		FD_SET(sghSocket, &tExcept);
		tTimeout.tv_sec = 0;
		tTimeout.tv_usec = 100000;
		nResult = select(0, &tRead, NULL, &tExcept, &tTimeout);
		if (nResult == 0)
		{
#line 403
			FOG_ENTER_CRITICAL_SECTION(&sgtClientLock);
			if (sgfClientStop)
			{
				sgfClientStop = FALSE;
				LeaveCriticalSection(&sgtClientLock);
				OutputDebugStringA("Client thread close #3\n");
				ExitThread(0);
			}
			LeaveCriticalSection(&sgtClientLock);
		}
		else if (nResult != SOCKET_ERROR)
		{
			if (!FD_ISSET(sghSocket, &tExcept) && FD_ISSET(sghSocket, &tRead))
			{
#line 423
				FOG_ENTER_CRITICAL_SECTION(&sgtClientLock);
				if (sgfClientStop)
				{
					sgfClientStop = FALSE;
					LeaveCriticalSection(&sgtClientLock);
					OutputDebugStringA("Client thread close #4\n");
					ExitThread(0);
				}
				dwOffset = sgptClient->dwBufferedBytes;
				nResult = recv(sghSocket, (char *)sgptClient->abBuffer + dwOffset, 1460, 0);
				if (nResult == SOCKET_ERROR)
				{
					LeaveCriticalSection(&sgtClientLock);
					WSAGetLastError();
					ClientSetState(0);
					OutputDebugStringA("Client thread close #5\n");
					ExitThread(0);
				}
				if (nResult == 0)
				{
					LeaveCriticalSection(&sgtClientLock);
					ClientSetState(0);
					OutputDebugStringA("Client thread close #6\n");
					ExitThread(0);
				}
				sgptClient->dwBufferedBytes += nResult;
				for (;;)
				{
					if (sgfClientStop)
					{
						OutputDebugStringA("Client thread close #1\n");
						ExitThread(0);
					}
					if (sgptClient->dwBufferedBytes < 1)
						break;
					bCmd = sgptClient->abBuffer[0];
					if (!D2NetGetServerMessageSize(sgptClient->abBuffer, sgptClient->dwBufferedBytes, &nMsgSize))
						break;
					wMsgSize = (WORD)nMsgSize;
#line 305
					D2ASSERT(wMsgSize <= MAX_MSG_SIZE);
					if (wMsgSize > (int)sgptClient->dwBufferedBytes)
						break;
					nSize = wMsgSize;
#line 310
					ptMsg = (D2NETMSG *)D2ALLOC2(sizeof(D2NETMSG));
					memcpy(ptMsg, sgptClient->abBuffer, nSize);
					ptMsg->nSize = nSize;
					ptMsg->dwQueuedTick = 0;
					ptMsg->ptNext = NULL;
					if (ptMsg->abData[0] == 143)
						*(DWORD *)&ptMsg->abData[13] = GetTickCount();
					if (bCmd >= 157)
					{
#line 325
						D2FATAL("Bad message type");
					}
					ptTail = bCmd < 151 ? sgptQueue1 : sgptQueue0;
					if (!ptTail)
					{
						if (bCmd < 151)
							sgptQueue1 = ptMsg;
						else
							sgptQueue0 = ptMsg;
					}
					else
					{
						while (ptTail->ptNext)
							ptTail = ptTail->ptNext;
						ptTail->ptNext = ptMsg;
					}
					memcpy(sgptClient->abBuffer, sgptClient->abBuffer + nSize, sizeof(sgptClient->abBuffer) - nSize);
					sgptClient->dwBufferedBytes -= nSize;
				}
				LeaveCriticalSection(&sgtClientLock);
			}
		}
		else
		{
			WSAGetLastError();
			ClientSetState(0);
		}
	}
}

int WINAPI D2NetSendToServer(BYTE bQueue, const BYTE *pbData, int nSize)
{
	WORD wSize;
	int nResult;

	if (!sgptClient)
		return 0;
	if (D2NetIsLocal())
	{
		wSize = (WORD)nSize;
#line 465
		D2ASSERT(wSize <= MAX_MSG_SIZE);
		return ServerInject(pbData, wSize);
	}
	nResult = send(sghSocket, (const char *)pbData, nSize, 0);
	if (nResult == SOCKET_ERROR)
	{
		WSAGetLastError();
		ClientSetState(0);
		return 0;
	}
	return nResult;
}

void __fastcall ClientLocalReceive(const BYTE *pbData, int nBytes)
{
	D2NETMSG *ptMsg;
	D2NETMSG *ptTail;
	int nSize;

	while (nBytes > 0)
	{
#line 519
		ptMsg = (D2NETMSG *)D2ALLOC2(sizeof(D2NETMSG));
		if (!D2NetGetServerMessageSize(pbData, nBytes, &nSize))
			return;
#line 525
		D2ASSERT(nSize <= MAX_MSG_SIZE);
#line 526
		D2ASSERT(nSize > 0);
		memcpy(ptMsg, pbData, nSize);
		ptMsg->nSize = nSize;
		ptMsg->dwQueuedTick = GetTickCount();
		ptMsg->ptNext = NULL;
		if (pbData[0] < 151)
			ptTail = sgptQueue1;
		else if (pbData[0] < 157)
			ptTail = sgptQueue0;
		else
		{
#line 545
			D2FATAL("Bad message type");
		}
		if (!ptTail)
		{
			if (pbData[0] < 151)
				sgptQueue1 = ptMsg;
			else if (pbData[0] < 157)
				sgptQueue0 = ptMsg;
			else
			{
#line 552
				D2FATAL("Bad message type");
			}
		}
		else
		{
			while (ptTail->ptNext)
				ptTail = ptTail->ptNext;
			ptTail->ptNext = ptMsg;
		}
		nBytes -= nSize;
		pbData += nSize;
	}
}

void WINAPI ClientGetLocalAddress(char *pszAddress)
{
	SOCKADDR_IN tAddr;
	int nLength;
	char *pszText;

	memset(&tAddr, 0, sizeof(tAddr));
	nLength = sizeof(tAddr);
	getsockname(sghSocket, (SOCKADDR *)&tAddr, &nLength);
	pszText = inet_ntoa(tAddr.sin_addr);
	StormSStrCopy(pszAddress, pszText, 2147483647);
}
