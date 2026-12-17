#ifndef MATCH_GAMEIMPORTS_H
#define MATCH_GAMEIMPORTS_H

#include <windows.h>

extern "C" DWORD __fastcall FogOrdinal10017(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10019(DWORD);
extern "C" DWORD __fastcall FogOrdinal10033(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10034(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10060(void);
extern "C" DWORD __fastcall FogOrdinal10065(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10074(DWORD, DWORD);
extern "C" DWORD __cdecl FogOrdinal10110(...);
extern "C" DWORD __fastcall FogOrdinal10147(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10148(void);
extern "C" DWORD __fastcall FogOrdinal10213(void);
#define FogErrorManagerInit(pszAppName, pfnCallback, pszVersion, dwFlag) FogOrdinal10017((DWORD)(pszAppName), (DWORD)(pfnCallback), (DWORD)(pszVersion), (DWORD)(dwFlag))
#define FogErrorManagerSetLogName(pszName) FogOrdinal10019((DWORD)(pszName))
#define FogErrorManagerAlloc(dwSize, pszFile, nLine, dwFlags) ((void *)FogOrdinal10033((DWORD)(dwSize), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(dwFlags)))
#define FogErrorManagerFree(pMemory, pszFile, nLine, dwFlags) FogOrdinal10034((DWORD)(pMemory), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(dwFlags))
#define FogD2QSSocketNop() \
	FogOrdinal10060()
#define FogAsyncDataInit(fEnable) \
	FogOrdinal10065((DWORD)(fEnable), 0)
#define FogSafesockSetFileOptions(dwOption, dwOption2) \
	FogOrdinal10074((DWORD)(dwOption), (DWORD)(dwOption2))
#define FogMemPoolSystemDestroy(ptPoolSystem) \
	FogOrdinal10110((DWORD)(ptPoolSystem))
#define FogSafesockGetInstallPath(pszPath, dwSize) \
	FogOrdinal10147((DWORD)(pszPath), (DWORD)(dwSize))
#define FogAsyncDataShutdown() \
	FogOrdinal10148()

extern "C" DWORD __stdcall StormOrdinal401(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal403(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal422(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal423(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal425(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal426(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal501(DWORD, DWORD, DWORD);
extern "C" int __cdecl StormOrdinal578(char *, DWORD, const char *, ...);
#define StormSMemAlloc(dwSize, pszName, nLine, dwFlags) ((void *)StormOrdinal401((DWORD)(dwSize), (DWORD)(pszName), (DWORD)(nLine), (DWORD)(dwFlags)))
#define StormSMemFree(pMemory, pszName, nLine, dwFlags) ((BOOL)StormOrdinal403((DWORD)(pMemory), (DWORD)(pszName), (DWORD)(nLine), (DWORD)(dwFlags)))
#define StormSStrCopy(pszDest, pszSource, dwMaxLength) StormOrdinal501((DWORD)(pszDest), (DWORD)(pszSource), (DWORD)(dwMaxLength))
#define StormSStrPrintf StormOrdinal578
#define StormSRegLoadString(pszKey, pszValue, dwFlags, pszBuffer, dwBufferChars)                     \
	((BOOL)StormOrdinal422((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pszBuffer), \
		(DWORD)(dwBufferChars)))
#define StormSRegLoadValue(pszKey, pszValue, dwFlags, pdwValue) \
	((BOOL)StormOrdinal423((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pdwValue)))
#define StormSRegSaveString(pszKey, pszValue, dwFlags, pszString) \
	((BOOL)StormOrdinal425((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pszString)))
#define StormSRegSaveValue(pszKey, pszValue, dwFlags, dwValue) \
	((BOOL)StormOrdinal426((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(dwValue)))
#define SREG_FLAG_MACHINE 4

extern "C" DWORD __stdcall D2WinOrdinal10000(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10001(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10002(void);
extern "C" DWORD __fastcall D2WinOrdinal10032(void);
extern "C" DWORD __fastcall D2WinOrdinal10033(void);
extern "C" DWORD __fastcall D2WinOrdinal10164(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10167(void);
extern "C" DWORD __fastcall D2WinOrdinal10181(void);
#define D2WinCreateWindow(dwInstance, dwDisplayType, dwWindowed, dwAllowCompressed)     \
	D2WinOrdinal10000((DWORD)(dwInstance), (DWORD)(dwDisplayType), (DWORD)(dwWindowed), \
		(DWORD)(dwAllowCompressed))
#define D2WinInitGraphics(dwWindowed, nResolution) \
	((BOOL)D2WinOrdinal10001((DWORD)(dwWindowed), (DWORD)(nResolution)))
#define D2WinCloseGraphics() \
	((BOOL)D2WinOrdinal10002())
#define D2WinArchiveCloseAll() \
	D2WinOrdinal10032()
#define D2WinArchiveOpenInstalled() \
	((BOOL)D2WinOrdinal10033())
#define D2WinArchiveOpenPlayDisc(pfnRetry, fCdRom) \
	((BOOL)D2WinOrdinal10164((DWORD)(pfnRetry), (DWORD)(fCdRom)))
#define D2WinArchiveAskPlayDiscRaw D2WinOrdinal10167
#define D2WinArchiveCheckExpansion() \
	((BOOL)D2WinOrdinal10181())

extern "C" DWORD __fastcall D2gfxOrdinal10001(void);
extern "C" DWORD __stdcall D2gfxOrdinal10013(DWORD);
extern "C" DWORD __fastcall D2gfxOrdinal10017(void);
extern "C" DWORD __stdcall D2gfxOrdinal10020(DWORD);
extern "C" DWORD __fastcall D2gfxOrdinal10022(void);
extern "C" DWORD __fastcall D2gfxOrdinal10029(void);
#define D2GfxRelease() \
	D2gfxOrdinal10001()
#define D2GfxSetPerspective(fPerspective) \
	D2gfxOrdinal10013((DWORD)(fPerspective))
#define D2GfxToggleFlatLighting() \
	((DWORD(__fastcall *)(void))D2gfxOrdinal10017)()
#define D2GfxSetGamma(dwGamma) \
	D2gfxOrdinal10020((DWORD)(dwGamma))
#define D2GfxEnableVSync() \
	((DWORD(__fastcall *)(void))D2gfxOrdinal10022)()
#define D2gfxWindowGetHandle() \
	((HWND)D2gfxOrdinal10029())

extern "C" DWORD __fastcall D2soundOrdinal10000(void);
extern "C" DWORD __fastcall D2soundOrdinal10001(void);
extern "C" DWORD __cdecl D2MCPClientOrdinal10001(...);
#define D2SoundInit() \
	D2soundOrdinal10000()
#define D2SoundShutdown() \
	D2soundOrdinal10001()
#define D2MCPClientD2MCPClose() \
	D2MCPClientOrdinal10001()

#endif
