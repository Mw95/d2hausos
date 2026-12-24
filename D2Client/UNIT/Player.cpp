/* The statement logic of PlayerOnMode with its helpers, the functions of the mouse and of the kept target, PlayerOnStatChange, PlayerTeleportToPoint, the component getters, PlayerSendCommandToUnit and PlayerInteractWithSelected follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\Player.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "UnitKept.h"
#include "D2Macros.h"
__inline BOOL __fastcall PlayerGoTo(DWORD dwCmd, UNIT *hUnit, DWORD dwX, DWORD dwY);
BOOL __fastcall PlayerClampWalk(UNIT *hWalker, PLAYERMOUSE *ptMouse);

static BOOL sgfInTown;
static DWORD sgdwFrame101459f0 = 0;
static BOOL sgfPlayerButtonDown = 0;
static DWORD sgdwButtonDownKind = 0;

static BOOL __fastcall PlayerValidateSkill(UNIT *hUnit, SKILL **phSkill, int *pnStatus);
static void __fastcall PlayerOnLeftButtonUp(PLAYERMOUSE *ptMouse);
static void __fastcall PlayerUseMouseSkill(PLAYERMOUSE *ptMouse);
static void __fastcall PlayerSendSkillCommand(PLAYERMOUSE *ptMouse, DWORD dwOnUnit);
static void __fastcall PlayerUseMouseSkillOnUnit(PLAYERMOUSE *ptMouse, DWORD eTOU, DWORD dwId);
static void __fastcall PlayerInteractWithSelected(PLAYERMOUSE *ptMouse, DWORD eTOU, DWORD dwId);
static BOOL __fastcall PlayerUpdateButtonKept(PLAYERMOUSE *ptMouse);
static DWORD __fastcall PlayerOnRightButtonUp(PLAYERMOUSE *ptMouse);

#define PLAYER_ABS(n)	((n) >= 0 ? (n) : (int)(0u - (DWORD)(n)))

static PLRMODEINFO sgatPlrModeInfo[20] =
{
	{ 0, 2, 0 },
	{ 0, 0, 0 },
	{ 1, 0, 1 },
	{ 1, 0, 1 },
	{ 0, 1, 2 },
	{ 0, 0, 0 },
	{ 1, 0, 1 },
	{ 2, 1, 3 },
	{ 2, 1, 3 },
	{ 0, 1, 2 },
	{ 2, 1, 3 },
	{ 2, 1, 3 },
	{ 2, 1, 3 },
	{ 0, 1, 2 },
	{ 2, 1, 3 },
	{ 2, 1, 3 },
	{ 2, 1, 3 },
	{ 0, 2, 0 },
	{ 2, 1, 3 },
	{ 1, 3, 1 },
};
static int sganStatusSnd[] = { 0, 21, 19, 19, 19, 0, 0, 0, 0 };
static int sgNumSnds = arrsize(sganStatusSnd);

#define UnitReadFlagBits(ptUnit, dwFlag)	UnitReadFlag0(ptUnit, dwFlag)

#define SkillsStartAtUnit(ptUnit, ptArgs)	(((BOOL (__fastcall *)(UNIT *, UNITMODEARGS *))SkillsOnModeStartAtUnit)(ptUnit, ptArgs))

static inline void PlayerTellNear(void)
{
	GAMEROOM **pptNear;
	int nNumNear;
	GAMEROOM *hRoom;
	UNIT *ptOther;
	DWORD i;

	if (UnitGetPlayer() == NULL)
		return;
	hRoom = UnitGetControlRoom();
	if (hRoom == NULL)
		return;
	DungeonRoomGetNear(hRoom, &pptNear, &nNumNear);
	for (i = 0; i < nNumNear; i++)
	{
		for (ptOther = pptNear[i]->ptUnitFirst; ptOther != NULL; ptOther = ptOther->ptRoomNext)
		{
			if (ptOther->eType == UNIT_MONSTER && StatsGetState(ptOther, 63) != 0)
				GfxUnitLoadSet(ptOther, 0);
		}
	}
}

static inline void PlayerTellRoom(UNIT *ptUnit)
{
	DWORD dwX;
	DWORD dwY;
	GAMEROOM *hRoom;
	DWORD dwValue;

	if (ptUnit != UnitGetPlayer())
		return;
	dwX = ClientUnitGetX(ptUnit);
	dwY = ClientUnitGetY(ptUnit);
	hRoom = UnitGetPathRoom(ptUnit);
	dwValue = UnitGetRoomChanged(ptUnit);
	DungeonRoomUpdateDoors(hRoom, dwX, dwY, dwValue);
}

void __fastcall PlayerSetLightBonus(UNIT *ptUnit, int nBonus)
{
	LIGHT *ptLight;
	PTMONSTATS2TXT ptMonStats2;
	int nRadius;

	if (ptUnit == NULL || (ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER))
		return;
	ptLight = (LIGHT *)ptUnit->field_84;
	if (ptLight == NULL)
		return;
	if (ptUnit->eType == UNIT_PLAYER)
		nRadius = 13;
	else
	{
		ptMonStats2 = MonStats2GetRec(ptUnit->dwClassId);
		if (ptMonStats2 == NULL)
			return;
		nRadius = MonsterUnitGetBestSlotRank(ptUnit);
		if (nRadius < ptMonStats2->light)
			nRadius = ptMonStats2->light;
	}
	nRadius = nRadius + nBonus;	/* FIT: inline size: PlayerOnStatChange calls this function, so it counts 175 or more */
	if (nRadius <= 0)
		nRadius = 0;
	DLightMapSetRadiusNow(ptLight, nRadius);
}

void __fastcall PlayerSetLightColor(UNIT *ptUnit, int nColor)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	LIGHT *ptLight;
	BYTE bRed;
	BYTE bGreen;
	BYTE bBlue;

	if (ptUnit == NULL)
		return;
	if (ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		return;
	ptLight = (LIGHT *)ptUnit->field_84;
	if (ptLight == NULL)
		return;
	bRed = 255;
	bGreen = 255;
	bBlue = 255;
	if (nColor != 0)
	{
		bRed = (BYTE)(nColor >> 16);
		bGreen = (BYTE)(nColor >> 8);
		bBlue = (BYTE)nColor;
	}
	DLightMapSetColor(ptLight, bRed, bGreen, bBlue);
}

void __fastcall PlayerOnStatChange(void *pUnused1, UNIT *ptUnit, UNIT *hItem, int nStatLayer, int nUnused2, int nValue)
{
	SKILL *hSkill;
	PTSKILLSTXT ptSkill;
	DWORD dwItem;
	DWORD dwStat;
	int nLayer;
	int nSkill;
	int nLevel;
	int nCharges;

	if (ptUnit == NULL)
		return;
	dwStat = (DWORD)nStatLayer >> 16;
	switch (dwStat)
	{
	case 89:
		PlayerSetLightBonus(ptUnit, nValue);
		break;
	case 90:
		PlayerSetLightColor(ptUnit, nValue);
		break;
	case 97:
	case 107:
		if (UnitGetType(ptUnit) != UNIT_PLAYER)
			break;
		nSkill = (WORD)nStatLayer;
		hSkill = SkillsFindByKey(ptUnit, nSkill, -1);
		if (nValue == 0)
		{
			if (hSkill != NULL && (int)SkillsCalcNodeLevel(ptUnit, hSkill, 0) <= 0)
#line 221
				SkillsDecrementSkill(ptUnit, nSkill, D2_THIS_FILE, __LINE__);
		}
		else if (hSkill == NULL)
		{
			ptSkill = DataTblsGetSkills(nSkill);
			if (dwStat == 97 || ptSkill != NULL && ptSkill->charclass == (int)UnitGetClass(ptUnit))
#line 232
				SkillsSetSkillLevel(ptUnit, nSkill, 0, 0, D2_THIS_FILE, __LINE__);
		}
		break;
	case 204:
		if (UnitGetType(ptUnit) != UNIT_PLAYER)
			break;
		nLayer = (WORD)nStatLayer;
		nSkill = nLayer >> sgptDataTables->nStuffBits;
		nLevel = nLayer & sgptDataTables->nStuffMask;
		if (hItem != NULL)
		{
			dwItem = UnitGetId(hItem);
			nCharges = StatsUnitGetValue(hItem, dwStat, nLayer) & 255;
			if (nCharges > 0 && StatsTestModifying(hItem, 0) == ptUnit)
				SkillsUpdateItemSkills(ptUnit, dwItem, nSkill, nLevel, nCharges, 0);
			else
				SkillsUpdateItemSkills(ptUnit, dwItem, nSkill, nLevel, 0, 1);
		}
		break;
	}
}

void __fastcall PlayerCreate(UNIT *ptUnit, GAMEROOM *hRoom, int nX, int nY)
{
	DWORD dwLight;
	UNIT *ptPlayer;
	PATH *hPath;

	CritterAddPlayer(ptUnit);
	PathCreate(0, hRoom, nX, nY, ptUnit, 1);
	if (ptUnit->ptInventory == NULL)
		ptUnit->ptInventory = INVENTORYCreate(NULL, ptUnit);
	ptUnit->field_c8 = SkillsAllocNode(0);
	SkillsRebuildCaches(ptUnit);
	StatsUnitAllocStats(ptUnit, 0, PlayerOnStatChange, NULL);
	StatsUnitSetValue(ptUnit, 68, 100, 0);
	StatsUnitSetValue(ptUnit, 67, 100, 0);
	StatsUnitSetValue(ptUnit, 69, 100, 0);
	sgfInTown = DungeonRoomIsTown(hRoom);
	UnitSetMode(ptUnit, 5);
	ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_20) | 14;
	if (ptUnit->dwMode == 17 || ptUnit->dwMode == 0)
	{
		PathClearCollisionByType(ptUnit, TRUE);
		PathSetCollisionPatternByUnit(ptUnit, 5);
		PathSetCollisionMask(ptUnit->ptPath, 32768);
	}
	ptPlayer = UnitGetPlayer();
	if (DungeonRoomIsNone(hRoom) == FALSE)
	{
		if (ptPlayer != NULL && ptUnit != ptPlayer)
			dwLight = (DWORD)DLightMapCreateLight(ptUnit, 1, 13, 255, 255, 255, 255);
		else
			dwLight = (DWORD)DLightMapCreateLight(ptUnit, 0, 13, 255, 255, 255, 255);
		if (dwLight != 0)
		{
			ptUnit->field_84 = dwLight;
			UnitSetLightRadius(ptUnit, DLightMapGetRadius((LIGHT *)dwLight));
		}
	}
	UnitCreatePlrInfo(ptUnit);
	if (ptUnit != ptPlayer)
	{
		BYTE bDir;

		hPath = ptUnit->ptPath;
		bDir = (BYTE)ClientSeedRand(&ptUnit->tSeed, 64);
		PathSetFacingImmediate(hPath, bDir);
	}
	PlayerTellNear();
}

static __inline void PlayerFreeSkillLight(UNIT *ptUnit)
{
	LIGHT *ptLight;

	ptLight = (LIGHT *)SkillsExchangeSelected(ptUnit, 0);
	if (ptLight != NULL)
		DLightMapDestroyLight(ptLight);
}

void __fastcall PlayerDestroy(UNIT *ptUnit)
{
	CritterRemovePlayer(ptUnit);
	GfxDestroyUnitInfo(ptUnit);
	if (ghAct != NULL)
	{
		PathClearIfExists(ptUnit);
		UnitRoomRemoveUnit(ptUnit);
	}
	PathFreePool(0, ptUnit->ptPath);
	ptUnit->ptPath = NULL;
	UnitDestroyInventoryItems(ptUnit, 0);
	INVENTORYDestroy(ptUnit->ptInventory);
	ptUnit->ptInventory = 0;
	PlayerFreeSkillLight(ptUnit);
	UnitDestroyLight(ptUnit);
	if (ptUnit == UnitGetPlayer())
		UnitChangeControlUnit(NULL);
	UnitFreePlrInfo(0, ptUnit);
	PlayerTellNear();
}

void __fastcall PlayerUpdate(UNIT *ptUnit)
{
	DWORD dwFlags;
	UNITMODEARGS tArgs;

	BOOL fDone;
	PATH *hPath;
	SKILL *hSkill;
	BOOL fMore;
	DWORD dwFrame;
	int nEnd;
	DWORD dwEnd;
	GAMEROOM *hRoom;
	DWORD dwLevel;
	DWORD dwBits;
	BOOL fTown;
	UNIT *ptTarget;
	int i;

	fDone = FALSE;
	hPath = ptUnit->ptPath;
	if (sgatPlrModeInfo[UnitGetMode(ptUnit)].dwMoveType == 1)
	{
		fDone = UnitModeUpdateWalkStep(ptUnit);
		PlayerTellRoom(ptUnit);
		UnitSndUpdateFootsteps(ptUnit);
	}
	if (sgatPlrModeInfo[UnitGetMode(ptUnit)].dwMoveType == 2)
	{
		hSkill = UnitGetSkillThirdCached(ptUnit);
		if (hSkill != NULL)
		{
			dwFlags = SkillsGetNodeFlags(hSkill);
			fMore = TRUE;
			if (dwFlags & 1)
			{
				if (UnitModeUpdateWalkStep(ptUnit) != FALSE)
				{
					SkillsSetNodeFlags(hSkill, dwFlags | 2);
					SkillsOnSelectedSkillUse(ptUnit);
					fMore = FALSE;
				}
				PlayerTellRoom(ptUnit);
			}
			dwFrame = ptUnit->bAnimEvent;
			if (fMore != FALSE && UnitReadFlagBits(ptUnit, 64) == 0 && (dwFrame == 1 || dwFrame == 2 || dwFrame == 3))
				SkillsOnSelectedSkillUse(ptUnit);
		}
	}
	switch (sgatPlrModeInfo[UnitGetMode(ptUnit)].dwAnimType)
	{
	case 0:
		UnitStepAnimState(ptUnit);
		break;
	case 1:
		if (UnitTestAnimComplete(ptUnit) == FALSE)
			UnitStepAnimState(ptUnit);
		break;
	case 2:
		if (UnitTestAnimComplete(ptUnit) != FALSE)
		{
			ptUnit->nAnimPos = ptUnit->nAnimLength - 256;
			ptUnit->nAnimRate = 0;
		}
		else
			UnitStepAnimState(ptUnit);
		break;
	case 3:
		ptUnit->nAnimPos = 256;
		ptUnit->nAnimRate = 0;
		break;
	}
	if (UnitGetMode(ptUnit) == 18 && UnitReadFlagBits(ptUnit, 16384) != 0)
		GfxUnitLoadSet(ptUnit, 0);
	nEnd = sgatPlrModeInfo[UnitGetMode(ptUnit)].nEndType;
	dwEnd = 0;
	if (nEnd != 1)
	{
		if (nEnd > 1 && nEnd <= 3)
			dwEnd = UnitTestAnimComplete(ptUnit);
	}
	else
		dwEnd = fDone;
	if (dwEnd != 0)
	{
		if (UnitGetMode(ptUnit) == 19)
		{
			for (i = 0; i < 7; i++)
				((DWORD *)&tArgs)[i] = 0;
			tArgs.field_00 = ClientUnitGetX(ptUnit);
			tArgs.field_04 = ClientUnitGetY(ptUnit);
			StepSnapToSquare(hPath);
			PathRestoreType(hPath);
			PlayerOnMode(6, ptUnit, &tArgs, 1);
		}
		else if (PlayerGetKept(ptUnit) == 0)
			PlayerOnMode(7, ptUnit, NULL, 1);
		else if (ptUnit->eType == UNIT_PLAYER)
			((PLRINFO *)ptUnit->pTypeData)->dwKeptCmdPending = 1;
	}
	if (UnitGetRoomChanged(ptUnit) != 0)
	{
		UnitSetRoomChanged(ptUnit, 0);
		if (ptUnit == UnitGetPlayer())
		{
			hRoom = UnitGetPathRoom(ptUnit);
			if (hRoom != NULL)
			{
				dwLevel = DungeonRoomGetLevelId(hRoom);
				dwBits = UnitGetPlayerLevelBits(ptUnit);
				dwBits |= DungeonGetPortalLevelBit(dwLevel);
				UnitSetPlayerLevelBits(ptUnit, dwBits);
				DungeonActSyncAnimFrames(ghAct, PathGetPrevRoom(ptUnit->ptPath), UnitGetPathRoom(ptUnit));
				fTown = DungeonRoomIsTown(hRoom) != 0;
				if (sgfInTown != fTown && fTown == FALSE)
					UINPCMenuOnLeaveTown(ptUnit);
				sgfInTown = fTown;
				EnvSetUnreadValue(DungeonRoomGetKindFlag(hRoom));
				QuestsFXOnPlayerRoomChange(hRoom);
			}
		}
	}
	PathStepFacing(hPath);
	if (UnitGetMode(ptUnit) == 3 && ptUnit == UnitGetPlayer() && StatsUnitGetValue(ptUnit, 10, 0) == 0)
	{
		for (i = 0; i < 7; i++)
			((DWORD *)&tArgs)[i] = 0;
		hPath = ptUnit->ptPath;
		ptTarget = UnitFindPathTarget(ptUnit);
		if (PathGetTarget(hPath) != NULL)
		{
			tArgs.field_00 = UnitGetType(ptTarget);
			tArgs.field_04 = UnitGetId(ptTarget);
			PlayerOnMode(0, ptUnit, &tArgs, 0);
		}
		else
		{
			tArgs.field_00 = PathGetTargetX(hPath);
			tArgs.field_04 = PathGetTargetY(hPath);
			PlayerOnMode(1, ptUnit, &tArgs, 0);
		}
	}
	if (StatsUnitTestHasAction(ptUnit) != FALSE)
		SkillsUpdateActiveStates(ptUnit);
	switch (UnitGetMode(ptUnit))
	{
	case 1:
	case 5:
	{ GAMECOORD tPos;
		tPos.dwX = ClientUnitGetX(ptUnit);
		tPos.dwY = ClientUnitGetY(ptUnit);
		hRoom = UnitGetPathRoom(ptUnit);
		if (hRoom != NULL)
		{
			if (CollisnTestPattern(hRoom, tPos.dwX, tPos.dwY, PathGetCollisionPatternByUnit(ptUnit), 3073) != 0)
			{
				(void)CollisnFindSpawnPointNear(hRoom, &tPos, UnitGetSizeX(ptUnit), 3073, 1);
				UnitWarpToPoint(ptUnit, (int)tPos.dwX, (int)tPos.dwY, 0);
			}
		}
	}
	}
}

static inline void PlayerStandAtOwnPlace(UNIT *ptUnit, DWORD dwStand)
{
	DWORD dwX;
	DWORD dwY;

	UnitModeChange(ptUnit, dwStand);
	if (ptUnit == UnitGetPlayer())
	{
		dwX = ClientUnitGetX(ptUnit);
		dwY = ClientUnitGetY(ptUnit);
		if (dwX != 0 && dwY != 0)
			UnitModeApplyServerPosition(ptUnit, dwX, dwY, 0, 0, 0);
	}
}

static __inline BOOL PlayerTestCanBlock(UNIT *ptUnit)
{
	DWORD dwWeaponClass;

	if (INVENTORYFindShieldInHands(ptUnit->ptInventory, 0) != FALSE)
		return TRUE;
	COMPOSITGetUnitWeaponClass(ptUnit, ptUnit->ptInventory, &dwWeaponClass, -1, 1);
	if (dwWeaponClass == 13)
		return TRUE;
	return FALSE;
}

static inline void PlayerEndSkill(UNIT *ptUnit, UNIT *ptPlayer)
{
	SKILL *hSkill;
	DWORD dwFlags;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (hSkill != NULL)
	{
		dwFlags = SkillsGetNodeFlags(hSkill);
		if (dwFlags & 1)
		{
			SkillsSetNodeFlags(hSkill, dwFlags | 2);
			SkillsOnSelectedSkillUse(ptUnit);
		}
		else if (ptUnit != ptPlayer && UnitReadFlagBits(ptUnit, 64) == 0)
			SkillsOnSelectedSkillUse(ptUnit);
	}
}

static inline void PlayerDie(UNIT *ptUnit)
{
	ItemSetWeaponClassesNone();
	PathReplaceCollisionMask(ptUnit, 0);
	UnitSetDead(ptUnit);
	UnitSetFlag0(ptUnit, CUNITFLAG_04, FALSE);
	if (StatsGetState(ptUnit, 7) == 0)
		UnitSetFlag0(ptUnit, CUNITFLAG_02, FALSE);
	GfxUnitFreeCofNodesKeepDeath(ptUnit);
	GfxUnitSetAllModesLoaded(ptUnit, 0);
	StatsUnitSetValue(ptUnit, 6, 0, 0);
}

static inline BOOL PlayerTestSkillMessage(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	SKILL *hSkill;
	DWORD dwKey;

	hSkill = SkillsFindByKey(ptUnit, ptArgs->field_00, ptArgs->field_04);
	if (hSkill != NULL)
	{
		if (PlayerValidateSkill(ptUnit, &hSkill, NULL) == FALSE)
			return FALSE;
		dwKey = ptArgs->field_00;
#line 812
		ptArgs->field_00 = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
		if (ptArgs->field_00 != dwKey)
			ptArgs->field_04 = (DWORD)-1;
	}
	return TRUE;
}

DWORD __fastcall PlayerOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs, DWORD dwForce)
{
	UNIT *ptPlayer;
	PATH *hPath;
	DWORD dwWalk;
	DWORD dwStand;
	BOOL fDead;

	PlayerFreeSkillLight(ptUnit);
	ptPlayer = UnitGetPlayer();
	if (dwMode != 19)
	{
		PlayerEndSkill(ptUnit, ptPlayer);
		UnitSetSkillThirdCached(ptUnit, 0);
	}
	hPath = ptUnit->ptPath;
	if (ptUnit->dwMode == 19)
	{
		if (dwForce == 0)
			return 1;
		StepSnapToSquare(hPath);
	}
	PathRestoreType(hPath);
	if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)) != FALSE)
	{
		dwStand = 5;
		dwWalk = 6;
	}
	else
	{
		dwStand = 1;
		dwWalk = 2;
	}
	switch (dwMode)
	{
	case 22:
		if (PlayerTestSkillMessage(ptUnit, ptArgs) != FALSE && SkillsStartAtUnit(ptUnit, ptArgs) != 0)
			return 1;
		PlayerStandAtOwnPlace(ptUnit, dwStand);
		return 0;
	case 21:
		if (PlayerTestSkillMessage(ptUnit, ptArgs) != FALSE && SkillsStartAtPlace(ptUnit, ptArgs) != FALSE)
			return 1;
		PlayerStandAtOwnPlace(ptUnit, dwStand);
		return 0;
	case 1:
		if (UnitModeFindPathToPoint(ptUnit, ptArgs->field_00, ptArgs->field_04) != 0)
		{
			UnitModeChange(ptUnit, dwWalk);
			return 1;
		}
		PlayerStandAtOwnPlace(ptUnit, dwStand);
		return 0;
	case 0:
		if (UnitModeFindPathToUnit(ptUnit, ptArgs->field_00, ptArgs->field_04) != 0)
		{
			UnitModeChange(ptUnit, dwWalk);
			return 1;
		}
		PlayerStandAtOwnPlace(ptUnit, dwStand);
		return 0;
	case 23:
		if (UnitModeFindPathToPoint(ptUnit, ptArgs->field_00, ptArgs->field_04) != 0)
		{
			UnitModeChange(ptUnit, 3);
			return 1;
		}
		PlayerStandAtOwnPlace(ptUnit, dwStand);
		return 0;
	case 24:
		if (UnitModeFindPathToUnit(ptUnit, ptArgs->field_00, ptArgs->field_04) != 0)
		{
			UnitModeChange(ptUnit, 3);
			return 1;
		}
		PlayerStandAtOwnPlace(ptUnit, dwStand);
		return 0;
	case 6:
		ptUnit->dwHitClass = ptArgs->field_08;
		UnitModeChange(ptUnit, 4);
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 1, 0, 0);
		return 1;
	case 19:
		ptUnit->dwHitClass = ptArgs->field_08;
		UnitModeAddHitOverlay(ptUnit, 19);
		if (StatsUnitTestMatchState(ptUnit) != FALSE)
			UnitSndPlayModeSounds(ptUnit, 3, TRUE);
		else
			UnitSndPlayModeSounds(ptUnit, 19, TRUE);
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 1, 0, 0);
		return 1;
	case 20:
		ptUnit->dwHitClass = ptArgs->field_08;
		StepSnapToSquare(hPath);
		PathSetType(hPath, 11);
		PathSetSquareCountdown(hPath, 5);
		PathSetTargetCoord(hPath, ptArgs->field_00, ptArgs->field_04);
		PathCompute(hPath, ptUnit, 0);
		UnitModeChange(ptUnit, 19);
		return 1;
	case 18:
		ptUnit->dwHitClass = ptArgs->field_08;
		if (PlayerTestCanBlock(ptUnit) != FALSE)
			UnitModeChange(ptUnit, 9);
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 1, 0, 0);
		return 1;
	case 8:
		if (UnitGetPlayer() == ptUnit)
			UICloseOpenPanels(1, 0);
		ptUnit->dwHitClass = ptArgs->field_08;
		if (SelectFindSelectedUnit() == ptUnit)
		{
			if ((GameGetLeftButtonState() & 8) || (GameGetRightButtonState() & 8))
			{
				GameButtonsRelease();
				SelectSetUnitHeld(0);
			}
			else
				SelectClear();
		}
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 0, 0, 0);
		UnitModeChange(ptUnit, 0);
		PlayerDie(ptUnit);
		PlayerClearKept(ptUnit);
		return 1;
	case 9:
		UnitModeChange(ptUnit, 17);
		PlayerDie(ptUnit);
		return 1;
	case 7:
		fDead = UnitIsDead(ptUnit);
		UnitSetAlive(ptUnit);
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		UnitModeChange(ptUnit, dwStand);
		if (ptArgs != NULL)
			UnitModeWalkToPoint(ptUnit, (int)ptArgs->field_00, (int)ptArgs->field_04, fDead);
		return 1;
	case 2:
		UnitModeSendActionOnUnit((WORD)ptArgs->field_00, ptArgs->field_04);
		return 1;
	case 25:
		UnitModeChange(ptUnit, 13);
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 0, 0, 0);
		return 1;
	default:
#line 1074
		D2ASSERT(0);
		return 0;
	}
}

static inline WORD PlayerStatusSnd(int eStatus)
{
#line 715
	D2ASSERT(sgNumSnds > eStatus);
	return (WORD)sganStatusSnd[eStatus];
}

static BOOL __fastcall PlayerValidateSkill(UNIT *hUnit, SKILL **phSkill, int *pnStatus)
{
	int eStatus;
	SKILLSTXT *ptSkill;
	WORD wSnd;

	if (hUnit != UnitGetPlayer())
		return TRUE;
	if (phSkill == 0 || *phSkill == 0)
		return FALSE;
	eStatus = PlrSkillsTestUsable(hUnit, *phSkill);
	if (pnStatus != NULL)
		*pnStatus = eStatus;
	ptSkill = SkillsGetNodeTypeRecord(*phSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (eStatus > 0 && (eStatus <= 2 || eStatus == 4) && MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_AttackNoMana) != 0)
	{
		*phSkill = SkillsFindByKeyAnyItem(hUnit, 0);
		eStatus = PlrSkillsTestUsable(hUnit, *phSkill);
	}
	if (eStatus == 5)
		return TRUE;
	if (eStatus != 0)
	{
		wSnd = PlayerStatusSnd(eStatus);
		if (wSnd != 0)
			UnitSndPlayPlayerEvent(hUnit, wSnd);
		return FALSE;
	}
	return TRUE;
}

static inline void PlayerMousePlayer(PLAYERMOUSE *ptMouse, DWORD dwId)
{
	if (UnitCalcEdgeDistance(ptMouse->hSelected, ptMouse->hUnit) <= 2 && UnitTestLineBlockedIgnoring(ptMouse->hSelected, ptMouse->hUnit, 2052) == FALSE)
	{
		UnitModeApplyCommand(19, ptMouse->hUnit, UNIT_PLAYER, dwId, 0);
		return;
	}
	UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, UNIT_PLAYER, dwId, 0);
	PlayerSetKept(19, ptMouse->hUnit, UNIT_PLAYER, dwId);
}

void __fastcall PlayerSendCommandToUnit(UNIT *ptUnit)
{
	PLAYERMOUSE tMouse;

	tMouse.hSelected = ptUnit;
	tMouse.hUnit = UnitGetPlayer();
	tMouse.dwUnitCmd = 2;
	PlayerMousePlayer(&tMouse, UnitGetId(ptUnit));
}

BOOL __fastcall PlayerTestSkillInReach(SKILL *hSkill, UNIT *hTarget, int *pnRange, int *pnDist)
{
	UNIT *hUnit = UnitGetPlayer();
	SKILLSTXT *ptSkill;
	int nLevel;

	if (hUnit != NULL && hSkill != NULL && hTarget != NULL)
	{
		ptSkill = SkillsGetNodeTypeRecord(hSkill);
		if (ptSkill != NULL)
		{
			nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
			*pnRange = SkillsCalcSkillsFormula(hUnit, ptSkill->aurarangecalc, ptSkill->skill, nLevel);
			*pnDist = UnitGetProximityMetric(hUnit, hTarget);
			if (*pnDist <= *pnRange)
				return TRUE;
			return FALSE;
		}
	}
	return FALSE;
}

void __fastcall PlayerSetButtonUp(void)
{
	sgfPlayerButtonDown = FALSE;
}

static BOOL PlayerLeftButtonDown(PLAYERMOUSE *ptMouse)
{
	SKILL *hSkill;
	UNIT *ptItem;

	if (PlayerUpdateButtonKept(ptMouse) == FALSE)
		return TRUE;
	hSkill = UnitGetLeftSkill(ptMouse->hUnit);
	ptMouse->hSkill = hSkill;
	if (UnitTestPlayerModeForClick(ptMouse->hUnit, hSkill) != FALSE)
	{
		ptMouse->dwFlags |= 128;
		PlayerUseMouseSkill(ptMouse);
		return TRUE;
	}
	if (CursorGetState() == 6)
		UISendCursorItemBack();
	else if (CursorGetState() == 8)
		MsgSendCommandDword(76, 0xFFFFFFFF);
	ptItem = INVENTORYGetCursorItem(ptMouse->hUnit->ptInventory);
	if (ptItem != NULL)
	{
		MsgSendCommandDword(23, ptItem->dwId);
		return FALSE;
	}
	return TRUE;
}

static BOOL PlayerLeftButtonHeld(PLAYERMOUSE *ptMouse)
{
	SKILL *hSkill;
	DWORD dwValue;
	DWORD dwOther;
	PATH *hPath;
	int nSpeed;
	int nVelocity;
	BOOL fChange;

	fChange = FALSE;
	if (PlayerUpdateButtonKept(ptMouse) == FALSE)
		return TRUE;
	hSkill = UnitGetLeftSkill(ptMouse->hUnit);
	ptMouse->hSkill = hSkill;
	if (UnitTestPlayerModeForClick(ptMouse->hUnit, hSkill) == FALSE)
		return TRUE;
	UnitGetLookupBytes((DWORD)ptMouse->hUnit, UnitGetClass(ptMouse->hUnit), &dwValue, &dwOther);
	dwValue <<= 8;
	hPath = ptMouse->hUnit->ptPath;
	nSpeed = (int)((DWORD)StatsUnitGetValue(ptMouse->hUnit, 67, 0) * dwValue) / 100;
	nVelocity = (int)PathGetVelocity(hPath);
	if (nVelocity == nSpeed)
	{
		if (ptMouse->dwFlags & 64)
			fChange = TRUE;
	}
	else if (!(ptMouse->dwFlags & 64))
		fChange = TRUE;
	if (ptMouse->hSelected != NULL)
	{
		if (ptMouse->hSelected != UnitFindPathTarget(ptMouse->hUnit) || fChange != FALSE)
		{
			PathSetTarget(hPath, ptMouse->hSelected);
			ptMouse->dwFlags |= 128;
		}
	}
	else if (!(ptMouse->dwFlags & 32))
	{
		if (PlayerGetKept(ptMouse->hUnit) != 0)
			return TRUE;
		ptMouse->dwFlags |= 128;
	}
	PlayerUseMouseSkill(ptMouse);
	return TRUE;
}

static BOOL PlayerLeftButtonUp(PLAYERMOUSE *ptMouse)
{
	DWORD dwId;
	UNIT *ptPet;
	ROSTERPETARGS *ptPetInfo;

	PlayerUpdateButtonKept(ptMouse);
	dwId = RosterPetsFindFirstOfKind(ptMouse->hUnit, 7, FALSE);
	if (dwId != 0xFFFFFFFF)
	{
		ptPet = UnitGetFromId(dwId, UNIT_MONSTER);
		if (ptPet != NULL)
		{
			ptPetInfo = RosterPetsFindInfo(dwId);
			if (ptPetInfo->field_08 == 2)
				SelectSetPetInfoValue(ptMouse->hUnit, ptPet, 0);
		}
	}
	PlayerOnLeftButtonUp(ptMouse);
	return FALSE;
}

static BOOL PlayerRightButtonDown(PLAYERMOUSE *ptMouse)
{
	SKILL *hSkill;

	if (PlayerUpdateButtonKept(ptMouse) != FALSE)
	{
		hSkill = UnitGetRightSkill(ptMouse->hUnit);
		ptMouse->hSkill = hSkill;
		if (UnitTestPlayerModeForClick(ptMouse->hUnit, hSkill) != FALSE)
		{
#line 2525
			switch (DataTblsGetSkills(SkillsGetNodeType(ptMouse->hSkill, D2_THIS_FILE, __LINE__))->range)
			{
			case 1:
				if (!(ptMouse->dwFlags & 64))
					ptMouse->dwFlags |= 128;
				break;
			}
			PlayerUseMouseSkill(ptMouse);
		}
	}
	return TRUE;
}

static DWORD __fastcall PlayerOnRightButtonHeld(PLAYERMOUSE *ptMouse);

BOOL __fastcall PlayerOnMouseButton(DWORD dwButton, DWORD dwX, DWORD dwY, WORD wFlags)
{
	PLAYERMOUSE tMouse;
	int i;

	if (UIGetState(9) != 0)
		return FALSE;
	if (sgfPlayerButtonDown != FALSE && (dwX != 0 || dwY != 0))
		return FALSE;
	sgfPlayerButtonDown = TRUE;
	ScrollCalcGamePosition((int *)&dwX, (int *)&dwY);
	for (i = 0; i < 8; i++)
		((DWORD *)&tMouse)[i] = 0;
	tMouse.dwFlags = 0;
	tMouse.hUnit = UnitGetPlayer();
	tMouse.hSelected = SelectFindSelectedUnit();
	tMouse.dwX = dwX;
	tMouse.dwY = dwY;
	if (tMouse.hSelected != NULL)
	{
		switch (tMouse.hSelected->eType)
		{
		case UNIT_OBJECT:
		case UNIT_ITEM:
			tMouse.dwX = ClientUnitGetX(tMouse.hSelected);
			tMouse.dwY = ClientUnitGetY(tMouse.hSelected);
			break;
		}
	}
	if (wFlags & 8)
	{
		if (StatsUnitGetValue(tMouse.hUnit, 10, 0) != 0)
			tMouse.dwFlags |= 64;
	}
	if (wFlags & 4)
		tMouse.dwFlags |= 32;
	switch (dwButton)
	{
	case 0:
		if (tMouse.hSelected != NULL)
			SelectSetUnitHeld(tMouse.hSelected);
		else
			SelectClear();
		tMouse.dwFlags |= 5;
		return PlayerLeftButtonDown(&tMouse);
	case 1:
		tMouse.dwFlags |= 9;
		return PlayerLeftButtonHeld(&tMouse);
	case 2:
		SelectClear();
		tMouse.dwFlags |= 17;
		return PlayerLeftButtonUp(&tMouse);
	case 3:
		if (tMouse.hSelected != NULL)
			SelectSetUnitHeld(tMouse.hSelected);
		else
			SelectClear();
		tMouse.dwFlags |= 6;
		return PlayerRightButtonDown(&tMouse);
	case 4:
		tMouse.dwFlags |= 10;
		return PlayerOnRightButtonHeld(&tMouse);
	case 5:
		SelectClear();
		tMouse.dwFlags |= 18;
		return PlayerOnRightButtonUp(&tMouse);
	default:
		return TRUE;
	}
}
static void __fastcall PlayerOnLeftButtonUp(PLAYERMOUSE *ptMouse)
{
	UNIT *hUnit = ptMouse->hUnit;
	DWORD dwCmd;
	PATH *hPath;
	DWORD dwX;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return;
	if (UnitFindPathTarget(hUnit) != NULL)
		return;
	switch (hUnit->dwMode)
	{
	case 2:
	case 6:
		dwCmd = 1;
		break;
	case 3:
		dwCmd = 3;
		break;
	default:
		return;
	}
	hPath = hUnit->ptPath;
	PathSetTargetCoord(hPath, ptMouse->dwX, ptMouse->dwY);
	if (PathCompute(hPath, hUnit, 0) != 0)
	{
		DWORD dwY;
		dwX = PathGetStepX(hPath);
		dwY = PathGetStepY(hPath);
		UnitModeApplyCommand(dwCmd, hUnit, dwX, dwY, 0);
	}
}

static inline BOOL PlayerMouseSkill(PLAYERMOUSE *ptMouse)
{
	return PlayerValidateSkill(ptMouse->hUnit, &ptMouse->hSkill, NULL);
}

static inline void PlayerMouseObject(PLAYERMOUSE *ptMouse, DWORD dwId)
{
	UNIT *hObject;
	OBJECTSTXT *ptObjectData;
	BOOL fOperate;

	hObject = UnitGetFromId(dwId, UNIT_OBJECT);
	if (hObject == NULL)
		return;
	ptObjectData = ObjTblsGetObject(UnitGetClass(hObject));
#line 1220
	D2ASSERT(ptObjectData);
	fOperate = TRUE;
	if (UnitGetClass(hObject) == 59 && StatsGetState(UnitGetPlayer(), 102) != 0)
		fOperate = FALSE;
	if (UnitIsNearObject(ptMouse->hUnit, ptMouse->hSelected) != FALSE && UnitTestLineBlockedIgnoring(ptMouse->hUnit, ptMouse->hSelected, 2052) == FALSE)
	{
		if (fOperate != FALSE)
			UnitModeApplyCommand(19, ptMouse->hUnit, UNIT_OBJECT, dwId, 0);
		return;
	}
	PlayerGoTo(ptMouse->dwMoveCmd, ptMouse->hUnit, ClientUnitGetX(ptMouse->hSelected), ClientUnitGetY(ptMouse->hSelected));
	if (fOperate != FALSE)
		PlayerSetKept(19, ptMouse->hUnit, UNIT_OBJECT, dwId);
}

static inline BOOL PlayerMousePrepare(PLAYERMOUSE *ptMouse)
{
	SKILLSTXT *ptSkill;
	GAMEROOM *hRoom;
	UNIT *ptKept;
	int nKept;
	DWORD dwFlags;
	BOOL fArg;
	DWORD dwRange;

	dwRange = SkillsGetNodeRangeForUnit(ptMouse->hUnit, ptMouse->hSkill);
	if (ptMouse->hSkill != NULL && (ptMouse->dwFlags & 2) && dwRange != 1)
	{
		ptSkill = SkillsGetNodeTypeRecord(ptMouse->hSkill);
		if (ptSkill == NULL)
			return FALSE;
		hRoom = UnitGetPathRoom(ptMouse->hUnit);
		if (MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_InTown) == 0 && DungeonRoomIsTown(hRoom) != FALSE)
		{
			UnitSndPlayPlayerEvent(ptMouse->hUnit, 24);
			return FALSE;
		}
		if (MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_passive) != 0)
			return FALSE;
	}
	if (ptMouse->dwFlags & 64)
	{
		ptMouse->dwMoveCmd = 3;
		ptMouse->dwUnitCmd = 4;
	}
	else
	{
		ptMouse->dwMoveCmd = 1;
		ptMouse->dwUnitCmd = 2;
	}
	nKept = PlayerGetKept(ptMouse->hUnit);
	if (nKept != 0)
	{
		if (nKept == 19)
		{
			ptKept = UnitGetFromId(PlayerGetKeptId(ptMouse->hUnit), PlayerGetKeptType(ptMouse->hUnit));
			if (ptKept != NULL)
				PlayerClearKept(ptMouse->hUnit);
		}
		else
			PlayerClearKept(ptMouse->hUnit);
	}
	if (ptMouse->hSkill == NULL)
		return FALSE;
	dwFlags = ptMouse->dwFlags;
	fArg = (dwFlags >> 5) & 1;
	if ((dwFlags & 2) && ptMouse->hSelected == NULL)
		fArg = TRUE;
	ptMouse->hSelected = SelectFindSkillTarget(ptMouse->hSkill, ptMouse->hSelected, &ptMouse->dwX, &ptMouse->dwY, (BYTE)dwFlags, fArg);
	if (CursorGetState() == 6)
		UISendCursorItemBack();
	else if (CursorGetState() == 8)
		MsgSendCommandDword(76, 0xFFFFFFFF);
	return TRUE;
}

static inline BOOL PlayerTestSkillInTown(SKILL *hSkill)
{
	SKILLSTXT *ptSkill;

	if (hSkill == NULL)
		return FALSE;
#line 1882
	ptSkill = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__));
	if (MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_InTown) != 0)
		return TRUE;
	return FALSE;
}

static inline void PlayerMouseWalk(PLAYERMOUSE *ptMouse, UNIT *hUnit)
{
	if (PlayerClampWalk(ptMouse->hUnit, ptMouse) == FALSE)
		return;
	PlayerGoTo(ptMouse->dwMoveCmd, hUnit, ptMouse->dwX, ptMouse->dwY);
	SelectSetUnitHeld(0);
}

static void __fastcall PlayerUseMouseSkill(PLAYERMOUSE *ptMouse)
{
	SKILLSTXT *ptSkill;
	UNIT *hUnit;
	UNIT *hSelected;
	DWORD dwFlags;
	BOOL fItemSkill;
	int eTOU;
	DWORD dwId;
	MONSTATS *ptMonStats;
	DWORD dwRange;
	int nStatus;
	BOOL fTarget;
	PTSKILLSTXT ptNode;
	SKILL **phSkill;
	DWORD dwNoTarget;

	if (PlayerMousePrepare(ptMouse) == FALSE)
		return;
	hSelected = ptMouse->hSelected;
	hUnit = ptMouse->hUnit;
	dwFlags = ptMouse->dwFlags;
	phSkill = &ptMouse->hSkill;
	fItemSkill = FALSE;
	dwRange = SkillsGetNodeRangeForUnit(hUnit, *phSkill);
	ptSkill = NULL;
	if (*phSkill != 0)
	{
		ptSkill = SkillsGetNodeTypeRecord(*phSkill);
		if (ptSkill == NULL)
			goto ground;
	}
	if (hSelected == NULL)
		goto ground;
	if (ptSkill == NULL)
		goto unit;
	if ((ptMouse->dwFlags & 2) && dwRange != 1)
	{
		switch (UnitGetType(hSelected))
		{
		case UNIT_OBJECT:
		case UNIT_ITEM:
			if (MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_TargetItem) == 0)
				goto ground;
			fItemSkill = TRUE;
			break;
		case 5:
			dwFlags |= 256;
			goto ground;
		}
	}
	if (UnitGetType(hSelected) != UNIT_MONSTER || UnitIsDead(hSelected) == FALSE || MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_TargetCorpse) != 0)
		goto unit;
ground:
	dwNoTarget = dwFlags & 32;
	if (dwNoTarget == 0 && (!(dwFlags & 2) || dwRange == 1))
	{
		PlayerMouseWalk(ptMouse, hUnit);
		return;
	}
	nStatus = 0;
	if (PlayerValidateSkill(ptMouse->hUnit, phSkill, &nStatus) == FALSE)
		return;
#line 1967
	if (*phSkill != 0 && SkillsGetNodeType(*phSkill, D2_THIS_FILE, __LINE__) == 0 && nStatus == 1 && dwNoTarget == 0)
	{
		PlayerMouseWalk(ptMouse, hUnit);
		return;
	}
	PlayerSendSkillCommand(ptMouse, 0);
	SelectSetUnitHeld(0);
	return;
unit:
	eTOU = UnitGetType(hSelected);
	dwId = UnitGetId(hSelected);
	if (fItemSkill == FALSE)
	{
		switch (eTOU)
		{
		case UNIT_OBJECT:
		case UNIT_ITEM:
		case 5:
			if ((dwFlags & 2) && dwRange != 1)
				return;
			break;
		}
	}
	if (SkillsGetNodeModeIfAny(hUnit, *phSkill) != 0)
	{
		if (*phSkill != 0)
		{
			ptNode = SkillsGetNodeTypeRecord(*phSkill);
			if (ptNode != NULL && MONSTATS_TESTFLAG(ptNode, SKILLSTXT_FLAG_TargetItem) != 0)
			{
				if (PlayerValidateSkill(ptMouse->hUnit, phSkill, NULL) != FALSE)
					PlayerSendSkillCommand(ptMouse, 1);
				return;
			}
		}
		fTarget = UnitReadFlagBits(hSelected, CUNITFLAG_04);
		if (fTarget != FALSE && MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_TargetPet) == 0 && MONSTATS_TESTFLAG(ptSkill, SKILLSTXT_FLAG_TargetAlly) == 0)
			fTarget = UnitTestSelectEnemy(hUnit, hSelected);
		if (fTarget != FALSE)
		{
			if (eTOU == UNIT_OBJECT)
			{
				if (dwFlags & 32)
					return;
				PlayerMouseObject(ptMouse, dwId);
				return;
			}
			if (eTOU == UNIT_PLAYER)
			{
				if (DungeonRoomIsTown(UnitGetPathRoom(hSelected)) != FALSE && DungeonRoomIsTown(UnitGetPathRoom(hUnit)) != FALSE)
				{
					PlayerMousePlayer(ptMouse, dwId);
					return;
				}
				PlayerUseMouseSkillOnUnit(ptMouse, UNIT_PLAYER, dwId);
				return;
			}
			if (DungeonRoomIsTown(UnitGetPathRoom(hSelected)) != FALSE)
			{
				if (PlayerTestSkillInTown(*phSkill) == FALSE)
					return;
				PlayerUseMouseSkillOnUnit(ptMouse, eTOU, dwId);
				return;
			}
			PlayerUseMouseSkillOnUnit(ptMouse, eTOU, dwId);
			return;
		}
		if (dwFlags & 32)
		{
			if (PlayerValidateSkill(ptMouse->hUnit, phSkill, NULL) != FALSE)
				PlayerSendSkillCommand(ptMouse, 0);
			return;
		}
	}
	if (dwFlags & 32)
		return;
	if (eTOU != UNIT_MONSTER)
	{
		PlayerInteractWithSelected(ptMouse, eTOU, dwId);
		return;
	}
	if (!(dwFlags & 4))
		return;
	ptMonStats = DataTblsGetMonStats(UnitGetClass(hSelected));
	if (ptMonStats != NULL && MONSTATS_TESTFLAG(ptMonStats, MONSTATS_FLAG_interact) != 0)
	{
		PlayerInteractWithSelected(ptMouse, UNIT_MONSTER, dwId);
		return;
	}
	UnitModeApplyCommand(ptMouse->dwUnitCmd, hUnit, UNIT_MONSTER, dwId, 0);
}

static void __fastcall PlayerSendSkillCommand(PLAYERMOUSE *ptMouse, DWORD dwOnUnit)
{
	DWORD eTOU;
	DWORD dwId;
	DWORD dwFlags;

	if ((int)CursorGetY() > UIGetWorldClickLimitY())
		return;
	if (dwOnUnit == 1)
	{
		eTOU = UnitGetType(ptMouse->hSelected);
		dwId = UnitGetId(ptMouse->hSelected);
		dwFlags = ptMouse->dwFlags;
		if (dwFlags & 1)
		{
			if (dwFlags & 32)
			{
				if (dwFlags & 8)
					UnitModeApplyCommand(10, ptMouse->hUnit, eTOU, dwId, 0);
				else
					UnitModeApplyCommand(7, ptMouse->hUnit, eTOU, dwId, 0);
			}
			else if (dwFlags & 8)
				UnitModeApplyCommand(9, ptMouse->hUnit, eTOU, dwId, 0);
			else
				UnitModeApplyCommand(6, ptMouse->hUnit, eTOU, dwId, 0);
		}
		dwFlags = ptMouse->dwFlags;
		if (!(dwFlags & 2))
			return;
		if (dwFlags & 32)
		{
			if (dwFlags & 8)
				UnitModeApplyCommand(17, ptMouse->hUnit, eTOU, dwId, 0);
			else
				UnitModeApplyCommand(14, ptMouse->hUnit, eTOU, dwId, 0);
		}
		else if (dwFlags & 8)
			UnitModeApplyCommand(16, ptMouse->hUnit, eTOU, dwId, 0);
		else
			UnitModeApplyCommand(13, ptMouse->hUnit, eTOU, dwId, 0);
		return;
	}
	dwFlags = ptMouse->dwFlags;
	if (dwFlags & 1)
	{
		if (dwFlags & 8)
			UnitModeApplyCommand(8, ptMouse->hUnit, ptMouse->dwX, ptMouse->dwY, 0);
		else
			UnitModeApplyCommand(5, ptMouse->hUnit, ptMouse->dwX, ptMouse->dwY, 0);
	}
	dwFlags = ptMouse->dwFlags;
	if (dwFlags & 2)
	{
		if (dwFlags & 8)
			UnitModeApplyCommand(15, ptMouse->hUnit, ptMouse->dwX, ptMouse->dwY, 0);
		else
			UnitModeApplyCommand(12, ptMouse->hUnit, ptMouse->dwX, ptMouse->dwY, 0);
	}
}

__inline BOOL __fastcall PlayerGoTo(DWORD dwCmd, UNIT *hUnit, DWORD dwX, DWORD dwY)
{
	PATH *hPath = hUnit->ptPath;
	DWORD dwPathX;
	DWORD dwPathY;

	PathSetTargetCoord(hPath, dwX, dwY);
	if (PathCompute(hPath, hUnit, 0) == 0)
		return FALSE;
	dwPathX = PathGetStepX(hPath);
	dwPathY = PathGetStepY(hPath);
	UnitModeApplyCommand(dwCmd, hUnit, dwPathX, dwPathY, 0);
	return TRUE;
}

static inline void PlayerGoIntoReach(PLAYERMOUSE *ptMouse, DWORD eTOU, DWORD dwId)
{
	int nRange;
	int nDist;
	int nDR;
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;

	nRange = 0;
	nDist = 0;
#line 1327
	D2ASSERT(ptMouse->hSelected);
	D2ASSERT(ptMouse->hUnit);
	if (ptMouse->dwFlags & 32)
	{
		PlayerSendSkillCommand(ptMouse, 1);
		return;
	}
	if (PlayerTestSkillInReach(ptMouse->hSkill, ptMouse->hSelected, &nRange, &nDist) != FALSE)
	{
		PlayerSendSkillCommand(ptMouse, 1);
		return;
	}
	if (ptMouse->dwFlags & 1)
		PlayerSetKept(6, ptMouse->hUnit, eTOU, dwId);
	if (ptMouse->dwFlags & 2)
		PlayerSetKept(13, ptMouse->hUnit, eTOU, dwId);
	nDR = nDist - nRange;
#line 1352
	D2ASSERT(nDR > 0);
	D2ASSERT(nDist);
	nUnitX = (int)ClientUnitGetX(ptMouse->hUnit);
	nUnitY = (int)ClientUnitGetY(ptMouse->hUnit);
	nDX = (int)ClientUnitGetX(ptMouse->hSelected) - nUnitX;
	nDY = (int)ClientUnitGetY(ptMouse->hSelected) - nUnitY;
	PlayerGoTo(ptMouse->dwMoveCmd, ptMouse->hUnit, (DWORD)(nDX * nDR / nDist + nUnitX), (DWORD)(nDY * nDR / nDist + nUnitY));
}

static void __fastcall PlayerUseMouseSkillOnUnit(PLAYERMOUSE *ptMouse, DWORD eTOU, DWORD dwId)
{
	DWORD dwKind;
	DWORD dwValue;
	SKILLSTXT *ptSkill;
	UNIT *hUnit;

	if (PlayerMouseSkill(ptMouse) == FALSE)
		return;
	dwKind = SkillsGetNodeRangeForUnit(ptMouse->hUnit, ptMouse->hSkill);
	hUnit = UnitGetFromId(dwId, eTOU);
	if (hUnit == NULL)
		return;
	dwValue = UnitGetThreeIfInModeGroup(hUnit);
	if (UnitTestPositionClear(ptMouse->hUnit, ptMouse->hSelected, dwValue) != FALSE)
	{
		PlayerSendSkillCommand(ptMouse, 1);
		return;
	}
	if (ptMouse->hSkill != NULL)
	{
		ptSkill = SkillsGetNodeTypeRecord(ptMouse->hSkill);
		if (ptSkill != NULL && ptSkill->srvdofunc == 19)
		{
			PlayerGoIntoReach(ptMouse, eTOU, dwId);
			return;
		}
	}
	switch (dwKind)
	{
	case 1: case 4: break;
	default: PlayerSendSkillCommand(ptMouse, 1); return;
	}
	if (!(ptMouse->dwFlags & 32))
	{
		UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
		if (ptMouse->dwFlags & 1)
			PlayerSetKept(6, ptMouse->hUnit, eTOU, dwId);
		if (ptMouse->dwFlags & 2)
			PlayerSetKept(13, ptMouse->hUnit, eTOU, dwId);
		return;
	}
	PlayerSendSkillCommand(ptMouse, 0);
}

static inline BOOL PlayerTestKeptTarget(DWORD eTOU, DWORD dwId)
{
	UNIT *ptPlayer;
	DWORD eKept;
	DWORD dwKeptId;

	ptPlayer = UnitGetPlayer();
	if (PlayerGetKept(ptPlayer) != 19)
		return FALSE;
	eKept = PlayerGetKeptType(ptPlayer);
	dwKeptId = PlayerGetKeptId(ptPlayer);
	if (eKept == eTOU && dwKeptId == dwId)
		return TRUE;
	return FALSE;
}

static void __fastcall PlayerInteractWithSelected(PLAYERMOUSE *ptMouse, DWORD eTOU, DWORD dwId)
{
	UNIT *ptPlayer;
	UNIT *hSelected;
	MONSTATS *ptMonStats;
	BOOL fOperate;
	int nRange;

	ptPlayer = UnitGetPlayer();
	hSelected = ptMouse->hSelected;
	switch (UnitGetType(hSelected))
	{
	case UNIT_OBJECT:
		if (ptMouse->dwFlags & 8)
			return;
		ObjTblsGetObject(UnitGetClass(ptMouse->hSelected));
		fOperate = TRUE;
		if (UnitGetClass(ptMouse->hSelected) == 59 && StatsGetState(ptPlayer, 102) != 0)
			fOperate = FALSE;
		if (UnitIsNearObject(ptMouse->hUnit, ptMouse->hSelected) == FALSE || UnitTestLineBlockedIgnoring(ptMouse->hUnit, ptMouse->hSelected, 2052) != FALSE)
		{
			if (PlayerTestKeptTarget(eTOU, dwId) != FALSE)
				return;
			PlayerGoTo(ptMouse->dwMoveCmd, ptMouse->hUnit, ClientUnitGetX(ptMouse->hSelected), ClientUnitGetY(ptMouse->hSelected));
			if (fOperate != FALSE)
			{
				PlayerSetKept(19, ptMouse->hUnit, eTOU, dwId);
				GameSetClickUsed();
			}
		}
		else if (fOperate != FALSE)
		{
			UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
			GameSetClickUsed();
		}
		return;
	case UNIT_ITEM:
		if (ptMouse->dwFlags & 8)
			return;
		if ((int)UnitCalcEdgeDistance(hSelected, ptMouse->hUnit) > 4 || UnitTestLineBlockedIgnoring(ptMouse->hUnit, ptMouse->hSelected, 2052) != FALSE)
		{
			if (PlayerTestKeptTarget(eTOU, dwId) != FALSE)
				return;
			UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
			PlayerSetKept(19, ptMouse->hUnit, eTOU, dwId);
			GameSetClickUsed();
		}
		else
		{
			UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
			GameSetClickUsed();
		}
		return;
	case UNIT_PLAYER:
		if ((int)UnitCalcEdgeDistance(hSelected, ptMouse->hUnit) <= 4 && UnitTestLineBlockedIgnoring(ptMouse->hUnit, ptMouse->hSelected, 2052) == FALSE)
		{
			UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
			return;
		}
		UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
		PlayerSetKept(19, ptMouse->hUnit, eTOU, dwId);
		return;
	case 5:
		if (GameGetTickNow() < GameGetTileClickWaitTick())
			return;
		if ((int)UnitCalcEdgeDistance(ptMouse->hSelected, ptMouse->hUnit) > 4)
		{
			UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
			PlayerSetKept(19, ptMouse->hUnit, eTOU, dwId);
		}
		else
			UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
		GameSetTileClickWaitTick(GameGetTickNow() + 500);
		return;
	case UNIT_MONSTER:
		ptMonStats = DataTblsGetMonStats(UnitGetClass(ptMouse->hSelected));
		if (ptMonStats != NULL && MONSTATS_TESTFLAG(ptMonStats, MONSTATS_FLAG_interact) != 0)
			nRange = 2;
		else nRange = 5;
		break;
	default:
		nRange = 5;
		break;
	}
	if (UnitGetType(ptMouse->hSelected) == UNIT_MONSTER)
	{
		ptMonStats = DataTblsGetMonStats(UnitGetClass(ptMouse->hSelected));
		if (ptMonStats != NULL && MONSTATS_TESTFLAG(ptMonStats, MONSTATS_FLAG_interact) != 0 && MONSTATS_TESTFLAG(ptMonStats, MONSTATS_FLAG_npc) != 0)
		{
			if (ptMouse->hSelected->ptPath != NULL)
				PathClearSteps(ptMouse->hSelected->ptPath);
			MsgSendCommandFourDwords(89, UnitGetType(ptMouse->hSelected), UnitGetId(ptMouse->hSelected), ClientUnitGetX(ptMouse->hSelected), ClientUnitGetY(ptMouse->hSelected));
			MonsterSetFlagBits(ptMouse->hSelected, 1);
			UnitModeChange(ptMouse->hSelected, 1);
		}
	}
	if ((int)UnitCalcEdgeDistance(ptMouse->hSelected, ptMouse->hUnit) > nRange)
	{
		UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
		PlayerSetKept(19, ptMouse->hUnit, eTOU, dwId);
	}
	else
		UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
}

BOOL __fastcall PlayerClampWalk(UNIT *hWalker, PLAYERMOUSE *ptMouse)
{
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;
	int nLen;
	int nMin;
	float fRatio;
	DWORD dwFrame;
	DWORD dwFlags;

	nUnitX = (int)ClientUnitGetX(hWalker);
	nUnitY = (int)ClientUnitGetY(hWalker);
	nDX = (int)ptMouse->dwX - nUnitX;
	nDY = (int)ptMouse->dwY - nUnitY;
	if (PLAYER_ABS(nDX) >= 256 || PLAYER_ABS(nDY) >= 256)
		return FALSE;
	if (PLAYER_ABS(nDX) < 1 && PLAYER_ABS(nDY) < 1)
		return FALSE;
	nLen = DLightMapCalcLength(nDX, nDY);
	if (nLen <= 1)
		nLen = 1;
	nMin = 3;
	dwFlags = ptMouse->dwFlags;
	if ((dwFlags & 4) && (dwFlags & 64))
		nMin = 5;
	else if (dwFlags & 8)
	{
		if (dwFlags & 64)
			nMin = 5;
		else
			nMin = 4;
	}
	else if (dwFlags & 16)
		nMin = 0;
	if (nLen < nMin)
	{
		fRatio = (float)nMin / nLen;
		nDX = (int)(nDX * fRatio);
		nDY = (int)(nDY * fRatio);
	}
	ptMouse->dwX = (DWORD)(nDX + nUnitX);
	ptMouse->dwY = (DWORD)(nDY + nUnitY);
	dwFrame = GameGetFrameNumber();
	if (hWalker->eType == UNIT_PLAYER && (ptMouse->dwFlags & 8))
	{
		switch (hWalker->dwMode)
		{
		case 2:
		case 3:
		case 6:
			if (dwFrame - sgdwFrame101459f0 < 7)
				return FALSE;
			break;
		}
	}
	sgdwFrame101459f0 = dwFrame;
	return TRUE;
}

static BOOL __fastcall PlayerUpdateButtonKept(PLAYERMOUSE *ptMouse)
{
	int eTOU;
	int nMode;

	if (ptMouse->dwFlags & 16)
	{
		sgdwButtonDownKind = 0;
		return FALSE;
	}
	if (ptMouse->dwFlags & 4)
	{
		sgdwButtonDownKind = (ptMouse->hSelected != NULL) + 1;
		return TRUE;
	}
	if (ptMouse->dwFlags & 8)
	{
		if (sgdwButtonDownKind == 0)
			return FALSE;
		if (ptMouse->hSelected != NULL)
		{
			eTOU = (int)ptMouse->hSelected->eType;
			if (eTOU < 0 || (eTOU > 1 && eTOU != 5))
				return FALSE;
			nMode = UnitGetMode(ptMouse->hUnit);
			if (nMode == 2 || nMode == 3 || nMode == 6)
				return FALSE;
		}
	}
	return TRUE;
}
static DWORD __fastcall PlayerOnRightButtonHeld(PLAYERMOUSE *ptMouse)
{
	if (PlayerUpdateButtonKept(ptMouse) != FALSE)
	{
		ptMouse->hSkill = UnitGetRightSkill(ptMouse->hUnit);
		if (UnitTestPlayerModeForClick(ptMouse->hUnit, ptMouse->hSkill) != FALSE)
		{
#line 2557
			switch (DataTblsGetSkills(SkillsGetNodeType(ptMouse->hSkill, D2_THIS_FILE, __LINE__))->range)
			{
			case 1:
				if (!(ptMouse->dwFlags & 64))
					ptMouse->dwFlags |= 128;
				break;
			}
			PlayerUseMouseSkill(ptMouse);
		}
	}
	return TRUE;
}

static DWORD __fastcall PlayerOnRightButtonUp(PLAYERMOUSE *ptMouse)
{
	DWORD dwId;
	ROSTERPETARGS *ptPetInfo;

	PlayerUpdateButtonKept(ptMouse);
	dwId = RosterPetsFindFirstOfKind(ptMouse->hUnit, 7, FALSE);
	if (dwId != 0xFFFFFFFF)
	{
		UNIT *ptPet = UnitGetFromId(dwId, UNIT_MONSTER);
		if (ptPet != NULL)
		{
			ptPetInfo = RosterPetsFindInfo(dwId);
			if (ptPetInfo->field_08 == 2)
				SelectSetPetInfoValue(ptMouse->hUnit, ptPet, 0);
		}
	}
	return 0;
}
void __fastcall PlayerRemoveBodyItems(SCMD_67 *ptCmd)
{
	UNIT *hUnit;
	UNIT *hDeadBody;
	PATH *hPath;
	DWORD dwY;
	BOOL fRet;
	INVENTORY *hInventory;
	UNIT *hNode;
	UNIT *hNext;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD dwLoc;
	INVENTORY *hPlayerInv;
	UNIT *hRight;
	UNIT *hLeft;
	BYTE bComp;

	if (ptCmd->bGate == 0)
		return;
	hUnit = UnitGetFromId(ptCmd->dwId, UNIT_PLAYER);
	if (hUnit == NULL)
		return;
	if (UnitIsDead(hUnit) == FALSE)
		UnitModeChange(hUnit, 0);
	if (hUnit == UnitGetPlayer())
	{
		hDeadBody = UnitGetFromId(ptCmd->dwDeadBodyId, UNIT_PLAYER);
		if (hDeadBody == NULL)
			return;
		hPath = hDeadBody->ptPath;
		PathSetCollisionTestMask(hPath, 0);
		PathSetCollisionPatternByUnit(hDeadBody, 5);
		dwY = ClientUnitGetY(hUnit);

		fRet = StepTeleportUnit(hPath, hDeadBody, UnitGetPathRoom(hUnit), ClientUnitGetX(hUnit), dwY);
#line 2746
		D2ASSERT(fRet);
		PathSetFacingImmediate(hDeadBody->ptPath, PathGetFacing(hUnit->ptPath));
	}
	hInventory = hUnit->ptInventory;
	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode != NULL; hNode = hNext)
	{
		hNext = INVENTORYNodeGetNext(hNode);
		if (INVENTORYNodeGetCategory(hNode) != 3)
			continue;
		hItem = INVENTORYNodeGetKeyA(hNode);
		INVENTORYOfferRemoveDelta(hInventory, hItem);
		dwLoc = ITEMSGetCategory(hItem) & 255;
		bComp = 0;
		if (dwLoc == 5 || dwLoc == 4)
		{
			hPlayerInv = hUnit->ptInventory;
			hRight = INVENTORYGetLocSlot(hPlayerInv, 4);
			hLeft = INVENTORYGetLocSlot(hPlayerInv, 5);
			if (hRight != NULL && hLeft != NULL && ITEMSGetTypeTwoHanded(hRight) == 0 && ITEMSGetTypeTwoHanded(hLeft) == 0 && hItem != INVENTORYFindEquippedMatch(hPlayerInv))
				bComp = 6;
		}
		if (bComp != 6)
			bComp = ITEMSGetTypeComponent(hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, bComp);
		hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 2760
		D2ASSERT(hRemove);
		D2ASSERT(hRemove == hItem);
		ItemRemoveStatsFromUnit(hItem, hUnit, 0, 0);
		INVENTORYClearLocSlot(hInventory, ITEMSGetCategory(hItem) & 255);
		GfxUnitLoadSet(hUnit, 0);
		UnitDestroyById(UnitGetId(hItem), UnitGetType(hItem));
	}
}

BOOL __fastcall PlayerGetComponentGfx(DWORD *pdwComponents, DWORD nSize)	/* FIT: existence: only 1.14d has it, no assert line behind it */
{
	UNIT *ptPlayer;
	BYTE abUnused[16];

	ptPlayer = UnitGetPlayer();
	if (nSize < sizeof(abUnused) || ptPlayer == NULL)
		return FALSE;
	pdwComponents[0] = 0xFFFFFFFF;
	pdwComponents[1] = 0xFFFFFFFF;
	pdwComponents[2] = 0xFFFFFFFF;
	pdwComponents[3] = 0xFFFFFFFF;
	INVENTORYWriteSaveHeaderItems(ptPlayer, (BYTE *)pdwComponents, abUnused);
	return TRUE;
}

BOOL __fastcall PlayerGetComponentColors(DWORD *pdwComponents, DWORD nSize)	/* FIT: existence: only 1.14d has it, no assert line behind it */
{
	UNIT *ptPlayer;
	BYTE abUnused[16];

	ptPlayer = UnitGetPlayer();
	if (nSize < sizeof(abUnused) || ptPlayer == NULL)
		return FALSE;
	pdwComponents[0] = 0xFFFFFFFF;
	pdwComponents[1] = 0xFFFFFFFF;
	pdwComponents[2] = 0xFFFFFFFF;
	pdwComponents[3] = 0xFFFFFFFF;
	INVENTORYWriteSaveHeaderItems(ptPlayer, abUnused, (BYTE *)pdwComponents);
	return TRUE;
}

void __fastcall PlayerTeleportToPoint(UNIT *ptUnit, GAMEROOM *hRoom, int nX, int nY)
{
	DWORD dwUnitMode = ptUnit->dwMode;
	PATH *hPath = ptUnit->ptPath;
	UNIT *ptTarget = NULL;
	BOOL fGoOn = FALSE;
	DWORD dwArgA = 0;
	DWORD dwArgB = 0;

	if ((int)dwUnitMode >= 2 && ((int)dwUnitMode <= 3 || dwUnitMode == 6))
	{
		fGoOn = TRUE;
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget == NULL)
			SkillsGetAimPosition(ptUnit, &dwArgA, &dwArgB);
	}
	StepTeleportUnitForceRecalc(hPath, (DWORD)ptUnit, hRoom, nX, nY);
	if (fGoOn != FALSE)
	{
		UNITMODEARGS tArgs;

		memset(&tArgs, 0, sizeof(tArgs));
		if (ptTarget != NULL)
		{
			tArgs.field_00 = UnitGetType(ptTarget);
			tArgs.field_04 = UnitGetId(ptTarget);
			PlayerOnMode(dwUnitMode == 3 ? 24 : 0, ptUnit, &tArgs, 0);
		}
		else
		{
			tArgs.field_00 = dwArgA;
			tArgs.field_04 = dwArgB;
			PlayerOnMode(dwUnitMode == 3 ? 23 : 1, ptUnit, &tArgs, 0);
		}
	}
}

void __fastcall PlayerSetKept(int nCmd, UNIT *ptUnit, DWORD eType, DWORD dwId)
{
	if (ptUnit == NULL)
		return;
	if (UnitGetType(ptUnit) != UNIT_PLAYER)
		return;
	if (ptUnit->pTypeData == NULL)
		return;
	((PLRINFO *)ptUnit->pTypeData)->dwKeptCmdPending = 1;
	((PLRINFO *)ptUnit->pTypeData)->nKeptCmd = nCmd;
	((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetType = eType;
	((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetId = dwId;
}

int __fastcall PlayerGetKept(UNIT *ptUnit)
{
	if (ptUnit != NULL)
	{
		if (UnitGetType(ptUnit) == UNIT_PLAYER)
		{
			if (ptUnit->pTypeData != NULL)
				return ((PLRINFO *)ptUnit->pTypeData)->nKeptCmd;
			else
				return 0;
		}
		else
			return 0;
	}
	else
		return 0;
}

DWORD __fastcall PlayerGetKeptType(UNIT *ptUnit)
{
	if (ptUnit != NULL)
	{
		if (UnitGetType(ptUnit) == UNIT_PLAYER)
		{
			if (ptUnit->pTypeData != NULL)
				return ((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetType;
			else
				return 0;
		}
		else
			return 0;
	}
	else
		return 0;
}

DWORD __fastcall PlayerGetKeptId(UNIT *ptUnit)
{
	if (ptUnit != NULL)
	{
		if (UnitGetType(ptUnit) == UNIT_PLAYER)
		{
			if (ptUnit->pTypeData != NULL)
				return ((PLRINFO *)ptUnit->pTypeData)->dwKeptTargetId;
			else
				return 0;
		}
		else
			return 0;
	}
	else
		return 0;
}
