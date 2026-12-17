#ifndef MATCH_D2THISCALL_H
#define MATCH_D2THISCALL_H

#include <windows.h>

struct D2THISCALL
{
	DWORD D2CommonOrdinal10099(DWORD);
	DWORD D2CommonOrdinal10345(DWORD);
	DWORD D2CommonOrdinal10346(DWORD);
	DWORD D2CommonOrdinal10350(DWORD, DWORD, DWORD, DWORD);
	DWORD D2CommonOrdinal11057(DWORD, DWORD);
	DWORD D2CommonOrdinal10917();
	DWORD D2LangOrdinal10014(DWORD);
	DWORD D2LangOrdinal10015(DWORD);
	DWORD D2LangOrdinal10048(DWORD);
	DWORD D2LangOrdinal10050(DWORD);
	DWORD D2soundOrdinal10017(float, float, float);
	DWORD D2soundOrdinal10021(float);
	DWORD D2soundOrdinal10022(float);
	DWORD D2soundOrdinal10062();
	DWORD FogOrdinal10062();
	DWORD FogOrdinal10063();
	DWORD FogOrdinal10097();
};

#endif
