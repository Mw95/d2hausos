#include "Game.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "GameImports.h"

#define D2_THIS_FILE	"C:\\Projects\\D2109r-pin\\Diablo2\\Source\\Game\\Main.cpp"
#define NUM_MODES		6
#define MODE_CLIENT		1

static DWORD sgdwServiceStopping = 1;

static const char *sgcpszModeNames[NUM_MODES] =
{
	"modstate0", "client", "server", "multiplayer", "launcher", "expand",
};

static char sgszServiceName[] = "DIABLO2SRV";
static char sgszServiceDisplay[] = "Diablo II Server";

static SERVICE_STATUS sgtServiceStatus =
{
	SERVICE_WIN32_OWN_PROCESS, SERVICE_RUNNING, SERVICE_ACCEPT_STOP | SERVICE_ACCEPT_SHUTDOWN, 0, 0, 0, 0,
};

static int sgnCmdShow = 0;
static SERVICE_STATUS_HANDLE sghServiceStatus = 0;
static DWORD sgdwUnused104 = 0;
static HINSTANCE sghInstance = 0;
static BOOL sgfService = 0;
static char sgszCmdLine[MAX_PATH] = {0};

void __fastcall GameSvcCmdLineSync(const char **ppszCmdLine)
{
	DWORD dwUseCmdLine;
	char szCmdLine[2048];

	dwUseCmdLine = 0;
	if (*ppszCmdLine && strlen(*ppszCmdLine))
	{
		sprintf(szCmdLine, "%s -skiptobnet", *ppszCmdLine);
		StormSRegSaveString("Diablo II", "CmdLine", 0, szCmdLine);
	}
	else
	{
		StormSRegLoadValue("Diablo II", "UseCmdLine", 0, &dwUseCmdLine);
		if (dwUseCmdLine)
		{
			StormSRegLoadString("Diablo II", "CmdLine", 0, sgszCmdLine, 1024);
			*ppszCmdLine = sgszCmdLine;
		}
		else
		{
			strcpy(szCmdLine, "-skiptobnet");
			StormSRegSaveString("Diablo II", "CmdLine", 0, szCmdLine);
		}
	}
	dwUseCmdLine = 0;
	StormSRegSaveValue("Diablo II", "UseCmdLine", 0, dwUseCmdLine);
	if (sgfService)
	{
		StormSRegLoadString("Diablo II", "SvcCmdLine", 0, sgszCmdLine, 1024);
		*ppszCmdLine = sgszCmdLine;
	}
}

int __fastcall GameMain(int nArgc, const char * const *ppszArgv)
{
	char *pszCopy, *pszToken;
	HANDLE hEvent;
	int nMode, i, nLength;
	INIT_PARAMS tOptions;
	char szVersion[MAX_PATH];

	const char *pszCmdLine;

	{
		pszCmdLine = "";
		if (nArgc > 1)
			pszCmdLine = ppszArgv[nArgc - 1];
		StormSStrPrintf(szVersion, sizeof(szVersion), "v%d.%02d", 1, 9);
		FogErrorManagerSetLogName("D2");
		FogErrorManagerInit("Diablo II", 0, szVersion, TRUE);
		hEvent = OpenEventA(EVENT_MODIFY_STATE, TRUE, "DIABLO_II_OK");
		if (hEvent)
			SetEvent(hEvent);
		GameSvcCmdLineSync(&pszCmdLine);
		{
			HKEY hBeta;

			if (RegOpenKeyA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Blizzard Entertainment\\Diablo II Beta", &hBeta) == ERROR_SUCCESS)
			{
				HKEY hRelease;
				DWORD dwIndex, dwNameLen, dwType, dwDataLen;
				LONG lResult;
				char szName[MAX_PATH];
				BYTE abData[1024];

				RegCreateKeyA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Blizzard Entertainment\\Diablo II", &hRelease);
				dwIndex = 0;
				do
				{
					dwNameLen = sizeof(szName);
					dwDataLen = sizeof(abData);
					lResult = RegEnumValueA(hBeta, dwIndex, szName, &dwNameLen, NULL, &dwType, abData, &dwDataLen);
					dwIndex++;
					if (lResult == ERROR_SUCCESS)
						lResult = RegSetValueExA(hRelease, szName, 0, dwType, abData, dwDataLen);
				} while (lResult == ERROR_SUCCESS);
				RegCloseKey(hRelease);
				RegCloseKey(hBeta);
				RegDeleteKeyA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Blizzard Entertainment\\Diablo II Beta");
			}
		}
		char szDir[MAX_PATH] = "";
		FogSafesockGetInstallPath(szDir, sizeof(szDir));
		if (sgfService)
			SetCurrentDirectoryA(szDir);
		nMode = 4;
		{
			const char *pszSource = pszCmdLine;
			nLength = strlen(pszSource);
#line 339
			pszCopy = (char *)FogErrorManagerAlloc(nLength + 1, D2_THIS_FILE, __LINE__, 0);
			StormSStrCopy(pszCopy, pszSource, nLength + 1);
		}
		for (pszToken = strtok(pszCopy, "-"); pszToken; pszToken = strtok(NULL, "-"))
		{
			for (i = 0; i < NUM_MODES; i++)
			{
				if (!strncmp(pszToken, sgcpszModeNames[i], strlen(sgcpszModeNames[i])) && i != MODE_CLIENT)
					nMode = i;
			}
		}
#line 377
		FogErrorManagerFree(pszCopy, D2_THIS_FILE, __LINE__, 0);
		GameOptionsParse(&tOptions, pszCmdLine);
		tOptions.pfnAlwaysTrue = GameAlwaysTrue;
	}
	if (!tOptions.b3dfx && !tOptions.bWindow && !tOptions.bOpenGL && !tOptions.bD3D)
	{
		HKEY hKey;
		DWORD dwType, dwSize;
		BOOL fOpened;

		dwSize = sizeof(DWORD);
		dwType = REG_DWORD;
		char szVideoKey[] = "SOFTWARE\\Blizzard Entertainment\\Diablo II\\VideoConfig";
		fOpened = RegOpenKeyExA(HKEY_CURRENT_USER, szVideoKey, 0, KEY_QUERY_VALUE, &hKey) == ERROR_SUCCESS;
		if (!fOpened)
			fOpened = RegOpenKeyExA(HKEY_LOCAL_MACHINE, szVideoKey, 0, KEY_QUERY_VALUE, &hKey) == ERROR_SUCCESS;
		if (fOpened)
		{
			DWORD dwRender;

			if (RegQueryValueExA(hKey, "Render", NULL, &dwType, (BYTE *)&dwRender, &dwSize) == ERROR_SUCCESS)
			{
				switch (dwRender)
				{
				case 1:
					tOptions.bD3D = 1;
					break;

				case 2:
					tOptions.bOpenGL = 1;
					break;

				case 3:
					tOptions.b3dfx = 1;
					break;

				case 4:
					tOptions.bWindow = 1;
					break;
				}
			}
			RegCloseKey(hKey);
		}
	}
	return GameRunLoop(sghInstance, &tOptions, nMode);
}

BOOL __cdecl GameAlwaysTrue(void)
{
	return TRUE;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	SC_HANDLE hManager, hService;
	SERVICE_TABLE_ENTRYA atTable[2];
	const char *apszArgv[2];
	char szPath[MAX_PATH];

	sghInstance = hInstance;
	sgnCmdShow = nCmdShow;
	if (!(GetVersion() & 0x80000000))
	{
		hManager = OpenSCManagerA(NULL, NULL, SC_MANAGER_ALL_ACCESS);
		if (hManager)
		{
			hService = OpenServiceA(hManager, sgszServiceName, SERVICE_ALL_ACCESS);
			if (hService)
				CloseServiceHandle(hService);
			CloseServiceHandle(hManager);
			if (hService)
			{
				atTable[0].lpServiceName = sgszServiceName;
				atTable[0].lpServiceProc = GameServiceMain;
				atTable[1].lpServiceName = NULL;
				atTable[1].lpServiceProc = NULL;
				if (StartServiceCtrlDispatcherA(atTable))
					return 0;
			}
		}
	}
	apszArgv[0] = "d2server";
	apszArgv[1] = lpCmdLine;
	if (strstr(lpCmdLine, "-install"))
	{
		if (!(GetVersion() & 0x80000000))
		{
			hManager = OpenSCManagerA(NULL, NULL, SC_MANAGER_ALL_ACCESS);
			if (hManager)
			{
				hService = OpenServiceA(hManager, sgszServiceName, SERVICE_ALL_ACCESS);
				if (!hService)
				{
					StormSRegSaveString("Diablo II", "SvcCmdLine", SREG_FLAG_MACHINE, "-service");
					szPath[0] = '\0';
					GetModuleFileNameA(GetModuleHandleA(NULL), szPath, MAX_PATH);
					hService = CreateServiceA(hManager, sgszServiceName, sgszServiceDisplay, SERVICE_ALL_ACCESS, SERVICE_WIN32_OWN_PROCESS | SERVICE_INTERACTIVE_PROCESS, SERVICE_AUTO_START, SERVICE_ERROR_NORMAL, szPath, NULL, NULL, NULL, NULL, NULL);
				}
				if (hService)
					CloseServiceHandle(hService);
				CloseServiceHandle(hManager);
				return 0;
			}
		}
		MessageBoxA(NULL, "Unable to install or run service.  Verify that you have administrator access " "and that the program is located on a local drive.", sgszServiceDisplay, MB_ICONWARNING | MB_SETFOREGROUND);
		return 1;
	}
	GameMain(2, apszArgv);
	return 0;
}

void WINAPI GameServiceMain(DWORD dwArgc, LPSTR *ppszArgv)
{
	sgfService = TRUE;
	sghServiceStatus = RegisterServiceCtrlHandlerA(sgszServiceName, GameServiceCtrlHandler);
	SetServiceStatus(sghServiceStatus, &sgtServiceStatus);
	GameMain(dwArgc, ppszArgv);
	sgtServiceStatus.dwCurrentState = SERVICE_STOPPED;
	SetServiceStatus(sghServiceStatus, &sgtServiceStatus);
	sgfService = FALSE;
}

void WINAPI GameServiceCtrlHandler(DWORD dwControl)
{
	switch (dwControl)
	{
	case SERVICE_CONTROL_STOP:
	case SERVICE_CONTROL_SHUTDOWN:
		sgtServiceStatus.dwCurrentState = SERVICE_STOP_PENDING;
		SetServiceStatus(sghServiceStatus, &sgtServiceStatus);
		sgdwServiceStopping = 1;
		break;

	case SERVICE_CONTROL_INTERROGATE:
		SetServiceStatus(sghServiceStatus, &sgtServiceStatus);
		break;
	}
}
