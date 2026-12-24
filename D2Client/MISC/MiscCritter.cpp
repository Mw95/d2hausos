/* The statement logic of CritterSpawnNear, CritterSpawnInRoom, CritterSpawnRoom and the parts of CritterUpdate follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "MonInlines.h"
#include "SKILLS/SkillFuncs.h"
static __inline void __fastcall CritterSetWait(UNIT *ptUnit, int nValue);
static __inline void __fastcall CritterCastHere(UNIT *ptUnit);

#define CRITTER_COLLISION	0x3f11

static UNIT *sgahNear[8];
static DWORD __fastcall CritterFindNearest(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist);
static BOOL __fastcall CritterStepAway(UNIT *ptUnit, UNIT *ptTarget, BYTE bStep, DWORD dwMode, DWORD dwArg5);
static void __fastcall CritterStepRandom(UNIT *ptUnit, BYTE bStep, DWORD dwMode, DWORD dwArg4);
static __inline void __fastcall CritterUpdateBird(UNIT *ptUnit, DWORD dwEdx, DWORD dwUnused3);
static void __fastcall CritterModeAtUnit(UNIT *ptUnit, UNIT *ptTarget, DWORD dwMode, DWORD dwArg);
static __inline void __fastcall CritterUpdateClass227(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist);
static __inline void __fastcall CritterUpdateClass318(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist);
static __inline void __fastcall CritterUpdateClass556(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist);
static __inline void __fastcall CritterUpdateClass574(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist);
static __inline void __fastcall CritterStepAwayOrSeekDead(UNIT *ptUnit, UNIT *ptTarget, DWORD dwDist);
static DWORD __fastcall CritterFindDead(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist);

void __fastcall CritterSpawnNear(UNIT *ptUnit, DWORD dwClass, int nCount)
{
	D2SEED *ptSeed;
	GAMEROOM *ptRoom;
	PTMONSTATS2TXT ptStats;
	POINT tPos;
	int i;
	int nX;
	int nY;

	ptRoom = UnitGetPathRoom(ptUnit);
	ptStats = MonStats2GetRec(dwClass);
	if (!ptStats)
		return;
	UnitGetPosition(ptUnit, &tPos);
	ptSeed = UnitReadSeed(ptUnit);
	for (i = 0; i < 10; i++)
	{
		nX = ClientSeedRand(ptSeed, 5) + tPos.x - 2;
		nY = ClientSeedRand(ptSeed, 5) + tPos.y - 2;
		ptRoom = DLightMapFindRoom(ptRoom, nX, nY);
		if (!CollisnTestSize(ptRoom, nX, nY, ptStats->SizeX, CRITTER_COLLISION))
		{
			UnitCreateWithClientId(dwClass, nX, nY, UNIT_MONSTER, 0);
			nCount--;
		}
		if (nCount <= 0)
			break;
	}
}

static __inline void CritterSpawnInRoom(GAMEROOM *ptRoom, int nClass, D2SEED *ptSeed)
{
	GAMERECT atRect[2];
	PTMONSTATS2TXT ptStats;
	int nLeft;
	int nTop;
	int nWidth;
	int nHeight;
	int nSizeX;
	int nX;
	int nY;
	int i;

	DungeonRoomCopyRects(ptRoom, atRect);
	nLeft = atRect[0].nX;
	nTop = atRect[0].nY;
	nWidth = atRect[0].nWidth - 1;
	nHeight = atRect[0].nHeight - 1;
	ptStats = MonStats2GetRec(nClass);
	if (!ptStats)
		return;
	nSizeX = ptStats->SizeX;
	for (i = 0; i < 10; i++)
	{
		nX = SkillsRoll(ptSeed, nWidth) + nLeft;
		nY = SkillsRoll(ptSeed, nHeight) + nTop;
		if (!CollisnTestSize(ptRoom, nX, nY, nSizeX, CRITTER_COLLISION))
			break;
	}
	if (i < 10)
		UnitCreateWithClientId(nClass, nX, nY, UNIT_MONSTER, 0);
}

void __fastcall CritterSpawnRoom(GAMEROOM *ptRoom)
{
	DWORD dwLevel;
	PTLEVELDATAREC ptLevel;
	struct MONSTATS *ptMonStats;
	D2SEED *ptSeed;
	int nCount;
	int i;
	int j;

	dwLevel = DungeonRoomGetLevelId(ptRoom);
	if (!dwLevel)
		return;
	ptLevel = (PTLEVELDATAREC)LvlTblsGetLevelData(dwLevel);
	if (ptRoom)
		ptSeed = (D2SEED *)&((DUNGEONROOM *)ptRoom)->unobserved_3c;
	else
		ptSeed = NULL;
	for (i = 0; i < 4; i++)
	{
		if (ptLevel->cmon[i] < 0)
			return;
		if ((DWORD)ClientSeedRand(ptSeed, 100) >= (DWORD)(short)ptLevel->cpct[i])
			continue;
		ptMonStats = DataTblsGetMonStats(ptLevel->cmon[i]);
		nCount = ptMonStats->bMinGrp + ClientSeedRand(ptSeed, ptMonStats->bMaxGrp - ptMonStats->bMinGrp);
		if (ptLevel->camt[i])
			nCount *= (short)ptLevel->camt[i];
		for (j = 0; j < nCount; j++)
			CritterSpawnInRoom(ptRoom, ptLevel->cmon[i], ptSeed);
	}
}

DWORD __fastcall CritterFindInNearRooms(UNIT *ptUnit, DWORD dwContext1, DWORD dwContext2, PFNMISSILEFIND pfnFind)
{
	GAMEROOM *hRoom;
	GAMEROOM **pptNear;
	int nNumNear;
	DWORD i;
	UNIT *ptOther;
	DWORD dwFound;
	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return 0;
	DungeonRoomGetNear(hRoom, &pptNear, &nNumNear);
	for (i = 0; i < nNumNear; i++)
	{
		for (ptOther = pptNear[i]->ptUnitFirst; ptOther; ptOther = ptOther->ptRoomNext)
		{
			dwFound = pfnFind(ptUnit, ptOther, dwContext1, dwContext2);
			if (dwFound)
				return dwFound;
		}
	}
	return 0;
}

void __fastcall CritterAddPlayer(UNIT *ptUnit)
{
	UNIT **pptSlot;
	int i;

	pptSlot = sgahNear;
	for (i = 0; i < 8; pptSlot++, i++)
	{
		if (!*pptSlot)
		{
			*pptSlot = ptUnit;
			return;
		}
	}
}

void __fastcall CritterRemovePlayer(UNIT *ptUnit)
{
	UNIT **pptSlot;
	int i;

	pptSlot = sgahNear;
	for (i = 0; i < 8; pptSlot++, i++)
	{
		if (*pptSlot == ptUnit)
		{
			*pptSlot = NULL;
			return;
		}
	}
}

DWORD __fastcall CritterClearPlayers(void)
{
	int i;

	for (i = 0; i < 8; i++)
		sgahNear[i] = NULL;
	return 0;
}

static __inline int CritterReadClass(UNIT *ptUnit)
{
	return ptUnit->dwClassId;
}

static __inline int CritterReadMode(UNIT *ptUnit)
{
	return ptUnit->dwMode;
}

static __inline void __fastcall CritterGiveWay(UNIT *ptUnit)
{
	UNITMODEARGS tArgs;

	memset(&tArgs, 0, sizeof(UNITMODEARGS));
	tArgs.field_00 = ClientUnitGetX(ptUnit);
	tArgs.field_04 = ClientUnitGetY(ptUnit);
	MonsterOnMode(8, ptUnit, &tArgs);
}

static __inline int CritterFindNearestSlot(UNIT *ptUnit, UNIT **pptNear)
{
	UNIT **pptSlot;
	UNIT *ptOther;
	int nNear;
	int nDist;
	int nLeft;

	nNear = 2147483647;
	*pptNear = NULL;
	pptSlot = sgahNear;
	nLeft = 8;
	do
	{
		ptOther = *pptSlot;
		if (ptOther && ptOther->dwMode != 0 && ptOther->dwMode != 12)
		{
			nDist = (int)UnitGetProximityMetric(ptUnit, ptOther);
			if (nDist < nNear)
			{
				*pptNear = *pptSlot;
				nNear = nDist;
			}
		}
		pptSlot++;
		nLeft--;
	} while (nLeft);
	return nNear;
}

static __inline void CritterUpdateZoo(UNIT *ptUnit, UNIT *ptNear)
{
	DWORD dwMode;
	int nRandom;

	dwMode = CritterReadMode(ptUnit);
	if (MonsterUnitTestFieldC(ptUnit) || dwMode != 1)
		return;
	if (!MonStats2TestClassMode(ptUnit->dwClassId, 2))
	{
		CritterSetWait(ptUnit, 20);
		CritterCastHere(ptUnit);
		return;
	}
	nRandom = (int)ClientSeedRand(UnitReadSeed(ptUnit), 100);
	if (nRandom < 40)
	{
		CritterSetWait(ptUnit, 20);
		CritterCastHere(ptUnit);
		return;
	}
	if (nRandom < 60 && ptNear)
	{
		CritterModeAtUnit(ptUnit, ptNear, 0, 6);
		return;
	}
	if (nRandom < 80 && ptNear)
	{
		CritterStepAway(ptUnit, ptNear, 8, 1, 4);
		return;
	}
	CritterStepRandom(ptUnit, 8, 1, 4);
}

static __inline void CritterUpdateClass149(UNIT *ptUnit)
{
	UNIT *hFound;
	int nFound;
	PATH *hPath;

	if (UnitGetMode(ptUnit) != 1)
		return;
	hFound = NULL;
	nFound = 2147483647;
	CritterFindInNearRooms(ptUnit, (DWORD)&hFound, (DWORD)&nFound, (PFNMISSILEFIND)CritterFindNearest);
	if (!hFound)
		return;
	hPath = ptUnit->ptPath;
	PathSetCollisionMask(hPath, 15361);
	if (nFound < 4)
	{
		PathSetCollisionMask(hPath, 3073);
		if (CritterStepAway(ptUnit, hFound, 4, 12, 120))
			return;
		CritterStepRandom(ptUnit, 4, 12, 120);
		return;
	}
	if (ClientSeedRand(UnitReadSeed(ptUnit), 100) < 30)
	{
		CritterStepRandom(ptUnit, 2, 1, 0);
		return;
	}
	CritterSetWait(ptUnit, 5);
}

static __inline void CritterUpdateClass159(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist)
{
	if (UnitGetMode(ptUnit) != 1)
		return;
	if (dwDist < 5)
	{
		if (ClientSeedRand(UnitReadSeed(ptUnit), 100) < 66)
		{
			CritterStepAway(ptUnit, ptNear, 8, 1, 30);
			return;
		}
		CritterStepRandom(ptUnit, 12, 1, 30);
		return;
	}
	CritterStepRandom(ptUnit, 9, 1, 0);
}

void __fastcall CritterUpdate(UNIT *ptUnit)
{
	int *pnWait;
	int nNear;
	UNIT *ptNear;

	pnWait = MonsterGetAiWaitCounter(ptUnit);
	if (!pnWait)
		return;
	if (*pnWait > 0)
	{
		(*pnWait)--;
		return;
	}
	nNear = CritterFindNearestSlot(ptUnit, &ptNear);
	if (!ptNear)
	{
		ptNear = UnitGetPlayer();
		if (!ptNear)
		{
			CritterSetWait(ptUnit, 25);
			CritterCastHere(ptUnit);
			return;
		}
	}
	if (nNear > 30)
	{
		CritterSetWait(ptUnit, nNear - 15);
		CritterCastHere(ptUnit);
		return;
	}
	if (MonStatsTestClassFlag(CritterReadClass(ptUnit), MONSTATS_FLAG_zoo))
	{
		CritterUpdateZoo(ptUnit, ptNear);
		return;
	}
	switch (CritterReadClass(ptUnit))
	{
	case 149:
	case 268:
		CritterUpdateClass149(ptUnit);
		return;
	case 159:
		CritterUpdateClass159(ptUnit, ptNear, nNear);
		return;
	case 157:
	case 158:
	case 319:
		CritterUpdateBird(ptUnit, (DWORD)ptNear, nNear);
		return;
	case 227:
		CritterUpdateClass227(ptUnit, ptNear, nNear);
		return;
	case 278:
	case 279:
	case 280:
	case 281:
	case 282:
		return;
	case 151:
	case 269:
	case 283:
	case 339:
		CritterStepAwayOrSeekDead(ptUnit, ptNear, nNear);
		return;
	case 318:
		CritterUpdateClass318(ptUnit, ptNear, nNear);
		return;
	case 320:
		CritterCastHere(ptUnit);
		return;
	case 556:
		CritterUpdateClass556(ptUnit, ptNear, nNear);
		return;
	case 574:
		CritterUpdateClass574(ptUnit, ptNear, nNear);
		return;
	default:
		CritterCastHere(ptUnit);
		return;
	}
}

static DWORD __fastcall CritterFindNearest(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist)
{
	int nDist;

	if (ptUnit != ptOther && ptOther && (UnitGetType(ptOther) == UNIT_PLAYER || (UnitGetType(ptOther) == UNIT_MONSTER && ptOther->dwClassId != 149 && ptOther->dwClassId != 556)) && !UnitIsDead(ptUnit))
	{
		nDist = (int)UnitGetProximityMetric(ptUnit, ptOther);
		if (nDist < *pnDist)
		{
			*phFound = ptOther;
			*pnDist = nDist;
		}
	}
	return 0;
}

static void __fastcall CritterModeAtUnit(UNIT *ptUnit, UNIT *ptTarget, DWORD dwMode, DWORD dwArg)
{
	UNITMODEARGS tArgs;
	PATH *hPath;

	hPath = ptUnit->ptPath;
	tArgs.field_00 = UnitGetType(ptTarget);
	tArgs.field_04 = UnitGetId(ptTarget);
	tArgs.field_08 = 0;
	tArgs.field_0c = PathGetType(hPath);
	tArgs.field_10 = dwArg;
	tArgs.field_14 = PathGetDistMax(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static BOOL __fastcall CritterStepAway(UNIT *ptUnit, UNIT *ptTarget, BYTE bStep, DWORD dwMode, DWORD dwArg5)
{
	UNITMODEARGS tArgs;
	DWORD dwX;
	DWORD dwY;
	DWORD dwTargetX;
	DWORD dwTargetY;
	int nStepX;
	int nStepY;
	PATH *hPath;
	DWORD dwSize;

	dwX = ClientUnitGetX(ptUnit);
	dwY = ClientUnitGetY(ptUnit);
	dwTargetX = ClientUnitGetX(ptTarget);
	dwTargetY = ClientUnitGetY(ptTarget);
	nStepY = 0;
	nStepX = 0;
	if (dwTargetX > dwX)
		nStepX = -1;
	if (dwTargetX < dwX)
		nStepX = 1;
	if (dwTargetY > dwY)
		nStepY = -1;
	if (dwTargetY < dwY)
		nStepY = 1;
	hPath = ptUnit->ptPath;
	dwSize = PathGetCollisionMask(hPath);
	if (CollisnTestSize(UnitGetPathRoom(ptUnit), dwX + nStepX, dwY + nStepY, 1, dwSize))
		return FALSE;
	tArgs.field_08 = 0;
	tArgs.field_00 = bStep * nStepX + dwX;
	tArgs.field_04 = bStep * nStepY + dwY;
	tArgs.field_0c = PathGetType(hPath);
	tArgs.field_10 = dwArg5;
	tArgs.field_14 = PathGetDistMax(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
	return TRUE;
}

static void __fastcall CritterStepRandom(UNIT *ptUnit, BYTE bStep, DWORD dwMode, DWORD dwArg4)
{
	D2SEED *ptSeed;
	UNITMODEARGS tArgs;
	DWORD dwX;
	DWORD dwY;
	int nStepX;
	int nStepY;
	PATH *hPath;

	dwX = ClientUnitGetX(ptUnit);
	dwY = ClientUnitGetY(ptUnit);
	nStepX = bStep;
	nStepY = bStep;
	ptSeed = UnitReadSeed(ptUnit);
	if (ClientSeedRand(ptSeed, 2))
		nStepX = -nStepX;
	if (ClientSeedRand(ptSeed, 2))
		nStepY = -nStepY;
	hPath = ptUnit->ptPath;
	tArgs.field_00 = nStepX + dwX;
	tArgs.field_04 = nStepY + dwY;
	tArgs.field_08 = 0;
	tArgs.field_0c = PathGetType(hPath);
	tArgs.field_10 = dwArg4;
	tArgs.field_14 = PathGetDistMax(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static __inline void __fastcall CritterCastHere(UNIT *ptUnit)
{
	UNITMODEARGS tArgs;

	memset(&tArgs, 0, sizeof(UNITMODEARGS));
	tArgs.field_00 = ClientUnitGetX(ptUnit);
	tArgs.field_04 = ClientUnitGetY(ptUnit);
	MonsterOnMode(7, ptUnit, &tArgs);
}

static __inline void __fastcall CritterSetWait(UNIT *ptUnit, int nValue)
{
	int *pnWait;

	nValue = min(nValue, 200);
	pnWait = MonsterGetAiWaitCounter(ptUnit);
	if (pnWait != NULL)
		*pnWait = nValue;
}

static __inline BOOL CritterTestSamePosition(UNIT *ptUnit, UNIT *ptOther)
{
	DWORD dwX;
	DWORD dwY;
	DWORD dwOtherX;
	DWORD dwOtherY;

	dwX = ClientUnitGetX(ptUnit);
	dwY = ClientUnitGetY(ptUnit);
	dwOtherX = ClientUnitGetX(ptOther);
	dwOtherY = ClientUnitGetY(ptOther);
	if (dwX == dwOtherX && dwY == dwOtherY)
		return TRUE;
	return FALSE;
}

static __inline void CritterModeToSpot(DWORD dwMode, UNIT *ptUnit, DWORD dwX, DWORD dwArg, DWORD dwY)
{
	PATH *hPath;
	UNITMODEARGS tArgs;

	hPath = ptUnit->ptPath;
	tArgs.field_00 = dwX;
	tArgs.field_04 = dwY;
	tArgs.field_08 = 0;
	tArgs.field_0c = PathGetType(hPath);
	tArgs.field_10 = dwArg;
	tArgs.field_14 = PathGetDistMax(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static __inline void __fastcall CritterUpdateBird(UNIT *ptUnit, DWORD dwEdx, DWORD dwUnused3)
{
	DWORD *pdwDone;
	UNIT *ptPlayer;
	int nDist;
	D2SEED *ptSeed;
	int nOffX;
	int nOffY;
	DWORD dwX;
	DWORD dwY;
	DWORD dwUnitX;
	DWORD dwUnitY;

	if (UnitGetMode(ptUnit) != 1)
		return;
	pdwDone = MonsterGetAiDoneFlag(ptUnit);
	if (!pdwDone)
		return;
	ptPlayer = UnitGetPlayer();
	nDist = (int)UnitGetProximityMetric(ptUnit, ptPlayer);
	if (*pdwDone && nDist > 25)
	{
		UnitDestroyClientById(UnitGetId(ptUnit), UNIT_MONSTER);
		return;
	}
	*pdwDone = 1;
	ptSeed = UnitReadSeed(ptUnit);
	if (ClientSeedRand(ptSeed, 2))
	{
		nOffX = 40;
		nOffY = (int)ClientSeedRand(ptSeed, 40);
	}
	else
	{
		nOffX = (int)ClientSeedRand(ptSeed, 40);
		nOffY = 40;
	}
	if (ClientSeedRand(ptSeed, 2))
		nOffX = -nOffX;
	if (ClientSeedRand(ptSeed, 2))
		nOffY = -nOffY;
	dwX = ClientUnitGetX(ptPlayer);
	dwY = ClientUnitGetY(ptPlayer);
	dwX += nOffX;
	dwY += nOffY;
	dwUnitX = ClientUnitGetX(ptUnit);
	dwUnitY = ClientUnitGetY(ptUnit);
	PathSetDistMax(ptUnit->ptPath, 90);
	nOffX = (int)(dwX - dwUnitX);
	nOffY = (int)(dwY - dwUnitY);
	CritterModeToSpot(1, ptUnit, dwX + nOffX * 2, 0, dwY + nOffY * 2);
}

static __inline void __fastcall CritterUpdateClass227(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist)
{
	DWORD dwMode;

	dwMode = UnitGetMode(ptUnit);
	if (MonsterUnitTestFieldC(ptUnit))
		return;
	if (CritterTestSamePosition(ptUnit, ptNear))
	{
		CritterGiveWay(ptUnit);
		return;
	}
	if (dwMode != 1)
		return;
	if (ClientSeedRand(UnitReadSeed(ptUnit), 100) < 40)
	{
		CritterSetWait(ptUnit, 20);
		CritterCastHere(ptUnit);
		return;
	}
	CritterStepRandom(ptUnit, 4, 1, 0);
}

static __inline void CritterModeOnUnit(DWORD dwMode, DWORD dwArg, UNIT *ptUnit, UNIT *ptTarget)
{
	UNITMODEARGS tArgs;
	PATH *hPath;

	hPath = ptUnit->ptPath;
	tArgs.field_00 = UnitGetType(ptTarget);
	tArgs.field_04 = UnitGetId(ptTarget);
	tArgs.field_08 = 0;
	tArgs.field_0c = PathGetType(hPath);
	tArgs.field_10 = dwArg;
	tArgs.field_14 = PathGetDistMax(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static __inline void CritterFindDeadNear(UNIT *ptUnit, UNIT **phFound, int *pnFound)
{
	GAMEROOM *hRoom;
	GAMEROOM **pptNear;
	int nNumNear;
	DWORD i;
	UNIT *ptOther;

	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return;
	DungeonRoomGetNear(hRoom, &pptNear, &nNumNear);
	for (i = 0; i < nNumNear; i++)
	{
		for (ptOther = pptNear[i]->ptUnitFirst; ptOther; ptOther = ptOther->ptRoomNext)
		{
			if (CritterFindDead(ptUnit, ptOther, phFound, pnFound))
				return;
		}
	}
}

static __inline void __fastcall CritterStepAwayOrSeekDead(UNIT *ptUnit, UNIT *ptTarget, DWORD dwDist)
{
	DWORD dwMode;
	UNIT *hFound;
	int nFound;
	DWORD *pdwBusy;

	dwMode = UnitGetMode(ptUnit);
	if (dwMode == 12 || dwMode == 0)
		return;
	if (dwDist < 2 && CritterTestSamePosition(ptUnit, ptTarget))
	{
		CritterGiveWay(ptUnit);
		return;
	}
	if (dwMode != 1)
		return;
	if (dwDist < 4)
	{
		CritterStepAway(ptUnit, ptTarget, 6, dwMode, 0);
		return;
	}
	hFound = NULL;
	nFound = 0;
	if (dwDist > 7)
		CritterFindDeadNear(ptUnit, &hFound, &nFound);
	pdwBusy = MonsterGetAiDoneFlag(ptUnit);
	if (!pdwBusy)
	{
		CritterSetWait(ptUnit, 32);
		CritterCastHere(ptUnit);
		return;
	}
	if ((hFound && dwDist > 7) || *pdwBusy)
	{
		if (*pdwBusy == 0)
		{
			CritterModeOnUnit(0, 6, ptUnit, hFound);
			*pdwBusy = 1;
			return;
		}
		if (ClientSeedRand(UnitReadSeed(ptUnit), 100) < 20)
			*pdwBusy = 0;
		CritterSetWait(ptUnit, 32);
		CritterCastHere(ptUnit);
		return;
	}
	if (ClientSeedRand(UnitReadSeed(ptUnit), 100) < 75)
	{
		CritterSetWait(ptUnit, 30);
		CritterCastHere(ptUnit);
		return;
	}
	CritterStepRandom(ptUnit, 5, 1, 0);
}

static DWORD __fastcall CritterFindDead(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist)
{
	DWORD eType;
	DWORD dwMode;
	int nDist;
	UNIT *ptPlayer;

	eType = UnitGetType(ptOther);
	if (eType != UNIT_PLAYER && eType != UNIT_MONSTER)
		return 0;
	dwMode = ptOther->dwMode;
	if (eType == UNIT_PLAYER)
	{
		if (dwMode != 0 && dwMode != 17)
			return eType;
	}
	else if (dwMode != 0 && dwMode != 12)
		return 0;
	nDist = (int)UnitGetProximityMetric(ptUnit, ptOther);
	if (nDist < 3 || nDist > 25)
		return 0;
	ptPlayer = UnitGetPlayer();
	if ((int)UnitGetProximityMetric(ptOther, ptPlayer) <= 7)
		return 0;
	if (!ClientSeedRand(UnitReadSeed(ptUnit), 2))
		return 0;
	*pnDist = nDist;
	*phFound = ptOther;
	return 0;
}

static __inline void __fastcall CritterUpdateClass318(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist)
{
	if (MonsterUnitTestFieldC(ptUnit))
		return;
	if (CritterTestSamePosition(ptUnit, ptNear))
	{
		CritterGiveWay(ptUnit);
		return;
	}
	if (UnitGetMode(ptUnit) != 1)
		return;
	if (dwDist <= 1)
	{
		CritterStepAway(ptUnit, ptNear, 4, 1, 0);
		return;
	}
	if (ClientSeedRand(UnitReadSeed(ptUnit), 100) < 75)
	{
		CritterSetWait(ptUnit, 32);
		CritterCastHere(ptUnit);
		return;
	}
	CritterStepRandom(ptUnit, 4, 1, 0);
}

static __inline DWORD CritterTestNearer(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist)
{
	int nDist;

	if (ptUnit != ptOther && ptOther && (UnitGetType(ptOther) == UNIT_PLAYER || (UnitGetType(ptOther) == UNIT_MONSTER && ptOther->dwClassId != 149 && ptOther->dwClassId != 556)) && !UnitIsDead(ptUnit))
	{
		nDist = (int)UnitGetProximityMetric(ptUnit, ptOther);
		if (nDist < *pnDist)
		{
			*phFound = ptOther;
			*pnDist = nDist;
		}
	}
	return 0;
}

static __inline void CritterFindNearestNear(UNIT *ptUnit, UNIT **phFound, int *pnFound)
{
	GAMEROOM *hRoom;
	GAMEROOM **pptNear;
	int nNumNear;
	DWORD i;
	UNIT *ptOther;

	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return;
	DungeonRoomGetNear(hRoom, &pptNear, &nNumNear);
	for (i = 0; i < nNumNear; i++)
	{
		for (ptOther = pptNear[i]->ptUnitFirst; ptOther; ptOther = ptOther->ptRoomNext)
		{
			if (CritterTestNearer(ptUnit, ptOther, phFound, pnFound))
				return;
		}
	}
}

static __inline void __fastcall CritterUpdateClass556(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist)
{
	UNIT *hFound;
	int nFound;
	PATH *hPath;

	if (UnitGetMode(ptUnit) != 1)
		return;
	if (CollisnTestPoint(UnitGetPathRoom(ptUnit), ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 448))
	{
		CritterGiveWay(ptUnit);
		return;
	}
	hFound = NULL;
	nFound = 2147483647;
	CritterFindNearestNear(ptUnit, &hFound, &nFound);
	if (!hFound)
		return;
	hPath = ptUnit->ptPath;
	PathSetCollisionMask(hPath, 15361);
	if (nFound < 6)
	{
		PathSetCollisionMask(hPath, 3073);
		if (CritterStepAway(ptUnit, hFound, 6, 1, 120))
			return;
		CritterStepRandom(ptUnit, 6, 1, 120);
		return;
	}
	if (ClientSeedRand(UnitReadSeed(ptUnit), 100) < 30)
	{
		CritterStepRandom(ptUnit, 2, 1, 0);
		return;
	}
	CritterSetWait(ptUnit, 5);
}

static __inline void __fastcall CritterUpdateClass574(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist)
{
	D2SEED *ptSeed;
	DWORD dwMissile;
	int nX;
	int nY;
	UNIT *ptMissile;

	ptSeed = UnitReadSeed(ptUnit);
	if (!UnitGetPlayer())
	{
		CritterSetWait(ptUnit, 5);
		return;
	}
	if (ClientSeedRand(ptSeed, 100) >= 5)
		return;
	dwMissile = ClientSeedRand(ptSeed, 4) + 570;
	nX = (int)ClientUnitGetX(ptUnit) + (int)ClientSeedRand(ptSeed, 60) - 30;
	nY = (int)ClientUnitGetY(ptUnit) + (int)ClientSeedRand(ptSeed, 60) - 30;
	ptMissile = MissileSpawnAtPosition(ptUnit, dwMissile, nX, nY, 0, 1);
	if (!ptMissile)
		return;
	if (ClientSeedRand(ptSeed, 2))
	{
		ParticleSetPlace(ptMissile, 0, 0, -100);
		ParticleSetSpeed(ptMissile, 0, 0, 6, 1);
		ParticleSetEnd(ptMissile, 0, 0, 300, 1);
		ParticleSetEndFromBelow(ptMissile, 1);
	}
	else
	{
		ParticleSetPlace(ptMissile, 0, 0, 300);
		ParticleSetSpeed(ptMissile, 0, 0, (DWORD)-6, 1);
		ParticleSetEnd(ptMissile, 0, 0, (DWORD)-100, 1);
		ParticleSetEndFromBelow(ptMissile, 0);
	}
	ParticleUpdate(ptMissile);
	MissileSetRange(ptMissile, 60);
	MissileSetRangeLeft(ptMissile, 60);
	MissileSetScratchFirst(ptMissile, 100);
	MissileSetScratchSecond(ptMissile, 300);
}
