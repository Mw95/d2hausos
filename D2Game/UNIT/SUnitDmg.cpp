/* The statement logic of all functions but those of the held damage follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\UNIT\\SUnitDmg.cpp"
#include "D2Macros.h"
#include "MinMax.h"
#include "../DEBUG/Debug.h"
#include "../GAME/Event.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../MISSILES/MissMode.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrModes.h"
#include "../QUESTS/QUESTS.h"
#include "../SKILLS/SkilPal.h"
#include "SUnit.h"
#include "SUnitDmg.h"
#include "Party.h"
#include "../AI/AiGeneral.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillAss.h"
#include "../PLAYER/Player.h"
#include "SUnitEvent.h"
#include "../GAME/SCmd.h"
#include "../MONSTER/MonsterAI.h"
#include "../GAME/Arena.h"
static void __fastcall SkillsHolyFreezeEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList);

#define PARTY_NONE			65535
#define STATS_NONE			-1
#define SOUND_HIRELINGLEVEL			91
#define WEAPONCLASS_D		13
#define MONREGION_13		19
#define UNIT_MASK_PET		0x80000000
#define DAMAGE0_NOROLL		1
#define DAMAGE0_HELD		2
#define DAMAGE0_ANY			4096
#define DAMAGE0_20			32
#define DAMAGE0_NOLIFEDRAIN	4
#define DAMAGE0_NOMANADRAIN	8
#define DAMAGE0_NOSTAMDRAIN	16

#define DAMAGE0_80	128
#define DAMAGE0_BYPASS_UNDEAD	256
#define DAMAGE0_BYPASS_DEMONS	512
#define DAMAGE0_BYPASS_BEASTS	1024
#define DAMAGE_NOEVENTS	32

void __fastcall PlrEvalLevelUp(GAME *ptGame, UNIT *hPlayer);

static void SUnitDmgPoison(UNIT *hAttacker, UNIT *hTarget, int nDamage, int nLength);
static void SUnitDmgBurn(UNIT *hAttacker, UNIT *hTarget, int nDamage, int nLength);
static void __fastcall SUnitDmgAwardHirelingExp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel, int nExp);
static void SUnitDmgFreeze(UNIT *hAttacker, UNIT *hTarget, int nLength);
static BOOL SUnitDmgNoGetHit(UNIT *hUnit, DAMAGE *ptDamage, DWORD dwHitClass);
static void __fastcall SUnitDmgAddExp(GAME *ptGame, UNIT *hPlayer, int nLevel, int nExp);
static int __fastcall SUnitDmgCalcExp(GAME *ptGame, UNIT *hUnit, int nLevel, int nMonLevel, int nExp);
static void __fastcall SUnitDmgCollectMember(GAME *ptGame, UNIT *hPlayer, void *pArg);

static BYTE sgbDamagePick;

struct DAMAGERESISTCHART
{
	int			nOffset;
	int			nResistStat;
	int			nMaxResistStat;
	int			nPierceStat;
	int			nAbsorbPercentStat;
	int			nAbsorbStat;
	int			nReductionIndex;
	BOOL		bMonsterOnly;
	BOOL		bScaled;
	char		*pszName;
	BYTE		bColor;
};
typedef struct DAMAGERESISTCHART DAMAGERESISTCHART;

static DAMAGERESISTCHART sgatResistChart[12] =
{
	{ 8, 36, -1, -1, -1, -1, 1, 0, 1, "Dam", 8 },
	{ 16, 39, 40, 333, 142, 143, 2, 0, 1, "Fire", 8 },
	{ 28, 41, 42, 334, 144, 145, 2, 0, 1, "Ligt", 8 },
	{ 36, 43, 44, 335, 148, 149, 2, 0, 1, "Cold", 8 },
	{ 32, 37, 38, -1, 146, 147, 2, 0, 1, "Magc", 8 },
	{ 48, 43, 44, 335, -1, -1, 0, 0, 0, "CLen", 0 },
	{ 52, 43, 44, 335, -1, -1, 0, 0, 0, "FLen", 0 },
	{ 44, 110, -1, 336, -1, -1, 0, 0, 0, "PLen", 0 },
	{ 40, 45, 46, 336, -1, -1, 0, 0, 1, "Pois", 0 },
	{ 56, -1, -1, -1, -1, -1, 0, 1, 1, "Life", 8 },
	{ 60, -1, -1, -1, -1, -1, 0, 1, 1, "Mana", 8 },
	{ 64, -1, -1, -1, -1, -1, 0, 1, 1, "Stam", 8 },
};

struct DAMAGERESIST
{
	GAME		*ptGame;
	DIFFICULTYLEVELSTXT *ptDifficulty;
	UNIT		*hAttacker;
	UNIT		*hTarget;
	BOOL		bMonsterAttacks;
	BOOL		bMonsterTarget;
	DAMAGE		*ptDamage;
	int			anReduction[3];
};
typedef struct DAMAGERESIST DAMAGERESIST;

struct DURBODY
{
	int			nLoc;
	int			nChance;
};
typedef struct DURBODY DURBODY;

static DURBODY sgatDurBodyTbl[7] =
{
	{ 1, 3 }, { 3, 5 }, { 4, 4 }, { 5, 4 }, { 8, 2 }, { 9, 2 }, { 10, 2 },
};
static int snDurBodyTblSize = 7;

struct DAMAGEPICK
{
	int			nOffset;
	DWORD		dwFlag;
};
typedef struct DAMAGEPICK DAMAGEPICK;

#define NUM_DAMAGE_PICKS 4
static const DAMAGEPICK sgatDamagePicks[NUM_DAMAGE_PICKS * 2] =
{
	{ 36, 48 }, { 16, 32 }, { 28, 64 }, { 40, 80 }, { 36, 48 }, { 16, 32 }, { 28, 64 }, { 40, 80 },
};
extern const int gnDamagePicks = NUM_DAMAGE_PICKS;

#define MAX_PLAYERS_PER_GAME 8
struct PARTYEXP
{
	UNIT		*hVictim;
	UNIT		*ahMembers[MAX_PLAYERS_PER_GAME];
	int			anLevels[MAX_PLAYERS_PER_GAME];
	int			nMembers;
	int			nLevelSum;
};
typedef struct PARTYEXP PARTYEXP;

struct STATENTRY
{
	WORD		wLayer;
	WORD		wStat;
	int			nValue;
};
typedef struct STATENTRY STATENTRY;

#define MONSTATS_KILLABLE		15
__inline DWORD MonStatsReadFlag(int nClass, int nFlag)
{
	MONSTATS *ptStats;

	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		return 0;
	return ptStats->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

__inline DWORD MonStats2ReadFlag(int nClass, int nFlag)
{
	MONSTATS2TXT *ptStats2;

	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

__inline DWORD MonStats2ReadMode(int nClass, int nMode)
{
	MONSTATS2TXT *ptStats2;

	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abModes[nMode >> 3] & gdwBitMasks[nMode & 7];
}

__inline MONSTATS *UnitReadMonStats(UNIT *hUnit)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return NULL;
	return MonStatsGetRec(UnitGetClass(hUnit));
}

int __fastcall SUnitDmgGetColdEffect(GAME *ptGame, UNIT *hUnit)
{
	MONSTATS *ptStats;

	ptStats = UnitReadMonStats(hUnit);
	if (ptStats != NULL)
		return ptStats->ColdEffect[ptGame->bDifficultyLevel];
	return -50;
}

void __fastcall SUnitDmgFreezeEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	GAME *ptGame;
	MONSTERDATA *ptData;
	MONSTATS *ptStats;
	int nDelay;

	if (SUnitIsDead(hUnit) && StatsUnitTestStateKept(hUnit, dwState))
		return;
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	SUnitSetMode(SUnitGetGame(hUnit), hUnit, 1);
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptGame = SUnitGetGame(hUnit);
	if (ptGame == NULL || UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptData = hUnit->uTypeData.ptMonsterData;
	if (ptData == NULL)
		return;
	ptStats = ptData->ptMonStats;
	if (ptStats == NULL)
		return;
	if (ptGame->bGameType == 0 && ptGame->fLadder == 0)
		nDelay = ptStats->aidel[0];
	else
		nDelay = ptStats->aidel[ptGame->bDifficultyLevel];
	if (nDelay <= 0)
		nDelay = 15;
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + nDelay, 0, 0);
}

static int SUnitDmgRollAdd(UNIT *hUnit, int nMin, int nMax, int nMinPercent, int nMaxPercent, int nAdd);

int __fastcall SUnitDmgRollDamage(UNIT *hUnit, BOOL fOwnDamage, UNIT *hWeapon, int nMin, int nMax, int nPercent, int nAdd, BYTE bScale)
{
	int nMinPercent;
	int nMaxPercent;
	int nBonus;
	int nDamage;

	if (fOwnDamage)
	{
		if (!hWeapon)
			hWeapon = PlayerGetSkillWeapon(hUnit);
		if (hWeapon)
		{
			if (INVENTORYTestCanEquipSlot(hUnit, hUnit->ptInventory) == 2)
			{
				nMin = StatsUnitGetValue(hUnit, STATS_SECONDARY_MINDAMAGE, 0);
				nMax = StatsUnitGetValue(hUnit, STATS_SECONDARY_MAXDAMAGE, 0);
			}
			else
			{
				nMin = StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0);
				nMax = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE, 0);
			}
		}
		else
		{
			nMin = StatsUnitGetValue(hUnit, STATS_MINDAMAGE, 0);
			if (nMin <= 0)
				nMin = 1;
			nMax = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE, 0);
			if (nMax <= 1)
				nMax = 2;
		}
		nMin <<= 8;
		nMax <<= 8;
	}
	nBonus = StatsGetTotalValue(hUnit, STATS_ITEM_NORMALDAMAGE, 0) << 8;
	nMin += nBonus;
	nMax += nBonus;
	if (nMin < 1)
		nMin = 256;
	if (nMax <= nMin)
		nMax = nMin + 256;
	nPercent += StatsUnitGetValue(hUnit, STATS_DAMAGEPERCENT, 0);
	nMinPercent = StatsUnitGetValue(hUnit, STATS_ITEM_MINDAMAGE_PERCENT, 0);
	nMaxPercent = StatsUnitGetValue(hUnit, STATS_ITEM_MAXDAMAGE_PERCENT, 0);
	if (hWeapon)
	{
		nBonus = ITEMSGetTypeStrBonus(hWeapon);
		if (nBonus)
			nPercent += StatsUnitGetValue(hUnit, STATS_STRENGTH, 0) * nBonus / 100;
		nBonus = ITEMSGetTypeDexBonus(hWeapon);
		if (nBonus)
			nPercent += StatsUnitGetValue(hUnit, STATS_DEXTERITY, 0) * nBonus / 100;
		nPercent += SkillsGetItemSkillValueAny(hUnit, hWeapon, 0, 1);
	}
	else if (fOwnDamage)
		nPercent += StatsUnitGetValue(hUnit, STATS_STRENGTH, 0);
	if (nPercent <= -90)
		nPercent = -90;
	nMinPercent += nPercent;
	nMaxPercent += nPercent;
	nDamage = SUnitDmgRollAdd(hUnit, nMin, nMax, nMinPercent, nMaxPercent, nAdd);
	if (bScale != 128)
		nDamage = UnitCalcPercent(nDamage, bScale, 128);
	return nDamage;
}

static int SUnitDmgRollAdd(UNIT *hUnit, int nMin, int nMax, int nMinPercent, int nMaxPercent, int nAdd);

static __inline int SUnitDmgRollStat(UNIT *hUnit, int nAdd, int nMaxStat, int nMinStat, int nMasteryStat, int nMinPercent, int nMaxPercent)
{
	int nMin;
	int nMax;
	int nMastery;

	nMax = StatsUnitGetValue(hUnit, nMaxStat, 0) << 8;
	if (nMax < 8)
		return nAdd < 0 ? 0 : nAdd;
	nMin = StatsUnitGetValue(hUnit, nMinStat, 0) << 8;
	if (nMasteryStat != STATS_NONE)
	{
		nMastery = StatsUnitGetValue(hUnit, nMasteryStat, 0);
		nMinPercent += nMastery;
		nMaxPercent += nMastery;
	}
	nAdd = SUnitDmgRollAdd(hUnit, nMin, nMax, nMinPercent, nMaxPercent, nAdd);
	return nAdd;
}

static BOOL SUnitDmgTestMonType(int nType, int nMonsterKind);

static void SUnitDmgLowerArmor(UNIT *hAttacker, UNIT *hTarget)
{
	int nValue;
	int nArmor;

	nValue = StatsGetTotalValue(hAttacker, STATS_ITEM_DAMAGETARGETAC, 0);
	if (nValue)
	{
		nArmor = StatsUnitGetValue(hTarget, STATS_ARMORCLASS, 0) + nValue;
		if (nArmor < 0)
			nArmor = 0;
		StatsUnitSetValue(hTarget, STATS_ARMORCLASS, nArmor, 0);
	}
}

static void SUnitDmgAddDemonPercent(UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	int nPercent;

	if (MonsterRegionUnitIsDemon(hTarget))
	{
		nPercent = StatsGetTotalValue(hAttacker, STATS_ITEM_DEMONDAMAGE_PERCENT, 0);
		if (nPercent > 0)
			ptDamage->dwDamagePercent += nPercent;
	}
}

static __inline void SUnitDmgAddUndeadPercent(UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	UNIT *hWeapon;
	int nPercent;

	if (MonsterRegionUnitIsUndead(hTarget))
	{
		nPercent = 0;
		hWeapon = PlayerGetSkillWeapon(hAttacker);
		if (hWeapon != NULL && ITEMSIsA(hWeapon, ITEMTYPE_BLUNT))
			nPercent = 50;
		nPercent += StatsGetTotalValue(hAttacker, STATS_ITEM_UNDEADDAMAGE_PERCENT, 0);
		if (nPercent > 0)
			ptDamage->dwDamagePercent += nPercent;
	}
}

static __inline void SUnitDmgAddTypePercent(UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	STATENTRY atEntries[128];
	MONSTATS *ptStats;
	int nMonsterKind;
	int nEntries;
	int i;

	ptStats = UnitReadMonStats(hTarget);
	if (ptStats != NULL && ptStats->MonType > 0)
	{
		nMonsterKind = ptStats->MonType;
		nEntries = StatsUnitGetStatEntries(hAttacker, STATS_DAMAGE_VS_MONTYPE, atEntries, 128);
		for (i = 0; i < nEntries; i++)
		{
			if (SUnitDmgTestMonType(atEntries[i].wLayer, nMonsterKind))
				ptDamage->dwDamagePercent += atEntries[i].nValue;
		}
	}
}

static __inline D2SEED *SUnitDmgGetSeed(UNIT *hUnit)
{
	return &hUnit->tSeed;
}

static __inline BOOL SUnitDmgRollDouble(UNIT *hUnit, int nChance)
{
	if (nChance > 0 && SeedBetween(SUnitDmgGetSeed(hUnit), 0, 100) < nChance)
		return TRUE;
	return FALSE;
}

void __fastcall SUnitDmgRoll(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage, BOOL bThrown, BYTE bScale)
{
	UNIT *hWeapon;
	DWORD eType;
	DWORD eTargetType;
	BOOL bHireling;
	int nMin;
	int nMax;
	int nMastery;
	int nValue;
	int nConverted;
	BYTE eElement;

	if (hAttacker == NULL || hTarget == NULL)
		return;
	if (bScale == 0)
		bScale = 128;
	PlayerApplyWeaponStats(hAttacker, bThrown);
	eType = UnitGetType(hAttacker);
	eTargetType = UnitGetType(hTarget);
	ptDamage->dwFlags0 |= DAMAGE0_20;
	if ((eType == UNIT_PLAYER || StatsUnitGetAlignment(hAttacker) == 2) && eTargetType == UNIT_MONSTER)
	{
		SUnitDmgLowerArmor(hAttacker, hTarget);
		SUnitDmgAddDemonPercent(hAttacker, hTarget, ptDamage);
		SUnitDmgAddUndeadPercent(hAttacker, hTarget, ptDamage);
		SUnitDmgAddTypePercent(hAttacker, hTarget, ptDamage);
	}
	if (!(ptDamage->dwFlags0 & DAMAGE0_NOROLL))
	{
		nValue = SUnitDmgRollDamage(hAttacker, TRUE, NULL, 0, 0, ptDamage->dwDamagePercent, ptDamage->nPhysicalDamage, bScale);
		ptDamage->nPhysicalDamage = nValue;
		if ((!bThrown && (hWeapon = PlayerGetSkillWeapon(hAttacker)) != NULL && SUnitDmgRollDouble(hAttacker, SkillsGetItemSkillValueAny(hAttacker, hWeapon, 0, 2)))
			|| SUnitDmgRollDouble(hAttacker, StatsUnitGetValue(hAttacker, STATS_PASSIVE_CRITICAL_STRIKE, 0))
			|| SUnitDmgRollDouble(hAttacker, StatsGetTotalValue(hAttacker, STATS_ITEM_DEADLYSTRIKE, 0)))
		{
			ptDamage->nPhysicalDamage *= 2;
			ptDamage->wFlags |= DAMAGE_DOUBLED;
		}
	}
	if (bScale != 128)
	{
		nValue = SUnitDmgRollStat(hAttacker, ptDamage->nFireDamage, STATS_FIREMAXDAM, STATS_FIREMINDAM, STATS_PASSIVE_FIRE_MASTERY, 0, 0);
		ptDamage->nFireDamage = nValue * bScale / 128;
		nValue = SUnitDmgRollStat(hAttacker, ptDamage->nLightningDamage, STATS_LIGHTMAXDAM, STATS_LIGHTMINDAM, STATS_PASSIVE_LTNG_MASTERY, 0, 0);
		ptDamage->nLightningDamage = nValue * bScale / 128;
		nValue = SUnitDmgRollStat(hAttacker, ptDamage->nColdDamage, STATS_COLDMAXDAM, STATS_COLDMINDAM, STATS_PASSIVE_COLD_MASTERY, 0, 0);
		ptDamage->nColdDamage = nValue * bScale / 128;
		nValue = SUnitDmgRollStat(hAttacker, ptDamage->nMagicDamage, STATS_MAGICMAXDAM, STATS_MAGICMINDAM, STATS_PASSIVE_MAG_MASTERY, 0, 0);
		ptDamage->nMagicDamage = nValue * bScale / 128;
	}
	else
	{
		nValue = SUnitDmgRollStat(hAttacker, ptDamage->nFireDamage, STATS_FIREMAXDAM, STATS_FIREMINDAM, STATS_PASSIVE_FIRE_MASTERY, 0, 0);
		ptDamage->nFireDamage = nValue;
		nValue = SUnitDmgRollStat(hAttacker, ptDamage->nLightningDamage, STATS_LIGHTMAXDAM, STATS_LIGHTMINDAM, STATS_PASSIVE_LTNG_MASTERY, 0, 0);
		ptDamage->nLightningDamage = nValue;
		nValue = SUnitDmgRollStat(hAttacker, ptDamage->nColdDamage, STATS_COLDMAXDAM, STATS_COLDMINDAM, STATS_PASSIVE_COLD_MASTERY, 0, 0);
		ptDamage->nColdDamage = nValue;
		nValue = SUnitDmgRollStat(hAttacker, ptDamage->nMagicDamage, STATS_MAGICMAXDAM, STATS_MAGICMINDAM, STATS_PASSIVE_MAG_MASTERY, 0, 0);
		ptDamage->nMagicDamage = nValue;
	}
	bHireling = MonsterGetHirelingKind(hAttacker);
	if (eType == UNIT_MONSTER && !bHireling)
	{
		if (!(ptDamage->dwFlags0 & DAMAGE0_NOLIFEDRAIN))
		{
			nValue = SUnitDmgRollStat(hAttacker, ptDamage->nLifeDrain, STATS_LIFEDRAINMAXDAM, STATS_LIFEDRAINMINDAM, STATS_NONE, 0, 0);
			ptDamage->nLifeDrain += nValue * bScale / 128;
		}
		if (!(ptDamage->dwFlags0 & DAMAGE0_NOMANADRAIN))
		{
			nValue = SUnitDmgRollStat(hAttacker, ptDamage->nManaDrain, STATS_MANADRAINMAXDAM, STATS_MANADRAINMINDAM, STATS_NONE, 0, 0);
			ptDamage->nManaDrain += nValue * bScale / 128;
		}
		if (!(ptDamage->dwFlags0 & DAMAGE0_NOSTAMDRAIN))
		{
			nValue = SUnitDmgRollStat(hAttacker, ptDamage->nStaminaDrain, STATS_STAMDRAINMAXDAM, STATS_STAMDRAINMINDAM, STATS_NONE, 0, 0);
			ptDamage->nStaminaDrain += nValue * bScale / 128;
		}
	}
	else if (eType == UNIT_PLAYER || bHireling)
	{
		if (!(ptDamage->dwFlags0 & DAMAGE0_NOLIFEDRAIN))
		{
			nValue = StatsUnitGetValue(hAttacker, STATS_LIFEDRAINMINDAM, 0);
			ptDamage->nLifeDrain += nValue;
		}
		if (!(ptDamage->dwFlags0 & DAMAGE0_NOMANADRAIN))
		{
			nValue = StatsUnitGetValue(hAttacker, STATS_MANADRAINMINDAM, 0);
			ptDamage->nManaDrain += nValue;
		}
		if (StatsUnitGetValue(hAttacker, STATS_SKILL_BYPASS_UNDEAD, 0))
			ptDamage->dwFlags0 |= DAMAGE0_BYPASS_UNDEAD;
		if (StatsUnitGetValue(hAttacker, STATS_SKILL_BYPASS_DEMONS, 0))
			ptDamage->dwFlags0 |= DAMAGE0_BYPASS_DEMONS;
		if (StatsUnitGetValue(hAttacker, STATS_SKILL_BYPASS_BEASTS, 0))
			ptDamage->dwFlags0 |= DAMAGE0_BYPASS_BEASTS;
	}
	nMin = StatsUnitGetValue(hAttacker, STATS_POISONMINDAM, 0);
	nMax = StatsUnitGetValue(hAttacker, STATS_POISONMAXDAM, 0);
	nMastery = 0;
	if (nMax > 0)
		nMastery = StatsUnitGetValue(hAttacker, STATS_PASSIVE_POIS_MASTERY, 0);
	nValue = SUnitDmgRollAdd(hAttacker, nMin, nMax, nMastery, nMastery, ptDamage->nPoisonDamage);
	ptDamage->nPoisonDamage = nValue * bScale / 128;
	if (ptDamage->nPoisonDamage)
	{
		nValue = StatsUnitGetValue(hAttacker, STATS_SKILL_POISON_OVERRIDE_LENGTH, 0);
		if (nValue > 0)
			ptDamage->nPoisonLength += nValue;
		else
		{
			nValue = StatsUnitGetValue(hAttacker, STATS_POISONLENGTH, 0);
			ptDamage->nPoisonLength += nValue;
			nValue = StatsUnitGetValue(hAttacker, STATS_POISON_COUNT, 0);
			if (nValue > 1)
				ptDamage->nPoisonLength /= nValue;
		}
	}
	if (ptDamage->nColdDamage > 0)
		ptDamage->nColdLength += StatsUnitGetValue(hAttacker, STATS_COLDLENGTH, 0) * bScale / 128;
	if (!ptDamage->nStunLength)
		ptDamage->nStunLength += StatsUnitGetValue(hAttacker, STATS_STUNLENGTH, 0) * bScale / 128;
	nValue = SUnitDmgRollAdd(hAttacker, STATS_BURNINGMIN, STATS_BURNINGMAX, 0, 0, ptDamage->nBurnDamage * bScale);
	ptDamage->nBurnDamage += nValue / 128;
	if (ptDamage->nBurnLength)
		ptDamage->nBurnLength += StatsUnitGetValue(hAttacker, STATS_FIRELENGTH, 0) * bScale / 128;
	if ((eType == UNIT_PLAYER || bHireling) && !(ptDamage->wFlags & DAMAGE_NOEVENTS))
		SUnitEventRun(ptGame, UNITEVENT_ATTACKEDINMELEE, hTarget, hAttacker, ptDamage);
	if (ptDamage->bConvType > 0)
	{
		nConverted = UnitCalcPercent(ptDamage->nPhysicalDamage, ptDamage->nConvPercent, 100);
		ptDamage->nPhysicalDamage -= nConverted;
		ptDamage->nPhysicalDamage = D2Max(ptDamage->nPhysicalDamage, 0);
		eElement = ptDamage->bConvType;
		if (eElement == ELEM_RANDOM)
			eElement = (SeedStep(SUnitDmgGetSeed(hAttacker)) % 5) + ELEM_FIRE;
		switch (eElement)
		{
		case ELEM_FIRE:
			ptDamage->nFireDamage += nConverted;
			break;
		case ELEM_LIGHTNING:
			ptDamage->nLightningDamage += nConverted;
			break;
		case ELEM_MAGIC:
			ptDamage->nMagicDamage += nConverted;
			break;
		case ELEM_COLD:
			ptDamage->nColdDamage += nConverted;
			ptDamage->nColdLength = ptDamage->nColdLength < 50 ? 50 : ptDamage->nColdLength;
			break;
		case ELEM_POISON:
			ptDamage->nPoisonDamage += nConverted / 8;
			ptDamage->nPoisonLength = ptDamage->nPoisonLength < 50 ? 50 : ptDamage->nPoisonLength;
			break;
		case ELEM_BURNING:
			ptDamage->nFireDamage += nConverted;
			ptDamage->nBurnLength = ptDamage->nBurnLength < 50 ? 50 : ptDamage->nBurnLength;
			break;
		case ELEM_FREEZE:
			ptDamage->nColdDamage += nConverted;
			ptDamage->nFreezeLength = ptDamage->nFreezeLength < 50 ? 50 : ptDamage->nFreezeLength;
			break;
		}
	}
	MonsterModeCriticalHit(hAttacker, hTarget, ptDamage);
	PlayerRestoreWeaponStats(hAttacker, bThrown);
}

static BOOL SUnitDmgTestMonType(int nType, int nMonsterKind)
{
	if (nType > 0 && nType < sgptDataTables->nNumMonTypes && nMonsterKind > 0 && nMonsterKind < sgptDataTables->nNumMonTypes)
		return sgptDataTables->pdwMonTypeEquivBits[sgptDataTables->nMonTypeEquivWords * nMonsterKind + (nType >> 5)] & gdwBitMasks[nType & 31];
	return 0;
}

static int SUnitDmgRollAdd(UNIT *hUnit, int nMin, int nMax, int nMinPercent, int nMaxPercent, int nAdd)
{
	int nDamage;

	nDamage = nAdd;
	if (nMax > 0)
	{
		nMin += UnitCalcPercent(nMin, nMinPercent, 100);
		nMax += UnitCalcPercent(nMax, nMaxPercent, 100);
		nDamage += nMin;
		if (nMax > nMin)
			nDamage += SeedRoll(&hUnit->tSeed, nMax - nMin);
	}
	if (nDamage < 0)
		return 0;
	return nDamage;
}

static int SUnitDmgPierce(DAMAGERESISTCHART *pctChart, DAMAGERESIST *ptResist, int nResist)
{
	int nPierce;

	if (pctChart->nPierceStat == STATS_NONE || (nResist >= 100 && ptResist->bMonsterTarget))
		return nResist;
	nPierce = StatsUnitGetValue(ptResist->hAttacker, pctChart->nPierceStat, 0);
	if (nPierce)
		nResist -= nPierce;
	return nResist;
}

static __inline int SUnitDmgCalcResist(DAMAGERESISTCHART *pctChart, DAMAGERESIST *ptResist)
{
	int nResist;
	int nMaxResist;

	nResist = 0;
	if (pctChart->nResistStat != STATS_NONE)
		nResist = StatsUnitGetValue(ptResist->hTarget, pctChart->nResistStat, 0);
	nResist = SUnitDmgPierce(pctChart, ptResist, nResist);
	if (!ptResist->bMonsterTarget && pctChart->nResistStat != STATS_DAMAGERESIST && pctChart->nResistStat != STATS_MAGICRESIST)
	{
		if (ptResist->ptGame->fExpansion)
			nResist += ptResist->ptDifficulty->ResistPenalty;
		else
		{
			switch (ptResist->ptGame->bDifficultyLevel)
			{
			case 1:
				nResist -= 20;
				break;
			case 2:
				nResist -= 50;
				break;
			}
		}
	}
	if (nResist <= 0)
	{
		return D2Max(nResist, -100);
	}
	if (!ptResist->bMonsterTarget)
	{
		nMaxResist = 75;
		if (pctChart->nMaxResistStat != STATS_NONE)
			nMaxResist = StatsUnitGetValue(ptResist->hTarget, pctChart->nMaxResistStat, 0) + 75;
		else if (pctChart->nResistStat == STATS_DAMAGERESIST)
			nMaxResist = 50;
		nMaxResist = D2Min(nMaxResist, 95);
		nResist = D2Min(D2Max(nResist, -100), nMaxResist);
	}
	if (pctChart->nResistStat == STATS_DAMAGERESIST && StatsGetState(ptResist->hAttacker, STATE_SANCTUARY) && MonsterRegionUnitIsUndead(ptResist->hTarget))
		nResist = 0;
	return nResist;
}

static __inline int SUnitDmgAbsorb(DAMAGERESIST *ptResist, DAMAGERESISTCHART *pctChart, int nDamage)
{
	int nPercent;
	int nFlat;

	if (pctChart->nAbsorbPercentStat == STATS_NONE)
		return nDamage;
	nPercent = StatsUnitGetValue(ptResist->hTarget, pctChart->nAbsorbPercentStat, 0);
	nPercent = D2Min(nPercent, 40);
	if (nPercent > 0)
	{
		nPercent = UnitCalcPercent(nDamage, nPercent, 100);
		ptResist->ptDamage->nAbsorbLife += nPercent;
		nDamage -= nPercent;
	}
	nFlat = StatsUnitGetValue(ptResist->hTarget, pctChart->nAbsorbStat, 0) << 8;
	if (nFlat > 0)
	{
		nFlat = D2Min(nFlat, nDamage);
		ptResist->ptDamage->nAbsorbLife += nFlat;
		nDamage -= nFlat;
	}
	return nDamage;
}

static int SUnitDmgResistOne(DAMAGERESIST *ptResist, DAMAGERESISTCHART *pctChart, BOOL fSkipLimits);

static __inline int SUnitDmgCalcShare(DAMAGERESIST *ptResist)
{
	if (ptResist->hAttacker == NULL || ptResist->hTarget == NULL || ptResist->hAttacker == ptResist->hTarget)
		return 100;
	if (UnitGetType(ptResist->hTarget) == UNIT_PLAYER)
	{
		if (UnitGetType(ptResist->hAttacker) == UNIT_PLAYER || MonsterGetHirelingKind(ptResist->hAttacker) || UnitReadFlag0(ptResist->hAttacker, UNIT_MASK_PET) || MonsterGetHirelingKind(ptResist->hAttacker))
			return 17;
		return 100;
	}
	if (MonsterGetHirelingKind(ptResist->hTarget) && MonsterGetHirelingKind(ptResist->hAttacker))
		return 25;
	if (MonsterGetHirelingKind(ptResist->hAttacker) && MonsterRegionUnitIsBoss(0, ptResist->hTarget))
	{
		if (ptResist->ptDifficulty != NULL)
			return ptResist->ptDifficulty->HireableBossDamagePercent;
		return 100;
	}
	if (MonsterUnitTestBoss(ptResist->hAttacker) && UnitReadFlag0(ptResist->hTarget, UNIT_MASK_PET))
	{
		if (MonsterGetHirelingKind(ptResist->hTarget))
			return 200;
		return 400;
	}
	return 100;
}

static __inline void SUnitDmgCutLengths(DAMAGERESIST *ptResist)
{
	if (ptResist->ptDamage->nColdLength > 0 || ptResist->ptDamage->nFreezeLength > 0)
	{
		if (StatsGetTotalValue(ptResist->hTarget, STATS_ITEM_CANNOTBEFROZEN, 0))
		{
			ptResist->ptDamage->nColdLength = 0;
			ptResist->ptDamage->nFreezeLength = 0;
		}
		else if (StatsGetTotalValue(ptResist->hTarget, STATS_ITEM_HALFFREEZEDURATION, 0))
		{
			ptResist->ptDamage->nColdLength /= 2;
			ptResist->ptDamage->nFreezeLength /= 2;
		}
	}
	if (ptResist->ptDamage->nPoisonLength > 0 && StatsGetState(ptResist->hTarget, STATE_SHRINE_RESIST_POISON))
		ptResist->ptDamage->nPoisonLength = 0;
	if (ptResist->ptDamage->nBurnLength > 0 && StatsGetState(ptResist->hTarget, STATE_SHRINE_RESIST_FIRE))
		ptResist->ptDamage->nBurnLength = 0;
}

static __inline BOOL SUnitDmgIsMonster(UNIT *hUnit)
{
	return UnitGetType(hUnit) == UNIT_MONSTER && !MonsterGetHirelingKind(hUnit);
}

void __fastcall SUnitDmgResist(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	DAMAGERESIST tResist;
	DAMAGERESISTCHART *pctChart;
	BOOL fSkipLimits;
	BOOL fIsUndead;
	BOOL fIsDemon;
	int *pnDamage;
	int nCut;
	int nShare;
	int i;

	tResist.ptGame = ptGame;
	tResist.ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	tResist.hAttacker = hAttacker;
	tResist.hTarget = hTarget;
	tResist.ptDamage = ptDamage;
	tResist.bMonsterAttacks = SUnitDmgIsMonster(hAttacker);
	tResist.bMonsterTarget = SUnitDmgIsMonster(hTarget);
	tResist.anReduction[0] = 0;
	nCut = StatsUnitGetValue(hTarget, STATS_NORMAL_DAMAGE_REDUCTION, 0) << 8;
	if (nCut > 0 && ptDamage->nStat327 > 0)
		nCut = UnitCalcPercent(nCut, ptDamage->nStat327, 1024);
	tResist.anReduction[1] = nCut;
	nCut = StatsUnitGetValue(hTarget, STATS_MAGIC_DAMAGE_REDUCTION, 0) << 8;
	if (nCut > 0 && ptDamage->nStat327 > 0)
		nCut = UnitCalcPercent(nCut, ptDamage->nStat327, 1024);
	tResist.anReduction[2] = nCut;
	nShare = SUnitDmgCalcShare(&tResist);
	if (nShare != 100)
	{
		for (i = 0, pctChart = sgatResistChart; i < 12; i++, pctChart++)
		{
			if (!pctChart->bScaled)
				continue;
			pnDamage = (int *)((BYTE *)tResist.ptDamage + pctChart->nOffset);
			if (*pnDamage > 0)
				*pnDamage = UnitCalcPercent(*pnDamage, nShare, 100);
		}
	}
	SUnitEventRun(ptGame, UNITEVENT_ABSORBDAMAGE, hTarget, hAttacker, ptDamage);
	SUnitDmgCutLengths(&tResist);
	fSkipLimits = FALSE;
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		fIsUndead = MonsterRegionUnitIsUndead(hTarget);
		fIsDemon = MonsterRegionUnitIsDemon(hTarget);
		if (fIsUndead && (ptDamage->dwFlags0 & DAMAGE0_BYPASS_UNDEAD))
			fSkipLimits = TRUE;
		if (fIsDemon && (ptDamage->dwFlags0 & DAMAGE0_BYPASS_DEMONS))
			fSkipLimits = TRUE;
		if (!fIsUndead && !fIsDemon && (ptDamage->dwFlags0 & DAMAGE0_BYPASS_BEASTS))
			fSkipLimits = TRUE;
	}
	else if (ptDamage->dwFlags0 & DAMAGE0_BYPASS_BEASTS)
		fSkipLimits = TRUE;
	pctChart = sgatResistChart;
	for (i = 0; i < 12; i++, pctChart++)
	{
		if (pctChart->bMonsterOnly && !tResist.bMonsterAttacks)
			break;
		SUnitDmgResistOne(&tResist, pctChart, fSkipLimits);
	}
	ptDamage->nTotalDamage = ptDamage->nPhysicalDamage + ptDamage->nFireDamage + ptDamage->nLightningDamage + ptDamage->nMagicDamage + ptDamage->nColdDamage + ptDamage->nPoisonDamage;
	if (tResist.bMonsterAttacks)
		ptDamage->nTotalDamage += ptDamage->nLifeDrain;
}

static int SUnitDmgResistOne(DAMAGERESIST *ptResist, DAMAGERESISTCHART *pctChart, BOOL fSkipLimits)
{
	int *pnDamage;
	int nDamage;
	int nOld;
	int nResist;

	pnDamage = (int *)((BYTE *)ptResist->ptDamage + pctChart->nOffset);
	nOld = *pnDamage;
	nDamage = nOld;
	if (nDamage <= 0)
	{
		*pnDamage = 0;
		return 0;
	}
	nResist = SUnitDmgCalcResist(pctChart, ptResist);
	if (fSkipLimits)
	{
		if (nResist > 0)
			nResist = 0;
	}
	else
		nDamage -= ptResist->anReduction[pctChart->nReductionIndex];
	if (nDamage > 0 && nResist)
	{
		if (nResist >= 100)
			nResist = 100;
		nDamage = UnitCalcPercent(nDamage, 100 - nResist, 100);
	}
	DebugResist(ptResist->ptGame, ptResist->hAttacker, ptResist->hTarget, nOld, nResist, ptResist->anReduction[pctChart->nReductionIndex], nDamage, pctChart->pszName, pctChart->bColor);
	nOld = nDamage;
	if (!fSkipLimits)
	{
		nDamage = SUnitDmgAbsorb(ptResist, pctChart, nDamage);
		DebugUnitValue(ptResist->ptGame, ptResist->hAttacker, ptResist->hTarget, nOld - nDamage, (DWORD)pctChart->pszName);
	}
	*pnDamage = nDamage;
	return nDamage;
}

static MONSTATS *SUnitDmgReadMonStats(UNIT *hUnit)
{
	if (UnitGetType(hUnit) == UNIT_MONSTER && hUnit->uTypeData.ptMonsterData != NULL)
		return hUnit->uTypeData.ptMonsterData->ptMonStats;
	return NULL;
}

static int SUnitDmgAddLife(UNIT *hUnit, int nAmount)
{
	int nMax;
	int nOld;
	int nValue;

	if (nAmount <= 0 || SUnitIsDead(hUnit) || StatsGetState(hUnit, STATE_DEATH_DELAY))
		return 0;
	nMax = StatsUnitCalcMaxHp(hUnit);
	nOld = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	nValue = D2Min(nOld + nAmount, nMax);
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nValue, 0);
	if (nValue != nMax)
		return nAmount;
	return nMax - nOld;
}

static int SUnitDmgAddMana(UNIT *hUnit, int nAmount)
{
	int nMax;
	int nOld;
	int nValue;

	if (nAmount <= 0)
		return 0;
	nMax = StatsUnitCalcMaxMana(hUnit);
	nOld = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	nValue = D2Min(nOld + nAmount, nMax);
	StatsUnitSetValue(hUnit, STATS_MANA, nValue, 0);
	if (nValue != nMax)
		return nAmount;
	return nMax - nOld;
}

static void SUnitDmgTakeLife(UNIT *hUnit, int nAmount)
{
	int nLeft;

	if (nAmount > 0)
	{
		nLeft = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0) - nAmount;
		if (nLeft < 256)
			nLeft = 0;
		StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLeft, 0);
	}
}

static int SUnitDmgTakeMana(UNIT *hUnit, int nAmount)
{
	int nLeft;

	if (nAmount <= 0)
		return 0;
	nLeft = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	nLeft -= nAmount;
	if (nLeft < 256)
		nLeft = 0;
	StatsUnitSetValue(hUnit, STATS_MANA, nLeft, 0);
	return nLeft ? nAmount : 0;
}

static int SUnitDmgTakeStamina(UNIT *hUnit, int nAmount)
{
	int nLeft;

	if (nAmount <= 0)
		return 0;
	nLeft = StatsUnitGetValue(hUnit, STATS_STAMINA, 0);
	nLeft -= nAmount;
	if (nLeft < 0 || nLeft < 256)
		nLeft = 0;
	StatsUnitSetValue(hUnit, STATS_STAMINA, nLeft, 0);
	return nLeft ? nAmount : 0;
}

static __inline void SUnitDmgStun(UNIT *hAttacker, UNIT *hTarget, int nLength)
{
	void *ptList;
	GAME *ptGame;
	int nEnd;

	if (nLength <= 0)
		return;
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		if (MonsterUniqueTestFlags(hTarget, MONUNIQUE_UNIQUE) && SeedRoll(&hAttacker->tSeed, 100) < 90)
			return;
		if (MonsterRegionUnitIsBoss(0, hTarget))
			return;
		if (!MonStatsGetRec(UnitGetClass(hTarget))->nVelocity)
			return;
		if (MonsterGetHirelingKind(hTarget) && nLength >= 13)
			nLength = 13;
		else if (nLength > 250)
			nLength = 250;
	}
	else if (nLength > 250)
		nLength = 250;
	ptList = StatsFindListByState(hTarget, STATE_STUNNED);
	ptGame = SUnitGetGame(hAttacker);
	nEnd = ptGame->nFrame + nLength;
	if (ptList == NULL)
	{
		ptList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hAttacker), UnitGetId(hAttacker));
		EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
		StatsSetListState(ptList, STATE_STUNNED);
		StatsSetListRemoveCallback(ptList, SkillsStateRemove);
		StatsUnitLinkList(hTarget, ptList, TRUE);
		StatsUnitSetActiveStateBit(hTarget, STATE_STUNNED, 1);
	}
	else
	{
		StatsSetListEndFrameSecond(ptList, nEnd);
		EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
	}
}

static int SUnitDmgReadDrain(GAME *ptGame, UNIT *hUnit)
{
	MONSTATS *ptStats;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return 100;
	ptStats = SUnitDmgReadMonStats(hUnit);
	if (ptStats == NULL)
		return 0;
	return ptStats->Drain[ptGame->bDifficultyLevel];
}

static __inline void SUnitDmgLeech(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	DIFFICULTYLEVELSTXT *ptDifficulty;
	DWORD eAttackerType;
	int nDrain;
	int nLeech;
	GAME *ptAttackerGame;
	int nMana;
	int nStamina;
	int nLife;
	int nOld;
	int nDamage;
	BOOL bMana;

	if (!ptDamage->nLifeDrain && !ptDamage->nManaDrain)
		return;
	nDrain = SUnitDmgReadDrain(ptGame, hTarget);
	if (nDrain <= 0)
		return;
	ptDamage->nLifeDrain *= 64;
	ptDamage->nManaDrain *= 64;
	if (UnitGetType(hAttacker) == UNIT_PLAYER)
	{
		ptAttackerGame = SUnitGetGame(hAttacker);
		ptDifficulty = DataTblsGetDifficultyLevel(ptAttackerGame->bDifficultyLevel);
		if (ptDifficulty->LifeStealDivisor)
			ptDamage->nLifeDrain /= ptDifficulty->LifeStealDivisor;
		if (ptDifficulty->ManaStealDivisor)
			ptDamage->nManaDrain /= ptDifficulty->ManaStealDivisor;
	}
	else if (UnitGetType(hAttacker) != UNIT_MONSTER || !MonsterGetHirelingKind(hAttacker))
	{
		{
			DWORD eType;
			int nClass;
			int nMode;

			eType = UnitGetType(hAttacker);
			nClass = UnitGetClass(hAttacker);
			nMode = UnitGetMode(hAttacker);
#line 1608
			SkillsClearFlagIfMatched(hAttacker, &eType, &nClass, &nMode, D2_THIS_FILE, __LINE__);
			eAttackerType = eType;
		}
		if (eAttackerType != UNIT_PLAYER)
		{
			nMana = StatsUnitGetValue(hTarget, STATS_MANA, 0);
			nStamina = StatsUnitGetValue(hTarget, STATS_STAMINA, 0);
			ptDamage->nLifeDrain /= 64;
			ptDamage->nManaDrain /= 64;
			nLeech = 0;
			nLeech += D2Min(ptDamage->nLifeDrain, ptDamage->nPhysicalDamage);
			nLeech += D2Min(ptDamage->nManaDrain, nMana);
			nLeech += D2Min(ptDamage->nStaminaDrain, nStamina);
			if (nLeech)
			{
				if (nDrain != 100)
					nLeech = UnitCalcPercent(nLeech, nDrain, 100);
				nLife = StatsUnitCalcMaxHp(hAttacker);
				nOld = StatsUnitGetValue(hAttacker, STATS_HITPOINTS, 0);
				nLeech = D2Min(nLeech, nLife - nOld);
				if (nLeech > 0)
				{
					StatsUnitAddValue(hAttacker, STATS_HITPOINTS, nLeech, 0);
					UnitAddAnimOverlay(hAttacker, OVERLAY_STEALLIFE, 0);
				}
			}
			return;
		}
	}
	bMana = FALSE;
	nDamage = ptDamage->nPhysicalDamage;
	if (nDamage <= 0)
		return;
	if (ptDamage->nManaDrain)
	{
		nLeech = UnitCalcPercent(nDamage, ptDamage->nManaDrain, 100);
		if (nDrain != 100)
			nLeech = UnitCalcPercent(nLeech, nDrain, 100);
		SUnitDmgAddMana(hAttacker, nLeech / 64);
		bMana = TRUE;
	}
	if (ptDamage->nLifeDrain)
	{
		nLeech = UnitCalcPercent(nDamage, ptDamage->nLifeDrain, 100);
		if (nDrain != 100)
			nLeech = UnitCalcPercent(nLeech, nDrain, 100);
		SUnitDmgAddLife(hAttacker, nLeech / 64);
		if (bMana)
		{
			if (!SeedRoll(&hAttacker->tSeed, 2))
				UnitAddAnimOverlay(hAttacker, OVERLAY_STEALLIFE, 0);
			else
				UnitAddAnimOverlay(hAttacker, OVERLAY_STEALMANA, 0);
		}
		else
			UnitAddAnimOverlay(hAttacker, OVERLAY_STEALLIFE, 0);
	}
	else if (bMana)
		UnitAddAnimOverlay(hAttacker, OVERLAY_STEALMANA, 0);
}

void __fastcall SUnitDmgApply(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, BOOL bResist, DAMAGE *ptDamage)
{
	MONSTATS *ptStats;
	DWORD eAttackerType;
	DWORD eTargetType;

	if (!SUnitIsHostile(ptGame, hAttacker, hTarget) && !(ptDamage->dwFlags0 & DAMAGE0_ANY))
	{
		ptDamage->wFlags &= ~(DAMAGE_HIT | DAMAGE_KILL);
		return;
	}
	if (!UnitGetPathRoom(hTarget))
	{
		ptDamage->wFlags &= ~(DAMAGE_HIT | DAMAGE_KILL);
		return;
	}
	if (DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
	{
		if (hAttacker == NULL || UnitGetType(hAttacker) != UNIT_MONSTER)
		{
			ptDamage->wFlags &= ~DAMAGE_KILL;
			return;
		}
		ptStats = MonStatsGetRec(UnitGetClass(hAttacker));
		if (ptStats == NULL || !(ptStats->abFlags[1] & gdwBitMasks[2]))
		{
			ptDamage->wFlags &= ~DAMAGE_KILL;
			return;
		}
	}
	if (hAttacker == NULL)
		eAttackerType = 6;
	else
		eAttackerType = UnitGetType(hAttacker);
	if (hTarget == NULL)
		eTargetType = 6;
	else
	{
		eTargetType = UnitGetType(hTarget);
		if (eTargetType == UNIT_MONSTER && !MonStatsReadFlag(UnitGetClass(hTarget), MONSTATS_KILLABLE))
			return;
	}
	if (SUnitIsDead(hTarget))
		return;
	UnitSetSecondLinkedUnit(hTarget, hAttacker);
	if (bResist)
		SUnitDmgResist(ptGame, hAttacker, hTarget, ptDamage);
	if (!(ptDamage->wFlags & DAMAGE_NOEVENTS) && (ptDamage->wFlags & DAMAGE_HIT))
	{
		if (bResist)
		{
			if (ptDamage->dwFlags0 & DAMAGE0_20)
			{
				if (!(ptDamage->dwFlags0 & DAMAGE0_80))
					SUnitEventRun(ptGame, UNITEVENT_DOMISSILEDAMAGE, hAttacker, hTarget, ptDamage);
				SUnitEventRun(ptGame, UNITEVENT_DAMAGEDBYMISSILE, hTarget, hAttacker, ptDamage);
			}
		}
		else
		{
			SUnitEventRun(ptGame, UNITEVENT_DOMELEEDAMAGE, hAttacker, hTarget, ptDamage);
			SUnitEventRun(ptGame, UNITEVENT_DAMAGEDINMELEE, hTarget, hAttacker, ptDamage);
		}
	}
	ptDamage->nPhysicalDamage = D2Min(ptDamage->nPhysicalDamage, StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0));
	SUnitDmgLeech(ptGame, hAttacker, hTarget, ptDamage);
	if (eAttackerType == UNIT_MONSTER && (ptDamage->wFlags & DAMAGE_HIT))
		MonsterUniqueOnHit(ptGame, hAttacker);
	SUnitDmgAddLife(hTarget, ptDamage->nAbsorbLife);
	SUnitDmgTakeLife(hTarget, ptDamage->nTotalDamage);
	SUnitDmgTakeMana(hTarget, ptDamage->nManaDrain);
	SUnitDmgTakeStamina(hTarget, ptDamage->nStaminaDrain);
	SUnitDmgStun(hAttacker, hTarget, ptDamage->nStunLength);
	SUnitDmgChill(hAttacker, hTarget, ptDamage->nColdLength);
	SUnitDmgFreeze(hAttacker, hTarget, ptDamage->nFreezeLength);
	SUnitDmgPoison(hAttacker, hTarget, ptDamage->nPoisonDamage, ptDamage->nPoisonLength);
	SUnitDmgBurn(hAttacker, hTarget, ptDamage->nBurnDamage, ptDamage->nBurnLength);
	if (StatsUnitGetValue(hTarget, STATS_HITPOINTS, 0) > 0)
	{
		ptDamage->wFlags &= ~DAMAGE_KILL;
		if (ptDamage->nTotalDamage && eTargetType == UNIT_MONSTER)
		{
			if (StatsUnitGetValue(hTarget, STATS_HPREGEN, 0))
			{
				EventRemoveByType(ptGame, hTarget, EVENT_REGENERATE, 0);
				EventAdd(ptGame, hTarget, EVENT_REGENERATE, ptGame->nFrame + 1, 0, 0);
			}
			SkillsAssRemoveHitState(hTarget);
		}
	}
	else
		ptDamage->wFlags |= DAMAGE_KILL;
	if (!(ptDamage->wFlags & DAMAGE_NOEVENTS) && (ptDamage->wFlags & DAMAGE_KILL))
	{
		SUnitEventRun(ptGame, UNITEVENT_KILLED, hTarget, hAttacker, ptDamage);
		SUnitEventRun(ptGame, UNITEVENT_KILL, hAttacker, hTarget, ptDamage);
	}
}

static void SUnitDmgPoison(UNIT *hAttacker, UNIT *hTarget, int nDamage, int nLength)
{
	void *ptStatList;
	GAME *ptGame;
	int nEnd;

	if (nLength <= 0 || nDamage <= 0)
		return;
	ptStatList = StatsFindListByState(hTarget, STATE_POISON);
	ptGame = SUnitGetGame(hAttacker);
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		EventRemoveByType(ptGame, hTarget, EVENT_REGENERATE, 0);
		EventAdd(ptGame, hTarget, EVENT_REGENERATE, ptGame->nFrame + 1, 0, 0);
	}
	nEnd = ptGame->nFrame + nLength;
	if (!ptStatList)
	{
		StatsUnitSetActiveStateBit(hTarget, STATE_POISON, 1);
		ptStatList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hAttacker), UnitGetId(hAttacker));
		EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
		StatsListSetValueA(ptStatList, STATS_HPREGEN, -nDamage, 0);
		StatsSetListState(ptStatList, STATE_POISON);
		StatsSetListRemoveCallback(ptStatList, SkillsStateRemove);
		StatsUnitLinkList(hTarget, ptStatList, TRUE);
		return;
	}
	if (-StatsListGetValueA(ptStatList, STATS_HPREGEN, 0) > nDamage)
		return;
	StatsSetListEndFrame(ptStatList, nEnd);
	EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
	StatsListSetValueB(ptStatList, STATS_HPREGEN, -nDamage, 0);
}

static void SUnitDmgBurn(UNIT *hAttacker, UNIT *hTarget, int nDamage, int nLength)
{
	void *ptStatList;
	GAME *ptGame;
	int nEnd;

	if (nLength <= 0 || nDamage <= 0)
		return;
	ptStatList = StatsFindListByState(hTarget, STATE_BURNING);
	ptGame = SUnitGetGame(hAttacker);
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		EventRemoveByType(ptGame, hTarget, EVENT_REGENERATE, 0);
		EventAdd(ptGame, hTarget, EVENT_REGENERATE, ptGame->nFrame + 1, 0, 0);
	}
	nEnd = ptGame->nFrame + nLength;
	if (!ptStatList)
	{
		StatsUnitSetActiveStateBit(hTarget, STATE_BURNING, 1);
		ptStatList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hAttacker), UnitGetId(hAttacker));
		EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
		StatsListSetValueA(ptStatList, STATS_HPREGEN, -nDamage, 0);
		StatsSetListState(ptStatList, STATE_BURNING);
		StatsSetListRemoveCallback(ptStatList, SkillsStateRemove);
		StatsUnitLinkList(hTarget, ptStatList, TRUE);
		return;
	}
	if (-StatsListGetValueA(ptStatList, STATS_HPREGEN, 0) > nDamage)
		return;
	StatsSetListEndFrame(ptStatList, nEnd);
	EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
	StatsListSetValueB(ptStatList, STATS_HPREGEN, -nDamage, 0);
}

static void __fastcall SkillsHolyFreezeEnd(UNIT *hUnit, DWORD dwState, STATLIST *ptList)
{
	if (SUnitIsDead(hUnit) && StatsUnitTestStateKept(hUnit, dwState))
		return;
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	if (!SUnitIsDead(hUnit))
		StatsUnitSetActiveStateBit(hUnit, STATE_SHATTER, 0);
#line 334
	UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
}

void __fastcall SUnitDmgChill(UNIT *hAttacker, UNIT *hTarget, int nLength)
{
	DIFFICULTYLEVELSTXT *ptDifficulty;
	MONSTATS *ptStats;
	void *ptList;
	void *ptNew;
	GAME *ptGame;
	int nEnd;
	int nEffect;

	if (nLength <= 0)
		return;
	ptList = StatsFindListByState(hTarget, STATE_COLD);
	ptGame = SUnitGetGame(hAttacker);
	ptStats = UnitReadMonStats(hTarget);
	if (ptStats == NULL)
		nEffect = -50;
	else
		nEffect = ptStats->ColdEffect[ptGame->bDifficultyLevel];
	if (!nEffect)
		return;
	if (UnitGetType(hTarget) == UNIT_MONSTER && nEffect < 0)
	{
		ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
		if (ptDifficulty->MonsterColdDivisor)
			nLength /= ptDifficulty->MonsterColdDivisor;
	}
	nLength = D2Max(nLength, 1);
	nEnd = ptGame->nFrame + nLength;
	if (ptList == NULL)
	{
		StatsUnitSetActiveStateBit(hTarget, STATE_COLD, 1);
		ptNew = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hAttacker), UnitGetId(hAttacker));
		EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
		StatsSetListState(ptNew, STATE_COLD);
		StatsSetListRemoveCallback(ptNew, SkillsHolyFreezeEnd);
		StatsUnitLinkList(hTarget, ptNew, TRUE);
		StatsListSetValueA(ptNew, STATS_VELOCITYPERCENT, nEffect, 0);
		StatsListSetValueA(ptNew, STATS_ATTACKRATE, nEffect, 0);
		StatsListSetValueA(ptNew, STATS_OTHER_ANIMRATE, nEffect, 0);
#line 472
		UnitUpdateAnimRate(hTarget, D2_THIS_FILE, __LINE__);
	}
	else if (StatsGetGlobalListEndFrame(ptList) < nEnd)
	{
		StatsSetListEndFrameSecond(ptList, nEnd);
		EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
	}
	if (SeedRoll(&hTarget->tSeed, 100) < 20 && UnitGetType(hTarget) == UNIT_MONSTER && !MonStats2ReadFlag(UnitGetClass(hTarget), MONSTATS2TXT_FLAG_deadCol))
		StatsUnitSetActiveStateBit(hTarget, STATE_SHATTER, 1);
	else
		StatsUnitSetActiveStateBit(hTarget, STATE_SHATTER, 0);
}

static void SUnitDmgFreeze(UNIT *hAttacker, UNIT *hTarget, int nLength)
{
	DIFFICULTYLEVELSTXT *ptDifficultyLevel;
	void *ptList;
	GAME *ptGame;
	int nEnd;
	int nListEnd;

	if (nLength <= 0)
		return;
	switch (UnitGetType(hTarget))
	{
	case UNIT_PLAYER:
		SUnitDmgChill(hAttacker, hTarget, nLength);
		return;
	case UNIT_MONSTER:
		if (StatsGetState(hTarget, STATE_UNINTERRUPTABLE))
			return;
		if (MonsterRegionUnitIsBoss(MonStatsGetRec(UnitGetClass(hTarget)), hTarget) || MonsterUniqueTestFlags(hTarget, MONUNIQUE_UNIQUE))
		{
			SUnitDmgChill(hAttacker, hTarget, nLength);
			return;
		}
		if (MonsterGetHirelingKind(hTarget))
		{
			SUnitDmgChill(hAttacker, hTarget, nLength);
			return;
		}
		break;
	}
	ptList = StatsFindListByState(hTarget, STATE_FREEZE);
	ptGame = SUnitGetGame(hAttacker);
	if (SUnitDmgGetColdEffect(ptGame, hTarget) >= 0)
		return;
	if (UnitGetType(hTarget) == UNIT_MONSTER)
	{
		ptDifficultyLevel = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
#line 592
		D2ASSERT(ptDifficultyLevel->nMonsterFreezeDivisor);
		nLength /= ptDifficultyLevel->nMonsterFreezeDivisor;
	}
	nEnd = ptGame->nFrame + nLength;
	if (ptList == NULL)
	{
		StatsUnitSetActiveStateBit(hTarget, STATE_FREEZE, 1);
		ptList = StatsAllocList(ptGame->pMemPool, 2, nEnd, UnitGetType(hAttacker), UnitGetId(hAttacker));
		StatsSetListState(ptList, STATE_FREEZE);
		StatsSetListRemoveCallback(ptList, SUnitDmgFreezeEnd);
		StatsUnitLinkList(hTarget, ptList, TRUE);
	}
	else
	{
		nListEnd = StatsGetGlobalListEndFrame(ptList);
		if (nListEnd < nEnd)
			StatsSetListEndFrameSecond(ptList, nEnd);
		else
			nEnd = nListEnd;
	}
	EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd, 0, 0);
#line 626
	D2WARN(UnitGetType (hTarget) == UNIT_MONSTER);
	EventRemoveByType(ptGame, hTarget, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hTarget, EVENT_RUN_AI, ptGame->nFrame + nLength + 1, 0, 0);
}

void __fastcall SUnitDmgFreeHeld(GAME *ptGame, UNIT *hUnit)
{
	DAMAGEHOLD *ptHold;
	DAMAGEHOLD *ptNext;
	DAMAGEHOLD *ptPrev;

	ptHold = hUnit->ptDamageHold;
	if (!ptHold)
		return;
	ptPrev = NULL;
	do
	{
		ptNext = ptHold->ptNext;
		if (ptHold->eType == hUnit->eType && ptHold->dwUnitId == hUnit->dwId)
		{
			if (!ptPrev)
				hUnit->ptDamageHold = ptHold->ptNext;
			else
				ptPrev->ptNext = ptHold->ptNext;
#line 1893
			D2FREEPOOL(ptGame->pMemPool, ptHold);
		}
		else
			ptPrev = ptHold;
		ptHold = ptNext;
	} while (ptHold);
}

void __fastcall SUnitDmgFreeHold(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	DAMAGEHOLD *ptHold;
	DAMAGEHOLD *ptNext;
	DAMAGEHOLD *ptPrev;

	if (!hUnit || !hTarget)
		return;
	ptHold = hUnit->ptDamageHold;
	if (!ptHold)
		return;
	ptPrev = NULL;
	do
	{
		ptNext = ptHold->ptNext;
		if (ptHold->eType == hUnit->eType && ptHold->dwUnitId == hUnit->dwId && ptHold->eTargetType == hTarget->eType && ptHold->dwTargetId == hTarget->dwId)
		{
			if (!ptPrev)
				hUnit->ptDamageHold = ptHold->ptNext;
			else
				ptPrev->ptNext = ptHold->ptNext;
#line 1947
			D2FREEPOOL(ptGame->pMemPool, ptHold);
		}
		else
			ptPrev = ptHold;
		ptHold = ptNext;
	} while (ptHold);
}

static __inline void SUnitDmgOpenObjectAt(UNIT *hUnit, int nObjectClass)
{
	GAMEROOM *hRoom;
	UNIT *hObject;
	UNIT *hNext;
	GAMECOORD tObjectPos;
	GAMECOORD tUnitPos;

	hRoom = UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	for (hObject = hRoom->ptUnitFirst; hObject; hObject = hNext)
	{
		hNext = hObject->ptRoomNext;
		if (UnitGetType(hObject) == UNIT_OBJECT && UnitGetClass(hObject) == nObjectClass)
		{
			UnitGetPosition(hObject, &tObjectPos);
			UnitGetPosition(hUnit, &tUnitPos);
			if (tObjectPos.dwX == tUnitPos.dwX && tObjectPos.dwY == tUnitPos.dwY)
			{
				UnitSetMode(hObject, 2);
				UnitClearCollision(hObject);
				return;
			}
		}
	}
}

void __fastcall SUnitDmgKill(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, BOOL bRemovePet)
{
	MONMODECHANGE tModeChange;
	UNIT *hOwner;
	BYTE bDirection;
	int nClass;

	switch (UnitGetType(hUnit))
	{
	case UNIT_PLAYER:
		if (hUnit == NULL || UnitGetMode(hUnit) == PLRMODE_DEATH || UnitGetMode(hUnit) == PLRMODE_DEAD)
			return;
		break;
	case UNIT_MONSTER:
		if (hUnit == NULL || UnitGetMode(hUnit) == MONMODE_DEATH || UnitGetMode(hUnit) == MONMODE_DEAD)
			return;
		if (!MonStatsReadFlag(UnitGetClass(hUnit), MONSTATS_KILLABLE))
			return;
		hOwner = AiGetOwner(hUnit);
		if (bRemovePet && UnitGetType(hOwner) == UNIT_PLAYER)
			PlayerPetsRemoveUnit(ptGame, hOwner, hUnit);
		break;
	default:
		return;
	}
	if (hKiller != NULL)
	{
		MonsterEvalKilled(hKiller, hUnit, ptGame);
		ArenaUnitKilled(ptGame, hKiller, hUnit);
		if (UnitGetClass(hUnit) < (DWORD)sgptDataTables->nMonsterStats && UnitGetType(hKiller) == UNIT_PLAYER)
			MonsterKillsLogIncrement(hKiller, UnitGetClass(hUnit));
	}
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	MonsterModeInit(hUnit, MONMODE_DEATH, &tModeChange);
	if (hKiller != NULL)
		bDirection = UnitSetPositionExtra(hUnit, UnitReadX(hKiller), UnitReadY(hKiller));
	else
		bDirection = PathGetFacing(hUnit->ptPath);
	tModeChange.bDirection = bDirection;
	tModeChange.hTarget = hKiller;
	MonsterModeSet(ptGame, &tModeChange, TRUE);
	if (!UnitReadFlag0(hUnit, UNIT_MASK_PET))
		QuestsUnitKilled(ptGame, hUnit, hKiller);
	nClass = UnitGetClass(hUnit);
	if (!MonStats2ReadFlag(nClass, MONSTATS2TXT_FLAG_objCol))
		return;
	if (nClass == MONSTER_BARRICADEDOOR1)
		SUnitDmgOpenObjectAt(hUnit, OBJECT_DOOR_BLOCKER);
	else if (nClass == MONSTER_BARRICADEDOOR2)
		SUnitDmgOpenObjectAt(hUnit, OBJECT_DOOR_BLOCKER_572);
}

static DWORD __fastcall SUnitDmgPickElement(DAMAGE *ptDamage, DWORD dwHitClass);

static void SUnitDmgSetElement(DAMAGE *ptDamage)
{
	if (!ptDamage->bFixedHitClass && !(ptDamage->dwHitClass & 240))
		ptDamage->dwHitClass = SUnitDmgPickElement(ptDamage, ptDamage->dwHitClass);
}

void __fastcall SUnitDmgReact(GAME *ptGame, UNIT *hAttacker, UNIT *hEnemy, DAMAGE *ptDamage)
{
	MONSTATS *ptStats;
	WORD wFlags;

	if (UnitGetPathRoom(hEnemy) && DungeonRoomIsTown(UnitGetPathRoom(hEnemy)))
	{
		ptStats = UnitReadMonStats(hAttacker);
		if (ptStats == NULL || !(ptStats->abFlags[1] & gdwBitMasks[2]))
			return;
	}
	if (ptDamage->wFlags & DAMAGE_HIT)
	{
		SUnitDmgSetElement(ptDamage);
		hEnemy->dwHitClass = ptDamage->dwHitClass;
	}
	if (StatsGetState(hEnemy, STATE_UNINTERRUPTABLE))
	{
		if (ptDamage->wFlags & DAMAGE_KILL)
			StatsUnitSetActiveStateBit(hEnemy, STATE_DEATH_DELAY, 1);
		return;
	}
	switch (UnitGetType(hEnemy))
	{
	case UNIT_MONSTER:
	{
		MONMODECHANGE tModeChange;

		if (hEnemy == NULL || UnitGetMode(hEnemy) == MONMODE_DEATH || UnitGetMode(hEnemy) == MONMODE_DEAD)
			return;
		wFlags = ptDamage->wFlags;
		if ((wFlags & DAMAGE_KNOCKBACK) && !MonStats2ReadMode(UnitGetClass(hEnemy), MONMODE_KNOCKBACK))
			ptDamage->wFlags = (wFlags & ~DAMAGE_KNOCKBACK) | DAMAGE_GETHIT;
		MonsterEvalDamageFlags(ptGame, hAttacker, hEnemy, ptDamage);
		wFlags = ptDamage->wFlags;
		if (wFlags & DAMAGE_KILL)
		{
			SUnitDmgKill(ptGame, hEnemy, hAttacker, TRUE);
			return;
		}
		if (wFlags & DAMAGE_KNOCKBACK)
		{
			MonsterModeInit(hEnemy, MONMODE_KNOCKBACK, &tModeChange);
			tModeChange.hTarget = hAttacker;
			MonsterModeSet(ptGame, &tModeChange, TRUE);
			return;
		}
		if (wFlags & DAMAGE_BLOCK)
		{
			if (wFlags & DAMAGE_NOINTERRUPT)
			{
				MonsterSetPrevMode(hEnemy, MONREGION_13);
				return;
			}
			if (UnitGetClass(hEnemy) == MONSTER_DIABLO || UnitGetClass(hEnemy) == MONSTER_DIABLOCLONE)
			{
				MonsterSetPrevMode(hEnemy, MONREGION_13);
				return;
			}
			if (!MonStats2ReadMode(UnitGetClass(hEnemy), MONMODE_BLOCK))
			{
				MonsterSetPrevMode(hEnemy, MONREGION_13);
				return;
			}
			MonsterModeInit(hEnemy, MONMODE_BLOCK, &tModeChange);
			MonsterModeSet(ptGame, &tModeChange, TRUE);
			return;
		}
		if (wFlags & DAMAGE_GETHIT)
		{
			if (StatsFindListByState(hEnemy, STATE_STUNNED) || !SUnitDmgNoGetHit(hEnemy, ptDamage, ptDamage->dwHitClass))
			{
				MonsterModeInit(hEnemy, MONMODE_GET_HIT, &tModeChange);
				MonsterModeSet(ptGame, &tModeChange, TRUE);
				MonsterUniqueOnGetHit(ptGame, hEnemy);
				return;
			}
			UnitRoomAddToChangedList(hEnemy);
			UnitSetFlag0(hEnemy, UNITFLAG0_8000);
			MonsterSetPrevMode(hEnemy, MONREGION_13);
			MonsterUniqueOnGetHit(ptGame, hEnemy);
			return;
		}
		if (wFlags & DAMAGE_NOINTERRUPT)
		{
			UnitRoomAddToChangedList(hEnemy);
			UnitSetFlag0(hEnemy, UNITFLAG0_8000);
			MonsterSetPrevMode(hEnemy, MONREGION_13);
			MonsterUniqueOnGetHit(ptGame, hEnemy);
			return;
		}
		if ((wFlags & DAMAGE_HIT) && ptDamage->nTotalDamage > 0)
		{
			BYTE bSent;
			BYTE bLife;
			int nDiff;

			bSent = (BYTE)StatsUnitGetValue(hEnemy, STATS_LAST_SENT_HP_PCT, 0);
			bLife = MonsterReadLifeShare(hEnemy);
			nDiff = bSent - bLife;
			if (nDiff < 0)
				nDiff = -nDiff;
			if (nDiff > 4)
			{
				UnitRoomAddToChangedList(hEnemy);
				UnitSetFlag0(hEnemy, UNITFLAG0_8000);
			}
		}
		return;
	}
	case UNIT_PLAYER:
		wFlags = ptDamage->wFlags;
		if (wFlags & DAMAGE_SKILLD)
		{
			void *ptList;
			void *hSkill;

			ptList = StatsFindListByState(hEnemy, STATE_DODGE);
			if (ptList == NULL)
				return;
			hSkill = SkillsFindByKeyAnyItem(hEnemy, StatsListGetValueA(ptList, STATS_MODIFIERLIST_SKILL, 0));
			if (hSkill == NULL)
				return;
			SkillsSetNodeFlags(hSkill, SkillsGetNodeFlags(hSkill) | 4);
			PlrModeStartID(ptGame, hEnemy, hSkill, PLRMODE_SKILL1, UnitGetType(hAttacker), UnitGetId(hAttacker), FALSE);
			break;
		}
		if (wFlags & DAMAGE_SKILL12)
		{
			void *ptList;
			void *hSkill;

			ptList = StatsFindListByState(hEnemy, STATE_AVOID);
			if (ptList == NULL)
				return;
			hSkill = SkillsFindByKeyAnyItem(hEnemy, StatsListGetValueA(ptList, STATS_MODIFIERLIST_SKILL, 0));
			if (hSkill == NULL)
				return;
			SkillsSetNodeFlags(hSkill, SkillsGetNodeFlags(hSkill) | 4);
			PlrModeStartID(ptGame, hEnemy, hSkill, PLRMODE_SKILL1, UnitGetType(hAttacker), UnitGetId(hAttacker), FALSE);
			break;
		}
		if (wFlags & DAMAGE_SKILL1D)
		{
			void *ptList;
			SKILLSTXT *ptSkill;
			int nSkill;

			ptList = StatsFindListByState(hEnemy, STATE_EVADE);
			if (ptList == NULL)
				return;
			nSkill = StatsListGetValueA(ptList, STATS_MODIFIERLIST_SKILL, 0);
			if (!SkillsFindByKeyAnyItem(hEnemy, nSkill))
				return;
			ptSkill = SkillsGetRec(nSkill);
			if (ptSkill == NULL || ptSkill->stsound <= 0)
				return;
			SUnitSetEvent(hEnemy, 12, hEnemy);
			return;
		}
		if (wFlags & (DAMAGE_8000 | DAMAGE_BLOCK))
		{
			int nLast;
			int nFaster;

			if (wFlags & DAMAGE_NOINTERRUPT)
				return;
			nLast = StatsUnitGetValue(hEnemy, STATS_LASTBLOCKFRAME, 0);
			nFaster = StatsUnitGetValue(hEnemy, STATS_ITEM_FASTERBLOCKRATE, 0);
			if (ptGame->nFrame - nLast <= nFaster / 8 + 15)
				return;
			PlrModeStartXY(ptGame, hEnemy, NULL, PLRMODE_BLOCK, 0, 0, FALSE);
			StatsUnitSetValue(hEnemy, STATS_LASTBLOCKFRAME, ptGame->nFrame, 0);
			return;
		}
		if (wFlags & DAMAGE_KILL)
		{
			if (hEnemy == NULL || UnitGetMode(hEnemy) == PLRMODE_DEATH || UnitGetMode(hEnemy) == PLRMODE_DEAD)
				return;
			PlrModeStartID(ptGame, hEnemy, NULL, 0, UnitGetType(hAttacker), UnitGetId(hAttacker), FALSE);
			return;
		}
		if (wFlags & DAMAGE_KNOCKBACK)
		{
			PlrModeStartID(ptGame, hEnemy, NULL, PLRMODE_KNOCK_BACK, UnitGetType(hAttacker), UnitGetId(hAttacker), FALSE);
			return;
		}
		if (wFlags & DAMAGE_GETHIT)
		{
			if (StatsFindListByState(hEnemy, STATE_STUNNED) || !SUnitDmgNoGetHit(hEnemy, ptDamage, ptDamage->dwHitClass))
			{
				PlrModeStartXY(ptGame, hEnemy, NULL, PLRMODE_GET_HIT, ptDamage->nTotalDamage, 0, FALSE);
				return;
			}
		}
		else if (!(wFlags & DAMAGE_NOINTERRUPT))
			return;
		UnitRoomAddToChangedList(hEnemy);
		UnitSetFlag0(hEnemy, UNITFLAG0_8000);
		return;
	}
}

static BOOL SUnitDmgNoGetHit(UNIT *hUnit, DAMAGE *ptDamage, DWORD dwHitClass)
{
	int nMax;
	int nDivisor;

	if (StatsGetState(hUnit, STATE_FREEZE))
		return TRUE;
	if (ptDamage->nPoisonDamage && ptDamage->nPoisonDamage == ptDamage->nTotalDamage)
		return TRUE;
	if (ptDamage->nTotalDamage < 256)
		return TRUE;
	nMax = StatsUnitCalcMaxHp(hUnit);
	switch (dwHitClass)
	{
	case 2:
		nDivisor = 8;
		break;
	case 6:
		nDivisor = 8;
		break;
	case 10:
		nDivisor = 8;
		break;
	case 11:
		nDivisor = 8;
		break;
	case 5:
		nDivisor = 64;
		break;
	case 4:
		nDivisor = 32;
		break;
	case 8:
		nDivisor = 32;
		break;
	case 1:
		nDivisor = 16;
		break;
	case 3:
		nDivisor = 16;
		break;
	case 7:
		nDivisor = 16;
		break;
	case 9:
		nDivisor = 16;
		break;
	case 12:
		nDivisor = 16;
		break;
	default:
		nDivisor = 16;
		break;
	}
	if (ptDamage->nTotalDamage < nMax / nDivisor)
		return TRUE;
	if (ptDamage->nTotalDamage < nMax / (nDivisor / 2) && !(SeedStep(&hUnit->tSeed) & 1))
		return TRUE;
	if (ptDamage->nTotalDamage < nMax / (nDivisor / 4) && !(SeedStep(&hUnit->tSeed) & 3))
		return TRUE;
	if (UnitGetType(hUnit) == UNIT_MONSTER && !MonStats2ReadMode(UnitGetClass(hUnit), MONMODE_GET_HIT))
		return TRUE;
	return FALSE;
}

static DWORD __fastcall SUnitDmgPickElement(DAMAGE *ptDamage, DWORD dwHitClass)
{
	DWORD dwFlag;
	int nPick;
	int nEnd;

	dwFlag = 0;
	nPick = sgbDamagePick % NUM_DAMAGE_PICKS;
	sgbDamagePick++;
	for (nEnd = nPick + NUM_DAMAGE_PICKS; nPick < nEnd; nPick++)
	{
		if (*(int *)((BYTE *)ptDamage + sgatDamagePicks[nPick].nOffset) > 0)
		{
			dwFlag = sgatDamagePicks[nPick].dwFlag;
			break;
		}
	}
	if (!dwFlag && (ptDamage->wFlags & DAMAGE_DOUBLED))
		dwFlag = 16;
	if (!dwHitClass)
		dwHitClass = 13;
	return dwFlag | dwHitClass;
}

static __inline void SUnitDmgWear(GAME *ptGame, UNIT *hTarget, UNIT *hAttacker)
{
	UNIT *ahItems[7];
	UNIT *hItem;
	void *ptInventory;
	int nTotal;
	DWORD nPick;
	int i;

	if (hAttacker != NULL && UnitGetType(hAttacker) == UNIT_PLAYER)
	{
		hItem = PlayerGetSkillWeapon(hAttacker);
		if (hItem != NULL)
			ITEMSWear(ptGame, hAttacker, hItem);
	}
	if (hTarget == NULL)
		return;
	if (UnitGetType(hTarget) != UNIT_PLAYER)
		return;
	ptInventory = hTarget->ptInventory;
	if (ptInventory == NULL)
		return;
	nTotal = 0;
	memset(ahItems, 0, sizeof(ahItems));
	for (i = 0; i < snDurBodyTblSize; i++)
	{
		hItem = INVENTORYGetLocSlot(ptInventory, sgatDurBodyTbl[i].nLoc);
		if (hItem == NULL)
			continue;
		if (ITEMSIsA(hItem, ITEMTYPE_ARMOR))
		{
			ahItems[i] = hItem;
			nTotal += sgatDurBodyTbl[i].nChance;
		}
	}
	if (nTotal <= 0)
		return;
	i = GameRoll(&hTarget->tSeed, snDurBodyTblSize);
	nPick = SeedRoll(&hTarget->tSeed, nTotal);
	do
	{
		if (ahItems[i] != NULL)
		{
			if ((int)nPick < sgatDurBodyTbl[i].nChance)
			{
				ITEMSWear(ptGame, hTarget, ahItems[i]);
				return;
			}
			nPick -= sgatDurBodyTbl[i].nChance;
		}
		i = (i + 1) % snDurBodyTblSize;
	} while ((int)nPick >= 0);
}

void __fastcall SUnitDmgDeliver(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, int nReach)
{
	DAMAGE tDamage;
	DAMAGEHOLD *ptHold;

	if (!hAttacker || !hTarget)
		return;
	for (ptHold = hAttacker->ptDamageHold; ptHold; ptHold = ptHold->ptNext)
	{
		if (ptHold->eType == UnitGetType(hAttacker) && ptHold->dwUnitId == UnitGetId(hAttacker) && ptHold->eTargetType == UnitGetType(hTarget) && ptHold->dwTargetId == UnitGetId(hTarget))
			break;
	}
	if (!ptHold)
		return;
	tDamage = ptHold->tDamage;
	if (UnitTestPositionClear(hAttacker, hTarget, UnitGetType(hAttacker) == UNIT_MONSTER ? 3 : 1))
	{
		if (tDamage.wFlags & DAMAGE_HIT)
		{
			if (UnitGetType(hAttacker) != UNIT_OBJECT)
			{
				switch (UnitGetType(hAttacker))
				{
				case UNIT_PLAYER:
					if (UnitGetMode(hAttacker) == PLRMODE_DEATH)
						return;
					break;
				case UNIT_MONSTER:
					if (hAttacker->dwMode == MONMODE_DEATH)
						return;
					break;
				}
			}
			tDamage.dwFlags0 = DAMAGE0_20;
			SUnitDmgApply(ptGame, hAttacker, hTarget, FALSE, &tDamage);
			if (tDamage.nOverlayId > 0)
				UnitAddAnimOverlay(hTarget, tDamage.nOverlayId, 0);
			if (!tDamage.bFixedHitClass && !(tDamage.dwHitClass & 15))
				tDamage.dwHitClass |= UnitGetStateByte(hAttacker);
			SUnitDmgWear(ptGame, hTarget, hAttacker);
		}
		SUnitEventRun(ptGame, UNITEVENT_DOMELEEATTACK, hAttacker, hTarget, &tDamage);
		SUnitEventRun(ptGame, UNITEVENT_ATTACKEDINMELEE, hTarget, hAttacker, &tDamage);
		if (tDamage.wFlags & DAMAGE_HIT)
		{
			if (UnitGetType(hAttacker) != UNIT_OBJECT)
			{
				switch (UnitGetType(hAttacker))
				{
				case UNIT_PLAYER:
					if (UnitGetMode(hAttacker) == PLRMODE_DEATH)
						return;
					break;
				case UNIT_MONSTER:
					if (UnitGetMode(hAttacker) == MONMODE_DEATH)
						return;
					break;
				}
			}
			SkillsThornsHit(ptGame, hAttacker, hTarget, &tDamage);
		}
		SUnitDmgReact(ptGame, hAttacker, hTarget, &tDamage);
	}
	SUnitDmgFreeHold(ptGame, hAttacker, hTarget);
}

DAMAGE *__fastcall SUnitDmgFindHeld(UNIT *hUnit, UNIT *hTarget)
{
	DAMAGEHOLD *ptHold;

	if (!hUnit || !hTarget)
		return NULL;
	for (ptHold = hUnit->ptDamageHold; ptHold; ptHold = ptHold->ptNext)
	{
		if (ptHold->eType == UnitGetType(hUnit) && ptHold->dwUnitId == UnitGetId(hUnit) && ptHold->eTargetType == UnitGetType(hTarget) && ptHold->dwTargetId == UnitGetId(hTarget))
			return &ptHold->tDamage;
	}
	return NULL;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0057d700) */
WORD __fastcall SUnitDmgGetHeldFlags(UNIT *hUnit, UNIT *hTarget)
{
	DAMAGEHOLD *ptHold;

	if (!hUnit || !hTarget)
		return 0;
	for (ptHold = hUnit->ptDamageHold; ptHold; ptHold = ptHold->ptNext)
	{
		if (ptHold->eType == UnitGetType(hUnit) && ptHold->dwUnitId == UnitGetId(hUnit) && ptHold->eTargetType == UnitGetType(hTarget) && ptHold->dwTargetId == UnitGetId(hTarget))
			return (BYTE)ptHold->tDamage.wFlags;
	}
	return 0;
}

BOOL __stdcall SUnitDmgRollRange(UNIT *hUnit, int *pnFirst, int *pnSecond)
{
	*pnFirst = SeedRoll(&hUnit->tSeed, *pnFirst);
	*pnSecond = SeedRoll(&hUnit->tSeed, *pnSecond);
	return *pnFirst >= *pnSecond;
}

static __inline void SUnitDmgCutDefense(UNIT *hAttacker, UNIT *hTarget, int *pnRating, int *pnDefense)
{
	int nValue;

	if (StatsGetTotalValue(hAttacker, STATS_ITEM_IGNORETARGETAC, 0) && UnitGetType(hTarget) == UNIT_MONSTER && !MonsterUniqueTestFlags(hTarget, MONUNIQUE_UNIQUE | MONUNIQUE_SUPER)
		&& !MonsterRegionUnitIsBoss(0, hTarget) && !MonsterGetHirelingKind(hTarget))
		*pnDefense = 0;
	nValue = StatsGetTotalValue(hAttacker, STATS_ITEM_FRACTIONALTARGETAC, 0);
	if (nValue > 0)
	{
		if (UnitGetType(hTarget) == UNIT_PLAYER
			|| (UnitGetType(hTarget) == UNIT_MONSTER && (MonsterRegionUnitIsBoss(0, hTarget) || MonsterUniqueTestFlags(hTarget, MONUNIQUE_SUPER) || MonsterGetHirelingKind(hTarget))))
			nValue /= 2;
		nValue = D2Min(D2Max(nValue, 0), 100);
		*pnDefense -= UnitCalcPercent(*pnDefense, nValue, 100);
	}
	nValue = StatsGetTotalValue(hAttacker, STATS_ITEM_DEMON_TOHIT, 0);
	if (nValue && MonsterRegionUnitIsDemon(hTarget))
		*pnRating += nValue;
	nValue = StatsGetTotalValue(hAttacker, STATS_ITEM_UNDEAD_TOHIT, 0);
	if (nValue && MonsterRegionUnitIsUndead(hTarget))
		*pnRating += nValue;
}

static __inline void SUnitDmgPreventHeal(UNIT *hAttacker, UNIT *hTarget)
{
	SKILLSTATE tState;

	if (UnitGetType(hAttacker) == UNIT_PLAYER && UnitGetType(hTarget) == UNIT_MONSTER && StatsGetTotalValue(hAttacker, STATS_ITEM_PREVENTHEAL, 0))
	{
		memset(&tState, 0, sizeof(tState));
		tState.hSource = hAttacker;
		tState.hTarget = hTarget;
		tState.nSkill = 0;
		tState.nLevel = 1;
		tState.nDuration = 120000;
		tState.dwStatId = STATS_ARMORCLASS;
		tState.nStatValue = 0;
		tState.dwState = 52;
		SkillsSetState(&tState);
	}
}

BOOL __fastcall SUnitDmgRollHit(UNIT *hAttacker, UNIT *hTarget, int nToHit, BOOL bMissile)
{
	STATENTRY atEntries[128];
	MONSTATS *ptStats;
	UNIT *hWeapon;
	int nChance;
	int nTargetLevel;
	int nLevel;
	int nDefense;
	int nRating;
	int nPercent;
	int nMonsterKind;
	int nEntries;
	int nRoll;
	int i;

	if (hTarget == NULL || hAttacker == NULL)
		return FALSE;
	nTargetLevel = StatsUnitGetValue(hTarget, STATS_LEVEL, 0);
	nDefense = UnitCalcArmorClassWithBonus(hTarget);
	if (bMissile)
		nDefense += StatsUnitGetValue(hTarget, STATS_ARMORCLASS_VS_MISSILE, 0);
	else
		nDefense += StatsUnitGetValue(hTarget, STATS_ARMORCLASS_VS_HTH, 0);
	nLevel = StatsUnitGetValue(hAttacker, STATS_LEVEL, 0);
	nRating = 0;
	nPercent = 0;
	if (hAttacker->eType == UNIT_PLAYER)
	{
		nRating = UnitGetAttackerIndexedValue(hAttacker);
		SUnitDmgCutDefense(hAttacker, hTarget, &nRating, &nDefense);
		if (!bMissile)
		{
			hWeapon = PlayerGetSkillWeapon(hAttacker);
			if (hWeapon != NULL)
				nPercent = SkillsGetItemSkillValueAny(hAttacker, hWeapon, 0, 0);
		}
		nPercent += StatsGetTotalValue(hAttacker, STATS_ITEM_TOHIT_PERCENT, 0) + nToHit;
		ptStats = UnitReadMonStats(hTarget);
		if (ptStats != NULL && ptStats->MonType > 0)
		{
			nMonsterKind = ptStats->MonType;
			nEntries = StatsUnitGetStatEntries(hAttacker, STATS_ATTACK_VS_MONTYPE, atEntries, 128);
			for (i = 0; i < nEntries; i++)
			{
				if (SUnitDmgTestMonType(atEntries[i].wLayer, nMonsterKind))
					nPercent += atEntries[i].nValue;
			}
		}
	}
	else
	{
		nRating = StatsUnitGetValue(hAttacker, STATS_TOHIT, 0);
		nRating += 5 * StatsUnitGetValue(hAttacker, STATS_DEXTERITY, 0) + nToHit;
		nPercent = StatsGetTotalValue(hAttacker, STATS_ITEM_TOHIT_PERCENT, 0);
	}
	nRating += UnitCalcPercent(nRating, nPercent, 100);
	if (nDefense < 0)
	{
		nRating -= nDefense;
		nDefense = 0;
	}
	if (nRating < 0)
	{
		nDefense -= nRating;
		nRating = 0;
	}
	if (nDefense < 0)
		nDefense = 0;
	nChance = 100;
	if (nRating + nDefense)
		nChance = 100 * nRating / (nRating + nDefense);
	nChance = 2 * nLevel * nChance / (nLevel + nTargetLevel);
	nChance = D2Min(D2Max(nChance, 5), 95);
	nRoll = SeedRoll(&hAttacker->tSeed, 100);
	DebugHitRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll);
	if (nRoll < nChance)
	{
		SUnitDmgPreventHeal(hAttacker, hTarget);
		return TRUE;
	}
	return FALSE;
}

WORD __fastcall SUnitDmgHit(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, int nToHit, int nReach)
{
	DWORD dwFlags;
	DWORD dwAvoid;
	int nRange;

	dwFlags = 0;
	if (hAttacker == NULL || hTarget == NULL)
		return 0;
	if (UnitGetType(hAttacker) != UNIT_PLAYER && UnitGetType(hAttacker) != UNIT_MONSTER)
		return 0;
	if (UnitGetType(hTarget) != UNIT_PLAYER && UnitGetType(hTarget) != UNIT_MONSTER)
		return 0;
	if (!SUnitIsHostile(ptGame, hAttacker, hTarget))
		return 0;
	switch (UnitGetType(hTarget))
	{
	case UNIT_PLAYER:
		if (UnitGetMode(hTarget) == PLRMODE_RUN)
			dwFlags = DAMAGE_HIT;
		break;
	case UNIT_MONSTER:
		if (!MonsterEvalIsAlive(hTarget))
			return 0;
		break;
	}
	nRange = UnitGetType(hAttacker) == UNIT_MONSTER ? 3 : 1;
	if (nReach)
		nRange -= UnitGetWeaponNumber(hAttacker) + nReach;
	if (!UnitTestPositionClear(hAttacker, hTarget, nRange))
		return 0;
	if (!(dwFlags & DAMAGE_HIT))
	{
		if (SUnitDmgRollHit(hAttacker, hTarget, nToHit, FALSE))
			dwFlags |= DAMAGE_HIT;
	}
	if (dwFlags & DAMAGE_HIT)
	{
		dwAvoid = SUnitDmgBlock(ptGame, hAttacker, hTarget, FALSE, TRUE);
		if (dwAvoid & 2)
			dwFlags |= DAMAGE_SKILL12;
		if (dwAvoid & 4)
			dwFlags |= DAMAGE_SKILLD;
		if (dwAvoid & 16)
			dwFlags |= DAMAGE_8000;
		if (dwAvoid & 1)
			dwFlags |= DAMAGE_BLOCK;
		if (dwAvoid)
			dwFlags &= 65534;
	}
	if (dwFlags & DAMAGE_BLOCK)
		dwFlags &= 65534;
	if ((dwFlags & DAMAGE_HIT) && !StatsGetState(hTarget, STATE_UNINTERRUPTABLE))
		dwFlags |= DAMAGE_GETHIT;
	return (WORD)dwFlags;
}

void __fastcall SUnitDmgHold(GAME *ptGame, UNIT *hUnit, UNIT *ptDestUnit, DAMAGE *ptDamage, BYTE bScale)
{
	DAMAGEHOLD *ptHold;
	DWORD eType;
	int nDamage;

	if (hUnit == NULL || ptDestUnit == NULL)
		return;
	eType = UnitGetType(hUnit);
	if (!(ptDamage->wFlags & DAMAGE_DODGED) && (ptDamage->wFlags & DAMAGE_HIT))
	{
		if (!(ptDamage->dwFlags0 & DAMAGE0_HELD))
			SUnitDmgRoll(ptGame, hUnit, ptDestUnit, ptDamage, FALSE, bScale);
		SUnitDmgResist(ptGame, hUnit, ptDestUnit, ptDamage);
		nDamage = ptDamage->nPoisonDamage + ptDamage->nColdDamage + ptDamage->nMagicDamage + ptDamage->nLightningDamage + ptDamage->nFireDamage + ptDamage->nPhysicalDamage;
		if (eType == UNIT_MONSTER)
			nDamage += ptDamage->nLifeDrain;
		if ((int)(nDamage & 0xFFFFFF00) > (int)(StatsUnitGetValue(ptDestUnit, STATS_HITPOINTS, 0) & 0xFFFFFF00))
			ptDamage->wFlags |= DAMAGE_KILL;
	}
	if (ptDestUnit->eType != UNIT_MONSTER && ptDestUnit->eType != UNIT_PLAYER)
		return;
#line 1983
	ptHold = (DAMAGEHOLD *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(DAMAGEHOLD));
	ptHold->ptGame = ptGame;
	ptHold->eType = hUnit->eType;
	ptHold->dwUnitId = hUnit->dwId;
	ptHold->eTargetType = ptDestUnit->eType;
	ptHold->dwTargetId = ptDestUnit->dwId;
	ptHold->tDamage = *ptDamage;
	ptHold->ptNext = hUnit->ptDamageHold;
	hUnit->ptDamageHold = ptHold;
}

DWORD __fastcall SUnitDmgBlock(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, BOOL bMissile, BOOL bBlock)
{
	int nBlock;
	int nRoll;

	if (!bBlock)
		return SUnitDmgEvade(hAttacker, hTarget, bMissile);
	nBlock = UnitCalcBlockChance(hTarget, ptGame->fExpansion);
	if (nBlock <= 0)
		return SUnitDmgEvade(hAttacker, hTarget, bMissile);
	if (UnitGetType(hTarget) == UNIT_PLAYER && UnitTestModeGroup(hTarget) && UnitGetMode(hTarget) != PLRMODE_WALK)
		nBlock /= 3;
	nRoll = SeedRoll(&hTarget->tSeed, 100);
	DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nBlock, nRoll, "blocks");
	if (nRoll >= nBlock)
		return SUnitDmgEvade(hAttacker, hTarget, bMissile);
	return 1;
}

static int SUnitDmgCalcWeaponBlock(UNIT *hUnit);

DWORD __fastcall SUnitDmgEvade(UNIT *hAttacker, UNIT *hTarget, BOOL bMissile)
{
	DWORD dwResult;
	int nChance;
	int nRoll;

	dwResult = 0;
	if (UnitGetType(hTarget) == UNIT_PLAYER)
	{
		if (UnitGetMode(hTarget) == PLRMODE_RUN || UnitGetMode(hTarget) == PLRMODE_WALK)
		{
			nChance = StatsUnitGetValue(hTarget, STATS_PASSIVE_EVADE, 0);
			if (nChance > 0)
			{
				nRoll = SeedRoll(&hTarget->tSeed, 100);
				DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "evades");
				if (nRoll < nChance)
					dwResult = 8;
			}
			return dwResult;
		}
		nChance = SUnitDmgCalcWeaponBlock(hTarget);
		if (nChance > 0)
		{
			DWORD nClass;

			COMPOSITGetUnitWeaponClass(hTarget, hTarget->ptInventory, &nClass, -1, TRUE);
			if (nClass == WEAPONCLASS_D)
			{
				nRoll = SeedRoll(&hTarget->tSeed, 100);
				DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "block");
				if (nRoll < nChance)
					return 16;
			}
		}
		if (!bMissile)
		{
			nChance = StatsUnitGetValue(hTarget, STATS_PASSIVE_DODGE, 0);
			if (nChance > 0)
			{
				nRoll = SeedRoll(&hTarget->tSeed, 100);
				DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "dodges");
				if (nRoll < nChance)
					return 4;
			}
		}
		else
		{
			nChance = StatsUnitGetValue(hTarget, STATS_PASSIVE_AVOID, 0);
			if (nChance > 0)
			{
				nRoll = SeedRoll(&hTarget->tSeed, 100);
				DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "avoids");
				if (nRoll < nChance)
					return 2;
			}
		}
	}
	else
	{
		if (UnitGetMode(hTarget) == MONMODE_RUN || UnitGetMode(hTarget) == MONMODE_WALK)
		{
			nChance = StatsUnitGetValue(hTarget, STATS_PASSIVE_EVADE, 0);
			if (nChance > 0)
			{
				nRoll = SeedRoll(&hTarget->tSeed, 100);
				DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "evades");
				if (nRoll < nChance)
					dwResult = 8;
			}
			return dwResult;
		}
		nChance = SUnitDmgCalcWeaponBlock(hTarget);
		if (nChance > 0)
		{
			DWORD nClass;

			COMPOSITGetUnitWeaponClass(hTarget, hTarget->ptInventory, &nClass, -1, TRUE);
			if (nClass == WEAPONCLASS_D)
			{
				nRoll = SeedRoll(&hTarget->tSeed, 100);
				DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "block");
				if (nRoll < nChance)
					return 16;
			}
		}
		if (!bMissile)
		{
			nChance = StatsUnitGetValue(hTarget, STATS_PASSIVE_DODGE, 0);
			if (nChance > 0)
			{
				nRoll = SeedRoll(&hTarget->tSeed, 100);
				DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "dodges");
				if (nRoll < nChance)
					return 4;
			}
		}
		else
		{
			nChance = StatsUnitGetValue(hTarget, STATS_PASSIVE_AVOID, 0);
			if (nChance > 0)
			{
				nRoll = SeedRoll(&hTarget->tSeed, 100);
				DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "avoids");
				if (nRoll < nChance)
					return 2;
			}
		}
	}
	return 0;
}

static int SUnitDmgCalcWeaponBlock(UNIT *hUnit)
{
	STATENTRY atEntries[32];
	void *ptInventory;
	UNIT *hFirst;
	UNIT *hSecond;
	int nEntries;
	int nBest;
	int nType;
	int nValue;
	int i;

	if (hUnit == NULL)
		return 0;
	ptInventory = hUnit->ptInventory;
	hFirst = NULL;
	hSecond = NULL;
	if (ptInventory != NULL)
	{
		hFirst = INVENTORYGetLocSlot(ptInventory, BODYLOC_RARM);
		hSecond = INVENTORYGetLocSlot(ptInventory, BODYLOC_LARM);
	}
	nEntries = StatsUnitGetStatEntries(hUnit, STATS_PASSIVE_WEAPONBLOCK, atEntries, 32);
	nBest = 0;
	for (i = 0; i < nEntries; i++)
	{
		nType = atEntries[i].wLayer;
		nValue = atEntries[i].nValue;
		if (nType <= 0)
			nBest = nValue;
		else if (hSecond != NULL && ITEMSIsA(hSecond, nType))
		{
			if (nValue > nBest)
				nBest = nValue;
		}
		else if (hFirst != NULL && ITEMSIsA(hFirst, nType))
		{
			if (nValue > nBest)
				nBest = nValue;
		}
	}
	return nBest;
}

BOOL __fastcall SUnitDmgSplash(GAME *ptGame, UNIT *hSource, int nX, int nY, int nRadius, DAMAGE *ptDamage, BOOL bOwner, BOOL bOwnerOwner, PFNSPLASHTEST pfnCallBack, DWORD dwFlags)
{
	UNITFINDDATA tFind;
	UNITFINDARGS tArgs;
	DAMAGE tDamage;
	GAMEROOM *hRoom;
	UNIT *hOwner;
	UNIT *hOwnerOwner;
	BOOL bResult;
	int i;

	bResult = FALSE;
	hRoom = UnitGetPathRoom(hSource);
	hRoom = RoomFindAt(hRoom, nX, nY);
	if (!dwFlags)
		dwFlags = 1411;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = dwFlags;
	tArgs.nDistance = nRadius;
	tArgs.nX = nX;
	tArgs.nY = nY;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRadius, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	hOwner = SUnitGetOwner(ptGame, hSource);
	hOwnerOwner = hOwner != NULL ? SUnitGetOwner(ptGame, hOwner) : NULL;
	if (hOwner == NULL)
	{
		UnitFindsFreeArray(&tFind);
		return FALSE;
	}
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (hOwnerOwner == tFind.phUnitsArray[i] && !bOwnerOwner)
			continue;
		if (hOwner == tFind.phUnitsArray[i] && !bOwner)
			continue;
		if (!SUnitIsHostile(ptGame, hOwner, tFind.phUnitsArray[i]))
			continue;
		if (!SkillsAddFieldB(nX, nY, tFind.phUnitsArray[i], 2053))
			continue;
		tDamage = *ptDamage;
		if (pfnCallBack)
		{
#line 3463
			D2ASSERTCODE(pfnCallBack);
			if (pfnCallBack(ptGame, hSource, tFind.phUnitsArray[i]))
			{
				MissModeApplyDamage(ptGame, hSource, tFind.phUnitsArray[i], &tDamage);
				bResult = TRUE;
			}
		}
		else
		{
			MissModeApplyDamage(ptGame, hSource, tFind.phUnitsArray[i], &tDamage);
			bResult = TRUE;
		}
	}
	UnitFindsFreeArray(&tFind);
	return bResult;
}

void __fastcall SUnitDmgAddSkillDamage(UNIT *hUnit, int nSkill, int nLevel, DAMAGE *ptDamage)
{
	SkillsPhysDamage(hUnit, ptDamage, nSkill, nLevel);
	SkillsElemDamage(hUnit, ptDamage, nSkill, nLevel);
}

void __fastcall SUnitDmgSkillDamage(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel, DAMAGE *ptDamage)
{
	int nMin;
	int nMax;

	if (SkillsGetRec(nSkill) == NULL)
		return;
	nMin = SkillsCalcValueA(hUnit, nSkill, nLevel, 0);
	nMax = SkillsCalcValueB(hUnit, nSkill, nLevel, 0);
	ptDamage->nPhysicalDamage = SUnitDmgRollDamage(hUnit, FALSE, NULL, nMin, nMax, 0, 0, 128);
	SkillsElemDamage(hUnit, ptDamage, nSkill, nLevel);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0057e350) */
int __fastcall SUnitDmgScaleShifted(int nValue, int nRatio, int nShift)
{
	if (nShift > 0 && nShift < 32)
	{
		if (nValue > (2147483647 >> (nShift + (nRatio >> nShift))))
			return nRatio * (nValue >> nShift);
		return nValue * nRatio >> nShift;
	}
	return nValue;
}

static __inline UNIT *SUnitDmgFindExpPlayer(GAME *ptGame, UNIT *hUnit, UNIT *hKiller)
{
	UNIT *hOwner;
	void *ptList;
	DWORD eType;

	switch (UnitGetType(hKiller))
	{
	case UNIT_PLAYER:
		return hKiller;
	case UNIT_MONSTER:
		hOwner = AiGetOwner(hKiller);
		ptList = NULL;
		if (StatsUnitTestOwnedState(hKiller))
			ptList = StatsFindListByMask(hKiller, 2048);
		if (StatsUnitTestOwnedState(hUnit))
			ptList = StatsFindListByMask(hUnit, 2048);
		if (ptList != NULL)
		{
			eType = StatsGetListSourceType(ptList);
			hOwner = SUnitFind(ptGame, eType, StatsGetListSourceId(ptList));
		}
		if (UnitGetType(hOwner) == UNIT_PLAYER)
			return hOwner;
		return NULL;
	default:
		return NULL;
	}
}

static __inline void SUnitDmgAwardParty(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit, int nLevel, int nMonLevel, int nExp)
{
	PARTYEXP tShare;
	int nTotal;
	float fShare;
	int i;
	UNIT *hMember;
	int nMemberLevel;
	int nMemberExp;

	memset(&tShare, 0, sizeof(tShare));
	tShare.hVictim = hUnit;
	PartyForEachInLevel(ptGame, hPlayer, SUnitDmgCollectMember, &tShare);
	if (tShare.nMembers <= 0 || tShare.nLevelSum <= 0)
		return;
	if (tShare.nMembers == 1)
	{
		nExp = SUnitDmgCalcExp(ptGame, hPlayer, nLevel, nMonLevel, nExp);
		SUnitDmgAddExp(ptGame, hPlayer, nLevel, nExp);
		return;
	}
	nTotal = nExp + 89 * (nExp * (tShare.nMembers - 1)) / 256;
	fShare = (float)nTotal / (float)tShare.nLevelSum;
	for (i = 0; i < tShare.nMembers; i++)
	{
		hMember = tShare.ahMembers[i];
		nMemberLevel = tShare.anLevels[i];
		nMemberExp = SUnitDmgCalcExp(ptGame, hMember, nMemberLevel, nMonLevel, (int)((float)nMemberLevel * fShare));
		SUnitDmgAddExp(ptGame, hMember, nMemberLevel, nMemberExp);
	}
}

void __fastcall SUnitDmgAwardExp(GAME *ptGame, UNIT *hKiller, UNIT *hUnit)
{
	UNIT *hPlayer;
	UNIT *hPet;
	int nExp;
	int nMonLevel;
	int nLevel;
	int nPetExp;

	if (hKiller == NULL || hUnit == NULL)
		return;
	if (UnitGetType(hKiller) != UNIT_PLAYER && UnitGetType(hKiller) != UNIT_MONSTER)
		return;
	nExp = StatsUnitGetBaseValue(hUnit, STATS_EXPERIENCE, 0);
	if (nExp <= 0)
		return;
	hPlayer = SUnitDmgFindExpPlayer(ptGame, hUnit, hKiller);
	if (hPlayer == NULL)
		return;
	nMonLevel = StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0);
	hPet = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIREABLE, 0);
	if (hPet != NULL)
	{
		nLevel = StatsUnitGetBaseValue(hPet, STATS_LEVEL, 0);
		nPetExp = SUnitDmgCalcExp(ptGame, hPet, nLevel, nMonLevel, nExp);
		if (hKiller != hPet)
			nPetExp = 86 * nPetExp / 256;
		SUnitDmgAwardHirelingExp(ptGame, hPlayer, hPet, nLevel, nPetExp);
	}
	nLevel = StatsUnitGetBaseValue(hPlayer, STATS_LEVEL, 0);
	if (SUnitGetParty(hPlayer) != PARTY_NONE)
		SUnitDmgAwardParty(ptGame, hPlayer, hUnit, nLevel, nMonLevel, nExp);
	else
	{
		nExp = SUnitDmgCalcExp(ptGame, hPlayer, nLevel, nMonLevel, nExp);
		SUnitDmgAddExp(ptGame, hPlayer, nLevel, nExp);
	}
}

static const int sganExpUnitHigher[11] = { 256, 256, 256, 256, 256, 256, 207, 159, 110, 61, 13 };
static const int sganExpMonsterHigher[11] = { 256, 256, 256, 256, 256, 256, 225, 174, 92, 38, 5 };

static int SUnitDmgScaleExpByLevels(int nLevel, int nMonLevel, int nExp)
{
	int nFactor;

	if (nMonLevel <= nLevel)
	{
		nFactor = sganExpUnitHigher[nLevel - nMonLevel < 11 ? nLevel - nMonLevel : 10];
		if (nFactor != 256)
			nExp = UnitCalcPercent(nExp, nFactor, 256);
	}
	else if (nLevel >= 25 && nMonLevel > 0)
		nExp = UnitCalcPercent(nExp, nLevel, nMonLevel);
	else
	{
		nFactor = sganExpMonsterHigher[nMonLevel - nLevel < 11 ? nMonLevel - nLevel : 10];
		if (nFactor != 256)
			nExp = UnitCalcPercent(nExp, nFactor, 256);
	}
	return nExp;
}

static int SUnitDmgScaleExpByRatio(int nLevel, int nExp)
{
	int nRatio;
	int nShift;

	if (nExp <= 0)
		return nExp;
	nRatio = DataTblsGetExpRatio(nLevel);
	nShift = DataTblsGetExpRatio(0);
	if (nShift > 0 && nShift < 32)
	{
		if (nExp > (2147483647 >> (nShift + (nRatio >> nShift))))
			nExp = nRatio * (nExp >> nShift);
		else
			nExp = nExp * nRatio >> nShift;
	}
	return nExp;
}

static DWORD SUnitDmgCapHirelingExp(GAME *ptGame, UNIT *hUnit, int nLevel, DWORD nExp)
{
	UNIT *hOwner;
	PETDATA *ptPet;
	HIRELINGTXT *ptHireling;
	DWORD dwThis;
	DWORD dwCap;

	if (hUnit == NULL || UnitGetType(hUnit) != UNIT_PLAYER)
	{
		hOwner = AiGetOwner(hUnit);
		if (hOwner == NULL || UnitGetType(hOwner) != UNIT_PLAYER)
			return 0;
		ptPet = PlayerPetsGetData(hOwner, UnitGetId(hUnit));
		if (ptPet == NULL)
			return 0;
		ptHireling = MonsterTblsGetHireling(ptGame->fExpansion, ptPet->dwField08New, nLevel);
		if (ptHireling == NULL)
			return 0;
		dwThis = MonsterKillsLogCalcExperience(nLevel, ptHireling->exp_lvl);
		dwCap = (MonsterKillsLogCalcExperience(nLevel + 1, ptHireling->exp_lvl) - dwThis) >> 6;
		if (nExp > dwCap)
			nExp = dwCap;
	}
	return nExp;
}

static int __fastcall SUnitDmgCalcExp(GAME *ptGame, UNIT *hUnit, int nLevel, int nMonLevel, int nExp)
{
	int nResult;
	int nPercent;
	int nClass;
	int nBonus;

	if (nExp > 8388607)
		nExp = 8388607;
	if (nExp <= 0)
		return 1;
	nClass = hUnit != NULL && UnitGetType(hUnit) == UNIT_PLAYER ? UnitGetClass(hUnit) : 0;
	if (nLevel >= DataTblsGetMaxLevel(nClass))
		return 0;
	nResult = SUnitDmgScaleExpByLevels(nLevel, nMonLevel, nExp);
	nResult = SUnitDmgScaleExpByRatio(nLevel, nResult);
	nPercent = StatsUnitGetValue(hUnit, STATS_ITEM_ADDEXPERIENCE, 0);
	if (nPercent)
	{
		nBonus = UnitCalcPercent(nResult, nPercent, 100);
		nResult += nBonus;
	}
	return SUnitDmgCapHirelingExp(ptGame, hUnit, nLevel, nResult);
}

static void __fastcall SUnitDmgAddExp(GAME *ptGame, UNIT *hPlayer, int nLevel, int nExp)
{
	int nOld;
	DWORD dwTotal;
	DWORD dwMax;
	int nClass;

	if (UnitGetType(hPlayer) != UNIT_PLAYER)
		return;
	nOld = StatsUnitGetBaseValue(hPlayer, STATS_EXPERIENCE, 0);
	nClass = UnitGetClass(hPlayer);
	dwTotal = nOld + nExp;
	dwMax = DataTblsGetExperience(nClass, DataTblsGetMaxLevel(nClass) - 1);
	if (dwTotal > dwMax)
		dwTotal = dwMax;
	StatsUnitSetValue(hPlayer, STATS_LASTEXP, dwTotal - nOld, 0);
	StatsUnitSetValue(hPlayer, STATS_EXPERIENCE, dwTotal, 0);
	if (nLevel != DataTblsGetLevelFromExperience(nClass, dwTotal))
	{
		PlrEvalLevelUp(ptGame, hPlayer);
		SUnitEventRun(ptGame, UNITEVENT_LEVELUP, hPlayer, NULL, NULL);
	}
}

static __inline int SUnitDmgCalcSquare(int nX, int nY)
{
	return nX * nX + nY * nY;
}

static void __fastcall SUnitDmgCollectMember(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	PARTYEXP *pnPartyExp;
	UNIT *hVictim;
	int nX;
	int nY;
	int nPlayerX;
	int nPlayerY;

	if (SUnitIsDead(hPlayer))
		return;
	pnPartyExp = (PARTYEXP *)pArg;
	hVictim = pnPartyExp->hVictim;
	if (hVictim != NULL)
	{
		nX = UnitReadX(hVictim);
		nY = UnitReadY(hVictim);
		if (!nX)
			return;
		nPlayerX = UnitReadX(hPlayer);
		nPlayerY = UnitReadY(hPlayer);
		if (!nPlayerX)
			return;
		if ((DWORD)SUnitDmgCalcSquare(nY - nPlayerY, nX - nPlayerX) > 6400)
			return;
	}
#line 3846
	D2ASSERT(pnPartyExp->nMembers < MAX_PLAYERS_PER_GAME);
	pnPartyExp->ahMembers[pnPartyExp->nMembers] = hPlayer;
	pnPartyExp->anLevels[pnPartyExp->nMembers] = StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
	pnPartyExp->nLevelSum += pnPartyExp->anLevels[pnPartyExp->nMembers];
	pnPartyExp->nMembers++;
}

static void __fastcall SUnitDmgAwardHirelingExp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel, int nExp)
{
	HIRELINGTXT *ptHireling;
	PETDATA *ptPet;
	int nMaxLevel;
	int nNewLevel;
	DWORD dwOld;
	DWORD dwTotal;

	if (nExp <= 0)
		return;
	ptPet = PlayerPetsGetData(hPlayer, UnitGetId(hHireling));
	if (ptPet == NULL)
		return;
	ptHireling = MonsterTblsGetHireling(ptGame->fExpansion, ptPet->dwField08New, nLevel);
	if (ptHireling == NULL)
		return;
	if (nLevel >= StatsUnitGetValue(hPlayer, STATS_LEVEL, 0))
		return;
	dwOld = StatsUnitGetBaseValue(hHireling, STATS_EXPERIENCE, 0);
	dwTotal = dwOld + nExp;
	nMaxLevel = DataTblsGetMaxLevel(0) - 1;
	if (nLevel >= nMaxLevel)
		return;
	StatsUnitSetValue(hHireling, STATS_EXPERIENCE, dwTotal, 0);
#line 3995
	SCmdSendUnitStatDelta(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), hHireling, STATS_EXPERIENCE, dwOld, dwTotal);
	for (nNewLevel = nLevel; nNewLevel < nMaxLevel; nNewLevel++)
	{
		if (MonsterKillsLogCalcExperience(nNewLevel + 1, ptHireling->exp_lvl) > dwTotal)
			break;
	}
	if (nNewLevel > nLevel)
	{
		MonsterAIHirelingLevelUp(ptGame, hPlayer, hHireling, nNewLevel);
		MonsterAIHirelingSendStats(ptGame, hPlayer, 0);
		SUnitSetEvent(hHireling, SOUND_HIRELINGLEVEL, hPlayer);
		SUnitEventRun(ptGame, UNITEVENT_LEVELUP, hHireling, NULL, NULL);
	}
}

void __fastcall SUnitDmgAddExpNoScale(GAME *ptGame, UNIT *hUnit, int nExp)
{
	UNIT *hOwner;
	int nLevel;

	if (hUnit == NULL || (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER))
		return;
	nLevel = StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		SUnitDmgAddExp(ptGame, hUnit, nLevel, nExp);
	else
	{
		hOwner = AiGetOwner(hUnit);
		if (UnitGetType(hOwner) == UNIT_PLAYER)
			SUnitDmgAwardHirelingExp(ptGame, hOwner, hUnit, nLevel, nExp);
	}
}

void __fastcall SUnitDmgRaiseToLevel(GAME *ptGame, UNIT *hUnit, int nNewLevel)
{
	HIRELINGTXT *ptHireling;
	PETDATA *ptPet;
	UNIT *hOwner;
	DWORD dwOld;
	DWORD dwNew;
	int nLevel;
	int nClass;

	if (hUnit == NULL || (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER))
		return;
	nLevel = StatsUnitGetBaseValue(hUnit, STATS_LEVEL, 0);
	if (nNewLevel <= nLevel)
		return;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		nClass = UnitGetClass(hUnit);
		dwOld = StatsUnitGetBaseValue(hUnit, STATS_EXPERIENCE, 0);
		dwNew = DataTblsGetExperience(nClass, nNewLevel);
		if (dwNew > dwOld)
			SUnitDmgAddExp(ptGame, hUnit, nLevel, dwNew - dwOld);
		return;
	}
	hOwner = AiGetOwner(hUnit);
	if (UnitGetType(hOwner) != UNIT_PLAYER || nLevel >= DataTblsGetMaxLevel(0))
		return;
	ptPet = PlayerPetsGetData(hOwner, UnitGetId(hUnit));
	if (ptPet == NULL)
		return;
	ptHireling = MonsterTblsGetHireling(ptGame->fExpansion, ptPet->dwField08New, nLevel);
	if (ptHireling == NULL)
		return;
	dwOld = StatsUnitGetBaseValue(hUnit, STATS_EXPERIENCE, 0);
	SUnitDmgAwardHirelingExp(ptGame, hOwner, hUnit, nLevel, MonsterKillsLogCalcExperience(nNewLevel, ptHireling->exp_lvl) - dwOld);
}
