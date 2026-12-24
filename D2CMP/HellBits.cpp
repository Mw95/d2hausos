#include <windows.h>
#include "D2Cmp.h"

DWORD __cdecl GetFirstBit(DWORD dwValue)
{
	DWORD dwBit;

	if (!dwValue)
		return 0;
	__asm
	{
		bsf eax, dwValue
		inc eax
		mov dwBit, eax
	}
	return dwBit;
}
