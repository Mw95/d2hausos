#ifndef SKILLFUNCS_H
#define SKILLFUNCS_H

#include "../UNIT/MissileSpawn.h"

typedef BOOL (__fastcall *PFNSKILLFUNC)(UNIT *ptUnit, int nSkill, int nLevel);

struct SKILLUNITSEARCH
{
	UNIT	*hUnit;
	int		nHits;
	void	*pData;
};
typedef BOOL (__fastcall *PFNSKILLUNIT)(SKILLUNITSEARCH *ptSearch, UNIT *ptUnit);

#define SKILLTARGET_PLAYER		0x1
#define SKILLTARGET_MONSTER		0x2
#define SKILLTARGET_UNDEAD		0x4
#define SKILLTARGET_MISSILE		0x8
#define SKILLTARGET_OBJECT		0x10
#define SKILLTARGET_ITEM		0x20
#define SKILLTARGET_ATTACKABLE	0x80
#define SKILLTARGET_NOTOWN		0x100
#define SKILLTARGET_INSIGHT		0x200
#define SKILLTARGET_UNITFLAG8	0x400
#define SKILLTARGET_DEAD		0x1000
#define SKILLTARGET_NOTOWNROOM	0x2000
#define SKILLTARGET_NOBOSS		0x4000
#define SKILLTARGET_ENEMY		0x8000
#define SKILLTARGET_ALLY		0x10000
#define SKILLTARGET_INREACH		0x20000
#define SKILLTARGET_NOPRIME		0x40000
#define SKILLTARGET_NOTHIT		0x80000
#define SKILLTARGET_DEFAULT		0x583

#define SKILLS_TESTFLAG(ptRec, nFlag)	((ptRec)->abFlags[(nFlag) >> 3] & gdwBitMasks[(nFlag) & 7])

#define SkillsMissileTowards(ptUnit, nMissile, nX, nY, nSkill, nLevel) \
	MissileSpawnTowardsPosition(ptUnit, nMissile, nX, nY, nSkill, nLevel)
#define SkillsMissileAt(ptUnit, nMissile, nX, nY, nSkill, nLevel) \
	MissileSpawnAtPosition(ptUnit, nMissile, nX, nY, nSkill, nLevel)
#define SkillsMissileArc(ptUnit, nMissile, nDX, nDY, nX, nY, nSkill, nLevel, nHeight) \
	MissileSpawnWithParticles(ptUnit, nMissile, nDX, nDY, nX, nY, nSkill, nLevel, nHeight)

#define SkillsGetAim(ptUnit, pnX, pnY)	SkillsGetAimPosition(ptUnit, (DWORD *)(pnX), (DWORD *)(pnY))

static __inline int SkillsRoll(D2SEED *ptSeed, int nRange)
{
	return ClientSeedRand(ptSeed, nRange);
}

static __inline void SkillsMarkDone(UNIT *ptUnit)
{
	if (ptUnit)
		ptUnit->dwFlags0 |= 64;
}

#define SKILL_CLTMISSILE(ptSkill, n)	((&(ptSkill)->cltmissile)[n])

static __inline int SkillsGetParam(int nSkill, int nParam)
{
	PTSKILLSTXT ptSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return 0;
	return ptSkill->Param[nParam];
}

static __inline int SkillsCalcParamByLevel(int nSkill, int nParam, int nLevel)
{
	PTSKILLSTXT ptSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return 0;
	if (nLevel <= 0)
		return 0;
	return ptSkill->Param[nParam] + ptSkill->Param[nParam + 1] * (nLevel - 1);
}

static __inline int SkillsCalcPercent(int nValue, int nPercent, int nDivisor)
{
	if (nDivisor == 0)
		return 0;
	if (nValue > 0x100000)
	{
		if (nDivisor > nValue >> 4)
			return (int)((__int64)nValue * nPercent / nDivisor);
		return nValue / nDivisor * nPercent;
	}
	if (nPercent > 0x10000)
	{
		if (nDivisor > nPercent >> 4)
			return (int)((__int64)nValue * nPercent / nDivisor);
		return nPercent / nDivisor * nValue;
	}
	return nValue * nPercent / nDivisor;
}

UNIT *__fastcall SkillsSpawnMissileTowardAim(UNIT *ptUnit, int nMissile, int nSkill, int nLevel);
UNIT *__fastcall SkillsSpawnMissileAtAim(UNIT *ptUnit, int nMissile, int nSkill, int nLevel);
UNIT *__fastcall SkillsSpawnMissileBeside(int nMissile, UNIT *ptUnit, int nSkill, int nLevel, int nDX, int nDY, int nX, int nY);
BOOL __fastcall SkillsTestTarget(UNIT *ptUnit, UNIT *ptTarget, DWORD dwFilter);
void __fastcall SkillsForEachUnitNear(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwFilter, PFNSKILLUNIT pfnUnit, void *pData, BOOL fNoAura);
int __fastcall SkillsCountUnitsNear(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwFilter);
UNIT *__fastcall SkillsFindNextUnitNear(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwFilter, DWORD dwUnitId, int *pnFound);
BOOL __fastcall SkillsTestMissileAimFree(UNIT *ptUnit, int eMissile);
BOOL __fastcall SkillsStartSkill(UNIT *ptUnit, int nSkill, int nLevel, int nItemId);
BOOL __fastcall SkillsDoSkill(UNIT *ptUnit, int nSkill, int nLevel, BOOL fItem);
void __fastcall SkillsDoProgress(UNIT *ptUnit, UNIT *ptTarget, int nSkill, int nLevel, int nX, int nY, BYTE bArg);
void __fastcall SkillsDoCharges(UNIT *ptUnit, UNIT *ptTarget, int nSkill, int nLevel, int nX, int nY, int nCharges);
BOOL __fastcall SkillsStartAtPlace(UNIT *ptUnit, UNITMODEARGS *ptArgs);
void __fastcall SkillsSpawnMissileCircleAtUnit(UNIT *ptUnit, UNIT *ptCenter, int nMissile, int nMissile2, int nSkill, int nLevel, int nVelocity);
BOOL __fastcall SkillsSpawnMissilesAroundAim(UNIT *ptUnit, int nMissile, int nCount, int nSpread, int nSkill, int nLevel);
struct UNITEVENT *__fastcall SkillsAddStateEvent(UNIT *ptUnit, int nEvent, DWORD dwArg1, DWORD dwArg2, int nFunc, DWORD dwType, DWORD dwState);

BOOL __fastcall SkillItemCastOnUnit(UNIT *ptUnit, int nSkill, int nLevel, UNIT *ptTarget, WORD wItem);
BOOL __fastcall SkillItemCastAtPoint(UNIT *ptUnit, int nSkill, int nLevel, int nX, int nY, WORD wItem);
BOOL __fastcall SkillsItemBleed(UNIT *ptUnit, int nSkill, int nLevel);

BOOL __fastcall SkillsAmaStartWithAmmo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaJabStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaStrafeStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaFendStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaMeleeHitsStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaJabDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaMultipleShotDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaGuidedArrowDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaChargedStrikeDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaStrafeDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaFendDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAmaLightningStrikeDo(UNIT *ptUnit, int nSkill, int nLevel);

int __fastcall SkillsAssGetMissile(UNIT *ptUnit, int nSkill);
int __fastcall SkillsAssCalcProgress(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssHoldInferno(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssInfernoStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssAttackRateStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssInfernoDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssAtAimDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssTrapDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssPsychicHammerStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssDragonTalonStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssStartWithoutState(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssPsychicHammerDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssDragonTalonDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssScatterDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssFinishStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssFillCircleDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssRingDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssSpreadDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssWeaveDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssTargetOverlayDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssOverlayDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssAtPlaceDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsAssBurstDo(UNIT *ptUnit, int nSkill, int nLevel);

BOOL __fastcall SkillsBarFindPotionStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarFindPotionDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarDoubleSwingStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarDoubleSwingDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarDoubleThrowDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarFindItemStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarFindItemDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarGrimWardDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarLeapStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarLeapDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarLeapAttackStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarLeapAttackDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarWhirlwindStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsBarWhirlwindDo(UNIT *ptUnit, int nSkill, int nLevel);
void __fastcall SkillsBarOnWhirlwindEnd(UNIT *ptUnit, int nSkill);

BOOL __fastcall SkillsDruidSpawnMissileFan(UNIT *ptUnit, int nCount, int nMissile, int nSkill, int nLevel, int nAnimRate, BOOL fFirstAtAim, BOOL fFreeFacing);
BOOL __fastcall SkillsDruidShapeStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidFirestormDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidTwisterDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidTornadoDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidHurricaneDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidArmageddonDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsDruidVolcanoDo(UNIT *ptUnit, int nSkill, int nLevel);

BOOL __fastcall SkillsEMonCrossMissileDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonThrowDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonSinkDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonTauntStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonCatapultStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonAtSelfStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonAtSelfDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonAtTargetDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonBurstStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonShakeDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonRowDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonFlameStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonFlameDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonKeepPlaceStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonKeptPlaceDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonKeepBodyStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonKeptBodyDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonFollowMountDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonTrailDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonTargetBleedDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonWallDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonCrossAimDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsEMonMissileOnEachDo(UNIT *ptUnit, int nSkill, int nLevel);

BOOL __fastcall SkillsMonStopSequenceDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonDigUpStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonDigDownStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonDigDownDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonSprayStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonSprayDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonSwarmMoveStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonSwarmMoveDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonNestStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonNestDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonGargoyleTrapDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonSubmergeStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonSubmergeDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonOnDiscDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonFlamePairDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonEmergeStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonResurrectStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonRingsDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonLightStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonLightDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonToTargetDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonDiabWallDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonDiabRunStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonDiabRunDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonRowDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonBurstDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonMosquitoStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonMosquitoDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonMissileStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonSpreadsDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonQueenDeathDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonCurseDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonHellMeteorStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonByVariationTenDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonByVariationElevenDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsMonRangedDo(UNIT *ptUnit, int nSkill, int nLevel);

BOOL __fastcall SkillsNecMissileStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecCurseDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecBoneCastStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecKeepCorpseStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecKeptCorpseDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecBurstCorpseStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecBurstCorpseDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecPoisonCorpseDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecPlaceStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecMetalItemStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsNecReviveStart(UNIT *ptUnit, int nSkill, int nLevel);

BOOL __fastcall SkillsPalSacrificeDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsPalBlessedHammerDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsPalFistOfTheHeavensDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsPalSanctuaryDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsPalChargeStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsPalChargeDo(UNIT *ptUnit, int nSkill, int nLevel);

BOOL __fastcall SkillsSorChargedBoltDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorInfernoStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorInfernoDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorTelekinesisStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorNovaDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorFireWallDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorChainLightningDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorChainFromTargetDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorAtFreeAimDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorHydraStart(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorTowardAimDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorThunderStormDo(UNIT *ptUnit, int nSkill, int nLevel);
BOOL __fastcall SkillsSorSparkleDo(UNIT *ptUnit, int nSkill, int nLevel);
int __fastcall SkillsSorOnHitReturnFire(int nEvent, UNIT *ptUnit, UNIT *ptOther, DWORD dwArg, DWORD dwSkill, DWORD dwLevel);
UNIT *__fastcall SkillsSorSpawnInfernoFlame(UNIT *ptUnit, int nSkill, int nLevel);
void __fastcall SkillsSorSetFlameAnimRate(UNIT *ptMissile, int nRange);

int __fastcall MonsterGetSkillSound(UNIT *ptUnit, int nSkill);
#endif
