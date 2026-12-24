#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MISSILES\\MissMode.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterUnique.h"
#include "Missiles.h"
#include "MissMode.h"
#include "../OBJECTS/ObjMode.h"
#include "../SKILLS/SkillBar.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitEvent.h"
#include "../AI/AiGeneral.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkilPal.h"
#include "../SKILLS/SkillAss.h"
#include "../SKILLS/SkillDruid.h"
#include "../SKILLS/SkillNec.h"
#include "../QUESTS/QUESTS.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../MONSTER/MonsterMsg.h"
#include "../QUESTS/a5q6.h"
#include "../AI/AiUtil.h"
#include "../MONSTER/MonsterEval.h"

#define MISSHIT_END 1
#define MISSHIT_DAMAGE 2
#define MISSHIT_IGNORE 4

typedef struct UNITFINDARGS UNITFINDARGS;
typedef struct SKILLSUMMON SKILLSUMMON;
typedef struct SKILLSTATE SKILLSTATE;
typedef struct OBJOPERATE OBJOPERATE;
typedef struct PATHPOINT PATHPOINT;

struct MISSSTATENTRY
{
	WORD wLayer;
	WORD wStat;
	int nValue;
};

struct MISSAREAARGS
{
	UNIT *hOwner;
	UNIT *hMissile;
	int nSkill;
	int nLevel;
	int nMaxHits;
	int eMissile;
};

MISSILEMODECHART gptMissileModeChart[NUM_MISSILE_MODES] =
	{
		{NULL, 0},
		{MissModeTestPlayer, 132},
		{MissModeTestMonster, 260},
		{MissModeTestUnit, 388},
		{NULL, 0},
		{MissModeTestMonster, 260},
		{NULL, 4},
		{MissModeTestMissile, 64},
		{MissModeTestUnit, 389},
};

static PFNMISSILEMODE sgapfnMissileMode[53] =
	{
		NULL,
		MissModeModeNormal,
		MissModeModePoisonJav,
		MissModeModeCloud,
		NULL,
		MissModeModeFire,
		MissModeModeFirewallMaker,
		MissModeModeGuided,
		MissModeModeMonBlizCenter,
		MissModeModeBatLightning,
		MissModeModeBlizzardCenter,
		MissModeModeFingerMageSpider,
		MissModeModeDiabWallMaker,
		MissModeModeBoneWallMaker,
		MissModeModeGrimWard,
		MissModeModeFrozenOrb,
		MissModeModeFrozenOrbNova,
		MissModeModeCairnStones,
		MissModeModeTowerChestSpawner,
		MissModeModeRadamentDeath,
		MissModeModeRideOwner,
		MissModeModeDistract,
		MissModeModeLightningJavelin,
		MissModeModeLeaveTrail,
		MissModeModeLeaveTrail,
		MissModeModeEruption,
		MissModeModeSpawnVines,
		MissModeModeTornado,
		MissModeModeVolcano,
		MissModeModeRecycleWait,
		MissModeModeRabies,
		MissModeModeBothWays,
		MissModeModeTigerWake,
		MissModeModeVineRecycleWait,
		MissModeModeBaalTaunt,
		MissModeModeChaosIce,
		MissModeModeTyraelPortal,
		MissModeModeTimedBursts,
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
static int sgnMissileModes = 53;

static PFNMISSILEHIT sgapfnMissileHit[71] =
	{
		NULL,
		MissModeHitFireBall,
		MissModeHitRing,
		MissModeHitPotion,
		MissModeHitMakeFourAndHit,
		MissModeHitBurst,
		MissModeHitMakeMonster,
		MissModeHitHolyBolt,
		MissModeHitBlaze,
		MissModeHitImmolationArrow,
		MissModeHitGuided,
		MissModeHitMakeFour,
		MissModeHitChainLightning,
		MissModeHitGlacialSpike,
		MissModeHitMeteor,
		MissModeHitSpiderGooLay,
		MissModeHitSpiderGoo,
		MissModeHitHowl,
		MissModeHitShout,
		MissModeHitCurse,
		MissModeHitLightningFury,
		MissModeHitBattleCry,
		MissModeHitFistOfTheHeavens,
		MissModeHitCallSkill,
		MissModeHitExplode,
		MissModeHitEight,
		MissModeHitGrimWardStart,
		MissModeHitNothing,
		MissModeHitGrimWardScare,
		MissModeHitFrozenOrb,
		NULL,
		MissModeHitFirehead,
		MissModeHitCairnStones,
		MissModeHitTowerChestSpawner,
		NULL,
		MissModeHitOrbMist,
		MissModeHitCatapultLand,
		MissModeHitPassThrough,
		MissModeHitStar,
		MissModeHitSpawnMonster,
		MissModeHitVolley,
		NULL,
		NULL,
		MissModeHitHealRandom,
		MissModeHitSplash,
		MissModeHitFixedStar,
		NULL,
		MissModeHitMeteorBall,
		MissModeHitGoOn,
		NULL,
		MissModeHitEarlyOnly,
		MissModeHitMakeThree,
		MissModeHitFarEight,
		MissModeHitRabies,
		MissModeHitBaalMinions,
		MissModeHitDrainMana,
		MissModeHitExplodeAndLeave,
		MissModeHitTyraelPortal,
		MissModeHitRandomPlace,
		MissModeHitTwoRings,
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
static int sgnMissileHits = 71;

static PFNMISSILEDAMAGE sgapfnMissileDamage[31] =
	{
		NULL,
		MissModeDamageConvert,
		MissModeDamageIceArrow,
		MissModeDamageRogue,
		MissModeDamageColdToFreeze,
		MissModeDamageBlessedHammer,
		MissModeDamageWarcry,
		MissModeDamageStunByLevel,
		MissModeDamageOverlay,
		MissModeDamageStunBySkill,
		MissModeDamageColdAndFreeze,
		MissModeDamageRabies,
		MissModeDamageConvertAll,
		MissModeDamageByOwner,
		MissModeDamageKnockback,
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
static int sgnMissileDamages = 31;

__inline DWORD MissModeReadSizeFlag(int nClass, int nFlag)
{
	MONSTATS2TXT *ptStats2;

	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

__inline BOOL MissModeTestMonType(int nType, int nMonsterKind)
{
	if (nType > 0 && nType < sgptDataTables->nNumMonTypes && nMonsterKind > 0 && nMonsterKind < sgptDataTables->nNumMonTypes)
		return sgptDataTables->pdwMonTypeEquivBits[sgptDataTables->nMonTypeEquivWords * nMonsterKind + (nType >> 5)] & gdwBitMasks[nType & 31];
	return FALSE;
}

static __inline BOOL MissModeTestHit(GAME *ptGame, UNIT *hMissile, UNIT *hOwner, MISSILESTXT *ptTxt, UNIT *hUnit)
{
	if (!UnitReadFlag0(hUnit, 8) || !UnitReadFlag0(hUnit, UNITFLAG0_TARGET))
		return FALSE;
	if (ptTxt->NextHit && StatsGetState(hUnit, STATE_JUSTHIT))
		return FALSE;
	if (MissileTestLastCollideUnit(hMissile, hUnit))
		return FALSE;
	if (hOwner == NULL || SUnitIsHostile(ptGame, hOwner, hUnit) || ptTxt->CollideFriend)
		return TRUE;
	return FALSE;
}

BOOL __fastcall MissModeTestMonster(UNIT *hUnit, MISSILECOLLIDE *ptArg)
{
	if (ptArg == NULL || ptArg->ptTxt == NULL || UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (MissModeTestHit(ptArg->ptGame, ptArg->hMissile, ptArg->hOwner, ptArg->ptTxt, hUnit))
		return TRUE;
	return FALSE;
}

BOOL __fastcall MissModeTestPlayer(UNIT *hUnit, MISSILECOLLIDE *ptArg)
{
	if (ptArg == NULL || ptArg->ptTxt == NULL)
		return FALSE;
	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		break;
	case UNIT_MONSTER:
		if (StatsUnitGetAlignment(hUnit) != 2)
			return FALSE;
		break;
	default:
		return FALSE;
	}
	if (MissModeTestHit(ptArg->ptGame, ptArg->hMissile, ptArg->hOwner, ptArg->ptTxt, hUnit))
		return TRUE;
	return FALSE;
}

BOOL __fastcall MissModeTestUnit(UNIT *hUnit, MISSILECOLLIDE *ptArg)
{
	if (ptArg == NULL || ptArg->ptTxt == NULL || hUnit == NULL)
		return FALSE;
	switch ((int)UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		if (MissModeTestHit(ptArg->ptGame, ptArg->hMissile, ptArg->hOwner, ptArg->ptTxt, hUnit))
			return TRUE;
		break;
	}
	return FALSE;
}

BOOL __fastcall MissModeTestMissile(UNIT *hUnit, MISSILECOLLIDE *ptArg)
{
	MISSILESTXT *ptTxt;

	if (UnitGetType(hUnit) != UNIT_MISSILE)
		return FALSE;
	ptTxt = MissilesGetRec(UnitGetClass(hUnit));
	if (ptTxt != NULL && (ptTxt->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_CanDestroy]))
		return TRUE;
	return FALSE;
}

static int __fastcall MissModeRollRange(UNIT *hMissile, int nStatMin, int nStatMax, int nStatPercent)
{
	int nMax, nMin, nPercent, nHold;

	nMax = StatsUnitGetValue(hMissile, nStatMax, 0);
	if (nMax <= 0)
		return 0;
	nMin = StatsUnitGetValue(hMissile, nStatMin, 0);
	if (nMin <= 0)
		return 0;
	if (nMin > nMax)
	{
		nHold = nMin;
		nMin = nMax;
		nMax = nHold;
	}
	if (nStatPercent != -1)
	{
		nPercent = StatsUnitGetValue(hMissile, nStatPercent, 0);
		if (nPercent)
		{
			nMin += UnitCalcPercent(nMin, nPercent, 100);
			nMax += UnitCalcPercent(nMax, nPercent, 100);
		}
	}
	return SeedRoll(&hMissile->tSeed, nMax - nMin) + nMin;
}

void __fastcall MissModeSetDamage(GAME *ptGame, UNIT *hOwner, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSSTATENTRY atEntries[128];
	MONSTATS *ptStats;
	int nPercent, nCount, nMonsterKind, i;

	memset(ptDamage, 0, sizeof(DAMAGE));
	ptDamage->nPhysicalDamage = MissModeRollRange(hMissile, 21, 22, -1);
	ptDamage->nFireDamage = MissModeRollRange(hMissile, 48, 49, 329);
	ptDamage->nMagicDamage = MissModeRollRange(hMissile, 52, 53, 357);
	ptDamage->nLightningDamage = MissModeRollRange(hMissile, 50, 51, 330);
	ptDamage->nColdDamage = MissModeRollRange(hMissile, 54, 55, 331);
	ptDamage->nColdLength = StatsUnitGetValue(hMissile, STATS_COLDLENGTH, 0);
	ptDamage->nPoisonDamage = MissModeRollRange(hMissile, 57, 58, 332);
	ptDamage->nPoisonLength = StatsUnitGetValue(hMissile, STATS_POISONLENGTH, 0);
	nCount = StatsUnitGetValue(hMissile, STATS_POISON_COUNT, 0);
	if (nCount > 1)
		ptDamage->nPoisonLength /= nCount;
	ptDamage->nManaDrain = StatsUnitGetValue(hMissile, STATS_MANADRAINMINDAM, 0);
	ptDamage->nLifeDrain = StatsUnitGetValue(hMissile, STATS_LIFEDRAINMINDAM, 0);
	ptDamage->nStaminaDrain = StatsUnitGetValue(hMissile, STATS_STAMDRAINMINDAM, 0);
	ptDamage->nBurnDamage = MissModeRollRange(hMissile, 316, 317, 329);
	ptDamage->nBurnLength = StatsUnitGetValue(hMissile, STATS_FIRELENGTH, 0);
	ptDamage->nStunLength = StatsUnitGetValue(hMissile, STATS_STUNLENGTH, 0);
	if (hTarget != NULL)
	{
		nPercent = StatsUnitGetValue(hMissile, STATS_DAMAGEPERCENT, 0);
		if (MonsterRegionUnitIsDemon(hTarget))
			nPercent += StatsUnitGetValue(hMissile, STATS_ITEM_DEMONDAMAGE_PERCENT, 0);
		if (MonsterRegionUnitIsUndead(hTarget))
			nPercent += StatsUnitGetValue(hMissile, STATS_ITEM_UNDEADDAMAGE_PERCENT, 0);
		if (UnitGetType(hTarget) == UNIT_MONSTER)
		{
			ptStats = MonStatsGetRec(UnitGetClass(hTarget));
			if (ptStats != NULL && ptStats->MonType > 0)
			{
				nMonsterKind = ptStats->MonType;
				nCount = StatsUnitGetStatEntries(hMissile, STATS_DAMAGE_VS_MONTYPE, atEntries, 128);
				for (i = 0; i < nCount; i++)
				{
					if (MissModeTestMonType(atEntries[i].wLayer, nMonsterKind))
						nPercent += atEntries[i].nValue;
				}
			}
		}
		if (nPercent <= -90)
			nPercent = -90;
		ptDamage->nPhysicalDamage += ptDamage->nPhysicalDamage * nPercent / 100;
	}
	if (StatsUnitGetValue(hMissile, STATS_ITEM_DEADLYSTRIKE, 0))
	{
		ptDamage->nPhysicalDamage *= 2;
		ptDamage->wFlags |= 8192;
	}
	if (StatsUnitGetValue(hMissile, STATS_SKILL_BYPASS_UNDEAD, 0))
		ptDamage->dwFlags0 |= 256;
	if (StatsUnitGetValue(hMissile, STATS_SKILL_BYPASS_DEMONS, 0))
		ptDamage->dwFlags0 |= 512;
	if (StatsUnitGetValue(hMissile, STATS_SKILL_BYPASS_BEASTS, 0))
		ptDamage->dwFlags0 |= 1024;
}

int __fastcall MissModeRollElement(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	int nPercent, nCount;

	if (hMissile == NULL)
		return 0;
	switch (MissileGetElemType(UnitGetClass(hMissile)))
	{
	case ELEM_PHYSICAL:
		ptDamage->nPhysicalDamage = MissModeRollRange(hMissile, 21, 22, -1);
		if (hTarget != NULL)
		{
			nPercent = StatsUnitGetValue(hMissile, STATS_DAMAGEPERCENT, 0);
			if (MonsterRegionUnitIsDemon(hTarget))
				nPercent += StatsUnitGetValue(hMissile, STATS_ITEM_DEMONDAMAGE_PERCENT, 0);
			if (MonsterRegionUnitIsUndead(hTarget))
				nPercent += StatsUnitGetValue(hMissile, STATS_ITEM_UNDEADDAMAGE_PERCENT, 0);
			if (nPercent <= -90)
				nPercent = -90;
			ptDamage->nPhysicalDamage += ptDamage->nPhysicalDamage * nPercent / 100;
		}
		if (StatsUnitGetValue(hMissile, STATS_ITEM_DEADLYSTRIKE, 0))
		{
			ptDamage->nPhysicalDamage *= 2;
			ptDamage->wFlags |= 8192;
		}
		return ptDamage->nPhysicalDamage;
	case ELEM_FIRE:
		ptDamage->nFireDamage = MissModeRollRange(hMissile, 48, 49, 329);
		return ptDamage->nFireDamage;
	case ELEM_LIGHTNING:
		ptDamage->nLightningDamage = MissModeRollRange(hMissile, 50, 51, 330);
		return ptDamage->nLightningDamage;
	case ELEM_MAGIC:
		ptDamage->nMagicDamage = MissModeRollRange(hMissile, 52, 53, 357);
		return ptDamage->nMagicDamage;
	case ELEM_COLD:
		ptDamage->nColdDamage = MissModeRollRange(hMissile, 54, 55, 331);
		ptDamage->nColdLength = StatsUnitGetValue(hMissile, STATS_COLDLENGTH, 0);
		return ptDamage->nColdDamage;
	case ELEM_POISON:
		ptDamage->nPoisonDamage = MissModeRollRange(hMissile, 57, 58, 332);
		ptDamage->nPoisonLength = StatsUnitGetValue(hMissile, STATS_POISONLENGTH, 0);
		nCount = StatsUnitGetValue(hMissile, STATS_POISON_COUNT, 0);
		if (nCount > 1)
			ptDamage->nPoisonLength /= nCount;
		return ptDamage->nPoisonDamage * 25;
	case ELEM_LIFEDRAIN:
		ptDamage->nLifeDrain = StatsUnitGetValue(hMissile, STATS_LIFEDRAINMINDAM, 0);
		return 0;
	case ELEM_MANADRAIN:
		ptDamage->nManaDrain = StatsUnitGetValue(hMissile, STATS_MANADRAINMINDAM, 0);
		return 0;
	case ELEM_STAMINADRAIN:
		ptDamage->nStaminaDrain = StatsUnitGetValue(hMissile, STATS_STAMDRAINMINDAM, 0);
		return 0;
	case ELEM_STUN:
		ptDamage->nStunLength = StatsUnitGetValue(hMissile, STATS_STUNLENGTH, 0);
		return 0;
	case ELEM_BURNING:
		ptDamage->nBurnDamage = MissModeRollRange(hMissile, 316, 317, 329);
		ptDamage->nBurnLength = StatsUnitGetValue(hMissile, STATS_FIRELENGTH, 0);
		return ptDamage->nBurnDamage * 25;
	case ELEM_FREEZE:
		ptDamage->nColdDamage = MissModeRollRange(hMissile, 54, 55, 331);
		ptDamage->nFreezeLength = StatsUnitGetValue(hMissile, STATS_COLDLENGTH, 0);
		return ptDamage->nColdDamage;
	}
	return 0;
}

void __fastcall MissModeSetElementLength(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage, int nLength)
{
	if (hMissile == NULL)
		return;
	switch (MissileGetElemType(UnitGetClass(hMissile)))
	{
	case ELEM_COLD:
		ptDamage->nColdLength = nLength;
		break;
	case ELEM_POISON:
		ptDamage->nPoisonLength = nLength;
		break;
	case ELEM_STUN:
		ptDamage->nStunLength = nLength;
		break;
	case ELEM_BURNING:
		ptDamage->nBurnLength = nLength;
		break;
	case ELEM_FREEZE:
		ptDamage->nFreezeLength = nLength;
		break;
	}
}

/* STAND-IN: dead function: no caller in 1.10 (a call of the first would stay: too large to be expanded; no live function reads a damage by the element of the missile), dropped by the link; 1.14d still has it here (005a8fb0, 005a90e0) */
void __fastcall MissModeSetElementDamage(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage, int nDamage)
{
	if (hMissile == NULL)
		return;
	switch (MissileGetElemType(UnitGetClass(hMissile)))
	{
	case ELEM_PHYSICAL:
		ptDamage->nPhysicalDamage = nDamage;
		break;
	case ELEM_FIRE:
		ptDamage->nFireDamage = nDamage;
		break;
	case ELEM_LIGHTNING:
		ptDamage->nLightningDamage = nDamage;
		break;
	case ELEM_MAGIC:
		ptDamage->nMagicDamage = nDamage;
		break;
	case ELEM_COLD:
		ptDamage->nColdDamage = nDamage;
		if (nDamage <= 0)
			ptDamage->nColdLength = 0;
		break;
	case ELEM_POISON:
		ptDamage->nPoisonDamage = nDamage;
		if (nDamage <= 0)
			ptDamage->nPoisonLength = 0;
		break;
	case ELEM_LIFEDRAIN:
		ptDamage->nLifeDrain = nDamage;
		break;
	case ELEM_MANADRAIN:
		ptDamage->nManaDrain = nDamage;
		break;
	case ELEM_STAMINADRAIN:
		ptDamage->nStaminaDrain = nDamage;
		break;
	case ELEM_STUN:
		ptDamage->nStunLength = nDamage;
		break;
	case ELEM_BURNING:
		ptDamage->nBurnDamage = nDamage;
		if (nDamage <= 0)
			ptDamage->nBurnLength = 0;
		break;
	case ELEM_FREEZE:
		ptDamage->nColdDamage = nDamage;
		if (nDamage <= 0)
			ptDamage->nFreezeLength = 0;
		break;
	}
}

int __fastcall MissModeGetElementDamage(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage, int nUnused)
{
	if (hMissile == NULL)
		return 0;
	switch (MissileGetElemType(UnitGetClass(hMissile)))
	{
	case ELEM_PHYSICAL:
		return ptDamage->nPhysicalDamage;
	case ELEM_FIRE:
		return ptDamage->nFireDamage;
	case ELEM_LIGHTNING:
		return ptDamage->nLightningDamage;
	case ELEM_MAGIC:
		return ptDamage->nMagicDamage;
	case ELEM_COLD:
		return ptDamage->nColdDamage;
	case ELEM_POISON:
		return ptDamage->nPoisonDamage;
	case ELEM_LIFEDRAIN:
		return ptDamage->nLifeDrain;
	case ELEM_MANADRAIN:
		return ptDamage->nManaDrain;
	case ELEM_STAMINADRAIN:
		return ptDamage->nStaminaDrain;
	case ELEM_STUN:
		return ptDamage->nStunLength;
	case ELEM_BURNING:
		return ptDamage->nBurnDamage;
	case ELEM_FREEZE:
		return ptDamage->nColdDamage;
	}
	return 0;
}

void __fastcall MissModeClearDamage(GAME *ptGame, UNIT *hMissile, DAMAGE *ptDamage)
{
	if (hMissile == NULL)
		return;
	ptDamage->nPhysicalDamage = 0;
	ptDamage->nFireDamage = 0;
	ptDamage->nLightningDamage = 0;
	ptDamage->nMagicDamage = 0;
	ptDamage->nColdDamage = 0;
	ptDamage->nPoisonDamage = 0;
	ptDamage->nLifeDrain = 0;
	ptDamage->nManaDrain = 0;
	ptDamage->nStaminaDrain = 0;
	ptDamage->nStunLength = 0;
	ptDamage->nBurnDamage = 0;
	ptDamage->dwFlags0 &= ~1792;
	switch (MissileGetElemType(UnitGetClass(hMissile)))
	{
	case ELEM_COLD:
		ptDamage->nPoisonLength = 0;
		ptDamage->nBurnLength = 0;
		break;
	case ELEM_POISON:
		ptDamage->nColdLength = 0;
		ptDamage->nFreezeLength = 0;
		ptDamage->nBurnLength = 0;
		break;
	case ELEM_BURNING:
		ptDamage->nColdLength = 0;
		ptDamage->nPoisonLength = 0;
		ptDamage->nFreezeLength = 0;
		break;
	case ELEM_FREEZE:
		ptDamage->nPoisonLength = 0;
		ptDamage->nBurnLength = 0;
		break;
	default:
		ptDamage->nColdLength = 0;
		ptDamage->nFreezeLength = 0;
		ptDamage->nPoisonLength = 0;
		ptDamage->nBurnLength = 0;
		break;
	}
}

void __fastcall MissModeAddElement(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage, int nDamage)
{
	if (hMissile == NULL)
		return;
	switch (MissileGetElemType(UnitGetClass(hMissile)))
	{
	case ELEM_PHYSICAL:
		ptDamage->nPhysicalDamage += nDamage;
		break;
	case ELEM_FIRE:
		ptDamage->nFireDamage += nDamage;
		break;
	case ELEM_LIGHTNING:
		ptDamage->nLightningDamage += nDamage;
		break;
	case ELEM_MAGIC:
		ptDamage->nMagicDamage += nDamage;
		break;
	case ELEM_COLD:
		ptDamage->nColdDamage += nDamage;
		break;
	case ELEM_POISON:
		ptDamage->nPoisonDamage += nDamage;
		break;
	case ELEM_LIFEDRAIN:
		ptDamage->nLifeDrain += nDamage;
		break;
	case ELEM_MANADRAIN:
		ptDamage->nManaDrain += nDamage;
		break;
	case ELEM_STAMINADRAIN:
		ptDamage->nStaminaDrain += nDamage;
		break;
	case ELEM_STUN:
		ptDamage->nStunLength += nDamage;
		break;
	case ELEM_BURNING:
		ptDamage->nBurnDamage += nDamage;
		break;
	case ELEM_FREEZE:
		ptDamage->nColdDamage = nDamage;
		break;
	}
}

static const int sganRingX[16] = {0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1};
static const int sganRingY[16] = {2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2};

BOOL __fastcall MissModeCreateRing(GAME *ptGame, UNIT *hOwner, UNIT *hSpawn, int eMissile, int nSkill, int nLevel, int nSecondStep, int nFirstStep, int nSubLoops)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	int i;

	ptTxt = MissilesGetRec(eMissile);
	if (ptTxt == NULL)
		return FALSE;
	if (hOwner == NULL || hSpawn == NULL)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL | MISSFLAG_VELOCITY | MISSFLAG_VELOCITY256;
	if (nSubLoops > 0)
	{
		tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL | MISSFLAG_VELOCITY | MISSFLAG_SUBLOOP | MISSFLAG_VELOCITY256;
		tCreate.nSubLoops = nSubLoops;
	}
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hSpawn;
	tCreate.eMissile = eMissile;
	tCreate.nX = UnitReadX(hSpawn);
	tCreate.nY = UnitReadY(hSpawn);
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.nVelocity = ptTxt->Param[0] << 7;
	if (nFirstStep < 1)
		nFirstStep = 1;
	for (i = 0; i < 16; i += nFirstStep)
	{
		tCreate.nDX = sganRingX[i];
		tCreate.nDY = sganRingY[i];
		MissilesCreate(ptGame, &tCreate);
	}
	if (nSecondStep)
	{
		tCreate.nVelocity = ptTxt->Param[1] << 7;
		for (i = 0; i < 15; i += nSecondStep)
		{
			tCreate.nDX = sganRingX[i + 1];
			tCreate.nDY = sganRingY[i + 1];
			MissilesCreate(ptGame, &tCreate);
		}
	}
	return TRUE;
}

static BOOL MissModeTestDisc(int nRadiusSq, int nX, int nY, GAMEROOM *hRoom, int nDX, int nDY)
{
	COLPOINT tFrom, tTo;

	if (hRoom == NULL)
		return FALSE;
	if (nDX * nDX + nDY * nDY > nRadiusSq)
		return FALSE;
	tFrom.nX = nX;
	tFrom.nY = nY;
	tTo.nX = nX + nDX;
	tTo.nY = nY + nDY;
	return !CollisnTestLine(hRoom, &tFrom, &tTo, 4);
}

void __fastcall MissModeCreateInRadius(GAME *ptGame, UNIT *hMissile, int nRadius, int eMissile, int nFrames)
{
	MISSILECREATE tCreate;
	GAMEROOM *hRoom;
	int nX, nY, nRadiusSq;
	int nDX = 0;
	int nDY = 0;

	if (UnitGetPathRoom(hMissile) == NULL)
		return;
	if (nFrames < 0)
		nFrames = 0;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.eMissile = eMissile;
	if (nFrames)
		tCreate.dwFlags |= MISSFLAG_RANGE;
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	nRadiusSq = nRadius * nRadius;
	for (nDX = -nRadius; nDX <= nRadius; nDX++)
	{
		for (nDY = -nRadius; nDY <= nRadius; nDY++)
		{
			if (MissModeTestDisc(nRadiusSq, nX + nDX, nY + nDY, UnitGetPathRoom(hMissile), nDX, nDY))
			{
				hRoom = RoomFindAt(UnitGetPathRoom(hMissile), nX + nDX, nY + nDY);
				if (hRoom != NULL && !DungeonRoomIsTown(hRoom))
				{
					if (nFrames)
						tCreate.nRange = nFrames;
					tCreate.nX = nX + nDX;
					tCreate.nY = nY + nDY;
					MissilesCreate(ptGame, &tCreate);
				}
			}
		}
	}
}

int __fastcall MissModeModeDefault(GAME *ptGame, UNIT *hMissile)
{
	MISSILECOLLIDE tArg;
	PATHPOINT *ptSteps;
	const MISSILEMODECHART *ptChart;
	MISSILESTXT *ptTxt;
	GAMEROOM *hRoom;
	UNIT *hHit;
	void *ptPath;
	DWORD dwSize;
	WORD wCollide;
	int nRange, eMode, nSteps, i, nX, nY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MissModeCollide(ptGame, hMissile, NULL, TRUE);
	if (PathGetVelocity(hMissile->ptPath) && SUnitStepAnim(ptGame, hMissile) == 2)
		return MissModeCollide(ptGame, hMissile, NULL, TRUE);
	nRange = MissileGetRangeLeft(hMissile) - 1;
	MissileSetRangeLeft(hMissile, nRange);
	if (nRange <= 0)
		return MissModeCollide(ptGame, hMissile, NULL, TRUE);
	eMode = UnitGetMode(hMissile);
	if (eMode == 0)
		return 1;
	hRoom = UnitGetPathRoom(hMissile);
	ptPath = hMissile->ptPath;
	if (hRoom == NULL || ptPath == NULL)
		return 2;
	wCollide = PathGetLineOfSight(ptPath);
	if (wCollide & 5)
		return 2;
	if (eMode == 6)
		return 1;
	if (MissileGetRangeLeft(hMissile) > MissileGetActivateAt(hMissile))
		return 1;
	if (!wCollide)
		return 1;
	ptChart = &gptMissileModeChart[eMode];
	if (ptChart->pfnUnitTest == NULL)
		return 2;
	tArg.ptGame = ptGame;
	tArg.hMissile = hMissile;
	tArg.hOwner = SUnitGetOwner(ptGame, hMissile);
	tArg.ptTxt = ptTxt;
	dwSize = UnitGetSizeX(hMissile);
	nSteps = PathGetSavedSteps(ptPath, (TARGETCOORD **)&ptSteps);
	for (i = 0; i < nSteps; i++)
	{
		nX = ptSteps[i].wX;
		nY = ptSteps[i].wY;
		wCollide = CollisnTestSize(hRoom, nX, nY, dwSize, gptMissileModeChart[eMode].dwPattern);
		if (wCollide)
		{
			hHit = UnitUtilFindUnitAtPoint(hRoom, nX, nY, (int (__fastcall *)(UNIT *,void *))gptMissileModeChart[eMode].pfnUnitTest, &tArg, dwSize);
			if (hHit != NULL)
				return MissModeCollide(ptGame, hMissile, hHit, FALSE);
			if (wCollide & 4)
			{
				MissModeCollide(ptGame, hMissile, NULL, TRUE);
				return 2;
			}
		}
	}
	return 1;
}

void __fastcall MissModeCreateOnStep(GAME *ptGame, UNIT *hMissile, int eMissile, int nFrames, int nSubLoops)
{
	MISSILECREATE tCreate;

	if (!StepTestSquareCrossed(hMissile->ptPath))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_VELOCITY;
	if (nFrames > 0)
	{
		tCreate.nRange = nFrames;
		tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_VELOCITY | MISSFLAG_RANGE;
	}
	if (nSubLoops > 0)
	{
		tCreate.nSubLoops = nSubLoops;
		tCreate.dwFlags |= MISSFLAG_SUBLOOP;
	}
	tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
	if (tCreate.hSource == NULL)
		return;
	tCreate.hSpawnLocation = hMissile;
	tCreate.eMissile = eMissile;
	tCreate.nX = UnitReadX(hMissile);
	tCreate.nY = UnitReadY(hMissile);
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.nSubLoops = tCreate.nLevel * 2 - 2;
	MissilesCreate(ptGame, &tCreate);
}

int __fastcall MissModeModePoisonJav(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	int nLoops;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt != NULL && ptTxt->SubMissile[0] >= 0)
	{
		nLoops = MissileCalcMissFormula(hMissile, SUnitGetOwner(ptGame, hMissile), ptTxt->SrvCalc1, UnitGetClass(hMissile), MissileGetLevel(hMissile));
		MissModeCreateOnStep(ptGame, hMissile, ptTxt->SubMissile[0], 0, nLoops);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeCloud(GAME *ptGame, UNIT *hMissile)
{
	void *ptPath;

	ptPath = hMissile->ptPath;
	if (ptPath != NULL && PathGetVelocity(ptPath))
		return MissModeModeDefault(ptGame, hMissile);
	CollisnSetPoint(UnitGetPathRoom(hMissile), UnitReadX(hMissile), UnitReadY(hMissile), 64);
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeFire(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	int nFrame;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MissModeModeDefault(ptGame, hMissile);
	nFrame = hMissile->nAnimPos >> 8;
	CollisnSetSize(UnitGetPathRoom(hMissile), UnitReadX(hMissile), UnitReadY(hMissile), UnitGetSizeX(hMissile), 64);
	if (nFrame == ptTxt->SubStart - 1)
		hMissile->nAnimPos = (nFrame + SeedRoll(&hMissile->tSeed, ptTxt->SubStop - ptTxt->SubStart)) << 8;
	else if (MissileGetRangeLeft(hMissile) == ptTxt->SubStart)
		hMissile->nAnimPos = (ptTxt->SubStart - 3) << 8;
	else if (MissileGetRangeLeft(hMissile) < ptTxt->SubStart)
	{
		nFrame -= 2;
		if (nFrame < 0)
			nFrame = 0;
		hMissile->nAnimPos = nFrame << 8;
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeFirewallMaker(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	UNIT *hOwner;
	int nX, nY;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return 2;
	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] < 0)
		return 2;
	if (hMissile->ptPath == NULL)
		return 2;
	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		MISSILECREATE tCreate;

		nX = UnitReadX(hMissile);
		nY = UnitReadY(hMissile);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
		tCreate.hSource = hOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nSkill = MissileGetIndexedByte(hMissile);
		tCreate.nLevel = MissileGetLevel(hMissile);
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		tCreate.eMissile = ptTxt->SubMissile[0];
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeGuided(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	UNIT *hOwner, *hTarget;
	void *ptPath;
	int nEvery, nDistance;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return 2;
	if (SUnitIsDead(hOwner))
		return 2;
	if (DungeonRoomIsTown(UnitGetPathRoom(hMissile)))
		return 2;
	if (MissileGetScratchFirst(hMissile) & 1)
	{
		SUnitUpdateTarget(ptGame, hMissile);
		ptPath = hMissile->ptPath;
		hTarget = SUnitGetTarget(ptGame, hMissile);
		if (hTarget != NULL && (SUnitIsDead(hTarget) || !SUnitIsHostile(ptGame, hOwner, hTarget)))
			hTarget = NULL;
		nEvery = ptTxt->Param[0];
		if (nEvery <= 0)
			nEvery = 5;
		if (hTarget != NULL && !(MissileGetRangeLeft(hMissile) % nEvery))
		{
			nDistance = UnitGetProximityMetric(hMissile, hTarget);
			if (nDistance > 3 && nDistance < 25)
				PathCompute(ptPath, hMissile, 0);
		}
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeMonBlizCenter(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	int nSteps, nDivisor, nRadius, nEvery;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL && ptTxt->SubMissile[0] < 0)
		return 2;
	nSteps = MissileGetLevel(hMissile);
	nDivisor = ptTxt->Param[2];
	if (nDivisor < 1)
		nDivisor = 1;
	nSteps /= nDivisor;
	nRadius = ptTxt->Param[0] + (nSteps < 2 ? 2 : nSteps);
	nEvery = ptTxt->Param[1] - nSteps;
	if (nEvery < 3)
		nEvery = 3;
	MissModeCreateNearby(ptGame, hMissile, nRadius, nEvery, ptTxt->SubMissile[0], 5);
	return MissModeModeDefault(ptGame, hMissile);
}

UNIT *__fastcall MissModeCreateNearby(GAME *ptGame, UNIT *hMissile, int nRange, int nDelay, int eMissile, DWORD dwPattern)
{
	MISSILECREATE tCreate;
	UNIT *hOwner;
	D2SEED *ptSeed;
	int nRollX, nRollY;

	if (nDelay == 0)
		return NULL;
	if (MissileCalcRangeUsed(hMissile) % nDelay)
		return NULL;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return NULL;
	if (UnitGetPathRoom(hMissile) == NULL)
		return NULL;
	ptSeed = &hMissile->tSeed;
	SeedSet(ptSeed, UnitReadX(hMissile) + MissileCalcRangeUsed(hMissile));
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL;
	tCreate.hSource = hOwner;
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.eMissile = eMissile;
	nRange--;
	nRollX = SeedRoll(ptSeed, nRange * 2) - nRange;
	nRollY = SeedRoll(ptSeed, nRange * 2) - nRange;
	tCreate.nX = UnitReadX(hMissile) + nRollX;
	tCreate.nY = UnitReadY(hMissile) + nRollY;
	if (CollisnTestPoint(UnitGetPathRoom(hMissile), tCreate.nX, tCreate.nY, dwPattern))
		return NULL;
	return MissilesCreate(ptGame, &tCreate);
}

int __fastcall MissModeModeBatLightning(GAME *ptGame, UNIT *hMissile)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	int nX, nY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL && ptTxt->SubMissile[0] < 0)
		return 2;
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_POSITION;
		tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nSkill = MissileGetIndexedByte(hMissile);
		tCreate.nLevel = MissileGetLevel(hMissile);
		tCreate.eMissile = ptTxt->SubMissile[0];
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeBlizzardCenter(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	int nSkill, nLevel, nRadius, nEvery;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL && ptTxt->SubMissile[0] < 0)
		return 2;
	nSkill = MissileGetIndexedByte(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return 2;
	nLevel = MissileGetLevel(hMissile);
	nRadius = SkillsCalcSkillsFormula(SUnitGetOwner(ptGame, hMissile), ptSkill->calc[0], nSkill, nLevel);
	nEvery = SkillsCalcSkillsFormula(SUnitGetOwner(ptGame, hMissile), ptSkill->calc[1], nSkill, nLevel);
	MissModeCreateNearby(ptGame, hMissile, nRadius, nEvery, ptTxt->SubMissile[0], 5);
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeFingerMageSpider(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	UNIT *hTarget, *hOwner;
	int nEvery, nX, nY, nTargetX, nTargetY, nStep, nDX, nDY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	hTarget = SUnitGetTarget(ptGame, hMissile);
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hTarget == NULL && hOwner != NULL)
		hTarget = SUnitGetTarget(ptGame, hOwner);
	if (hTarget != NULL)
	{
		nEvery = ptTxt->Param[0];
		if (nEvery <= 0)
			nEvery = 5;
		if (!(MissileGetRangeLeft(hMissile) % nEvery) && UnitGetProximityMetric(hMissile, hTarget) <= ptTxt->Param[1])
		{
			nX = UnitReadX(hMissile);
			nY = UnitReadY(hMissile);
			nTargetX = UnitReadX(hTarget);
			nTargetY = UnitReadY(hTarget);
			nStep = ptTxt->Param[2];
			if (nStep < 1)
				nStep = 1;
			nDX = 0;
			nDY = 0;
			if (nTargetX > nX)
				nDX = nStep;
			else if (nTargetX < nX)
				nDX = -nStep;
			if (nTargetY > nY)
				nDY = nStep;
			else if (nTargetY < nY)
				nDY = -nStep;
			PathSetTargetCoord(hMissile->ptPath, UnitReadX(hMissile) + nDX, UnitReadY(hMissile) + nDY);
			PathCompute(hMissile->ptPath, hMissile, 0);
		}
		return MissModeModeDefault(ptGame, hMissile);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeDiabWallMaker(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	int nX, nY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] < 0)
		return 2;
	if (SUnitGetOwner(ptGame, hMissile) == NULL)
		return 2;
	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		MISSILECREATE tCreate;

		nX = UnitReadX(hMissile);
		nY = UnitReadY(hMissile);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
		tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		tCreate.eMissile = ptTxt->SubMissile[0];
		tCreate.nSkill = MissileGetIndexedByte(hMissile);
		tCreate.nLevel = MissileGetLevel(hMissile);
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeBoneWallMaker(GAME *ptGame, UNIT *hMissile)
{
	SKILLSUMMON tSummon;
	SKILLSTXT *ptSkill;
	UNIT *hOwner, *hFirst, *hWall;
	int nSkill, nLevel, nClass, nMode;
	BYTE bPetType;

	if (SUnitGetOwner(ptGame, hMissile) == NULL || !MissileGetScratchSecond(hMissile))
		return 2;
	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		hOwner = SUnitGetOwner(ptGame, hMissile);
		if (hOwner == NULL)
			return 2;
		nSkill = MissileGetIndexedByte(hMissile);
		nLevel = MissileGetLevel(hMissile);
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			return 2;
		nClass = SkillsGetSummonClass(hOwner, 0, nSkill, nLevel, &nMode, NULL, NULL);
		if (nClass < 0)
			return 0;
		bPetType = ptSkill->pettype;
		if (bPetType >= sgptDataTables->nNumPetTypes)
			bPetType = 0;
		hFirst = SUnitFind(ptGame, UNIT_MONSTER, MissileGetScratchFirst(hMissile));
		if (hFirst != NULL)
		{
			memset(&tSummon, 0, sizeof(tSummon));
			tSummon.dwFlags = 13;
			tSummon.hOwner = hOwner;
			tSummon.dwClassId = nClass;
			tSummon.dwAiKind = 0;
			tSummon.dwMode = nMode;
			tSummon.nX = UnitReadX(hMissile);
			tSummon.nY = UnitReadY(hMissile);
			tSummon.dwPetType = bPetType;
			hWall = SkillsSummon(ptGame, &tSummon);
			if (hWall != NULL)
			{
				AiSetOwner(ptGame, hWall, UnitGetId(hFirst), UNIT_MONSTER, 0, 0);
				AiAddMinion(ptGame, hFirst, hWall);
				MonsterUniqueAddMod(ptGame, hWall, 15, 0);
				SkillsNecSetUpPet(ptGame, hOwner, hWall, nSkill, nLevel, 0);
				UnitSetLinkedUnit(hWall, hOwner);
				TargetsAddToFurtherList(ptGame, hWall, 0, 9);
				MissileSetScratchSecond(hMissile, MissileGetScratchSecond(hMissile) - 1);
			}
		}
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeGrimWard(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	int nEvery, nSkill, nLevel;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	nEvery = ptTxt->Param[0] < 1 ? 1 : ptTxt->Param[0];
	if (MissileCalcRangeUsed(hMissile) % nEvery)
		return MissModeModeDefault(ptGame, hMissile);
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	if (nSkill <= 0 || nLevel <= 0)
		return 2;
	SkillsCallDoFunction(ptGame, hMissile, ptTxt->Param[1], nSkill, nLevel);
	return MissModeModeDefault(ptGame, hMissile);
}

static const int sganOrbX[64] = {30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29};
static const int sganOrbY[64] = {0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2};
extern const int gnOrbMissiles = sizeof(sganOrbX) / sizeof(sganOrbX[0]);

int __fastcall MissModeModeFrozenOrb(GAME *ptGame, UNIT *hMissile)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	UNIT *hOwner;
	int nEvery, nDirection;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] < 0)
		return 2;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return 2;
	nEvery = ptTxt->Param[0] < 1 ? 1 : ptTxt->Param[0];
	if (MissileCalcRangeUsed(hMissile) % nEvery > 0)
		return MissModeModeDefault(ptGame, hMissile);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETREL;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hMissile;
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.eMissile = ptTxt->SubMissile[0];
	nDirection = MissileGetScratchFirst(hMissile) % 64;
	if (nDirection < 0)
		nDirection = -nDirection;
	tCreate.nDX = sganOrbX[nDirection];
	tCreate.nDY = sganOrbY[nDirection];
	nDirection = (ptTxt->Param[1] + nDirection) % 64;
	MissileSetScratchFirst(hMissile, nDirection);
	MissilesCreate(ptGame, &tCreate);

	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeFrozenOrbNova(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	int nEvery, nFrame, nDX, nDY, nOldX, nNegB;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	nEvery = ptTxt->Param[1] < 1 ? 1 : ptTxt->Param[1];
	nFrame = MissileCalcRangeUsed(hMissile);
	if (nFrame >= ptTxt->Param[0] || nFrame % nEvery)
		return MissModeModeDefault(ptGame, hMissile);
	nDX = MissileGetScratchFirst(hMissile);
	nDY = MissileGetScratchSecond(hMissile);
	if (nDX > 0)
	{
		if (nDY > 0)
			nNegB = -nDY;
		else
			nNegB = -nDY;
	}
	else
		nNegB = -nDY;
	nOldX = nDX;
	nDX = (nDX + nNegB) / 2;
	nDY = (nOldX + nDY) / 2;
	PathSetTargetCoord(hMissile->ptPath, UnitReadX(hMissile) + nDX, UnitReadY(hMissile) + nDY);
	PathCompute(hMissile->ptPath, hMissile, 0);
	MissileSetScratchFirst(hMissile, nDX);
	MissileSetScratchSecond(hMissile, nDY);
	return MissModeModeDefault(ptGame, hMissile);
}

void __fastcall MissModeOpenPortal(GAME *ptGame, UNIT *hMissile, int nLevelId)
{
	UNIT *hOwner;

	MissileSetScratchFirst(hMissile, 1);
	hOwner = SUnitGetOwner(ptGame, hMissile);
	SkillsOpenPortal(ptGame, hOwner, UnitGetPathRoom(hMissile), UnitReadX(hMissile), UnitReadY(hMissile), nLevelId, NULL, 60, TRUE);
	DungeonRoomSetHold(UnitGetPathRoom(hMissile), TRUE);
}

int __fastcall MissModeModeCairnStones(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	int nFrame;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	nFrame = MissileGetRangeLeft(hMissile);
	if (ptTxt->SubMissile[0] > 0 && nFrame < ptTxt->nRange - ptTxt->Param[0] && nFrame > ptTxt->Param[0])
		MissModeCreateNearby(ptGame, hMissile, ptTxt->Param[2], ptTxt->Param[1], ptTxt->SubMissile[0], 5);
	if (ptTxt->Param[3] >= 0 && !MissileGetScratchFirst(hMissile) && nFrame <= ptTxt->Param[4] + ptTxt->Param[0])
		MissModeOpenPortal(ptGame, hMissile, ptTxt->Param[3]);
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeTowerChestSpawner(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	OBJOPERATE tOperate;
	COLPOINT tFrom, tTo;
	ITEMCREATE tCreate;
	GAMEROOM *hRoom;
	UNIT *hObject;
	DWORD dwId;
	int nFrame, nEvery, nRadius, nLevel;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	nFrame = MissileGetRangeLeft(hMissile);
	if (nFrame == 1)
	{
		hObject = SUnitFind(ptGame, UNIT_OBJECT, MissileGetScratchFirst(hMissile));
		if (hObject != NULL)
			SUnitSetEvent(hObject, 92, NULL);
	}
	if (nFrame == ptTxt->nRange - ptTxt->Param[0])
	{
		dwId = MissileGetScratchFirst(hMissile);
		tOperate.ptGame = ptGame;
		tOperate.hPlayer = NULL;
		hObject = SUnitFind(ptGame, UNIT_OBJECT, dwId);
		if (hObject != NULL)
		{
			tOperate.hObject = hObject;
			tOperate.ptSeed = &hObject->tSeed;
			tOperate.dwClassId = UnitGetClass(hObject);
			ObjectModeOperateTowerChest(&tOperate);
		}
		MissileSetScratchSecond(hMissile, 1);
	}
	if (MissileGetScratchSecond(hMissile))
	{
		nEvery = ptTxt->Param[1] * 4;
		if (nEvery < 1)
			nEvery = 1;
		if (!(nFrame % nEvery))
		{
			UnitGetPosition(hMissile, &tFrom);
			nRadius = ptTxt->Param[2];
			tFrom.nX += SeedRoll(&hMissile->tSeed, nRadius * 2 + 1) - nRadius;
			tFrom.nY += SeedRoll(&hMissile->tSeed, nRadius * 2 + 1) - nRadius;
			hRoom = ITEMSFindDropSpot(UnitGetPathRoom(hMissile), &tFrom, &tTo, 1);
			if (hRoom != NULL)
			{
				nLevel = LvlTblsGetMonLvl(DungeonRoomGetLevelId(hRoom), ptGame->bDifficultyLevel, ptGame->fExpansion);
				memset(&tCreate, 0, sizeof(tCreate));
				tCreate.hSpawner = hMissile;
				tCreate.ptSeed = NULL;
				tCreate.ptGame = ptGame;
				tCreate.wVersion = ptGame->wField50New;
				tCreate.dwClassId = ItemTblsFindItemIndexByCode(543452263);
				tCreate.nX = tTo.nX;
				tCreate.nY = tTo.nY;
				tCreate.dwMode = 3;
				tCreate.hRoom = hRoom;
				tCreate.wCreateFlags = 1;
				tCreate.dwQuality = 2;
				tCreate.nLevel = nLevel;
				ITEMSCreateFromRecord(ptGame, &tCreate, 0);
			}
		}
	}
	return MissModeModeDefault(ptGame, hMissile);
}

static __inline void MissModeMoveToOwner(GAME *ptGame, UNIT *hMissile)
{
	UNIT *hOwner;
	void *ptPath;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	ptPath = hMissile->ptPath;
	if (hOwner == NULL || ptPath == NULL)
		return;
	StepTeleportUnit(ptPath, hMissile, UnitGetPathRoom(hOwner), UnitReadX(hOwner), UnitReadY(hOwner));
}

int __fastcall MissModeModeRideOwner(GAME *ptGame, UNIT *hMissile)
{
	UNIT *hOwner;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL || SUnitIsDead(hOwner))
	{
		MissModeCollide(ptGame, hMissile, NULL, TRUE);
		return 2;
	}
	MissModeMoveToOwner(ptGame, hMissile);
	MissileSetRangeLeft(hMissile, 10);
	MissModeModeDefault(ptGame, hMissile);
	return 1;
}

int __fastcall MissModeModeDistract(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	if (ptTxt->SubMissile[0] && StepTestSquareCrossed(hMissile->ptPath))
		SkillsCreateMissileAt(ptGame, SUnitGetOwner(ptGame, hMissile), MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), ptTxt->SubMissile[0], UnitReadX(hMissile), UnitReadY(hMissile));
	return MissModeModeRideOwner(ptGame, hMissile);
}

int __fastcall MissModeModeLightningJavelin(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	void *ptPath;
	int nX, nY, nDX, nDY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] == 0)
		return 2;
	ptPath = hMissile->ptPath;
	if (ptPath == NULL)
		return 2;
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	if (MissileCalcRangeUsed(hMissile) < 2)
	{
		nDX = PathGetTargetX(hMissile->ptPath) - nX;
		nDY = PathGetTargetY(hMissile->ptPath) - nY;
		MissileSetScratchFirst(hMissile, -nDY);
		MissileSetScratchSecond(hMissile, nDX);
	}
	if (StepTestSquareCrossed(ptPath))
	{
		MISSILECREATE tCreate;

		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL | MISSFLAG_SUBLOOP;
		tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nSkill = MissileGetIndexedByte(hMissile);
		tCreate.nLevel = MissileGetLevel(hMissile);
		tCreate.nSubLoops = ptTxt->Param[0];
		tCreate.eMissile = ptTxt->SubMissile[0];
		tCreate.nDX = MissileGetScratchFirst(hMissile);
		tCreate.nDY = MissileGetScratchSecond(hMissile);
		MissilesCreate(ptGame, &tCreate);
		tCreate.nDX = -MissileGetScratchFirst(hMissile);
		tCreate.nDY = -MissileGetScratchSecond(hMissile);
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeLeaveTrail(GAME *ptGame, UNIT *hMissile)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	int nLoops;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] == 0)
		return 2;
	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		memset(&tCreate, 0, sizeof(tCreate));
		nLoops = ptTxt->Param[0];
		tCreate.dwFlags = MISSFLAG_POSITION;
		if (nLoops > 0)
		{
			tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_SUBLOOP;
			tCreate.nSubLoops = nLoops;
		}
		tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.nX = UnitReadX(hMissile);
		tCreate.nY = UnitReadY(hMissile);
		tCreate.nSkill = MissileGetIndexedByte(hMissile);
		tCreate.nLevel = MissileGetLevel(hMissile);
		tCreate.eMissile = ptTxt->SubMissile[0];
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeEruption(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	int nSkill, nLevel, nRadius, nEvery;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] == 0)
		return 2;
	nSkill = MissileGetIndexedByte(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return 2;
	nLevel = MissileGetLevel(hMissile);
	nRadius = SkillsCalcSkillsFormula(SUnitGetOwner(ptGame, hMissile), ptSkill->calc[0], nSkill, nLevel);
	nEvery = SkillsCalcSkillsFormula(SUnitGetOwner(ptGame, hMissile), ptSkill->calc[1], nSkill, nLevel);
	MissModeCreateNearby(ptGame, hMissile, nRadius, nEvery, ptTxt->SubMissile[0], 69);
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeSpawnVines(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	int nFrame, nEvery;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] == 0)
		return 2;
	nFrame = MissileCalcRangeUsed(hMissile);
	nEvery = ptTxt->Param[0];
	if (nEvery < 1)
		nEvery = 1;
	if (!(nFrame % nEvery))
		SkillsCreateMissileAt(ptGame, SUnitGetOwner(ptGame, hMissile), MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), ptTxt->SubMissile[0], UnitReadX(hMissile), UnitReadY(hMissile));
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeTornado(GAME *ptGame, UNIT *hMissile)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nFrame, nEvery, nRadius;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	nSkill = MissileGetIndexedByte(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return 2;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	nLevel = MissileGetLevel(hMissile);
	nFrame = MissileCalcRangeUsed(hMissile);
	nEvery = ptTxt->Param[0];
	if (nEvery <= 0)
	{
		nEvery = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[3], nSkill, nLevel);
		if (nEvery < 1)
			nEvery = 1;
	}
	if (!(nFrame % nEvery))
	{
		MissModeSetDamage(ptGame, hOwner, hMissile, NULL, &tDamage);
		nRadius = ptTxt->Param[1];
		if (nRadius <= 0)
		{
			nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->aurarangecalc, nSkill, nLevel);
			if (nRadius < 1)
				nRadius = 1;
		}
		tDamage.dwFlags0 |= ptTxt->HitFlags;
		tDamage.wFlags |= ptTxt->ResultFlags;
		SkillsAreaDamage(ptGame, hMissile, 0, 0, nRadius, &tDamage, ptSkill->aurafilter);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeVolcano(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nRadius, nEvery, nFrame, nDX, nDY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] < 0)
		return 2;
	nSkill = MissileGetIndexedByte(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return 2;
	nLevel = MissileGetLevel(hMissile);
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MissModeModeDefault(ptGame, hMissile);
	nRadius = ptTxt->Param[1];
	if (nRadius <= 0)
	{
		nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->aurarangecalc, nSkill, nLevel);
		if (nRadius < 1)
			nRadius = 1;
	}
	nEvery = ptTxt->Param[0];
	if (nEvery <= 0)
	{
		nEvery = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[3], nSkill, nLevel);
		if (nEvery < 1)
			nEvery = 1;
	}
	nFrame = MissileCalcRangeUsed(hMissile);
	if (nFrame > ptTxt->Param[2] && nFrame < ptTxt->Param[3] && !(nFrame % nEvery))
	{
		MISSILECREATE tCreate;

		SeedSet(&hMissile->tSeed, MissileGetScratchFirst(hMissile));
		nDX = SeedRoll(&hMissile->tSeed, nRadius * 2 + 1) - nRadius;
		nDY = SeedRoll(&hMissile->tSeed, nRadius * 2 + 1) - nRadius;
		MissileSetScratchFirst(hMissile, SeedGetLow(&hMissile->tSeed));
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_TARGETABS | MISSFLAG_HEIGHT | MISSFLAG_ARRIVE;
		tCreate.hSource = hOwner;
		tCreate.hSpawnLocation = hMissile;
		tCreate.nDX = UnitReadX(hMissile) + nDX;
		tCreate.nDY = UnitReadY(hMissile) + nDY;
		tCreate.field_24 = ptTxt->Param[4];
		tCreate.nSkill = nSkill;
		tCreate.nLevel = nLevel;
		tCreate.eMissile = ptTxt->SubMissile[0];
		MissilesCreate(ptGame, &tCreate);
	}

	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeRecycleWait(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nLife, nMax;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	nSkill = MissileGetIndexedByte(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return 2;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL || SUnitIsDead(hOwner))
		return MissModeModeDefault(ptGame, hMissile);
	nLevel = MissileGetLevel(hMissile);
	if (MissileCalcRangeUsed(hMissile) == ptTxt->Param[0])
	{
		nLife = StatsUnitGetValue(hOwner, STATS_HITPOINTS, 0) >> 8;
		nMax = StatsUnitCalcMaxHp(hOwner) >> 8;
		if (nLife < nMax)
		{
			nLife += UnitCalcPercent(nMax, SkillsCalcSkillsFormula(hOwner, ptSkill->calc[0], nSkill, nLevel), 100);
			if (nLife >= nMax)
				nLife = nMax;
			StatsUnitSetValue(hOwner, STATS_HITPOINTS, nLife << 8, 0);
			if (ptTxt->ProgOverlay > 0 && ptTxt->ProgOverlay < sgptDataTables->nNumOverlays)
				UnitAddAnimOverlay(hOwner, ptTxt->ProgOverlay, 0);
		}
	}

	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeVineRecycleWait(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nMana, nMax;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	nSkill = MissileGetIndexedByte(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return 2;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL || SUnitIsDead(hOwner))
		return MissModeModeDefault(ptGame, hMissile);
	nLevel = MissileGetLevel(hMissile);
	if (MissileCalcRangeUsed(hMissile) == ptTxt->Param[0])
	{
		nMana = StatsUnitGetValue(hOwner, STATS_MANA, 0) >> 8;
		nMax = StatsUnitCalcMaxMana(hOwner) >> 8;
		if (nMana < nMax)
		{
			nMana += UnitCalcPercent(nMax, SkillsCalcSkillsFormula(hOwner, ptSkill->calc[0], nSkill, nLevel), 100);
			if (nMana >= nMax)
				nMana = nMax;
			StatsUnitSetValue(hOwner, STATS_MANA, nMana << 8, 0);
			if (ptTxt->ProgOverlay > 0 && ptTxt->ProgOverlay < sgptDataTables->nNumOverlays)
				UnitAddAnimOverlay(hOwner, ptTxt->ProgOverlay, 0);
		}
	}

	return MissModeModeDefault(ptGame, hMissile);
}

static __inline D2SEED *MissModeGetSeed(UNIT *hUnit)
{
	if (hUnit == NULL)
		return NULL;
	return &hUnit->tSeed;
}

int __fastcall MissModeModeRabies(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hSpreader, *hOwner, *hMade;
	void *ptList;
	int nEvery, nRadius;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] < 0)
		return 2;
	ptSkill = SkillsGetRec(MissileGetIndexedByte(hMissile));
	if (ptSkill == NULL)
		return 2;
	hSpreader = SUnitFind(ptGame, MissileGetScratchFirst(hMissile), MissileGetScratchSecond(hMissile));
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hSpreader == NULL || hOwner == NULL || SUnitIsDead(hOwner) || MissileGetRangeLeft(hMissile) < 0)
	{
		MissModeCollide(ptGame, hMissile, NULL, TRUE);
		return 2;
	}
	MissModeMoveToOwner(ptGame, hMissile);
	nEvery = ptTxt->Param[0] < 1 ? 1 : ptTxt->Param[0];
	if (!(MissileCalcRangeUsed(hMissile) % nEvery))
	{
		MISSILECREATE tCreate;

		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_TARGETREL;
		tCreate.eMissile = ptTxt->SubMissile[0];
		tCreate.hSource = hSpreader;
		tCreate.hSpawnLocation = hMissile;
		tCreate.nSkill = MissileGetIndexedByte(hMissile);
		tCreate.nLevel = MissileGetLevel(hMissile);
		nRadius = ptTxt->Param[1];
		tCreate.nDX = SeedRoll(MissModeGetSeed(hSpreader), nRadius * 2 + 1) - nRadius;
		tCreate.nDY = SeedRoll(MissModeGetSeed(hSpreader), nRadius * 2 + 1) - nRadius;
		hMade = MissilesCreate(ptGame, &tCreate);
		if (ptSkill->auratargetstate > 0)
		{
			ptList = StatsFindListByState(hOwner, ptSkill->auratargetstate);
			if (hMade != NULL && ptList != NULL)
				MissileSetScratchFirst(hMade, StatsGetListEndFrame(ptList));
		}
	}
	MissModeModeDefault(ptGame, hMissile);
	return 1;
}

int __fastcall MissModeModeBothWays(GAME *ptGame, UNIT *hMissile)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	UNIT *hOwner;
	int nDX, nDY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] < 0)
		return 2;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
	{
		MissModeCollide(ptGame, hMissile, NULL, FALSE);
		return 2;
	}
	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		nDX = MissileGetScratchFirst(hMissile);
		nDY = MissileGetScratchSecond(hMissile);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_TARGETREL;
		tCreate.hSource = hOwner;
		tCreate.hSpawnLocation = hMissile;
		tCreate.nSkill = MissileGetIndexedByte(hMissile);
		tCreate.nLevel = MissileGetLevel(hMissile);
		tCreate.nDX = nDX;
		tCreate.nDY = nDY;
		tCreate.eMissile = ptTxt->SubMissile[0];
		MissilesCreate(ptGame, &tCreate);
		tCreate.nDX = -nDX;
		tCreate.nDY = -nDY;
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeTigerWake(GAME *ptGame, UNIT *hMissile)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	int nLevel;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->SubMissile[0] < 0)
		return 2;
	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_POSITION;
		tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.hSpawnLocation = hMissile;
		tCreate.nSkill = MissileGetIndexedByte(hMissile);
		nLevel = MissileGetLevel(hMissile);
		tCreate.eMissile = ptTxt->SubMissile[0];
		tCreate.nLevel = nLevel;
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeGuided(ptGame, hMissile);
}

int __fastcall MissModeModeBaalTaunt(GAME *ptGame, UNIT *hMissile)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	UNIT *hMade;
	int nFrame, nKinds;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	nFrame = MissileCalcRangeUsed(hMissile);
	for (nKinds = 0; nKinds < 3; nKinds++)
	{
		if (ptTxt->SubMissile[nKinds] < 0 || ptTxt->Param[nKinds + 1] <= 0)
			break;
	}
	if (nKinds <= 0)
		return 2;
	if (nFrame < ptTxt->Param[0])
		return MissModeModeCloud(ptGame, hMissile);
	SeedSet(&hMissile->tSeed, UnitReadX(hMissile));
	nKinds = SeedRoll(&hMissile->tSeed, nKinds);
	if (nFrame % ptTxt->Param[nKinds + 1])
		return MissModeModeCloud(ptGame, hMissile);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
	tCreate.hSpawnLocation = hMissile;
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.eMissile = ptTxt->SubMissile[nKinds];
	hMade = MissilesCreate(ptGame, &tCreate);
	if (hMade != NULL)
		MissModeCollide(ptGame, hMade, NULL, TRUE);
	return MissModeModeCloud(ptGame, hMissile);
}

int __fastcall MissModeModeChaosIce(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	D2SEED *ptSeed;
	DWORD dwDirection, dwSide;
	int nEvery, nDX, nDY, nAcrossX, nAcrossY, nNewX, nNewY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	nEvery = ptTxt->Param[0] < 1 ? 1 : ptTxt->Param[0];
	if (MissileCalcRangeUsed(hMissile) % nEvery)
		return MissModeModeDefault(ptGame, hMissile);
	ptSeed = &hMissile->tSeed;
	if (ptSeed == NULL)
		return 2;
	SeedSet(ptSeed, MissileGetScratchFirst(hMissile));
	dwDirection = MissileGetScratchSecond(hMissile);
	nDX = (short)dwDirection;
	nDY = (short)(dwDirection >> 16);
	dwSide = SeedRoll(ptSeed, 2);
	if (dwSide)
	{
		nAcrossX = -nDY;
		nAcrossY = nDX;
	}
	else
	{
		nAcrossX = nDY;
		nAcrossY = -nDX;
	}
	nNewX = (nDX * 4 + nAcrossX) / 4;
	nNewY = (nDY * 4 + nAcrossY) / 4;
	if (nNewX == 0)
		nNewX = 1;
	if (nNewY == 0)
		nNewY = 1;
	PathSetTargetCoord(hMissile->ptPath, UnitReadX(hMissile) + nNewX, UnitReadY(hMissile) + nNewY);
	PathCompute(hMissile->ptPath, hMissile, 0);
	MissileSetScratchFirst(hMissile, SeedGetLow(ptSeed));
	MissileSetScratchSecond(hMissile, (WORD)nNewX + ((WORD)nNewY << 16));

	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeHitFireBall(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nRadius, nX, nY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	nRadius = ptTxt->sHitPar[0];
	if (nRadius <= 0)
	{
		nSkill = MissileGetIndexedByte(hMissile);
		nLevel = MissileGetLevel(hMissile);
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			return MISSHIT_END;
		nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[0], nSkill, nLevel);
		if (nRadius < 1)
			nRadius = 1;
	}
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	memset(&tDamage, 0, sizeof(tDamage));
	MissModeRollElement(ptGame, hMissile, hTarget, &tDamage);
	tDamage.dwFlags0 |= ptTxt->HitFlags;
	tDamage.wFlags |= ptTxt->ResultFlags;
	SkillsAreaDamage(ptGame, hOwner, nX, nY, nRadius, &tDamage, 0);
	return MISSHIT_END;
}

int __fastcall MissModeHitExplode(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nRadius, nX, nY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	nRadius = ptTxt->sHitPar[0];
	if (nRadius <= 0)
	{
		nSkill = MissileGetIndexedByte(hMissile);
		nLevel = MissileGetLevel(hMissile);
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			return MISSHIT_END;
		nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[0], nSkill, nLevel);
		if (nRadius < 1)
			nRadius = 1;
	}
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	memset(&tDamage, 0, sizeof(tDamage));
	MissModeSetDamage(ptGame, hOwner, hMissile, hTarget, &tDamage);
	tDamage.dwFlags0 |= ptTxt->HitFlags;
	tDamage.wFlags |= ptTxt->ResultFlags;
	SkillsAreaDamage(ptGame, hOwner, nX, nY, nRadius, &tDamage, 0);
	return MISSHIT_END;
}

int __fastcall MissModeHitRing(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END | MISSHIT_DAMAGE;
	if (hTarget == NULL)
		hTarget = hMissile;
	MissModeCreateRing(ptGame, SUnitGetOwner(ptGame, hMissile), hTarget, ptTxt->HitSubMissile[0], MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), ptTxt->sHitPar[0], ptTxt->sHitPar[1], ptTxt->sHitPar[2]);
	return MISSHIT_END | MISSHIT_DAMAGE;
}

int __fastcall MissModeHitSplash(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nRadius, nX, nY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	nRadius = ptTxt->sHitPar[0];
	if (nRadius == 0)
	{
		nSkill = MissileGetIndexedByte(hMissile);
		nLevel = MissileGetLevel(hMissile);
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			return MISSHIT_END;
		nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->aurarangecalc, nSkill, nLevel);
		if (nRadius < 1)
			nRadius = 1;
	}
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	memset(&tDamage, 0, sizeof(tDamage));
	MissModeSetDamage(ptGame, hOwner, hMissile, hTarget, &tDamage);
	tDamage.wFlags |= ptTxt->ResultFlags;
	tDamage.dwFlags0 |= ptTxt->HitFlags;
	return SkillsAreaDamage(ptGame, hOwner, nX, nY, nRadius, &tDamage, 0) ? MISSHIT_END : MISSHIT_END | MISSHIT_DAMAGE;
}

int __fastcall MissModeHitPotion(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	if (hTarget == NULL)
		return MissModeHitSplash(ptGame, hMissile, NULL);
	return 0;
}

int __fastcall MissModeHitHolyBolt(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nMin, nMax, nHeal, nLife;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	if (hTarget == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (ptTxt->sHitPar[0] && hOwner != NULL && (SUnitIsTargetPet(ptGame, hOwner, hTarget, nSkill) || SUnitIsTargetAlly(ptGame, hOwner, hTarget, nSkill)))
	{
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			return MISSHIT_END;
		nMin = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[0], nSkill, nLevel) << 8;
		nMax = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[1], nSkill, nLevel) << 8;
		nHeal = SeedRoll(&hMissile->tSeed, nMax - nMin) + nMin;
		if (nHeal <= 0)
			nHeal = MissModeRollRange(hMissile, 21, 22, -1);
		nLife = StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0) + nHeal;
		nMax = StatsUnitCalcMaxHp(hTarget);
		if (nLife >= nMax)
			nLife = nMax;
		StatsUnitSetValue(hTarget, STATS_HITPOINTS, nLife, 0);
		if (ptTxt->ProgOverlay > 0)
			UnitAddAnimOverlay(hTarget, ptTxt->ProgOverlay, 0);
		return MISSHIT_END;
	}
	switch (UnitGetType(hTarget))
	{
	case UNIT_PLAYER:
		if (ptTxt->sHitPar[1] == 0)
			return MISSHIT_END | MISSHIT_DAMAGE;
		break;
	case UNIT_MONSTER:
		switch (ptTxt->sHitPar[1])
		{
		case 0:
			return MISSHIT_END | MISSHIT_DAMAGE;
		case 2:
			if (MonsterRegionUnitIsDemon(hTarget))
				return MISSHIT_END | MISSHIT_DAMAGE;
			break;
		default:
			if (MonsterRegionUnitIsUndead(hTarget))
				return MISSHIT_END | MISSHIT_DAMAGE;
			break;
		}
		break;
	}
	return MISSHIT_IGNORE;
}

int __fastcall MissModeHitBlaze(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	int nResult;

	nResult = MISSHIT_DAMAGE;
	if (hTarget == NULL)
		return nResult;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_DAMAGE;
	if (hTarget == hOwner && StatsGetState(hOwner, STATE_BLAZE))
		nResult = 0;
	return nResult;
}

int __fastcall MissModeHitMakeMonster(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	int nMode;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->sHitPar[0] < 0 || ptTxt->sHitPar[0] >= sgptDataTables->nMonsterStats)
		return MISSHIT_END;
	nMode = 1;
	if (ptTxt->sHitPar[1] >= 0 && ptTxt->sHitPar[1] < 16)
		nMode = ptTxt->sHitPar[1];
	MonsterSpawnClass(ptGame, UnitGetPathRoom(hMissile), ptTxt->sHitPar[0], UnitReadX(hMissile), UnitReadY(hMissile), nMode);
	return MISSHIT_END;
}

int __fastcall MissModeHitImmolationArrow(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nRadius, nFrames;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (ptTxt->HitSubMissile[0] >= 0)
	{
		StatsUnitSetValue(hMissile, STATS_COLDLENGTH, 0, 0);
		StatsUnitSetValue(hMissile, STATS_ITEM_FREEZE, 0, 0);
		nRadius = ptTxt->sHitPar[0];
		if (nRadius <= 0)
		{
			nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[0], nSkill, nLevel);
			if (nRadius < 1)
				nRadius = 1;
		}
		nFrames = MissileCalcMissFormula(hMissile, hOwner, ptTxt->SHitCalc1, UnitGetClass(hMissile), nLevel);
		MissModeCreateInRadius(ptGame, hMissile, nRadius, ptTxt->HitSubMissile[0], nFrames);
	}
	nRadius = ptTxt->sHitPar[1];
	if (nRadius <= 0)
	{
		nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[1], nSkill, nLevel);
		if (nRadius < 1)
			nRadius = 1;
	}
	memset(&tDamage, 0, sizeof(tDamage));
	MissModeRollElement(ptGame, hMissile, hTarget, &tDamage);
	tDamage.dwFlags0 |= ptTxt->HitFlags;
	tDamage.wFlags |= ptTxt->ResultFlags;
	SkillsAreaDamage(ptGame, SUnitGetOwner(ptGame, hMissile), UnitReadX(hMissile), UnitReadY(hMissile), nRadius, &tDamage, 0);
	return MISSHIT_END | MISSHIT_DAMAGE;
}

static __inline void MissModeRestartGuided(UNIT *hTarget, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	void *ptPath;
	DWORD dwDirection, dwHigh;
	int nRange, nDistance, nX, nY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	if (hTarget != NULL && SUnitIsDead(hTarget))
		hTarget = NULL;
	nRange = ptTxt->nRange + (MissileGetLevel(hMissile) - 1) * ptTxt->LevRange;
	MissileSetRange(hMissile, nRange);
	MissileSetRangeLeft(hMissile, nRange);
	ptPath = hMissile->ptPath;
	if (hTarget != NULL)
	{
		PathSetTarget(ptPath, hTarget);
		MissileSetScratchFirst(hMissile, 5);
		nDistance = UnitGetProximityMetric(hMissile, hTarget);
	}
	else
	{
		dwDirection = MissileGetScratchSecond(hMissile);
		dwHigh = dwDirection >> 16;
		nX = (short)dwDirection + UnitReadX(hMissile);
		nY = (short)dwHigh + UnitReadY(hMissile);
		PathSetTargetCoord(ptPath, nX, nY);
		MissileSetScratchFirst(hMissile, 6);
		nDistance = UnitUtilGetDistance(hMissile, nX, nY);
	}
	if (nDistance < 25)
		PathCompute(ptPath, hMissile, 0);
}

static __inline BOOL MissModeFindNextGuided(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	UNIT *hOwner;
	int nRadius;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return TRUE;
	nRadius = ptTxt->Param[1];
	if (MissileGetScratchFirst(hMissile) & 4)
		return TRUE;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return TRUE;
	MissModeRestartGuided(SkillsFindNextAt(ptGame, hOwner, UnitReadX(hMissile), UnitReadY(hMissile), nRadius, 3, -1, NULL), hMissile);
	return FALSE;
}

int __fastcall MissModeHitGuided(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DWORD dwState;
	WORD wCollide;
	void *ptPath;

	if (DungeonRoomIsTown(UnitGetPathRoom(hMissile)))
		return MISSHIT_END;
	dwState = MissileGetScratchFirst(hMissile);
	if (hTarget == NULL && (dwState & 4))
		return MISSHIT_END;
	ptPath = hMissile->ptPath;
	wCollide = PathGetLineOfSight(ptPath);
	if (hTarget == NULL && (wCollide & 4))
		return MISSHIT_END;
	if (dwState & 1)
	{
		if (hTarget != NULL && hTarget != SUnitGetTarget(ptGame, hMissile))
			return MISSHIT_IGNORE;
	}
	else if (dwState & 2)
	{
		if (MissileGetRangeLeft(hMissile) <= 0)
		{
			if (MissModeFindNextGuided(ptGame, hMissile))
				return MISSHIT_END;
			return MISSHIT_IGNORE;
		}
		return (dwState & 4) ? MISSHIT_END | MISSHIT_DAMAGE : MISSHIT_IGNORE;
	}
	return MISSHIT_END | MISSHIT_DAMAGE;
}

int __fastcall MissModeHitChainLightning(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner, *hLast, *hMade;
	int nJumps, nX, nY, nRadius, nSkill, nLevel;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL || hTarget == NULL)
		return MISSHIT_END | MISSHIT_DAMAGE;
	nJumps = MissileGetScratchFirst(hMissile);
	if (nJumps > 1)
	{
		nX = UnitReadX(hMissile);
		nY = UnitReadY(hMissile);
		nRadius = ptTxt->sHitPar[0];
		if (nRadius <= 0)
		{
			nSkill = MissileGetIndexedByte(hMissile);
			nLevel = MissileGetLevel(hMissile);
			ptSkill = SkillsGetRec(nSkill);
			if (ptSkill == NULL)
				return MISSHIT_END | MISSHIT_DAMAGE;
			nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->aurarangecalc, nSkill, nLevel);
			if (nRadius < 1)
				nRadius = 1;
		}
		hLast = hTarget;
		hTarget = SkillsFindNextAt(ptGame, hOwner, nX, nY, nRadius, 558467, UnitGetId(hTarget), NULL);
		if (hTarget != NULL && hTarget != hLast)
		{
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
			tCreate.hSource = hOwner;
			tCreate.hTarget = hTarget;
			tCreate.eMissile = UnitGetClass(hMissile);
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nDX = UnitReadX(hTarget);
			tCreate.nDY = UnitReadY(hTarget);
			tCreate.nSkill = MissileGetIndexedByte(hMissile);
			tCreate.nLevel = MissileGetLevel(hMissile);
			hMade = MissilesCreate(ptGame, &tCreate);
			if (hMade != NULL)
				MissileSetScratchFirst(hMade, nJumps - 1);
		}
	}
	return MISSHIT_END | MISSHIT_DAMAGE;
}

int __fastcall MissModeHitGlacialSpike(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	int nSkill, nLevel, nRadius, nLength, nX, nY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	nRadius = ptTxt->sHitPar[0];
	if (nRadius <= 0)
	{
		nRadius = SkillsCalcSkillsFormula(SUnitGetOwner(ptGame, hMissile), ptSkill->aurarangecalc, nSkill, nLevel);
		if (nRadius < 1)
			nRadius = 1;
	}
	nLength = ptTxt->sHitPar[1];
	if (nLength <= 0)
		nLength = SkillsCalcSkillsFormula(SUnitGetOwner(ptGame, hMissile), ptSkill->auralencalc, nSkill, nLevel);
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	memset(&tDamage, 0, sizeof(tDamage));
	MissModeRollElement(ptGame, hMissile, hTarget, &tDamage);
	if (nLength > 0)
		MissModeSetElementLength(ptGame, hMissile, hTarget, &tDamage, nLength);
	tDamage.dwFlags0 |= ptTxt->HitFlags;
	tDamage.wFlags |= ptTxt->ResultFlags;
	return SkillsAreaDamage(ptGame, SUnitGetOwner(ptGame, hMissile), nX, nY, nRadius, &tDamage, 0) ? MISSHIT_END : MISSHIT_END | MISSHIT_DAMAGE;
}

int __fastcall MissModeHitMakeFourAndHit(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	UNIT *hMade;
	int i;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
	tCreate.hSpawnLocation = hMissile;
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	for (i = 0; i < 4; i++)
	{
		if (ptTxt->HitSubMissile[i] > 0)
		{
			tCreate.eMissile = ptTxt->HitSubMissile[i];
			hMade = MissilesCreate(ptGame, &tCreate);
			if (hMade != NULL && ptTxt->sHitPar[0] > 0)
				MissModeCollide(ptGame, hMade, hTarget, TRUE);
		}
	}
	return MISSHIT_END | MISSHIT_DAMAGE;
}

int __fastcall MissModeHitMakeFour(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	UNIT *hMade;
	int i;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
	tCreate.hSpawnLocation = hMissile;
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	for (i = 0; i < 4; i++)
	{
		if (ptTxt->HitSubMissile[i] > 0)
		{
			tCreate.eMissile = ptTxt->HitSubMissile[i];
			hMade = MissilesCreate(ptGame, &tCreate);
			if (hMade != NULL && ptTxt->sHitPar[0] > 0)
				MissModeCollide(ptGame, hMade, hTarget, TRUE);
		}
	}
	return MISSHIT_END;
}

static void __fastcall MissModeCreateDebris(GAME *ptGame, UNIT *hMissile, int eMissile, int nFrames, int nStep);

int __fastcall MissModeHitMeteor(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nX, nY, nRadius, nResult, nFrames;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	nRadius = ptTxt->sHitPar[0];
	if (nRadius <= 0)
	{
		nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->aurarangecalc, nSkill, nLevel);
		if (nRadius < 1)
			nRadius = 1;
	}
	memset(&tDamage, 0, sizeof(tDamage));
	MissModeSetDamage(ptGame, hOwner, hMissile, hTarget, &tDamage);
	tDamage.dwFlags0 |= ptTxt->HitFlags;
	tDamage.wFlags |= ptTxt->ResultFlags;
	nResult = MISSHIT_END;
	if (!SkillsAreaDamage(ptGame, hOwner, nX, nY, nRadius, &tDamage, 0))
		nResult = MISSHIT_END | MISSHIT_DAMAGE;
	if (ptTxt->HitSubMissile[0] >= 0)
	{
		nFrames = SkillsReadParamThreeByLevel(nSkill, nLevel);
		MissModeCreateDebris(ptGame, hMissile, ptTxt->HitSubMissile[0], nFrames, ptTxt->sHitPar[1] < 1 ? 1 : ptTxt->sHitPar[1]);
	}
	return nResult;
}

static const int sganDebrisX[18] = {2, -2, 0, 0, -3, 0, 3, -1, 1, -1, 2, -4, -3, -1, 0, 1, 3, 4};
static const int sganDebrisY[18] = {-2, -2, 2, 5, 3, 3, 3, 2, 1, -1, -1, -2, -2, -3, -4, -3, -3, -2};
/* STAND-IN: dead data: 1.10 has both tables a second time behind the first pair (0x6fd281a8, 0x6fd281f0), read by nobody: the pair of a function that was dropped or expanded */
extern const int gcnDebrisUnreadX[18] = {2, -2, 0, 0, -3, 0, 3, -1, 1, -1, 2, -4, -3, -1, 0, 1, 3, 4};
extern const int gcnDebrisUnreadY[18] = {-2, -2, 2, 5, 3, 3, 3, 2, 1, -1, -1, -2, -2, -3, -4, -3, -3, -2};

static void __fastcall MissModeCreateDebris(GAME *ptGame, UNIT *hMissile, int eMissile, int nFrames, int nStep)
{
	MISSILECREATE tCreate;
	UNIT *hOwner;
	int nX, nY, nSkill, nLevel, i;

	if (eMissile < 0)
		return;
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	hOwner = SUnitGetOwner(ptGame, hMissile);
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	if (nFrames > 0)
	{
		tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_RANGE;
		tCreate.nRange = nFrames;
	}
	tCreate.hSource = hOwner;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = eMissile;
	if (nStep < 1)
		nStep = 1;
	for (i = 0; i < 18; i += nStep)
	{
		tCreate.nX = nX + sganDebrisX[i];
		tCreate.nY = nY + sganDebrisY[i];
		MissilesCreate(ptGame, &tCreate);
	}
}

int __fastcall MissModeHitSpiderGooLay(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	UNIT *hOwner;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = hOwner;
	tCreate.nX = UnitReadX(hMissile);
	tCreate.nY = UnitReadY(hMissile);
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.eMissile = ptTxt->HitSubMissile[0];
	MissilesCreate(ptGame, &tCreate);
	return 0;
}

int __fastcall MissModeHitSpiderGoo(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	void *ptList, *ptNew;
	int nSkill, nLevel, nFrames;

	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	if (hTarget == NULL)
		return 0;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		return MISSHIT_END;
	nFrames = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[3], nSkill, nLevel);
	if (nFrames < 5)
		nFrames = 5;
	ptList = StatsFindListByState(hTarget, ptSkill->auratargetstate);
	if (ptList == NULL)
	{
		ptNew = StatsAllocList(ptGame->pMemPool, 2, ptGame->nFrame + nFrames, UnitGetType(hOwner), UnitGetId(hOwner));
		if (ptNew == NULL)
			return MISSHIT_END;
		StatsSetListState(ptNew, ptSkill->auratargetstate);
		StatsSetListRemoveCallback(ptNew, SkillsStateRemove);
		StatsUnitLinkList(hTarget, ptNew, TRUE);
		StatsUnitSetActiveStateBit(hTarget, ptSkill->auratargetstate, 1);
	}
	SkillsSetAuraStats(hTarget, ptList, ptSkill, nSkill, nLevel);
	StatsUnitSetActiveStateValue(hTarget, ptSkill->auratargetstate, 1);
	StatsSetListEndFrame(ptList, ptGame->nFrame + nFrames);
	EventAdd(ptGame, hTarget, EVENT_STATEEND, ptGame->nFrame + nFrames, 0, 0);
	return 0;
}

int __fastcall MissModeHitHowl(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nPower, nDistance, nLength;
	short nState;

	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		nState = ptSkill->auratargetstate;
		if (nState < 0 || nState >= sgptDataTables->nNumStates)
			return MISSHIT_END;
		if (!StatsGetState(hTarget, nState))
		{
			nPower = StatsUnitGetValue(hOwner, STATS_LEVEL, 0) + SkillsReadParamTwo(nSkill) + nLevel;
			if (nPower > StatsUnitGetValue(hTarget, STATS_LEVEL, 0))
			{
				nDistance = SkillsReadParamThreeByLevel(nSkill, nLevel);
				nLength = SkillsReadParamFiveByLevel(nSkill, nLevel);
				MonsterScare(ptGame, hOwner, hTarget, nSkill, nDistance, nLength);
			}
		}
	}
	return 0;
}

int __fastcall MissModeHitShout(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	if (hTarget == NULL || !SUnitIsAlly(ptGame, hOwner, hTarget))
		return 0;
	SkillsCryApply(ptGame, hTarget, hOwner, MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile));
	return 0;
}

int __fastcall MissModeHitCurse(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	void *ptList, *ptNew;
	int nSkill, nLevel, nFrames, nEnd;

	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL || hTarget == NULL)
		return MISSHIT_END;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate >= sgptDataTables->nNumStates)
		return MISSHIT_END;
	nFrames = SkillsCalcSkillsFormula(hOwner, ptSkill->auralencalc, nSkill, nLevel);
	if (nFrames < 5)
		nFrames = 5;
	nEnd = ptGame->nFrame + nFrames;
	ptList = StatsFindListByState(hTarget, ptSkill->auratargetstate);
	if (ptList == NULL)
	{
		ptNew = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hOwner), UnitGetId(hOwner));
		if (ptNew == NULL)
			return MISSHIT_END;
		StatsSetListState(ptNew, ptSkill->auratargetstate);
		StatsSetListRemoveCallback(ptNew, SkillsStateRemove);
		StatsUnitLinkList(hTarget, ptNew, TRUE);
		StatsUnitSetActiveStateBit(hTarget, ptSkill->auratargetstate, 1);
	}
	SkillsSetAuraStats(hTarget, ptList, ptSkill, nSkill, nLevel);
	StatsUnitSetActiveStateValue(hTarget, ptSkill->auratargetstate, 1);
	StatsSetListEndFrame(ptList, nEnd);
	EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
	return MISSHIT_END | MISSHIT_DAMAGE;
}

static BOOL __fastcall MissModeFuryAffect(struct SKILLAREA *ptArea, UNIT *hUnit);
static BOOL __fastcall MissModeFistAffect(struct SKILLAREA *ptArea, UNIT *hUnit);

int __fastcall MissModeHitLightningFury(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSAREAARGS tArgs;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	DWORD dwFilter;
	int nSkill, nLevel, nX, nY, nRadius, nMaxHits;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	nRadius = ptTxt->sHitPar[0];
	if (nRadius <= 0)
	{
		nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->aurarangecalc, nSkill, nLevel);
		if (nRadius < 1)
			nRadius = 1;
	}
	nMaxHits = ptTxt->sHitPar[1];
	if (nMaxHits <= 0)
	{
		nMaxHits = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[0], nSkill, nLevel);
		if (nMaxHits < 1)
			nMaxHits = 1;
	}
	dwFilter = ptSkill->aurafilter;
	if (dwFilter == 0)
		dwFilter = 42883;
	tArgs.hOwner = hOwner;
	tArgs.hMissile = hMissile;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.nMaxHits = nMaxHits;
	tArgs.eMissile = ptTxt->HitSubMissile[0];
#line 3773
	SkillsForArea(ptGame, hOwner, nX, nY, nRadius, dwFilter, MissModeFuryAffect, &tArgs, TRUE, D2_THIS_FILE, __LINE__);
	return MISSHIT_END | MISSHIT_DAMAGE;
}

static BOOL __fastcall MissModeFuryAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	MISSILECREATE tCreate;
	MISSAREAARGS *ptArgs;

	ptArgs = (MISSAREAARGS *)ptArea->pArg;
	if (ptArea->nHits >= ptArgs->nMaxHits)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS;
	tCreate.hSource = ptArgs->hOwner;
	tCreate.hSpawnLocation = ptArgs->hMissile;
	tCreate.nSkill = ptArgs->nSkill;
	tCreate.nLevel = ptArgs->nLevel;
	tCreate.eMissile = ptArgs->eMissile;
	tCreate.nDX = UnitReadX(hUnit);
	tCreate.nDY = UnitReadY(hUnit);
	MissilesCreate(ptArea->ptGame, &tCreate);
	return TRUE;
}

int __fastcall MissModeHitBattleCry(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	SKILLSTATE tState;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	void *ptList;
	DWORD dwFilter;
	int nSkill, nLevel;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL || hTarget == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	if (ptSkill->auratargetstate < 0 || ptSkill->auratargetstate > sgptDataTables->nNumStates)
		return MISSHIT_END;
	dwFilter = ptSkill->aurafilter;
	if (dwFilter)
		dwFilter = 42883;
	if (!SkillsTestTarget(hOwner, hTarget, dwFilter))
		return MISSHIT_END;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hOwner;
	tState.hTarget = hTarget;
	tState.nSkill = nSkill;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcSkillsFormula(hOwner, ptSkill->auralencalc, nSkill, nLevel);
	tState.dwState = ptSkill->auratargetstate;
	tState.pfnRemove = NULL;
	ptList = SkillsSetState(&tState);
	if (ptList != NULL)
		SkillsSetAuraStats(hTarget, ptList, ptSkill, nSkill, nLevel);
	return 0;
}

static __inline void MissModeStrike(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	int nChange, nDefense;

	MissModeApplyDamage(ptGame, hMissile, hTarget, ptDamage);
	if (UnitGetType(hTarget) != UNIT_MONSTER || MonsterGetHirelingKind(hTarget))
		return;
	nChange = StatsUnitGetValue(hMissile, STATS_ITEM_DAMAGETARGETAC, 0);
	if (nChange)
	{
		nDefense = StatsUnitGetValue(hTarget, STATS_ARMORCLASS, 0) + nChange;
		if (nDefense < 0)
			nDefense = 0;
		StatsUnitSetValue(hTarget, STATS_ARMORCLASS, nDefense, 0);
	}
}

int __fastcall MissModeHitFistOfTheHeavens(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	MISSAREAARGS tArgs;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	DWORD dwFilter;
	int nSkill, nLevel, nX, nY, nRadius, nMaxHits;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	hTarget = SUnitFind(ptGame, MissileGetScratchFirst(hMissile), MissileGetScratchSecond(hMissile));
	if (hTarget == NULL)
		return 0;
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	nRadius = ptTxt->sHitPar[0];
	if (nRadius <= 0)
	{
		nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->aurarangecalc, nSkill, nLevel);
		if (nRadius < 1)
			nRadius = 1;
	}
	nMaxHits = ptTxt->sHitPar[1];
	if (nMaxHits <= 0)
	{
		nMaxHits = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[3], nSkill, nLevel);
		if (nMaxHits < 1)
			nMaxHits = 1;
	}
	MissModeSetDamage(ptGame, hOwner, hMissile, hTarget, &tDamage);
	MissModeStrike(ptGame, hMissile, hTarget, &tDamage);
	dwFilter = ptSkill->aurafilter;
	if (dwFilter == 0)
		dwFilter = 42627;
	tArgs.hOwner = hOwner;
	tArgs.hMissile = hMissile;
	tArgs.nSkill = nSkill;
	tArgs.nLevel = nLevel;
	tArgs.eMissile = ptTxt->HitSubMissile[0];
	tArgs.nMaxHits = nMaxHits;
#line 3935
	SkillsForArea(ptGame, hOwner, nX, nY, nRadius, dwFilter, MissModeFistAffect, &tArgs, FALSE, D2_THIS_FILE, __LINE__);
	return MISSHIT_END;
}

static BOOL __fastcall MissModeFistAffect(struct SKILLAREA *ptArea, UNIT *hUnit)
{
	MISSILECREATE tCreate;
	MISSAREAARGS *ptArgs;

	ptArgs = (MISSAREAARGS *)ptArea->pArg;
	if (ptArgs->nMaxHits > 0 && ptArea->nHits >= ptArgs->nMaxHits)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS;
	tCreate.hSource = ptArgs->hOwner;
	tCreate.hSpawnLocation = ptArgs->hMissile;
	tCreate.nSkill = ptArgs->nSkill;
	tCreate.nLevel = ptArgs->nLevel;
	tCreate.eMissile = ptArgs->eMissile;
	tCreate.nDX = UnitReadX(hUnit);
	tCreate.nDY = UnitReadY(hUnit);
	MissilesCreate(ptArea->ptGame, &tCreate);
	return TRUE;
}

static const int sganEightX[8] = {0, 2, 2, 2, 0, -2, -2, -2};
static const int sganEightY[8] = {2, 2, 0, -2, -2, -2, 0, 2};

BOOL __fastcall MissModeCreateEight(GAME *ptGame, UNIT *hOwner, UNIT *hSpawn, int eMissile, int nSkill, int nLevel, int nStep)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	int i;

	ptTxt = MissilesGetRec(eMissile);
	if (ptTxt == NULL)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL | MISSFLAG_VELOCITY | MISSFLAG_SUBLOOP | MISSFLAG_VELOCITY256;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hSpawn;
	tCreate.eMissile = eMissile;
	tCreate.nX = UnitReadX(hSpawn);
	tCreate.nY = UnitReadY(hSpawn);
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.nSubLoops = nLevel - 1;
	tCreate.nVelocity = ptTxt->Param[0] << 7;
	for (i = 0; i < 8; i += nStep)
	{
		tCreate.nDX = sganEightX[i];
		tCreate.nDY = sganEightY[i];
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

int __fastcall MissModeHitEight(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	UNIT *hOwner;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	if (hTarget == NULL)
		hTarget = hMissile;
	MissModeCreateEight(ptGame, hOwner, hTarget, ptTxt->HitSubMissile[0], MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), ptTxt->sHitPar[0] < 1 ? 1 : ptTxt->sHitPar[0]);
	return MISSHIT_END | MISSHIT_DAMAGE;
}

int __fastcall MissModeHitGrimWardStart(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nFrames;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	nFrames = ptTxt->sHitPar[0];
	if (nFrames <= 0)
	{
		nFrames = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[0], nSkill, nLevel);
		if (nFrames < 5)
			nFrames = 5;
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_RANGE;
	tCreate.hSource = hOwner;
	tCreate.eMissile = ptTxt->HitSubMissile[0];
	tCreate.nRange = nFrames;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.nX = UnitReadX(hMissile);
	tCreate.nY = UnitReadY(hMissile);
	MissilesCreate(ptGame, &tCreate);
	return MISSHIT_END;
}

int __fastcall MissModeHitNothing(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	return MISSHIT_END;
}

int __fastcall MissModeHitGrimWardScare(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	SKILLSTXT *ptSkill;
	UNIT *hWard;
	int nSkill, nLevel, nRange, nDistance, nLength;

	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	if (SUnitGetOwner(ptGame, hMissile) == NULL || UnitGetType(hTarget) != UNIT_MONSTER)
		return MISSHIT_END;
	hWard = SUnitFind(ptGame, UNIT_MISSILE, MissileGetScratchFirst(hMissile));
	if (hWard == NULL)
		return MISSHIT_END;
	nRange = SkillsReadParamOneByLevel(nSkill, nLevel);
	if (PathDistanceSquared(UnitReadX(hWard), UnitReadY(hWard), UnitReadX(hTarget), UnitReadY(hTarget)) < nRange * nRange)
	{
		nDistance = SkillsReadParamFive(nSkill);
		nLength = SkillsReadParamSix(nSkill);
		MonsterScare(ptGame, hWard, hTarget, nSkill, nDistance, nLength);
	}
	return MISSHIT_END;
}

static const int sganOrbEndX[64] = {30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29};
static const int sganOrbEndY[64] = {0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2};

int __fastcall MissModeHitFrozenOrb(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	UNIT *hOwner, *hMade;
	int nStep, i;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	if (MissileGetRangeLeft(hMissile))
		return MISSHIT_DAMAGE;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETREL;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hMissile;
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.eMissile = ptTxt->HitSubMissile[0];
	nStep = ptTxt->sHitPar[0] < 1 ? 1 : ptTxt->sHitPar[0];
	for (i = 0; i < 64; i += nStep)
	{
		tCreate.nDX = sganOrbEndX[i];
		tCreate.nDY = sganOrbEndY[i];
		hMade = MissilesCreate(ptGame, &tCreate);
		if (hMade != NULL)
		{
			MissileSetScratchFirst(hMade, sganOrbEndX[i]);
			MissileSetScratchSecond(hMade, sganOrbEndY[i]);
		}
	}
	return MISSHIT_END | MISSHIT_DAMAGE;
}

static const int sganBurstX[64] = {30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29};
static const int sganBurstY[64] = {0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2};

int __fastcall MissModeHitBurst(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	UNIT *hOwner, *hMade;
	int nStep, i;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETREL;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hMissile;
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.eMissile = ptTxt->HitSubMissile[0];
	nStep = ptTxt->sHitPar[0] < 1 ? 1 : ptTxt->sHitPar[0];
	for (i = 0; i < 64; i += nStep)
	{
		tCreate.nDX = sganBurstX[i];
		tCreate.nDY = sganBurstY[i];
		hMade = MissilesCreate(ptGame, &tCreate);
		if (hMade != NULL)
		{
			MissileSetScratchFirst(hMade, sganBurstX[i]);
			MissileSetScratchSecond(hMade, sganBurstY[i]);
		}
	}
	return MISSHIT_END | MISSHIT_DAMAGE;
}

int __fastcall MissModeHitFirehead(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	UNIT *hOwner;
	int nDamage, nMax, nLife;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL || hTarget == NULL)
		return MISSHIT_END;
	memset(&tDamage, 0, sizeof(tDamage));
	nDamage = MissModeRollElement(ptGame, hMissile, hTarget, &tDamage);
	if (nDamage < 0)
		nDamage = 0;
	nMax = StatsUnitCalcMaxHp(hOwner);
	nLife = StatsUnitGetValue(hOwner, STATS_HITPOINTS, 0);
	nLife += nDamage;
	if (nLife >= nMax)
		nLife = nMax;
	StatsUnitSetValue(hOwner, STATS_HITPOINTS, nLife, 0);
	return ptTxt->CollideKill ? MISSHIT_END | MISSHIT_DAMAGE : MISSHIT_DAMAGE;
}

int __fastcall MissModeHitCairnStones(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || hTarget != NULL)
		return 0;
	if (!MissileGetScratchFirst(hMissile))
		MissModeOpenPortal(ptGame, hMissile, ptTxt->Param[3]);
	return 0;
}

int __fastcall MissModeHitTowerChestSpawner(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	GAMEROOM *hRoom;

	if (hTarget == NULL)
	{
		hRoom = UnitGetPathRoom(hMissile);
		if (hRoom != NULL)
			DungeonRoomSetHold(hRoom, TRUE);
	}
	return 0;
}

int __fastcall MissModeHitOrbMist(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	OBJECTSTXT *ptObject;
	GAMEROOM *hRoom;
	UNIT *hObject;

	if (hTarget != NULL)
		return 0;
	hObject = SUnitFind(ptGame, UNIT_OBJECT, MissileGetScratchFirst(hMissile));
	if (hObject == NULL)
		return 0;
	hRoom = UnitGetPathRoom(hObject);
	if (hRoom != NULL)
		DungeonRoomSetHold(hRoom, TRUE);
	if (UnitGetMode(hObject) == OBJMODE_NEUTRAL)
	{
		UnitSetMode(hObject, 1);
		ptObject = ObjTblsGetObject(UnitGetClass(hObject));
		if (ptObject != NULL)
			EventAdd(ptGame, hObject, EVENT_MODEEND, ptGame->nFrame + ((DWORD)ptObject->FrameCnt[1] >> 8), 0, 0);
	}
	return MISSHIT_END;
}

int __fastcall MissModeHitCatapultLand(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	UNIT *hMade;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	if (hTarget != NULL)
		return 0;
	hMade = SkillsCreateMissileAt(ptGame, SUnitGetOwner(ptGame, hMissile), MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), ptTxt->HitSubMissile[0], UnitReadX(hMissile), UnitReadY(hMissile));
	if (hMade != NULL)
		MissileSetScratchFirst(hMade, MissileGetScratchFirst(hMissile));
	return MISSHIT_END;
}

int __fastcall MissModeHitPassThrough(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	return hTarget != NULL ? MISSHIT_DAMAGE : 0;
}

void __fastcall MissModeModifyRange(UNIT *hMissile, DWORD dwArg)
{
	void *ptPath;
	int nTotal, nRange;

	if (hMissile == NULL)
		return;
	nTotal = MissileGetRange(hMissile);
	nRange = nTotal > 255 ? 255 : nTotal;
	ptPath = hMissile->ptPath;
	SeedSet(&hMissile->tSeed, PathGetTargetX(ptPath));
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nRange);
	PathCompute(ptPath, hMissile, 0);
}

int __fastcall MissModeHitStar(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nCount;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL;
	tCreate.nX = UnitReadX(hMissile);
	tCreate.nY = UnitReadY(hMissile);
	tCreate.hSource = hOwner;
	tCreate.eMissile = ptTxt->HitSubMissile[0];
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.pfnModify = MissModeModifyRange;
	nCount = ptTxt->sHitPar[0] + (MissileGetLevel(hMissile) - 1) * ptTxt->sHitPar[1];
	if (nCount <= 0)
	{
		nSkill = MissileGetIndexedByte(hMissile);
		nLevel = MissileGetLevel(hMissile);
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			return MISSHIT_END;
		nCount = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[3], nSkill, nLevel);
		if (nCount < 1)
			nCount = 1;
	}
	SkillsMissileArray(ptGame, nCount, &tCreate);
	return MISSHIT_END;
}

int __fastcall MissModeHitSpawnMonster(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MonsterSpawnAtMissile(ptGame, UnitGetPathRoom(hMissile), UnitReadX(hMissile), UnitReadY(hMissile));
	return MISSHIT_END;
}

int __fastcall MissModeHitVolley(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nCount;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	nLevel = MissileGetLevel(hMissile);
	nCount = ptTxt->sHitPar[0] + (nLevel - 1) * ptTxt->sHitPar[1];
	if (nCount <= 0)
	{
		nSkill = MissileGetIndexedByte(hMissile);
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			return MISSHIT_END;
		nCount = SkillsCalcSkillsFormula(hOwner, ptSkill->calc[3], nSkill, nLevel);
		if (nCount < 1)
			nCount = 1;
	}
	SkillsMissileVolley(ptGame, hMissile, SUnitGetOwner(ptGame, hMissile), ptTxt->HitSubMissile[0], nCount, nCount / 4, MissileGetIndexedByte(hMissile), nLevel);
	return MISSHIT_END;
}

int __fastcall MissModeHitHealRandom(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	int nSkill, nLevel, nMin, nMax, nHeal, nLife;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	if (hTarget == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return MISSHIT_END;
	nMin = SkillsCalcValueA(SUnitGetOwner(ptGame, hMissile), nSkill, nLevel, TRUE);
	nMax = SkillsCalcValueB(SUnitGetOwner(ptGame, hMissile), nSkill, nLevel, TRUE);
	nHeal = SeedRoll(&hMissile->tSeed, nMax - nMin) + nMin;
	nLife = StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0);
	nMax = StatsUnitCalcMaxHp(hTarget);
	if (nLife != nMax && ptTxt->ProgOverlay > 0)
		UnitAddAnimOverlay(hTarget, ptTxt->ProgOverlay, 0);
	nLife += nHeal;
	if (nLife >= nMax)
		nLife = nMax;
	StatsUnitSetValue(hTarget, STATS_HITPOINTS, nLife, 0);
	return ptTxt->CollideKill != 0;
}

int __fastcall MissModeHitFixedStar(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0 || ptTxt->sHitPar[0] <= 0)
		return MISSHIT_END;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL;
	tCreate.nX = UnitReadX(hMissile);
	tCreate.nY = UnitReadY(hMissile);
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
	tCreate.eMissile = ptTxt->HitSubMissile[0];
	tCreate.nLevel = MissileGetLevel(hMissile);
	if (ptTxt->sHitPar[1])
		tCreate.pfnModify = MissModeModifyRange;
	SkillsMissileArray(ptGame, ptTxt->sHitPar[0], &tCreate);
	return MISSHIT_END;
}

int __fastcall MissModeHitMeteorBall(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	BOOL fBurst;
	int nSkill, nLevel, nX, nY, nRadius, nResult, nStep;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	fBurst = TRUE;
	if (hTarget != NULL)
		fBurst = UnitGetType(hTarget) == UNIT_MONSTER && MissModeReadSizeFlag(UnitGetClass(hTarget), MONSTATS2TXT_FLAG_large);
	if (fBurst)
	{
		nX = UnitReadX(hMissile);
		nY = UnitReadY(hMissile);
		nResult = MISSHIT_END;
		memset(&tDamage, 0, sizeof(tDamage));
		MissModeSetDamage(ptGame, hOwner, hMissile, hTarget, &tDamage);
		nRadius = ptTxt->sHitPar[0];
		if (nRadius <= 0)
		{
			nSkill = MissileGetIndexedByte(hMissile);
			nLevel = MissileGetLevel(hMissile);
			ptSkill = SkillsGetRec(nSkill);
			if (ptSkill == NULL)
				return MISSHIT_END;
			nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->aurarangecalc, nSkill, nLevel);
			if (nRadius < 1)
				nRadius = 1;
		}
		tDamage.dwFlags0 |= ptTxt->HitFlags;
		tDamage.wFlags |= ptTxt->ResultFlags;
		if (!SkillsAreaDamage(ptGame, hOwner, nX, nY, nRadius, &tDamage, 0))
			nResult = MISSHIT_END | MISSHIT_DAMAGE;
		nStep = ptTxt->sHitPar[1];
		if (nStep < 1)
			nStep = 1;
		MissModeCreateDebris(ptGame, hMissile, ptTxt->HitSubMissile[0], nRadius, nStep);
		return nResult;
	}
	return MISSHIT_DAMAGE;
}

int __fastcall MissModeHitGoOn(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	int nX, nY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt != NULL && ptTxt->HitSubMissile[0] >= 0)
	{
		nX = UnitReadX(hMissile);
		nY = UnitReadY(hMissile);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
		tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nSkill = MissileGetIndexedByte(hMissile);
		tCreate.nLevel = MissileGetLevel(hMissile);
		tCreate.eMissile = ptTxt->HitSubMissile[0];
		tCreate.nDX = PathGetTargetX(hMissile->ptPath);
		tCreate.nDY = PathGetTargetY(hMissile->ptPath);
		MissilesCreate(ptGame, &tCreate);
	}
	return MISSHIT_END;
}

int __fastcall MissModeHitEarlyOnly(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	int nUsed, nRange;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	if (hTarget != NULL)
	{
		nUsed = MissileCalcRangeUsed(hMissile);
		nRange = MissileGetRange(hMissile);
		if (nUsed < nRange - ptTxt->sHitPar[0])
			return MISSHIT_DAMAGE;
	}
	return 0;
}

int __fastcall MissModeHitMakeThree(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.hSpawnLocation = hMissile;
	tCreate.eMissile = ptTxt->HitSubMissile[0];
	MissilesCreate(ptGame, &tCreate);
	if (ptTxt->HitSubMissile[1] >= 0)
	{
		tCreate.eMissile = ptTxt->HitSubMissile[1];
		MissilesCreate(ptGame, &tCreate);
	}
	if (ptTxt->HitSubMissile[2] >= 0)
	{
		tCreate.eMissile = ptTxt->HitSubMissile[2];
		MissilesCreate(ptGame, &tCreate);
	}
	return MISSHIT_END;
}

static const int sganFarEightX[8] = {16, 16, 0, -16, -16, -16, 0, 16};
static const int sganFarEightY[8] = {0, 16, 16, 16, 0, -16, -16, -16};
extern const int gnFarEight = sizeof(sganFarEightX) / sizeof(sganFarEightX[0]);

int __fastcall MissModeHitFarEight(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	UNIT *hOwner, *hMade;
	int nStep, i;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETREL;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hMissile;
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	nStep = ptTxt->sHitPar[0] < 1 ? 1 : ptTxt->sHitPar[0];
	for (i = 0; i < 8; i += nStep)
	{
		tCreate.nDX = sganFarEightX[i];
		tCreate.nDY = sganFarEightY[i];
		hMade = MissilesCreate(ptGame, &tCreate);
		if (hMade != NULL)
		{
			MissileSetScratchFirst(hMade, sganFarEightX[i]);
			MissileSetScratchSecond(hMade, sganFarEightY[i]);
		}
	}
	return MISSHIT_END;
}

int __fastcall MissModeHitRabies(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	int nSkill, nLevel, nFrames;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL || hTarget == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	nFrames = MissileGetScratchFirst(hMissile) - ptGame->nFrame;
	if (nFrames < 10)
		return MISSHIT_END;
	if (nFrames > SkillsCalcELenByLevel(hOwner, nSkill, nLevel, TRUE))
		return MISSHIT_END;
	SkillsDruidInfect(ptGame, hOwner, hTarget, nFrames, nSkill, nLevel);
	return MISSHIT_DAMAGE;
}

int __fastcall MissModeHitBaalMinions(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	void *ptSkill;
	int nClass;

	if (hTarget != NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	ptSkill = SkillsFindByKeyAnyItem(hOwner, MissileGetIndexedByte(hMissile));
	if (ptSkill != NULL)
	{
		nClass = SkillsGetNodeScratchC(ptSkill);
		MonsterSpawnClass(ptGame, UnitGetPathRoom(hMissile), nClass, UnitReadX(hMissile), UnitReadY(hMissile), 1);
	}
	return MISSHIT_END;
}

int __fastcall MissModeHitDrainMana(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	int nMana, nPercent, nLoss;

	if (hTarget == NULL || UnitGetType(hTarget) != UNIT_PLAYER)
		return MISSHIT_DAMAGE;
	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->sHitPar[0] <= 0)
		return MISSHIT_END;
	nMana = StatsUnitGetValue(hTarget, STATS_MANA, 0);
	if (nMana <= 0)
		return MISSHIT_END;
	nPercent = D2Min(D2Max(ptTxt->sHitPar[0], 1), 100);
	nLoss = UnitCalcPercent(nMana, nPercent, 100);
	nLoss = D2Min(D2Max(nLoss, 1), nMana);
	StatsUnitSetValue(hTarget, STATS_MANA, nMana - nLoss, 0);
	return MISSHIT_DAMAGE;
}

int __fastcall MissModeHitExplodeAndLeave(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nSkill, nLevel, nX, nY, nRadius;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	MissModeSetDamage(ptGame, hOwner, hMissile, NULL, &tDamage);
	nRadius = ptTxt->sHitPar[0];
	if (nRadius <= 0)
	{
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			return MISSHIT_END;
		nRadius = SkillsCalcSkillsFormula(hOwner, ptSkill->aurarangecalc, nSkill, nLevel);
		if (nRadius < 1)
			nRadius = 1;
	}
	tDamage.dwFlags0 |= ptTxt->HitFlags;
	tDamage.wFlags |= ptTxt->ResultFlags;
	SkillsAreaDamage(ptGame, hOwner, nX, nY, nRadius, &tDamage, 0);
	if (ptTxt->HitSubMissile[0] >= 0)
		SkillsCreateMissileAt(ptGame, hOwner, nSkill, nLevel, ptTxt->HitSubMissile[0], nX, nY);
	return MISSHIT_END;
}

int __fastcall MissModeHitRandomPlace(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptTxt;
	UNIT *hOwner;
	int nRadius, nX, nY, nDX, nDY;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	SeedSet(&hMissile->tSeed, UnitReadX(hMissile));
	nRadius = ptTxt->sHitPar[0] < 1 ? 1 : ptTxt->sHitPar[0];
	nX = UnitReadX(hMissile);
	nY = UnitReadY(hMissile);
	nDX = SeedRoll(&hMissile->tSeed, nRadius * 2 + 1) - nRadius + nX;
	nDY = SeedRoll(&hMissile->tSeed, nRadius * 2 + 1) - nRadius + nY;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hMissile;
	tCreate.nSkill = MissileGetIndexedByte(hMissile);
	tCreate.nLevel = MissileGetLevel(hMissile);
	tCreate.eMissile = ptTxt->HitSubMissile[0];
	tCreate.nDX = nDX;
	tCreate.nDY = nDY;
	MissilesCreate(ptGame, &tCreate);
	return MISSHIT_END;
}

int __fastcall MissModeHitTwoRings(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	UNIT *hOwner;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || ptTxt->HitSubMissile[0] < 0)
		return MISSHIT_END;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return MISSHIT_END;
	MissModeCreateRing(ptGame, hOwner, hMissile, ptTxt->HitSubMissile[0], MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), ptTxt->sHitPar[0] < 1 ? 1 : ptTxt->sHitPar[0], 2, 0);
	return MISSHIT_END;
}

int __fastcall MissModeHitCallSkill(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	int nSkill, nLevel;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return MISSHIT_END;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	if (nSkill <= 0 || nLevel <= 0)
		return MISSHIT_END;
	if (SUnitGetOwner(ptGame, hMissile) == NULL)
		return MISSHIT_END;
	if (hTarget != NULL)
		UnitSetTarget(hMissile, hTarget);
	SkillsCallDoFunction(ptGame, hMissile, ptTxt->sHitPar[0], nSkill, nLevel);
	return MISSHIT_END;
}

void __fastcall MissModeDamageConvert(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;
	int nPercent, nDamage;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	nPercent = MissileCalcMissFormula(hMissile, SUnitGetOwner(ptGame, hMissile), ptTxt->DmgCalc1, -1, -1);
	if (nPercent <= 0)
		return;
	if (nPercent >= 100)
		nPercent = 100;
	nDamage = UnitCalcPercent(ptDamage->nPhysicalDamage, nPercent, 100);
	if (nDamage >= ptDamage->nPhysicalDamage)
		nDamage = ptDamage->nPhysicalDamage;
	ptDamage->nPhysicalDamage -= nDamage;
	MissModeAddElement(ptGame, hMissile, hTarget, ptDamage, nDamage);
}

void __fastcall MissModeDamageConvertAll(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;
	int nPercent, nDamage;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	nPercent = MissileCalcMissFormula(hMissile, SUnitGetOwner(ptGame, hMissile), ptTxt->DmgCalc1, -1, -1);
	if (nPercent <= 0)
		return;
	if (nPercent >= 100)
		nPercent = 100;
	nDamage = UnitCalcPercent(ptDamage->nPhysicalDamage, nPercent, 100);
	if (nDamage >= ptDamage->nPhysicalDamage)
		nDamage = ptDamage->nPhysicalDamage;
	nDamage += MissModeRollElement(ptGame, hMissile, hTarget, ptDamage);
	MissModeClearDamage(ptGame, hMissile, ptDamage);
	MissModeAddElement(ptGame, hMissile, hTarget, ptDamage, nDamage);
}

void __fastcall MissModeDamageIceArrow(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;
	int nLength;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	nLength = StatsUnitGetValue(hMissile, STATS_COLDLENGTH, 0);
	ptDamage->nFreezeLength = UnitCalcPercent(nLength, ptTxt->dParam[0] < 0 ? 0 : ptTxt->dParam[0], 100);
	ptDamage->nColdLength = 0;
}

void __fastcall MissModeDamageRogue(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	if ((int)(SeedStep(&hMissile->tSeed) & 127) < ptTxt->dParam[0])
		ptDamage->wFlags |= 16384;
}

void __fastcall MissModeDamageColdToFreeze(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	ptDamage->nFreezeLength = ptDamage->nColdLength;
	ptDamage->nColdLength = 0;
}

void __fastcall MissModeDamageColdAndFreeze(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	ptDamage->nFreezeLength = ptDamage->nColdLength;
}

void __fastcall MissModeDamageBlessedHammer(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;
	int nDamage, nBonus;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	nDamage = MissModeRollElement(ptGame, hMissile, hTarget, ptDamage);
	if (ptTxt->dParam[0] > 0 && MonsterRegionUnitIsUndead(hTarget))
	{
		nBonus = UnitCalcPercent(nDamage, ptTxt->dParam[0], 100);
		MissModeAddElement(ptGame, hMissile, hTarget, ptDamage, nBonus);
	}
	if (ptTxt->dParam[1] > 0 && MonsterRegionUnitIsDemon(hTarget))
	{
		nBonus = UnitCalcPercent(nDamage, ptTxt->dParam[1], 100);
		MissModeAddElement(ptGame, hMissile, hTarget, ptDamage, nBonus);
	}
}

void __fastcall MissModeDamageWarcry(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	UNIT *hOwner;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner != NULL && !UnitReadFlag0(hOwner, UNITFLAG0_200) && hTarget != NULL)
		hTarget->dwFlags0 |= 131072;
}

void __fastcall MissModeDamageStunByLevel(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;
	int nSkill, nLevel, nLength;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	nSkill = MissileGetIndexedByte(hMissile);
	nLevel = MissileGetLevel(hMissile);
	nLength = ptTxt->dParam[0];
	if (nLength <= 0)
		nLength = SkillsReadParamOneByLevel(nSkill, nLevel);
	ptDamage->nStunLength = nLength;
	ptDamage->dwHitClass = 96;
}

void __fastcall MissModeDamageOverlay(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || hTarget == NULL)
		return;
	if (ptTxt->ProgOverlay > 0)
		UnitAddAnimOverlay(hTarget, ptTxt->ProgOverlay, 0);
}

void __fastcall MissModeDamageStunBySkill(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;
	SKILLSTXT *ptSkill;
	int nSkill, nLength;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	nSkill = MissileGetIndexedByte(hMissile);
	nLength = ptTxt->dParam[0];
	if (nLength <= 0)
	{
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill == NULL)
			nLength = 0;
		else
			nLength = ptSkill->Param[1];
	}
	ptDamage->nStunLength = nLength;
	ptDamage->dwHitClass = 96;
}

void __fastcall MissModeDamageRabies(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	UNIT *hOwner;
	int nSkill, nLevel, nFrames;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL || hTarget == NULL)
	{
		ptDamage->nPoisonDamage = 0;
		ptDamage->nPoisonLength = 0;
		return;
	}
	{
		nSkill = MissileGetIndexedByte(hMissile);
		nLevel = MissileGetLevel(hMissile);
		nFrames = MissileGetScratchFirst(hMissile) - ptGame->nFrame;
		if (nFrames >= 10 && nFrames <= SkillsCalcELenByLevel(hOwner, nSkill, nLevel, TRUE))
		{
			ptDamage->nPoisonLength = nFrames;
			return;
		}
	}
	ptDamage->nPoisonDamage = 0;
	ptDamage->nPoisonLength = 0;
}

void __fastcall MissModeDamageByOwner(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	UNIT *hOwner;

	if (UnitGetType(hTarget) != UNIT_MONSTER)
		return;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner != NULL)
		ptDamage->nPhysicalDamage += StatsUnitGetValue(hOwner, STATS_DAMAGEPERCENT, 0) * ptDamage->nPhysicalDamage / 100;
	MissModeDamageBlessedHammer(ptGame, hMissile, hTarget, ptDamage);
}

void __fastcall MissModeDamageKnockback(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;
	int nChance;

	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL || hTarget == NULL)
		return;
	if (UnitGetType(hTarget) == UNIT_PLAYER)
	{
		if (ptTxt->dParam[0] < 1)
			return;
	}
	else if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		if (ptTxt->dParam[0] < 1)
		{
			if (!MissModeReadSizeFlag(UnitGetClass(hTarget), MONSTATS2TXT_FLAG_small))
				return;
		}
		else if (ptTxt->dParam[0] == 1)
		{
			if (MissModeReadSizeFlag(UnitGetClass(hTarget), MONSTATS2TXT_FLAG_small))
			{
				nChance = ptTxt->dParam[1] * 2;
				goto LRoll;
			}
			if (MissModeReadSizeFlag(UnitGetClass(hTarget), MONSTATS2TXT_FLAG_large))
				return;
		}
		else if (ptTxt->dParam[0] > 1)
		{
			if (MissModeReadSizeFlag(UnitGetClass(hTarget), MONSTATS2TXT_FLAG_small))
			{
				nChance = ptTxt->dParam[1] * 3;
				goto LRoll;
			}
			if (!MissModeReadSizeFlag(UnitGetClass(hTarget), MONSTATS2TXT_FLAG_large))
			{
				nChance = ptTxt->dParam[1] * 2;
				goto LRoll;
			}
		}
		else
			return;
	}
	else
		return;
	nChance = ptTxt->dParam[1];
LRoll:
	if (nChance > 0 && SeedRoll(MissModeGetSeed(hMissile), 100) < nChance)
		ptDamage->wFlags |= 8;
}

void __fastcall MissModeApplyDamage(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MISSILESTXT *ptTxt;
	UNIT *hOwner;
	DWORD dwBlock;

	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner == NULL)
		return;
	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	ptDamage->wFlags |= 1;
	if (!StatsGetState(hTarget, STATE_UNINTERRUPTABLE))
	{
		if (ptTxt->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_GetHit])
			ptDamage->wFlags |= 4;
		else if (ptTxt->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_SoftHit])
			ptDamage->wFlags |= 16384;
		if (ptTxt->KnockBack > 0 && SeedRoll(&hMissile->tSeed, 100) < ptTxt->KnockBack)
			ptDamage->wFlags |= 8;
	}
	dwBlock = SUnitDmgBlock(ptGame, hOwner, hTarget, TRUE, ptDamage->nPhysicalDamage != 0);
	if ((dwBlock & 31) && !(ptTxt->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_GetHit]) && !ptTxt->KnockBack)
	{
		ptDamage->wFlags = (ptDamage->wFlags & ~1) | 16384;
		dwBlock &= ~31;
	}
	if (dwBlock & 8)
		ptDamage->wFlags |= 512;
	if (dwBlock & 2)
		ptDamage->wFlags |= 256;
	if (dwBlock & 17)
		ptDamage->wFlags |= 16;
	if (dwBlock)
		ptDamage->wFlags &= ~1;
	ptDamage->dwHitClass = (ptDamage->dwHitClass & 240) | MissileGetHitClass(hMissile);
	if (ptDamage->dwHitClass & 240)
		ptDamage->bFixedHitClass = 1;
	MonsterModeCriticalHit(hOwner, hTarget, ptDamage);
	if (MissileGetFlags(hMissile) & 1)
		ptDamage->dwFlags0 |= 32;
	if (MissileGetFlags(hMissile) & 2)
		ptDamage->dwFlags0 |= 128;
	ptDamage->nStat327 = StatsUnitGetValue(hMissile, STATS_DAMAGE_FRAMERATE, 0);
	if (ptDamage->wFlags & 1)
		SUnitDmgApply(ptGame, hOwner, hTarget, TRUE, ptDamage);
	SUnitDmgReact(ptGame, hOwner, hTarget, ptDamage);
}

/* STAND-IN: dead function: no caller in 1.10 (the only live function with its table of hits, MissModeCollide, frees no unit), dropped by the link; 1.14d still has it here (005ad9d0) */
void __fastcall MissModeFree(GAME *ptGame, UNIT *hMissile, BOOL fHit)
{
	MISSILESTXT *ptTxt;
	int nClass;

	nClass = UnitGetClass(hMissile);
	if (fHit)
	{
		ptTxt = MissilesGetRec(nClass);
		if ((short)ptTxt->pSrvHitFunc > 0 && (short)ptTxt->pSrvHitFunc < sgnMissileHits)
			sgapfnMissileHit[(short)ptTxt->pSrvHitFunc](ptGame, hMissile, NULL);
	}
	SUnitFree(ptGame, hMissile);
}

static void __fastcall MissModeRadamentAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);
static void __fastcall MissModeRadamentLastAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);

int __fastcall MissModeModeRadamentDeath(GAME *ptGame, UNIT *hMissile)
{
	int nFrame;

	nFrame = MissileGetRangeLeft(hMissile);
	if (nFrame > 1 && nFrame < 25)
		SkillsAreaEffectAt(ptGame, 12290, UnitReadX(hMissile), UnitReadY(hMissile), hMissile, SKILL_REDEMPTION, 1, MissModeRadamentAffect);
	else if (nFrame == 1)
		SkillsAreaEffectAt(ptGame, 12290, UnitReadX(hMissile), UnitReadY(hMissile), hMissile, SKILL_REDEMPTION, 1, MissModeRadamentLastAffect);
	return MissModeModeDefault(ptGame, hMissile);
}

static void __fastcall MissModeRadamentAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	SkillsPalRedeem(ptGame, hUnit, hTarget, SKILL_REDEMPTION, nLevel, FALSE);
}

static void __fastcall MissModeRadamentLastAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	SkillsPalRedeem(ptGame, hUnit, hTarget, SKILL_REDEMPTION, nLevel, TRUE);
}

static __inline void MissModeCallTyrael(GAME *ptGame, UNIT *hMissile)
{
	GAMEROOM *hRoom;

	MissileSetScratchFirst(hMissile, 1);
	hRoom = UnitGetPathRoom(hMissile);
	if (QuestsTestQuest(ptGame, 36))
		A5Q6SpawnMinion(ptGame, hRoom, hMissile);
	DungeonRoomSetHold(hRoom, TRUE);
}

int __fastcall MissModeModeTyraelPortal(GAME *ptGame, UNIT *hMissile)
{
	int nFrame;

	nFrame = MissileGetRangeLeft(hMissile);
	if (!MissileGetScratchFirst(hMissile) && nFrame <= 100)
		MissModeCallTyrael(ptGame, hMissile);
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeHitTyraelPortal(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	if (hTarget == NULL && !MissileGetScratchFirst(hMissile))
		MissModeCallTyrael(ptGame, hMissile);
	return 0;
}

int __fastcall MissModeModeTimedBursts(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return 2;
	if (ptTxt->SubMissile[0] > 0 && MissileCalcRangeUsed(hMissile) == ptTxt->Param[0])
		SkillsCreateMissileAt(ptGame, SUnitGetOwner(ptGame, hMissile), MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), ptTxt->SubMissile[0], UnitReadX(hMissile), UnitReadY(hMissile));
	if (ptTxt->SubMissile[1] > 0 && MissileCalcRangeUsed(hMissile) == ptTxt->Param[1])
		SkillsCreateMissileAt(ptGame, SUnitGetOwner(ptGame, hMissile), MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), ptTxt->SubMissile[1], UnitReadX(hMissile), UnitReadY(hMissile));
	if (ptTxt->SubMissile[2] > 0 && MissileCalcRangeUsed(hMissile) == ptTxt->Param[2])
		SkillsCreateMissileAt(ptGame, SUnitGetOwner(ptGame, hMissile), MissileGetIndexedByte(hMissile), MissileGetLevel(hMissile), ptTxt->SubMissile[2], UnitReadX(hMissile), UnitReadY(hMissile));
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeNormal(GAME *ptGame, UNIT *hMissile)
{
	return MissModeModeDefault(ptGame, hMissile);
}

static __inline BOOL MissModeTestMode(int eMode, UNIT *hUnit)
{
	int nType;

	nType = UnitGetType(hUnit);
	switch (eMode)
	{
	case 0:
		return FALSE;
	case 1:
		if (nType != UNIT_PLAYER)
			return FALSE;
		break;
	case 2:
		if (nType != UNIT_MONSTER)
			return FALSE;
		break;
	case 3:
		return TRUE;
	}
	return TRUE;
}

static void __fastcall MissModeFreshHitEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList);

static __inline void MissModeSetFreshHit(UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	GAME *ptGame;
	void *ptList;
	int nEndFrame;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (!ptTxt->NextHit || hTarget == NULL)
		return;
	ptGame = SUnitGetGame(hMissile);
	nEndFrame = ptGame->nFrame + ptTxt->NextDelay;
	ptList = StatsAllocList(ptGame->pMemPool, 2, nEndFrame, UnitGetType(hTarget), UnitGetId(hTarget));
	if (ptList == NULL)
		return;
	EventAdd(ptGame, hTarget, EVENT_STATEEND, nEndFrame, 0, 0);
	StatsSetListState(ptList, STATE_JUSTHIT);
	StatsSetListRemoveCallback(ptList, MissModeFreshHitEnd);
	StatsUnitLinkList(hTarget, ptList, TRUE);
	StatsUnitSetActiveStateBit(hTarget, STATE_JUSTHIT, 1);
}

static __inline int MissModePierce(UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	int nLeft, nResult;

	nResult = 3;
	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (!(ptTxt->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_Pierce]))
		return nResult;
	nLeft = StatsUnitGetValue(hMissile, STATS_PIERCE_IDX, 0);
	if (nLeft)
	{
		nResult = 2;
		StatsUnitSetValue(hMissile, STATS_PIERCE_IDX, nLeft - 1, 0);
	}
	return nResult;
}

int __fastcall MissModeCollide(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, BOOL fExplode)
{
	DAMAGE tDamage;
	MISSILESTXT *ptTxt;
	UNIT *hOwner;
	GAMEROOM *hRoom;
	int nResult, nPierce, nToHit;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	hOwner = SUnitGetOwner(ptGame, hMissile);
	nResult = MISSHIT_DAMAGE;
	nPierce = 3;
	if (ptTxt->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_Explosion])
		nResult = 0;
	if (hTarget != NULL)
	{
		if (ptTxt->NextHit && StatsGetState(hTarget, STATE_JUSTHIT))
			return 1;
		if (MissileTestLastCollideUnit(hMissile, hTarget))
			return 1;
		MissileSetLastCollideUnit(hMissile, hTarget);
		if (!MissModeTestMode(UnitGetMode(hMissile), hTarget))
			return 1;
		if (hOwner != NULL && !SUnitIsHostile(ptGame, hOwner, hTarget) && !ptTxt->CollideFriend)
			return 1;
	}
	if (hOwner != NULL && hTarget != NULL && (ptTxt->abFlags[0] & gdwBitMasks[MISSILESTXT_FLAG_Pierce]))
	{
		if (StatsUnitGetValue(hOwner, STATS_SKILL_PIERCE, 0) || StatsGetTotalValue(hOwner, STATS_ITEM_PIERCE, 0))
			nPierce = MissModePierce(hMissile);
	}
	if (ptTxt->CollideKill)
		nResult |= MISSHIT_END;
	if (hTarget != NULL && ptTxt->ToHit)
	{
		nToHit = 0;
		if (hMissile != NULL)
			nToHit = StatsUnitGetValue(hMissile, STATS_TOHIT, 0);
		if (!SUnitDmgRollHit(hOwner, hTarget, nToHit, TRUE))
		{
			MissModeSetFreshHit(hMissile, hTarget);
			SUnitEventRun(ptGame, 0, hTarget, hMissile, NULL);
			if (ptTxt->AlwaysExplode && (short)ptTxt->pSrvHitFunc > 0 && (short)ptTxt->pSrvHitFunc < sgnMissileHits)
			{
				if (sgapfnMissileHit[(short)ptTxt->pSrvHitFunc](ptGame, hMissile, hTarget) & MISSHIT_IGNORE)
					return 1;
			}
			return 2;
		}
	}
	if (hTarget != NULL || fExplode || ptTxt->AlwaysExplode)
	{
		if (nPierce & 2)
		{
			MissModeSetFreshHit(hMissile, hTarget);
			SUnitEventRun(ptGame, 0, hTarget, hMissile, NULL);
			if ((short)ptTxt->pSrvHitFunc > 0 && (short)ptTxt->pSrvHitFunc < sgnMissileHits)
			{
				nResult = sgapfnMissileHit[(short)ptTxt->pSrvHitFunc](ptGame, hMissile, hTarget);
				if (nResult & MISSHIT_IGNORE)
					return 1;
			}
		}
		if (hTarget != NULL && (nResult & MISSHIT_DAMAGE))
		{
			MissModeSetDamage(ptGame, hOwner, hMissile, hTarget, &tDamage);
			if ((short)ptTxt->pSrvDmgFunc > 0 && (short)ptTxt->pSrvDmgFunc < sgnMissileDamages)
				sgapfnMissileDamage[(short)ptTxt->pSrvDmgFunc](ptGame, hMissile, hTarget, &tDamage);
			MissModeStrike(ptGame, hMissile, hTarget, &tDamage);
		}
	}
	if (((nResult & MISSHIT_END) || fExplode) && (nPierce & 1))
	{
		hRoom = UnitGetPathRoom(hMissile);
		if (hRoom != NULL)
			CollisnClearSize(hRoom, UnitReadX(hMissile), UnitReadY(hMissile), UnitGetSizeX(hMissile), 64);
		return 2;
	}
	return 1;
}

static void __fastcall MissModeFreshHitEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
}

void __fastcall MissModeRun(GAME *ptGame, UNIT *hMissile, int eEventType)
{
	MISSILESTXT *ptTxt;
	GAMEROOM *hRoom, *hOwnerRoom;
	UNIT *hOwner;

	ptTxt = MissilesGetRec(UnitGetClass(hMissile));
	if (ptTxt == NULL)
		return;
	if (ptTxt->pSrvDoFunc <= 0 || ptTxt->pSrvDoFunc >= sgnMissileModes)
		return;
	hRoom = UnitGetPathRoom(hMissile);
	if (hRoom == NULL)
		hRoom = RoomFindAt(NULL, UnitReadX(hMissile), UnitReadY(hMissile));
	if (ptTxt->abFlags[1] & gdwBitMasks[MISSILESTXT_FLAG_SrcTown & 7])
	{
		hOwner = SUnitGetOwner(ptGame, hMissile);
		if (hOwner != NULL)
		{
			hOwnerRoom = UnitGetPathRoom(hOwner);
			if (hOwnerRoom != NULL && DungeonRoomIsTown(hOwnerRoom))
			{
				goto LFree;
			}
		}
	}
	if (!(ptTxt->abFlags[1] & gdwBitMasks[MISSILESTXT_FLAG_Town & 7]) && DungeonRoomIsTown(hRoom))
	{
		goto LFree;
	}
	if (sgapfnMissileMode[ptTxt->pSrvDoFunc](ptGame, hMissile) != 2)
		return;
LFree:
	SUnitFree(ptGame, hMissile);
}
