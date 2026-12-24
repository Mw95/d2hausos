/* The statement logic of all functions but the six old forms at the end follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\Missile.cpp"
#include "D2Client.h"
#include "ClientInlines.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "MonInlines.h"
#include "MinMax.h"
#include "SKILLS/SkillFuncs.h"
#include "UNIT/UnitEvent.h"
#include "UNIT/MissileSpawn.h"

struct MISSILESEEK
{
	UNIT		*hMissile;
	UNIT		*hOwner;
	MISSILESTXT	*ptRec;
};
typedef BOOL (__fastcall *PFNMCOLLIDE)(UNIT *ptUnit, MISSILESEEK *ptSeek);
typedef void (__fastcall *PFNMDO)(UNIT *ptMissile);
typedef BOOL (__fastcall *PFNMHIT)(UNIT *ptMissile, UNIT *ptTarget);
struct MISSILECOLLIDE
{
	PFNMCOLLIDE	pfnCollide;
	DWORD		dwMask;
};
struct MISSILESPOT
{
	int			nDX;
	int			nDY;
	int			nDirection;
};
struct MISSILERATE
{
	int			nAbove;
	int			nEvery;
	int			nValue;
};
struct MISSILENEARARGS
{
	UNIT		*hSource;
	UNIT		*hSpawnLocation;
	int			nSkill;
	int			nLevel;
	int			nMaxVictims;
	int			dwMissile;
};

void __fastcall MissileSpawnKindsOnDisc(UNIT *ptMissile, int * pnMissiles, DWORD nKinds, int nRadius, int nOneIn, int nBelow);
static void __fastcall MissileUpdateStopAtAnimEnd(UNIT *ptMissile);
void __fastcall MissileSpawnTrail(UNIT *ptMissile, int nMissile, int nSteps, int nLoops);
static void __fastcall MissileUpdateTrail(UNIT *ptMissile);
void __fastcall MissileSpawnScattered(UNIT *ptMissile, DWORD nEveryN, int nCount, int nRadius, int nMissile);
static void __fastcall MissileUpdateCloud(UNIT *ptMissile);
static void __fastcall MissileUpdateBlaze(UNIT *ptMissile);
static void __fastcall MissileUpdateFirewallMaker(UNIT *ptMissile);
static void __fastcall MissileUpdateBoneSpirit(UNIT *ptMissile);
void __fastcall MissileOnMadeTrail(UNIT *ptMissile, DWORD dwSource);
static void __fastcall MissileUpdateChainLightning(UNIT *ptMissile);
static void __fastcall MissileUpdateMeteorCenter(UNIT *ptMissile);
UNIT * __fastcall MissileSpawnNearOnFrames(UNIT *ptMissile, int nRadius, int nEvery, int nMissile);
static void __fastcall MissileUpdateMonBlizCenter(UNIT *ptMissile);
static void __fastcall MissileUpdateKillAtAnimEnd(UNIT *ptMissile);
static void __fastcall MissileUpdateShake(UNIT *ptMissile);
static void __fastcall MissileUpdateTimedBursts(UNIT *ptMissile);
static void __fastcall MissileUpdateBlizzardCenter(UNIT *ptMissile);
static void __fastcall MissileUpdateTurnToTarget(UNIT *ptMissile);
static void __fastcall MissileUpdateFingerMageSpider(UNIT *ptMissile);
static void __fastcall MissileUpdateDiabWallMaker(UNIT *ptMissile);
static void __fastcall MissileUpdateCurseCenter(UNIT *ptMissile);
static void __fastcall MissileUpdateBoneSpear(UNIT *ptMissile);
static void __fastcall MissileUpdateFrozenOrb(UNIT *ptMissile);
static void __fastcall MissileUpdateFrozenOrbNova(UNIT *ptMissile);
static void __fastcall MissileUpdateBRDeathControl(UNIT *ptMissile);
static void __fastcall MissileUpdateBRDeathLightning(UNIT *ptMissile);
static void __fastcall MissileUpdateDenOfEvilLight(UNIT *ptMissile);
static void __fastcall MissileUpdateCairnStones(UNIT *ptMissile);
static void __fastcall MissileUpdateTowerMist(UNIT *ptMissile);
static void __fastcall MissileUpdateMephistoDeath(UNIT *ptMissile);
UNIT * __fastcall MissileSpawnFlame(UNIT *ptMissile, UNIT *ptOther, int nMissile, int nRadius);
static void __fastcall MissileUpdateMephistoFirewall(UNIT *ptMissile);
static void __fastcall MissileUpdateMephistoNoDraw(UNIT *ptMissile);
void __fastcall MissileSpawnDebris(UNIT *ptMissile, UNIT *ptOther, int nMissile, int nCount);
void __fastcall MissileSpawnBolt(UNIT *ptMissile, UNIT *ptOther, int nMissile, int nFrames, int nLevel);
void __fastcall MissileSpawnFallingRock(UNIT *ptMissile, UNIT *ptOther, int nMissile, int nRadius);
static void __fastcall MissileUpdateAndyControl(UNIT *ptMissile);
static void __fastcall MissileUpdateTowerChestSpawner(UNIT *ptMissile);
static void __fastcall MissileUpdateRideOwner(UNIT *ptMissile);
static void __fastcall MissileUpdateDistract(UNIT *ptMissile);
static void __fastcall MissileUpdateDistractFog(UNIT *ptMissile);
static void __fastcall MissileUpdateLightningJavelin(UNIT *ptMissile);
static void __fastcall MissileUpdateFireballTrail(UNIT *ptMissile);
static void __fastcall MissileUpdateBoulder(UNIT *ptMissile);
static void __fastcall MissileUpdateEruption(UNIT *ptMissile);
static void __fastcall MissileUpdateSpawnVines(UNIT *ptMissile);
static void __fastcall MissileUpdateVolcanoRocks(UNIT *ptMissile);
static void __fastcall MissileUpdateRecycleWait(UNIT *ptMissile);
static void __fastcall MissileUpdateSpawnNextBothWays(UNIT *ptMissile);
static void __fastcall MissileUpdateTigerWake(UNIT *ptMissile);
static void __fastcall MissileUpdateBaalTaunt(UNIT *ptMissile);
static void __fastcall MissileUpdateBladeCircle(UNIT *ptMissile);
static void __fastcall MissileUpdateChaosIce(UNIT *ptMissile);
static int __fastcall MissileOnHitSpawnFan(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitFireBall(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitGasPotion(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitExplosivePotion(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitHolyBolt(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitAddOverlay(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitImmolationArrow(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitBoneSpirit(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitFreezingArrowExplode(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitChainLightning(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitMeteorCenter(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitScatter(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitBoneSpear(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitLightningFury(UNIT *ptMissile, UNIT *ptTarget);
BOOL __fastcall MissileSpawnFuryBolt(SKILLUNITSEARCH *ptFound, UNIT *ptMissile);
BOOL __fastcall MissileSpawnHeavenBolt(SKILLUNITSEARCH *ptFound, UNIT *ptMissile);
static int __fastcall MissileOnHitFistOfHeavensDelay(UNIT *ptMissile, UNIT *ptTarget);
DWORD __fastcall MissileSpawnRingOfEight(UNIT *ptMissile, UNIT *ptOther, int nMissile, int nSkill, int nLevel, int nStride);
static int __fastcall MissileOnHitPantherPotGreen(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitGrimWard(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitFrozenOrb(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitSpawnBurst(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitFirehead(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitMephistoFlyingRocks(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitMephistoNoDraw(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitHellMeteorDown(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitCatapultLand(UNIT *ptMissile, UNIT *ptTarget);
void __fastcall MissileOnMadeChargedBolt(UNIT *ptMissile, DWORD dwArg);
int __fastcall MissileOnHitChargedBall(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitSpikeBall(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitMeteorBall(UNIT *ptMissile, UNIT *ptTarget);
void __fastcall MissileSpawnBurst(UNIT *ptFrom, int nInner, int nVelocity, int nOuter, int nOuterMissile);
static int __fastcall MissileOnHitLightningJavelin(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitLargeMonster(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitBoulderEmerge(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitSpawnVine(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitRockLand(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitRecycleVine(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitBaalMinions(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitNihlathakBurst(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitEndShake(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileTestCollideMonster(UNIT *ptMissile, MISSILESEEK *ptSeek);
static int __fastcall MissileTestCollidePlayer(UNIT *ptMissile, MISSILESEEK *ptSeek);
static int __fastcall MissileTestCollidePlayerMonster(UNIT *ptMissile, MISSILESEEK *ptSeek);
static int __fastcall MissileTestCollideCanDestroy(UNIT *ptMissile, MISSILESEEK *ptSeek);
static int __fastcall MissileOnHitIceBreak(UNIT *ptMissile, UNIT *ptTarget);
UNIT * __fastcall MissileSpawnFootPrint(UNIT *ptMissile, int nStartFrame);
static int __fastcall MissileOnHitHealingBolt(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateDiabloAppears(UNIT *ptMissile);
static void __fastcall MissileUpdateHFSpirit(UNIT *ptMissile);
static void __fastcall MissileUpdateHFFragmentThird(UNIT *ptMissile);
static void __fastcall MissileUpdateHFFragmentPair(UNIT *ptMissile);
static int __fastcall MissileOnHitHFFragmentFirst(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitHFFragmentSecond(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateHFControl(UNIT *ptMissile);
static void __fastcall MissileUpdateIzualControl(UNIT *ptMissile);
static void __fastcall MissileUpdateHoradricStaff(UNIT *ptMissile);
static int __fastcall MissileOnHitRadamentHandOfGod(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateRadamentDeath(UNIT *ptMissile);
static void __fastcall MissileUpdateTaintedSunControl(UNIT *ptMissile);
static int __fastcall MissileOnHitTaintedSunFlash(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateTaintedSunBall(UNIT *ptMissile);
static void __fastcall MissileUpdateQueenDeathCenter(UNIT *ptMissile);
static int __fastcall MissileOnHitQueenDeathGlob(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateDurielDeathControl(UNIT *ptMissile);
static int __fastcall MissileOnHitDurielDeathRock(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateSpawnNextByParam(UNIT *ptMissile);
void __fastcall MissileSpawnShenkCatapult(UNIT *ptMissile, UNIT *ptOther, int nMissile);
static void __fastcall MissileUpdateNihlathakDeath(UNIT *ptMissile);
void __fastcall MissileSpawnSideSpark(UNIT *ptMissile, UNIT *ptOther);
static void __fastcall MissileUpdateCircleAround(UNIT *ptMissile);
static void __fastcall MissileUpdateBaalDeath(UNIT *ptMissile);
void __fastcall MissileSpawnStone(UNIT *ptMissile, int nAtX, int nAtY);
static void __fastcall MissileUpdateBaalSpirit(UNIT *ptMissile);
static void __fastcall MissileUpdateQuakeShake(UNIT *ptMissile);
static void __fastcall MissileUpdateStoneChip(UNIT *ptMissile);
static int __fastcall MissileOnHitColdBall(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateAnyaSteam(UNIT *ptMissile);
void __fastcall MissileSpawnSteam(UNIT *ptMissile, UNIT *ptSpawn, int nX, int nY);
static void __fastcall MissileUpdateAncientDeath(UNIT *ptMissile);
static void __fastcall MissileUpdateCircleEveryOther(UNIT *ptMissile);
static int __fastcall MissileOnHitTauntLightning(UNIT *ptMissile, UNIT *ptTarget);
static int __fastcall MissileOnHitTauntPoison(UNIT *ptMissile, UNIT *ptTarget);
void __fastcall MissileUpdateDefault(UNIT *ptMissile);
static void __fastcall MissileRemove(UNIT *ptMissile);
UNIT * __fastcall ClientKillMissile(UNIT *ptMissile, UNIT *ptTarget, int fExplode);
static void __fastcall MissileOnStateEnd(UNIT *ptUnit, DWORD dwState, STATLIST *hList);
UNIT * __fastcall MissileSpawnAtPosition(UNIT *ptMissile, int nMissile, int nX, int nY, int nSkill, int nLevel);
UNIT * __fastcall MissileSpawnTowardsPosition(UNIT *ptMissile, int nMissile, int nX, int nY, int nSkill, int nLevel);
UNIT * __fastcall MissileSpawnWithParticles(UNIT *ptMissile, int nMissile, int nDX, int nDY, int nToX2, int nToY2, int nSkill, int nLevel, int nHeight);
UNIT * __fastcall MissileSpawnFromOwnerAtTarget(UNIT *ptMissile, int nMissile, int nSkill, int nLevel);

static int sganMeteorKinds[3] = { 69, 104, 105 };

DWORD sgdwMissileLightSwitch = 1;

static MISSILECOLLIDE sgatMissileCollide[9] =
{
	{ NULL, 0 },
	{ MissileTestCollidePlayer, 132 },
	{ MissileTestCollideMonster, 260 },
	{ MissileTestCollidePlayerMonster, 388 },
	{ NULL, 0 },
	{ MissileTestCollideMonster, 260 },
	{ NULL, 4 },
	{ MissileTestCollideCanDestroy, 64 },
	{ MissileTestCollidePlayerMonster, 389 },
};

static PFNMDO sgapfnMissileDo[91] =
{
	NULL,
	MissileUpdateDefault,
	MissileUpdateStopAtAnimEnd,
	MissileUpdateTrail,
	MissileUpdateCloud,
	MissileUpdateBlaze,
	MissileUpdateFirewallMaker,
	MissileUpdateBoneSpirit,
	MissileUpdateChainLightning,
	MissileUpdateMeteorCenter,
	MissileUpdateMonBlizCenter,
	MissileUpdateKillAtAnimEnd,
	MissileUpdateShake,
	MissileUpdateBlizzardCenter,
	MissileUpdateTurnToTarget,
	MissileUpdateFingerMageSpider,
	MissileUpdateDiabWallMaker,
	MissileUpdateCurseCenter,
	MissileUpdateBoneSpear,
	MissileUpdateFrozenOrb,
	MissileUpdateFrozenOrbNova,
	MissileUpdateBRDeathControl,
	MissileUpdateBRDeathLightning,
	MissileUpdateDenOfEvilLight,
	MissileUpdateCairnStones,
	MissileUpdateTowerMist,
	MissileUpdateMephistoDeath,
	MissileUpdateMephistoFirewall,
	MissileUpdateMephistoNoDraw,
	MissileUpdateAndyControl,
	MissileUpdateTowerChestSpawner,
	MissileUpdateHoradricStaff,
	MissileUpdateRadamentDeath,
	MissileUpdateTaintedSunControl,
	MissileUpdateTaintedSunBall,
	MissileUpdateQueenDeathCenter,
	MissileUpdateDurielDeathControl,
	MissileUpdateDiabloAppears,
	MissileUpdateHFControl,
	MissileUpdateHFFragmentPair,
	MissileUpdateHFFragmentThird,
	MissileUpdateHFSpirit,
	MissileUpdateIzualControl,
	MissileUpdateRideOwner,
	MissileUpdateDistract,
	MissileUpdateDistractFog,
	MissileUpdateLightningJavelin,
	MissileUpdateBoulder,
	MissileUpdateEruption,
	MissileUpdateSpawnVines,
	MissileUpdateVolcanoRocks,
	MissileUpdateRecycleWait,
	MissileUpdateSpawnNextBothWays,
	MissileUpdateTigerWake,
	MissileUpdateAnyaSteam,
	MissileUpdateAncientDeath,
	MissileUpdateBaalTaunt,
	MissileUpdateBladeCircle,
	MissileUpdateChaosIce,
	MissileUpdateStoneChip,
	MissileUpdateCircleEveryOther,
	MissileUpdateSpawnNextByParam,
	MissileUpdateNihlathakDeath,
	MissileUpdateCircleAround,
	MissileUpdateBaalDeath,
	MissileUpdateBaalSpirit,
	MissileUpdateQuakeShake,
	MissileUpdateTimedBursts,
	MissileUpdateFireballTrail,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
};
static int sgnMissileDoFns = 91;

static PFNMHIT sgapfnMissileHit[81] =
{
	NULL,
	MissileOnHitFireBall,
	MissileOnHitGasPotion,
	MissileOnHitExplosivePotion,
	MissileOnHitSpawnBurst,
	NULL,
	NULL,
	NULL,
	NULL,
	MissileOnHitHolyBolt,
	MissileOnHitAddOverlay,
	NULL,
	MissileOnHitImmolationArrow,
	MissileOnHitBoneSpirit,
	MissileOnHitFreezingArrowExplode,
	NULL,
	MissileOnHitChainLightning,
	NULL,
	MissileOnHitMeteorCenter,
	MissileOnHitScatter,
	NULL,
	NULL,
	NULL,
	NULL,
	MissileOnHitBoneSpear,
	MissileOnHitLightningFury,
	MissileOnHitFistOfHeavensDelay,
	NULL,
	MissileOnHitPantherPotGreen,
	MissileOnHitGrimWard,
	MissileOnHitFrozenOrb,
	MissileOnHitIceBreak,
	MissileOnHitFirehead,
	MissileOnHitMephistoFlyingRocks,
	MissileOnHitMephistoNoDraw,
	NULL,
	MissileOnHitHellMeteorDown,
	MissileOnHitRadamentHandOfGod,
	MissileOnHitTaintedSunFlash,
	MissileOnHitQueenDeathGlob,
	MissileOnHitHealingBolt,
	MissileOnHitDurielDeathRock,
	MissileOnHitHFFragmentFirst,
	MissileOnHitHFFragmentSecond,
	MissileOnHitCatapultLand,
	NULL,
	MissileOnHitChargedBall,
	MissileOnHitSpikeBall,
	MissileOnHitColdBall,
	NULL,
	MissileOnHitMeteorBall,
	MissileOnHitLightningJavelin,
	MissileOnHitLargeMonster,
	MissileOnHitBoulderEmerge,
	MissileOnHitSpawnVine,
	MissileOnHitRockLand,
	MissileOnHitRecycleVine,
	MissileOnHitBaalMinions,
	NULL,
	NULL,
	MissileOnHitNihlathakBurst,
	MissileOnHitEndShake,
	MissileOnHitTauntLightning,
	MissileOnHitTauntPoison,
	MissileOnHitSpawnFan,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
};
static int sgnMissileHitFns = 81;

static __inline MISSILESTXT *UnitGetMissilesRec(UNIT *ptUnit)
{
	return DataTblsGetMissiles(UnitGetClass(ptUnit));
}

static __inline short MissileRecGetSub(MISSILESTXT *ptRec, int nIndex)
{
	if (ptRec == NULL)
		return -1;
	return ptRec->CltSubMissile[nIndex];
}

static __inline int MissileCalcSkillLength(int nSkill, int nLevel)
{
	PTSKILLSTXT ptSkill;

	ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
		return 0;
	if (nLevel <= 0)
		return 0;
	return (nLevel - 1) * ptSkill->Param[3] + ptSkill->Param[2];
}

static __inline BOOL MissileTestSteamPlace(GAMEROOM *hRoom, int nMaxSquare, int nX, int nY, int nDX, int nDY)
{
	POINT tFrom;
	POINT tTo;

	if (!hRoom)
		return FALSE;
	int nSquare = nDX * nDX + nDY * nDY;
	if (nSquare > nMaxSquare)
		return FALSE;
	tFrom.x = nX;
	tFrom.y = nY;
	tTo.x = nX + nDX;
	tTo.y = nY + nDY;
	return !CollisnTestLine(hRoom, &tFrom, &tTo, 4);
}

static int MissileGetTauntInterval(UNIT *ptMissile)
{
	int nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (nUsed < 125)
	{
		return 25;
	}
	if (nUsed < 175)
	{
		return 10;
	}

	return nUsed < 300 ? 3 : 15;
}

static int MissileGetCloudRadius(MISSILESTXT *ptRec, int nLeft)
{
	if (nLeft >= 30)
	{
		int nEnd;
		if (nLeft < 85)
		{
			return (nLeft - 15) / 4;
		}

		nEnd = ptRec->nRange - 50;
		if (nLeft < nEnd)
		{
			return 12;
		}
		if (nLeft < ptRec->nRange)
		{
			nEnd = nLeft - nEnd;
			return 12 - nEnd / 4;
		}
	}

	return 1;
}

static void MissileSetHoming(UNIT *ptMissile, UNIT *ptOther)
{
	int nClass;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptOther);
	if (!ptRec)
	{
		return;
	}
	if (ptMissile)
	{
		nClass = UnitIsDead(ptMissile);
		if (nClass)
		{
			ptMissile = 0;
		}
	}

	nClass = (int)ptRec->nRange + ((int)MissileGetLevel(ptOther) - 1) * (int)ptRec->LevRange;
	MissileSetRange(ptOther, nClass);
	MissileSetRangeLeft(ptOther, nClass);
	PATH *hPath = ptOther->ptPath;
	if (ptMissile)
	{
		PathSetTarget(hPath, ptMissile);
		MissileSetScratchFirst(ptOther, 5);
		nClass = (int)UnitGetProximityMetric(ptOther, ptMissile);
	}
	else
	{
		int nPos;
		int nToX2;
		DWORD nSideStep = (int)MissileGetScratchSecond(ptOther);
		DWORD nDY = nSideStep >> 16;
		nPos = ClientUnitGetX(ptOther);

		nToX2 = (short)nSideStep + nPos;
		nPos = ClientUnitGetY(ptOther);

		int nToY2 = (short)nDY + nPos;
		PathSetTargetCoord(hPath, nToX2, nToY2);
		MissileSetScratchFirst(ptOther, 6);
		nClass = UnitUtilGetDistance(ptOther, nToX2, nToY2);
	}
	if (nClass >= 25)
	{
		return;
	}

	PathCompute(hPath, ptOther, 0);
}

static BOOL MissileFindBoneSpiritTarget(UNIT *ptMissile)
{
	if (ptMissile)
	{
		int nRadius = ptMissile->dwClassId;
		MISSILESTXT *ptRec = DataTblsGetMissiles(nRadius);
		if (!ptRec)
		{
			return 1;
		}

		nRadius = ptRec->Param[1];
		DWORD dwState = (int)MissileGetScratchFirst(ptMissile);
		if (dwState & 4)
		{
			return 1;
		}

		UNIT *ptOwner = UnitFindReferenced(ptMissile);
		if (!ptOwner)
		{
			return 1;
		}

		MissileSetHoming(SkillsFindNextUnitNear(ptOwner, ClientUnitGetX(ptMissile), ClientUnitGetY(ptMissile), nRadius, 3, -1, 0), ptMissile);
		return 0;
	}
	else
	{
		return 1;
	}
}

static __inline DWORD MissileTestFlag3(UNIT *p)
{
	if (!p)
	{
			return 0;
	}
	return p->dwFlags0 >> 3 & 1;
}

static __inline DWORD MissileTestFlag2(UNIT *p)
{
	if (!p)
	{
			return 0;
	}
	return p->dwFlags0 >> 2 & 1;
}

static DWORD MissileTestCanHit(UNIT *ptMissile, UNIT *ptSeen, UNIT *ptOther, MISSILESTXT *ptRec)
{
	if (!UnitReadFlag0(ptSeen, 8))
	{
		return 0;
	}
	if (!UnitReadFlag0(ptSeen, 4))
	{
		return 0;
	}
	if (ptRec->NextHit && StatsGetState(ptSeen, 86))
	{
		return 0;
	}
	if (MissileTestLastCollideUnit(ptMissile, ptSeen))
	{
		return 0;
	}
	if (ptOther && !UnitTestSelectEnemy(ptOther, ptSeen) && !ptRec->CollideFriend)
	{
		return 0;
	}
	return 1;
}

static void MissileUpdateFlicker(UNIT *ptMissile)
{
	MISSILESTXT *ptRec;
	ptRec = UnitGetMissilesRec(ptMissile);
	if (ptMissile->nAnimPos & 768U)
	{
		return;
	}

	LIGHT *ptLight = (LIGHT *)ptMissile->field_84;
	if (!ptLight)
	{
		return;
	}

	int nLightNow = DLightMapGetRadius(ptLight);
	if (nLightNow < (int)(DWORD)ptRec->Light)
	{
		return;
	}

	int nRadius = ptRec->Light + ClientSeedRand(&ptMissile->tSeed, (DWORD)ptRec->Flicker);
	DLightMapSetRadius(ptLight, nRadius);
}

static int MissileGetSpiritInterval(int nUsed)
{
	if (nUsed < 150)
	{
		return 20;
	}
	if (nUsed < 200)
	{
		return 15;
	}
	if (nUsed < 225)
	{
		return 10;
	}

	return nUsed < 375 ? 5 : 25;
}

static int MissileSpendPierce(UNIT *ptMissile)
{
	int nResult = 3;
	MISSILESTXT *ptRec = DataTblsGetMissiles(MissileGetClassId(ptMissile));
	if (!(ptRec->abFlags[0] & gdwBitMasks[2]))
		return 3;
	int nPierce = StatsUnitGetValue(ptMissile, 328, 0);
	if (nPierce)
	{
		nResult = 2;
		StatsUnitSetValue(ptMissile, 328, nPierce - 1, 0);
	}
	return nResult;
}

static __inline DWORD MissileTestFlag21(UNIT *p)
{
	if (!p)
	{
			return 0;
	}
	return p->dwFlags0 >> 21 & 1;
}

static void MissileRollPierce(UNIT *ptMissile, UNIT *ptOther)
{
	MISSILESTXT *ptRec;
	D2SEED tSeed;
	int nPierce = 0;
	if (!(!ptOther || ptOther->eType == UNIT_PLAYER || ptOther->eType == UNIT_MONSTER))
	{
		return;
	}

	int nClass = MissileGetClassId(ptMissile);
	ptRec = DataTblsGetMissiles(nClass);
	if (!(ptRec->abFlags[0] & gdwBitMasks[2]))
	{
		return;
	}

	int nChanceSum = StatsUnitGetValue(ptOther, 166, 0) + StatsGetTotalValue(ptOther, 156, 0);
	if (!nChanceSum)
	{
		return;
	}
	if (UnitGetType(ptOther) == UNIT_PLAYER && UnitGetPlayer() != ptOther)
	{
		nChanceSum = 100;
		SeedSet(&tSeed, 0);
	}
	else
	{
		SeedSet(&tSeed, StatsUnitGetBaseValue(ptOther, 328, 0));
	}

	while (true)
	{
		int nRoll = nPierce < 4 ? (int)(ClientSeedNext(&tSeed), tSeed.dwLow % 100) : nChanceSum;
		if (nRoll >= nChanceSum)
		{
			break;
		}

		nPierce++;
	}

	StatsUnitSetValue(ptMissile, 328, nPierce, 0);
}

static __inline int MissileApplyRatio(int nValue, int nFactor, int nDivisor)
{
	if (!nDivisor)
	{
		return 0;
	}
	if (nValue > 1048576)
	{
		if (nDivisor > (nValue >> 4))
		{
			return (int)((__int64)nValue * nFactor / nDivisor);
		}
		return nFactor * (nValue / nDivisor);
	}
	if (nFactor > 65536)
	{
		if (nDivisor > (nFactor >> 4))
		{
			return (int)((__int64)nValue * nFactor / nDivisor);
		}
		return nValue * (nFactor / nDivisor);
	}
	return nFactor * nValue / nDivisor;
}

__inline int MissileRollBetween(D2SEED *ptSeed, int nMin, int nMax)
{
	if (nMin >= nMax)
		return nMin;
	return ClientSeedRand(ptSeed, nMax - nMin + 1) + nMin;
}

static __inline BOOL MissileTestLargeTarget(UNIT *ptTarget)
{
	if (!ptTarget)
		return TRUE;
	if (ptTarget->eType != UNIT_MONSTER)
	{
		return 0;
	}

	int nClass = ptTarget->dwClassId;
	return MonStats2TestFlag(MonStats2GetRec(nClass), MONSTATS2TXT_FLAG_large);
}

static __inline int MissileRollSpread(D2SEED *ptSeed, int nRadius)
{
	return ClientSeedRand(ptSeed, nRadius * 2) - nRadius;
}
static void MissileSpawnRandomNear(int nRadius, int nMissile, UNIT *ptMissile)
{

	CMISSILEARGS tArgs;
	int nDX = MissileRollSpread((D2SEED *)&ptMissile->tSeed, nRadius);
	int nDY = MissileRollSpread((D2SEED *)&ptMissile->tSeed, nRadius);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 33;
	tArgs.hSource = UnitFindReferenced(ptMissile);
	tArgs.nX = ClientUnitGetX(ptMissile);
	tArgs.nY = ClientUnitGetY(ptMissile);
	tArgs.nDX = ClientUnitGetX(ptMissile) + nDX;
	tArgs.nDY = ClientUnitGetY(ptMissile) + nDY;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.dwMissile = nMissile;
	MissileSpawnFromArgs(&tArgs);
}

static void __fastcall MissileSpawnToObject(int nObjectKind, UNIT *ptMissile, UNIT *ptOther)
{
	CMISSILEARGS tArgs;
	UNIT *ptObject = UnitGetFromId(nObjectKind, UNIT_OBJECT);
	if (!ptObject)
	{
		return;
	}

	int nDeltaX = ClientUnitGetX(ptMissile) - ClientUnitGetX(ptObject);
	int nDeltaY = ClientUnitGetY(ptMissile) - ClientUnitGetY(ptObject);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.hSource = ptOther;
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.dwMissile = 377;
	ptObject = MissileSpawnFromArgs(&tArgs);
	if (!ptObject)
	{
		return;
	}

	ParticleCreateOnUnit(ptObject);
	ParticleSetPlace(ptObject, 0, 0, 0);
	ParticleSetSpeed(ptObject, 0, 0, 2, 1);
	ParticleSetAcceleration(ptObject, 0, 0, 0, 1);
	MissileSetScratchFirst(ptObject, nDeltaX);
	MissileSetScratchSecond(ptObject, nDeltaY);
}

static void MissileSpawnHandRing(UNIT *ptMissile, int nToX2)
{
	MISSILESTXT *ptRec = DataTblsGetMissiles(374);
	int anCircleX[14] = { -4, 2, 4, -3, -2, 3, 5, -3, -5, 5, -6, -1, 0, 6 };
	int anCircleY[14] = { 6, 4, -4, -2, 1, 7, 0, 3, -4, -3, 4, -5, 5, -3 };
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return;
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 33026;
	tArgs.dwMissile = 374;
	tArgs.hSource = ptOwner;
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	for (int i = 0; i < (int)arrsize(anCircleX); i++)
	{
		int nDX = anCircleX[i];
		int nDY = anCircleY[i];
		tArgs.nDX = nDX;
		tArgs.nDY = nDY;
		int nAbsX = ClientAbs(nDX);
		int nAbsY = ClientAbs(nDY);
		int nDist;
		if (nDX >= nDY)
		{
			nDist = (nAbsX + 2 * nAbsY) >> 1;
		}
		else
		{
			nDist = (nAbsY + 2 * nAbsX) >> 1;
		}
		tArgs.nRange = ptRec->nRange * nDist / 6;
		UNIT *ptPart = MissileSpawnFromArgs(&tArgs);
		if (ptPart)
		{
			MissileSetScratchFirst(ptPart, nToX2);
			MissileSetScratchSecond(ptPart, ClientSeedNext(&ptMissile->tSeed) % 35 + 10);
		}
	}
}

static void MissileSpawnBaalSpirit(UNIT *ptMissile, UNIT *ptOther)
{
	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 2;
	tArgs.hSource = ptMissile;
	tArgs.hSpawnLocation = ptOther;
	tArgs.nDX = 20 - ClientSeedRand(&ptOther->tSeed, 40);
	tArgs.nDY = 20 - ClientSeedRand(&ptOther->tSeed, 40);
	tArgs.dwMissile = 285;
	tArgs.nSkill = MissileGetIndexedByte(ptOther);
	tArgs.nLevel = (int)MissileGetLevel(ptOther);
	if (!tArgs.nDX && !tArgs.nDY)
	{
		tArgs.nDX = ClientSeedRand(&ptOther->tSeed, 19) + 1;
	}

	UNIT *ptNew = MissileSpawnFromArgs(&tArgs);
	if (!ptNew)
	{
		return;
	}

	MissileSetScratchFirst(ptNew, tArgs.nDX);
	MissileSetScratchSecond(ptNew, tArgs.nDY);
	ParticleSetPlace(ptNew, 0, 0, -10);
}

void __fastcall MissileSpawnKindsOnDisc(UNIT *ptMissile, int * pnMissiles, DWORD nKinds, int nRadius, int nOneIn, int nBelow)
{
	if (!UnitGetPathRoom(ptMissile))
	{
		return;
	}

	int i = 0;
	int j = 0;
	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (!ptSeed)
	{
		return;
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1;
	if (nOneIn)
	{
		tArgs.dwFlags = 32769;
	}

	tArgs.hSource = UnitFindReferenced(ptMissile);
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);

	int nX = ClientUnitGetX(ptMissile);
	int nY = ClientUnitGetY(ptMissile);
	int nRadiusSq = nRadius * nRadius;
	for (i = -nRadius; i <= nRadius; ++i)
	{
		for (j = -nRadius; j <= nRadius; ++j)
		{
			if (!MissileTestSteamPlace(UnitGetPathRoom(ptMissile), nRadiusSq, nX + i, nY + j, i, j))
			{
				continue;
			}

			GAMEROOM *hRoom = DLightMapFindRoom(UnitGetPathRoom(ptMissile), nX + i, nY + j);
			if (!hRoom || DungeonRoomIsTown(hRoom))
			{
				continue;
			}

			if (nOneIn)
			{
				tArgs.nRange = ClientSeedRand(ptSeed, 25) + nOneIn - 12;
			}
			tArgs.nX = nX + i;
			tArgs.nY = nY + j;
			tArgs.dwMissile = pnMissiles[ClientSeedRand(ptSeed, nKinds)];
			int nRoll = ClientSeedRand(ptSeed, 100);
			if (nRoll < nBelow)
			{
				MissileSpawnFromArgs(&tArgs);
			}
		}
	}
}

static void __fastcall MissileUpdateStopAtAnimEnd(UNIT *ptMissile)
{
	if (UnitTestAnimComplete(ptMissile))
	{
		UnitSetDead(ptMissile);
		PathSetVelocity(ptMissile->ptPath, 0, D2_THIS_FILE, 127);
	}

	int nScreenX = UnitGetScreenX(ptMissile) - ScrollGetOffsetX();
	if (nScreenX < 0 || nScreenX > gnViewWidth)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	int nScreenY = UnitGetScreenY(ptMissile) - ScrollGetOffsetY();
	if (nScreenY < 0 || nScreenY > gnVisibleHeight + 64)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	MissileSetRangeLeft(ptMissile, 128);
	MissileUpdateDefault(ptMissile);
}

void __fastcall MissileSpawnTrail(UNIT *ptMissile, int nMissile, int nSteps, int nLoops)
{
	CMISSILEARGS tArgs;
	DWORD dwCrossed = StepTestSquareCrossed(ptMissile->ptPath);
	if (!dwCrossed)
		return;

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 5;
	if (nSteps > 0)
	{
		tArgs.nRange = nSteps;
		tArgs.dwFlags = 32773;
	}
	if (nLoops > 0)
	{
		tArgs.nSubLoops = nLoops;
		tArgs.dwFlags |= 8;
	}

	tArgs.hSource = UnitFindReferenced(ptMissile);
	tArgs.hSpawnLocation = ptMissile;
	tArgs.dwMissile = nMissile;
	int nAcross = ClientUnitGetX(ptMissile);

	tArgs.nX = nAcross;
	int nDown = ClientUnitGetY(ptMissile);

	tArgs.nY = nDown;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.nSubLoops = tArgs.nLevel * 2 - 2;
	MissileSpawnFromArgs(&tArgs);
}

static void __fastcall MissileUpdateTrail(UNIT *ptMissile)
{
	MISSILESTXT *ptRec;
	int nClass;
	DWORD dwCrossed = StepTestSquareCrossed(ptMissile->ptPath);
	if (dwCrossed)
	{
		int nLevel;
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (ptRec && ptRec->CltSubMissile[0] >= 0)
		{
			nLevel = (int)MissileGetLevel(ptMissile);
			nLevel = MissileCalcMissFormula(ptMissile, UnitFindReferenced(ptMissile), ptRec->CltCalc1, nClass, nLevel);
			MissileSpawnTrail(ptMissile, (int)ptRec->CltSubMissile[0], 0, nLevel);
		}
	}

	MissileUpdateDefault(ptMissile);
}

void __fastcall MissileSpawnScattered(UNIT *ptMissile, DWORD nEveryN, int nCount, int nRadius, int nMissile)
{
	if ((int)nMissile < 0 || (int)nMissile >= sgptDataTables->nNumMissiles)
	{
		return;
	}

	if ((int)MissileGetRangeLeft(ptMissile) && (DWORD)ClientSeedRand(&ptMissile->tSeed, nEveryN) > 0)
	{
		return;
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 32;
	tArgs.hSource = UnitFindReferenced(ptMissile);
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.dwMissile = nMissile;

	int nDX = 0;
	int nDY = 0;
	int nX = ClientUnitGetX(ptMissile);
	int nY = ClientUnitGetY(ptMissile);
	for (int i = 0; i < nCount; ++i)
	{
		nDX = ClientSeedRand(&ptMissile->tSeed, 2 * nRadius) - nRadius;
		nDY = ClientSeedRand(&ptMissile->tSeed, 2 * nRadius) - nRadius;
		nDX += nDX < 0 ? -nRadius : nRadius;
		nDY += nDY < 0 ? -nRadius : nRadius;
		tArgs.nDX = nDX + nX;
		tArgs.nDY = nDY + nY;
		MissileSpawnFromArgs(&tArgs);
	}
}

static void __fastcall MissileUpdateCloud(UNIT *ptMissile)
{
	MISSILESTXT *ptRec;
	ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	MissileSpawnScattered(ptMissile, ptRec->CltParam[0], ptRec->CltParam[1], ptRec->CltParam[2], (int)ptRec->CltSubMissile[0]);
	MissileUpdateDefault(ptMissile);
	return;
}

static void __fastcall MissileUpdateBlaze(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nFrame = ptMissile->nAnimPos >> 8;
	if (nFrame == ptRec->SubStart - 1)
	{
		ptMissile->nAnimPos = (ClientSeedRand(&ptMissile->tSeed, (DWORD)ptRec->SubStop - (DWORD)ptRec->SubStart) + nFrame) << 8;
	}
	else if ((int)MissileGetRangeLeft(ptMissile) == ptRec->SubStart)
	{
		int nFrameNow = ptRec->SubStart - 3;
		if (nFrameNow < 0)
			nFrameNow = 0;
		ptMissile->nAnimPos = nFrameNow << 8;
	}
	else if ((int)MissileGetRangeLeft(ptMissile) < (int)(DWORD)ptRec->SubStart)
	{
		nFrame -= 2;
		if (nFrame < 0)
			nFrame = 0;
		ptMissile->nAnimPos = nFrame << 8;
	}

	MissileUpdateDefault(ptMissile);
}

static __inline void MissileCopyPlace(UNIT *ptTo, UNIT *ptFrom)
{
	int nX = UnitGetXFixed(ptFrom);
	int nY = UnitGetYFixed(ptFrom);
	PATH *ptPath = ptTo->ptPath;

	PathSetRawX(ptPath, nX);
	PathSetRawY(ptPath, nY);
}

static void __fastcall MissileUpdateFirewallMaker(UNIT *ptMissile)
{
	CMISSILEARGS tArgs;
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	int nPart = StepTestSquareCrossed(ptMissile->ptPath);
	if (nPart)
	{
		MISSILESTXT *ptRec;
		ptRec = UnitGetMissilesRec(ptMissile);
		if (!ptRec || ptRec->CltSubMissile[0] < 0)
		{
			MissileRemove(ptMissile);
			return;
		}

		int nStartX = ClientUnitGetX(ptMissile);
		int nHereY = ClientUnitGetY(ptMissile);
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 33;
		tArgs.hSource = ptOwner;
		tArgs.nX = nStartX;
		tArgs.nY = nHereY;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
		MISSILESTXT *ptSubRec = DataTblsGetMissiles(ptRec->CltSubMissile[0]);
		if (!ptSubRec)
		{
			MissileRemove(ptMissile);
			return;
		}

		if (ptSubRec->nRange)
		{
			tArgs.dwFlags |= 32768;
			tArgs.nRange = ptSubRec->nRange;
		}
		if (ptRec->CltSubMissile[1] >= 0)
		{
			if (ptRec->CltSubMissile[2] >= 0)
			{
				nPart = ClientSeedRand(&ptMissile->tSeed, 3);
				switch (nPart)
				{
					case 0:
						{
							tArgs.dwMissile = (int)ptRec->CltSubMissile[1];
							break;
						}
					case 1:
						{
							tArgs.dwMissile = (int)ptRec->CltSubMissile[2];
							break;
						}
				}
			}
			else
			{
				nPart = ClientSeedRand(&ptMissile->tSeed, 2);
				if (!nPart)
				{
					tArgs.dwMissile = (int)ptRec->CltSubMissile[1];
				}
			}
		}
		if (!ptRec->CltParam[0] || (nPart = ClientSeedRand(&ptMissile->tSeed, ptRec->CltParam[0]) , nPart != 0))
		{
			tArgs.dwFlags |= 16384;
		}

		tArgs.nDX = ClientUnitGetX(ptMissile);
		tArgs.nDY = ClientUnitGetY(ptMissile);
		UNIT *ptSub = MissileSpawnFromArgs(&tArgs);
		if (ptSub)
		{
			MissileCopyPlace(ptSub, ptMissile);
		}
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBoneSpirit(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (DungeonRoomIsTown(UnitGetPathRoom(ptMissile)))
	{
		MissileRemove(ptMissile);
		return;
	}

	if ((int)MissileGetScratchFirst(ptMissile) & 1)
	{
		UnitModeRemoveStaleTarget(ptMissile);
		UNIT *ptTarget = PathGetTarget(ptMissile->ptPath);
		if (ptTarget && (UnitIsDead(ptTarget) || ptOwner && !UnitTestSelectEnemy(ptOwner, ptTarget)))
		{
			ptTarget = 0;
		}

		int nEveryRecalc = ptRec->CltParam[0];
		if (nEveryRecalc <= 0)
		{
			nEveryRecalc = 5;
		}
		if (ptTarget && !((int)MissileCalcRangeUsed(ptMissile) % nEveryRecalc))
		{
			int nDistance = (int)UnitGetProximityMetric(ptMissile, ptTarget);
			if (nDistance > 3 && nDistance < 25)
			{
				PathCompute(ptMissile->ptPath, ptMissile, 0);
			}
		}
	}

	MissileUpdateDefault(ptMissile);
}

void __fastcall MissileOnMadeTrail(UNIT *ptMissile, DWORD dwSource)
{
	DWORD nRolled;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && dwSource))
	{
		return;
	}

	int nAnimShift = 0;
	if (ptRec->CltParam[1] > 0)
	{
		nRolled = ClientSeedRand(&((UNIT *)dwSource)->tSeed, ptRec->CltParam[1]);
		nAnimShift = nRolled - ptRec->CltParam[1] / 2;
	}

	ParticleSetPlace(ptMissile, 0, 0, nAnimShift);
	PathSetFacingImmediate(ptMissile->ptPath, PathGetFacing(((UNIT *)dwSource)->ptPath));
	PathSetFacingFree(ptMissile->ptPath, 0);
	nRolled = ClientSeedRand(&ptMissile->tSeed, (DWORD)ptRec->AnimLen);
	ptMissile->nAnimPos = nRolled << 8;
}

static void __fastcall MissileUpdateChainLightning(UNIT *ptMissile)
{
	int nUsed;
	DWORD dwCrossed;
	MISSILESTXT *ptRec;
	ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}
	if (ptRec->CltSubMissile[0] < 0)
	{
		MissileRemove(ptMissile);
		return;
	}

	nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (nUsed >= (int)(DWORD)ptRec->InitSteps)
	{
		dwCrossed = StepTestSquareCrossed(ptMissile->ptPath);
		if (dwCrossed)
		{
			CMISSILEARGS tArgs;
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwFlags = 1;
			tArgs.hSource = UnitFindReferenced(ptMissile);
			tArgs.nX = ClientUnitGetX(ptMissile);
			tArgs.nY = ClientUnitGetY(ptMissile);
			tArgs.nSkill = MissileGetIndexedByte(ptMissile);
			tArgs.nLevel = (int)MissileGetLevel(ptMissile);
			tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
			tArgs.nSubLoops = ptRec->CltParam[0] < 1 ? 1 : ptRec->CltParam[0];

			tArgs.pfnModify = MissileOnMadeTrail;
			tArgs.dwModifyArg = (int)ptMissile;
			MissileSpawnFromArgs(&tArgs);
		}
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateMeteorCenter(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	if (ptRec->CltSubMissile[0] < 0)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nSkill = MissileGetIndexedByte(ptMissile);
	PTSKILLSTXT ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nTicks = D2Max(1, ptRec->CltParam[0]);
	int nPlaneStep = D2Max(1, ptRec->CltParam[1]);
	int nSpeedZ = nPlaneStep * nTicks;
	int nHeightStep = D2Max(1, ptRec->CltParam[2]);
	int nSpeedX = nHeightStep * nTicks;

	int nEnd = SkillsCalcSkillsFormula(UnitFindReferenced(ptMissile), ptSkill->calc[0], nSkill, (int)MissileGetLevel(ptMissile));
	nEnd = D2Min(D2Max(nEnd, 1), 60);

	int nEvery = 60 / nEnd;
	LIGHT *ptLight = (LIGHT *)ptMissile->field_84;
	int nLight = ptLight ? DLightMapGetRadius(ptLight) : 0;
	int nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (!((nUsed + 1) % nEvery) && nLight < nEnd && ptLight)
	{
		DLightMapSetRadiusNow(ptLight, nLight + 1);
	}

	if (!nUsed)
	{
		CMISSILEARGS tArgs;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 1;
		tArgs.hSource = UnitFindReferenced(ptMissile);
		tArgs.nX = ClientUnitGetX(ptMissile);
		tArgs.nY = ClientUnitGetY(ptMissile);
		tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		UNIT *ptSub = MissileSpawnFromArgs(&tArgs);
		if (ptSub)
		{
			ParticleSetPlace(ptSub, -nSpeedX, 0, nSpeedZ);
			ParticleSetSpeed(ptSub, nHeightStep, 0, -nPlaneStep, 1);
		}

		if (ptRec->CltSubMissile[1] > 0)
		{
			tArgs.dwMissile = (int)ptRec->CltSubMissile[1];
			ptSub = MissileSpawnFromArgs(&tArgs);
			if (ptSub)
			{
				ParticleSetPlace(ptSub, -nSpeedX, 0, nSpeedZ);
				ParticleSetSpeed(ptSub, nHeightStep, 0, -nPlaneStep, 1);
			}
		}
	}

	if (nUsed == nTicks - 2)
	{
		int hLoop = UnitSndGetFirstInstance(ptMissile);
		if (hLoop)
		{
			SoundInstRemoveUnitMaybeStop(hLoop, ptMissile, 1);
		}

		if (ptRec->ProgSound > 0)
		{
			SoundInstCreateOrReuse((int)ptRec->ProgSound, ptMissile, 0, 0, 0);
		}
	}

	MissileUpdateDefault(ptMissile);
}

UNIT * __fastcall MissileSpawnNearOnFrames(UNIT *ptMissile, int nRadius, int nEvery, int nMissile)
{
	CMISSILEARGS tArgs;
	if (nEvery <= 0)
	{
		return NULL;
	}

	int nLeftOrX = (int)MissileCalcRangeUsed(ptMissile);
	if (nLeftOrX % nEvery)
	{
		return NULL;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return NULL;
	}

	GAMEROOM *hRoom = UnitGetPathRoom(ptMissile);
	if (!hRoom)
	{
		return NULL;
	}

	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	SeedSet(ptSeed, ClientUnitGetX(ptMissile) + (int)MissileCalcRangeUsed(ptMissile));
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 8195;
	tArgs.hSource = ptOwner;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.dwMissile = nMissile;
	nRadius--;
	int nDX = nRadius - ClientSeedRand(ptSeed, nRadius * 2);
	int nDY = nRadius - ClientSeedRand(ptSeed, nRadius * 2);
	int nX = ClientUnitGetX(ptMissile) + nDX;
	tArgs.nX = nX;
	tArgs.nY = ClientUnitGetY(ptMissile) + nDY;
	int dwBlocked = CollisnTestPoint(hRoom, tArgs.nX, tArgs.nY, 4);
	if (dwBlocked != 0)
	{
		return NULL;
	}

	ptOwner = MissileSpawnFromArgs(&tArgs);
	return ptOwner;
}

void __fastcall MissileOnMadeFall(UNIT *ptMissile)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	int nMissile = UnitGetClass(ptMissile);
	MISSILESTXT *ptRec = DataTblsGetMissiles(nMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nSpeed = D2Max(1, ptRec->CltParam[1]);
	int nFirstHeight = nSpeed > ptRec->CltParam[0] ? nSpeed : ptRec->CltParam[0];

	ParticleSetPlace(ptMissile, 0, 0, nFirstHeight);
	ParticleSetSpeed(ptMissile, 0, 0, -nSpeed, 1);
	MissileSetRange(ptMissile, nFirstHeight / nSpeed);
	MissileSetRangeLeft(ptMissile, nFirstHeight / nSpeed);
}

void __fastcall MissileOnMadeFallAnim(UNIT *ptMissile)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	int nClass;
	MISSILESTXT *ptRec;
	ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}
	if (ptRec->CltParam[1] <= 0)
	{
		return;
	}

	ParticleSetPlace(ptMissile, 0, 0, ptRec->CltParam[0]);
	ParticleSetSpeed(ptMissile, 0, 0, -ptRec->CltParam[1], 1);
	nClass = ptRec->CltParam[0] / ptRec->CltParam[1];
	MissileSetRange(ptMissile, nClass);
	MissileSetRangeLeft(ptMissile, nClass);
	return;
}

static void __fastcall MissileUpdateMonBlizCenter(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltSubMissile[0] < 0)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nPiece = ptRec->CltSubMissile[0];
	if (nPiece < ptRec->CltSubMissile[1])
		nPiece = MissileRollBetween((D2SEED *)&ptMissile->tSeed, nPiece, ptRec->CltSubMissile[1]);

	int nLevel = (int)MissileGetLevel(ptMissile);
	nLevel /= D2Max(1, ptRec->CltParam[2]);
	int nCount = ptRec->CltParam[0] + D2Max(2, nLevel);
	int nDelay = D2Max(3, ptRec->CltParam[1] - nLevel);
	UNIT *ptTrail = MissileSpawnNearOnFrames(ptMissile, nCount, nDelay, (int)nPiece);
	if (ptTrail)
	{
		MissileOnMadeFall(ptTrail);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateKillAtAnimEnd(UNIT *ptMissile)
{
	if (UnitTestAnimComplete(ptMissile))
	{
		UnitSetDead(ptMissile);
		UnitDestroyLight(ptMissile);
		return;
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateShake(UNIT *ptMissile)
{
	MISSILESTXT *ptRec;
	int nArg3;
	int nThird;
	if (ptMissile)
	{
		int nUsed;
		nThird = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nThird);
		if (ptRec && ptRec->CltParam[0] > 0 && ptRec->CltParam[1] > 0)
		{
			nUsed = (int)MissileCalcRangeUsed(ptMissile);
			if (!nUsed)
			{
				nThird = ptRec->CltParam[1] / 3;
				nArg3 = nThird * 25000 / 25;
				ViewStartShake(ptRec->CltParam[0], nArg3, (ptRec->CltParam[1] + nThird * -2) * 25000 / 25, nArg3);
			}

			MissileUpdateDefault(ptMissile);
			return;
		}
	}

	MissileRemove(ptMissile);
}

static void __fastcall MissileUpdateTimedBursts(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}
	if (ptRec->CltSubMissile[0] > 0 && (int)MissileCalcRangeUsed(ptMissile) == ptRec->CltParam[0])
	{
		MissileSpawnAtPosition(UnitFindReferenced(ptMissile), (int)ptRec->CltSubMissile[0], ClientUnitGetX(ptMissile), ClientUnitGetY(ptMissile), MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
	}
	if (ptRec->CltSubMissile[1] > 0 && (int)MissileCalcRangeUsed(ptMissile) == ptRec->CltParam[1])
	{
		MissileSpawnAtPosition(UnitFindReferenced(ptMissile), (int)ptRec->CltSubMissile[1], ClientUnitGetX(ptMissile), ClientUnitGetY(ptMissile), MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
	}
	if (ptRec->CltSubMissile[2] > 0 && (int)MissileCalcRangeUsed(ptMissile) == ptRec->CltParam[2])
	{
		MissileSpawnAtPosition(UnitFindReferenced(ptMissile), (int)ptRec->CltSubMissile[2], ClientUnitGetX(ptMissile), ClientUnitGetY(ptMissile), MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
	}

	MissileUpdateDefault(ptMissile);
	return;
}

static void __fastcall MissileUpdateBlizzardCenter(UNIT *ptMissile)
{
	int nSubKind;
	UNIT *ptOwner;
	int nLevel;
	int nWait;
	MISSILESTXT *ptRec;
	if (ptMissile && UnitGetClass(ptMissile) >= 0 && UnitGetClass(ptMissile) < sgptDataTables->nNumMissiles)
		ptRec = &sgptDataTables->ptMissilesTxt[UnitGetClass(ptMissile)];
	else
		ptRec = 0;
	if (!ptRec || ptRec->CltSubMissile[0] < 0)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nMin = ptRec->CltSubMissile[0];
	nSubKind = nMin;
	if (nMin < ptRec->CltSubMissile[1])
		nSubKind = MissileRollBetween((D2SEED *)&ptMissile->tSeed, nMin, ptRec->CltSubMissile[1]);

	int nSkill = MissileGetIndexedByte(ptMissile);
	PTSKILLSTXT ptSkill;
	if ((int)nSkill >= 0 && (int)nSkill < sgptDataTables->nNumSkills)
		ptSkill = &sgptDataTables->ptSkillsTxt[nSkill];
	else
		ptSkill = 0;
	if (!ptSkill)
	{
		MissileRemove(ptMissile);
		return;
	}

	ptOwner = UnitFindReferenced(ptMissile);
	nLevel = (int)MissileGetLevel(ptMissile);
	nWait = SkillsCalcSkillsFormula(ptOwner, ptSkill->calc[0], nSkill, nLevel);
	int nFrom = SkillsCalcSkillsFormula(ptOwner, ptSkill->calc[1], nSkill, nLevel);
	if (nFrom && nWait > 0)
	{
		UNIT *ptTrail = MissileSpawnNearOnFrames(ptMissile, nWait, nFrom, nSubKind);
		if (ptTrail)
			MissileOnMadeFall(ptTrail);

		MissileUpdateDefault(ptMissile);
		return;
	}

	MissileRemove(ptMissile);
}

static void __fastcall MissileUpdateTurnToTarget(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		MissileRemove(ptMissile);
		return;
	}

	UNIT *ptTarget = UnitFindPathTarget(ptMissile);
	if (!(ptTarget || (ptTarget = UnitFindPathTarget(ptOwner)) != NULL))
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	int nEveryRecalc = ptRec->CltParam[2];
	if (nEveryRecalc <= 0)
	{
		nEveryRecalc = 5;
	}

	if ((int)MissileCalcRangeUsed(ptMissile) % nEveryRecalc)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	if ((int)UnitGetProximityMetric(ptMissile, ptTarget) <= ptRec->CltParam[3])
	{

		int nAtX = ClientUnitGetX(ptMissile);
		int nAtY = ClientUnitGetY(ptMissile);
		int nToX2 = ClientUnitGetX(ptTarget);
		int nToY2 = ClientUnitGetY(ptTarget);
		int nPaceLen = ptRec->CltParam[4];
		if (nPaceLen < 1)
		{
			nPaceLen = 1;
		}

		int nDeltaX = 0;
		int nDeltaY = 0;
		if (nToX2 > nAtX)
		{
			nDeltaX = nPaceLen;
		}
		else if (nToX2 < nAtX)
		{
			nDeltaX = -nPaceLen;
		}
		if (nToY2 > nAtY)
		{
			nDeltaY = nPaceLen;
		}
		else if (nToY2 < nAtY)
		{
			nDeltaY = -nPaceLen;
		}

		PathSetTargetCoord(ptMissile->ptPath, ClientUnitGetX(ptMissile) + nDeltaX, ClientUnitGetY(ptMissile) + nDeltaY);
		PathCompute(ptMissile->ptPath, ptMissile, 0);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateFingerMageSpider(UNIT *ptMissile)
{
	MISSILESTXT *ptRec;
	UNIT *ptOwner;
	int nDistance;
	CMISSILEARGS tArgs;
	ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		MissileRemove(ptMissile);
		return;
	}
	nDistance = (int)MissileGetScratchFirst(ptMissile);
	if (nDistance <= -ptRec->CltParam[1])
	{
		MissileRemove(ptMissile);
		return;
	}
	if (nDistance <= 0)
		MissileSetScratchFirst(ptMissile, nDistance - 1);
	if (!PathGetVelocity(ptMissile->ptPath))
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	UNIT *ptTarget = PathGetTarget(ptMissile->ptPath);
	if (!ptTarget)
		ptTarget = UnitFindPathTarget(ptOwner);

	int nFramePart = ptRec->CltParam[2];
	if (nFramePart <= 0)
		nFramePart = 5;
	if (ptTarget && !((int)MissileGetRangeLeft(ptMissile) % nFramePart))
	{
		if (nDistance > 0 && (int)UnitGetProximityMetric(ptMissile, ptTarget) < ptRec->CltParam[3])
		{
			int nX = ClientUnitGetX(ptMissile);
			int nY = ClientUnitGetY(ptMissile);
			int nToX2 = ClientUnitGetX(ptTarget);
			int nToY2 = ClientUnitGetY(ptTarget);
			int nStride = ptRec->CltParam[4];
			if (nStride < 1)
				nStride = 1;
			int nStepX = 0;
			int nStepY = 0;
			if (nToX2 > nX)
				nStepX = nStride;
			else if (nToX2 < nX)
				nStepX = -nStride;
			if (nToY2 > nY)
				nStepY = nStride;
			else if (nToY2 < nY)
				nStepY = -nStride;
			PathSetTargetCoord(ptMissile->ptPath, ClientUnitGetX(ptMissile) + nStepX, ClientUnitGetY(ptMissile) + nStepY);
			PathCompute(ptMissile->ptPath, ptMissile, 0);
		}
	}
	if (ptRec->CltSubMissile[0] > 0)
	{
		int nPart = ptRec->CltParam[0] > 1 ? ptRec->CltParam[0] : 1;
		if (!((int)MissileGetRangeLeft(ptMissile) % nPart) && nDistance > 0)
		{
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwFlags = 5;
			tArgs.nX = ClientUnitGetX(ptMissile);
			tArgs.nY = ClientUnitGetY(ptMissile);
			tArgs.nRange = (int)MissileGetRange(ptMissile) - 1;
			tArgs.nVelocity = 0;
			tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
			tArgs.hSource = ptOwner;
			tArgs.nSkill = MissileGetIndexedByte(ptMissile);
			tArgs.nLevel = (int)MissileGetLevel(ptMissile);
			UNIT *ptSpawn = MissileSpawnFromArgs(&tArgs);
			if (ptSpawn)
				MissileSetScratchFirst(ptSpawn, 0);
		}
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateDiabWallMaker(UNIT *ptMissile)
{
	UNIT *ptOwner;
	DWORD dwRoll2;
	CMISSILEARGS tArgs;
	int nClass;
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (ptRec && ptRec->CltSubMissile[0] >= 0)
		{
			ptOwner = UnitFindReferenced(ptMissile);
			if (ptOwner)
			{
				dwRoll2 = StepTestSquareCrossed(ptMissile->ptPath);
				if (dwRoll2)
				{
					memset(&tArgs, 0, sizeof(tArgs));
					tArgs.dwFlags = 33;
					dwRoll2 = ClientSeedRand(&ptMissile->tSeed, 4);
					if (dwRoll2)
					{
						tArgs.dwFlags = 16417;
					}

					tArgs.hSource = UnitFindReferenced(ptMissile);
					tArgs.nX = ClientUnitGetX(ptMissile);
					tArgs.nY = ClientUnitGetY(ptMissile);
					tArgs.nDX = ClientUnitGetX(ptMissile);
					tArgs.nDY = ClientUnitGetY(ptMissile);
					tArgs.nSkill = MissileGetIndexedByte(ptMissile);
					tArgs.nLevel = (int)MissileGetLevel(ptMissile);
					tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
					MissileSpawnFromArgs(&tArgs);
				}

				MissileUpdateDefault(ptMissile);
				return;
			}
		}
	}

	MissileRemove(ptMissile);
}

static void __fastcall MissileUpdateCurseCenter(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nKind = MissileGetSpawnClass(ptMissile);
	if (nKind == 0)
	{
		nKind = (int)ptRec->CltSubMissile[0];
	}
	if ((int)nKind < 0)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nReach = MissileGetSpawnRadius(ptMissile);
	if (nReach <= 0)
	{
		MissileRemove(ptMissile);
		return;
	}

	if ((int)MissileCalcRangeUsed(ptMissile) < ptRec->CltParam[0] && !((int)MissileCalcRangeUsed(ptMissile) % 3))
	{
		int nInner;
		if (nReach > 4)
			nInner = nReach / 2;
		else
			nInner = nReach;

		MissileSpawnAroundUnit(ptMissile, nReach, nKind, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile), nInner, nReach > 4 ? 2 : 1);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBoneSpear(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltSubMissile[0] < 0)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	if ((int)MissileCalcRangeUsed(ptMissile) >= (int)(DWORD)ptRec->InitSteps)
	{
		if (StepTestSquareCrossed(ptMissile->ptPath))
		{
			int nX = ClientUnitGetX(ptMissile);
			int nY = ClientUnitGetY(ptMissile);

			CMISSILEARGS tArgs;
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwFlags = 1;
			tArgs.hSource = UnitFindReferenced(ptMissile);
			tArgs.nX = nX;
			tArgs.nY = nY;
			tArgs.nSkill = MissileGetIndexedByte(ptMissile);
			tArgs.nLevel = (int)MissileGetLevel(ptMissile);
			tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
			tArgs.nSubLoops = ptRec->CltParam[0];

			UNIT *ptSub = MissileSpawnFromArgs(&tArgs);
			if (ptSub)
			{
				PathSetFacingImmediate(ptSub->ptPath, PathGetFacing(ptMissile->ptPath));
				PathSetRawX(ptSub->ptPath, UnitGetXFixed(ptMissile));
				PathSetRawY(ptSub->ptPath, UnitGetYFixed(ptMissile));
				ParticleSetPlace(ptSub, 0, 0, ParticleGetUpWhole(ptMissile));
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateFrozenOrb(UNIT *ptMissile)
{
	static const int sanSpreadX[64] =
	{
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29
	};
	static const int sanSpreadY[64] =
	{
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2
	};

	UNIT *ptOwner;
	int nUsed;
	CMISSILEARGS tArgs;
	int nEveryN;
	MISSILESTXT *ptRec;
	ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltSubMissile[0] < 0)
	{
		MissileRemove(ptMissile);
		return;
	}

	ptOwner = UnitFindReferenced(ptMissile);
	nEveryN = D2Max(1, ptRec->CltParam[0]);

	nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (!(nUsed % nEveryN <= 0))
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 2;
	tArgs.hSource = ptOwner;
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
	int iSpot = (int)MissileGetScratchFirst(ptMissile) % 64;
	if (iSpot < 0)
	{
		iSpot = -iSpot;
	}

	tArgs.nDX = sanSpreadX[iSpot];
	tArgs.nDY = sanSpreadY[iSpot];
	MissileSetScratchFirst(ptMissile, (ptRec->CltParam[1] + iSpot) % 64);
	MissileSpawnFromArgs(&tArgs);

	MissileUpdateDefault(ptMissile);
}

extern const int gcnMissileSpreadRows = 64;

static void __fastcall MissileUpdateFrozenOrbNova(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nEveryN = D2Max(1, ptRec->CltParam[1]);
	int nFrame = (int)MissileCalcRangeUsed(ptMissile);
	if (!(nFrame < ptRec->CltParam[0] && !(nFrame % nEveryN)))
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	int nDX = (int)MissileGetScratchFirst(ptMissile);
	int nDY = (int)MissileGetScratchSecond(ptMissile);
	int nNegB;
	if (nDX > 0)
	{
		if (nDY > 0)
			nNegB = -nDY;
		else
			nNegB = -nDY;
	}
	else
		nNegB = -nDY;
	int nOld = nDX;
	nDX = (nDX + nNegB) / 2;
	nDY = (nOld + nDY) / 2;
	PathSetTargetCoord(ptMissile->ptPath, ClientUnitGetX(ptMissile) + nDX, ClientUnitGetY(ptMissile) + nDY);
	PathCompute(ptMissile->ptPath, ptMissile, 0);
	MissileSetScratchFirst(ptMissile, nDX);
	MissileSetScratchSecond(ptMissile, nDY);

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBRDeathControl(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltSubMissile[0] < 0)
	{
		MissileRemove(ptMissile);
		return;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!(ptOwner))
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	int nWaitTicks = (int)MissileGetScratchFirst(ptMissile);
	if (!nWaitTicks)
	{
		CMISSILEARGS tArgs;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 2;
		tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.hSource = ptOwner;
		tArgs.hSpawnLocation = ptOwner;
		tArgs.nDX = ClientSeedRand(&ptMissile->tSeed, 2 * ptRec->CltParam[0] + 1) - ptRec->CltParam[0];
		tArgs.nDY = ClientSeedRand(&ptMissile->tSeed, 2 * ptRec->CltParam[0] + 1) - ptRec->CltParam[0];
		if (!tArgs.nDX && !tArgs.nDY)
		{
			tArgs.nDX = ClientSeedRand(&ptMissile->tSeed, ptRec->CltParam[0]) + 1;
		}

		UNIT *ptSub = MissileSpawnFromArgs(&tArgs);
		if (ptSub)
		{
			MissileSetScratchFirst(ptSub, tArgs.nDX);
			MissileSetScratchSecond(ptSub, tArgs.nDY);
		}

		nWaitTicks = MissileGetTauntInterval(ptMissile);
	}

	MissileSetScratchFirst(ptMissile, nWaitTicks - 1);

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBRDeathLightning(UNIT *ptMissile)
{
	CMISSILEARGS tArgs;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!(ptOwner))
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	if (ptRec->CltSubMissile[0] >= 0 && StepTestSquareCrossed(ptMissile->ptPath))
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.hSource = ptOwner;
		tArgs.hSpawnLocation = ptMissile;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		int nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
		tArgs.nLevel = nLevel;
		tArgs.pfnModify = MissileOnMadeTrail;
		tArgs.dwModifyArg = (int)ptMissile;
		UNIT *ptSpawn = MissileSpawnFromArgs(&tArgs);
		if (ptSpawn)
		{
			ParticleSetPlace(ptSpawn, 0, 0, ParticleGetUpWhole(ptMissile));
		}
	}

	int nPeriod = ptRec->CltParam[0];
	if (nPeriod < 1)
	{
		nPeriod = 1;
	}
	if (!((int)MissileCalcRangeUsed(ptMissile) % nPeriod))
	{
		int nDeltaX = (int)MissileGetScratchFirst(ptMissile);
		int nDeltaY = (int)MissileGetScratchSecond(ptMissile);
		int nTurnedX;
		int nTurnedY;
		if (ClientSeedRand(&ptMissile->tSeed, 2))
		{
			nTurnedX = nDeltaX - nDeltaY;
			nTurnedY = nDeltaY + nDeltaX;
		}
		else
		{
			nTurnedX = nDeltaY + nDeltaX;
			nTurnedY = nDeltaY - nDeltaX;
		}
		nTurnedX = nTurnedX * 3 / 4;
		nTurnedY = nTurnedY * 3 / 4;
		if (nTurnedX || nTurnedY)
		{
			PathSetTargetCoord(ptMissile->ptPath, ClientUnitGetX(ptMissile) + nTurnedX, ClientUnitGetY(ptMissile) + nTurnedY);
			PathCompute(ptMissile->ptPath, ptMissile, 0);
		}
		MissileSetScratchFirst(ptMissile, nTurnedX);
		MissileSetScratchSecond(ptMissile, nTurnedY);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateDenOfEvilLight(UNIT *ptMissile)
{
	if ((int)MissileGetRangeLeft(ptMissile) < 100)
		MissileSetRangeLeft(ptMissile, 500);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateCairnStones(UNIT *ptMissile)
{
	MISSILESTXT *ptRec;
	if (ptMissile && UnitGetClass(ptMissile) >= 0 && UnitGetClass(ptMissile) < sgptDataTables->nNumMissiles)
		ptRec = &sgptDataTables->ptMissilesTxt[UnitGetClass(ptMissile)];
	else
		ptRec = 0;
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nLeft = (int)MissileGetRangeLeft(ptMissile);
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	int nStartFrame = ptRec->CltParam[0];
	int nEndFrame = nStartFrame + 125;
	if (nLeft < ptRec->nRange - nStartFrame && nLeft > nStartFrame && ptRec->CltSubMissile[0] > 0)
	{
		UNIT *ptTrail = MissileSpawnNearOnFrames(ptMissile, ptRec->CltParam[2], ptRec->CltParam[1], (int)ptRec->CltSubMissile[0]);
		if (ptTrail)
			MissileOnMadeFallAnim(ptTrail);
	}

	if (nLeft < nEndFrame && nLeft > nStartFrame)
	{
		UNIT *ptStone = (UnitGetPathRoom(ptMissile))->ptUnitFirst;
		for (; ptStone; ptStone = ptStone->ptRoomNext)
		{
			if (UnitGetType(ptStone) == UNIT_OBJECT && (DWORD)UnitGetClass(ptStone) >= 17 && (DWORD)UnitGetClass(ptStone) < 22)
			{
				if (ptRec->CltSubMissile[0] > 0)
				{
					UNIT *ptSub = MissileSpawnAtPosition(ptOwner, (int)ptRec->CltSubMissile[0], ClientUnitGetX(ptStone), ClientUnitGetY(ptStone), MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
					if (ptSub)
						MissileOnMadeFallAnim(ptSub);
				}

				if (ptRec->CltSubMissile[1] > 0 && !(nLeft % 8))
				{
					int dwTargetId = (int)MissileGetScratchFirst(ptMissile);
					UNIT *ptTarget = dwTargetId ? UnitGetFromId(dwTargetId, UNIT_OBJECT) : NULL;
					if (!ptTarget)
						MissileSetScratchFirst(ptMissile, UnitGetId(ptStone));
					else
					{
						CMISSILEARGS tArgs;
						memset(&tArgs, 0, sizeof(tArgs));
						tArgs.dwFlags = 1057;
						tArgs.hSource = ptOwner;
						tArgs.nX = ClientUnitGetX(ptStone);
						tArgs.nY = ClientUnitGetY(ptStone);
						tArgs.nSkill = MissileGetIndexedByte(ptMissile);
						tArgs.nLevel = (int)MissileGetLevel(ptMissile);
						tArgs.dwMissile = (int)ptRec->CltSubMissile[1];
						tArgs.nDX = ClientUnitGetX(ptTarget);
						tArgs.nDY = ClientUnitGetY(ptTarget);
						MissileSpawnFromArgs(&tArgs);
						if (!ClientSeedRand(&ptTarget->tSeed, 4))
							MissileSetScratchFirst(ptMissile, UnitGetId(ptStone));
					}
				}
			}
		}
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateTowerMist(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (ptRec && ptRec->CltSubMissile[0] >= 0)
	{
		int nEvery2 = D2Max(1, ptRec->CltParam[2]);
		if ((int)MissileCalcRangeUsed(ptMissile) % nEvery2)
		{
			MissileUpdateDefault(ptMissile);
			return;
		}

		int nDX = ClientSeedRand(UnitReadSeed(ptMissile), 2 * ptRec->CltParam[0] + 1) - ptRec->CltParam[0];
		int nDY = ClientSeedRand(UnitReadSeed(ptMissile), 2 * ptRec->CltParam[0] + 1) - ptRec->CltParam[0];
		int nX = ClientUnitGetX(ptMissile) + ClientSeedRand(UnitReadSeed(ptMissile), 2 * ptRec->CltParam[1] + 1) - ptRec->CltParam[1];
		int nY = ClientUnitGetY(ptMissile) + ClientSeedRand(UnitReadSeed(ptMissile), 2 * ptRec->CltParam[1] + 1) - ptRec->CltParam[1];

		CMISSILEARGS tArgs;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 33;
		tArgs.hSource = UnitFindReferenced(ptMissile);
		tArgs.nX = nX;
		tArgs.nY = nY;
		tArgs.nDX = nX + nDX;
		tArgs.nDY = nY + nDY;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
		MissileSpawnFromArgs(&tArgs);
		MissileUpdateDefault(ptMissile);
	}
	else
	{
		MissileRemove(ptMissile);
	}
}

static void __fastcall MissileUpdateMephistoDeath(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	int nRange = ptRec->CltParam[2];
	if (ptRec->CltSubMissile[0] > 0)
	{
		int nWaitTicks = (int)MissileGetScratchFirst(ptMissile);
		if (nWaitTicks <= 0)
		{
			MissileSpawnFlame(ptOwner, ptMissile, (int)ptRec->CltSubMissile[0], nRange);
			nWaitTicks = ptRec->CltParam[0];
		}

		MissileSetScratchFirst(ptMissile, nWaitTicks - 1);
	}
	if (ptRec->CltSubMissile[1] > 0)
	{
		int nWaitTicks = (int)MissileGetScratchSecond(ptMissile);
		if (nWaitTicks <= 0)
		{
			CMISSILEARGS tArgs;
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwMissile = (int)ptRec->CltSubMissile[1];
			tArgs.dwFlags = 258;
			tArgs.hSource = ptOwner;
			tArgs.hSpawnLocation = ptMissile;
			tArgs.nSkill = MissileGetIndexedByte(ptMissile);
			tArgs.nLevel = ClientSeedRand((D2SEED *)&ptMissile->tSeed, 5) + 1;
			tArgs.nDX = ClientSeedRand((D2SEED *)&ptMissile->tSeed, nRange * 2 + 1) - nRange;
			tArgs.nDY = ClientSeedRand((D2SEED *)&ptMissile->tSeed, nRange * 2 + 1) - nRange;
			if (!tArgs.nDX && !tArgs.nDY)
				tArgs.nDX = ClientSeedRand((D2SEED *)&ptMissile->tSeed, nRange - 1) + 1;

			UNIT *ptFlame = MissileSpawnFromArgs(&tArgs);
			if (ptFlame)
				MissileSetScratchFirst(ptFlame, ClientSeedRand((D2SEED *)&ptMissile->tSeed, 5));

			nWaitTicks = ptRec->CltParam[1];
		}

		MissileSetScratchSecond(ptMissile, nWaitTicks - 1);
	}

	MissileUpdateDefault(ptMissile);
}

UNIT * __fastcall MissileSpawnFlame(UNIT *ptMissile, UNIT *ptOther, int nMissile, int nRadius)
{
	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 2;
	tArgs.dwMissile = nMissile;
	tArgs.hSource = ptMissile;
	tArgs.hSpawnLocation = ptOther;
	tArgs.nSkill = MissileGetIndexedByte(ptOther);
	tArgs.nLevel = (int)MissileGetLevel(ptOther);
	tArgs.nDX = ClientSeedRand(&ptOther->tSeed, nRadius * 2 + 1) - nRadius;
	tArgs.nDY = ClientSeedRand(&ptOther->tSeed, nRadius * 2 + 1) - nRadius;
	if (!tArgs.nDX && !tArgs.nDY)
	{
		tArgs.nDX = ClientSeedRand(&ptOther->tSeed, nRadius - 1) + 1;
	}

	UNIT *ptNew = MissileSpawnFromArgs(&tArgs);
	if (ptNew)
	{
		MissileSetScratchFirst(ptNew, tArgs.nDX);
		MissileSetScratchSecond(ptNew, tArgs.nDY);
	}

	return ptNew;
}

static void __fastcall MissileUpdateMephistoFirewall(UNIT *ptMissile)
{
	MISSILESTXT *ptRec;
	DWORD dwCrossed;
	int nSideX;
	int nToY2;
	int nClass;
	CMISSILEARGS tArgs;
	ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	UNIT *ptOwner;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!(ptOwner))
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	if (ptRec->CltSubMissile[0] > 0)
	{
		dwCrossed = StepTestSquareCrossed(ptMissile->ptPath);
		if (dwCrossed)
		{
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.hSource = ptOwner;
			tArgs.hSpawnLocation = ptMissile;
			tArgs.nSkill = MissileGetIndexedByte(ptMissile);
			int nLevel = (int)MissileGetLevel(ptMissile);
			tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
			tArgs.nLevel = nLevel;
			MissileSpawnFromArgs(&tArgs);
		}
	}

	nClass = ptRec->CltParam[0];
	if (nClass < 1)
	{
		nClass = 1;
	}

	nSideX = (int)MissileCalcRangeUsed(ptMissile);
	if (!(nSideX % nClass))
	{
		int nToX2 = (int)MissileGetScratchFirst(ptMissile);
		nToY2 = (int)MissileGetScratchSecond(ptMissile);
		int nNewX;
		int nNewY;
		switch (ClientSeedNext(&ptMissile->tSeed) & 3)
		{
			case 0:
				nNewX = (nToX2 - nToY2) * 3 / 4;
				nNewY = (nToY2 + nToX2) * 3 / 4;
				break;
			case 2:
				nNewX = (nToY2 + nToX2) * 3 / 4;
				nNewY = (nToY2 - nToX2) * 3 / 4;
				break;
			default:
				nNewX = nToX2;
				nNewY = nToY2;
				break;
		}

		PathSetTargetCoord(ptMissile->ptPath, ClientUnitGetX(ptMissile) + nNewX, ClientUnitGetY(ptMissile) + nNewY);
		PathCompute(ptMissile->ptPath, ptMissile, 0);
		MissileSetScratchFirst(ptMissile, nNewX);
		MissileSetScratchSecond(ptMissile, nNewY);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateMephistoNoDraw(UNIT *ptMissile)
{
	static const int sanStepX[4] = { -1, 0, 1, 0 };
	static const int sanStepY[4] = { 0, -1, 0, 1 };

	UNIT *ptOwner;
	int nUsed;
	int nOwnerY;
	int nOffset;
	CMISSILEARGS tArgs;
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nOffset = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nOffset);
		if (ptRec && ptRec->CltSubMissile[0] >= 0)
		{
			ptOwner = UnitFindReferenced(ptMissile);
			if (!ptOwner)
			{
				MissileUpdateDefault(ptMissile);
				return;
			}
			{
				nUsed = (int)MissileCalcRangeUsed(ptMissile);
				if (nUsed != ptRec->CltParam[0])
				{
					MissileUpdateDefault(ptMissile);
					return;
				}
				{
					nUsed = ClientUnitGetX(ptOwner);
					nOwnerY = ClientUnitGetY(ptOwner);
					memset(&tArgs, 0, sizeof(tArgs));
					tArgs.dwFlags = 8193;
					tArgs.hSource = ptOwner;
					tArgs.nSkill = MissileGetIndexedByte(ptMissile);
					tArgs.nLevel = (int)MissileGetLevel(ptMissile);
					tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
					nOffset = 0;
					do
					{
						tArgs.nX = *(int*)((char*)sanStepX + nOffset) + nUsed;
						tArgs.nY = *(int*)((char*)sanStepY + nOffset) + nOwnerY;
						MissileSpawnFromArgs(&tArgs);
						nOffset += 4;
					} while (nOffset < 16);
				}
			}

			MissileUpdateDefault(ptMissile);
			return;
		}
	}

	MissileRemove(ptMissile);
}

extern const int gcnMissileStepRows = 4;

void __fastcall MissileSpawnDebris(UNIT *ptMissile, UNIT *ptOther, int nMissile, int nCount)
{
	DWORD nRollX;
	DWORD nRollY;
	DWORD nRollZ;
	CMISSILEARGS tArgs;
	DWORD nSpanZ;
	MISSILESTXT *ptRec = DataTblsGetMissiles(nMissile);
	if (!ptRec)
	{
		return;
	}

	DWORD nSpan = nCount * 7;
	DWORD nSafeCount = (int)nSpan > 8 ? 8 : nSpan;
	for (int i = 0; i < (int)nSafeCount; i++)
	{
		UNIT *ptSub;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.hSource = ptMissile;
		tArgs.hSpawnLocation = ptOther;
		tArgs.nSkill = MissileGetIndexedByte(ptOther);
		tArgs.nLevel = (int)MissileGetLevel(ptOther);
		tArgs.dwMissile = nMissile;
		ptSub = MissileSpawnFromArgs(&tArgs);
		if (ptSub)
		{
			nRollX = ClientSeedRand(&ptOther->tSeed, nSpan) - (int)nSpan / 2;
			nRollY = ClientSeedRand(&ptOther->tSeed, nSpan) - (int)nSpan / 2;
			nSpanZ = ptRec->CltParam[1];
			nRollZ = ClientSeedRand(&ptOther->tSeed, nSpanZ);

			ParticleCreateOnUnit(ptSub);
			ParticleSetPlace(ptSub, nRollX, nRollY, ptRec->CltParam[0]);
			ParticleSetSpeed(ptSub, 0, 0, nRollZ, 1);
			ParticleSetAcceleration(ptSub, 0, 0, ptRec->CltParam[2], 1);
		}

	}
}

void __fastcall MissileSpawnBolt(UNIT *ptMissile, UNIT *ptOther, int nMissile, int nFrames, int nLevel)
{
	int nAtX;
	CMISSILEARGS tArgs;
	MISSILESTXT *ptRec = DataTblsGetMissiles(nMissile);
	if (!ptRec)
	{
		return;
	}
	if (ptRec->CltSubMissile[0] > 0)
	{
		MissileSpawnDebris(ptMissile, ptOther, (int)ptRec->CltSubMissile[0], nLevel);
	}
	if (ptRec->ProgSound > 0 && nFrames == 315)
	{
		SoundInstCreateOrReuse((int)ptRec->ProgSound, ptMissile, 0, 0, 0);
	}

	bool fEven = !(nFrames % 2);
	if (!fEven)
	{
		return;
	}
	if (nLevel < 3)
	{
		fEven = !(nFrames % 16);
		if (!fEven)
		{
			return;
		}
	}

	int nCadence = 4;
	if (nLevel < 3)
	{
		nCadence = 1;
	}
	else if (nLevel < 6)
	{
		nCadence = 2;
	}
	else if (nLevel < 9)
	{
		nCadence = 3;
	}

	int nDX = 0;
	nLevel = 0;
	if ((int)nCadence > 1)
	{
		DWORD nRollStart;
		nRollStart = ClientSeedRand(&ptOther->tSeed, nCadence);
		nDX = nRollStart - nCadence / 2;
		nRollStart = ClientSeedRand(&ptOther->tSeed, nCadence);
		nLevel = nRollStart - nCadence / 2;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptOther);
	tArgs.nLevel = (int)MissileGetLevel(ptOther);
	tArgs.dwMissile = nMissile;
	nAtX = ClientUnitGetX(ptOther);

	tArgs.nX = nAtX + nDX;
	nDX = ClientUnitGetY(ptOther);

	tArgs.nY = nDX + nLevel;
	MissileSpawnFromArgs(&tArgs);
}

static __inline int MissileRollAround(UNIT *ptUnit, int nRadius)
{
	return ClientSeedRand(UnitReadSeed(ptUnit), 2 * nRadius + 1) - nRadius;
}
void __fastcall MissileSpawnFallingRock(UNIT *ptMissile, UNIT *ptOther, int nMissile, int nRadius)
{
	MISSILESTXT *ptRec = DataTblsGetMissiles(nMissile);
	if (!ptRec)
	{
		return;
	}

	if (!UnitGetPathRoom(ptOther))
	{
		return;
	}
	if (ptRec->CltSubMissile[0] > nMissile)
	{
		nMissile = MissileRollBetween(UnitReadSeed(ptOther), nMissile, ptRec->CltSubMissile[0]);
		ptRec = DataTblsGetMissiles(nMissile);
		if (!ptRec)
		{
			return;
		}
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptMissile;
	tArgs.dwMissile = nMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptOther);
	tArgs.nLevel = (int)MissileGetLevel(ptOther);
	int nRadiusSq = nRadius * nRadius;
	int nTries = 0;
	while (nTries < 4)
	{
		nTries++;
		int nDX = MissileRollAround(ptOther, nRadius);
		int nDY = MissileRollAround(ptOther, nRadius);
		if (nDX * nDX + nDY * nDY > nRadiusSq)
		{
			continue;
		}

		nDX += ClientUnitGetX(ptOther);
		nDY += ClientUnitGetY(ptOther);
		GAMEROOM *hRoom = DLightMapFindRoom(UnitGetPathRoom(ptOther), nDX, nDY);
		if (!hRoom || CollisnTestPatternAny(hRoom, nDX, nDY, 0, 1))
		{
			continue;
		}

		tArgs.nX = nDX;
		tArgs.nY = nDY;
		UNIT *ptSub = MissileSpawnFromArgs(&tArgs);
		if (ptSub)
		{
			ParticleCreateOnUnit(ptSub);
			if (nRadius == 6)
			{
				ParticleSetPlace(ptSub, 0, 0, 2 * ptRec->CltParam[0]);
				ParticleSetSpeed(ptSub, 0, 0, 2 * -ptRec->CltParam[1], 1);
			}
			else
			{
				ParticleSetPlace(ptSub, 0, 0, ptRec->CltParam[0]);
				ParticleSetSpeed(ptSub, 0, 0, -ptRec->CltParam[1], 1);
			}
			return;
		}
	}
}

void __fastcall MissileSpawnRocksOnFrames(UNIT *ptMissile, UNIT *ptOther, int nMissile, DWORD nFrames)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	if ((int)nFrames > 200 && (int)nFrames < 225)
	{
		MissileSpawnFallingRock(ptMissile, ptOther, nMissile, 6);
		MissileSpawnFallingRock(ptMissile, ptOther, nMissile, 6);
		return;
	}

	bool fEven = !((int)nFrames % 4);
	if (!fEven)
	{
		return;
	}

	MissileSpawnFallingRock(ptMissile, ptOther, nMissile, 20);
}

void __fastcall MissileSpawnSubKeepFacing(UNIT *ptMissile, int nMissile)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	int nLevel = (int)MissileGetLevel(ptMissile);
	UNIT *ptNew = MissileSpawnTowardsPosition(ptMissile, nMissile, 0, 0, MissileGetIndexedByte(ptMissile), nLevel);
	if (!ptNew)
	{
		return;
	}

	PathSetFacingImmediate(ptNew->ptPath, PathGetFacing(ptMissile->ptPath));
}

static void __fastcall MissileUpdateAndyControl(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	int nFrame = (int)MissileCalcRangeUsed(ptMissile);
	if (ptRec->CltSubMissile[0] > 0 && nFrame > 10)
	{
		MissileSpawnBolt(ptOwner, ptMissile, (int)ptRec->CltSubMissile[0], nFrame, MissileGetCloudRadius(ptRec, nFrame));
	}

	int nPeriod = D2Max(1, ptRec->CltParam[0]);
	if (ptRec->CltSubMissile[1] > 0 && !(nFrame % nPeriod))
	{
		MissileSpawnFlame(ptOwner, ptMissile, (int)ptRec->CltSubMissile[1], 20);
	}

	int nParam = ptRec->CltParam[1];
	if (nParam > 0 && nFrame == 90)
	{
		int nThird = nParam / 3;
		int nTickOne = nThird * 25000 / 25;
		int nTickTwo = (nParam - 2 * nThird) * 25000 / 25;
		ViewStartShake(8, nTickOne, nTickTwo, nTickOne);
	}
	if (ptRec->CltSubMissile[2] > 0 && nFrame > 115 && nFrame < 315)
	{
		MissileSpawnRocksOnFrames(ptOwner, ptMissile, (int)ptRec->CltSubMissile[2], nFrame);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileSpawnAroundSelf(UNIT *ptMissile, MISSILESTXT *ptRec)
{
	CMISSILEARGS tArgs;
	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	int nRange = ptRec->CltParam[2];
	int nDX = ClientSeedRand(ptSeed, nRange * 2 + 1) - nRange;
	int nDY = ClientSeedRand(ptSeed, nRange * 2 + 1) - nRange;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 33;
	tArgs.hSource = UnitFindReferenced(ptMissile);
	tArgs.nX = ClientUnitGetX(ptMissile);
	tArgs.nY = ClientUnitGetY(ptMissile);
	tArgs.nDX = ClientUnitGetX(ptMissile) + nDX;
	tArgs.nDY = ClientUnitGetY(ptMissile) + nDY;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
	MissileSpawnFromArgs(&tArgs);
}

static void __fastcall MissileUpdateTowerChestSpawner(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (ptRec && ptRec->CltSubMissile[0] >= 0)
	{
		int nUsed = (int)MissileCalcRangeUsed(ptMissile);
		if (nUsed == ptRec->CltParam[0])
		{
			MissileSetScratchSecond(ptMissile, 1);
		}

		if ((int)MissileGetScratchSecond(ptMissile))
		{
			int nEveryFrame = D2Max(1, ptRec->CltParam[1]);
			if (!(nUsed % nEveryFrame))
			{
				MissileSpawnAroundSelf(ptMissile, ptRec);
			}
		}

		MissileUpdateDefault(ptMissile);
		return;
	}

	MissileRemove(ptMissile);
}

static void __fastcall MissileUpdateRideOwner(UNIT *ptMissile)
{
	UNIT *ptOwner;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		MissileRemove(ptMissile);
		return;
	}
	if ((int)ptOwner->eType >= UNIT_PLAYER && (int)ptOwner->eType <= UNIT_MONSTER)
	{
		int fDead = UnitIsDead(ptOwner);
		if (fDead)
		{
			ClientKillMissile(ptMissile, NULL, 0);
			return;
		}
	}

	StepRideHorse(ptMissile, ptOwner);
	UnitStepAnimPos(ptMissile);
}

static void __fastcall MissileUpdateDistract(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = NULL;
	if (ptMissile)
		ptRec = DataTblsGetMissiles(ptMissile->dwClassId);
	if (ptRec && ptRec->CltSubMissile[0] >= 0)
	{
		UNIT *ptOwner = UnitFindReferenced(ptMissile);
		if (!ptOwner)
		{
			UnitDestroyClientById(UnitGetId(ptMissile), UnitGetType(ptMissile));
			return;
		}
		{
			SKILL *ptSkill = UnitGetSkillThirdCached(ptOwner);
			if (ptSkill && SkillsGetNodeType(ptSkill, D2_THIS_FILE, 2285) == MissileGetIndexedByte(ptMissile))
			{
				if (StepTestSquareCrossed(ptMissile->ptPath))
				{
					MissileSpawnTowardsPosition(ptMissile, (int)ptRec->CltSubMissile[0], 0, 0, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
				}

				StepRideHorse(ptMissile, ptOwner);
				MissileUpdateDefault(ptMissile);
				return;
			}
		}
	}

	UnitDestroyClientById(!ptMissile ? -1 : ptMissile->dwId, !ptMissile ? 6 : ptMissile->eType);
}

static void __fastcall MissileUpdateDistractFog(UNIT *ptMissile)
{
	int nClass;
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (ptRec && ptRec->CltSubMissile[0] >= 0)
		{
			MissileSpawnScattered(ptMissile, ptRec->CltParam[0], ptRec->CltParam[1], ptRec->CltParam[2], (int)ptRec->CltSubMissile[0]);
			MissileUpdateDefault(ptMissile);
			return;
		}
	}

	MissileRemove(ptMissile);
}

static void __fastcall MissileUpdateLightningJavelin(UNIT *ptMissile)
{
	MISSILESTXT *ptRec;
	int nAtX;
	int nUsed;
	DWORD dwCrossed;
	if (ptMissile)
	{
		int nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (ptRec && ptRec->CltSubMissile[0] >= 0)
		{
			if (!ptMissile->ptPath)
			{
				UnitDestroyClientById(UnitGetId(ptMissile), UnitGetType(ptMissile));
				return;
			}
			int nSide = ClientUnitGetX(ptMissile);
			nAtX = ClientUnitGetY(ptMissile);
			nUsed = (int)MissileCalcRangeUsed(ptMissile);
			if (nUsed < 2)
			{
				int nDeltaX = PathGetTargetX(ptMissile->ptPath) - nSide;
				int nDeltaY = PathGetTargetY(ptMissile->ptPath) - nAtX;
				MissileSetScratchFirst(ptMissile, -nDeltaY);
				MissileSetScratchSecond(ptMissile, nDeltaX);
			}

			dwCrossed = StepTestSquareCrossed(ptMissile->ptPath);
			if (dwCrossed)
			{
				CMISSILEARGS tArgs;
				memset(&tArgs, 0, sizeof(tArgs));
				tArgs.dwFlags = 11;
				tArgs.hSource = UnitFindReferenced(ptMissile);
				tArgs.nX = nSide;
				tArgs.nY = nAtX;
				tArgs.nSkill = MissileGetIndexedByte(ptMissile);
				tArgs.nLevel = (int)MissileGetLevel(ptMissile);
				tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
				tArgs.nSubLoops = ptRec->CltParam[0];
				tArgs.nDX = (int)MissileGetScratchFirst(ptMissile);
				tArgs.nDY = (int)MissileGetScratchSecond(ptMissile);
				MissileSpawnFromArgs(&tArgs);
				nSide = (int)MissileGetScratchFirst(ptMissile);
				tArgs.nDX = -nSide;
				nSide = (int)MissileGetScratchSecond(ptMissile);
				tArgs.nDY = -nSide;
				MissileSpawnFromArgs(&tArgs);
			}

			MissileUpdateDefault(ptMissile);
			return;
		}
	}

	UnitDestroyClientById(!ptMissile ? -1 : ptMissile->dwId, !ptMissile ? 6 : ptMissile->eType);
}

static void __fastcall MissileUpdateFireballTrail(UNIT *ptMissile)
{
	DWORD dwCrossed;
	CMISSILEARGS tArgs;
	int nClass;
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (ptRec && ptRec->CltSubMissile[0])
		{
			dwCrossed = StepTestSquareCrossed(ptMissile->ptPath);
			if (dwCrossed)
			{
				memset(&tArgs, 0, sizeof(tArgs));
				tArgs.dwFlags = 9;
				tArgs.hSource = UnitFindReferenced(ptMissile);
				tArgs.nX = ClientUnitGetX(ptMissile);
				tArgs.nY = ClientUnitGetY(ptMissile);
				tArgs.nSkill = MissileGetIndexedByte(ptMissile);
				int nLevel = (int)MissileGetLevel(ptMissile);
				int nValue = ptRec->CltParam[0];
				tArgs.nLevel = nLevel;
				tArgs.nSubLoops = nValue;
				tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
				MissileSpawnFromArgs(&tArgs);
			}

			MissileUpdateDefault(ptMissile);
			return;
		}
	}

	MissileRemove(ptMissile);
}

static void __fastcall MissileUpdateBoulder(UNIT *ptMissile)
{
	int nBounced;
	int nToX2;
	MISSILESTXT *ptRec;
	ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}
	if (ptRec->ProgSound > 0)
	{
		nBounced = (int)MissileGetScratchFirst(ptMissile);
		nToX2 = ParticleGetBounces(ptMissile);
		if (nBounced && nBounced != nToX2)
		{
			SoundInstCreateOrReuse((int)ptRec->ProgSound, ptMissile, 0, 0, 0);
		}

		MissileSetScratchFirst(ptMissile, nToX2);
	}

	MissileUpdateFirewallMaker(ptMissile);
	return;
}

static void __fastcall MissileUpdateEruption(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltSubMissile[0] < 0)
	{
		MissileRemove(ptMissile);
		return;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		MissileRemove(ptMissile);
		return;
	}

	GAMEROOM *hRoom = UnitGetPathRoom(ptMissile);
	if (!hRoom)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nSkill = MissileGetIndexedByte(ptMissile);
	PTSKILLSTXT ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nLevel = (int)MissileGetLevel(ptMissile);
	int nRadius = SkillsCalcSkillsFormula(UnitFindReferenced(ptMissile), ptSkill->calc[0], nSkill, nLevel);
	int nEvery = SkillsCalcSkillsFormula(UnitFindReferenced(ptMissile), ptSkill->calc[1], nSkill, nLevel);
	if (nEvery < 1)
	{
		nEvery = 1;
	}

	int nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (nUsed % nEvery)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	SeedSet(ptSeed, ClientUnitGetX(ptMissile) + nUsed);
	--nRadius;
	int nDiameter = 2 * nRadius;
	int nX = ClientUnitGetX(ptMissile) + ClientSeedRand(ptSeed, 2 * nRadius) - nRadius;
	int nY = ClientUnitGetY(ptMissile) + ClientSeedRand(ptSeed, 2 * nRadius) - nRadius;
	if (!(!CollisnTestPoint(hRoom, nX, nY, 64 | 4 | 1)))
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 8193;
	tArgs.hSource = ptOwner;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
	tArgs.nX = nX;
	tArgs.nY = nY;
	UNIT *ptSub = MissileSpawnFromArgs(&tArgs);
	if (ptSub)
	{
		UnitSetDead(ptSub);
	}
	if (ptRec->CltSubMissile[1] >= 0)
	{
		tArgs.dwMissile = (int)ptRec->CltSubMissile[1];
		MissileSpawnFromArgs(&tArgs);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateSpawnVines(UNIT *ptMissile)
{
	int nUsed;
	int nEveryFrame;
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nEveryFrame = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nEveryFrame);
		if (ptRec && ptRec->CltSubMissile[0] >= 0)
		{
			nUsed = (int)MissileCalcRangeUsed(ptMissile);
			nEveryFrame = ptRec->CltParam[0];
			if (nEveryFrame < 1)
			{
				nEveryFrame = 1;
			}
			if (!(nUsed % nEveryFrame))
			{
				MissileSpawnSubKeepFacing(ptMissile, (int)ptRec->CltSubMissile[0]);
			}

			MissileUpdateDefault(ptMissile);
			return;
		}
	}

	MissileRemove(ptMissile);
}

static void __fastcall MissileUpdateVolcanoRocks(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltSubMissile[0] < 0)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nSkill = MissileGetIndexedByte(ptMissile);
	PTSKILLSTXT ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nLevel = (int)MissileGetLevel(ptMissile);
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	int nReach2 = ptRec->CltParam[1];
	if (nReach2 <= 0)
	{
		nReach2 = SkillsCalcSkillsFormula(ptOwner, ptSkill->aurarangecalc, nSkill, nLevel);
		if (nReach2 < 1)
			nReach2 = 1;
	}

	int nEveryN = ptRec->CltParam[0];
	if (nEveryN <= 0)
	{
		nEveryN = SkillsCalcSkillsFormula(ptOwner, ptSkill->calc[3], nSkill, nLevel);
		if (nEveryN < 1)
			nEveryN = 1;
	}

	int nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (nUsed > ptRec->CltParam[2] && nUsed < ptRec->CltParam[3] && !(nUsed % nEveryN))
	{
		D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
		SeedSet(ptSeed, (int)MissileGetScratchFirst(ptMissile));
		int nX = ClientUnitGetX(ptMissile) + ClientSeedRand(ptSeed, 2 * nReach2 + 1) - nReach2;
		int nY = ClientUnitGetY(ptMissile) + ClientSeedRand(ptSeed, 2 * nReach2 + 1) - nReach2;
		MissileSetScratchFirst(ptMissile, SeedGetLow(ptSeed));
		MissileSpawnWithParticles(ptMissile, (int)ptRec->CltSubMissile[0], 0, 0, nX, nY, MissileGetIndexedByte(ptMissile), nLevel, ptRec->CltParam[4]);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateRecycleWait(UNIT *ptMissile)
{
	int nFromX;
	int nAtY;
	DWORD dwRoll;
	UNIT *ptOwner;
	MISSILESTXT *ptRec;
	int nMade;
	int nClass;
	int nUsed;
	ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (ptRec->CltSubMissile[0] >= 0 && nUsed == ptRec->CltParam[0])
	{
		nFromX = ClientUnitGetX(ptMissile);
		nAtY = ClientUnitGetY(ptMissile);
		CMISSILEARGS tArgs;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 8193;
		tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
		tArgs.hSource = UnitFindReferenced(ptMissile);
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.nX = nFromX;
		tArgs.nY = nAtY;
		MissileSpawnFromArgs(&tArgs);
		nClass = ptRec->CltParam[3];
		nMade = 0;
		if (ptRec->CltParam[2] > 0)
		{
			do
			{
				dwRoll = ClientSeedRand(&ptMissile->tSeed, nClass * 2 + 1);
				tArgs.nX = dwRoll + (nFromX - nClass);
				dwRoll = ClientSeedRand(&ptMissile->tSeed, nClass * 2 + 1);
				tArgs.nY = dwRoll + (nAtY - nClass);
				MissileSpawnFromArgs(&tArgs);
				nMade++;
			} while (nMade < ptRec->CltParam[2]);
		}
	}
	if (ptRec->CltSubMissile[1] >= 0 && nUsed == ptRec->CltParam[1])
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			ptOwner->dwFlags |= 262144;
			CMISSILEARGS tArgs;
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwFlags = 8192;
			tArgs.dwMissile = (int)ptRec->CltSubMissile[1];
			tArgs.hSource = ptOwner;
			tArgs.hSpawnLocation = ptMissile;
			tArgs.nSkill = MissileGetIndexedByte(ptMissile);
			tArgs.nLevel = (int)MissileGetLevel(ptMissile);
			ptOwner = MissileSpawnFromArgs(&tArgs);
			if (ptOwner && ptRec->ProgSound > 0)
			{
				SoundInstCreateOrReuse((int)ptRec->ProgSound, ptOwner, 0, 0, 0);
			}
		}
	}

	MissileUpdateDefault(ptMissile);
	return;
}

static void __fastcall MissileUpdateSpawnNextBothWays(UNIT *ptMissile)
{
	UNIT *ptOwner;
	DWORD dwCrossed;
	int nSideX;
	int nSideY;
	int nClass;
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
			if (ptRec && ptRec->CltSubMissile[0] >= 0)
			{
				ptOwner = UnitFindReferenced(ptMissile);
				if (ptOwner)
				{
					dwCrossed = StepTestSquareCrossed(ptMissile->ptPath);
					if (dwCrossed)
					{
						nSideX = (int)MissileGetScratchFirst(ptMissile);
						nSideY = (int)MissileGetScratchSecond(ptMissile);
						CMISSILEARGS tArgs;
						memset(&tArgs, 0, sizeof(tArgs));
						tArgs.dwFlags = 2;
						tArgs.hSource = ptOwner;
						tArgs.hSpawnLocation = ptMissile;
						tArgs.nSkill = MissileGetIndexedByte(ptMissile);
						tArgs.nLevel = (int)MissileGetLevel(ptMissile);
						tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
						tArgs.nDX = nSideX;
						tArgs.nDY = nSideY;
						MissileSpawnFromArgs(&tArgs);
						tArgs.nDX = -nSideX;
						tArgs.nDY = -nSideY;
						MissileSpawnFromArgs(&tArgs);
					}

					MissileUpdateDefault(ptMissile);
					return;
				}
			}
	}

	MissileRemove(ptMissile);
}

static void __fastcall MissileUpdateTigerWake(UNIT *ptMissile)
{
	DWORD dwCrossed;
	CMISSILEARGS tArgs;
	int nClass;
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (MissileRecGetSub(ptRec, 0) >= 0)
		{
			dwCrossed = StepTestSquareCrossed(ptMissile->ptPath);
			if (dwCrossed)
			{
				memset(&tArgs, 0, sizeof(tArgs));
				tArgs.hSource = UnitFindReferenced(ptMissile);
				tArgs.hSpawnLocation = ptMissile;
				tArgs.nSkill = MissileGetIndexedByte(ptMissile);
				int nLevel = (int)MissileGetLevel(ptMissile);
				tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
				tArgs.nLevel = nLevel;
				MissileSpawnFromArgs(&tArgs);
			}

			MissileUpdateBoneSpirit(ptMissile);
			return;
		}
	}

	MissileRemove(ptMissile);
}

static void __fastcall MissileUpdateBaalTaunt(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);

	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nFrames = (int)MissileCalcRangeUsed(ptMissile);
	int nCount = 0;
	do
	{
		if ((&ptRec->CltSubMissile[0])[nCount] < 0 || (&ptRec->CltParam[1])[nCount] <= 0)
		{
			break;
		}

		++nCount;
	} while (nCount < 3);

	if (nCount <= 0)
	{
		ClientKillMissile(ptMissile, NULL, 0);
		return;
	}

	if (nFrames < ptRec->CltParam[0])
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	SeedSet(&ptMissile->tSeed, ClientUnitGetX(ptMissile));
	int nIndex = ClientSeedRand(&ptMissile->tSeed, nCount);
	if (nFrames % (&ptRec->CltParam[1])[nIndex])
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.hSource = UnitFindReferenced(ptMissile);
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	int nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = (int)(&ptRec->CltSubMissile[0])[nIndex];
	UNIT *ptSub = MissileSpawnFromArgs(&tArgs);
	if (ptSub)
	{
		ClientKillMissile(ptSub, NULL, 1);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBladeCircle(UNIT *ptMissile)
{
	BOOL fPlaceGiven;
	UNIT *ptPiece;
	int nMost;
	UNIT *ptOwner;
	CMISSILEARGS tArgs;
	DWORD dwOwnerY;
	DWORD dwOwnerX;
	int nToY2;
	int nClass;
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (ptRec && ptRec->CltSubMissile[0] >= 0)
		{
			ptPiece = UnitFindReferenced(ptMissile);
			if (!ptPiece)
			{
				MissileRemove(ptMissile);
			}
			else
			{
				MissileUpdateRideOwner(ptMissile);
				fPlaceGiven = SkillsGetAimPosition(ptPiece, &dwOwnerX, &dwOwnerY);
				if (fPlaceGiven)
				{
					nToY2 = (int)MissileGetScratchSecond(ptMissile);
					nMost = (int)MissileGetScratchFirst(ptMissile);
					if (nToY2 < nMost)
					{
						MissileSetScratchSecond(ptMissile, nToY2 + 1);
					}

					memset(&tArgs, 0, sizeof(tArgs));
					tArgs.dwFlags = 32;
					tArgs.hSource = ptPiece;
					tArgs.hSpawnLocation = ptPiece;
					tArgs.nDX = dwOwnerX;
					tArgs.nDY = dwOwnerY;
					tArgs.nSkill = MissileGetIndexedByte(ptMissile);
					tArgs.nLevel = (int)MissileGetLevel(ptMissile);
					tArgs.dwMissile = (int)ptRec->CltSubMissile[0];
					ptOwner = MissileSpawnFromArgs(&tArgs);
					if (ptOwner)
					{
						PathSetType(ptOwner->ptPath, 14);
						PathCompute(ptOwner->ptPath, ptOwner, 0);
					}

					MissileSetScratchSecond(ptMissile, 0);
					MissileUpdateDefault(ptMissile);
					return;
				}
			}

			return;
		}
	}

	MissileRemove(ptMissile);
}

static void __fastcall MissileUpdateChaosIce(UNIT *ptMissile)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}

	int nEvery = D2Max(1, ptRec->Param[0]);
	if ((int)MissileCalcRangeUsed(ptMissile) % nEvery)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (!ptSeed)
	{
		MissileRemove(ptMissile);
		return;
	}

	SeedSet(ptSeed, (int)MissileGetScratchFirst(ptMissile));
	int nToY2 = (int)MissileGetScratchSecond(ptMissile);
	int nDX = (short)nToY2;
	int nDY = (short)((DWORD)nToY2 >> 16);
	int nCrossX;
	int nCrossY;
	if (ClientSeedRand(ptSeed, 2))
	{
		nCrossX = -nDY;
		nCrossY = nDX;
	}
	else
	{
		nCrossY = -nDX;
		nCrossX = nDY;
	}

	int nStepX = (nCrossX + nDX * 4) / 4;
	int nStepY = (nCrossY + nDY * 4) / 4;
	if (!nStepX)
	{
		nStepX = 1;
	}
	if (!nStepY)
	{
		nStepY = 1;
	}

	PathSetTargetCoord(ptMissile->ptPath, ClientUnitGetX(ptMissile) + nStepX, ClientUnitGetY(ptMissile) + nStepY);
	PathCompute(ptMissile->ptPath, ptMissile, 0);
	MissileSetScratchFirst(ptMissile, SeedGetLow(ptSeed));
	MissileSetScratchSecond(ptMissile, ((WORD)nStepY << 16) + (WORD)nStepX);
	MissileUpdateDefault(ptMissile);
}

void __fastcall MissileSpawnOnDisc(UNIT *ptMissile, int nCenterX, int nCenterY, int nRadius, int nMissile, int nSkill, int nLevel, int nChance, int nStride)
{
	MISSILESTXT *ptRec = DataTblsGetMissiles(nMissile);

	UNIT *ptOwner = ptMissile;
	if (!ptMissile || (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER))
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (!ptOwner)
		{
			return;
		}
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 513;
	if (ptRec->RandStart)
	{
		tArgs.dwFlags |= 512;
	}
	tArgs.hSource = ptOwner;
	tArgs.nSkill = nSkill;
	tArgs.dwMissile = nMissile;
	tArgs.nLevel = nLevel;

	int nRadiusSq = nRadius * nRadius;
	for (int nDY = -nRadius; nDY <= nRadius; nDY += nStride)
	{
		int nShiftYSquare = nDY * nDY;
		for (int nDX = -nRadius; nDX <= nRadius; nDX += nStride)
		{
			if (nDX * nDX + nShiftYSquare <= nRadiusSq && (DWORD)ClientSeedRand(&ptMissile->tSeed, nChance) <= 0)
			{
				tArgs.nX = nDX + nCenterX;
				tArgs.nY = nDY + nCenterY;
				if (ptRec->RandStart)
				{
					tArgs.nStartFrame = ClientSeedRand(&ptMissile->tSeed, ptRec->RandStart);
				}

				GAMEROOM *hRoom = UnitGetPathRoom(ptMissile);
				if ((DWORD)DLightMapFindRoom(hRoom, tArgs.nX, tArgs.nY))
				{
					MissileSpawnFromArgs(&tArgs);
				}
			}
		}
	}
}

void __fastcall MissileSpawnAroundUnit(UNIT *ptMissile, int nRadius, int nMissile, int nSkill, int nLevel, DWORD nChance, int nStride)	/* FIT: its place: behind MissileSpawnOnDisc as in 1.14d; 1.06b has it directly in front */
{
	int nAtY;
	int nAtX;
	nAtY = ClientUnitGetY(ptMissile);

	nAtX = ClientUnitGetX(ptMissile);

	MissileSpawnOnDisc(ptMissile, nAtX, nAtY, nRadius, nMissile, nSkill, nLevel, nChance, nStride);
}

void __fastcall MissileSpawnRing(UNIT *ptMissile, int nMissile, int nExtra, int nStride, int nLoops)
{
	static const int sanRingX[16] =
	{
		0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1
	};
	static const int sanRingY[16] =
	{
		2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2
	};

	MISSILESTXT *ptRec;
	CMISSILEARGS tArgs;
	ptRec = DataTblsGetMissiles(nMissile);
	if (nMissile == 0)
	{
		return;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 23;
	if (nLoops > 0)
	{
		tArgs.dwFlags = 31;
		tArgs.nSubLoops = nLoops;
	}

	tArgs.hSource = UnitFindReferenced(ptMissile);
	tArgs.hSpawnLocation = ptMissile;
	tArgs.dwMissile = nMissile;
	int nAcross = ClientUnitGetX(ptMissile);

	tArgs.nX = nAcross;
	int nDown = ClientUnitGetY(ptMissile);

	tArgs.nY = nDown;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.nVelocity = ptRec->Param[0] << 7;
	if (nStride < 1)
	{
		nStride = 1;
	}

	int i;
	for (i = 0; i < 16; i += nStride)
	{
		tArgs.nDX = sanRingX[i];
		tArgs.nDY = sanRingY[i];
		MissileSpawnFromArgs(&tArgs);
	}

	if (nExtra <= 0)
	{
		return;
	}

	tArgs.nVelocity = ptRec->Param[1] << 7;
	for (i = 0; i < 15; i += nExtra)
	{
		tArgs.nDX = sanRingX[i + 1];
		tArgs.nDY = sanRingY[i + 1];
		MissileSpawnFromArgs(&tArgs);
	}
}

static int __fastcall MissileOnHitSpawnFan(UNIT *ptMissile, UNIT *ptTarget)
{
	static const int sanFanY[8] = { 16, 16, 0, -16, -16, -16, 0, 16 };
	static const int sanFanX[8] = { 0, 16, 16, 16, 0, -16, -16, -16 };

	CMISSILEARGS tArgs;
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}

	int nClass;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 2;
	tArgs.hSource = ptOwner;
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	nClass = ptRec->cHitPar[0];
	if (nClass < 1)
	{
		nClass = 1;
	}

	DWORD nByteStep = (DWORD)nClass * 4;
	int nFanSlot = 0;
	do
	{
		UNIT *ptSub;
		tArgs.nDX = *(int*)((char*)sanFanY + nFanSlot);
		tArgs.nDY = *(int*)((char*)sanFanX + nFanSlot);
		ptSub = MissileSpawnFromArgs(&tArgs);
		if (ptSub)
		{
			MissileSetScratchFirst(ptSub, *(int*)((char*)sanFanY + nFanSlot));
			MissileSetScratchSecond(ptSub, *(int*)((char*)sanFanX + nFanSlot));
		}

		nFanSlot += nByteStep;
	} while (nFanSlot < 32);

	return 1;
}

extern const int gcnMissileFanRows = 8;

static BOOL __fastcall MissileOnHitFireBall(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}

	DWORD nHitArg2 = ptRec->cHitPar[1];
	MissileSpawnAroundUnit(ptMissile, ptRec->cHitPar[0], 265, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile), nHitArg2, 1);
	return 1;
}

static int __fastcall MissileOnHitGasPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}

	MissileSpawnRing(ptMissile, (int)ptRec->CltHitSubMissile[0], ptRec->cHitPar[0], ptRec->cHitPar[1], ptRec->cHitPar[2]);
	return 1;
}

static BOOL __fastcall MissileOnHitExplosivePotion(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltHitSubMissile[0] < 0)
	{
		return 1;
	}

	MissileSpawnTowardsPosition(ptMissile, (int)ptRec->CltHitSubMissile[0], 0, 0, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
	if (ptRec->CltHitSubMissile[1] >= 0)
	{
		int nSubKind = (int)ptRec->CltHitSubMissile[1];
		if (ptRec->CltHitSubMissile[2] > ptRec->CltHitSubMissile[1])
		{
			nSubKind = MissileRollBetween((D2SEED *)&ptMissile->tSeed, (int)ptRec->CltHitSubMissile[1], (int)ptRec->CltHitSubMissile[2]);
		}

		UNIT *ptSub = MissileSpawnTowardsPosition(ptMissile, nSubKind, 0, 0, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
		if (ptSub)
		{
			UnitSetDead(ptSub);
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitHolyBolt(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tArgs;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || !ptTarget)
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (ptRec->cHitPar[0] && ptOwner && (UnitTestSelectPet(ptOwner, ptTarget) || UnitTestSelectAlly(ptOwner, ptTarget)))
	{
		if (ptRec->ProgOverlay > 0)
		{
			GfxUnitAddOverlay(ptTarget, ptRec->ProgOverlay, 2, 0, 0, 0, 0, 0);
			return 1;
		}
		return 1;
	}

	switch (ptTarget->eType)
	{
		case UNIT_PLAYER:
			if (ptRec->cHitPar[1])
			{
				return 0;
			}
			break;
		case UNIT_MONSTER:
			switch (ptRec->cHitPar[1])
			{
				case 2:
					if (!MonsterRegionUnitIsDemon(ptTarget))
					{
						return 0;
					}
					break;
				default:
					if (!MonsterRegionUnitIsUndead(ptTarget))
					{
						return 0;
					}
					break;
			}
			break;
		default:
			return 0;
	}

	if (ptRec->CltHitSubMissile[0] >= 0)
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.hSource = ptOwner;
		tArgs.hSpawnLocation = ptMissile;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.dwMissile = 204;
		MissileSpawnFromArgs(&tArgs);
	}
	return 1;
}

static int __fastcall MissileOnHitAddOverlay(UNIT *ptMissile, UNIT *ptTarget)
{
	if (!(ptTarget && ptMissile))
	{
		return 1;
	}

	int nClass = ptMissile->dwClassId;
	MISSILESTXT *ptRec = DataTblsGetMissiles(nClass);
	if (!ptRec)
	{
		return 1;
	}

	short nOverlay = ptRec->ProgOverlay;
	if (nOverlay <= 0)
	{
		return 1;
	}

	GfxUnitAddOverlay(ptTarget, (int)nOverlay, 2, 0, 0, 0, 0, 0);
	return 1;
}

static BOOL __fastcall MissileOnHitImmolationArrow(UNIT *ptMissile, UNIT *ptTarget)
{
	int anChildKinds[3];
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		return 1;
	}

	int nSkill = MissileGetIndexedByte(ptMissile);
	int nLevel = (int)MissileGetLevel(ptMissile);
	PTSKILLSTXT ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
	{
		return 1;
	}

	int nPieces = 0;
	short* ptSub = &ptRec->CltHitSubMissile[0];
	do
	{
		if (*ptSub < 0)
		{
			break;
		}

		anChildKinds[nPieces] = *ptSub;
		nPieces++;
		ptSub++;
	} while (nPieces < 3);

	if (nPieces > 0)
	{
		int nSubLoops = ptRec->cHitPar[0];
		if (nSubLoops <= 0)
		{
			nSubLoops = SkillsCalcSkillsFormula(UnitFindReferenced(ptMissile), ptSkill->calc[0], nSkill, nLevel);
			if (nSubLoops < 1)
			{
				nSubLoops = 1;
			}
		}

		int nRange = MissileCalcMissFormula(ptMissile, UnitFindReferenced(ptMissile), ptRec->SHitCalc1, UnitGetClass(ptMissile), nLevel);
		if (nRange <= 0)
		{
			nRange = (int)ptRec->LevRange * (nLevel - 1) + (int)ptRec->nRange;
		}

		MissileSpawnKindsOnDisc(ptMissile, anChildKinds, nPieces, nSubLoops, nRange, ptRec->cHitPar[1]);
	}

	return 1;
}

static BOOL __fastcall MissileOnHitBoneSpirit(UNIT *ptMissile, UNIT *ptTarget)
{
	PATH *hPath = ptMissile->ptPath;
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner || UnitIsDead(ptOwner))
	{
		return 1;
	}

	GAMEROOM *hRoom = UnitGetPathRoom(ptMissile);
	if (hRoom && DungeonRoomIsTown(hRoom))
	{
		return 1;
	}

	DWORD dwState = (int)MissileGetScratchFirst(ptMissile);
	if (!(ptTarget || !(dwState & 4)))
	{
		return 1;
	}
	if (dwState & 1)
	{
		if (ptTarget && (ptOwner = PathGetTarget(hPath) , ptTarget != ptOwner))
		{
			return 0;
		}
	}
	else
	{
		int nLeft;
		if (dwState & 2)
		{
			nLeft = (int)MissileGetRangeLeft(ptMissile);
			if (nLeft <= 0)
			{
				if (MissileFindBoneSpiritTarget(ptMissile))
					return TRUE;
				return FALSE;
			}

			if (dwState & 4)
				return TRUE;
			return FALSE;
		}
	}

	return 1;
}

static BOOL __fastcall MissileOnHitFreezingArrowExplode(UNIT *ptMissile, UNIT *ptTarget)
{
	static const int sanTurnX[8] = { 0, 1, 1, 1, 0, -1, -1, -1 };
	static const int sanTurnY[8] = { 1, 1, 0, -1, -1, -1, 0, 1 };
	static const int sanShatter[15] =
	{
		4, 0, 1, 4, 5, 4, 0, 2, 4, 6, 3, 0, 3, 5, 0
	};

	int nLevel;
	DWORD nDir;
	int nAtX;
	int nAtY;
	int nClass;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		return 1;
	}

	nAtX = ClientUnitGetX(ptMissile);

	nAtY = ClientUnitGetY(ptMissile);
	if (ptRec->CltHitSubMissile[0] >= 0)
	{
		nLevel = (int)MissileGetLevel(ptMissile);
		MissileSpawnTowardsPosition(ptMissile, (int)ptRec->CltHitSubMissile[0], 0, 0, MissileGetIndexedByte(ptMissile), nLevel);
	}
	if (ptRec->CltHitSubMissile[1] >= 0)
	{

		nClass = ClientSeedNext(&ptMissile->tSeed) % 3;
		int nTurn = ClientSeedNext(&ptMissile->tSeed) & 7;
		for (int iSpawn2 = 0; iSpawn2 < sanShatter[nClass * 5]; iSpawn2++)
		{
			UNIT *ptSub;
			nDir = sanShatter[nClass * 5 + 1 + iSpawn2] + nTurn & 7;
			nLevel = (int)MissileGetLevel(ptMissile);
			ptSub = MissileSpawnTowardsPosition(ptMissile, (int)ptRec->CltHitSubMissile[1], 0, 0, MissileGetIndexedByte(ptMissile), nLevel);
			if (ptSub)
			{
				PathTurnToSquare(ptSub->ptPath, sanTurnX[nDir] + nAtX, sanTurnY[nDir] + nAtY, 0);
			}
		}
	}
	return 1;
}

static BOOL __fastcall MissileOnHitChainLightning(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}
	if (!ptTarget)
	{
		return 1;
	}

	if (ptRec->ProgOverlay > 0)
		GfxUnitAddOverlay(ptTarget, ptRec->ProgOverlay, 2, 0, 0, 0, 0, 0);

	int nBounces = (int)MissileGetScratchFirst(ptMissile);
	if (nBounces <= 1)
	{
		return 1;
	}

	int nCenterX = ClientUnitGetX(ptMissile);
	int nCenterY = ClientUnitGetY(ptMissile);
	int nRange = ptRec->cHitPar[0];
	if (nRange <= 0)
	{
		int nSkill = MissileGetIndexedByte(ptMissile);
		int nSkillRank = (int)MissileGetLevel(ptMissile);
		PTSKILLSTXT ptSkill = DataTblsGetSkills(nSkill);
		if (!ptSkill)
		{
			return 1;
		}

		nRange = SkillsCalcSkillsFormula(ptOwner, ptSkill->aurarangecalc, nSkill, nSkillRank);
		if (nRange < 1)
			nRange = 1;
	}

	UNIT *ptLastTarget = ptTarget;
	ptTarget = SkillsFindNextUnitNear(ptOwner, nCenterX, nCenterY, nRange, 558467, UnitGetId(ptTarget), NULL);
	if (!ptTarget)
	{
		return 1;
	}
	if (ptTarget == ptLastTarget)
	{
		return 1;
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 33;
	tArgs.hSource = ptOwner;
	tArgs.hTarget = ptTarget;
	tArgs.dwMissile = UnitGetClass(ptMissile);
	tArgs.nX = nCenterX;
	tArgs.nY = nCenterY;
	tArgs.nDX = ClientUnitGetX(ptTarget);
	tArgs.nDY = ClientUnitGetY(ptTarget);
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	UNIT *ptChain = MissileSpawnFromArgs(&tArgs);
	if (ptChain)
	{
		MissileSetScratchFirst(ptChain, nBounces - 1);
		MissileSetLastCollideUnit(ptChain, ptLastTarget);
	}

	return 1;
}

static BOOL __fastcall MissileOnHitMeteorCenter(UNIT *ptMissile, UNIT *ptTarget)
{
	static const int sanMeteorY[18] =
	{
		2, -2, 0, 0, -3, 0, 3, -1, 1, -1, 2, -4, -3, -1, 0, 1,
		3, 4
	};
	static const int sanMeteorX[18] =
	{
		-2, -2, 2, 5, 3, 3, 3, 2, 1, -1, -1, -2, -2, -3, -4, -3,
		-3, -2
	};
	static const int sanNearX[5] = { 0, 4, 0, -4, 0 };
	static const int sanNearY[5] = { 0, 0, 4, 0, -4 };

	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		return 1;
	}

	int nSkill = MissileGetIndexedByte(ptMissile);
	int nLevel = (int)MissileGetLevel(ptMissile);
	if (!DataTblsGetSkills(nSkill))
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	int nAtX = ClientUnitGetX(ptMissile);
	int nAtY = ClientUnitGetY(ptMissile);

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 16385;
	tArgs.hSource = ptOwner;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	if (ptRec->CltHitSubMissile[0] >= 0)
	{
		tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
		int nCount = ptRec->cHitPar[0];
		for (int iSpawn = 0; iSpawn < nCount; ++iSpawn)
		{
			tArgs.nX = nAtX + sanNearX[iSpawn % 5];
			tArgs.nY = nAtY + sanNearY[iSpawn % 5];
			MissileSpawnFromArgs(&tArgs);
		}
	}

	if (ptRec->CltHitSubMissile[1] >= 0)
	{
		tArgs.dwMissile = (int)ptRec->CltHitSubMissile[1];
		tArgs.dwFlags = 32769;
		tArgs.nRange = MissileCalcSkillLength(nSkill, nLevel);
		tArgs.nX = nAtX;
		tArgs.nY = nAtY;
		UNIT *ptCenter = MissileSpawnFromArgs(&tArgs);
		if (ptCenter && ptCenter->field_84)
		{
			DLightMapSetRadiusNow((LIGHT *)ptCenter->field_84, 12);
		}
	}

	tArgs.dwFlags = 49153;
	int iRing = 0;
	if (ptRec->CltHitSubMissile[2] >= 0)
	{
		tArgs.dwMissile = (int)ptRec->CltHitSubMissile[2];
		iRing = ptRec->cHitPar[1];
		for (int iSpawn = 0; iSpawn < iRing; ++iSpawn)
		{
			tArgs.nX = nAtX + sanMeteorY[iSpawn % 18];
			tArgs.nY = nAtY + sanMeteorX[iSpawn % 18];
			MissileSpawnFromArgs(&tArgs);
		}
	}

	if (ptRec->CltHitSubMissile[3] >= 0)
	{
		tArgs.dwMissile = (int)ptRec->CltHitSubMissile[3];
		int nCount = ptRec->cHitPar[2];
		for (int iSpawn = iRing; iSpawn < iRing + nCount; ++iSpawn)
		{
			tArgs.nX = nAtX + sanMeteorY[iSpawn % 18];
			tArgs.nY = nAtY + sanMeteorX[iSpawn % 18];
			MissileSpawnFromArgs(&tArgs);
		}
	}

	return 1;
}

static int __fastcall MissileOnHitScatter(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}

	int nSubKind = (int)ptRec->CltHitSubMissile[0];
	if (ptRec->CltHitSubMissile[1] > ptRec->CltHitSubMissile[0] && (int)nSubKind < (int)ptRec->CltHitSubMissile[1])
	{
		DWORD nRollStart;
		nRollStart = ClientSeedRand(&ptMissile->tSeed, (int)ptRec->CltHitSubMissile[1] - nSubKind + 1);
		nSubKind += nRollStart;
	}

	int nLevel = (int)MissileGetLevel(ptMissile);
	MissileSpawnTowardsPosition(ptMissile, nSubKind, 0, 0, MissileGetIndexedByte(ptMissile), nLevel);
	return 1;
}

static BOOL __fastcall MissileOnHitBoneSpear(UNIT *ptMissile, UNIT *ptTarget)
{
	int nClass;
	if (!ptTarget)
	{
		return 1;
	}
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (ptRec && ptRec->CltHitSubMissile[0] >= 0)
		{
			MissileSpawnTowardsPosition(ptMissile, (int)ptRec->CltHitSubMissile[0], 0, 0, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
			return 0;
		}
	}

	return 1;
}

static BOOL __fastcall MissileOnHitLightningFury(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}

	int nSkill = MissileGetIndexedByte(ptMissile);
	int nLevel = (int)MissileGetLevel(ptMissile);
	PTSKILLSTXT ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}

	int nAtX = ClientUnitGetX(ptMissile);
	int nAtY = ClientUnitGetY(ptMissile);
	int nRange = ptRec->cHitPar[0];
	if (nRange <= 0)
	{
		nRange = SkillsCalcSkillsFormula(ptOwner, ptSkill->aurarangecalc, nSkill, nLevel);
		if (nRange < 1)
		{
			nRange = 1;
		}
	}

	int nMaxVictims = ptRec->cHitPar[1];
	if (nMaxVictims <= 0)
	{
		nMaxVictims = SkillsCalcSkillsFormula(ptOwner, ptSkill->calc[0], nSkill, nLevel);
		if (nMaxVictims < 1)
		{
			nMaxVictims = 1;
		}
	}

	DWORD dwFilter = ptSkill->aurafilter;
	if (!dwFilter)
	{
		dwFilter = 42883;
	}

	MISSILENEARARGS tFind;
	tFind.hSource = ptOwner;
	tFind.hSpawnLocation = ptMissile;
	tFind.nSkill = nSkill;
	tFind.nLevel = nLevel;
	tFind.nMaxVictims = nMaxVictims;
	tFind.dwMissile = (int)ptRec->CltHitSubMissile[0];
	SkillsForEachUnitNear(ptOwner, nAtX, nAtY, nRange, dwFilter, MissileSpawnFuryBolt, &tFind, 1);
	return 1;
}

BOOL __fastcall MissileSpawnFuryBolt(SKILLUNITSEARCH *ptFound, UNIT *ptMissile)
{
	CMISSILEARGS tArgs;
	MISSILENEARARGS * ptFind = (MISSILENEARARGS *)ptFound->pData;
	if (ptFound->nHits >= ptFind->nMaxVictims)
	{
		return 0;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 32;
	tArgs.hSource = ptFind->hSource;
	tArgs.hSpawnLocation = ptFind->hSpawnLocation;
	tArgs.nSkill = ptFind->nSkill;
	tArgs.nLevel = ptFind->nLevel;
	tArgs.dwMissile = ptFind->dwMissile;
	int nHereX = ClientUnitGetX(ptMissile);

	tArgs.nDX = nHereX;
	int nHereY = ClientUnitGetY(ptMissile);

	tArgs.nDY = nHereY;
	MissileSpawnFromArgs(&tArgs);
	return 1;
}

static BOOL __fastcall MissileOnHitFistOfHeavensDelay(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->HitSubMissile[0] >= 0))
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}

	int nSkill = MissileGetIndexedByte(ptMissile);
	int nLevel = (int)MissileGetLevel(ptMissile);
	PTSKILLSTXT ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
	{
		return 1;
	}

	if (!UnitGetFromId((int)MissileGetScratchSecond(ptMissile), (DWORD)(int)MissileGetScratchFirst(ptMissile)))
	{
		return 0;
	}

	int nAtX = ClientUnitGetX(ptMissile);
	int nAtY = ClientUnitGetY(ptMissile);
	int nRange = ptRec->cHitPar[0];
	if (nRange <= 0)
	{
		nRange = SkillsCalcSkillsFormula(ptOwner, ptSkill->aurarangecalc, nSkill, nLevel);
		if (nRange < 1)
		{
			nRange = 1;
		}
	}
	int nParam = ptRec->cHitPar[1];
	if (nParam <= 0)
	{
		nParam = SkillsCalcSkillsFormula(ptOwner, ptSkill->calc[3], nSkill, nLevel);
	}

	int dwFilter = ptSkill->aurafilter;
	if (dwFilter)
	{
		dwFilter = 42627;
	}

	MISSILENEARARGS tFind;
	tFind.hSource = ptOwner;
	tFind.hSpawnLocation = ptMissile;
	tFind.nSkill = nSkill;
	tFind.nLevel = nLevel;
	tFind.dwMissile = (int)ptRec->CltHitSubMissile[0];
	SkillsForEachUnitNear(ptOwner, nAtX, nAtY, nRange, dwFilter, MissileSpawnHeavenBolt, &tFind, 0);
	return 1;
}

BOOL __fastcall MissileSpawnHeavenBolt(SKILLUNITSEARCH *ptFound, UNIT *ptMissile)
{
	CMISSILEARGS tArgs;
	MISSILENEARARGS * ptFind = (MISSILENEARARGS *)ptFound->pData;
	if (ptFound->nHits >= ptFind->nMaxVictims)
	{
		return 0;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 32;
	tArgs.hSource = ptFind->hSource;
	tArgs.hSpawnLocation = ptFind->hSpawnLocation;
	tArgs.nSkill = ptFind->nSkill;
	tArgs.nLevel = ptFind->nLevel;
	tArgs.dwMissile = ptFind->dwMissile;
	int nHereX = ClientUnitGetX(ptMissile);

	tArgs.nDX = nHereX;
	int nHereY = ClientUnitGetY(ptMissile);

	tArgs.nDY = nHereY;
	MissileSpawnFromArgs(&tArgs);
	return 1;
}

DWORD __fastcall MissileSpawnRingOfEight(UNIT *ptMissile, UNIT *ptOther, int nMissile, int nSkill, int nLevel, int nStride)
{
	static const int sanEightY[8] = { 0, 2, 2, 2, 0, -2, -2, -2 };
	static const int sanEightX[8] = { 2, 2, 0, -2, -2, -2, 0, 2 };

	CMISSILEARGS tArgs;
	MISSILESTXT *ptRec = DataTblsGetMissiles(nMissile);
	if (!ptRec)
	{
		return 0;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 31;
	tArgs.hSource = ptMissile;
	tArgs.hSpawnLocation = ptOther;
	tArgs.dwMissile = nMissile;
	int nAcross = ClientUnitGetX(ptOther);

	tArgs.nX = nAcross;
	int nDown = ClientUnitGetY(ptOther);

	tArgs.nY = nDown;
	tArgs.nLevel = nLevel;
	tArgs.nSkill = nSkill;
	tArgs.nSubLoops = nLevel - 1;
	tArgs.nVelocity = ptRec->Param[0] << 7;
	DWORD nByteStep = (DWORD)nStride * 4;
	int nFanSlot = 0;
	do
	{
		tArgs.nDX = *(int*)((char*)sanEightY + nFanSlot);
		tArgs.nDY = *(int*)((char*)sanEightX + nFanSlot);
		MissileSpawnFromArgs(&tArgs);
		nFanSlot += nByteStep;
	} while (nFanSlot < 32);

	return 1;
}

static BOOL __fastcall MissileOnHitPantherPotGreen(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltHitSubMissile[0] < 0)
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}
	if (!ptTarget)
	{
		ptTarget = ptMissile;
	}

	MissileSpawnRingOfEight(ptOwner, ptTarget, (int)ptRec->CltHitSubMissile[0], MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile), D2Max(1, ptRec->cHitPar[0]));
	return 1;
}

static BOOL __fastcall MissileOnHitGrimWard(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tArgs;
	int nClass;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}

	int nSkill = MissileGetIndexedByte(ptMissile);
	int nLevel = (int)MissileGetLevel(ptMissile);
	PTSKILLSTXT ptSkill = DataTblsGetSkills(nSkill);
	if (!ptSkill)
	{
		return 1;
	}

	nClass = ptRec->cHitPar[0];
	if (!nClass)
	{
		nClass = SkillsCalcSkillsFormula(ptOwner, ptSkill->calc[0], nSkill, nLevel);
		if (nClass < 5)
		{
			nClass = 5;
		}
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptOwner;
	tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
	tArgs.nSkill = nLevel;
	tArgs.nLevel = nLevel;
	tArgs.nX = ClientUnitGetX(ptMissile);
	tArgs.nY = ClientUnitGetY(ptMissile);
	if (nClass > 0)
	{
		tArgs.dwFlags |= 32768;
		tArgs.nRange = nClass;
	}

	UNIT *ptNew = MissileSpawnFromArgs(&tArgs);
	if (ptNew)
	{
		PathSetFacingImmediate(ptNew->ptPath, PathGetFacing(ptMissile->ptPath));
	}

	return 1;
}

static BOOL __fastcall MissileOnHitFrozenOrb(UNIT *ptMissile, UNIT *ptTarget)
{
	static const int sanOrbX[64] =
	{
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29
	};
	static const int sanOrbY[64] =
	{
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2
	};

	UNIT *ptOwner;
	UNIT *ptSub;
	int nShift;
	int nClass;
	CMISSILEARGS tArgs;
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (ptRec && ptRec->CltHitSubMissile[0] >= 0)
		{
			ptOwner = UnitFindReferenced(ptMissile);
			if (!ptOwner)
			{
				return 1;
			}

			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwFlags = 2;
			tArgs.hSource = ptOwner;
			tArgs.hSpawnLocation = ptMissile;
			tArgs.nSkill = MissileGetIndexedByte(ptMissile);
			tArgs.nLevel = (int)MissileGetLevel(ptMissile);
			tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
			nClass = ptRec->cHitPar[0];
			if (nClass < 1)
			{
				nClass = 1;
			}

			DWORD nByteStep = (DWORD)nClass * 4;
			nShift = 0;
			do
			{
				tArgs.nDX = *(int*)((char*)sanOrbX + nShift);
				tArgs.nDY = *(int*)((char*)sanOrbY + nShift);
				ptSub = MissileSpawnFromArgs(&tArgs);
				if (ptSub)
				{
					MissileSetScratchFirst(ptSub, *(int*)((char*)sanOrbX + nShift));
					MissileSetScratchSecond(ptSub, *(int*)((char*)sanOrbY + nShift));
				}

				nShift += nByteStep;
			} while (nShift < 256);

			return 1;
		}
	}
	return TRUE;
}

static int __fastcall MissileOnHitSpawnBurst(UNIT *ptMissile, UNIT *ptTarget)
{
	static const int sanBurstX[64] =
	{
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29
	};
	static const int sanBurstY[64] =
	{
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2
	};

	UNIT *ptOwner;
	UNIT *ptSub;
	int nShift;
	int nClass;
	CMISSILEARGS tArgs;
	if (ptMissile)
	{
		MISSILESTXT *ptRec;
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (ptRec && ptRec->CltHitSubMissile[0] >= 0)
		{
			ptOwner = UnitFindReferenced(ptMissile);
			if (!ptOwner)
			{
				return 1;
			}

			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwFlags = 2;
			tArgs.hSource = ptOwner;
			tArgs.hSpawnLocation = ptMissile;
			tArgs.nSkill = MissileGetIndexedByte(ptMissile);
			tArgs.nLevel = (int)MissileGetLevel(ptMissile);
			tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
			nClass = ptRec->cHitPar[0];
			if (nClass < 1)
			{
				nClass = 1;
			}

			DWORD nByteStep = (DWORD)nClass * 4;
			nShift = 0;
			do
			{
				tArgs.nDX = *(int*)((char*)sanBurstX + nShift);
				tArgs.nDY = *(int*)((char*)sanBurstY + nShift);
				ptSub = MissileSpawnFromArgs(&tArgs);
				if (ptSub)
				{
					MissileSetScratchFirst(ptSub, *(int*)((char*)sanBurstX + nShift));
					MissileSetScratchSecond(ptSub, *(int*)((char*)sanBurstY + nShift));
				}

				nShift += nByteStep;
			} while (nShift < 256);

			return 1;
		}
	}

	return 1;
}

static BOOL __fastcall MissileOnHitFirehead(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		return 1;
	}

	int nSkill = MissileGetIndexedByte(ptMissile);
	int nLevel = (int)MissileGetLevel(ptMissile);
	if (ptRec->CltHitSubMissile[0] >= 0)
	{
		MissileSpawnTowardsPosition(ptMissile, (int)ptRec->CltHitSubMissile[0], 0, 0, nSkill, nLevel);
	}
	if (ptRec->CltHitSubMissile[1] >= 0)
	{
		MissileSpawnAroundUnit(ptMissile, ptRec->cHitPar[0], (int)ptRec->CltHitSubMissile[1], nSkill, nLevel, ptRec->cHitPar[1], 1);
	}
	if (ptTarget)
	{
		GfxUnitAddOverlay(ptTarget, 151, 2, 0, 0, 0, 0, 0);
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner && ptTarget && ptRec->ProgOverlay > 0)
	{
		GfxUnitAddOverlay(ptOwner, (int)ptRec->ProgOverlay, 2, 0, 0, 0, 0, 0);
	}

	return 1;
}

static BOOL __fastcall MissileOnHitMephistoFlyingRocks(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltHitSubMissile[0] < 0)
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 258;
	tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
	tArgs.hSource = ptOwner;
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	int nRange = D2Max(3, ptRec->cHitPar[0]);
	int nCount = (int)MissileGetScratchFirst(ptMissile);
	for (int i = 0; i < nCount; i++)
	{
		tArgs.nLevel = ClientSeedNext((D2SEED *)&ptMissile->tSeed) % 5 + 1;
		tArgs.nDX = ClientSeedRand((D2SEED *)&ptMissile->tSeed, nRange * 2 + 1) - nRange;
		tArgs.nDY = ClientSeedRand((D2SEED *)&ptMissile->tSeed, nRange * 2 + 1) - nRange;
		if (!tArgs.nDX && !tArgs.nDY)
			tArgs.nDX = ClientSeedRand((D2SEED *)&ptMissile->tSeed, nRange) + 1;

		MissileSpawnFromArgs(&tArgs);
	}

	return 1;
}

static BOOL __fastcall MissileOnHitMephistoNoDraw(UNIT *ptMissile, UNIT *ptTarget)
{
	UNIT *ptOwner;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
		ptOwner->dwFlags |= 262144;
	return TRUE;
}

static BOOL __fastcall MissileOnHitHellMeteorDown(UNIT *ptMissile, UNIT *ptTarget)
{
	int nAtY;
	int nAtX;
	if (ptTarget)
	{
		return 0;
	}

	nAtY = ClientUnitGetY(ptMissile);

	nAtX = ClientUnitGetX(ptMissile);

	int dwMask = 1;
	int nWidth = 3;
	int dwBlocked = CollisnTestSize(UnitGetPathRoom(ptMissile), nAtX, nAtY, nWidth, dwMask);
	if (dwBlocked != 0)
	{
		return 1;
	}

	int nClass = ptMissile->dwClassId;
	MISSILESTXT *ptRec = DataTblsGetMissiles(nClass);
	if (!ptRec)
	{
		return 1;
	}

	MissileSpawnKindsOnDisc(ptMissile, sganMeteorKinds, 3, ptRec->Param[0], 25, 75);
	return 1;
}

static int __fastcall MissileOnHitCatapultLand(UNIT *ptMissile, UNIT *ptTarget)
{
	PATH *hPath;
	if (ptTarget)
	{
		return 0;
	}

	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}

	int nLevel = (int)MissileGetLevel(ptMissile);
	UNIT *ptSub = MissileSpawnTowardsPosition(ptMissile, (int)ptRec->CltHitSubMissile[0], 0, 0, MissileGetIndexedByte(ptMissile), nLevel);
	if (ptSub)
	{
		PATH *hOldPath = ptMissile->ptPath;
		hPath = ptSub->ptPath;
		PathSetFacingImmediate(hPath, PathGetFacing(hOldPath));
		PathSetFacingFree(hPath, 0);
		nLevel = (int)MissileGetScratchFirst(ptMissile);
		MissileSetScratchFirst(ptSub, nLevel);
	}

	return 1;
}

void __fastcall MissileOnMadeChargedBolt(UNIT *ptMissile, DWORD dwArg)
{
	int nDistance;
	if (!ptMissile)
	{
		return;
	}

	int nRange = (int)MissileGetRange(ptMissile);
	nDistance = nRange > 255 ? 255 : nRange;

	PATH *hPath = ptMissile->ptPath;
	DWORD dwSeed = PathGetTargetX(hPath);
	SeedSet(&ptMissile->tSeed, dwSeed);
	PathSetType(hPath, 10);
	PathSetDistMax(hPath, nDistance);
	PathCompute(hPath, ptMissile, 0);
}

int __fastcall MissileOnHitChargedBall(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->HitSubMissile[0] < 0)
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 3;
	tArgs.nX = ClientUnitGetX(ptMissile);
	tArgs.nY = ClientUnitGetY(ptMissile);
	tArgs.hSource = ptOwner;
	tArgs.dwMissile = (int)ptRec->HitSubMissile[0];
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.pfnModify = MissileOnMadeChargedBolt;
	int nCount = ((int)MissileGetLevel(ptMissile) - 1) * ptRec->cHitPar[1] + ptRec->cHitPar[0];
	if (nCount <= 0)
	{
		int nSkill = MissileGetIndexedByte(ptMissile);
		int nLevel = (int)MissileGetLevel(ptMissile);
		PTSKILLSTXT ptSkill = DataTblsGetSkills(nSkill);
		if (!ptSkill)
		{
			return 1;
		}

		nCount = SkillsCalcSkillsFormula(ptOwner, ptSkill->calc[3], nSkill, nLevel);
		if (nCount < 1)
		{
			nCount = 1;
		}
	}

	SkillsSpawnMissileRings(nCount, &tArgs);
	return 1;
}

static int __fastcall MissileOnHitSpikeBall(UNIT *ptMissile, UNIT *ptTarget)
{
	PTSKILLSTXT ptSkill;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}

	int nLevel = (int)MissileGetLevel(ptMissile);
	int nCount = (nLevel - 1) * ptRec->cHitPar[1] + ptRec->cHitPar[0];
	if (nCount <= 0)
	{
		int nSkill;
		nSkill = MissileGetIndexedByte(ptMissile);
		ptSkill = DataTblsGetSkills(nSkill);
		if (!ptSkill)
		{
			return 1;
		}

		nCount = SkillsCalcSkillsFormula(ptOwner, ptSkill->calc[3], nSkill, nLevel);
		if (nCount < 1)
		{
			nCount = 1;
		}
	}

	SkillsSpawnMissilesAroundAim(ptMissile, (int)ptRec->CltHitSubMissile[0], nCount, nCount / 4, MissileGetIndexedByte(ptMissile), nLevel);
	if (ptRec->CltHitSubMissile[1] >= 0)
	{
		MissileSpawnTowardsPosition(ptMissile, (int)ptRec->CltHitSubMissile[1], ClientUnitGetX(ptMissile), ClientUnitGetY(ptMissile), MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
	}

	return 1;
}

static int __fastcall MissileOnHitMeteorBall(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		return 1;
	}

	MissileSpawnBurst(ptMissile, ptRec->cHitPar[0], ptRec->cHitPar[1], (int)ptRec->CltHitSubMissile[0], (int)ptRec->CltHitSubMissile[1]);
	return 1;
}

void __fastcall MissileSpawnBurst(UNIT *ptFrom, int nInner, int nVelocity, int nOuter, int nOuterMissile)
{
	static const int sanRockY[18] =
	{
		2, -2, 0, 0, -3, 0, 3, -1, 1, -1, 2, -4, -3, -1, 0, 1,
		3, 4
	};
	static const int sanRockX[18] =
	{
		-2, -2, 2, 5, 3, 3, 3, 2, 1, -1, -1, -2, -2, -3, -4, -3,
		-3, -2
	};

	int nToY2;
	int nToX2;
	CMISSILEARGS tArgs;
	int nAtY;
	int nAtX;
	DWORD nSpan;
	UNIT *ptOwner = UnitFindReferenced(ptFrom);
	if (!ptOwner)
		return;

	int nSkill = MissileGetIndexedByte(ptFrom);
	int nLevel = (int)MissileGetLevel(ptFrom);
	nAtX = ClientUnitGetX(ptFrom);

	nAtY = ClientUnitGetY(ptFrom);
	if (nOuter >= 0)
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 1316;
		tArgs.hSource = ptOwner;
		tArgs.hSpawnLocation = ptFrom;
		tArgs.dwMissile = 456;
		tArgs.nSkill = nSkill;
		tArgs.nLevel = nLevel;
		tArgs.nVelocity = nVelocity;
		int nSpread = nInner * 2;
		if (nInner > 0)
		{
			nSpan = nSpread * 2 + 1;
			int nLeft = nInner;
			do
			{
				nToX2 = ClientSeedRand(&ptFrom->tSeed, nSpan) - nSpread + nAtX;
				nToY2 = ClientSeedRand(&ptFrom->tSeed, nSpan) - nSpread + nAtY;
				if ((int)UnitUtilGetDistance(ptFrom, nToX2, nToY2) > 3)
				{
					tArgs.nDX = nToX2;
					tArgs.nDY = nToY2;
					MissileSpawnFromArgs(&tArgs);
				}

				nLeft--;
			} while (nLeft);
		}
	}
	if ((int)nOuterMissile < 0)
		return;

	for (int i = 0; i < (int)arrsize(sanRockY); i++)
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 1;
		tArgs.hSource = ptOwner;
		tArgs.nX = sanRockY[i] + nAtX;
		tArgs.nY = sanRockX[i] + nAtY;
		tArgs.nSkill = nSkill;
		tArgs.nLevel = nLevel;
		tArgs.dwMissile = nOuterMissile;
		MissileSpawnFromArgs(&tArgs);
	}
}

static int __fastcall MissileOnHitLightningJavelin(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tArgs;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0 && ptRec->cHitPar[0] > 0))
	{
		return 1;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 3;
	tArgs.nX = ClientUnitGetX(ptMissile);
	tArgs.nY = ClientUnitGetY(ptMissile);
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.hSource = UnitFindReferenced(ptMissile);
	tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	if (ptRec->cHitPar[1])
	{
		tArgs.pfnModify = SkillsSorOnMissileMadeSetPath;
	}

	SkillsSpawnMissileRings(ptRec->cHitPar[0], &tArgs);
	return 1;
}

static BOOL __fastcall MissileOnHitLargeMonster(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		return 1;
	}

	if (MissileTestLargeTarget(ptTarget))
	{
		if (ptRec->CltHitSubMissile[0] >= 0)
		{
			MissileSpawnAtPosition(UnitFindReferenced(ptMissile), ptRec->CltHitSubMissile[0], ClientUnitGetX(ptMissile), ClientUnitGetY(ptMissile), MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
		}

		MissileSpawnBurst(ptMissile, ptRec->cHitPar[0], ptRec->cHitPar[1], ptRec->CltHitSubMissile[1], ptRec->CltHitSubMissile[2]);
		return 1;
	}
	return FALSE;
}

static int __fastcall MissileOnHitBoulderEmerge(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tArgs;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 33;
	tArgs.hSource = UnitFindReferenced(ptMissile);
	int nAcross = ClientUnitGetX(ptMissile);

	tArgs.nX = nAcross;
	int nDown = ClientUnitGetY(ptMissile);

	tArgs.nY = nDown;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
	tArgs.nDX = PathGetTargetX(ptMissile->ptPath);
	tArgs.nDY = PathGetTargetY(ptMissile->ptPath);
	UNIT *ptNew = MissileSpawnFromArgs(&tArgs);
	if (ptNew)
	{
		ParticleSetBounce(ptNew, ptRec->cHitPar[0], ptRec->cHitPar[1]);
		ParticleSetFall(ptNew, 0, ptRec->cHitPar[2]);
		ParticleSetNoStepLimit(ptNew);
	}

	return 1;
}

static int __fastcall MissileOnHitSpawnVine(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltHitSubMissile[0] < 0)
		return 1;
	if (!ptTarget)
	{
		MissileSpawnSubKeepFacing(ptMissile, ptRec->CltHitSubMissile[0]);
		return 1;
	}
	return 0;
}

static int __fastcall MissileOnHitRockLand(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tArgs;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.hSource = ptOwner;
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	if (ptRec->CltHitSubMissile[0] >= 0)
	{
		tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
		MissileSpawnFromArgs(&tArgs);
	}
	if (ptRec->CltHitSubMissile[1] >= 0)
	{
		tArgs.dwMissile = (int)ptRec->CltHitSubMissile[1];
		MissileSpawnFromArgs(&tArgs);
	}
	if (ptRec->CltHitSubMissile[2] >= 0)
	{
		tArgs.dwMissile = (int)ptRec->CltHitSubMissile[2];
		MissileSpawnFromArgs(&tArgs);
	}

	return 1;
}

static int __fastcall MissileOnHitRecycleVine(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec;
	UNIT *ptOwner;
	UNIT *ptNew;
	CMISSILEARGS tArgs;
	int nClass;
	if (ptMissile)
	{
		nClass = ptMissile->dwClassId;
		ptRec = DataTblsGetMissiles(nClass);
		if (ptRec && ptRec->CltHitSubMissile[0] >= 0)
		{
			ptOwner = UnitFindReferenced(ptMissile);
			if (!ptOwner)
			{
				return 1;
			}

			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
			tArgs.nSkill = MissileGetIndexedByte(ptMissile);
			tArgs.nLevel = (int)MissileGetLevel(ptMissile);
			tArgs.hSource = ptOwner;
			tArgs.hSpawnLocation = ptMissile;
			ptNew = MissileSpawnFromArgs(&tArgs);
			if (ptNew)
			{
				PathSetFacingImmediate(ptNew->ptPath, PathGetFacing(ptMissile->ptPath));
			}

			return 1;
		}
	}

	return 1;
}

static int __fastcall MissileOnHitBaalMinions(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}
	if (ptTarget)
	{
		return 0;
	}

	MissileSpawnAroundUnit(ptMissile, ptRec->cHitPar[0], (int)ptRec->CltHitSubMissile[0], MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile), ptRec->cHitPar[1], 1);
	return 1;
}

static int __fastcall MissileOnHitNihlathakBurst(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tArgs;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		return 1;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.hSource = UnitFindReferenced(ptMissile);
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	if (ptRec->CltHitSubMissile[0] >= 0)
	{
		tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
		MissileSpawnFromArgs(&tArgs);
	}
	if (ptRec->CltHitSubMissile[1] >= 0)
	{
		UNIT *ptNew;
		tArgs.dwMissile = (int)ptRec->CltHitSubMissile[1];
		ptNew = MissileSpawnFromArgs(&tArgs);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, 0, 0, ptRec->cHitPar[0]);
		}
	}

	return 1;
}

static BOOL __fastcall MissileOnHitEndShake(UNIT *ptMissile, UNIT *ptTarget)
{
	if (!ptTarget)
	{
		ViewEndShake();
		return TRUE;
	}
	return FALSE;
}

void __fastcall MissileSetLightSwitch(DWORD dwValue)
{
	sgdwMissileLightSwitch = dwValue;
}

DWORD __fastcall MissileGetLightSwitch(void)
{
	return sgdwMissileLightSwitch;
}

static int __fastcall MissileTestCollideMonster(UNIT *ptMissile, MISSILESEEK *ptSeek)
{
	if (UnitGetType(ptMissile) != UNIT_MONSTER)
	{
		return 0;
	}

	if (!MissileTestCanHit(ptSeek->hMissile, ptMissile, ptSeek->hOwner, ptSeek->ptRec))
		return FALSE;
	return TRUE;
}

static int __fastcall MissileTestCollidePlayer(UNIT *ptMissile, MISSILESEEK *ptSeek)
{
	int nUnitType = ptMissile ? (int)ptMissile->eType : -1;
	if (nUnitType == UNIT_MONSTER && StatsUnitGetAlignment(ptMissile) == 2)
	{
		return 1;
	}
	if (nUnitType != UNIT_PLAYER)
	{
		return 0;
	}

	if (!MissileTestCanHit(ptSeek->hMissile, ptMissile, ptSeek->hOwner, ptSeek->ptRec))
		return FALSE;
	return TRUE;
}

static int __fastcall MissileTestCollidePlayerMonster(UNIT *ptMissile, MISSILESEEK *ptSeek)
{
	if ((ptMissile && (ptMissile->eType == UNIT_PLAYER || ptMissile->eType == UNIT_MONSTER)) == 0)
	{
		return 0;
	}

	if (!MissileTestCanHit(ptSeek->hMissile, ptMissile, ptSeek->hOwner, ptSeek->ptRec))
		return FALSE;
	return TRUE;
}

static int __fastcall MissileTestCollideCanDestroy(UNIT *ptMissile, MISSILESEEK *ptSeek)
{
	if (UnitGetType(ptMissile) == UNIT_MISSILE)
	{
		int nClass = ptMissile->dwClassId;
		MISSILESTXT *ptRec;
		if ((ptRec = DataTblsGetMissiles(nClass)) && ptRec->abFlags[0] & gdwBitMasks[4])
		{
			return 1;
		}
	}

	return 0;
}

void __fastcall MissileCreateUnitData(UNIT *ptMissile, GAMEROOM *hRoom, int nX, int nY, DWORD nFlags)
{
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		return;
	}

	MissileCreateMissileData(ptMissile);
	UnitSetMode(ptMissile, (DWORD)ptRec->CollideType);
	PathCreate(NULL, hRoom, nX, nY, ptMissile, 1);
	PATH *hPath = ptMissile->ptPath;
	if (ptRec->Collision != 0)
	{
		PathSetCollisionMask(hPath, 64);
	}
	else
	{
		PathSetCollisionMask(hPath, 0);
	}

	PathSetCollisionTestMask(hPath, sgatMissileCollide[ptRec->CollideType].dwMask);
	if (ptRec->abFlags[0] & gdwBitMasks[4])
	{
		ptMissile->dwFlags0 |= 4;
	}
	else
	{
		ptMissile->dwFlags0 &= ~4;
	}

	ptMissile->dwFlags0 = ptMissile->dwFlags0 & ~(8 | 2) | 32;
}

void __fastcall MissileDestroyUnit(UNIT *ptMissile)
{
	MisStreamFree(ptMissile);
	MissileFreeMissileData(ptMissile);
	ParticleDestroyOnUnit(ptMissile);
	GfxDestroyUnitInfo(ptMissile);
	if (ghAct)
	{
		PathClearIfExists(ptMissile);
		UnitRoomRemoveUnit(ptMissile);
	}

	PathFreePool(NULL, ptMissile->ptPath);
	ptMissile->ptPath = 0;
}

static BOOL __fastcall MissileOnHitIceBreak(UNIT *ptMissile, UNIT *ptTarget)
{
	int nX;
	PATH *hPath;
	if (ptTarget)
	{
		return 0;
	}

	int nMelt = ~0;
	int nAtY = MissileGetClassId(ptMissile);
	switch (nAtY)
	{
		case 272:
			nMelt = 344;
		break;
		case 273:
			nMelt = 345;
			break;
		case 274:
			nMelt = 345;
			break;
		case 417:
			nMelt = 345;
			break;
	}

	nAtY = ClientUnitGetY(ptMissile);

	nX = ClientUnitGetX(ptMissile);

	int nLevel = (int)MissileGetLevel(ptMissile);
	UNIT *ptOwner = MissileSpawnAtPosition(UnitFindReferenced(ptMissile), nMelt, nX, nAtY, MissileGetIndexedByte(ptMissile), nLevel);
	if (ptOwner)
	{
		PATH *hOldPath = ptMissile->ptPath;
		hPath = ptOwner->ptPath;
		PathSetFacingImmediate(hPath, PathGetFacing(hOldPath));
		UnitSetMissileAnimRate(ptOwner, 128);
	}

	return 1;
}

UNIT * __fastcall MissileSpawnFootPrint(UNIT *ptMissile, int nStartFrame)
{
	CMISSILEARGS tArgs;
	UNIT *ptPiece = 0;
	if (ptMissile->ptPath)
	{
		BYTE bFacing;
		bFacing = PathGetFacing(ptMissile->ptPath);
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.hSource = ptMissile;
		tArgs.hSpawnLocation = ptMissile;
		tArgs.dwMissile = 84;
		tArgs.nLevel = 1;
		ptPiece = MissileSpawnFromArgs(&tArgs);
		if (ptPiece)
		{
			ptPiece->nAnimPos = nStartFrame << 8;
			if (ptPiece->ptPath)
			{
				PathSetFacingSmoothed(ptPiece->ptPath, bFacing);
			}

			UnitSetDead(ptPiece);
		}
	}

	return ptPiece;
}

static BOOL __fastcall MissileOnHitHealingBolt(UNIT *ptMissile, UNIT *ptTarget)
{
	if (!ptTarget)
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}
	if (ptOwner->eType != UNIT_PLAYER)
	{
		return 0;
	}
	if (ptTarget->eType != UNIT_MONSTER)
	{
		return 0;
	}

	DWORD dwOwnerId = RosterPetsGetOwnerId(ptTarget->dwId);
	return dwOwnerId == UnitGetId(ptOwner);
}

static void __fastcall MissileUpdateDiabloAppears(UNIT *ptMissile)
{
	int nLeft;

	nLeft = (int)MissileGetRangeLeft(ptMissile);
	if (nLeft == 150)
		ViewStartShake(25, 0, 4000, 0);
	else if (nLeft == 50)
		SoundInstCreateOrReuse(4638, NULL, 0, 0, 0);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHFSpirit(UNIT *ptMissile)
{
	switch ((int)MissileCalcRangeUsed(ptMissile))
	{
	case 8:
		ParticleSetAcceleration(ptMissile, 0, 0, 256, 0);
		UnitSetMissileAnimRate(ptMissile, (int)ptMissile->nAnimRate >> 1);
		break;
	case 35:
		UnitSetMissileAnimRate(ptMissile, ptMissile->nAnimRate * 2);
		break;
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHFFragmentThird(UNIT *ptMissile)
{
	int nClass;
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	int nWait = (int)MissileGetScratchSecond(ptMissile);
	if (!nWait)
	{
		DWORD dwRoll;
		nClass = (int)MissileGetScratchFirst(ptMissile);
		MissileSpawnToObject(nClass, ptMissile, ptOwner);
		dwRoll = ClientSeedRand(&ptMissile->tSeed, 35);
		nWait = dwRoll + 10;
	}

	MissileSetScratchSecond(ptMissile, nWait - 1);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHFFragmentPair(UNIT *ptMissile)
{
	if (UnitFindReferenced(ptMissile))
		ptMissile->nAnimPos = 0;
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitHFFragmentFirst(UNIT *ptMissile, UNIT *ptTarget)
{
	int nToX2;
	CMISSILEARGS tArgs;
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		UNIT *ptPiece;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.hSource = ptOwner;
		tArgs.hSpawnLocation = ptMissile;
		tArgs.dwMissile = 375;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		ptPiece = MissileSpawnFromArgs(&tArgs);
		if (ptPiece)
		{
			nToX2 = (int)MissileGetScratchFirst(ptMissile);
			MissileSetScratchFirst(ptPiece, nToX2);
		}
	}

	return 1;
}

static BOOL __fastcall MissileOnHitHFFragmentSecond(UNIT *ptMissile, UNIT *ptTarget)
{
	UNIT *ptNew;
	MISSILESTXT *ptRec;
	CMISSILEARGS tArgs;
	ptRec = DataTblsGetMissiles(373);

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 32773;
		tArgs.hSource = ptOwner;
		tArgs.dwMissile = 376;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.nVelocity = 0;
		tArgs.nRange = (int)ptRec->nRange;
		int nAcross = ClientUnitGetX(ptMissile);

		tArgs.nX = nAcross;
		int nDown = ClientUnitGetY(ptMissile);

		tArgs.nY = nDown;
		ptNew = MissileSpawnFromArgs(&tArgs);
		if (ptNew)
		{
			MissileSetScratchFirst(ptNew, MissileGetScratchFirst(ptMissile));
			MissileSetScratchSecond(ptNew, ClientSeedRand(&ptMissile->tSeed, 35) + 10);
		}
	}
	return TRUE;
}

static void __fastcall MissileUpdateHFControl(UNIT *ptMissile)
{
	int dwId = (int)MissileGetScratchFirst(ptMissile);
	int nUsed = (int)MissileCalcRangeUsed(ptMissile);
	UNIT *ptObject = UnitGetFromId(dwId, UNIT_OBJECT);
	if (!ptObject)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	if (nUsed == 10)
	{
		MissileSpawnHandRing(ptMissile, dwId);
		ViewStartShake(4, 80, 80, 400);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateIzualControl(UNIT *ptMissile)
{
	UNIT *ptPiece;
	MISSILESTXT *ptRec;
	int nLeft = (int)MissileGetRangeLeft(ptMissile);
	ptRec = DataTblsGetMissiles(379);

	MissileSpawnRandomNear(10, 380, ptMissile);
	if (nLeft < (int)ptRec->nRange - ptRec->Param[0] && nLeft > (int)ptRec->nRange - ptRec->Param[1])
	{
		UNIT *ptOwner = UnitFindReferenced(ptMissile);
		D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
		if (ptOwner)
		{
			int nToX2 = ClientUnitGetX(ptOwner) + MissileRollSpread(ptSeed, 5);
			int nToY2 = ClientUnitGetY(ptOwner) + MissileRollSpread(ptSeed, 5);
			CMISSILEARGS tArgs;
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwFlags = 32;
			tArgs.hSource = ptOwner;
			tArgs.hSpawnLocation = ptMissile;
			tArgs.nDX = nToX2;
			tArgs.nDY = nToY2;
			tArgs.nSkill = MissileGetIndexedByte(ptMissile);
			tArgs.nLevel = (int)MissileGetLevel(ptMissile);
			tArgs.dwMissile = 382;
			ptPiece = MissileSpawnFromArgs(&tArgs);
			if (ptPiece)
			{
				int nRoll = ClientSeedRand(ptSeed, 3);
				nRoll += 3;
				ParticleSetAcceleration(ptPiece, 0, 0, -nRoll, 1);
				ParticleSetFall(ptPiece, 0, 15);
				ParticleSetNoStepLimit(ptPiece);
			}
		}
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHoradricStaff(UNIT *ptMissile)
{
	static const MISSILESPOT sgatStaffPieces[7] =
	{
	{
			3,
			-2,
			4
	},
	{
			1,
			-3,
			58
	},
	{
			3,
			1,
			13
	},
	{
			-2,
			-3,
			49
	},
	{
			1,
			3,
			22
	},
	{
			-3,
			0,
			40
	},
	{
			-2,
			2,
			31
	}
	};

	CMISSILEARGS tArgs;
	UNIT *ptNew;
	int nLeft = (int)MissileGetRangeLeft(ptMissile);
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (nLeft == 150)
		ViewStartShake(25, 0, 4000, 0);

	for (int i = 0; i < (int)arrsize(sgatStaffPieces); i++)
	{
		const MISSILESPOT* ptSpread = &sgatStaffPieces[i];
		int nAge = 325 - 25 * i;
		if (nLeft > nAge)
			break;

		if (nLeft == nAge)
		{
			int nY = ClientUnitGetY(ptMissile);
			int nX = ClientUnitGetX(ptMissile);
			int nLevel = (int)MissileGetLevel(ptMissile);
			int nSkill = MissileGetIndexedByte(ptMissile);
			if (ptOwner)
			{
				memset(&tArgs, 0, sizeof(tArgs));
				tArgs.dwFlags = 1;
				tArgs.hSource = ptOwner;
				tArgs.nX = ptSpread->nDX + nX;
				tArgs.nY = ptSpread->nDY + nY;
				tArgs.nSkill = nSkill;
				tArgs.nLevel = nLevel;
				tArgs.dwMissile = 340;
				ptNew = MissileSpawnFromArgs(&tArgs);
				if (ptNew)
				{
					PathSetFacingImmediate(ptNew->ptPath, ptSpread->nDirection);
					MissileSetRange(ptNew, nLeft);
					MissileSetRangeLeft(ptNew, nLeft);
				}
			}
		}
	}
	if (nLeft < 165 && nLeft % 2 == 0)
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 33;
		tArgs.hSource = ptOwner;
		tArgs.nX = ClientUnitGetX(ptMissile);
		tArgs.nY = ClientUnitGetY(ptMissile);
		tArgs.nDX = ClientUnitGetX(ptMissile) - 13;
		tArgs.nDY = ClientUnitGetY(ptMissile) + 3;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.dwMissile = 339;
		ptNew = MissileSpawnFromArgs(&tArgs);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, 0, 0, 70);
			ParticleSetSpeed(ptNew, 0, 0, -1, 1);
			PATH *hPath = ptNew->ptPath;
			PathSetFacingImmediate(hPath, 21);
			PathSetFacingFree(hPath, 0);
		}
	}

	if (nLeft < 150)
	{
		int nPuffX = ClientUnitGetX(ptMissile) - 13;
		int nPuffY = ClientUnitGetY(ptMissile) + 3;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 33;
		tArgs.hSource = ptOwner;
		tArgs.nX = nPuffX;
		tArgs.nY = nPuffY;
		D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
		DWORD dwRollX = ClientSeedNext(ptSeed);
		tArgs.nDX = nPuffX + (int)(dwRollX % 5) + 1;
		DWORD dwRollY = ClientSeedNext(ptSeed);
		tArgs.nDY = nPuffY + (int)(dwRollY % 10) - 5;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.dwMissile = 150;
		ptNew = MissileSpawnFromArgs(&tArgs);
		if (ptNew)
			UnitSetMissileAnimRate(ptNew, 64);
	}

	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitRadamentHandOfGod(UNIT *ptMissile, UNIT *ptTarget)
{
	UNIT *ptPiece;
	CMISSILEARGS tArgs;
	int nAtY;
	int nAtX;
	DWORD dwRoll;
	if (ptTarget)
	{
		return 0;
	}

	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	SeedSet(ptSeed, (int)MissileGetScratchSecond(ptMissile));
	int nPieces = (int)MissileGetScratchFirst(ptMissile);
	nAtX = ClientUnitGetX(ptMissile);

	nAtY = ClientUnitGetY(ptMissile);

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 33;
	tArgs.hSource = UnitFindReferenced(ptMissile);
	tArgs.nX = nAtX;
	tArgs.nY = nAtY;
	tArgs.dwMissile = 349;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	for (int nIndex = 0; nIndex < nPieces; nIndex++)
	{
		int nRolledX;
		dwRoll = ClientSeedRand(ptSeed, 20);
		nRolledX = (int)dwRoll - 10 + nAtX;
		dwRoll = ClientSeedRand(ptSeed, 20);
		tArgs.nDX = nRolledX;
		tArgs.nDY = dwRoll - 10 + nAtY;
		if (tArgs.nDX == nAtX && tArgs.nDY == nAtY)
		{
			nIndex--;
		}
		else
		{
			ptPiece = MissileSpawnFromArgs(&tArgs);
			if (ptPiece)
			{
				SkillsSorOnMissileMadeSetPath(ptPiece, tArgs.nDX);
			}
		}
	}

	return 1;
}

static const MISSILERATE sgatSunRates[6] =
{
	{ 300, 25, 1 },
	{ 250, 10, 3 },
	{ 100, 8, 4 },
	{ 75, 6, 4 },
	{ 30, 4, 3 },
	{ 0, 100, 0 },
};

static void __fastcall MissileUpdateRadamentDeath(UNIT *ptMissile)
{
	int nSkill;
	UNIT *ptOwner;
	CMISSILEARGS tArgs;
	int nAtY;
	int nAtX;
	int nLeft = (int)MissileGetRangeLeft(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	int iSpot = 0;
	for (iSpot = 0; iSpot < (int)arrsize(sgatSunRates) - 1; ++iSpot)
	{
		if (nLeft > (int)(DWORD)sgatSunRates[iSpot].nAbove)
		{
			break;
		}
	}

	if (!(nLeft % sgatSunRates[iSpot].nEvery))
	{
		int nLevel;
		nAtY = ClientUnitGetY(ptMissile);

		nAtX = ClientUnitGetX(ptMissile);

		nLevel = (int)MissileGetLevel(ptMissile);
		nSkill = MissileGetIndexedByte(ptMissile);
		if (ptOwner)
		{
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwFlags = 1;
			tArgs.hSource = ptOwner;
			tArgs.nX = nAtX;
			tArgs.nY = nAtY;
			tArgs.nSkill = nSkill;
			tArgs.nLevel = nLevel;
			tArgs.dwMissile = 348;
			ptOwner = MissileSpawnFromArgs(&tArgs);
			if (ptOwner)
			{
				MissileSetScratchFirst(ptOwner, sgatSunRates[iSpot].nValue);
				MissileSetScratchSecond(ptOwner, nLeft);
			}
		}
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateTaintedSunControl(UNIT *ptMissile)
{
	static const int sanFlashRates[15] =
	{
		350, 10, 1, 300, 5, 1, 200, 4, 1, 175, 3, 1, 0, 100, 0
	};

	int nLeft = (int)MissileGetRangeLeft(ptMissile);
	int iSpot;
	for (iSpot = 0; iSpot < 4; ++iSpot)
	{
		if (nLeft > sanFlashRates[iSpot * 3])
		{
			break;
		}
	}

	if (nLeft % sanFlashRates[iSpot * 3 + 1] == 0)
	{
		int nAtX = ClientUnitGetX(ptMissile);
		int nAtY = ClientUnitGetY(ptMissile);

		CMISSILEARGS tArgs;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 1;
		tArgs.hSource = UnitFindReferenced(ptMissile);
		tArgs.dwMissile = 351;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		for (int nPieces = 0; nPieces < sanFlashRates[iSpot * 3 + 2]; ++nPieces)
		{
			D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
			DWORD dwRoll = ClientSeedRand(ptSeed, 10);
			int nRollX = dwRoll - 5;
			if ((ClientAbs(nRollX)) < 2)
			{
				nRollX = 5;
			}

			dwRoll = ClientSeedRand(ptSeed, 10);
			int nRollY = dwRoll - 5;
			if ((ClientAbs(nRollY)) < 2)
			{
				nRollY = 5;
			}

			tArgs.nX = nAtX + 2 * nRollX;
			tArgs.nY = nAtY + 2 * nRollY;
			UNIT *ptNew = MissileSpawnFromArgs(&tArgs);
			if (ptNew)
			{
				MissileSetScratchFirst(ptNew, UnitGetId(ptMissile));
			}
		}
	}

	if (nLeft < 25)
	{
		MissileSetScratchFirst(ptMissile, 3);
	}
	else if (nLeft < 75)
	{
		MissileSetScratchFirst(ptMissile, 2);
	}

	if (nLeft <= 1)
	{
		UNIT *ptObject = UnitGetFromId((int)MissileGetScratchSecond(ptMissile), UNIT_OBJECT);
		if (ptObject)
		{
			GfxUnitAddOverlay(ptObject, 182, 3, 0, 0, 0, 0, 0);
			if (!ptObject->field_84)
			{
				ptObject->field_84 = (DWORD)DLightMapCreateLight(ptObject, 2, 60, 255, 255, 255, 255);
			}
		}
	}

	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitTaintedSunFlash(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tArgs;
	if (ptTarget)
	{
		return 0;
	}

	int dwId = (int)MissileGetScratchFirst(ptMissile);
	UNIT *ptBall = UnitGetFromClientId(dwId, UNIT_MISSILE);
	if (ptBall)
	{
		UNIT *ptNew;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 40993;
		tArgs.hSource = UnitFindReferenced(ptMissile);
		tArgs.dwMissile = 352;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.nRange = (int)MissileGetRangeLeft(ptBall);
		int nAcross = ClientUnitGetX(ptMissile);

		tArgs.nX = nAcross;
		int nDown = ClientUnitGetY(ptMissile);

		tArgs.nY = nDown;
		int nHereX = ClientUnitGetX(ptBall);

		tArgs.nDX = nHereX;
		int nHereY = ClientUnitGetY(ptBall);

		tArgs.nDY = nHereY;
		ptNew = MissileSpawnFromArgs(&tArgs);
		if (ptNew)
		{
			MissileSetScratchFirst(ptNew, UnitGetId(ptBall));
		}
		return 1;
	}

	return TRUE;
}

static void __fastcall MissileUpdateTaintedSunBall(UNIT *ptMissile)
{
	int nState = (int)MissileGetScratchSecond(ptMissile);
	PATH *hPath = ptMissile->ptPath;
	if (!hPath)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	UNIT *ptPartner = UnitGetFromClientId((int)MissileGetScratchFirst(ptMissile), UNIT_MISSILE);
	if (!ptPartner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	int nPhase = (int)MissileGetScratchFirst(ptPartner);
	int nDistance = (int)UnitGetProximityMetric(ptMissile, ptPartner);
	int nNearest = ClientSeedRand(&ptMissile->tSeed, 5);
	if (nNearest <= 1)
		nNearest = 1;
	if (nState != nPhase && nPhase > 1)
	{
		MissileSetScratchSecond(ptMissile, nPhase);
		switch (nPhase)
		{
			case 4:
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, 20, 1);
				ParticleSetEnd(ptMissile, 0, 0, 400, 0);
				ParticleSetEndFromBelow(ptMissile, 1);
				PathCompute(hPath, ptMissile, 0);
				break;
			case 3:
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, -6, 1);
				ParticleSetEnd(ptMissile, 0, 0, ClientSeedRand((D2SEED *)&ptMissile->tSeed, 40), 0);
				ParticleSetEndFromBelow(ptMissile, 0);
				PathCompute(hPath, ptMissile, 0);
				break;
			case 2:
				PathSetVelocity(hPath, 0, D2_THIS_FILE, 6004);
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, 6, 1);
				ParticleSetEnd(ptMissile, 0, 0, ClientSeedRand((D2SEED *)&ptMissile->tSeed, 40) + 170, 0);
				ParticleSetEndFromBelow(ptMissile, 1);
				PathSetTargetCoord(hPath, ClientUnitGetX(ptPartner), ClientUnitGetY(ptPartner));
				PathSetVelocity(hPath, 768, D2_THIS_FILE, 6012);
				PathCompute(hPath, ptMissile, 0);
				break;
		}
	}
	else if (nDistance < nNearest && !nState)
	{
		MissileSetScratchSecond(ptMissile, 1);
		ParticleSetResumed(ptMissile);
		ParticleSetSpeed(ptMissile, 0, 0, 1, 1);
	}
	else if (nState == 1)
	{
		int nDeltaX = ClientUnitGetX(ptMissile) - ClientUnitGetX(ptPartner);
		int nDeltaY = ClientUnitGetY(ptMissile) - ClientUnitGetY(ptPartner);
		if (nDeltaX || nDeltaY)
		{
			PathSetTargetCoord(hPath, ClientUnitGetX(ptMissile) - nDeltaY, ClientUnitGetY(ptMissile) + nDeltaX);
			PathSetVelocity(hPath, 2560, D2_THIS_FILE, 6046);
			PathCompute(hPath, ptMissile, 0);
		}
	}
	else if (nState == 3)
	{
		PathSetTargetCoord(hPath, ClientUnitGetX(ptPartner), ClientUnitGetY(ptPartner));
		PathSetVelocity(hPath, 512, D2_THIS_FILE, 6055);
		PathCompute(hPath, ptMissile, 0);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateQueenDeathCenter(UNIT *ptMissile)
{
	CMISSILEARGS tArgs;
	DWORD nLeft = (int)MissileGetRangeLeft(ptMissile);
	bool fNow = !((int)nLeft % 4);
	if (fNow)
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 9505;
		tArgs.hSource = UnitFindReferenced(ptMissile);
		tArgs.dwMissile = 354;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		int nAtX = ClientUnitGetX(ptMissile);
		tArgs.nX = nAtX;
		tArgs.nY = ClientUnitGetY(ptMissile);
		tArgs.nDX = tArgs.nX - ClientSeedNext(&ptMissile->tSeed) % 12;
		tArgs.nDY = ClientSeedNext(&ptMissile->tSeed) % 13 - 6 + tArgs.nY;
		MissileSpawnFromArgs(&tArgs);
	}

	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitQueenDeathGlob(UNIT *ptMissile, UNIT *ptTarget)
{
	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	if ((int)ClientSeedRand(ptSeed, 2) > 0)
	{
		return 1;
	}

	int nMissile = UnitGetClass(ptMissile) + ClientSeedRand(ptSeed, 2) + 1;
	UNIT *ptSub = MissileSpawnTowardsPosition(ptMissile, nMissile, 0, 0, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
	if (ptSub)
	{
		PATH *ptPath = ptMissile->ptPath;
		PATH *hPath = ptSub->ptPath;
		PathSetFacingImmediate(hPath, PathGetFacing(ptPath));
		PathSetFacingFree(hPath, 0);
	}

	return 1;
}

static void __fastcall MissileUpdateDurielDeathControl(UNIT *ptMissile)
{
	static const MISSILERATE sgatDurielRates[5] =
	{
	{
			350,
			3,
			5
	},
	{
			300,
			2,
			3
	},
	{
			200,
			3,
			2
	},
	{
			175,
			5,
			1
	},
	{
			0,
			100,
			5
	}
	};

	int nLeft = (int)MissileGetRangeLeft(ptMissile);
	if (nLeft == 325)
	{
		ViewStartShake(20, 0, 6000, 0);
	}

	int iSpot = 0;
	while (iSpot < (int)arrsize(sgatDurielRates) - 1 && nLeft <= (int)sgatDurielRates[iSpot].nAbove)
	{
		++iSpot;
	}

	int nAtX = ClientUnitGetX(ptMissile);
	int nAtY = ClientUnitGetY(ptMissile);
	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (!(nLeft % sgatDurielRates[iSpot].nEvery))
	{
		CMISSILEARGS tArgs;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 8193;
		tArgs.hSource = UnitFindReferenced(ptMissile);
		tArgs.dwMissile = 42;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		int nRollX = ClientSeedRand(ptSeed, 40);
		int nRollY = ClientSeedRand(ptSeed, 40);
		tArgs.nX = nRollX - 20 + nAtX;
		tArgs.nY = nRollY - 20 + nAtY;
		MissileSpawnFromArgs(&tArgs);
	}
	if (!(nLeft % sgatDurielRates[iSpot].nValue))
	{
		CMISSILEARGS tArgs;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 8193;
		tArgs.hSource = UnitFindReferenced(ptMissile);
		tArgs.dwMissile = 364;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		int nRollX = ClientSeedRand(ptSeed, 40);
		int nRollY = ClientSeedRand(ptSeed, 40);
		tArgs.nX = nRollX - 20 + nAtX;
		tArgs.nY = nRollY - 20 + nAtY;
		UNIT *ptRock = MissileSpawnFromArgs(&tArgs);
		if (ptRock)
		{
			ParticleSetPlace(ptRock, 0, 0, 150);
			ParticleSetSpeed(ptRock, 0, 0, -10, 1);
			MissileSetRange(ptRock, 15);
			MissileSetRangeLeft(ptRock, 15);
			MissileSetAnimRate(ptRock, 128);
		}
	}

	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitDurielDeathRock(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
	{
		return 0;
	}

	int nLevel = (int)MissileGetLevel(ptMissile);
	SkillsSpawnMissilesAroundAim(ptMissile, 365, 3, 6, MissileGetIndexedByte(ptMissile), nLevel);
	nLevel = (int)MissileGetLevel(ptMissile);
	MissileSpawnTowardsPosition(ptMissile, 366, 0, 0, MissileGetIndexedByte(ptMissile), nLevel);
	return 1;
}

static void __fastcall MissileUpdateSpawnNextByParam(UNIT *ptMissile)
{
	int nUsed;
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	int nWait = (int)MissileGetScratchFirst(ptMissile);
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	if (!nWait)
	{
		if (ClientSeedRand(&ptMissile->tSeed, 2))
		{
			MissileSpawnShenkCatapult(ptOwner, ptMissile, 416);
		}
		else
		{
			MissileSpawnShenkCatapult(ptOwner, ptMissile, 422);
		}

		nUsed = (int)MissileCalcRangeUsed(ptMissile);
		nWait = MissileGetSpiritInterval(nUsed);
	}

	MissileSetScratchFirst(ptMissile, nWait - 1);
	MissileUpdateDefault(ptMissile);
}

#define SHENK_CATAPULT_FRAMES 25

void __fastcall MissileSpawnShenkCatapult(UNIT *ptMissile, UNIT *ptOther, int nMissile)
{

	CMISSILEARGS tArgs;
	int nDX = 0;
	int nDY = 0;
	MonsterGetTypeDirection(ptMissile, &nDX, &nDY);
#line 6224
	D2ASSERT(nDX || nDY);

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptMissile;
	tArgs.dwMissile = nMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptOther);
	tArgs.nLevel = (int)MissileGetLevel(ptOther);
	int nAtX = ClientUnitGetX(ptOther);
	tArgs.nX = ClientSeedNext(&ptOther->tSeed) % 20 - 10 + nAtX;
	int nAtY = ClientUnitGetY(ptOther);
	tArgs.nY = ClientSeedNext(&ptOther->tSeed) % 20 - 10 + nAtY;
	UNIT *ptNew = MissileSpawnFromArgs(&tArgs);
	if (!ptNew)
	{
		return;
	}
	MISSILESTXT *ptStats = DataTblsGetMissiles(nMissile);
#line 6241
	D2ASSERT(SHENK_CATAPULT_FRAMES == ptStats->nRange);

	int nBackX = nDX * -25;
	int nBackY = nDY * -25;
	int nShiftX = nDX;
	int nScreenY = nDY;
	DungeonCalcSubtileToScreen(&nBackX, &nBackY);
	DungeonCalcSubtileToScreen(&nShiftX, &nScreenY);
	ParticleSetPlace(ptNew, nBackX, nBackY, 400);
	ParticleSetSpeed(ptNew, nShiftX, nScreenY, -16, 1);
	ParticleUpdate(ptNew);
}

static void __fastcall MissileUpdateNihlathakDeath(UNIT *ptMissile)
{
	int nAtX;
	int nLevel;
	int nHoleY;
	int nHoleX;
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	int nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	{
		int nAtY;
		MissileSpawnSideSpark(ptOwner, ptMissile);
		MissileSpawnSideSpark(ptOwner, ptMissile);
		if (nUsed > 60 && nUsed % 20 == 0)
		{
			MissileSpawnBaalSpirit(ptOwner, ptMissile);
		}
		if (nUsed == 25)
		{
			nAtY = ClientUnitGetY(ptMissile);

			nAtX = ClientUnitGetX(ptMissile);

			nLevel = (int)MissileGetLevel(ptMissile);
			MissileSpawnAtPosition(ptOwner, 618, nAtX + 2, nAtY + 2, MissileGetIndexedByte(ptMissile), nLevel);
			nHoleY = ClientUnitGetY(ptMissile);

			nHoleX = ClientUnitGetX(ptMissile);

			nUsed = (int)MissileGetLevel(ptMissile);
			MissileSpawnAtPosition(ptOwner, 617, nHoleX + 2, nHoleY + 2, MissileGetIndexedByte(ptMissile), nUsed);
		}
	}

	MissileUpdateDefault(ptMissile);
}

void __fastcall MissileSpawnSideSpark(UNIT *ptMissile, UNIT *ptOther)
{
	int anShiftX[4] = { 1, 0, -1, 0 };
	int anShiftY[4] = { 0, 1, 0, -1 };
	int nDepth = ClientSeedRand(UnitReadSeed(ptOther), 125);
	int nDirection = ClientSeedRand(UnitReadSeed(ptOther), 4);
	int nAtX = ClientUnitGetX(ptOther);
	int nAtY = ClientUnitGetY(ptOther);
	int nSpawnX = nAtX + anShiftX[nDirection];
	int nSpawnY = nAtY + anShiftY[nDirection];
	int nDeltaX = nSpawnX - nAtX;
	int nDeltaY = nSpawnY - nAtY;
	int nKind;
	switch (ClientSeedRand(UnitReadSeed(ptOther), 30))
	{
		case 0:
			nKind = 608;
			break;
		case 1:
			nKind = 609;
			break;
		case 2:
			nKind = 610;
			break;
		case 3:
			nKind = 611;
			break;
		default:
			nKind = 607;
	}

	CMISSILEARGS tArgs;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 3;
	tArgs.hSource = ptMissile;
	tArgs.dwMissile = nKind;
	tArgs.nX = nSpawnX;
	tArgs.nY = nSpawnY;
	tArgs.nSkill = MissileGetIndexedByte(ptOther);
	tArgs.nLevel = (int)MissileGetLevel(ptOther);
	tArgs.nDX = nDeltaY;
	tArgs.nDY = -nDeltaX;
	UNIT *ptNew = MissileSpawnFromArgs(&tArgs);
	if (!ptNew)
	{
		return;
	}

	ParticleSetPlace(ptNew, 0, 0, nDepth);
	MissileSetScratchFirst(ptNew, ClientUnitGetX(ptOther));
	MissileSetScratchSecond(ptNew, ClientUnitGetY(ptOther));
}

static void __fastcall MissileUpdateCircleAround(UNIT *ptMissile)
{
	PATH *hPath;
	int nX;
	int nY;
	int nDX;
	int nDY;

	hPath = ptMissile->ptPath;
	nX = (int)ClientUnitGetX(ptMissile);
	nY = (int)ClientUnitGetY(ptMissile);
	nDX = nX - (int)MissileGetScratchFirst(ptMissile);
	nDY = nY - (int)MissileGetScratchSecond(ptMissile);
	PathSetTargetCoord(hPath, nX + nDY, nY - nDX);
	PathCompute(hPath, ptMissile, 0);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBaalDeath(UNIT *ptMissile)
{
	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
static const MISSILERATE sgatBaalRates[5] =
{
	{
			420,
			64,
			0
	},
	{
			435,
			20,
			1
	},
	{
			470,
			8,
			1
	},
	{
			270,
			5,
			1
	},
	{
			0,
			64,
			0
	}
	};

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner == NULL)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	int nLeft = (int)MissileGetRangeLeft(ptMissile);
	int iSpawn = 0;
	while (iSpawn < 4 && nLeft <= sgatBaalRates[iSpawn].nAbove)
	{
		++iSpawn;
	}

	if (nLeft % sgatBaalRates[iSpawn].nEvery == 0 && sgatBaalRates[iSpawn].nValue)
	{
		int nMissile = ClientSeedRand(ptSeed, 1) + 626;
		CMISSILEARGS tArgs;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 2;
		tArgs.hSource = ptOwner;
		tArgs.hSpawnLocation = ptMissile;
		tArgs.nDX = ClientSeedRand(ptSeed, 40) - 20;
		tArgs.nDY = ClientSeedRand(ptSeed, 40) - 20;
		tArgs.dwMissile = nMissile;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		UNIT *ptMade = MissileSpawnFromArgs(&tArgs);
		if (ptMade != NULL)	/* FIT: inline size: calls in it */
		{
			MissileSetScratchFirst(ptMade, UnitGetId(ptMissile));
		}
	}

	if (nLeft < 210)
	{
		MissileSetScratchFirst(ptMissile, 2);
	}
	else
	{
		MissileSetScratchFirst(ptMissile, 1);
	}

	switch (nLeft)
	{
		case 450:
		{
			int nY = ClientUnitGetY(ptMissile);
			int nX = ClientUnitGetX(ptMissile);
			MissileSpawnAtPosition(ptOwner, 631, nX + 1, nY + 1, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
			break;
		}
		case 425:
		{
			int nY = ClientUnitGetY(ptMissile);
			int nX = ClientUnitGetX(ptMissile);
			MissileSpawnAtPosition(ptOwner, 632, nX, nY, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
			break;
		}
		case 375:
		{
			int nY = ClientUnitGetY(ptMissile);
			int nX = ClientUnitGetX(ptMissile);
			MissileSpawnAtPosition(ptOwner, 633, nX, nY, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
			break;
		}
		case 325:
		{
			MissileSpawnAtPosition(ptOwner, 634, ClientUnitGetX(ptMissile), ClientUnitGetY(ptMissile), MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
			break;
		}
	}

	if ((int)MissileGetScratchSecond(ptMissile))
	{
		UNIT *ptAngel = UnitFindsTestUnitNearRoom(UnitGetPathRoom(ptMissile), UNIT_MONSTER, 521);
		if (ptAngel != NULL)	/* FIT: inline size: calls in it */
		{
			int nX = ClientSeedRand(&ptMissile->tSeed, 10) - 5;
			int nY = ClientSeedRand(&ptMissile->tSeed, 10) - 5;
			int nAtX = ClientUnitGetX(ptAngel) + nX;
			int nAtY = ClientUnitGetY(ptAngel) + nY;
			MissileSpawnStone(ptMissile, nAtX, nAtY);
		}
	}

	MissileUpdateDefault(ptMissile);
}

extern const int gcnMissileBaalRates = 5;

void __fastcall MissileSpawnStone(UNIT *ptMissile, int nAtX, int nAtY)
{
	CMISSILEARGS tArgs;
	int dwMask = 1;
	int nWidth = 3;
	int nX = nAtX;
	int nY = nAtY;
	int dwBlocked = CollisnTestSize(UnitGetPathRoom(ptMissile), nX, nY, nWidth, dwMask);
	if (dwBlocked != 0)
	{
		return;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 8193;
	tArgs.hSource = UnitFindReferenced(ptMissile);
	DWORD dwRoll = ClientSeedNext(&ptMissile->tSeed);
	tArgs.dwMissile = dwRoll % 3 + 635;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.nX = nAtX;
	tArgs.nY = nAtY;
	UNIT *ptNew = MissileSpawnFromArgs(&tArgs);
	if (!ptNew)
	{
		return;
	}

	ParticleSetPlace(ptNew, 0, 0, 250);
	ParticleSetSpeed(ptNew, 0, 0, -10, 1);
	MissileSetRange(ptNew, 25);
	MissileSetRangeLeft(ptNew, 25);
	MissileSetAnimRate(ptNew, 128);
}

static __inline void MissileFlipBySide(UNIT *ptUnit, int *pnX, int *pnY)
{
	if (UnitGetId(ptUnit) & 2)
	{
		*pnX = -*pnX;
		*pnY = -*pnY;
	}
}

static void __fastcall MissileUpdateBaalSpirit(UNIT *ptMissile)
{
	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	int nState = (int)MissileGetScratchSecond(ptMissile);
	PATH *hPath = ptMissile->ptPath;
	if (!hPath)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	UNIT *ptPartner2 = UnitGetFromClientId((int)MissileGetScratchFirst(ptMissile), UNIT_MISSILE);
	if (!ptPartner2)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	int dwPartnerId = (int)MissileGetScratchFirst(ptPartner2);
	if (nState != dwPartnerId && dwPartnerId >= 2 && !ClientSeedRand(ptSeed, 25))
	{
		MissileSetScratchSecond(ptMissile, dwPartnerId);
		switch (dwPartnerId)
		{
			case 2:
				PathSetVelocity(hPath, 3840, D2_THIS_FILE, 6619);
				PathSetTargetCoord(hPath, 15135, 5900);
				PathCompute(hPath, ptMissile, 0);
				break;
		}
	}
	else if (nState == 0)
	{
		if (!ClientSeedRand(ptSeed, 10))
		{
			MissileSetScratchSecond(ptMissile, 1);
			ParticleSetResumed(ptMissile);
			PathSetVelocity(hPath, 3840, D2_THIS_FILE, 6630);
			if (ClientSeedRand(ptSeed, 2))
			{
				ParticleSetSpeed(ptMissile, 0, 0, 1, 1);
			}
		}
	}
	else if (nState == 1)
	{
		int nDeltaX = ClientUnitGetX(ptMissile) - ClientUnitGetX(ptPartner2);
		int nDeltaY = ClientUnitGetY(ptMissile) - ClientUnitGetY(ptPartner2);
		MissileFlipBySide(ptMissile, &nDeltaX, &nDeltaY);
		if (nDeltaX || nDeltaY)
		{
			PathSetTargetCoord(hPath, ClientUnitGetX(ptMissile) - nDeltaY, ClientUnitGetY(ptMissile) + nDeltaX);
			PathCompute(hPath, ptMissile, 0);
		}
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateQuakeShake(UNIT *ptMissile)
{
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	BOOL fWorldstone = 0;
	int nLevelId = 0;
	if (ptOwner)
	{
		nLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(ptOwner));
	}
	switch (nLevelId)
	{
		case 131:
		case 132:
			fWorldstone = 1;
			break;
	}
	if (!ptOwner || !fWorldstone)
	{
		MissileRemove(ptMissile);
		return;
	}

	StepRideHorse(ptMissile, ptOwner);
	UnitStepAnimPos(ptMissile);
	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (!(int)MissileGetScratchFirst(ptMissile) || !(ClientSeedRand(ptSeed, 64)))
	{
		ViewStartShake(6, 2000, 3000, 2000);
		MissileSetScratchFirst(ptMissile, 1);
	}
	if (!ClientSeedRand(ptSeed, 10))
	{
		DWORD nRollX = ClientSeedRand(ptSeed, 60);
		DWORD nRollY = ClientSeedRand(ptSeed, 60);
		int nX = ClientUnitGetX(ptMissile) + nRollX - 30;
		int nY = ClientUnitGetY(ptMissile) + nRollY - 30;
		MissileSpawnStone(ptMissile, nX, nY);
	}
}

static void __fastcall MissileUpdateStoneChip(UNIT *ptMissile)
{
	int nLowest = -(int)MissileGetScratchFirst(ptMissile);
	int nHighest = (int)MissileGetScratchSecond(ptMissile);
	int nHeightNow = ParticleGetUpWhole(ptMissile);
	if (nHeightNow >= nLowest && nHeightNow <= nHighest)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}

	MissileRemove(ptMissile);
}

int MissileRollFrames(D2SEED *ptSeed, int nFrames)	/* FIT: external and not inline, so that an uncalled copy is there; chosen for the fold order, no witness in 1.10 */
{
	return nFrames - ClientSeedRand(ptSeed, nFrames / 2);
}

static int __fastcall MissileOnHitColdBall(UNIT *ptMissile, UNIT *ptTarget)
{
	D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
	int anShiftX[] = { 0, 1, 1, 1, 0, -1, -1, -1 };
	int anShiftY[] = { 1, 1, 0, -1, -1, -1, 0, 1 };

	int nAtX = ClientUnitGetX(ptMissile);
	int nAtY = ClientUnitGetY(ptMissile);
	MissileSpawnTowardsPosition(ptMissile, 88, 0, 0, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
	for (int i = 0; i < 8; ++i)
	{
		int nToX2 = anShiftX[i] + nAtX;
		int nToY2 = anShiftY[i] + nAtY;
		UNIT *ptSub = MissileSpawnTowardsPosition(ptMissile, 89, 0, 0, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
		if (ptSub)
		{
			PathTurnToSquare(ptSub->ptPath, nToX2, nToY2, 0);
		}

		UNIT *ptNext = MissileSpawnTowardsPosition(ptMissile, 417, nToX2, nToY2, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
		if (ptNext)
		{
			int nFrames = (int)MissileGetRange(ptNext);
			nFrames = MissileRollFrames(ptSeed, nFrames);
			MissileSetRange(ptNext, nFrames);
			PATH *hPath = ptNext->ptPath;
			PathSetVelocity(hPath, ClientSeedRand(ptSeed, PathGetVelocity(hPath)), D2_THIS_FILE, 6763);
			ParticleSetFall(ptNext, 30, nFrames);
		}
	}

	return 1;
}

static void __fastcall MissileUpdateAnyaSteam(UNIT *ptMissile)
{
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	int nFrame = (int)MissileCalcRangeUsed(ptMissile);
	int nAtX = ClientUnitGetX(ptMissile);
	int nAtY = ClientUnitGetY(ptMissile);
	if (nFrame < 110)
	{
		int nCount;
		if (!nFrame)
		{
			MissileSpawnAtPosition(ptOwner, 532, nAtX, nAtY, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
		}
		if (nFrame < 50)
		{
			nCount = 8;
		}
		else
		{
			nCount = nFrame < 80 ? 5 : 1;
		}

		for (int i = 0; i < nCount; ++i)
		{
			UNIT *ptNew = MissileSpawnAtPosition(ptOwner, 597, nAtX + 2, nAtY + 2, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
			if (ptNew)
			{
				int nA = 50 - ClientSeedRand(&ptMissile->tSeed, 100);
				int nB = 50 - ClientSeedRand(&ptMissile->tSeed, 100);
				int nC = ClientSeedRand(&ptMissile->tSeed, 8);
				ParticleSetPlace(ptNew, nA, nB, 0);
				ParticleSetSpeed(ptNew, 0, 0, nC + 2, 1);
			}
		}
	}

	if (nFrame == 5)
	{
		ViewStartShake(3, 600, 4000, 3000);
	}

	if (nFrame < 200 && !(nFrame % 7))
	{
		MissileSpawnSteam(ptOwner, ptMissile, nAtX, nAtY);
	}

	MissileUpdateDefault(ptMissile);
}

void __fastcall MissileSpawnSteam(UNIT *ptMissile, UNIT *ptSpawn, int nX, int nY)
{
	CMISSILEARGS tArgs;
	BOOL fSearch = TRUE;
	int nTry = 0;
	if (!ptSpawn || !ptMissile)
		return;

	GAMEROOM *hRoom = UnitGetPathRoom(ptSpawn);
	if (!hRoom)
		return;

	do
	{
		if (nTry >= 4)
		{
			if (fSearch)
				return;

			break;
		}

		int nDX = 17 - ClientSeedNext(&ptSpawn->tSeed) % 34;
		int nDY = 17 - ClientSeedNext(&ptSpawn->tSeed) % 34;
		if (nDX < -1 || nDX > 1 || nDY < -1)
		{
			int nNewY = nDY + nY;
			int nNewX = nDX + nX;
			if (CollisnTestPoint(hRoom, nNewX, nNewY, 4) == 0)
			{
				nX = nNewX;
				nY = nNewY;
				fSearch = FALSE;
			}
		}

		nTry++;
	} while (fSearch);

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptSpawn);
	tArgs.nLevel = (int)MissileGetLevel(ptSpawn);
	tArgs.dwMissile = 615;
	tArgs.nX = nX;
	tArgs.nY = nY;
	MissileSpawnFromArgs(&tArgs);
	tArgs.dwMissile = 616;
	MissileSpawnFromArgs(&tArgs);
}

static void __fastcall MissileUpdateAncientDeath(UNIT *ptMissile)
{
	int nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (nUsed % 3 == 0)
	{
		D2SEED *ptSeed = (D2SEED *)&ptMissile->tSeed;
		int nDX = ClientSeedRand(ptSeed, 20) - 10;
		int nDY = ClientSeedRand(ptSeed, 20) - 10;
		int nPos = ClientUnitGetX(ptMissile);

		int nGoalX = nPos + (ClientSeedRand(ptSeed, 2)) - 1;
		nPos = ClientUnitGetY(ptMissile);

		int nGoalY = nPos + (ClientSeedRand(ptSeed, 2)) - 1;
		CMISSILEARGS tArgs;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 33;
		tArgs.hSource = UnitFindReferenced(ptMissile);
		tArgs.nX = nGoalX;
		tArgs.nY = nGoalY;
		tArgs.nDX = nGoalX + nDX;
		tArgs.nDY = nGoalY + nDY;
		tArgs.nSkill = MissileGetIndexedByte(ptMissile);
		tArgs.nLevel = (int)MissileGetLevel(ptMissile);
		tArgs.dwMissile = 542;
		MissileSpawnFromArgs(&tArgs);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateCircleEveryOther(UNIT *ptMissile)
{
	PATH *hPath;
	int nX;
	int nY;
	int nDX;
	int nDY;

	if ((int)MissileCalcRangeUsed(ptMissile) % 2 == 0)
	{
		hPath = ptMissile->ptPath;
		nX = (int)ClientUnitGetX(ptMissile);
		nY = (int)ClientUnitGetY(ptMissile);
		nDX = nX - (int)MissileGetScratchFirst(ptMissile);
		nDY = nY - (int)MissileGetScratchSecond(ptMissile);
		PathSetTargetCoord(hPath, nX + nDY, nY - nDX);
		PathCompute(hPath, ptMissile, 0);
	}
	MissileUpdateDefault(ptMissile);
}

static int __fastcall MissileOnHitTauntLightning(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tArgs;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec || ptRec->CltHitSubMissile[0] < 0)
	{
		return 1;
	}

	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		return 1;
	}

	int nAtX = ClientUnitGetX(ptMissile);
	SeedSet(&ptMissile->tSeed, nAtX);
	int nHalf = D2Max(1, ptRec->cHitPar[0]);

	nAtX = ClientUnitGetX(ptMissile);
	int nAtY = ClientUnitGetY(ptMissile);
	int nToX = ClientSeedRand(&ptMissile->tSeed, nHalf * 2 + 1) + (nAtX - nHalf);
	int nToY = ClientSeedRand(&ptMissile->tSeed, nHalf * 2 + 1) + (nAtY - nHalf);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 32;
	tArgs.hSource = ptOwner;
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nSkill = MissileGetIndexedByte(ptMissile);
	tArgs.nLevel = (int)MissileGetLevel(ptMissile);
	tArgs.dwMissile = (int)ptRec->CltHitSubMissile[0];
	tArgs.nDX = nToX;
	tArgs.nDY = nToY;
	MissileSpawnFromArgs(&tArgs);
	return 1;
}

static int __fastcall MissileOnHitTauntPoison(UNIT *ptMissile, UNIT *ptTarget)
{
	int nBursts;
	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	if (!(ptRec && ptRec->CltHitSubMissile[0] >= 0))
	{
		return 1;
	}

	nBursts = ptRec->cHitPar[0];
	if (nBursts < 1)
	{
		nBursts = 1;
	}

	MissileSpawnRing(ptMissile, (int)ptRec->CltHitSubMissile[0], nBursts, 2, 0);
	return 1;
}

void __fastcall MissileUpdate(UNIT *ptMissile)
{
	MISSILESTXT *ptRec;
	int nAtY;
	BOOL fTown;
	ptRec = UnitGetMissilesRec(ptMissile);
	if (!ptRec)
	{
		MissileRemove(ptMissile);
		return;
	}
	if (ptRec->Flicker != 0)
	{
		MissileUpdateFlicker(ptMissile);
	}

	GAMEROOM *hRoom = UnitGetPathRoom(ptMissile);
	if (!hRoom)
	{
		int nX;
		nAtY = ClientUnitGetY(ptMissile);

		nX = ClientUnitGetX(ptMissile);

		hRoom = DLightMapFindRoom((GAMEROOM *)NULL, nX, nAtY);
	}
	if ((ptRec->abFlags[1] & gdwBitMasks[2]) == 0)
	{
		fTown = DungeonRoomIsTown(hRoom);
		if (fTown)
		{
			MissileRemove(ptMissile);
			return;
		}
	}

	short nDoFn = ptRec->pCltDoFunc;
	if (!(nDoFn > 0 && nDoFn < sgnMissileDoFns))
	{
		return;
	}

	(*sgapfnMissileDo[nDoFn])(ptMissile);
}

void __fastcall MissileUpdateDefault(UNIT *ptMissile)
{
	if (!ptMissile)
	{
		return;
	}
	MISSILESTXT *ptRec = DataTblsGetMissiles(ptMissile->dwClassId);
	if (!ptRec)
	{
		return;
	}

	BOOL fAgain = 0;
	switch (gnGameType)
	{
		case 0:
		case 1:
		case 6:
		case 8:
			if (UnitFindReferenced(ptMissile) == UnitGetPlayer())
			{
				fAgain = 1;
			}
			break;
	}

	MISSILESEEK tSeek;
	for (;;)
	{
		const BOOL fDead = (int)MissileGetRangeLeft(ptMissile) <= (int)MissileGetActivateAt(ptMissile);
		if (fDead && (int)MissileCalcRangeUsed(ptMissile) > ptRec->InitSteps)
		{
			ptMissile->dwFlags &= ~262144;
		}
		if (!ParticleTestActive(ptMissile))
		{
		ClientKillMissile(ptMissile, NULL, TRUE);
			return;
		}
		if (fDead)
		{
			if (!ptRec->LoopAnim)
			{
				if (!UnitTestAnimComplete(ptMissile))
				{
					UnitStepAnimPos(ptMissile);
				}
			}
			else
			{
				if (ptRec->SubLoop)
				{
					int nSubStop = ptRec->SubStop;
					if ((int)MissileGetRangeLeft(ptMissile) <= ptRec->AnimLen - nSubStop + 1)
					{
						UnitStepAnimPos(ptMissile);
					}
					else
					{
						UnitStepAnimPosTo(ptMissile, ptRec->SubStart, nSubStop);
					}
				}
				else
				{
					UnitStepAnimPos(ptMissile);
				}
			}
		}

		PATH *hPath = ptMissile->ptPath;
		if (PathGetVelocity(hPath))
		{
			StepUnitWalk(ptMissile, GameGetWalkStepArg());
		}
		MissileSetRangeLeft(ptMissile, (int)MissileGetRangeLeft(ptMissile) - 1);
		if ((int)MissileGetRangeLeft(ptMissile) <= 0)
		{
		ClientKillMissile(ptMissile, NULL, FALSE);
			return;
		}
		if (!fDead)
		{
			return;
		}

		if (ptRec->CltSrcTown > 0)
		{
			UNIT *ptOwner = UnitFindReferenced(ptMissile);
			GAMEROOM *hOwnerRoom;
			if (!ptOwner || ((hOwnerRoom = UnitGetPathRoom(ptOwner)) != NULL && DungeonRoomIsTown(hOwnerRoom)))
			{
				int nTownFrame = ptRec->CltSrcTown;
				if ((int)MissileGetRangeLeft(ptMissile) >= nTownFrame)
				{
					MissileSetRangeLeft(ptMissile, nTownFrame);
					if (!ptRec->LoopAnim)
					{
						int nFrameDelta = ptRec->AnimLen - ptRec->CltSrcTown;
						if (nFrameDelta > 0)
						{
							ptMissile->nAnimPos = nFrameDelta << 8;
						}
					}
				}
			}
		}

		DWORD nMode = UnitGetMode(ptMissile);
		if (!nMode)
		{
			return;
		}
		const WORD nBlockers = PathGetLineOfSight(hPath);
		if (nBlockers & (4 | 1))
		{
			ClientKillMissile(ptMissile, NULL, 1);
			return;
		}
		if (nMode == 6)
		{
			return;
		}

		tSeek.hMissile = ptMissile;
		tSeek.hOwner = UnitFindReferenced(ptMissile);
		tSeek.ptRec = ptRec;
		if (ptRec->ClientCol && nBlockers)
		{
			TARGETCOORD *ptPoints;
			int nPathSteps = PathGetSavedSteps(hPath, &ptPoints);
			GAMEROOM *hRoom = UnitGetPathRoom(ptMissile);
			for (int i = 0; i < nPathSteps; ++i)
			{
				UNIT *ptTarget = UnitUtilFindUnitAtPoint(hRoom, ptPoints[i].wX, ptPoints[i].wY, (PFNUNITUTILTEST)sgatMissileCollide[nMode].pfnCollide, &tSeek, UnitGetSizeX(ptMissile));
				if (ptTarget && !UnitIsDead(ptTarget))
				{
					ClientKillMissile(ptMissile, ptTarget, 0);
					return;
				}
			}
		}
		if (!fAgain)
		{
			return;
		}
		if ((int)MissileCalcRangeUsed(ptMissile) != 1)
		{
			return;
		}
		if (!PathGetVelocity(hPath))
		{
			return;
		}
		fAgain = 0;
	}
}

static void __fastcall MissileRemove(UNIT *ptMissile)
{
	short nSound;
	if (!ptMissile)
	{
		return;
	}

	int nClass = ptMissile->dwClassId;
	MISSILESTXT *ptRec = DataTblsGetMissiles(nClass);
	if (ptRec)
	{
		int hSound;
		nSound = ptRec->TravelSound;
		if (nSound >= 0)
		{
			hSound = UnitSndFindInstanceInGroup(ptMissile, (int)nSound);
			if (hSound)
			{
				SoundInstRemoveUnitMaybeStop(hSound, ptMissile, 0);
			}
		}
	}

	LIGHT *ptLight = (LIGHT *)UnitTakeLight(ptMissile);
	if (ptLight)
	{
		DLightMapEndLight(ptLight);
	}
	if (MissileTestFlag21(ptMissile) == 1)
	{
		UnitDestroyClientById(ptMissile->dwId, ptMissile->eType);
		return;
	}

	UnitDestroyById(ptMissile->dwId, ptMissile->eType);
}

UNIT * __fastcall ClientKillMissile(UNIT *ptMissile, UNIT *ptTarget, BOOL fExplode)
{

	MISSILESTXT *ptRec = UnitGetMissilesRec(ptMissile);
	int nNext = ptRec->ExplosionMissile;
	int nEnd = 3;
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	UNIT *ptNext = NULL;
	if (ptMissile)
	{
		if (ptTarget)
		{
			if (ptRec->NextHit && StatsGetState(ptTarget, 86))
			{
				return NULL;
			}

			if (MissileTestLastCollideUnit(ptMissile, ptTarget))
			{
				return NULL;
			}

			MissileSetLastCollideUnit(ptMissile, ptTarget);
			if (!UnitReadFlag0(ptTarget, 4))
			{
				return NULL;
			}

			if (ptOwner && !UnitTestSelectEnemy(ptOwner, ptTarget) && !ptRec->CollideFriend)
			{
				return NULL;
			}
		}

		if (ptOwner && ptTarget && (ptRec->abFlags[0] & gdwBitMasks[2]) && (int)ptOwner->eType >= 0 && (int)ptOwner->eType <= UNIT_MONSTER)
		{
			if (StatsGetState(ptOwner, 69) || StatsGetTotalValue(ptOwner, 156, 0))
				nEnd = MissileSpendPierce(ptMissile);
		}

		if ((ptTarget || fExplode || ptRec->AlwaysExplode) && (nEnd & 2))
		{
			if (ptRec->NextHit && ptTarget)
			{
				STATLIST *hList = StatsAllocList(NULL, 2, (DWORD)ptRec->NextDelay, UnitGetType(ptTarget), UnitGetId(ptTarget));
				if (hList)
				{
					StatsSetListState(hList, 86);
					StatsSetListRemoveCallback(hList, MissileOnStateEnd);
					StatsUnitLinkList(ptTarget, hList, 1);
					StatsUnitSetActiveStateBit(ptTarget, 86, 1);
				}
			}

			UnitEventRun(0, ptTarget, ptMissile, 0);

			const short nHitFn = ptRec->pCltHitFunc;
			if (nHitFn > 0 && nHitFn < sgnMissileHitFns && sgapfnMissileHit[nHitFn])
			{
				if (!sgapfnMissileHit[nHitFn](ptMissile, ptTarget))
				{
					return NULL;
				}
			}

			const short nSound = ptRec->HitSound;
			if (nSound >= 0)
				SoundInstCreateOrReuse(nSound, ptMissile, 0, 0, 0);

			if (ptRec->ExplosionMissile >= 0 && nNext != -1)
			{
				ptNext = MissileSpawnTowardsPosition(ptMissile, nNext, 0, 0, MissileGetIndexedByte(ptMissile), (int)MissileGetLevel(ptMissile));
				if (ptNext)
				{
					ParticleSetPlace(ptNext, ParticleGetAcrossWhole(ptMissile), ParticleGetDownWhole(ptMissile), ParticleGetUpWhole(ptMissile));
					ParticleSetEnded(ptNext);
					ParticleSetResumed(ptNext);
					if (!(ptNext->dwClassId == 146))
						PathSetFacingSmoothed(ptNext->ptPath, PathGetFacing(ptMissile->ptPath));
					else
						PathSetFacingSmoothed(ptNext->ptPath, (BYTE)ClientSeedRand(&ptNext->tSeed, 64));
				}
			}
		}

		if (ptTarget && !ptRec->CollideKill)
		{
			return NULL;
		}

		const short nSound = ptRec->TravelSound;
		if (nSound >= 0)
		{
			int hSound = UnitSndFindInstanceInGroup(ptMissile, nSound);
			if (hSound)
				SoundInstRemoveUnitMaybeStop(hSound, ptMissile, 0);
		}

		LIGHT *ptLight = (LIGHT *)UnitTakeLight(ptMissile);
		if (ptLight)
			DLightMapEndLight(ptLight);

		if (nEnd & 1)
		{
			if (MissileTestFlag21(ptMissile) == 1)
				UnitDestroyClientById(ptMissile->dwId, ptMissile->eType);
			else
				UnitDestroyById(ptMissile->dwId, ptMissile->eType);
		}

		return ptNext;
	}

	return NULL;
}

static void __fastcall MissileOnStateEnd(UNIT *ptUnit, DWORD dwState, STATLIST *hList)
{
	StatsUnitSetActiveStateBit(ptUnit, dwState, 0);
}

static __inline int MissileAbs(int n)
{
	if (n < 0)
		return -n;
	return n;
}

UNIT * __fastcall MissileSpawnFromArgs(CMISSILEARGS *ptArgs)
{
	int nMissile = ptArgs->dwMissile;
	MISSILESTXT *ptRec = DataTblsGetMissiles(nMissile);
	if (!ptRec)
	{
		return NULL;
	}

	int nX;
	int nY;
	if (ptArgs->dwFlags & 1)
	{
		nX = ptArgs->nX;
		nY = ptArgs->nY;
	}
	else
	{
		if (!ptArgs->hSpawnLocation)
		{
			return NULL;
		}
		nX = ClientUnitGetX(ptArgs->hSpawnLocation);
		nY = ClientUnitGetY(ptArgs->hSpawnLocation);
	}

	if (ptArgs->hSource)
	{
		if (!(DWORD)DLightMapFindRoom(UnitGetPathRoom(ptArgs->hSource), nX, nY)
				&& !DungeonActFindRoomByPoint(ghAct, nX, nY))
				{
			return NULL;
		}
	}
	else
	{
		UNIT *ptPlayer = UnitGetPlayer();
		if (ptPlayer && !(DWORD)DLightMapFindRoom(UnitGetPathRoom(ptPlayer), nX, nY)
				&& !DungeonActFindRoomByPoint(ghAct, nX, nY))
				{
			return NULL;
		}
	}

	int nToX2;
	int nToY2;
	if (ptArgs->dwFlags & 2)
	{
		nToX2 = ptArgs->nDX + nX;
		nToY2 = ptArgs->nDY + nY;
	}
	else if (ptArgs->dwFlags & 32)
	{
		nToX2 = ptArgs->nDX;
		nToY2 = ptArgs->nDY;
	}
	else
	{
		nToX2 = nX;
		nToY2 = nY;
	}

	int nVelocity;
	if (ptArgs->dwFlags & 4)
	{
		nVelocity = ptArgs->dwFlags & 16 ? ptArgs->nVelocity : ptArgs->nVelocity << 8;
	}
	else
	{
		nVelocity = (ptRec->Vel + ptRec->VelLev * ptArgs->nLevel / 8) << 8;
	}

	int nPercent = 100;
	if (ptArgs->hSource && ptRec->abFlags[0] & gdwBitMasks[3]
			&& StatsGetState(ptArgs->hSource, 87))
			{
		STATLIST *hList = StatsFindListByState(ptArgs->hSource, 87);
		if (hList)
		{
			nPercent = StatsListGetValueA(hList, 161, 0);
			nVelocity = MissileApplyRatio(nVelocity, nPercent, 100);
		}
	}

	if (nVelocity)
	{
		nVelocity = MissileApplyRatio(nVelocity, 75, 100);
	}

	UNIT *ptTarget = ptArgs->hTarget;
	if (nVelocity)
	{
		if (ptArgs->hSource && !ptTarget)
		{
			if (nToX2 == nX && nToY2 == nY)
			{
				SkillsCalcAheadPosition(ptArgs->hSource, &nToX2, &nToY2);
			}
		}
		else if (ptTarget && ptArgs->hSource && ptTarget != ptArgs->hSource
				&& ClientUnitGetX(ptTarget) == ClientUnitGetX(ptArgs->hSource)
				&& ClientUnitGetY(ptTarget) == ClientUnitGetY(ptArgs->hSource))
				{
			SkillsCalcAheadPosition(ptArgs->hSource, &nToX2, &nToY2);
			ptTarget = NULL;
		}

		int nGoalX = nToX2;
		int nGoalY = nToY2;
		if (ptTarget)
		{
			nGoalX = ClientUnitGetX(ptTarget);
			nGoalY = ClientUnitGetY(ptTarget);
		}
		if (MissileAbs(nGoalX - nX) >= 100 || MissileAbs(nGoalY - nY) >= 100)
		{
			return NULL;
		}
	}

	UNIT *ptSpawn = UnitCreateWithClientId(ptArgs->dwMissile, nX, nY, UNIT_MISSILE, 0);
	if (!ptSpawn)
	{
		return NULL;
	}

	UnitInitModeAnim(ptSpawn);
	StatsUnitAllocStats(ptSpawn, 0, NULL, NULL);
	ptSpawn->nAnimLength = ptRec->AnimLen << 8;
	MissileSetAnimRate(ptSpawn, ptRec->AnimSpeed << 4);

	int nRange;
	if (ptArgs->dwFlags & 32768)
	{
		nRange = ptArgs->nRange;
	}
	else
	{
		nRange = ptRec->nRange + ptArgs->nLevel * ptRec->LevRange;
		if (ptArgs->dwFlags & 8 && ptRec->SubLoop)
		{
			nRange += ptArgs->nSubLoops * (ptRec->SubStop - ptRec->SubStart);
		}
		if (nPercent && nPercent != 100)
		{
			nRange += MissileApplyRatio(nRange, 100, nPercent);
		}
	}
	if (ptArgs->dwFlags & 512)
	{
		nRange -= ptArgs->nStartFrame;
		ptSpawn->nAnimPos = ptArgs->nStartFrame << 8;
	}

	MissileSetRange(ptSpawn, nRange);
	MissileSetRangeLeft(ptSpawn, nRange);
	if (ptArgs->dwFlags & 2048)
	{
		MissileSetActivateAt(ptSpawn, nRange - ptArgs->nActivate);
	}
	else
	{
		MissileSetActivateAt(ptSpawn, nRange - ptRec->Activate);
	}

	PATH *hPath = ptSpawn->ptPath;
	if (!hPath)
	{
		UnitDestroyClientById(ptSpawn->dwId, ptSpawn->eType);
		return NULL;
	}

	PathSetVelocity(hPath, 0, D2_THIS_FILE, 7924);
	if (ptTarget)
	{
		PathSetTarget(hPath, ptTarget);
	}
	else
	{
		PathSetTargetCoord(hPath, nToX2, nToY2);
	}
	if (nVelocity)
	{
		PathSetVelocity(hPath, nVelocity, D2_THIS_FILE, 7935);
		PathCompute(hPath, ptSpawn, 0);
	}
	if (ptRec->InitSteps)
	{
		ptSpawn->dwFlags |= 262144;
	}

	MissileSetLastCollideUnit(ptSpawn, ptArgs->hSource);
	PathSetAccel(hPath, (short)ptRec->Accel);
	PathSetMaxVelocity(hPath, (BYTE)ptRec->MaxVel << 8);
	if (ptArgs->dwFlags & 8192)
	{
		PathSetFacingImmediate(ptSpawn->ptPath, (BYTE)ClientSeedRand(&ptSpawn->tSeed, 64));
	}

	ParticleCreateOnUnit(ptSpawn);
	ParticleSetResumed(ptSpawn);
	if (ptArgs->dwFlags & 1024)
	{
		DWORD nDistance = UnitUtilGetDistance(ptSpawn, nToX2, nToY2);
		if (!nDistance)
		{
			nDistance = 1;
		}
		DWORD nStride = nVelocity << 4;
		if (nStride)
		{
			int nFrames = (nDistance << 16) / nStride;
			MissileSetRangeLeft(ptSpawn, nFrames);
			MissileSetRange(ptSpawn, nFrames);
		}
	}
	if (ptArgs->dwFlags & 256)
	{
		ParticleSetFall(ptSpawn, ptArgs->dwFallHeight, (int)MissileGetRange(ptSpawn));
		ParticleUpdate(ptSpawn);
		PathSetFacingImmediate(hPath, (BYTE)(nToX2 + nToY2) & 63);
		PathSetFacingFree(hPath, 0);
	}

	MissileSetIndexedByte(ptSpawn, ptArgs->nSkill);
	MissileSetLevel(ptSpawn, ptArgs->nLevel);
	if (ptArgs->hSource)
	{
		UnitSetLinkedUnit(ptSpawn, ptArgs->hSource);
		MissileRollPierce(ptSpawn, ptArgs->hSource);
	}

	ptSpawn->dwFlags0 &= ~8;
	if (sgdwMissileLightSwitch && !(ptArgs->dwFlags & 16384))
	{
		if (ptRec->Light || (BYTE)ptArgs->dwField4cNew)
		{
			UnitDestroyLight(ptSpawn);
			ptSpawn->field_84 = (DWORD)DLightMapCreateLight(ptSpawn, 1, ptRec->Light, 255, ptRec->Red, ptRec->Green, ptRec->Blue);
		}
	}
	else
	{
		UnitDestroyLight(ptSpawn);
	}

	if (ptArgs->pfnModify)
	{
		ptArgs->pfnModify(ptSpawn, ptArgs->dwModifyArg);
	}

	if (ptRec->TravelSound)
	{
		int nSound = ptRec->TravelSound;
		if (nSound != 0)
		{
			SoundInstCreateOrReuse(nSound, ptSpawn, 0, 0, 0);
			if (ptArgs->hSource)
			{
				int hSound = UnitSndFindInstanceInGroup(ptArgs->hSource, 314);
				if (hSound)
				{
					SoundInstStopByHandle(hSound);
				}
			}
		}
	}
	if (ptArgs->hSource)
	{
		MonUniqueRunModsAtMissile(ptArgs->hSource, ptSpawn);
	}

	return ptSpawn;
}

UNIT * __fastcall MissileSpawnAtPosition(UNIT *ptMissile, int nMissile, int nX, int nY, int nSkill, int nLevel)
{
	CMISSILEARGS ptArgs;
	if (!ptMissile)
	{
		return NULL;
	}

	memset(&ptArgs, 0, sizeof(ptArgs));
	ptArgs.dwFlags = 1;
	ptArgs.hSource = ptMissile;
	ptArgs.nX = nX;
	ptArgs.nY = nY;
	ptArgs.nSkill = nSkill;
	ptArgs.nLevel = nLevel;
	ptArgs.dwMissile = nMissile;
	UNIT *ptSpawn = MissileSpawnFromArgs(&ptArgs);
	return ptSpawn;
}

UNIT * __fastcall MissileSpawnTowardsPosition(UNIT *ptMissile, int nMissile, int nX, int nY, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	if (!ptMissile)
	{
		return NULL;
	}

	UNIT *ptOwner = ptMissile;
	if (ptMissile->eType != UNIT_PLAYER)
	{
		if (ptMissile->eType != UNIT_MONSTER)
		{
			ptOwner = UnitFindReferenced(ptMissile);
			if (!ptOwner)
			{
				return NULL;
			}
		}
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 32;
	tArgs.hSource = ptOwner;
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	UNIT *ptSpawn = MissileSpawnFromArgs(&tArgs);
	return ptSpawn;
}

UNIT * __fastcall MissileSpawnWithParticles(UNIT *ptMissile, int nMissile, int nDX, int nDY, int nToX2, int nToY2, int nSkill, int nLevel, int nHeight)
{
	CMISSILEARGS tArgs;
	if (!ptMissile)
	{
		return NULL;
	}

	UNIT *ptOwner = ptMissile;
	if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (!ptOwner)
		{
			return NULL;
		}
	}
	if (!nToX2 || !nToY2)
	{
		BOOL fFound;
		fFound = SkillsGetAimPosition(ptMissile, (DWORD *)&nToX2, (DWORD *)&nToY2);
		if (!fFound)
		{
			return NULL;
		}
	}
	if (!(nToX2 && nToY2))
	{
		return NULL;
	}

	if (!nHeight)
		nHeight = 30;

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1313;
	tArgs.hSource = ptOwner;
	int nAt = ClientUnitGetX(ptMissile);
	tArgs.nX = nAt + nDX;
	nAt = ClientUnitGetY(ptMissile);
	tArgs.nY = nAt + nDY;
	tArgs.nDX = nToX2;
	tArgs.nDY = nToY2;
	tArgs.nSkill = nSkill;
	tArgs.dwFallHeight = nHeight;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	ptOwner = MissileSpawnFromArgs(&tArgs);
	return ptOwner;
}

UNIT * __fastcall MissileSpawnFromOwnerAtTarget(UNIT *ptMissile, int nMissile, int nSkill, int nLevel)
{
	CMISSILEARGS tArgs;
	DWORD dwToY2;
	DWORD dwToX2;
	if (!ptMissile)
	{
		return NULL;
	}

	UNIT *ptOwner = ptMissile;
	if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (!ptOwner)
		{
			return NULL;
		}
	}

	BOOL fFound = SkillsGetAimPosition(ptOwner, &dwToX2, &dwToY2);
	if (!fFound)
	{
		return NULL;
	}

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1056;
	tArgs.hSource = ptOwner;
	tArgs.hSpawnLocation = ptMissile;
	tArgs.nDX = dwToX2;
	tArgs.nDY = dwToY2;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.dwMissile = nMissile;
	ptOwner = MissileSpawnFromArgs(&tArgs);
	return ptOwner;
}
