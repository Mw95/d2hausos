/* The statement logic of this file follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Common\\Stats\\States.cpp"
#include "../D2Common.h"
#include "Macros.h"
#include "../UNITS/UnitRead.h"
#include "../DATATBLS/DataTbls.h"

static __inline BOOL StatesTestNumber(int nState)
{
	return nState >= 0 && nState < sgptDataTables->nNumStates;
}

static __inline DWORD StatesTestFlag(int nState, int nFlag)
{
	if (nState >= 0 && nState < sgptDataTables->nNumStates)
		return sgptDataTables->apdwStateFlags[nFlag][nState >> 5] & gdwBitMasks[nState & 31];
	return 0;
}

int StatesGetRowSize(void);

static __inline BOOL StatesTestUnitRow(HUNIT hUnit, DWORD *pdwRow)
{
	DWORD *pdwStates;
	int i;

	pdwStates = StatsUnitGetStateRow(hUnit);
	if (pdwStates == NULL)
		return FALSE;
	for (i = 0; i < StatesGetRowSize(); i++)
	{
		if (pdwRow[i] & pdwStates[i])
			return TRUE;
	}
	return FALSE;
}

static __inline void StatesClearUnitRow(HUNIT hUnit, DWORD *pdwRow)
{
	DWORD *pdwChanged;
	DWORD *pdwStates;
	int i;

	pdwChanged = StatsUnitGetChangedStateRow(hUnit);
	pdwStates = StatsUnitGetStateRow(hUnit);
	if (pdwChanged == NULL || pdwStates == NULL)
		return;
	for (i = 0; i < StatesGetRowSize(); i++)
	{
		pdwChanged[i] |= pdwRow[i] & pdwStates[i];
		pdwStates[i] &= ~pdwRow[i];
	}
	UnitRoomAddToChangedList(hUnit);
}

void __stdcall StatsUnitSetActiveStateBit(HUNIT hUnit, int nShift, BOOL fSet)
{
	if (!StatesTestNumber(nShift))
		return;
	StatsUnitSetStateBit(hUnit, nShift, fSet);
	UnitRoomAddToChangedList(hUnit);
}

DWORD __stdcall StatsGetState(HUNIT hUnit, DWORD dwShift)
{
	int eType;

	if (hUnit != NULL)
	{
		eType = UnitGetType(hUnit);
		if (eType >= 0 && (eType <= 1 || eType == UNIT_MISSILE) && StatesTestNumber(dwShift))
			return StatsUnitTestStateBit(hUnit, dwShift);
	}
	return 0;
}

void __stdcall StatsUnitSetActiveStateValue(HUNIT hUnit, int nShift, BOOL fSet)
{
	DWORD *pdwChanged;

	pdwChanged = StatsUnitGetChangedStateRow(hUnit);
	if (pdwChanged == NULL || !StatesTestNumber(nShift))
		return;
	if (fSet)
		pdwChanged[nShift >> 5] |= gdwBitMasks[nShift & 31];
	else
		pdwChanged[nShift >> 5] &= gdwInvBitMasks[nShift & 31];
	UnitRoomAddToChangedList(hUnit);
}

DWORD __stdcall StatsUnitTestActiveStateBit(HUNIT hUnit, int nShift)
{
	DWORD *pdwChanged;

	if (nShift >= 0 && nShift < sgptDataTables->nNumStates)
	{
		pdwChanged = StatsUnitGetChangedStateRow(hUnit);
		if (pdwChanged != NULL)
			return pdwChanged[nShift >> 5] & gdwBitMasks[nShift & 31];
	}
	return 0;
}

void __stdcall StatsUnitClearActiveStates(HUNIT hUnit)
{
	DWORD *pdwChanged;

	pdwChanged = StatsUnitGetChangedStateRow(hUnit);
	if (pdwChanged == NULL)
		return;
	memset(pdwChanged, 0, StatesGetRowSize() * sizeof(DWORD));
}

BOOL __stdcall StatsUnitTestAnyActiveState(HUNIT hUnit)
{
	DWORD *pdwChanged;
	int i;

	pdwChanged = StatsUnitGetChangedStateRow(hUnit);
	if (pdwChanged == NULL)
		return FALSE;
	for (i = 0; i < StatesGetRowSize(); i++)
	{
		if (pdwChanged[i] != 0)
			return TRUE;
	}
	return FALSE;
}

DWORD *__stdcall StatsUnitGetChangedFlags(HUNIT hUnit)
{
#line 153
	D2ASSERT(hUnit);
	return StatsUnitGetChangedStateRow(hUnit);
}

void __stdcall StatsUnitCommitPendingFlags(HUNIT hUnit, DWORD dwBoss)
{
	DWORD *pdwChanged;
	DWORD *pdwStates;
	int nRowSize;
	int i;

	pdwChanged = StatsUnitGetChangedStateRow(hUnit);
	pdwStates = StatsUnitGetStateRow(hUnit);
	if (pdwChanged == NULL || pdwStates == NULL)
		return;
	nRowSize = StatesGetRowSize();
	if (dwBoss)
	{
		for (i = 0; i < nRowSize; i++)
		{
			pdwChanged[i] |= pdwStates[i] & ~sgptDataTables->apdwStateFlags[STATEFLAG_BOSSSTAYDEATH][i];
			pdwStates[i] &= sgptDataTables->apdwStateFlags[STATEFLAG_BOSSSTAYDEATH][i];
		}
	}
	else if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		for (i = 0; i < nRowSize; i++)
		{
			pdwChanged[i] |= pdwStates[i] & ~sgptDataTables->apdwStateFlags[STATEFLAG_PLRSTAYDEATH][i];
			pdwStates[i] &= sgptDataTables->apdwStateFlags[STATEFLAG_PLRSTAYDEATH][i];
		}
	}
	else
	{
		for (i = 0; i < nRowSize; i++)
		{
			pdwChanged[i] |= pdwStates[i] & ~sgptDataTables->apdwStateFlags[STATEFLAG_MONSTAYDEATH][i];
			pdwStates[i] &= sgptDataTables->apdwStateFlags[STATEFLAG_MONSTAYDEATH][i];
		}
	}
	UnitRoomAddToChangedList(hUnit);
}

DWORD *__stdcall StatsUnitGetPendingFlags(HUNIT hUnit)
{
	return StatsUnitGetStateRow(hUnit);
}

DWORD __fastcall StatsGetFive(void)
{
	return StatesGetRowSize();
}

int StatesGetRowSize(void) /* FIT: external or static: no witness */
{
	return (sgptDataTables->nNumStates + 31) / 32;
}

BOOL __stdcall StatsTestStateInOverlayGroup(int nShift)
{
	return StatesTestFlag(nShift, STATEFLAG_AURA);
}

BOOL __stdcall StatsUnitTestOverlayGroup(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_AURA]);
}

BOOL __stdcall StatsTestStateLastSix(int nShift)
{
	return StatesTestFlag(nShift, STATEFLAG_PGSV);
}

BOOL __stdcall StatsUnitTestLastSix(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_PGSV]);
}

void __stdcall StatsUnitClearLastSix(HUNIT hUnit)
{
	StatesClearUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_PGSV]);
}

BOOL __stdcall StatsTestStateGroupB(int nShift)
{
	return sgptDataTables->apdwStateFlags[STATEFLAG_HIDE][nShift >> 5] & gdwBitMasks[nShift & 31];
}

BOOL __stdcall StatsUnitTestStateGroupB(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_HIDE]);
}

BOOL __stdcall StatsUnitTestHasAction(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_ACTIVE]);
}

BOOL __stdcall StatsUnitTestRemovedByHit(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_REMHIT]);
}

BOOL __stdcall StatsUnitTestDamageRaised(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_DAMBLUE]);
}

BOOL __stdcall StatsUnitTestDamageLowered(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_DAMRED]);
}

BOOL __stdcall StatsUnitTestToHitRaised(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_ATTBLUE]);
}

BOOL __stdcall StatsUnitTestToHitLowered(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_ATTRED]);
}

BOOL __fastcall StatsUnitTestFalse(HUNIT hUnit) /* FIT: uncalled, linked out; chosen for the fold order, no witness in 1.10; text of 1.03 - 1.06b */
{
	return FALSE;
}

BOOL __stdcall StatsUnitTestMatchState(HUNIT hUnit)
{
	if (hUnit == NULL)
		return FALSE;
	return (hUnit->dwFlags >> 3) & 1;
}

BOOL __stdcall StatsTestStateSharedList(int nShift)
{
	return StatesTestFlag(nShift, STATEFLAG_CURSE);
}

BOOL __stdcall StatsTestStateSharedListBase(int nShift)
{
	return StatesTestFlag(nShift, STATEFLAG_CURABLE);
}

BOOL __stdcall StatsUnitTestStateKept(HUNIT hUnit, int nShift)
{
	if (nShift < 0 || nShift >= sgptDataTables->nNumStates)
		return FALSE;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
		return sgptDataTables->apdwStateFlags[STATEFLAG_MONSTAYDEATH][nShift >> 5] & gdwBitMasks[nShift & 31];
	else
		return sgptDataTables->apdwStateFlags[STATEFLAG_PLRSTAYDEATH][nShift >> 5] & gdwBitMasks[nShift & 31];
}

BOOL __fastcall StatsUnitTestFormState(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_RESTRICT]);
}

BOOL __stdcall StatsUnitTestLightColor(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_BLUE]);
}

BOOL __stdcall StatsUnitTestArmorClassRaised(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_ARMBLUE]);
}

BOOL __stdcall StatsUnitTestFireResistRaised(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_RFBLUE]);
}

BOOL __stdcall StatsUnitTestColdResistRaised(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_RCBLUE]);
}

BOOL __stdcall StatsUnitTestLightResistRaised(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_RLBLUE]);
}

BOOL __stdcall StatsUnitTestPoisonResistRaised(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_RPBLUE]);
}

BOOL __stdcall StatsUnitTestArmorClassLowered(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_ARMRED]);
}

BOOL __stdcall StatsUnitTestFireResistLowered(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_RFRED]);
}

BOOL __stdcall StatsUnitTestColdResistLowered(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_RCRED]);
}

BOOL __stdcall StatsUnitTestLightResistLowered(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_RLRED]);
}

BOOL __stdcall StatsUnitTestPoisonResistLowered(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_RPRED]);
}

BOOL __stdcall StatsUnitTestOwnedState(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_EXP]);
}

BOOL __stdcall StatsTestStateOwned(int nShift)
{
	return StatesTestFlag(nShift, STATEFLAG_EXP);
}

BOOL __stdcall StatsUnitTestStateGroupA(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_SHATTER]);
}

BOOL __stdcall StatsTestStateGroupA(int nShift)
{
	return StatesTestFlag(nShift, STATEFLAG_SHATTER);
}

BOOL __stdcall StatsUnitTestRegenBaseOnly(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_LIFE]);
}

BOOL __stdcall StatsUnitTestStateGroupC(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_UDEAD]);
}

BOOL __stdcall StatsUnitTestNoColors(HUNIT hUnit)
{
	return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[STATEFLAG_GREEN]);
}

BOOL __stdcall StatsUnitTestStateFlag(HUNIT hUnit, int nFlag)
{
	if (hUnit != NULL && nFlag >= 0 && nFlag < NUM_STATE_FLAGS)
		return StatesTestUnitRow(hUnit, sgptDataTables->apdwStateFlags[nFlag]);
	return FALSE;
}

BOOL __stdcall StatsUnitsTestSameAlignment(HUNIT hUnitA, HUNIT hUnitB)
{
	DWORD dwAlignmentA, dwAlignmentB;

	if (hUnitA == NULL || hUnitB == NULL)
		return FALSE;
	if (hUnitA == hUnitB)
		return TRUE;
	dwAlignmentA = StatsUnitGetAlignment(hUnitA);
	dwAlignmentB = StatsUnitGetAlignment(hUnitB);
	switch (dwAlignmentA)
	{
	case 0:
		if (dwAlignmentB == 2)
			return FALSE;
		if (dwAlignmentB == 1)
			return FALSE;
		if (dwAlignmentB == 0)
			return TRUE;
		break;
	case 1:
		return FALSE;
	case 2:
		if (dwAlignmentB == 2)
			return TRUE;
		break;
	}
	return FALSE;
}
