/* The statement logic of the functions that came from MonsterRegion.cpp follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "MonsterRead.h"
#include "MonsterEval.h"
#include "MonsterUnique.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a4q2.h"
#include "../UNIT/SUnit.h"
#include "MonsterChoose.h"

struct LEVELWARPS
{
 	int			anX[9];
 	int			anY[9];
 	int			nCount;
};
typedef struct LEVELWARPS LEVELWARPS;

static int sgnCritterClass[1] =
{
	270,
};
struct CRITTERRUN
{
 	BYTE		bFirst;
 	BYTE		bCount;
};
static struct CRITTERRUN sgatCritterRun[5] =
{
	{ 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};

BOOL __fastcall MonsterMayMoveAside(int nClass);
static UNIT *__fastcall MonsterPopulateGroup(GAME *ptGame, GAMEROOM *hRoom, DRLGLOGICNODE *ptArea, int nClass, BYTE bMinGrp, BYTE bMaxGrp);
BOOL __fastcall MonsterFindFormationPoint(GAME *ptGame, GAMEROOM *hRoom, DRLGLOGICNODE *ptArea, int nClass, FORMATIONPOINT *ptFormation, int *pnX, int *pnY);

static __inline void MonsterGetSpawnRect(GAMEROOM *hRoom, int *pnWidth, int *pnX0, int *pnY0, int *pnHeight, DRLGLOGICNODE *ptArea)
{
	RECT atRect[2];

	if (ptArea == NULL)
	{
		DungeonRoomCopyRects(hRoom, atRect);
		*pnX0 = atRect[0].left + 1;
		*pnY0 = atRect[0].top + 1;
		*pnWidth = atRect[0].right - 1;
		*pnHeight = atRect[0].bottom - 1;
	}
	else
	{
		CopyRect(&atRect[0], &ptArea->tRect);
		EnvTileToSubtile((int *)&atRect[0].left, (int *)&atRect[0].top);
		EnvTileToSubtile((int *)&atRect[0].right, (int *)&atRect[0].bottom);
		*pnX0 = atRect[0].left + 1;
		*pnY0 = atRect[0].top + 1;
		*pnWidth = atRect[0].right - *pnX0;
		*pnHeight = atRect[0].bottom - *pnY0;
	}
}

BOOL __fastcall MonsterFindSpawnPoint(GAME *ptGame, GAMEROOM *hRoom, DRLGLOGICNODE *ptArea, int nClass, int *pnX, int *pnY, BOOL bAwayFromWarps)
{
	D2SEED *ptSeed;
	LEVELWARPS *ptWarps;
	BOOL bArea;
	int nLogic;
	int nX0;
	int nY0;
	int nWidth;
	int nHeight;
	int nTry;
	int nX;
	int nY;
	int nLevelId;
	int nWarpDist;
	LEVELDATAREC *ptLevel;
	int nDX;
	int nDY;
	int nWarpX;
	int nWarpY;
	int i;

	MonsterGetSpawnRect(hRoom, &nWidth, &nX0, &nY0, &nHeight, ptArea);
	bArea = FALSE;
	nLogic = 0;
	if (ptArea)
	{
		nLogic = ptArea->nLogic;
		bArea = TRUE;
	}
	ptSeed = RoomReadSeed(hRoom);
	for (nTry = 0; nTry < 20; nTry++)
	{
		nX = SeedRoll(ptSeed, nWidth) + nX0;
		nY = SeedRoll(ptSeed, nHeight) + nY0;
		if (bAwayFromWarps && hRoom)
		{
			nLevelId = DungeonRoomGetLevelId(hRoom);
			if (nLevelId)
			{
				ptWarps = (LEVELWARPS *)DungeonRoomGetLevelWarpX(hRoom);
				if (ptWarps)
				{
					ptLevel = LvlTblsGetLevelData(nLevelId);
					nWarpDist = ptLevel->WarpDist;
					for (i = 0; i < ptWarps->nCount; i++)
					{
						nDX = nX - ptWarps->anX[i];
						nDY = nY - ptWarps->anY[i];
						if (nDY * nDY + nDX * nDX < nWarpDist)
							goto lNext;
					}

					(void)DungeonGetWarpRoom(ptGame->ptAct[DrlgGetActNum(nLevelId)], nLevelId, 11, &nWarpX, &nWarpY);
					if (nWarpX > 0 && nWarpY > 0)
					{
						EnvTileToSubtile(&nWarpX, &nWarpY);
						nDX = nX - nWarpX;
						nDY = nY - nWarpY;
						if (nDY * nDY + nDX * nDX < nWarpDist)
							continue;
					}
				}
			}
		}
		if (bArea)
		{
			if (DungeonGetLogicValue(hRoom, nX, nY) != nLogic)
				continue;
			if (!MonsterSpawnInArea(ptGame, hRoom, ptArea, nX, nY, nClass, 1, -1, 1))
				continue;
		}
		else if (!MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, -1, 1))
			continue;
		*pnX = nX;
		*pnY = nY;
		return TRUE;
	lNext:;
	}
	return FALSE;
}

__inline UNIT *MonsterSpawnPlain(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwMode)
{
	MONSTATS *ptStats;
	UNIT *hMonster;
	WORD wFlags;

	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return NULL;
	if (nClass == 434)
	{
		nX--;
		if (!QuestsTestQuest(ptGame, 32))
			dwMode = 12;
	}
	if (MonStats2ReadFlag(nClass, MONSTATS2TXT_FLAG_critter))
		return NULL;
	wFlags = 0;
	if (ptStats->abFlags[2] & gdwBitMasks[MONSTATS_FLAG_neverCount & 7])
		wFlags = 8;
	hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, dwMode, -1, wFlags);
	if (hMonster == NULL)
	{
		if (MonsterMayMoveAside(nClass))
			hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, dwMode, 4, wFlags);
		if (hMonster == NULL)
			return NULL;
	}
	if (MonStats2ReadFlag(nClass, MONSTATS2TXT_FLAG_objCol))
	{
		if (nClass < sgptDataTables->nMonsterStats && nClass == 432)
			SUnitCreate(UNIT_OBJECT, 571, UnitReadX(hMonster), UnitReadY(hMonster), ptGame, hRoom, 1, 0, 0);
		else if (MonStatsCheckClass(nClass) == 433)
			SUnitCreate(UNIT_OBJECT, 572, UnitReadX(hMonster), UnitReadY(hMonster), ptGame, hRoom, 1, 0, 0);
	}
	return hMonster;
}

__inline int MonStatsGetClassInFamily(int nClass, int nIndex)
{
	MONSTATS *ptStats;
	int nFound;
	int i;

	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return -1;
	nFound = ptStats->nBaseId;
	for (i = 0; i < nIndex; i++)
	{
		nFound = ptStats->NextInClass;
		ptStats = MonStatsGetRec(nFound);
		if (ptStats == NULL)
			break;
	}
	return nFound;
}

static __inline void MonsterPopulateChampions(GAME *ptGame, DRLGLOGICNODE *ptArea, UNIT *hLeader, int nClass)
{
	UNIT *hMinion;
	int nMinions;

	if (!MonsterUniqueTestFlags(hLeader, 4))
		return;
	for (nMinions = SeedRoll(&hLeader->tSeed, 3) + 1; nMinions > 0; nMinions--)
	{
		hMinion = MonsterSpawnMinion(ptGame, ptArea, hLeader, nClass, 1, 4, 0);
		if (hMinion != NULL)
			MonsterUniqueMakeChampion(ptGame, hMinion, 16);
	}
}

static __inline int MonsterClassForLevel(int nClass, int nLevelId)
{
	switch (MonStatsCheckClass(MonStatsGetBaseClass(nClass)))
	{
	case 19:
		switch (nLevelId)
		{
		case 6:
			return MonStatsCheckClass(20);
		case 7:
		case 12:
		case 16:
			return MonStatsCheckClass(21);
		}
		break;
	case 58:
		switch (nLevelId)
		{
		case 6:
		case 7:
			return MonStatsCheckClass(59);
		case 12:
		case 16:
			return MonStatsCheckClass(60);
		}
		break;
	}
	return nClass;
}

static __inline UNIT *MonsterSpawnPackAt(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY)
{
	DRLGLOGICNODE *ptArea;
	MONSTATS *ptStats;
	UNIT *hLeader;
	BYTE bMinGrp;
	BYTE bMaxGrp;
	int nCount;

	ptStats = MonStatsGetRec(nClass);
	bMinGrp = ptStats->bMinGrp;
	bMaxGrp = ptStats->bMaxGrp;
	if (bMinGrp && bMaxGrp && bMaxGrp >= bMinGrp)
	{
		ptArea = DungeonRoomGetLogicNode(hRoom, nX, nY);
		if (ptArea == NULL)
			return NULL;
		hLeader = MonsterSpawnInArea(ptGame, hRoom, ptArea, nX, nY, nClass, 1, -1, 0);
		if (hLeader == NULL)
			return NULL;
		bMinGrp--;
		bMaxGrp--;
		for (nCount = SeedRoll(&hLeader->tSeed, bMaxGrp - bMinGrp + 1) + bMinGrp; nCount > 0; nCount--)
			MonsterSpawnMinion(ptGame, ptArea, hLeader, nClass, 1, 3, 0);
		return hLeader;
	}
	return NULL;
}

UNIT *__fastcall MonsterSpawnClass(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwMode)
{
	UNIT *hMonster;
	BOOL fClass;
	WORD wFlags;
	int nLevelId;
	int nPicked;
	int nOffset;
	int nSupers;

	if (nClass < 0)
		return NULL;
	hMonster = NULL;
	fClass = TRUE;
	if (nClass >= sgptDataTables->nMonsterStats)
	{
		nClass -= sgptDataTables->nMonsterStats;
		nSupers = MonsterTblsGetNumSuperUniques();
		if (nClass >= nSupers)
		{
			nClass -= nSupers;
			fClass = FALSE;
		}
		else
			return MonsterUniqueSpawnSuper(ptGame, hRoom, nX, nY, nClass);
	}
	nLevelId = DungeonRoomGetLevelId(hRoom);
	if (fClass == TRUE)
	{
		switch (MonStatsCheckClass(nClass))
		{
		case 498:
			if (QuestsTestQuest(ptGame, 31) && DungeonRoomGetLevelId(hRoom) == 110)
				nClass = MonStatsCheckClass(499);
			break;
		case 517:
			if (QuestsTestQuest(ptGame, 31) && DungeonRoomGetLevelId(hRoom) == 110)
				nClass = MonStatsCheckClass(518);
			break;
		}
		if (ptGame->bDifficultyLevel > 0)
		{
			switch (MonStatsCheckClass(nClass))
			{
			case 453:
			case 529:
				if (nLevelId == 110)
					return NULL;
				break;
			}
		}
		return MonsterSpawnPlain(ptGame, hRoom, nClass, nX, nY, dwMode);
	}
	switch (nClass)
	{
	case 10:
	case 11:
		wFlags = 0;
		if (nClass == 10)
			wFlags = 4;
		nOffset = 0;
		switch (nLevelId)
		{
		case 76:
		case 77:
		case 78:
			nOffset = 1;
			break;
		case 92:
		case 93:
			nOffset = 2;
			break;
		case 86:
		case 87:
		case 88:
		case 89:
		case 90:
		case 91:
			nOffset = 0;
			break;
		}
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, MonStatsGetClassInFamily(MonStatsCheckClass(261), nOffset), dwMode, -1, wFlags);
		break;
	case 5:
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, MonStatsCheckClass(267), dwMode, -1, 0);
		break;
	case 2:
	{
		MONREGION *ptRegion;
		MONSTATS *ptStats;

		ptRegion = MonsterRegionGet(ptGame->aptMonRegions, DungeonRoomGetLevelIdChecked(hRoom));
		nPicked = MonsterRegionPickClass(ptGame, ptRegion, hRoom, &ptStats, 0, TRUE);
		if (ptStats == NULL)
			return NULL;
		MonsterUniqueSpawnBoss(ptGame, hRoom, NULL, nPicked, FALSE, 0, 0, TRUE);
		break;
	}
	case 3:
	{
		MONREGION *ptRegion;
		MONSTATS *ptStats;

		ptRegion = MonsterRegionGet(ptGame->aptMonRegions, DungeonRoomGetLevelIdChecked(hRoom));
		nClass = MonsterRegionPickClass(ptGame, ptRegion, hRoom, &ptStats, 0, TRUE);
		if (ptStats == NULL)
			return NULL;
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, dwMode, -1, 0);
		if (hMonster == NULL)
			break;
		MonsterUniqueMakeChampion(ptGame, hMonster, 16);
		MonsterPopulateChampions(ptGame, NULL, hMonster, nClass);
		break;
	}
	case 4:
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, 266, dwMode, -1, 0);
		break;
	case 8:
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, 284, dwMode, -1, 8);
		break;
	case 17:
	case 18:
	case 22:
	case 23:
	case 25:
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
	case 32:
	{
		MONSTATS *ptStats;
		DWORD nMode;

		nPicked = 0;
		nMode = dwMode;
		switch (nClass)
		{
		case 17:
			nPicked = 19;
			break;
		case 18:
			nPicked = 58;
			break;
		case 22:
			nPicked = 141;
			break;
		case 23:
			nPicked = 278;
			break;
		case 25:
		case 27:
		case 28:
			return NULL;
		case 29:
			nPicked = 453;
			nMode = 12;
			break;
		case 30:
			nPicked = nLevelId != 110 ? 492 : 529;
			nMode = 12;
			break;
		case 31:
			nPicked = 522;
			nMode = 12;
			break;
		case 32:
			nPicked = 438;
			nMode = 12;
			break;
		}
		nClass = MonsterClassForLevel(MonsterResolvePopulationIndex(hRoom, MonStatsCheckClass(nPicked)), nLevelId);
		ptStats = MonStatsGetRec(nClass);
		wFlags = 0;
		if (ptStats->abFlags[2] & gdwBitMasks[MONSTATS_FLAG_neverCount & 7])
			wFlags = 8;
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, nMode, -1, wFlags);
		if (hMonster == NULL)
		{
			hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, nMode, 4, wFlags);
			if (hMonster == NULL)
				break;
		}
		if (MonStatsCheckClass(nClass) == 438)
			EventAdd(ptGame, hMonster, 7, SeedRoll(&hMonster->tSeed, 50) + ptGame->nFrame + 250, 0, 0);
		if (hMonster != NULL && nMode == 12)
			hMonster->dwFlags0 |= 0x2000000;
		break;
	}
	case 24:
	case 26:
		if (ptGame->bDifficultyLevel > 0)
			return NULL;
		nPicked = 0;
		switch (nClass)
		{
		case 24:
			nPicked = nLevelId != 110 ? 492 : 529;
			break;
		case 26:
			nPicked = 453;
			break;
		}
		nPicked = MonsterResolvePopulationIndex(hRoom, MonStatsCheckClass(nPicked));
		MonsterSpawnPackAt(ptGame, hRoom, nPicked, nX, nY);
		break;
	}
	return hMonster;
}

BOOL __fastcall MonsterMayMoveAside(int nClass)
{
	switch (MonStatsCheckClass(nClass))
	{
	case 229:
	case 284:
	case 285:
	case 286:
	case 287:
	case 288:
	case 392:
	case 393:
		return FALSE;
	default:
		return TRUE;
	}
}

static __inline BOOL MonsterRoomMayPopulate(GAME *ptGame, GAMEROOM *hRoom)
{
	MONREGION *ptRegion;
	int nLevelId;

	ptRegion = MonsterRegionGet(ptGame->aptMonRegions, DungeonRoomGetLevelId(hRoom));
	if (ptRegion == NULL)
		return FALSE;
	ptRegion->dwRoomsPopulated++;
	nLevelId = DungeonRoomGetLevelIdChecked(hRoom);
	if (!nLevelId)
		return FALSE;
	if (ptRegion->nRooms < 0)
		ptRegion->nRooms = DungeonActCountLevelRooms(ptGame->ptAct[ptRegion->bAct], nLevelId);
	if (!ptRegion->dwMonDen)
		return FALSE;
	if (!ptRegion->nRooms)
		return FALSE;
	if (DungeonRoomGetLevelId(hRoom) == 108 && A4Q2MonstersReleased(ptGame))
		return FALSE;
	return TRUE;
}

static __inline BOOL MonsterPopulateUnique(GAME *ptGame, GAMEROOM *hRoom, DRLGLOGICNODE *ptArea, MONREGION *ptRegion, MONSTATS **pptStats);
static __inline BOOL MonsterPopulateUnique(GAME *ptGame, GAMEROOM *hRoom, DRLGLOGICNODE *ptArea, MONREGION *ptRegion, MONSTATS **pptStats)
{
	UNIT *hLeader;
	int nClass;

	nClass = MonsterRegionPickClass(ptGame, ptRegion, hRoom, pptStats, 0, TRUE);
	hLeader = MonsterUniqueSpawnBoss(ptGame, hRoom, ptArea, nClass, TRUE, 0, 0, TRUE);
	if (hLeader == NULL)
		return FALSE;
	MonsterPopulateChampions(ptGame, ptArea, hLeader, nClass);
	return TRUE;
}

static __inline BOOL MonsterPopulateFormation(GAME *ptGame, GAMEROOM *hRoom, int nClass, FORMATIONPOINT *ptFormation)
{
	int nX;
	int nY;

	if (!MonsterFindFormationPoint(ptGame, hRoom, NULL, nClass, ptFormation, &nX, &nY))
		return FALSE;
	return MonsterSpawnFormation(ptGame, hRoom, nX, nY, NULL, nClass, 1, ptFormation, 0);
}

static __inline BOOL MonsterIsLoneKind(int nClass)
{
	switch (MonStatsCheckClass(MonStatsGetBaseClass(nClass)))
	{
	case 19:
	case 91:
		return TRUE;
	default:
		return FALSE;
	}
}

void __fastcall MonsterPopulateRoom(GAME *ptGame, GAMEROOM *hRoom)
{
	MONREGION *ptRegion;
	MONSTATS *ptStats;
	DRLGLOGICNODE *ptArea;
	RECT tRect;
	BOOL bAnySpawned;
	BOOL bSpawned;
	BYTE bMinGrp;
	BYTE bMaxGrp;
	int nPicked;
	int nTries;
	int nKind;

	if (!MonsterRoomMayPopulate(ptGame, hRoom))
		return;
	ptArea = DungeonRoomGetLogicList(hRoom);
	if (ptArea == NULL)
		return;
	ptRegion = MonsterRegionGet(ptGame->aptMonRegions, DungeonRoomGetLevelIdChecked(hRoom));
	ptRegion->dwMonDen = (int)ptRegion->dwMonDen > 10000 ? 10000 : ptRegion->dwMonDen;
	bAnySpawned = FALSE;
	for (; ptArea; ptArea = ptArea->ptNext)
	{
		if (!ptArea->nLogic || ptArea->field_20)
			continue;
		CopyRect(&tRect, &ptArea->tRect);
		if (!tRect.left && !tRect.right)
			continue;
		EnvTileToSubtile((int *)&tRect.left, (int *)&tRect.top);
		EnvTileToSubtile((int *)&tRect.right, (int *)&tRect.bottom);
		for (nTries = (tRect.right - tRect.left) / 3 * ((tRect.bottom - tRect.top) / 3); nTries > 0; )
		{
			if (SeedRoll(&ptGame->tSeed, 100000) <= (int)ptRegion->dwMonDen)
			{
			nPicked = MonsterRegionPickClass(ptGame, ptRegion, hRoom, &ptStats, 20, FALSE);
			if (ptStats == NULL)
				return;
			nKind = MonsterRegionGetKind(ptRegion, hRoom);
			if (nKind == 1)
				nKind = 2;
			bSpawned = FALSE;
			switch (nKind)
			{
			case 0:
				bSpawned = MonsterPopulateUnique(ptGame, hRoom, ptArea, ptRegion, &ptStats);
				break;
			case 1:
				bSpawned = MonsterPopulateFormation(ptGame, hRoom, nPicked, MonsterPickFormation(hRoom));
				break;
			default:
				bMinGrp = 1;
				bMaxGrp = 1;
				if (!MonsterIsLoneKind(nPicked))
				{
					bMinGrp = ptStats->bMinGrp;
					bMaxGrp = ptStats->bMaxGrp;
				}
				if (!ptStats->SparsePopulate || SeedRoll(&ptGame->tSeed, 100) <= ptStats->SparsePopulate)
					bSpawned = (BOOL)MonsterPopulateGroup(ptGame, hRoom, ptArea, nPicked, bMinGrp, bMaxGrp);
				break;
			}
			if (bSpawned)
				bAnySpawned = TRUE;
			nTries--;
			}
			else
				nTries--;
		}
	}
	if (bAnySpawned)
		ptRegion->dwRoomsWithMonsters++;
}

BOOL __fastcall MonsterFindFormationPoint(GAME *ptGame, GAMEROOM *hRoom, DRLGLOGICNODE *ptArea, int nClass, FORMATIONPOINT *ptFormation, int *pnX, int *pnY)
{
	D2SEED *ptSeed;
	FORMATIONPOINT *ptPoint;
	UNIT *hMonster;
	BOOL bAllFit;
	BOOL bArea;
	int nLogic;
	int nX0;
	int nY0;
	int nWidth;
	int nHeight;
	int nCount;
	int nTry;
	int nX;
	int nY;
	int i;

	MonsterGetSpawnRect(hRoom, &nWidth, &nX0, &nY0, &nHeight, ptArea);
	bArea = FALSE;
	nLogic = 0;
	if (ptArea)
	{
		nLogic = ptArea->nLogic;
		bArea = TRUE;
	}
	ptSeed = RoomReadSeed(hRoom);
	nCount = ptFormation->nX;
	ptFormation++;
	for (nTry = 0; nTry < 20; nTry++)
	{
		nX = SeedRoll(ptSeed, nWidth) + nX0;
		nY = SeedRoll(ptSeed, nHeight) + nY0;
		bAllFit = TRUE;
		for (ptPoint = ptFormation, i = 0; i < nCount; ptPoint++, i++)
		{
			if (bArea)
			{
				if (DungeonGetLogicValue(hRoom, ptPoint->nX + nX, ptPoint->nY) != nLogic)
				{
					bAllFit = FALSE;
					break;
				}
				hMonster = MonsterSpawnInArea(ptGame, hRoom, ptArea, ptPoint->nX + nX, ptPoint->nY + nY, nClass, 1, -1, 1);
			}
			else
				hMonster = MonsterSpawn(ptGame, hRoom, ptPoint->nX + nX, ptPoint->nY + nY, nClass, 1, -1, 1);
			if (hMonster == NULL)
			{
				bAllFit = FALSE;
				break;
			}
		}
		if (bAllFit)
		{
			*pnX = nX;
			*pnY = nY;
			return TRUE;
		}
	}
	return FALSE;
}

static UNIT *__fastcall MonsterPopulateGroup(GAME *ptGame, GAMEROOM *hRoom, DRLGLOGICNODE *ptArea, int nClass, BYTE bMinGrp, BYTE bMaxGrp)
{
	UNIT *hLeader;
	int nMinions;
	int nX;
	int nY;

	if (!bMinGrp || !bMaxGrp || bMaxGrp < bMinGrp)
		return NULL;
	if (!MonsterFindSpawnPoint(ptGame, hRoom, ptArea, nClass, &nX, &nY, TRUE))
		return NULL;
	hLeader = MonsterSpawnInArea(ptGame, hRoom, ptArea, nX, nY, nClass, 1, -1, 0);
	if (hLeader == NULL)
		return NULL;
	bMinGrp--;
	bMaxGrp--;
	if (MonStats2ReadFlag(nClass, MONSTATS2TXT_FLAG_objCol) && nClass == 528)
		SUnitCreate(UNIT_OBJECT, 562, UnitReadX(hLeader), UnitReadY(hLeader), ptGame, hRoom, 1, 0, 0);
	for (nMinions = SeedRoll(&hLeader->tSeed, bMaxGrp - bMinGrp + 1) + bMinGrp; nMinions > 0; nMinions--)
		MonsterSpawnMinion(ptGame, ptArea, hLeader, nClass, 1, 3, 0);
	return hLeader;
}

void __fastcall MonsterSpawnCritter(GAME *ptGame, GAMEROOM *hRoom)
{
	LEVELDATAREC *ptLevel;
	MONREGION *ptRegion;
	UNIT *hMonster;
	int nClass;
	int nLevelId;
	int nCount;
	int nFirst;

	if (SeedStep(RoomReadSeed(hRoom)) & 32767)
		return;
	if (hRoom->nNumClients)
		return;
	nLevelId = DungeonRoomGetLevelId(hRoom);
	ptLevel = LvlTblsGetLevelData(nLevelId);
	if (!ptLevel->MonWndr || !ptLevel->MonDen)
		return;
	if (SeedRoll(&hRoom->tSeed, 100) >= 3)
		return;
	ptRegion = MonsterRegionGet(ptGame->aptMonRegions, nLevelId);
	if (ptRegion->nCritters >= 3)
		return;
	{
	BYTE bAct = ptLevel->Act;
	if (bAct >= NUM_ACTS)
		return;
	nFirst = sgatCritterRun[bAct].bFirst; nCount = sgatCritterRun[bAct].bCount; }
	if (!nCount) return;
	nClass = sgnCritterClass[SeedRoll(&hRoom->tSeed, nCount) + nFirst];
	{ int nX; int nY;
	if (!MonsterFindSpawnPoint(ptGame, hRoom, NULL, nClass, &nX, &nY, FALSE))
		return;
	hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, -1, 0); }
	if (hMonster == NULL)
		return;
	TargetsAddToFurtherList(ptGame, hMonster, 0, 8);
	ptRegion->nCritters++;
}
