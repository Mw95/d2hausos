#ifndef D2RE_D2GAME_SKILLITEMEFFECT_H
#define D2RE_D2GAME_SKILLITEMEFFECT_H

#include "../D2game.h"

BOOL __fastcall SkillsItemEffectRandomSpot(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsItemEffectDo(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, UNIT *hTarget, int nX, int nY, DWORD *peType, DWORD *pdwId, int *pnX, int *pnY, BOOL fItemEffect);
BOOL __fastcall SkillsItemEffectOn(UNIT *hUnit, int nSkill, int nLevel, UNIT *hTarget, BOOL fItemEffect);
BOOL __fastcall SkillsItemEffectAt(UNIT *hUnit, int nSkill, int nLevel, int nX, int nY, BOOL fItemEffect);

#endif
