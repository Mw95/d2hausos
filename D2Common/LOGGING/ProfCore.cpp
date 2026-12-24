#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Logging\\ProfCore.cpp"
#include "../D2Common.h"
#include "Macros.h"

PROFZONE sgatProfZones[NUM_PROF_ZONES] =
	{
		{"Sample"},
		{"Server Loop"},
		{"Server Display"},
		{"Srv Process All Games"},
		{"-Srv Process Game"},
		{"-Srv Update Clients"},
		{"--Srv Process Units"},
		{"---Srv Player Do Mode"},
		{"---Srv Monster Do Mode"},
		{"----Srv Monster Awake"},
		{"----Srv Monster Run AI"},
		{"---Com Stats Calc All Outer"},
		{"----Com Stats Calc All Inner"},
		{"----Com Stats Calc All Test"},
		{"Srv Send All Msgs"},
		{"-Srv Send Client Packets"},
		{"Srv Process Msgs"},
		{"-Process Sys Message"},
		{"--Srv Join Game"},
		{"-Process Client Message"},
		{"--Srv Player Process Msg"},
		{"Com Find Path"},
		{"Com Path Step"},
};

void __fastcall ProfZoneAccumulate(int nZoneIndex, unsigned __int64 qwStart)
{
	LARGE_INTEGER tNow;

	QueryPerformanceCounter(&tNow);
	sgatProfZones[nZoneIndex].qwTime += tNow.QuadPart - (__int64)qwStart;
	sgatProfZones[nZoneIndex].nCount++;
}

void __fastcall ProfDump(void)
{
	LARGE_INTEGER tFreq;
	int i;

	QueryPerformanceFrequency(&tFreq);
	LoggingWrite(1, 2, 1, 524288, "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Logging\\ProfCore.cpp", 78, "PROFILING DUMP FREQUENCY %d:\n", tFreq.LowPart, tFreq.HighPart);
	for (i = 0; i < NUM_PROF_ZONES; i++)
	{
		LoggingWrite(1, 2, 1, 524288, "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Logging\\ProfCore.cpp", 84, "FUNCTION: %30s, TIME %12d, COUNT %5d", sgatProfZones[i].szName, (int)sgatProfZones[i].qwTime, sgatProfZones[i].nCount);
	}
}

void __fastcall ProfDumpAndReset(void)
{
	LARGE_INTEGER tFreq;
	int i;

	QueryPerformanceFrequency(&tFreq);
	LoggingWrite(1, 2, 1, 524288, "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Logging\\ProfCore.cpp", 78, "PROFILING DUMP FREQUENCY %d:\n", tFreq.LowPart, tFreq.HighPart);
	for (i = 0; i < NUM_PROF_ZONES; i++)
	{
		LoggingWrite(1, 2, 1, 524288, "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Logging\\ProfCore.cpp", 84, "FUNCTION: %30s, TIME %12d, COUNT %5d", sgatProfZones[i].szName, (int)sgatProfZones[i].qwTime, sgatProfZones[i].nCount);
	}
	for (i = 0; i < NUM_PROF_ZONES; i++)
	{
		sgatProfZones[i].qwTime = 0;
		sgatProfZones[i].nCount = 0;
	}
}
