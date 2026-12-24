#ifndef D2RE_D2GAME_SKILLNEC_H
#define D2RE_D2GAME_SKILLNEC_H

#include "../D2game.h"

#include "Skills.h"

struct SKILLCURSE
{
	GAME *ptGame;
	UNIT *hUnit;
	BOOL fChangeAi;
	BOOL fAnimRate;
	int nSkill;
	int nLevel;
	int nDuration;
	int anStats[6];
	int anValues[6];
	int nState;
	int anEvents[3];
	int anFunctions[3];
};
typedef struct SKILLCURSE SKILLCURSE;

BOOL __fastcall SkillsRaiseStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsPoisonDaggerStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsCorpseExplosionStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecAllowStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBonePrisonStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsIronGolemStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsReviveStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsDimVisionEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList);
BOOL __fastcall SkillsMonstValidTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget);
int __fastcall SkillsCurseResist(UNIT *hUnit, int nStat, int nValue);
BOOL __fastcall SkillsCurseUnit(UNIT *hUnit, SKILLCURSE *ptCurse);
BOOL __fastcall SkillsCurse(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsDimVisionCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel);
BOOL __fastcall SkillsAttract(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsConfuse(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsAttractEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList);
void __fastcall SkillsNecSkeletonLook(UNIT *hOwner, UNIT *hPet, int nMastery, BOOL bShield, BOOL bMage);
BOOL __fastcall SkillsRaise(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsNecAddResist(UNIT *hUnit, UNIT *hPet);
BOOL __fastcall SkillsNecSetUpPet(GAME *ptGame, UNIT *hUnit, UNIT *hPet, int nSkill, int nLevel, int nItemLevel);
BOOL __fastcall SkillsNecSetPetLevel(GAME *ptGame, UNIT *hUnit, UNIT *hPet, int nPetLevel, int nAdd);
BOOL __fastcall SkillsNecHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsCorpseExplosion(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsCorpseExplosionJump(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecGolem(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsIronGolem(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
static void __fastcall SkillsNecTakeOver(GAME *ptGame, UNIT *hUnit, UNIT *hPet, int nSkill, int nLevel);
BOOL __fastcall SkillsRevive(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBoneWall(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBonePrison(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsPoisonExplosion(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsIronMaidenHit(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsLifeTapHit(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsBoneArmorAbsorb(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsBloodGolemLife(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsBloodGolemShare(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
BOOL __fastcall SkillsNecSlow(GAME *ptGame, DWORD eEvent, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, int nSkill, int nLevel);
int __fastcall SkillsBloodGolemHeal(GAME *ptGame, UNIT *hUnit, int nValue);
int __fastcall SkillsCurseGetStateAi(int nState);

#endif
