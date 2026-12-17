#include "FogLocal.h"
#include <time.h>
#include "FogLocalAsync.h"
#include <string.h>
#include "ErrorManager.h"
#include "mem.h"

static CRITICAL_SECTION sgtTimeLock = {0};
static DWORD sgdwTime = 0;
static DWORD sgdwTimeTick = 0;

void __fastcall AsyncDataTimeInit(void)
{
	InitializeCriticalSection(&sgtTimeLock);
	sgdwTime = (DWORD)time(NULL);
	sgdwTimeTick = GetTickCount();
}

void __fastcall AsyncDataTimeShutdown(void)
{
	FOG_ENTER_CRITICAL_SECTION(&sgtTimeLock);
	DeleteCriticalSection(&sgtTimeLock);
}

DWORD __cdecl AsyncDataGetTime(void)
{
	DWORD dwTick;

	dwTick = GetTickCount();
	if (dwTick - sgdwTimeTick > 2147483647)
	{
		FOG_ENTER_CRITICAL_SECTION(&sgtTimeLock);
		sgdwTime = (DWORD)time(NULL);
		sgdwTimeTick = dwTick;
		LeaveCriticalSection(&sgtTimeLock);
	}
	return sgdwTime + (dwTick - sgdwTimeTick) / 1000;
}
