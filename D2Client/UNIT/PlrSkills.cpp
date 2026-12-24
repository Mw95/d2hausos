/* The statement logic of all functions but the 1.09d ones at the end follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\PlrSkills.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "MonInlines.h"
#include "UnitEvent.h"

typedef void (__fastcall *PFNPLRSTATE)(UNIT *ptUnit, int nState);

#define NUM_PLRSTATE_SETFUNCS	32
#define NUM_PLRSTATE_REMFUNCS	30
#define NUM_CHARGE_OVERLAYS		3
#define OVERLAY_NONE			(-1)

#define PLRSTAT_BONEARMOR		132
#define PLRSTAT_BONEARMORMAX	133
#define PLRSTAT_FRENZYHITS		169
#define PLRSTAT_ALIGNMENT		172
#define PLRSTAT_LISTSKILL		350
#define PLRSTAT_LISTLEVEL		351
#define PLRSTAT_SOURCETYPE		353
#define PLRSTAT_SOURCEID		354
#define PLRSTAT_PARAM			355

#define STATESTXT_TESTFLAG(ptRec, nFlag)	((ptRec)->abFlags[(nFlag) >> 3] & gdwBitMasks[(nFlag) & 7])

UNITEVENT * __fastcall SkillsAddStateEvent(UNIT *ptUnit, int nEvent, DWORD dwArg1, DWORD dwArg2, int nFunc, DWORD dwType, DWORD dwState);
static void __fastcall PlrSkillsRemoveBoneArmor(UNIT *ptUnit, int nState);
static void __fastcall PlrSkillsRemoveCyclone(UNIT *ptUnit, int nState);

static __inline BOOL PlrSkillsTestInSequence(UNIT *ptUnit)
{
	switch (UnitGetType(ptUnit))
	{
	case UNIT_PLAYER:
		return UnitGetMode(ptUnit) == 18;
	case UNIT_MONSTER:
		return UnitGetMode(ptUnit) == 14;
	}
	return FALSE;
}

void __fastcall PlrSkillsOnDrawBeforePlayer(UNIT *ptUnit, DWORD dwLight)
{
	SKILL *hSkill;
	SKILLSTXT *ptSkillsTxt;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill || !PlrSkillsTestInSequence(ptUnit))
		return;
#line 38
	ptSkillsTxt = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__));
	if (ptSkillsTxt == NULL)
		return;
	switch (ptSkillsTxt->srvdofunc)
	{
	case 67:
		if (SkillsGetNodeFlags(hSkill) & 1)
			SkillsPalDrawChargeTrail(ptUnit, dwLight, 1);
		break;
	case 76:
		SkillsBarDrawWhirlingUnit(ptUnit, dwLight, 1);
		break;
	}
}

void __fastcall PlrSkillsOnDrawBeforeMonster(UNIT *ptUnit, DWORD dwLight)
{
	PlrSkillsOnDrawBeforePlayer(ptUnit, dwLight);
}

void __fastcall PlrSkillsOnDrawAfterPlayer(UNIT *ptUnit, DWORD dwLight)
{
	SKILL *hSkill;
	SKILLSTXT *ptSkillsTxt;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill || !PlrSkillsTestInSequence(ptUnit))
		return;
#line 79
	ptSkillsTxt = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__));
	if (ptSkillsTxt == NULL)
		return;
	switch (ptSkillsTxt->srvdofunc)
	{
	case 67:
		if (SkillsGetNodeFlags(hSkill) & 1)
			SkillsPalDrawChargeTrail(ptUnit, dwLight, 0);
		break;
	case 76:
		SkillsBarDrawWhirlingUnit(ptUnit, dwLight, 0);
		break;
	}
}

void __fastcall PlrSkillsOnDrawAfterMonster(UNIT *ptUnit, DWORD dwLight)
{
	PlrSkillsOnDrawAfterPlayer(ptUnit, dwLight);
}

static __inline void PlrSkillsRemoveOverlay(UNIT *ptUnit, int nOverlay)
{
	int nCount;
	int i;

	if (nOverlay == OVERLAY_NONE)
		return;
	nCount = OverlayTblsGet1ofN(nOverlay);
	for (i = 0; i < nCount; i++)
		GfxUnitRemoveOverlayClass(ptUnit, 0, i + nOverlay);
}

static __inline int PlrSkillsReadOverlay(short nOverlay)
{
	return nOverlay >= 0 ? nOverlay : OVERLAY_NONE;
}

static __inline BOOL PlrSkillsTestChargeState(STATESTXT *ptStates)
{
	if (ptStates == NULL || !STATESTXT_TESTFLAG(ptStates, STATESTXT_FLAG_pgsv))
		return FALSE;
	if (ptStates->pgsvoverlay <= 0 || ptStates->pgsvoverlay >= sgptDataTables->nNumOverlays)
		return FALSE;
	if (ptStates->stat < 0 || ptStates->stat > sgptDataTables->nNumStats)
		return FALSE;
	return TRUE;
}

static void __fastcall PlrSkillsSetCharges(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	int nCharges;
	int i;

	ptStates = DataTblsGetStates(nState);
	if (!PlrSkillsTestChargeState(ptStates))
		return;
	for (i = 0; i < NUM_CHARGE_OVERLAYS; i++)
		GfxUnitRemoveOverlayClass(ptUnit, 0, ptStates->pgsvoverlay + i);
	nCharges = StatsUnitGetValue(ptUnit, ptStates->stat, 0);
	if (nCharges <= 0 || nCharges > NUM_CHARGE_OVERLAYS)
		return;
	GfxUnitAddOverlay(ptUnit, ptStates->pgsvoverlay + nCharges - 1, 3, 0, 0, 0, 0, 0);
}

static void __fastcall PlrSkillsRemoveCharges(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	int i;

	ptStates = DataTblsGetStates(nState);
	if (!PlrSkillsTestChargeState(ptStates))
		return;
	for (i = 0; i < NUM_CHARGE_OVERLAYS; i++)
		GfxUnitRemoveOverlayClass(ptUnit, 0, ptStates->pgsvoverlay + i);
}

static void __fastcall PlrSkillsSetDarkness(UNIT *ptUnit, int nState)
{
	GAMEROOM *hRoom;
	STATLIST *hList;
	SKILLSTXT *ptSkillsTxt;
	int nSkill;
	int nLevel;
	int nLength;
	int nLevelId;

	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return;
	hList = StatsFindListByState(ptUnit, nState);
	if (!hList)
		return;
	nSkill = StatsListGetValueA(hList, PLRSTAT_LISTSKILL, 0);
	nLevel = StatsListGetValueA(hList, PLRSTAT_LISTLEVEL, 0);
	ptSkillsTxt = DataTblsGetSkills(nSkill);
	if (ptSkillsTxt == NULL)
		return;
	nLength = SkillsCalcSkillsFormula(ptUnit, ptSkillsTxt->auralencalc, nSkill, nLevel);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	QuestsFXStartLight(5, nLength * 3 / 5, nLength * 2 / 5, nLevelId, FALSE);
}

static void __fastcall PlrSkillsSetListSkillLevel(UNIT *ptUnit, int nState)
{
	STATLIST *hList;
	SKILL *hSkill;
	int nSkill;
	int nLevel;
	int nMax;

	if (ptUnit == UnitGetPlayer())
		return;
	hList = StatsFindListByState(ptUnit, nState);
	if (!hList)
		return;
	nSkill = StatsListGetValueA(hList, PLRSTAT_LISTSKILL, 0);
	nLevel = StatsListGetValueA(hList, PLRSTAT_LISTLEVEL, 0);
	hSkill = SkillsFindByKey(ptUnit, nSkill, -1);
	if ((hSkill ? (int)SkillsCalcNodeLevel(ptUnit, hSkill, TRUE) : 0) == nLevel)
		return;
	nMax = SkillGetMaxLevel(nSkill);
	if (nLevel > nMax)
	{
#line 283
		SkillsSetSkillLevel(ptUnit, nSkill, nMax, 0, D2_THIS_FILE, __LINE__);
		SkillsSetSkillBonus(ptUnit, nSkill, nLevel - nMax);
	}
	else
	{
#line 288
		SkillsSetSkillLevel(ptUnit, nSkill, nLevel, 0, D2_THIS_FILE, __LINE__);
	}
}

static void __fastcall PlrSkillsSetSourceUnit(UNIT *ptUnit, int nState)
{
	STATLIST *hList;
	DWORD dwType;

	hList = StatsFindListByState(ptUnit, nState);
	if (!hList)
		return;
	dwType = StatsListGetValueA(hList, PLRSTAT_SOURCETYPE, 0);
	if (dwType < 6)
		UnitSetLinkedUnitIds(ptUnit, dwType, StatsListGetValueA(hList, PLRSTAT_SOURCEID, 0));
}

static void __fastcall PlrSkillsRemoveSourceUnit(UNIT *ptUnit, int nState)
{
	UnitSetLinkedUnit(ptUnit, NULL);
}

static void __fastcall PlrSkillsSetChangeClass(UNIT *ptUnit, int nState)
{
	STATLIST *hList;
	DWORD dwClass;
	DWORD dwMode;
	PATH *ptPath;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return;
	hList = StatsFindListByState(ptUnit, nState);
	if (!hList)
		return;
	dwClass = StatsListGetValueA(hList, PLRSTAT_PARAM, 0);
	dwMode = ptUnit->dwMode;
	MonsterChangeClass(ptUnit, dwClass);
	if (dwMode == 8)
		UnitModeChange(ptUnit, 8);
	else
		UnitModeChange(ptUnit, 1);
	if (dwClass == 543)
	{
		ptPath = ptUnit->ptPath;
		PathTurnToSquare(ptPath, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit) + 10, 1);
	}
}

static void __fastcall PlrSkillsRemoveBoneArmor(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	int nCast;
	int anOverlay[4];

	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL)
		return;
	nCast = PlrSkillsReadOverlay(ptStates->castoverlay);
	anOverlay[0] = PlrSkillsReadOverlay(ptStates->overlay[0]);
	anOverlay[1] = PlrSkillsReadOverlay(ptStates->overlay[1]);
	anOverlay[2] = PlrSkillsReadOverlay(ptStates->overlay[2]);
	anOverlay[3] = PlrSkillsReadOverlay(ptStates->overlay[3]);
	if (nCast != OVERLAY_NONE)
	{
		PlrSkillsRemoveOverlay(ptUnit, nCast);
		PlrSkillsRemoveOverlay(ptUnit, nCast);
		PlrSkillsRemoveOverlay(ptUnit, nCast);
	}
	if (anOverlay[0] != OVERLAY_NONE)
	{
		PlrSkillsRemoveOverlay(ptUnit, anOverlay[0]);
		PlrSkillsRemoveOverlay(ptUnit, anOverlay[0]);
		PlrSkillsRemoveOverlay(ptUnit, anOverlay[0]);
	}
	if (anOverlay[1] != OVERLAY_NONE)
	{
		PlrSkillsRemoveOverlay(ptUnit, anOverlay[1]);
		PlrSkillsRemoveOverlay(ptUnit, anOverlay[1]);
		PlrSkillsRemoveOverlay(ptUnit, anOverlay[1]);
	}
	if (anOverlay[2] != OVERLAY_NONE)
		PlrSkillsRemoveOverlay(ptUnit, anOverlay[2]);
	if (anOverlay[3] != OVERLAY_NONE)
		PlrSkillsRemoveOverlay(ptUnit, anOverlay[3]);
}

static __inline int PlrSkillsThirds(int nValue, int nMax)
{
	int nThird;
	int nLessThird;
	int nLayers;

	nThird = nMax / 3;
	nLessThird = nThird * 2;
	nLayers = 3;
	if (nValue < nThird)
		nLayers = 2;
	if (nValue < nLessThird)
		nLayers--;
	return nLayers;
}

static void __fastcall PlrSkillsSetBoneArmor(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	STATLIST *hList;
	int nArmor;
	int nArmorMax;
	int nCast;
	int nOverlay1;
	int nOverlay2;
	int nOverlay3;
	int nLastOverlay;
	int nOld;
	int nNew;
	int nLost;

	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL)
		return;
	hList = StatsFindListByState(ptUnit, nState);
	if (!hList)
		return;
	nArmor = StatsListGetValueA(hList, PLRSTAT_BONEARMOR, 0);
	nArmorMax = StatsListGetValueA(hList, PLRSTAT_BONEARMORMAX, 0);
	nCast = PlrSkillsReadOverlay(ptStates->castoverlay);
	nOverlay1 = PlrSkillsReadOverlay(ptStates->overlay[0]);
	nOverlay2 = PlrSkillsReadOverlay(ptStates->overlay[1]);
	nOverlay3 = PlrSkillsReadOverlay(ptStates->overlay[2]);
	nLastOverlay = PlrSkillsReadOverlay(ptStates->overlay[3]);
	nOld = StatsListGetValueA(hList, PLRSTAT_PARAM, 0);
	nNew = PlrSkillsThirds(nArmor, nArmorMax);
	StatsListSetValueB(hList, PLRSTAT_PARAM, nNew, 0);
	if (nNew > nOld)
	{
		PlrSkillsRemoveBoneArmor(ptUnit, nState);
		if (nOverlay3 != OVERLAY_NONE && nNew >= 3)
			GfxUnitAddOverlay(ptUnit, nOverlay3, 7, 0, 0, 0, 0, 0);
		if (nLastOverlay != OVERLAY_NONE && nNew >= 2)
			GfxUnitAddOverlay(ptUnit, nLastOverlay, 7, 0, 0, 0, 0, 0);
		if (nCast != OVERLAY_NONE && nOverlay1 != OVERLAY_NONE && nOverlay2 != OVERLAY_NONE)
			GfxUnitAddOverlay(ptUnit, nCast, 4, 0, nOverlay1, nOverlay2, 0, 0);
	}
	else if (nNew < nOld)
	{
		nLost = nOld - nNew;
		do
		{
			PlrSkillsRemoveOverlay(ptUnit, nOverlay1);
			PlrSkillsRemoveOverlay(ptUnit, nOverlay2);
		} while (--nLost);
	}
}

static void __fastcall PlrSkillsRemoveCyclone(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	int nOverlay1;
	int nOverlay2;
	int nOverlay3;

	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL)
		return;
	nOverlay1 = PlrSkillsReadOverlay(ptStates->overlay[0]);
	nOverlay2 = PlrSkillsReadOverlay(ptStates->overlay[1]);
	nOverlay3 = PlrSkillsReadOverlay(ptStates->overlay[2]);
	if (nOverlay1 != OVERLAY_NONE)
	{
		PlrSkillsRemoveOverlay(ptUnit, nOverlay1);
		PlrSkillsRemoveOverlay(ptUnit, nOverlay1 + 1);
	}
	if (nOverlay2 != OVERLAY_NONE)
	{
		PlrSkillsRemoveOverlay(ptUnit, nOverlay2);
		PlrSkillsRemoveOverlay(ptUnit, nOverlay2 + 1);
	}
	if (nOverlay3 != OVERLAY_NONE)
	{
		PlrSkillsRemoveOverlay(ptUnit, nOverlay3);
		PlrSkillsRemoveOverlay(ptUnit, nOverlay3 + 1);
	}
}

static void __fastcall PlrSkillsSetCyclone(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	STATLIST *hList;
	int nArmor;
	int nArmorMax;
	int nOverlay1;
	int nOverlay2;
	int nOverlay3;
	int nOld;
	int nNew;

	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL)
		return;
	hList = StatsFindListByState(ptUnit, nState);
	if (!hList)
		return;
	nArmor = StatsListGetValueA(hList, PLRSTAT_BONEARMOR, 0);
	nArmorMax = StatsListGetValueA(hList, PLRSTAT_BONEARMORMAX, 0);
	nOverlay1 = PlrSkillsReadOverlay(ptStates->overlay[0]);
	nOverlay2 = PlrSkillsReadOverlay(ptStates->overlay[1]);
	nOverlay3 = PlrSkillsReadOverlay(ptStates->overlay[2]);
	nOld = StatsListGetValueA(hList, PLRSTAT_PARAM, 0);
	nNew = PlrSkillsThirds(nArmor, nArmorMax);
	StatsListSetValueB(hList, PLRSTAT_PARAM, nNew, 0);
	if (nNew > nOld)
	{
		PlrSkillsRemoveCyclone(ptUnit, nState);
		if (nOverlay3 != OVERLAY_NONE && nNew >= 3)
		{
			GfxUnitAddOverlay(ptUnit, nOverlay3, 3, 0, 0, 0, 0, 0);
			GfxUnitAddOverlay(ptUnit, nOverlay3 + 1, 3, 0, 0, 0, 0, 0);
		}
		if (nOverlay2 != OVERLAY_NONE && nNew >= 2)
		{
			GfxUnitAddOverlay(ptUnit, nOverlay2, 3, 0, 0, 0, 0, 0);
			GfxUnitAddOverlay(ptUnit, nOverlay2 + 1, 3, 0, 0, 0, 0, 0);
		}
		if (nOverlay1 != OVERLAY_NONE && nNew >= 1)
		{
			GfxUnitAddOverlay(ptUnit, nOverlay1, 3, 0, 0, 0, 0, 0);
			GfxUnitAddOverlay(ptUnit, nOverlay1 + 1, 3, 0, 0, 0, 0, 0);
		}
	}
	else
	{
		if (nOverlay3 && nNew <= 2)
		{
			PlrSkillsRemoveOverlay(ptUnit, nOverlay3);
			PlrSkillsRemoveOverlay(ptUnit, nOverlay3 + 1);
		}
		if (nOverlay2 && nNew <= 1)
		{
			PlrSkillsRemoveOverlay(ptUnit, nOverlay2);
			PlrSkillsRemoveOverlay(ptUnit, nOverlay2 + 1);
		}
		if (nOverlay1 && nOverlay1 <= 1)
		{
			PlrSkillsRemoveOverlay(ptUnit, nOverlay1);
			PlrSkillsRemoveOverlay(ptUnit, nOverlay1 + 1);
		}
	}
}

static void __fastcall PlrSkillsSetSound(UNIT *ptUnit, int nState)
{
	STATLIST *hList;
	SKILLSTXT *ptSkillsTxt;

	hList = StatsFindListByState(ptUnit, nState);
	if (!hList)
		return;
	ptSkillsTxt = DataTblsGetSkills(StatsListGetValueA(hList, PLRSTAT_LISTSKILL, 0));
	if (ptSkillsTxt == NULL)
		return;
	if (ptSkillsTxt->prgsound > 0)
		SoundInstCreateOrReuse(ptSkillsTxt->prgsound, ptUnit, 0, 0, 0);
}

static void __fastcall PlrSkillsRemoveSound(UNIT *ptUnit, int nState)
{
	STATLIST *hList;
	DWORD hInst;
	SKILLSTXT *ptSkillsTxt;

	hList = StatsFindListByState(ptUnit, nState);
	if (!hList)
		return;
	ptSkillsTxt = DataTblsGetSkills(StatsListGetValueA(hList, PLRSTAT_LISTSKILL, 0));
	if (ptSkillsTxt == NULL)
		return;
	if (ptSkillsTxt->prgsound <= 0)
		return;
	hInst = UnitSndFindInstanceInGroup(ptUnit, ptSkillsTxt->prgsound);
	if (hInst)
		SoundInstRemoveUnitMaybeStop(hInst, ptUnit, TRUE);
}

static void __fastcall PlrSkillsRefreshPassives(UNIT *ptUnit, int nState)
{
	SkillsRefreshPassives(ptUnit);
}

static void __fastcall PlrSkillsSetRedeemed(UNIT *ptUnit, int nState)
{
	CMISSILEARGS tMissile;
	STATESTXT *ptStates;
	SKILLSTXT *ptSkillsTxt;

	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL || ptStates->skill < 0 || ptStates->skill >= sgptDataTables->nNumSkills)
		return;
	ptSkillsTxt = DataTblsGetSkills(ptStates->skill);
	if (ptSkillsTxt == NULL || ptSkillsTxt->cltmissilea < 0 || ptSkillsTxt->cltmissilea >= sgptDataTables->nNumMissiles)
		return;
	memset(&tMissile, 0, sizeof(tMissile));
	tMissile.hSource = ptUnit;
	tMissile.hSpawnLocation = ptUnit;
	tMissile.dwMissile = ptSkillsTxt->cltmissilea;
	tMissile.nSkill = ptStates->skill;
	tMissile.nLevel = 1;
	MissileSpawnFromArgs(&tMissile);
	if (ptUnit != NULL)
	{
		ptUnit->dwFlags |= 262144;
		ptUnit->dwFlags0 |= CUNITFLAG_20;
	}
}

static void __fastcall PlrSkillsRemoveUninterruptable(UNIT *ptUnit, int nState)
{
	SKILL *hSkill;
	int nX;
	int nY;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
#line 759
	if (SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) != SKILL_NEST)
		return;
	nX = SkillsGetNodeScratchD(hSkill);
	nY = SkillsGetNodeScratchE(hSkill);
	if (!nX && !nY)
		return;
	SkillsSetNodeScratchD(hSkill, 0);
	SkillsSetNodeScratchE(hSkill, 0);
	if (!DLightMapFindRoom(UnitGetPathRoom(ptUnit), nX, nY))
		return;
	CollisnClearPattern(DLightMapFindRoom(UnitGetPathRoom(ptUnit), nX, nY), nX, nY, 1, 256);
}

static void __fastcall PlrSkillsSetNotDrawn(UNIT *ptUnit, int nState)
{
	if (ptUnit != NULL)
		ptUnit->dwFlags |= 262144;
}

static void __fastcall PlrSkillsSetHidden(UNIT *ptUnit, int nState)
{
	if (ptUnit != NULL)
	{
		ptUnit->dwFlags |= 262144;
		ptUnit->dwFlags0 |= CUNITFLAG_20;
	}
}

static void __fastcall PlrSkillsRemoveHidden(UNIT *ptUnit, int nState)
{
	if (ptUnit != NULL)
	{
		ptUnit->dwFlags &= ~262144;
		ptUnit->dwFlags0 &= ~CUNITFLAG_20;
	}
}

static void __fastcall PlrSkillsSetParticle(UNIT *ptUnit, int nState)
{
	ParticleCreateOnUnit(ptUnit);
	ParticleSetFlag16(ptUnit, TRUE);
}

static void __fastcall PlrSkillsRemoveParticle(UNIT *ptUnit, int nState)
{
	ParticleSetFlag16(ptUnit, FALSE);
	ParticleSetPlace(ptUnit, 0, 0, 0);
}

static void __fastcall PlrSkillsRemovePregnant(UNIT *ptUnit, int nState)
{
	MonUniqueSpawnTeleportFx(ptUnit);
}

static void __fastcall PlrSkillsSetShapeshift(UNIT *ptUnit, int nState)
{
	UNITMODEARGS tArgs;

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.field_00 = ClientUnitGetX(ptUnit);
	tArgs.field_04 = ClientUnitGetY(ptUnit);
	UnitModeDispatchByType(25, ptUnit, &tArgs, 0);
	PathSetFacingSmoothed(ptUnit->ptPath, 0);
}

static void __fastcall PlrSkillsSetRevive(UNIT *ptUnit, int nState)
{
	UnitModeChange(ptUnit, 1);
	if (ptUnit != NULL)
		ptUnit->dwFlags0 |= 0x80000000;
	PathResetCollisionPattern(ptUnit);
}

static void __fastcall PlrSkillsSetHitOverlays(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	SKILLSTXT *ptSkillsTxt;
	STATLIST *hList;
	int nHits;
	int nSkill;
	int nLevel;
	int nMaxHits;
	int nFirst;
	int nLast;
	int nCount;
	int nShown;
	int i;

	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL)
		return;
	hList = StatsFindListByState(ptUnit, nState);
	if (!hList)
		return;
	nHits = StatsListGetValueA(hList, PLRSTAT_FRENZYHITS, 0);
	nSkill = StatsListGetValueA(hList, PLRSTAT_LISTSKILL, 0);
	nLevel = StatsListGetValueA(hList, PLRSTAT_LISTLEVEL, 0);
	ptSkillsTxt = DataTblsGetSkills(nSkill);
	if (ptSkillsTxt == NULL)
		return;
	nMaxHits = SkillsCalcSkillsFormula(ptUnit, ptSkillsTxt->calc[1], nSkill, nLevel);
	if (nMaxHits <= 0)
		return;
	nFirst = ptStates->overlay[0];
	nLast = ptStates->overlay[1];
	if (nMaxHits >= nLast - nFirst + 1)
		nMaxHits = nLast - nFirst + 1;
	if (nHits >= nLast - nFirst + 1)
		nHits = nLast - nFirst + 1;
	if (nFirst >= 0 && nLast >= nFirst)
	{
		nShown = (nHits - 1) * (nLast - nFirst + 1) / nMaxHits;
		for (i = 0; i < nLast - nFirst + 1; i++)
		{
			if (i != nShown)
				GfxUnitRemoveOverlayClass(ptUnit, 0, nFirst + i);
			else if (!GfxUnitHasOverlay(ptUnit, nFirst + i))
				GfxUnitAddOverlay(ptUnit, nFirst + i, 3, 0, 0, 0, 0, 0);
		}
	}
	nFirst = ptStates->overlay[2];
	nLast = ptStates->overlay[3];
	if (nFirst >= 0 && nLast >= nFirst)
	{
		nCount = nLast - nFirst + 1;
		nShown = (nHits - 1) * nCount / nMaxHits;
		for (i = 0; i < nCount; i++)
		{
			if (i != nShown)
				GfxUnitRemoveOverlayClass(ptUnit, 0, nFirst + i);
			else if (!GfxUnitHasOverlay(ptUnit, nFirst + i))
				GfxUnitAddOverlay(ptUnit, nFirst + i, 3, 0, 0, 0, 0, 0);
		}
	}
}

static void __fastcall PlrSkillsRemoveHitOverlays(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	int nOverlay;
	int nLast;

	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL)
		return;
	nOverlay = ptStates->overlay[0];
	nLast = ptStates->overlay[1];
	if (nOverlay >= 0)
	{
		for (; nOverlay <= nLast; nOverlay++)
			GfxUnitRemoveOverlayClass(ptUnit, 0, nOverlay);
	}
	nOverlay = ptStates->overlay[2];
	nLast = ptStates->overlay[3];
	if (nOverlay >= 0)
	{
		for (; nOverlay <= nLast; nOverlay++)
			GfxUnitRemoveOverlayClass(ptUnit, 0, nOverlay);
	}
}

static __inline void PlrSkillsSpawnStateMissile(UNIT *ptUnit, int nState)
{
	CMISSILEARGS tMissile;
	STATESTXT *ptStates;

	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL || ptStates->missile < 0 || ptStates->missile >= sgptDataTables->nNumMissiles)
		return;
	memset(&tMissile, 0, sizeof(tMissile));
	tMissile.hSource = ptUnit;
	tMissile.hSpawnLocation = ptUnit;
	tMissile.dwMissile = ptStates->missile;
	tMissile.nSkill = ptStates->skill >= 0 ? ptStates->skill : 0;
	tMissile.nLevel = 1;
	MissileSpawnFromArgs(&tMissile);
}

static void __fastcall PlrSkillsSetMissile(UNIT *ptUnit, int nState)
{
	PlrSkillsSpawnStateMissile(ptUnit, nState);
}

static void __fastcall PlrSkillsSetBloodMissile(UNIT *ptUnit, int nState)
{
	MonsterSpawnBleedMissiles(ptUnit, 5, FALSE);
	PlrSkillsSpawnStateMissile(ptUnit, nState);
}

static void __fastcall PlrSkillsEndSkillDelay(UNIT *ptUnit, int nState)
{
	GameSetSkillDelayEnd(0);
}

void __fastcall PlrSkillsAddStateOverlays(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	int nCast;
	int nOverlay1;
	int nOverlay2;
	BOOL fAura;

	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL || STATESTXT_TESTFLAG(ptStates, STATESTXT_FLAG_nooverlays))
		return;
	nCast = PlrSkillsReadOverlay(ptStates->castoverlay);
	nOverlay1 = PlrSkillsReadOverlay(ptStates->overlay[0]);
	nOverlay2 = PlrSkillsReadOverlay(ptStates->overlay[1]);
	fAura = StatsTestStateInOverlayGroup(nState);
	if (nCast != OVERLAY_NONE)
		nCast += ClientSeedRand(&ptUnit->tSeed, OverlayTblsGet1ofN(nCast));
	if (nOverlay1 != OVERLAY_NONE)
		nOverlay1 += ClientSeedRand(&ptUnit->tSeed, OverlayTblsGet1ofN(nOverlay1));
	if (nOverlay2 != OVERLAY_NONE)
		nOverlay2 += ClientSeedRand(&ptUnit->tSeed, OverlayTblsGet1ofN(nOverlay2));
	if (fAura)
	{
		StatsUnitSetActiveStateBit(ptUnit, nState, 0);
		if (StatsUnitTestOverlayGroup(ptUnit))
			nCast = OVERLAY_NONE;
		StatsUnitSetActiveStateBit(ptUnit, nState, 1);
	}
	if (nCast != OVERLAY_NONE)
	{
		if (fAura)
			GfxUnitAddOverlay(ptUnit, nCast, 9, 0, nOverlay1, nOverlay2, nState, 0);
		else
			GfxUnitAddOverlay(ptUnit, nCast, 4, 0, nOverlay1, nOverlay2, 0, 0);
		return;
	}
	if (nOverlay1 != OVERLAY_NONE)
	{
		if (fAura)
			GfxUnitAddOverlay(ptUnit, nOverlay1, 8, 0, nState, 0, 0, 0);
		else
			GfxUnitAddOverlay(ptUnit, nOverlay1, 3, 0, 0, 0, 0, 0);
	}
	if (nOverlay2 != OVERLAY_NONE)
	{
		if (fAura)
			GfxUnitAddOverlay(ptUnit, nOverlay2, 8, 0, nState, 0, 0, 0);
		else
			GfxUnitAddOverlay(ptUnit, nOverlay2, 3, 0, 0, 0, 0, 0);
	}
}

static void __fastcall PlrSkillsUpdateColor(UNIT *ptUnit);

static __inline void PlrSkillsNewLook(UNIT *ptUnit)
{
	GfxUnitFreeSetsAndFlags(ptUnit);
	if (ptUnit->eType == UNIT_PLAYER)
		UnitModeChange(ptUnit, 1);
	else if (ptUnit->eType == UNIT_MONSTER)
		UnitModeChange(ptUnit, 1);
	GfxUnitLoadSet(ptUnit, 1);
	UnitInitModeAnim(ptUnit);
	ptUnit->nAnimPos = 0;
	UnitSetSkillThirdCached(ptUnit, NULL);
}

static __inline BOOL PlrSkillsTestDead(UNIT *ptUnit)
{
	return ptUnit->eType == UNIT_MONSTER && UnitGetMode(ptUnit) == 12 || ptUnit->eType == UNIT_PLAYER && UnitGetMode(ptUnit) == 17;
}

void __fastcall PlrSkillsSetState(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	STATLIST *hList;

	if (ptUnit == NULL)
		return;
	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL)
		return;
	if (STATESTXT_TESTFLAG(ptStates, STATESTXT_FLAG_notondead))
	{
		if (ptUnit->eType == UNIT_MONSTER && ptUnit->dwMode == 12)
		{
			StatsUnitSetActiveStateBit(ptUnit, nState, 1);
			return;
		}
		if (ptUnit->eType == UNIT_PLAYER && ptUnit->dwMode == 17)
		{
			StatsUnitSetActiveStateBit(ptUnit, nState, 1);
			return;
		}
	}
	if (StatsGetState(ptUnit, nState))
	{
		hList = StatsFindListByState(ptUnit, nState);
		if (!STATESTXT_TESTFLAG(ptStates, STATESTXT_FLAG_noclear))
			StatsListReset(hList);
	}
	else if (ptStates->onsound >= 0)
		SoundInstCreateOrReuse(ptStates->onsound, ptUnit, 0, 0, 0);
	StatsUnitSetActiveStateBit(ptUnit, nState, 1);
	if (ptStates->colorshift)
		PlrSkillsUpdateColor(ptUnit);
	PlrSkillsAddStateOverlays(ptUnit, nState);
	if (UnitIsDead(ptUnit) && StatsUnitTestStateGroupB(ptUnit))
	{
		ptUnit->dwFlags |= 262144;
		ptUnit->dwFlags0 = ptUnit->dwFlags0 & ~2 | CUNITFLAG_20;
	}
	if (STATESTXT_TESTFLAG(ptStates, STATESTXT_FLAG_transform))
		PlrSkillsNewLook(ptUnit);
}

static void __fastcall PlrSkillsUpdateColor(UNIT *ptUnit)
{
	STATESTXT *ptStates;
	int nBest;
	BYTE bBest;
	int i;

	nBest = -1;
	bBest = 0;
	for (i = 0; i < sgptDataTables->nNumStates; i++)
	{
		ptStates = DataTblsGetStates(i);
		if (ptStates != NULL && StatsGetState(ptUnit, i) && ptStates->colorpri > bBest)
		{
			nBest = i;
			bBest = ptStates->colorpri;
		}
	}
	if (nBest > 0)
	{
		ptStates = DataTblsGetStates(nBest);
		if (ptStates == NULL)
			return;
		if (ptStates->colorshift == 'h' && ptUnit == UnitGetPlayer() && D2GfxTestDisplayType3D())
			ptUnit->field_8c = 0;
		else
			ptUnit->field_8c = ptStates->colorshift;
		if (ptUnit == UnitGetPlayer() && ptUnit->field_84)
			DLightMapSetColor((LIGHT *)ptUnit->field_84, ptStates->light_r, ptStates->light_g, ptStates->light_b);
	}
	else
	{
		ptUnit->field_8c = 0;
		if (ptUnit == UnitGetPlayer() && ptUnit->field_84)
			DLightMapSetColor((LIGHT *)ptUnit->field_84, 255, 255, 255);
	}
}

void __fastcall PlrSkillsRemoveState(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	STATLIST *hList;
	int nOverlay;

	if (ptUnit == NULL)
		return;
	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL)
		return;
	if (StatsGetState(ptUnit, nState))
	{
		hList = StatsFindListByState(ptUnit, nState);
		if (hList && nState == (int)StatsGetListState(hList))
		{
			StatsUnitUnlinkList(ptUnit, hList);
			StatsListFree(hList);
		}
		if (ptStates->offsound >= 0)
			SoundInstCreateOrReuse(ptStates->offsound, ptUnit, 0, 0, 0);
	}
	StatsUnitSetActiveStateBit(ptUnit, nState, 0);
	if (ptStates->colorshift)
		PlrSkillsUpdateColor(ptUnit);
	if (ptStates->removerlay >= 0)
	{
		nOverlay = ptStates->removerlay;
		if (nOverlay != OVERLAY_NONE)
			nOverlay += ClientSeedRand(&ptUnit->tSeed, OverlayTblsGet1ofN(nOverlay));
		GfxUnitAddOverlay(ptUnit, nOverlay, 4, 0, OVERLAY_NONE, OVERLAY_NONE, 0, 0);
	}
	if (ptStates->overlay[0] >= 0)
		PlrSkillsRemoveOverlay(ptUnit, ptStates->overlay[0]);
	if (ptStates->overlay[1] >= 0)
		PlrSkillsRemoveOverlay(ptUnit, ptStates->overlay[1]);
	if (STATESTXT_TESTFLAG(ptStates, STATESTXT_FLAG_transform))
		PlrSkillsNewLook(ptUnit);
#line 1432
	UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
}

STATLIST *__fastcall PlrSkillsSetStateStat(UNIT *ptUnit, STATLIST *hList, int nState, int nStat, int nValue, int nLayer)
{
	ITEMSTATCOSTTXT *ptStatCost;
	int nOld;

	if (ptUnit == NULL)
		return 0;
	nOld = 0;
	if (nStat == PLRSTAT_ALIGNMENT)
		nOld = 4;
	if (!hList)
	{
		hList = StatsFindListByState(ptUnit, nState);
		if (!hList)
		{
			hList = StatsAllocList(0, 0, 0, UnitGetType(ptUnit), UnitGetId(ptUnit));
			StatsSetListState(hList, nState);
			StatsUnitLinkList(ptUnit, hList, TRUE);
		}
		else
			nOld = StatsListGetValueA(hList, nStat, nLayer);
	}
	StatsListSetValueB(hList, nStat, nValue, nLayer);
	if (nStat == PLRSTAT_ALIGNMENT)
		UnitAdjustRoomPlayerUnits(ptUnit, (BYTE)nOld, (BYTE)nValue);
	ptStatCost = DataTblsGetItemStatCost(nStat);
	if (ptStatCost != NULL && ptStatCost->abFlags[ITEMSTATCOSTTXT_FLAG_updateanimrate >> 3] & gdwBitMasks[ITEMSTATCOSTTXT_FLAG_updateanimrate & 7])
	{
#line 1486
		UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
	}
	return hList;
}

static PFNPLRSTATE sgapfnStateSet[NUM_PLRSTATE_SETFUNCS] =
{
	NULL,
	PlrSkillsSetCharges,
	PlrSkillsSetDarkness,
	PlrSkillsSetListSkillLevel,
	PlrSkillsSetSourceUnit,
	PlrSkillsSetChangeClass,
	PlrSkillsSetBoneArmor,
	PlrSkillsSetSound,
	PlrSkillsSetCyclone,
	PlrSkillsRefreshPassives,
	PlrSkillsSetRedeemed,
	PlrSkillsSetNotDrawn,
	PlrSkillsSetHidden,
	PlrSkillsSetParticle,
	PlrSkillsSetShapeshift,
	PlrSkillsSetRevive,
	PlrSkillsSetHitOverlays,
	PlrSkillsSetMissile,
	PlrSkillsSetBloodMissile,
	PlrSkillsEndSkillDelay,
};

static PFNPLRSTATE sgapfnStateRemove[NUM_PLRSTATE_REMFUNCS] =
{
	NULL,
	PlrSkillsRemoveCharges,
	PlrSkillsRemoveSourceUnit,
	PlrSkillsRemoveBoneArmor,
	PlrSkillsRemoveSound,
	PlrSkillsRemoveCyclone,
	PlrSkillsRefreshPassives,
	PlrSkillsRemoveUninterruptable,
	PlrSkillsRemoveHidden,
	PlrSkillsRemoveParticle,
	PlrSkillsRemovePregnant,
	PlrSkillsRemoveHitOverlays,
	PlrSkillsEndSkillDelay,
};

void __fastcall PlrSkillsRunStateSet(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;
	STATLIST *hList;
	int nSkill;
	int nLevel;

	if (ptUnit == NULL)
		return;
	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL)
		return;
	if (STATESTXT_TESTFLAG(ptStates, STATESTXT_FLAG_notondead) && PlrSkillsTestDead(ptUnit))
		return;
	if (ptStates->setfunc >= 0 && ptStates->setfunc < NUM_PLRSTATE_SETFUNCS - 1 && sgapfnStateSet[ptStates->setfunc])
		sgapfnStateSet[ptStates->setfunc](ptUnit, nState);
	if (ptStates->cltevent < 0)
		return;
	hList = StatsFindListByState(ptUnit, nState);
	if (!hList)
		return;
	nSkill = StatsListGetValueA(hList, PLRSTAT_LISTSKILL, 0);
	nLevel = StatsListGetValueA(hList, PLRSTAT_LISTLEVEL, 0);
	SkillsAddStateEvent(ptUnit, ptStates->cltevent, nSkill, nLevel, ptStates->clteventfunc, 1, nState);
}

void __fastcall PlrSkillsRunStateRemove(UNIT *ptUnit, int nState)
{
	STATESTXT *ptStates;

	if (ptUnit == NULL)
		return;
	ptStates = DataTblsGetStates(nState);
	if (ptStates == NULL)
		return;
	if (ptStates->remfunc >= 0 && ptStates->remfunc < NUM_PLRSTATE_REMFUNCS && sgapfnStateRemove[ptStates->remfunc])
		sgapfnStateRemove[ptStates->remfunc](ptUnit, nState);
	if (ptStates->cltevent >= 0 && StatsFindListByState(ptUnit, nState))
		UnitEventFree(ptUnit, 1, nState);
}

int __fastcall PlrSkillsTestUsable(UNIT *ptUnit, SKILL *hSkill)
{
	int nResult;

	nResult = SkillsTestUsable(ptUnit, hSkill);
	if (nResult)
		return nResult;
	if (ptUnit == UnitGetPlayer())
	{
		DWORD dwEnd;

		dwEnd = GameGetSkillDelayEnd();
		if (GameGetFrame() < dwEnd)
			return 8;
	}
	return 0;
}
