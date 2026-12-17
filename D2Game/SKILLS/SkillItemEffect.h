#ifndef D2RE_D2GAME_SKILLITEMEFFECT_H
#define D2RE_D2GAME_SKILLITEMEFFECT_H

#include "../D2game.h"

BOOL __fastcall SkillsItemEffectSelf(GAME *ptGame, UNIT *hUnit, int nLevel);
BOOL __fastcall SkillsItemEffectRandomSpot(GAME *ptGame, UNIT *hUnit, int nLevel);
BOOL __fastcall SkillsItemEffectCorpse(GAME *ptGame, UNIT *hUnit, int nLevel);
BOOL __fastcall SkillsItemEffectAttacker(GAME *ptGame, UNIT *hUnit, int nLevel);
void __fastcall SkillsItemEffectOn(UNIT *hUnit, int nSkillId, int nLevel, UNIT *hTarget);
void __fastcall SkillsItemEffectDo(UNIT *hUnit, int nSkillId, int nLevel, UNIT *hTarget, int nX, int nY);
void __fastcall SkillsItemEffectAt(UNIT *hUnit, int nSkillId, int nLevel, int nX, int nY);

#endif
