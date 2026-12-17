#ifndef MATCH_FOGIMPORTS_H
#define MATCH_FOGIMPORTS_H
#include <windows.h>

extern "C" DWORD __fastcall FogOrdinal10015(DWORD);
extern "C" void __fastcall FogOrdinal10050(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10222(DWORD, DWORD);
extern "C" int __fastcall FogOrdinal10223(DWORD, DWORD, DWORD, DWORD);
extern "C" int __fastcall FogOrdinal10224(DWORD, DWORD, DWORD, DWORD);
extern "C" void __fastcall FogOrdinal10219(DWORD);
extern "C" DWORD __cdecl FogOrdinal10023(...);
extern "C" DWORD __cdecl FogOrdinal10024(...);
extern "C" DWORD __fastcall FogOrdinal10042(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10043(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10149(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10152(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10154(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10156(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10157(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10159(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10162(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10163(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10164(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10166(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10186(DWORD, DWORD, DWORD);
extern "C" void __fastcall FogOrdinal10187(DWORD, DWORD, DWORD);
extern "C" int __fastcall FogOrdinal10000(DWORD);
extern "C" DWORD __stdcall FogOrdinal10165(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10170(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10171(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10172(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10173(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10175(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10177(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10178(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10151(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10180(DWORD);
extern "C" DWORD __stdcall FogOrdinal10182(DWORD);
extern "C" DWORD __stdcall FogOrdinal10183(DWORD, DWORD);

#define FogEnterCriticalSection(ptLock, nLine) \
	FogOrdinal10050((DWORD)(ptLock), (DWORD)(nLine))
#define FOG_ENTER_CRITICAL_SECTION(ptLock) FogEnterCriticalSection(ptLock, __LINE__)

#define FogHuffmanTally(pbData, nSize) \
	FogOrdinal10222((DWORD)(pbData), (DWORD)(nSize))
#define FogHuffmanEncode(pbDst, nDstSize, pbSrc, nSrcSize) \
	FogOrdinal10223((DWORD)(pbDst), (DWORD)(nDstSize), (DWORD)(pbSrc), (DWORD)(nSrcSize))
#define FogHuffmanDecode(pbDst, nDstSize, pbSrc, nSrcSize) \
	FogOrdinal10224((DWORD)(pbDst), (DWORD)(nDstSize), (DWORD)(pbSrc), (DWORD)(nSrcSize))
#define FogHuffmanSetLengths(pbLengths) \
	FogOrdinal10219((DWORD)(pbLengths))

#define FogSafesockResolve(pszHost) \
	((const char *)FogOrdinal10015((DWORD)(pszHost)))

#define FogQServerCreate(nMode, nNumMsgLists, nPort, fForce98, pfnParse, pfnAccept, pfnClose, pfnLocalSend) \
	((void *)FogOrdinal10149((DWORD)(nMode), (DWORD)(nNumMsgLists), (DWORD)(nPort), (DWORD)(fForce98),      \
		(DWORD)(pfnParse), (DWORD)(pfnAccept), (DWORD)(pfnClose), (DWORD)(pfnLocalSend)))

#define FogQServerDestroy(ptServer, pbData, nBytes) \
	((BOOL)FogOrdinal10152((DWORD)(ptServer), (DWORD)(pbData), (DWORD)(nBytes)))

#define FogQServerWait(ptServer, dwMilliseconds) \
	FogOrdinal10154((DWORD)(ptServer), (DWORD)(dwMilliseconds))

#define FogQServerGetMessage(ptServer, nMsgType, pbBuffer, dwBuffSize) \
	((int)FogOrdinal10156((DWORD)(ptServer), (DWORD)(nMsgType), (DWORD)(pbBuffer), (DWORD)(dwBuffSize)))

#define FogQServerSend(ptServer, hSocket, pbData, nBytes) \
	((int)FogOrdinal10157((DWORD)(ptServer), (DWORD)(hSocket), (DWORD)(pbData), (DWORD)(nBytes)))

#define FogQServerGetAddressString(ptServer, hSocket, pszAddress, nSize) \
	FogOrdinal10159((DWORD)(ptServer), (DWORD)(hSocket), (DWORD)(pszAddress), (DWORD)(nSize))

#define FogQServerHackList(ptServer, hSocket, pszFile, nLine) \
	FogOrdinal10162((DWORD)(ptServer), (DWORD)(hSocket), (DWORD)(pszFile), (DWORD)(nLine))

#define FogQServerHackListIP(ptServer, dwAddress, pszFile, nLine) \
	FogOrdinal10163((DWORD)(ptServer), (DWORD)(dwAddress), (DWORD)(pszFile), (DWORD)(nLine))
#define FogQServerHackUnlistIP(ptServer, dwAddress, pszFile, nLine) \
	FogOrdinal10164((DWORD)(ptServer), (DWORD)(dwAddress), (DWORD)(pszFile), (DWORD)(nLine))
#define FogQServerDisconnectIP(ptServer, dwAddress, pszFile, nLine) \
	FogOrdinal10166((DWORD)(ptServer), (DWORD)(dwAddress), (DWORD)(pszFile), (DWORD)(nLine))
#define FogQServerSetHook(ptServer, nHook, pfnHook) \
	FogOrdinal10186((DWORD)(ptServer), (DWORD)(nHook), (DWORD)(pfnHook))

#define FogQServerAddFilter(ptServer, nFilter, dwValue) \
	FogOrdinal10187((DWORD)(ptServer), (DWORD)(nFilter), (DWORD)(dwValue))

#define FogSocketClose(hSocket) \
	FogOrdinal10000((DWORD)(hSocket))

#define FogQServerClose(ptServer, hSocket, pszFile, nLine) \
	FogOrdinal10165((DWORD)(ptServer), (DWORD)(hSocket), (DWORD)(pszFile), (DWORD)(nLine))

#define FogQServerSetBlockHook(ptServer, pfnHook) \
	FogOrdinal10170((DWORD)(ptServer), (DWORD)(pfnHook))

#define FogQServerSetUnusedHook(ptServer, pfnHook) \
	FogOrdinal10171((DWORD)(ptServer), (DWORD)(pfnHook))

#define FogQServerSetClientValue(ptServer, hSocket, dwValue) \
	FogOrdinal10172((DWORD)(ptServer), (DWORD)(hSocket), (DWORD)(dwValue))

#define FogQServerGetClientValue(ptServer, hSocket) \
	FogOrdinal10173((DWORD)(ptServer), (DWORD)(hSocket))

#define FogQServerInject(ptServer, pbData, nBytes, hSocket) \
	((BOOL)FogOrdinal10175((DWORD)(ptServer), (DWORD)(pbData), (DWORD)(nBytes), (DWORD)(hSocket)))

#define FogQServerPump(ptServer, dwMilliseconds) \
	((BOOL)FogOrdinal10177((DWORD)(ptServer), (DWORD)(dwMilliseconds)))

#define FogQServerSetBlocking(ptServer, fBlocking) \
	((BOOL)FogOrdinal10178((DWORD)(ptServer), (DWORD)(fBlocking)))

#define FogQServerSetAddressLimit(ptServer, dwLimit) \
	FogOrdinal10151((DWORD)(ptServer), (DWORD)(dwLimit))

#define FogQServerGetNumClients(ptServer) \
	FogOrdinal10180((DWORD)(ptServer))

#define FogQServerNothing(ptServer) FogOrdinal10182((DWORD)(ptServer))
#define FogQServerNothing2(ptServer, dwValue) FogOrdinal10183((DWORD)(ptServer), (DWORD)(dwValue))

#define FogErrorManagerAssertRaw FogOrdinal10023
#define FogErrorManagerHaltRaw FogOrdinal10024
#define FogErrorManagerAllocRaw FogOrdinal10042
#define FogErrorManagerFreeRaw FogOrdinal10043

extern "C" DWORD __cdecl FogOrdinal10026(...);
#define FogErrorManagerAlloc(nSize, pszFile, nLine, nUnused) \
	((void *)FogOrdinal10042((DWORD)(nSize), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(nUnused)))
extern "C" DWORD __fastcall FogOrdinal10102(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10103(DWORD);
extern "C" DWORD __fastcall FogOrdinal10104(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10105(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10106(DWORD, DWORD, DWORD, DWORD);
#define FogErrorManagerError(nLevel, pszMessage, pszFile, nLine) \
	FogOrdinal10026((DWORD)(nLevel), (DWORD)(pszMessage), (DWORD)(pszFile), (DWORD)(nLine))
#define FogErrorManagerHalt(pszMessage, pszFile, nLine) \
	FogOrdinal10024((DWORD)(pszMessage), (DWORD)(pszFile), (DWORD)(nLine))
#define FogErrorManagerAssertRaw FogOrdinal10023
#define FogErrorManagerHaltRaw FogOrdinal10024
#define FogErrorManagerAllocRaw FogOrdinal10042
#define FogErrorManagerFreeRaw FogOrdinal10043
#define FogSafesockOpenStormFileRaw FogOrdinal10102
#define FogSafesockCloseStormFileRaw FogOrdinal10103
#define FogSafesockReadStormFileRaw FogOrdinal10104
#define FogSafesockGetStormFileSizeRaw FogOrdinal10105
#define FogSafesockSetStormFilePointerRaw FogOrdinal10106

extern "C" DWORD __cdecl FogOrdinal10018(...);
extern "C" DWORD __cdecl FogOrdinal10022(...);
extern "C" DWORD __cdecl FogOrdinal10025(...);
extern "C" DWORD __cdecl FogOrdinal10029(...);
extern "C" DWORD __fastcall FogOrdinal10091(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10092(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10094(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10095(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10097(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10045(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10046(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD gdwBitMasks[];
#define FogDataArraysSprintf FogOrdinal10018
#define FogErrorManagerGetSysInfo() ((void *)FogOrdinal10022())
#define FogErrorManagerWarnRaw FogOrdinal10025
#define FogErrorManagerLog FogOrdinal10029
#define FogAsyncDataLoadRaw FogOrdinal10091
#define FogAsyncDataIsLoaded(ptAsyncData) ((BOOL)((DWORD(__fastcall *)(DWORD))FogOrdinal10092)((DWORD)(ptAsyncData)))
#define FogAsyncDataGetBuffer(ptAsyncData) ((BYTE *)((DWORD(__fastcall *)(DWORD))FogOrdinal10094)((DWORD)(ptAsyncData)))
#define FogAsyncDataGetSize(ptAsyncData) ((DWORD(__fastcall *)(DWORD))FogOrdinal10095)((DWORD)(ptAsyncData))
#define FogAsyncDataFree(ptAsyncData) ((DWORD(__fastcall *)(DWORD))FogOrdinal10097)((DWORD)(ptAsyncData))
#define FogErrorManagerPoolAllocRaw FogOrdinal10045
#define FogErrorManagerPoolFreeRaw FogOrdinal10046
#define FogSafesockOpenStormFile(dwFileName, dwFileHandleOut) \
	FogOrdinal10102((DWORD)(dwFileName), (DWORD)(dwFileHandleOut))
#define FogSafesockCloseStormFile(dwArg) FogOrdinal10103((DWORD)(dwArg))
#define FogSafesockReadStormFile(dwFile, dwBuffer, dwBytes, dwBytesReadOut, dwOverlapped, dwCallback) \
	FogOrdinal10104((DWORD)(dwFile), (DWORD)(dwBuffer), (DWORD)(dwBytes), (DWORD)(dwBytesReadOut),    \
		(DWORD)(dwOverlapped), (DWORD)(dwCallback))
#define FogSafesockGetStormFileSize(dwFile, dwFileSizeHighOut) \
	FogOrdinal10105((DWORD)(dwFile), (DWORD)(dwFileSizeHighOut))

#endif
