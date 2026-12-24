/* The statement logic of GameModeRun follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "Game.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "D2gfx.h"
#include "D2MCPClient.h"
#include "D2sound.h"
#include "D2Win.h"
#include "Fog.h"
#include "Storm.h"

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

int __fastcall GameModeLoadAndRun(const char *pszDll, INIT_PARAMS *pOptions)
{
	HMODULE hModule;
	PFNQUERYINTERFACE pfnQuery;
	char szMessage[100];

	hModule = LoadLibraryA(pszDll);
	if (!hModule)
	{
		sprintf(szMessage, "Cannot load %s: Error %d", pszDll, (int)GetLastError());
		MessageBoxA(NULL, szMessage, "Diablo 2", MB_ICONERROR);
		return 0;
	}
	pfnQuery = (PFNQUERYINTERFACE)GetProcAddress(hModule, "QueryInterface");
	if (!pfnQuery)
	{
		GetLastError();
		return 0;
	}
	sgpModeInterface = pfnQuery();
	return sgpModeInterface->pfnRun(pOptions);
}

int __fastcall GameModeRun(INIT_PARAMS *pOptions)
{
	if (sgnMode < 0 || sgnMode > NUM_MODES - 1)
		return 0;
	return GameModeLoadAndRun(sgcpszModeDlls[sgnMode], pOptions);
}

int __fastcall GameRunLoop(HINSTANCE hInstance, INIT_PARAMS *pOptions, int nMode)
{
	BOOL fSound, fWindow, fWindowed;
	int nRender;
	PFNKEYHOOK pfnHook;
	PFNKEYUNHOOK pfnUnhook;

	fWindow = FALSE;
	fSound = FALSE;
	sgnMode = nMode;
	SafesockSetFileOptions(pOptions->bDirect, 0);
	AsyncDataInit(TRUE, 0);
	D2QSSocketNop();
	FogHuffmanReset();
	if (sgnMode != MODE_SERVER)
	{
		if (!D2WinArchiveOpenInstalled() || !D2WinArchiveOpenPlayDisc(D2WinArchiveAskPlayDisc, D2WinArchiveAskExpansionDisc, FALSE, pOptions))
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
				pfnHook(D2GfxWindowGetHandle());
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
		SRegSaveValue("Diablo II", "Resolution", 0, 0);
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
		sgnMode = GameModeRun(pOptions);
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
	AsyncDataShutdown();
	D2MCPClose();
	if (pOptions->dwComInt)
		((PFNCOMINT *)pOptions->dwComInt)[4]();
	MemPoolSystemDestroy(0);
	return 0;
}
