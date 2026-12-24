/* The statement logic of sCreateSpriteName, sCreateSpritePath, SpriteCacheLoadAhead, SpriteCacheLoadSynch and SpriteCacheTakeFree follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2CMP\\Src\\SpriteCache.cpp"
#include <stdio.h>
#include "D2Cmp.h"
#include "D2Cmp.h"
#include "Storm.h"
#include "Macros.h"
#include "Fog.h"

#define SPRITECACHE_BLOCKS	5120

static D2CELDATAHASH sgtCelDataHash = { 0 };
static D2GFXHASH sgtGfxHash = { 0 };
static D2SPRITECACHE sgtGfxCache = { 0 };
static D2LRUCACHE sgtCelDataCache = { 0 };
static DWORD sgdwCelOffsets[OFFSET_ARRAYSIZE] = { 0 };
static BOOL sgbLowMemory = 0;
static void (__fastcall *sgpfnFreeNode)(DWORD dwValue0, DWORD dwClass, DWORD dwMode) = 0;
static BOOL sgfCelLogged = 0;
static DWORD sgdwCelDataBlocks = 4096;
static DWORD sgbCompressedData = TRUE;
static const char *sgpszExtDcc = ".dcc";
static const char *sgpszExtDc6 = ".dc6";

void __fastcall SpriteCacheInit(D2SPRITECACHE *ptCache, D2POOLSYSTEM *pPool, DWORD dwMaxAllocated, void (__fastcall *pfnFree)(D2GFXELEMENT *ptElement));
D2SPRITEBLOCK * __fastcall SpriteCacheAlloc(D2SPRITECACHE *ptCache, DWORD dwSize, D2GFXELEMENT *pOwner, BOOL fLoad);
static D2SPRITEBLOCK * __fastcall SpriteCacheTakeFree(D2SPRITECACHE *ptCache, DWORD dwSize, BOOL fLoad);
D2SPRITEBLOCK * __fastcall SpriteCacheFree(D2SPRITECACHE *ptCache, D2SPRITEBLOCK *ptBlock, BOOL fLoads);
void __fastcall SpriteCacheGrow(D2SPRITECACHE *ptCache, D2SPRITEBLOCK *ptBlock, DWORD dwMore, BOOL fLoads);
static void __fastcall SpriteCacheLink(D2SPRITECACHE *ptCache, D2SPRITEBLOCK *ptBlock, BOOL fLoad);
static D2SPRITEBLOCK * __fastcall SpriteCachePopHead(D2SPRITECACHE *ptCache, BOOL fLoad);
static void __fastcall SpriteCacheUnlink(D2SPRITECACHE *ptCache, D2SPRITEBLOCK *ptBlock);
static D2CELDATA * __fastcall sValidateCelData(D2CELCONTEXT *ptCelContext, char *pszPath, char *pszName);
void __fastcall SpriteCacheDestroy(D2SPRITECACHE *ptCache);
static BOOL __fastcall sCreateSpriteName(D2CELCONTEXT *ptCelContext, char *pszName);
static BOOL __fastcall sCreateSpritePath(D2CELCONTEXT *ptCelContext, char *pszPath, const char *pszName);
int __stdcall SStrCmpI(const char *pszString1, const char *pszString2, DWORD dwMaxLength);
void __cdecl ErrorManagerLogTo(const char *pszLog, const char *format, ...);

static void __fastcall sInitializeHardwareCelData(D2CELDATA *ptCelData, D2CELCONTEXT *ptCelContext, D2GFXNODE *ptGfxNode);
static BOOL __fastcall sValidateSynchLoadDirectionBlock(D2CELCONTEXT *ptCelContext, D2CELDATA *ptCelData, DWORD dwDirBlock, DWORD dwBlockSize, const char *pszPath);
static __inline D2CEL * __fastcall SpriteCacheGetCel(D2CELCONTEXT *ptCelContext, D2GFXNODE *ptGfxNode);
static void __fastcall SpriteCacheLoadAhead(D2CELCONTEXT *ptCelContext, DWORD dwDirBlock, DWORD dwDirBlockSize, D2CELDATA *ptCelData, char *pszName, char *pszPath, BOOL fAsync);
static BOOL __fastcall SpriteCacheLoadAsync(D2CELCONTEXT *ptCelContext, D2CELDATA *ptCelData, DWORD dwDirBlock, DWORD dwBlockSize, const char *pszPath);
static void __fastcall SpriteCacheFreeNode(D2GFXELEMENT *ptElement);
static void __fastcall SpriteCacheFreeCelData(D2LRUBLOCK *ptBlock);
void __fastcall SpriteCacheTouch(D2SPRITECACHE *ptCache, D2SPRITEBLOCK *ptBlock);

const char * WINAPI D2CMPSpriteCacheGetExtension(BOOL fDcc)
{
	if (fDcc && sgbCompressedData)
		return sgpszExtDcc;
	return sgpszExtDc6;
}

void WINAPI D2CMPSpriteCacheMakeFileName(char *pszFileName, BOOL fDcc, const char *pszFormat, va_list pArgs)
{
	vsprintf(pszFileName, pszFormat, pArgs);
	strcat(pszFileName, fDcc && sgbCompressedData ? sgpszExtDcc : sgpszExtDc6);
}

void WINAPI D2CMPSpriteCacheLoadSettings(BOOL fAllow)
{
	SRegLoadValue("Diablo II", "CompressedData", 1, &sgbCompressedData);
	if (!fAllow)
		sgbCompressedData = FALSE;
}

void WINAPI D2CMPSpriteCacheInit(D2POOLSYSTEM *pPool, DWORD dwGfxMax, DWORD dwCelDataMax, DWORD dwMemory)
{
	DWORD *pSysInfo;

	CodecInit();
	if (!dwMemory)
	{
		pSysInfo = (DWORD *)(INT_PTR)ErrorManagerGetSysInfo();
#line 269
		D2ASSERT(pSysInfo != NULL);
		dwMemory = pSysInfo[3] - 11534336;
	}
	sgbLowMemory = dwMemory < 67108864;
	ErrorManagerLog("Low End Machine: %s", sgbLowMemory ? "TRUE" : "FALSE");
	CelDataHashInit(&sgtCelDataHash);
	LRUCacheDestroy(&sgtCelDataCache);
	memset(&sgtCelDataCache, 0, sizeof(sgtCelDataCache));
	LRUCacheInit(&sgtCelDataCache, pPool, dwCelDataMax, SpriteCacheFreeCelData, sgdwCelDataBlocks);
	ErrorManagerLog("D2CMPSpriteCacheInit: %d", sgtCelDataCache.dwMaxAllocated);
	memset(&sgtGfxHash, 0, sizeof(sgtGfxHash));
	GfxHashInit(&sgtGfxHash);
	SpriteCacheDestroy(&sgtGfxCache);
	memset(&sgtGfxCache, 0, sizeof(sgtGfxCache));
	SpriteCacheInit(&sgtGfxCache, pPool, dwGfxMax, SpriteCacheFreeNode);
}

static void __fastcall SpriteCacheFreeNode(D2GFXELEMENT *ptElement)
{
	D2GFXNODE *ptGfxNode;
	void (__fastcall *pfnFreeNode)(DWORD dwValue0, DWORD dwClass, DWORD dwMode);

	pfnFreeNode = sgpfnFreeNode;
	if (pfnFreeNode)
	{
		ptGfxNode = ptElement->ptGfxNode;
#line 179
		D2ASSERT(ptGfxNode);
		pfnFreeNode(ptGfxNode->dwUnitType, ptGfxNode->nClassId, ptGfxNode->dwMode);
	}
	GfxHashRemove(sgtGfxCache.pMemPool, &sgtGfxHash, ptElement);
}

static void __fastcall SpriteCacheFreeCelData(D2LRUBLOCK *ptBlock)
{
	D2CELDATAELEMENT *ptElement;

	ptElement = (D2CELDATAELEMENT *)ptBlock->pOwner;
	ptElement->lpBlock = NULL;
	CelDataHashRemove(sgtCelDataCache.pMemPool, &sgtCelDataHash, ptElement);
}

void WINAPI D2CMPSpriteCacheShutdown(BOOL fFree)
{
	if (fFree)
	{
		while (sgtGfxCache.dwNumUsed)
		{
			if (!SpriteCacheFree(&sgtGfxCache, NULL, TRUE))
				break;
		}
		if (sgtGfxCache.ptBlocks)
		{
#line 2338
			D2FREEPOOL(sgtGfxCache.pMemPool, sgtGfxCache.ptBlocks);
			sgtGfxCache.ptBlocks = NULL;
		}
		if (sgtGfxCache.pcs)
		{
			DeleteCriticalSection(sgtGfxCache.pcs);
#line 2356
			D2FREE2(sgtGfxCache.pcs);
			sgtGfxCache.pcs = NULL;
		}
	}
	memset(&sgtGfxCache, 0, sizeof(sgtGfxCache));
	if (fFree)
		LRUCacheDestroy(&sgtCelDataCache);
	memset(&sgtCelDataCache, 0, sizeof(sgtCelDataCache));
	CodecShutdown();
}

BOOL WINAPI SpriteCacheLoadDone(BYTE *pbData, DWORD dwSize, DWORD *pCallback)
{
	D2CELDATA *ptCelData;
	D2GFXBLOCK *ptGfxBlock;
	D2SPRITEBLOCK *ptBlock;

	if (!sgtGfxCache.pcs)
		return FALSE;
	ptCelData = (D2CELDATA *)(INT_PTR)pCallback[1];
	ptGfxBlock = (D2GFXBLOCK *)(INT_PTR)pCallback[2];
	ptBlock = ptGfxBlock->ptCacheBlock;
	ptBlock->fSpriteFlags |= spriteFlagNoPurge;
	pCallback[5] = (DWORD)(INT_PTR)CodecDecodeSprite((DWORD *)pbData, sgtGfxCache.pMemPool, dwSize, ptCelData, ptGfxBlock, pCallback[3], pCallback[4], &pCallback[6], ptCelData->szFileName);
	ptBlock->fSpriteFlags &= ~spriteFlagNoPurge;
	ptGfxBlock->bFlags &= ~GFXBLOCK_PENDING;
	SpriteCacheGrow(&sgtGfxCache, ptBlock, pCallback[6], FALSE);
	if (!pCallback[5])
		ptCelData->bFlags |= CELDATAFLAG_NOFILE;
	return TRUE;
}

static __inline DWORD SpriteCacheTurn(DWORD dwDirection, D2CELDATA *ptCelData)
{
	if (ptCelData->tHeader.dwNumDirections > 1)
		return (dwDirection << 6) / ptCelData->tHeader.dwNumDirections;
	return 1;
}

BOOL WINAPI D2CMPSpriteCacheGetContextCel(D2CELCONTEXT *ptCelContext, BOOL fPoll, BOOL fAsyncAhead)
{
	D2CELDATA *ptCelData;
	D2GFXELEMENT *ptElement;
	D2GFXNODE *ptGfxNode;
	DWORD dwDirBlock;
	DWORD dwDirBlockSize;
	DWORD dwDirection;
	ASYNCDATA *hAsyncData;
	BOOL fLoaded;
	BOOL fResult;

	if (!ptCelContext)
		return FALSE;
	ptCelContext->hCel = NULL;
	if (ptCelContext->hCelFile)
	{
		ptCelContext->hCel = (D2CEL *)(INT_PTR)D2CMPCelContextGetCel(ptCelContext);
		return TRUE;
	}
	char szPath[MAX_PATH];
	char szName[MAX_PATH];
	ptCelData = sValidateCelData(ptCelContext, szPath, szName);
	dwDirBlock = 0;
	dwDirBlockSize = 0;
	ptElement = GfxHashFind(&sgtGfxHash, ptCelContext, &dwDirBlock, &dwDirBlockSize, ptCelData);
	fResult = TRUE;
	fLoaded = FALSE;
	if (dwDirBlockSize > 1 && dwDirBlock > 0)
	{
		if (ptElement)
		{
			hAsyncData = ptElement->ptGfxNode->tGfxBlock.lpAsyncData;
			if (!hAsyncData)
				return FALSE;
			fLoaded = AsyncDataIsLoaded(hAsyncData);
		}
		if (!fLoaded && !(ptCelData->bFlags & CELDATAFLAG_NOFILE))
		{
			dwDirection = ptCelContext->dwDirection * ptCelData->tHeader.dwNumDirections >> 6;
			ptCelContext->dwDirection = SpriteCacheTurn(D2CMPCelConvertDirection(dwDirection, ptCelData->tHeader.dwNumDirections, dwDirBlockSize, ptCelContext->bUnitFlags & CELCONTEXTUNIT_CONVERT), ptCelData);
			ptElement = GfxHashFind(&sgtGfxHash, ptCelContext, &dwDirBlock, &dwDirBlockSize, ptCelData);
		}
	}
	if (ptElement)
	{
		ptGfxNode = ptElement->ptGfxNode;
		if (!ptGfxNode)
			return FALSE;
		if (ptGfxNode->tGfxBlock.bFlags & GFXBLOCK_NOFILE)
			return FALSE;
		if (!ptGfxNode->tGfxBlock.lpAsyncData)
			return FALSE;
		if (fPoll)
			return AsyncDataIsLoaded(ptGfxNode->tGfxBlock.lpAsyncData) != 0;
		SpriteCacheTouch(&sgtGfxCache, ptElement->ptCacheBlock);
		if (!ptGfxNode->tGfxBlock.fHardwareCelData)
			sInitializeHardwareCelData(ptCelData, ptCelContext, ptGfxNode);
		ptCelContext->hCel = SpriteCacheGetCel(ptCelContext, ptGfxNode);
		if (!ptCelContext->hCel)
		{
			if (!sgfCelLogged)
			{
				sgfCelLogged = TRUE;
#line 1833
				ErrorManagerLog("Couldn't get cel handle in for:%s  TYPE:%d  CLASS:%d  MODE:%d  FILE:%s  LINE:%d", ptCelContext->tUnitInfo.pszFileName, ptCelContext->dwUnitType, ptCelContext->nClassId, ptCelContext->dwMode, D2_THIS_FILE, __LINE__);
			}
			return FALSE;
		}
		if (!fLoaded && !dwDirBlock && dwDirBlockSize > 1)
		{
			if (!szPath[0] && !sCreateSpritePath(ptCelContext, szPath, szName))
				return FALSE;
			SpriteCacheLoadAhead(ptCelContext, dwDirBlock, dwDirBlockSize, ptCelData, szName, szPath, fAsyncAhead);
		}
	}
	else
	{
		if (fPoll)
			return FALSE;
		if (!szPath[0] && !sCreateSpritePath(ptCelContext, szPath, szName))
			return FALSE;
		fResult = sValidateSynchLoadDirectionBlock(ptCelContext, ptCelData, dwDirBlock, dwDirBlockSize, szPath);
		if (fResult)
			SpriteCacheLoadAhead(ptCelContext, dwDirBlock, dwDirBlockSize, ptCelData, szName, szPath, fAsyncAhead);
	}
	return fResult;
}

static __inline BOOL SpriteCacheFlatPath(char *pszPath, const char *pszFolder, const char *pszName, D2CELCONTEXT *ptCelContext)
{
	if (sgbCompressedData)
	{
		wsprintfA(pszPath, "%s\\%s.dcc", pszFolder, pszName);
		ptCelContext->dwFlags |= CELCONTEXT_DCC;
	}
	else
		wsprintfA(pszPath, "%s\\%s.dc6", pszFolder, pszName);
	return TRUE;
}

static BOOL __fastcall sCreateSpritePath(D2CELCONTEXT *ptCelContext, char *pszPath, const char *pszName)
{
	char szUnit[4];
	char szComponent[4];
	const char *pszFolder;
	BOOL fDcc;

	if (!pszName[0])
	{
		*pszPath = 0;
		return FALSE;
	}
	switch (ptCelContext->dwUnitType)
	{
	case UNITGFX_MISSILE:
		if (!ptCelContext->tUnitInfo.pszFileName)
		{
			*pszPath = 0;
			return FALSE;
		}
		return SpriteCacheFlatPath(pszPath, "DATA\\GLOBAL\\MISSILES", ptCelContext->tUnitInfo.pszFileName, ptCelContext);
	case UNITGFX_ITEM:
		if (!ptCelContext->tUnitInfo.pszFileName)
		{
			*pszPath = 0;
			return FALSE;
		}
		if (ptCelContext->dwMode == 4)
		{
			if (ptCelContext->bUnitFlags & CELCONTEXTUNIT_ITEMLIT)
				wsprintfA(pszPath, "%s\\items\\%s.dc6", "DATA\\GLOBAL", pszName);
			else
				wsprintfA(pszPath, "%s\\items\\%s.dc6", "DATA\\GLOBAL", pszName);
			return TRUE;
		}
		if (ptCelContext->dwMode == 3)
		{
			wsprintfA(pszPath, "%s\\items\\%s.dc6", "DATA\\GLOBAL", pszName);
			return TRUE;
		}
		break;
	case UNITGFX_OVERLAY:
		if (!(ptCelContext->bUnitFlags & 2))
			break;
		if (ptCelContext->dwOverlayClass == 122)
		{
			wsprintfA(pszPath, "%s\\%s.dc6", "DATA\\GLOBAL\\OVERLAYS", pszName);
			return TRUE;
		}
		return SpriteCacheFlatPath(pszPath, "DATA\\GLOBAL\\OVERLAYS", pszName, ptCelContext);
	default:
		fDcc = sgbCompressedData;
		if (fDcc && !SStrCmpI(pszName, "OYTRlitTNhth", 0x7FFFFFFF))
		{
			fDcc = FALSE;
			ptCelContext->dwFlags &= ~CELCONTEXT_DCC;
		}
		switch (ptCelContext->dwUnitType)
		{
		case UNITGFX_PLAYER:
			pszFolder = "DATA\\GLOBAL\\CHARS";
			break;
		case UNITGFX_MONSTER:
			pszFolder = "DATA\\GLOBAL\\MONSTERS";
			switch (ptCelContext->nClassId)
			{
			case 243:
			case 284:
			case 333:
			case 544:
			case 559:
			case 570:
				if (ptCelContext->dwMode)
					break;
			case 242:
			case 251:
			case 367:
			case 521:
				fDcc = FALSE;
				break;
			}
			break;
		case UNITGFX_OBJECT:
			if (ptCelContext->nClassId == 342 || ptCelContext->nClassId == 563)
				fDcc = FALSE;
			pszFolder = "DATA\\GLOBAL\\OBJECTS";
			break;
		default:
			*pszPath = 0;
			return FALSE;
		}
		szUnit[3] = 0;
		szComponent[3] = 0;
		szUnit[0] = ptCelContext->tUnitInfo.achUnitToken[0] == ' ' ? 0 : ptCelContext->tUnitInfo.achUnitToken[0];
		szUnit[1] = ptCelContext->tUnitInfo.achUnitToken[1] == ' ' ? 0 : ptCelContext->tUnitInfo.achUnitToken[1];
		szUnit[2] = ptCelContext->tUnitInfo.achUnitToken[2] == ' ' ? 0 : ptCelContext->tUnitInfo.achUnitToken[2];
		szComponent[0] = ptCelContext->tUnitInfo.achComponentToken[0] == ' ' ? 0 : ptCelContext->tUnitInfo.achComponentToken[0];
		szComponent[1] = ptCelContext->tUnitInfo.achComponentToken[1] == ' ' ? 0 : ptCelContext->tUnitInfo.achComponentToken[1];
		szComponent[2] = ptCelContext->tUnitInfo.achComponentToken[2] == ' ' ? 0 : ptCelContext->tUnitInfo.achComponentToken[2];
		if (fDcc)
		{
			wsprintfA(pszPath, "%s\\%s\\%s\\%s.dcc", pszFolder, szUnit, szComponent, pszName);
			ptCelContext->dwFlags |= CELCONTEXT_DCC;
		}
		else
			wsprintfA(pszPath, "%s\\%s\\%s\\%s.dc6", pszFolder, szUnit, szComponent, pszName);
		return TRUE;
	}
	*pszPath = 0;
	return FALSE;
}

static D2CELDATA * __fastcall sValidateCelData(D2CELCONTEXT *ptCelContext, char *pszPath, char *pszName)
{
	D2CELDATAELEMENT *ptHashTableElement;
	D2CELDATA *ptCelData;
	DWORD dwFileSize;
	DWORD dwTotalCels;
	DWORD dwNumDirections;
	DWORD dwNumFrames;
	DWORD dwHeader0;
	DWORD dwHeader1;
	DWORD dwHeader2;
	HANDLE hFile;
	DWORD i;

	*pszPath = 0;
	if (!sCreateSpriteName(ptCelContext, pszName))
		return NULL;
	ptHashTableElement = CelDataHashFind(&sgtCelDataHash, pszName);
	if (ptHashTableElement)
	{
		LRUCacheTouch(&sgtCelDataCache, ptHashTableElement->lpBlock);
		ptCelData = (D2CELDATA *)ptHashTableElement->lpBlock->lpData;
	}
	else
	{
		if (!sCreateSpritePath(ptCelContext, pszPath, pszName))
			return NULL;
		ptHashTableElement = CelDataHashAdd(sgtCelDataCache.pMemPool, &sgtCelDataHash, NULL, pszName);
#line 1032
		D2ASSERT(ptHashTableElement);
		ptHashTableElement->lpBlock = LRUCacheAlloc(&sgtCelDataCache, sizeof(D2CELDATA), ptHashTableElement);
#line 1037
		D2ASSERT(ptHashTableElement->lpBlock);
		ptCelData = (D2CELDATA *)ptHashTableElement->lpBlock->lpData;
		memset(ptCelData, 0, sizeof(D2CELDATA));
		strcpy(ptCelData->szFileName, pszName);
		if (ptCelContext->dwFlags & CELCONTEXT_DCC)
		{
			if (!CodecReadHeader(pszPath, ptCelData))
				ptCelData->bFlags |= CELDATAFLAG_NOFILE;
		}
		else
		{
			SafesockOpenStormFile(pszPath, &hFile);
			if (hFile)
			{
				{
					DWORD tHeader[7];

					memset(tHeader, 0, sizeof(tHeader));
					SafesockReadStormFile(hFile, tHeader, 6 * sizeof(DWORD), 0, 0, 0, 0);
					dwNumDirections = tHeader[4];
					dwNumFrames = tHeader[5];
					dwHeader1 = tHeader[1];
					dwHeader0 = tHeader[0];
					dwHeader2 = tHeader[2];
				}
				dwFileSize = SafesockGetStormFileSize(hFile, 0);
				ptCelData->tHeader.dwNumDirections = dwNumDirections;
				ptCelData->tHeader.dwNumFrames = dwNumFrames;
				ptCelData->tHeader.field_04 = dwHeader1;
				ptCelData->tHeader.dwVersion = dwHeader0;
				ptCelData->tHeader.field_08 = dwHeader2;
				dwTotalCels = dwNumFrames * dwNumDirections;
#line 1080
				D2ASSERT(dwTotalCels < OFFSET_ARRAYSIZE);
				SafesockReadStormFile(hFile, sgdwCelOffsets, dwTotalCels * sizeof(DWORD), 0, 0, 0, 0);
				SafesockCloseStormFile(hFile);
#line 1085
				D2ASSERT(ptCelData->tHeader.dwNumDirections < MAX_DIROFFSETS);

				for (i = 0; i < ptCelData->tHeader.dwNumDirections; i++)
					ptCelData->adwDirOffsets[i] = sgdwCelOffsets[ptCelData->tHeader.dwNumFrames * i];
				ptCelData->adwDirOffsets[ptCelData->tHeader.dwNumDirections] = dwFileSize;
			}
			else
				ptCelData->bFlags |= CELDATAFLAG_NOFILE;
		}
	}
#line 1104
	D2ASSERTMSG(ptCelData, "[sValidateCelData] ptCelData was NULL.\n");
	return ptCelData;
}

static BOOL __fastcall sCreateSpriteName(D2CELCONTEXT *ptCelContext, char *pszName)
{
	char *pszToken;
	char achToken[4];

	switch (ptCelContext->dwUnitType)
	{
	case UNITGFX_ITEM:
		if (!ptCelContext->tUnitInfo.pszFileName)
			break;
		strcpy(pszName, ptCelContext->tUnitInfo.pszFileName);
		goto DONE;
	case UNITGFX_MISSILE:
		if (!ptCelContext->tUnitInfo.pszFileName)
			break;
		if (sgbCompressedData)
			ptCelContext->dwFlags |= CELCONTEXT_DCC;
		strcpy(pszName, ptCelContext->tUnitInfo.pszFileName);
		goto DONE;
	case UNITGFX_OVERLAY:
		if ((ptCelContext->bUnitFlags & 2) && ptCelContext->tUnitInfo.pszFileName)
		{
		if (ptCelContext->dwOverlayClass != 122 && sgbCompressedData)
			ptCelContext->dwFlags |= CELCONTEXT_DCC;
		strcpy(pszName, ptCelContext->tUnitInfo.pszFileName);
		goto DONE;
		}
		*pszName = 0;
		return FALSE;
	case UNITGFX_PLAYER:
	case UNITGFX_MONSTER:
	case UNITGFX_OBJECT:
		pszToken = pszName;
		*(DWORD *)achToken = ptCelContext->tUnitInfo.dwUnitToken;
		if (achToken[0] != ' ')
		{
			*pszToken++ = achToken[0];
			if (achToken[1] != ' ')
			{
				*pszToken++ = achToken[1];
				if (achToken[2] != ' ')
					*pszToken++ = achToken[2];
			}
		}
		*(DWORD *)achToken = ptCelContext->tUnitInfo.dwComponentToken;
		if (achToken[0] != ' ')
		{
			*pszToken++ = achToken[0];
			if (achToken[1] != ' ')
			{
				*pszToken++ = achToken[1];
				if (achToken[2] != ' ')
					*pszToken++ = achToken[2];
			}
		}
		*(DWORD *)achToken = ptCelContext->tUnitInfo.dwVariantToken;
		if (achToken[0] != ' ')
		{
			*pszToken++ = achToken[0];
			if (achToken[1] != ' ')
			{
				*pszToken++ = achToken[1];
				if (achToken[2] != ' ')
					*pszToken++ = achToken[2];
			}
		}
		*(DWORD *)achToken = ptCelContext->tUnitInfo.dwModeToken;
		if (achToken[0] != ' ')
		{
			*pszToken++ = achToken[0];
			if (achToken[1] != ' ')
			{
				*pszToken++ = achToken[1];
				if (achToken[2] != ' ')
					*pszToken++ = achToken[2];
			}
		}
		*(DWORD *)achToken = ptCelContext->tUnitInfo.dwWClassToken;
		if (achToken[0] != ' ')
		{
			*pszToken++ = achToken[0];
			if (achToken[1] != ' ')
			{
				*pszToken++ = achToken[1];
				if (achToken[2] != ' ')
					*pszToken++ = achToken[2];
			}
		}
		*pszToken = 0;
		switch (ptCelContext->dwUnitType)
		{
		case UNITGFX_MONSTER:
			switch (ptCelContext->nClassId)
			{
			case 243:
			case 284:
			case 333:
			case 544:
			case 559:
			case 570:
				if (ptCelContext->dwMode)
					break;
			case 242:
			case 251:
			case 367:
			case 521:
				goto DONE;
			}
			break;
		case UNITGFX_OBJECT:
			if (ptCelContext->nClassId == 342 || ptCelContext->nClassId == 563)
				goto DONE;
			break;
		}
		if (sgbCompressedData)
			ptCelContext->dwFlags |= CELCONTEXT_DCC;
		goto DONE;
	}
	*pszName = 0;
	return FALSE;
DONE:
	return TRUE;
}

static void __fastcall sInitializeHardwareCelData(D2CELDATA *ptCelData, D2CELCONTEXT *ptCelContext, D2GFXNODE *ptGfxNode)
{
	char szMessage[256];
	D2CELSLOT *ptSlot;
	BYTE *lpbData;
	D2CEL *pCel;
	DWORD dwOffset;
	DWORD dwFrame;
	DWORD dwSlots;
	D2GFXBLOCK *ptGfxBlock;

#line 1270
	D2ASSERT(ptCelContext);
#line 1271
	D2ASSERT(ptGfxNode);
#line 1272
	D2ASSERT(!(ptCelData->bFlags & CELDATAFLAG_NOFILE));
	ptGfxBlock = &ptGfxNode->tGfxBlock;
#line 1275
	D2ASSERT(!ptGfxBlock->fHardwareCelData);
	dwSlots = (DWORD)ptGfxBlock->bCelsPerDirection * ptGfxBlock->bNumDirections;
#line 1280
	ptSlot = (D2CELSLOT *)D2ALLOCPOOL(sgtGfxCache.pMemPool, dwSlots * sizeof(D2CELSLOT));
	memset(ptSlot, 0, dwSlots * sizeof(D2CELSLOT));
	lpbData = AsyncDataGetBuffer(ptGfxBlock->lpAsyncData);
#line 1293
	D2ASSERT(lpbData);
	dwOffset = ptGfxBlock->nOffsets[ptGfxBlock->bFirstDirection];
	for (dwFrame = 0; dwFrame < (DWORD)ptGfxBlock->bCelsPerDirection * ptGfxBlock->bNumDirections; dwFrame++)
	{
		pCel = (D2CEL *)(lpbData + dwOffset);
		if (pCel->dwFlags || pCel->dwWidth > 256 || pCel->dwHeight > 256)
		{
			char szPath[MAX_PATH];
			char szName[MAX_PATH];

			sCreateSpriteName(ptCelContext, szName);
			sCreateSpritePath(ptCelContext, szPath, szName);
#line 1418
			D2FATAL(DataArraysSprintf(szMessage, "[sInitializeHardwareCelData] There offsets are screwed for the Cel File:\n\n%s\n", szPath));

		}
		pCel->ptSlot = ptSlot;
		ptSlot++;
		dwOffset += CELSIZE(pCel->dwDataSize + pCel->dwExtraSize);
	}
	ptGfxBlock->fHardwareCelData = TRUE;
}

static __inline D2GFXNODE *SpriteCacheInitNode(D2SPRITEBLOCK *ptBlock, D2CELCONTEXT *ptCelContext)
{
	D2GFXNODE *ptGfxNode;

	ptGfxNode = (D2GFXNODE *)ptBlock->lpData;
	memset(ptGfxNode, 0, sizeof(D2GFXNODE));
	ptGfxNode->adwTokens[0] = ptCelContext->tUnitInfo.dwUnitToken;
	ptGfxNode->adwTokens[3] = ptCelContext->tUnitInfo.dwModeToken;
	ptGfxNode->adwTokens[1] = ptCelContext->tUnitInfo.dwComponentToken;
	ptGfxNode->adwTokens[2] = ptCelContext->tUnitInfo.dwVariantToken;
	ptGfxNode->adwTokens[4] = ptCelContext->tUnitInfo.dwWClassToken;
	ptGfxNode->tGfxBlock.ptCacheBlock = ptBlock;
	return ptGfxNode;
}

static __inline void SpriteCacheSetBlock(D2GFXNODE *ptGfxNode, D2CELDATA *ptCelData, DWORD dwDirBlock, DWORD dwBlockSize)
{
	ptGfxNode->tGfxBlock.bNumDirections = (BYTE)dwBlockSize;
	ptGfxNode->tGfxBlock.bFirstDirection = (BYTE)(dwBlockSize * dwDirBlock);
	ptGfxNode->tGfxBlock.bCelsPerDirection = (BYTE)ptCelData->tHeader.dwNumFrames;
	ptGfxNode->tGfxBlock.field_03 = (BYTE)(ptCelData->tHeader.dwNumDirections + 1);
}

static __inline DWORD SpriteCacheDirection(D2CELCONTEXT *ptCelContext, D2GFXBLOCK *ptGfxBlock)
{
	if (CELCONTEXT_ISOVERLAY(ptCelContext))
		return D2CMPCelGetGameDirection(ptCelContext->dwDirection, ptGfxBlock->field_03 - 1);
	if (ptCelContext->dwUnitType == UNITGFX_OBJECT)
		return 0;
	if (ptCelContext->dwUnitType == UNITGFX_ITEM)
		return ptCelContext->dwDirection;
	return D2CMPCelGetGameDirection(ptCelContext->dwDirection, ptGfxBlock->field_03 - 1);
}

static __inline void SpriteCacheLoadSynch(D2CELCONTEXT *ptCelContext, DWORD dwDirBlock, DWORD dwBlockSize, const char *pszPath, D2CELDATA *ptCelData, D2GFXNODE *ptGfxNode)
{
	DWORD *pdwOffset;
	DWORD dwFirstOffset;
	DWORD dwSize;
	DWORD dwFirst;
	DWORD dwLast;
	ASYNCDATA *hAsyncData;
	DWORD i;

	if (CELCONTEXT_ISOVERLAY(ptCelContext) || ptCelContext->dwUnitType == UNITGFX_MISSILE)
	{
		if (dwBlockSize != 1)
			return;
		dwFirst = D2CMPCelGetGameDirection(ptCelContext->dwDirection, ptCelData->tHeader.dwNumDirections);
		dwLast = dwFirst + 1;
	}
	else if (ptCelContext->dwUnitType == UNITGFX_OBJECT)
	{
		dwFirst = 0;
		dwLast = 1;
	}
	else if (ptCelContext->dwUnitType == UNITGFX_ITEM)
	{
		dwFirst = ptCelContext->dwDirection;
		dwLast = dwFirst + 1;
	}
	else
	{
		if (ptCelContext->dwUnitType == UNITGFX_MONSTER && dwBlockSize == 1)
			dwFirst = D2CMPCelGetGameDirection(ptCelContext->dwDirection, ptCelData->tHeader.dwNumDirections);
		else
			dwFirst = dwDirBlock * dwBlockSize;
		dwLast = dwFirst + dwBlockSize;
	}
	pdwOffset = &ptCelData->adwDirOffsets[dwFirst];
	dwSize = ptCelData->adwDirOffsets[dwLast] - *pdwOffset;
	if (!dwSize)
	{
		char szPath[MAX_PATH];
		char szName[MAX_PATH];

		sCreateSpriteName(ptCelContext, szName);
		sCreateSpritePath(ptCelContext, szPath, szName);
		ErrorManagerLog("[sValidateSynchLoadDirectionBlock] There are differences between the CEL Data and the Cel File: %s", szPath);
		return;
	}
	if (ptGfxNode->tGfxBlock.lpAsyncData)
		return;
	SpriteCacheSetBlock(ptGfxNode, ptCelData, dwDirBlock, dwBlockSize);
	dwFirstOffset = *pdwOffset;
	for (i = dwFirst; i <= dwLast; i++)
	{
#line 841
		D2ASSERT(i < MAX_DIROFFSETS);
		ptGfxNode->tGfxBlock.nOffsets[i] = ptCelData->adwDirOffsets[i] - dwFirstOffset;
#line 843
		D2ASSERT(ptGfxNode->tGfxBlock.nOffsets[i] >= 0);
	}
	if (ptCelData->bFlags & CELDATAFLAG_DCC)
	{
		DWORD tLoad[7];

		memset(tLoad, 0, sizeof(tLoad));
		tLoad[0] = (DWORD)(INT_PTR)SpriteCacheLoadDone;
		tLoad[1] = (DWORD)(INT_PTR)ptCelData;
		tLoad[2] = (DWORD)(INT_PTR)&ptGfxNode->tGfxBlock;
		tLoad[3] = dwDirBlock * dwBlockSize;
		tLoad[4] = dwBlockSize;
		ptGfxNode->tGfxBlock.bFlags |= GFXBLOCK_PENDING;
#line 868
		hAsyncData = D2ASYNCLOAD(sgtGfxCache.pMemPool, pszPath, FALSE, *pdwOffset, dwSize, NULL, tLoad, -2);
		ptGfxNode->tGfxBlock.lpAsyncData = hAsyncData;
		AsyncDataGetSize(ptGfxNode->tGfxBlock.lpAsyncData);
	}
	else
	{
#line 882
		hAsyncData = D2ASYNCLOAD(sgtGfxCache.pMemPool, pszPath, FALSE, *pdwOffset, dwSize, NULL, NULL, -2);
		ptGfxNode->tGfxBlock.lpAsyncData = hAsyncData;
	}
#line 886
	D2ASSERT(ptGfxNode->tGfxBlock.lpAsyncData);
}

static BOOL __fastcall sValidateSynchLoadDirectionBlock(D2CELCONTEXT *ptCelContext, D2CELDATA *ptCelData, DWORD dwDirBlock, DWORD dwBlockSize, const char *pszPath)
{
	D2SPRITEBLOCK *ptBlock;
	D2GFXNODE *ptGfxNode;
	D2GFXELEMENT *ptHashTableElement;

	if (!ptCelData)
		return FALSE;
	ptBlock = SpriteCacheAlloc(&sgtGfxCache, sizeof(D2GFXNODE), NULL, FALSE);
	if (!ptBlock)
		return FALSE;
	ptGfxNode = (D2GFXNODE *)ptBlock->lpData;
	memset(ptGfxNode, 0, sizeof(D2GFXNODE));
	ptGfxNode->dwUnitType = ptCelContext->dwUnitType;
	ptGfxNode->adwTokens[0] = ptCelContext->tUnitInfo.dwUnitToken;
	ptGfxNode->adwTokens[3] = ptCelContext->tUnitInfo.dwModeToken;
	ptGfxNode->adwTokens[1] = ptCelContext->tUnitInfo.dwComponentToken;
	ptGfxNode->adwTokens[2] = ptCelContext->tUnitInfo.dwVariantToken;
	ptGfxNode->adwTokens[4] = ptCelContext->tUnitInfo.dwWClassToken;
	ptGfxNode->tGfxBlock.ptCacheBlock = ptBlock;
	if (!(ptCelData->bFlags & CELDATAFLAG_NOFILE))
	{
		ptGfxNode->nClassId = ptCelContext->nClassId;
		ptGfxNode->dwMode = ptCelContext->dwMode;
		SpriteCacheLoadSynch(ptCelContext, dwDirBlock, dwBlockSize, pszPath, ptCelData, ptGfxNode);
	}
	ptHashTableElement = GfxHashAdd(sgtGfxCache.pMemPool, &sgtGfxHash, (D2GFXNODE *)ptBlock->lpData, ptCelContext, ptCelData);
#line 1486
	D2ASSERT(ptHashTableElement);
	ptBlock->ptOwner = ptHashTableElement;
	ptHashTableElement->ptCacheBlock = ptBlock;
	if (ptCelData->bFlags & CELDATAFLAG_NOFILE)
	{
		ptGfxNode->tGfxBlock.bFlags |= GFXBLOCK_NOFILE;
		return FALSE;
	}
	if (!ptGfxNode->tGfxBlock.fHardwareCelData)
		sInitializeHardwareCelData(ptCelData, ptCelContext, ptGfxNode);
	ptCelContext->hCel = SpriteCacheGetCel(ptCelContext, ptGfxNode);
	if (!ptCelContext->hCel)
	{
#line 1515
		ErrorManagerLog("Couldn't get cel handle in for:%s  FILE:%s  LINE:%d", ptCelContext->tUnitInfo.pszFileName, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	return TRUE;
}

static __inline D2CEL * __fastcall SpriteCacheFindCel(D2CELCONTEXT *ptCelContext, D2GFXBLOCK *ptGfxBlock, BYTE *lpbData)
{
	D2CEL *pCel;
	int nDirection;
	int nOffset;
	int nCel;

	if (!lpbData)
		return NULL;
	if (!ptGfxBlock)
		return NULL;
	if (ptCelContext->dwFrame >= ptGfxBlock->bCelsPerDirection)
	{
		ErrorManagerLog("(ptCelContext->dwCel < ptGfxBlock->bNumCelsPerDir)");
		return NULL;
	}
	pCel = (D2CEL *)lpbData;
	nDirection = SpriteCacheDirection(ptCelContext, ptGfxBlock);
	if (nDirection >= (int)ptGfxBlock->field_03 - 1)
	{
		ErrorManagerLog("SpriteCache.cpp:sFindCel()  (nDirection >= (int)ptGfxBlock->bNumOffsets - 1)");
		return NULL;
	}
	nOffset = ptGfxBlock->nOffsets[nDirection];
	if (nOffset < 0)
	{
		ErrorManagerLog("SpriteCache.cpp:sFindCel()  (nOffset < 0)");
		return NULL;
	}
	for (nCel = 0; nCel <= (int)ptCelContext->dwFrame; nCel++)
	{
		pCel = (D2CEL *)(lpbData + nOffset);
		if (pCel->dwFlags != 0)
		{
			ErrorManagerLog("SpriteCache.cpp:sFindCel()  (ptCel->dwFlags != 0)");
			return NULL;
		}
		if (pCel->dwWidth > 256 || pCel->dwHeight > 256)
		{
			ErrorManagerLog("SpriteCache.cpp:sFindCel()  (ptCel->dwWidth > 256 || ptCel->dwHeight > 256)");
			return NULL;
		}
		nOffset += CELSIZE(pCel->dwDataSize + pCel->dwExtraSize);
		if (nOffset < 0)
		{
			ErrorManagerLog("SpriteCache.cpp:sFindCel():2  (nOffset < 0)");
			return NULL;
		}
	}
	return pCel;
}

static __inline D2CEL * __fastcall SpriteCacheGetCel(D2CELCONTEXT *ptCelContext, D2GFXNODE *ptGfxNode)
{
	BYTE *lpbData;
	D2GFXBLOCK *ptGfxBlock;

	if (ptGfxNode->tGfxBlock.lpAsyncData)
	{
		ptGfxBlock = &ptGfxNode->tGfxBlock;
		lpbData = AsyncDataGetBuffer(ptGfxBlock->lpAsyncData);
		if (lpbData)
		{
			ptCelContext->dwCelsPerDirection = ptGfxBlock->bCelsPerDirection;
			return SpriteCacheFindCel(ptCelContext, ptGfxBlock, lpbData);
		}
	}
	return NULL;
}

static void __fastcall SpriteCacheLoadAhead(D2CELCONTEXT *ptCelContext, DWORD dwDirBlock, DWORD dwDirBlockSize, D2CELDATA *ptCelData, char *pszName, char *pszPath, BOOL fAsync)
{
	BOOL fAhead;
	DWORD nDirs;

	if (!ptCelData || !ptCelContext)
		return;
	fAhead = TRUE;
	if (!CELCONTEXT_ISOVERLAY(ptCelContext) && ptCelContext->dwUnitType == UNITGFX_PLAYER)
	{
		if (!(ptCelContext->bUnitFlags & CELCONTEXTUNIT_PLAYERSEP) || !ptCelContext->dwMode || ptCelContext->dwMode == 17 || sgbLowMemory)
			fAhead = FALSE;
	}
	if (dwDirBlock || dwDirBlockSize <= 1 || !fAhead)
		return;
	nDirs = 2 * dwDirBlockSize;
	ptCelContext->dwDirection = SpriteCacheTurn(D2CMPCelGetDirectionConversion(dwDirBlockSize, nDirs), ptCelData);
	if (GfxHashFind(&sgtGfxHash, ptCelContext, &dwDirBlock, &dwDirBlockSize, ptCelData))
		return;
#line 1670
	D2ASSERT(dwDirBlock == 1);
#line 1671
	D2ASSERT(dwDirBlockSize > 1);
	if (!pszName[0] && !sCreateSpriteName(ptCelContext, pszName))
		return;
	if (!pszPath[0] && !sCreateSpritePath(ptCelContext, pszPath, pszName))
		return;
	if (fAsync)
		SpriteCacheLoadAsync(ptCelContext, ptCelData, dwDirBlock, dwDirBlockSize, pszPath);
	else
		sValidateSynchLoadDirectionBlock(ptCelContext, ptCelData, dwDirBlock, dwDirBlockSize, pszPath);
}

static __inline BOOL SpriteCacheAddAsyncNode(D2SPRITEBLOCK *ptBlock, D2GFXNODE *ptGfxNode, D2CELCONTEXT *ptCelContext, D2CELDATA *ptCelData)
{
	D2GFXELEMENT *ptHashTableElement;

	ptHashTableElement = GfxHashAdd(sgtGfxCache.pMemPool, &sgtGfxHash, (D2GFXNODE *)ptBlock->lpData, ptCelContext, ptCelData);
#line 1584
	D2ASSERT(ptHashTableElement);
	ptBlock->ptOwner = ptHashTableElement;
	ptHashTableElement->ptCacheBlock = ptBlock;
	if (ptCelData->bFlags & CELDATAFLAG_NOFILE)
	{
		ptGfxNode->tGfxBlock.bFlags |= GFXBLOCK_NOFILE;
		return FALSE;
	}
	ptGfxNode->tGfxBlock.bFlags |= GFXBLOCK_BLOCKS;
	return TRUE;
}

static BOOL __fastcall SpriteCacheLoadAsync(D2CELCONTEXT *ptCelContext, D2CELDATA *ptCelData, DWORD dwDirBlock, DWORD dwBlockSize, const char *pszPath)
{
	D2SPRITEBLOCK *ptBlock;
	D2GFXNODE *ptGfxNode;
	DWORD *pdwOffset;
	DWORD dwFirstOffset;
	DWORD dwSize;
	DWORD dwFirst;
	DWORD dwLast;
	ASYNCDATA *hAsyncData;
	DWORD i;

	if (!sgtGfxCache.pcs)
		return FALSE;
	ptBlock = SpriteCacheAlloc(&sgtGfxCache, sizeof(D2GFXNODE), NULL, TRUE);
	if (ptBlock)
	{
		ptGfxNode = SpriteCacheInitNode(ptBlock, ptCelContext);
		while (1)
		{
			if (!(ptCelData->bFlags & CELDATAFLAG_NOFILE))
			{
				ptGfxNode->nClassId = ptCelContext->nClassId;
				ptGfxNode->dwMode = ptCelContext->dwMode;
#line 904
				D2ASSERT(ptCelData);
#line 905
				D2ASSERT(ptGfxNode);
#line 906
				D2ASSERT(ptCelContext);
				dwFirst = 0;
				dwLast = 0;
				if (ptCelContext->dwUnitType == UNITGFX_MONSTER || ptCelContext->dwUnitType == UNITGFX_PLAYER)
				{
					if (ptCelContext->dwUnitType == UNITGFX_MONSTER && dwBlockSize == 1 && ptCelData->tHeader.dwNumDirections != 1)
						break;
					dwFirst = dwDirBlock * dwBlockSize;
					dwLast = dwFirst + dwBlockSize;
				}
				pdwOffset = &ptCelData->adwDirOffsets[dwFirst];
				dwSize = ptCelData->adwDirOffsets[dwLast] - *pdwOffset;
#line 930
				D2ASSERT(dwSize);
#line 931
				D2ASSERT(!ptGfxNode->tGfxBlock.lpAsyncData);
				SpriteCacheSetBlock(ptGfxNode, ptCelData, dwDirBlock, dwBlockSize);
				dwFirstOffset = *pdwOffset;
				for (i = dwFirst; i <= dwLast; i++)
				{
#line 954
					D2ASSERT(i < MAX_DIROFFSETS);
					ptGfxNode->tGfxBlock.nOffsets[i] = ptCelData->adwDirOffsets[i] - dwFirstOffset;
#line 956
					D2ASSERT(ptGfxNode->tGfxBlock.nOffsets[i] >= 0);
				}
				if (ptCelData->bFlags & CELDATAFLAG_DCC)
				{
					DWORD tLoad[7];

					memset(tLoad, 0, sizeof(tLoad));
					tLoad[0] = (DWORD)(INT_PTR)SpriteCacheLoadDone;
					tLoad[1] = (DWORD)(INT_PTR)ptCelData;
					tLoad[2] = (DWORD)(INT_PTR)&ptGfxNode->tGfxBlock;
					tLoad[3] = dwDirBlock * dwBlockSize;
					tLoad[4] = dwBlockSize;
					ptGfxNode->tGfxBlock.bFlags |= GFXBLOCK_PENDING;
#line 977
					hAsyncData = D2ASYNCLOAD(sgtGfxCache.pMemPool, pszPath, TRUE, *pdwOffset, dwSize, NULL, tLoad, -2);
					ptGfxNode->tGfxBlock.lpAsyncData = hAsyncData;
				}
				else
				{
#line 987
					hAsyncData = D2ASYNCLOAD(sgtGfxCache.pMemPool, pszPath, TRUE, *pdwOffset, dwSize, NULL, NULL, -2);
					ptGfxNode->tGfxBlock.lpAsyncData = hAsyncData;
				}
				if (ptGfxNode->tGfxBlock.lpAsyncData && dwSize != (DWORD)-1)
					SpriteCacheGrow(&sgtGfxCache, ptBlock, dwSize, TRUE);
				else
					break;
			}
			return SpriteCacheAddAsyncNode(ptBlock, ptGfxNode, ptCelContext, ptCelData);
		}
		SpriteCacheFree(&sgtGfxCache, ptBlock, TRUE);
	}
	return FALSE;
}

BOOL WINAPI D2CMPSpriteCacheLoadContext(D2CELCONTEXT *ptCelContext)
{
	D2CELDATA *ptCelData;
	D2GFXELEMENT *ptHashTableElement;
	DWORD dwDirBlock;
	DWORD dwDirBlockSize;
	DWORD dwDirection;

#line 1902
	D2ASSERT(ptCelContext);
	if (ptCelContext->hCelFile)
	{
		ptCelContext->hCel = (D2CEL *)(INT_PTR)D2CMPCelContextGetCel(ptCelContext);
		return TRUE;
	}
	{
		char szPath[MAX_PATH];
		char szName[MAX_PATH];

		ptCelData = sValidateCelData(ptCelContext, szPath, szName);
		if (!ptCelData)
			return FALSE;
		dwDirBlock = 0;
		dwDirBlockSize = 0;
		ptHashTableElement = GfxHashFind(&sgtGfxHash, ptCelContext, &dwDirBlock, &dwDirBlockSize, ptCelData);
		if (ptHashTableElement)
		{
			if (ptHashTableElement->ptGfxNode->tGfxBlock.bFlags & GFXBLOCK_NOFILE)
				ptCelContext->dwFlags |= CELCONTEXT_LOADED;
			return TRUE;
		}
		if (dwDirBlockSize > 1 && dwDirBlock > 0 && !(ptCelData->bFlags & CELDATAFLAG_NOFILE))
		{
			dwDirection = ptCelContext->dwDirection * ptCelData->tHeader.dwNumDirections >> 6;
			ptCelContext->dwDirection = SpriteCacheTurn(D2CMPCelConvertDirection(dwDirection, ptCelData->tHeader.dwNumDirections, dwDirBlockSize, ptCelContext->bUnitFlags & CELCONTEXTUNIT_CONVERT), ptCelData);
			ptHashTableElement = GfxHashFind(&sgtGfxHash, ptCelContext, &dwDirBlock, &dwDirBlockSize, ptCelData);
#line 1961
			D2ASSERT(ptHashTableElement);
#line 1962
			D2ASSERT(dwDirBlock == 0);
		}
		if (!szPath[0] && !sCreateSpritePath(ptCelContext, szPath, szName))
			return FALSE;
		return SpriteCacheLoadAsync(ptCelContext, ptCelData, dwDirBlock, dwDirBlockSize, szPath);
	}
}

void __fastcall D2CMPSpriteCacheNothing(void)
{
	GfxHashNothing(&sgtGfxHash);
}

DWORD __fastcall D2CMPSpriteCacheGetAllocated(void)
{
	DWORD dwAllocated;

#line 1996
	D2ASSERT(sgtGfxCache.pcs);
	EnterCriticalSection(sgtGfxCache.pcs);
	dwAllocated = sgtGfxCache.dwAllocated;
	LeaveCriticalSection(sgtGfxCache.pcs);
	return dwAllocated;
}

DWORD __fastcall D2CMPSpriteCacheGetMax(void)
{
	return sgtGfxCache.dwMaxAllocated;
}

void __fastcall D2CMPSpriteCacheCelDataNothing(void)
{
	CelDataHashNothing(&sgtCelDataHash);
}

DWORD __fastcall D2CMPSpriteCacheGetCelDataAllocated(void)
{
	return sgtCelDataCache.dwAllocated;
}

DWORD __fastcall D2CMPSpriteCacheGetCelDataMax(void)
{
	return sgtCelDataCache.dwMaxAllocated;
}

void __fastcall SpriteCacheInit(D2SPRITECACHE *ptCache, D2POOLSYSTEM *pPool, DWORD dwMaxAllocated, void (__fastcall *pfnFree)(D2GFXELEMENT *ptElement))
{
	int i;
	D2SPRITEBLOCK *ptBlock;

	ptCache->pMemPool = pPool;
	ptCache->dwMaxAllocated = dwMaxAllocated;
	ptCache->dwAllocated = 0;
	ptCache->field_2c = pfnFree;
#line 2268
	ptCache->ptBlocks = (D2SPRITEBLOCK *)D2ALLOCPOOL(pPool, SPRITECACHE_BLOCKS * sizeof(D2SPRITEBLOCK));
	memset(ptCache->ptBlocks, 0, SPRITECACHE_BLOCKS * sizeof(D2SPRITEBLOCK));
	for (i = 0; i < SPRITECACHE_BLOCKS; i++)
	{
		ptBlock = &ptCache->ptBlocks[i];
		if (i < SPRITECACHE_BLOCKS - 1)
			ptBlock->ptNext = &ptCache->ptBlocks[i + 1];
		if (i > 0)
			ptBlock->ptPrev = &ptCache->ptBlocks[i - 1];
		ptBlock->lpData = NULL;
		ptBlock->dwSize = 0;
		ptBlock->ptOwner = NULL;
	}
	ptCache->dwNumUsed = 0;
	ptCache->ptFreeHead = ptCache->ptBlocks;
	ptCache->ptFreeTail = &ptCache->ptBlocks[SPRITECACHE_BLOCKS - 1];
	ptCache->ptUsedHead = NULL;
	ptCache->ptUsedTail = NULL;
	ptCache->ptLoadHead = NULL;
	ptCache->ptLoadTail = NULL;
	ptCache->dwNumAllocs = 0;
	ptCache->dwNumUses = 0;
	if (!ptCache->pcs)
	{
#line 2308
		ptCache->pcs = (CRITICAL_SECTION *)D2ALLOC2(sizeof(CRITICAL_SECTION));
		InitializeCriticalSection(ptCache->pcs);
	}
}

void __fastcall SpriteCacheDestroy(D2SPRITECACHE *ptCache)
{
	while (ptCache->dwNumUsed)
	{
		if (!SpriteCacheFree(ptCache, NULL, TRUE))
			break;
	}
	if (ptCache->ptBlocks)
	{
#line 2338
		D2FREEPOOL(ptCache->pMemPool, ptCache->ptBlocks);
		ptCache->ptBlocks = NULL;
	}
	if (ptCache->pcs)
	{
		DeleteCriticalSection(ptCache->pcs);
#line 2356
		D2FREE2(ptCache->pcs);
		ptCache->pcs = NULL;
	}
}

D2SPRITEBLOCK * __fastcall SpriteCacheAlloc(D2SPRITECACHE *ptCache, DWORD dwSize, D2GFXELEMENT *pOwner, BOOL fLoad)
{
	D2SPRITEBLOCK *ptBlock;
	int nOldest;

#line 2376
	D2ASSERT(dwSize < ptCache->dwMaxAllocated);
	nOldest = 0;
	if (fLoad)
	{
		if (ptCache->ptUsedHead)
			nOldest = (int)ptCache->ptUsedHead->dwUseTick;
		if (ptCache->ptLoadHead && nOldest >= (int)ptCache->ptLoadHead->dwUseTick)
			nOldest = (int)ptCache->ptLoadHead->dwUseTick;
	}
	ptBlock = SpriteCacheTakeFree(ptCache, dwSize, fLoad);
	while (!ptBlock)
	{
		if (fLoad && GetTickCount() - (DWORD)nOldest < 15000)
			return NULL;
		if (!SpriteCacheFree(ptCache, NULL, TRUE))
		{
			ErrorManagerLogTo("", "SpriteCacheBlockNew: SpriteCacheBlockFree failed");
			return NULL;
		}
		ptBlock = SpriteCacheTakeFree(ptCache, dwSize, fLoad);
	}
	if (fLoad)
		ptBlock->fSpriteFlags |= spriteFlagLoad;
	else
		ptBlock->fSpriteFlags &= ~spriteFlagLoad;
#line 2418
	ptBlock->lpData = D2ALLOCPOOL(ptCache->pMemPool, dwSize);
	ptBlock->dwSize = dwSize;
	ptBlock->ptOwner = pOwner;
	ptCache->dwNumAllocs++;
	ptCache->dwNumUses++;
	return ptBlock;
}

static __inline D2SPRITEBLOCK * __fastcall SpriteCacheTakeFree(D2SPRITECACHE *ptCache, DWORD dwSize, BOOL fLoad)
{
	D2SPRITEBLOCK *ptBlock = NULL;
	D2SPRITEBLOCK *ptHead;

	if (!ptCache->pcs)
		return NULL;
	EnterCriticalSection(ptCache->pcs);
	if (ptCache->dwNumUsed != SPRITECACHE_BLOCKS && dwSize + ptCache->dwAllocated <= ptCache->dwMaxAllocated)
	{
		ptHead = ptCache->ptFreeHead;
		if (!ptHead)
			ptBlock = NULL;
		else if (ptHead->fSpriteFlags & spriteFlagNoPurge)
			ptBlock = NULL;
		else
		{
			ptCache->ptFreeHead = ptHead->ptNext;
			if (ptCache->ptFreeHead)
				ptCache->ptFreeHead->ptPrev = NULL;
			else
				ptCache->ptFreeTail = NULL;
			ptHead->ptNext = NULL;
			ptHead->ptPrev = NULL;
			ptBlock = ptHead;
		}
		SpriteCacheLink(ptCache, ptBlock, fLoad);
#line 2461
		D2ASSERT(ptBlock);
		ptCache->dwNumUsed++;
		ptCache->dwAllocated += dwSize;
	}
	LeaveCriticalSection(ptCache->pcs);
	return ptBlock;
}

D2SPRITEBLOCK * __fastcall SpriteCacheFree(D2SPRITECACHE *ptCache, D2SPRITEBLOCK *ptBlock, BOOL fLoads)
{
	BOOL fLoad;

	if (!ptCache->dwNumUsed)
		return NULL;
	if (!ptBlock)
	{
		if (!ptCache->ptLoadHead)
			fLoad = FALSE;
		else if (!ptCache->ptUsedHead)
			fLoad = fLoads;
		else if (fLoads)
			fLoad = ptCache->ptLoadHead->dwUseTick < ptCache->ptUsedHead->dwUseTick;
		else
			fLoad = FALSE;
		ptBlock = SpriteCachePopHead(ptCache, fLoad);
		if (!ptBlock)
			return NULL;
		if (ptBlock->fSpriteFlags & spriteFlagNoPurge)
			return NULL;
	}
	else
	{
		if (ptBlock->fSpriteFlags & spriteFlagNoPurge)
			return NULL;
		SpriteCacheUnlink(ptCache, ptBlock);
	}
	if (ptBlock)
	{
		if (!ptCache->pcs)
			return NULL;
		EnterCriticalSection(ptCache->pcs);
		ptCache->dwAllocated -= ptBlock->dwSize;
		LeaveCriticalSection(ptCache->pcs);
		if (ptBlock->ptOwner)
		{
			ptCache->field_2c(ptBlock->ptOwner);
			ptBlock->ptOwner = NULL;
		}
		if (ptBlock->lpData)
		{
#line 2551
			D2FREEPOOL(ptCache->pMemPool, ptBlock->lpData);
			ptBlock->lpData = NULL;
		}
		if (!ptCache->ptFreeTail)
		{
			ptCache->ptFreeHead = ptBlock;
			ptCache->ptFreeTail = ptBlock;
		}
		else
		{
			ptCache->ptFreeTail->ptNext = ptBlock;
			ptBlock->ptPrev = ptCache->ptFreeTail;
			ptCache->ptFreeTail = ptBlock;
		}
		ptCache->dwNumUsed--;
	}
	return ptBlock;
}

void __fastcall SpriteCacheTouch(D2SPRITECACHE *ptCache, D2SPRITEBLOCK *ptBlock)
{
	if (!ptCache->dwNumUsed)
		return;
	ptCache->dwNumUses++;
	EnterCriticalSection(ptCache->pcs);
#line 2591
	D2ASSERT(ptBlock);
	SpriteCacheUnlink(ptCache, ptBlock);
	ptBlock->fSpriteFlags &= ~spriteFlagLoad;
	SpriteCacheLink(ptCache, ptBlock, FALSE);
	LeaveCriticalSection(ptCache->pcs);
}

void __fastcall SpriteCacheGrow(D2SPRITECACHE *ptCache, D2SPRITEBLOCK *ptBlock, DWORD dwMore, BOOL fLoads)
{
	D2SPRITEBLOCK *ptFreedBlock;
	DWORD dwAllocated;
	DWORD dwNewSize;

	if (!ptCache->pcs)
		return;
	EnterCriticalSection(ptCache->pcs);
	dwNewSize = ptBlock->dwSize + dwMore;
	ptCache->dwAllocated -= ptBlock->dwSize;
	ptBlock->dwSize = dwNewSize;
	ptBlock->fSpriteFlags |= spriteFlagNoPurge;
	ptCache->dwAllocated += dwNewSize;
	dwAllocated = ptCache->dwAllocated;
	LeaveCriticalSection(ptCache->pcs);
	while (dwAllocated > ptCache->dwMaxAllocated)
	{
		ptFreedBlock = SpriteCacheFree(ptCache, NULL, fLoads);
		if (!ptFreedBlock)
			break;
#line 2654
		D2ASSERT(ptFreedBlock != ptBlock);
		EnterCriticalSection(ptCache->pcs);
		dwAllocated = ptCache->dwAllocated;
		LeaveCriticalSection(ptCache->pcs);
	}
	EnterCriticalSection(ptCache->pcs);
	ptBlock->fSpriteFlags &= ~spriteFlagNoPurge;
	LeaveCriticalSection(ptCache->pcs);
}

static void __fastcall SpriteCacheLink(D2SPRITECACHE *ptCache, D2SPRITEBLOCK *ptBlock, BOOL fLoad)
{
	if (fLoad)
	{
		do
		{
			if (!ptCache->ptLoadTail)
			{
				ptCache->ptLoadHead = ptBlock;
				ptCache->ptLoadTail = ptBlock;
			}
			else
			{
				ptCache->ptLoadTail->ptNext = ptBlock;
				ptBlock->ptPrev = ptCache->ptLoadTail;
				ptCache->ptLoadTail = ptBlock;
			}
		}
		while (0);
	}
	else
	{
		if (!ptCache->ptUsedTail)
		{
			ptCache->ptUsedHead = ptBlock;
			ptCache->ptUsedTail = ptBlock;
		}
		else
		{
			ptCache->ptUsedTail->ptNext = ptBlock;
			ptBlock->ptPrev = ptCache->ptUsedTail;
			ptCache->ptUsedTail = ptBlock;
		}
	}
	ptBlock->dwUseTick = GetTickCount();
}

static D2SPRITEBLOCK * __fastcall SpriteCachePopHead(D2SPRITECACHE *ptCache, BOOL fLoad)
{
	D2SPRITEBLOCK *ptBlock;
	D2SPRITEBLOCK *ptHead;
	D2SPRITEBLOCK **pptNext;

	if (fLoad)
	{
		ptHead = ptCache->ptLoadHead;
		if (!ptHead)
			return NULL;
		if (ptHead->fSpriteFlags & spriteFlagNoPurge)
			return NULL;
		ptBlock = ptHead;
		pptNext = &ptBlock->ptNext;
		ptHead = *pptNext;
		ptCache->ptLoadHead = ptHead;
		if (ptHead)
			ptHead->ptPrev = NULL;
		else
			ptCache->ptLoadTail = NULL;
	}
	else
	{
		ptHead = ptCache->ptUsedHead;
		if (!ptHead)
			return NULL;
		if (ptHead->fSpriteFlags & spriteFlagNoPurge)
			return NULL;
		ptBlock = ptHead;
		pptNext = &ptBlock->ptNext;
		ptHead = *pptNext;
		ptCache->ptUsedHead = ptHead;
		if (ptHead)
			ptHead->ptPrev = NULL;
		else
			ptCache->ptUsedTail = NULL;
	}
	*pptNext = NULL;
	ptBlock->ptPrev = NULL;
	return ptBlock;
}

static void __fastcall SpriteCacheUnlink(D2SPRITECACHE *ptCache, D2SPRITEBLOCK *ptBlock)
{
#line 2841
	D2ASSERT(ptBlock);
	if (ptBlock->fSpriteFlags & spriteFlagLoad)
	{
		if (!ptCache->ptLoadHead)
			return;
		if (ptBlock == ptCache->ptLoadHead)
		{
			SpriteCachePopHead(ptCache, TRUE);
			return;
		}
		if (ptBlock == ptCache->ptLoadTail)
		{
			ptCache->ptLoadTail = ptCache->ptLoadTail->ptPrev;
			ptCache->ptLoadTail->ptNext = NULL;
			ptBlock->ptNext = NULL;
			ptBlock->ptPrev = NULL;
			return;
		}
		if (!ptBlock->ptPrev && !ptBlock->ptNext)
			return;
	}
	else
	{
		if (!ptCache->ptUsedHead)
			return;
		if (ptBlock == ptCache->ptUsedHead)
		{
			SpriteCachePopHead(ptCache, FALSE);
			return;
		}
		if (ptBlock == ptCache->ptUsedTail)
		{
			ptCache->ptUsedTail = ptCache->ptUsedTail->ptPrev;
			ptCache->ptUsedTail->ptNext = NULL;
			ptBlock->ptNext = NULL;
			ptBlock->ptPrev = NULL;
			return;
		}
		if (!ptBlock->ptPrev && !ptBlock->ptNext)
			return;
	}
	ptBlock->ptPrev->ptNext = ptBlock->ptNext;
	ptBlock->ptNext->ptPrev = ptBlock->ptPrev;
	ptBlock->ptNext = NULL;
	ptBlock->ptPrev = NULL;
}

int __fastcall D2CMPSpriteCacheCountLoading(void)
{
	D2SPRITEBLOCK *ptBlock;
	D2GFXNODE *ptGfxNode;
	ASYNCDATA *hAsyncData;
	int nLoading = 0;

	for (ptBlock = sgtGfxCache.ptLoadHead; ptBlock; ptBlock = ptBlock->ptNext)
	{
		ptGfxNode = (D2GFXNODE *)ptBlock->lpData;
		if (!ptGfxNode || (ptGfxNode->tGfxBlock.bFlags & GFXBLOCK_NOFILE))
			continue;
		hAsyncData = ptGfxNode->tGfxBlock.lpAsyncData;
#line 2938
		D2ASSERT(hAsyncData);
		if (!AsyncDataIsLoaded(hAsyncData))
			nLoading++;
	}
	return nLoading;
}

BOOL WINAPI D2CMPSpriteCacheIsLoading(DWORD dwValue0, DWORD dwMode, DWORD dwClass)
{
	D2SPRITEBLOCK *ptBlock;
	D2GFXNODE *ptGfxNode;
	ASYNCDATA *hAsyncData;

	for (ptBlock = sgtGfxCache.ptLoadHead; ptBlock; ptBlock = ptBlock->ptNext)
	{
		ptGfxNode = (D2GFXNODE *)ptBlock->lpData;
		if (!ptGfxNode || (ptGfxNode->tGfxBlock.bFlags & GFXBLOCK_NOFILE) || ptGfxNode->nClassId != dwClass || ptGfxNode->dwMode != dwMode || ptGfxNode->dwUnitType != dwValue0)
			continue;
		hAsyncData = ptGfxNode->tGfxBlock.lpAsyncData;
#line 2970
		D2ASSERT(hAsyncData);
		if (!AsyncDataIsLoaded(hAsyncData))
			return TRUE;
	}
	return FALSE;
}

void __fastcall SpriteCacheNothingSecond(void)
{
}

void __fastcall D2CMPSpriteCacheAbandonLoads(void)
{
	D2SPRITEBLOCK *ptBlock;
	D2GFXNODE *ptGfxNode;
	ASYNCDATA *hAsyncData;

	for (ptBlock = sgtGfxCache.ptLoadHead; ptBlock; ptBlock = ptBlock->ptNext)
	{
		ptGfxNode = (D2GFXNODE *)ptBlock->lpData;
		if (!ptGfxNode)
			continue;
		hAsyncData = ptGfxNode->tGfxBlock.lpAsyncData;
		if (hAsyncData && !AsyncDataIsLoaded(hAsyncData))
		{
			AsyncDataFree(hAsyncData);
			ptGfxNode->tGfxBlock.lpAsyncData = NULL;
		}
	}
}
