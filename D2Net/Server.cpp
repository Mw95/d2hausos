#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Net\\SRC\\Server.cpp"
#include "D2Net.h"
#include "FogImports.h"
#include "D2Macros.h"

extern BYTE *gpD2NetServer;
extern DWORD gdwD2NetLocalValue;

BOOL __fastcall D2NetServerLocalSend(void *pServer, const BYTE *pbData, int nSize);
int __fastcall D2NetServerParse(const BYTE *pbData, int nBytes, int *pnPacket, int *pnHeader, int *pnType, int *pnFlood, SOCKET hSocket, DWORD dwOwner);
BOOL __fastcall D2NetServerAccept(void *pServer, SOCKET hSocket, DWORD dwUnused1, DWORD dwUnused2);
BOOL __fastcall D2NetServerClose(void *pServer, SOCKET hSocket, const char *pszFile, int nLine);

DWORD WINAPI ServerWait(DWORD dwValue)
{
	return FogQServerWait(gpD2NetServer, dwValue);
}

BYTE *WINAPI ServerInit(int nMode, BOOL fForceSelect)
{
	gpD2NetServer = (BYTE *)(INT_PTR)FogQServerCreate(nMode, 3, 4000, fForceSelect, D2NetServerParse, D2NetServerAccept, D2NetServerClose, D2NetServerLocalSend);
	return gpD2NetServer;
}

DWORD WINAPI ServerSetHook(int nHook, DWORD dwHook)
{
	return FogQServerSetHook(gpD2NetServer, nHook, dwHook);
}

void WINAPI ServerAddFilter(DWORD dwValue, int nFilter)
{
	FogQServerAddFilter(gpD2NetServer, nFilter, dwValue);
}

DWORD WINAPI ServerSetMaxConnections(DWORD dwCount)
{
	return FogQServerSetAddressLimit(gpD2NetServer, dwCount);
}

DWORD __cdecl ServerGetNumClients(void)
{
	return FogQServerGetNumClients(gpD2NetServer);
}

DWORD WINAPI ServerSetBlocking(DWORD dwValue)
{
	return FogQServerSetBlocking(gpD2NetServer, dwValue);
}

void __cdecl ServerShutdown(void)
{
	BYTE bCmd;

	bCmd = 168;
	FogQServerDestroy(gpD2NetServer, &bCmd, 1);
	gpD2NetServer = NULL;
}

int WINAPI ServerReceiveClientCommand(BYTE *pbBuffer, DWORD dwSize)
{
	return FogQServerGetMessage(gpD2NetServer, 1, pbBuffer, dwSize);
}

int WINAPI ServerReceiveSystemMessage(BYTE *pbBuffer, DWORD dwSize)
{
	return FogQServerGetMessage(gpD2NetServer, 0, pbBuffer, dwSize);
}

int WINAPI ServerReceiveOtherMessage(BYTE *pbBuffer, DWORD dwSize)
{
	return FogQServerGetMessage(gpD2NetServer, 2, pbBuffer, dwSize);
}

DWORD WINAPI ServerSend(BYTE bQueue, SOCKET hSocket, const BYTE *pbData, int nLen)
{
	BYTE abPacket[2 * MAX_MSG_SIZE + 2];
	DWORD size;

#line 330
	D2ASSERT(nLen <= MAX_MSG_SIZE);
	if (D2NetIsLocal())
	{
		ClientLocalReceive(pbData, nLen);
		return TRUE;
	}
	if (bQueue || pbData[0] != 167)
	{
		FogHuffmanTally(pbData, nLen);
		if (bQueue != 2)
		{
			size = FogHuffmanEncode(&abPacket[2], 2 * MAX_MSG_SIZE, pbData, nLen);
#line 358
			D2ASSERT(size != 0);
			size++;
			if (size < 240)
			{
				abPacket[1] = (BYTE)size;
				return FogQServerSend(gpD2NetServer, hSocket, &abPacket[1], size);
			}
			size++;
			abPacket[1] = (BYTE)size;
			abPacket[0] = (BYTE)(size >> 8) | 240;
			return FogQServerSend(gpD2NetServer, hSocket, abPacket, size);
		}
	}
	return FogQServerSend(gpD2NetServer, hSocket, pbData, nLen);
}

DWORD WINAPI ServerGetAddress(SOCKET hSocket, char *pszAddress, int nSize)
{
	return FogQServerGetAddressString(gpD2NetServer, hSocket, pszAddress, nSize);
}

DWORD WINAPI ServerHackList(SOCKET hSocket, const char *pszFile, int nLine)
{
	return FogQServerHackList(gpD2NetServer, hSocket, pszFile, nLine);
}

DWORD WINAPI ServerHackListIP(DWORD dwAddress, const char *pszFile, int nLine)
{
	return FogQServerHackListIP(gpD2NetServer, dwAddress, pszFile, nLine);
}

DWORD WINAPI ServerHackUnlistIP(DWORD dwAddress, const char *pszFile, int nLine)
{
	return FogQServerHackUnlistIP(gpD2NetServer, dwAddress, pszFile, nLine);
}

DWORD WINAPI ServerDisconnectIP(DWORD dwAddress, const char *pszFile, int nLine)
{
	return FogQServerDisconnectIP(gpD2NetServer, dwAddress, pszFile, nLine);
}

DWORD WINAPI ServerClose(DWORD dwValue)
{
#line 429
	return FogQServerClose(gpD2NetServer, dwValue, D2_THIS_FILE, __LINE__);
}

void WINAPI ServerSetBlockCallback(DWORD dwCallback)
{
	if (gpD2NetServer)
		FogQServerSetBlockHook(gpD2NetServer, dwCallback);
}

DWORD WINAPI ServerSetUnusedHook(DWORD dwValue)
{
	return FogQServerSetUnusedHook(gpD2NetServer, dwValue);
}

DWORD WINAPI ServerSetValue(SOCKET hSocket, DWORD dwValue)
{
	if (hSocket)
		return FogQServerSetClientValue(gpD2NetServer, hSocket, dwValue);
	gdwD2NetLocalValue = dwValue;
	return dwValue;
}

DWORD WINAPI ServerGetValue(SOCKET hSocket)
{
	if (hSocket)
		return FogQServerGetClientValue(gpD2NetServer, hSocket);
	return gdwD2NetLocalValue;
}

BOOL __fastcall ServerInject(const BYTE *pbData, WORD wSize)
{
#line 496
	D2ASSERT(wSize <= MAX_MSG_SIZE);
	return FogQServerInject(gpD2NetServer, pbData, wSize, 0) != 0;
}

BOOL __fastcall ServerLocalSend(const BYTE *pbData, WORD wSize)
{
#line 510
	D2ASSERT(wSize <= MAX_MSG_SIZE);
	return FogQServerInject(gpD2NetServer, pbData, wSize, 0) != 0;
}

DWORD WINAPI ServerService(DWORD dwTimeout)
{
	return FogQServerPump(gpD2NetServer, dwTimeout);
}

DWORD __cdecl ServerNothing(void)
{
	return FogQServerNothing(gpD2NetServer);
}

DWORD WINAPI ServerNothing2(DWORD dwValue)
{
	return FogQServerNothing2(gpD2NetServer, dwValue);
}
