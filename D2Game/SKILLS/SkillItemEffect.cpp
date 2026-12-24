/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\SkillItemEffect.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "SkillItemEffect.h"
#include "Skills.h"

#define TELEPORT_TRIES			10
#define TELEPORT_RANGE			20

#define ITEMTARGET_SELF			1
#define ITEMTARGET_RANDOMSPOT	2
#define ITEMTARGET_CORPSE		3
#define ITEMTARGET_ATTACKER		4

BOOL __fastcall SkillsItemEffectRandomSpot(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	GAMEROOM *hRoom;
	D2SEED *ptSeed;
	DWORD dwPattern;
	DWORD dwMask;
	int nUnitX;
	int nUnitY;
	int nX;
	int nY;
	int i;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	nUnitX = UnitReadX(hUnit);
	nUnitY = UnitReadY(hUnit);
	ptSeed = &hUnit->tSeed;
	if (ptSeed == NULL)
		return FALSE;
	dwPattern = PathGetCollisionPatternByUnit(hUnit);
	dwMask = PathGetCollisionMask(hUnit->ptPath);
	for (i = 0; i < TELEPORT_TRIES; i++)
	{
		nX = nUnitX + SeedRoll(ptSeed, TELEPORT_RANGE * 2) - TELEPORT_RANGE;
		nY = nUnitY + SeedRoll(ptSeed, TELEPORT_RANGE * 2) - TELEPORT_RANGE;
		if (!CollisnTestPattern(hRoom, nX, nY, dwPattern, dwMask))
		{
			PathSetTargetCoord(hUnit->ptPath, nX, nY);
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall SkillsItemEffectCorpse(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, DWORD *peType, DWORD *pdwId)
{
	UNIT *hTarget;
	UNIT *hCorpse;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	hCorpse = SkillsFindCorpseNear(hUnit, hTarget, nSkill, nLevel);
	if (hCorpse == NULL)
		return FALSE;
	UnitSetTarget(hUnit, hCorpse);
	if (peType != NULL)
	{
		*peType = UnitGetType(hCorpse);
		*pdwId = UnitGetId(hCorpse);
	}
	return TRUE;
}

BOOL __fastcall SkillsItemEffectAttacker(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, DWORD *peType, DWORD *pdwId)
{
	UNIT *hAttacker;

	if (SUnitGetTarget(ptGame, hUnit) == NULL)
	{
		hAttacker = SUnitGetLastAttacker(ptGame, hUnit);
		UnitSetTarget(hUnit, hAttacker);
		if (peType != NULL)
		{
			*peType = UnitGetType(hAttacker);
			*pdwId = UnitGetId(hAttacker);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsItemEffectDo(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, UNIT *hTarget, int nX, int nY, DWORD *peType, DWORD *pdwId, int *pnX, int *pnY, BOOL fItemEffect)
{
	SKILLSTXT *ptSkill;
	UNIT *hOldTarget;
	int nOldX;
	int nOldY;
	BOOL fOldFlag;
	BOOL fDone;

	ptSkill = SkillsGetRec(nSkill);
	if (nSkill == 0)
		return FALSE;
	if (!ptSkill->itemeffect)
		return FALSE;
	hOldTarget = SUnitGetTarget(ptGame, hUnit);
	nOldX = PathGetTargetX(hUnit->ptPath);
	nOldY = PathGetTargetY(hUnit->ptPath);
	fOldFlag = (hUnit->dwFlags0 & UNITFLAG0_SKILLDONE) != 0;
	if (hTarget != NULL)
		UnitSetTarget(hUnit, hTarget);
	else
		PathSetTargetCoord(hUnit->ptPath, nX, nY);
	if (peType != NULL)
	{
		*peType = UNIT_NONE;
		*pdwId = -1;
	}
	if (pnX != NULL)
	{
		*pnX = 0;
		*pnY = 0;
	}
	fDone = FALSE;
	switch (ptSkill->ItemTarget)
	{
	case ITEMTARGET_SELF:
		UnitSetTarget(hUnit, hUnit);
		if (peType != NULL)
		{
			*peType = UnitGetType(hUnit);
			*pdwId = UnitGetId(hUnit);
		}
		break;
	case ITEMTARGET_RANDOMSPOT:
		if (!SkillsItemEffectRandomSpot(ptGame, hUnit, nSkill, nLevel))
			goto restore;
		if (pnX != NULL)
			*pnX = PathGetTargetX(hUnit->ptPath);
		if (pnY != NULL)
			*pnY = PathGetTargetY(hUnit->ptPath);
		break;
	case ITEMTARGET_CORPSE:
		if (!SkillsItemEffectCorpse(ptGame, hUnit, nSkill, nLevel, peType, pdwId))
			goto restore;
		break;
	case ITEMTARGET_ATTACKER:
		if (!SkillsItemEffectAttacker(ptGame, hUnit, nSkill, nLevel, peType, pdwId))
			goto restore;
		break;
	}
	if ((ptSkill->abFlags[4] & gdwBitMasks[1]) && !SkillsStartSkill(ptGame, hUnit, nSkill, nLevel, TRUE))
		goto restore;
	fDone = SkillsDispatch(ptGame, hUnit, nSkill, nLevel, FALSE, TRUE, fItemEffect);
restore:
	if (hOldTarget != NULL)
		UnitSetTarget(hUnit, hOldTarget);
	else
		PathSetTargetCoord(hUnit->ptPath, nOldX, nOldY);
	if (fOldFlag)
		hUnit->dwFlags0 |= UNITFLAG0_SKILLDONE;
	else
		hUnit->dwFlags0 &= ~UNITFLAG0_SKILLDONE;
	return fDone;
}

BOOL __fastcall SkillsItemEffectOn(UNIT *hUnit, int nSkill, int nLevel, UNIT *hTarget, BOOL fItemEffect)
{
	GAME *ptGame;
	DWORD eType;
	DWORD dwId;
	int nX;
	int nY;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return FALSE;
	if (StatsGetState(hUnit, STATE_UNINTERRUPTABLE))
		return FALSE;
	eType = UNIT_NONE;
	dwId = -1;
	if (!SkillsItemEffectDo(ptGame, hUnit, nSkill, nLevel, hTarget, 0, 0, &eType, &dwId, &nX, &nY, fItemEffect))
		return FALSE;
	if (eType == UNIT_NONE)
	{
		eType = UnitGetType(hTarget);
		dwId = UnitGetId(hTarget);
	}
	SUnitMsgItemEffectOn(hUnit, nSkill, nLevel, eType, dwId, fItemEffect);
	return TRUE;
}

BOOL __fastcall SkillsItemEffectAt(UNIT *hUnit, int nSkill, int nLevel, int nX, int nY, BOOL fItemEffect)
{
	GAME *ptGame;
	DWORD eType;
	DWORD dwId;
	int nNewX;
	int nNewY;

	if (hUnit == NULL)
		return FALSE;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL)
		return FALSE;
	if (StatsGetState(hUnit, STATE_UNINTERRUPTABLE))
		return FALSE;
	nNewX = 0;
	nNewY = 0;
	if (!SkillsItemEffectDo(ptGame, hUnit, nSkill, nLevel, NULL, nX, nY, &eType, &dwId, &nNewX, &nNewY, fItemEffect))
		return FALSE;
	if (!nNewX)
	{
		nNewX = nX;
		nNewY = nY;
	}
	SUnitMsgItemEffectAt(hUnit, nSkill, nLevel, nNewX, nNewY, fItemEffect);
	return TRUE;
}
