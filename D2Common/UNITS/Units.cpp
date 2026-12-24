/* The statement logic of the functions that 1.10 rewrote, the weapon class reader, UnitReadRoom, UnitIsBarbarian and the functions from UnitGetOverlayHeightClass to UnitIsNearObject, UnitGetWeaponNumber, UnitGetTypeFlags, UnitKeepLinkedUnit, UnitSetLinkedUnit, UnitUpdateMonsterSpeed, UnitGetModeSpeedBase, UnitInitModeAnim and UnitTestLineCollision follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\UNITS\\Units.cpp"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "Storm.h"
#include "../MinMax.h"
#define MONSTATS2_GETTERS_IN_FILE
#include "UnitsLocal.h"
#include "../DATATBLS/DataTbls.h"

static __inline BYTE UnitReadComponent(PTUNIT ptUnit, int nPart)
{
	if (ptUnit == NULL)
		return 0;
	return ptUnit->eType == UNIT_MONSTER && ptUnit->uTypeData.ptMonsterData != NULL ? ptUnit->uTypeData.ptMonsterData->abComponentVariations[nPart] : 0;
}

static __inline PTPLRINFO UnitReadPlrInfo(PTUNIT ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_PLAYER)
		return ptUnit->uTypeData.ptPlrInfo;
	return NULL;
}

static __inline DWORD UnitTestMonStatsFlag(PTUNIT ptUnit, int nFlag)
{
	if (ptUnit == NULL)
		return 0;
	return MonStatsTestFlag(MonStatsGetRec(ptUnit->dwClassId), nFlag);
}

static __inline PTGAMEROOM UnitReadRoom(PTUNIT ptUnit)
{
	PTPATH ptPath;

	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptStaticPath->hRoom;
	else
	{
		ptPath = ptUnit->ptPath;
		if (ptPath != NULL)
			return PathGetRoom(ptPath);
		else
			return NULL;
	}
}

struct UNITSPEEDSTAT
{
	int eKind;
	int nLimit;
	int nStat;
};

void __fastcall UnitChangeFlags0(PTUNIT ptUnit, DWORD dwFlags, BOOL fSet);

static __inline int UnitClampRate(int nValue, int nMin, int nMax)
{
	return D2CommonMin(D2CommonMax(nValue, nMin), nMax);
}

static __inline void UnitWriteAnimRate(PTUNIT ptUnit, int nRate)
{
	ptUnit->nAnimRate = UnitClampRate(nRate, 0, 32767);
}

static __inline PTSTATLIST UnitNewStatList(PTUNIT ptUnit, DWORD dwFlags)
{
	return StatsAllocList(UnitReadPool(ptUnit), dwFlags, 0, UnitGetType(ptUnit), UnitGetId(ptUnit));
}

BYTE __stdcall UnitGetPathFlagByte(PTUNIT ptUnit)
{
#line 949
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
		return ptUnit->ptStaticPath->bPathFlag;
	}
	return PathGetFacing(ptUnit->ptPath);
}

PTSKILL __stdcall UnitGetFirstSkill(HUNIT hUnit)
{
#line 1586
	D2ASSERT(hUnit);
	return SkillsHeadGetFirst(hUnit->field_c8);
}

PTSKILL __stdcall UnitGetLeftSkill(HUNIT hUnit)
{
#line 1595
	D2ASSERT(hUnit);
	return SkillsHeadGetLeftSkill(hUnit->field_c8);
}

PTSKILL __stdcall UnitGetRightSkill(HUNIT hUnit)
{
#line 1604
	D2ASSERT(hUnit);
	return SkillsHeadGetRightSkill(hUnit->field_c8);
}

void __stdcall UnitSetSkillThirdCached(HUNIT hUnit, PTSKILL ptSkill)
{
#line 1613
	D2ASSERT(hUnit);
	SkillsHeadSetThirdCached(hUnit->field_c8, ptSkill);
}

PTSKILL __stdcall UnitGetSkillThirdCached(HUNIT hUnit)
{
#line 1622
	D2ASSERT(hUnit);
	return SkillsHeadGetThirdCached(hUnit->field_c8);
}

PTUNIT __stdcall UnitAlloc(struct D2POOLSYSTEM *pMemPool, DWORD eType)
{
	PTUNIT ptUnit;

#line 1640
	ptUnit = (PTUNIT)D2ALLOCPOOL(pMemPool, sizeof(UNIT));
	memset(ptUnit, 0, sizeof(UNIT));
	ptUnit->eType = eType;
	ptUnit->pMemPool = pMemPool;
	switch (eType)
	{
	case UNIT_MONSTER:
#line 1653
		ptUnit->uTypeData.ptMonsterData = (PTMONSTERDATA)D2ALLOCPOOL(pMemPool, sizeof(MONSTERDATA));
		memset(ptUnit->uTypeData.ptPlrInfo, 0, sizeof(MONSTERDATA));
		break;
	}
	return ptUnit;
}

void __stdcall UnitFree(PTUNIT ptUnit)
{
	if (ptUnit != NULL)
	{
		StatsUnitFreeStats(ptUnit);
		SkillsFreeList(ptUnit);
		switch (UnitGetType(ptUnit))
		{
		case UNIT_MONSTER:
#line 1684
			D2FREEPOOL(UnitReadPool(ptUnit), ptUnit->uTypeData.ptPlrInfo);
			break;
		}
		ptUnit->eType = 6;
		ptUnit->dwId = -1;
#line 1694
		D2FREEPOOL(ptUnit->pMemPool, ptUnit);
	}
}

/* STAND-IN: dead function: uncalled since 1.06b (in 1.06b's image), uncalled in 1.14d at the same place; its lines 1705, 1707 fit 1.10's gap 1694 - 1726 */
void __fastcall UnitSetRoomTilePath(PTUNIT ptUnit, int nX, int nY, int nTargetX, int nTargetY)
{
	PTUNITAUXBLOCK ptAux;

#line 1705
	D2ASSERT(ptUnit);
#line 1707
	D2ASSERT(ptUnit->eType == UNIT_ROOMTILE);
	ptAux = ptUnit->ptStaticPath;
	ptAux->tRoomTileCoord.dwX = nX;
	ptAux->tRoomTileCoord.dwY = nY;
	ptAux->tTargetCoord.dwX = nTargetX;
	ptAux->tTargetCoord.dwY = nTargetY;
}

DWORD __stdcall UnitGetXFixed(PTUNIT ptUnit)
{
#line 1726
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		return ptUnit->ptStaticPath->tRoomTileCoord.dwX << 16;
	}
	return PathGetRawX(ptUnit->ptPath);
}

DWORD __stdcall UnitGetYFixed(PTUNIT ptUnit)
{
#line 1748
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		return ptUnit->ptStaticPath->tRoomTileCoord.dwY << 16;
	}
	return PathGetRawY(ptUnit->ptPath);
}

void __stdcall UnitSetX(PTUNIT ptUnit, DWORD dwX)
{
#line 1769
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		break;
	default:
#line 1780
		D2ASSERT(0);
	}
	ptUnit->ptStaticPath->tRoomTileCoord.dwX = dwX;
}

void __stdcall UnitSetY(PTUNIT ptUnit, DWORD dwY)
{
#line 1792
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		break;
	default:
#line 1803
		D2ASSERT(0);
	}
	ptUnit->ptStaticPath->tRoomTileCoord.dwY = dwY;
}

DWORD __stdcall UnitGetSizeX(PTUNIT ptUnit)
{
	PTMONSTATS2TXT ptMonStats2;
	PTMISSILESTXT ptMissile;
	PTOBJECTUNITDATA ptObject;

	if (ptUnit == NULL)
		return 0;
	DWORD eType;

	eType = UnitGetType(ptUnit);
	switch (eType)
	{
	case UNIT_PLAYER:
		return 2;
	case UNIT_MONSTER:
		ptMonStats2 = MonStats2GetRec(UnitGetClass(ptUnit));
		if (ptMonStats2 != NULL)
			return ptMonStats2->SizeX;
		break;
	case UNIT_OBJECT:
		ptObject = ptUnit->uTypeData.ptObjectData;
		return ptObject->ptClassInfo->SizeX;
	case UNIT_ITEM:
		return 1;
	case UNIT_MISSILE:
		ptMissile = MissilesGetRec(UnitGetClass(ptUnit));
		if (ptMissile != NULL)
			return ptMissile->Size;
		break;
	case UNIT_ROOMTILE:
		return 0;
	default:
		return 0;
	}
	return 0;
}

DWORD __stdcall UnitGetSizeY(PTUNIT ptUnit)
{
	PTMONSTATS2TXT ptMonStats2;
	PTMISSILESTXT ptMissile;
	PTOBJECTUNITDATA ptObject;

#line 1861
	D2ASSERT(ptUnit);
	DWORD eType;

	eType = UnitGetType(ptUnit);
	switch (eType)
	{
	case UNIT_PLAYER:
		return 2;
	case UNIT_MONSTER:
		ptMonStats2 = MonStats2GetRec(UnitGetClass(ptUnit));
		if (ptMonStats2 != NULL)
			return ptMonStats2->SizeY;
		break;
	case UNIT_OBJECT:
		ptObject = ptUnit->uTypeData.ptObjectData;
		return ptObject->ptClassInfo->SizeY;
	case UNIT_ITEM:
		return 1;
	case UNIT_MISSILE:
		ptMissile = MissilesGetRec(UnitGetClass(ptUnit));
		if (ptMissile != NULL)
			return ptMissile->Size;
		break;
	case UNIT_ROOMTILE:
		return 0;
	default:
		return 0;
	}
	return 0;
}

DWORD __stdcall UnitGetScreenX(PTUNIT ptUnit)
{
#line 1903
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		return ptUnit->ptStaticPath->tGameCoord.dwX;
	}
	return PathGetScreenX(ptUnit->ptPath);
}

DWORD __stdcall UnitGetScreenY(PTUNIT ptUnit)
{
#line 1924
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		return ptUnit->ptStaticPath->tGameCoord.dwY;
	}
	return PathGetScreenY(ptUnit->ptPath);
}

DWORD __stdcall UnitGetDistanceX(HUNIT hUnitA, HUNIT hUnitB)
{
	int nDiff;

	nDiff = UnitReadX(hUnitA) - UnitReadX(hUnitB);
	if (nDiff < 0)
		nDiff = -nDiff;
	return nDiff;
}

DWORD __stdcall UnitGetDistanceY(HUNIT hUnitA, HUNIT hUnitB)
{
	int nDiff;

	nDiff = UnitReadY(hUnitA) - UnitReadY(hUnitB);
	if (nDiff < 0)
		nDiff = -nDiff;
	return nDiff;
}

void __stdcall UnitSetScreenX(PTUNIT ptUnit, DWORD dwValue)
{
#line 1964
	D2ASSERT(ptUnit);
	PathSetScreenX(ptUnit->ptPath, dwValue);
}

void __stdcall UnitSetScreenY(PTUNIT ptUnit, DWORD dwValue)
{
#line 1976
	D2ASSERT(ptUnit);
	PathSetScreenY(ptUnit->ptPath, dwValue);
}

void __stdcall UnitGetPosition(PTUNIT ptUnit, GAMECOORD *ptOut)
{
	PTUNITAUXBLOCK ptAux;
	PTPATH ptPath;

#line 1988
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		ptAux = ptUnit->ptStaticPath;
		ptOut->dwX = ptAux->tRoomTileCoord.dwX;
		ptOut->dwY = ptAux->tRoomTileCoord.dwY;
		return;
	}
	ptPath = ptUnit->ptPath;
	if (ptPath != NULL)
	{
		ptOut->dwX = PathGetGameX(ptUnit->ptPath);
		ptOut->dwY = PathGetGameY(ptUnit->ptPath);
		return;
	}
	ptOut->dwX = 0;
	ptOut->dwY = 0;
}

void __stdcall UnitGetScreenPosition(PTUNIT ptUnit, GAMECOORD *ptOut)
{
	PTUNITAUXBLOCK ptAux;

#line 2017
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		ptAux = ptUnit->ptStaticPath;
		ptOut->dwX = ptAux->tGameCoord.dwX;
		ptOut->dwY = ptAux->tGameCoord.dwY;
		return;
	}
	ptOut->dwX = PathGetScreenX(ptUnit->ptPath);
	ptOut->dwY = PathGetScreenY(ptUnit->ptPath);
}

/* STAND-IN: dead function: uncalled since 1.06b (in 1.06b's image), uncalled in 1.14d at the same place; 24 and 13 lines to its neighbours as in 1.09d */
void __fastcall UnitSetRoomTileGameCoord(PTUNIT ptUnit, int nX, int nY)
{
	PTUNITAUXBLOCK ptAux;

#line 2041
	D2ASSERT(ptUnit);
#line 2043
	D2ASSERT(ptUnit->eType == UNIT_ROOMTILE);
	ptAux = ptUnit->ptStaticPath;
	ptAux->tGameCoord.dwX = nX;
	ptAux->tGameCoord.dwY = nY;
}

DWORD __fastcall UnitGetTypeFlags(PTUNIT ptUnit)
{
	PTOBJECTCLASSINFO ptClassInfo;
	int eType;

#line 2056
	D2ASSERT(ptUnit);
	eType = UnitGetType(ptUnit);
	switch (eType)
	{
	case UNIT_OBJECT:
		ptClassInfo = ptUnit->uTypeData.ptObjectData->ptClassInfo;
		if (ptClassInfo->IsDoor)
		{
			if (ptClassInfo->BlocksVis)
				return 2054;
			if (ptClassInfo->BlockMissile)
				return 2052;
			return 1024;
		}
		if (ptClassInfo->SubClass & 4)
			return 32768;
		if (ptClassInfo->BlockMissile)
			return 1028;
		return 1024;
	case UNIT_ROOMTILE:
		return 1;
	case UNIT_ITEM:
		return 512;
	default:
		return PathGetCollisionMask(ptUnit->ptPath);
	}
}

void __stdcall UnitClearCollision(PTUNIT ptUnit)
{
	CollisnClearArea(UnitReadRoom(ptUnit), UnitReadX(ptUnit), UnitReadY(ptUnit), UnitGetSizeX(ptUnit), UnitGetSizeY(ptUnit), UnitGetTypeFlags(ptUnit));
}

void __stdcall UnitSetCollision(HUNIT hUnit, GAMEROOM *hRoom, int nX, int nY)
{
	DWORD dwSizeX;
	DWORD dwSizeY;
	DWORD dwFlags;

#line 2123
	D2ASSERT(hUnit);
	dwSizeX = UnitGetSizeX(hUnit);
	dwSizeY = UnitGetSizeY(hUnit);
	if (dwSizeX && dwSizeY)
	{
		dwFlags = UnitGetTypeFlags(hUnit);
		CollisnSetArea(hRoom, nX, nY, dwSizeX, dwSizeY, dwFlags);
	}
}

void __stdcall UnitInitPosition(PTUNIT ptUnit, PTGAMEROOM hRoom, DWORD dwTileX, DWORD dwTileY)
{
	PTUNITAUXBLOCK ptPath;
	int nX;
	int nY;

#line 2144
	D2ASSERT(ptUnit);
	ptPath = ptUnit->ptStaticPath;
	ptPath->bPathFlag = 0;
	ptPath->tRoomTileCoord.dwX = dwTileX;
	ptPath->tRoomTileCoord.dwY = dwTileY;
	ptPath->hRoom = hRoom;
	nX = dwTileX;
	nY = dwTileY;
	DungeonCalcSubtileToScreen(&nX, &nY);
	ptPath->tGameCoord.dwX = nX;
	ptPath->tGameCoord.dwY = nY;
}

void __stdcall UnitClearPathRoom(HUNIT hUnit)
{
	PTPATH ptPath;

#line 2167
	D2ASSERT(hUnit);
	switch (UnitGetType(hUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		hUnit->ptStaticPath->hRoom = NULL;
		return;
	}
	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return;
	PathSetRoom(ptPath, 0);
}

PTGAMEROOM __stdcall UnitGetPathRoom(PTUNIT ptUnit)
{
	PTPATH ptPath;

#line 2192
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		return ptUnit->ptStaticPath->hRoom;
	}
	ptPath = ptUnit->ptPath;
	if (ptPath != NULL) {
		return PathGetRoom(ptPath); }
	return 0;
}

void __stdcall UnitSetTarget(PTUNIT ptUnit, HUNIT hTarget)
{
#line 2214
	D2ASSERT(ptUnit);
#line 2215
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER) ||
		(ptUnit->eType == UNIT_MISSILE));
	PathSetTarget(ptUnit->ptPath, hTarget);
}

DWORD __stdcall UnitGetTargetType(PTUNIT ptUnit)
{
	DWORD dwType;
	DWORD dwId;

#line 2227
	D2ASSERT(ptUnit);
#line 2228
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER) ||
		(ptUnit->eType == UNIT_MISSILE));
	PathGetTargetSnapshot(ptUnit->ptPath, &dwType, &dwId);
	return dwType;
}

DWORD __stdcall UnitGetTargetId(PTUNIT ptUnit)
{
	DWORD dwType;
	DWORD dwId;

#line 2244
	D2ASSERT(ptUnit);
#line 2245
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER) ||
		(ptUnit->eType == UNIT_MISSILE));
	PathGetTargetSnapshot(ptUnit->ptPath, &dwType, &dwId);
	return dwId;
}

void __stdcall UnitSetTargetStrict(PTUNIT ptUnit, HUNIT hTarget)
{
#line 2262
	D2ASSERT(ptUnit);
#line 2264
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER));
	PathSetTarget(ptUnit->ptPath, hTarget);
}

/* STAND-IN: dead function: uncalled in 1.06b's image and in 1.14d at the same place; 88 lines from 2264 to 2352 in both 1.10 and 1.14d, 74 in 1.06b and 1.09d */
void __stdcall UnitUpdateMonsterSpeed(PTUNIT ptUnit)
{
	PTMONSTATS ptMonStats;
	int nSpeed;
	short nRate;

	if (ptUnit == NULL)
		return;
	switch (UnitGetType(ptUnit))
	{
	case UNIT_MONSTER:
		ptMonStats = MonStatsGetRec(UnitGetClass(ptUnit));
		if (ptMonStats == NULL)
		{
			ptUnit->nAnimRate = 0;
			return;
		}
		if (ptUnit->ptStats == NULL)
		{
			ptUnit->nAnimRate = ptMonStats->nWalkAnimSpeed;
			return;
		}
		nSpeed = StatsUnitGetValue(ptUnit, STATS_VELOCITYPERCENT, 0);
		if (UnitGetMode(ptUnit) == MONMODE_RUN)
			nRate = ptMonStats->nRunAnimSpeed;
		else
			nRate = ptMonStats->nWalkAnimSpeed;
		UnitWriteAnimRate(ptUnit, nRate * nSpeed / 100);
		break;
	}
}

PTCHARSTATSTXT __stdcall UnitGetLookupBytes(DWORD dwUnused, DWORD nClass, DWORD *pnWalkVelocity, DWORD *pnRunVelocity)
{
	PTCHARSTATSTXT ptStats;

	ptStats = CharStatsGetRec(nClass);
	*pnWalkVelocity = ptStats->WalkVelocity;
	*pnRunVelocity = ptStats->RunVelocity;
	return ptStats;
}

PTANIMDATAREC __stdcall UnitSetAnimRecord(PTUNIT ptUnit, DWORD eType, DWORD nClass, DWORD nMode)
{
	PTANIMDATAREC ptRec;

#line 2352
	D2ASSERT(ptUnit);
	ptRec = AnimTblsFindSequence(ptUnit, nClass, nMode, eType, ptUnit->ptInventory);
	ptUnit->ptAnimRecord = (BYTE *)ptRec;
	return ptRec;
}

static __inline void UnitMakeRunSpeedList(PTUNIT ptUnit, int nClass)
{
	PTSTATLIST ptStatList;
	PTCHARSTATSTXT ptStats;
	int nWalk;

	ptStatList = UnitNewStatList(ptUnit, 4);
	ptStats = CharStatsGetRec(nClass);
	nWalk = ptStats->WalkVelocity;
	if (nWalk == 0)
		return;
	StatsListSetValueA(ptStatList, STATS_VELOCITYPERCENT, ptStats->RunVelocity * 100 / nWalk - 100, 0);
	StatsUnitLinkList(ptUnit, ptStatList, TRUE);
}

#include "../DRLG/DrlgSeed.h"

static __inline BOOL UnitShowSequenceFrame(PTUNIT ptUnit, DWORD nPos)
{
	DWORD nMode;
	DWORD nFrame;
	DWORD nDirection;
	DWORD dwEvent;
	DWORD nOldMode;

	nOldMode = ptUnit->dwSeqMode;
	TokTblsGetFrameData(ptUnit->hAnimSequence, ptUnit->nSeqPos, nPos, &nMode, &nFrame, &nDirection, &dwEvent);
	ptUnit->dwSeqMode = nMode;
	ptUnit->nAnimPos = nFrame << 8;
	ptUnit->bAnimEvent = (BYTE)dwEvent;
	if (nMode != nOldMode)
		return TRUE;
	return FALSE;
}

static __inline void UnitStartAnimSequence(PTUNIT ptUnit)
{
	if (ptUnit == NULL)
		return;
	ptUnit->hAnimSequence = OverlayTblsGetAnimSequence(ptUnit);
	if (ptUnit->hAnimSequence == NULL)
		return;
	ptUnit->nSeqLength = SequenceGetLengthFixed(ptUnit);
	ptUnit->nSeqPos = 0;
	ptUnit->nSeqRate = 256;
	ptUnit->nAnimLength = SequenceGetFrameCount(ptUnit) << 8;
	UnitShowSequenceFrame(ptUnit, 0);
	UnitChangeFlags0(ptUnit, 16384, TRUE);
}

BOOL __stdcall UnitInitModeAnim(PTUNIT ptUnit)
{
	DWORD eTOU;
	int nClass;
	int nNewMode;
	PTOBJECTCLASSINFO ptObjInfo;
	short nDelta;
	PTMISSILESTXT ptMissile;
	DWORD dwRand;
	int nObjMode;

#line 2379
	D2ASSERT(ptUnit);
	ptUnit->bAnimEvent = 0;
	ptUnit->nAnimPos = UnitGetWClassModeValue(ptUnit) << 8;
	eTOU = UnitGetType(ptUnit);
	nNewMode = UnitGetMode(ptUnit);
	nClass = UnitGetClass(ptUnit);
#line 2386
	SkillsClearFlagIfMatched(ptUnit, &eTOU, &nClass, &nNewMode, D2_THIS_FILE, __LINE__);
	switch (eTOU)
	{
	case UNIT_PLAYER:
		if (nNewMode == 3 || nNewMode == 19)
			UnitMakeRunSpeedList(ptUnit, nClass);
		if (nNewMode == 18)
		{
			UnitStartAnimSequence(ptUnit);
#line 2401
			UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
			return TRUE;
		}
		ptUnit->hAnimSequence = NULL;
#line 2404
		UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
		ptUnit->nAnimLength = ((PTANIMDATAREC)ptUnit->ptAnimRecord)->dwFrames << 8;
		return TRUE;
	case UNIT_MONSTER:
		if (ptUnit->eType == UNIT_PLAYER && StatsUnitTestMatchState(ptUnit))
		{
			switch (nNewMode)
			{
			case 13:
			case 15:
				UnitMakeRunSpeedList(ptUnit, ptUnit->dwClassId);
				break;
			}
		}
		if (nNewMode == 14)
		{
			UnitStartAnimSequence(ptUnit);
#line 2424
			UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
			return TRUE;
		}
#line 2426
		UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
		ptUnit->hAnimSequence = NULL;
		ptUnit->nAnimLength = ((PTANIMDATAREC)ptUnit->ptAnimRecord)->dwFrames << 8;
		return TRUE;
	case UNIT_OBJECT:
#line 2436
		D2ASSERT(nNewMode < NUM_OBJECTMODES);
		nObjMode = nNewMode;
		ptObjInfo = (PTOBJECTCLASSINFO)ObjTblsGetObject(ptUnit->dwClassId);
		ptUnit->nAnimLength = (&ptObjInfo->FrameCnt0)[nObjMode];
		nDelta = ptObjInfo->FrameDelta[nObjMode];
		ptUnit->nAnimPos = ptObjInfo->Start[nObjMode] << 8;
		if (ptObjInfo->Sync)
		{
			ptUnit->nAnimRate = nDelta;
			return TRUE;
		}
		dwRand = SeedRand(&ptUnit->tSeed, nDelta >> 3);
		UnitWriteAnimRate(ptUnit, dwRand - (nDelta >> 4) + nDelta);
		return TRUE;
	case UNIT_ITEM:
		switch (nNewMode)
		{
		case 3:
			ptUnit->nAnimRate = 0;
			ptUnit->nAnimLength = 4352;
			ptUnit->nAnimPos = 4096;
			return TRUE;
		case 5:
			ptUnit->nAnimRate = 256;
			ptUnit->nAnimLength = 4352;
			return TRUE;
		}
		break;
	case UNIT_MISSILE:
		ptMissile = MissilesGetRec(ptUnit->dwClassId);
		if (ptMissile == NULL)
			return FALSE;
		ptUnit->nAnimRate = UnitCalcPercent(256, ptMissile->animrate, 1024);
		ptUnit->nAnimLength = ptMissile->AnimLen << 8;
		break;
	}
	return TRUE;
}

BOOL __stdcall UnitSetMode(PTUNIT ptUnit, DWORD dwNewMode)
{
	if (ptUnit == NULL || UnitGetType(ptUnit) == UNIT_ROOMTILE)
		return FALSE;
	if (UnitGetMode(ptUnit) != dwNewMode)
	{
		UnitRoomAddToChangedList(ptUnit);
		ptUnit->dwFlags0 |= 1;
		ptUnit->dwMode = dwNewMode;
		StatsUnitFreeStateLists(ptUnit);
		UnitInitModeAnim(ptUnit);
		return TRUE;
	}
	if (UnitGetType(ptUnit) != UNIT_MONSTER || UnitGetMode(ptUnit) != MONMODE_NEUTRAL)
	{
		UnitRoomAddToChangedList(ptUnit);
		ptUnit->dwFlags0 |= 1;
	}
	return FALSE;
}

DWORD __stdcall UnitGetRoomChanged(PTUNIT ptUnit)
{
#line 2534
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
		return ptUnit->ptStaticPath->bRoomChanged;
	}
	return PathTestLeftRoom(ptUnit->ptPath);
}

void __stdcall UnitSetRoomChanged(PTUNIT ptUnit, DWORD dwValue)
{
#line 2552
	D2ASSERT(ptUnit);
	switch (UnitGetType(ptUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		ptUnit->ptStaticPath->bRoomChanged = dwValue != 0;
		return;
	}
	PathSetLeftRoom(ptUnit->ptPath, dwValue);
}

void __stdcall UnitSetChanged(HUNIT hUnit, DWORD fEnable)
{
	if (fEnable)
		UnitRoomAddToChangedList(hUnit);
	if (hUnit != NULL)
	{
		if (fEnable)
			hUnit->dwFlags |= 1;
		else
			hUnit->dwFlags &= ~1;
	}
	if (fEnable && UnitGetType(hUnit) == UNIT_PLAYER)
		hUnit->dwFlags |= 2;
}

static struct { DWORD dwClass; int nRecord; } sgtPlayerInvRecordTable[7] =
{
	{ 0, 0 },
	{ 1, 1 },
	{ 2, 2 },
	{ 3, 3 },
	{ 4, 4 },
	{ 5, 14 },
	{ 6, 15 },
};

static int sgnPlayerInvRecordCount = 7;

int __fastcall UnitGetPlayerInvRecordCount(void) /* FIT: uncalled, linked out; chosen for the fold order, no witness in 1.10; text and name ours */
{
	return sgnPlayerInvRecordCount;
}

int __stdcall UnitGetInvRecordIndex(HUNIT hUnit, BYTE bPage, BOOL fBigCube)
{
	DWORD i;
	DWORD nCount;
	DWORD dwClass;
	int nRecord;

#line 2601
	D2ASSERT(hUnit);
	nRecord = -1;
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		switch (bPage)
		{
		case 1:
			return 6;
		case 2:
			return 7;
		case 4:
			return fBigCube ? 12 : 8;
		case 3:
			return 9;
		}
		nCount = sgnPlayerInvRecordCount;
		dwClass = UnitGetClass(hUnit);
		for (i = 0; i < nCount; i++)
		{
			if (dwClass == sgtPlayerInvRecordTable[i].dwClass)
			{
				nRecord = sgtPlayerInvRecordTable[i].nRecord;
				break;
			}
		}
		break;
	case UNIT_MONSTER:
		return 5;
	case UNIT_OBJECT:
		switch (UnitGetClass(hUnit))
		{
		case 338:
			return 10;
		case 339:
			return 11;
		}
		return -1;
	}
	return nRecord;
}

DWORD __stdcall UnitTakeLight(PTUNIT ptUnit)
{
	DWORD dwOld;

#line 2663
	D2ASSERT(ptUnit);
	dwOld = ptUnit->field_84;
	ptUnit->field_84 = 0;
	return dwOld;
}

DWORD __stdcall UnitGetAnimMode(PTUNIT ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	if ((UnitGetType(ptUnit) == UNIT_PLAYER || UnitGetType(ptUnit) == UNIT_MONSTER) && ptUnit->hAnimSequence != NULL)
		return ptUnit->dwSeqMode;
	return UnitGetMode(ptUnit);
}

void __stdcall UnitSetAnimMode(PTUNIT ptUnit, DWORD dwValue)
{
#line 2700
	D2ASSERT(ptUnit);
	if ((UnitGetType(ptUnit) == UNIT_PLAYER || UnitGetType(ptUnit) == UNIT_MONSTER) && ptUnit->hAnimSequence != NULL)
	{
		ptUnit->dwSeqMode = dwValue;
		return;
	}
	ptUnit->dwMode = dwValue;
}

void __stdcall UnitInitAnimState(PTUNIT ptUnit)
{
	UnitStartAnimSequence(ptUnit);
}

void __stdcall UnitSetAnimSequencePos(PTUNIT ptUnit, DWORD dwFrame)
{
#line 2760
	D2ASSERT(ptUnit);
	ptUnit->nSeqPos = (ptUnit->nSeqPos & 255) + (dwFrame << 8);
}

static __inline void UnitWriteAnimEvent(PTUNIT ptUnit, int nFrame)
{
	PTANIMDATAREC ptAnim;

	ptAnim = (PTANIMDATAREC)ptUnit->ptAnimRecord;
	if (ptAnim != NULL && nFrame < MAX_FRAMES)
	{
		if (ptAnim->abFrameEvents[nFrame] == 1)
			ptUnit->bAnimEvent = 1;
		if (ptAnim->abFrameEvents[nFrame] == 2)
			ptUnit->bAnimEvent = 2;
		if (ptAnim->abFrameEvents[nFrame] == 3)
			ptUnit->bAnimEvent = 3;
		if (ptAnim->abFrameEvents[nFrame] == 4)
			ptUnit->bAnimEvent = 4;
	}
}

void __stdcall UnitStepAnimState(PTUNIT ptUnit)
{
	DWORD nOldPos;
	int nFrame;
	int i;

	ptUnit->bAnimEvent = 0;
	if (ptUnit->hAnimSequence != NULL)
	{
		ptUnit->dwFlags0 &= ~16384;
		nOldPos = ptUnit->nSeqPos;
		ptUnit->nSeqPos += ptUnit->nSeqRate;
		if ((int)ptUnit->nSeqPos >= (int)ptUnit->nSeqLength)
			ptUnit->nSeqPos -= ptUnit->nSeqLength;
		ptUnit->nAnimLength -= ptUnit->nSeqRate;
		if (UnitShowSequenceFrame(ptUnit, nOldPos))
			ptUnit->dwFlags0 |= 16384;
		return;
	}
	nFrame = ptUnit->nAnimPos >> 8;
	if (ptUnit->nAnimRate >= 256)
		nFrame++;
	ptUnit->nAnimPos += ptUnit->nAnimRate;
	while (ptUnit->nAnimPos >= ptUnit->nAnimLength)
	{
		for (i = nFrame; i < ptUnit->nAnimLength >> 8; i++)
			UnitWriteAnimEvent(ptUnit, i);
		ptUnit->nAnimPos -= ptUnit->nAnimLength;
		nFrame = 0;
		ptUnit->nAnimPos += UnitGetWClassModeValue(ptUnit) << 8;
	}
	for (i = nFrame; i <= ptUnit->nAnimPos >> 8; i++)
		UnitWriteAnimEvent(ptUnit, i);
}

void __stdcall UnitStepAnimPos(PTUNIT ptUnit)
{
	ptUnit->nAnimPos += ptUnit->nAnimRate;
	if (ptUnit->nAnimPos >= ptUnit->nAnimLength)
		ptUnit->nAnimPos -= ptUnit->nAnimLength;
}

void __stdcall UnitStepAnimPosTo(PTUNIT ptUnit, DWORD dwLoopFrame, DWORD dwFrameCount)
{
	DWORD dwNew;

	dwFrameCount <<= 8;
	ptUnit->nAnimPos += ptUnit->nAnimRate;
	dwNew = ptUnit->nAnimPos;
	if ((int)dwNew < (int)dwFrameCount)
		return;
	ptUnit->nAnimPos = dwNew + (dwLoopFrame << 8) - dwFrameCount;
}

struct UNITMODEANIMREC
{
	DWORD	field_00;
	DWORD	field_04;
	DWORD	field_08;
	DWORD	field_0c;
	DWORD	field_10;
};
typedef struct UNITMODEANIMREC UNITMODEANIMREC;

struct UNITMODEANIMTABLES
{
	UNITMODEANIMREC	atPlayer[20];
	UNITMODEANIMREC	atMonster[16];
	UNITMODEANIMREC	atNewMonster[16];
};
typedef struct UNITMODEANIMTABLES UNITMODEANIMTABLES;

static const UNITMODEANIMTABLES sgtModeAnimTables =
{
	{
		{ 0, 0, 0, 0, 1 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 1, 0, 0, 0 },
		{ 0, 1, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 1, 0, 0, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 0, 0, 0, 0, 1 },
		{ 1, 0, 1, 0, 0 },
		{ 0, 0, 0, 0, 0 },
	},
	{
		{ 0, 0, 0, 0, 1 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 1, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 1, 1, 1, 0, 0 },
		{ 1, 1, 1, 0, 0 },
		{ 1, 1, 1, 0, 0 },
		{ 1, 1, 1, 0, 0 },
		{ 0, 0, 0, 0, 1 },
		{ 0, 0, 0, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 0, 1, 0, 0, 0 },
	},
	{
		{ 0, 0, 0, 0, 1 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 1, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 0, 0, 0, 0, 1 },
		{ 0, 0, 0, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 0, 1, 0, 0, 0 },
	},
};

#define sgtPlayerModeAnim	(sgtModeAnimTables.atPlayer)

static const UNITSPEEDSTAT sgatSpeedStats[5] =
{
	{ 1, 120, 93 },
	{ 1, 120, 99 },
	{ 1, 120, 105 },
	{ 1, 120, 102 },
	{ 1, 150, 96 },
};

static __inline const UNITMODEANIMREC * UnitGetMonsterModeAnim(int nClass, DWORD nMode)
{
	return nClass < 410 ? &sgtModeAnimTables.atMonster[nMode] : &sgtModeAnimTables.atNewMonster[nMode];
}

static DWORD __fastcall UnitGetModeFixedRate(PTUNIT ptUnit, DWORD eTOU, int nClass, DWORD nMode)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		return sgtPlayerModeAnim[nMode].field_10;
	case UNIT_MONSTER:
		return UnitGetMonsterModeAnim(nClass, nMode)->field_10;
	}
	return 0;
}

static __inline int UnitGetSpeedStat(PTUNIT ptUnit, int nIndex)
{
	int nValue;

	nValue = StatsGetTotalValue(ptUnit, sgatSpeedStats[nIndex].nStat, 0);
	switch (sgatSpeedStats[nIndex].eKind)
	{
	case 1:
		if (nValue != 0)
			nValue = nValue * sgatSpeedStats[nIndex].nLimit / (nValue + sgatSpeedStats[nIndex].nLimit);
		break;
	}
	return nValue;
}

static __inline int UnitGetModeSpeedBase(DWORD eTOU, int nClass, int nMode)
{
	PTMONSTATS ptMonStats;

	switch (eTOU)
	{
	case UNIT_PLAYER:
		if (nMode == PLRMODE_RUN)
			return 101;
		return 213;
	case UNIT_MONSTER:
		if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
			ptMonStats = NULL;
		else
			ptMonStats = sgptDataTables->ptMonsterStats + nClass;
		if (nMode != MONMODE_RUN)
			return ptMonStats->nWalkAnimSpeed;
		return ptMonStats->nRunAnimSpeed;
	}
	return 0;
}

static __inline int UnitGetClassVelocity(DWORD eTOU, int nClass)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		return CharStatsGetRec(nClass)->WalkVelocity << 8;
	case UNIT_MONSTER:
		return MonStatsGetRec(nClass)->nVelocity << 8;
	}
	return 0;
}

static __inline DWORD UnitTestBit(const BYTE *pbFlags, int nFlag)
{
	return pbFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

static __inline DWORD UnitTestMonFlag(PTMONSTATS ptRec, int nFlag)
{
	if (ptRec == NULL)
		return 0;
	return UnitTestBit(ptRec->abFlags, nFlag);
}

static __inline BOOL UnitTestModeMoving(PTUNIT ptUnit, DWORD eTOU, int nClass, int nMode)
{
	const UNITMODEANIMREC *ptRec;
	PTMONSTATS ptMonStats;
	PTSKILL ptSkill;
	DWORD dwFlags;

	switch (eTOU)
	{
	case UNIT_PLAYER:
		ptRec = &sgtPlayerModeAnim[nMode];
		break;
	case UNIT_MONSTER:
		ptMonStats = MonStatsGetRec(nClass);
		if (UnitTestMonFlag(ptMonStats, MONSTATS_FLAG_npc))
		{
			switch (nMode)
			{
			case MONMODE_WALK:
			case MONMODE_RUN:
				return TRUE;
			}
			return FALSE;
		}
		ptRec = UnitGetMonsterModeAnim(nClass, nMode);
		break;
	default:
#line 3020
		D2ASSERT((eTOU == UNIT_PLAYER) || (eTOU == UNIT_MONSTER));
		return FALSE;
	}
	if (ptRec->field_04)
		return TRUE;
	if (ptRec->field_00)
	{
		ptSkill = UnitGetSkillThirdCached(ptUnit);
		if (ptSkill != NULL)
		{
			dwFlags = SkillsGetNodeFlags(ptSkill);
			if ((dwFlags & 1) && !(dwFlags & 4096))
				return TRUE;
		}
	}
	return FALSE;
}

static __inline DWORD UnitTestModeAttacking(PTUNIT ptUnit, DWORD eTOU, int nClass, int nMode)
{
	const UNITMODEANIMREC *ptRec;
	PTSKILL ptSkill;

	switch (eTOU)
	{
	case UNIT_PLAYER:
		ptRec = &sgtPlayerModeAnim[nMode];
		break;
	case UNIT_MONSTER:
		ptRec = UnitGetMonsterModeAnim(nClass, nMode);
		break;
	default:
#line 3049
		D2ASSERT((eTOU == UNIT_PLAYER) || (eTOU == UNIT_MONSTER));
		return FALSE;
	}
	if (ptRec->field_0c)
		return TRUE;
	if (!ptRec->field_08)
		return FALSE;
	ptSkill = SkillsHeadGetThirdCached(ptUnit->field_c8);
	if (ptSkill == NULL)
		return FALSE;
#line 3060
	return SkillsTestFlag(SkillsGetRec(SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__)), SKILLSTXT_FLAG_UseAttackRate);
}

static __inline BOOL UnitTestModeCasting(PTUNIT ptUnit, DWORD eTOU, int nMode)
{
	PTSKILL ptSkill;
	PTSKILLSTXT ptSkillRec;

	switch (eTOU)
	{
	case UNIT_PLAYER:
		if (nMode == PLRMODE_CAST)
			return TRUE;
		if (nMode == PLRMODE_SEQUENCE)
		{
			ptSkill = SkillsHeadGetThirdCached(ptUnit->field_c8);
			if (ptSkill != NULL)
			{
#line 3138
				ptSkillRec = SkillsGetRec(SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__));
				if (ptSkillRec != NULL && ptSkillRec->seqtrans == 10)
					return TRUE;
			}
		}
		break;
	case UNIT_MONSTER:
		if (nMode == MONMODE_CAST)
			return TRUE;
		break;
	}
	return FALSE;
}

static __inline BOOL UnitHoldsTwo(HUNIT hUnit)
{
	DWORD eType;
	int nClass;

	eType = UnitGetType(hUnit);
	nClass = UnitGetClass(hUnit);
	switch (eType)
	{
	default:
		return FALSE;
	case UNIT_MONSTER:
		if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats)
		{
			if (nClass >= 417 && nClass <= 418)
				return TRUE;
		}
		return FALSE;
	case UNIT_PLAYER:
		switch (nClass)
		{
		case 4:
		case 6:
			return TRUE;
		}
		return FALSE;
	}
}

static __inline BOOL UnitTestModeBlocking(DWORD eTOU, DWORD nMode)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		if (nMode == PLRMODE_BLOCK)
			return TRUE;
		break;
	case UNIT_MONSTER:
		if (nMode == MONMODE_BLOCK)
			return TRUE;
		break;
	}
	return FALSE;
}

static __inline BOOL UnitTestModeHit(DWORD eTOU, DWORD nMode)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		if (nMode == PLRMODE_GET_HIT)
			return TRUE;
		break;
	case UNIT_MONSTER:
		if (nMode == MONMODE_GET_HIT)
			return TRUE;
		break;
	}
	return FALSE;
}

static __inline BOOL UnitTestModeKnocked(DWORD eTOU, DWORD nMode)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		if (nMode == PLRMODE_KNOCK_BACK)
			return TRUE;
		break;
	case UNIT_MONSTER:
		if (nMode == MONMODE_KNOCKBACK)
			return TRUE;
		break;
	}
	return FALSE;
}

static __inline PTPATH UnitReadPath(PTUNIT ptUnit)
{
	return ptUnit->ptPath;
}

static __inline PTINVENTORY UnitReadInventory(PTUNIT ptUnit)
{
	return ptUnit->ptInventory;
}

void __stdcall UnitUpdateAnimRate(PTUNIT ptUnit, const char *pszFile, int nLine)
{
	DWORD eTOU;
	int nClass;
	int nMode;
	PTANIMDATAREC ptAnim;
	int nRate;
	int nVelocity;
	PTINVENTORY ptInventory;
	HUNIT hRight;
	HUNIT hLeft;
	int nRightRate;
	DWORD dwSpeed;

	if (ptUnit == NULL)
	{
		ErrorManagerLog("UnitUpdateAnimRateAndVel(): NULL unit  FILE:%s  LINE:%d", pszFile, nLine);
		return;
	}
	eTOU = UnitGetType(ptUnit);
	if ((int)eTOU >= UNIT_ROOMTILE)
	{
		ErrorManagerLog("UnitUpdateAnimRateAndVel(): invalid unit (TYPE:%d)  FILE:%s  LINE:%d", eTOU, pszFile, nLine);
		return;
	}
	if (eTOU == UNIT_ITEM)
		return;
	nClass = UnitGetClass(ptUnit);
	nMode = UnitGetMode(ptUnit);
#line 3247
	SkillsClearFlagIfMatched(ptUnit, &eTOU, &nClass, &nMode, D2_THIS_FILE, __LINE__);
	ptAnim = UnitSetAnimRecord(ptUnit, eTOU, nClass, nMode);

	if (UnitTestModeCasting(ptUnit, eTOU, nMode))
	{
		nRate = D2CommonMin(175, UnitGetSpeedStat(ptUnit, 2) + 100);
		UnitWriteAnimRate(ptUnit, nRate * ptAnim->dwSpeed / 100);
		ptUnit->nSeqRate = ptUnit->nAnimRate;
		return;
	}
	if (UnitTestModeBlocking(eTOU, nMode))
	{
		int nBlockRate;

		nRate = UnitGetSpeedStat(ptUnit, 3);
		nBlockRate = 50;
		if (StatsGetState(ptUnit, STATE_HOLYSHIELD))
			nBlockRate = 100;
		nRate += nBlockRate;
		UnitWriteAnimRate(ptUnit, D2CommonMax(1, nRate * ptAnim->dwSpeed / 100));
		return;
	}
	if (UnitTestModeHit(eTOU, nMode))
	{
		nRate = UnitGetSpeedStat(ptUnit, 1) + 50;
		UnitWriteAnimRate(ptUnit, nRate * ptAnim->dwSpeed / 100);
		return;
	}
	if (UnitTestModeKnocked(eTOU, nMode))
	{
		UnitWriteAnimRate(ptUnit, UnitGetModeSpeedBase(eTOU, nClass, nMode));
#line 3295
		PathSetVelocity(UnitReadPath(ptUnit), 4096, D2_THIS_FILE, __LINE__);
		return;
	}
	if (UnitTestModeMoving(ptUnit, eTOU, nClass, nMode))
	{
		if (UnitReadPath(ptUnit) == NULL)
		{
			ErrorManagerLog("UnitUpdateAnimRateAndVel(): NULL path (TYPE:%d  CLASS:%d)  FILE:%s  LINE:%d", eTOU, nClass, pszFile, nLine);
			return;
		}
		nVelocity = UnitGetSpeedStat(ptUnit, 4);
		nVelocity += StatsUnitGetValue(ptUnit, STATS_VELOCITYPERCENT, 0);
		nVelocity = D2CommonMax(25, nVelocity);
		nRate = UnitGetModeSpeedBase(eTOU, nClass, nMode) * nVelocity / 100;
		if (nRate < 0 || nRate > 32767)
			ErrorManagerLog("UnitUpdateAnimRateAndVel(): bad velocity:%d  (TYPE:%d  CLASS:%d)  FILE:%s  LINE:%d", nRate, eTOU, nClass, pszFile, nLine);
		UnitWriteAnimRate(ptUnit, nRate);
#line 3324
		PathSetVelocity(UnitReadPath(ptUnit), UnitGetClassVelocity(eTOU, nClass) * nVelocity / 100, D2_THIS_FILE, __LINE__);
		return;
	}
	if (UnitTestModeAttacking(ptUnit, eTOU, nClass, nMode))
	{
		UnitApplyPrimaryWeaponSwap(ptUnit, TRUE);
		nRate = UnitGetSpeedStat(ptUnit, 0);
		nRate += StatsUnitGetValue(ptUnit, STATS_ATTACKRATE, 0);
		if (UnitHoldsTwo(ptUnit))
		{
			ptInventory = UnitReadInventory(ptUnit);
			hRight = INVENTORYGetLocSlot(ptInventory, 4);
			if (!ITEMSTestEffectsActive(hRight))
				hRight = NULL;
			hLeft = INVENTORYGetLocSlot(ptInventory, 5);
			if (!ITEMSTestEffectsActive(hLeft))
				hLeft = NULL;
			if (ITEMSIsA(hRight, ITEMTYPE_WEAPON) && ITEMSIsA(hLeft, ITEMTYPE_WEAPON))
			{
				nRightRate = StatsUnitGetValue(hRight, STATS_ATTACKRATE, 0);
				nRate += (nRightRate + StatsUnitGetValue(hLeft, STATS_ATTACKRATE, 0)) / 2 - nRightRate;
			}
		}
		if (UnitGetType(ptUnit) == UNIT_PLAYER && UnitGetMode(ptUnit) == PLRMODE_SEQUENCE)
			nRate -= 30;
		nRate = D2CommonMax(15, nRate);
		nRate = D2CommonMin(175, nRate);
		dwSpeed = 0;
		if (StatsUnitTestStateFlag(ptUnit, 38))
			dwSpeed = SkillsAdjustAttackRateToForm(ptUnit);
		if (dwSpeed == 0)
			dwSpeed = ptAnim->dwSpeed;
		UnitWriteAnimRate(ptUnit, dwSpeed * nRate / 100);
		ptUnit->nSeqRate = ptUnit->nAnimRate;
		return;
	}
	if (UnitGetModeFixedRate(ptUnit, eTOU, nClass, nMode))
	{
		UnitWriteAnimRate(ptUnit, ptAnim->dwSpeed);
		return;
	}
	nRate = StatsUnitGetValue(ptUnit, STATS_OTHER_ANIMRATE, 0);
	nRate = D2CommonMax(15, nRate);
	nRate = D2CommonMin(175, nRate);
	UnitWriteAnimRate(ptUnit, ptAnim->dwSpeed * nRate / 100);
}

void __stdcall UnitSetMissileAnimRate(HUNIT hUnit, int nRate)
{
	UnitWriteAnimRate(hUnit, nRate);
}

BOOL __stdcall UnitTestAnimComplete(PTUNIT ptUnit)
{
#line 3443
	D2ASSERT(ptUnit);
	if (ptUnit->hAnimSequence != NULL)
		return ptUnit->nAnimLength <= 0;
	return (int)(ptUnit->nAnimRate + ptUnit->nAnimPos) >= ptUnit->nAnimLength;
}

void __stdcall UnitGetAnimFrameAndCount(PTUNIT ptUnit, DWORD *pdwFrame, DWORD *pdwCount)
{
#line 3457
	D2ASSERT(ptUnit);
	if (UnitGetType(ptUnit) == UNIT_OBJECT) {
		*pdwFrame = ptUnit->nAnimPos >> 8;
		*pdwCount = (&ptUnit->uTypeData.ptObjectData->ptClassInfo->FrameCnt0)[ptUnit->dwMode];
	} else {
		*pdwFrame = ptUnit->nAnimPos >> 8;
		*pdwCount = ptUnit->nAnimLength >> 8;
	}
}

void __stdcall UnitGetAnimPosAndLength(HUNIT hUnit, DWORD *pdwPos, DWORD *pdwLength)
{
	if (hUnit == NULL)
	{
		*pdwPos = 0;
		*pdwLength = 0;
		return;
	}
	if (UnitGetType(hUnit) == UNIT_OBJECT)
	{
		*pdwPos = hUnit->nAnimPos;
		*pdwLength = (&hUnit->uTypeData.ptObjectData->ptClassInfo->FrameCnt0)[hUnit->dwMode];
	}
	else
	{
		*pdwPos = hUnit->nAnimPos;
		*pdwLength = hUnit->nAnimLength;
	}
}

void __stdcall UnitSetAnimEventFlagByte(PTUNIT ptUnit, int nFrame)
{
	if (ptUnit != NULL)
		UnitWriteAnimEvent(ptUnit, nFrame);
}

DWORD __stdcall UnitGetAnimFrameByte(PTUNIT ptUnit, int nFrame)
{
	PTMONSEQTXT hAnimSequence;
	DWORD dwOut1;
	DWORD dwOut2;
	DWORD dwOut3;
	DWORD dwOut4;
	BOOL fAttack;

#line 3518
	D2ASSERT(ptUnit);
	if (nFrame >= MAX_FRAMES)
		return 0;
	fAttack = FALSE;
	switch (UnitGetType(ptUnit))
	{
	case UNIT_PLAYER:
		if (UnitGetMode(ptUnit) == PLRMODE_SEQUENCE)
			fAttack = TRUE;
	case UNIT_MONSTER:
		if (UnitGetMode(ptUnit) == MONMODE_SEQUENCE)
			fAttack = TRUE;
	}
	if (fAttack)
	{
		hAnimSequence = OverlayTblsGetAnimSequence(ptUnit);
		TokTblsGetFrameData(hAnimSequence, nFrame << 8, nFrame << 8, &dwOut1, &dwOut2, &dwOut3, &dwOut4);
		return dwOut4;
	}
	return ptUnit->ptAnimRecord[16 + nFrame];
}

DWORD __stdcall UnitTestObjectHasCollision(HUNIT hUnit)
{
	if (hUnit->eType == UNIT_OBJECT) {
		return (&hUnit->uTypeData.ptObjectData->ptClassInfo->HasCollision0)[hUnit->dwMode]; }
	return 1;
}

PTSKILL __stdcall UnitFindSkillByType(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLSTXT ptTable;
	PTSKILL ptSkill;

	ptTable = SkillsGetRec(nSkillId);
#line 3565
	D2ASSERT(ptTable);
	for (ptSkill = UnitGetFirstSkill(hUnit); ptSkill != NULL; ptSkill = ptSkill->ptNext)
	{
		if (ptSkill->ptType == ptTable)
			return ptSkill;
	}
	return NULL;
}

int __stdcall UnitIsDoor(PTUNIT ptUnit)
{
#line 3586
	D2ASSERT(ptUnit);
	if (UnitGetType(ptUnit) == UNIT_OBJECT) {
		return ptUnit->uTypeData.ptObjectData->ptClassInfo->IsDoor; }
	return 0;
}

BOOL __fastcall UnitDoorOpensAlongY(HUNIT ptUnit)
{
#line 3600
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	return ptUnit->uTypeData.ptObjectData->ptClassInfo->Orientation == 1;
}

DWORD __stdcall UnitTestObjectSubclassBitZero(HUNIT hUnit)
{
	if (hUnit->eType == UNIT_OBJECT) {
		if (hUnit->uTypeData.ptObjectData->ptClassInfo->SubClass & 1)
			return 1; }
	return 0;
}

PTOBJECTCLASSINFO __stdcall UnitGetObjectClassInfoPtr(PTUNIT ptUnit)
{
#line 3630
	D2ASSERT(ptUnit);
	if (UnitGetType(ptUnit) == UNIT_OBJECT)
		return ptUnit->uTypeData.ptObjectData->ptClassInfo;
#line 3637
	D2FATAL(NULL);

	return ptUnit->uTypeData.ptObjectData->ptClassInfo;
}

DWORD __stdcall UnitGetObjectShrine(PTUNIT ptUnit)
{
#line 3648
	D2ASSERT(ptUnit);
	if (UnitGetType(ptUnit) == UNIT_OBJECT)
		return ptUnit->uTypeData.ptObjectData->dwShrineData;
#line 3655
	D2FATAL(NULL);

	return ptUnit->uTypeData.ptObjectData->dwShrineData;
}

void __stdcall UnitSetObjectShrine(PTUNIT ptUnit, DWORD dwValue)
{
#line 3666
	D2ASSERT(ptUnit);
	if (UnitGetType(ptUnit) == UNIT_OBJECT)
	{
		ptUnit->uTypeData.ptObjectData->dwShrineData = dwValue;
		return;
	}
#line 3673
	D2FATAL(NULL);
}

void __stdcall UnitPathSetExtra(HUNIT hUnit, DWORD dwX, DWORD dwY)
{
	if (hUnit->ptPath != NULL)
		PathTurnToSquare(hUnit->ptPath, dwX, dwY, 0);
}

BYTE __stdcall UnitSyncPosition(HUNIT hUnit)
{
	PTPATH ptPath;
	DWORD dwX1;
	DWORD dwY1;
	DWORD dwCachedX;
	DWORD dwCachedY;
	DWORD dwX2;
	DWORD dwY2;

#line 3701
	D2ASSERT(hUnit);

	switch (UnitGetType(hUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		dwX1 = hUnit->ptStaticPath->tRoomTileCoord.dwX;
		break;
	default:
		ptPath = hUnit->ptPath;
		dwX1 = (ptPath != NULL) ? PathGetGameX(ptPath) : 0;
		break;
	}
	if (PathGetTargetX(hUnit->ptPath) == dwX1)
	{
		switch (UnitGetType(hUnit))
		{
		case UNIT_OBJECT:
		case UNIT_ITEM:
		case UNIT_ROOMTILE:
			dwY1 = hUnit->ptStaticPath->tRoomTileCoord.dwY;
			break;
		default:
			ptPath = hUnit->ptPath;
			dwY1 = (ptPath != NULL) ? PathGetGameY(ptPath) : 0;
			break;
		}
		if (PathGetTargetY(hUnit->ptPath) == dwY1)
			return PathGetTargetFacing(hUnit->ptPath);
	}

	dwCachedY = PathGetTargetY(hUnit->ptPath);
	dwCachedX = PathGetTargetX(hUnit->ptPath);

	switch (UnitGetType(hUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		dwX2 = hUnit->ptStaticPath->tRoomTileCoord.dwX;
		break;
	default:
		ptPath = hUnit->ptPath;
		dwX2 = (ptPath != NULL) ? PathGetGameX(ptPath) : 0;
		break;
	}

	switch (UnitGetType(hUnit))
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		dwY2 = hUnit->ptStaticPath->tRoomTileCoord.dwY;
		break;
	default:
		ptPath = hUnit->ptPath;
		dwY2 = (ptPath != NULL) ? PathGetGameY(ptPath) : 0;
		break;
	}

	return StepGetSquareDirection(dwX2, dwY2, dwCachedX, dwCachedY);
}

static void __fastcall UnitKeepLinkedUnit(PTUNIT ptUnit, DWORD eType, DWORD dwId)
{
	PTSTATLIST ptStatList;

	if (ptUnit == NULL)
		return;
	ptUnit->dwLinkedUnitType = eType;
	ptUnit->dwLinkedUnitId = dwId;
	if (ptUnit->ptStats != NULL)
	{
		StatsUnitSetActiveStateBit(ptUnit, 98, 1);
		ptStatList = StatsFindListByState(ptUnit, 98);
		if (ptStatList == NULL)
		{
			ptStatList = StatsAllocList(UnitReadPool(ptUnit), 0, 0, UnitGetType(ptUnit), UnitGetId(ptUnit));
			if (ptStatList == NULL)
				return;
			StatsSetListState(ptStatList, 98);
			StatsUnitLinkList(ptUnit, ptStatList, TRUE);
		}
		StatsListSetValueB(ptStatList, STATS_SOURCE_UNIT_TYPE, eType, 0);
		StatsListSetValueB(ptStatList, STATS_SOURCE_UNIT_ID, dwId, 0);
	}
	ptUnit->dwFlags |= 1024;
}

void __stdcall UnitSetLinkedUnitIds(PTUNIT ptUnit, DWORD eType, DWORD dwId)
{
	UnitKeepLinkedUnit(ptUnit, eType, dwId);
}

void __stdcall UnitSetLinkedUnit(PTUNIT ptUnit, PTUNIT ptOwner)
{
	PTSTATLIST ptStatList;

	if (ptOwner != NULL)
	{
		UnitKeepLinkedUnit(ptUnit, UnitGetType(ptOwner), UnitGetId(ptOwner));
		return;
	}
	if (ptUnit == NULL)
		return;
	ptUnit->dwLinkedUnitType = 0;
	ptUnit->dwLinkedUnitId = 0;
	if (ptUnit->ptStats != NULL)
	{
		StatsUnitSetActiveStateBit(ptUnit, 98, 0);
		ptStatList = StatsFindListByState(ptUnit, 98);
		if (ptStatList != NULL)
		{
			StatsUnitUnlinkList(ptUnit, ptStatList);
			StatsListFree(ptStatList);
		}
	}
	ptUnit->dwFlags &= ~1024;
}

void __stdcall UnitSetSecondLinkedUnit(PTUNIT ptUnit, PTUNIT ptOwner)
{
#line 3801
	D2ASSERT(ptUnit);
	if (ptOwner != NULL)
	{
		ptUnit->dwLastAttackerType = ptOwner->eType;
		ptUnit->dwLastAttackerId = ptOwner->dwId;
		ptUnit->dwFlags |= 131072;
	}
	else
	{
		ptUnit->dwLastAttackerType = 0;
		ptUnit->dwLastAttackerId = 0;
		ptUnit->dwFlags &= 0xFFFDFFFF;
	}
}

BYTE __stdcall UnitSetPositionExtra(PTUNIT ptUnit, DWORD dwTargetX, DWORD dwTargetY)
{
	DWORD dwX;
	DWORD dwY;

	dwX = UnitReadX(ptUnit);
	dwY = UnitReadY(ptUnit);
	return StepGetSquareDirection(dwX, dwY, dwTargetX, dwTargetY);
}

void __stdcall UnitAddAnimOverlay(PTUNIT ptUnit, DWORD eOverlay, int nFrames)
{
	PTSTATLIST ptStatList;

	if ((int)eOverlay >= 0 && (int)eOverlay < sgptDataTables->nNumOverlays)
	{
		ptStatList = StatsFindListByMask(ptUnit, 128);
		if (ptStatList == NULL)
		{
			ptStatList = UnitNewStatList(ptUnit, 128);
			StatsUnitLinkList(ptUnit, ptStatList, TRUE);
		}
		StatsUnitSetHasOverlay(ptUnit);
		StatsListSetValuePacked(ptStatList, STATS_UNIT_DOOVERLAY, eOverlay & 65535, nFrames);
		UnitRoomAddToChangedList(ptUnit);
	}
}

DWORD __stdcall UnitGetItemCodeValue(HUNIT hItem)
{
	PTITEMSTXT ptStats;

#line 3858
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 3862
	D2ASSERT(ptStats);
	return ptStats->belt;
}

int __stdcall UnitCalcLifePercent(HUNIT hUnit)
{
	int nLife;
	int nMaxLife;

	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) >> 8;
	nMaxLife = StatsUnitCalcMaxHp(hUnit) >> 8;
	if (nMaxLife)
		return nLife * 100 / nMaxLife;
	return 0;
}

BOOL __stdcall UnitTestMonsterSoft(HUNIT hUnit)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (MonStats2TestFlag(MonStats2GetRec(UnitGetClass(hUnit)), MONSTATS2TXT_FLAG_soft) == 0)
		return FALSE;
	return TRUE;
}

void __stdcall UnitCreatePlrInfo(PTUNIT ptUnit)
{
	PTPLRINFO ptPlrInfo;
	int i;

#line 3905
	D2ASSERT(ptUnit);
#line 3907
	D2ASSERT(ptUnit->uTypeData.ptPlrInfo == NULL);
#line 3908
	ptPlrInfo = (PTPLRINFO)D2ALLOCPOOL(ptUnit->pMemPool, sizeof(PLRINFO));
	ptUnit->uTypeData.ptPlrInfo = ptPlrInfo;
	for (i = 0; i < (sizeof(PLRINFO) / sizeof(DWORD)); i++)
		((DWORD *)ptPlrInfo)[i] = 0;
	ptUnit->uTypeData.ptPlrInfo->szName[0] = 0;
	for (i = 0; i < 3; i++)
	{
		ptUnit->uTypeData.ptPlrInfo->apQuestRecords[i] = QuestRecordNew(UnitReadPool(ptUnit));
		ptUnit->uTypeData.ptPlrInfo->apwWaypoints[i]
			= WaypointNewHistory(UnitReadPool(ptUnit));
	}
	ptUnit->uTypeData.ptPlrInfo->dwPortalLevelBits = DungeonGetPortalLevelBit(LEVEL_ACT_1_TOWN);
	ptUnit->uTypeData.ptPlrInfo->bBusy = 0;
	MonsterKillsLogClearRecord(ptUnit);
}

void __stdcall UnitFreePlrInfo(struct D2POOLSYSTEM *pPool, PTUNIT ptUnit)
{
	int i;

#line 3933
	D2ASSERT(ptUnit);
#line 3935
	D2ASSERT(ptUnit->uTypeData.ptPlrInfo);
	for (i = 0; i < 3; i++)
	{
		QuestRecordFree(pPool, ptUnit->uTypeData.ptPlrInfo->apQuestRecords[i]);
		WaypointFreeHistory(pPool, ptUnit->uTypeData.ptPlrInfo->apwWaypoints[i]);
	}
	MonsterKillsLogFreePlayer(ptUnit);
#line 3944
	D2FREEPOOL(pPool, ptUnit->uTypeData.ptPlrInfo);
	ptUnit->uTypeData.ptPlrInfo = 0;
}

void __stdcall UnitSetPlayerName(PTUNIT ptUnit, const char *pszName)
{
#line 3977
	D2ASSERT(ptUnit);
#line 3979
	D2ASSERT(ptUnit->uTypeData.ptPlrInfo);
#line 3980
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	SStrCopy(ptUnit->uTypeData.ptPlrInfo->szName, pszName, 2147483647);
}

char * __stdcall UnitGetPlayerName(PTUNIT ptUnit)
{
#line 3991
	D2ASSERT(ptUnit);
#line 3993
	D2ASSERT(ptUnit->uTypeData.ptPlrInfo);
#line 3994
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	return ptUnit->uTypeData.ptPlrInfo->szName;
}

PTPLRINFO __stdcall UnitGetPlrInfo(PTUNIT ptUnit)
{
#line 4006
	D2ASSERT(ptUnit);
#line 4008
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	return ptUnit->uTypeData.ptPlrInfo;
}

void __stdcall UnitSetPlayerLevelBits(PTUNIT ptUnit, DWORD dwValue)
{
#line 4017
	D2ASSERT(ptUnit);
#line 4018
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	ptUnit->uTypeData.ptPlrInfo->dwPortalLevelBits = dwValue;
}

DWORD __stdcall UnitGetPlayerLevelBits(PTUNIT ptUnit)
{
#line 4027
	D2ASSERT(ptUnit);
#line 4028
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	return ptUnit->uTypeData.ptPlrInfo->dwPortalLevelBits;
}

DWORD __stdcall UnitGetObjectNameOffset(PTUNIT ptUnit)
{
#line 4037
	D2ASSERT(ptUnit);
	if (UnitGetType(ptUnit) == UNIT_OBJECT) {
		return ptUnit->uTypeData.ptObjectData->ptClassInfo->NameOffset; }
	return 0;
}

BYTE __stdcall UnitGetObjectFlags(PTUNIT ptUnit)
{
#line 4054
	D2ASSERT(ptUnit);
#line 4055
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	return ptUnit->uTypeData.ptObjectData->bFlags;
}

void __stdcall UnitSetObjectFlags(PTUNIT ptUnit, BYTE bValue)
{
#line 4065
	D2ASSERT(ptUnit);
#line 4066
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	ptUnit->uTypeData.ptObjectData->bFlags = bValue;
}

BOOL __stdcall UnitTestObjectFlags(PTUNIT ptUnit, BYTE bMask)
{
#line 4076
	D2ASSERT(ptUnit);
#line 4077
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	return (ptUnit->uTypeData.ptObjectData->bFlags & bMask) != 0;
}

DWORD __stdcall UnitGetOverlayHeightClass(HUNIT hUnit)
{
	PTMONSTATS2TXT ptMonStats2;

	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		return 1;
	case UNIT_MONSTER:
		ptMonStats2 = MonStats2GetRec(UnitGetClass(hUnit));
		if (ptMonStats2 == NULL)
			return 0;
		return ptMonStats2->overlayHeight - 1;
	}
	return 0;
}

int __stdcall UnitCalcArmorClassWithBonus(HUNIT hUnit)
{
	int nValue;
	int nPercent;
	int nSkill;
	int nSkillLevel;
	PTSTATLIST ptList;
	PTSKILLSTXT ptSkillRec;

	nValue = StatsUnitGetValue(hUnit, STATS_ARMORCLASS, 0);
	nValue += StatsUnitGetValue(hUnit, STATS_DEXTERITY, 0) / 4;
	nPercent = StatsGetTotalValue(hUnit, STATS_SKILL_ARMOR_PERCENT, 0);
	nPercent += StatsGetTotalValue(hUnit, STATS_ITEM_ARMOR_PERCENT, 0);
	if (StatsGetState(hUnit, STATE_HOLYSHIELD))
	{
		ptList = StatsFindListByState(hUnit, 101);
		if (ptList != NULL)
		{
			nSkill = StatsListGetValueA(ptList, STATS_MODIFIERLIST_SKILL, 0);
			nSkillLevel = StatsListGetValueA(ptList, STATS_MODIFIERLIST_LEVEL, 0);
			if (nSkill > 0 && nSkillLevel > 0)
			{
				ptSkillRec = SkillsGetRec(nSkill);
				if (ptSkillRec != NULL)
				{
					HUNIT hShield;

					hShield = NULL;
					INVENTORYFindShieldInHands(hUnit->ptInventory, &hShield);
					if (hShield != NULL)
						nPercent += SkillsCalcSkillsFormula(hUnit, ptSkillRec->calc[0], nSkill, nSkillLevel);
				}
			}
		}
	}
	if (nValue > 0)
		nValue += nPercent * nValue / 100;
	else
		nValue += nPercent * nValue / -100;
	nPercent = StatsUnitGetValue(hUnit, STATS_ARMOR_OVERRIDE_PERCENT, 0);
	if (nPercent != 0)
		nValue += UnitCalcPercent(nValue, nPercent, 100);
	return nValue;
}

static __inline int UnitGetClassToHit(HUNIT hAttacker)
{
	PTCHARSTATSTXT ptStats;

	if (UnitGetType(hAttacker) != UNIT_PLAYER)
		return 0;
	ptStats = CharStatsGetRec(UnitGetClass(hAttacker));
	if (ptStats == NULL)
		return 0;
	return ptStats->ToHitFactor;
}

int __stdcall UnitGetAttackerIndexedValue(HUNIT hAttacker)
{
	int nRating;
	int nDex;

#line 4209
	D2ASSERT(UnitGetType ( hAttacker ) == UNIT_PLAYER);
	nRating = StatsUnitGetValue(hAttacker, STATS_TOHIT, 0);
	nDex = StatsUnitGetValue(hAttacker, STATS_DEXTERITY, 0) - 7;
	nRating += nDex * 5;
	return nRating + UnitGetClassToHit(hAttacker);
}

static DWORD sgadwNoShieldCodes[1] = { 543712116 };
static DWORD sgnNoShieldCodes = arrsize(sgadwNoShieldCodes);

BOOL UnitMonsterHasShield(HUNIT hMonster)
{
	BYTE bSlot;
	DWORD dwCode;
	PTITEMSTXT ptStats;
	int nItem;
	DWORD i;

	switch (MonStatsCheckClass(UnitGetClass(hMonster)))
	{
	case 243:
	case 310:
	case 333:
		return TRUE;
	case 359:
		return FALSE;
	}
	bSlot = UnitReadComponent(hMonster, 7);
	dwCode = MonsterRandGetComponentCode(hMonster, 7, bSlot);
	if (dwCode == 0)
		return FALSE;
	for (i = 0; i < sgnNoShieldCodes; i++)
	{
		if (dwCode == sgadwNoShieldCodes[i])
			return FALSE;
	}
	ptStats = ItemTblsFindItemByCode(dwCode, &nItem);
	if (ptStats != NULL && ptStats->type == 2)
		return TRUE;
	return FALSE;
}

int __stdcall UnitCalcBlockChance(HUNIT hUnit, BOOL fDexterity)
{
	int nBlock;
	int nDex;
	int nLevel;

	nBlock = 0;
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		if (INVENTORYFindShieldInHands(hUnit->ptInventory, NULL))
		{
			nBlock = StatsUnitGetValue(hUnit, 20, 0);
			nBlock += CharStatsGetRec(hUnit->dwClassId)->BlockFactor;
			if (fDexterity)
			{
				nDex = StatsUnitGetValue(hUnit, 2, 0);
				nLevel = StatsUnitGetValue(hUnit, 12, 0);
				if (nLevel <= 1)
					nLevel = 1;
				nBlock = (nDex - 15) * nBlock / (nLevel * 2);
			}
		}
		break;
	case UNIT_MONSTER:
		if (UnitTestMonStatsFlag(hUnit, 26) || UnitMonsterHasShield(hUnit))
			nBlock = StatsUnitGetValue(hUnit, 20, 0);
		break;
	}
	return nBlock < 75 ? nBlock : 75;
}

HUNIT __stdcall UnitGetActiveWeapon(HUNIT hUnit, BOOL fSequence)
{
	PTINVENTORY ptInventory;
	HUNIT hItem;
	HUNIT hSelected;
	HUNIT hRight;
	int nLoc;
	BOOL fPrimary;
	PTSKILL ptSkill;
	PTSKILLSTXT ptSkillRec;
	int nFrame;
	DWORD dwFlag;
	BOOL fSecondHand;

	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return NULL;
	INVENTORYGetWeapon(ptInventory, &hItem, &nLoc, &fPrimary);
	if (!UnitHoldsTwo(hUnit))
		return hItem;
	ptSkill = SkillsHeadGetThirdCached(hUnit->field_c8);
	if (ptSkill == NULL)
		return hItem;
	ptSkillRec = SkillsGetNodeTypeRecord(ptSkill);
	if (ptSkillRec == NULL)
		return hItem;
	hSelected = NULL;
	switch (ptSkillRec->weapsel)
	{
	case 1:
		hSelected = INVENTORYGetBodyLocItem(ptInventory, BODYLOC_RRING);
		break;
	case 2:
		dwFlag = SkillsGetNodeFlags(ptSkill) & 8192;
		hSelected = INVENTORYGetBodyLocItem(ptInventory, BODYLOC_LARM);
		hRight = INVENTORYGetBodyLocItem(ptInventory, BODYLOC_RRING);
		if (!hSelected || !ITEMSIsA(hSelected, ITEMTYPE_WEAPON) || hRight && ITEMSIsA(hRight, ITEMTYPE_WEAPON) && dwFlag)
			hSelected = hRight;
		break;
	case 3:
		nFrame = (int)hUnit->nSeqPos >> 8;
		if (UnitReadFlag(hUnit, 67108864))
			fSecondHand = nFrame % 2;
		else
			fSecondHand = nFrame > 5;
		if (nFrame && (!fSequence || fSecondHand))
			hSelected = INVENTORYGetBodyLocItem(ptInventory, BODYLOC_RRING);
		else
			hSelected = INVENTORYGetBodyLocItem(ptInventory, BODYLOC_LARM);
		break;
	case 4:
		hItem = NULL;
		break;
	default:
		hSelected = INVENTORYGetBodyLocItem(ptInventory, BODYLOC_LARM);
		if (!hSelected || !ITEMSIsA(hSelected, ITEMTYPE_WEAPON))
			hSelected = INVENTORYGetBodyLocItem(ptInventory, BODYLOC_RRING);
		break;
	}
	if (ITEMSIsA(hSelected, ITEMTYPE_WEAPON) && ITEMSTestEffectsActive(hSelected))
		return hSelected;
	return hItem;
}

HUNIT __stdcall UnitGetMonsterAttackingWeapon(HUNIT hUnit)
{
	int nLoc;
	BOOL fPrimary;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return NULL;
	if (hUnit->ptInventory == 0)
		return NULL;
	return INVENTORYGetWeapon(hUnit->ptInventory, &hUnit, &nLoc, &fPrimary) ? hUnit : NULL;
}

static const DWORD sgadwWClassModeTbl[14][7] =
{
	{ 1, 1, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 2, 2, 0, 0, 0, 0, 0 },
	{ 2, 2, 0, 0, 0, 0, 0 },
	{ 2, 2, 0, 0, 0, 0, 0 },
	{ 2, 2, 0, 0, 0, 0, 0 },
	{ 2, 2, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0 },
};

DWORD __stdcall UnitGetWClassModeValue(PTUNIT ptUnit)
{
	DWORD eType;
	int nClass;
	int nMode;
	HUNIT hWeapon;
	WORD wIndex;

	eType = UnitGetType(ptUnit);
	nClass = UnitGetClass(ptUnit);
	nMode = UnitGetMode(ptUnit);
#line 4476
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClass, &nMode, D2_THIS_FILE, __LINE__);
	if (eType != UNIT_PLAYER)
		return 0;
	switch (nMode)
	{
	case 7:
	case 8:
		break;
	case 15:
	case 16:
		if (UnitHoldsTwo(ptUnit))
		{
			hWeapon = UnitGetActiveWeapon(ptUnit, TRUE);
			wIndex = 0;
			if (hWeapon != NULL)
				wIndex = ITEMSGetWClassIndex(hWeapon);
			return sgadwWClassModeTbl[wIndex][nClass];
		}
		return 0;
	default:
		return 0;
	}
	hWeapon = UnitGetActiveWeapon(ptUnit, TRUE);
	wIndex = 0;
	if (hWeapon != NULL)
		wIndex = ITEMSGetWClassIndex(hWeapon);
	return sgadwWClassModeTbl[wIndex][nClass];
}

DWORD __stdcall UnitGetWeaponNumber(HUNIT hUnit)
{
	HUNIT hOwner;
	int nLoc;
	BOOL fPrimary;
	PTMONSTATS2TXT ptMonStats2;
	int nRange;

	hOwner = hUnit;
#line 4528
	D2ASSERT(hUnit);
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		if (!INVENTORYGetWeapon(hUnit->ptInventory, &hUnit, &nLoc, &fPrimary))
			return 0;
		return ITEMSGetTypeRangeAdder(hUnit);
	case UNIT_MONSTER:
		ptMonStats2 = MonStats2GetRec(UnitGetClass(hUnit));
		if (ptMonStats2 == NULL)
			return 0;
		nRange = ptMonStats2->MeleeRng;
		if (nRange != 255)
			return nRange;
		COMPOSITGetUnitWeaponClass(hOwner, hOwner->ptInventory, (DWORD *)&hUnit, -1, 1);
		return (DWORD)hUnit == 6 ? 2 : 0;
	}
	return 0;
}

static BOOL __fastcall UnitTestLineCollision(int nX1, int nY1, int nSize1, int nX2, int nY2, int nSize2, GAMEROOM *hRoom, DWORD dwMask);

BOOL __stdcall UnitTestLineBlockedToPoint(HUNIT hUnit, DWORD dwX, DWORD dwY, DWORD dwMask)
{
	PTGAMEROOM hRoom;
	DWORD dwUnitX;
	DWORD dwUnitY;
	DWORD dwSize;

	if (!hUnit)
		return FALSE;
	hRoom = UnitReadRoom(hUnit);
	if (!hRoom)
		return FALSE;
	dwUnitX = UnitReadX(hUnit);
	dwUnitY = UnitReadY(hUnit);
	dwSize = UnitGetSizeX(hUnit);
	return UnitTestLineCollision(dwUnitX, dwUnitY, dwSize, dwX, dwY, 2, hRoom, dwMask);
}

static BOOL __fastcall UnitTestLineCollision(int nX1, int nY1, int nSize1, int nX2, int nY2, int nSize2, GAMEROOM *hRoom, DWORD dwMask)
{
	COLPOINT tFrom;
	COLPOINT tTo;
	int nFromX;
	int nFromY;
	int nToX;
	int nToY;
	int nDeltaX;
	int nDeltaY;
	int nDX;
	int nDY;
	int nFromSize;
	int nToSize;

	nFromX = nX1;
	nFromY = nY1;
	nToX = nX2;
	nToY = nY2;
	nFromSize = nSize1 < 3 ? nSize1 : 2;
	nToSize = nSize2 < 3 ? nSize2 : 2;
	nDeltaX = nX2 - nX1;
	if (nDeltaX < 0)
		nDX = -nDeltaX;
	else
		nDX = nDeltaX;
	nDeltaY = nY2 - nY1;
	if (nDeltaY < 0)
		nDY = -nDeltaY;
	else
		nDY = nDeltaY;
	if (nDX + nDY < nFromSize + nToSize)
		return FALSE;
	if (nFromSize || nToSize)
	{
		if (nDX >= nDY)
		{
			if (nX2 > nX1)
			{
				nFromX += nFromSize;
				nToX -= nToSize;
			}
			else
			{
				nFromX -= nFromSize;
				nToX += nToSize;
			}
		}
		if (nDY >= nDX)
		{
			if (nY2 > nY1)
			{
				nFromY += nFromSize;
				nToY -= nToSize;
			}
			else
			{
				nFromY -= nFromSize;
				nToY += nToSize;
			}
		}
	}
	tFrom.nX = nFromX;
	tFrom.nY = nFromY;
	tTo.nX = nToX;
	tTo.nY = nToY;
	return CollisnTestLine(hRoom, &tFrom, &tTo, dwMask);
}

BOOL __stdcall UnitTestLineBlocked(HUNIT hUnit1, HUNIT hUnit2, DWORD dwMask)
{
	PTGAMEROOM hRoom;
	DWORD dwX1;
	DWORD dwY1;
	DWORD dwSize1;
	DWORD dwX2;
	DWORD dwY2;
	DWORD dwSize2;

#line 4738
	D2ASSERT(hUnit1);
#line 4739
	D2ASSERT(hUnit2);
	hRoom = UnitReadRoom(hUnit1);
	if (!hRoom)
		return FALSE;
	dwX1 = UnitReadX(hUnit1);
	dwY1 = UnitReadY(hUnit1);
	dwSize1 = UnitGetSizeX(hUnit1);
	dwX2 = UnitReadX(hUnit2);
	dwY2 = UnitReadY(hUnit2);
	dwSize2 = UnitGetSizeX(hUnit2);
	return UnitTestLineCollision(dwX1, dwY1, dwSize1, dwX2, dwY2, dwSize2, hRoom, dwMask);
}

void __fastcall UnitChangeFlags0(PTUNIT ptUnit, DWORD dwFlags, BOOL fSet)
{
	if (ptUnit != NULL)
	{
		if (fSet)
			ptUnit->dwFlags0 |= dwFlags;
		else
			ptUnit->dwFlags0 &= ~dwFlags;
	}
}

BOOL __stdcall UnitTestLineBlockedIgnoring(HUNIT hUnit1, HUNIT hUnit2, DWORD dwMask)
{
	PTGAMEROOM hRoom;
	DWORD dwX1;
	DWORD dwY1;
	DWORD dwX2;
	DWORD dwY2;
	BOOL fCleared1;
	BOOL fCleared2;
	BOOL fBlocked;

	if (!hUnit1 || !hUnit2)
		return FALSE;
	hRoom = UnitReadRoom(hUnit1);
	if (hRoom) {
		dwX1 = UnitReadX(hUnit1);
		dwY1 = UnitReadY(hUnit1);
		dwX2 = UnitReadX(hUnit2);
		dwY2 = UnitReadY(hUnit2);
		fCleared1 = FALSE;
		fCleared2 = FALSE;
		if (dwMask & UnitGetTypeFlags(hUnit1))
			fCleared1 = PathClearCollisionByType(hUnit1, 0);
		if (dwMask & UnitGetTypeFlags(hUnit2))
			fCleared2 = PathClearCollisionByType(hUnit2, 0);
		fBlocked = UnitTestLineCollision(dwX1, dwY1, UnitGetSizeX(hUnit1), dwX2, dwY2, UnitGetSizeX(hUnit2), hRoom, dwMask);
		if (fCleared1)
			PathSetCollisionByType(hUnit1);
		if (fCleared2)
			PathSetCollisionByType(hUnit2);
		return fBlocked; }
	return FALSE;
}

BOOL __stdcall UnitTestPositionClear(HUNIT hUnitA, HUNIT hUnitB, DWORD nRangeAdd)
{
	int nRange;
	int nDist;

	if (!hUnitB || !hUnitA)
		return FALSE;
	if (UnitGetType(hUnitB) == UNIT_MONSTER)
	{
		switch (MonStatsCheckClass(MonStatsGetBaseClass(UnitGetClass(hUnitB))))
		{
		case 258:
		case 261:
			nDist = UnitCalcEdgeDistance(hUnitA, hUnitB);
			if ((int)UnitGetWeaponNumber(hUnitA) + 8 > nDist)
				return TRUE;
			break;
		}
	}
	nRange = UnitGetWeaponNumber(hUnitA) + nRangeAdd + 1;
	nDist = UnitCalcEdgeDistance(hUnitA, hUnitB);
	if (nDist > 0 && nRange < nDist)
		return FALSE;
	if (nDist <= 0)
		return TRUE;
	return !UnitTestLineBlocked(hUnitA, hUnitB, 2052);
}

BOOL __stdcall UnitTestModeGroup(HUNIT hUnit)
{
	DWORD dwMode;

	if (!hUnit)
		return FALSE;
	switch (UnitGetType(hUnit))
	{
	case UNIT_MISSILE:
#line 4887
		D2ASSERT(UnitGetType (hUnit) != UNIT_MISSILE);
	case UNIT_MONSTER:
		switch (UnitGetMode(hUnit))
		{
		case MONMODE_WALK:
		case MONMODE_RUN:
			return TRUE;
		case MONMODE_SKILL1:
		case MONMODE_SKILL2:
			if (MonStatsCheckClass(MonStatsGetBaseClass(UnitGetClass(hUnit))) == 110)
				return TRUE;
			break;
		}
		return FALSE;
	case UNIT_PLAYER:
		dwMode = hUnit->hAnimSequence ? hUnit->dwSeqMode : UnitGetMode(hUnit);
		switch (dwMode)
		{
		case PLRMODE_WALK:
		case PLRMODE_RUN:
		case PLRMODE_TOWN_WALK:
			return TRUE;
		}
		return FALSE;
	}
	return FALSE;
}

DWORD __stdcall UnitGetThreeIfInModeGroup(HUNIT hUnit)
{
	return UnitTestModeGroup(hUnit) != 0;
}

DWORD __fastcall UnitGetStateByte(HUNIT hUnit)
{
	HUNIT hWeapon;
	PTMONSTATS2TXT ptMonStats2;

	if (hUnit == NULL)
		return 0;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		hWeapon = UnitGetActiveWeapon(hUnit, FALSE);
		if (hWeapon != NULL)
			return ITEMSGetTypeHitClass(hWeapon);
		return 1;
	}
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return 0;
	ptMonStats2 = MonStats2GetRec(UnitGetClass(hUnit));
	if (ptMonStats2 != NULL)
		return ptMonStats2->HitClass;
	return 0;
}

DWORD __fastcall UnitGetItemFlagsWord(HUNIT hUnit)
{
	HUNIT hItem;

	hItem = UnitGetActiveWeapon(hUnit, TRUE);
	if (hItem)
		return ITEMSGetWClassIndex(hItem);
	return 0;
}

DWORD __stdcall UnitGetCombinedStatDelta(HUNIT hUnit)
{
	DWORD dwA;
	DWORD dwB;
	DWORD dwC;
	DWORD dwD;
	DWORD dwDeltaA;
	DWORD dwDeltaB;

	dwA = StatsUnitCalcMaxHp(hUnit);
	dwB = StatsUnitCalcMaxMana(hUnit);
	dwC = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	dwD = StatsUnitGetValue(hUnit, STATS_MANA, 0);

	dwDeltaA = 0;
	dwDeltaB = 0;
	if (dwA > dwC)
		dwDeltaA = (dwA - dwC) >> 8;
	if (dwB > dwD)
		dwDeltaB = (dwB - dwD) >> 8;
	if (dwDeltaA == 0 && dwDeltaB == 0)
		return 0;
	return (StatsUnitGetValue(hUnit, STATS_LEVEL, 0) * (dwDeltaA + dwDeltaB)) >> 2;
}

DWORD __stdcall UnitCalcGoldLimit(HUNIT hUnit)
{
	return StatsUnitGetValue(hUnit, STATS_LEVEL, 0) * 10000;
}

void __stdcall UnitApplyPrimaryWeaponSwap(HUNIT hUnit, BOOL fSequence)
{
	HUNIT hActive;
	HUNIT hEquipped;
	HUNIT hOther;

	if (!UnitHoldsTwo(hUnit))
		return;
	hActive = UnitGetActiveWeapon(hUnit, fSequence);
	hEquipped = INVENTORYFindEquippedMatch(hUnit->ptInventory);
	if (hActive == NULL)
	{
		if (hEquipped != NULL && StatsTestModifying(hEquipped, NULL))
			StatsUnitApplyDye(hUnit, hEquipped, 1);
	}
	else if (hActive == hEquipped)
	{
		hOther = INVENTORYGetSecondWeapon(hUnit->ptInventory);
		if (hEquipped != NULL && StatsTestModifying(hEquipped, NULL))
			StatsUnitApplyDye(hUnit, hEquipped, 1);
		if (hOther != NULL && StatsTestModifying(hOther, NULL))
			StatsUnitApplyDye(hUnit, hOther, 0);
	}
	else
	{
		if (StatsTestModifying(hActive, NULL))
			StatsUnitApplyDye(hUnit, hActive, 1);
		if (hEquipped != NULL && StatsTestModifying(hEquipped, NULL))
			StatsUnitApplyDye(hUnit, hEquipped, 0);
	}
}

__inline PTMONSTATS2TXT __fastcall MonStats2GetRow(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumMonStats2)
		return NULL;
	return sgptDataTables->ptMonStats2Txt + nRow;
}

void __stdcall UnitApplyEquipStatSwap(HUNIT hUnit, BOOL fSequence)
{
}

BYTE __stdcall UnitTestEquipSlotConflict(HUNIT hUnit, HUNIT hItem)
{
	DWORD dwKind;
	PTINVENTORY ptInventory;
	HUNIT hItemA;
	HUNIT hItemB;

	dwKind = ITEMSGetCategory(hItem);
	if (dwKind == 5 || dwKind == 4)
	{
		ptInventory = hUnit->ptInventory;
		hItemA = INVENTORYGetLocSlot(ptInventory, 4);
		if (!ITEMSTestEffectsActive(hItemA))
			hItemA = NULL;
		hItemB = INVENTORYGetLocSlot(ptInventory, 5);
		if (!ITEMSTestEffectsActive(hItemB))
			hItemB = NULL;
		if (hItemA != NULL && hItemB != NULL && !ITEMSGetTypeTwoHanded(hItemA) && !ITEMSGetTypeTwoHanded(hItemB) && UnitHoldsTwo(hUnit) && hItem != INVENTORYFindEquippedMatch(ptInventory))
		{
			return 6;
		}
	}
	return ITEMSGetTypeComponent(hItem);
}

__inline PTMONSTATS2TXT __fastcall MonStats2GetRec(int nClass)
{
	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return NULL;
	return MonStats2GetRow(sgptDataTables->ptMonsterStats[nClass].MonStatsEx);
}

void __stdcall UnitSyncPlayerRightSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;
	PTSKILL ptSkill;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
		return;
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5096
	D2ASSERT(ptInfo);
	ptSkill = SkillsHeadGetRightSkill(ptUnit->field_c8);
#line 5100
	ptInfo->dwRightSkillId = SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__);
	ptInfo->nRightSkillItem = SkillsGetNodeItemId(ptSkill);
}

void __stdcall UnitSyncPlayerLeftSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;
	PTSKILL ptSkill;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
		return;
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5111
	D2ASSERT(ptInfo);
	ptSkill = SkillsHeadGetLeftSkill(ptUnit->field_c8);
#line 5115
	ptInfo->dwLeftSkillId = SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__);
	ptInfo->nLeftSkillItem = SkillsGetNodeItemId(ptSkill);
}

void __stdcall UnitSyncPlayerSwapRightSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;
	PTSKILL ptSkill;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
		return;
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5126
	D2ASSERT(ptInfo);
	ptSkill = SkillsHeadGetRightSkill(ptUnit->field_c8);
#line 5131
	ptInfo->dwSwapRightSkillId = SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__);
	ptInfo->nSwapRightSkillItem = SkillsGetNodeItemId(ptSkill);
}

void __stdcall UnitSyncPlayerSwapLeftSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;
	PTSKILL ptSkill;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
		return;
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5142
	D2ASSERT(ptInfo);
	ptSkill = SkillsHeadGetLeftSkill(ptUnit->field_c8);
#line 5147
	ptInfo->dwSwapLeftSkillId = SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__);
	ptInfo->nSwapLeftSkillItem = SkillsGetNodeItemId(ptSkill);
}

void __stdcall UnitGetPlayerRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5162
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwRightSkillId;
	*pnItemId = ptInfo->nRightSkillItem;
}

void __stdcall UnitGetPlayerLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5179
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwLeftSkillId;
	*pnItemId = ptInfo->nLeftSkillItem;
}

void __stdcall UnitTakePlayerSwapRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5196
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwSwapRightSkillId;
	*pnItemId = ptInfo->nSwapRightSkillItem;
	ptInfo->dwRightSkillId = 0;
	ptInfo->nRightSkillItem = -1;
	ptInfo->dwWeaponId = -1;
	ptInfo->field_98c = 0;
}

void __stdcall UnitTakePlayerSwapLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5218
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwSwapLeftSkillId;
	*pnItemId = ptInfo->nSwapLeftSkillItem;
	ptInfo->dwLeftSkillId = 0;
	ptInfo->nLeftSkillItem = -1;
	ptInfo->dwWeaponId = -1;
	ptInfo->field_98c = 0;
}

void __stdcall UnitGetPlayerSwapLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5241
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwSwapLeftSkillId;
	*pnItemId = ptInfo->nSwapLeftSkillItem;
}

void __stdcall UnitGetPlayerSwapRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5259
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwSwapRightSkillId;
	*pnItemId = ptInfo->nSwapRightSkillItem;
}

void __stdcall UnitSetPlayerSwapLeftSkill(PTUNIT ptUnit, DWORD dwSkillId, int nItemId)
{
	PTPLRINFO ptInfo;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
		return;
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5274
	D2ASSERT(ptInfo);
	ptInfo->dwSwapLeftSkillId = dwSkillId;
	ptInfo->nSwapLeftSkillItem = nItemId;
}

void __stdcall UnitSetPlayerSwapRightSkill(PTUNIT ptUnit, DWORD dwSkillId, int nItemId)
{
	PTPLRINFO ptInfo;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
		return;
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5289
	D2ASSERT(ptInfo);
	ptInfo->dwSwapRightSkillId = dwSkillId;
	ptInfo->nSwapRightSkillItem = nItemId;
}

void __stdcall UnitSetPlayerWeaponId(PTUNIT ptUnit, PTUNIT hWeapon)
{
	PTPLRINFO ptInfo;

	if (UnitGetType(ptUnit) != UNIT_PLAYER)
		return;
	ptInfo = UnitReadPlrInfo(ptUnit);
#line 5303
	D2ASSERT(ptInfo);
	if (hWeapon != NULL)
	{
#line 5307
		D2ASSERT(UnitGetType (hWeapon) == UNIT_ITEM);
		ptInfo->dwWeaponId = UnitGetId(hWeapon);
	}
	else
	{
		ptInfo->dwWeaponId = 0;
	}
}

DWORD __stdcall UnitGetPlayerWeaponId(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;

#line 4006
	D2ASSERT(ptUnit);
#line 4008
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	ptInfo = ptUnit->uTypeData.ptPlrInfo;
#line 5321
	D2ASSERT(ptInfo);
	return ptInfo->dwWeaponId;
}

DWORD __stdcall UnitCalcGoldBankLimit(HUNIT hUnit)
{
	int nLevel;
	int nSteps;

	nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	if (nLevel > 30)
		nSteps = nLevel / 2 + 1;
	else
		nSteps = nLevel / 10 + 1;
	return nSteps * 50000;
}

DWORD __fastcall UnitTestMonsterCombinedFlag(int nClass)
{
	PTMONSTATS ptMonStats;

	ptMonStats = MonStatsGetRec(nClass);
	if (ptMonStats == NULL)
		return FALSE;
	if (!MonStats2TestMode(MonStats2GetRec(nClass), 2))
		return FALSE;
	if (ptMonStats->abFlags[0] & gdwBitMasks[6])
		return FALSE;
	return (ptMonStats->abFlags[2] & gdwBitMasks[0]) != 0;
}

void __fastcall UnitSetObjectLinks(HUNIT hUnit, DWORD dwValue)
{
#line 5381
	D2ASSERT(hUnit);
	hUnit->field_9c = dwValue;
}

DWORD __fastcall UnitGetObjectLinks(HUNIT hUnit)
{
#line 5389
	D2ASSERT(hUnit);
	return hUnit->field_9c;
}

void __stdcall UnitAllocAuxBlock(HUNIT hUnit)
{
	PTUNITAUXBLOCK ptAux;

	if (hUnit->ptPath != NULL)
		return;
#line 5400
	ptAux = (PTUNITAUXBLOCK)D2ALLOCPOOL(hUnit->pMemPool, sizeof(UNITAUXBLOCK));
	hUnit->ptPath = (struct PATH *)ptAux;
	memset(ptAux, 0, sizeof(UNITAUXBLOCK));
}

void __stdcall UnitFreeAuxBlock(HUNIT hUnit)
{
	if (hUnit->ptPath == NULL)
		return;
#line 5413
	D2FREEPOOL(hUnit->pMemPool, hUnit->ptPath);
}

BOOL __stdcall UnitIsBarbarian(HUNIT hUnit)
{
	return UnitHoldsTwo(hUnit);
}

BOOL __stdcall UnitTestCorpseUsable(HUNIT hUnit)
{
	PTMONSTATS2TXT ptMonStats2;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (UnitGetMode(hUnit) != MONMODE_DEAD)
		return FALSE;
	ptMonStats2 = MonStats2GetRec(UnitGetClass(hUnit));
	if (ptMonStats2 == NULL)
		return FALSE;
	if (ptMonStats2->abFlags[2] & gdwBitMasks[3])
		return FALSE;
	if (!(ptMonStats2->abFlags[0] & gdwBitMasks[7]))
		return FALSE;
	return !StatsUnitTestStateGroupC(hUnit);
}

BOOL __stdcall UnitIsNearObject(HUNIT hUnit, HUNIT hObject)
{
	int nUnitX;
	int nUnitY;
	int nLeft;
	int nTop;
	int nSizeX;
	int nSizeY;

	if (UnitGetType(hObject) != UNIT_OBJECT)
		return FALSE;
	if (UnitCalcEdgeDistance(hUnit, hObject) <= 0)
		return TRUE;
	nUnitX = UnitReadX(hUnit);
	nUnitY = UnitReadY(hUnit);
	nLeft = UnitReadX(hObject);
	nTop = UnitReadY(hObject);
	nSizeX = UnitGetSizeX(hObject);
	nSizeY = UnitGetSizeY(hObject);
	nLeft -= nSizeX / 2;
	nTop -= nSizeY / 2;
	if (nSizeX >= 1 && nSizeY >= 1)
	{
		if (nUnitX < nLeft - 2 || nUnitX > nSizeX + nLeft + 2 || nUnitY < nTop - 2 || nUnitY > nSizeY + nTop + 2)
			return FALSE;
		if (UnitGetSizeX(hUnit) > 2)
			return TRUE;
		if (nUnitY < nTop - 1)
		{
			if (nUnitX < nLeft - 1 || nUnitX > nSizeX + nLeft + 1)
				return FALSE;
		}
		else if (nUnitY > nSizeY + nTop + 1)
		{
			if (nUnitX < nLeft - 1 || nUnitX > nSizeX + nLeft + 1)
				return FALSE;
		}
		return TRUE;
	}
	return nUnitX >= nLeft - 1 && nUnitX <= nLeft + 1 && nUnitY >= nTop - 1 && nUnitY <= nTop + 1;
}
