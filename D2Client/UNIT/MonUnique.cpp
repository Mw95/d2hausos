/* The statement logic of the functions that roll the name, make the light, apply the mods, update a dying boss and send its missiles, and the text of the mods follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\MonUnique.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "D2Macros.h"
#include "MonInlines.h"

static void __fastcall MonUniqueRollName(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueCreateLight(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueClearCounter(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueAddTeleportSkill(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnFireExplosion(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnCorpseExplodeFire(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueStartQuestDeathFx(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnDeathMissiles(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueUpdateDeathAndDead(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnLightMissiles(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnRingMissiles(UNIT *ptUnit, DWORD dwMissile, DWORD dwCount);
static void __fastcall MonUniqueSpawnLightOnHit(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnBugLightning(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnSideMissiles(UNIT *ptMissile, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueRunModColumn(UNIT *ptUnit, UNIT *ptMissile, DWORD dwColumn);
static void __fastcall MonUniqueAddResistances(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnMissileAtFrame4(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnMissilesAtFrame4(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueOnModTeleportFx(UNIT *ptUnit, DWORD eMod, BOOL fUnique);

struct CHAMPIONNAME
{
	DWORD eMod;
	WORD wName;
};

static const CHAMPIONNAME sgatChampionNames[5] =
{
	{ 16, 3220 },
	{ 36, 11084 },
	{ 37, 11085 },
	{ 38, 11086 },
	{ 39, 11087 },
};
extern const int scnChampionNames = arrsize(sgatChampionNames);

static const int sganFirstMods[4] = { 1, 2, 3, 4 };

static PFNUNIQUEMOD sgapfnUniqueMod[NUM_UNIQUEMODS] =
{
	{ NULL },
	{ MonUniqueRollName },
	{ NULL },
	{ MonUniqueCreateLight },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ MonUniqueAddResistances },
	{ MonUniqueAddResistances },
	{ NULL },
	{ MonUniqueClearCounter },
	{ MonUniqueRollName },
	{ NULL },
	{ NULL },
	{ NULL },
	{ MonUniqueRollName },
	{ MonUniqueAddResistances },
	{ MonUniqueAddResistances },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ MonUniqueAddResistances },
	{ NULL },
	{ MonUniqueAddResistances },
	{ MonUniqueAddTeleportSkill },
	{ MonUniqueAddResistances },
	{ MonUniqueAddResistances },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ MonUniqueRollName },
	{ MonUniqueRollName },
	{ MonUniqueRollName },
	{ MonUniqueRollName },
	{ NULL },
	{ NULL },
	{ NULL },
};
static PFNUNIQUEMOD spfnUniqueModMode[NUM_UNIQUEMODS][5] =
{
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, MonUniqueSpawnCorpseExplodeFire, NULL, NULL },
	{ NULL, NULL, MonUniqueSpawnDeathMissiles, NULL, NULL },
	{ NULL, NULL, MonUniqueUpdateDeathAndDead, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, MonUniqueSpawnLightMissiles, MonUniqueSpawnLightOnHit, NULL },
	{ NULL, NULL, MonUniqueSpawnDeathMissiles, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, MonUniqueSpawnBugLightning, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, MonUniqueStartQuestDeathFx, NULL, NULL, NULL },
	{ MonUniqueSpawnLightMissiles, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, MonUniqueSpawnSideMissiles },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, MonUniqueSpawnFireExplosion, NULL, NULL },
	{ NULL, NULL, MonUniqueSpawnMissileAtFrame4, NULL, NULL },
	{ NULL, NULL, MonUniqueSpawnMissilesAtFrame4, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, MonUniqueOnModTeleportFx, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, MonUniqueSpawnDeathMissiles, NULL, NULL },
};
static WORD sgawUniqueModName[NUM_UNIQUEMODS] =
{
	0, 0,
	0, 0,
	0, 3205,
	3206, 3207,
	3208, 3209,
	0, 0,
	0, 0,
	0, 0,
	0, 3211,
	3210, 0,
	0, 0,
	0, 0,
	3217, 3212,
	3214, 3213,
	3215, 3216,
	3218, 0,
	0, 0,
	0, 0,
	0, 0,
	0, 0,
	0, 0,
	0,
};

MONSTERDATA * __fastcall MonsterReadData(UNIT *ptUnit)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	return UnitGetType(ptUnit) == UNIT_MONSTER ? MonsterData(ptUnit) : NULL;
}

BYTE * __fastcall MonsterGetUniqueMods(UNIT *ptUnit)
{
	MONSTERDATA *ptMonData;

	ptMonData = MonsterReadData(ptUnit);
	if (ptMonData == NULL)
		return NULL;
	return ptMonData->abUniqueMods;
}

__inline WORD __fastcall MonsterGetNameSeed(UNIT *ptUnit)	/* FIT: `__inline`, so that no copy is left; the word is chosen for the fold order, external fits as well */
{
	MONSTERDATA *ptMonData;

	ptMonData = MonsterReadData(ptUnit);
	if (ptMonData == NULL)
		return 0;
	return ptMonData->wNameSeed;
}

void __fastcall MonsterSetNameSeed(UNIT *ptUnit, WORD wSeed)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER && MonsterData(ptUnit))
		MonsterData(ptUnit)->wNameSeed = wSeed;
}

void __fastcall MonsterSetSuperUnique(UNIT *ptUnit, WORD wSuperUnique)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER && MonsterData(ptUnit))
		MonsterData(ptUnit)->wSuperUnique = wSuperUnique;
}

short __fastcall MonsterGetSuperUnique(UNIT *ptUnit)
{
	MONSTERDATA *ptMonData;

	ptMonData = MonsterReadData(ptUnit);
	if (ptMonData == NULL)
		return 0;
	return ptMonData->wSuperUnique;
}

BOOL __fastcall MonsterTestTypeFlag(UNIT *ptUnit, WORD wMask)
{
	MONSTERDATA *ptMonData;

	ptMonData = MonsterReadData(ptUnit);
	if (ptMonData == NULL)
		return FALSE;
	if (ptMonData->wTypeFlags & wMask)
		return TRUE;
	return FALSE;
}

void __fastcall MonsterSetTypeFlag(UNIT *ptUnit, WORD wMask, BOOL fSet)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER && MonsterData(ptUnit))
	{
		if (fSet)
			MonsterData(ptUnit)->wTypeFlags |= wMask;
		else
			MonsterData(ptUnit)->wTypeFlags &= ~wMask;
	}
}

void __fastcall MonUniqueSetHitFlag(UNIT *ptUnit, BOOL fSet)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER && MonsterData(ptUnit))
	{
		if (fSet)
			MonsterData(ptUnit)->wTypeFlags |= MONTYPE_HIT;
		else
			MonsterData(ptUnit)->wTypeFlags &= ~MONTYPE_HIT;
	}
}

static Unicode sgwszSeparator[2];

static void __fastcall MonUniqueRollName(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	char szSeparator[8];
	WORD wNameSeed;
	WORD wName;
	int nClass;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;
	SUPERUNIQUESTXT *ptStats;
	int i;

	if (!fUnique)
		return;
	Unicode wszText[300];
	strcpy(szSeparator, " ");
	Unicode::toUnicode(sgwszSeparator, szSeparator, 2);
	ptSeed = (D2SEED *)&ptUnit->tSeed;
	wNameSeed = MonsterGetNameSeed(ptUnit);
	if (MonsterTestTypeFlag(ptUnit, MONTYPE_SUPERUNIQUE))
	{
		ptStats = MonsterTblsGetSuperUnique(MonsterGetSuperUnique(ptUnit));
		if (ptStats == NULL)
			return;
		wName = ptStats->Name;
		if (!wName)
			MonsterSetName(ptUnit, StrGetStringByIndex(5382));
		else
			MonsterSetName(ptUnit, StrGetStringByIndex(wName));
		return;
	}
	nClass = UnitGetClass(ptUnit);
	if (MonsterIsChampion(ptUnit))
	{
		for (i = 0; i < scnChampionNames - 1; i++)
		{
			if (sgatChampionNames[i].eMod == eMod)
				break;
		}
		ptMonStats = DataTblsGetMonStats(nClass);
		UIInvFormatText(wszText, StrGetStringByIndex(11072), StrGetStringByIndex(sgatChampionNames[i].wName), StrGetStringByIndex(ptMonStats->NameStr), 0);
		MonsterSetName(ptUnit, wszText);
		return;
	}
	SeedSet(ptSeed, wNameSeed);
	if (eMod == 12)
	{
		MonsterSetName(ptUnit, StrGetStringByIndex(3111));
		return;
	}
	switch (nClass)
	{
	case 156:
		MonsterSetName(ptUnit, StrGetStringByIndex(3021));
		return;
	case 211:
		MonsterSetName(ptUnit, StrGetStringByIndex(3054));
		return;
	case 242:
		MonsterSetName(ptUnit, StrGetStringByIndex(3062));
		return;
	case 256:
		MonsterSetName(ptUnit, StrGetStringByIndex(1014));
		return;
	case 243:
	case 333:
		MonsterSetName(ptUnit, StrGetStringByIndex(3060));
		return;
	case 544:
		MonsterSetName(ptUnit, StrGetStringByIndex(3061));
		return;
	}
	UIInvFormatText(wszText, StrGetStringByIndex(1721), MonsterTblsGetRandomUniquePrefix(ptUnit), MonsterTblsRollUniqueSuffix(ptUnit), 0);
	if (ClientSeedRand(ptSeed, 100) < 50)
		UIInvFormatText(wszText, StrGetStringByIndex(1722), MonsterTblsGetRandomUniquePrefix(ptUnit), MonsterTblsRollUniqueSuffix(ptUnit), MonsterTblsRollUniqueAppellation(ptUnit), 0);
	MonsterSetName(ptUnit, wszText);
}

static void __fastcall MonUniqueCreateLight(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	PTMONSTATS2TXT ptMonStats2;
	D2SEED *ptSeed;
	DWORD dwLight;

	if (!fUnique)
		return;
	UnitDestroyLight(ptUnit);
	if (MonsterTestTypeFlag(ptUnit, MONTYPE_CHAMPION))
	{
		ptSeed = (D2SEED *)&ptUnit->tSeed;
		dwLight = (DWORD)DLightMapCreateLight(ptUnit, 0, 7, 255, (BYTE)ClientSeedRand(ptSeed, 256), (BYTE)ClientSeedRand(ptSeed, 256), (BYTE)ClientSeedRand(ptSeed, 256));
	}
	else
	{
		ptMonStats2 = MonStats2GetRec(UnitGetClass(ptUnit));
		if (ptMonStats2 == NULL)
			return;
		dwLight = (DWORD)DLightMapCreateLight(ptUnit, 0, 7, 255, ptMonStats2->light_r, ptMonStats2->light_g, ptMonStats2->light_b);
	}
	ptUnit->field_84 = dwLight;
	UnitSetLightRadius(ptUnit, DLightMapGetRadius((LIGHT *)dwLight));
}

static void __fastcall MonUniqueClearCounter(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	MONSTERDATA *ptMonData;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return;
	ptMonData = MonsterData(ptUnit);
	if (ptMonData != NULL)
		ptMonData->nCrittersAsked = 0;
}

static void __fastcall MonUniqueAddTeleportSkill(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	if (!fUnique)
		return;
#line 337
	SkillsSetSkillLevel(ptUnit, SKILL_MONTELEPORT, 1, 1, D2_THIS_FILE, __LINE__);
	SkillsSetNodeMode(SkillsFindByKeyAnyItem(ptUnit, 184), 4);
}

static void __fastcall MonUniqueAddResistances(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	int nFire;
	int nLight;
	int nCold;
	int nPoison;
	int nDamage;
	int nMagic;
	int nHigh;
	int nResist;

	if (!fUnique)
		return;
	if (eMod == 28)
	{
		nResist = StatsUnitGetValue(ptUnit, 31, 0) * 2;
		StatsUnitSetValue(ptUnit, 31, nResist, 0);
	}
	nHigh = 0;
	nFire = StatsUnitGetValue(ptUnit, 39, 0);
	nLight = StatsUnitGetValue(ptUnit, 41, 0);
	nCold = StatsUnitGetValue(ptUnit, 43, 0);
	nPoison = StatsUnitGetValue(ptUnit, 45, 0);
	nDamage = StatsUnitGetValue(ptUnit, 36, 0);
	nMagic = StatsUnitGetValue(ptUnit, 37, 0);
	if (nFire >= 100)
		nHigh++;
	if (nLight >= 100)
		nHigh++;
	if (nCold >= 100)
		nHigh++;
	if (nPoison >= 100)
		nHigh++;
	if (nDamage >= 100)
		nHigh++;
	if (nMagic >= 100)
		nHigh++;
	if (nHigh >= 2)
		return;
	if (eMod == 8)
	{
		if (nCold < 100)
		{
			nResist = nCold + 40;
			StatsUnitSetValue(ptUnit, 43, nResist, 0);
			if (nResist >= 100)
				nHigh++;
		}
		if (nHigh >= 2)
			return;
		if (nFire < 100)
		{
			nResist = nFire + 40;
			StatsUnitSetValue(ptUnit, 39, nResist, 0);
			if (nResist >= 100)
				nHigh++;
		}
		if (nHigh >= 2)
			return;
		if (nLight < 100)
		{
			nResist = nLight + 40;
			StatsUnitSetValue(ptUnit, 41, nResist, 0);
			if (nResist >= 100)
				nHigh++;
		}
		if (nHigh >= 2)	/* STAND-IN: dead test + no-op return: dead test, keeps 1.08's dead inc */
			return;
	}
	else if (eMod == 9)
		StatsUnitSetValue(ptUnit, 39, nFire + 75, 0);
	else if (eMod == 18)
		StatsUnitSetValue(ptUnit, 43, nCold + 75, 0);
	else if (eMod == 17)
		StatsUnitSetValue(ptUnit, 41, nLight + 75, 0);
	else if (eMod == 23)
		StatsUnitSetValue(ptUnit, 45, nPoison + 75, 0);
	else if (eMod == 25)
		StatsUnitSetValue(ptUnit, 37, nMagic + 20, 0);
	else if (eMod == 27)
	{
		if (nCold < 75)
		{
			nResist = nCold + 20;
			StatsUnitSetValue(ptUnit, 43, nResist, 0);
			if (nResist >= 100)
				nHigh++;
		}
		if (nHigh >= 2)
			return;
		if (nFire < 75)
		{
			nResist = nFire + 20;
			StatsUnitSetValue(ptUnit, 39, nResist, 0);
			if (nResist >= 100)
				nHigh++;
		}
		if (nHigh >= 2)
			return;
		if (nLight < 75)
		{
			nResist = nLight + 20;
			StatsUnitSetValue(ptUnit, 41, nResist, 0);
			if (nResist >= 100)
				nHigh++;
		}
		if (nHigh >= 2)	/* STAND-IN: dead test + no-op return: dead test, keeps 1.08's dead inc */
			return;
	}
	else if (eMod == 28)
		StatsUnitSetValue(ptUnit, 36, nDamage + 50, 0);
}

void __fastcall MonUniqueApplyMods(UNIT *ptUnit)
{
	BYTE *pbMods;
	PFNUNIQUEMOD pfnMod;
	BOOL fUnique;
	int i;

	pbMods = MonsterGetUniqueMods(ptUnit);
	if (pbMods == NULL || !pbMods[0])
		return;
	fUnique = MonsterTestTypeFlag(ptUnit, MONTYPE_UNIQUE);
	for (i = 0; i < 4; i++)
	{
		pfnMod = sgapfnUniqueMod[sganFirstMods[i]];
		if (pfnMod)
			pfnMod(ptUnit, sganFirstMods[i], fUnique);
	}
	for (i = 0; i < 9; i++)
	{
		pfnMod = sgapfnUniqueMod[pbMods[i]];
		if (pfnMod)
			pfnMod(ptUnit, pbMods[i], fUnique);
	}
}

static void __fastcall MonUniqueSpawnFireExplosion(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;
	int nX;
	int nY;

	if (!fUnique)
		return;
	UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
	if (UnitGetMode(ptUnit) != 0)
		return;
	if (dwEvent != 4)
		return;
	nX = ClientUnitGetX(ptUnit);
	nY = ClientUnitGetY(ptUnit);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX, nY, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX + 1, nY + 1, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX + 1, nY - 1, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX - 1, nY + 1, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX - 1, nY - 1, 0, 1);
	SoundInstCreateOrReuse(2458, ptUnit, 0, 0, 0);
}

static void __fastcall MonUniqueSpawnCorpseExplodeFire(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;
	int nX;
	int nY;

	if (!fUnique)
		return;
	UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
	if (UnitGetMode(ptUnit) != 0)
		return;
	if (dwEvent != 4)
		return;
	nX = ClientUnitGetX(ptUnit);
	nY = ClientUnitGetY(ptUnit);
	MissileSpawnAtPosition(ptUnit, MISSILE_MONSTERCORPSEEXPLODE, nX, nY, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_MONSTERCORPSEEXPLODE, nX + 1, nY + 1, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_MONSTERCORPSEEXPLODE, nX + 1, nY - 1, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_MONSTERCORPSEEXPLODE, nX - 1, nY + 1, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_MONSTERCORPSEEXPLODE, nX - 1, nY - 1, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX, nY, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX + 1, nY + 1, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX + 1, nY - 1, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX - 1, nY + 1, 0, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX - 1, nY - 1, 0, 1);
	SoundInstCreateOrReuse(2458, ptUnit, 0, 0, 0);
}

static void __fastcall MonUniqueStartQuestDeathFx(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	if (ptUnit == NULL)
		return;
	switch (ptUnit->dwClassId)
	{
	case 156:
		if (ptUnit->dwMode == 0)
			QuestsFXOnAndarielDeath(ptUnit);
		break;
	case 45:
		if (ptUnit->dwMode == 0)
			QuestsFXOnCountessDeath(ptUnit);
		break;
	case 229:
		if (ptUnit->dwMode == 0)
			QuestsFXOnRadamentDeath(ptUnit);
		break;
	case 211:
		if (ptUnit->dwMode == 0)
			QuestsFXOnDurielDeath(ptUnit);
		break;
	case 242:
		if (ptUnit->dwMode == 0)
			QuestsFXOnMephistoDeath(ptUnit);
		break;
	case 243:
		if (ptUnit->dwMode == 0)
			QuestsFXOnDiabloDeath(ptUnit);
		break;
	case 267:
		if (ptUnit->dwMode == 0)
			QuestsFXOnBloodravenDeath(ptUnit);
		break;
	case 284:
		if (ptUnit->dwMode == 14)
			QuestsFXOnMaggotQueenSequence(ptUnit);
		break;
	case 366:
		if (ptUnit->dwMode == 0)
			QuestsFXOnCompellingOrbDeath(ptUnit);
		break;
	case 256:
		if (ptUnit->dwMode == 0)
			QuestsFXOnIzualDeath(ptUnit);
		break;
	case 479:
		if (ptUnit->dwMode == 0)
			QuestsFXOnMonster479Death(ptUnit);
		break;
	case 544:
		if (ptUnit->dwMode == 0)
			QuestsFXOnMonster544Death();
		break;
	case 540:
	case 541:
	case 542:
		if (ptUnit->dwMode == 0)
			QuestsFXOnMonster540To542Death(ptUnit);
		break;
	}
}

static void __fastcall MonUniqueSpawnDeathMissiles(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;

	if (!fUnique && eMod == 18)
		return;
	if (eMod == 42 && UnitGetMode(ptUnit) == 0)
		SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, 90, -1, 0, StatsUnitGetValue(ptUnit, 12, 0), MissileTblsGetVel(90, 0));
	UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
	if (UnitGetMode(ptUnit) != 0)
		return;
	if (dwEvent != 4)
		return;
	if (eMod == 10)
	{
		MissileSpawnTowardsPosition(ptUnit, MISSILE_CORPSEPOISONCLOUD, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, StatsUnitGetValue(ptUnit, 12, 0));
		return;
	}
	if (eMod == 18)
	{
		SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_COLDUNIQUE, -1, 0, StatsUnitGetValue(ptUnit, 12, 0), MissileTblsGetVel(MISSILE_FROSTNOVA, 0));
	}
}

static void __fastcall MonUniqueUpdateDeathAndDead(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;
	MONSTERDATA *ptMonData;

	ptMonData = MonsterReadData(ptUnit);
	if (ptMonData == NULL)
		return;
	if (ptUnit->dwMode == 0)
	{
		UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
		if (dwEvent != 13)
			return;
		GfxUnitRemoveAllOverlays(ptUnit);
		GfxUnitAddOverlay(ptUnit, 52, 5, 0, 0, 0, 0, 0);
		GfxUnitAddOverlay(ptUnit, 156, 5, 0, 0, 0, 0, 0);
		ptUnit->bAnimEvent = 0;
		return;
	}
	if (ptUnit->dwMode != 12)
		return;
	if (ClientSeedRand(&ptUnit->tSeed, 100) != 0)
		return;
	if (ptMonData->nCrittersAsked >= 100)
		return;
	ClientUnitGetX(ptUnit);
	ClientUnitGetY(ptUnit);
	CritterSpawnNear(ptUnit, 227, 4);
	ptMonData->nCrittersAsked += 4;
}

static void __fastcall MonUniqueSpawnLightMissiles(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;

	if (!fUnique)
		return;
	UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
	if (UnitGetMode(ptUnit) != 3)
		return;
	if (dwEvent != 2)
		return;
	MonUniqueSpawnRingMissiles(ptUnit, MISSILE_LIGHTUNIQUE, StatsUnitGetValue(ptUnit, 12, 0) >> 1);
}

static void __fastcall MonUniqueSpawnRingMissiles(UNIT *ptUnit, DWORD dwMissile, DWORD dwCount)
{
	CMISSILEARGS tMissile;
	int anX[4];
	int anY[4];
	int i;
	int j;
	int nX;
	int nY;
	int nDX;
	int nDY;

	if (!dwCount)
		dwCount = 1;
	if (dwMissile == MISSILE_LIGHTUNIQUE && !MonsterTestTypeFlag(ptUnit, MONTYPE_HIT))
		return;
	memset(&tMissile, 0, sizeof(tMissile));
	tMissile.dwFlags = 33;
	tMissile.hSource = ptUnit;
	tMissile.nX = ClientUnitGetX(ptUnit);
	tMissile.nY = ClientUnitGetY(ptUnit);
	tMissile.nSkill = 0;
	tMissile.nLevel = dwCount;
	tMissile.dwMissile = dwMissile;
	if (dwMissile != 321)
		tMissile.pfnModify = SkillsSorOnMissileMadeSetPath;
	anX[0] = 0;
	anX[1] = 1;
	anX[2] = 0;
	anX[3] = -1;
	anY[0] = -1;
	anY[1] = 0;
	anY[2] = 1;
	anY[3] = 0;
	for (i = 0; i < 4; i++)
	{
		nX = ClientUnitGetX(ptUnit);
		nY = ClientUnitGetY(ptUnit);
		nDX = anX[i] + nX;
		nDY = anY[i] + nY;
		for (j = 0; j < 2; j++)
		{
			tMissile.dwModifyArg = j;
			tMissile.nDX = nDX;
			tMissile.nDY = nDY;
			MissileSpawnFromArgs(&tMissile);
		}
	}
}

static void __fastcall MonUniqueSpawnLightOnHit(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	if (!fUnique)
		return;
	if (UnitGetMode(ptUnit) == 3)
		return;
	MonUniqueSpawnRingMissiles(ptUnit, MISSILE_LIGHTUNIQUE, StatsUnitGetValue(ptUnit, 12, 0) >> 1);
}

static void __fastcall MonUniqueSpawnBugLightning(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;

	UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
	if (UnitGetMode(ptUnit) != 3 && UnitGetMode(ptUnit) != 0)
		return;
	if (dwEvent != 2)
		return;
	MonUniqueSpawnRingMissiles(ptUnit, MISSILE_BUGLIGHTNING, StatsUnitGetValue(ptUnit, 12, 0));
}

#define MONTYPE_SPLITSHOT	128
static void __fastcall MonUniqueSpawnSideMissiles(UNIT *ptMissile, DWORD eMod, BOOL fUnique)
{
	D2SEED tSeed;
	int nClass;
	UNIT *ptOwner;
	PATH *hPath;
	UNIT *ptTarget;
	int nX;
	int nY;
	int nStepX;
	int nStepY;
	int nLevel;
	MISSILESTXT *ptStats;

	if (!fUnique)
		return;
	if (UnitGetType(ptMissile) != UNIT_MISSILE)
		return;
	nClass = ptMissile->dwClassId;
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return;
	ptStats = DataTblsGetMissiles(nClass);
	if (!ptStats || ptStats->abFlags[MISSILESTXT_FLAG_NoMultiShot >> 3] & gdwBitMasks[MISSILESTXT_FLAG_NoMultiShot & 7])
		return;
	if (MonsterTestTypeFlag(ptOwner, MONTYPE_SPLITSHOT))
		return;
	hPath = ptMissile->ptPath;
	ptTarget = UnitFindPathTarget(ptOwner);
	if (!ptTarget)
	{
		nX = PathGetTargetX(hPath);
		nY = PathGetTargetY(hPath);
	}
	else
	{
		nX = ClientUnitGetX(ptTarget);
		nY = ClientUnitGetY(ptTarget);
	}
	SeedInit(&tSeed);
	SeedSet(&tSeed, 1397049683);
	tSeed.dwHigh = UnitGetId(ptOwner);
	nStepX = ClientUnitGetX(ptOwner) - nX;
	nStepY = ClientUnitGetY(ptOwner) - nY;
	if (nStepX < 0)
		nStepX = -1;
	else if (nStepX > 0)
		nStepX = 1;
	if (nStepY < 0)
		nStepY = -1;
	else if (nStepY > 0)
		nStepY = 1;
	if (nClass >= 63 && nClass <= 66)
	{
		nStepY = 0;
		nStepX = 0;
	}
	MonsterSetTypeFlag(ptOwner, MONTYPE_SPLITSHOT, TRUE);
	nLevel = MissileGetLevel(ptMissile);
	MissileSpawnTowardsPosition(ptOwner, nClass, nX - nStepY, nY + nStepX, MissileGetIndexedByte(ptMissile), nLevel);
	MissileSpawnTowardsPosition(ptOwner, nClass, nX + nStepY, nY - nStepX, MissileGetIndexedByte(ptMissile), MissileGetLevel(ptMissile));
	MonsterSetTypeFlag(ptOwner, MONTYPE_SPLITSHOT, FALSE);
}

static void __fastcall MonUniqueSpawnMissileAtFrame4(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwFrame;
	DWORD dwCount;

	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	if (UnitGetMode(ptUnit) == 0 && dwFrame == 4)
		MissileSpawnTowardsPosition(ptUnit, 42, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
}

static void __fastcall MonUniqueSpawnMissilesAtFrame4(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwFrame;
	DWORD dwCount;
	int nKind;

	nKind = UnitGetMonStats(ptUnit)->aip1[GameGetDifficulty()];
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	if (UnitGetMode(ptUnit) == 0 && dwFrame == 4)
	{
		if (nKind == 1)
			MissileSpawnTowardsPosition(ptUnit, 427, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
		else if (nKind >= 2)
			MissileSpawnTowardsPosition(ptUnit, 428, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
		MissileSpawnTowardsPosition(ptUnit, 426, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
	}
}

void __fastcall MonUniqueSpawnTeleportFx(UNIT *ptUnit)
{
	int nX;
	int nY;

	nX = ClientUnitGetX(ptUnit);
	nY = ClientUnitGetY(ptUnit);
	MissileSpawnAtPosition(ptUnit, 117, nX, nY, 0, 1);
	MissileSpawnAtPosition(ptUnit, 545, nX, nY, 0, 1);
	SoundInstCreateOrReuse(2458, ptUnit, 0, 0, 0);
}

static void __fastcall MonUniqueOnModTeleportFx(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	MonUniqueSpawnTeleportFx(ptUnit);
}

void __fastcall MonUniqueRunModsAtModeStart(UNIT *ptUnit)
{
	MonUniqueRunModColumn(ptUnit, NULL, 0);
}

static void __fastcall MonUniqueRunModColumn(UNIT *ptUnit, UNIT *ptMissile, DWORD dwColumn)
{
	BYTE *pbMods;
	BOOL fUnique;
	PFNUNIQUEMOD pfnMod;
	int i;

	pbMods = MonsterGetUniqueMods(ptUnit);
	if (pbMods == NULL)
		return;
	fUnique = MonsterTestTypeFlag(ptUnit, MONTYPE_UNIQUE);
	if (dwColumn != MODE_MISSILEFIRE)
	{
		for (i = 0; i < 9; i++)
		{
			pfnMod = spfnUniqueModMode[pbMods[i]][dwColumn];
			if (pfnMod)
				pfnMod(ptUnit, pbMods[i], fUnique);
		}
	}
	else
	{
		for (i = 0; i < 9; i++)
		{
			pfnMod = spfnUniqueModMode[pbMods[i]][MODE_MISSILEFIRE];
			if (pfnMod)
				pfnMod(ptMissile, pbMods[i], fUnique);
		}
	}
}

void __fastcall MonUniqueRunModsAtModeEnd(UNIT *ptUnit)
{
	MonUniqueRunModColumn(ptUnit, NULL, 1);
}

void __fastcall MonUniqueRunModsAtFrame(UNIT *ptUnit)
{
	MonUniqueRunModColumn(ptUnit, NULL, 2);
}

void __fastcall MonUniqueRunModsAtHit(UNIT *ptUnit)
{
	MonUniqueRunModColumn(ptUnit, NULL, 3);
}

void __fastcall MonUniqueRunModsAtMissile(UNIT *ptUnit, UNIT *ptMissile)
{
	if (ptUnit && ptMissile && ptUnit->eType == UNIT_MONSTER)
		MonUniqueRunModColumn(ptUnit, ptMissile, MODE_MISSILEFIRE);
}

void __fastcall MonUniqueWriteModsText(UNIT *ptUnit, Unicode *pwszText, int nMax, WORD wKind)
{
	BYTE *pbMods;
	DWORD eMod;
	DWORD eFont;
	const Unicode *pwszName;
	int nLength;
	int nWidth;
	int nWritten;
	int i;

	pwszText[0] = 0;
	pbMods = MonsterGetUniqueMods(ptUnit);
	if (pbMods == NULL)
		return;
	if (MonsterIsMinion(ptUnit))
	{
		if (wKind)
		{
			Unicode::strcpy(pwszText, StrGetStringByIndex(wKind));
			Unicode::strcat(pwszText, StrGetStringByIndex(3995));
			Unicode::strcat(pwszText, StrGetStringByIndex(3221));
			return;
		}
		Unicode::strcpy(pwszText, StrGetStringByIndex(3221));
		return;
	}
	eFont = D2WinFontSet(6);
	nLength = 0;
	nWidth = 0;
	nWritten = 0;
	if (wKind)
	{
		nWritten = 1;
		Unicode::strcat(pwszText, StrGetStringByIndex(wKind));
		nLength = Unicode::strlen(StrGetStringByIndex(wKind));
		nWidth = D2WinFontGetTextWidth(StrGetStringByIndex(wKind));
	}
	for (i = 0; i < 9; i++)
	{
		eMod = pbMods[i];
		if (sgawUniqueModName[eMod])
		{
			if (nWritten && nLength + 1 < nMax - 1)
			{
				Unicode::strcat(pwszText, sgwszSeparator);
				nLength++;
				nWidth += D2WinFontGetTextWidth(sgwszSeparator);
			}
			if (nLength < nMax - 1)
			{
				pwszName = StrGetStringByIndex(sgawUniqueModName[eMod]);
				if (Unicode::strlen(pwszName) + nLength < nMax - 1)
				{
					nLength += Unicode::strlen(pwszName);
					nWidth += D2WinFontGetTextWidth(pwszName);
					Unicode::strcat(pwszText, pwszName);
					nWritten++;
				}
			}
			if (nWidth > 480)
			{
				D2WinFontSet(eFont);
				return;
			}
		}
	}
	D2WinFontSet(eFont);
}
