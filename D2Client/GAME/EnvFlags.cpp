#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\EnvFlags.cpp"
#include "D2Client.h"

DWORD sgdwEnvFlags = 4;
DWORD sgdwEnvClass = 1;
DWORD sgdw100f644c = 3;

#line 48
DWORD __fastcall EnvTestFlagsTenthBit(void)
{
	return sgdwEnvFlags & 512;
}

#line 38
DWORD __fastcall EnvTestFlagsSeventhBit(void)
{
	return sgdwEnvFlags & 64;
}

#line 8
DWORD __fastcall EnvTestFlagsSecondBit(void)
{
	if (sgdwEnvFlags & 2)
		return TRUE;
	return FALSE;
}

#line 33
DWORD __fastcall EnvGetUnwrittenDword(void)
{
	return sgdw100f644c;
}

#line 15
DWORD __fastcall EnvGetFlags(void)
{
	return sgdwEnvFlags;
}

void __fastcall EnvSetFlags(DWORD dwValue)
{
	sgdwEnvFlags = dwValue;
}

void __fastcall EnvSetFlagsFirstBitInverted(DWORD dwArg)
{
	if (dwArg)
		sgdwEnvFlags &= ~1u;
	else
		sgdwEnvFlags |= 1;
}

#line 43
DWORD __fastcall EnvTestFlagsEighthBit(void)
{
	return sgdwEnvFlags & 128;
}

#line 38

#line 48

#line 53
void __fastcall EnvSetClass(DWORD dwArg)
{
	sgdwEnvClass = dwArg;
}

DWORD __fastcall EnvGetClass(void)
{
	return sgdwEnvClass;
}

#line 33

#line 63
BOOL __fastcall EnvTestFlagsNinthBit(void)
{
	return (sgdwEnvFlags >> 8) & 1;
}
