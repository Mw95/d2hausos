#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\QUEST\\QuestsFX.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"

#define NUM_QUEST_TRIGGERS 20

typedef void(__fastcall *PFNQUESTTRIGGER)(void);

struct QUESTFXLIGHT
{
	DWORD dwActive;
	int nIntensity;
	BYTE bRed;
	BYTE bGreen;
	BYTE bBlue;
	BYTE unobserved_0b[1];
	int nRiseFrames;
	int nFallFrames;
	int nHoldFrames;
	int nTotalFrames;
	int nFrame;
	int nAngle;
	int nLevelId;
	BOOL fLocked;
};

int sgnDenOfEvilLightFrame = -1;
int sgnDiabloLightFrame = -1;
DWORD sgdwDiabloId = 0xFFFFFFFF;
QUESTFXLIGHT sgtQuestLight = {0};
DWORD sgdw10139458 = 0;
BOOL sgfDenOfEvilLightDone = 0;
BOOL sgfDiabloLight = 0;
DWORD sgdwGameEndsTime = 0;
static BOOL sgfQuestTrigger19 = 0;
static BOOL sgfQuestMissile639Done = 0;

static void __fastcall QuestsFXAddDenOfEvilMissiles(GAMEROOM *hRoom);
static void __fastcall QuestsFXOnCairnStones(void);
static void __fastcall QuestsFXOnDenOfEvilLight(void);
static void __fastcall QuestsFXOnHoradricStaff(void);
static void __fastcall QuestsFXOnTaintedSun(void);
static void __fastcall QuestsFXOnDiabloAppears(void);
static void __fastcall QuestsFXOnHellforge(void);
static void __fastcall QuestsFXOnDiabloDeathLight(void);
static void __fastcall QuestsFXOnTrigger16(void);
static void __fastcall QuestsFXOnTrigger17(void);
static void __fastcall QuestsFXOnTrigger19(void);

PFNQUESTTRIGGER sgapfnQuestTriggers[NUM_QUEST_TRIGGERS] =
	{
		QuestsFXOnDenOfEvilLight,
		QuestsFXOnCairnStones,
		NULL,
		QuestsFXOnHoradricStaff,
		NULL,
		NULL,
		QuestsFXOnTaintedSun,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		QuestsFXOnDiabloAppears,
		QuestsFXOnDiabloDeathLight,
		QuestsFXOnHellforge,
		NULL,
		QuestsFXOnTrigger16,
		QuestsFXOnTrigger17,
		NULL,
		QuestsFXOnTrigger19,
};

void __fastcall QuestsFXStartLight(int nFadeOut, int nHold, int nFadeIn, int nLevel, BOOL fForce)
{
	int i;

	if (sgtQuestLight.fLocked && !fForce)
		return;
	for (i = 0; i < (int)(sizeof(QUESTFXLIGHT) / sizeof(DWORD)); i++)
		((DWORD *)&sgtQuestLight)[i] = 0;
	sgtQuestLight.dwActive = 1;
#line 103
	D2ASSERT(nFadeOut);
	sgtQuestLight.nRiseFrames = nFadeOut;
	sgtQuestLight.nHoldFrames = nHold;
	if (!nFadeIn)
		nFadeIn = 25;
	sgtQuestLight.nFallFrames = nFadeIn;
	sgtQuestLight.nTotalFrames = nFadeOut + nHold + nFadeIn;
	sgtQuestLight.nLevelId = nLevel;
}

static void __fastcall QuestsFXOnCairnStones(void)
{
	UNIT *ptPlayer, *ptObject;
	GAMEROOM *hRoom;
	int nX, nY, nHold;
	const MISSILESTXT *ptMissile;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	ptObject = UnitFindsTestUnitNearRoom(hRoom, 2, 17);
	if (!ptObject)
		return;
	nX = ClientUnitGetX(ptObject);
	nY = ClientUnitGetY(ptObject);
	MissileSpawnAtPosition(ptPlayer, MISSILE_CAIRNSTONES, nX, nY, 0, 1);
	ptMissile = (const MISSILESTXT *)DataTblsGetMissiles(MISSILE_CAIRNSTONES);
	nHold = ptMissile->nRange - 2 * ptMissile->Param[0];
	QuestsFXStartLight(ptMissile->Param[0], nHold, ptMissile->Param[0], LEVEL_ACT_1_WILDERNESS_3, TRUE);
}
static void __fastcall QuestsFXOnDenOfEvilLight(void)
{
	sgnDenOfEvilLightFrame = 0;
}

static void __fastcall QuestsFXOnHoradricStaff(void)
{
	UNIT *ptPlayer, *ptObject, *ptMissile;
	GAMEROOM *hRoom;
	int nX, nY;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	ptObject = UnitFindsTestUnitNearRoom(hRoom, 2, 152);
	if (!ptObject)
		return;
	SoundSongScheduleQuest(4690, 0, 725, 1, 0, 0, 0);
	nX = ClientUnitGetX(ptObject);
	nY = ClientUnitGetY(ptObject);
	ptMissile = MissileSpawnAtPosition(ptPlayer, MISSILE_HORADRICSTAFF, nX, nY, 0, 1);
	if (ptMissile)
	{
		ParticleSetPlace(ptMissile, 0, 0, 40);
		ParticleSetSpeed(ptMissile, 0, 0, 512, 0);
		ParticleSetEnd(ptMissile, 0, 0, 70, 0);
		ParticleSetEndFromBelow(ptMissile, 1);
	}
	GfxUnitAddOverlay(ptObject, 181, 2, 0, 0, 0, 0, 0);
	GfxLoadMonsterClassSets(211, 1);
}

static void __fastcall QuestsFXOnTaintedSun(void)
{
	UNIT *ptPlayer, *ptObject, *ptMissile;
	GAMEROOM *hRoom;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	ptObject = UnitFindsTestUnitNearRoom(hRoom, 2, 149);
	if (!ptObject)
		return;
	ptMissile = MissileSpawnAtPosition(ptPlayer, MISSILE_TAINTEDSUNCONTROL, ClientUnitGetX(ptObject), ClientUnitGetY(ptObject), 0, 1);
	if (ptMissile)
		MissileSetScratchSecond(ptMissile, UnitGetId(ptObject));
}

static void __fastcall QuestsFXOnDiabloAppears(void)
{
	UNIT *ptPlayer;
	GAMEROOM *hRoom;
	int nX, nY;

	sgfDiabloLight = 1;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	if (DungeonRoomGetLevelId(hRoom) != 108)
		return;
	nX = ClientUnitGetX(ptPlayer);
	nY = ClientUnitGetY(ptPlayer);
	MissileSpawnAtPosition(ptPlayer, MISSILE_DIABLO_APPEARS, nX, nY, 0, 1);
	GfxLoadMonsterClassSets(243, 1);
}

static void __fastcall QuestsFXOnHellforge(void)
{
	UNIT *ptPlayer, *ptObject, *ptMissile;
	GAMEROOM *hRoom;
	int nX, nY;

	ptPlayer = UnitGetControlUnit();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	ptObject = UnitFindsTestUnitNearRoom(hRoom, 2, 376);
	if (!ptObject)
		return;
	SoundSongScheduleQuest(4689, 0, 350, 0, 0, 0, 0);
	SoundInstCreateOrReuse(35, ptObject, 0, 0, 0);
	nX = ClientUnitGetX(ptObject);
	nY = ClientUnitGetY(ptObject);
	ptMissile = MissileSpawnAtPosition(ptPlayer, MISSILE_HFCONTROL, nX, nY, 0, 1);
	if (!ptMissile)
		return;
	MissileSetScratchFirst(ptMissile, UnitGetId(ptObject));
	MissileSetScratchSecond(ptMissile, 0);
}

static void __fastcall QuestsFXOnDiabloDeathLight(void)
{
	DWORD dwTime;

	dwTime = AsyncDataGetTime();
	sgnDiabloLightFrame = 0;
	sgdwGameEndsTime = dwTime + 90;
}

void __fastcall QuestsFXOnMonster479Death(UNIT *ptUnit)
{
	UNIT *ptNew;

	if (!ptUnit)
		return;
	ptNew = MissileSpawnAtPosition(ptUnit, 602, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
	if (ptNew)
		MissileSetScratchFirst(ptNew, 25);
}

static void __fastcall QuestsFXOnTrigger16(void)
{
	UNIT *ptPlayer;
	GAMEROOM *hRoom;
	UNIT *ptObject;
	UNIT *ptMissile;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	ptObject = UnitFindsTestUnitNearRoom(hRoom, UNIT_OBJECT, 460);
	if (!ptObject)
		return;
	ptMissile = MissileSpawnAtPosition(ptPlayer, 528, ClientUnitGetX(ptObject), ClientUnitGetY(ptObject), 0, 1);
	if (ptMissile)
		MissileSetScratchFirst(ptMissile, 25);
}

static void __fastcall QuestsFXOnTrigger17(void)
{
	UNIT *ptPlayer;
	GAMEROOM *hRoom;
	UNIT *ptMonster;
	int nX;
	int nY;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	ptMonster = UnitFindsTestUnitNearRoom(hRoom, UNIT_MONSTER, 526);
	if (!ptMonster)
		return;
	nX = ClientUnitGetX(ptMonster);
	nY = ClientUnitGetY(ptMonster);
	MissileSpawnAtPosition(ptPlayer, 606, nX, nY, 0, 1);
	MissileSpawnAtPosition(ptPlayer, 603, nX, nY, 0, 1);
	ptMonster->dwFlags |= 262144;
}

static void __fastcall QuestsFXOnTrigger19(void)
{
	sgfQuestTrigger19 = TRUE;
}

void __fastcall QuestsFXOnMonster540To542Death(UNIT *ptUnit)
{
	CMISSILEARGS tCreate;
	UNIT *ptObject;
	UNIT *ptNew;
	DWORD dwObject;
	int i;

	if (!ptUnit)
		return;
	switch (ptUnit->dwClassId)
	{
	case 540:
		dwObject = 475;
		break;
	case 541:
		dwObject = 476;
		break;
	case 542:
		dwObject = 474;
		break;
	default:
		return;
	}
	ptObject = UnitFindsTestUnitNearRoom(UnitGetPathRoom(ptUnit), UNIT_OBJECT, dwObject);
	if (!ptObject)
		return;
	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tCreate)[i] = 0;
	tCreate.dwFlags = 1056;
	tCreate.dwMissile = 541;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nDX = ClientUnitGetX(ptObject);
	tCreate.nDY = ClientUnitGetY(ptObject);
	tCreate.nLevel = 1;
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
		MissileSetScratchFirst(ptNew, UnitGetId(ptObject));
}

void __fastcall QuestsFX10022e20(int eTrigger)
{
	PFNQUESTTRIGGER pfnTrigger;

#line 473
	D2ASSERT(eTrigger < 32);
#line 474
	D2ASSERT(eTrigger < NUM_QUEST_TRIGGERS);
	sgdw10139458 |= 1 << eTrigger;
	pfnTrigger = sgapfnQuestTriggers[eTrigger];
	if (pfnTrigger)
		pfnTrigger();
}

void __fastcall QuestsFXOnBloodravenDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	int i;

	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwMissile = 284;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
		MissileSetScratchFirst(ptMissile, 50);
	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwMissile = 296;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
	tArgs.dwMissile = 293;
	MissileSpawnFromArgs(&tArgs);
}

void __fastcall QuestsFXOnCountessDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	UNIT *ptObject, *ptMissile;
	int nX, nY;
	int i;

	ptObject = UnitFindsTestUnitNearRoom(UnitGetPathRoom(ptUnit), 2, 371);
	if (ptObject)
	{
		nX = ClientUnitGetX(ptObject);
		nY = ClientUnitGetY(ptObject);
	}
	else
	{
		nX = ClientUnitGetX(ptUnit) - 15;
		nY = ClientUnitGetY(ptUnit) - 15;
	}
	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwFlags = 1056;
	tArgs.dwMissile = 291;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
	ptMissile = MissileSpawnAtPosition(ptUnit, MISSILE_TOWERCHESTSPAWNER, nX, nY, 0, 1);
	if (ptMissile)
		MissileSetScratchSecond(ptMissile, 0);
}

void __fastcall QuestsFXOnCompellingOrbDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	UNIT *ptObject, *ptMissile;
	int nX, nY;
	int i;

	ptObject = UnitFindsTestUnitNearRoom(UnitGetPathRoom(ptUnit), 2, 386);
	if (ptObject)
	{
		SoundSongScheduleQuest(4687, 0, 350, 0, 0, 0, 0);
		nX = ClientUnitGetX(ptObject);
		nY = ClientUnitGetY(ptObject);
	}
	else
	{
		nX = ClientUnitGetX(ptUnit) - 15;
		nY = ClientUnitGetY(ptUnit) - 15;
	}
	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwFlags = 1056;
	tArgs.dwMissile = 368;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	tArgs.nLevel = 1;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile && ptObject)
		MissileSetScratchFirst(ptMissile, ptObject->dwId);
}

void __fastcall QuestsFXOnMephistoDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	int i;

	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwMissile = 299;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
	{
		MissileSetScratchFirst(ptMissile, 75);
		MissileSetScratchSecond(ptMissile, 75);
	}
	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.hSource = ptUnit;
	tArgs.nLevel = 1;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.dwMissile = 358;
	MissileSpawnFromArgs(&tArgs);
	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwMissile = 306;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
}

void __fastcall QuestsFXOnAndarielDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	int i;

	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwMissile = 307;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
}

void __fastcall QuestsFXOnRadamentDeath(UNIT *ptUnit)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetControlUnit();
	MissileSpawnAtPosition(ptPlayer, MISSILE_RADAMENTDEATH, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
}

void __fastcall QuestsFXOnMaggotQueenSequence(UNIT *ptUnit)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetControlUnit();
	MissileSpawnAtPosition(ptPlayer, MISSILE_QUEENDEATHCENTER, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
}

void __fastcall QuestsFXOnDurielDeath(UNIT *ptUnit)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetControlUnit();
	MissileSpawnAtPosition(ptPlayer, MISSILE_DURIELDEATHCONTROL, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
}

void __fastcall QuestsFXOnIzualDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	int i;

	SoundSongScheduleQuest(4691, 0, 250, 0, 0, 0, 0);
	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwMissile = 379;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
}

void __fastcall QuestsFXOnDiabloDeath(UNIT *ptUnit)
{
	sgdwDiabloId = UnitGetId(ptUnit);
}

void __fastcall QuestsFXOnMonster544Death(void)
{
	UNIT *ptPlayer;
	UNIT *ptTarget;

	ptPlayer = UnitGetPlayer();
	ptTarget = UnitFindsTestUnitNearRoom(UnitGetPathRoom(ptPlayer), UNIT_MONSTER, 544);
	if (ptTarget)
		MissileSpawnAtPosition(ptPlayer, 625, ClientUnitGetX(ptTarget), ClientUnitGetY(ptTarget), 0, 1);
}

void __fastcall QuestsFXOnMonster521Create(UNIT *ptUnit)
{
	UNIT *ptMissile;

	ptMissile = UnitFindsTestUnitNearRoom(UnitGetPathRoom(ptUnit), UNIT_MISSILE, 625);
	if (!ptMissile)
		return;
	ParticleCreateOnUnit(ptUnit);
	ParticleSetPlace(ptUnit, 0, 0, 300);
	ParticleSetSpeed(ptUnit, 0, 0, -2, 1);
	ParticleSetEnd(ptUnit, 0, 0, 5, 0);
	ParticleSetEndFromBelow(ptUnit, 0);
	MissileSetScratchSecond(ptMissile, 1);
	QuestsFXOnPlayerRoomChange(UnitGetControlRoom());
}

int __fastcall QuestsFXGetRoomLight(GAMEROOM *hRoom, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue)
{
	int nLevel;

	nLevel = DungeonRoomGetLevelId(hRoom);
	if (nLevel != 8)
	{
		if (nLevel > 106 && nLevel <= 108)
		{
			if (sgfDiabloLight && sgnDiabloLightFrame == -1)
			{
				*pbRed = 255;
				*pbGreen = 64;
				*pbBlue = 48;
				return 160;
			}
			return 0;
		}
		*pbRed = sgtQuestLight.bRed;
		*pbGreen = sgtQuestLight.bGreen;
		*pbBlue = sgtQuestLight.bBlue;
		return sgtQuestLight.nIntensity;
	}
	if (!sgfDenOfEvilLightDone && QuestsGetState(0, 1))
	{
		*pbRed = 255;
		*pbGreen = 64;
		*pbBlue = 48;
		if (sgnDenOfEvilLightFrame == -1)
			return 80;
		return (int)(__int64)(D2QSSocketCosine((sgnDenOfEvilLightFrame << 7) / 30) * 80.0f);
	}
	return 0;
}

void __fastcall QuestsFXUpdateNewRoom(GAMEROOM *hRoom)
{
#line 836
	D2ASSERT(hRoom);
	if (DungeonRoomGetLevelId(hRoom) == 8 && sgfDenOfEvilLightDone)
		QuestsFXAddDenOfEvilMissiles(hRoom);
}

static void __fastcall QuestsFXAddDenOfEvilMissiles(GAMEROOM *hRoom)
{
	UNIT *ptPlayer;
	CMISSILEARGS tArgs;
	GAMERECT atCoords[2];
	int nMade, nTry;
	int nX, nY;
	int i;
	D2SEED *pSeed;

	ptPlayer = UnitGetControlUnit();
	if (!ptPlayer)
		return;
	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwFlags = 8195;
	tArgs.hSource = ptPlayer;
	tArgs.nSkill = 0;
	tArgs.nLevel = 1;
	tArgs.dwMissile = 287;
	DungeonRoomCopyRects(hRoom, atCoords);
	nMade = 0;
	pSeed = &ptPlayer->tSeed;
	for (nTry = 0; nMade < 3; nTry++)
	{
		if (nTry >= 25)
			break;
		nX = atCoords[0].nX + ClientSeedRand(pSeed, atCoords[0].nWidth);
		nY = atCoords[0].nY + ClientSeedRand(pSeed, atCoords[0].nHeight);
		tArgs.nX = nX;
		tArgs.nY = nY;
		if (!CollisnTestPoint(hRoom, nX, nY, 5))
			MissileSpawnFromArgs(&tArgs);
		else
			nMade--;
		nMade++;
	}
}

void __fastcall QuestsFXUpdate(void)
{
	DWORD dwLight;
	int nFrame;
	GAMEROOM *hRoom;
	int nLevel;
	GAMEROOM *ptRoom;
	int i;

	if (sgtQuestLight.dwActive)
	{
		dwLight = 0;
		DLightMapGetRoomColor(UnitGetControlRoom(), &dwLight, &sgtQuestLight.bRed, &sgtQuestLight.bGreen, &sgtQuestLight.bBlue, FALSE);
		if (sgtQuestLight.nFrame < sgtQuestLight.nRiseFrames)
		{
			sgtQuestLight.nIntensity = (int)(__int64)(D2QSSocketCosine(sgtQuestLight.nAngle) * dwLight);
			sgtQuestLight.nAngle = sgtQuestLight.nFrame * 128 / sgtQuestLight.nRiseFrames;
		}
		else if (sgtQuestLight.nFrame >= sgtQuestLight.nTotalFrames - sgtQuestLight.nFallFrames)
		{
			sgtQuestLight.nIntensity = (int)(__int64)(D2QSSocketCosine(sgtQuestLight.nAngle) * dwLight);
			nFrame = sgtQuestLight.nFallFrames - sgtQuestLight.nTotalFrames + sgtQuestLight.nFrame;
			if (!sgtQuestLight.nFallFrames)
				sgtQuestLight.nFallFrames = 25;
			sgtQuestLight.nAngle = 128 - nFrame * 128 / sgtQuestLight.nFallFrames;
		}
		else
			sgtQuestLight.nIntensity = 0;
		sgtQuestLight.nFrame++;
		hRoom = UnitGetControlRoom();
		nLevel = 0;
		if (hRoom)
			nLevel = DungeonRoomGetLevelId(hRoom);
		if (sgtQuestLight.nFrame > sgtQuestLight.nTotalFrames || nLevel != sgtQuestLight.nLevelId)
		{
			for (i = 0; i < (int)(sizeof(QUESTFXLIGHT) / sizeof(DWORD)); i++)
				((DWORD *)&sgtQuestLight)[i] = 0;
		}
	}
	if (!sgfDenOfEvilLightDone && sgnDenOfEvilLightFrame != -1)
	{
		sgnDenOfEvilLightFrame++;
		if (sgnDenOfEvilLightFrame >= 30)
		{
			sgfDenOfEvilLightDone = 1;
			for (ptRoom = DungeonActGetFirstRoom(ghAct); ptRoom; ptRoom = ptRoom->ptActNext)
			{
				if (DungeonRoomGetLevelId(ptRoom) == 8)
					QuestsFXAddDenOfEvilMissiles(ptRoom);
			}
		}
	}
	if (sgfDiabloLight && sgnDiabloLightFrame != -1)
	{
		sgnDiabloLightFrame++;
		if (sgnDiabloLightFrame >= 30)
		{
			sgfDiabloLight = 0;
			sgnDiabloLightFrame = -1;
		}
	}
}

void __fastcall QuestsFXOnPlayerRoomChange(GAMEROOM *hRoom)
{
	UNIT *ptPlayer;
	int nLevel;

	if (!hRoom)
		return;
	nLevel = DungeonRoomGetLevelId(hRoom);
	if (nLevel >= 131 && nLevel <= 132)
	{
		if (!sgfQuestMissile639Done && sgfQuestTrigger19)
		{
			ptPlayer = UnitGetPlayer();
			if (ptPlayer)
			{
				SkillsSpawnMissileTowardAim(ptPlayer, 639, 0, 1);
				sgfQuestMissile639Done = TRUE;
			}
		}
	}
	else
		sgfQuestMissile639Done = FALSE;
}

void __fastcall QuestsFXDrawGameEndsText(void)
{
	int nNow;
	UNIT *ptUnit;
	DWORD dwFont;
	int nWidth;
	int nX;
	int nLeft;

	nNow = AsyncDataGetTime();
	if (!sgdwGameEndsTime || (int)sgdwGameEndsTime <= nNow)
		return;
	ptUnit = UnitGetFromId(sgdwDiabloId, UNIT_MONSTER);
	if (ptUnit && ptUnit->dwMode != 12 && (int)sgdwGameEndsTime - 70 > nNow)
		return;
	Unicode wszText[256];
	nLeft = sgdwGameEndsTime - nNow;
	Unicode::sprintf(256, wszText, StrGetStringByIndex(5097), nLeft);
	dwFont = D2WinFontSet(13);
	nWidth = D2WinFontGetTextWidth(wszText);
	nX = gnScreenWidth / 2 - nWidth / 2;
	D2WinFontDrawText(wszText, nX, 375, 9, 1);
	D2WinFontSet(dwFont);
}

void __fastcall QuestsFXInit(void)
{
	int i;

	sgnDenOfEvilLightFrame = -1;
	sgfDenOfEvilLightDone = 0;
	sgfDiabloLight = 0;
	sgdwGameEndsTime = 0;
	sgfQuestTrigger19 = 0;
	sgdwDiabloId = 0xFFFFFFFF;
	for (i = 0; i < (int)(sizeof(QUESTFXLIGHT) / sizeof(DWORD)); i++)
		((DWORD *)&sgtQuestLight)[i] = 0;
}

void __fastcall QuestsFXSetGameEndsTime(int nSeconds)
{
	if (nSeconds && nSeconds > 0 && !sgdwGameEndsTime)
		sgdwGameEndsTime = AsyncDataGetTime() + nSeconds;
}
