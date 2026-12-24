#ifndef D2RE_D2GAME_UNITREAD_H
#define D2RE_D2GAME_UNITREAD_H

__inline DWORD UnitGetType(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return 6;
	return ptUnit->eType;
}

__inline DWORD UnitGetId(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return -1;
	return ptUnit->dwId;
}

__inline int UnitGetClass(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return -1;
	return ptUnit->dwClassId;
}

__inline D2POOLSYSTEM *UnitReadMemPool(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	return ptUnit->pMemPool;
}

__inline DWORD UnitGetMode(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	return ptUnit->dwMode;
}

__inline MONSTERDATA *UnitReadMonsterData(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
		return ptUnit->uTypeData.ptMonsterData;
	return NULL;
}

__inline AIGENERAL *MonsterReadAi(UNIT *ptUnit)
{
	MONSTERDATA *ptMonster;

	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		ptMonster = ptUnit->uTypeData.ptMonsterData;
		if (ptMonster != NULL)
			return ptMonster->ptAi;
		else
			return NULL;
	}
	else
		return NULL;
}

__inline BOOL UnitReadFlag0(UNIT *ptUnit, DWORD dwFlag)
{
	if (ptUnit == NULL)
		return FALSE;
	return (ptUnit->dwFlags0 & dwFlag) != 0;
}

__inline BOOL UnitReadFlag(UNIT *ptUnit, DWORD dwFlag)
{
	if (ptUnit == NULL)
		return FALSE;
	return (ptUnit->dwFlags & dwFlag) != 0;
}

__inline void UnitSetFlag0(UNIT *ptUnit, DWORD dwFlag)
{
	if (ptUnit != NULL)
		ptUnit->dwFlags0 |= dwFlag;
}

__inline void SkillsSetDone(UNIT *hUnit)
{
	UnitSetFlag0(hUnit, 64);
}

__inline void UnitClearFlag0(UNIT *ptUnit, DWORD dwFlag)
{
	if (ptUnit != NULL)
		ptUnit->dwFlags0 &= ~dwFlag;
}

__inline void UnitSetFlag(UNIT *ptUnit, DWORD dwFlag)
{
	if (ptUnit != NULL)
		ptUnit->dwFlags |= dwFlag;
}

static __inline void *PlayerReadQuestRecord(GAME *ptGame, UNIT *hPlayer)
{
	return (UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
}

static __inline WORD *PlayerReadWaypoints(GAME *ptGame, UNIT *hPlayer)
{
	return (UnitGetPlrInfo(hPlayer))->apwWaypoints[ptGame->bDifficultyLevel];
}

__inline void *UnitReadInventory(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return NULL;
	return ptUnit->ptInventory;
}

__inline void UnitClearFlag(UNIT *ptUnit, DWORD dwFlag)
{
	if (ptUnit != NULL)
		ptUnit->dwFlags &= ~dwFlag;
}

#endif
