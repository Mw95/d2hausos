#include "Storm.h"

struct LOGREC;

static void __fastcall SLogWriteBuffer(LOGREC *ptLog);
static LOGREC *__fastcall SLogLock(DWORD dwLog, DWORD *pdwList, BOOL fCreate);
static void __fastcall SLogFree(LOGREC *ptLog, DWORD dwList);
static void __fastcall SLogUnlock(DWORD dwList);
static void __fastcall SLogEndLine(LOGREC *ptLog);
static void __fastcall SLogStamp(LOGREC *ptLog, BOOL fTime);
static void __fastcall SLogIndent(LOGREC *ptLog);

struct LOGREC
{
	DWORD	dwLog;
	LOGREC	*ptNext;
	HANDLE	hFile;
	DWORD	dwBufferBytes;
	DWORD	dwCompleteBytes;
	int		nIndent;
	BOOL	fTimeStamps;
	char	szBuffer[65536];
};

typedef CRITICAL_SECTION LOGCRITS[4];
typedef char LOGTIME[64];
typedef LOGREC *LOGLISTS[4];
struct LOGBLOCK
{
	LOGCRITS	aLogCrit;
	LOGTIME		szLogTime;
	LOGLISTS	aptLogs;
	DWORD		dwLogLast;
	DWORD		dwLogTimeLength;
	DWORD		dwLogTick;
	BYTE		field_BC[4];
};
static LOGBLOCK sgtLogBlock;
#define sgaLogCrit	(sgtLogBlock.aLogCrit)
#define sgszLogTime	(sgtLogBlock.szLogTime)
#define sgaptLogs	(sgtLogBlock.aptLogs)
#define sgdwLogLast	(sgtLogBlock.dwLogLast)
#define sgdwLogTimeLength	(sgtLogBlock.dwLogTimeLength)
#define sgdwLogTick	(sgtLogBlock.dwLogTick)

void __stdcall SLogClose(DWORD dwLog)
{
	DWORD dwList;
	LOGREC *ptLog;

	ptLog = SLogLock(dwLog, &dwList, FALSE);
	if (!ptLog)
		return;
	SLogWriteBuffer(ptLog);
	CloseHandle(ptLog->hFile);
	SLogFree(ptLog, dwList);
}

static void __fastcall SLogWriteBuffer(LOGREC *ptLog)
{
	DWORD dwWritten;

	if (!ptLog->dwBufferBytes)
		return;
	WriteFile(ptLog->hFile, ptLog->szBuffer, ptLog->dwBufferBytes, &dwWritten, NULL);
	FlushFileBuffers(ptLog->hFile);
	ptLog->dwBufferBytes = 0;
	ptLog->dwCompleteBytes = 0;
}

static LOGREC *__fastcall SLogLock(DWORD dwLog, DWORD *pdwList, BOOL fCreate)
{
	DWORD dwList;
	LOGREC **pptLog;
	LOGREC *ptLog;

	if (!dwLog)
	{
		*pdwList = (DWORD)-1;
		return NULL;
	}
	dwList = dwLog & 3;
	EnterCriticalSection(&sgaLogCrit[dwList]);
	*pdwList = dwList;
	pptLog = &sgaptLogs[dwList];
	while ((ptLog = *pptLog) != NULL)
		if (ptLog->dwLog == dwLog)
			return ptLog;
		else
			pptLog = &ptLog->ptNext;
	if (!fCreate)
	{
		LeaveCriticalSection(&sgaLogCrit[dwList]);
		*pdwList = (DWORD)-1;
		return NULL;
	}
	ptLog = *pptLog = (LOGREC *)VirtualAlloc(NULL, sizeof(LOGREC), MEM_COMMIT, PAGE_READWRITE);
	if (!ptLog)
	{
		LeaveCriticalSection(&sgaLogCrit[dwList]);
		*pdwList = (DWORD)-1;
		return NULL;
	}
	ptLog->dwLog = dwLog;
	ptLog->ptNext = NULL;
	ptLog->hFile = INVALID_HANDLE_VALUE;
	ptLog->dwBufferBytes = 0;
	ptLog->dwCompleteBytes = 0;
	return ptLog;
}

static void __fastcall SLogFree(LOGREC *ptLog, DWORD dwList)
{
	LOGREC **pptLog = &sgaptLogs[dwList];
	LOGREC *ptCurrent;

	while ((ptCurrent = *pptLog) != NULL)
		if (ptCurrent == ptLog)
		{
			*pptLog = ptCurrent->ptNext;
			VirtualFree(ptCurrent, 0, MEM_RELEASE);
			break;
		}
		else
			pptLog = &ptCurrent->ptNext;
	LeaveCriticalSection(&sgaLogCrit[dwList]);
}

BOOL __stdcall SLogCreate(const char *pszFile, DWORD dwUnused, DWORD *pdwLog)
{
	HANDLE hFile;
	DWORD dwList;
	LOGREC *ptLog;

	VALIDATEBEGIN;
	VALIDATE(pszFile);
	VALIDATE(*pszFile);
	if (pdwLog)
		*pdwLog = 0;
	else
		VALIDATE(0);
	VALIDATEEND;
	hFile = CreateFileA(pszFile, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
		return FALSE;
	*pdwLog = ++sgdwLogLast;
	ptLog = SLogLock(sgdwLogLast, &dwList, TRUE);
	if (!ptLog)
	{
		*pdwLog = 0;
		return FALSE;
	}
	ptLog->hFile = hFile;
	ptLog->fTimeStamps = TRUE;
	ptLog->nIndent = 0;
	SLogUnlock(dwList);
	return TRUE;
}

static void __fastcall SLogUnlock(DWORD dwList)
{
	LeaveCriticalSection(&sgaLogCrit[dwList]);
}

void __fastcall SLogDestroy(void)
{
	int nList;

	SLogFlushAll();
	for (nList = 0; nList < 4; nList++)
	{
		EnterCriticalSection(&sgaLogCrit[nList]);
		while (sgaptLogs[nList])
		{
			SLogClose(sgaptLogs[nList]->dwLog);
			SErrReportUnreleasedHandle("HSLOG");
		}
		LeaveCriticalSection(&sgaLogCrit[nList]);
	}
	for (nList = 0; nList < 4; nList++)
		DeleteCriticalSection(&sgaLogCrit[nList]);
}

void __stdcall SLogDump(DWORD dwLog, const BYTE *pbBuffer, DWORD dwBytes)
{
	DWORD dwList;
	LOGREC *ptLog;
	DWORD dwOffset;
	DWORD dwByte;
	char ch;

	ptLog = SLogLock(dwLog, &dwList, FALSE);
	if (!ptLog)
		return;
	dwOffset = 0;
	while (dwOffset < dwBytes)
	{
		SLogStamp(ptLog, FALSE);
		wsprintfA(&ptLog->szBuffer[ptLog->dwBufferBytes], "%04x: ", dwOffset);
		ptLog->dwBufferBytes += SStrLen(&ptLog->szBuffer[ptLog->dwBufferBytes]);
		for (dwByte = dwOffset; dwByte < dwOffset + 8; ++dwByte)
		{
			if (dwByte < dwBytes)
			{
				wsprintfA(&ptLog->szBuffer[ptLog->dwBufferBytes], "%02x ", (unsigned)pbBuffer[dwByte]);
				ptLog->dwBufferBytes += SStrLen(&ptLog->szBuffer[ptLog->dwBufferBytes]);
			}
			else
				ptLog->dwBufferBytes += SStrCopy(&ptLog->szBuffer[ptLog->dwBufferBytes], "   ", 2147483647);
			if ((dwByte & 3) == 3)
				ptLog->dwBufferBytes += SStrCopy(&ptLog->szBuffer[ptLog->dwBufferBytes], "  ", 2147483647);
		}
		for (dwByte = dwOffset; dwByte < dwOffset + 8; ++dwByte)
		{
			ch = (dwByte < dwBytes) ? (char)pbBuffer[dwByte] : 0;
			if (ch >= 32 && ch <= 126)
			{
				wsprintfA(&ptLog->szBuffer[ptLog->dwBufferBytes], "%c", ch);
				ptLog->dwBufferBytes += SStrLen(&ptLog->szBuffer[ptLog->dwBufferBytes]);
			}
			else
				ptLog->dwBufferBytes += SStrCopy(&ptLog->szBuffer[ptLog->dwBufferBytes], ch ? "." : " ",
					2147483647);
			if ((dwByte & 7) == 3)
				ptLog->dwBufferBytes += SStrCopy(&ptLog->szBuffer[ptLog->dwBufferBytes], " ", 2147483647);
		}
		SLogEndLine(ptLog);
		dwOffset += 8;
	}
	if (sgdwStormOptionLog)
		OutputDebugStringA(&ptLog->szBuffer[ptLog->dwCompleteBytes]);
	ptLog->dwCompleteBytes = ptLog->dwBufferBytes;
	if (ptLog->dwBufferBytes >= 49152)
		SLogWriteBuffer(ptLog);
	SLogUnlock(dwList);
}
static void __fastcall SLogEndLine(LOGREC *ptLog)
{
	SMemCopy(&ptLog->szBuffer[ptLog->dwBufferBytes], "\r\n", 3);
	ptLog->dwBufferBytes += 2;
}

static void __fastcall SLogStamp(LOGREC *ptLog, BOOL fTime)
{
	DWORD dwTick;
	SYSTEMTIME tTime;
	DWORD dwLength;

	if (!ptLog->fTimeStamps)
		return;
	dwTick = GetTickCount();
	if (dwTick != sgdwLogTick)
	{
		sgdwLogTick = dwTick;
		GetLocalTime(&tTime);
		wsprintfA(sgszLogTime, "%u/%u %02u:%02u:%02u.%03u  ", tTime.wMonth, tTime.wDay, tTime.wHour,
			tTime.wMinute, tTime.wSecond, tTime.wMilliseconds);
		dwLength = SStrLen(sgszLogTime);
		sgdwLogTimeLength = dwLength;
	}
	else
		dwLength = sgdwLogTimeLength;
	if (fTime)
		SMemCopy(&ptLog->szBuffer[ptLog->dwBufferBytes], sgszLogTime, dwLength + 1);
	else
	{
		SMemFill(&ptLog->szBuffer[ptLog->dwBufferBytes], dwLength, ' ');
		ptLog->szBuffer[ptLog->dwBufferBytes + sgdwLogTimeLength] = 0;
	}
	ptLog->dwBufferBytes += sgdwLogTimeLength;
	SLogIndent(ptLog);
}

static void __fastcall SLogIndent(LOGREC *ptLog)
{
	int nIndent;

	nIndent = ptLog->nIndent;
	if (nIndent <= 0)
		return;
	if (nIndent >= 128)
		nIndent = 128;
	memset(&ptLog->szBuffer[ptLog->dwBufferBytes], ' ', nIndent);
	ptLog->szBuffer[ptLog->dwBufferBytes + nIndent] = 0;
	ptLog->dwBufferBytes += nIndent;
}

void __stdcall SLogFlush(DWORD dwLog)
{
	DWORD dwList;
	LOGREC *ptLog;

	ptLog = SLogLock(dwLog, &dwList, FALSE);
	if (!ptLog)
		return;
	SLogWriteBuffer(ptLog);
	SLogUnlock(dwList);
}

void __stdcall SLogFlushAll(void)
{
	int nList;
	LOGREC *ptLog;

	for (nList = 0; nList < 4; nList++)
	{
		EnterCriticalSection(&sgaLogCrit[nList]);
		for (ptLog = sgaptLogs[nList]; ptLog; ptLog = ptLog->ptNext)
			SLogWriteBuffer(ptLog);
		LeaveCriticalSection(&sgaLogCrit[nList]);
	}
}

void __fastcall SLogInitialize(void)
{
	int nList;

	for (nList = 0; nList < 4; nList++)
		InitializeCriticalSection(&sgaLogCrit[nList]);
}

void __cdecl SLogPend(DWORD dwLog, const char *pszFormat, ...)
{
	DWORD dwList;
	LOGREC *ptLog;
	va_list pArgs;

	ptLog = SLogLock(dwLog, &dwList, FALSE);
	if (!ptLog)
		return;
	ptLog->dwBufferBytes = ptLog->dwCompleteBytes;
	SLogStamp(ptLog, TRUE);
	va_start(pArgs, pszFormat);
	vsprintf(&ptLog->szBuffer[ptLog->dwBufferBytes], pszFormat, pArgs);
	va_end(pArgs);
	ptLog->dwBufferBytes += SStrLen(&ptLog->szBuffer[ptLog->dwBufferBytes]);
	SLogEndLine(ptLog);
	SLogUnlock(dwList);
}

int __stdcall SLogSetIndent(DWORD dwLog, int nIndent)
{
	DWORD dwList;
	LOGREC *ptLog;
	int nOld;

	ptLog = SLogLock(dwLog, &dwList, FALSE);
	if (!ptLog)
		return 0;
	nOld = ptLog->nIndent;
	ptLog->nIndent = nIndent;
	SLogUnlock(dwList);
	return nOld;
}

int __stdcall SLogAddIndent(DWORD dwLog, int nDelta)
{
	DWORD dwList;
	LOGREC *ptLog;
	int nOld;

	ptLog = SLogLock(dwLog, &dwList, FALSE);
	if (!ptLog)
		return 0;
	nOld = ptLog->nIndent;
	ptLog->nIndent = nOld + nDelta;
	SLogUnlock(dwList);
	return nOld;
}

void __stdcall SLogSetTimeStamps(DWORD dwLog, BOOL fTime)
{
	DWORD dwList;
	LOGREC *ptLog;

	ptLog = SLogLock(dwLog, &dwList, FALSE);
	if (!ptLog)
		return;
	ptLog->fTimeStamps = fTime;
	SLogUnlock(dwList);
}

void __cdecl SLogWrite(DWORD dwLog, const char *pszFormat, ...)
{
	DWORD dwList;
	LOGREC *ptLog;
	va_list pArgs;

	ptLog = SLogLock(dwLog, &dwList, FALSE);
	if (!ptLog)
		return;
	SLogStamp(ptLog, TRUE);
	va_start(pArgs, pszFormat);
	vsprintf(&ptLog->szBuffer[ptLog->dwBufferBytes], pszFormat, pArgs);
	va_end(pArgs);
	ptLog->dwBufferBytes += SStrLen(&ptLog->szBuffer[ptLog->dwBufferBytes]);
	SLogEndLine(ptLog);
	if (sgdwStormOptionLog)
		OutputDebugStringA(&ptLog->szBuffer[ptLog->dwCompleteBytes]);
	ptLog->dwCompleteBytes = ptLog->dwBufferBytes;
	if (ptLog->dwBufferBytes >= 49152)
		SLogWriteBuffer(ptLog);
	SLogUnlock(dwList);
}
