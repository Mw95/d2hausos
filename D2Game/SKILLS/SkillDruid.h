#ifndef D2RE_D2GAME_SKILLDRUID_H
#define D2RE_D2GAME_SKILLDRUID_H

#include "../D2game.h"

BOOL __fastcall SkillsWerewolfAttackStart(GAME *ptGame, UNIT *hUnit, int nLevel);
BOOL __fastcall SkillsWerebearAttackStart(GAME *ptGame, UNIT *hUnit, int nLevel);
void __fastcall SkillsHurricaneStep(GAME *ptGame, UNIT *hUnit);
void __fastcall SkillsArmageddonStep(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall SkillsDruidStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel);
BOOL __fastcall SkillsDruidUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel);
BOOL __fastcall SkillsFirestorm(GAME *ptGame, UNIT *hUnit, int nLevel);
BOOL __fastcall SkillsTwister(GAME *ptGame, UNIT *hUnit, int nLevel);
BOOL __fastcall SkillsTornado(GAME *ptGame, UNIT *hUnit, int nLevel);
BOOL __fastcall SkillsEruption(GAME *ptGame, UNIT *hUnit, int nLevel);
BOOL __fastcall SkillsVolcano(GAME *ptGame, UNIT *hUnit, int nLevel);
void __fastcall SkillsCycloneArmorAbsorb(UNIT *hUnit, DAMAGE *ptDamage);
void __fastcall SkillsDruidOakSageAffect(GAME *ptGame, UNIT *hTarget, int nLevel);

#endif
