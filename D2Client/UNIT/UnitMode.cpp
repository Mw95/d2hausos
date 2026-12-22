#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\UnitMode.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../D2Macros.h"

#define UNITMODE_ABS(n)	((n) < 0 ? -(n) : (n))

void __fastcall UnitModeSnapToSquare(UNIT *ptUnit);
DWORD __fastcall UnitModeFindPathToPoint(UNIT *ptUnit, DWORD dwX, DWORD dwY);
void __fastcall UnitModeWalkToPoint(UNIT *hUnit, int nX, int nY, BOOL fServer);
DWORD __fastcall UnitModeFindPathToUnit(UNIT *ptUnit, DWORD eTOU, DWORD dwId);
BOOL __fastcall UnitModeUpdateWalkStep(UNIT *hUnit);
void __fastcall UnitModeSendActionOnUnit(WORD wTOU, DWORD dwId);
void __fastcall UnitModeSendCommandMessage(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5);
void __fastcall UnitModeApplyCommand(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5);
BOOL __fastcall UnitModeDispatchByType(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs, DWORD dwForce);

void __fastcall UnitModeRemoveStaleTarget(UNIT *hUnit)
{
	PATH *hPath;
	DWORD eTOU;
	DWORD dwId;
	UNIT *ptTarget;

#line 37
	D2ASSERT(hUnit);
	hPath = hUnit->ptPath;
#line 41
	D2ASSERT(hPath);
	if (D2CommonPathGetTarget(hPath))
	{
		D2CommonPathGetTargetSnapshot(hPath, &eTOU, &dwId);
		ptTarget = UnitGetFromId(dwId, eTOU);
		if ((DWORD)ptTarget != D2CommonPathGetTarget(hPath))
			D2CommonPathSetTarget(hPath, 0);
	}
}

void __fastcall UnitModeSnapToSquare(UNIT *ptUnit)
{
	D2CommonStepSnapToSquare(ptUnit->ptPath);
}

DWORD __fastcall UnitModeFindPathToPoint(UNIT *ptUnit, DWORD dwX, DWORD dwY)
{
	PATH *hPath = ptUnit->ptPath;

	D2CommonPathSetTargetCoord(hPath, dwX, dwY);
	return D2CommonPathComputeRaw((DWORD)hPath, (DWORD)ptUnit, (ptUnit->dwFlags0 >> 21) & 1);
}

void __fastcall UnitModeApplyServerPosition(UNIT *ptUnit, DWORD dwServerX, DWORD dwServerY, DWORD dwToleranceKind, DWORD dwTargetX, DWORD dwTargetY)
{
	int nX = (int)dwServerX;
	int nY = (int)dwServerY;
	DWORD hRoom;
	DWORD hNewRoom;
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
	ptUnit->dwServerX = nX;
	ptUnit->dwServerY = nY;
	hRoom = D2CommonUnitGetPathRoom(ptUnit);
	fFar = FALSE;
	nUnitX = D2CommonUnitGetX(ptUnit);
	nUnitY = D2CommonUnitGetY(ptUnit);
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
					switch (ptUnit->dwMode)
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
			nDist = D2CommonPathDistanceSquared(nUnitX, nUnitY, nX, nY);
			if (nDist < 100 && D2CommonPathDistanceSquared(nUnitX, nUnitY, dwTargetX, dwTargetY) < nDist)
				fFar = FALSE;
		}
	}
	if (!fFar)
	{ int nConvX; int nConvY;
		dwUnitA = D2CommonUnitGetScreenX(ptUnit);
		dwUnitB = D2CommonUnitGetScreenY(ptUnit);
		nConvX = nX;
		nConvY = nY;
		D2CommonDungeonCalcSubtileToScreen(&nConvX, &nConvY);
		if (nX == nUnitX)
			return;
		if (nY == nUnitY)
			return;
		if (GFXUTILUnitTestCelOnScreen(ptUnit, dwUnitA, dwUnitB))
			return;
		if (GFXUTILUnitTestCelOnScreen(ptUnit, nConvX, nConvY))
			return;
	}
	hNewRoom = (DWORD)D2CommonDungeonFindRoomGame(hRoom, nX, nY);
	if (!hNewRoom)
	{
		hNewRoom = (DWORD)D2CommonDungeonActFindRoomByPoint(ghAct, nX, nY);
		if (!hNewRoom)
			return;
	}
	if (ptUnit == UnitGetPlayer())
	{
		nUnitY = D2CommonUnitGetY(ptUnit);
		MsgSendCommandTwoWords(95, D2CommonUnitGetX(ptUnit), nUnitY);
		return;
	}
	if (ptUnit->eType == UNIT_PLAYER)
		PlayerTeleportToPoint(ptUnit, hNewRoom, nX, nY);
	else
		D2CommonStepTeleportUnitForceRecalc(ptUnit->ptPath, ptUnit, hNewRoom, nX, nY);
}

void __fastcall UnitModeWalkToPoint(UNIT *hUnit, int nX, int nY, BOOL fServer)
{
	UNITMODEARGS tArgs;
	BOOL fFar = FALSE;
	MONSTATS *ptMonStats;
	int nDelta;
	DWORD dwMode;

	nDelta = nX - (int)D2CommonUnitGetX(hUnit);
	if (nDelta < 0)
		nDelta = -nDelta;
	if (nDelta > 1)
		fFar = TRUE;
	nDelta = nY - (int)D2CommonUnitGetY(hUnit);
	if (nDelta < 0)
		nDelta = -nDelta;
	if (nDelta > 1)
		fFar = TRUE;
	if (hUnit->eType == UNIT_MONSTER)
	{
		ptMonStats = (MONSTATS *)D2CommonMonsterTblsGetStats(hUnit->dwClassId);
		if (ptMonStats && !ptMonStats->bModeW)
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
#line 352
	D2ASSERT(hUnit);
	D2CommonPathSetMoving(hUnit->ptPath, 0);
}
#line 355

DWORD __fastcall UnitModeFindPathToUnit(UNIT *ptUnit, DWORD eTOU, DWORD dwId)
{
	PATH *hPath = ptUnit->ptPath;
	UNIT *ptTarget;

	ptTarget = UnitGetFromId(dwId, eTOU);
	D2CommonPathSetTarget(hPath, ptTarget);
	if (!ptTarget)
		return 0;
	return D2CommonPathCompute(hPath, ptUnit);
}

#line 505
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

#line 368
BOOL __fastcall UnitModeUpdateWalkStep(UNIT *hUnit)
{
	UnitModeRemoveStaleTarget(hUnit);
	if (D2CommonStatsGetState(hUnit, 13))
		SkillsSorUpdateBlaze(hUnit);
	if (D2CommonStatsGetState(hUnit, 22))
		SkillsMonUpdateSpiderLay(hUnit);
	return !D2CommonStepUnitWalk(hUnit, GameGetWalkStepArg());
}

void __fastcall UnitModeUpdate(UNIT *ptUnit)
{
	BOOL fClientId;
	DWORD dwId;
	DWORD eTOU;
	UNIT *ptFound;

	if (UnitGetPlayer() != ptUnit && (ptUnit->dwFlags0 & 8388608))
	{
		if (ptUnit->dwFlags & 32)
		{
			MsgSendCommandTwoDwords(75, ptUnit->eType, ptUnit->dwId);
			ptUnit->dwFlags0 &= ~8388608;
			ptUnit->dwFlags &= ~32;
		}
		if (ptUnit->dwFlags0 & CUNITFLAG_CLIENTID)
			UnitDestroyClientById(ptUnit->dwId, ptUnit->eType);
		return;
	}
	D2CommonStatsUnitExpireLists(ptUnit, 0);
	ParticleUpdate(ptUnit);
	fClientId = (ptUnit->dwFlags0 >> 21) & 1;
	dwId = ptUnit->dwId;
	eTOU = ptUnit->eType;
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
	DWORD hItem;
	DWORD dwTick;
	int nY;
	int i;

	hControlUnit = UnitGetPlayer();
	ptUnit = UnitGetFromId(dwId, wTOU);
	if (!ptUnit)
		return;
	switch (wTOU)
	{
	case UNIT_OBJECT:
		D2CommonPathSetTarget(hControlUnit->ptPath, 0);
		if (!(ptUnit->dwFlags0 & CUNITFLAG_04))
			break;
		nY = D2CommonUnitGetY(ptUnit);
		D2CommonUnitPathSetExtra(hControlUnit, D2CommonUnitGetX(ptUnit), nY);
		for (i = 0; i < 7; i++)
			((DWORD *)&tArgs)[i] = 0;
#line 524
		tArgs.field_00 = D2CommonSkillsGetNodeType(D2CommonSkillsFindByKeyAnyItem(hControlUnit, 1));
#line 450
		if (ptUnit->dwClassId == 404)
		{
			if (ptUnit->dwMode == 0)
			{
				hItem = D2CommonINVENTORYFindEquippedMatch(hControlUnit->ptInventory);
				if (!hItem || D2CommonITEMSGetTypeCode(hItem) != 540173937)
				{
					UnitSndPlayPlayerEvent(hControlUnit, 18);
					return;
				}
#line 535
				tArgs.field_00 = D2CommonSkillsGetNodeType(D2CommonSkillsFindByKey(hControlUnit, 0));
#line 461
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
				hItem = D2CommonINVENTORYFindEquippedMatch(hControlUnit->ptInventory);
				if (!hItem || D2CommonITEMSGetTypeCode(hItem) != 543712872)
				{
					UnitSndPlayPlayerEvent(hControlUnit, 18);
					return;
				}
#line 557
				tArgs.field_00 = D2CommonSkillsGetNodeType(D2CommonSkillsFindByKey(hControlUnit, 0));
#line 479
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
		nY = D2CommonUnitGetY(ptUnit);
		D2CommonUnitPathSetExtra(hControlUnit, D2CommonUnitGetX(ptUnit), nY);
		break;
	case UNIT_ITEM:
		MsgSendCommandThreeDwords(22, 4, dwId, UIGetState(1) & 255);
		return;
	}
	MsgSendCommandTwoDwords(19, wTOU, dwId);
}

#line 533
void __fastcall UnitModeApplyCommand(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5)
{
	UNITMODEARGS tArgs;
	DWORD hSkill;
	DWORD dwMode;
	UNIT *ptItem;
	int i;

	hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
#line 616
	if (hSkill && !((SKILLSTXT *)D2CommonDataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill)))->Interrupt)
#line 543
		return;
	for (i = 0; i < 7; i++)
		((DWORD *)&tArgs)[i] = 0;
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
			if (ptItem && ptItem->eType == UNIT_ITEM && !(ptItem->dwFlags0 & CUNITFLAG_02))
				return;
		}
		dwMode = 2;
		break;
	case 5:
	case 8:
#line 774
		tArgs.field_00 = D2CommonSkillsGetNodeType(D2CommonUnitGetLeftSkill(ptUnit));
#line 575
		tArgs.field_04 = D2CommonSkillsGetNodeItemId(D2CommonUnitGetLeftSkill(ptUnit));
		tArgs.field_08 = dwArg3;
		tArgs.field_0c = dwArg4;
		dwMode = 21;
		break;
	case 6:
	case 7:
	case 9:
	case 10:
#line 784
		tArgs.field_00 = D2CommonSkillsGetNodeType(D2CommonUnitGetLeftSkill(ptUnit));
#line 587
		tArgs.field_04 = D2CommonSkillsGetNodeItemId(D2CommonUnitGetLeftSkill(ptUnit));
		tArgs.field_08 = dwArg3;
		tArgs.field_0c = dwArg4;
		dwMode = 22;
		break;
	case 12:
	case 15:
#line 792
		tArgs.field_00 = D2CommonSkillsGetNodeType(D2CommonUnitGetRightSkill(ptUnit));
#line 597
		tArgs.field_04 = D2CommonSkillsGetNodeItemId(D2CommonUnitGetRightSkill(ptUnit));
		tArgs.field_08 = dwArg3;
		tArgs.field_0c = dwArg4;
		dwMode = 21;
		break;
	case 13:
	case 14:
	case 16:
	case 17:
#line 802
		tArgs.field_00 = D2CommonSkillsGetNodeType(D2CommonUnitGetRightSkill(ptUnit));
#line 609
		tArgs.field_04 = D2CommonSkillsGetNodeItemId(D2CommonUnitGetRightSkill(ptUnit));
		tArgs.field_08 = dwArg3;
		tArgs.field_0c = dwArg4;
		dwMode = 22;
		break;
	default:
#line 821
		D2ASSERT(0);
	}
	if ((dwMode == 1 || dwMode == 23) && ptUnit->nKeptCmd == 19)
		return;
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
			D2CommonStatsUnitSetValue(ptUnit, 328, D2CommonStatsUnitGetBaseValue(ptUnit, 328) + 1);
			break;
		}
		UnitModeSendCommandMessage(dwCmd, ptUnit, dwArg3, dwArg4, dwUnused5);
	}
	ptUnit->dwKeptCmdPending = 0;
	ptUnit->nKeptCmd = 0;
	ptUnit->dwKeptTargetType = 0;
	ptUnit->dwKeptTargetId = 0;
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

static __inline BOOL UnitModeIsReachSkill(DWORD hSkill)
{
	switch (D2CommonSkillsGetNodeType(hSkill))
	{
	case 41:
	case 230:
	case 266:
		return TRUE;
	}
	return FALSE;
}

void __fastcall UnitModeRunKeptCommand(UNIT *ptUnit)
{
	DWORD dwCmd;
	DWORD eTOU;
	DWORD dwId;
	UNIT *ptTarget;
	DWORD hSkill;
	BOOL fBreak;

	if (!ptUnit->dwKeptCmdPending)
		return;
	dwCmd = ptUnit->nKeptCmd;
	dwId = ptUnit->dwKeptTargetId;
	eTOU = ptUnit->dwKeptTargetType;
	ptTarget = UnitGetFromId(dwId, eTOU);
	ptUnit->dwKeptCmdPending = 0;
	ptUnit->nKeptCmd = 0;
	ptUnit->dwKeptTargetType = 0;
	ptUnit->dwKeptTargetId = 0;
	if (dwCmd == 19 && eTOU == 5)
		GameSetTileClickWaitTick(GameGetTickNow() + 500);
	if (!ptTarget || !dwCmd)
		return;
	switch (eTOU)
	{
	default:
		if (!(ptTarget->dwFlags0 & CUNITFLAG_02))
		{
			SelectSetUnitHeld(0);
			return;
		}
		break;
	case UNIT_MONSTER:
		{
			DWORD dwOut1;
			DWORD dwOut2;

			if (UnitIsDead(ptTarget))
			{
				hSkill = 0;
				switch (dwCmd)
				{
				case 5: case 6: case 7: case 8: case 9: case 10: case 11:
					hSkill = D2CommonUnitGetLeftSkill(ptUnit);
					break;
				case 12: case 13: case 14: case 15: case 16: case 17: case 18:
					hSkill = D2CommonUnitGetRightSkill(ptUnit);
					break;
				}
#line 1020
				if (hSkill && ((SKILLSTXT *)D2CommonDataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill)))->SelectDead)
#line 902
					break;
				SelectSetUnitHeld(0);
				return;
			}
			if (!(ptTarget->dwFlags0 & CUNITFLAG_02))
			{
				SelectSetUnitHeld(0);
				return;
			}
			hSkill = 0;
			if (dwCmd != 6)
			{
				if (dwCmd == 13)
					hSkill = D2CommonUnitGetRightSkill(ptUnit);
			}
			else
				hSkill = D2CommonUnitGetLeftSkill(ptUnit);
			fBreak = FALSE;
#line 915
			if (hSkill && UnitModeIsReachSkill(hSkill))
#line 921
			{
				if (!PlayerTestSkillInReach(hSkill, ptTarget, &dwOut1, &dwOut2))
					fBreak = TRUE;
			}
			else if (D2CommonUnitTestPositionClear(ptUnit, ptTarget, D2CommonUnitGetThreeIfInModeGroup(ptTarget)))
				break;
			if (fBreak)
				break;
			if (GameClickFlags() & 8) UnitModeApplyCommand(4, ptUnit, 1, dwId, 0); else UnitModeApplyCommand(2, ptUnit, 1, dwId, 0);
			UnitSndSetKeptCommand(dwCmd, ptUnit, 1, dwId);
			return;
		}
	case UNIT_PLAYER:
		{
			DWORD dwOut1;
			DWORD dwOut2;

			if (UnitIsDead(ptTarget))
			{
				if (RosterTestSelfOrLootAllowed(ptUnit->dwId, dwId))
					UnitModeApplyCommand(dwCmd, ptUnit, 0, dwId, 0);
				else
					SelectSetUnitHeld(0);
				return;
			}
			if (!(ptTarget->dwFlags0 & CUNITFLAG_02))
			{
				SelectSetUnitHeld(0);
				return;
			}
			hSkill = 0;
			if (dwCmd != 6)
			{
				if (dwCmd == 13)
					hSkill = D2CommonUnitGetRightSkill(ptUnit);
			}
			else
				hSkill = D2CommonUnitGetLeftSkill(ptUnit);
			fBreak = FALSE;
#line 915
			if (hSkill && UnitModeIsReachSkill(hSkill))
#line 961
			{
				if (!PlayerTestSkillInReach(hSkill, ptTarget, &dwOut1, &dwOut2))
					fBreak = TRUE;
			}
			else if (D2CommonUnitTestPositionClear(ptUnit, ptTarget, D2CommonUnitGetThreeIfInModeGroup(ptTarget)))
				fBreak = TRUE;
			if (!fBreak)
			{
				if (GameClickFlags() & 8) UnitModeApplyCommand(4, ptUnit, 0, dwId, 0); else UnitModeApplyCommand(2, ptUnit, 0, dwId, 0);
				ptUnit->dwKeptTargetId = dwId;
				ptUnit->dwKeptCmdPending = 0;
				ptUnit->nKeptCmd = dwCmd;
				ptUnit->dwKeptTargetType = 0;
				return;
			}
			break;
		}
	}
	UnitModeApplyCommand(dwCmd, ptUnit, eTOU, dwId, 0);
}
