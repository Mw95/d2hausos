#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\QUESTS\\QuestsFX.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterUnique.h"
#include "QuestsFX.h"
#include "../SKILLS/Skills.h"

#define QUESTSFX_STAIRS		386

void __fastcall QuestsFXOnBloodravenDeath(GAME *ptGame  , UNIT *hUnit)
{
	QuestsFXAffectNear(ptGame, hUnit, 35, 25, 125, TRUE);
}

void __fastcall QuestsFXOnAncientDeath(GAME *ptGame, UNIT *hUnit)
{
}

void __fastcall QuestsFXAffectNear(GAME *ptGame  , UNIT *hUnit, int nRange, int nDelayMin  , int nDelayMax , BOOL fUndead)
{
	UNITFINDDATA tFind;
	UNITFINDARGS tArgs;
	UNIT *hFound;
	GAMEROOM *hRoom;
	BOOL fAffected;
	int nX;
	int nY;
	int nDelay;
	int i;

	hRoom = UnitGetPathRoom(hUnit);
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
#line 32
	D2ASSERT(nDelayMax);
#line 33
	D2ASSERT(nDelayMax > nDelayMin);
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.dwFlags = 1411;
	tArgs.hExcluded = hUnit;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	tArgs.nX = nX;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		hFound = tFind.phUnitsArray[i];
		if (UnitGetType(hFound) != UNIT_MONSTER)
			continue;
		fAffected = FALSE;
		if (StatsUnitGetAlignment(hFound) == 0)
			fAffected = TRUE;
		if (fUndead && !MonsterRegionUnitIsUndead(hFound))
			continue;
		if (!fAffected)
			continue;
		nDelay = SeedRoll(&hUnit->tSeed, nDelayMax - nDelayMin);
		EventAdd(ptGame, hFound, 7, ptGame->nFrame + nDelay + nDelayMin, 0, 0);
		MonsterUniqueAddMod(ptGame, hFound, 21, FALSE);
	}
	UnitFindsFreeArray(&tFind);
}

void __fastcall QuestsFXOnMephistoDeath(GAME *ptGame  , UNIT *hUnit)
{
	MISSILECREATE tCreate;

	memset(&tCreate, 0, sizeof(MISSILECREATE));
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.dwFlags = 32768;
	tCreate.eMissile = 299;
	tCreate.nLevel = 1;
	tCreate.nRange = 100;
	MissilesCreate(ptGame, &tCreate);
}

void __fastcall QuestsFXOnAndarielDeath(GAME *ptGame  , UNIT *hUnit)
{
	QuestsFXAffectNear(ptGame, hUnit, 35, 1, 51, FALSE);
}

void __fastcall QuestsFXOnRadamentDeath(GAME *ptGame  , UNIT *hUnit)
{
	int nDelayMax;
	int nY;

	nDelayMax = (MissilesGetRec(MISSILE_RADAMENTDEATH))->nRange - 100;
	if (nDelayMax < 100)
		nDelayMax = 100;
	QuestsFXAffectNear(ptGame, hUnit, 35, 40, nDelayMax, FALSE);
	nY = UnitReadY(hUnit);

	SkillsCreateMissileAt(ptGame, hUnit, 0, 1, MISSILE_RADAMENTDEATH, (UnitReadX(hUnit)), nY);
}

void __fastcall QuestsFXOpenStairs(GAME *ptGame  , UNIT *hUnit)
{
	MISSILECREATE tCreate;
	OBJECTSTXT *ptObjectTxt;
	UNIT *hStairs;
	UNIT *hMissile;
	GAMEROOM *hRoom;

	hStairs = UnitFindsTestUnitNearRoom(UnitGetPathRoom(hUnit), UNIT_OBJECT, QUESTSFX_STAIRS);
#line 139
	D2ASSERT(hStairs);
	memset(&tCreate, 0, sizeof(MISSILECREATE));
	tCreate.dwFlags = 1056;
	tCreate.eMissile = 368;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nDX = UnitReadX(hStairs);
	tCreate.nDY = UnitReadY(hStairs);
	tCreate.nLevel = 1;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		MissileSetScratchFirst(hMissile, UnitGetId(hStairs));
		hRoom = UnitGetPathRoom(hStairs);
		DungeonRoomSetHold(hRoom, 0);
		return;
	}
	if (UnitGetMode(hStairs))
		return;
	UnitSetMode(hStairs, 1);
	ptObjectTxt = ObjTblsGetObject(QUESTSFX_STAIRS);
	EventAdd(ptGame, hStairs, EVENT_MODEEND, ptGame->nFrame + ((DWORD)ptObjectTxt->FrameCnt[1] >> 8), 0, 0);
}

void __fastcall QuestsFXOnIzualDeath(GAME *ptGame  , UNIT *hUnit)
{
	QuestsFXAffectNear(ptGame, hUnit, 105, 1, 2, FALSE);
}

void __fastcall FriendlyAffectNear(GAME *ptGame, UNIT *hUnit)
{
	QuestsFXAffectNear(ptGame, hUnit, 35, 25, 125, FALSE);
}
