#ifndef D2RE_D2GAME_SKILLSOR_H
#define D2RE_D2GAME_SKILLSOR_H

#include "../D2game.h"

BOOL __fastcall SkillsInfernoStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsTelekinesisStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsThunderStormStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsHydraStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsChargedBolt(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorArmor(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsInfernoUse(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsStaticField(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsTelekinesis(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorNova(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorSelfState(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFireWall(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEnchant(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsChainLightning(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsTeleport(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMeteor(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsThunderStorm(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsHydra(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorChainFromTarget(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEnergyShieldAbsorb(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsSorReturnFire(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsSorFreezeAttacker(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsSorHurtAttacker(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hOther, DAMAGE *ptDamage, int nSkill, int nLevel);

BOOL __fastcall SkillsInferno(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel, int nMissile);
static void __fastcall SkillsInfernoEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList);
BOOL __fastcall SkillsSorInfernoStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel, int nMissile);
void __fastcall SkillsChargedBoltModify(UNIT *hMissile, DWORD dwArg);
void __fastcall SkillsBlazeStep(GAME *ptGame, UNIT *hUnit);

#endif
