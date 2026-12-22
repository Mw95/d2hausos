#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\CUnit.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"

DWORD sgdwLastClientId = 1;
UNIT *sgaptUnit[768] = {0};
UNIT *sgaptClientUnit[768] = {0};
UNIT *sgptControlUnit = 0;
DWORD sgdwEnvCycleValue = 0;

void __fastcall UnitUpdatePathFromServer(UNIT *ptUnit);

UNIT * __fastcall UnitFindReferenced(UNIT *ptUnit);
void __fastcall UnitDestroyClientById(DWORD dwId, DWORD eTOU);
static UNIT * __fastcall UnitInit(UNIT *ptUnit, DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bObjectMode);
static UNIT * __fastcall UnitLink(UNIT *ptUnit);
static BOOL __fastcall UnitInsert(UNIT *ptUnit);
static UNIT * __fastcall UnitListFind(UNIT **pptRow, DWORD dwList, DWORD dwId, DWORD eTOU);
UNIT * __fastcall UnitCreateWithClientId(DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode);
void __fastcall UnitAdjustRoomPlayerUnits(UNIT *ptUnit, BYTE bOld, BYTE bNew);
static void __fastcall UnitFree(UNIT *ptUnit);
static void __fastcall UnitWalk(UNIT **pptRow, PFNCUNIT pfnUnitFunction);
static void __fastcall UnitNothing(UNIT *ptUnit);
static void __fastcall UnitClearStatsBitmap(UNIT *ptUnit);
BOOL __fastcall UnitTestNoControlUnitOrDead(void);
DWORD __fastcall UnitGetGfx(UNIT *ptUnit);
void __fastcall UnitSetFirstShift(UNIT *ptUnit, DWORD dwFirstShift);
DWORD __fastcall UnitGetFirstShift(UNIT *ptUnit);
void __fastcall UnitSetShift(UNIT *ptUnit, DWORD dwShift);
DWORD __fastcall UnitGetShift(UNIT *ptUnit);
BOOL __fastcall UnitTestPointOnWarpTile(UNIT *ptUnit, int nX, int nY);
static BOOL __fastcall UnitTestSelectCorpseExplosion(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseRaise(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseRevive(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpsePotion(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseGrimWard(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseItem(UNIT *hControlUnit, UNIT *ptUnit);
BOOL __fastcall UnitTestSelectedUnit(UNIT *ptUnit);
BOOL __fastcall UnitTestSelect(UNIT *ptUnit, int nX, int nY, BOOL fExact);
static BOOL __fastcall UnitFindComponentBox(UNIT *ptUnit, DWORD dwMode, DWORD dwComponent, DWORD nAnimFrame, CUNITBOX *ptBox, DWORD dwUnused6);
BOOL __fastcall UnitIsPlayerOrMonster(UNIT *ptUnit);
void __fastcall UnitSetTargetFromId(UNIT *ptUnit, DWORD eTOU, DWORD dwId);
void __fastcall UnitTurnToFollowed(UNIT *ptUnit, DWORD dwImmediate);
void __fastcall UnitSetModeFacingControlUnit(UNIT *ptUnit);
void __fastcall UnitTurnControlUnitToUnit(UNIT *ptUnit);
BOOL __fastcall UnitTestPlayerModeForClick(UNIT *ptUnit, DWORD hSkill);
void __fastcall UnitSetDead(UNIT *ptUnit);
BOOL __fastcall UnitIsDead(UNIT *ptUnit);
BOOL __fastcall UnitTestDrawnUnder(UNIT *ptUnit);
UNIT * __fastcall UnitFindPathTarget(UNIT *ptUnit);
void __fastcall UnitDestroyLight(UNIT *ptUnit);
void __fastcall UnitWalkPlayers(PFNCUNIT pfnUnitFunction);
void __fastcall UnitWalkMonsters(PFNCUNIT pfnUnitFunction);
void __fastcall UnitWalkObjects(PFNCUNIT pfnUnitFunction);
const WORD * __fastcall UnitGetWarpLevelName(GAMEROOM *ptRoom, UNIT *ptUnit);
const WORD * __fastcall UnitGetName(UNIT *ptUnit);
BOOL __fastcall UnitUpdateDrawColorCount(UNIT *ptUnit);
void __fastcall UnitSetDrawColorCount(UNIT *ptUnit);
void __fastcall UnitSetLightRadius(UNIT *ptUnit, DWORD dwValue);
void __fastcall UnitDestroyInventoryItems(UNIT *hUnit, BOOL fKeepHeld);
CUNITSELECT sgatSelect[8] =
{
	{ 2, 74, UnitTestSelectCorpseExplosion },
	{ 2, 83, UnitTestSelectCorpseExplosion },
	{ 2, 70, UnitTestSelectCorpseRaise },
	{ 2, 80, UnitTestSelectCorpseRaise },
	{ 2, 95, UnitTestSelectCorpseRevive },
	{ 4, 131, UnitTestSelectCorpsePotion },
	{ 4, 142, UnitTestSelectCorpseItem },
	{ 4, 150, UnitTestSelectCorpseGrimWard },
};
int sgnSelect = 8;

static const DWORD sgaeFreeOrder[6] =
{
	1,
	0,
	2,
	3,
	4,
	5,
};

#line 87
UNIT * __fastcall UnitGetFromId(DWORD dwId, DWORD eTOU)
{
	return UnitListFind(CUnitRow(sgaptUnit, eTOU), dwId & 127, dwId, eTOU);
}

UNIT * __fastcall UnitGetFromClientId(DWORD dwId, DWORD eTOU)
{
	UNIT **pptRow = CUnitRow(sgaptClientUnit, eTOU);
	DWORD dwList = dwId & 127;

	return UnitListFind(pptRow, dwList, dwId, eTOU);
}

UNIT * __fastcall UnitFindReferenced(UNIT *ptUnit)
{
#line 128
	D2ASSERT(ptUnit);
	if (ptUnit->dwFlags & 1024)
	{
		if (ptUnit->dwLinkedUnitType == UNIT_MISSILE)
			return UnitGetFromClientId(ptUnit->dwLinkedUnitId, UNIT_MISSILE);
		return UnitGetFromId(ptUnit->dwLinkedUnitId, ptUnit->dwLinkedUnitType);
	}
	return NULL;
}

#line 138
static __inline UNIT *UnitListUnlink(UNIT **aptTable, DWORD dwId, DWORD eTOU)
{
	DWORD dwList = dwId & 127;
	UNIT **pptRow = CUnitRow(aptTable, eTOU);
	UNIT *ptPrev = NULL;
	UNIT *ptUnit;

	for (ptUnit = pptRow[dwList]; ptUnit; ptUnit = CUnitNext(ptUnit))
	{
		if (ptUnit->dwId == dwId && ptUnit->eType == eTOU)
			break;
		ptPrev = ptUnit;
	}
	if (!ptUnit)
		return NULL;
	if (!ptPrev)
		pptRow[dwList] = CUnitNext(ptUnit);
	else
		ptPrev->ptListNext = ptUnit->ptListNext;
	return ptUnit;
}

void __fastcall UnitDestroyById(DWORD dwId, DWORD eType)
{
	UNIT *ptUnit = UnitListUnlink(sgaptUnit, dwId, eType);

	if (ptUnit)
		UnitFree(ptUnit);
}

void __fastcall UnitDestroyClientById(DWORD dwId, DWORD eTOU)
{
	UNIT *ptUnit = UnitListUnlink(sgaptClientUnit, dwId, eTOU);

	if (ptUnit)
		UnitFree(ptUnit);
}

DWORD __fastcall UnitFindRoom(int nX, int nY)
{
	char szMessage[512];
	UNIT *hControlUnit = sgptControlUnit;
	DWORD hFindRoom;
	DWORD hUnitRoom = 0;

	if (nX == 0 && nY == 0)
		return 0;
	if (hControlUnit)
	{
		hUnitRoom = D2CommonUnitGetPathRoom(hControlUnit);
		hFindRoom = (DWORD)D2CommonDungeonFindRoomGame(hUnitRoom, nX, nY);
		if (hFindRoom)
			return hFindRoom;
	}
	hFindRoom = (DWORD)D2CommonDungeonActFindRoomByPoint(ghAct, nX, nY);
	if (hFindRoom)
		return hFindRoom;
	StormSStrPrintf(szMessage, sizeof(szMessage), "Unable to find room for unit...  hControlUnit:%8x  hUnitRoom:%8x  ghAct:%8x  nX:%d  nY:%d", hControlUnit, hUnitRoom, ghAct, nX, nY);
#line 306
	D2WARNMSG(szMessage);
#line 307
	D2ASSERT(hFindRoom);
	return hFindRoom;
}

#line 1156
UNIT * __fastcall UnitGetControlUnit(void)
{
	return sgptControlUnit;
}

#line 311
void __fastcall UnitWarpToPoint(UNIT *hUnit, int nX, int nY, DWORD dwArg4)
{

	UNIT *hControlUnit = sgptControlUnit;
	DWORD hRoom;
	PATH *hPath;
	DWORD hSkill;
	DWORD dwSkill;
	DWORD dwMode;
	BOOL fRet;
	DWORD hOldRoom;

	if (hUnit == hControlUnit)
		SelectClear();
	hRoom = UnitFindRoom(nX, nY);
	hPath = hUnit->ptPath;
#line 348
	D2ASSERT(hPath);
#line 350
	D2ASSERTMSG(!nX || !nY || hRoom, "Tried to warp to a room we didn't know about");
	if (UnitIsDead(hUnit))
		return;
	if (hUnit == hControlUnit)
	{
		hOldRoom = D2CommonUnitGetPathRoom(hUnit);
		if (hOldRoom)
		{
			hSkill = D2CommonUnitGetSkillThirdCached(hUnit);
			if (hSkill && ((dwSkill = D2CommonSkillsGetNodeType(hSkill)) == 54 || dwSkill == 275))
				dwArg4 = FALSE;
			else if (dwArg4)
			{
#line 371
				D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
				DWallStartCover();
			}
		}
		if (hRoom)
		{
			D2CommonDungeonRoomUpdateDoors(hRoom, nX, nY, hOldRoom != hRoom);
			D2GfxSetPerspectiveAllowed(!D2CommonLvlTblsGetNoPer(D2CommonDungeonRoomGetLevelId(hRoom)));
			if (hOldRoom)
			{
				LEVELDATAREC *ptOldLevel = (LEVELDATAREC *)D2CommonLvlTblsGetLevelData(D2CommonDungeonRoomGetLevelId(hOldRoom));
				LEVELDATAREC *ptLevel = (LEVELDATAREC *)D2CommonLvlTblsGetLevelData(D2CommonDungeonRoomGetLevelId(hRoom));
				if (ptOldLevel->Pal != ptLevel->Pal)
				{
					D2WinPaletteSetAct(ptLevel->Pal);
					D2CMPPalShiftSetLevel(ptLevel->Pal);
				}
			}
		}
	}
	fRet = D2CommonStepTeleportUnit(hPath, hUnit, hRoom, nX, nY);
	if (!fRet)
	{ GAMECOORD tCoord;
		tCoord.dwX = nX;
		tCoord.dwY = nY;
		int nSize = D2CommonUnitGetSizeX(hUnit);
		(void)D2CommonCollisnFindSpawnPointNear(hRoom, &tCoord, nSize, 7177, 1);
		fRet = D2CommonStepPlaceUnit(hPath, hUnit, hRoom, tCoord.dwX, tCoord.dwY);
	}
#line 415
	D2ASSERT(fRet);
	UIAutomapSetSkipFrames();
	if (hUnit == hControlUnit)
		EnvResetSplashesAndBubbles(dwArg4);
	if (hUnit->eType == UNIT_PLAYER)
	{
		dwMode = hUnit->dwMode;
		if (D2CommonUnitGetPathRoom(hUnit))
		{
			switch (dwMode)
			{
			case 1:
			case 5:
				PlayerOnMode(7, hUnit, NULL, 1);
				break;
			}
		}
	}
}

UNIT * __fastcall UnitCreateById(DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode)
{
	UNIT *ptUnit;
	int i;

#line 548
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	return UnitInit(ptUnit, dwId, dwClass, nX, nY, eTOU, dwItemMode, 0);
}

static UNIT * __fastcall UnitInit(UNIT *ptUnit, DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bObjectMode)
{
	DWORD hRoom;
	DWORD dwSeed;

	if (GameIsExpansion())
		ptUnit->dwFlags |= 33554432;
	else
		ptUnit->dwFlags &= ~33554432;
	ptUnit->eType = eTOU;
	ptUnit->dwClassId = dwClass;
	ptUnit->dwId = dwId;
	ptUnit->field_f4 = 0;
	ptUnit->dwMemPool = 0;
	hRoom = 0;
	if (nX || nY)
	{
		hRoom = UnitFindRoom(nX, nY);
		ptUnit->bAct = D2CommonDrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(hRoom));
		ptUnit->ptAct = (struct ACT *)ghAct;
	}
	D2CommonSeedInit(&ptUnit->tSeed);
	if (eTOU == UNIT_ITEM)
	{
		D2CommonITEMSCreateItemData(0, ptUnit);
		D2CommonITEMSAdvanceItemSeed(ptUnit);
	}
	if (hRoom)
	{
		dwSeed = D2CommonSeedNext(&((GAMEROOM *)hRoom)->tSeed);
		ptUnit->dwInitSeed = dwSeed;
		D2CommonSeedSet(&ptUnit->tSeed, dwSeed);
	}
	switch (eTOU)
	{
	case UNIT_PLAYER:
		PlayerCreate(ptUnit, hRoom, nX, nY);
		break;
	case UNIT_MONSTER:
#line 504
		D2ASSERT(eTOU != UNIT_MONSTER);
		break;
	case UNIT_OBJECT:
		D2CommonUnitAllocAuxBlock(ptUnit);
		ObjectCreate(ptUnit, hRoom, nX, nY, dwClass, bObjectMode);
		break;
	case UNIT_ITEM:
		D2CommonUnitAllocAuxBlock(ptUnit);
		ItemChangeMode(ptUnit, hRoom, nX, nY, dwItemMode, 1);
		break;
	case UNIT_MISSILE:
		MissileCreateUnitData(ptUnit, hRoom, nX, nY, dwClass);
		break;
	case UNIT_ROOMTILE:
		D2CommonUnitAllocAuxBlock(ptUnit);
		ptUnit->dwFlags0 |= CUNITFLAG_20 | CUNITFLAG_02;
		D2CommonUnitInitPosition(0, ptUnit, hRoom, nX, nY);
		D2CommonUnitSetCollision(ptUnit, hRoom, nX, nY);
		D2CommonAddUnitToRoom(ptUnit, hRoom);
		break;
	}
	if (eTOU != UNIT_ROOMTILE)
		UnitInitGFX(ptUnit);
	if (eTOU == UNIT_PLAYER || eTOU == UNIT_MONSTER)
		D2CommonUnitUpdateAnimRate(ptUnit);
	ptUnit = UnitLink(ptUnit);
	if (ptUnit && eTOU == UNIT_OBJECT)
		ObjectAddClassOverlay(ptUnit);
	return ptUnit;
}

static UNIT * __fastcall UnitLink(UNIT *ptUnit)
{
	UNIT *hToRemove = NULL;
	BOOL fInserted;

	fInserted = UnitInsert(ptUnit);
	if (!fInserted)
	{
		hToRemove = UnitGetFromId(ptUnit->dwId, ptUnit->eType);
#line 444
		D2ASSERT(hToRemove != (HUNIT) ptUnit);
		if (hToRemove)
		{
			if (hToRemove->dwFlags0 & CUNITFLAG_CLIENTID)
				UnitDestroyClientById(hToRemove->dwId, hToRemove->eType);
			else
				UnitDestroyById(hToRemove->dwId, hToRemove->eType);
		}
		if (!hToRemove || !UnitInsert(ptUnit))
		{
			UnitFree(ptUnit);
			ptUnit = NULL;
		}
	}
	return ptUnit;
}

static __inline BOOL UnitIsClientMade(UNIT *ptUnit)
{
	return (ptUnit->dwFlags0 & CUNITFLAG_CLIENTID) == CUNITFLAG_CLIENTID;
}

static __inline void UnitListInsert(UNIT **pptRow, DWORD dwList, UNIT *ptUnit)
{
	UNIT *ptNext = pptRow[dwList];
	UNIT *ptPrev = NULL;

	for (;;)
	{
		if (!ptNext)
		{
			ptUnit->ptListNext = (DWORD)ptNext;
			break;
		}
		if (ptNext->dwId <= ptUnit->dwId)
		{
			ptUnit->ptListNext = (DWORD)ptNext;
			break;
		}
		ptPrev = ptNext;
		ptNext = CUnitNext(ptNext);
	}
	if (ptPrev)
		ptPrev->ptListNext = (DWORD)ptUnit;
	else
		pptRow[dwList] = ptUnit;
}

static BOOL __fastcall UnitInsert(UNIT *ptUnit)
{
	UNIT **pptRow;
	DWORD dwList;
	DWORD dwId;

	if (UnitIsClientMade(ptUnit))
	{
		if (UnitGetFromClientId(ptUnit->dwId, ptUnit->eType))
			return FALSE;
#line 153
		D2ASSERT(!UnitGetFromClientId(ptUnit->dwId, ptUnit->eType));
	}
	else
	{
		if (UnitGetFromId(ptUnit->dwId, ptUnit->eType))
			return FALSE;
#line 162
		D2ASSERT(!UnitGetFromId(ptUnit->dwId, ptUnit->eType));
	}
	UnitSndPause(ptUnit, 1);
	dwId = ptUnit->dwId;
	if (UnitIsClientMade(ptUnit))
	{
		dwList = dwId & 127;
		pptRow = CUnitRow(sgaptClientUnit, ptUnit->eType);
	}
	else
	{
		dwList = dwId & 127;
		pptRow = CUnitRow(sgaptUnit, ptUnit->eType);
	}
	UnitListInsert(pptRow, dwList, ptUnit);
	return TRUE;
}

static UNIT * __fastcall UnitListFind(UNIT **pptRow, DWORD dwList, DWORD dwId, DWORD eTOU)
{
	UNIT *ptUnit = NULL;

	for (ptUnit = pptRow[dwList]; ptUnit != NULL; ptUnit = CUnitNext(ptUnit))
	{
		if (ptUnit->dwId == dwId)
		{
			if (ptUnit->eType != eTOU)
			{
				FogErrorManagerLog("current unit is %d, table is supposed to be %d\n", ptUnit->eType, eTOU);
#line 87
				D2ASSERT(ptUnit->eType == eTOU);
			}
			else
			{
				return ptUnit;
			}
		}
	}
	ptUnit = NULL;
	return ptUnit;
}

UNIT * __fastcall UnitCreatePlayer(DWORD dwId, DWORD dwClass, int nX, int nY, BYTE *pbArg5)
{
	UNIT *ptUnit;
	int i;

#line 559
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit = UnitInit(ptUnit, dwId, dwClass, nX, nY, UNIT_PLAYER, 0, 0);
	if (ptUnit)
		D2CommonUnitSetPlayerName(ptUnit, pbArg5);
	return ptUnit;
}

UNIT * __fastcall UnitCreateObject(DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bMode, BYTE bArg8)
{
	UNIT *ptUnit;
	int i;

#line 573
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit = UnitInit(ptUnit, dwId, dwClass, nX, nY, eTOU, dwItemMode, bMode);
	if (ptUnit)
	{
		((OBJECTUNITDATA *)ptUnit->uTypeData)->field_04 = bArg8;
		if (D2CommonUnitTestObjectSubclassBitZero(ptUnit))
			ObjectCreateShrine(ptUnit);
	}
	return ptUnit;
}

void __fastcall QuestsFXOnMonster521Create(UNIT *ptUnit);

UNIT * __fastcall UnitCreateMonster(CUNITNEWARGS *ptArgs, BYTE *pbArg2, BYTE *pbArg3, WORD bWNameNumber, DWORD dwClientMade)
{
	int nRunIndex;
	int nRunCount;
	UNIT *ptUnit;
	UNIT *ptCreated;
	DWORD hRoom;
	DWORD dwSeed;
	CMONSTERDATA *ptMonData;
	CMONUNIQUE *ptUnique;
	DWORD *pdwValue;
	DWORD *pdwAiId;
	MONSTATS *ptMonStats;
	ROSTERPETARGS *ptPet;
	int nX;
	int nY;
	int nShift;
	int i;
	int nRun;
	int nOverlay;
	int nClass;

	if (ptArgs->dwId == RosterPetsFindFirstOfKind(sgptControlUnit, 7, TRUE))
	{
		ptUnit = UnitListFind(&sgaptUnit[UNIT_MONSTER << 7], ptArgs->dwId & 127, ptArgs->dwId, UNIT_MONSTER);
		if (ptUnit)
		{
			GfxDestroyUnitInfo(ptUnit);
			UnitInitGFX(ptUnit);
			D2CommonUnitSetMode(ptUnit, ptArgs->dwMode);
			return ptUnit;
		}
	}
#line 684
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptCreated = ptUnit;
	if (dwClientMade)
		ptUnit->dwFlags0 |= CUNITFLAG_400000 | CUNITFLAG_CLIENTID;
	nX = ptArgs->dwX;
	nY = ptArgs->dwY;
	ptUnit->eType = UNIT_MONSTER;
	ptUnit->dwClassId = ptArgs->dwClassId;
	ptUnit->dwId = ptArgs->dwId;
	ptUnit->dwMemPool = 0;
	ptUnit->field_f4 = 0;
	hRoom = UnitFindRoom(nX, nY);
	D2CommonSeedInit(&ptUnit->tSeed);
	if (hRoom)
		ptUnit->dwInitSeed = D2CommonSeedNext(&((GAMEROOM *)hRoom)->tSeed);
	D2CommonSeedSet(&ptUnit->tSeed, ptUnit->dwInitSeed);
	ptMonData = MonsterCreateData((WORD)ptArgs->dwFlags);
	ptUnit->uTypeData = (DWORD)ptMonData;
	pdwAiId = MonsterGetAiIdSlot(MonsterGetAi(ptMonData));
	*pdwAiId = ptArgs->dwPlayerId;
	ptMonStats = (MONSTATS *)D2CommonMonsterTblsGetStats(ptUnit->dwClassId);
	MonsterSetName(ptMonData, ptMonStats->awName);
	if (pbArg3)
	{
		ptUnique = MonsterGetUnique(ptMonData);
		*MonUniqueGetNameNumber(ptUnique) = bWNameNumber;
		pdwValue = MonUniqueGetMods(ptUnique);
		for (i = 9; i; i--)
			*pdwValue++ = *pbArg3++;
	}
	if (pbArg2)
	{
		for (i = 0; i < 16; i++)
			ptUnit->abComponentVariations[(BYTE)i] = *pbArg2++;
	}
	MonsterCreate(ptUnit, hRoom, nX, nY, ptUnit->dwClassId, ptArgs->dwMode);
	D2CommonPathSetStopDistance(ptUnit->ptPath, ptMonStats->bMeleeRng);
	UnitInitGFX(ptUnit);
	nClass = ptUnit->dwClassId;
	switch (nClass)
	{
	case 242:
		GfxUnitAddOverlay(ptUnit, 122, 3, 0, 0, 0, 0, 0);
		break;
	case 333:
		GfxUnitAddOverlay(ptUnit, 186, 2, 0, 0, 0, 0, 0);
		break;
	case 340:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, -32, -32, 0);
		break;
	case 341:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, -32, 32, 0);
		break;
	case 342:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, 32, 32, 0);
		break;
	case 343:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, 32, -32, 0);
		break;
	case 351:
	case 352:
	case 353:
		nOverlay = nClass - 179;
		GfxUnitAddOverlay(ptUnit, nOverlay, 4, 0, nOverlay + 3, 0, 0, 0);
		break;
	case 406:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, 0, 0, -55);
		ParticleSetSpeed(ptUnit, 0, 0, 1, 1);
		ParticleSetEnd(ptUnit, 0, 0, 50, 0);
		ParticleSetEndFromBelow(ptUnit, 1);
		break;
	case 417:
	case 418:
		if (ptUnit)
			GfxUnitAddOverlay(ptUnit, 270, 2, 0, 0, 0, 0, 0);
		break;
	case 521:
		QuestsFXOnMonster521Create(ptUnit);
		break;
	case 543:
		GfxUnitAddOverlay(ptUnit, 275, 3, 0, 0, 0, 0, 0);
		break;
	}
	nRun = D2CommonMonsterTblsGetRun(ptUnit->dwClassId, &nRunCount, &nRunIndex);
	nShift = nRunIndex + nRun + 2;
	if (ptUnit->dwClassId == 363 || ptUnit->dwClassId == 364)
		nShift = !RosterPetsTestHostileToPlayer(ptUnit);
	if (MonsterIsUnique(ptUnit) && !ptMonStats->NoUniqueShift)
		nShift = PalShiftRollUnique(ptUnit, bWNameNumber);
	switch (ptUnit->dwClassId)
	{
	case 156:
	case 211:
	case 242:
	case 243:
	case 543:
	case 544:
	case 570:
		switch (GameGetDifficulty())
		{
		case 0:
			nShift = 2;
			break;
		case 1:
			nShift = 3;
			break;
		case 2:
			nShift = 4;
			break;
		}
		break;
	case 479:
		if (MonsterIsSuperUnique(ptUnit))
			nShift = 7;
		break;
	}
	UnitSetFirstShift(ptUnit, nShift);
	UnitSetShift(ptUnit, nShift);
	ptUnit = UnitLink(ptUnit);
	if (RosterPetsGetKind(ptUnit->dwId) == 7)
	{
		ptPet = RosterPetsFindInfo(ptUnit->dwId);
		if (ptPet)
		{
			MONUNIQUE100B4080 tUnique;

			tUnique.dwSeed = ptPet->field_00;
			tUnique.wNameString = (WORD)ptPet->field_04;
			MonsterApplyPetRecord(ptCreated, &tUnique);
		}
	}
	if (D2CommonMonsterGetDexDamageKind(ptCreated))
		ptCreated->ptInventory = (DWORD)D2CommonINVENTORYCreate(0, ptCreated->dwId, UNIT_MONSTER, ptCreated->dwClassId, 0);
	UnitSndPlayCreateSound(ptCreated);
	return ptCreated;
}

UNIT * __fastcall UnitCreateWithClientId(DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode)
{
	CUNITNEWARGS tArgs;
	UNIT *ptUnit;
	DWORD dwId;
	int i;

	sgdwLastClientId++;
	if (sgdwLastClientId == 0xFFFFFFFF)
		sgdwLastClientId = 0;
	dwId = sgdwLastClientId;
	if (eTOU == UNIT_MONSTER)
	{
		for (i = 0; i < (int)(sizeof(tArgs) / sizeof(DWORD)); i++)
			((DWORD *)&tArgs)[i] = 0;
		tArgs.dwId = dwId;
		tArgs.dwClassId = dwClass;
		tArgs.dwX = nX;
		tArgs.dwY = nY;
		tArgs.dwMode = 1;
		return UnitCreateMonster(&tArgs, NULL, NULL, 0, 1);
	}
#line 846
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit->dwMemPool = 0;
	ptUnit->dwFlags0 |= CUNITFLAG_400000 | CUNITFLAG_CLIENTID;
	return UnitInit(ptUnit, sgdwLastClientId, dwClass, nX, nY, eTOU, dwItemMode, 0);
}

void __fastcall UnitAdjustRoomPlayerUnits(UNIT *ptUnit, BYTE bOld, BYTE bBNew)
{
	int bOldI = bOld; int bNew = bBNew; DWORD hRoom;

	if (ptUnit->eType == UNIT_MONSTER && bOldI != bNew)
	{
		hRoom = D2CommonUnitGetPathRoom(ptUnit);
		if (hRoom)
		{
			if (!bNew)
				D2CommonDungeonRoomIncPlayerUnits(hRoom);
			else if (!bOldI)
				D2CommonDungeonRoomDecPlayerUnits(hRoom);
			D2CommonPathResetCollisionPattern(ptUnit);
		}
	}
}

void __fastcall UnitCreateRoomPresets(GAMEROOM *ptRoom)
{
	GAMERECT atRect[2];
	PRESETUNIT *ptPreset;

	for (ptPreset = (PRESETUNIT *)D2CommonDungeonRoomGetPresetUnits(ptRoom); ptPreset; ptPreset = ptPreset->ptNext)
	{
		if ((BYTE)ptPreset->dwFlags & 1)
		{
			D2CommonDungeonRoomCopyRects(ptRoom, atRect);
			UnitCreateWithClientId(ptPreset->nClassId, ptPreset->nX + atRect[0].nX, ptPreset->nY + atRect[0].nY, ptPreset->nUnitType, ptPreset->nMode);
		}
	}
}

static void __fastcall UnitFree(UNIT *ptUnit)
{
	DWORD dwLight;

	UnitDestroyLight(ptUnit);
	dwLight = D2CommonSkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
	ParticleDestroyOnUnit(ptUnit);
	UnitSndRemoveInstances(ptUnit, 0);
	UnitSndPause(ptUnit, -1);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		if (ptUnit->ptChatNode)
		{
			UITextFreeChatNode(ptUnit->ptChatNode);
			ptUnit->ptChatNode = 0;
		}
		PlayerDestroy(ptUnit);
		UnitSndRemoveInstances(ptUnit, 1);
		break;
	case UNIT_MONSTER:
		if (ptUnit->ptChatNode)
		{
			UITextFreeChatNode(ptUnit->ptChatNode);
			ptUnit->ptChatNode = 0;
		}
		MonsterDestroy(ptUnit);
		UnitSndRemoveInstances(ptUnit, 1);
		break;
	case UNIT_ITEM:
		ItemDestroy(ptUnit);
		D2CommonUnitFreeAuxBlock(ptUnit);
		break;
	case UNIT_OBJECT:
		if (ptUnit->ptChatNode)
		{
			UITextFreeChatNode(ptUnit->ptChatNode);
			ptUnit->ptChatNode = 0;
		}
		ObjectDestroy(ptUnit);
		D2CommonUnitFreeAuxBlock(ptUnit);
		UnitSndRemoveInstances(ptUnit, 1);
		break;
	case UNIT_MISSILE:
		MissileDestroyUnit(ptUnit);
		break;
	case UNIT_ROOMTILE:
		if (ghAct)
			D2CommonUnitRoomRemoveUnit(ptUnit);
		D2CommonUnitFreeAuxBlock(ptUnit);
		break;
	}
	if (ptUnit->eType == UNIT_ITEM)
		D2CommonITEMSFreeItemData(0, ptUnit);
	SCmdFreeUnitPackets(ptUnit);
	if (ptUnit == sgptControlUnit)
	{
		if (sgptControlUnit)
			UIShutdownPanelFiles();
		sgptControlUnit = NULL;
	}
	if (ptUnit)
	{
#line 995
		D2FREE2(ptUnit);
	}
}

DWORD __fastcall UnitInitTables(void)
{
	int i;

	for (i = 0; i < CUNIT_TYPES * CUNIT_LISTS; i++)
		sgaptUnit[i] = NULL;
	for (i = 0; i < CUNIT_TYPES * CUNIT_LISTS; i++)
		sgaptClientUnit[i] = NULL;
	return 0;
}

void __fastcall UnitFreeAll(void)
{
	UNIT *ptUnit;
	UNIT *ptNext;
	int nType;
	int i;

	for (nType = 0; nType < CUNIT_TYPES; nType++)
	{
		for (i = 0; i < CUNIT_LISTS; i++)
		{
			ptUnit = sgaptUnit[(sgaeFreeOrder[nType] << 7) + i];
			while (ptUnit)
			{
				ptNext = CUnitNext(ptUnit);
				UnitFree(ptUnit);
				ptUnit = ptNext;
				sgaptUnit[(sgaeFreeOrder[nType] << 7) + i] = ptUnit;
			}
		}
	}
	for (nType = 0; nType < CUNIT_TYPES; nType++)
	{
		for (i = 0; i < CUNIT_LISTS; i++)
		{
			ptUnit = sgaptClientUnit[(sgaeFreeOrder[nType] << 7) + i];
			while (ptUnit)
			{
				ptNext = CUnitNext(ptUnit);
				UnitFree(ptUnit);
				ptUnit = ptNext;
				sgaptClientUnit[(sgaeFreeOrder[nType] << 7) + i] = ptUnit;
			}
		}
	}
}

static __inline void UnitRowFrame(DWORD eTOU)
{
	UNIT *ptUnit;
	UNIT *ptNext;
	int i;

	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = CUnitRow(sgaptUnit, eTOU)[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
			UnitModeUpdate(ptUnit);
		}
	}
}

static __inline void UnitClientRowFrame(DWORD eRow)
{
	UNIT *ptUnit;
	UNIT *ptNext;
	DWORD dwId;
	DWORD eTOU;
	int i;

	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = CUnitRow(sgaptClientUnit, eRow)[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
			dwId = ptUnit->dwId;
			eTOU = ptUnit->eType;
			UnitModeUpdate(ptUnit);
			ptUnit = UnitGetFromClientId(dwId, eTOU);
			if (ptUnit)
			{
				if (ptUnit->eType == UNIT_MONSTER)
					CritterUpdate(ptUnit);
				else if (ptUnit->eType == UNIT_OBJECT)
					ObjectUpdateByClientFn(ptUnit);
			}
		}
	}
}

void __fastcall UnitUpdateAll(void)
{
	UnitRowFrame(UNIT_MISSILE);
	UnitClientRowFrame(UNIT_MISSILE);
	UnitClientRowFrame(UNIT_OBJECT);
	UnitRowFrame(UNIT_PLAYER);
	UnitRowFrame(UNIT_MONSTER);
	UnitRowFrame(UNIT_OBJECT);
	UnitRowFrame(UNIT_ITEM);
	UnitClientRowFrame(UNIT_MONSTER);
	UnitWalk(CUnitRow(sgaptClientUnit, UNIT_MONSTER), UnitNothing);
	UnitWalk(CUnitRow(sgaptUnit, UNIT_ITEM), UnitNothing);
	UnitWalk(CUnitRow(sgaptUnit, UNIT_PLAYER), UnitNothing);
	UnitWalk(CUnitRow(sgaptUnit, UNIT_MONSTER), UnitNothing);
	UnitWalk(CUnitRow(sgaptClientUnit, UNIT_MONSTER), UnitClearStatsBitmap);
	UnitWalk(CUnitRow(sgaptUnit, UNIT_ITEM), UnitClearStatsBitmap);
	UnitWalk(CUnitRow(sgaptUnit, UNIT_PLAYER), UnitClearStatsBitmap);
	if (gnGameType == GT_SINGLE_PLAYER)
	{
		UnitWalk(CUnitRow(sgaptUnit, UNIT_PLAYER), UnitUpdatePathFromServer);
		UnitWalk(CUnitRow(sgaptUnit, UNIT_MONSTER), UnitUpdatePathFromServer);
	}
}

static void __fastcall UnitWalk(UNIT **pptRow, PFNCUNIT pfnUnitFunction)
{
	UNIT *ptUnit;
	UNIT *ptNext;
	int i;

	for (i = CUNIT_LISTS; i; i--)
	{
		for (ptUnit = *pptRow; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
			pfnUnitFunction(ptUnit);
		}
		pptRow++;
	}
}

#line 2506

#line 1132
static void __fastcall UnitClearStatsBitmap(UNIT *ptUnit)
{
	D2CommonStatsUnitClearFieldEc(ptUnit);
}

void __fastcall UnitChangeControlUnit(UNIT *ptUnit)
{
	if (sgptControlUnit)
		UIShutdownPanelFiles();
	if (ptUnit)
	{
		D2CommonPathSetFacingImmediate(ptUnit->ptPath, 0);
		gbPlayerType = (BYTE)ptUnit->dwClassId;
		GameSetStandStillKeyHeld(FALSE);
		UIInitPanelFiles();
	}
	sgptControlUnit = ptUnit;
}

UNIT * __fastcall UnitGetPlayer(void)
{
	return sgptControlUnit;
}

#line 1161
BOOL __fastcall UnitTestNoControlUnitOrDead(void)
{
	if (!sgptControlUnit)
		return TRUE;
	return sgptControlUnit->dwMode == 17;
}

DWORD __fastcall UnitGetGfx(UNIT *ptUnit)
{
	if (!ptUnit)
		return 0;
	return ptUnit->uGfx.hGFX;
}

void __fastcall UnitSetFirstShift(UNIT *hUnit, DWORD dwFirstShift)
{
#line 1312
	D2ASSERT(hUnit);
	GfxInfoSetFirstShift(hUnit->uGfx.hGFX, dwFirstShift);
}

DWORD __fastcall UnitGetFirstShift(UNIT *hUnit)
{
#line 1321
	D2ASSERT(hUnit);
	return GfxInfoGetFirstShift(hUnit->uGfx.hGFX);
}

void __fastcall UnitSetShift(UNIT *hUnit, DWORD dwShift)
{
#line 1330
	D2ASSERT(hUnit);
	GfxInfoSetShift(hUnit->uGfx.hGFX, dwShift);
}

DWORD __fastcall UnitGetShift(UNIT *hUnit)
{
#line 1339
	D2ASSERT(hUnit);
	return GfxInfoGetShift(hUnit->uGfx.hGFX);
}

BOOL __fastcall UnitTestPointOnWarpTile(UNIT *ptUnit, int nX, int nY)
{
	LVLWARPTXT *ptWarp;
	int nUnitX;
	int nUnitY;
	int nLeft;
	int nTop;
	DWORD hRoom;

#line 1352
	D2ASSERT(ptUnit->eType == UNIT_ROOMTILE);
	hRoom = D2CommonUnitGetPathRoom(ptUnit);
	ptWarp = (LVLWARPTXT *)D2CommonDungeonRoomGetUnitWarpDef(hRoom, ptUnit);
	if (!ptWarp)
		return FALSE;
	nUnitX = D2CommonUnitGetX(ptUnit);
	nUnitY = D2CommonUnitGetY(ptUnit);
	D2CommonDungeonCalcSubtileToScreen(&nUnitX, &nUnitY);
	nLeft = ptWarp->SelectX + nUnitX;
	nTop = ptWarp->SelectY + nUnitY;
	if (nX < nLeft || nY < nTop || nX > ptWarp->SelectDX + nLeft || nY > ptWarp->SelectDY + nTop)
		return FALSE;
	return TRUE;
}

static BOOL __fastcall UnitTestSelectCorpseExplosion(UNIT *hControlUnit, UNIT *ptUnit)
{
	return D2CommonSkillsUnitTestGuardB(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseRaise(UNIT *hControlUnit, UNIT *ptUnit)
{
	return D2CommonSkillsUnitTestGuardF(ptUnit, 0);
}

static BOOL __fastcall UnitTestSelectCorpseRevive(UNIT *hControlUnit, UNIT *ptUnit)
{
	if (!ptUnit)
		return FALSE;
	if (!D2CommonSkillsUnitTestGuardF(ptUnit, 0))
		return FALSE;
	if (!MonsterTestNotUniqueNorSuper(ptUnit))
		return FALSE;
	if (ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	return D2CommonMonsterUnitGetTypeLocalIndex(ptUnit) != 78;
}

static BOOL __fastcall UnitTestSelectCorpsePotion(UNIT *hControlUnit, UNIT *ptUnit)
{
	return D2CommonSkillsUnitTestGuardD(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseGrimWard(UNIT *hControlUnit, UNIT *ptUnit)
{
	return D2CommonSkillsUnitTestGuardE(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseItem(UNIT *hControlUnit, UNIT *ptUnit)
{
	return D2CommonSkillsUnitTestGuardA(ptUnit);
}

BOOL __fastcall UnitTestSelectedUnit(UNIT *ptUnit)
{
	UNIT *ptSelected = SelectFindSelectedUnit();

	if (ptSelected && ptSelected->eType == UNIT_OBJECT && (((OBJECTSTXT *)D2CommonObjTblsGetObject(ptSelected->dwClassId))->SubClass & 128))
		return FALSE;
	return SelectFindSelectedUnit() == ptUnit;
}

static __inline BOOL UnitTestPointOnHitBox(MONSTATS *ptMonStats, int nUnitX, int nUnitY, int nX, int nY)
{
	RECT tRect;
	POINT tPoint;

	tRect.top = ptMonStats->HitTestTop + nUnitY;
	tRect.left = ptMonStats->HitTestLeft + nUnitX;
	tRect.right = tRect.left + ptMonStats->HitTestWidth;
	tRect.bottom = tRect.top + ptMonStats->HitTestHeight;
	tPoint.x = nX;
	tPoint.y = nY;
	return PtInRect(&tRect, tPoint) != 0;
}

static __inline BOOL UnitTestPointOnObjectBox(UNIT *ptUnit, OBJECTSTXT *ptObjectData, int nX, int nY)
{
	int nUnitX;
	int nUnitY;
	int nLeft;
	int nTop;

	nUnitX = D2CommonUnitGetX(ptUnit);
	nUnitY = D2CommonUnitGetY(ptUnit);
	D2CommonDungeonCalcSubtileToScreen(&nUnitX, &nUnitY);
	nLeft = ptObjectData->Left + nUnitX;
	nTop = ptObjectData->Top + nUnitY;
	if (nX < nLeft || nY < nTop || nX > ptObjectData->Width + nLeft || nY > ptObjectData->Height + nTop)
		return FALSE;
	return TRUE;
}

BOOL __fastcall UnitTestSelect(UNIT *ptUnit, int nX, int nY, BOOL fExact)
{
	CUNITBOX tBox;
	UNIT *hControlUnit;
	MONSTATS *ptMonStats;
	OBJECTSTXT *ptObjectData;
	DWORD eType;
	DWORD dwClass;
	DWORD dwMode;
	DWORD nAnimFrame;
	DWORD dwCount;
	DWORD dwLeftSkill;
	DWORD dwRightSkill;
	BOOL fSelect;
	BOOL fFound;
	BOOL fPieces;
	int nCursorX;
	int nUnitX;
	int nUnitY;
	int i;
	DWORD dwPiece;

	nCursorX = CursorGetX();
	switch (ScrollGetSplit())
	{
	case 1:
		if (nCursorX >= gnScreenWidth / 2)
			return FALSE;
		break;
	case 2:
		if (nCursorX < gnScreenWidth / 2)
			return FALSE;
		break;
	case 3:
		return FALSE;
	}
	hControlUnit = sgptControlUnit;
	if (ptUnit->dwFlags0 & CUNITFLAG_CLIENTID)
		return FALSE;
	if (!UnitTestSelectEnemy(hControlUnit, ptUnit) && !UnitTestSelectPet(hControlUnit, ptUnit) && !UnitTestSelectAlly(hControlUnit, ptUnit))
		return FALSE;
	fSelect = FALSE;
	fFound = FALSE;
	if (ptUnit->eType == UNIT_MONSTER)
	{
		dwLeftSkill = D2CommonSkillsGetNodeType(D2CommonUnitGetLeftSkill(hControlUnit));
		dwRightSkill = D2CommonSkillsGetNodeType(D2CommonUnitGetRightSkill(hControlUnit));
		for (i = 0; i < sgnSelect; i++)
		{
			if (dwLeftSkill == sgatSelect[i].dwSkill || dwRightSkill == sgatSelect[i].dwSkill)
			{
				fFound = TRUE;
				break;
			}
		}
	}
	if (fFound && (!sgatSelect[i].pfnTest || sgatSelect[i].pfnTest(hControlUnit, ptUnit)))
	{
		if ((ptUnit->dwFlags0 & CUNITFLAG_02) || (ptUnit->eType == UNIT_MONSTER && UnitIsDead(ptUnit) && (ptUnit->dwFlags0 & CUNITFLAG_04)))
			fSelect = TRUE;
	}
	else if (ptUnit->dwFlags0 & CUNITFLAG_02)
		fSelect = TRUE;
	if (!(ptUnit->dwFlags & 128))
		return FALSE;
	if (!fSelect)
		return FALSE;
	if (!fExact)
		return TRUE;
#line 1694
	D2ASSERT(ptUnit);
	dwMode = D2CommonUnitGetAnimMode(ptUnit);
	dwClass = ptUnit->dwClassId;
	eType = ptUnit->eType;
	D2CommonSkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	ptObjectData = NULL;
	nUnitX = D2CommonUnitGetScreenX(ptUnit);
	nUnitY = D2CommonUnitGetScreenY(ptUnit);
	switch (eType)
	{
	case UNIT_MONSTER:
		ptMonStats = (MONSTATS *)D2CommonMonsterTblsGetStats(GFXUTILUnitGetClass(ptUnit));
		if (ptMonStats->NoGfxHitTest)
			return UnitTestPointOnHitBox(ptMonStats, nUnitX, nUnitY, nX, nY);
		if (!GfxUnitTestPointOnPicture(ptUnit, nUnitX, nUnitY, nX, nY))
			return FALSE;
		break;
	case UNIT_PLAYER:
		if (!GfxUnitTestPointOnPicture(ptUnit, nUnitX, nUnitY, nX, nY))
			return FALSE;
		break;
	case UNIT_OBJECT:
		ptObjectData = (OBJECTSTXT *)D2CommonObjTblsGetObject(dwClass);
		if (!GfxUnitTestPointOnPicture(ptUnit, nUnitX, nUnitY, nX, nY) && !ptObjectData->IsDoor && !ptObjectData->CollisionSubst)
			return FALSE;
		break;
	case UNIT_ITEM:
		if (ptUnit->dwMode != 3)
			return FALSE;
		if (UIGetState(13))
			return FALSE;
		break;
	case UNIT_ROOMTILE:
		return UnitTestPointOnWarpTile(ptUnit, nX, nY);
	}
	fPieces = FALSE;
	switch (eType)
	{
	case UNIT_PLAYER:
		fPieces = TRUE;
		break;
	case UNIT_MONSTER:
		ptMonStats = (MONSTATS *)D2CommonMonsterTblsGetStats(dwClass);
#line 1775
		D2ASSERT(ptMonStats);
		if (ptMonStats->TotalPieces > 1)
			fPieces = TRUE;
		break;
	case UNIT_OBJECT:
#line 1784
		D2ASSERT(ptObjectData);
		if (ptObjectData->IsDoor)
		{
			if (ptUnit->dwMode == 2 || ptUnit->dwMode == 4 || ptUnit->dwMode == 5)
				return UnitTestPointOnObjectBox(ptUnit, ptObjectData, nX, nY);
		}
		else if (ptObjectData->CollisionSubst)
			return UnitTestPointOnObjectBox(ptUnit, ptObjectData, nX, nY);
		if (ptObjectData->TotalPieces > 1)
			fPieces = TRUE;
		break;
	}
	D2CommonUnitGetAnimFrameAndCount(ptUnit, &nAnimFrame, &dwCount);
	tBox.nLeft = 0;
	tBox.nBottom = 0;
	tBox.nRight = 0;
	tBox.nTop = 0;
	if (fPieces)
	{
		for (dwPiece = 0; dwPiece < 16; dwPiece++)
		{
			if (UnitFindComponentBox(ptUnit, dwMode, dwPiece, nAnimFrame, &tBox, fPieces) && GFXUTILUnitTestComponentSelect(ptUnit, dwPiece) && nX >= tBox.nLeft && nX <= tBox.nRight && nY >= tBox.nTop && nY <= tBox.nBottom)
				return TRUE;
		}
		return FALSE;
	}
	if (!UnitFindComponentBox(ptUnit, dwMode, 1, nAnimFrame, &tBox, FALSE))
		return FALSE;
	if (nX < tBox.nLeft || nX > tBox.nRight || nY < tBox.nTop || nY > tBox.nBottom)
		return FALSE;
	return TRUE;
}

static BOOL __fastcall UnitFindComponentBox(UNIT *ptUnit, DWORD dwMode, DWORD dwComponent, DWORD nAnimFrame, CUNITBOX *ptBox, DWORD dwUnused6)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	D2CEL *hCel;
	int nBottom;
	int nGrow;
	int nOffsetX;
	int nOffsetY;
	int nSize;

	if (!(!GFXUTILDoesUnitUseComponent(ptUnit, dwComponent)))
	{
		memset(&tCelContext, 0, sizeof(tCelContext));
		if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, D2CommonUnitGetPathFlagByte(ptUnit), nAnimFrame, &dwOut, (BYTE)dwComponent, 0xFFFFFFFF))
			return FALSE;
		if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
			return FALSE;
		hCel = tCelContext.hCel;
		if (!hCel)
			return FALSE;
#line 1436
		D2ASSERT((UINT)nAnimFrame <= tCelContext.dwCelsPerDirection);
		ptBox->nLeft = D2CMPCelGetOffsetX(hCel) + D2CommonUnitGetScreenX(ptUnit) - 12;
		ptBox->nRight = D2CMPCelGetWidth(hCel) + ptBox->nLeft + 24;
		nOffsetY = D2CMPCelGetOffsetY(hCel);
		ptBox->nBottom = nOffsetY + D2CommonUnitGetScreenY(ptUnit) + 12;
		ptBox->nTop = ptBox->nBottom - D2CMPCelGetHeight(hCel) - 24;
		nBottom = ptBox->nBottom;
		nSize = ptBox->nRight - ptBox->nLeft;
		if (nSize < 32)
		{
			ptBox->nLeft -= (32 - nSize) >> 1;
			ptBox->nRight = ((32 - nSize) >> 1) + ptBox->nRight;
		}
		nSize = nBottom - ptBox->nTop;
		if (nSize < 32)
		{
			nGrow = (32 - nSize) >> 1;
			ptBox->nBottom = nBottom + nGrow;
			ptBox->nTop -= nGrow;
		}
		nOffsetX = ParticleGetScreenX(ptUnit);
		nOffsetY = ParticleGetScreenY(ptUnit);
		nOffsetY += ParticleGetScreenHeight(ptUnit);
		ptBox->nLeft += nOffsetX;
		ptBox->nRight += nOffsetX;
		ptBox->nBottom += nOffsetY;
		ptBox->nTop += nOffsetY;
		return TRUE; }
	return FALSE;
}

#line 1850
void __fastcall UnitSetTargetFromId(UNIT *ptUnit, DWORD eTOU, DWORD dwId)
{
	D2CommonUnitSetTarget(ptUnit, UnitGetFromId(dwId, eTOU));
}

void __fastcall UnitTurnToFollowed(UNIT *ptUnit, DWORD dwImmediate)
{
	UNIT *ptTarget = UnitFindPathTarget(ptUnit);
	PATH *hPath;

	if (ptTarget && ptTarget != ptUnit)
	{
		hPath = ptUnit->ptPath;
#line 1935
		D2ASSERT(hPath != NULL);
		D2CommonPathTurnToSquare(hPath, D2CommonUnitGetX(ptTarget), D2CommonUnitGetY(ptTarget), dwImmediate);
	}
}

void __fastcall UnitSetModeFacingControlUnit(UNIT *ptUnit)
{
	UNIT *hControlUnit = sgptControlUnit;
	PATH *hPath = ptUnit->ptPath;

#line 1952
	D2ASSERT(hPath != NULL);
	D2CommonUnitSetMode(ptUnit, 1);
	D2CommonPathTurnToSquare(hPath, D2CommonUnitGetX(hControlUnit), D2CommonUnitGetY(hControlUnit), 0);
}

void __fastcall UnitTurnControlUnitToUnit(UNIT *ptUnit)
{
	UNIT *hControlUnit = sgptControlUnit;
	PATH *hPath;

	if (hControlUnit && (hControlUnit->dwMode == 1 || hControlUnit->dwMode == 5))
	{
		hPath = hControlUnit->ptPath;
#line 1967
		D2ASSERT(hPath != NULL);
		D2CommonPathTurnToSquare(hPath, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 0);
	}
}

BOOL __fastcall UnitTestPlayerModeForClick(UNIT *ptUnit, DWORD hSkill)
{
	if (D2CommonINVENTORYGetCursorItem(ptUnit->ptInventory))
		goto denied;
	if (ptUnit->eType != UNIT_PLAYER)
		goto denied;
	switch (ptUnit->dwMode)
	{
	case 0:
	case 4:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 17:
	case 19:
		break;
	case 18:
		if (!hSkill)
			break;
		switch (D2CommonSkillsGetNodeType(hSkill))
		{
		case 266:
			if ((int)(ptUnit->nSeqPos & 0xFFFFFF00) < 3328)
				goto denied;
			return TRUE;
		case 41:
		case 230:
			if ((int)(ptUnit->nSeqPos & 0xFFFFFF00) < 2560)
				goto denied;
			return TRUE;
		}
		break;
	default:
	allowed:
		return TRUE;
	case 13:
		if (ptUnit->dwClassId != 3)
			goto allowed;
		break;
	case 14:
		if (ptUnit->dwClassId != 6)
			goto allowed;
		break;
	case 15:
	case 16:
		if (ptUnit->dwClassId != 4 && ptUnit->dwClassId != 6 && ptUnit->dwClassId != 5)
			goto allowed;
		break;
	}
denied:
	return FALSE;
}

DWORD __fastcall UnitGetControlRoom(void)
{
	if (sgptControlUnit)
		return D2CommonUnitGetPathRoom(sgptControlUnit);
	return 0;
}

void __fastcall UnitUpdateObjects(void)
{
	UNIT **pptRow;
	UNIT *ptUnit;
	UNIT *ptNext;
	DWORD dwValue;
	int i;

	dwValue = D2CommonEnvGetCycleValue(ghAct);
	if (dwValue == sgdwEnvCycleValue)
		return;
	sgdwEnvCycleValue = dwValue;
	pptRow = CUnitRow(sgaptUnit, UNIT_OBJECT);
	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = pptRow[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
#line 2088
			D2ASSERT(ptUnit->eType == UNIT_OBJECT);
			ObjectUpdateEnvEffect(ptUnit, 0);
		}
	}
	pptRow = CUnitRow(sgaptClientUnit, UNIT_OBJECT);
	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = pptRow[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
#line 2098
			D2ASSERT(ptUnit->eType == UNIT_OBJECT);
			ObjectUpdateEnvEffect(ptUnit, 0);
		}
	}
}

UNITPACKETS * __fastcall UnitGetPackets(UNIT *ptUnit)
{
#line 2113
	D2ASSERT(ptUnit);
	return (UNITPACKETS *)ptUnit->dwUnitPackets;
}

void __fastcall UnitSetPackets(UNIT *ptUnit, UNITPACKETS *ptPacket)
{
#line 2123
	D2ASSERT(ptUnit);
	ptUnit->dwUnitPackets = (DWORD)ptPacket;
}

void __fastcall UnitSetAlive(UNIT *ptUnit)
{
	ptUnit->dwFlags0 &= ~CUNITFLAG_DEAD;
	if (ptUnit->eType != UNIT_MONSTER)
		ptUnit->dwFlags0 |= CUNITFLAG_04;
	else if (((MONSTATS *)D2CommonMonsterTblsGetStats(ptUnit->dwClassId))->bIsAtt)
		ptUnit->dwFlags0 |= CUNITFLAG_04;
}
void __fastcall UnitSetDead(UNIT *ptUnit)
{
	ptUnit->dwFlags0 |= CUNITFLAG_DEAD;
}

#line 1467

#line 2140
BOOL __fastcall UnitIsDead(UNIT *ptUnit)
{
	DWORD dwMode;

	if (ptUnit->dwFlags0 & CUNITFLAG_DEAD)
		return TRUE;
	dwMode = ptUnit->dwMode;
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		if (dwMode == 0 || dwMode == 17)
			return TRUE;
		break;
	case UNIT_MONSTER:
		if (dwMode == 0 || dwMode == 12)
			return TRUE;
		break;
	}
	return FALSE;
}

BOOL __fastcall UnitTestDrawnUnder(UNIT *ptUnit)
{
	DWORD dwMode = ptUnit->dwMode;
	BYTE bDrawUnder;

	switch (ptUnit->eType)
	{
	case UNIT_OBJECT:
		bDrawUnder = ((OBJECTSTXT *)D2CommonObjTblsGetObject(ptUnit->dwClassId))->DrawUnder;
		if (bDrawUnder & 2)
			return TRUE;
		if (dwMode == 2 && (bDrawUnder & 1))
			return TRUE;
		break;
	case UNIT_ITEM:
		return dwMode == 3;
	case UNIT_MONSTER:
		if (!((MONSTATS *)D2CommonMonsterTblsGetStats(ptUnit->dwClassId))->UnflatDead && dwMode == 12)
			return TRUE;
		break;
	case UNIT_PLAYER:
		if (dwMode == 17)
			return TRUE;
		break;
	case UNIT_MISSILE:
		if (ptUnit->dwFlags0 & CUNITFLAG_DEAD)
			return TRUE;
		break;
	}
	return FALSE;
}

UNIT * __fastcall UnitFindPathTarget(UNIT *ptUnit)
{
	PATH *hPath;

	UnitModeRemoveStaleTarget(ptUnit);
	hPath = ptUnit->ptPath;
#line 2270
	D2ASSERT(hPath);
	return (UNIT *)D2CommonPathGetTarget(hPath);
}

void __fastcall UnitDestroyLight(UNIT *ptUnit)
{
	if (ptUnit->field_84)
	{
		DLightMapDestroyLight((LIGHT *)ptUnit->field_84);
		ptUnit->field_84 = 0;
	}
}

#line 1467
BOOL __fastcall UnitIsPlayerOrMonster(UNIT *ptUnit)
{
#line 1844
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_PLAYER || ptUnit->eType == UNIT_MONSTER)
		return TRUE;
	return FALSE;
}

#line 2283
void __fastcall UnitWalkPlayers(PFNCUNIT pfnUnitFunction)
{
#line 2297
	D2ASSERT(pfnUnitFunction);
	{
		UNIT *ptUnit;
		UNIT *ptNext;
		int nRow;

		for (nRow = (int)&sgaptUnit[0]; nRow < (int)&sgaptUnit[128]; nRow += sizeof(UNIT *))
		{
			for (ptUnit = *(UNIT **)nRow; ptUnit; ptUnit = ptNext)
			{
				ptNext = CUnitNext(ptUnit);
				pfnUnitFunction(ptUnit);
			}
		}
	}
}

void __fastcall UnitWalkMonsters(PFNCUNIT pfnUnitFunction)
{
#line 2308
	D2ASSERT(pfnUnitFunction);
	{
		UNIT *ptUnit;
		UNIT *ptNext;
		int nRow;

		for (nRow = (int)&sgaptUnit[128]; nRow < (int)&sgaptUnit[256]; nRow += sizeof(UNIT *))
		{
			for (ptUnit = *(UNIT **)nRow; ptUnit; ptUnit = ptNext)
			{
				ptNext = CUnitNext(ptUnit);
				pfnUnitFunction(ptUnit);
			}
		}
	}
}

void __fastcall UnitWalkObjects(PFNCUNIT pfnUnitFunction)
{
#line 2319
	D2ASSERT(pfnUnitFunction);
	{
		UNIT *ptUnit;
		UNIT *ptNext;
		int nRow;

		for (nRow = (int)&sgaptUnit[256]; nRow < (int)&sgaptUnit[384]; nRow += sizeof(UNIT *))
		{
			for (ptUnit = *(UNIT **)nRow; ptUnit; ptUnit = ptNext)
			{
				ptNext = CUnitNext(ptUnit);
				pfnUnitFunction(ptUnit);
			}
		}
	}
}

const WORD * __fastcall UnitGetWarpLevelName(GAMEROOM *ptRoom, UNIT *ptUnit)
{
	DWORD dwLevel;
	DWORD dwClass;

	dwClass = ptUnit->dwClassId;
	dwLevel = D2CommonDungeonRoomGetVisLevel(ptRoom, dwClass);
	if (dwLevel)
		return ((LEVELDATAREC *)D2CommonLvlTblsGetLevelData(dwLevel))->wszLevelWarp;
	return NULL;
}

const WORD * __fastcall UnitGetName(UNIT *ptUnit)
{
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	OBJECTUNITDATA *ptData;
	OBJECTSTXT *ptObject;
	GAMEROOM *ptRoom;
	UNIT *ptTile;
	const WORD *pwszName;
	DWORD dwString;
	DWORD i;

#line 2357
	D2ASSERT(ptUnit);
	{
		switch (ptUnit->eType)
		{
		case UNIT_OBJECT:
			ptObject = (OBJECTSTXT *)((OBJECTUNITDATA *)ptUnit->uTypeData)->ptClassInfo;
			if (ptObject->OpenWarp && ptUnit->dwMode == 2)
			{
				ptRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(ptUnit);
				for (ptTile = ptRoom->ptUnitFirst; ptTile; ptTile = ptTile->ptRoomNext)
				{
					if (ptTile->eType == UNIT_ROOMTILE)
						break;
				}
				if (ptTile)
					return UnitGetWarpLevelName(ptRoom, ptTile);
				D2CommonDungeonRoomGetNear(ptRoom, &pptNear, &dwNumNear);
				for (i = 0; i < dwNumNear; i++)
				{
					if (pptNear[i] == ptRoom)
						continue;
					for (ptTile = pptNear[i]->ptUnitFirst; ptTile; ptTile = ptTile->ptRoomNext)
					{
						if (ptTile->eType == UNIT_ROOMTILE)
							break;
					}
					if (ptTile)
						return UnitGetWarpLevelName(pptNear[i], ptTile);
				}
			}
			ptData = (OBJECTUNITDATA *)ptUnit->uTypeData;
			ptObject = (OBJECTSTXT *)ptData->ptClassInfo;
			if (ptObject->IsDoor)
			{
				dwString = 3227;
				if (ptUnit->dwMode == 5 || ptUnit->dwMode == 4)
					dwString = 3228;
				else if (ptUnit->dwMode == 0)
					dwString = 3225;
				else if (ptUnit->dwMode == 6)
					dwString = 3229;
				return (const WORD *)D2LangStrGetStringByIndex(dwString);
			}
			if (D2CommonUnitTestObjectSubclassBitZero(ptUnit))
				return (const WORD *)D2LangStrGetStringByIndex((WORD)(((OBJECTUNITDATA *)ptUnit->uTypeData)->field_04 + 10809));
			ptData = (OBJECTUNITDATA *)ptUnit->uTypeData;
			ptObject = (OBJECTSTXT *)ptData->ptClassInfo;
			if (ptObject->Lockable && (ptData->field_04 & 128))
				return (const WORD *)D2LangStrGetStringByIndex(3262);
			return ptObject->wszName;
		case UNIT_MONSTER:
			pwszName = MonsterGetName(CMonsterData(ptUnit));
			if (!D2LangUnicodestrlen(pwszName))
				return ((MONSTATS *)D2CommonMonsterTblsGetStats(ptUnit->dwClassId))->awName;
			return pwszName;
		case UNIT_ITEM:
			return ((ITEMSTXT *)D2CommonItemTblsGetItemStats(ptUnit->dwClassId))->wszName;
		case UNIT_PLAYER:
		case UNIT_MISSILE:
		case UNIT_ROOMTILE:
			return NULL;
		}
		return NULL; }
}
#line 2430

BOOL __fastcall UnitUpdateDrawColorCount(UNIT *ptUnit)
{
#line 2475
	D2ASSERT(ptUnit);
	if (!ptUnit->dwDrawColorCount)
		return FALSE;
	ptUnit->dwDrawColorCount--;
	return !D2CommonStatsGetState(ptUnit, 143);
}

void __fastcall UnitSetDrawColorCount(UNIT *ptUnit)
{
#line 2502
	D2ASSERT(ptUnit);
	ptUnit->dwDrawColorCount = 3;
}

#line 2510
void __fastcall UnitSetLightRadius(UNIT *ptUnit, DWORD dwValue)
{
#line 2524
	D2ASSERT(ptUnit);
	ptUnit->field_88 = dwValue;
}

static __inline BOOL UnitCarriesItem(UNIT *hUnit, UNIT *ptItem, UNIT *ptUnit)
{
	UNIT *hItem;
	DWORD dwNode;

	if (hUnit == ptUnit)
		return FALSE;
	if (ptUnit->ptInventory)
	{
		for (dwNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(ptUnit->ptInventory); dwNode; dwNode = D2CommonINVENTORYNodeGetNext(dwNode))
		{
			hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(dwNode);
#line 2541
			D2ASSERT(hItem);
			if (hItem == ptItem)
				return TRUE;
		}
	}
	return FALSE;
}

static __inline BOOL UnitItemIsHeld(UNIT *hUnit, UNIT *ptItem)
{
	UNIT **pptRow;
	UNIT *ptUnit;
	DWORD eTOU;
	int i;

	pptRow = CUnitRow(sgaptUnit, UNIT_PLAYER);
	for (eTOU = UNIT_PLAYER; (int)eTOU < 2; eTOU++)
	{
		for (i = 0; i < CUNIT_LISTS; i++)
		{
			for (ptUnit = pptRow[i]; ptUnit; ptUnit = CUnitNext(ptUnit))
			{
				if (UnitCarriesItem(hUnit, ptItem, ptUnit))
					return TRUE;
			}
		}
		pptRow = CUnitRow(sgaptUnit, UNIT_MONSTER);
	}
	return FALSE;
}

void __fastcall UnitDestroyInventoryItems(UNIT *hUnit, BOOL fKeepHeld)
{
	DWORD dwInventory;
	DWORD dwNode;
	DWORD dwNext;
	UNIT *ptItem;
	UNIT *hRemovedItem;
	BOOL fDestroy;

#line 2578
	D2ASSERT(hUnit);
	dwInventory = hUnit->ptInventory;
	if (!dwInventory)
		return;
	for (dwNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(dwInventory); dwNode; dwNode = dwNext)
	{
		dwNext = D2CommonINVENTORYNodeGetNext(dwNode);
		ptItem = UnitGetFromId(D2CommonINVENTORYNodeGetItemId(dwNode), UNIT_ITEM);
		if (!ptItem)
			continue;
		fDestroy = TRUE;
		if (fKeepHeld)
			fDestroy = !UnitItemIsHeld(hUnit, ptItem);
		if (fDestroy)
		{
			if (D2CommonINVENTORYNodeGetCategory(dwNode) == 3)
				ItemRemoveStatsFromUnit(ptItem, hUnit, 0, 1);
			hRemovedItem = (UNIT *)D2CommonINVENTORYRemoveItem(dwInventory, ptItem);
#line 2597
			D2ASSERT(hRemovedItem);
			UnitDestroyById(ptItem->dwId, ptItem->eType);
		}
		else
		{
			hRemovedItem = (UNIT *)D2CommonINVENTORYRemoveItem(dwInventory, ptItem);
#line 2601
			D2ASSERT(hRemovedItem);
		}
	}
}

void __fastcall UnitAddOverlay(UNIT *ptUnit, DWORD dwOverlay, DWORD dwFrames)
{
	int eSound;

	if (!ptUnit)
		return;
	if ((int)dwFrames > 0)
		GfxUnitAddOverlay(ptUnit, dwOverlay, 1, 0, dwFrames, 0, 0, 0);
	else
		GfxUnitAddOverlay(ptUnit, dwOverlay, 2, 0, 0, 0, 0, 0);
	switch (dwOverlay)
	{
	case 152:
		eSound = 397;
		break;
	case 151:
		eSound = 396;
		break;
	default:
		return;
	}
	SoundInstCreateOrReuse(eSound, ptUnit, 0, 0, 0);
}

BOOL __fastcall UnitTestSelectEnemy(UNIT *hControlUnit, UNIT *ptUnit)
{
	DWORD dwId = hControlUnit->dwId;
	DWORD dwUnitId = ptUnit->dwId;
	DWORD eType = hControlUnit->eType;
	DWORD eUnitType = ptUnit->eType;
	DWORD dwOwner;

	if (D2CommonDungeonRoomIsTown(D2CommonUnitGetPathRoom(hControlUnit)))
	{
		if (ptUnit->eType == UNIT_PLAYER && UnitIsDead(ptUnit) && !RosterTestSelfOrLootAllowed(dwId, ptUnit->dwId))
			return FALSE;
		if (hControlUnit->eType == UNIT_PLAYER && ptUnit->eType == UNIT_MONSTER && RosterPetsGetOwnerId(ptUnit->dwId) != 0xFFFFFFFF && !UnitTestSelectPet(hControlUnit, ptUnit))
			return FALSE;
		return TRUE;
	}
	if (eType == UNIT_MONSTER)
	{
		dwOwner = RosterPetsGetOwnerId(dwId);
		if (dwOwner != 0xFFFFFFFF)
		{
			eType = UNIT_PLAYER;
			dwId = dwOwner;
		}
	}
	if (eUnitType == UNIT_MONSTER)
	{
		dwOwner = RosterPetsGetOwnerId(dwUnitId);
		if (dwOwner != 0xFFFFFFFF)
		{
			eUnitType = UNIT_PLAYER;
			dwUnitId = dwOwner;
		}
	}
	if (eType == eUnitType && dwId == dwUnitId)
		return FALSE;
	if (eType == UNIT_PLAYER && eUnitType == UNIT_PLAYER)
	{
		if (ptUnit->eType == UNIT_PLAYER && UnitIsDead(ptUnit) && RosterTestSelfOrLootAllowed(dwId, ptUnit->dwId))
			return TRUE;
		return PlayerListGetFlagsMasked(dwId, dwUnitId, 8);
	}
	if (eUnitType == UNIT_MONSTER)
	{
		if (D2CommonMonsterTblsTestSecondIsSel(ptUnit))
			return TRUE;
		if (D2CommonMonsterTblsTestNeverSel(ptUnit))
			return FALSE;
	}
	return !D2CommonStatsUnitsTestSameAlignment(hControlUnit, ptUnit);
}

BOOL __fastcall UnitTestSelectPet(UNIT *hControlUnit, UNIT *ptUnit)
{
	DWORD hSkill;
	BOOL fTarget = FALSE;
	BOOL fResult;

	if (!hControlUnit || !ptUnit)
		fResult = FALSE;
	else if (hControlUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		fResult = FALSE;
	else
	{
		hSkill = D2CommonUnitGetLeftSkill(hControlUnit);
#line 2803
		if (hSkill && ((SKILLSTXT *)D2CommonDataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill)))->TargetPet)
#line 2696
			fTarget = TRUE;
		hSkill = D2CommonUnitGetRightSkill(hControlUnit);
#line 2812
		if (!(hSkill && ((SKILLSTXT *)D2CommonDataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill)))->TargetPet) && !fTarget)
#line 2699
			fResult = FALSE;
		else
			fResult = RosterPetsGetOwnerId(ptUnit->dwId) == hControlUnit->dwId;
	}
	return fResult;
}

#line 2506
static void __fastcall UnitNothing(UNIT *ptUnit)
{
}

#line 2706
BOOL __fastcall UnitTestSelectAlly(UNIT *hControlUnit, UNIT *ptUnit)
{
	DWORD hSkill;
	DWORD dwUnitId;
	BOOL fTarget = FALSE;

	if (!hControlUnit || !ptUnit)
		return FALSE;
	if (hControlUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	hSkill = D2CommonUnitGetLeftSkill(hControlUnit);
#line 2852
	if (hSkill && ((SKILLSTXT *)D2CommonDataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill)))->TargetAlly)
#line 2718
		fTarget = TRUE;
	hSkill = D2CommonUnitGetRightSkill(hControlUnit);
#line 2861
	if (!(hSkill && ((SKILLSTXT *)D2CommonDataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill)))->TargetAlly) && !fTarget)
#line 2721
		return FALSE;
	dwUnitId = ptUnit->dwId;
	if (ptUnit->eType == UNIT_MONSTER)
	{
		dwUnitId = RosterPetsGetOwnerId(dwUnitId);
		if (dwUnitId == 0xFFFFFFFF)
			return FALSE;
	}
	return RosterTestSameParty(hControlUnit->dwId, dwUnitId) != 0;
}

void __fastcall UnitUpdatePathFromServer(UNIT *ptUnit)
{
	UNIT *ptServerUnit;
	PATH *ptServerPath;
	PATH *ptPath;
	DWORD hRoom;
	DWORD hSkill;
	DWORD hServerSkill;
	DWORD dwFlags;
	DWORD dwMode;
	DWORD dwServerMode;
	DWORD dwX;
	DWORD dwY;
	DWORD eType;

#line 2895
	D2ASSERT(gnGameType == GT_SINGLE_PLAYER);
	eType = ptUnit->eType;
	ptServerUnit = (UNIT *)D2gameDebugFindUnit(eType, ptUnit->dwId);
	if (!ptServerUnit)
		return;
	ptServerPath = ptServerUnit->ptPath;
	ptPath = ptUnit->ptPath;
	hRoom = D2CommonUnitGetPathRoom(ptUnit);
	if (!hRoom)
		return;
	dwX = ptServerPath->tGameCoord.dwX >> 16;
	dwY = ptServerPath->tGameCoord.dwY >> 16;
	if (dwX != ptPath->tGameCoord.dwX >> 16 || dwY != ptPath->tGameCoord.dwY >> 16)
	{
		if (!D2CommonDungeonFindRoomGame(hRoom, dwX, dwY))
			return;
		D2CommonStepPlaceUnit(ptPath, ptUnit, hRoom, dwX, dwY);
	}
	ptPath->tGameCoord.dwX = ptServerPath->tGameCoord.dwX;
	ptPath->tGameCoord.dwY = ptServerPath->tGameCoord.dwY;
	ptPath->tRoomTileCoord = ptServerPath->tRoomTileCoord;
	ptPath->dwStepIndex = ptServerPath->dwStepIndex;
	ptPath->dwNumSteps = ptServerPath->dwNumSteps;
	ptPath->dwRecalcCounter = ptServerPath->dwRecalcCounter;
	ptPath->tTargetCoord = ptServerPath->tTargetCoord;
	ptPath->tKeptTarget = ptServerPath->tKeptTarget;
	ptPath->tEndCoord = ptServerPath->tEndCoord;
	ptPath->dwTargetType = ptServerPath->dwTargetType;
	ptPath->dwTargetId = ptServerPath->dwTargetId;
	ptPath->field_67 = ptServerPath->field_67;
	ptPath->bTargetOffset = ptServerPath->bTargetOffset;
	ptPath->dwVelocity = ptServerPath->dwVelocity;
	ptPath->dwSavedVelocity = ptServerPath->dwSavedVelocity;
	ptPath->dwMaxVelocity = ptServerPath->dwMaxVelocity;
	ptPath->dwAccel = ptServerPath->dwAccel;
	ptPath->nAccelCounter = ptServerPath->nAccelCounter;
	ptPath->bDistMax = ptServerPath->bDistMax;
	ptPath->bSearchReach = ptServerPath->bSearchReach;
	ptPath->bStopDist = ptServerPath->bStopDist;
	ptPath->bRecalcDist = ptServerPath->bRecalcDist;
	ptPath->adwSteps[0] = ptServerPath->adwSteps[0];
	ptPath->nStepVectorX = ptServerPath->nStepVectorX;
	ptPath->nStepVectorY = ptServerPath->nStepVectorY;
	if (ptServerPath->dwNumSteps)
		memcpy(&ptPath->adwSteps[1], &ptServerPath->adwSteps[1], ptServerPath->dwNumSteps * sizeof(DWORD));
	if (ptServerPath->nSteps)
		memcpy(ptPath->atSavedSteps, ptServerPath->atSavedSteps, ptServerPath->nSteps * sizeof(DWORD));
	ptPath->nSteps = ptServerPath->nSteps;
	if (ptServerPath->eType != 8 && ptServerPath->eType != 11)
		ptPath->eType = ptServerPath->eType;
	if (ptServerPath->ePrevType != 8 && ptServerPath->ePrevType != 11)
		ptPath->ePrevType = ptServerPath->ePrevType;
	ptPath->ePrevType = ptServerPath->ePrevType;
	ptPath->dwUnitSize = ptServerPath->dwUnitSize;
	D2CommonPathSetMoving(ptPath, D2CommonPathTestMoving(ptServerPath));
	dwMode = ptUnit->dwMode;
	dwServerMode = ptServerUnit->dwMode;
	if (dwMode != dwServerMode)
	{
		switch (ptUnit->eType)
		{
		case UNIT_MONSTER:
			switch (dwServerMode)
			{
			case 15:
				switch (dwMode)
				{
				case 1:
					D2CommonUnitSetMode(ptUnit, 15);
				}
				break;
			case 2:
				switch (dwMode)
				{
				case 1:
					D2CommonUnitSetMode(ptUnit, 2);
				}
				break;
			case 1:
				switch (dwMode)
				{
				case 2:
				case 15:
					D2CommonUnitSetMode(ptUnit, 1);
				}
				break;
			}
			break;
		case UNIT_PLAYER:
			switch (dwServerMode)
			{
			case 2:
			case 6:
				switch (dwMode)
				{
				case 1:
				case 5:
					if (D2CommonDungeonRoomIsTown(D2CommonUnitGetPathRoom(ptUnit)))
						D2CommonUnitSetMode(ptUnit, 6);
					else
						D2CommonUnitSetMode(ptUnit, 2);
				}
				break;
			case 3:
				switch (dwMode)
				{
				case 1:
				case 3:
				case 5:
					D2CommonUnitSetMode(ptUnit, 3);
				}
				break;
			case 1:
			case 5:
				switch (dwMode)
				{
				case 2:
				case 3:
				case 6:
					if (D2CommonDungeonRoomIsTown(D2CommonUnitGetPathRoom(ptUnit)))
						D2CommonUnitSetMode(ptUnit, 5);
					else
						D2CommonUnitSetMode(ptUnit, 1);
				}
				break;
			case 18:
				break;
			default:
				if (dwMode != 19)
				{
					hSkill = D2CommonUnitGetSkillThirdCached(ptUnit);
					hServerSkill = D2CommonUnitGetSkillThirdCached(ptServerUnit);
					if (!hSkill)
						break;
					if (hServerSkill && (D2CommonSkillsGetNodeFlags(hServerSkill) & 1) && !(D2CommonSkillsGetNodeFlags(hServerSkill) & 2))
						break;
					dwFlags = D2CommonSkillsGetNodeFlags(hSkill);
					if (!(dwFlags & 1))
						break;
					D2CommonSkillsSetNodeFlags(hSkill, dwFlags | 2);
					break;
				}
				D2CommonUnitSetMode(ptUnit, dwServerMode);
			}
			break;
		}
	}
	D2CommonPathUnitSetPeriodicRecalc(ptUnit, 0);
}
