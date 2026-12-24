/* The statement logic of MonsterSpawnAround, MonsterFindFloorTile, MonsterSpawnParty, MonsterSpawnAddClassMods, MonsterSpawnAttachQuests and MonsterSpawnEquipBoss follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterSpawn.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "D2CMP.h"
#include "Monster.h"
#include "MonsterRead.h"
#include "MinMax.h"
#include "MonsterMsg.h"
#include "MonsterUnique.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "../AI/AiGeneral.h"
#include "MonsterChoose.h"
#include "MonsterSpawn.h"
#include "Fog.h"

struct DRLGTILE
{
 	BYTE		unobserved_00[8];
 	int			nX;
 	int			nY;
 	BYTE		unobserved_10[24 - 16];
 	D2TILE	*pTile;
 	BYTE		unobserved_1c[48 - 28];
};
typedef struct DRLGTILE DRLGTILE;

struct UNIQUEOFFSET
{
	int			nX;
	int			nY;
};
static const INITITEM sgatAct5BossItems[4][3] =
{
	{ { 543454050, 4, 1 }, { 544760180, 4, 1 }, { 544567158, 4, 1 } },
	{ { 544698228, 5, 1 }, { 544760180, 5, 1 }, { 544106866, 6, 1 } },
	{ { 543452262, 3, 1 }, { 543975272, 10, 1 }, { 543452262, 3, 1 } },
	{ { 544498280, 9, 1 }, { 544498280, 9, 1 }, { 544109155, 1, 1 } },
};

static const struct UNIQUEOFFSET sgatUniqueGroupOffsets[2][6] =
{
	{ { -1, -4 }, { 1, 4 }, { 1, -3 }, { -1, 3 }, { 0, 2 }, { 0, -2 } },
	{ { -3, -1 }, { 3, 1 }, { 2, -1 }, { -2, 1 }, { 1, 0 }, { -1, 0 } },
};

static const POINT sgatSpawnOffsets[4] =
{
	{ 0, -3 }, { 3, 0 }, { 0, 3 }, { -3, 0 },
};

static int sganUniqueFormation154[5][3] =
{
	{ 4, 0, 1 }, { 1, 1, 1 }, { 1, -1, 3 }, { -1, -1, 3 }, { -1, 1, 3 },
};

void __fastcall MonsterSpawnEquipBoss(UNIT *hMonster);
static void __fastcall MonsterSpawnParty(MONSPAWNCTX *ptCtx, UNIT *hMonster);

UNIT *__fastcall MonsterPlaceNear(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwMode, int nRadius, WORD wFlags);
UNIT * __fastcall MonsterSpawnNear(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwMode, int nRadius, WORD wFlags)
{
	return MonsterPlaceNear(ptGame, hUnit, nClass, dwMode, nRadius, wFlags);
}

__inline BOOL MonsterFindFloorTile(GAMEROOM *hRoom, int *pnX, int *pnY)
{
	GAMERECT atTileRects[2];
	DRLGTILE *ptTiles;
	DRLGTILE *ptTile;
	DWORD dwTiles;
	DWORD dwStart;
	DWORD dwTile;
	DWORD dwStop;
	int nX;
	int nY;
	int i;

	ptTiles = (DRLGTILE *)DungeonRoomGetSecondTileArray(hRoom, &dwTiles);
	if (!ptTiles)
		return FALSE;
	if (!dwTiles)
		return FALSE;
	dwStart = SeedRoll(RoomReadSeed(hRoom), dwTiles);
	if (!dwStart)
		dwStart = 1;
	DungeonRoomCopyRects(hRoom, atTileRects);
	dwTile = dwStart;
	for (dwStop = dwTile - 1; dwTile != dwStop; dwTile = (dwTile + 1) % dwTiles)
	{
		ptTile = &ptTiles[dwTile];
		if (ptTile->pTile && D2CMPTileGetFlags(ptTile->pTile) & 2)
		{
			nX = (ptTile->nX + atTileRects[1].nX) * 5 + 3;
			nY = (ptTile->nY + atTileRects[1].nY) * 5 + 3;
			if (!CollisnTestPoint(hRoom, nX, nY, 256))
			{
				for (i = 0; i < 4; i++)
				{
					if (!CollisnTestSize(hRoom, nX + sgatSpawnOffsets[i].x, nY + sgatSpawnOffsets[i].y, 2, 7177))
					{
						*pnX = nX;
						*pnY = nY;
						return TRUE;
					}
				}
			}
		}
	}
	return FALSE;
}

__inline void MonsterSpawnAddClassMods(MONSPAWNCTX *ptCtx, UNIT *hMonster)
{
	GAME *ptGame;
	int nClass;
	int nBase;

	nClass = ptCtx->nClass;
	ptGame = ptCtx->ptGame;
	nBase = MonStatsGetBaseClass(nClass);
	switch (MonStatsCheckClass(nBase))
	{
	case 24:
		MonsterUniqueAddMod(ptGame, hMonster, 13, 0);
		break;
	case 91:
		MonsterUniqueAddMod(ptGame, hMonster, 20, 0);
		break;
	case 96:
		MonsterUniqueAddMod(ptGame, hMonster, 10, 0);
		break;
	case 211:
		MonsterUniqueAddMod(ptGame, hMonster, 11, 0);
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		break;
	case 326:
	case 327:
	case 328:
	case 329:
	case 330:
	case 354:
		MonsterUniqueAddMod(ptGame, hMonster, 14, 0);
		break;
	case 340:
	case 341:
	case 342:
	case 343:
		MonsterUniqueAddMod(ptGame, hMonster, 15, 0);
		break;
	case 461:
		MonsterUniqueAddMod(ptGame, hMonster, 33, 0);
		break;
	case 436:
		MonsterUniqueAddMod(ptGame, hMonster, 34, 0);
		break;
	case 501:
		MonsterUniqueAddMod(ptGame, hMonster, 35, 0);
		break;
	case 540:
	case 541:
	case 542:
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		break;
	}
}

static __inline void MonsterSpawnAttachQuests(MONSPAWNCTX *ptCtx, UNIT *hMonster)
{
	GAME *ptGame;
	GAMEROOM *hRoom;
	int nClass;

	ptGame = ptCtx->ptGame;
	hRoom = ptCtx->hRoom;
	nClass = MonStatsGetBaseClass(ptCtx->nClass);
	switch (MonStatsCheckClass(nClass))
	{
	case 211:
		QuestsAttachUnit(ptGame, hMonster, 13);
		QuestsAttachUnit(ptGame, hMonster, 9);
		break;
	case 175:
		QuestsObjectSpawned(ptGame, hRoom, UnitReadX(hMonster), UnitReadY(hMonster), MonStatsCheckClass(175));
		break;
	case 250:
		QuestsAttachUnit(ptGame, hMonster, 12);
		MonsterSetUnitFlags(hMonster, 2048, TRUE);
		MonsterSetFlags(hMonster, AIFLAG_01, TRUE);
		break;
	case 243:
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		QuestsAttachUnit(ptGame, hMonster, 23);
		break;
	case 366:
		QuestsAttachUnit(ptGame, hMonster, 19);
		MonsterSetUnitFlags(hMonster, 131072, TRUE);
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		break;
	case 526:
		QuestsAttachUnit(ptGame, hMonster, 34);
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		break;
	case 544:
		QuestsAttachUnit(ptGame, hMonster, 36);
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		break;
	case 540:
		MonsterSpawnEquipBoss(hMonster);
		MonsterUniqueAddMod(ptGame, hMonster, 41, 1);
		break;
	case 340:
	case 341:
	case 342:
	case 343:
		MonsterSetUnitFlags(hMonster, 131072, TRUE);
		break;
	case 242:
		QuestsAttachUnit(ptGame, hMonster, 20);
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		break;
	case 156:
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		QuestsAttachUnit(ptGame, hMonster, 6);
		break;
	case 409:
		QuestsAttachUnit(ptGame, hMonster, 24);
		break;
	case 256:
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		QuestsAttachUnit(ptGame, hMonster, 22);
		break;
	case 407:
		QuestsAttachUnit(ptGame, hMonster, 17);
		break;
	case 229:
		QuestsAttachUnit(ptGame, hMonster, 8);
		break;
	case 267:
		MonsterUniqueAddMod(ptGame, hMonster, 12, 1);
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		QuestsAttachUnit(ptGame, hMonster, 2);
		StatsUnitSetActiveStateBit(hMonster, STATE_CORPSE_NOSELECT, 1);
		break;
	case 284:
		MonsterUniqueAddMod(ptGame, hMonster, 23, 1);
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		break;
	case 292:
		MonsterUniqueAddMod(ptGame, hMonster, 31, 0);
		break;
	case 434:
		QuestsAttachUnit(ptGame, hMonster, 32);
		break;
	case 402:
		MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
		break;
	}
}

__inline void MonsterSetArea(UNIT *ptUnit, DRLGLOGICNODE *ptArea)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(ptUnit);
	if (ptMonster != NULL)
		ptMonster->ptArea = ptArea;
}

UNIT *__fastcall MonsterSpawnAround(MONSPAWNCTX *ptCtx)
{
	RECT tRect;
	MONSTATS *ptStats;
	MONSTATS2TXT *ptStats2;
	POINT tPoint;
	GAMEROOM *hRoom;
	D2SEED *ptSeed;
	UNIT *hMonster;
	DRLGLOGICNODE *ptArea;
	DWORD dwPattern;
	DWORD dwNeverCount;
	BOOL bArea;
	int nLogic;
	int nRadius;
	int nRing;
	int nRings;
	int nSide;
	int nDX;
	int nDY;
	int nOffX;
	int nOffY;
	int nMinX;
	int nMinY;
	int nMaxX;
	int nMaxY;
	int nFoundX;
	int nFoundY;
	int nCreateFlags;
	WORD wFlags;

	ptStats = MonStatsGetRec(ptCtx->nClass);
	if (ptStats == NULL)
		return NULL;
	ptStats2 = MonStats2GetRec(ptCtx->nClass);
	if (ptStats2 == NULL)
		return NULL;
	hRoom = ptCtx->hRoom;
	wFlags = ptCtx->wFlags;
	switch (ptStats2->spawnCol)
	{
	case 0:
		dwPattern = 15361;
		break;
	case 1:
		dwPattern = 448;
		break;
	case 2:
		dwPattern = 16145;
		break;
	case 3:
		dwPattern = 0;
		break;
	default:
		dwPattern = 15361;
		break;
	}
	if (!ptCtx->ptArea)
	{
		GAMERECT atRoomRects[2];

		DungeonRoomCopyRects(hRoom, atRoomRects);
		tRect.bottom = atRoomRects[0].nY + atRoomRects[0].nHeight;
		tRect.left = atRoomRects[0].nX;
		tRect.right = atRoomRects[0].nX + atRoomRects[0].nWidth;
		tRect.top = atRoomRects[0].nY;
		nLogic = 0;
		bArea = FALSE;
	}
	else
	{
		CopyRect(&tRect, &ptCtx->ptArea->tRect);
		EnvTileToSubtile((int *)&tRect.left, (int *)&tRect.top);
		EnvTileToSubtile((int *)&tRect.right, (int *)&tRect.bottom);
		bArea = TRUE;
		nLogic = ptCtx->ptArea->nLogic;
	}
	ptSeed = RoomReadSeed(hRoom);
	if (!ptSeed)
		return NULL;
	nRadius = ptCtx->nRadius;
	if (nRadius < 0)
		nRing = 0;
	else
		nRing = 3;
	if (!nRing)
		nRings = 0;
	else
		nRings = nRadius * 3;
	nFoundY = 0;
	nFoundX = 0;
	if (ptStats2->spawnCol == 1 && !(ptCtx->nClass >= 258 && ptCtx->nClass <= 263) && ptCtx->nClass != 153)
	{
		MonsterFindFloorTile(hRoom, &nFoundX, &nFoundY);
		hRoom = RoomFindAt(hRoom, nFoundX, nFoundY);
	}
	else
	{
		while (nRing <= nRings)
		{
			int nSteps;
			int nRoll;

			tPoint.x = ptCtx->nX;
			tPoint.y = ptCtx->nY;
			nSide = nRing * 2;
			if (SeedStep(ptSeed) & 1)
			{
				nOffX = nRing;
				nRoll = SeedRoll(ptSeed, nSide >> 1);
				nOffY = nRoll;
				nDX = 0;
				nDY = 1;
			}
			else
			{
				nRoll = SeedRoll(ptSeed, nSide >> 1);
				nOffX = nRoll;
				nOffY = nRing;
				nDX = 1;
				nDY = 0;
			}
			if (SeedStep(ptSeed) & 1)
				nOffX = -nOffX;
			if (SeedStep(ptSeed) & 1)
				nOffY = -nOffY;
			tPoint.x += nOffX;
			tPoint.y += nOffY;
			nMinX = ptCtx->nX - nRing;
			nMaxX = nMinX + nSide;
			nMinY = ptCtx->nY - nRing;
			nMaxY = nMinY + nSide;
			nSteps = nSide * 4;
			if (!nSteps)
				nSteps = 1;
			for (; nSteps > 0; nSteps--)
			{
				if (tPoint.x == nMinX && tPoint.y == nMinY)
				{
					nDX = 1;
					nDY = 0;
				}
				if (tPoint.x == nMaxX)
				{
					if (tPoint.y == nMinY)
					{
						nDX = 0;
						nDY = 1;
					}
					if (tPoint.y == nMaxY)
					{
						nDX = -1;
						nDY = 0;
					}
				}
				if (tPoint.x == nMinX)
				{
					if (tPoint.y == nMaxY)
					{
						nDX = 0;
						nDY = -1;
					}
					if (tPoint.y == nMinY && tPoint.x == nMaxX && tPoint.y == nMaxY)
					{
						nDX = 0;
						nDY = 0;
					}
				}
				tPoint.x += nDX;
				tPoint.y += nDY;
				if (PtInRect(&tRect, tPoint) && (!bArea || DungeonGetLogicValue(hRoom, tPoint.x, tPoint.y) == nLogic) && MonsterHasRoom(ptCtx->nClass, hRoom, tPoint.x, tPoint.y, TRUE) && (!CollisnTestSize(hRoom, tPoint.x, tPoint.y, ptStats2->SizeX, dwPattern) || (ptCtx->wFlags & 128)))
				{
					nFoundX = tPoint.x;
					nFoundY = tPoint.y;
					nRing = nRings;
					break;
				}
			}
			nRing += 3;
		}
	}
	if (!nFoundX || !nFoundY)
		return NULL;
	if (wFlags & 1)
		return (UNIT *)1;
	nCreateFlags = 1;
	if (wFlags & 32)
		nCreateFlags = 3;
	hMonster = SUnitCreate(UNIT_MONSTER, ptCtx->nClass, nFoundX, nFoundY, ptCtx->ptGame, hRoom, nCreateFlags, ptCtx->dwMode, ptCtx->dwUnitId);
	if (hMonster)
	{
		dwNeverCount = wFlags & 8;
		if (MonStatsTestFlag(ptStats, MONSTATS_FLAG_neverCount))
			dwNeverCount = 1;
		MonsterRegionAdd(ptCtx->ptGame->aptMonRegions, hRoom, hMonster, dwNeverCount);
		ptArea = ptCtx->ptArea;
		if (!ptArea)
			ptArea = DungeonRoomGetLogicNode(hRoom, nFoundX, nFoundY);
		MonsterSetArea(hMonster, ptArea);
		switch (ptStats->bAlign)
		{
		case 1:
			SUnitSetAlignment(hMonster, 2, TRUE);
			UnitSetFlag0(hMonster, UNITFLAG0_NOTREASURE);
			break;
		case 2:
			SUnitSetAlignment(hMonster, 1, TRUE);
			break;
		default:
			SUnitSetAlignment(hMonster, 0, TRUE);
			break;
		}
		if (!(wFlags & 2))
			MonsterSpawnAddClassMods(ptCtx, hMonster);
		MonsterSpawnAttachQuests(ptCtx, hMonster);
		if (!(wFlags & 64))
			MonsterSpawnParty(ptCtx, hMonster);
	}
	return hMonster;
}

void __fastcall MonsterSpawnEquipBoss(UNIT *hMonster)
{
	const INITITEM *ptEntry;
	ITEMSTXT *ptItemTxt;
	INITITEM tItem;
	GAME *ptGame;
	int nItemIndex;
	int nLevel;
	int nClass;
	int i;

	nClass = UnitGetClass(hMonster);
	ptGame = SUnitGetGame(hMonster);
	nLevel = StatsUnitGetValue(hMonster, STATS_LEVEL, 0);
	ptEntry = &sgatAct5BossItems[0][nClass - 540];
	for (i = 0; i < 4; i++)
	{
		tItem = *ptEntry;
		ptItemTxt = ItemTblsFindItemByCode(ptEntry->dwCode, &nItemIndex);
		switch (ptGame->bDifficultyLevel)
		{
		case 1:
			tItem.dwCode = ptItemTxt->ubercode;
			break;
		case 2:
			tItem.dwCode = ptItemTxt->ultracode;
			break;
		}
		MonsterAddInitItem(ptGame, hMonster, &tItem, nLevel, 4);
		ptEntry += 3;
	}
}

UNIT *__fastcall MonsterPlaceNear(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwMode, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.dwUnitId = 0;
	tCtx.nClass = nClass;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = UnitGetPathRoom(hUnit);
	tCtx.nRadius = nRadius;
	tCtx.ptGame = ptGame;
	tCtx.ptArea = NULL;
	tCtx.wFlags = wFlags;
	tCtx.nX = UnitReadX(hUnit);
	tCtx.nY = UnitReadY(hUnit);
	return MonsterSpawnAround(&tCtx);
}

__inline int MonsterRollBetween(D2SEED *ptSeed, int nMin, int nMax)
{
	if (nMin < nMax)
		nMin += SeedRoll(ptSeed, nMax - nMin + 1);
	return nMin;
}

__inline BOOL MonStatsHasClass(short nClass)
{
	if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats)
		return TRUE;
	return FALSE;
}

static void __fastcall MonsterSpawnParty(MONSPAWNCTX *ptCtx, UNIT *hMonster)
{
	MONSTATS *ptStats;
	UNIT *hMinion;
	GAME *ptGame;
	WORD wFlags;
	int nClass;
	int nFirst;
	int nCount;
	int nKind;
	int nKinds;

	nClass = ptCtx->nClass;
	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return;
	MonsterTblsGetRun(nClass, NULL, &nFirst);
	ptGame = ptCtx->ptGame;
	wFlags = ptCtx->wFlags;
	if (!MonStatsHasClass(ptStats->minion[0]))
		return;
	if (MonStatsCheckClass(MonStatsGetBaseClass(nClass)) == 261)
	{
		AiSetOwner(ptGame, hMonster, UnitGetId(hMonster), 1, 1, gdwBitMasks[MONSTATS_FLAG_BossXfer] & ptStats->abFlags[0]);
		nCount = MonsterRollBetween(&hMonster->tSeed, ptStats->PartyMin, ptStats->PartyMax);
		MonsterUniqueSpawnGroup(ptGame, hMonster, ptStats->minion[0], 1, nCount, !(wFlags & 4), 64);
		return;
	}
	if (MonStatsTestFlag(ptStats, MONSTATS_FLAG_SetBoss))
		AiSetOwner(ptGame, hMonster, UnitGetId(hMonster), 1, 1, gdwBitMasks[MONSTATS_FLAG_BossXfer] & ptStats->abFlags[0]);
	nKind = 0;
	nKinds = 0;
	if (MonStatsHasClass(ptStats->minion[1]))
		nKinds = 1;
	for (nCount = MonsterRollBetween(&hMonster->tSeed, ptStats->PartyMin, ptStats->PartyMax); nCount > 0; nCount--)
	{
		hMinion = MonsterPlaceNear(ptGame, hMonster, ptStats->minion[nKind], 1, 4, 64);
		if (hMinion != NULL && (ptStats->abFlags[0] & gdwBitMasks[MONSTATS_FLAG_SetBoss]))
		{
			AiSetOwner(ptGame, hMinion, UnitGetId(hMonster), 1, 0, 0);
			AiAddMinion(ptGame, hMonster, hMinion);
		}
		nKind++;
		if (nKind > nKinds)
			nKind = 0;
	}
}

UNIT *__fastcall MonsterSpawn(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, DWORD dwMode, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.dwUnitId = 0;
	tCtx.nClass = nClass;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = hRoom;
	tCtx.nRadius = nRadius;
	tCtx.ptGame = ptGame;
	tCtx.ptArea = NULL;
	tCtx.wFlags = wFlags;
	tCtx.nX = nX;
	tCtx.nY = nY;
	return MonsterSpawnAround(&tCtx);
}

UNIT *__fastcall MonsterSpawnMinion(GAME *ptGame, struct DRLGLOGICNODE *ptArea, UNIT *hLeader, int nClass, DWORD dwMode, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.dwUnitId = 0;
	tCtx.nClass = nClass;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = UnitGetPathRoom(hLeader);
	tCtx.ptGame = ptGame;
	tCtx.ptArea = ptArea;
	tCtx.nRadius = nRadius;
	tCtx.wFlags = wFlags;
	tCtx.nX = UnitReadX(hLeader);
	tCtx.nY = UnitReadY(hLeader);
	return MonsterSpawnAround(&tCtx);
}

UNIT *__fastcall MonsterSpawnInArea(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, int nX, int nY, int nClass, DWORD dwMode, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.nClass = nClass;
	tCtx.dwUnitId = 0;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = hRoom;
	tCtx.nRadius = nRadius;
	tCtx.ptArea = ptArea;
	tCtx.nX = nX;
	tCtx.ptGame = ptGame;
	tCtx.nY = nY;
	tCtx.wFlags = wFlags;
	return MonsterSpawnAround(&tCtx);
}

UNIT *__fastcall MonsterPlaceAt(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, DWORD dwMode, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.dwUnitId = 0;
	tCtx.nClass = nClass;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = hRoom;
	tCtx.nRadius = -1;
	tCtx.ptGame = ptGame;
	tCtx.ptArea = NULL;
	tCtx.wFlags = wFlags;
	tCtx.nX = nX;
	tCtx.nY = nY;
	return MonsterSpawnAround(&tCtx);
}

UNIT *__fastcall MonsterSpawnAt(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, DWORD dwMode, WORD wFlags)
{
	return MonsterPlaceAt(ptGame, hRoom, nX, nY, nClass, dwMode, wFlags);
}

UNIT *__fastcall MonsterSpawnWithArg(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, DWORD dwMode, DWORD dwUnitId, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.dwUnitId = dwUnitId;
	tCtx.ptArea = NULL;
	tCtx.nClass = nClass;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = hRoom;
	tCtx.nRadius = nRadius;
	tCtx.wFlags = wFlags;
	tCtx.ptGame = ptGame;
	tCtx.nX = nX;
	tCtx.nY = nY;
	return MonsterSpawnAround(&tCtx);
}

UNIT *__fastcall MonsterSpawnFromPopulation(GAME *ptGame, UNIT *hUnit, int nIndex, DWORD dwMode, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(hUnit);
	if (!DungeonRoomGetLevelIdChecked(hRoom))
		return NULL;
	tCtx.dwUnitId = 0;
	tCtx.nClass = MonsterResolvePopulationIndex(hRoom, nIndex);
	tCtx.dwMode = dwMode;
	tCtx.hRoom = UnitGetPathRoom(hUnit);
	tCtx.ptGame = ptGame;
	tCtx.ptArea = NULL;
	tCtx.nRadius = nRadius;
	tCtx.wFlags = wFlags;
	tCtx.nX = UnitReadX(hUnit);
	tCtx.nY = UnitReadY(hUnit);
	return MonsterSpawnAround(&tCtx);
}

BOOL __fastcall MonsterSpawnMinions(GAME *ptGame, UNIT *hLeader, int nClass, DWORD dwMode, int nRadius, int nCount, WORD wFlags)
{
	UNIT *hMinion;
	DWORD dwLeaderId;
	BOOL bSpawned;
	int i;

	if (!hLeader)
		return FALSE;
	dwLeaderId = UnitGetId(hLeader);
	bSpawned = FALSE;
	for (i = nCount; i > 0; i--)
	{
		hMinion = MonsterPlaceNear(ptGame, hLeader, nClass, dwMode, nRadius, wFlags);
		if (!hMinion)
			continue;
		bSpawned = TRUE;
		AiSetOwner(ptGame, hMinion, dwLeaderId, 1, 0, 0);
		AiAddMinion(ptGame, hLeader, hMinion);
	}
	return bSpawned;
}

BOOL __fastcall MonsterSpawnFormation(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, UNIT *hOwner, int nClass, DWORD dwMode, const FORMATIONPOINT *ptFormation, WORD wFlags)
{
	UNIT *hLeader, *hMonster;
	GAMEROOM *hLeaderRoom;
	DWORD dwLeaderId;
	BOOL bSpawned, bTest, bStepClass;
	int nCount, nKind, nPointX, nPointY, i;

	bSpawned = FALSE;
	hLeader = NULL;
	bTest = FALSE;
	bStepClass = FALSE;
	if (ptFormation->nKind & 1)
		bStepClass = TRUE;
	if (wFlags & 1)
		bTest = TRUE;
	nCount = ptFormation->nX;
	for (i = 0; i < nCount; i++)
	{
		ptFormation++;
		if (bTest)
			nKind = 4;
		else
			nKind = ptFormation->nKind;
		switch (nKind)
		{
		case 1:
			hMonster = MonsterPlaceAt(ptGame, hRoom, ptFormation->nX + nX, ptFormation->nY + nY, nClass, dwMode, 0);
			if (hMonster)
				AiSetOwner(ptGame, hMonster, UnitGetId(hMonster), 1, 1, 0);
			hLeader = hMonster;
			if (hMonster)
				bSpawned = TRUE;
			break;
		case 2:
			hMonster = MonsterPlaceAt(ptGame, hRoom, ptFormation->nX + nX, ptFormation->nY + nY, nClass, dwMode, 0);
			if (hMonster)
				AiSetOwner(ptGame, hMonster, UnitGetId(hMonster), 1, 1, 1);
			hLeader = hMonster;
			if (hMonster)
				bSpawned = TRUE;
			break;
		case 5:
			if (!hOwner)
				break;
			hMonster = MonsterPlaceAt(ptGame, hRoom, ptFormation->nX + nX, ptFormation->nY + nY, nClass, dwMode, 0);
			if (!hMonster)
				break;
			AiSetOwner(ptGame, hMonster, UnitGetId(hOwner), UnitGetType(hOwner), 0, 0);
			bSpawned = TRUE;
			break;
		case 3:
			if (!hLeader)
				break;
			nPointY = ptFormation->nY + nY;
			nPointX = ptFormation->nX + nX;
			hLeaderRoom = UnitGetPathRoom(hLeader);
			dwLeaderId = UnitGetId(hLeader);
			hMonster = MonsterPlaceAt(ptGame, hLeaderRoom, nPointX, nPointY, nClass, dwMode, 0);
			if (!hMonster)
				break;
			AiSetOwner(ptGame, hMonster, dwLeaderId, 1, 0, 0);
			AiAddMinion(ptGame, hLeader, hMonster);
			bSpawned = TRUE;
			break;
		case 0:
			if (MonsterPlaceAt(ptGame, hRoom, ptFormation->nX + nX, ptFormation->nY + nY, nClass, dwMode, wFlags))
				bSpawned = TRUE;
			break;
		case 4:
			bSpawned = TRUE;
			if (!MonsterPlaceAt(ptGame, hRoom, ptFormation->nX + nX, ptFormation->nY + nY, nClass, dwMode, wFlags))
				return FALSE;
			break;
		}
		if (bStepClass)
			nClass++;
	}
	return bSpawned;
}

BOOL __fastcall MonsterSpawnFormationAt(GAME *ptGame, GAMEROOM *hRoom, DWORD dwUnused1, DWORD dwUnused2, UNIT *hUnit, int nClass, WORD wFlags)
{
	int nX, nY;
	BOOL bRet;

	bRet = FALSE;
	if (nClass == 340)
	{
		if (!hUnit)
			return bRet;
		nX = UnitReadX(hUnit);
		nY = UnitReadY(hUnit);
		bRet = MonsterSpawnFormation(ptGame, hRoom, nX, nY, NULL, 340, 8, (const FORMATIONPOINT *)sganUniqueFormation154, wFlags);
	}
	return bRet;
}

BOOL __fastcall MonsterUniqueSpawnGroup(GAME *ptGame, UNIT *hLeader, int nClass, DWORD dwMode, int nCount, int nKind, WORD wFlags)
{
	GAMEROOM *hRoom;
	int nSpotX, nSpotY;
	UNIT *hMinion;
	DWORD dwLeaderId;
	BOOL bSpawned;
	int nX, nY, nIndex, i;

	if (!hLeader)
		return FALSE;
	if (nKind < 0 || nKind > 2)
		nKind = 0;
	bSpawned = FALSE;
	hRoom = UnitGetPathRoom(hLeader);
	dwLeaderId = UnitGetId(hLeader);
	nX = UnitReadX(hLeader);
	nY = UnitReadY(hLeader);
	nIndex = SeedRoll(&hLeader->tSeed, 6);
	for (i = nCount; i > 0; i--)
	{
		nSpotX = sgatUniqueGroupOffsets[nKind][nIndex].nX + nX;
		nSpotY = sgatUniqueGroupOffsets[nKind][nIndex].nY + nY;
		nIndex = (nIndex + 5) % 6;
		hMinion = MonsterPlaceAt(ptGame, hRoom, nSpotX, nSpotY, nClass, dwMode, wFlags);
		if (!hMinion)
			continue;
		bSpawned = TRUE;
		AiSetOwner(ptGame, hMinion, dwLeaderId, 1, 0, 0);
		AiAddMinion(ptGame, hLeader, hMinion);
	}
	return bSpawned;
}

#define bMonTot bNumMon

BOOL __fastcall MonsterSpawnAtMissile(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY)
{
	LEVELDATAREC *ptLevelData;
	MONSPAWNCTX tCtx;
	int nClass, nIndex, i;

	ptLevelData = LvlTblsGetLevelData(DungeonRoomGetLevelId(hRoom));
	nClass = -1;
#line 1210
	D2WARN(ptLevelData->bMonTot);
	if (!ptLevelData->bMonTot)
		return FALSE;
	nIndex = SeedRoll(RoomReadSeed(hRoom), ptLevelData->bMonTot);
	for (i = 0; i < ptLevelData->bMonTot; i++)
	{
		nIndex++;
		if (nIndex >= ptLevelData->bMonTot)
			nIndex = 0;
		nClass = ptLevelData->mon[nIndex];
		if (MonStatsGetRec(nClass)->abFlags[0] & gdwBitMasks[MONSTATS_FLAG_isSpawn])
			break;
	}
	if (nClass == -1)
		return FALSE;
#line 1233
	D2WARN(i < ptLevelData->bMonTot);
	if (i >= ptLevelData->bMonTot)
		return FALSE;
	tCtx.dwUnitId = 0;
	tCtx.hRoom = hRoom;
	tCtx.ptArea = NULL;
	tCtx.wFlags = 0;
	tCtx.nClass = nClass;
	tCtx.dwMode = 1;
	tCtx.nRadius = 5;
	tCtx.ptGame = ptGame;
	tCtx.nX = nX;
	tCtx.nY = nY;
	return MonsterSpawnAround(&tCtx) != NULL;
}
