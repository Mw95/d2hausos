#ifndef D2RE_D2GAME_SKILLEMONST_H
#define D2RE_D2GAME_SKILLEMONST_H

#include "../D2game.h"

BOOL __fastcall SkillsSpendLife(UNIT *hUnit, int nLife);
BOOL __fastcall SkillsEMonstStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel);
BOOL __fastcall SkillsEMonstUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel);
void __fastcall SkillsFollowOwnerStep(GAME *ptGame, UNIT *hUnit);
void __fastcall SkillsDefenseCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel);
void __fastcall SkillsLifeForManaCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel);

#endif
