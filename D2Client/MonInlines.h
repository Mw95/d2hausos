#ifndef MONINLINES_H
#define MONINLINES_H

static __inline int UnitGetMode(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	return ptUnit->dwMode;
}

static __inline BOOL UnitReadFlag(UNIT *ptUnit, DWORD dwFlag)
{
	if (ptUnit == NULL)
		return FALSE;
	return (ptUnit->dwFlags & dwFlag) != 0;
}

static __inline BOOL UnitReadFlag0(UNIT *ptUnit, DWORD dwFlag)
{
	if (ptUnit == NULL)
		return FALSE;
	return (ptUnit->dwFlags0 & dwFlag) != 0;
}

__inline void __fastcall UnitSetFlag0(UNIT *ptUnit, DWORD dwMask, BOOL fSet)
{
	if (ptUnit == NULL)
		return;
	if (fSet)
		ptUnit->dwFlags0 |= dwMask;
	else
		ptUnit->dwFlags0 &= ~dwMask;
}

static __inline struct MONSTATS *UnitGetMonStats(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return NULL;
	return DataTblsGetMonStats(ptUnit->dwClassId);
}

static __inline DWORD MonsterReadFlag(UNIT *ptUnit, WORD wMask)
{
	return UnitGetType(ptUnit) == UNIT_MONSTER && MonsterData(ptUnit) != NULL ? MonsterData(ptUnit)->wFlags & wMask : 0;
}

static __inline void MonsterSetFlagBits(UNIT *ptUnit, WORD wMask)
{
	if (ptUnit != NULL && ptUnit->eType == UNIT_MONSTER && MonsterData(ptUnit) != NULL)
		MonsterData(ptUnit)->wFlags |= wMask;
}

__inline PTMONSTATS2TXT __fastcall MonStats2GetRec(int nClass)
{
	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return NULL;
	return DataTblsGetMonStats2(sgptDataTables->ptMonsterStats[nClass].MonStatsEx);
}

#define MONSTATS_TESTFLAG(ptRec, nFlag)	((ptRec)->abFlags[(nFlag) >> 3] & gdwBitMasks[(nFlag) & 7])

static __inline DWORD __fastcall BitTest(BYTE *pbBits, int nBit)
{
	return pbBits[nBit >> 3] & gdwBitMasks[nBit & 7];
}

static __inline DWORD MonStatsTestFlag(struct MONSTATS *ptRec, int nFlag)
{
	if (ptRec == NULL)
		return 0;
	return ptRec->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

static __inline PTMONSTATS2TXT UnitGetMonStats2(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return NULL;
	return MonStats2GetRec(ptUnit->dwClassId);
}

static __inline DWORD MonStats2TestFlag(PTMONSTATS2TXT ptRec, int nFlag)
{
	if (ptRec == NULL)
		return 0;
	return ptRec->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

static __inline DWORD MonStats2TestMode(PTMONSTATS2TXT ptRec, int nMode)
{
	if (ptRec == NULL)
		return 0;
	return ptRec->abModes[nMode >> 3] & gdwBitMasks[nMode & 7];
}

#define MonStats2TestClassMode(nClass, nMode) MonStats2TestClassModeT((int)(nClass), (nMode))
template <class T> __inline DWORD __fastcall MonStats2TestClassModeT(T nClass, int nMode)
{
	PTMONSTATS2TXT ptRec;

	ptRec = MonStats2GetRec(nClass);
	if (ptRec == NULL)
		return 0;
	return ptRec->abModes[nMode >> 3] & gdwBitMasks[nMode & 7];
}

static __inline DWORD MonStats2TestModeMoving(PTMONSTATS2TXT ptRec, int nMode)
{
	if (ptRec == NULL)
		return 0;
	return ptRec->abModesMoving[nMode >> 3] & gdwBitMasks[nMode & 7];
}

static __inline DWORD MonStatsTestClassFlag(int nClass, int nFlag)
{
	struct MONSTATS *ptRec;

	ptRec = DataTblsGetMonStats(nClass);
	if (!ptRec)
		return 0;
	return ptRec->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

static __inline D2SEED *UnitReadSeed(UNIT *ptUnit)
{
	return (D2SEED *)&ptUnit->tSeed;
}

static __inline int MonStatsCheckClass(int nClass)
{
	return nClass >= 0 && nClass < sgptDataTables->nMonsterStats ? nClass : -1;
}

static __inline int MonsterGetBaseClass(UNIT *ptUnit)
{
	int nClass;

	nClass = -1;
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
		nClass = MonStatsGetBaseClass(ptUnit->dwClassId);
	return MonStatsCheckClass(nClass);
}

#include "UNIT/MissileSpawn.h"

UNIT *__fastcall SkillsSpawnMissileTowardAim(UNIT *ptUnit, int nMissile, int nSkill, int nLevel);
#endif
