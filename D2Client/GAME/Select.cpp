/* The statement logic of SelectSetUnit, SelectFindSkillTarget with its helpers and SelectFindUnitAhead follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\GAME\\Select.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "../D2Macros.h"

DWORD sgdwSelectType = 0;
DWORD sgdwSelectId = 0;
RECT sgtSelectNot = { 0 };
BOOL sgfNoPickup = 0;
BOOL sgfSelected = 0;
BOOL sgfSelectHeld = 0;
BOOL sgfSelectNot = 0;
BOOL sgf101348dc = 0;
GAMEROOM *sgdwPlayerRoom = NULL;
int sgnSelectMonsterClass = 19;
int sgnSelectLiveMonsterClass = 19;

static void __fastcall SelectSetUnit(UNIT *hUnit);
static BOOL __fastcall SelectOnSearchItem(UNIT *ptUnit);
static UNIT *__fastcall SelectFindUnitAhead(UNIT *ptPlayer, PTSKILLSTXT ptSkill);

static BOOL __fastcall SelectOnSearchMonster(UNIT *ptUnit, void *pParam);

static __inline DWORD SelectReadFlag04(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return 0;
	return ptUnit->dwFlags0 >> 2 & 1;
}

static const int sganSelectX[8] =
{
	0,
	-2,
	-3,
	-2,
	0,
	2,
	3,
	2,
};

static const int sganSelectY[8] =
{
	3,
	2,
	0,
	-2,
	-3,
	-2,
	0,
	2,
};

static const int sganSelectTurn[7] =
{
	0,
	-1,
	1,
	-2,
	2,
	-3,
	3,
};

int sganSelectOrder[6] =
{
	0,
	0,
	-6,
	0,
	-4,
	0,
};

UNIT * __fastcall SelectFindSelectedUnit(void)
{
	UNIT *ptUnit;

	if (sgfSelected)
	{
		ptUnit = UnitGetFromId(sgdwSelectId, sgdwSelectType);
		if (ptUnit && UnitTestSelect(ptUnit, 0, 0, FALSE))
			return ptUnit;
		sgfSelectHeld = FALSE;
		sgfSelected = FALSE;
		return NULL;
	}
	return NULL;
}

int __fastcall SelectGetMonsterClass(void)
{
	return sgnSelectMonsterClass;
}

int __fastcall SelectGetLiveMonsterClass(void)
{
	return sgnSelectLiveMonsterClass;
}

void __fastcall SelectSetUnitHeld(UNIT *hUnit)
{
	if (hUnit)
	{
		if (UnitTestSelect(hUnit, 0, 0, FALSE))
		{
			sgfSelectHeld = FALSE;
			SelectSetUnit(hUnit);
			sgfSelectHeld = TRUE;
			return;
		}
		sgfSelectHeld = FALSE;
		sgfSelected = FALSE;
	}
	else
	{
		sgfSelectHeld = TRUE;
		sgfSelected = FALSE;
	}
}

static void __fastcall SelectSetUnit(UNIT *hUnit)
{
	UNIT *ptTile;
	BOOL fSame;
	DWORD eType;
	DWORD dwId;
	DWORD dwTick;
	struct MONSTATS *ptStats;
	PTMONSTATS2TXT ptStats2;
	int nClass;
	char szMsg[512];

	if (sgfSelectHeld)
		return;
	if (UITextIsScrollUp() && UITextGetScrollUnit() == hUnit)
	{
		UITextSetKeptUnit(hUnit);
		return;
	}
	UITextClearKeptUnit();
	fSame = FALSE;
	if (hUnit)
	{
#line 79
		D2WARN(UnitTestSelect (hUnit, 0, 0, FALSE));
		eType = UnitGetType(hUnit);
		dwId = UnitGetId(hUnit);
		if (sgfSelected && eType == sgdwSelectType && dwId == sgdwSelectId)
			fSame = TRUE;
	}
	if (!fSame && sgfSelected && sgdwSelectType == UNIT_ROOMTILE)
	{
		ptTile = UnitGetFromId(sgdwSelectId, UNIT_ROOMTILE);
		if (ptTile)
		{
			DungeonRoomHideWarpTiles(UnitGetPathRoom(ptTile), UnitGetClass(ptTile));
			ViewSetChanged(sgdwView);
		}
	}
	if (!hUnit)
	{
		sgfSelected = FALSE;
		return;
	}
	sgdwSelectType = UnitGetType(hUnit);
	sgdwSelectId = UnitGetId(hUnit);
	sgfSelected = TRUE;
	switch (sgdwSelectType)
	{
	case UNIT_MONSTER:
		if (fSame)
			return;
		nClass = hUnit->dwClassId;
		ptStats = DataTblsGetMonStats(hUnit->dwClassId);
		if (!ptStats)
			return;
		ptStats2 = MonStats2GetRec(hUnit->dwClassId);
		if (!ptStats2)
			return;
		if (MONSTATS_TESTFLAG(ptStats, MONSTATS_FLAG_npc) || ptStats->bAlign == 1 || !MONSTATS_TESTFLAG(ptStats2, MONSTATS2TXT_FLAG_isAtt))
			return;
		if (!MONSTATS_TESTFLAG(ptStats2, MONSTATS2TXT_FLAG_inert))
			sgnSelectLiveMonsterClass = nClass;
		sgnSelectMonsterClass = nClass;
		break;
	case UNIT_OBJECT:
		if (!UnitIsDoor(hUnit) || hUnit->dwMode == 4)
			return;
		dwTick = GetTickCount();
		if (dwTick - hUnit->field_f4 > 500)
		{
			sprintf(szMsg, "msg at %d\n", dwTick);
			OutputDebugString(szMsg);
			hUnit->field_f4 = dwTick;
			MsgSendCommandDword(61, sgdwSelectId);
		}
		break;
	case UNIT_ROOMTILE:
		if (!fSame)
		{
			DungeonRoomShowWarpTiles(UnitGetPathRoom(hUnit), UnitGetClass(hUnit));
			ViewSetChanged(sgdwView);
		}
		break;
	}
}

void __fastcall SelectClear(void)
{
	sgfSelectHeld = FALSE;
	sgfSelected = FALSE;
}

void __fastcall SelectReleaseHold(void)
{
	sgfSelectHeld = FALSE;
}

static __inline BOOL SelectDoorLetsUnitBeforeIt(UNIT *ptUnit, UNIT *ptDoor)
{
	GAMECOORD tPlayer;
	GAMECOORD tUnit;
	GAMECOORD tDoor;
	UNIT *ptPlayer;

	if (ptDoor->dwMode)
		return FALSE;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
		UnitGetPosition(ptPlayer, &tPlayer);
	else
	{
		tPlayer.dwX = 0;
		tPlayer.dwY = 0;
	}
	UnitGetPosition(ptUnit, &tUnit);
	UnitGetPosition(ptDoor, &tDoor);
	if (((OBJECTSTXT *)UnitGetObjectClassInfoPtr(ptDoor))->Orientation == 1)
	{
		if (tDoor.dwY > tUnit.dwY && tDoor.dwY < tPlayer.dwY || tDoor.dwY < tUnit.dwY && tDoor.dwY > tPlayer.dwY)
			return FALSE;
	}
	else
	{
		if (tDoor.dwX < tUnit.dwX && tDoor.dwX > tPlayer.dwX || tDoor.dwX > tUnit.dwX && tDoor.dwX < tPlayer.dwX)
			return FALSE;
	}
	return TRUE;
}

static __inline BOOL SelectDoorHidesUnit(UNIT *ptUnit, UNIT *ptDoor)
{
	OBJECTSTXT *ptObject;
	GAMECOORD tPlayer;
	GAMECOORD tDoor;
	GAMECOORD tUnit;
	UNIT *ptPlayer;

	if (UnitGetMode(ptDoor))
		return FALSE;
	ptObject = (OBJECTSTXT *)UnitGetObjectClassInfoPtr(ptDoor);
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
		UnitGetPosition(ptPlayer, &tPlayer);
	else
	{
		tPlayer.dwX = 0;
		tPlayer.dwY = 0;
	}
	UnitGetPosition(ptDoor, &tDoor);
	UnitGetPosition(ptUnit, &tUnit);
	if (ptObject->Orientation == 1)
	{
		if (tUnit.dwY > tDoor.dwY && tDoor.dwY > tPlayer.dwY || tUnit.dwY < tDoor.dwY && tDoor.dwY < tPlayer.dwY)
			return TRUE;
	}
	else
	{
		if (tUnit.dwX < tDoor.dwX && tDoor.dwX < tPlayer.dwX || tUnit.dwX > tDoor.dwX && tDoor.dwX > tPlayer.dwX)
			return TRUE;
	}
	return FALSE;
}

static __inline int SelectScreenDistance(UNIT *ptFrom, UNIT *ptTo)
{
	int nDX, nDY;

	nDX = UnitGetScreenX(ptFrom) - UnitGetScreenX(ptTo);
	nDY = UnitGetScreenY(ptFrom) - UnitGetScreenY(ptTo);
	return nDY * nDY + nDX * nDX;
}

void __fastcall SelectUpdateUnderCursor(void)
{
	GAMEROOM **pptNear;
	int nNumNear;
	UNIT *ptSelected;
	UNIT *ptPlayer;
	UNIT *ptUnit;
	UNIT *ptPrev;
	UNIT *ptBest;
	GAMEROOM *hRoom;
	DWORD dwTick;
	DWORD eType;
	DWORD eBest;
	DWORD i;
	int nPlayerX, nPlayerY;
	int nRankUnit, nRankBest;
	int nSplit;
	int nCount;
	int nX, nY;

	if (sgfSelectHeld)
		return;
	nSplit = ScrollGetSplit();
	if (nSplit == 3)
	{
		SelectSetUnit(NULL);
		return;
	}
	nX = CursorGetX();
	nY = CursorGetY();
	if (nY > gnScreenHeight - 49)
	{
		SelectSetUnit(NULL);
		return;
	}
	if (sgfSelectNot && nX > sgtSelectNot.left && nX < sgtSelectNot.right && nY > sgtSelectNot.top && nY < sgtSelectNot.bottom)
	{
		SelectSetUnit(NULL);
		return;
	}
	switch (nSplit)
	{
	case 1:
		if (nX >= gnScreenWidth / 2)
		{
			SelectSetUnit(NULL);
			return;
		}
		break;
	case 2:
		if (nX < gnScreenWidth / 2)
		{
			SelectSetUnit(NULL);
			return;
		}
		break;
	}
	if (D2GfxGetPerspective())
	{
		nY += nY / -40;
		nX += (40 - nY / 4) * (nX - gnScreenWidth / 2) / (gnScreenWidth / 2);
	}
	nX += ScrollGetOffsetX();
	nY += ScrollGetOffsetY();
	ptSelected = SelectFindSelectedUnit();
	if (ptSelected && UnitTestSelect(ptSelected, nX, nY, TRUE) && (ptSelected->eType != UNIT_ITEM || !sgfNoPickup))
	{
		SelectSetUnit(ptSelected);
		return;
	}
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	if (sgdwPlayerRoom != hRoom)
		sgf101348dc = TRUE;
	sgdwPlayerRoom = hRoom;
	nPlayerX = ClientUnitGetX(ptPlayer);
	nPlayerY = ClientUnitGetY(ptPlayer);
	DungeonCalcSubtileToScreen(&nPlayerX, &nPlayerY);
	ptBest = NULL;
	DungeonRoomGetNear(hRoom, &pptNear, &nNumNear);
	for (i = 0; i < nNumNear; i++)
	{
		ptPrev = NULL;
		nCount = 0;
		for (ptUnit = pptNear[i]->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
		{
			eType = UnitGetType(ptUnit);
			if (eType == UNIT_MISSILE)
				continue;
			if (ptPrev == ptUnit)
				break;
			ptPrev = ptUnit;
			if (nCount++ > 30000)
			{
#line 536
				D2WARNMSG("Far too many units on screen");
				break;
			}
			if (ptUnit == ptPlayer)
				continue;
			if (UnitGetType(ptUnit) == UNIT_ROOMTILE && UnitTestPointOnWarpTile(ptUnit, nPlayerX, nPlayerY) && UnitTestPointOnWarpTile(ptUnit, nX, nY) && UnitTestModeGroup(ptPlayer) && GameGetLeftButtonDown())
			{
				dwTick = GameGetTileClickWaitTick();
				if (GameGetTickNow() < dwTick)
				{
					GameSetTileClickWaitTick(GameGetTickNow() + 500);
					continue;
				}
				if (!sgf101348dc)
				{
					GameSetTileClickWaitTick(GameGetTickNow() + 500);
					sgf101348dc = TRUE;
				}
			}
			if (UnitGetType(ptUnit) == UNIT_ITEM && sgfNoPickup)
				continue;
			if (!UnitTestSelect(ptUnit, nX, nY, TRUE))
				continue;
			if (ptSelected == ptUnit && !UnitIsDead(ptUnit))
			{
				ptBest = ptUnit;
				break;
			}
			if (!ptBest)
			{
				ptBest = ptUnit;
				continue;
			}
			eBest = ptBest->eType;
			nRankUnit = sganSelectOrder[eType];
			nRankBest = sganSelectOrder[eBest];
			if (eType == UNIT_PLAYER)
			{
				if (UnitIsDead(ptUnit))
					nRankUnit = 1;
			}
			else if (eType == UNIT_MONSTER)
			{
				if (MonsterUnitTestFieldC(ptUnit))
					nRankUnit = -8;
				if (StatsGetState(ptUnit, 143))
					continue;
			}
			if (eBest == UNIT_MONSTER && MonsterUnitTestFieldC(ptBest))
				nRankBest = -8;
			if (eType != UNIT_OBJECT && eBest == UNIT_OBJECT)
			{
				if (UnitIsDoor(ptBest))
				{
					if (SelectDoorLetsUnitBeforeIt(ptUnit, ptBest))
						ptBest = ptUnit;
				}
				else if (nRankBest < nRankUnit)
					ptBest = ptUnit;
			}
			else if (eType == UNIT_OBJECT && eBest != UNIT_OBJECT)
			{
				if (UnitIsDoor(ptUnit))
				{
					if (SelectDoorHidesUnit(ptBest, ptUnit) && nRankBest < nRankUnit)
						ptBest = ptUnit;
				}
				else if (nRankBest < nRankUnit)
					ptBest = ptUnit;
			}
			else if (nRankUnit != nRankBest)
			{
				if (nRankBest < nRankUnit)
					ptBest = ptUnit;
			}
			else if (SelectScreenDistance(ptPlayer, ptUnit) < SelectScreenDistance(ptPlayer, ptBest))
				ptBest = ptUnit;
		}
	}
	SelectSetUnit(ptBest);
}

/* STAND-IN: dead function: in the image until 1.06b, without a caller in 1.14d at the same place (line gap 79 - 769 equal) */
BOOL __fastcall SelectTestSelected(void)
{
	return sgfSelected;
}

void __fastcall SelectSetPetInfoValue(UNIT *ptUnit, UNIT *ptOther, DWORD dwValue)
{
	if (ptUnit && ptOther)
		RosterPetsFindInfo(ptOther->dwId)->field_08 = dwValue;
}

void __fastcall SelectSetNoSelectRect(RECT *ptRect)
{
	if (ptRect)
	{
		sgtSelectNot.left = ptRect->left;
		sgtSelectNot.top = ptRect->top;
		sgtSelectNot.right = ptRect->right;
		sgtSelectNot.bottom = ptRect->bottom;
		sgfSelectNot = TRUE;
	}
	else
		sgfSelectNot = FALSE;
}

static __inline UNIT *SelectFindUnitNear(SKILL *hSkill, UNIT *ptSelected, DWORD *pdwX, DWORD *pdwY, PTSKILLSTXT ptSkill)
{
	UNITFINDARGS tQuery;
	UNITFINDDATA tFound;
	UNIT *ptFound;
	UNIT *ptUnit;
	void *pfnFind;
	DWORD dwFlags;
	int nBest;
	int nDist;
	int nX;
	int nY;
	int i;

	ptFound = ptSelected;
	if (ptSelected)
	{
		if (MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_TargetCorpse) && UnitIsDead(ptSelected))
			return ptSelected;
		*pdwX = ClientUnitGetX(ptSelected);
		*pdwY = ClientUnitGetY(ptSelected);
	}
	dwFlags = MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_TargetCorpse) ? 0x3002 : 0x2003;
	pfnFind = NULL;
#line 769
	if (SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) == 90)
	{
		if (UnitGetType(ptSelected) == UNIT_ITEM && ITEMSTestTypeBitfieldSecondBit(UnitGetClass(ptSelected)))
			return ptSelected;
		dwFlags = 32;
		pfnFind = SelectOnSearchItem;
	}
	memset(&tQuery, 0, sizeof(tQuery));
	tQuery.dwFlags = dwFlags;
	tQuery.hExcluded = UnitGetPlayer();
	nX = *pdwX;
	nY = *pdwY;
	tQuery.nX = nX;
	tQuery.nY = nY;
	tQuery.nDistance = 9;
	UnitFindsInit(0, &tFound, UnitGetControlRoom(), nX, nY, 9, (DWORD)pfnFind, &tQuery);
	tFound.dwFlags = dwFlags;
	UnitFindsFindUnits(&tFound);
	nBest = 10;
	for (i = 0; i < tFound.nNumUnits; i++)
	{
		ptUnit = tFound.phUnitsArray[i];
		nDist = UnitUtilGetDistance(ptUnit, *pdwX, *pdwY);
		if (UnitTestSelect(ptUnit, 0, 0, FALSE) && nDist < nBest)
		{
			ptFound = ptUnit;
			nBest = nDist;
		}
	}
	UnitFindsFreeArray(&tFound);
	return ptFound;
}

static __inline UNIT *SelectFindOpenPoint(DWORD *pdwX, UNIT *ptSelected, DWORD *pdwY)
{
	GAMECOORD tPos;
	GAMEROOM *hRoom;

	if (ptSelected)
	{
		tPos.dwX = ClientUnitGetX(ptSelected);
		tPos.dwY = ClientUnitGetY(ptSelected);
	}
	else
	{
		tPos.dwX = *pdwX;
		tPos.dwY = *pdwY;
	}
	hRoom = UnitGetControlRoom();
	if (!hRoom)
		return ptSelected;
	if (!CollisnTestPoint(hRoom, tPos.dwX, tPos.dwY, 1))
		return ptSelected;
	if (!CollisnFindSpawnPointRadius(hRoom, &tPos, 1, 1, 0, 7))
		return ptSelected;
	*pdwX = tPos.dwX;
	*pdwY = tPos.dwY;
	return NULL;
}

UNIT * __fastcall SelectFindSkillTarget(SKILL *hSkill, UNIT *ptSelected, DWORD *pdwX, DWORD *pdwY, BYTE bFlags, BOOL fAhead)
{
	PTSKILLSTXT ptSkill;
	UNIT *ptPlayer;

	ptSkill = (PTSKILLSTXT)SkillsGetNodeTypeRecord(hSkill);
	ptPlayer = UnitGetPlayer();
	if (ptSelected)
	{
		if (ptSelected->eType == UNIT_PLAYER && UnitIsDead(ptSelected))
			return ptSelected;
		if (MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_TargetCorpse) || !UnitIsDead(ptSelected))
			goto test;
		SelectSetUnit(NULL);
		*pdwX = ClientUnitGetX(ptSelected);
		*pdwY = ClientUnitGetY(ptSelected);
		ptSelected = NULL;
	}
	if (*pdwX == ClientUnitGetX(ptPlayer) && *pdwY == ClientUnitGetY(ptPlayer))
		SkillsCalcAheadPosition(ptPlayer, (int *)pdwX, (int *)pdwY);
test:
	if ((bFlags & 8) && (bFlags & 1) && !(bFlags & 32) && UnitTestModeGroup(ptPlayer))
		return ptSelected;
	if (PlrSkillsTestUsable(ptPlayer, hSkill))
		return ptSelected;
	if (MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_SearchEnemyNear))
		return SelectFindUnitNear(hSkill, ptSelected, pdwX, pdwY, ptSkill);
	if (!ptSelected && MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_SearchEnemyXY) && fAhead)
		return SelectFindUnitAhead(ptPlayer, ptSkill);
	if (MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_SearchOpenXY))
		return SelectFindOpenPoint(pdwX, ptSelected, pdwY);
	return ptSelected;
}

static BOOL __fastcall SelectOnSearchItem(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_ITEM && ITEMSTestTypeBitfieldSecondBit(UnitGetClass(ptUnit)))
		return TRUE;
	return FALSE;
}

static BOOL __fastcall SelectOnSearchMonster(UNIT *ptUnit, void *pParam)
{
	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return FALSE;
	return TRUE;
}

static UNIT *__fastcall SelectFindUnitAhead(UNIT *ptPlayer, PTSKILLSTXT ptSkill)
{
	UNIT *ptUnit;
	GAMEROOM *hRoom;
	int nDir;
	int nTurn;
	int nX;
	int nY;
	int i;

	nDir = UnitSyncPosition(ptPlayer) >> 3;
	hRoom = UnitGetPathRoom(ptPlayer);
	for (i = 0; i < 5; i++)
	{
		nTurn = (sganSelectTurn[i] + nDir) & 7;
		nX = sganSelectX[nTurn] + ClientUnitGetX(ptPlayer);
		nY = sganSelectY[nTurn] + ClientUnitGetY(ptPlayer);
		if (!CollisnTestSize(hRoom, nX, nY, 1, 384))
			continue;
		ptUnit = UnitUtilFindUnitAtPoint(hRoom, nX, nY, SelectOnSearchMonster, NULL, 1);
		if (!ptUnit || !SelectReadFlag04(ptUnit))
			continue;
		if (!MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_TargetableOnly) || ptUnit->eType == UNIT_MONSTER && MonStats2TestFlag(MonStats2GetRec(ptUnit->dwClassId), MONSTATS2TXT_FLAG_shiftSel) || UnitTestSelectEnemy(ptPlayer, ptUnit))
		{
			UnitSetTarget(ptPlayer, ptUnit);
			return ptUnit;
		}
	}
	return NULL;
}

void __fastcall SelectResetMonsterClasses(void)
{
	sgnSelectLiveMonsterClass = sgnSelectMonsterClass = 19;
}
