#ifndef D2RE_D2GAME_SKILLITEM_H
#define D2RE_D2GAME_SKILLITEM_H

#include "../D2game.h"

typedef BOOL(__fastcall *PFNITEMSPELL)(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);

BOOL __fastcall SkillsItemOnItemStart(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemOnItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemPortal(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemPotion(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemPotionPlain(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemPotionPercent(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemTimedStats(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemCureStates(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemAddStat(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemInteract(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemFireBall(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemFireBallAt(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY, int nSkill);
BOOL __fastcall SkillsItemUseSpell(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY);
BOOL __fastcall SkillsItemUseBook(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsItemStartAura(GAME *ptGame, UNIT *hUnit, int nItemId, int nSkill, int nLevel);
void __fastcall SkillsItemEndAura(GAME *ptGame, UNIT *hUnit, int nItemId, int nSkill);
BOOL __fastcall SkillsItemReturnDamage(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemReturnLightning(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemReturnFire(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemReturnCold(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemKnockback(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemHowl(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemStupidity(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemDamageToMana(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemFreeze(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
int __fastcall SkillsItemSumSteps(int nLevel, int *pnSteps);
BOOL __fastcall SkillsItemOpenWounds(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemCrushingBlow(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemAddMana(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemAddLife(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemAddLifeDemon(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemSlow(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemCastOnHit(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemCastWhenHit(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemCastOnEvent(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemRestInPeace(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsItemReanimate(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);

#endif
