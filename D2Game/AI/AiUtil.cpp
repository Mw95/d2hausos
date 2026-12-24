/* The statement logic of the search callbacks, AiUtilThreat, AiFind with its walks, AiFindCommandTarget, AiPreferTarget, AiIsHostileTarget, AiFindTarget (the distance part), AiSetMonTeleportFlag, AiThinkSees and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\Ai\\AiUtil.cpp"
#include "../D2game.h"
#include "../MONSTER/Monster.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterRead.h"
#include "../MONSTER/MonsterUnique.h"
#include "../SKILLS/Skills.h"
#include "../UNIT/SUnit.h"
#include "AiGeneral.h"
#include "AiUtil.h"
#include "AiThink.h"
#define ALIGN_PLAYERS			2
#define ALIGN_MONSTERS			0

#define AISCARE_SKILL			77
#define AIFIND_NONE				2147483647
#define AIFIND_KINDS			13
#define AITARGET_PLAYER_LISTS	8
#define AITARGET_LIST_FURTHER	8
#define AITARGET_LIST_LAST		9
#define AITARGET_RANGE			55
#define AITARGET_NEAR			35
#define AITHREAT_PLAYER			14
#define AIFIND_SIGHT_RANGE		48
#define AISIGHT_MASK			2053

struct AIFINDMINION
{
 	PFNAIFIND	pfnFind;
 	GAME		*ptGame;
 	UNIT		*hUnit;
 	AIFINDRECORD	*pArg;
};
typedef struct AIFINDMINION AIFINDMINION;

BOOL __fastcall AiIsHostileTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget);

static __inline int AiUtilHalfSpan(int nDx, int nDy)
{
	return nDx > nDy ? (nDy + nDx * 2) / 2 : (nDx + nDy * 2) / 2;
}

int __fastcall AiThinkDistance(UNIT *hUnit, UNIT *hTarget)
{
	int nDx;
	int nDy;
	int nSize;

	nDx = UnitReadX(hUnit) - UnitReadX(hTarget);
	nDy = UnitReadY(hUnit) - UnitReadY(hTarget);
	if (nDx < 0)
		nDx = -nDx;
	if (nDy < 0)
		nDy = -nDy;
	nSize = UnitGetSizeX(hUnit);
	nDx -= nSize;
	nDy -= nSize;
	if (nDx < 0)
		nDx = 0;
	if (nDy < 0)
		nDy = 0;
	return AiUtilHalfSpan(nDx, nDy);
}
int __fastcall AiThinkEdgeDistance(UNIT *hUnit, int nX, int nY)
{
	int nDx;
	int nDy;
	int nSize;

	nDx = UnitReadX(hUnit) - nX;
	nDy = UnitReadY(hUnit) - nY;
	if (nDx < 0)
		nDx = -nDx;
	if (nDy < 0)
		nDy = -nDy;
	nSize = ((UnitGetSizeX(hUnit) >> 1) + 1);
	nDx -= nSize;
	nDy -= nSize;
	if (nDx < 0)
		nDx = 0;
	if (nDy < 0)
		nDy = 0;
	return AiUtilHalfSpan(nDx, nDy);
}
__inline int __fastcall AiThinkUnitPointDistance(UNIT *hUnit, int nX, int nY)
{
	int nDx;
	int nDy;

	nDx = UnitReadX(hUnit) - nX;
	nDy = UnitReadY(hUnit) - nY;
	if (nDx < 0)
		nDx = -nDx;
	if (nDy < 0)
		nDy = -nDy;
	return nDx > nDy ? (nDy + nDx * 2) / 2 : (nDx + nDy * 2) / 2;
}
int __fastcall AiThinkPointDistance(UNIT *hUnit, int nX, int nY)
{
	void *hPath;
	int nDx;
	int nDy;

#line 255
	D2ASSERT(hUnit);
	hPath = hUnit->ptPath;
#line 258
	D2ASSERT(hPath);
	nDx = PathGetGameX(hPath) - nX;
	if (nDx < 0)
		nDx = -nDx;
	nDy = PathGetGameY(hPath) - nY;
	if (nDy < 0)
		nDy = -nDy;
	return AiUtilHalfSpan(nDx, nDy);
}

BOOL __fastcall AiThinkSees(UNIT *hUnit, UNIT *hTarget)
{
	int nDist;
	int nStep;
	DWORD nTargetX;
	DWORD nTargetY;
	int nDx;
	int nDy;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	{
	BYTE abStep[25] = { 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 };
	nDist = AiThinkDistance(hUnit, hTarget);
	if (nDist >= 25)
		nStep = 3;
	else
		nStep = abStep[nDist];
	nTargetX = UnitReadX(hTarget);
	nTargetY = UnitReadY(hTarget);
	nDx = UnitReadX(hUnit) - nTargetX;
	nDy = UnitReadY(hUnit) - nTargetY;
	if (nDx < 0)
		nDx = -nStep;
	else if (nDx > 0)
		nDx = nStep;
	if (nDy < 0)
		nDy = -nStep;
	else if (nDy > 0)
		nDy = nStep;
	if (!UnitTestLineBlockedToPoint(hUnit, nTargetX, nTargetY, AISIGHT_MASK))
		return TRUE;
	if (!UnitTestLineBlockedToPoint(hUnit, nTargetX - nDy, nTargetY + nDx, AISIGHT_MASK))
		return TRUE;
	return !UnitTestLineBlockedToPoint(hUnit, nTargetX + nDy, nTargetY - nDx, AISIGHT_MASK);
	}
}

UNIT * __fastcall AiFindAllyFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;

	if (hUnit == hCandidate || UnitGetType(hCandidate) != UNIT_MONSTER)
		return NULL;
	if (SUnitIsDead(hCandidate))
		return NULL;
	nDist = AiThinkDistance(hUnit, hCandidate);
	if (nDist >= ptFind->tNearest.nMax)
		return NULL;
	if (SUnitIsHostile(ptGame, hUnit, hCandidate))
		return NULL;
	ptFind->tNearest.nCount++;
	if (nDist < ptFind->tNearest.nDist)
	{
		ptFind->tNearest.nDist = nDist;
		ptFind->tNearest.hUnit = hCandidate;
	}
	return NULL;
}

UNIT * __fastcall AiFindDyingFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (UnitGetType(hCandidate) != UNIT_MONSTER)
		return NULL;
	if (UnitGetMode(hCandidate) != MONMODE_DEATH)
		return NULL;
	return (DWORD)AiThinkDistance(hCandidate, hUnit) < ptFind->dwMax ? hCandidate : NULL;
}

static int AiUtilThreat(UNIT *hUnit);	/* FIT: static (extern before) only for the fold order of the link; its word has no witness */
static __inline int AiUtilThreat(UNIT *hUnit)
{
	MONSTATS *ptStats;

	if (hUnit == NULL)
		return 0;
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		return AITHREAT_PLAYER;
	case UNIT_MONSTER:
		ptStats = MonStatsGetRec(UnitGetClass(hUnit));
		if (ptStats == NULL)
			return 0;
		return ptStats->threat;
	}
	return 0;
}

static __inline BOOL AiUtilIsFighter(UNIT *hUnit)
{
	if (hUnit == NULL)
		return FALSE;
	switch ((int)UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		return TRUE;
	}
	return FALSE;
}

static __inline BOOL AiUtilIsFoe(GAME *ptGame, UNIT *hUnit, UNIT *hTarget);
static __inline BOOL AiUtilIsFoe(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	if (!AiUtilIsFighter(hTarget))
		return FALSE;
	if (SUnitIsDead(hTarget))
		return FALSE;
	if (!UnitReadFlag0(hTarget, UNITFLAG0_TARGET))
		return FALSE;
	return SUnitIsHostile(ptGame, hUnit, hTarget);
}

UNIT * __fastcall AiFindNearFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;
	int nThreat;
	AIGENERAL *ptAi;
	int nX;
	int nY;

	if (hCandidate == NULL)
		return NULL;
	if (AiUtilIsFoe(ptGame, hUnit, hCandidate))
	{
		nDist = AiThinkDistance(hCandidate, hUnit);
		if (nDist > ptFind->tNear.nMax)
			return NULL;
		nThreat = AiUtilThreat(hCandidate);
		if (nThreat > 1)
		{
			if (nDist >= ptFind->tNear.nDist)
				return NULL;
		}
		else if (nDist >= ptFind->tNear.nDist2)
			return NULL;
		if (ptFind->tNear.bCheck && UnitTestLineBlocked(hCandidate, hUnit, 4))
			return NULL;
		if (nThreat > 1)
		{
			ptFind->tNear.hUnit = hCandidate;
			ptFind->tNear.nDist = nDist;
		}
		else
		{
			ptFind->tNear.hUnit2 = hCandidate;
			ptFind->tNear.nDist2 = nDist;
		}
		return NULL;
	}
	if (UnitGetType(hCandidate) == UNIT_MONSTER && UnitGetType(hUnit) != UNIT_PLAYER && StatsUnitGetAlignment(hUnit) == ALIGNMENT_BAD && ptFind->tNear.bCheck && !MonsterUnitTestFieldC(hCandidate))
	{
		ptAi = MonsterReadAi(hCandidate);
		if (ptAi->wFlags & AIFLAG_08)
		{
			nY = UnitReadY(hCandidate);
			nX = UnitReadX(hCandidate);
			if (ptFind->tNear.nLogic == DungeonGetLogicValue(UnitGetPathRoom(hCandidate), nX, nY))
			{
				ptAi->wFlags |= AIFLAG_08;
				ptFind->tNear.bCheck = FALSE;
			}
		}
	}
	return NULL;
}

UNIT * __fastcall AiFindHostileFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;
	int nThreat;

	if (!AiIsHostileTarget(ptGame, hUnit, hCandidate))
		return NULL;
	nDist = AiThinkDistance(hCandidate, hUnit);
	if (nDist > AIFIND_SIGHT_RANGE)
		return NULL;
	nThreat = AiUtilThreat(hCandidate);
	if (nThreat > 1)
	{
		if (nDist >= ptFind->tPair.nDist)
			return NULL;
	}
	else if (nDist >= ptFind->tPair.nDist2)
		return NULL;
	if (UnitTestLineBlocked(hCandidate, hUnit, 4))
		return NULL;
	if (nThreat > 1)
	{
		ptFind->tPair.hUnit = hCandidate;
		ptFind->tPair.nDist = nDist;
		return NULL;
	}
	ptFind->tPair.hUnit2 = hCandidate;
	ptFind->tPair.nDist2 = nDist;
	return NULL;
}

BOOL __fastcall AiIsHostileTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	if (!AiUtilIsFighter(hUnit) || !AiUtilIsFighter(hTarget))
		return FALSE;
	if (SUnitIsDead(hTarget))
		return FALSE;
	if (SUnitIsDead(hUnit))
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
		return FALSE;
	if (!UnitReadFlag0(hTarget, UNITFLAG0_TARGET))
		return FALSE;
	if (StatsGetState(hTarget, STATE_INVIS))
	{
		switch (UnitGetType(hTarget))
		{
		case UNIT_PLAYER:
			if (SeedRoll(&hTarget->tSeed, 100) < 80 && !UnitTestPositionClear(hUnit, hTarget, 0))
				return FALSE;
			break;
		case UNIT_MONSTER:
			if (UnitTestPositionClear(hUnit, hTarget, 0))
				return FALSE;
			break;
		}
	}
	return SUnitIsHostile(ptGame, hUnit, hTarget);
}

UNIT * __fastcall AiFindHostileButFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;

	if (hCandidate == ptFind->tExcl.hExclude)
		return NULL;
	if (!AiIsHostileTarget(ptGame, hUnit, hCandidate))
		return NULL;
	nDist = AiThinkDistance(hCandidate, hUnit);
	if (nDist > AIFIND_SIGHT_RANGE)
		return NULL;
	if (AiUtilThreat(hCandidate) <= 1 || nDist >= ptFind->tExcl.nDist)
		return NULL;
	if (UnitTestLineBlocked(hCandidate, hUnit, 4))
		return NULL;
	ptFind->tExcl.hUnit = hCandidate;
	ptFind->tExcl.nDist = nDist;
	return NULL;
}

UNIT * __fastcall AiFindHostileSeenFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;

	if (hCandidate == ptFind->tExcl.hExclude)
		return NULL;
	if (!AiUtilIsFoe(ptGame, hUnit, hCandidate))
		return NULL;
	nDist = AiThinkDistance(hCandidate, hUnit);
	if (nDist > AIFIND_SIGHT_RANGE)
		return NULL;
	if (AiUtilThreat(hCandidate) <= 1 || nDist >= ptFind->tExcl.nDist)
		return NULL;
	if (AiThinkSees(hUnit, hCandidate))
	{
		ptFind->tExcl.hUnit = hCandidate;
		ptFind->tExcl.nDist = nDist;
	}
	return NULL;
}

UNIT * __fastcall AiFindObjectFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDx;
	int nDy;
	int nDist;

	if (UnitGetType(hCandidate) == UNIT_OBJECT && UnitIsDoor(hCandidate) && !UnitGetMode(hCandidate))
	{
		nDx = UnitReadX(hCandidate) - UnitReadX(hUnit);
		nDy = UnitReadY(hCandidate) - UnitReadY(hUnit);
		nDist = nDx * nDx + nDy * nDy;
		if (nDist < ptFind->tUnit.nDist)
		{
			ptFind->tUnit.hUnit = hCandidate;
			ptFind->tUnit.nDist = nDist;
		}
	}
	return NULL;
}

UNIT * __fastcall AiFindDeadMinionFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;

	nDist = AiThinkDistance(hUnit, hCandidate);
	if (nDist > ptFind->tDead.nMax)
		return NULL;
	if (UnitGetType(hCandidate) == UNIT_MONSTER && UnitGetMode(hCandidate) == MONMODE_DEAD && UnitReadFlag0(hCandidate, 2) && !StatsUnitTestStateGroupC(hCandidate) && AiGetOwner(hCandidate) == hUnit)
	{
		ptFind->tDead.nCount++;
		ptFind->tDead.hUnit = hCandidate;
		ptFind->tDead.nDist = nDist;
	}
	return NULL;
}

UNIT * __fastcall AiCountClassFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (UnitGetType(hCandidate) == UNIT_MONSTER && UnitGetClass(hCandidate) == (int)ptFind->tClass.dwClassId && !SUnitIsDead(hCandidate) && AiThinkDistance(hUnit, hCandidate) <= ptFind->tClass.nMax)
		ptFind->tClass.nCount++;
	return NULL;
}

static const AIFINDKIND sgatAiFindKinds[AIFIND_KINDS] =
{
	{ 0, NULL },
	{ 0, NULL },
	{ 1, NULL },
	{ 0, AiFindAllyFn },
	{ 0, AiFindDyingFn },
	{ 2, AiFindNearFn },
	{ 0, AiFindHostileFn },
	{ 0, AiFindHostileButFn },
	{ 0, AiFindObjectFn },
	{ 3, AiFindDeadMinionFn },
	{ 3, NULL },
	{ 2, AiFindHostileSeenFn },
	{ 0, AiCountClassFn },
};

__inline UNIT * __fastcall AiFindInRooms(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind)
{
	GAMEROOM **pptRooms;
	int dwRooms;
	DWORD i;
	UNIT *hCandidate;
	UNIT *hFound;
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return NULL;
	DungeonRoomGetNear(hRoom, &pptRooms, &dwRooms);
	for (i = 0; i < dwRooms; i++)
	{
		for (hCandidate = pptRooms[i]->ptUnitFirst; hCandidate; hCandidate = hCandidate->ptRoomNext)
		{
			hFound = pfnFind(ptGame, hUnit, hCandidate, pArg);
			if (hFound)
				return hFound;
		}
	}
	return NULL;
}

static __inline UNIT * __fastcall AiFindPlayersInView(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind)
{
	GAMEROOM **pptRooms;
	int dwRooms;
	DWORD i;
	DWORD j;
	DWORD dwClients;
	struct CLIENT **phClients;
	UNIT *hPlayer;
	UNIT *hFound;
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return NULL;
	DungeonRoomGetNear(hRoom, &pptRooms, &dwRooms);
	for (i = 0; i < dwRooms; i++)
	{
		phClients = pptRooms[i]->phClients;
		dwClients = pptRooms[i]->nNumClients;
		for (j = 0; j < dwClients; j++)
		{
			hPlayer = ClientGetPlayerUnit(phClients[j], FALSE);
			if (hPlayer)
			{
				hFound = pfnFind(ptGame, hUnit, hPlayer, pArg);
				if (hFound)
					return hFound;
			}
		}
	}
	return NULL;
}

__inline UNIT * __fastcall AiFindInViewedRooms(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind);

static __inline UNIT * __fastcall AiFindMinions(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind)
{
	AIFINDMINION tFind;
	UNIT *hOwner;
	UNIT *hFound;

	hOwner = AiGetOwner(hUnit);
	if (UnitGetType(hOwner) != UNIT_MONSTER)
		return NULL;
	tFind.pArg = pArg;
	hFound = NULL;
	tFind.pfnFind = pfnFind;
	tFind.ptGame = ptGame;
	tFind.hUnit = hUnit;
	AiForEachMinion(hOwner, (DWORD)&tFind, (DWORD)&hFound, AiFindMinionFn);
	return hFound;
}

__inline UNIT * __fastcall AiFind(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind, int nKind)
{
	int nSearch;

	nSearch = sgatAiFindKinds[nKind].nSearch;
	if (sgatAiFindKinds[nKind].pfnFind)
		pfnFind = sgatAiFindKinds[nKind].pfnFind;
	if (pfnFind == NULL)
		return NULL;
	switch (nSearch)
	{
	case 1:
		return AiFindPlayersInView(ptGame, hUnit, pArg, pfnFind);
	case 2:
		return AiFindInViewedRooms(ptGame, hUnit, pArg, pfnFind);
	case 3:
		return AiFindMinions(ptGame, hUnit, pArg, pfnFind);
	default:
		return AiFindInRooms(ptGame, hUnit, pArg, pfnFind);
	}
}

void __fastcall AiFindMinionFn(UNIT *hMinion, DWORD dwFind, DWORD dwResult)
{
	AIFINDMINION *ptFind;
	UNIT **phResult;
	UNIT *hFound;
	GAME *ptGame;
	UNIT *hUnit;
	PFNAIFIND pfnFind;

	ptFind = (AIFINDMINION *)dwFind;
	phResult = (UNIT **)dwResult;
	hFound = *phResult;
	if (hFound)
		return;
	ptGame = ptFind->ptGame;
	hUnit = ptFind->hUnit;
	pfnFind = ptFind->pfnFind;
	hFound = pfnFind(ptGame, hUnit, hMinion, ptFind->pArg);
	if (hFound)
		*phResult = hFound;
}

static __inline BOOL AiUnitIsType(UNIT *hUnit, int eType)
{
	return UnitGetType(hUnit) == eType;
}

__inline DRLGLOGICNODE *AiReadArea(UNIT *hUnit)
{
	if (!AiUnitIsType(hUnit, UNIT_MONSTER))
		return NULL;
	if (hUnit->uTypeData.ptMonsterData)
		return hUnit->uTypeData.ptMonsterData->ptArea;
	return NULL;
}

static __inline void AiFindSetRange(GAME *ptGame, UNIT *hUnit, DWORD *pdwRange)
{
	MONSTATS *ptStats;

	*pdwRange = AITARGET_NEAR;
	ptStats = MonsterReadStats(hUnit);
	if (ptStats)
	{
		if (ptStats->aidist[ptGame->bDifficultyLevel])
			*pdwRange = ptStats->aidist[ptGame->bDifficultyLevel];
	}
}

UNIT * __fastcall AiFindTarget(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, int *pnDist, DWORD *pdwDir)
{
	AIFINDRECORD tFind;
	TARGET **pptList;
	TARGET *ptTargetNode;
	DRLGLOGICNODE *ptArea;
	UNIT *hTarget;
	UNIT *hBest;
	UNIT *hLast;
	GAMEROOM *hRoom;
	DWORD dwDist;
	DWORD dwBest;
	DWORD dwLast;
	DWORD dwNearest;
	BOOL bAreaFlag;
	BOOL bCheck;
	BOOL bForceCheck;
	BYTE bAct;
	int nLogic;
	int nX;
	int nY;
	int i;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return NULL;
	ptArea = NULL;
	bAreaFlag = FALSE;
	bForceCheck = AiRecordTestFlags(ptAi, AIFLAG_40);
	if (bForceCheck)
		bCheck = TRUE;
	else if (DungeonRoomGetKindFlag(hRoom))
		bCheck = FALSE;
	else
	{
		bCheck = !AiRecordTestFlags(ptAi, AIFLAG_08);
		if (AiUnitIsType(hUnit, UNIT_MONSTER))
		{
			ptArea = AiReadArea(hUnit);
			if (bCheck && ptArea)
			{
				bAreaFlag = ptArea->fSkipTargetCheck;
				bCheck = !bAreaFlag;
			}
		}
	}
	if (bForceCheck)
		AiRecordSetFlags(ptAi, AIFLAG_40, FALSE);
	hBest = NULL;
	dwNearest = AIFIND_NONE;
	if (!AiFindCommandTarget(ptGame, hUnit, bCheck, FALSE, &hBest, (int *)&dwBest))
	{
		if (StatsUnitGetAlignment(hUnit) == ALIGN_MONSTERS)
		{
			ptTargetNode = ptGame->aptTargetList[0];
			pptList = ptGame->aptTargetList;
			hBest = NULL;
			AiFindSetRange(ptGame, hUnit, &dwBest);
			bAct = hUnit->bAct;
			nX = UnitReadX(hUnit);
			nY = UnitReadY(hUnit);
			for (i = 0; i < AITARGET_PLAYER_LISTS; i++)
			{
				if (ptTargetNode)
				{
					hTarget = ptTargetNode->hUnit;
#line 1514
					D2ASSERT(UnitGetType(ptTargetNode->hUnit) == UNIT_PLAYER);
					if (bAct == hTarget->bAct && UnitGetPathRoom(hTarget) && !DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
					{
						dwDist = AiThinkUnitPointDistance(hTarget, nX, nY);
						if (dwDist < dwNearest)
							dwNearest = dwDist;
						if (dwDist < AITARGET_RANGE)
						{
							if (SUnitIsDead(hTarget))
								dwDist = AIFIND_NONE;
							for (;;)
							{
								if (dwDist < dwBest && (!bCheck || !UnitTestLineBlocked(hUnit, hTarget, 4)))
								{
									dwBest = dwDist;
									hBest = hTarget;
								}
								ptTargetNode = ptTargetNode->ptNext;
								if (ptTargetNode == NULL)
									break;
								hTarget = ptTargetNode->hUnit;
								dwDist = AiThinkUnitPointDistance(hTarget, nX, nY);
							}
						}
					}
				}
				ptTargetNode = *++pptList;
			}
			while (ptTargetNode)
			{
				hTarget = ptTargetNode->hUnit;
				if (bAct == hTarget->bAct)
				{
					dwDist = AiThinkUnitPointDistance(hTarget, nX, nY);
					if (dwDist < dwBest && (!bCheck || !UnitTestLineBlocked(hUnit, hTarget, 4)))
					{
						dwBest = dwDist;
						hBest = hTarget;
					}
				}
				ptTargetNode = ptTargetNode->ptNext;
			}
			ptTargetNode = pptList[1];
			hLast = NULL;
			dwLast = AIFIND_NONE;
			while (ptTargetNode)
			{
				hTarget = ptTargetNode->hUnit;
				if (bAct == hTarget->bAct)
				{
					dwDist = AiThinkUnitPointDistance(hTarget, nX, nY);
					if (dwDist < dwLast && (!bCheck || !UnitTestLineBlocked(hUnit, hTarget, 4)))
					{
						dwLast = dwDist;
						hLast = hTarget;
					}
				}
				ptTargetNode = ptTargetNode->ptNext;
			}
			if (hLast && AiPreferTarget(hUnit, &hBest, (int *)&dwBest, hLast, dwLast))
			{
				hBest = hLast;
				dwBest = dwLast;
			}
		}
		else
		{
			nLogic = DungeonGetLogicValue(hRoom, UnitReadX(hUnit), UnitReadY(hUnit));
			tFind.tNear.hUnit = NULL;
			tFind.tNear.nDist = AIFIND_NONE;
			tFind.tNear.bCheck = bCheck;
			tFind.tNear.nMax = AITARGET_NEAR;
			tFind.tNear.nLogic = nLogic;
			tFind.tNear.hUnit2 = NULL;
			tFind.tNear.nDist2 = AIFIND_NONE;
			AiFind(ptGame, hUnit, &tFind, NULL, 5);
			if (tFind.tNear.hUnit2 && AiPreferTarget(hUnit, &tFind.tNear.hUnit, &tFind.tNear.nDist, tFind.tNear.hUnit2, tFind.tNear.nDist2))
			{
				hBest = tFind.tNear.hUnit2;
				dwBest = tFind.tNear.nDist2;
			}
			else
			{
				hBest = tFind.tNear.hUnit;
				dwBest = tFind.tNear.nDist;
			}
		}
	}
	if (hBest == NULL)
	{
		*pdwDir = 0;
		*pnDist = dwNearest;
		return NULL;
	}
	if (StatsUnitGetAlignment(hUnit) != ALIGN_PLAYERS)
	{
		AiRecordSetFlags(ptAi, AIFLAG_08, TRUE);
		if (ptArea)
			ptArea->fSkipTargetCheck = !bAreaFlag;
	}
	*pdwDir = UnitTestPositionClear(hUnit, hBest, 0);
	*pnDist = dwBest;
	return hBest;
}

BOOL __fastcall AiPreferTarget(UNIT *hUnit, UNIT **phBest, int *pnDist, UNIT *hOther, int nOtherDist)
{
	AIFINDRECORD tFind;
	UNIT *hBest;
	void *ptPath;
	DWORD dwType;
	UNIT *hTarget;
	DWORD dwX;
	DWORD dwY;

	if (UnitGetType(hUnit) == UNIT_PLAYER || hOther == NULL)
		return FALSE;
	hBest = *phBest;
	if (hBest == NULL)
		return TRUE;
	if (nOtherDist <= 5)
	{
		ptPath = hUnit->ptPath;
		dwType = PathGetType(ptPath);
		hTarget = PathGetTarget(ptPath);
		dwX = PathGetTargetX(ptPath);
		dwY = PathGetTargetY(ptPath);
		PathSetTarget(ptPath, hBest);
		PathSetType(ptPath, 2);
		PathCompute(ptPath, hUnit, 0);
		PathSetTarget(ptPath, hTarget);
		PathSetTargetCoord(ptPath, dwX, dwY);
		PathSetType(ptPath, dwType);
		if (!PathGetStepCount(ptPath))
		{
			tFind.tExcl.hUnit = NULL;
			tFind.tExcl.nDist = AIFIND_NONE;
			tFind.tExcl.hExclude = hBest;
			AiFind(SUnitGetGame(hUnit), hUnit, &tFind, NULL, 7);
			if (tFind.tExcl.hUnit == NULL || tFind.tExcl.nDist >= 20)
				return TRUE;
			*phBest = tFind.tExcl.hUnit;
			*pnDist = tFind.tExcl.nDist;
		}
	}
	return FALSE;
}

static __inline BOOL AiUtilIsAlive(UNIT *hUnit)
{
	if (hUnit == NULL)
		return FALSE;
	switch ((int)UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		return !SUnitIsDead(hUnit);
	case UNIT_MISSILE:
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall AiFindCommandTarget(GAME *ptGame, UNIT *hUnit, BOOL bCheck, BOOL bSight, UNIT **phTarget, int *pnDist)
{
	AIFINDRECORD tFind;
	UNIT *hTarget;
	DWORD dwAlign;
	int nCmd;
	int nDist;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	nCmd = MonsterAIGetTargetCmd(hUnit);
	if (!nCmd)
		return FALSE;
	switch (nCmd)
	{
	case 1:
		hTarget = SUnitFind(ptGame, UNIT_PLAYER, MonsterAIGetTargetCmdArg(hUnit));
		if (hTarget == NULL)
			break;
		nDist = AiThinkDistance(hTarget, hUnit);
		if (bSight && UnitTestLineBlocked(hTarget, hUnit, 4))
			hTarget = NULL;
		break;
	case 2:
		hTarget = SUnitFind(ptGame, UNIT_MONSTER, MonsterAIGetTargetCmdArg(hUnit));
		if (hTarget == NULL)
			break;
		nDist = AiThinkDistance(hTarget, hUnit);
		if (bSight && UnitTestLineBlocked(hTarget, hUnit, 4))
			hTarget = NULL;
		break;
	case 4:
		hTarget = SUnitFind(ptGame, UNIT_MISSILE, MonsterAIGetTargetCmdArg(hUnit));
		if (hTarget == NULL)
			break;
		nDist = AiThinkDistance(hTarget, hUnit);
		if (bSight && UnitTestLineBlocked(hTarget, hUnit, 4))
			hTarget = NULL;
		break;
	case 3:
		dwAlign = StatsUnitGetAlignment(hUnit);
		if (dwAlign == ALIGNMENT_NEUTRAL)
		{
			if (SeedStep(&hUnit->tSeed) & 1)
				SUnitSetAlignment(hUnit, ALIGNMENT_GOOD, TRUE);
			else
				SUnitSetAlignment(hUnit, ALIGNMENT_BAD, TRUE);
		}
		else if (SeedStep(&hUnit->tSeed) & 1)
		{
			if (dwAlign == ALIGNMENT_BAD)
				SUnitSetAlignment(hUnit, ALIGNMENT_GOOD, TRUE);
			else if (dwAlign == ALIGNMENT_GOOD)
				SUnitSetAlignment(hUnit, ALIGNMENT_BAD, TRUE);
		}
		tFind.tNear.hUnit = NULL;
		tFind.tNear.nDist = AIFIND_NONE;
		if (!bSight)
		{
			tFind.tNear.nLogic = DungeonGetLogicValue(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit));
			tFind.tNear.bCheck = bCheck;
			tFind.tNear.nMax = AITARGET_NEAR;
			tFind.tNear.hUnit2 = NULL;
			tFind.tNear.nDist2 = AIFIND_NONE;
			AiFind(ptGame, hUnit, &tFind, NULL, 5);
		}
		else
		{
			tFind.tPair.hUnit2 = NULL;
			tFind.tPair.nDist2 = AIFIND_NONE;
			AiFind(ptGame, hUnit, &tFind, NULL, 6);
		}
		hTarget = tFind.tNear.hUnit;
		nDist = tFind.tNear.nDist;
		SUnitSetAlignment(hUnit, (BYTE)dwAlign, TRUE);
		break;
	default:
		hTarget = NULL;
		break;
	}
	if (AiUtilIsAlive(hTarget))
	{
		*phTarget = hTarget;
		*pnDist = nDist;
		return TRUE;
	}
	MonsterAIClearTargetCmd(hUnit);
	return FALSE;
}

__inline UNIT * __fastcall AiFindInViewedRooms(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind)
{
	GAMEROOM **pptRooms;
	int dwRooms;
	DWORD i;
	UNIT *hCandidate;
	UNIT *hFound;
	GAMEROOM *hRoom;

	if (!AiUtilIsFighter(hUnit))
		return NULL;
	if (SUnitIsDead(hUnit))
		return NULL;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return NULL;
	DungeonRoomGetNear(hRoom, &pptRooms, &dwRooms);
	for (i = 0; i < dwRooms; i++)
	{
		if (DungeonRoomIsTown(pptRooms[i]) || !pptRooms[i]->nNumClients)
			continue;
		for (hCandidate = pptRooms[i]->ptUnitFirst; hCandidate; hCandidate = hCandidate->ptRoomNext)
		{
			hFound = pfnFind(ptGame, hUnit, hCandidate, pArg);
			if (hFound)
				return hFound;
		}
	}
	return NULL;
}

UNIT * __fastcall AiFindTargetInSight(GAME *ptGame, UNIT *hUnit, int *pnDist, DWORD *pdwDir)
{
	AIFINDRECORD tFind;
	UNIT *hBest;
	int nDist;

	if (!AiFindCommandTarget(ptGame, hUnit, FALSE, TRUE, &hBest, &nDist))
	{
		tFind.tPair.hUnit = NULL;
		tFind.tPair.nDist = AIFIND_NONE;
		tFind.tPair.hUnit2 = NULL;
		tFind.tPair.nDist2 = AIFIND_NONE;
		AiFind(ptGame, hUnit, &tFind, NULL, 6);
		if (AiPreferTarget(hUnit, &tFind.tPair.hUnit, &tFind.tPair.nDist, tFind.tPair.hUnit2, tFind.tPair.nDist2))
		{
			hBest = tFind.tPair.hUnit2;
			nDist = tFind.tPair.nDist2;
		}
		else
		{
			hBest = tFind.tPair.hUnit;
			nDist = tFind.tPair.nDist;
		}
	}
	if (hBest == NULL)
	{
		if (pdwDir)
			*pdwDir = 0;
		if (pnDist)
			*pnDist = AIFIND_NONE;
		return NULL;
	}
	if (pdwDir)
		*pdwDir = UnitTestPositionClear(hUnit, hBest, 0);
	if (pnDist)
		*pnDist = nDist;
	return hBest;
}

__inline BOOL __fastcall AiRecordTestFlags(AIGENERAL *ptRecord, WORD wMask)
{
	if ((ptRecord->wFlags & wMask))
		return TRUE;
	return FALSE;
}

__inline void __fastcall AiRecordSetFlags(AIGENERAL *ptRecord, WORD wMask, BOOL bSet)
{
	if (bSet)
	{
		ptRecord->wFlags |= wMask;
		return;
	}
	ptRecord->wFlags &= ~wMask;
}

void __fastcall AiSetMonTeleportFlag(UNIT *hUnit, BOOL bSet)
{
	MONSTERDATA *ptMonster;
	AIGENERAL *ptAi;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		ptAi = NULL;
	else
	{
		ptMonster = hUnit->uTypeData.ptMonsterData;
		ptAi = ptMonster != NULL ? ptMonster->ptAi : NULL;
	}
	AiRecordSetFlags(ptAi, AIFLAG_20, bSet);
}

int __fastcall MonsterGetLifePercent(UNIT *hUnit)
{
	return UnitCalcLifePercent(hUnit);
}

BOOL __fastcall UnitLineClear(UNIT *hUnit, UNIT *hTarget)
{
	return UnitTestLineBlocked(hUnit, hTarget, 4) == 0;
}

BOOL __fastcall MonsterTestPrevModeGetHit(UNIT *hUnit)
{
	int nKind;

	nKind = MonsterGetPrevMode(hUnit);
	if (nKind == 3 || nKind == 19)
		return TRUE;
	return FALSE;
}

BOOL __fastcall MonsterHasSkill(UNIT *hUnit, int nSkill)
{
	MONSTATS *ptStats;
	int i;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptStats == NULL)
		return FALSE;
	for (i = 0; i < 8; i++)
	{
		if (ptStats->Skill[i] == nSkill)
			return TRUE;
	}
	return FALSE;
}

void __fastcall AiSetUnitRef(UNIT *hUnit, UNIT *hRef)
{
	AIGENERAL *ptAi;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptAi = MonsterReadAi(hUnit);
	if (hRef)
	{
		ptAi->dwRefUnitId = UnitGetId(hRef);
		ptAi->dwRefUnitType = UnitGetType(hRef);
		return;
	}
	ptAi->dwRefUnitId = -1;
	ptAi->dwRefUnitType = UNIT_MONSTER;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005dd370): its lines 1954 and 1956 are 12 more than 1.10's, as the ones in front */
UNIT *__fastcall AiFindMonsterAt(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nBaseClass)
{
	UNIT *hUnit;

#line 1942
	D2ASSERT(hRoom);
	hRoom = RoomFindAt(hRoom, nX, nY);
#line 1944
	D2ASSERT(hRoom);
	for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
	{
		if (UnitGetType(hUnit) != UNIT_MONSTER)
			continue;
		if (MonStatsGetBaseClass(UnitGetClass(hUnit)) != nBaseClass)
			continue;
		if (UnitReadX(hUnit) == nX && UnitReadY(hUnit) == nY)
			return hUnit;
	}
	return NULL;
}

void __fastcall MonsterScare(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwUnused, DWORD dwUnused2, int nLength)
{
	SKILLSTATE tState;

	if (SUnitIsDead(hTarget))
		return;
	if (!MonsterCanBeAffected(hTarget, 11))
		return;
	memset(&tState, 0, sizeof(SKILLSTATE));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nLevel = 1;
	tState.nDuration = nLength;
	tState.dwStatId = -1;
	tState.nSkill = AISCARE_SKILL;
	tState.dwState = 56;
	SkillsSetState(&tState);
	UnitSetTarget(hTarget, hUnit);
	AiThinkSet(ptGame, hTarget, MonsterReadAi(hTarget), 11);
	EventRemoveByType(ptGame, hTarget, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hTarget, EVENT_RUN_AI, ptGame->nFrame + 1, 0, 0);
}

BOOL __fastcall MonsterCanBeAffected(UNIT *hUnit, int nKind)
{
	if (hUnit == NULL)
		return FALSE;
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (nKind > 19)
		return FALSE;
	if (StatsGetState(hUnit, STATE_UNINTERRUPTABLE))
		return FALSE;
	if (!UnitTestMonsterCombinedFlag(UnitGetClass(hUnit)))
		return FALSE;
	if (!UnitReadFlag0(hUnit, UNITFLAG0_TARGET) && !SUnitIsDead(hUnit))
		return FALSE;
	if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_SUPER | MONUNIQUE_UNIQUE))
		return FALSE;
	if (nKind != 19 && !AiThinkKindApplies(hUnit, MonStatsGetRec(UnitGetClass(hUnit)), nKind, TRUE))
		return FALSE;
	return TRUE;
}
