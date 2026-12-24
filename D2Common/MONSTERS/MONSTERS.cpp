/* The statement logic of all functions but the lookup tables follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Monsters\\MONSTERS.CPP"
#include "../D2Common.h"
#include "../GameNumbers.h"
#include "Macros.h"
#include "D2Lang.h"
#include <stddef.h>
#include "../DATATBLS/DataTbls.h"

#include "../UNITS/UnitsLocal.h"
#include "../DRLG/DrlgSeed.h"

static __inline int MonsterGetClassBase(PTUNIT ptUnit)
{
	if (ptUnit == NULL || UnitGetType(ptUnit) != UNIT_MONSTER)
		return -1;
	return MonStatsGetBaseClass(UnitGetClass(ptUnit));
}

static const int sgtMissileOffsets[16] =
{
	0, 0, 0, 0, offsetof(MONSTATS, MissA1), offsetof(MONSTATS, MissA2), 0, offsetof(MONSTATS, MissC),
	offsetof(MONSTATS, MissS[0]), offsetof(MONSTATS, MissS[1]), offsetof(MONSTATS, MissS[2]), offsetof(MONSTATS, MissS[3]), 0, 0, offsetof(MONSTATS, MissSQ), 0,
};

DWORD __stdcall MonsterRegionGetMissileField(HUNIT ptUnit, int nPosition)
{
	DWORD dwLength;
	int nFirst;
	int i;
	int nOffset;

	if (nPosition != 0)
	{
		if (ptUnit->bAnimEvent == 0)
			return -1;
		UnitGetAnimPosAndLength(ptUnit, (DWORD *)&nPosition, &dwLength);
		nFirst = (nPosition - ptUnit->nAnimRate) >> 8;
		nPosition >>= 8;
		if (nFirst >= nPosition)
			return -1;
		for (i = nFirst; i <= nPosition; i++)
		{
			if (UnitGetAnimFrameByte(ptUnit, i) == 2 || UnitGetAnimFrameByte(ptUnit, i) == 1)
				break;
		}
		if (i > nPosition)
			return -1;
		if (i <= nFirst)
			return -1;
	}

	nOffset = sgtMissileOffsets[UnitGetMode(ptUnit)];
	if (nOffset == 0)
		return -1;
	return *(short *)((BYTE *)MonStatsGetRec(UnitGetClass(ptUnit)) + nOffset);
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
	static const signed char acOffsetA[32] =
	{
		0, -1, -1, -1, 0, 1, 1, 1, 0, -1, -2, -2, -2, -2, -2, -1,
		0, 1, 2, 2, 2, 2, 2, 1, 0, -3, -3, -3, 0, 3, 3, 3,
	};
	static const signed char acOffsetB[32] =
	{
		-1, -1, 0, 1, 1, 1, 0, -1, -2, -2, -2, -1, 0, 1, 2, 2,
		2, 2, 2, 1, 0, -1, -2, -2, -3, -3, 0, 3, 3, 3, 0, -3,
	};
	*pnOffsetA = acOffsetA[bIndex];
	*pnOffsetB = acOffsetB[bIndex];
}

void __fastcall MonsterSetName(PTUNIT ptUnit, const Unicode *pwszName)
{
	int nSize;

	if (UnitGetType(ptUnit) == UNIT_MONSTER && ptUnit->uTypeData.ptMonsterData != 0 && pwszName != NULL)
	{
		nSize = (Unicode::strlen(pwszName) + 1) * sizeof(Unicode);
#line 195
		ptUnit->uTypeData.ptMonsterData->ptModeData = (struct MONMODEDATA *)D2ALLOC2(nSize);
		Unicode::strcpy((Unicode *)ptUnit->uTypeData.ptMonsterData->ptModeData, pwszName);
	}
}

static __inline void MonsterReadRevived(PTUNIT ptUnit, BOOL *pfRevived)
{
	if (ptUnit != NULL)
		*pfRevived = ptUnit->dwFlags0 >> 31;
}

BOOL __fastcall MonsterRegionMayEnterTown(HUNIT hUnit)
{
	PTMONSTATS ptMonStats;
	BOOL fRevived;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	ptMonStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptMonStats == NULL)
		return FALSE;
	if (ptMonStats->abFlags[MONSTATS_FLAG_npc >> 3] & gdwBitMasks[MONSTATS_FLAG_npc & 7])
		return TRUE;
	if (ptMonStats->abFlags[MONSTATS_FLAG_inTown >> 3] & gdwBitMasks[MONSTATS_FLAG_inTown & 7])
		return TRUE;
	fRevived = FALSE;
	MonsterReadRevived(hUnit, &fRevived);
	return fRevived != 0;
}

BOOL __stdcall MonsterUtilTestModeMove(PTUNIT ptUnit, DWORD dwParam2)
{
	if (MonsterGetClassBase(ptUnit) == MonStatsCheckClass(78) && dwParam2 == 0)
		return TRUE;
	return FALSE;
}

DWORD __stdcall MonsterRegionUnitIsDemon(HUNIT ptUnit)
{
	PTMONSTATS ptMonStats;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return 0;
	ptMonStats = MonStatsGetRec(UnitGetClass(ptUnit));
	if (ptMonStats == NULL)
		return 0;
	return (ptMonStats->abFlags[MONSTATS_FLAG_demon >> 3] & (BYTE)gdwBitMasks[MONSTATS_FLAG_demon & 7]) != 0;
}

BOOL __stdcall MonsterRegionUnitIsUndead(HUNIT ptUnit)
{
	PTMONSTATS ptMonStats;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return FALSE;
	ptMonStats = MonStatsGetRec(UnitGetClass(ptUnit));
	if (ptMonStats == NULL)
		return FALSE;
	if (ptMonStats->abFlags[MONSTATS_FLAG_lUndead >> 3] & gdwBitMasks[MONSTATS_FLAG_lUndead & 7] || ptMonStats->abFlags[MONSTATS_FLAG_hUndead >> 3] & gdwBitMasks[MONSTATS_FLAG_hUndead & 7])
		return TRUE;
	return FALSE;
}

DWORD __stdcall MonsterRegionUnitIsBoss(PTMONSTATS ptOverride, HUNIT ptUnit)
{
	PTMONSTATS ptMonStats;

	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		ptMonStats = ptOverride;
		if (ptMonStats == NULL)
			ptMonStats = MonStatsGetRec(UnitGetClass(ptUnit));
		if (ptMonStats != NULL)
			return ptMonStats->abFlags[MONSTATS_FLAG_boss >> 3] & gdwBitMasks[MONSTATS_FLAG_boss & 7];
	}
	return 0;
}

BOOL __stdcall MonsterUnitTestFieldC(HUNIT ptUnit)
{
	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return FALSE;
	if (UnitGetMode(ptUnit) == MONMODE_DEATH || UnitGetMode(ptUnit) == MONMODE_DEAD)
		return TRUE;
	return FALSE;
}

int __stdcall MonsterGetSummon(PTUNIT ptUnit, BOOL fSpawn, int nSkill, int nUnused, int *pnMode, int *pnX, int *pnY)
{
	PTMONSTATS ptMonStats;
	PTSKILLSTXT ptSkill;
	int nClass;

	if (fSpawn && UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		ptMonStats = MonStatsGetRec(UnitGetClass(ptUnit));
		if (ptMonStats != NULL)
		{
			nClass = ptMonStats->spawn;
			if (pnX != NULL)
				*pnX = UnitReadX(ptUnit) + ptMonStats->spawnx;
			if (pnY != NULL)
				*pnY = UnitReadY(ptUnit) + ptMonStats->spawny;
			if (pnMode != NULL)
			{
				*pnMode = ptMonStats->spawnmode;
				if (*pnMode < 0 || *pnMode >= 16)
					*pnMode = 1;
			}
			return nClass;
		}
	}
	else
	{
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill != NULL && ptSkill->summon >= 0 && ptSkill->summon < sgptDataTables->nMonsterStats)
		{
			if (pnX != NULL)
				*pnX = UnitReadX(ptUnit);
			if (pnY != NULL)
				*pnY = UnitReadY(ptUnit);
			if (pnMode != NULL)
			{
				*pnMode = ptSkill->summode;
				if (*pnMode < 0 || *pnMode >= 16)
					*pnMode = 1;
			}
			return ptSkill->summon;
		}
	}
	return -1;
}

void __stdcall MonsterGetSpecialPosition(HUNIT hUnit, int *pnClass, int *pnX, int *pnY, int *pnMode, int nClassOffset, PFNSPAWNCLASS pfnSpawnClass)
{
	PTPATH ptPath;
	D2SEED *ptSeed;
	int nIndex;
	int nNumber;
	int nX, nY;

	nNumber = MonsterGetClassBase(hUnit);
	switch (MonStatsCheckClass(nNumber))
	{
	case 206:
		MonsterTblsGetRun(UnitGetClass(hUnit), NULL, &nIndex);
		*pnClass = MonStatsGetClassInFamily(MonStatsCheckClass(15), nIndex);
		*pnX = UnitReadX(hUnit);
		*pnY = UnitReadY(hUnit) + 3;
		*pnMode = 1;
		return;
	case 228:
		*pnClass = MonsterResolvePopulationIndex(UnitGetPathRoom(hUnit), MonStatsCheckClass(96));
		*pnX = UnitReadX(hUnit);
		*pnY = UnitReadY(hUnit) + 2;
		*pnMode = 1;
		return;
	case 267:
		*pnClass = MonStatsCheckClass(6);
		ptPath = hUnit->ptPath;
		*pnX = PathGetTargetX(ptPath);
		*pnY = PathGetTargetY(ptPath);
		*pnMode = 8;
		return;
	case 284:
		MonsterTblsGetRun(UnitGetClass(hUnit), NULL, &nIndex);
		*pnClass = MonStatsGetClassInFamily(MonStatsCheckClass(68), nIndex);
		*pnX = UnitReadX(hUnit) + 8;
		*pnY = UnitReadY(hUnit);
		*pnMode = 8;
		return;
	case 321:
		*pnClass = MonStatsCheckClass(19);
		*pnX = UnitReadX(hUnit);
		*pnY = UnitReadY(hUnit);
		*pnMode = 1;
		return;
	case 334:
		MonsterTblsGetRun(UnitGetClass(hUnit), NULL, &nIndex);
		*pnClass = MonStatsGetClassInFamily(MonStatsCheckClass(114), nIndex);
		*pnX = UnitReadX(hUnit) - 2;
		*pnY = UnitReadY(hUnit) - 2;
		*pnMode = 1;
		return;
	case 298:
		MonsterTblsGetRun(UnitGetClass(hUnit), NULL, &nIndex);
		*pnClass = MonStatsGetClassInFamily(MonStatsCheckClass(301), nIndex);
		ptPath = hUnit->ptPath;
		*pnX = PathGetTargetX(ptPath);
		*pnY = PathGetTargetY(ptPath);
		*pnMode = 1;
		return;
	case 484:
		MonsterTblsGetRun(UnitGetClass(hUnit), NULL, &nIndex);
		*pnClass = MonStatsGetClassInFamily(MonStatsCheckClass(453), nIndex);
		*pnX = UnitReadX(hUnit);
		*pnY = UnitReadY(hUnit) + 3;
		*pnMode = 1;
		return;
	case 526:
	case 528:
		if (pfnSpawnClass)
			*pnClass = pfnSpawnClass(hUnit);
		else
		{
			*pnClass = MonStatsCheckClass(0);
#line 505
			D2ASSERT(pfnSpawnClass);
		}
		*pnX = UnitReadX(hUnit) + 2;
		*pnY = UnitReadY(hUnit) + 2;
		*pnMode = 1;
		return;
	case 537:
		MonsterTblsGetRun(UnitGetClass(hUnit), NULL, &nIndex);
		*pnClass = MonStatsGetClassInFamily(MonStatsCheckClass(540), nIndex);
		*pnX = UnitReadX(hUnit);
		*pnY = UnitReadY(hUnit) + 2;
		*pnMode = 1;
		StatsUnitSetActiveStateBit(hUnit, 146, TRUE);
		return;
	case 544:
		ptSeed = &hUnit->tSeed;
		if (*pnClass != MonStatsCheckClass(570))
		{
			*pnClass = MonStatsGetClassInFamily(MonStatsCheckClass(562), DrlgSeedRand(ptSeed, 2) + nClassOffset);
			nX = UnitReadX(hUnit);
			nNumber = DrlgSeedRand(ptSeed, 24);
			*pnX = nX;
			*pnX += nNumber - 12;
			nY = UnitReadY(hUnit);
			nNumber = DrlgSeedRand(ptSeed, 24);
			*pnY = nY;
			*pnY += nNumber - 12;
			*pnMode = 4;
			return;
		}
		else
		{
			nX = UnitReadX(hUnit);
			nNumber = DrlgSeedRand(ptSeed, 24);
			*pnX = nX;
			*pnX += nNumber - 12;
			nY = UnitReadY(hUnit);
			nNumber = DrlgSeedRand(ptSeed, 24);
			*pnY = nY;
			*pnY += nNumber - 12;
			*pnMode = 1;
			return;
		}
	default:
		*pnClass = MonStatsCheckClass(0);
		*pnX = 0;
		*pnY = 0;
		*pnMode = 1;
		return;
	}
}

void __stdcall MonsterUnitApplyChartEffects(HUNIT ptUnit, int nLevel)
{
}

static __inline BYTE *MonsterReadComponents(PTUNIT ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER && ptUnit->uTypeData.ptMonsterData != 0)
		return ptUnit->uTypeData.ptMonsterData->abComponentVariations;
	return NULL;
}

BYTE __stdcall MonsterUnitGetBestSlotRank(HUNIT ptUnit)
{
	BYTE *pbComponents;
	int i;
	BYTE bBest;
	BYTE bVariation;
	DWORD dwCode;
	int nItem;
	PTITEMSTXT ptItem;

	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		bBest = 0;
		pbComponents = MonsterReadComponents(ptUnit);
		if (pbComponents == NULL)
			return 0;
		for (i = 0; i < 16; i++)
		{
			bVariation = pbComponents[i];
			dwCode = MonsterRandGetComponentCode(ptUnit, i, bVariation);
			if (dwCode != 0 && dwCode != 544500076 && dwCode != 543450477 && dwCode != 544831080)
			{
				ptItem = ItemTblsFindItemByCode(dwCode, &nItem);
				if (ptItem != NULL && ptItem->lightradius > bBest)
					bBest = ptItem->lightradius;
			}
		}
		return bBest;
	}
	return 0;
}

int __stdcall MonsterResolvePopulationIndex(PTGAMEROOM hRoom, int nClass)
{
	PTLEVELDATAREC ptLevel;
	PTMONSTATS ptBase;
	PTMONSTATS ptNext;
	int nBase;
	int nNext;
	int nChain;
	int i;

	ptLevel = LvlTblsGetLevelData(DungeonRoomGetLevelId(hRoom));
	if (ptLevel->bNumMon == 0)
		return nClass;
	nBase = MonStatsGetBaseClass(nClass);
	ptBase = MonStatsGetRec(nBase);
	if (ptBase == NULL)
		return nClass;
	for (i = 0; i < ptLevel->bNumMon; i++)
	{
		nNext = ptLevel->mon[i];
		if (MonStatsGetBaseClass(nNext) == nBase)
			return nNext;
	}
	nNext = ptBase->NextInClass;
	MonsterTblsGetRun(nClass, &nChain, NULL);
	for (i = 0; i < nChain; i++)
	{
		ptNext = MonStatsGetRec(nNext);
		if (ptNext == NULL)
			break;
		if (ptNext->Level[0] > ptLevel->MonLvlEx[0] + 1)
			return nClass;
		nClass = nNext;
		nNext = ptNext->NextInClass;
	}
	return nClass;
}

BOOL __stdcall MonsterUnitTestBoss(HUNIT ptUnit)
{
	PTMONSTATS ptStats;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return 0;
	ptStats = MonStatsGetRec(UnitGetClass(ptUnit));
	if (ptStats == NULL)
		return 0;
	return ptStats->abFlags[MONSTATS_FLAG_primeevil >> 3] & gdwBitMasks[MONSTATS_FLAG_primeevil & 7];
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

#line 697
	D2ASSERT(UnitGetType (hMonster) == UNIT_MONSTER);
	MonsterTblsGetRun(UnitGetClass(hMonster), NULL, &nIndex);
#line 709
	D2ASSERT(nIndex < scnDirectionTableSize);
#line 710
	D2ASSERT(nIndex >= 0);
	*pnX = sgtDirectionTable[nIndex][0];
	*pnY = sgtDirectionTable[nIndex][1];
}

int __stdcall MonsterGetHirelingKind(HUNIT hUnit)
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

struct MONSTERSCALE
{
	int nStat;
	int nNightmareMul;
	int nNightmareDiv;
	int nHellMul;
	int nHellDiv;
};
static const MONSTERSCALE sgtMonsterScale[3] =
{
	{ 7, 1, 2, 1, 2 },
	{ 31, 10, 12, 10, 12 },
	{ 13, 10, 17, 10, 26 },
};
extern const int scnMonsterScale = arrsize(sgtMonsterScale);

void __stdcall MonsterApplyDifficulty(HUNIT hMonster, BOOL fExpansion, BYTE bDifficulty)
{
	PTMONSTATS ptMonStats;
	const MONSTERSCALE *ptScale;
	int i;
	int nValue;
	int nMul;
	int nDiv;

	if (!fExpansion && bDifficulty != 0 && UnitGetType(hMonster) == UNIT_MONSTER)
	{
		ptMonStats = MonStatsGetRec(UnitGetClass(hMonster));
		if (ptMonStats != NULL && ptMonStats->bAlign != 1)
		{
			ptScale = sgtMonsterScale;
			for (i = 0; i < arrsize(sgtMonsterScale); i++, ptScale++)
			{
				nValue = StatsUnitGetValue(hMonster, ptScale->nStat, 0);
				if (bDifficulty == 1)
				{
					nMul = ptScale->nNightmareMul;
					nDiv = ptScale->nNightmareDiv;
				}
				else
				{
					nMul = ptScale->nHellMul;
					nDiv = ptScale->nHellDiv;
				}
				StatsUnitSetValue(hMonster, ptScale->nStat, UnitCalcPercent(nValue, nMul, nDiv), 0);
			}
			StatsUnitSetValue(hMonster, STATS_LEVEL, ptMonStats->Level[0] + bDifficulty * 25, 0);
		}
	}
}
