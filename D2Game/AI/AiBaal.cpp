/* The statement logic of the weights of the choice, AiBaalCommand and AiBaalMakeCopy follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\Ai\\AiBaal.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Targets.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterRead.h"
#include "../MONSTER/MonsterUnique.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../PLAYER/Player.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "AiGeneral.h"
#include "AiTatics.h"
#include "AiThink.h"
#include "AiUtil.h"

typedef BOOL(__fastcall *PFNAICULL)(UNIT *hUnit, UNIT *hTarget);
static UNIT *__fastcall AiBaalFindFoe(GAME *ptGame, UNIT *hUnit, int *pnBest, int *pnCount, AICOMMAND *ptCommand, PFNAICULL pfnCull);
static int __fastcall AiBaalCalcFoeScore(UNIT *hUnit, UNIT *hOther, AICOMMAND *ptCommand);
BOOL __fastcall AiBaalFoeInRange(UNIT *hBaal, UNIT *hTarget);
static int __fastcall AiBaalRollCommand(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, UNIT *hTarget, int nBest, int nCount, AICOMMAND *ptCommand);
BOOL __fastcall AiBaalHasSlowSkill(UNIT *hUnit);
static __inline int __fastcall AiBaalPickWeight(int *pnWeights, int nWeights, UNIT *hUnit);
static __inline int __fastcall AiBaalRollLine(GAME *ptGame, AIGENERAL *ptAi, UNIT *hUnit, UNIT *hTarget, int nCount, BOOL fFar, BOOL fVeryFar, BOOL fPortalNear, int nBest);
void __fastcall AiBaalCommand(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, UNIT *hTarget, int nCommand, AICOMMAND *ptCommand);

void __fastcall AiBaalCountMinion(UNIT *hMinion, DWORD dwSkip, DWORD dwCount)
{
	if (hMinion == *(UNIT **)dwSkip)
		return;
	if (UnitGetMode(hMinion) && UnitGetMode(hMinion) != MONMODE_DEAD)
		++*(int *)dwCount;
}

void __fastcall AiThinkBaalOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	DWORD dwX;
	DWORD dwY;
	AICOMMAND tCommand;

	ptAi = ptParms->ptAi;
	dwY = 0;
	dwX = 0;
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (ptCommand)
	{
		dwX = ptCommand->nArg1;
		dwY = ptCommand->nArg2;
	}
	if (StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
	AiThinkSet(ptGame, hUnit, ptParms->ptAi, ptAi->nThinkKind);
	if (!AiFindCommand(hUnit, 10, FALSE) && dwX && dwY)
	{
		tCommand.nCommand = 10;
		tCommand.nArg1 = dwX;
		tCommand.nArg2 = dwY;
		AiPushCommand(ptGame, hUnit, &tCommand);
	}
	AiStand(ptGame, hUnit, 1);
}

void __fastcall AiThinkBaal(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nBest;
	int nCount;
	UNIT *hTarget;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	AIGENERAL *ptAi;
	int nCommand;

	nBest = 0;
	nCount = 0;
	hTarget = AiBaalFindFoe(ptGame, hUnit, &nBest, &nCount, NULL, AiBaalFoeInRange);
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (ptCommand == NULL)
	{
		tCommand.nCommand = 10;
		tCommand.nArg1 = UnitReadX(hUnit);
		tCommand.nArg2 = UnitReadY(hUnit);
		AiPushCommand(ptGame, hUnit, &tCommand);
		ptCommand = AiFindCommand(hUnit, 10, FALSE);
	}
	ptAi = ptParms->ptAi;
	nCommand = AiBaalRollCommand(ptGame, hUnit, ptAi, hTarget, nBest, nCount, ptCommand);
	AiBaalCommand(ptGame, hUnit, ptAi, hTarget, nCommand, ptCommand);
	AiThinkIn(ptGame, hUnit, 25);
}

static UNIT *__fastcall AiBaalFindFoe(GAME *ptGame, UNIT *hUnit, int *pnBest, int *pnCount, AICOMMAND *ptCommand, PFNAICULL pfnCull)
{
	TARGET *ptTargetNode;
	TARGET **pptList;
	UNIT *hOther;
	UNIT *hBest;
	int nBest;
	int nCount;
	UNIT *hBest2;
	int nBest2;
	int nX;
	int nY;
	int nScore;
	int i;
	BYTE bAct;
	void *ptPath;

#line 158
	D2ASSERT(pfnCull);
	hBest = NULL;
	nBest = 0;
	nCount = 0;
	pptList = ptGame->aptTargetList;
	ptTargetNode = *pptList;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	bAct = hUnit->bAct;
	for (i = 0; i < 8; ptTargetNode = *++pptList, i++)
	{
		if (ptTargetNode == NULL)
			continue;
		hOther = ptTargetNode->hUnit;
#line 179
		D2ASSERT(UnitGetType (ptTargetNode->hUnit) == UNIT_PLAYER);
		if (!pfnCull(hUnit, hOther))
			continue;
		if (hOther && UnitGetMode(hOther) != PLRMODE_DEAD && UnitGetMode(hOther) != PLRMODE_DEATH)
			nScore = AiBaalCalcFoeScore(hUnit, hOther, ptCommand);
		else
			nScore = 0;
		for (;;)
		{
			if (nBest < nScore)
			{
				nBest = nScore;
				hBest = hOther;
			}
			nCount++;
			ptTargetNode = ptTargetNode->ptNext;
			if (ptTargetNode == NULL)
				break;
			hOther = ptTargetNode->hUnit;
			nScore = AiBaalCalcFoeScore(hUnit, hOther, ptCommand);
		}
	}
	for (; ptTargetNode; ptTargetNode = ptTargetNode->ptNext)
	{
		hOther = ptTargetNode->hUnit;
		if (bAct != hOther->bAct)
			continue;
		nScore = AiBaalCalcFoeScore(hUnit, hOther, ptCommand);
		if (nBest < nScore)
		{
			nBest = nScore;
			hBest = hOther;
		}
		nCount++;
	}
	ptTargetNode = pptList[1];
	hBest2 = NULL;
	nBest2 = 0;
	for (; ptTargetNode; ptTargetNode = ptTargetNode->ptNext)
	{
		hOther = ptTargetNode->hUnit;
		if (bAct != hOther->bAct)
			continue;
		nScore = AiBaalCalcFoeScore(hUnit, hOther, ptCommand);
		if (nBest2 < nScore)
		{
			nBest2 = nScore;
			hBest2 = hOther;
		}
	}
	if (hBest2)
	{
		if (AiThinkUnitPointDistance(hBest2, nX, nY) < 5 && !UnitTestPositionClear(hUnit, hBest, 0))
		{
			ptPath = hUnit->ptPath;
			PathSetTarget(ptPath, hBest);
			PathSetType(ptPath, 2);
			PathCompute(ptPath, hUnit, 0);
			if (!PathGetStepCount(ptPath))
			{
				hBest = hBest2;
				nBest = nBest2;
			}
		}
	}
	*pnCount = nCount;
	*pnBest = nBest;
	return hBest;
}

static int __fastcall AiBaalCalcFoeScore(UNIT *hUnit, UNIT *hOther, AICOMMAND *ptCommand)
{
	BOOL bReach;
	int nPlace;
	int nDamageResist;
	int nFireResist;
	int nLightResist;
	int nMagicResist;
	int nColdResist;
	int nDefence;
	int nMaxDamage;
	int nMaxFire;
	int nMaxLight;
	int nMaxMagic;
	int nMaxCold;
	int nAttack;
	int nState;
	int nLow;
	void *hSkill;
	int nLevelL;
	int nLevelR;
	int nRankL;
	int nRankR;
	int nSkills;
	int nLine;
	MONSTATS *ptStats;
	int nScore;

	bReach = UnitTestPositionClear(hUnit, hOther, 0);
	nPlace = 0;
	if (ptCommand && AiThinkEdgeDistance(hUnit, ptCommand->nArg1, ptCommand->nArg2) > 75 && AiThinkEdgeDistance(hOther, ptCommand->nArg1, ptCommand->nArg2) < 75)
		nPlace = 100;
	nDamageResist = StatsUnitGetValue(hOther, STATS_DAMAGERESIST, 0);
	nFireResist = StatsUnitGetValue(hOther, STATS_FIRERESIST, 0);
	nLightResist = StatsUnitGetValue(hOther, STATS_LIGHTRESIST, 0);
	nMagicResist = StatsUnitGetValue(hOther, STATS_MAGICRESIST, 0);
	nColdResist = StatsUnitGetValue(hOther, STATS_COLDRESIST, 0);
	nDefence = (nColdResist + (nDamageResist + nMagicResist * 2) * 4 + nLightResist + nFireResist) / 15;
	nMaxDamage = StatsUnitGetValue(hOther, STATS_MAXDAMAGE, 0);
	nMaxFire = StatsUnitGetValue(hOther, STATS_FIREMAXDAM, 0);
	nMaxLight = StatsUnitGetValue(hOther, STATS_LIGHTMAXDAM, 0);
	nMaxMagic = StatsUnitGetValue(hOther, STATS_MAGICMAXDAM, 0);
	nMaxCold = StatsUnitGetValue(hOther, STATS_COLDMAXDAM, 0);
	nAttack = ((StatsUnitGetValue(hOther, STATS_POISONMAXDAM, 0) >> 8) + nMaxCold + nMaxMagic + nMaxLight + nMaxFire + nMaxDamage) / 2;
	if (StatsGetState(hOther, STATE_COLD))
		nState = 100;
	else
		nState = 0;
	if (UnitCalcLifePercent(hOther) < 20)
		nLow = 100;
	else
		nLow = 0;
	nLevelL = 0;
	nLevelR = 0;
	nRankL = 0;
	nRankR = 0;
	hSkill = UnitGetLeftSkill(hOther);
	if (hSkill)
	{
		nLevelL = SkillsCalcNodeLevel(hOther, hSkill, 1);
		nRankL = (SkillsGetRec(SkillsGetNodeType(hSkill, D2_THIS_FILE, 117)))->AttackRank;
	}
	hSkill = UnitGetRightSkill(hOther);
	if (hSkill)
	{
		nLevelR = SkillsCalcNodeLevel(hOther, hSkill, 1);
		nRankR = (SkillsGetRec(SkillsGetNodeType(hSkill, D2_THIS_FILE, 123)))->AttackRank;
	}
	nSkills = (nRankR * nLevelR + nRankL * nLevelL) / 4;
	nLine = 0;
	if (bReach)
		nLine = 100;
	else if (UnitLineClear(hUnit, hOther))
		nLine = 75;
	if (UnitGetType(hOther) == UNIT_MONSTER)
	{
		ptStats = MonStatsGetRec(UnitGetClass(hOther));
		if (ptStats == NULL)
			return 0;
		if (ptStats->threat <= 1)
			return 0;
	}
	nScore = ((nPlace + nLine) * 5 + nDefence + (nSkills + nState * 2 + nAttack) * 2 + nLow * 3) / 22;
	if (!nScore)
		nScore = 1;
	return nScore;
}

BOOL __fastcall AiBaalFoeInRange(UNIT *hBaal, UNIT *hTarget)
{
#line 285
	D2ASSERT(hBaal);
	D2ASSERT(hTarget);
	if (hBaal->bAct != hTarget->bAct)
		return FALSE;
	return (DWORD)AiThinkUnitPointDistance(hTarget, UnitReadX(hBaal), UnitReadY(hBaal)) < 55;
}

static __inline int AiBaalRollReach(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, BOOL fLine)
{
	int anWeight[16] = { 0, 50, 0, 0, 0, 0, 0, 0, 20, 30, 150, 10, 10, 70, 40, 0 };

	if (ptGame->bDifficultyLevel == 0)
	{
		anWeight[1] = 75;
		anWeight[13] = 45;
	}
	if (UnitCalcLifePercent(hTarget) < 33)
		anWeight[10] += 50;
	anWeight[1] += 100 - UnitCalcLifePercent(hUnit);
	if (StatsGetState(hTarget, STATE_COLD))
	{
		anWeight[8] = 0;
		anWeight[13] = 0;
		anWeight[11] = 0;
	}
	if (!fLine)
	{
		anWeight[11] = 0;
		anWeight[13] = 0;
		anWeight[12] = 0;
	}
	return AiBaalPickWeight(anWeight, 16, hUnit);
}

static __inline int AiBaalRollHidden(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nCount, BOOL fFar, BOOL fVeryFar)
{
	int anWeight[16] = { 0, 100, 20, 20, 20, 0, 20, 0, 80, 70, 0, 0, 0, 0, 0, 0 };

	if (ptGame->bDifficultyLevel == 0)
		anWeight[1] = 125;
	if (nCount < 2)
	{
		anWeight[2] = 45;
		anWeight[10] = 25;
	}
	anWeight[1] += 100 - UnitCalcLifePercent(hUnit);
	if (AiBaalHasSlowSkill(hTarget) && !fFar)
	{
		anWeight[13] += 50;
		anWeight[14] += 50;
	}
	else if (fFar)
	{
		anWeight[2] = 0;
		anWeight[6] = 0;
		anWeight[3] += 15;
		anWeight[13] += 25;
		anWeight[11] += 25;
	}
	if (fVeryFar)
		anWeight[5] += 60;
	return AiBaalPickWeight(anWeight, 16, hUnit);
}

static int __fastcall AiBaalRollCommand(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, UNIT *hTarget, int nBest, int nCount, AICOMMAND *ptCommand)
{
	int dwPortalId;
	UNIT *hPortal;
	BOOL fPortalNear;
	BOOL fFar;
	BOOL fVeryFar;
	int nDist;
	BOOL fReach;
	BOOL fLine;

	if (ptAi->anParam[0])
		return ptAi->anParam[0];
	if (hTarget == NULL)
	{
		if (CollisnTestPatternAny(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 2, 64))
			return 4;
		return SeedRoll(&hUnit->tSeed, 100) < 8 ? 9 : 1;
	}
	if (ptGame == NULL)
		ptGame = SUnitGetGame(hUnit);
	fPortalNear = FALSE;
	if (UnitGetType(hTarget) == UNIT_PLAYER)
	{
		dwPortalId = PlayerGetPortalId(hTarget);
		hPortal = SUnitFind(ptGame, UNIT_OBJECT, dwPortalId);
		if (hPortal && DungeonRoomGetLevelId(UnitGetPathRoom(hPortal)) == 132 && (ptCommand == NULL || UnitUtilGetDistance(hPortal, ptCommand->nArg1, ptCommand->nArg2) < 75))
			fPortalNear = TRUE;
	}
	fFar = FALSE;
	fVeryFar = FALSE;
	if (ptCommand)
	{
		nDist = AiThinkEdgeDistance(hTarget, ptCommand->nArg1, ptCommand->nArg2);
		if (nDist > 75)
			fFar = TRUE;
		if (nDist > 100)
			fVeryFar = TRUE;
	}
	fReach = UnitTestPositionClear(hUnit, hTarget, 0);
	fLine = UnitLineClear(hUnit, hTarget);
	if (fReach)
		return AiBaalRollReach(ptGame, hUnit, hTarget, fLine);

	if (fLine)
		return AiBaalRollLine(ptGame, ptAi, hUnit, hTarget, nCount, fFar, fVeryFar, fPortalNear, nBest);
	return AiBaalRollHidden(ptGame, hUnit, hTarget, nCount, fFar, fVeryFar);

}

static __inline BOOL AiBaalIsSlowSkill(UNIT *hUnit, void *hSkill)
{
	DWORD dwSkill;

	if (hSkill == NULL)
		return FALSE;
	dwSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, 305);
	if (dwSkill == 59 || dwSkill == 56)
		return TRUE;
	if (dwSkill == 51 && SkillsCalcNodeLevel(hUnit, hSkill, 1) > 3)
		return TRUE;
	if (dwSkill == 27 && SkillsCalcNodeLevel(hUnit, hSkill, 1) > 7)
		return TRUE;
	return FALSE;
}

BOOL __fastcall AiBaalHasSlowSkill(UNIT *hUnit)
{
	void *hSkill;
	BOOL fSlow;

	hSkill = UnitGetRightSkill(hUnit);
	fSlow = AiBaalIsSlowSkill(hUnit, hSkill);
	if (!fSlow)
	{
		hSkill = UnitGetLeftSkill(hUnit);
		fSlow = AiBaalIsSlowSkill(hUnit, hSkill);
	}
	return fSlow;
}

static __inline int __fastcall AiBaalPickWeight(int *pnWeights, int nWeights, UNIT *hUnit)
{
	int nTotal;
	int nPick;
	int *pnWeight;
	int i;

	pnWeight = pnWeights;
	nTotal = 0;
	for (i = 0; i < nWeights; i++)
		nTotal += *pnWeight++;
	nPick = SeedRoll(&hUnit->tSeed, nTotal);
	nTotal = 0;
	for (pnWeight = pnWeights, i = 0; i < nWeights; pnWeight++, i++)
	{
		nTotal += *pnWeight;
		if (nPick < nTotal)
			return i;
	}
	return 1;
}

static __inline int __fastcall AiBaalRollLine(GAME *ptGame, AIGENERAL *ptAi, UNIT *hUnit, UNIT *hTarget, int nCount, BOOL fFar, BOOL fVeryFar, BOOL fPortalNear, int nBest)
{
	int anWeight[16] = { 0, 100, 5, 5, 5, 0, 5, 0, 40, 40, 0, 70, 80, 60, 20, 0 };
	int nDist;
	BOOL fSlow;
	MONSTERSCALE tScale;

	if (ptGame->bDifficultyLevel == 0)
	{
		anWeight[1] = 125;
		anWeight[13] = 40;
	}
	anWeight[15] = (2 - ptAi->anParam[1]) * 10;
	if (anWeight[15] < 0)
		anWeight[15] = 0;
	nDist = AiThinkDistance(hUnit, hTarget);
	if (nDist > 35)
	{
		anWeight[6] += 10;
		anWeight[13] = 0;
	}
	anWeight[1] += 100 - UnitCalcLifePercent(hUnit);
	if (nDist > 25)
	{
		anWeight[14] += 10;
		anWeight[11] = 0;
	}
	if (nCount < 2)
		anWeight[11] -= 10;
	if (nCount > 3)
		anWeight[13] += 25;
	if (nBest > 60)
		anWeight[8] += 30;
	MonsterGetScale(ptGame, &tScale, UnitGetPathRoom(hUnit), hUnit);
	if (nCount < 2 && tScale.nDifficulty < 2)
		anWeight[8] = 0;
	fSlow = AiBaalHasSlowSkill(hTarget);
	if (fSlow && !fFar)
	{
		anWeight[6] += 30;
		anWeight[11] += 10;
		anWeight[14] += 15;
	}
	else if (fSlow || fFar)
	{
		anWeight[2] = 0;
		anWeight[3] += 20;
		anWeight[6] += 25;
		anWeight[14] += 35;
	}
	if (fVeryFar)
		anWeight[5] = 60;
	if (fPortalNear)
		anWeight[7] = 0;
	return AiBaalPickWeight(anWeight, 16, hUnit);
}

static __inline void AiBaalMakeCopy(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi)
{
	int nX;
	int nY;
	int nNewX;
	int nNewY;
	UNIT *hSkip;
	int nMinions;
	UNIT *hOwner;
	int nClass;
	int nMode;
	UNIT *hFoe;
	D2SEED *ptSeed;
	GAMEROOM *hRoom;
	UNIT *hCopy;

	nMinions = 0;
	hSkip = hUnit;
	AiForEachMinion(hUnit, (DWORD)&hSkip, (DWORD)&nMinions, AiBaalCountMinion);
	if (nMinions)
		return;
	hOwner = SUnitGetOwner(ptGame, hUnit);
	if (hOwner && !SUnitIsDead(hOwner))
		return;
	nClass = MonStatsCheckClass(570);
	nMode = 1;
	MonsterGetSpecialPosition(hUnit, &nClass, &nNewX, &nNewY, &nMode, ptGame->bDifficultyLevel, NULL);
	hFoe = SUnitGetTarget(ptGame, hUnit);
	nX = hFoe ? UnitReadX(hFoe) : UnitReadX(hUnit);
	if (hFoe)
		nY = UnitReadY(hFoe);
	else
		nY = UnitReadY(hUnit);
	ptSeed = &hUnit->tSeed;
	nNewX = SeedRoll(ptSeed, 24) + nX - 12;
	nNewY = SeedRoll(ptSeed, 24) + nY - 12;
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nNewX, nNewY);
	if (hRoom == NULL)
		return;
	RoomFindAt(UnitGetPathRoom(hUnit), nNewX, nNewY);
	hCopy = MonsterSpawn(ptGame, hRoom, nNewX, nNewY, nClass, nMode, -1, 0);
	if (hCopy)
	{
		hCopy->dwFlags0 |= 67108864;
		MonsterSetUnitFlags(hCopy, 131072, TRUE);
		AiThinkIn(ptGame, hCopy, 15);
		AiSetOwner(ptGame, hUnit, UnitGetId(hUnit), UnitGetType(hUnit), TRUE, FALSE);
		AiAddMinion(ptGame, hUnit, hCopy);
		AiSetOwner(ptGame, hCopy, UnitGetId(hUnit), UnitGetType(hUnit), TRUE, FALSE);
		StatsUnitSetValue(hCopy, STATS_MAXHP, StatsUnitCalcMaxHp(hUnit) / 3, 0);
		StatsUnitSetValue(hCopy, STATS_HITPOINTS, StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) / 3, 0);
		StatsUnitSetValue(hCopy, STATS_HPREGEN, 0, 0);
		UnitSetLinkedUnit(hCopy, hUnit);
		UnitSetLinkedUnit(hUnit, hCopy);
		SUnitSetEvent(hUnit, 16, NULL);
		ptAi->anParam[1]++;
	}
}

void __fastcall AiBaalCommand(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, UNIT *hTarget, int nCommand, AICOMMAND *ptCommand)
{
	MONSTATS *ptStats;
	int nDelay;

	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptStats == NULL)
		return;
	switch (nCommand)
	{
	case 5:
		if (ptCommand == NULL)
			break;
		AiWalkToPoint(ptGame, hUnit, ptCommand->nArg1, ptCommand->nArg2);
		return;
	case 4:
		AiStepAside(ptGame, hUnit, 16);
		return;
	case 3:
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, TRUE);
		return;
	case 2:
	case 6:
		AiWalkToDistance(ptGame, hUnit, hTarget, 12, 0);
		return;
	case 9:
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL2, SKILL_BAAL_TENTACLE, hTarget, 0, 0);
		return;
	case 11:
		SkillsSetSkillLevel(hUnit, SKILL_BAAL_NOVA, 1, 0, D2_THIS_FILE, 827);
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL3, SKILL_BAAL_NOVA, hTarget, 0, 0);
		return;
	case 13:
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_BAAL_COLD_MISSILES, hTarget, 0, 0);
		return;
	case 10:
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	case 12:
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_BAAL_INFERNO, hTarget, 0, 0);
		return;
	case 8:
		if (hTarget == NULL)
		{
			AiBaalCommand(ptGame, hUnit, ptAi, hTarget, 0, ptCommand);
			return;
		}
		if (ptStats->Skill[5] > 0)
		{
			if (StatsUnitCalcMaxHp(hTarget) > StatsUnitCalcMaxMana(hTarget) || UnitGetType(hTarget) != UNIT_PLAYER)
			{
				AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[5], ptStats->Skill[5], hTarget, 0, 0);
				return;
			}
		}
		if (ptStats->Skill[6] > 0 && UnitGetType(hTarget) == UNIT_PLAYER)
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[6], ptStats->Skill[6], hTarget, 0, 0);
		return;
	case 14:
	{
		int nX;
		int nY;
		int nTargetX;
		int nTargetY;
		int nDist;
		int nNewX;
		int nNewY;

		if (hTarget == NULL)
		{
			AiBaalCommand(ptGame, hUnit, ptAi, hTarget, 0, ptCommand);
			return;
		}
		nX = UnitReadX(hUnit);
		nY = UnitReadY(hUnit);
		nTargetX = UnitReadX(hTarget);
		nTargetY = UnitReadY(hTarget);
		nDist = UnitGetProximityMetric(hUnit, hTarget);
		if (!nDist)
			nDist = 1;
		nNewX = (nX - nTargetX) * 25 / nDist + nX;
		nNewY = (nY - nTargetY) * 25 / nDist + nY;
		if (MonsterFindSpawnPoint(ptGame, UnitGetPathRoom(hUnit), NULL, UnitGetClass(hUnit), &nNewX, &nNewY, FALSE))
		{
			AiUseSkillInMode(ptGame, hUnit, ptStats->Skmode[4], ptStats->Skill[4], NULL, nNewX, nNewY);
			return;
		}
		AiBaalCommand(ptGame, hUnit, ptAi, hTarget, 0, ptCommand);
		return;
	}
	case 15:
		AiBaalMakeCopy(ptGame, hUnit, ptAi);
		AiStand(ptGame, hUnit, 5);
		return;
	case 1:
		nDelay = 35;
		switch (ptGame->bDifficultyLevel)
		{
		case 1:
			nDelay = 15;
			break;
		case 2:
			nDelay = 5;
			break;
		}
		AiStand(ptGame, hUnit, nDelay);
		return;
	}
	AiStand(ptGame, hUnit, 5);
}

void __fastcall AiThinkRow263(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hOwner;
	int nBest;
	int nCount;
	UNIT *hTarget;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	AIGENERAL *ptAi;
	int nCommand;

	hOwner = AiGetOwner(hUnit);
	if (hOwner && SUnitIsDead(hOwner))
	{
		SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	hOwner = SUnitGetOwner(ptGame, hUnit);
	if (hOwner == NULL || SUnitIsDead(hOwner))
	{
		SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	nBest = 0;
	nCount = 0;
	hTarget = AiBaalFindFoe(ptGame, hUnit, &nBest, &nCount, NULL, AiBaalFoeInRange);
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (ptCommand == NULL)
	{
		tCommand.nCommand = 10;
		tCommand.nArg1 = UnitReadX(hUnit);
		tCommand.nArg2 = UnitReadY(hUnit);
		AiPushCommand(ptGame, hUnit, &tCommand);
		ptCommand = AiFindCommand(hUnit, 10, FALSE);
	}
	ptAi = ptParms->ptAi;
	nCommand = AiBaalRollCommand(ptGame, hUnit, ptAi, hTarget, nBest, nCount, ptCommand);
	if (nCommand == 7 || nCommand == 9 || nCommand == 14 || nCommand == 15)
		nCommand = 2;
	if (hTarget)
	{
		AiBaalCommand(ptGame, hUnit, ptAi, hTarget, nCommand, ptCommand);
		AiThinkIn(ptGame, hUnit, 25);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiThinkBaalThroneInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
}
