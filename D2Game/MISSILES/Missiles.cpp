/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MISSILES\\Missiles.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/SCmd.h"
#include "../GAME/Event.h"
#include "../MONSTER/MonsterUnique.h"
#include "Missiles.h"
#include "MissMode.h"
#include "../UNIT/SUnit.h"
#include "../PLAYER/Player.h"

void __fastcall MissilesFreeAll(GAME *ptGame)
{
	UNIT *hUnit, *hNext;
	int i;

	for (i = 0; i < 128; i++)
	{
		for (hNext = ptGame->pUnitList[UNIT_ITEM][i]; hNext; )
		{
			hUnit = hNext;
			hNext = SUnitGetNextInList(hUnit);
			SUnitFree(ptGame, hUnit);
		}
	}
}

void __fastcall MissilesUnitInit(GAME *ptGame, UNIT *hUnit, DWORD dwUnitId)
{
	if (hUnit == NULL)
		return;
	MissileCreateMissileData(hUnit);
	hUnit->dwId = dwUnitId;
	hUnit->dwFlags0 &= ~10;
	EventUnitInit(ptGame, hUnit);
	EventAddPersistent(ptGame, hUnit, EVENT_MODEFRAME, 0, 0);
}

void __fastcall MissilesUnitFree(GAME *ptGame, UNIT *hUnit)
{
	if (hUnit == NULL)
		return;
	MissileFreeMissileData(hUnit);
	EventUnitFree(ptGame, hUnit);
}

struct MISSILEDAMAGE
{
	DWORD dwFlags;
	int nMinDamage;
	int nMaxDamage;
	int nFireMin;
	int nFireMax;
	int nFireLength;
	int nLightMin;
	int nLightMax;
	int nMagicMin;
	int nMagicMax;
	int nColdMin;
	int nColdMax;
	int nColdLength;
	int nPoisonMin;
	int nPoisonMax;
	int nPoisonLength;
	int nPoisonCount;
	int nLifeMin;
	int nLifeMax;
	int nManaMin;
	int nManaMax;
	int nStaminaMin;
	int nStaminaMax;
	int nStunLength;
	int nBurnMin;
	int nBurnMax;
	int nBurnLength;
	int nDemonPercent;
	int nUndeadPercent;
	int nTargetAc;
	int nDamagePercent;
};
typedef struct MISSILEDAMAGE MISSILEDAMAGE;

static __inline void MissilesSetDamage(UNIT *hOwner, UNIT *hFrom, UNIT *hMissile, int nLevel)
{
	MISSILEDAMAGE tDamage;

	PlayerApplyWeaponStats(hOwner, FALSE);
	MissileCalcDamage(&tDamage, hOwner, hFrom, hMissile, nLevel);
	MissileSetDamage(hOwner, hMissile, &tDamage, nLevel);
	PlayerRestoreWeaponStats(hOwner, FALSE);
}

static __inline void MissilesRollPierce(UNIT *hMissile, UNIT *hOwner)
{
	D2SEED tSeed;
	int nChance, i;

	if (hOwner == NULL || UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	if (UnitGetType(hOwner) != UNIT_PLAYER && UnitGetType(hOwner) != UNIT_MONSTER)
		return;
	if (!(MissilesGetRec(UnitGetClass(hMissile))->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_Pierce]))
		return;
	nChance = StatsUnitGetValue(hOwner, STATS_SKILL_PIERCE, 0) + StatsGetTotalValue(hOwner, STATS_ITEM_PIERCE, 0);
	if (nChance == 0)
		return;
	SeedSet(&tSeed, StatsUnitGetBaseValue(hOwner, STATS_PIERCE_IDX, 0));
	i = 0;
	while (1)
	{
		if (i >= 4)
			break;
		if (SeedRoll(&tSeed, 100) >= nChance)
			break;
		i++;
	}
	StatsUnitSetValue(hMissile, STATS_PIERCE_IDX, i, 0);
}

static __inline int MissilesAddSubLoops(MISSILECREATE *ptCreate, MISSILESTXT *ptStats, int nRange)
{
	if (!(ptCreate->dwFlags & MISSFLAG_SUBLOOP))
		return nRange;
	if (!ptStats->SubLoop)
		return nRange;
	return nRange + (ptStats->SubStop - ptStats->SubStart) * ptCreate->nSubLoops;
}

UNIT *__fastcall MissilesCreate(GAME *ptGame, MISSILECREATE *ptCreate)
{
	MISSILESTXT *ptStats;
	GAMEROOM *hRoom;
	UNIT *hMissile, *hTarget;
	void *hPath;
	void *ptStatList;
	int nTargetX, nTargetY, nDist, nVel, nRange;
	DWORD nX, nY, nTX, nTY;
	DWORD dwStep, dwFrames;

	if (ptCreate->hSource == NULL)
		return NULL;
	if (ptCreate->eMissile < 0 || ptCreate->eMissile >= sgptDataTables->nNumMissiles)
		return NULL;
	if (UnitGetType(ptCreate->hSource) != UNIT_PLAYER && UnitGetType(ptCreate->hSource) != UNIT_MONSTER)
		return NULL;
	ptStats = MissilesGetRec(ptCreate->eMissile);
	if (ptStats == NULL)
		return NULL;
	if (ptCreate->dwFlags & MISSFLAG_POSITION)
	{
		nX = ptCreate->nX;
		nY = ptCreate->nY;
	}
	else
	{
		if (ptCreate->hSpawnLocation == NULL)
			return NULL;
		nX = UnitReadX(ptCreate->hSpawnLocation);
		nY = UnitReadY(ptCreate->hSpawnLocation);
	}
	hRoom = RoomFindAt(UnitGetPathRoom(ptCreate->hSource), nX, nY);
	if (hRoom == NULL)
		return NULL;
	if (ptCreate->dwFlags & MISSFLAG_TARGETREL)
	{
		nTargetX = ptCreate->nDX + nX;
		nTargetY = ptCreate->nDY + nY;
	}
	else if (ptCreate->dwFlags & MISSFLAG_TARGETABS)
	{
		nTargetX = ptCreate->nDX;
		nTargetY = ptCreate->nDY;
	}
	else
	{
		nTargetX = nX;
		nTargetY = nY;
	}
	if (ptCreate->dwFlags & MISSFLAG_VELOCITY)
	{
		if (ptCreate->dwFlags & MISSFLAG_VELOCITY256)
			nVel = ptCreate->nVelocity;
		else
			nVel = ptCreate->nVelocity << 8;
	}
	else
		nVel = (ptStats->Vel + ptCreate->nLevel * ptStats->VelLev / 8) << 8;
	if ((ptStats->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_CanSlow]) && StatsGetState(ptCreate->hSource, 87))
	{
		ptStatList = StatsFindListByState(ptCreate->hSource, 87);
		if (ptStatList != NULL)
			nVel = nVel * StatsListGetValueA(ptStatList, 161, 0) / 100;
	}
	if (nVel)
		nVel = nVel * 75 / 100;
	hTarget = ptCreate->hTarget;
	if (nVel)
	{
		if (hTarget == NULL)
		{
			if (nTargetX == nX && nTargetY == nY)
			{
				nTargetX++;
				nTargetY++;
			}
		}
		else if (hTarget != ptCreate->hSource)
		{
			if (UnitReadX(hTarget) == UnitReadX(ptCreate->hSource) && UnitReadY(hTarget) == UnitReadY(ptCreate->hSource))
			{
				hTarget = NULL;
				nTargetX++;
				nTargetY++;
			}
		}
		nTX = nTargetX;
		nTY = nTargetY;
		if (hTarget != NULL)
		{
			nTX = UnitReadX(hTarget);
			nTY = UnitReadY(hTarget);
		}
		nDist = nTX - nX;
		if (nDist < 0)
			nDist = -nDist;
		if (nDist >= 100)
			return NULL;
		nDist = nTY - nY;
		if (nDist < 0)
			nDist = -nDist;
		if (nDist >= 100)
			return NULL;
	}
	hMissile = SUnitCreate(UNIT_MISSILE, ptCreate->eMissile, nX, nY, ptGame, hRoom, 1, ptStats->CollideType, 0);
	if (hMissile == NULL)
		return NULL;
	if (ptCreate->dwFlags & MISSFLAG_RANGE)
		nRange = ptCreate->nRange;
	else
	{
		nRange = ptCreate->nLevel * ptStats->LevRange + ptStats->nRange;
		nRange = MissilesAddSubLoops(ptCreate, ptStats, nRange);
	}
	if (ptCreate->dwFlags & MISSFLAG_RANGEDEC)
	{
		nRange -= ptCreate->nRangeDec;
		hMissile->nAnimPos = ptCreate->nRangeDec << 8;
	}
	MissileSetRange(hMissile, nRange);
	MissileSetRangeLeft(hMissile, nRange);
	if (ptCreate->dwFlags & MISSFLAG_ACTIVATE)
	{
		nRange -= ptCreate->nActivate;
		MissileSetActivateAt(hMissile, nRange);
	}
	else
	{
		nRange -= ptStats->Activate;
		MissileSetActivateAt(hMissile, nRange);
	}
	hPath = hMissile->ptPath;
	if (hPath == NULL)
		return NULL;
#line 359
	PathSetVelocity(hPath, 0, D2_THIS_FILE, __LINE__);
	if (hTarget != NULL)
		PathSetTarget(hPath, hTarget);
	else
		PathSetTargetCoord(hPath, nTargetX, nTargetY);
	if (ptStats->Collision)
		PathSetCollisionMask(hPath, 64);
	else
		PathSetCollisionMask(hPath, 0);
	PathSetCollisionTestMask(hPath, gptMissileModeChart[ptStats->CollideType].dwPattern);
	if (ptStats->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_CanDestroy])
		hMissile->dwFlags0 |= 4;
	if (nVel)
	{
#line 387
		PathSetVelocity(hPath, nVel, D2_THIS_FILE, __LINE__);
		PathCompute(hPath, hMissile, 0);
	}
	MissileSetLastCollideUnit(hMissile, ptCreate->hSource);
	PathSetAccel(hPath, (short)ptStats->Accel);
	PathSetMaxVelocity(hPath, ptStats->MaxVel << 8);
	if (ptCreate->dwFlags & MISSFLAG_ARRIVE)
	{
		nDist = UnitUtilGetDistance(hMissile, nTargetX, nTargetY);
		if (nDist == 0)
			nDist = 1;
		dwStep = nVel << 4;
		dwFrames = 0;
		if (dwStep)
			dwFrames = (nDist << 16) / dwStep;
		MissileSetRangeLeft(hMissile, dwFrames);
	}
	StatsUnitAllocStats(hMissile, 0, NULL, NULL);
	if (ptCreate->pfnModify != NULL)
		ptCreate->pfnModify(hMissile, ptCreate->dwModifyArg);
	MissileSetIndexedByte(hMissile, ptCreate->nSkill);
	MissileSetLevel(hMissile, ptCreate->nLevel);
	MissilesSetDamage(ptCreate->hSource, ptCreate->hSpawnLocation, hMissile, ptCreate->nLevel);
	UnitSetLinkedUnit(hMissile, ptCreate->hSource);
	hMissile->dwFlags0 &= ~8;
	MissilesRollPierce(hMissile, ptCreate->hSource);
	if (ptCreate->dwFlags & MISSFLAG_STAT13)
		StatsUnitSetValue(hMissile, 19, ptCreate->nToHit, 0);
	if (ptCreate->dwFlags & MISSFLAG_LINKED)
		MissileSetFlags(hMissile, MissileGetFlags(hMissile) | 2);
	MonsterUniqueMissileMods(ptGame, ptCreate->hSource, hMissile);
	StatsUnitSetValue(hMissile, 327, ptStats->DamageRate, 0);
	return hMissile;
}

void __fastcall MissilesSendToClient(CLIENT *ptClient, GAME *ptGame, UNIT *hMissile, BOOL fTarget)
{
	SCMDMISSILE tPacket;
	UNIT *hOwner;
	MISSILESTXT *ptStats;

	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return;
	ptStats = MissilesGetRec(UnitGetClass(hMissile));
	if (ptStats == NULL || !(ptStats->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_ClientSend]))
		return;
	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 115;
	tPacket.wClass = (WORD)MissileGetClassId(hMissile);
	tPacket.nX = UnitReadX(hMissile);
	tPacket.nY = UnitReadY(hMissile);
	if (fTarget)
	{
		tPacket.nTargetX = PathGetTargetX(hMissile->ptPath);
		tPacket.nTargetY = PathGetTargetY(hMissile->ptPath);
	}
	tPacket.wRangeLeft = (WORD)MissileGetRangeLeft(hMissile);
	tPacket.bOwnerType = (BYTE)UnitGetType(hOwner);
	tPacket.dwOwnerId = UnitGetId(hOwner);
	tPacket.bLevel = (BYTE)MissileGetLevel(hMissile);
	tPacket.bPierce = (BYTE)StatsUnitGetValue(hMissile, STATS_PIERCE_IDX, 0);
	SCmdSendMissile(ptClient, &tPacket);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0059fff0) */
WORD __fastcall MissilesGetWord(WORD wValue)
{
	return wValue;
}
