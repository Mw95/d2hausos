#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\UNIT\\Missile.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

typedef DWORD T_sgadwMonRegion[109];
#define sgadwMonRegion (*(T_sgadwMonRegion *)((BYTE *)&sgtMonRegionBlock + 0))
typedef DWORD T_sgdwMonRegionSeed;
#define sgdwMonRegionSeed (*(T_sgdwMonRegionSeed *)((BYTE *)&sgtMonRegionBlock + 436))
typedef BOOL T_sgfMonRegion;
#define sgfMonRegion (*(T_sgfMonRegion *)((BYTE *)&sgtMonRegionBlock + 440))
DWORD sgdwMissileLightSwitch = 1;

typedef BOOL (__fastcall *PFNMCOLLIDE)(UNIT *ptUnit);
typedef void (__fastcall *PFNMDO)(UNIT *ptMissile);
typedef BOOL (__fastcall *PFNMHIT)(UNIT *ptMissile, UNIT *ptTarget);

struct MISSILECOLLIDE
{
 	PFNMCOLLIDE	pfnCollide;
 	DWORD		dwMask;
};
struct MISSILEFNS
{
 	PFNMDO	pfnDo;
 	PFNMHIT	pfnHit;
 	DWORD		dwSound;
 	DWORD		dwHitSound;
 	DWORD		dwNext;
};

struct MISSILESPOT
{
 	int			nDX;
 	int			nDY;
 	DWORD		dwDirection;
};
#define RATE_ABOVE		0
#define RATE_EVERY		1
#define RATE_VALUE		2
#define NUM_RATE_FIELDS	3
struct MISSILERATE
{
 	int			nAbove;
 	int			nEvery;
 	int			nValue;
};

#define MISSILE_CLEAR(t) \
	{ int iClear_; for (iClear_ = 0; iClear_ < (int)(sizeof(t) / sizeof(DWORD)); iClear_++) \
		((DWORD *)&(t))[iClear_] = 0; }

static BOOL __fastcall MissileTestCollideMonsterFlag(UNIT *ptUnit);
static BOOL __fastcall MissileTestCollideMonsterPlayer(UNIT *ptUnit);
static BOOL __fastcall MissileTestCollideUnitFlag(UNIT *ptUnit);
static BOOL __fastcall MissileTestCollideCanDestroy(UNIT *ptUnit);
void __fastcall MissileUpdateDefault(UNIT *ptMissile);
UNIT * __fastcall ClientKillMissile(UNIT *ptMissile, UNIT *ptTarget, BOOL fExplode);
static void __fastcall MissileOnStateEnd(UNIT *ptUnit, DWORD dwState);
void __fastcall MissileSpawnAroundUnit(UNIT *ptUnit, int nRadius, DWORD dwMissile, DWORD dwOneIn);
void __fastcall MissileSpawnOnDisc(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwMissile, DWORD dwOneIn);
static BOOL __fastcall MissileOnHitExplodingArrow(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFreezingArrowExplode(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitIceBreak(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitOverlayLightningHit(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitMeteorCenter(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitBlizzard(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitMonBliz(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitOverlayNova(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitLightningFury(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitChainLightning(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFistOfHeavensDelay(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFireBall(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFirehead(UNIT *ptMissile, UNIT *ptTarget);
void __fastcall MissileSpawnRing(UNIT *ptUnit, DWORD dwMissile, int nKind);
static BOOL __fastcall MissileOnHitPlagueJavelin(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitOilPotion(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitExplosivePotion(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFulminatingPotion(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitRancidGasPotion(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitChokingGasPotion(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitStranglingGasPotion(UNIT *ptMissile, UNIT *ptTarget);
void __fastcall MissileSpawnRingOfEight(UNIT *ptUnit, DWORD dwMissile, DWORD dwUnused3);
static BOOL __fastcall MissileOnHitPantherPotGreen(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitGrimWard(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateFrozenOrb(UNIT *ptMissile);
static void __fastcall MissileUpdateFrozenOrbNova(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitFrozenOrb(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitHolyBolt(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitWarcry(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitOverlayChargedBolt(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitImmolationArrow(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileSpawnFireOnDisc(UNIT *ptMissile, int nRadius, int nRange);
static void __fastcall MissileUpdateKillAtAnimEnd(UNIT *ptMissile);
static void __fastcall MissileUpdateStopAtAnimEnd(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitBoneSpear(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitBoneSpirit(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateBoneSpirit(UNIT *ptMissile);
static void __fastcall MissileUpdatePoisonJav(UNIT *ptMissile);
static void __fastcall MissileUpdatePoisonJavCloud(UNIT *ptMissile);
static void __fastcall MissileSpawnScattered(UNIT *ptMissile, DWORD dwOneIn, int nCount, int nSpread, DWORD dwMissile);
static void __fastcall MissileUpdateChillBloodCloud(UNIT *ptMissile);
static void __fastcall MissileUpdateFirewallMaker(UNIT *ptMissile);
static void __fastcall MissileUpdateChainLightning(UNIT *ptMissile);
static void __fastcall MissileCreateTrailParticle(UNIT *ptMissile, DWORD dwFrom);
static void __fastcall MissileUpdateBoneSpear(UNIT *ptMissile);
static void __fastcall MissileUpdateMonsterLight(UNIT *ptMissile);
static void __fastcall MissileUpdateBRDeathControl(UNIT *ptMissile);
static void __fastcall MissileUpdateBRDeathLightning(UNIT *ptMissile);
static void __fastcall MissileUpdateMephistoDeath(UNIT *ptMissile);
static UNIT * __fastcall MissileSpawnToDrawnPlace(UNIT *ptOwner, UNIT *ptFrom, DWORD dwMissile);
static void __fastcall MissileUpdateMephistoFirewall(UNIT *ptMissile);
static void __fastcall MissileUpdateMephistoNoDraw(UNIT *ptMissile);
static void __fastcall MissileUpdateAndyControl(UNIT *ptMissile);
static void __fastcall MissileSpawnAndyFallingDebris(UNIT *ptOwner, UNIT *ptFrom, int nSpread);
static BOOL __fastcall MissileOnHitAndyFallingDebris(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitMephistoFlyingRocks(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitMephistoNoDraw(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateBlizzardCenter(UNIT *ptMissile);
static UNIT * __fastcall MissileSpawnNearOnFrames(UNIT *ptMissile, int nSpread, int nFrequency, DWORD dwMissile);
static void __fastcall MissileUpdateMonBlizCenter(UNIT *ptMissile);
static void __fastcall MissileUpdateMeteorCenter(UNIT *ptMissile);
static void __fastcall MissileUpdateBlaze(UNIT *ptMissile);
static void __fastcall MissileUpdateCurseCenter(UNIT *ptMissile);
UNIT * __fastcall MissileSpawnFootPrint(UNIT *ptUnit, int nFrame);
static void __fastcall MissileUpdateDiabWallMaker(UNIT *ptMissile);
static void __fastcall MissileUpdateFingerMageSpider(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitHealingBolt(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFingerMageSpider(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitDiabLight(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFrostNova(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateDenOfEvilLight(UNIT *ptMissile);
static void __fastcall MissileUpdateCairnStones(UNIT *ptMissile);
static void __fastcall MissileUpdateTowerMist(UNIT *ptMissile);
static void __fastcall MissileUpdateDiabloAppears(UNIT *ptMissile);
static void __fastcall MissileUpdateHFSpirit(UNIT *ptMissile);
static void __fastcall MissileUpdateHFFragmentThird(UNIT *ptMissile);
static void __fastcall MissileUpdateHFFragmentPair(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitHFFragmentFirst(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitHFFragmentSecond(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateHFControl(UNIT *ptMissile);
static void __fastcall MissileUpdateIzualControl(UNIT *ptMissile);
static void __fastcall MissileUpdateTowerChestSpawner(UNIT *ptMissile);
static void __fastcall MissileUpdateHoradricStaff(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitRadamentHandOfGod(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateRadamentDeath(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitHellMeteorDown(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateTaintedSunControl(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitTaintedSunFlash(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateTaintedSunBall(UNIT *ptMissile);
static void __fastcall MissileUpdateQueenDeathCenter(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitQueenDeathGlob(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateDurielDeathControl(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitDurielDeathRock(UNIT *ptMissile, UNIT *ptTarget);
typedef int zqpad0; typedef int zqpad1; typedef int zqpad2; typedef int zqpad3; typedef int zqpad4; typedef int zqpad5; typedef int zqpad6; typedef int zqpad7; typedef int zqpad8; typedef int zqpad9; typedef int zqpad10; typedef int zqpad11; typedef int zqpad12; typedef int zqpad13; typedef int zqpad14; typedef int zqpad15; typedef int zqpad16; typedef int zqpad17; typedef int zqpad18; typedef int zqpad19; typedef int zqpad20; typedef int zqpad21; typedef int zqpad22; typedef int zqpad23; typedef int zqpad24; typedef int zqpad25; typedef int zqpad26; typedef int zqpad27; typedef int zqpad28; typedef int zqpad29; typedef int zqpad30; typedef int zqpad31; typedef int zqpad32; typedef int zqpad33; typedef int zqpad34; typedef int zqpad35; typedef int zqpad36; typedef int zqpad37; typedef int zqpad38; typedef int zqpad39; typedef int zqpad40; typedef int zqpad41; typedef int zqpad42; typedef int zqpad43; typedef int zqpad44; typedef int zqpad45; typedef int zqpad46; typedef int zqpad47; typedef int zqpad48; typedef int zqpad49; typedef int zqpad50; typedef int zqpad51; typedef int zqpad52; typedef int zqpad53; typedef int zqpad54; typedef int zqpad55; typedef int zqpad56; typedef int zqpad57;
static const MISSILESPOT sgatSpot[7] =
{
	{ 3, -2, 4 },
	{ 1, -3, 58 },
	{ 3, 1, 13 },
	{ -2, -3, 49 },
	{ 1, 3, 22 },
	{ -3, 0, 40 },
	{ -2, 2, 31 },
};

static const int sgaanRateA[6][NUM_RATE_FIELDS] =
{
	{ 300, 25, 1 },
	{ 250, 10, 3 },
	{ 100, 8, 4 },
	{ 75, 6, 4 },
	{ 30, 4, 3 },
	{ 0, 100, 0 },
};

static const int sgaanRateB[5][NUM_RATE_FIELDS] =
{
	{ 350, 10, 1 },
	{ 300, 5, 1 },
	{ 200, 4, 1 },
	{ 175, 3, 1 },
	{ 0, 100, 0 },
};

static const int sgaanRateC[5][NUM_RATE_FIELDS] =
{
	{ 350, 3, 5 },
	{ 300, 2, 3 },
	{ 200, 3, 2 },
	{ 175, 5, 1 },
	{ 0, 100, 5 },
};

static struct
{
	MISSILECOLLIDE sgatCollide[9];
	MISSILEFNS sgatMissileFns[NUM_MISSILE_CLASSES];
} sgtMissileData =
{
	{
		{ NULL, 0 },
		{ MissileTestCollideMonsterPlayer, 132 },
		{ MissileTestCollideMonsterFlag, 260 },
		{ MissileTestCollideUnitFlag, 388 },
		{ NULL, 0 },
		{ MissileTestCollideMonsterFlag, 260 },
		{ NULL, 4 },
		{ MissileTestCollideCanDestroy, 64 },
		{ MissileTestCollideUnitFlag, 389 },
	},
	{
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 416, 1836, 33 },
		{ MissileUpdateDefault, NULL, 416, 1836, 33 },
		{ MissileUpdateDefault, NULL, 416, 1836, 33 },
		{ MissileUpdateDefault, NULL, 416, 1836, 33 },
		{ MissileUpdateDefault, NULL, 416, 1836, 33 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1741, 1836, 29 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 1757, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1732, 346, 30 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 304, 0, 65535 },
		{ MissileUpdateDefault, NULL, 436, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdatePoisonJav, NULL, 246, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1732, 346, 30 },
		{ MissileUpdateDefault, MissileOnHitExplodingArrow, 1741, 0, 65535 },
		{ MissileUpdateDefault, NULL, 394, 0, 65535 },
		{ MissileUpdatePoisonJav, MissileOnHitPlagueJavelin, 246, 397, 65535 },
		{ MissileUpdateDefault, MissileOnHitOilPotion, 246, 391, 65535 },
		{ MissileUpdateDefault, MissileOnHitExplosivePotion, 246, 394, 65535 },
		{ MissileUpdateDefault, MissileOnHitFulminatingPotion, 246, 397, 65535 },
		{ MissileUpdateDefault, MissileOnHitRancidGasPotion, 246, 394, 65535 },
		{ MissileUpdateDefault, MissileOnHitChokingGasPotion, 246, 394, 65535 },
		{ MissileUpdateDefault, MissileOnHitStranglingGasPotion, 246, 394, 65535 },
		{ MissileUpdateDefault, NULL, 246, 394, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHolyBolt, 1804, 1807, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 1823, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1833, 1836, 29 },
		{ MissileUpdateDefault, NULL, 1850, 346, 30 },
		{ MissileUpdateDefault, NULL, 1856, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1856, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFireBall, 1839, 1842, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateFirewallMaker, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1452, 0, 75 },
		{ MissileUpdateDefault, NULL, 1452, 0, 75 },
		{ MissileUpdateDefault, NULL, 1452, 0, 75 },
		{ MissileUpdateDefault, NULL, 1452, 0, 75 },
		{ MissileUpdateDefault, NULL, 1452, 0, 75 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 836, 0, 65535 },
		{ MissileUpdateDefault, NULL, 836, 0, 65535 },
		{ MissileUpdateDefault, NULL, 836, 0, 65535 },
		{ MissileUpdateDefault, NULL, 836, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 394, 65535 },
		{ NULL, NULL, 0, 0, 65535 },
		{ NULL, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitImmolationArrow, 1741, 394, 65535 },
		{ MissileUpdateBoneSpirit, MissileOnHitBoneSpirit, 1757, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFreezingArrowExplode, 1732, 1853, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayNova, 1862, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1850, 1853, 88 },
		{ MissileUpdateDefault, NULL, 1796, 1807, 65535 },
		{ MissileUpdateChainLightning, MissileOnHitChainLightning, 1857, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFreezingArrowExplode, 1847, 1853, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 1857, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayLightningHit, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateMeteorCenter, MissileOnHitMeteorCenter, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateMonBlizCenter, NULL, 1816, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 1816, 1817, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1901, 1807, 204 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1896, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFrostNova, 1845, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1741, 1836, 29 },
		{ MissileUpdateDefault, NULL, 1732, 346, 30 },
		{ MissileUpdateChainLightning, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 425, 0, 65535 },
		{ MissileUpdateDefault, NULL, 417, 0, 30 },
		{ MissileUpdateDefault, NULL, 413, 1836, 29 },
		{ MissileUpdateDefault, NULL, 410, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFireBall, 416, 1842, 65535 },
		{ MissileUpdateFirewallMaker, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateMeteorCenter, MissileOnHitMeteorCenter, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1741, 1836, 29 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1452, 0, 140 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2018, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 146 },
		{ MissileUpdateDefault, NULL, 1856, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1856, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1913, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1913, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdateChillBloodCloud, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlizzardCenter, NULL, 1816, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 1816, 1817, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1867, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1867, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1867, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1867, 0, 65535 },
		{ MissileUpdateMonsterLight, MissileOnHitOverlayLightningHit, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitDiabLight, 629, 715, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 626, 0, 65535 },
		{ MissileUpdateFingerMageSpider, MissileOnHitFingerMageSpider, 714, 715, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayLightningHit, 0, 0, 65535 },
		{ MissileUpdateDiabWallMaker, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 627, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateCurseCenter, NULL, 0, 0, 65535 },
		{ MissileUpdateBoneSpear, MissileOnHitBoneSpear, 1872, 1807, 216 },
		{ MissileUpdateBoneSpirit, MissileOnHitBoneSpirit, 1875, 1807, 327 },
		{ MissileUpdateDefault, NULL, 1845, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 1823, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1741, 1836, 65535 },
		{ MissileUpdateDefault, NULL, 1757, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayNova, 1862, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayNova, 1862, 0, 65535 },
		{ MissileUpdateDefault, NULL, 435, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 1754, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitLightningFury, 1754, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 425, 0, 65535 },
		{ MissileUpdateDefault, NULL, 417, 0, 65535 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 410, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1760, 0, 65535 },
		{ MissileUpdateDefault, NULL, 304, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 1823, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1913, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 1823, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 1857, 0, 65535 },
		{ MissileUpdateChainLightning, MissileOnHitChainLightning, 1857, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFistOfHeavensDelay, 1802, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHolyBolt, 1804, 1807, 204 },
		{ MissileUpdateDefault, MissileOnHitWarcry, 1953, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1913, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1913, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitExplosivePotion, 246, 394, 65535 },
		{ MissileUpdateDefault, MissileOnHitPantherPotGreen, 246, 394, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2058, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2058, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2058, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2058, 0, 65535 },
		{ MissileUpdatePoisonJav, NULL, 2058, 0, 65535 },
		{ MissileUpdatePoisonJav, NULL, 2058, 0, 65535 },
		{ MissileUpdateDefault, NULL, 413, 1836, 29 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateFrozenOrb, MissileOnHitFrozenOrb, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1847, 0, 65535 },
		{ MissileUpdateFrozenOrbNova, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1850, 346, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, MissileOnHitChainLightning, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFreezingArrowExplode, 417, 1853, 65535 },
		{ MissileUpdateDefault, MissileOnHitIceBreak, 372, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitIceBreak, 372, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitIceBreak, 372, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 977, 1842, 367 },
		{ MissileUpdateDefault, MissileOnHitFirehead, 416, 1842, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 416, 1836, 65535 },
		{ MissileUpdateDefault, NULL, 417, 1853, 65535 },
		{ MissileUpdateDefault, NULL, 1452, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFireBall, 416, 1842, 65535 },
		{ MissileUpdateBRDeathControl, NULL, 0, 0, 65535 },
		{ MissileUpdateBRDeathLightning, NULL, 1754, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDenOfEvilLight, NULL, 0, 0, 65535 },
		{ MissileUpdateCairnStones, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 0, 0, 65535 },
		{ MissileUpdateTowerMist, NULL, 596, 0, 65535 },
		{ MissileUpdateDefault, NULL, 596, 0, 330 },
		{ MissileUpdateDefault, NULL, 0, 0, 294 },
		{ MissileUpdateDefault, NULL, 0, 0, 295 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 532, 0, 297 },
		{ MissileUpdateDefault, NULL, 533, 0, 298 },
		{ MissileUpdateDefault, NULL, 534, 0, 65535 },
		{ MissileUpdateMephistoDeath, NULL, 0, 0, 65535 },
		{ MissileUpdateMephistoFirewall, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitMephistoFlyingRocks, 1833, 0, 303 },
		{ MissileUpdateDefault, NULL, 1842, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 305 },
		{ MissileUpdateDefault, NULL, 1836, 0, 65535 },
		{ MissileUpdateMephistoNoDraw, MissileOnHitMephistoNoDraw, 0, 0, 65535 },
		{ MissileUpdateAndyControl, NULL, 0, 0, 65535 },
		{ MissileUpdateMephistoFirewall, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 437, 0, 65535 },
		{ MissileUpdateDefault, NULL, 437, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitAndyFallingDebris, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitAndyFallingDebris, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitAndyFallingDebris, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 440, 0, 65535 },
		{ MissileUpdateDefault, NULL, 440, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 440, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 440, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 440, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2018, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 425, 0, 65535 },
		{ MissileUpdateDefault, NULL, 413, 1842, 65535 },
		{ MissileUpdateDefault, NULL, 417, 1853, 65535 },
		{ MissileUpdateDefault, NULL, 425, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBoneSpirit, MissileOnHitBoneSpirit, 406, 1807, 327 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateTowerChestSpawner, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHellMeteorDown, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateHoradricStaff, NULL, 33, 0, 65535 },
		{ MissileUpdateDefault, NULL, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 34, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1452, 0, 342 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateRadamentDeath, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitRadamentHandOfGod, 1802, 0, 65535 },
		{ MissileUpdateDefault, NULL, 35, 0, 65535 },
		{ MissileUpdateTaintedSunControl, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitTaintedSunFlash, 39, 0, 65535 },
		{ MissileUpdateTaintedSunBall, NULL, 42, 0, 65535 },
		{ MissileUpdateQueenDeathCenter, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitQueenDeathGlob, 1222, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 1227, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 1227, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHealingBolt, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 359 },
		{ MissileUpdateDefault, NULL, 0, 0, 360 },
		{ MissileUpdateDefault, NULL, 0, 0, 361 },
		{ MissileUpdateDefault, NULL, 0, 0, 362 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDurielDeathControl, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitDurielDeathRock, 0, 440, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateTowerMist, NULL, 561, 0, 65535 },
		{ MissileUpdateDefault, NULL, 561, 0, 370 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDiabloAppears, NULL, 0, 0, 65535 },
		{ MissileUpdateHFControl, NULL, 0, 0, 65535 },
		{ MissileUpdateHFFragmentPair, MissileOnHitHFFragmentFirst, 0, 25, 65535 },
		{ MissileUpdateHFFragmentPair, MissileOnHitHFFragmentSecond, 0, 25, 65535 },
		{ MissileUpdateHFFragmentThird, NULL, 0, 25, 65535 },
		{ MissileUpdateHFSpirit, NULL, 30, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateIzualControl, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 904, 0, 381 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1754, 0, 65535 },
	},
};

void __fastcall MissileSetLightSwitch(DWORD dwValue)
{
	sgdwMissileLightSwitch = dwValue;
}

DWORD __fastcall MissileGetLightSwitch(void)
{
	return sgdwMissileLightSwitch;
}

static BOOL __fastcall MissileTestCollideMonsterFlag(UNIT *ptUnit)
{
	if (ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (ptUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall MissileTestCollideMonsterPlayer(UNIT *ptUnit)
{
	DWORD dwType;

	dwType = ptUnit->eType;
	if (dwType == UNIT_MONSTER && !D2CommonStatsUnitGetAlignment(ptUnit))
		return TRUE;
	if (dwType != UNIT_PLAYER)
		return FALSE;
	if (ptUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall MissileTestCollideUnitFlag(UNIT *ptUnit)
{
	if (ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (ptUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall MissileTestCollideCanDestroy(UNIT *ptUnit)
{
	MISSILESTXT *ptStats;

	if (ptUnit->eType != UNIT_MISSILE)
		return FALSE;
	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptUnit->dwClassId);
	return ptStats->CanDestroy != 0;
}

void __fastcall MissileCreateUnitData(UNIT *ptUnit, DWORD hRoom, int nX, int nY, DWORD dwClass)
{
	MISSILESTXT *ptStats;
	PATH *hPath;
	DWORD dwFlags;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(dwClass);
#line 119
	D2ASSERT(ptStats);
	D2CommonMissileCreateMissileData(ptUnit);
	D2CommonUnitSetMode(ptUnit, ptStats->CollideType);
	D2CommonPathCreate(0, hRoom, nX, nY, ptUnit, 1);
	hPath = ptUnit->ptPath;
	if (ptStats->Collision)
		D2CommonPathSetCollisionMask(hPath, 64);
	else
		D2CommonPathSetCollisionMask(hPath, 0);
	D2CommonPathSetCollisionTestMask(hPath, sgtMissileData.sgatCollide[ptStats->CollideType].dwMask);
	dwFlags = ptUnit->dwFlags0;
	if (ptStats->CanDestroy)
		ptUnit->dwFlags0 |= 4;
	else
		ptUnit->dwFlags0 &= ~4;
	ptUnit->dwFlags0 = ptUnit->dwFlags0;
	ptUnit->dwFlags0 &= ~10;
	ptUnit->dwFlags0 |= 32;
	ptUnit->dwFlags0 = ptUnit->dwFlags0;
}

void __fastcall MissileDestroyUnit(UNIT *ptUnit)
{
	D2CommonMissileFreeMissileData(ptUnit);
	ParticleDestroyOnUnit(ptUnit);
	GfxDestroyUnitInfo(ptUnit);
	if (ghAct)
	{
		D2CommonPathClearIfExists(ptUnit);
		D2CommonUnitRoomRemoveUnit(ptUnit);
	}
	D2CommonPathFreePool(0, ptUnit->ptPath);
}

void __fastcall MissileSpawnAroundUnit(UNIT *ptUnit, int nRadius, DWORD dwMissile, DWORD dwOneIn)
{
	int nX;
	int nY;

	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	MissileSpawnOnDisc(ptUnit, nX, nY, nRadius, dwMissile, dwOneIn);
}

void __fastcall MissileSpawnOnDisc(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwMissile, DWORD dwOneIn)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	DWORD dwRoom;
	int nRadiusSq;
	int nDX;
	int nDY;
	int nDYSq;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(dwMissile);
	nRadiusSq = nRadius * nRadius;
	ptOwner = ptUnit;
	if (ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		ptOwner = UnitFindReferenced(ptUnit);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 513;
	tCreate.hSource = ptOwner;
	tCreate.nLevel = 1;
	tCreate.dwMissile = dwMissile;
	if (ptStats->RandStart)
		tCreate.dwFlags = 513;
	for (nDY = -nRadius; nDY <= nRadius; nDY++)
	{
		nDYSq = nDY * nDY;
		for (nDX = -nRadius; nDX <= nRadius; nDX++)
		{
			if (nDX * nDX + nDYSq > nRadiusSq)
				continue;
			if (dwOneIn && D2CommonSeedRand(&ptUnit->tSeed, dwOneIn))
				continue;
			tCreate.nX = nDX + nX;
			tCreate.nY = nDY + nY;
			if (ptStats->RandStart)
				tCreate.nStartFrame = (int)D2CommonSeedRand(&ptUnit->tSeed, ptStats->RandStart);
			dwRoom = D2CommonUnitGetPathRoom(ptUnit);
			if (D2CommonDungeonFindRoomGame(dwRoom, tCreate.nX, tCreate.nY))
				MissileSpawnFromArgs(&tCreate);
		}
	}
}

static BOOL __fastcall MissileOnHitExplodingArrow(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	int nRadius;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_EXPLODINGARROW);
#line 351
	D2ASSERT(ptStats);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 42;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	nRadius = ptStats->Param1;
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	MissileSpawnOnDisc(ptMissile, nX, nY, nRadius, MISSILE_265, 1);
	return TRUE;
}

static BOOL __fastcall MissileOnHitFreezingArrowExplode(UNIT *ptMissile, UNIT *ptTarget)
{
	int anX[8] = { 0, 1, 1, 1, 0, -1, -1, -1 };
	int anY[8] = { 1, 1, 0, -1, -1, -1, 0, 1 };
	int aanSet[3][5] = { { 4, 0, 1, 4, 5 }, { 4, 0, 2, 4, 6 }, { 3, 0, 3, 5, 0 } };
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nX;
	int nY;
	int nSet;
	int nTurn;
	int nCount;
	int *pnDir;
	int nDir;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_FREEZINGARROW);
#line 372
	D2ASSERT(ptStats);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 88;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	nSet = (int)D2CommonSeedRand(&ptMissile->tSeed, 3);
	nTurn = (int)D2CommonSeedRand(&ptMissile->tSeed, 8);
	if (aanSet[nSet][0] > 0)
	{
		nCount = aanSet[nSet][0];
		pnDir = &aanSet[nSet][1];
		do
		{
			nDir = (*pnDir + nTurn) % 8;
			ptOwner = ptMissile;
			if (ptMissile)
			{
				if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
					ptOwner = UnitFindReferenced(ptMissile);
				if (ptOwner)
				{
					MISSILE_CLEAR(tCreate);
					tCreate.dwFlags = 32;
					tCreate.hSource = ptOwner;
					tCreate.hSpawnLocation = ptMissile;
					tCreate.nDX = 0;
					tCreate.nDY = 0;
					tCreate.nLevel = 1;
					tCreate.dwMissile = 89;
					ptNew = MissileSpawnFromArgs(&tCreate);
					if (ptNew)
						D2CommonPathTurnToSquare(ptNew->ptPath, anX[nDir] + nX, anY[nDir] + nY, 0);
				}
			}
			pnDir++;
			nCount--;
		} while (nCount);
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitIceBreak(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	DWORD dwMissile;
	UNIT *ptNew;
	UNIT *ptOwner;
	int nX;
	int nY;

	if (ptTarget)
		return FALSE;
	dwMissile = 385;
	switch (D2CommonMissileGetClassId(ptMissile))
	{
	case 272:
		dwMissile = 344;
		break;
	case 273:
		dwMissile = 345;
		break;
	case 274:
		dwMissile = 345;
		break;
	}
	nY = (int)D2CommonUnitGetY(ptMissile);
	nX = (int)D2CommonUnitGetX(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.nLevel = 1;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.dwMissile = dwMissile;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			PATH *ptSrcPath = ptMissile->ptPath;
			PATH *ptDstPath = ptNew->ptPath;

			D2CommonPathSetFacingImmediate(ptDstPath, D2CommonPathGetFacingRaw((DWORD)ptSrcPath));
			D2CommonUnitSetMissileAnimRate(ptNew, 128);
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitOverlayLightningHit(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 1, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitMeteorCenter(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	DWORD dwSkill;
	int nLevel;
	int nX;
	int nY;
	int i;

	ptOwner = UnitFindReferenced(ptMissile);
	{
		int anFiveX[5] = { 0, 4, 0, -4, 0 };
		int anFiveY[5] = { 0, 0, 4, 0, -4 };
		int anX[18] = { 2, -2, 0, 0, -3, 0, 3, -1, 1, -1, 2, -4, -3, -1, 0, 1, 3, 4 };
		int anY[18] = { -2, -2, 2, 5, 3, 3, 3, 2, 1, -1, -1, -2, -2, -3, -4, -3, -3, -2 };
	dwSkill = ptMissile->dwClassId != 133 ? 56 : 171;
	nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	if (!ptOwner)
		return TRUE;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 16385;
	tCreate.hSource = ptOwner;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 103;
	for (i = 0; i < 5; i++)
	{
		tCreate.nX = anFiveX[i] + nX;
		tCreate.nY = anFiveY[i] + nY;
		MissileSpawnFromArgs(&tCreate);
	}
	tCreate.dwMissile = 154;
	tCreate.dwFlags = 32769;
	tCreate.nRange = D2CommonSkillsCalcParamThreeByLevel(dwSkill, nLevel);
	tCreate.nX = nX;
	tCreate.nY = nY;
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew && ptNew->field_84)
		DLightMapSetRadiusNow((LIGHT *)ptNew->field_84, 12);
	tCreate.dwFlags = 49153;
	tCreate.dwMissile = 105;
	for (i = 0; i < 3; i++)
	{
		tCreate.nX = anX[i] + nX;
		tCreate.nY = anY[i] + nY;
		MissileSpawnFromArgs(&tCreate);
	}
	tCreate.dwMissile = 104;
	for (; i < 18; i++)
	{
		tCreate.nX = anX[i] + nX;
		tCreate.nY = anY[i] + nY;
		MissileSpawnFromArgs(&tCreate);
	}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitBlizzard(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	DWORD dwMissile;
	UNIT *ptOwner;
	int nLevel;

	dwMissile = D2CommonSeedRand(&ptMissile->tSeed, 3) + 163;
	nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = dwMissile;
			MissileSpawnFromArgs(&tCreate);
			return TRUE;
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitMonBliz(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	DWORD dwMissile;
	UNIT *ptOwner;
	int nLevel;

	dwMissile = D2CommonSeedRand(&ptMissile->tSeed, 3) + 111;
	nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = dwMissile;
			MissileSpawnFromArgs(&tCreate);
			return TRUE;
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitOverlayNova(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 1, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitLightningFury(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNITFINDDATA tFound;
	UNITFINDARGS tQuery;
	UNIT *ptOwner;
	UNIT *ptOwnerAgain;
	UNIT *ptUnit;
	DWORD dwRoom;
	int nX;
	int nY;
	int nLevel;
	int nMade;
	int nMax;
	int i;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		for (i = 0; i < (int)(sizeof(tFound) / sizeof(DWORD)); i++)
			((DWORD *)&tFound)[i] = 0;
		ptOwnerAgain = UnitFindReferenced(ptMissile);
		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		for (i = 0; i < (int)(sizeof(tQuery) / sizeof(DWORD)); i++)
			((DWORD *)&tQuery)[i] = 0;
		tQuery.dwFlags = 8835;
		tQuery.hExcluded = ptOwnerAgain;
		tQuery.nX = nX;
		tQuery.nY = nY;
		tQuery.nDistance = (int)D2CommonSkillsGetTypeParamThree(SKILL_LIGHTNING_FURY);
		tQuery.pFieldPair = (void *)D2CommonFieldTblsAllocPair();
		D2CommonFieldTblsSetPair(tQuery.pFieldPair, nX, nY);
		dwRoom = (DWORD)D2CommonDungeonFindRoomGame(D2CommonUnitGetPathRoom(ptMissile), nX, nY);
		if (dwRoom)
		{
			D2CommonUnitFindsInit(0, &tFound, dwRoom, nX, nY, D2CommonSkillsGetTypeParamThree(SKILL_LIGHTNING_FURY), 0, &tQuery);
			tFound.dwFlags = 8835;
			D2CommonUnitFindsFindUnits(&tFound);
			D2CommonFieldTblsFreePair(tQuery.pFieldPair);
		}
		nLevel = (int)D2CommonMissileGetLevel(ptMissile);
		nMade = 0;
		nMax = D2CommonSkillsCalcParamOneByLevel(SKILL_LIGHTNING_FURY, nLevel);
		for (i = 0; i < tFound.nNumUnits && nMade < nMax; i++)
		{
			ptUnit = tFound.phUnitsArray[i];
			if (ptTarget == ptUnit)
				continue;
			if (!UnitTestSelectEnemy(ptOwner, ptUnit))
				continue;
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = 231;
			tCreate.nDX = (int)D2CommonUnitGetX(ptUnit);
			tCreate.nDY = (int)D2CommonUnitGetY(ptUnit);
			MissileSpawnFromArgs(&tCreate);
			nMade++; }
		D2CommonUnitFindsFreeArray(&tFound);
		return TRUE; }
	return TRUE;
}
static BOOL __fastcall MissileOnHitChainLightning(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	SKILLFINDTARGET tFind;
	UNIT *ptOwner;
	UNIT *ptHit;
	UNIT *ptNew;
	DWORD dwClass;
	DWORD dwSkill;
	int nCount;
	int nX;
	int nY;

	ptHit = ptTarget;
	ptOwner = UnitFindReferenced(ptMissile);
	nCount = (int)D2CommonMissileGetScratchFirst(ptMissile);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 1, 2, 0, 0, 0, 0, 0);
	dwClass = ptMissile->dwClassId;
	switch (dwClass)
	{
	case 232:
		dwSkill = 34;
		break;
	case 93:
		dwSkill = 53;
		break;
	default:
		return FALSE;
	}

	if (nCount <= 1 || !ptTarget || !ptOwner)
		return TRUE;
	MISSILE_CLEAR(tFind);
	tFind.dwUnitId = ptTarget->dwId;
	tFind.dwFlags = 3;
	tFind.hUnit = ptOwner;
	tFind.nX = nX;
	tFind.nY = nY;
	tFind.nRange = (int)D2CommonSkillsGetTypeParamOne(dwSkill);
	ptTarget = SkillsFindNextTarget(&tFind);
	if (!ptTarget || ptTarget == ptHit)
		return TRUE;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 33;
	tCreate.hSource = ptOwner;
	tCreate.hTarget = ptTarget;
	tCreate.dwMissile = dwClass;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nDX = (int)D2CommonUnitGetX(ptTarget);
	tCreate.nDY = (int)D2CommonUnitGetY(ptTarget);
	tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
	{
		D2CommonMissileSetScratchFirst(ptNew, nCount - 1);
		D2CommonMissileSetLastCollideUnit(ptNew, ptHit);
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitFistOfHeavensDelay(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNITFINDARGS tQuery;
	UNITFINDDATA tFound;
	UNIT *ptFrom;
	UNIT *ptOwner;
	DWORD eType;
	DWORD dwRoom;
	int nX;
	int nY;
	int nLevel;
	int nMax;
	int i;

	if (ptTarget)
		return FALSE;
	eType = D2CommonMissileGetScratchFirst(ptMissile);
	ptFrom = UnitGetFromId(D2CommonMissileGetScratchSecond(ptMissile), eType);
	if (!ptFrom)
		return FALSE;
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return FALSE;
	nX = (int)D2CommonUnitGetX(ptFrom);
	nY = (int)D2CommonUnitGetY(ptFrom);
	for (i = 0; i < (int)(sizeof(tQuery) / sizeof(DWORD)); i++)
		((DWORD *)&tQuery)[i] = 0;
	tQuery.dwFlags = 9859;
	tQuery.hExcluded = ptOwner;
	tQuery.nX = nX;
	tQuery.nY = nY;
	tQuery.nDistance = 20;
	tQuery.pFieldPair = (void *)D2CommonFieldTblsAllocPair();
	D2CommonFieldTblsSetPair(tQuery.pFieldPair, nX, nY);
	dwRoom = (DWORD)D2CommonDungeonFindRoomGame(D2CommonUnitGetPathRoom(ptMissile), nX, nY);
	if (!dwRoom)
		return FALSE;
	D2CommonUnitFindsInit(0, &tFound, dwRoom, nX, nY, 20, 0, &tQuery);
	tFound.dwFlags = 9859;
	D2CommonUnitFindsFindUnits(&tFound);
	nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 32;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptFrom;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 234;
	nMax = D2CommonSkillsCalcParamOneByLevel(SKILL_FIST_OF_THE_HEAVENS, nLevel);
	for (i = 0; i < tFound.nNumUnits && nMax > 0; i++)
	{
		if (UnitTestSelectEnemy(ptOwner, tFound.phUnitsArray[i]))
		{
			tCreate.nDX = (int)D2CommonUnitGetX(tFound.phUnitsArray[i]);
			tCreate.nDY = (int)D2CommonUnitGetY(tFound.phUnitsArray[i]);
			if (tCreate.nDX != nX || tCreate.nDY != nY)
				MissileSpawnFromArgs(&tCreate);
		}
	}
	D2CommonUnitFindsFreeArray(&tFound);
	D2CommonFieldTblsFreePair(tQuery.pFieldPair);
	return TRUE;
}

static BOOL __fastcall MissileOnHitFireBall(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	int nRadius;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_FIREBALL);
#line 791
	D2ASSERT(ptStats);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 42;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	nRadius = ptStats->Param1;
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	MissileSpawnOnDisc(ptMissile, nX, nY, nRadius, MISSILE_265, 1);
	return TRUE;
}

static BOOL __fastcall MissileOnHitFirehead(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	int nRadius;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_FIREHEAD);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 42;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	nRadius = ptStats->Param1;
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	MissileSpawnOnDisc(ptMissile, nX, nY, nRadius, MISSILE_265, 1);
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 151, 2, 0, 0, 0, 0, 0);
	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner && ptTarget)
		GfxUnitAddOverlay(ptOwner, 168, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

void __fastcall MissileSpawnRing(UNIT *ptUnit, DWORD dwMissile, int nKind)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	int nStep;
	int i;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(dwMissile);
	int anX[16] = { 0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1 };
	int anY[16] = { 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2 };
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 31;
	tCreate.hSource = UnitFindReferenced(ptUnit);
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwMissile = dwMissile;
	tCreate.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.nVelocity = ptStats->Param1 << 7;
	tCreate.nLevel = (int)D2CommonMissileGetLevel(ptUnit);
	tCreate.nSubLoops = tCreate.nLevel - 1;
	for (i = 0; i < 16; i += 2)
	{
		tCreate.nDX = anX[i];
		tCreate.nDY = anY[i];
		MissileSpawnFromArgs(&tCreate);
	}
	tCreate.nVelocity = ptStats->Param2 << 7;
	nStep = 2;
	if (nKind != 2)
	{
		if (nKind != 3)
			return;
		nStep = 1;
	}
	for (i = 0; i < 15; i += nStep)
	{
		tCreate.nDX = anX[i + 1];
		tCreate.nDY = anY[i + 1];
		MissileSpawnFromArgs(&tCreate);
	}
}

static BOOL __fastcall MissileOnHitPlagueJavelin(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRing(ptMissile, MISSILE_PLAGUEJAVCLOUD, 3);
	return TRUE;
}

static BOOL __fastcall MissileOnHitOilPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 29;
			MissileSpawnFromArgs(&tCreate);
			return TRUE;
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitExplosivePotion(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 42;
			MissileSpawnFromArgs(&tCreate);
			return TRUE;
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitFulminatingPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	DWORD dwMissile;
	UNIT *ptOwner;
	UNIT *ptSpawned;

	dwMissile = D2CommonSeedRand(&ptMissile->tSeed, 3) + 52;
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 51;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	ptOwner = ptMissile;
	if (ptMissile && ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
		ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		ptSpawned = NULL;
	else
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 32;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nDX = 0;
		tCreate.nDY = 0;
		tCreate.nLevel = 1;
		tCreate.dwMissile = dwMissile;
		ptSpawned = MissileSpawnFromArgs(&tCreate);
	}
	UnitSetDead(ptSpawned);
	return TRUE;
}

static BOOL __fastcall MissileOnHitRancidGasPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRing(ptMissile, MISSILE_RANCIDGASCLOUD, 1);
	return TRUE;
}

static BOOL __fastcall MissileOnHitChokingGasPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRing(ptMissile, MISSILE_CHOKINGGASCLOUD, 2);
	return TRUE;
}

static BOOL __fastcall MissileOnHitStranglingGasPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRing(ptMissile, MISSILE_STRANGLINGGASCLOUD, 3);
	return TRUE;
}

void __fastcall MissileSpawnRingOfEight(UNIT *ptUnit, DWORD dwMissile, DWORD dwUnused3)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	int i;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(dwMissile);
	int anX[8] = { 0, 2, 2, 2, 0, -2, -2, -2 };
	int anY[8] = { 2, 2, 0, -2, -2, -2, 0, 2 };
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 31;
	tCreate.hSource = UnitFindReferenced(ptUnit);
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwMissile = dwMissile;
	tCreate.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.nVelocity = ptStats->Param1 << 7;
	tCreate.nLevel = (int)D2CommonMissileGetLevel(ptUnit);
	tCreate.nSubLoops = tCreate.nLevel - 1;
	for (i = 0; i < 8; i++)
	{
		tCreate.nDX = anX[i];
		tCreate.nDY = anY[i];
		MissileSpawnFromArgs(&tCreate);
	}
}

static BOOL __fastcall MissileOnHitPantherPotGreen(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRingOfEight(ptMissile, MISSILE_RANCIDGASCLOUD, 1);
	return TRUE;
}

static BOOL __fastcall MissileOnHitGrimWard(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	DWORD dwMissile;
	int nLevel;

	ptOwner = UnitFindReferenced(ptMissile);
	nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	if (!ptOwner)
		return TRUE;
	dwMissile = ptMissile->dwClassId + 1;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 1;
	tCreate.hSource = ptOwner;
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = nLevel;
	tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
	tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
	switch (dwMissile)
	{
	case 250:
	case 253:
	case 256:
		tCreate.dwFlags |= 32768;
		tCreate.nRange = D2CommonSkillsCalcParamThreeByLevel(SKILL_GRIM_WARD, nLevel);
		break;
	}
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
		D2CommonPathSetFacingImmediate(ptNew->ptPath, D2CommonPathGetFacingRaw((DWORD)ptMissile->ptPath));
	return TRUE;
}

#define MISSILE_CIRCLE_A \
	{ 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, \
	  -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, \
	  -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29 }
#define MISSILE_CIRCLE_B \
	{ 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, \
	  16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, \
	  -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2 }

static void __fastcall MissileUpdateFrozenOrb(UNIT *ptMissile)
{
	static const int nDirections = 64;
	int anA[64] = MISSILE_CIRCLE_A;
	int anB[64] = MISSILE_CIRCLE_B;
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	int nDirection;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 2;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
		tCreate.dwMissile = 261;
		nDirection = (int)D2CommonMissileGetScratchFirst(ptMissile);
#line 1064
		D2ASSERT(nDirection < nDirections);
#line 1065
		D2ASSERT(nDirection >= 0);
		tCreate.nDX = anA[nDirection];
		tCreate.nDY = anB[nDirection];
		MissileSpawnFromArgs(&tCreate);
		D2CommonMissileSetScratchFirst(ptMissile, (nDirection + 19) % 64);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateFrozenOrbNova(UNIT *ptMissile)
{
	PATH *hPath;
	int nCount;
	int nA;
	int nB;
	int nOldA;
	int nNegB;
	int nY;

	nCount = (int)D2CommonMissileCalcRangeUsed(ptMissile);
	if (nCount < 6 && nCount % 2 == 0)
	{
		hPath = ptMissile->ptPath;
		nA = (int)D2CommonMissileGetScratchFirst(ptMissile);
		nB = (int)D2CommonMissileGetScratchSecond(ptMissile);
		if (nA > 0)
		{
			if (nB > 0)
				nNegB = -nB;
			else
				nNegB = -nB;
		}
		else
			nNegB = -nB;
		nOldA = nA;
		nA = (nA + nNegB) / 2;
		nB = (nOldA + nB) / 2;
		nY = (int)D2CommonUnitGetY(ptMissile) + nB;

		D2CommonPathSetTargetCoord(hPath, ((int)D2CommonUnitGetX(ptMissile) + nA), nY);
		D2CommonPathCompute(hPath, ptMissile);
		D2CommonMissileSetScratchFirst(ptMissile, nA);
		D2CommonMissileSetScratchSecond(ptMissile, nB);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitFrozenOrb(UNIT *ptMissile, UNIT *ptTarget)
{
	int anA[64] = MISSILE_CIRCLE_A;
	int anB[64] = MISSILE_CIRCLE_B;
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	int i;

	if (ptTarget)
		return TRUE;
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return TRUE;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 2;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptMissile;
	tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	tCreate.dwMissile = 262;
	for (i = 0; i < 64; i += 4)
	{
		tCreate.nDX = anA[i];
		tCreate.nDY = anB[i];
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			D2CommonMissileSetScratchFirst(ptNew, anA[i]);
			D2CommonMissileSetScratchSecond(ptNew, anB[i]);
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitHolyBolt(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MONSTATS *ptMonStats;
	UNIT *ptOwner;
	BOOL fOwner;

	fOwner = TRUE;
	if (ptTarget)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (!ptOwner)
			fOwner = FALSE;
		switch (ptTarget->eType)
		{
		case UNIT_PLAYER:
			break;
		case UNIT_MONSTER:
			ptMonStats = (MONSTATS *)D2CommonMonsterTblsGetStats(ptTarget->dwClassId);
			if (ptMonStats->bLUndead || ptMonStats->bHUndead)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
				tCreate.dwMissile = 204;
				if (fOwner)
					MissileSpawnFromArgs(&tCreate);
				return TRUE;
			}
			break;
		default:
			return FALSE;
		}
		if (ptOwner && ptOwner->eType == UNIT_PLAYER && (UnitTestSelectPet(ptOwner, ptTarget) || UnitTestSelectAlly(ptOwner, ptTarget)))
		{
			GfxUnitAddOverlay(ptTarget, 26, 2, 0, 0, 0, 0, 0);
			return TRUE;
		}
		return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitWarcry(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		UnitAddOverlay(ptTarget, 54, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitOverlayChargedBolt(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 1, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitImmolationArrow(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnFireOnDisc(ptMissile, (int)D2CommonSkillsGetTypeParamOne(SKILL_IMMOLATION_ARROW), 0);
	return TRUE;
}

static void __fastcall MissileSpawnFireOnDisc(UNIT *ptMissile, int nRadius, int nRange)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	DWORD dwPair;
	DWORD dwRoom;
	BOOL fMasked;
	int nX;
	int nY;
	int nRadiusSq;
	int nA;
	int nB;
	int nAtY;
	int nPosX;
	int nPosY;

	dwPair = (DWORD)D2CommonFieldTblsAllocPair();
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	nRadiusSq = nRadius * nRadius;
	D2CommonFieldTblsSetPair(dwPair, nX, nY);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 1;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (nRange)
		tCreate.dwFlags |= 32768;
	dwRoom = D2CommonUnitGetPathRoom(ptMissile);
	for (nA = -nRadius; nA <= nRadius; nA++)
	{
		for (nB = -nRadius; nB <= nRadius; nB++)
		{
			nAtY = nB + nY;
			nPosY = nAtY;
			nPosX = nA + nX;
			if (!dwRoom)
				continue;
			if (nB * nB + nA * nA > nRadiusSq)
				continue;
			fMasked = FALSE;
			while (D2CommonFieldTblsStep(dwPair, &nPosX, &nPosY))
			{
				if (D2CommonCollisnTestPoint(dwRoom, nPosX, nPosY, 4) == 4)
				{
					fMasked = TRUE;
					break;
				}
			}
			if (fMasked)
				continue;
			dwRoom = (DWORD)D2CommonDungeonFindRoomGame(dwRoom, nA + nX, nAtY);
			if (!dwRoom)
				continue;
			if (D2CommonDungeonRoomIsTown(dwRoom))
				continue;
			if (nRange)
				tCreate.nRange = (int)D2CommonSeedRand(ptSeed, 25) + nRange - 12;
			switch (D2CommonSeedRand(ptSeed, 3))
			{
			case 0:
				tCreate.dwMissile = 69;
				break;
			case 1:
				tCreate.dwMissile = 104;
				break;
			case 2:
				tCreate.dwMissile = 105;
				break;
			}
			tCreate.nX = nA + nX;
			tCreate.nY = nAtY;
			if (D2CommonSeedRand(ptSeed, 4))
				MissileSpawnFromArgs(&tCreate);
		}
	}
	D2CommonFieldTblsFreePair(dwPair);
}

static void __fastcall MissileUpdateKillAtAnimEnd(UNIT *ptMissile)
{
	if (D2CommonUnitTestAnimComplete(ptMissile))
	{
		UnitSetDead(ptMissile);
		UnitDestroyLight(ptMissile);
		return;
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateStopAtAnimEnd(UNIT *ptMissile)
{
	if (D2CommonUnitTestAnimComplete(ptMissile))
	{
		UnitSetDead(ptMissile);
		D2CommonPathSetVelocity(ptMissile->ptPath, 0);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitBoneSpear(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	if (ptTarget)
	{
		ptOwner = ptMissile;
		if (ptMissile)
		{
			if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
				ptOwner = UnitFindReferenced(ptMissile);
			if (ptOwner)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.dwFlags = 32;
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nDX = 0;
				tCreate.nDY = 0;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 204;
				MissileSpawnFromArgs(&tCreate);
			}
		}
		return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitBoneSpirit(UNIT *ptMissile, UNIT *ptTarget)
{
	SKILLFINDTARGET tFind;
	MISSILESTXT *ptStats;
	PATH *hPath;
	UNIT *ptOwner;
	UNIT *ptNext;
	DWORD dwRoom;
	DWORD dwBits;
	DWORD dwWay;
	int nReach;
	int nRange;
	int nDist;
	int nX;
	int nY;
	int i;

	hPath = ptMissile->ptPath;
	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner && !UnitIsDead(ptOwner))
	{
		dwRoom = D2CommonUnitGetPathRoom(ptMissile);
		if (!(dwRoom && D2CommonDungeonRoomIsTown(dwRoom)) && (ptTarget || !(D2CommonMissileGetScratchFirst(ptMissile) & 4)))
		{
			dwBits = D2CommonMissileGetScratchFirst(ptMissile);
			if (dwBits & 1)
			{
				if (ptTarget && ptTarget != (UNIT *)D2CommonPathGetTarget(hPath))
					return FALSE;
			}
			else if (dwBits & 2)
			{
				if ((int)D2CommonMissileGetRangeLeft(ptMissile) <= 0)
				{
				if (!(D2CommonMissileGetScratchFirst(ptMissile) & 4))
				{
					ptOwner = UnitFindReferenced(ptMissile);
					if (ptOwner)
					{
						switch (ptMissile->dwClassId)
						{
						case 86:
							nReach = (int)D2CommonSkillsGetTypeParamOne(22);
							break;
						case 193:
							nReach = (int)D2CommonSkillsGetTypeParamOne(93);
							break;
						case 329:
							nReach = (int)D2CommonSkillsGetTypeParamOne(211);
							break;
						default:
							return TRUE;
						}
							for (i = 0; i < (int)(sizeof(tFind) / sizeof(DWORD)); i++)
								((DWORD *)&tFind)[i] = 0;
							tFind.dwFlags = 3;
							tFind.hUnit = ptOwner;
							tFind.dwUnitId = 0xFFFFFFFF;
							tFind.nX = (int)D2CommonUnitGetX(ptMissile);
							tFind.nY = (int)D2CommonUnitGetY(ptMissile);
							tFind.nRange = nReach;
							ptNext = SkillsFindNextTarget(&tFind);
							ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
							hPath = ptMissile->ptPath;
							if (!(ptNext && UnitIsDead(ptNext)))
						{
								nRange = ((int)D2CommonMissileGetLevel(ptMissile) - 1) * ptStats->LevRange + ptStats->Range;
								D2CommonMissileSetRange(ptMissile, nRange);
								D2CommonMissileSetRangeLeft(ptMissile, nRange);
								if (ptNext)
								{
									D2CommonPathSetTarget(hPath, ptNext);
									D2CommonMissileSetScratchFirst(ptMissile, 5);
									nDist = (int)D2CommonUnitGetProximityMetric(ptMissile, ptNext);
								}
								else
								{
									dwWay = D2CommonMissileGetScratchSecond(ptMissile);
									nX = (int)D2CommonUnitGetX(ptMissile) + (short)dwWay;
									nY = (int)D2CommonUnitGetY(ptMissile) + (short)(dwWay >> 16);
									D2CommonPathSetTargetCoord(hPath, nX, nY);
									D2CommonMissileSetScratchFirst(ptMissile, 6);
									nDist = D2CommonUnitUtilGetDistance(ptMissile, nX, nY);
								}
								if (nDist < 25)
									D2CommonPathCompute(hPath, ptMissile);
						}
						return FALSE;
					}
				}
				}
				else
				{
					if (D2CommonMissileGetScratchFirst(ptMissile) & 4)
						return TRUE;
					return FALSE;
				}
			}
		}
	}
	return TRUE;
}

static void __fastcall MissileUpdateBoneSpirit(UNIT *ptMissile)
{
	PATH *hPath;
	UNIT *ptOwner;
	UNIT *ptTarget;
	int nDist;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner || UnitIsDead(ptOwner) || D2CommonDungeonRoomIsTown(D2CommonUnitGetPathRoom(ptMissile)))
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if (D2CommonMissileGetScratchFirst(ptMissile) & 1)
	{
		UnitModeRemoveStaleTarget(ptMissile);
		hPath = ptMissile->ptPath;
		ptTarget = (UNIT *)D2CommonPathGetTarget(hPath);
		if (ptTarget && !UnitIsDead(ptTarget) && UnitTestSelectEnemy(ptOwner, ptTarget) && (int)D2CommonMissileGetRangeLeft(ptMissile) % 5 == 0)
		{
			nDist = (int)D2CommonUnitGetProximityMetric(ptMissile, ptTarget);
			if (nDist > 3 && nDist < 25)
				D2CommonPathCompute(hPath, ptMissile);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdatePoisonJav(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	int nLevel;

	if (D2CommonStepTestSquareCrossed(ptMissile->ptPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8205;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.hSpawnLocation = ptMissile;
		tCreate.dwMissile = 39;
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		nLevel = (int)D2CommonMissileGetLevel(ptMissile);
		tCreate.nSubLoops = nLevel + nLevel - 2;
		tCreate.nLevel = nLevel;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdatePoisonJavCloud(UNIT *ptMissile)
{
	MissileSpawnScattered(ptMissile, 24, 1, 6, MISSILE_POISONPUFF);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileSpawnScattered(UNIT *ptMissile, DWORD dwOneIn, int nCount, int nSpread, DWORD dwMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	int nX;
	int nY;
	int nDX;
	int nDY;
	DWORD dwBound; UNIT *ptOwner;
	int i;

	if (dwOneIn && D2CommonSeedRand(&ptMissile->tSeed, dwOneIn) && D2CommonMissileGetRangeLeft(ptMissile))
		return;
	ptOwner = UnitFindReferenced(ptMissile); MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 32;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptMissile;
	tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	tCreate.dwMissile = dwMissile;
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (nCount <= 0)
		return;
	dwBound = (DWORD)(nSpread + nSpread);
	i = nCount;
	do
	{
		nDX = (int)(dwBound ? D2CommonSeedRand(ptSeed, dwBound) : 0) - nSpread;
		nDY = (int)(dwBound ? D2CommonSeedRand(ptSeed, dwBound) : 0) - nSpread;
		if (nDX < 0)
			nDX -= nSpread;
		else
			nDX += nSpread;
		if (nDY < 0)
			nDY -= nSpread;
		else
			nDY += nSpread;
		tCreate.nDX = nDX + nX;
		tCreate.nDY = nDY + nY;
		MissileSpawnFromArgs(&tCreate);
		i--;
	} while (i);
}

static void __fastcall MissileUpdateChillBloodCloud(UNIT *ptMissile)
{
	MissileSpawnScattered(ptMissile, 6, 2, 6, MISSILE_CHILLBLOODPUFF);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateFirewallMaker(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	PATH *hPath;
	DWORD dwA;
	DWORD dwB;
	int nX;
	int nY;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if (D2CommonStepTestSquareCrossed(ptMissile->ptPath))
	{
		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
		if (ptMissile->dwClassId != 130)
		{
			switch (D2CommonSeedRand(&ptMissile->tSeed, 3))
			{
			case 0:
				tCreate.dwMissile = 104;
				break;
			case 1:
				tCreate.dwMissile = 105;
				break;
			case 2:
				tCreate.dwMissile = 69;
				break;
			}
		}
		else
		{
			tCreate.dwMissile = tCreate.hSource->dwClassId != 45 ? 131 : 331;
		}
		if (D2CommonSeedRand(&ptMissile->tSeed, 4))
			tCreate.dwFlags |= 16384;
		tCreate.nDX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nDY = (int)D2CommonUnitGetY(ptMissile);
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			dwA = D2CommonUnitGetXFixed(ptMissile);
			dwB = D2CommonUnitGetYFixed(ptMissile);
			hPath = ptNew->ptPath;
			D2CommonPathSetRawX(hPath, dwA);
			D2CommonPathSetRawY(hPath, dwB);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateChainLightning(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	PATH *hPath;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	hPath = ptMissile->ptPath;
	if ((int)D2CommonMissileCalcRangeUsed(ptMissile) >= (int)ptStats->InitSteps && D2CommonStepTestSquareCrossed(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
		tCreate.dwMissile = 99;
		tCreate.nSubLoops = 3;
		tCreate.pfnModify = MissileCreateTrailParticle;
		tCreate.dwModifyArg = (DWORD)ptMissile;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileCreateTrailParticle(UNIT *ptMissile, DWORD dwFrom)
{
	UNIT *ptFrom = (UNIT *)dwFrom;
	MISSILESTXT *ptStats;
	PATH *hPathFrom;
	PATH *hPath;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
	hPathFrom = ptFrom->ptPath;
	ParticleSetPlace(ptMissile, 0, 0, (int)D2CommonSeedRand(&ptFrom->tSeed, 16) - 8);
	hPath = ptMissile->ptPath;
	D2CommonPathSetFacingImmediate(hPath, D2CommonPathGetFacingRaw((DWORD)hPathFrom));
	D2CommonPathSetFacingFree(hPath, 0);
	DWORD dwLen = ptStats->AnimLen;
	ptMissile->nAnimPos = (dwLen ? D2CommonSeedRand(&ptMissile->tSeed, dwLen) : 0) << 8;
}

static void __fastcall MissileUpdateBoneSpear(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptNew;
	PATH *hPath;
	PATH *hPathNew;
	DWORD dwA;
	DWORD dwB;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	hPath = ptMissile->ptPath;
	if ((int)D2CommonMissileCalcRangeUsed(ptMissile) >= (int)ptStats->InitSteps && D2CommonStepTestSquareCrossed(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
		tCreate.dwMissile = 248;
		tCreate.nSubLoops = 3;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			hPathNew = ptNew->ptPath;
			D2CommonPathSetFacingImmediate(hPathNew, D2CommonPathGetFacingRaw((DWORD)ptMissile->ptPath));
			dwA = D2CommonUnitGetXFixed(ptMissile);
			dwB = D2CommonUnitGetYFixed(ptMissile);
			D2CommonPathSetRawX(hPathNew, dwA);
			D2CommonPathSetRawY(hPathNew, dwB);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateMonsterLight(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	PATH *hPath;
	UNIT *ptOwner;
	DWORD dwMissile;
	int nX;
	int nY;

	hPath = ptMissile->ptPath;
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	dwMissile = 99;
	if (ptOwner && D2CommonMonsterUnitGetTypeLocalIndex(ptOwner) == 238)
		dwMissile = 258;
	if (D2CommonStepTestSquareCrossed(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
		tCreate.dwMissile = dwMissile;
		tCreate.nSubLoops = 3;
		tCreate.pfnModify = MissileCreateTrailParticle;
		tCreate.dwModifyArg = (DWORD)ptMissile;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBRDeathControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nWait;
	int nSteps;

	ptOwner = UnitFindReferenced(ptMissile);
	nWait = (int)D2CommonMissileGetScratchFirst(ptMissile);
	if (ptOwner)
	{
		if (!nWait)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptOwner;
			ptSeed = (D2SEED *)&ptMissile->tSeed;
			tCreate.dwFlags = 2;
			tCreate.dwMissile = 285;
			tCreate.nLevel = 1;
			tCreate.nDX = 20 - (int)D2CommonSeedRand(ptSeed, 40);
			tCreate.nDY = 20 - (int)D2CommonSeedRand(ptSeed, 40);
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = (int)D2CommonSeedRand(ptSeed, 19) + 1;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
			{
				D2CommonMissileSetScratchFirst(ptNew, tCreate.nDX);
				D2CommonMissileSetScratchSecond(ptNew, tCreate.nDY);
			}
			nSteps = (int)D2CommonMissileCalcRangeUsed(ptMissile);
			if (nSteps < 125)
				nWait = 25;
			else if (nSteps < 175)
				nWait = 10;
			else
				nWait = nSteps < 300 ? 3 : 15;
		}
		D2CommonMissileSetScratchFirst(ptMissile, nWait - 1);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBRDeathLightning(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	PATH *hPath;
	UNIT *ptOwner;
	int nA;
	int nB;
	int nNewA;
	int nNewB;
	int nX;
	int nY;

	ptOwner = UnitFindReferenced(ptMissile);
	hPath = ptMissile->ptPath;
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	if (D2CommonStepTestSquareCrossed(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 286;
		tCreate.pfnModify = MissileCreateTrailParticle;
		tCreate.dwModifyArg = (DWORD)ptMissile;
		MissileSpawnFromArgs(&tCreate);
	}
	if ((int)D2CommonMissileCalcRangeUsed(ptMissile) % 3 == 0)
	{
		nA = (int)D2CommonMissileGetScratchFirst(ptMissile);
		nB = (int)D2CommonMissileGetScratchSecond(ptMissile);
		if (D2CommonSeedRand(&ptMissile->tSeed, 2))
		{
			nNewA = nA - nB;
			nNewB = nB + nA;
		}
		else
		{
			nNewA = nB + nA;
			nNewB = nB - nA;
		}
		nNewA = (nNewA * 3) / 4;
		nNewB = (nNewB * 3) / 4;
		nY = (int)D2CommonUnitGetY(ptMissile) + nNewB;

		D2CommonPathSetTargetCoord(hPath, ((int)D2CommonUnitGetX(ptMissile) + nNewA), nY);
		D2CommonPathCompute(hPath, ptMissile);
		D2CommonMissileSetScratchFirst(ptMissile, nNewA);
		D2CommonMissileSetScratchSecond(ptMissile, nNewB);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateMephistoDeath(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nWait;
	int nCount;

	ptOwner = UnitFindReferenced(ptMissile);
	nWait = (int)D2CommonMissileGetScratchFirst(ptMissile);
	nCount = (int)D2CommonMissileGetScratchSecond(ptMissile);
	if (ptOwner)
	{
		if (!nWait)
		{
			MissileSpawnToDrawnPlace(ptOwner, ptMissile, MISSILE_MEPHISTOFIREWALLMAKER);
			nWait = 16;
		}
		nWait--;
		D2CommonMissileSetScratchFirst(ptMissile, nWait);
		if (!nCount)
		{
			MISSILE_CLEAR(tCreate);
			ptSeed = (D2SEED *)&ptMissile->tSeed;
			tCreate.dwFlags = 258;
			tCreate.dwMissile = 302;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nLevel = (int)D2CommonSeedRand(ptSeed, 5) + 1;
			tCreate.nDX = 20 - (int)D2CommonSeedRand(ptSeed, 40);
			tCreate.nDY = 20 - (int)D2CommonSeedRand(ptSeed, 40);
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = (int)D2CommonSeedRand(ptSeed, 19) + 1;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
				D2CommonMissileSetScratchFirst(ptNew, D2CommonSeedRand(ptSeed, 5));
			nCount = 4;
		}
		nCount--;
		D2CommonMissileSetScratchSecond(ptMissile, nCount);
	}
	MissileUpdateDefault(ptMissile);
}

static UNIT * __fastcall MissileSpawnToDrawnPlace(UNIT *ptOwner, UNIT *ptFrom, DWORD dwMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptNew;

	MISSILE_CLEAR(tCreate);
	tCreate.hSource = ptOwner;
	ptSeed = (D2SEED *)&ptFrom->tSeed;
	tCreate.hSpawnLocation = ptFrom;
	tCreate.dwFlags = 2;
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = 1;
	tCreate.nDX = 20 - (int)D2CommonSeedRand(ptSeed, 40);
	tCreate.nDY = 20 - (int)D2CommonSeedRand(ptSeed, 40);
	if (!tCreate.nDX && !tCreate.nDY)
		tCreate.nDX = (int)D2CommonSeedRand(ptSeed, 19) + 1;
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
	{
		D2CommonMissileSetScratchFirst(ptNew, tCreate.nDX);
		D2CommonMissileSetScratchSecond(ptNew, tCreate.nDY);
	}
	return ptNew;
}

static void __fastcall MissileUpdateMephistoFirewall(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	PATH *hPath;
	UNIT *ptOwner;
	int nA;
	int nB;
	int nNewA;
	int nNewB;
	int nX;
	int nY;

	ptOwner = UnitFindReferenced(ptMissile);
	hPath = ptMissile->ptPath;
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	if (D2CommonStepTestSquareCrossed(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 301;
		MissileSpawnFromArgs(&tCreate);
	}
	if ((int)D2CommonMissileCalcRangeUsed(ptMissile) % 4 == 0)
	{
		nA = (int)D2CommonMissileGetScratchFirst(ptMissile);
		nB = (int)D2CommonMissileGetScratchSecond(ptMissile);
		switch (D2CommonSeedRand(&ptMissile->tSeed, 4))
		{
		case 0:
			nNewA = ((nA - nB) * 3) / 4;
			nNewB = ((nB + nA) * 3) / 4;
			break;
		case 2:
			nNewA = ((nB + nA) * 3) / 4;
			nNewB = ((nB - nA) * 3) / 4;
			break;
		default:
			nNewA = nA;
			nNewB = nB;
			break;
		}
		nY = (int)D2CommonUnitGetY(ptMissile) + nNewB;

		D2CommonPathSetTargetCoord(hPath, ((int)D2CommonUnitGetX(ptMissile) + nNewA), nY);
		D2CommonPathCompute(hPath, ptMissile);
		D2CommonMissileSetScratchFirst(ptMissile, nNewA);
		D2CommonMissileSetScratchSecond(ptMissile, nNewB);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateMephistoNoDraw(UNIT *ptMissile)
{
	int anX[4] = { -1, 0, 1, 0 };
	int anY[4] = { 0, -1, 0, 1 };
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	int nX;
	int nY;
	int i;

	if (D2CommonMissileCalcRangeUsed(ptMissile) == 15)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			nX = (int)D2CommonUnitGetX(ptOwner);
			nY = (int)D2CommonUnitGetY(ptOwner);
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 8193;
			tCreate.hSource = ptOwner;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 115;
			for (i = 0; i < 4; i++)
			{
				tCreate.nX = anX[i] + nX;
				tCreate.nY = anY[i] + nY;
				MissileSpawnFromArgs(&tCreate);
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateAndyControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nSteps;
	int nSize;
	int nRange;
	int nLow;
	int nSpread;
	int nCount;
	int i;
	int nReach;
	int nA;
	int nB;
	int nDX;
	int nDY;
	DWORD dwThird;

	ptOwner = UnitFindReferenced(ptMissile);
	nSteps = (int)D2CommonMissileCalcRangeUsed(ptMissile);
	if (ptOwner)
	{
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		if (nSteps > 10)
		{
			if (nSteps < 30)
			{
				nSize = 1;
			}
			else if (nSteps < 85)
			{
				nSize = (nSteps - 15) / 4;
			}
			else
			{
				nRange = ((MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_ANDYCONTROL0))->Range;
				nLow = nRange - 50;
				if (nSteps < nLow)
					nSize = 12;
				else if (nSteps < nRange)
					nSize = 12 - (nSteps - nLow) / 4;
				else
					nSize = 1;
			}
			nSpread = nSize * 7;
			nCount = nSpread <= 8 ? nSpread : 8;
			for (i = 0; i < nCount; i++)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 311;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					nA = nSpread / 2 - (int)(nSpread ? D2CommonSeedRand(ptSeed, nSpread) : 0);
					nB = (int)(nSpread ? D2CommonSeedRand(ptSeed, nSpread) : 0);
					dwThird = D2CommonSeedRand(ptSeed, 6);
					ParticleCreateOnUnit(ptNew);
					ParticleSetPlace(ptNew, nA, nSpread / 2 - nB, -30);
					ParticleSetSpeed(ptNew, 0, 0, dwThird, 1);
					ParticleSetAcceleration(ptNew, 0, 0, 3, 1);
				}
			}
			if (nSteps % 2 == 0)
			{
				if (nSize >= 3 || nSteps % 16 == 0)
				{
					if (nSize >= 3)
					{
						if (nSize < 6)
							nReach = 2;
						else
							nReach = (nSize >= 9) + 3;
						nDX = nReach / 2 - (int)D2CommonSeedRand(ptSeed, nReach);
						nDY = nReach / 2 - (int)(nReach ? D2CommonSeedRand(ptSeed, nReach) : 0);
					}
					else
					{
						nDX = 0;
						nDY = 0;
					}

					MISSILE_CLEAR(tCreate);
					tCreate.dwFlags = 1;
					tCreate.hSource = ptOwner;
					tCreate.nLevel = 1;
					tCreate.dwMissile = 310;
					tCreate.nX = (int)D2CommonUnitGetX(ptMissile) + nDX;
					tCreate.nY = (int)D2CommonUnitGetY(ptMissile) + nDY;
					MissileSpawnFromArgs(&tCreate);
				}
			}
			if (nSteps == 315)
				SoundInstCreateOrReuse(438, ptOwner, 0, 0, 0);
		}
		if (nSteps % 25 == 0)
			MissileSpawnToDrawnPlace(ptOwner, ptMissile, MISSILE_ANDYFIREWALLMAKER);
		if (nSteps == 90)
		{
			ViewStartShake(8, 2000, 3000, 2000);
		}
		else if (nSteps > 115 && nSteps < 315)
		{
			if (nSteps > 200 && nSteps < 225)
			{
				MissileSpawnAndyFallingDebris(ptOwner, ptMissile, 8);
				MissileSpawnAndyFallingDebris(ptOwner, ptMissile, 8);
			}
			else if (nSteps % 4 == 0)
			{
				MissileSpawnAndyFallingDebris(ptOwner, ptMissile, 40);
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileSpawnAndyFallingDebris(UNIT *ptOwner, UNIT *ptFrom, int nSpread)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;
	DWORD dwRoom;
	DWORD dwDraw;
	int nSpreadSq;
	int nX;
	int nY;
	int i;

	ptNew = NULL;
	dwDraw = D2CommonSeedRand(&ptFrom->tSeed, 3);
	MISSILE_CLEAR(tCreate);
	tCreate.dwMissile = dwDraw + 312;
	tCreate.dwFlags = 1;
	tCreate.nLevel = 1;
	tCreate.hSource = ptOwner;
	nSpreadSq = nSpread * nSpread;
	for (i = 0; i < 4 && !ptNew; i++)
	{
		nX = nSpread / 2 - (int)(nSpread ? D2CommonSeedRand(&ptFrom->tSeed, nSpread) : 0);
		nY = nSpread / 2 - (int)(nSpread ? D2CommonSeedRand(&ptFrom->tSeed, nSpread) : 0);
		if (nY * nY + nX * nX >= nSpreadSq)
			continue;
		nX += (int)D2CommonUnitGetX(ptFrom);
		nY += (int)D2CommonUnitGetY(ptFrom);
		dwRoom = D2CommonUnitGetPathRoom(ptFrom);
		if (!dwRoom)
			continue;
		dwRoom = (DWORD)D2CommonDungeonFindRoomGame(dwRoom, nX, nY);
		if (!dwRoom)
			continue;
		if (D2CommonCollisnTestPatternAnyRaw(dwRoom, nX, nY, 0, 1))
			continue;
		tCreate.nX = nX;
		tCreate.nY = nY;
		ptNew = MissileSpawnFromArgs(&tCreate);
	}
	if (!ptNew)
		return;
	ParticleCreateOnUnit(ptNew);
	if (nSpread == 8)
	{
		ParticleSetPlace(ptNew, 0, 0, 400);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-50, 1);
	}
	else
	{
		ParticleSetPlace(ptNew, 0, 0, 200);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-25, 1);
	}
}

static BOOL __fastcall MissileOnHitAndyFallingDebris(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	DWORD dwDraw;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner && ptMissile)
	{
		dwDraw = D2CommonSeedRand(&ptMissile->tSeed, 5);
		MISSILE_CLEAR(tCreate);
		tCreate.dwMissile = dwDraw + 315;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = 1;
		MissileSpawnFromArgs(&tCreate);
		return TRUE;
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitMephistoFlyingRocks(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	int nCount;
	int i;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return TRUE;
	nCount = (int)D2CommonMissileGetScratchFirst(ptMissile);
	if (nCount > 0)
	{
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		i = nCount;
		do {
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 258;
			tCreate.dwMissile = 304;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nLevel = (int)D2CommonSeedRand(ptSeed, 5) + 1;
			tCreate.nDX = 20 - (int)D2CommonSeedRand(ptSeed, 40);
			tCreate.nDY = 20 - (int)D2CommonSeedRand(ptSeed, 40);
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = (int)D2CommonSeedRand(ptSeed, 19) + 1;
			MissileSpawnFromArgs(&tCreate);
			i--;
		} while (i);
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitMephistoNoDraw(UNIT *ptMissile, UNIT *ptTarget)
{
	UNIT *ptOwner;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
		ptOwner->dwFlags |= 262144;
	return TRUE;
}

static void __fastcall MissileUpdateBlizzardCenter(UNIT *ptMissile)
{
	UNIT *ptNew;
	DWORD dwMissile;
	int nFrequency;
	int nSpread;

	dwMissile = D2CommonSeedRand(&ptMissile->tSeed, 4) + 159;

	ptNew = MissileSpawnNearOnFrames(ptMissile, ((int)D2CommonSkillsGetTypeParamOne(SKILL_BLIZZARD)), ((int)D2CommonSkillsGetTypeParamThree(SKILL_BLIZZARD)), dwMissile);
	if (ptNew)
	{
		ParticleSetPlace(ptNew, 0, 0, 120);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-5, 1);
		D2CommonMissileSetRange(ptNew, 24);
		D2CommonMissileSetRangeLeft(ptNew, 24);
	}
	MissileUpdateDefault(ptMissile);
}

static UNIT * __fastcall MissileSpawnNearOnFrames(UNIT *ptMissile, int nSpread, int nFrequency, DWORD dwMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	DWORD dwRoom;
	DWORD dwBound;
	int nDX;
	int nDY;

#line 306
	D2ASSERT(nFrequency);
	if (!((int)D2CommonMissileGetRangeLeft(ptMissile) % nFrequency)) {
		ptOwner = UnitFindReferenced(ptMissile);
		if (!ptOwner)
			return NULL;
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		nDX = (int)D2CommonUnitGetX(ptMissile);
		nDX += (int)D2CommonMissileGetRangeLeft(ptMissile);
		D2CommonSeedSet(ptSeed, nDX);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8195;
		tCreate.hSource = ptOwner;
		tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
		nSpread--;
		dwBound = (DWORD)(nSpread + nSpread);
		tCreate.dwMissile = dwMissile;
		nDX = nSpread - (int)(dwBound ? D2CommonSeedRand(ptSeed, dwBound) : 0);
		nDY = (int)(dwBound ? D2CommonSeedRand(&ptMissile->tSeed, dwBound) : 0);
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile) + nDX;
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile) + (nSpread - nDY);
		dwRoom = D2CommonUnitGetPathRoom(ptMissile);
		if (!dwRoom)
			return NULL;
		if (D2CommonCollisnTestPoint(dwRoom, tCreate.nX, tCreate.nY, 4))
			return NULL;
		return MissileSpawnFromArgs(&tCreate); }
	return NULL;
}

static void __fastcall MissileUpdateMonBlizCenter(UNIT *ptMissile)
{
	UNIT *ptNew;
	DWORD dwMissile;
	int nLevel;

	dwMissile = D2CommonSeedRand(&ptMissile->tSeed, 4) + 107;
	nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	ptNew = MissileSpawnNearOnFrames(ptMissile, nLevel + 5, nLevel, dwMissile);
	if (ptNew)
	{
		ParticleSetPlace(ptNew, 0, 0, 120);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-5, 1);
		D2CommonMissileSetRange(ptNew, 24);
		D2CommonMissileSetRangeLeft(ptNew, 24);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateMeteorCenter(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;
	DWORD dwLight;
	DWORD dwSkill;
	DWORD dwMissile;
	DWORD dwSound;
	int nLevel;
	int nRadius;
	int nMax;
	int nLeft;

	dwLight = ptMissile->field_84;
	nLevel = (int)D2CommonMissileGetLevel(ptMissile) - 1;
	if (dwLight)
		nRadius = DLightMapGetRadius((LIGHT *)dwLight);
	else
		nRadius = 0;
	if (ptMissile->dwClassId != 133)
	{
		dwSkill = 56;
		dwMissile = 100;
	}
	else
	{
		dwSkill = 171;
		dwMissile = 132;
	}
	nMax = D2CommonSkillsCalcParamOneByLevel(dwSkill, nLevel);
	if (nMax > 60)
		nMax = 60;
	else if (!nMax)
		nMax = 1;
	nLeft = (int)D2CommonMissileGetRangeLeft(ptMissile);
	if (nLeft % (60 / nMax) == 0 && nRadius < nMax && dwLight)
		DLightMapSetRadiusNow((LIGHT *)dwLight, nRadius + 1);
	if (nLeft == 59)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.dwMissile = dwMissile;
		tCreate.nLevel = (int)D2CommonMissileGetLevel(ptMissile);
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, -885, 0, 1475);
			ParticleSetSpeed(ptNew, 15, 0, (DWORD)-25, 1);
		}
		tCreate.dwMissile = 102;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, -885, 0, 1475);
			ParticleSetSpeed(ptNew, 15, 0, (DWORD)-25, 1);
		}
	}
	else if (nLeft == 2)
	{
		dwSound = UnitSndGetFirstInstance(ptMissile);
		if (dwSound)
			SoundInstRemoveUnitMaybeStop(dwSound, ptMissile, 1);
		SoundInstCreateOrReuse(1861, ptMissile, 0, 0, 0);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBlaze(UNIT *ptMissile)
{
	MISSILESTXT *ptStats;
	int nFrame;
	int nStart;
	int nSpan;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
	nFrame = (int)ptMissile->nAnimPos >> 8;
	if (nFrame == ptStats->SubStart - 1)
	{
		nStart = ptStats->SubStart;
		nSpan = (int)ptStats->SubStop - nStart;
		ptMissile->nAnimPos = ((nSpan ? D2CommonSeedRand(&ptMissile->tSeed, nSpan) : 0) + nFrame) << 8;
		MissileUpdateDefault(ptMissile);
		return;
	}
	if ((int)D2CommonMissileGetRangeLeft(ptMissile) == (int)ptStats->SubStart)
	{
		nFrame = ptStats->SubStart - 3;
		if (nFrame < 0)
		{
#line 2795
			D2WARN(nFrame >= 0);
			nFrame = 0;
		}
		ptMissile->nAnimPos = nFrame << 8;
		MissileUpdateDefault(ptMissile);
		return;
	}
	if ((int)D2CommonMissileGetRangeLeft(ptMissile) < (int)ptStats->SubStart)
	{
		nFrame -= 2;
		if (nFrame < 0)
			nFrame = 0;
		ptMissile->nAnimPos = nFrame << 8;
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateCurseCenter(UNIT *ptMissile)
{
	DWORD dwMissile;
	int nRadius;
	int nX;
	int nY;

	dwMissile = D2CommonMissileGetSpawnClass(ptMissile);
	nRadius = (int)D2CommonMissileGetSpawnRadius(ptMissile);
	if ((int)D2CommonMissileCalcRangeUsed(ptMissile) < 10)
	{
		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		MissileSpawnOnDisc(ptMissile, nX, nY, nRadius, dwMissile, 20);
	}
	MissileUpdateDefault(ptMissile);
}

UNIT * __fastcall MissileSpawnFootPrint(UNIT *ptUnit, int nFrame)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;
	BYTE bDirection;

	ptNew = NULL;
	if (ptUnit->ptPath)
	{
		bDirection = D2CommonPathGetFacing(ptUnit->ptPath);
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptUnit;
		tCreate.hSpawnLocation = ptUnit;
		tCreate.dwMissile = 84;
		tCreate.nLevel = 1;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ptNew->nAnimPos = nFrame << 8;
			if (ptNew->ptPath)
				D2CommonPathSetFacingSmoothed(ptNew->ptPath, bDirection);
			UnitSetDead(ptNew); }
	}
	return ptNew;
}

static void __fastcall MissileUpdateDiabWallMaker(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	DWORD hSkill;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if (D2CommonStepTestSquareCrossed(ptMissile->ptPath))
	{
		hSkill = D2CommonSkillsFindByKey(ptOwner, 197);
#line 2888
		D2ASSERT(hSkill);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		if (D2CommonSeedRand(&ptMissile->tSeed, 4))
			tCreate.dwFlags |= 16384;
		tCreate.hSource = ptOwner;
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.nLevel = (int)D2CommonSkillsCalcNodeLevel(ptOwner, hSkill, 1);
		tCreate.dwMissile = 180;
		tCreate.nDX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nDY = (int)D2CommonUnitGetY(ptMissile);
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateFingerMageSpider(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	PATH *hPath;
	UNIT *ptTarget;
	UNIT *ptOwner;
	int nLevel;
	DWORD dwTheirs;
	int nDX;
	int nDY;

	hPath = ptMissile->ptPath;
#line 2915
	D2ASSERT(hPath);
	ptTarget = (UNIT *)D2CommonPathGetTarget(hPath);
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	if (nLevel < -20)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if (nLevel <= 0)
		D2CommonMissileSetLevel(ptMissile, nLevel - 1);
	if (!ptTarget)
		ptTarget = UnitFindPathTarget(ptOwner);
	if (ptTarget && (int)D2CommonMissileGetRangeLeft(ptMissile) % 5 == 0 && nLevel > 0 && (int)D2CommonUnitGetProximityMetric(ptMissile, ptTarget) < 20)
	{
		nDX = 0;
		nDY = 0;
		if (D2CommonUnitGetX(ptTarget) > D2CommonUnitGetX(ptMissile))
		{
			nDX = 2;
		}
		else
		{
			dwTheirs = D2CommonUnitGetX(ptTarget);
			if (dwTheirs < D2CommonUnitGetX(ptMissile))
				nDX = -2;
		}
		dwTheirs = D2CommonUnitGetY(ptTarget);
		if (dwTheirs > D2CommonUnitGetY(ptMissile))
		{
			nDY = 2;
		}
		else
		{
			dwTheirs = D2CommonUnitGetY(ptTarget);
			if (dwTheirs < D2CommonUnitGetY(ptMissile))
				nDY = -2;
		}
		D2CommonPathSetTargetCoord(hPath, (int)D2CommonUnitGetX(ptMissile) + nDX, (int)D2CommonUnitGetY(ptMissile) + nDY);
		D2CommonPathCompute(hPath, ptMissile);
	}
	if ((int)D2CommonMissileGetRangeLeft(ptMissile) % 3 == 0 && nLevel > 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.nRange = (int)D2CommonMissileGetRange(ptMissile) - 1;
		tCreate.nVelocity = 0;
		tCreate.dwMissile = ptMissile->dwClassId;
		tCreate.hSource = ptOwner;
		tCreate.nLevel = 0;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitHealingBolt(UNIT *ptMissile, UNIT *ptTarget)
{
	UNIT *ptOwner;
	int nKind;

	if (!ptTarget)
		return TRUE;
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return TRUE;
	if (ptOwner->eType == UNIT_PLAYER && ptTarget->eType == UNIT_MONSTER && RosterPetsGetOwnerId(ptTarget->dwId) == ptOwner->dwId)
	{
		nKind = (int)RosterPetsGetKind(ptTarget->dwId);
		if (nKind >= 3 && nKind <= 6)
			return TRUE;
	}
	return FALSE;
}

static BOOL __fastcall MissileOnHitFingerMageSpider(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 126, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitDiabLight(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 145, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitFrostNova(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 36, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static void __fastcall MissileUpdateDenOfEvilLight(UNIT *ptMissile)
{
	if ((int)D2CommonMissileGetRangeLeft(ptMissile) < 100)
		D2CommonMissileSetRangeLeft(ptMissile, 500);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateCairnStones(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	CMISSILEARGS tBolt;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;
	UNIT *ptUnit;
	UNIT *ptOther;
	DWORD dwId;
	int nLeft;
	int nParam;
	int nShowEnd;
	int nX;
	int nY;

	nLeft = (int)D2CommonMissileGetRangeLeft(ptMissile);
	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_CAIRNSTONES);
	ptOwner = UnitFindReferenced(ptMissile);
	nParam = ptStats->Param1;
	nShowEnd = nParam + 125;
	if (nLeft < ptStats->Range - nParam && nLeft > nParam)
	{
		ptNew = MissileSpawnNearOnFrames(ptMissile, 17, ptStats->Param2, MISSILE_CAIRN_STONES_BOLT);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, 0, 0, 280);
			ParticleSetSpeed(ptNew, 0, 0, (DWORD)-70, 1);
			D2CommonMissileSetRange(ptNew, 4);
			D2CommonMissileSetRangeLeft(ptNew, 4);
		}
	}
	if (nLeft < nShowEnd && nLeft > nParam)
	{
		for (ptUnit = ((DUNGEONROOM *)D2CommonUnitGetPathRoom(ptMissile))->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
		{
			if (ptUnit->eType != UNIT_OBJECT || ptUnit->dwClassId < 17 || ptUnit->dwClassId >= 22)
				continue;
			nY = (int)D2CommonUnitGetY(ptUnit);
			nX = (int)D2CommonUnitGetX(ptUnit);
			if (ptOwner)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.dwFlags = 1;
				tCreate.hSource = ptOwner;
				tCreate.nX = nX;
				tCreate.nY = nY;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 384;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					ParticleSetPlace(ptNew, 0, 0, 280);
					ParticleSetSpeed(ptNew, 0, 0, (DWORD)-70, 1);
					D2CommonMissileSetRange(ptNew, 4);
					D2CommonMissileSetRangeLeft(ptNew, 4);
				}
			}
			if (nLeft % 8)
				continue;
			dwId = D2CommonMissileGetScratchFirst(ptMissile);
			ptOther = NULL;
			if (dwId)
				ptOther = UnitGetFromId(dwId, UNIT_OBJECT);
			if (!ptOther)
			{
				D2CommonMissileSetScratchFirst(ptMissile, ptUnit->dwId);
				continue;
			}
			MISSILE_CLEAR(tBolt);
			tBolt.dwFlags = 1057;
			tBolt.hSource = ptOwner;
			tBolt.nX = (int)D2CommonUnitGetX(ptUnit);
			tBolt.nY = (int)D2CommonUnitGetY(ptUnit);
			tBolt.nLevel = 1;
			tBolt.dwMissile = 290;
			tBolt.nDX = (int)D2CommonUnitGetX(ptOther);
			tBolt.nDY = (int)D2CommonUnitGetY(ptOther);
			MissileSpawnFromArgs(&tBolt);
			if (!D2CommonSeedRand(&ptOther->tSeed, 4))
				D2CommonMissileSetScratchFirst(ptMissile, ptUnit->dwId);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateTowerMist(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	int nDX;
	int nDY;
	int nX;
	int nY;
	int nRX;
	int nRY;

	MISSILE_CLEAR(tCreate);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nDX = (int)D2CommonSeedRand(ptSeed, 20) - 10;
	nDY = (int)D2CommonSeedRand(ptSeed, 20) - 10;
	nRX = (int)D2CommonSeedRand(ptSeed, 6);
	nX = (int)D2CommonUnitGetX(ptMissile) + nRX - 3;
	nRY = (int)D2CommonSeedRand(ptSeed, 6);
	nY = (int)D2CommonUnitGetY(ptMissile) + nRY - 3;
	tCreate.dwFlags = 33;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nX = nX;
	tCreate.nDX = nX + nDX;
	tCreate.nY = nY;
	tCreate.nDY = nY + nDY;
	tCreate.nLevel = 1;
	tCreate.dwMissile = ptMissile->dwClassId + 1;
	MissileSpawnFromArgs(&tCreate);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateDiabloAppears(UNIT *ptMissile)
{
	int nLeft;

	nLeft = (int)D2CommonMissileGetRangeLeft(ptMissile);
	if (nLeft == 150)
		ViewStartShake(25, 0, 4000, 0);
	else if (nLeft == 50)
		SoundInstCreateOrReuse(3540, NULL, 0, 0, 0);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHFSpirit(UNIT *ptMissile)
{
	int nSteps;

	nSteps = (int)D2CommonMissileCalcRangeUsed(ptMissile);
	switch (nSteps)
	{
	case 35:
		D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
		D2CommonUnitSetMissileAnimRate(ptMissile, ptMissile->nAnimRate << 1);
		break;
	case 8:
		D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
		ParticleSetAcceleration(ptMissile, 0, 0, 256, 0);
		D2CommonUnitSetMissileAnimRate(ptMissile, (int)ptMissile->nAnimRate >> 1);
		break;
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHFFragmentThird(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptObject;
	UNIT *ptNew;
	int nWait;
	int nTheirs;
	int nDX;
	int nDY;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		nWait = (int)D2CommonMissileGetScratchSecond(ptMissile);
		if (!nWait)
		{
			nTheirs = (int)D2CommonMissileGetScratchFirst(ptMissile);
			ptObject = UnitGetFromId(nTheirs, UNIT_OBJECT);
			if (ptObject)
			{
				nDX = (int)D2CommonUnitGetX(ptMissile) - (int)D2CommonUnitGetX(ptObject);
				nDY = (int)D2CommonUnitGetY(ptMissile) - (int)D2CommonUnitGetY(ptObject);
				MISSILE_CLEAR(tCreate);
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 377;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					ParticleCreateOnUnit(ptNew);
					ParticleSetPlace(ptNew, 0, 0, 0);
					ParticleSetSpeed(ptNew, 0, 0, 2, 1);
					ParticleSetAcceleration(ptNew, 0, 0, 0, 1);
					D2CommonMissileSetScratchFirst(ptNew, nDX);
					D2CommonMissileSetScratchSecond(ptNew, nDY);
				}
			}
			nWait = (int)D2CommonSeedRand(&ptMissile->tSeed, 35) + 10;
		}
		D2CommonMissileSetScratchSecond(ptMissile, nWait - 1);
	}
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
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.dwMissile = 375;
		tCreate.nLevel = 1;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
			D2CommonMissileSetScratchFirst(ptNew, D2CommonMissileGetScratchFirst(ptMissile));
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitHFFragmentSecond(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_HFCONTROL);
	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 32773;
		tCreate.hSource = ptOwner;
		tCreate.dwMissile = 376;
		tCreate.nLevel = 1;
		tCreate.nVelocity = 0;
		tCreate.nRange = ptStats->Range;
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			D2CommonMissileSetScratchFirst(ptNew, D2CommonMissileGetScratchFirst(ptMissile));
			D2CommonMissileSetScratchSecond(ptNew, D2CommonSeedRand(&ptMissile->tSeed, 35) + 10);
		}
	}
	return TRUE;
}

static void __fastcall MissileUpdateHFControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;
	DWORD dwId;
	int nSteps;
	int nAbsX;
	int nAbsY;
	int nWay;
	int i;

	dwId = D2CommonMissileGetScratchFirst(ptMissile);
	nSteps = (int)D2CommonMissileCalcRangeUsed(ptMissile);
	if (UnitGetFromId(dwId, UNIT_OBJECT) && nSteps == 10)
	{
		ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_HFFRAGMENT1);
		int anX[14] = { -4, 2, 4, -3, -2, 3, 5, -3, -5, 5, -6, -1, 0, 6 };
		int anY[14] = { 6, 4, -4, -2, 1, 7, 0, 3, -4, -3, 4, -5, 5, -3 };
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.dwFlags = 33026;
			tCreate.dwMissile = 374;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nLevel = 1;
			for (i = 0; i < 14; i++)
			{
				tCreate.nDX = anX[i];
				tCreate.nDY = anY[i];
				nAbsX = anX[i] < 0 ? -anX[i] : anX[i];
				nAbsY = anY[i] < 0 ? -anY[i] : anY[i];
				if (anX[i] >= anY[i])
					nWay = (nAbsX + nAbsY * 2) >> 1;
				else
					nWay = (nAbsY + nAbsX * 2) >> 1;
				tCreate.nRange = ptStats->Range * nWay / 6;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					D2CommonMissileSetScratchFirst(ptNew, dwId);
					D2CommonMissileSetScratchSecond(ptNew, D2CommonSeedRand(&ptMissile->tSeed, 35) + 10);
				}
			}
		}
		ViewStartShake(4, 80, 80, 400);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateIzualControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nLeft;
	int nDX;
	int nDY;
	int nX;
	int nY;

	nLeft = (int)D2CommonMissileGetRangeLeft(ptMissile);
	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_IZUAL_CONTROL);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nDX = (int)D2CommonSeedRand(ptSeed, 20) - 10;
	nDY = (int)D2CommonSeedRand(ptSeed, 20);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 33;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
	tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
	tCreate.nDX = (int)D2CommonUnitGetX(ptMissile) + nDX;
	nY = (int)D2CommonUnitGetY(ptMissile);
	tCreate.nLevel = 1;
	tCreate.dwMissile = 380;
	tCreate.nDY = nY + nDY - 10;
	MissileSpawnFromArgs(&tCreate);
	if (nLeft < ptStats->Range - ptStats->Param1 && nLeft > ptStats->Range - ptStats->Param2)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			nX = (int)D2CommonSeedRand(ptSeed, 10);
			nX = nX + (int)D2CommonUnitGetX(ptOwner) - 5;
			nY = (int)D2CommonSeedRand(ptSeed, 10);
			nY = nY + (int)D2CommonUnitGetY(ptOwner) - 5;
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.nDX = nX;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDY = nY;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 382;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
			{
				int nAccel = (int)D2CommonSeedRand(ptSeed, 3) + 3;
				ParticleSetAcceleration(ptNew, 0, 0, (DWORD)-nAccel, 1);
				ParticleSetFall(ptNew, 0, 15);
				ParticleSetNoStepLimit(ptNew);
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateTowerChestSpawner(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	D2SEED *ptSeed;
	int nLeft;
	int nDX;
	int nDY;
	int nY;

	nLeft = (int)D2CommonMissileGetRangeLeft(ptMissile);
	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_TOWERCHESTSPAWNER);
	if (nLeft == ptStats->Range - ptStats->Param1)
		D2CommonMissileSetScratchSecond(ptMissile, 1);
	if (D2CommonMissileGetScratchSecond(ptMissile) && nLeft % ptStats->Param2 == 0)
	{
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		nDX = (int)D2CommonSeedRand(ptSeed, 20) - 10;
		nDY = (int)D2CommonSeedRand(ptSeed, 20);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.nDX = (int)D2CommonUnitGetX(ptMissile) + nDX;
		nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.nLevel = 1;
		tCreate.nDY = nY + nDY - 10;
		tCreate.dwMissile = 292;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHoradricStaff(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	const MISSILESPOT *ptSpot;
	UNIT *ptOwner;
	UNIT *ptNew;
	PATH *hPath;
	int nLeft;
	int nAt;
	int nX;
	int nY, nCur;

	nLeft = (int)D2CommonMissileGetRangeLeft(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	if (nLeft == 150)
		ViewStartShake(25, 0, 4000, 0);
	nAt = 325;
	for (nCur = (int)&sgatSpot[0].dwDirection; nCur < (int)&sgatSpot[7].dwDirection; nCur += sizeof(MISSILESPOT))
	{	ptSpot = (const MISSILESPOT *)(nCur - 8);
		if (nLeft > nAt)
			break;
		if (nLeft == nAt)
		{
			nY = (int)D2CommonUnitGetY(ptMissile) + ptSpot->nDY;
			nX = (int)D2CommonUnitGetX(ptMissile) + ptSpot->nDX;
			if (ptOwner)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.dwFlags = 1;
				tCreate.hSource = ptOwner;
				tCreate.nX = nX;
				tCreate.nY = nY;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 340;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					D2CommonPathSetFacingImmediate(ptNew->ptPath, (BYTE)ptSpot->dwDirection);
					D2CommonMissileSetRange(ptNew, nLeft);
					D2CommonMissileSetRangeLeft(ptNew, nLeft);
				}
			}
		}
		nAt -= 25;
	}
	if (nLeft < 165 && nLeft % 2 == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = ptOwner;
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.nDX = (int)D2CommonUnitGetX(ptMissile) - 13;
		tCreate.nDY = (int)D2CommonUnitGetY(ptMissile) + 3;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 339;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, 0, 0, 70);
			ParticleSetSpeed(ptNew, 0, 0, (DWORD)-1, 1);
			hPath = ptNew->ptPath;
			D2CommonPathSetFacingImmediate(hPath, 21);
			D2CommonPathSetFacingFree(hPath, 0);
		}
	}
	if (nLeft < 150)
	{
		nX = (int)D2CommonUnitGetX(ptMissile) - 13;
		nY = (int)D2CommonUnitGetY(ptMissile) + 3;
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nDX = (int)D2CommonSeedRand(&ptMissile->tSeed, 5) + nX + 1;
		tCreate.nDY = (int)D2CommonSeedRand(&ptMissile->tSeed, 10) + nY - 5;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 150;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
			D2CommonUnitSetMissileAnimRate(ptNew, 64);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitRadamentHandOfGod(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptNew;
	int nCount;
	int nX;
	int nY;
	int i;

	if (ptTarget)
		return FALSE;
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	D2CommonSeedSet(ptSeed, D2CommonMissileGetScratchSecond(ptMissile));
	nCount = (int)D2CommonMissileGetScratchFirst(ptMissile);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 33;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.dwMissile = 349;
	tCreate.nLevel = 1;
	for (i = 0; i < nCount; i++)
	{
		tCreate.nDX = (int)D2CommonSeedRand(ptSeed, 20) + (nX - 10);
		tCreate.nDY = (int)D2CommonSeedRand(ptSeed, 20) + (nY - 10);
		if (tCreate.nDX == nX && tCreate.nDY == nY)
		{
			i--;
		}
		else
		{
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
				SkillsSorOnMissileMadeSetPath(ptNew, tCreate.nDX);
		}
	}
	return TRUE;
}

static void __fastcall MissileUpdateRadamentDeath(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nLeft;
	int nX;
	int nY;
	int i;

	nLeft = (int)D2CommonMissileGetRangeLeft(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	for (i = 0; i < 5; i++)
	{
		if (nLeft > sgaanRateA[i][RATE_ABOVE])
			break;
	}
	if (nLeft % sgaanRateA[i][RATE_EVERY] == 0)
	{
		nY = (int)D2CommonUnitGetY(ptMissile);
		nX = (int)D2CommonUnitGetX(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 1;
			tCreate.hSource = ptOwner;
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 348;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
			{
				D2CommonMissileSetScratchFirst(ptNew, sgaanRateA[i][RATE_VALUE]);
				D2CommonMissileSetScratchSecond(ptNew, nLeft);
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitHellMeteorDown(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptStats;
	int nX;
	int nY;

	if (ptTarget)
		return FALSE;

	if (!D2CommonCollisnTestSize(D2CommonUnitGetPathRoom(ptMissile), ((int)D2CommonUnitGetX(ptMissile)), ((int)D2CommonUnitGetY(ptMissile)), 3, 1))
	{
		ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(MISSILE_HELLMETEORDOWN);
		MissileSpawnFireOnDisc(ptMissile, ptStats->Param1, 25);
	}
	return TRUE;
}

static void __fastcall MissileUpdateTaintedSunControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;
	UNIT *ptObject;
	int nLeft;
	int nX;
	int nY;
	int nA;
	int nB;
	int i;
	int j;
	D2SEED *ptSeed;

	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nLeft = (int)D2CommonMissileGetRangeLeft(ptMissile);
	for (i = 0; i < 4; i++)
	{
		if (nLeft > sgaanRateB[i][RATE_ABOVE])
			break;
	}
	if (nLeft % sgaanRateB[i][RATE_EVERY] == 0)
	{
		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nLevel = 1;
		tCreate.dwMissile = 351;
		for (j = 0; j < sgaanRateB[i][RATE_VALUE]; j++)
		{
			nA = (int)D2CommonSeedRand(ptSeed, 10) - 5;
			if ((nA < 0 ? -nA : nA) < 2)
				nA = 5;
			nB = (int)D2CommonSeedRand(ptSeed, 10) - 5;
			if ((nB < 0 ? -nB : nB) < 2)
				nB = 5;
			tCreate.nX = nX + nA * 2;
			tCreate.nY = nY + nB * 2;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
				D2CommonMissileSetScratchFirst(ptNew, ptMissile->dwId);
		}
	}
	if (nLeft < 25)
		D2CommonMissileSetScratchFirst(ptMissile, 3);
	else if (nLeft < 75)
		D2CommonMissileSetScratchFirst(ptMissile, 2);
	if (nLeft <= 1)
	{
		ptObject = UnitGetFromId(D2CommonMissileGetScratchSecond(ptMissile), UNIT_OBJECT);
		if (ptObject)
		{
			GfxUnitAddOverlay(ptObject, 182, 3, 0, 0, 0, 0, 0);
			if (!ptObject->field_84)
				ptObject->field_84 = (DWORD)DLightMapCreateLight(ptObject, 2, 60, 255, 255, 255, 255);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitTaintedSunFlash(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOther;
	UNIT *ptNew;

	if (ptTarget)
		return FALSE;
	ptOther = UnitGetFromClientId(D2CommonMissileGetScratchFirst(ptMissile), UNIT_MISSILE);
	if (!(ptOther))
		return TRUE;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 40993;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.dwMissile = 352;
	tCreate.nLevel = 1;
	tCreate.nRange = (int)D2CommonMissileGetRangeLeft(ptOther);
	tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
	tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
	tCreate.nDX = (int)D2CommonUnitGetX(ptOther);
	tCreate.nDY = (int)D2CommonUnitGetY(ptOther);
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
		D2CommonMissileSetScratchFirst(ptNew, ptOther->dwId);

	return TRUE;
}

static void __fastcall MissileUpdateTaintedSunBall(UNIT *ptMissile)
{
	D2SEED *ptSeed;
	PATH *hPath;
	UNIT *ptOther;
	int nState;
	int nTheirs;
	int nDist;
	int nNear;
	int nDX;
	int nDY;

	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nState = (int)D2CommonMissileGetScratchSecond(ptMissile);
	hPath = ptMissile->ptPath;
	ptOther = UnitGetFromClientId(D2CommonMissileGetScratchFirst(ptMissile), UNIT_MISSILE);
	if (ptOther)
	{
		nTheirs = (int)D2CommonMissileGetScratchFirst(ptOther);
		nDist = (int)D2CommonUnitGetProximityMetric(ptMissile, ptOther);
		nNear = (int)D2CommonSeedRand(ptSeed, 5);
		if (nNear <= 1)
			nNear = 1;
		if (nState != nTheirs && nTheirs > 1)
		{
			D2CommonMissileSetScratchSecond(ptMissile, nTheirs);
			switch (nTheirs)
			{
			case 2:
				D2CommonPathSetVelocity(hPath, 0);
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, 6, 1);
				ParticleSetEnd(ptMissile, 0, 0, D2CommonSeedRand(ptSeed, 40) + 170);
				ParticleSetEndFromBelow(ptMissile, 1);
				D2CommonPathSetTargetCoord(hPath, (int)D2CommonUnitGetX(ptOther), (int)D2CommonUnitGetY(ptOther));
				D2CommonPathSetVelocity(hPath, 768);
				D2CommonPathCompute(hPath, ptMissile);
				break;
			case 3:
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, (DWORD)-6, 1);
				ParticleSetEnd(ptMissile, 0, 0, D2CommonSeedRand(ptSeed, 40));
				ParticleSetEndFromBelow(ptMissile, 0);
				D2CommonPathCompute(hPath, ptMissile);
				break;
			case 4:
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, 20, 1);
				ParticleSetEnd(ptMissile, 0, 0, 400);
				ParticleSetEndFromBelow(ptMissile, 1);
				D2CommonPathCompute(hPath, ptMissile);
				break;
			}
		}
		else if (nDist < nNear && !nState)
		{
			D2CommonMissileSetScratchSecond(ptMissile, 1);
			ParticleSetResumed(ptMissile);
			ParticleSetSpeed(ptMissile, 0, 0, 1, 1);
		}
		else if (nState == 1)
		{
			nDX = (int)D2CommonUnitGetX(ptMissile) - (int)D2CommonUnitGetX(ptOther);
			nDY = (int)D2CommonUnitGetY(ptMissile) - (int)D2CommonUnitGetY(ptOther);
			if (nDX || nDY)
			{
				D2CommonPathSetTargetCoord(hPath, (int)D2CommonUnitGetX(ptMissile) - nDY, (int)D2CommonUnitGetY(ptMissile) + nDX);
				D2CommonPathSetVelocity(hPath, 2560);
				D2CommonPathCompute(hPath, ptMissile);
			}
		}
		else if (nState == 3)
		{
			D2CommonPathSetTargetCoord(hPath, (int)D2CommonUnitGetX(ptOther), (int)D2CommonUnitGetY(ptOther));
			D2CommonPathSetVelocity(hPath, 512);
			D2CommonPathCompute(hPath, ptMissile);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateQueenDeathCenter(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;

	if ((int)D2CommonMissileGetRangeLeft(ptMissile) % 4 == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 9505;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.dwMissile = 354;
		tCreate.nLevel = 1;
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		tCreate.nDX = tCreate.nX - (int)D2CommonSeedRand(ptSeed, 12);
		tCreate.nDY = (int)D2CommonSeedRand(ptSeed, 13) + tCreate.nY - 6;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitQueenDeathGlob(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	PATH *hPath, *hOldPath;
	DWORD dwMissile;
	int nLevel;

	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (D2CommonSeedRand(ptSeed, 2) > 0)
		return TRUE;
	dwMissile = D2CommonSeedRand(ptSeed, 2) + ptMissile->dwClassId + 1;
	nLevel = (int)D2CommonMissileGetLevel(ptMissile);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = dwMissile;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
			{
				hPath = ptNew->ptPath; hOldPath = ptMissile->ptPath;
				D2CommonPathSetFacingImmediate(hPath, D2CommonPathGetFacingRaw((DWORD)hOldPath));
				D2CommonPathSetFacingFree(hPath, 0);
			}
		}
	}
	return TRUE;
}

static void __fastcall MissileUpdateDurielDeathControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptNew;
	int nLeft;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	nLeft = (int)D2CommonMissileGetRangeLeft(ptMissile);
	if (nLeft == 325)
		ViewStartShake(20, 0, 6000, 0);
	for (i = 0; i < 4; i++)
	{
		if (nLeft > sgaanRateC[i][RATE_ABOVE])
			break;
	}
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (nLeft % sgaanRateC[i][RATE_EVERY] == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8193;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.dwMissile = 42;
		tCreate.nLevel = 1;
		nDX = (int)D2CommonSeedRand(ptSeed, 40) - 20;
		nDY = (int)D2CommonSeedRand(ptSeed, 40) - 20;
		tCreate.nX = nDX + nX;
		tCreate.nY = nDY + nY;
		MissileSpawnFromArgs(&tCreate);
	}
	if (nLeft % sgaanRateC[i][RATE_VALUE] == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8193;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.dwMissile = 364;
		tCreate.nLevel = 1;
		nDX = (int)D2CommonSeedRand(ptSeed, 40) - 20;
		nDY = (int)D2CommonSeedRand(ptSeed, 40) - 20;
		tCreate.nX = nDX + nX;
		tCreate.nY = nDY + nY;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, 0, 0, 150);
			ParticleSetSpeed(ptNew, 0, 0, (DWORD)-10, 1);
			D2CommonMissileSetRange(ptNew, 15);
			D2CommonMissileSetRangeLeft(ptNew, 15);
			D2CommonMissileSetAnimRate(ptNew, 128);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitDurielDeathRock(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	if (ptTarget)
		return FALSE;
	SkillsSpawnMissilesAroundAim(ptMissile, MISSILE_DURIELDEATHDEBRIS, 3, 6, 1);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 366;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	return TRUE;
}

void __fastcall MissileUpdate(UNIT *ptUnit)
{
	DWORD dwClass;
	MISSILESTXT *ptStats;
	MISSILESTXT *ptStats2;
	DWORD dwLight;
	DWORD dwRand;
	DWORD dwRoom;
	DWORD dwY;
	DWORD dwX;
	PFNMDO pfnDo;

	dwClass = ptUnit->dwClassId;
	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(dwClass);
#line 5838
	D2ASSERT(ptStats);
	if (ptStats->Flicker)
	{
		ptStats2 = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptUnit->dwClassId);
		if (!(ptUnit->nAnimPos & 768))
		{
			dwLight = ptUnit->field_84;
			if (dwLight && DLightMapGetRadius((LIGHT *)dwLight) >= (int)ptStats2->Light && ptStats2->Param1 > 0)
			{
				dwRand = D2CommonSeedRand(&ptUnit->tSeed, ptStats2->Param1);
				DLightMapSetRadius((LIGHT *)dwLight, ptStats2->Light + dwRand);
			}
		}
	}
	dwRoom = D2CommonUnitGetPathRoom(ptUnit);
	dwY = D2CommonUnitGetY(ptUnit);

	if (D2CommonDungeonRoomIsTown(D2CommonDungeonFindRoomGame(dwRoom, D2CommonUnitGetX(ptUnit), dwY)))
	{
		ClientKillMissile(ptUnit, NULL, FALSE);
		return;
	}
	pfnDo = sgtMissileData.sgatMissileFns[dwClass].pfnDo;
	if (pfnDo)
		pfnDo(ptUnit);
}

void __fastcall MissileUpdateDefault(UNIT *ptMissile)
{
	MISSILESTXT *ptStats;
	PATH *hPath;
	DWORD dwClass;
	int nOff;
	DWORD dwMode;
	int nActivate;
	DWORD dwHit;
	WORD *pwPoints;
	int nPoints;
	DWORD dwRoom;
	int i;
	WORD *pwPoint;
	DWORD dwSize;
	UNIT *ptHit;
	int nSubStop;

	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptMissile->dwClassId);
#line 5860
	D2ASSERT(ptStats);
	if ((int)D2CommonMissileCalcRangeUsed(ptMissile) > (int)ptStats->InitSteps)
		ptMissile->dwFlags &= ~262144;
	if (!ParticleTestActive(ptMissile))
	{
		ClientKillMissile(ptMissile, NULL, TRUE);
		return;
	}
	if (!ptStats->LoopAnim)
	{
		if (!D2CommonUnitTestAnimComplete(ptMissile))
			D2CommonUnitStepAnimPos(ptMissile);
	}
	else
	{
		if (ptStats->SubLoop)
		{
			nSubStop = ptStats->SubStop;
			if ((int)D2CommonMissileGetRangeLeft(ptMissile) > (int)ptStats->AnimLen - nSubStop + 1)
				D2CommonUnitStepAnimPosTo(ptMissile, ptStats->SubStart, nSubStop);
			else
				D2CommonUnitStepAnimPos(ptMissile);
		}
		else
			D2CommonUnitStepAnimPos(ptMissile);
	}
	hPath = ptMissile->ptPath;
	if (D2CommonPathGetVelocity(hPath))
		D2CommonStepUnitWalk(ptMissile, GameGetWalkStepArg());
	dwClass = ptMissile->dwClassId;
	if (((int)dwClass >= 18 && (int)dwClass <= 21) || dwClass == 76 || dwClass == 322)
	{
		nOff = (int)D2CommonUnitGetScreenX(ptMissile);
		nOff -= ScrollGetOffsetX();
		if (nOff < 0 || nOff > 640)
		{
			ClientKillMissile(ptMissile, NULL, FALSE);
			return;
		}
		nOff = (int)D2CommonUnitGetScreenY(ptMissile);
		nOff -= ScrollGetOffsetY();
		if (nOff < 0 || nOff > 544)
		{
			ClientKillMissile(ptMissile, NULL, FALSE);
			return;
		}
		D2CommonMissileSetRangeLeft(ptMissile, 128);
	}
	D2CommonMissileSetRangeLeft(ptMissile, D2CommonMissileGetRangeLeft(ptMissile) - 1);
	if ((int)D2CommonMissileGetRangeLeft(ptMissile) <= 0)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	dwMode = ptMissile->dwMode;
	if (!dwMode)
		return;

	if ((int)D2CommonMissileGetRangeLeft(ptMissile) > ((int)D2CommonMissileGetActivateAt(ptMissile)))
		return;
	dwHit = D2CommonPathGetLineOfSightRaw((DWORD)hPath);
	if (dwHit & 5)
	{
		ClientKillMissile(ptMissile, NULL, TRUE);
		return;
	}
	if (dwMode == 6 || !(WORD)dwHit)
		return;
	nPoints = (int)D2CommonPathGetSavedSteps(hPath, &pwPoints);
	dwRoom = D2CommonUnitGetPathRoom(ptMissile);
	for (i = 0; i < nPoints; i++)
	{
		pwPoint = pwPoints + i * 2;
		dwSize = D2CommonUnitGetSizeX(ptMissile);
		ptHit = (UNIT *)D2CommonUnitUtilFindUnitAtPoint(dwRoom, pwPoint[0], pwPoint[1], sgtMissileData.sgatCollide[dwMode].pfnCollide, dwSize);
		if (ptHit && !UnitIsDead(ptHit))
		{
			ClientKillMissile(ptMissile, ptHit, FALSE);
			return;
		}
	}
}

UNIT * __fastcall ClientKillMissile(UNIT *ptMissile, UNIT *ptTarget, BOOL fExplode)
{
	CMISSILEARGS tCreate;
	int nClass;
	DWORD dwNext;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;
	DWORD dwEnd;
	DWORD dwEndNew;
	MISSILESTXT *ptOwn;
	DWORD dwPierce;
	DWORD hList;
	PFNMHIT pfnHit;
	int nLevel;
	UNIT *ptMaker;
	DWORD dwSound;
	DWORD dwLight;

	nClass = (int)ptMissile->dwClassId;
	dwNext = sgtMissileData.sgatMissileFns[nClass].dwNext;
	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(nClass);
	dwEnd = 3;
	ptOwner = UnitFindReferenced(ptMissile);
	ptNew = NULL;
	if (!ptMissile || !ptStats || nClass < 0 || nClass >= 385)
		return NULL;

	if (ptTarget)
	{
		if (ptStats->NextHit && D2CommonStatsGetState(ptTarget, 86))
			return NULL;
		if (D2CommonMissileTestLastCollideUnit(ptMissile, ptTarget))
			return NULL;
		D2CommonMissileSetLastCollideUnit(ptMissile, ptTarget);
		if (!(ptTarget->dwFlags0 & 4))
			return NULL;
		if (ptOwner && !UnitTestSelectEnemy(ptOwner, ptTarget) && !ptStats->CollideFriend)
			return NULL;
	}
	if (ptOwner && ptTarget && (int)ptOwner->eType >= UNIT_PLAYER && (int)ptOwner->eType <= UNIT_MONSTER && (D2CommonStatsGetState(ptOwner, 69) || D2CommonStatsGetTotalValue(ptOwner, 156)))
	{
		dwEndNew = 3;
		ptOwn = (MISSILESTXT *)D2CommonMissileTblsGetMissile(D2CommonMissileGetClassId(ptMissile));
		if (ptOwn->Pierce)
		{
			dwPierce = D2CommonMissileGetIndexedByteRaw((DWORD)ptMissile, 1);
			if (dwPierce)
			{
				dwEndNew = 2;
				D2CommonMissileSetIndexedByte(ptMissile, 1, dwPierce - 1);
			}
		}
		dwEnd = dwEndNew;
	}
	if (ptTarget || fExplode || ptStats->AlwaysExplode)
	{
		if (dwEnd & 2)
		{
			if (ptStats->NextHit && ptTarget)
			{
				hList = D2CommonStatsAllocList(0, 2, ptStats->NextDelay, ptTarget->eType, ptTarget->dwId);
				if (hList)
				{
					D2CommonStatsSetListState(hList, 86);
					D2CommonStatsSetListRemoveCallback(hList, MissileOnStateEnd);
					D2CommonStatsUnitLinkList(ptTarget, hList);
					D2CommonStatsUnitSetActiveStateBit(ptTarget, 86, 1);
				}
			}
			if (ptTarget && D2CommonStatsGetState(ptTarget, 20))
				SkillsSorSpawnReturnFire(ptMissile, ptTarget);
			pfnHit = sgtMissileData.sgatMissileFns[nClass].pfnHit;
			if (pfnHit && !pfnHit(ptMissile, ptTarget))
				return NULL;
			if (sgtMissileData.sgatMissileFns[nClass].dwHitSound)
				SoundInstCreateOrReuse(sgtMissileData.sgatMissileFns[nClass].dwHitSound, ptMissile, 0, 0, 0);
			if (dwNext != 65535)
			{
				nLevel = (int)D2CommonMissileGetLevel(ptMissile);
				ptMaker = ptMissile;
				if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
					ptMaker = UnitFindReferenced(ptMissile);
				if (!ptMaker)
				{
					ptNew = NULL;
				}
				else
				{
					MISSILE_CLEAR(tCreate);
					tCreate.dwFlags = 32;
					tCreate.hSource = ptMaker;
					tCreate.hSpawnLocation = ptMissile;
					tCreate.nDX = 0;
					tCreate.nDY = 0;
					tCreate.nLevel = nLevel;
					tCreate.dwMissile = dwNext;
					ptNew = MissileSpawnFromArgs(&tCreate);
					if (ptNew)
					{
						ParticleSetPlace(ptNew, ParticleGetAcrossWhole(ptMissile), ParticleGetDownWhole(ptMissile), ParticleGetUpWhole(ptMissile));

						ParticleSetEnded(ptNew);
						ParticleSetResumed(ptNew);
						if (ptNew->dwClassId == 146)
						{
							D2CommonPathSetFacingSmoothed(ptNew->ptPath, D2CommonSeedRand(&ptNew->tSeed, 64));
						}
					}
				}
			}
		}
		if (ptTarget && !ptStats->CollideKill)
			return NULL;
	}
	dwSound = UnitSndFindInstanceInGroup(ptMissile, sgtMissileData.sgatMissileFns[nClass].dwSound);
	if (dwSound)
		SoundInstRemoveUnitMaybeStop(dwSound, ptMissile, 0);
	dwLight = D2CommonUnitTakeLight(ptMissile);
	if (dwLight)
		DLightMapEndLight((LIGHT *)dwLight);
	if (dwEnd & 1)
	{
		if ((ptMissile->dwFlags0 & 2097152) == 2097152)
			UnitDestroyClientById(ptMissile->dwId, ptMissile->eType);
		else
			UnitDestroyById(ptMissile->dwId, ptMissile->eType);
	}
	return ptNew;
}

static void __fastcall MissileOnStateEnd(UNIT *ptUnit, DWORD dwState)
{
	D2CommonStatsUnitSetActiveStateBit(ptUnit, dwState, 0);
}

UNIT * __fastcall MissileSpawnFromArgs(CMISSILEARGS *ptCreate)
{
	int nPercent;
	MISSILESTXT *ptStats;
	int nX;
	int nY;
	DWORD dwFlags;
	int nTargetX;
	int nTargetY;
	int nVel;
	DWORD hList;
	int nAtX;
	int nAtY;
	int nDelta;
	UNIT *ptMissile;
	int nRange;
	PATH *hPath;
	DWORD dwDist;
	DWORD nXYVel;
	DWORD dwFrames;
	int nBonus;
	UNIT *ptOwner;
	MISSILESTXT *ptOwn;
	int nChance;
	D2SEED *ptSeed;

	int nMax;
	int nPierce;
	DWORD dwSound;

	nPercent = 100;
	if (!ptCreate->hSource)
		return NULL;
	ptStats = (MISSILESTXT *)D2CommonMissileTblsGetMissile(ptCreate->dwMissile);
#line 6237
	D2ASSERT(ptStats);
	if (ptCreate->dwFlags & 1)
	{
		nX = ptCreate->nX;
		nY = ptCreate->nY;
	}
	else
	{
#line 6253
		D2ASSERT(ptCreate->hSpawnLocation);
		nX = (int)D2CommonUnitGetX(ptCreate->hSpawnLocation);
		nY = (int)D2CommonUnitGetY(ptCreate->hSpawnLocation);
	}
	if (!D2CommonDungeonFindRoomGame(D2CommonUnitGetPathRoom(ptCreate->hSource), nX, nY) && !D2CommonDungeonActFindRoomByPoint(ghAct, nX, nY))
		return NULL;
	dwFlags = ptCreate->dwFlags;
	if (dwFlags & 2)
	{
		nTargetX = ptCreate->nDX + nX;
		nTargetY = ptCreate->nDY + nY;
	}
	else if (dwFlags & 32)
	{
		nTargetX = ptCreate->nDX;
		nTargetY = ptCreate->nDY;
	}
	else
	{
		nTargetX = nX;
		nTargetY = nY;
	}
	nVel = (dwFlags & 4)
		? ((dwFlags & 16) ? ptCreate->nVelocity : ptCreate->nVelocity << 8)
		: (int)((DWORD)ptStats->Vel << 8);
	if (!ptStats->Explosion && ptCreate->hSource && D2CommonStatsGetState(ptCreate->hSource, 87))
	{
		hList = D2CommonStatsFindListByState(ptCreate->hSource, 87);
		if (hList)
		{
			nPercent = (int)D2CommonStatsListGetValueA(hList, 161);
			nVel = nVel * nPercent / 100;
		}
	}
	if (nVel)
	{
		nVel = nVel * 75 / 100;
		if (nVel)
		{
			nAtX = nTargetX;
			nAtY = nTargetY;
			if (ptCreate->hTarget)
			{
				nAtX = (int)D2CommonUnitGetX(ptCreate->hTarget);
				nAtY = (int)D2CommonUnitGetY(ptCreate->hTarget);
			}
			nDelta = nAtX - nX;
			if ((nDelta < 0 ? -nDelta : nDelta) >= 100)
				return NULL;
			nDelta = nAtY - nY;
			if ((nDelta < 0 ? -nDelta : nDelta) >= 100)
				return NULL;
			if (!ptCreate->hTarget && nTargetX == nX && nTargetY == nY)
				SkillsCalcAheadPosition(ptCreate->hSource, &nTargetX, &nTargetY);
			else if (ptCreate->hTarget && ptCreate->hSource && ptCreate->hTarget != ptCreate->hSource && nAtX == (int)D2CommonUnitGetX(ptCreate->hSource) && nAtY == (int)D2CommonUnitGetY(ptCreate->hSource))
			{
				SkillsCalcAheadPosition(ptCreate->hSource, &nTargetX, &nTargetY);
				ptCreate->hTarget = NULL;
			}
		}
	}
	ptMissile = UnitCreateWithClientId(ptCreate->dwMissile, nX, nY, UNIT_MISSILE, 0);
	if (!ptMissile)
		return NULL;
	D2CommonUnitInitModeAnim(ptMissile);
	ptMissile->nAnimLength = (DWORD)ptStats->AnimLen << 8;
	dwFlags = ptCreate->dwFlags;
	if (dwFlags & 32768)
	{
		nRange = ptCreate->nRange;
	}
	else
	{
		nRange = ptCreate->nLevel * ptStats->LevRange + ptStats->Range;
		if ((dwFlags & 8) && ptStats->SubLoop)
			nRange += ((int)ptStats->SubStop - (int)ptStats->SubStart) * ptCreate->nSubLoops;
		if (nPercent && nPercent != 100)
			nRange += nRange * 100 / nPercent;
	}
	if (dwFlags & 512)
	{
		nRange -= ptCreate->nStartFrame;
		ptMissile->nAnimPos = ptCreate->nStartFrame << 8;
	}
	D2CommonMissileSetRange(ptMissile, nRange);
	D2CommonMissileSetRangeLeft(ptMissile, nRange);
	if (ptCreate->dwFlags & 2048)
	{ nRange -= ptCreate->nActivate; D2CommonMissileSetActivateAt(ptMissile, nRange); }
	else
	{ nRange -= ptStats->Activate; D2CommonMissileSetActivateAt(ptMissile, nRange); }

	hPath = ptMissile->ptPath;
#line 6358
	D2ASSERT(hPath);
	D2CommonPathSetVelocity(hPath, 0);
	if (ptCreate->hTarget)
		D2CommonPathSetTarget(hPath, ptCreate->hTarget);
	else
		D2CommonPathSetTargetCoord(hPath, nTargetX, nTargetY);
	if (nVel)
	{
		D2CommonPathSetVelocity(hPath, nVel);
		D2CommonPathCompute(hPath, ptMissile);
	}
	if (ptStats->InitSteps)
		ptMissile->dwFlags |= 262144;
	D2CommonMissileSetLastCollideUnit(ptMissile, ptCreate->hSource);
	D2CommonPathSetAccel(hPath, ptStats->Accel);
	D2CommonPathSetMaxVelocity(hPath, (DWORD)ptStats->MaxVel << 8);
	if (ptCreate->dwFlags & 8192)
	{
		D2CommonPathSetFacingImmediate(ptMissile->ptPath, D2CommonSeedRand(&ptMissile->tSeed, 64));
	}
	ParticleCreateOnUnit(ptMissile);
	ParticleSetResumed(ptMissile);
	if (ptCreate->dwFlags & 1024)
	{
		dwDist = D2CommonUnitUtilGetDistance(ptMissile, nTargetX, nTargetY);
		if (!dwDist)
			dwDist = 1;
		nXYVel = (DWORD)nVel << 4;
#line 6389
		D2ASSERT(nXYVel);
		dwFrames = (dwDist << 16) / nXYVel;
		D2CommonMissileSetRangeLeft(ptMissile, dwFrames);
		D2CommonMissileSetRange(ptMissile, dwFrames);
	}
	if (ptCreate->dwFlags & 256)
	{
		ParticleSetFall(ptMissile, ptCreate->dwFallHeight, D2CommonMissileGetRange(ptMissile));
		ParticleUpdate(ptMissile);
		D2CommonPathSetFacingImmediate(hPath, (BYTE)((BYTE)nTargetX + (BYTE)nTargetY) & 63);
		D2CommonPathSetFacingFree(hPath, 0);
	}
	D2CommonUnitSetLinkedUnit(ptMissile, ptCreate->hSource);
	D2CommonMissileSetLevel(ptMissile, ptCreate->nLevel);
	ptMissile->dwFlags0 &= ~8;
	nBonus = 0;
	nPierce = 0;
	ptOwner = ptCreate->hSource;
	if (!ptOwner || ptOwner->eType == UNIT_PLAYER || ptOwner->eType == UNIT_MONSTER)
	{
		ptOwn = (MISSILESTXT *)D2CommonMissileTblsGetMissile(D2CommonMissileGetClassId(ptMissile));
		if (ptOwn->Pierce)
		{
			hList = D2CommonStatsFindListByState(ptOwner, 69);
			if (hList)
				nBonus = (int)D2CommonStatsListGetValueA(hList, 166);
			nBonus += (int)D2CommonStatsGetTotalValue(ptOwner, 156);
			if (nBonus)
			{ DWORD dwSeedLow;
				DWORD dwSeedHigh;
				nChance = D2CommonSkillsCalcCurveParamOne(nBonus, SKILL_PIERCE);
				ptSeed = (D2SEED *)&ptMissile->tSeed;
				UnitFindPathTarget(ptOwner);
				if (SkillsGetAimPosition(ptOwner, &dwSeedLow, &dwSeedHigh))
				{
					D2CommonSeedSet(ptSeed, dwSeedHigh + dwSeedLow);
					nMax = (int)D2CommonSkillsGetTypeParamThree(SKILL_PIERCE);
					while (1)
					{
						if (nPierce >= nMax)
							break;
						if ((int)D2CommonSeedRand(ptSeed, 100) >= nChance)
							break;
						nPierce++;
					}
					D2CommonMissileSetIndexedByte(ptMissile, 1, nPierce);
				}
			}
		}
	}
	if (sgdwMissileLightSwitch)
	{
		if (ptStats->Light)
		{
			UnitDestroyLight(ptMissile);
			ptMissile->field_84 = (DWORD)DLightMapCreateLight(ptMissile, 1, ptStats->Light, 255, ptStats->Red, ptStats->Green, ptStats->Blue);
		}
		if (ptCreate->dwFlags & 16384)
			UnitDestroyLight(ptMissile);
	}
	else
	{
		UnitDestroyLight(ptMissile);
	}
	if (ptCreate->pfnModify)
		ptCreate->pfnModify(ptMissile, ptCreate->dwModifyArg);
	dwSound = sgtMissileData.sgatMissileFns[ptCreate->dwMissile].dwSound;
	if (dwSound)
	{
		SoundInstCreateOrReuse(dwSound, ptMissile, 0, 0, 0);
		if (ptCreate->hSource)
		{
			dwSound = UnitSndFindInstanceInGroup(ptCreate->hSource, 301);
			if (dwSound)
				SoundInstStopByHandle(dwSound);
		}
	}
	MonUniqueRunModsAtMissile(ptCreate->hSource, ptMissile);
	return ptMissile;
}

UNIT * __fastcall MissileSpawnAtPosition(UNIT *ptUnit, DWORD dwMissile, int nX, int nY, DWORD dwLevel)
{
	CMISSILEARGS tCreate;

	if (!ptUnit)
		return NULL;
	MISSILE_CLEAR(tCreate);
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nLevel = (int)dwLevel;
	tCreate.dwMissile = dwMissile;
	return MissileSpawnFromArgs(&tCreate);
}

UNIT * __fastcall MissileSpawnTowardsPosition(UNIT *ptUnit, DWORD dwMissile, int nX, int nY, DWORD dwLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	ptOwner = ptUnit;
	if (ptUnit && ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		ptOwner = UnitFindReferenced(ptUnit);
	{
		if (!ptOwner)
			return NULL;
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.dwFlags = 32;
		tCreate.hSpawnLocation = ptUnit;
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		tCreate.nLevel = (int)dwLevel;
		tCreate.dwMissile = dwMissile;
		return MissileSpawnFromArgs(&tCreate); }
}

UNIT * __fastcall MissileSpawnWithParticles(UNIT *ptUnit, DWORD dwMissile, DWORD dwX, DWORD dwY, DWORD dwLevel, DWORD dwFallHeight)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	DWORD dwParticles;

	ptOwner = ptUnit;
	if (ptUnit && ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		ptOwner = UnitFindReferenced(ptUnit);
	if (!ptOwner)
		return NULL;
	dwParticles = dwFallHeight ? dwFallHeight : 30;
	MISSILE_CLEAR(tCreate);
	tCreate.hSource = ptOwner;
	tCreate.dwFlags = 1312;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nDX = (int)dwX;
	tCreate.nDY = (int)dwY;
	tCreate.dwFallHeight = dwParticles;
	tCreate.nLevel = (int)dwLevel;
	tCreate.dwMissile = dwMissile;
	return MissileSpawnFromArgs(&tCreate);
}
