#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillAss.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../MISSILES/Missiles.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "Skills.h"
#include "SkillAss.h"
#include "../AI/AiGeneral.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../AI/AiThink.h"
#include "SkillSor.h"
#include "SkilPal.h"
#include "../GAME/Targets.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterEval.h"
#include "SkillAma.h"
#include "../MISSILES/MissMode.h"

#define SKILL_ASSASSIN_START 251
#define NUM_ASSASSIN_SKILLS 30
#define STATE_HITSTATE 156
#define UNIT_STATE_UNINTERRUPTABLE 54
#define StatsGetState(hUnit, nState) \
	D2CommonStatsGetStateRaw((DWORD)(hUnit), (DWORD)(nState))

struct SKILLINITITEM
{
	DWORD dwCode;
	BYTE bLocation;
	BYTE field_05;
	BYTE unobserved_06[2];
};
typedef struct SKILLINITITEM SKILLINITITEM;

static SKILLINITITEM sgatShadowWarriorItems[2] =
	{
		{544433507, 4, 1, {0, 0}},
		{543978594, 5, 1, {0, 0}},
};

static SKILLINITITEM sgatShadowMasterItems[6][3] =
	{
		{{544366903, 4, 1, {0, 0}}, {543586359, 4, 1, {0, 0}}, {544370999, 4, 1, {0, 0}}},
		{{544432951, 5, 1, {0, 0}}, {544699447, 5, 1, {0, 0}}, {544370999, 5, 1, {0, 0}}},
		{{543648885, 10, 1, {0, 0}}, {543649141, 10, 1, {0, 0}}, {543647861, 10, 1, {0, 0}}},
		{{544106866, 6, 1, {0, 0}}, {544106866, 6, 1, {0, 0}}, {544106866, 6, 1, {0, 0}}},
		{{544106866, 7, 1, {0, 0}}, {544106866, 7, 1, {0, 0}}, {544106866, 7, 1, {0, 0}}},
		{{544566625, 2, 1, {0, 0}}, {544566625, 2, 1, {0, 0}}, {544566625, 2, 1, {0, 0}}},
};

struct ASSTRAP
{
	int nLevel;
	DWORD dwClassId;
	int eMod;
	int eMode;
	int nSkill;
	int nState;
	UNIT *hSource;
	BOOL fAlly;
	int nX;
	int nY;
};
typedef struct ASSTRAP ASSTRAP;

BOOL __fastcall SkillsAssCreateTrap(GAME *ptGame, ASSTRAP *ptTrap, UNIT **phTrap);
void __fastcall SkillsAssCloakAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);

BOOL __fastcall SkillsAssFanVolley(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nCount;

	ptSkill = (SKILLSTXT *)D2CommonDataTblsGetSkill(256);
#line 136
	D2ASSERT(ptSkill);
	D2ASSERTMSG(ptSkill->Param[1], "ptSkill->nParam2");
	nCount = (nLevel - 1) / ptSkill->Param[1] + ptSkill->Param[0];
	SkillsMissileVolley(ptGame, hUnit, hUnit, 388, nCount, nCount / 3, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsAssWakeOfFire(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	UNIT *hTrap;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	tTrap.dwClassId = 410;
	tTrap.eMod = 32;
	tTrap.eMode = 8;
	tTrap.nSkill = 281;
	tTrap.fAlly = TRUE;
	hTrap = NULL;
	return SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
}

BOOL __fastcall SkillsAssCreateTrap(GAME *ptGame, ASSTRAP *ptTrap, UNIT **phTrap)
{
	SKILLSUMMON tSummon;
	MONMODECHANGE tMode;
	UNIT *hSource;
	UNIT *hTrap;
	GAMEROOM *hRoom;
	void *hList;
	int nPetType;
	int nMaxLife;
	int nValue;

	hSource = ptTrap->hSource;
	nPetType = 17;
#line 161
	D2ASSERT(hSource);
	*phTrap = NULL;
	if (hSource->eType == UNIT_MONSTER)
	{
		nPetType = 18;
		hSource = AiGetOwner(hSource);
	}
	if (ptTrap->dwClassId == 413)
		nPetType = 0;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.hOwner = hSource;
	tSummon.dwFlags = 0;
	tSummon.dwClassId = ptTrap->dwClassId;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 1;
	tSummon.dwPetType = nPetType;
	if (!ptTrap->nX && !ptTrap->nY)
		SkillsGetTargetSpot(ptGame, ptTrap->hSource, &ptTrap->nX, &ptTrap->nY);
	tSummon.dwFlags |= 1;
	tSummon.nX = ptTrap->nX;
	tSummon.nY = ptTrap->nY;
	hRoom = (GAMEROOM *)D2CommonDungeonFindRoomGame(D2CommonUnitGetPathRoom(ptTrap->hSource), ptTrap->nX, ptTrap->nY);
	if (!hRoom)
		return FALSE;
	if (D2CommonDungeonRoomIsTown(hRoom))
		return FALSE;
	hTrap = SkillsSummon(ptGame, &tSummon);
	if (!hTrap)
		return FALSE;
	if (ptTrap->eMod)
		MonsterUniqueAddMod(ptGame, hTrap, ptTrap->eMod, FALSE);
	if (ptTrap->nSkill)
		SkillsSetLevel(hTrap, ptTrap->nSkill, ptTrap->nLevel, 0);
	if (ptTrap->nState)
	{
		hList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 0, 0, UNIT_MONSTER, hTrap->dwId);
		D2CommonStatsSetListState(hList, ptTrap->nState);
		D2CommonStatsUnitLinkList(hTrap, hList);
		D2CommonStatsUnitSetActiveStateBit(hTrap, ptTrap->nState, 1);
		if (D2CommonStatsUnitTestHasAction(hTrap))
		{
			EventRemoveByType(ptGame, hTrap, 5);
			EventAddPersistent(ptGame, hTrap, 5);
		}
	}
	nMaxLife = D2CommonStatsUnitCalcMaxHp(hTrap);
	nValue = D2CommonStatsUnitGetValue(hTrap, 31);
	D2CommonStatsUnitSetValue(hTrap, 12, D2CommonStatsUnitGetValue(ptTrap->hSource, 12));
	D2CommonStatsUnitSetValue(hTrap, 7, ptTrap->nLevel * nMaxLife);
	D2CommonStatsUnitSetValue(hTrap, 6, ptTrap->nLevel * nMaxLife);
	D2CommonStatsUnitSetValue(hTrap, 31, ptTrap->nLevel * nValue);
	if (ptTrap->fAlly)
		SUnitSetAlignment(hTrap, 0, TRUE);
	else
		SUnitSetAlignment(hTrap, 2, TRUE);
	MonsterModeInit(hTrap, ptTrap->eMode, &tMode);
	MonsterModeSet(ptGame, &tMode, TRUE);
	*phTrap = hTrap;
	return TRUE;
}

BOOL __fastcall SkillsAssChargedBoltSentry(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	UNIT *hTrap;
	BOOL fResult;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	hTrap = NULL;
	tTrap.dwClassId = 411;
	tTrap.eMode = 8;
	tTrap.nSkill = 38;
	tTrap.fAlly = TRUE;
	fResult = SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
	if (hTrap)
		SkillsSetLevel(hTrap, 306, nLevel, 0);
	return fResult;
}

BOOL __fastcall SkillsAssLightningSentry(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	UNIT *hTrap;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	tTrap.dwClassId = 412;
	tTrap.eMode = 8;
	tTrap.nSkill = 313;
	tTrap.fAlly = TRUE;
	hTrap = NULL;
	return SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
}

BOOL __fastcall SkillsAssBladeSentinel(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	AICOMMAND tCommand;
	UNIT *hTrap;
	int nX;
	int nY;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	tTrap.dwClassId = 413;
	tTrap.eMode = 8;
	tTrap.nSkill = 257;
	tTrap.fAlly = TRUE;
	tTrap.nX = D2CommonUnitGetX(hUnit);
	tTrap.nY = D2CommonUnitGetY(hUnit);
	hTrap = NULL;
	SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
	if (hTrap)
	{
		SUnitMoveToRoom(ptGame, hTrap, (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit), D2CommonUnitGetX(hUnit), D2CommonUnitGetY(hUnit), FALSE, FALSE);
		D2CommonStatsUnitSetValue(hTrap, 12, nLevel);
		SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
		memset(&tCommand, 0, sizeof(tCommand));
		tCommand.nCommand = 0;
		tCommand.dwArg1 = D2CommonUnitGetX(hUnit);
		tCommand.dwArg2 = D2CommonUnitGetY(hUnit);
		tCommand.dwArg3 = nX;
		tCommand.dwArg4 = nY;
		AiPushCommand(ptGame, hTrap, &tCommand);
		EventRemoveByType(ptGame, hTrap, 2);
		EventAdd(ptGame, hTrap, 2, ptGame->nFrame + 1);
		hTrap->dwFlags0 &= ~8;
		return TRUE;
	}
	return FALSE;
}

void __fastcall SkillsAssCloakEnd(UNIT *hUnit, DWORD dwState)
{
	GAME *ptGame;

	ptGame = SUnitGetGame(hUnit);
	if (D2CommonStatsGetState(hUnit, 54))
		return;
	if (hUnit->eType == UNIT_MONSTER)
		AiThinkSet(ptGame, hUnit, ((MONSTERDATA *)hUnit->uTypeData)->ptAi, 0);
	SkillsStateRemove(hUnit, dwState);
}

void __fastcall SkillsAssRemoveHitState(UNIT *hUnit)
{
	void *ptList;

	if (D2CommonStatsGetState(hUnit, STATE_HITSTATE))
	{
		ptList = (void *)D2CommonStatsFindListByState(hUnit, STATE_HITSTATE);
		if (ptList)
		{
			D2CommonStatsUnitUnlinkList(hUnit, ptList);
			D2CommonStatsListFree(ptList);
		}
	}
}

BOOL __fastcall SkillsAssCloakOfShadows(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	SKILLEFFECT tEffect;
	int i;

	if (D2CommonStatsGetState(hUnit, 153))
		return FALSE;
	for (i = 0; i < (int)(sizeof(SKILLSTATE) / sizeof(DWORD)); i++)
		((DWORD *)&tState)[i] = 0;
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = 264;
	tState.nLevel = nLevel;
	tState.nDuration = D2CommonSkillsCalcParamThreeByLevel(264, nLevel);
	tState.dwStatId = 0xFFFFFFFF;
	tState.dwState = 153;
	tState.pfnRemove = (DWORD)SkillsStateRemove;
	SkillsSetState(&tState);
	for (i = 0; i < (int)(sizeof(SKILLEFFECT) / sizeof(DWORD)); i++)
		((DWORD *)&tEffect)[i] = 0;
	tEffect.dwFlags = 8195;
	tEffect.nX = D2CommonUnitGetX(hUnit);
	tEffect.nY = D2CommonUnitGetY(hUnit);
	tEffect.hUnit = hUnit;
	tEffect.nSkill = 264;
	tEffect.nLevel = nLevel;
	tEffect.nRange = D2CommonSkillsCalcCurveParamOne(nLevel, 264);
	tEffect.pfnAreaAffect = SkillsAssCloakAffect;
	SkillsAreaEffect(ptGame, &tEffect);
	return TRUE;
}

void __fastcall SkillsAssCloakAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	SKILLSTATE tState;
	int nDuration;
	int i;

	nDuration = D2CommonSkillsCalcParamThreeByLevel(264, nLevel);
	if (hTarget->eType == UNIT_MONSTER)
	{
		if (D2CommonStatsUnitGetAlignment(hTarget) == 1)
			return;
		if (!SkillsCanBeAffected(hTarget, 10))
			return;
	}
	if (!SUnitIsHostile(ptGame, hUnit, hTarget) || SUnitIsDead(hTarget))
		return;
	for (i = 0; i < (int)(sizeof(SKILLSTATE) / sizeof(DWORD)); i++)
		((DWORD *)&tState)[i] = 0;
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = 264;
	tState.nLevel = nLevel;
	tState.nDuration = nDuration;
	tState.dwStatId = 171;
	tState.nStatValue = -(int)D2CommonSkillsCalcCurveParamFive(nLevel, 264);
	tState.dwState = STATE_HITSTATE;
	tState.pfnRemove = (DWORD)SkillsAssCloakEnd;
	SkillsSetState(&tState);
	if (hTarget->eType == UNIT_MONSTER)
		AiThinkSet(ptGame, hTarget, ((MONSTERDATA *)hTarget->uTypeData)->ptAi, 10);
}

BOOL __fastcall SkillsAssHammerStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || D2CommonDungeonRoomIsTown(D2CommonUnitGetPathRoom(hUnit)) || D2CommonDungeonRoomIsTown(D2CommonUnitGetPathRoom(hTarget)))
		return FALSE;
	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
		return TRUE;
	case UNIT_MONSTER:
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssPsychicHammer(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int nMin;
	int nRange;
	int nRoll;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!SkillsAssHammerStart(ptGame, hUnit, nLevel))
		return FALSE;
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	nMin = D2CommonSkillsCalcValueA(253, hUnit, nLevel);
	nRange = D2CommonSkillsCalcValueB(253, hUnit, nLevel) - nMin;
	if (nRange)
		nRoll = (int)D2CommonSeedRand(&hUnit->tSeed, nRange);
	else
		nRoll = 0;
	tDamage.nPhysicalDamage = nRoll + nMin;
	tDamage.nPhysicalDamage <<= ((SKILLSTXT *)D2CommonDataTblsGetSkill(253))->HitShift;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	tDamage.wFlags |= 9;
	if (!(D2CommonStatsUnitGetValue(hTarget, 6) & 0xFFFFFF00))
		tDamage.wFlags |= 2;
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

void __fastcall SkillsAssConversionEnd(UNIT *hUnit, DWORD dwState)
{
	DWORD hList;
	int nLevel;
	int nMaxLife;
	int nCurMax;
	int nLife;
	int nNewLife;

	SUnitSetAlignment(hUnit, 2, TRUE);
	D2CommonStatsUnitSetActiveStateBit(hUnit, dwState, 0);
	TargetsRemove(SUnitGetGame(hUnit), hUnit);
	hList = D2CommonStatsFindListByState(hUnit, 109);
	if (!hList)
		return;
	nLevel = D2CommonStatsListGetValueA(hList, 176);
	nMaxLife = D2CommonStatsListGetValueA(hList, 177);
	nCurMax = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
	nLife = D2CommonStatsUnitGetValue(hUnit, 6) >> 8;
	nNewLife = 1;
	if (nCurMax)
		nNewLife = (int)((double)nLife * nMaxLife / nCurMax);
	D2CommonStatsUnitSetValue(hUnit, 12, nLevel);
	D2CommonStatsUnitSetValue(hUnit, 6, nNewLife << 8);
	D2CommonStatsUnitSetValue(hUnit, 7, nMaxLife << 8);
	D2CommonStatsUnitUnlinkList(hUnit, hList);
	D2CommonStatsListFree(hList);
}

void __fastcall SkillsAssMindBlastArea(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRadius, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	DAMAGE tDamage;
	UNIT *hTarget;
	UNIT *hOwner;
	DWORD hList;
	DWORD hLevelList;
	void *hRoom;
	BOOL bCanConvert;
	int nChance;
	int nEnd;
	int nTargetLevel;
	int nUnitLevel;
	int nLife;
	int nMaxLife;
	int i;

	hRoom = (void *)D2CommonUnitGetPathRoom(hUnit);
	hRoom = D2CommonDungeonFindRoomGame(hRoom, nX, nY);
	for (i = 0; i < (int)(sizeof(UNITFINDARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwFlags = 1411;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRadius;
	D2CommonUnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRadius, 0, &tArgs);
	D2CommonUnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (hUnit == tFind.phUnitsArray[i] || !SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
			continue;
		tDamage = *ptDamage;
		if (nSkill != 273)
			continue;
		bCanConvert = TRUE;
		hTarget = tFind.phUnitsArray[i];
		if (D2CommonMonsterGetHirelingKind(hTarget))
			bCanConvert = FALSE;
		if (hTarget->eType != UNIT_MONSTER || D2CommonStatsUnitGetAlignment(hTarget) != 2)
			bCanConvert = FALSE;
		else if (!SkillsCanBeAffected(hTarget, 11))
			bCanConvert = FALSE;
		nChance = D2CommonSkillsCalcCurveParamFive(nLevel, 273);
		if ((int)D2CommonSeedRand(&hUnit->tSeed, 100) <= nChance && bCanConvert)
		{
			nEnd = D2CommonSeedRand(&hUnit->tSeed, D2CommonSkillsGetTypeParamFour(273)) + D2CommonSkillsGetTypeParamThree(273) + ptGame->nFrame;
			hList = D2CommonStatsFindListByState(hTarget, 53);
			if (!hList)
			{
				hList = D2CommonStatsAllocList(ptGame->pMemPool, 2050, nEnd, hUnit->eType, hUnit->dwId);
				if (!hList)
					goto Damage;
				D2CommonStatsSetListState(hList, 53);
				D2CommonStatsSetListRemoveCallback(hList, SkillsAssConversionEnd);
				D2CommonStatsUnitLinkList(hTarget, hList);
				D2CommonStatsUnitSetActiveStateBit(hTarget, 53, 1);
			}
			D2CommonStatsSetListEndFrame(hList, nEnd);
			EventAdd(ptGame, hTarget, 12, nEnd);
			hOwner = AiGetOwner(hTarget);
			if (hOwner && hOwner->eType == UNIT_MONSTER)
			{
				if (hOwner == hTarget)
					AiFreeMinions(hTarget);
				else
					AiRemoveFromOwner(hTarget);
			}
			SUnitSetAlignment(hTarget, 0, TRUE);
			TargetsAddToList(ptGame, hTarget, 0, hUnit->nTargetListNo);
			D2CommonUnitSetTarget(hUnit, 0);
			nTargetLevel = D2CommonStatsUnitGetValue(hTarget, 12);
			nUnitLevel = D2CommonStatsUnitGetValue(hUnit, 12);
			if (!nTargetLevel || nUnitLevel >= nTargetLevel || D2CommonStatsFindListByState(hTarget, 109))
				continue;
			hLevelList = D2CommonStatsAllocList(ptGame->pMemPool, 0, 0, hTarget->eType, hTarget->dwId);
			if (!hLevelList)
				continue;
			D2CommonStatsSetListState(hLevelList, 109);
			D2CommonStatsUnitLinkList(hTarget, hLevelList);
			nLife = D2CommonStatsUnitGetValue(hTarget, 6) >> 8;
			nMaxLife = D2CommonStatsUnitCalcMaxHp(hTarget) >> 8;
			D2CommonStatsListSetValueB(hLevelList, 176, nTargetLevel);
			D2CommonStatsListSetValueB(hLevelList, 177, nMaxLife);
			nLife = (nLife * nUnitLevel / nTargetLevel) << 8;
			nMaxLife = (nMaxLife * nUnitLevel / nTargetLevel) << 8;
			if (nLife <= 0)
				nLife = 1;
			if (nMaxLife <= 0)
				nMaxLife = 1;
			if (nLife > nMaxLife)
				nLife = nMaxLife;
			D2CommonStatsUnitSetValue(hTarget, 12, nUnitLevel);
			D2CommonStatsUnitSetValue(hTarget, 6, nLife);
			D2CommonStatsUnitSetValue(hTarget, 7, nMaxLife);
			continue;
		}
	Damage:
		tDamage.nStunLength = D2CommonSkillsCalcParamOneByLevel(273, nLevel);
		SUnitDmgApply(ptGame, hUnit, tFind.phUnitsArray[i], TRUE, &tDamage);
		SUnitDmgReact(ptGame, hUnit, tFind.phUnitsArray[i], &tDamage);
	}
	D2CommonUnitFindsFreeArray(&tFind);
}
BOOL __fastcall SkillsAssMindBlast(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	int nX;
	int nY;
	int nMin;
	int nRange;
	int nRoll;
	void *hSkill;
	int i;

	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	D2CommonSkillsSetNodeFlags(hSkill, 8);
	nX = 0;
	nY = 0;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	nMin = D2CommonSkillsCalcValueA(273, hUnit, nLevel);
	nRange = D2CommonSkillsCalcValueB(273, hUnit, nLevel) - nMin;
	if (nRange)
		nRoll = (int)D2CommonSeedRand(&hUnit->tSeed, nRange);
	else
		nRoll = 0;
	tDamage.nPhysicalDamage = nRoll + nMin;
	tDamage.nPhysicalDamage <<= ((SKILLSTXT *)D2CommonDataTblsGetSkill(273))->HitShift;
	tDamage.wFlags |= 9;
	SkillsAssMindBlastArea(ptGame, hUnit, nX, nY, 4, &tDamage, 273, nLevel);
	return TRUE;
}

void __fastcall SkillsAssChargeEnd(UNIT *hUnit, DWORD dwState)
{
	D2CommonStatsUnitClearLastSix(hUnit);
}

static __inline void SkillsAssElemCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage, int nStat, int nSkill)
{
#line 989
	D2ASSERT(hList);
	if (D2CommonStatsListGetValueA(hList, nStat) == 1)
	{
		SkillsElemDamage(hUnit, ptDamage, nSkill, D2CommonSkillsCalcNodeLevel(hUnit, D2CommonSkillsFindByKeyAnyItem(hUnit, nSkill), 1));
		ptDamage->wFlags |= 16384;
	}
}

static __inline void SkillsAssColdCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage)
{
	int nCharges;
	int nDivisor;

#line 1305
	D2ASSERT(hList);
	nCharges = D2CommonStatsListGetValueA(hList, 322);
	if (nCharges)
	{
		SkillsElemDamage(hUnit, ptDamage, 274, D2CommonSkillsCalcNodeLevel(hUnit, D2CommonSkillsFindByKeyAnyItem(hUnit, 274), 1));
		if (nCharges >= 2 && nCharges <= 3)
		{
			nDivisor = D2CommonSkillsGetTypeParamTwo(274);
#line 1319
			D2ASSERT(nDivisor);
			ptDamage->nFreezeLength += ptDamage->nColdLength / nDivisor;
		}
	}
}

static __inline void SkillsAssTigerCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage)
{
	int nCharges;
	int nLevel;
	int nValue;
	UNIT *hTarget;

	nCharges = D2CommonStatsListGetValueA(hList, 318);
	nLevel = D2CommonSkillsCalcNodeLevel(hUnit, D2CommonSkillsFindByKeyAnyItem(hUnit, 254), 1);
	nValue = D2CommonSkillsCalcParamOneByLevel(254, nLevel);
	if (nCharges)
	{
		ptDamage->dwDamagePercent += nValue * nCharges;
		hTarget = SUnitGetTarget(SUnitGetGame(hUnit), hUnit);
		if (hTarget)
			D2CommonUnitAddAnimOverlay(hTarget, 215, 0);
	}
}

static __inline void SkillsAssCobraCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage)
{
	int nCharges;
	int nValue;

	nCharges = D2CommonStatsListGetValueA(hList, 319);
	if (nCharges)
	{
		nValue = D2CommonSkillsCalcParamOneByLevel(265, D2CommonSkillsCalcNodeLevel(hUnit, D2CommonSkillsFindByKeyAnyItem(hUnit, 265), 1));
		switch (nCharges)
		{
		case 1:
			ptDamage->nLifeDrain = nValue;
			break;
		case 3:
			nValue *= 2;
		case 2:
			ptDamage->nLifeDrain = nValue;
			ptDamage->nManaDrain = nValue;
			break;
		}
	}
}

static __inline void SkillsAssChargeBonus(UNIT *hUnit, DAMAGE *ptDamage)
{
	void *ptList;

	ptList = (void *)D2CommonStatsFindListByMask(hUnit, 16);
	if (!ptList || !(ptDamage->wFlags & 1))
		return;
	SkillsAssTigerCharge(hUnit, ptList, ptDamage);
	SkillsAssCobraCharge(hUnit, ptList, ptDamage);
	SkillsAssElemCharge(hUnit, ptList, ptDamage, 321, 259);
	SkillsAssColdCharge(hUnit, ptList, ptDamage);
	SkillsAssElemCharge(hUnit, ptList, ptDamage, 323, 269);
}

void __fastcall SkillsAssChargeDamage(UNIT *hUnit, DAMAGE *ptDamage)
{
	SkillsAssChargeBonus(hUnit, ptDamage);
}

void __fastcall SkillsAssReleaseArea(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRadius, DAMAGE *ptDamage);
void __fastcall SkillsAssReleaseDisc(GAME *ptGame, UNIT *hUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nRadius, int nLevel);
void __fastcall SkillsAssMissileRing(GAME *ptGame, UNIT *hUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nLevel, int nStep);
void __fastcall SkillsAssPhoenixRelease(GAME *ptGame, UNIT *hUnit, void *hList);
void __fastcall SkillsAssModifyPath(UNIT *hMissile, DWORD dwSeed);
BOOL __fastcall SkillsAssRemoveCharges(UNIT *hUnit);
void __fastcall SUnitMsgSkillEvent(UNIT *hUnit, UNIT *hTarget, WORD wSkill, WORD wLevel, DWORD dwSeed, DWORD dwArg4, BYTE bCharges);
static __inline void SkillsAssFistsRelease(GAME *ptGame, UNIT *hUnit, void *hList)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	DWORD dwSeed;
	int nCharges;
	int nLevel;
	int nRadius;
	int nSize;
	int nX;
	int nY;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	dwSeed = D2CommonSeedRand(&hUnit->tSeed, 1000000);
	nCharges = D2CommonStatsListGetValueA(hList, 321);
	nLevel = D2CommonSkillsCalcNodeLevel(hUnit, D2CommonSkillsFindByKeyAnyItem(hUnit, 259), 1);
	nRadius = D2CommonSkillsGetTypeParamOne(259);
	nSize = D2CommonSkillsGetTypeParamTwo(259);
	if (hTarget && nLevel > 0 && nCharges)
	{
		nX = D2CommonUnitGetX(hTarget);
		nY = D2CommonUnitGetY(hTarget);
		for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
			((DWORD *)&tDamage)[i] = 0;
		SkillsElemDamage(hUnit, &tDamage, 259, nLevel);
		tDamage.wFlags = 1;
		switch (nCharges)
		{
		case 2:
			SkillsAssReleaseArea(ptGame, hUnit, nX, nY, nRadius, &tDamage);
			break;
		case 3:
			SkillsAssReleaseArea(ptGame, hUnit, nX, nY, nRadius, &tDamage);
			SkillsAssReleaseDisc(ptGame, hUnit, dwSeed, 557, nX, nY, nSize, nLevel);
			break;
		default:
			return;
		}
		SUnitMsgSkillEvent(hUnit, hTarget, 259, nLevel, dwSeed, 0, nCharges);
	}
}

static __inline void SkillsAssClawsRelease(GAME *ptGame, UNIT *hUnit, void *hList)
{
	UNIT *hTarget;
	DWORD dwSeed;
	int nCharges;
	int nLevel;
	int nX;
	int nY;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	dwSeed = D2CommonSeedRand(&hUnit->tSeed, 1000000);
	nCharges = D2CommonStatsListGetValueA(hList, 323);
	nLevel = D2CommonSkillsCalcNodeLevel(hUnit, D2CommonSkillsFindByKeyAnyItem(hUnit, 269), 1);
	if (hTarget && nLevel > 0 && nCharges)
	{
		nX = D2CommonUnitGetX(hTarget);
		nY = D2CommonUnitGetY(hTarget);
		switch (nCharges)
		{
		case 2:
			SkillsNova(ptGame, hUnit, hTarget, 559, nLevel, D2CommonMissileTblsGetVel(559));
			break;
		case 3:
			SkillsAssMissileRing(ptGame, hUnit, dwSeed, 558, nX, nY, nLevel, 4);
			break;
		default:
			return;
		}
		SUnitMsgSkillEvent(hUnit, hTarget, 269, nLevel, dwSeed, 0, nCharges);
	}
}

static __inline void SkillsAssBladesRelease(GAME *ptGame, UNIT *hUnit, void *hList)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	DWORD dwSeed;
	int nCharges;
	int nLevel;
	int nRadius;
	int nSize;
	int nX;
	int nY;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	dwSeed = D2CommonSeedRand(&hUnit->tSeed, 1000000);
	nCharges = D2CommonStatsListGetValueA(hList, 322);
	nLevel = D2CommonSkillsCalcNodeLevel(hUnit, D2CommonSkillsFindByKeyAnyItem(hUnit, 274), 1);
	nRadius = D2CommonSkillsGetTypeParamOne(274);
	nSize = D2CommonSkillsGetTypeParamTwo(274);
	if (hTarget && nLevel > 0 && nCharges)
	{
		nX = D2CommonUnitGetX(hTarget);
		nY = D2CommonUnitGetY(hTarget);
		for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
			((DWORD *)&tDamage)[i] = 0;
		SkillsElemDamage(hUnit, &tDamage, 274, nLevel);
		tDamage.wFlags = 1;
		switch (nCharges)
		{
		case 2:
			tDamage.nColdLength = 0;
			SkillsAssReleaseArea(ptGame, hUnit, nX, nY, nRadius, &tDamage);
			break;
		case 3:
			SkillsAssReleaseArea(ptGame, hUnit, nX, nY, nRadius, &tDamage);
			SkillsAssReleaseDisc(ptGame, hUnit, dwSeed, 561, nX, nY, nSize, nLevel);
			break;
		default:
			return;
		}
		SUnitMsgSkillEvent(hUnit, hTarget, 274, nLevel, dwSeed, 0, nCharges);
	}
}

static __inline void SkillsAssChargeEvent(GAME *ptGame, UNIT *hUnit, void *hList, int nSkill, int nStat)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	SUnitMsgSkillEvent(hUnit, hTarget, nSkill, 0, 0, 0, D2CommonStatsListGetValueA(hList, nStat));
}

void __fastcall SkillsAssChargeRelease(GAME *ptGame, UNIT *hUnit, DAMAGE *ptDamage)
{
	void *hList;
	UNIT *hTarget;
	int nAdjust;

	hList = (void *)D2CommonStatsFindListByMask(hUnit, 16);
	if (!ptDamage || !hList || !(ptDamage->wFlags & 1))
		return;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	nAdjust = D2CommonUnitTestModeGroup(hTarget) ? -1 : 0;
	if (!hTarget || !D2CommonUnitTestPositionClear(hUnit, hTarget, nAdjust))
		return;
	SkillsAssChargeEvent(ptGame, hUnit, hList, 254, 318);
	SkillsAssChargeEvent(ptGame, hUnit, hList, 265, 319);
	SkillsAssFistsRelease(ptGame, hUnit, hList);
	SkillsAssClawsRelease(ptGame, hUnit, hList);
	SkillsAssBladesRelease(ptGame, hUnit, hList);
	SkillsAssPhoenixRelease(ptGame, hUnit, hList);
	SkillsAssRemoveCharges(hUnit);
}

BOOL __fastcall SkillsAssRemoveCharges(UNIT *hUnit)
{
	void *ptList;

	ptList = (void *)D2CommonStatsFindListByMask(hUnit, 16);
	if (ptList)
	{
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
		return TRUE;
	}
	return FALSE;
}

void __fastcall SkillsAssReleaseArea(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRadius, DAMAGE *ptDamage)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	DAMAGE tDamage;
	void *hRoom;
	int i;

	for (i = 0; i < (int)(sizeof(UNITFINDARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwFlags = 1923;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRadius;
	tArgs.pFieldPair = (void *)D2CommonFieldTblsAllocPair();
	D2CommonFieldTblsSetPair(tArgs.pFieldPair, nX, nY);
	hRoom = (void *)D2CommonUnitGetPathRoom(hUnit);
	D2CommonUnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRadius, 0, &tArgs);
	D2CommonUnitFindsFindUnits(&tFind);
	D2CommonFieldTblsFreePair(tArgs.pFieldPair);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
		{
			tDamage = *ptDamage;
			SUnitDmgHold(ptGame, hUnit, tFind.phUnitsArray[i], &tDamage);
			SUnitDmgDeliver(ptGame, hUnit, tFind.phUnitsArray[i], 0);
		}
	}
	D2CommonUnitFindsFreeArray(&tFind);
}

void __fastcall SkillsAssReleaseDisc(GAME *ptGame, UNIT *hUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nRadius, int nLevel)
{
	MISSILECREATE tCreate;
	D2SEED *ptSeed;
	void *hRoom;
	int nRadiusSq;
	int nDiameter;
	int nDX;
	int nDY;
	int i;

	ptSeed = &hUnit->tSeed;
	hRoom = (void *)D2CommonUnitGetPathRoom(hUnit);
	D2CommonSeedSet(ptSeed, dwSeed);
	nRadiusSq = nRadius * nRadius;
	nDiameter = nRadius * 2;
	for (i = 0; i < (int)(sizeof(MISSILECREATE) / sizeof(DWORD)); i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 1;
	tCreate.hSource = hUnit;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	for (i = nRadiusSq; i > 0; i--)
	{
		nDX = nRadius - D2CommonSeedRand(ptSeed, nDiameter);
		nDY = nRadius - D2CommonSeedRand(ptSeed, nDiameter);
		if (nDX * nDX + nDY * nDY <= nRadiusSq)
		{
			tCreate.nX = nDX + nX;
			tCreate.nY = nDY + nY;
			if (D2CommonDungeonFindRoomGame(hRoom, tCreate.nX, tCreate.nY))
				MissilesCreate(ptGame, &tCreate);
		}
	}
}

void __fastcall SkillsAssMissileRing(GAME *ptGame, UNIT *hUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nLevel, int nStep)
{
	D2SEED *ptSeed = &hUnit->tSeed;
	int anCircleX[64] = {30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29};
	int anCircleY[64] = {0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2};
	MISSILECREATE tCreate;
	UNIT *hMissile;
	int i;

	D2CommonSeedSet(ptSeed, dwSeed);
	for (i = 0; i < (int)(sizeof(MISSILECREATE) / sizeof(DWORD)); i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 3;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.eMissile = nMissile;
	tCreate.nLevel = nLevel;
	if (nMissile != 568)
		tCreate.pfnModify = SkillsAssModifyPath;
	for (i = 0; i < 64; i += nStep)
	{
		tCreate.nDX = anCircleX[i];
		tCreate.nDY = anCircleY[i];
		tCreate.dwModifyArg = D2CommonSeedRand(ptSeed, 1000000);
		hMissile = MissilesCreate(ptGame, &tCreate);
		if (hMissile && nMissile == 568)
			D2CommonMissileSetScratchFirst(hMissile, D2CommonSkillsGetTypeParamTwo(280) + 1);
	}
}

void __fastcall SkillsAssModifyPath(UNIT *hMissile, DWORD dwSeed)
{
	int nRange;
	void *hPath;

	if (hMissile)
	{
		nRange = D2CommonMissileGetRange(hMissile);
		if (nRange >= 78)
		{
			nRange = 77;
			D2CommonMissileSetRange(hMissile, nRange);
			D2CommonMissileSetRangeLeft(hMissile, nRange);
		}
		hPath = hMissile->ptPath;
		D2CommonSeedSet(&hMissile->tSeed, dwSeed);
		D2CommonPathSetType(hPath, 10);
		D2CommonOrdinal10188((DWORD)hPath, (BYTE)nRange);
		D2CommonPathCompute(hPath, hMissile, 0);
	}
}

void __fastcall SkillsAssPhoenixRelease(GAME *ptGame, UNIT *hUnit, void *hList)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	UNIT *hMissile;
	DWORD dwSeed;
	int nCharges;
	int nLevel;
	int nCount;
	int nX;
	int nY;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	dwSeed = D2CommonSeedRand(&hUnit->tSeed, 1000000);
	nCharges = D2CommonStatsListGetValueA(hList, 320);
	nLevel = D2CommonSkillsCalcNodeLevel(hUnit, D2CommonSkillsFindByKeyAnyItem(hUnit, 280), 1);
	if (!hTarget || nLevel <= 0 || !nCharges)
		return;
	nX = D2CommonUnitGetX(hTarget);
	nY = D2CommonUnitGetY(hTarget);
	switch (nCharges)
	{
	case 1:
		SkillsCreateMissileAt(ptGame, hUnit, nLevel, 564, nX, nY);
		break;
	case 2:
		SkillsAssMissileRing(ptGame, hUnit, dwSeed, 568, nX, nY, nLevel, 16);
		break;
	case 3:
		nCount = D2CommonSkillsGetTypeParamFive(280);
		D2CommonSeedSet(&hUnit->tSeed, dwSeed);
		for (i = 0; i < (int)(sizeof(MISSILECREATE) / sizeof(DWORD)); i++)
			((DWORD *)&tCreate)[i] = 0;
		tCreate.dwFlags = 3;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.hSource = hUnit;
		tCreate.eMissile = 569;
		tCreate.nLevel = nLevel;
		for (i = nCount; i > 0; i--)
		{
			tCreate.nDX = D2CommonSeedRand(&hUnit->tSeed, 40) - 20;
			tCreate.nDY = D2CommonSeedRand(&hUnit->tSeed, 40) - 20;
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = 20;
			hMissile = MissilesCreate(ptGame, &tCreate);
			if (hMissile)
			{
				D2CommonMissileSetScratchFirst(hMissile, D2CommonSeedGetLow(&hUnit->tSeed));
				D2CommonMissileSetScratchSecond(hMissile, ((tCreate.nDY & 65535) << 16) + (tCreate.nDX & 65535));
			}
		}
		break;
	}
	SUnitMsgSkillEvent(hUnit, hTarget, 280, nLevel, dwSeed, 0, nCharges);
}

BOOL __fastcall SkillsAssChargeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return D2CommonUnitTestPositionClear(hUnit, hTarget, 0);
}

static __inline BOOL SkillsAssChargeUp(GAME *ptGame, UNIT *hUnit, int nState, int nStat)
{
	void *ptList;
	int nEnd;
	int nLength;
	int nCharges;
	int nNew;

	ptList = (void *)D2CommonStatsFindListByMask(hUnit, 16);
	nLength = D2CommonSkillsGetTypeParamThree(254);
	nEnd = ptGame->nFrame + nLength;
	if (!ptList)
	{
		ptList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 18, nEnd, hUnit->eType, hUnit->dwId);
		if (!ptList)
			return FALSE;
		D2CommonStatsSetListRemoveCallback(ptList, SkillsAssChargeEnd);
		D2CommonStatsUnitLinkList(hUnit, ptList);
	}
	D2CommonStatsSetListEndFrame(ptList, nEnd);
	EventAdd(ptGame, hUnit, 12, nEnd);
	nCharges = D2CommonStatsListGetValueA(ptList, nStat);
	nNew = nCharges + 1;
	if (nNew > 3)
		nNew = 3;
	if (nCharges != nNew)
	{
		D2CommonStatsListSetValueB(ptList, nStat, nNew);
		D2CommonStatsListAddValue(ptList, 325, D2CommonSkillsGetTypeParamFour(254));
		D2CommonStatsUnitSetActiveStateBit(hUnit, nState, 1);
		D2CommonStatsUnitSetActiveStateValue(hUnit, nState, 1);
	}
	return TRUE;
}

static __inline void SkillsAssAddCharge(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nStat, int nState)
{
	DAMAGE *ptHeld;

	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (ptHeld && (ptHeld->wFlags & 1))
		SkillsAssChargeUp(ptGame, hUnit, nState, nStat);
}

BOOL __fastcall SkillsAssTigerStrike(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		SkillsAssAddCharge(ptGame, hUnit, hTarget, 318, 122);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssCobraStrike(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		SkillsAssAddCharge(ptGame, hUnit, hTarget, 319, 123);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssPhoenixStrike(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		SkillsAssAddCharge(ptGame, hUnit, hTarget, 320, 124);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssChargeUpAt(GAME *ptGame, UNIT *hUnit, int nSkill, int nState, int nStat);
static __inline BOOL SkillsAssFinisher(GAME *ptGame, UNIT *hUnit, int nSkill, int nState, int nStat)
{
	UNIT *hTarget;
	DAMAGE *ptHeld;
	DAMAGE tDamage;
	int i;

	if ((hUnit->nSeqPos & ~255) < 2560)
	{
		hUnit->dwFlags0 &= ~64;
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
			if (ptHeld && (ptHeld->wFlags & 1))
				SkillsAssChargeUpAt(ptGame, hUnit, nSkill, nState, nStat);
			SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
			SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		}
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
				((DWORD *)&tDamage)[i] = 0;
			tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
			SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
			D2CommonUnitTestPositionClear(hUnit, hTarget, 0);
		}
	}
	else
	{
		hUnit->dwFlags0 |= 64;
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			SkillsAssAddCharge(ptGame, hUnit, hTarget, nStat, nState);
			SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
			SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsAssFistsOfFire(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsAssFinisher(ptGame, hUnit, 259, 125, 321);
}

BOOL __fastcall SkillsAssChargeUpAt(GAME *ptGame, UNIT *hUnit, int nSkill, int nState, int nStat)
{
	void *ptList;
	int nEnd;
	int nLength;
	int nCharges;
	int nNew;

	ptList = (void *)D2CommonStatsFindListByMask(hUnit, 16);
	nLength = D2CommonSkillsGetTypeParamThree(254);
	nEnd = ptGame->nFrame + nLength;
	if (!ptList)
	{
		ptList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 18, nEnd, hUnit->eType, hUnit->dwId);
		if (!ptList)
			return FALSE;
		D2CommonStatsSetListRemoveCallback(ptList, SkillsAssChargeEnd);
		D2CommonStatsUnitLinkList(hUnit, ptList);
	}
	D2CommonStatsSetListEndFrame(ptList, nEnd);
	EventAdd(ptGame, hUnit, 12, nEnd);
	nCharges = D2CommonStatsListGetValueA(ptList, nStat);
	nNew = nCharges + 1;
	if (nNew > 3)
		nNew = 3;
	if (nCharges != nNew)
	{
		D2CommonStatsListSetValueB(ptList, nStat, nNew);
		D2CommonStatsListAddValue(ptList, 325, D2CommonSkillsGetTypeParamFour(254));
		D2CommonStatsUnitSetActiveStateBit(hUnit, nState, 1);
		D2CommonStatsUnitSetActiveStateValue(hUnit, nState, 1);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssBladesOfIce(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsAssFinisher(ptGame, hUnit, 274, 126, 322);
}

BOOL __fastcall SkillsAssClawsOfThunder(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsAssFinisher(ptGame, hUnit, 269, 127, 323);
}

BOOL __fastcall SkillsAssBladeFuryStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *hSkill;

	hSkill = (void *)D2CommonSkillsFindByKeyAnyItem(hUnit, 266);
#line 1702
	D2ASSERT(hSkill);
	if (!D2CommonStatsGetState(hUnit, 12) && !SkillsSpendMana(hUnit, D2CommonSkillsGetTypeParamThree(266) << 8))
		return FALSE;
	D2CommonSkillsSetNodeScratchC(hSkill, 0);
	return SkillsSorInfernoStart(ptGame, hUnit, 266, nLevel, 506);
}

BOOL __fastcall SkillsAssBladeFury(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	void *hSkill;
	BOOL fResult;
	int nX;
	int nY;
	int nCount;
	int i;

	hSkill = (void *)D2CommonSkillsFindByKeyAnyItem(hUnit, 266);
	fResult = FALSE;
#line 1728
	D2ASSERT(hSkill);
	hUnit->dwFlags0 &= ~64;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nCount = D2CommonSkillsGetNodeScratchC(hSkill);
	if (!nCount)
	{
		for (i = 0; i < (int)(sizeof(MISSILECREATE) / sizeof(DWORD)); i++)
			((DWORD *)&tCreate)[i] = 0;
		tCreate.dwFlags = 32;
		tCreate.eMissile = 506;
		tCreate.hSource = hUnit;
		tCreate.hSpawnLocation = hUnit;
		tCreate.nLevel = nLevel;
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		fResult = TRUE;
		nCount = D2CommonSkillsGetTypeParamFour(266);
	}
	D2CommonSkillsSetNodeScratchC(hSkill, nCount - 1);
	if (D2CommonStatsGetState(hUnit, 12))
	{
		D2CommonUnitSetAnimSequencePos(hUnit, 11);
		hUnit->nAnimLength = 2048;
	}
	return fResult;
}

static __inline void SkillsAssKickHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	int nToHit;
	int i;

	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	nToHit = D2CommonStatsUnitGetValue(hUnit, 325) + D2CommonSkillsCalcToHitByLevel(nSkill, nLevel);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (tDamage.wFlags & 1)
		SkillsAssChargeBonus(hUnit, &tDamage);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
}

BOOL __fastcall SkillsAssDragonClawStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	SkillsAssKickHit(ptGame, hUnit, hTarget, 260, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonClaw(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	DAMAGE *ptHeld;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (!ptHeld)
		return FALSE;
	if ((hUnit->nSeqPos & ~255) < 2560)
	{
		SkillsAssChargeRelease(ptGame, hUnit, ptHeld);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		SkillsAssKickHit(ptGame, hUnit, hTarget, 260, nLevel);
		hUnit->dwFlags0 &= ~64;
	}
	else
	{
		hUnit->dwFlags0 |= 64;
		SkillsAssChargeRelease(ptGame, hUnit, ptHeld);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	}
	return TRUE;
}

static __inline void SkillsAssKickPhysical(UNIT *hUnit, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nMin;
	int nMax;
	int nPercent;
	int nRoll;
	int nRange;

	nPercent = ptDamage->dwDamagePercent;
	nMin = D2CommonSkillsCalcValueA(nSkill, hUnit, nLevel);
	nMax = D2CommonSkillsCalcValueB(nSkill, hUnit, nLevel);
	nMin += nMin * nPercent / 100;
	nMax += nMax * nPercent / 100;
	nRange = nMax - nMin;
	if (nRange)
		nRoll = (int)D2CommonSeedRand(&hUnit->tSeed, nRange);
	else
		nRoll = 0;
	ptDamage->nPhysicalDamage = nRoll + nMin;
	ptDamage->nPhysicalDamage <<= ((SKILLSTXT *)D2CommonDataTblsGetSkill(nSkill))->HitShift;
	ptDamage->dwFlags0 |= 2;
}

BOOL __fastcall SkillsAssDragonTailStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int nToHit;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	SkillsSetTempAttackRate(hUnit, D2CommonSkillsGetTypeParamFour(270));
	if (!hTarget)
		return FALSE;
	nToHit = D2CommonStatsUnitGetValue(hUnit, 325) + D2CommonSkillsCalcToHitByLevel(270, nLevel);
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (!(tDamage.wFlags & 1))
		return FALSE;
	SkillsAssChargeBonus(hUnit, &tDamage);
	SkillsAssKickPhysical(hUnit, &tDamage, 270, nLevel);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonTail(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	DAMAGE tDamage;
	DAMAGE tHeld;
	UNIT *hTarget;
	UNIT *hMissile;
	DAMAGE *ptHeld;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (!ptHeld)
		return FALSE;
	tHeld = *ptHeld;
	SkillsAssChargeRelease(ptGame, hUnit, ptHeld);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	if (SUnitIsDead(hUnit))
		return TRUE;
	for (i = 0; i < (int)(sizeof(MISSILECREATE) / sizeof(DWORD)); i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hTarget;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 533;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (!hMissile)
		return TRUE;
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	tDamage.nFireDamage = D2CommonSkillsCalcParamOneByLevel(270, nLevel) * tHeld.nPhysicalDamage / 100;
	tDamage.wFlags = 9;
	SUnitDmgSplash(ptGame, hMissile, D2CommonUnitGetX(hTarget), D2CommonUnitGetY(hTarget), D2CommonSkillsGetTypeParamThree(270), &tDamage, FALSE, FALSE, NULL, 0);
	MissModeCollide(ptGame, hMissile, NULL, FALSE);
	return TRUE;
}

static __inline void SkillsAssTalonKick(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, BOOL bLast)
{
	DAMAGE tDamage;
	int nToHit;
	int nPercent;
	WORD wHit;
	int i;

	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	nToHit = D2CommonStatsUnitGetValue(hUnit, 325) + D2CommonSkillsCalcToHitByLevel(255, nLevel);
	wHit = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	tDamage.wFlags = wHit;
	if (tDamage.wFlags & 1)
	{
		if (bLast)
			tDamage.wFlags |= 8;
		nPercent = D2CommonSkillsCalcParamOneByLevel(255, nLevel);
		tDamage.dwDamagePercent = nPercent;
		SkillsAssChargeBonus(hUnit, &tDamage);
		SkillsAssKickPhysical(hUnit, &tDamage, 270, nLevel);
	}
	tDamage.dwHitClass = 1;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
}

BOOL __fastcall SkillsAssDragonTalonStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	void *hSkill;
	int nKicks;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	if (!hTarget)
	{
		D2CommonSkillsSetNodeScratchC(hSkill, 0);
		return FALSE;
	}
	if (!D2CommonUnitTestPositionClear(hUnit, hTarget, 0))
		return FALSE;
	SkillsAssTalonKick(ptGame, hUnit, hTarget, nLevel, nLevel < 6);
	nKicks = 1;
	if (nLevel >= 6)
		nKicks = (nLevel >= 12) + 2;
	D2CommonSkillsSetNodeScratchC(hSkill, nKicks);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonTalon(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	void *hSkill;
	int nKicks;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	hSkill = (void *)D2CommonUnitGetSkillThirdCached(hUnit);
	nKicks = D2CommonSkillsGetNodeScratchC(hSkill);
	if (!hTarget)
		return FALSE;
	nKicks--;
	if (nKicks < 0)
		return FALSE;
	D2CommonSkillsSetNodeScratchC(hSkill, nKicks);
	SkillsAssChargeRelease(ptGame, hUnit, SUnitDmgFindHeld(hUnit, hTarget));
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	SkillsAssTalonKick(ptGame, hUnit, hTarget, nLevel, nKicks <= 0);
	if (nKicks)
	{
		hUnit->dwFlags0 &= ~64;
		SkillsSlowAnim(hUnit, 100);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssBladeShieldStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	void *hSkill;
	UNIT *hMissile;
	int nDuration;
	int i;

	hSkill = (void *)D2CommonSkillsFindByKeyAnyItem(hUnit, 277);
	nDuration = D2CommonSkillsCalcParamOneByLevel(277, nLevel);
	if (!hSkill)
		return FALSE;
	D2CommonSkillsSetNodeScratchC(hSkill, ptGame->nFrame + nDuration);
	D2CommonSkillsSetNodeScratchD(hSkill, 1);
	EventRemoveByType(ptGame, hUnit, 8);
	{
		int nX;
		int nY;

		if (SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		{
			for (i = 0; i < (int)(sizeof(MISSILECREATE) / sizeof(DWORD)); i++)
				((DWORD *)&tCreate)[i] = 0;
			tCreate.dwFlags = 32;
			tCreate.hSource = hUnit;
			tCreate.hSpawnLocation = hUnit;
			tCreate.nLevel = nLevel;
			tCreate.eMissile = 553;
			tCreate.nDX = nX;
			tCreate.nDY = nY;
			hMissile = MissilesCreate(ptGame, &tCreate);
			if (hMissile)
			{
				D2CommonMissileSetRange(hMissile, 0);
				D2CommonMissileSetScratchFirst(hMissile, D2CommonSkillsGetTypeParamThree(277));
				D2CommonMissileSetScratchSecond(hMissile, 0);
			}
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsAssBladeShield(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLFINDTARGET tTarget;
	UNITFINDDATA tFind;
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	void *hSkill;
	int nDelay;
	int nEnd;
	UNIT *hTarget;
	int nBonus;
	int nMin;
	int nMax;
	int i;

	hSkill = (void *)D2CommonSkillsFindByKeyAnyItem(hUnit, 277);
	nDelay = D2CommonSkillsGetTypeParamThree(277);
	if (!hSkill)
		return FALSE;
	if (!D2CommonStatsGetState(hUnit, 158))
		D2CommonStatsUnitSetActiveStateBit(hUnit, 158, 1);
	nEnd = D2CommonSkillsGetNodeScratchC(hSkill);
	if (ptGame->nFrame < nEnd)
		EventAdd(ptGame, hUnit, 8, ptGame->nFrame + nDelay);
	else
	{
		D2CommonStatsUnitSetActiveStateBit(hUnit, 158, 0);
		D2CommonSkillsSetNodeScratchD(hSkill, 0);
	}
	if (D2CommonDungeonRoomIsTown(D2CommonUnitGetPathRoom(hUnit)))
		return TRUE;
	ptSkill = (SKILLSTXT *)D2CommonDataTblsGetSkill(277);
	for (i = 0; i < (int)(sizeof(SKILLFINDTARGET) / sizeof(DWORD)); i++)
		((DWORD *)&tTarget)[i] = 0;
	tTarget.dwFlags = 11;
	tTarget.hUnit = hUnit;
	tTarget.nX = D2CommonUnitGetX(hUnit);
	tTarget.nY = D2CommonUnitGetY(hUnit);
	tTarget.nRange = D2CommonSkillsGetTypeParamFour(277);
	for (i = 0; i < (int)(sizeof(UNITFINDDATA) / sizeof(DWORD)); i++)
		((DWORD *)&tFind)[i] = 0;
	SkillsFindTargets(ptGame, &tTarget, &tFind);
	nBonus = D2CommonSkillsCalcLevDamage(ptSkill->nSkillId, nLevel);
	nMin = (ptSkill->MinDam + nBonus) << ptSkill->HitShift;
	nMax = (ptSkill->MaxDam + nBonus) << ptSkill->HitShift;
	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	tDamage.dwFlags0 = 2;
	tDamage.wFlags = 1;
	tDamage.nPhysicalDamage = D2CommonSeedRand(&hUnit->tSeed, nMax - nMin) + nMin;
	tDamage.dwHitClass = 3;
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		hTarget = tFind.phUnitsArray[i];
		if (SUnitIsHostile(ptGame, hUnit, hTarget))
		{
			SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
			SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		}
	}
	D2CommonUnitFindsFreeArray(&tFind);
	return TRUE;
}

static __inline void SkillsAssRemoveState(UNIT *hUnit, int nState)
{
	void *hList;

	hList = (void *)D2CommonStatsFindListByState(hUnit, nState);
	if (hList)
	{
		D2CommonStatsUnitUnlinkList(hUnit, hList);
		D2CommonStatsListFree(hList);
		D2CommonStatsUnitSetActiveStateBit(hUnit, nState, 0);
	}
}

BOOL __fastcall SkillsAssVenom(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	SKILLSTXT *ptSkill;
	void *hList;
	int i;

	SkillsAssRemoveState(hUnit, 157);
	SkillsAssRemoveState(hUnit, 159);
	SkillsAssRemoveState(hUnit, 31);
	ptSkill = (SKILLSTXT *)D2CommonDataTblsGetSkill(278);
#line 2295
	D2ASSERT(ptSkill);
	for (i = 0; i < (int)(sizeof(SKILLSTATE) / sizeof(DWORD)); i++)
		((DWORD *)&tState)[i] = 0;
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = 278;
	tState.nLevel = nLevel;
	tState.nDuration = D2CommonSkillsCalcParamOneByLevel(278, nLevel);
	tState.dwStatId = 57;
	tState.nStatValue = D2CommonSkillsCalcEMinByLevel(278, nLevel) << ptSkill->HitShift;
	tState.dwState = 31;
	hList = SkillsSetState(&tState);
	if (hList)
	{
		D2CommonStatsListSetValueB(hList, 58, D2CommonSkillsCalcEMaxByLevel(278, nLevel) << ptSkill->HitShift);
		D2CommonStatsListSetValueB(hList, 59, D2CommonSkillsCalcELenByLevel(278, nLevel));
	}
	return TRUE;
}

BOOL __fastcall SkillsAssFade(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	void *hList;
	int nResist;
	int i;

	nResist = D2CommonSkillsCalcCurveParamOne(nLevel, 267);
	SkillsAssRemoveState(hUnit, 157);
	SkillsAssRemoveState(hUnit, 159);
	SkillsAssRemoveState(hUnit, 31);
	for (i = 0; i < (int)(sizeof(SKILLSTATE) / sizeof(DWORD)); i++)
		((DWORD *)&tState)[i] = 0;
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = 267;
	tState.nLevel = nLevel;
	tState.nDuration = D2CommonSkillsCalcParamFiveByLevel(267, nLevel);
	tState.dwStatId = 39;
	tState.nStatValue = D2CommonSkillsCalcCurveParamOne(nLevel, 267);
	tState.dwState = 159;
	hList = SkillsSetState(&tState);
	if (hList)
	{
		D2CommonStatsListSetValueB(hList, 39, nResist);
		D2CommonStatsListSetValueB(hList, 41, nResist);
		D2CommonStatsListSetValueB(hList, 43, nResist);
		D2CommonStatsListSetValueB(hList, 45, nResist);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssWakeOfInferno(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	UNIT *hTrap;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	tTrap.dwClassId = 415;
	tTrap.eMod = 32;
	tTrap.eMode = 8;
	tTrap.nSkill = 311;
	tTrap.fAlly = TRUE;
	hTrap = NULL;
	return SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
}

BOOL __fastcall SkillsAssDeathSentry(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	UNIT *hTrap;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	tTrap.dwClassId = 416;
	tTrap.eMod = 32;
	tTrap.eMode = 8;
	tTrap.nSkill = 312;
	tTrap.fAlly = TRUE;
	hTrap = NULL;
	return SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
}

BOOL __fastcall SkillsAssShadowWarrior(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	const SKILLINITITEM *ptInitItem;
	UNIT *hPet;
	UNIT *hRight;
	UNIT *hLeft;
	void *ptInventory;
	int nItemLevel;
	int i;

	hUnit->dwFlags0 |= 64;
	for (i = 0; i < (int)(sizeof(SKILLSUMMON) / sizeof(DWORD)); i++)
		((DWORD *)&tSummon)[i] = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 417;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 1;
	tSummon.dwPetType = 16;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	if (nLevel > 1)
	{
		DWORD dwStats;
		int nCount;
		int nLifePct;
		int nValue1;
		int nValue2;
		int nLife;

		nCount = nLevel - 1;
		nLifePct = D2CommonSkillsGetTypeParamOne(268) * nCount;
		nValue1 = D2CommonSkillsGetTypeParamTwo(268) * nCount;
		nValue2 = D2CommonSkillsGetTypeParamThree(268) * nCount;
		nLife = D2CommonStatsUnitCalcMaxHp(hPet);
		nLife += nLife * nLifePct / 100;
		D2CommonStatsUnitSetValue(hPet, 7, nLife);
		D2CommonStatsUnitSetValue(hPet, 6, nLife);
		dwStats = D2CommonStatsAllocList(ptGame->pMemPool, 0, 0, hPet->eType, hPet->dwId);
		if (dwStats)
		{
			D2CommonStatsUnitLinkList(hPet, dwStats);
			D2CommonStatsListSetValueB(dwStats, 119, nValue1);
			D2CommonStatsListSetValueB(dwStats, 171, nValue2);
			MonsterUniqueAddMod(ptGame, hPet, 42, TRUE);
		}
	}
	nItemLevel = D2CommonSkillsGetTypeParamSix(268) * (nLevel + 1) + 5;
	if (nItemLevel > 99)
		nItemLevel = 99;
	for (i = 0; i < 2; i++)
	{
		ptInitItem = &sgatShadowWarriorItems[i];
#line 2419
		D2ASSERT(ptInitItem);
		MonsterAddInitItem(ptGame, hPet, ptInitItem, nItemLevel, 4);
	}
	ptInventory = hUnit->ptInventory;
	hRight = (UNIT *)D2CommonINVENTORYGetLocSlot(ptInventory, 3);
	hLeft = (UNIT *)D2CommonINVENTORYGetLocSlot(ptInventory, 1);
	if (hRight)
	{
		SKILLINITITEM tItem;

		tItem.bLocation = 3;
		tItem.dwCode = D2CommonITEMSGetTypeCode(hRight);
		MonsterAddInitItem(ptGame, hPet, &tItem, nItemLevel, 4);
	}
	if (hLeft)
	{
		SKILLINITITEM tItem;

		tItem.bLocation = 1;
		tItem.dwCode = D2CommonITEMSGetTypeCode(hLeft);
		MonsterAddInitItem(ptGame, hPet, &tItem, nItemLevel, 4);
	}
	EventRemoveByType(ptGame, hPet, 2);
	EventAdd(ptGame, hPet, 2, ptGame->nFrame + 20);
	D2CommonStatsUnitSetActiveStateBit(hPet, 119, 1);
	D2CommonUnitSetLinkedUnit(hPet, hUnit);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsAssShadowMaster(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	const SKILLINITITEM *ptInitItem;
	UNIT *hPet;
	UNIT *hRight;
	UNIT *hLeft;
	void *ptInventory;
	int nItemLevel;
	int nItems;
	int nQuality;
	int i;

	hUnit->dwFlags0 |= 64;
	for (i = 0; i < (int)(sizeof(SKILLSUMMON) / sizeof(DWORD)); i++)
		((DWORD *)&tSummon)[i] = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 418;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 1;
	tSummon.dwPetType = 16;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	if (nLevel > 1)
	{
		DWORD dwStats;
		int nCount;
		int nLifePct;
		int nValue;
		int nResist;
		int nLife;

		nCount = nLevel - 1;
		nLifePct = D2CommonSkillsGetTypeParamOne(279) * nCount;
		nValue = D2CommonSkillsGetTypeParamTwo(279) * nCount;
		nResist = D2CommonSkillsCalcCurveParamThree(nCount, 279);
		nLife = D2CommonStatsUnitCalcMaxHp(hPet);
		nLife += nLife * nLifePct / 100;
		D2CommonStatsUnitSetValue(hPet, 7, nLife);
		D2CommonStatsUnitSetValue(hPet, 6, nLife);
		dwStats = D2CommonStatsAllocList(ptGame->pMemPool, 0, 0, hPet->eType, hPet->dwId);
		if (dwStats)
		{
			D2CommonStatsUnitLinkList(hPet, dwStats);
			D2CommonStatsListSetValueB(dwStats, 119, nValue);
			D2CommonStatsListSetValueB(dwStats, 39, nResist);
			D2CommonStatsListSetValueB(dwStats, 41, nResist);
			D2CommonStatsListSetValueB(dwStats, 43, nResist);
			D2CommonStatsListSetValueB(dwStats, 45, nResist);
			MonsterUniqueAddMod(ptGame, hPet, 42, TRUE);
		}
	}
	nItems = 2;
	if (nLevel > 16)
		nItems = 6;
	else if (nLevel > 12)
		nItems = 5;
	else if (nLevel > 8)
		nItems = 4;
	else if (nLevel > 4)
		nItems = 3;
	nQuality = 3;
	if (nLevel > 10)
		nQuality = 6;
	else if (nLevel > 5)
		nQuality = 4;
	nItemLevel = D2CommonSkillsGetTypeParamSix(279) * (nLevel + 1) + 15;
	if (nItemLevel > 99)
		nItemLevel = 99;
	for (i = 0; i < nItems; i++)
	{
		ptInitItem = &sgatShadowMasterItems[i][D2CommonSeedRand(&hPet->tSeed, 3)];
#line 2584
		D2ASSERT(ptInitItem);
		MonsterAddInitItem(ptGame, hPet, ptInitItem, nItemLevel, nQuality);
	}
	ptInventory = hUnit->ptInventory;
	hRight = (UNIT *)D2CommonINVENTORYGetLocSlot(ptInventory, 3);
	hLeft = (UNIT *)D2CommonINVENTORYGetLocSlot(ptInventory, 1);
	if (hRight)
	{
		SKILLINITITEM tItem;

		tItem.bLocation = 3;
		tItem.dwCode = D2CommonITEMSGetTypeCode(hRight);
		MonsterAddInitItem(ptGame, hPet, &tItem, nItemLevel, nQuality);
	}
	if (hLeft)
	{
		SKILLINITITEM tItem;

		tItem.bLocation = 1;
		tItem.dwCode = D2CommonITEMSGetTypeCode(hLeft);
		MonsterAddInitItem(ptGame, hPet, &tItem, nItemLevel, nQuality);
	}
	EventRemoveByType(ptGame, hPet, 2);
	EventAdd(ptGame, hPet, 2, ptGame->nFrame + 20);
	D2CommonStatsUnitSetActiveStateBit(hPet, 119, 1);
	D2CommonUnitSetLinkedUnit(hPet, hUnit);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsAssBurstOfSpeed(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	void *hList;
	int i;

	SkillsAssRemoveState(hUnit, 157);
	SkillsAssRemoveState(hUnit, 159);
	SkillsAssRemoveState(hUnit, 31);
	for (i = 0; i < (int)(sizeof(SKILLSTATE) / sizeof(DWORD)); i++)
		((DWORD *)&tState)[i] = 0;
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = 258;
	tState.nLevel = nLevel;
	tState.nDuration = D2CommonSkillsCalcParamFiveByLevel(258, nLevel);
	tState.dwStatId = 67;
	tState.nStatValue = D2CommonSkillsCalcCurveParamOne(nLevel, 258);
	tState.dwState = 157;
	hList = SkillsSetState(&tState);
	if (hList)
		D2CommonStatsListSetValueA(hList, 68, D2CommonSkillsCalcCurveParamThree(nLevel, 258));
	return TRUE;
}

BOOL __fastcall SkillsAssHasTarget(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SUnitGetTarget(ptGame, hUnit) != NULL;
}

static __inline void SkillsAssFlightKick(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	DAMAGE tDamage;
	int nToHit;
	int i;

	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	nToHit = D2CommonStatsUnitGetValue(hUnit, 325) + D2CommonSkillsCalcToHitByLevel(275, nLevel);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwDamagePercent = D2CommonSkillsCalcParamOneByLevel(275, nLevel);
		SkillsAssChargeBonus(hUnit, &tDamage);
		SkillsAssKickPhysical(hUnit, &tDamage, 275, nLevel);
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
}

static __inline void *SkillsAssFlightRoom(GAME *ptGame, UNIT *hUnit, UNIT **phTarget)
{
	*phTarget = SUnitGetTarget(ptGame, hUnit);
	return (void *)D2CommonUnitGetPathRoom(hUnit);
}

BOOL __fastcall SkillsAssDragonFlight(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	void *hRoom;
	DAMAGE *ptDamage;
	int nX;
	int nY;

	hRoom = SkillsAssFlightRoom(ptGame, hUnit, &hTarget);
	if (!hTarget)
		return FALSE;
	if ((hUnit->nSeqPos & ~255) < 3072)
	{
		if (!hRoom)
			return FALSE;
		hUnit->dwFlags0 &= ~64;
		SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
		if (D2CommonDungeonRoomGetLevelId(hRoom) == 73 && D2CommonUnitTestLineBlockedToPoint(hUnit, nX, nY, 2052))
			return FALSE;
		SUnitMoveToRoom(ptGame, hUnit, NULL, nX, nY, FALSE, FALSE);
		return TRUE;
	}
	SkillsAssFlightKick(ptGame, hUnit, hTarget, nLevel);
	ptDamage = SUnitDmgFindHeld(hUnit, hTarget);
	SkillsAssChargeRelease(ptGame, hUnit, ptDamage);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	return TRUE;
}

static SKILLCHART sgptSkillChart[NUM_ASSASSIN_SKILLS] =
	{
		{NULL, SkillsThrowMissile385, SKILLCHART_NOMISSILE},
		{NULL, NULL, SKILLCHART_NOMISSILE},
		{SkillsAssHammerStart, SkillsAssPsychicHammer, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssTigerStrike, SKILLCHART_NOMISSILE},
		{SkillsAssDragonTalonStart, SkillsAssDragonTalon, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssFanVolley, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssBladeSentinel, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssBurstOfSpeed, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssFistsOfFire, SKILLCHART_NOMISSILE},
		{SkillsAssDragonClawStart, SkillsAssDragonClaw, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssChargedBoltSentry, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssWakeOfFire, SKILLCHART_NOMISSILE},
		{NULL, NULL, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssCloakOfShadows, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssCobraStrike, SKILLCHART_NOMISSILE},
		{SkillsAssBladeFuryStart, SkillsAssBladeFury, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssFade, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssShadowWarrior, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssClawsOfThunder, SKILLCHART_NOMISSILE},
		{SkillsAssDragonTailStart, SkillsAssDragonTail, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssLightningSentry, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssWakeOfInferno, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssMindBlast, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssBladesOfIce, SKILLCHART_NOMISSILE},
		{SkillsAssHasTarget, SkillsAssDragonFlight, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssDeathSentry, SKILLCHART_NOMISSILE},
		{SkillsAssBladeShieldStart, SkillsAssBladeShield, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssVenom, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssShadowMaster, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssPhoenixStrike, SKILLCHART_NOMISSILE},
};
BOOL __fastcall SkillsAssStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
#line 2916
	D2ASSERT(nSkillId >= SKILL_ASSASSIN_START);
#line 2917
	D2ASSERT(nSkillId - SKILL_ASSASSIN_START < NUM_ASSASSIN_SKILLS);
	if (hUnit->eType == UNIT_MONSTER)
		MonsterEvalSetDamage(hUnit, 4);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_ASSASSIN_START].pfnStart)
	{
		if (sgptSkillChart[nSkillId - SKILL_ASSASSIN_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(ptGame, hUnit);
		else
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SkillsAssUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
	MISSILESTXT *ptStats;
	int nAssassinSkillId;

	nAssassinSkillId = nSkillId - SKILL_ASSASSIN_START;
#line 2949
	D2ASSERT(nAssassinSkillId >= 0);
#line 2950
	D2ASSERT(nAssassinSkillId < NUM_ASSASSIN_SKILLS);
	if (sgptSkillChart[nAssassinSkillId].pfnUse)
	{
		hUnit->dwFlags0 |= 64;
		if (sgptSkillChart[nAssassinSkillId].pfnUse(ptGame, hUnit, nLevel))
		{
			if (!sgptSkillChart[nAssassinSkillId].pfnStart)
				SkillsUseMana(ptGame, hUnit);
		}
		else
			return FALSE;
	}
	if (sgptSkillChart[nAssassinSkillId].nMissile != SKILLCHART_NOMISSILE)
	{
		ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(sgptSkillChart[nAssassinSkillId].nMissile);
#line 2968
		D2ASSERT(ptStats);
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nAssassinSkillId].nMissile, hUnit, nLevel, 0, 0, 0, 0, ptStats->Qty);
		if (!sgptSkillChart[nAssassinSkillId].pfnStart)
			SkillsUseMana(ptGame, hUnit);
	}
	return TRUE;
}
