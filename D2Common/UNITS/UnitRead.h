#ifndef MATCH_UNITREAD_H
#define MATCH_UNITREAD_H

static __inline int UnitGetType(PTUNIT ptUnit)
{
	if (ptUnit == NULL)
		return 6;
	return ptUnit->eType;
}

static __inline DWORD UnitGetId(PTUNIT ptUnit)
{
	if (ptUnit == NULL)
		return -1;
	return ptUnit->dwId;
}

static __inline int UnitGetClass(PTUNIT ptUnit)
{
	if (ptUnit == NULL)
		return -1;
	return ptUnit->dwClassId;
}

#endif
