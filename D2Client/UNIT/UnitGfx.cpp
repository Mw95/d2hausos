/* The statement logic of UnitGfxTestInSight follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\UnitGfx.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "TblInlines.h"
#include "MonInlines.h"

void __fastcall UnitGfxDrawServerPosition(UNIT *ptUnit);

void __fastcall UnitInitGFX(UNIT *ptUnit)
{
	ptUnit->uGfx.hGFX = GfxCreateUnitInfo();
#line 22
	D2ASSERT(ptUnit->uGfx.hGFX);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
	case UNIT_OBJECT:
		GfxUnitLoadSet(ptUnit, 0);
		break;
	case UNIT_MONSTER:
		GfxUnitLoadSet(ptUnit, 1);
		break;
	case UNIT_MISSILE:
	case UNIT_ITEM:
		break;
	default:
#line 40
		D2FATAL("[UnitInitGFX] Invalid unit type!\n");
	}
}

void __fastcall UnitGfxDrawServerPosition(UNIT *ptUnit)
{
	int nX;
	int nY;
	int nX1;
	int nY1;

#line 97
	D2ASSERT(ptUnit);
	nX = ptUnit->wServerX;
	nY = ptUnit->wServerY;
	DungeonCalcSubtileToScreen(&nX, &nY);
	D2GfxScaleDrawLine(nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY(), nX - ScrollGetOffsetX() + 16, nY - ScrollGetOffsetY() + 8, 255, 255);
	D2GfxScaleDrawLine(nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY(), nX - ScrollGetOffsetX() - 16, nY - ScrollGetOffsetY() + 8, 255, 255);
	D2GfxScaleDrawLine(nX - ScrollGetOffsetX() - 16, nY - ScrollGetOffsetY() + 8, nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY() + 16, 255, 255);
	D2GfxScaleDrawLine(nX - ScrollGetOffsetX() + 16, nY - ScrollGetOffsetY() + 8, nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY() + 16, 255, 255);
	nX1 = UnitGetScreenX(ptUnit) - ScrollGetOffsetX();
	nY1 = UnitGetScreenY(ptUnit) - ScrollGetOffsetY();
	D2GfxScaleFillSpan(nX1, nY1, nX1 + 4, nY1 + 4, 255, 5);
}

static inline BOOL UnitGfxTestInSight(UNIT *ptUnit)
{
	UNIT *hControlUnit;
	GAMEROOM *hRoom;

	if (ptUnit == NULL)
		goto visible;
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		hControlUnit = UnitGetPlayer();
		if (hControlUnit == ptUnit)
		{
			ptUnit->dwFlags |= 128;
			return TRUE;
		}
		if (ptUnit->dwMode == 0 || ptUnit->dwMode == 17)
			goto visible;
		break;
	case UNIT_MONSTER:
		if (ptUnit->dwMode == 0 || ptUnit->dwMode == 12)
			goto visible;
	case UNIT_MISSILE:
	case UNIT_ITEM:
		hControlUnit = UnitGetPlayer();
		break;
	default:
		UnitSetFlag(ptUnit, 128, TRUE);
		return TRUE;
	}
	if (!hControlUnit)
		goto visible;
	hRoom = UnitGetPathRoom(hControlUnit);
	if (hRoom && !DrlgGetLevelLOSDraw(DungeonRoomGetLevelId(hRoom)))
	{
		UnitSetFlag(ptUnit, 128, TRUE);
		return TRUE;
	}
	if (UnitTestLineBlocked(hControlUnit, ptUnit, 2))
	{
		UnitSetFlag(ptUnit, 128, FALSE);
		return FALSE;
	}
	UnitSetFlag(ptUnit, 128, TRUE);
	return TRUE;
visible:
	UnitSetFlag(ptUnit, 128, TRUE);
	return TRUE;
}

void __fastcall UnitGfxDraw(UNIT *ptUnit, DWORD dwLight, DWORD fForce)
{
	BOOL fPerspective;
	int nX;
	int nY;
	int nScreenX;
	int nScreenY;
	DWORD eTOU;
	BOOL fFlag;
	BOOL fGhost;
	OBJECTSTXT *ptObjectData;
	DWORD dwMode;
	MISSILESTXT *ptMissilesTxt;

	if (!fForce && UnitReadFlag(ptUnit, 262144))
		return;
	if (UnitGetType(ptUnit) == UNIT_PLAYER && UnitGetMode(ptUnit) == 17 && !StatsGetState(ptUnit, 7))
		return;
	if (!fForce)
	{
		int eType = UnitGetType(ptUnit);

		switch (eType)
		{
		case UNIT_MONSTER:
		case UNIT_OBJECT:
			if (StatsGetState(ptUnit, 143) || StatsGetState(ptUnit, 146))
				return;
			break;
		}
	}
	fPerspective = D2GfxGetPerspective();
	nX = UnitGetXFixed(ptUnit);
	nY = UnitGetYFixed(ptUnit);
	if (fPerspective && !D2GfxScaleTestPerspectiveRange(nX, nY))
		return;
	if (!UnitGfxTestInSight(ptUnit))
		return;
	eTOU = UnitGetType(ptUnit);
	if (fPerspective)
	{
		fFlag = FALSE;
		if (UnitGetType(ptUnit) == UNIT_OBJECT)
		{
			ptObjectData = ObjTblsGetObject(UnitGetClass(ptUnit));
			dwMode = UnitGetAnimMode(ptUnit);
			if (ptObjectData->OrderFlag[dwMode] == 2)
				fFlag = TRUE;
		}
		D2GfxScaleProjectPointDepth(nX, nY, 96, &nScreenX, &nScreenY, fFlag);
		nScreenX += ScrollGetOffsetX();
		nScreenY += ScrollGetOffsetY();
	}
	else
	{
		nScreenX = UnitGetScreenX(ptUnit);
		nScreenY = UnitGetScreenY(ptUnit);
	}
	fGhost = FALSE;
	switch (eTOU)
	{
	case UNIT_PLAYER:
		PlrSkillsOnDrawBeforePlayer(ptUnit, dwLight);
		if (GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, 0, 1))
			UnitSetFlag0(ptUnit, 268435456, TRUE);
		PlrSkillsOnDrawAfterPlayer(ptUnit, dwLight);
		break;
	case UNIT_MONSTER:
		if (MonsterTestDataFlag4(ptUnit))
			fGhost = TRUE;
		PlrSkillsOnDrawBeforeMonster(ptUnit, dwLight);
		if (GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, fGhost, 1))
			UnitSetFlag0(ptUnit, 268435456, TRUE);
		PlrSkillsOnDrawAfterMonster(ptUnit, dwLight);
		break;
	case UNIT_MISSILE:
		if (ptUnit == NULL)
			break;
		ptMissilesTxt = DataTblsGetMissiles(ptUnit->dwClassId);
		if (ptMissilesTxt == NULL)
			break;
		if (GfxUnitDraw(ptUnit, dwLight, nScreenX + ptMissilesTxt->xoffset, nScreenY + ptMissilesTxt->zoffset + ptMissilesTxt->yoffset, 0, 1))
			UnitSetFlag0(ptUnit, 268435456, TRUE);
		break;
	default:
		if (GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, fGhost, 1))
			UnitSetFlag0(ptUnit, 268435456, TRUE);
		break;
	}
	if (fPerspective)
		D2GfxScaleResetPerspectiveDepth();
}

BOOL __fastcall UnitGfxDrawShadow(UNIT *ptUnit) /* STAND-IN: dead function: external in 1.03; 1.10 has no line that speaks for or against it, no witness in 1.14d */
{
	return GfxUnitDrawShadowCel(ptUnit);
}
