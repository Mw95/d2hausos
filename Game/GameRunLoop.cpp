#include "Game.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "GameImports.h"

#define NUM_MODES		6
#define MODE_SERVER		2

static const char *sgcpszModeDlls[NUM_MODES] =
{
	"none.dll", "D2Client.dll", "D2Server.dll", "D2Multi.dll", "D2Launch.dll", "D2EClient.dll",
};

static int sgnMode = 0;
static _STDINT *sgpModeInterface = 0;
static BOOL sgfKeyhook = 0;
static HMODULE sghKeyhook = 0;

int __fastcall GameRunLoop(HINSTANCE hInstance, INIT_PARAMS *pOptions, int nMode)
{
	BOOL fSound, fWindow, fWindowed;
	int nRender;
	HMODULE hModule;
	PFNKEYHOOK pfnHook;
	PFNKEYUNHOOK pfnUnhook;
	PFNQUERYINTERFACE pfnQuery;
	const char *pszDll;
	char szMessage[100];

	fWindow = FALSE;
	fSound = FALSE;
	sgnMode = nMode;
	FogSafesockSetFileOptions(pOptions->bDirect, 0);
	FogAsyncDataInit(1);
	FogD2QSSocketNop();
	FogOrdinal10218();
	if (sgnMode != MODE_SERVER)
	{
		if (!D2WinArchiveOpenInstalled() || !D2WinArchiveOpenPlayDisc(D2WinArchiveAskPlayDiscRaw, D2WinArchiveAskExpansionDiscRaw, FALSE, pOptions))
		{
			D2WinArchiveCloseAll();
			return 0;
		}
		pOptions->fExpansion = FogIsExpansion();
	}
	if (pOptions->b3dfx)
		nRender = 4;
	else if (pOptions->bWindow)
		nRender = 1;
	else
		nRender = pOptions->bD3D ? 6 : 3;
	fWindowed = pOptions->bWindow != 0;
	if (sgnMode != MODE_SERVER)
	{
		if (!D2WinCreateWindow(hInstance, nRender, fWindowed, pOptions->bNoCompress == 0))
			return 0;
		if (pOptions->bPerspective && nRender >= 4)
			D2GfxSetPerspective(1);
		if (!D2WinInitGraphics(fWindowed, 0))
		{
			D2GfxRelease();
			return 0;
		}
		if (sgfKeyhook)
			sghKeyhook = LoadLibraryA("Keyhook.dll");
		if (sghKeyhook)
		{
			pfnHook = (PFNKEYHOOK)GetProcAddress(sghKeyhook, "InstallKeyboardHook");
			if (pfnHook)
				pfnHook((DWORD)D2gfxWindowGetHandle());
		}
		fWindow = TRUE;
	}
	if (pOptions->bQuality)
		D2GfxToggleFlatLighting();
	if (pOptions->dwGamma)
		D2GfxSetGamma(pOptions->dwGamma);
	if (pOptions->bVSync)
		D2GfxEnableVSync();
	if (!pOptions->fExpansion)
		StormSRegSaveValue("Diablo II", "Resolution", 0, 0);
	if (!pOptions->bNoSound && sgnMode != MODE_SERVER)
	{
		D2SoundInit(pOptions->fExpansion);
		fSound = TRUE;
	}
	while (sgnMode)
	{
		if (sgnMode == MODE_SERVER)
		{
			if (fSound)
			{
				D2SoundShutdown();
				fSound = FALSE;
			}
			if (fWindow)
			{
				D2WinCloseGraphics();
				D2GfxRelease();
				fWindow = FALSE;
			}
		}
		if (sgnMode < 0 || sgnMode > NUM_MODES - 1)
			nMode = 0;
		else
		{
			pszDll = sgcpszModeDlls[sgnMode];
			hModule = LoadLibraryA(pszDll);
			if (!hModule)
			{
				sprintf(szMessage, "Cannot load %s: Error %d", pszDll, (int)GetLastError());
				MessageBoxA(NULL, szMessage, "Diablo 2", MB_ICONERROR);
				nMode = 0;
			}
			else
			{
				pfnQuery = (PFNQUERYINTERFACE)GetProcAddress(hModule, "QueryInterface");
				if (!pfnQuery)
				{
					GetLastError();
					nMode = 0;
				}
				else
				{
					sgpModeInterface = pfnQuery();
					nMode = sgpModeInterface->pfnRun(pOptions);
				}
			}
		}
		sgnMode = nMode;
	}
	if (fSound)
		D2SoundShutdown();
	if (fWindow)
	{
		D2WinCloseGraphics();
		D2GfxRelease();
	}
	D2WinArchiveCloseAll();
	if (sghKeyhook)
	{
		pfnUnhook = (PFNKEYUNHOOK)GetProcAddress(sghKeyhook, "UninstallKeyboardHook");
		if (pfnUnhook)
			pfnUnhook();
		FreeLibrary(sghKeyhook);
	}
	FogAsyncDataShutdown();
	D2MCPClientD2MCPClose();
	if (pOptions->dwComInt)
		((PFNCOMINT *)pOptions->dwComInt)[4]();
	FogMemPoolSystemDestroy(0);
	return 0;
}
