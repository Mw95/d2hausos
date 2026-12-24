#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\Monsters\\MONSTERS.CPP"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"


#include "MonsterRegionLocal.h"


DWORD __stdcall MonsterRegionGetMissileField(HUNIT ptUnit, int nPosition)
{
	DWORD dwArgCopy;
	DWORD dwOffset;
	DWORD dwMissile;
	int nIndex, nIndex0;
	PTMONSTATS ptMonStats;

	if (nPosition != 0)
	{
		if (ptUnit->bAnimEvent == 0)
			return 65535;

		UnitGetAnimPosAndLength(ptUnit, (DWORD *)&nPosition, &dwArgCopy);
		nIndex0 = (nPosition - (int)ptUnit->nAnimRate) >> 8;
		nPosition >>= 8;
		if (nIndex0 >= nPosition)
			return 65535;

		nIndex = nIndex0;
		while (1)
		{
			if (UnitGetAnimFrameByte(ptUnit, nIndex) == 2)
				break;
			if (MonsterUnitGetTypeLocalIndex(ptUnit) == 469 && ptUnit->dwMode == 5 && UnitGetAnimFrameByte(ptUnit, nIndex) == 1)
				break;
			nIndex++;
			if (nIndex > nPosition)
				return 65535;
		}
		if (nIndex > nPosition)
			return 65535;
		if (nIndex <= nIndex0)
			return 65535;
	}

	DWORD scadwFieldOffset[16] =
	{
		0, 0, 0, 0, 520, 524, 0, 544,
		528, 532, 536, 540, 0, 0, 548, 0,
	};

	dwOffset = scadwFieldOffset[ptUnit->dwMode];
	if (dwOffset == 0)
		return 65535;
	ptMonStats = MonsterTblsGetStats(ptUnit->dwClassId);
	ptMonStats = (PTMONSTATS)((BYTE *)ptMonStats + dwOffset);
	dwMissile = *(DWORD *)ptMonStats;
	if (ptUnit->dwClassId >= 436 && dwMissile != 65535)
		dwMissile += 385;
	return dwMissile;
}

BYTE __stdcall MonsterRegionLookupTableA(BYTE bIndex)
{
	static BYTE scabTableA[64] =
	{
		0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4,
		4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 7, 7, 7, 7, 8, 8,
		8, 8, 9, 9, 9, 9, 10, 10, 10, 10, 11, 11, 11, 11, 12, 12,
		12, 12, 13, 13, 13, 13, 14, 14, 14, 14, 15, 15, 15, 15, 0, 0,
	};

	return scabTableA[bIndex];
}

BYTE __stdcall MonsterRegionLookupTableB(BYTE bIndex)
{
	static BYTE scabTableB[64] =
	{
		0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2,
		2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4,
		4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6,
		6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 0,
	};

	return scabTableB[bIndex];
}

BYTE __stdcall MonsterRegionLookupTableC(BYTE bIndex)
{
	static BYTE scabTableC[8] =
	{
		4, 12, 20, 28, 36, 44, 52, 60,
	};

	return scabTableC[bIndex];
}

void __stdcall MonsterRegionGetOffsetPair(BYTE bIndex, int *pnOffsetA, int *pnOffsetB)
{
	signed char acOffsetA[32] =
	{
		0, -1, -1, -1, 0, 1, 1, 1, 0, -1, -2, -2, -2, -2, -2, -1,
		0, 1, 2, 2, 2, 2, 2, 1, 0, -3, -3, -3, 0, 3, 3, 3,
	};
	signed char acOffsetB[32] =
	{
		-1, -1, 0, 1, 1, 1, 0, -1, -2, -2, -2, -1, 0, 1, 2, 2,
		2, 2, 2, 1, 0, -1, -2, -2, -3, -3, 0, 3, 3, 3, 0, -3,
	};
	*pnOffsetA = acOffsetA[bIndex];
	*pnOffsetB = acOffsetB[bIndex];
}

BOOL __fastcall MonsterRegionMayEnterTown(HUNIT hUnit)
{
	PTMONSTATS ptMonStats;

	if (hUnit->eType != UNIT_MONSTER)
		return FALSE;
	ptMonStats = MonsterTblsGetStats(hUnit->dwClassId);
	if (ptMonStats->bIsNPC)
		return TRUE;
	if (StatsUnitGetAlignment(hUnit) == 0)
		return TRUE;
	return ptMonStats->bInTown;
}

BOOL MONSTERREGIONTHIS::MonsterUtilTestModeMove(DWORD dwParam1, DWORD dwParam2)
{
	DWORD dwParam0 = (DWORD)this;
	DWORD dwParam0Copy;
	DWORD dwDelta;

	dwDelta = *(DWORD *)(dwParam1 + 4);
	MonsterTblsGetRun(dwDelta, (int *)&dwParam0Copy, (int *)&dwParam1);
	if (!(dwDelta - dwParam1 != 78)) {
		if (dwParam2 == 0)
			return TRUE; }
	return FALSE;
}

DWORD MONSTERREGIONTHIS::MonsterRegionUnitIsDemon(HUNIT ptUnit)
{
	PTMONSTATS ptMonStats;

	if (ptUnit->eType != UNIT_MONSTER)
		return 0;
	ptMonStats = MonsterTblsGetStats(ptUnit->dwClassId);
	return ptMonStats->eDemon;
}

BOOL __stdcall MonsterRegionUnitIsUndead(HUNIT ptUnit)
{
	PTMONSTATS ptMonStats;

	if (ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	ptMonStats = MonsterTblsGetStats(ptUnit->dwClassId);
	if (ptMonStats->bLUndead != 0 || ptMonStats->bHUndead != 0)
		return TRUE;
	return FALSE;
}

DWORD __stdcall MonsterRegionUnitIsBoss(DWORD dwOverride, HUNIT ptUnit)
{
	PTMONSTATS ptMonStats;

	if (ptUnit == NULL)
		return 0;
	if (ptUnit->eType != UNIT_MONSTER)
		return 0;
	ptMonStats = (PTMONSTATS)dwOverride;
	if (ptMonStats == NULL) {
		ptMonStats = MonsterTblsGetStats(ptUnit->dwClassId);
		if (ptMonStats == NULL)
			return 0; }
	return ptMonStats->eBoss;
}

BOOL __stdcall MonsterUnitTestFieldC(HUNIT ptUnit)
{
	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return FALSE;
	if (ptUnit->dwMode == 0 || ptUnit->dwMode == 12)
		return TRUE;
	return FALSE;
}


void __stdcall MonsterGetSpecialPosition(HUNIT hUnit, int *pnClass, int *pnX, int *pnY, int *pnMode, int nClassOffset, PFNSPAWNCLASS pfnSpawnClass)
{
	DWORD dwFirst;
	DWORD dwBase;
	DWORD dwOffset;
	PTPATH ptPath;
	DWORD *ptSeed;
	int nX, nY;
	int nRoll;

	dwOffset = MonsterUnitGetTypeLocalIndex(hUnit);
	if (dwOffset == 206)
	{
		MonsterTblsGetRun(hUnit->dwClassId, (int *)&dwFirst, (int *)&dwBase);
		*pnClass = dwBase + 15;
		*pnX = UnitGetX(hUnit);
		*pnY = UnitGetY(hUnit) + 3;
		*pnMode = 1;
		return;
	}
	if (dwOffset == 228)
	{
		*pnClass = MonsterResolvePopulationIndex(UnitGetPathRoom(hUnit), 96);
		*pnX = UnitGetX(hUnit);
		*pnY = UnitGetY(hUnit) + 2;
		*pnMode = 1;
		return;
	}
	if (dwOffset == 267)
	{
		*pnClass = 6;
		ptPath = hUnit->ptPath;
		*pnX = PathGetTargetX(ptPath);
		*pnY = PathGetTargetY(ptPath);
		*pnMode = 8;
		return;
	}
	if (dwOffset == 284)
	{
		MonsterTblsGetRun(hUnit->dwClassId, (int *)&dwFirst, (int *)&dwBase);
		*pnClass = dwBase + 68;
		*pnX = UnitGetX(hUnit) + 8;
		*pnY = UnitGetY(hUnit);
		*pnMode = 8;
		return;
	}
	if (dwOffset == 321)
	{
		*pnClass = 19;
		*pnX = UnitGetX(hUnit);
		*pnY = UnitGetY(hUnit);
		*pnMode = 1;
		return;
	}
	if (dwOffset == 334)
	{
		MonsterTblsGetRun(hUnit->dwClassId, (int *)&dwFirst, (int *)&dwBase);
		*pnClass = dwBase + 114;
		*pnX = UnitGetX(hUnit) - 2;
		*pnY = UnitGetY(hUnit) - 2;
		*pnMode = 1;
		return;
	}
	if (dwOffset == 298)
	{
		MonsterTblsGetRun(hUnit->dwClassId, (int *)&dwFirst, (int *)&dwBase);
		*pnClass = dwBase + 301;
		ptPath = hUnit->ptPath;
		*pnX = PathGetTargetX(ptPath);
		*pnY = PathGetTargetY(ptPath);
		*pnMode = 1;
		return;
	}
	if (dwOffset == 484)
	{
		MonsterTblsGetRun(hUnit->dwClassId, (int *)&dwFirst, (int *)&dwBase);
		*pnClass = dwBase + 453;
		*pnX = UnitGetX(hUnit);
		*pnY = UnitGetY(hUnit) + 3;
		*pnMode = 1;
		return;
	}
	if (dwOffset == 528 || dwOffset == 526)
	{
		if (pfnSpawnClass)
			*pnClass = pfnSpawnClass(hUnit);
		else
		{
			*pnClass = 0;
#line 361
			D2ASSERT(pfnSpawnClass);
		}
		*pnX = UnitGetX(hUnit) + 2;
		*pnY = UnitGetY(hUnit) + 2;
		*pnMode = 1;
		return;
	}
	if (dwOffset == 537)
	{
		*pnClass = hUnit->dwClassId + 3;
		*pnX = UnitGetX(hUnit);
		*pnY = UnitGetY(hUnit) + 2;
		*pnMode = 1;
		StatsUnitSetActiveStateBit(hUnit, 146, TRUE);
		return;
	}
	if (dwOffset == 544)
	{
		ptSeed = &hUnit->tSeed;
		if (*pnClass != 570)
		{
			nRoll = SeedRand((struct D2SEED *)ptSeed, 2);
			*pnClass = nRoll + nClassOffset + 562;
			nX = UnitGetX(hUnit);
			nRoll = SeedRand((struct D2SEED *)ptSeed, 24);
			*pnX = nX;
			*pnX += nRoll - 12;
			nY = UnitGetY(hUnit);
			nRoll = SeedRand((struct D2SEED *)ptSeed, 24);
			*pnY = nY;
			*pnY += nRoll - 12;
			*pnMode = 4;
			return;
		}
		nX = UnitGetX(hUnit);
		nRoll = SeedRand((struct D2SEED *)ptSeed, 24);
		*pnX = nX;
		*pnX += nRoll - 12;
		nY = UnitGetY(hUnit);
		nRoll = SeedRand((struct D2SEED *)ptSeed, 24);
		*pnY = nY;
		*pnY += nRoll - 12;
		*pnMode = 1;
		return;
	}
	*pnClass = 0;
	*pnX = 0;
	*pnY = 0;
	*pnMode = 1;
}

void __stdcall MonsterUnitApplyChartEffects(HUNIT ptUnit, int nLevel)
{
	int nType;

	nType = MonsterUnitGetTypeLocalIndex(ptUnit);
	if (ptUnit->dwClassId == 45)
	{
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 170, -1), 4);
	}
	else if (ptUnit->dwClassId == 312)
	{
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 183, -1), 9);
	}
	else if (ptUnit->dwClassId == 526)
	{
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 292, -1), 5);
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 74, -1), 4);
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 295, -1), 5);
	}
	switch (nType)
	{
	case 242:
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 186, -1), 5);
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 183, -1), 5);
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 192, -1), 5);
		break;
	case 131:
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 183, -1), 7);
		break;
	case 243:
		SkillsSetSkillLevel(ptUnit, 199, 1, TRUE);
		SkillsSetSkillLevel(ptUnit, 188, nLevel + 8, TRUE);
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 188, -1), 10);
		break;
	case 417:
	case 418:
		SkillsSetSkillLevel(ptUnit, 0, 1, FALSE);
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 0, -1), 5);
		break;
	case 469:
	case 474:
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 212, -1), 9);
		break;
	case 543:
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 87, -1), 10);
		break;
	case 544:
	case 570:
		SkillsSetSkillLevel(ptUnit, 212, 1, FALSE);
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 212, -1), 10);
		SkillsSetSkillLevel(ptUnit, 292, 1, FALSE);
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 292, -1), 4);
		break;
	case 571:
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, 97, -1), 5);
		break;
	}
}

BYTE __stdcall MonsterUnitGetBestSlotRank(HUNIT ptUnit)
{
	int i;
	BYTE bBest;
	BYTE bSlot;
	DWORD dwCode;
	DWORD dwOut2;
	BYTE *pRecord;

	if (ptUnit->eType != UNIT_MONSTER)
		return 0;

	bBest = 0;
	for (i = 0; i < 16; i++)
	{
		bSlot = ptUnit->abComponentVariations[(BYTE)i];
		dwCode = MonsterRandGetComponentCode(ptUnit, i, bSlot);
		if (dwCode == 0)
			continue;
		if (dwCode == 544500076 || dwCode == 543450477 || dwCode == 544831080)
			continue;
		pRecord = (BYTE *)ItemTblsFindItemByCode(dwCode, (int *)&dwOut2);
		if (pRecord == NULL)
			continue;
		if (pRecord[46] > bBest)
			bBest = pRecord[46];
	}
	return bBest;
}

DWORD __stdcall MonsterUnitGetTypeLocalIndex(HUNIT ptUnit)
{
	DWORD dwValue;
	DWORD dwOut1;
	DWORD dwBase;

	dwValue = ptUnit->dwClassId;
	MonsterTblsGetRun(dwValue, (int *)&dwOut1, (int *)&dwBase);
	return dwValue - dwBase;
}

int __stdcall MonsterResolvePopulationIndex(DWORD dwAreaRef, int nClass)
{
	PTLEVELDATAREC ptLvlEntry;
	int nLevelId;
	int nRunLength;
	int nBase;
	int nFirst;
	int i;
	PTMONSTATS ptMonStats;
	int nMember;

	nLevelId = (int)DungeonRoomGetLevelId((PTGAMEROOM)dwAreaRef);
	ptLvlEntry = LvlTblsGetLevelData(nLevelId);
	if (ptLvlEntry->Mtot == 0)
		return nClass;

	nMember = nClass;
	MonsterTblsGetRun(nMember, &nRunLength, &nBase);
	nFirst = nMember - nBase;
	for (i = 0; i < ptLvlEntry->Mtot; i++)
	{
		nMember = ptLvlEntry->M[i];
		if (nMember >= nFirst && nMember <= nFirst + nRunLength - 1)
			break;
	}

	ptMonStats = MonsterTblsGetStats(nFirst);
	if (i >= ptLvlEntry->Mtot)
	{
		nMember = nFirst;
		for (i = 0; i < nRunLength; i++)
		{
			if (ptMonStats->Level[0] > ptLvlEntry->MonLvl1 + 1)
				break;
			nMember++;
			ptMonStats++;
		}
		if (i >= nRunLength)
			nMember--;
		if (nMember != nFirst)
			nMember--;
	}
	return nMember;
}

BOOL __stdcall MonsterUnitTestBoss(HUNIT ptUnit)
{
	PTMONSTATS ptStats;

	if (ptUnit->eType == UNIT_MONSTER)
	{
		ptStats = MonsterTblsGetStats(ptUnit->dwClassId);
#line 585
		D2ASSERT(ptStats);
		if (ptStats->eBoss)
			return TRUE;
	}
	return FALSE;
}

static const int sgtDirectionTable[4][2] =
{
	{ 0, 1 },
	{ 1, 0 },
	{ 1, 0 },
	{ -1, 0 },
};
extern const int scnDirectionTableSize = arrsize(sgtDirectionTable);

void __stdcall MonsterGetTypeDirection(HUNIT hMonster, int *pnX, int *pnY)
{
	int nIndex;

#line 601
	D2ASSERT(UnitGetType (hMonster) == UNIT_MONSTER);
	nIndex = hMonster->dwClassId - MonsterUnitGetTypeLocalIndex(hMonster);
#line 613
	D2ASSERT(nIndex < scnDirectionTableSize);
#line 614
	D2ASSERT(nIndex >= 0);
	*pnX = sgtDirectionTable[nIndex][0];
	*pnY = sgtDirectionTable[nIndex][1];
}

int __stdcall MonsterGetDexDamageKind(HUNIT hUnit)
{
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		switch (hUnit->dwClassId)
		{
		case 271:
			return 1;
		case 338:
			return 2;
		case 359:
			return 3;
		case 560:
		case 561:
			return 4;
		}
	}
	return 0;
}
