/* The statement logic of all functions that 1.10 changed follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Skills\\SkillsAma.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"
#include "SkillFuncs.h"
#include "../MinMax.h"

BOOL __fastcall SkillsAmaStartWithAmmo(UNIT *ptUnit, int nSkill, int nLevel)
{
	return SkillsTestWeaponUsable(ptUnit) != 0;
}

BOOL __fastcall SkillsAmaJabStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, 0);
	return TRUE;
}

BOOL __fastcall SkillsAmaStrafeStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	SKILL *hSkill;
	UNIT *ptTarget;
	int nRange;
	int nFound;
	int nLeast;
	int nMost;

	if (!SkillsTestWeaponUsable(ptUnit))
		return FALSE;
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nRange = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	ptTarget = UnitFindPathTarget(ptUnit);
	nFound = 0;
	if (!ptTarget)
		ptTarget = SkillsFindNextUnitNear(ptUnit, 0, 0, nRange, 3, -1, &nFound);
	else
		nFound = SkillsCountUnitsNear(ptUnit, 0, 0, nRange, 3);
	nLeast = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[2], nSkill, nLevel);
	nMost = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nLeast > nMost)
		nLeast = nMost;
	nFound = D2Min(D2Max(nFound, nLeast), nMost);
	SkillsSetNodeScratchC(hSkill, nFound);
	if (ptTarget)
	{
		SkillsSetNodeScratchD(hSkill, UnitGetType(ptTarget));
		SkillsSetNodeScratchE(hSkill, UnitGetId(ptTarget));
	}
	else
	{
		SkillsSetNodeScratchD(hSkill, 1);
		SkillsSetNodeScratchE(hSkill, -1);
	}
	if (ptTarget)
		PathTurnToSquare(ptUnit->ptPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), 0);
	return TRUE;
}

BOOL __fastcall SkillsAmaFendStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	SKILL *hSkill;
	UNIT *ptTarget;
	int nReach;
	int nFound;
	int nMost;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nReach = SkillsGetWeaponReach(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	nFound = 0;
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitNear(ptUnit, 0, 0, nReach, 131075, -1, &nFound);
		if (!ptTarget)
		{
			SkillsSetNodeScratchC(hSkill, 0);
			return TRUE;
		}
	}
	else
		nFound = SkillsCountUnitsNear(ptUnit, 0, 0, nReach, 131075);
	nMost = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	nFound = min(nFound, nMost);
	SkillsSetNodeScratchC(hSkill, nFound);
	PathTurnToSquare(ptUnit->ptPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), 0);
	SkillsSetNodeScratchD(hSkill, UnitGetType(ptTarget));
	SkillsSetNodeScratchE(hSkill, UnitGetId(ptTarget));
	return TRUE;
}

BOOL __fastcall SkillsAmaMeleeHitsStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	SKILL *hSkill;
	UNIT *ptTarget;
	int nReach;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nReach = SkillsGetWeaponReach(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitNear(ptUnit, 0, 0, nReach, 131075, -1, NULL);
		if (!ptTarget)
		{
			SkillsSetNodeScratchC(hSkill, 0);
			return TRUE;
		}
	}
	SkillsSetNodeScratchC(hSkill, SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel));
	PathTurnToSquare(ptUnit->ptPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), 0);
	SkillsSetNodeScratchD(hSkill, UnitGetType(ptTarget));
	SkillsSetNodeScratchE(hSkill, UnitGetId(ptTarget));
	return TRUE;
}

BOOL __fastcall SkillsAmaJabDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;

	if (ptUnit->bAnimEvent == 3)
	{
		ptSkill = DataTblsGetSkills(nSkill);
		if (!ptSkill)
			return FALSE;
		if (UnitGetType(ptUnit) == UNIT_PLAYER && ptSkill->dosound_a > 0)
			SoundInstCreateOrReuse(ptSkill->dosound_a, ptUnit, 0, 0, 0);
		if (UnitGetType(ptUnit) == UNIT_MONSTER && ptSkill->dosound_b > 0)
			SoundInstCreateOrReuse(ptSkill->dosound_b, ptUnit, 0, 0, 0);
	}
	return TRUE;
}

int SkillsAmaGetBowMissile(UNIT *ptUnit, PTSKILLSTXT ptSkill) /* FIT: external and not inline, so that an uncalled copy is there; chosen for the fold order, no witness in 1.10 */
{
	int nMissile;

	nMissile = ptSkill->cltmissilea;
	if (UnitGetItemFlagsWord(ptUnit) != 1 && ptSkill->cltmissileb >= 0)
		nMissile = ptSkill->cltmissileb;
	return nMissile;
}

BOOL __fastcall SkillsAmaMultipleShotDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	CMISSILEARGS tArgs;
	int nMissile;
	int nCount;
	int nX;
	int nY;
	int nStepX;
	int nStepY;
	int i;

	SkillsMarkDone(ptUnit);
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAmaGetBowMissile(ptUnit, ptSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	nCount = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nStepX = nX - ClientUnitGetX(ptUnit);
	nStepY = nY - ClientUnitGetY(ptUnit);
	SkillsCalcStepLonger(&nStepX, &nStepY);
	SkillsCalcStepTurnShort(&nStepX, &nStepY);
	nX -= nStepX * nCount / 2;
	nY -= nStepY * nCount / 2;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 2080;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	tArgs.nActivate = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[1], nSkill, nLevel);
	for (i = 0; i < nCount; i++)
	{
		tArgs.nDX = nX;
		tArgs.nDY = nY;
		MissileSpawnFromArgs(&tArgs);
		nX += nStepX;
		nY += nStepY;
	}
	return TRUE;
}

BOOL __fastcall SkillsAmaGuidedArrowDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	CMISSILEARGS tArgs;
	UNIT *ptTarget;
	UNIT *ptMissile;
	int nMissile;
	int nOffX, nOffY;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	SkillsMarkDone(ptUnit);
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 32;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.hTarget = ptTarget;
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	if (!ptTarget)
		tArgs.dwFlags = 1056;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
	{
		if (ptTarget)
			MissileSetScratchFirst(ptMissile, 1);
		else
			MissileSetScratchFirst(ptMissile, 2);
		nOffX = nX - ClientUnitGetX(ptUnit);
		nOffY = nY - ClientUnitGetY(ptUnit);
		MissileSetScratchSecond(ptMissile, ((short)nOffY << 16) + (short)nOffX);
	}
	return TRUE;
}

BOOL __fastcall SkillsAmaChargedStrikeDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	CMISSILEARGS tArgs;
	UNIT *ptTarget;
	int nMissile;
	int nCount;
	int nX;
	int nY;
	int nFromX;
	int nFromY;
	int i;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	nX = ClientUnitGetX(ptTarget);
	nY = ClientUnitGetY(ptTarget);
	nFromX = nX * 2 - ClientUnitGetX(ptUnit);
	nFromY = ClientUnitGetY(ptUnit);
	nCount = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 33;
	tArgs.hSource = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDX = nFromX;
	tArgs.nDY = nY * 2 - nFromY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	tArgs.pfnModify = SkillsSorOnMissileMadeSetPath;
	for (i = 0; i < nCount; i++)
	{
		tArgs.dwModifyArg = i;
		MissileSpawnFromArgs(&tArgs);
	}
	return TRUE;
}

BOOL __fastcall SkillsAmaStrafeDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	CMISSILEARGS tArgs;
	SKILL *hSkill;
	UNIT *ptTarget;
	int nLeft;
	int nRange;
	DWORD dwTargetId;
	int nMissile;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nLeft = SkillsGetNodeScratchC(hSkill);
	if (nLeft <= 0)
		return FALSE;
	nRange = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	dwTargetId = SkillsGetNodeScratchE(hSkill);
	ptTarget = UnitGetFromId(dwTargetId, SkillsGetNodeScratchD(hSkill));
	if (!ptTarget)
		ptTarget = SkillsFindNextUnitNear(ptUnit, 0, 0, nRange, 3, dwTargetId, NULL);
	if (ptTarget)
		UnitSetTarget(ptUnit, ptTarget);
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nMissile = SkillsAmaGetBowMissile(ptUnit, ptSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 33;
	tArgs.hSource = ptUnit;
	tArgs.nX = ClientUnitGetX(ptUnit);
	tArgs.nY = ClientUnitGetY(ptUnit);
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	MissileSpawnFromArgs(&tArgs);
	nLeft--;
	SkillsSetNodeScratchC(hSkill, nLeft);
	if (nLeft <= 0)
		return TRUE;
	if (ptTarget)
		dwTargetId = ptTarget->dwId;
	else
		dwTargetId = -1;
	ptTarget = SkillsFindNextUnitNear(ptUnit, 0, 0, nRange, 3, dwTargetId, NULL);
	if (!ptTarget)
		return FALSE;
	PathTurnToSquare(ptUnit->ptPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), 0);
	SkillsSetNodeScratchD(hSkill, UnitGetType(ptTarget));
	SkillsSetNodeScratchE(hSkill, UnitGetId(ptTarget));
	SkillsSetMissileSlowerByPercent(ptUnit, SkillsGetParam(nSkill, 5));
	return TRUE;
}

BOOL __fastcall SkillsAmaFendDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	UNIT *ptTarget;
	DWORD dwTargetId;
	int nReach;
	int nHitClass;
	int nLeft;
	int nUsed;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	dwTargetId = SkillsGetNodeScratchE(hSkill);
	ptTarget = UnitGetFromId(dwTargetId, SkillsGetNodeScratchD(hSkill));
	nReach = SkillsGetWeaponReach(ptUnit);
	if (!ptTarget || !UnitTestPositionClear(ptUnit, ptTarget, 0))
	{
		ptTarget = SkillsFindNextUnitNear(ptUnit, 0, 0, nReach, 131075, dwTargetId, NULL);
		if (!ptTarget)
			return FALSE;
	}
	nLeft = SkillsGetNodeScratchC(hSkill) - 1;
	SkillsSetNodeScratchC(hSkill, nLeft);
	if (nLeft <= 0)
		return TRUE;
	ptTarget = SkillsFindNextUnitNear(ptUnit, 0, 0, nReach, 131075, UnitGetId(ptTarget), NULL);
	if (!ptTarget)
		return FALSE;
	PathTurnToSquare(ptUnit->ptPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), 0);
	SkillsSetNodeScratchD(hSkill, UnitGetType(ptTarget));
	SkillsSetNodeScratchE(hSkill, UnitGetId(ptTarget));
#line 592
	nUsed = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	SkillsSetMissileSlowerByPercent(ptUnit, SkillsGetParam(nUsed, 1));
	nHitClass = UnitGetStateByte(ptUnit);
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, nHitClass), ptUnit, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsAmaLightningStrikeDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	CMISSILEARGS tArgs;
	UNIT *ptTarget;
	UNIT *ptNext;
	UNIT *ptMissile;
	int nMissile;
	int nRange;
	int nJumps;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	nRange = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	ptNext = SkillsFindNextUnitNear(ptUnit, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), nRange, 3, UnitGetId(ptTarget), NULL);
	if (!ptNext)
		return FALSE;
	nJumps = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[1], nSkill, nLevel);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 32;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptTarget;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	tArgs.nDX = ClientUnitGetX(ptNext);
	tArgs.nDY = ClientUnitGetY(ptNext);
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
		MissileSetScratchFirst(ptMissile, nJumps);
	return TRUE;
}
