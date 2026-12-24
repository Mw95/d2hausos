#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\GAME\\RosterPets.cpp"
#include "../D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include "TblInlines.h"

static ROSTERPET *sgptRosterPets;

BOOL RosterPetsTestHostile(UNIT *ptUnit, UNIT *ptOther);
static ROSTERPET *RosterPetsFindPet(DWORD dwUnitId);

void __fastcall RosterPetsFreeAll(void)
{
	ROSTERPET *ptPet = sgptRosterPets;
	ROSTERPET *ptNext;

	if (ptPet)
	{
		do
		{
			ptNext = ptPet->ptNext;
#line 47
			D2FREE2(ptPet);
			ptPet = ptNext;
		}
		while (ptNext);
	}
	sgptRosterPets = NULL;
}

static void RosterPetsFreeOtherHireling(DWORD dwId)
{
	ROSTERPET *ptPet = sgptRosterPets;
	ROSTERPET *ptPrev = NULL;

	for (; ptPet; ptPet = ptPet->ptNext)
	{
		if (ptPet->nClassId == 7 && ptPet->dwUnitId != dwId)
		{
			if (ptPrev)
				ptPrev->ptNext = ptPet->ptNext;
			else
				sgptRosterPets = ptPet->ptNext;
#line 89
			D2FREE2(ptPet);
			return;
		}
		ptPrev = ptPet;
	}
}

/* FIT: __inline, because 1.10 expands it in RosterPetsAddOrUpdateInfo (extern: SCmd.cpp calls the copy) */
extern __inline void __fastcall RosterPetsAddOrUpdate(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass)
{
	ROSTERPET *ptPet;

	if (dwKind == 7)
		RosterPetsFreeOtherHireling(dwId);
	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (ptPet)
	{
		ptPet->dwOwnerId = dwOwner;
		ptPet->nKind = dwKind;
		ptPet->nClassId = dwClass;
		ptPet->fGone = 0;
		return;
	}
#line 122
	ptPet = (ROSTERPET *)D2ALLOC2(sizeof(ROSTERPET));
	memset(ptPet, 0, sizeof(ROSTERPET));
	ptPet->dwUnitId = dwId;
	ptPet->dwOwnerId = dwOwner;
	ptPet->nKind = dwKind;
	ptPet->nClassId = dwClass;
	ptPet->dwLifePercent = 100;
	ptPet->ptNext = sgptRosterPets;
	sgptRosterPets = ptPet;
}

void __fastcall RosterPetsAddOrUpdateInfo(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass, ROSTERPETARGS *ptArgs)
{
	ROSTERPET *ptPet;
	MONUNIQUE100B4080 tUnique;
	UNIT *ptUnit;

	if (dwKind == 7)
		RosterPetsFreeOtherHireling(dwId);
	ptPet = RosterPetsFindPet(dwId);
	RosterPetsAddOrUpdate(dwId, dwOwner, dwKind, dwClass);
	ptPet = RosterPetsFindPet(dwId);
#line 149
	D2ASSERT(ptPet);
	ptPet->dwUnitId = dwId;
	ptPet->dwOwnerId = dwOwner;
	ptPet->nKind = dwKind;
	ptPet->tInfo.field_00 = ptArgs->field_00;
	ptPet->tInfo.field_04 = ptArgs->field_04;
	ptPet->tInfo.field_08 = ptArgs->field_08;
	if (dwKind == 7)
	{
		tUnique.dwSeed = ptArgs->field_00;
		tUnique.wNameString = (WORD)ptArgs->field_04;
		ptUnit = UnitGetFromId(dwId, UNIT_MONSTER);
		if (ptUnit)
		{
			MonsterApplyPetRecord(ptUnit, &tUnique);
			UnitSetAlive(ptUnit);
			MonsterCreateLight(ptUnit);
			UnitSetMode(ptUnit, 1);
		}
	}
}

void __fastcall RosterPetsRemove(DWORD dwId)
{
	ROSTERPET *ptPet;
	ROSTERPET *ptPrev = NULL;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
	{
		if (ptPet->dwUnitId == dwId)
		{
			if (ptPet->nKind == 7 && ptPet->dwOwnerId == UnitGetId(UnitGetPlayer()))
			{
				ptPet->fGone = 1;
				return;
			}
			if (ptPrev)
				ptPrev->ptNext = ptPet->ptNext;
			else
				sgptRosterPets = ptPet->ptNext;
#line 209
			D2FREE2(ptPet);
			return;
		}
		ptPrev = ptPet;
	}
}

/* STAND-IN: dead function: no caller in 1.10 (the only live function with its calls, RosterPetsGetOwnerRelation, tests the type of the pet between them); 1.14d has it without a caller (00478d10, exact by its compiler); all assert lines round it are 1.10's, 209 to 549 (name ours) */
int __fastcall RosterPetsTestOwner(DWORD dwId)
{
	ROSTERPET *ptPet;
	DWORD dwPlayerId;
	WORD wParty;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (ptPet) {
		dwPlayerId = UnitGetId(UnitGetPlayer());
		if (ptPet->dwOwnerId == dwPlayerId)
			return 1;
		wParty = RosterGetSharedParty(RosterFindEntry(dwPlayerId));
		if (wParty == 65535)
			return 0;
		if (wParty == RosterGetSharedParty(RosterFindEntry(ptPet->dwOwnerId)))
			return 2; }
	return 0;
}

int __fastcall RosterPetsGetOwnerRelation(DWORD dwId)
{
	ROSTERPET *ptPet;
	PTPETTYPETXT ptType;
	DWORD dwPlayerId;
	WORD wParty;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (ptPet) {
		ptType = DataTblsGetPetType(ptPet->nKind);
		if (!ptType)
			return 3;
		if (!(ptType->abFlags[0] & gdwBitMasks[PETTYPETXT_FLAG_automap]))
			return 3;
		dwPlayerId = UnitGetId(UnitGetPlayer());
		if (ptPet->dwOwnerId == dwPlayerId)
			return 1;
		wParty = RosterGetSharedParty(RosterFindEntry(dwPlayerId));
		if (wParty == 65535)
			return 0;
		if (wParty == RosterGetSharedParty(RosterFindEntry(ptPet->dwOwnerId)))
			return 2; }
	return 0;
}

ROSTERPETARGS * __fastcall RosterPetsFindInfo(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	return ptPet ? &ptPet->tInfo : NULL;
}

static ROSTERPET *RosterPetsFindPet(DWORD dwUnitId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwUnitId)
			return ptPet;
	return NULL;
}

BOOL RosterPetsTestHostile(UNIT *ptUnit, UNIT *ptOther)
{
	ROSTERPET *ptPet;
	DWORD dwId;

	ptPet = RosterPetsFindPet(UnitGetId(ptOther));
	if (!ptOther || !ptUnit)
		return TRUE;
	dwId = UnitGetId(ptUnit);
	if (!ptPet)
	{
		if (UnitGetType(ptUnit) != UNIT_MONSTER || UnitGetType(ptOther) != UNIT_MONSTER || !StatsUnitsTestSameAlignment(ptUnit, ptOther))
			return TRUE;
		return FALSE;
	}
	if (ptPet->dwOwnerId == dwId)
		return FALSE;
	return RosterTestHostileBetween(dwId, ptPet->dwOwnerId);
}

DWORD __fastcall RosterPetsCalcKindCount(UNIT *ptUnit, DWORD dwKind)
{
	ROSTERPET *ptPet = sgptRosterPets;
	DWORD dwOwner = UnitGetId(ptUnit);
	int nCount = 0;

	for (; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->nKind == (int)dwKind && ptPet->dwOwnerId == dwOwner)
			nCount++;
	return nCount;
}

DWORD __fastcall RosterPetsFindFirstOfKind(UNIT *ptUnit, DWORD dwKind, BOOL fAny)
{
	ROSTERPET *ptPet;
	DWORD dwOwner;

	if (!ptUnit)
		return 0xFFFFFFFF;
	dwOwner = ptUnit->dwId;
	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->nKind == (int)dwKind && ptPet->dwOwnerId == dwOwner && (fAny || !ptPet->fGone))
			return ptPet->dwUnitId;
	return 0xFFFFFFFF;
}

BOOL __fastcall RosterPetsTestHasPet(UNIT *ptUnit)
{
	ROSTERPET *ptPet = sgptRosterPets;
	DWORD dwOwner = UnitGetId(ptUnit);

	for (; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwOwnerId == dwOwner)
			return TRUE;
	return FALSE;
}

void __fastcall RosterPetsUpdateAllFlags(void)
{
	ROSTERPET *ptPet = sgptRosterPets;
	UNIT *ptPlayer = UnitGetPlayer();
	UNIT *ptUnit;
	BOOL fFriend;

	for (; ptPet; ptPet = ptPet->ptNext)
	{
		if (ptPet->nKind != 4)
			continue;
		ptUnit = UnitGetFromId(ptPet->dwUnitId, UNIT_MONSTER);
		if (!ptUnit)
			continue;
		if (RosterPetsTestHostile(ptPlayer, ptUnit))
			fFriend = FALSE;
		else
			fFriend = TRUE;
		UnitSetFirstShift(ptUnit, fFriend);
		UnitSetShift(ptUnit, fFriend);
	}
}

void __fastcall RosterPetsSetLifeAndWord(DWORD dwId, DWORD dwLife, WORD wLevelId)
{
	ROSTERPET *ptPet;
	UNIT *ptUnit;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (!ptPet)
		return;
	ptPet->dwLifePercent = dwLife;
	ptPet->dwLevelId = wLevelId;
	if (ptPet->nKind == 7)
	{
		ptUnit = UnitGetFromId(dwId, UNIT_MONSTER);
		if (ptUnit)
			StatsUnitSetValue(ptUnit, 6, (int)(StatsUnitCalcMaxHp(ptUnit) * dwLife) / 100, 0);
	}
}

DWORD __fastcall RosterPetsGetLife(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			return ptPet->dwLifePercent;
	return 0;
}

/* STAND-IN: dead functions: no caller in 1.10 (nothing else reads the two dwords; for RosterPetsGetWord it is not known); in the image until 1.06b, without a caller in 1.14d at the same place (line gap 209 - 549 equal) */
void __fastcall RosterPetsGetUnsetDwords(DWORD dwId, DWORD *pdwArg2, DWORD *pdwArg3)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (ptPet)
	{
		*pdwArg2 = ptPet->field_14;
		*pdwArg3 = ptPet->field_18;
		return;
	}
	*pdwArg2 = 0;
	*pdwArg3 = 0;
}

DWORD __fastcall RosterPetsGetWord(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	return ptPet ? ptPet->dwLevelId : 0;
}

DWORD __fastcall RosterPetsGetClass(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	return ptPet ? ptPet->nClassId : 0;
}

DWORD __fastcall RosterPetsGetOwnerId(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	return ptPet ? ptPet->dwOwnerId : 0xFFFFFFFF;
}

DWORD __fastcall RosterPetsGetKind(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	return ptPet ? ptPet->nKind : 0;
}

DWORD __fastcall RosterPetsTestHostileToPlayer(UNIT *ptUnit)
{
	ROSTERPET *ptPet;
	DWORD dwId;
	DWORD dwOwner;
	DWORD dwControlId;

	dwId = UnitGetId(ptUnit);
	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	dwOwner = ptPet ? ptPet->dwOwnerId : 0xFFFFFFFF;
	dwControlId = UnitGetId(UnitGetPlayer());
#line 549
	D2ASSERT(dwControlId != INVALID_PLAYER_ID);
	if (!(dwOwner == 0xFFFFFFFF)) {
		return PlayerListGetFlagsMasked(dwOwner, dwControlId, 8); }
	return 1;
}

void __fastcall RosterPetsUpdateFlagsOfLeaver(DWORD dwId)
{
	ROSTERPET *ptPet;
	UNIT *ptUnit;
	DWORD dwFirst;
	BOOL fFriend;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
	{
		if (ptPet->dwOwnerId != dwId || ptPet->nClassId < 363 || ptPet->nClassId > 364)
			continue;
		ptUnit = UnitGetFromId(ptPet->dwUnitId, UNIT_MONSTER);
		if (!ptUnit)
			continue;
		dwFirst = UnitGetShift(ptUnit);
		if (RosterPetsTestHostileToPlayer(ptUnit))
			fFriend = FALSE;
		else
			fFriend = TRUE;
		if (dwFirst == UnitGetFirstShift(ptUnit))
			UnitSetShift(ptUnit, fFriend);
		UnitSetFirstShift(ptUnit, fFriend);
	}
}
