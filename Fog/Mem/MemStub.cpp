#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\Fog\\Src\\Mem\\MemStub.cpp"
#include "FogLocal.h"
#include "Mem/mem.h"

void __cdecl ErrorManagerReport(int nLevel, const char *pszFile, int nLine, const char *pszFormat, ...);
#define FogErrorManagerReport ErrorManagerReport

unsigned long gdwMemStubUnused1 = 0;
unsigned long gdwTraceUnfreedMemory = 0;
unsigned long gdwMemStubUnused2 = 0;

static BOOL sgfPoolsEnabled = TRUE;

void __fastcall ErrorManagerSetPoolsEnabled(BOOL fEnabled)
{
	sgfPoolsEnabled = fEnabled;
}

void *__fastcall ErrorManagerAlloc(int nSize, const char *pszFile, int nLine, int nUnused)
{
	void *pMemory;

	pMemory = MemPoolAlloc(NULL, nSize, pszFile, nLine);
	if (!pMemory)
		FogErrorManagerReport(2, pszFile, nLine, "");
	return pMemory;
}

BOOL __fastcall ErrorManagerFree(void *pMemory, const char *pszFile, int nLine, int nUnused)
{
	MemPoolFree(NULL, &pMemory, pszFile, nLine);
	return TRUE;
}

void *__fastcall ErrorManagerRealloc(void *pMemory, int nSize, const char *pszFile, int nLine, int nUnused)
{
	void *pNew;

	pNew = MemPoolRealloc(NULL, pMemory, nSize, pszFile, nLine);
	if (!pNew)
		FogErrorManagerReport(2, pszFile, nLine, "");
	return pNew;
}

void *__fastcall ErrorManagerPoolAlloc(D2POOLSYSTEM *pPool, int nSize, const char *pszFile, int nLine, int nUnused)
{
	void *pMemory;

	pMemory = MemPoolAlloc(sgfPoolsEnabled ? pPool : NULL, nSize, pszFile, nLine);
	if (!pMemory)
		FogErrorManagerReport(2, pszFile, nLine, "");
	return pMemory;
}

BOOL __fastcall ErrorManagerPoolFree(D2POOLSYSTEM *pPool, void *pMemory, const char *pszFile, int nLine, int nUnused)
{
	MemPoolFree(sgfPoolsEnabled ? pPool : NULL, &pMemory, pszFile, nLine);
	return TRUE;
}

void *__fastcall ErrorManagerPoolRealloc(D2POOLSYSTEM *pPool, void *pMemory, int nSize, const char *pszFile, int nLine, int nUnused)
{
	void *pNew;

	pNew = MemPoolRealloc(sgfPoolsEnabled ? pPool : NULL, pMemory, nSize, pszFile, nLine);
	if (!pNew)
		FogErrorManagerReport(2, pszFile, nLine, "");
	return pNew;
}
