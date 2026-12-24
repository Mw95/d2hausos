/* The statement logic of the target command functions, MonsterAIThreatTold, MonsterAIClearThreats and MonsterAIHirelingLevelUp (its loop) follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterAI.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MinMax.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "MonsterUnique.h"
#include "MonsterAI.h"
#include "MonsterRead.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q5.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUNITNPC.h"
#include "../UNIT/sunitproxy.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiTatics.h"
#include "../SKILLS/Skills.h"
#include "../UNIT/SUnitMsg.h"

#define NUM_MONSTERTARGETS 5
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

void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused);
void __fastcall MonsterAIHirelingLevelUp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel);

void __fastcall MonsterAIPetInit(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, WORD wHireId, MONPETDESC *ptDesc, BOOL bKeepTargets)
{
	UNIT *hOld;
	PETDATA tData;
	HIREOFFER tOffer;
	int nAct;
	int nDifficulty;
	int nLevel;

	if (hPlayer == NULL || hPet == NULL || ptDesc == NULL || UnitGetType(hPlayer) != UNIT_PLAYER)
		return;
	hPet->dwFlags0 |= 67240448;
	SUnitSetAlignment(hPet, 2, FALSE);
	if (!bKeepTargets)
		TargetsAddToList(ptGame, hPet, 0, hPlayer->nTargetListNo);
	hOld = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIREABLE, 1);
	if (hOld)
	{
#line 80
		SCmdSendHirelingHeld(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), 65535, 0);
		AiSetOwner(ptGame, hOld, -1, 1, 0, 0);
		PlayerPetsRemove(ptGame, hPlayer, UnitGetId(hOld), 0);
		DungeonRoomAddNode(UnitGetPathRoom(hOld), 1, UnitGetId(hOld));
		SUnitFree(ptGame, hOld);
	}
	tData.dwSeed = ptDesc->dwSeed;
	tData.dwHireId = ptDesc->wHireId;
	nAct = MonsterKillsLogClassify(ptGame->fExpansion, 0, ptDesc->wHireId);
	nDifficulty = ptGame->bDifficultyLevel;
	if (!MonsterKillsLogRollHireling(ptGame->fExpansion, hPlayer, ptDesc->dwSeed, nAct, nDifficulty, &tOffer))
		return;
	tData.dwField08New = tOffer.nId;
	PlayerPetsAddData(ptGame, hPlayer, hPet, PETTYPE_HIREABLE, &tData);
	hPet->dwFlags0 |= 0x80000000;
	AiSetOwner(ptGame, hPet, UnitGetId(hPlayer), UnitGetType(hPlayer), 0, 0);
	if (wHireId == 0xFFFF)
	{
		nLevel = tOffer.nLevel;
		if (!MonsterTblsGetHireling(ptGame->fExpansion, (WORD)tOffer.nId, nLevel))
			return;
		StatsUnitSetValue(hPet, STATS_EXPERIENCE, tOffer.nExperience, 0);
		MonsterAIHirelingLevelUp(ptGame, hPlayer, hPet, nLevel);
		MonsterAIHirelingSendStats(ptGame, hPlayer, 1);
	}
	MonsterUniqueAddMod(ptGame, hPet, 19, 0);
	MonsterSetComponent(hPet, 0, 0);
	MonsterSetComponent(hPet, 5, 0);
	MonsterSetComponent(hPet, 6, 0);
	MonsterSetComponent(hPet, 7, 0);
	MonsterSetComponent(hPet, 1, 0);
}

void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused)
{
	UNIT *hPet;

	hPet = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIREABLE, 0);
	if (hPet == NULL)
		return;
	SUnitMsgUnitStat(hPet, STATS_LEVEL, StatsUnitGetValue(hPet, STATS_LEVEL, 0));
	SUnitMsgUnitStat(hPet, 0, StatsUnitGetBaseValue(hPet, 0, 0));
	SUnitMsgUnitStat(hPet, STATS_DEXTERITY, StatsUnitGetBaseValue(hPet, STATS_DEXTERITY, 0));
	SUnitMsgUnitStat(hPet, STATS_MAXHP, StatsUnitGetBaseValue(hPet, STATS_MAXHP, 0));
	SUnitMsgUnitStat(hPet, STATS_HITPOINTS, StatsUnitGetValue(hPet, STATS_HITPOINTS, 0));
	SUnitMsgUnitStat(hPet, STATS_ARMORCLASS, StatsUnitGetBaseValue(hPet, STATS_ARMORCLASS, 0));
	SUnitMsgUnitStat(hPet, STATS_EXPERIENCE, StatsUnitGetValue(hPet, STATS_EXPERIENCE, 0));
	SUnitMsgUnitStat(hPet, STATS_NEXTEXP, StatsUnitGetValue(hPet, STATS_NEXTEXP, 0));
	SUnitMsgUnitStat(hPet, STATS_MINDAMAGE, StatsUnitGetBaseValue(hPet, STATS_MINDAMAGE, 0) + StatsUnitGetBaseValue(hPet, STATS_SECONDARY_MINDAMAGE, 0));
	SUnitMsgUnitStat(hPet, STATS_MAXDAMAGE, StatsUnitGetBaseValue(hPet, STATS_MAXDAMAGE, 0) + StatsUnitGetBaseValue(hPet, STATS_SECONDARY_MAXDAMAGE, 0));
	SUnitMsgUnitStat(hPet, STATS_FIRERESIST, StatsUnitGetBaseValue(hPet, STATS_FIRERESIST, 0));
	SUnitMsgUnitStat(hPet, STATS_LIGHTRESIST, StatsUnitGetBaseValue(hPet, STATS_LIGHTRESIST, 0));
	SUnitMsgUnitStat(hPet, STATS_COLDRESIST, StatsUnitGetBaseValue(hPet, STATS_COLDRESIST, 0));
	SUnitMsgUnitStat(hPet, STATS_POISONRESIST, StatsUnitGetBaseValue(hPet, STATS_POISONRESIST, 0));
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
	SKILLSTXT *ptSkill;
	int nExp;
	int nValue;
	int nSkill;
	int i;

#line 222
	D2ASSERT(ptGame);
#line 223
	D2ASSERT(hPlayer);
#line 224
	D2ASSERT(UnitGetType(hPlayer) == UNIT_PLAYER);
	if (hHireling == NULL)
	{
		hHireling = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIREABLE, 0);
		if (hHireling == NULL)
			return;
	}
	nPlayerLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL, 0);
	nPetLevel = StatsUnitGetValue(hHireling, STATS_LEVEL, 0);
	if (!nLevel)
		nLevel = nPetLevel + 1;
	AiThinkSay(ptGame, hHireling, hPlayer, 3452, TRUE);
	StatsUnitSetValue(hHireling, STATS_LEVEL, nLevel, 0);
	ptData = PlayerPetsGetData(hPlayer, hHireling->dwId);
	ptMercStats = MonsterTblsGetHireling(ptGame->fExpansion, ptData->dwField08New, nLevel);
	if (ptMercStats == NULL)
		return;
	nLevels = nLevel - ptMercStats->level;
	StatsUnitSetValue(hHireling, STATS_NEXTEXP, nLevel >= DataTblsGetMaxLevel(0) - 1 ? 0 : MonsterKillsLogCalcExperience(nLevel + 1, ptMercStats->exp_lvl), 0);
	nExp = MonsterKillsLogCalcExperience(nLevel, ptMercStats->exp_lvl);
	if (StatsUnitGetValue(hHireling, STATS_EXPERIENCE, 0) < nExp)
		StatsUnitSetValue(hHireling, STATS_EXPERIENCE, nExp, 0);
	nValue = ptMercStats->str + ptMercStats->str_lvl * nLevels / 8;
	if (nValue < 10)
		nValue = 10;
	StatsUnitSetValue(hHireling, 0, nValue, 0);
	nValue = ptMercStats->dex + ptMercStats->dex_lvl * nLevels / 8;
	if (nValue < 10)
		nValue = 10;
	StatsUnitSetValue(hHireling, STATS_DEXTERITY, nValue, 0);
	nLife = (ptMercStats->hp << 8) + (ptMercStats->hp_lvl << 8) * nLevels;
	if (nLife < 10240)
		nLife = 10240;
	StatsUnitSetValue(hHireling, STATS_MAXHP, nLife, 0);
	StatsUnitSetValue(hHireling, STATS_HITPOINTS, nLife, 0);
	nValue = ptMercStats->defense + ptMercStats->def_lvl * nLevels;
	if (nValue < 0)
		nValue = 0;
	StatsUnitSetValue(hHireling, STATS_ARMORCLASS, nValue, 0);
	nValue = ptMercStats->dmg_min + ptMercStats->dmg_lvl * nLevels / 8;
	if (nValue < 0)
		nValue = 0;
	StatsUnitSetValue(hHireling, STATS_SECONDARY_MINDAMAGE, nValue, 0);
	nValue = ptMercStats->dmg_max + ptMercStats->dmg_lvl * nLevels / 8;
	if (nValue < 1)
		nValue = 1;
	StatsUnitSetValue(hHireling, STATS_SECONDARY_MAXDAMAGE, nValue, 0);
	nValue = ptMercStats->ar + ptMercStats->ar_lvl * nLevels;
	if (nValue < 0)
		nValue = 0;
	StatsUnitSetValue(hHireling, STATS_TOHIT, nValue, 0);
	nResist = ptMercStats->resist + ptMercStats->resist_lvl * nLevels / 4;
	if (nResist < 0)
		nResist = 0;
	StatsUnitSetValue(hHireling, STATS_FIRERESIST, nResist, 0);
	StatsUnitSetValue(hHireling, STATS_LIGHTRESIST, nResist, 0);
	StatsUnitSetValue(hHireling, STATS_COLDRESIST, nResist, 0);
	StatsUnitSetValue(hHireling, STATS_POISONRESIST, nResist, 0);
	nValue = StatsUnitGetBaseValue(hHireling, STATS_MAXHP, 0) / 2000;
	if (nValue < 0)
		nValue = 0;
	StatsUnitSetValue(hHireling, STATS_HPREGEN, nValue, 0);
	for (i = 0; i < 6; i++)
	{
		if (ptMercStats->skill[i] <= 0 || ptMercStats->skill[i] >= sgptDataTables->nNumSkills || (char)ptMercStats->mode[i] >= NUM_MONSTERMODES)
			break;
		nSkill = ptMercStats->skill[i];
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill != NULL && nLevel >= ptSkill->reqlevel)
		{
			nSkillLevel = D2Min(D2Max((char)ptMercStats->skilllevel[i] + ((char)ptMercStats->lvlperlvl[i] * nLevels >> 5), 0), 32);
			if (nSkillLevel > 0)
				SkillsSetLevel(hHireling, nSkill, nSkillLevel, 0);
		}
	}
}

THREATNODE **__fastcall MonsterAIThreatListNew(GAME *ptGame)
{
	THREATNODE **pptThreats;

#line 377
	pptThreats = (THREATNODE **)D2ALLOCPOOL(ptGame->pMemPool, sizeof(THREATNODE *));
	*pptThreats = NULL;
	return pptThreats;
}

void __fastcall MonsterAIThreatListFree(GAME *ptGame, THREATNODE **pptThreats)
{
	THREATNODE *ptNode;
	THREATNODE *ptNext;

	for (ptNode = *pptThreats; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 390
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
#line 393
	D2FREEPOOL(ptGame->pMemPool, pptThreats);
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
#line 551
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

	for (ptNode = *MonsterReadThreats(hMonster); ptNode; ptNode = ptNode->ptNext)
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

	for (ptNode = *MonsterReadThreats(hMonster); ptNode; ptNode = ptNode->ptNext)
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
			if (ptPrev == NULL)
				*pptThreats = ptNode->ptNext;
			else
				ptPrev->ptNext = ptNode->ptNext;
			MonsterAIResetMonsterInteract(hUnit);
#line 649
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			if (!*pptThreats)
				SUnitProxyRemovePlayerInv(ptGame, hMonster, hUnit);
			return;
		}
		if (ptNode->nState == 0)
		{
			if (ptPrev == NULL)
				*pptThreats = ptNode->ptNext;
			else
				ptPrev->ptNext = ptNode->ptNext;
			MonsterAIResetMonsterInteract(hUnit);
#line 684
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
	TEXTNODE *hText;
	void *pRecord;
	SCMDNPCTEXT tMsg;

	ptNode = *pptThreats;
	if (SUnitGetInteractUnit(ptGame, hUnit))
		return;
	if (hMonster == NULL || !UnitGetMode(hMonster) || UnitGetMode(hMonster) == MONMODE_DEAD)
		return;
	if (PlayerIsBusy(hUnit) == 1)
		return;
	if (!MonStatsReadFlag(UnitGetClass(hMonster), MONSTATS_FLAG_interact))
		return;
	if (UnitGetClass(hMonster) == MONSTER_DECKARDCAIN && A1Q4TestCainActivated(ptGame))
		return;
	for (; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
			return;
	}
#line 450
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
#line 453
	ptNode = (THREATNODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(THREATNODE));
	ptNode->hUnit = hUnit;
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
	SUnitSetInteract(hUnit, 1, UnitGetId(hMonster));
	ptNode->nState = 0;
	hText = TextListNew(ptGame->pMemPool);
	QuestsNpcMessage(ptClient, hUnit, hMonster, hText);
	tMsg.bCmd = 39;
	tMsg.dwUnitId = UnitGetId(hMonster);
	tMsg.bUnitType = (BYTE)UnitGetType(hMonster);
	TextListPack(hText, &tMsg.tText);
	SCmdSendUnitMessage(ptClient, &tMsg);
	TextListFree(hText);
	QuestsSendRecord(ptGame, ptClient);
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	SCmdSendQuests(ptClient, S2C_NPC_DIALOG, 1, UnitGetId(hMonster), pRecord, (BYTE)dwArg);
}

__inline BOOL MonsterReadSwitchAi(UNIT *hMonster)
{
	if (UnitGetType(hMonster) != UNIT_MONSTER)
		return FALSE;
	if (MonStatsReadFlag(UnitGetClass(hMonster), MONSTATS_FLAG_switchai))
		return TRUE;
	return FALSE;
}

BOOL __fastcall MonsterAISetTargetCmd(UNIT *hMonster, int eTargetCmd, DWORD dwArg)
{
	MONSTERDATA *ptMonster;

	if (UnitGetType(hMonster) != UNIT_MONSTER || eTargetCmd >= NUM_MONSTERTARGETS)
		return FALSE;
	if (!MonsterReadSwitchAi(hMonster))
		return FALSE;
	ptMonster = UnitReadMonsterData(hMonster);
	if (ptMonster == NULL)
		return FALSE;
	ptMonster->eTargetCmd = eTargetCmd;
	ptMonster->dwTargetCmdArg = dwArg;
	return TRUE;
}

int __fastcall MonsterAIGetTargetCmd(UNIT *hMonster)
{
	MONSTERDATA *ptMonster;

	if (UnitGetType(hMonster) == UNIT_MONSTER)
	{
		ptMonster = UnitReadMonsterData(hMonster);
		if (ptMonster != NULL)
			return ptMonster->eTargetCmd;
	}
	return 0;
}

DWORD __fastcall MonsterAIGetTargetCmdArg(UNIT *hMonster)
{
	MONSTERDATA *ptMonster;

	if (UnitGetType(hMonster) == UNIT_MONSTER)
	{
		ptMonster = UnitReadMonsterData(hMonster);
		if (ptMonster != NULL)
			return ptMonster->dwTargetCmdArg;
	}
	return 0;
}

void __fastcall MonsterAIClearTargetCmd(UNIT *hMonster)
{
	MONSTERDATA *ptMonster;

	if (UnitGetType(hMonster) != UNIT_MONSTER)
		return;
	ptMonster = UnitReadMonsterData(hMonster);
	if (ptMonster == NULL)
		return;
	ptMonster->eTargetCmd = 0;
	ptMonster->dwTargetCmdArg = 0;
}

BOOL __fastcall MonsterAIThreatTold(UNIT *hMonster, UNIT *hUnit)
{
	THREATNODE **pptThreats;
	THREATNODE *ptNode;

	if (hMonster == NULL)
		return FALSE;
	pptThreats = NULL;
	if (UnitGetType(hMonster) == UNIT_MONSTER && hMonster->uTypeData.ptMonsterData != NULL)
		pptThreats = hMonster->uTypeData.ptMonsterData->pptThreats;
	if (pptThreats == NULL)
		return FALSE;
	for (ptNode = *pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
			return ptNode->nState >= 1;
	}
	return TRUE;
}

void __fastcall MonsterAIClearThreats(GAME *ptGame, UNIT *hMonster, PFNTHREATCALLBACK pfnCallback)
{
	THREATNODE **pptThreats;
	THREATNODE *ptNode;
	THREATNODE *ptNext;

	if (UnitGetType(hMonster) != UNIT_MONSTER || hMonster->uTypeData.ptMonsterData == NULL)
		return;
	pptThreats = hMonster->uTypeData.ptMonsterData->pptThreats;
	if (pptThreats == NULL)
		return;
	for (ptNode = *pptThreats; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 858
		SCmdSendInteractionStop(SUnitGetClient(ptNode->hUnit, D2_THIS_FILE, __LINE__), 98, 1, UnitGetId(hMonster), 0);
		SUnitResetInteract(ptNode->hUnit);
		if (pfnCallback)
			pfnCallback(ptNode->hUnit);
#line 865
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
	*pptThreats = NULL;
}
