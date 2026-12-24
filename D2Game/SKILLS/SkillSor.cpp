/* The statement logic of all functions that 1.10 changed follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include <stddef.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkillSor.cpp"
#include "D2Macros.h"
#include "MinMax.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../GAME/Event.h"
#include "../ITEMS/ItemMode.h"
#include "../MISSILES/MissMode.h"
#include "../MISSILES/Missiles.h"
#include "../OBJECTS/ObjMode.h"
#include "../PLAYER/Player.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitEvent.h"
#include "SkillAss.h"
#include "SkillDruid.h"
#include "SkillNec.h"
#include "Skills.h"
#include "SkillSor.h"
#include "../UNIT/SUnitMsg.h"

#define SOUND_REFUSED			19
#define FIND_ANY				3
#define NUM_AURA_EVENTS			3
#define NUM_HYDRA_HEADS			3
#define NUM_SHIELD_DAMAGES		8

struct SORSTATICFIELD
{
	int nLowDamage;
	int nPercent;
	int nLifeLimit;
	int nLength;
	int nElement;
};

struct SORSHIELDDAMAGE
{
	int nOffset;
	BOOL fDrain;
};

static __inline int SkillsSorReadParamSeven(int nSkill)
{
	SKILLSTXT *ptSkill;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return 0;
	return ptSkill->Param[6];
}

static __inline void SkillsSorInfernoStop(GAME *ptGame, UNIT *hUnit)
{
	MONSTATS2TXT *ptStats;
	int nDelay;

	nDelay = 1;
	StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
	EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
	ptStats = MonStats2GetRec(UnitGetClass(hUnit));
	if (ptStats)
		nDelay = ptStats->InfernoLen;
	EventAdd(ptGame, hUnit, EVENT_MODEEND, ptGame->nFrame + nDelay, 0, 0);
}

BOOL __fastcall SkillsInferno(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel, int nMissile)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	void *hSkill;
	int nX;
	int nY;
	int nRange;

	ptSkill = SkillsGetRec(nSkillId);
	if (ptSkill == NULL || nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	if (SkillsGetNodeScratchC(hSkill))
	{
		nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkillId, nLevel);
		if (nRange < 1)
			nRange = 1;
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_RANGE | MISSFLAG_TARGETABS;
		tCreate.eMissile = nMissile;
		tCreate.hSource = hUnit;
		tCreate.hSpawnLocation = hUnit;
		tCreate.nSkill = nSkillId;
		tCreate.nLevel = nLevel;
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		tCreate.nRange = nRange;
		MissilesCreate(ptGame, &tCreate);
	}
	SkillsSetNodeScratchC(hSkill, 1);
	if (UnitGetType(hUnit) != UNIT_MONSTER)
	{
		SUnitDelayModeEvents(ptGame, hUnit, 1);
		return TRUE;
	}
	hUnit->nAnimPos = 2816;
	if (ptGame->nFrame < SkillsGetNodeScratchC(hSkill) && StatsGetState(hUnit, STATE_INFERNO))
	{
		EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
		EventAdd(ptGame, hUnit, EVENT_MODEFRAME, ptGame->nFrame + 2, 4, 0);
	}
	else
		SkillsSorInfernoStop(ptGame, hUnit);
	return TRUE;
}

static void __fastcall SkillsInfernoEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	SkillsSetDone(hUnit);
}

BOOL __fastcall SkillsSorInfernoStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel, int nMissile)
{
	SKILLSTXT *ptSkill;
	void *hState;
	int nLength;
	int nEnd;

	ptSkill = SkillsGetRec(nSkillId);
	if (ptSkill == NULL)
		return FALSE;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		nLength = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkillId, nLevel);
		if (nLength < 1)
			nLength = 1;
		SkillsSetNodeScratchC(UnitGetSkillThirdCached(hUnit), ptGame->nFrame + nLength);
	}
	hState = StatsFindListByState(hUnit, STATE_INFERNO);
	if (hState == NULL)
	{
		nEnd = ptGame->nFrame + 20;
		hState = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hState == NULL)
			return FALSE;
		EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
		StatsUnitLinkList(hUnit, hState, TRUE);
		StatsSetListRemoveCallback(hState, SkillsInfernoEnd);
		StatsSetListState(hState, STATE_INFERNO);
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 1);
		SkillsSetNodeScratchC(UnitGetSkillThirdCached(hUnit), 0);
		return TRUE;
	}
	SUnitDelayModeEvents(ptGame, hUnit, 1);
	nEnd = ptGame->nFrame + 6;
	StatsSetListEndFrame(hState, nEnd);
	EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
	SkillsInferno(ptGame, hUnit, nSkillId, nLevel, nMissile);
	return TRUE;
}

BOOL __fastcall SkillsInfernoStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!StatsGetState(hUnit, STATE_INFERNO) && StatsUnitGetValue(hUnit, STATS_MANA, 0) < ptSkill->startmana << 8)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	return SkillsSorInfernoStart(ptGame, hUnit, nSkill, nLevel, nMissile);
}

BOOL __fastcall SkillsTelekinesisStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nRange;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	nRange *= nRange;
	if (PathDistanceSquared(UnitReadX(hUnit), UnitReadY(hUnit), UnitReadX(hTarget), UnitReadY(hTarget)) > nRange)
		return FALSE;
	switch ((int)UnitGetType(hTarget))
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		if (!SUnitIsHostile(ptGame, hUnit, hTarget))
			return FALSE;
		if (DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
			return FALSE;
		if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
			return FALSE;
		break;
	}
	return TRUE;
}

BOOL __fastcall SkillsThunderStormStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *hSkill;

	if (!SkillsGetRec(nSkill))
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, -1);
	SkillsSetNodeScratchD(hSkill, 1);
	return TRUE;
}

BOOL __fastcall SkillsHydraStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	GAMEROOM *hRoom;
	int nX;
	int nY;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return FALSE;
	return !DungeonRoomIsTown(hRoom);
}

void __fastcall SkillsChargedBoltModify(UNIT *hMissile, DWORD dwArg)
{
	void *ptPath;
	int nRange;

	if (hMissile == NULL)
		return;
	nRange = MissileGetRange(hMissile);
	if (nRange >= 78)
	{
		nRange = 77;
		MissileSetRange(hMissile, nRange);
		MissileSetRangeLeft(hMissile, nRange);
	}
	ptPath = hMissile->ptPath;
	SeedSet(&hMissile->tSeed, PathGetTargetX(ptPath) + dwArg);
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nRange);
	PathCompute(ptPath, hMissile, 0);
}

BOOL __fastcall SkillsChargedBolt(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	int nMissile;
	int nCount;
	int i;

	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	nCount = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit);
	tCreate.nY = UnitReadY(hUnit);
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.pfnModify = SkillsChargedBoltModify;
	for (i = 0; i < nCount; i++)
	{
		tCreate.dwModifyArg = i;
		if (SkillsGetTargetSpot(ptGame, hUnit, &tCreate.nDX, &tCreate.nDY) && tCreate.nDX && tCreate.nDY)
			MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

void __fastcall SkillsSorArmorEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	SUnitEventRemove(SUnitGetGame(hUnit), hUnit, 1, dwState);
	if (!SUnitIsDead(hUnit) || !StatsUnitTestStateKept(hUnit, dwState))
	{
		StatsUnitSetActiveStateBit(hUnit, dwState, 0);
#line 425
		UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
		SkillsRefreshUnit(hUnit);
	}
}

BOOL __fastcall SkillsSorArmor(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	SKILLSTXT *ptSkill;
	void *hList;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	SkillsSetDone(hUnit);
	SkillsEndStateGroup(hUnit, ptSkill->aurastate, TRUE);
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = nSkill;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	tState.dwStatId = -1;
	tState.dwState = ptSkill->aurastate;
	tState.pfnRemove = SkillsSorArmorEnd;
	hList = SkillsSetState(&tState);
	if (hList == NULL)
		return FALSE;
	SkillsSetAuraStats(hUnit, hList, ptSkill, nSkill, nLevel);
	SkillsSetPassiveStats(hUnit, hList, ptSkill, nSkill, nLevel);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, nSkill, 0);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
	if (ptSkill->auraevent[0] >= 0)
	{
		SUnitEventRemove(ptGame, hUnit, 1, ptSkill->aurastate);
		for (i = 0; i < NUM_AURA_EVENTS; i++)
		{
			if (ptSkill->auraevent[i] < 0)
				break;
			SkillsAddEvent(ptGame, hUnit, ptSkill->auraevent[i], nSkill, nLevel, ptSkill->auraeventfunc[i], 1, ptSkill->aurastate);
		}
	}
	StatsUnitSetActiveStateValue(hUnit, ptSkill->aurastate, 1);
	return (BOOL)hList;
}

BOOL __fastcall SkillsInfernoUse(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	return SkillsInferno(ptGame, hUnit, nSkill, nLevel, nMissile);
}

static BOOL __fastcall SkillsSorStaticFieldAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	DAMAGE tDamage;
	SORSTATICFIELD *ptField;
	UNIT *hSource;
	int nLife;
	int nLimit;
	int nLoss;
	int nResist;
	int nStat;
	int nElement;

	hSource = ptArea->hUnit;
	ptField = (SORSTATICFIELD *)ptArea->pArg;
	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) >> 8;
	if (nLife < 1)
		return FALSE;
	if (ptField->nLifeLimit)
	{
		nLimit = StatsUnitCalcMaxHp(hUnit) >> 8;
		nLimit = UnitCalcPercent(nLimit, ptField->nLifeLimit, 100);
		if (nLife <= nLimit)
			return FALSE;
	}
	nLoss = UnitCalcPercent(nLife, ptField->nPercent, 100);
	if (nLife - nLoss < 1)
		nLoss = nLife - 1;
	nLoss <<= 8;
	if (nLoss < ptField->nLowDamage)
		nLoss = ptField->nLowDamage;
	memset(&tDamage, 0, sizeof(tDamage));
	nStat = -1;
	nElement = ptField->nElement;
	SkillsAddElemDamage(hSource, &tDamage, nElement, nLoss, ptField->nLength, &nStat, &nElement);
	if (nStat >= 0)
	{
		nResist = StatsUnitGetValue(hUnit, nStat, 0);
		if (nResist < 0)
			nLoss = UnitCalcPercent(nLoss, 100, 100 - nResist);
	}
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsAddElemDamage(hSource, &tDamage, nElement, nLoss, ptField->nLength, NULL, NULL);
	tDamage.dwHitClass |= 13;
	tDamage.bFixedHitClass = 1;
	tDamage.wFlags = 16385;
	SUnitDmgApply(ptArea->ptGame, hSource, hUnit, TRUE, &tDamage);
	SUnitDmgReact(ptArea->ptGame, hSource, hUnit, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsStaticField(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SORSTATICFIELD tField;
	SKILLSTXT *ptSkill;
	DIFFICULTYLEVELSTXT *ptDifficulty;
	int nRange;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (ptDifficulty == NULL)
		return FALSE;
	tField.nLowDamage = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	tField.nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	tField.nLifeLimit = 0;
	if (ptGame->fExpansion)
		tField.nLifeLimit = ptDifficulty->StaticFieldMin;
	tField.nLength = SkillsCalcELenByLevel(hUnit, nSkill, nLevel, 1);
	tField.nElement = ptSkill->EType;
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
#line 627
	SkillsForArea(ptGame, hUnit, 0, 0, nRange, ptSkill->aurafilter, SkillsSorStaticFieldAffect, &tField, FALSE, D2_THIS_FILE, __LINE__);
	return TRUE;
}

BOOL __fastcall SkillsTelekinesis(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	BOOL bKnockBack;
	int nRoll;
	int nResult;
	int nDone;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || UnitGetType(hUnit) != UNIT_PLAYER || PlayerIsBusy(hUnit))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	hUnit->dwFlags0 |= 64;
	nResult = 0;
	switch (UnitGetType(hTarget))
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
	{
		DAMAGE tDamage;

		if (!SUnitIsHostile(ptGame, hUnit, hTarget))
			return FALSE;
		if (DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
			return FALSE;
		if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
			return FALSE;
		bKnockBack = FALSE;
		nRoll = SeedRoll(&hUnit->tSeed, 100);
		if (nRoll < SkillsReadParamTwo(nSkill))
			bKnockBack = TRUE;
		memset(&tDamage, 0, sizeof(tDamage));
		SkillsPhysDamage(hUnit, &tDamage, nSkill, nLevel);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		tDamage.wFlags |= ptSkill->ResultFlags;
		tDamage.dwFlags0 |= ptSkill->HitFlags;
		if (ptSkill->HitClass)
			tDamage.dwHitClass = ptSkill->HitClass;
		if (bKnockBack)
			tDamage.wFlags |= 9;
		SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
		SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
		return TRUE;
	}
	case UNIT_ITEM:
		if (!ITEMSIsA(hTarget, ITEMTYPE_SCROLL) && !ITEMSIsA(hTarget, ITEMTYPE_GOLD) && !ITEMSIsA(hTarget, ITEMTYPE_THROWNPOTION) && !ITEMSIsA(hTarget, ITEMTYPE_THROWN) && !ITEMSIsA(hTarget, ITEMTYPE_POTION) && !ITEMSIsA(hTarget, ITEMTYPE_KEY))
		{
			DungeonRoomAddNode(UnitGetPathRoom(hTarget), UnitGetType(hTarget), UnitGetId(hTarget));
			ITEMSDataSetPage(hTarget, 255);
			hTarget->dwFlags0 |= 4096;
			UnitSetMode(hTarget, ITEMMODE_ONGROUND);
			SUnitSetEvent(hUnit, SOUND_REFUSED, hUnit);
			return TRUE;
		}
		ITEMSModePickupToInventory(ptGame, hUnit, UnitGetId(hTarget), &nResult);
		return TRUE;
	case UNIT_OBJECT:
		ObjectModeOperate(ptGame, hUnit, (WORD)UnitGetType(hTarget), UnitGetId(hTarget), &nDone);
		break;
	}
	return TRUE;
}

BOOL __fastcall SkillsSorNova(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;
	int nVelocity;

	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	nVelocity = MissileTblsGetVel(nMissile, nLevel);
	nVelocity += SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	SkillsNova(ptGame, hUnit, hUnit, nMissile, nSkill, nLevel, nVelocity);
	return TRUE;
}

BOOL __fastcall SkillsSorSelfState(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	SKILLSTXT *ptSkill;
	void *hList;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->aurastat[0] < -1 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = nSkill;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	tState.dwStatId = -1;
	tState.nStatValue = 0;
	tState.dwState = ptSkill->aurastate;
	hList = SkillsSetState(&tState);
	if (hList == NULL)
		return FALSE;
	SkillsSetPassiveStats(hUnit, hList, ptSkill, nSkill, nLevel);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, nSkill, 0);
	StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
	if (ptSkill->auraevent[0] >= 0)
	{
		SUnitEventRemove(ptGame, hUnit, 1, ptSkill->aurastate);
		for (i = 0; i < NUM_AURA_EVENTS; i++)
		{
			if (ptSkill->auraevent[i] < 0)
				break;
			SkillsAddEvent(ptGame, hUnit, ptSkill->auraevent[i], nSkill, nLevel, ptSkill->auraeventfunc[i], 1, ptSkill->aurastate);
		}
	}
	return TRUE;
}

void __fastcall SkillsBlazeStep(GAME *ptGame, UNIT *hUnit)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	void *hList;
	int nSkill;
	int nLevel;
	int nMissile;
	int nX;
	int nY;

	if (hUnit->ptPath == NULL || !StepTestSquareCrossed(hUnit->ptPath))
		return;
	hList = StatsFindListByState(hUnit, STATE_BLAZE);
	if (hList == NULL)
		return;
	nSkill = StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0);
	nLevel = StatsListGetValueA(hList, STATS_MODIFIERLIST_LEVEL, 0);
	if (nSkill <= 0 || nSkill >= sgptDataTables->nNumSkills)
		return;
	if (nLevel < 0)
		nLevel = 1;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return;
	if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
		return;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	MissilesCreate(ptGame, &tCreate);
}

BOOL __fastcall SkillsFireWall(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nMissile;
	DWORD nCentreX;
	DWORD nCentreY;
	int nDX;
	int nDY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!SkillsTargetSpotIsFree(ptGame, hUnit, nMissile))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		nCentreX = UnitReadX(hTarget);
		nCentreY = UnitReadY(hTarget);
	}
	else
	{
		nCentreX = PathGetTargetX(hUnit->ptPath);
		nCentreY = PathGetTargetY(hUnit->ptPath);
	}
	if (!nCentreX || !nCentreY)
		return FALSE;
	if (DungeonRoomIsTown(RoomFindAt(UnitGetPathRoom(hUnit), nCentreX, nCentreY)))
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.nX = nCentreX;
	tCreate.nY = nCentreY;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	nDX = UnitReadX(hUnit) - nCentreX;
	nDY = UnitReadY(hUnit) - nCentreY;
	tCreate.nDX = nCentreX - nDY;
	tCreate.nDY = nDX + nCentreY;
	MissilesCreate(ptGame, &tCreate);
	tCreate.nDX = nDY + nCentreX;
	tCreate.nDY = nCentreY - nDX;
	MissilesCreate(ptGame, &tCreate);
	nMissile = ptSkill->srvmissileb;
	if (nMissile >= 0 && nMissile < sgptDataTables->nNumMissiles)
	{
		tCreate.eMissile = nMissile;
		tCreate.dwFlags = MISSFLAG_POSITION;
		tCreate.nDX = 0;
		tCreate.nDY = 0;
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

BOOL __fastcall SkillsEnchant(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hList;
	int nValue;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->aurastat[0] < -1 || ptSkill->aurastat[0] >= sgptDataTables->nNumStats || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && !SUnitIsAlly(ptGame, hUnit, hTarget))
		hTarget = hUnit;
	if (hTarget == NULL)
		hTarget = hUnit;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = nSkill;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	tState.dwStatId = -1;
	tState.dwState = ptSkill->aurastate;
	hList = SkillsSetState(&tState);
	if (hList == NULL)
		return FALSE;
	for (i = 0; i < 6; i++)
	{
		if (ptSkill->aurastat[i] >= 0 && ptSkill->aurastat[i] < sgptDataTables->nNumStats)
		{
			nValue = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], nSkill, nLevel);
			if (nValue)
				StatsListSetValueB(hList, ptSkill->aurastat[i], nValue, 0);
		}
	}
	StatsUnitSetActiveStateValue(hTarget, ptSkill->aurastate, 1);
	return TRUE;
}

BOOL __fastcall SkillsChainLightning(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hMissile;
	int nMissile;
	int nJumps;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	nJumps = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	hMissile = SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
	if (hMissile == NULL)
		return FALSE;
	MissileSetScratchFirst(hMissile, nJumps);
	return TRUE;
}

BOOL __fastcall SkillsSorChainFromTarget(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	UNIT *hMissile;
	int nMissile;
	int nJumps;
	int nOffsetX;
	int nOffsetY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	nJumps = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	nOffsetX = 0;
	nOffsetY = 0;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		nOffsetX = UnitReadX(hTarget) - UnitReadX(hUnit);
		nOffsetY = UnitReadY(hTarget) - UnitReadY(hUnit);
	}
	hMissile = SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, nOffsetX, nOffsetY, 0, 0, FALSE);
	if (hMissile == NULL)
		return FALSE;
	MissileSetScratchFirst(hMissile, nJumps);
	return TRUE;
}

BOOL __fastcall SkillsTeleport(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	LEVELDATAREC *ptLevel;
	GAMEROOM *hRoom;
	int nX;
	int nY;

	SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	ptLevel = LvlTblsGetLevelData(DungeonRoomGetLevelId(hRoom));
	if (ptLevel == NULL || !ptLevel->Teleport)
		return FALSE;
	if (ptLevel->Teleport == 2 && UnitTestLineBlockedToPoint(hUnit, nX, nY, 2052))
		return FALSE;
	return SUnitMoveToRoom(ptGame, hUnit, NULL, nX, nY, FALSE, FALSE);
}

BOOL __fastcall SkillsMeteor(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	if (!SkillsTargetSpotIsFree(ptGame, hUnit, nMissile))
		return FALSE;
	return SkillsCreateMissileAt(ptGame, hUnit, nSkill, nLevel, nMissile, 0, 0) != NULL;
}

static __inline UNIT *SkillsSorDropBolt(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nMissile, int nSkill, int nLevel)
{
	if (hTarget == NULL || hUnit == NULL)
		return NULL;
	if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
		return NULL;
	if (DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
		return NULL;
	return SkillsCreateMissileAt(ptGame, hUnit, nSkill, nLevel, nMissile, UnitReadX(hTarget), UnitReadY(hTarget));
}

BOOL __fastcall SkillsThunderStorm(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	UNIT *hTarget;
	UNIT *hMissile;
	void *hList;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return FALSE;
	if (StatsGetState(hUnit, ptSkill->aurastate) && !SkillsGetNodeScratchD(hSkill))
	{
		DWORD dwLastId;

		dwLastId = SkillsGetNodeScratchC(hSkill);
		hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, SkillsSorReadParamSeven(nSkill), FIND_ANY, dwLastId, NULL);
		if (hTarget)
		{
			hMissile = SkillsSorDropBolt(ptGame, hUnit, hTarget, nMissile, nSkill, nLevel);
			if (hMissile)
			{
				MissModeCollide(ptGame, hMissile, hTarget, TRUE);
				SUnitFree(ptGame, hMissile);
				SUnitMsgSkillEvent(hUnit, hTarget, nSkill, nLevel, 0, 0, 0);
			}
			SkillsSetNodeScratchC(hSkill, UnitGetId(hTarget));
		}
		else
			SkillsSetNodeScratchC(hSkill, -1);
	}
	else
	{
		SKILLSTATE tState;

		memset(&tState, 0, sizeof(tState));
		tState.hSource = hUnit;
		tState.hTarget = hUnit;
		tState.nSkill = nSkill;
		tState.nLevel = nLevel;
		tState.nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
		tState.dwStatId = -1;
		tState.nStatValue = 0;
		tState.dwState = ptSkill->aurastate;
		hList = SkillsSetState(&tState);
		if (hList)
		{
			StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, nSkill, 0);
			StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
		}
	}
	SkillsSetNodeScratchD(hSkill, 0);
	return TRUE;
}

static const SORSHIELDDAMAGE sgatShieldDamages[NUM_SHIELD_DAMAGES] =
{
	{ offsetof(DAMAGE, nPhysicalDamage), FALSE },
	{ offsetof(DAMAGE, nFireDamage), FALSE },
	{ offsetof(DAMAGE, nLightningDamage), FALSE },
	{ offsetof(DAMAGE, nColdDamage), FALSE },
	{ offsetof(DAMAGE, nMagicDamage), FALSE },
	{ offsetof(DAMAGE, nLifeDrain), TRUE },
	{ offsetof(DAMAGE, nManaDrain), TRUE },
	{ offsetof(DAMAGE, nStaminaDrain), TRUE },
};
extern const int gnShieldDamages = sizeof(sgatShieldDamages) / sizeof(sgatShieldDamages[0]);

BOOL __fastcall SkillsEnergyShieldAbsorb(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int *pnDamage;
	int nPercent;
	int nMana;
	int nCost;
	int nAbsorbed;
	int nUsed;
	int nTotal;
	int nDamage;
	int nLimit;
	BOOL fMonster;
	int nOverlay;
	int i;

	if (hUnit == NULL || ptDamage == NULL)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates || !StatsFindListByState(hUnit, ptSkill->aurastate))
		return FALSE;
	nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nPercent <= 0)
		return FALSE;
	nMana = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	nCost = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	if (nCost <= 0)
		nCost = 1;
	fMonster = TRUE;
	if (hOther && (UnitGetType(hOther) != UNIT_MONSTER || MonsterGetHirelingKind(hOther)))
		fMonster = FALSE;
	nTotal = 0;
	for (i = 0; i < NUM_SHIELD_DAMAGES; i++)
	{
		if (sgatShieldDamages[i].fDrain && !fMonster)
			continue;
		pnDamage = (int *)((BYTE *)ptDamage + sgatShieldDamages[i].nOffset);
		nDamage = *pnDamage;
		if (nDamage <= 0)
			continue;
		nAbsorbed = UnitCalcPercent(nDamage, nPercent, 100);
		nLimit = UnitCalcPercent(nMana, 16, nCost);
		nAbsorbed = min(nAbsorbed, nLimit);
		nUsed = UnitCalcPercent(nAbsorbed, nCost, 16);
		*pnDamage = nDamage - nAbsorbed;
		nTotal += nAbsorbed;
		nMana -= nUsed;
		if (nMana <= 0)
			nMana = 0;
	}
	if (nMana <= 0)
		nMana = 0;
	StatsUnitSetValue(hUnit, STATS_MANA, nMana, 0);
	if (hOther && nTotal > 0 && ptSkill->prgoverlay >= 0 && ptSkill->prgoverlay <= sgptDataTables->nNumOverlays)
	{
		nOverlay = UnitSetPositionExtra(hUnit, UnitReadX(hOther), UnitReadY(hOther));
		nOverlay = MonsterRegionLookupTableB(nOverlay);
		UnitAddAnimOverlay(hUnit, ptSkill->prgoverlay + nOverlay, 0);
	}
	if (nMana <= 0)
	{
		hList = StatsFindListByState(hUnit, ptSkill->aurastate);
		if (hList)
		{
			StatsUnitUnlinkList(hUnit, hList);
			StatsListFree(hList);
			return TRUE;
		}
		StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsHydra(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	static const int sganHydraX[NUM_HYDRA_HEADS] = { -1, 0, 1 };
	static const int sganHydraY[NUM_HYDRA_HEADS] = { -1, 0, -1 };
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	AIGENERAL *ptAi;
	GAMEROOM *hRoom;
	UNIT *hOwner;
	UNIT *hPet;
	BOOL bResult;
	int nClass;
	int nMode;
	int nPetType;
	int nX;
	int nY;
	int nEnd;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return FALSE;
	nPetType = ptSkill->pettype;
	if (nPetType < 0 || nPetType >= sgptDataTables->nNumPetTypes)
		return FALSE;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return FALSE;
	if (DungeonRoomIsTown(hRoom))
		return FALSE;
	if (UnitGetType(hUnit) == UNIT_MONSTER && MonsterGetHirelingKind(hUnit))
	{
		hOwner = AiGetOwner(hUnit);
		if (hOwner)
			hUnit = hOwner;
	}
	nEnd = ptGame->nFrame + SkillsReadParamOneByLevel(nSkill, nLevel);
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags |= 1;
	tSummon.hOwner = hUnit;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = nMode;
	tSummon.dwPetType = nPetType;
	tSummon.nMaxPets = SkillsCalcSkillsFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	bResult = FALSE;
	for (i = 0; i < NUM_HYDRA_HEADS; i++)
	{
		tSummon.dwClassId = nClass + i;
		tSummon.nX = nX + sganHydraX[i];
		tSummon.nY = nY + sganHydraY[i];
		hPet = SkillsSummon(ptGame, &tSummon);
		if (hPet)
		{
			SkillsSetLevel(hPet, nSkill, nLevel, 1);
			SkillsNecSetUpPet(ptGame, hUnit, hPet, nSkill, nLevel, 0);
			bResult = TRUE;
			ptAi = MonsterReadAi(hPet);
			if (ptAi)
				AiSetParams(ptAi, nEnd, -666, -666);
			if (UnitGetType(hUnit) == UNIT_MONSTER)
				SUnitSetAlignment(hPet, (BYTE)StatsUnitGetAlignment(hUnit), TRUE);
		}
	}
	return bResult;
}

BOOL __fastcall SkillsSorReturnFire(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	int nUsedLevel;
	UNIT *hOwner;
	int nMissile;

	if (hUnit == NULL || hOther == NULL)
		return FALSE;
	hOwner = SUnitGetOwner(ptGame, hOther);
	if (hOwner == NULL)
		return FALSE;
	if (!SUnitIsHostile(ptGame, hUnit, hOwner))
		return FALSE;
	nUsedLevel = nLevel;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (nUsedLevel < 0)
		nUsedLevel = 1;
	if (!(MissilesGetRec(UnitGetClass(hOther))->abFlags[1] & gdwBitMasks[1]))
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nUsedLevel;
	tCreate.eMissile = nMissile;
	tCreate.nDX = UnitReadX(hOwner);
	tCreate.nDY = UnitReadY(hOwner);
	MissilesCreate(ptGame, &tCreate);
	return TRUE;
}

BOOL __fastcall SkillsSorFreezeAttacker(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	int nUsedLevel;

	if (hUnit == NULL || hOther == NULL)
		return FALSE;
	if (UnitGetType(hOther) != UNIT_PLAYER && UnitGetType(hOther) != UNIT_MONSTER)
		return FALSE;
	if (ptDamage && ptDamage->nPhysicalDamage <= 0)
		return FALSE;
	nUsedLevel = nLevel;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (nUsedLevel < 0)
		nUsedLevel = 1;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags |= 32;
	tDamage.nFreezeLength = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nUsedLevel);
	SUnitDmgApply(ptGame, hUnit, hOther, TRUE, &tDamage);
	if (ptSkill->cltoverlaya >= 0 && ptSkill->cltoverlaya < sgptDataTables->nNumOverlays)
		UnitAddAnimOverlay(hOther, ptSkill->cltoverlaya, 0);
	return TRUE;
}

BOOL __fastcall SkillsSorHurtAttacker(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	int nUsedLevel;

	if (hUnit == NULL || hOther == NULL)
		return FALSE;
	if (UnitGetType(hOther) != UNIT_PLAYER && UnitGetType(hOther) != UNIT_MONSTER)
		return FALSE;
	nUsedLevel = nLevel;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (nUsedLevel < 0)
		nUsedLevel = 1;
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsElemDamage(hUnit, &tDamage, nSkill, nUsedLevel);
	tDamage.dwHitClass |= 13;
	tDamage.bFixedHitClass = 1;
	tDamage.wFlags = 16417;
	SUnitDmgApply(ptGame, hUnit, hOther, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hUnit, hOther, &tDamage);
	if (ptSkill->cltoverlaya >= 0 && ptSkill->cltoverlaya < sgptDataTables->nNumOverlays)
		UnitAddAnimOverlay(hOther, ptSkill->cltoverlaya, 0);
	return TRUE;
}
