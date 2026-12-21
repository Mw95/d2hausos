#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\MISSILES\\Missiles.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/SCmd.h"
#include "../GAME/Event.h"
#include "../MONSTER/MonsterUnique.h"
#include "Missiles.h"
#include "MissMode.h"
#include "../UNIT/SUnit.h"
#include "../SKILLS/Skills.h"

#define UNIT_MONSTER		1
#define UNIT_MISSILE		3

#define MISSFLAG_POSITION	1
#define MISSFLAG_TARGETREL	2
#define MISSFLAG_VELOCITY	4
#define MISSFLAG_SUBLOOP	8
#define MISSFLAG_VELOCITY256	16
#define MISSFLAG_TARGETABS	32
#define MISSFLAG_RANGEDEC	512
#define MISSFLAG_ARRIVE		1024
#define MISSFLAG_ACTIVATE	2048
#define MISSFLAG_STAT13		4096
#define MISSFLAG_RANGE		32768

struct MISSILESKILLTXT
{
 	BYTE		unobserved_000[296];
 	BYTE		HitShift;
 	BYTE		SrcDam;
 	BYTE		unobserved_12a[300 - 298];
 	int			MinDam;
 	int			MaxDam;
 	int			LevDam[3];
 	BYTE		EType;
 	BYTE		unobserved_141[324 - 321];
 	int			EMin;
 	int			EMax;
 	int			ELev[3];
 	int			ELen;
 	int			ELevLen[3];
};

#pragma pack(push, 1)
struct MISSILEPACKET66
{
 	BYTE		bCmd;
 	BYTE		unobserved_01[4];
 	WORD		wClass;
 	int			nX;
 	int			nY;
 	int			nTargetX;
 	int			nTargetY;
 	WORD		wRangeLeft;
 	BYTE		bOwnerType;
 	DWORD		dwOwnerId;
 	BYTE		bLevel;
 	BYTE		abField1f[2];
};
#pragma pack(pop)

EVENT * __fastcall MissilesUnitInit(GAME *ptGame, UNIT *hUnit, DWORD dwUnitId)
{
	D2CommonMissileCreateMissileData(hUnit);
	hUnit->dwFlags0 &= ~10;
	hUnit->dwId = dwUnitId;
	EventUnitInit(ptGame, hUnit);
	return EventAddPersistent(ptGame, hUnit, 0);
}

void __fastcall MissilesUnitFree(GAME *ptGame, UNIT *hUnit)
{
	D2CommonMissileFreeMissileData(hUnit);
	D2CommonStatsUnitFreeStats(hUnit);
	EventUnitFree(ptGame, hUnit);
}

struct MISSILEDAMAGE
{
	DWORD		dwFlags;
	int			nMinDamage;
	int			nMaxDamage;
	int			nFireMin;
	int			nFireMax;
	int			nFireLength;
	int			nLightMin;
	int			nLightMax;
	int			nMagicMin;
	int			nMagicMax;
	int			nColdMin;
	int			nColdMax;
	int			nColdLength;
	int			nPoisonMin;
	int			nPoisonMax;
	int			nPoisonLength;
	int			nLifeMin;
	int			nLifeMax;
	int			nManaMin;
	int			nManaMax;
	int			nStaminaMin;
	int			nStaminaMax;
	int			nStunLength;
	int			nBurnMin;
	int			nBurnMax;
	int			nBurnLength;
};
typedef struct MISSILEDAMAGE MISSILEDAMAGE;

UNIT *__fastcall MissilesCreate(GAME *ptGame, MISSILECREATE *ptCreate)
{
	MISSILESTXT *ptStats = NULL;
	MISSILESTXT *ptMissileTxt;
	GAMEROOM *hRoom;
	UNIT *hMissile, *hSource;
	void *hPath;
	void *ptStatList;
	DWORD nXYVel;
	int nX, nY, nTargetX, nTargetY, nTX, nTY, nDist, nVel, nVelPct, nRange, nLevel;
	int nPierce, nChance, nPierceMax, i;
	MISSILEDAMAGE tDamage;

	nVelPct = 100;
	if (!ptCreate->hSource)
	return NULL;
	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptCreate->eMissile);
#line 358
	D2ASSERT(ptStats);
#line 359
	D2WARN(UnitGetType (ptCreate->hSource) == UNIT_PLAYER || UnitGetType (ptCreate->hSource) == UNIT_MONSTER);
	if (ptCreate->dwFlags & MISSFLAG_POSITION)
	{
		nX = ptCreate->nX;
		nY = ptCreate->nY;
	}
	else
	{
#line 376
		D2ASSERT(ptCreate->hSpawnLocation);
		nX = D2CommonUnitGetX(ptCreate->hSpawnLocation);
		nY = D2CommonUnitGetY(ptCreate->hSpawnLocation);
	}
	hRoom = (GAMEROOM *)D2CommonDungeonFindRoomGame(D2CommonUnitGetPathRoom(ptCreate->hSource), nX, nY);
	if (!hRoom)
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
		nVel = ptStats->Vel << 8;
	if (ptStats->NeverDup && ptCreate->hSource && D2CommonStatsGetState(ptCreate->hSource, 87))
	{
		ptStatList = (void *)D2CommonStatsFindListByState(ptCreate->hSource, 87);
		if (ptStatList)
		{
			nVelPct = D2CommonStatsListGetValueA(ptStatList, 161);
			nVel = nVel * nVelPct / 100;
		}
	}
	if (nVel)
	{
		nVel = nVel * 75 / 100;
		if (nVel)
		{
			if (!ptCreate->hTarget && nTargetX == nX && nTargetY == nY)
			{
				nTargetX++;
				nTargetY++;
			}
			else if (ptCreate->hTarget && ptCreate->hSource && ptCreate->hTarget != ptCreate->hSource)
			{
				nTX = D2CommonUnitGetX(ptCreate->hTarget);
				if (nTX == (int)D2CommonUnitGetX(ptCreate->hSource))
				{
					nTY = D2CommonUnitGetY(ptCreate->hTarget);
					if (nTY == (int)D2CommonUnitGetY(ptCreate->hSource))
					{
						nTargetX++;
						nTargetY++;
						ptCreate->hTarget = NULL;
					}
				}
			}
			nTX = nTargetX;
			nTY = nTargetY;
			if (ptCreate->hTarget)
			{
				nTX = D2CommonUnitGetX(ptCreate->hTarget);
				nTY = D2CommonUnitGetY(ptCreate->hTarget);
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
	}
	hMissile = SUnitCreate(UNIT_MISSILE, ptCreate->eMissile, nX, nY, ptGame, hRoom, 1, ptStats->CollideType, 0);
	if (!hMissile)
		return NULL;
	if (ptCreate->dwFlags & MISSFLAG_RANGE)
		nRange = ptCreate->nRange;
	else
	{
		nRange = ptCreate->nLevel * ptStats->LevRange + ptStats->Range;
		if ((ptCreate->dwFlags & MISSFLAG_SUBLOOP) && ptStats->SubLoop)
			nRange += (ptStats->SubStop - ptStats->SubStart) * ptCreate->nSubLoops;
		if (nVelPct && nVelPct != 100)
			nRange += nRange * 100 / nVelPct;
	}
	if (ptCreate->dwFlags & MISSFLAG_RANGEDEC)
	{
		nRange -= ptCreate->nRangeDec;
		UNIT7(hMissile)->nAnimPos = ptCreate->nRangeDec << 8;
	}
	D2CommonMissileSetRange(hMissile, nRange);
	D2CommonMissileSetRangeLeft(hMissile, nRange);
	if (ptCreate->dwFlags & MISSFLAG_ACTIVATE)
	{ nRange -= ptCreate->nActivate; D2CommonMissileSetActivateAt(hMissile, nRange); }
	else
	{ nRange -= ptStats->Activate; D2CommonMissileSetActivateAt(hMissile, nRange); }

	hPath = hMissile->ptPath;
#line 486
	D2ASSERT(hPath);
	D2CommonPathSetVelocity(hPath, 0);
	if (ptCreate->hTarget)
		D2CommonPathSetTarget(hPath, ptCreate->hTarget);
	else
		D2CommonPathSetTargetCoord(hPath, nTargetX, nTargetY);
	if (ptStats->Collision) D2CommonPathSetCollisionMask(hPath, 64); else D2CommonPathSetCollisionMask(hPath, 0);
	D2CommonPathSetCollisionTestMask(hPath, gptMissileModeChart[ptStats->CollideType].dwPattern);
	if (ptStats->CanDestroy)
		hMissile->dwFlags0 |= 4;
	if (nVel)
	{
		D2CommonPathSetVelocity(hPath, nVel);
		D2CommonPathCompute(hPath, hMissile, 0);
	}
	D2CommonMissileSetLastCollideUnit(hMissile, ptCreate->hSource);
	D2CommonPathSetAccel(hPath, ptStats->Accel);
	D2CommonPathSetMaxVelocity(hPath, ptStats->MaxVel << 8);
	if (ptCreate->dwFlags & MISSFLAG_ARRIVE)
	{
		nDist = D2CommonUnitUtilGetDistance(hMissile, nTargetX, nTargetY);
		if (!nDist)
			nDist = 1;
		nXYVel = nVel << 4;
#line 520
		D2ASSERT(nXYVel);
		D2CommonMissileSetRangeLeft(hMissile, (nDist << 16) / nXYVel);
	}

	D2CommonStatsUnitAllocStats(hMissile, 0);
	if (ptCreate->pfnModify)
	{
#line 531
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptCreate->pfnModify), "ptCreate->pfnModify");
		ptCreate->pfnModify(hMissile, ptCreate->dwModifyArg);
	}
	nLevel = ptCreate->nLevel;
	D2CommonMissileCalcDamage(&tDamage, ptCreate->hSource, NULL, hMissile, hMissile->dwClassId, nLevel);
	D2CommonMissileSetDamage(hMissile, &tDamage, nLevel);
	D2CommonMissileSetLevel(hMissile, ptCreate->nLevel);
	D2CommonUnitSetLinkedUnit(hMissile, ptCreate->hSource);
	hMissile->dwFlags0 &= ~8;
	nPierce = 0;
	i = 0;
	hSource = ptCreate->hSource;
	if ((!hSource || UnitGetType(hSource) == UNIT_PLAYER || UnitGetType(hSource) == UNIT_MONSTER) && (ptMissileTxt = (MISSILESTXT *)D2CommonMissileTblsGetMissile(D2CommonMissileGetClassId(hMissile)))->Pierce)
	{
		DWORD dwSeedA, dwSeedB;
		ptStatList = (void *)D2CommonStatsFindListByState(hSource, 69);
		if (ptStatList)
			nPierce = D2CommonStatsListGetValueA(ptStatList, 166);
		nChance = 0;
		if (nPierce)
			nChance = D2CommonSkillsCalcCurveParamOne(nPierce, SKILL_PIERCE);
		if (ptMissileTxt->SrcDamage)
			nChance += D2CommonStatsGetTotalValue(hSource, 156);
		if (nChance)
		{
			D2SEED *ptSeed;

			ptSeed = &hMissile->tSeed;
			SUnitGetTarget(ptGame, hSource);
			if (SkillsGetTargetSpot(ptGame, hSource, (int *)&dwSeedA, (int *)&dwSeedB))
			{
				D2CommonSeedSet(ptSeed, dwSeedB + dwSeedA);
				nPierceMax = D2CommonSkillsGetTypeParamThree(SKILL_PIERCE);
				while (1)
				{
					if (i >= nPierceMax)
						break;
					if ((int)D2CommonSeedRand(ptSeed, 100) >= nChance)
						break;
					i++;
				}
				D2CommonMissileSetIndexedByte(hMissile, 1, i);
			}
		}
	}
	if (D2CommonStatsGetState(ptCreate->hSource, 64))
		D2CommonMissileSetIndexedByte(hMissile, 0, D2CommonSkillsCalcNodeLevel(ptCreate->hSource, D2CommonSkillsFindByKey(ptCreate->hSource, 9, -1), 1));
	if (ptCreate->dwFlags & MISSFLAG_STAT13)
		D2CommonStatsUnitSetValue(hMissile, 19, ptCreate->nToHit);
	MonsterUniqueMissileMods(ptGame, ptCreate->hSource, hMissile);
	return hMissile;
}

void __fastcall MissilesSendToClient(CLIENT *ptClient, GAME *ptGame, UNIT *hMissile, BOOL fTarget)
{
	struct MISSILEPACKET66 tPacket;
	UNIT *hOwner;
	DWORD i;
	int j;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hOwner)
		return;
#line 572
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	if (!((MISSILESTXT *)D2CommonMissileTblsGetMissile(hMissile->dwClassId))->ClientSend)
		return;
	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 115;
	tPacket.wClass = (WORD)D2CommonMissileGetClassId(hMissile);
	tPacket.nX = D2CommonUnitGetX(hMissile);
	tPacket.nY = D2CommonUnitGetY(hMissile);
	if (fTarget)
	{
		tPacket.nTargetX = D2CommonPathGetTargetXRaw((DWORD)hMissile->ptPath);
		tPacket.nTargetY = D2CommonPathGetTargetYRaw((DWORD)hMissile->ptPath);
	}
	tPacket.wRangeLeft = (WORD)D2CommonMissileGetRangeLeft(hMissile);
	tPacket.bOwnerType = (BYTE)hOwner->eType;
	tPacket.dwOwnerId = hOwner->dwId;
	tPacket.bLevel = (BYTE)D2CommonMissileGetLevel(hMissile);
	for (j = 0; j < 2; j++)
		tPacket.abField1f[j] = D2CommonMissileGetIndexedByte(hMissile, j);
	SCmdSendMissile(ptClient, (const struct SCMDCOPY33 *)&tPacket);
}

BOOL __fastcall MissilesCollideMonster(UNIT *hUnit)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (hUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

BOOL __fastcall MissilesCollidePlayer(UNIT *hUnit)
{
	int nType;

	nType = UnitGetType(hUnit);
	if (nType == UNIT_MONSTER && !D2CommonStatsUnitGetAlignment(hUnit))
		return TRUE;
	if (nType != UNIT_PLAYER)
		return FALSE;
	if (hUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

BOOL __fastcall MissilesCollideUnit(UNIT *hUnit)
{
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (hUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

BOOL __fastcall MissilesCollideMissile(UNIT *hUnit)
{
	if (UnitGetType(hUnit) != UNIT_MISSILE)
		return FALSE;
	return ((MISSILESTXT *)D2CommonMissileTblsGetMissile(hUnit->dwClassId))->CanDestroy != 0;
}

static __inline BOOL MissilesInRadiusClear(DWORD *tField, GAMEROOM *hRoom, int *pnX, int *pnY)
{
	while (D2CommonFieldTblsStep(tField, pnX, pnY))
	{
		if (D2CommonCollisnTestPoint(hRoom, *pnX, *pnY, 4) == 4)
			return FALSE;
	}
	return TRUE;
}

void __fastcall MissilesCreateInRadius(GAME *ptGame, UNIT *hUnit, int nRadius, int eMissile)
{
	MISSILECREATE tCreate;
	GAMEROOM *hRoom;
	DWORD *tField;
	DWORD i;
	int nX, nY, nRadiusSq, nDX, nDY, nPosX, nPosY, nStepX, nStepY;

	tField = D2CommonFieldTblsAllocPair();
	nX = D2CommonUnitGetX(hUnit);
	nY = D2CommonUnitGetY(hUnit);
	nRadiusSq = nRadius * nRadius;
	D2CommonFieldTblsSetPair(tField, nX, nY);
	for (i = 0; i < sizeof(MISSILECREATE) / sizeof(DWORD); i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = SUnitGetOwner(ptGame, hUnit);
	tCreate.nLevel = D2CommonStatsUnitGetValue(hUnit, 12);
	tCreate.eMissile = eMissile;
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
	nDX = -nRadius;
	if (nDX <= nRadius)
	{
		nPosX = nDX + nX;
		do
		{
			nDY = -nRadius;
			if (nDY <= nRadius)
			{
				for (nPosY = nDY + nY; nDY <= nRadius; nDY++, nPosY++)
				{
					nStepY = nPosY;
					nStepX = nPosX;
					if (!hRoom || nDY * nDY + nDX * nDX > nRadiusSq)
						continue;
					if (!MissilesInRadiusClear(tField, hRoom, &nStepX, &nStepY))
						continue;
					hRoom = (GAMEROOM *)D2CommonDungeonFindRoomGame(hRoom, nPosX, nPosY);
					if (hRoom && !D2CommonDungeonRoomIsTown(hRoom))
					{
						tCreate.nX = nPosX;
						tCreate.nY = nPosY;
						MissilesCreate(ptGame, &tCreate);
					}
				}
			}
		} while (++nDX, nPosX++, nDX <= nRadius);
	}
	D2CommonFieldTblsFreePair(tField);
}
