/* The statement logic of all functions follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\Skills\\SkillsNec.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"
#include "SkillFuncs.h"

#define SKILLSNEC_TESTMISSILE(nMissile) ((nMissile) >= 0 && (nMissile) < sgptDataTables->nNumMissiles)
#define SKILLSNEC_TESTMISSILETWO(nMissile) ((nMissile) > 0 && (nMissile) < sgptDataTables->nNumMissiles)

BOOL __fastcall SkillsNecMissileStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 3);
	if (SKILLSNEC_TESTMISSILE(nMissile))
		SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsNecCurseDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	LIGHT *ptLight;
	int nMissile;
	int nRadius;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSNEC_TESTMISSILE(nMissile))
		return FALSE;
	SkillsMarkDone(ptUnit);
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nRadius = SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel) - 3;
	if (nRadius < 2)
		nRadius = 2;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = 191;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (!ptMissile)
		return FALSE;
	UnitDestroyLight(ptMissile);
	ptLight = DLightMapCreateLight(ptMissile, 1, 1, 255, 255, 0, 0);
	if (ptLight)
	{
		DLightMapSetRadius(ptLight, nRadius);
		ptMissile->field_84 = (DWORD)ptLight;
	}
	MissileSetSpawnClass(ptMissile, nMissile);
	MissileSetSpawnRadius(ptMissile, nRadius);
	return TRUE;
}

static __inline BOOL SkillsNecSpawnBeforeUnit(int nSkill, int nLevel, int nMissile, UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	int nPlaceX;
	int nPlaceY;
	int nDist;
	int nDX;
	int nDY;
	int nX;
	int nY;

	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	nDX = nX - ClientUnitGetX(ptUnit);
	nDY = nY - ClientUnitGetY(ptUnit);
	nDist = UnitUtilGetDistance(ptUnit, nX, nY);
	if (nDist <= 1)
		nDist = 1;
	nPlaceX = nDX * 2 / nDist + ClientUnitGetX(ptUnit);
	nPlaceY = ClientUnitGetY(ptUnit);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwMissile = nMissile;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwFlags = 3;
	tArgs.hSource = ptUnit;
	tArgs.nX = nPlaceX;
	tArgs.nY = nDY * 2 / nDist + nPlaceY;
	tArgs.nDX = nDX * 5;
	tArgs.nDY = nDY * 5;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (!ptMissile)
		return FALSE;
	PathSetFacingSmoothed(ptMissile->ptPath, UnitSetPositionExtra(ptUnit, nX, nY));
	return TRUE;
}

BOOL __fastcall SkillsNecBoneCastStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 3);
	if (!SKILLSNEC_TESTMISSILE(nMissile))
		return FALSE;
	return SkillsNecSpawnBeforeUnit(nSkill, nLevel, nMissile, ptUnit);
}

BOOL __fastcall SkillsNecKeepCorpseStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (!SkillsUnitTestGuardF(ptTarget, 0))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, ClientUnitGetX(ptTarget));
	SkillsSetNodeScratchD(hSkill, ClientUnitGetY(ptTarget));
	return TRUE;
}

BOOL __fastcall SkillsNecKeptCorpseDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	SKILL *hSkill;
	int nMissile;

	if (!DataTblsGetSkills(nSkill))
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (!SKILLSNEC_TESTMISSILE(nMissile))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 8193;
	tArgs.hSource = ptUnit;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	tArgs.nX = SkillsGetNodeScratchC(hSkill);
	tArgs.nY = SkillsGetNodeScratchD(hSkill);
	MissileSpawnFromArgs(&tArgs);
	SkillsSetNodeScratchC(hSkill, 0);
	SkillsSetNodeScratchD(hSkill, 0);
	return TRUE;
}

BOOL __fastcall SkillsNecBurstCorpseStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (ptUnit == UnitGetPlayer() && !SkillsUnitTestGuardB(ptTarget))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, ClientUnitGetX(ptTarget));
	SkillsSetNodeScratchD(hSkill, ClientUnitGetY(ptTarget));
	SkillsSetNodeScratchE(hSkill, UnitGetClass(ptTarget));
	return TRUE;
}

BOOL __fastcall SkillsNecSpawnCorpseBurst(UNIT *ptUnit, int nSkill, int nLevel, int nX, int nY, int nClass)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	PTMONSTATS2TXT ptStats;
	UNIT *ptMissile;
	short nPiece;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSNEC_TESTMISSILE(nMissile) || !nX || !nY)
		return FALSE;
	ptStats = MonStats2GetRec(nClass);
	if (!ptStats)
		return FALSE;
	SkillsMarkDone(ptUnit);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 8225;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nDX = ClientSeedRand(&ptUnit->tSeed, 3) - 1 + nX;
	tArgs.nDY = ClientSeedRand(&ptUnit->tSeed, 3) - 1 + nY;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	if (MONSTATS_TESTFLAG(ptStats, MONSTATS2TXT_FLAG_small))
		SkillsSpawnMissileSpread(ptUnit, &tArgs, 0, 1);
	else if (MONSTATS_TESTFLAG(ptStats, MONSTATS2TXT_FLAG_large))
	{
		SkillsSpawnMissileSpread(ptUnit, &tArgs, 3, 3);
		nPiece = DataTblsGetMissiles(nMissile)->SubMissile[0];
		if (SKILLSNEC_TESTMISSILETWO(nPiece))
		{
			tArgs.dwMissile = nPiece;
			SkillsSpawnMissileSpread(ptUnit, &tArgs, 2, 4);
		}
	}
	else
	{
		SkillsSpawnMissileSpread(ptUnit, &tArgs, 2, 2);
		nPiece = DataTblsGetMissiles(nMissile)->SubMissile[1];
		if (SKILLSNEC_TESTMISSILETWO(nPiece))
		{
			tArgs.dwMissile = nPiece;
			SkillsSpawnMissileSpread(ptUnit, &tArgs, 1, 3);
		}
	}
	tArgs.nX = nX;
	tArgs.nY = nY;
	ptMissile = NULL;
	nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	if (SKILLSNEC_TESTMISSILETWO(nMissile))
	{
		tArgs.dwMissile = nMissile;
		ptMissile = MissileSpawnFromArgs(&tArgs);
	}
	nMissile = SKILL_CLTMISSILE(ptSkill, 3);
	if (SKILLSNEC_TESTMISSILETWO(nMissile))
	{
		tArgs.nLevel = 2;
		tArgs.dwMissile = nMissile;
		MissileSpawnFromArgs(&tArgs);
	}
	if (!UnitFindPathTarget(ptUnit) && ptMissile && ptSkill->tgtsound > 0)
		SoundInstCreateOrReuse(ptSkill->tgtsound, ptMissile, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsNecBurstCorpseDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	int nX;
	int nY;
	int nClass;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	nClass = SkillsGetNodeScratchE(hSkill);
	return SkillsNecSpawnCorpseBurst(ptUnit, nSkill, nLevel, nX, nY, nClass);
}

BOOL __fastcall SkillsNecSpawnPoisonBurst(UNIT *ptUnit, int nSkill, int nLevel, int nX, int nY, int nClass)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (!SKILLSNEC_TESTMISSILE(nMissile))
		return FALSE;
	if (!DataTblsGetMonStats(nClass))
		return FALSE;
	if (!nX || !nY)
		return FALSE;
	SkillsMarkDone(ptUnit);
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 8193;
	tArgs.hSource = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	nMissile = SKILL_CLTMISSILE(ptSkill, 3);
	if (SKILLSNEC_TESTMISSILETWO(nMissile))
	{
		tArgs.nLevel = 2;
		tArgs.dwMissile = nMissile;
		MissileSpawnFromArgs(&tArgs);
	}
	nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	if (ptMissile)
	{
		if (SKILLSNEC_TESTMISSILETWO(nMissile))
			MissileSpawnRing(ptMissile, nMissile, 0, 2, 0);
		if (!UnitFindPathTarget(ptUnit) && ptSkill->tgtsound > 0)
			SoundInstCreateOrReuse(ptSkill->tgtsound, ptMissile, 0, 0, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsNecPoisonCorpseDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	SKILL *hSkill;
	int nX;
	int nY;
	int nClass;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return FALSE;
	nX = SkillsGetNodeScratchC(hSkill);
	nY = SkillsGetNodeScratchD(hSkill);
	nClass = SkillsGetNodeScratchE(hSkill);
	return SkillsNecSpawnPoisonBurst(ptUnit, nSkill, nLevel, nX, nY, nClass);
}

BOOL __fastcall SkillsNecPlaceStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	GAMEROOM *hRoom;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	hRoom = DLightMapFindRoom(hRoom, nX, nY);
	if (!hRoom)
		return FALSE;
	if (!SKILLS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_InTown) && DungeonRoomIsTown(hRoom))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsNecMetalItemStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	UNIT *ptItem;

	ptItem = UnitFindPathTarget(ptUnit);
	if (!ptItem)
		return FALSE;
	if (ptItem->eType != UNIT_ITEM)
		return FALSE;
	if (!ITEMSTestTypeBitfieldSecondBit(ptItem->dwClassId))
		return FALSE;
	if (ptItem->dwMode != 3)
		return FALSE;
#line 556
	if (!ITEMSDataTestFlags(ptItem, 16))
		return FALSE;
	if (!UnitGetPathRoom(ptItem))
		return FALSE;
	return !StatsTestModifying(ptItem, 0);
}

BOOL __fastcall SkillsNecReviveStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	PTMONSTATS2TXT ptStats;
	UNIT *ptTarget;
	int nMissile;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (UnitGetType(ptTarget) != UNIT_MONSTER)
		return FALSE;
	if (!MonStats2TestFlag(MonStats2GetRec(UnitGetClass(ptTarget)), MONSTATS2TXT_FLAG_revive))
		return FALSE;
	if (!SkillsUnitTestGuardF(ptTarget, 0))
		return FALSE;
	if (!MonsterTestNotUniqueNorSuper(ptTarget))
		return FALSE;
	ptStats = MonStats2GetRec(UnitGetClass(ptTarget));
	if (!ptStats)
		return FALSE;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	switch (ptStats->overlayHeight)
	{
	case 1:
		nMissile = SKILL_CLTMISSILE(ptSkill, 2);
		break;
	case 3:
		nMissile = SKILL_CLTMISSILE(ptSkill, 3);
		break;
	}
	if (!SKILLSNEC_TESTMISSILE(nMissile))
		return FALSE;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 8192;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptTarget;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	return MissileSpawnFromArgs(&tArgs) != NULL;
}
