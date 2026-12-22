#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterAI.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "Monster.h"
#include "MonsterMode.h"
#include "MonsterUnique.h"
#include "MonsterAI.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q5.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUNITNPC.h"
#include "../UNIT/sunitproxy.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../AI/AiTatics.h"
#include "../SKILLS/Skills.h"

#define UNIT_MONSTER 1
#define NUM_MONSTERTARGETS 5
#define PETTYPE_HIRELING 7
#define NUM_SKILLS 319
#define NUM_MONSTERMODES 16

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
typedef struct HIREOFFER HIREOFFER;

struct HIRELINGTXT
{
	int id;
	int Class;
	int act;
	int difficulty;
	int seller;
	int gold;
	int level;
	int exp_lvl;
	int hp;
	int hp_lvl;
	int defense;
	int def_lvl;
	int str;
	int str_lvl;
	int dex;
	int dex_lvl;
	int ar;
	int ar_lvl;
	int share;
	int dmg_min;
	int dmg_max;
	int dmg_lvl;
	int resist;
	int resist_lvl;
	int defaultchance;
	int head;
	int torso;
	int weapon;
	int shield;
	int nSkill[6];
	int chance[6];
	int chanceperlvl[6];
	BYTE bSkillMode[6];
	BYTE skilllevel[6];
	BYTE lvlperlvl[6];
};
typedef struct HIRELINGTXT HIRELINGTXT;

void __fastcall SCmdSendHirelingHeld(CLIENT *ptClient, WORD wHireId, DWORD dwCost);
void __fastcall SUnitMsgUnitStat(UNIT *hUnit, WORD wStat, DWORD dwValue);
void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused);
void __fastcall MonsterAIHirelingLevelUp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel);

#pragma pack(push, 1)
struct MONTHREATMSG
{
	BYTE bCmd;
	BYTE bUnitType;
	DWORD dwUnitId;
	BYTE abText[34];
};
#pragma pack(pop)
typedef struct MONTHREATMSG MONTHREATMSG;

static inline MONSTERDATA *MonsterAIAlloc(GAME *ptGame)
{
	MONSTERDATA *ptMonster;
	int i;

#line 54
	ptMonster = (MONSTERDATA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(MONSTERDATA));
	for (i = 0; i < (int)(sizeof(MONSTERDATA) / sizeof(DWORD)); i++)
		((DWORD *)ptMonster)[i] = 0;
	return ptMonster;
}

extern void MonsterAIFree(GAME *ptGame, MONSTERDATA *ptMonster); __inline void MonsterAIFree(GAME *ptGame, MONSTERDATA *ptMonster)
{
#line 78
	D2FREEPOOL(ptGame->pMemPool, ptMonster);
}

extern THREATNODE **MonsterAIThreatListNew(GAME *ptGame); __inline THREATNODE **MonsterAIThreatListNew(GAME *ptGame)
{
	THREATNODE **pptThreats;

#line 497
	pptThreats = (THREATNODE **)D2ALLOCPOOL(ptGame->pMemPool, sizeof(THREATNODE *));
	*pptThreats = NULL;
	return pptThreats;
}

extern void MonsterAIThreatListFree(GAME *ptGame, THREATNODE **pptThreats); __inline void MonsterAIThreatListFree(GAME *ptGame, THREATNODE **pptThreats)
{
	THREATNODE *ptNode;
	THREATNODE *ptNext;

	for (ptNode = *pptThreats; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 510
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
#line 513
	D2FREEPOOL(ptGame->pMemPool, pptThreats);
}

static inline THREATNODE *MonsterAIThreatNodeNew(GAME *ptGame, UNIT *hUnit)
{
	THREATNODE *ptNode;

#line 574
	ptNode = (THREATNODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(THREATNODE));
	ptNode->hUnit = hUnit;
	return ptNode;
}

MONSTERDATA *__fastcall MonsterAICreate(GAME *ptGame)
{
	MONSTERDATA *ptMonster;

	ptMonster = MonsterAIAlloc(ptGame);
	ptMonster->ptAi = AiGeneralNew(ptGame);
	ptMonster->ptModeData = MonsterModeCreate(ptGame);
	ptMonster->ptUnique = MonsterUniqueAlloc(ptGame);
	ptMonster->pRegionRef = MonsterAllocRegionRef(ptGame);
	ptMonster->pptThreats = MonsterAIThreatListNew(ptGame);
	return (MONSTERDATA *)ptMonster;
}

void __fastcall MonsterAIDestroy(GAME *ptGame, MONSTERDATA *ptMonsterData)
{
	MONSTERDATA *ptMonster = ptMonsterData;

	AiGeneralFree(ptGame, ptMonster->ptAi);
	MonsterModeFree(ptGame, ptMonster->ptModeData);
	MonsterUniqueFree(ptGame, ptMonster->ptUnique);
	MonsterFreeRegionRef(ptGame, (MONSTERREGIONREF *)ptMonster->pRegionRef);
	MonsterAIThreatListFree(ptGame, ptMonster->pptThreats);
	MonsterAIFree(ptGame, ptMonster);
}

HPTRACK *__fastcall MonsterGetHpTrack(MONSTERDATA *ptMonsterData)
{
	if (ptMonsterData)
		return &ptMonsterData->tHpTrack;
	return NULL;
}

void __fastcall MonsterAIPetInit(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, WORD wHireId, MONPETDESC *ptDesc, BOOL bKeepTargets)
{
	UNIT *hOld;
	PETDATA tData;
	HIREOFFER tOffer;
	int nAct;
	int nDifficulty;
	int nLevel;

	if (!hPlayer || !hPet || !ptDesc || UnitGetType(hPlayer) != UNIT_PLAYER)
		return;
	hPet->dwFlags0 |= 67240448;
	SUnitSetAlignment(hPet, 0, FALSE);
	if (!bKeepTargets)
		TargetsAddToList(ptGame, hPet, 0, hPlayer->nTargetListNo);
	hOld = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 1);
	if (hOld)
	{
#line 210
		SCmdSendHirelingHeld(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), 65535, 0);
		AiSetOwner(ptGame, hOld, (DWORD)-1, 1, 0, 0);
		PlayerPetsRemove(ptGame, hPlayer, hOld->dwId, 0);
		D2CommonDungeonRoomAddNode(D2CommonUnitGetPathRoom(hOld), 1, hOld->dwId);
		SUnitFree(ptGame, hOld);
	}
	tData.dwSeed = ptDesc->dwSeed;
	tData.dwHireId = ptDesc->wHireId;
	nAct = D2CommonMonsterKillsLogClassify(0, ptDesc->wHireId);
	nDifficulty = ptGame->bDifficultyLevel;
	if (!D2CommonMonsterKillsLogRollHireling(hPlayer, ptDesc->dwSeed, nAct, nDifficulty, &tOffer))
		return;
	tData.dwField08New = tOffer.nId;
	PlayerPetsAddData(ptGame, hPlayer, hPet, PETTYPE_HIRELING, &tData);
	hPet->dwFlags0 |= 0x80000000;
	AiSetOwner(ptGame, hPet, hPlayer->dwId, hPlayer->eType, 0, 0);
	if (wHireId == 65535)
	{
		nLevel = tOffer.nLevel;
		if (!D2CommonMonsterTblsGetHireling((WORD)tOffer.nId, nLevel))
			return;
		D2CommonStatsUnitSetValue(hPet, 13, tOffer.nExperience);
		MonsterAIHirelingLevelUp(ptGame, hPlayer, hPet, nLevel);
		MonsterAIHirelingSendStats(ptGame, hPlayer, 1);
	}
	MonsterUniqueAddMod(ptGame, hPet, 19, 0);
	hPet->abComponentVariations[0] = 0;
	hPet->abComponentVariations[5] = 0;
	hPet->abComponentVariations[6] = 0;
	hPet->abComponentVariations[7] = 0;
	hPet->abComponentVariations[1] = 0;
}

void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused)
{
	UNIT *hPet;

	hPet = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 0);
	if (!hPet)
		return;
	SUnitMsgUnitStat(hPet, 12, D2CommonStatsUnitGetValue(hPet, 12));
	SUnitMsgUnitStat(hPet, 0, D2CommonStatsUnitGetBaseValue(hPet, 0));
	SUnitMsgUnitStat(hPet, 2, D2CommonStatsUnitGetBaseValue(hPet, 2));
	SUnitMsgUnitStat(hPet, 7, D2CommonStatsUnitGetBaseValue(hPet, 7));
	SUnitMsgUnitStat(hPet, 6, D2CommonStatsUnitGetValue(hPet, 6));
	SUnitMsgUnitStat(hPet, 31, D2CommonStatsUnitGetBaseValue(hPet, 31));
	SUnitMsgUnitStat(hPet, 13, D2CommonStatsUnitGetValue(hPet, 13));
	SUnitMsgUnitStat(hPet, 30, D2CommonStatsUnitGetValue(hPet, 30));
	SUnitMsgUnitStat(hPet, 21, D2CommonStatsUnitGetBaseValue(hPet, 21) + D2CommonStatsUnitGetBaseValue(hPet, 23));
	SUnitMsgUnitStat(hPet, 22, D2CommonStatsUnitGetBaseValue(hPet, 22) + D2CommonStatsUnitGetBaseValue(hPet, 24));
	SUnitMsgUnitStat(hPet, 39, D2CommonStatsUnitGetBaseValue(hPet, 39));
	SUnitMsgUnitStat(hPet, 41, D2CommonStatsUnitGetBaseValue(hPet, 41));
	SUnitMsgUnitStat(hPet, 43, D2CommonStatsUnitGetBaseValue(hPet, 43));
	SUnitMsgUnitStat(hPet, 45, D2CommonStatsUnitGetBaseValue(hPet, 45));
}

void __fastcall MonsterAIHirelingLevelUp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel)
{
	PETDATA *ptData;
	HIRELINGTXT *ptMercStats;
	int nPlayerLevel;
	int nPetLevel;
	int nLevels;
	int nLife;
	int nResist;
	int nSkillLevel;
	int nExp;
	int nValue;
	int nSkill;
	int i;

#line 350
	D2ASSERT(ptGame);
#line 351
	D2ASSERT(hPlayer);
#line 352
	D2ASSERT(UnitGetType(hPlayer) == UNIT_PLAYER);
	if (!hHireling)
	{
		hHireling = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 0);
		if (!hHireling)
			return;
	}
	nPlayerLevel = D2CommonStatsUnitGetValue(hPlayer, 12);
	nPetLevel = D2CommonStatsUnitGetValue(hHireling, 12);
	if (!nLevel)
		nLevel = nPetLevel + 1;
	AiThinkSay(ptGame, hHireling, hPlayer, 3452, TRUE);
	D2CommonStatsUnitSetValue(hHireling, 12, nLevel);
	ptData = PlayerPetsGetData(hPlayer, hHireling->dwId);
	ptMercStats = (HIRELINGTXT *)D2CommonMonsterTblsGetHireling(ptData->dwField08New, nLevel);
	if (!ptMercStats)
		return;
	nLevels = nLevel - ptMercStats->level;
	D2CommonStatsUnitSetValue(hHireling, 30, nLevel >= D2CommonDataTblsGetMaxLevel(0) - 1 ? 0 : D2CommonMonsterKillsLogCalcExperience(nLevel + 1, ptMercStats->exp_lvl));
	nExp = D2CommonMonsterKillsLogCalcExperience(nLevel, ptMercStats->exp_lvl);
	if (D2CommonStatsUnitGetValue(hHireling, 13) < nExp)
		D2CommonStatsUnitSetValue(hHireling, 13, nExp);
	nValue = ptMercStats->str + ptMercStats->str_lvl * nLevels / 8;
	if (nValue < 10)
		nValue = 10;
	D2CommonStatsUnitSetValue(hHireling, 0, nValue);
	nValue = ptMercStats->dex + ptMercStats->dex_lvl * nLevels / 8;
	if (nValue < 10)
		nValue = 10;
	D2CommonStatsUnitSetValue(hHireling, 2, nValue);
	nLife = (ptMercStats->hp << 8) + (ptMercStats->hp_lvl << 8) * nLevels;
	if (nLife < 10240)
		nLife = 10240;
	D2CommonStatsUnitSetValue(hHireling, 7, nLife);
	D2CommonStatsUnitSetValue(hHireling, 6, nLife);
	nValue = ptMercStats->defense + ptMercStats->def_lvl * nLevels;
	if (nValue < 0)
		nValue = 0;
	D2CommonStatsUnitSetValue(hHireling, 31, nValue);
	nValue = ptMercStats->dmg_min + ptMercStats->dmg_lvl * nLevels / 8;
	if (nValue < 0)
		nValue = 0;
	D2CommonStatsUnitSetValue(hHireling, 23, nValue);
	nValue = ptMercStats->dmg_max + ptMercStats->dmg_lvl * nLevels / 8;
	if (nValue < 1)
		nValue = 1;
	D2CommonStatsUnitSetValue(hHireling, 24, nValue);
	nValue = ptMercStats->ar + ptMercStats->ar_lvl * nLevels;
	if (nValue < 0)
		nValue = 0;
	D2CommonStatsUnitSetValue(hHireling, 19, nValue);
	nResist = ptMercStats->resist + ptMercStats->resist_lvl * nLevels / 4;
	if (nResist < 0)
		nResist = 0;
	D2CommonStatsUnitSetValue(hHireling, 39, nResist);
	D2CommonStatsUnitSetValue(hHireling, 41, nResist);
	D2CommonStatsUnitSetValue(hHireling, 43, nResist);
	D2CommonStatsUnitSetValue(hHireling, 45, nResist);
	nValue = D2CommonStatsUnitGetBaseValue(hHireling, 7) / 2000;
	if (nValue < 0)
		nValue = 0;
	D2CommonStatsUnitSetValue(hHireling, 74, nValue);
	for (i = 0; i < 6; i++)
	{
		nSkill = ptMercStats->nSkill[i];
		if (nSkill <= 0)
			break;
#line 454
		D2ASSERT(ptMercStats->nSkill[i] < NUM_SKILLS);
#line 455
		D2ASSERT(ptMercStats->bSkillMode[i] < NUM_MONSTERMODES);
		if (nLevel >= ((SKILLSTXT *)D2CommonDataTblsGetSkill(nSkill))->bReqLevel)
		{
			nSkillLevel = D2Min(D2Max(ptMercStats->skilllevel[i] + (ptMercStats->lvlperlvl[i] * nLevels >> 5), 0), 32);
			if (nSkillLevel > 0)
				SkillsSetLevel(hHireling, nSkill, nSkillLevel, 0);
		}
	}
}

int __fastcall MonsterAICountThreats(THREATNODE **pptThreats)
{
	THREATNODE *ptNode;
	int nCount;

	nCount = 0;
	for (ptNode = *pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit)
			nCount++;
	}
	return nCount;
}

BOOL __fastcall MonsterAIHasThreats(THREATNODE **pptThreats)
{
	THREATNODE *ptNode;

	for (ptNode = *pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit)
			return TRUE;
	}
	return FALSE;
}

BOOL __fastcall MonsterAIIsThreat(THREATNODE **pptThreats, UNIT *hUnit)
{
	THREATNODE *ptNode;

	for (ptNode = *pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
			return TRUE;
	}
	return FALSE;
}

void __fastcall MonsterAIRemoveThreat(GAME *ptGame, UNIT *hUnit, THREATNODE **pptThreats)
{
	THREATNODE *ptPrev;
	THREATNODE *ptNode;

	if (!pptThreats)
		return;
	ptPrev = NULL;
	for (ptNode = *pptThreats; ptNode; ptPrev = ptNode, ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
		{
			if (ptNode == *pptThreats)
				*pptThreats = ptNode->ptNext;
			else
				ptPrev->ptNext = ptNode->ptNext;
#line 672
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			return;
		}
	}
}

void __fastcall MonsterAITellThreat(GAME *ptGame, UNIT *hUnit, UNIT *hMonster, THREATNODE **pptThreats)
{
	THREATNODE *ptNode;

	for (ptNode = *pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
		{
			if (!ptNode->nState)
			{
				ptNode->nState = 1;
				SUnitNpcTellThreat(ptGame, hUnit, hMonster);
			}
			return;
		}
	}
}

void __fastcall MonsterAIAckThreat(UNIT *hMonster, UNIT *hUnit)
{
	THREATNODE *ptNode;

	for (ptNode = *((MONSTERDATA *)(hMonster->uTypeData))->pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
		{
			if (ptNode->nState == 1)
				ptNode->nState = 2;
			return;
		}
	}
}

BOOL __fastcall MonsterAIThreatAcked(UNIT *hMonster, UNIT *hUnit)
{
	THREATNODE *ptNode;

	for (ptNode = *((MONSTERDATA *)(hMonster->uTypeData))->pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
			return ptNode->nState == 2;
	}
	return FALSE;
}

static __inline void MonsterAIResetMonsterInteract(UNIT *hUnit)
{
	DWORD dwType, dwUnitId;

	if (SUnitGetInteract(hUnit, &dwType, &dwUnitId) && dwType == UNIT_MONSTER)
		SUnitResetInteract(hUnit);
}

void __fastcall MonsterAIDropThreat(GAME *ptGame, UNIT *hUnit, UNIT *hMonster, THREATNODE **pptThreats)
{
	THREATNODE *ptPrev;
	THREATNODE *ptNode;

	QuestsNpcActivate(ptGame, hUnit, hMonster);
	ptPrev = NULL;
	for (ptNode = *pptThreats; ptNode; ptPrev = ptNode, ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit != hUnit)
			continue;
		if (ptNode->nState >= 1)
		{
			if (!ptPrev)
				*pptThreats = ptNode->ptNext;
			else
				ptPrev->ptNext = ptNode->ptNext;
			MonsterAIResetMonsterInteract(hUnit);
#line 770
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			if (!*pptThreats)
				SUnitProxyRemovePlayerInv(ptGame, hMonster, hUnit);
			return;
		}
		if (ptNode->nState == 0)
		{
			if (!ptPrev)
				*pptThreats = ptNode->ptNext;
			else
				ptPrev->ptNext = ptNode->ptNext;
			MonsterAIResetMonsterInteract(hUnit);
#line 805
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			return;
		}
	}
}

void __fastcall MonsterAIAddThreat(GAME *ptGame, UNIT *hUnit, UNIT *hMonster, THREATNODE **pptThreats, DWORD dwArg)
{
	THREATNODE *ptNode;
	THREATNODE *ptHead;
	CLIENT *ptClient;
	BOOL bFirst;
	DWORD dwText;
	void *pRecord;
	MONTHREATMSG tMsg;

	ptNode = *pptThreats;
	if (SUnitGetInteractUnit(ptGame, hUnit))
		return;
	if (!hMonster->dwMode || hMonster->dwMode == 12)
		return;
	if (PlayerIsBusy(hUnit) == 1)
		return;
	if (!((MONSTATSTXT *)(D2CommonMonsterTblsGetStats(hMonster->dwClassId)))->bInteract)
		return;
	if (hMonster->dwClassId == 146 && A1Q4TestCainActivated(ptGame))
		return;
	for (; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
			return;
	}
#line 571
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	ptNode = MonsterAIThreatNodeNew(ptGame, hUnit);
	ptHead = *pptThreats;
	if (ptHead == NULL)
	{
		bFirst = TRUE;
		ptNode->ptNext = ptHead;
	}
	else
	{
		bFirst = FALSE;
		ptNode->ptNext = ptHead;
	}
	*pptThreats = ptNode;
	SUnitNpcSendHires(ClientGetGame(ptClient), ptClient, hMonster, bFirst);
	SUnitSetInteract(hUnit, 1, hMonster->dwId);
	ptNode->nState = 0;
	dwText = D2CommonTextListNew(ptGame->pMemPool);
	QuestsNpcMessage(ptClient, hUnit, hMonster, dwText);
	tMsg.bCmd = 39;
	tMsg.dwUnitId = hMonster->dwId;
	tMsg.bUnitType = (BYTE)hMonster->eType;
	D2CommonTextListPack(dwText, tMsg.abText);
	SCmdSendUnitMessage(ptClient, (const SCMDSYSTEMMSG *)&tMsg);
	D2CommonTextListFree(dwText);
	QuestsSendRecord(ptGame, ptClient);
	pRecord = ((PLRINFO *)D2CommonUnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	SCmdSendQuests(ptClient, S2C_NPC_DIALOG, 1, hMonster->dwId, pRecord, (BYTE)dwArg);
}

BOOL __fastcall MonsterAISetTargetCmd(UNIT *hMonster, int eTargetCmd, DWORD dwArg)
{
	MONSTERDATA *ptMonster;

#line 837
	D2ASSERT(UnitGetType (hMonster) == UNIT_MONSTER);
	if (!((MONSTATSTXT *)(D2CommonMonsterTblsGetStats(hMonster->dwClassId)))->bSwitch)
		return FALSE;
#line 845
	D2ASSERT(hMonster);
	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 847
	D2ASSERT(ptMonster);
#line 848
	D2ASSERT(eTargetCmd < NUM_MONSTERTARGETS);
	ptMonster->eTargetCmd = eTargetCmd;
	ptMonster->dwTargetCmdArg = dwArg;
	return TRUE;
}

int __fastcall MonsterAIGetTargetCmd(UNIT *hMonster)
{
	MONSTERDATA *ptMonster;

#line 865
	D2ASSERT(hMonster);
	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 867
	D2ASSERT(ptMonster);
	return ptMonster->eTargetCmd;
}

DWORD __fastcall MonsterAIGetTargetCmdArg(UNIT *hMonster)
{
	MONSTERDATA *ptMonster;

#line 880
	D2ASSERT(hMonster);
	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 882
	D2ASSERT(ptMonster);
	return ptMonster->dwTargetCmdArg;
}

void __fastcall MonsterAIClearTargetCmd(UNIT *hMonster)
{
	MONSTERDATA *ptMonster;

#line 891
	D2ASSERT(UnitGetType (hMonster) == UNIT_MONSTER);
#line 897
	D2ASSERT(hMonster);
	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 899
	D2ASSERT(ptMonster);
	ptMonster->eTargetCmd = 0;
	ptMonster->dwTargetCmdArg = 0;
}

BOOL __fastcall MonsterAIThreatTold(UNIT *hMonster, UNIT *hUnit)
{
	MONSTERDATA *ptMonster;
	THREATNODE *ptNode;

#line 916
	D2ASSERT(hMonster);
	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 918
	D2ASSERT(ptMonster);
	for (ptNode = *ptMonster->pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
			return ptNode->nState >= 1;
	}
#line 939
	D2WARN("something really weird happened in MonsterRecivedClientAck");
	return TRUE;
}

void __fastcall MonsterAIClearThreats(GAME *ptGame, UNIT *hMonster, PFNTHREATCALLBACK pfnCallback)
{
	MONSTERDATA *ptMonster;
	THREATNODE **pptThreats;
	THREATNODE *ptNode;
	THREATNODE *ptNext;

	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 948
	D2ASSERT(ptMonster);
	pptThreats = ptMonster->pptThreats;
	for (ptNode = *pptThreats; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 956
		SCmdSendInteractionStop(SUnitGetClient(ptNode->hUnit, D2_THIS_FILE, __LINE__), 98, 1, hMonster->dwId, 0);
		SUnitResetInteract(ptNode->hUnit);
		if (pfnCallback)
			pfnCallback(ptNode->hUnit);
#line 963
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
	*pptThreats = NULL;
}

int __fastcall MonsterRegionPickClass(MONREGION *ptRegion, GAMEROOM *hRoom, MONSTATSTXT **pptStats, DWORD nPercent, BOOL bUnique)
{
	D2SEED *ptSeed;
	MISSLEVELDATA *ptLevel;
	MONPOPSLOT *ptSlot;
	int nIndex;
	int nClass;
	int nRoll;
	int i;
	DWORD nRarity;
	DWORD nTotal;

	if (hRoom)
		ptSeed = &ROOM5(hRoom)->tSeed;
	else
		ptSeed = NULL;
	if (bUnique)
	{
		ptLevel = (MISSLEVELDATA *)D2CommonLvlTblsGetLevelData(ptRegion->nLevelId);
		if (ptLevel->Utot)
		{
			nTotal = ptLevel->Utot;
			if (nTotal)
				nIndex = (int)D2CommonSeedRand(ptSeed, nTotal);
			else
				nIndex = 0;
			nClass = ptLevel->U[nIndex];
			*pptStats = (MONSTATSTXT *)D2CommonMonsterTblsGetStats(nClass);
			return nClass;
		}
		*pptStats = NULL;
		return 0;
	}
	if (!ptRegion->bNumLevelSlots)
	{
		*pptStats = NULL;
		return 0;
	}
	nRarity = ptRegion->bRarity;
	nRoll = (nRarity ? (int)D2CommonSeedRand(ptSeed, nRarity) : 0) + 1;
	ptSlot = ptRegion->atSlots;
	for (i = 0; i < ptRegion->bNumLevelSlots; i++)
	{
		nRoll -= ptSlot->bRarity;
		if (nRoll <= 0)
			break;
		ptSlot++;
	}
	if (ptSlot->dwWeight && D2CommonSeedRand(ptSeed, 100) <= (BYTE)nPercent)
		nClass = ptSlot->dwWeight;
	else
		nClass = ptSlot->nClass;
	*pptStats = (MONSTATSTXT *)D2CommonMonsterTblsGetStats(nClass);
	return nClass;
}
