/* The statement logic of all functions but SkillsSorOnMissileMadeSetPath follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Skills\\SkillsSor.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"
#include "SkillFuncs.h"
#include "../UNIT/UnitEvent.h"

#define SKILLSSOR_TESTMISSILE(nMissile)	((nMissile) >= 0 && (nMissile) < sgptDataTables->nNumMissiles)
#define STATE_INFERNO	12
#define STATE_BLAZE		13

static void __fastcall SkillsSorOnStateListEnd(UNIT *ptUnit, DWORD dwState, STATLIST *hList);

void __fastcall SkillsSorOnMissileMadeSetPath(UNIT *ptMissile, DWORD dwMissileIndex)
{
	struct PATH *ptPath;
	int nRange;

	if (!ptMissile)
		return;
	nRange = MissileGetRange(ptMissile);
	if (nRange >= 78)
	{
		nRange = 77;
		MissileSetRange(ptMissile, nRange);
		MissileSetRangeLeft(ptMissile, nRange);
	}
	ptPath = ptMissile->ptPath;
	SeedSet(&ptMissile->tSeed, PathGetTargetX(ptPath) + dwMissileIndex);
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nRange);
	PathCompute(ptPath, ptMissile, 0);
}

BOOL __fastcall SkillsSorChargedBoltDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nCount;
	int i;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	nCount = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 0x21;
	tArgs.hSource = ptUnit;
	tArgs.nX = ClientUnitGetX(ptUnit);
	tArgs.nY = ClientUnitGetY(ptUnit);
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	tArgs.pfnModify = SkillsSorOnMissileMadeSetPath;
	if (!SkillsGetAim(ptUnit, &tArgs.nDX, &tArgs.nDY))
		return FALSE;
	for (i = 0; i < nCount; i++)
	{
		tArgs.dwModifyArg = i;
		MissileSpawnFromArgs(&tArgs);
	}
	return TRUE;
}

static void __fastcall SkillsSorOnStateListEnd(UNIT *ptUnit, DWORD dwState, STATLIST *hList)
{
	StatsUnitSetActiveStateBit(ptUnit, dwState, 0);
}

BOOL __fastcall SkillsSorInfernoStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	STATLIST *hList;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (!StatsGetState(ptUnit, STATE_INFERNO))
	{
		if (ptSkill->prgoverlay > 0 && ptSkill->prgoverlay < sgptDataTables->nNumOverlays)
			GfxUnitAddOverlay(ptUnit, ptSkill->prgoverlay, 2, 0, 0, 0, 0, 0);
		if (ptSkill->prgsound > 0)
			SoundInstCreateOrReuse(ptSkill->prgsound, NULL, 0, 0, 0);
	}
	hList = StatsFindListByState(ptUnit, STATE_INFERNO);
	if (!hList)
	{
		hList = StatsAllocList(0, 2, 21, UnitGetType(ptUnit), UnitGetId(ptUnit));
		if (!hList)
			return FALSE;
		StatsUnitLinkList(ptUnit, hList, TRUE);
		StatsSetListRemoveCallback(hList, SkillsSorOnStateListEnd);
		StatsSetListState(hList, STATE_INFERNO);
		StatsUnitSetActiveStateBit(ptUnit, STATE_INFERNO, 1);
		return TRUE;
	}
	UnitSetAnimSequencePos(ptUnit, 8);
	ptUnit->nAnimLength = 1280;
	StatsSetListEndFrame(hList, 7);
	return TRUE;
}

void __fastcall SkillsSorSetFlameAnimRate(UNIT *ptMissile, int nRange)
{
	PTMISSILESTXT ptStats;

	if (UnitGetType(ptMissile) != UNIT_MISSILE || !nRange)
		return;
	ptStats = DataTblsGetMissiles(ptMissile->dwClassId);
	if (!ptStats)
		return;
	UnitSetMissileAnimRate(ptMissile, (ptStats->AnimLen << 8) / nRange);
}

UNIT *__fastcall SkillsSorSpawnInfernoFlame(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	int nMissile;
	int nOther;
	int nRange;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return NULL;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return NULL;
	nOther = SKILL_CLTMISSILE(ptSkill, 2);
	if (!SKILLSSOR_TESTMISSILE(nOther))
		nOther = -1;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return NULL;
	if (nOther >= 0 && ClientSeedRand(&ptUnit->tSeed, 2))
		nMissile = nOther;
	nRange = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nRange < 1)
		nRange = 1;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 0x8020;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.dwMissile = nMissile;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	tArgs.nRange = nRange;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	SkillsSorSetFlameAnimRate(ptMissile, nRange);
	if (StatsGetState(ptUnit, STATE_INFERNO))
	{
		if (ptUnit->hAnimSequence)
		{
			UnitSetAnimSequencePos(ptUnit, 8);
			ptUnit->nAnimLength = 1280;
		}
		else
			ptUnit->nAnimPos = (ptUnit->nAnimPos & ~255) - 512;
	}
	return ptMissile;
}

BOOL __fastcall SkillsSorInfernoDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	return SkillsSorSpawnInfernoFlame(ptUnit, nSkill, nLevel) != NULL;
}

BOOL __fastcall SkillsSorTelekinesisStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptTarget;
	GAMEROOM *hRoom;
	int nRange;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	nRange = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel);
	nRange *= nRange;
	if (PathDistanceSquared(ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget)) > nRange)
		return FALSE;
	switch ((int)UnitGetType(ptTarget))
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		hRoom = UnitGetPathRoom(ptUnit);
		if (!hRoom || DungeonRoomIsTown(hRoom))
			return FALSE;
		hRoom = UnitGetPathRoom(ptTarget);
		if (!hRoom || DungeonRoomIsTown(hRoom))
			return FALSE;
		if (!UnitTestSelectEnemy(ptUnit, ptTarget))
			return FALSE;
		break;
	}
	return TRUE;
}

BOOL __fastcall SkillsSorNovaDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nVelocity;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	nVelocity = MissileTblsGetVel(nMissile, nLevel);
	nVelocity += SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel);
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, nMissile, -1, nSkill, nLevel, nVelocity);
	return TRUE;
}

BOOL __fastcall SkillsSorFireWallDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	PTMISSILESTXT ptStats;
	GAMEROOM *hRoom;
	int nMissile;
	int nMiddle;
	int nDX;
	int nDY;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	ptStats = DataTblsGetMissiles(nMissile);
	if (!ptStats)
		return FALSE;
	nMiddle = ptStats->SubMissile[0];
	if (!SKILLSSOR_TESTMISSILE(nMiddle))
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	if (!SkillsTestMissileAimFree(ptUnit, nMissile))
		return FALSE;
	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return FALSE;
	hRoom = DLightMapFindRoom(hRoom, nX, nY);
	if (!SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_InTown) && DungeonRoomIsTown(hRoom))
		return FALSE;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 0x21;
	tArgs.hSource = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	nDX = ClientUnitGetX(ptUnit) - nX;
	nDY = ClientUnitGetY(ptUnit) - nY;
	tArgs.nDX = nX - nDY;
	tArgs.nDY = nY + nDX;
	MissileSpawnFromArgs(&tArgs);
	tArgs.nDX = nX + nDY;
	tArgs.nDY = nY - nDX;
	MissileSpawnFromArgs(&tArgs);
	tArgs.nDX = 0;
	tArgs.nDY = 0;
	tArgs.dwFlags = 1;
	tArgs.dwMissile = nMiddle;
	MissileSpawnFromArgs(&tArgs);
	return TRUE;
}

BOOL __fastcall SkillsSorChainLightningDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	int nMissile;
	int nJumps;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	nJumps = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	ptMissile = SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
	if (!ptMissile)
		return FALSE;
	MissileSetScratchFirst(ptMissile, nJumps);
	return TRUE;
}

BOOL __fastcall SkillsSorChainFromTargetDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	UNIT *ptTarget;
	int nMissile;
	int nJumps;
	int nDX;
	int nDY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	nJumps = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	nDX = 0;
	nDY = 0;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		nDX = ClientUnitGetX(ptTarget) - ClientUnitGetX(ptUnit);
		nDY = ClientUnitGetY(ptTarget) - ClientUnitGetY(ptUnit);
	}
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 0x21;
	tArgs.hSource = ptUnit;
	tArgs.nX = ClientUnitGetX(ptUnit) + nDX;
	tArgs.nY = ClientUnitGetY(ptUnit) + nDY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	if (!SkillsGetAim(ptUnit, &tArgs.nDX, &tArgs.nDY) || !tArgs.nDX || !tArgs.nDY)
		return FALSE;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (!ptMissile)
		return FALSE;
	MissileSetScratchFirst(ptMissile, nJumps);
	return TRUE;
}

BOOL __fastcall SkillsSorAtFreeAimDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	int nMissile;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	if (!SkillsTestMissileAimFree(ptUnit, nMissile))
		return FALSE;
	return SkillsSpawnMissileAtAim(ptUnit, nMissile, nSkill, nLevel) != NULL;
}

BOOL __fastcall SkillsSorHydraStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	GAMEROOM *hRoom;
	int nX;
	int nY;

	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	hRoom = DLightMapFindRoom(hRoom, nX, nY);
	if (!hRoom)
		return FALSE;
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (!SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_InTown) && DungeonRoomIsTown(hRoom))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsSorTowardAimDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	int nMissile;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	return SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel) != NULL;
}

void __fastcall SkillsSorUpdateBlaze(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	STATLIST *hList;
	int nSkill;
	int nLevel;
	int nMissile;
	int nX;
	int nY;

	if (!ptUnit->ptPath)
		return;
	if (!StepTestSquareCrossed(ptUnit->ptPath))
		return;
	hList = StatsFindListByState(ptUnit, STATE_BLAZE);
	if (!hList)
		return;
	nSkill = StatsListGetValueA(hList, 350, 0);
	nLevel = StatsListGetValueA(hList, 351, 0);
	if (nSkill <= 0 || nSkill >= sgptDataTables->nNumSkills)
		return;
	if (nLevel < 0)
		nLevel = 1;
	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return;
	if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
		return;
	nX = ClientUnitGetX(ptUnit);
	nY = ClientUnitGetY(ptUnit);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 0x21;
	tArgs.hSource = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (SKILL_CLTMISSILE(ptSkill, 2) >= 0)
	{
		if (SKILL_CLTMISSILE(ptSkill, 3) >= 0)
		{
			switch (ClientSeedRand(&ptUnit->tSeed, 3))
			{
			case 0:
				tArgs.dwMissile = SKILL_CLTMISSILE(ptSkill, 2);
				MissileSpawnFromArgs(&tArgs);
				return;
			case 1:
				tArgs.dwMissile = SKILL_CLTMISSILE(ptSkill, 3);
				break;
			}
		}
		else if (!ClientSeedRand(&ptUnit->tSeed, 2))
			tArgs.dwMissile = SKILL_CLTMISSILE(ptSkill, 2);
	}
	MissileSpawnFromArgs(&tArgs);
}

BOOL __fastcall SkillsSorThunderStormDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	UNIT *ptTarget;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (!ptUnit)
		return FALSE;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptUnit;
	tArgs.nX = ClientUnitGetX(ptTarget);
	tArgs.nY = ClientUnitGetY(ptTarget);
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
	{
		ParticleSetPlace(ptMissile, 0, 0, 280);
		ParticleSetSpeed(ptMissile, 0, 0, -40, 1);
	}
	EnvStartLightning(FALSE);
	if (ptSkill->prgoverlay > 0)
		GfxUnitAddOverlay(ptTarget, ptSkill->prgoverlay, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

int __fastcall SkillsSorOnHitReturnFire(int nEvent, UNIT *ptUnit, UNIT *ptOther, DWORD dwArg, DWORD dwSkill, DWORD dwLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	PTMISSILESTXT ptStats;
	UNIT *ptOwner;
	int nMissile;

	if (nEvent)
		return 0;
	if (!ptUnit || !ptOther)
		return 0;
	ptOwner = UnitFindReferenced(ptOther);
	if (!ptOwner)
		return 0;
	if (!UnitTestSelectEnemy(ptUnit, ptOwner))
		return 0;
	ptStats = DataTblsGetMissiles(ptOther->dwClassId);
	if (!SKILLS_TESTFLAG(ptStats, MISSILESTXT_FLAG_ReturnFire))
		return 0;
	ptSkill = DataTblsGetSkills(dwSkill);
	if (!ptSkill)
		return 0;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return 0;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 32;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nSkill = dwSkill;
	tArgs.nLevel = dwLevel;
	tArgs.dwMissile = nMissile;
	tArgs.nDX = ClientUnitGetX(ptOwner);
	tArgs.nDY = ClientUnitGetY(ptOwner);
	MissileSpawnFromArgs(&tArgs);
	if (ptSkill->cltoverlaya >= 0 && ptSkill->cltoverlaya < sgptDataTables->nNumOverlays)
		GfxUnitAddOverlay(ptUnit, ptSkill->cltoverlaya, 2, 0, 0, 0, 0, 0);
	return 1;
}

BOOL __fastcall SkillsSorSparkleDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	D2SEED *ptSeed;
	SKILL *hSkill;
	int nMissile;
	int nPause;
	int nRadius;
	int nHeight;
	int nTurn;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSSOR_TESTMISSILE(nMissile))
		return FALSE;
	hSkill = SkillsFindByKeyAnyItem(ptUnit, nSkill);
	if (!hSkill)
		return FALSE;
	nPause = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel);
	if (nPause <= 0)
		return FALSE;
	nRadius = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[1], nSkill, nLevel);
	if (nRadius <= 0)
		return FALSE;
	nHeight = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[2], nSkill, nLevel);
	if (nHeight <= 0)
		return FALSE;
	nTurn = SkillsGetNodeScratchC(hSkill);
	SkillsSetNodeScratchC(hSkill, nTurn + 1);
	if (nTurn % nPause)
		return TRUE;
	ptSeed = (D2SEED *)&ptUnit->tSeed;
	if (!ptSeed)
		return FALSE;
	nX = ClientUnitGetX(ptUnit) + ClientSeedRand(ptSeed, nRadius * 2 + 1) - nRadius;
	nY = ClientUnitGetY(ptUnit) + ClientSeedRand(ptSeed, nRadius * 2 + 1) - nRadius;
	SkillsMissileArc(ptUnit, nMissile, 0, 0, nX, nY, nSkill, nLevel, ClientSeedRand(ptSeed, nHeight));
	return TRUE;
}
