/* The statement logic of the functions that make, count and free the regions and populate the rooms follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterRegion.cpp"

#include "../D2game.h"
#include "Monster.h"
#include "MonsterRead.h"
#include "MonsterUnique.h"
#include "../UNIT/SUnit.h"
#include "MonsterChoose.h"

__inline void MonsterRegionChooseKinds(D2SEED *ptSeed, BOOL fNightmare, LEVELDATAREC *ptLevel, MONREGION *ptRegion)
{
	MONPOPSLOT *ptSlot;
	MONSTATS *ptStats;
	short anClasses[25];
	short nClass;
	int nKinds;
	int nLeft;
	DWORD nPick;
	int nTry;
	int i;

	nKinds = ptLevel->NumMon;
	if (nKinds > 13)
		nKinds = 13;
	nLeft = ptLevel->bNumMon;
	if (fNightmare)
		nLeft = ptLevel->bNumNMon;
	if (nKinds > nLeft)
		nKinds = nLeft;
	ptSlot = ptRegion->atSlots;
	if (fNightmare)
	{
		for (i = 0; i < ptLevel->bNumNMon; i++)
			anClasses[i] = ptLevel->nmon[i];
	}
	else
	{
		for (i = 0; i < ptLevel->bNumMon; i++)
			anClasses[i] = ptLevel->mon[i];
	}
	for (i = 0; i < nKinds && nLeft > 0; i++)
	{
		nPick = GameRoll(ptSeed, nLeft);
		nClass = anClasses[nPick];
		if (i == 0 && ptLevel->rangedspawn)
		{
			for (nTry = 0; nTry < 20; nTry++)
			{
				if (MonStatsTestFlag(MonStatsGetRec(nClass), MONSTATS_FLAG_rangedtype))
					break;
				nPick = SeedRoll(ptSeed, nLeft);
				nClass = anClasses[nPick];
			}
		}
		nLeft--;
		if ((int)nPick < nLeft)
			memmove(&anClasses[nPick], &anClasses[nPick + 1], (nLeft - nPick) * sizeof(anClasses[0]));
		ptStats = MonStatsGetRec(nClass);
		if (MonStatsTestFlag(ptStats, MONSTATS_FLAG_isSpawn))
		{
			ptSlot->nClass = nClass;
			ptSlot->bRarity = ptStats->Rarity;
			ptRegion->bRarity += ptStats->Rarity;
			ptRegion->bNumSpawnSlots++;
			ptRegion->bNumLevelSlots++;
			ptSlot++;
		}
	}
}

void __fastcall MonsterRegionsNew(D2POOLSYSTEM *pMemPool, MONREGION **pptRegions, D2SEED *ptSeed, DWORD dwSeed, BYTE bDifficulty, BOOL fExpansion)
{
	DIFFICULTYLEVELSTXT *pctDifficultyLevel;
	LEVELDATAREC *ptLevel;
	MONREGION *ptRegion;
	MONPOPSLOT *ptSlot;
	int nLevelId;
	int i;

	SeedSet(ptSeed, dwSeed);
	pptRegions++;
	pctDifficultyLevel = DataTblsGetDifficultyLevel(bDifficulty);
#line 131
	D2WARN(pctDifficultyLevel);
	for (nLevelId = 1; nLevelId < sgptDataTables->nLevelData; nLevelId++)
	{
#line 135
		ptRegion = (MONREGION *)D2ALLOCPOOL(pMemPool, sizeof(MONREGION));
		memset(ptRegion, 0, sizeof(*ptRegion));
		ptLevel = LvlTblsGetLevelData(nLevelId);
		ptRegion->bAct = ptLevel->Act;
		ptRegion->nLevelId = nLevelId;
		ptRegion->dwMonDen = ptLevel->MonDen[bDifficulty];
		ptRegion->bMonUMin = ptLevel->MonUMin[bDifficulty];
		ptRegion->bMonUMax = ptLevel->MonUMax[bDifficulty];
		ptRegion->bMonWndr = ptLevel->MonWndr;
		ptRegion->bQuest = ptLevel->Quest;
		ptRegion->nTrapRoll = -1;
		ptRegion->nRooms = -1;
		if (fExpansion)
		{
			ptRegion->nMonLvl = ptLevel->MonLvlEx[bDifficulty];
			ptRegion->nMonLvl2 = ptLevel->MonLvlEx[bDifficulty];
		}
		else
		{
			ptRegion->nMonLvl = ptLevel->MonLvl[bDifficulty];
			ptRegion->nMonLvl2 = ptLevel->MonLvl[bDifficulty];
		}
		MonsterRegionChooseKinds(ptSeed, bDifficulty > 0, ptLevel, ptRegion);
		ptSlot = ptRegion->atSlots;
		for (i = 0; i < ptRegion->bNumLevelSlots; i++)
		{
			MonsterChooseComponents(ptSeed, ptSlot, 3);
			ptSlot++;
		}
		*pptRegions = ptRegion;
		pptRegions++;
	}
}

void __fastcall MonsterRegionsFree(D2POOLSYSTEM *pMemPool, MONREGION **pptRegions)
{
	int i;

	pptRegions++;
	for (i = 1; i < sgptDataTables->nLevelData; pptRegions++, i++)
	{
		if (*pptRegions != NULL)
#line 197
			D2FREEPOOL(pMemPool, *pptRegions);
	}
}

MONREGION *__fastcall MonsterRegionGet(MONREGION **pptRegions, int nLevelId)
{
	return pptRegions[nLevelId];
}

MONPOPSLOT *__fastcall MonsterRegionAddClass(MONREGION **pptRegions, GAMEROOM *hRoom, UNIT *hUnit)
{
	MONSTATS2TXT *ptStats2;
	MONREGION *ptRegion;
	MONPOPSLOT *ptSlot;
	int nClassId;
	int nClass;
	int nLevelId;
	int i;

	nClassId = UnitGetClass(hUnit);
	nClass = (short)nClassId;
	switch (MonStatsCheckClass(nClass))
	{
	case 195:
	case 196:
	case 294:
	case 296:
		return NULL;
	}
	nLevelId = DungeonRoomGetLevelId(hRoom);
	if (pptRegions[nLevelId] == NULL)
		return NULL;
	ptRegion = pptRegions[nLevelId];
	ptSlot = ptRegion->atSlots;
	for (i = 0; i < ptRegion->bNumSpawnSlots; i++)
	{
		if (ptSlot->nClass == (short)nClassId)
			return ptSlot;
		ptSlot++;
	}
	if (i >= 13)
		return NULL;
	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 != NULL && ptStats2->TotalPieces > 2)
	{
		ptSlot->nClass = (short)nClassId;
		ptRegion->bNumSpawnSlots++;
		MonsterChooseComponents(&hUnit->tSeed, ptSlot, 3);
	}
	return ptSlot;
}

void __fastcall MonsterRegionsInit(GAME *ptGame)
{
	D2SEED tSeed;
	DWORD dwSeed;

	SeedInit(&tSeed);
	dwSeed = SeedStep(&ptGame->tSeed);
	SeedSet(&tSeed, dwSeed);
	ptGame->dwMonRegionSeed = dwSeed;
	MonsterRegionsNew(ptGame->pMemPool, ptGame->aptMonRegions, &tSeed, dwSeed, ptGame->bDifficultyLevel, ptGame->fExpansion);
}

void __fastcall MonsterRegionAdd(MONREGION **pptRegions, GAMEROOM *hRoom, UNIT *hUnit, BOOL fNoCount)
{
	if (fNoCount)
	{
		MonsterSetFlags(hUnit, AIFLAG_02, TRUE);
		return;
	}
	pptRegions[DungeonRoomGetLevelId(hRoom)]->nMonsters++;
}

void __fastcall MonsterRegionModeChange(MONREGION **pptRegions, UNIT *hUnit, int nAlignOld, int nAlignNew)
{
	MONREGION *ptRegion;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	if (SUnitIsDead(hUnit))
		return;
	if (MonsterTestFlags(hUnit, AIFLAG_02))
		return;
	ptRegion = pptRegions[MonsterGetLevelId(hUnit)];
	if (ptRegion == NULL)
		return;
	if (ptRegion->bQuest)
		return;
	if (nAlignOld == nAlignNew)
		return;
	if (nAlignOld == 0 && (nAlignNew == 1 || nAlignNew == 2))
		ptRegion->nMonsters--;
	if (nAlignNew == 0 && nAlignOld != 4)
		ptRegion->nMonsters++;
}

void __fastcall MonsterRegionAddKilled(MONREGION **pptRegions, UNIT *hUnit)
{
	MONREGION *ptRegion;

	if (MonsterTestFlags(hUnit, AIFLAG_02))
		return;
	ptRegion = pptRegions[MonsterGetLevelId(hUnit)];
	if (StatsUnitGetAlignment(hUnit) == 0)
		ptRegion->nMonstersKilled++;
}

void __fastcall MonsterRegionRemoveKilled(MONREGION **pptRegions, UNIT *hUnit)
{
	MONREGION *ptRegion;

	if (MonsterTestFlags(hUnit, AIFLAG_02))
		return;
	ptRegion = pptRegions[MonsterGetLevelId(hUnit)];
	if (StatsUnitGetAlignment(hUnit) == 0)
		ptRegion->nMonstersKilled--;
}

void __fastcall MonsterRegionRemove(MONREGION **pptRegions, int nLevel, int nLevelOld, int nAlign, BOOL fDead, BOOL fNoCount, UNIT *hUnit)
{
	MONREGION *ptRegion;
	MONREGION *ptRegionOld;

	ptRegion = pptRegions[nLevel];
	ptRegionOld = pptRegions[nLevelOld];
	if (hUnit)
	{
		if (ptRegionOld != ptRegion)
			MonsterSetLevelId(hUnit, nLevel);
		if (fNoCount)
			return;
		if (StatsUnitGetAlignment(hUnit) != 0)
			return;
		ptRegionOld->nMonsters--;
		if (MonsterUniqueTestFlags(hUnit, 1))
			ptRegionOld->nUniques--;
		return;
	}
	if (!fNoCount && !fDead && !nAlign)
		ptRegion->nMonsters--;
}
