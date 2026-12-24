#ifndef FOGLOCALASYNC_H
#define FOGLOCALASYNC_H
#include <windows.h>

DWORD __fastcall SafesockOpenStormFile(DWORD dwFileName, DWORD dwFileHandleOut);
DWORD __fastcall SafesockCloseStormFile(DWORD dwArg);
DWORD __fastcall SafesockReadStormFile(DWORD dwFile, DWORD dwBuffer, DWORD dwBytes, DWORD dwBytesReadOut, DWORD dwOverlapped, DWORD dwCallback, DWORD dwPriority);
DWORD __fastcall SafesockGetStormFileSize(DWORD dwFile, DWORD dwFileSizeHighOut);
DWORD __fastcall SafesockSetStormFilePointer(DWORD dwFile, DWORD dwDistance, DWORD dwDistanceHighOut, DWORD dwMethod);
BOOL __fastcall SafesockGetSavePath(char *pszPath, DWORD dwSize);
void __cdecl ErrorManagerError(int nLevel, const char *pszMessage, const char *pszFile, int nLine);
struct D2POOLSYSTEM;
void *__fastcall ErrorManagerPoolAlloc(D2POOLSYSTEM *pPool, int nSize, const char *pszFile, int nLine, int nUnused);
BOOL __fastcall ErrorManagerPoolFree(D2POOLSYSTEM *pPool, void *pMemory, const char *pszFile, int nLine, int nUnused);

#define FogSafesockOpenStormFile(dwFileName, dwFileHandleOut) \
	SafesockOpenStormFile((DWORD)(dwFileName), (DWORD)(dwFileHandleOut))
#define FogSafesockCloseStormFile(dwArg) \
	SafesockCloseStormFile((DWORD)(dwArg))
#define FogSafesockReadStormFile(dwFile, dwBuffer, dwBytes, dwBytesReadOut, dwOverlapped, dwCallback, dwPriority) \
	SafesockReadStormFile((DWORD)(dwFile), (DWORD)(dwBuffer), (DWORD)(dwBytes), (DWORD)(dwBytesReadOut),          \
		(DWORD)(dwOverlapped), (DWORD)(dwCallback), (DWORD)(dwPriority))
#define FogSafesockGetStormFileSize(dwFile, dwFileSizeHighOut) \
	SafesockGetStormFileSize((DWORD)(dwFile), (DWORD)(dwFileSizeHighOut))
#define FogSafesockSetStormFilePointer(dwFile, dwDistance, dwDistanceHighOut, dwMethod) \
	SafesockSetStormFilePointer((DWORD)(dwFile), (DWORD)(dwDistance), (DWORD)(dwDistanceHighOut), (DWORD)(dwMethod))
#define FogErrorManagerError(nLevel, pszMessage, pszFile, nLine) \
	ErrorManagerError((int)(nLevel), (const char *)(pszMessage), (const char *)(pszFile), (int)(nLine))
void __cdecl ErrorManagerLog(const char *pszFormat, ...);
#define FogErrorManagerLog ErrorManagerLog
#define FogErrorManagerPoolAllocRaw(pPool, nSize, pszFile, nLine, nUnused) \
	ErrorManagerPoolAlloc((D2POOLSYSTEM *)(pPool), (int)(nSize), (const char *)(pszFile), (int)(nLine), (int)(nUnused))
#define FogErrorManagerPoolFreeRaw(pPool, pMemory, pszFile, nLine, nUnused) \
	ErrorManagerPoolFree((D2POOLSYSTEM *)(pPool), (void *)(pMemory), (const char *)(pszFile), (int)(nLine), (int)(nUnused))

void __stdcall SFilePrioritizeRequest(void *pKey, int nPriority);
BOOL __stdcall SFileCancelRequest(void *pKey);
void __stdcall SFileSetAsyncRate(DWORD dwRate);
void __stdcall SFileSetDataChunkSize(DWORD dwSize);
void __stdcall SMemCopy(void *pDest, const void *pSource, DWORD dwBytes);

#endif
