#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Core\\MemoryPartitions.cpp"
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

void __fastcall MemInitCaches(DWORD dwArg, BOOL fArg)
{
	ERRORMANAGERSYSINFO *pSysInfo;
	DWORD dwPhysical;
	DWORD dwFree;
	DWORD dwSound;

	pSysInfo = (ERRORMANAGERSYSINFO *)FogErrorManagerGetSysInfo();
#line 52
	D2ASSERT(pSysInfo != NULL);
	dwPhysical = pSysInfo->dwTotalPhysMemory;
	if (dwPhysical < 23580672)
	{
		FogErrorManagerLog("This machine doesn't have enough physical memory (> %.2f MB) for minimal performance!", dwPhysical * (1.0f / 1048576.0f));
		exit(-1);
	}
	dwFree = dwPhysical - 11534336;
	dwSound = dwFree * 10 / 100;
	dwSound = MemClamp((int)dwSound, 3145728, 5242880);
	SoundHdrSetWaveBudget(dwSound);
	if (fArg)
		D2CMPTileCacheInit(dwArg, 6291456);
	D2CMPSpriteCacheInitAll(dwArg, 25165824, 512000, dwFree);
	GfxInit(2097152);
}

DWORD __fastcall MemShutdownCaches(DWORD dwArg)
{
	D2CMPTileCacheShutdown(dwArg);
	D2CMPSpriteCacheShutdown(dwArg);
	return GfxShutdown();
}
