/* The statement logic of all functions that 1.10 changed and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\SKILLS\\Skills.cpp"

#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrModes.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitEvent.h"
#include "SkillAma.h"
#include "SkillAss.h"
#include "SkillBar.h"
#include "SkillDruid.h"
#include "SkillEMonst.h"
#include "SkillItem.h"
#include "SkillMonst.h"
#include "SkillNec.h"
#include "SkilPal.h"
#include "Skills.h"
#include "SkillSor.h"
#include "../AI/AiUtil.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterSpawn.h"

static void __fastcall SkillsStartDelay(GAME *ptGame, UNIT *hUnit, int nDelay);
enum { NUM_COMMON_SKILLS = 6 };
enum { NUM_SKILL_CLASSES = 10 };
enum { MISSILEARRAY_TABLE_LENGTH = 7 };
#define MAX_MISSILE_DISTANCE	100
#define SKILLPAGE_LIGHTNING		2
#define SOUND_SKILLCHANGE		24
#define NUM_NOVA_MISSILES		64
#define MAX_SKILL_LEVEL			20
#define NUM_START_FUNCTIONS		91
#define NUM_DO_FUNCTIONS		191
#define NUM_EVENT_FUNCTIONS		50
#define StatsGetState(hUnit, nState) \
	StatsGetState((hUnit), (nState))

static const int sganElements[4] = { 1, 2, 4, 5 };
extern const int gnElements = sizeof(sganElements) / sizeof(sganElements[0]);

static PFNSKILLFUNCTION sgapfnSkillStart[NUM_START_FUNCTIONS] =
{
	NULL,
	SkillsAttackStart,
	SkillsKickStart,
	SkillsUnsummonStart,
	SkillsAmaBowStart,
	SkillsAmaJabStart,
	SkillsAmaElemStrikeStart,
	SkillsAmaImpaleStart,
	SkillsAmaStrafeStart,
	SkillsAmaFendStart,
	SkillsAmaLightningStrikeStart,
	SkillsInfernoStart,
	SkillsTelekinesisStart,
	SkillsThunderStormStart,
	SkillsHydraStart,
	SkillsRaiseStart,
	SkillsPoisonDaggerStart,
	SkillsCorpseExplosionStart,
	SkillsNecAllowStart,
	SkillsBonePrisonStart,
	SkillsIronGolemStart,
	SkillsReviveStart,
	SkillsAssHammerStart,
	SkillsAssChargeStart,
	SkillsAssDragonTalonStart,
	SkillsAssHasTarget,
	SkillsAssBladeFuryStart,
	SkillsAssDragonTailStart,
	SkillsAssBladeShieldStart,
	SkillsSacrificeStart,
	NULL,
	SkillsChargeStart,
	SkillsBarStrikeStart,
	SkillsFindPotionStart,
	SkillsFindItemStart,
	SkillsVengeanceStart,
	SkillsHolyShieldStart,
	SkillsAmaMultiHitStart,
	SkillsWhirlwindStart,
	SkillsBerserkStart,
	SkillsLeapStart,
	SkillsLeapAttackStart,
	SkillsFireHitStart,
	SkillsMaggotEggStart,
	SkillsMagottUpStart,
	SkillsMagottDownStart,
	SkillsAndrialSprayStart,
	SkillsJumpStart,
	SkillsSwarmMoveStart,
	SkillsNestStart,
	SkillsQuickStrikeStart,
	SkillsSubmergeStart,
	SkillsEmergeStart,
	SkillsFetishInfernoStart,
	SkillsDiabRunStart,
	SkillsMosquitoStart,
	SkillsDruidRageStart,
	SkillsDruidRabiesStart,
	SkillsDruidClawsStart,
	SkillsEMonstInfernoStart,
	SkillsEMonstSuckBloodStart,
	SkillsEMonstSelfResurrectStart,
	SkillsEMonstSpawnerStart,
	SkillsEMonstCorpseCyclerStart,
	SkillsMonFrenzyStart,
	SkillsThrowStart,
};

extern const int gnNumSkillDoFunctions = NUM_DO_FUNCTIONS;

static const int sganNovaX[NUM_NOVA_MISSILES] = { 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29 };
static const int sganNovaY[NUM_NOVA_MISSILES] = { 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2 };
extern const int gnNovaMissiles = NUM_NOVA_MISSILES;

static const int sganMissileArraySignX[4] = { -1, 1, 1, -1 };
static const int sganMissileArraySignY[4] = { -1, -1, 1, 1 };
static const int sganMissileArrayA[MISSILEARRAY_TABLE_LENGTH] = { 18, 20, 17, 20, 15, 19, 18 };
static const int sganMissileArrayB[MISSILEARRAY_TABLE_LENGTH] = { 8, 2, 11, 4, 13, 6, 9 };
static const int sganMissileArrayAxisX[MISSILEARRAY_TABLE_LENGTH + 1] = { 20, -20, 0, 0, 14, -14, -14, 14 };
static const int sganMissileArrayAxisY[MISSILEARRAY_TABLE_LENGTH + 1] = { 0, 0, 20, -20, 14, 14, -14, -14 };

PFNSKILLFUNCTION sgapfnSkillDo[NUM_DO_FUNCTIONS] =
{
	NULL,
	SkillsAttack,
	SkillsMeleeHit,
	SkillsThrow,
	SkillsUnsummon,
	SkillsLeftHandThrow,
	SkillsAmaAreaState,
	SkillsAmaJab,
	SkillsAmaMultipleShot,
	SkillsFrenzy,
	SkillsAmaGuidedArrow,
	SkillsAmaChargedStrike,
	SkillsAmaStrafe,
	SkillsAmaMultiHit,
	SkillsAmaLightningStrike,
	SkillsAmaDopplezon,
	SkillsAmaValkyrie,
	SkillsChargedBolt,
	SkillsSorArmor,
	SkillsInfernoUse,
	SkillsStaticField,
	SkillsTelekinesis,
	SkillsSorNova,
	SkillsSorSelfState,
	SkillsFireWall,
	SkillsEnchant,
	SkillsChainLightning,
	SkillsTeleport,
	SkillsMeteor,
	SkillsThunderStorm,
	SkillsCurse,
	SkillsRaise,
	SkillsNecHit,
	SkillsAssPsychicHammer,
	SkillsAssChargeHit,
	SkillsAssChargeHitTwice,
	SkillsAssReleaseNova,
	SkillsAssReleaseRing,
	SkillsAssReleaseBlast,
	SkillsAssReleaseDisc,
	SkillsAssReleaseMissile,
	SkillsAssReleaseBurst,
	SkillsAssDragonTalon,
	SkillsAssFireTrauma,
	SkillsAssBladeSentinel,
	SkillsAssSentry,
	SkillsAssDragonClaw,
	SkillsAssCloakOfShadows,
	SkillsAssBladeFury,
	SkillsAssShadow,
	SkillsAssDragonTail,
	SkillsAssMindBlast,
	SkillsAssDragonFlight,
	SkillsAssAreaPulse,
	SkillsAssBladeShield,
	SkillsCorpseExplosion,
	SkillsNecGolem,
	SkillsIronGolem,
	SkillsRevive,
	SkillsAttract,
	SkillsBoneWall,
	SkillsConfuse,
	SkillsBonePrison,
	SkillsPoisonExplosion,
	SkillsSacrifice,
	SkillsPalAura,
	SkillsPalHurtAura,
	SkillsCharge,
	SkillsWarCry,
	SkillsFindPotion,
	SkillsDoubleSwing,
	SkillsTaunt,
	SkillsFindItem,
	SkillsBlessedHammer,
	SkillsDoubleThrow,
	SkillsGrimWard,
	SkillsWhirlwind,
	SkillsLeap,
	SkillsLeapAttack,
	SkillsConversion,
	SkillsFistOfTheHeavens,
	SkillsHolyFreeze,
	SkillsRedemption,
	SkillsFireHit,
	SkillsMaggotEgg,
	SkillsShamanFire,
	SkillsMagottDown,
	SkillsMagottLay,
	SkillsAndrialSpray,
	SkillsJump,
	SkillsSwarmMove,
	SkillsNest,
	SkillsQuickStrike,
	SkillsGargoyleTrap,
	SkillsSubmerge,
	SkillsFetishInferno,
	SkillsZakarumHeal,
	SkillsResurrect,
	SkillsMonTeleport,
	SkillsPrimePoisonNova,
	SkillsDiabCold,
	SkillsFingerMageSpider,
	SkillsDiabWall,
	SkillsDiabRun,
	SkillsDiabPrison,
	SkillsDesertTurret,
	SkillsArcaneTower,
	SkillsMosquito,
	SkillsRegurgitatorEat,
	SkillsMonFrenzy,
	SkillsMonstShoot,
	SkillsFetishAura,
	SkillsMonCurseCast,
	SkillsItemUseBook,
	SkillsDruidRaven,
	SkillsDruidVine,
	SkillsDruidForm,
	SkillsFirestorm,
	SkillsTwister,
	SkillsDruidSummon,
	SkillsDruidRage,
	SkillsDruidRabies,
	SkillsDruidHunger,
	SkillsVolcano,
	SkillsDruidStormStart,
	SkillsEMonstCatapult,
	SkillsEMonstInferno,
	SkillsEMonstSuckBlood,
	SkillsEMonstCryHelp,
	SkillsEMonstImpTeleport,
	SkillsEMonstBolt,
	SkillsEMonstWhip,
	SkillsEMonstShoot,
	SkillsEMonstImpregnate,
	SkillsEMonstBlast,
	SkillsEMonstSpawner,
	SkillsEMonstMauler,
	SkillsEMonstEatBody,
	SkillsEMonstRow,
	SkillsEMonstWave,
	SkillsEMonstTentacles,
	SkillsEMonstBlastBodies,
	SkillsAssAreaHit,
	SkillsAssReleaseSpiral,
	SkillsHydra,
	SkillsDruidHurricaneBeat,
	SkillsDruidArmageddonBeat,
	SkillsFollowOwnerStep,
	SkillsMonstShootPartTen,
	SkillsMonstShootPartEleven,
	SkillsSmite,
	SkillsSorChainFromTarget,
	SkillsDiabLight,
};

static PFNSUNITEVENT sgapfnSkillEvent[NUM_EVENT_FUNCTIONS] =
{
	NULL,
	SkillsSorReturnFire,
	SkillsSorFreezeAttacker,
	SkillsSorHurtAttacker,
	SkillsIronMaidenHit,
	SkillsLifeTapHit,
	SkillsItemReturnDamage,
	SkillsItemKnockback,
	SkillsItemHowl,
	SkillsItemStupidity,
	SkillsItemReturnLightning,
	SkillsItemReturnFire,
	SkillsItemReturnCold,
	SkillsItemDamageToMana,
	SkillsItemFreeze,
	SkillsItemOpenWounds,
	SkillsItemCrushingBlow,
	SkillsItemAddMana,
	SkillsItemAddLifeDemon,
	SkillsItemSlow,
	SkillsItemCastOnHit,
	SkillsItemCastWhenHit,
	SkillsBoneArmorAbsorb,
	SkillsBloodGolemLife,
	SkillsEnergyShieldAbsorb,
	SkillsDruidCycloneAbsorb,
	SkillsBloodGolemShare,
	SkillsNecSlow,
	SkillsItemAddLife,
	SkillsItemRestInPeace,
	SkillsItemCastOnEvent,
	SkillsItemReanimate,
};

enum SKILLTESTFLAG
{
	SKILLTEST_PLAYER = 1,
	SKILLTEST_MONSTER = 2,
	SKILLTEST_UNDEAD = 4,
	SKILLTEST_MISSILE = 8,
	SKILLTEST_OBJECT = 16,
	SKILLTEST_ITEM = 32,
	SKILLTEST_TARGETABLE = 128,
	SKILLTEST_NOTINTOWN = 256,
	SKILLTEST_LINEOFSIGHT = 512,
	SKILLTEST_ATTACKABLE = 1024,
	SKILLTEST_DEAD = 4096,
	SKILLTEST_NOTOWNROOM = 8192,
	SKILLTEST_NOTBOSS = 16384,
	SKILLTEST_HOSTILE = 32768,
	SKILLTEST_ALLY = 65536,
	SKILLTEST_INREACH = 131072,
	SKILLTEST_NOTFLAG = 262144,
	SKILLTEST_NOTJUSTHIT = 524288,
};

struct SKILLNEAREST
{
	UNIT *hFound;
	int nDistance;
	int nX;
	int nY;
	PFNSKILLUNITTEST pfnTest;
};

struct SKILLNEXT
{
	UNIT *hNext;
	DWORD dwNextId;
	UNIT *hFirst;
	DWORD dwFirstId;
	DWORD dwAfterId;
	int nUnits;
};

#define DmgHit(ptGame, hUnit, hTarget, nToHit, nReach) ((WORD(__fastcall *)(GAME *, UNIT *, UNIT *, int, int))SUnitDmgHit)(ptGame, hUnit, hTarget, nToHit, nReach)
#define DmgHold(ptGame, hUnit, hTarget, ptDamage, nWeaponShare) ((void(__fastcall *)(GAME *, UNIT *, UNIT *, DAMAGE *, int))SUnitDmgHold)(ptGame, hUnit, hTarget, ptDamage, nWeaponShare)
#define DmgRoll(ptGame, hUnit, hTarget, ptDamage, nArg, nWeaponShare) ((void(__fastcall *)(GAME *, UNIT *, UNIT *, DAMAGE *, int, int))SUnitDmgRoll)(ptGame, hUnit, hTarget, ptDamage, nArg, nWeaponShare)
#define DmgBlock(ptGame, hUnit, hTarget, bMissile, bBlock) ((DWORD(__fastcall *)(GAME *, UNIT *, UNIT *, BOOL, BOOL))SUnitDmgBlock)(ptGame, hUnit, hTarget, bMissile, bBlock)
#define PetsUpdateMax(ptGame, hUnit) ((void(__fastcall *)(GAME *, UNIT *))PlayerPetsUpdateMax)(ptGame, hUnit)
#define PetsAdd(ptGame, hOwner, hPet, nType, nMax) ((void(__fastcall *)(GAME *, UNIT *, UNIT *, int, int))PlayerPetsAdd)(ptGame, hOwner, hPet, nType, nMax)

BOOL __fastcall SkillsTestTarget(UNIT *hUnit, UNIT *hTarget, DWORD dwFlags)
{
	UNIT *hOwner;
	MISSILESTXT *ptMissile;
	MONSTATS *ptMonStats;
	GAMEROOM *hRoom;
	GAMEROOM *hRoomTarget;
	DWORD dwMode;
	COLPOINT tFrom;
	COLPOINT tTo;

	if (hTarget == NULL)
		return FALSE;
	switch (UnitGetType(hTarget))
	{
	case UNIT_PLAYER:
		if (!(dwFlags & SKILLTEST_PLAYER))
			return FALSE;
		dwMode = UnitGetMode(hTarget);
		if (dwFlags & SKILLTEST_DEAD)
		{
			if (dwMode != 17)
				return FALSE;
		}
		else if (dwMode == 17 || dwMode == 0)
			return FALSE;
		break;
	case UNIT_MONSTER:
		if (!(dwFlags & SKILLTEST_MONSTER))
			return FALSE;
		dwMode = UnitGetMode(hTarget);
		if (dwFlags & SKILLTEST_DEAD)
		{
			if (dwMode != MONMODE_DEAD)
				return FALSE;
		}
		else if (dwMode == MONMODE_DEAD || dwMode == 0)
			return FALSE;
		if ((dwFlags & SKILLTEST_UNDEAD) && !MonsterRegionUnitIsUndead(hTarget))
			return FALSE;
		if ((dwFlags & SKILLTEST_NOTBOSS) && MonsterRegionUnitIsBoss(0, hTarget))
			return FALSE;
		if ((dwFlags & SKILLTEST_NOTFLAG) && MonsterUnitTestBoss(hTarget))
			return FALSE;
		break;
	case UNIT_OBJECT:
		if (!(dwFlags & SKILLTEST_OBJECT))
			return FALSE;
		break;
	case UNIT_MISSILE:
		if (!(dwFlags & SKILLTEST_MISSILE))
			return FALSE;
		ptMissile = MissilesGetRec(UnitGetClass(hTarget));
		if (ptMissile == NULL || (ptMissile->abFlags[0] & gdwBitMasks[1]))
			return FALSE;
		break;
	case UNIT_ITEM:
		if (!(dwFlags & SKILLTEST_ITEM))
			return FALSE;
		break;
	default:
		return FALSE;
	}
	if ((dwFlags & SKILLTEST_TARGETABLE) && !UnitReadFlag0(hTarget, UNITFLAG0_TARGET))
		return FALSE;
	if ((dwFlags & SKILLTEST_ATTACKABLE) && !UnitReadFlag0(hTarget, 8))
		return FALSE;
	if ((dwFlags & SKILLTEST_NOTINTOWN) && DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
		return FALSE;
	if (dwFlags & SKILLTEST_ALLY)
	{
		if (UnitGetType(hUnit) == UNIT_MISSILE)
		{
			hOwner = SUnitGetOwner(SUnitGetGame(hUnit), hUnit);
			if (hOwner == NULL)
				return FALSE;
			hUnit = hOwner;
		}
		if (!SUnitIsAlly(SUnitGetGame(hUnit), hUnit, hTarget))
			return FALSE;
		if (UnitGetType(hTarget) == UNIT_MONSTER)
		{
			ptMonStats = MonStatsGetRec(UnitGetClass(hTarget));
			if (ptMonStats == NULL || (ptMonStats->abFlags[1] & gdwBitMasks[0]))
				return FALSE;
		}
	}
	if (dwFlags & SKILLTEST_HOSTILE)
	{
		if (UnitGetType(hUnit) == UNIT_MISSILE)
		{
			hOwner = SUnitGetOwner(SUnitGetGame(hUnit), hUnit);
			if (hOwner == NULL)
				return FALSE;
			hUnit = hOwner;
		}
		if (!SUnitIsHostile(SUnitGetGame(hUnit), hUnit, hTarget))
			return FALSE;
	}
	if (dwFlags & SKILLTEST_INREACH)
	{
		if (UnitGetType(hUnit) == UNIT_MISSILE)
		{
			hOwner = SUnitGetOwner(SUnitGetGame(hUnit), hUnit);
			if (hOwner == NULL)
				return FALSE;
			hUnit = hOwner;
		}
		if (!UnitTestPositionClear(hUnit, hTarget, 0))
			return FALSE;
	}
	if ((dwFlags & SKILLTEST_NOTJUSTHIT) && StatsGetState(hTarget, STATE_JUSTHIT))
		return FALSE;
	if (dwFlags & SKILLTEST_LINEOFSIGHT)
	{
		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom == NULL)
			return FALSE;
		hRoomTarget = UnitGetPathRoom(hTarget);
		if (hRoomTarget == NULL)
			return FALSE;
		tFrom.nX = UnitReadX(hUnit);
		tFrom.nY = UnitReadY(hUnit);
		tTo.nX = UnitReadX(hTarget);
		tTo.nY = UnitReadY(hTarget);
		if (CollisnTestLine(hRoom, &tFrom, &tTo, 4))
			return FALSE;
	}
	return TRUE;
}

void __fastcall SkillsClampLife(UNIT *hUnit)
{
	int nMax;

	nMax = StatsUnitCalcMaxHp(hUnit);
	if (StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) > nMax)
		StatsUnitSetValue(hUnit, STATS_HITPOINTS, nMax, 0);
	nMax = StatsUnitCalcMaxMana(hUnit);
	if (StatsUnitGetValue(hUnit, STATS_MANA, 0) > nMax)
		StatsUnitSetValue(hUnit, STATS_MANA, nMax, 0);
	nMax = StatsUnitCalcMaxStamina(hUnit);
	if (StatsUnitGetValue(hUnit, STATS_STAMINA, 0) > nMax)
		StatsUnitSetValue(hUnit, STATS_STAMINA, nMax, 0);
#line 261
	UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
}

void __fastcall SkillsCallForUnit(GAME *ptGame, UNIT *hUnit, PFNSKILLAREA pfnArea, void *pArg)
{
	SKILLAREA tArea;

	tArea.ptGame = ptGame;
	tArea.hUnit = hUnit;
	tArea.pArg = pArg;
	tArea.nHits = 0;
	pfnArea(&tArea, hUnit);
}

__inline BOOL SkillsRoomInRange(GAMEROOM *hRoom, int nX, int nY, int nRange)
{
	GAMERECT atRect[2];

	DungeonRoomCopyRects(hRoom, atRect);
	if (nX + nRange >= atRect[0].nX)
		return nY + nRange >= atRect[0].nY || nY - nRange <= atRect[0].nY + atRect[0].nHeight;
	if (nX - nRange <= atRect[0].nX + atRect[0].nWidth)
		return nY + nRange >= atRect[0].nY || nY - nRange <= atRect[0].nY + atRect[0].nHeight;
	return FALSE;
}

__inline BOOL SkillsUnitIsNoAura(UNIT *hUnit)
{
	MONSTATS *ptMonStats;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	ptMonStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptMonStats == NULL)
		return FALSE;
	return ptMonStats->abFlags[3] & gdwBitMasks[3];
}

void __fastcall SkillsForArea(GAME *ptGame, UNIT *hUnit, DWORD nX, DWORD nY, int nRange, DWORD dwFlags, PFNSKILLAREA pfnArea, void *pArg, BOOL fSkipNoAura, char *pszFile, int nLine)
{
	SKILLAREA tArea;
	GAMEROOM **pphRooms;
	GAMEROOM *hRoom;
	UNIT *hOther;
	UNIT *hNext;
	int nRooms;
	DWORD i;
	int nRangeSquared;
	int nOtherY;

	if (ptGame == NULL || hUnit == NULL || pfnArea == NULL || nRange <= 0)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	if (!nX || !nY)
	{
		nX = UnitReadX(hUnit);
		nY = UnitReadY(hUnit);
	}
	if (!dwFlags)
		dwFlags = 1411;
	tArea.ptGame = ptGame;
	tArea.hUnit = hUnit;
	tArea.pArg = pArg;
	tArea.nHits = 0;
	nRangeSquared = nRange * nRange;
	DungeonRoomGetNear(hRoom, &pphRooms, &nRooms);
	for (i = 0; i < nRooms; i++)
	{
		if ((dwFlags & SKILLTEST_NOTOWNROOM) && DungeonRoomIsTown(pphRooms[i]))
			continue;
		if (!SkillsRoomInRange(pphRooms[i], nX, nY, nRange))
			continue;
		for (hOther = pphRooms[i]->ptUnitFirst; hOther; hOther = hNext)
		{
			hNext = hOther->ptRoomNext;
			if (hOther == hUnit)
				continue;
			nOtherY = UnitReadY(hOther);
			if (nRangeSquared < PathDistanceSquared(nX, nY, UnitReadX(hOther), nOtherY))
				continue;
			if (!SkillsTestTarget(hUnit, hOther, dwFlags))
				continue;
			if (fSkipNoAura && SkillsUnitIsNoAura(hOther))
				continue;
			if (pfnArea(&tArea, hOther))
				tArea.nHits++;
		}
	}
}

void __fastcall SkillsDamageTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage, DWORD dwUnused)
{
	UNIT *hOwner;
	DWORD dwHit;

	if (hUnit == NULL || hTarget == NULL)
		return;
	if (UnitGetType(hUnit) == UNIT_MISSILE)
	{
		hOwner = SUnitGetOwner(ptGame, hUnit);
		if (hOwner)
			hUnit = hOwner;
	}
	if (!ptDamage->wFlags & DAMAGE_HIT)
		return;
	dwHit = DmgBlock(ptGame, hUnit, hTarget, TRUE, FALSE);
	if (dwHit & 2)
		ptDamage->wFlags |= DAMAGE_SKILL12;
	if (dwHit & 4)
		ptDamage->wFlags |= DAMAGE_SKILLD;
	if (dwHit & 16)
		ptDamage->wFlags |= DAMAGE_8000;
	if (dwHit & 1)
		ptDamage->wFlags |= DAMAGE_BLOCK;
	if (dwHit)
		ptDamage->wFlags &= ~DAMAGE_HIT;
	if ((ptDamage->wFlags & DAMAGE_HIT) && !StatsGetState(hTarget, STATE_UNINTERRUPTABLE))
		ptDamage->wFlags |= DAMAGE_GETHIT;
	MonsterModeCriticalHit(hUnit, hTarget, ptDamage);
	if (ptDamage->wFlags & DAMAGE_HIT)
		SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, ptDamage);
	SUnitDmgReact(ptGame, hUnit, hTarget, ptDamage);
}

BOOL __fastcall SkillsAreaDamageUnit(SKILLAREA *ptArea, UNIT *hUnit)
{
	DAMAGE tDamage;

	tDamage = *(DAMAGE *)ptArea->pArg;
	SkillsDamageTarget(ptArea->ptGame, ptArea->hUnit, hUnit, &tDamage, 0);
	return TRUE;
}

BOOL __fastcall SkillsAreaDamage(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRange, DAMAGE *ptDamage, DWORD dwFlags)
{
	if (!dwFlags)
		dwFlags = 34179;
	if (hUnit)
#line 533
		SkillsForArea(ptGame, hUnit, nX, nY, nRange, dwFlags, SkillsAreaDamageUnit, ptDamage, FALSE, D2_THIS_FILE, __LINE__);
	return TRUE;
}

void * __fastcall SkillsAddAuraList(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nState, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	void *hList;
	int nLength;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return NULL;
	nLength = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
	hList = StatsAllocList(ptGame->pMemPool, 2, ptGame->nFrame + nLength, UnitGetType(hUnit), UnitGetId(hUnit));
	if (hList == NULL)
		return NULL;
	StatsSetListState(hList, nState);
	StatsSetListRemoveCallback(hList, SkillsStateRemove);
	StatsUnitLinkList(hTarget, hList, TRUE);
	StatsUnitSetActiveStateBit(hTarget, nState, 1);
	EventAdd(ptGame, hTarget, EVENT_STATEEND, ptGame->nFrame + nLength, 0, 0);
	SkillsSetAuraStats(hUnit, hList, ptSkill, nSkill, nLevel);
	return hList;
}

BOOL __fastcall SkillsForTargetArea(GAME *ptGame, DWORD dwFlags, UNIT *hUnit, int nRange, PFNSKILLRANGE pfnUnit, void *pArg)
{
	GAMEROOM **pphRooms;
	void *hRoom;
	UNIT *hOther;
	int nRooms;
	int i;
	int nRangeSquared;
	int nX;
	int nY;
	int nOtherY;

	if (pfnUnit == NULL)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	if (hRoom == NULL)
		return FALSE;
	nRangeSquared = nRange * nRange;
	DungeonRoomGetNear(hRoom, &pphRooms, &nRooms);
	for (i = 0; i < nRooms; i++)
	{
		if ((dwFlags & SKILLTEST_NOTOWNROOM) && DungeonRoomIsTown(pphRooms[i]))
			continue;
		if (!SkillsRoomInRange(pphRooms[i], nX, nY, nRange))
			continue;
		for (hOther = pphRooms[i]->ptUnitFirst; hOther; hOther = hOther->ptRoomNext)
		{
			nOtherY = UnitReadY(hOther);
			if (nRangeSquared < PathDistanceSquared(nX, nY, UnitReadX(hOther), nOtherY))
				continue;
			if (SkillsTestTarget(hUnit, hOther, dwFlags))
				pfnUnit(hOther, pArg);
		}
	}
	return TRUE;
}

static BOOL __fastcall SkillsAreaNearest(SKILLAREA *ptArea, UNIT *hUnit)
{
	SKILLNEAREST *ptNearest;
	int nDX;
	int nDY;
	int nDistance;

	ptNearest = (SKILLNEAREST *)ptArea->pArg;
	if (ptNearest->pfnTest && !ptNearest->pfnTest(ptArea->ptGame, hUnit))
		return FALSE;
	nDX = UnitReadX(hUnit) - ptNearest->nX;
	nDY = UnitReadY(hUnit) - ptNearest->nY;
	nDistance = nDX * nDX + nDY * nDY;
	if (nDistance < ptNearest->nDistance)
	{
		ptNearest->nDistance = nDistance;
		ptNearest->hFound = hUnit;
	}
	return TRUE;
}

UNIT * __fastcall SkillsFindNearest(GAME *ptGame, UNIT *hUnit, int nRange, PFNSKILLUNITTEST pfnTest)
{
	SKILLNEAREST tNearest;

	tNearest.hFound = NULL;
	tNearest.nDistance = 2147483647;
	tNearest.nX = UnitReadX(hUnit);
	tNearest.nY = UnitReadY(hUnit);
	tNearest.pfnTest = pfnTest;
#line 690
	SkillsForArea(ptGame, hUnit, 0, 0, nRange, 34691, SkillsAreaNearest, &tNearest, FALSE, D2_THIS_FILE, __LINE__);
	return tNearest.hFound;
}

static BOOL __fastcall SkillsAreaCount(SKILLAREA *ptArea, UNIT *hUnit)
{
	(*(int *)ptArea->pArg)++;
	return TRUE;
}

int __fastcall SkillsCountAt(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRange, DWORD dwFlags)
{
	int nUnits;

	nUnits = 0;
#line 730
	SkillsForArea(ptGame, hUnit, nX, nY, nRange, dwFlags | 42883, SkillsAreaCount, &nUnits, FALSE, D2_THIS_FILE, __LINE__);
	return nUnits;
}

static BOOL __fastcall SkillsAreaNext(SKILLAREA *ptArea, UNIT *hUnit)
{
	SKILLNEXT *ptNext;
	DWORD dwId;

	ptNext = (SKILLNEXT *)ptArea->pArg;
	dwId = UnitGetId(hUnit);
	if (dwId > ptNext->dwAfterId && dwId < ptNext->dwNextId)
	{
		ptNext->dwNextId = dwId;
		ptNext->hNext = hUnit;
	}
	else if (dwId <= ptNext->dwFirstId)
	{
		ptNext->dwFirstId = dwId;
		ptNext->hFirst = hUnit;
	}
	ptNext->nUnits++;
	return TRUE;
}

UNIT * __fastcall SkillsFindNextAt(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRange, DWORD dwFlags, DWORD dwAfterId, int *pnUnits)
{
	SKILLNEXT tNext;

	tNext.hNext = NULL;
	tNext.dwNextId = -1;
	tNext.hFirst = NULL;
	tNext.dwFirstId = dwAfterId;
	tNext.dwAfterId = dwAfterId;
	tNext.nUnits = 0;
#line 797
	SkillsForArea(ptGame, hUnit, nX, nY, nRange, dwFlags | 42883, SkillsAreaNext, &tNext, FALSE, D2_THIS_FILE, __LINE__);
	if (tNext.hNext == NULL)
		tNext.hNext = tNext.hFirst;
	if (pnUnits)
		*pnUnits = tNext.nUnits;
	return tNext.hNext;
}

void __fastcall SkillsUpdatePetMax(GAME *ptGame, UNIT *hUnit, int nSkill)
{
	SKILLSTXT *ptSkill;
	SKILLSTXT *ptOther;
	PETTYPETXT *ptPetType;
	void *hSkill;
	int nOther;
	int nLevel;
	int nMax;
	int nPets;
	int i;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->pettype <= 0 || ptSkill->pettype >= sgptDataTables->nNumPetTypes)
		return;
	ptPetType = PetTypesGetRec(ptSkill->pettype);
	if (ptPetType == NULL)
		return;
	nMax = 0;
	for (i = 0; i < ptPetType->nNumSkills; i++)
	{
		nOther = ptPetType->anSkills[i];
		ptOther = SkillsGetRec(nOther);
		if (ptOther == NULL)
			continue;
		hSkill = SkillsFindByKeyAnyItem(hUnit, nOther);
		if (hSkill == NULL)
			continue;
		nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
		nPets = 0;
		if (nLevel > 0)
		{
			nPets = SkillsCalcSkillsFormula(hUnit, ptOther->petmax, nOther, nLevel);
			if (nPets < 1)
				nPets = 1;
		}
		if (nPets > nMax)
			nMax = nPets;
	}
	PlayerPetsSetMax(ptGame, hUnit, ptSkill->pettype, nMax);
}

__inline BOOL SkillsUseCharge(GAME *ptGame, void *hSkill, UNIT *hUnit, int nItemId)
{
	UNIT *hItem;
	void *ptList;
	int nSkill;
	int nLevel;
	int nCharges;
	int nMaxCharges;
	int nPacked;
	int nLayer;

	hItem = SUnitFind(ptGame, UNIT_ITEM, nItemId);
	if (hItem == NULL)
		return FALSE;
#line 892
	nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 0);
	nCharges = 0;
	ptList = 0;
	if (!ITEMSGetCharges(hItem, nSkill, nLevel, &nCharges, (STATLIST **)&ptList) || nCharges <= 0)
		return FALSE;
	nLayer = (nSkill << sgptDataTables->nStuffBits) + (nLevel & sgptDataTables->nStuffMask);
	nPacked = StatsListGetValueA(ptList, STATS_CHARGEDSKILL_FIRST, nLayer);
	if (!nPacked)
		return FALSE;
	nMaxCharges = nPacked >> 8;
	--nCharges;
	if (nMaxCharges <= 0 || nMaxCharges > 255)
		return FALSE;
	nCharges = min(max(nCharges, 0), nMaxCharges);
	nPacked = (nMaxCharges << 8) + (nCharges & 255);
	StatsListSetValueForUnitB(ptList, STATS_CHARGEDSKILL_FIRST, nPacked, nLayer, hItem);
#line 927
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_CHARGEDSKILL_FIRST, nPacked, nLayer);
	return TRUE;
}

BOOL __fastcall SkillsUseMana(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptData;
	void *hSkill;
	int nItemId;
	int nMana;
	int nMinMana;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return TRUE;
	hSkill = UnitGetSkillThirdCached(hUnit);
#line 949
	if (hSkill && SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) == nSkill)
	{
		nItemId = SkillsGetNodeItemId(hSkill);
		if (nItemId != -1)
			return SkillsUseCharge(ptGame, hSkill, hUnit, nItemId);
	}
	ptData = SkillsGetRec(nSkill);
	if (ptData == NULL)
		return FALSE;
	if (!ptData->mana && !ptData->lvlmana)
		return FALSE;
	nLevel = nLevel - 1 >= 0 ? nLevel - 1 : 0;
	nMana = (ptData->lvlmana * nLevel + ptData->mana) << ptData->manashift;
	nMinMana = ptData->minmana << 8;
	if (nMinMana > nMana)
		nMana = nMinMana;
	if (StatsGetState(hUnit, STATE_BLOOD_MANA))
		return SkillsSpendLife(hUnit, nMana);
	if (StatsUnitGetValue(hUnit, STATS_MANA, 0) < nMana)
		return FALSE;
	StatsUnitAddValue(hUnit, STATS_MANA, -nMana, 0);
	return TRUE;
}

BOOL __fastcall SkillsSpendMana(UNIT *hUnit, int nMana)
{
	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return TRUE;
	if (StatsGetState(hUnit, STATE_BLOOD_MANA))
		return SkillsSpendLife(hUnit, nMana);
	if (StatsUnitGetValue(hUnit, STATS_MANA, 0) < nMana)
		return FALSE;
	StatsUnitAddValue(hUnit, STATS_MANA, -nMana, 0);
	return TRUE;
}

BOOL __fastcall SkillsHasMana(UNIT *hUnit)
{
	SKILLSTXT *ptData;
	void *hSkill;
	int nLevel;
	int nMana;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return TRUE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	if (SkillsGetNodeItemId(hSkill) != -1)
		return ((SKILLNODE *)hSkill)->nCharges > 0;
	ptData = SkillsGetNodeTypeRecord(hSkill);
	if (ptData == NULL)
		return FALSE;
	nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1) - 1;
	if (nLevel < 0)
		nLevel = 0;
	nMana = (ptData->lvlmana * nLevel + ptData->mana) << ptData->manashift;
	if (ptData->srvdofunc == 116 && StatsUnitTestMatchState(hUnit))
		return TRUE;
	return StatsUnitGetValue(hUnit, STATS_MANA, 0) >= nMana;
}

UNITFINDDATA * __fastcall SkillsFindUnits(GAME *ptGame, UNIT *hUnit, int nRange, int nX, int nY)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA *ptFind;
	GAMEROOM *hRoom;

#line 1093
	ptFind = (UNITFINDDATA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(UNITFINDDATA));
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.dwFlags = 1411;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	hRoom = UnitGetPathRoom(hUnit);
	UnitFindsInit(ptGame->pMemPool, ptFind, hRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(ptFind);
	return ptFind;
}

void __fastcall SkillsFreeUnits(GAME *ptGame, UNITFINDDATA *ptFind)
{
	UnitFindsFreeArray(ptFind);
#line 1119
	D2FREEPOOL(ptGame->pMemPool, ptFind);
}

void __fastcall SkillsStateRemove(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	SUnitEventRemove(SUnitGetGame(hUnit), hUnit, 1, dwState);
	if (SUnitIsDead(hUnit) && StatsUnitTestStateKept(hUnit, dwState))
		return;
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
#line 1151
	UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
	SkillsRefreshUnit(hUnit);
}

__inline MONSTATS2TXT *SkillsGetMonStats2(int nClass)
{
	int nRow;

	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return NULL;
	nRow = sgptDataTables->ptMonsterStats[nClass].MonStatsEx;
	if (nRow < 0 || nRow >= sgptDataTables->nNumMonStats2)
		return NULL;
	return sgptDataTables->ptMonStats2Txt + nRow;
}

void * __fastcall SkillsSetState(SKILLSTATE *ptData)
{
	STATESTXT *ptState;
	MONSTATS *ptMonStats;
	MONSTATS2TXT *ptMonStats2;
	GAME *ptGame;
	UNIT *hTarget;
	void *hList;
	DWORD dwFlags;
	DWORD dwState;
	BOOL bCurse;
	int nResist;
	int nLevel;
	int nEnd;

	hTarget = ptData->hTarget;
	ptGame = SUnitGetGame(hTarget);
	dwState = ptData->dwState;
	ptState = StatesGetRec(dwState);
	if (ptState == NULL)
		return NULL;
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		ptMonStats = MonStatsGetRec(UnitGetClass(hTarget));
		if (ptMonStats == NULL || (ptMonStats->abFlags[1] & gdwBitMasks[0]))
			return NULL;
		ptMonStats2 = SkillsGetMonStats2(UnitGetClass(hTarget));
		if (ptMonStats2 == NULL)
			return NULL;
		if (!(ptMonStats2->abFlags[1] & gdwBitMasks[1]))
			return NULL;
	}
	bCurse = StatsTestStateSharedList(dwState);
	if (bCurse)
	{
		nResist = StatsUnitGetValue(hTarget, STATS_CURSE_RESISTANCE, 0);
		if (nResist >= 100)
			return NULL;
		if (nResist)
			ptData->nDuration -= UnitCalcPercent(ptData->nDuration, nResist, 100);
		if (StatsGetState(hTarget, STATE_ATTRACT))
			return NULL;
	}
	dwFlags = 0;
	if (bCurse)
	{
		dwFlags = 32;
		hList = StatsFindListByMask(hTarget, dwFlags);
	}
	else
		hList = StatsFindListByState(hTarget, dwState);
	if (hList)
	{
		if (StatsGetListState(hList) == ptData->dwState && ptData->nSkill == StatsGetListSkill(hList))
		{
			nLevel = StatsGetListSkillLevel(hList);
			if (ptData->nLevel == nLevel)
			{
				if (ptData->nDuration)
				{
					nEnd = ptGame->nFrame + ptData->nDuration;
					StatsSetListEndFrameSecond(hList, nEnd);
					EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
				}
				return hList;
			}
			if (ptData->nLevel < nLevel)
				return NULL;
		}
		StatsUnitUnlinkList(hTarget, hList);
		StatsListFree(hList);
	}
	UnitRoomAddToChangedList(hTarget);
	StatsUnitSetActiveStateBit(hTarget, dwState, 1);
	nEnd = 0;
	if (ptData->nDuration)
	{
		dwFlags |= 2;
		nEnd = ptGame->nFrame + ptData->nDuration;
		EventAdd(ptGame, ptData->hTarget, EVENT_STATEEND, nEnd, 0, 0);
	}
	if (StatsTestStateOwned(dwState))
		dwFlags |= 2048;
	if (ptState->abFlags[0] & gdwBitMasks[1])
		dwFlags |= 8;
	hList = StatsAllocList(UnitReadMemPool(hTarget), dwFlags, nEnd, UnitGetType(ptData->hSource), UnitGetId(ptData->hSource));
	StatsSetListState(hList, dwState);
	StatsSetListSkill(hList, ptData->nSkill);
	StatsSetListSkillLevel(hList, ptData->nLevel);
	if (ptData->dwStatId != -1)
		StatsListSetValueB(hList, ptData->dwStatId, ptData->nStatValue, 0);
	StatsUnitLinkList(hTarget, hList, TRUE);
	if (ptData->pfnRemove == NULL)
	{
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		return hList;
	}
	StatsSetListRemoveCallback(hList, ptData->pfnRemove);
	return hList;
}

void * __fastcall SkillsSetSkillState(UNIT *hSource, UNIT *hTarget, int nSkill, int nLevel, int nStat, int nState, PFNSTATLISTREMOVED pfnRemove)
{
	SKILLSTATE tData;
	SKILLSTXT *ptSkillsTxt;

	ptSkillsTxt = SkillsGetRec(nSkill);
	memset(&tData, 0, sizeof(SKILLSTATE));
	tData.hSource = hSource;
	tData.hTarget = hTarget;
	tData.nSkill = nSkill;
	tData.nLevel = nLevel;
	tData.nDuration = ptSkillsTxt->Param[1] * nLevel;
	tData.dwStatId = nStat;
	tData.nStatValue = ptSkillsTxt->Param[2] * (nLevel - 1) + ptSkillsTxt->Param[0];
	tData.dwState = nState;
	tData.pfnRemove = pfnRemove;
	if (pfnRemove)
	{
#line 1317
		D2ASSERTCODE(pfnRemove);
	}
	return SkillsSetState(&tData);
}

int __fastcall SkillsUseQuantity(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	int nQuantity;
	int nMaxDurability;
	BOOL bEmpty;

	if (hItem)
	{
		bEmpty = FALSE;
		nQuantity = StatsUnitGetValue(hItem, STATS_QUANTITY, 0) - 1;
		if (nQuantity < 0)
		{
			bEmpty = TRUE;
			nQuantity = 0;
		}
		StatsUnitSetValue(hItem, STATS_QUANTITY, nQuantity, 0);
		ITEMSStartReplenish(ptGame, hItem);
#line 1344
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_QUANTITY, nQuantity, 0);
		nMaxDurability = StatsUnitCalcMaxDurability(hItem);
		if (StatsUnitGetValue(hItem, STATS_DURABILITY, 0) != nMaxDurability)
		{
			StatsUnitSetValue(hItem, STATS_DURABILITY, nMaxDurability, 0);
#line 1350
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_DURABILITY, nMaxDurability, 0);
		}
		PlrModeWearWeapons(ptGame, hUnit);
		if (!bEmpty)
			return nQuantity + 1;
	}
	return 0;
}

UNIT * __fastcall SkillsCreateMissile(GAME *ptGame, int nMissile, UNIT *hUnit, int nSkill, int nLevel, int nOffsetX, int nOffsetY, int nTargetX, int nTargetY, BOOL bUseQuantity)
{
	MISSILECREATE tCreate;
	int nToHit;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS | MISSFLAG_POSITION;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitReadX(hUnit) + nOffsetX;
	tCreate.nY = UnitReadY(hUnit) + nOffsetY;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	if (!nTargetX || !nTargetY)
	{
		if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreate.nDX, &tCreate.nDY))
			return NULL;
	}
	else
	{
		tCreate.nDX = nTargetX;
		tCreate.nDY = nTargetY;
	}
	if (!tCreate.nDX || !tCreate.nDY)
		return NULL;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		nToHit = StatsUnitGetValue(hUnit, STATS_TOHIT, 0);
		if (nToHit)
		{
			tCreate.nToHit = nToHit;
			tCreate.dwFlags |= MISSFLAG_STAT13;
		}
	}
	if (bUseQuantity && UnitGetType(hUnit) == UNIT_PLAYER && SkillsUseThrowQuantity(ptGame, hUnit) <= 0)
		return NULL;
	return MissilesCreate(ptGame, &tCreate);
}

UNIT * __fastcall SkillsCreateMissileAt(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, int nMissile, int nX, int nY)
{
	MISSILECREATE tCreate;

	if (hUnit == NULL)
		return NULL;
	if (!nX && !nY)
	{
		SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
		if (!nX && !nY)
			return NULL;
	}
	if (UnitUtilGetDistance(hUnit, nX, nY) > MAX_MISSILE_DISTANCE)
		return NULL;
	memset(&tCreate, 0, sizeof(MISSILECREATE));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	return MissilesCreate(ptGame, &tCreate);
}

UNIT * __fastcall SkillsThrowMissile(GAME *ptGame, int nMissile, UNIT *hUnit, int nSkill, int nLevel, int nOffsetX, int nOffsetY, int nTargetX, int nTargetY, BOOL bUseQuantity)
{
	MISSILECREATE tCreate;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_ARRIVE | MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	tCreate.nX = UnitReadX(hUnit) + nOffsetX;
	tCreate.nY = UnitReadY(hUnit) + nOffsetY;
	tCreate.eMissile = nMissile;
	if (!nTargetX || !nTargetY)
	{
		if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreate.nDX, &tCreate.nDY))
			return NULL;
	}
	else
	{
		tCreate.nDX = nTargetX;
		tCreate.nDY = nTargetY;
	}
	if (bUseQuantity && UnitGetType(hUnit) == UNIT_PLAYER && SkillsUseThrowQuantity(ptGame, hUnit) <= 0)
		return NULL;
	return MissilesCreate(ptGame, &tCreate);
}

int __fastcall SkillsUseThrowQuantity(GAME *ptGame, UNIT *hUnit)
{
	void *hWeapon;
	void *pInventory;
	void *hItem;
	BOOL bSameHand;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return 0;
	hWeapon = PlayerGetSkillWeapon(hUnit);
	bSameHand = TRUE;
	if (ITEMSIsA(hWeapon, ITEMTYPE_BOW) || ITEMSIsA(hWeapon, ITEMTYPE_CROSSBOW))
		bSameHand = FALSE;
	pInventory = hUnit->ptInventory;
	hItem = INVENTORYGetLocSlot(pInventory, BODYLOC_RARM);
	if (hItem && (!bSameHand || hItem == hWeapon) && (ITEMSGetTypeStackable(hItem) || ITEMSGetTypeThrowable(hItem) || StatsGetTotalValue(hItem, STATS_ITEM_THROWABLE, 0)))
		return SkillsUseQuantity(ptGame, hUnit, (UNIT *)hItem);
	hItem = INVENTORYGetLocSlot(pInventory, BODYLOC_LARM);
	if (hItem && (!bSameHand || hItem == hWeapon) && (ITEMSGetTypeStackable(hItem) || ITEMSGetTypeThrowable(hItem) || StatsGetTotalValue(hItem, STATS_ITEM_THROWABLE, 0)))
		return SkillsUseQuantity(ptGame, hUnit, (UNIT *)hItem);
	return 0;
}

BOOL __fastcall SkillsHasThrowQuantity(UNIT *hUnit)
{
	void *hWeapon;
	void *pInventory;
	void *hItem;
	void *hOther;
	void *hSkill;
	BOOL bSameHand;

	if (hUnit == NULL)
		return FALSE;
	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return TRUE;
	hWeapon = PlayerGetSkillWeapon(hUnit);
	if (hWeapon == NULL)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	bSameHand = TRUE;
	if (ITEMSGetShoots(hWeapon))
	{
		bSameHand = FALSE;
#line 1594
		if (!SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) && StatsGetTotalValue(hWeapon, STATS_ITEM_MAGICARROW, 0))
			return TRUE;
	}
	pInventory = hUnit->ptInventory;
	if (pInventory == NULL)
		return FALSE;
	hItem = INVENTORYGetLocSlot(pInventory, BODYLOC_RARM);
	if (hItem && (!bSameHand || hItem == hWeapon) && (ITEMSGetTypeStackable(hItem) || ITEMSGetTypeThrowable(hItem) || StatsGetTotalValue(hItem, STATS_ITEM_THROWABLE, 0)))
		return ITEMSValidateQuantity(hItem);
	hOther = INVENTORYGetLocSlot(pInventory, BODYLOC_LARM);
	if (hOther && (!bSameHand || hOther == hWeapon) && (ITEMSGetTypeStackable(hOther) || ITEMSGetTypeThrowable(hOther) || StatsGetTotalValue(hOther, STATS_ITEM_THROWABLE, 0)))
		return ITEMSValidateQuantity(hOther);
	return FALSE;
}

void __fastcall SkillsThrowDamage(UNIT *hUnit, UNIT *hMissile, UNIT *hItem)
{
	int nToHit;
	int nBonus;
	int nPercent;

	if (hUnit == NULL || hMissile == NULL || hItem == NULL)
		return;
	nToHit = StatsUnitGetValue(hMissile, STATS_TOHIT, 0);
	nBonus = SkillsGetItemSkillValue(hUnit, hItem, 0, 0, NULL);
	StatsUnitSetValue(hMissile, STATS_TOHIT, nBonus + nToHit, 0);
	nPercent = SkillsGetItemSkillValue(hUnit, hItem, 0, 1, NULL);
	StatsUnitAddValue(hMissile, STATS_DAMAGEPERCENT, nPercent, 0);
}

void __fastcall SkillsTransmogrify(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	if (hUnit)
		hUnit->dwFlags &= ~64;
	if (hItem && ITEMSModeTransmogrify(ptGame, hUnit, hItem))
		SUnitSetEvent(hUnit, 4, hUnit);
#line 1705
	SCmdSendSpellIcon(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), NULL, 255, 1, 0, 65535);
}

BOOL __fastcall SkillsIsClassSkill(UNIT *hUnit, int nSkillId)
{
	SKILLSTXT *ptSkill;

	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		ptSkill = SkillsGetRec(nSkillId);
		if (ptSkill)
			return ptSkill->charclass == UnitGetClass(hUnit);
	}
	return FALSE;
}

void __fastcall SkillsStartSkillDelay(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nDelay;

	ptSkill = SkillsGetRec(nSkillId);
	if (ptSkill == NULL)
		return;
	nDelay = SkillsCalcSkillsFormula(hUnit, ptSkill->Delay, nSkillId, nLevel);
	if (nDelay > 0)
		SkillsStartDelay(ptGame, hUnit, nDelay);
}

static void __fastcall SkillsStartDelay(GAME *ptGame, UNIT *hUnit, int nDelay)
{
	void *hList;
	int nEnd;

	nEnd = ptGame->nFrame + nDelay;
	if (UnitGetType(hUnit) != UNIT_PLAYER || !nDelay)
		return;
	hList = StatsFindListByState(hUnit, STATE_SKILLDELAY);
	if (hList == NULL)
	{
		hList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList == NULL)
			return;
		StatsSetListState(hList, STATE_SKILLDELAY);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList, TRUE);
		StatsUnitSetActiveStateBit(hUnit, STATE_SKILLDELAY, 1);
	}
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd, 0, 0);
}

BOOL __fastcall SkillsEndStateGroup(UNIT *hUnit, int nState, BOOL fAll)
{
	STATESTXT *ptState;
	void *hList;
	BOOL bFound;
	int nStates;
	int nGroup;
	int i;

	ptState = StatesGetRec(nState);
	if (ptState == NULL || !ptState->group)
		return FALSE;
	bFound = FALSE;
	nGroup = ptState->group;
	nStates = sgptDataTables->nNumStates;
	for (i = 0; i < nStates; i++)
	{
		if (i == nState && !fAll)
			continue;
		if (StatesGetRec(i)->group != nGroup)
			continue;
		if (!StatsGetState(hUnit, i))
			continue;
		bFound = TRUE;
		StatsUnitSetActiveStateBit(hUnit, i, 0);
		hList = StatsFindListByState(hUnit, i);
		if (hList)
		{
			StatsUnitUnlinkList(hUnit, hList);
			StatsListFree(hList);
		}
	}
	return bFound;
}

void __fastcall SkillsSetElemLength(UNIT *hUnit, DAMAGE *ptDamage, int nLength, int nSkill)
{
	SKILLSTXT *ptSkill;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	switch (ptSkill->EType)
	{
	case 4:
		ptDamage->nColdLength = nLength;
		break;
	case 5:
		ptDamage->nPoisonLength = nLength;
		break;
	case 9:
		ptDamage->nStunLength = nLength;
		break;
	case 11:
		ptDamage->nBurnLength = nLength;
		break;
	case 12:
		ptDamage->nFreezeLength = nLength;
		break;
	}
}

void __fastcall SkillsAddElemDamage(UNIT *hUnit, DAMAGE *ptDamage, int nElement, int nDamage, int nLength, int *pnOverlay, int *pnElement)
{
	int nOverlay;

	if (nElement == 10)
	{
		nElement = sganElements[SeedRoll(&hUnit->tSeed, 4)];
		if (nLength <= 0)
			nLength = 50;
		if (pnElement)
			*pnElement = nElement;
	}
	nOverlay = -1;
	switch (nElement)
	{
	case 1:
		ptDamage->nFireDamage += nDamage;
		ptDamage->dwHitClass = 32;
		nOverlay = 39;
		break;
	case 2:
		ptDamage->nLightningDamage += nDamage;
		ptDamage->dwHitClass = 64;
		nOverlay = 41;
		break;
	case 3:
		ptDamage->nMagicDamage += nDamage;
		nOverlay = 37;
		break;
	case 4:
		ptDamage->nColdDamage += nDamage;
		ptDamage->nColdLength = nLength;
		ptDamage->dwHitClass = 48;
		nOverlay = 43;
		break;
	case 5:
		ptDamage->nPoisonDamage += nDamage;
		ptDamage->nPoisonLength = nLength;
		ptDamage->dwHitClass = 80;
		nOverlay = 45;
		break;
	case 6:
		ptDamage->nLifeDrain += nDamage;
		break;
	case 7:
		ptDamage->nManaDrain += nDamage;
		break;
	case 8:
		ptDamage->nStaminaDrain += nDamage;
		break;
	case 9:
		ptDamage->nStunLength += nDamage + nLength;
		ptDamage->dwHitClass = 96;
		break;
	case 11:
		ptDamage->nBurnDamage += nDamage;
		ptDamage->nBurnLength = nLength;
		break;
	case 12:
		ptDamage->nColdDamage += nDamage;
		ptDamage->nFreezeLength = nLength;
		ptDamage->dwHitClass = 48;
		nOverlay = 43;
		break;
	default:
		ptDamage->nPhysicalDamage += nDamage;
		break;
	}
	if (pnOverlay)
		*pnOverlay = nOverlay;
}

BOOL __fastcall SkillsAttackStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	hUnit->nAnimPos = (UnitGetWClassModeValue(hUnit) << 8);
	if (StatsUnitTestStateFlag(hUnit, STATESTXT_FLAG_meleeonly))
		return SkillsWerewolfAttackStart(ptGame, hUnit, nLevel);
	if (COMPOSITIsRangedAttack(hUnit) && !SkillsHasThrowQuantity(hUnit))
	{
		PlrModeWearWeapons(ptGame, hUnit);
		PlrModeBreakItems(ptGame, hUnit);
		return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall SkillsThrowStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	if (!SkillsHasThrowQuantity(hUnit))
	{
		PlrModeWearWeapons(ptGame, hUnit);
		PlrModeBreakItems(ptGame, hUnit);
		return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SkillsKickStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = 9;
	tDamage.dwFlags0 = 2;
	tDamage.nPhysicalDamage = ptSkill->MinDam << ptSkill->HitShift;
	tDamage.dwHitClass = 1;
	DmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	return TRUE;
}

BOOL __fastcall SkillsUnsummonStart(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	PETTYPETXT *ptPetType;
	UNIT *hTarget;
	void *hSkill;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	if (UnitGetType(hTarget) != UNIT_MONSTER)
		return FALSE;
	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return FALSE;
	if (AiGetOwner(hTarget) != hUnit)
		return FALSE;
	ptPetType = PetTypesGetRec(PlayerPetsGetType(hUnit, UnitGetId(hTarget)));
	if (ptPetType == NULL)
		return FALSE;
	if (!(ptPetType->abFlags[0] & gdwBitMasks[3]))
		return FALSE;
	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, UnitGetId(hTarget));
	return TRUE;
}

BOOL __fastcall SkillsAttack(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	DAMAGE *ptDamage;
	void *hWeapon;
	int nMissile;

	SkillsSetDone(hUnit);
	hWeapon = PlayerGetSkillWeapon(hUnit);
	if (hWeapon && ITEMSGetType(hWeapon) == ITEMTYPE_THROWNPOTION)
		return FALSE;
	if (COMPOSITIsRangedAttack(hUnit))
	{
		nMissile = SkillsGetRangedAttackCost(hUnit, &nLevel);
		if (nMissile != MISSILE_MAGICARROW)
			SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, TRUE);
		else
			SkillsCreateMissile(ptGame, MISSILE_MAGICARROW, hUnit, nSkill, nLevel, 0, 0, 0, 0, FALSE);
		return TRUE;
	}
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = DmgHit(ptGame, hUnit, hTarget, StatsUnitGetValue(hUnit, STATS_PROGRESSIVE_TOHIT, 0), 0);
	tDamage.dwFlags0 |= 2;
	SkillsAssChargePercent(hUnit, &tDamage);
	DmgRoll(ptGame, hUnit, hTarget, &tDamage, 0, 128);
	SkillsAssChargeDamage(hUnit, &tDamage);
	DmgHold(ptGame, hUnit, hTarget, &tDamage, 128);
	if (StatsUnitTestStateFlag(hUnit, STATESTXT_FLAG_meleeonly))
		return SkillsUseHit(ptGame, hUnit, nLevel);
	ptDamage = SUnitDmgFindHeld(hUnit, hTarget);
	if (ptDamage)
		SkillsAssChargeRelease(ptGame, hUnit, ptDamage);
	SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	return TRUE;
}

BOOL __fastcall SkillsMeleeHit(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	DAMAGE *ptDamage;
	void *hList;
	int nLength;
	int nEnd;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (ptSkill->srvoverlay > 0 && ptSkill->srvoverlay <= sgptDataTables->nNumOverlays)
	{
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget == NULL)
			return FALSE;
		ptDamage = SUnitDmgFindHeld(hUnit, hTarget);
		if (ptDamage == NULL)
			return TRUE;
		if (ptDamage->wFlags & 1)
			UnitAddAnimOverlay(hTarget, ptSkill->srvoverlay, 0);
	}
	if (ptSkill->auratargetstate >= 0 && ptSkill->auratargetstate < sgptDataTables->nNumStates)
	{
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget == NULL)
			return FALSE;
		ptDamage = SUnitDmgFindHeld(hUnit, hTarget);
		if (ptDamage == NULL)
			return TRUE;
		if (ptDamage->wFlags & 1)
		{
			nLength = SkillsCalcSkillsFormula(hUnit, ptSkill->auralencalc, nSkill, nLevel);
			if (nLength < 1)
				nLength = 1;
			nEnd = ptGame->nFrame + nLength;
			hList = StatsFindListByState(hTarget, ptSkill->auratargetstate);
			if (hList == NULL)
			{
				hList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hTarget), UnitGetId(hTarget));
				if (hList == NULL)
					return TRUE;
			}
			EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
			StatsUnitSetActiveStateBit(hTarget, ptSkill->auratargetstate, 1);
			StatsSetListState(hList, ptSkill->auratargetstate);
			StatsUnitLinkList(hTarget, hList, TRUE);
			StatsSetListRemoveCallback(hList, SkillsStateRemove);
			SkillsSetAuraStats(hTarget, hList, ptSkill, nSkill, nLevel);
		}
	}
	if (ptSkill->aurastate > 0 && ptSkill->aurastate < sgptDataTables->nNumStates)
	{
		hList = StatsFindListByState(hUnit, ptSkill->aurastate);
		if (hList == NULL)
		{
			hList = StatsAllocList(ptGame->pMemPool, 4, 0, UnitGetType(hUnit), UnitGetId(hUnit));
			if (hList == NULL)
				return TRUE;
			StatsSetListState(hList, ptSkill->aurastate);
			StatsUnitLinkList(hUnit, hList, TRUE);
			StatsSetListRemoveCallback(hList, SkillsStateRemove);
		}
		StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 1);
		SkillsSetAuraStats(hUnit, hList, ptSkill, nSkill, nLevel);
	}
	return SkillsUseHit(ptGame, hUnit, nLevel);
}

BOOL __fastcall SkillsUnsummon(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *hSkill;

	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
	PlayerPetsRemove(ptGame, hUnit, SkillsGetNodeScratchC(hSkill), TRUE);
	return TRUE;
}

BOOL __fastcall SkillsThrow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *pInventory;
	void *hItem;
	int nBodyLoc;
	int nFound;
	int nMissile;
	UNIT *hMissile;

	pInventory = hUnit->ptInventory;
	if (pInventory == NULL)
		return FALSE;
	hItem = 0;
	if (INVENTORYGetWeapon(pInventory, (UNIT **)&hItem, &nBodyLoc, &nFound))
	{
		if (!nFound)
		{
			if (nBodyLoc == BODYLOC_LARM)
				hItem = INVENTORYGetLocSlot(pInventory, BODYLOC_RARM);
			else
				hItem = INVENTORYGetLocSlot(pInventory, BODYLOC_LARM);
		}
		if (!ITEMSGetTypeThrowable(hItem) && !StatsGetTotalValue(hItem, STATS_ITEM_THROWABLE, 0))
			return FALSE;
	}
	if (hItem == NULL)
		return FALSE;
	hUnit->dwFlags0 |= 64;
	nMissile = ITEMSGetTypeMissileType(hItem);
	if (ITEMSIsA(hItem, ITEMTYPE_THROWNPOTION))
		hMissile = SkillsThrowMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, TRUE);
	else
		hMissile = SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, TRUE);
	SkillsThrowDamage(hUnit, hMissile, (UNIT *)hItem);
	return TRUE;
}

BOOL __fastcall SkillsLeftHandThrow(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel)
{
	void *pInventory;
	void *hItem;
	int nBodyLoc;
	int nFound;
	int nMissile;
	UNIT *hMissile;

	pInventory = hUnit->ptInventory;
	if (pInventory == NULL)
		return FALSE;
	hItem = 0;
	if (INVENTORYGetWeapon(pInventory, (UNIT **)&hItem, &nBodyLoc, &nFound))
	{
		if (nFound)
		{
			if (nBodyLoc == BODYLOC_LARM)
				hItem = INVENTORYGetLocSlot(pInventory, BODYLOC_RARM);
			else
				hItem = INVENTORYGetLocSlot(pInventory, BODYLOC_LARM);
		}
		if (!ITEMSGetTypeThrowable(hItem) && !StatsGetTotalValue(hItem, STATS_ITEM_THROWABLE, 0))
			return FALSE;
	}
	if (hItem == NULL)
		return FALSE;
	hUnit->dwFlags0 |= 64;
	nMissile = ITEMSGetTypeMissileType(hItem);
	if (ITEMSIsA(hItem, ITEMTYPE_THROWNPOTION))
		hMissile = SkillsThrowMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, TRUE);
	else
		hMissile = SkillsCreateMissile(ptGame, nMissile, hUnit, nSkill, nLevel, 0, 0, 0, 0, TRUE);
	SkillsThrowDamage(hUnit, hMissile, (UNIT *)hItem);
	return TRUE;
}

BOOL __fastcall SkillsStartSkill(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, BOOL fNoCost)
{
	SKILLSTXT *ptSkill;
	GAMEROOM *hRoom;
	DWORD dwMask;
	BOOL bResult;
	int nX;
	int nY;

	if (ptGame == NULL || hUnit == NULL || !UnitGetPathRoom(hUnit))
		return FALSE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!fNoCost && !SkillsHasMana(hUnit))
		return FALSE;
	if (!(ptSkill->abFlags[1] & gdwBitMasks[0]))
	{
		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom == NULL || DungeonRoomIsTown(hRoom))
		{
			UnitSetSkillThirdCached(hUnit, 0);
			if (UnitGetType(hUnit) == UNIT_PLAYER)
				PlrModeStartXY(ptGame, hUnit, NULL, PLRMODE_TOWN_NEUTRAL, 0, 0, TRUE);
			return FALSE;
		}
	}
	if (ptSkill->LineOfSight && SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
	{
		switch (ptSkill->LineOfSight)
		{
		case 1:
			dwMask = 4;
			break;
		case 2:
			dwMask = 7177;
			break;
		case 3:
			dwMask = 384;
			break;
		case 4:
			dwMask = 2052;
			break;
		case 5:
			dwMask = 2053;
			break;
		default:
			return FALSE;
		}
		if (!SkillsAddFieldB(nX, nY, hUnit, dwMask))
			return FALSE;
	}
	if (ptSkill->srvstfunc < 0 || ptSkill->srvstfunc >= NUM_START_FUNCTIONS)
		return FALSE;
	if (!sgapfnSkillStart[ptSkill->srvstfunc])
		bResult = TRUE;
	else
	{
		bResult = sgapfnSkillStart[ptSkill->srvstfunc](ptGame, hUnit, nSkill, nLevel);
		if (bResult && !(ptSkill->abFlags[4] & gdwBitMasks[5]) && !fNoCost)
			SkillsUseMana(ptGame, hUnit, nSkill, nLevel);
	}
	if (bResult && ptSkill->abFlags[0] & gdwBitMasks[6])
		EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, 0);
	return bResult;
}

BOOL __fastcall SkillsDispatch(GAME *ptGame, UNIT *hUnit, int eSkillId, int nLevel, BOOL fPay, BOOL fNotOwn, BOOL fItemEffect)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	GAMEROOM *hRoom;
	BOOL bAlive;
	BOOL bResult;
	int nFunction;
	int nDelay;
	int nOffsetX;
	int nOffsetY;
	int nTargetX;
	int nTargetY;

	if (ptGame == NULL || hUnit == NULL)
		return FALSE;
	bResult = FALSE;
	ptSkill = SkillsGetRec(eSkillId);
	if (ptSkill == NULL)
		return FALSE;
	if (UnitGetType(hUnit) == UNIT_PLAYER || UnitGetType(hUnit) == UNIT_MONSTER)
	{
		bAlive = TRUE;
		hSkill = UnitGetSkillThirdCached(hUnit);
		if (hSkill && !(SkillsGetNodeFlags(hSkill) & 1) && !(ptSkill->abFlags[1] & gdwBitMasks[0]))
		{
			hRoom = UnitGetPathRoom(hUnit);
			if (hRoom == NULL || DungeonRoomIsTown(hRoom))
			{
				UnitSetSkillThirdCached(hUnit, 0);
				if (UnitGetType(hUnit) == UNIT_PLAYER)
					PlrModeStartXY(ptGame, hUnit, NULL, PLRMODE_TOWN_NEUTRAL, 0, 0, TRUE);
				return FALSE;
			}
		}
#line 2881
		if (!fNotOwn && (hSkill == NULL || SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) != eSkillId || SkillsCalcNodeLevel(hUnit, hSkill, 1) <= 0))
		{
			hSkill = SkillsFindByKeyAnyItem(hUnit, eSkillId);
			if (hSkill == NULL || SkillsCalcNodeLevel(hUnit, hSkill, 1) <= 0)
				return FALSE;
		}
	}
	else
		bAlive = FALSE;
	if (ptSkill->srvdofunc < 0 || ptSkill->srvdofunc >= NUM_DO_FUNCTIONS)
		return FALSE;
	if (bAlive && (ptSkill->abFlags[4] & gdwBitMasks[5]) && !SkillsHasMana(hUnit))
		return FALSE;
	nFunction = ptSkill->srvdofunc;
	if (fItemEffect && fNotOwn && (short)ptSkill->itemeffect > 1)
		nFunction = (short)ptSkill->itemeffect;
	if (sgapfnSkillDo[nFunction])
		bResult = sgapfnSkillDo[nFunction](ptGame, hUnit, eSkillId, nLevel);
	if (ptSkill->srvmissile >= 0 && MissilesGetRec(ptSkill->srvmissile))
	{
		hUnit->dwFlags0 |= 64;
		nTargetY = 0;
		nOffsetX = 0;
		nOffsetY = 0;
		nTargetX = 0;
		if (fNotOwn && fItemEffect)
		{
			SkillsGetTargetSpot(ptGame, hUnit, &nOffsetX, &nOffsetY);
			if (nOffsetX && nOffsetY)
			{
			nTargetX = nOffsetX;
			nTargetY = nOffsetY;
			nOffsetX -= UnitReadX(hUnit);
			nOffsetY -= UnitReadY(hUnit);
			nTargetX += nOffsetX;
			nTargetY += nOffsetY;
			}
		}
		if (ptSkill->abFlags[0] & gdwBitMasks[1])
			SkillsThrowMissile(ptGame, ptSkill->srvmissile, hUnit, eSkillId, nLevel, nOffsetX, nOffsetY, nTargetX, nTargetY, FALSE);
		else
			SkillsCreateMissile(ptGame, ptSkill->srvmissile, hUnit, eSkillId, nLevel, nOffsetX, nOffsetY, nTargetX, nTargetY, FALSE);
		bResult = TRUE;
	}
	if (!bResult)
		return FALSE;
	if (!fPay)
		return bResult;
	if (bAlive)
	{
		if (!sgapfnSkillStart[ptSkill->srvstfunc] || (ptSkill->abFlags[4] & gdwBitMasks[5]))
			SkillsUseMana(ptGame, hUnit, eSkillId, nLevel);
		if (ptSkill->abFlags[0] & gdwBitMasks[0])
			SkillsUseThrowQuantity(ptGame, hUnit);
	}
	nDelay = SkillsCalcSkillsFormula(hUnit, ptSkill->Delay, eSkillId, nLevel);
	if (nDelay > 0 && UnitGetType(hUnit) == UNIT_PLAYER)
	{
		if (ptSkill->anim == PLRMODE_SEQUENCE)
		{
			if (!(hUnit->nSeqPos & 0xffffff00))
				SkillsStartDelay(ptGame, hUnit, nDelay);
		}
		else
			SkillsStartDelay(ptGame, hUnit, nDelay);
	}
	return bResult;
}

__inline BOOL SkillsCheckTarget(GAME *ptGame, UNIT *hUnit, int nSkill)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
		return TRUE;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if ((ptSkill->abFlags[2] & gdwBitMasks[4]) && !SUnitIsHostile(ptGame, hUnit, hTarget) && !SUnitIsTargetPet(ptGame, hUnit, hTarget, nSkill) && !SUnitIsTargetAlly(ptGame, hUnit, hTarget, nSkill))
		return FALSE;
	if (!UnitReadFlag0(hTarget, 2))
		UnitSetTarget(hUnit, 0);
	else if (UnitGetType(hTarget) == UNIT_MONSTER && UnitGetMode(hTarget) == MONMODE_DEAD)
	{
		if (!(ptSkill->abFlags[3] & gdwBitMasks[0]))
			UnitSetTarget(hUnit, 0);
	}
	else if (ptSkill->abFlags[3] & gdwBitMasks[0])
		UnitSetTarget(hUnit, 0);
	return TRUE;
}

BOOL __fastcall SkillsStart(GAME *ptGame, UNIT *hUnit)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	UNIT *hTarget;
	int nSkillId;
	DWORD dwLevel;
	int nItemId;
	DWORD dwItemSkill;
	int nCharges;
	BOOL bResult;

	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return FALSE;
#line 3065
	nSkillId = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	if (!SkillsCheckTarget(ptGame, hUnit, nSkillId))
	{
		if (UnitGetType(hUnit) == UNIT_PLAYER)
			PlrModeStartXY(ptGame, hUnit, NULL, PLRMODE_TOWN_NEUTRAL, 0, 0, TRUE);
		return FALSE;
	}
	dwLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
	if (SkillsGetNodeItemData(hSkill, &nItemId, &dwItemSkill, &dwLevel, &nCharges) && !nCharges)
		return FALSE;
	ptSkill = SkillsGetRec(nSkillId);
	if (ptSkill == NULL)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && !(ptSkill->abFlags[3] & gdwBitMasks[2]) && SUnitIsTargetAlly(ptGame, hUnit, hTarget, nSkillId))
		return FALSE;
	if (!(ptSkill->abFlags[1] & gdwBitMasks[0]) && DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
	{
		UnitSetSkillThirdCached(hUnit, 0);
		switch (UnitGetType(hUnit))
		{
		case UNIT_PLAYER:
			PlrModeStartXY(ptGame, hUnit, NULL, PLRMODE_TOWN_NEUTRAL, 0, 0, TRUE);
			break;
		case UNIT_MONSTER:
			return FALSE;
		}
		return FALSE;
	}
	bResult = SkillsStartSkill(ptGame, hUnit, nSkillId, dwLevel, FALSE);
	if (UnitGetType(hUnit) == UNIT_PLAYER && !bResult)
		PlrModeStartXY(ptGame, hUnit, NULL, PLRMODE_TOWN_NEUTRAL, 0, 0, TRUE);
	return bResult;
}

int __fastcall SkillsGetPeriodFrame(GAME *ptGame, UNIT *hUnit, SKILLSTXT *ptSkill, int nSkill, int nLevel)
{
	int nDelay;

	nDelay = SkillsCalcSkillsFormula(hUnit, ptSkill->perdelay, nSkill, nLevel);
	if (nDelay <= 5)
		nDelay = 5;
	return (ptGame->nFrame + nDelay - 1) / nDelay * nDelay + 1;
}

BOOL __fastcall SkillsSetPeriodic(GAME *ptGame, UNIT *hUnit, int nSkill, int nLevel, BOOL fRightSkill)
{
	SKILLSTXT *ptSkill;
	int nFrame;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!(ptSkill->abFlags[0] & gdwBitMasks[6]) && !(ptSkill->abFlags[0] & gdwBitMasks[5]))
		return FALSE;
	nFrame = SkillsGetPeriodFrame(ptGame, hUnit, ptSkill, nSkill, nLevel);
	if (fRightSkill)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, -1);
		EventAdd(ptGame, hUnit, EVENT_PERIODIC, nFrame, -1, 0);
	}
	else
	{
		EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, nSkill);
		EventAdd(ptGame, hUnit, EVENT_PERIODIC, nFrame, nSkill, nLevel);
	}
	return TRUE;
}

BOOL __fastcall SkillsSetItemAura(GAME *ptGame, UNIT *hUnit, int nItemId, int nSkill, int nLevel, BOOL fRightSkill)
{
	SKILLSTXT *ptSkill;
	int nFrame;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	if (!(ptSkill->abFlags[0] & gdwBitMasks[6]) && !(ptSkill->abFlags[0] & gdwBitMasks[5]))
		return FALSE;
	nFrame = SkillsGetPeriodFrame(ptGame, hUnit, ptSkill, nSkill, nLevel);
	if (fRightSkill)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, -1);
		EventAdd(ptGame, hUnit, EVENT_PERIODIC, nFrame, -1, 0);
	}
	else
	{
		EventRemoveByType(ptGame, hUnit, EVENT_AURA, nItemId);
		EventAdd(ptGame, hUnit, EVENT_AURA, nFrame, nItemId, nSkill);
	}
	return TRUE;
}

void __fastcall SkillsUse(GAME *ptGame, UNIT *hUnit)
{
	void *hSkill;
	int nSkillId;
	int nLevel;

	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill == NULL)
		return;
#line 3229
	nSkillId = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
	SkillsDispatch(ptGame, hUnit, nSkillId, nLevel, TRUE, FALSE, FALSE);
	SkillsSetPeriodic(ptGame, hUnit, nSkillId, nLevel, FALSE);
}

void __fastcall SkillsEventPeriodic(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	void *hList;
	int nSkillId;
	int nLevel;
	int nListLevel;

	if (dwArg1 == -1)
	{
		hSkill = UnitGetRightSkill(hUnit);
		if (hSkill)
		{
#line 3253
			nSkillId = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
			nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
			ptSkill = SkillsGetRec(nSkillId);
			if (ptSkill && (ptSkill->abFlags[0] & gdwBitMasks[5]) && !SUnitIsDead(hUnit))
			{
				SkillsDispatch(ptGame, hUnit, nSkillId, nLevel, TRUE, FALSE, FALSE);
				SkillsSetPeriodic(ptGame, hUnit, nSkillId, nLevel, TRUE);
				return;
			}
		}
		EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, -1);
		return;
	}
	nSkillId = dwArg1;
	if (nSkillId <= 0)
		return;
	ptSkill = SkillsGetRec(nSkillId);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, nSkillId);
		return;
	}
	if (!StatsGetState(hUnit, ptSkill->aurastate))
	{
		EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, nSkillId);
		return;
	}
	hList = StatsFindListByState(hUnit, ptSkill->aurastate);
	if (hList == NULL)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, nSkillId);
		return;
	}
	nListLevel = StatsListGetValueA(hList, STATS_MODIFIERLIST_LEVEL, 0);
	if (SkillsFindByKeyAnyItem(hUnit, nSkillId) && nSkillId == StatsListGetValueA(hList, STATS_MODIFIERLIST_SKILL, 0))
	{
		SkillsDispatch(ptGame, hUnit, nSkillId, nListLevel, TRUE, FALSE, FALSE);
		SkillsSetPeriodic(ptGame, hUnit, nSkillId, nListLevel, FALSE);
	}
	else
		EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, nSkillId);
}

void __fastcall SkillsEventAura(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	SKILLSTXT *ptSkill;
	int nSkillId;
	int nLevel;

	nSkillId = dwArg2;
	ptSkill = SkillsGetRec(nSkillId);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_AURA, dwArg1);
		return;
	}
	if (SUnitIsDead(hUnit))
	{
		EventRemoveByType(ptGame, hUnit, EVENT_AURA, dwArg1);
		return;
	}
	nLevel = StatsUnitGetValue(hUnit, STATS_ITEM_AURA, nSkillId);
	if (nLevel <= 0)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_AURA, dwArg1);
		return;
	}
	SkillsDispatch(ptGame, hUnit, nSkillId, nLevel, TRUE, TRUE, FALSE);
	SkillsSetItemAura(ptGame, hUnit, dwArg1, nSkillId, nLevel, FALSE);
}

void *__fastcall SkillsAddNode(UNIT *hUnit, int nSkillId);

BOOL __fastcall SkillsAdd(UNIT *hUnit, int nSkill)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	DWORD dwState;
	int nPoints;
	int nLevel;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return FALSE;
	nPoints = 1;
	if (ptSkill->skpoints != -1)
	{
		nLevel = 0;
		hSkill = SkillsFindByKey(hUnit, nSkill, -1);
		if (hSkill)
			nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
		nPoints = SkillsCalcSkillsFormula(hUnit, ptSkill->skpoints, nSkill, nLevel);
	}
	if (StatsUnitGetBaseValue(hUnit, STATS_NEWSKILLS, 0) < nPoints)
		return FALSE;
	StatsUnitAddValue(hUnit, STATS_NEWSKILLS, -nPoints, 0);
	hSkill = SkillsAddNode(hUnit, nSkill);
	if (hSkill == NULL)
	{
		StatsUnitAddValue(hUnit, STATS_NEWSKILLS, nPoints, 0);
		return FALSE;
	}
	nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 0);
#line 3437
	SCmdSendSkill(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit, (WORD)nSkill, (BYTE)nLevel, 0);
	dwState = SkillsLookupKeyAFromKeyB(nSkill);
	if (dwState)
		StatsUnitSetActiveStateBit(hUnit, dwState, 1);
	SkillsUpdatePassive(hUnit, nSkill);
	return TRUE;
}

__inline void SkillsStartAura(GAME *ptGame, UNIT *hUnit, int nSkill)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	void *hList;
	int nLevel;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || !(ptSkill->abFlags[0] & gdwBitMasks[5]) || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return;
	hSkill = SkillsFindByKeyAnyItem(hUnit, nSkill);
	if (hSkill == NULL)
		return;
	nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
	if (nLevel <= 0)
		return;
	if (ptSkill->abFlags[1] & gdwBitMasks[7])
		SkillsDispatch(ptGame, hUnit, nSkill, nLevel, TRUE, FALSE, FALSE);
	else
	{
		StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 1);
		hList = StatsFindListByState(hUnit, ptSkill->aurastate);
		if (hList == NULL)
			hList = StatsAllocList(UnitReadMemPool(hUnit), 0, 0, UnitGetType(hUnit), UnitGetId(hUnit));
		if (hList)
		{
			StatsSetListState(hList, ptSkill->aurastate);
			StatsSetListSkill(hList, nSkill);
			StatsSetListSkillLevel(hList, nLevel);
			StatsUnitLinkList(hUnit, hList, TRUE);
			StatsListSetValueB(hList, STATS_MODIFIERLIST_SKILL, nSkill, 0);
			StatsListSetValueB(hList, STATS_MODIFIERLIST_LEVEL, nLevel, 0);
		}
	}
	SkillsSetPeriodic(ptGame, hUnit, nSkill, nLevel, TRUE);
}

void __fastcall SkillsSetCurrent(UNIT *hUnit, BOOL fLeft, int nSkill, int nItemId)
{
	SKILLSTXT *ptSkill;
	void *hSkill;
	void *hOldSkill;
	void *hList;

	if (nSkill == SKILL_LEFT_HAND_SWING)
		return;
	if (!fLeft && StatsGetState(hUnit, STATE_NOMANAREGEN))
		StatsUnitSetActiveStateBit(hUnit, STATE_NOMANAREGEN, 0);
	hSkill = SkillsFindByKey(hUnit, nSkill, nItemId);
	if (hSkill == NULL)
		return;
	hOldSkill = 0;
	if (fLeft)
		SkillsCacheLeftSkill(hUnit, nSkill, nItemId);
	else
	{
		hOldSkill = UnitGetRightSkill(hUnit);
		SkillsCacheRightSkill(hUnit, nSkill, nItemId);
	}
	nItemId = -1;
	SkillsGetNodeItemData(hSkill, &nItemId, 0, 0, 0);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
#line 3493
		SCmdSendCurrentSkill(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), fLeft, (WORD)nSkill, nItemId);
	if (fLeft)
		return;
	if (hOldSkill)
	{
#line 3501
		ptSkill = SkillsGetRec(SkillsGetNodeType(hOldSkill, D2_THIS_FILE, __LINE__));
		if (ptSkill && (ptSkill->abFlags[0] & gdwBitMasks[5]))
		{
			if (ptSkill->aurastate >= 0 || ptSkill->aurastate < sgptDataTables->nNumStates)
			{
				hList = StatsFindListByState(hUnit, ptSkill->aurastate);
				if (hList)
				{
					StatsUnitUnlinkList(hUnit, hList);
					StatsListFree(hList);
				}
				StatsUnitSetActiveStateBit(hUnit, ptSkill->aurastate, 0);
			}
			EventRemoveByType(SUnitGetGame(hUnit), hUnit, EVENT_PERIODIC, -1);
		}
	}
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill->abFlags[0] & gdwBitMasks[5])
		SkillsStartAura(SUnitGetGame(hUnit), hUnit, nSkill);
}

UNIT * __fastcall SkillsOpenPortalEnd(GAME *ptGame, UNIT *hPortal, int nLevelId, int nLevelFrom)
{
	GAMECOORD tCoord;
	GAMEROOM *hStart;
	GAMEROOM *hRoomDest;
	UNIT *hOther;
	int nX;
	int nY;
	int eLevelIdLocal;
	BYTE bAct;
	BYTE bFlags;

	bAct = DrlgGetActNum(nLevelId);
	hRoomDest = DungeonGetActStartRoom(ptGame->ptAct[bAct], nLevelId, 11, &nX, &nY, 3);
	hStart = hRoomDest;
	GameRespawnRoom(ptGame, hRoomDest);
	if (hRoomDest == NULL)
	{
		DungeonRoomAddNode(UnitGetPathRoom(hPortal), 2, UnitGetId(hPortal));
		SUnitFree(ptGame, hPortal);
		return NULL;
	}
	tCoord.dwX = nX;
	tCoord.dwY = nY;
	if (QuestsPortalSpot(ptGame, &tCoord, nLevelFrom, &hRoomDest))
		hRoomDest = RoomFindAt(hRoomDest, tCoord.dwX, tCoord.dwY);
	if (hRoomDest == NULL)
	{
		hRoomDest = hStart;
		tCoord.dwX = nX;
		tCoord.dwY = nY;
	}
	hRoomDest = CollisnFindSpawnPointStep(hRoomDest, &tCoord, 3, 48657, 5);
	if (hRoomDest == NULL)
	{
		hRoomDest = DungeonGetActStartRoom(ptGame->ptAct[bAct], nLevelId, 11, &nX, &nY, 3);
		if (hRoomDest == NULL)
			hRoomDest = hStart;
	}
#line 3586
	D2ASSERT(hRoomDest);
	nX = tCoord.dwX;
	nY = tCoord.dwY;
	hOther = SUnitCreate(UNIT_OBJECT, UnitGetClass(hPortal), nX, nY, ptGame, hRoomDest, 1, 2, 0);
	if (hOther == NULL)
	{
		DungeonRoomAddNode(UnitGetPathRoom(hPortal), 2, UnitGetId(hPortal));
		SUnitFree(ptGame, hPortal);
		return NULL;
	}
	eLevelIdLocal = DungeonRoomGetLevelId(UnitGetPathRoom(hPortal));
#line 3609
	D2ASSERT(eLevelIdLocal <= 255);
	hOther->uTypeData.ptObjectData->bKind = (BYTE)eLevelIdLocal;
	bFlags = (BYTE)(UnitGetObjectFlags(hOther) | 3);
	UnitSetObjectFlags(hOther, bFlags);
	UnitSetMode(hOther, 2);
	SUnitLinkPortals(hPortal, hOther);
	UnitSetLinkedUnit(hPortal, hOther);
	UnitSetLinkedUnit(hOther, hPortal);
	return hOther;
}

BOOL __fastcall SkillsOpenPortal(GAME *ptGame, UNIT *hOwner, GAMEROOM *hRoom, int nX, int nY, int nLevelId, UNIT **phPortal, int nClassId, BOOL fExact)
{
	COLPOINT tPoint;
	UNIT *hPortal;
	GAMEROOM *hNear;
	int nPosX;
	int nPosY;
	UNIT *hOther;
	int eLevelIdLocal;
	BYTE bAct;
	BYTE bFlags;

#line 3632
	D2ASSERT(hRoom);
	if (phPortal)
		*phPortal = NULL;
	if (hOwner && DungeonRoomIsTown(hRoom) && (nLevelId != LEVEL_ACT_1_MOO_MOO_FARM || nClassId != OBJECT_PERMANENT_TOWN_PORTAL))
	{
		SUnitSetEvent(hOwner, SOUND_SKILLCHANGE, hOwner);
		return FALSE;
	}
	bAct = DrlgGetActNum(nLevelId);
	eLevelIdLocal = DungeonRoomGetLevelId(hRoom);
#line 3651
	D2ASSERT(bAct == DrlgGetActNum ( eLevelIdLocal ));
	tPoint.nX = nX;
	tPoint.nY = nY;
	if (!fExact)
	{
		if (!CollisnFindSpawnPointField(hRoom, &tPoint, &tPoint, 3, 15873, 3073, 0))
			return FALSE;
	}
	nPosX = tPoint.nX;
	nPosY = tPoint.nY;
	hNear = RoomFindAt(hRoom, nPosX, nPosY);
	if (hNear == NULL)
		return FALSE;
	hPortal = SUnitCreate(UNIT_OBJECT, nClassId, nPosX, nPosY, ptGame, hNear, 1, 1, 0);
	if (phPortal)
		*phPortal = hPortal;
	UnitSetMode(hPortal, 1);
	hOther = SkillsOpenPortalEnd(ptGame, hPortal, nLevelId, eLevelIdLocal);
	if (hOther == NULL)
		return FALSE;
	bFlags = (BYTE)(UnitGetObjectFlags(hOther) | 3);
	UnitSetObjectFlags(hOther, bFlags);
	DungeonRoomSetHold(hNear, 0);
	DungeonRoomSetHold(UnitGetPathRoom(hOther), 0);
	return TRUE;
}

BOOL __fastcall SkillsGetTargetSpot(GAME *ptGame, UNIT *hUnit, int *pnX, int *pnY)
{
	UNIT *hTarget;
	void *ptPath;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		*pnX = UnitReadX(hTarget);
		*pnY = UnitReadY(hTarget);
	}
	else
	{
		ptPath = hUnit->ptPath;
		*pnX = PathGetTargetX(ptPath);
		*pnY = PathGetTargetY(ptPath);
	}
	if (*pnX && *pnY)
		return TRUE;
	return FALSE;
}

void __fastcall SkillsStepLengthen(int *pnX, int *pnY)
{
	int nSquare;

	nSquare = *pnY * *pnY + *pnX * *pnX;
	if (nSquare < 4)
	{
		*pnX = *pnX * 4;
		*pnY = *pnY << 2;
		nSquare = *pnY * *pnY + *pnX * *pnX;
	}
	if (nSquare < 16)
	{
		*pnX = *pnX * 2;
		*pnY = *pnY << 1;
	}
}

void __fastcall SkillsStepTurn(int *pnX, int *pnY)
{
	int nX;
	int nY;

	nY = *pnY;
	nX = -*pnX;
	while (nX * nX + nY * nY > 3)
	{
		nY = nY / 2;
		nX = nX / 2;
	}
	*pnX = nY;
	*pnY = nX;
}

void __fastcall SkillsNova(GAME *ptGame, UNIT *hUnit, UNIT *hCentre, int nMissile, int nSkill, int nLevel, int nVelocity)
{
	MISSILECREATE tCreate;
	int i;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL;
	tCreate.nX = UnitReadX(hCentre);
	tCreate.nY = UnitReadY(hCentre);
	tCreate.hSource = hUnit;
	tCreate.eMissile = nMissile;
	tCreate.nSkill = nSkill;
	tCreate.nLevel = nLevel;
	if (nVelocity)
	{
		tCreate.dwFlags |= MISSFLAG_VELOCITY;
		tCreate.nVelocity = nVelocity;
	}
	for (i = 0; i < NUM_NOVA_MISSILES; i++)
	{
		tCreate.nDX = sganNovaX[i];
		tCreate.nDY = sganNovaY[i];
		MissilesCreate(ptGame, &tCreate);
	}
}

void __fastcall SkillsMissileArray(GAME *ptGame, int nMissiles, MISSILECREATE *ptCreate)
{
	int i;
	int j;

#line 3828
	D2ASSERT((nMissiles - 1) / 5 <= MISSILEARRAY_TABLE_LENGTH);
	ptCreate->nDX = sganMissileArrayAxisX[MISSILEARRAY_TABLE_LENGTH];
	ptCreate->nDY = sganMissileArrayAxisY[MISSILEARRAY_TABLE_LENGTH];
	MissilesCreate(ptGame, ptCreate);
	nMissiles--;
	for (i = 0; i < MISSILEARRAY_TABLE_LENGTH; i++)
	{
		if (!nMissiles)
			break;
		for (j = 0; j < 4; j++)
		{
			if (nMissiles <= 0)
				break;
			ptCreate->nDX = sganMissileArrayA[i] * sganMissileArraySignX[j];
			ptCreate->nDY = sganMissileArrayB[i] * sganMissileArraySignY[j];
			MissilesCreate(ptGame, ptCreate);
			ptCreate->nDX = sganMissileArrayB[i] * sganMissileArraySignX[j];
			ptCreate->nDY = sganMissileArrayA[i] * sganMissileArraySignY[j];
			MissilesCreate(ptGame, ptCreate);
			nMissiles -= 2;
		}
		ptCreate->nDX = sganMissileArrayAxisX[i];
		ptCreate->nDY = sganMissileArrayAxisY[i];
		MissilesCreate(ptGame, ptCreate);
		nMissiles--;
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0056d5f0), about 60 lines long: the numbers behind it would differ by more than 24 without it */
BOOL __fastcall SkillsGiveWeapon(GAME *ptGame, UNIT *hUnit, DWORD dwCode)
{
	ITEMCREATE tCreate;
	void *ptInventory;
	UNIT *hRight;
	UNIT *hLeft;
	UNIT *hItem;
	DWORD dwLoc;
	BOOL fEquip;
	BOOL fDone;

	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		ptInventory = hUnit->ptInventory;
		hRight = INVENTORYGetLocSlot(ptInventory, BODYLOC_RARM);
		hLeft = INVENTORYGetLocSlot(ptInventory, BODYLOC_LARM);
		fEquip = FALSE;
		if (hRight == NULL && hLeft == NULL)
		{
			dwLoc = BODYLOC_RARM;
			fEquip = TRUE;
		}
		else if (hRight == NULL && hLeft && !ITEMSGetTypeTwoHanded(hLeft) && !ITEMSIsA(hLeft, ITEMTYPE_WEAPON))
		{
			dwLoc = BODYLOC_RARM;
			fEquip = TRUE;
		}
		else if (hLeft == NULL && hRight && !ITEMSGetTypeTwoHanded(hRight) && !ITEMSIsA(hRight, ITEMTYPE_WEAPON))
		{
			dwLoc = BODYLOC_LARM;
			fEquip = TRUE;
		}
		if (fEquip)
		{
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.hSpawner = hUnit;
			tCreate.ptGame = ptGame;
			tCreate.wVersion = ptGame->wField50New;
			tCreate.dwClassId = ItemTblsFindItemIndexByCode(dwCode);
#line 3892
			D2ASSERT(tCreate.dwClassId != -1);
			tCreate.dwMode = 4;
			tCreate.nX = 0;
			tCreate.nY = 0;
			tCreate.hRoom = NULL;
			tCreate.wCreateFlags = 1;
			tCreate.dwQuality = 2;
			tCreate.nLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
			hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
#line 3901
			D2ASSERT(hItem);
			ITEMSModeEquipCursorItem(ptGame, hUnit, UnitGetId(hItem), (BYTE)dwLoc, FALSE, &fDone);
			return TRUE;
		}
	}
	return FALSE;
}

void __fastcall SkillsActiveStates(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	SKILLSTXT *ptSkill;
	STATESTXT *ptState;
	short nFunction;
	int nSkill;

	nSkill = dwArg1;
	if (nSkill <= 0)
		return;
	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL || ptSkill->aurastate < 0 || ptSkill->aurastate >= sgptDataTables->nNumStates)
		return;
	ptState = StatesGetRec(ptSkill->aurastate);
	if (ptState == NULL)
		return;
	nFunction = ptState->srvactivefunc;
	if (nFunction >= 0 && nFunction < NUM_DO_FUNCTIONS && sgapfnSkillDo[nFunction])
		sgapfnSkillDo[nFunction](ptGame, hUnit, nSkill, dwArg2);
}

void __fastcall SkillsCallDoFunction(GAME *ptGame, UNIT *hUnit, int nFunction, int nSkill, int nLevel)
{
	if (nFunction >= 0 && nFunction < NUM_DO_FUNCTIONS && sgapfnSkillDo[nFunction])
		sgapfnSkillDo[nFunction](ptGame, hUnit, nSkill, nLevel);
}

static void __fastcall SkillsRemovePet(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hOld;

#line 3983
	D2ASSERT(hUnit);
	hOld = SUnitFind(ptGame, UNIT_MONSTER, SUnitGetPetId(hUnit));
	if (hOld)
	{
		if (UnitReadFlag(hOld, 256))
		{
			SUnitFree(ptGame, hOld);
			SUnitSetPetId(hUnit, -1);
			return;
		}
		hOld->dwFlags0 |= 67108864;
		SUnitDmgKill(ptGame, hOld, hUnit, TRUE);
	}
	SUnitSetPetId(hUnit, -1);
}

static void SkillsSummonInit(GAME *ptGame, SKILLSUMMON *ptSummon, UNIT *hPet)
{
	int nMax;

	if (!(ptSummon->dwFlags & 8) && hPet)
		hPet->dwFlags0 |= 0x80000000;
	if (ptSummon->dwFlags & 2)
	{
		SkillsRemovePet(ptGame, ptSummon->hOwner);
		SUnitSetPetId(ptSummon->hOwner, UnitGetId(hPet));
	}
	nMax = ptSummon->nMaxPets;
	if (nMax < 1)
		nMax = 1;
	PetsAdd(ptGame, ptSummon->hOwner, hPet, ptSummon->dwPetType, nMax);
}

UNIT * __fastcall SkillsSummon(GAME *ptGame, SKILLSUMMON *ptSummon)
{
	GAMEROOM *hRoom;
	UNIT *hPet;
	int nX;
	int nY;

	if (ptSummon->dwFlags & 1)
	{
		nX = ptSummon->nX;
		nY = ptSummon->nY;
	}
	else
		SkillsGetTargetSpot(ptGame, ptSummon->hOwner, &nX, &nY);
	hRoom = UnitGetPathRoom(ptSummon->hOwner);
	hRoom = RoomFindAt(hRoom, nX, nY);
	if (hRoom == NULL)
		return NULL;
	hPet = MonsterSpawn(ptGame, hRoom, nX, nY, ptSummon->dwClassId, ptSummon->dwMode, -1, 66);
	if (hPet == NULL)
	{
		if (!(ptSummon->dwFlags & 4))
			hPet = MonsterSpawn(ptGame, hRoom, nX, nY, ptSummon->dwClassId, ptSummon->dwMode, 4, 66);
		if (hPet == NULL)
			return NULL;
	}
	SkillsSummonInit(ptGame, ptSummon, hPet);
	UnitSetFlag0(hPet, UNITFLAG0_NOTREASURE);
	AiSetOwner(ptGame, hPet, UnitGetId(ptSummon->hOwner), UnitGetType(ptSummon->hOwner), FALSE, FALSE);
#line 4083
	D2ASSERT(!StatsGetState (hPet, UNIT_STATE_UNINTERRUPTABLE));
	AiThinkSet(ptGame, hPet, MonsterReadAi(hPet), ptSummon->dwAiKind);
	MonsterRestartAi(ptGame, hPet);
	EventRemoveByType(ptGame, hPet, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hPet, EVENT_RUN_AI, ptGame->nFrame + 25, 0, 0);
	return hPet;
}

void __fastcall SkillsCurseArea(GAME *ptGame, DWORD dwFlags, UNIT *hUnit, int nLevel, int nRange, PFNSKILLCURSE pfnCurse)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	int i;

#line 4142
	D2ASSERT(pfnCurse);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return;
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.dwFlags = dwFlags;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), nX, nY);
	if (hRoom == NULL)
		return;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
#line 4168
	D2ASSERTCODE(pfnCurse);
	for (i = 0; i < tFind.nNumUnits; i++)
		pfnCurse(ptGame, hUnit, tFind.phUnitsArray[i], nLevel);
	UnitFindsFreeArray(&tFind);
}

__inline int SkillsGetRange(int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return 0;
	if (nLevel <= 0)
		return 0;
	return ptSkill->Param[0] + (nLevel - 1) * ptSkill->Param[1];
}

void __fastcall SkillsAreaEffect(GAME *ptGame, SKILLEFFECT *ptEffect)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	GAMEROOM *hRoom;
	int nRange;
	int i;

#line 4256
	D2ASSERT(ptEffect);
#line 4257
	D2ASSERT(ptEffect->pfnAreaAffect);
	if (ptEffect->nRange)
		nRange = ptEffect->nRange;
	else
		nRange = SkillsGetRange(ptEffect->nSkill, ptEffect->nLevel);
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.dwFlags = ptEffect->dwFlags;
	tArgs.hExcluded = ptEffect->hUnit;
	tArgs.nX = ptEffect->nX;
	tArgs.nY = ptEffect->nY;
	tArgs.nDistance = nRange;
	hRoom = RoomFindAt(UnitGetPathRoom(ptEffect->hUnit), ptEffect->nX, ptEffect->nY);
	if (hRoom == NULL)
		return;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, ptEffect->nX, ptEffect->nY, nRange, 0, &tArgs);
	tFind.dwFlags = ptEffect->dwFlags;
	UnitFindsFindUnits(&tFind);
#line 4291
	D2ASSERTCODE(ptEffect->pfnAreaAffect);
	for (i = 0; i < tFind.nNumUnits; i++)
		ptEffect->pfnAreaAffect(ptGame, ptEffect->hUnit, tFind.phUnitsArray[i], ptEffect->nLevel, ptEffect->dwAffectArg);
	UnitFindsFreeArray(&tFind);
}

void __fastcall SkillsAreaEffectAt(GAME *ptGame, DWORD dwFlags, int nX, int nY, UNIT *hUnit, int nSkill, int nLevel, PFNAREAAFFECT pfnAreaAffect)
{
	SKILLEFFECT tEffect;

	memset(&tEffect, 0, sizeof(SKILLEFFECT));
	tEffect.nX = nX;
	tEffect.nY = nY;
	tEffect.dwFlags = dwFlags;
	tEffect.hUnit = hUnit;
	tEffect.nSkill = nSkill;
	tEffect.nLevel = nLevel;
	tEffect.pfnAreaAffect = pfnAreaAffect;
	SkillsAreaEffect(ptGame, &tEffect);
}

void __fastcall SkillsRefreshUnit(UNIT *hUnit)
{
	SkillsRefreshPassives(hUnit);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		PetsUpdateMax(SUnitGetGame(hUnit), hUnit);
}

void *__fastcall SkillsAddNode(UNIT *hUnit, int nSkillId)
{
	void *hSkill;

	hSkill = SkillsAddSkill(hUnit, nSkillId);
	SkillsRefreshUnit(hUnit);
	return hSkill;
}

void __fastcall SkillsSetLevel(UNIT *hUnit, int nSkillId, int nLevel, DWORD dwArg)
{
	if (nSkillId < 0 || nSkillId >= sgptDataTables->nNumSkills)
		return;
#line 4370
	SkillsSetSkillLevel(hUnit, nSkillId, nLevel, dwArg, D2_THIS_FILE, __LINE__);
	SkillsRefreshUnit(hUnit);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it, and names D2Common 10951, which no live function does */
void __fastcall SkillsRemoveLevel(UNIT *hUnit, int nSkillId)
{
#line 4381
	SkillsDecrementSkill(hUnit, nSkillId, D2_THIS_FILE, __LINE__);
	SkillsRefreshUnit(hUnit);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
BOOL __fastcall SkillsIsSelected(UNIT *hUnit, int nSkillId)
{
	void *hSkill;

	hSkill = UnitGetRightSkill(hUnit);
#line 4392
	if (hSkill && SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) == nSkillId)
		return TRUE;
	hSkill = UnitGetLeftSkill(hUnit);
#line 4395
	if (hSkill && SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__) == nSkillId)
		return TRUE;
	return FALSE;
}

void __fastcall SkillsRestorePassives(UNIT *hUnit)
{
	void *hSkill;
	int nSkillId;
	int nState;

	if (hUnit->ptSkills == NULL)
		return;
	for (hSkill = SkillsHeadGetFirst(hUnit->ptSkills); hSkill; hSkill = SkillsNodeGetNext(hSkill))
	{
#line 4411
		nSkillId = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
		nState = SkillsLookupKeyAFromKeyB(nSkillId);
		if (nState > 0)
		{
			StatsUnitSetActiveStateBit(hUnit, nState, 1);
			SkillsUpdatePassive(hUnit, nSkillId);
		}
	}
}

void __fastcall SkillsGetDamage(UNIT *hUnit, int eMode, int *pnDamage)
{
	MONSTATS *ptMonStats;
	UNIT *hOwner;
	int nSkill;
	int nLevel;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	hOwner = AiGetOwner(hUnit);
	if (hOwner == NULL)
		return;
	ptMonStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptMonStats == NULL || ptMonStats->SkillDamage <= 0 || ptMonStats->SkillDamage > sgptDataTables->nNumSkills)
		return;
	nSkill = ptMonStats->SkillDamage;
	nLevel = SkillsSumNodeBonus(hOwner, nSkill);
	pnDamage[0] = SkillsCalcValueA(hOwner, nSkill, nLevel, TRUE) >> 8;
	pnDamage[1] = SkillsCalcValueB(hOwner, nSkill, nLevel, TRUE) >> 8;
	pnDamage[2] = SkillsCalcToHitByLevel(hOwner, nSkill, nLevel);
}

int __fastcall SkillsElemDamage(UNIT *hUnit, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nLength;
	int nMin;
	int nMax;
	int nDamage;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return 0;
	nLength = SkillsCalcELenByLevel(hUnit, nSkill, nLevel, TRUE);
	nMin = SkillsCalcEMinByLevel(hUnit, nSkill, nLevel, TRUE);
	nMax = SkillsCalcEMaxByLevel(hUnit, nSkill, nLevel, TRUE);
	nDamage = SeedRoll(&hUnit->tSeed, nMax - nMin) + nMin;
	SkillsAddElemDamage(hUnit, ptDamage, ptSkill->EType, nDamage, nLength, NULL, NULL);
	return nDamage;
}

void __fastcall SkillsPhysDamage(UNIT *hUnit, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nMin;
	int nMax;
	int nDamage;

	ptSkill = SkillsGetRec(nSkill);
	if (ptSkill == NULL)
		return;
	nMin = SkillsCalcValueA(hUnit, nSkill, nLevel, FALSE);
	nMax = SkillsCalcValueB(hUnit, nSkill, nLevel, FALSE);
	nDamage = SeedRoll(&hUnit->tSeed, nMax - nMin) + nMin;
	ptDamage->nPhysicalDamage += nDamage;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0056e1e0) */
int __fastcall SkillsGetUnarmedMask(UNIT *hUnit)
{
	DWORD dwWeaponClass;

	dwWeaponClass = 0;
	COMPOSITGetUnitWeaponClass(hUnit, hUnit->ptInventory, &dwWeaponClass, -1, TRUE);
	return dwWeaponClass == 7 ? 31 : 0;
}

void __fastcall SkillsLeapHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLength)
{
	MONMODECHANGE tReq;
	void *hState;
	int nEnd;

	if (StatsGetState(hTarget, STATE_UNINTERRUPTABLE))
		return;
	if (UnitGetType(hTarget) != UNIT_MONSTER)
		return;
	if (MonsterUniqueTestFlags(hTarget, 8))
		return;
	if (MonsterRegionUnitIsBoss(0, hTarget))
		return;
	hState = StatsFindListByState(hTarget, nLength);
	if (hState == NULL)
	{
		nEnd = ptGame->nFrame + 100;
		hState = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hTarget), UnitGetId(hTarget));
		if (hState)
		{
			EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
			StatsSetListState(hState, STATE_STUNNED);
			StatsSetListRemoveCallback(hState, SkillsStateRemove);
			StatsUnitLinkList(hTarget, hState, TRUE);
			StatsUnitSetActiveStateBit(hTarget, STATE_STUNNED, 1);
		}
	}
	else
	{
		nEnd = ptGame->nFrame + nLength;
		StatsSetListEndFrame(hState, nEnd);
		EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
	}
	MonsterModeInit(hTarget, MONMODE_NEUTRAL, &tReq);
	MonsterModeSet(ptGame, &tReq, TRUE);
	hTarget->dwFlags0 &= ~1;
}

void __fastcall SkillsSlowAnim(UNIT *hUnit, int nPercent)
{
	SUnitRewindModeEvents(SUnitGetGame(hUnit), hUnit, nPercent);
}

BOOL __fastcall SkillsWhirlAt(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	MONMODECHANGE tReq;
	void *hSkill;

#line 4601
	D2ASSERT(hUnit);
#line 4602
	D2ASSERT(hTarget);
#line 4603
	D2ASSERT(ptGame);
	SUnitSetMode(ptGame, hUnit, 1);
	UnitSetSkillThirdCached(hUnit, 0);
	hSkill = SkillsFindByKey(hUnit, 0, -1);
	switch (UnitGetType(hUnit))
	{
	case UNIT_MONSTER:
		MonsterModeInit(hUnit, MONMODE_ATTACK1, &tReq);
		tReq.hTarget = hTarget;
		MonsterModeSet(ptGame, &tReq, TRUE);
		break;
	case UNIT_PLAYER:
		PlrModeStartID(ptGame, hUnit, hSkill, 7, UnitGetType(hTarget), UnitGetId(hTarget), TRUE);
		break;
	}
	return TRUE;
}

BOOL __fastcall SkillsCanBeAffected(UNIT *hUnit, int nKind)
{
	int nClass;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		nClass = MonStatsGetBaseClass(UnitGetClass(hUnit));
		if (nClass >= 0 && nClass < sgptDataTables->nMonsterStats && nClass == 492 && StatsGetState(hUnit, 143))
			return FALSE;
	}
	return MonsterCanBeAffected(hUnit, nKind) != 0;
}

UNIT * __fastcall SkillsFindCorpseNear(UNIT *hUnit, UNIT *hTarget, int nSkillId, int nSkillLevel)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	GAME *ptGame;
	UNIT *hFound;
	int nX;
	int nY;

	if (hUnit == NULL || nSkillLevel <= 0 || hTarget == NULL)
		return NULL;
	nX = UnitReadX(hTarget);
	nY = UnitReadY(hTarget);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 4098;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = 10;
	ptGame = SUnitGetGame(hUnit);
	UnitFindsInit(ptGame->pMemPool, &tFind, UnitGetPathRoom(hTarget), nX, nY, 10, (DWORD)SkillsTestCorpse, &tArgs);
	UnitFindsFindUnits(&tFind);
	hFound = NULL;
	if (tFind.nNumUnits)
		hFound = tFind.phUnitsArray[0];
	UnitFindsFreeArray(&tFind);
	return hFound;
}

BOOL __fastcall SkillsTestCorpse(UNIT *hUnit, UNITFINDARGS *ptArgs)
{
	if (SkillsUnitTestGuardB(hUnit))
		return UnitFindsTestUnit(hUnit, ptArgs);
	return FALSE;
}

BOOL __fastcall SkillsTargetSpotIsFree(GAME *ptGame, UNIT *hUnit, int nMissile)
{
	MISSILESTXT *ptStats;
	GAMEROOM *hRoom;
	int nX;
	int nY;

	ptStats = MissilesGetRec(nMissile);
	hRoom = UnitGetPathRoom(hUnit);
#line 4713
	D2ASSERT(ptStats);
	if (hRoom && SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return !CollisnTestArea(hRoom, nX, nY, ptStats->Size, ptStats->Size, 5);
	return FALSE;
}

int __fastcall SkillsGetWeaponReach(UNIT *hUnit)
{
	return UnitGetWeaponNumber(hUnit) + 4;
}

void __fastcall SkillsSetTempAttackRate(UNIT *hUnit, int nRate)
{
	void *ptList;

	ptList = StatsAllocList(0, 4, 0, UnitGetType(hUnit), UnitGetId(hUnit));
	if (ptList == NULL)
		return;
	StatsUnitLinkList(hUnit, ptList, TRUE);
	StatsListSetValueB(ptList, STATS_ATTACKRATE, nRate, 0);
#line 4755
	UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
}

void __fastcall SkillsFreeMinions(UNIT *hUnit)
{
	UNIT *hOwner;

	hOwner = AiGetOwner(hUnit);
	if (UnitGetType(hOwner) != UNIT_MONSTER)
		return;
	if (hOwner == hUnit)
		AiFreeMinions(hUnit);
	else
		AiRemoveFromOwner(hUnit);
}

int __fastcall SkillsGetWalkVelocity(UNIT *hUnit)
{
	CHARSTATSTXT *ptCharStats;
	MONSTATS *ptMonStats;

	if (hUnit)
	{
		if (UnitGetType(hUnit) == UNIT_PLAYER)
		{
			ptCharStats = CharStatsGetRec(UnitGetClass(hUnit));
			if (ptCharStats)
				return ptCharStats->WalkVelocity << 8;
		}
		else if (UnitGetType(hUnit) == UNIT_MONSTER)
		{
			ptMonStats = MonStatsGetRec(UnitGetClass(hUnit));
			if (ptMonStats)
				return ptMonStats->nVelocity << 8;
		}
	}
	return 1536;
}

int __fastcall SkillsGetSummonClass(UNIT *hUnit, int nArg1, int nSkill, int nLevel, int *pnMode, int *pnX, int *pnY)
{
	int nClass;

	nClass = MonsterGetSummon(hUnit, nArg1, nSkill, nLevel, pnMode, pnX, pnY);
	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
	{
		nClass = AiGetSpawnClass(hUnit);
		if (nClass <= 0 || nClass >= sgptDataTables->nMonsterStats)
			nClass = -1;
	}
	return nClass;
}

WORD __fastcall SkillsRollHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, SKILLSTXT *ptSkill, int nSkill, int nLevel, DAMAGE *ptDamage, int nReach)
{
	if (!(ptSkill->ResultFlags & 1))
	{
		ptDamage->wFlags = DmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(hUnit, nSkill, nLevel), nReach);
		if (ptDamage->wFlags & 1)
			ptDamage->wFlags |= ptSkill->ResultFlags;
	}
	else
		ptDamage->wFlags = ptSkill->ResultFlags;
	return ptDamage->wFlags;
}

WORD __fastcall SkillsRollHitFlags(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, WORD wResultFlags, int nToHit, DAMAGE *ptDamage, int nReach)
{
	if (!(wResultFlags & 1))
	{
		ptDamage->wFlags = DmgHit(ptGame, hUnit, hTarget, nToHit, nReach);
		if (ptDamage->wFlags & 1)
			ptDamage->wFlags |= wResultFlags;
	}
	else
		ptDamage->wFlags = wResultFlags;
	return ptDamage->wFlags;
}

SUNITEVENT * __fastcall SkillsAddEvent(GAME *ptGame, UNIT *hUnit, int nEvent, int nSkill, int nLevel, int nFunction, int nKind, DWORD dwKey)
{
	if (nFunction >= 0 && nFunction < NUM_EVENT_FUNCTIONS && sgapfnSkillEvent[nFunction])
		return SUnitEventAdd(ptGame, hUnit, (BYTE)nEvent, nSkill, nLevel, sgapfnSkillEvent[nFunction], nKind, dwKey);
	return NULL;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00570530) */
void __fastcall SkillsStunEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	GAME *ptGame;

	ptGame = SUnitGetGame(hUnit);
	if (StatsGetState(hUnit, STATE_UNINTERRUPTABLE))
		return;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
		AiThinkSet(ptGame, hUnit, MonsterReadAi(hUnit), 0);
	SkillsStateRemove(hUnit, dwState, ptList);
}
