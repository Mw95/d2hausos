#ifndef MATCH_BNCLIENT_IMPORTS_H
#define MATCH_BNCLIENT_IMPORTS_H
#include <windows.h>
#include "StormImports.h"

struct D2CELFILE;

BOOL WINAPI PaletteLoad(const char *pszPalette, int PaletteStartEntry, int PaletteEndEntry);
DWORD WINAPI PaletteQuantize(const BYTE *pbRgb, BYTE *pbOut, DWORD dwCount, BYTE (WINAPI *pfnMatch)(BYTE bColor2, BYTE bColor1, BYTE bColor0));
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
int __fastcall SafesockRecv(SAFESOCK *ptSock, char *pBuffer, int nLength);
BOOL __fastcall SafesockCanRead(SAFESOCK *ptSock);
HANDLE __fastcall SafesockCreateFile(LPCSTR pszFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
BOOL __fastcall SafesockCloseHandle(HANDLE hObject);
BOOL __fastcall SafesockWriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD dwToWrite, LPDWORD lpdwWritten, LPOVERLAPPED lpOverlapped);
DWORD __fastcall SafesockSetFilePointer(HANDLE hFile, LONG lDistance, PLONG plDistanceHigh, DWORD dwMoveMethod);
BOOL __stdcall SFileAuthenticateArchive(HANDLE hArchive, DWORD *pdwResult);
BOOL __stdcall SFileLoadFile(const char *pszName, void **ppBuffer, DWORD *pdwSize, DWORD dwExtra, LPOVERLAPPED ptOverlapped);
BOOL __stdcall SFileUnloadFile(void *pBuffer);
BOOL __stdcall SRegLoadString(const char *pszKey, const char *pszValue, DWORD dwFlags, char *pszBuffer, DWORD dwBufferChars);
BOOL __stdcall SRegSaveData(const char *pszKey, const char *pszValue, DWORD dwFlags, const void *pData, DWORD dwDataSize);
BOOL __stdcall SRegSaveValue(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD dwValue);
BOOL __stdcall SRegDeleteValue(const char *pszKey, const char *pszValue, DWORD dwFlags);
void __stdcall SErrSetLastError(DWORD dwError);
void __stdcall SMemCopy(void *pDest, const void *pSource, DWORD dwBytes);
int __stdcall SStrCmpI(const char *pszString1, const char *pszString2, DWORD dwMaxLength);
void __stdcall SLogClose(DWORD dwLog);
BOOL __stdcall SLogCreate(const char *pszFile, DWORD dwUnused, DWORD *pdwLog);
int __stdcall SLogAddIndent(DWORD dwLog, int nDelta);

extern "C" DWORD __fastcall FogOrdinal10003(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10004(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10006(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10011(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10146(DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal253(DWORD);
extern "C" DWORD __stdcall StormOrdinal265(DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal268(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal269(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal421(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal425(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal494(DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal506(DWORD);
extern "C" DWORD __stdcall StormOrdinal571(DWORD, BYTE);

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
#define StormSFileCloseFileRaw(a, b) StormOrdinal253((DWORD)(b))

#define StormSFileGetFileSize(hFile, pdwFileSizeHigh) \
	StormOrdinal265((DWORD)(hFile), (DWORD)(pdwFileSizeHigh))

#define StormSFileOpenFileEx(hArchive, pszName, dwFlags, phFile) \
	((BOOL)StormOrdinal268((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(dwFlags), (DWORD)(phFile)))

#define StormSFileReadFile(hFile, pBuffer, dwBytes, pdwRead, ptOverlapped)                       \
	((BOOL)StormOrdinal269((DWORD)(hFile), (DWORD)(pBuffer), (DWORD)(dwBytes), (DWORD)(pdwRead), \
		(DWORD)(ptOverlapped)))

#define StormSMemZero(pDest, dwBytes) \
	StormOrdinal494((DWORD)(pDest), (DWORD)(dwBytes))

#define StormSRegLoadData(pszKey, pszValue, dwFlags, pData, dwBufferSize, pdwDataSize)           \
	((BOOL)StormOrdinal421((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pData), \
		(DWORD)(dwBufferSize), (DWORD)(pdwDataSize)))

#define StormSRegSaveString(pszKey, pszValue, dwFlags, pszString) \
	((BOOL)StormOrdinal425((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pszString)))

#define StormSStrChr(pszString, chFind) \
	((char *)StormOrdinal571((DWORD)(pszString), (DWORD)(chFind)))

#define StormSStrLen(pszString) \
	StormOrdinal506((DWORD)(pszString))

#endif
