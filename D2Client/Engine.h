/* The statement logic of UnitGetShownType, UnitGetShownMode, UnitGetShownClass and UnitGetShownInventory follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#ifndef CLIENT_ENGINE_H
#define CLIENT_ENGINE_H
#define ENGINE_H_FILE	"..\\D2Client/Engine.h"
#define UNITFLAG_SHAPED	8

struct GFXMONSLOT
{
	short nClass;
	BYTE bUnobserved2;
	BYTE bTotalVariations;
	BYTE abVariations[3][16];
};

#ifdef UnitTestFlags_IN_FILE
__inline BOOL __fastcall UnitTestFlags(UNIT *ptUnit, DWORD dwMask);
#else
__inline BOOL __fastcall UnitTestFlags(UNIT *ptUnit, DWORD dwMask)
{
	if (!ptUnit)
		return FALSE;
	else
		return (ptUnit->dwFlags & dwMask) != 0;
}
#endif

static __inline DWORD EngineReadType(UNIT *ptUnit)
{
	DWORD eType = 6;

	if (ptUnit)
		eType = UnitGetType(ptUnit);
	return eType;
}

static __inline int EngineReadClassId(UNIT *ptUnit)
{
	if (!ptUnit)
		return -1;
	return UnitGetClass(ptUnit);
}

static __inline DWORD UnitGetShownType(UNIT *ptUnit)
{
	DWORD eType;
	int nClassId;
	int nMode;

	if (!UnitTestFlags(ptUnit, UNITFLAG_SHAPED))
		return UnitGetType(ptUnit);
	eType = EngineReadType(ptUnit);
	nClassId = EngineReadClassId(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, ENGINE_H_FILE, 242);
	return eType;
}

static __inline int UnitGetShownMode(UNIT *ptUnit)
{
	DWORD eType;
	DWORD dwClassId;
	DWORD dwMode;

	if (!UnitTestFlags(ptUnit, UNITFLAG_SHAPED))
		return UnitGetAnimMode(ptUnit);
	eType = EngineReadType(ptUnit);
	dwClassId = EngineReadClassId(ptUnit);
	dwMode = UnitGetAnimMode(ptUnit);
	SkillsClearFlagIfMatched(ptUnit, &eType, (int *)&dwClassId, (int *)&dwMode, ENGINE_H_FILE, 260);	/* FIT: inline size, the DWORD locals: GfxUnitLoadCofNode */
	return dwMode;
}

void __fastcall GFXUTILUnitFindFrame(UNIT *ptUnit, DWORD eType, int nClassId, int nMode, DWORD *pdwDirection, DWORD *pdwFrame, DWORD *pdwNumDirections, DWORD dwDirections, BOOL fConvertDirection);

template <class T> struct UNITSHOWN
{
	static int __fastcall GetClass(T ptUnit)
	{
		DWORD eType;
		int nClassId;
		int nMode;

		if (!UnitTestFlags(ptUnit, UNITFLAG_SHAPED))
			return UnitGetClass(ptUnit);
		eType = EngineReadType(ptUnit);
		nClassId = EngineReadClassId(ptUnit);
		nMode = UnitGetAnimMode(ptUnit);
		SkillsClearFlagIfMatched(ptUnit, &eType, &nClassId, &nMode, ENGINE_H_FILE, 278);
		return nClassId;
	}

	static INVENTORY *__fastcall GetInventory(T ptUnit, BOOL *pfOwner)
	{
		UNIT *ptOwner;

		if (UnitTestFlags(ptUnit, UNITFLAG_SHAPED) && StatsUnitTestStateFlag(ptUnit, 37))
		{
			ptOwner = UnitFindReferenced(ptUnit);
			if (ptOwner)
			{
				if (pfOwner)
					*pfOwner = TRUE;
				return ptOwner->ptInventory;
			}
			else
			{
				if (pfOwner)
					*pfOwner = FALSE;
				return ptUnit->ptInventory;
			}
		}
		if (pfOwner)
			*pfOwner = FALSE;
		return ptUnit->ptInventory;
	}
};

#define UnitGetShownClass(ptUnit) UNITSHOWN<UNIT *>::GetClass((UNIT *)(ptUnit))
#define UnitGetShownInventory(ptUnit, pfOwner) UNITSHOWN<UNIT *>::GetInventory((UNIT *)(ptUnit), (pfOwner))
#endif
