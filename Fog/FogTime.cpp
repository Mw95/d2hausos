#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\Fog\\Src\\System\\system.cpp"
#include "FogLocal.h"
#include <time.h>
#include "FogLocalAsync.h"
#include <string.h>
#include "ErrorManager.h"
#include "mem.h"
#include "D2Macros.h"

union FOGTIME
{
	struct
	{
		DWORD dwTime;
		DWORD dwTick;
	};
	__int64 qwPair;
};

static CRITICAL_SECTION sgtTimeLock = {0};
static FOGTIME sgtTime = {0};

void __fastcall OsInterlockedWrite(FOGTIME *ptDst, const FOGTIME *ptSrc);
void __fastcall OsInterlockedRead(FOGTIME *ptDst, const FOGTIME *ptSrc);

void __fastcall AsyncDataTimeInit(void)
{
	FOGTIME tRead;
	FOGTIME tTest;
	FOGTIME tValue;
	FOGTIME tNow;

	InitializeCriticalSection(&sgtTimeLock);
	tTest.dwTime = 0;
	tTest.dwTick = 0;
	tValue.dwTime = 666;
	tValue.dwTick = 0;
	tRead.dwTime = 0xffffffff;
	tRead.dwTick = 0xffffffff;
	OsInterlockedWrite(&tTest, &tValue);
	OsInterlockedRead(&tRead, &tTest);
	if (tRead.dwTime != 666 || tRead.dwTick)
	{
#line 60
		D2ASSERT(!"OsInterlockedRead/OsInterlockedWrite failed!");
	}
	tNow.dwTime = (DWORD)time(NULL);
	tNow.dwTick = GetTickCount();
	OsInterlockedWrite(&sgtTime, &tNow);
}

void __fastcall AsyncDataTimeShutdown(void)
{
#line 78
	FOG_ENTER_CRITICAL_SECTION(&sgtTimeLock);
	DeleteCriticalSection(&sgtTimeLock);
}

DWORD __cdecl AsyncDataGetTime(void)
{
	DWORD dwTick;
	FOGTIME tTime;
	FOGTIME tNow;
	int nPriority;

	dwTick = GetTickCount();
	OsInterlockedRead(&tTime, &sgtTime);
	if (dwTick - tTime.dwTick > 30000)
	{
		nPriority = GetThreadPriority(GetCurrentThread());
		if (nPriority != THREAD_PRIORITY_ERROR_RETURN)
			SetThreadPriority(GetCurrentThread(), nPriority);
		tNow.dwTime = (DWORD)time(NULL);
		tNow.dwTick = GetTickCount();
		OsInterlockedWrite(&sgtTime, &tNow);
	}
	return tTime.dwTime + (dwTick - tTime.dwTick) / 1000;
}

__declspec(naked) void __fastcall OsInterlockedWrite(FOGTIME *ptDst, const FOGTIME *ptSrc)
{
	__asm
	{
		push ebx
		push edi
		mov edi, ecx
		mov ebx, [edx]
		mov ecx, [edx + 4]
		mov eax, [edi]
		mov edx, [edi + 4]
again:
		lock cmpxchg8b qword ptr [edi]
		jnz again
		pop edi
		pop ebx
		ret
	}
}

__declspec(naked) void __fastcall OsInterlockedRead(FOGTIME *ptDst, const FOGTIME *ptSrc)
{
	__asm
	{
		push ebx
		push esi
		mov esi, edx
		mov eax, ebx
		mov edx, ecx
		lock cmpxchg8b qword ptr [esi]
		mov [ecx], eax
		mov [ecx + 4], edx
		pop esi
		pop ebx
		ret
	}
}
