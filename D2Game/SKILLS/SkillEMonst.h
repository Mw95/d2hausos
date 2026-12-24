#ifndef D2RE_D2GAME_SKILLEMONST_H
#define D2RE_D2GAME_SKILLEMONST_H

#include "../D2game.h"

BOOL __fastcall SkillsEMonstCatapult(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstInfernoStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstInferno(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstSuckBloodStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstSuckBlood(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstCryHelp(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsEMonstImpMount(GAME *ptGame, UNIT *hUnit, UNIT *hTower, int nSkill, int nLevel);
void __fastcall SkillsEMonstImpDismount(GAME *ptGame, UNIT *hUnit, UNIT *hTower, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstImpTeleport(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstSelfResurrectStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstBolt(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstWhip(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
int __fastcall SkillsEMonstGetUpgrade(int nClass, int nIndex);
BOOL __fastcall SkillsEMonstShoot(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstValidTarget(void *pUnused, UNIT *hUnit);
static void __fastcall SkillsEMonstBroodEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList);
BOOL __fastcall SkillsEMonstImpregnate(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstBlast(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstSpawnerStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstSpawner(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstMauler(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstEatBody(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstRow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstWave(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstCorpseCyclerStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFollowOwnerStep(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSpendLife(UNIT *hUnit, int nLife);
BOOL __fastcall SkillsEMonstTentacles(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonstBlastBodies(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsEMonstBlastBody(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);
UNIT *__fastcall SkillsEMonstFindCorpse(GAME *ptGame, UNIT *hUnit, UNIT *hUnused, int nRange);

#endif
