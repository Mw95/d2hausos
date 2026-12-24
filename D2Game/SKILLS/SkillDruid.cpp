/* The statement logic of all functions that 1.10 changed follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkillDruid.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "../MISSILES/Missiles.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkillAss.h"
#include "SkillDruid.h"
#include "SkillNec.h"
#include "Skills.h"
#include "SkillSor.h"
#include "../UNIT/SUnitMsg.h"

#define SKILLMODE_FORM			10
#define COLLIDE_SIGHT			2053
#define ARMAGEDDON_TRIES		5

static __inline BOOL SkillsDruidTestPetType(int nPetType)
{
	return nPetType >= 0 && nPetType < sgptDataTables->nNumPetTypes;
}

static __inline void SkillsDruidSetConversion(UNIT *hUnit, SKILLSTXT *ptSkill, int nSkill, int nLevel, DAMAGE *ptDamage)
{
	if (ptSkill->EType > 0)
	{
		ptDamage->nConvPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel);
		if (ptDamage->nConvPercent > 0)
			ptDamage->bConvType = ptSkill->EType;
	}
}

BOOL __fastcall SkillsDruidRaven(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hPet;
	int nClass;
	int nMode;
	int nPetLevel;
	BYTE bPetType;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0 || !SkillsDruidTestPetType(ptSkill->pettype))
		return FALSE;
	bPetType = ptSkill->pettype;
	if (bPetType >= sgptDataTables->nNumPetTypes)
		bPetType = 0;
	SkillsSetDone(hUnit);
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwClassId = nClass;
	tSummon.dwFlags = 0;
	tSummon.dwAiKind = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwMode = nMode;
	tSummon.dwPetType = bPetType;
	tSummon.nMaxPets = SkillsCalcSkillsFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return FALSE;
	hPet->dwFlags0 &= ~4;
	StatsUnitSetValue(hPet, STATS_HPREGEN, 0, 0);
	nPetLevel = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	if (nPetLevel < 1)
		nPetLevel = 1;
	SkillsNecSetPetLevel(ptGame, hUnit, hPet, nPetLevel, nLevel);
	SkillsNecSetUpPet(ptGame, hUnit, hPet, nSkill, nLevel, 0);
	return TRUE;
}

BOOL __fastcall SkillsDruidVine(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hPet;
	int nClass;
	int nMode;
	int nPetLevel;
	BYTE bPetType;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0 || !SkillsDruidTestPetType(ptSkill->pettype))
		return FALSE;
	bPetType = ptSkill->pettype;
	if (bPetType >= sgptDataTables->nNumPetTypes)
		bPetType = 0;
	SkillsSetDone(hUnit);
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = nClass;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = MONMODE_SKILL1;
	tSummon.dwPetType = bPetType;
	tSummon.nMaxPets = SkillsCalcSkillsFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return FALSE;
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	StatsUnitSetActiveStateBit(hPet, STATE_VINE_BEAST, 1);
	nPetLevel = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	if (nPetLevel < 1)
		nPetLevel = 1;
	StatsUnitSetValue(hPet, STATS_LEVEL, nPetLevel, 0);
	SkillsNecSetUpPet(ptGame, hUnit, hPet, nSkill, nLevel, 0);
	return TRUE;
}

int SkillsDruidGetFormMode(UNIT *hUnit, int nDefault)
{
	int nMode;
	DWORD eType;
	int nClass;

	nMode = nDefault;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		return nDefault;
	eType = UnitGetType(hUnit);
	nClass = UnitGetClass(hUnit);
#line 156
	SkillsClearFlagIfMatched(hUnit, &eType, &nClass, &nMode, D2_THIS_FILE, __LINE__);
	return nMode;
}

void __fastcall SkillsDruidFormEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	void *hSkill;

	SkillsEndStateGroup(hUnit, dwState, TRUE);
	if (ptList == NULL)
		return;
	hSkill = SkillsFindByKeyAnyItem(hUnit, StatsListGetValueA(ptList, STATS_MODIFIERLIST_SKILL, 0));
	if (hSkill == NULL)
		return;
	SkillsSetNodeMode(hSkill, SkillsDruidGetFormMode(hUnit, SKILLMODE_FORM));
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005c6cb0) */
void __fastcall SkillsDruidEndState(UNIT *hUnit, DWORD dwState)
{
	SkillsEndStateGroup(hUnit, dwState, TRUE);
}

void __fastcall SkillsSetAuraStats(UNIT *hUnit, void *ptList, SKILLSTXT *ptSkill, int nSkill, int nLevel)
{
	ITEMSTATCOSTTXT *ptStat;
	int nStat;
	int nValue;
	int i;

	if (hUnit == NULL || ptList == NULL)
		return;
	if (ptSkill == NULL)
		ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	for (i = 0; i < 6; i++)
	{
		nStat = ptSkill->aurastat[i];
		ptStat = nStat >= 0 && nStat < sgptDataTables->nNumStats ? sgptDataTables->ptItemStatCostTxt + nStat : NULL;
		if (ptStat == NULL)
			continue;
		nValue = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], nSkill, nLevel);
		if (!nValue)
			continue;
		StatsListSetValueA(ptList, nStat, nValue, 0);
		if (nStat == 68)
			StatsListSetValueB(ptList, STATS_OTHER_ANIMRATE, nValue, 0);
	}
#line 248
	UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
}

void __fastcall SkillsSetPassiveStats(UNIT *hUnit, void *ptList, SKILLSTXT *ptSkill, int nSkill, int nLevel)
{
	ITEMSTATCOSTTXT *ptStat;
	int nStat;
	int nValue;
	int i;

	if (hUnit == NULL || ptList == NULL)
		return;
	if (ptSkill == NULL)
		ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	for (i = 0; i < 5; i++)
	{
		nStat = ptSkill->passivestat[i];
		ptStat = nStat >= 0 && nStat < sgptDataTables->nNumStats ? sgptDataTables->ptItemStatCostTxt + nStat : NULL;
		if (ptStat == NULL)
			continue;
		nValue = SkillsCalcSkillsFormula(hUnit, ptSkill->passivecalc[i], nSkill, nLevel);
		if (!nValue)
			continue;
		StatsListSetValueA(ptList, nStat, nValue, 0);
		if (nStat == 68)
			StatsListSetValueB(ptList, STATS_OTHER_ANIMRATE, nValue, 0);
	}
#line 300
	UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
}

BOOL __fastcall SkillsDruidForm(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hList;
	void *hSkill;
	int nLength;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	SkillsSetDone(hUnit);
	if (SkillsEndStateGroup(hUnit, ptSkill->aurastate, TRUE))
	{
		SkillsStartSkillDelay(ptGame, hUnit, nSkill, nLevel);
		return FALSE;
	}
	nLength = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	if (StatsFindListByState(hUnit, ptSkill->aurastate))
		return FALSE;
	hList = StatsAllocList(ptGame->pMemPool, 2, ptGame->nFrame + nLength, UnitGetType(hUnit), UnitGetId(hUnit));
	if (hList == NULL)
		return FALSE;
	StatsSetListState(hList, ptSkill->aurastate);
	StatsSetListRemoveCallback(hList, SkillsDruidFormEnd);
	StatsUnitLinkList(hUnit, hList, TRUE);
	StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 1);
	EventAdd(ptGame, hUnit, EVENT_STATEEND, ptGame->nFrame + nLength, 0, 0);
	SkillsSetAuraStats(hUnit, hList, ptSkill, nSkill, nLevel);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, nSkill, 0);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill)
		SkillsSetNodeMode(hSkill, SKILLMODE_FORM);
	return TRUE;
}

BOOL __fastcall SkillsDruidMissileFan(GAME *ptGame, UNIT *hUnit, int nCount, int nMissile, int nSkill, int nLevel, BOOL fFirstAtAim)
{
	MISSILECREATE tCreate;
	int i;

	if (fFirstAtAim)
	{
		SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
		nCount--;
		if (nCount <= 0)
			return TRUE;
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit);
	tCreate.nY = UnitReadY(hUnit);
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.pfnModify = SkillsChargedBoltModify;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreate.nDX, &tCreate.nDY))
		return TRUE;
	for (i = 0; i < nCount; i++)
	{
		tCreate.dwModifyArg = i;
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

BOOL __fastcall SkillsFirestorm(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;
	int nCount;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	nCount = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nCount <= 0)
		return FALSE;
	return SkillsDruidMissileFan(ptGame, hUnit, nCount, nMissile, nSkill, nLevel, TRUE);
}

BOOL __fastcall SkillsTwister(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;
	int nCount;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	nCount = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nCount <= 0)
		return FALSE;
	return SkillsDruidMissileFan(ptGame, hUnit, nCount, nMissile, nSkill, nLevel, FALSE);
}

BOOL __fastcall SkillsDruidSummon(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hPet;
	int nClass;
	int nMode;
	int nX;
	int nY;
	int nPetLevel;
	BYTE bPetType;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0 || !SkillsDruidTestPetType(ptSkill->pettype))
		return FALSE;
	bPetType = ptSkill->pettype;
	if (bPetType >= sgptDataTables->nNumPetTypes)
		bPetType = 0;
	SkillsSetDone(hUnit);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.hOwner = hUnit;
	tSummon.dwFlags = 0;
	tSummon.dwClassId = nClass;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = nMode;
	tSummon.dwPetType = bPetType;
	tSummon.nMaxPets = SkillsCalcSkillsFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return FALSE;
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	nPetLevel = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	if (nPetLevel < 1)
		nPetLevel = 1;
	SkillsNecSetPetLevel(ptGame, hUnit, hPet, nPetLevel, nLevel);
	SkillsNecSetUpPet(ptGame, hUnit, hPet, nSkill, nLevel, 0);
	return TRUE;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005c7520) */
BOOL __fastcall SkillsDruidSummonHere(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hPet;
	int nClass;
	int nMode;
	int nPetLevel;
	BYTE bPetType;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0 || !SkillsDruidTestPetType(ptSkill->pettype))
		return FALSE;
	bPetType = ptSkill->pettype;
	if (bPetType >= sgptDataTables->nNumPetTypes)
		bPetType = 0;
	SkillsSetDone(hUnit);
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwClassId = nClass;
	tSummon.dwFlags = 0;
	tSummon.dwAiKind = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwMode = nMode;
	tSummon.dwPetType = bPetType;
	tSummon.nMaxPets = SkillsCalcSkillsFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return FALSE;
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	nPetLevel = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	if (nPetLevel < 1)
		nPetLevel = 1;
	SkillsNecSetPetLevel(ptGame, hUnit, hPet, nPetLevel, nLevel);
	SkillsNecSetUpPet(ptGame, hUnit, hPet, nSkill, nLevel, 0);
	return TRUE;
}

BOOL __fastcall SkillsDruidRageStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hSkill;
	BYTE bScale;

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
		SkillsDruidSetConversion(hUnit, ptSkill, nSkill, nLevel, &tDamage);
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	}
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	if (tDamage.wFlags & 1)
		SkillsSetNodeScratchC(hSkill, 1);
	else
		SkillsSetNodeScratchC(hSkill, 0);
	return TRUE;
}

BOOL __fastcall SkillsDruidRage(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hSkill;
	void *hList;
	int nEnd;
	int nDuration;
	int nMost;
	int nCharges;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
#line 687
	if (SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) != nSkill)
		return FALSE;
	SkillsSetDone(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	if (!SkillsGetNodeScratchC(hSkill))
		return TRUE;
	nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	nEnd = ptGame->nFrame + nDuration;
	hList = StatsFindListByState(hUnit, ptSkill->aurastate);
	if (hList == NULL)
	{
		hList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList == NULL)
			return TRUE;
		StatsSetListState(hList, ptSkill->aurastate);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList, TRUE);
		StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 1);
	}
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
	StatsUnitSetActiveStateValue(hUnit, ptSkill->aurastate, 1);
	nMost = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	nCharges = D2Min(nMost, StatsListGetValueA(hList, STATS_SKILL_FRENZY, 0) + 1);
	StatsListSetValueB(hList, STATS_SKILL_FRENZY, nCharges, 0);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, nSkill, 0);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
	SkillsSetAuraStats(hUnit, hList, ptSkill, nSkill, nCharges);
	return TRUE;
}

BOOL __fastcall SkillsDruidRabiesStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hSkill;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
#line 753
	if (hSkill == NULL || SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) != nSkill)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (ptSkill->aurastate >= 0 && ptSkill->aurastate < sgptDataTables->nNumStates && !StatsGetState(hUnit, ptSkill->aurastate))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, 0);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
	if (!(tDamage.wFlags & 1))
		return FALSE;
	tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	SkillsDruidSetConversion(hUnit, ptSkill, nSkill, nLevel, &tDamage);
	SkillsSetNodeScratchC(hSkill, 1);
	return TRUE;
}

static __inline BOOL SkillsDruidSetRabies(GAME *ptGame, UNIT *hOwner, UNIT *hTarget, int nLength, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int nEnd;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate > sgptDataTables->nNumStates)
		return FALSE;
	nEnd = ptGame->nFrame + nLength;
	if (StatsFindListByState(hTarget, ptSkill->auratargetstate))
		return FALSE;
	hList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hTarget), UnitGetId(hTarget));
	if (hList == NULL)
		return FALSE;
	StatsSetListState(hList, ptSkill->auratargetstate);
	StatsSetListRemoveCallback(hList, SkillsStateRemove);
	StatsUnitLinkList(hTarget, hList, TRUE);
	StatsUnitSetActiveStateBit(hTarget, ptSkill->auratargetstate, 1);
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
	SkillsSetAuraStats(hOwner, hList, ptSkill, nSkill, nLevel);
	return TRUE;
}

static void __fastcall SkillsDruidRabiesMissile(GAME *ptGame, UNIT *hOwner, UNIT *hTarget, int nLength, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hMissile;
	int nMissile;

	if (!SkillsGetRec(nSkill))
		return;
	nMissile = SkillsAssGetMissile(hOwner, nSkill);
	if (nMissile <= 0)
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_RANGE;
	tCreate.eMissile = nMissile;
	tCreate.hSource = hTarget;
	tCreate.hSpawnLocation = hTarget;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.nRange = nLength;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile == NULL)
		return;
	MissileSetScratchFirst(hMissile, UnitGetType(hOwner));
	MissileSetScratchSecond(hMissile, UnitGetId(hOwner));
}

BOOL __fastcall SkillsDruidInfect(GAME *ptGame, UNIT *hOwner, UNIT *hTarget, int nLength, int nSkill, int nLevel)
{
	if (nLevel <= 0)
		return FALSE;
	if (SkillsDruidSetRabies(ptGame, hOwner, hTarget, nLength, nSkill, nLevel))
		SkillsDruidRabiesMissile(ptGame, hOwner, hTarget, nLength, nSkill, nLevel);
	return TRUE;
}

static __inline void SkillsDruidBite(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, SKILLSTXT *ptSkill, int nLength, int nSkill, int nLevel)
{
	DAMAGE tDamage;

	if (nLength < 10)
		nLength = 10;
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsRollHit(ptGame, hUnit, hTarget, ptSkill, nSkill, nLevel, &tDamage, 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwFlags0 |= ptSkill->HitFlags;
		if (ptSkill->HitClass)
			tDamage.dwHitClass = ptSkill->HitClass;
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	}
	SkillsSetElemLength(hUnit, &tDamage, nLength, nSkill);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
}

BOOL __fastcall SkillsDruidRabies(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hSkill;
	int nLength;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
#line 967
	if (SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) != nSkill || !SkillsGetNodeScratchC(hSkill))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, 0);
	SkillsWerewolfAttackStart(ptGame, hUnit, nLevel);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	nLength = SkillsCalcELenByLevel(hUnit, nSkill, nLevel, 1);
	SkillsDruidInfect(ptGame, hUnit, hTarget, nLength, nSkill, nLevel);
	SkillsDruidBite(ptGame, hUnit, hTarget, ptSkill, nLength, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsDruidClawsStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsRollHit(ptGame, hUnit, hTarget, ptSkill, nSkill, nLevel, &tDamage, 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwFlags0 |= 2;
		tDamage.dwFlags0 |= ptSkill->HitFlags;
		if (ptSkill->HitClass)
			tDamage.dwHitClass = ptSkill->HitClass;
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		SUnitDmgRoll(ptGame, hUnit, hTarget, &tDamage, FALSE, ptSkill->SrcDam);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	}
	return TRUE;
}

BOOL __fastcall SkillsDruidHunger(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nPercent;
	int nLife;
	int nMana;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SkillsSetDone(hUnit);
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsRollHit(ptGame, hUnit, hTarget, ptSkill, nSkill, nLevel, &tDamage, 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwFlags0 |= 2;
		tDamage.dwFlags0 |= ptSkill->HitFlags;
		tDamage.wFlags |= ptSkill->ResultFlags;
		if (ptSkill->HitClass)
			tDamage.dwHitClass = ptSkill->HitClass;
		SUnitDmgRoll(ptGame, hUnit, hTarget, &tDamage, FALSE, ptSkill->SrcDam);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		tDamage.nPhysicalDamage += UnitCalcPercent(tDamage.nPhysicalDamage, nPercent, 100);
		nLife = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
		nMana = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel);
		tDamage.nLifeDrain += nLife;
		tDamage.nManaDrain += nMana;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsVolcano(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hMissile;
	int nMissile;
	int nX;
	int nY;
	BYTE bSeed;

	if (!SkillsGetRec(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile <= 0)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	if (!SkillsTargetSpotIsFree(ptGame, hUnit, nMissile))
		return FALSE;
	SkillsSetDone(hUnit);
	bSeed = (BYTE)SeedRoll(&hUnit->tSeed, 256);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile == NULL)
		return FALSE;
	MissileSetScratchFirst(hMissile, bSeed);
	SUnitMsgSkillEvent(hUnit, NULL, nSkill, nLevel, nX, nY, bSeed);
	return TRUE;
}

BOOL __fastcall SkillsDruidStormStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	void *hList;
	int nSeed;
	int nLength;
	int nEnd;
	int nNext;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
#line 1163
	if (SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) != nSkill)
		return FALSE;
	SkillsSetDone(hUnit);
	nSeed = SeedRoll(&hUnit->tSeed, 65536);
	nLength = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	if (nLength < 1)
		nLength = 1;
	nEnd = ptGame->nFrame + nLength;
	hList = StatsFindListByState(hUnit, ptSkill->aurastate);
	if (hList == NULL)
	{
		hList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList == NULL)
			return FALSE;
		StatsSetListState(hList, ptSkill->aurastate);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList, TRUE);
		StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 1);
	}
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
	SkillsSetAuraStats(hUnit, hList, ptSkill, nSkill, nLevel);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, nSkill, 0);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
	nNext = SkillsReadParamFour(nSkill) + ptGame->nFrame;
	EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
	EventAdd(ptGame, hUnit, EVENT_ACTIVESTATE, nNext, nSkill, nLevel);
	SkillsSetNodeScratchC(hSkill, nSeed);
	return TRUE;
}

static __inline BOOL SkillsDruidEndInTown(GAME *ptGame, UNIT *hUnit, SKILLSTXT *ptSkill, int nSkill)
{
	GAMEROOM *hRoom;
	void *hList;

	if (!(ptSkill->abFlags[1] & gdwBitMasks[0]))
	{
		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom && DungeonRoomIsTown(hRoom))
		{
			hList = StatsFindListByState(hUnit, ptSkill->aurastate);
			if (hList)
			{
				StatsUnitUnlinkList(hUnit, hList);
				StatsListFree(hList);
			}
			StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 0);
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall SkillsDruidHurricaneBeat(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	GAMEROOM *hRoom;
	int nRange;
	int nNext;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || nLevel <= 0 || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates || !StatsGetState(hUnit, ptSkill->aurastate) || SkillsDruidEndInTown(ptGame, hUnit, ptSkill, nSkill))
	{
		EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
		return FALSE;
	}
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	if (nRange <= 0)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
		return FALSE;
	}
	nNext = SkillsReadParamFour(nSkill) + ptGame->nFrame;
	EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
	EventAdd(ptGame, hUnit, EVENT_ACTIVESTATE, nNext, nSkill, nLevel);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL || DungeonRoomIsTown(hRoom))
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsPhysDamage(hUnit, &tDamage, nSkill, nLevel);
	SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	tDamage.wFlags |= ptSkill->ResultFlags;
	tDamage.dwFlags0 |= ptSkill->HitFlags;
	SkillsAreaDamage(ptGame, hUnit, 0, 0, nRange, &tDamage, ptSkill->aurafilter);
	return TRUE;
}

BOOL __fastcall SkillsDruidArmageddonBeat(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	GAMEROOM *hRoom;
	void *hSkill;
	void *hList;
	D2SEED *ptSeed;
	int nMissile;
	int nRange;
	int nNext;
	int nX;
	int nY;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || nLevel <= 0 || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates || !StatsGetState(hUnit, ptSkill->aurastate))
	{
		EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
		return FALSE;
	}
	if (!(ptSkill->abFlags[1] & gdwBitMasks[0]))
	{
		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom && DungeonRoomIsTown(hRoom))
		{
			hList = StatsFindListByState(hUnit, ptSkill->aurastate);
			if (hList)
			{
				StatsUnitUnlinkList(hUnit, hList);
				StatsListFree(hList);
			}
			StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 0);
			EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
			return FALSE;
		}
	}
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile <= 0)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
		return FALSE;
	}
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	ptSeed = &hUnit->tSeed;
	if (hSkill == NULL || ptSeed == NULL)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
		return FALSE;
	}
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	if (nRange <= 0)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
		return FALSE;
	}
	nNext = SkillsReadParamFour(nSkill) + ptGame->nFrame;
	EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
	EventAdd(ptGame, hUnit, EVENT_ACTIVESTATE, nNext, nSkill, nLevel);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL || DungeonRoomIsTown(hRoom))
		return FALSE;
	SeedSet(ptSeed, SkillsGetNodeScratchC(hSkill));
	SkillsSetNodeScratchC(hSkill, SeedRoll(ptSeed, 1000000));
	UnitReadX(hUnit);
	UnitReadY(hUnit);
	for (i = 0; i < ARMAGEDDON_TRIES; i++)
	{
		nX = UnitReadX(hUnit) + SeedRoll(ptSeed, 2 * nRange + 1) - nRange;
		nY = UnitReadY(hUnit) + SeedRoll(ptSeed, 2 * nRange + 1) - nRange;
		if (SkillsAddFieldB(nX, nY, hUnit, COLLIDE_SIGHT))
		{
			hRoom = RoomFindAt(hRoom, nX, nY);
			if (hRoom && !CollisnTestPoint(hRoom, nX, nY, 1))
				break;
		}
	}
	if (i >= ARMAGEDDON_TRIES)
		return FALSE;
	SkillsCreateMissileAt(ptGame, hUnit, nSkill, nLevel, nMissile, nX, nY);
	SUnitMsgSkillEvent(hUnit, NULL, nSkill, nLevel, nX, nY, 0);
	return TRUE;
}

static __inline int SkillsDruidTakeOff(int *pnDamage, int nLeft)
{
	if (nLeft <= *pnDamage)
	{
		*pnDamage -= nLeft;
		return 0;
	}
	nLeft -= *pnDamage;
	*pnDamage = 0;
	return nLeft;
}

BOOL __fastcall SkillsDruidCycloneAbsorb(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int nStat;
	int nWhole;
	int nLeft;
	int nPercent;
	int nShown;

	if (hUnit == NULL || ptDamage == NULL)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	hList = StatsFindListByState(hUnit, ptSkill->aurastate);
	if (hList == NULL)
		return FALSE;
	nStat = ptSkill->aurastat[1];
	if (nStat < 0 || nStat >= sgptDataTables->nNumStats)
		return FALSE;
	nWhole = StatsListGetValueA(hList, nStat, 0);
	if (nWhole <= 0)
		return FALSE;
	nStat = ptSkill->aurastat[0];
	if (nStat < 0 || nStat >= sgptDataTables->nNumStats)
		return FALSE;
	nLeft = StatsListGetValueA(hList, nStat, 0);
	if (nLeft)
	{
		if (ptDamage->nFireDamage > 0)
			nLeft = SkillsDruidTakeOff(&ptDamage->nFireDamage, nLeft);
		if (ptDamage->nColdDamage > 0)
			nLeft = SkillsDruidTakeOff(&ptDamage->nColdDamage, nLeft);
		if (ptDamage->nLightningDamage > 0)
			nLeft = SkillsDruidTakeOff(&ptDamage->nLightningDamage, nLeft);
		StatsListSetValueB(hList, nStat, nLeft, 0);
	}
	if (nLeft > 0)
	{
		nShown = StatsListGetValueA(hList, STATS_UNSENTPARAM1, 0);
		nPercent = UnitCalcPercent(nLeft, 100, nWhole);
		if (D2Abs(nPercent - nShown >= 5))
		{
			StatsUnitSetActiveStateValue(hUnit, ptSkill->aurastate, 1);
			StatsListSetValueB(hList, STATS_UNSENTPARAM1, nPercent, 0);
		}
	}
	else
	{
		StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 0);
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	return TRUE;
}

BOOL __fastcall SkillsWerewolfAttackStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hList;
	int nState;
	int nSkill;
	int nToHit;
	int i;
	BYTE bScale;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	nToHit = 0;
	bScale = 128;
	for (i = 0; i < sgptDataTables->tStatesDisguise.nCount; i++)
	{
		nState = sgptDataTables->tStatesDisguise.pwStates[i];
		if (StatsGetState(hUnit, nState) && StatesGetRec(nState))
		{
			hList = StatsFindListByState(hUnit, nState);
			if (hList)
			{
				nSkill = StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0);
				if (nSkill >= 0 && nSkill < sgptDataTables->nNumSkills)
				{
					nToHit += SkillsCalcToHitByLevel(hUnit, nSkill, nLevel);
					ptSkill = SkillsGetRec(nSkill);
					if (ptSkill && ptSkill->SrcDam)
						bScale = ptSkill->SrcDam;
				}
			}
		}
	}
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit, 0);
	tDamage.dwHitClass = 1;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	return TRUE;
}
