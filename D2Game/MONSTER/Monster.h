#ifndef D2RE_D2GAME_MONSTER_H
#define D2RE_D2GAME_MONSTER_H

#include "../D2game.h"

void __fastcall MonsterSetPrevMode(UNIT *hUnit, int nMode);
int __fastcall MonsterGetPrevMode(UNIT *hUnit);
void __fastcall MonsterSetLevelId(UNIT *hUnit, int nLevelId);
int __fastcall MonsterGetLevelId(UNIT *hUnit);
BOOL __fastcall MonsterTestFlags(UNIT *hUnit, WORD wMask);
void __fastcall MonsterSetFlags(UNIT *hUnit, WORD wMask, BOOL bSet);
void __fastcall MonsterInitUnit(GAME *ptGame, GAMEROOM *hRoom, UNIT *hUnit, DWORD dwUnitId);
void __fastcall MonsterStartMode(GAME *ptGame, UNIT *hUnit, DWORD dwX, DWORD dwY, DWORD dwUnused);
void __fastcall MonsterRemoveEvents(GAME *ptGame, UNIT *hUnit);
extern int __fastcall MonsterCalcLifePercent(int nPlayers);
void __fastcall MonsterGetScale(GAME *ptGame, MONSTERSCALE *ptScale, GAMEROOM *hRoom, UNIT *hUnit);
void __fastcall MonsterInitComponents(MONPOPSLOT *ptSlot, UNIT *hUnit);
BOOL __fastcall MonsterHasComponents(UNIT *hUnit);
BOOL __fastcall MonsterChangeClass(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwMode);
void __fastcall MonsterAddInitItem(GAME *ptGame, UNIT *hMonster, const void *ptInitItem, int nLevel, int nQuality);

void __fastcall GameFreeMonsterUnits(GAME *ptGame);
void __fastcall MonsterUnitFree(GAME *ptGame, UNIT *hUnit);
void __fastcall MonsterRestartAi(GAME *ptGame, UNIT *hUnit);
#endif
