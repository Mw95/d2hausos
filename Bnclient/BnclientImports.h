#ifndef MATCH_BNCLIENT_IMPORTS_H
#define MATCH_BNCLIENT_IMPORTS_H
#include <windows.h>
#include "StormImports.h"

struct D2CELFILE;

BOOL WINAPI PaletteLoad(const char *pszPalette, int PaletteStartEntry, int PaletteEndEntry);
void WINAPI PaletteSetKeyColor(DWORD dwColor);
void WINAPI PaletteSetMatchKeyColor(BOOL fMatch);
void WINAPI PaletteSetDarkToBlack(BOOL fDark);
DWORD WINAPI CelListCreate(int format, DWORD dwNumDirections, const DWORD *pdwKeyColor, BOOL f24Bit);
void WINAPI CelListFree(DWORD dwHandle);
void WINAPI CelListAddImage(DWORD dwHandle, const BYTE *pbImage, DWORD dwImageByteStride, DWORD dwPixelHeight, DWORD dwPixelWidth, DWORD dwOffsetX, DWORD dwOffsetY, DWORD dwValue);
DWORD WINAPI CelListBuild(DWORD dwHandle, D2CELFILE **ppFile);
BOOL WINAPI CelFileSerialize(D2CELFILE *pFile, D2CELFILE **ppSerializedFile, DWORD *pdwSize);
void WINAPI CelFileFree(D2CELFILE *pCelFile);
void WINAPI CelFileFreeSerialized(void *pSerializedFile);
void __stdcall StrGetLanguageName(char *pszDst, int eField);
BOOL __fastcall SafesockStartup(void);
int __fastcall SafesockCloseSocket(SOCKET hSocket);
int __fastcall SafesockRecv(SAFESOCK *ptSock, char *pBuffer, int nLength);
BOOL __fastcall SafesockCanRead(SAFESOCK *ptSock);
HANDLE __fastcall SafesockCreateFile(LPCSTR pszFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
BOOL __fastcall SafesockCloseHandle(HANDLE hObject);
BOOL __fastcall SafesockWriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD dwToWrite, LPDWORD lpdwWritten, LPOVERLAPPED lpOverlapped);
DWORD __fastcall SafesockSetFilePointer(HANDLE hFile, LONG lDistance, PLONG plDistanceHigh, DWORD dwMoveMethod);
BOOL __stdcall SFileAuthenticateArchive(HANDLE hArchive, DWORD *pdwResult);
BOOL __stdcall SFileCloseFile(HANDLE hFile);
DWORD __stdcall SFileGetFileSize(HANDLE hFile, DWORD *pdwFileSizeHigh);
BOOL __stdcall SFileOpenFileEx(HANDLE hArchive, const char *pszName, DWORD dwFlags, HANDLE *phFile);
BOOL __stdcall SFileReadFile(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, LPOVERLAPPED ptOverlapped);
BOOL __stdcall SFileLoadFile(const char *pszName, void **ppBuffer, DWORD *pdwSize, DWORD dwExtra, LPOVERLAPPED ptOverlapped);
BOOL __stdcall SFileUnloadFile(void *pBuffer);
BOOL __stdcall SRegLoadData(const char *pszKey, const char *pszValue, DWORD dwFlags, void *pData, DWORD dwBufferSize, DWORD *pdwDataSize);
BOOL __stdcall SRegLoadString(const char *pszKey, const char *pszValue, DWORD dwFlags, char *pszBuffer, DWORD dwBufferChars);
BOOL __stdcall SRegSaveData(const char *pszKey, const char *pszValue, DWORD dwFlags, const void *pData, DWORD dwDataSize);
BOOL __stdcall SRegSaveString(const char *pszKey, const char *pszValue, DWORD dwFlags, const char *pszString);
BOOL __stdcall SRegSaveValue(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD dwValue);
BOOL __stdcall SRegDeleteValue(const char *pszKey, const char *pszValue, DWORD dwFlags);
void __stdcall SErrSetLastError(DWORD dwError);
void __stdcall SMemCopy(void *pDest, const void *pSource, DWORD dwBytes);
void __stdcall SMemZero(void *pDest, DWORD dwBytes);
DWORD __stdcall SStrLen(const char *pszString);
int __stdcall SStrCmpI(const char *pszString1, const char *pszString2, DWORD dwMaxLength);
void __stdcall SLogClose(DWORD dwLog);
BOOL __stdcall SLogCreate(const char *pszFile, DWORD dwUnused, DWORD *pdwLog);
int __stdcall SLogAddIndent(DWORD dwLog, int nDelta);
char *__stdcall SStrChr(const char *pszString, char chFind);

extern "C" DWORD __stdcall D2CMPOrdinal10008(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10003(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10004(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10006(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10011(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10146(DWORD, DWORD);

#define D2CMPPaletteQuantize(pbRgb, pbOut, dwCount, a4) \
	D2CMPOrdinal10008((DWORD)(pbRgb), (DWORD)(pbOut), (DWORD)(dwCount), (DWORD)(a4))

#define FogSafesockClose(ptSock) \
	((DWORD(__fastcall *)(DWORD))FogOrdinal10004)((DWORD)(ptSock))

#define FogSafesockConnectWithFlags(pszHost, nPort, pfnThread, pThreadArg, pszName, dwFlags)            \
	((void *)FogOrdinal10003((DWORD)(pszHost), (DWORD)(nPort), (DWORD)(pfnThread), (DWORD)(pThreadArg), \
		(DWORD)(pszName), (DWORD)(dwFlags)))

#define FogSafesockGetPeerName(ptSock, ptAddress, pnLength) \
	((BOOL)FogOrdinal10011((DWORD)(ptSock), (DWORD)(ptAddress), (DWORD)(pnLength)))

#define FogSafesockSend(ptSock, pBuffer, nLength) \
	((int)FogOrdinal10006((DWORD)(ptSock), (DWORD)(pBuffer), (DWORD)(nLength)))

#define FogSafesockSetNonBlocking(ptSock, dwNonBlocking) \
	((BOOL)FogOrdinal10146((DWORD)(ptSock), (DWORD)(dwNonBlocking)))

#undef StormSFileCloseArchiveRaw
#define StormSFileCloseArchiveRaw(a, b) StormOrdinal252((DWORD)(b))

#endif
