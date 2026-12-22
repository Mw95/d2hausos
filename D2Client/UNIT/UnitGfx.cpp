#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\UnitGfx.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"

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

#line 83
	D2ASSERT(ptUnit);
	nX = ptUnit->dwServerX;
	nY = ptUnit->dwServerY;
	D2CommonDungeonCalcSubtileToScreen(&nX, &nY);
	D2gfxScaleDrawLine(nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY(), nX - ScrollGetOffsetX() + 16, nY - ScrollGetOffsetY() + 8, 255, 255);
	D2gfxScaleDrawLine(nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY(), nX - ScrollGetOffsetX() - 16, nY - ScrollGetOffsetY() + 8, 255, 255);
	D2gfxScaleDrawLine(nX - ScrollGetOffsetX() - 16, nY - ScrollGetOffsetY() + 8, nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY() + 16, 255, 255);
	D2gfxScaleDrawLine(nX - ScrollGetOffsetX() + 16, nY - ScrollGetOffsetY() + 8, nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY() + 16, 255, 255);
	nX1 = D2CommonUnitGetScreenX(ptUnit) - ScrollGetOffsetX();
	nY1 = D2CommonUnitGetScreenY(ptUnit) - ScrollGetOffsetY();
	D2gfxScaleFillSpan(nX1, nY1, nX1 + 4, nY1 + 4, 255, 5);
}

static inline BOOL UnitGfxTestInSight(UNIT *ptUnit)
{
	UNIT *hControlUnit;
	DWORD hRoom;

	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		hControlUnit = UnitGetPlayer();
		if (hControlUnit == ptUnit || ptUnit->dwMode == 0 || ptUnit->dwMode == 17)
		{
			ptUnit->dwFlags |= 128;
			return TRUE;
		}
		break;
	case UNIT_MONSTER:
		if (ptUnit->dwMode == 0 || ptUnit->dwMode == 12)
		{
			ptUnit->dwFlags |= 128;
			return TRUE;
		}
		hControlUnit = UnitGetPlayer();
		break;
	case UNIT_ITEM:
		hControlUnit = UnitGetPlayer();
		break;
	default:
		ptUnit->dwFlags |= 128;
		return TRUE;
	}
	if (!hControlUnit)
	{
		ptUnit->dwFlags |= 128;
		return TRUE;
	}
	hRoom = D2CommonUnitGetPathRoom(hControlUnit);
	if (hRoom && !D2CommonDrlgGetLevelLOSDraw(D2CommonDungeonRoomGetLevelId(hRoom)))
	{
		ptUnit->dwFlags |= 128;
		return TRUE;
	}
	if (D2CommonUnitTestLineBlocked(hControlUnit, ptUnit, 2))
	{
		ptUnit->dwFlags &= ~128;
		return FALSE;
	}
	ptUnit->dwFlags |= 128;
	return TRUE;
}

BOOL __fastcall MonsterTestDataFlag4(UNIT *ptUnit);

void __fastcall PlrSkillsOnDrawAfterMonster(UNIT *ptUnit, DWORD dwLight);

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

	if (!fForce && (ptUnit->dwFlags & 262144))
		return;
	if (ptUnit->eType == UNIT_PLAYER && ptUnit->dwMode == 17 && !D2CommonStatsGetState(ptUnit, 7))
		return;
	if (!fForce)
	{
		int eType = (int)ptUnit->eType;

		switch (eType)
		{
		case UNIT_MONSTER:
		case UNIT_OBJECT:
			if (D2CommonStatsGetState(ptUnit, 143) || D2CommonStatsGetState(ptUnit, 146))
				return;
			break;
		}
	}
	fPerspective = D2GfxGetPerspective();
	nX = D2CommonUnitGetXFixed(ptUnit);
	nY = D2CommonUnitGetYFixed(ptUnit);
	if (fPerspective && !D2gfxScaleTestPerspectiveRange(nX, nY))
		return;
	if (!UnitGfxTestInSight(ptUnit))
		return;
	eTOU = ptUnit->eType;
	if (fPerspective)
	{
		fFlag = FALSE;
		if (eTOU == UNIT_OBJECT)
		{
			ptObjectData = (OBJECTSTXT *)D2CommonObjTblsGetObject(ptUnit->dwClassId);
			dwMode = D2CommonUnitGetAnimMode(ptUnit);
			if (ptObjectData->OrderFlag[dwMode] == 2)
				fFlag = TRUE;
		}
		D2gfxScaleProjectPointDepth(nX, nY, 96, &nScreenX, &nScreenY, fFlag);
		nScreenX += ScrollGetOffsetX();
		nScreenY += ScrollGetOffsetY();
	}
	else
	{
		nScreenX = D2CommonUnitGetScreenX(ptUnit);
		nScreenY = D2CommonUnitGetScreenY(ptUnit);
	}
	fGhost = FALSE;
	switch (eTOU)
	{
	case UNIT_PLAYER:
		PlrSkillsOnDrawBeforePlayer(ptUnit, dwLight);
		if (GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, 0, 1))
			ptUnit->dwFlags0 |= 268435456;
		PlrSkillsOnDrawAfterPlayer(ptUnit, dwLight);
		break;
	case UNIT_MONSTER:
		if (MonsterTestDataFlag4(ptUnit))
			fGhost = TRUE;
		PlrSkillsOnDrawBeforeMonster(ptUnit, dwLight);
		if (GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, fGhost, 1))
			ptUnit->dwFlags0 |= 268435456;
		PlrSkillsOnDrawAfterMonster(ptUnit, dwLight);
		break;
	default:
		if (GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, fGhost, 1))
			ptUnit->dwFlags0 |= 268435456;
		break;
	}
	if (fPerspective)
		D2gfxScaleResetPerspectiveDepth();
}

BOOL __fastcall GfxUnitDrawShadowCel(UNIT *ptUnit);

BOOL __fastcall UnitGfxDrawShadow(UNIT *ptUnit)
{
	return GfxUnitDrawShadowCel(ptUnit);
}
