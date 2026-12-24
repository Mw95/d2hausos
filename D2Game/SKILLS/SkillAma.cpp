/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkillAma.cpp"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../ITEMS/ItemMode.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlrModes.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkillAma.h"
#include "SkillAss.h"
#include "SkillNec.h"
#include "Skills.h"
#include "SkillSor.h"

#define FIND_MELEE				0x20003
#define FIND_ANY				3

struct AMAAREASTATE
{
	int nSkill;
	int nLevel;
	int nDuration;
	int nState;
	int nStat;
	int nValue;
};

static __inline void SkillsAmaSetConversion(UNIT *hUnit, SKILLSTXT *ptSkill, int nSkill, int nLevel, DAMAGE *ptDamage)
{
	if (ptSkill->EType > 0)
	{
		ptDamage->nConvPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[3], nSkill, nLevel);
		if (ptDamage->nConvPercent > 0)
			ptDamage->bConvType = ptSkill->EType;
	}
}

BOOL __fastcall SkillsAmaBowStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	if (!SkillsHasThrowQuantity(hUnit))
	{
		PlrModeWearWeapons(ptGame, hUnit);
		PlrModeBreakItems(ptGame, hUnit);
		return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SkillsAmaJabStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	return SUnitGetTarget(ptGame, hUnit) != NULL;
}

BOOL __fastcall SkillsAmaElemStrikeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0, 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		SkillsAmaSetConversion(hUnit, ptSkill, nSkill, nLevel, &tDamage);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, ptSkill->SrcDam);
	return TRUE;
}

static __inline void SkillsAmaWearWeapon(GAME *ptGame, UNIT *hUnit, UNIT *hWeapon, int nChance, int nLoss)
{
	int nLeft;

	if (!ITEMSIsA(hWeapon, ITEMTYPE_WEAPON))
		return;
	if (ITEMSGetTypeStackable(hWeapon))
	{
		if (StatsUnitGetValue(hWeapon, STATS_QUANTITY, 0) > 0 && SeedRoll(&hUnit->tSeed, 100) < nChance)
			SkillsUseThrowQuantity(ptGame, hUnit);
	}
	else if (ITEMSTestTypeHasDurability(hWeapon))
	{
		if (SeedRoll(&hUnit->tSeed, 100) < nChance)
		{
			nLeft = StatsUnitGetValue(hWeapon, STATS_DURABILITY, 0) - nLoss;
			if (nLeft >= 0 && nLeft)
			{
				StatsUnitSetValue(hWeapon, STATS_DURABILITY, nLeft, 0);
#line 155
				SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hWeapon, 1, STATS_DURABILITY, nLeft, 0);
				return;
			}
			ITEMSModeBreakItem(ptGame, hUnit, hWeapon);
		}
	}
}

BOOL __fastcall SkillsAmaImpaleStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	UNIT *hWeapon;
	int nChance;
	int nLoss;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (SUnitIsHostile(ptGame, hUnit, hTarget))
	{
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
		if (tDamage.wFlags & 1)
		{
			nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
			tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, TRUE, NULL, 0, 0, nChance, 0, ptSkill->SrcDam);
			SkillsAmaSetConversion(hUnit, ptSkill, nSkill, nLevel, &tDamage);
			SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
			tDamage.dwFlags0 = 1;
			hWeapon = PlayerGetSkillWeapon(hUnit);
			if (hWeapon && ITEMSTestTypeHasDurability(hWeapon))
			{
				nChance = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
				nLoss = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel);
				SkillsAmaWearWeapon(ptGame, hUnit, hWeapon, nChance, nLoss);
			}
		}
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAmaStrafeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	UNIT *hTarget;
	int nRange;
	int nTargets;
	int nLowShots;
	int nTopShots;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	if (!SkillsHasThrowQuantity(hUnit))
	{
		PlrModeWearWeapons(ptGame, hUnit);
		PlrModeBreakItems(ptGame, hUnit);
		return FALSE;
	}
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	nTargets = 0;
	if (hTarget == NULL)
		hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, nRange, FIND_ANY, -1, &nTargets);
	else
		nTargets = SkillsCountAt(ptGame, hUnit, 0, 0, nRange, FIND_ANY);
	nLowShots = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel);
	nTopShots = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nLowShots > nTopShots)
		nLowShots = nTopShots;
	nTargets = D2Clamp(nTargets, nLowShots, nTopShots);
	SkillsSetNodeScratchC(hSkill, nTargets);
	if (hTarget)
	{
		SkillsSetNodeScratchD(hSkill, UnitGetType(hTarget));
		SkillsSetNodeScratchE(hSkill, UnitGetId(hTarget));
	}
	else
	{
		SkillsSetNodeScratchD(hSkill, UNIT_MONSTER);
		SkillsSetNodeScratchE(hSkill, -1);
	}
	SkillsUseThrowQuantity(ptGame, hUnit);
	return TRUE;
}

BOOL __fastcall SkillsAmaFendStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	UNIT *hTarget;
	int nReach;
	int nTargets;
	int nTopHits;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nReach = SkillsGetWeaponReach(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	nTargets = 0;
	if (hTarget == NULL)
	{
		hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, nReach, FIND_MELEE, -1, &nTargets);
		if (hTarget == NULL)
		{
			SkillsSetNodeScratchC(hSkill, 0);
			return TRUE;
		}
	}
	else
		nTargets = SkillsCountAt(ptGame, hUnit, 0, 0, nReach, FIND_MELEE);
	nTopHits = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nTargets >= nTopHits)
		nTargets = nTopHits;
	SkillsSetNodeScratchC(hSkill, nTargets);
	SkillsSetNodeScratchD(hSkill, UnitGetType(hTarget));
	SkillsSetNodeScratchE(hSkill, UnitGetId(hTarget));
	return TRUE;
}

BOOL __fastcall SkillsAmaMultiHitStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	UNIT *hTarget;
	int nReach;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nReach = SkillsGetWeaponReach(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
	{
		hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, nReach, FIND_MELEE, -1, NULL);
		if (hTarget == NULL)
		{
			SkillsSetNodeScratchC(hSkill, 0);
			return FALSE;
		}
	}
	SkillsSetNodeScratchC(hSkill, SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel));
	SkillsSetNodeScratchD(hSkill, UnitGetType(hTarget));
	SkillsSetNodeScratchE(hSkill, UnitGetId(hTarget));
	return TRUE;
}

BOOL __fastcall SkillsAmaLightningStrikeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nMin;
	int nMax;
	BYTE bScale;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!UnitGetSkillThirdCached(hUnit))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0, 0);
	if (tDamage.wFlags & 1)
	{
		nMin = SkillsCalcEMinByLevel(hUnit, nSkill, nLevel, 1);
		nMax = SkillsCalcEMaxByLevel(hUnit, nSkill, nLevel, 1);
		tDamage.nLightningDamage = SeedRoll(&hUnit->tSeed, nMax - nMin) + nMin;
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		SkillsAmaSetConversion(hUnit, ptSkill, nSkill, nLevel, &tDamage);
	}
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	return TRUE;
}

static BOOL __fastcall SkillsAmaAreaStateAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	SKILLSTATE tState;
	AMAAREASTATE *ptArg;

	ptArg = (AMAAREASTATE *)ptArea->pArg;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = ptArea->hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = ptArg->nSkill;
	tState.nLevel = ptArg->nLevel;
	tState.nDuration = ptArg->nDuration;
	tState.dwStatId = ptArg->nStat;
	tState.nStatValue = ptArg->nValue;
	tState.dwState = ptArg->nState;
	SkillsSetState(&tState);
	return TRUE;
}

BOOL __fastcall SkillsAmaAreaState(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	AMAAREASTATE tArg;
	SKILLSTXT *ptSkill;
	int nRange;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill && ptSkill->auratargetstate >= 0 && ptSkill->auratargetstate < sgptDataTables->nNumStates && ptSkill->aurastat[0] >= 0 && ptSkill->aurastat[0] < sgptDataTables->nNumStats)
	{
		tArg.nSkill = nSkill;
		tArg.nLevel = nLevel;
		tArg.nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
		tArg.nState = ptSkill->auratargetstate;
		tArg.nStat = ptSkill->aurastat[0];
		tArg.nValue = SkillsCalcSkillsFormula(hUnit, ptSkill->aurastatcalc[0], nSkill, nLevel);
		nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
#line 523
		SkillsForArea(ptGame, hUnit, 0, 0, nRange, ptSkill->aurafilter, SkillsAmaAreaStateAffect, &tArg, TRUE, D2_THIS_FILE, __LINE__);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAmaJab(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nType;
	int nToHit;
	BYTE bScale;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	nType = UnitGetType(hUnit);
	nToHit = SkillsCalcToHitByLevel(hUnit, nSkill, nLevel);
	if (nType == UNIT_MONSTER)
		MonsterEvalSetDamage(hUnit, MONMODE_SKILL1);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit, 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
		SkillsAmaSetConversion(hUnit, ptSkill, nSkill, nLevel, &tDamage);
		SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
	}
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	return TRUE;
}

static __inline int SkillsAmaGetArrow(UNIT *hUnit, SKILLSTXT *ptSkill)
{
	int nMissile;

	nMissile = ptSkill->srvmissilea;
	if (UnitGetItemFlagsWord(hUnit) != 1 && ptSkill->srvmissileb >= 0)
		nMissile = ptSkill->srvmissileb;
	return nMissile;
}

BOOL __fastcall SkillsAmaMultipleShot(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	int nCount;
	int nMiddle;
	int nSide;
	int nMissile;
	int nX;
	int nY;
	int nStepX;
	int nStepY;
	int nRest;
	int i;

	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return TRUE;
	nCount = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	nStepX = nX - UnitReadX(hUnit);
	nStepY = nY - UnitReadY(hUnit);
	SkillsStepLengthen(&nStepX, &nStepY);
	SkillsStepTurn(&nStepX, &nStepY);
	nX += -(nStepX * nCount / 2);
	nY += -(nStepY * nCount / 2);
	nMissile = SkillsAmaGetArrow(hUnit, ptSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	nMiddle = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel);
	if (!nMiddle)
		nMiddle = nCount;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS | MISSFLAG_ACTIVATE;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.nActivate = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	nSide = (nCount - nMiddle) / 2;
	tCreate.dwFlags |= MISSFLAG_LINKED;
	for (i = 0; i < nSide; i++)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		nX += nStepX;
		nY += nStepY;
	}
	tCreate.dwFlags &= ~MISSFLAG_LINKED;
	for (i = 0; i < nMiddle; i++)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		nX += nStepX;
		nY += nStepY;
	}
	nRest = nCount - nSide - nMiddle;
	tCreate.dwFlags |= MISSFLAG_LINKED;
	for (i = 0; i < nRest; i++)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		nX += nStepX;
		nY += nStepY;
	}
	return TRUE;
}

static void __fastcall SkillsStrafeModify(UNIT *hMissile, DWORD dwPercent)
{
	int nPercent;

	if (!dwPercent)
		return;
	nPercent = StatsUnitGetValue(hMissile, STATS_DAMAGEPERCENT, 0) + dwPercent;
	StatsUnitSetValue(hMissile, STATS_DAMAGEPERCENT, nPercent, 0);
}

BOOL __fastcall SkillsAmaGuidedArrow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	UNIT *hMissile;
	int nPercent;
	int nMissile;
	int nX;
	int nY;
	short nDX;
	short nDY;

	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	nMissile = SkillsAmaGetArrow(hUnit, ptSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.hTarget = hTarget;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	tCreate.eMissile = nMissile;
	if (nPercent)
		tCreate.pfnModify = SkillsStrafeModify;
	tCreate.dwModifyArg = nPercent;
	if (hTarget == NULL)
		tCreate.dwFlags = MISSFLAG_TARGETABS | MISSFLAG_ARRIVE;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		if (hTarget)
			MissileSetScratchFirst(hMissile, 1);
		else
			MissileSetScratchFirst(hMissile, 2);
		nDX = nX - UnitReadX(hUnit);
		nDY = nY - UnitReadY(hUnit);
		MissileSetScratchSecond(hMissile, nDY * 65536 + nDX);
	}
	return TRUE;
}

BOOL __fastcall SkillsAmaChargedStrike(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nCount;
	int nMissile;
	int nX;
	int nY;
	int nToX;
	int nToY;
	int i;

	SkillsSetDone(hUnit);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	nCount = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	nX = UnitReadX(hTarget);
	nY = UnitReadY(hTarget);
	nToX = nX * 2 - UnitReadX(hUnit);
	nToY = nY * 2 - UnitReadY(hUnit);
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nDX = nToX;
	tCreate.nDY = nToY;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.pfnModify = SkillsChargedBoltModify;
	for (i = 0; i < nCount; i++)
	{
		tCreate.dwModifyArg = i;
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

BOOL __fastcall SkillsAmaStrafe(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	void *hSkill;
	DWORD dwTargetId;
	UNIT *hTarget;
	UNIT *hNext;
	int nRange;
	int nLeft;
	int nMissile;
	int nPercent;
	int nX;
	int nY;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	nLeft = SkillsGetNodeScratchC(hSkill);
	if (!nLeft)
		return FALSE;
	dwTargetId = SkillsGetNodeScratchE(hSkill);
	hTarget = SUnitFind(ptGame, SkillsGetNodeScratchD(hSkill), dwTargetId);
	if (hTarget == NULL)
	{
		hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, nRange, FIND_ANY, dwTargetId, NULL);
		if (hTarget == NULL)
			return TRUE;
	}
	UnitSetTarget(hUnit, hTarget);
	nX = 0;
	nY = 0;
	SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
	nMissile = SkillsAmaGetArrow(hUnit, ptSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	nPercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit);
	tCreate.nY = UnitReadY(hUnit);
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	tCreate.pfnModify = SkillsStrafeModify;
	tCreate.dwModifyArg = nPercent;
	MissilesCreate(ptGame, &tCreate);
	nLeft--;
	SkillsSetNodeScratchC(hSkill, nLeft);
	if (nLeft <= 0)
		return FALSE;
	hNext = SkillsFindNextAt(ptGame, hUnit, 0, 0, nRange, FIND_ANY, UnitGetId(hTarget), NULL);
	if (hNext == NULL)
		return TRUE;
	SkillsSetNodeScratchD(hSkill, UnitGetType(hNext));
	SkillsSetNodeScratchE(hSkill, UnitGetId(hNext));
	SkillsSlowAnim(hUnit, SkillsReadParamSix(nSkill));
	return TRUE;
}

BOOL __fastcall SkillsAmaMultiHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	void *hSkill;
	DWORD dwTargetId;
	UNIT *hTarget;
	int nReach;
	int nLeft;
	BYTE bScale;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	nReach = SkillsGetWeaponReach(hUnit);
	dwTargetId = SkillsGetNodeScratchE(hSkill);
	hTarget = SUnitFind(ptGame, SkillsGetNodeScratchD(hSkill), dwTargetId);
	if (hTarget == NULL || !UnitTestPositionClear(hUnit, hTarget, 0))
	{
		hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, nReach, FIND_MELEE, dwTargetId, NULL);
		if (hTarget == NULL)
			return FALSE;
	}
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwDamagePercent = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
		if (ptSkill->EType > 0)
		{
			SkillsAmaSetConversion(hUnit, ptSkill, nSkill, nLevel, &tDamage);
			SkillsElemDamage(hUnit, &tDamage, nSkill, nLevel);
		}
	}
	bScale = ptSkill->SrcDam;
	if (!bScale)
		bScale = 128;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage, bScale);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 4);
	nLeft = SkillsGetNodeScratchC(hSkill) - 1;
	SkillsSetNodeScratchC(hSkill, nLeft);
	if (nLeft > 0)
	{
		hTarget = SkillsFindNextAt(ptGame, hUnit, 0, 0, nReach, FIND_MELEE, UnitGetId(hTarget), NULL);
		if (hTarget)
		{
			SkillsSetNodeScratchD(hSkill, UnitGetType(hTarget));
			SkillsSetNodeScratchE(hSkill, UnitGetId(hTarget));
			SkillsSlowAnim(hUnit, SkillsReadParamTwo(nSkill));
		}
	}
	return FALSE;
}

BOOL __fastcall SkillsAmaLightningStrike(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	MISSILECREATE tCreate;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	UNIT *hNext;
	UNIT *hMissile;
	int nRange;
	int nMissile;
	int nJumps;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	nRange = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[0], nSkill, nLevel);
	hNext = SkillsFindNextAt(ptGame, hUnit, UnitReadX(hTarget), UnitReadY(hTarget), nRange, FIND_ANY, UnitGetId(hTarget), NULL);
	if (hNext == NULL)
		return FALSE;
	nMissile = SkillsAssGetMissile(hUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	nJumps = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hTarget;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.nDX = UnitReadX(hNext);
	tCreate.nDY = UnitReadY(hNext);
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
		MissileSetScratchFirst(hMissile, nJumps);
	return TRUE;
}

BOOL __fastcall SkillsAmaDopplezon(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hPet;
	int nClass;
	int nMode;
	int nLife;
	int nUnitLevel;
	int nDuration;
	BYTE bPetType;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return FALSE;
	bPetType = ptSkill->pettype;
	if (bPetType >= sgptDataTables->nNumPetTypes)
		bPetType = 0;
	SkillsSetDone(hUnit);
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwClassId = nClass;
	tSummon.dwAiKind = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwMode = nMode;
	tSummon.dwPetType = bPetType;
	tSummon.nMaxPets = SkillsCalcSkillsFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return FALSE;
	UnitSetLinkedUnit(hPet, hUnit);
	nLife = StatsUnitCalcMaxHp(hUnit);
	nLife = UnitCalcPercent(nLife, SkillsCalcSkillsFormula(hUnit, ptSkill->calc[2], nSkill, nLevel), 100);
	StatsUnitSetValue(hPet, STATS_HITPOINTS, nLife, 0);
	StatsUnitSetValue(hPet, STATS_MAXHP, nLife, 0);
	nUnitLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	StatsUnitSetValue(hPet, STATS_LEVEL, nUnitLevel, 0);
	SkillsNecSetPetLevel(ptGame, hUnit, hPet, 0, nLevel);
	SkillsNecSetUpPet(ptGame, hUnit, hPet, nSkill, nLevel, 0);
	nDuration = SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel);
	EventAdd(ptGame, hPet, EVENT_DIE, ptGame->nFrame + nDuration, 0, 0);
	MonsterUniqueAddMod(ptGame, hPet, UNIQUEMOD_TIMED, FALSE);
	UnitAddAnimOverlay(hPet, OVERLAY_DOPLLEZON_APPEAR, 0);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsAmaValkyrie(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hPet;
	int nClass;
	int nMode;
	BYTE bPetType;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nClass = SkillsGetSummonClass(hUnit, 0, nSkill, nLevel, &nMode, NULL, NULL);
	if (nClass < 0)
		return FALSE;
	bPetType = ptSkill->pettype;
	if (bPetType >= sgptDataTables->nNumPetTypes)
		bPetType = 0;
	SkillsSetDone(hUnit);
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwClassId = nClass;
	tSummon.dwAiKind = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwMode = nMode;
	tSummon.dwPetType = bPetType;
	tSummon.nMaxPets = SkillsCalcSkillsFormula(hUnit, ptSkill->petmax, nSkill, nLevel);
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet == NULL)
		return FALSE;
	SkillsNecSetPetLevel(ptGame, hUnit, hPet, 0, nLevel);
	SkillsNecSetUpPet(ptGame, hUnit, hPet, nSkill, nLevel, SkillsCalcSkillsFormula(hUnit, ptSkill->calc[1], nSkill, nLevel));
	EventRemoveByType(ptGame, hPet, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hPet, EVENT_RUN_AI, ptGame->nFrame + 20, 0, 0);
	StatsUnitSetActiveStateBit(hPet, STATE_VALKYRIE, 1);
	UnitSetLinkedUnit(hPet, hUnit);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}
