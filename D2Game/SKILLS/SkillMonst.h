#ifndef D2RE_D2GAME_SKILLMONST_H
#define D2RE_D2GAME_SKILLMONST_H

#include "../D2game.h"

BOOL __fastcall SkillsFireHitStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFireHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMaggotEggStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMaggotEgg(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsShamanFire(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMagottUpStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMagottDownStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMagottDown(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMagottLay(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAndrialSprayStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAndrialSpray(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsJumpStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsJump(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSwarmMoveStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSwarmMove(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNestStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNest(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsQuickStrikeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsQuickStrike(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsGargoyleTrap(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSubmergeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSubmerge(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEmergeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFetishInfernoStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsMonstInfernoAnim(SKILLSTXT *ptSkill, UNIT *hUnit);
static BOOL __fastcall SkillsMonstInfernoFlame(UNIT *hUnit, UNIT *hMissile, int nSkill, int nLevel);
BOOL __fastcall SkillsFetishInferno(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDiabLight(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsZakarumHeal(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonstRevive(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall SkillsResurrect(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonTeleport(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsPrimePoisonNova(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDiabCold(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFingerMageSpider(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDiabWall(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsDiabWallModify(UNIT *hMissile, DWORD dwIndex);
BOOL __fastcall SkillsDiabRunStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDiabRun(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDiabPrison(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDesertTurret(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsArcaneTower(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMosquitoStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMosquito(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsRegurgitatorEat(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
int __fastcall SkillsMonFrenzyNextEvent(UNIT *hUnit);
BOOL __fastcall SkillsMonFrenzyStrike(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel);
BOOL __fastcall SkillsMonFrenzyStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonFrenzy(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonstShootPartTen(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonstShootPartEleven(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonstShoot(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonCurseCast(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
UNIT *__fastcall SkillsSpiderLayWalk(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall SkillsFetishAura(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);

#endif
