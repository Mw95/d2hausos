#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\OBJECTS\\OBJEVAL.CPP"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "Objects.h"
#include "objrgn.h"
#include "../UNIT/SUnitDmg.h"
#include "../SKILLS/Skills.h"

static DWORD ObjectEvalRollDamage(UNIT *hObject, DWORD nMinD  , DWORD nMaxD  )
{
	DWORD dwRoll;
	OBJECTSTXT *ptObjectData;
	DWORD dwDamage;

#line 20
	D2ASSERT(nMinD <= nMaxD);
	nMaxD = nMaxD - nMinD + 256;
	dwRoll = SeedRoll(&hObject->tSeed, nMaxD) + nMinD;
	ptObjectData = ObjTblsGetObject(UnitGetClass(hObject));
	dwDamage = dwRoll * ptObjectData->bDamage / 100;
#line 27
	D2WARN(ptObjectData->bDamage);
	return dwDamage;
}

void __fastcall ObjectEvalDamageEnemy(GAME *ptGame, UNIT *hObject, UNIT *hEnemy, int nType)
{
	GAMEROOM *hRoom;
	int nLife;
	int nMinD;
	int nMaxD;
	int nEnemyLevel;
	int nChance;
	DWORD dwDamage;
	DAMAGE tDamage;
	D2SEED *ptSeed;

	hRoom = UnitGetPathRoom(hEnemy);
	DungeonRoomGetLevelId(hRoom);
	if (DungeonRoomIsTown(hRoom))
		return;
	if (UnitTestLineBlockedIgnoring(hEnemy, hObject, 2052))
		return;
	ptSeed = &hObject->tSeed;
#line 63
	D2ASSERT(hEnemy != NULL);
	nLife = StatsUnitGetValue(hEnemy, STATS_HITPOINTS, 0);
	nMinD = max(nLife >> 5, 1);
	nMaxD = max(nLife >> 3, nMinD + 1);
	nEnemyLevel = StatsUnitGetValue(hEnemy, STATS_LEVEL, 0);

	nChance = nEnemyLevel >> 2;
	nChance = ((BYTE)(nEnemyLevel + SeedRoll(ptSeed, nChance)) - (StatsUnitGetValue(hEnemy, STATS_DEXTERITY, 0) >> 1) * 5 - nEnemyLevel)
		* 2 - StatsUnitGetValue(hEnemy, STATS_ARMORCLASS, 0) + 125;
	if (nChance < 65)
		nChance = 65;
	if (SeedRoll(&hObject->tSeed, 100) >= nChance)
		return;
	dwDamage = ObjectEvalRollDamage(hObject, nMinD, nMaxD);
	if (!dwDamage)
		return;
	memset(&tDamage, 0, sizeof(DAMAGE));
	switch (nType)
	{
	case 1:
		tDamage.nFireDamage = dwDamage;
		tDamage.dwHitClass = 32;
		break;
	case 2:
		tDamage.nLightningDamage = dwDamage;
		tDamage.dwHitClass = 64;
		break;
	case 3:
		tDamage.nColdDamage = dwDamage;
		tDamage.dwHitClass = 48;
		break;
	default:
		tDamage.nPhysicalDamage = dwDamage;
		break;
	}
	tDamage.wFlags = 1;
	if (!StatsGetState(hEnemy, STATE_UNINTERRUPTABLE))
		tDamage.wFlags |= 4;
	SUnitDmgResist(ptGame, hObject, hEnemy, &tDamage);
	SUnitDmgApply(ptGame, hObject, hEnemy, 0, &tDamage);
	SUnitDmgReact(ptGame, hObject, hEnemy, &tDamage);
}
