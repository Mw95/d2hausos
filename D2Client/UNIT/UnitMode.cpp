/* The statement logic of the interrupt and distance tests and UnitModeRunKeptCommand with its helpers follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\UnitMode.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../D2Macros.h"
#include "../MonInlines.h"
#include "UnitKept.h"

#define UNITMODE_ABS(n)	((n) < 0 ? -(n) : (n))

void __fastcall UnitModeSendCommandMessage(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5);

void __fastcall UnitModeRemoveStaleTarget(UNIT *hUnit)
{
	PATH *hPath;
	DWORD eTOU;
	DWORD dwId;
	UNIT *ptTarget;

#line 38
	D2ASSERT(hUnit);
	hPath = hUnit->ptPath;
#line 42
	D2ASSERT(hPath);
	if (PathGetTarget(hPath))
	{
		PathGetTargetSnapshot(hPath, &eTOU, &dwId);
		ptTarget = UnitGetFromId(dwId, eTOU);
		if (ptTarget != PathGetTarget(hPath))
			PathSetTarget(hPath, 0);
	}
}

void __fastcall UnitModeSnapToSquare(UNIT *ptUnit)
{
	StepSnapToSquare(ptUnit->ptPath);
}

DWORD __fastcall UnitModeFindPathToPoint(UNIT *ptUnit, DWORD dwX, DWORD dwY)
{
	PATH *hPath = ptUnit->ptPath;

	PathSetTargetCoord(hPath, dwX, dwY);
	return PathCompute(hPath, ptUnit, UnitReadFlag0(ptUnit, CUNITFLAG_CLIENTID));
}

void __fastcall UnitModeApplyServerPosition(UNIT *ptUnit, WORD nX, WORD nY, DWORD dwToleranceKind, DWORD dwTargetX, DWORD dwTargetY)
{
	GAMEROOM *hRoom;
	GAMEROOM *ptNewRoom;
	BOOL fFar;
	int nUnitX;
	int nUnitY;
	int nLimit;
	int nDelta;
	int nDist;
	DWORD dwUnitA;
	DWORD dwUnitB;

	if (!nX || !nY)
		return;
	if (UnitIsDead(ptUnit))
		return;
	ptUnit->wServerX = nX;
	ptUnit->wServerY = nY;
	hRoom = UnitGetPathRoom(ptUnit);
	fFar = FALSE;
	nUnitX = ClientUnitGetX(ptUnit);
	nUnitY = ClientUnitGetY(ptUnit);
	switch (dwToleranceKind)
	{
	case 1:
		nLimit = 10;
		break;
	case 2:
		nLimit = 0;
		break;
	default:
	{
			if (ptUnit == UnitGetPlayer())
			{
				switch (ptUnit->dwMode)
				{
				case 1:
					nLimit = 3;
					break;
				case 3:
					nLimit = 7;
					break;
				default:
					nLimit = 5;
					break;
				}
				nLimit += (GameGetPing() + 50) >> 7;
			}
			else
			{
				nLimit = 15;
				if (ptUnit->eType == UNIT_MONSTER)
				{
					switch (UnitGetMode(ptUnit))
					{
					case 3:
					case 4:
					case 5:
						nLimit = 5;
						break;
					case 6:
					case 7:
					case 8:
					case 9:
					case 10:
					case 11:
						nLimit = 7;
						break;
					}
				}
			}

	}
		break;
	}
	nDelta = nX - nUnitX;
	if (UNITMODE_ABS(nDelta) > nLimit)
		fFar = TRUE;
	nDelta = nY - nUnitY;
	if (UNITMODE_ABS(nDelta) > nLimit)
		fFar = TRUE;
	if (fFar)
	{
		if (!dwToleranceKind && (int)dwTargetX > 0)
		{
			nDist = PathDistanceSquared(nUnitX, nUnitY, nX, nY);
			if (nDist < 100 && PathDistanceSquared(nUnitX, nUnitY, dwTargetX, dwTargetY) < nDist)
				fFar = FALSE;
		}
	}
	if (!fFar)
	{ int nConvX; int nConvY;
		dwUnitA = UnitGetScreenX(ptUnit);
		dwUnitB = UnitGetScreenY(ptUnit);
		nConvX = nX;
		nConvY = nY;
		DungeonCalcSubtileToScreen(&nConvX, &nConvY);
		if (nX != nUnitX && nY != nUnitY && !GFXUTILUnitTestCelOnScreen(ptUnit, dwUnitA, dwUnitB) && !GFXUTILUnitTestCelOnScreen(ptUnit, nConvX, nConvY))
			fFar = TRUE;
	}
	if (!fFar)
		return;
	ptNewRoom = DLightMapFindRoom(hRoom, nX, nY);
	if (!ptNewRoom)
	{
		ptNewRoom = DungeonActFindRoomByPoint(ghAct, nX, nY);
		if (!ptNewRoom)
			return;
	}
	if (ptUnit == UnitGetPlayer())
	{
		nUnitY = ClientUnitGetY(ptUnit);
		MsgSendCommandTwoWords(95, ClientUnitGetX(ptUnit), nUnitY);
		return;
	}
	if (ptUnit->eType == UNIT_PLAYER)
		PlayerTeleportToPoint(ptUnit, ptNewRoom, nX, nY);
	else
		StepTeleportUnitForceRecalc(ptUnit->ptPath, (DWORD)ptUnit, ptNewRoom, nX, nY);
}

void __fastcall UnitModeWalkToPoint(UNIT *hUnit, int nX, int nY, BOOL fServer)
{
	UNITMODEARGS tArgs;
	BOOL fFar = FALSE;
	int nDelta;
	DWORD dwMode;

	nDelta = nX - ClientUnitGetX(hUnit);
	if (nDelta < 0)
		nDelta = -nDelta;
	if (nDelta > 1)
		fFar = TRUE;
	nDelta = nY - ClientUnitGetY(hUnit);
	if (nDelta < 0)
		nDelta = -nDelta;
	if (nDelta > 1)
		fFar = TRUE;
	if (hUnit->eType == UNIT_MONSTER)
	{
		if (!MonStats2TestClassMode(hUnit->dwClassId, 2))
			fFar = FALSE;
	}
	if (fFar)
	{
		tArgs.field_00 = nX;
		tArgs.field_04 = nY;
		dwMode = 1;
		switch (hUnit->eType)
		{
		case UNIT_PLAYER:
			if (hUnit != UnitGetPlayer())
			{
				if (fServer)
				{
					UnitModeApplyServerPosition(hUnit, nX, nY, 2, 0, 0);
					return;
				}
				dwMode = 23;
			}
			break;
		case UNIT_MONSTER:
			tArgs.field_0c = 1;
			break;
		}
		tArgs.field_10 = 100;
		tArgs.field_14 = 15;
		switch (hUnit->eType)
		{
		case UNIT_PLAYER:
			PlayerOnMode(dwMode, hUnit, &tArgs, 0);
			break;
		case UNIT_MONSTER:
			MonsterOnMode(dwMode, hUnit, &tArgs);
			break;
		case UNIT_OBJECT:
			ObjectOnMode(dwMode, hUnit, &tArgs);
			break;
		case UNIT_ITEM:
			ItemOnMode(dwMode, hUnit, tArgs.field_00, tArgs.field_04);
			break;
		}
		return;
	}
	PathSetMoving(hUnit->ptPath, 0);
}

DWORD __fastcall UnitModeFindPathToUnit(UNIT *ptUnit, DWORD eTOU, DWORD dwId)
{
	PATH *hPath = ptUnit->ptPath;
	UNIT *ptTarget;

	ptTarget = UnitGetFromId(dwId, eTOU);
	gdwPathTargetIds |= dwId;
	PathSetTarget(hPath, ptTarget);
	if (!ptTarget)
		return 0;
	return PathCompute(hPath, ptUnit, 0);
}

BOOL __fastcall UnitModeUpdateWalkStep(UNIT *hUnit)
{
	UnitModeRemoveStaleTarget(hUnit);
	if (StatsGetState(hUnit, 13))
		SkillsSorUpdateBlaze(hUnit);
	if (StatsGetState(hUnit, 22))
		SkillsMonUpdateSpiderLay(hUnit);
	return !StepUnitWalk(hUnit, GameGetWalkStepArg());
}

void __fastcall UnitModeUpdate(UNIT *ptUnit)
{
	BOOL fClientId;
	DWORD dwId;
	DWORD eTOU;
	UNIT *ptFound;

	if (UnitGetPlayer() != ptUnit && UnitReadFlag0(ptUnit, 8388608))
	{
		if (UnitReadFlag(ptUnit, 32))
		{
			MsgSendCommandTwoDwords(75, ptUnit->eType, UnitGetId(ptUnit));
			ptUnit->dwFlags0 &= ~8388608;
			ptUnit->dwFlags &= ~32;
		}
		if (UnitReadFlag0(ptUnit, CUNITFLAG_CLIENTID))
			UnitDestroyClientById(ptUnit->dwId, ptUnit->eType);
		return;
	}
	StatsUnitExpireLists(ptUnit, 0);
	ParticleUpdate(ptUnit);
	dwId = UnitGetId(ptUnit);
	eTOU = UnitGetType(ptUnit);
	fClientId = UnitReadFlag0(ptUnit, CUNITFLAG_CLIENTID);
	GfxUnitUpdateOverlays(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		PlayerUpdate(ptUnit);
		break;
	case UNIT_MONSTER:
		MonsterUpdate(ptUnit);
		break;
	case UNIT_OBJECT:
		ObjectUpdate(ptUnit);
		break;
	case UNIT_MISSILE:
		MissileUpdate(ptUnit);
		break;
	case UNIT_ITEM:
		ItemUpdate(ptUnit);
		break;
	}
	if (fClientId)
		ptFound = UnitGetFromClientId(dwId, eTOU);
	else
		ptFound = UnitGetFromId(dwId, eTOU);
	if (ptFound)
		SCmdProcessUnitPackets(ptFound);
}

void __fastcall UnitModeSendActionOnUnit(WORD wTOU, DWORD dwId)
{
	UNITMODEARGS tArgs;
	UNIT *hControlUnit;
	UNIT *ptUnit;
	UNIT *hItem;
	DWORD dwTick;
	int nY;

	hControlUnit = UnitGetPlayer();
	ptUnit = UnitGetFromId(dwId, wTOU);
	if (!ptUnit)
		return;
	switch (wTOU)
	{
	case UNIT_OBJECT:
		PathSetTarget(hControlUnit->ptPath, 0);
		if (!UnitReadFlag0(ptUnit, CUNITFLAG_04))
			break;
		nY = ClientUnitGetY(ptUnit);
		UnitPathSetExtra(hControlUnit, ClientUnitGetX(ptUnit), nY);
		memset(&tArgs, 0, sizeof(tArgs));
#line 531
		tArgs.field_00 = SkillsGetNodeType(SkillsFindByKeyAnyItem(hControlUnit, 1), D2_THIS_FILE, __LINE__);
		if (ptUnit->dwClassId == 404)
		{
			if (ptUnit->dwMode == 0)
			{
				hItem = INVENTORYFindEquippedMatch(hControlUnit->ptInventory);
				if (!hItem || ITEMSGetTypeCode(hItem) != 540173937)
				{
					UnitSndPlayPlayerEvent(hControlUnit, 19);
					return;
				}
#line 542
				tArgs.field_00 = SkillsGetNodeType(SkillsFindByKey(hControlUnit, 0, -1), D2_THIS_FILE, __LINE__);
			}
		}
		else if (ptUnit->dwClassId == 376)
		{
			if (ptUnit->dwMode == 0)
			{
				MsgSendCommandTwoDwords(19, UNIT_OBJECT, dwId);
				return;
			}
			if (ptUnit->dwMode == 2)
			{
				hItem = INVENTORYFindEquippedMatch(hControlUnit->ptInventory);
				if (!hItem || ITEMSGetTypeCode(hItem) != 543712872)
				{
					UnitSndPlayPlayerEvent(hControlUnit, 19);
					return;
				}
#line 564
				tArgs.field_00 = SkillsGetNodeType(SkillsFindByKey(hControlUnit, 0, -1), D2_THIS_FILE, __LINE__);
			}
		}
		tArgs.field_0c = dwId;
		tArgs.field_04 = 0xFFFFFFFF;
		tArgs.field_08 = 2;
		SkillsOnModeStartAtUnit(hControlUnit, &tArgs);
		break;
	case UNIT_MISSILE:
		break;
	case UNIT_MONSTER:
		dwTick = GetTickCount();
		if (dwTick - ptUnit->field_f4 < 200)
			return;
		ptUnit->field_f4 = dwTick;
		break;
	case UNIT_PLAYER:
		nY = ClientUnitGetY(ptUnit);
		UnitPathSetExtra(hControlUnit, ClientUnitGetX(ptUnit), nY);
		break;
	case UNIT_ITEM:
		MsgSendCommandThreeDwords(22, 4, dwId, UIGetState(1) & 255);
		return;
	}
	MsgSendCommandTwoDwords(19, wTOU, dwId);
}

void __fastcall UnitModeSendCommandMessage(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5)
{
	if (dwCmd == 19)
		return;
	switch (dwCmd)
	{
	case 1:
	case 3:
		MsgSendCommandTwoWords((BYTE)dwCmd, dwArg3, dwArg4);
		break;
	case 2:
	case 4:
	case 6:
	case 7:
	case 9:
	case 10:
	case 13:
	case 14:
	case 16:
	case 17:
		MsgSendCommandTwoDwords((BYTE)dwCmd, dwArg3, dwArg4);
		break;
	default:
		MsgSendCommandTwoWords((BYTE)dwCmd, dwArg3, dwArg4);
		break;
	}
}

static __inline BOOL UnitModeTestInterrupt(UNIT *ptUnit)
{
	SKILL *hSkill;
	SKILLSTXT *ptSkillsTxt;
	int nMode;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return TRUE;
#line 785
	ptSkillsTxt = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__));
	if (ptSkillsTxt == NULL || MONSTATS_TESTFLAG(ptSkillsTxt, SKILLSTXT_FLAG_interrupt))
		return TRUE;
	nMode = UnitGetMode(ptUnit);
	if (nMode == 1 || nMode == 5)
		return TRUE;
	return FALSE;
}

void __fastcall UnitModeApplyCommand(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5)
{
	UNITMODEARGS tArgs;
	DWORD dwMode;
	UNIT *ptItem;

	if (!UnitModeTestInterrupt(ptUnit))
		return;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.field_00 = dwArg3;
	tArgs.field_04 = dwArg4;
	switch (dwCmd)
	{
	case 1:
		dwMode = 1;
		break;
	case 2:
		dwMode = 0;
		break;
	case 3:
		dwMode = 23;
		break;
	case 4:
		dwMode = 24;
		break;
	case 19:
		if (dwArg3 == UNIT_ITEM)
		{
			ptItem = UnitGetFromId(dwArg4, UNIT_ITEM);
			if (UnitGetType(ptItem) == UNIT_ITEM && !UnitReadFlag0(ptItem, CUNITFLAG_02))
				return;
		}
		dwMode = 2;
		break;
	case 5:
	case 8:
#line 881
		tArgs.field_00 = SkillsGetNodeType(UnitGetLeftSkill(ptUnit), D2_THIS_FILE, __LINE__);
		tArgs.field_04 = SkillsGetNodeItemId(UnitGetLeftSkill(ptUnit));
		tArgs.field_08 = dwArg3;
		tArgs.field_0c = dwArg4;
		dwMode = 21;
		break;
	case 6:
	case 7:
	case 9:
	case 10:
#line 891
		tArgs.field_00 = SkillsGetNodeType(UnitGetLeftSkill(ptUnit), D2_THIS_FILE, __LINE__);
		tArgs.field_04 = SkillsGetNodeItemId(UnitGetLeftSkill(ptUnit));
		tArgs.field_08 = dwArg3;
		tArgs.field_0c = dwArg4;
		dwMode = 22;
		break;
	case 12:
	case 15:
#line 899
		tArgs.field_00 = SkillsGetNodeType(UnitGetRightSkill(ptUnit), D2_THIS_FILE, __LINE__);
		tArgs.field_04 = SkillsGetNodeItemId(UnitGetRightSkill(ptUnit));
		tArgs.field_08 = dwArg3;
		tArgs.field_0c = dwArg4;
		dwMode = 21;
		break;
	case 13:
	case 14:
	case 16:
	case 17:
#line 909
		tArgs.field_00 = SkillsGetNodeType(UnitGetRightSkill(ptUnit), D2_THIS_FILE, __LINE__);
		tArgs.field_04 = SkillsGetNodeItemId(UnitGetRightSkill(ptUnit));
		tArgs.field_08 = dwArg3;
		tArgs.field_0c = dwArg4;
		dwMode = 22;
		break;
	default:
#line 919
		D2ASSERT(0);
	}
	if (dwMode == 1 || dwMode == 23)
	{
		if (UnitGetType(ptUnit) == UNIT_PLAYER && ptUnit->pTypeData != NULL && ((PLRINFO *)ptUnit->pTypeData)->nKeptCmd == 19)
			return;
	}
	if (UnitModeDispatchByType(dwMode, ptUnit, &tArgs, 0))
	{
		switch (dwCmd)
		{
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
		case 17:
			StatsUnitSetValue(ptUnit, 328, StatsUnitGetBaseValue(ptUnit, 328, 0) + 1, 0);
			break;
		}
		UnitModeSendCommandMessage(dwCmd, ptUnit, dwArg3, dwArg4, dwUnused5);
	}
	PlayerClearKept(ptUnit);
}

BOOL __fastcall UnitModeDispatchByType(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs, DWORD dwForce)
{
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		return PlayerOnMode(dwMode, ptUnit, ptArgs, dwForce);
	case UNIT_MONSTER:
		MonsterOnMode(dwMode, ptUnit, ptArgs);
		break;
	case UNIT_OBJECT:
		ObjectOnMode(dwMode, ptUnit, ptArgs);
		return TRUE;
	case UNIT_ITEM:
		ItemOnMode(dwMode, ptUnit, ptArgs->field_00, ptArgs->field_04);
		return TRUE;
	}
	return TRUE;
}

static BOOL __fastcall UnitModeTestTooFar(UNIT *ptUnit, UNIT *ptTarget, DWORD dwCmd)
{
	SKILL *hSkill;
	SKILLSTXT *ptSkillsTxt;
	int nRange;
	int nDist;

	hSkill = NULL;
	switch (dwCmd)
	{
	case 6:
		hSkill = UnitGetLeftSkill(ptUnit);
		break;
	case 13:
		hSkill = UnitGetRightSkill(ptUnit);
		break;
	}
	if (hSkill)
	{
		ptSkillsTxt = SkillsGetNodeTypeRecord(hSkill);
		if (ptSkillsTxt != NULL && ptSkillsTxt->srvdofunc == 19)
			return PlayerTestSkillInReach(hSkill, ptTarget, &nRange, &nDist) != 0;
	}
	if (UnitGetType(ptTarget) == UNIT_OBJECT)
	{
		if (UnitIsNearObject(ptUnit, ptTarget) && !UnitTestLineBlockedIgnoring(ptUnit, ptTarget, 2052))
			return FALSE;
		return TRUE;
	}
	return !UnitTestPositionClear(ptUnit, ptTarget, UnitGetThreeIfInModeGroup(ptTarget));
}

static void __fastcall UnitModeGoAndKeep(UNIT *ptUnit, DWORD dwCmd, DWORD eTOU, DWORD dwId)
{
	if (GameClickFlags() & 8)
	{
		UnitModeApplyCommand(4, ptUnit, eTOU, dwId, 0);
		if (UnitGetType(ptUnit) == UNIT_PLAYER && ptUnit->pTypeData != NULL)
		{
			((PLRINFO *)ptUnit->pTypeData)->dwKeptCmdPending = 1;
			((PLRINFO *)ptUnit->pTypeData)->nKeptCmd = dwCmd;
			((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetType = eTOU;
			((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetId = dwId;
		}
	}
	else
	{
		UnitModeApplyCommand(2, ptUnit, eTOU, dwId, 0);
		if (UnitGetType(ptUnit) == UNIT_PLAYER && ptUnit->pTypeData != NULL)
		{
			((PLRINFO *)ptUnit->pTypeData)->dwKeptCmdPending = 1;
			((PLRINFO *)ptUnit->pTypeData)->nKeptCmd = dwCmd;
			((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetType = eTOU;
			((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetId = dwId;
		}
	}
}

static __inline BOOL UnitReadClickable(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return FALSE;
	return ptUnit->dwFlags0 >> 1 & 1;
}

static __inline BOOL UnitModeTryKeptOnPlayer(DWORD dwCmd, DWORD eTOU, DWORD dwId, UNIT *ptUnit, UNIT *ptTarget)
{
	BOOL fClickable;

	if (UnitIsDead(ptTarget))
	{
		if (RosterTestSelfOrLootAllowed(ptUnit->dwId, dwId))
			UnitModeApplyCommand(dwCmd, ptUnit, eTOU, dwId, 0);
		else
			SelectSetUnitHeld(0);
		return FALSE;
	}
	fClickable = UnitReadClickable(ptTarget);
	if (!fClickable)
	{
		SelectSetUnitHeld(0);
		return FALSE;
	}
	if (UnitModeTestTooFar(ptUnit, ptTarget, dwCmd))
	{
		UnitModeGoAndKeep(ptUnit, dwCmd, eTOU, dwId);
		return FALSE;
	}
	return TRUE;
}

static __inline SKILL *UnitModeGetCommandSkill(UNIT *ptUnit, DWORD dwCmd)
{
	SKILL *hSkill;

	hSkill = NULL;
	switch (dwCmd)
	{
	case 5: case 6: case 7: case 8: case 9: case 10: case 11:
		hSkill = UnitGetLeftSkill(ptUnit);
		break;
	case 12: case 13: case 14: case 15: case 16: case 17: case 18:
		hSkill = UnitGetRightSkill(ptUnit);
		break;
	}
	return hSkill;
}

static __inline BOOL UnitModeTestCorpseSkill(UNIT *ptUnit, DWORD dwCmd)
{
	SKILL *hSkill;
	SKILLSTXT *ptSkillsTxt;

	hSkill = UnitModeGetCommandSkill(ptUnit, dwCmd);
	if (!hSkill)
	{
		SelectSetUnitHeld(0);
		return FALSE;
	}
#line 1172
	ptSkillsTxt = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__));
	if (ptSkillsTxt == NULL)
	{
		SelectSetUnitHeld(0);
		return FALSE;
	}
	if (!MONSTATS_TESTFLAG(ptSkillsTxt, SKILLSTXT_FLAG_TargetCorpse))
	{
		SelectSetUnitHeld(0);
		return FALSE;
	}
	return TRUE;
}

static __inline BOOL UnitModeTryKeptOnMonster(DWORD dwCmd, DWORD eTOU, DWORD dwId, UNIT *ptUnit, UNIT *ptTarget)
{
	BOOL fClickable;

	if (UnitIsDead(ptTarget))
	{
		if (!UnitModeTestCorpseSkill(ptUnit, dwCmd))
			return FALSE;
	}
	else
	{
		fClickable = UnitReadClickable(ptTarget);
		if (!fClickable)
		{
			SelectSetUnitHeld(0);
			return FALSE;
		}
	}
	if (UnitModeTestTooFar(ptUnit, ptTarget, dwCmd))
	{
		UnitModeGoAndKeep(ptUnit, dwCmd, eTOU, dwId);
		return FALSE;
	}
	return TRUE;
}

static __inline BOOL UnitModeTryKeptOnObject(DWORD dwCmd, DWORD eTOU, DWORD dwId, UNIT *ptUnit, UNIT *ptTarget)
{
	if (!UnitTestFlag0(ptTarget, CUNITFLAG_02))
	{
		SelectSetUnitHeld(0);
		return FALSE;
	}
	if (UnitModeTestTooFar(ptUnit, ptTarget, dwCmd))
	{
		UnitModeGoAndKeep(ptUnit, dwCmd, eTOU, dwId);
		return FALSE;
	}
	return TRUE;
}

void __fastcall UnitModeRunKeptCommand(UNIT *ptUnit)
{
	DWORD dwCmd;
	DWORD eTOU;
	DWORD dwId;
	UNIT *ptTarget;

	if (UnitGetType(ptUnit) != UNIT_PLAYER || ptUnit->pTypeData == NULL || !((PLRINFO *)ptUnit->pTypeData)->dwKeptCmdPending)
		return;
	dwCmd = UnitGetType(ptUnit) == UNIT_PLAYER ? ((PLRINFO *)ptUnit->pTypeData)->nKeptCmd : 0;
	eTOU = UnitGetType(ptUnit) == UNIT_PLAYER ? ((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetType : 0;
	dwId = UnitGetType(ptUnit) == UNIT_PLAYER ? ((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetId : 0;
	ptTarget = UnitGetFromId(dwId, eTOU);
	PlayerClearKept(ptUnit);
	if (dwCmd == 19 && eTOU == 5)
		GameSetTileClickWaitTick(GameGetTickNow() + 500);
	if (!ptTarget || !dwCmd)
		return;
	switch (eTOU)
	{
	case UNIT_PLAYER:
		if (!UnitModeTryKeptOnPlayer(dwCmd, UNIT_PLAYER, dwId, ptUnit, ptTarget))
			return;
		break;
	case UNIT_MONSTER:
		if (!UnitModeTryKeptOnMonster(dwCmd, UNIT_MONSTER, dwId, ptUnit, ptTarget))
			return;
		break;
	case UNIT_OBJECT:
		if (!UnitModeTryKeptOnObject(dwCmd, UNIT_OBJECT, dwId, ptUnit, ptTarget))
			return;
		break;
	default:
		if (!UnitTestFlag0(ptTarget, CUNITFLAG_02))
		{
			SelectSetUnitHeld(0);
			return;
		}
		break;
	}
	UnitModeApplyCommand(dwCmd, ptUnit, eTOU, dwId, 0);
}

DWORD sgdwMemoryRequest = 0;
DWORD sgdwMemoryRequest2 = 0;
static const UNITSTATEOVERLAY sgatUnitStateOverlays[NUM_UNITSTATEOVERLAYS] =
{
	{ 32, 81 },
	{ 48, 36 },
	{ 64, 1 },
	{ 16, 54 },
	{ 112, 147 },
	{ 128, 21 },
	{ 144, 113 },
};
extern const int gnUnitSndUnused = 7; /* STAND-IN: dead data (1.04b's unreferenced dword 7 after the overlay table) */
void __fastcall UnitModeSendMemoryCheck(void);

void __fastcall UnitModeAddHitOverlay(UNIT *ptUnit, DWORD dwMode)
{
	int nIdx;
	DWORD dwState;
	int nOverlay;
	DWORD eType;
	BOOL fHit;

	eType = UnitGetType(ptUnit);
	fHit = FALSE;
	if (eType == UNIT_PLAYER)
	{
		if (dwMode == 0 || dwMode == 4 || dwMode == 19)
			fHit = TRUE;
	}
	else if (eType == UNIT_MONSTER)
	{
		if (dwMode == 0 || dwMode == 3 || dwMode == 13)
			fHit = TRUE;
	}
	UnitModeSendMemoryCheck();
	if (!fHit)
		return;
	dwState = ptUnit->dwHitClass & 240;
	if (!dwState || !(ptUnit->dwHitClass & 15))
		return;
	nOverlay = -1;
	for (nIdx = 0; nIdx < NUM_UNITSTATEOVERLAYS; nIdx++)
	{
		if (sgatUnitStateOverlays[nIdx].dwState == dwState)
			nOverlay = sgatUnitStateOverlays[nIdx].nOverlay;
	}
	if (nOverlay == -1)
		return;
	GfxUnitAddOverlay(ptUnit, nOverlay, 2, 0, 0, 0, 0, 0);
}

static __inline DWORD UnitModeScramble(DWORD dwValue)
{
	return MAKELONG(LOWORD(dwValue), HIWORD(dwValue) ^ LOWORD(dwValue));
}

void __fastcall UnitModeSendMemoryCheck(void)
{
	DWORD *pdwFirst;
	DWORD *pdwSecond;
	DWORD dwFirst;
	DWORD dwSecond;

	if (sgdwMemoryRequest == 0 && sgdwMemoryRequest2 == 0)
		return;
	pdwFirst = (DWORD *)UnitModeScramble(sgdwMemoryRequest);
	pdwSecond = (DWORD *)UnitModeScramble(sgdwMemoryRequest2);
	sgdwMemoryRequest = 0;
	sgdwMemoryRequest2 = 0;
	if (gnGameType != 2 && gnGameType != 3)
		return;
	if (pdwFirst)
	{
		__try
		{
			dwFirst = *pdwFirst;
		}
		__except (EXCEPTION_EXECUTE_HANDLER)
		{
			dwFirst = 1515870810;
		}
	}
	else
		dwFirst = 0;
	if (pdwSecond)
	{
		__try
		{
			dwSecond = *pdwSecond;
		}
		__except (EXCEPTION_EXECUTE_HANDLER)
		{
			dwSecond = 1515870810;
		}
	}
	else
		dwSecond = 0;
	MsgSendCommandTwoDwords(100, UnitModeScramble(dwFirst), UnitModeScramble(dwSecond));
}

void __fastcall UnitModeChange(UNIT *ptUnit, DWORD dwMode)
{
	FriendlyNothing();
	UnitSetFlag0(ptUnit, 64, FALSE);
	if (UnitSetMode(ptUnit, dwMode))
	{
		GfxUnitLoadSet(ptUnit, 0);
		UnitModeAddHitOverlay(ptUnit, dwMode);
		UnitSndPlayModeSounds(ptUnit, dwMode, FALSE);
	}
}

void __fastcall UnitModeChangeQuiet(UNIT *ptUnit, DWORD dwMode)
{
	FriendlyNothing();
	UnitSetFlag0(ptUnit, 64, FALSE);
	if (UnitSetMode(ptUnit, dwMode))
		GfxUnitLoadSet(ptUnit, 0);
}
