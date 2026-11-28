#include "Storm.h"
#include "StormTpl.h"

static void __fastcall SErrLock(void);
static void __fastcall SErrUnlock(void);
static void __fastcall SErrBreak(void);
static const char *__fastcall SErrGetString(int nIndex);
static void __fastcall SErrInitSources(void);
static void __fastcall SErrAddSource(WORD wFacility);

struct HANDLER : TSLinkedNode<HANDLER>
{
	PFNERRHANDLER	pfnHandler;
};

struct ERRSOURCE
{
	WORD		wFacility;
	HMODULE		hModule;
	ERRSOURCE	*ptNext;
};

struct ERRASSERT
{
	const char	*pszFile;
	int			nLine;
	DWORD		dwThreadId;
};

typedef char ERRSTRING[256];
typedef char ERREMPTY[4];

static LONG sglErrCritInit = -1;

struct ERRBLOCK
{
	CRITICAL_SECTION	tErrCrit;
	TSList<HANDLER, TSGetLink<HANDLER> >	tErrHandlers;
	BYTE		field_24[4];
	ERRASSERT	tErrAssert;
	BOOL		fErrDisplaying;
	ERRSTRING	szErrString;
	ERRSOURCE	*ptErrSources;
	BOOL		fErrSourcesInit;
	BOOL		fErrFatal;
	DWORD		dwErrLast;
	BOOL		fErrDebugMemRead;
	DWORD		dwErrDebugMem;
	ERREMPTY	szErrNoExpr;
	ERREMPTY	szErrNoText;
	ERREMPTY	szErrNoHandlerText;
	BYTE		field_15C[4];
};
static ERRBLOCK sgtErrBlock;
#define sgErrCrit	(sgtErrBlock.tErrCrit)
#define sgtErrHandlers	(sgtErrBlock.tErrHandlers)
#define sgtErrAssert	(sgtErrBlock.tErrAssert)
#define sgfErrDisplaying	(sgtErrBlock.fErrDisplaying)
#define sgszErrString	(sgtErrBlock.szErrString)
#define sgptErrSources	(sgtErrBlock.ptErrSources)
#define sgfErrSourcesInit	(sgtErrBlock.fErrSourcesInit)
#define sgfErrFatal	(sgtErrBlock.fErrFatal)
#define sgdwErrLast	(sgtErrBlock.dwErrLast)
#define sgfErrDebugMemRead	(sgtErrBlock.fErrDebugMemRead)
#define sgdwErrDebugMem	(sgtErrBlock.dwErrDebugMem)
#define sgszErrNoExpr	(sgtErrBlock.szErrNoExpr)
#define sgszErrNoText	(sgtErrBlock.szErrNoText)
#define sgszErrNoHandlerText	(sgtErrBlock.szErrNoHandlerText)

static const char *const sgapszErrStrings[12] =
{
	"ERROR #%u (0x%08x)",
	"This application has encountered a critical error:\n\n%s\n",
	"Program:\t%s\n",
	"File:\t%s\nLine:\t%d\n",
	"Function:\t%s\n",
	"Object:\t%s\n",
	"Handle:\t%s\n",
	"Expr:\t%s\n\n",
	"\n%s\n\n",
	"Press OK to terminate the application.",
	"Do you wish to terminate the application?",
	"File:\t%s\n",
};

BOOL __fastcall SErrDestroy(void)
{
	HANDLER *ptHandler;
	ERRSOURCE *ptNext;

	while ((ptHandler = sgtErrHandlers.Head()) != NULL)
		sgtErrHandlers.DeleteElement(ptHandler);
	sgfErrSourcesInit = FALSE;
	while (sgptErrSources)
	{
		ptNext = sgptErrSources->ptNext;
		HeapFree(GetProcessHeap(), 0, sgptErrSources);
		sgptErrSources = ptNext;
	}
	if (sglErrCritInit != -1)
	{
		DeleteCriticalSection(&sgErrCrit);
		sglErrCritInit = -1;
	}
	return TRUE;
}

void __cdecl SErrFatalFmt(const char *pszFormat, ...)
{
	const char *pszFile;
	int nLine;
	va_list pArgs;
	char szText[1024];

	pszFile = NULL;
	nLine = 0;
	SErrLock();
	if (sgtErrAssert.dwThreadId == GetCurrentThreadId())
	{
		pszFile = sgtErrAssert.pszFile;
		nLine = sgtErrAssert.nLine;
		SMemZero(&sgtErrAssert, sizeof(sgtErrAssert));
	}
	SErrUnlock();
	va_start(pArgs, pszFormat);
	vsprintf(szText, pszFormat, pArgs);
	va_end(pArgs);
	SErrDisplayError(0x85100084, pszFile, nLine, szText, FALSE, 1);
	ExitProcess(1);
}

static void __fastcall SErrLock(void)
{
	if (!InterlockedIncrement(&sglErrCritInit))
		InitializeCriticalSection(&sgErrCrit);
	else
		InterlockedDecrement(&sglErrCritInit);
	EnterCriticalSection(&sgErrCrit);
}

static void __fastcall SErrUnlock(void)
{
	LeaveCriticalSection(&sgErrCrit);
}

BOOL __stdcall SErrDisplayError(DWORD dwErrCode, const char *pszName, int nLine, const char *pszText,
	BOOL fAllowContinue, DWORD dwExitCode)
{
	char szModule[260];
	char szProgram[260];
	WIN32_FIND_DATAA tFind;
	HANDLE hFind;
	char szError[256];
	char szName[256];
	char *pszWrite;
	char szText[1024];
	UINT uType;
	int nResult;
	HWND hWnd;
	DWORD dwProcessCode;
	const char *pszLocalName;

	if (sgfErrFatal || sgfErrDisplaying)
		return FALSE;
	sgfErrDisplaying = TRUE;
	SErrLock();
	SLogFlushAll();
	szModule[0] = 0;
	szProgram[0] = 0;
	GetModuleFileNameA(NULL, szModule, sizeof(szModule));
	SMemZero(&tFind, sizeof(tFind));
	hFind = FindFirstFileA(szModule, &tFind);
	if (hFind)
		FindClose(hFind);
	SStrCopy(szProgram, tFind.cFileName, sizeof(szProgram));
	if (SStrChrR(szProgram, '.'))
		*SStrChrR(szProgram, '.') = 0;
	szError[0] = 0;
	SErrGetErrorStr(dwErrCode, szError, sizeof(szError));
	if (!szError[0])
		wsprintfA(szError, SErrGetString(0), dwErrCode & 65535, dwErrCode);
	pszLocalName = pszName;
	if (pszLocalName && *pszLocalName && (nLine == -2 || nLine == -3)
		&& SErrDecodeTypeName(pszLocalName, szName, sizeof(szName)))
		pszLocalName = szName;

	pszWrite = szText;
	if (pszLocalName)
		pszWrite = szText + SStrCopy(szText, pszLocalName, 2147483647);
	if (nLine > 0)
	{
		wsprintfA(pszWrite, "(%u)", nLine);
		pszWrite += SStrLen(pszWrite);
	}
	wsprintfA(pszWrite, " : error %u: ", dwErrCode & 65535);
	pszWrite += SStrLen(pszWrite);
	SStrCopy(pszWrite, szError, 2147483647);
	OutputDebugStringA(szText);

	wsprintfA(szText, SErrGetString(1), szError);
	pszWrite = szText + SStrLen(szText);
	wsprintfA(pszWrite, SErrGetString(2), szModule);
	pszWrite += SStrLen(pszWrite);
	if (pszLocalName && *pszLocalName)
	{
		switch (nLine)
		{
		case -1:
			wsprintfA(pszWrite, SErrGetString(4), pszLocalName);
			break;
		case -2:
			wsprintfA(pszWrite, SErrGetString(5), pszLocalName);
			break;
		case -3:
			wsprintfA(pszWrite, SErrGetString(6), pszLocalName);
			break;
		case -4:
			wsprintfA(pszWrite, SErrGetString(11), pszLocalName);
			break;
		default:
			wsprintfA(pszWrite, SErrGetString(3), pszLocalName, nLine);
			break;
		}
		pszWrite += SStrLen(pszWrite);
	}
	if (dwErrCode == 0x85100000)
		wsprintfA(pszWrite, SErrGetString(7), pszText ? pszText : sgszErrNoExpr);
	else
		wsprintfA(pszWrite, SErrGetString(8), pszText ? pszText : sgszErrNoText);
	pszWrite += SStrLen(pszWrite);
	if (fAllowContinue)
		SStrCopy(pszWrite, SErrGetString(10), 2147483647);
	else
		SStrCopy(pszWrite, SErrGetString(9), 2147483647);
	uType = (fAllowContinue ? MB_YESNOCANCEL : MB_OKCANCEL) | MB_TOPMOST | MB_SETFOREGROUND | MB_TASKMODAL
		| MB_ICONHAND;

	nResult = IDNO;
	STORM_ITERATE(HANDLER, sgtErrHandlers, ptHandler)
	{
		if (!ptHandler->pfnHandler(dwErrCode, szError, pszLocalName, nLine,
			pszText ? pszText : sgszErrNoHandlerText))
			goto answered;
	}
	hWnd = SDrawGetWindow();
	if (!IsWindow(hWnd) || !IsWindowVisible(hWnd))
		hWnd = NULL;
	nResult = MessageBoxA(hWnd, szText, szProgram, uType);
answered:
	SErrUnlock();
	if (fAllowContinue && nResult == IDNO)
	{
		sgfErrDisplaying = FALSE;
		return TRUE;
	}
	if (nResult == IDCANCEL)
		SErrBreak();
	SErrSetFatalGuard(TRUE);
	if (!(GetVersion() & 0x80000000) || !GetExitCodeProcess(GetCurrentProcess(), &dwProcessCode)
		|| dwProcessCode == STILL_ACTIVE)
		TerminateProcess(GetCurrentProcess(), dwExitCode);
	sgfErrDisplaying = FALSE;
	return FALSE;
}

static void __fastcall SErrBreak(void)
{
	__asm int 3;
}

static const char *__fastcall SErrGetString(int nIndex)
{
	if (LoadStringA(StormGetInstance(), nIndex + 20736, sgszErrString, sizeof(sgszErrString)))
		return sgszErrString;
	return sgapszErrStrings[nIndex];
}

BOOL __fastcall SErrDecodeTypeName(const char *pszName, char *pszOut, DWORD dwOutSize)
{
	const char *pszType;
	char *pszEnd;

	if (SStrLen(pszName) < 6 || pszName[0] != '.' || pszName[3] != 'U')
		return FALSE;
	pszType = pszName + 4;
	if (!strpbrk(pszType, "?@"))
		return FALSE;
	SStrCopy(pszOut, pszType, dwOutSize);
	pszEnd = strpbrk(pszOut, "?@");
	if (!pszEnd)
		return FALSE;
	*pszEnd = 0;
	for (pszEnd--; pszEnd >= pszOut && *pszEnd == '_'; pszEnd--)
		*pszEnd = 0;
	SStrAppend(pszOut, " (", dwOutSize);
	SStrAppend(pszOut, pszName, dwOutSize);
	SStrAppend(pszOut, ")", dwOutSize);
	return TRUE;
}

BOOL __cdecl SErrDisplayErrorFmt(DWORD dwErrCode, const char *pszName, int nLine, BOOL fAllowContinue,
	DWORD dwExitCode, const char *pszFormat, ...)
{
	char szText[1024];
	va_list pArgs;

	va_start(pArgs, pszFormat);
	vsprintf(szText, pszFormat, pArgs);
	va_end(pArgs);
	return SErrDisplayError(dwErrCode, pszName, nLine, szText, fAllowContinue, dwExitCode);
}

BOOL __stdcall SErrGetErrorStr(DWORD dwErrCode, char *pszBuffer, DWORD dwBufferChars)
{
	HMODULE hModule;
	WORD wFacility;
	ERRSOURCE *ptSource;

	VALIDATEBEGIN;
	VALIDATE(pszBuffer);
	VALIDATE(dwBufferChars);
	VALIDATEEND;
	SErrLock();
	if (!sgfErrSourcesInit)
	{
		sgfErrSourcesInit = TRUE;
		SErrInitSources();
	}
	hModule = NULL;
	wFacility = (WORD)((dwErrCode >> 16) & 4095);
	for (ptSource = sgptErrSources; ptSource; ptSource = ptSource->ptNext)
		if (ptSource->wFacility == wFacility)
			break;
	if (ptSource)
		hModule = ptSource->hModule;
	SErrUnlock();
	*pszBuffer = 0;
	return FormatMessageA(hModule ? FORMAT_MESSAGE_FROM_HMODULE : FORMAT_MESSAGE_FROM_SYSTEM, hModule,
		dwErrCode, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), pszBuffer, dwBufferChars, NULL) != 0;
}

static void __fastcall SErrInitSources(void)
{
	SErrAddSource(1296);
	SErrAddSource(2166);
	SErrAddSource(2168);
}

static void __fastcall SErrAddSource(WORD wFacility)
{
	ERRSOURCE **pptSource;

	for (pptSource = &sgptErrSources; *pptSource; pptSource = &(*pptSource)->ptNext)
		;
	*pptSource = (ERRSOURCE *)HeapAlloc(GetProcessHeap(), HEAP_GENERATE_EXCEPTIONS, sizeof(ERRSOURCE));
	(*pptSource)->wFacility = wFacility;
	(*pptSource)->hModule = StormGetInstance();
	(*pptSource)->ptNext = NULL;
}

DWORD __stdcall SErrGetLastError(void)
{
	return sgdwErrLast;
}

BOOL __stdcall SErrIsDisplayingError(void)
{
	return sgfErrDisplaying;
}

void __stdcall SErrSetAssertLocation(const char *pszFile, int nLine)
{
	SErrLock();
	sgtErrAssert.pszFile = pszFile;
	sgtErrAssert.nLine = nLine;
	sgtErrAssert.dwThreadId = GetCurrentThreadId();
	SErrUnlock();
}

void __stdcall SErrRegisterHandler(PFNERRHANDLER pfnHandler)
{
	SErrLock();
	sgtErrHandlers.NewNode(LINK_AFTER, 0, 134217728)->pfnHandler = pfnHandler;
	SErrUnlock();
}

BOOL __stdcall SErrAddMessageSource(WORD wFacility, HMODULE hModule, DWORD dwUnused)
{
	ERRSOURCE *ptSource;

	SErrLock();
	ptSource = (ERRSOURCE *)HeapAlloc(GetProcessHeap(), HEAP_GENERATE_EXCEPTIONS, sizeof(ERRSOURCE));
	ptSource->wFacility = wFacility;
	ptSource->hModule = hModule;
	ptSource->ptNext = sgptErrSources;
	sgptErrSources = ptSource;
	SErrUnlock();
	return TRUE;
}

void __stdcall SErrReportUnreleasedHandle(const char *pszName)
{
	SErrReportUnreleased(pszName, NULL);
}

void __stdcall SErrReportUnreleased(const char *pszName, const char *pszExtra)
{
	char szName[256];
	char szLine[200];

	if (!sgfErrDebugMemRead)
	{
		sgfErrDebugMemRead = TRUE;
		SRegLoadValue("Internal", "Debug Memory", 0, &sgdwErrDebugMem);
	}
	if (!sgdwErrDebugMem)
		return;
	if (!pszExtra || !*pszExtra)
		SStrPrintf(szName, sizeof(szName), "%s", pszName);
	else
		SStrPrintf(szName, sizeof(szName), "%s (%s)", pszName, pszExtra);
	if (!sgdwStormOption1)
	{
		SErrDisplayError(0x8510007F, szName, -3, NULL, TRUE, 1);
		return;
	}
	wsprintfA(szLine, "Storm Error : handle never released -- %s\n", szName);
	OutputDebugStringA(szLine);
}

void __stdcall SErrSetLastError(DWORD dwError)
{
	sgdwErrLast = dwError;
	SetLastError(dwError);
}

void __stdcall SErrSetFatalGuard(BOOL fGuard)
{
	sgfErrFatal = fGuard;
}

void __stdcall SErrUnregisterHandler(PFNERRHANDLER pfnHandler)
{
	SErrLock();
	STORM_ITERATE(HANDLER, sgtErrHandlers, ptHandler)
	{
		if (ptHandler->pfnHandler == pfnHandler)
			STORM_ITERATE_DELETE;
	}
	SErrUnlock();
}
