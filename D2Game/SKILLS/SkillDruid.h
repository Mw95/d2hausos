#ifndef D2RE_D2GAME_SKILLDRUID_H
#define D2RE_D2GAME_SKILLDRUID_H

#include "../D2game.h"

BOOL __fastcall SkillsDruidRageStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidRabiesStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidClawsStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidRaven(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidVine(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidForm(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFirestorm(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsTwister(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidSummon(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidRage(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidRabies(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidHunger(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsVolcano(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidStormStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidHurricaneBeat(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidArmageddonBeat(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidCycloneAbsorb(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel);

BOOL __fastcall SkillsWerewolfAttackStart(GAME *ptGame, UNIT *hUnit, int nLevel);
BOOL __fastcall SkillsDruidInfect(GAME *ptGame, UNIT *hOwner, UNIT *hTarget, int nLength, int nSkill, int nLevel);
void __fastcall SkillsSetAuraStats(UNIT *hUnit, void *ptList, SKILLSTXT *ptSkill, int nSkill, int nLevel);
void __fastcall SkillsSetPassiveStats(UNIT *hUnit, void *ptList, SKILLSTXT *ptSkill, int nSkill, int nLevel);

#endif
