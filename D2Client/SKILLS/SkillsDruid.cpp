/* The statement logic of all functions that 1.10 changed follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\SKILLS\\SkillsDruid.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"
#include "SkillFuncs.h"

BOOL __fastcall SkillsDruidShapeStart(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nState;
	int nOverlay;
	int nMax;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill || ptSkill->aurastate < 0)
		return FALSE;
	nState = ptSkill->aurastate;
	if (nState >= sgptDataTables->nNumStates)
		return FALSE;
	if (ptSkill->cltoverlaya < 0)
		return FALSE;
	nMax = sgptDataTables->nNumOverlays;
	if (ptSkill->cltoverlaya >= nMax)
		return FALSE;
	nOverlay = ptSkill->cltoverlaya;
	if (ptSkill->cltoverlayb >= 0 && ptSkill->cltoverlayb < nMax && StatsGetState(ptUnit, nState))
		nOverlay = ptSkill->cltoverlayb;
	GfxUnitAddOverlay(ptUnit, nOverlay, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsDruidSpawnMissileFan(UNIT *ptUnit, int nCount, int nMissile, int nSkill, int nLevel, int nAnimRate, BOOL fFirstAtAim, BOOL fFreeFacing)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	int nX;
	int nY;
	int i;

	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	if (fFirstAtAim)
	{
		nCount--;
		ptMissile = SkillsSpawnMissileTowardAim(ptUnit, nMissile, nSkill, nLevel);
		if (ptMissile)
		{
			if (fFreeFacing)
				PathSetFacingFree(ptMissile->ptPath, 0);
			UnitSetMissileAnimRate(ptMissile, nAnimRate);
		}
	}
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 0x21;
	tArgs.hSource = ptUnit;
	tArgs.nX = ClientUnitGetX(ptUnit);
	tArgs.nY = ClientUnitGetY(ptUnit);
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	tArgs.pfnModify = SkillsSorOnMissileMadeSetPath;
	if (fFreeFacing)
		tArgs.dwFlags |= 0x2000;
	for (i = 0; i < nCount; i++)
	{
		tArgs.dwModifyArg = i;
		ptMissile = MissileSpawnFromArgs(&tArgs);
		if (ptMissile)
		{
			if (fFreeFacing)
				PathSetFacingFree(ptMissile->ptPath, 0);
			UnitSetMissileAnimRate(ptMissile, nAnimRate);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsDruidFirestormDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nCount;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsMarkDone(ptUnit);
	nCount = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nCount <= 0)
		return FALSE;
	return SkillsDruidSpawnMissileFan(ptUnit, nCount, nMissile, nSkill, nLevel, 512, TRUE, FALSE);
}

BOOL __fastcall SkillsDruidTwisterDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nCount;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsMarkDone(ptUnit);
	nCount = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nCount <= 0)
		return FALSE;
	return SkillsDruidSpawnMissileFan(ptUnit, nCount, nMissile, nSkill, nLevel, 256, FALSE, TRUE);
}

BOOL __fastcall SkillsDruidTornadoDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	int nMissile;
	int nCount;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	nMissile = SkillsAssGetMissile(ptUnit, nSkill);
	if (nMissile < 0 || nMissile >= sgptDataTables->nNumMissiles)
		return FALSE;
	SkillsMarkDone(ptUnit);
	nCount = SkillsCalcSkillsFormula(ptUnit, ptSkill->calc[0], nSkill, nLevel);
	if (nCount <= 0)
		return FALSE;
	return SkillsDruidSpawnMissileFan(ptUnit, nCount, nMissile, nSkill, nLevel, 512, FALSE, TRUE);
}

void __fastcall SkillsDruidSpawnHurricaneMissile(UNIT *ptUnit, PTSKILLSTXT ptSkill, int nSkill, int nLevel);

BOOL __fastcall SkillsDruidHurricaneDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;
	GAMEROOM *hRoom;
	DWORD hSound;
	BOOL fInTown;
	int nCount;
	int i;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom || DungeonRoomIsTown(hRoom))
		fInTown = TRUE;
	else
		fInTown = FALSE;
	if (ptSkill->prgsound > 0)
	{
		hSound = UnitSndFindInstanceInGroup(ptUnit, ptSkill->prgsound);
		if (fInTown)
		{
			if (hSound)
				SoundInstRemoveUnitMaybeStop(hSound, ptUnit, TRUE);
		}
		else if (!hSound)
			SoundInstCreateOrReuse(ptSkill->prgsound, ptUnit, 0, 0, 0);
	}
	if (fInTown)
		return FALSE;
	nCount = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel);
	for (i = 0; i < nCount; i++)
	{
		SkillsDruidSpawnHurricaneMissile(ptUnit, ptSkill, nSkill, nLevel);
		SkillsDruidSpawnHurricaneMissile(ptUnit, ptSkill, nSkill, nLevel);
		SkillsDruidSpawnHurricaneMissile(ptUnit, ptSkill, nSkill, nLevel);
	}
	return TRUE;
}

static const int sganAroundX[8] = { 7, 5, 0, -5, -7, -5, 0, 5 };
static const int sganAroundY[8] = { 0, 5, 7, 5, 0, -5, -7, -5 };
extern const int gcnDruidAroundRows = 8;

void __fastcall SkillsDruidSpawnHurricaneMissile(UNIT *ptUnit, PTSKILLSTXT ptSkill, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	D2SEED *ptSeed;
	int nMissile;
	int nDir;
	int nDX;
	int nDY;
	int nX;
	int nY;

	ptSeed = (D2SEED *)&ptUnit->tSeed;
	nDir = ClientSeedRand(ptSeed, 8);
	nX = ClientUnitGetX(ptUnit);
	nY = ClientUnitGetY(ptUnit);
	nDX = sganAroundX[nDir];
	nDY = sganAroundY[nDir];
	nX += nDX;
	nY += nDY;
	nMissile = SKILL_CLTMISSILE(ptSkill, 1);
	if (nMissile < 0)
		return;
	if (SKILL_CLTMISSILE(ptSkill, 2) >= 0)
	{
		if (SKILL_CLTMISSILE(ptSkill, 3) >= 0)
		{
			switch (ClientSeedRand(ptSeed, 3))
			{
			case 0:
				nMissile = SKILL_CLTMISSILE(ptSkill, 2);
				break;
			case 1:
				nMissile = SKILL_CLTMISSILE(ptSkill, 3);
				break;
			}
		}
		else if (!ClientSeedRand(ptSeed, 2))
			nMissile = SKILL_CLTMISSILE(ptSkill, 2);
	}
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 3;
	tArgs.hSource = ptUnit;
	tArgs.dwMissile = nMissile;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nLevel = nLevel;
	tArgs.nDX = nDY;
	tArgs.nDY = -nDX;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (!ptMissile)
		return;
	ParticleSetPlace(ptMissile, 0, 0, ClientSeedRand(ptSeed, SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[1], nSkill, nLevel)));
	MissileSetScratchFirst(ptMissile, ClientUnitGetX(ptUnit));
	MissileSetScratchSecond(ptMissile, ClientUnitGetY(ptUnit));
}

BOOL __fastcall SkillsDruidArmageddonDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	int nFrames;
	int nFall;
	int nDrift;
	int nHeight;
	int nShift;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (SkillsCalcSkillsFormula(ptUnit, ptSkill->aurarangecalc, nSkill, nLevel) <= 0)
		return FALSE;
	nFrames = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[0], nSkill, nLevel);
	if (nFrames <= 0)
		return FALSE;
	nFall = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[1], nSkill, nLevel);
	if (nFall <= 0)
		return FALSE;
	nDrift = SkillsCalcSkillsFormula(ptUnit, ptSkill->cltcalc[2], nSkill, nLevel);
	if (nDrift <= 0)
		return FALSE;
	nHeight = nFall * nFrames;
	nShift = nDrift * nFrames;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	if (SKILL_CLTMISSILE(ptSkill, 1) >= 0)
	{
		tArgs.dwMissile = SKILL_CLTMISSILE(ptSkill, 1);
		ptMissile = MissileSpawnFromArgs(&tArgs);
		if (ptMissile)
		{
			ParticleSetPlace(ptMissile, nShift, 0, nHeight);
			ParticleSetSpeed(ptMissile, -nDrift, 0, -nFall, 1);
		}
	}
	if (SKILL_CLTMISSILE(ptSkill, 2) >= 0)
	{
		tArgs.dwMissile = SKILL_CLTMISSILE(ptSkill, 2);
		ptMissile = MissileSpawnFromArgs(&tArgs);
		if (ptMissile)
		{
			ParticleSetPlace(ptMissile, nShift, 0, nHeight);
			ParticleSetSpeed(ptMissile, -nDrift, 0, -nFall, 1);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsDruidVolcanoDo(UNIT *ptUnit, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	PTSKILLSTXT ptSkill;
	UNIT *ptMissile;
	int nX;
	int nY;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return FALSE;
	if (!SkillsGetAim(ptUnit, &nX, &nY))
		return FALSE;
	memset(&tArgs, 0, sizeof(CMISSILEARGS));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	if (SKILL_CLTMISSILE(ptSkill, 1) >= 0 && SKILL_CLTMISSILE(ptSkill, 1) < sgptDataTables->nNumMissiles)
	{
		tArgs.dwMissile = SKILL_CLTMISSILE(ptSkill, 1);
		MissileSpawnFromArgs(&tArgs);
	}
	if (SKILL_CLTMISSILE(ptSkill, 2) >= 0 && SKILL_CLTMISSILE(ptSkill, 2) < sgptDataTables->nNumMissiles)
	{
		tArgs.dwMissile = SKILL_CLTMISSILE(ptSkill, 2);
		ptMissile = MissileSpawnFromArgs(&tArgs);
		if (ptMissile)
			MissileSetScratchFirst(ptMissile, ptUnit->dwInitSeed);
	}
	return TRUE;
}
