#ifndef MATCH_D2MCPCLIENT_IMPORTS_H
#define MATCH_D2MCPCLIENT_IMPORTS_H

#include <windows.h>

extern "C" DWORD __fastcall FogOrdinal10012(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10014(DWORD);
extern "C" DWORD __fastcall FogOrdinal10016(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10068(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10069(DWORD);
extern "C" DWORD __stdcall FogOrdinal10070(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10071(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10072(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10073(DWORD);
extern "C" DWORD __stdcall FogOrdinal10075(DWORD);
extern "C" DWORD __stdcall FogOrdinal10077(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10079(DWORD);

#define FogSafesockAddressToString(dwAddress) \
	((const char *)FogOrdinal10014((DWORD)(dwAddress)))
#define FogSafesockGetPeerName(ptSock, ptAddress, pnLength) \
	((BOOL)FogOrdinal10012((DWORD)(ptSock), (DWORD)(ptAddress), (DWORD)(pnLength)))
#define FogSafesockGetError(ptSock, pdwStep, pdwError) \
	((BOOL)FogOrdinal10016((DWORD)(ptSock), (DWORD)(pdwStep), (DWORD)(pdwError)))
#define FogD2QSSocketCreate(szIpAddr, nPort, pszName) \
	((void *)FogOrdinal10068((DWORD)(szIpAddr), (DWORD)(nPort), (DWORD)(pszName)))
#define FogD2QSSocketDestroy(pSocket) \
	FogOrdinal10069((DWORD)(pSocket))
#define FogD2QSSocketSend(pSocket, pbData, nBytes) \
	((BOOL)FogOrdinal10070((DWORD)(pSocket), (DWORD)(pbData), (DWORD)(nBytes)))
#define FogD2QSSocketSendRaw(pSocket, pbData, wBytes) \
	((BOOL)FogOrdinal10071((DWORD)(pSocket), (DWORD)(pbData), (DWORD)(wBytes)))
#define FogD2QSSocketReceive(pSocket, pbBuffer, wMax) \
	FogOrdinal10072((DWORD)(pSocket), (DWORD)(pbBuffer), (DWORD)(wMax))
#define FogD2QSSocketStart(pSocket) \
	FogOrdinal10073((DWORD)(pSocket))
#define FogD2QSSocketStop(pSocket) \
	FogOrdinal10075((DWORD)(pSocket))
#define FogD2QSSocketSetDispatcher(pSocket, fpDispatcher, pContext) \
	FogOrdinal10077((DWORD)(pSocket), (DWORD)(fpDispatcher), (DWORD)(pContext))
#define FogD2QSSocketGetConnection(pSocket) \
	((void *)FogOrdinal10079((DWORD)(pSocket)))

extern "C" DWORD __stdcall StormOrdinal506(DWORD);
#define StormSStrLen(pszString) \
	StormOrdinal506((DWORD)(pszString))

#endif
