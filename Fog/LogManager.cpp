/* The statement logic of LogManagerHeadLine and LogManagerStartLine follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\Fog\\Src\\LogManager.cpp"
#include "FogLocal.h"
#include <stdio.h>
#include <string.h>
#include "Storm.h"
#include "FogLocalSafesock.h"
#include "FogStormTpl.h"
#include "D2Macros.h"

#define LOGMANAGER_FILES 20
#define LOGMANAGER_LINE "---------------------------------------------------------------\n"
#define SStrLen SStrLen
#define arrsize(a) (sizeof(a) / sizeof((a)[0]))

BOOL __fastcall ErrorManagerGetModuleDir(char *pszPath, DWORD dwSize);
BOOL __fastcall SafesockCreateDirectories(const char *pszPath);
void __cdecl ErrorManagerLogTo(const char *pszLog, const char *pszFormat, ...);

namespace LogManager
{
enum
{
	LOG_TYPE_MESSAGE = 1,
	LOG_TYPE_MEMORY = 2
};

struct Message : TSLinkedNode<Message>
{
	DWORD m_dwSize;
	int msgType;
	BOOL m_fTimestamp;
	SYSTEMTIME m_tTime;
};

struct MemoryDump
{
	const BYTE *m_pbData;
	UINT m_nBytes;
	BOOL m_fRelative;
	BOOL m_fReference;
	BOOL m_fText;
};
}

using namespace LogManager;

static CCritSect sgtQueueLock;
static CCritSect sgtFileLock;
static TSList<Message> sgtMessages;
static char sgszLogPath[MAX_PATH] = "D2";
static BOOL s_Initialized;
static BOOL sgfStopThread;
static HANDLE sghLogThread;
static DWORD sgdwLogThreadId;
static int sgnMessages;
static UINT sgnMessageBytes;
static FILE *sgpLogFile[LOGMANAGER_FILES];
static char s_LastFileName[LOGMANAGER_FILES][16];
static DWORD sgdwLogCreateTick[LOGMANAGER_FILES];
static DWORD sgdwLogUsed[LOGMANAGER_FILES];
static BOOL sgfLogStartLine[LOGMANAGER_FILES];
static SYSTEMTIME sgtLogStartTime;
static DWORD sgdwLogCleanTick;

static DWORD WINAPI LogManagerThread(LPVOID pParam);

void __fastcall LogManagerStart(void)
{
	int i;

	sgfStopThread = FALSE;
	sghLogThread = CreateThread(NULL, 0, LogManagerThread, NULL, 0, &sgdwLogThreadId);
	s_Initialized = TRUE;
	GetLocalTime(&sgtLogStartTime);
	for (i = 0; i < LOGMANAGER_FILES; i++)
		sgfLogStartLine[i] = TRUE;
}

void __fastcall LogManagerStop(void)
{
	sgfStopThread = TRUE;
	WaitForSingleObject(sghLogThread, 30000);
	CloseHandle(sghLogThread);
	sgtQueueLock.Enter(TRUE);
	sgtMessages.DeleteAll();
	sgnMessages = 0;
	sgnMessageBytes = 0;
	sghLogThread = NULL;
	sgdwLogThreadId = 0;
	s_Initialized = FALSE;
	sgfStopThread = FALSE;
	sgtQueueLock.Leave(TRUE);
}

void __fastcall LogManagerCreateLogDir(char *pszDir, DWORD dwSize);

void __fastcall LogManagerSetLogName(const char *pszName)
{
	char szDir[MAX_PATH];

	LogManagerCreateLogDir(szDir, sizeof(szDir));
	SStrPrintf(sgszLogPath, MAX_PATH, "%s%s", szDir, pszName);
}

static __inline void LogManagerCloseSlot(int nSlot)
{
	if (sgpLogFile[nSlot])
	{
		fclose(sgpLogFile[nSlot]);
		sgpLogFile[nSlot] = NULL;
	}
}

static __inline void LogManagerCloseLog(const char *pszLog)
{
	int i;

	for (i = 0; i < LOGMANAGER_FILES; i++)
	{
		if (sgpLogFile[i] && !strcmp(s_LastFileName[i], pszLog))
		{
			LogManagerCloseSlot(i);
			return;
		}
	}
}

static __inline FILE *LogManagerOpenDated(const char *pszLog, const char *pszMode)
{
	SYSTEMTIME tTime;
	char szPath[MAX_PATH];

	GetLocalTime(&tTime);
	SStrPrintf(szPath, MAX_PATH, "%s%s%02d%02d%02d.txt", sgszLogPath, pszLog, tTime.wYear % 100, tTime.wMonth, tTime.wDay);
	return fopen(szPath, pszMode);
}

long __fastcall LogManagerGetLogSize(const char *pszLog)
{
	FILE *pFile;
	long nSize;

	sgtFileLock.Enter(TRUE);
	LogManagerCloseLog(pszLog);
	nSize = 0;
	pFile = LogManagerOpenDated(pszLog, "r");
	if (pFile)
	{
		fseek(pFile, 0, SEEK_END);
		nSize = ftell(pFile);
		fclose(pFile);
	}
	sgtFileLock.Leave(TRUE);
	return nSize;
}

char *__fastcall LogManagerReadLog(const char *pszLog, long nStart, long nEnd)
{
	FILE *pFile;
	char *pBuffer;
	long nLength;

	nLength = nEnd - nStart;
#line 247
	pBuffer = (char *)D2ALLOC2(nLength + 1);
	memset(pBuffer, 0, nLength + 1);
	sgtFileLock.Enter(TRUE);
	LogManagerCloseLog(pszLog);
	pFile = LogManagerOpenDated(pszLog, "r");
	if (pFile)
	{
		if (!fseek(pFile, nStart, SEEK_SET))
			fread(pBuffer, 1, nLength, pFile);
		fclose(pFile);
	}
	sgtFileLock.Leave(TRUE);
	return pBuffer;
}

static void __fastcall LogManagerQueue(const char *pszLog, BOOL fTimestamp, BOOL fNewline, const char *pszFormat, va_list pArgs);

#line 276
void __cdecl ErrorManagerLog(const char *format, ...)
{
	va_list pArgs;

	D2ASSERT(format);
	va_start(pArgs, format);
	LogManagerQueue("", TRUE, TRUE, format, pArgs);
}

#line 293
void __cdecl ErrorManagerLogTo(const char *pszLog, const char *format, ...)
{
	va_list pArgs;

	D2ASSERT(format);
	va_start(pArgs, format);
	LogManagerQueue(pszLog ? pszLog : "", TRUE, TRUE, format, pArgs);
}

#line 312
void __cdecl ErrorManagerLogToPart(const char *pszLog, const char *format, ...)
{
	va_list pArgs;

	D2ASSERT(format);
	va_start(pArgs, format);
	LogManagerQueue(pszLog ? pszLog : "", TRUE, FALSE, format, pArgs);
}

#line 331
void __cdecl ErrorManagerLogText(const char *format, ...)
{
	va_list pArgs;

	D2ASSERT(format);
	va_start(pArgs, format);
	LogManagerQueue("", FALSE, FALSE, format, pArgs);
}

#line 348
void __cdecl ErrorManagerLogTextTo(const char *pszLog, const char *format, ...)
{
	va_list pArgs;

	D2ASSERT(format);
	va_start(pArgs, format);
	LogManagerQueue(pszLog ? pszLog : "", FALSE, FALSE, format, pArgs);
}

void __cdecl ErrorManagerLogHex(const char *pszLog, const char *pszPrefix, const void *pData, UINT nBytes, BOOL fRelative, BOOL fReference, BOOL fNoText)
{
	Message *ptMessage;
	MemoryDump *ptDump;
	char *pszEnd;
	UINT nLength;

	if (sgfStopThread || !s_Initialized)
		return;
	if (!fReference && IsBadReadPtr(pData, nBytes))
		fReference = TRUE;
	nLength = SStrLen(pszLog) + 1 + sizeof(MemoryDump);
	nLength += SStrLen(pszPrefix) + 1;
	if (!fReference)
		nLength += nBytes;
	sgtQueueLock.Enter(TRUE);
	ptMessage = sgtMessages.NewNode(0, nLength, 0);
	sgtQueueLock.Leave(TRUE);
	ptMessage->m_dwSize = nLength + sizeof(Message);
	ptMessage->msgType = LOG_TYPE_MEMORY;
	ptMessage->m_fTimestamp = TRUE;
	GetLocalTime(&ptMessage->m_tTime);
	pszEnd = (char *)(ptMessage + 1);
	pszEnd += SStrCopy(pszEnd, pszLog, 2147483647) + 1;
	ptDump = (MemoryDump *)pszEnd;
	ptDump->m_pbData = (const BYTE *)pData;
	ptDump->m_nBytes = nBytes;
	ptDump->m_fRelative = fRelative;
	ptDump->m_fReference = fReference;
	ptDump->m_fText = !fNoText;
	pszEnd = (char *)(ptDump + 1);
	pszEnd += SStrCopy(pszEnd, pszPrefix, 2147483647) + 1;
	if (!fReference)
		memcpy(pszEnd, pData, nBytes);
	sgtQueueLock.Enter(TRUE);
	sgtMessages.LinkNode(ptMessage, LINK_BEFORE, NULL);
	sgnMessages++;
	sgnMessageBytes += ptMessage->m_dwSize;
	sgtQueueLock.Leave(TRUE);
}

#line 431
void __fastcall LogManagerCloseLogs(void)
{
	DWORD dwStart;
	Message *ptHead;
	int i;

	D2ASSERT(s_Initialized);
	dwStart = GetTickCount();
	while (GetTickCount() - dwStart < 1000)
	{
		sgtQueueLock.Enter(TRUE);
		ptHead = sgtMessages.Head();
		sgtQueueLock.Leave(TRUE);
		if (!ptHead)
			break;
		Sleep(10);
	}
	for (i = 0; i < LOGMANAGER_FILES; i++)
	{
		sgtFileLock.Enter(TRUE);
		if (sgpLogFile[i])
		{
			fclose(sgpLogFile[i]);
			sgpLogFile[i] = NULL;
		}
		sgtFileLock.Leave(TRUE);
	}
}

void __fastcall LogManagerRotateLogs(void);
void __fastcall LogManagerCleanLogs(void);
void __fastcall LogManagerWriteMessage(Message *printMsg);
void __fastcall LogManagerWriteHex(Message *printMsg);

void __fastcall ErrorManagerCloseLogs(void)
{
	LogManagerCloseLogs();
}

static DWORD WINAPI LogManagerThread(LPVOID pParam)
{
	DWORD dwStopTick;
	DWORD dwSleep;
	Message *ptMessage;

	dwStopTick = 0;
	for (;;)
	{
		sgtQueueLock.Enter(TRUE);
		ptMessage = sgtMessages.Head();
		if (ptMessage)
		{
			sgtMessages.UnlinkNode(ptMessage);
			sgnMessages--;
			sgnMessageBytes -= ptMessage->m_dwSize;
		}
		sgtQueueLock.Leave(TRUE);
		if (sgfStopThread)
		{
			if (!dwStopTick)
				dwStopTick = GetTickCount();
			if (!ptMessage || GetTickCount() - dwStopTick >= 15000)
				break;
		}
		dwSleep = 0;
		if (!ptMessage)
			dwSleep = 50;
		else
		{
			sgtFileLock.Enter(TRUE);
			switch (ptMessage->msgType)
			{
			case LOG_TYPE_MESSAGE:
				LogManagerWriteMessage(ptMessage);
				break;
			case LOG_TYPE_MEMORY:
				LogManagerWriteHex(ptMessage);
				break;
			}
			sgtFileLock.Leave(TRUE);
			delete ptMessage;
		}
		if (!sgfStopThread)
		{
			Sleep(dwSleep);
			sgtFileLock.Enter(TRUE);
			LogManagerRotateLogs();
			LogManagerCleanLogs();
			sgtFileLock.Leave(TRUE);
		}
	}
	return TRUE;
}

static void __fastcall LogManagerQueue(const char *pszLog, BOOL fTimestamp, BOOL fNewline, const char *pszFormat, va_list pArgs)
{
	char szText[4096];
	Message *ptMessage;
	char *pszEnd;
	UINT nLength;

	if (sgfStopThread || !s_Initialized)
		return;
	_vsnprintf(szText, sizeof(szText), pszFormat, pArgs);
	szText[sizeof(szText) - 1] = 0;
	if (fNewline == TRUE)
		SStrAppend(szText, "\n", sizeof(szText));
	nLength = SStrLen(pszLog) + 1;
	nLength += SStrLen(szText) + 1;
	sgtQueueLock.Enter(TRUE);
	ptMessage = sgtMessages.NewNode(0, nLength, 0);
	sgtQueueLock.Leave(TRUE);
	ptMessage->m_dwSize = nLength + sizeof(Message);
	ptMessage->msgType = LOG_TYPE_MESSAGE;
	ptMessage->m_fTimestamp = fTimestamp == TRUE;
	GetLocalTime(&ptMessage->m_tTime);
	pszEnd = (char *)(ptMessage + 1);
	SStrCopy(pszEnd, pszLog, nLength);
	pszEnd += SStrLen(pszEnd) + 1;
	SStrCopy(pszEnd, szText, nLength);
	sgtQueueLock.Enter(TRUE);
	sgtMessages.LinkNode(ptMessage, LINK_BEFORE, NULL);
	sgnMessages++;
	sgnMessageBytes += ptMessage->m_dwSize;
	sgtQueueLock.Leave(TRUE);
}

static FILE *__fastcall ErrorManagerOpenLog(const char *exFile, int *pnSlot);

#line 638
void __fastcall LogManagerWriteMessage(Message *printMsg)
{
	const char *pszLog;
	const char *pszText;
	FILE *pFile;
	int nSlot;

	D2ASSERT(printMsg->msgType == LOG_TYPE_MESSAGE);
	pszLog = (char *)(printMsg + 1);
	pszText = pszLog + SStrLen(pszLog) + 1;
	pFile = ErrorManagerOpenLog(pszLog, &nSlot);
	if (pFile)
	{
		if (printMsg->m_fTimestamp)
			fprintf(pFile, "%02d:%02d:%02d.%03d  ", printMsg->m_tTime.wHour, printMsg->m_tTime.wMinute, printMsg->m_tTime.wSecond, printMsg->m_tTime.wMilliseconds);
		fwrite(pszText, SStrLen(pszText), 1, pFile);
		sgdwLogUsed[nSlot] = GetTickCount();
	}
}

void LogManagerHeadLine(FILE *pFile, const SYSTEMTIME *ptTime)
{
	char szComputer[64];
	DWORD dwLength = sizeof(szComputer);

	if (!GetComputerNameA(szComputer, &dwLength))
		szComputer[0] = 0;
	fprintf(pFile, LOGMANAGER_LINE);
	fprintf(pFile, "%s %04d-%02d-%02d\n", szComputer, ptTime->wYear, ptTime->wMonth, ptTime->wDay);
	fprintf(pFile, LOGMANAGER_LINE);
}

void LogManagerStartLine(FILE *pFile)
{
	char szComputer[64];
	DWORD dwLength = sizeof(szComputer);

	if (!GetComputerNameA(szComputer, &dwLength))
		szComputer[0] = 0;
	fprintf(pFile, LOGMANAGER_LINE);
	fprintf(pFile, "%s Realm startup at %04d-%02d-%02d %02d:%02d:%02d.%03u\n", szComputer, sgtLogStartTime.wYear, sgtLogStartTime.wMonth, sgtLogStartTime.wDay, sgtLogStartTime.wHour, sgtLogStartTime.wMinute, sgtLogStartTime.wSecond, sgtLogStartTime.wMilliseconds);
	fprintf(pFile, LOGMANAGER_LINE);
}

static FILE *__fastcall ErrorManagerOpenLog(const char *exFile, int *pnSlot)
{
	SYSTEMTIME tTime;
	char szPath[MAX_PATH];
	const char *pszMode;
	DWORD dwNow;
	BOOL fNewFile;
	FILE *pFile;
	int nSlot;
	int nFree;
	int nClosed;
	int nOldest;
	int i;

	dwNow = GetTickCount();
	pFile = NULL;
	nSlot = -1;
	nFree = -1;
	nClosed = -1;
	i = exFile[0] != 0;
	nOldest = 1;
	for (; i < LOGMANAGER_FILES; i++)
	{
		if (!strcmp(s_LastFileName[i], exFile))
		{
			pFile = sgpLogFile[i];
			nSlot = i;
			break;
		}
		if (!s_LastFileName[i][0])
		{
			if (nFree < 0)
				nFree = i;
		}
		else if (!sgpLogFile[i])
		{
			if (nClosed < 0)
				nClosed = i;
			else if (dwNow - sgdwLogUsed[i] > sgdwLogUsed[nClosed])
				nClosed = i;
		}
		else if (dwNow - sgdwLogUsed[i] > dwNow - sgdwLogUsed[nOldest])
			nOldest = i;
	}
	if (!pFile)
	{
		if (nSlot < 0)
		{
			if (nFree >= 0)
				nSlot = nFree;
			else
			{
				if (nClosed >= 0)
					nOldest = nClosed;
				LogManagerCloseSlot(nOldest);
				nSlot = nOldest;
			}
		}
#line 816
		D2ASSERT(SStrLen(exFile) < arrsize(s_LastFileName[0]));
		strcpy(s_LastFileName[nSlot], exFile);
		GetLocalTime(&tTime);
		SStrPrintf(szPath, MAX_PATH, "%s%s%02d%02d%02d.txt", sgszLogPath, exFile, tTime.wYear % 100, tTime.wMonth, tTime.wDay);
		pszMode = "a";
		fNewFile = TRUE;
		if (pszMode[0] == 'a')
		{
			pFile = fopen(szPath, "r");
			if (pFile)
			{
				fclose(pFile);
				fNewFile = FALSE;
			}
		}
		pFile = fopen(szPath, pszMode);
		sgdwLogCreateTick[nSlot] = dwNow;
		sgdwLogUsed[nSlot] = dwNow;
		sgpLogFile[nSlot] = pFile;
		if (sgfLogStartLine[nSlot] && pFile)
		{
			LogManagerStartLine(pFile);
			sgfLogStartLine[nSlot] = FALSE;
		}
		else if (fNewFile)
		{
			LogManagerHeadLine(pFile, &tTime);
		}
		pFile = sgpLogFile[nSlot];
	}
	if (pFile && pnSlot)
		*pnSlot = nSlot;
	return pFile;
}

void __fastcall LogManagerCreateLogDir(char *pszDir, DWORD dwSize)
{
	pszDir[0] = 0;
	if (ErrorManagerGetModuleDir(pszDir, dwSize))
	{
		SStrAppend(pszDir, "\\", dwSize);
		SafesockCreateDirectories(pszDir);
	}
}

#line 849
void __fastcall LogManagerWriteHex(Message *printMsg)
{
	char szTime[32];
	char szBlank[32];
	char szLine[256];
	const char *pszLog;
	const char *pszPrefix;
	MemoryDump *ptDump;
	const BYTE *pbStart;
	const BYTE *pbData;
	FILE *pFile;
	BOOL fFirst;
	UINT nBytes;
	UINT nLine;
	UINT nLength;
	UINT i;
	UINT j;
	int nOffset;
	BYTE c;
	int nSlot;

	D2ASSERT(printMsg->msgType == LOG_TYPE_MEMORY);
	pszLog = (char *)(printMsg + 1);
	ptDump = (MemoryDump *)(pszLog + SStrLen(pszLog) + 1);
	pszPrefix = (char *)(ptDump + 1);
	if (ptDump->m_fReference)
		pbStart = ptDump->m_pbData;
	else
		pbStart = (const BYTE *)pszPrefix + SStrLen(pszPrefix) + 1;
	pFile = ErrorManagerOpenLog(pszLog, &nSlot);
	if (!pFile)
		return;
	SStrPrintf(szTime, sizeof(szTime), "%02d:%02d:%02d.%03d  ", printMsg->m_tTime.wHour, printMsg->m_tTime.wMinute, printMsg->m_tTime.wSecond, printMsg->m_tTime.wMilliseconds);
	SStrCopy(szBlank, "              ", sizeof(szBlank));
	pbData = pbStart;
	nBytes = ptDump->m_nBytes;
	fFirst = TRUE;
	while (nBytes > 0)
	{
		nOffset = pbData - pbStart;
		fprintf(pFile, ptDump->m_fRelative ? "%s%s%04X:" : "%s%s%08X:", fFirst ? szTime : szBlank, ptDump + 1, ptDump->m_fRelative ? nOffset : (int)ptDump->m_pbData + nOffset);
		fFirst = FALSE;
		nLine = (int)nBytes < 16 ? nBytes : 16;
		szLine[0] = 0;
		if (IsBadReadPtr(pbData, nLine))
			SStrCopy(szLine, "<unreadable>", 2147483647);
		else
		{
			for (i = 0; i < nLine; i++)
			{
				nLength = strlen(szLine);
				SStrPrintf(szLine + nLength, sizeof(szLine) - nLength, (i & 3) ? "%02X" : " %02X", pbData[i]);
			}
			if (ptDump->m_fText)
			{
				for (j = (16 - nLine) * 9 / 4 + 2; j; j--)
					SStrAppend(szLine, " ", sizeof(szLine));
				nLength = strlen(szLine);
				for (i = 0; i < nLine; i++)
				{
					c = pbData[i];
					szLine[nLength + i] = (c & 127) < ' ' ? '.' : c;
				}
				szLine[nLength + i] = 0;
			}
		}
		fprintf(pFile, "%s\n", szLine);
		pbData += nLine;
		nBytes -= nLine;
	}
}

void __fastcall LogManagerRotateLogs(void)
{
	WIN32_FIND_DATAA tFind;
	SYSTEMTIME tTime;
	char szDir[MAX_PATH];
	char szPath[MAX_PATH];
	char szFrom[MAX_PATH];
	char szTo[MAX_PATH];
	char szMask[MAX_PATH];
	HANDLE hFind;
	DWORD dwNow;
	BOOL fFork;
	int i;

	fFork = FALSE;
	szDir[0] = 0;
	dwNow = GetTickCount();
	for (i = 0; i < LOGMANAGER_FILES; i++)
	{
		if (sgpLogFile[i] && (dwNow - sgdwLogCreateTick[i] > 15000 || dwNow - sgdwLogUsed[i] > 5000 || fFork))
		{
			fclose(sgpLogFile[i]);
			sgpLogFile[i] = NULL;
		}
	}
	if (fFork)
	{
		GetLocalTime(&tTime);
		SStrPrintf(szPath, MAX_PATH, "%ss%02d%02d%02d-%02d%02d", szDir, tTime.wYear % 100, tTime.wMonth, tTime.wDay, tTime.wHour, tTime.wMinute);
		if (CreateDirectoryA(szPath, NULL))
		{
			SStrPrintf(szMask, MAX_PATH, "%sd2*.txt", szDir);
			hFind = FindFirstFileA(szMask, &tFind);
			if (hFind != INVALID_HANDLE_VALUE)
			{
				do
				{
					SStrPrintf(szFrom, MAX_PATH, "%s%s", szDir, tFind.cFileName);
					SStrPrintf(szTo, MAX_PATH, "%s\\%s", szPath, tFind.cFileName);
					MoveFileA(szFrom, szTo);
				} while (FindNextFileA(hFind, &tFind));
				FindClose(hFind);
			}
		}
	}
}

void __fastcall CleanBackupFile(const FILETIME *ptNow, const char *pszPath);

void __fastcall LogManagerCleanLogs(void)
{
	FILETIME tNow;
	SYSTEMTIME tTime;
	char szDir[MAX_PATH];
	WIN32_FIND_DATAA tFind;
	char szPath[MAX_PATH];
	char szMask[MAX_PATH];
	HANDLE hFind;

	if (sgdwLogCleanTick && GetTickCount() - sgdwLogCleanTick < 86400000)
		return;
	sgdwLogCleanTick = GetTickCount();
	sgtFileLock.Leave(TRUE);
	LogManagerCloseLogs();
	sgtFileLock.Enter(TRUE);
	GetLocalTime(&tTime);
	SystemTimeToFileTime(&tTime, &tNow);
	LogManagerCreateLogDir(szDir, sizeof(szDir));
	SStrPrintf(szMask, MAX_PATH, "%sd2*.txt", szDir);
	hFind = FindFirstFileA(szMask, &tFind);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			SStrPrintf(szPath, MAX_PATH, "%s%s", szDir, tFind.cFileName);
			CleanBackupFile(&tNow, szPath);
		} while (FindNextFileA(hFind, &tFind));
		FindClose(hFind);
	}
}

void __fastcall CleanBackupFile(const FILETIME *ptNow, const char *pszPath)
{
	int nYear;
	int nMonth;
	int nDay;
	FILETIME tFile;
	SYSTEMTIME tTime;
	int nOffset;

	nOffset = SStrLen(pszPath) - 10;
	if (nOffset <= 0)
		return;
	sscanf(pszPath + nOffset, "%2d%2d%2d", &nYear, &nMonth, &nDay);
	memset(&tTime, 0, sizeof(tTime));
	if (nYear > 90)
		tTime.wYear = nYear + 1900;
	else
		tTime.wYear = nYear + 2000;
	tTime.wMonth = nMonth;
	tTime.wDay = nDay;
	SystemTimeToFileTime(&tTime, &tFile);
	if (ptNow->dwHighDateTime >= tFile.dwHighDateTime && ptNow->dwHighDateTime - tFile.dwHighDateTime >= 1207)
	{
		ErrorManagerLogTo("", "CleanBackupFile: deleting %s", pszPath);
		DeleteFileA(pszPath);
	}
}
