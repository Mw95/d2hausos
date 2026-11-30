#include "DiabloII.h"
#include <string.h>
#include <mbstring.h>

#define IDS_GAME			1
#define IDS_CAPTION			2
#define IDS_VERIFYDISC		3
#define IDS_NODRIVE			4
#define IDS_NODISC			5
#define IDS_INSERTDISC		6
#define IDS_LAUNCHER		7
#define IDS_FAILED			8
#define IDS_NOGAME			9

static __inline DWORD LaunchRun(HINSTANCE hInstance, LPSTR lpCmdLine, HANDLE hEvent, DWORD *pdwExitCode)
{
	LPSTR pszCmdLine;
	PROCESS_INFORMATION tProcess;
	HANDLE ahWait[2];
	char szText[LAUNCH_STRINGMAX];
	STARTUPINFOA tStartup;
	char szCmd[LAUNCH_STRINGMAX];
	char szChild[LAUNCH_STRINGMAX];
	char szCaption[LAUNCH_STRINGMAX];
	char szLauncher[LAUNCH_STRINGMAX];
	char szGame[LAUNCH_STRINGMAX];
	char *pszFound;
	DWORD dwResult;
	BOOL fDone;

	fDone = FALSE;
	while (!fDone)
	{
		memset(&tStartup, 0, sizeof(tStartup));
		memset(&tProcess, 0, sizeof(tProcess));
		LoadStringA(hInstance, IDS_GAME, szGame, LAUNCH_STRINGMAX);
		LoadStringA(hInstance, IDS_LAUNCHER, szLauncher, LAUNCH_STRINGMAX);
		pszCmdLine = GetCommandLineA();
		if (!_mbsstr((const unsigned char *)pszCmdLine, (const unsigned char *)"\""))
		{
			strcpy(szCmd, "\"");
			strcpy(szCmd, pszCmdLine);
			strcpy(szCmd, "\"");
		}
		else
			strcpy(szCmd, pszCmdLine);
		strcpy(szChild, gszCmdPrefix);
		pszFound = (char *)_mbsstr((const unsigned char *)szCmd,
			(const unsigned char *)szLauncher);
		_mbsnbcat((unsigned char *)szChild, (const unsigned char *)szCmd,
			(unsigned int)(pszFound - szCmd));
		strcat(szChild, szGame);
		strcat(szChild, "\" ");
		strcat(szChild, lpCmdLine);
		if (!CreateProcessA(NULL, szChild, NULL, NULL, TRUE, 0, NULL, NULL, &tStartup,
			&tProcess))
		{
			dwResult = GetLastError();
			LoadStringA(hInstance, IDS_CAPTION, szCaption, LAUNCH_STRINGMAX);
			LoadStringA(hInstance, IDS_NOGAME, szText, LAUNCH_STRINGMAX);
			if (MessageBoxA(NULL, szText, szCaption, MB_RETRYCANCEL) == IDCANCEL)
				fDone = TRUE;
			continue;
		}
		ahWait[0] = tProcess.hProcess;
		ahWait[1] = hEvent;
		dwResult = WaitForMultipleObjects(2, ahWait, FALSE, INFINITE);
		LoadStringA(hInstance, IDS_CAPTION, szCaption, LAUNCH_STRINGMAX);
		switch (dwResult)
		{
		case WAIT_OBJECT_0:
			GetExitCodeProcess(tProcess.hProcess, pdwExitCode);
			switch (*pdwExitCode)
			{
			case 1:
				LoadStringA(hInstance, IDS_NODRIVE, szText, LAUNCH_STRINGMAX);
				break;

			case 2:
				LoadStringA(hInstance, IDS_NODISC, szText, LAUNCH_STRINGMAX);
				break;

			case 5:
				LoadStringA(hInstance, IDS_INSERTDISC, szText, LAUNCH_STRINGMAX);
				break;

			case 0:
			case 3:
			case 4:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
				LoadStringA(hInstance, IDS_VERIFYDISC, szText, LAUNCH_STRINGMAX);
				break;

			default:
				LoadStringA(hInstance, IDS_FAILED, szText, LAUNCH_STRINGMAX);
				break;
			}
			if (MessageBoxA(NULL, szText, szCaption, MB_RETRYCANCEL) == IDCANCEL)
				fDone = TRUE;
			break;

		case WAIT_OBJECT_0 + 1:
			fDone = TRUE;
			break;
		}
	}
	return dwResult;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	DWORD dwExitCode;
	HANDLE hEvent;
	DWORD dwResult;
	BOOL fRunning;

	dwExitCode = 0;
	fRunning = FALSE;
	hEvent = CreateEventA(NULL, FALSE, FALSE, "DIABLO_II_OK");
	if (GetLastError() == ERROR_ALREADY_EXISTS)
		fRunning = TRUE;
	dwResult = 0;
	if (!fRunning)
		dwResult = LaunchRun(hInstance, lpCmdLine, hEvent, &dwExitCode);
	CloseHandle(hEvent);
	return (int)dwResult;
}
