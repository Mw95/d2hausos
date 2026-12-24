/* The statement logic of all functions but SkillsFollowOwnerStep and SkillsEMonstFindCorpse follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkillEMonst.cpp"

#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../UnitRead.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../AI/AiTatics.h"
#include "../GAME/Event.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../MONSTER/MonsterUnique.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkillAss.h"
#include "SkillDruid.h"
#include "SkillEMonst.h"
#include "SkillMonst.h"
#include "SkillNec.h"
#include "SkillSor.h"
#include "Skills.h"
#include "../UNIT/SUnitMsg.h"

#define NUM_MONSTER_MODES		16
#define NUM_UNIQUEMODS			43

static const int ganBoltX[4] = { 0, 0, 1, -1 };
static const int ganBoltY[4] = { 1, -1, 0, 0 };

static __inline int MonStatsCheckClass(int nClass)
{
	return nClass >= 0 && nClass < sgptDataTables->nMonsterStats ? nClass : -1;
}

static __inline int SkillsEMonstGetBase(UNIT *hUnit)
{
	int nClass;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return -1;
	nClass = MonStatsGetBaseClass(UnitGetClass(hUnit));
	return MonStatsCheckClass(nClass);
}

BOOL __fastcall SkillsEMonstCatapult(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	UNIT *hMissile;
	int nMissile;
	int nX;
	int nY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	SkillsSetDone(hUnit);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 2;
	tCreate.eMissile = nMissile;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.nDX = nX - UnitReadX(hUnit);
	tCreate.nDY = nY - UnitReadY(hUnit);
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		MissileSetScratchFirst(hMissile, -tCreate.nDY);
		MissileSetScratchSecond(hMissile, tCreate.nDX);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsEMonstInfernoStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	int nFrames;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nFrames = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nFrames < 1)
		nFrames = 1;
	SkillsSetNodeScratchC(hSkill, ptGame->nFrame + nFrames);
	if (!StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 1);
	return TRUE;
}

BOOL __fastcall SkillsEMonstInferno(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	MISSILESTXT *ptMissile;
	void *hSkill;
	void *hPath;
	UNIT *hTarget;
	UNIT *hMissile;
	int nMissile;
	int nFrames;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile <= 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	ptMissile = sgptDataTables->ptMissilesTxt + nMissile;
	if (ptMissile == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		hPath = hUnit->ptPath;
		if (hPath)
		{
			PathSetTargetCoord(hPath, UnitReadX(hTarget), UnitReadY(hTarget));
			UnitSetTarget(hUnit, hTarget);
		}
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 37;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit);
	tCreate.nY = UnitReadY(hUnit);
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.nVelocity = ptMissile->VelLev * nLevel / 8 + ptMissile->Vel;
	tCreate.nDX = PathGetTargetX(hUnit->ptPath);
	tCreate.nDY = PathGetTargetY(hUnit->ptPath);
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		nFrames = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel) + ptMissile->Param[1];
		PathSetDistMax(hMissile->ptPath, nFrames);
		MissileSetRange(hMissile, nFrames);
		MissileSetRangeLeft(hMissile, nFrames);
	}
	SkillsMonstInfernoAnim(ptSkill, hUnit);
	if (ptGame->nFrame < SkillsGetNodeScratchC(hSkill) && StatsGetState(hUnit, STATE_INFERNO))
	{
		EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
		EventAdd(ptGame, hUnit, EVENT_MODEFRAME, ptGame->nFrame + 3, 0, 0);
	}
	else
	{
		EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 13, 0, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonstSuckBloodStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nLifeDrain;
	int nManaDrain;
	int nPercent;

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
		SUnitDmgSkillDamage(ptGame, hUnit, hTarget, nSkill, nLevel, &tDamage);
		nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		tDamage.nPhysicalDamage += UnitCalcPercent(tDamage.nPhysicalDamage, nPercent, 100);
		nLifeDrain = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
		nManaDrain = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel);
		tDamage.nLifeDrain += nLifeDrain;
		tDamage.nManaDrain += nManaDrain;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonstSuckBlood(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	UNIT *hOwner;
	DAMAGE *ptDamage;
	int nLife;
	int nMaxLife;
	int nTaken;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SkillsSetDone(hUnit);
	ptDamage = SUnitDmgFindHeld(hUnit, hTarget);
	if (ptDamage == NULL)
		return FALSE;
	if (ptDamage->wFlags & 1)
	{
		hOwner = NULL;
		if (UnitGetType(hUnit) == UNIT_MONSTER)
		{
			hOwner = AiGetOwner(hUnit);
			if (hOwner == NULL)
				hOwner = hUnit;
		}
		nLife = StatsUnitGetValue(hOwner, STATS_HITPOINTS, 0);
		nMaxLife = StatsUnitCalcMaxHp(hOwner);
		nTaken = D2Min(ptDamage->nPhysicalDamage, StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0));
		nLife += UnitCalcPercent(nTaken, SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel), 100);
		nLife = D2Min(D2Max(1, nLife), nMaxLife);
		StatsUnitSetValue(hOwner, STATS_HITPOINTS, nLife, 0);
	}
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	return TRUE;
}

BOOL __fastcall SkillsEMonstCryHelp(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	AICOMMAND tCommand;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nFrames;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	tCommand.nCommand = 1;
	tCommand.nArg1 = UnitGetType(hTarget);
	tCommand.nArg2 = UnitGetId(hTarget);
	nFrames = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nFrames < 1)
		nFrames = 1;
	tCommand.nArg3 = ptGame->nFrame + nFrames;
	AiCommandMinions(ptGame, hUnit, &tCommand);
	if (ptSkill->srvoverlay > 0 && ptSkill->srvoverlay < sgptDataTables->nNumOverlays)
		UnitAddAnimOverlay(hTarget, ptSkill->srvoverlay, 0);
	return TRUE;
}

void __fastcall SkillsEMonstImpMount(GAME *ptGame, UNIT *hUnit, UNIT *hTower, int nSkill, int nLevel)
{
	if (hUnit == NULL || hTower == NULL)
		return;
	if (SkillsEMonstGetBase(hUnit) != MONSTER_IMP1)
		return;
	switch (SkillsEMonstGetBase(hTower))
	{
	case MONSTER_BARRICADETOWER:
	case MONSTER_SIEGEBEAST1:
		StatsUnitSetActiveStateBit(hUnit, STATE_ATTACHED, 1);
		UnitSetLinkedUnit(hUnit, hTower);
		UnitSetLinkedUnit(hTower, hUnit);
		EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
		EventAddPersistent(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill, nLevel);
		hUnit->dwFlags0 &= ~4;
		hUnit->dwFlags0 &= ~8;
		hUnit->dwFlags0 &= ~2;
		AiThinkSet(ptGame, hUnit, MonsterReadAi(hUnit), 16);
		break;
	}
}

void __fastcall SkillsEMonstImpDismount(GAME *ptGame, UNIT *hUnit, UNIT *hTower, int nSkill, int nLevel)
{
	if (hUnit == NULL || hTower == NULL)
		return;
	if (SkillsEMonstGetBase(hUnit) != MONSTER_IMP1)
		return;
	switch (SkillsEMonstGetBase(hTower))
	{
	case MONSTER_BARRICADETOWER:
	case MONSTER_SIEGEBEAST1:
		StatsUnitSetActiveStateBit(hUnit, STATE_ATTACHED, 0);
		UnitSetLinkedUnit(hUnit, NULL);
		UnitSetLinkedUnit(hTower, NULL);
		if (UnitCalcLifePercent(hUnit) < 10)
		{
			SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
			return;
		}
		hUnit->dwFlags0 |= 4;
		hUnit->dwFlags0 |= 8;
		hUnit->dwFlags0 |= 2;
		EventRemoveByType(ptGame, hUnit, EVENT_ACTIVESTATE, nSkill);
		AiThinkSet(ptGame, hUnit, MonsterReadAi(hUnit), 0);
		break;
	}
}

BOOL __fastcall SkillsEMonstImpTeleport(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTower;
	UNIT *hTarget;
	int nX;
	int nY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	hTower = SUnitGetOwner(ptGame, hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTower)
	{
		SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
		SUnitMoveToRoom(ptGame, hUnit, NULL, nX, nY, FALSE, FALSE);
		SkillsEMonstImpDismount(ptGame, hUnit, hTower, nSkill, nLevel);
		return TRUE;
	}
	if (hTarget == NULL)
		return SkillsMonTeleport(ptGame, hUnit, nSkill, nLevel);
	if (SUnitGetOwner(ptGame, hTarget))
		return FALSE;
	if (SUnitIsDead(hTarget))
		return FALSE;
	if (SUnitMoveToRoom(ptGame, hUnit, UnitGetPathRoom(hTarget), UnitReadX(hTarget), UnitReadY(hTarget), TRUE, FALSE))
	{
		SkillsEMonstImpMount(ptGame, hUnit, hTarget, nSkill, nLevel);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsEMonstSelfResurrectStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	SkillsMonstRevive(ptGame, hUnit);
	hUnit->dwFlags0 &= ~14;
	PathSetCollisionMask(hUnit->ptPath, 256);
	return TRUE;
}

static __inline BOOL SkillsEMonstBolts(GAME *ptGame, UNIT *hUnit, int nMissile, int nMissiles, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	int i;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.nLevel = nLevel;
	tCreate.dwFlags = 3;
	tCreate.hSource = hUnit;
	tCreate.nSkill = nSkill;
	tCreate.eMissile = nMissile;
	tCreate.pfnModify = SkillsChargedBoltModify;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreate.nX, &tCreate.nY))
		return FALSE;
	for (i = 0; i < nMissiles; i++)
	{
		tCreate.nDX = ganBoltX[i % 4];
		tCreate.nDY = ganBoltY[i % 4];
		tCreate.dwModifyArg = i;
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonstBolt(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;
	int nMissiles;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile <= 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	nMissiles = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nMissiles <= 0)
		return FALSE;
	SkillsEMonstBolts(ptGame, hUnit, nMissile, nMissiles, nSkill, nLevel);
	return TRUE;
}

static __inline void SkillsEMonstSetState(UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	SKILLSTXT *ptSkill;
	void *ptList;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = nSkill;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	tState.dwStatId = -1;
	tState.dwState = ptSkill->auratargetstate;
	ptList = SkillsSetState(&tState);
	if (ptList)
		SkillsSetAuraStats(hUnit, ptList, ptSkill, nSkill, nLevel);
}

static __inline void SkillsEMonstTransform(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel)
{
	MONMODECHANGE tReq;
	SKILLSTXT *ptSkill;
	void *hList;
	int nClass;
	int nMode;
	int nRunIndex;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0 || UnitGetType(hTarget) != UNIT_MONSTER)
		return;
	MonsterTblsGetRun(UnitGetClass(hTarget), NULL, &nRunIndex);
	nClass = SkillsEMonstGetUpgrade(nClass, nRunIndex);
	MonsterChangeClass(ptGame, hTarget, nClass, nMode);
	AiThinkSet(ptGame, hTarget, MonsterReadAi(hTarget), 15);
	MonsterModeInit(hTarget, nMode, &tReq);
	MonsterModeSet(ptGame, &tReq, TRUE);
	StatsUnitSetActiveStateBit(hTarget, STATE_CHANGECLASS, 1);
	hList = StatsAllocList(ptGame->pMemPool, 0, 0, UnitGetType(hUnit), UnitGetId(hUnit));
	if (hList)
	{
		StatsUnitLinkList(hTarget, hList, 1);
		StatsSetListState(hList, STATE_CHANGECLASS);
		StatsListSetValueB(hList, STATS_SHORTPARAM1, nClass, 0);
	}
	if ((short)ptSkill->sumumod > 0 && (short)ptSkill->sumumod < NUM_UNIQUEMODS)
		MonsterUniqueAddMod(ptGame, hTarget, (short)ptSkill->sumumod, FALSE);
}

static __inline BOOL SkillsEMonstTestWhip(UNIT *hUnit, UNIT *hTarget, SKILLSTXT *ptSkill, int nSkill, int nLevel)
{
	int nChance;
	BOOL fState;

	fState = TRUE;
	if (SkillsEMonstGetBase(hTarget) == MONSTER_MINION1)
	{
		nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		fState = SeedRoll(&hUnit->tSeed, 100) < nChance;
	}
	if (fState)
		return TRUE;
	if (StatsGetState(hTarget, ptSkill->auratargetstate))
		return TRUE;
	return FALSE;
}

BOOL __fastcall SkillsEMonstWhip(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && !SUnitIsDead(hTarget))
	{
		if (SkillsEMonstTestWhip(hUnit, hTarget, ptSkill, nSkill, nLevel))
			SkillsEMonstSetState(hUnit, hTarget, nSkill, nLevel);
		else
			SkillsEMonstTransform(ptGame, hUnit, hTarget, nSkill, nLevel);
		return TRUE;
	}
	return FALSE;
}

int __fastcall SkillsEMonstGetUpgrade(int nClass, int nIndex)
{
	MONSTATS *ptRec;
	int i;

	ptRec = MonStatsGetRec(nClass);
	if (ptRec == NULL)
		return -1;
	nClass = ptRec->nBaseId;
	for (i = 0; i < nIndex; i++)
	{
		nClass = ptRec->NextInClass;
		ptRec = MonStatsGetRec(nClass);
		if (ptRec == NULL)
			return nClass;
	}
	return nClass;
}

BOOL __fastcall SkillsEMonstShoot(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;
	int nRunIndex;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile > 0 && nMissile < sgptDataTables->nNumMissiles)
	{
		SkillsSetDone(hUnit);
		MonsterTblsGetRun(UnitGetClass(hUnit), NULL, &nRunIndex);
		SkillsCreateMissile(ptGame, nMissile + nRunIndex, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsEMonstValidTarget(void *pUnused, UNIT *hUnit)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (SUnitIsDead(hUnit))
		return FALSE;
	switch (SkillsEMonstGetBase(hUnit))
	{
	case MONSTER_PUTRIDDEFILER1:
	case MONSTER_PAINWORM1:
		return FALSE;
	}
	if (StatsGetState(hUnit, STATE_PREGNANT))
		return FALSE;
	if (StatsUnitGetAlignment(hUnit) == 2)
		return FALSE;
	return TRUE;
}

static void __fastcall SkillsEMonstBroodEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	SKILLSTXT *ptSkill;
	int nClass;
	int nMode;

	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	nClass = MONSTER_PAINWORM1;
	nMode = 1;
	if (ptList)
	{
		ptSkill = SkillsGetRec(StatsGetListSkill(ptList));
		if (ptSkill)
		{
			if (ptSkill->summon > 0 && ptSkill->summon < sgptDataTables->nMonsterStats)
				nClass = ptSkill->summon;
			if (ptSkill->summode >= 0 && ptSkill->summode < NUM_MONSTER_MODES)
				nMode = ptSkill->summode;
		}
	}
	if (SUnitIsDead(hUnit))
		MonsterSpawnFromPopulation(SUnitGetGame(hUnit), hUnit, nClass, nMode, 1, 0);
}

BOOL __fastcall SkillsEMonstImpregnate(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	SkillsSetDone(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (!SkillsEMonstValidTarget(hUnit, hTarget))
		return FALSE;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = nSkill;
	tState.nLevel = nLevel;
	tState.dwStatId = -1;
	tState.dwState = STATE_PREGNANT;
	tState.pfnRemove = SkillsEMonstBroodEnd;
	SkillsSetState(&tState);
	return TRUE;
}

BOOL __fastcall SkillsEMonstBlast(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	int nRange;
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile > 0 && nMissile < sgptDataTables->nNumMissiles)
	{
		SkillsSetDone(hUnit);
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.dwFlags0 |= 1;
		tDamage.wFlags |= ptSkill->ResultFlags;
		tDamage.dwFlags0 |= ptSkill->HitFlags;
		if (ptSkill->HitClass)
			tDamage.dwHitClass = ptSkill->HitClass;
		SkillsPhysDamage(hUnit, &tDamage, nSkill, nLevel);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
		SkillsAreaDamage(ptGame, hUnit, 0, 0, nRange, &tDamage, 0);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsEMonstSpawnerStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *hSkill;
	int nClass;
	int nMode;
	int nX;
	int nY;

	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 1, nSkill, nLevel, &nMode, &nX, &nY);
	SkillsSetNodeScratchC(hSkill, nClass);
	SkillsSetNodeScratchD(hSkill, nX);
	SkillsSetNodeScratchE(hSkill, nY);
	SkillsSetNodeScratchF(hSkill, nMode);
	return TRUE;
}

BOOL __fastcall SkillsEMonstSpawner(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	GAMEROOM *hRoom;
	UNIT *hPet;
	int nClass;
	int nX;
	int nY;
	int nMode;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nClass = SkillsGetNodeScratchC(hSkill);
	nX = SkillsGetNodeScratchD(hSkill);
	nY = SkillsGetNodeScratchE(hSkill);
	nMode = SkillsGetNodeScratchF(hSkill);
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	if (hRoom == NULL)
		return FALSE;
	hPet = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, nMode, -1, 0);
	if (hPet == NULL)
	{
		hPet = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, nMode, 4, 0);
		if (hPet == NULL)
			return FALSE;
	}
	hPet->dwFlags0 |= UNITFLAG0_NOEXP | UNITFLAG0_NOTREASURE;
	UnitSetLinkedUnit(hPet, hUnit);
	if (ptSkill->sumoverlay >= 0 && ptSkill->sumoverlay < sgptDataTables->nNumOverlays)
		UnitAddAnimOverlay(hPet, ptSkill->sumoverlay, 0);
	return TRUE;
}

BOOL __fastcall SkillsEMonstMauler(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hMissile;
	int nMissile;
	int nX;
	int nY;
	int nRate;
	int nRange;
	int nDistance;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile <= 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	SkillsSetDone(hUnit);
	hMissile = SkillsCreateMissileAt(ptGame, hUnit, nSkill, nLevel, nMissile, 0, 0);
	if (hMissile == NULL)
		return FALSE;
	nRate = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nRate > 0)
		UnitSetMissileAnimRate(hMissile, nRate);
	nRange = MissileGetRange(hMissile);
	nDistance = UnitUtilGetDistance(hUnit, nX, nY);
	if (nDistance < 1)
		nDistance = 1;
	if (nDistance >= 10)
		nRange = nDistance * nRange / 12;
	else
		nRange = nDistance * nRange / 24 + nRange / 2;
	MissileSetRange(hMissile, nRange);
	MissileSetRangeLeft(hMissile, nRange);
	return TRUE;
}

BOOL __fastcall SkillsEMonstEatBody(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	SkillsSetDone(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL || !SkillsUnitTestGuardD(hTarget))
		return FALSE;
	StatsUnitSetActiveStateBit(hTarget, STATE_CORPSE_NODRAW, 1);
	UnitRoomAddToChangedList(hTarget);
	SkillsAddAuraList(ptGame, hUnit, hUnit, ptSkill->aurastate, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsEMonstRow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	int nMissile;
	int nMissiles;
	int nRange;
	int nX;
	int nY;
	int nStepX;
	int nStepY;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile <= 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return TRUE;
	nStepX = nX - UnitReadX(hUnit);
	nStepY = nY - UnitReadY(hUnit);
	SkillsStepLengthen(&nStepX, &nStepY);
	SkillsStepTurn(&nStepX, &nStepY);
	nMissiles = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	nX -= nMissiles * nStepX / 2;
	nY -= nMissiles * nStepY / 2;
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.nRange = nRange;
	for (i = 0; i < nMissiles; i++)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		nX += nStepX;
		nY += nStepY;
	}
	if (StatsGetState(hUnit, STATE_INFERNO))
	{
		UnitSetAnimSequencePos(hUnit, 8);
		hUnit->nAnimLength = 6 << 8;
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonstWave(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hMissile;
	int nMissile;
	int nX;
	int nY;
	int nDX;
	int nDY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile <= 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nDX = nX - UnitReadX(hUnit);
	nDY = nY - UnitReadY(hUnit);
	hMissile = SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
	if (hMissile == NULL)
		return FALSE;
	MissileSetScratchFirst(hMissile, -nDY);
	MissileSetScratchSecond(hMissile, nDX);
	return TRUE;
}

BOOL __fastcall SkillsEMonstCorpseCyclerStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	UNIT *hTarget;
	int nMissile;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile <= 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (StatsGetState(hTarget, STATE_CORPSE_NOSELECT))
		return FALSE;
	StatsUnitSetActiveStateBit(hTarget, STATE_CORPSE_NOSELECT, 1);
	UnitRoomAddToChangedList(hTarget);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.eMissile = nMissile;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hTarget;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	MissilesCreate(ptGame, &tCreate);
	SUnitMsgSkillEvent(hUnit, hTarget, (WORD)nSkill, 1, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsFollowOwnerStep(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hOwner;

	hOwner = SUnitGetOwner(ptGame, hUnit);
	if (hOwner)
		StepRideHorse(hUnit, hOwner);
	return TRUE;
}

static void SkillsEMonstEndLifeForMana(UNIT *hUnit)
{
	void *hList;

	hList = StatsFindListByState(hUnit, STATE_BLOOD_MANA);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
}

BOOL __fastcall SkillsSpendLife(UNIT *hUnit, int nLife)
{
	SKILLSTXT *ptSkill;
	int nSkill;

	nSkill = StatsGetListSkill(StatsFindListByState(hUnit, STATE_BLOOD_MANA));
	if (StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) >= nLife)
	{
		StatsUnitAddValue(hUnit, STATS_HITPOINTS, -nLife, 0);
		ptSkill = SkillsGetRec(nSkill);
		if (StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) < ptSkill->Param[4] << 8)
			SkillsEMonstEndLifeForMana(hUnit);
		return TRUE;
	}
	SkillsEMonstEndLifeForMana(hUnit);
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, 256, 0);
	return FALSE;
}

static __inline int SkillsEMonstRoll(UNIT *hUnit, int nLow, int nRange)
{
	nLow += SeedRoll(&hUnit->tSeed, nRange);
	return nLow;
}

BOOL __fastcall SkillsEMonstTentacles(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	GAMEROOM *hRoom;
	UNIT *hTarget;
	UNIT *hPet;
	int nPets;
	int nClass;
	int nMode;
	int nX;
	int nY;
	int nCentreX;
	int nCentreY;
	int i;

	if (hUnit == NULL)
		return FALSE;
	nPets = SeedRoll(&hUnit->tSeed, 3) + ptGame->bDifficultyLevel + 2;
	MonsterGetSpecialPosition(hUnit, &nClass, &nX, &nY, &nMode, ptGame->bDifficultyLevel, NULL);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	nCentreX = hTarget ? UnitReadX(hTarget) : UnitReadX(hUnit);
	nCentreY = hTarget ? UnitReadY(hTarget) : UnitReadY(hUnit);
	for (i = 0; i < nPets; i++)
	{
		nX = SkillsEMonstRoll(hUnit, nCentreX - 9, 18);
		nY = SkillsEMonstRoll(hUnit, nCentreY - 9, 18);
		hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
		if (hRoom)
		{
			RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
			hPet = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, nMode, -1, 0);
			if (hPet)
			{
				MonsterSetUnitFlags(hPet, UNITFLAG0_NOEXP, TRUE);
				MonsterSetUnitFlags(hPet, UNITFLAG0_NOTREASURE, TRUE);
				AiThinkIn(ptGame, hPet, 15);
				UnitSetLinkedUnit(hPet, hUnit);
			}
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonstBlastBodies(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLEFFECT tEffect;

	memset(&tEffect, 0, sizeof(tEffect));
	tEffect.dwFlags = 0x3002;
	tEffect.nX = UnitReadX(hUnit);
	tEffect.nY = UnitReadY(hUnit);
	tEffect.hUnit = hUnit;
	tEffect.nSkill = SKILL_BAAL_CORPSE_EXPLODE;
	tEffect.nLevel = nLevel;
	tEffect.pfnAreaAffect = SkillsEMonstBlastBody;
	tEffect.nRange = SkillsReadParamFiveByLevel(nSkill, nLevel);
	SkillsAreaEffect(ptGame, &tEffect);
	return TRUE;
}

void __fastcall SkillsEMonstBlastBody(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	UnitSetTarget(hUnit, hTarget);
	SkillsCorpseExplosionJump(ptGame, hUnit, SKILL_BAAL_CORPSE_EXPLODE, nLevel);
}

UNIT *__fastcall SkillsEMonstFindCorpse(GAME *ptGame, UNIT *hUnit, UNIT *hUnused, int nRange)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	UNIT *hCorpse;
	void *hRoom;
	int nX;
	int nY;
	int i;

	hRoom = UnitGetPathRoom(hUnit);
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 4098;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		hCorpse = tFind.phUnitsArray[i];
		if (UnitTestCorpseUsable(hCorpse) && SUnitIsHostile(ptGame, hUnit, hCorpse))
		{
			UnitFindsFreeArray(&tFind);
			return hCorpse;
		}
	}
	UnitFindsFreeArray(&tFind);
	return NULL;
}
