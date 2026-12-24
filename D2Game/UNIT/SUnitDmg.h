#ifndef D2RE_D2GAME_SUNITDMG_H
#define D2RE_D2GAME_SUNITDMG_H

#include "../D2game.h"

enum DAMAGEFLAG
{
	DAMAGE_HIT = 1,
	DAMAGE_KILL = 2,
	DAMAGE_GETHIT = 4,
	DAMAGE_KNOCKBACK = 8,
	DAMAGE_BLOCK = 16,
	DAMAGE_SKILLD = 128,
	DAMAGE_SKILL12 = 256,
	DAMAGE_SKILL1D = 512,
	DAMAGE_DOUBLED = 8192,
	DAMAGE_NOINTERRUPT = 16384,
	DAMAGE_DODGED = 33664,
	DAMAGE_8000 = 32768,
};

int __fastcall SUnitDmgRollDamage(UNIT *hUnit, BOOL fOwnDamage, UNIT *hWeapon, int nMin, int nMax, int nPercent, int nAdd, BYTE bScale);
int __fastcall SUnitDmgGetColdEffect(GAME *ptGame, UNIT *hUnit);
void __fastcall SUnitDmgResist(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage);
void __fastcall SUnitDmgApply(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, BOOL bResist, DAMAGE *ptDamage);
void __fastcall SUnitDmgChill(UNIT *hAttacker, UNIT *hTarget, int nLength);
void __fastcall SUnitDmgFreeHeld(GAME *ptGame, UNIT *hUnit);
void __fastcall SUnitDmgFreeHold(GAME *ptGame, UNIT *hUnit, UNIT *hTarget);
void __fastcall SUnitDmgKill(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, BOOL bRemovePet);
void __fastcall SUnitDmgReact(GAME *ptGame, UNIT *hAttacker, UNIT *hEnemy, DAMAGE *ptDamage);
void __fastcall SUnitDmgDeliver(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, int nReach);
DAMAGE *__fastcall SUnitDmgFindHeld(UNIT *hUnit, UNIT *hTarget);
BOOL __stdcall SUnitDmgRollRange(UNIT *hUnit, int *pnFirst, int *pnSecond);
BOOL __fastcall SUnitDmgRollHit(UNIT *hAttacker, UNIT *hTarget, int nToHit, BOOL bMissile);
WORD __fastcall SUnitDmgHit(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, int nToHit, int nReach = 0);
void __fastcall SUnitDmgHold(GAME *ptGame, UNIT *hUnit, UNIT *ptDestUnit, DAMAGE *ptDamage, BYTE bScale = 128);
void __fastcall SUnitDmgRoll(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage, BOOL bThrown, BYTE bScale);
void __fastcall SUnitDmgAwardExp(GAME *ptGame, UNIT *hKiller, UNIT *hUnit);
void __fastcall SUnitDmgAddExpNoScale(GAME *ptGame, UNIT *hUnit, int nExp);
void __fastcall SUnitDmgRaiseToLevel(GAME *ptGame, UNIT *hUnit, int nNewLevel);
void __fastcall SUnitDmgAddSkillDamage(UNIT *hUnit, int nSkill, int nLevel, DAMAGE *ptDamage);
void __fastcall SUnitDmgSkillDamage(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel, DAMAGE *ptDamage);
DWORD __fastcall SUnitDmgBlock(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, BOOL bMissile, BOOL bBlock);
DWORD __fastcall SUnitDmgEvade(UNIT *hAttacker, UNIT *hTarget, BOOL bMissile);
typedef BOOL(__fastcall *PFNSPLASHTEST)(GAME *ptGame, UNIT *hSource, UNIT *hUnit);
BOOL __fastcall SUnitDmgSplash(GAME *ptGame, UNIT *hSource, int nX, int nY, int nRadius, DAMAGE *ptDamage, BOOL bOwner, BOOL bOwnerOwner, PFNSPLASHTEST pfnCallBack, DWORD dwFlags);

WORD __fastcall SUnitDmgHit(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, int nToHit, int nReach);
#endif
