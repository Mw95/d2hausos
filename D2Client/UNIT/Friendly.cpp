#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\Friendly.cpp"
#include "D2Client.h"
#include "D2Macros.h"

void __fastcall FriendlyNothingSecond(void);
void __stdcall FriendlyNothingThird(DWORD dwUnused1);
BOOL __fastcall FriendlyAddNeutralPair(UNIT *hPlayer, UNIT *ptUnit);
void __fastcall FriendlyAddHostilePair(UNIT *hPlayer, UNIT *ptUnit);
BOOL __fastcall FriendlyTestUnitsFriendly(UNIT *ptUnit, UNIT *ptOther);

WORD __fastcall FriendlyGetUnitParty(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_PLAYER)
		return RosterGetUnitParty(ptUnit);
	return 65535;
}

void __fastcall FriendlyNothing(void)
{
}

void __fastcall FriendlyNothingSecond(void)
{
}

void __stdcall FriendlyNothingThird(DWORD dwUnused1)
{
}

void __fastcall FriendlyNothingFourth(DWORD dwUnit, DWORD dwTarget)
{
}

BOOL __fastcall FriendlyAddNeutralPair(UNIT *hPlayer, UNIT *ptUnit)	/* FIT: that this and the next two still exist: only 1.06b's image has them */
{
	DWORD dwId;
	DWORD dwUnitId;

#line 24
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
	dwId = hPlayer->dwId;
	dwUnitId = ptUnit->dwId;
	PlayerListAddPlayer(dwId, dwUnitId);
	PlayerListSetFlags(dwId, dwUnitId, 8, 0);
	return TRUE;
}

void __fastcall FriendlyAddHostilePair(UNIT *hPlayer, UNIT *ptUnit)
{
	DWORD dwId;
	DWORD dwUnitId;

#line 44
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
	dwId = hPlayer->dwId;
	dwUnitId = ptUnit->dwId;
	PlayerListAddPlayer(dwId, dwUnitId);
	PlayerListSetFlags(dwId, dwUnitId, 8, 1);
}

BOOL __fastcall FriendlyTestUnitsFriendly(UNIT *ptUnit, UNIT *ptOther)
{
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		return !PlayerListGetFlagsMasked(ptUnit->dwId, ptOther->dwId, 8);
	case UNIT_MONSTER:
		switch (ptOther->eType)
		{
		case UNIT_PLAYER:
			return !PlayerListGetFlagsMasked(ptOther->dwId, ptUnit->dwId, 8);
		case UNIT_MONSTER:
			return StatsUnitsTestSameAlignment(ptUnit, ptOther);
		}
		break;
	}
	return FALSE;
}
