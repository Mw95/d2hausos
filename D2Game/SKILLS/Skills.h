#ifndef D2RE_D2GAME_SKILLS_H
#define D2RE_D2GAME_SKILLS_H

#include "../D2game.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"

typedef BOOL(__fastcall *PFNSKILLUNITTEST)(GAME *ptGame, UNIT *hUnit);
typedef BOOL(__fastcall *PFNSKILLFUNCTION)(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
struct SKILLAREA
{
	GAME *ptGame;
	UNIT *hUnit;
	int nHits;
	void *pArg;
};
typedef BOOL(__fastcall *PFNSKILLAREA)(struct SKILLAREA *ptArea, UNIT *hUnit);
typedef BOOL(__fastcall *PFNSKILLRANGE)(UNIT *hUnit, void *pArg);
typedef void(__fastcall *PFNSKILLCURSE)(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel);

void __fastcall SkillsSetTempAttackRate(UNIT *hUnit, int nRate);
UNIT *__fastcall SkillsFindNearest(GAME *ptGame, UNIT *hUnit, int nRange, PFNSKILLUNITTEST pfnTest);
void __fastcall SkillsRefreshUnit(UNIT *hUnit);
BOOL __fastcall SkillsUseMana(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSpendMana(UNIT *hUnit, int nMana);
BOOL __fastcall SkillsHasMana(UNIT *hUnit);
UNITFINDDATA *__fastcall SkillsFindUnits(GAME *ptGame, UNIT *hUnit, int nRange, int nX, int nY);
void __fastcall SkillsFreeUnits(GAME *ptGame, UNITFINDDATA *ptFind);
void __fastcall SkillsStateRemove(UNIT *hUnit, DWORD dwState, STATLIST *ptList = NULL);
void *__fastcall SkillsSetState(SKILLSTATE *ptData);
void *__fastcall SkillsSetSkillState(UNIT *hSource, UNIT *hTarget, int nSkill, int nLevel, int nStat, int nState, PFNSTATLISTREMOVED pfnRemove);
int __fastcall SkillsUseQuantity(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
UNIT *__fastcall SkillsCreateMissile(GAME *ptGame, int nMissile, UNIT *hUnit, int nSkill, int nLevel, int nOffsetX, int nOffsetY, int nTargetX, int nTargetY, BOOL bUseQuantity);
UNIT *__fastcall SkillsCreateMissileAt(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, int nMissile, int nX, int nY);
UNIT *__fastcall SkillsThrowMissile(GAME *ptGame, int nMissile, UNIT *hUnit, int nSkill, int nLevel, int nOffsetX, int nOffsetY, int nTargetX, int nTargetY, BOOL bUseQuantity);
int __fastcall SkillsUseThrowQuantity(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall SkillsHasThrowQuantity(UNIT *hUnit);
BOOL __fastcall SkillsAttackStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAttack(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsThrowDamage(UNIT *hUnit, UNIT *hMissile, UNIT *hItem);
BOOL __fastcall SkillsThrow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsKickStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsUnsummonStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsUnsummon(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
static BOOL __fastcall SkillsThrowStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMeleeHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsLeftHandThrow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel);
void __fastcall SkillsTransmogrify(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
BOOL __fastcall SkillsIsClassSkill(UNIT *hUnit, int nSkillId);
BOOL __fastcall SkillsStart(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall SkillsDispatch(GAME *ptGame, UNIT *hUnit, int eSkillId, int nLevel, BOOL fPay, BOOL fNotOwn, BOOL fItemEffect);
void __fastcall SkillsUse(GAME *ptGame, UNIT *hUnit);
void __fastcall SkillsEventPeriodic(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2);
void __fastcall SkillsEventAura(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2);
BOOL __fastcall SkillsAdd(UNIT *hUnit, int nSkill);

void __fastcall SkillsSetCurrent(UNIT *hUnit, BOOL fLeft, int nSkill, int nItemId);
UNIT *__fastcall SkillsOpenPortalEnd(GAME *ptGame, UNIT *hPortal, int nLevelId, int nLevelFrom);
BOOL __fastcall SkillsOpenPortal(GAME *ptGame, UNIT *hOwner, GAMEROOM *hRoom, int nX, int nY, int nLevelId, UNIT **phPortal, int nClassId, BOOL fExact);
BOOL __fastcall SkillsGetTargetSpot(GAME *ptGame, UNIT *hUnit, int *pnX, int *pnY);
void __fastcall SkillsStepLengthen(int *pnX, int *pnY);
void __fastcall SkillsStepTurn(int *pnX, int *pnY);
void __fastcall SkillsNova(GAME *ptGame, UNIT *hUnit, UNIT *hCentre, int nMissile, int nSkill, int nLevel, int nVelocity);
void __fastcall SkillsActiveStates(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2);
UNIT *__fastcall SkillsSummon(GAME *ptGame, SKILLSUMMON *ptSummon);
void __fastcall SkillsCurseArea(GAME *ptGame, DWORD dwFlags, UNIT *hUnit, int nLevel, int nRange, PFNSKILLCURSE pfnCurse);
void __fastcall SkillsAreaEffect(GAME *ptGame, SKILLEFFECT *ptEffect);
void __fastcall SkillsAreaEffectAt(GAME *ptGame, DWORD dwFlags, int nX, int nY, UNIT *hUnit, int nSkill, int nLevel, PFNAREAAFFECT pfnAreaAffect);
void __fastcall SkillsSetLevel(UNIT *hUnit, int nSkill, int nLevel, DWORD dwArg);
void __fastcall SkillsRestorePassives(UNIT *hUnit);
void __fastcall SkillsGetDamage(UNIT *hUnit, int eMode, int *pnDamage);
int __fastcall SkillsElemDamage(UNIT *hUnit, DAMAGE *ptDamage, int nSkill, int nLevel);
void __fastcall SkillsLeapHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLength);
void __fastcall SkillsSlowAnim(UNIT *hUnit, int nPercent);
BOOL __fastcall SkillsWhirlAt(GAME *ptGame, UNIT *hPlayer, UNIT *hTarget);
BOOL __fastcall SkillsCanBeAffected(UNIT *hUnit, int nKind);
void __fastcall SkillsStartSkillDelay(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel);
void __fastcall SkillsMissileArray(GAME *ptGame, int nMissiles, MISSILECREATE *ptCreate);
void __fastcall SkillsPhysDamage(UNIT *hUnit, DAMAGE *ptDamage, int nSkill, int nLevel);
UNIT *__fastcall SkillsFindCorpseNear(UNIT *hUnit, UNIT *hTarget, int nSkillId, int nSkillLevel);
BOOL __fastcall SkillsTestCorpse(UNIT *hUnit, UNITFINDARGS *ptArgs);
BOOL __fastcall SkillsTargetSpotIsFree(GAME *ptGame, UNIT *hUnit, int nMissile);

extern PFNSKILLFUNCTION sgapfnSkillDo[];
extern const int gnNumSkillDoFunctions;

struct SUNITEVENT;
BOOL __fastcall SkillsTestTarget(UNIT *hUnit, UNIT *hTarget, DWORD dwFlags);
void __fastcall SkillsClampLife(UNIT *hUnit);
void __fastcall SkillsCallForUnit(GAME *ptGame, UNIT *hUnit, PFNSKILLAREA pfnArea, void *pArg);
void __fastcall SkillsForArea(GAME *ptGame, UNIT *hUnit, DWORD nX, DWORD nY, int nRange, DWORD dwFlags, PFNSKILLAREA pfnArea, void *pArg, BOOL fSkipNoAura, char *pszFile, int nLine);
void __fastcall SkillsDamageTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, DWORD dwUnused);
BOOL __fastcall SkillsAreaDamage(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRange, DAMAGE *ptDamage, DWORD dwFlags);
void *__fastcall SkillsAddAuraList(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nState, int nSkill, int nLevel);
BOOL __fastcall SkillsForTargetArea(GAME *ptGame, DWORD dwFlags, UNIT *hUnit, int nRange, PFNSKILLRANGE pfnUnit, void *pArg);
int __fastcall SkillsCountAt(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRange, DWORD dwFlags);
UNIT *__fastcall SkillsFindNextAt(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRange, DWORD dwFlags, DWORD dwAfterId, int *pnUnits);
void __fastcall SkillsUpdatePetMax(GAME *ptGame, UNIT *hUnit, int nSkill);
BOOL __fastcall SkillsEndStateGroup(UNIT *hUnit, int nState, BOOL fAll);
void __fastcall SkillsSetElemLength(UNIT *hUnit, DAMAGE *ptDamage, int nLength, int nSkill);
void __fastcall SkillsAddElemDamage(UNIT *hUnit, DAMAGE *ptDamage, int nElement, int nDamage, int nLength, int *pnOverlay, int *pnElement);
BOOL __fastcall SkillsStartSkill(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, BOOL fNoCost);
int __fastcall SkillsGetPeriodFrame(GAME *ptGame, UNIT *hUnit, SKILLSTXT *ptSkill, int nSkill, int nLevel);
BOOL __fastcall SkillsSetPeriodic(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, BOOL fRightSkill);
BOOL __fastcall SkillsSetItemAura(GAME *ptGame, UNIT *hUnit, int nItemId, int nSkill, int nLevel, BOOL fRightSkill);
void __fastcall SkillsCallDoFunction(GAME *ptGame, UNIT *hUnit, int nFunction, int nSkill, int nLevel);
static void __fastcall SkillsRemovePet(GAME *ptGame, UNIT *hUnit);
void __fastcall SkillsFreeMinions(UNIT *hUnit);
int __fastcall SkillsGetWeaponReach(UNIT *hUnit);
int __fastcall SkillsGetWalkVelocity(UNIT *hUnit);
int __fastcall SkillsGetSummonClass(UNIT *hUnit, int nArg1, int nSkill, int nLevel, int *pnMode, int *pnX, int *pnY);
WORD __fastcall SkillsRollHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, SKILLSTXT *ptSkill, int nSkill, int nLevel, DAMAGE *ptDamage, int nReach);
WORD __fastcall SkillsRollHitFlags(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, WORD wResultFlags, int nToHit, DAMAGE *ptDamage, int nReach);
struct SUNITEVENT *__fastcall SkillsAddEvent(GAME *ptGame, UNIT *hUnit, int nEvent, int nSkill, int nLevel, int nFunction, int nKind, DWORD dwKey);

__inline BOOL __fastcall SkillsUseHit(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	if (hUnit)
		hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	return TRUE;
}

__inline int SkillsReadCurrent(UNIT *hUnit)
{
	SKILL *hSkill;

	hSkill = hUnit ? UnitGetSkillThirdCached(hUnit) : 0;
#line 140
	return hSkill ? (int)SkillsGetNodeType(hSkill, __FILE__, __LINE__) : 0;
}

__inline BOOL __fastcall SkillsUseMana(GAME *ptGame, UNIT *hUnit)
{
	int nSkill;

	nSkill = SkillsReadCurrent(hUnit);
	return SkillsUseMana(ptGame, hUnit, nSkill, SkillsSumNodeBonus(hUnit, nSkill));
}

__inline UNIT *__fastcall SkillsCreateMissile(GAME *ptGame, int nMissile, UNIT *hUnit, int nLevel, int nOffsetX, int nOffsetY, int nTargetX, int nTargetY, BOOL bUseQuantity)
{
	return SkillsCreateMissile(ptGame, nMissile, hUnit, SkillsReadCurrent(hUnit), nLevel, nOffsetX, nOffsetY, nTargetX, nTargetY, bUseQuantity);
}

__inline UNIT *__fastcall SkillsCreateMissileAt(GAME *ptGame, UNIT *hUnit, int nLevel, int nMissile, int nX, int nY)
{
	return SkillsCreateMissileAt(ptGame, hUnit, SkillsReadCurrent(hUnit), nLevel, nMissile, nX, nY);
}

__inline UNIT *__fastcall SkillsThrowMissile(GAME *ptGame, int nMissile, UNIT *hUnit, int nLevel, BOOL bUseQuantity)
{
	return SkillsThrowMissile(ptGame, nMissile, hUnit, SkillsReadCurrent(hUnit), nLevel, 0, 0, 0, 0, bUseQuantity);
}

__inline void __fastcall SkillsNova(GAME *ptGame, UNIT *hUnit, UNIT *hCentre, int nMissile, int nLevel, int nVelocity)
{
	SkillsNova(ptGame, hUnit, hCentre, nMissile, SkillsReadCurrent(hUnit), nLevel, nVelocity);
}

__inline void __fastcall SkillsStartSkillDelay(GAME *ptGame, UNIT *hUnit, int nSkillId)
{
	SkillsStartSkillDelay(ptGame, hUnit, nSkillId, SkillsSumNodeBonus(hUnit, nSkillId));
}

__inline int __fastcall SkillsCountTargets(GAME *ptGame, UNIT *hUnit, int nRange)
{
	return SkillsCountAt(ptGame, hUnit, 0, 0, nRange, 0);
}

__inline UNIT *__fastcall SkillsFindNext(GAME *ptGame, UNIT *hUnit, DWORD dwUnitId, int nRange, DWORD dwFlags)
{
	return SkillsFindNextAt(ptGame, hUnit, 0, 0, nRange, (dwFlags & 4 ? 131072 : 0) | (dwFlags & 8 ? 512 : 0), dwUnitId, NULL);
}

#endif
