#include "D2Client.h"
#include <stdarg.h>
#include <stddef.h>

#include "HellFault.h"

#define sgtHellSourceLock sgtHellSourceLock_m37y
static CRITICAL_SECTION sgtHellSourceLock;
static TSExplicitList<TMESSAGESOURCE, 0> sgtHellSources;
static BOOL sgfHellSourcesInit = 0;
static PFNHELLFATAL sgpfnHellAssertHook = { 0 };
BOOL sgfBreakpointRaised = 0;

extern const char *const gpszHellCaption;
static const char *const sgpszHellAssertFormat = "An assertion has failed.\n\nFile:\t\t%s\nLine:\t\t%d\n"
	"Expression:\t%s\n\nAbort to exit, Retry to break, Ignore to continue";
static const char *const sgpszHellDefaultMessage = "D2Hell Fault.cpp error.";

void __cdecl FaultInitSourceLock(void);
void __cdecl FaultFreeSourcesAndLock(void);
void __fastcall FaultGetMessage(DWORD dwError, char *pszBuffer, int nSize);

PFNHELLFATAL __fastcall FaultSetAssertHook(PFNHELLFATAL pfnHook)
{
	PFNHELLFATAL pfnPrev;

	pfnPrev = sgpfnHellAssertHook;
	sgpfnHellAssertHook = pfnHook;
	return pfnPrev;
}

void __fastcall FaultAddMessageSource(PFNLNGLOAD pfnLoad)
{
	if (!sgfHellSourcesInit)
		FaultInitSourceLock();
	EnterCriticalSection(&sgtHellSourceLock);
	sgtHellSources.NewNode(LINK_AFTER, 0, 0)->pfnMessageSource = pfnLoad;
	LeaveCriticalSection(&sgtHellSourceLock);
}

void __cdecl FaultInitSourceLock(void)
{
	if (sgfHellSourcesInit)
		return;
	InitializeCriticalSection(&sgtHellSourceLock);
	atexit(FaultFreeSourcesAndLock);
	sgfHellSourcesInit = TRUE;
}

void __cdecl FaultFreeSourcesAndLock(void)
{
	EnterCriticalSection(&sgtHellSourceLock);
	sgtHellSources.DeleteAll();
	LeaveCriticalSection(&sgtHellSourceLock);
	DeleteCriticalSection(&sgtHellSourceLock);
	sgfHellSourcesInit = FALSE;
}

void __fastcall FaultGetMessage(DWORD dwError, char *pszBuffer, int nSize)
{
	TMESSAGESOURCE *ptSource;

	if (sgfHellSourcesInit)
	{
		EnterCriticalSection(&sgtHellSourceLock);
		for (ptSource = sgtHellSources.Head(); (INT_PTR)ptSource > 0; ptSource = sgtHellSources.Link(ptSource)->m_next)
		{
			if (ptSource->pfnMessageSource(dwError, pszBuffer, nSize))
			{
				LeaveCriticalSection(&sgtHellSourceLock);
				return;
			}
		}
		LeaveCriticalSection(&sgtHellSourceLock);
	}
	lstrcpynA(pszBuffer, sgpszHellDefaultMessage, nSize);
}

BOOL __cdecl FaultTerminate(void)
{
	return TerminateProcess(GetCurrentProcess(), (UINT)-1);
}

BOOL __cdecl FaultErrorRetryBox(DWORD dwError, ...)
{
	char szFormat[512];
	char szText[512];
	va_list pArgs;

	FaultGetMessage(dwError, szFormat, sizeof szFormat);
	va_start(pArgs, dwError);
	wvsprintfA(szText, szFormat, pArgs);
	va_end(pArgs);
	if (MessageBoxA(NULL, szText, gpszHellCaption, MB_RETRYCANCEL | MB_ICONHAND | MB_DEFBUTTON3 | MB_TASKMODAL) == IDRETRY)
		return TRUE;
	TerminateProcess(GetCurrentProcess(), (UINT)-1);
	return FALSE;
}

BOOL __fastcall FaultAbortRetryBox(const char *pszText)
{
	int nResult;

	nResult = MessageBoxA(NULL, pszText, gpszHellCaption, MB_ABORTRETRYIGNORE | MB_ICONHAND | MB_DEFBUTTON3 | MB_TASKMODAL);
	if (nResult == IDABORT)
	{
		TerminateProcess(GetCurrentProcess(), (UINT)-1);
		return TRUE;
	}
	return nResult == IDRETRY;
}

BOOL __cdecl FaultErrorAbortRetryBox(DWORD dwError, ...)
{
	char szFormat[512];
	char szText[512];
	va_list pArgs;

	FaultGetMessage(dwError, szFormat, sizeof szFormat);
	va_start(pArgs, dwError);
	wvsprintfA(szText, szFormat, pArgs);
	va_end(pArgs);
	return FaultAbortRetryBox(szText);
}

BOOL __fastcall FaultOkCancelBox(const char *pszMessage)
{
	return MessageBoxA(NULL, pszMessage, gpszHellCaption, MB_OKCANCEL | MB_ICONHAND | MB_TASKMODAL)
		== IDCANCEL;
}

BOOL __cdecl FaultErrorBox(DWORD dwError, ...)
{
	char szFormat[512];
	char szText[512];
	va_list pArgs;

	FaultGetMessage(dwError, szFormat, sizeof szFormat);
	va_start(pArgs, dwError);
	wvsprintfA(szText, szFormat, pArgs);
	va_end(pArgs);
	return MessageBoxA(NULL, szText, gpszHellCaption, MB_OKCANCEL | MB_ICONHAND | MB_TASKMODAL) == IDCANCEL;
}

BOOL __fastcall FaultAssertBox(const char *pszFile, int nLine, const char *pszExpression)
{
	char szText[512];
	int nResult;

	if (sgpfnHellAssertHook)
		sgpfnHellAssertHook((DWORD)pszFile, (DWORD)nLine, (DWORD)pszExpression);
	wsprintfA(szText, sgpszHellAssertFormat, pszFile, nLine, pszExpression);
	nResult = MessageBoxA(NULL, szText, gpszHellCaption, MB_ABORTRETRYIGNORE | MB_ICONHAND | MB_DEFBUTTON3 | MB_TASKMODAL | MB_SETFOREGROUND | MB_TOPMOST);
	if (nResult == IDABORT)
	{
		TerminateProcess(GetCurrentProcess(), (UINT)-1);
		return TRUE;
	}
	return nResult == IDRETRY;
}
