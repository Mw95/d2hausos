#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterMode.cpp"
#include <stddef.h>
#include "../D2game.h"
#include "../AI/AiThink.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../INVENTORY/InvMode.h"
#include "Monster.h"
#include "MonsterAI.h"
#include "MonsterEval.h"
#include "MonsterMsg.h"
#include "MonsterUnique.h"
#include "MonsterMode.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlrModes.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a2q2.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitMsg.h"
#include "../UNIT/sunitproxy.h"
#include "../UNIT/SUNITNPC.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiTatics.h"
#include "../GUILDS/Guilds.h"
#include "../SKILLS/SkillMonst.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillItem.h"
#include "../SKILLS/SkillSor.h"
#include "FogImports.h"
#include "UnitStat.h"
#define UNIT_MONSTER			1
#define NUM_MONSTERMODES		16
#define NUM_DIFFICULTY_LEVELS	3
#define MMODE_DEATH				0
#define MMODE_ATTACK2			5
#define MONSTERCLASS_IRONGOLEM	291
#define MONSTERCLASS_UNDEADHORROR3	312
#define UNIT_STATE_UNINTERRUPTABLE	54
#define EVENT_RUN_AI			2
#define StatsGetState(hUnit, nState) \
	D2CommonStatsGetStateRaw((DWORD)(hUnit), (DWORD)(nState))
#define MonsterUtilTestModeMove(hUnit, eMode) \
	D2CommonMonsterUtilTestModeMove(ptGame, hUnit, eMode)
#define UnitGetClass(hUnit)		((hUnit)->dwClassId)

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
 	DWORD		dwColumn;
};
typedef struct MONMODECHART MONMODECHART;

typedef void (__fastcall *PFNGAMEUNIT)(GAME *ptGame, UNIT *hUnit);

static const MONMODECHART sgatMonModeChart[NUM_MONSTERMODES] =
{
	{ FALSE, TRUE, 0 },
	{ FALSE, TRUE, 0 },
	{ TRUE, FALSE, 0 },
	{ FALSE, TRUE, 0 },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, A1Move) },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, A2Move) },
	{ FALSE, TRUE, 0 },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, bCMove) },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, S1Move) },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, S2Move) },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, S3Move) },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, S4Move) },
	{ FALSE, TRUE, 0 },
	{ TRUE, FALSE, 0 },
	{ TRUE, FALSE, 0 },
	{ TRUE, FALSE, 0 },
};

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

#line 94
static BYTE sgabEndToNeutral[NUM_MONSTERMODES] =
{
	0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
};

static BOOL sgbMonModesOff;

void __fastcall MonsterModeCriticalHit(UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage)
{
	if (hUnit->eType != UNIT_MONSTER)
		return;
	if ((int)D2CommonSeedRand(&hUnit->tSeed, 100) >= 5)
		return;
	ptDamage->nPhysicalDamage <<= 1;
	ptDamage->nFireDamage <<= 1;
	ptDamage->nLightningDamage <<= 1;
	ptDamage->nMagicDamage <<= 1;
	ptDamage->nColdDamage <<= 1;
	ptDamage->nPoisonDamage <<= 1;
	if (hTarget && !SUnitDmgSetFlag(ptDamage, 16))
		D2CommonUnitAddAnimOverlay(hTarget, UNIT_STATE_UNINTERRUPTABLE, 0);
}

void __fastcall MonsterModeClearOverride(UNIT *hUnit)
{
	MONMODEDATA *ptModeData;

	ptModeData = ((MONSTERDATA *)(hUnit->uTypeData))->ptModeData;
	ptModeData->dwPathTypeNext = 0;
	ptModeData->nVelocityNext = 0;
	ptModeData->bDistMaxNext = 0;
}

#line 127
DWORD __fastcall MonsterModeDataGetVelocity(MONMODEDATA *ptModeData)
{
	return ptModeData->nVelocity;
}

#line 132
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
	int i;

#line 311
	ptModeData = (MONMODEDATA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(MONMODEDATA));
	for (i = 0; i < (int)(sizeof(MONMODEDATA) / sizeof(DWORD)); i++)
		((DWORD *)ptModeData)[i] = 0;
	return ptModeData;
}

void __fastcall MonsterModeFree(GAME *ptGame, MONMODEDATA *ptModeData)
{
#line 319
	D2FREEPOOL(ptGame->pMemPool, ptModeData);
}

void __fastcall ITEMSDropTreasureClassIndex(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, int nTC, DWORD dwQuality, int nLevel, BOOL fAlways, UNIT **ptItems, int *pnItems, int nMaxItems);

int __fastcall MonsterUniqueGetSuperUnique(GAME *ptGame, UNIT *hUnit);

struct SUPERUNIQUETC9
{
 	BYTE		unobserved_00[216];
 	int			anTC[3];
};

static void __fastcall MonsterModeDropTreasureClass(GAME *ptGame, UNIT *hUnit, BOOL fAlways, MONMODECHANGE *ptReq)
{
	GAMEROOM *hRoom;
	MONSTATSTXT *ptMonsterStats;
	struct MONSTERUNIQUE *ptUnique;
	struct SUPERUNIQUETC9 *ptSuper;
	int eLevelId, nDifficulty, nLevel, nSuper, nTC;

#line 740
	D2ASSERT(hUnit);
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
#line 742
	D2ASSERT(hRoom);
	eLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
	D2CommonDrlgGetActNum(0, eLevelId);
	ptMonsterStats = (MONSTATSTXT *)D2CommonMonsterTblsGetStats(hUnit->dwClassId);
#line 746
	D2ASSERT(ptMonsterStats);
	nDifficulty = ptGame->bDifficultyLevel;
	nLevel = ITEMSGetUnitLevel(hUnit, eLevelId);
	ptUnique = ((MONSTERDATA *)(hUnit->uTypeData))->ptUnique;
	if (ptUnique)
	{
		nSuper = MonsterUniqueGetSuperUnique(ptGame, hUnit);
		if (nSuper != 67)
		{
			ptSuper = (struct SUPERUNIQUETC9 *)D2CommonMonsterTblsGetSuperUnique(nSuper);
			if (!ptSuper)
				nTC = ptMonsterStats->TreasureClass[nDifficulty][2];
			else
				nTC = ptSuper->anTC[nDifficulty];
		}
		else if (MonsterUniqueIsChampion(ptUnique))
			nTC = ptMonsterStats->TreasureClass[nDifficulty][1];
		else if (MonsterUniqueIsCounted(ptUnique))
			nTC = ptMonsterStats->TreasureClass[nDifficulty][2];
		else
			nTC = ptMonsterStats->TreasureClass[nDifficulty][0];
	}
	else
		nTC = ptMonsterStats->TreasureClass[nDifficulty][0];
	ITEMSDropTreasureClassIndex(ptGame, hUnit, ptReq->hTarget, nTC, 0, nLevel, fAlways, NULL, NULL, 0);
}

void __fastcall MonsterModeDropItems(GAME *ptGame, MONMODECHANGE *ptReq, DWORD dwUnused)
{
	UNIT *hUnit;
	GAMEROOM *hRoom;
	MONSTATSTXT *ptMonsterStats;

	hUnit = ptReq->hUnit;
#line 1079
	D2ASSERT(hUnit);
	if (hUnit->dwFlags0 & 131072)
		return;
#line 1090
	D2ASSERTMSG(hUnit->dwClassId != 344, "A bone wall died and didn't have the UNIT_MASK_SPAWNNOITEM bit set!");
	if (D2CommonCollisnTestPoint(D2CommonUnitGetPathRoom(hUnit), D2CommonUnitGetX(hUnit), D2CommonUnitGetY(hUnit), 2049))
		return;
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
#line 1097
	D2ASSERT(hRoom);
	ptMonsterStats = ((MONSTATSTXT *)(D2CommonMonsterTblsGetStats(hUnit->dwClassId)));
#line 1102
	D2ASSERT(ptMonsterStats);
	MonsterModeDropTreasureClass(ptGame, hUnit, FALSE, ptReq);
}

void __fastcall MonsterModeRegen(GAME *ptGame, UNIT *hUnit)
{
	int nRegen;
	int nLife;
	int nMaxLife;
	DWORD dwState;
	DWORD dwUnitId;
	UNIT *hKiller;
	GAMEROOM *hRoom;
	int anStates[2];
	int i;

	nRegen = D2CommonStatsUnitGetValue(hUnit, 74);
	if (D2CommonStatsUnitTestRegenBaseOnly(hUnit))
		nRegen -= D2CommonStatsUnitGetBaseValue(hUnit, 74);
	if (StatsGetState(hUnit, 52) && nRegen >= 0)
		return;
	EventAdd(ptGame, hUnit, 3, ptGame->nFrame + 1);
	if (!nRegen)
	{
		EventRemoveByType(ptGame, hUnit, 3);
		return;
	}
	nLife = D2CommonStatsUnitGetValue(hUnit, 6);
	nMaxLife = D2CommonStatsUnitCalcMaxHp(hUnit);
	if (nRegen < 0 && nLife < 256)
	{
		hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
		if (!hRoom || D2CommonDungeonRoomIsTown(hRoom))
			return;
	}
	nLife += nRegen;
	if (nLife > nMaxLife)
	{
		EventRemoveByType(ptGame, hUnit, 3);
		nLife = nMaxLife;
	}
	if (nLife < 1)
		nLife = 0;
	D2CommonStatsUnitSetValue(hUnit, 6, nLife);
	if (nLife)
		return;
	if (!hUnit->dwMode || hUnit->dwMode == 12)
		return;
	anStates[0] = 2;
	anStates[1] = 62;
	dwState = 0;
	for (i = 0; i < 2 && !dwState; i++)
		dwState = D2CommonStatsFindListByState(hUnit, anStates[i]);
	UNIT5(hUnit)->dwHitClass = 0;
	hKiller = NULL;
	if (dwState)
	{
		dwUnitId = D2CommonStatsGetListSourceId(dwState);
		hKiller = SUnitFind(ptGame, D2CommonStatsGetListSourceType(dwState), dwUnitId);
	}
	if (StatsGetState(hUnit, UNIT_STATE_UNINTERRUPTABLE))
	{
		D2CommonStatsUnitSetActiveStateBit(hUnit, 92, 1);
		return;
	}
	SUnitDmgKill(ptGame, hUnit, hKiller, 1);
	if (hKiller)
		SkillsItemApplyPassiveMods(ptGame, hKiller, hUnit, 5, NULL, 0, TRUE);
}

static __inline void MonsterModeFireQuills(GAME *ptGame, UNIT *hUnit, int nSkill)
{
	void *ptPath;
	UNIT *hTarget;
	int nTargetX;
	int nTargetY;
	int nStepX;
	int nStepY;
	int nCount;
	MONSTATSTXT *ptMonsterStats;
	D2SEED tSeed;

	ptPath = hUnit->ptPath;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
	{
		nTargetX = (int)D2CommonPathGetTargetXRaw((DWORD)ptPath);
		nTargetY = (int)D2CommonPathGetTargetYRaw((DWORD)ptPath);
	}
	else
	{
		nTargetX = (int)D2CommonUnitGetX(hTarget);
		nTargetY = (int)D2CommonUnitGetY(hTarget);
	}
	nStepX = 5;
	nStepY = 5;
	D2CommonPathSetTarget(ptPath, 0);
	D2CommonSeedInit(&tSeed);
	D2CommonSeedSet(&tSeed, 1397049683);
	tSeed.dwHigh = hUnit->dwId;
	ptMonsterStats = (MONSTATSTXT *)D2CommonMonsterTblsGetStats(hUnit->dwClassId);
	for (nCount = ptMonsterStats->AIParam[2]; nCount > 0; nCount--)
	{
		if (D2CommonSeedNext(&tSeed) & 1)
			nStepX = -nStepX;
		if (D2CommonSeedNext(&tSeed) & 1)
			nStepY = -nStepY;
		D2CommonPathSetTargetCoord(ptPath, nTargetX + nStepX, nTargetY + nStepY);
		SkillsCreateMissile(ptGame, nSkill, hUnit, 1, 0, 0, 0, 0, 0);
	}
	D2CommonPathSetTarget(ptPath, hTarget);
}

void __fastcall MonsterModeUseSkill(GAME *ptGame, UNIT *hUnit, int nSkillArg)
{
	int nSkill;
	int nLevel;
	MONDIFFICULTYTXT *ptDifficulty;

	if (!hUnit)
		return;
	nSkill = (int)D2CommonMonsterRegionGetMissileField(hUnit, nSkillArg);
	if (nSkill == 65535)
		return;
	ptDifficulty = (MONDIFFICULTYTXT *)D2CommonDataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	nLevel = ptDifficulty->MonsterSkillBonus + 1;
	if (hUnit->dwFlags0 & 512)
		nLevel = D2CommonStatsUnitGetValue(hUnit, 12);
	if (!SkillsCreateMissile(ptGame, nSkill, hUnit, nLevel, 0, 0, 0, 0, 1))
		return;
	if (D2CommonMonsterUnitGetTypeLocalIndex(hUnit) != 63)
		return;
	MonsterModeFireQuills(ptGame, hUnit, nSkill);
}

static void MonsterModeSetAtTarget(GAME *ptGame, UNIT *hUnit, int eMode)
{
	MONMODECHANGE tReq;

	MonsterModeInit(hUnit, eMode, &tReq);
	tReq.hTarget = SUnitGetTarget(ptGame, hUnit);
	MonsterModeSet(ptGame, &tReq, TRUE);
}

void __fastcall MonsterModeEndAttack(GAME *ptGame, UNIT *hUnit)
{
	int nMode;
	int nIndex;

	nMode = hUnit->dwMode;
	nIndex = (int)D2CommonMonsterUnitGetTypeLocalIndex(hUnit);
	if (((MONSTATSTXT *)(D2CommonMonsterTblsGetStats(nIndex)))->SplEndGeneric)
	{
		if (nIndex == 110)
		{
			if (nMode == 8)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
				return;
			}
		}
		else if (nIndex == 247)
		{
			if (nMode == 14)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
				return;
			}
		}
		else if (nIndex == 136)
		{
			if (nMode == 10 || nMode == 11)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
				return;
			}
		}
		else if (nIndex == 230 || nIndex == 231)
		{
			MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
			return;
		}
		else if (nIndex == 118)
		{
			if (nMode == 2)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
				return;
			}
		}
		else if (nIndex == 403)
		{
			MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
			return;
		}
	}
	if (sgabEndToNeutral[nMode])
	{
		D2CommonUnitSetMode(hUnit, 1);
		MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
		return;
	}
	if (StatsGetState(hUnit, UNIT_STATE_UNINTERRUPTABLE))
	{
		SUnitSetStateEndLinked(hUnit, 0);
		if (SUnitIsDead(hUnit))
			return;
	}
	MonsterModeSetAtTarget(ptGame, hUnit, 1);
}

void __fastcall MonsterModeEndSpecialA(GAME *ptGame, UNIT *hUnit)
{
	MonsterModeSetAtTarget(ptGame, hUnit, 8);
	MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
}

void __fastcall MonsterModeEndSpecialB(GAME *ptGame, UNIT *hUnit)
{
	MonsterModeSetAtTarget(ptGame, hUnit, 8);
	MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
}

int __fastcall MonsterModeUpdateWait(GAME *ptGame, UNIT *hUnit)
{
	EventRemoveByType(ptGame, hUnit, 0);
	return 1;
}

BOOL __fastcall MonsterModeStartDeath(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	int nIndex;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 0);
	MonsterModeKill(ptGame, hUnit, ptReq->bDirection);
	MonsterModeDropItems(ptGame, ptReq, 0);
	MonsterRegionAddAligned((DWORD *)&ptGame->pMonRegions, hUnit);
	D2CommonDungeonRoomRingBufferPush(D2CommonUnitGetPathRoom(hUnit), hUnit->dwId);
	if (!((MONSTATSTXT *)(D2CommonMonsterTblsGetStats(hUnit->dwClassId)))->bDeathDamage)
		return TRUE;
	nIndex = (int)D2CommonMonsterUnitGetTypeLocalIndex(hUnit);
	if (nIndex == 212)
	{
		DAMAGE tDamage;
		DWORD dwSource;
		int nX, nY, nLife, nBase, nRand, i;

		nX = (int)D2CommonUnitGetX(hUnit);
		nY = (int)D2CommonUnitGetY(hUnit);
		dwSource = (DWORD)SkillsCreateMissile(ptGame, MISSILE_MONSTERCORPSEEXPLODE, hUnit, 1, 0, 0, nX, nY, 1);
		if (!dwSource)
			return TRUE;
		nLife = D2CommonStatsUnitGetBaseValue(hUnit, 7);
		nBase = nLife * 75 / 100;
		if (nLife - nBase)
			nRand = (int)D2CommonSeedRand(&hUnit->tSeed, nLife - nBase);
		else
			nRand = 0;
		for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
			((DWORD *)&tDamage)[i] = 0;
		tDamage.nPhysicalDamage = (nRand + nBase) >> 3;
		SUnitDmgSplash(ptGame, (UNIT *)dwSource, nX, nY, 4, &tDamage, FALSE, FALSE, NULL, 1409);
		return TRUE;
	}
	if (nIndex == 392)
		MonsterModeDeathBlast(ptGame, hUnit);
	else if (nIndex == 393)
		MonsterModeDeathBlast(ptGame, hUnit);
	else if (nIndex == 441)
	{
		COLPOINT tPoint;
		UNIT *hOwner;
		BOOL fFound;

		hOwner = SUnitGetOwner(ptGame, hUnit);
		if (!hOwner)
			return TRUE;
		tPoint.nX = (int)D2CommonUnitGetX(hOwner);
		tPoint.nY = (int)D2CommonUnitGetY(hOwner);
		fFound = D2CommonCollisnFindSpawnPointNear(D2CommonUnitGetPathRoom(hOwner), &tPoint, D2CommonUnitGetSizeX(hOwner), 15361, 0) != NULL;
		if (D2CommonStatsUnitGetAlignment(hUnit) == 2 && fFound && AiUseSkillInMode(ptGame, hOwner, 8, 292, NULL, tPoint.nX, tPoint.nY))
		{
			EventRemoveByType(ptGame, hOwner, 2);
			return TRUE;
		}
		SUnitDmgKill(ptGame, hOwner, NULL, 1);
	}
	return TRUE;
}

void __fastcall MonsterModeKill(GAME *ptGame, UNIT *hUnit, BYTE bDirection)
{
	MONSTATSTXT *ptMonsterStats;
	void *ptPath;

	if (UNIT5(hUnit)->ptChatNode)
	{
		D2CommonChatNodeFree(ptGame->pMemPool, UNIT5(hUnit)->ptChatNode);
		UNIT5(hUnit)->ptChatNode = NULL;
		D2CommonUnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags0 |= 256;
	}
	AiPassLeadership(hUnit);
	ptMonsterStats = ((MONSTATSTXT *)(D2CommonMonsterTblsGetStats(hUnit->dwClassId)));
	TargetsRemove(ptGame, hUnit);
	hUnit->dwFlags0 &= 0xFFFF7FF3;
	D2CommonStatsUnitFreeLists(hUnit);
	D2CommonStatsUnitCommitPendingFlags(hUnit, D2CommonMonsterRegionUnitIsBossRaw((DWORD)ptMonsterStats, (DWORD)hUnit));
	if (D2CommonStatsUnitTestStateGroupB(hUnit))
		hUnit->dwFlags0 &= ~2;
	ptPath = hUnit->ptPath;
	D2CommonMonsterUnitGetTypeLocalIndex(hUnit);
	if (!ptMonsterStats->bDeadCollision)
		D2CommonPathReplaceCollisionMask(hUnit, 1);
	((void (__stdcall *)(DWORD, BYTE))D2CommonPathSetFacingImmediateRaw)((DWORD)ptPath, bDirection);
	MonsterRemoveEvents(ptGame, hUnit);
}

void __fastcall MonsterModeDeathBlast(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hOther;
	DAMAGE tDamage;
	int i;

	for (hOther = ((GAMEROOM *)D2CommonUnitGetPathRoom(hUnit))->ptUnitFirst; hOther; hOther = hOther->ptRoomNext)
	{
		if (hOther->eType != UNIT_PLAYER || hOther->dwMode == 17)
			continue;
		if (D2CommonUnitGetProximityMetric(hUnit, hOther) > 2)
			continue;
		if (D2CommonUnitTestLineBlockedIgnoring(hOther, hUnit, 15361))
			continue;
		for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
			((DWORD *)&tDamage)[i] = 0;
		tDamage.nPhysicalDamage = D2CommonStatsUnitGetValue(hOther, 6) >> 5;
		tDamage.wFlags = 1;
		if (!StatsGetState(hOther, UNIT_STATE_UNINTERRUPTABLE))
			tDamage.wFlags |= 4;
		SUnitDmgResist(ptGame, hUnit, hOther, &tDamage);
		SUnitDmgApply(ptGame, hUnit, hOther, 1, &tDamage);
		SUnitDmgReact(ptGame, hUnit, hOther, &tDamage);
	}
}

void __fastcall MonsterModeEndDeath(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hOwner;
	int nIndex;

#line 1642
	D2ASSERT(hUnit);
	SUnitSetMode(ptGame, hUnit, 12);
	nIndex = (int)D2CommonMonsterUnitGetTypeLocalIndex(hUnit);
	if (!((MONSTATSTXT *)(D2CommonMonsterTblsGetStats(nIndex)))->SplEndDeath)
		return;
	switch (nIndex)
	{
	case 278:
		MonsterChangeClass(ptGame, hUnit, hUnit->dwClassId - 137, 1);
		MonsterRestartAi(ptGame, hUnit);
		break;
	case 435:
		hOwner = SUnitGetOwner(ptGame, hUnit);
		if (hOwner)
			SUnitDmgKill(ptGame, hOwner, NULL, 1);
		break;
	}
}

#line 55

#line 1661
int __fastcall MonsterModeUpdateDeath(GAME *ptGame, UNIT *hUnit)
{
#line 1680
	D2WARN(MonsterUtilTestModeMove (hUnit, MMODE_DEATH));
	SUnitStepAnim(ptGame, hUnit);
	D2CommonUnitStepAnimState(hUnit);
	if (D2CommonUnitTestAnimComplete(hUnit))
		SUnitSetMode(ptGame, hUnit, 12);
	return 1;
}

BOOL __fastcall MonsterModeStartDead(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	if (hUnit->dwMode)
		MonsterModeKill(ptGame, hUnit, ptReq->bDirection);
	SUnitSetMode(ptGame, hUnit, 12);
	return TRUE;
}

#line 55

#line 1699
BOOL __fastcall MonsterModeStartNeutral(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 1);
	if (StatsGetState(hUnit, 21))
	{
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 45);
		return TRUE;
	}
	if (hUnit->dwFlags0 & 512)
	{
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1);
		return TRUE;
	}
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 15);
	return TRUE;
}

#line 55

#line 1719
BOOL __fastcall MonsterModeStartSkillThree(GAME *ptGame, MONMODECHANGE *ptReq)
{
	SUnitSetMode(ptGame, ptReq->hUnit, 10);
	return TRUE;
}

int __fastcall MonsterModeUpdateSkillThree(GAME *ptGame, UNIT *hUnit)
{
	SUnitStepAnim(ptGame, hUnit);
	D2CommonUnitStepAnimState(hUnit);
	if (D2CommonUnitTestAnimComplete(hUnit))
		SUnitSetMode(ptGame, hUnit, 11);
	return 1;
}

#line 1738
BOOL __fastcall MonsterModeStartSkillFour(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 11);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 15);
	return TRUE;
}

BOOL __fastcall MonsterModeStartWalk(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	BOOL bPath;

	hUnit = ptReq->hUnit;
	bPath = D2CommonPathGetStepCount(hUnit->ptPath);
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
	bPath = D2CommonPathGetStepCount(hUnit->ptPath);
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
	if (!hUnit->dwMode || hUnit->dwMode == 12)
		return TRUE;
	if (!((MONSTATSTXT *)(D2CommonMonsterTblsGetStats(hUnit->dwClassId)))->bModeGH)
		return FALSE;
	SUnitSetMode(ptGame, hUnit, 3);
	return TRUE;
}

extern DWORD MonsterModeMoves(UNIT *hUnit, int eMode);
__inline DWORD MonsterModeMoves(UNIT *hUnit, int eMode)
{
	const MONMODECHART *ptChart;

	ptChart = &sgatMonModeChart[eMode];
	if (ptChart->bAlways)
		return 1;
	if (ptChart->bNever)
		return 0;
	BYTE *pbStats = (BYTE *)D2CommonMonsterTblsGetStats(hUnit->dwClassId);
	return pbStats[ptChart->dwColumn];
}

BOOL __fastcall MonsterModeStartAttack(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	void *ptPath;

	hUnit = ptReq->hUnit;
	if (MonsterModeMoves(hUnit, ptReq->eMode))
	{
		ptPath = hUnit->ptPath;
		if (!D2CommonPathGetStepCount(ptPath))
		{
			if (D2CommonMonsterUnitGetTypeLocalIndex(hUnit) == 110)
			{
				D2CommonPathCompute(ptPath, hUnit, 0);
				SUnitSetMode(ptGame, hUnit, ptReq->eMode);
				return TRUE;
			}
			return FALSE;
		}
		D2CommonPathCompute(ptPath, hUnit, 0);
	}
	SUnitSetMode(ptGame, hUnit, ptReq->eMode);
	if (D2CommonUnitGetSkillThirdCached(hUnit))
	{
		SkillsStart(ptGame, hUnit);
		return TRUE;
	}
	MonsterEvalAttack(hUnit, ptGame);
	return TRUE;
}

#line 55

#line 1856
int __fastcall MonsterModeUpdateAttack(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwSkill;
	DWORD dwSkillFlags;
	DWORD dwMoves;
	UNIT *hTarget;
	BOOL fEvent;
	BOOL fUse;

	dwSkill = D2CommonUnitGetSkillThirdCached(hUnit);
	if (dwSkill)
	{
		dwSkillFlags = D2CommonSkillsGetNodeFlags(dwSkill);
		fUse = TRUE;
		if (dwSkillFlags & 1)
		{
			SUnitUpdateTarget(ptGame, hUnit);
			if (SUnitStepAnim(ptGame, hUnit) == 2)
			{
				D2CommonSkillsSetNodeFlags(dwSkill, dwSkillFlags | 2);
				SkillsUse(ptGame, hUnit);
				if (hUnit->dwMode == 14)
					fUse = (hUnit->dwFlags0 >> 6) & 1;
				else if (hUnit->bAnimEvent == 1)
					fUse = TRUE;
				else
					fUse = FALSE;
			}
		}
		if (fUse)
			SkillsUse(ptGame, hUnit);
		D2CommonUnitStepAnimState(hUnit);
		return 1;
	}
	dwMoves = MonsterModeMoves(hUnit, hUnit->dwMode);
	if (dwMoves)
	{
		SUnitStepAnim(ptGame, hUnit);
		D2CommonUnitStepAnimState(hUnit);
		if (D2CommonUnitTestAnimComplete(hUnit))
			return 2;
		if (hUnit->dwMode == 14)
			fEvent = (hUnit->dwFlags0 >> 6) & 1;
		else if (hUnit->bAnimEvent == 1)
			fEvent = TRUE;
		else
			fEvent = FALSE;
		if (!fEvent)
			return 1;
	}
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget, 0);
	MonsterModeUseSkill(ptGame, hUnit, dwMoves);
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
	MONSTATSTXT *ptMonsterStats;
	void *ptPath;

	hUnit = ptReq->hUnit;
	ptMonsterStats = ((MONSTATSTXT *)(D2CommonMonsterTblsGetStats(hUnit->dwClassId)));
	if (!ptMonsterStats->bModeGH || !ptMonsterStats->bModeKB)
		return FALSE;
	if (!hUnit->dwMode)
		return TRUE;
	ptPath = hUnit->ptPath;
	D2CommonPathSetType(ptPath, 8);
	if (D2CommonMonsterUnitGetTypeLocalIndex(hUnit) != 78)
		D2CommonPathSetSquareCountdown(ptPath, 5);
	else
		D2CommonPathSetSquareCountdown(ptPath, 10);
	D2CommonPathCompute(ptPath, hUnit, 0);
	SUnitSetMode(ptGame, hUnit, 13);
	return TRUE;
}

void __fastcall MonsterModeEndKnockback(GAME *ptGame, UNIT *hUnit)
{
	MONMODECHANGE tReq;
	MONSTATSTXT *ptMonsterStats;
	DWORD nFrame;

	D2CommonPathRestoreType(hUnit->ptPath);
	ptMonsterStats = ((MONSTATSTXT *)(D2CommonMonsterTblsGetStats(hUnit->dwClassId)));
	if (!ptMonsterStats->bModeGH)
	{
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1);
		return;
	}
	if (D2CommonMonsterUnitGetTypeLocalIndex(hUnit) != 78)
	{
		MonsterModeInit(hUnit, 3, &tReq);
		UNIT5(hUnit)->dwHitClass = 160;
		MonsterModeSet(ptGame, &tReq, TRUE);
		return;
	}
	if (StatsGetState(hUnit, 21))
		nFrame = ptGame->nFrame + 45;
	else
		nFrame = ptGame->nFrame + 15;
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, nFrame);
}

int __fastcall MonsterModeUpdateKnockback(GAME *ptGame, UNIT *hUnit)
{
	SUnitStepAnim(ptGame, hUnit);
	D2CommonUnitStepAnimState(hUnit);
	if (D2CommonUnitTestAnimComplete(hUnit))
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
	hUnit->dwFlags0 &= ~64;
	return SkillsStart(ptGame, hUnit);
}

int __fastcall MonsterModeUpdateSequence(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwSkill;
	DWORD dwSkillFlags;
	BOOL bEnd;
	int nKind;

	if (D2CommonUnitTestAnimComplete(hUnit))
	{
		MonsterModeEndAttack(ptGame, hUnit);
		return 2;
	}
	dwSkill = D2CommonUnitGetSkillThirdCached(hUnit);
	dwSkillFlags = D2CommonSkillsGetNodeFlags(dwSkill);
	bEnd = TRUE;
	if (dwSkillFlags & 1)
	{
		SUnitUpdateTarget(ptGame, hUnit);
		if (SUnitStepAnim(ptGame, hUnit) == 2)
		{
			D2CommonSkillsSetNodeFlags(dwSkill, dwSkillFlags | 2);
			SkillsUse(ptGame, hUnit);
			bEnd = FALSE;
		}
	}
	nKind = hUnit->bAnimEvent;
	if (nKind == 4 || (bEnd && !(hUnit->dwFlags0 & 64) && (nKind == 1 || nKind == 2)))
		SkillsUse(ptGame, hUnit);
	D2CommonUnitStepAnimState(hUnit);
	return 1;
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
	{ MonsterModeStartSkillThree, MonsterModeUpdateSkillThree, (PFNGAMEUNIT)A2Q2UnitKilled, FALSE },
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
	int nClass;
	MONSTATSTXT *ptMonsterStats;

	nClass = hUnit->dwClassId;
	ptMonsterStats = (MONSTATSTXT *)D2CommonMonsterTblsGetStats(nClass);
	if (!ptMonsterStats->SplGetModeChart)
		return &sgatMonModeTable[eMode];
	if (nClass == 243)
	{
		if (eMode == 11)
			return &sgatMonModeTable[16];
		if (eMode == 10)
			return &sgatMonModeTable[17];
	}
	else if (nClass == 403)
	{
		if (eMode == 4)
			return &sgatMonModeTable[18];
		if (eMode == 5)
			return &sgatMonModeTable[18];
		if (eMode == 9)
			return &sgatMonModeTable[19];
		if (eMode == 8)
			return &sgatMonModeTable[19];
	}
	else if (nClass == 543)
	{
		if (eMode == 10)
			return &sgatMonModeTable[7];
	}
	else
	{
		if ((nClass == 544 || nClass == 570) && eMode == 10)
			return &sgatMonModeTable[7];
		if ((nClass == 417 || nClass == 418) && eMode == 11)
			return &sgatMonModeTable[20];
	}
	return &sgatMonModeTable[eMode];
}

void __fastcall MonsterModeUpdate(GAME *ptGame, UNIT *hUnit)
{
	const MONMODEENTRY *cptModeEntry;

	if (sgbMonModesOff)
		return;
	cptModeEntry = MonsterModeGetEntry(hUnit, hUnit->dwMode);
#line 2225
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)cptModeEntry->pfnDo), "cptModeEntry->pfnDo");
	cptModeEntry->pfnDo(ptGame, hUnit);
}

void __fastcall MonsterModeEnd(GAME *ptGame, UNIT *hUnit)
{
	const MONMODEENTRY *cptModeEntry;

	if (sgbMonModesOff)
		return;
	cptModeEntry = MonsterModeGetEntry(hUnit, hUnit->dwMode);
#line 2241
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)cptModeEntry->pfnEnd), "cptModeEntry->pfnEnd");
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
		if (nIndex != 1 && D2CommonPathGetTarget(ptPathNow))
			nStat = 10;
	}
	ptModeData->field_14 = nStat;
	ptModeData->nVelocity = dwVelocity;
	ptGame->adwStats[nIndex]++;
	if (nIndex)
		ptGame->adwStats[17]++;
}

static __inline void MonsterModeApplyVelocity(MONMODEDATA *ptModeData, UNIT *hMonster)
{
	DWORD dwVelocity;
	DWORD dwStatList;

	dwVelocity = ptModeData->nVelocity;
	if (!dwVelocity)
		return;
	dwStatList = D2CommonStatsFindListByMask(hMonster, 16384);
	if (!dwStatList)
	{
		dwStatList = D2CommonStatsAllocList(hMonster->dwMemPool, 16388, 0, 1, hMonster->dwId);
		if (!dwStatList)
			return;
		D2CommonStatsUnitLinkList(hMonster, dwStatList);
	}
	D2CommonStatsListSetValueA(dwStatList, 67, dwVelocity);
	D2CommonUnitUpdateAnimRate(hMonster);
}

static __inline void MonsterModeNotePrev(int nAnimMode, UNIT *hMonster)
{
	void *ptRecord;
	int nRecordMode;

	ptRecord = ((MONSTERDATA *)(hMonster->uTypeData))->pRegionRef;
	nRecordMode = AiGetKind((AIRECORDHEAD *)ptRecord);
	if (nRecordMode >= 16)
		nAnimMode = nRecordMode - 16;
	else if (nRecordMode == 13 && nAnimMode == 3)
		nAnimMode = nRecordMode;
	MonsterRegionRefSetPrevMode((MONSTERREGIONREF *)ptRecord, nAnimMode);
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
	UNIT *hUnit;
	int nNewMode;
	DWORD dwStatList;

	hMonster = ptReq->hUnit;
	ptPath = hMonster->ptPath;
	eMode = ptReq->eMode;
#line 2257
	D2ASSERT(! StatsGetState (hMonster, UNIT_STATE_UNINTERRUPTABLE));
	if (StatsGetState(hMonster, UNIT_STATE_UNINTERRUPTABLE))
	{
		SUnitSetStateEndLinked(hMonster, 0);
		if (SUnitIsDead(hMonster))
			return TRUE;
	}
#line 2264
	D2ASSERT(! ((UnitGetClass (hMonster) == MONSTERCLASS_UNDEADHORROR3) && (eMode == MMODE_ATTACK2)));
#line 2265
	D2ASSERT(! ((UnitGetClass (hMonster) == MONSTERCLASS_IRONGOLEM) && (eMode == MMODE_ATTACK2)));
	if (!SUnitIsDead(hMonster))
		D2CommonPathSetCollisionByType(hMonster);
	nAnimMode = hMonster->dwMode;
	if (nAnimMode != 1)
		MonsterModeNotePrev(nAnimMode, hMonster);
	ptModeData = NULL;
	if (eMode != 3)
	{
		if (ptReq->hTarget)
			D2CommonPathSetTarget(ptPath, ptReq->hTarget);
		else
			D2CommonPathSetTargetCoord(ptPath, ptReq->nX, ptReq->nY);
		D2CommonPathSetRecalcBudget(ptPath, 20);
		ptModeData = ((MONSTERDATA *)(hMonster->uTypeData))->ptModeData;
		MonsterModeCountPath(ptReq->bPathType, ptReq->nVelocity, ptReq->bDistMax, ptGame, hMonster, ptModeData);
		MonsterEvalSetDamage(hMonster, eMode);
		MonsterUniqueOnMode(ptGame, hMonster);
	}
	cptModeEntry = MonsterModeGetEntry(hMonster, eMode);
#line 2295
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)cptModeEntry->pfnStart), "cptModeEntry->pfnStart");
	bStarted = cptModeEntry->pfnStart(ptGame, ptReq);
	if (!bStarted)
	{
		D2CommonUnitSetSkillThirdCached(hMonster, 0);
		if (eMode && eMode != 12 && SUnitIsDead(hMonster))
			return TRUE;
		hUnit = ptReq->hUnit;
		SUnitSetMode(ptGame, hUnit, 1);
		if (StatsGetState(hUnit, 21))
			EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 45);
		else if (hUnit->dwFlags0 & 512)
			EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1);
		else
			EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 15);
	}
	hMonster->dwFlags0 |= 524288;
	SUnitResetAnim(hMonster);
	if (ptModeData)
		MonsterModeApplyVelocity(ptModeData, hMonster);
	MonsterUniqueOnStart(ptGame, hMonster);
	nNewMode = hMonster->dwMode;
	if (bArg && eMode == nNewMode)
		D2CommonUnitSetSkillThirdCached(hMonster, 0);
	SUnitClearModeEvents(ptGame, hMonster);
	if (MonsterModeGetEntry(hMonster, nNewMode)->fFrameEvents)
	{
		if (MonsterModeMoves(hMonster, nNewMode))
			SUnitSetStandingEvent(ptGame, hMonster);
		else
			SUnitScheduleModeEvents(ptGame, hMonster);
	}
	if (!(nNewMode == 3))
		return bStarted;
	D2CommonPathSetType(ptPath, 0);
	D2CommonPathSetDistMax(ptPath, 0);

	return bStarted;
}

#line 2335
int __fastcall MonsterModeSetPath(UNIT *hUnit, int nPathType, MONMODEDATA *ptModeData, BYTE bDistMax)
{
	void *ptPath;
	DWORD dwPath;
	DWORD dwTargetX;
	DWORD dwTargetY;

	ptPath = hUnit->ptPath;
	((void (__stdcall *)(DWORD, BYTE))D2CommonPathSetDistMaxRaw)((DWORD)ptPath, bDistMax);
	dwPath = D2CommonPathGetTarget(ptPath);
	dwTargetX = D2CommonPathGetTargetXRaw((DWORD)ptPath);
	dwTargetY = D2CommonPathGetTargetYRaw((DWORD)ptPath);
	if (dwPath != ptModeData->dwTargetUnit || dwTargetX != ptModeData->dwTargetX || dwTargetY != ptModeData->dwTargetY)
	{
		ptModeData->dwTargetUnit = dwPath;
		ptModeData->dwTargetX = dwTargetX;
		ptModeData->dwTargetY = dwTargetY;
		ptModeData->field_00 = 0;
		ptModeData->field_01 = 0;
	}
	D2CommonPathSetType(ptPath, nPathType);
	D2CommonPathCompute(ptPath, hUnit, 0);
	if (D2CommonPathGetStepCount(ptPath))
	{
		D2CommonUnitRoomAddToChangedList(hUnit);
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
		D2CommonUnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags0 |= 1;
		D2CommonPathSetType(ptPath, 15);
		D2CommonPathCompute(ptPath, hUnit, 0);
		return 15;
	}
	return nPathType;
}

void __stdcall MonsterModeInit(UNIT *hUnit, int eMode  , MONMODECHANGE *ptReq)
{
	DWORD bPathType;
	int i;

#line 2345
	D2ASSERT(eMode < NUM_MONSTERMODES);
	D2CommonUnitSetSkillThirdCached(hUnit, 0);
	for (i = 0; i < (int)(sizeof(MONMODECHANGE) / sizeof(DWORD)); i++)
		((DWORD *)ptReq)[i] = 0;
	ptReq->eMode = eMode;
	ptReq->hUnit = hUnit;
	D2CommonMonsterTblsGetStats(hUnit->dwClassId);
	bPathType = 100;
	if (MonsterModeMoves(hUnit, eMode))
		bPathType = 101;
	ptReq->bPathType = bPathType;
}
#line 1798
void __fastcall PlrModeEventChat(GAME *ptGame, UNIT *hPlayer)
{
	void *ptChatNode;
	DWORD dwFrame;

	ptChatNode = hPlayer->ptChatNode;
	if (!ptChatNode)
		return;
	dwFrame = D2CommonChatNodeGetEndFrame(ptChatNode);
	if (dwFrame <= (DWORD)ptGame->nFrame)
	{
		D2CommonChatNodeFree(ptGame->pMemPool, ptChatNode);
		hPlayer->ptChatNode = NULL;
		D2CommonUnitRoomAddToChangedList(hPlayer);
		hPlayer->dwFlags0 |= 256;
		return;
	}
	EventAdd(ptGame, hPlayer, 6, (int)dwFrame);
}

#line 2378
void __fastcall MonsterModeEventClearTarget(GAME *ptGame, UNIT *hUnit)
{
	MonsterAIClearTargetCmd(hUnit);
}

static const PFNMONMODEEND scpfnProcessFunctions[13] =
{
	MonsterModeUpdate, MonsterModeEnd, AiThinkProcess, MonsterModeRegen, (PFNGAMEUNIT)A2Q2UnitKilled,
	SkillsActiveStates, PlrModeEventChat, MonsterUniqueOnEvent, SkillsEventPeriodic, NULL,
	MonsterModeEventClearTarget, NULL, ITEMSModeEventExpire,
};

void __fastcall MonsterModeProcessEvent(GAME *ptGame, UNIT *hUnit, int eEvent  )
{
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
#line 2461
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)scpfnProcessFunctions[eEvent]), "scpfnProcessFunctions[eEvent]");
	scpfnProcessFunctions[eEvent](ptGame, hUnit);
}

void __fastcall MonsterModeFindItemDrop(GAME *ptGame, UNIT *hCorpse, UNIT *hUnit, int nQuality)
{
	MONMODECHANGE tReq;

	tReq.hUnit = hCorpse;
	tReq.hTarget = hUnit;
	MonsterModeDropTreasureClass(ptGame, hCorpse, TRUE, &tReq);
}

extern DWORD __fastcall MonsterModeGetChatEndFrame(void *hNode);
#line 2476
__inline DWORD __fastcall MonsterModeGetChatEndFrame(void *hNode)
{
	return D2CommonChatNodeGetEndFrame(hNode);
}

#line 2481
void __fastcall SUnitMsgSendQueued(UNIT *hUnit, CLIENT *ptClient);

void __fastcall MonsterModeUpdateClient(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	UNIT *hPlayer;
	BYTE bField;
	int nLife;
	int nMaxLife;
	BYTE bLife;
	void *ptRecord;
	struct MONSTERUNIQUE *ptUnique;
	int *pnRecord;
	WORD wRecord;
	DWORD dwPacked;
	WORD wField;
	DWORD dwFlag;
	MONSTERDATA *ptData;

	if (hUnit->dwFlags & 65536)
	{
		SCmdSendUnit(ptClient, S2C_UNIT_WARP, (BYTE)hUnit->eType, hUnit->dwId, (WORD)D2CommonUnitGetX(hUnit), (WORD)D2CommonUnitGetY(hUnit), 1);
		SUnitUpdateClients(ptGame, hUnit, NULL);
	}
	if (hUnit->dwFlags0 & 1)
		MonsterSendMode(ptGame, hUnit, ptClient);
	hUnit->dwFlags0 &= ~524288;
	SUnitMsgSendQueued(hUnit, ptClient);
	if (hUnit->dwFlags0 & 256)
		SUnitMsgSendChat(hUnit, ptClient);
	if (hUnit->dwFlags & 1)
	{
		hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
		if (hPlayer && MonsterAIThreatAcked(hUnit, hPlayer))
			SUnitProxySendItems(ptGame, hUnit, hPlayer, ptClient);
		else if (D2CommonMonsterGetHirelingKind(hUnit) && AiGetOwner(hUnit) == hPlayer)
			INVENTORYModeSendItems(ptGame, hUnit, ptClient, NULL);
	}
	if (hUnit->dwFlags0 & 1024)
		SUnitNpcSendUnitEvent(hUnit, ptClient);
	if (hUnit->dwFlags0 & 32768)
	{
		bField = (BYTE)UNIT5(hUnit)->dwHitClass;
		nLife = D2CommonStatsUnitGetValue(hUnit, 6) >> 8;
		nMaxLife = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
		if (nMaxLife)
		{
			bLife = (BYTE)((nLife << 7) / nMaxLife);
			if (bLife > 1)
				bLife--;
		}
		else
			bLife = 0;
		if (MonsterUniqueGetBurstFlag(((MONSTERDATA *)(hUnit->uTypeData))->ptUnique))
			bLife |= 128;
		SCmdSendUnitMode(ptClient, 12, 1, hUnit->dwId, 19, bField, bLife);
	}
	if (D2CommonStatsUnitTestAnyActiveState(hUnit))
		SUnitMsgSendStates(hUnit, ptClient, 0);
	if (D2CommonStatsTestHasOverlay(hUnit))
		SUnitMsgSendOverlay(hUnit, ptClient);
	if (hUnit->dwFlags0 & 2048)
	{
		ptData = (MONSTERDATA *)hUnit->uTypeData;
		ptRecord = ptData->pRegionRef;
		if (AiRecordTestFlags((AIRECORDHEAD *)ptRecord, AIFLAG_01))
		{
			ptUnique = ptData->ptUnique;
			pnRecord = MonsterUniqueGetMods(ptUnique);
			wRecord = MonsterUniqueGetId(ptUnique);
			dwPacked = (BYTE)pnRecord[0] | ((BYTE)pnRecord[1] << 8);
			wField = (BYTE)pnRecord[2];
			dwFlag = MonsterUniqueIsChampion(ptUnique);
			AiRecordSetFlags((AIRECORDHEAD *)ptRecord, AIFLAG_01, FALSE);
			SCmdSendMonsterMods(ptClient, hUnit->dwId, 1, wRecord, (WORD)dwPacked, wField, (WORD)dwFlag);
		}
	}
}
