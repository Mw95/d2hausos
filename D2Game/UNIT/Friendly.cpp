#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\UNIT\\Friendly.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "Friendly.h"
#include "PlayerList.h"

BOOL __fastcall FriendlyClearHostile(GAME *ptGame  , UNIT *hPlayer , UNIT *hUnit)
{
#line 21
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
	PlayerListAdd(ptGame, hPlayer, hUnit);
	PlayerListSetFlag(ptGame, hPlayer, hUnit, 8, 0);
	return TRUE;
}

void __fastcall FriendlySetHostile(GAME *ptGame  , UNIT *hPlayer , UNIT *hUnit)
{
#line 36
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
	PlayerListAdd(ptGame, hPlayer, hUnit);
	PlayerListSetFlag(ptGame, hPlayer, hUnit, 8, 1);
}

BOOL __fastcall FriendlyTestFriends(GAME *ptGame, UNIT *hUnit, UNIT *hOther)
{
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		return !PlayerListTestFlag(hUnit, hOther, 8);
	case UNIT_MONSTER:
		switch (UnitGetType(hOther))
		{
		case UNIT_PLAYER:
			return !PlayerListTestFlag(hOther, hUnit, 8);
		case UNIT_MONSTER:
			return StatsUnitsTestSameAlignment(hUnit, hOther);
		}
		break;
	}
	return FALSE;
}

DWORD PLACEHOLDER_UnreferencedData_6fd55b90[2];   /* STAND-IN: size guess: 1.07 and 1.10 (0x6fd4dc38) have 8 unreferenced .bss bytes between QUESTS.obj and SUnit.obj; size and file guessed (any object act1 .. PlayerList) */
