#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Monsters\\MonsterKillsLog.cpp"
#include "../D2Common.h"
#include "Fog.h"

void __stdcall MonsterKillsLogSetFlags(DWORD dwPlayer, int eType)
{
}

void __stdcall MonsterKillsLogIncrement(DWORD dwPlayer, int eType)
{
}

DWORD __stdcall MonsterKillsLogGetCount(DWORD dwPlayer, int eType)
{
	return 0;
}

BOOL __stdcall MonsterKillsLogTestFlags(DWORD dwPlayer, int eType)
{
	return FALSE;
}

void __stdcall MonsterKillsLogClearRecord(HUNIT hPlayer)
{
}

void __fastcall MonsterKillsLogFreePlayer(HUNIT hUnit)
{
}
