/* The statement logic of UnitListRemove, UnitCreateMonster, UnitTestSelectForSkill, UnitTestSelectForSkills, UnitTestSequenceForClick, UnitTestPlayerModeForClick and UnitSetAlive follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\CUnit.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "D2Macros.h"
#include "UNIT/UnitEvent.h"
#include "UNIT/UnitRead.h"
#include "MonInlines.h"
static BOOL __fastcall UnitTestSelectForSkill(UNIT *hControlUnit, UNIT *ptUnit, int nSkill);

DWORD sgdwLastClientId = 1;
UNIT *sgaptUnit[768] = {0};
UNIT *sgaptClientUnit[768] = {0};
UNIT *sgptControlUnit = 0;
DWORD sgdwEnvCycleValue = 0;

void __fastcall UnitUpdatePathFromServer(UNIT *ptUnit);

static UNIT * __fastcall UnitInit(UNIT *ptUnit, DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bObjectMode);
static UNIT * __fastcall UnitLink(UNIT *ptUnit);
static BOOL __fastcall UnitInsert(UNIT *ptUnit);
void __fastcall UnitListRemove(UNIT **pptRow, DWORD dwList, DWORD dwId, DWORD eTOU);
static UNIT * __fastcall UnitListFind(UNIT **pptRow, DWORD dwList, DWORD dwId, DWORD eTOU);
static void __fastcall UnitDestroy(UNIT *ptUnit);
static void __fastcall UnitWalk(UNIT **pptRow, PFNCUNIT pfnUnitFunction);
static void __fastcall UnitNothing(UNIT *ptUnit);
static void __fastcall UnitClearStatsBitmap(UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseExplosion(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseRaise(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseRevive(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpsePotion(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseGrimWard(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseItem(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitFindComponentBox(UNIT *ptUnit, DWORD dwMode, DWORD dwComponent, DWORD nAnimFrame, CUNITBOX *ptBox, DWORD dwUnused6);
BOOL __fastcall UnitIsPlayerOrMonster(UNIT *ptUnit);
const Unicode * __fastcall UnitGetWarpLevelName(GAMEROOM *ptRoom, UNIT *ptUnit);
PFNCUNITSELECT sgapfnSelect[7] =
{
	NULL,
	UnitTestSelectCorpseExplosion,
	UnitTestSelectCorpseRaise,
	UnitTestSelectCorpseRevive,
	UnitTestSelectCorpsePotion,
	UnitTestSelectCorpseItem,
	UnitTestSelectCorpseGrimWard,
};
int sgnSelect = 7;

static const DWORD sgaeFreeOrder[6] =
{
	1,
	0,
	2,
	3,
	4,
	5,
};

void UnitSetExpansionFlag(UNIT *ptUnit, BOOL fExpansion)	/* FIT: external and not inline, so that an uncalled copy is there; chosen for the fold order, no witness in 1.10 */
{
	if (!ptUnit)
		return;
	if (fExpansion)
		ptUnit->dwFlags |= 33554432;
	else
		ptUnit->dwFlags &= ~33554432;
}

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
#line 129
	D2ASSERT(ptUnit);
	if (UnitIsLinked(ptUnit))
	{
		if (ptUnit->dwLinkedUnitType == UNIT_MISSILE)
			return UnitGetFromClientId(ptUnit->dwLinkedUnitId, UNIT_MISSILE);
		return UnitGetFromId(ptUnit->dwLinkedUnitId, ptUnit->dwLinkedUnitType);
	}
	return NULL;
}

void __fastcall UnitDestroyById(DWORD dwId, DWORD eType)
{
	UnitListRemove(CUnitRow(sgaptUnit, eType), dwId & 127, dwId, eType);
}

void __fastcall UnitListRemove(UNIT **pptRow, DWORD dwList, DWORD dwId, DWORD eTOU)
{
	UNIT *ptUnit = pptRow[dwList];
	UNIT *ptPrev = NULL;

	if (!ptUnit)
		return;
	while (UnitGetId(ptUnit) != dwId || UnitGetType(ptUnit) != eTOU)
	{
		ptPrev = ptUnit;
		ptUnit = CUnitNext(ptUnit);
		if (!ptUnit)
			return;
	}
	if (!ptPrev)
	{
		pptRow[dwList] = CUnitNext(ptUnit);
		if (UnitGetType(ptUnit) == UNIT_ITEM)
			UIInvForgetDescribedItem(ptUnit);
		UnitDestroy(ptUnit);
	}
	else
	{
		ptPrev->ptListNext = ptUnit->ptListNext;
		if (UnitGetType(ptUnit) == UNIT_ITEM)
			UIInvForgetDescribedItem(ptUnit);
		UnitDestroy(ptUnit);
	}
}

void __fastcall UnitDestroyClientById(DWORD dwId, DWORD eTOU)
{
	UnitListRemove(CUnitRow(sgaptClientUnit, eTOU), dwId & 127, dwId, eTOU);
}

GAMEROOM *__fastcall UnitFindRoom(int nX, int nY)
{
	char szMessage[512];
	UNIT *hControlUnit = sgptControlUnit;
	GAMEROOM *hFindRoom = NULL;
	GAMEROOM *hUnitRoom = NULL;

	if (nX == 0 && nY == 0)
		return 0;
	if (hControlUnit)
	{
		hUnitRoom = UnitGetPathRoom(hControlUnit);
		hFindRoom = RoomFindAt(hUnitRoom, nX, nY);
	}
	if (!hFindRoom)
		hFindRoom = DungeonActFindRoomByPoint(ghAct, nX, nY);
	if (!hFindRoom)
	{
		SStrPrintf(szMessage, sizeof(szMessage), "Unable to find room for unit...  hControlUnit:%8x  hUnitRoom:%8x  ghAct:%8x  nX:%d  nY:%d", hControlUnit, hUnitRoom, ghAct, nX, nY);
#line 314
	D2WARNMSG(szMessage);
	D2ASSERT(hFindRoom);
	}
	return hFindRoom;
}

void __fastcall UnitWarpToPoint(UNIT *hUnit, int nX, int nY, DWORD dwArg4)
{

	UNIT *hControlUnit = sgptControlUnit;
	GAMEROOM *hRoom;
	PATH *hPath;
	SKILL *hSkill;
	struct SKILLSTXT *ptSkillsTxt;
	DWORD dwMode;
	BOOL fRet;
	GAMEROOM *hOldRoom;

	if (hUnit == hControlUnit)
		SelectClear();
	hRoom = UnitFindRoom(nX, nY);
	hPath = hUnit->ptPath;
#line 356
	D2ASSERT(hPath);
#line 358
	D2ASSERTMSG(!nX || !nY || hRoom, "Tried to warp to a room we didn't know about");
	if (UnitIsDead(hUnit))
		return;
	if (hUnit == hControlUnit)
	{
		hOldRoom = UnitGetPathRoom(hUnit);
		if (hOldRoom)
		{
			hSkill = UnitGetSkillThirdCached(hUnit);
			if (hSkill && (ptSkillsTxt = (struct SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill)) != NULL && (ptSkillsTxt->abFlags[SKILLSTXT_FLAG_warp >> 3] & gdwBitMasks[SKILLSTXT_FLAG_warp & 7]))
				dwArg4 = FALSE;
			else if (dwArg4)
			{
#line 379
				D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
				DWallStartCover();
			}
		}
		if (hRoom)
		{
			DungeonRoomUpdateDoors(hRoom, nX, nY, hOldRoom != hRoom);
			D2GfxSetPerspectiveAllowed(!LvlTblsGetNoPer(DungeonRoomGetLevelId(hRoom)));
			if (hOldRoom)
			{
				LEVELDATAREC *ptOldLevel = LvlTblsGetLevelData(DungeonRoomGetLevelId(hOldRoom));
				LEVELDATAREC *ptLevel = LvlTblsGetLevelData(DungeonRoomGetLevelId(hRoom));
				if (ptOldLevel->Pal != ptLevel->Pal)
				{
					D2WinPaletteSetAct(ptLevel->Pal);
					D2CMPPalShiftSetLevel(ptLevel->Pal);
				}
			}
		}
	}
	fRet = StepTeleportUnit(hPath, hUnit, hRoom, nX, nY);
	if (!fRet)
	{ GAMECOORD tCoord;
		tCoord.dwX = nX;
		tCoord.dwY = nY;
		int nSize = UnitGetSizeX(hUnit);
		CollisnFindSpawnPointNear(hRoom, &tCoord, nSize, 7177, 1);
		fRet = StepPlaceUnit(hPath, hUnit, hRoom, tCoord.dwX, tCoord.dwY);
	}
#line 423
	D2ASSERT(fRet);
	UIAutomapSetSkipFrames();
	if (hUnit == hControlUnit)
		EnvResetSplashesAndBubbles(dwArg4);
	if (hUnit->eType == UNIT_PLAYER)
	{
		dwMode = hUnit->dwMode;
		if (UnitGetPathRoom(hUnit))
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

	ptUnit = UnitAlloc(NULL, eTOU);
	if (!ptUnit)
		return NULL;
	return UnitInit(ptUnit, dwId, dwClass, nX, nY, eTOU, dwItemMode, 0);
}

static UNIT * __fastcall UnitInit(UNIT *ptUnit, DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bObjectMode)
{
	GAMEROOM *hRoom;
	DWORD dwSeed;

	UnitSetExpansionFlag(ptUnit, GameIsExpansion());
	ptUnit->eType = eTOU;
	ptUnit->dwClassId = dwClass;
	ptUnit->dwId = dwId;
	ptUnit->field_f4 = 0;
	ptUnit->ptMemPool = 0;
	hRoom = NULL;
	if (nX || nY)
	{
		hRoom = UnitFindRoom(nX, nY);
		ptUnit->bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
		ptUnit->ptAct = (struct ACT *)ghAct;
	}
	SeedInit(&ptUnit->tSeed);
	if (eTOU == UNIT_ITEM)
	{
		ITEMSCreateItemData(0, ptUnit);
		ITEMSAdvanceItemSeed(ptUnit);
	}
	if (hRoom)
	{
		dwSeed = ClientSeedNext(&(hRoom)->tSeed);
		ptUnit->dwInitSeed = dwSeed;
		SeedSet(&ptUnit->tSeed, dwSeed);
	}
	switch (eTOU)
	{
	case UNIT_PLAYER:
		PlayerCreate(ptUnit, hRoom, nX, nY);
		break;
	case UNIT_MONSTER:
#line 512
		D2ASSERT(eTOU != UNIT_MONSTER);
		break;
	case UNIT_OBJECT:
		UnitAllocAuxBlock(ptUnit);
		ObjectCreate(ptUnit, hRoom, nX, nY, dwClass, bObjectMode);
		break;
	case UNIT_ITEM:
		UnitAllocAuxBlock(ptUnit);
		ItemChangeMode(ptUnit, hRoom, nX, nY, dwItemMode, 1);
		break;
	case UNIT_MISSILE:
		MissileCreateUnitData(ptUnit, hRoom, nX, nY, dwClass);
		break;
	case UNIT_ROOMTILE:
		UnitAllocAuxBlock(ptUnit);
		ptUnit->dwFlags0 |= CUNITFLAG_20 | CUNITFLAG_02;
		UnitInitPosition(ptUnit, hRoom, nX, nY);
		UnitSetCollision(ptUnit, hRoom, nX, nY);
		AddUnitToRoom(ptUnit, hRoom);
		break;
	}
	if (eTOU != UNIT_ROOMTILE)
		UnitInitGFX(ptUnit);
	if (eTOU == UNIT_PLAYER || eTOU == UNIT_MONSTER)
#line 539
		UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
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
#line 452
		D2ASSERT(hToRemove != (HUNIT) ptUnit);
		if (hToRemove)
		{
			if (UnitIsClientMade(hToRemove))
				UnitDestroyClientById(UnitGetId(hToRemove), UnitGetType(hToRemove));
			else
				UnitDestroyById(UnitGetId(hToRemove), UnitGetType(hToRemove));
		}
		if (!hToRemove || !UnitInsert(ptUnit))
		{
			UnitDestroy(ptUnit);
			ptUnit = NULL;
		}
	}
	return ptUnit;
}

static __inline UNIT **UnitGetRow(DWORD eTOU)
{
	return CUnitRow(sgaptUnit, eTOU);
}

static __inline UNIT **UnitGetClientRow(DWORD eTOU)
{
	return CUnitRow(sgaptClientUnit, eTOU);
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
				ErrorManagerLog("current unit is %d, table is supposed to be %d\n", ptUnit->eType, eTOU);
#line 88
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

static BOOL __fastcall UnitInsert(UNIT *ptUnit)
{
	UNIT **pptRow;
	UNIT *ptNext;
	UNIT *ptPrev;
	DWORD dwList;
	DWORD dwId;

	if (UnitIsClientMade(ptUnit) == 1)
	{
		if (UnitGetFromClientId(ptUnit->dwId, ptUnit->eType))
			return FALSE;
#line 154
		D2ASSERT(!UnitGetFromClientId(ptUnit->dwId, ptUnit->eType));
	}
	else
	{
		if (UnitGetFromId(ptUnit->dwId, ptUnit->eType))
			return FALSE;
#line 163
		D2ASSERT(!UnitGetFromId(ptUnit->dwId, ptUnit->eType));
	}
	UnitSndPause(ptUnit, 1);
	dwId = ptUnit->dwId;
	if (UnitIsClientMade(ptUnit) == 1)
	{
		dwList = dwId & 127;
		pptRow = UnitGetClientRow(ptUnit->eType);
	}
	else
	{
		dwList = dwId & 127;
		pptRow = UnitGetRow(ptUnit->eType);
	}
	ptNext = pptRow[dwList];
	ptPrev = NULL;
	for (;;)
	{
		if (!ptNext)
		{
			ptUnit->ptListNext = (DWORD)ptNext;
			break;
		}
		if (ptNext->dwId <= dwId)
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
	return TRUE;
}

UNIT * __fastcall UnitCreatePlayer(DWORD dwId, DWORD dwClass, int nX, int nY, BYTE *pbArg5)
{
	UNIT *ptUnit;

	ptUnit = UnitAlloc(NULL, UNIT_PLAYER);
	if (!ptUnit)
		return NULL;
	ptUnit = UnitInit(ptUnit, dwId, dwClass, nX, nY, UNIT_PLAYER, 0, 0);
	if (ptUnit)
		UnitSetPlayerName(ptUnit, (char *)pbArg5);
	return ptUnit;
}

UNIT * __fastcall UnitCreateObject(DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bMode, BYTE bArg8)
{
	UNIT *ptUnit;

	ptUnit = UnitAlloc(NULL, eTOU);
	if (!ptUnit)
		return NULL;
	ptUnit = UnitInit(ptUnit, dwId, dwClass, nX, nY, eTOU, dwItemMode, bMode);
	if (ptUnit)
	{
		((OBJECTUNITDATA *)ptUnit->pTypeData)->field_04 = bArg8;
		if (UnitTestObjectSubclassBitZero(ptUnit))
			ObjectCreateShrine(ptUnit);
	}
	return ptUnit;
}

static __inline BYTE *MonsterGetComponents(UNIT *ptUnit)	/* FIT: the word (inline): 1.14d has it among the functions of headers */
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER && MonsterData(ptUnit))
		return MonsterData(ptUnit)->abComponentVariations;
	return NULL;
}

static __inline void UnitAddClassOverlay(UNIT *ptUnit, int nClass)
{
	int nOverlay;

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
		nOverlay = UnitGetClass(ptUnit) - 351 + 172;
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
		GfxUnitAddOverlay(ptUnit, 270, 2, 0, 0, 0, 0, 0);
		break;
	case 521:
		QuestsFXOnMonster521Create(ptUnit);
		break;
	case 543:
		GfxUnitAddOverlay(ptUnit, 275, 3, 0, 0, 0, 0, 0);
		break;
	}
}

UNIT * __fastcall UnitCreateMonster(CUNITNEWARGS *ptArgs, BYTE *pbComponents, BYTE *pbMods, WORD wNameSeed, WORD wSuperUnique, DWORD dwClientMade)
{
	DWORD dwId = ptArgs->dwId;
	UNIT *ptUnit;
	UNIT *ptCreated;
	GAMEROOM *hRoom;
	struct MONSTATS *ptMonStats;
	PTMONSTATS2TXT ptMonStats2;
	PTMONSTATS2TXT ptShift;
	PTSUPERUNIQUESTXT ptSuperUnique;
	ROSTERPETARGS *ptPet;
	BYTE *pbTo;
	int nClass;
	int nX;
	int nY;
	int nShift;
	int i;

	if (dwId == RosterPetsFindFirstOfKind(sgptControlUnit, 7, TRUE))
	{
		ptUnit = UnitGetFromId(dwId, UNIT_MONSTER);
		if (ptUnit)
		{
			GfxDestroyUnitInfo(ptUnit);
			UnitInitGFX(ptUnit);
			UnitSetMode(ptUnit, ptArgs->dwMode);
			return ptUnit;
		}
	}
	nClass = ptArgs->dwClassId;
	ptMonStats = NULL;
	ptMonStats2 = NULL;
	if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats)
	{
		ptMonStats = &sgptDataTables->ptMonsterStats[nClass];
		ptMonStats2 = DataTblsGetMonStats2(sgptDataTables->ptMonsterStats[nClass].MonStatsEx);
	}
	if (!ptMonStats2)
		return NULL;
	if (!ptMonStats)
		return NULL;
	ptUnit = UnitAlloc(NULL, UNIT_MONSTER);
	ptCreated = ptUnit;
	if (dwClientMade && ptUnit)
		ptUnit->dwFlags0 |= CUNITFLAG_400000 | CUNITFLAG_CLIENTID;
	nX = ptArgs->dwX;
	nY = ptArgs->dwY;
	ptUnit->eType = UNIT_MONSTER;
	ptUnit->dwClassId = ptArgs->dwClassId;
	ptUnit->dwId = ptArgs->dwId;
	ptUnit->ptMemPool = 0;
	ptUnit->field_f4 = 0;
	hRoom = UnitFindRoom(nX, nY);
	SeedInit(&ptUnit->tSeed);
	if (hRoom)
		ptUnit->dwInitSeed = ClientSeedNext(&(hRoom)->tSeed);
	SeedSet(&ptUnit->tSeed, ptUnit->dwInitSeed);
	MonsterInitData(ptUnit, 0);
	MonsterSetTypeFlag(ptUnit, (WORD)ptArgs->dwFlags, TRUE);
	if (MonsterTestTypeFlag(ptUnit, MONTYPE_SUPERUNIQUE))
		MonsterSetSuperUnique(ptUnit, wSuperUnique);
	MonsterSetOwnerId(ptUnit, ptArgs->dwPlayerId);
	MonsterSetName(ptUnit, StrGetStringByIndex(ptMonStats->NameStr));
	if (pbMods)
	{
		MonsterSetNameSeed(ptUnit, wNameSeed);
		pbTo = MonsterGetUniqueMods(ptUnit);
		for (i = 0; i < 9; i++)
			*pbTo++ = *pbMods++;
	}
	if (pbComponents)
	{
		pbTo = MonsterGetComponents(ptUnit);
		if (pbTo)
			memcpy(pbTo, pbComponents, 16);
	}
	MonsterCreate(ptUnit, hRoom, nX, nY, nClass, ptArgs->dwMode);
	PathSetStopDistance(ptUnit->ptPath, ptMonStats2->MeleeRng);
	UnitInitGFX(ptUnit);
	UnitAddClassOverlay(ptUnit, nClass);
	nShift = 2;
	if (ptMonStats->TransLvl < 8)
		nShift = ptMonStats->TransLvl + 2;
	if (MonsterIsUnique(ptUnit) && !MonStats2TestFlag(nClass, MONSTATS2TXT_FLAG_noUniqueShift))
		nShift = PalShiftRollUnique(ptUnit, wNameSeed);
	ptShift = MonStatsGetMonStats2(nClass);
	if (ptShift && ptShift->Utrans[GameGetDifficulty()])
	{
		nShift = ptShift->Utrans[GameGetDifficulty()];
		if (nShift == 255)
			nShift = !RosterPetsTestHostileToPlayer(ptUnit);
	}
	if (MonsterTestTypeFlag(ptUnit, MONTYPE_SUPERUNIQUE))
	{
		ptSuperUnique = (PTSUPERUNIQUESTXT)MonsterTblsGetSuperUnique((short)MonsterGetSuperUnique(ptUnit));
		if (ptSuperUnique->Utrans[GameGetDifficulty()])
			nShift = ptSuperUnique->Utrans[GameGetDifficulty()];
	}
	if (nShift >= 30)
		nShift = 2;
	GfxInfoSetFirstShift(ptUnit->uGfx.hGFX, nShift);
	GfxInfoSetShift(ptUnit->uGfx.hGFX, nShift);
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
	if (MonsterGetHirelingKind(ptCreated))
		INVENTORYCreate(NULL, ptCreated);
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
		return UnitCreateMonster(&tArgs, NULL, NULL, 0, 0, 1);
	}
	ptUnit = UnitAlloc(NULL, eTOU);
	if (!ptUnit)
		return NULL;
	ptUnit->dwFlags0 |= CUNITFLAG_400000 | CUNITFLAG_CLIENTID;
	return UnitInit(ptUnit, sgdwLastClientId, dwClass, nX, nY, eTOU, dwItemMode, 0);
}

void __fastcall UnitAdjustRoomPlayerUnits(UNIT *ptUnit, BYTE bOld, BYTE bBNew)
{
	int bOldI = bOld; int bNew = bBNew; GAMEROOM *hRoom;

	if (UnitGetType(ptUnit) == UNIT_MONSTER && bOldI != bNew)
	{
		hRoom = UnitGetPathRoom(ptUnit);
		if (hRoom)
		{
			if (bNew == 2)
				DungeonRoomIncPlayerUnits(hRoom);
			else if (bOldI == 2)
				DungeonRoomDecPlayerUnits(hRoom);
			PathResetCollisionPattern(ptUnit);
		}
	}
}

void __fastcall UnitCreateRoomPresets(GAMEROOM *ptRoom)
{
	GAMERECT atRect[2];
	PRESETUNIT *ptPreset;

	for (ptPreset = DungeonRoomGetPresetUnits(ptRoom); ptPreset; ptPreset = ptPreset->ptNext)
	{
		if ((BYTE)ptPreset->dwFlags & 1)
		{
			DungeonRoomCopyRects(ptRoom, atRect);
			UnitCreateWithClientId(ptPreset->nClassId, ptPreset->nX + atRect[0].nX, ptPreset->nY + atRect[0].nY, ptPreset->nUnitType, ptPreset->nMode);
		}
	}
}

static void __fastcall UnitDestroy(UNIT *ptUnit)
{
	void *dwLight;

	UnitDestroyLight(ptUnit);
	dwLight = SkillsExchangeSelected(ptUnit, 0);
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
		ITEMSFreeItemData(0, ptUnit);
		UnitFreeAuxBlock(ptUnit);
		break;
	case UNIT_OBJECT:
		if (ptUnit->ptChatNode)
		{
			UITextFreeChatNode(ptUnit->ptChatNode);
			ptUnit->ptChatNode = 0;
		}
		ObjectDestroy(ptUnit);
		UnitFreeAuxBlock(ptUnit);
		UnitSndRemoveInstances(ptUnit, 1);
		break;
	case UNIT_MISSILE:
		MissileDestroyUnit(ptUnit);
		break;
	case UNIT_ROOMTILE:
		if (ghAct)
			UnitRoomRemoveUnit(ptUnit);
		UnitFreeAuxBlock(ptUnit);
		break;
	}
	UnitEventFreeAll(ptUnit);
	SCmdFreeUnitPackets(ptUnit);
	if (ptUnit == sgptControlUnit)
	{
		if (sgptControlUnit)
			UIShutdownPanelFiles();
		sgptControlUnit = NULL;
	}
	UnitFree(ptUnit);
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
				UnitDestroy(ptUnit);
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
				UnitDestroy(ptUnit);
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

	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = pptRow[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
			pfnUnitFunction(ptUnit);
		}
	}
}

static void __fastcall UnitNothing(UNIT *ptUnit)
{
}

UNIT * __fastcall UnitGetControlUnit(void)
{
	return sgptControlUnit;
}

static void __fastcall UnitClearStatsBitmap(UNIT *ptUnit)
{
	StatsUnitClearFieldEc(ptUnit);
}

void __fastcall UnitChangeControlUnit(UNIT *ptUnit)
{
	if (sgptControlUnit)
		UIShutdownPanelFiles();
	if (ptUnit)
	{
		PathSetFacingImmediate(ptUnit->ptPath, 0);
		gbPlayerType = (BYTE)UnitGetClass(ptUnit);
		GameSetStandStillKeyHeld(FALSE);
		UIInitPanelFiles();
	}
	sgptControlUnit = ptUnit;
}

UNIT * __fastcall UnitGetPlayer(void)
{
	return sgptControlUnit;
}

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
#line 1377
	D2ASSERT(hUnit);
	GfxInfoSetFirstShift(hUnit->uGfx.hGFX, dwFirstShift);
}

DWORD __fastcall UnitGetFirstShift(UNIT *hUnit)
{
#line 1386
	D2ASSERT(hUnit);
	return GfxInfoGetFirstShift(hUnit->uGfx.hGFX);
}

void __fastcall UnitSetShift(UNIT *hUnit, DWORD dwShift)
{
#line 1395
	D2ASSERT(hUnit);
	GfxInfoSetShift(hUnit->uGfx.hGFX, dwShift);
}

DWORD __fastcall UnitGetShift(UNIT *hUnit)
{
#line 1404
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
	GAMEROOM *hRoom;

	D2ASSERT(ptUnit->eType == UNIT_ROOMTILE);
	hRoom = UnitGetPathRoom(ptUnit);
	ptWarp = (LVLWARPTXT *)DungeonRoomGetUnitWarpDef(hRoom, ptUnit);
	if (!ptWarp)
		return FALSE;
	nUnitX = ClientUnitGetX(ptUnit);
	nUnitY = ClientUnitGetY(ptUnit);
	DungeonCalcSubtileToScreen(&nUnitX, &nUnitY);
	nLeft = ptWarp->SelectX + nUnitX;
	nTop = ptWarp->SelectY + nUnitY;
	if (nX < nLeft || nY < nTop || nX > ptWarp->SelectDX + nLeft || nY > ptWarp->SelectDY + nTop)
		return FALSE;
	return TRUE;
}

static BOOL __fastcall UnitTestSelectCorpseExplosion(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardB(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseRaise(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardF(ptUnit, 0);
}

static BOOL __fastcall UnitTestSelectCorpseRevive(UNIT *hControlUnit, UNIT *ptUnit)
{
	int nClass;

	if (!ptUnit)
		return FALSE;
	if (!SkillsUnitTestGuardF(ptUnit, 0))
		return FALSE;
	if (!MonsterTestNotUniqueNorSuper(ptUnit))
		return FALSE;
	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return FALSE;
	nClass = MonStatsGetBaseClass(ptUnit->dwClassId);
	if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats && nClass == 78)
		return FALSE;
	return TRUE;
}

static BOOL __fastcall UnitTestSelectCorpsePotion(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardD(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseGrimWard(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardE(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseItem(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardA(ptUnit);
}

BOOL __fastcall UnitTestSelectedUnit(UNIT *ptUnit)
{
	UNIT *ptSelected = SelectFindSelectedUnit();

	if (UnitGetType(ptSelected) == UNIT_OBJECT && ((ObjTblsGetObject(ptSelected->dwClassId))->SubClass & 128))
		return FALSE;
	return SelectFindSelectedUnit() == ptUnit;
}

static __inline BOOL UnitTestSelectForSkills(UNIT *hControlUnit, UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return FALSE;
#line 1672
	if (UnitTestSelectForSkill(hControlUnit, ptUnit, SkillsGetNodeType(UnitGetLeftSkill(hControlUnit), D2_THIS_FILE, __LINE__)))
		return TRUE;
#line 1676
	if (UnitTestSelectForSkill(hControlUnit, ptUnit, SkillsGetNodeType(UnitGetRightSkill(hControlUnit), D2_THIS_FILE, __LINE__)))
		return TRUE;
	return FALSE;
}

static __inline BOOL UnitTestPointOnHitBox(PTMONSTATS2TXT ptMonStats2, int nUnitX, int nUnitY, int nX, int nY)
{
	RECT tRect;
	POINT tPoint;

	tRect.top = ptMonStats2->htTop + nUnitY;
	tRect.left = ptMonStats2->htLeft + nUnitX;
	tRect.right = tRect.left + ptMonStats2->htWidth;
	tRect.bottom = tRect.top + ptMonStats2->htHeight;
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

	nUnitX = ClientUnitGetX(ptUnit);
	nUnitY = ClientUnitGetY(ptUnit);
	DungeonCalcSubtileToScreen(&nUnitX, &nUnitY);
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
	PTMONSTATS2TXT ptMonStats2;
	OBJECTSTXT *ptObjectData;
	DWORD eType;
	int nClass;
	int nMode;
	DWORD nAnimFrame;
	DWORD dwCount;
	BOOL fSelect;
	BOOL fPieces;
	int nCursorX;
	int nUnitX;
	int nUnitY;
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
	if (UnitIsClientMade(ptUnit))
		return FALSE;
	if (!UnitTestSelectEnemy(hControlUnit, ptUnit) && !UnitTestSelectPet(hControlUnit, ptUnit) && !UnitTestSelectAlly(hControlUnit, ptUnit))
		return FALSE;
	fSelect = FALSE;
	if (UnitTestSelectForSkills(hControlUnit, ptUnit))
	{
		if (UnitCanBeSelected(ptUnit) || (UnitGetType(ptUnit) == UNIT_MONSTER && UnitIsDead(ptUnit) && UnitCanBeAttacked(ptUnit)))
			fSelect = TRUE;
	}
	else if (UnitCanBeSelected(ptUnit))
		fSelect = TRUE;
	if (!UnitIsReady(ptUnit))
		return FALSE;
	if (!fSelect)
		return FALSE;
	if (!fExact)
		return TRUE;
#line 1765
	D2ASSERT(ptUnit);
	nMode = UnitGetAnimMode(ptUnit);
	nClass = UnitGetClass(ptUnit);
	eType = UnitGetType(ptUnit);
#line 1771
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClass, &nMode, D2_THIS_FILE, __LINE__);
	ptObjectData = NULL;
	nUnitX = UnitGetScreenX(ptUnit);
	nUnitY = UnitGetScreenY(ptUnit);
	switch (eType)
	{
	case UNIT_MONSTER:
		ptMonStats2 = MonStatsGetMonStats2(nClass);
		if (MONSTATS_TESTFLAG(ptMonStats2, MONSTATS2TXT_FLAG_noGfxHitTest))
			return UnitTestPointOnHitBox(ptMonStats2, nUnitX, nUnitY, nX, nY);
		if (!GfxUnitTestPointOnPicture(ptUnit, nUnitX, nUnitY, nX, nY))
			return FALSE;
		break;
	case UNIT_PLAYER:
		if (!GfxUnitTestPointOnPicture(ptUnit, nUnitX, nUnitY, nX, nY))
			return FALSE;
		break;
	case UNIT_OBJECT:
		ptObjectData = ObjTblsGetObject(nClass);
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
		ptMonStats2 = MonStatsGetMonStats2(nClass);
		if (ptMonStats2 && ptMonStats2->TotalPieces > 1)
			fPieces = TRUE;
		break;
	case UNIT_OBJECT:
#line 1855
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
	UnitGetAnimFrameAndCount(ptUnit, &nAnimFrame, &dwCount);
	tBox.nLeft = 0;
	tBox.nBottom = 0;
	tBox.nRight = 0;
	tBox.nTop = 0;
	if (UnitGetType(ptUnit) == UNIT_PLAYER && ptUnit->dwClassId == 4 && ptUnit->dwMode == 18)
		return TRUE;
	if (fPieces)
	{
		for (dwPiece = 0; dwPiece < 16; dwPiece++)
		{
			if (UnitFindComponentBox(ptUnit, nMode, dwPiece, nAnimFrame, &tBox, fPieces) && GFXUTILUnitTestComponentSelect(ptUnit, dwPiece) && nX >= tBox.nLeft && nX <= tBox.nRight && nY >= tBox.nTop && nY <= tBox.nBottom)
				return TRUE;
		}
		return FALSE;
	}
	if (!UnitFindComponentBox(ptUnit, nMode, 1, nAnimFrame, &tBox, FALSE))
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
		if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, UnitGetPathFlagByte(ptUnit), nAnimFrame, &dwOut, (BYTE)dwComponent, 0xFFFFFFFF))
			return FALSE;
		if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
			return FALSE;
		hCel = tCelContext.hCel;
		if (!hCel)
			return FALSE;
#line 1501
		D2ASSERT((UINT)nAnimFrame <= tCelContext.dwCelsPerDirection);
		ptBox->nLeft = D2CMPCelGetOffsetX(hCel) + UnitGetScreenX(ptUnit) - 12;
		ptBox->nRight = D2CMPCelGetWidth(hCel) + ptBox->nLeft + 24;
		nOffsetY = D2CMPCelGetOffsetY(hCel);
		ptBox->nBottom = nOffsetY + UnitGetScreenY(ptUnit) + 12;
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

static BOOL __fastcall UnitTestSelectForSkill(UNIT *hControlUnit, UNIT *ptUnit, int nSkill)
{
	PTSKILLSTXT ptSkillsTxt = DataTblsGetSkills(nSkill);

	if (ptSkillsTxt && ptSkillsTxt->SelectProc > 0 && ptSkillsTxt->SelectProc < sgnSelect && sgapfnSelect[ptSkillsTxt->SelectProc](hControlUnit, ptUnit))
		return TRUE;
	return FALSE;
}

BOOL __fastcall UnitIsPlayerOrMonster(UNIT *ptUnit)
{
#line 1937
	D2ASSERT(ptUnit);
	if (UnitGetType(ptUnit) == UNIT_PLAYER || UnitGetType(ptUnit) == UNIT_MONSTER)
		return TRUE;
	return FALSE;
}

void __fastcall UnitSetTargetFromId(UNIT *ptUnit, DWORD eTOU, DWORD dwId)
{
	UnitSetTarget(ptUnit, UnitGetFromId(dwId, eTOU));
}

void __fastcall UnitTurnToFollowed(UNIT *ptUnit, DWORD dwImmediate)
{
	UNIT *ptTarget = UnitFindPathTarget(ptUnit);
	PATH *hPath;

	if (ptTarget && ptTarget != ptUnit)
	{
		hPath = ptUnit->ptPath;
#line 2016
		D2ASSERT(hPath != NULL);
		PathTurnToSquare(hPath, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), dwImmediate);
	}
}

void __fastcall UnitSetModeFacingControlUnit(UNIT *ptUnit)
{
	UNIT *hControlUnit = sgptControlUnit;
	PATH *hPath = ptUnit->ptPath;

#line 2033
	D2ASSERT(hPath != NULL);
	UnitSetMode(ptUnit, 1);
	PathTurnToSquare(hPath, ClientUnitGetX(hControlUnit), ClientUnitGetY(hControlUnit), 0);
}

void __fastcall UnitTurnControlUnitToUnit(UNIT *ptUnit)
{
	UNIT *hControlUnit = sgptControlUnit;
	PATH *hPath;

	if (hControlUnit && (hControlUnit->dwMode == 1 || hControlUnit->dwMode == 5))
	{
		hPath = hControlUnit->ptPath;
#line 2048
		D2ASSERT(hPath != NULL);
		PathTurnToSquare(hPath, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0);
	}
}

static __inline BOOL UnitTestSequenceForClick(UNIT *ptUnit)
{
	SKILL *hSkill = UnitGetSkillThirdCached(ptUnit);
	struct SKILLSTXT *ptSkillsTxt;

	if (!hSkill)
		return TRUE;
	ptSkillsTxt = (struct SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	if (!ptSkillsTxt)
		return FALSE;
	if (ptSkillsTxt->anim != 18)
		return TRUE;
	if (ptSkillsTxt->seqinput == 0)
		return FALSE;
	if (ptSkillsTxt->seqinput == 255)
		return FALSE;
	if (((int)ptUnit->nSeqPos >> 8) >= ptSkillsTxt->seqinput)
		return TRUE;
	return FALSE;
}

BOOL __fastcall UnitTestPlayerModeForClick(UNIT *ptUnit, SKILL *hSkill)
{
	if (INVENTORYGetCursorItem(ptUnit->ptInventory))
		return FALSE;
	if (ptUnit->eType != UNIT_PLAYER)
		return FALSE;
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
		return FALSE;
	case 18:
		return UnitTestSequenceForClick(ptUnit);
	case 13:
		if (ptUnit->dwClassId == 3)
			return FALSE;
		break;
	case 14:
		if (ptUnit->dwClassId == 6)
			return FALSE;
		break;
	case 15:
	case 16:
		if (ptUnit->dwClassId == 4 || ptUnit->dwClassId == 6 || ptUnit->dwClassId == 5)
			return FALSE;
		break;
	}
	return TRUE;
}

GAMEROOM *__fastcall UnitGetControlRoom(void)
{
	if (sgptControlUnit)
		return UnitGetPathRoom(sgptControlUnit);
	return 0;
}

void __fastcall UnitUpdateObjects(void)
{
	UNIT **pptRow;
	UNIT *ptUnit;
	UNIT *ptNext;
	DWORD dwValue;
	int i;

	dwValue = EnvGetCycleValue(ghAct, NULL);
	if (dwValue == sgdwEnvCycleValue)
		return;
	sgdwEnvCycleValue = dwValue;
	pptRow = CUnitRow(sgaptUnit, UNIT_OBJECT);
	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = pptRow[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
#line 2186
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
			D2ASSERT(ptUnit->eType == UNIT_OBJECT);
			ObjectUpdateEnvEffect(ptUnit, 0);
		}
	}
}

UNITPACKETS * __fastcall UnitGetPackets(UNIT *ptUnit)
{
#line 2211
	D2ASSERT(ptUnit);
	return (UNITPACKETS *)ptUnit->dwUnitPackets;
}

void __fastcall UnitSetPackets(UNIT *ptUnit, UNITPACKETS *ptPacket)
{
#line 2221
	D2ASSERT(ptUnit);
	ptUnit->dwUnitPackets = (DWORD)ptPacket;
}

void __fastcall UnitSetAlive(UNIT *ptUnit)
{
	ptUnit->dwFlags0 &= ~CUNITFLAG_DEAD;
	if (ptUnit->eType == UNIT_MONSTER && !MonStats2TestFlag(ptUnit->dwClassId, MONSTATS2TXT_FLAG_isAtt))
		return;
	ptUnit->dwFlags0 |= CUNITFLAG_04;
}
void __fastcall UnitSetDead(UNIT *ptUnit)
{
	if (!ptUnit)
		return;
	ptUnit->dwFlags0 |= CUNITFLAG_DEAD;
}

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
	DWORD dwMode;
	BYTE bDrawUnder;

	if (!ptUnit)
		return FALSE;
	dwMode = ptUnit->dwMode;
	switch (ptUnit->eType)
	{
	case UNIT_OBJECT:
		bDrawUnder = (ObjTblsGetObject(UnitGetClass(ptUnit)))->DrawUnder;
		if (bDrawUnder & 2)
			return TRUE;
		if (dwMode == 2 && (bDrawUnder & 1))
			return TRUE;
		break;
	case UNIT_ITEM:
		return dwMode == 3;
	case UNIT_MONSTER:
		if (!MonStats2TestFlag(UnitGetClass(ptUnit), MONSTATS2TXT_FLAG_unflatDead) && dwMode == 12)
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
#line 2372
	D2ASSERT(hPath);
	return PathGetTarget(hPath);
}

void __fastcall UnitDestroyLight(UNIT *ptUnit)
{
	if (ptUnit->field_84)
	{
		DLightMapDestroyLight((LIGHT *)ptUnit->field_84);
		ptUnit->field_84 = 0;
	}
}

void __fastcall UnitWalkPlayers(PFNCUNIT pfnUnitFunction)
{
#line 2399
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
#line 2410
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
#line 2421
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

const Unicode * __fastcall UnitGetWarpLevelName(GAMEROOM *ptRoom, UNIT *ptUnit)
{
	DWORD dwLevel;
	DWORD dwClass;

	dwClass = UnitGetClass(ptUnit);
	dwLevel = DungeonRoomGetVisLevel(ptRoom, dwClass);
	if (dwLevel)
		return (LvlTblsGetLevelData(dwLevel))->wszLevelWarp;
	return NULL;
}

const Unicode * __fastcall UnitGetName(UNIT *ptUnit)
{
	GAMEROOM **pptNear;
	int nNumNear;
	OBJECTUNITDATA *ptData;
	OBJECTSTXT *ptObject;
	GAMEROOM *ptRoom;
	UNIT *ptTile;
	const Unicode *pwszName;
	DWORD dwString;
	DWORD i;

#line 2459
	D2ASSERT(ptUnit);
	{
		switch (ptUnit->eType)
		{
		case UNIT_OBJECT:
			ptObject = (OBJECTSTXT *)((OBJECTUNITDATA *)ptUnit->pTypeData)->ptClassInfo;
			if (ptObject->OpenWarp && ptUnit->dwMode == 2)
			{
				ptRoom = UnitGetPathRoom(ptUnit);
				for (ptTile = ptRoom->ptUnitFirst; ptTile; ptTile = ptTile->ptRoomNext)
				{
					if (ptTile->eType == UNIT_ROOMTILE)
						break;
				}
				if (ptTile)
					return UnitGetWarpLevelName(ptRoom, ptTile);
				DungeonRoomGetNear(ptRoom, &pptNear, &nNumNear);
				for (i = 0; i < nNumNear; i++)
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
			ptData = (OBJECTUNITDATA *)ptUnit->pTypeData;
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
				return StrGetStringByIndex(dwString);
			}
			if (UnitTestObjectSubclassBitZero(ptUnit))
				return StrGetStringByIndex((WORD)(((OBJECTUNITDATA *)ptUnit->pTypeData)->field_04 + 10809));
			ptData = (OBJECTUNITDATA *)ptUnit->pTypeData;
			ptObject = (OBJECTSTXT *)ptData->ptClassInfo;
			if (ptObject->Lockable && (ptData->field_04 & 128))
				return StrGetStringByIndex(3262);
			return ptObject->wszName;
		case UNIT_MONSTER:
			pwszName = MonsterData(ptUnit) == NULL ? NULL : MonsterData(ptUnit)->pwszName;
			if (!Unicode::strlen(pwszName))
				return StrGetStringByIndex(DataTblsGetMonStats(ptUnit->dwClassId)->NameStr);
			return pwszName;
		case UNIT_ITEM:
			return StrGetStringByIndex((ItemTblsGetItemStats(ptUnit->dwClassId))->namestr);
		case UNIT_PLAYER:
		case UNIT_MISSILE:
		case UNIT_ROOMTILE:
			return NULL;
		}
		return NULL; }
}

BOOL __fastcall UnitUpdateDrawColorCount(UNIT *ptUnit)
{
#line 2583
	D2ASSERT(ptUnit);
	if (!ptUnit->dwDrawColorCount)
		return FALSE;
	ptUnit->dwDrawColorCount--;
	return !StatsGetState(ptUnit, 143);
}

void __fastcall UnitSetDrawColorCount(UNIT *ptUnit)
{
#line 2610
	D2ASSERT(ptUnit);
	ptUnit->dwDrawColorCount = 3;
}

/* STAND-IN: dead function: in the image until 1.06b, without a caller in 1.14d at the same place (line gap 2610 - 2632 equal, its own assert 2621 between them) */
DWORD __fastcall UnitGetLightRadius(UNIT *ptUnit)
{
#line 2621
	D2ASSERT(ptUnit);
	return ptUnit->field_88;
}

void __fastcall UnitSetLightRadius(UNIT *ptUnit, DWORD dwValue)
{
#line 2632
	D2ASSERT(ptUnit);
	ptUnit->field_88 = dwValue;
}

static __inline BOOL UnitCarriesItem(UNIT *hUnit, UNIT *ptItem, UNIT *ptUnit)
{
	UNIT *hItem;
	UNIT *hNode;

	if (hUnit == ptUnit)
		return FALSE;
	if (ptUnit->ptInventory)
	{
		for (hNode = INVENTORYGetCategoryListHead(ptUnit->ptInventory); hNode; hNode = INVENTORYNodeGetNext(hNode))
		{
			hItem = INVENTORYNodeGetKeyA(hNode);
#line 2649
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
	INVENTORY *hInventory;
	UNIT *hNode;
	UNIT *hNext;
	UNIT *ptItem;
	UNIT *hRemovedItem;
	BOOL fDestroy;

#line 2686
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = INVENTORYNodeGetNext(hNode);
		ptItem = UnitGetFromId(INVENTORYNodeGetItemId(hNode), UNIT_ITEM);
		if (!ptItem)
			continue;
		fDestroy = TRUE;
		if (fKeepHeld)
			fDestroy = !UnitItemIsHeld(hUnit, ptItem);
		if (fDestroy)
		{
			ItemRemoveStatsFromUnit(ptItem, hUnit, 0, 0);
			hRemovedItem = INVENTORYRemoveItem(hInventory, ptItem);
#line 2704
			D2ASSERT(hRemovedItem);
			UnitDestroyById(ptItem->dwId, ptItem->eType);
		}
		else
		{
			hRemovedItem = INVENTORYRemoveItem(hInventory, ptItem);
#line 2708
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
	DWORD eType = UnitGetType(hControlUnit);
	DWORD dwId = UnitGetId(hControlUnit);
	DWORD eUnitType = UnitGetType(ptUnit);
	DWORD dwUnitId = UnitGetId(ptUnit);
	DWORD dwOwner;

	if (DungeonRoomIsTown(UnitGetPathRoom(hControlUnit)))
	{
		if (UnitGetType(ptUnit) == UNIT_PLAYER && UnitIsDead(ptUnit) && !RosterTestSelfOrLootAllowed(dwId, ptUnit->dwId))
			return FALSE;
		if (UnitGetType(hControlUnit) == UNIT_PLAYER && UnitGetType(ptUnit) == UNIT_MONSTER && RosterPetsGetOwnerId(ptUnit->dwId) != 0xFFFFFFFF && !UnitTestSelectPet(hControlUnit, ptUnit))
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
		if (UnitIsLinked(hControlUnit) && ptUnit->dwLinkedUnitType == UNIT_PLAYER)
		{
			eType = UNIT_PLAYER;
			dwId = hControlUnit->dwLinkedUnitId;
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
		if (UnitIsLinked(ptUnit) && ptUnit->dwLinkedUnitType == UNIT_PLAYER)
		{
			dwUnitId = ptUnit->dwLinkedUnitId;
			eUnitType = UNIT_PLAYER;
		}
	}
	if (eType == eUnitType && dwId == dwUnitId)
		return FALSE;
	if (eType == UNIT_PLAYER && eUnitType == UNIT_PLAYER)
	{
		if (UnitGetType(ptUnit) == UNIT_PLAYER && UnitIsDead(ptUnit) && RosterTestSelfOrLootAllowed(dwId, ptUnit->dwId))
			return TRUE;
		return PlayerListGetFlagsMasked(dwId, dwUnitId, 8);
	}
	if (eUnitType == UNIT_MONSTER)
	{
		if (MonStats2TestFlag(UnitGetClass(ptUnit), MONSTATS2TXT_FLAG_alSel))
			return TRUE;
		if (MonStats2TestFlag(UnitGetClass(ptUnit), MONSTATS2TXT_FLAG_noSel))
			return FALSE;
	}
	if (eType == UNIT_PLAYER && (eUnitType == UNIT_ITEM || eUnitType == UNIT_OBJECT))
		return TRUE;
	return !StatsUnitsTestSameAlignment(hControlUnit, ptUnit);
}

BOOL __fastcall UnitTestSelectPet(UNIT *hControlUnit, UNIT *ptUnit)
{
	SKILL *hSkill;
	DWORD dwOwnerId;
	PTSKILLSTXT ptSkillsTxt;
	BOOL fTarget = FALSE;

	if (!hControlUnit || !ptUnit)
		return FALSE;
	if (UnitGetType(hControlUnit) != UNIT_PLAYER && UnitGetType(ptUnit) != UNIT_MONSTER)
		return FALSE;
	hSkill = UnitGetLeftSkill(hControlUnit);
#line 2888
	if (hSkill && (ptSkillsTxt = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__))) != NULL && (ptSkillsTxt->abFlags[SKILLSTXT_FLAG_TargetPet >> 3] & gdwBitMasks[SKILLSTXT_FLAG_TargetPet & 7]))
		fTarget = TRUE;
	hSkill = UnitGetRightSkill(hControlUnit);
#line 2899
	if (!(hSkill && (ptSkillsTxt = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__))) != NULL && (ptSkillsTxt->abFlags[SKILLSTXT_FLAG_TargetPet >> 3] & gdwBitMasks[SKILLSTXT_FLAG_TargetPet & 7])) && !fTarget)
		return FALSE;
	dwOwnerId = RosterPetsGetOwnerId(UnitGetId(ptUnit));
	return dwOwnerId == UnitGetId(hControlUnit);
}

BOOL __fastcall UnitTestSelectAlly(UNIT *hControlUnit, UNIT *ptUnit)
{
	SKILL *hSkill;
	DWORD dwUnitId;
	PTSKILLSTXT ptSkillsTxt;
	BOOL fTarget = FALSE;

	if (!hControlUnit || !ptUnit)
		return FALSE;
	if (UnitGetType(hControlUnit) != UNIT_PLAYER && ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	hSkill = UnitGetLeftSkill(hControlUnit);
#line 2941
	if (hSkill && (ptSkillsTxt = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__))) != NULL && (ptSkillsTxt->abFlags[SKILLSTXT_FLAG_TargetAlly >> 3] & gdwBitMasks[SKILLSTXT_FLAG_TargetAlly & 7]))
		fTarget = TRUE;
	hSkill = UnitGetRightSkill(hControlUnit);
#line 2950
	if (!(hSkill && (ptSkillsTxt = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__))) != NULL && (ptSkillsTxt->abFlags[SKILLSTXT_FLAG_TargetAlly >> 3] & gdwBitMasks[SKILLSTXT_FLAG_TargetAlly & 7])) && !fTarget)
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
	GAMEROOM *hRoom;
	SKILL *hSkill;
	SKILL *hServerSkill;
	DWORD dwFlags;
	DWORD dwMode;
	DWORD dwServerMode;
	DWORD dwX;
	DWORD dwY;
	DWORD eType;
	DWORD dwId;

#line 2984
	D2ASSERT(gnGameType == GT_SINGLE_PLAYER);
	eType = UnitGetType(ptUnit);
	dwId = UnitGetId(ptUnit);
	ptServerUnit = DebugFindUnit(eType, dwId);
	if (!ptServerUnit)
		return;
	ptServerPath = ptServerUnit->ptPath;
	ptPath = ptUnit->ptPath;
	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return;
	dwX = ptServerPath->tGameCoord.dwX >> 16;
	dwY = ptServerPath->tGameCoord.dwY >> 16;
	if (dwX != ptPath->tGameCoord.dwX >> 16 || dwY != ptPath->tGameCoord.dwY >> 16)
	{
		if (!RoomFindAt(hRoom, dwX, dwY))
			return;
		StepPlaceUnit(ptPath, ptUnit, hRoom, dwX, dwY);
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
	ptPath->tStepVector.nX = ptServerPath->tStepVector.nX;
	ptPath->tStepVector.nY = ptServerPath->tStepVector.nY;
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
	PathSetMoving(ptPath, PathTestMoving(ptServerPath));
	dwMode = UnitGetMode(ptUnit);
	dwServerMode = UnitGetMode(ptServerUnit);
	if (dwMode != dwServerMode)
	{
		switch (UnitGetType(ptUnit))
		{
		case UNIT_MONSTER:
			switch (UnitGetMode(ptServerUnit))
			{
			case 15:
				switch (dwMode)
				{
				case 1:
					UnitSetMode(ptUnit, 15);
				}
				break;
			case 2:
				switch (dwMode)
				{
				case 1:
					UnitSetMode(ptUnit, 2);
				}
				break;
			case 1:
				switch (dwMode)
				{
				case 2:
				case 15:
					UnitSetMode(ptUnit, 1);
				}
				break;
			}
			break;
		case UNIT_PLAYER:
			switch (UnitGetMode(ptServerUnit))
			{
			case 2:
			case 6:
				switch (dwMode)
				{
				case 1:
				case 5:
					if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
						UnitSetMode(ptUnit, 6);
					else
						UnitSetMode(ptUnit, 2);
				}
				break;
			case 3:
				switch (dwMode)
				{
				case 1:
				case 3:
				case 5:
					UnitSetMode(ptUnit, 3);
				}
				break;
			case 1:
			case 5:
				switch (dwMode)
				{
				case 2:
				case 3:
				case 6:
					if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
						UnitSetMode(ptUnit, 5);
					else
						UnitSetMode(ptUnit, 1);
				}
				break;
			case 18:
				break;
			default:
				if (dwMode != 19)
				{
					hSkill = UnitGetSkillThirdCached(ptUnit);
					hServerSkill = UnitGetSkillThirdCached(ptServerUnit);
					if (!hSkill)
						break;
					if (hServerSkill && (SkillsGetNodeFlags(hServerSkill) & 1) && !(SkillsGetNodeFlags(hServerSkill) & 2))
						break;
					dwFlags = SkillsGetNodeFlags(hSkill);
					if (!(dwFlags & 1))
						break;
					SkillsSetNodeFlags(hSkill, dwFlags | 2);
					break;
				}
				UnitSetMode(ptUnit, dwServerMode);
			}
			break;
		}
	}
	PathUnitSetPeriodicRecalc(ptUnit, 0);
}
