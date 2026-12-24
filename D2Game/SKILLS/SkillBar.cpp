/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkillBar.cpp"
#include "D2Macros.h"
#include "MinMax.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../GAME/Event.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterMode.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlrModes.h"
#include "../MONSTER/MonsterRead.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitEvent.h"
#include "../UNIT/SUnitMsg.h"
#include "SkillAss.h"
#include "SkillBar.h"
#include "SkillDruid.h"
#include "SkillNec.h"
#include "Skills.h"
#include "../AI/AiUtil.h"
#include "../OBJECTS/ObjMode.h"

static BOOL __fastcall SkillsLeapStep(GAME *ptGame, UNIT *hUnit, void *hSkill);

static BOOL __fastcall SkillsLeapBegin(GAME *ptGame, UNIT *hUnit, void *hSkill);

static UNIT *__fastcall SkillsLeapAttackTarget(GAME *ptGame, UNIT *hUnit, void *hSkill);

#define AIKIND_TAUNT			12
#define FIND_MELEE				0x20003
#define FIND_ANY				3
#define COLLIDE_PLAYER			128
#define COLLIDE_MONSTER			256
#define TESTMASK_PLAYER			7177
#define TESTMASK_MONSTER		15361
#define NODE_RUNS				1
#define NODE_ENDS				3
#define NODE_LEAPSTART			128
#define NODE_LEAPS				256
#define NODE_LANDED				512
#define NODE_WHIRLSIDE			8192

static DWORD sgadwPotionCodes[15][3] =
{
	{ 540176488, 540176493, 544437874 },
	{ 540242024, 540242029, 544437874 },
	{ 540242024, 540242029, 544437874 },
	{ 540307560, 540307565, 543979122 },
	{ 540307560, 540307565, 543979122 },
	{ 540307560, 540307565, 543979122 },
	{ 540307560, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
};
static int sgnPotionCodes = sizeof(sgadwPotionCodes) / sizeof(sgadwPotionCodes[0]);

BOOL __fastcall SkillsBarStrikeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	DAMAGE *ptHeld;
	UNIT *hTarget;
	void *hList;
	BYTE bScale;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
		return FALSE;
	SkillsSetTempAttackRate(hUnit, SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel));
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.wFlags |= ptSkill->ResultFlags;
		tDamage.dwFlags0 |= ptSkill->HitFlags;
		if (ptSkill->HitClass)
			tDamage.dwHitClass = ptSkill->HitClass;
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		if (ptSkill->EType > 0)
		{
			tDamage.nConvPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel);
			if (tDamage.nConvPercent > 0)
				tDamage.bConvType = ptSkill->EType;
		}
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	}
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (ptHeld)
		ptHeld->nPhysicalDamage += SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel) << 8;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return TRUE;
	hList = StatsFindListByState(hUnit, ptSkill->aurastate);
	if (hList == NULL)
	{
		hList = StatsAllocList(ptGame->pMemPool, 4, 0, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList == NULL)
			return TRUE;
		StatsSetListState(hList, ptSkill->aurastate);
		StatsUnitLinkList(hUnit, hList, TRUE);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
	}
	StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 1);
	SkillsSetAuraStats(hUnit, hList, ptSkill, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsFindPotionStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hCorpse;
	BOOL fCorpse;

	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (hCorpse == NULL)
		return FALSE;
	fCorpse = SkillsUnitTestGuardD(hCorpse);
	if (fCorpse && StatsGetState(hCorpse, STATE_CORPSE_NOSELECT))
		return FALSE;
	return fCorpse;
}

static __inline DWORD SkillsBarGetPotionCode(GAME *ptGame, UNIT *hUnit, int nSkill)
{
	GAMEROOM *hRoom;
	int nAct;
	int nRow;
	int nRoll;
	int nMana;
	int nKind;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom)
	{
		nAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
		if (nAct < 0 || nAct >= 5)
			return 0;
		nKind = 0;
		nRow = nAct + ptGame->bDifficultyLevel * 5;
		nRoll = SeedRoll(&hUnit->tSeed, 100);
		nMana = SkillsReadParamThree(nSkill);
		if (nRoll < nMana)
			nKind = 1;
		else if (nRoll < SkillsReadParamFour(nSkill) + nMana)
			nKind = 2;
		if (nRow <= sgnPotionCodes)
			return sgadwPotionCodes[nRow][nKind];
	}
	return 0;
}

BOOL __fastcall SkillsFindPotion(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hCorpse;
	int nChance;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (hCorpse == NULL)
		return FALSE;
	if (!SkillsUnitTestGuardD(hCorpse))
		return FALSE;
	if (StatsGetState(hCorpse, STATE_CORPSE_NOSELECT))
		return FALSE;
	StatsUnitSetActiveStateBit(hCorpse, STATE_CORPSE_NOSELECT, 1);
	UnitRoomAddToChangedList(hCorpse);
	nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (SeedRoll(&hUnit->tSeed, 100) < nChance)
		SkillsDropItem(ptGame, hCorpse, SkillsBarGetPotionCode(ptGame, hUnit, nSkill), 2);
	return TRUE;
}

BOOL __fastcall SkillsCryApply(GAME *ptGame, UNIT *hTarget, UNIT *hOwner, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int nEndFrame;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return FALSE;
	nEndFrame = ptGame->nFrame + SkillsCalcSkillsFormula(hOwner, ptSkill->auralencalc, nSkill, nLevel);
	hList = StatsFindListByState(hTarget, ptSkill->aurastate);
	if (hList == NULL)
	{
		hList = StatsAllocList(ptGame->pMemPool, 2, nEndFrame, UnitGetType(hOwner), UnitGetId(hOwner));
		if (hList == NULL)
			return FALSE;
		StatsSetListState(hList, ptSkill->aurastate);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hTarget, hList, TRUE);
		StatsUnitSetActiveStateBit(hTarget, ptSkill->aurastate, 1);
	}
	StatsUnitSetActiveStateValue(hTarget, ptSkill->aurastate, 1);
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hTarget, EVENT_STATEEND, nEndFrame, 0, 0);
	SkillsSetAuraStats(hOwner, hList, ptSkill, nSkill, nLevel);
	SkillsRefreshUnit(hTarget);
	return TRUE;
}

BOOL __fastcall SkillsWarCry(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMissile;

	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsNova(ptGame, hUnit, hUnit, nMissile, nSkill, nLevel, 0);
	SkillsCryApply(ptGame, hUnit, hUnit, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsDoubleSwing(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hTarget;
	int nReach;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if ((hUnit->nSeqPos >> 8) % 2 == 0)
	{
		SkillsBarStrikeStart(ptGame, hUnit, nSkill, nLevel);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		return TRUE;
	}
	hUnit->dwFlags0 |= 64;
	nReach = SkillsGetWeaponReach(hUnit);
	hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, nReach, FIND_MELEE, UnitGetId(hTarget), NULL);
	if (hTarget == NULL)
		return FALSE;
	UnitSetTarget(hUnit, hTarget);
	SkillsBarStrikeStart(ptGame, hUnit, nSkill, nLevel);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	return TRUE;
}

BOOL __fastcall SkillsTauntTest(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwOwnerId;
	DWORD dwOwnerType;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (!SkillsCanBeAffected(hUnit, AIKIND_TAUNT))
		return FALSE;
	if (SUnitIsDead(hUnit))
		return FALSE;
	AiGetOwnerId(hUnit, &dwOwnerId, &dwOwnerType);
	if (dwOwnerId != 0xFFFFFFFF && !dwOwnerType)
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsTaunt(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLCURSE tCurse;
	SKILLSTXT *ptSkill;
	ITEMSTATCOSTTXT *ptStat;
	UNIT *hTarget;
	int nDuration;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL || !SkillsTauntTest(ptGame, hTarget) || !SUnitIsHostile(ptGame, hUnit, hTarget))
		hTarget = SkillsFindNearest(ptGame, hUnit, 20, SkillsTauntTest);
	if (hTarget == NULL)
		return FALSE;
	nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	memset(&tCurse, 0, sizeof(tCurse));
	tCurse.ptGame = ptGame;
	tCurse.hUnit = hUnit;
	tCurse.fChangeAi = TRUE;
	tCurse.nSkill = nSkill;
	tCurse.nLevel = nLevel;
	tCurse.nDuration = nDuration;
	tCurse.fAnimRate = FALSE;
	for (i = 0; i < 6; i++)
	{
		if (ptSkill->aurastat[i] < 0 || ptSkill->aurastat[i] >= sgptDataTables->nNumStats)
		{
			tCurse.anStats[i] = -1;
			break;
		}
		ptStat = ItemStatCostGetRec(ptSkill->aurastat[i]);
		if (ptStat == NULL)
			break;
		if (ptStat->abFlags[1] & gdwBitMasks[1])
			tCurse.fAnimRate = TRUE;
		tCurse.anStats[i] = ptSkill->aurastat[i];
		tCurse.anValues[i] = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[i], nSkill, nLevel);
	}
	tCurse.nState = ptSkill->auratargetstate;
	SkillsCurseUnit(hTarget, &tCurse);
	AiSetParams(MonsterReadAi(hTarget), -666, -666, -666);
	AiSetUnitRef(hTarget, NULL);
	EventRemoveByType(ptGame, hTarget, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hTarget, EVENT_RUN_AI, ptGame->nFrame + 1, 0, 0);
	UnitSetTarget(hTarget, hUnit);
	return TRUE;
}

BOOL __fastcall SkillsFindItemStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hCorpse;

	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (hCorpse == NULL)
		return FALSE;
	return SkillsUnitTestGuardA(hCorpse) != 0;
}

BOOL __fastcall SkillsFindItem(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hCorpse;
	int nChance;
	int nRoll;
	int nKind;
	int nLow;
	int nHigh;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (hCorpse == NULL)
		return FALSE;
	if (!SkillsUnitTestGuardA(hCorpse))
		return FALSE;
	if (StatsGetState(hCorpse, STATE_CORPSE_NOSELECT))
		return FALSE;
	StatsUnitSetActiveStateBit(hCorpse, STATE_CORPSE_NOSELECT, 1);
	UnitRoomAddToChangedList(hCorpse);
	nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (SeedRoll(&hUnit->tSeed, 100) >= nChance)
		return FALSE;
	nRoll = SeedRoll(&hUnit->tSeed, 100);
	nKind = 1;
	nLow = 0;
	nHigh = ptSkill->Param[0];
	if (nRoll >= nLow && nRoll < nHigh)
		nKind = 1;
	nLow += ptSkill->Param[0];
	nHigh += ptSkill->Param[1];
	if (nRoll >= nLow && nRoll < nHigh)
		nKind = 2;
	nLow += ptSkill->Param[1];
	nHigh += ptSkill->Param[2];
	if (nRoll >= nLow && nRoll < nHigh)
		nKind = 3;
	nLow += ptSkill->Param[2];
	nHigh += ptSkill->Param[3];
	if (nRoll >= nLow && nRoll < nHigh)
		nKind = 4;
	MonsterModeFindItemDrop(ptGame, hCorpse, hUnit, nKind);
	return TRUE;
}

BOOL __fastcall SkillsDoubleThrow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hWeapon;
	UNIT *hMissile;
	int nMissile;
	int nPercent;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hWeapon = PlayerGetSkillWeapon(hUnit);
	if (hWeapon == NULL)
		return FALSE;
	nMissile = ITEMSGetTypeMissileType(hWeapon);
	if (nMissile <= 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	if (ITEMSIsA(hWeapon, ITEMTYPE_THROWNPOTION))
		hMissile = SkillsThrowMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, TRUE);
	else
		hMissile = SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, TRUE);
	if (hMissile)
	{
		StatsUnitAddValue(hMissile, STATS_TOHIT, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
		nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		StatsUnitAddValue(hMissile, STATS_DAMAGEPERCENT, nPercent, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsGrimWard(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	GAMECOORD tCoord;
	SKILLSTXT *ptSkill;
	MONSTATS2TXT *ptMonStats2;
	UNIT *hCorpse;
	GAMEROOM *hRoom;
	int nMissile;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (hCorpse == NULL)
		return FALSE;
	if (!SkillsUnitTestGuardD(hCorpse))
		return FALSE;
	tCoord.dwX = UnitReadX(hCorpse);
	tCoord.dwY = UnitReadY(hCorpse);
	hRoom = UnitGetPathRoom(hCorpse);
	if (hRoom == NULL)
		return FALSE;
	hRoom = RoomFindAt(hRoom, tCoord.dwX, tCoord.dwY);
	if (hRoom == NULL)
		return FALSE;
	if (!CollisnFindSpawnPointNear(hRoom, &tCoord, 2, 4096, 1))
		return FALSE;
	if (UnitGetType(hCorpse) != UNIT_MONSTER)
		return FALSE;
	nMissile = ptSkill->srvmissilea;
	ptMonStats2 = MonStats2GetRec(UnitGetClass(hCorpse));
	if (ptMonStats2 == NULL)
		return FALSE;
	if (ptMonStats2->abFlags[1] & gdwBitMasks[3])
		nMissile = ptSkill->srvmissilec;
	else if (ptMonStats2->abFlags[1] & gdwBitMasks[2])
		nMissile = ptSkill->srvmissileb;
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = hUnit;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.nX = tCoord.dwX;
	tCreate.nY = tCoord.dwY;
	MissilesCreate(ptGame, &tCreate);
	StatsUnitSetActiveStateBit(hCorpse, STATE_CORPSE_NODRAW, 1);
	StatsUnitSetActiveStateBit(hCorpse, STATE_CORPSE_NOSELECT, 1);
	UnitRoomAddToChangedList(hCorpse);
	return TRUE;
}

BOOL __fastcall SkillsFrenzyStrike(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	void *hSkill;
	BYTE bScale;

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
		tDamage.wFlags |= ptSkill->ResultFlags;
		tDamage.dwFlags0 |= ptSkill->HitFlags;
		if (ptSkill->HitClass)
			tDamage.dwHitClass = ptSkill->HitClass;
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		if (ptSkill->EType > 0)
		{
			tDamage.nConvPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel);
			if (tDamage.nConvPercent > 0)
				tDamage.bConvType = ptSkill->EType;
		}
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	}
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return TRUE;
	if (tDamage.wFlags & 1)
	{
		SkillsSetNodeScratchC(hSkill, 1);
		return TRUE;
	}
	SkillsSetNodeScratchC(hSkill, 0);
	return TRUE;
}

BOOL __fastcall SkillsFrenzyState(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	void *hList;
	int nEndFrame;
	int nCharges;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	if (!SkillsGetNodeScratchC(hSkill))
		return FALSE;
	if (ptSkill->aurastate >= 0 && ptSkill->aurastate < sgptDataTables->nNumStates)
	{
		nEndFrame = ptGame->nFrame + SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
		hList = StatsFindListByState(hUnit, ptSkill->aurastate);
		if (hList == NULL)
		{
			hList = StatsAllocList(ptGame->pMemPool, 2, nEndFrame, UnitGetType(hUnit), UnitGetId(hUnit));
			if (hList == NULL)
				return FALSE;
			StatsSetListState(hList, ptSkill->aurastate);
			StatsSetListRemoveCallback(hList, SkillsStateRemove);
			StatsListSetValueB(hList, STATS_SKILL_FRENZY, 0, 0);
			StatsUnitLinkList(hUnit, hList, TRUE);
			StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 1);
		}
		StatsSetListEndFrame(hList, nEndFrame);
		EventAdd(ptGame, hUnit, EVENT_STATEEND, nEndFrame, 0, 0);
		StatsUnitSetActiveStateValue(hUnit, ptSkill->aurastate, 1);
		nCharges = StatsListGetValueA(hList, STATS_SKILL_FRENZY, 0) + 1;
		if (nCharges > nLevel)
			nCharges = nLevel;
		StatsListSetValueB(hList, STATS_SKILL_FRENZY, nCharges, 0);
		SkillsSetAuraStats(hUnit, hList, ptSkill, nSkill, nCharges);
	}
	return TRUE;
}

BOOL __fastcall SkillsFrenzy(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hTarget;
	int nReach;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if ((hUnit->nSeqPos >> 8) % 2 == 0)
	{
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		PlrModeWearWeapons(ptGame, hUnit);
		PlrModeBreakItems(ptGame, hUnit);
		SkillsFrenzyState(ptGame, hUnit, nSkill, nLevel);
		return SkillsFrenzyStrike(ptGame, hUnit, hTarget, nSkill, nLevel);
	}
	hUnit->dwFlags0 |= 64;
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	PlrModeWearWeapons(ptGame, hUnit);
	PlrModeBreakItems(ptGame, hUnit);
	SkillsFrenzyState(ptGame, hUnit, nSkill, nLevel);
	nReach = SkillsGetWeaponReach(hUnit);
	hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, nReach, FIND_MELEE, UnitGetId(hTarget), NULL);
	return SkillsFrenzyStrike(ptGame, hUnit, hTarget, nSkill, nLevel);
}

void __fastcall SkillsWhirlwindEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	SUnitEventRemove(SUnitGetGame(hUnit), hUnit, 1, dwState);
	if (SUnitIsDead(hUnit) && StatsUnitTestStateKept(hUnit, dwState))
		return;
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
#line 903
	UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
	SkillsRefreshUnit(hUnit);
}

BOOL __fastcall SkillsWhirlwindStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTATE tState;
	PATHPOINT *ptPoints;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *ptPath;
	void *hSkill;
	void *hList;
	DWORD dwTestMask;
	BOOL bPlayer;
	int nLength;
	int nX;
	int nY;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
	{
		SUnitMsgSkillDone(hUnit, nSkill);
		return FALSE;
	}
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
	{
		SUnitMsgSkillDone(hUnit, nSkill);
		return FALSE;
	}
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && UnitTestPositionClear(hUnit, hTarget, 0))
	{
		SUnitMsgSkillDone(hUnit, nSkill);
		return SkillsWhirlAt(ptGame, hUnit, hTarget);
	}
	bPlayer = UnitGetType(hUnit) == UNIT_PLAYER;
	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
	{
		SUnitMsgSkillDone(hUnit, nSkill);
		return FALSE;
	}
	dwTestMask = bPlayer ? TESTMASK_PLAYER : TESTMASK_MONSTER;
	PathSetCollisionTestMask(ptPath, 3073);
	PathSetType(ptPath, 7);
	if (!PathCompute(ptPath, hUnit, 0))
	{
		SUnitMsgSkillDone(hUnit, nSkill);
		PathSetCollisionTestMask(ptPath, dwTestMask);
		return FALSE;
	}
#line 979
	PathSetVelocity(ptPath, SkillsGetWalkVelocity(hUnit), D2_THIS_FILE, __LINE__);
	PathSetCollisionTestMask(ptPath, 1025);
	nLength = PathGetSteps(ptPath, (TARGETCOORD **)&ptPoints);
	if (nLength <= 0)
	{
		SUnitMsgSkillDone(hUnit, nSkill);
		PathSetCollisionTestMask(ptPath, dwTestMask);
		return FALSE;
	}
	nX = ptPoints[nLength - 1].wX;
	nY = ptPoints[nLength - 1].wY;
	CollisnSetPattern(UnitGetPathRoom(hUnit), nX, nY, PathGetCollisionPatternByUnit(hUnit), bPlayer ? COLLIDE_PLAYER : COLLIDE_MONSTER);
	SUnitSetStateEndLinked(hUnit, TRUE);
	StatsUnitSetActiveStateBit(hUnit, STATE_SKILL_MOVE, 1);
	SkillsSetNodeFlags(hSkill, NODE_RUNS);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	SkillsSetNodeScratchE(hSkill, 0xFFFFFFFF);
	SkillsSetNodeScratchF(hSkill, 0);
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return TRUE;
	SkillsEndStateGroup(hUnit, ptSkill->aurastate, FALSE);
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = nSkill;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	tState.dwStatId = -1;
	tState.dwState = ptSkill->aurastate;
	tState.pfnRemove = SkillsWhirlwindEnd;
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
		for (i = 0; i < 3; i++)
		{
			if (ptSkill->auraevent[i] < 0)
				break;
			SkillsAddEvent(ptGame, hUnit, ptSkill->auraevent[i], nSkill, nLevel, ptSkill->auraeventfunc[i], 1, ptSkill->aurastate);
		}
	}
	StatsUnitSetActiveStateValue(hUnit, ptSkill->aurastate, 1);
	return TRUE;
}

BOOL __fastcall SkillsWhirlwindStop(GAME *ptGame, UNIT *hUnit, void *hSkill, int nSkill, int nX, int nY)
{
	SKILLSTXT *ptSkill;
	void *ptPath;
	void *hList;
	DWORD dwTestMask;
	DWORD dwMask;
	BOOL bPlayer;

	SkillsSetNodeFlags(hSkill, 0);
	SUnitSetStateEndLinked(hUnit, FALSE);
	SUnitMsgSkillDone(hUnit, nSkill);
	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return FALSE;
	bPlayer = UnitGetType(hUnit) == UNIT_PLAYER;
	dwMask = bPlayer ? COLLIDE_PLAYER : COLLIDE_MONSTER;
	dwTestMask = bPlayer ? TESTMASK_PLAYER : TESTMASK_MONSTER;
	if (nX && nY)
		CollisnClearPattern(UnitGetPathRoom(hUnit), nX, nY, PathGetCollisionPatternByUnit(hUnit), dwMask);
	PathSetCollisionMask(ptPath, dwMask);
	PathSetCollisionTestMask(ptPath, dwTestMask);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return TRUE;
	StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 0);
	hList = StatsFindListByState(hUnit, ptSkill->aurastate);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	return TRUE;
}

static __inline BOOL SkillsWhirlwindHasTwoWeapons(UNIT *hUnit)
{
	void *ptInventory;
	UNIT *hFirst;
	UNIT *hSecond;

	ptInventory = hUnit->ptInventory;
	if (ptInventory == NULL)
		return FALSE;
	hFirst = INVENTORYGetBodyLocItem(ptInventory, COMPOSIT_LEFTHAND);
	hSecond = INVENTORYGetBodyLocItem(ptInventory, COMPOSIT_RIGHTHAND);
	if (hFirst && ITEMSIsA(hFirst, ITEMTYPE_MELEE) && hSecond && ITEMSIsA(hSecond, ITEMTYPE_MELEE))
		return TRUE;
	return FALSE;
}

static __inline int SkillsWhirlwindGetHits(GAME *ptGame, UNIT *hUnit, void *hSkill)
{
	UNIT *hWeapon;
	int nHitFrame;
	int nFrames;
	int nDelay;
	int nHits;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		return SeedRoll(&hUnit->tSeed, 2) == 0;
	}
	if (!ptGame->fExpansion)
		return 1;
	nHitFrame = SkillsGetNodeScratchF(hSkill);
	if (!nHitFrame)
	{
		SkillsSetNodeScratchF(hSkill, ptGame->nFrame + 4);
		return 1;
	}
	if (ptGame->nFrame < nHitFrame)
		return 0;
	nHits = 1;
	hWeapon = PlayerGetSkillWeapon(hUnit);
	if (hWeapon == NULL)
		nDelay = 10;
	else
	{
		nFrames = ITEMSGetAttackFrames(hUnit, hWeapon);
		if (nFrames < 12)
			nDelay = 4;
		else if (nFrames < 15)
			nDelay = 6;
		else if (nFrames < 18)
			nDelay = 8;
		else if (nFrames < 20)
			nDelay = 10;
		else if (nFrames < 23)
			nDelay = 12;
		else if (nFrames < 26)
			nDelay = 14;
		else
			nDelay = 16;
	}
	if (SkillsWhirlwindHasTwoWeapons(hUnit))
		nHits = 2;
	nHitFrame += nDelay;
	if (nHitFrame < ptGame->nFrame)
		nHitFrame = ptGame->nFrame + nDelay;
	SkillsSetNodeScratchF(hSkill, nHitFrame);
	return nHits;
}

BOOL __fastcall SkillsWhirlwind(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	DWORD dwLastId;
	void *hSkill;
	DWORD dwFlags;
	BYTE bScale;
	int nX;
	int nY;
	int nHits;
	int i;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return FALSE;
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	if (!nX || !nY)
	{
		SkillsWhirlwindStop(ptGame, hUnit, hSkill, nSkill, nX, nY);
		return FALSE;
	}
	dwFlags = SkillsGetNodeFlags(hSkill);
	if ((dwFlags & NODE_ENDS) == NODE_ENDS)
	{
		SkillsWhirlwindStop(ptGame, hUnit, hSkill, nSkill, nX, nY);
		return TRUE;
	}
	if (!(dwFlags & NODE_RUNS) || SUnitIsDead(hUnit))
		return FALSE;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		SUnitSetModeFrame(ptGame, hUnit, 3);
	else
	{
		UnitSetAnimSequencePos(hUnit, 0);
		hUnit->nAnimLength = 1024;
	}
	nHits = SkillsWhirlwindGetHits(ptGame, hUnit, hSkill);
	for (i = 0; i < nHits; i++)
	{
		dwLastId = SkillsGetNodeScratchE(hSkill);
		hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, 5, FIND_ANY, dwLastId, NULL);
		if (hTarget == NULL)
		{
			SkillsSetNodeScratchE(hSkill, 0xFFFFFFFF);
			nHits = 0;
		}
		else
		{
			DAMAGE tDamage;

			SkillsSetNodeScratchE(hSkill, UnitGetId(hTarget));
			memset(&tDamage, 0, sizeof(tDamage));
			tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
			if (tDamage.wFlags & 1)
			{
				tDamage.wFlags |= ptSkill->ResultFlags;
				tDamage.dwFlags0 |= ptSkill->HitFlags;
				if (ptSkill->HitClass)
					tDamage.dwHitClass = ptSkill->HitClass;
				tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
				SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
			}
			bScale = ptSkill->SrcDam;
			if (!bScale)
				bScale = 128;
			SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
			SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		}
		dwFlags = SkillsGetNodeFlags(hSkill);
		if (dwFlags & NODE_WHIRLSIDE)
			dwFlags &= ~NODE_WHIRLSIDE;
		else
			dwFlags |= NODE_WHIRLSIDE;
		SkillsSetNodeFlags(hSkill, dwFlags);
	}
	return TRUE;
}

BOOL __fastcall SkillsBerserkStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hList;
	BYTE bScale;
	int nFrame;
	int nEndFrame;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.wFlags |= ptSkill->ResultFlags;
		tDamage.dwFlags0 |= ptSkill->HitFlags;
		if (ptSkill->HitClass)
			tDamage.dwHitClass = ptSkill->HitClass;
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		if (ptSkill->EType > 0)
		{
			tDamage.nConvPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel);
			if (tDamage.nConvPercent > 0)
				tDamage.bConvType = ptSkill->EType;
		}
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	}
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	if (ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return TRUE;
	nFrame = ptGame->nFrame;
	nEndFrame = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel) + nFrame;
	if (nEndFrame <= nFrame)
		nEndFrame = nFrame + 10;
	hList = StatsFindListByState(hUnit, ptSkill->aurastate);
	if (hList == NULL)
	{
		hList = StatsAllocList(ptGame->pMemPool, 2, nEndFrame, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList == NULL)
			return TRUE;
		StatsSetListState(hList, ptSkill->aurastate);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList, TRUE);
		StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 1);
	}
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hUnit, EVENT_STATEEND, nEndFrame, 0, 0);
	SkillsSetAuraStats(hUnit, hList, ptSkill, nSkill, nLevel);
	return TRUE;
}

static __inline BOOL SkillsLeapCanLandAt(UNIT *hUnit, int nX, int nY, int nSkill)
{
	SKILLSTXT *ptSkill;
	GAMEROOM *hRoom;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return FALSE;
	if (!(ptSkill->abFlags[1] & gdwBitMasks[0]) && DungeonRoomIsTown(hRoom))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsLeapFindSpot(UNIT *hUnit, int nSkill, int nLevel, int *pnX, int *pnY);

BOOL __fastcall SkillsLeapStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hSkill;
	BOOL bMonster;
	GAMEROOM *hRoom;
	int nX;
	int nY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	bMonster = UnitGetType(hUnit) == UNIT_MONSTER;
	if (bMonster)
	{
		GAMECOORD tCoord;

		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget == NULL)
		{
			if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
			{
				UnitSetSkillThirdCached(hUnit, 0);
				return FALSE;
			}
			SkillsSetNodeScratchF(hSkill, 0xFFFFFFFF);
		}
		else
		{
			MonsterEvalSetDamage(hUnit, 4);
			MonsterEvalAttack(hUnit, ptGame);
			SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
			SkillsSetNodeScratchE(hSkill, UnitGetType(hTarget));
			SkillsSetNodeScratchF(hSkill, UnitGetId(hTarget));
			if (SUnitIsDead(hUnit))
				return FALSE;
			nX = UnitReadX(hTarget);
			nY = UnitReadY(hTarget);
			nX = nX * 2 - UnitReadX(hUnit);
			nY = nY * 2 - UnitReadY(hUnit);
		}
		tCoord.dwX = nX;
		tCoord.dwY = nY;
		if (!CollisnFindSpawnPointNear(UnitGetPathRoom(hUnit), &tCoord, UnitGetSizeX(hUnit), TESTMASK_MONSTER, 0))
		{
			UnitSetSkillThirdCached(hUnit, 0);
			return FALSE;
		}
		nX = tCoord.dwX;
		nY = tCoord.dwY;
	}
	else
	{
		if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
			return FALSE;
		if (!SkillsLeapCanLandAt(hUnit, nX, nY, nSkill))
			return FALSE;
		if (!SkillsLeapFindSpot(hUnit, nSkill, nLevel, &nX, &nY))
			return FALSE;
	}
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	CollisnSetPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(hUnit), COLLIDE_PLAYER);
	SUnitSetStateEndLinked(hUnit, TRUE);
	StatsUnitSetActiveStateBit(hUnit, STATE_SKILL_MOVE, 1);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	if (bMonster)
	{
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			SkillsSetNodeScratchE(hSkill, UnitGetType(hTarget));
			SkillsSetNodeScratchF(hSkill, UnitGetId(hTarget));
		}
	}
	SkillsSetNodeFlags(hSkill, NODE_LEAPSTART);
	return TRUE;
}

BOOL __fastcall SkillsLeapFindSpot(UNIT *hUnit, int nSkill, int nLevel, int *pnX, int *pnY)
{
	GAMECOORD tCoord;
	SKILLSTXT *ptSkill;
	GAMEROOM *hRoom;
	int nUnitX;
	int nUnitY;
	int nRange;
	int nDist;
	int nSideX;
	int nSideY;
	int nX;
	int nY;
	int nTries;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nUnitX = UnitReadX(hUnit);
	nUnitY = UnitReadY(hUnit);
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	nDist = UnitUtilGetDistance(hUnit, *pnX, *pnY);
	nDist = max(nDist, 1);
	if (nDist > nRange)
	{
		nX = *pnX - nUnitX;
		nY = *pnY - nUnitY;
		*pnX = nUnitX + nX * nRange / nDist;
		*pnY = nUnitY + nY * nRange / nDist;
	}
	nY = *pnY;
	nSideX = D2Clamp(nY - nUnitY, -2, 2);
	nX = *pnX;
	nSideY = D2Clamp(nUnitX - nX, -2, 2);
	nTries = 3;
	tCoord.dwX = nX;
	tCoord.dwY = nY;
	while (nTries)
	{
		hRoom = RoomFindAt(UnitGetPathRoom(hUnit), tCoord.dwX, tCoord.dwY);
		hRoom = CollisnFindSpawnPointNear(hRoom, &tCoord, UnitGetSizeX(hUnit), TESTMASK_PLAYER, 1);
		nX = tCoord.dwX;
		nY = tCoord.dwY;
		if (hRoom && !CollisnTestPatternAny(hRoom, nX, nY, PathGetCollisionPatternByUnit(hUnit), TESTMASK_PLAYER) && SkillsAddFieldA(nUnitX, nUnitY, nX, nY, hRoom, 2052) && (int)UnitUtilGetDistance(hUnit, nX, nY) <= nRange)
		{
			*pnX = nX;
			*pnY = nY;
			return TRUE;
		}
		nTries--;
		if (nTries == 2)
		{
			tCoord.dwX = *pnX + nSideX;
			tCoord.dwY = *pnY + nSideY;
		}
		else if (nTries == 1)
		{
			tCoord.dwX = *pnX - nSideX;
			tCoord.dwY = *pnY - nSideY;
		}
	}
	return FALSE;
}

BOOL __fastcall SkillsLeap(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	DWORD dwFlags;
	BOOL bMonster;
	int nRange;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return FALSE;
	EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
	bMonster = UnitGetType(hUnit) == UNIT_MONSTER;
	dwFlags = SkillsGetNodeFlags(hSkill);
	if (dwFlags & NODE_LEAPS)
	{
		if (SkillsLeapStep(ptGame, hUnit, hSkill) && !bMonster)
		{
			DAMAGE tDamage;

			memset(&tDamage, 0, sizeof(tDamage));
			tDamage.wFlags = 9;
			nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
			SkillsAreaDamage(ptGame, hUnit, 0, 0, nRange, &tDamage, 0);
			return TRUE;
		}
	}
	else
	{
		if (dwFlags & NODE_LEAPSTART)
			return SkillsLeapBegin(ptGame, hUnit, hSkill);
		if (!bMonster)
			SkillsSetNodeFlags(hSkill, 0);
	}
	return TRUE;
}

static BOOL __fastcall SkillsLeapBegin(GAME *ptGame, UNIT *hUnit, void *hSkill)
{
	MONSTATS *ptMonStats;
	void *ptPath;
	int nX;
	int nY;
	int nVelocity;

	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return FALSE;
	SkillsSetNodeFlags(hSkill, 4353);
	PathSetCollisionTestMask(ptPath, 0);
	PathSetCollisionMask(ptPath, 0);
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	if (!nX || !nY)
		return FALSE;
	PathSetTargetCoord(ptPath, nX, nY);
	PathSetType(ptPath, 9);
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		ptMonStats = MonStatsGetRec(UnitGetClass(hUnit));
		if (ptMonStats == NULL)
			return FALSE;
		nVelocity = ptMonStats->Run << 8;
	}
	else
		nVelocity = CharStatsGetRec(UnitGetClass(hUnit))->RunVelocity << 8;
#line 1724
	PathSetVelocity(ptPath, nVelocity, D2_THIS_FILE, __LINE__);
	PathCompute(ptPath, hUnit, 0);
	return TRUE;
}

static __inline BOOL SkillsLeapBack(GAME *ptGame, UNIT *hUnit, void *hSkill, int nX, int nY)
{
	GAMEROOM *hRoom;
	UNIT *hTarget;
	void *ptPath;

	if (hSkill == NULL)
		return FALSE;
	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return FALSE;
	hTarget = SUnitFind(ptGame, SkillsGetNodeScratchE(hSkill), SkillsGetNodeScratchF(hSkill));
	if (hTarget == NULL)
		return FALSE;
	SkillsSetNodeFlags(hSkill, NODE_RUNS);
	UnitSetAnimSequencePos(hUnit, 12);
	hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
	StepSnapToSquare(ptPath);
	PathSetDistMax(ptPath, 5);
	PathSetStopDistance(ptPath, 1);
	PathSetTarget(ptPath, 0);
	nX = nX * 3 - UnitReadX(hTarget) * 2;
	nY = nY * 3 - UnitReadY(hTarget) * 2;
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	if (hRoom && DungeonRoomIsTown(hRoom))
		return FALSE;
	PathSetTargetCoord(ptPath, nX, nY);
	PathSetType(ptPath, 8);
	PathSetSquareCountdown(ptPath, 5);
	PathCompute(ptPath, hUnit, 0);
	return TRUE;
}

static BOOL __fastcall SkillsLeapStep(GAME *ptGame, UNIT *hUnit, void *hSkill)
{
	void *ptPath;
	GAMEROOM *hRoom;
	BOOL bMonster;
	int nBaseClass;
	int nFrame;
	int nX;
	int nY;

	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return FALSE;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	bMonster = UnitGetType(hUnit) == UNIT_MONSTER;
	if (bMonster)
		nBaseClass = MonStatsCheckClass(MonsterGetClassBase(hUnit));
	else
		nBaseClass = -1;
	if (UnitReadX(hUnit) == nX && UnitReadY(hUnit) == nY)
	{
		if (bMonster)
		{
			CollisnClearPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(hUnit), COLLIDE_MONSTER);
			PathSetCollisionMask(ptPath, COLLIDE_MONSTER);
			PathSetCollisionTestMask(ptPath, TESTMASK_MONSTER);
			PathSetType(ptPath, 2);
			if (nBaseClass == MONSTER_SANDLEAPER)
				SkillsLeapBack(ptGame, hUnit, hSkill, nX, nY);
			else
			{
				SkillsSetNodeFlags(hSkill, NODE_LANDED);
				hUnit->nAnimLength = (hUnit->nAnimLength & ~255) - 256;
			}
		}
		else
		{
			CollisnClearPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(hUnit), COLLIDE_PLAYER);
			PathSetCollisionMask(ptPath, COLLIDE_PLAYER);
			PathSetCollisionTestMask(ptPath, TESTMASK_PLAYER);
			PathSetType(ptPath, 7);
			SkillsSetNodeFlags(hSkill, NODE_LANDED);
			EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
			EventAdd(ptGame, hUnit, EVENT_MODEEND, ptGame->nFrame + 1, 0, 0);
		}
		SUnitSetStateEndLinked(hUnit, FALSE);
#line 1841
		SUnitMsgSkillDone(hUnit, SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__));
		return TRUE;
	}
	if (bMonster)
	{
		nFrame = 0;
		if (nBaseClass == MONSTER_SANDLEAPER)
			nFrame = 8;
		else if (nBaseClass == MONSTER_ANCIENTBARB1)
			nFrame = UnitUtilGetDistance(hUnit, nX, nY) < 2 ? 12 : 10;
		UnitSetAnimSequencePos(hUnit, nFrame);
		hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
		return FALSE;
	}
	SUnitSetModeFrame(ptGame, hUnit, 10);
	return FALSE;
}

BOOL __fastcall SkillsLeapAttackStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	UNIT *hTarget;
	void *hSkill;
	GAMEROOM *hRoom;
	DWORD dwPattern;
	int nX;
	int nY;

	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!SkillsGetFieldPastTarget(hUnit, hTarget, &nX, &nY))
	{
		if (hTarget == NULL || !UnitTestPositionClear(hUnit, hTarget, 0))
			return FALSE;
		SkillsWhirlAt(ptGame, hUnit, hTarget);
		return TRUE;
	}
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	dwPattern = PathGetCollisionPatternByUnit(hUnit);
	CollisnSetPattern(hRoom, nX, nY, dwPattern, COLLIDE_PLAYER);
	SUnitSetStateEndLinked(hUnit, TRUE);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	if (hTarget)
	{
		SkillsSetNodeScratchE(hSkill, UnitGetType(hTarget));
		SkillsSetNodeScratchF(hSkill, UnitGetId(hTarget));
	}
	else
		SkillsSetNodeScratchE(hSkill, 6);
	SkillsSetNodeFlags(hSkill, 4224);
	StatsUnitSetActiveStateBit(hUnit, STATE_SKILL_MOVE, 1);
	if (hTarget && StatsGetState(hTarget, STATE_UNINTERRUPTABLE))
		SkillsLeapHit(ptGame, hUnit, hTarget, 100);
	return TRUE;
}

static __inline BOOL SkillsLeapAttackHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	void *hSkill;
	void *hList;
	BYTE bScale;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return FALSE;
	hTarget = SkillsLeapAttackTarget(ptGame, hUnit, hSkill);
	if (hTarget == NULL)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.wFlags |= 8;
		tDamage.dwHitClass = UnitGetStateByte(hUnit);
		tDamage.dwFlags0 |= 32;
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		if (ptSkill->EType > 0)
		{
			tDamage.nConvPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel);
			if (tDamage.nConvPercent > 0)
				tDamage.bConvType = ptSkill->EType;
		}
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		bScale = ptSkill->SrcDam;
		if (!bScale)
			bScale = 128;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
		if (ptSkill->srvoverlay > 0 && ptSkill->srvoverlay <= sgptDataTables->nNumOverlays)
			UnitAddAnimOverlay(hTarget, ptSkill->srvoverlay, 0);
		hList = StatsFindListByState(hTarget, STATE_STUNNED);
		if (hList)
		{
			StatsUnitUnlinkList(hTarget, hList);
			StatsListFree(hList);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsLeapAttack(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *hSkill;
	DWORD dwFlags;

	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return FALSE;
	dwFlags = SkillsGetNodeFlags(hSkill);
	if (dwFlags & NODE_LEAPS)
	{
		if (SkillsLeapStep(ptGame, hUnit, hSkill))
		{
			if (!SkillsLeapAttackTarget(ptGame, hUnit, hSkill))
			{
				EventRemoveByType(ptGame, hUnit, EVENT_MODEEND, 0);
				EventAdd(ptGame, hUnit, EVENT_MODEEND, ptGame->nFrame + 4, 0, 0);
				return FALSE;
			}
			SUnitSetModeFrame(ptGame, hUnit, 16);
		}
		return TRUE;
	}
	if (dwFlags & NODE_LEAPSTART)
		return SkillsLeapBegin(ptGame, hUnit, hSkill);
	if (SkillsGetNodeFlags(hSkill) & NODE_LANDED)
		return SkillsLeapAttackHit(ptGame, hUnit, nSkill, nLevel);
	SkillsSetNodeFlags(hSkill, 4096);
	return TRUE;
}

static UNIT *__fastcall SkillsLeapAttackTarget(GAME *ptGame, UNIT *hUnit, void *hSkill)
{
	UNIT *hTarget;
	DWORD eType;
	DWORD dwId;
	int nReach;

	if (hSkill == NULL)
		return NULL;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && !UnitTestPositionClear(hUnit, hTarget, 0))
		hTarget = NULL;
	if (hTarget == NULL)
	{
		eType = SkillsGetNodeScratchE(hSkill);
		dwId = SkillsGetNodeScratchF(hSkill);
		if (eType != 6)
			hTarget = SUnitFind(ptGame, eType, dwId);
		if (hTarget == NULL)
		{
			nReach = SkillsGetWeaponReach(hUnit);
			hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, nReach, FIND_MELEE, 0xFFFFFFFF, NULL);
		}
	}
	if (hTarget)
	{
		SkillsSetNodeScratchE(hSkill, UnitGetType(hTarget));
		SkillsSetNodeScratchF(hSkill, UnitGetId(hTarget));
	}
	else
		SkillsSetNodeScratchE(hSkill, 6);
	return hTarget;
}
