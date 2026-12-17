#ifndef D2RE_SAFESOCK_H
#define D2RE_SAFESOCK_H

#include <windows.h>
#include <winsock.h>

struct SAFESOCK
{
	DWORD field_00;
	DWORD field_04;
	SOCKET hSocket;
	CRITICAL_SECTION tLock;
	HANDLE hThread;
	DWORD dwThreadId;
	BOOL fClosing;
	DWORD dwFailedStep;
	DWORD dwError;
	char szName[64];
};

#endif
