#include "../D2game.h"
#include "D2Macros.h"
#include "Monster.h"
#include "MonsterRead.h"
#include "../UNIT/SUnit.h"
#include "MonsterChoose.h"
#include "MonsterSpawn.h"

BOOL __fastcall MonsterHasRoom(int nClass, GAMEROOM *hRoom, int nX, int nY, BOOL fOwnPlaceFree)
{
	GAMEROOM *hRoomAt;
	int nPX;
	int nPY;

	switch (MonStatsCheckClass(MonStatsGetBaseClass(nClass)))
	{
	case 206:
		nPY = nY + 3;
		hRoomAt = RoomFindAt(hRoom, nX, nPY);
		if (!hRoomAt)
			return FALSE;
		if (CollisnTestSize(hRoomAt, nX, nPY, 2, 15361))
			return FALSE;
		break;
	case 228:
		nPY = nY + 2;
		hRoomAt = RoomFindAt(hRoom, nX, nPY);
		if (!hRoomAt)
			return FALSE;
		if (CollisnTestSize(hRoomAt, nX, nPY, 2, 15361))
			return FALSE;
		break;
	case 334:
		nPX = nX - 2;
		nPY = nY - 2;
		hRoomAt = RoomFindAt(hRoom, nPX, nPY);
		if (!hRoomAt)
			return FALSE;
		if (CollisnTestSize(hRoomAt, nPX, nPY, 2, 448))
			return FALSE;
		break;
	case 298:
		if (fOwnPlaceFree)
			break;
		hRoomAt = RoomFindAt(hRoom, nX, nY);
		if (!hRoomAt)
			return FALSE;
		if (CollisnTestSize(hRoomAt, nX, nY, 2, 15361))
			return FALSE;
		break;
	case 528:
		nPX = nX + 2;
		nPY = nY + 4;
		hRoomAt = RoomFindAt(hRoom, nPX, nPY);
		if (!hRoomAt)
			return FALSE;
		if (CollisnTestSize(hRoomAt, nPX, nPY, 2, 15361))
			return FALSE;
		break;
	}
	return TRUE;
}

BOOL __fastcall MonsterCanUseSkill(GAME *ptGame, UNIT *hUnit, int nKind, UNIT *hTarget, int nX, int nY)
{
	SKILLSTXT *ptSkill;
	GAMEROOM *hRoomAt;
	POINT tPoint;
	DWORD dwPath;
	int nUnitX;
	int nUnitY;
	int nTargetX;
	int nTargetY;

	ptSkill = SkillsGetRec(nKind);
	if (ptSkill == NULL)
		return FALSE;
	if (nKind == 167)
		return FALSE;
	if (ptSkill->abFlags[4] & gdwBitMasks[0])
	{
		if (!hTarget)
			return FALSE;
		if (!UnitReadFlag0(hTarget, 2))
			return FALSE;
		dwPath = PathGetCollisionPatternByUnit(hTarget);
		return !CollisnTestPatternAny(UnitGetPathRoom(hTarget), UnitReadX(hTarget), UnitReadY(hTarget), dwPath, 15361);
	}
	if (nKind == 164)
		return hTarget != NULL;
	if (ptSkill->srvdofunc == 77 || ptSkill->srvdofunc == 78)
	{
		int nFromX, nFromY;

		if (!hTarget)
			return FALSE;
		if (MonsterUnitTestFieldC(hUnit))
			return FALSE;
		nFromX = UnitReadX(hUnit);
		nFromY = UnitReadY(hUnit);
		nTargetX = UnitReadX(hTarget);
		nTargetY = UnitReadY(hTarget);
		nTargetX = 2 * nTargetX - nFromX;
		nTargetY = 2 * nTargetY - nFromY;
		tPoint.x = nTargetX;
		tPoint.y = nTargetY;
		hRoomAt = CollisnFindSpawnPointNear(UnitGetPathRoom(hUnit), &tPoint, UnitGetSizeX(hUnit), 15361, 0);
		if (!hRoomAt)
			return FALSE;
		if (DungeonRoomIsTown(hRoomAt))
			return FALSE;
		if (CollisnTestPatternAny(hRoomAt, nTargetX, nTargetY, PathGetCollisionPatternByUnit(hUnit), 15361)) return FALSE;
		return SkillsAddFieldA(nFromX, nFromY, nTargetX, nTargetY, hRoomAt, 3073) != 0;
	}
	if (nKind == 199)
		return MonsterSpawnFormationAt(ptGame, UnitGetPathRoom(hTarget), 0, 0, hTarget, 340, 1);
	if (nKind == 184)
	{
		if (!hUnit)
			return FALSE;
		hRoomAt = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
		if (!hRoomAt)
			return FALSE;
		if (DungeonRoomIsTown(hRoomAt))
			return FALSE;
		if (CollisnTestPatternAny(hRoomAt, nX, nY, PathGetCollisionPatternByUnit(hUnit), 15361))
			return FALSE;
		nUnitX = UnitReadX(hUnit);
		nUnitY = UnitReadY(hUnit);
		return SkillsAddFieldA(nUnitX, nUnitY, nX, nY, hRoomAt, 3073) != 0;
	}
	if (ptSkill->srvdofunc == 67)
	{
		if (!hUnit)
			return FALSE;
		hRoomAt = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
		if (!hRoomAt)
			return FALSE;
		if (DungeonRoomIsTown(hRoomAt))
			return FALSE;
		nUnitX = UnitReadX(hUnit);
		nUnitY = UnitReadY(hUnit);
		return SkillsAddFieldA(nUnitX, nUnitY, nX, nY, hRoomAt, 3073) != 0;
	}
	if (nKind == 203)
	{
		if (!hUnit)
			return FALSE;
		hRoomAt = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
		if (!hRoomAt)
			return FALSE;
		if (DungeonRoomIsTown(hRoomAt))
			return FALSE;
		nUnitX = UnitReadX(hUnit);
		nUnitY = UnitReadY(hUnit);
		return SkillsAddFieldA(nUnitX, nUnitY, nX, nY, hRoomAt, 2053) != 0;
	}
	return TRUE;
}

int __fastcall MonsterGetSpawnMode(UNIT *hUnit, int nSkill)
{
	MONSTATS2TXT *ptStats2;

	if (nSkill == 0 || hUnit == NULL)
		return 1;
	ptStats2 = MonStats2GetRec(UnitGetClass(hUnit));
	if (ptStats2 == NULL)
		return 1;
	if ((WORD)ptStats2->ResurrectSkill > 0 && (WORD)ptStats2->ResurrectSkill < sgptDataTables->nNumSkills)
		UnitSetSkillThirdCached(hUnit, SkillsFindByKeyAnyItem(hUnit, (WORD)ptStats2->ResurrectSkill));
	if ((BYTE)ptStats2->ResurrectMode < 16)
		return (BYTE)ptStats2->ResurrectMode;
	return 1;
}
