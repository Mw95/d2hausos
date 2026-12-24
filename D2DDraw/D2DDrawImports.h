#ifndef MATCH_D2DDRAW_IMPORTS_H
#define MATCH_D2DDRAW_IMPORTS_H

#include <windows.h>

struct D2TILE;

BOOL __stdcall SFileOpenFileEx(HANDLE hArchive, const char *pszName, DWORD dwFlags, HANDLE *phFile);
BOOL __stdcall SRegLoadData(const char *pszKey, const char *pszValue, DWORD dwFlags, void *pData, DWORD dwBufferSize, DWORD *pdwDataSize);
BOOL __stdcall SRegLoadString(const char *pszKey, const char *pszValue, DWORD dwFlags, char *pszBuffer, DWORD dwBufferChars);
DWORD __fastcall SafesockGetFileOption(void);
void __fastcall FogGammaBuildRamp(int nGammaValue, void *pGammaTable, double flPercentLinear, int nGammaTableEntrySize, int nEntries, int nMaxValue);
void __fastcall D2SoundSmpSetMasterVolume(int nVolume);
BYTE WINAPI PaletteFindNearest(const BYTE *pbPalette, DWORD dwEntries, int nColor0, int nColor1, int nColor2);
void WINAPI CelContextDraw(D2CELCONTEXT *pCelContext, int nX, int nY, int nClipLeft, int nClipRight, BYTE *pDestSurface, int nSurfaceHeight, DWORD dwStride, const BYTE *pbColorMap, const BYTE *pbBlend, const BYTE *pbPreMap);
void WINAPI CelContextDrawRows(D2CELCONTEXT *pCelContext, int nX, int nY, int nClipLeft, int nClipRight, BYTE *pDestSurface, int nSurfaceHeight, DWORD dwStride, const BYTE *pbColorMap, const BYTE *pbBlend, int nFromBottom, int nRows, const BYTE *pbPreMap);
void WINAPI CelContextDrawShadow(D2CELCONTEXT *pCelContext, int nX, int nY, int nClipLeft, int nClipRight, BYTE *pDestSurface, int nSurfaceHeight, DWORD dwStride, const BYTE *pbTable, DWORD dwColor);
DWORD WINAPI CelGetWidth(D2CEL *pCel);
DWORD WINAPI CelGetHeight(D2CEL *pCel);
int WINAPI CelGetOffsetX(D2CEL *pCel);
int WINAPI CelGetOffsetY(D2CEL *pCel);
void WINAPI FastCmpWarp(BYTE *pbSurface, int nPitch);
BOOL WINAPI SpriteCacheGetContextCel(D2CELCONTEXT *ptCelContext, BOOL fPoll, BOOL fAsyncAhead);
BOOL WINAPI TileCacheLoadTile(D2TILE *ptTile, DWORD dwUnused, DWORD dwUnused2);
BOOL __stdcall SFileLoadFileFrom(HANDLE hArchive, const char *pszName, void **ppBuffer, DWORD *pdwSize, DWORD dwExtra, DWORD dwFlags, LPOVERLAPPED ptOverlapped);
BOOL __stdcall SBmpDecodeImage(DWORD dwType, const BYTE *pbData, DWORD dwSize, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth);

extern "C"
{
	__declspec(dllimport) DWORD __stdcall SmackClose(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackDoFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackNextFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackOpen(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackToBuffer(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackWait(DWORD);
}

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
