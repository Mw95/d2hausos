#ifndef MATCHC_D2NET_IMPORTS_H
#define MATCHC_D2NET_IMPORTS_H

#include <windows.h>

DWORD WINAPI D2NetClientInit(int, const char *);
int WINAPI D2NetClientClose(void);
DWORD WINAPI ServerWait(DWORD);
BYTE *WINAPI ServerInit(int, BOOL);
DWORD __cdecl ServerShutdown(void);
DWORD WINAPI ServerSend(BYTE, SOCKET, const BYTE *, int);
int WINAPI ClientReceiveGameMessage(BYTE *, DWORD);
int WINAPI D2NetGetCltSysMsg(BYTE *, DWORD);
int WINAPI ServerReceiveClientCommand(BYTE *, DWORD);
int WINAPI ServerReceiveSystemMessage(BYTE *, DWORD);
int WINAPI ServerReceiveOtherMessage(BYTE *, DWORD);
void WINAPI ClientGetLocalAddress(char *);
void WINAPI ServerGetAddress(SOCKET, char *);
void WINAPI ServerHackList(SOCKET, const char *, int);
void WINAPI ServerClose(DWORD);
DWORD WINAPI D2NetGetRemoteConnection(void);
DWORD WINAPI ServerSetBlockCallback(DWORD);
DWORD WINAPI ServerSetUnusedHook(DWORD);
void WINAPI ServerSetValue(SOCKET, DWORD);
DWORD WINAPI ServerGetValue(SOCKET);
DWORD WINAPI ServerService(DWORD);
DWORD WINAPI ServerSetBlocking(DWORD);
int WINAPI D2NetGetLastError(void);
int WINAPI ClientPollConnect(void);
void WINAPI ServerSetMaxConnections(DWORD);
int __fastcall D2NetGetServerMessageSize(const BYTE *, int, int *);

extern "C"
{
	DWORD __stdcall D2NetOrdinal10005(BYTE, DWORD, DWORD);
	DWORD __stdcall D2NetOrdinal10009(DWORD, DWORD);
}

#endif
