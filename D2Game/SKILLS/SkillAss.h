#ifndef D2RE_D2GAME_SKILLASS_H
#define D2RE_D2GAME_SKILLASS_H

#include "../D2game.h"
#include "Skills.h"

BOOL __fastcall SkillsAssHammerStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssChargeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssDragonTalonStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssHasTarget(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssBladeFuryStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssDragonTailStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssBladeShieldStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssPsychicHammer(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssChargeHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssChargeHitTwice(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssReleaseNova(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssReleaseRing(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssReleaseBlast(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssReleaseDisc(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssReleaseMissile(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssReleaseBurst(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssDragonTalon(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssFireTrauma(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssBladeSentinel(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssSentry(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssDragonClaw(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssCloakOfShadows(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssBladeFury(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssShadow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssDragonTail(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssMindBlast(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssDragonFlight(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssAreaPulse(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssBladeShield(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssAreaHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssReleaseSpiral(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);

void __fastcall SkillsAssChargePercent(UNIT *hUnit, DAMAGE *ptDamage);
void __fastcall SkillsAssChargeDamage(UNIT *hUnit, DAMAGE *ptDamage);
void __fastcall SkillsAssChargeRelease(GAME *ptGame, UNIT *hUnit, DAMAGE *ptDamage);
int __fastcall SkillsAssGetMissile(UNIT *hUnit, int nSkill);
int __fastcall SkillsAssGetValue(UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsAssRemoveHitState(UNIT *hUnit);
void __fastcall SkillsAssEquipPet(GAME *ptGame, UNIT *hOwner, UNIT *hPet, int nSkill, int nLevel, int nItemLevel, BOOL fOnInit);
BOOL __fastcall SkillsMissileVolley(GAME *ptGame, UNIT *hUnit, UNIT *hSource, int nMissile, int nCount, int nSpread, int nSkill, int nLevel);

#endif
