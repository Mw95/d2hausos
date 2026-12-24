#ifndef D2RE_D2GAME_MONSTERUNIQUE_H
#define D2RE_D2GAME_MONSTERUNIQUE_H

#include "../D2game.h"

struct DRLGLOGICNODE;
struct MONSTERUNIQUE;

#include "MonsterSpawn.h"

#define MonsterUniqueIsUnique(ptUnique) (((DWORD *)(ptUnique))[1])
void __fastcall MonsterUniqueModInitId(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitLife(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitLevel(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitChampion(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitResist(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitSkill(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitAura(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitGhostly(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitFanatic(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitPossessed(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitBerserk(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitAlwaysRun(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitStrong(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitFast(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitFire(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitLightning(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitCold(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitPoison(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueModInitManaBurn(UNIT *hUnit, int eMod, BOOL fCount);
void __fastcall MonsterUniqueCursedOnHit(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueCursedOnTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel);
void __fastcall MonsterUniqueFireOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueFireOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueExplodeOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueLightningOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueLightningOnGetHit(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueColdOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniquePoisonCloudOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueGroupDeathOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueGroupDeathOnMinion(UNIT *hMinion, DWORD dwGame, DWORD dwArg);
void __fastcall MonsterUniqueHirelingOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueHirelingOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueBugLightningOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueBugLightningOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueSpectralOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueSpectralOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueThiefOnHit(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueQuestOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueQueenOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueShotsOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueLightningOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueModQueueEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueKillOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueModInitStats(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueOnMode(GAME *ptGame, UNIT *hUnit);
void __fastcall MonsterUniqueCallMode(GAME *ptGame, UNIT *hUnit, UNIT *hMissile, int eCall);
void __fastcall MonsterUniqueOnStart(GAME *ptGame, UNIT *hUnit);
void __fastcall MonsterUniqueOnEvent(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2);
void __fastcall MonsterUniqueOnHit(GAME *ptGame, UNIT *hUnit);
void __fastcall MonsterUniqueOnGetHit(GAME *ptGame, UNIT *hUnit);
void __fastcall MonsterUniqueMissileMods(GAME *ptGame, UNIT *hSource, UNIT *hMissile);
UNIT *__fastcall MonsterUniqueSpawnBoss(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, int nClass, BOOL fChampion, WORD wX, WORD wY, BOOL bAwayFromWarps);
UNIT *__fastcall MonsterUniqueSpawn(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, int nX, int nY, int nGroup, int nClass, BOOL bAwayFromWarps);
void __fastcall MonsterUniqueSpawnMinions(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, UNIT *hBoss, BOOL fMinions, int nMin, int nMax);
void __fastcall MonsterUniqueModInitCallback(UNIT *hUnit, DWORD eMod, DWORD fCount);
void __fastcall MonsterUniqueAddRandomMods(GAME *ptGame, UNIT *hMonster, BOOL fChampion);
int __fastcall MonsterUniqueGetSuperUnique(GAME *ptGame, UNIT *hUnit);
UNIT *__fastcall MonsterUniqueSpawnSuper(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nSuper);
UNIT *__fastcall MonsterUniqueRecreate(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, int nGroup, WORD wNameSeed, BOOL fChampion, BOOL fSuperUnique, short nSuper, const BYTE *pbMods);
UNIT *__fastcall MonsterUniqueSpawnWithMods(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, int nGroup, const BYTE *pbMods);
void __fastcall MonsterUniqueAddMod(GAME *ptGame, UNIT *hMonster, int eMod, BOOL fCount);
void __fastcall MonsterUniqueMakeChampion(GAME *ptGame, UNIT *hMonster, int eMod);
void __fastcall MonsterUniqueMakeUnique(GAME *ptGame, UNIT *hMonster);

BOOL __fastcall MonsterUniqueTestFlags(UNIT *hUnit, WORD wFlags);
void __fastcall MonsterUniqueSetFlags(UNIT *hUnit, WORD wFlags, BOOL bSet);
void __fastcall MonsterSetUnitFlags(UNIT *hUnit, DWORD dwMask, BOOL bSet);
BYTE *__fastcall MonsterUnitGetUniqueMods(UNIT *hUnit);
WORD __fastcall MonsterUnitGetNameNumber(UNIT *hUnit);
short __fastcall MonsterUnitGetSuperUnique(UNIT *hUnit);
BOOL __fastcall MonsterUnitHasUniqueMods(UNIT *hUnit);
int __fastcall MonsterUniqueGetChampionMod(UNIT *hUnit);

__inline MONLVLTXT *MonLvlGetRec(int nLevel)
{
	return nLevel >= 0 && nLevel < sgptDataTables->nNumMonLvls ? sgptDataTables->ptMonLvlTxt + nLevel : NULL;
}

__inline int MonLvlGetCount()
{
	return sgptDataTables->nNumMonLvls;
}

#endif
