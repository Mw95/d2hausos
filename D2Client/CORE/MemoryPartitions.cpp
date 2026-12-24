#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Core\\MemoryPartitions.cpp"
#include "D2Client.h"
#include "ErrorManager.h"
#include "D2Macros.h"

static int MemClamp(int nValue, int nMin, int nMax)
{
	int nResult;

	if (nValue > nMin)
		nResult = nValue;
	else
		nResult = nMin;
	if (nResult >= nMax)
		nResult = nMax;
	return nResult;
}

void __fastcall MemInitCaches(D2POOLSYSTEM *ptMemPool, BOOL fTiles)
{
	ERRORMANAGERSYSINFO *pSysInfo;
	DWORD dwPhysical;
	DWORD dwFree;
	DWORD dwSound;
	DWORD dwTile;
	DWORD dwSprite;

	pSysInfo = (ERRORMANAGERSYSINFO *)ErrorManagerGetSysInfo();
#line 48
	D2ASSERT(pSysInfo != NULL);
	dwPhysical = pSysInfo->dwTotalPhysMemory;
	if (dwPhysical < 23580672)
	{
		ErrorManagerLog("This machine doesn't have enough physical memory (> %.2f MB) for minimal performance!", dwPhysical * (1.0f / 1048576.0f));
		exit(-1);
	}
	dwFree = dwPhysical - 11534336;
	dwSound = dwFree * 10 / 100;
	dwSound = MemClamp(dwSound, 3145728, 5242880);
	SoundHdrSetWaveBudget(dwSound);
	dwTile = 6291456;
	dwSprite = dwFree - dwSound;
	if (fTiles)
	{
		dwSprite -= dwTile;
		D2CMPTileCacheInit(ptMemPool, dwTile);
	}
	dwSprite = (dwSprite - 2097152) / 3;
	dwSprite = MemClamp(dwSprite, 25165824, 67108864);
	ErrorManagerLog("Sound Cache Size: %dMB", dwSound >> 20);
	ErrorManagerLog("Tile Cache Size: %dMB", dwTile >> 20);
	ErrorManagerLog("Sprite Cache Size: %dMB", dwSprite >> 20);
	D2CMPSpriteCacheInit(ptMemPool, dwSprite, 512000, dwFree);
	GfxInit(2097152);
}

void __fastcall MemShutdownCaches(DWORD ptMemPool)
{
	D2CMPTileCacheShutdown(ptMemPool);
	D2CMPSpriteCacheShutdown(ptMemPool);
	GfxShutdown();
}
