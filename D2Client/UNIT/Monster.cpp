#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\Monster.cpp"	/* The statement logic of the functions that create, change, update and destroy a monster, those of its missiles, MonsterApplyPetRecord and the functions of its ai word, MonsterSpawnBleedMissiles, MonsterUpdateModeEnd, MonsterModeTestMove and MonsterOnMode follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../TblInlines.h"
#include "../MonInlines.h"
#include "D2Macros.h"

static UNIT *sghMonster96;


static void __fastcall MonsterCreateByClass(UNIT *ptUnit, DWORD dwClass);
static DWORD __fastcall MonsterFindNeighbourFacing(UNIT *ptUnit, UNIT *ptOther, DWORD dwUnused3, DWORD dwUnused4);
static void __fastcall MonsterSpawnExtraMissiles(UNIT *ptUnit, DWORD dwMissile, int nX, int nY);
static void __fastcall MonsterUpdateModeEnd(UNIT *ptUnit);


#define NUM_SKILLS		319
#define NUM_MONSTERMODES	16


struct HIREOFFER
{
	int nId;
	int nLevel;
	int nLife;
	int nStrength;
	int nDexterity;
	int nCost;
	int nExperience;
	int nDefense;
	int nDamageMin;
	int nDamageMax;
	int nShare;
	int nResist;
	int nDescription;
	BOOL fValid;
	WORD wFlags;
};


UNIT * __fastcall ClientKillMissile(UNIT *ptMissile, UNIT *ptTarget, BOOL fExplode);
static void __fastcall MonsterSpawnCatapultMissile(UNIT *ptUnit);
static void __fastcall MonsterOnFlyMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptParams);


static const DWORD sgadwCatapultMissiles[5] = { 406, 410, 415, 418, 421 };
extern const int scnCatapultMissiles = arrsize(sgadwCatapultMissiles);

static const int sganDirX[8] =
{
	0,
	-1,
	-2,
	-1,
	0,
	1,
	2,
	1,
};

static const int sganDirY[8] =
{
	2,
	1,
	0,
	-1,
	-2,
	-1,
	0,
	1,
};


static const MONMODECMD sgatModeCmd[30] =
{
	{ 2, 0 },
	{ 2, 0 },
	{ 16, 0 },
	{ 16, 0 },
	{ 7, 1 },
	{ 7, 1 },
	{ 3, 0 },
	{ 1, 0 },
	{ 0, 0 },
	{ 12, 0 },
	{ 4, 1 },
	{ 4, 1 },
	{ 8, 1 },
	{ 8, 1 },
	{ 9, 1 },
	{ 9, 1 },
	{ 5, 1 },
	{ 5, 1 },
	{ 6, 0 },
	{ 16, 0 },
	{ 13, 0 },
	{ 14, 0 },
	{ 14, 0 },
	{ 15, 0 },
	{ 15, 0 },
	{ 8, 0 },
	{ 10, 1 },
	{ 10, 1 },
	{ 11, 1 },
	{ 11, 1 },
};

MONMODEINFO sgatModeInfo[32] =
{
	{ 0, 2, 0 },
	{ 0, 0, 0 },
	{ 1, 0, 1 },
	{ 0, 1, 2 },
	{ 2, 1, 3 },
	{ 2, 1, 3 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 2, 0 },
	{ 0, 0, 0 },
	{ 0, 2, 0 },
	{ 1, 2, 2 },
	{ 2, 1, 2 },
	{ 1, 0, 1 },
	{ 1, 2, 0 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 1, 0, 4 },
	{ 1, 0, 4 },
	{ 2, 1, 3 },
	{ 1, 0, 4 },
	{ 1, 0, 4 },
	{ 1, 0, 4 },
	{ 0, 2, 0 },
	{ 1, 2, 0 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
};

#define MONMODEINFO_MOVING		16
#define MONMODEINFO_F3S4		22
#define MONMODEINFO_CMOVE		23

#define MONSTER_CLEAR(t) \
	memset(&(t), 0, sizeof(t))



int __fastcall MonsterGetSkillSound(UNIT *ptUnit, int nSkill)
{
	MONSTATS *ptMonStats;
	PTMONSOUNDSTXT ptSounds;
	int nSound;
	int i;

	ptMonStats = UnitGetMonStats(ptUnit);
	if (ptMonStats == NULL)
		return 0;
	ptSounds = (MONSOUNDSTXT *)MonsterTblsGetMonSounds(ptMonStats->MonSound);
	if (ptSounds == NULL)
		return 0;
	nSound = 0;
	for (i = 0; i < 8; i++)
	{
		if (ptMonStats->Skill[i] == nSkill)
		{
			switch (i)
			{
			case 0:
				nSound = ptSounds->Skill[0];
				break;
			case 1:
				nSound = ptSounds->Skill[1];
				break;
			case 2:
				nSound = ptSounds->Skill[2];
				break;
			case 3:
				nSound = ptSounds->Skill[3];
				break;
			}
		}
	}
	return nSound < 0 ? 0 : nSound;
}

DWORD __fastcall MonsterSelectSkillOverlay(UNIT *ptUnit, DWORD dwClass, DWORD dwDefault, DWORD dwLevel)
{
	if (MonsterGetBaseClass(ptUnit) == 267 && dwClass == 167)
	{
		GfxUnitAddOverlay(ptUnit, 85, 2, 0, 0, 0, 0, 0);
		return 84;
	}
	return dwDefault;
}

void __fastcall MonsterInitData(UNIT *ptUnit, WORD wFlags)
{
	MONSTERDATA *ptMonData;

	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		ptMonData = MonsterData(ptUnit);
		if (ptMonData != NULL)
		{
			ptMonData->wFlags = wFlags;
			ptMonData->ptMonStats = DataTblsGetMonStats(UnitGetClass(ptUnit));
		}
	}
}

__inline void MonsterFreeName(UNIT *ptUnit)	/* FIT: `__inline`, so that no copy is left; the word is chosen for the fold order, external fits as well */
{
	MONSTERDATA *ptMonData;

	if (UnitGetType(ptUnit) == UNIT_MONSTER)
	{
		ptMonData = MonsterData(ptUnit);
		if (ptMonData != NULL && ptMonData->pwszName != NULL)
		{
#line 102
			D2FREE2(ptMonData->pwszName);
			ptMonData->pwszName = NULL;
		}
	}
}

int * __fastcall MonsterGetAiWaitCounter(UNIT *ptUnit)
{
	MONSTERDATA *ptMonData;

	ptMonData = MonsterGetData(ptUnit);
	if (ptMonData == NULL)
		return NULL;
	return &ptMonData->nWaitCounter;
}

DWORD __fastcall MonsterGetOwnerId(UNIT *ptUnit)
{
	MONSTERDATA *ptMonData;

	ptMonData = MonsterGetData(ptUnit);
	if (ptMonData == NULL)
		return -1;
	return ptMonData->dwOwnerId;
}

void __fastcall MonsterSetOwnerId(UNIT *ptUnit, DWORD dwId)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER && MonsterData(ptUnit) != 0)
		MonsterData(ptUnit)->dwOwnerId = dwId;
}

DWORD * __fastcall MonsterGetAiDoneFlag(UNIT *ptUnit)
{
	MONSTERDATA *ptMonData;

	ptMonData = MonsterGetData(ptUnit);
	if (ptMonData == NULL)
		return NULL;
	return &ptMonData->dwBusy;
}


void __fastcall MonsterSetAiWord(UNIT *ptUnit, DWORD dwValue)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER && MonsterData(ptUnit) != 0)
		MonsterData(ptUnit)->dwAiWord = dwValue;
}

DWORD __fastcall MonsterGetAiWord(UNIT *ptUnit)
{
	MONSTERDATA *ptMonData;

	ptMonData = MonsterGetData(ptUnit);
	if (ptMonData == NULL)
		return -1;
	return ptMonData->dwAiWord;
}

void __fastcall MonsterCreateLight(UNIT *ptUnit)
{
	MONSTATS *ptMonStats;
	PTMONSTATS2TXT ptMonStats2;
	BYTE bLight;
	LIGHT *ptLight;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return;
	ptMonStats = DataTblsGetMonStats(ptUnit->dwClassId);
	if (ptMonStats == NULL)
		return;
	ptMonStats2 = MonStats2GetRec(ptUnit->dwClassId);
	if (ptMonStats2 == NULL)
		return;
	bLight = MonsterUnitGetBestSlotRank(ptUnit);
	if (bLight < ptMonStats2->light)
		bLight = ptMonStats2->light;
	if (DungeonRoomGetLevelId(UnitGetPathRoom(ptUnit)) == 8 && QuestsGetState(0, 1) != 0 && UnitTestFlag0(ptUnit, CUNITFLAG_CLIENTID) == FALSE && ptMonStats->bAlign != 1 && ptMonStats->bAlign != 2)
		bLight = 3;
	else if (bLight == 0)
		return;
	ptLight = DLightMapCreateLight(ptUnit, 0, bLight, 255, ptMonStats2->light_r, ptMonStats2->light_g, ptMonStats2->light_b);
	if (ptUnit->field_84 != 0)
		UnitDestroyLight(ptUnit);
	ptUnit->field_84 = (DWORD)ptLight;
	UnitSetLightRadius(ptUnit, bLight);
}

BOOL __fastcall MonsterIsChampion(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
		return MonsterTestTypeFlag(ptUnit, MONTYPE_CHAMPION);
	return FALSE;
}


BOOL __fastcall MonsterTestDataFlag4(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
		return MonsterTestTypeFlag(ptUnit, MONTYPE_GHOST);
	return FALSE;
}

BOOL __fastcall MonsterIsUnique(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
		return MonsterTestTypeFlag(ptUnit, MONTYPE_UNIQUE);
	return FALSE;
}

BOOL __fastcall MonsterIsMinion(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
		return MonsterTestTypeFlag(ptUnit, MONTYPE_MINION);
	return FALSE;
}

BOOL __fastcall MonsterIsSuperUnique(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER)
		return MonsterTestTypeFlag(ptUnit, MONTYPE_SUPERUNIQUE);
	return FALSE;
}


static __inline int MonsterGetSkillBonus(int nLevel)
{
	DIFFICULTYLEVELSTXT *ptLevel;

	ptLevel = DataTblsGetDifficultyLevel(nLevel);
	return ptLevel->MonsterSkillBonus;
}

void __fastcall MonsterCreate(UNIT *ptUnit, GAMEROOM *hRoom, int nX, int nY, DWORD dwClass, DWORD dwMode)
{
	MONSTATS *ptMonStats;
	PTMONSTATS2TXT ptMonStats2;
	int nDifficultyLevel;
	PATH *hPath;
	int nSkillBonus;
	int nBase;
	int i;
	BYTE bDir;

	ptMonStats = DataTblsGetMonStats(dwClass);
	if (ptMonStats == NULL)
		return;
	ptMonStats2 = MonStats2GetRec(dwClass);
	if (ptMonStats2 == NULL)
		return;
	nDifficultyLevel = GameGetDifficulty();
#line 496
	D2ASSERT(nDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	StatsUnitAllocStats(ptUnit, 0, NULL, NULL);
	StatsUnitSetValue(ptUnit, 12, ptMonStats->Level[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 68, 100, 0);
	StatsUnitSetValue(ptUnit, 67, 75, 0);
	StatsUnitSetValue(ptUnit, 69, 100, 0);
	StatsUnitSetValue(ptUnit, 36, ptMonStats->ResDm[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 37, ptMonStats->ResMa[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 39, ptMonStats->ResFi[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 41, ptMonStats->ResLi[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 43, ptMonStats->ResCo[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 45, ptMonStats->ResPo[nDifficultyLevel], 0);
	MonsterApplyDifficulty(ptUnit, GameIsExpansion(), GameGetDifficulty());
	StatsUnitSetValue(ptUnit, 7, 25600, 0);
	StatsUnitSetValue(ptUnit, 6, 25600, 0);
	PathCreate(0, hRoom, nX, nY, ptUnit, 1);
	hPath = ptUnit->ptPath;
#line 520
	PathSetVelocity(hPath, ptMonStats->nVelocity << 8, D2_THIS_FILE, __LINE__);
	if (ptUnit->ptInventory == NULL && (MONSTATS_TESTFLAG(ptMonStats, MONSTATS_FLAG_interact) != 0 || dwClass == 291 || dwClass == 357 || dwClass == 417 || dwClass == 418))
		ptUnit->ptInventory = INVENTORYCreate(NULL, ptUnit);
	UnitSetMode(ptUnit, dwMode);
	if (MonsterUnitTestFieldC(ptUnit) != FALSE && MONSTATS_TESTFLAG(ptMonStats2, MONSTATS2TXT_FLAG_deadCol) == 0)
	{
		PathClearCollisionByType(ptUnit, 1);
		PathSetCollisionPatternByUnit(ptUnit, 5);
		PathSetCollisionMask(ptUnit->ptPath, 32768);
	}
	ptUnit->nAnimPos = ClientSeedRand(&ptUnit->tSeed, ptUnit->nAnimLength);

	UnitSetFlag0(ptUnit, CUNITFLAG_02, BitTest(ptMonStats2->abFlags, MONSTATS2TXT_FLAG_isSel));
	UnitSetFlag0(ptUnit, CUNITFLAG_20, !BitTest(ptMonStats2->abFlags, MONSTATS2TXT_FLAG_shadow));
	UnitSetFlag0(ptUnit, 8, TRUE);
	UnitSetFlag0(ptUnit, CUNITFLAG_04, BitTest(ptMonStats2->abFlags, MONSTATS2TXT_FLAG_isAtt));
	MonsterInitData(ptUnit, 0);
	MonsterCreateByClass(ptUnit, dwClass);
	MonsterCreateLight(ptUnit);
	ptUnit->field_c8 = SkillsAllocNode(0);
	MonUniqueApplyMods(ptUnit);
	nSkillBonus = MonsterGetSkillBonus(nDifficultyLevel);
	for (i = 0; i < 8; i++)
	{
		if (ptMonStats->Skill[i] >= 0 && ptMonStats->Sklvl[i] > 0)
		{
#line 575
			SkillsSetSkillLevel(ptUnit, ptMonStats->Skill[i], ptMonStats->Sklvl[i] + nSkillBonus, 1, D2_THIS_FILE, __LINE__);
			SkillsSetNodeMode(SkillsFindByKeyAnyItem(ptUnit, ptMonStats->Skill[i]), ptMonStats->Skmode[i]);
		}
	}
	MonsterUnitApplyChartEffects(ptUnit, nSkillBonus);
	if (MonStatsTestFlag(DataTblsGetMonStats(UnitGetClass(ptUnit)), MONSTATS_FLAG_npc) != 0)
		return;
	bDir = 0;
	nBase = MonsterGetBaseClass(ptUnit);
	if (MonStats2TestClassMode(UnitGetClass(ptUnit), MONSTATS2TXT_FLAG_mWL) != 0)
		bDir = (BYTE)ClientSeedRand(&ptUnit->tSeed, 64);
	if (nBase == 96)
		bDir = 7;
	else if (nBase == 301)
		bDir = (BYTE)CritterFindInNearRooms(ptUnit, 0, 0, MonsterFindNeighbourFacing);
	if (dwClass == 351)
		bDir = 24;
	else if (dwClass == 352)
		bDir = 0;
	else if (dwClass == 353)
		bDir = 40;
	else if (dwClass == 357 || dwClass == 344)
		bDir = 0;
	PathSetFacingImmediate(hPath, bDir);
}

static void MonsterKillCarriedMissile(UNIT *ptUnit)
{
	UNIT *hMissile;

	hMissile = UnitFindReferenced(ptUnit);
	if (hMissile != NULL)
	{
#line 353
		D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
		ClientKillMissile(hMissile, NULL, FALSE);
	}
}

static void __fastcall MonsterCreateByClass(UNIT *ptUnit, DWORD dwClass)
{
	UNIT *ptPlayer;
	BYTE bDir;
	PATH *hPath;
	UNIT *ptMissile;

	switch ((int)dwClass)
	{
	case 331:
		ptPlayer = UnitGetPlayer();
		if (ptPlayer != NULL)
		{
			UnitSetTarget(ptUnit, ptPlayer);
			UnitTurnToFollowed(ptUnit, 0);
		}
		break;
	case 157:
	case 158:
	case 319:
		PathSetCollisionPatternByUnit(ptUnit, 5);
		PathSetCollisionTestMask(ptUnit->ptPath, 0);
		break;
	case 150:
		sghMonster96 = ptUnit;
		break;
	case 344:
		bDir = (BYTE)ClientSeedRand(&UnitGetPlayer()->tSeed, 64);
		hPath = ptUnit->ptPath;
		PathSetFacingFree(hPath, 1);
		PathSetFacingImmediate(hPath, bDir);
		PathSetFacingFree(hPath, 0);
		break;
	case 497:
	case 498:
	case 499:
	case 500:
		MonsterSpawnCatapultMissile(ptUnit);
		break;
	case 413:
		ptMissile = MissileSpawnAtPosition(ptUnit, 392, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
		if (ptMissile != NULL)
			UnitSetLinkedUnit(ptMissile, ptUnit);
		break;
	case 570:
		MissileSpawnAtPosition(ptUnit, 613, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
		break;
	}
}

static DWORD __fastcall MonsterFindNeighbourFacing(UNIT *ptUnit, UNIT *ptOther, DWORD dwUnused3, DWORD dwUnused4)
{
	BYTE bDir;
	BYTE bTurned;
	int nDX;
	int nDY;
	DWORD dwX;
	DWORD dwY;

	if (UnitGetType(ptOther) != UNIT_MONSTER)
		return 0;
	if (MonsterGetBaseClass(ptOther) != 298)
		return 0;
	if ((int)UnitGetProximityMetric(ptUnit, ptOther) > 1)
		return 0;
	bDir = PathGetFacing(ptOther->ptPath);
	BYTE abTurn[8] = { 6, 7, 0, 1, 2, 3, 4, 5 };
	bTurned = abTurn[MonsterRegionLookupTableB(bDir)];
	MonsterRegionGetOffsetPair(bTurned, &nDX, &nDY);
	dwX = ClientUnitGetX(ptOther) + nDX * 3;
	dwY = ClientUnitGetY(ptOther) + nDY * 3;
	if (dwX == ClientUnitGetX(ptUnit) && dwY == ClientUnitGetY(ptUnit))
		return bDir;
	return 0;
}

static __inline void MonsterFreeLinkedLight(UNIT *ptUnit)
{
	LIGHT *ptLight;

	ptLight = (LIGHT *)SkillsExchangeSelected(ptUnit, 0);
	if (ptLight != NULL)
		DLightMapDestroyLight(ptLight);
}

void __fastcall MonsterDestroy(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return;
	GfxDestroyUnitInfo(ptUnit);
	UnitDestroyInventoryItems(ptUnit, TRUE);
	INVENTORYDestroy(ptUnit->ptInventory);
	ptUnit->ptInventory = 0;
	if (ghAct != NULL)
	{
		PathClearIfExists(ptUnit);
		UnitRoomRemoveUnit(ptUnit);
		UnitDestroyLight(ptUnit);
	}
	PathFreePool(0, ptUnit->ptPath);
	ptUnit->ptPath = NULL;
	MonsterFreeLinkedLight(ptUnit);
	MonsterFreeName(ptUnit);
}

void __fastcall MonsterChangeClass(UNIT *ptUnit, DWORD dwClass)
{
	MONSTATS *ptMonStats;
	PTMONSTATS2TXT ptMonStats2;
	PATH *hPath;
	int i;
	int nShift;
	int nDifficultyLevel;

	ptMonStats = DataTblsGetMonStats(dwClass);
	if (ptMonStats == NULL)
		return;
	ptMonStats2 = MonStats2GetRec(dwClass);
	if (ptMonStats2 == NULL)
		return;
	GfxDestroyUnitInfo(ptUnit);
	UnitDestroyInventoryItems(ptUnit, FALSE);
	INVENTORYDestroy(ptUnit->ptInventory);
	ptUnit->ptInventory = 0;
	UnitDestroyLight(ptUnit);
	MonsterFreeLinkedLight(ptUnit);
	MonsterFreeName(ptUnit);
	ptUnit->field_8c = 0;
	ptUnit->dwClassId = dwClass;
	hPath = ptUnit->ptPath;
	if (hPath == NULL)
		return;
#line 695
	PathSetVelocity(hPath, ptMonStats->nVelocity << 8, D2_THIS_FILE, __LINE__);
	PathRestoreCollisionMask(ptUnit, 0);
	if (BitTest(ptMonStats->abFlags, MONSTATS_FLAG_interact) != 0 && ptUnit->ptInventory == NULL)
		ptUnit->ptInventory = INVENTORYCreate(NULL, ptUnit);
	StatsUnitAllocStats(ptUnit, 0, NULL, NULL);
	StatsUnitSetValue(ptUnit, 68, 100, 0);
	StatsUnitSetValue(ptUnit, 67, 100, 0);
	StatsUnitSetValue(ptUnit, 69, 100, 0);
	nDifficultyLevel = GameGetDifficulty();
	StatsUnitSetValue(ptUnit, 36, ptMonStats->ResDm[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 37, ptMonStats->ResMa[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 39, ptMonStats->ResFi[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 41, ptMonStats->ResLi[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 43, ptMonStats->ResCo[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 45, ptMonStats->ResPo[nDifficultyLevel], 0);
	StatsUnitSetValue(ptUnit, 7, 32768, 0);
	StatsUnitSetValue(ptUnit, 6, 32768, 0);
	UnitSetMode(ptUnit, 1);
	ptUnit->nAnimPos = ClientSeedRand(&ptUnit->tSeed, ptUnit->nAnimLength);
	UnitSetFlag0(ptUnit, CUNITFLAG_02, BitTest(ptMonStats2->abFlags, MONSTATS2TXT_FLAG_isSel));
	ptUnit->dwFlags &= 0xFFFBFFFF;
	UnitSetFlag0(ptUnit, CUNITFLAG_20, !BitTest(ptMonStats2->abFlags, MONSTATS2TXT_FLAG_shadow));
	UnitSetFlag0(ptUnit, 8, TRUE);
	UnitSetFlag0(ptUnit, CUNITFLAG_04, BitTest(ptMonStats2->abFlags, MONSTATS2TXT_FLAG_isAtt));
	MonsterInitData(ptUnit, 0);
	MonsterCreateByClass(ptUnit, dwClass);
	MonsterCreateLight(ptUnit);
	MonUniqueApplyMods(ptUnit);
	ptUnit->field_c8 = SkillsAllocNode(0);
	for (i = 0; i < 8; i++)
	{
		if (ptMonStats->Skill[i] >= 0)
#line 745
			SkillsSetSkillLevel(ptUnit, ptMonStats->Skill[i], ptMonStats->Sklvl[i], 0, D2_THIS_FILE, __LINE__);
	}
	if (BitTest(ptMonStats->abFlags, MONSTATS_FLAG_npc) == 0)
		PathSetFacingImmediate(hPath, (BYTE)ClientSeedRand(&ptUnit->tSeed, 64));
	UnitInitGFX(ptUnit);
	nShift = 2;
	if (ptMonStats->TransLvl < 8)
		nShift = ptMonStats->TransLvl + 2;
	switch (MonStatsCheckClass(UnitGetClass(ptUnit)))
	{
	case 156:
	case 211:
	case 242:
	case 243:
		switch (GameGetDifficulty())
		{
		case 0:
			nShift = 2;
			break;
		case 1:
			nShift = 3;
			break;
		case 2:
			nShift = 4;
			break;
		}
		break;
	case 333:
		nShift = 5;
		break;
	case 527:
		GfxUnitAddOverlay(ptUnit, 227, 5, 0, 0, 0, 0, 0);
		break;
	}
	if (nShift >= 8)
		nShift = 2;
	UnitSetFirstShift(ptUnit, nShift);
	UnitSetShift(ptUnit, nShift);
}

DWORD __fastcall MonsterUpdateFrameCounter(UNIT *hUnit, const MONMODEINFO *ptInfo)
{
	UNITMODEARGS tArgs;
	MONSTATS *ptMonStats;
	DWORD dwResult;

	if (hUnit == NULL)
		return 0;
	if (hUnit->eType == UNIT_MONSTER)
	{
		ptMonStats = DataTblsGetMonStats(hUnit->dwClassId);
		if (ptMonStats == NULL)
			return 0;
		switch (ptMonStats->SplEndDeath)
		{
		case 1:
			if (hUnit->dwMode == 0 && UnitTestAnimComplete(hUnit) != FALSE)
			{
				MONSTER_CLEAR(tArgs);
				MonsterOnMode(9, hUnit, &tArgs);
			}
			break;
		}
	}
	dwResult = 0;
	switch (ptInfo->dwAnimType)
	{
	case 1:
		dwResult = UnitTestAnimComplete(hUnit);
		if (dwResult == 0)
			UnitStepAnimState(hUnit);
		break;
	case 2:
		if (UnitTestAnimComplete(hUnit) != FALSE)
		{
			hUnit->nAnimRate = 0;
			hUnit->nAnimPos = hUnit->nAnimLength - 256;
			if (hUnit->dwMode == 0)
				hUnit->dwFlags0 |= CUNITFLAG_20;
		}
		else
			UnitStepAnimState(hUnit);
		break;
	case 0:
		UnitStepAnimState(hUnit);
		break;
	case 3:
		hUnit->nAnimPos = 256;
		hUnit->nAnimRate = 0;
		break;
	}
	return dwResult;
}


static const MONMODEINFO *MonsterGetModeInfo(UNIT *ptUnit)
{
	PTMONSTATS2TXT ptMonStats2;
	int nMode;

	if (ptUnit == NULL)
		return NULL;
	if (ptUnit->eType != UNIT_MONSTER)
		return NULL;
	nMode = ptUnit->dwMode;
	if (nMode >= 16)
		return NULL;
	if (ptUnit->dwClassId == 243 && nMode == 11)
		return &sgatModeInfo[MONMODEINFO_F3S4];
	if (ptUnit->dwClassId == 333 && nMode == 11)
		return &sgatModeInfo[MONMODEINFO_F3S4];
	if (ptUnit->dwClassId == 543 && nMode == 10)
		return &sgatModeInfo[MONMODEINFO_CMOVE];
	if (ptUnit->dwClassId == 544 && nMode == 10)
		return &sgatModeInfo[MONMODEINFO_CMOVE];
	if (ptUnit->dwClassId == 570 && nMode == 10)
		return &sgatModeInfo[MONMODEINFO_CMOVE];
	ptMonStats2 = MonStats2GetRec(ptUnit->dwClassId);
	if (ptMonStats2 == NULL)
		return NULL;
	if (ptMonStats2->abModesMoving[nMode >> 3] & gdwBitMasks[nMode & 7])
		return &sgatModeInfo[MONMODEINFO_MOVING + nMode];
	if (nMode == 0 && MonsterUtilTestModeMove(ptUnit, nMode) != FALSE)
		return &sgatModeInfo[MONMODEINFO_MOVING];
	return &sgatModeInfo[ptUnit->dwMode];
}


static void MonsterFireMissile(UNIT *ptUnit)
{
	CMISSILEARGS tMissile;
	UNIT *ptTarget;
	PATH *hPath;
	int nMissile;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return;
	nMissile = MonsterRegionGetMissileField(ptUnit, 1);
	if (nMissile == -1)
		return;
	MONSTER_CLEAR(tMissile);
	tMissile.dwFlags = 32;
	if (nMissile >= 63 && nMissile <= 66)
	{
		tMissile.dwFlags = 52;
		tMissile.nVelocity = 2;
	}
	tMissile.hSource = ptUnit;
	tMissile.hSpawnLocation = ptUnit;
	tMissile.dwMissile = nMissile;
	tMissile.nLevel = 1;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget == NULL)
	{
		hPath = ptUnit->ptPath;
		if (hPath == NULL)
			return;
		tMissile.nDX = PathGetTargetX(hPath);
		tMissile.nDY = PathGetTargetY(hPath);
	}
	else
	{
		tMissile.nDX = ClientUnitGetX(ptTarget);
		tMissile.nDY = ClientUnitGetY(ptTarget);
	}
	if (nMissile != 238 && nMissile != 239)
	{
		if (nMissile == 406)
		{
			MonsterKillCarriedMissile(ptUnit);
			MonsterSpawnCatapultMissile(ptUnit);
		}
		else
			MissileSpawnFromArgs(&tMissile);
	}
	else if (ptTarget != NULL)
		MissileSpawnWithParticles(ptUnit, nMissile, 0, 0, 0, 0, 0, 1, 0);
	MonsterSpawnExtraMissiles(ptUnit, nMissile, tMissile.nDX, tMissile.nDY);
}

static void MonsterUpdateSkill(UNIT *ptUnit)
{
	SKILL *hSkill;
	PTSKILLSTXT ptSkill;
	PTMONSTATS2TXT ptMonStats2;
	DWORD dwFlags;
	BOOL fMore;
	int nEvent;
	int nFrame;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (hSkill == NULL)
		return;
#line 948
	ptSkill = DataTblsGetSkills(SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__));
	if (ptSkill == NULL)
		return;
	dwFlags = SkillsGetNodeFlags(hSkill);
	fMore = TRUE;
	if ((dwFlags & 1) && UnitModeUpdateWalkStep(ptUnit) != FALSE)
	{
		if (ptSkill->srvdofunc != 67)
			SkillsSetNodeFlags(hSkill, dwFlags | 2);
		SkillsOnSelectedSkillUse(ptUnit);
		fMore = FALSE;
	}
	nEvent = ptUnit->bAnimEvent;
	if (nEvent == 4 || (fMore != FALSE && UnitTestFlag0(ptUnit, 64) == FALSE && (nEvent == 1 || nEvent == 2 || nEvent == 3)))
	{
		SkillsOnSelectedSkillUse(ptUnit);
		return;
	}
	switch (ptSkill->srvdofunc)
	{
	case 95:
		ptMonStats2 = MonStats2GetRec(ptUnit->dwClassId);
		if (ptMonStats2 == NULL)
			return;
		SkillsOnSelectedSkillUse(ptUnit);
		if (ptUnit->nAnimPos >> 8 > ptMonStats2->InfernoAnim)
			ptUnit->nAnimPos = ptMonStats2->InfernoRollback << 8;
		break;
	case 126:
		SkillsOnSelectedSkillUse(ptUnit);
		if ((int)(ptUnit->nAnimPos & 0xFFFFFF00) >= 3072)
			ptUnit->nAnimPos = 2048;
		break;
	case 152:
		ptMonStats2 = MonStats2GetRec(ptUnit->dwClassId);
		if (ptMonStats2 == NULL)
			return;
		if (StatsGetState(ptUnit, 12) != 0)
		{
			nFrame = ptUnit->nAnimPos >> 8;
			if (nFrame >= ptMonStats2->InfernoAnim)
				SkillsOnSelectedSkillUse(ptUnit);
			if (nFrame >= ptMonStats2->InfernoRollback)
				ptUnit->nAnimPos = (ClientSeedRand(&ptUnit->tSeed, 4) + ptMonStats2->InfernoRollback - 4) << 8;
		}
		break;
	}
}

static __inline BOOL MonStats2TestClassFlag(int nClass, int nFlag)
{
	PTMONSTATS2TXT ptRec;

	DWORD dwFlag;

	ptRec = MonStats2GetRec(nClass);
	if (ptRec == NULL)
		return FALSE;
	dwFlag = ptRec->abFlags[nFlag >> 3] & gdwBitMasks[nFlag & 7];
	return dwFlag;
}

void __fastcall MonsterUpdate(UNIT *ptUnit)
{
	MONSTATS *ptMonStats;
	const MONMODEINFO *ptInfo;
	DWORD dwMode;
	BOOL fDone;
	PATH *hPath;
	UNIT *ptTarget;
	UNIT *ptPlayer;
	DWORD dwCounted;
	BOOL fEnd;
	int nClass;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return;
	if (StatsGetState(ptUnit, 1) != 0 && UnitIsDead(ptUnit) == FALSE)
		return;
	dwMode = UnitGetMode(ptUnit);
	if ((int)dwMode >= 16)
		return;
	ptInfo = MonsterGetModeInfo(ptUnit);
	if (ptInfo == NULL)
		return;
	MonsterUpdateSkill(ptUnit);
	fDone = FALSE;
	switch (ptInfo->dwMoveType)
	{
	case 1:
		fDone = UnitModeUpdateWalkStep(ptUnit);
		break;
	}
	if (dwMode == 1 && MonsterReadFlag(ptUnit, 1) == 0)
	{
		hPath = ptUnit->ptPath;
		if (hPath != NULL && PathGetTarget(hPath) != NULL)
		{ DWORD eTOU; DWORD dwId;
			PathGetTargetSnapshot(hPath, &eTOU, &dwId);
			ptTarget = UnitGetFromId(dwId, eTOU);
			PathSetTarget(hPath, ptTarget);
			if (ptTarget != NULL)
				PathUnitPeriodicRecalc(ptUnit);
		}
		else
			PathUnitPeriodicRecalc(ptUnit);
	}
	nClass = UnitGetClass(ptUnit);
	ptMonStats = DataTblsGetMonStats(nClass);
	if (ptMonStats == NULL)
		return;
	if (MONSTATS_TESTFLAG(ptMonStats, MONSTATS_FLAG_interact) != 0 && MonStats2TestClassFlag(nClass, MONSTATS2TXT_FLAG_critter) == FALSE
		&& UnitGetMode(ptUnit) == 1 && UnitTestFlag0(ptUnit, 512) == FALSE && UnitGetClass(ptUnit) != 537 && UnitGetClass(ptUnit) != 538 && UnitGetClass(ptUnit) != 539)
	{
		ptPlayer = UnitGetPlayer();
		if (ptPlayer != NULL && UnitCalcEdgeDistance(ptUnit, ptPlayer) < 7 && &ptUnit->tSeed != 0 && ClientSeedRand(&ptUnit->tSeed, 100) < 10)
		{
			hPath = ptUnit->ptPath;
			if (hPath != NULL)
				PathTurnToSquare(hPath, ClientUnitGetX(ptPlayer), ClientUnitGetY(ptPlayer), 0);
		}
	}
	dwCounted = MonsterUpdateFrameCounter(ptUnit, ptInfo);
	fEnd = FALSE;
	switch (ptInfo->dwEndType)
	{
	case 1:
		fEnd = fDone;
		break;
	case 2:
	case 3:
		fEnd = dwCounted;
		break;
	case 4:
		if (fDone != FALSE && UnitTestAnimComplete(ptUnit) != FALSE)
			fEnd = TRUE;
		break;
	}
	MonsterFireMissile(ptUnit);
	MonUniqueRunModsAtFrame(ptUnit);
	if (ptUnit->ptPath != NULL)
		PathStepFacing(ptUnit->ptPath);
	if (fEnd != FALSE)
		MonsterUpdateModeEnd(ptUnit);
	if (UnitGetMode(ptUnit) == 0 && UnitGetClass(ptUnit) == 528 && UnitTestFlag0(ptUnit, 1) != FALSE)
	{
		ptUnit->dwFlags0 &= ~1;
		UnitCreateWithClientId(478, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), UNIT_OBJECT, 0);
	}
	if (StatsUnitTestHasAction(ptUnit) != FALSE)
		SkillsUpdateActiveStates(ptUnit);
	UnitSndUpdateModeSounds(ptUnit);
	UnitSndUpdateFootsteps(ptUnit);
}

static void __fastcall MonsterSpawnCatapultMissile(UNIT *ptUnit)
{
	int nMissileIndex;
	DWORD dwMissile;
	UNIT *ptMissile;

	nMissileIndex = ClientSeedRand(&ptUnit->tSeed, 5);
#line 372
	D2ASSERT(nMissileIndex < scnCatapultMissiles);
	dwMissile = sgadwCatapultMissiles[nMissileIndex];
	ptMissile = MissileSpawnAtPosition(ptUnit, dwMissile, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
	if (ptMissile != NULL)
	{
		UnitSetLinkedUnit(ptMissile, ptUnit);
		UnitSetLinkedUnit(ptUnit, ptMissile);
		ParticleCreateOnUnit(ptMissile);
		ParticleSetFlag16(ptMissile, TRUE);
		UnitSetFlag(ptMissile, 262144, TRUE);
	}
}

static __inline DWORD MonsterModeTestMove(UNIT *ptUnit, const MONMODECMD *ptEntry)
{
	PTMONSTATS2TXT ptMonStats2;
	int nMode;

	if (ptUnit == NULL || ptEntry->dwMoveOffset == 0)
		return 0;
	nMode = ptEntry->dwMode;
	if (nMode >= 16)
		return 0;
	ptMonStats2 = MonStats2GetRec(ptUnit->dwClassId);
	if (ptMonStats2 == NULL)
		return 0;
	return ptMonStats2->abModesMoving[nMode >> 3] & gdwBitMasks[nMode & 7];
}

static void __fastcall MonsterSpawnExtraMissiles(UNIT *ptUnit, DWORD dwMissile, int nX, int nY)
{
	if (MonsterGetBaseClass(ptUnit) == 63)
	{
		D2SEED tSeed;
		MONSTATS *ptMonStats;
		int nStepX;
		int nStepY;
		int nCount;

		ptMonStats = DataTblsGetMonStats(UnitGetClass(ptUnit));
		if (ptMonStats == NULL)
			return;
		nStepX = 5;
		nStepY = 5;
		SeedInit(&tSeed);
		SeedSet(&tSeed, 1397049683);
		tSeed.dwHigh = UnitGetId(ptUnit);
		for (nCount = ptMonStats->aip3[GameGetDifficulty()]; nCount > 0; nCount--)
		{
			if (ClientSeedNext(&tSeed) & 1)
				nStepX = -nStepX;
			if (ClientSeedNext(&tSeed) & 1)
				nStepY = -nStepY;
			MissileSpawnTowardsPosition(ptUnit, dwMissile, nX + nStepX, nY + nStepY, 0, 1);
		}
	}
}

static void __fastcall MonsterUpdateModeEnd(UNIT *ptUnit)
{
	int nBase;
	DWORD dwMode;
	PATH *hPath;
	MONSTATS *ptMonStats;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return;
	dwMode = UnitGetMode(ptUnit);
	if (dwMode >= 16)
		return;
	nBase = MonsterGetBaseClass(ptUnit);
	if (dwMode == 13 && nBase != 78)
	{
		hPath = ptUnit->ptPath;
		if (hPath == NULL)
			return;
		StepSnapToSquare(hPath);
		PathSetMoving(hPath, 0);
		PathRestoreType(hPath);
		UnitModeChange(ptUnit, 3);
		return;
	}
	if (UnitFindPathTarget(ptUnit) != NULL)
		UnitTurnToFollowed(ptUnit, 0);
	ptMonStats = DataTblsGetMonStats(nBase);
	if (ptMonStats == NULL)
		return;
	if (ptMonStats->SplClientEnd != 0)
	{
		switch (UnitGetMode(ptUnit))
		{
		case 8:
			if (nBase == 110)
				return;
			if (nBase == 403 || nBase == 404)
			{
				UnitModeChange(ptUnit, 8);
				UnitInitModeAnim(ptUnit);
				return;
			}
			break;
		case 5:
			if (nBase == 403 || nBase == 404)
			{
				UnitModeChange(ptUnit, 8);
				UnitInitModeAnim(ptUnit);
				return;
			}
			break;
		case 9:
			if (nBase == 403 || nBase == 404)
			{
				UnitModeChange(ptUnit, 8);
				UnitInitModeAnim(ptUnit);
				return;
			}
			break;
		case 10:
			if (nBase == 136)
			{
				UnitModeChange(ptUnit, 11);
				UnitInitModeAnim(ptUnit);
				return;
			}
			break;
		case 11:
			if (nBase == 136)
				return;
			break;
		case 2:
			if (nBase == 231 || nBase == 118)
				return;
			break;
		case 4:
			if (nBase == 403 || nBase == 404)
			{
				UnitModeChange(ptUnit, 8);
				UnitInitModeAnim(ptUnit);
				return;
			}
			if (nBase == 497)
			{
				MonsterKillCarriedMissile(ptUnit);
				MonsterSpawnCatapultMissile(ptUnit);
			}
			break;
		case 14:
			if (nBase == 247)
				return;
			break;
		case 12:
			if (nBase == 284)
				return;
			break;
		}
	}
	if (UnitTestFlag0(ptUnit, CUNITFLAG_CLIENTID) != FALSE)
	{
		UnitModeChange(ptUnit, 1);
		UnitInitModeAnim(ptUnit);
		return;
	}
	if (UnitReadFlag(ptUnit, 8192) == FALSE)
	{
		UnitModeChange(ptUnit, 1);
		UnitInitModeAnim(ptUnit);
	}
}

void __fastcall MonsterSpawnBleedMissiles(UNIT *ptUnit, int nDefault, BOOL fChance)
{
	int nCount;
	int i;
	int nValue;
	PTMONSTATS2TXT ptMonStats2;
	DWORD dwStart;
	DWORD dwDir;
	DWORD dwLast;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	DWORD dwFacing;
	PATH *hPath;

	if (fChance != FALSE && ClientSeedNext(&ptUnit->tSeed) % 25 != 0)
		return;
	if (UnitGetType(ptUnit) == UNIT_MONSTER && UnitGetMode(ptUnit) == 3 && ClientSeedNext(&ptUnit->tSeed) % 3 != 0)
		return;
	nCount = nDefault;
	nValue = StatsGetTotalValue(ptUnit, 140, 0);
	if (nValue != 0)
		nCount = nValue;
	ptMonStats2 = MonStats2GetRec(UnitGetClass(ptUnit));
	if (ptMonStats2 == NULL || ptMonStats2->bleed <= 0)
		return;
	for (i = 0; i < nCount; i++)
	{
		hPath = ptUnit->ptPath;
		if (PathGetVelocity(hPath) != 0)
		{
			dwFacing = UnitGetPathFlagByte(ptUnit) >> 3;
			dwStart = (ClientSeedNext(&ptUnit->tSeed) % 7 + dwFacing - 3) & 7;
		}
		else
			dwStart = ClientSeedRand(&ptUnit->tSeed, 8);
		hRoom = UnitGetPathRoom(ptUnit);
		dwDir = dwStart;
		dwLast = (dwStart - 1) & 7;
		if (dwDir == dwLast)
			return;
		while (1)
		{
			nX = sganDirX[dwDir] + ClientUnitGetX(ptUnit);
			nY = sganDirY[dwDir] + ClientUnitGetY(ptUnit);
			if (CollisnTestPoint(hRoom, nX, nY, 1) == 0)
				break;
			dwDir = (dwDir + 1) & 7;
			if (dwDir == dwLast)
				return;
		}
		MissileSpawnTowardsPosition(ptUnit, ClientSeedRand(&ptUnit->tSeed, ptMonStats2->bleed * 2) + 18, nX, nY, 0, 1);
	}
}


static __inline void MonsterStand(UNIT *ptUnit)
{
	if (UnitGetType(ptUnit) == UNIT_MONSTER && ptUnit->dwMode < 16 && ptUnit->dwMode != 0 && ptUnit->dwMode != 12)
	{
		UnitTurnToFollowed(ptUnit, 0);
		UnitModeSnapToSquare(ptUnit);
		UnitModeChange(ptUnit, 1);
	}
}

static __inline void MonsterSpawnIceBreak(UNIT *ptUnit)
{
	CMISSILEARGS tMissile;
	int nMissile;

	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return;
	nMissile = UnitGetMonStats2(ptUnit)->Height + 271;
	MONSTER_CLEAR(tMissile);
	tMissile.dwFlags = 8224;
	tMissile.hSource = ptUnit;
	tMissile.hSpawnLocation = ptUnit;
	tMissile.nLevel = 1;
	tMissile.dwMissile = nMissile;
	MissileSpawnFromArgs(&tMissile);
	tMissile.dwMissile = 275;
	MissileSpawnFromArgs(&tMissile);
}

#define MONSTER_SKILL(ptUnit, ptParams) \
	{ \
		dwSkill = (ptParams)->field_00; \
		SkillsSetSkillLevel(ptUnit, dwSkill, (ptParams)->field_10, 0, D2_THIS_FILE, __LINE__); \
		hSkill = SkillsFindByKeyAnyItem(ptUnit, dwSkill); \
		UnitSetSkillThirdCached(ptUnit, hSkill); \
		dwSkillMode = SkillsGetNodeModeIfAny(ptUnit, hSkill); \
		if (dwSkillMode == 14) \
		{ \
			MONSEQTXT *ptSequence; \
			DWORD dwFrameMode, dwOut2, dwOut3, dwOut4; \
			int nFrames, i; \
			ptSequence = OverlayTblsGetAnimSequence(ptUnit); \
			nFrames = (int)SequenceGetLengthFixed(ptUnit) >> 8; \
			for (i = 0; i < nFrames; i++) \
			{ \
				TokTblsGetFrameData(ptSequence, i << 8, i << 8, &dwFrameMode, &dwOut2, \
					&dwOut3, \
					&dwOut4); \
				(ptUnit)->dwMode = dwFrameMode; \
				GfxUnitLoadSet((ptUnit), 0); \
			} \
		} \
		(ptParams)->field_04 = 0xFFFFFFFF; \
		UnitModeChange((ptUnit), dwSkillMode); \
	}

void __fastcall MonsterOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptParams)
{
	UNITMODEARGS tArgs;
	PATH *hPath;
	BOOL fParams;
	MONSTATS *ptMonStats;
	PTMONSTATS2TXT ptMonStats2;
	int nValue;
	BOOL fBleed;
	int nBase;
	DWORD dwTarget;
	UNIT *ptPlayer;
	UNIT *ptNew;
	BOOL fSound;
	DWORD dwSkill;
	SKILL *hSkill;
	DWORD dwSkillMode;
	int nDelta;
	int nFacing;
	BYTE bDir;

	hPath = ptUnit->ptPath;
	if (ptUnit->dwMode == 13)
	{
		StepSnapToSquare(hPath);
		PathRestoreType(hPath);
	}
	if (UnitIsDead(ptUnit) == FALSE)
		PathFreeIfSet(ptUnit);
	else if (dwMode != 8 && dwMode != 9)
	{
		PathRestoreCollisionMask(ptUnit, 0);
		MonsterCreateLight(ptUnit);
		ptUnit->dwFlags &= ~262144;
	}
	fParams = FALSE;
	if (dwMode != 19 && dwMode != 22 && dwMode != 21 && ptParams != NULL)
	{
		fParams = TRUE;
		if ((int)ptParams->field_0c > 0)
		{
			PathSetType(hPath, ptParams->field_0c);
			if (dwMode == 20)
			{
				PathSetDistMax(hPath, (BYTE)ptParams->field_14);
				PathSetStopDistance(hPath, (BYTE)ptParams->field_08);
			}
		}
		UnitSetSkillThirdCached(ptUnit, 0);
		MonUniqueRunModsAtModeStart(ptUnit);
	}
	if (DataTblsGetMonStats(ptUnit->dwClassId) == NULL)
		return;
	ptMonStats2 = MonStats2GetRec(ptUnit->dwClassId);
	if (ptMonStats2 == NULL)
		return;
	nBase = MonsterGetBaseClass(ptUnit);
	switch (dwMode)
	{
	case 1:
	case 23:
#line 1737
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 1);
		if (MonsterReadFlag(ptUnit, 1) != 0 || UnitModeFindPathToPoint(ptUnit, ptParams->field_00, ptParams->field_04) == 0)
		{
			MonsterStand(ptUnit);
			break;
		}
		if (dwMode == 1) UnitModeChange(ptUnit, 2); else UnitModeChange(ptUnit, 15);
		break;
	case 0:
	case 24:
#line 1758
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 1);
		dwTarget = ptParams->field_00;
		UnitSetTargetFromId(ptUnit, dwTarget, ptParams->field_04);
		if (MonsterReadFlag(ptUnit, 1) != 0 || UnitModeFindPathToUnit(ptUnit, dwTarget, ptParams->field_04) == 0)
		{
			MonsterStand(ptUnit);
			break;
		}
		if (dwMode == 0) UnitModeChange(ptUnit, 2); else UnitModeChange(ptUnit, 15);
		break;
	case 5:
	case 10:
	case 13:
	case 15:
	case 16:
	case 27:
	case 29:
#line 1782
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		dwTarget = ptParams->field_00;
		if (nBase == 231)
			break;
		UnitSetTargetFromId(ptUnit, dwTarget, ptParams->field_04);
		if (nBase == 304 && dwMode == 10)
		{
			UNIT *ptTarget = UnitFindPathTarget(ptUnit);
			UnitAddOverlay(ptTarget, 169, 0);
		}
		UnitTurnToFollowed(ptUnit, 0);
		if (nBase == 110)
			MonsterOnFlyMode(dwMode, ptUnit, ptParams);
		else if (nBase == 154 && dwMode == 13)
			PathSetFacingSmoothed(ptUnit->ptPath, 56);
		if (UnitGetClass(ptUnit) == 405 && dwMode == 13)
			PathSetFacingSmoothed(ptUnit->ptPath, 52);
		if (UnitGetClass(ptUnit) == 405 && dwMode == 15)
			PathSetFacingSmoothed(ptUnit->ptPath, 48);
		if (nBase == 155)
		{
			if (dwMode == 13)
				PathSetFacingSmoothed(ptUnit->ptPath, 52);
		}
		else if (nBase == 178 && dwMode == 13)
			PathSetFacingSmoothed(ptUnit->ptPath, 4);
		UnitModeChange(ptUnit, sgatModeCmd[dwMode].dwMode);
		if (MonsterModeTestMove(ptUnit, &sgatModeCmd[dwMode]) != 0)
			UnitModeFindPathToUnit(ptUnit, dwTarget, ptParams->field_04);
		break;
	case 4:
	case 11:
	case 12:
	case 14:
	case 17:
	case 26:
	case 28:
#line 1832
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		UnitSetTarget(ptUnit, 0);
		if ((ptParams->field_00 != 0 || ptParams->field_04 != 0) && (ptParams->field_00 != ClientUnitGetX(ptUnit) || ptParams->field_04 != ClientUnitGetY(ptUnit)))
			UnitPathSetExtra(ptUnit, ptParams->field_00, ptParams->field_04);
		UnitModeChange(ptUnit, sgatModeCmd[dwMode].dwMode);
		if (MonsterModeTestMove(ptUnit, &sgatModeCmd[dwMode]) != 0)
			UnitModeFindPathToPoint(ptUnit, ptParams->field_00, ptParams->field_04);
		if (nBase == 110)
			MonsterOnFlyMode(dwMode, ptUnit, ptParams);
		break;
	case 6:
		if (ptParams == NULL)
			break;
		MonUniqueSetHitFlag(ptUnit, ptParams->field_08 & 128);
		ptParams->field_08 &= 127;
		if ((int)ptParams->field_08 > 1)
			ptParams->field_08++;
		fBleed = TRUE;
		if (ptParams->field_08 != 0)
		{
			int nLife = StatsUnitGetValue(ptUnit, 6, 0) >> 8;
			if (nLife == (int)ptParams->field_08)
				fBleed = FALSE;
			else
				StatsUnitSetValue(ptUnit, 6, ptParams->field_08 << 8, 0);
		}
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		ptUnit->dwHitClass = ptParams->dwHitClass;
		StepSnapToSquare(hPath);
		UnitModeChange(ptUnit, 3);
		if (fBleed != FALSE)
			MonsterSpawnBleedMissiles(ptUnit, 1, FALSE);
		UnitSetDrawColorCount(ptUnit);
		MonUniqueRunModsAtHit(ptUnit);
		break;
	case 19:
#line 1896
		D2ASSERT(ptParams);
		MonUniqueSetHitFlag(ptUnit, ptParams->field_04 & 128);
		ptParams->field_04 &= 127;
		if ((int)ptParams->field_04 > 1)
			ptParams->field_04++;
		if (ptParams->field_04 != 0)
			StatsUnitSetValue(ptUnit, 6, ptParams->field_04 << 8, 0);
		ptUnit->dwHitClass = ptParams->field_00;
		MonsterSpawnBleedMissiles(ptUnit, 1, TRUE);
		UnitSetDrawColorCount(ptUnit);
		UnitModeAddHitOverlay(ptUnit, 13);
		UnitSndPlayModeSounds(ptUnit, 13, TRUE);
		MonUniqueRunModsAtHit(ptUnit);
		break;
	case 20:
#line 1921
		D2ASSERT(ptParams);
		if (ptParams->field_14 != 0)
			StatsUnitSetValue(ptUnit, 6, ptParams->field_14 << 8, 0);
		ptUnit->dwHitClass = ptParams->dwHitClass;
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		StepSnapToSquare(hPath);
		PathSetType(hPath, 11);
		PathSetSquareCountdown(hPath, (BYTE)ptParams->field_08);
		PathSetTargetCoord(hPath, (WORD)ptParams->field_00, (WORD)ptParams->field_04);
		PathCompute(hPath, ptUnit, 0);
		UnitModeChange(ptUnit, 13);
		break;
	case 18:
#line 1943
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		StepSnapToSquare(hPath);
		UnitSetTargetFromId(ptUnit, ptParams->field_00, ptParams->field_04);
		UnitTurnToFollowed(ptUnit, 0);
		UnitModeChange(ptUnit, 6);
		break;
	case 8:
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		ptUnit->dwHitClass = ptParams->dwHitClass;
		if (SelectFindSelectedUnit() == ptUnit)
		{
			if ((GameGetLeftButtonState() & 8) || (GameGetRightButtonState() & 8))
			{
				GameButtonsRelease();
				SelectSetUnitHeld(0);
			}
			else
				SelectClear();
		}
		StatsUnitSetValue(ptUnit, 6, 0, 0);
		if (StatsUnitTestStateGroupB(ptUnit) != FALSE)
		{
			ptUnit->dwFlags0 &= ~CUNITFLAG_02;
			ptUnit->dwFlags |= 262144;
			ptUnit->dwFlags0 |= CUNITFLAG_20;
		}
		if (StatsUnitTestStateGroupA(ptUnit) != FALSE)
		{
			MonsterSpawnIceBreak(ptUnit);
			ptUnit->dwHitClass = (ptUnit->dwHitClass & 15) | 160;
		}
		if (MONSTATS_TESTFLAG(ptMonStats2, MONSTATS2TXT_FLAG_deadCol) == 0)
			PathReplaceCollisionMask(ptUnit, 0);
		nValue = ptUnit->dwClassId;
		ptMonStats = DataTblsGetMonStats(nValue);
		if (ptMonStats == NULL)
			return;
		switch (ptMonStats->SplEndDeath)
		{
		case 1:
			if (ptMonStats->minion[0] >= 0 && ptMonStats->minion[0] < sgptDataTables->nMonsterStats)
			{
				ptNew = UnitCreateWithClientId(nValue, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), UNIT_MONSTER, 0);
				if (ptNew != NULL)
					ptNew->dwFlags0 &= ~CUNITFLAG_02;
				ptNew->dwHitClass = ptUnit->dwHitClass;
				UnitModeChange(ptNew, 0);
				MonsterChangeClass(ptUnit, ptMonStats->minion[0]);
			}
			break;
		}
		fSound = TRUE;
		switch (nBase)
		{
		case 127:
			UnitAddOverlay(ptUnit, 79, 0);
			break;
		case 190:
			if (UnitGetMode(ptUnit) == 14)
			{
				UnitModeChangeQuiet(ptUnit, 0);
				ptUnit->nAnimPos = 3584;
			}
			else
				UnitModeChange(ptUnit, 0);
			fSound = FALSE;
			break;
		case 238:
			UnitAddOverlay(ptUnit, 78, 0);
			break;
		case 247:
			UnitAddOverlay(ptUnit, 82, 0);
			break;
		case 110:
			UnitAddOverlay(ptUnit, 146, 0);
			UnitModeChange(ptUnit, 0);
			if (ParticleGetScreenHeight(ptUnit) != 0)
			{
				ParticleSetResumed(ptUnit);
				ParticleSetEndFromBelow(ptUnit, 0);
				ParticleSetSpeed(ptUnit, 0, 0, -16, 1);
				ParticleSetEnd(ptUnit, 0, 0, 0, 0);
			}
			fSound = FALSE;
			break;
		case 258:
		case 261:
			UnitAddOverlay(ptUnit, 157, 0);
			break;
		case 356:
			SkillsSpawnMissileTowardAim(ptUnit, MISSILE_DOPPLEZONEXPLODE, 0, 1);
			break;
		case 351:
		case 352:
		case 353:
			GfxUnitRemoveAllOverlays(ptUnit);
			UnitAddOverlay(ptUnit, UnitGetClass(ptUnit) - 173, 0);
			break;
		case 284:
			MONSTER_CLEAR(tArgs);
			tArgs.field_00 = 216;
			tArgs.field_10 = 1;
			MonsterOnMode(21, ptUnit, &tArgs);
			fSound = FALSE;
			break;
		case 118:
			UnitAddOverlay(ptUnit, 184, 0);
			break;
		case 360:
		case 558:
			UnitAddOverlay(ptUnit, 185, 0);
			break;
		case 310:
		case 311:
		case 312:
			UnitAddOverlay(ptUnit, 187, 0);
			break;
		case 212:
			UnitAddOverlay(ptUnit, 188, 0);
			UnitAddOverlay(ptUnit, 189, 0);
			break;
		case 453:
			bDir = UnitGetPathFlagByte(ptUnit);
			switch (MonsterRegionLookupTableB(bDir) % 4)
			{
			case 0:
				SoundInstCreateOrReuse(1308, ptUnit, 0, 0, 0);
				break;
			case 1:
				SoundInstCreateOrReuse(1311, ptUnit, 0, 0, 0);
				break;
			case 2:
				SoundInstCreateOrReuse(1314, ptUnit, 0, 0, 0);
				break;
			case 3:
				SoundInstCreateOrReuse(1317, ptUnit, 0, 0, 0);
				break;
			}
			UnitModeChange(ptUnit, 0);
			fSound = FALSE;
			break;
		case 461:
			UnitAddOverlay(ptUnit, 204, 0);
			SoundInstCreateOrReuse(2419, ptUnit, 0, 0, 0);
			break;
		case 425:
		case 426:
		case 427:
			MissileSpawnAtPosition(ptUnit, 470, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
			UnitModeChange(ptUnit, 0);
			SoundInstCreateOrReuse(790, ptUnit, 0, 0, 0);
			fSound = FALSE;
			break;
		case 497:
			switch (ptUnit->dwClassId)
			{
			case 498:
				UnitAddOverlay(ptUnit, 226, 0);
				break;
			case 497:
			case 499:
				UnitAddOverlay(ptUnit, 225, 0);
				break;
			}
			break;
		case 469:
		case 474:
			UnitAddOverlay(ptUnit, 229, 0);
			break;
		case 441:
			nFacing = (PathGetFacing(hPath) + 32) % 64;
			PathSetFacingSmoothed(hPath, nFacing);
			break;
		case 570:
			MissileSpawnAtPosition(ptUnit, 614, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
		case 559:
			ptUnit->dwFlags |= 262144;
			ptUnit->dwFlags0 |= CUNITFLAG_20;
			UnitModeChange(ptUnit, 12);
			fSound = FALSE;
			break;
		case 417:
		case 418:
			UnitAddOverlay(ptUnit, 271, 0);
			break;
		}
		if (fSound != FALSE)
			UnitModeChange(ptUnit, 0);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		UnitDestroyLight(ptUnit);
		break;
	case 9:
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		ptPlayer = UnitGetPlayer();
		if (MONSTATS_TESTFLAG(ptMonStats2, MONSTATS2TXT_FLAG_deadCol) == 0)
			PathReplaceCollisionMask(ptUnit, 0);
		StatsUnitSetValue(ptUnit, 6, 0, 0);
		if (UnitFindPathTarget(ptPlayer) == ptUnit)
			UnitSetTarget(ptPlayer, 0);
		if (nBase == 284 && ptUnit->dwMode == 14)
		{
			hSkill = SkillsFindByKeyAnyItem(ptUnit, 216);
			UnitSetSkillThirdCached(ptUnit, hSkill);
		}
		else
		{
			UnitModeChange(ptUnit, 12);
			UnitSetDead(ptUnit);
		}
		if (ptUnit->dwClassId != 211 && nBase != 497 && nBase != 417 && nBase != 418)
			GfxUnitRemoveAllOverlays(ptUnit);
		if (nBase == 435)
		{
			ptNew = MissileSpawnAtPosition(ptUnit, 424, ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 0, 1);
			UnitSetDead(ptNew);
		}
		switch (nBase)
		{
		case 344:
		case 559:
		case 570:
			ptUnit->dwFlags |= 262144;
			break;
		}
		ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_02) | CUNITFLAG_20;
		if (StatsUnitTestStateGroupB(ptUnit) != FALSE)
		{
			ptUnit->dwFlags |= 262144;
			ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_04) | CUNITFLAG_20;
		}
		UnitDestroyLight(ptUnit);
		break;
	case 7:
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		if (ptParams != NULL && ptParams->field_08 != 0)
			StatsUnitSetValue(ptUnit, 6, ptParams->field_08 << 8, 0);
		if (UnitTestFlag0(ptUnit, 512) != FALSE)
			ptUnit->dwFlags0 |= CUNITFLAG_02;
		else if (MONSTATS_TESTFLAG(ptMonStats2, MONSTATS2TXT_FLAG_isSel) != 0)
			ptUnit->dwFlags0 |= CUNITFLAG_02;
		else
			ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		if (MONSTATS_TESTFLAG(ptMonStats2, MONSTATS2TXT_FLAG_shadow) == 0)
			ptUnit->dwFlags0 |= CUNITFLAG_20;
		else
			ptUnit->dwFlags0 &= ~CUNITFLAG_20;
		UnitSetAlive(ptUnit);
		if (ptParams != NULL)
		{
			UnitModeApplyServerPosition(ptUnit, (WORD)ptParams->field_00, (WORD)ptParams->field_04, 0, 0, 0);
			nDelta = ClientUnitGetX(ptUnit) - ptParams->field_00;
			if (nDelta < 0)
				nDelta = -nDelta;
			if (nDelta <= 1)
			{
				nDelta = ClientUnitGetY(ptUnit) - ptParams->field_04;
				if (nDelta < 0)
					nDelta = -nDelta;
				if (nDelta <= 1)
				{
					MonsterStand(ptUnit);
					break;
				}
			}
			if (MonsterReadFlag(ptUnit, 1) == 0 && UnitModeFindPathToPoint(ptUnit, ptParams->field_00, ptParams->field_04) != 0 && StatsGetState(ptUnit, 143) == 0
				&& MonStats2TestClassMode(ptUnit->dwClassId, MONSTATS2TXT_FLAG_mWL) != 0)
			{
				UnitModeChange(ptUnit, 2);
				break;
			}
		}
		MonsterStand(ptUnit);
		break;
	case 22:
#line 2296
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
#line 2299
		MONSTER_SKILL(ptUnit, ptParams);
		SkillsOnModeStartAtUnit(ptUnit, ptParams);
		break;
	case 21:
#line 2315
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		UnitSetTarget(ptUnit, 0);
#line 2320
		MONSTER_SKILL(ptUnit, ptParams);
		SkillsStartAtPlace(ptUnit, ptParams);
		break;
	default:
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		MonsterStand(ptUnit);
		break;
	}
	if (fParams != FALSE && ptParams != NULL && ptParams->field_10 != 0)
	{
		nValue = StatsUnitGetValue(ptUnit, 67, 0);
		if (nValue != ptParams->field_10)
		{
			StatsUnitFreeStateLists(ptUnit);
			StatsUnitAddValue(ptUnit, 67, ptParams->field_10 - nValue, 0);
#line 2349
			UnitUpdateAnimRate(ptUnit, D2_THIS_FILE, __LINE__);
		}
	}
	MonUniqueRunModsAtModeEnd(ptUnit);
	if (MonsterReadFlag(ptUnit, 1) != 0)
	{
		if (ptUnit->dwMode != 1)
			MonsterStand(ptUnit);
		if (hPath != NULL)
			PathClearSteps(hPath);
	}
}



UNIT * __fastcall MonsterGetLastKashya(void)
{
	return sghMonster96;
}

UNIT * __fastcall MonsterFindAiPlayer(UNIT *ptUnit)
{
	DWORD dwId;

	if (ptUnit->eType == UNIT_MONSTER && MonsterData(ptUnit) != 0)
	{
		dwId = MonsterData(ptUnit)->dwOwnerId;
		if (dwId != -1)
			return UnitGetFromId(dwId, UNIT_PLAYER);
	}
	return NULL;
}

BOOL __fastcall MonsterGetAiPlayerId(UNIT *ptUnit, BYTE *pbNone, DWORD *pdwId)
{
	DWORD dwId;

	*pbNone = 1;
	*pdwId = -1;
	if (ptUnit->eType == UNIT_MONSTER && MonsterData(ptUnit) != 0)
	{
		dwId = MonsterData(ptUnit)->dwOwnerId;
		if (dwId != -1)
		{
			*pdwId = dwId;
			*pbNone = 0;
			return TRUE;
		}
	}
	return FALSE;
}

static __inline void MonsterRise(UNIT *ptUnit)
{
	UnitSetFlag0(ptUnit, 14, TRUE);
	CollisnSetPoint(UnitGetPathRoom(ptUnit), ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 4096);
	CollisnSetPoint(UnitGetPathRoom(ptUnit), ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 256);
	PathSetCollisionPatternByUnit(ptUnit, 1);
	PathSetCollisionTestMask(ptUnit->ptPath, 15361);
	if (ParticleGetScreenHeight(ptUnit) != 0)
	{
		ParticleSetResumed(ptUnit);
		ParticleSetEndFromBelow(ptUnit, 0);
		ParticleSetSpeed(ptUnit, 0, 0, -8, 1);
		ParticleSetEnd(ptUnit, 0, 0, 0, 0);
	}
}

static void __fastcall MonsterOnFlyMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptParams)
{
	if (dwMode == 12)
	{
		UnitSetFlag0(ptUnit, 14, FALSE);
		CollisnClearPoint(UnitGetPathRoom(ptUnit), ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 4096);
		CollisnClearPoint(UnitGetPathRoom(ptUnit), ClientUnitGetX(ptUnit), ClientUnitGetY(ptUnit), 256);
		PathSetCollisionPatternByUnit(ptUnit, 5);
		PathSetCollisionTestMask(ptUnit->ptPath, 0);
		if (ParticleGetScreenHeight(ptUnit) == 0)
		{
			ParticleCreateOnUnit(ptUnit);
			ParticleSetResumed(ptUnit);
			ParticleSetEndFromBelow(ptUnit, 1);
			ParticleSetSpeed(ptUnit, 0, 0, 2, 1);
			ParticleSetEnd(ptUnit, 0, 0, 160, 0);
		}
	}
	else if (dwMode == 14 || dwMode == 10)
		MonsterRise(ptUnit);
}

void __fastcall MonsterApplyPetRecord(UNIT *ptUnit, MONUNIQUE100B4080 *ptArg)
{
	HIREOFFER tOffer;
	HIRELINGTXT *ptHireStats;
	int nAct;
	int nDifficulty;
	int nLevel;
	int nLevels;
	int nSkill;
	DWORD dwMode;
	int nSkillLevel;
	int i;

	if (ptUnit == NULL || ptArg == NULL)
		return;
	ptUnit->dwFlags0 |= 514;
	nAct = MonsterKillsLogClassify(GameIsExpansion(), 0, ptArg->wNameString);
	nDifficulty = GameGetDifficulty();
	if (MonsterKillsLogRollHireling(GameIsExpansion(), UnitGetPlayer(), ptArg->dwSeed, nAct, nDifficulty, &tOffer) == FALSE)
		return;
	nLevel = tOffer.nLevel;
	ptHireStats = MonsterTblsGetHireling(GameIsExpansion(), tOffer.nId, nLevel);
	if (ptHireStats == NULL)
		return;
	nLevels = nLevel - ptHireStats->level;
	if (nLevels < 0)
		nLevels = 0;
	for (i = 0; i < 6; i++)
	{
		nSkill = ptHireStats->skill[i];
		if (nSkill <= 0 || nSkill >= sgptDataTables->nNumSkills)
			break;
		nSkillLevel = ((char)ptHireStats->lvlperlvl[i] * nLevels >> 5) + (char)ptHireStats->skilllevel[i];
		if (nSkillLevel >= 32)
			nSkillLevel = 32;
		dwMode = (char)ptHireStats->mode[i];
#line 2479
		SkillsSetSkillLevel(ptUnit, nSkill, nSkillLevel, 0, D2_THIS_FILE, __LINE__);
		SkillsSetNodeMode(SkillsFindByKeyAnyItem(ptUnit, nSkill), dwMode);
	}
	if (ptArg->wNameString == 1057)
		MonsterSetName(ptUnit, StrGetStringByIndex(11021));
	else
		MonsterSetName(ptUnit, StrGetStringByIndex(ptArg->wNameString));
	ItemRetestWornItems(ptUnit);
}

BOOL __fastcall MonsterTestNotUniqueNorSuper(UNIT *ptUnit)
{
	if (ptUnit == NULL)
		return FALSE;
	if (UnitGetType(ptUnit) != UNIT_MONSTER)
		return FALSE;
	if (UnitTestMonsterCombinedFlag(ptUnit->dwClassId) == 0)
		return FALSE;
	if (MonsterIsUnique(ptUnit) != FALSE)
		return FALSE;
	if (MonsterIsSuperUnique(ptUnit) != FALSE)
		return FALSE;
	return TRUE;
}


#pragma pack(push, 1)
struct SCMD107_MONAI
{
	BYTE bCmd;
	DWORD dwId;
	WORD wValue;
};
#pragma pack(pop)

void __fastcall MonsterOnAiWord(SCMD107_MONAI *ptCmd)
{
	UNIT *ptUnit;
	DWORD dwValue;

	ptUnit = UnitGetFromId(ptCmd->dwId, UNIT_MONSTER);
	if (ptUnit != NULL)
	{
		dwValue = ptCmd->wValue == 65535 ? -1 : ptCmd->wValue;
		if (ptUnit->eType == UNIT_MONSTER && MonsterData(ptUnit) != 0)
			MonsterData(ptUnit)->dwAiWord = dwValue;
	}
}


BOOL __fastcall UnitTestFlag0(UNIT *ptUnit, DWORD dwMask)
{
	DWORD dwFlags;
	BOOL fSet;

	if (ptUnit == NULL)
		return FALSE;
	dwFlags = ptUnit->dwFlags0;
	dwFlags &= dwMask;
	fSet = dwFlags != 0;
	return fSet;
}

void __fastcall UnitSetFlag(UNIT *ptUnit, DWORD dwMask, BOOL fSet)
{
	if (ptUnit == NULL)
		return;
	if (fSet)	/* FIT: inline size: this one test is short, the file writes the others out: MonsterUpdateModeEnd */
		ptUnit->dwFlags |= dwMask;
	else
		ptUnit->dwFlags &= ~dwMask;
}
