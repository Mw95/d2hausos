#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\MONSTER\\Monster.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../AI/AiThink.h"
#include "Monster.h"
#include "MonsterAI.h"
#include "MonsterMode.h"
#include "../PLAYER/Player.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/sunitproxy.h"
#include "../SKILLS/Skills.h"
#include "../ITEMS/Items.h"
#include "../ITEMS/ItemMode.h"

#define UNIT_MONSTER		1
#define EVENT_RUN_AI		2
#define NUM_DIFFICULTY_LEVELS	3

MONSTERREGIONREF *__fastcall MonsterAllocRegionRef(GAME *ptGame)
{
	MONSTERREGIONREF *ptRef;
	int i;

#line 33
	ptRef = (MONSTERREGIONREF *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(MONSTERREGIONREF));
	for (i = 0; i < 3; i++)
		((DWORD *)ptRef)[i] = 0;
	return ptRef;
}

void __fastcall MonsterFreeRegionRef(GAME *ptGame, MONSTERREGIONREF *ptRef)
{
#line 41
	D2FREEPOOL(ptGame->pMemPool, ptRef);
}

void __fastcall MonsterRegionRefSetPrevMode(MONSTERREGIONREF *ptRef, DWORD dwValue)
{
	ptRef->dwPrevMode = dwValue;
}

#line 49
int __fastcall AiGetKind(AIRECORDHEAD *ptRecord)
{
	return ptRecord->field_00;
}

#line 54
void __fastcall MonsterRegionRefSetLevel(MONSTERREGIONREF *ptRef, DWORD dwLevelId)
{
	ptRef->dwLevelId = dwLevelId;
}

#line 1349
BOOL __fastcall AiRecordTestFlags(AIRECORDHEAD *ptRecord, WORD wMask)
{
	if ((WORD)(ptRecord->wFlags & wMask))
		return TRUE;
	return FALSE;
}

#line 1322
void __fastcall AiRecordSetFlags(AIRECORDHEAD *ptRecord, WORD wMask, BOOL bSet)
{
	if (bSet)
		ptRecord->wFlags |= wMask;
	else
		ptRecord->wFlags &= ~wMask;
}

#line 1356
extern "C" void __stdcall D2CommonOrdinal11246(DWORD, DWORD, BYTE);
#define D2CommonMonsterApplyDifficulty(hUnit, fExpansion, bDifficulty) D2CommonOrdinal11246((DWORD)(hUnit), (DWORD)(fExpansion), (BYTE)(bDifficulty))

#line 59
static void MonsterSetupStats(GAME *ptGame, GAMEROOM *hRoom, MONPOPSLOT *ptSlot, UNIT *hUnit)
{
	int eClass;
	BYTE bComponent;
	MONSTERSCALE tScale;
	int nDifficulty;
	MONSTATSTXT *ptStats;
	int nExp;
	int nMin;
	int nRange;
	int nRoll;
	int nLife;
	int nRegen;
	void *hList;
	int i;

	eClass = hUnit->dwClassId;
	MonsterInitComponents(ptSlot, hUnit);
	if (eClass == 312)
	{
		bComponent = (BYTE)D2CommonSeedRand(&hUnit->tSeed, 4);
		hUnit->abComponentVariations[10] = bComponent;
		hUnit->abComponentVariations[11] = bComponent;
	}
	else if (eClass == 311)
		hUnit->abComponentVariations[10] = (BYTE)D2CommonSeedRand(&hUnit->tSeed, 4);
	MonsterGetScale(&tScale, ptGame, (DWORD)hRoom, (DWORD)hUnit);
	ptStats = ((MONSTERDATA *)hUnit->uTypeData)->ptMonStats;
	nDifficulty = ptGame->bDifficultyLevel;
#line 142
	D2ASSERT(ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	if (D2CommonMonsterGetHirelingKind(hUnit))
		nDifficulty = 0;
	D2CommonStatsUnitAllocStats(hUnit, 0);
	D2CommonStatsUnitSetValue(hUnit, 12, ptStats->Level[nDifficulty]);
	D2CommonStatsUnitSetValue(hUnit, 31, ptStats->AC[nDifficulty]);
	D2CommonStatsUnitSetValue(hUnit, 36, ptStats->DamageResist[nDifficulty]);
	D2CommonStatsUnitSetValue(hUnit, 37, ptStats->MagicResist[nDifficulty]);
	D2CommonStatsUnitSetValue(hUnit, 39, ptStats->FireResist[nDifficulty]);
	D2CommonStatsUnitSetValue(hUnit, 41, ptStats->LightResist[nDifficulty]);
	D2CommonStatsUnitSetValue(hUnit, 43, ptStats->ColdResist[nDifficulty]);
	D2CommonStatsUnitSetValue(hUnit, 45, ptStats->PoisonResist[nDifficulty]);
	D2CommonStatsUnitSetValue(hUnit, 20, ptStats->bToBlock);
	D2CommonStatsUnitSetValue(hUnit, 68, 100);
	D2CommonStatsUnitSetValue(hUnit, 67, 75);
	D2CommonStatsUnitSetValue(hUnit, 69, 100);
	nExp = ptStats->Exp[nDifficulty];
	D2CommonStatsUnitSetValue(hUnit, 13, nExp + tScale.nExpPlayers * nExp / 100);
	nMin = ptStats->anMinHP[nDifficulty] << 8;
	nRange = (ptStats->MaxHP[nDifficulty] << 8) - nMin + 1;
	if (nRange)
		nRoll = (int)D2CommonSeedRand(&hUnit->tSeed, nRange);
	else
		nRoll = 0;
	nLife = nMin + nRoll;
	if (nLife > 100000)
		nLife += nLife / 100 * tScale.nLifePlayers;
	else
		nLife += tScale.nLifePlayers * nLife / 100;
	if (nLife < 0)
		nLife = 2147483647;
	D2CommonStatsUnitSetValue(hUnit, 7, nLife);
	D2CommonStatsUnitSetValue(hUnit, 6, nLife);
	nRegen = ptStats->nDamageRegen * nLife >> 12;
	if (!nRegen)
		nRegen = 1;
	D2CommonStatsUnitSetValue(hUnit, 74, nRegen);
	hList = (void *)D2CommonStatsAllocList(ptGame->pMemPool, 1, 0, 1, hUnit->dwId);
	D2CommonStatsUnitLinkList(hUnit, hList);
	D2CommonMonsterApplyDifficulty(hUnit, ptGame->fExpansion, ptGame->bDifficultyLevel);
	if (ptStats->bInteract)
		hUnit->ptInventory = SUnitProxyGetInventory(ptGame, eClass);
	switch (eClass) { case 291: case 357: case 417: case 418:
		hUnit->ptInventory = (void *)D2CommonINVENTORYCreate(ptGame->pMemPool, hUnit->dwId, 1, eClass, 0); break; }
	UNIT8(hUnit)->ptSkills = (void *)D2CommonSkillsAllocNode(ptGame->pMemPool);
	for (i = 0; i < 5; i++)
	{
		if (ptStats->Skill1[i])
			SkillsSetLevel(hUnit, ptStats->Skill1[i], tScale.nSkillBonus + ptStats->Skill1Lvl[i], 0);
	}
	D2CommonMonsterUnitApplyChartEffects(hUnit, tScale.nSkillBonus);
	if (ptStats->bIsAtt)
		hUnit->dwFlags0 |= 4;
	if (ptStats->bPetIgnore)
		hUnit->dwFlags0 |= 1073741824;
#line 196
}

void __fastcall MonsterInitUnit(GAME *ptGame, GAMEROOM *hRoom, UNIT *hUnit, DWORD dwUnitId)
{
	MONSTERDATA *ptData;
	MONPOPSLOT *ptSlot;

	hUnit->dwId = dwUnitId;
	hUnit->dwFlags0 |= 10;
	ptData = MonsterAICreate(ptGame);
	hUnit->uTypeData = ptData;
	ptData->ptMonStats = (MONSTATSTXT *)D2CommonMonsterTblsGetStats(hUnit->dwClassId);
	ptSlot = (MONPOPSLOT *)D2CommonMonsterRegionFindOrAddSlot(&ptGame->pMonRegions, hRoom, hUnit);
	MonsterSetupStats(ptGame, hRoom, ptSlot, hUnit);
	EventUnitInit(ptGame, hUnit);
	AiThinkSet(ptGame, hUnit, ((MONSTERDATA *)hUnit->uTypeData)->ptAi, 0);
	((MONSTERREGIONREF *)ptData->pRegionRef)->dwLevelId = D2CommonDungeonRoomGetLevelId(hRoom);
	if (hUnit->dwMode && hUnit->dwMode != 12)
		QuestsAttachLevelQuest(ptGame, hUnit, hRoom, 1);
	else
		SUnitSetMode(ptGame, hUnit, hUnit->dwMode);
	SUnitResetAnim(hUnit);
}

void __fastcall MonsterStartMode(GAME *ptGame, UNIT *hUnit, DWORD dwX, DWORD dwY, DWORD dwUnused)
{
	int eMode;
	MONMODECHANGE tChange;

	eMode = hUnit->dwMode;
	D2CommonPathSetVelocity(hUnit->ptPath, ((MONSTATSTXT *)D2CommonMonsterTblsGetStats(hUnit->dwClassId))->nVelocity << 8);
	D2CommonUnitUpdateAnimRate(hUnit);
	MonsterModeInit(hUnit, eMode, &tChange);
	tChange.nX = dwX;
	tChange.nY = dwY;
	MonsterModeSet(ptGame, &tChange, 1);
}

void __fastcall GameFreeMonsterUnits(GAME *ptGame)
{
	UNIT **phBucket;
	UNIT *hUnit;
	UNIT *hNext;
	int i;

	phBucket = ptGame->pUnitList[UNIT_MONSTER];
	for (i = 128; i; i--)
	{
		for (hUnit = *phBucket; hUnit; hUnit = hNext)
		{
			hNext = SUnitGetNextInList(hUnit);
			*phBucket = hNext;
			SUnitFree(ptGame, hUnit);
		}
		phBucket++;
	}
}

void __fastcall MonsterUnitFree(GAME *ptGame, UNIT *hUnit)
{
	MONSTATSTXT *ptMonStats;

	SUnitDmgFreeHeld(ptGame, hUnit);
	ptMonStats = (MONSTATSTXT *)D2CommonMonsterTblsGetStats(hUnit->dwClassId);
	if (!ptMonStats->bInteract)
	{
		SUnitFreeInventory(ptGame, hUnit);
		D2CommonINVENTORYDestroy(hUnit->ptInventory);
		hUnit->ptInventory = NULL;
	}
	switch (hUnit->dwClassId)
	{ case 291: case 357: case 417: case 418:
		SUnitFreeInventory(ptGame, hUnit);
		D2CommonINVENTORYDestroy(hUnit->ptInventory);
		hUnit->ptInventory = NULL; break;
	}
	if (UNIT5(hUnit)->ptChatNode)
		D2CommonChatNodeFree(ptGame->pMemPool, UNIT5(hUnit)->ptChatNode);
	D2CommonStatsUnitFreeStats(hUnit);
	D2CommonSkillsFreeList(hUnit);
	if (hUnit->uTypeData)
		MonsterAIDestroy(ptGame, (MONSTERDATA *)hUnit->uTypeData);
	EventUnitFree(ptGame, hUnit);
}

extern void __fastcall MonsterClearTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget);
__inline void __fastcall MonsterClearTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	if (hTarget == SUnitGetTarget(ptGame, hUnit))
	{
		D2CommonUnitSetTarget(hUnit, 0);
		D2CommonPathSetTarget(hUnit->ptPath, 0);
	}
}

void __fastcall MonsterRestartAi(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwClass;

	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
	if (hUnit->dwMode == 1)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 2);
	}
	else if (hUnit->dwMode == 12 || hUnit->dwMode == 0)
		return;
	dwClass = D2CommonMonsterUnitGetTypeLocalIndex(hUnit);
	if (dwClass == 110 || dwClass == 136 || dwClass == 118 || dwClass == 247)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 2);
	}
}

void __fastcall MonsterRemoveEvents(GAME *ptGame, UNIT *hUnit)
{
	EventRemoveByType(ptGame, hUnit, 2);
	EventRemoveByType(ptGame, hUnit, 3);
}

struct MONSTERTWEAK
{
	int			nLife;
	int			nExp;
};
static const struct MONSTERTWEAK sgatMonsterTweaks[9] =
{
	{ 0, 0 }, { 0, 0 }, { 100, 75 }, { 200, 150 }, { 275, 225 }, { 350, 275 }, { 425, 300 }, { 475, 325 }, { 525, 350 },
};
extern const int snDifficultyTweaks = sizeof(sgatMonsterTweaks) / sizeof(sgatMonsterTweaks[0]);

void __fastcall MonsterGetScale(MONSTERSCALE *ptScale, GAME *ptGame, DWORD dwUnused1, DWORD dwUnused2)
{
	int nPlayersInGame;

	if (!ptScale)
		return;
	nPlayersInGame = PlayerCountAlive(ptGame);
	if (!nPlayersInGame)
		nPlayersInGame = 1;
	if (nPlayersInGame < 1)
		nPlayersInGame = 1;
	if (nPlayersInGame < snDifficultyTweaks)
	{
		ptScale->nLifePlayers = sgatMonsterTweaks[nPlayersInGame].nLife;
		ptScale->nExpPlayers = sgatMonsterTweaks[nPlayersInGame].nExp;
	}
	else
	{
		ptScale->nLifePlayers = sgatMonsterTweaks[snDifficultyTweaks - 1].nLife + (nPlayersInGame - snDifficultyTweaks) * 50;
		ptScale->nExpPlayers = sgatMonsterTweaks[snDifficultyTweaks - 1].nExp + (nPlayersInGame - snDifficultyTweaks) * 5;
	}
	ptScale->nSkillBonus =
		((MONDIFFICULTYTXT *)D2CommonDataTblsGetDifficultyLevel(ptGame->bDifficultyLevel))->MonsterSkillBonus;
#line 469
	D2ASSERT(ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	ptScale->nDifficulty = ptGame->bDifficultyLevel;
}

void __fastcall MonsterInitComponents(MONPOPSLOT *ptSlot, UNIT *hUnit)
{
	D2SEED *ptSeed;
	BYTE *pbVariation;
	BYTE *pb;
	BYTE bComponent;
	int nCount;
	int nRoll;
	DWORD dwCount;
	int k;
	DWORD dwK;
	int i;

#line 485
	D2ASSERT(hUnit);
#line 486
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	pbVariation = ptSlot->abVariations;
	ptSeed = &hUnit->tSeed;
	if (ptSlot)
	{
		for (bComponent = 0; bComponent < 16; bComponent++)
		{
			pb = pbVariation;
			nCount = 0;
			for (k = 3; k; k--, pb += 2)
				if (bComponent == *pb)
					nCount++;
			if (nCount)
				nRoll = (int)D2CommonSeedRand(ptSeed, nCount);
			else
				nRoll = 0;
			for (pb = pbVariation, dwK = 0; dwK < 3; pb += 2, dwK++)
			{
				if (!nRoll && bComponent == *pb)
				{
					hUnit->abComponentVariations[bComponent] = pb[1];
					break;
				}
				if (bComponent == *pb)
					nRoll--;
			}
		}
		return;
	}
	for (k = 16, i = 0, pb = hUnit->abComponentVariations; k; k--, i++, pb++)
	{
		dwCount = D2CommonMonsterRandGetComponentTableByteRaw((DWORD)hUnit, i);
		*pb = dwCount ? D2CommonSeedRand(ptSeed, dwCount) : 0;
	}
}

BOOL __fastcall MonsterHasComponents(UNIT *hUnit)
{
	int i;

	for (i = 0; i < 16; i++)
	{
		if (hUnit->abComponentVariations[(BYTE)i])
			break;
	}
	if (i >= 16)
		return FALSE;
	return TRUE;
}

void __fastcall MonsterChangeClass(GAME *ptGame, UNIT *hUnit, DWORD dwClassId, DWORD dwMode)
{
	GAMEROOM *hRoom;
	DWORD dwUnitId;

#line 553
	D2ASSERT(hUnit);
	hRoom = (GAMEROOM *)D2CommonUnitGetPathRoom(hUnit);
	dwUnitId = hUnit->dwId;
	MonsterUnitFree(ptGame, hUnit);
	hUnit->dwClassId = dwClassId;
	MonsterInitUnit(ptGame, hRoom, hUnit, dwUnitId);
	D2CommonUnitSetMode(hUnit, dwMode);
}

void __fastcall MonsterAddInitItem(GAME *ptGame, UNIT *hMonster, const void *ptInitItem, int nLevel, int nQuality)
{
	UNIT *hItem;
	int nItemId;
	BOOL fRet;

	if (!hMonster->ptInventory)
		hMonster->ptInventory = (void *)D2CommonINVENTORYCreate(ptGame->pMemPool, hMonster->dwId, 1, hMonster->dwClassId, 0);
	if (!D2CommonItemTblsFindItemByCode(((const INITITEM *)ptInitItem)->dwCode, &nItemId))
		return;
	hItem = ITEMSCreate(hMonster, nItemId, ptGame, 4, nQuality, 1, 1, nLevel, FALSE, 0, 0);
	D2CommonITEMSDataSetFlags(hItem, 4096, TRUE);
	D2CommonITEMSSetCategory(hItem, ((const INITITEM *)ptInitItem)->bLoc);
	if (((const INITITEM *)ptInitItem)->bLoc)
	{
		int nResult;

		fRet = ITEMSModeEquipCursorItem(ptGame, hMonster, hItem->dwId, D2CommonITEMSGetCategory(hItem), TRUE, &nResult);
#line 621
		D2ASSERT(fRet);
		D2CommonStatsUnitSetValue(hItem, 72, D2CommonStatsUnitCalcMaxDurability(hItem));
	}
}
