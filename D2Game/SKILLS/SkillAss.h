#ifndef D2RE_D2GAME_SKILLASS_H
#define D2RE_D2GAME_SKILLASS_H

#include "../D2game.h"

void __fastcall SkillsAssChargeDamage(UNIT *hUnit, DAMAGE *ptDamage);
void __fastcall SkillsAssChargeRelease(GAME *ptGame, UNIT *hUnit, DAMAGE *ptDamage);
BOOL __fastcall SkillsAssStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel);
BOOL __fastcall SkillsAssUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel);
void __fastcall SkillsAssRemoveHitState(UNIT *hUnit);

void __fastcall SkillsMissileVolley(GAME *ptGame, UNIT *hUnit, UNIT *hSource, int nMissile, int nCount, int nSpread, int nLevel);
BOOL __fastcall SkillsThrowMissile385(GAME *ptGame, UNIT *hUnit, int nLevel);

#endif
