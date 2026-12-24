#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Net\\SRC\\Server.cpp"
#include "D2Net.h"
#include "FogImports.h"
#include "D2Macros.h"

extern QSERVER *gpD2NetServer;
extern DWORD gdwD2NetLocalValue;

BOOL __fastcall D2NetServerLocalSend(QSERVER *ptServer, const BYTE *pbData, int nSize);
int __fastcall D2NetServerParse(BYTE *pbData, int nBytes, int *pnPacket, int *pnHeader, int *pnType, int *pnFlood, int hSocket, DWORD dwOwner);
BOOL __fastcall D2NetServerAccept(QSERVER *ptServer, int hSocket, const char *pszFile, int nLine);
BOOL __fastcall D2NetServerClose(QSERVER *ptServer, int hSocket, const char *pszFile, int nLine);

DWORD WINAPI ServerWait(DWORD dwValue)
{
	return QServerWait(gpD2NetServer, dwValue);
}

QSERVER *WINAPI ServerInit(int nMode, BOOL fForceSelect)
{
	gpD2NetServer = QSInit(nMode, 3, 4000, fForceSelect, D2NetServerParse, D2NetServerAccept, D2NetServerClose, D2NetServerLocalSend);
	return gpD2NetServer;
}

DWORD WINAPI ServerSetHook(int nHook, DWORD dwHook)
{
	return QServerSetConnectionValue(gpD2NetServer, nHook, dwHook);
}

void WINAPI ServerAddFilter(DWORD dwValue, int nFilter)
{
	QServerAddFilter(gpD2NetServer, nFilter, dwValue);
}

void WINAPI ServerSetMaxConnections(DWORD dwCount)
{
	QServerSetAddressLimit(gpD2NetServer, dwCount);
}

DWORD __cdecl ServerGetNumClients(void)
{
	return QServerGetNumClients(gpD2NetServer);
}

DWORD WINAPI ServerSetBlocking(DWORD dwValue)
{
	return QServerSetBlocking(gpD2NetServer, dwValue);
}

void __cdecl ServerShutdown(void)
{
	BYTE bCmd;

	bCmd = 168;
	QServerDestroy(gpD2NetServer, &bCmd, 1);
	gpD2NetServer = NULL;
}

int WINAPI ServerReceiveClientCommand(BYTE *pbBuffer, DWORD dwSize)
{
	return QServerGetMessage(gpD2NetServer, 1, pbBuffer, dwSize);
}

int WINAPI ServerReceiveSystemMessage(BYTE *pbBuffer, DWORD dwSize)
{
	return QServerGetMessage(gpD2NetServer, 0, pbBuffer, dwSize);
}

int WINAPI ServerReceiveOtherMessage(BYTE *pbBuffer, DWORD dwSize)
{
	return QServerGetMessage(gpD2NetServer, 2, pbBuffer, dwSize);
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
				return QServerSend(gpD2NetServer, hSocket, &abPacket[1], size);
			}
			size++;
			abPacket[1] = (BYTE)size;
			abPacket[0] = (BYTE)(size >> 8) | 240;
			return QServerSend(gpD2NetServer, hSocket, abPacket, size);
		}
	}
	return QServerSend(gpD2NetServer, hSocket, pbData, nLen);
}

void WINAPI ServerGetAddress(SOCKET hSocket, char *pszAddress, int nSize)
{
	QServerGetAddressString(gpD2NetServer, hSocket, pszAddress, nSize);
}

void WINAPI ServerHackList(SOCKET hSocket, const char *pszFile, int nLine)
{
	QSHackList(gpD2NetServer, hSocket, pszFile, nLine);
}

void WINAPI ServerHackListIP(struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSHackListIP(gpD2NetServer, tAddress, pszFile, nLine);
}

void WINAPI ServerHackUnlistIP(struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSHackUnlistIP(gpD2NetServer, tAddress, pszFile, nLine);
}

void WINAPI ServerDisconnectIP(struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSDisconnectIP(gpD2NetServer, tAddress, pszFile, nLine);
}

void WINAPI ServerClose(DWORD dwValue)
{
#line 429
	QServerClose(gpD2NetServer, dwValue, D2_THIS_FILE, __LINE__);
}

void WINAPI ServerSetBlockCallback(QSADDRESSHOOK pfnCallback)
{
	if (gpD2NetServer)
		QServerSetBlockHook(gpD2NetServer, pfnCallback);
}

QSADDRESSHOOK WINAPI ServerSetUnusedHook(QSADDRESSHOOK pfnHook)
{
	return QServerSetUnusedHook(gpD2NetServer, pfnHook);
}

void WINAPI ServerSetValue(SOCKET hSocket, DWORD dwValue)
{
	if (hSocket)
		QServerSetClientValue(gpD2NetServer, hSocket, dwValue);
	else
		gdwD2NetLocalValue = dwValue;
}

DWORD WINAPI ServerGetValue(SOCKET hSocket)
{
	if (hSocket)
		return QServerGetClientValue(gpD2NetServer, hSocket);
	return gdwD2NetLocalValue;
}

BOOL __fastcall ServerInject(const BYTE *pbData, WORD wSize)
{
#line 496
	D2ASSERT(wSize <= MAX_MSG_SIZE);
	return QServerInject(gpD2NetServer, (BYTE *)pbData, wSize, 0) != 0;
}

BOOL __fastcall ServerLocalSend(const BYTE *pbData, WORD wSize)
{
#line 510
	D2ASSERT(wSize <= MAX_MSG_SIZE);
	return QServerInject(gpD2NetServer, (BYTE *)pbData, wSize, 0) != 0;
}

DWORD WINAPI ServerService(DWORD dwTimeout)
{
	return QServerPump(gpD2NetServer, dwTimeout);
}

void __cdecl ServerNothing(void)
{
	QServerNothing(gpD2NetServer);
}

void WINAPI ServerNothing2(DWORD dwValue)
{
	QServerNothing2(gpD2NetServer, dwValue);
}
