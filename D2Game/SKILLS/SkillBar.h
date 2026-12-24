#ifndef D2RE_D2GAME_SKILLBAR_H
#define D2RE_D2GAME_SKILLBAR_H

#include "../D2game.h"
#include "Skills.h"

BOOL __fastcall SkillsBarStrikeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFindPotionStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFindPotion(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsCryApply(GAME *ptGame, UNIT *hTarget, UNIT *hOwner, int nSkill, int nLevel);
BOOL __fastcall SkillsWarCry(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDoubleSwing(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsTauntTest(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall SkillsTaunt(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFindItemStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFindItem(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDoubleThrow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsGrimWard(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFrenzyStrike(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel);
BOOL __fastcall SkillsFrenzyState(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFrenzy(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsWhirlwindEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList);
BOOL __fastcall SkillsWhirlwindStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsWhirlwindStop(GAME *ptGame, UNIT *hUnit, void *hSkill, int nSkill, int nX, int nY);
BOOL __fastcall SkillsWhirlwind(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBerserkStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsLeapStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsLeap(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsLeapAttackStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsLeapAttack(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);

#define SkillsFrenzyStateEnd	SkillsStateRemove
__inline void SkillsShoutApply(GAME *ptGame, UNIT *hTarget, UNIT *hOwner, int nLevel)
{
	SkillsCryApply(ptGame, hTarget, hOwner, SkillsReadCurrent(hOwner), nLevel);
}
#define SkillsBattleCommandApply	SkillsShoutApply
#define SkillsBattleOrdersApply		SkillsShoutApply

#endif
