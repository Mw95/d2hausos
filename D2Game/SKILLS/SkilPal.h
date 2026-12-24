#ifndef D2RE_D2GAME_SKILPAL_H
#define D2RE_D2GAME_SKILPAL_H

#include "../D2game.h"

BOOL __fastcall SkillsSacrificeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsChargeStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsVengeanceStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsHolyShieldStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSacrifice(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsPalAura(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsPalHurtAura(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsCharge(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBlessedHammer(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsConversion(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsFistOfTheHeavens(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsHolyFreeze(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsRedemption(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSmite(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);

static void __fastcall SkillsConversionEnd(UNIT *hUnit, DWORD dwState, STATLIST *hList);
BOOL __fastcall SkillsPalRedeem(GAME *ptGame, UNIT *hUnit, UNIT *hCorpse, int nSkill, int nLevel, BOOL fAlways);
void __fastcall SkillsThornsHit(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage);

#endif
