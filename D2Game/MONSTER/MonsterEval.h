#ifndef D2RE_D2GAME_MONSTEREVAL_H
#define D2RE_D2GAME_MONSTEREVAL_H

#include "../D2game.h"

BOOL __fastcall MonsterEvalIsAlive(UNIT *hUnit);
void __fastcall MonsterEvalKilled(UNIT *hKiller, UNIT *hUnit, GAME *ptGame);
void __fastcall MonsterEvalSetDamage(UNIT *hUnit, int eMode);
void __fastcall MonsterEvalAttack(UNIT *hUnit, GAME *ptGame);
void __fastcall MonsterEvalDamageFlags(GAME *ptGame, UNIT *hAttacker, UNIT *hUnit, DAMAGE *ptDamage);

BYTE __fastcall MonsterReadLifeShare(UNIT *hUnit);

void __fastcall MonsterModeCriticalHit(UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage);
#endif
