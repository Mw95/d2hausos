/* The statement logic of the two hook setters and the two functions that call the hooks follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\D2Com.cpp"
#include "D2Common.h"
#include "Macros.h"
#include "Storm.h"

typedef void (__stdcall *PFNSLOTHOOK)(void *pOwner, BYTE *pbResult, int nValue);
typedef DWORD (__fastcall *PFNQUERYHOOK)(void);

static PFNQUERYHOOK sgpfnQueryHook = NULL;
static PFNSLOTHOOK sgpfnSlotHook = NULL;

extern const char *const gcpszModuleFile = "D2Com.dll";

extern "C" BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	if (dwReason == DLL_PROCESS_DETACH)
		LoggingCloseNamed();
	return TRUE;
}

/* The module's operators, behind DllMain as in the main files of Fog (1.10 keeps operator delete at 6ff51010, behind DllMain) and D2Game (6fc31020). Nothing uses them here, so the linker drops both.
   Witnesses for the place: (1) the import order of 1.10 and of both betas needs SMemFree and SMemAlloc as the first two Storm names, in front of DataTbls.cpp's SStrCmpI
   (135 of 135 slots in all three; any other place loses 2 - 4); (2) the first row of the betas' COMDAT array is not a small row: with the two operators at the head of
   Collisn.cpp, where 1.03 has them, no random set of 150,000 gets 17 of the betas' 22 fold groups right, without them there up to 22. So they stand behind Collisn.cpp's
   first function and in front of DataTbls.cpp. FIT: which file of these (Collisn, Composit, D2Com, AnimTbls, Arena, BeltTbls) is not decided; every place gives the same sort */
void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		SMemFree(pMemory, "delete", -1, 0);
}

void * __cdecl operator new(unsigned int nSize)
{
	return SMemAlloc(nSize, "new", -1, 0);
}

void __stdcall D2ComSetSlotHook(void *pfnHook)
{
}

/* STAND-IN: dead function (1.14d has it without a caller): 00611620 */
void __fastcall D2ComCallSlotHook(void *pOwner, BYTE *pbResult, int nValue)
{
	*pbResult = 0;
	if (sgpfnSlotHook)
		sgpfnSlotHook(pOwner, pbResult, nValue);
}

void __stdcall D2ComSetQueryHook(DWORD dwUnused)
{
}

/* STAND-IN: dead function (1.14d has it without a caller): 00611650 */
DWORD __fastcall D2ComCallQueryHook(void)
{
	if (sgpfnQueryHook)
		return sgpfnQueryHook();
	return 0;
}
