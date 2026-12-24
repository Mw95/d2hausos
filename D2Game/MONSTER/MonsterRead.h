#ifndef D2RE_D2GAME_MONSTERREAD_H
#define D2RE_D2GAME_MONSTERREAD_H

__inline int MonsterGetClassBase(UNIT *hUnit)
{
	int nClass;
	MONSTATS *ptStats;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		nClass = hUnit->dwClassId;
		ptStats = nClass >= 0 && nClass < sgptDataTables->nMonsterStats ? sgptDataTables->ptMonsterStats + nClass : NULL;
		if (ptStats == NULL)
			return nClass;
		return ptStats->nBaseId;
	}
	return -1;
}

__inline DWORD MonStats2ReadModeFlag(int nClass, int nFlag)
{
	MONSTATS2TXT *ptStats2;

	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abModes[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

__inline DWORD MonStatsReadFlag(int nClass, int nFlag)
{
	MONSTATS *ptStats;

	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return 0;
	return ptStats->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

__inline THREATNODE **MonsterReadThreats(UNIT *ptUnit)
{
	MONSTERDATA *ptMonster;

	if (ptUnit == NULL || ptUnit->eType != UNIT_MONSTER)
		return NULL;
	ptMonster = ptUnit->uTypeData.ptMonsterData;
	return ptMonster != NULL ? ptMonster->pptThreats : NULL;
}

__inline void MonsterSetComponent(UNIT *ptUnit, int nComponent, BYTE bVariant)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(ptUnit);
	if (ptMonster != NULL)
		ptMonster->abComponentVariations[nComponent] = bVariant;
}

__inline D2SEED *RoomReadSeed(GAMEROOM *hRoom)
{
	return hRoom != NULL ? &hRoom->tSeed : NULL;
}

__inline DWORD MonStats2ReadFlag(int nClass, int nFlag)
{
	MONSTATS2TXT *ptStats2;

	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

__inline int MonStatsCheckClass(int nClass)
{
	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return -1;
	else
		return nClass;
}

__inline DWORD MonStats2ReadMode(int nClass, int nFlag)
{
	MONSTATS2TXT *ptStats2;

	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		ptStats2 = NULL;
	else
		ptStats2 = MonStats2GetRow(sgptDataTables->ptMonsterStats[nClass].MonStatsEx);
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abModes[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

__inline BOOL GameHasLadderRules(GAME *ptGame)
{
	if (!ptGame->bGameType && !ptGame->fLadder)
		return FALSE;
	return TRUE;
}

__inline struct MONMODEDATA *MonsterReadModeData(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		if (ptUnit->uTypeData.ptMonsterData)
			return ptUnit->uTypeData.ptMonsterData->ptModeData;
		return NULL;
	}
	return NULL;
}

__inline MONSTATS *MonsterReadStats(UNIT *ptUnit)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(ptUnit);
	return ptMonster != NULL ? ptMonster->ptMonStats : NULL;
}

__inline DRLGLOGICNODE *MonsterReadArea(UNIT *ptUnit)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(ptUnit);
	return ptMonster != NULL ? ptMonster->ptArea : NULL;
}

__inline int SeedRollFrom(D2SEED *ptSeed, int nLow, int nHigh)
{
	return nLow + SeedRoll(ptSeed, nHigh - nLow);
}

__inline BYTE MonsterReadComponent(UNIT *hUnit, int nComponent)
{
	MONSTERDATA *ptMonster;

	ptMonster = UnitReadMonsterData(hUnit);
	if (ptMonster != NULL)
		return ptMonster->abComponentVariations[nComponent];
	return 0;
}

#endif
