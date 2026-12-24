/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Monsters\\MonsterRand.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "../DATATBLS/DataTbls.h"
#include "../DRLG/Drlg.h"
#include "../UNITS/UnitsLocal.h"

#define NUM_COMPONENTS	16

#define CODE4(a, b, c, d)	((DWORD)(BYTE)(a) | ((DWORD)(BYTE)(b) << 8) | ((DWORD)(BYTE)(c) << 16) \
	| ((DWORD)(BYTE)(d) << 24))
static DWORD sgadwAct2SkeletonCodes[40] =
{
	CODE4('l', 'i', 't', ' '), CODE4('l', 'i', 't', ' '), CODE4('d', 'e', 's', ' '), CODE4('d', 'e', 's', ' '), CODE4('h', 'v', 'y', ' '), CODE4('h', 'v', 'y', ' '), CODE4('h', 'v', 'y', ' '), CODE4('l', 'i', 't', ' '),
	CODE4('d', 'e', 's', ' '), CODE4('h', 'v', 'y', ' '), CODE4('a', 'x', 'e', ' '), CODE4('a', 'x', 'e', ' '), CODE4('f', 'l', 'a', ' '), CODE4('f', 'l', 'a', ' '), CODE4('h', 'a', 'x', ' '), CODE4('h', 'a', 'x', ' '),
	CODE4('m', 'a', 'c', ' '), CODE4('m', 'a', 'c', ' '), CODE4('s', 'c', 'm', ' '), CODE4('s', 'c', 'm', ' '), 0, CODE4('b', 'u', 'c', ' '), CODE4('l', 'r', 'g', ' '), CODE4('k', 'i', 't', ' '),
	CODE4('s', 'm', 'l', ' '), 0, 0, 0, 0, 0, 0, 0,
	0, 0, CODE4('l', 'i', 't', ' '), CODE4('d', 'e', 's', ' '), CODE4('h', 'v', 'y', ' '), CODE4('l', 'i', 't', ' '), CODE4('m', 'e', 'd', ' '), CODE4('h', 'v', 'y', ' '),
};

static DWORD *sgapdwAct2Skeleton[NUM_COMPONENTS] =
{
	&sgadwAct2SkeletonCodes[0], &sgadwAct2SkeletonCodes[37], &sgadwAct2SkeletonCodes[7], &sgadwAct2SkeletonCodes[7],
	&sgadwAct2SkeletonCodes[7], &sgadwAct2SkeletonCodes[10], NULL, &sgadwAct2SkeletonCodes[20],
	&sgadwAct2SkeletonCodes[25], &sgadwAct2SkeletonCodes[25], NULL, NULL,
	NULL, NULL, NULL, NULL,
};

static DWORD sgadwAct2SkArcherCodes[15] =
{
	CODE4('l', 'i', 't', ' '), CODE4('d', 'e', 's', ' '), CODE4('h', 'v', 'y', ' '), 0, 0, 0, 0, 0,
	0, 0, 0, CODE4('l', 'i', 't', ' '), CODE4('d', 'e', 's', ' '), CODE4('h', 'v', 'y', ' '), CODE4('s', 'b', 'w', ' '),
};

static DWORD *sgapdwAct2SkArcher[NUM_COMPONENTS] =
{
	&sgadwAct2SkArcherCodes[0], &sgadwAct2SkeletonCodes[37], &sgadwAct2SkArcherCodes[0], &sgadwAct2SkArcherCodes[0],
	&sgadwAct2SkArcherCodes[0], NULL, &sgadwAct2SkArcherCodes[14], NULL,
	&sgadwAct2SkArcherCodes[3], &sgadwAct2SkArcherCodes[3], NULL, NULL,
	NULL, NULL, NULL, NULL,
};

static __inline int UnitReadBaseClass(PTUNIT ptUnit)
{
	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return -1;
	return MonStatsGetBaseClass(UnitGetClass(ptUnit));
}

DWORD __stdcall MonsterRandGetComponentTableByte(PTUNIT ptUnit, DWORD nComponent)
{
	PTMONSTATS2TXT ptMonStats2;

	if (UnitGetType(ptUnit) == UNIT_MONSTER && nComponent < NUM_COMPONENTS)
	{
		ptMonStats2 = MonStats2GetRec(UnitGetClass(ptUnit));
		if (ptMonStats2 != NULL)
			return ptMonStats2->abNumVariants[nComponent];
	}
	return 0;
}

DWORD __fastcall MonsterRandGetComponentWeight(int nClass, DWORD nComponent)
{
	PTMONSTATS2TXT ptMonStats2;

	if (nComponent >= NUM_COMPONENTS)
		return 0;
	ptMonStats2 = MonStats2GetRec(nClass);
	if (ptMonStats2 == NULL)
		return 0;
	return ptMonStats2->abNumVariants[nComponent];
}

DWORD __stdcall MonsterRandGetComponentCode(PTUNIT hUnit, DWORD nComponent, DWORD nVariation)
{
	PTMONSTATS2TXT ptMonStats2;
	DWORD dwCode;
	PTGAMEROOM hRoom;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		if (nComponent >= NUM_COMPONENTS)
			return 0;
		ptMonStats2 = MonStats2GetRec(UnitGetClass(hUnit));
		if (ptMonStats2 == NULL)
			return 0;
		if (ptMonStats2->abNumVariants[nComponent] <= nVariation)
			return 0;
		dwCode = DataTblsGetCompCode(ptMonStats2->abVariants[nComponent][nVariation]);
		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom != NULL && DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) == 1)
		{
			switch (MonStatsCheckClass(UnitReadBaseClass(hUnit)))
			{
			case 0:
				if (sgapdwAct2Skeleton[nComponent] != NULL)
					dwCode = sgapdwAct2Skeleton[nComponent][nVariation];
				break;
			case 170:
				if (sgapdwAct2SkArcher[nComponent] != NULL)
					dwCode = sgapdwAct2SkArcher[nComponent][nVariation];
				break;
			}
		}
		return dwCode;
	}
	return 0;
}

DWORD __stdcall MonsterRandGetClassComponentCode(DWORD nClass, DWORD nComponent, DWORD nVariation)
{
	PTMONSTATS2TXT ptMonStats2;

	if (nComponent >= NUM_COMPONENTS)
		return 0;
	ptMonStats2 = MonStats2GetRec(nClass);
	if (ptMonStats2 == NULL)
		return 0;
	if (ptMonStats2->abNumVariants[nComponent] <= nVariation)
		return 0;
	return DataTblsGetCompCode(ptMonStats2->abVariants[nComponent][nVariation]);
}
