#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\RANDOM\\Random.cpp"
#include <time.h>
#include "../D2Common.h"
#include "Macros.h"

#define SEED_CARRY 666

DWORD __fastcall SeedInvent(DWORD nSalt)
{
	return ((nSalt + time(NULL) + GetTickCount()) * 793315989 - 775096599) & 2147483647;
}

void __fastcall SeedInit(D2SEED *ptSeed)
{
	ptSeed->dwLow = 1;
	ptSeed->dwHigh = SEED_CARRY;
}

void __fastcall SeedSet(D2SEED *ptSeed, DWORD dwSeed)
{
	ptSeed->dwLow = dwSeed;
	ptSeed->dwHigh = SEED_CARRY;
}

DWORD __fastcall SeedGetLow(D2SEED *ptSeed)
{
	return ptSeed->dwLow;
}

void __fastcall SeedSetState(D2SEED *ptSeed, DWORD dwLow, DWORD dwHigh)
{
	ptSeed->dwLow = dwLow;
	ptSeed->dwHigh = dwHigh;
}

void __fastcall SeedGetState(D2SEED *ptSeed, DWORD *pdwLow, DWORD *pdwHigh)
{
	*pdwLow = ptSeed->dwLow;
	*pdwHigh = ptSeed->dwHigh;
}

DWORD __fastcall SeedGetHigh(D2SEED *ptSeed)
{
	return ptSeed->dwHigh;
}

void __fastcall SeedNothing(void)
{
}
