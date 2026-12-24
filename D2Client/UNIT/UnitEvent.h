#ifndef UNITEVENT_H
#define UNITEVENT_H
struct UNITEVENT;
typedef int (__fastcall *PFNUNITEVENT)(int nEvent, UNIT *ptUnit, UNIT *ptOther, DWORD dwArg, DWORD dwArg1, DWORD dwArg2);

struct UNITEVENT
{
	int			nEvent;
	DWORD		dwType;
	DWORD		dwState;
	DWORD		dwArg1;
	DWORD		dwArg2;
	PFNUNITEVENT	pfnCallback;
	UNITEVENT	*ptPrev;
	UNITEVENT	*ptNext;
};

void __fastcall UnitEventFreeAll(UNIT *ptUnit);
UNITEVENT *__fastcall UnitEventAdd(UNIT *ptUnit, int nEvent, DWORD dwArg1, DWORD dwArg2, PFNUNITEVENT pfnCallback, DWORD dwType, DWORD dwState);
void __fastcall UnitEventFree(UNIT *ptUnit, DWORD dwType, DWORD dwState);
int __fastcall UnitEventRun(int nEvent, UNIT *ptUnit, UNIT *ptOther, DWORD dwArg);
#endif
