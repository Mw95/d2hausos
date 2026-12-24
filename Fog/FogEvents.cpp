#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\Fog\\Src\\FogEvents.cpp"
#include "FogLocal.h"
#include <string.h>
#include "Storm.h"
#include "FogStormTpl.h"
#include "D2Macros.h"

/* STAND-IN: dead object: a file without a part in the image: its exports are gone and the linker drops all of it; the runtime members and the Rich counts show that it was linked. New in 1.09d (the file name is in the image, all other names are ours): a scheduler. FogEventsAdd has a function called after
   a delay, on the scheduler's own thread, and its argument (a Storm allocation) freed afterwards. The caller makes the one
   object and deletes it (in 1.09d exports #10232 and #10231). No module of 1.09d used it. */

void __cdecl ErrorManagerLogTo(const char *pszLog, const char *pszFormat, ...);

typedef void(__fastcall *FOGEVENTPROC)(void *pParam);

struct FOGEVENT
{
	TSTimerPriority<FOGEVENT> m_tTimer;
	FOGEVENTPROC m_pfnEvent;
	void *m_pParam;

	void *__cdecl operator new(size_t nBytes, const char *pszFile, int nLine) { return SMemAlloc(nBytes, pszFile, nLine, 0); }
	void __cdecl operator delete(void *pMemory) { SMemFree(pMemory, "delete", -1, 0); }
	void __cdecl operator delete(void *pMemory, const char *pszFile, int nLine) { SMemFree(pMemory, pszFile, nLine, 0); }
};

struct FOGEVENTS
{
	TSPriorityQueue<FOGEVENT> m_tQueue;
	CCritSect m_tLock;
	BOOL m_fPaused;
	DWORD m_dwPauseValue;
	BOOL m_fStop;
	BOOL m_fStopped;
	HANDLE m_hEvent;
	HANDLE m_hThread;
	DWORD m_dwThreadId;

	FOGEVENTS();
	~FOGEVENTS();
	BOOL Add(DWORD dwDelay, FOGEVENTPROC pfnEvent, void *pParam);
	DWORD Run(void *pParam);
};

static FOGEVENTS *sgptEvents;

static DWORD WINAPI FogEventsThread(LPVOID pParam);

FOGEVENTS::FOGEVENTS()
{
	sgptEvents = this;
	m_fPaused = FALSE;
	m_dwPauseValue = 0;
	m_fStop = FALSE;
	m_fStopped = FALSE;
	m_hEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
	m_hThread = CreateThread(NULL, 0, FogEventsThread, NULL, 0, &m_dwThreadId);
}

FOGEVENTS::~FOGEVENTS()
{
	m_fStop = TRUE;
	m_fPaused = TRUE;
	SetEvent(m_hEvent);
	m_tLock.Enter(TRUE);
	m_tQueue.Clear();
	m_tLock.Enter(TRUE);
	while (!m_fStopped)
		Sleep(10);
	sgptEvents = NULL;
}

void __fastcall FogEventsPause(BOOL fPaused, DWORD dwValue)
{
	sgptEvents->m_fPaused = fPaused;
	sgptEvents->m_dwPauseValue = dwValue;
	SetEvent(sgptEvents->m_hEvent);
}

BOOL __fastcall FogEventsAdd(DWORD dwDelay, FOGEVENTPROC pfnEvent, void *pParam)
{
	if (sgptEvents)
		return sgptEvents->Add(dwDelay, pfnEvent, pParam);
	return -1;
}

BOOL FOGEVENTS::Add(DWORD dwDelay, FOGEVENTPROC pfnEvent, void *pParam)
{
	FOGEVENT *ptEvent;

#line 106
	ptEvent = new (D2_THIS_FILE, __LINE__) FOGEVENT;
	ptEvent->m_pParam = pParam;
	ptEvent->m_pfnEvent = pfnEvent;
	ptEvent->m_tTimer.Set(GetTickCount() + dwDelay);
	m_tLock.Enter(TRUE);
	m_tQueue.Enqueue(ptEvent);
	SetEvent(m_hEvent);
	m_tLock.Leave(TRUE);
	return TRUE;
}

DWORD FOGEVENTS::Run(void *pParam)
{
	FOGEVENT *ptEvent;
	DWORD dwNow;
	int nWait;

	while (!m_fStop)
	{
		dwNow = GetTickCount();
		nWait = INFINITE;
		if (!m_fPaused)
		{
			m_tLock.Enter(TRUE);
			if (m_tQueue.Count() > 0)
			{
				nWait = m_tQueue.Head()->m_tTimer.m_val - dwNow;
				if (nWait < 0)
					nWait = 0;
			}
			m_tLock.Leave(TRUE);
		}
		if ((DWORD)nWait > 0)
		{
			if (WaitForSingleObject(m_hEvent, nWait) == WAIT_FAILED)
				ErrorManagerLogTo("ERR", "[_sched] WaitForSingleObject failed with %d", GetLastError());
		}
		else
		{
			m_tLock.Enter(TRUE);
			ptEvent = m_tQueue.Dequeue();
			m_tLock.Leave(TRUE);
			ptEvent->m_pfnEvent(ptEvent->m_pParam);
#line 168
			SMemFree(ptEvent->m_pParam, D2_THIS_FILE, __LINE__, 0);
			delete ptEvent;
		}
	}
	m_fStopped = TRUE;
	return 0;
}

static DWORD WINAPI FogEventsThread(LPVOID pParam)
{
	if (sgptEvents)
		return sgptEvents->Run(pParam);
	return 0;
}
