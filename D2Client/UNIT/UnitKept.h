#ifndef UNITKEPT_H
#define UNITKEPT_H

static __inline PLRINFO *PlayerGetInfo(UNIT *ptUnit)
{
	return UnitGetType(ptUnit) == UNIT_PLAYER ? (PLRINFO *)ptUnit->pTypeData : NULL;
}

int __fastcall PlayerGetKept(UNIT *ptUnit);

DWORD __fastcall PlayerGetKeptType(UNIT *ptUnit);

DWORD __fastcall PlayerGetKeptId(UNIT *ptUnit);

void __fastcall PlayerSetKept(int nCmd, UNIT *ptUnit, DWORD eType, DWORD dwId);

#ifdef PlayerClearKept_IN_FILE
__inline void __fastcall PlayerClearKept(UNIT *ptUnit);
#else
__inline void __fastcall PlayerClearKept(UNIT *ptUnit)
{
	int eType;
	PLRINFO *ptInfo;

	if (ptUnit == NULL)
		return;
	eType = UnitGetType(ptUnit);
	if (eType != UNIT_PLAYER)
		return;
	ptInfo = (PLRINFO *)ptUnit->pTypeData;
	if (ptInfo == NULL)
		return;
	((PLRINFO *)ptUnit->pTypeData)->dwKeptCmdPending = 0;
	((PLRINFO *)ptUnit->pTypeData)->nKeptCmd = 0;
	((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetType = 0;
	((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetId = 0;
}
#endif
#endif
