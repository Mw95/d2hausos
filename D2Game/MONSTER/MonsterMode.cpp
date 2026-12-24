/* The statement logic of the functions that start, update and end the modes, MonsterModeGetBaseClass, MonsterModeFireQuills and MonsterModeTestActionFrame, MonsterModeStartDeath, MonsterModeUpdateAttack, MonsterModeMoves and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterMode.cpp"
#include <stddef.h>
#include "../D2game.h"
#include "../AI/AiThink.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../ITEMS/Items.h"
#include "../INVENTORY/InvMode.h"
#include "Monster.h"
#include "MonsterAI.h"
#include "MonsterEval.h"
#include "MonsterMsg.h"
#include "MonsterUnique.h"
#include "MonsterMode.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitEvent.h"
#include "../UNIT/SUnitMsg.h"
#include "../UNIT/sunitproxy.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiTatics.h"
#include "../SKILLS/SkillMonst.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillSor.h"
#include "Fog.h"
#include "UnitStat.h"
#include "MonsterRead.h"
#define NUM_MONSTERMODES		16
#define NUM_DIFFICULTY_LEVELS	3
#define StatsGetState(hUnit, nState) \
	StatsGetState((hUnit), (nState))

__inline int MonsterModeGetBaseClass(int nClass)
{
	MONSTATS *ptStats;
	int nBase;

	ptStats = MonStatsGetRec(nClass);
	if (ptStats == NULL)
		nBase = nClass;
	else
		nBase = ptStats->nBaseId;
	return nBase;
}

__inline int MonsterModeReadBaseClass(UNIT *hUnit)
{
	if (UnitGetType(hUnit) == UNIT_MONSTER)
		return MonsterModeGetBaseClass(UnitGetClass(hUnit));
	return -1;
}

typedef BOOL (__fastcall *PFNMONMODESTART)(GAME *ptGame, MONMODECHANGE *ptReq);
typedef int (__fastcall *PFNMONMODEDO)(GAME *ptGame, UNIT *hUnit);
typedef void (__fastcall *PFNMONMODEEND)(GAME *ptGame, UNIT *hUnit);
struct MONMODEENTRY
{
 	PFNMONMODESTART	pfnStart;
 	PFNMONMODEDO	pfnDo;
 	PFNMONMODEEND	pfnEnd;
 	BOOL		fFrameEvents;
};
typedef struct MONMODEENTRY MONMODEENTRY;

struct MONMODECHART
{
 	BOOL		bAlways;
 	BOOL		bNever;
 	BOOL		bColumn;
};
typedef struct MONMODECHART MONMODECHART;

typedef void (__fastcall *PFNGAMEUNIT)(GAME *ptGame, UNIT *hUnit);

static const MONMODECHART sgatMonModeChart[NUM_MONSTERMODES] =
{
	{ FALSE, TRUE, FALSE },
	{ FALSE, TRUE, FALSE },
	{ TRUE, FALSE, FALSE },
	{ FALSE, TRUE, FALSE },
	{ FALSE, FALSE, TRUE },
	{ FALSE, FALSE, TRUE },
	{ FALSE, TRUE, FALSE },
	{ FALSE, FALSE, TRUE },
	{ FALSE, FALSE, TRUE },
	{ FALSE, FALSE, TRUE },
	{ FALSE, FALSE, TRUE },
	{ FALSE, FALSE, TRUE },
	{ FALSE, TRUE, FALSE },
	{ TRUE, FALSE, FALSE },
	{ TRUE, FALSE, FALSE },
	{ TRUE, FALSE, FALSE },
};

__inline DWORD MonsterModeMoves(UNIT *hUnit, int eMode)
{
	const MONMODECHART *ptChart;
	MONSTATS2TXT *ptStats2;

	if (hUnit == NULL || eMode >= NUM_MONSTERMODES)
		return 0;
	ptChart = &sgatMonModeChart[eMode];
	if (ptChart->bAlways)
		return 1;
	if (ptChart->bNever)
		return 0;
	if (!ptChart->bColumn)
		return 0;
	ptStats2 = MonStats2GetRec(UnitGetClass(hUnit));
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abModesMoving[eMode >> 3] & gdwBitMasks[eMode & 7];
}

__inline DWORD MonStats2ReadHasMode(int nClass, int nFlag)
{
	MONSTATS2TXT *ptStats2;

	ptStats2 = MonStats2GetRec(nClass);
	if (ptStats2 == NULL)
		return 0;
	return ptStats2->abModes[nFlag >> 3] & gdwBitMasks[nFlag & 7];
}

__inline BOOL MonsterModeTestFlag(UNIT *hUnit, DWORD dwFlag)
{
	BOOL fSet;

	if (hUnit == NULL)
		return FALSE;
	fSet = (hUnit->dwFlags0 & dwFlag) != 0;
	return fSet;
}

static __inline BOOL MonsterModeTestActionFrame(UNIT *hUnit)
{
	int nMode;

	if (hUnit != NULL)
	{
		nMode = UnitGetMode(hUnit);
		if (nMode == 14)
			return MonsterModeTestFlag(hUnit, 64);
	}
	if (hUnit->bAnimEvent == 1)
		return TRUE;
	return FALSE;
}

struct MONBOSSDROP
{
 	int			nClass;
 	int			nTreasureClass;
 	int			nQuality;
 	int			nQuest;
 	int			nQuestFlag;
 	int			nQualityQuest;
};
typedef struct MONBOSSDROP MONBOSSDROP;

static int sganChampionTC[15] =
{
	36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 45, 46, 47,
};
static int sgnChampionTC = sizeof(sganChampionTC) / sizeof(sganChampionTC[0]);

static MONBOSSDROP sgatBossDrops[9] =
{
	{ 156, 58, 4, 6, 6, 4 },
	{ 267, 59, 3, 2, 2, 4 },
	{ 211, 61, 4, 13, 14, 4 },
	{ 250, 60, 4, 12, 13, 4 },
	{ 242, 62, 4, 20, 22, 4 },
	{ 256, 63, 4, 22, 25, 4 },
	{ 243, 64, 4, 23, 26, 4 },
	{ 526, 94, 4, 34, 38, 4 },
	{ 544, 95, 4, 36, 40, 4 },
};
static DWORD sgdwBossDrops = sizeof(sgatBossDrops) / sizeof(DWORD);

static BYTE sgabEndToNeutral[NUM_MONSTERMODES] =
{
	0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
};

static BOOL sgbMonModesOff;

void __fastcall MonsterModeClearOverride(UNIT *hUnit)
{
	MONSTERDATA *ptMonster;
	MONMODEDATA *ptModeData;

	ptMonster = UnitReadMonsterData(hUnit);
	ptModeData = ptMonster != NULL ? ptMonster->ptModeData : NULL;
	ptModeData->dwPathTypeNext = 0;
	ptModeData->nVelocityNext = 0;
	ptModeData->bDistMaxNext = 0;
}

/* STAND-IN: dead functions: no caller in 1.10, dropped by the link; 1.14d still has them here (005a6220, 005a6230, 005a6250) */
DWORD __fastcall MonsterModeDataGetVelocity(MONMODEDATA *ptModeData)
{
	return ptModeData->nVelocity;
}

void __fastcall MonsterModeReadOverride(MONMODEDATA *ptModeData, DWORD *pdwPathType, DWORD *pdwVelocity, BYTE *pbDistMax)
{
	*pdwPathType = ptModeData->dwPathTypeNext;
	*pdwVelocity = ptModeData->nVelocityNext;
	*pbDistMax = ptModeData->bDistMaxNext;
}

int *__fastcall MonsterModeDataGetField14(MONMODEDATA *ptModeData)
{
	return &ptModeData->nPathStat;
}

void __fastcall MonsterModeSetOverride(MONMODEDATA *ptModeData, DWORD dwPathType, DWORD dwVelocity, BYTE bDistMax)
{
	if (dwPathType)
		ptModeData->dwPathTypeNext = dwPathType;
	if (dwVelocity)
		ptModeData->nVelocityNext = dwVelocity;
	if (bDistMax)
	{
		if (bDistMax >= 78)
			bDistMax = 77;
		ptModeData->bDistMaxNext = bDistMax;
	}
}

MONMODEDATA * __fastcall MonsterModeCreate(GAME *ptGame)
{
	MONMODEDATA *ptModeData;

#line 319
	ptModeData = (MONMODEDATA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(MONMODEDATA));
	memset(ptModeData, 0, sizeof(MONMODEDATA));
	return ptModeData;
}

void __fastcall MonsterModeFree(GAME *ptGame, MONMODEDATA *ptModeData)
{
#line 327
	D2FREEPOOL(ptGame->pMemPool, ptModeData);
}

static void __fastcall MonsterModeDropTreasureClass(GAME *ptGame, UNIT *hUnit, BOOL fAlways, MONMODECHANGE *ptReq)
{
	SUPERUNIQUESTXT *ptSuper;
	MONSTATS *ptMonsterStats;
	GAMEROOM *hRoom;
	UNIT *hKiller;
	UNIT *hOwner;
	void *hStatList;
	DWORD dwOwnerType;
	void *hQuest;
	int eLevelId;
	int nDifficulty;
	int nLevel;
	int nSuper;
	short nTC;
	DWORD dwOwnerId;

#line 404
	D2ASSERT(hUnit);
	hRoom = UnitGetPathRoom(hUnit);
#line 406
	D2ASSERT(hRoom);
	eLevelId = DungeonRoomGetLevelId(hRoom);
	DrlgGetActNum(eLevelId);
	ptMonsterStats = MonStatsGetRec(UnitGetClass(hUnit));
#line 410
	D2ASSERT(ptMonsterStats);
	nDifficulty = ptGame->bDifficultyLevel;
	nLevel = ITEMSGetUnitLevel(hUnit, eLevelId);
	nSuper = MonsterUniqueGetSuperUnique(ptGame, hUnit);
	if (nSuper != -1)
	{
		ptSuper = MonsterTblsGetSuperUnique(nSuper);
		if (ptSuper == NULL)
			nTC = ptMonsterStats->TreasureClass[nDifficulty][2];
		else
			nTC = ptSuper->TC[nDifficulty];
	}
	else if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_CHAMPION))
		nTC = ptMonsterStats->TreasureClass[nDifficulty][1];
	else if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_UNIQUE))
		nTC = ptMonsterStats->TreasureClass[nDifficulty][2];
	else
		nTC = ptMonsterStats->TreasureClass[nDifficulty][0];
	if (ptMonsterStats->TCQuestId > 0 && (WORD)ptMonsterStats->TreasureClass[nDifficulty][3] > 0 && ptReq)
	{
		hKiller = ptReq->hTarget;
		if (hKiller)
		{
			if (UnitGetType(hKiller) != UNIT_PLAYER)
			{
				hOwner = AiGetOwner(hKiller);
				if (StatsUnitTestOwnedState(hKiller))
				{
					hStatList = StatsFindListByMask(hKiller, 2048);
					if (hStatList)
					{
						dwOwnerType = StatsGetListSourceType(hStatList);
						dwOwnerId = StatsGetListSourceId(hStatList);
						hOwner = SUnitFind(ptGame, dwOwnerType, dwOwnerId);
					}
				}
				if (hOwner)
					hKiller = hOwner;
			}
			if (UnitGetType(hKiller) == UNIT_PLAYER)
			{
				hQuest = PlayerReadQuestRecord(ptGame, hKiller);
				if (hQuest && StepTestGridBit(hQuest, ptMonsterStats->TCQuestId, 15) != 1 && StepTestGridBit(hQuest, ptMonsterStats->TCQuestId, 1) != 1 && StepTestGridBit(hQuest, ptMonsterStats->TCQuestId, ptMonsterStats->TCQuestCP) != 1)
					nTC = ptMonsterStats->TreasureClass[nDifficulty][3];
			}
		}
	}
	ITEMSDropTreasureClassIndex(ptGame, hUnit, ptReq->hTarget, nTC, 0, nLevel, fAlways, NULL, NULL, 0);
}

void __fastcall MonsterModeDropItems(GAME *ptGame, MONMODECHANGE *ptReq, DWORD dwUnused)
{
	UNIT *hUnit;
	GAMEROOM *hRoom;
	MONSTATS *ptMonsterStats;

	hUnit = ptReq->hUnit;
#line 493
	D2ASSERT(hUnit);
	if (UnitReadFlag0(hUnit, UNITFLAG0_NOTREASURE))
		return;
#line 504
	D2ASSERTMSG(hUnit->dwClassId != 344, "A bone wall died and didn't have the UNIT_MASK_SPAWNNOITEM bit set!");
	if (CollisnTestPoint(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), 2049))
		return;
	hRoom = UnitGetPathRoom(hUnit);
#line 511
	D2ASSERT(hRoom);
	ptMonsterStats = MonStatsGetRec(UnitGetClass(hUnit));
#line 516
	D2ASSERT(ptMonsterStats);
	MonsterModeDropTreasureClass(ptGame, hUnit, FALSE, ptReq);
}

void __fastcall MonsterModeRegen(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	int nRegen;
	int nLife;
	int nMaxLife;
	void *hState;
	DWORD dwUnitId;
	UNIT *hKiller;
	GAMEROOM *hRoom;
	int anStates[2];
	BYTE bOldShare;
	BYTE bShare;
	int nChange;
	int i;

	nRegen = StatsUnitGetValue(hUnit, STATS_HPREGEN, 0);
	if (StatsUnitTestRegenBaseOnly(hUnit))
		nRegen -= StatsUnitGetBaseValue(hUnit, STATS_HPREGEN, 0);
	if (StatsGetState(hUnit, 52) && nRegen >= 0)
		return;
	EventAdd(ptGame, hUnit, EVENT_REGENERATE, ptGame->nFrame + 1, 0, 0);
	if (!nRegen)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_REGENERATE, 0);
		return;
	}
	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	nMaxLife = StatsUnitCalcMaxHp(hUnit);
	if (nRegen < 0 && nLife < 256)
	{
		hRoom = UnitGetPathRoom(hUnit);
		if (hRoom == NULL || DungeonRoomIsTown(hRoom))
			return;
	}
	nLife += nRegen;
	if (nLife > nMaxLife)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_REGENERATE, 0);
		nLife = nMaxLife;
	}
	if (nLife < 1)
		nLife = 0;
	StatsUnitSetValue(hUnit, STATS_HITPOINTS, nLife, 0);
	bOldShare = (BYTE)StatsUnitGetValue(hUnit, STATS_LAST_SENT_HP_PCT, 0);
	bShare = MonsterReadLifeShare(hUnit);
	nChange = bOldShare - bShare;
	if (nChange < 0)
		nChange = -nChange;
	if (nChange > 4)
	{
		SUnitMsgLifeShare(hUnit, bShare);
		StatsUnitSetValue(hUnit, STATS_LAST_SENT_HP_PCT, bShare, 0);
	}
	if (nLife || !UnitGetMode(hUnit) || UnitGetMode(hUnit) == 12)
		return;
	hState = NULL;
	anStates[0] = 2;
	anStates[1] = 62;
	for (i = 0; i < 2 && hState == NULL; i++)
		hState = StatsFindListByState(hUnit, anStates[i]);
	hUnit->dwHitClass = 0;
	hKiller = NULL;
	if (hState)
	{
		dwUnitId = StatsGetListSourceId(hState);
		hKiller = SUnitFind(ptGame, StatsGetListSourceType(hState), dwUnitId);
	}
	if (StatsGetState(hUnit, STATE_UNINTERRUPTABLE))
	{
		StatsUnitSetActiveStateBit(hUnit, STATE_DEATH_DELAY, 1);
		return;
	}
	SUnitDmgKill(ptGame, hUnit, hKiller, 1);
	SUnitEventRun(ptGame, 10, hUnit, hKiller, NULL);
	if (hKiller)
		SUnitEventRun(ptGame, 9, hKiller, hUnit, NULL);
}

static __inline void MonsterModeFireQuills(GAME *ptGame, UNIT *hUnit, int nSkill)
{
	void *ptPath;
	UNIT *hTarget;
	int nClass;
	int nTargetX;
	int nTargetY;
	int nStepX;
	int nStepY;
	int nCount;
	MONSTATS *ptMonsterStats;
	D2SEED tSeed;

	nClass = MonsterGetClassBase(hUnit);
	if (nClass < 0 || nClass >= sgptDataTables->nMonsterStats)
		return;
	if (nClass != 63)
		return;
	ptPath = hUnit->ptPath;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget == NULL)
	{
		nTargetX = PathGetTargetX(ptPath);
		nTargetY = PathGetTargetY(ptPath);
	}
	else
	{
		nTargetX = UnitReadX(hTarget);
		nTargetY = UnitReadY(hTarget);
	}
	nStepY = 5;
	nStepX = 5;
	PathSetTarget(ptPath, 0);
	SeedInit(&tSeed);
	SeedSet(&tSeed, 1397049683);
	nClass = UnitGetClass(hUnit);
	tSeed.dwHigh = UnitGetId(hUnit);
	ptMonsterStats = MonStatsGetRec(nClass);
	for (nCount = ptMonsterStats->aip3[ptGame->bDifficultyLevel]; nCount > 0; nCount--)
	{
		if (SeedStep(&tSeed) & 1)
			nStepX = -nStepX;
		if (SeedStep(&tSeed) & 1)
			nStepY = -nStepY;
		PathSetTargetCoord(ptPath, nTargetX + nStepX, nTargetY + nStepY);
		SkillsCreateMissile(ptGame, nSkill, hUnit, 0, 1, 0, 0, 0, 0, 0);
	}
	PathSetTarget(ptPath, hTarget);
}

BOOL __fastcall MonsterModeUseSkill(GAME *ptGame, UNIT *hUnit, int nSkillArg)
{
	DIFFICULTYLEVELSTXT *ptDifficulty;
	int nMissile;
	int nLevel;

	if (hUnit == NULL)
		return FALSE;
	nMissile = MonsterRegionGetMissileField(hUnit, nSkillArg);
	if (nMissile < 0)
		return FALSE;
	ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	nLevel = ptDifficulty->MonsterSkillBonus + 1;
	if (UnitReadFlag0(hUnit, UNITFLAG0_200))
		nLevel = StatsUnitGetValue(hUnit, STATS_LEVEL, 0);
	if (SkillsCreateMissile(ptGame, nMissile, hUnit, 0, nLevel, 0, 0, 0, 0, 1))
		MonsterModeFireQuills(ptGame, hUnit, nMissile);
	return TRUE;
}

static void MonsterModeSetAtTarget(GAME *ptGame, UNIT *hUnit, int eMode)
{
	MONMODECHANGE tReq;

	MonsterModeInit(hUnit, eMode, &tReq);
	tReq.hTarget = SUnitGetTarget(ptGame, hUnit);
	MonsterModeSet(ptGame, &tReq, TRUE);
}

/* FIT: no witness: 1.10 has a copy of MonStatsGetRec in front of MonsterModeEndAttack, so a function that the link dropped stood here and called it; which one is not known. This one is the first half of MonsterModeEndAttack: TRUE when the end of the attack starts the ai */
BOOL __fastcall MonsterModeEndRunAi(GAME *ptGame, UNIT *hUnit)
{
	int nMode;
	int nClass;
	int nIndex;

	nMode = UnitGetMode(hUnit);
	nClass = MonsterModeReadBaseClass(hUnit);
	nIndex = MonStatsCheckClass(nClass);
	if (MonStatsGetRec(nClass)->SplEndGeneric)
	{
		if (nIndex == 110)
		{
			if (nMode == 8)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
				return TRUE;
			}
		}
		else if (nIndex == 247)
		{
			if (nMode == 14)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
				return TRUE;
			}
		}
		else if (nIndex == 136)
		{
			if (nMode == 10 || nMode == 11)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
				return TRUE;
			}
		}
		else if (nIndex == 230 || nIndex == 231)
		{
			MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
			return TRUE;
		}
		else if (nIndex == 118)
		{
			if (nMode == 2)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
				return TRUE;
			}
		}
		else if (nIndex == 403)
		{
			MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
			return TRUE;
		}
	}
	if (sgabEndToNeutral[nMode])
	{
		UnitSetMode(hUnit, 1);
		MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
		return TRUE;
	}
	return FALSE;
}

void __fastcall MonsterModeEndAttack(GAME *ptGame, UNIT *hUnit)
{
	int nMode;
	int nClass;
	int nIndex;

	nMode = UnitGetMode(hUnit);
	nClass = MonsterModeReadBaseClass(hUnit);
	nIndex = MonStatsCheckClass(nClass);
	if (MonStatsGetRec(nClass)->SplEndGeneric)
	{
		if (nIndex == 110)
		{
			if (nMode == 8)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
				return;
			}
		}
		else if (nIndex == 247)
		{
			if (nMode == 14)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
				return;
			}
		}
		else if (nIndex == 136)
		{
			if (nMode == 10 || nMode == 11)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
				return;
			}
		}
		else if (nIndex == 230 || nIndex == 231)
		{
			MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
			return;
		}
		else if (nIndex == 118)
		{
			if (nMode == 2)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
				return;
			}
		}
		else if (nIndex == 403)
		{
			MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
			return;
		}
	}
	if (sgabEndToNeutral[nMode])
	{
		UnitSetMode(hUnit, 1);
		MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
		return;
	}
	if (StatsGetState(hUnit, STATE_UNINTERRUPTABLE))
	{
		SUnitSetStateEndLinked(hUnit, 0);
		if (SUnitIsDead(hUnit))
			return;
	}
	MonsterModeSetAtTarget(ptGame, hUnit, MONMODE_NEUTRAL);
}

void __fastcall MonsterModeEndSpecialA(GAME *ptGame, UNIT *hUnit)
{
	MonsterModeSetAtTarget(ptGame, hUnit, MONMODE_SKILL1);
	MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
}

void __fastcall MonsterModeEndSpecialB(GAME *ptGame, UNIT *hUnit)
{
	MonsterModeSetAtTarget(ptGame, hUnit, MONMODE_SKILL1);
	MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI, 0, 0);
}

int __fastcall MonsterModeUpdateWait(GAME *ptGame, UNIT *hUnit)
{
	EventRemoveByType(ptGame, hUnit, EVENT_MODEFRAME, 0);
	return 1;
}

static void __fastcall MonsterModeDeathBlast(GAME *ptGame, UNIT *hUnit);
static void __fastcall MonsterModeRiderFalls(GAME *ptGame, UNIT *hUnit);

BOOL __fastcall MonsterModeStartDeath(GAME *ptGame, MONMODECHANGE *ptReq)
{
	DIFFICULTYLEVELSTXT *ptDifficulty;
	DAMAGE tDamage;
	UNIT *hMissile;
	UNIT *hUnit;
	int nX;
	int nY;
	int nLife;
	int nMin;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 0);
	MonsterModeKill(ptGame, hUnit, ptReq->bDirection);
	MonsterModeDropItems(ptGame, ptReq, 0);
	MonsterRegionAddKilled(ptGame->aptMonRegions, hUnit);
	DungeonRoomRingBufferPush(UnitGetPathRoom(hUnit), UnitGetId(hUnit));
	if (!MonStatsReadFlag(UnitGetClass(hUnit), MONSTATS_FLAG_deathDmg))
		return TRUE;
	switch (MonStatsCheckClass(MonsterModeReadBaseClass(hUnit)))
	{
	case 212:
	{
		MONSTERLEVELSTATS tStats;
		int nClass;

		nX = UnitReadX(hUnit);
		nY = UnitReadY(hUnit);
		hMissile = SkillsCreateMissile(ptGame, MISSILE_MONSTERCORPSEEXPLODE, hUnit, 0, 1, 0, 0, nX, nY, 1);
		if (hMissile == NULL)
			return TRUE;
		ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
		if (ptDifficulty == NULL)
			return TRUE;
		nClass = UnitGetClass(hUnit);
		memset(&tStats, 0, sizeof(tStats));
		MonsterTblsCalcLevelStats(nClass, ptGame->fLadder, ptGame->bDifficultyLevel, StatsUnitGetValue(hUnit, STATS_LEVEL, 0), 1, &tStats);
		nLife = UnitCalcPercent(tStats.nMaxHP, ptDifficulty->MonsterCEDamagePercent, 100);
		nMin = UnitCalcPercent(nLife, 60, 100);
		nLife = SeedRollFrom(&hUnit->tSeed, nMin, nLife) << 7;
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.nPhysicalDamage = nLife;
		SUnitDmgSplash(ptGame, hMissile, nX, nY, 5, &tDamage, FALSE, FALSE, NULL, 1409);
		break;
	}
	case 441:
		MonsterModeRiderFalls(ptGame, hUnit);
		break;
	default:
		MonsterModeDeathBlast(ptGame, hUnit);
		break;
	}
	return TRUE;
}

void __fastcall MonsterModeKill(GAME *ptGame, UNIT *hUnit, BYTE bDirection)
{
	MONSTATS *ptMonsterStats;
	void *ptPath;

	if (hUnit != NULL && hUnit->ptChatNode)
	{
		ChatNodeFree(ptGame->pMemPool, hUnit->ptChatNode);
		hUnit->ptChatNode = NULL;
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags0 |= 256;
	}
	AiPassLeadership(hUnit);
	ptMonsterStats = MonStatsGetRec(UnitGetClass(hUnit));
	TargetsRemove(ptGame, hUnit);
	if (hUnit)
		hUnit->dwFlags0 &= 0xFFFF7FF3;
	StatsUnitFreeLists(hUnit);
	StatsUnitCommitPendingFlags(hUnit, MonsterRegionUnitIsBoss(ptMonsterStats, hUnit));
	if (StatsUnitTestStateGroupB(hUnit) && hUnit)
		hUnit->dwFlags0 &= ~2;
	ptPath = hUnit->ptPath;
	if (!MonStats2ReadFlag(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_deadCol))
		PathReplaceCollisionMask(hUnit, 1);
	PathSetFacingImmediate(ptPath, bDirection);
	MonsterRemoveEvents(ptGame, hUnit);
}

static void __fastcall MonsterModeDeathBlast(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hOther;
	DAMAGE tDamage;

	for (hOther = (UnitGetPathRoom(hUnit))->ptUnitFirst; hOther; hOther = hOther->ptRoomNext)
	{
		if (UnitGetType(hOther) != UNIT_PLAYER || UnitGetMode(hOther) == 17)
			continue;
		if (UnitGetProximityMetric(hUnit, hOther) > 2)
			continue;
		if (UnitTestLineBlockedIgnoring(hOther, hUnit, 15361))
			continue;
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.nPhysicalDamage = StatsUnitGetValue(hOther, STATS_HITPOINTS, 0) >> 5;
		tDamage.wFlags = 1;
		if (!StatsGetState(hOther, STATE_UNINTERRUPTABLE))
			tDamage.wFlags |= 4;
		SUnitDmgResist(ptGame, hUnit, hOther, &tDamage);
		SUnitDmgApply(ptGame, hUnit, hOther, 1, &tDamage);
		SUnitDmgReact(ptGame, hUnit, hOther, &tDamage);
	}
}

static void __fastcall MonsterModeRiderFalls(GAME *ptGame, UNIT *hUnit)
{
	MONSTATS *ptStats;
	COLPOINT tPoint;
	UNIT *hOwner;
	BOOL fFound;

	hOwner = SUnitGetOwner(ptGame, hUnit);
	if (hOwner == NULL)
		return;
	ptStats = MonStatsGetRec(UnitGetClass(hOwner));
	if (ptStats == NULL)
		return;
	tPoint.nX = UnitReadX(hOwner);
	tPoint.nY = UnitReadY(hOwner);
	fFound = CollisnFindSpawnPointNear(UnitGetPathRoom(hOwner), &tPoint, UnitGetSizeX(hOwner), 15361, 0) != NULL;
	if (!StatsUnitGetAlignment(hUnit) && fFound && AiUseSkillInMode(ptGame, hOwner, ptStats->Skmode[0], ptStats->Skill[0], NULL, tPoint.nX, tPoint.nY))
	{
		EventRemoveByType(ptGame, hOwner, EVENT_RUN_AI, 0);
		return;
	}
	SUnitDmgKill(ptGame, hOwner, NULL, 1);
}

void __fastcall MonsterModeEndDeath(GAME *ptGame, UNIT *hUnit)
{
	MONSTATS *ptStats;
	UNIT *hOwner;

	if (hUnit == NULL)
		return;
	SUnitSetMode(ptGame, hUnit, 12);
	SUnitEventRun(ptGame, 13, hUnit, NULL, NULL);
	ptStats = MonStatsGetRec(UnitGetClass(hUnit));
	if (ptStats == NULL)
		return;
	switch (ptStats->SplEndDeath)
	{
	case 1:
		if (ptStats->minion[0] >= 0 && ptStats->minion[0] <= sgptDataTables->nMonsterStats)
		{
			MonsterChangeClass(ptGame, hUnit, ptStats->minion[0], 1);
			MonsterRestartAi(ptGame, hUnit);
		}
		break;
	case 2:
		hOwner = SUnitGetOwner(ptGame, hUnit);
		if (hOwner)
			SUnitDmgKill(ptGame, hOwner, NULL, 1);
		break;
	}
}

int __fastcall MonsterModeUpdateDeath(GAME *ptGame, UNIT *hUnit)
{
	if (!MonsterUtilTestModeMove(hUnit, MONMODE_DEATH))
	{
		SUnitSetMode(ptGame, hUnit, 12);
		return 1;
	}
	SUnitStepAnim(ptGame, hUnit);
	UnitStepAnimState(hUnit);
	if (UnitTestAnimComplete(hUnit))
		SUnitSetMode(ptGame, hUnit, 12);
	return 1;
}

BOOL __fastcall MonsterModeStartDead(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	if (UnitGetMode(hUnit))
		MonsterModeKill(ptGame, hUnit, ptReq->bDirection);
	SUnitSetMode(ptGame, hUnit, 12);
	EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC, 0);
	EventRemoveByType(ptGame, hUnit, EVENT_AURA, 0);
	return TRUE;
}

BOOL __fastcall MonsterModeStartNeutral(GAME *ptGame, MONMODECHANGE *ptReq)
{
	MONSTERDATA *ptMonster;
	MONSTATS *ptStats;
	UNIT *hUnit;
	int nDelay;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 1);
	if (EventGetFirstFrame(ptGame, hUnit, EVENT_RUN_AI) > ptGame->nFrame)
		return TRUE;
	if (StatsGetState(hUnit, 21))
	{
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 45, 0, 0);
		return TRUE;
	}
	ptMonster = UnitReadMonsterData(hUnit);
	ptStats = ptMonster != NULL ? ptMonster->ptMonStats : NULL;
	if (ptStats == NULL)
		return TRUE;
	if (!GameHasLadderRules(ptGame))
		nDelay = ptStats->aidel[0];
	else
		nDelay = ptStats->aidel[ptGame->bDifficultyLevel];
	if (nDelay <= 0)
		nDelay = 15;
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + nDelay, 0, 0);
	return TRUE;
}

BOOL __fastcall MonsterModeStartSkillThree(GAME *ptGame, MONMODECHANGE *ptReq)
{
	SUnitSetMode(ptGame, ptReq->hUnit, 10);
	return TRUE;
}

int __fastcall MonsterModeUpdateSkillThree(GAME *ptGame, UNIT *hUnit)
{
	SUnitStepAnim(ptGame, hUnit);
	UnitStepAnimState(hUnit);
	if (UnitTestAnimComplete(hUnit))
		SUnitSetMode(ptGame, hUnit, 11);
	return 1;
}

BOOL __fastcall MonsterModeStartSkillFour(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 11);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 15, 0, 0);
	return TRUE;
}

BOOL __fastcall MonsterModeStartWalk(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	BOOL bPath;

	hUnit = ptReq->hUnit;
	bPath = PathGetStepCount(hUnit->ptPath);
	if (!bPath)
		return bPath;
	SUnitSetMode(ptGame, hUnit, 2);
	return TRUE;
}

int __fastcall MonsterModeUpdateWalk(GAME *ptGame, UNIT *hUnit)
{
	if (StatsGetState(hUnit, 13))
		SkillsBlazeStep(ptGame, hUnit);
	if (StatsGetState(hUnit, 22))
		SkillsSpiderLayWalk(ptGame, hUnit);
	if (SUnitStepAnim(ptGame, hUnit) == 2)
	{
		MonsterModeEndAttack(ptGame, hUnit);
		return 2;
	}
	return 1;
}

BOOL __fastcall MonsterModeStartRun(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	BOOL bPath;

	hUnit = ptReq->hUnit;
	bPath = PathGetStepCount(hUnit->ptPath);
	if (!bPath)
		return bPath;
	SUnitSetMode(ptGame, hUnit, 15);
	return TRUE;
}

int __fastcall MonsterModeUpdateRun(GAME *ptGame, UNIT *hUnit)
{
	if (SUnitStepAnim(ptGame, hUnit) == 2)
	{
		MonsterModeEndAttack(ptGame, hUnit);
		return 2;
	}
	return 1;
}

BOOL __fastcall MonsterModeStartGetHit(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	if (!UnitGetMode(hUnit) || UnitGetMode(hUnit) == 12)
		return TRUE;
	if (!MonStats2ReadHasMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mGH))
		return FALSE;
	SUnitSetMode(ptGame, hUnit, 3);
	return TRUE;
}

BOOL __fastcall MonsterModeStartAttack(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	void *ptPath;

	hUnit = ptReq->hUnit;
	if (MonsterModeMoves(hUnit, ptReq->eMode))
	{
		ptPath = hUnit->ptPath;
		if (!PathGetStepCount(ptPath))
		{
			if (MonStatsCheckClass(MonsterGetClassBase(hUnit)) == 110)
			{
				PathCompute(ptPath, hUnit, 0);
				SUnitSetMode(ptGame, hUnit, ptReq->eMode);
				return TRUE;
			}
			return FALSE;
		}
		PathCompute(ptPath, hUnit, 0);
	}
	SUnitSetMode(ptGame, hUnit, ptReq->eMode);
	if (UnitGetSkillThirdCached(hUnit))
		SkillsStart(ptGame, hUnit);
	return TRUE;
}

int __fastcall MonsterModeUpdateAttack(GAME *ptGame, UNIT *hUnit)
{
	void *hSkill;
	DWORD dwSkillFlags;
	DWORD dwMoves;
	UNIT *hTarget;

	hSkill = UnitGetSkillThirdCached(hUnit);
	if (hSkill)
	{
		dwSkillFlags = SkillsGetNodeFlags(hSkill);
		if (dwSkillFlags & 1)
		{
			SUnitUpdateTarget(ptGame, hUnit);
			if (SUnitStepAnim(ptGame, hUnit) == 2)
			{
				SkillsSetNodeFlags(hSkill, dwSkillFlags | 2);
				SkillsUse(ptGame, hUnit);
				if (MonsterModeTestActionFrame(hUnit))
					SkillsUse(ptGame, hUnit);
				UnitStepAnimState(hUnit);
				return 1;
			}
		}
		SkillsUse(ptGame, hUnit);
		UnitStepAnimState(hUnit);
		return 1;
	}
	dwMoves = MonsterModeMoves(hUnit, UnitGetMode(hUnit));
	if (dwMoves)
	{
		SUnitStepAnim(ptGame, hUnit);
		UnitStepAnimState(hUnit);
		if (UnitTestAnimComplete(hUnit))
			return 2;
		if (!MonsterModeTestActionFrame(hUnit))
			return 1;
	}
	if (!MonsterModeUseSkill(ptGame, hUnit, dwMoves))
	{
		MonsterEvalAttack(hUnit, ptGame);
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
			SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	}
	return 1;
}

BOOL __fastcall MonsterModeStartBlock(GAME *ptGame, MONMODECHANGE *ptReq)
{
	SUnitSetMode(ptGame, ptReq->hUnit, 6);
	return TRUE;
}

BOOL __fastcall MonsterModeStartKnockback(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	void *ptPath;

	hUnit = ptReq->hUnit;
	if (!MonStats2ReadHasMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mGH))
		return FALSE;
	if (!MonStats2ReadHasMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mKB))
		return FALSE;
	if (!UnitGetMode(hUnit))
		return TRUE;
	ptPath = hUnit->ptPath;
	PathSetType(ptPath, 8);
	if (MonStatsCheckClass(MonsterGetClassBase(hUnit)) != 78)
		PathSetSquareCountdown(ptPath, 5);
	else
		PathSetSquareCountdown(ptPath, 10);
	PathCompute(ptPath, hUnit, 0);
	SUnitSetMode(ptGame, hUnit, 13);
	return TRUE;
}

void __fastcall MonsterModeEndKnockback(GAME *ptGame, UNIT *hUnit)
{
	MONMODECHANGE tReq;
	DWORD nFrame;

	PathRestoreType(hUnit->ptPath);
	if (!MonStats2ReadHasMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mGH))
	{
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1, 0, 0);
		return;
	}
	if (MonStatsCheckClass(MonsterGetClassBase(hUnit)) != 78)
	{
		MonsterModeInit(hUnit, MONMODE_GET_HIT, &tReq);
		hUnit->dwHitClass = 160;
		MonsterModeSet(ptGame, &tReq, TRUE);
		return;
	}
	if (StatsGetState(hUnit, 21))
		nFrame = ptGame->nFrame + 45;
	else
		nFrame = ptGame->nFrame + 15;
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, nFrame, 0, 0);
}

int __fastcall MonsterModeUpdateKnockback(GAME *ptGame, UNIT *hUnit)
{
	SUnitStepAnim(ptGame, hUnit);
	UnitStepAnimState(hUnit);
	if (UnitTestAnimComplete(hUnit))
	{
		MonsterModeEndKnockback(ptGame, hUnit);
		return 2;
	}
	return 1;
}

BOOL __fastcall MonsterModeStartSequence(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 14);
	UnitClearFlag0(hUnit, UNITFLAG0_SKILLDONE);
	return SkillsStart(ptGame, hUnit);
}

int __fastcall MonsterModeUpdateSequence(GAME *ptGame, UNIT *hUnit)
{
	void *hSkill;
	DWORD dwSkillFlags;
	BOOL bEnd;
	int nKind;

	if (UnitTestAnimComplete(hUnit))
	{
		MonsterModeEndAttack(ptGame, hUnit);
		return 2;
	}
	hSkill = UnitGetSkillThirdCached(hUnit);
	dwSkillFlags = SkillsGetNodeFlags(hSkill);
	bEnd = TRUE;
	if (dwSkillFlags & 1)
	{
		SUnitUpdateTarget(ptGame, hUnit);
		if (SUnitStepAnim(ptGame, hUnit) == 2)
		{
			SkillsSetNodeFlags(hSkill, dwSkillFlags | 2);
			SkillsUse(ptGame, hUnit);
			bEnd = FALSE;
		}
	}
	nKind = hUnit->bAnimEvent;
	if (nKind == 4 || (bEnd && !(UnitReadFlag0(hUnit, UNITFLAG0_SKILLDONE)) && (nKind == 1 || nKind == 2)))
		SkillsUse(ptGame, hUnit);
	UnitStepAnimState(hUnit);
	return 1;
}

static void __fastcall MonsterModeEndSkillThree(GAME *ptGame, UNIT *hUnit)
{
}

static const MONMODEENTRY sgatMonModeTable[NUM_MONSTERMODES + 5] =
{
	{ MonsterModeStartDeath, MonsterModeUpdateDeath, MonsterModeEndDeath, TRUE },
	{ MonsterModeStartNeutral, MonsterModeUpdateWait, NULL, FALSE },
	{ MonsterModeStartWalk, MonsterModeUpdateWalk, NULL, TRUE },
	{ MonsterModeStartGetHit, MonsterModeUpdateWait, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartBlock, MonsterModeUpdateWait, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartSkillThree, MonsterModeUpdateSkillThree, MonsterModeEndSkillThree, FALSE },
	{ MonsterModeStartSkillFour, MonsterModeUpdateWait, NULL, FALSE },
	{ MonsterModeStartDead, MonsterModeUpdateWait, NULL, FALSE },
	{ MonsterModeStartKnockback, MonsterModeUpdateKnockback, MonsterModeEndKnockback, TRUE },
	{ MonsterModeStartSequence, MonsterModeUpdateSequence, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartRun, MonsterModeUpdateRun, NULL, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndSpecialA, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndSpecialB, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
};

const MONMODEENTRY * __fastcall MonsterModeGetEntry(UNIT *hUnit, int eMode)
{
	MONSTATS *ptMonsterStats;
	int nClass;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return NULL;
	nClass = UnitGetClass(hUnit);
	ptMonsterStats = MonStatsGetRec(nClass);
	if (ptMonsterStats == NULL)
		return NULL;
	if (eMode < 0 || eMode >= NUM_MONSTERMODES)
	{
		ErrorManagerLog("Invalid monster mode.  Class:%d  Mode:%d", nClass, eMode);
		return NULL;
	}
	if (ptMonsterStats->SplGetModeChart)
	{
		switch (nClass)
		{
		case 403:
			if (eMode == MONMODE_ATTACK1)
				return &sgatMonModeTable[18];
			if (eMode == MONMODE_ATTACK2)
				return &sgatMonModeTable[18];
			if (eMode == MONMODE_SKILL2)
				return &sgatMonModeTable[19];
			if (eMode == MONMODE_SKILL1)
				return &sgatMonModeTable[19];
			break;
		case 243:
		case 333:
			if (eMode == MONMODE_SKILL4)
				return &sgatMonModeTable[16];
			if (eMode == MONMODE_SKILL3)
				return &sgatMonModeTable[17];
			break;
		case 417:
		case 418:
			if (eMode == MONMODE_SKILL4)
				return &sgatMonModeTable[20];
			break;
		case 543:
			if (eMode == MONMODE_SKILL3)
				return &sgatMonModeTable[7];
			break;
		case 544:
			if (eMode == MONMODE_SKILL3)
				return &sgatMonModeTable[7];
			break;
		case 570:
			if (eMode == MONMODE_SKILL3)
				return &sgatMonModeTable[7];
			break;
		}
	}
	return &sgatMonModeTable[eMode];
}

__inline BOOL MonsterModeGoNeutral(GAME *ptGame, UNIT *hUnit, int eMode)
{
	MONMODECHANGE tReq;

	UnitSetSkillThirdCached(hUnit, 0);
	if (eMode && eMode != MONMODE_DEAD && SUnitIsDead(hUnit))
		return TRUE;
	memset(&tReq, 0, sizeof(tReq));
	tReq.hUnit = hUnit;
	tReq.eMode = 1;
	MonsterModeStartNeutral(ptGame, &tReq);
	return FALSE;
}

void __fastcall MonsterModeUpdate(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	const MONMODEENTRY *cptModeEntry;
	int eMode;

	eMode = UnitGetMode(hUnit);
	cptModeEntry = MonsterModeGetEntry(hUnit, eMode);
	if (cptModeEntry == NULL)
	{
		MonsterModeGoNeutral(ptGame, hUnit, eMode);
		return;
	}
	if (cptModeEntry->pfnDo == NULL)
	{
		MonsterModeGoNeutral(ptGame, hUnit, eMode);
		return;
	}
	cptModeEntry->pfnDo(ptGame, hUnit);
}

void __fastcall MonsterModeEnd(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	const MONMODEENTRY *cptModeEntry;
	int eMode;

	eMode = UnitGetMode(hUnit);
	cptModeEntry = MonsterModeGetEntry(hUnit, eMode);
	if (cptModeEntry == NULL)
	{
		MonsterModeGoNeutral(ptGame, hUnit, eMode);
		return;
	}
	if (cptModeEntry->pfnEnd == NULL)
	{
		MonsterModeGoNeutral(ptGame, hUnit, eMode);
		return;
	}
	cptModeEntry->pfnEnd(ptGame, hUnit);
}

static __inline void MonsterModeCountPath(DWORD dwPathType, DWORD dwVelocity, BYTE bDistMax, GAME *ptGame, UNIT *hMonster, MONMODEDATA *ptModeData)
{
	void *ptPathNow;
	int nIndex;
	int nStat;

	if (ptModeData->dwPathTypeNext)
		dwPathType = ptModeData->dwPathTypeNext;
	if (ptModeData->nVelocityNext)
		dwVelocity = ptModeData->nVelocityNext;
	if (ptModeData->bDistMaxNext)
		bDistMax = ptModeData->bDistMaxNext;
	ptModeData->dwPathTypeNext = 0;
	ptModeData->nVelocityNext = 0;
	ptModeData->bDistMaxNext = 0;
	ptPathNow = hMonster->ptPath;
	nStat = -1;
	if (dwPathType == 100)
	{
		dwVelocity = 0;
		nIndex = 0;
	}
	else
	{
		if (!bDistMax)
			bDistMax = 5;
		if (dwPathType == 101)
			dwPathType = 13;
		nIndex = MonsterModeSetPath(hMonster, dwPathType, ptModeData, bDistMax);
		if (nIndex != 1 && PathGetTarget(ptPathNow))
			nStat = 10;
	}
	ptModeData->nPathStat = nStat;
	ptModeData->nVelocity = dwVelocity;
	ptGame->adwStats[nIndex]++;
	if (nIndex)
		ptGame->adwStats[17]++;
}

static __inline void MonsterModeApplyVelocity(MONMODEDATA *ptModeData, UNIT *hMonster)
{
	DWORD dwVelocity;
	void *hStatList;

	dwVelocity = ptModeData->nVelocity;
	if (!dwVelocity)
		return;
	hStatList = StatsFindListByMask(hMonster, 16384);
	if (hStatList == NULL)
	{
		hStatList = StatsAllocList(UnitReadMemPool(hMonster), 16388, 0, 1, UnitGetId(hMonster));
		if (hStatList == NULL)
			return;
		StatsUnitLinkList(hMonster, hStatList, TRUE);
	}
	StatsListSetValueA(hStatList, STATS_VELOCITYPERCENT, dwVelocity, 0);
#line 269
	UnitUpdateAnimRate(hMonster, D2_THIS_FILE, __LINE__);
}

static __inline void MonsterModeNotePrev(int nAnimMode, UNIT *hMonster)
{
	int nRecordMode;

	nRecordMode = MonsterGetPrevMode(hMonster);
	if (nRecordMode >= 16)
		nAnimMode = nRecordMode - 16;
	else if (nRecordMode == 13 && nAnimMode == 3)
		nAnimMode = nRecordMode;
	MonsterSetPrevMode(hMonster, nAnimMode);
}

BOOL __stdcall MonsterModeSet(GAME *ptGame, MONMODECHANGE *ptReq, BOOL bArg)
{
	UNIT *hMonster;
	int eMode;
	void *ptPath;
	MONMODEDATA *ptModeData;
	int nAnimMode;
	const MONMODEENTRY *cptModeEntry;
	BOOL bStarted;
	int nNewMode;

	hMonster = ptReq->hUnit;
	if (UnitGetType(hMonster) != UNIT_MONSTER)
		return FALSE;
	ptPath = hMonster->ptPath;
	eMode = ptReq->eMode;
#line 1867
	D2ASSERT(! StatsGetState (hMonster, UNIT_STATE_UNINTERRUPTABLE));
	if (StatsGetState(hMonster, STATE_UNINTERRUPTABLE))
	{
		SUnitSetStateEndLinked(hMonster, 0);
		if (SUnitIsDead(hMonster))
			return TRUE;
	}
	if (!SUnitIsDead(hMonster))
		PathSetCollisionByType(hMonster);
	nAnimMode = UnitGetMode(hMonster);
	if (nAnimMode != 1)
		MonsterModeNotePrev(nAnimMode, hMonster);
	ptModeData = NULL;
	if (eMode != MONMODE_GET_HIT)
	{
		if (ptReq->hTarget)
			PathSetTarget(ptPath, ptReq->hTarget);
		else
			PathSetTargetCoord(ptPath, ptReq->nX, ptReq->nY);
		PathSetRecalcBudget(ptPath, 20);
		ptModeData = MonsterReadModeData(hMonster);
		MonsterModeCountPath(ptReq->bPathType, ptReq->nVelocity, ptReq->bDistMax, ptGame, hMonster, ptModeData);
		MonsterEvalSetDamage(hMonster, eMode);
		MonsterUniqueOnMode(ptGame, hMonster);
	}
	cptModeEntry = MonsterModeGetEntry(hMonster, eMode);
	if (cptModeEntry == NULL)
	{
		MonsterModeGoNeutral(ptGame, hMonster, eMode);
		return FALSE;
	}
	if (cptModeEntry->pfnStart == NULL)
	{
		MonsterModeGoNeutral(ptGame, hMonster, eMode);
		return FALSE;
	}
	bStarted = cptModeEntry->pfnStart(ptGame, ptReq);
	if (!bStarted)
	{
		UnitSetSkillThirdCached(hMonster, 0);
		if (eMode && eMode != MONMODE_DEAD && SUnitIsDead(hMonster))
			return TRUE;
		MonsterModeStartNeutral(ptGame, ptReq);
	}
	hMonster->dwFlags0 |= 524288;
	SUnitResetAnim(hMonster);
	if (ptModeData)
		MonsterModeApplyVelocity(ptModeData, hMonster);
	MonsterUniqueOnStart(ptGame, hMonster);
	nNewMode = UnitGetMode(hMonster);
	if (bArg && eMode == nNewMode)
		UnitSetSkillThirdCached(hMonster, 0);
	SUnitClearModeEvents(ptGame, hMonster);
	cptModeEntry = MonsterModeGetEntry(hMonster, nNewMode);
	if (cptModeEntry == NULL)
	{
		MonsterModeGoNeutral(ptGame, hMonster, eMode);
		return FALSE;
	}
	if (cptModeEntry->fFrameEvents)
	{
		if (MonsterModeMoves(hMonster, nNewMode))
			SUnitSetStandingEvent(ptGame, hMonster);
		else
			SUnitScheduleModeEvents(ptGame, hMonster);
	}
	if (!(nNewMode == 3))
		return bStarted;
	PathSetType(ptPath, 0);
	PathSetDistMax(ptPath, 0);

	return bStarted;
}

int __fastcall MonsterModeSetPath(UNIT *hUnit, int nPathType, MONMODEDATA *ptModeData, BYTE bDistMax)
{
	void *ptPath;
	DWORD dwPath;
	DWORD dwTargetX;
	DWORD dwTargetY;

	ptPath = hUnit->ptPath;
	PathSetDistMax(ptPath, bDistMax);
	dwPath = (DWORD)PathGetTarget(ptPath);
	dwTargetX = PathGetTargetX(ptPath);
	dwTargetY = PathGetTargetY(ptPath);
	if (dwPath != ptModeData->dwTargetUnit || dwTargetX != ptModeData->dwTargetX || dwTargetY != ptModeData->dwTargetY)
	{
		ptModeData->dwTargetUnit = dwPath;
		ptModeData->dwTargetX = dwTargetX;
		ptModeData->dwTargetY = dwTargetY;
		ptModeData->field_00 = 0;
		ptModeData->field_01 = 0;
	}
	PathSetType(ptPath, nPathType);
	PathCompute(ptPath, hUnit, 0);
	if (PathGetStepCount(ptPath))
	{
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags0 |= 1;
		ptModeData->field_00 = 0;
		ptModeData->field_01 = 0;
		return nPathType;
	}
	switch (nPathType)
	{
	case 2:
	case 7:
	case 9:
	case 13:
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags0 |= 1;
		PathSetType(ptPath, 15);
		PathCompute(ptPath, hUnit, 0);
		return 15;
	}
	return nPathType;
}

void __stdcall MonsterModeInit(UNIT *hUnit, int eMode  , MONMODECHANGE *ptReq)
{
	DWORD bPathType;

#line 1968
	D2ASSERT(eMode < NUM_MONSTERMODES);
	UnitSetSkillThirdCached(hUnit, 0);
	memset(ptReq, 0, sizeof(*ptReq));
	ptReq->eMode = eMode;
	ptReq->hUnit = hUnit;
	bPathType = 100;
	if (MonsterModeMoves(hUnit, eMode))
		bPathType = 101;
	ptReq->bPathType = bPathType;
}
void __fastcall MonsterModeEventStateEnd(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	StatsUnitExpireLists(hUnit, ptGame->nFrame);
}

static void __fastcall MonsterModeEventChat(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	void *ptChatNode;
	DWORD dwFrame;

	if (hUnit == NULL)
		return;
	ptChatNode = hUnit->ptChatNode;
	if (ptChatNode == NULL)
		return;
	dwFrame = ChatNodeGetEndFrame(ptChatNode);
	if (dwFrame <= (DWORD)ptGame->nFrame)
	{
		ChatNodeFree(ptGame->pMemPool, ptChatNode);
		hUnit->ptChatNode = NULL;
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags0 |= 256;
		return;
	}
	EventAdd(ptGame, hUnit, EVENT_CHAT, dwFrame, 0, 0);
}

void __fastcall MonsterModeEventClearTarget(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2)
{
	MonsterAIClearTargetCmd(hUnit);
}

typedef void (__fastcall *PFNMONEVENT)(GAME *ptGame, UNIT *hUnit, DWORD dwArg1, DWORD dwArg2);

static const PFNMONEVENT scpfnProcessFunctions[15] =
{
	MonsterModeUpdate, MonsterModeEnd, AiThinkProcess, MonsterModeRegen, NULL,
	SkillsActiveStates, MonsterModeEventChat, MonsterUniqueOnEvent, SkillsEventPeriodic, SkillsEventAura,
	MonsterModeEventClearTarget, NULL, MonsterModeEventStateEnd, NULL, NULL,
};
extern const int gnMonsterModeEventFunctions = sizeof(scpfnProcessFunctions) / sizeof(scpfnProcessFunctions[0]);

void __fastcall MonsterModeProcessEvent(GAME *ptGame, UNIT *hUnit, int eEvent, DWORD dwArg1, DWORD dwArg2)
{
	PFNMONEVENT pfnEvent;

	if (eEvent < 0 || eEvent >= 15)
		return;
	switch (eEvent)
	{
	case 3:
	case 4:
	case 5:
	case 8:
	case 12:
		break;
	default:
		if (StatsGetState(hUnit, 1) && !SUnitIsDead(hUnit))
			return;
	}
	pfnEvent = scpfnProcessFunctions[eEvent];
	if (pfnEvent)
		pfnEvent(ptGame, hUnit, dwArg1, dwArg2);
}

void __fastcall MonsterModeFindItemDrop(GAME *ptGame, UNIT *hCorpse, UNIT *hUnit, int nQuality)
{
	MONMODECHANGE tReq;

	tReq.hUnit = hCorpse;
	tReq.hTarget = hUnit;
	MonsterModeDropTreasureClass(ptGame, hCorpse, TRUE, &tReq);
}
