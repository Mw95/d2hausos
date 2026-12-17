#include "D2MCPClient.h"

#define D2MCP_SOCKET_NAME "clt->mcp"

BOOL __fastcall D2MCPDispatchPoll(BYTE *pbMsg, DWORD dwLength);
BOOL __fastcall D2MCPDispatchSocket(BYTE *pbMsg, DWORD dwLength, void *pContext);

static DWORD D2MCPConnectThread(void);

HANDLE __cdecl D2MCPGetThread(void)
{
	return gtMCP.hThread;
}

HANDLE __stdcall D2MCPConnect(D2MCPCONNECT *ptConnect)
{
	DWORD dwThreadId;

	if (!gtMCP.hThread)
	{
		gtMCP.tConnect = *ptConnect;
		gtMCP.hThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)D2MCPConnectThread, NULL, 0, &dwThreadId);
	}
	return gtMCP.hThread;
}

static DWORD D2MCPWaitForReply(void)
{
	DWORD dwEnd;
	DWORD dwWait;

	if (!ToMCPSendHandshake(&gtMCP.tConnect))
	{
		gtMCP.dwStatus = D2MCP_STATUS_SENDFAILED;
		return 1;
	}
	dwEnd = GetTickCount() + D2MCP_CONNECT_WAIT;
	while (D2MCPIsConnected() && GetTickCount() < dwEnd)
	{
		dwWait = WaitForSingleObject(gtMCP.hReplyEvent, 0);
		if (dwWait == WAIT_OBJECT_0)
			return 1;
		if (dwWait != WAIT_TIMEOUT)
			break;
		Sleep(10);
	}
	gtMCP.dwStatus = D2MCP_STATUS_FAILED;
	return 1;
}

static DWORD D2MCPConnectThread(void)
{
	D2QSSOCKET *ptSocket;
	const char *pszAddress;
	DWORD dwConnection;
	DWORD dwStep;
	DWORD dwError;
	BYTE bSelector;

	pszAddress = FogSafesockAddressToString(gtMCP.tConnect.dwAddress);
	gtMCP.dwStatus = 0;
	ptSocket = (D2QSSOCKET *)FogD2QSSocketCreate(pszAddress, gtMCP.tConnect.dwPort, D2MCP_SOCKET_NAME);
	gtMCP.ptSocket = ptSocket;
	FogD2QSSocketSetDispatcher(ptSocket, D2MCPDispatchSocket, 0);
	FogD2QSSocketStart(ptSocket);
	dwStep = 0;
	dwConnection = (DWORD)FogD2QSSocketGetConnection(ptSocket);
	if (dwConnection)
	{
		FogSafesockGetError(dwConnection, &dwStep, &dwError);
		if (!dwStep)
		{
			if (ptSocket != gtMCP.ptSocket)
			{
				FogD2QSSocketStop(ptSocket);
				return 0;
			}
			bSelector = 1;
			FogD2QSSocketSendRaw(ptSocket, &bSelector, 1);
			if (!gtMCP.hReplyEvent)
				gtMCP.hReplyEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
			return D2MCPWaitForReply();
		}
	}
	gtMCP.dwStatus = D2MCP_STATUS_FAILED;
	return 0;
}

void __cdecl D2MCPClose(void)
{
	if (gtMCP.ptSocket)
	{
		FogD2QSSocketDestroy(gtMCP.ptSocket);
		gtMCP.ptSocket = NULL;
	}
	if (gtMCP.hThread)
	{
		WaitForSingleObject(gtMCP.hThread, INFINITE);
		CloseHandle(gtMCP.hThread);
		gtMCP.hThread = NULL;
	}
	if (gtMCP.hReplyEvent)
	{
		CloseHandle(gtMCP.hReplyEvent);
		gtMCP.hReplyEvent = NULL;
	}
}

BOOL __cdecl D2MCPIsConnected(void)
{
	SOCKADDR tAddress;
	int nLength;
	DWORD dwConnection;

	dwConnection = (DWORD)FogD2QSSocketGetConnection(gtMCP.ptSocket);
	if (!dwConnection)
		return FALSE;
	nLength = sizeof(tAddress);
	return FogSafesockGetPeerName(dwConnection, &tAddress, &nLength);
}

BOOL __cdecl D2MCPPoll(void)
{
	BYTE abMsg[1024];
	WORD wLength;

	if (!gtMCP.ptSocket)
		return FALSE;
	wLength = (WORD)FogD2QSSocketReceive(gtMCP.ptSocket, abMsg, sizeof(abMsg));
	if (wLength)
		D2MCPDispatchPoll(abMsg, wLength);
	return TRUE;
}
