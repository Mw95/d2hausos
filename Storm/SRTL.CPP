#include "Storm.h"

static CRITICAL_SECTION sgAtExitCrit;
static DWORD sgdwAtExitMax = 0;
static PFNSTORMINIT *sgapfnAtExit = NULL;
static DWORD sgdwAtExitCount = 0;

#pragma data_seg(".CRT$XIA")
PFNSTORMINIT sgapfnStormInit2[] = { NULL };
#pragma data_seg(".CRT$XIZ")
PFNSTORMINIT sgapfnStormInit2End[] = { NULL };
#pragma data_seg(".CRT$XCA")
PFNSTORMINIT sgapfnStormInit[] = { NULL };
#pragma data_seg(".CRT$XCZ")
PFNSTORMINIT sgapfnStormInitEnd[] = { NULL };
#pragma data_seg()

inline void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		SMemFree(pMemory, "delete", -1, 0);
}

BOOL __stdcall StormDllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved);
static void __fastcall StormShutDown(void);
static void __fastcall StormStartUp(void);
static void __fastcall StormInitTerm(PFNSTORMINIT const *ppfnFirst, PFNSTORMINIT const *ppfnEnd);

BOOL __stdcall StormDllEntry(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	BOOL fResult;

	if (dwReason == DLL_PROCESS_ATTACH)
		StormStartUp();
	fResult = StormDllMain(hInstance, dwReason, lpReserved);
	if (dwReason == DLL_PROCESS_DETACH || (dwReason == DLL_PROCESS_ATTACH && !fResult))
		StormShutDown();
	return fResult;
}

static void __fastcall StormShutDown(void)
{
	while (sgdwAtExitCount)
	{
		sgdwAtExitCount--;
		sgapfnAtExit[sgdwAtExitCount]();
	}
	VirtualFree(sgapfnAtExit, 0, MEM_RELEASE);
	sgdwAtExitMax = 0;
	sgapfnAtExit = NULL;
	SMemDestroy();
	SErrDestroy();
	SLogDestroy();
	DeleteCriticalSection(&sgAtExitCrit);
}

static void __fastcall StormStartUp(void)
{
	InitializeCriticalSection(&sgAtExitCrit);
	SLogInitialize();
	SMemInitialize();
	StormInitTerm(sgapfnStormInit2, sgapfnStormInit2End);
	StormInitTerm(sgapfnStormInit, sgapfnStormInitEnd);
}

static void __fastcall StormInitTerm(PFNSTORMINIT const *ppfnFirst, PFNSTORMINIT const *ppfnEnd)
{
	for (; ppfnFirst < ppfnEnd; ppfnFirst++)
		if (*ppfnFirst)
			(*ppfnFirst)();
}

int __cdecl atexit(PFNSTORMINIT pfnExit)
{
	DWORD dwMax;
	PFNSTORMINIT *ppfnNew;

	EnterCriticalSection(&sgAtExitCrit);
	if (sgdwAtExitCount >= sgdwAtExitMax)
	{
		dwMax = sgdwAtExitMax + 1024;
		ppfnNew = (PFNSTORMINIT *)VirtualAlloc(NULL, dwMax * sizeof(PFNSTORMINIT), MEM_COMMIT,
			PAGE_READWRITE);
		if (!ppfnNew)
		{
			LeaveCriticalSection(&sgAtExitCrit);
			return 1;
		}
		if (sgapfnAtExit)
		{
			SMemCopy(ppfnNew, sgapfnAtExit, sgdwAtExitMax * sizeof(PFNSTORMINIT));
			VirtualFree(sgapfnAtExit, 0, MEM_RELEASE);
		}
		sgdwAtExitMax = dwMax;
		sgapfnAtExit = ppfnNew;
	}
	sgapfnAtExit[sgdwAtExitCount] = pfnExit;
	sgdwAtExitCount++;
	LeaveCriticalSection(&sgAtExitCrit);
	return 0;
}

class type_info
{
public:
	virtual ~type_info();
private:
	void	*_m_data;
	char	_m_d_name[1];
	type_info(const type_info &rhs);
	type_info &operator=(const type_info &rhs);
};

type_info::type_info(const type_info &rhs)
{
}

type_info::~type_info()
{
}

type_info &type_info::operator=(const type_info &rhs)
{
	return *this;
}
