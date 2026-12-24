#ifndef FOGLOCALSAFESOCK_H
#define FOGLOCALSAFESOCK_H
#include <windows.h>

#define StormSFileGetFileSize(hFile, pdwFileSizeHigh) \
	StormOrdinal265((DWORD)(hFile), (DWORD)(pdwFileSizeHigh))
#define StormSFileOpenFile(pszName, phFile) \
	((BOOL)StormOrdinal267((DWORD)(pszName), (DWORD)(phFile)))
#define StormSFileSetFilePointer(hFile, lDistance, plDistanceHigh, dwMethod) \
	StormOrdinal271((DWORD)(hFile), (DWORD)(lDistance), (DWORD)(plDistanceHigh), (DWORD)(dwMethod))
#define StormSFileReadFileEx(hFile, pBuffer, dwBytes, pdwRead, ptOverlapped, dwPriority, ptCallback) \
	((BOOL)StormOrdinal289((DWORD)(hFile), (DWORD)(pBuffer), (DWORD)(dwBytes), (DWORD)(pdwRead),     \
		(DWORD)(ptOverlapped), (DWORD)(dwPriority), (DWORD)(ptCallback)))
typedef BOOL (__stdcall *PFNFILERETRY)(const char *pszName, DWORD dwError, DWORD dwRetry);

BOOL __stdcall SFileEnableDirectAccess(DWORD dwFlags);
BOOL __stdcall SFileSetBasePath(const char *pszPath);
BOOL __stdcall SFileSetIoErrorMode(DWORD dwMode, PFNFILERETRY pfnCallback);
void __stdcall SFileEnableSeekOptimization(BOOL fEnable);
BOOL __stdcall StormSetOption(DWORD dwOption, const void *pValue, DWORD dwSize);
BOOL __stdcall SRegLoadString(const char *pszKey, const char *pszValue, DWORD dwFlags, char *pszBuffer, DWORD dwBufferChars);
BOOL __stdcall SRegSaveString(const char *pszKey, const char *pszValue, DWORD dwFlags, const char *pszString);
DWORD __stdcall SStrLen(const char *pszString);
char *__stdcall SStrChr(const char *pszString, char chFind);
char *__stdcall SStrChrR(const char *pszString, char chFind);
int __cdecl SStrPrintf(char *pszDest, DWORD dwMaxLength, const char *pszFormat, ...);

extern "C" DWORD __stdcall StormOrdinal265(DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal267(DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal271(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal289(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal253(DWORD);

#endif
