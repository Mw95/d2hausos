#ifndef MATCH_D2THISCALL_H
#define MATCH_D2THISCALL_H

#include <windows.h>

struct D2THISCALL
{
	DWORD D2CommonOrdinal10098(DWORD);
	DWORD D2CommonOrdinal10340(DWORD);
	DWORD D2CommonOrdinal10341(DWORD);
	DWORD D2CommonOrdinal10345(DWORD, DWORD, DWORD, DWORD);
	DWORD D2CommonOrdinal10940(DWORD, DWORD);
	DWORD D2CommonOrdinal10818();
	DWORD D2LangOrdinal10014(DWORD);
	DWORD D2LangOrdinal10015(DWORD);
	DWORD D2LangOrdinal10048(DWORD);
	DWORD D2LangOrdinal10050(DWORD);
	DWORD D2soundOrdinal10017(float, float, float);
	DWORD D2soundOrdinal10021(float);
	DWORD D2soundOrdinal10022(float);
	DWORD D2soundOrdinal10062();
	DWORD FogOrdinal10041();
	DWORD FogOrdinal10042();
	DWORD FogOrdinal10072();
};

#endif
