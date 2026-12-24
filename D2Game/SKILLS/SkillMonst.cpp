/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkillMonst.cpp"

#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../UnitRead.h"
#include "../AI/AiGeneral.h"
#include "../GAME/Event.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterMsg.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkillBar.h"
#include "SkillMonst.h"
#include "SkillNec.h"
#include "Skills.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterSpawn.h"

#define PATHTYPE_WANDER			10

struct SKILLCURSE;
struct MONSTERCURSE
{
	GAME *ptGame;
	UNIT *hUnit;
	BOOL fChangeAi;
	BOOL fAnimRate;
	int nSkill;
	int nLevel;
	int nDuration;
	int anStats[6];
	int anValues[6];
	int nState;
	int anEvents[3];
	int anFunctions[3];
};

static const BYTE gabStepBehind[8] = { 10, 8, 22, 20, 18, 16, 14, 12 };
static const BYTE gaabSpray[8][9] = {
	{ 27, 14, 15, 3, 99, 7, 21, 22, 31 },
	{ 26, 12, 13, 2, 99, 6, 19, 20, 30 },
	{ 25, 10, 11, 1, 99, 5, 17, 18, 29 },
	{ 24, 8, 9, 0, 99, 4, 15, 16, 28 },
	{ 31, 22, 23, 7, 99, 3, 13, 14, 27 },
	{ 30, 20, 7, 6, 99, 2, 1, 12, 26 },
	{ 29, 18, 19, 5, 99, 1, 9, 10, 25 },
	{ 28, 16, 17, 4, 99, 0, 23, 8, 24 } };
static const BYTE gabStepSpray[8] = { 29, 28, 27, 26, 25, 24, 31, 30 };
static const int ganRingX[16] = { 0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1 };
static const int ganRingY[16] = { 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2 };
static const int ganCurses[6] = { 66, 72, 76, 82, 87, 91 };
extern const int gnMonCurses = sizeof(ganCurses) / sizeof(ganCurses[0]);

static __inline void SkillsMonstSetHit(SKILLSTXT *ptSkill, DAMAGE *ptDamage)
{
	ptDamage->wFlags |= ptSkill->ResultFlags;
	ptDamage->dwFlags0 |= ptSkill->HitFlags;
	if (ptSkill->HitClass)
		ptDamage->dwHitClass = ptSkill->HitClass;
}

BOOL __fastcall SkillsFireHitStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (hUnit == NULL || UnitGetType(hUnit) != UNIT_PLAYER)
	{
		DAMAGE tDamage;

	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
	if (tDamage.wFlags & 1)
	{
		SkillsMonstSetHit(ptSkill, &tDamage);
		MonsterEvalSetDamage(hUnit, MONMODE_SKILL1);
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	return TRUE;
	}
	return SkillsBarStrikeStart(ptGame, hUnit, nSkill, nLevel);
}

BOOL __fastcall SkillsFireHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	SUnitDmgFreeHold(ptGame, hUnit, hTarget);
	return SkillsStartSkill(ptGame, hUnit, nSkill, nLevel, FALSE);
}

BOOL __fastcall SkillsMaggotEggStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UnitClearFlag0(hUnit, 14);
	PathReplaceCollisionMask(hUnit, 1);
	return TRUE;
}

BOOL __fastcall SkillsMaggotEgg(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hPet;
	int nMode;
	int nClass;
	int nPets;
	int nMade;
	int nRadius;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 1, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return FALSE;
	if (!UnitGetSkillThirdCached(hUnit))
		return FALSE;
	hUnit->nSeqRate = 0;
	nPets = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nPets > 0)
	{
		nMade = 0;
		hPet = MonsterSpawnNear(ptGame, hUnit, nClass, nMode, -1, 0);
		if (hPet)
		{
			nMade = 1;
			hPet->dwFlags0 |= UNITFLAG0_NOEXP;
		}
		nRadius = 1;
		for (i = 0; nMade < nPets; i++)
		{
			if (nRadius >= 5 || i >= nPets * 2)
				break;
			hPet = MonsterSpawnNear(ptGame, hUnit, nClass, MONMODE_SKILL1, nRadius, 0);
			if (hPet)
			{
				hPet->dwFlags0 |= UNITFLAG0_NOEXP;
				nMade++;
			}
			else
				nRadius++;
		}
	}
	SUnitDmgKill(ptGame, hUnit, hUnit, TRUE);
	return TRUE;
}

BOOL __fastcall SkillsShamanFire(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;
	int nRunIndex;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	MonsterTblsGetRun(UnitGetClass(hUnit), NULL, &nRunIndex);
	nMissile += nRunIndex;
	if (nMissile >= 0 && nMissile < sgptDataTables->nNumMissiles)
	{
		SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsMagottUpStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	if (!SUnitMoveToRoom(ptGame, hUnit, UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), FALSE, FALSE))
		return FALSE;
	hUnit->dwFlags0 |= 14;
	CollisnSetPattern(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 1, 0x1000);
	return TRUE;
}

BOOL __fastcall SkillsMagottDownStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UnitClearFlag0(hUnit, 14);
	CollisnClearPattern(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 5, 0x1000);
	return TRUE;
}

BOOL __fastcall SkillsMagottDown(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nFrame;
	DWORD dwFrames;
	int nPercent;
	int nLife;
	int nMaxLife;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	SkillsSetDone(hUnit);
	UnitGetAnimFrameAndCount(hUnit, (DWORD *)&nFrame, &dwFrames);
	if (nFrame <= 0)
		hUnit->nSeqRate = 0;
	nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nPercent > 0)
	{
		nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
		nMaxLife = StatsUnitCalcMaxHp(hUnit);
		nLife += UnitCalcPercent(nLife, nPercent, 100);
		if (nLife >= nMaxLife)
			nLife = nMaxLife;
		StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLife, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsMagottLay(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	GAMEROOM *hRoom;
	UNIT *hTarget;
	UNIT *hEgg;
	int nMode;
	int nClass;
	int nOffsetX;
	int nOffsetY;
	int nX;
	int nY;
	BYTE bDir;

	if (!SkillsGetRec(nSkill))
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 1, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	bDir = UnitSetPositionExtra(hUnit, UnitReadX(hTarget), UnitReadY(hTarget));
	bDir = (BYTE)(MonsterRegionLookupTableB(bDir) % 8);
	MonsterRegionGetOffsetPair(gabStepBehind[bDir], &nOffsetX, &nOffsetY);
	nX = UnitReadX(hUnit) + nOffsetX;
	nY = UnitReadY(hUnit) + nOffsetY;
	hUnit->bAnimEvent = 0;
	hRoom = UnitGetPathRoom(hUnit);
	hEgg = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, nMode, -1, 0);
	if (hEgg == NULL)
		return FALSE;
	hEgg->dwFlags0 |= UNITFLAG0_NOEXP;
	return TRUE;
}

BOOL __fastcall SkillsAndrialSprayStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hTarget;
	void *hSkill;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, UnitReadX(hTarget));
	SkillsSetNodeScratchD(hSkill, UnitReadY(hTarget));
	return TRUE;
}

BOOL __fastcall SkillsAndrialSpray(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	void *hSkill;
	int nMissile;
	int nX;
	int nY;
	int nOffsetX;
	int nOffsetY;
	DWORD dwFrame;
	DWORD dwFrames;
	BYTE bDir;
	BYTE bStep;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	if (!nX || !nY)
	{
		if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
			return FALSE;
	}
	bDir = UnitSetPositionExtra(hUnit, nX, nY);
	bDir = MonsterRegionLookupTableB(bDir) & 7;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	MonsterRegionGetOffsetPair(gabStepSpray[bDir], &nOffsetX, &nOffsetY);
	nX += nOffsetX;
	nY += nOffsetY;
	UnitGetAnimFrameAndCount(hUnit, &dwFrame, &dwFrames);
	dwFrame -= 4;
	dwFrame = D2Min(D2Max(dwFrame, 0), 8);
	bStep = gaabSpray[bDir][dwFrame];
	if (bStep != 99)
	{
		MonsterRegionGetOffsetPair(bStep, &nOffsetX, &nOffsetY);
		nX += nOffsetX;
		nY += nOffsetY;
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.nDX = nX;
	tCreate.dwFlags = 32;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nDY = nY;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	MissilesCreate(ptGame, &tCreate);
	return TRUE;
}

BOOL __fastcall SkillsJumpStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	UNIT *hTarget;
	GAMEROOM *hRoom;
	int nX;
	int nY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	if (hUnit->ptPath == NULL)
		return FALSE;
	if (StatsGetState(hUnit, STATE_FREEZE))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
	{
		nX = PathGetTargetX(hUnit->ptPath);
		nY = PathGetTargetY(hUnit->ptPath);
		SkillsSetNodeScratchF(hSkill, -1);
	}
	else
	{
		nX = UnitReadX(hTarget);
		nY = UnitReadY(hTarget);
		nX = nX * 2 - UnitReadX(hUnit);
		nY = nY * 2 - UnitReadY(hUnit);
	}
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	if (hRoom == NULL)
		return FALSE;
	if (hTarget)
	{
		DAMAGE tDamage;

		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
		if (tDamage.wFlags & 1)
		{
			SkillsMonstSetHit(ptSkill, &tDamage);
			tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
			SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		}
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
		SkillsSetNodeScratchE(hSkill, UnitGetType(hTarget));
		SkillsSetNodeScratchF(hSkill, UnitGetId(hTarget));
	}
	else
		SkillsSetNodeScratchF(hSkill, -1);
	CollisnSetPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(hUnit), 256);
	SUnitSetStateEndLinked(hUnit, TRUE);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	SkillsSetNodeFlags(hSkill, 128);
	return TRUE;
}

static __inline int MonStatsCheckClass(int nClass)
{
	return nClass >= 0 && nClass < sgptDataTables->nMonsterStats ? nClass : -1;
}

static __inline BOOL SkillsMonstIsLeaper(UNIT *hUnit)
{
	return hUnit->eType == UNIT_MONSTER && MonStatsCheckClass(MonStatsGetBaseClass(UnitGetClass(hUnit))) == MONSTER_SANDLEAPER;
}

BOOL __fastcall SkillsJump(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *hSkill;
	void *hPath;
	DWORD dwFlags;
	UNIT *hTarget;
	int nX;
	int nY;
	int nFrame;

	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	hPath = hUnit->ptPath;
	if (hPath == NULL)
		return FALSE;
	EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
	if (hUnit->bAnimEvent == 2)
	{
		hUnit->bAnimEvent = 0;
		hTarget = SUnitFind(ptGame, SkillsGetNodeScratchE(hSkill), SkillsGetNodeScratchF(hSkill));
		if (hTarget)
		{
			SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
			return TRUE;
		}
		return TRUE;
	}
	dwFlags = SkillsGetNodeFlags(hSkill);
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	if (dwFlags & 256)
	{
		if (UnitReadX(hUnit) == nX && UnitReadY(hUnit) == nY)
		{
			SkillsSetNodeFlags(hSkill, 0);
			SUnitSetStateEndLinked(hUnit, FALSE);
			CollisnClearPattern(UnitGetPathRoom(hUnit), nX, nY, PathGetCollisionPatternByUnit(hUnit), 256);
			PathSetCollisionMask(hPath, 256);
			PathSetCollisionTestMask(hPath, 0x3c01);
			PathSetType(hPath, 101);
			if (SkillsMonstIsLeaper(hUnit))
			{
				hTarget = SUnitFind(ptGame, SkillsGetNodeScratchE(hSkill), SkillsGetNodeScratchF(hSkill));
				if (hTarget)
				{
					SkillsSetNodeFlags(hSkill, 1);
					UnitSetAnimSequencePos(hUnit, 12);
					hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
					StepSnapToSquare(hPath);
					PathSetDistMax(hPath, 5);
					PathSetStopDistance(hPath, 1);
					PathSetTarget(hPath, NULL);
					nX = nX * 3 - UnitReadX(hTarget) * 2;
					nY = nY * 3 - UnitReadY(hTarget) * 2;
					PathSetTargetCoord(hPath, nX, nY);
					PathSetType(hPath, 8);
					PathSetSquareCountdown(hPath, 5);
					PathCompute(hPath, hUnit, FALSE);
				}
			}
			return TRUE;
		}
		nFrame = 0;
		if (SkillsMonstIsLeaper(hUnit))
			nFrame = 8;
		UnitSetAnimSequencePos(hUnit, nFrame);
		hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
		return TRUE;
	}
	if (dwFlags & 128)
	{
		SkillsSetNodeFlags(hSkill, 257);
		PathSetCollisionTestMask(hPath, 0);
		PathSetCollisionMask(hPath, 0);
		PathSetTargetCoord(hPath, nX, nY);
		PathSetType(hPath, 9);
#line 642
		PathSetVelocity(hPath, SkillsGetWalkVelocity(hUnit), D2_THIS_FILE, __LINE__);
		PathCompute(hPath, hUnit, FALSE);
		return TRUE;
	}
	SkillsSetNodeFlags(hSkill, 0);
	return TRUE;
}

BOOL __fastcall SkillsSwarmMoveStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *hPath;
	void *hSkill;

	if (!SUnitGetTarget(ptGame, hUnit))
		return FALSE;
	hPath = hUnit->ptPath;
	if (hPath == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	PathSetDistMax(hPath, 5);
	PathSetType(hPath, 2);
	PathCompute(hPath, hUnit, FALSE);
	if (!PathGetStepCount(hPath))
	{
		PathSetType(hPath, 1);
		PathCompute(hPath, hUnit, FALSE);
		if (!PathGetStepCount(hPath))
			return FALSE;
	}
	SkillsSetNodeFlags(hSkill, 1);
	return TRUE;
}

BOOL __fastcall SkillsSwarmMove(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	if (SkillsGetNodeFlags(hSkill) & 2)
	{
		SkillsSetNodeFlags(hSkill, 0);
		UnitSetAnimSequencePos(hUnit, SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel));
	}
	else
		UnitSetAnimSequencePos(hUnit, SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel));
	return TRUE;
}

BOOL __fastcall SkillsNestStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *hSkill;
	GAMEROOM *hRoom;
	int nClass;
	int nMode;
	int nX;
	int nY;

	if (!SkillsGetRec(nSkill))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 1, nSkill, nLevel, &nMode, &nX, &nY);
	if (nClass < 0)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, nClass);
	SkillsSetNodeScratchD(hSkill, nX);
	SkillsSetNodeScratchE(hSkill, nY);
	SkillsSetNodeScratchF(hSkill, nMode);
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	CollisnSetPattern(hRoom, nX, nY, 1, 256);
	SUnitSetStateEndLinked(hUnit, TRUE);
	EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
	return TRUE;
}

BOOL __fastcall SkillsNest(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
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
	EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
	SUnitSetStateEndLinked(hUnit, FALSE);
	nClass = SkillsGetNodeScratchC(hSkill);
	nX = SkillsGetNodeScratchD(hSkill);
	nY = SkillsGetNodeScratchE(hSkill);
	nMode = SkillsGetNodeScratchF(hSkill);
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	if (hRoom == NULL || !nX || !nY)
		return FALSE;
	CollisnClearPattern(hRoom, nX, nY, 1, 256);
	hPet = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, nMode, 1, 0);
	if (hPet == NULL)
		return FALSE;
	hPet->dwFlags0 |= UNITFLAG0_NOEXP | UNITFLAG0_NOTREASURE;
	if (ptSkill->sumoverlay >= 0 && ptSkill->sumoverlay < sgptDataTables->nNumOverlays)
		UnitAddAnimOverlay(hPet, ptSkill->sumoverlay, 0);
	return TRUE;
}

BOOL __fastcall SkillsQuickStrikeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	return TRUE;
}

BOOL __fastcall SkillsQuickStrike(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	SUnitDmgFreeHold(ptGame, hUnit, hTarget);
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0)
	{
		if (UnitGetType(hUnit) == UNIT_MONSTER)
			nMissile = MonsterRegionGetMissileField(hUnit, 1);
		if (nMissile < 0)
			return FALSE;
	}
	if (nMissile < sgptDataTables->nNumMissiles)
	{
		SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, TRUE);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsGargoyleTrap(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nMissile;
	int nTargetX;
	int nTargetY;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nDeltaX;
	int nDeltaY;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	nTargetX = UnitReadX(hTarget);
	nTargetY = UnitReadY(hTarget);
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	nDX = nTargetX;
	nDY = nTargetY;
	i = 4;
	if (D2Abs(nTargetX - nX) < D2Abs(nTargetY - nY))
	{
		nDX = nX;
		do
		{
			if (nDX > nTargetX)
				nDX--;
			else if (nDX < nTargetX)
				nDX++;
		} while (--i > 0);
	}
	else
	{
		nDY = nY;
		do
		{
			if (nDY > nTargetY)
				nDY--;
			else if (nDY < nTargetY)
				nDY++;
		} while (--i > 0);
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = hUnit;
	nDeltaX = nDX - nX;
	nDeltaY = nDY - nY;
	tCreate.nX = nX + nDeltaX / 6 - 1;
	tCreate.nDY = nDeltaY;
	tCreate.nY = nY + nDeltaY / 6 - 1;
	tCreate.nSkill = nSkill;
	tCreate.dwFlags = 3;
	tCreate.nDX = nDeltaX;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	MissilesCreate(ptGame, &tCreate);
	return TRUE;
}

BOOL __fastcall SkillsSubmergeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UnitClearFlag0(hUnit, 14);
	return TRUE;
}

BOOL __fastcall SkillsSubmerge(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	int nFrame;
	DWORD dwFrames;

	UnitGetAnimFrameAndCount(hUnit, (DWORD *)&nFrame, &dwFrames);
	hUnit->bAnimEvent = 0;
	if (nFrame <= 0)
		hUnit->nSeqRate = 0;
	return TRUE;
}

BOOL __fastcall SkillsEmergeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UnitSetFlag0(hUnit, 14);
	return TRUE;
}

BOOL __fastcall SkillsFetishInfernoStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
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
	nFrames = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	if (nFrames < 1)
		nFrames = 1;
	SkillsSetNodeScratchC(hSkill, ptGame->nFrame + nFrames);
	if (!StatsGetState(hUnit, STATE_INFERNO))
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 1);
	return TRUE;
}

void __fastcall SkillsMonstInfernoAnim(SKILLSTXT *ptSkill, UNIT *hUnit)
{
	MONSTATS2TXT *ptRec;
	int nClass;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		nClass = UnitGetClass(hUnit);
		ptRec = MonStats2GetRec(nClass);
		if (ptRec == NULL)
			return;
		if (ptSkill->monanim == MONMODE_SEQUENCE)
		{
			UnitSetAnimSequencePos(hUnit, ptRec->InfernoAnim - 1);
			hUnit->nAnimLength = (ptRec->InfernoAnim + 1) << 8;
			return;
		}
		hUnit->nAnimPos = ptRec->InfernoAnim << 8;
		return;
	}
	UnitSetAnimSequencePos(hUnit, 8);
	hUnit->nAnimLength = 5 << 8;
}

static __inline BOOL SkillsMonstInfernoEnd(GAME *ptGame, UNIT *hUnit)
{
	MONSTATS2TXT *ptRec;
	int nFrames;
	int nEnd;
	int nClass;

	nFrames = 11;
	if (hUnit != NULL && UnitGetType(hUnit) == UNIT_MONSTER)
	{
		nClass = UnitGetClass(hUnit);
		ptRec = MonStats2GetRec(nClass);
		if (ptRec != NULL)
			nFrames = ptRec->InfernoLen;
	}
	EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
	nEnd = ptGame->nFrame + nFrames;
	EventAdd(ptGame, hUnit, EVENT_MODEEND, nEnd, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsMonstInfernoFlame(UNIT *hUnit, UNIT *hMissile, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	MISSILESTXT *ptMissile;
	int nFrames;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	ptMissile = hMissile ? MissilesGetRec(UnitGetClass(hMissile)) : NULL;
	if (ptMissile == NULL)
		return FALSE;
	nFrames = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nFrames <= 0)
		nFrames = ptMissile->Param[1] + nLevel - 1;
	nFrames = D2Clamp(nFrames, 1, 255);
	PathSetDistMax(hMissile->ptPath, nFrames);
	UnitSetMissileAnimRate(hMissile, (ptMissile->AnimLen << 8) / nFrames);
	MissileSetRange(hMissile, nFrames);
	MissileSetRangeLeft(hMissile, nFrames);
	return TRUE;
}

BOOL __fastcall SkillsFetishInferno(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	MISSILESTXT *ptMissile;
	void *hSkill;
	UNIT *hMissile;
	int nMissile;
	int nNext;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	ptMissile = sgptDataTables->ptMissilesTxt + nMissile;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 37;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit);
	tCreate.nY = UnitReadY(hUnit);
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.nVelocity = ptMissile->VelLev * nLevel / 8 + ptMissile->Vel;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreate.nDX, &tCreate.nDY))
	{
		SkillsMonstInfernoEnd(ptGame, hUnit);
		return FALSE;
	}
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile == NULL)
	{
		SkillsMonstInfernoEnd(ptGame, hUnit);
		return FALSE;
	}
	SkillsMonstInfernoFlame(hUnit, hMissile, nSkill, nLevel);
	SkillsMonstInfernoAnim(ptSkill, hUnit);
	if (ptGame->nFrame < SkillsGetNodeScratchC(hSkill) && StatsGetState(hUnit, STATE_INFERNO))
	{
		nNext = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel);
		nNext = D2Max(1, nNext);
		EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
		EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
		EventAdd(ptGame, hUnit, EVENT_MODEFRAME, ptGame->nFrame + nNext, 0, 0);
	}
	else
		SkillsMonstInfernoEnd(ptGame, hUnit);
	return TRUE;
}

BOOL __fastcall SkillsDiabLight(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	MISSILESTXT *ptMissile;
	void *hSkill;
	UNIT *hMissile;
	int nMissile;
	int nNext;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	ptMissile = sgptDataTables->ptMissilesTxt + nMissile;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 37;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit);
	tCreate.nY = UnitReadY(hUnit);
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.nVelocity = ptMissile->VelLev * nLevel / 8 + ptMissile->Vel;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreate.nDX, &tCreate.nDY))
	{
		SkillsMonstInfernoEnd(ptGame, hUnit);
		return FALSE;
	}
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile == NULL)
	{
		SkillsMonstInfernoEnd(ptGame, hUnit);
		return FALSE;
	}
	SkillsMonstInfernoFlame(hUnit, hMissile, nSkill, nLevel);
	SkillsMonstInfernoAnim(ptSkill, hUnit);
	if (ptGame->nFrame < SkillsGetNodeScratchC(hSkill) && StatsGetState(hUnit, STATE_INFERNO))
	{
		nNext = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel);
		nNext = D2Max(1, nNext);
		EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
		EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
		EventAdd(ptGame, hUnit, EVENT_MODEFRAME, ptGame->nFrame + nNext, 0, 0);
	}
	else
		SkillsMonstInfernoEnd(ptGame, hUnit);
	return TRUE;
}

BOOL __fastcall SkillsZakarumHeal(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nMost;
	int nLeast;
	int nPercent;
	int nMaxLife;
	int nLife;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SkillsSetDone(hUnit);
	nMost = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	nMost = D2Min(D2Max(nMost, 0), 100);
	nLeast = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	nLeast = D2Min(max(nLeast, 0), nMost);
	nPercent = SeedRoll(&hUnit->tSeed, nMost - nLeast) + nLeast;
	nMaxLife = StatsUnitCalcMaxHp(hTarget);
	nLife = StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0);
	nLife += UnitCalcPercent(nMaxLife, nPercent, 100);
	nLife = D2Min(max(nLife, 1), nMaxLife);
	StatsUnitSetValue(hTarget, STATS_HITPOINTS, nLife, 0);
	return TRUE;
}

BOOL __fastcall SkillsMonstRevive(GAME *ptGame, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	int nLife;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	nLife = StatsUnitGetValue(hUnit, STATS_MAXHP, 0);
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLife, 0);
	UnitSetFlag0(hUnit, 14);
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		hUnit->dwFlags0 |= UNITFLAG0_NOEXP | UNITFLAG0_NOTREASURE;
		MonsterRestartAi(ptGame, hUnit);
		MonsterRegionRemoveKilled(ptGame->aptMonRegions, hUnit);
		QuestsAttachLevelQuest(ptGame, hUnit, hRoom, FALSE);
		PathSetCollisionMask(hUnit->ptPath, 256);
		PathResetCollisionPattern(hUnit);
		CollisnSetPattern(hRoom, UnitReadX(hUnit), UnitReadY(hUnit), PathGetCollisionPatternByUnit(hUnit), 256);
	}
	else
	{
		PathSetCollisionMask(hUnit->ptPath, 128);
		PathResetCollisionPattern(hUnit);
		CollisnSetPattern(hRoom, UnitReadX(hUnit), UnitReadY(hUnit), PathGetCollisionPatternByUnit(hUnit), 128);
	}
	return TRUE;
}

BOOL __fastcall SkillsResurrect(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MONMODECHANGE tReq;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	GAMEROOM *hRoom;
	int eMode;
	int nX;
	int nY;
	int nPattern;
	DWORD eType;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SkillsSetDone(hUnit);
	if (!MonsterUnitTestFieldC(hTarget) || StatsUnitTestStateGroupB(hTarget))
		return FALSE;
	nX = UnitReadX(hTarget);
	nY = UnitReadY(hTarget);
	eType = UnitGetType(hTarget);
	hRoom = UnitGetPathRoom(hTarget);
	if (hRoom == NULL)
		return FALSE;
	nPattern = PathGetCollisionPatternByUnit(hTarget);
	if (!CollisnTestPatternAny(hRoom, nX, nY, nPattern, eType != UNIT_PLAYER ? 0x3c01 : 0x1c09))
	{
		PathSetTarget(hUnit->ptPath, hTarget);
		SkillsMonstRevive(ptGame, hTarget);
		if (UnitGetType(hTarget) == UNIT_MONSTER)
		{
			eMode = MonsterGetSpawnMode(hTarget, TRUE);
			MonsterModeInit(hTarget, eMode, &tReq);
			MonsterGetSpawnMode(hTarget, TRUE);
			MonsterModeSet(ptGame, &tReq, eMode != MONMODE_SEQUENCE);
		}
		if (ptSkill->srvoverlay >= 0 && ptSkill->srvoverlay < sgptDataTables->nNumOverlays)
			UnitAddAnimOverlay(hTarget, ptSkill->srvoverlay, 0);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsMonTeleport(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	GAMEROOM *hRoom;
	UNIT *hOwner;
	int nX;
	int nY;

	nX = PathGetTargetX(hUnit->ptPath);
	nY = PathGetTargetY(hUnit->ptPath);
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	if (hRoom == NULL)
	{
		hOwner = AiGetOwner(hUnit);
		if (hOwner)
			hRoom = UnitGetPathRoom(hOwner);
	}
	if (!SUnitMoveToRoom(ptGame, hUnit, hRoom, nX, nY, FALSE, FALSE))
		return FALSE;
	UnitRoomAddToChangedList(hUnit);
	hUnit->dwFlags |= 0x10000;
	return TRUE;
}

BOOL __fastcall SkillsPrimePoisonNova(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	MISSILESTXT *ptMissile;
	int nMissile;
	int nEvery;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	ptMissile = MissilesGetRec(nMissile);
	if (ptMissile)
	{
		SkillsSetDone(hUnit);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 31;
		tCreate.hSource = hUnit;
		tCreate.hSpawnLocation = hUnit;
		tCreate.eMissile = nMissile;
		tCreate.nX = UnitReadX(hUnit);
		tCreate.nY = UnitReadY(hUnit);
		tCreate.nLevel = nLevel;
		tCreate.nSubLoops = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		tCreate.nVelocity = ptMissile->Param[0] << 6;
		nEvery = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
		if (nEvery < 1)
			nEvery = 1;
		for (i = 0; i < 16; i += 2)
		{
			tCreate.nDX = ganRingX[i];
			tCreate.nDY = ganRingY[i];
			MissilesCreate(ptGame, &tCreate);
		}
		tCreate.nVelocity = ptMissile->Param[1] << 6;
		if (nEvery > 1)
		{
			for (i = 0; i < 15; i += nEvery)
			{
				tCreate.nDX = ganRingX[i + 1];
				tCreate.nDY = ganRingY[i + 1];
				MissilesCreate(ptGame, &tCreate);
			}
		}
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsDiabCold(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	SkillsSetDone(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return TRUE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags |= 1;
	SkillsMonstSetHit(ptSkill, &tDamage);
	tDamage.nFreezeLength = SkillsCalcELenByLevel(hUnit, nSkill, nLevel, 1);
	SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	if (!StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0))
		tDamage.wFlags |= 2;
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	if (ptSkill->srvoverlay > 0 && ptSkill->srvoverlay <= sgptDataTables->nNumOverlays)
		UnitAddAnimOverlay(hTarget, ptSkill->srvoverlay, 0);
	return TRUE;
}

BOOL __fastcall SkillsFingerMageSpider(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	MISSILESTXT *ptMissile;
	UNIT *hTarget;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	ptMissile = MissilesGetRec(nMissile);
	if (ptMissile)
	{
		SkillsSetDone(hUnit);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 3;
		tCreate.hSource = hUnit;
		tCreate.hSpawnLocation = hUnit;
		tCreate.eMissile = nMissile;
		tCreate.nX = UnitReadX(hUnit);
		tCreate.nY = UnitReadY(hUnit);
		tCreate.nSkill = nSkill;
		tCreate.nLevel = nLevel;
		tCreate.nSubLoops = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			PathTurnToSquare(hUnit->ptPath, UnitReadX(hTarget), UnitReadY(hTarget), FALSE);
			tCreate.nDX = UnitReadX(hTarget) - UnitReadX(hUnit);
			tCreate.nDY = UnitReadY(hTarget) - UnitReadY(hUnit);
		}
		else
		{
			tCreate.nDX = PathGetTargetX(hUnit->ptPath) - UnitReadX(hUnit);
			tCreate.nDY = PathGetTargetY(hUnit->ptPath) - UnitReadY(hUnit);
		}
		MissilesCreate(ptGame, &tCreate);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsDiabWall(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	int nMissile;
	int nMissiles;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	nMissiles = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit);
	tCreate.nY = UnitReadY(hUnit);
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.pfnModify = SkillsDiabWallModify;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreate.nDX, &tCreate.nDY))
		return FALSE;
	for (i = 0; i < nMissiles; i++)
	{
		tCreate.dwModifyArg = i;
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

void __fastcall SkillsDiabWallModify(UNIT *hMissile, DWORD dwIndex)
{
	void *hPath;
	int nFrames;

	if (hMissile == NULL)
		return;
	nFrames = MissileGetRange(hMissile);
	if (nFrames >= 78)
	{
		nFrames = 77;
		MissileSetRange(hMissile, 77);
		MissileSetRangeLeft(hMissile, 77);
	}
	hPath = hMissile->ptPath;
	SeedSet(&hMissile->tSeed, PathGetTargetX(hPath) + dwIndex);
	if (SeedRoll(&hMissile->tSeed, 100) < 20)
		return;
	PathSetType(hPath, PATHTYPE_WANDER);
	PathSetDistMax(hPath, nFrames);
	PathCompute(hPath, hMissile, FALSE);
}

BOOL __fastcall SkillsDiabRunStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *hSkill;
	UNIT *hTarget;

	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SkillsSetNodeFlags(hSkill, 0);
	SkillsSetNodeScratchC(hSkill, UnitGetId(hTarget));
	SkillsSetNodeScratchD(hSkill, UnitGetType(hTarget));
	PathSetTarget(hUnit->ptPath, NULL);
	PathSetTargetCoord(hUnit->ptPath, UnitReadX(hTarget), UnitReadY(hTarget));
	return TRUE;
}

BOOL __fastcall SkillsDiabRun(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	void *hPath;
	UNIT *hTarget;
	int nFrame;
	DWORD dwFrames;
	int nVelocity;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	if (SkillsGetNodeFlags(hSkill) & 2)
	{
		SkillsSetNodeFlags(hSkill, 0);
		hUnit->nAnimLength = ptSkill->Param[0] << 8;
		UnitSetAnimSequencePos(hUnit, ptSkill->Param[1]);
		return TRUE;
	}
	UnitGetAnimFrameAndCount(hUnit, (DWORD *)&nFrame, &dwFrames);
	if (nFrame == ptSkill->Param[2])
	{
		hPath = hUnit->ptPath;
		if (hPath == NULL)
			return FALSE;
		nVelocity = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel) << 8;
		if (nVelocity <= 256)
			nVelocity = 256;
#line 1823
		PathSetVelocity(hPath, UnitCalcPercent(nVelocity, StatsUnitGetValue(hUnit, STATS_VELOCITYPERCENT, 0), 100), D2_THIS_FILE, __LINE__);
		PathSetType(hPath, 1);
		PathCompute(hPath, hUnit, FALSE);
		SkillsSetNodeFlags(hSkill, 1);
		return TRUE;
	}
	if (nFrame == ptSkill->Param[3])
	{
		hUnit->nAnimLength = ptSkill->Param[4] << 8;
		UnitSetAnimSequencePos(hUnit, ptSkill->Param[5]);
		return TRUE;
	}
	if (hUnit->bAnimEvent == 1)
	{
		hTarget = SUnitFind(ptGame, SkillsGetNodeScratchD(hSkill), SkillsGetNodeScratchC(hSkill));
		if (hTarget && UnitTestPositionClear(hUnit, hTarget, 0))
		{
			DAMAGE tDamage;

			hUnit->bAnimEvent = 0;
			memset(&tDamage, 0, sizeof(tDamage));
			SkillsRollHit(ptGame, hUnit, hTarget, ptSkill, nSkill, nLevel, &tDamage, 0);
			if (tDamage.wFlags & 1)
			{
				tDamage.dwFlags0 = ptSkill->HitFlags | 32;
				if (ptSkill->HitClass)
					tDamage.dwHitClass = ptSkill->HitClass;
				SkillsPhysDamage(hUnit, &tDamage, nSkill, nLevel);
				SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
				SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
				if (!StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0))
					tDamage.wFlags |= 2;
				SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
			}
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsDiabPrison(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hTarget;
	UNIT *hObject;
	GAMEROOM *hRoom;
	void *hPath;
	int nClass;
	int nMode;

	if (!SkillsGetRec(nSkill))
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
	{
		hPath = hUnit->ptPath;
		if (hPath == NULL)
			return FALSE;
		if (PathGetTargetY(hPath) != 2)
			return FALSE;
		hObject = SUnitFind(ptGame, UNIT_OBJECT, PathGetTargetX(hPath));
		if (hObject == NULL)
			return FALSE;
		hTarget = hObject;
	}
	hRoom = UnitGetPathRoom(hTarget);
	if (hRoom && !DungeonRoomIsTown(hRoom))
	{
		MonsterSpawnFormationAt(ptGame, UnitGetPathRoom(hTarget), 0, 0, hTarget, nClass, 0);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsDesertTurret(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	int nMissile;
	int nMissiles;
	int nTargetX;
	int nTargetY;
	DWORD nX;
	DWORD nY;
	int nDX;
	int nDY;
	int nStepX;
	int nStepY;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsSetDone(hUnit);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nTargetX, &nTargetY))
		return FALSE;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	nDX = nTargetX - nX;
	nDY = nTargetY - nY;
	if (!nDX && !nDY)
		return FALSE;
	nStepX = 0;
	nStepY = 0;
	if (nDX < 0 && nDY < 0)
	{
		nStepX = 2;
		nStepY = -2;
	}
	else if (nDX == 0 && nDY < 0)
		nStepX = 2;
	else if (nDX > 0 && nDY < 0)
	{
		nStepX = 2;
		nStepY = 2;
	}
	else if (nDX > 0 && nDY == 0)
		nStepY = 2;
	else if (nDX > 0 && nDY > 0)
	{
		nStepX = -2;
		nStepY = 2;
	}
	else if (nDX == 0 && nDY > 0)
		nStepX = -2;
	else if (nDX < 0 && nDY > 0)
	{
		nStepX = -2;
		nStepY = -2;
	}
	else if (nDX < 0 && nDY == 0)
		nStepY = -2;
	nMissiles = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	nDX -= nMissiles / 2 * nStepX;
	nDY -= nMissiles / 2 * nStepY;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 3;
	for (i = 0; i < nMissiles; i++)
	{
		tCreate.hSource = hUnit;
		tCreate.nX = nX + nDX / 6;
		tCreate.nY = nY + nDX / 6;
		tCreate.nDX = nDX;
		tCreate.nDY = nDY;
		tCreate.nLevel = nLevel;
		tCreate.eMissile = nMissile;
		MissilesCreate(ptGame, &tCreate);
		nDX += nStepX;
		nDY += nStepY;
	}
	return TRUE;
}

BOOL __fastcall SkillsArcaneTower(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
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
	if (!SUnitGetTarget(ptGame, hUnit))
		return FALSE;
	SkillsNova(ptGame, hUnit, hUnit, nMissile, nSkill, nLevel, MissileTblsGetVel(nMissile, nLevel));
	return TRUE;
}

BOOL __fastcall SkillsMosquitoStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	D2SEED tSeed;
	SKILLSTXT *ptSkill;
	void *hSkill;
	UNIT *hTarget;
	int nLeast;
	int nMost;
	int nBites;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SeedInit(&tSeed);
	SeedSet(&tSeed, UnitGetId(hUnit) + UnitGetId(hTarget));
	nLeast = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	nMost = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	nBites = SeedRoll(&tSeed, nMost - nLeast) + nLeast;
	if (nBites < 1)
		nBites = 1;
	SkillsSetNodeScratchC(hSkill, nBites);
	SkillsSetNodeScratchD(hSkill, UnitGetId(hTarget));
	SkillsSetNodeScratchE(hSkill, UnitGetType(hTarget));
	return TRUE;
}

BOOL __fastcall SkillsMosquito(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	void *hSkill;
	UNIT *hTarget;
	D2SEED *ptSeed;
	int nBites;
	int nMin;
	int nMax;
	int nHeal;
	int nPercent;
	int nLife;
	int nMaxLife;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	hTarget = SUnitFind(ptGame, SkillsGetNodeScratchE(hSkill), SkillsGetNodeScratchD(hSkill));
	if (hTarget == NULL)
		return FALSE;
	if (!UnitTestPositionClear(hUnit, hTarget, 0))
		return FALSE;
	nBites = SkillsGetNodeScratchC(hSkill);
	memset(&tDamage, 0, sizeof(tDamage));
	ptSeed = &hUnit->tSeed;
	if (ptSeed == NULL)
		return FALSE;
	nMin = SkillsCalcValueA(hUnit, nSkill, nLevel, 1) >> 8;
	nMax = SkillsCalcValueB(hUnit, nSkill, nLevel, 1) >> 8;
	SkillsPhysDamage(hUnit, &tDamage, nSkill, nLevel);
	SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	tDamage.nPoisonDamage = (SeedRoll(ptSeed, nMax - nMin) + nMin) * 2;
	tDamage.nPoisonLength = SkillsCalcELenByLevel(hUnit, nSkill, nLevel, 1);
	tDamage.nManaDrain = (SeedRoll(ptSeed, nMax - nMin) + nMin) << 8;
	tDamage.nStaminaDrain = (SeedRoll(ptSeed, nMax - nMin) + nMin) << 8;
	tDamage.wFlags = 1;
	nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel);
	nHeal = UnitCalcPercent(tDamage.nPhysicalDamage, nPercent, 100);
	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) + nHeal;
	nMaxLife = StatsUnitCalcMaxHp(hUnit);
	if (nLife >= nMaxLife)
		nLife = nMaxLife;
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLife, 0);
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	if (!StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0))
		tDamage.wFlags |= 2;
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	nBites--;
	if (nBites > 0)
	{
		SkillsSetNodeScratchC(hSkill, nBites);
		UnitSetAnimSequencePos(hUnit, ptSkill->Param[0]);
		hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
	}
	return TRUE;
}

BOOL __fastcall SkillsRegurgitatorEat(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nBodyLife;
	int nLife;
	int nMaxLife;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	if (MonsterGetHirelingKind(hTarget) || UnitGetMode(hTarget) != MONMODE_DEAD)
		return FALSE;
	nBodyLife = StatsUnitCalcMaxHp(hTarget);
	DungeonRoomAddNode(UnitGetPathRoom(hTarget), UNIT_MONSTER, UnitGetId(hTarget));
	SUnitFree(ptGame, hTarget);
	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	nMaxLife = StatsUnitCalcMaxHp(hUnit);
	if (nBodyLife <= 0)
		return TRUE;
	nLife += UnitCalcPercent(nBodyLife, SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel), 100);
	nLife = D2Min(D2Max(nLife, 1), nMaxLife);
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLife, 0);
	return TRUE;
}

int __fastcall SkillsMonFrenzyNextEvent(UNIT *hUnit)
{
	int nPicture;
	int nPictures;
	DWORD dwEvent;
	int i;

	if (OverlayTblsGetAnimSequence(hUnit))
	{
		nPictures = SequenceGetLengthFixed(hUnit) >> 8;
		nPicture = hUnit->nSeqPos >> 8;
		for (i = nPicture + 1; i < nPictures; i++)
		{
			TokTblsGetFrameClass(hUnit->hAnimSequence, nPicture << 8, &dwEvent);
			if (dwEvent)
				return dwEvent;
		}
		return 0;
	}
	nPictures = hUnit->nAnimLength >> 8;
	nPicture = hUnit->nAnimPos >> 8;
	if ((DWORD)nPictures > hUnit->ptAnimRecord->dwFrames)
		return 0;
	for (i = nPicture + 1; i < nPictures; i++)
	{
		if (hUnit->ptAnimRecord->abFrameEvents[nPicture])
			return hUnit->ptAnimRecord->abFrameEvents[nPicture];
	}
	return 0;
}

BOOL __fastcall SkillsMonFrenzyStrike(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	void *hSkill;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (hTarget == NULL)
		return FALSE;
	UnitSetTarget(hUnit, hTarget);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
	if (tDamage.wFlags & 1)
	{
		SkillsMonstSetHit(ptSkill, &tDamage);
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill)
	{
		if (tDamage.wFlags & 1)
			SkillsSetNodeScratchC(hSkill, 1);
		else
			SkillsSetNodeScratchC(hSkill, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsMonFrenzyStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	return SUnitGetTarget(ptGame, hUnit) != NULL;
}

BOOL __fastcall SkillsMonFrenzy(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *hSkill;
	UNIT *hTarget;

	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SUnitDmgFreeHold(ptGame, hUnit, hTarget);
	SkillsSetDone(hUnit);
	if (SkillsMonFrenzyNextEvent(hUnit))
		SkillsStartSkill(ptGame, hUnit, nSkill, nLevel, FALSE);
	SkillsMonFrenzyStrike(ptGame, hUnit, hTarget, nSkill, nLevel);
	if (SkillsGetNodeScratchC(hSkill))
	{
		SkillsFrenzyState(ptGame, hUnit, nSkill, nLevel);
		return TRUE;
	}
	return TRUE;
}

static __inline BYTE SkillsMonstGetPart(UNIT *hUnit, int nPart)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER || hUnit->uTypeData.ptMonsterData == NULL)
		return 0;
	return hUnit->uTypeData.ptMonsterData->abComponentVariations[nPart];
}

static __inline BOOL SkillsMonstShootByPart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, int nPart)
{
	SKILLSTXT *ptSkill;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!SUnitGetTarget(ptGame, hUnit))
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	nMissile += SkillsMonstGetPart(hUnit, nPart);
	if (nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (!MissilesGetRec(nMissile))
		return FALSE;
	SkillsSetDone(hUnit);
	if (ptSkill->abFlags[0] & gdwBitMasks[1])
		SkillsThrowMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
	else
		SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsMonstShootPartTen(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	return SkillsMonstShootByPart(ptGame, hUnit, nSkill, nLevel, 10);
}

BOOL __fastcall SkillsMonstShootPartEleven(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	return SkillsMonstShootByPart(ptGame, hUnit, nSkill, nLevel, 11);
}

BOOL __fastcall SkillsMonstShoot(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!SUnitGetTarget(ptGame, hUnit))
		return FALSE;
	SkillsSetDone(hUnit);
	nMissile = SkillsGetRangedAttackCost(hUnit, &nLevel);
	if (nMissile != MISSILE_ARROW && nMissile != MISSILE_BOLT)
	{
		if (MissilesGetRec(nMissile))
		{
			SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
			return TRUE;
		}
		return FALSE;
	}
	nMissile = ptSkill->srvmissilea;
	if (MissilesGetRec(nMissile))
	{
		if (ptSkill->abFlags[0] & gdwBitMasks[1])
			SkillsThrowMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
		else
			SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsMonCurseCast(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MONSTERCURSE tCurse;
	SKILLSTXT *ptSkill;
	int nCurse;
	int nCurseSkill;
	int nRange;
	int nDuration;
	int nValue;
	int i;

	nCurse = SeedRoll(&hUnit->tSeed, 6);
	nCurseSkill = ganCurses[nCurse];
	ptSkill = SkillsGetRec(nCurseSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		return FALSE;
	SkillsSetDone(hUnit);
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nCurseSkill, nLevel);
	nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nCurseSkill, nLevel);
	memset(&tCurse, 0, sizeof(tCurse));
	tCurse.ptGame = ptGame;
	tCurse.hUnit = hUnit;
	tCurse.fChangeAi = FALSE;
	tCurse.nSkill = nCurseSkill;
	tCurse.nLevel = nLevel;
	tCurse.nDuration = nDuration;
	tCurse.fAnimRate = FALSE;
	tCurse.nState = ptSkill->auratargetstate;
	for (i = 0; i < 6; i++)
	{
		tCurse.anStats[i] = -1;
		tCurse.anValues[i] = 0;
	}
	switch (nCurse)
	{
	case 0:
		tCurse.anStats[0] = 36;
		tCurse.anValues[0] = -100;
		break;
	case 1:
		tCurse.anStats[0] = 25;
		tCurse.anValues[0] = -50;
		break;
	case 2:
		tCurse.anEvents[0] = 5;
		tCurse.anFunctions[0] = 4;
		break;
	case 3:
		tCurse.anEvents[0] = 1;
		tCurse.anFunctions[0] = 5;
		tCurse.anEvents[1] = 2;
		tCurse.anFunctions[1] = 5;
		break;
	case 4:
		tCurse.fAnimRate = TRUE;
		tCurse.anStats[0] = 67;
		tCurse.anValues[0] = ptSkill->Param[6];
		tCurse.anStats[1] = 25;
		tCurse.anValues[1] = -50;
		tCurse.anStats[2] = 36;
		tCurse.anValues[2] = -50;
		tCurse.anStats[3] = 68;
		tCurse.anValues[3] = ptSkill->Param[6];
		break;
	default:
		nValue = -SkillsCalcCurveParamFive(nLevel, nCurseSkill);
		tCurse.anStats[0] = 37;
		tCurse.anValues[0] = nValue;
		tCurse.anStats[1] = 39;
		tCurse.anValues[1] = nValue;
		tCurse.anStats[2] = 41;
		tCurse.anValues[2] = nValue;
		tCurse.anStats[3] = 43;
		tCurse.anValues[3] = nValue;
		tCurse.anStats[4] = 45;
		tCurse.anValues[4] = nValue;
		break;
	}
	return SkillsForTargetArea(ptGame, 3, hUnit, nRange, (PFNSKILLRANGE)SkillsCurseUnit, &tCurse);
}

UNIT *__fastcall SkillsSpiderLayWalk(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hMissile;
	void *hPath;

	hMissile = NULL;
	hPath = hUnit->ptPath;
	if (hPath && StepTestSquareCrossed(hPath))
	{
		MISSILECREATE tCreate;
		int nOffsetX;
		int nOffsetY;
		int nLevel;
		DWORD nX;
		DWORD nY;
		BYTE bStep;
		BYTE abSteps[8] = { 10, 8, 22, 20, 18, 16, 14, 12 };

		bStep = abSteps[MonsterRegionLookupTableB(PathGetTargetFacing(hPath))];
		MonsterRegionGetOffsetPair(bStep, &nOffsetX, &nOffsetY);
		nLevel = SkillsCalcNodeLevel(hUnit, SkillsFindByKeyAnyItem(hUnit, SKILL_SPIDERLAY), 1);
		nX = UnitReadX(hUnit);
		nY = UnitReadY(hUnit);
		nX += nOffsetX;
		nY += nOffsetY;
		RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 33;
		tCreate.hSource = hUnit;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nDX = nX + nOffsetX * 2;
		tCreate.nDY = nY + nOffsetY * 2;
		tCreate.nVelocity = 3;
		tCreate.nSkill = SKILL_SPIDERLAY;
		tCreate.nLevel = nLevel;
		tCreate.eMissile = MISSILE_SPIDERGOOLAY;
		hMissile = MissilesCreate(ptGame, &tCreate);
	}
	return hMissile;
}

BOOL __fastcall SkillsFetishAura(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNITFINDDATA *ptFind;
	UNIT *hFound;
	int nRange;
	int nX;
	int nY;
	int i;

	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	nRange = ptSkill->Param[3] + nLevel * 2;
	ptFind = SkillsFindUnits(ptGame, hUnit, nRange, nX, nY);
	for (i = 0; i < ptFind->nNumUnits; i++)
	{
		hFound = ptFind->phUnitsArray[i];
		if (SUnitIsHostile(ptGame, hUnit, hFound) || hFound == NULL)
			continue;
		switch (hFound->dwClassId)
		{
		case 141:
		case 142:
		case 143:
		case 144:
		case 145:
		case 396:
		case 397:
		case 398:
		case 399:
		case 400:
			if (SkillsMonstValidTarget(ptGame, hUnit, hFound))
				SkillsSetSkillState(hUnit, hFound, nSkill, nLevel, STATS_ATTACKRATE, STATE_FETISHAURA, NULL);
			break;
		}
	}
	SkillsFreeUnits(ptGame, ptFind);
	return TRUE;
}
