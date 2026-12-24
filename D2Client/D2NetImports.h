#ifndef MATCHC_D2NET_IMPORTS_WRAPPERS_H
#define MATCHC_D2NET_IMPORTS_WRAPPERS_H

#include "D2Net.imports.h"

#ifndef D2NetSendToServer
#define D2NetSendToServer(bQueue, pbData, nSize) \
	((int)D2NetOrdinal10005((DWORD)(bQueue), (DWORD)(pbData), (DWORD)(nSize)))
#endif

#ifndef D2NetClientReceiveOtherQueue
#define D2NetClientReceiveOtherQueue(pbBuffer, dwSize) \
	((int)D2NetOrdinal10009((DWORD)(pbBuffer), (DWORD)(dwSize)))
#endif

#ifndef D2NetServerGetAddress
#define D2NetServerGetAddress(hSocket, pszAddress) \
	ServerGetAddress((DWORD)(hSocket), (pszAddress))
#endif

#ifndef D2NetServerDisconnect
#define D2NetServerDisconnect(dwValue) \
	ServerHackList((DWORD)(dwValue))
#endif

#ifndef D2NetSendToServerRaw
#define D2NetSendToServerRaw D2NetOrdinal10005
#endif
#ifndef D2NetClientReceiveOtherQueueRaw
#define D2NetClientReceiveOtherQueueRaw D2NetOrdinal10009
#endif
#endif
