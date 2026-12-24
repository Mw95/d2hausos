/* The statement logic of all functions that 1.10 changed follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkilPal.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterMode.h"
#include "../PLAYER/Player.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitMsg.h"
#include "SkillAss.h"
#include "SkillNec.h"
#include "Skills.h"
#include "SkilPal.h"

#define FIND_ANY				3
#define CHARGE_RUNS				1
#define CHARGE_ARRIVED			2
#define NUM_AURA_STATS			6
#define NUM_PASSIVE_STATS		5

struct PALAURA
{
	int nState;
	int nSkill;
	int nLevel;
	int nLength;
	int anStat[NUM_AURA_STATS];
	int anValue[NUM_AURA_STATS];
	int nDone;
	void *ptList;
	int nEndState;
	void *pAttached;
};

struct PALREDEEM
{
	int nSkill;
	int nLevel;
	int nDone;
};

static __inline void SkillsPalSetConversion(UNIT *hUnit, SKILLSTXT *ptSkill, int nSkill, int nLevel, DAMAGE *ptDamage)
{
	if (ptSkill->EType > 0)
	{
		ptDamage->nConvPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel);
		if (ptDamage->nConvPercent > 0)
			ptDamage->bConvType = ptSkill->EType;
	}
}

static __inline void SkillsPalPay(UNIT *hUnit, int nMana, int nDone)
{
	if (nMana > 0 && UnitGetType(hUnit) == UNIT_PLAYER)
	{
		if (nDone > 0)
		{
			StatsUnitSetActiveStateBit(hUnit, STATE_NOMANAREGEN, 1);
			SkillsSpendMana(hUnit, nMana);
		}
		else
			StatsUnitSetActiveStateBit(hUnit, STATE_NOMANAREGEN, 0);
	}
}

BOOL __fastcall SkillsSacrificeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nPercent;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!UnitGetSkillThirdCached(hUnit))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (!UnitTestPositionClear(hUnit, hTarget, 0))
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
	if (tDamage.wFlags & 1)
	{
		nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, TRUE, NULL, 0, 0, nPercent, 0, ptSkill->SrcDam);
		SkillsPalSetConversion(hUnit, ptSkill, nSkill, nLevel, &tDamage);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		tDamage.dwFlags0 = 1;
		tDamage.wFlags |= ptSkill->ResultFlags;
		tDamage.dwFlags0 = ptSkill->HitFlags | 1;
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	return TRUE;
}

BOOL __fastcall SkillsSacrifice(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	DAMAGE *ptHeld;
	UNIT *hTarget;
	int nDamage;
	int nLife;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (ptHeld)
	{
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.dwFlags0 |= 4096;
		nDamage = ptHeld->nPhysicalDamage;
		nLife = StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0);
		nDamage = min(nLife, nDamage);
		tDamage.nPhysicalDamage = UnitCalcPercent(nDamage, SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel), 100);
		tDamage.nTotalDamage = tDamage.nPhysicalDamage;
		SUnitDmgApply(ptGame, hUnit, hUnit, FALSE, &tDamage);
		SUnitDmgReact(ptGame, hUnit, hUnit, &tDamage);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsSmite(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	ITEMSTXT *ptItem;
	UNIT *hTarget;
	UNIT *hShield;
	void *hList;
	int nListSkill;
	int nListLevel;
	int nMin;
	int nMax;
	int nPercent;
	int nStun;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (!UnitTestPositionClear(hUnit, hTarget, 0))
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		if (!INVENTORYFindShieldInHands(hUnit->ptInventory, &hShield))
			return FALSE;
		ptItem = ItemTblsGetItemStats(UnitGetClass(hShield));
		if (ptItem == NULL)
			return FALSE;
		nMin = ptItem->mindam << 8;
		nMax = ptItem->maxdam << 8;
		if (StatsGetState(hUnit, STATE_HOLYSHIELD))
		{
			hList = StatsFindListByState(hUnit, STATE_HOLYSHIELD);
			if (hList)
			{
				nListSkill = StatsGetListSkill(hList);
				nListLevel = StatsGetListSkillLevel(hList);
				nMin += SkillsCalcValueA(hUnit, nListSkill, nListLevel, 1);
				nMax += SkillsCalcValueB(hUnit, nListSkill, nListLevel, 1);
			}
		}
		nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, FALSE, hShield, nMin, nMax, nPercent, 0, 128);
		nStun = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
		SkillsPalSetConversion(hUnit, ptSkill, nSkill, nLevel, &tDamage);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		tDamage.dwFlags0 = 2;
		tDamage.nStunLength = nStun;
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0, 0);
		tDamage.wFlags |= 1;
	}
	else
	{
		MonsterEvalSetDamage(hUnit, MONMODE_ATTACK2);
		tDamage.nStunLength = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0, 0);
	}
	if (tDamage.wFlags & 1)
	{
		tDamage.wFlags |= ptSkill->ResultFlags;
		tDamage.dwFlags0 |= ptSkill->HitFlags;
	}
	tDamage.dwHitClass = 101;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	return TRUE;
}

static void __fastcall SkillsPalAuraEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	if (StatsGetState(hUnit, STATE_NOMANAREGEN))
		StatsUnitSetActiveStateBit(hUnit, STATE_NOMANAREGEN, 0);
	SkillsRestorePassives(hUnit);
	SkillsClampLife(hUnit);
}

static __inline BOOL SkillsPalCleanse(GAME *ptGame, UNIT *hUnit, int nPercent)
{
	void *hList;
	BOOL fDone;
	int nState;
	int nEnd;
	int nLeft;
	int i;

	fDone = FALSE;
	if (StatsGetState(hUnit, STATE_POISON))
	{
		hList = StatsFindListByState(hUnit, STATE_POISON);
		if (hList)
		{
			nLeft = StatsGetListEndFrame(hList) - ptGame->nFrame;
			nEnd = UnitCalcPercent(nLeft, nPercent, 100) + ptGame->nFrame;
			StatsSetListEndFrame(hList, nEnd);
			EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
			fDone = TRUE;
		}
	}
	for (i = 0; i < sgptDataTables->tStatesCurse.nCount; i++)
	{
		nState = sgptDataTables->tStatesCurse.pwStates[i];
		if (StatsGetState(hUnit, nState))
		{
			hList = StatsFindListByState(hUnit, nState);
			if (hList)
			{
				if (StatsTestStateSharedListBase(nState))
				{
					nLeft = StatsGetListEndFrame(hList) - ptGame->nFrame;
					nEnd = UnitCalcPercent(nLeft, nPercent, 100) + ptGame->nFrame;
					StatsSetListEndFrame(hList, nEnd);
					EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
				}
				fDone = TRUE;
			}
		}
	}
	return fDone;
}

static BOOL __fastcall SkillsPalAuraAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	SKILLSTATE tState;
	ITEMSTATCOSTTXT *ptStat;
	PALAURA *ptAura;
	void *hList;
	void *hOld;
	int nStat;
	int nValue;
	int nNow;
	int nMost;
	int nEffect;
	int i;

	ptAura = (PALAURA *)ptArea->pArg;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = ptArea->hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = ptAura->nSkill;
	tState.nLevel = ptAura->nLevel;
	tState.nDuration = ptAura->nLength;
	tState.dwStatId = -1;
	tState.nStatValue = 0;
	tState.dwState = ptAura->nState;
	if (ptAura->pAttached)
		tState.pfnRemove = (PFNSTATLISTREMOVED)ptAura->pAttached;
	else if (ptArea->hUnit == hUnit)
		tState.pfnRemove = SkillsPalAuraEnd;
	hList = SkillsSetState(&tState);
	if (hList == NULL)
		return FALSE;
	ptAura->ptList = hList;
	for (i = 0; i < NUM_AURA_STATS; i++)
	{
		nValue = ptAura->anValue[i];
		if (!nValue)
			continue;
		nStat = ptAura->anStat[i];
		if (nStat <= 0 || nStat >= sgptDataTables->nNumStats)
			continue;
		if (nStat == STATS_ITEM_POISONLENGTHRESIST)
		{
			if (SkillsPalCleanse(ptArea->ptGame, hUnit, nValue))
				ptAura->nDone++;
			continue;
		}
		nValue = SkillsCurseResist(hUnit, nStat, nValue);
		if (!nValue)
			continue;
		ptStat = ItemStatCostGetRec(nStat);
		if (ptStat == NULL)
			continue;
		if (!(ptStat->abFlags[0] & gdwBitMasks[4]))
		{
			if (StatsListGetValueA(hList, nStat, 0) != nValue)
				StatsUnitSetActiveStateValue(hUnit, tState.dwState, 1);
			switch (nStat)
			{
			case STATS_VELOCITYPERCENT:
			case STATS_ATTACKRATE:
				nEffect = SUnitDmgGetColdEffect(SUnitGetGame(hUnit), hUnit);
				if (nValue < nEffect)
					nValue = nEffect;
				break;
			}
			StatsListSetValueB(hList, nStat, nValue, 0);
			if (nStat == STATS_ATTACKRATE)
				StatsListSetValueB(hList, STATS_OTHER_ANIMRATE, nValue, 0);
			ptAura->nDone++;
		}
		else
		{
			nNow = StatsUnitGetValue(hUnit, nStat, 0);
			nValue += nNow;
			nMost = (WORD)ptStat->maxstat;
			if (nMost < sgptDataTables->nNumStats)
			{
				nMost = StatsUnitGetValue(hUnit, nMost, 0);
				nValue = D2Min(nValue, nMost);
			}
			if (nValue != nNow)
			{
				StatsUnitSetValue(hUnit, nStat, nValue, 0);
				ptAura->nDone++;
			}
		}
	}
#line 412
	UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, ptAura->nSkill, 0);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, ptAura->nLevel, 0);
	if (ptAura->nEndState > 0)
	{
		hOld = StatsFindListByState(hUnit, ptAura->nEndState);
		if (hOld)
		{
			StatsUnitUnlinkList(hUnit, hOld);
			StatsListFree(hOld);
			StatsUnitSetActiveStateValue(hUnit, ptAura->nEndState, 1);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsPalAura(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	PALAURA tAura;
	SKILLSTXT *ptSkill;
	int nCost;
	int nMana;
	int nRange;
	int nStat;
	int nValue;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nCost = SkillsCalcManaCost(nSkill, nLevel);
	nMana = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	memset(&tAura, 0, sizeof(tAura));
	tAura.nSkill = nSkill;
	tAura.nLevel = nLevel;
	tAura.nLength = SkillsGetPeriodFrame(ptGame, hUnit, ptSkill, nSkill, nLevel) + (1 - ptGame->nFrame);
	if (ptSkill->passivestate > 0)
		tAura.nEndState = ptSkill->passivestate;
	if (UnitGetType(hUnit) != UNIT_PLAYER || nMana >= nCost)
	{
		for (i = 0; i < NUM_AURA_STATS; i++)
		{
			nStat = ptSkill->aurastat[i];
			if (nStat < 0)
				break;
			tAura.anStat[i] = nStat;
			tAura.anValue[i] = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], nSkill, nLevel);
		}
	}
	if (ptSkill->aurastate > 0 && ptSkill->aurastate < sgptDataTables->nNumStates)
	{
		tAura.nState = ptSkill->aurastate;
		SkillsCallForUnit(ptGame, hUnit, SkillsPalAuraAffect, &tAura);
		if (tAura.ptList && nMana > nCost && ptSkill->passivestate <= 0)
		{
			for (i = 0; i < NUM_PASSIVE_STATS; i++)
			{
				nStat = ptSkill->passivestat[i];
				nValue = SkillsCalcSkillsFormula(hUnit, ptSkill->passivecalc[i], nSkill, nLevel);
				if (nValue && nStat > 0 && nStat < sgptDataTables->nNumStats)
					StatsListSetValueB(tAura.ptList, nStat, nValue, 0);
			}
		}
	}
	if (ptSkill->auratargetstate >= 0 && ptSkill->auratargetstate < sgptDataTables->nNumStates)
	{
		tAura.nState = ptSkill->auratargetstate;
		nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
#line 501
		SkillsForArea(ptGame, hUnit, 0, 0, nRange, ptSkill->aurafilter, SkillsPalAuraAffect, &tAura, TRUE, D2_THIS_FILE, __LINE__);
		SkillsPalPay(hUnit, nCost, tAura.nDone);
		return TRUE;
	}
	return TRUE;
}

static __inline void SkillsPalAuraPass(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, PALAURA *ptAura)
{
	SKILLAREA tArea;
	PALAURA tAura;
	int i;

	memset(&tAura, 0, sizeof(tAura));
	tAura.nState = ptAura->nState;
	tAura.nSkill = ptAura->nSkill;
	tAura.nLevel = ptAura->nLevel;
	tAura.nLength = ptAura->nLength;
	for (i = 0; i < NUM_AURA_STATS; i++)
	{
		tAura.anStat[i] = ptAura->anStat[i];
		tAura.anValue[i] = ptAura->anValue[i];
	}
	tArea.hUnit = hOwner;
	tArea.pArg = &tAura;
	tArea.ptGame = ptGame;
	SkillsPalAuraAffect(&tArea, hUnit);
}

static BOOL __fastcall SkillsPalHurtAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	PALAURA *ptAura;
	GAME *ptGame;
	UNIT *hOwner;

	ptGame = ptArea->ptGame;
	ptAura = (PALAURA *)ptArea->pArg;
	hOwner = ptArea->hUnit;
	if (ptAura->nEndState)
		SkillsPalAuraPass(ptGame, hOwner, hUnit, ptAura);
	if (ptAura->pAttached)
	{
		DAMAGE tDamage;

		tDamage = *(DAMAGE *)ptAura->pAttached;
		SUnitDmgApply(ptGame, hOwner, hUnit, TRUE, &tDamage);
		SUnitDmgReact(ptGame, hOwner, hUnit, &tDamage);
	}
	return TRUE;
}

static __inline BOOL SkillsPalAuraDamage(UNIT *hUnit, SKILLSTXT *ptSkill, int nSkill, int nLevel, DAMAGE *ptDamage)
{
	memset(ptDamage, 0, sizeof(*ptDamage));
	if (!SkillsElemDamage(hUnit, ptDamage, nSkill, nLevel))
		return FALSE;
	ptDamage->dwHitClass |= 13;
	if (ptSkill->HitClass)
		ptDamage->dwHitClass = ptSkill->HitClass;
	ptDamage->wFlags |= ptSkill->ResultFlags | 32;
	ptDamage->dwFlags0 |= ptSkill->HitFlags;
	return TRUE;
}

BOOL __fastcall SkillsPalHurtAura(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	PALAURA tOwn;
	PALAURA tAura;
	SKILLSTXT *ptSkill;
	int nCost;
	int nMana;
	int nLength;
	int nRange;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	nCost = SkillsCalcManaCost(nSkill, nLevel);
	nMana = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	nLength = SkillsGetPeriodFrame(ptGame, hUnit, ptSkill, nSkill, nLevel);
	nLength += 1 - ptGame->nFrame;
	memset(&tOwn, 0, sizeof(tOwn));
	tOwn.nLevel = nLevel;
	tOwn.nSkill = nSkill;
	tOwn.nState = ptSkill->aurastate;
	tOwn.nLength = nLength;
	for (i = 0; i < NUM_PASSIVE_STATS; i++)
	{
		tOwn.anStat[i] = ptSkill->passivestat[i];
		if (UnitGetType(hUnit) != UNIT_PLAYER || nMana >= nCost)
			tOwn.anValue[i] = SkillsCalcSkillsFormula(hUnit, ptSkill->passivecalc[i], nSkill, nLevel);
	}
	SkillsCallForUnit(ptGame, hUnit, SkillsPalAuraAffect, &tOwn);
	if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
		return TRUE;
	tAura.nSkill = nSkill;
	tAura.nLevel = nLevel;
	tAura.nLength = nLength;
	tAura.nState = ptSkill->auratargetstate;
	tAura.pAttached = NULL;
	tAura.nDone = 0;
	tAura.nEndState = 0;
	if (ptSkill->auratargetstate >= 0 && ptSkill->auratargetstate < sgptDataTables->nNumStates)
	{
		for (i = 0; i < NUM_AURA_STATS; i++)
		{
			tAura.anStat[i] = ptSkill->aurastat[i];
			if (nMana >= nCost)
			{
				tAura.anValue[i] = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], nSkill, nLevel);
				if (tAura.anValue[i])
					tAura.nEndState = 1;
			}
			else
				tAura.anValue[i] = 0;
		}
	}
	if (SkillsPalAuraDamage(hUnit, ptSkill, nSkill, nLevel, &tDamage))
		tAura.pAttached = &tDamage;
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
#line 697
	SkillsForArea(ptGame, hUnit, 0, 0, nRange, ptSkill->aurafilter, SkillsPalHurtAffect, &tAura, FALSE, D2_THIS_FILE, __LINE__);
	SkillsPalPay(hUnit, nCost, tAura.nDone);
	return TRUE;
}

static __inline int SkillsPalCheckClass(int nClass)
{
	if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats)
		return nClass;
	return -1;
}

static __inline int SkillsPalGetBaseClass(UNIT *hUnit)
{
	MONSTATS *ptStats;
	int nClass;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return -1;
	nClass = UnitGetClass(hUnit);
	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return nClass;
	return ptStats->nBaseId;
}

static __inline int SkillsPalGetClass(UNIT *hUnit)
{
	int nClass;

	nClass = SkillsPalGetBaseClass(hUnit);
	return SkillsPalCheckClass(nClass);
}

BOOL __fastcall SkillsChargeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MONMODECHANGE tReq;
	CHARSTATSTXT *ptPlayerStats;
	MONSTATS *ptStats;
	UNIT *hTarget;
	void *ptPath;
	void *hSkill;
	int nClass;
	int nMode;
	int nVelocity;
	int nPercent;

	if (!SkillsGetRec(nSkill))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		if (UnitTestPositionClear(hUnit, hTarget, 0))
		{
			if (UnitGetType(hUnit) == UNIT_PLAYER)
				return SkillsWhirlAt(ptGame, hUnit, hTarget);
			SUnitSetMode(ptGame, hUnit, MONMODE_NEUTRAL);
			UnitSetSkillThirdCached(hUnit, 0);
			nClass = SkillsPalGetClass(hUnit);
			switch (nClass)
			{
			case MONSTER_TOMBVIPER:
			case MONSTER_DURIEL:
				nMode = MONMODE_ATTACK2;
				break;
			default:
				nMode = MONMODE_ATTACK1;
				break;
			}
			MonsterModeInit(hUnit, nMode, &tReq);
			tReq.hTarget = hTarget;
			return MonsterModeSet(ptGame, &tReq, TRUE);
		}
		if (!StatsGetState(hTarget, STATE_UNINTERRUPTABLE))
		{
			SkillsSetNodeScratchC(hSkill, UnitGetType(hTarget));
			SkillsSetNodeScratchD(hSkill, UnitGetId(hTarget));
		}
		else
		{
			SkillsSetNodeScratchC(hSkill, UNIT_NONE);
			SkillsSetNodeScratchD(hSkill, 0);
		}
	}
	else
	{
		SkillsSetNodeScratchC(hSkill, UNIT_NONE);
		SkillsSetNodeScratchD(hSkill, 0);
	}
	SkillsSetNodeScratchF(hSkill, 7);
	nVelocity = 256;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		ptPlayerStats = CharStatsGetRec(UnitGetClass(hUnit));
		if (ptPlayerStats)
			nVelocity = ptPlayerStats->RunVelocity << 8;
	}
	else
	{
		nClass = UnitGetClass(hUnit);
		ptStats = MonStatsGetRec(nClass);
		if (ptStats)
		{
			nVelocity = ptStats->Run << 8;
			if (nClass == MONSTER_DURIEL)
				SkillsSetNodeScratchF(hSkill, 15);
			PathClearKeptTarget(ptPath);
			PathSetDistMax(ptPath, 20);
		}
	}
	nPercent = StatsUnitGetValue(hUnit, STATS_VELOCITYPERCENT, 0);
	if (nPercent <= 50)
		nPercent = 50;
	nPercent += SkillsReadParamOne(nSkill);
#line 815
	PathSetVelocity(ptPath, UnitCalcPercent(nVelocity, nPercent, 100), D2_THIS_FILE, __LINE__);
	PathCompute(ptPath, hUnit, 0);
	SkillsSetNodeFlags(hSkill, 4096 | CHARGE_RUNS);
	StatsUnitSetActiveStateBit(hUnit, STATE_SKILL_MOVE, 1);
	return TRUE;
}

int SkillsPalGetHitFrame(UNIT *hUnit)
{
	MONSEQTXT *ptSequence;
	int nCount;
	int i;

	ptSequence = OverlayTblsGetAnimSequence(hUnit);
	if (ptSequence == NULL)
		return 7;
	nCount = SequenceGetFrameCount(hUnit);
	for (i = 0; i < nCount; i++)
	{
		if (!ptSequence->event)
			return i - 1;
	}
	return 7;
}

BOOL __fastcall SkillsCharge(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hSkill;
	DWORD dwFlags;
	DWORD eTargetType;
	DWORD dwTargetId;
	int nHitFrame;
	int nReach;
	int nMode;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	if (OverlayTblsGetAnimSequence(hUnit))
		SequenceGetFrameCount(hUnit);
	nHitFrame = SkillsPalGetHitFrame(hUnit);
	eTargetType = SkillsGetNodeScratchC(hSkill);
	dwTargetId = SkillsGetNodeScratchD(hSkill);
	hTarget = NULL;
	if (eTargetType != UNIT_NONE)
		hTarget = SUnitFind(ptGame, eTargetType, dwTargetId);
	dwFlags = SkillsGetNodeFlags(hSkill);
	if (dwFlags & CHARGE_RUNS)
	{
		nReach = 0;
		if (UnitGetType(hUnit) == UNIT_MONSTER && (dwFlags & CHARGE_ARRIVED))
			nReach = 3;
		if (hTarget && UnitTestPositionClear(hUnit, hTarget, nReach))
		{
			SkillsSetNodeFlags(hSkill, 0);
			SUnitSetModeFrame(ptGame, hUnit, nHitFrame + 1);
			SUnitMsgSkillDone(hUnit, nSkill);
			return TRUE;
		}
		if (dwFlags & CHARGE_ARRIVED)
		{
			SkillsSetNodeFlags(hSkill, 0);
			SUnitMsgSkillDone(hUnit, nSkill);
			hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, 3, FIND_ANY, dwTargetId, NULL);
			if (hTarget && UnitTestPositionClear(hUnit, hTarget, 0))
			{
				SkillsSetNodeScratchC(hSkill, UnitGetType(hTarget));
				SkillsSetNodeScratchD(hSkill, UnitGetId(hTarget));
				return TRUE;
			}
			if (UnitGetType(hUnit) != UNIT_MONSTER || SkillsPalGetClass(hUnit) != MONSTER_REANIMATEDHORDE1 || SkillsPalGetClass(hUnit) != MONSTER_SIEGEBEAST1)
			{
				EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
				EventAdd(ptGame, hUnit, EVENT_MODEEND, ptGame->nFrame + 1, 0, 0);
			}
			return FALSE;
		}
		if (ptGame->nFrame - (hUnit->nAnimPos >> 8) >= nHitFrame)
		{
			SUnitSetModeFrame(ptGame, hUnit, 0);
			SkillsSetNodeFlags(hSkill, CHARGE_RUNS);
		}
		EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
		EventAdd(ptGame, hUnit, EVENT_MODEFRAME, ptGame->nFrame + 1, 1, 0);
		hUnit->dwFlags0 &= ~64;
		return TRUE;
	}
	SkillsSetNodeFlags(hSkill, 0);
	SkillsSetNodeScratchC(hSkill, 0);
	SkillsSetNodeScratchD(hSkill, 0);
	SUnitMsgSkillDone(hUnit, nSkill);
	SUnitSetModeFrame(ptGame, hUnit, nHitFrame);
	SkillsSetDone(hUnit);
	if (hTarget == NULL)
	{
		hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, 3, FIND_ANY, -1, NULL);
		if (hTarget == NULL)
		{
			EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
			EventAdd(ptGame, hUnit, EVENT_MODEEND, ptGame->nFrame + 1, 0, 0);
			return FALSE;
		}
	}
	nReach = 0;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
		nReach = 3;
	if (!UnitTestPositionClear(hUnit, hTarget, nReach) || SUnitIsDead(hUnit))
		return TRUE;
	{
		DAMAGE tDamage;

		memset(&tDamage, 0, sizeof(tDamage));
		if (UnitGetType(hUnit) == UNIT_PLAYER)
			tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0) | 8;
		else
			tDamage.wFlags = 9;
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		SkillsPalSetConversion(hUnit, ptSkill, nSkill, nLevel, &tDamage);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		if (UnitGetType(hUnit) == UNIT_MONSTER)
		{
			switch (SkillsPalCheckClass(UnitGetClass(hUnit)))
			{
			case MONSTER_TOMBVIPER:
				nMode = MONMODE_SKILL1;
				break;
			case MONSTER_DURIEL:
			case MONSTER_REANIMATEDHORDE1:
				nMode = MONMODE_ATTACK2;
				break;
			default:
				nMode = MONMODE_ATTACK1;
				break;
			}
			MonsterEvalSetDamage(hUnit, nMode);
		}
		tDamage.dwHitClass = 112;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, ptSkill->SrcDam);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		UnitAddAnimOverlay(hTarget, OVERLAY_BASH, 0);
	}
	return TRUE;
}

static __inline int SkillsPalRollWeapon(UNIT *hUnit)
{
	int nMin;
	int nMax;

	if (PlayerGetSkillWeapon(hUnit))
	{
		if (INVENTORYTestCanEquipSlot(hUnit, hUnit->ptInventory) == 2)
		{
			nMin = StatsUnitGetValue(hUnit, STATS_SECONDARY_MINDAMAGE, 0);
			nMax = StatsUnitGetValue(hUnit, STATS_SECONDARY_MAXDAMAGE, 0);
		}
		else
		{
			nMin = StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0);
			nMax = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE, 0);
		}
	}
	else
	{
		nMin = StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0);
		if (nMin <= 0)
			nMin = 1;
		nMax = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE, 0);
		if (nMax <= 1)
			nMax = 2;
	}
	nMin <<= 8;
	nMax <<= 8;
	if (nMin < 1)
		nMin = 256;
	if (nMax <= nMin)
		nMax = nMin + 256;
	return SeedRoll(&hUnit->tSeed, nMax - nMin) + nMin;
}

BOOL __fastcall SkillsVengeanceStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hSkill;
	int nRoll;
	int nPercent;
	int nMastery;
	int nWhich;
	int nDamage;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, TRUE, NULL, 0, 0, 0, 0, ptSkill->SrcDam);
		tDamage.dwFlags0 = 1;
		tDamage.wFlags |= ptSkill->ResultFlags;
		tDamage.dwFlags0 |= ptSkill->HitFlags;
		nRoll = SkillsPalRollWeapon(hUnit);
		nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		if (nPercent != 0)
		{
			nMastery = StatsUnitGetValue(hUnit, STATS_PASSIVE_FIRE_MASTERY, 0);
			if (nMastery != 0)
				nPercent += UnitCalcPercent(nPercent, nMastery, 100);
		}
		nDamage = UnitCalcPercent(nRoll, nPercent, 100);
		tDamage.nFireDamage += nDamage;
		nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
		if (nPercent != 0)
		{
			nMastery = StatsUnitGetValue(hUnit, STATS_PASSIVE_COLD_MASTERY, 0);
			if (nMastery != 0)
				nPercent += UnitCalcPercent(nPercent, nMastery, 100);
		}
		nDamage = UnitCalcPercent(nRoll, nPercent, 100);
		tDamage.nColdDamage += nDamage;
		nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel);
		if (nPercent != 0)
		{
			nMastery = StatsUnitGetValue(hUnit, STATS_PASSIVE_LTNG_MASTERY, 0);
			if (nMastery != 0)
				nPercent += UnitCalcPercent(nPercent, nMastery, 100);
		}
		nDamage = UnitCalcPercent(nRoll, nPercent, 100);
		tDamage.nLightningDamage += nDamage;
		tDamage.nColdLength += SkillsCalcELenByLevel(hUnit, nSkill, nLevel, 1);
		nWhich = SkillsGetNodeScratchC(hSkill);
		switch (nWhich)
		{
		case 0:
			tDamage.dwHitClass = 32;
			break;
		case 1:
			tDamage.dwHitClass = 48;
			break;
		case 2:
			tDamage.dwHitClass = 64;
			break;
		}
		SkillsSetNodeScratchC(hSkill, (nWhich + 1) % 3);
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	return TRUE;
}

BOOL __fastcall SkillsBlessedHammer(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hMissile;
	void *ptPath;
	int nMissile;
	int nX;
	int nY;
	int nPercent;
	int nValue;

	if (!SkillsGetRec(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile <= 0)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	SkillsSetDone(hUnit);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	tCreate.nLevel = nLevel;
	tCreate.nSkill = nSkill;
	tCreate.eMissile = nMissile;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile == NULL)
		return FALSE;
	ptPath = hMissile->ptPath;
	PathSetType(ptPath, 14);
	PathCompute(ptPath, hMissile, 0);
	nPercent = SkillsCalcStateDamage(hUnit, nSkill);
	if (nPercent)
	{
		nValue = StatsUnitGetBaseValue(hMissile, STATS_MAGICMINDAM, 0);
		nValue = UnitCalcPercent(nValue, nPercent + 100, 100);
		StatsUnitSetValue(hMissile, STATS_MAGICMINDAM, nValue, 0);
		nValue = StatsUnitGetBaseValue(hMissile, STATS_MAGICMAXDAM, 0);
		nValue = UnitCalcPercent(nValue, nPercent + 100, 100);
		StatsUnitSetValue(hMissile, STATS_MAGICMAXDAM, nValue, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsHolyShieldStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	if (hUnit->ptInventory == NULL)
		return FALSE;
	return INVENTORYFindShieldInHands(hUnit->ptInventory, NULL) != 0;
}

static void __fastcall SkillsConversionEnd(UNIT *hUnit, DWORD dwState, STATLIST *hList)
{
	int nLevel;
	int nMaxLife;
	int nCurMax;
	int nLife;
	int nNewLife;

	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	SUnitSetAlignment(hUnit, 0, TRUE);
	TargetsRemove(SUnitGetGame(hUnit), hUnit);
	hList = StatsFindListByState(hUnit, STATE_CONVERSION_SAVE);
	if (hList == NULL)
		return;
	nLevel = StatsListGetValueA(hList, STATS_CONVERSION_LEVEL, 0);
	nMaxLife = StatsListGetValueA(hList, STATS_CONVERSION_MAXHP, 0);
	nCurMax = StatsUnitCalcMaxHp(hUnit) >> 8;
	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) >> 8;
	nNewLife = 1;
	if (nCurMax)
		nNewLife = UnitCalcPercent(nMaxLife, nLife, nCurMax);
	StatsUnitSetValue(hUnit, STATS_LEVEL, nLevel, 0);
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nNewLife << 8, 0);
	StatsUnitSetValue(hUnit, STATS_MAXHP, nMaxLife, 0);
	StatsUnitUnlinkList(hUnit, hList);
	StatsListFree(hList);
	for (hList = StatsFindListByMask(hUnit, 8); hList; hList = StatsFindListByMask(hUnit, 8))
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
}

static __inline BOOL SkillsPalCanConvert(UNIT *hUnit, int nLevel, BOOL fRoll, int nSkill, UNIT *hTarget)
{
	SKILLSTXT *ptSkill;
	int nChance;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (MonsterGetHirelingKind(hTarget) || UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	if (StatsUnitGetAlignment(hTarget))
		return FALSE;
	if (!SkillsCanBeAffected(hTarget, 11))
		return FALSE;
	nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (fRoll && SeedRoll(&hUnit->tSeed, 100) >= nChance)
		return FALSE;
	return TRUE;
}

static __inline BOOL SkillsPalTryConvert(UNIT *hUnit, int nLevel, int nSkill, UNIT *hTarget)
{
	BOOL fConvert;

	fConvert = FALSE;
	if (SUnitDmgFindHeld(hUnit, hTarget))
		fConvert = SkillsPalCanConvert(hUnit, nLevel, TRUE, nSkill, hTarget);
	return fConvert;
}

BOOL __fastcall SkillsConversion(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hList;
	BOOL fConvert;
	int nEnd;
	int nTargetLevel;
	int nUnitLevel;
	int nLife;
	int nMaxLife;
	int nNewLife;
	int nNewMax;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	SkillsSetDone(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	fConvert = SkillsPalTryConvert(hUnit, nLevel, nSkill, hTarget);
	if (ptSkill->auratargetstate < 0)
	{
NotConverted:
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		return TRUE;
	}
	if (ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		goto NotConverted;
	if (!fConvert)
		goto NotConverted;
	nEnd = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel) + ptGame->nFrame;
	if (nEnd <= ptGame->nFrame + 1)
		nEnd = ptGame->nFrame + 1;
	hList = StatsFindListByState(hTarget, ptSkill->auratargetstate);
	if (hList == NULL)
	{
		hList = StatsAllocList(ptGame->pMemPool, 2050, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList == NULL)
			return FALSE;
		StatsSetListState(hList, ptSkill->auratargetstate);
		StatsSetListRemoveCallback(hList, SkillsConversionEnd);
		StatsUnitLinkList(hTarget, hList, TRUE);
		StatsUnitSetActiveStateBit(hTarget, ptSkill->auratargetstate, 1);
	}
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
	SkillsFreeMinions(hTarget);
	SUnitSetAlignment(hTarget, 2, TRUE);
	TargetsAddToList(ptGame, hTarget, 0, hUnit->nTargetListNo);
	UnitSetTarget(hUnit, 0);
	for (hList = StatsFindListByMask(hTarget, 8); hList; hList = StatsFindListByMask(hTarget, 8))
	{
		StatsUnitUnlinkList(hTarget, hList);
		StatsListFree(hList);
	}
	nTargetLevel = StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
	nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	if (nTargetLevel && nUnitLevel < nTargetLevel && !StatsFindListByState(hTarget, STATE_CONVERSION_SAVE))
	{
		DWORD dwId = UnitGetId(hTarget);
		DWORD eType = hTarget->eType;

		hList = StatsAllocList(ptGame->pMemPool, 0, 0, eType, dwId);
		if (hList)
		{
			StatsSetListState(hList, STATE_CONVERSION_SAVE);
			StatsUnitLinkList(hTarget, hList, TRUE);
			nLife = StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0) >> 8;
			nMaxLife = StatsUnitCalcMaxHp(hTarget) >> 8;
			StatsListSetValueB(hList, STATS_CONVERSION_LEVEL, nTargetLevel, 0);
			StatsListSetValueB(hList, STATS_CONVERSION_MAXHP, nMaxLife, 0);
			nNewLife = UnitCalcPercent(nLife, nUnitLevel, nTargetLevel) << 8;
			nNewMax = UnitCalcPercent(nMaxLife, nUnitLevel, nTargetLevel) << 8;
			if (nNewMax < 1)
				nNewMax = 1;
			nNewLife = D2Clamp(nNewLife, 1, nNewMax);
			StatsUnitSetValue(hTarget, STATS_LEVEL, nUnitLevel, 0);
			StatsUnitSetValue(hTarget, STATS_HITPOINTS, nNewLife, 0);
			StatsUnitSetValue(hTarget, STATS_MAXHP, nNewMax, 0);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsFistOfTheHeavens(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	UNIT *hMissile;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile <= 0)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hTarget);
	tCreate.nY = UnitReadY(hTarget);
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile == NULL)
		return FALSE;
	MissileSetScratchFirst(hMissile, UnitGetType(hTarget));
	MissileSetScratchSecond(hMissile, UnitGetId(hTarget));
	if (ptSkill->srvoverlay >= 0 && ptSkill->srvoverlay < sgptDataTables->nNumOverlays)
		UnitAddAnimOverlay(hTarget, ptSkill->srvoverlay, 0);
	return TRUE;
}

static void __fastcall SkillsPalFreezeEnd(UNIT *hUnit, DWORD dwState, void *ptList)
{
	if (SUnitIsDead(hUnit) && StatsUnitTestStateKept(hUnit, dwState))
		return;
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	if (!SUnitIsDead(hUnit))
		StatsUnitSetActiveStateBit(hUnit, STATE_SHATTER, 0);
#line 1557
	UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
}

static BOOL __fastcall SkillsPalFreezeAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	PALAURA *ptAura;
	MONSTATS *ptStats;
	GAME *ptGame;
	UNIT *hOwner;

	ptGame = ptArea->ptGame;
	ptAura = (PALAURA *)ptArea->pArg;
	hOwner = ptArea->hUnit;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		ptStats = MonStatsGetRec(UnitGetClass(hUnit));
		if (ptStats == NULL)
			return FALSE;
		if (ptStats->ColdEffect[ptGame->bDifficultyLevel] >= 0)
			return FALSE;
	}
	if (ptAura->nEndState)
		SkillsPalAuraPass(ptGame, hOwner, hUnit, ptAura);
	if (ptAura->pAttached)
	{
		DAMAGE tDamage;

		tDamage = *(DAMAGE *)ptAura->pAttached;
		SUnitDmgApply(ptGame, hOwner, hUnit, TRUE, &tDamage);
		SUnitDmgReact(ptGame, hOwner, hUnit, &tDamage);
	}
	if (SeedRoll(&hUnit->tSeed, 100) < 20)
		StatsUnitSetActiveStateBit(hUnit, STATE_SHATTER, 1);
	else
		StatsUnitSetActiveStateBit(hUnit, STATE_SHATTER, 0);
	return TRUE;
}

BOOL __fastcall SkillsHolyFreeze(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	PALAURA tOwn;
	PALAURA tAura;
	SKILLSTXT *ptSkill;
	int nCost;
	int nMana;
	int nLength;
	int nRange;
	int nValue;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	nCost = SkillsCalcManaCost(nSkill, nLevel);
	nMana = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	nLength = SkillsGetPeriodFrame(ptGame, hUnit, ptSkill, nSkill, nLevel);
	nLength += 1 - ptGame->nFrame;
	memset(&tOwn, 0, sizeof(tOwn));
	tOwn.nSkill = nSkill;
	tOwn.nLevel = nLevel;
	tOwn.nLength = nLength;
	tOwn.nState = ptSkill->aurastate;
	tOwn.pAttached = SkillsPalFreezeEnd;
	for (i = 0; i < NUM_PASSIVE_STATS; i++)
	{
		tOwn.anStat[i] = ptSkill->passivestat[i];
		if (UnitGetType(hUnit) != UNIT_PLAYER || nMana >= nCost)
			tOwn.anValue[i] = SkillsCalcSkillsFormula(hUnit, ptSkill->passivecalc[i], nSkill, nLevel);
	}
	SkillsCallForUnit(ptGame, hUnit, SkillsPalAuraAffect, &tOwn);
	if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
		return TRUE;
	memset(&tAura, 0, sizeof(tAura));
	tAura.nSkill = nSkill;
	tAura.nLevel = nLevel;
	tAura.nLength = nLength;
	tAura.nState = ptSkill->auratargetstate;
	if (ptSkill->auratargetstate >= 0 && ptSkill->auratargetstate < sgptDataTables->nNumStates)
	{
		for (i = 0; i < NUM_AURA_STATS; i++)
		{
			tAura.anStat[i] = ptSkill->aurastat[i];
			if (nMana >= nCost)
			{
				nValue = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], nSkill, nLevel);
				tAura.anValue[i] = nValue;
				if (nValue)
					tAura.nEndState = 1;
			}
		}
	}
	if (SkillsPalAuraDamage(hUnit, ptSkill, nSkill, nLevel, &tDamage))
		tAura.pAttached = &tDamage;
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
#line 1721
	SkillsForArea(ptGame, hUnit, 0, 0, nRange, ptSkill->aurafilter, SkillsPalFreezeAffect, &tAura, FALSE, D2_THIS_FILE, __LINE__);
	SkillsPalPay(hUnit, nCost, tAura.nDone);
	return TRUE;
}

BOOL __fastcall SkillsPalRedeem(GAME *ptGame, UNIT *hUnit, UNIT *hCorpse, int nSkill, int nLevel, BOOL fAlways)
{
	SKILLSTXT *ptSkill;
	int nChance;
	int nAdd;
	int nMax;
	int nNow;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (hCorpse == NULL || !SkillsUnitTestGuardC(hCorpse))
		return FALSE;
	if (!fAlways)
	{
		nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		if (SeedRoll(&hUnit->tSeed, 100) >= nChance)
			return FALSE;
	}
	nAdd = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel) << 8;
	nMax = StatsUnitCalcMaxHp(hUnit);
	nNow = nAdd + StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	if (nMax < nNow)
		nNow = nMax;
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nNow, 0);
	nAdd = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel) << 8;
	nMax = StatsUnitCalcMaxMana(hUnit);
	nNow = nAdd + StatsUnitGetValue(hUnit, STATS_MANA, 0);
	if (nMax < nNow)
		nNow = nMax;
	StatsUnitSetValue(hUnit, STATS_MANA, nNow, 0);
	StatsUnitSetActiveStateBit(hCorpse, STATE_REDEEMED, 1);
	hCorpse->dwFlags0 &= ~6;
	return TRUE;
}

static BOOL __fastcall SkillsPalRedeemAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	PALREDEEM *ptRedeem;
	UNIT *hOwner;
	GAME *ptGame;
	BOOL fDone;

	ptRedeem = (PALREDEEM *)ptArea->pArg;
	ptGame = ptArea->ptGame;
	hOwner = ptArea->hUnit;
	fDone = SkillsPalRedeem(ptGame, hOwner, hUnit, ptRedeem->nSkill, ptRedeem->nLevel, FALSE);
	if (fDone)
		ptRedeem->nDone++;
	return fDone;
}

BOOL __fastcall SkillsRedemption(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	PALAURA tOwn;
	PALREDEEM tRedeem;
	SKILLSTXT *ptSkill;
	int nCost;
	int nMana;
	int nLength;
	int nRange;
	int nStat;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	nCost = SkillsCalcManaCost(nSkill, nLevel);
	nMana = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	nLength = SkillsGetPeriodFrame(ptGame, hUnit, ptSkill, nSkill, nLevel) - ptGame->nFrame + 1;
	memset(&tOwn, 0, sizeof(tOwn));
	tOwn.nSkill = nSkill;
	tOwn.nLevel = nLevel;
	tOwn.nLength = nLength;
	tOwn.nState = ptSkill->aurastate;
	for (i = 0; i < NUM_PASSIVE_STATS; i++)
	{
		nStat = ptSkill->passivestat[i];
		tOwn.anStat[i] = nStat;
		if (nStat >= 0 && (UnitGetType(hUnit) != UNIT_PLAYER || nMana >= nCost))
			tOwn.anValue[i] = SkillsCalcSkillsFormula(hUnit, ptSkill->passivecalc[i], nSkill, nLevel);
	}
	SkillsCallForUnit(ptGame, hUnit, SkillsPalAuraAffect, &tOwn);
	if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
		return TRUE;
	tRedeem.nSkill = nSkill;
	tRedeem.nLevel = nLevel;
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
#line 1874
	SkillsForArea(ptGame, hUnit, 0, 0, nRange, ptSkill->aurafilter, SkillsPalRedeemAffect, &tRedeem, TRUE, D2_THIS_FILE, __LINE__);
	SkillsPalPay(hUnit, nCost, tRedeem.nDone);
	return TRUE;
}

static int SkillsThornsPercent(UNIT *hTarget, UNIT *hAttacker)
{
	int nPercent;

	nPercent = StatsUnitGetValue(hTarget, STATS_THORNS_PERCENT, 0);
	if (nPercent <= 0)
		return 0;
	if (UnitGetType(hAttacker) == UNIT_PLAYER || MonsterGetHirelingKind(hAttacker))
		return (nPercent + 4) / 8;
	return nPercent;
}

void __fastcall SkillsThornsHit(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	DAMAGE tDamage;
	int nPercent;

	nPercent = SkillsThornsPercent(hTarget, hAttacker);
	if (nPercent <= 0)
		return;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = UnitCalcPercent(ptDamage->nPhysicalDamage, nPercent, 100);
	tDamage.dwHitClass = 141;
	tDamage.wFlags = 16417;
	SUnitDmgApply(ptGame, hTarget, hAttacker, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hTarget, hAttacker, &tDamage);
}
