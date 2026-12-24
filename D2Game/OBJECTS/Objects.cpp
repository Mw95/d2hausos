/* The statement logic of the functions that set up shrines and chests, ObjectInitUnit, ObjectSpawnFiltered, ObjectRunTheme, ObjectCountRoom, ObjectInitSpawnGroup, ObjectFreeLinks and the placing steps of the populate functions and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\OBJECTS\\Objects.cpp"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../ITEMS/Items.h"
#include "Objects.h"
#include "objrgn.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q4.h"
#include "../QUESTS/a1q5.h"
#include "../QUESTS/a2q3.h"
#include "../QUESTS/a2q4.h"
#include "../QUESTS/a2q6.h"
#include "../QUESTS/a3q0.h"
#include "../QUESTS/a3q1.h"
#include "../QUESTS/a3q3.h"
#include "../QUESTS/a3q5.h"
#include "../QUESTS/a3q6.h"
#include "../QUESTS/a3q7.h"
#include "../QUESTS/a4q3.h"
#include "../QUESTS/a5q1.h"
#include "../QUESTS/a5q2.h"
#include "../QUESTS/a5q3.h"
#include "../QUESTS/a5q5.h"
#include "../QUESTS/a5q6.h"
#include "../UNIT/SUnit.h"
#include "../QUESTS/a4q2.h"
#include "../MONSTER/MonsterSpawn.h"
#define NUM_OBJECTMODES		8
#define NUM_OBJECTS			573
#define NUM_LEVEL_IDS		133
#define NUM_OBJECT_BUCKETS	128
#define OBJ_RAND(ptSeed, n)	GameRoll((D2SEED *)(ptSeed), n)

typedef struct OBJPOINT OBJPOINT;
typedef struct OBJCLUSTER OBJCLUSTER;
typedef struct OBJTHEME OBJTHEME;

struct OBJPOINT
{
 	int			nX;
 	int			nY;
};
struct OBJCLUSTER
{
 	const OBJPOINT	*ptPoints;
 	int			nPoints;
};

typedef void (__fastcall *PTOBJECTINIT)(OBJINIT *ptInit);
typedef UNIT * (__fastcall *PTOBJECTADDTOGAME)(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance);
typedef UNIT * (__fastcall *PFNOBJECTPRESET)(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwArg);
typedef BOOL (__fastcall *PFNOBJTHEME)(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect);
typedef BYTE (__fastcall *PFNOBJFILTER)(GAME *ptGame, int nLevelId, int nX, int nY);
struct OBJTHEME
{
 	BOOL		fEnabled;
 	PFNOBJTHEME	pfnTheme;
};

static int sganDirX[8] = { -1, 0, 1, -1, 1, -1, 0, 1 };
static int sganDirY[8] = { -1, -1, -1, 0, 0, 1, 1, 1 };

void __fastcall ObjectInitTownEvent(OBJINIT *ptInit);
void __fastcall ObjectInitGoldPile(OBJINIT *ptInit);
void __fastcall ObjectInitShrine(OBJINIT *ptInit);
void __fastcall ObjectInitModeEvent(OBJINIT *ptInit);
void __fastcall ObjectInitWell(OBJINIT *ptInit);
void __fastcall ObjectInitFloorTrap(OBJINIT *ptInit);
void __fastcall ObjectInitChestLevel(OBJINIT *ptInit);
void __fastcall ObjectInitChestRare(OBJINIT *ptInit);
void __fastcall ObjectInitChest(OBJINIT *ptInit);
void __fastcall ObjectInitChestFlagged(OBJINIT *ptInit);
void __fastcall ObjectInitRandomEvent(OBJINIT *ptInit);
void __fastcall ObjectInitVileDogAfterglow(OBJINIT *ptInit);
void __fastcall ObjectInitTargetLevel(OBJINIT *ptInit);
void __fastcall ObjectInitOpened(OBJINIT *ptInit);
void __fastcall ObjectInitOperating(OBJINIT *ptInit);
void __fastcall ObjectInitSkeletonSpawn(OBJINIT *ptInit);
void __fastcall ObjectInitOperatingRandom(OBJINIT *ptInit);
static void __fastcall ObjectInitNone(OBJINIT *ptInit);
void __fastcall ObjectInitTownLevel(OBJINIT *ptInit);
void __fastcall ObjectInitTrappedSoul(OBJINIT *ptInit);
void __fastcall ObjectInitSpawnGroup(OBJINIT *ptInit);
UNIT *__fastcall ObjectPopulateCluster(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance);
UNIT *__fastcall ObjectPopulateCorpses(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance);
UNIT *__fastcall ObjectPopulateScatter(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance);
UNIT *__fastcall ObjectPopulateOne(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance);
UNIT *__fastcall ObjectPopulateScatterExtra(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance);
UNIT *__fastcall ObjectPopulateFiltered(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance);
UNIT *__fastcall ObjectPopulateOriented(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance);
UNIT *__fastcall ObjectPopulateStacks(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance);
UNIT *__fastcall ObjectPopulateGrouped(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance);
BOOL __fastcall ObjectThemeFill(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect);
BOOL __fastcall ObjectThemeItems(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect);
BOOL __fastcall ObjectThemeArmorStands(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect);
BOOL __fastcall ObjectThemeWeaponRacks(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect);

#define NUM_INIT_FUNCTIONS	80
static PTOBJECTINIT sgInitTable[NUM_INIT_FUNCTIONS] =
{
	NULL,
	ObjectInitShrine,
	ObjectInitChestLevel,
	ObjectInitChest,
	A1Q5ObjInit,
	ObjectInitNone,
	A1Q4StoneInit,
	QuestsInitGibbet,
	ObjectInitOpened,
	A1Q4TreeObjInit,
	ObjectInitTownEvent,
	ObjectInitTownLevel,
	ObjectInitTargetLevel,
	A1Q4AttachObjInit,
	ObjectInitOperating,
	QuestsInitMalus,
	ObjectInitWell,
	ObjectRgnInitObject,
	QuestsInitJerhynMonster,
	QuestsInitJerhynNpc,
	QuestsInitTaintedSunAltar,
	A2Q6InitOrifice,
	ObjectInitModeEvent,
	QuestsInitLamTome,
	ObjectInitFloorTrap,
	A3Q3InitGidbinnDecoy,
	ObjectInitSkeletonSpawn,
	ObjectInitChestRare,
	ObjectInitGoldPile,
	A2Q4ObjInitLevel,
	A2Q4ObjInitCreated,
	A2Q2InitCube,
	A2Q2InitScroll,
	A2Q2InitStaff,
	ObjectInitOperatingRandom,
	NULL,
	NULL,
	A2Q6InitRecordedObject,
	A2Q6InitTyraelDoor,
	A3Q3InitGidbinnAltar,
	NULL,
	A3Q2InitSewerStairs,
	A3Q2InitSewerLever,
	A3Q7InitDarkWandererStart,
	A3Q6InitHellgate,
	A3Q6InitMephistoBridge,
	ObjectInitSpawnGroup,
	A1Q5AddObject,
	A4Q3InitObjectMode,
	A3Q0ObjInit,
	A3Q1ObjInit,
	ObjectInitTrappedSoul,
	A3Q6InitNatalyaStart,
	A3Q5InitStairs,
	A1Q4NpcObjInit,
	A4Q3InitObject,
	A4Q3InitSeal,
	ObjectInitChestFlagged,
	ObjectInitRandomEvent,
	ObjectInitVileDogAfterglow,
	A3Q5InitCompellingOrb,
	A1Q4EventObjInit,
	A5Q2ObjInitPrison,
	A5Q5ObjInitStatueB,
	A5Q5ObjInitStatueC,
	A5Q5ObjInitStatueA,
	A5Q3ObjInitTownSpot,
	A5Q3ObjInitEntrance,
	A5Q3ObjInitNpc,
	A5Q3ObjInitMonster,
	A5Q1ObjInitGreeting,
	A5Q1ObjInitNpc,
	A5Q5ObjInitAltar,
	A5Q5ObjInitDoor,
	A5Q3ObjInitFrozenNpc,
	A5Q6ObjInitPortal,
	A5Q5ObjInitGate,
	A5Q6ObjInitLastPortal,
	A4Q3ObjInitAct5Portal,
	A5Q6ObjInitZoo,
};

static PTOBJECTADDTOGAME sgPopulateTable[10] =
{
	NULL,
	ObjectPopulateCluster,
	ObjectPopulateOriented,
	ObjectPopulateScatter,
	ObjectPopulateStacks,
	ObjectPopulateGrouped,
	ObjectPopulateScatterExtra,
	ObjectPopulateCorpses,
	ObjectPopulateFiltered,
	ObjectPopulateOne,
};
static BYTE sgbMaxGore = 2;

static void __fastcall ObjectThemeRow(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect, int nRow);

struct UNIQUESHRINE
{
	DWORD		dwClass;
	int			nMin;
	int			nMax;
};
static const struct UNIQUESHRINE sgatUniqueShrines[6] =
{
	{ 136, 2, 6 }, { 136, 7, 7 }, { 136, 8, 11 }, { 136, 12, 12 }, { 136, 1, 5 }, { 136, 14, 14 },
};
extern const int gnObjectChoices = 13;
extern const int gnObjectChoicesAct2Level74 = 4;
extern const int gnObjectChoicesAct2 = 2;
extern const int gnObjectChoicesAct3Level83 = 4;
extern const int gnObjectChoicesAct3 = 2;

UNIT *__fastcall MonsterUniqueCreateShrine(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwArg)
{
	const struct UNIQUESHRINE *ptShrine;
	UNIT *hObject;
	int nShrine;

	if (nClass < 574 || nClass > 579)
		return NULL;
	ptShrine = &sgatUniqueShrines[nClass - 574];
#line 222
	D2ASSERT(hRoom);
	hObject = SUnitCreate(UNIT_OBJECT, ptShrine->dwClass, nX, nY, ptGame, hRoom, 1, dwArg, 0);
	nShrine = SeedRoll(&hObject->tSeed, ptShrine->nMax - ptShrine->nMin) + ptShrine->nMin;
	if (nShrine == 5 || nShrine == 4)
		nShrine = 2;
	hObject->uTypeData.ptObjectData->bKind = (BYTE)nShrine;
	UnitSetObjectShrine(hObject, (DWORD)ObjTblsGetShrine(nShrine));
	return hObject;
}

UNIT *__fastcall MonsterUniqueCreateActObject(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwUnused)
{
	D2SEED *ptSeed;
	DWORD dwClass;
	int eLevelId;
	BYTE bAct;

	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	eLevelId = DungeonRoomGetLevelId(hRoom);
	switch (bAct)
	{
	case 1:
		if (eLevelId == 74)
		{
			DWORD adwChoice[4];

			adwChoice[0] = 387;
			adwChoice[1] = 389;
			adwChoice[2] = 390;
			adwChoice[3] = 391;
			dwClass = adwChoice[SeedRoll(ptSeed, gnObjectChoicesAct2Level74)];
		}
		else
		{
			DWORD adwChoice[2];

			adwChoice[0] = 87;
			adwChoice[1] = 88;
			dwClass = adwChoice[SeedRoll(ptSeed, gnObjectChoicesAct2)];
		}
		break;
	case 2:
		if (eLevelId == 83)
		{
			DWORD adwChoice[4];

			adwChoice[0] = 329;
			adwChoice[1] = 330;
			adwChoice[2] = 331;
			adwChoice[3] = 332;
			dwClass = adwChoice[SeedRoll(ptSeed, gnObjectChoicesAct3Level83)];
		}
		else
		{
			DWORD adwChoice[2];

			adwChoice[0] = 181;
			adwChoice[1] = 183;
			dwClass = adwChoice[SeedRoll(ptSeed, gnObjectChoicesAct3)];
		}
		break;
	default:
	{
		DWORD adwChoice13[13];

		adwChoice13[0] = 5;
		adwChoice13[1] = 6;
		adwChoice13[2] = 139;
		adwChoice13[3] = 140;
		adwChoice13[4] = 141;
		adwChoice13[5] = 144;
		adwChoice13[6] = 176;
		adwChoice13[7] = 177;
		adwChoice13[8] = 198;
		adwChoice13[9] = 240;
		adwChoice13[10] = 241;
		adwChoice13[11] = 242;
		adwChoice13[12] = 243;
		dwClass = adwChoice13[SeedRoll(ptSeed, gnObjectChoices)];
		break;
	}
	}
	if (nClass == 371)
		dwClass = 371;
#line 343
	D2ASSERT(hRoom);
	return SUnitCreate(UNIT_OBJECT, dwClass, nX, nY, ptGame, hRoom, 1, 0, 0);
}

UNIT *__fastcall ObjectPresetMakeQuestObject(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwArg)
{
	int nLevelId;
	UNIT *hObject;

	nLevelId = DungeonRoomGetLevelId(hRoom);
	hObject = MonsterUniqueCreateActObject(ptGame, hRoom, nLevelId == 25 ? 371 : nClass, nX, nY, dwArg);
	if (hObject)
	{
		if (nLevelId < 62 || nLevelId > 64 || SeedRoll(ObjectRgnGetSeed(ptGame, hRoom), 100) <= 50)
		{
			SUnitSetObjectFlags(hObject, 1);
			if (nLevelId == 25)
				hObject->uTypeData.ptObjectData->bKind = 3;
		}
		hObject->dwFlags0 |= 128;
		UnitSetMode(hObject, 0);
	}
	return hObject;
}

UNIT *__fastcall ObjectPresetMakeQuestClass(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwArg)
{
	DWORD dwClass = A2Q6GetClass(ptGame);
#line 391
	D2ASSERT(hRoom);
	return SUnitCreate(UNIT_OBJECT, dwClass, nX, nY, ptGame, hRoom, 1, 0, 0);
}
static PFNOBJECTPRESET sgPresetStuff[9] =
{
	MonsterUniqueCreateShrine,
	MonsterUniqueCreateShrine,
	MonsterUniqueCreateShrine,
	MonsterUniqueCreateShrine,
	MonsterUniqueCreateShrine,
	MonsterUniqueCreateShrine,
	ObjectPresetMakeQuestObject,
	MonsterUniqueCreateActObject,
	ObjectPresetMakeQuestClass,
};
static int sgnPresetStuff = 9;

UNIT *__fastcall ObjectPresetCreate(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwArg)
{
	int idx;

	if (nClass <= 573)
		return NULL;
	idx = nClass - 574;
	if (idx >= sgnPresetStuff)
		return NULL;
#line 429
	D2ASSERTCODE(sgPresetStuff[idx]);
	return sgPresetStuff[idx](ptGame, hRoom, nClass, nX, nY, dwArg);
}

OBJLINKS *__fastcall ObjectNewLinks(GAME *ptGame)
{
	OBJLINKS *ptLinks;
	OBJLINKNODE *ptNode;

#line 440
	ptLinks = (OBJLINKS *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(OBJLINKS));
	memset(ptLinks, 0, sizeof(OBJLINKS));
	ptLinks->nValue = -1;
#line 444
	ptNode = (OBJLINKNODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(OBJLINKNODE));
	ptNode->dwUnitId = -1;
	ptNode->ptNext = NULL;
	ptLinks->ptFirst = ptNode;
	return ptLinks;
}

void __fastcall ObjectFreeLinks(GAME *ptGame, OBJLINKS *ptLinks)
{
	OBJLINKNODE *ptNode;
	OBJLINKNODE *ptNext;

	for (ptNode = ptLinks->ptFirst; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 462
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
#line 465
	D2FREEPOOL(ptGame->pMemPool, ptLinks);
}

void __fastcall ObjectInitUnit(GAME *ptGame, UNIT *hObject, DWORD dwUnitId, GAMEROOM *hRoom, int nX, int nY)
{
	OBJECTSTXT *ptTypeData;
	int nMode;
	WORD wClass;
	D2SEED *ptSeed;

	ptTypeData = UnitGetObjectClassInfoPtr(hObject);
	if (hObject != NULL)
		hObject->dwId = dwUnitId;
	SUnitSetObjectFlags(hObject, 0);
	UnitClearFlag0(hObject, 8);
	if (hObject != NULL)
		hObject->ptChatNode = NULL;
	nMode = UnitGetMode(hObject);
#line 576
	D2ASSERT(nMode < NUM_OBJECTMODES);
	if (ptTypeData->IsAttackable0)
		UnitSetFlag0(hObject, UNITFLAG0_TARGET);
	else
		UnitClearFlag0(hObject, UNITFLAG0_TARGET);
	hObject->uTypeData.ptObjectData->bKind = 0;
	wClass = (WORD)UnitGetClass(hObject);
	EventUnitInit(ptGame, hObject);
#line 608
	D2ASSERT(wClass < NUM_OBJECTS);
#line 610
	D2ASSERT(ptTypeData->bInitFunction < sizeof(sgInitTable)/sizeof(PTOBJECTINIT));
	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	if (ptTypeData->bInitFunction < NUM_INIT_FUNCTIONS && sgInitTable[ptTypeData->bInitFunction])
	{
		OBJINIT tInit;

#line 618
		D2ASSERTCODE(sgInitTable[ptTypeData->bInitFunction]);
		tInit.ptGame = ptGame;
		tInit.hObject = hObject;
		tInit.hRoom = hRoom;
		tInit.ptSeed = ptSeed;
		tInit.ptTypeData = ptTypeData;
		tInit.nX = nX;
		tInit.nY = nY;
		sgInitTable[ptTypeData->bInitFunction](&tInit);
	}
	if (ptTypeData->Selectable[nMode])
		hObject->dwFlags0 |= 2;
	else
		hObject->dwFlags0 &= ~2u;
	if (ptTypeData->PreOperate && !UnitReadFlag0(hObject, 128) && !SeedRoll(ptSeed, 14))
		UnitSetMode(hObject, 2);
	UnitSetObjectLinks(hObject, (DWORD)ObjectNewLinks(ptGame));
}

void __fastcall ObjectInitTownEvent(OBJINIT *ptInit)
{
	if (DungeonRoomGetLevelId(ptInit->hRoom) == 1)
	{
		EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_PERIODIC, ptInit->ptGame->nFrame + 60, 0, 0);
		return;
	}
	UnitSetMode(ptInit->hObject, 2);
	EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_MODEFRAME, ptInit->ptGame->nFrame + 25, 0, 0);
}

void __fastcall ObjectInitGoldPile(OBJINIT *ptInit)
{
	COLPOINT tCoord;
	int nCount;
	int nDX;
	int nDY;
	GAMEROOM *hRoom;

	if (UnitGetMode(ptInit->hObject) != OBJMODE_NEUTRAL)
		return;
	UnitSetMode(ptInit->hObject, 2);
	tCoord.nX = ptInit->nX;
	tCoord.nY = ptInit->nY;
	for (nCount = SeedRoll(ptInit->ptSeed, 9) + 1; nCount > 0; nCount--)
	{
		nDX = SeedRoll(ptInit->ptSeed, 4);
		nDY = SeedRoll(ptInit->ptSeed, 4);
		hRoom = RoomFindAt(ptInit->hRoom, nDX + tCoord.nX, nDY + tCoord.nY);
		if (hRoom == ptInit->hRoom)
		{
			tCoord.nX = ptInit->nX + nDX;
			tCoord.nY = ptInit->nY + nDY;
			if (CollisnTestArea(hRoom, tCoord.nX, tCoord.nY, 1, 1, 16145) == 0)
				ITEMSDropGold(ptInit->ptGame, ptInit->hRoom, &tCoord);
		}
	}
}

static int __fastcall ObjectDrawShrine(GAME *ptGame, BYTE bClass, int nLevelId, GAMEROOM *hRoom);

void __fastcall ObjectInitShrine(OBJINIT *ptInit)
{
	int nParm;
	int nLevelId;
	DWORD bClass;
	int nShrine;
	int nTries;
	int nRoomLevelId;
	SHRINESTXT *ptShrine;

	nParm = ptInit->ptTypeData->Param[0];
	nLevelId = DungeonRoomGetLevelId(ptInit->hRoom);
	if (nParm != 0)
	{
		switch (nParm)
		{
		case 1:
			bClass = 2;
			break;
		case 2:
			bClass = 3;
			break;
		default:
			bClass = 4;
			if (!SeedRoll(ptInit->ptSeed, 10))
				bClass = 1;
			break;
		}
		nShrine = ObjectDrawShrine(ptInit->ptGame, bClass, nLevelId, ptInit->hRoom);
	}
	else
	{
		nTries = 8;
		nRoomLevelId = DungeonRoomGetLevelId(ptInit->hRoom);
		do
		{
			nShrine = SeedRoll(ptInit->ptSeed, ObjTblsGetShrineCount() - 1) + 1;
			ptShrine = ObjTblsGetShrine(nShrine);
		} while ((DWORD)nRoomLevelId < ptShrine->LevelMin && --nTries > 0);
	}
	if (nShrine == 5)
		nShrine = 3;
	else if (nShrine == 4)
		nShrine = 2;
	else if (nShrine == 16)
		nShrine = 18;
	ptInit->hObject->uTypeData.ptObjectData->bKind = (BYTE)nShrine;
	UnitSetObjectShrine(ptInit->hObject, (DWORD)ObjTblsGetShrine(nShrine));
}

static int __fastcall ObjectDrawShrine(GAME *ptGame, BYTE bClass, int nLevelId, GAMEROOM *hRoom)
{
	SHRINEPOP *ptShrinePop;
	int nTries;
	int nCount;
	int nIndex;
	D2SEED *ptSeed;
	int nShrine;

	if (bClass == 0 || bClass > 4)
		bClass = 2;
	ptShrinePop = ObjectRgnGetShrinePop(ptGame);
	if (ptShrinePop->NumShrineSubTypes[bClass]) {
		for (nTries = 8; nTries > 0; nTries--)
		{
			nCount = ptShrinePop->NumShrineSubTypes[bClass];
			ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
			nIndex = OBJ_RAND(ptSeed, nCount);
			nShrine = ptShrinePop->apnShrineIds[bClass][nIndex];
			if (!nShrine)
				nShrine = 1;
			if ((DWORD)nLevelId >= (ObjTblsGetShrine(nShrine))->LevelMin)
				return nShrine;
		}
		return nShrine; }
#line 716
	D2ASSERT(ptShrinePop->NumShrineSubTypes[bClass]);
}

void __fastcall ObjectInitNothing(OBJINIT *ptInit)
{
}

void __fastcall ObjectInitModeEvent(OBJINIT *ptInit)
{
	if (ptInit->ptTypeData->Mode[2] && UnitGetMode(ptInit->hObject) == OBJMODE_NEUTRAL && !ptInit->ptTypeData->Mode[0])
		UnitSetMode(ptInit->hObject, 2);
	EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_MODEFRAME, ptInit->ptGame->nFrame + 25, 0, 0);
}

void __fastcall ObjectInitWell(OBJINIT *ptInit)
{
	ptInit->hObject->uTypeData.ptObjectData->bKind = (BYTE)(ptInit->ptTypeData->Param[2] << 1);
}

void __fastcall ObjectInitFloorTrap(OBJINIT *ptInit)
{
	EventAdd(ptInit->ptGame, ptInit->hObject, 3, ptInit->ptGame->nFrame + 25, 0, 0);
}

void __fastcall ObjectInitChestLevel(OBJINIT *ptInit)
{
	BYTE bValue;
	LEVELDATAREC *ptLevel;

	bValue = 0;
	ptLevel = LvlTblsGetLevelData(DungeonRoomGetLevelId(ptInit->hRoom));
	if (SeedRoll(ptInit->ptSeed, 100) < (WORD)(ptLevel->MonLvl[0] / 8 + 5))
		bValue = (BYTE)SeedBetween(ptInit->ptSeed, 1, 9);
	ptInit->hObject->uTypeData.ptObjectData->bKind = bValue;
}

void __fastcall ObjectInitChestRare(OBJINIT *ptInit)
{
	BYTE bValue;

	bValue = 0;
	if (SeedRoll(ptInit->ptSeed, 1000) < 333)
		bValue = 3;
	ptInit->hObject->uTypeData.ptObjectData->bKind = bValue;
}

void __fastcall ObjectInitChest(OBJINIT *ptInit)
{
	BYTE bValue;
	LEVELDATAREC *ptLevel;

	ObjectInitChestLevel(ptInit);
	bValue = ptInit->hObject->uTypeData.ptObjectData->bKind;
	ptLevel = LvlTblsGetLevelData(DungeonRoomGetLevelId(ptInit->hRoom));
	if (ptInit->ptTypeData->Lockable && SeedRoll(ptInit->ptSeed, 100) < ptLevel->MonLvl[0] / 2 + 8)
		bValue |= 128;
	else
		bValue &= 127;
	SeedSet(&ptInit->hObject->tSeed, SeedRoll(ptInit->ptSeed, 65534) + 1);
	ptInit->hObject->uTypeData.ptObjectData->bKind = bValue;
}

void __fastcall ObjectInitChestFlagged(OBJINIT *ptInit)
{
	ObjectInitChest(ptInit);
	SUnitSetObjectFlags(ptInit->hObject, 1);
}

void __fastcall ObjectInitRandomEvent(OBJINIT *ptInit)
{
	EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_PERIODIC, SeedRoll(ObjectRgnGetSeed(ptInit->ptGame, ptInit->hRoom), 250) + ptInit->ptGame->nFrame + 25, 0, 0);
}

void __fastcall ObjectInitVileDogAfterglow(OBJINIT *ptInit)
{
	if (UnitGetMode(ptInit->hObject) == OBJMODE_NEUTRAL)
	{
		UnitSetMode(ptInit->hObject, 1);
		EventAdd(ptInit->ptGame, ptInit->hObject, 7, ptInit->ptGame->nFrame + 27, 0, 0);
		EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_MODEEND, ((DWORD)ptInit->ptTypeData->FrameCnt[1] >> 8) + ptInit->ptGame->nFrame + 1, 0, 0);
	}
}

static __inline void ObjectInitRedPortal(OBJINIT *ptInit, BYTE bLevel)
{
	if (ptInit->hObject->uTypeData.ptObjectData->bKind == bLevel)
		return;
	ptInit->hObject->uTypeData.ptObjectData->bKind = bLevel;
	EventAdd(ptInit->ptGame, ptInit->hObject, 11, ptInit->ptGame->nFrame + 1, 0, 0);
}

void __fastcall ObjectInitTargetLevel(OBJINIT *ptInit)
{
	int nLevelId;
	int nDrawn;

	nLevelId = DungeonRoomGetLevelId(ptInit->hRoom);
	if (UnitGetMode(ptInit->hObject) == OBJMODE_NEUTRAL)
	{
		UnitSetMode(ptInit->hObject, 1);
		UnitSetCollision(ptInit->hObject, ptInit->hRoom, ptInit->nX, ptInit->nY);
		EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_MODEEND, ((DWORD)ptInit->ptTypeData->FrameCnt[1] >> 8) + ptInit->ptGame->nFrame + 1, 0, 0);
	}
	nDrawn = DungeonActGetDrawnLevel(ptInit->ptGame->ptAct[1]);
	switch (nLevelId)
	{
	case 1:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 39;
		return;
	case 39:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 1;
		return;
	case 38:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 4;
		return;
	case 4:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 38;
		return;
	case 74:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 46;
		return;
	case 46:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 74;
		return;
	case 73:
		ptInit->hObject->uTypeData.ptObjectData->bKind = (BYTE)nDrawn;
		return;
	case 121:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 109;
		return;
	case 109:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 121;
		return;
	case 125:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 111;
		return;
	case 126:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 112;
		return;
	case 127:
		ptInit->hObject->uTypeData.ptObjectData->bKind = 117;
		return;
	case 111:
		ObjectInitRedPortal(ptInit, 125);
		return;
	case 112:
		ObjectInitRedPortal(ptInit, 126);
		return;
	case 117:
		ObjectInitRedPortal(ptInit, 127);
		return;
	}
	if (nLevelId == nDrawn)
		ptInit->hObject->uTypeData.ptObjectData->bKind = 73;
}

void __fastcall ObjectInitOpened(OBJINIT *ptInit)
{
	UnitSetMode(ptInit->hObject, 2);
}

void __fastcall ObjectInitOperating(OBJINIT *ptInit)
{
	UnitSetMode(ptInit->hObject, 1);
}

void __fastcall ObjectInitSkeletonSpawn(OBJINIT *ptInit)
{
	UnitSetMode(ptInit->hObject, 1);
}

void __fastcall ObjectInitOperatingRandom(OBJINIT *ptInit)
{
	D2SEED *ptSeed = ObjectRgnGetSeed(ptInit->ptGame, ptInit->hRoom);

	if (SeedRoll(ptSeed, 2))
		UnitSetMode(ptInit->hObject, 1);
}

static void __fastcall ObjectInitNone(OBJINIT *ptInit)
{
}

void __fastcall ObjectInitTownLevel(OBJINIT *ptInit)
{
	BYTE bAct;
	int eLevelId;

	bAct = DrlgGetActNum(DungeonRoomGetLevelId(ptInit->hRoom));
	eLevelId = DungeonActGetTownLevelId(bAct);
#line 1135
	D2ASSERT(eLevelId <= 255);
	ptInit->hObject->uTypeData.ptObjectData->bKind = (BYTE)eLevelId;
	if (UnitGetMode(ptInit->hObject) == OBJMODE_OPERATING)
	{
		UnitSetCollision(ptInit->hObject, ptInit->hRoom, ptInit->nX, ptInit->nY);
		EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_MODEEND, ((DWORD)ptInit->ptTypeData->FrameCnt[1] >> 8) + ptInit->ptGame->nFrame + 1, 0, 0);
	}
}

void __fastcall ObjectInitTrappedSoul(OBJINIT *ptInit)
{
	if (UnitGetMode(ptInit->hObject) == OBJMODE_OPENED || UnitGetMode(ptInit->hObject) == OBJMODE_OPERATING)
		EventAdd(ptInit->ptGame, ptInit->hObject, EVENT_AURA, ptInit->ptGame->nFrame + 35, 0, 0);
}

static __inline BOOL ObjectSpawnClearXYI(GAMEROOM *hRoom, int nSizeY, int nX, int nY, int nSizeX, GAMERECT *ptRect)
{
	if (ptRect->nWidth >= nSizeX + 2 && ptRect->nHeight >= nSizeY + 2)
	{
		if ((nX & 65535) > ptRect->nX + 1 && (nY & 65535) > ptRect->nY + 1 && (nX & 65535) < ptRect->nX - nSizeX - 2 + ptRect->nWidth && (nY & 65535) < ptRect->nY - nSizeY - 2 + ptRect->nHeight && CollisnTestArea(hRoom, nX, nY, nSizeX + 7, nSizeY + 7, 3073) == 0 && CollisnTestArea(hRoom, nX, nY, nSizeX, nSizeY, 16145) == 0)
			return TRUE;
		return FALSE;
	}
	return FALSE;
}

void __fastcall ObjectInitSpawnGroup(OBJINIT *ptInit)
{
	GAMERECT atRect[2];
	D2SEED *ptSeed;
	int nCount;
	int nTries;
	COLPOINT tSpot;
	int nClass;
	int nGroup;
	BOOL fFound;
	int nStep;
	int nLimit;
	int nDir;
	int nRoll;

	if (UnitGetMode(ptInit->hObject) != OBJMODE_NEUTRAL)
		return;
	DungeonRoomCopyRects(ptInit->hRoom, atRect);
	ptSeed = ObjectRgnGetSeed(ptInit->ptGame, ptInit->hRoom);
	nTries = 12;
	nCount = (((atRect[0].nWidth * atRect[0].nHeight) >> 7) * 30) >> 8;
	while (nCount > 0 && nTries > 0)
	{
		tSpot.nX = OBJ_RAND(ptSeed, atRect[0].nWidth - 4) + atRect[0].nX;
		tSpot.nY = OBJ_RAND(ptSeed, atRect[0].nHeight - 4) + atRect[0].nY;
		if (ObjectSpawnClearXYI(ptInit->hRoom, 3, tSpot.nX, tSpot.nY, 3, atRect))
		{
			nRoll = SeedStep(ptInit->ptSeed);
			nClass = 403;
			if (nRoll & 1)
				nClass = 404;
			if (MonsterSpawn(ptInit->ptGame, ptInit->hRoom, ptInit->nX, ptInit->nY, nClass, 1, -1, 0))
			{
				UnitSetMode(ptInit->hObject, 2);
				nCount--;
			}
			nGroup = 1;
			fFound = TRUE;
			while (!OBJ_RAND(ptSeed, nGroup >> 1) && fFound)
			{
				nStep = 0;
				fFound = FALSE;
				nLimit = (nCount < 4 ? 4 : nCount) * 3;
				while (!fFound && nStep < nLimit)
				{
					nDir = SeedStep(ptSeed) & 7;
					tSpot.nX += (SeedRoll(ptSeed, 5) + 5) * sganDirX[nDir] * 2;
					tSpot.nY += (SeedRoll(ptSeed, 5) + 5) * sganDirY[nDir] * 2;
					fFound = ObjectSpawnClearXYI(ptInit->hRoom, 3, tSpot.nX, tSpot.nY, 3, atRect);
					nStep++;
				}
				if (fFound)
				{
					nRoll = SeedStep(ptInit->ptSeed);
					nClass = 403;
					if (nRoll & 1)
						nClass = 404;
					nGroup++;
					if (MonsterSpawn(ptInit->ptGame, ptInit->hRoom, tSpot.nX, tSpot.nY, nClass, 1, -1, 0))
					{
						UnitSetMode(ptInit->hObject, 2);
						nCount--;
					}
				}
			}
		}
		nTries--;
	}
}

static UNIT *ObjectSpawnOriented(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nLevelId, int nOrient, int nSizeX, int nSizeY, PFNOBJFILTER ptFilter)
{
	GAMERECT atRect[2];
	D2SEED *ptSeed;
	int i;
	int nX;
	int nY;

	DungeonRoomCopyRects(hRoom, atRect);
	if (atRect[0].nWidth < nSizeX + 2 || atRect[0].nHeight < nSizeY + 2)
		return NULL;
	if (hRoom)
		ptSeed = &hRoom->tSeed;
	else
		ptSeed = NULL;
	for (i = 0; i < 5; i++)
	{
		switch (nOrient)
		{
		case 1:
			nX = atRect[0].nWidth / 4 + OBJ_RAND(ptSeed, atRect[0].nWidth / 2) + atRect[0].nX;
			nY = SeedBetween(ptSeed, 1, 2) + atRect[0].nY;
			break;
		case 2:
			nX = SeedBetween(ptSeed, 1, 2) + atRect[0].nX;
			nY = atRect[0].nHeight / 4 + OBJ_RAND(ptSeed, atRect[0].nHeight / 2) + atRect[0].nY;
			break;
		default:
			nX = OBJ_RAND(ptSeed, atRect[0].nWidth - nSizeX - 1) + atRect[0].nX;
			nY = OBJ_RAND(ptSeed, atRect[0].nHeight - nSizeY - 1) + atRect[0].nY;
			break;
		}
		if (!nX || !nY || (nX & 65535) < atRect[0].nX + 1 || (nY & 65535) < atRect[0].nY + 1 || (nX & 65535) >= atRect[0].nX + atRect[0].nWidth - 1 || (nY & 65535) >= atRect[0].nY + atRect[0].nHeight - 1)
			continue;
#line 1588
		D2ASSERTCODE(ptFilter);
		if (CollisnTestArea(hRoom, nX, nY, nSizeX + 6, nSizeY + 6, 16145) == 0 && ptFilter(ptGame, nLevelId, nX, nY))
			break;
	}
	if (i >= 5)
		return NULL;
#line 1613
	D2ASSERT(hRoom);
	return SUnitCreate(UNIT_OBJECT, nClass, nX, nY, ptGame, hRoom, 1, 0, 0);
}

static __inline BOOL ObjectSpawnClearAtI(GAMEROOM *hRoom, int nSizeX, int nSizeY, DWORD dwX, DWORD dwY, GAMERECT *ptRect)
{
	if (ptRect->nWidth >= 2 && ptRect->nHeight >= 2)
	{
		if ((int)(dwX & 65535) > ptRect->nX + 2 && (int)(dwY & 65535) > ptRect->nY + 2 && (int)(dwX & 65535) < ptRect->nX - nSizeX + ptRect->nWidth && (int)(dwY & 65535) < ptRect->nY - nSizeY + ptRect->nHeight && CollisnTestArea(hRoom, dwX, dwY, nSizeX + 2, nSizeY + 2, 16145) == 0)
			return TRUE;
		return FALSE;
	}
	return FALSE;
}

static __inline BOOL ObjectSpawnClearSmallI(GAMEROOM *hRoom, int nSizeX, int nSizeY, COLPOINT *ptPos, GAMERECT *ptRect)
{
	if (ptRect->nWidth >= 2 && ptRect->nHeight >= 2)
	{
		if ((ptPos->nX & 65535) > ptRect->nX + 2 && (ptPos->nY & 65535) > ptRect->nY + 2 && (ptPos->nX & 65535) < ptRect->nX - nSizeX + ptRect->nWidth && (ptPos->nY & 65535) < ptRect->nY - nSizeY + ptRect->nHeight && CollisnTestArea(hRoom, ptPos->nX, ptPos->nY, nSizeX + 2, nSizeY + 2, 16145) == 0)
			return TRUE;
		return FALSE;
	}
	return FALSE;
}
static __inline BOOL ObjectSpawnClearI(GAMEROOM *hRoom, int nSizeY, COLPOINT *ptPos, int nSizeX, GAMERECT *ptRect)
{
	if (ptRect->nWidth >= nSizeX + 2 && ptRect->nHeight >= nSizeY + 2)
	{
		if ((ptPos->nX & 65535) > ptRect->nX + 1 && (ptPos->nY & 65535) > ptRect->nY + 1 && (ptPos->nX & 65535) < ptRect->nX - nSizeX - 2 + ptRect->nWidth && (ptPos->nY & 65535) < ptRect->nY - nSizeY - 2 + ptRect->nHeight && CollisnTestArea(hRoom, ptPos->nX, ptPos->nY, nSizeX + 7, nSizeY + 7, 3073) == 0)
		{
			if (CollisnTestArea(hRoom, ptPos->nX, ptPos->nY, nSizeX, nSizeY, 16145) == 0)
				return TRUE;
		}
		return FALSE;
	}
	return FALSE;
}

static int sganCluster4f[3] = { 79, 53, 1 };
static int sganCluster03[2] = { 3, 28 };
static int sganCluster04[5] = { 4, 9, 52, 94, 95 };
static int sganCluster59[2] = { 89, 284 };
static int sganClusterD0[2] = { 208, 209 };
static int sgnCluster4f = 3;
static int sgnCluster03 = 2;
static int sgnCluster04 = 5;
static int sgnCluster59 = 2;
static int sgnClusterD0 = 2;

UNIT *__fastcall ObjectPopulateCluster(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance)
{
	OBJECTSTXT *ptTxt;
	int nSizeX;
	int nSizeY;
	GAMERECT atRect[2];
	D2SEED *ptSeed;
	const int *pnList;
	int nList;
	int nRange;
	int nBase;
	int nTries;
	BYTE fSmall;
	int nCount;
	UNIT *hResult;
	int nSpawn;
	COLPOINT tSpot;
	int nGroup;
	BOOL fFound;
	int nStep;
	int nLimit;
	int nDir;

	ptTxt = ObjTblsGetObject(nClass);
	nSizeX = ptTxt->SizeX;
	nSizeY = ptTxt->SizeY;
	DungeonRoomCopyRects(hRoom, atRect);
	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	if (SeedStep(ptSeed) % 100 > wChance)
		return NULL;
	nTries = 12;
	fSmall = 0;
	if (nClass == 3)
	{
		pnList = sganCluster03;
		nList = sgnCluster03;
		nRange = nBase = 5;
		nTries = 18;
	}
	else if (nClass == 79 || nClass == 1)
	{
		pnList = sganCluster4f;
		nList = sgnCluster4f;
		nRange = nBase = 5;
	}
	else if (nClass == 4)
	{
		pnList = sganCluster04;
		nList = sgnCluster04;
		nRange = 0;
		nBase = 1;
		fSmall = 1;
	}
	else if (nClass == 89)
	{
		pnList = sganCluster59;
		nList = sgnCluster59;
		nRange = nBase = 5;
	}
	else if (nClass == 208 || nClass == 209)
	{
		pnList = sganClusterD0;
		nList = sgnClusterD0;
		nRange = 0;
		nBase = 1;
		fSmall = 1;
	}
	else
		return NULL;
	nCount = (((atRect[0].nWidth * atRect[0].nHeight) >> 7) * bDensity) >> 8;
	hResult = NULL;
	while (nCount > 0 && nTries > 0)
	{
		nSpawn = pnList[OBJ_RAND(ptSeed, nList)];
		tSpot.nX = OBJ_RAND(ptSeed, atRect[0].nWidth - nSizeX - 1) + atRect[0].nX;
		tSpot.nY = OBJ_RAND(ptSeed, atRect[0].nHeight - nSizeY - 1) + atRect[0].nY;
		if (ObjectSpawnClearI(hRoom, ptTxt->SizeY, &tSpot, ptTxt->SizeX, atRect))
		{
#line 1812
			D2ASSERT(hRoom);
			SUnitCreate(UNIT_OBJECT, nSpawn, tSpot.nX, tSpot.nY, ptGame, hRoom, 1, 0, 0);
			nGroup = 1;
			hResult = NULL;
			fFound = TRUE;
			while (!OBJ_RAND(ptSeed, nGroup >> 1) && fFound)
			{
				nStep = 0;
				fFound = FALSE;
				nLimit = (nCount < 4 ? 4 : nCount) * 3;
				while (!fFound && nStep < nLimit)
				{
					nDir = SeedRoll(ptSeed, 8);
					tSpot.nX += sganDirX[nDir] * (OBJ_RAND(ptSeed, nRange) + nBase) * 2;
					tSpot.nY += sganDirY[nDir] * (OBJ_RAND(ptSeed, nRange) + nBase) * 2;
					if (fSmall)
						fFound = ObjectSpawnClearSmallI(hRoom, ptTxt->SizeX, ptTxt->SizeY, &tSpot, atRect);
					else
						fFound = ObjectSpawnClearI(hRoom, ptTxt->SizeY, &tSpot, ptTxt->SizeX, atRect);
					nStep++;
				}
				if (fFound)
				{
					nSpawn = pnList[OBJ_RAND(ptSeed, nList)];
					hResult = SUnitCreate(UNIT_OBJECT, nSpawn, tSpot.nX, tSpot.nY, ptGame, hRoom, 1, 0, 0);
					nGroup++;
				}
			}
			nCount--;
		}
		nTries--;
	}
	return hResult;
}

static OBJPOINT sgatPoints0[6] =
	{ { -4, 0 }, { 0, 0 }, { 4, 0 }, { 8, 0 }, { 0, 4 }, { 0, -4 } };
static int sgnPoints0 = 6;
static OBJPOINT sgatPoints1[5] =
	{ { -8, 0 }, { -4, 0 }, { 0, 0 }, { 4, 0 }, { 8, 0 } };
static int sgnPoints1 = 5;
static OBJPOINT sgatPoints2[5] =
	{ { 0, -8 }, { 0, -4 }, { 0, 0 }, { 0, 4 }, { 0, 8 } };
static int sgnPoints2 = 5;
static OBJPOINT sgatPoints3[7] =
	{ { -7, -5 }, { -5, -3 }, { -3, -1 }, { 0, 0 }, { 3, -1 }, { 5, -3 }, { 7, -5 } };
static int sgnPoints3 = 7;
static OBJCLUSTER sgatClusters[4] =
{
	{ sgatPoints0, sgnPoints0 },
	{ sgatPoints1, sgnPoints1 },
	{ sgatPoints2, sgnPoints2 },
	{ sgatPoints3, sgnPoints3 },
};
static int sgnClusters = 4;

static void ObjectSpawnExtra(GAME *ptGame, UNIT *hObject)
{
	GAMEROOM *hRoom;
	COLPOINT tPos;

	hRoom = UnitGetPathRoom(hObject);
	if ((DWORD)SeedRoll(ObjectRgnGetSeed(ptGame, hRoom), 100) > 70)
	{
		UnitGetPosition(hObject, &tPos);
#line 1946
		D2ASSERT(hRoom);
		SUnitCreate(UNIT_OBJECT, 103, tPos.nX, tPos.nY, ptGame, hRoom, 1, 0, 0);
	}
}

UNIT *__fastcall ObjectPopulateCorpses(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance)
{
	D2SEED *ptSeed;
	int nCluster;
	OBJECTSTXT *ptTxt;
	int nSizeX;
	int nSizeY;
	GAMERECT atRect[2];
	int nTries;
	UNIT *hResult;
	COLPOINT tSpot;
	int i;
	COLPOINT tPoint;
	DWORD UnitIDType;

	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	if ((DWORD)SeedRoll(ptSeed, 100) > wChance)
		return NULL;
	nCluster = OBJ_RAND(ptSeed, sgnClusters);
	ptTxt = ObjTblsGetObject(nClass);
	nSizeX = ptTxt->SizeX;
	nSizeY = ptTxt->SizeY;
	DungeonRoomCopyRects(hRoom, atRect);
	nTries = 8;
	hResult = NULL;
	for (;;)
	{
		tSpot.nX = atRect[0].nX + OBJ_RAND(ptSeed, atRect[0].nWidth - nSizeX - 1);
		tSpot.nY = atRect[0].nY + OBJ_RAND(ptSeed, atRect[0].nHeight - nSizeY - 1);
		if (ObjectSpawnClearI(hRoom, 5, &tSpot, 5, atRect))
			break;
		nTries--;
		if (nTries <= 0)
			return NULL;
	}
	for (i = 0; i < sgatClusters[nCluster].nPoints; i++)
	{
		tPoint.nX = sgatClusters[nCluster].ptPoints[i].nX + tSpot.nX;
		tPoint.nY = sgatClusters[nCluster].ptPoints[i].nY + tSpot.nY;
		if (ObjectSpawnClearI(hRoom, nSizeY, &tPoint, nSizeX, atRect))
		{
			UnitIDType = SeedRoll(ptSeed, 2) + 57;
#line 2013
			D2ASSERT(UnitIDType <= OBJECTCLASS_ROGUESTAKEDCORPSE2);
			D2ASSERT(hRoom);
			hResult = SUnitCreate(UNIT_OBJECT, UnitIDType, tPoint.nX, tPoint.nY, ptGame, hRoom, 1, 0, 0);
			if (hResult)
				ObjectSpawnExtra(ptGame, hResult);
		}
	}
	return hResult;
}

static UNIT *__fastcall ObjectPlaceInRoom(GAME *ptGame, int nClass, int nSizeX, int nSizeY, GAMEROOM *hRoom);

UNIT *__fastcall ObjectPopulateScatter(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance)
{
	OBJECTSTXT *ptTxt;
	int nSizeX;
	int nSizeY;
	GAMERECT atRect[2];
	int nCount;
	UNIT *hObject;

#line 2148
	D2ASSERT(bDensity <= 128);
	ptTxt = ObjTblsGetObject(nClass);
	nSizeX = ptTxt->SizeX;
	nSizeY = ptTxt->SizeY;
	DungeonRoomCopyRects(hRoom, atRect);
	if ((DWORD)SeedRoll(ObjectRgnGetSeed(ptGame, hRoom), 100) > wChance)
		return NULL;
	nCount = (((atRect[0].nWidth * atRect[0].nHeight) >> 7) * bDensity) >> 8;
	hObject = NULL;
	for (; nCount > 0; nCount--)
	{
		hObject = ObjectPlaceInRoom(ptGame, nClass, nSizeX, nSizeY, hRoom);
		if (hObject)
		{
			if (ptTxt->Selectable[UnitGetMode(hObject)])
				hObject->dwFlags0 |= 2;
			else
				hObject->dwFlags0 &= ~2u;
		}
	}
	return hObject;
}

static UNIT *__fastcall ObjectPlaceInRoom(GAME *ptGame, int nClass, int nSizeX, int nSizeY, GAMEROOM *hRoom)
{
	GAMERECT atRect[2];
	D2SEED *ptSeed;
	int i;
	int nX;
	int nY;

	DungeonRoomCopyRects(hRoom, atRect);
	if (atRect[0].nWidth < 2 || atRect[0].nHeight < 2)
		return NULL;
	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	for (i = 0; i < 5; i++)
	{
		nX = OBJ_RAND(ptSeed, atRect[0].nWidth - nSizeX - 1) + atRect[0].nX;
		nY = OBJ_RAND(ptSeed, atRect[0].nHeight - nSizeY - 1) + atRect[0].nY;
		if (nX && nY && (nX & 65535) >= atRect[0].nX + 1 && (nY & 65535) >= atRect[0].nY + 1 && (nX & 65535) < atRect[0].nX + atRect[0].nWidth - 1 && (nY & 65535) < atRect[0].nY + atRect[0].nHeight - 1 && CollisnTestArea(hRoom, nX, nY, nSizeX + 6, nSizeY + 6, 16145) == 0)
			break;
	}
	if (i >= 5)
		return NULL;
#line 1358
	D2ASSERT(hRoom);
	return SUnitCreate(UNIT_OBJECT, nClass, nX, nY, ptGame, hRoom, 1, 0, 0);
}

UNIT *__fastcall ObjectPopulateOne(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance)
{
	OBJECTSTXT *ptTxt;
	int nSizeX;
	int nSizeY;
	GAMERECT atRect[2];
	int nCount;
	UNIT *hObject;

#line 2195
	D2ASSERT(bDensity <= 128);
	ptTxt = ObjTblsGetObject(nClass);
	nSizeX = ptTxt->SizeX;
	nSizeY = ptTxt->SizeY;
	DungeonRoomCopyRects(hRoom, atRect);
	if ((DWORD)SeedRoll(hRoom ? &hRoom->tSeed : NULL, 100) > wChance)
		return NULL;
	for (nCount = (((atRect[0].nWidth * atRect[0].nHeight) >> 7) * bDensity) >> 8; nCount > 0; nCount--)
	{
		hObject = ObjectPlaceInRoom(ptGame, nClass, nSizeX, nSizeY, hRoom);
		if (hObject)
		{
			if (ptTxt->Selectable[UnitGetMode(hObject)])
				hObject->dwFlags0 |= 2;
			else
				hObject->dwFlags0 &= ~2u;
			return hObject;
		}
	}
	return NULL;
}

UNIT *__fastcall ObjectPopulateScatterExtra(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance)
{
	UNIT *hObject;

	hObject = ObjectPopulateScatter(ptGame, hRoom, bDensity, nClass, wChance);
	if (hObject)
		ObjectSpawnExtra(ptGame, hObject);
	return hObject;
}

static __inline UNIT *ObjectSpawnFiltered(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nLevelId, int nSizeX, int nSizeY, PFNOBJFILTER ptFilter)
{
	GAMERECT atRect[2];
	D2SEED *ptSeed;
	int i;
	int nX;
	int nY;

	DungeonRoomCopyRects(hRoom, atRect);
	if (atRect[0].nWidth < 2 || atRect[0].nHeight < 2 || atRect[0].nWidth <= nSizeX || atRect[0].nHeight <= nSizeY)
		return NULL;
	if (hRoom)
		ptSeed = &hRoom->tSeed;
	else
		ptSeed = NULL;
	for (i = 0; i < 5; i++)
	{
		nX = OBJ_RAND(ptSeed, atRect[0].nWidth - nSizeX - 1) + atRect[0].nX;
		nY = OBJ_RAND(ptSeed, atRect[0].nHeight - nSizeY - 1) + atRect[0].nY;
		if (!nX || !nY || (nX & 65535) < atRect[0].nX + 1 || (nY & 65535) < atRect[0].nY + 1 || (nX & 65535) >= atRect[0].nX + atRect[0].nWidth - 1 || (nY & 65535) >= atRect[0].nY + atRect[0].nHeight - 1)
			continue;
#line 1416
		D2ASSERTCODE(ptFilter);
		if (CollisnTestArea(hRoom, nX, nY, nSizeX + 6, nSizeY + 6, 16145) == 0 && ptFilter(ptGame, nLevelId, nX, nY))
			break;
	}
	if (i >= 5)
		return NULL;
#line 1427
	D2ASSERT(hRoom);
	return SUnitCreate(UNIT_OBJECT, nClass, nX, nY, ptGame, hRoom, 1, 0, 0);
}

UNIT *__fastcall ObjectPopulateFiltered(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance)
{
	int nLevelId;
	OBJECTSTXT *ptTxt;
	int nSizeX;
	int nSizeY;
	GAMERECT atRect[2];
	int nCount;
	UNIT *hObject;
	int nY;

	nLevelId = DungeonRoomGetLevelIdChecked(hRoom);
	if (ObjectRgnSpotsFull(ptGame, nLevelId))
		return NULL;
#line 2256
	D2ASSERT(bDensity <= 128);
	ptTxt = ObjTblsGetObject(nClass);
	nSizeX = ptTxt->SizeX;
	nSizeY = ptTxt->SizeY;
	DungeonRoomCopyRects(hRoom, atRect);
	if ((DWORD)SeedRoll(hRoom ? &hRoom->tSeed : NULL, 100) > wChance)
		return NULL;
	nCount = 1;
	nSizeY = nSizeY * 2 + 1;
	nSizeX = nSizeX * 2 + 1;
	hObject = NULL;
	for (; nCount > 0; nCount--)
	{
		hObject = ObjectSpawnFiltered(ptGame, hRoom, nClass, nLevelId, nSizeX, nSizeY, ObjectRgnSpotIsFar);
		if (hObject)
		{
			if (ptTxt->Selectable[UnitGetMode(hObject)])
				hObject->dwFlags0 |= 2;
			else
				hObject->dwFlags0 &= ~2u;
			nY = UnitReadY(hObject);
			ObjectRgnAddSpot(ptGame, nLevelId, UnitReadX(hObject), nY);
		}
	}
	return hObject;
}

static __inline void ObjectSetShrineClass(UNIT *hObject)
{
	int nClass;
	int nNew;

	nClass = (ObjTblsGetObject(UnitGetClass(hObject)))->Param[1];
	nNew = 84;
	if (nClass && nClass < NUM_OBJECTS)
		nNew = nClass;
	hObject->dwClassId = nNew;
}

UNIT *__fastcall ObjectPopulateOriented(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance)
{
	OBJECTSTXT *ptTxt;
	int nSizeX;
	int nSizeY;
	GAMERECT atRect[2];
	int nLevelId;
	int nRoll;
	int nTries;
	BYTE fForced;
	UNIT *hObject;

	ptTxt = ObjTblsGetObject(nClass);
	nSizeX = ptTxt->SizeX;
	nSizeY = ptTxt->SizeY;
	DungeonRoomCopyRects(hRoom, atRect);
	nLevelId = DungeonRoomGetLevelIdChecked(hRoom);
	nRoll = SeedRoll(hRoom ? &hRoom->tSeed : NULL, 100);
	nTries = 3;
	fForced = 0;
	if (ObjectRgnLevelPopulated(ptGame, nLevelId))
	{
		fForced = 1;
		nTries = 30;
	}
	else if ((DWORD)nRoll > wChance)
		return NULL;
	if (ObjectRgnTestOrientedSpotsFull(ptGame, nLevelId))
		return NULL;
	for (; nTries > 0; nTries--)
	{
		hObject = ObjectSpawnOriented(ptGame, hRoom, nClass, nLevelId, ptTxt->Orientation, nSizeX, nSizeY, ObjectRgnIsOrientedSpotFar);
		if (hObject == NULL)
			continue;
		if (ptTxt->Selectable[UnitGetMode(hObject)])
			hObject->dwFlags0 |= 2;
		else
			hObject->dwFlags0 &= ~2u;
		if (hObject->uTypeData.ptObjectData->bKind == 2)
			ObjectRgnCount(ptGame, nLevelId);
		else if (fForced)
		{
			ObjectSetShrineClass(hObject);
			ObjectDrawShrine(ptGame, 2, LEVEL_ACT_1_TOWN, hRoom);
			hObject->uTypeData.ptObjectData->bKind = 2;
			UnitSetObjectShrine(hObject, (DWORD)ObjTblsGetShrine(2));
			ObjectRgnCount(ptGame, nLevelId);
		}
		ObjectRgnAddOrientedSpot(ptGame, nLevelId, UnitReadX(hObject), UnitReadY(hObject));
		return hObject;
	}
	return NULL;
}

UNIT *__fastcall ObjectPopulateStacks(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance)
{
	OBJECTSTXT *ptTxt;
	int nCreated;
	D2SEED *ptSeed;
	GAMERECT atRect[2];
	int nCount;
	UNIT *hResult;
	int nTries;
	DWORD dwClassId;
	COLPOINT tSpot;
	UNIT *hNew;
	int nGroup;
	BOOL fFound;
	int nStep;
	int nDir;

	ptTxt = ObjTblsGetObject(7);
#line 2389
	D2ASSERT(bDensity <= 128);
	nCreated = 0;
	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	if ((DWORD)SeedRoll(ptSeed, 100) > wChance)
		return NULL;
	DungeonRoomCopyRects(hRoom, atRect);
	nCount = (((atRect[0].nWidth * atRect[0].nHeight) >> 7) * bDensity) >> 8;
	hResult = NULL;
	nTries = nCount * 2;
	while (nCount > 0 && nTries > 0)
	{
		if (SeedRoll(ptSeed, 3))
			dwClassId = 7;
		else
			dwClassId = 11;
		tSpot.nX = OBJ_RAND(ptSeed, atRect[0].nWidth) + atRect[0].nX;
		tSpot.nY = OBJ_RAND(ptSeed, atRect[0].nHeight) + atRect[0].nY;
		if (ObjectSpawnClearSmallI(hRoom, ptTxt->SizeX, ptTxt->SizeY, &tSpot, atRect))
		{
#line 2445
			D2ASSERT(hRoom);
			hNew = SUnitCreate(UNIT_OBJECT, dwClassId, tSpot.nX, tSpot.nY, ptGame, hRoom, 1, 0, 0);
			nGroup = 1;
			if (++nCreated >= 8)
				return hNew;
			hResult = NULL;
			fFound = TRUE;
			while (!OBJ_RAND(ptSeed, nGroup >> 1) && fFound)
			{
				nStep = 0;
				fFound = FALSE;
				while (!fFound && nStep < 15)
				{
					nDir = SeedStep(ptSeed) & 7;
					tSpot.nX += sganDirX[nDir] * ptTxt->XSpace;
					tSpot.nY += sganDirY[nDir] * ptTxt->YSpace;
					fFound = ObjectSpawnClearSmallI(hRoom, ptTxt->SizeX, ptTxt->SizeY, &tSpot, atRect);
					nStep++;
				}
				if (fFound)
				{
					if (SeedRoll(ptSeed, 4))
						dwClassId = 7;
					else
						dwClassId = 11;
					hResult = SUnitCreate(UNIT_OBJECT, dwClassId, tSpot.nX, tSpot.nY, ptGame, hRoom, 1, 0, 0);
					nCreated++;
					nGroup++;
					if (nCreated >= 8)
						return hResult;
				}
			}
			nCount--;
		}
		nTries--;
	}
	return hResult;
}

UNIT *__fastcall ObjectPopulateGrouped(GAME *ptGame, GAMEROOM *hRoom, BYTE bDensity, int nClass, WORD wChance)
{
	OBJECTSTXT *ptTxt;
	D2SEED *ptSeed;
	int nCreated;
	GAMERECT atRect[2];
	int nCount;
	int nTries;
	UNIT *hResult;
	int nLimitBase;
	int nSpawn;
	COLPOINT tSpot;
	int nGroup;
	BOOL fFound;
	int nStep;
	int nLimit;
	int nDir;

	ptTxt = ObjTblsGetObject(nClass);
#line 2519
	D2ASSERT(bDensity <= 128);
	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	if (SeedStep(ptSeed) % 100 > wChance)
		return NULL;
	nCreated = 0;
	DungeonRoomCopyRects(hRoom, atRect);
	nCount = (((atRect[0].nWidth * atRect[0].nHeight) >> 7) * bDensity) >> 8;
	nTries = nCount * 2;
	hResult = NULL;
	if (nCount > 0)
		nLimitBase = nCount * 4;
	while (nCount > 0 && nTries > 0)
	{
		nSpawn = nClass;
		if (nClass != 46)
			nSpawn = sganCluster04[OBJ_RAND(ptSeed, sgnCluster04)];
		tSpot.nX = OBJ_RAND(ptSeed, atRect[0].nWidth) + atRect[0].nX;
		tSpot.nY = OBJ_RAND(ptSeed, atRect[0].nHeight) + atRect[0].nY;
		if (ObjectSpawnClearSmallI(hRoom, ptTxt->SizeX, ptTxt->SizeY, &tSpot, atRect))
		{
			if (nSpawn != 46)
				nSpawn = sganCluster04[OBJ_RAND(ptSeed, sgnCluster04)];
#line 2566
			D2ASSERT(hRoom);
			SUnitCreate(UNIT_OBJECT, nSpawn, tSpot.nX, tSpot.nY, ptGame, hRoom, 1, 0, 0);
			nGroup = 1;
			hResult = NULL;
			fFound = TRUE;
			while (!OBJ_RAND(ptSeed, nGroup >> 1) && fFound)
			{
				nStep = 0;
				fFound = FALSE;
				nLimit = nLimitBase < 4 ? 4 : nLimitBase;
				while (!fFound && nStep < nLimit)
				{
					nDir = SeedStep(ptSeed) & 7;
					tSpot.nX += sganDirX[nDir] * ptTxt->XSpace;
					tSpot.nY += sganDirY[nDir] * ptTxt->YSpace;
					fFound = ObjectSpawnClearSmallI(hRoom, ptTxt->SizeX, ptTxt->SizeY, &tSpot, atRect);
					nStep++;
				}
				if (fFound)
				{
					hResult = SUnitCreate(UNIT_OBJECT, nSpawn, tSpot.nX, tSpot.nY, ptGame, hRoom, 1, 0, 0);
					if (hResult && ++nCreated >= 8)
						return hResult;
					nGroup++;
				}
			}
			nCount--;
			nLimitBase -= 4;
		}
		nTries--;
	}
	return hResult;
}

static BOOL __fastcall ObjectThemeNone(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect)
{
	return TRUE;
}

static OBJTHEME sgatThemes[7] =
{
	{ FALSE, NULL },
	{ TRUE, ObjectThemeNone },
	{ TRUE, ObjectThemeFill },
	{ FALSE, NULL },
	{ TRUE, ObjectThemeItems },
	{ TRUE, ObjectThemeArmorStands },
	{ TRUE, ObjectThemeWeaponRacks },
};

BOOL __fastcall ObjectThemeFill(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect)
{
	DWORD dwXEnd;
	DWORD dwYEnd;
	int nCreated;
	OBJECTSTXT *ptTxt;
	D2SEED *ptSeed;
	DWORD dwX;
	DWORD dwY;
	int nSpawn;

	dwXEnd = ptRect->nX + ptRect->nWidth + 1;
	nCreated = 0;
	dwYEnd = ptRect->nY + ptRect->nHeight + 1;
	ptTxt = ObjTblsGetObject(7);
	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	for (dwX = ptRect->nX; dwX < dwXEnd; dwX += 2)
	{
		for (dwY = ptRect->nY; dwY < dwYEnd; dwY += 2)
		{
			if (SeedRoll(ptSeed, 4))
				nSpawn = 7;
			else
				nSpawn = 11;
			if (ObjectSpawnClearAtI(hRoom, ptTxt->SizeX, ptTxt->SizeY, dwX, dwY, ptRect))
			{
#line 2696
				D2ASSERT(hRoom);
				SUnitCreate(UNIT_OBJECT, nSpawn, dwX, dwY, ptGame, hRoom, 1, 0, 0);
				if (++nCreated >= 32)
					return TRUE;
			}
		}
	}
	return TRUE;
}

BOOL __fastcall ObjectThemeItems(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect)
{
	DWORD dwXEnd;
	DWORD dwYEnd;
	int nCreated;
	DWORD dwX;
	DWORD dwY;
	COLPOINT tPoint;

	dwXEnd = ptRect->nX + (ptRect->nWidth > 12 ? 12 : ptRect->nWidth);
	dwYEnd = ptRect->nY + (ptRect->nHeight > 12 ? 12 : ptRect->nHeight);
	nCreated = 0;
	for (dwX = ptRect->nX + 1; dwX < dwXEnd; dwX += 2)
	{
		for (dwY = ptRect->nY + 1; dwY < dwYEnd; dwY += 2)
		{
			tPoint.nX = dwX;
			tPoint.nY = dwY;
			if (ObjectSpawnClearAtI(hRoom, 1, 1, tPoint.nX, tPoint.nY, ptRect))
			{
				ITEMSDropRandom(ptGame, hRoom, &tPoint, NULL);
				if (++nCreated >= 32)
					return TRUE;
			}
		}
	}
	return TRUE;
}

static int sganRowClasses[4] = { 104, 105, 106, 107 };
static int sgnRows = 2;
static BYTE sgbDensity = 64;

BOOL __fastcall ObjectThemeArmorStands(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect)
{
	ObjectThemeRow(ptGame, hRoom, ptRect, 0);
	return TRUE;
}

static void __fastcall ObjectThemeRow(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect, int nRow)
{
	D2SEED *ptSeed;
	int nOdd;
	int nBase;
	OBJECTSTXT *ptTxt;
	DWORD dwXEnd;
	DWORD dwYEnd;

	if (nRow >= sgnRows)
		return;
	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	nOdd = SeedStep(ptSeed) & 1;
	nBase = nRow * 2;
	ptTxt = ObjTblsGetObject(sganRowClasses[nBase + nOdd]);
	dwXEnd = ptRect->nWidth + ptRect->nX - ptTxt->SizeX;
	dwYEnd = ptRect->nHeight + ptRect->nY - ptTxt->SizeY;
	if (!nOdd)
	{
		int nX;
		int nY;

		nY = ptRect->nY + 1;
		nX = ptRect->nX + ptTxt->SizeX;
		for (; (DWORD)nX < dwXEnd; nX += ptTxt->SizeX * 2)
		{
			if (ObjectSpawnClearXYI(hRoom, ptTxt->SizeY, nX, nY, ptTxt->SizeX, ptRect))
			{
#line 2834
				D2ASSERT(hRoom);
				SUnitCreate(UNIT_OBJECT, sganRowClasses[nBase], nX, nY, ptGame, hRoom, 1, 0, 0);
			}
		}
		return;
	}
	{
		int nX;
		int nY;

		nX = ptRect->nX + 1;
		for (nY = ptRect->nY + ptTxt->SizeY; (DWORD)nY < dwYEnd; nY += ptTxt->SizeY * 2)
		{
			if (ObjectSpawnClearXYI(hRoom, ptTxt->SizeY, nX, nY, ptTxt->SizeX, ptRect))
			{
#line 2853
				D2ASSERT(hRoom);
				SUnitCreate(UNIT_OBJECT, sganRowClasses[nBase + nOdd], nX, nY, ptGame, hRoom, 1, 0, 0);
			}
		}
	}
}

BOOL __fastcall ObjectThemeWeaponRacks(GAME *ptGame, GAMEROOM *hRoom, GAMERECT *ptRect)
{
	ObjectThemeRow(ptGame, hRoom, ptRect, 1);
	return TRUE;
}

static __inline BOOL ObjectRunTheme(GAME *ptGame, GAMEROOM *hRoom, DWORD dwThemes, OBJRGNLEVEL *ptRgn)
{
	D2SEED *ptSeed;
	int nRoll;
	int nChance;
	GAMERECT atRect[2];
	int anThemes[7];
	int nThemes;
	int nTheme;
	DWORD dwBit;
	int i;

	if (ptRgn->nRooms < ptRgn->field_0c * 10)
		return FALSE;
	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	nRoll = SeedRoll(ptSeed, 100);
	nChance = 0;
	if (ptRgn->nRoomsPopulated > ptRgn->nRooms / 2)
		nChance = 5;
	if (ptRgn->nRoomsPopulated > ptRgn->nRooms - ptRgn->nRooms / 4)
		nChance += 5;
	if (nRoll >= nChance + 12)
		return FALSE;
	DungeonRoomCopyRects(hRoom, atRect);
	memset(anThemes, 0, sizeof(anThemes));
	nThemes = 0;
	for (dwBit = 1, nTheme = 1, i = 7; i; dwBit <<= 1, nTheme++, i--)
		if (dwThemes & dwBit)
			anThemes[nThemes++] = nTheme;
	nTheme = anThemes[i = SeedRoll(ptSeed, nThemes)];
	if (i < nThemes && nTheme < nThemes && sgatThemes[nTheme].fEnabled && sgatThemes[nTheme].pfnTheme)
		return sgatThemes[nTheme].pfnTheme(ptGame, hRoom, atRect);
	return FALSE;
}

static BOOL ObjectCountRoom(GAME *ptGame, LEVELDATAREC *ptLevelData, GAMEROOM *hRoom)
{
	int eLevelId;
	OBJRGNLEVEL *ptRgn;

	if (DungeonRoomHasExitFlags(hRoom))
		return FALSE;
	eLevelId = DungeonRoomGetLevelIdChecked(hRoom);
	ptRgn = ObjectRgnGetLevel(ptGame, eLevelId);
	if (!eLevelId)
		return FALSE;
	if (DungeonRoomGetOutdoorFlag(hRoom))
		return FALSE;
	if (eLevelId >= sgptDataTables->nLevelData)
		return FALSE;
	if (DungeonRoomIsTown(hRoom))
		return FALSE;
	if (ptRgn->nRooms == 2147483647)
		ptRgn->nRooms = DungeonActCountLevelRooms(ptGame->ptAct[ptRgn->bAct], eLevelId);
	ptRgn->nRoomsPopulated++;
	if (ptLevelData->Themes && ObjectRunTheme(ptGame, hRoom, ptLevelData->Themes, ptRgn) == TRUE)
		return FALSE;
	return TRUE;
}

void __fastcall ObjectPopulateRoom(GAME *ptGame, GAMEROOM *hRoom)
{
	LEVELDATAREC *ptLevelData;
	OBJRGNLEVEL *ptRgn;
	D2SEED *ptSeed;
	int nPick;
	int nRoll;
	int i;
	int nGroup;
	OBJGROUPTXT *ptObjectGroup;
	int nSum;
	int ObjIdx;
	int nObjClass;
	OBJECTSTXT *ptObjectType;

	ptLevelData = LvlTblsGetLevelData(DungeonRoomGetLevelId(hRoom));
#line 3052
	D2ASSERT(ptLevelData != NULL);
	if (!ObjectCountRoom(ptGame, ptLevelData, hRoom))
		return;
	if (hRoom)
		ptSeed = &hRoom->tSeed;
	else
		ptSeed = NULL;
	for (i = 0; i < 8; i++)
	{
		nGroup = ptLevelData->ObjGrp[i];
		nRoll = SeedRoll(ptSeed, 100);
		ptRgn = ObjectRgnGetLevel(ptGame, DungeonRoomGetLevelIdChecked(hRoom));
		if (ptRgn->nRooms > 0 && (ptRgn->nRoomsPopulated << 7) / ptRgn->nRooms > 96 && ptRgn->nHealthShrines == 0)
		{
			ptObjectType = ObjTblsGetObject(nGroup);
			if (ptObjectType->SubClass)
				nRoll = 100;
		}
		if (!nGroup || nRoll > ptLevelData->ObjPrb[i])
			continue;
		ptObjectGroup = ObjTblsGetObjGroup(nGroup);
		if (ptObjectGroup == NULL)
			return;
		nPick = SeedRoll(ptSeed, 100);
		nSum = 0;
		for (ObjIdx = 0; ObjIdx < 8; ObjIdx++)
		{
			nObjClass = ptObjectGroup->ID[ObjIdx];
			if (!nObjClass)
				break;
			nSum += ptObjectGroup->PROB[ObjIdx];
			ptObjectType = ObjTblsGetObject(nObjClass);
			if (nPick >= nSum || ptObjectType->Gore > sgbMaxGore)
				continue;
#line 3139
			D2ASSERT(ptObjectType->bPopulateFunction < sizeof(sgPopulateTable)/sizeof(PTOBJECTADDTOGAME));
			if (sgPopulateTable[ptObjectType->bPopulateFunction])
			{
#line 3142
				D2ASSERTCODE(sgPopulateTable[ptObjectType->bPopulateFunction]);
#line 3143
				D2ASSERT(ptObjectGroup->bDensity[ObjIdx] < 128);
				sgPopulateTable[ptObjectType->bPopulateFunction](ptGame, hRoom, ptObjectGroup->bDensity[ObjIdx], nObjClass, 100);
			}
			break;
		}
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00552830, 00552840, 005528e0): the only users of sgbDensity; lines 3197 - 3244 behind ObjectPopulateRoom's 3139 - 3143, which are 1.10's */
void __fastcall ObjectSetDensity(BYTE bDensity)
{
	sgbDensity = bDensity;
}

void __fastcall ObjectPopulateClass(GAME *ptGame, GAMEROOM *hRoom, int nObjClass)
{
	OBJECTSTXT *ptObjectType;

	if (!DungeonRoomGetLevelIdChecked(hRoom))
		return;
	ptObjectType = ObjTblsGetObject(nObjClass);
#line 3197
	D2ASSERT(ptObjectType->bPopulateFunction < sizeof(sgPopulateTable)/sizeof(PTOBJECTADDTOGAME));
	if (sgPopulateTable[ptObjectType->bPopulateFunction])
	{
#line 3200
		D2ASSERTCODE(sgPopulateTable[ptObjectType->bPopulateFunction]);
		sgPopulateTable[ptObjectType->bPopulateFunction](ptGame, hRoom, sgbDensity, nObjClass, 100);
	}
}

void __fastcall ObjectPopulateGroup(GAME *ptGame, GAMEROOM *hRoom, int nGroup)
{
	OBJGROUPTXT *ptObjectGroup;
	OBJECTSTXT *ptObjectType;
	D2SEED *ptSeed;
	int nPick;
	int nSum;
	int ObjIdx;
	int nObjClass;

	if (!DungeonRoomGetLevelIdChecked(hRoom))
		return;
	ptObjectGroup = ObjTblsGetObjGroup(nGroup);
	ptSeed = ObjectRgnGetSeed(ptGame, hRoom);
	if (ptObjectGroup == NULL)
		return;
	nPick = SeedRoll(ptSeed, 100);
	nSum = 0;
	for (ObjIdx = 0; ObjIdx < 8; ObjIdx++)
	{
		nObjClass = ptObjectGroup->ID[ObjIdx];
		if (!nObjClass)
			break;
		nSum += ptObjectGroup->PROB[ObjIdx];
		if (nPick >= nSum)
			continue;
		ptObjectType = ObjTblsGetObject(nObjClass);
#line 3240
		D2ASSERT(ptObjectType->bPopulateFunction < sizeof(sgPopulateTable)/sizeof(PTOBJECTADDTOGAME));
		if (sgPopulateTable[ptObjectType->bPopulateFunction])
		{
#line 3243
			D2ASSERTCODE(sgPopulateTable[ptObjectType->bPopulateFunction]);
#line 3244
			D2ASSERT(ptObjectGroup->bDensity[ObjIdx] < 128);
			sgPopulateTable[ptObjectType->bPopulateFunction](ptGame, hRoom, ptObjectGroup->bDensity[ObjIdx], nObjClass, 100);
		}
		break;
	}
}

void __fastcall ObjectFreeUnit(GAME *ptGame, UNIT *hObject)
{
	if (hObject != NULL && hObject->ptChatNode)
		ChatNodeFree(ptGame->pMemPool, hObject->ptChatNode);
	ObjectFreeLinks(ptGame, (OBJLINKS *)UnitGetObjectLinks(hObject));
	EventUnitFree(ptGame, hObject);
}

void __fastcall ObjectFreeAll(GAME *ptGame)
{
	UNIT **phBucket;
	int nBuckets;
	UNIT *hUnit;
	UNIT *hNext;

	phBucket = ptGame->pUnitList[UNIT_OBJECT];
	for (nBuckets = NUM_OBJECT_BUCKETS; nBuckets; nBuckets--, phBucket++)
	{
		for (hUnit = *phBucket; hUnit; )
		{
			hNext = hUnit;
			hUnit = SUnitGetNextInList(hNext);
			SUnitFree(ptGame, hNext);
		}
	}
}

BYTE __fastcall ObjectRegenerateMax(OBJECTSTXT *ptTypeData)
{
	return (BYTE)(ptTypeData->Param[2] << 1);
}

BYTE __fastcall ObjectRegenerateModes(void)
{
	return 2;
}

void __fastcall ObjectEvalSetLinkValue(UNIT *hObject, int nValue)
{
	OBJLINKS *ptLinks;

	ptLinks = (OBJLINKS *)UnitGetObjectLinks(hObject);
	if (ptLinks)
		ptLinks->nValue = nValue;
}

int __fastcall ObjectEvalGetLinkValue(UNIT *hObject)
{
	OBJLINKS *ptLinks;

	ptLinks = (OBJLINKS *)UnitGetObjectLinks(hObject);
	if (ptLinks)
		return ptLinks->nValue;
	return -1;
}
