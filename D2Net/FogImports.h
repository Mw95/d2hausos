#ifndef MATCH_FOGIMPORTS_H
#define MATCH_FOGIMPORTS_H
#include <windows.h>

struct QSERVER;
struct ERRORMANAGERSYSINFO;
struct ASYNCDATA;

typedef void(__fastcall *QSADDRESSHOOK)(DWORD dwAddress, const char *pszFile, int nLine);
typedef int(__fastcall *QSLOCALSEND)(QSERVER *ptServer, const BYTE *pbData, int nBytes);
typedef BOOL(__fastcall *QSCLIENTHOOK)(QSERVER *ptServer, int nClientId, const char *pszFile, int nLine);
typedef int(__fastcall *QSPARSE)(BYTE *pbBuffer, int nBytes, int *pnPacketSize, int *pnHeaderSize, int *pnMsgType, int *pnFlood, int nClientId, DWORD dwOwner);

const char *__fastcall SafesockResolve(const char *pszHost);
void __fastcall FogEnterCriticalSection(CRITICAL_SECTION *ptLock, int nLine);
DWORD __fastcall FogHuffmanTally(const BYTE *pbData, DWORD dwSize);
int __fastcall FogHuffmanEncode(BYTE *pbDst, int nDstSize, const BYTE *pbSrc, int nSize);
int __fastcall FogHuffmanDecode(BYTE *pbDst, int nDstSize, const BYTE *pbSrc, DWORD dwSrcSize);
BOOL __fastcall FogHuffmanSetLengths(const BYTE *pbLengths);
QSERVER *__stdcall QSInit(int nMode, int nNumMsgLists, u_short nPort, BOOL fForce98, QSPARSE pfnParse, QSCLIENTHOOK pfnAccept, QSCLIENTHOOK pfnClose, QSLOCALSEND pfnLocalSend);
BOOL __stdcall QServerDestroy(QSERVER *ptServer, const BYTE *pbData, int nBytes);
DWORD __stdcall QServerWait(QSERVER *ptServer, DWORD dwMilliseconds);
int __stdcall QServerGetMessage(QSERVER *ptServer, int nMsgType, BYTE *pbBuffer, DWORD dwBuffSize);
int __stdcall QServerSend(QSERVER *ptServer, int nClientId, const BYTE *pbData, int nBytes);
void __stdcall QServerGetAddressString(QSERVER *ptServer, int nClientId, char *pszAddress, int nSize);
void __stdcall QSHackList(HANDLE hServer, int nClientId, const char *pszFile, int nLine);
void __stdcall QSHackListIP(HANDLE hServer, struct in_addr tAddress, const char *pszFile, int nLine);
void __stdcall QSHackUnlistIP(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine);
void __stdcall QSDisconnectIP(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine);
DWORD __stdcall QServerSetConnectionValue(QSERVER *ptServer, int nConnection, DWORD dwValue);
void __fastcall QServerAddFilter(QSERVER *ptServer, int nBits, DWORD dwAddress);
int __fastcall SafesockCloseSocket(SOCKET hSocket);
void __stdcall QServerClose(HANDLE hServer, int nClientId, const char *pszFile, int nLine);
QSADDRESSHOOK __stdcall QServerSetBlockHook(QSERVER *ptServer, QSADDRESSHOOK pfnHook);
QSADDRESSHOOK __stdcall QServerSetUnusedHook(QSERVER *ptServer, QSADDRESSHOOK pfnHook);
void __stdcall QServerSetClientValue(QSERVER *ptServer, int nClientId, DWORD dwValue);
DWORD __stdcall QServerGetClientValue(QSERVER *ptServer, int nClientId);
BOOL __stdcall QServerInject(QSERVER *ptServer, BYTE *pbData, int nBytes, int nClientId);
BOOL __stdcall QServerPump(QSERVER *ptServer, DWORD dwMilliseconds);
BOOL __stdcall QServerSetBlocking(QSERVER *ptServer, BOOL fBlocking);
void __stdcall QServerSetAddressLimit(QSERVER *ptServer, DWORD dwLimit);
int __stdcall QServerGetNumClients(QSERVER *ptServer);
void __stdcall QServerNothing(struct QSERVER *ptServer);
void __stdcall QServerNothing2(struct QSERVER *ptServer, DWORD dwValue);
void __cdecl ErrorManagerError(int nLevel, const char *pszMessage, const char *pszFile, int nLine);
DWORD __fastcall SafesockOpenStormFile(DWORD dwFileName, DWORD dwFileHandleOut);
DWORD __fastcall SafesockCloseStormFile(DWORD dwArg);
DWORD __fastcall SafesockReadStormFile(DWORD dwFile, DWORD dwBuffer, DWORD dwBytes, DWORD dwBytesReadOut, DWORD dwOverlapped, DWORD dwCallback, DWORD dwPriority);
DWORD __fastcall SafesockGetStormFileSize(DWORD dwFile, DWORD dwFileSizeHighOut);
DWORD __fastcall SafesockSetStormFilePointer(DWORD dwFile, DWORD dwDistance, DWORD dwDistanceHighOut, DWORD dwMethod);
char *__cdecl DataArraysSprintf(char *pszBuffer, const char *pszFormat, ...);
ERRORMANAGERSYSINFO *__fastcall ErrorManagerGetSysInfo(void);
void __cdecl ErrorManagerLog(const char *format, ...);
BOOL __fastcall AsyncDataIsLoaded(ASYNCDATA *ptAsyncData);
BYTE *__fastcall AsyncDataGetBuffer(ASYNCDATA *ptAsyncData);
DWORD __fastcall AsyncDataGetSize(ASYNCDATA *ptAsyncData);
void __fastcall AsyncDataFree(ASYNCDATA *ptAsyncData);

extern "C" DWORD __cdecl FogOrdinal10021(...);
extern "C" DWORD __cdecl FogOrdinal10022(...);
extern "C" DWORD __fastcall FogOrdinal10033(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10034(DWORD, DWORD, DWORD, DWORD);

#define FOG_ENTER_CRITICAL_SECTION(ptLock) FogEnterCriticalSection(ptLock, __LINE__)

#define FogErrorManagerAssertRaw FogOrdinal10021
#define FogErrorManagerHaltRaw FogOrdinal10022
#define FogErrorManagerAllocRaw FogOrdinal10033
#define FogErrorManagerFreeRaw FogOrdinal10034

#define FogErrorManagerAlloc(nSize, pszFile, nLine, nUnused) \
	((void *)FogOrdinal10033((DWORD)(nSize), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(nUnused)))
#define FogErrorManagerHalt(pszMessage, pszFile, nLine) \
	FogOrdinal10022((DWORD)(pszMessage), (DWORD)(pszFile), (DWORD)(nLine))
#define FogErrorManagerAssertRaw FogOrdinal10021
#define FogErrorManagerHaltRaw FogOrdinal10022
#define FogErrorManagerAllocRaw FogOrdinal10033
#define FogErrorManagerFreeRaw FogOrdinal10034

extern "C" DWORD __cdecl FogOrdinal10023(...);
extern "C" DWORD __fastcall FogOrdinal10066(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10140(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10141(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD gdwBitMasks[];
#define FogErrorManagerWarnRaw FogOrdinal10023
#define FogAsyncDataLoadRaw FogOrdinal10066
#define FogErrorManagerPoolAllocRaw FogOrdinal10140
#define FogErrorManagerPoolFreeRaw FogOrdinal10141
#define FogSafesockReadStormFile(dwFile, dwBuffer, dwBytes, dwBytesReadOut, dwOverlapped, dwCallback) \
	SafesockReadStormFile((DWORD)(dwFile), (DWORD)(dwBuffer), (DWORD)(dwBytes), (DWORD)(dwBytesReadOut),    \
		(DWORD)(dwOverlapped), (DWORD)(dwCallback))

#endif
