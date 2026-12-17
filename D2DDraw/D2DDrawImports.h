#ifndef MATCH_D2DDRAW_IMPORTS_H
#define MATCH_D2DDRAW_IMPORTS_H

#include <windows.h>

extern "C" DWORD __stdcall StormOrdinal268(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal421(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal422(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10150(void);
extern "C" void __fastcall FogOrdinal10181(int nGamma, void *pTable, double dContrast, int nEntrySize, int nCount, int nMax);
#define FogGammaBuildRamp FogOrdinal10181
extern "C" DWORD __fastcall D2soundOrdinal10027(DWORD);

extern "C"
{
	DWORD __stdcall D2CMPOrdinal10004(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2CMPOrdinal10033(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2CMPOrdinal10034(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2CMPOrdinal10035(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, BYTE);
	DWORD __stdcall D2CMPOrdinal10037(DWORD);
	DWORD __stdcall D2CMPOrdinal10038(DWORD);
	DWORD __stdcall D2CMPOrdinal10039(DWORD);
	DWORD __stdcall D2CMPOrdinal10040(DWORD);
	DWORD __stdcall D2CMPOrdinal10048(DWORD, DWORD);
	DWORD __stdcall D2CMPOrdinal10055(DWORD, DWORD, DWORD);
	DWORD __stdcall D2CMPOrdinal10091(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackClose(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackDoFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackNextFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackOpen(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackToBuffer(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackWait(DWORD);
	DWORD __stdcall StormOrdinal281(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall StormOrdinal321(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
}

#define StormSFileLoadFileFrom(hArchive, pszName, ppBuffer, pdwSize, dwExtra, dwFlags, ptOverlapped) \
	((BOOL)StormOrdinal281((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(ppBuffer), (DWORD)(pdwSize), (DWORD)(dwExtra), (DWORD)(dwFlags), (DWORD)(ptOverlapped)))
#define StormSBmpDecodeImage(dwType, pbData, dwSize, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, pdwBitDepth) \
	((BOOL)StormOrdinal321((DWORD)(dwType), (DWORD)(pbData), (DWORD)(dwSize), (DWORD)(pPalette), (DWORD)(pbDest), (DWORD)(dwDestSize), (DWORD)(pdwWidth), (DWORD)(pdwHeight), (DWORD)(pdwBitDepth)))

#define D2CMPPaletteFindNearest(pbPalette, dwEntries, nColor0, nColor1, nColor2)                  \
	D2CMPOrdinal10004((DWORD)(pbPalette), (DWORD)(dwEntries), (DWORD)(nColor0), (DWORD)(nColor1), \
		(DWORD)(nColor2))
#define D2CMPCelContextDraw(pCelContext, nX, nY, nClipLeft, nClipRight, pDestSurface, nSurfaceHeight, \
	dwStride, pbColorMap, pbBlend, pbPreMap)                                                          \
	D2CMPOrdinal10033((DWORD)(pCelContext), (DWORD)(nX), (DWORD)(nY), (DWORD)(nClipLeft),             \
		(DWORD)(nClipRight), (DWORD)(pDestSurface), (DWORD)(nSurfaceHeight), (DWORD)(dwStride),       \
		(DWORD)(pbColorMap), (DWORD)(pbBlend), (DWORD)(pbPreMap))
#define D2CMPCelContextDrawRows(pCelContext, nX, nY, nClipLeft, nClipRight, pDestSurface, nSurfaceHeight, \
	dwStride, pbColorMap, pbBlend, nFromBottom, nRows, pbPreMap)                                          \
	D2CMPOrdinal10034((DWORD)(pCelContext), (DWORD)(nX), (DWORD)(nY), (DWORD)(nClipLeft),                 \
		(DWORD)(nClipRight), (DWORD)(pDestSurface), (DWORD)(nSurfaceHeight), (DWORD)(dwStride),           \
		(DWORD)(pbColorMap), (DWORD)(pbBlend), (DWORD)(nFromBottom), (DWORD)(nRows), (DWORD)(pbPreMap))
#define D2CMPCelContextDrawShadow(pCelContext, nX, nY, nClipLeft, nClipRight, pDestSurface, nSurfaceHeight, \
	dwStride, pbTable, dwColor)                                                                             \
	D2CMPOrdinal10035((DWORD)(pCelContext), (DWORD)(nX), (DWORD)(nY), (DWORD)(nClipLeft),                   \
		(DWORD)(nClipRight), (DWORD)(pDestSurface), (DWORD)(nSurfaceHeight), (DWORD)(dwStride),             \
		(DWORD)(pbTable), (DWORD)(dwColor))
#define D2CMPCelGetWidth(pCel) \
	D2CMPOrdinal10037((DWORD)(pCel))
#define D2CMPCelGetHeight(pCel) \
	D2CMPOrdinal10038((DWORD)(pCel))
#define D2CMPCelGetOffsetX(pCel) \
	((int)D2CMPOrdinal10039((DWORD)(pCel)))
#define D2CMPCelGetOffsetY(pCel) \
	((int)D2CMPOrdinal10040((DWORD)(pCel)))
#define D2CMPFastCmpWarp(pbSurface, nPitch) \
	D2CMPOrdinal10048((DWORD)(pbSurface), (DWORD)(nPitch))
#define D2CMPSpriteCacheGetContextCel(ptCelContext, fPoll, fAsyncAhead) \
	((BOOL)D2CMPOrdinal10055((DWORD)(ptCelContext), (DWORD)(fPoll), (DWORD)(fAsyncAhead)))
#define D2CMPTileCacheLoadTile(ptTile, dwUnused, dwUnused2) \
	((BOOL)D2CMPOrdinal10091((DWORD)(ptTile), (DWORD)(dwUnused), (DWORD)(dwUnused2)))

extern "C"
{
	__declspec(dllimport) DWORD __stdcall BinkClose(DWORD);
	__declspec(dllimport) DWORD __stdcall BinkCopyToBuffer(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall BinkDDSurfaceType(DWORD);
	__declspec(dllimport) DWORD __stdcall BinkDoFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall BinkNextFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall BinkOpen(DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall BinkOpenDirectSound(DWORD);
	__declspec(dllimport) DWORD __stdcall BinkSetSoundSystem(DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall BinkWait(DWORD);
}

#define StormSFileOpenFileEx(hArchive, pszName, dwFlags, phFile) \
	((BOOL)StormOrdinal268((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(dwFlags), (DWORD)(phFile)))

#define StormSRegLoadData(pszKey, pszValue, dwFlags, pData, dwBufferSize, pdwDataSize)           \
	((BOOL)StormOrdinal421((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pData), \
		(DWORD)(dwBufferSize), (DWORD)(pdwDataSize)))

#define StormSRegLoadString(pszKey, pszValue, dwFlags, pszBuffer, dwBufferChars)                     \
	((BOOL)StormOrdinal422((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pszBuffer), \
		(DWORD)(dwBufferChars)))

#define FogSafesockGetFileOption() \
	FogOrdinal10150()

#define D2SoundSmpSetMasterVolume(nVolume) \
	D2soundOrdinal10027((DWORD)(nVolume))

struct ERRORMANAGERSYSINFO
{
	BOOL fValid;
	DWORD dwOsType;
	float flVersion;
	DWORD dwTotalPhysMemory;
	DWORD unobserved_10;
	SYSTEM_INFO tSystemInfo;
};

#endif
