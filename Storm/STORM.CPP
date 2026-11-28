#include "Storm.h"

DWORD sgdwStormMemoryLeaks;
DWORD sgdwStormOption1;
DWORD sgdwStormOption2;
DWORD sgdwStormOption4;
DWORD sgdwStormOptionSpare;
DWORD sgdwStormOptionLog;

static HINSTANCE sghStormInstance = NULL;

static LPTOP_LEVEL_EXCEPTION_FILTER sgpfnStormPrevFilter = NULL;

static LONG __stdcall StormExceptionFilter(EXCEPTION_POINTERS *ptException);
static void __fastcall StormInitModules(void);

BOOL __stdcall StormDllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	if (dwReason == DLL_PROCESS_ATTACH)
	{
		sghStormInstance = hInstance;
		sgpfnStormPrevFilter = SetUnhandledExceptionFilter(StormExceptionFilter);
		StormInitModules();
		if (!lpReserved)
			SFileInitCryptTable();
		return TRUE;
	}
	if (dwReason == DLL_PROCESS_DETACH)
	{
		SetUnhandledExceptionFilter(sgpfnStormPrevFilter);
		StormDestroy();
	}
	return TRUE;
}

static LONG __stdcall StormExceptionFilter(EXCEPTION_POINTERS *ptException)
{
	SErrSetFatalGuard(TRUE);
	SLogFlushAll();
	if (sgpfnStormPrevFilter)
		sgpfnStormPrevFilter(ptException);
	return EXCEPTION_CONTINUE_SEARCH;
}

static void __fastcall StormInitModules(void)
{
	SBltInit();
	SStrInit();
}

BOOL __cdecl StormDestroy(void)
{
	SDlgDestroy();
	SGdiDestroy();
	SVidDestroy();
	SDrawDestroy();
	SRgnTableDestroy();
	SMsgDestroyWindows();
	SNetDestroy();
	SEvtDestroy();
	SBltDestroy();
	SCodeDestroy();
	SCmdDestroy();
	SFileDestroy();
	SStrDestroy();
	STransDestroy();
	return TRUE;
}

HINSTANCE __fastcall StormGetInstance(void)
{
	return sghStormInstance;
}
