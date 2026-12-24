/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkillAss.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Event.h"
#include "../MISSILES/Missiles.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitMsg.h"
#include "Skills.h"
#include "SkillAss.h"
#include "SkillDruid.h"
#include "SkillNec.h"
#include "../AI/AiGeneral.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../AI/AiThink.h"
#include "../GAME/Targets.h"
#include "../MONSTER/Monster.h"

#define NUM_BODYLOCS			11
#define NUM_QUALITIES			8
#define NUM_UMODS				43
#define ITEMCODE_OWNERS			538976288
#define MAX_CHARGES				3
#define MAX_RING_RANGE			77
#define NUM_RING_MISSILES		64
#define PATHTYPE_SET			10
#define AIKIND_CLOAKED			10
#define AIKIND_CONVERTED		11
#define StatsGetState(hUnit, nState) \
	StatsGetState((hUnit), (nState))

struct SKILLINITITEM
{
	DWORD dwCode;
	BYTE bLocation;
	BYTE bFlag;
	BYTE unobserved_06[2];
};

struct ASSPATHPOINT
{
	WORD nX;
	WORD nY;
};

struct ASSCLOAK
{
	int nSkill;
	int nLevel;
	int nDuration;
	int nState;
	int anStats[6];
	int anValues[6];
};

struct ASSMINDBLAST
{
	DAMAGE *ptDamage;
	int nChance;
	int nLength;
	int nLengthRange;
};

struct ASSAREAHIT
{
	DAMAGE *ptDamage;
	int nToHit;
	WORD wFlags;
	DWORD dwFlags0;
	BYTE bScale;
};

__inline MONEQUIPTXT *MonEquipGetFirst(int nClass)
{
	MONSTATS *ptStats;

	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return NULL;
	if (ptStats->wMonEquipRow < 0)
		return NULL;
	return sgptDataTables->ptMonEquipTxt + ptStats->wMonEquipRow;
}

BOOL __fastcall SkillsAssHammerStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL || DungeonRoomIsTown(UnitGetPathRoom(hUnit)) || DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
		return FALSE;
	switch ((int)UnitGetType(hTarget))
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssPsychicHammer(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nTargetLevel;
	int nCalcLevel;
	int nChance;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!SkillsAssHammerStart(ptGame, hUnit, nSkill, nLevel))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	memset(&tDamage, 0, sizeof(tDamage));
	SUnitDmgAddSkillDamage(hUnit, nSkill, nLevel, &tDamage);
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	tDamage.wFlags |= 1;
	nTargetLevel = StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
	nCalcLevel = nTargetLevel + nLevel - StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
	nCalcLevel = D2Clamp(nCalcLevel, 1, nLevel);
	if (!(UnitGetType(hTarget) == UNIT_PLAYER) && !MonsterGetHirelingKind(hTarget))
	{
		if (MonsterRegionUnitIsBoss(0, hTarget))
			nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nCalcLevel);
		else if (MonsterUniqueTestFlags(hTarget, 8))
			nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nCalcLevel);
		else
			nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nCalcLevel);
	}
	else
		nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nCalcLevel);
	if (nChance > 0 && SeedRoll(&hUnit->tSeed, 100) < nChance)
		tDamage.wFlags |= 8;
	if (!(StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0) & 0xffffff00))
		tDamage.wFlags |= 2;
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsAssChargeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	return UnitTestPositionClear(hUnit, hTarget, 0);
}

void __fastcall SkillsAssChargeEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
}

static __inline BOOL SkillsAssChargeUp(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, int nState, int nStat)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int nLength;
	int nEnd;
	int nCharges;
	int nNewCharges;
	int nBonus;
	short nBonusStat;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nLength = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	nEnd = ptGame->nFrame + nLength;
	hList = StatsFindListByState(hUnit, nState);
	if (hList == NULL)
	{
		hList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList == NULL)
			return FALSE;
		StatsSetListState(hList, nState);
		StatsSetListRemoveCallback(hList, SkillsAssChargeEnd);
		StatsUnitLinkList(hUnit, hList, 1);
		StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, nSkill, 0);
		StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
	}
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
	nCharges = StatsListGetValueA(hList, nStat, 0);
	nNewCharges = nCharges + 1;
	if (nNewCharges > MAX_CHARGES)
		nNewCharges = MAX_CHARGES;
	if (nCharges != nNewCharges)
	{
		StatsListSetValueB(hList, nStat, nNewCharges, 0);
		nBonusStat = ptSkill->aurastat[1];
		if (nBonusStat >= 0 && nBonusStat < sgptDataTables->nNumStats)
			{
				nBonus = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[1], nSkill, nLevel);
				StatsListAddValue(hList, nBonusStat, nBonus, 0);
			}
		StatsUnitSetActiveStateBit(hUnit, nState, 1);
		StatsUnitSetActiveStateValue(hUnit, nState, 1);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssChargeHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	DAMAGE *ptHeld;
	BYTE bScale;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill && ptSkill->aurastate >= 0 && ptSkill->aurastate < sgptDataTables->nNumStates && ptSkill->aurastat[0] >= 0 && ptSkill->aurastat[0] < sgptDataTables->nNumStats)
	{
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
		bScale = ptSkill->SrcDam;
		if (!bScale)
			bScale = 128;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
		ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
		if (ptHeld && (ptHeld->wFlags & 1))
			SkillsAssChargeUp(ptGame, hUnit, nSkill, nLevel, ptSkill->aurastate, ptSkill->aurastat[0]);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssChargeHitTwice(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	struct INVENTORY *ptInventory;
	UNIT *hRight;
	UNIT *hLeft;

	ptInventory = hUnit->ptInventory;
	if (ptInventory)
	{
		hRight = INVENTORYGetLocSlot(ptInventory, BODYLOC_RARM);
		hLeft = INVENTORYGetLocSlot(ptInventory, BODYLOC_LARM);
		if (hRight == hLeft || hRight == NULL || hLeft == NULL || !ITEMSTestEffectsActive(hRight) || !ITEMSTestEffectsActive(hLeft) || !ITEMSIsA(hRight, ITEMTYPE_WEAPON) || !ITEMSIsA(hLeft, ITEMTYPE_WEAPON))
		{
			hUnit->dwFlags0 |= 64;
			SkillsAssChargeHit(ptGame, hUnit, nSkill, nLevel);
			return TRUE;
		}
	}
	if ((hUnit->nSeqPos >> 8) % 2 == 0)
	{
		hUnit->dwFlags0 &= ~64;
		SkillsAssChargeHit(ptGame, hUnit, nSkill, nLevel);
		return TRUE;
	}
	hUnit->dwFlags0 |= 64;
	SkillsAssChargeHit(ptGame, hUnit, nSkill, nLevel);
	return TRUE;
}

static __inline void SkillsAssTigerCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nSkill;
	int nLevel;
	int nOwnLevel;
	int nCharges;
	int nBonus;
	short nOverlay;

	nSkill = StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	nLevel = StatsListGetValueA(hList, STATS_MODIFIERLIST_LEVEL, 0);
	nOwnLevel = SkillsCalcNodeLevel(hUnit, SkillsFindByKeyAnyItem(hUnit, nSkill), 1);
	if (nOwnLevel > nLevel)
		nLevel = nOwnLevel;
	if (nLevel <= 0)
		return;
	if (ptSkill->aurastat[0] < 0 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
		return;
	nCharges = StatsListGetValueA(hList, ptSkill->aurastat[0], 0);
	if (nCharges <= 0)
		return;
	nBonus = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	ptDamage->dwDamagePercent += nBonus * nCharges;
	hTarget = SUnitGetTarget(SUnitGetGame(hUnit), hUnit);
	if (hTarget == NULL)
		return;
	nOverlay = ptSkill->tgtoverlay;
	if (nOverlay <= 0 || nOverlay >= sgptDataTables->nNumOverlays)
		return;
	UnitAddAnimOverlay(hTarget, nOverlay, 0);
}

static __inline void SkillsAssCobraCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage)
{
	SKILLSTXT *ptSkill;
	int nSkill;
	int nLevel;
	int nOwnLevel;
	int nCharges;
	int nDrain;

	nSkill = StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	nLevel = StatsListGetValueA(hList, STATS_MODIFIERLIST_LEVEL, 0);
	nOwnLevel = SkillsCalcNodeLevel(hUnit, SkillsFindByKeyAnyItem(hUnit, nSkill), 1);
	if (nOwnLevel > nLevel)
		nLevel = nOwnLevel;
	if (nLevel <= 0)
		return;
	if (ptSkill->aurastat[0] < 0 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
		return;
	nCharges = StatsListGetValueA(hList, ptSkill->aurastat[0], 0);
	if (nCharges <= 0)
		return;
	nDrain = SkillsReadParamOneByLevel(nSkill, nLevel);
	switch (nCharges)
	{
	case 1:
		ptDamage->nLifeDrain += nDrain;
		break;
	case 2:
		ptDamage->nLifeDrain += nDrain;
		ptDamage->nManaDrain += nDrain;
		break;
	case 3:
		nDrain *= 2;
		ptDamage->nLifeDrain += nDrain;
		ptDamage->nManaDrain += nDrain;
		break;
	}
}

static __inline void SkillsAssAddFreeze(DAMAGE *ptDamage, int nDivisor)
{
	if (nDivisor)
		ptDamage->nFreezeLength += ptDamage->nColdLength / nDivisor;
}

static __inline void SkillsAssElemCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage)
{
	SKILLSTXT *ptSkill;
	int nSkill;
	int nLevel;
	int nOwnLevel;
	int nCharges;

	nSkill = StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	nLevel = StatsListGetValueA(hList, STATS_MODIFIERLIST_LEVEL, 0);
	nOwnLevel = SkillsCalcNodeLevel(hUnit, SkillsFindByKeyAnyItem(hUnit, nSkill), 1);
	if (nOwnLevel > nLevel)
		nLevel = nOwnLevel;
	if (nLevel <= 0)
		return;
	if (ptSkill->aurastat[0] < 0 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
		return;
	nCharges = StatsListGetValueA(hList, ptSkill->aurastat[0], 0);
	if (nCharges <= 0)
		return;
	SkillsElemDamage(hUnit, ptDamage, nSkill, nLevel);
	if (ptSkill->EType == ELEM_COLD)
	{
		switch (nCharges)
		{
		case 2:
		case 3:
			SkillsAssAddFreeze(ptDamage, SkillsReadParamTwo(nSkill));
			break;
		}
	}
	ptDamage->wFlags |= 16384;
}

static void __fastcall SkillsAssConvertCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage)
{
	SKILLSTXT *ptSkill;
	int nSkill;
	int nLevel;
	int nOwnLevel;
	int nCharges;
	int nPercent;
	int nConverted;

	nSkill = StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	nLevel = StatsListGetValueA(hList, STATS_MODIFIERLIST_LEVEL, 0);
	nOwnLevel = SkillsCalcNodeLevel(hUnit, SkillsFindByKeyAnyItem(hUnit, nSkill), 1);
	if (nOwnLevel > nLevel)
		nLevel = nOwnLevel;
	if (nLevel <= 0)
		return;
	if (ptSkill->aurastat[0] < 0 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
		return;
	nCharges = StatsListGetValueA(hList, ptSkill->aurastat[0], 0);
	if (nCharges <= 0)
		return;
	SkillsElemDamage(hUnit, ptDamage, nSkill, nLevel);
	if (ptSkill->EType == ELEM_COLD && nCharges == 3)
	{
		SkillsAssAddFreeze(ptDamage, SkillsReadParamFive(nSkill));
	}
	ptDamage->wFlags |= 16384;
	nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nPercent <= 0)
		return;
	if (nPercent >= 100)
		nPercent = 100;
	nConverted = UnitCalcPercent(ptDamage->nPhysicalDamage, nPercent, 100);
	if (nConverted >= ptDamage->nPhysicalDamage)
		nConverted = ptDamage->nPhysicalDamage;
	ptDamage->nPhysicalDamage -= nConverted;
	SkillsAddElemDamage(hUnit, ptDamage, ptSkill->EType, nConverted, 0, NULL, NULL);
}

void __fastcall SkillsAssChargePercent(UNIT *hUnit, DAMAGE *ptDamage)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int nSkill;
	int i;

	if (ptDamage == NULL || !(ptDamage->wFlags & 1))
		return;
	for (i = 0; i < sgptDataTables->tStatesPgsv.nCount; i++)
	{
		if (!StatsGetState(hUnit, sgptDataTables->tStatesPgsv.pwStates[i]))
			continue;
		hList = StatsFindListByState(hUnit, sgptDataTables->tStatesPgsv.pwStates[i]);
		if (hList == NULL)
			continue;
		nSkill = StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0);
		if (nSkill <= 0 || nSkill >= sgptDataTables->nNumSkills)
			continue;
		ptSkill = sgptDataTables->ptSkillsTxt + nSkill;
		if (ptSkill == NULL)
			continue;
		switch (ptSkill->prgdam)
		{
		case 1:
			SkillsAssTigerCharge(hUnit, hList, ptDamage);
			break;
		}
	}
}

void __fastcall SkillsAssChargeDamage(UNIT *hUnit, DAMAGE *ptDamage)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int nSkill;
	int i;

	if (ptDamage == NULL || !(ptDamage->wFlags & 1))
		return;
	for (i = 0; i < sgptDataTables->tStatesPgsv.nCount; i++)
	{
		if (!StatsGetState(hUnit, sgptDataTables->tStatesPgsv.pwStates[i]))
			continue;
		hList = StatsFindListByState(hUnit, sgptDataTables->tStatesPgsv.pwStates[i]);
		if (hList == NULL)
			continue;
		nSkill = StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0);
		if (nSkill <= 0 || nSkill >= sgptDataTables->nNumSkills)
			continue;
		ptSkill = sgptDataTables->ptSkillsTxt + nSkill;
		if (ptSkill == NULL)
			continue;
		switch (ptSkill->prgdam)
		{
		case 2:
			SkillsAssCobraCharge(hUnit, hList, ptDamage);
			break;
		case 3:
			SkillsAssElemCharge(hUnit, hList, ptDamage);
			break;
		case 4:
			SkillsAssConvertCharge(hUnit, hList, ptDamage);
			break;
		}
	}
}

BOOL __fastcall SkillsAssAreaCopy(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	DAMAGE tDamage;

	tDamage = *(DAMAGE *)ptArea->pArg;
	SkillsDamageTarget(ptArea->ptGame, ptArea->hUnit, hUnit, &tDamage, 0);
	return TRUE;
}

int __fastcall SkillsAssGetMissile(UNIT *hUnit, int nSkill)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int nCharges;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return -1;
	if ((ptSkill->abFlags[0] & gdwBitMasks[2]) && ptSkill->aurastate >= 0 && ptSkill->aurastate < sgptDataTables->nNumStates && ptSkill->aurastat[0] >= 0 && ptSkill->aurastat[0] < sgptDataTables->nNumStats)
	{
		hList = StatsFindListByState(hUnit, ptSkill->aurastate);
		if (hList)
		{
			nCharges = StatsListGetValueA(hList, ptSkill->aurastat[0], 0);
			if (nCharges <= 1)
				nCharges = 1;
			else if (nCharges >= 3)
				nCharges = 3;
			return (&ptSkill->srvmissile)[nCharges];
		}
	}
	return ptSkill->srvmissilea;
}

int __fastcall SkillsAssGetValue(UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int nCharges;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return 0;
	if ((ptSkill->abFlags[0] & gdwBitMasks[2]) && ptSkill->aurastate >= 0 && ptSkill->aurastate < sgptDataTables->nNumStates)
	{
		if (ptSkill->aurastat[0] < 0 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats)
			return SkillsCalcSkillsFormula(hUnit, ptSkill->prgcalc[0], nSkill, nLevel);
		hList = StatsFindListByState(hUnit, ptSkill->aurastate);
		if (hList == NULL)
			return SkillsCalcSkillsFormula(hUnit, ptSkill->prgcalc[0], nSkill, nLevel);
		nCharges = StatsListGetValueA(hList, ptSkill->aurastat[0], 0);
		if (nCharges <= 1)
			nCharges = 1;
		else if (nCharges >= 3)
			nCharges = 3;
		return SkillsCalcSkillsFormula(hUnit, ptSkill->prgcalc[nCharges - 1], nSkill, nLevel);
	}
	return SkillsCalcSkillsFormula(hUnit, ptSkill->prgcalc[0], nSkill, nLevel);
}

BOOL __fastcall SkillsAssReleaseBlast(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nRange;
	int nX;
	int nY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nRange = SkillsAssGetValue(hUnit, nSkill, nLevel);
	if (!nRange)
		nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsPhysDamage(hUnit, &tDamage, nSkill, nLevel);
	SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	tDamage.wFlags |= 1;
	tDamage.dwFlags0 |= 1;
#line 773
	SkillsForArea(ptGame, hUnit, nX, nY, nRange, ptSkill->aurafilter, SkillsAssAreaCopy, &tDamage, FALSE, D2_THIS_FILE, __LINE__);
	return TRUE;
}

BOOL __fastcall SkillsAssReleaseDisc(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	D2SEED tSeed;
	SKILLSTXT *ptSkill;
	GAMEROOM *hRoom;
	DWORD dwSeed;
	int nMissile;
	int nRadius;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	dwSeed = SeedStep(&hUnit->tSeed);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile <= 0)
		return FALSE;
	nRadius = SkillsAssGetValue(hUnit, nSkill, nLevel);
	if (!nRadius)
		nRadius = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = hUnit;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	SeedSet(&tSeed, dwSeed);
	hRoom = UnitGetPathRoom(hUnit);
	for (i = 0; i < nRadius * nRadius; i++)
	{
		nDX = nRadius - SeedRoll(&tSeed, nRadius * 2);
		nDY = nRadius - SeedRoll(&tSeed, nRadius * 2);
		if (nDX * nDX + nDY * nDY <= nRadius * nRadius)
		{
			tCreate.nX = nX + nDX;
			tCreate.nY = nY + nDY;
			if (RoomFindAt(hRoom, tCreate.nX, tCreate.nY))
				MissilesCreate(ptGame, &tCreate);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsAssReleaseNova(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nMissile;
	int nVelocity;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (nLevel <= 0)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile <= 0)
		return FALSE;
	nVelocity = MissileTblsGetVel(nMissile, nLevel);
	nVelocity += SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	SkillsNova(ptGame, hUnit, hTarget, nMissile, nSkill, nLevel, nVelocity);
	return TRUE;
}

static void __fastcall SkillsAssModifyPath(UNIT *hMissile, DWORD dwSeed)
{
	void *ptPath;
	int nRange;

	if (hMissile == NULL)
		return;
	nRange = MissileGetRange(hMissile);
	if (nRange >= MAX_RING_RANGE + 1)
	{
		nRange = MAX_RING_RANGE;
		MissileSetRange(hMissile, MAX_RING_RANGE);
		MissileSetRangeLeft(hMissile, MAX_RING_RANGE);
	}
	ptPath = hMissile->ptPath;
	SeedSet(&hMissile->tSeed, dwSeed);
	PathSetType(ptPath, PATHTYPE_SET);
	PathSetDistMax(ptPath, nRange);
	PathCompute(ptPath, hMissile, 0);
}

static void __fastcall SkillsAssMissileRing(GAME *ptGame, UNIT *hUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nSkill, int nLevel, int nStep)
{
	D2SEED tSeed;
	MISSILECREATE tCreate;
	UNIT *hMissile;
	int i;

	SeedSet(&tSeed, dwSeed);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.hSource = hUnit;
	tCreate.eMissile = nMissile;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL;
	tCreate.pfnModify = SkillsAssModifyPath;

	int anDX[NUM_RING_MISSILES] =
	{
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
	};
	int anDY[NUM_RING_MISSILES] =
	{
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
	};

	for (i = 0; i < NUM_RING_MISSILES; i += nStep)
	{
		tCreate.nDX = anDX[i];
		tCreate.nDY = anDY[i];
		tCreate.dwModifyArg = SeedStep(&tSeed);
		hMissile = MissilesCreate(ptGame, &tCreate);
		MissileSetScratchFirst(hMissile, SkillsReadParamTwo(SKILL_ROYAL_STRIKE) + 1);
	}
}

BOOL __fastcall SkillsAssReleaseRing(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	DWORD dwSeed;
	int nMissile;
	int nStep;
	int nX;
	int nY;

	dwSeed = SeedStep(&hUnit->tSeed);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile <= 0)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nStep = SkillsAssGetValue(hUnit, nSkill, nLevel);
	if (!nStep)
		nStep = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	SkillsAssMissileRing(ptGame, hUnit, dwSeed, nMissile, nX, nY, nSkill, nLevel, nStep);
	return TRUE;
}

static const int sganSpiralX[8] = { 2, 2, 0, -2, -2, -2, 0, 2 };
static const int sganSpiralY[8] = { 0, 2, 2, 2, 0, -2, -2, -2 };
static int sgnSpiralFrames = 15;
static int sgnSpiralTurn = 2;

static void __fastcall SkillsAssModifySpiral(UNIT *hMissile, DWORD dwSeed)
{
	void *ptPath;
	ASSPATHPOINT *ptSteps;
	int nRange;
	DWORD nX;
	DWORD nY;
	int nDirection;
	int nSign;
	int nTurn;
	int i;
	D2SEED *ptSeed;
	BYTE bIndex;

	if (hMissile == NULL)
		return;
	nRange = MissileGetRange(hMissile);
	if (nRange >= MAX_RING_RANGE + 1)
	{
		nRange = MAX_RING_RANGE;
		MissileSetRange(hMissile, nRange);
		MissileSetRangeLeft(hMissile, nRange);
	}
	ptPath = hMissile->ptPath;
	SeedSet(&hMissile->tSeed, dwSeed);
	PathSetType(ptPath, PATHTYPE_SET);
	PathSetDistMax(ptPath, nRange);
	PathGetSteps(ptPath, (TARGETCOORD **)&ptSteps);
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	nDirection = UnitSetPositionExtra(hMissile, PathGetTargetX(hMissile->ptPath), PathGetTargetY(hMissile->ptPath));
	ptSeed = &hMissile->tSeed;
	nSign = SeedRoll(ptSeed, 2) ? 1 : -1;
	nTurn = SeedRoll(ptSeed, 3) + sgnSpiralTurn;
	for (i = 0; i < nRange; i++)
	{
		nDirection += nTurn * nSign;
		bIndex = MonsterRegionLookupTableB(nDirection & 63);
		nX += sganSpiralX[bIndex];
		nY += sganSpiralY[bIndex];
		ptSteps[i].nX = nX;
		ptSteps[i].nY = nY;
		if (i % sgnSpiralFrames == 0)
		{
			nSign = -nSign;
			nTurn = SeedRoll(&hMissile->tSeed, 3) + sgnSpiralTurn;
		}
	}
	PathSetStepCount(ptPath, nRange);
}

static void __fastcall SkillsAssSpiralRing(GAME *ptGame, UNIT *hUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nSkill, int nLevel, int nStep)
{
	D2SEED tSeed;
	MISSILECREATE tCreate;
	UNIT *hMissile;
	int i;

	SeedSet(&tSeed, dwSeed);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.hSource = hUnit;
	tCreate.eMissile = nMissile;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL;
	tCreate.pfnModify = SkillsAssModifySpiral;

	int anDX[NUM_RING_MISSILES] =
	{
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
	};
	int anDY[NUM_RING_MISSILES] =
	{
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
	};

	for (i = 0; i < NUM_RING_MISSILES; i += nStep)
	{
		tCreate.nDX = anDX[i];
		tCreate.nDY = anDY[i];
		tCreate.dwModifyArg = SeedStep(&tSeed);
		hMissile = MissilesCreate(ptGame, &tCreate);
		if (hMissile && nMissile == MISSILE_ROYALSTRIKECHAINLIGHTNING)
			MissileSetScratchFirst(hMissile, SkillsReadParamTwo(SKILL_ROYAL_STRIKE) + 1);
	}
}

BOOL __fastcall SkillsAssReleaseSpiral(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	DWORD dwSeed;
	int nMissile;
	int nStep;
	int nX;
	int nY;

	dwSeed = SeedStep(&hUnit->tSeed);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile <= 0)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nStep = SkillsAssGetValue(hUnit, nSkill, nLevel);
	if (!nStep)
		nStep = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	SkillsAssSpiralRing(ptGame, hUnit, dwSeed, nMissile, nX, nY, nSkill, nLevel, nStep);
	return TRUE;
}

BOOL __fastcall SkillsAssReleaseMissile(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	int nMissile;
	int nX;
	int nY;

	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	if (nLevel <= 0)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile <= 0)
		return FALSE;
	SkillsCreateMissileAt(ptGame, hUnit, nSkill, nLevel, nMissile, nX, nY);
	return TRUE;
}

BOOL __fastcall SkillsAssReleaseBurst(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	D2SEED tSeed;
	SKILLSTXT *ptSkill;
	UNIT *hMissile;
	int nMissile;
	int nCount;
	int nX;
	int nY;
	int i;

	SeedSet(&tSeed, SeedStep(&hUnit->tSeed));
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile <= 0)
		return FALSE;
	nCount = SkillsAssGetValue(hUnit, nSkill, nLevel);
	if (!nCount)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.hSource = hUnit;
	tCreate.eMissile = nMissile;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	for (i = 0; i < nCount; i++)
	{
		tCreate.nDX = SeedRoll(&tSeed, 40) - 20;
		tCreate.nDY = SeedRoll(&tSeed, 40) - 20;
		if (!tCreate.nDX && !tCreate.nDY)
			tCreate.nDX = 20;
		hMissile = MissilesCreate(ptGame, &tCreate);
		if (hMissile)
		{
			MissileSetScratchFirst(hMissile, SeedGetLow(&tSeed));
			MissileSetScratchSecond(hMissile, ((WORD)tCreate.nDY << 16) + (WORD)tCreate.nDX);
		}
	}
	return TRUE;
}

static __inline DWORD SkillsAssReleaseOne(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int i)
{
	SKILLSTXT *ptSkill;
	void *hList;
	DWORD dwLow;
	DWORD dwHigh;
	DWORD dwRoll;
	int nSkill;
	int nLevel;
	int nOwnLevel;
	int nCharges;
	int j;

	if (!StatsGetState(hUnit, sgptDataTables->tStatesPgsv.pwStates[i]))
		return 0;
	hList = StatsFindListByState(hUnit, sgptDataTables->tStatesPgsv.pwStates[i]);
	if (hList == NULL)
		return 0;
	nSkill = StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill)
	{
		nLevel = StatsListGetValueA(hList, STATS_MODIFIERLIST_LEVEL, 0);
		nOwnLevel = SkillsCalcNodeLevel(hUnit, SkillsFindByKeyAnyItem(hUnit, nSkill), 1);
		if (nOwnLevel > nLevel)
			nLevel = nOwnLevel;
		if (nLevel > 0 && ptSkill->aurastat[0] >= 0 && ptSkill->aurastat[0] < sgptDataTables->nNumStats)
		{
			nCharges = StatsListGetValueA(hList, ptSkill->aurastat[0], 0);
			nCharges = D2Clamp(nCharges, 1, 3);
			SeedGetState(&hUnit->tSeed, &dwLow, &dwHigh);
			dwRoll = SeedStep(&hUnit->tSeed);
			SeedSetState(&hUnit->tSeed, dwLow, dwHigh);
			nCharges--;
			if (ptSkill->abFlags[0] & gdwBitMasks[7])
			{
				for (j = 0; j < nCharges; j++)
				{
					if ((short)ptSkill->srvprgfunc[j] > 0 && (short)ptSkill->srvprgfunc[j] < gnNumSkillDoFunctions)
					{
						StatsListSetValueB(hList, ptSkill->aurastat[0], j + 1, 0);
						if (sgapfnSkillDo[(short)ptSkill->srvprgfunc[j]])
							sgapfnSkillDo[(short)ptSkill->srvprgfunc[j]](ptGame, hUnit, nSkill, nLevel);
					}
				}
				StatsListSetValueB(hList, ptSkill->aurastat[0], nCharges + 1, 0);
			}
			if ((short)ptSkill->srvprgfunc[nCharges] > 0 && (short)ptSkill->srvprgfunc[nCharges] < gnNumSkillDoFunctions && sgapfnSkillDo[(short)ptSkill->srvprgfunc[nCharges]])
				sgapfnSkillDo[(short)ptSkill->srvprgfunc[nCharges]](ptGame, hUnit, nSkill, nLevel);
			SUnitMsgSkillEvent(hUnit, hTarget, nSkill, nLevel, dwRoll, 0, nCharges + 1);
		}
	}
	return (DWORD)hList;
}

void __fastcall SkillsAssChargeRelease(GAME *ptGame, UNIT *hUnit, DAMAGE *ptDamage)
{
	UNIT *hTarget;
	void *hList;
	int i;

	if (ptDamage == NULL || !(ptDamage->wFlags & 1))
		return;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return;
	UnitTestModeGroup(hTarget);
	if (!UnitTestPositionClear(hUnit, hTarget, 0))
		return;
	SkillsSetDone(hUnit);
	for (i = 0; i < sgptDataTables->tStatesPgsv.nCount; i++)
	{
		hList = (void *)SkillsAssReleaseOne(ptGame, hUnit, hTarget, i);
		if (hList == NULL)
			continue;
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	StatsUnitClearLastSix(hUnit);
}

static void __fastcall SkillsAssKickDamage(GAME *ptGame, DAMAGE *ptDamage, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel)
{
	struct INVENTORY *ptInventory;
	UNIT *hWeapon;
	UNIT *hOther;
	int nMin;
	int nMax;
	int nKickMin;
	int nKickMax;
	int nPercent;
	int nKickPercent;
	int nLocation;

	SkillsAssChargePercent(hUnit, ptDamage);
	ptDamage->dwFlags0 |= 3;
	nMin = SkillsCalcValueA(hUnit, nSkill, nLevel, 0);
	nMax = SkillsCalcValueB(hUnit, nSkill, nLevel, 0);
	nPercent = ptDamage->dwDamagePercent;
	nMin += UnitCalcPercent(nMin, nPercent, 100);
	nMax += UnitCalcPercent(nMax, nPercent, 100);
	nKickMin = 0;
	nKickMax = 0;
	nKickPercent = nPercent;
	SkillsCalcKickDamage(hUnit, &nKickMin, &nKickMax, &nKickPercent);
	nKickMin <<= 8;
	nKickMax <<= 8;
	nKickMin += UnitCalcPercent(nKickMin, nKickPercent, 100);
	nKickMax += UnitCalcPercent(nKickMax, nKickPercent, 100);
	nKickMin += nMin;
	nKickMax += nMax;
	ptDamage->nPhysicalDamage += SeedRoll(&hUnit->tSeed, nKickMax - nKickMin) + nKickMin;
	SkillsElemDamage(hUnit, ptDamage, nSkill, nLevel);
	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return;
	hWeapon = INVENTORYFindEquippedMatch(ptInventory);
	hOther = NULL;
	if (hWeapon != NULL)
	{
		nLocation = ITEMSGetCategory(hWeapon);
		hOther = INVENTORYGetLocSlot(ptInventory, nLocation == BODYLOC_RARM ? BODYLOC_LARM : BODYLOC_RARM);
	}
	if (!ITEMSIsA(hWeapon, ITEMTYPE_WEAPON) || !ITEMSTestEffectsActive(hWeapon) || StatsTestModifying(hWeapon, NULL) == NULL)
		hWeapon = NULL;
	else
		StatsUnitApplyDye(hUnit, hWeapon, 0);
	if (hOther != NULL && hOther != hWeapon)
	{
		if (ITEMSIsA(hOther, ITEMTYPE_WEAPON) && ITEMSTestEffectsActive(hOther) && StatsTestModifying(hOther, NULL) != NULL)
			StatsUnitApplyDye(hUnit, hOther, 0);
	}
	SUnitDmgRoll(ptGame, hUnit, hTarget, ptDamage, TRUE, 128);
	SkillsAssChargeDamage(hUnit, ptDamage);
	if (hWeapon == NULL)
		return;
	StatsUnitApplyDye(hUnit, hWeapon, 1);
}

static void __fastcall SkillsAssHoldKick(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, SKILLSTXT *ptSkill, int nSkill, int nLevel, BOOL fKnock)
{
	DAMAGE tDamage;
	int nToHit;
	BYTE bScale;

	nToHit = SkillsCalcToHitByLevel(hUnit, nSkill, nLevel) + StatsUnitGetValue(hUnit, STATS_PROGRESSIVE_TOHIT, 0);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit, 0);
	if (tDamage.wFlags & 1)
	{
		if (fKnock)
			tDamage.wFlags |= 12;
		tDamage.dwDamagePercent = SkillsReadParamOneByLevel(nSkill, nLevel);
		SkillsAssKickDamage(ptGame, &tDamage, hUnit, hTarget, nSkill, nLevel);
	}
	tDamage.dwHitClass = 1;
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
}

BOOL __fastcall SkillsAssDragonTalonStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	UNIT *hTarget;
	int nLeft;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
	{
		SkillsSetNodeScratchC(hSkill, 0);
		return FALSE;
	}
	if (!UnitTestPositionClear(hUnit, hTarget, 0))
		return FALSE;
	nLeft = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel) - 1;
	SkillsSetNodeScratchC(hSkill, nLeft);
	SkillsAssHoldKick(ptGame, hUnit, hTarget, ptSkill, nSkill, nLevel, nLeft == 0);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonTalon(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hSkill;
	BOOL fKnock;
	int nLeft;
	int nChance;
	int nTargetLevel;
	int nCalcLevel;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SkillsAssChargeRelease(ptGame, hUnit, SUnitDmgFindHeld(hUnit, hTarget));
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	hSkill = UnitGetSkillThirdCached(hUnit);
	nLeft = SkillsGetNodeScratchC(hSkill) - 1;
	if (nLeft < 0)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, nLeft);
	fKnock = FALSE;
	if (nLeft <= 0)
	{
		nChance = 100;
		nTargetLevel = StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
		nCalcLevel = nLevel + nTargetLevel - StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
		nCalcLevel = D2Min(D2Max(nCalcLevel, 1), nLevel);
		if (UnitGetType(hTarget) == UNIT_PLAYER || MonsterGetHirelingKind(hTarget))
			nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nCalcLevel);
		else if (MonsterRegionUnitIsBoss(0, hTarget))
			nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nCalcLevel);
		else if (MonsterUniqueTestFlags(hTarget, 8))
			nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nCalcLevel);
		if (nChance > 0 && SeedRoll(&hUnit->tSeed, 100) < nChance)
			fKnock = TRUE;
	}
	SkillsAssHoldKick(ptGame, hUnit, hTarget, ptSkill, nSkill, nLevel, fKnock);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	if (nLeft > 0)
	{
		UnitClearFlag0(hUnit, UNITFLAG0_SKILLDONE);
		SkillsSlowAnim(hUnit, 100);
	}
	return TRUE;
}

BOOL __fastcall SkillsMissileVolley(GAME *ptGame, UNIT *hUnit, UNIT *hSource, int nMissile, int nCount, int nSpread, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	int nX;
	int nY;
	int i;
	int nRange;

	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	SeedSet(&hUnit->tSeed, nX);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS | MISSFLAG_ARRIVE;
	tCreate.hSource = hSource;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	if (nCount <= 1 || nSpread < 2)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		return TRUE;
	}
	nRange = nSpread * 2;
	for (i = 0; i < nCount; i++)
	{
		tCreate.nDX = SeedRoll(&hUnit->tSeed, nRange) - nSpread + nX;
		tCreate.nDY = SeedRoll(&hUnit->tSeed, nRange) - nSpread + nY;
		if (PathDistanceSquared(UnitReadX(hUnit), UnitReadY(hUnit), tCreate.nDX, tCreate.nDY) >= 4)
			MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssFireTrauma(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;
	int nCount;
	int nSpread;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	nCount = SkillsAssGetValue(hUnit, nSkill, nLevel);
	if (nCount <= 0)
		return FALSE;
	nSpread = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	return SkillsMissileVolley(ptGame, hUnit, hUnit, nMissile, nCount, nSpread, nSkill, nLevel);
}

UNIT *__fastcall SkillsAssSummon(GAME *ptGame, UNIT *hUnit, int nX, int nY, SKILLSTXT *ptSkill, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	MONMODECHANGE tChange;
	GAMEROOM *hRoom;
	UNIT *hPet;
	int nClass;
	int nMode;
	int nPetType;
	int nMaxPets;

	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return NULL;
	nPetType = ptSkill->pettype;
	if (nPetType < 0 || nPetType >= sgptDataTables->nNumPetTypes)
		nPetType = 0;
	nMaxPets = SkillsCalcSkillsFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	if (!nX || !nY)
	{
		nX = UnitReadX(hUnit);
		nY = UnitReadY(hUnit);
	}
	while (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		hUnit = AiGetOwner(hUnit);
		if (hUnit == NULL)
			return NULL;
	}
	if ((!nX || !nY) && !SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return NULL;
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	if (hRoom == NULL)
		return NULL;
	if (!(ptSkill->abFlags[1] & gdwBitMasks[0]) && DungeonRoomIsTown(hRoom))
		return NULL;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwClassId = nClass;
	tSummon.dwFlags = 1;
	tSummon.hOwner = hUnit;
	tSummon.dwMode = nMode;
	tSummon.dwAiKind = 0;
	tSummon.dwPetType = nPetType;
	tSummon.nMaxPets = nMaxPets;
	tSummon.nX = nX;
	tSummon.nY = nY;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return NULL;
	SkillsNecSetPetLevel(ptGame, hUnit, hPet, 0, nLevel);
	SkillsNecSetUpPet(ptGame, hUnit, hPet, nSkill, nLevel, 0);
	SUnitSetAlignment(hPet, 2, TRUE);
	MonsterModeInit(hPet, nMode, &tChange);
	MonsterModeSet(ptGame, &tChange, TRUE);
	return hPet;
}

BOOL __fastcall SkillsAssBladeSentinel(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	AICOMMAND tCommand;
	SKILLSTXT *ptSkill;
	UNIT *hPet;
	int nMode;
	int nX;
	int nY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL) < 0)
		return FALSE;
	SkillsSetDone(hUnit);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	hPet = SkillsAssSummon(ptGame, hUnit, 0, 0, ptSkill, nSkill, nLevel);
	if (hPet == NULL)
		return FALSE;
	StatsUnitSetValue(hPet, STATS_LEVEL, StatsUnitGetValue(hUnit, STATS_LEVEL, 0), 0);
	SUnitMoveToRoom(ptGame, hPet, UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), FALSE, FALSE);
	memset(&tCommand, 0, sizeof(tCommand));
	tCommand.nCommand = 0;
	tCommand.nArg1 = UnitReadX(hUnit);
	tCommand.nArg2 = UnitReadY(hUnit);
	tCommand.nArg3 = nX;
	tCommand.nArg4 = nY;
	AiPushCommand(ptGame, hPet, &tCommand);
	EventRemoveByType(ptGame, hPet, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hPet, EVENT_RUN_AI, ptGame->nFrame + 1, 0, 0);
	hPet->dwFlags0 &= ~8;
	return TRUE;
}

BOOL __fastcall SkillsAssSentry(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nX;
	int nY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	SkillsSetDone(hUnit);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	return SkillsAssSummon(ptGame, hUnit, nX, nY, ptSkill, nSkill, nLevel) != NULL;
}

static void __fastcall SkillsAssHoldHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	int nToHit;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	memset(&tDamage, 0, sizeof(tDamage));
	nToHit = SkillsCalcToHitByLevel(hUnit, nSkill, nLevel) + StatsUnitGetValue(hUnit, STATS_PROGRESSIVE_TOHIT, 0);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit, 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwFlags0 |= 2;
		SkillsAssChargePercent(hUnit, &tDamage);
		tDamage.dwDamagePercent += SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		if (ptSkill->EType > 0)
		{
			tDamage.nConvPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel);
			if (tDamage.nConvPercent > 0)
				tDamage.bConvType = ptSkill->EType;
			SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		}
		SUnitDmgRoll(ptGame, hUnit, hTarget, &tDamage, FALSE, ptSkill->SrcDam);
		SkillsAssChargeDamage(hUnit, &tDamage);
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
}

BOOL __fastcall SkillsAssHasTarget(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	return SUnitGetTarget(ptGame, hUnit) != NULL;
}

BOOL __fastcall SkillsAssDragonClaw(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hTarget;
	DAMAGE *ptHeld;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if ((hUnit->nSeqPos >> 8) % 2 == 0)
	{
		SkillsAssHoldHit(ptGame, hUnit, hTarget, nSkill, nLevel);
		ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
		if (ptHeld)
			SkillsAssChargeRelease(ptGame, hUnit, ptHeld);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		hUnit->dwFlags0 &= ~64;
	}
	else
	{
		SkillsAssHoldHit(ptGame, hUnit, hTarget, nSkill, nLevel);
		ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
		if (ptHeld)
			SkillsAssChargeRelease(ptGame, hUnit, ptHeld);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		hUnit->dwFlags0 |= 64;
	}
	return TRUE;
}

void __fastcall SkillsAssRemoveHitState(UNIT *hUnit)
{
	DWORD adwStates[8];
	DWORD *ptStates;
	DWORD dwBits;
	void *hList;
	int nBase;
	int nWords;
	int nState;
	int nBit;
	int nLeft;

	if (!StatsUnitTestRemovedByHit(hUnit))
		return;
	ptStates = StatsUnitGetPendingFlags(hUnit);
	nWords = (sgptDataTables->nNumStates + 31) / 32;
	memcpy(adwStates, ptStates, nWords * sizeof(DWORD));
	nBase = 0;
	if (nWords <= 0)
		return;
	ptStates = adwStates;
	nLeft = nWords;
	do
	{
		dwBits = *ptStates;
		nBit = BitManipFindFirstBit(dwBits);
		if (nBit >= 0)
		{
			do
			{
				dwBits &= ~(1 << nBit);
				nState = nBit + nBase;
				if (sgptDataTables->apdwStateFlags[STATEFLAG_REMHIT][nState >> 5] & gdwBitMasks[nState & 31])
				{
					hList = StatsFindListByState(hUnit, nState);
					if (hList)
					{
						StatsUnitUnlinkList(hUnit, hList);
						StatsListFree(hList);
					}
					StatsUnitSetActiveStateBit(hUnit, nState, 0);
				}
				nBit = BitManipFindFirstBit(dwBits);
			} while (nBit >= 0);
			*ptStates = dwBits;
		}
		ptStates++;
		nBase += 32;
		nLeft--;
	} while (nLeft);
}

static BOOL __fastcall SkillsAssCloakAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	SKILLSTATE tState;
	ASSCLOAK *ptCloak;
	void *hList;
	int i;

	ptCloak = (ASSCLOAK *)ptArea->pArg;
	if (SUnitIsDead(hUnit))
		return FALSE;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = ptArea->hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = ptCloak->nSkill;
	tState.nLevel = ptCloak->nLevel;
	tState.nDuration = ptCloak->nDuration;
	tState.dwStatId = ptCloak->anStats[0];
	if ((int)tState.dwStatId <= 0)
		tState.dwStatId = -1;
	tState.nStatValue = ptCloak->anValues[0];
	tState.dwState = ptCloak->nState;
	tState.pfnRemove = SkillsDimVisionEnd;
	hList = SkillsSetState(&tState);
	if (hList == NULL)
		return FALSE;
	for (i = 1; i < 6; i++)
	{
		if (ptCloak->anStats[i] >= 0)
			StatsListSetValueB(hList, ptCloak->anStats[i], ptCloak->anValues[i], 0);
	}
	if (UnitGetType(hUnit) == UNIT_MONSTER && SkillsCanBeAffected(hUnit, AIKIND_CLOAKED))
		AiThinkSet(ptArea->ptGame, hUnit, MonsterReadAi(hUnit), AIKIND_CLOAKED);
	return TRUE;
}

BOOL __fastcall SkillsAssCloakOfShadows(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	ASSCLOAK tCloak;
	SKILLSTXT *ptSkill;
	void *hList;
	int nValue;
	int nRange;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates || StatsGetState(hUnit, ptSkill->aurastate))
		return FALSE;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = nSkill;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	tState.dwStatId = ptSkill->passivestat[0];
	tState.nStatValue = SkillsCalcSkillsFormula(hUnit, ptSkill->passivecalc[0], nSkill, nLevel);
	tState.dwState = ptSkill->aurastate;
	tState.pfnRemove = SkillsStateRemove;
	hList = SkillsSetState(&tState);
	if (hList == NULL)
		return FALSE;
	for (i = 1; i < 5; i++)
	{
		if (ptSkill->passivestat[i] >= 0)
		{
			nValue = SkillsCalcSkillsFormula(hUnit, ptSkill->passivecalc[i], nSkill, nLevel);
			if (nValue)
				StatsListSetValueB(hList, ptSkill->passivestat[i], nValue, 0);
		}
	}
	StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, nSkill, 0);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
	StatsUnitSetActiveStateValue(hUnit, ptSkill->aurastate, 1);
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		return FALSE;
	tCloak.nSkill = nSkill;
	tCloak.nLevel = nLevel;
	tCloak.nDuration = tState.nDuration;
	tCloak.nState = ptSkill->auratargetstate;
	for (i = 0; i < 6; i++)
	{
		tCloak.anStats[i] = ptSkill->aurastat[i];
		tCloak.anValues[i] = 0;
		if (ptSkill->aurastat[i] >= 0)
			tCloak.anValues[i] = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], nSkill, nLevel);
	}
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
#line 2161
	SkillsForArea(ptGame, hUnit, 0, 0, nRange, ptSkill->aurafilter, SkillsAssCloakAffect, &tCloak, TRUE, D2_THIS_FILE, __LINE__);
	return TRUE;
}

BOOL __fastcall SkillsAssBladeFury(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	void *hSkill;
	BOOL fThrown;
	int nMissile;
	int nDelay;
	int nNext;
	int nX;
	int nY;

	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile < 0)
		return FALSE;
	nDelay = SkillsAssGetValue(hUnit, nSkill, nLevel) - 1;
	if (nDelay <= 0)
		return FALSE;
	UnitClearFlag0(hUnit, UNITFLAG0_SKILLDONE);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nNext = SkillsGetNodeScratchC(hSkill);
	fThrown = FALSE;
	if (nNext < ptGame->nFrame)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.eMissile = nMissile;
		tCreate.nSkill = nSkill;
		tCreate.nLevel = nLevel;
		tCreate.dwFlags = MISSFLAG_TARGETABS;
		tCreate.hSource = hUnit;
		tCreate.hSpawnLocation = hUnit;
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		fThrown = TRUE;
		SkillsSetNodeScratchC(hSkill, ptGame->nFrame + nDelay);
	}
	if (StatsGetState(hUnit, STATE_INFERNO))
		SUnitDelayModeEvents(ptGame, hUnit, 1);
	return fThrown;
}

static void __fastcall SkillsAssBladeFuryEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	SkillsSetDone(hUnit);
}

BOOL __fastcall SkillsAssBladeFuryStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	void *hList;
	BOOL fThrown;
	int nEnd;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (SkillsAssGetMissile(hUnit, nSkill) < 0)
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return FALSE;
	hList = StatsFindListByState(hUnit, STATE_INFERNO);
	if (hList == NULL)
	{
		if (ptSkill->startmana > 0 && StatsUnitGetValue(hUnit, STATS_MANA, 0) < ptSkill->startmana << 8)
			return FALSE;
		nEnd = ptGame->nFrame + 21;
		hList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList == NULL)
			return FALSE;
		EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
		StatsUnitLinkList(hUnit, hList, 1);
		StatsSetListRemoveCallback(hList, SkillsAssBladeFuryEnd);
		StatsSetListState(hList, STATE_INFERNO);
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 1);
		SkillsSetNodeScratchC(hSkill, 0);
		return TRUE;
	}
	nEnd = ptGame->nFrame + 7;
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
	if (SkillsGetNodeScratchC(hSkill) > ptGame->nFrame)
	{
		SUnitDelayModeEvents(ptGame, hUnit, 1);
		return TRUE;
	}
	fThrown = SkillsAssBladeFury(ptGame, hUnit, nSkill, nLevel);
	if (fThrown)
		SkillsUseMana(ptGame, hUnit, nSkill, nLevel);
	return fThrown;
}

void __fastcall SkillsAssEquipPet(GAME *ptGame, UNIT *hOwner, UNIT *hPet, int nSkill, int nLevel, int nItemLevel, BOOL fOnInit)
{
	struct INVENTORY *ptInventory;
	SKILLINITITEM tItem;
	MONEQUIPTXT *ptRow;
	UNIT *hItem;
	DWORD dwCode;
	int nClass;
	int nItems;
	int nItem;
	int nLocation;
	int nQuality;

	if (UnitGetType(hPet) != UNIT_MONSTER)
		return;
	nClass = UnitGetClass(hPet);
	ptRow = MonEquipGetFirst(nClass);
	if (ptRow == NULL || (fOnInit && !ptRow->oninit))
		return;
	ptInventory = hPet->ptInventory;
	if (ptInventory == NULL)
		return;
	while (ptRow->monster == nClass && ptRow->level > nLevel)
		ptRow++;
	for (; ptRow->monster == nClass; ptRow++)
	{
		for (nItems = 0; nItems < 3; nItems++)
		{
			if (ptRow->loc[nItems] <= 0 || ptRow->loc[nItems] >= NUM_BODYLOCS)
				break;
		}
		if (nItems > 0)
		{
			nItem = SeedRoll(&hPet->tSeed, nItems);
			nLocation = ptRow->loc[nItem];
			if (!INVENTORYGetLocSlot(ptInventory, nLocation))
			{
				nQuality = ptRow->mod[nItem];
				if (nQuality < 0 || nQuality >= NUM_QUALITIES)
					nQuality = 0;
				dwCode = ptRow->item[nItem];
				if (dwCode == ITEMCODE_OWNERS && hOwner)
				{
					if (hOwner->ptInventory == NULL)
						continue;
					hItem = INVENTORYGetLocSlot(hOwner->ptInventory, nLocation);
					if (hItem == NULL)
						continue;
					dwCode = ITEMSGetTypeCode(hItem);
				}
				tItem.dwCode = dwCode;
				tItem.bLocation = nLocation;
				tItem.bFlag = 1;
				MonsterAddInitItem(ptGame, hPet, &tItem, nItemLevel, nQuality);
			}
		}
	}
}

static __inline void SkillsAssShadowStats(GAME *ptGame, UNIT *hPet, SKILLSTXT *ptSkill, int nSkill, int nLevel)
{
	void *hList;
	int nLife;
	int nPercent;
	int i;
	int nValue;

	if (nLevel <= 1)
		return;
	nPercent = SkillsReadParamOne(nSkill);
	nLife = StatsUnitCalcMaxHp(hPet);
	nLife += UnitCalcPercent(nLife, (nLevel - 1) * nPercent, 100);
	StatsUnitSetValue(hPet, STATS_MAXHP, nLife, 0);
	StatsUnitSetValue(hPet, STATS_HITPOINTS, nLife, 0);
	hList = StatsAllocList(ptGame->pMemPool, 0, 0, UnitGetType(hPet), UnitGetId(hPet));
	if (hList == NULL)
		return;
	StatsUnitLinkList(hPet, hList, 1);
	for (i = 0; i < 6; i++)
	{
		if (ptSkill->aurastat[i] >= 0 && ptSkill->aurastat[i] < sgptDataTables->nNumStats)
		{
			nValue = SkillsCalcSkillsFormula(hPet, ptSkill->aurastatcalc[1], nSkill, nLevel);
			StatsListSetValueB(hList, ptSkill->aurastat[i], nValue, 0);
		}
	}
	for (i = 0; i < 5; i++)
	{
		if (ptSkill->passivestat[i] >= 0 && ptSkill->passivestat[i] < sgptDataTables->nNumStats)
		{
			nValue = SkillsCalcSkillsFormula(hPet, ptSkill->passivecalc[1], nSkill, nLevel);
			StatsListSetValueB(hList, ptSkill->passivestat[i], nValue, 0);
		}
	}
	if ((short)ptSkill->sumumod > 0 && (short)ptSkill->sumumod < NUM_UMODS)
		MonsterUniqueAddMod(ptGame, hPet, (short)ptSkill->sumumod, TRUE);
}

BOOL __fastcall SkillsAssShadow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hPet;
	int nClass;
	int nMode;
	int nItemLevel;
	int nMaxLevel;
	int nDuration;
	BYTE bPetType;

	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return FALSE;
	bPetType = ptSkill->pettype;
	if (bPetType >= sgptDataTables->nNumPetTypes)
		bPetType = 0;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.hOwner = hUnit;
	tSummon.dwAiKind = 0;
	tSummon.dwClassId = nClass;
	tSummon.dwMode = nMode;
	tSummon.dwPetType = bPetType;
	tSummon.nMaxPets = SkillsCalcSkillsFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return FALSE;
	StatsUnitSetValue(hPet, STATS_LEVEL, StatsUnitGetValue(hUnit, STATS_LEVEL, 0), 0);
	SkillsAssShadowStats(ptGame, hPet, ptSkill, nSkill, nLevel);
	nItemLevel = SkillsReadParamFiveByLevel(nSkill, nLevel);
	nMaxLevel = DataTblsGetMaxLevel(0);
	nItemLevel = D2Min(D2Max(nItemLevel, 1), nMaxLevel);
	SkillsAssEquipPet(ptGame, hUnit, hPet, nSkill, nLevel, nItemLevel, FALSE);
	EventRemoveByType(ptGame, hPet, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hPet, EVENT_RUN_AI, ptGame->nFrame + 20, 0, 0);
	if (ptSkill->aurastate > 0 && ptSkill->aurastate < sgptDataTables->nNumStates)
		StatsUnitSetActiveStateBit(hPet, ptSkill->aurastate, 1);
	UnitSetLinkedUnit(hPet, hUnit);
	nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	if (nDuration > 0)
	{
		EventAdd(ptGame, hPet, EVENT_DIE, ptGame->nFrame + nDuration, 0, 0);
		MonsterUniqueAddMod(ptGame, hPet, UNIQUEMOD_TIMED, FALSE);
	}
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonTailStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	int nToHit;
	UNIT *hTarget;
	BYTE bScale;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	SkillsSetTempAttackRate(hUnit, SkillsReadParamFour(nSkill));
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	nToHit = SkillsCalcToHitByLevel(hUnit, nSkill, nLevel) + StatsUnitGetValue(hUnit, STATS_PROGRESSIVE_TOHIT, 0);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit, 0);
	if (!(tDamage.wFlags & 1))
		return FALSE;
	SkillsAssKickDamage(ptGame, &tDamage, hUnit, hTarget, nSkill, nLevel);
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonTail(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tKick;
	DAMAGE tFire;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	DAMAGE *ptHeld;
	int nRange;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (ptHeld == NULL)
		return FALSE;
	tKick = *ptHeld;
	SkillsAssChargeRelease(ptGame, hUnit, ptHeld);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	if (SUnitIsDead(hUnit))
		return TRUE;
	memset(&tFire, 0, sizeof(tFire));
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel) + StatsUnitGetValue(hUnit, STATS_PASSIVE_FIRE_MASTERY, 0);
	tFire.nFireDamage = UnitCalcPercent(tKick.nPhysicalDamage, nRange, 100);
	tFire.wFlags = 9;
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	SkillsAreaDamage(ptGame, hUnit, UnitReadX(hTarget), UnitReadY(hTarget), nRange, &tFire, 0);
	return TRUE;
}

void __fastcall SkillsAssConversionEnd(UNIT *hUnit, DWORD dwState, STATLIST *hList)
{
	int nLevel;
	int nMaxHp;
	int nFullLife;
	int nLife;

	SUnitSetAlignment(hUnit, 0, TRUE);
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	TargetsRemove(SUnitGetGame(hUnit), hUnit);
	hList = StatsFindListByState(hUnit, STATE_CONVERSION_SAVE);
	if (hList)
	{
		nLevel = StatsListGetValueA(hList, STATS_CONVERSION_LEVEL, 0);
		nMaxHp = StatsListGetValueA(hList, STATS_CONVERSION_MAXHP, 0);
		nFullLife = StatsUnitCalcMaxHp(hUnit) >> 8;
		nLife = UnitCalcPercent(nMaxHp, StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) >> 8, nFullLife);
		nLife = D2Clamp(nLife, 1, nFullLife);
		StatsUnitSetValue(hUnit, STATS_LEVEL, nLevel, 0);
		StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLife << 8, 0);
		StatsUnitSetValue(hUnit, STATS_MAXHP, nMaxHp << 8, 0);
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	for (hList = StatsFindListByMask(hUnit, 8); hList; hList = StatsFindListByMask(hUnit, 8))
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
}

static __inline BOOL SkillsAssRollConversion(UNIT *hUnit, UNIT *hTarget, int nChance)
{
	if (UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	if (MonsterGetHirelingKind(hTarget))
		return FALSE;
	if (StatsUnitGetAlignment(hTarget))
		return FALSE;
	if (!SkillsCanBeAffected(hTarget, AIKIND_CONVERTED))
		return FALSE;
	if (SeedRoll(&hUnit->tSeed, 100) <= nChance)
		return TRUE;
	return FALSE;
}

static __inline BOOL SkillsAssConvert(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, ASSMINDBLAST *ptBlast)
{
	void *hList;
	int nEnd;
	int nLevel;
	int nUnitLevel;
	int nLife;
	int nMaxHp;

	if (!SkillsAssRollConversion(hUnit, hTarget, ptBlast->nChance))
		return FALSE;
	nEnd = SeedRoll(&hUnit->tSeed, ptBlast->nLengthRange) + ptGame->nFrame + ptBlast->nLength;
	hList = StatsFindListByState(hTarget, STATE_CONVERSION);
	if (hList == NULL)
	{
		hList = StatsAllocList(ptGame->pMemPool, 2050, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList == NULL)
			return FALSE;
		StatsSetListState(hList, STATE_CONVERSION);
		StatsSetListRemoveCallback(hList, SkillsAssConversionEnd);
		StatsUnitLinkList(hTarget, hList, 1);
		StatsUnitSetActiveStateBit(hTarget, STATE_CONVERSION, 1);
	}
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
	SkillsFreeMinions(hTarget);
	SUnitSetAlignment(hTarget, 2, TRUE);
	TargetsAddToList(ptGame, hTarget, 0, hUnit->nTargetListNo);
	for (hList = StatsFindListByMask(hTarget, 8); hList; hList = StatsFindListByMask(hTarget, 8))
	{
		StatsUnitUnlinkList(hTarget, hList);
		StatsListFree(hList);
	}
	UnitSetTarget(hUnit, NULL);
	nLevel = StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
	nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	if (!nLevel || nUnitLevel >= nLevel)
		return TRUE;
	if (StatsFindListByState(hTarget, STATE_CONVERSION_SAVE))
		return TRUE;
	hList = StatsAllocList(ptGame->pMemPool, 0, 0, UnitGetType(hTarget), UnitGetId(hTarget));
	if (hList)
	{
		StatsSetListState(hList, STATE_CONVERSION_SAVE);
		StatsUnitLinkList(hTarget, hList, 1);
		nLife = StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0) >> 8;
		nMaxHp = StatsUnitCalcMaxHp(hTarget) >> 8;
		StatsListSetValueB(hList, STATS_CONVERSION_LEVEL, nLevel, 0);
		StatsListSetValueB(hList, STATS_CONVERSION_MAXHP, nMaxHp, 0);
		nLife = UnitCalcPercent(nLife, nUnitLevel, nLevel) << 8;
		nMaxHp = UnitCalcPercent(nMaxHp, nUnitLevel, nLevel) << 8;
		if (nMaxHp < 1)
			nMaxHp = 1;
		nLife = D2Min(D2Max(nLife, 1), nMaxHp);
		StatsUnitSetValue(hTarget, STATS_LEVEL, nUnitLevel, 0);
		StatsUnitSetValue(hTarget, STATS_HITPOINTS, nLife, 0);
		StatsUnitSetValue(hTarget, STATS_MAXHP, nMaxHp, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssMindBlastAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	DAMAGE tDamage;
	ASSMINDBLAST *ptBlast;

	ptBlast = (ASSMINDBLAST *)ptArea->pArg;
	if (!SkillsAssConvert(ptArea->ptGame, ptArea->hUnit, hUnit, ptBlast))
	{
		tDamage = *ptBlast->ptDamage;
		SUnitDmgApply(ptArea->ptGame, ptArea->hUnit, hUnit, TRUE, &tDamage);
		SUnitDmgReact(ptArea->ptGame, ptArea->hUnit, hUnit, &tDamage);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssMindBlast(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	ASSMINDBLAST tBlast;
	SKILLSTXT *ptSkill;
	int nRange;
	int nX;
	int nY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nRange = SkillsAssGetValue(hUnit, nSkill, nLevel);
	if (!nRange)
		nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsPhysDamage(hUnit, &tDamage, nSkill, nLevel);
	SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	tDamage.wFlags |= ptSkill->ResultFlags;
	tDamage.dwFlags0 |= ptSkill->HitFlags;
	tBlast.ptDamage = &tDamage;
	tBlast.nChance = SkillsCalcCurveParamFive(nLevel, nSkill);
	tBlast.nLength = SkillsReadParamThree(nSkill);
	tBlast.nLengthRange = SkillsReadParamFour(nSkill);
#line 2880
	SkillsForArea(ptGame, hUnit, nX, nY, nRange, ptSkill->aurafilter, SkillsAssMindBlastAffect, &tBlast, FALSE, D2_THIS_FILE, __LINE__);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonFlight(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	int nToHit;
	UNIT *hTarget;
	BYTE bScale;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if ((hUnit->nSeqPos >> 8) % 2 == 0)
	{
		LEVELDATAREC *ptLevel;
		GAMEROOM *hRoom;
		int nX;
		int nY;

		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom == NULL)
			return FALSE;
		hUnit->dwFlags0 &= ~64;
		if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
			return FALSE;
		ptLevel = LvlTblsGetLevelData(DungeonRoomGetLevelId(hRoom));
		if (ptLevel == NULL || !ptLevel->Teleport)
			return FALSE;
		if (ptLevel->Teleport == 2 && UnitTestLineBlockedToPoint(hUnit, nX, nY, 2052))
			return FALSE;
		SUnitMoveToRoom(ptGame, hUnit, NULL, nX, nY, FALSE, FALSE);
		return TRUE;
	}
	memset(&tDamage, 0, sizeof(tDamage));
	nToHit = SkillsCalcToHitByLevel(hUnit, nSkill, nLevel) + StatsUnitGetValue(hUnit, STATS_PROGRESSIVE_TOHIT, 0);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit, 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwDamagePercent = SkillsReadParamOneByLevel(nSkill, nLevel);
		SkillsAssKickDamage(ptGame, &tDamage, hUnit, hTarget, nSkill, nLevel);
	}
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	SkillsAssChargeRelease(ptGame, hUnit, SUnitDmgFindHeld(hUnit, hTarget));
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	return TRUE;
}

BOOL __fastcall SkillsAssBladeShieldStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	SKILLSTXT *ptSkill;
	void *hList;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!SkillsFindByKeyAnyItem(hUnit, nSkill))
		return FALSE;
	if (SkillsAssGetMissile(hUnit, nSkill) <= 0)
		return FALSE;
	if (SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel) <= 0)
		return FALSE;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	SkillsEndStateGroup(hUnit, ptSkill->aurastate, FALSE);
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = nSkill;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	tState.dwStatId = -1;
	tState.dwState = ptSkill->aurastate;
	hList = SkillsSetState(&tState);
	if (hList)
	{
		SkillsSetAuraStats(hUnit, hList, ptSkill, nSkill, nLevel);
		StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, nSkill, 0);
		StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
		StatsUnitSetActiveStateValue(hUnit, ptSkill->aurastate, 1);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssAreaPulse(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	int nRange;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nRange = SkillsAssGetValue(hUnit, nSkill, nLevel);
	if (!nRange)
		nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.dwFlags0 = 2;
	SkillsPhysDamage(hUnit, &tDamage, nSkill, nLevel);
	SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	if (ptSkill->HitClass)
		tDamage.dwHitClass = ptSkill->HitClass;
#line 3063
	SkillsForArea(ptGame, hUnit, 0, 0, nRange, ptSkill->aurafilter, SkillsAssAreaCopy, &tDamage, FALSE, D2_THIS_FILE, __LINE__);
	return TRUE;
}

BOOL __fastcall SkillsAssAreaHitAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	DAMAGE tDamage;
	ASSAREAHIT *ptHit;

	ptHit = (ASSAREAHIT *)ptArea->pArg;
	tDamage = *ptHit->ptDamage;
	SkillsRollHitFlags(ptArea->ptGame, ptArea->hUnit, hUnit, ptHit->wFlags, ptHit->nToHit, &tDamage, 1);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwFlags0 |= ptHit->dwFlags0;
		if (ptHit->bScale)
			SUnitDmgRoll(ptArea->ptGame, ptArea->hUnit, hUnit, &tDamage, FALSE, ptHit->bScale);
		SUnitDmgHold(ptArea->ptGame, ptArea->hUnit, hUnit, &tDamage, 128);
		SUnitDmgDeliver(ptArea->ptGame, ptArea->hUnit, hUnit, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssAreaHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	ASSAREAHIT tHit;
	SKILLSTXT *ptSkill;
	int nRange;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nRange = SkillsAssGetValue(hUnit, nSkill, nLevel);
	if (!nRange)
		nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.dwFlags0 = 2;
	SkillsPhysDamage(hUnit, &tDamage, nSkill, nLevel);
	SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	if (ptSkill->HitClass)
		tDamage.dwHitClass = ptSkill->HitClass;
	tHit.ptDamage = &tDamage;
	tHit.wFlags = ptSkill->ResultFlags;
	tHit.dwFlags0 = ptSkill->HitFlags;
	tHit.bScale = ptSkill->SrcDam;
	if (!(ptSkill->ResultFlags & 1))
		tHit.nToHit = SkillsCalcToHitByLevel(hUnit, nSkill, nLevel);
#line 3148
	SkillsForArea(ptGame, hUnit, 0, 0, nRange, ptSkill->aurafilter, SkillsAssAreaHitAffect, &tHit, FALSE, D2_THIS_FILE, __LINE__);
	return TRUE;
}

BOOL __fastcall SkillsAssBladeShield(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	if (SkillsFindByKeyAnyItem(hUnit, nSkill))
	{
		if (!DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
			SkillsAssAreaHit(ptGame, hUnit, nSkill, nLevel);
		return TRUE;
	}
	return FALSE;
}
