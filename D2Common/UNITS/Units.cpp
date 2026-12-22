#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\UNITS\\Units.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
#include "StormImports.h"
#include "D2Macros.h"
#include "UnitsLocal.h"
#include "../DATATBLS/DataTbls.h"

BYTE __stdcall UnitGetPathFlagByte(PTUNIT ptUnit)
{
#line 936
	D2ASSERT(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
		return (BYTE)ptUnit->ptPath->tEndCoord.wX;
	}
	return D2CommonPathGetFacing(ptUnit->ptPath);
}

PTSKILL __stdcall UnitGetFirstSkill(HUNIT hUnit)
{
#line 1710
	D2ASSERT(hUnit);
	return (PTSKILL)D2CommonSkillsHeadGetFirst(hUnit->field_c8);
}

PTSKILL __stdcall UnitGetLeftSkill(HUNIT hUnit)
{
#line 1719
	D2ASSERT(hUnit);
	return SkillsHeadGetLeftSkill(hUnit->field_c8);
}

PTSKILL __stdcall UnitGetRightSkill(HUNIT hUnit)
{
#line 1728
	D2ASSERT(hUnit);
	return SkillsHeadGetRightSkill(hUnit->field_c8);
}

void __stdcall UnitSetSkillThirdCached(HUNIT hUnit, PTSKILL ptSkill)
{
#line 1737
	D2ASSERT(hUnit);
	SkillsHeadSetThirdCached(hUnit->field_c8, ptSkill);
}

PTSKILL __stdcall UnitGetSkillThirdCached(HUNIT hUnit)
{
#line 1746
	D2ASSERT(hUnit);
	return SkillsHeadGetThirdCached(hUnit->field_c8);
}

PTUNIT __fastcall UnitAllocRoomTile(void *pMemPool, int eType)
{
	PTUNIT ptUnit;
	int i;

#line 1755
	D2ASSERT(eType == UNIT_ROOMTILE);
#line 1757
	ptUnit = (PTUNIT)D2ALLOCPOOL(pMemPool, sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit->dwDropItemCode = 0;
	ptUnit->eType = UNIT_ROOMTILE;
	return ptUnit;
}

void __fastcall UnitSetRoomTilePath(PTUNIT ptUnit, DWORD dwX, DWORD dwY, DWORD dwTarget, DWORD dwKeptTarget)
{
	PTPATH ptPath;

#line 1775
	D2ASSERT(ptUnit);
#line 1777
	D2ASSERT(ptUnit->eType == UNIT_ROOMTILE);
	ptPath = ptUnit->ptPath;
	ptPath->tRoomTileCoord.dwX = dwX;
	ptPath->tRoomTileCoord.dwY = dwY;
	*(DWORD *)&ptPath->tTargetCoord = dwTarget;
	*(DWORD *)&ptPath->wKeptTargetX = dwKeptTarget;
}

DWORD __stdcall UnitGetX(PTUNIT ptUnit)
{
	PTPATH ptPath;

#line 1795
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tRoomTileCoord.dwX;
	ptPath = ptUnit->ptPath;
	if (!(ptPath == NULL)) {
		return D2CommonPathGetGameX(ptPath); }
	return 0;
}

DWORD __stdcall UnitGetXFixed(PTUNIT ptUnit)
{
#line 1820
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tRoomTileCoord.dwX << 16;
	return D2CommonPathGetRawX(ptUnit->ptPath);
}

DWORD __stdcall UnitGetYFixed(PTUNIT ptUnit)
{
#line 1842
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tRoomTileCoord.dwY << 16;
	return D2CommonPathGetRawY(ptUnit->ptPath);
}

void __stdcall UnitSetX(PTUNIT ptUnit, DWORD dwX)
{
#line 1863
	D2ASSERT(ptUnit);
	switch ((int)ptUnit->eType)
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		break;
	default:
#line 1874
		D2ASSERT(0);
	}
	ptUnit->ptPath->tRoomTileCoord.dwX = dwX;
}

DWORD __stdcall UnitGetY(PTUNIT ptUnit)
{
	PTPATH ptPath;

#line 1886
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tRoomTileCoord.dwY;
	ptPath = ptUnit->ptPath;
	if (!(ptPath == NULL)) {
		return D2CommonPathGetGameY(ptPath); }
	return 0;
}

void __stdcall UnitSetY(PTUNIT ptUnit, DWORD dwY)
{
#line 1909
	D2ASSERT(ptUnit);
	switch ((int)ptUnit->eType)
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		break;
	default:
#line 1920
		D2ASSERT(0);
	}
	ptUnit->ptPath->tRoomTileCoord.dwY = dwY;
}

DWORD __stdcall UnitGetSizeX(PTUNIT ptUnit)
{
	PTMONSTATS ptStats;

#line 1932
	D2ASSERT(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		return 2;
	case UNIT_MONSTER:
		ptStats = (PTMONSTATS)D2CommonMonsterTblsGetStats(ptUnit->dwClassId);
		return ptStats->dwSizeX;
	case UNIT_OBJECT:
		return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->SizeX;
	case UNIT_ITEM:
		return 1;
	case UNIT_MISSILE:
		return ((PTMISSILETBLREC)D2CommonMissileTblsGetMissile(ptUnit->dwClassId))->Size;
	case UNIT_ROOMTILE:
		return 0;
	}
	return 0;
}

DWORD __stdcall UnitGetSizeY(PTUNIT ptUnit)
{
#line 1962
	D2ASSERT(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		return 2;
	case UNIT_MONSTER:
		return ((PTMONSTATS)D2CommonMonsterTblsGetStats(ptUnit->dwClassId))->SizeY;
	case UNIT_OBJECT:
		return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->SizeY;
	case UNIT_ITEM:
		return 1;
	case UNIT_MISSILE:
		return ((PTMISSILETBLREC)D2CommonMissileTblsGetMissile(ptUnit->dwClassId))->Size;
	case UNIT_ROOMTILE:
		return 0;
	}
	return 0;
}

DWORD __stdcall UnitGetScreenX(PTUNIT ptUnit)
{
#line 1992
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tGameCoord.dwX;
	return D2CommonPathGetScreenX(ptUnit->ptPath);
}

DWORD __stdcall UnitGetScreenY(PTUNIT ptUnit)
{
#line 2013
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tGameCoord.dwY;
	return D2CommonPathGetScreenY(ptUnit->ptPath);
}

DWORD __stdcall UnitGetDistanceX(HUNIT hUnitA, HUNIT hUnitB)
{
	PTUNIT ptUnit;
	PTPATH ptPath;
	int nA;
	int nB;
	int nDiff;

	ptUnit = hUnitA;
#line 1795
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		nA = (int)ptUnit->ptPath->tRoomTileCoord.dwX;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		nA = (ptPath != NULL) ? (int)D2CommonPathGetGameX(ptPath) : 0;
	}
	ptUnit = hUnitB;
#line 1795
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		nB = (int)ptUnit->ptPath->tRoomTileCoord.dwX;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		nB = (ptPath != NULL) ? (int)D2CommonPathGetGameX(ptPath) : 0;
	}
	nDiff = nA - nB;
	if (nDiff < 0)
		nDiff = -nDiff;
	return (DWORD)nDiff;
}

DWORD __stdcall UnitGetDistanceY(HUNIT hUnitA, HUNIT hUnitB)
{
	PTUNIT ptUnit;
	PTPATH ptPath;
	int nA;
	int nB;
	int nDiff;

	ptUnit = hUnitA;
#line 1886
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		nA = (int)ptUnit->ptPath->tRoomTileCoord.dwY;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		nA = (ptPath != NULL) ? (int)D2CommonPathGetGameY(ptPath) : 0;
	}
	ptUnit = hUnitB;
#line 1886
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		nB = (int)ptUnit->ptPath->tRoomTileCoord.dwY;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		nB = (ptPath != NULL) ? (int)D2CommonPathGetGameY(ptPath) : 0;
	}
	nDiff = nA - nB;
	if (nDiff < 0)
		nDiff = -nDiff;
	return (DWORD)nDiff;
}

void __fastcall PathSetScreenX(PTPATH ptPath, DWORD dwValue);
void __fastcall PathSetScreenY(PTPATH ptPath, DWORD dwValue);

void __stdcall UnitSetScreenX(PTUNIT ptUnit, DWORD dwValue)
{
#line 2053
	D2ASSERT(ptUnit);
	PathSetScreenX(ptUnit->ptPath, dwValue);
}

void __stdcall UnitSetScreenY(PTUNIT ptUnit, DWORD dwValue)
{
#line 2065
	D2ASSERT(ptUnit);
	PathSetScreenY(ptUnit->ptPath, dwValue);
}

void __stdcall UnitGetPosition(PTUNIT ptUnit, GAMECOORD *ptOut)
{
	PTPATH ptPath;

#line 2077
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		ptPath = ptUnit->ptPath;
		*ptOut = ptPath->tRoomTileCoord;

		return;
	}
	ptPath = ptUnit->ptPath;
	if (ptPath != NULL)
	{
		ptOut->dwX = D2CommonPathGetGameX(ptUnit->ptPath);
		ptOut->dwY = D2CommonPathGetGameY(ptUnit->ptPath);
		return;
	}
	ptOut->dwX = 0;
	ptOut->dwY = 0;
}
#line 2095

void __stdcall UnitGetScreenPosition(PTUNIT ptUnit, GAMECOORD *ptOut)
{
	PTPATH ptPath;

#line 2106
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		ptPath = ptUnit->ptPath;
		*ptOut = ptPath->tGameCoord;
		return;
	}
	ptOut->dwX = D2CommonPathGetScreenX(ptUnit->ptPath);
	ptOut->dwY = D2CommonPathGetScreenY(ptUnit->ptPath);
}

void __fastcall UnitSetRoomTileGameCoord(PTUNIT ptUnit, DWORD dwX, DWORD dwY)
{
	PTPATH ptPath;

#line 2130
	D2ASSERT(ptUnit);
#line 2132
	D2ASSERT(ptUnit->eType == UNIT_ROOMTILE);
	ptPath = ptUnit->ptPath;
	ptPath->tGameCoord.dwX = dwX;
	ptPath->tGameCoord.dwY = dwY;
}

#pragma auto_inline(off)
DWORD __fastcall UnitGetTypeFlags(PTUNIT ptUnit)
{
	PTOBJECTCLASSINFO ptClassInfo;

#line 2145
	D2ASSERT(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_OBJECT:
		ptClassInfo = ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo;
		if (ptClassInfo->IsDoor)
		{
			if (ptClassInfo->BlocksVis)
				return 2054;
			return ptClassInfo->BlockMissile ? 2052 : 1024;
		}
		if (ptClassInfo->SubClass & 4)
			return 32768;
		return ptClassInfo->BlockMissile ? 1028 : 1024;
	case UNIT_ROOMTILE:
		return 1;
	case UNIT_ITEM:
		return 512;
	}
	return D2CommonPathGetCollisionMask(ptUnit->ptPath);
}
#pragma auto_inline(on)
#line 2163

DWORD __stdcall UnitGetPathRoom(PTUNIT ptUnit);

void __stdcall UnitClearCollision(PTUNIT ptUnit)
{
	DWORD dwSizeY;
	DWORD dwSizeX;
	DWORD dwY;
	DWORD dwX;
	DWORD dwRoom;
	DWORD dwFlags;

	dwSizeY = UnitGetSizeY(ptUnit);
	dwSizeX = UnitGetSizeX(ptUnit);
	dwY = UnitGetY(ptUnit);
	dwX = UnitGetX(ptUnit);
	dwRoom = UnitGetPathRoom(ptUnit);
	dwFlags = UnitGetTypeFlags(ptUnit);
	D2CommonCollisnClearArea(dwRoom, dwX, dwY, dwSizeX, dwSizeY, dwFlags);
}

void __stdcall UnitSetCollision(HUNIT hUnit, GAMEROOM *hRoom, int nX, int nY)
{
	DWORD dwSizeX;
	DWORD dwSizeY;
	DWORD dwFlags;

#line 2212
	D2ASSERT(hUnit);
	dwSizeX = UnitGetSizeX(hUnit);
	dwSizeY = UnitGetSizeY(hUnit);
	if (dwSizeX && dwSizeY)
	{
		dwFlags = UnitGetTypeFlags(hUnit);
		D2CommonCollisnSetArea(hRoom, nX, nY, dwSizeX, dwSizeY, dwFlags);
	}
}

void UNITSTHIS::UnitInitPosition(PTUNIT ptUnit, DWORD dwRoom, DWORD dwTileX, DWORD dwTileY)
{
	PTPATH ptPath;
	DWORD dwA;
	DWORD dwB;

#line 2233
	D2ASSERT(ptUnit);
	ptPath = ptUnit->ptPath;
	*(BYTE *)&ptPath->tEndCoord.wX = 0;
	ptPath->tRoomTileCoord.dwX = dwTileX;
	ptPath->tRoomTileCoord.dwY = dwTileY;
	ptPath->dwRoom = dwRoom;
	dwA = dwTileX;
	dwB = dwTileY;
	D2CommonDungeonCalcSubtileToScreen(&dwA, &dwB);
	ptPath->tGameCoord.dwX = dwA;
	ptPath->tGameCoord.dwY = dwB;
}

void __stdcall UnitClearPathRoom(HUNIT hUnit)
{
	PTPATH ptPath;

#line 2256
	D2ASSERT(hUnit);
	if (hUnit->eType == UNIT_OBJECT || ((int)hUnit->eType > UNIT_MISSILE && (int)hUnit->eType <= UNIT_ROOMTILE))
	{
		hUnit->ptPath->dwRoom = 0;
		return;
	}
	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return;
	D2CommonPathSetRoom(ptPath, 0);
}

DWORD __stdcall UnitGetPathRoom(PTUNIT ptUnit)
{
	PTPATH ptPath;

#line 2281
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->dwRoom;
	ptPath = ptUnit->ptPath;
	if (!(ptPath == NULL)) {
		return D2CommonPathGetRoom(ptPath); }
	return 0;
}

void __stdcall UnitSetTarget(PTUNIT ptUnit, HUNIT hTarget)
{
#line 2303
	D2ASSERT(ptUnit);
#line 2304
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER) ||
		(ptUnit->eType == UNIT_MISSILE));
	D2CommonPathSetTarget(ptUnit->ptPath, hTarget);
}

DWORD UNITSTHIS::UnitGetTargetType(PTUNIT ptUnit)
{
	DWORD dwType;
	DWORD dwId;

#line 2316
	D2ASSERT(ptUnit);
#line 2317
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER) ||
		(ptUnit->eType == UNIT_MISSILE));
	D2CommonPathGetTargetSnapshot(ptUnit->ptPath, &dwType, &dwId);
	return dwType;
}

DWORD UNITSTHIS::UnitGetTargetId(PTUNIT ptUnit)
{
	DWORD dwType;
	DWORD dwId;

#line 2333
	D2ASSERT(ptUnit);
#line 2334
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER) ||
		(ptUnit->eType == UNIT_MISSILE));
	D2CommonPathGetTargetSnapshot(ptUnit->ptPath, &dwType, &dwId);
	return dwId;
}

void __stdcall UnitSetTargetStrict(PTUNIT ptUnit, HUNIT hTarget)
{
#line 2351
	D2ASSERT(ptUnit);
#line 2353
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER));
	D2CommonPathSetTarget(ptUnit->ptPath, hTarget);
}

PTUNITLOOKUPREC __stdcall UnitGetLookupBytes(DWORD dwArg1Unused, DWORD dwIndex, DWORD *pdwWalkVelocity, DWORD *pdwRunVelocity)
{
	PTUNITLOOKUPREC ptRec;

	ptRec = (PTUNITLOOKUPREC)D2CommonDataTblsGetCharStats(dwIndex);
	*pdwWalkVelocity = ptRec->WalkVelocity;
	*pdwRunVelocity = ptRec->RunVelocity;
	return ptRec;
}

PTANIMDATAREC __stdcall UnitSetAnimRecord(PTUNIT ptUnit, DWORD eType, DWORD nClass, DWORD nMode)
{
	PTANIMDATAREC ptRec;

#line 2427
	D2ASSERT(ptUnit);
	ptRec = AnimTblsFindSequence((DWORD)ptUnit, nClass, nMode, eType, ptUnit->ptInventory);
	ptUnit->ptAnimRecord = (BYTE *)ptRec;
	return ptRec;
}

static __inline void UnitMakeRunSpeedList(PTUNIT ptUnit, DWORD dwClass)
{
	DWORD dwStatList;
	PTUNITLOOKUPREC ptRec;
	int nWalk;

	dwStatList = D2CommonStatsAllocList(ptUnit->dwMemPool, 4, 0, ptUnit->eType, ptUnit->dwId);
	ptRec = (PTUNITLOOKUPREC)D2CommonDataTblsGetCharStats(dwClass);
	nWalk = ptRec->WalkVelocity;
	if (nWalk == 0)
		return;
	D2CommonStatsListSetValueA(dwStatList, 67, ptRec->RunVelocity * 100 / nWalk - 100);
	D2CommonStatsUnitLinkList(ptUnit, dwStatList);
}

static BOOL UnitTypeHoldsTwo(DWORD eType, int nClass)
{
	switch (eType)
	{
	case UNIT_PLAYER:
		switch (nClass)
		{
		case 4:
		case 6:
			return TRUE;
		}
		return FALSE;
	case UNIT_MONSTER:
		if (nClass >= 417 && nClass <= 418)
			return TRUE;
		return FALSE;
	}
	return FALSE;
}

static __inline DWORD UnitRollBelow(DWORD *ptSeed, DWORD dwRange)
{
	return dwRange ? D2CommonSeedRand(ptSeed, dwRange) : 0;
}

static __inline void UnitInitObjectAnim(PTUNIT ptUnit, int nNewMode)
{
	PTOBJECTCLASSINFO ptObjInfo;
	DWORD dwDelta;
	DWORD dwRand;

#line 2509
	D2ASSERT(nNewMode < NUM_OBJECTMODES);
	ptObjInfo = (PTOBJECTCLASSINFO)D2CommonObjTblsGetObject(ptUnit->dwClassId);
	ptUnit->nAnimLength = (&ptObjInfo->FrameCnt0)[nNewMode];
	dwDelta = ptObjInfo->FrameDelta[nNewMode];
	ptUnit->nAnimPos = (DWORD)ptObjInfo->Start[nNewMode] << 8;
	if (ptObjInfo->Sync)
	{
		ptUnit->nAnimRate = dwDelta;
		return;
	}
	dwRand = UnitRollBelow(&ptUnit->tSeed, dwDelta >> 3);
	ptUnit->nAnimRate = dwRand - (dwDelta >> 4) + dwDelta;
}

static __inline void UnitStartAnimSequence(PTUNIT ptUnit)
{
	DWORD dwOut1;
	DWORD dwOut2;
	DWORD dwOut3;
	DWORD dwOut4;

	ptUnit->hAnimSequence = (void *)D2CommonOverlayTblsGetAnimSequence(ptUnit);
#line 2828
	D2ASSERT(ptUnit->hAnimSequence);
	ptUnit->nSeqLength = D2CommonSequenceGetLengthFixed(ptUnit);
	ptUnit->nSeqPos = 0;
	ptUnit->nSeqRate = 256;
	ptUnit->nAnimLength = D2CommonSequenceGetFrameCount(ptUnit) << 8;
	D2CommonTokTblsGetFrameData(ptUnit->hAnimSequence, ptUnit->nSeqPos, 0, &dwOut1, &dwOut2, &dwOut3, &dwOut4);
	ptUnit->dwSeqMode = dwOut1;
	ptUnit->nAnimPos = dwOut2 << 8;
	ptUnit->bAnimEvent = (BYTE)dwOut4;
	ptUnit->dwFlags0 |= 16384;
}

BOOL __stdcall UnitInitModeAnim(PTUNIT ptUnit)
{
	DWORD dwType;
	DWORD dwClass;
	int nNewMode;
	PTMISSILETBLREC ptMissileRec;

#line 2454
	D2ASSERT(ptUnit);
	ptUnit->bAnimEvent = 0;
	ptUnit->nAnimPos = D2CommonUnitGetWClassModeValue(ptUnit) << 8;
	dwType = ptUnit->eType;
	nNewMode = (int)ptUnit->dwMode;
	dwClass = ptUnit->dwClassId;
	D2CommonSkillsClearFlagIfMatched(ptUnit, &dwType, &dwClass, &nNewMode);
	switch (dwType)
	{
	case UNIT_PLAYER:
		if (nNewMode == 3 || nNewMode == 19)
			UnitMakeRunSpeedList(ptUnit, dwClass);
		if (nNewMode == 18)
		{
			UnitStartAnimSequence(ptUnit);
			D2CommonUnitUpdateAnimRate(ptUnit);
			break;
		}
		ptUnit->hAnimSequence = NULL;
		D2CommonUnitUpdateAnimRate(ptUnit);
		ptUnit->nAnimLength = ((PTUNITSEQREC)ptUnit->ptAnimRecord)->dwFrames << 8;
		break;
	case UNIT_MONSTER:
		if (D2CommonStatsUnitTestMatchState(ptUnit) && ptUnit->eType == UNIT_PLAYER)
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
			D2CommonUnitUpdateAnimRate(ptUnit);
			break;
		}
		D2CommonUnitUpdateAnimRate(ptUnit);
		ptUnit->hAnimSequence = NULL;
		ptUnit->nAnimLength = ((PTUNITSEQREC)ptUnit->ptAnimRecord)->dwFrames << 8;
		break;
	case UNIT_OBJECT:
		UnitInitObjectAnim(ptUnit, nNewMode);
		break;
	case UNIT_ITEM:
		switch (nNewMode)
		{
		case 3:
			ptUnit->nAnimRate = 0;
			ptUnit->nAnimLength = 4352;
			ptUnit->nAnimPos = 4096;
			break;
		case 5:
			ptUnit->nAnimRate = 256;
			ptUnit->nAnimLength = 4352;
			break;
		}
		break;
	case UNIT_MISSILE:
		ptMissileRec = (PTMISSILETBLREC)D2CommonMissileTblsGetMissile(ptUnit->dwClassId);
		ptUnit->nAnimRate = 256;
		ptUnit->nAnimLength = (DWORD)ptMissileRec->AnimLen << 8;
		break;
	}
	return TRUE;
}

BOOL __stdcall UnitSetMode(PTUNIT ptUnit, DWORD dwNewMode)
{
#line 2595
	D2ASSERT(ptUnit);
#line 2596
	D2ASSERT(ptUnit->eType != UNIT_ROOMTILE);
	if (ptUnit->dwMode != dwNewMode)
	{
		D2CommonUnitRoomAddToChangedList(ptUnit);
		ptUnit->dwFlags0 |= 1;
		ptUnit->dwMode = dwNewMode;
		D2CommonStatsUnitFreeStateLists(ptUnit);
		D2CommonUnitInitModeAnim(ptUnit);
		return TRUE;
	}
	if (ptUnit->eType != UNIT_MONSTER || ptUnit->dwMode != 1)
	{
		D2CommonUnitRoomAddToChangedList(ptUnit);
		ptUnit->dwFlags0 |= 1;
	}
	return FALSE;
}

DWORD __stdcall UnitGetRoomChanged(PTUNIT ptUnit)
{
#line 2634
	D2ASSERT(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
		return ptUnit->ptPath->field_20;
	}
	return D2CommonPathTestLeftRoom(ptUnit->ptPath);
}

void __stdcall UnitSetRoomChanged(PTUNIT ptUnit, DWORD dwValue)
{
#line 2652
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		ptUnit->ptPath->field_20 = dwValue;
		return;
	}
	D2CommonPathSetLeftRoom(ptUnit->ptPath, dwValue);
}

void __stdcall UnitSetChanged(HUNIT hUnit, DWORD fEnable)
{
	DWORD dwFlags;
	BOOL fPlayer = FALSE;

	if (fEnable)
	{
		D2CommonUnitRoomAddToChangedList(hUnit);
		dwFlags = hUnit->dwFlags | 1;
		hUnit->dwFlags = dwFlags;
		if (hUnit->eType == UNIT_PLAYER)
			fPlayer = TRUE;
	}
	else
	{
		hUnit->dwFlags &= 0xFFFFFFFEu;
	}
	if (fPlayer)
		hUnit->dwFlags = dwFlags | 2;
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

int __stdcall UnitGetInvRecordIndex(HUNIT hUnit, BYTE bPage, BOOL fBigCube)
{
	DWORD i;
	DWORD nCount;
	DWORD dwClass;
	int nRecord;

#line 2701
	D2ASSERT(hUnit);
	nRecord = -1;
	switch (hUnit->eType)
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
		dwClass = hUnit->dwClassId;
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
		switch (hUnit->dwClassId)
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
#line 2736

DWORD __stdcall UnitTakeLight(PTUNIT ptUnit)
{
	DWORD dwOld;

#line 2763
	D2ASSERT(ptUnit);
	dwOld = ptUnit->field_84;
	ptUnit->field_84 = 0;
	return dwOld;
}

DWORD __stdcall UnitGetAnimMode(PTUNIT ptUnit)
{
#line 2775
	D2ASSERT(ptUnit);
	if ((ptUnit->eType == UNIT_PLAYER || ptUnit->eType == UNIT_MONSTER) && ptUnit->hAnimSequence != NULL)
		return ptUnit->dwSeqMode;
	return ptUnit->dwMode;
}

void __stdcall UnitSetAnimMode(PTUNIT ptUnit, DWORD dwValue)
{
#line 2791
	D2ASSERT(ptUnit);
	if ((ptUnit->eType == UNIT_PLAYER || ptUnit->eType == UNIT_MONSTER) && ptUnit->hAnimSequence != NULL)
	{
		ptUnit->dwSeqMode = dwValue;
		return;
	}
	ptUnit->dwMode = dwValue;
}

void __stdcall UnitInitAnimState(PTUNIT ptUnit)
{
#line 2825
	D2ASSERT(ptUnit);
	UnitStartAnimSequence(ptUnit);
}

void __stdcall UnitSetAnimSequencePos(PTUNIT ptUnit, DWORD dwFrame)
{
#line 2843
	D2ASSERT(ptUnit);
	ptUnit->nSeqPos = (ptUnit->nSeqPos & 255) + (dwFrame << 8);
}

void __stdcall UnitSetAnimEventFlagByte(PTUNIT ptUnit, int nIndex);

void __stdcall UnitStepAnimState(PTUNIT ptUnit)
{
	void *hAnimSequence;

	hAnimSequence = ptUnit->hAnimSequence;
	ptUnit->bAnimEvent = 0;
	if (hAnimSequence != NULL)
	{
		DWORD dwOldFrame;
		DWORD dwOldPos;
		DWORD dwOut1;
		DWORD dwOut2;
		DWORD dwOut3;
		DWORD dwOut4;

		ptUnit->dwFlags0 &= 0xFFFFBFFF;
		dwOldPos = ptUnit->nSeqPos;
		ptUnit->nSeqPos += ptUnit->nSeqRate;
		if ((int)ptUnit->nSeqPos >= (int)ptUnit->nSeqLength)
			ptUnit->nSeqPos -= ptUnit->nSeqLength;
		ptUnit->nAnimLength -= ptUnit->nSeqRate;
		dwOldFrame = ptUnit->dwSeqMode;
		D2CommonTokTblsGetFrameData(hAnimSequence, ptUnit->nSeqPos, dwOldPos, &dwOut1, &dwOut2, &dwOut3, &dwOut4);
		ptUnit->dwSeqMode = dwOut1;
		ptUnit->nAnimPos = dwOut2 << 8;
		ptUnit->bAnimEvent = (BYTE)dwOut4;
		if (dwOut1 != dwOldFrame)
			ptUnit->dwFlags0 |= 16384;
		return;
	}
	{
		int nStart;
		DWORD dwAccum;
		DWORD dwLimit;
		int nUpper;
		int i;

		if ((int)ptUnit->nAnimRate >= 256)
			nStart = ((int)ptUnit->nAnimPos >> 8) + 1;
		else
			nStart = (int)ptUnit->nAnimPos >> 8;
		dwLimit = ptUnit->nAnimLength;
		dwAccum = ptUnit->nAnimPos + ptUnit->nAnimRate;
		ptUnit->nAnimPos = dwAccum;
		while ((int)dwAccum >= (int)dwLimit)
		{
			nUpper = (int)dwLimit >> 8;
			for (i = nStart; i < nUpper; i++)
				UnitSetAnimEventFlagByte(ptUnit, i);
			ptUnit->nAnimPos -= dwLimit;
			nStart = 0;
			ptUnit->nAnimPos += D2CommonUnitGetWClassModeValue(ptUnit) << 8;
			dwAccum = ptUnit->nAnimPos;
			dwLimit = ptUnit->nAnimLength;
		}
		nUpper = (int)ptUnit->nAnimPos >> 8;
		for (i = nStart; i <= nUpper; i++)
			UnitSetAnimEventFlagByte(ptUnit, i);
	}
}

void __stdcall UnitStepAnimPos(PTUNIT ptUnit)
{
	ptUnit->nAnimPos += ptUnit->nAnimRate;
	if ((int)ptUnit->nAnimPos >= (int)ptUnit->nAnimLength)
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

struct UNITSPEEDSTATS
{
	int		eKind;
	int		nLimit;
	DWORD	adwStats[3];
};
typedef struct UNITSPEEDSTATS UNITSPEEDSTATS;

struct UNITMODEANIMTABLES
{
	UNITMODEANIMREC	atPlayer[20];
	UNITMODEANIMREC	atMonster[16];
	UNITMODEANIMREC	atNewMonster[16];
	UNITSPEEDSTATS	atStats[5];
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
	{
		{ 1, 120, { 92, 93, 94 } },
		{ 1, 120, { 98, 99, 100 } },
		{ 1, 120, { 104, 105, 106 } },
		{ 1, 120, { 101, 102, 103 } },
		{ 1, 150, { 95, 96, 97 } },
	},
};

#define sgtPlayerModeAnim	(sgtModeAnimTables.atPlayer)

extern const UNITMODEANIMREC * UnitGetMonsterModeAnim(int nClass, DWORD nMode);   __inline const UNITMODEANIMREC * UnitGetMonsterModeAnim(int nClass, DWORD nMode)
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

static __inline int UnitSumStats(PTUNIT ptUnit, int nIndex)
{
	int nSum;
	DWORD i;

	nSum = 0;
	for (i = 0; i < 3; i++)
	{
		nSum += (int)D2CommonStatsGetTotalValue(ptUnit, sgtModeAnimTables.atStats[nIndex].adwStats[i]);
	}
	switch (sgtModeAnimTables.atStats[nIndex].eKind)
	{
	case 1:
		if (nSum != 0)
		{
			nSum = nSum * sgtModeAnimTables.atStats[nIndex].nLimit / (nSum + sgtModeAnimTables.atStats[nIndex].nLimit);
		}
		break;
	}
	return nSum;
}

static __inline int UnitGetModeSpeedBase(DWORD eTOU, DWORD nClass, DWORD nMode)
{
	PTMONSTATS ptMonStats;

	switch (eTOU)
	{
	case UNIT_PLAYER:
		return nMode == 3 ? 101 : 213;
	case UNIT_MONSTER:
		ptMonStats = (PTMONSTATS)D2CommonMonsterTblsGetStats(nClass);
		if (nMode != 15)
			return ptMonStats->nWalkAnimRate;
		return ptMonStats->nRunAnimRate;
	}
	return 0;
}

static __inline int UnitGetClassVelocity(DWORD eTOU, DWORD nClass)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		return ((PTUNITLOOKUPREC)D2CommonDataTblsGetCharStats(nClass))->WalkVelocity << 8;
	case UNIT_MONSTER:
		return ((PTMONSTATS)D2CommonMonsterTblsGetStats(nClass))->nVelocity << 8;
	}
	return 0;
}

static __inline BOOL UnitTestModeMoving(PTUNIT ptUnit, DWORD eTOU, int nClass, DWORD nMode)
{
	const UNITMODEANIMREC *ptRec;
	PTSKILL ptSkill;
	DWORD dwFlags;

	switch (eTOU)
	{
	case UNIT_PLAYER:
		ptRec = &sgtPlayerModeAnim[nMode];
		break;
	case UNIT_MONSTER:
		if (((PTMONSTATS)D2CommonMonsterTblsGetStats(nClass))->bIsNPC)
		{
			switch (nMode)
			{
			case 2:
			case 15:
				return TRUE;
			}
			return FALSE;
		}
		ptRec = UnitGetMonsterModeAnim(nClass, nMode);
		break;
	default:
#line 3129
		D2ASSERT((eTOU == UNIT_PLAYER) || (eTOU == UNIT_MONSTER));
		return FALSE;
	}
	if (ptRec->field_04)
		return TRUE;
	if (!ptRec->field_00)
		return FALSE;
	ptSkill = SkillsHeadGetThirdCached(ptUnit->field_c8);
	if (ptSkill == NULL)
		return FALSE;
	dwFlags = D2CommonSkillsGetNodeFlags(ptSkill);
	if (!(dwFlags & 1))
		return FALSE;
	if (!(dwFlags & 4096)) {
		return TRUE; }
	return FALSE;
}

static __inline BOOL UnitTestModeAttacking(PTUNIT ptUnit, DWORD eTOU, int nClass, DWORD nMode)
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
#line 3158
		D2ASSERT((eTOU == UNIT_PLAYER) || (eTOU == UNIT_MONSTER));
		return FALSE;
	}
	if (ptRec->field_0c)
		return TRUE;
	if (!ptRec->field_08)
		return FALSE;
	ptSkill = (PTSKILL)D2CommonUnitGetSkillThirdCached(ptUnit);
	if (ptSkill == NULL)
		return FALSE;
#line 3168
	if (!((PTSKILLSTXT)D2CommonDataTblsGetSkill(SkillsGetNodeType(ptSkill)))->UseAttackRate)
		return FALSE;
	return TRUE;
}

static __inline BOOL UnitTestModeCasting(DWORD eTOU, DWORD nMode)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		if (nMode == 10)
			return TRUE;
		break;
	case UNIT_MONSTER:
		if (nMode == 7)
			return TRUE;
		break;
	}
	return FALSE;
}

static __inline BOOL UnitTestModeBlocking(DWORD eTOU, DWORD nMode)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		if (nMode == 9)
			return TRUE;
		break;
	case UNIT_MONSTER:
		if (nMode == 6)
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
		if (nMode == 4)
			return TRUE;
		break;
	case UNIT_MONSTER:
		if (nMode == 3)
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
		if (nMode == 19)
			return TRUE;
		break;
	case UNIT_MONSTER:
		if (nMode == 13)
			return TRUE;
		break;
	}
	return FALSE;
}

extern "C" DWORD __stdcall D2CommonOrdinal11109(DWORD);
#define D2CommonUnitIsBarbarian(hUnit) \
	((BOOL)D2CommonOrdinal11109((DWORD)(hUnit)))
static __inline void UnitSwapPrimaryWeapon(HUNIT hUnit, BOOL fSequence);
void __stdcall UnitApplyEquipStatSwap(HUNIT hUnit, BOOL fSequence);
HUNIT __stdcall UnitGetActiveWeapon(HUNIT hUnit, BOOL fSequence);
int __stdcall SkillsAdjustAttackRateToForm(HUNIT hUnit);

static __inline DWORD UnitReadType(PTUNIT ptUnit)
{
	return ptUnit->eType;
}

static __inline DWORD UnitReadClassId(PTUNIT ptUnit)
{
	return ptUnit->dwClassId;
}

static __inline DWORD UnitReadMode(PTUNIT ptUnit)
{
	return ptUnit->dwMode;
}

void __stdcall UnitUpdateAnimRate(PTUNIT ptUnit)
{
	DWORD eTOU;
	DWORD nClass;
	DWORD nMode;
	PTANIMDATAREC ptAnim;
	int nAttackStat, nAttackRate;
	int nRate;
	DWORD dwInventory;
	HUNIT hRight;
	HUNIT hLeft;
	DWORD dwSpeed;

	eTOU = UnitReadType(ptUnit);
	nClass = UnitReadClassId(ptUnit);
	nMode = UnitReadMode(ptUnit);
	if (eTOU == UNIT_ITEM)
		return;
	D2CommonSkillsClearFlagIfMatched(ptUnit, &eTOU, &nClass, &nMode);
	ptAnim = UnitSetAnimRecord(ptUnit, eTOU, nClass, nMode);

	if (UnitTestModeCasting(eTOU, nMode))
	{
		int nCastStat, nCastRate;

		nCastStat = UnitSumStats(ptUnit, 2);
		nCastRate = nCastStat + 100;
		if (nCastRate > 175)
			nCastRate = 175;
		ptUnit->nAnimRate = (nCastRate * ptAnim->dwSpeed) / 100;
		return;
	}
	if (UnitTestModeBlocking(eTOU, nMode))
	{
		int nBlockStat, nBlockRate;

		nBlockStat = UnitSumStats(ptUnit, 3);
		nBlockRate = 50;
		if (D2CommonStatsGetState(ptUnit, 101))
			nBlockRate = 100;
		nBlockStat += nBlockRate;
		nBlockRate = (int)((nBlockStat * ptAnim->dwSpeed) / 100);
		if (nBlockRate < 1)
			nBlockRate = 1;
		ptUnit->nAnimRate = (DWORD)nBlockRate;
		return;
	}
	if (UnitTestModeHit(eTOU, nMode))
	{
		int nHitStat, nHitRate;

		nHitStat = UnitSumStats(ptUnit, 1);
		nHitRate = nHitStat + 50;
		ptUnit->nAnimRate = (nHitRate * ptAnim->dwSpeed) / 100;
		return;
	}
	if (UnitTestModeKnocked(eTOU, nMode))
	{
		int nKnockRate;

		nKnockRate = UnitGetModeSpeedBase(eTOU, nClass, nMode);
		ptUnit->nAnimRate = (DWORD)nKnockRate;
		D2CommonPathSetVelocity(ptUnit->ptPath, 4096);
		return;
	}
	if (UnitTestModeMoving(ptUnit, eTOU, nClass, nMode))
	{
		int nMoveStat, nVelocity;

		nMoveStat = UnitSumStats(ptUnit, 4);
		nVelocity = nMoveStat + D2CommonStatsUnitGetValue(ptUnit, 67);
		if (nVelocity < 25)
			nVelocity = 25;
		ptUnit->nAnimRate = (DWORD)(UnitGetModeSpeedBase(eTOU, nClass, nMode) * nVelocity / 100);
		D2CommonPathSetVelocity(ptUnit->ptPath, UnitGetClassVelocity(eTOU, nClass) * nVelocity / 100);
		return;
	}
	if (UnitTestModeAttacking(ptUnit, eTOU, nClass, nMode))
	{
		if (D2CommonUnitIsBarbarian(ptUnit))
			UnitSwapPrimaryWeapon(ptUnit, TRUE);
		nAttackStat = UnitSumStats(ptUnit, 0);
		nAttackRate = D2CommonStatsUnitGetValue(ptUnit, 68) + nAttackStat;
		if (D2CommonUnitIsBarbarian(ptUnit))
		{
			dwInventory = ptUnit->ptInventory;
			hRight = (HUNIT)D2CommonINVENTORYGetLocSlot(dwInventory, 4);
			if (!D2CommonITEMSTestEffectsActive(hRight))
				hRight = NULL;
			hLeft = (HUNIT)D2CommonINVENTORYGetLocSlot(dwInventory, 5);
			if (!D2CommonITEMSTestEffectsActive(hLeft))
				hLeft = NULL;
			if (ITEMSIsA(hRight, 45) && ITEMSIsA(hLeft, 45))
			{
				int nRightRate;

				nRightRate = D2CommonStatsUnitGetValue(hRight, 68);
				nAttackRate += (nRightRate + D2CommonStatsUnitGetValue(hLeft, 68)) / 2 - nRightRate;
			}
		}
		if (ptUnit->eType == UNIT_PLAYER && ptUnit->dwMode == 18)
			nAttackRate -= 30;
		if (nAttackRate < 15)
			nAttackRate = 15;
		else if (nAttackRate > 175)
			nAttackRate = 175;
		dwSpeed = 0;
		if (D2CommonStatsGetState(ptUnit, 139) || D2CommonStatsGetState(ptUnit, 140))
			dwSpeed = SkillsAdjustAttackRateToForm(ptUnit);
		if (dwSpeed == 0)
			dwSpeed = ptAnim->dwSpeed;
		ptUnit->nAnimRate = (dwSpeed * nAttackRate) / 100;
		ptUnit->nSeqRate = ptUnit->nAnimRate;
		UnitApplyEquipStatSwap(ptUnit, TRUE);
		return;
	}
	if (UnitGetModeFixedRate(ptUnit, eTOU, nClass, nMode))
	{
		ptUnit->nAnimRate = ptAnim->dwSpeed;
		return;
	}
	nRate = D2CommonStatsUnitGetValue(ptUnit, 69);
	if (nRate < 15)
		nRate = 15;
	else if (nRate > 175)
		nRate = 175;
	ptUnit->nAnimRate = (ptAnim->dwSpeed * nRate) / 100;
}

#define StatsUnitIsDisguised(hUnit)	D2CommonStatsUnitTestMatchState(hUnit)

void __stdcall UnitSetMissileAnimRate(HUNIT hUnit, DWORD dwValue)
{
#line 3464
	D2ASSERT(UnitGetType (hUnit) == UNIT_MISSILE || StatsUnitIsDisguised (hUnit));
	hUnit->nAnimRate = dwValue;
}

BOOL __stdcall UnitTestAnimComplete(PTUNIT ptUnit)
{
#line 3482
	D2ASSERT(ptUnit);
	if (ptUnit->hAnimSequence != NULL)
		return ptUnit->nAnimLength <= 0;
	return (int)(ptUnit->nAnimRate + ptUnit->nAnimPos) >= (int)ptUnit->nAnimLength;
}

void __stdcall UnitGetAnimFrameAndCount(PTUNIT ptUnit, DWORD *pdwFrame, DWORD *pdwCount)
{
#line 3496
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT) {
		*pdwFrame = (DWORD)((int)ptUnit->nAnimPos >> 8);
		*pdwCount = (&((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->FrameCnt0)[ptUnit->dwMode];
	} else {
		*pdwFrame = (DWORD)((int)ptUnit->nAnimPos >> 8);
		*pdwCount = (DWORD)((int)ptUnit->nAnimLength >> 8);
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
	if (hUnit->eType == UNIT_OBJECT)
	{
		*pdwPos = hUnit->nAnimPos;
		*pdwLength = (&((PTOBJECTUNITDATA)hUnit->uTypeData)->ptClassInfo->FrameCnt0)[hUnit->dwMode];
	}
	else
	{
		*pdwPos = hUnit->nAnimPos;
		*pdwLength = hUnit->nAnimLength;
	}
}

void __stdcall UnitSetAnimEventFlagByte(PTUNIT ptUnit, int nIndex)
{
	PBYTE pRec;

#line 3534
	D2ASSERT(ptUnit);
	pRec = ptUnit->ptAnimRecord;
	if (nIndex < MAX_FRAMES)
	{
		if (pRec[16 + nIndex] == 1)
			ptUnit->bAnimEvent = 1;
		if (pRec[16 + nIndex] == 2)
			ptUnit->bAnimEvent = 2;
		if (pRec[16 + nIndex] == 3)
			ptUnit->bAnimEvent = 3;
		if (pRec[16 + nIndex] == 4)
			ptUnit->bAnimEvent = 4;
	}
}

DWORD __stdcall UnitGetAnimFrameByte(PTUNIT ptUnit, int nFrame)
{
	void *hAnimSequence;
	DWORD dwOut1;
	DWORD dwOut2;
	DWORD dwOut3;
	DWORD dwOut4;
	BOOL fAttack;

#line 3549
	D2ASSERT(ptUnit);
	if (nFrame >= MAX_FRAMES)
		return 0;
	fAttack = FALSE;
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		if (ptUnit->dwMode == 18)
			fAttack = TRUE;
	case UNIT_MONSTER:
		if (ptUnit->dwMode == 14)
			fAttack = TRUE;
	}
	if (fAttack)
	{
		hAnimSequence = (void *)D2CommonOverlayTblsGetAnimSequence(ptUnit);
		D2CommonTokTblsGetFrameData(hAnimSequence, nFrame << 8, nFrame << 8, &dwOut1, &dwOut2, &dwOut3, &dwOut4);
		return dwOut4;
	}
	return ptUnit->ptAnimRecord[16 + nFrame];
}

DWORD __stdcall UnitTestObjectHasCollision(HUNIT hUnit)
{
	if (!(hUnit->eType != UNIT_OBJECT)) {
		return (&((PTOBJECTUNITDATA)hUnit->uTypeData)->ptClassInfo->HasCollision0)[hUnit->dwMode]; }
	return 1;
}

PTSKILL __stdcall UnitFindSkillByType(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLTYPEINFO ptTable;
	PTSKILL ptSkill;

	ptTable = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
#line 3596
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
#line 3617
	D2ASSERT(ptUnit);
	if (!(ptUnit->eType != UNIT_OBJECT)) {
		return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->IsDoor; }
	return 0;
}

BOOL __fastcall UnitDoorOpensAlongY(HUNIT ptUnit)
{
#line 3631
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->Orientation == 1;
}

DWORD __stdcall UnitTestObjectSubclassBitZero(HUNIT hUnit)
{
	if (!(hUnit->eType != UNIT_OBJECT)) {
		if (((PTOBJECTUNITDATA)hUnit->uTypeData)->ptClassInfo->SubClass & 1)
			return 1; }
	return 0;
}

DWORD __stdcall UnitGetObjectClassInfoPtr(PTUNIT ptUnit)
{
#line 3661
	D2ASSERT(ptUnit);
	if (!(ptUnit->eType != UNIT_OBJECT))
		return (DWORD)((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo;
#line 3668
	D2FATAL(NULL);

	return (DWORD)((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo;
}

DWORD __stdcall UnitGetObjectShrine(PTUNIT ptUnit)
{
#line 3679
	D2ASSERT(ptUnit);
	if (!(ptUnit->eType != UNIT_OBJECT))
		return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->dwShrineData;
#line 3686
	D2FATAL(NULL);

	return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->dwShrineData;
}

void __stdcall UnitSetObjectShrine(PTUNIT ptUnit, DWORD dwValue)
{
#line 3697
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT)
	{
		((PTOBJECTUNITDATA)ptUnit->uTypeData)->dwShrineData = dwValue;
		return;
	}
#line 3704
	D2FATAL(NULL);
}

void __stdcall UnitPathSetExtra(HUNIT hUnit, DWORD dwX, DWORD dwY)
{
	PTPATH hPath;

	hPath = hUnit->ptPath;
#line 3714
	D2ASSERT(hPath);
	D2CommonPathTurnToSquare(hPath, dwX, dwY, 0);
}

DWORD __stdcall UnitSyncPosition(HUNIT hUnit)
{
	PTPATH ptPath;
	DWORD dwX1;
	DWORD dwY1;
	DWORD dwCachedX;
	DWORD dwCachedY;
	DWORD dwX2;
	DWORD dwY2;

#line 3724
	D2ASSERT(hUnit);

	if (hUnit->eType == UNIT_OBJECT || ((int)hUnit->eType > UNIT_MISSILE && (int)hUnit->eType <= UNIT_ROOMTILE))
		dwX1 = hUnit->ptPath->tRoomTileCoord.dwX;
	else
	{
		ptPath = hUnit->ptPath;
		dwX1 = (ptPath != NULL) ? D2CommonPathGetGameX(ptPath) : 0;
	}
	if (D2CommonPathGetTargetXRaw((DWORD)hUnit->ptPath) == dwX1)
	{
		if (hUnit->eType == UNIT_OBJECT || ((int)hUnit->eType > UNIT_MISSILE && (int)hUnit->eType <= UNIT_ROOMTILE))
			dwY1 = hUnit->ptPath->tRoomTileCoord.dwY;
		else
		{
			ptPath = hUnit->ptPath;
			dwY1 = (ptPath != NULL) ? D2CommonPathGetGameY(ptPath) : 0;
		}
		if (D2CommonPathGetTargetYRaw((DWORD)hUnit->ptPath) == dwY1)
			return D2CommonPathGetTargetFacingRaw((DWORD)hUnit->ptPath);
	}

	dwCachedY = D2CommonPathGetTargetYRaw((DWORD)hUnit->ptPath);
	dwCachedX = D2CommonPathGetTargetXRaw((DWORD)hUnit->ptPath);

	if (hUnit->eType == UNIT_OBJECT || ((int)hUnit->eType > UNIT_MISSILE && (int)hUnit->eType <= UNIT_ROOMTILE))
		dwX2 = hUnit->ptPath->tRoomTileCoord.dwX;
	else
	{
		ptPath = hUnit->ptPath;
		dwX2 = (ptPath != NULL) ? D2CommonPathGetGameX(ptPath) : 0;
	}

	if (hUnit->eType == UNIT_OBJECT || ((int)hUnit->eType > UNIT_MISSILE && (int)hUnit->eType <= UNIT_ROOMTILE))
		dwY2 = hUnit->ptPath->tRoomTileCoord.dwY;
	else
	{
		ptPath = hUnit->ptPath;
		dwY2 = (ptPath != NULL) ? D2CommonPathGetGameY(ptPath) : 0;
	}

	return D2CommonStepGetSquareDirection(dwX2, dwY2, dwCachedX, dwCachedY);
}

void __stdcall UnitSetLinkedUnitIds(PTUNIT ptUnit, DWORD dwB4, DWORD dwB8)
{
#line 3737
	D2ASSERT(ptUnit);
	ptUnit->dwLinkedUnitType = dwB4;
	ptUnit->dwLinkedUnitId = dwB8;
	if (ptUnit->ptStats != NULL)
		D2CommonStatsUnitSetActiveStateBit(ptUnit, 98, 1);
	ptUnit->dwFlags |= 1024;
}

void __stdcall UnitSetLinkedUnit(PTUNIT ptUnit, DWORD *pdwPair)
{
#line 3752
	D2ASSERT(ptUnit);
	if (pdwPair != NULL)
	{
		ptUnit->dwLinkedUnitType = pdwPair[0];
		ptUnit->dwLinkedUnitId = pdwPair[2];
		if (ptUnit->ptStats != NULL)
			D2CommonStatsUnitSetActiveStateBit(ptUnit, 98, 1);
		ptUnit->dwFlags |= 1024;
	}
	else
	{
		ptUnit->dwLinkedUnitType = 0;
		ptUnit->dwLinkedUnitId = 0;
		if (ptUnit->ptStats != NULL)
			D2CommonStatsUnitSetActiveStateBit(ptUnit, 98, 0);
		ptUnit->dwFlags &= 0xFFFFFBFF;
	}
}

void __stdcall UnitSetSecondLinkedUnit(PTUNIT ptUnit, DWORD *pdwPair)
{
#line 3775
	D2ASSERT(ptUnit);
	if (pdwPair != NULL)
	{
		ptUnit->dwLastAttackerType = pdwPair[0];
		ptUnit->dwLastAttackerId = pdwPair[2];
		ptUnit->dwFlags |= 131072;
	}
	else
	{
		ptUnit->dwLastAttackerType = 0;
		ptUnit->dwLastAttackerId = 0;
		ptUnit->dwFlags &= 0xFFFDFFFF;
	}
}

DWORD __stdcall UnitSetPositionExtra(PTUNIT ptUnit, DWORD dwTargetX, DWORD dwTargetY)
{
	PTPATH ptPath;
	DWORD dwX;
	DWORD dwY;

#line 1795
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		dwX = ptUnit->ptPath->tRoomTileCoord.dwX;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		dwX = (ptPath != NULL) ? D2CommonPathGetGameX(ptPath) : 0;
	}
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		dwY = ptUnit->ptPath->tRoomTileCoord.dwY;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		dwY = (ptPath != NULL) ? D2CommonPathGetGameY(ptPath) : 0;
	}
	return D2CommonStepGetSquareDirection(dwX, dwY, dwTargetX, dwTargetY);
}

void __stdcall UnitAddAnimOverlay(PTUNIT ptUnit, DWORD eOverlay, int nFrames)
{
	void *pRecord;

	pRecord = (void *)D2CommonStatsFindListByMask(ptUnit, 128);
	if (pRecord == NULL)
	{
		pRecord = (void *)D2CommonStatsAllocList(ptUnit->dwMemPool, 128, pRecord, ptUnit->eType, ptUnit->dwId);
		D2CommonStatsUnitLinkList(ptUnit, pRecord);
	}
	D2CommonStatsUnitSetHasOverlay(ptUnit);
	D2CommonStatsListSetValuePacked(pRecord, 178, eOverlay & 65535, nFrames);
	D2CommonUnitRoomAddToChangedList(ptUnit);
}

DWORD __stdcall UnitGetItemCodeValue(HUNIT hItem)
{
	PTITEMSTXT ptStats;

#line 3833
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMSTXT)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 3838
	D2ASSERT(ptStats);
	return ptStats->belt;
}

int __stdcall UnitCalcLifePercent(HUNIT hUnit)
{
	int nLife;
	int nMaxLife;

	nLife = D2CommonStatsUnitGetValue(hUnit, 6) >> 8;
	nMaxLife = (int)D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
	if (nMaxLife)
		return nLife * 100 / nMaxLife;
	return 0;
}

BOOL __stdcall UnitTestMonsterSoft(HUNIT hUnit)
{
	PTMONSTERTBLREC ptStats;

#line 3884
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	ptStats = (PTMONSTERTBLREC)D2CommonMonsterTblsGetStats(hUnit->dwClassId);
#line 3888
	D2ASSERT(ptStats);
	return ptStats->bSoft != 0;
}

DWORD __stdcall DungeonGetPortalLevelBit(int nLevelId);

void __stdcall UnitCreatePlrInfo(PTUNIT ptUnit)
{
	PTPLRINFO ptPlrInfo;
	int i;

#line 3902
	D2ASSERT(ptUnit);
#line 3904
	D2ASSERTMSG(ptUnit->uTypeData == 0, "ptUnit->uTypeData.ptPlrInfo == NULL");
#line 3905
	ptPlrInfo = (PTPLRINFO)D2ALLOCPOOL(ptUnit->dwMemPool, sizeof(PLRINFO));
	ptUnit->uTypeData = (DWORD)ptPlrInfo;
	for (i = 0; i < (int)(sizeof(PLRINFO) / sizeof(DWORD)); i++)
		((DWORD *)ptPlrInfo)[i] = 0;
	((PTPLRINFO)ptUnit->uTypeData)->szName[0] = 0;
	for (i = 0; i < 3; i++)
	{
		((PTPLRINFO)ptUnit->uTypeData)->apQuestRecords[i] = D2CommonQuestRecordNew(ptUnit->dwMemPool);
		((PTPLRINFO)ptUnit->uTypeData)->apwWaypoints[i]
			= (DWORD)D2CommonWaypointNewHistory(ptUnit->dwMemPool);
	}
	((PTPLRINFO)ptUnit->uTypeData)->dwPortalLevelBits = DungeonGetPortalLevelBit(LEVEL_ACT_1_TOWN);
	((PTPLRINFO)ptUnit->uTypeData)->bBusy = 0;
	D2CommonMonsterKillsLogClearRecord(ptUnit);
}

void __stdcall UnitFreePlrInfo(DWORD dwPool, PTUNIT ptUnit)
{
	int i;

#line 3925
	D2ASSERT(ptUnit);
#line 3927
	D2ASSERTMSG(ptUnit->uTypeData, "ptUnit->uTypeData.ptPlrInfo");
	for (i = 0; i < 3; i++)
	{
		D2CommonQuestRecordFree(dwPool, ((PTPLRINFO)ptUnit->uTypeData)->apQuestRecords[i]);
		D2CommonWaypointFreeHistory(dwPool, ((PTPLRINFO)ptUnit->uTypeData)->apwWaypoints[i]);
	}
#line 3934
	D2FREEPOOL(dwPool, ptUnit->uTypeData);
	ptUnit->uTypeData = 0;
}

void __stdcall UnitSetPlayerName(PTUNIT ptUnit, const char *pszName)
{
#line 3967
	D2ASSERT(ptUnit);
#line 3969
	D2ASSERTMSG(ptUnit->uTypeData, "ptUnit->uTypeData.ptPlrInfo");
#line 3970
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	StormSStrCopy(((PTPLRINFO)ptUnit->uTypeData)->szName, pszName, 2147483647);
}

char * __stdcall UnitGetPlayerName(PTUNIT ptUnit)
{
#line 3981
	D2ASSERT(ptUnit);
#line 3983
	D2ASSERTMSG(ptUnit->uTypeData, "ptUnit->uTypeData.ptPlrInfo");
#line 3984
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	return ((PTPLRINFO)ptUnit->uTypeData)->szName;
}

PTPLRINFO __stdcall UnitGetPlrInfo(PTUNIT ptUnit)
{
#line 3996
	D2ASSERT(ptUnit);
#line 3998
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	return (PTPLRINFO)ptUnit->uTypeData;
}

void __stdcall UnitSetPlayerLevelBits(PTUNIT ptUnit, DWORD dwValue)
{
#line 4007
	D2ASSERT(ptUnit);
#line 4008
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	((PTPLRINFO)ptUnit->uTypeData)->dwPortalLevelBits = dwValue;
}

DWORD __stdcall UnitGetPlayerLevelBits(PTUNIT ptUnit)
{
#line 4017
	D2ASSERT(ptUnit);
#line 4018
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	return ((PTPLRINFO)ptUnit->uTypeData)->dwPortalLevelBits;
}

DWORD __stdcall UnitGetObjectNameOffset(PTUNIT ptUnit)
{
#line 4027
	D2ASSERT(ptUnit);
	if (!(ptUnit->eType != UNIT_OBJECT)) {
		return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->NameOffset; }
	return 0;
}

BYTE __stdcall UnitGetObjectFlags(PTUNIT ptUnit)
{
#line 4044
	D2ASSERT(ptUnit);
#line 4045
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->bFlags;
}

void __stdcall UnitSetObjectFlags(PTUNIT ptUnit, BYTE bValue)
{
#line 4055
	D2ASSERT(ptUnit);
#line 4056
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	((PTOBJECTUNITDATA)ptUnit->uTypeData)->bFlags = bValue;
}

BOOL __stdcall UnitTestObjectFlags(PTUNIT ptUnit, BYTE bMask)
{
#line 4066
	D2ASSERT(ptUnit);
#line 4067
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	return (((PTOBJECTUNITDATA)ptUnit->uTypeData)->bFlags & bMask) != 0;
}

DWORD __stdcall UnitGetOverlayHeightClass(HUNIT hUnit)
{
	PTMONSTERTBLREC ptRec;

	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		return 1;
	case UNIT_MONSTER:
		ptRec = (PTMONSTERTBLREC)D2CommonMonsterTblsGetStats(hUnit->dwClassId);
		return (DWORD)ptRec->OverlayHeight - 1;
	}
	return 0;
}

PTSKILL __fastcall SkillsFindByKey(HUNIT hUnit, DWORD dwKey, int nItemId);
PTSKILL __fastcall SkillsFindByKeyAnyItem(HUNIT hUnit, DWORD dwKey);
int __stdcall StatsUnitCalcArmorClass(HUNIT hUnit);

int __stdcall UnitCalcArmorClassWithBonus(HUNIT hUnit)
{
	int nValue;
	int nPercent;
	DWORD dwInventory;
	PTSKILL ptSkill;
	HUNIT hShield;
	int nSkillLevel;

	if (D2CommonStatsGetState(hUnit, 95))
		return 0;
	nValue = D2CommonStatsUnitGetValue(hUnit, 31);
	nValue += D2CommonStatsUnitGetValue(hUnit, 2) / 4;
	if (D2CommonStatsGetState(hUnit, 101))
	{
		dwInventory = hUnit->ptInventory;
		hShield = NULL;
		ptSkill = SkillsFindByKeyAnyItem(hUnit, 117);
		if (ptSkill != NULL && D2CommonINVENTORYFindShieldInHands(dwInventory, &hShield))
		{
#line 4112
			D2ASSERT(hShield);
			nSkillLevel = D2CommonSkillsCalcNodeLevel(hUnit, ptSkill, 1);
			nValue += D2CommonSkillsCalcParamThreeByLevel(SKILL_HOLY_SHIELD, nSkillLevel) * StatsUnitCalcArmorClass(hShield) / 100;
		}
	}
	nPercent = (int)D2CommonStatsGetTotalValue(hUnit, 171);
	nPercent += (int)D2CommonStatsGetTotalValue(hUnit, 16);
	if (nValue > 0)
		nValue += nPercent * nValue / 100;
	else
		nValue += nPercent * nValue / -100;
	return nValue;
}

static __inline int UnitGetClassToHit(HUNIT hAttacker)
{
	PTCHARSTATSTXT ptStats;
	int nFactor;

	nFactor = 0;
	if (hAttacker->eType == UNIT_PLAYER)
	{
		ptStats = (PTCHARSTATSTXT)D2CommonDataTblsGetCharStats(hAttacker->dwClassId);
#line 4142
		D2ASSERT(ptStats);
		nFactor = ptStats->ToHitFactor;
	}
	return nFactor;
}

int __stdcall UnitGetAttackerIndexedValue(HUNIT hAttacker)
{
	int nRating;

#line 4154
	D2ASSERT(UnitGetType ( hAttacker ) == UNIT_PLAYER);
	nRating = D2CommonStatsUnitGetValue(hAttacker, 19);
	nRating += D2CommonStatsUnitGetValue(hAttacker, 2) * 4 - 28;
	return nRating + UnitGetClassToHit(hAttacker);
}

static DWORD sgadwNoShieldCodes[1] = { 543712116 };
static DWORD sgnNoShieldCodes = arrsize(sgadwNoShieldCodes);

BOOL __fastcall UnitMonsterHasShield(HUNIT hMonster)
{
	BYTE bSlot;
	DWORD dwCode;
	PTITEMSTXT ptStats;
	int nItem;
	DWORD i;

	if (hMonster->dwClassId == 243)
		return TRUE;
	if (hMonster->dwClassId == 310)
		return TRUE;
	if (hMonster->dwClassId == 359)
		return FALSE;
	bSlot = hMonster->abComponentVariations[7];
	dwCode = D2CommonMonsterRandGetComponentCode(hMonster, 7, bSlot);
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
	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		if (D2CommonINVENTORYFindShieldInHands(hUnit->ptInventory, NULL))
		{
			nBlock = D2CommonStatsUnitGetValue(hUnit, 20);
			nBlock += ((PTCHARSTATSTXT)D2CommonDataTblsGetCharStats(hUnit->dwClassId))->BlockFactor;
			if (fDexterity)
			{
				nDex = D2CommonStatsUnitGetValue(hUnit, 2);
				nLevel = D2CommonStatsUnitGetValue(hUnit, 12);
				if (nLevel < 1)
					nLevel = 1;
				nBlock = (nDex - 15) * nBlock / (nLevel * 2);
			}
		}
		break;
	case UNIT_MONSTER:
		if (UnitMonsterHasShield(hUnit))
			nBlock = D2CommonStatsUnitGetValue(hUnit, 20);
		break;
	}
	if (nBlock >= 75)
		nBlock = 75;
	return nBlock;
}

HUNIT __stdcall UnitGetActiveWeapon(HUNIT hUnit, BOOL fSequence)
{
	PTINVENTORY ptInventory;
	HUNIT hItem;
	DWORD dwOut3;
	DWORD dwOut4;
	PTSKILL ptSkill;
	int nFrame;
	DWORD dwFlag;
	HUNIT hLeft;
	HUNIT hRight;

	ptInventory = (PTINVENTORY)hUnit->ptInventory;
	if (ptInventory == NULL)
		return NULL;
	D2CommonINVENTORYGetWeapon(ptInventory, &hItem, &dwOut3, &dwOut4);
	if (UnitTypeHoldsTwo(hUnit->eType, hUnit->dwClassId))
	{
		ptSkill = SkillsHeadGetThirdCached(hUnit->field_c8);
		if (ptSkill)
		{
			switch ((int)SkillsGetNodeType(ptSkill))
			{
			case 4:
			case 5:
				hItem = (HUNIT)D2CommonINVENTORYGetBodyLocItem(ptInventory, 6);
				break;
			case 97:
				hItem = NULL;
				break;
			case 151:
				dwFlag = D2CommonSkillsGetNodeFlags(ptSkill) & 8192;
				hLeft = (HUNIT)D2CommonINVENTORYGetBodyLocItem(ptInventory, 5);
				hRight = (HUNIT)D2CommonINVENTORYGetBodyLocItem(ptInventory, 6);
				if (hLeft && ITEMSIsA(hLeft, 45))
				{
					if (hRight && ITEMSIsA(hRight, 45) && dwFlag)
						hItem = hRight;
					else
						hItem = hLeft;
				}
				else
					hItem = hRight;
				break;
			case 133:
			case 140:
			case 147:
			case 259:
			case 260:
			case 269:
			case 274:
				nFrame = (int)hUnit->nSeqPos >> 8;
				if (nFrame && (!fSequence || nFrame > 5))
					hItem = (HUNIT)D2CommonINVENTORYGetBodyLocItem(ptInventory, 6);
				else
					hItem = (HUNIT)D2CommonINVENTORYGetBodyLocItem(ptInventory, 5);
				break;
			default:
				hItem = (HUNIT)D2CommonINVENTORYGetBodyLocItem(ptInventory, 5);
				if (!hItem || !ITEMSIsA(hItem, 45))
					hItem = (HUNIT)D2CommonINVENTORYGetBodyLocItem(ptInventory, 6);
				break;
			}
			if (!ITEMSIsA(hItem, 45) || !D2CommonITEMSTestEffectsActive(hItem))
				return NULL;
		}
	}
	return hItem;
}

HUNIT __stdcall UnitGetMonsterAttackingWeapon(HUNIT hUnit)
{
	HUNIT hItem;
	DWORD dwOut3;
	DWORD dwOut4;

	if (hUnit->eType != UNIT_MONSTER)
		return NULL;
	if (hUnit->ptInventory == 0)
		return NULL;
	return D2CommonINVENTORYGetWeapon(hUnit->ptInventory, &hItem, &dwOut3, &dwOut4) ? hItem : NULL;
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
	DWORD nClass;
	DWORD nMode;
	HUNIT hWeapon;
	WORD wIndex;

	eType = ptUnit->eType;
	nClass = ptUnit->dwClassId;
	nMode = ptUnit->dwMode;
	D2CommonSkillsClearFlagIfMatched(ptUnit, &eType, &nClass, &nMode);
	if (eType == UNIT_PLAYER)
	{
		switch (nMode)
		{
		case 7:
		case 8:
			hWeapon = UnitGetActiveWeapon(ptUnit, TRUE);
			wIndex = 0;
			if (hWeapon != NULL)
				wIndex = D2CommonITEMSGetWClassIndexRaw((DWORD)hWeapon);
			return sgadwWClassModeTbl[wIndex][nClass];
		case 15:
		case 16:
			if (UnitTypeHoldsTwo(ptUnit->eType, ptUnit->dwClassId))
			{
				hWeapon = UnitGetActiveWeapon(ptUnit, TRUE);
				wIndex = 0;
				if (hWeapon != NULL)
					wIndex = D2CommonITEMSGetWClassIndexRaw((DWORD)hWeapon);
				return sgadwWClassModeTbl[wIndex][nClass];
			}
			break;
		}
	}
	return 0;
}

DWORD __stdcall UnitGetWeaponNumber(HUNIT hUnit)
{
	HUNIT hItem;
	DWORD dwOut3;
	DWORD dwOut4;
	PTMONSTATS ptStats;
	DWORD dwValue;
	DWORD dwResult;

#line 4462
	D2ASSERT(hUnit);
	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		dwResult = D2CommonINVENTORYGetWeapon(hUnit->ptInventory, &hItem, &dwOut3, &dwOut4);
		if (!dwResult)
			return dwResult;
		return D2CommonITEMSGetTypeRangeAdderRaw((DWORD)hItem) & 255;
	case UNIT_MONSTER:
		ptStats = (PTMONSTATS)D2CommonMonsterTblsGetStats(hUnit->dwClassId);
#line 4482
		D2ASSERT(ptStats);
		dwValue = ptStats->bMeleeRng;
		if (dwValue != 255)
			return dwValue;
		COMPOSITGetUnitWeaponClass(hUnit, hUnit->ptInventory, (DWORD)&hItem, (DWORD)-1, 1);
		return (DWORD)hItem == 6 ? 2 : 0;
	}
	return 0;
}

static BOOL __fastcall UnitTestLineCollision(DWORD dwX1, DWORD dwY1, int nSize1, DWORD dwX2, DWORD dwY2, int nSize2, GAMEROOM *hRoom, DWORD dwMask);

BOOL __stdcall UnitTestLineBlockedToPoint(HUNIT hUnit, DWORD dwX, DWORD dwY, DWORD dwMask)
{
	DWORD dwRoom;
	DWORD dwUnitX;
	DWORD dwUnitY;
	DWORD dwSize;

	if (!hUnit)
		return FALSE;
	dwRoom = UnitGetPathRoom(hUnit);
	if (!dwRoom)
		return FALSE;
	dwUnitX = UnitGetX(hUnit);
	dwUnitY = UnitGetY(hUnit);
	dwSize = UnitGetSizeX(hUnit);
	return UnitTestLineCollision(dwUnitX, dwUnitY, (int)dwSize, dwX, dwY, 2, (GAMEROOM *)dwRoom, dwMask);
}

static BOOL __fastcall UnitTestLineCollision(DWORD dwX1, DWORD dwY1, int nSize1, DWORD dwX2, DWORD dwY2, int nSize2, GAMEROOM *hRoom, DWORD dwMask)
{
	DWORD dwMinX1;
	DWORD dwMaxX1;
	DWORD dwMinY1;
	DWORD dwMaxY1;
	DWORD dwMinX2;
	DWORD dwMaxX2;
	DWORD dwMinY2;
	DWORD dwMaxY2;
	int nHalf;
	int nDX;
	int nDY;
	int nAX;
	int nAY;
	int nSX;
	int nSY;
	int nErr;
	DWORD dwX;
	DWORD dwY;

	dwX = dwX1;
	dwY = dwY1;
	nHalf = nSize1 >> 1;
	dwMinX1 = dwX1 - nHalf;
	dwMaxX1 = dwX1 + nHalf;
	dwMinY1 = dwY1 - nHalf;
	dwMaxY1 = dwY1 + nHalf;
	nHalf = nSize2 >> 1;
	dwMinX2 = dwX2 - nHalf;
	dwMaxX2 = dwX2 + nHalf;
	dwMinY2 = dwY2 - nHalf;
	dwMaxY2 = dwY2 + nHalf;
	hRoom = DungeonFindRoomGame(hRoom, (int)dwX1, (int)dwY1);
	nDX = (int)(dwX2 - dwX1);
	nDY = (int)(dwY2 - dwY1);
	nAX = (nDX < 0 ? -nDX : nDX) * 2;
	nAY = (nDY < 0 ? -nDY : nDY) * 2;
	nSX = (nDX < 0) ? -1 : 1;
	nSY = (nDY < 0) ? -1 : 1;
	if (nAX > nAY)
	{
		nErr = nAY - nAX / 2;
		for (;;)
		{
			if (dwX < dwMinX1 || dwX > dwMaxX1 || dwY < dwMinY1 || dwY > dwMaxY1)
			{
				if (D2CommonCollisnTestPoint(hRoom, dwX, dwY, dwMask))
					return TRUE;
			}
			if (dwX >= dwMinX2 && dwX <= dwMaxX2 && dwY >= dwMinY2 && dwY <= dwMaxY2)
				return FALSE;
			if (nErr >= 0)
			{
				dwY += nSY;
				nErr -= nAX;
			}
			dwX += nSX;
			nErr += nAY;
		}
	}
	nErr = nAX - nAY / 2;
	for (;;)
	{
		if (dwX < dwMinX1 || dwX > dwMaxX1 || dwY < dwMinY1 || dwY > dwMaxY1)
		{
			if (D2CommonCollisnTestPoint(hRoom, dwX, dwY, dwMask))
				return TRUE;
		}
		if (dwX >= dwMinX2 && dwX <= dwMaxX2 && dwY >= dwMinY2 && dwY <= dwMaxY2)
			return FALSE;
		if (nErr >= 0)
		{
			dwX += nSX;
			nErr -= nAY;
		}
		dwY += nSY;
		nErr += nAX;
	}
}

BOOL __stdcall UnitTestLineBlocked(HUNIT hUnit1, HUNIT hUnit2, DWORD dwMask)
{
	DWORD dwRoom;
	DWORD dwX1;
	DWORD dwY1;
	DWORD dwSize1;
	DWORD dwX2;
	DWORD dwY2;
	DWORD dwSize2;

#line 4609
	D2ASSERT(hUnit1);
#line 4610
	D2ASSERT(hUnit2);
	dwRoom = UnitGetPathRoom(hUnit1);
	if (!dwRoom)
		return FALSE;
	dwX1 = UnitGetX(hUnit1);
	dwY1 = UnitGetY(hUnit1);
	dwSize1 = UnitGetSizeX(hUnit1);
	dwX2 = UnitGetX(hUnit2);
	dwY2 = UnitGetY(hUnit2);
	dwSize2 = UnitGetSizeX(hUnit2);
	return UnitTestLineCollision(dwX1, dwY1, (int)dwSize1, dwX2, dwY2, (int)dwSize2, (GAMEROOM *)dwRoom, dwMask);
}

BOOL __stdcall UnitTestLineBlockedIgnoring(HUNIT hUnit1, HUNIT hUnit2, DWORD dwMask)
{
	DWORD dwRoom;
	DWORD dwX1;
	DWORD dwY1;
	DWORD dwX2;
	DWORD dwY2;
	BOOL fCleared1;
	BOOL fCleared2;
	BOOL fBlocked;

	if (!hUnit1 || !hUnit2)
		return FALSE;
	dwRoom = UnitGetPathRoom(hUnit1);
	if (dwRoom) {
		dwX1 = UnitGetX(hUnit1);
		dwY1 = UnitGetY(hUnit1);
		dwX2 = UnitGetX(hUnit2);
		dwY2 = UnitGetY(hUnit2);
		fCleared1 = FALSE;
		fCleared2 = FALSE;
		if (dwMask & UnitGetTypeFlags(hUnit1))
			fCleared1 = D2CommonPathClearCollisionByType(hUnit1, 0);
		if (dwMask & UnitGetTypeFlags(hUnit2))
			fCleared2 = D2CommonPathClearCollisionByType(hUnit2, 0);
		fBlocked = UnitTestLineCollision(dwX1, dwY1, 0, dwX2, dwY2, 2, (GAMEROOM *)dwRoom, dwMask);
		if (fCleared1)
			D2CommonPathSetCollisionByType(hUnit1);
		if (fCleared2)
			D2CommonPathSetCollisionByType(hUnit2);
		return fBlocked; }
	return FALSE;
}

DWORD __stdcall UnitCalcEdgeDistance(HUNIT hUnitA, HUNIT hUnitB);

BOOL __stdcall UnitTestPositionClear(HUNIT hUnitA, HUNIT hUnitB, DWORD dwDistanceAdjust)
{
	DWORD dwSize;
	int nDist;

	if (!hUnitB || !hUnitA)
		return 0;
	if (hUnitB->eType == UNIT_MONSTER)
	{
		DWORD dwFlags = D2CommonMonsterUnitGetTypeLocalIndex(hUnitB);

		if (dwFlags == 261 || dwFlags == 258)
		{
			nDist = (int)UnitCalcEdgeDistance(hUnitA, hUnitB);
			dwSize = D2CommonUnitGetWeaponNumber(hUnitA);
			if ((int)(dwSize + 8) > nDist)
				return 1;
		}
	}
	dwSize = D2CommonUnitGetWeaponNumber(hUnitA) + 1;
	nDist = (int)UnitCalcEdgeDistance(hUnitA, hUnitB);
	if (nDist > 0 && (int)dwSize < nDist)
		return 0;
	return D2CommonUnitTestLineBlocked(hUnitA, hUnitB, 2052) == 0;
}

BOOL __stdcall UnitTestModeGroup(HUNIT hUnit)
{
	DWORD dwMode;

	if (!hUnit)
		return FALSE;
	switch (hUnit->eType)
	{
	case UNIT_MISSILE:
#line 4745
		D2ASSERT(UnitGetType (hUnit) != UNIT_MISSILE);
	case UNIT_MONSTER:
		switch (hUnit->dwMode)
		{
		case 2:
		case 15:
			return TRUE;
		case 8:
		case 9:
			return D2CommonMonsterUnitGetTypeLocalIndex(hUnit) == 110;
		}
		return FALSE;
	case UNIT_PLAYER:
		dwMode = hUnit->hAnimSequence ? hUnit->dwSeqMode : hUnit->dwMode;
		switch (dwMode)
		{
		case 2:
		case 3:
		case 6:
			return TRUE;
		}
		return FALSE;
	}
	return FALSE;
}

DWORD __stdcall UnitGetThreeIfInModeGroup(HUNIT hUnit)
{
	return D2CommonUnitTestModeGroup(hUnit) ? 3 : 0;
}

DWORD __fastcall UnitGetStateByte(HUNIT hUnit)
{
	PTMONSTERTBLREC ptRec;
	DWORD dwHandle;
	DWORD dwClassId;

	if (hUnit->eType == UNIT_PLAYER)
	{
		dwHandle = (DWORD)UnitGetActiveWeapon(hUnit, FALSE);
		if (dwHandle != 0)
			return D2CommonITEMSGetTypeHitClassRaw(dwHandle) & 255;
		return 1;
	}
	if (hUnit->eType == UNIT_MONSTER)
	{
		dwClassId = hUnit->dwClassId;
		return ((PTMONSTERTBLREC)D2CommonMonsterTblsGetStats(dwClassId))->HitClass;
	}
	return 0;

}

DWORD __fastcall UnitGetItemFlagsWord(HUNIT hUnit)
{
	DWORD dwHandle;

	dwHandle = (DWORD)UnitGetActiveWeapon(hUnit, TRUE);
	if (dwHandle)
		return D2CommonITEMSGetWClassIndexRaw(dwHandle) & 65535;
	return 0;
}

DWORD __stdcall UnitGetCombinedStatDelta(DWORD dwArg)
{
	DWORD dwA;
	DWORD dwB;
	DWORD dwC;
	DWORD dwD;
	DWORD dwDeltaA;
	DWORD dwDeltaB;

	dwA = D2CommonStatsUnitCalcMaxHp(dwArg);
	dwB = D2CommonStatsUnitCalcMaxMana(dwArg);
	dwC = D2CommonStatsUnitGetValue(dwArg, 6);
	dwD = D2CommonStatsUnitGetValue(dwArg, 8);

	dwDeltaA = 0;
	dwDeltaB = 0;
	if (dwA > dwC)
		dwDeltaA = (dwA - dwC) >> 8;
	if (dwB > dwD)
		dwDeltaB = (dwB - dwD) >> 8;
	if (dwDeltaA == 0 && dwDeltaB == 0)
		return 0;
	return ((DWORD)D2CommonStatsUnitGetValue(dwArg, 12) * (dwDeltaA + dwDeltaB)) >> 2;
}

DWORD __stdcall UnitCalcGoldLimit(DWORD dwArg)
{
	return (DWORD)D2CommonStatsUnitGetValue(dwArg, 12) * 10000;
}

static __inline void UnitSwapPrimaryWeapon(HUNIT hUnit, BOOL fSequence)
{
	HUNIT hOtherWeapon;
	HUNIT hPrimaryWeapon;

	hOtherWeapon = UnitGetActiveWeapon(hUnit, fSequence);
	hPrimaryWeapon = (HUNIT)D2CommonINVENTORYFindEquippedMatch(hUnit->ptInventory);
	if (hOtherWeapon == hPrimaryWeapon)
		return;
	if (hOtherWeapon != NULL && D2CommonStatsTestModifying(hOtherWeapon))
	{
		D2CommonStatsUnitRemoveDye(hUnit, hOtherWeapon);
		D2CommonStatsUnitApplyDye(hUnit, hOtherWeapon, 1);
	}
	if (hPrimaryWeapon != NULL && D2CommonStatsTestModifying(hPrimaryWeapon))
	{
		D2CommonStatsUnitRemoveDye(hUnit, hPrimaryWeapon);
		D2CommonStatsUnitApplyDye(hUnit, hPrimaryWeapon, 0);
	}
}

void __stdcall UnitApplyPrimaryWeaponSwap(HUNIT hUnit, BOOL fSequence)
{
	if (UnitTypeHoldsTwo(hUnit->eType, hUnit->dwClassId))
		UnitSwapPrimaryWeapon(hUnit, fSequence);
}

void __stdcall UnitApplyEquipStatSwap(HUNIT hUnit, BOOL fSequence)
{
	HUNIT hNewItem;
	HUNIT hOldItem;

	if (!UnitTypeHoldsTwo(hUnit->eType, hUnit->dwClassId))
		return;
	hOldItem = UnitGetActiveWeapon(hUnit, fSequence);
	hNewItem = (HUNIT)D2CommonINVENTORYFindEquippedMatch(hUnit->ptInventory);
	if (hNewItem != NULL && D2CommonStatsTestModifying(hNewItem))
	{
		D2CommonStatsUnitRemoveDye(hUnit, hNewItem);
		D2CommonStatsUnitApplyDye(hUnit, hNewItem, 1);
	}
	if (hOldItem != NULL && hOldItem != hNewItem && D2CommonStatsTestModifying(hOldItem))
	{
		D2CommonStatsUnitRemoveDye(hUnit, hOldItem);
		D2CommonStatsUnitApplyDye(hUnit, hOldItem, 0);
	}
}

BYTE __stdcall UnitTestEquipSlotConflict(HUNIT hUnit, DWORD dwItemArg)
{
	DWORD dwKind;
	DWORD dwContainer;
	DWORD dwSlotA;
	DWORD dwSlotB;

	dwKind = D2CommonITEMSGetCategoryRaw(dwItemArg) & 255;
	if (dwKind == 5 || dwKind == 4)
	{
		dwContainer = hUnit->ptInventory;
		dwSlotA = D2CommonINVENTORYGetLocSlot(dwContainer, 4);
		if (!D2CommonITEMSTestEffectsActive(dwSlotA))
			dwSlotA = 0;
		dwSlotB = D2CommonINVENTORYGetLocSlot(dwContainer, 5);
		if (!D2CommonITEMSTestEffectsActive(dwSlotB))
			dwSlotB = 0;
		if (dwSlotA != 0 && dwSlotB != 0 && !D2CommonITEMSGetTypeTwoHanded(dwSlotA) && !D2CommonITEMSGetTypeTwoHanded(dwSlotB) && UnitTypeHoldsTwo(hUnit->eType, hUnit->dwClassId) && dwItemArg != D2CommonINVENTORYFindEquippedMatch(dwContainer))
		{
			return 6;
		}
	}
	return D2CommonITEMSGetTypeComponent(dwItemArg);
}

int __stdcall SkillsGetNodeItemId(PTSKILL ptSkill);

void __stdcall UnitSyncPlayerRightSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;
	PTSKILL ptSkill;

	if (ptUnit->eType != UNIT_PLAYER)
		return;
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 4940
	D2ASSERT(ptInfo);
	ptSkill = SkillsHeadGetRightSkill(ptUnit->field_c8);
	ptInfo->dwRightSkillId = SkillsGetNodeType(ptSkill);
	ptInfo->nRightSkillItem = SkillsGetNodeItemId(ptSkill);
}

void __stdcall UnitSyncPlayerLeftSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;
	PTSKILL ptSkill;

	if (ptUnit->eType != UNIT_PLAYER)
		return;
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 4955
	D2ASSERT(ptInfo);
	ptSkill = SkillsHeadGetLeftSkill(ptUnit->field_c8);
	ptInfo->dwLeftSkillId = SkillsGetNodeType(ptSkill);
	ptInfo->nLeftSkillItem = SkillsGetNodeItemId(ptSkill);
}

void __stdcall UnitSyncPlayerSwapRightSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;
	PTSKILL ptSkill;

	if (ptUnit->eType != UNIT_PLAYER)
		return;
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 4970
	D2ASSERT(ptInfo);
	ptSkill = SkillsHeadGetRightSkill(ptUnit->field_c8);
	ptInfo->dwSwapRightSkillId = SkillsGetNodeType(ptSkill);
	ptInfo->nSwapRightSkillItem = SkillsGetNodeItemId(ptSkill);
}

void __stdcall UnitSyncPlayerSwapLeftSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;
	PTSKILL ptSkill;

	if (ptUnit->eType != UNIT_PLAYER)
		return;
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 4986
	D2ASSERT(ptInfo);
	ptSkill = SkillsHeadGetLeftSkill(ptUnit->field_c8);
	ptInfo->dwSwapLeftSkillId = SkillsGetNodeType(ptSkill);
	ptInfo->nSwapLeftSkillItem = SkillsGetNodeItemId(ptSkill);
}

void __stdcall UnitGetPlayerRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 5006
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwRightSkillId;
	*pnItemId = ptInfo->nRightSkillItem;
}

void __stdcall UnitGetPlayerLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 5023
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwLeftSkillId;
	*pnItemId = ptInfo->nLeftSkillItem;
}

void __stdcall UnitTakePlayerSwapRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 5040
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwSwapRightSkillId;
	*pnItemId = ptInfo->nSwapRightSkillItem;
	ptInfo->dwRightSkillId = 0;
	ptInfo->nRightSkillItem = -1;
	ptInfo->dwWeaponId = (DWORD)-1;
	ptInfo->field_98c = 0;
}

void __stdcall UnitTakePlayerSwapLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 5062
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwSwapLeftSkillId;
	*pnItemId = ptInfo->nSwapLeftSkillItem;
	ptInfo->dwLeftSkillId = 0;
	ptInfo->nLeftSkillItem = -1;
	ptInfo->dwWeaponId = (DWORD)-1;
	ptInfo->field_98c = 0;
}

void __stdcall UnitGetPlayerSwapLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 5085
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwSwapLeftSkillId;
	*pnItemId = ptInfo->nSwapLeftSkillItem;
}

void __stdcall UnitGetPlayerSwapRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != UNIT_PLAYER)
	{
		*pdwSkillId = 0;
		*pnItemId = -1;
		return;
	}
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 5103
	D2ASSERT(ptInfo);
	*pdwSkillId = ptInfo->dwSwapRightSkillId;
	*pnItemId = ptInfo->nSwapRightSkillItem;
}

void __stdcall UnitSetPlayerSwapLeftSkill(PTUNIT ptUnit, DWORD dwSkillId, int nItemId)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != UNIT_PLAYER)
		return;
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 5118
	D2ASSERT(ptInfo);
	ptInfo->dwSwapLeftSkillId = dwSkillId;
	ptInfo->nSwapLeftSkillItem = nItemId;
}

void __stdcall UnitSetPlayerSwapRightSkill(PTUNIT ptUnit, DWORD dwSkillId, int nItemId)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != UNIT_PLAYER)
		return;
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 5133
	D2ASSERT(ptInfo);
	ptInfo->dwSwapRightSkillId = dwSkillId;
	ptInfo->nSwapRightSkillItem = nItemId;
}

DWORD __stdcall UnitSetPlayerWeaponId(PTUNIT ptUnit, PTUNIT hWeapon)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != 0)
		return (DWORD)ptUnit;
#line 3996
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 5147
	D2ASSERT(ptInfo);
	if (hWeapon != NULL)
	{
#line 5151
		D2ASSERT(UnitGetType (hWeapon) == UNIT_ITEM);
		ptInfo->dwWeaponId = hWeapon->dwId;
	}
	else
	{
		ptInfo->dwWeaponId = 0;
	}
	return (DWORD)ptInfo;
}

DWORD __stdcall UnitGetPlayerWeaponId(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;

#line 3996
	D2ASSERT(ptUnit);
#line 3998
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 5165
	D2ASSERT(ptInfo);
	return ptInfo->dwWeaponId;
}

DWORD __stdcall UnitCalcGoldBankLimit(DWORD dwArg)
{
	int nLevel;
	int nSteps;

	nLevel = D2CommonStatsUnitGetValue(dwArg, 12);
	if (nLevel > 30)
		nSteps = nLevel / 2 + 1;
	else
		nSteps = nLevel / 10 + 1;
	return (DWORD)nSteps * 50000;
}

DWORD __fastcall UnitTestMonsterCombinedFlag(HUNIT hUnit)
{
	PTMONSTERTBLREC ptRec;

	ptRec = (PTMONSTERTBLREC)D2CommonMonsterTblsGetStats(hUnit);
	if (ptRec == NULL)
		return 0;
	if (ptRec->bModeW == 0)
		return 0;
	if (ptRec->eBoss != 0)
		return 0;
	return ptRec->bSwitch != 0;
}

void __fastcall UnitSetObjectLinks(HUNIT hUnit, DWORD dwValue)
{
#line 5214
	D2ASSERT(hUnit);
	hUnit->field_9c = dwValue;
}

DWORD __fastcall UnitGetObjectLinks(HUNIT hUnit)
{
#line 5222
	D2ASSERT(hUnit);
	return hUnit->field_9c;
}

void __stdcall UnitAllocAuxBlock(HUNIT hUnit)
{
	PTUNITAUXBLOCK ptAux;
	DWORD i;

	if (hUnit->ptPath != NULL)
		return;
#line 5233
	ptAux = (PTUNITAUXBLOCK)D2ALLOCPOOL((void *)hUnit->dwMemPool, sizeof(UNITAUXBLOCK));
	hUnit->ptPath = (struct PATH *)ptAux;
	for (i = 0; i < sizeof(UNITAUXBLOCK) / sizeof(DWORD); i++)
		((DWORD *)ptAux)[i] = 0;
}

void __stdcall UnitFreeAuxBlock(HUNIT hUnit)
{
	if (hUnit->ptPath == NULL)
		return;
#line 5246
	D2FREEPOOL((void *)hUnit->dwMemPool, (void *)hUnit->ptPath);
}

BOOL __stdcall UnitIsBarbarian(HUNIT hUnit)
{
	return UnitTypeHoldsTwo(hUnit->eType, hUnit->dwClassId);
}

BOOL __stdcall UnitTestCorpseUsable(HUNIT hUnit)
{
	PTMONSTATS ptStats;

	if (hUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (hUnit->dwMode != 12)
		return FALSE;
	ptStats = (PTMONSTATS)D2CommonMonsterTblsGetStats(hUnit->dwClassId);
#line 5294
	D2ASSERT(ptStats);
	if (ptStats->bDeadCollision)
		return FALSE;
	if (!ptStats->CorpseSel)
		return FALSE;
	return !D2CommonStatsUnitTestStateGroupC(hUnit);
}
