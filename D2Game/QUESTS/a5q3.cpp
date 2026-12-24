/* The statement logic of A5Q3Active, A5Q3StatusFilter, A5Q3Talk, A5Q3GetPortalSpot and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "..\\D2Game/Quests/a5q3.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterMsg.h"
#include "../PLAYER/PlrMsg.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitInactive.h"
#include "QUESTS.h"
#include "a5q1.h"
#include "a5q3.h"
#include "../MONSTER/MonsterRead.h"

void __fastcall A5Q4AddPortalEvent(GAME *ptGame, UNIT *hObject);	/* FIT: a5q4.cpp, the same object; in a5q4.h it opens SUnitNpcBuyItem (a tie of the numbering) */

#define A5Q3_TOWNNPC	512
#define A5Q3_NPC		513
#define A5Q3_NPCB		514
#define A5Q3_FREEDNPC	527
#define A5Q3_CODE_ICE		543515497
#define A5Q3_CODE_SCROLL	540177012

struct A5Q3RECORD
{
 	QUESTPLAYERS	tPlayers;
 	int			nNpcState;
 	int			nNpcBState;
 	int			nThawStep;
 	BYTE		bFreedNpcSpawned;
 	BYTE		bTownNpcSpawned;
 	BYTE		bMonsterSpawned;
 	BYTE		bNpcBSpawned;
 	DWORD		dwTownNpcId;
 	DWORD		dwFreedNpcId;
 	DWORD		dwNpcBId;
 	DWORD		dwMonsterId;
 	BYTE		bEntranceMade;
 	BYTE		unobserved_a5[168 - 165];
 	DWORD		dwEntranceId;
 	BYTE		bNpcMessageDone;
 	BYTE		bPortalClosing;
 	BYTE		bTownPortalClosing;
 	BYTE		bNpcInTown;
 	BYTE		unobserved_b0;
 	BYTE		bPortalMade;
 	BYTE		bTownPortalMade;
 	BYTE		unobserved_b3;
 	DWORD		dwTownPortalId;
 	GAMECOORD	tTownPortalSpot;
 	DWORD		dwPortalId;
 	GAMECOORD	tPortalSpot;
 	BYTE		unobserved_cc[216 - 204];
 	int			nIceItems;
 	int			nTownPortalTicks;
 	BYTE		bPortalSpotSet;
 	BYTE		bTownSpotSet;
 	BYTE		bPartyHasItem;
 	BYTE		bFreedNpcFound;
 	DWORD		dwTownSpotId;
 	int			nTownSpotX;
 	int			nTownSpotY;
 	int			nThawX;
 	int			nThawY;
 	DWORD		dwEntranceSpotId;
 	DWORD		dwFrozenNpcId;
 	BYTE		bTimerPending;
 	BYTE		bItemMessageDone;
 	BYTE		bScrollReplaced;
 	BYTE		unobserved_103;
 	PRESETFILELIST	*pTownPathInfo;
 	PRESETFILELIST	*pNpcBPathInfo;
 	BYTE		bTownPathGiven;
 	BYTE		bNpcBPathGiven;
 	BYTE		unobserved_10e[2];
	DWORD		dwNpcBObjectId;
};
typedef struct A5Q3RECORD A5Q3RECORD;

struct A5Q3REWARDS
{
 	DWORD		*pdwCodes;
 	int			nCodes;
};
typedef struct A5Q3REWARDS A5Q3REWARDS;

static QUESTNPCTABLE sgtA5Q3Npcs[10] =
{
	{ { { 513, 20116, { 0, 0 }, 0 } }, 1 },
	{ { { 511, 20119, { 0, 0 }, 2 }, { 520, 20118, { 0, 0 }, 2 }, { 513, 20117, { 0, 0 }, 2 }, { 514, 20120, { 0, 0 }, 2 }, { 515, 20121, { 0, 0 }, 2 } }, 5 },
	{ { { 511, 20124, { 0, 0 }, 2 }, { 520, 20123, { 0, 0 }, 2 }, { 513, 20122, { 0, 0 }, 2 }, { 514, 20125, { 0, 0 }, 2 }, { 515, 20126, { 0, 0 }, 2 } }, 5 },
	{ { { 511, 20129, { 0, 0 }, 2 }, { 520, 20128, { 0, 0 }, 2 }, { 527, 20131, { 0, 0 }, 0 }, { 513, 20127, { 0, 0 }, 0 }, { 515, 20130, { 0, 0 }, 2 } }, 5 },
	{ { { 511, 20129, { 0, 0 }, 2 }, { 520, 20128, { 0, 0 }, 2 }, { 515, 20130, { 0, 0 }, 2 } }, 3 },
	{ { { 511, 20134, { 0, 0 }, 2 }, { 520, 20133, { 0, 0 }, 2 }, { 512, 20136, { 0, 0 }, 0 }, { 513, 20132, { 0, 0 }, 0 }, { 515, 20135, { 0, 0 }, 2 } }, 5 },
	{ { { 511, 20134, { 0, 0 }, 2 }, { 520, 20133, { 0, 0 }, 2 }, { 512, 20136, { 0, 0 }, 2 }, { 513, 20132, { 0, 0 }, 2 }, { 515, 20135, { 0, 0 }, 2 } }, 5 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static int sgnA5Q3NpcTable[7] = { -1, 0, 1, 2, 3, 4, 5 };

static DWORD sgdwA5Q3Amazon[5] = { 540110177, 540175713, 540241249, 540306785, 540372321 };
static DWORD sgdwA5Q3AmazonNightmare[5] = { 540437857, 540503393, 540568929, 540634465, 543255905 };
static DWORD sgdwA5Q3AmazonHell[5] = { 543321441, 543386977, 543452513, 543518049, 543583585 };
static DWORD sgdwA5Q3Barbarian[5] = { 540107106, 540172642, 540238178, 540303714, 540369250 };
static DWORD sgdwA5Q3BarbarianNightmare[5] = { 540434786, 540500322, 540565858, 540631394, 543252834 };
static DWORD sgdwA5Q3BarbarianHell[5] = { 543318370, 543383906, 543449442, 543514978, 543580514 };
static DWORD sgdwA5Q3Necromancer[5] = { 540108142, 540173678, 540239214, 540304750, 540370286 };
static DWORD sgdwA5Q3NecromancerNightmare[5] = { 540435822, 540501358, 540566894, 540632430, 543253870 };
static DWORD sgdwA5Q3NecromancerHell[5] = { 543319406, 543384942, 543450478, 543516014, 543581550 };
static DWORD sgdwA5Q3Paladin[5] = { 540107120, 540172656, 540238192, 540303728, 540369264 };
static DWORD sgdwA5Q3PaladinNightmare[5] = { 540434800, 540500336, 540565872, 540631408, 543252848 };
static DWORD sgdwA5Q3PaladinHell[5] = { 543318384, 543383920, 543449456, 543514992, 543580528 };
static DWORD sgdwA5Q3Sorceress[5] = { 540107375, 540172911, 540238447, 540303983, 540369519 };
static DWORD sgdwA5Q3SorceressNightmare[5] = { 540435055, 540500591, 540566127, 540631663, 543253103 };
static DWORD sgdwA5Q3SorceressHell[5] = { 543318639, 543384175, 543449711, 543515247, 543580783 };
static DWORD sgdwA5Q3Druid[5] = { 540111460, 540176996, 540242532, 540308068, 540373604 };
static DWORD sgdwA5Q3DruidNightmare[5] = { 540439140, 540504676, 540570212, 540635748, 543257188 };
static DWORD sgdwA5Q3DruidHell[5] = { 543322724, 543388260, 543453796, 543519332, 543584868 };
static DWORD sgdwA5Q3Assassin[7] = { 544371819, 543322743, 543586401, 544433507, 544697443, 543978594, 544369523 };
static DWORD sgdwA5Q3AssassinNightmare[7] = { 544366905, 543323961, 543586361, 544432953, 544697401, 544699449, 544371001 };
static DWORD sgdwA5Q3AssassinHell[7] = { 544366903, 543323959, 543586359, 544432951, 544697399, 544699447, 544370999 };

static A5Q3REWARDS sgtA5Q3Rewards[7] =
{
	{ sgdwA5Q3Amazon, 5 },
	{ sgdwA5Q3Sorceress, 5 },
	{ sgdwA5Q3Necromancer, 5 },
	{ sgdwA5Q3Paladin, 5 },
	{ sgdwA5Q3Barbarian, 5 },
	{ sgdwA5Q3Druid, 5 },
	{ sgdwA5Q3Assassin, 7 },
};

static A5Q3REWARDS sgtA5Q3RewardsNightmare[7] =
{
	{ sgdwA5Q3AmazonNightmare, 5 },
	{ sgdwA5Q3SorceressNightmare, 5 },
	{ sgdwA5Q3NecromancerNightmare, 5 },
	{ sgdwA5Q3PaladinNightmare, 5 },
	{ sgdwA5Q3BarbarianNightmare, 5 },
	{ sgdwA5Q3DruidNightmare, 5 },
	{ sgdwA5Q3AssassinNightmare, 7 },
};

static A5Q3REWARDS sgtA5Q3RewardsHell[7] =
{
	{ sgdwA5Q3AmazonHell, 5 },
	{ sgdwA5Q3SorceressHell, 5 },
	{ sgdwA5Q3NecromancerHell, 5 },
	{ sgdwA5Q3PaladinHell, 5 },
	{ sgdwA5Q3BarbarianHell, 5 },
	{ sgdwA5Q3DruidHell, 5 },
	{ sgdwA5Q3AssassinHell, 7 },
};

static void __fastcall A5Q3Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q3SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static BYTE __fastcall A5Q3Sequence(QUEST *pQuestInfo);
static void __fastcall A5Q3NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q3FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q3ReleaseNpc(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q3ThreatDropped(UNIT *hUnit);
static void __fastcall A5Q3SpawnTownNpc(QUEST *pQuest, A5Q3RECORD *pQuestRecord);
static void __fastcall A5Q3RemoveNpcs(QUEST *pQuest);
static void __fastcall A5Q3Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q3PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q3ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A5Q3FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall A5Q3PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A5Q3PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
BYTE __fastcall A5Q3StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
BOOL __fastcall A5Q3FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A5Q3Timer(GAME *ptGame, QUEST *pQuest);

static __inline void A5Q3GivePath(PRESETFILELIST **ppPathInfo, BYTE *pbGiven, PRESETFILELIST **ppCell)
{
	if (*ppPathInfo && (*ppPathInfo)->pArray && !*pbGiven)
	{
		PresetInfoDetachFirstDword(ppPathInfo, ppCell);
		*pbGiven = 1;
	}
}

void __fastcall A5Q3CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 37, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 37, 1) == 1)
		return;
	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 4)
		return;
	QuestRecordSetBit(pRecord, 37, 13);
	QuestRecordSetBit(pRecord, 37, 1);
}

static __inline void A5Q3StopNpcB(QUEST *pQuest, UNIT *hNpc)
{
	MONMODECHANGE tModeChange;

	if (MonsterAIHasThreats(MonsterReadThreats(hNpc)))
		MonsterAIClearThreats(pQuest->ptGame, hNpc, NULL);
	PathClearSteps(hNpc->ptPath);
	EventRemoveByType(pQuest->ptGame, hNpc, EVENT_RUN_AI, 0);
	StatsUnitSetValue(hNpc, STATS_HITPOINTS, 0, 0);
	MonsterModeInit(hNpc, MONMODE_DEAD, &tModeChange);
	tModeChange.nX = 0;
	tModeChange.nY = 0;
	MonsterModeSet(pQuest->ptGame, &tModeChange, TRUE);
	UnitRoomAddToChangedList(hNpc);
	hNpc->dwFlags0 |= 1;
}

/* FIT: written for the fold order of the link: no caller and no witness; the reward table of a difficulty */
A5Q3REWARDS *__fastcall A5Q3GetRewards(int nDifficulty)
{
	switch (nDifficulty)
	{
	case 1:
		return sgtA5Q3RewardsNightmare;
	case 2:
		return sgtA5Q3RewardsHell;
	}
	return sgtA5Q3Rewards;
}

void __fastcall A5Q3KillNpcB(GAME *ptGame, UNIT *hObject)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	hNpc = SUnitFind(pQuest->ptGame, UNIT_MONSTER, pQuestRecord->dwNpcBId);
	if (hNpc)
		A5Q3StopNpcB(pQuest, hNpc);
}

BYTE __fastcall A5Q3Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A5Q3_NPC)
	{
		if (StepTestGridBit(pPlayerRecord, pQuest->eFilter, 1) && !StepTestGridBit(pPlayerRecord, 37, 8))
			return TRUE;
		if (StepTestGridBit(pPlayerRecord, pQuest->eFilter, 0) || StepTestGridBit(pPlayerRecord, pQuest->eFilter, 1))
			return FALSE;
		if (pQuest->bState == 1)
			return TRUE;
		if (pQuest->bState == 4 && !((A5Q3RECORD *)pQuest->pQuestRecord)->nIceItems)
			return TRUE;
	}
	else if (nNpcClass == A5Q3_FREEDNPC)
	{
		if (pQuest->bActive && pQuest->bState < 5 && !ITEMSFindByType(pQuest->ptGame, hPlayer, A5Q3_CODE_ICE))
			return TRUE;
	}
	else if (nNpcClass == A5Q3_TOWNNPC)
	{
		if (!StepTestGridBit(pPlayerRecord, pQuest->eFilter, 1))
			return FALSE;
		if (!StepTestGridBit(pPlayerRecord, 37, 9))
			return TRUE;
	}
	return FALSE;
}

void __fastcall A5Q3AddResistances(GAME *ptGame, UNIT *hUnit, int nBonus)
{
	void *hList;

	hList = StatsAllocList(ptGame->pMemPool, 0, 0, UnitGetType(hUnit), UnitGetId(hUnit));
	if (hList)
	{
		StatsUnitLinkList(hUnit, hList, TRUE);
		StatsListSetValueB(hList, STATS_FIRERESIST, nBonus, 0);
		StatsListSetValueB(hList, STATS_LIGHTRESIST, nBonus, 0);
		StatsListSetValueB(hList, STATS_COLDRESIST, nBonus, 0);
		StatsListSetValueB(hList, STATS_POISONRESIST, nBonus, 0);
		PlrMsgStatChanged(hUnit, STATS_FIRERESIST, nBonus, hUnit);
		PlrMsgStatChanged(hUnit, STATS_LIGHTRESIST, nBonus, hUnit);
		PlrMsgStatChanged(hUnit, STATS_COLDRESIST, nBonus, hUnit);
		PlrMsgStatChanged(hUnit, STATS_POISONRESIST, nBonus, hUnit);
	}
}

void __fastcall A5Q3AddResistBonus(GAME *ptGame, UNIT *hUnit)
{
	int nBonus;

	nBonus = 0;
	if (StepTestGridBit((UnitGetPlrInfo(hUnit))->apQuestRecords[0], 37, 7))
		nBonus = 10;
	if (StepTestGridBit((UnitGetPlrInfo(hUnit))->apQuestRecords[1], 37, 7))
		nBonus += 10;
	if (StepTestGridBit((UnitGetPlrInfo(hUnit))->apQuestRecords[2], 37, 7))
		nBonus += 10;
	if (nBonus)
		A5Q3AddResistances(ptGame, hUnit, nBonus);
}

void __fastcall A5Q3PartyHasItem(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;

	if (!ITEMSFindByType(ptGame, hUnit, A5Q3_CODE_ICE))
		return;
	pQuest = QuestsFind(ptGame, 3);
	if (pQuest == NULL)
		return;
	((A5Q3RECORD *)pQuest->pQuestRecord)->bPartyHasItem = 1;
}

static void __fastcall A5Q3Activate(QUEST *pQuest, QUESTPARAM *pqParam)
{
	int nNpcClass = UnitGetClass(pqParam->hEventUnit);
	A5Q3RECORD *pQuestRecord;

	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if ((WORD)nNpcClass != A5Q3_NPC)
		return;
	if (pQuestRecord->bNpcMessageDone)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q3SendStatus, TRUE);
		pQuestRecord->bNpcMessageDone = 0;
	}
	if (pQuest->bActive && pQuestRecord->bItemMessageDone && pQuest->bStatus < 4)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 4, NULL, A5Q3SendStatus, TRUE);
		pQuestRecord->bItemMessageDone = 0;
	}
}

static BOOL __fastcall A5Q3SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if ((StepTestGridBit(pRecord, 37, 0) || StepTestGridBit(pRecord, 37, 15)) && !StepTestGridBit(pRecord, 37, 13) && !StepTestGridBit(pRecord, 37, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 33);
	return FALSE;
}

static BYTE __fastcall A5Q3Sequence(QUEST *pQuestInfo)
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState < 5 && pQuestInfo->bActive)
	{
		if (!pQuestInfo->bState)
			pQuestInfo->bState = 1;
		return TRUE;
	}
	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 331
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static void __fastcall A5Q3NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;
	void *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	UNIT *hPlayer;

	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	ptGame = pqParam->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (wNpcClass == A5Q3_NPC)
	{
		if (wMessage == 20116)
		{
			pQuestRecord->bNpcMessageDone = 1;
#line 520
			QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q3FlagPlayer);
			QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
			return;
		}
		if (wMessage == 20127)
		{
			if (!ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_ICE) && !pQuestRecord->nIceItems && QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_ICE, 0, 2, TRUE))
			{
				CLIENT *ptClient;
				SCMDQUESTSTATUS tCmd;

				pQuestRecord->nIceItems++;
#line 532
				ptClient = SUnitGetClient(pqParam->hPlayer, D2_THIS_FILE, __LINE__);
				memset(&tCmd, 0, sizeof(tCmd));
				tCmd.bCmd = 93;
				tCmd.bQuest = 33;
				tCmd.bStatusFlags = 1;
				SCmdSendQuestStatus(ptClient, &tCmd);
				pQuestRecord->bItemMessageDone = 1;
			}
			return;
		}
		if (wMessage == 20132)
		{
			if (StepTestGridBit(pRecord, 37, 1) && !StepTestGridBit(pRecord, 37, 0))
			{
				if (QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_SCROLL, 0, 2, TRUE))
				{
					CLIENT *ptClient;
					SCMDQUESTSTATUS tCmd;

					QuestRecordSetBit(pRecord, 37, 8);
#line 555
					ptClient = SUnitGetClient(pqParam->hPlayer, D2_THIS_FILE, __LINE__);
					memset(&tCmd, 0, sizeof(tCmd));
					tCmd.bCmd = 93;
					tCmd.bQuest = 33;
					tCmd.bStatusFlags = 2;
					SCmdSendQuestStatus(ptClient, &tCmd);
					if (StepTestGridBit(pRecord, 37, 9))
					{
						QuestRecordClearBit(pRecord, 37, 1);
						QuestRecordSetBit(pRecord, 37, 0);
					}
					else if (pQuest->bActive && pQuest->bStatus < 6)
					{
						pQuest->bStatusFlags = 0;
						QuestsSetStatus(pQuest, 6, NULL, A5Q3SendStatus, TRUE);
					}
					if (pQuestRecord->nNpcState == 1)
					{
						pQuestRecord->bFreedNpcFound = 0;
						SUnitIterate(pQuest->ptGame, UNIT_MONSTER, NULL, A5Q3ReleaseNpc);
						if (!pQuestRecord->bFreedNpcFound)
							SUnitInactiveRemoveClass(pQuest->ptGame, 1, A5Q3_FREEDNPC, 4);
						pQuestRecord->bPortalClosing = 1;
						pQuestRecord->nNpcState = 2;
						A5Q3SpawnTownNpc(pQuest, pQuestRecord);
					}
					QuestsSendPlayerRecord(pqParam->ptGame, pqParam->hPlayer);
				}
				return;
			}
			if ((StepTestGridBit(pRecord, pQuest->eFilter, 0) || StepTestGridBit(pRecord, pQuest->eFilter, 15)) && !pQuestRecord->bScrollReplaced && StepTestGridBit(pRecord, 37, 8) && !StepTestGridBit(pRecord, pQuest->eFilter, 7) && !ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_SCROLL))
			{
				if (QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_SCROLL, 0, 2, TRUE))
					pQuestRecord->bScrollReplaced = 1;
			}
			return;
		}
	}
	else if (wNpcClass == A5Q3_TOWNNPC && wMessage == 20136)
	{
		if (StepTestGridBit(pRecord, 37, 1) && !StepTestGridBit(pRecord, 37, 0))
		{
			A5Q3REWARDS *ptRewards;
			DWORD dwLevel;
			DWORD dwCode;
			DWORD dwClass;
			UNIT *hItem;

			ptRewards = sgtA5Q3Rewards;
			dwLevel = StatsUnitGetBaseValue(pqParam->hPlayer, STATS_LEVEL, 0);
			switch (pqParam->ptGame->bDifficultyLevel)
			{
			case 1:
				if (pqParam->ptGame->bGameType == 3 || dwLevel > 45)
					ptRewards = sgtA5Q3RewardsNightmare;
				break;
			case 2:
				if (pqParam->ptGame->bGameType == 3 || dwLevel > 65)
					ptRewards = sgtA5Q3RewardsHell;
				break;
			}
			if (StepTestGridBit(pRecord, 37, 10))
				return;
			dwClass = UnitGetClass(pqParam->hPlayer);
			dwCode = ptRewards[dwClass].pdwCodes[SeedRoll(QuestsGetSeed(pqParam->ptGame), ptRewards[dwClass].nCodes)];
			hItem = QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, dwCode, ITEMSGetUnitLevel(pqParam->hPlayer, LEVEL_ID_NONE), 6, TRUE);
			if (hItem)
			{
				SCMDQUESTSTATUS tCmd;
				ITEMSTXT *ptItemTxt;

				memset(&tCmd, 0, sizeof(tCmd));
				tCmd.bCmd = 93;
				tCmd.bStatusFlags = 16;
				tCmd.bQuest = 33;
				ptItemTxt = ItemTblsGetItemStats(UnitGetClass(hItem));
				if (ptItemTxt && ptItemTxt->dropsound > 0)
					tCmd.wValue = ptItemTxt->dropsound;
#line 885
				SCmdSendQuestStatus(SUnitGetClient(pqParam->hPlayer, D2_THIS_FILE, __LINE__), &tCmd);
				QuestRecordSetBit(pRecord, 37, 9);
				if (StepTestGridBit(pRecord, 37, 8))
				{
					QuestRecordClearBit(pRecord, 37, 1);
					QuestRecordSetBit(pRecord, 37, 0);
				}
				QuestRecordSetBit(pRecord, 37, 10);
			}
		}
		return;
	}
	if (wMessage == 20131 && pQuest->bActive)
	{
		if (pQuest->bState <= 3)
		{
#line 903
			QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
			A5Q3RemoveNpcs(pQuest);
		}
		if (pQuest->bStatus < 3)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 3, NULL, A5Q3SendStatus, TRUE);
		}
	}
}

static BOOL __fastcall A5Q3FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 37, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 37, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 37, 2);
		return FALSE;
	}
	if (pQuest->bState == 3)
		QuestRecordSetBit(pRecord, 37, 3);
	return FALSE;
}

static void __fastcall A5Q3ThreatDropped(UNIT *hUnit)
{
	SCMDQUESTSTATUS tCmd;

	memset(&tCmd, 0, sizeof(tCmd));
	tCmd.bCmd = 93;
	tCmd.bStatusFlags = 32;
	tCmd.bQuest = 33;
#line 286
	SCmdSendQuestStatus(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tCmd);
}

static BOOL __fastcall A5Q3ReleaseNpc(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	MONMODECHANGE tModeChange;

	if (UnitGetClass(hUnit) == A5Q3_FREEDNPC)
	{
		if (MonsterAIHasThreats(UnitGetType(hUnit) == UNIT_MONSTER && hUnit->uTypeData.ptMonsterData ? hUnit->uTypeData.ptMonsterData->pptThreats : NULL))
		{
			MonsterAIClearThreats(ptGame, hUnit, A5Q3ThreatDropped);
			return TRUE;
		}
		MonsterModeInit(hUnit, MONMODE_DEAD, &tModeChange);
		MonsterModeSet(ptGame, &tModeChange, TRUE);
		pQuest = QuestsFind(ptGame, 33);
		if (pQuest)
			((A5Q3RECORD *)pQuest->pQuestRecord)->bFreedNpcFound = 1;
		return TRUE;
	}
	return FALSE;
}

static void __fastcall A5Q3SpawnTownNpc(QUEST *pQuest, A5Q3RECORD *pQuestRecord)
{
	UNIT *hSpot;
	UNIT *hNpc;
	UNIT *hPortal;
	GAMEROOM *hRoom;
	GAMECOORD tCoord;
	PRESETFILELIST **ppCell;
	OBJINIT tInit;

	if (pQuestRecord->bTownSpotSet != 1)
		return;
	hSpot = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->dwTownSpotId);
	if (hSpot == NULL)
		return;
	tInit.hRoom = UnitGetPathRoom(hSpot);
	tInit.nX = UnitReadX(hSpot);
	tInit.nY = UnitReadY(hSpot);
	if (pQuestRecord->bTownNpcSpawned)
		return;
	hNpc = QuestsSpawnNear(pQuest->ptGame, tInit.nX, tInit.nY, tInit.hRoom, TRUE, A5Q3_TOWNNPC);
	if (hNpc == NULL)
		return;
	pQuestRecord->dwTownNpcId = UnitGetId(hNpc);
	pQuestRecord->bTownNpcSpawned = 1;
	ppCell = AiGetCell(hNpc);
	if (pQuestRecord->pTownPathInfo && pQuestRecord->pTownPathInfo->pArray && !pQuestRecord->bTownPathGiven)
	{
		pQuestRecord->bTownPathGiven = 1;
		PresetInfoDetachFirstDword(&pQuestRecord->pTownPathInfo, ppCell);
	}
	UnitGetPosition(hNpc, &tCoord);
	hRoom = RoomFindAt(UnitGetPathRoom(hNpc), tCoord.dwX, tCoord.dwY);
	if (hRoom)
	{
		hPortal = SUnitCreate(UNIT_OBJECT, 189, tCoord.dwX, tCoord.dwY, pQuest->ptGame, hRoom, 1, 1, 0);
		if (hPortal)
		{
			pQuestRecord->bTownPortalMade = 1;
			pQuestRecord->dwTownPortalId = UnitGetId(hPortal);
		}
	}
	A5Q3Sequence(pQuest);
}

static void __fastcall A5Q3RemoveNpcs(QUEST *pQuest)
{
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;
	UNIT *hObject;
	MONMODECHANGE tModeChange;

	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bTownNpcSpawned && pQuestRecord->nNpcState != 2)
	{
		hNpc = SUnitFind(pQuest->ptGame, UNIT_MONSTER, pQuestRecord->dwTownNpcId);
		if (hNpc)
		{
			if (MonsterAIHasThreats(MonsterReadThreats(hNpc)))
				MonsterAIClearThreats(pQuest->ptGame, hNpc, NULL);
			MonsterModeInit(hNpc, MONMODE_DEAD, &tModeChange);
			MonsterModeSet(pQuest->ptGame, &tModeChange, TRUE);
			DungeonRoomAddNode(UnitGetPathRoom(hNpc), UnitGetType(hNpc), pQuestRecord->dwTownNpcId);
			UnitClearCollision(hNpc);
			UnitRoomRemoveUnit(hNpc);
		}
		else
			SUnitInactiveRemoveClass(pQuest->ptGame, 1, A5Q3_TOWNNPC, 4);
		pQuestRecord->bTownNpcSpawned = 0;
	}
	if (pQuestRecord->bNpcBSpawned)
	{
		hNpc = SUnitFind(pQuest->ptGame, UNIT_MONSTER, pQuestRecord->dwNpcBId);
		if (hNpc)
		{
			if (MonsterAIHasThreats(MonsterReadThreats(hNpc)))
				MonsterAIClearThreats(pQuest->ptGame, hNpc, NULL);
			PathClearSteps(hNpc->ptPath);
			EventRemoveByType(pQuest->ptGame, hNpc, EVENT_RUN_AI, 0);
			StatsUnitSetValue(hNpc, STATS_HITPOINTS, 0, 0);
			MonsterModeInit(hNpc, MONMODE_DEAD, &tModeChange);
			tModeChange.nX = 0;
			tModeChange.nY = 0;
			MonsterModeSet(pQuest->ptGame, &tModeChange, TRUE);
			UnitRoomAddToChangedList(hNpc);
			hNpc->dwFlags0 |= 1;
			hObject = SUnitFind(pQuest->ptGame, UNIT_OBJECT, pQuestRecord->dwNpcBObjectId);
			if (hObject)
				EventAdd(pQuest->ptGame, hObject, 7, pQuest->ptGame->nFrame + 1, 0, 0);
		}
		else
			SUnitInactiveRemoveClass(pQuest->ptGame, 1, A5Q3_NPCB, 4);
		pQuestRecord->bNpcBSpawned = 0;
	}
	if (!pQuestRecord->nNpcBState)
		pQuestRecord->nNpcBState = 1;
}

static void __fastcall A5Q3Talk(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;
	MONMODECHANGE tModeChange;
	void *pRecord;
	DWORD dwBit0;
	DWORD dwBit13;
	int nNpcClass;
	int nTable;

	pRecord = PlayerReadQuestRecord(pQuest->ptGame, pqParam->hPlayer);
	dwBit0 = StepTestGridBit(pRecord, pQuest->eFilter, 0);
	dwBit13 = StepTestGridBit(pRecord, pQuest->eFilter, 13);
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (nNpcClass == A5Q3_FREEDNPC)
	{
		if (pQuest->bState == 6)
		{
			MonsterModeInit(pqParam->hEventUnit, MONMODE_DEAD, &tModeChange);
			MonsterModeSet(pqParam->ptGame, &tModeChange, TRUE);
		}
		return;
	}
	if (nNpcClass == A5Q3_NPC)
	{
		if (pQuest->bState == 4)
		{
			if (!ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_ICE) && !pQuestRecord->nIceItems)
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
			return;
		}
		if ((StepTestGridBit(pRecord, pQuest->eFilter, 0) || StepTestGridBit(pRecord, pQuest->eFilter, 15)) && !pQuestRecord->bScrollReplaced && StepTestGridBit(pRecord, 37, 8) && !StepTestGridBit(pRecord, pQuest->eFilter, 7) && !ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_SCROLL))
			QuestsNpcTable(pQuest, pqParam->pTextList, A5Q3_NPC, 5);
	}
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1))
	{
		if (nNpcClass == A5Q3_TOWNNPC)
		{
			if (StepTestGridBit(pRecord, 37, 9))
				return;
		}
		else if (nNpcClass == A5Q3_NPC && StepTestGridBit(pRecord, 37, 8))
			return;
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
		return;
	}
	if (QuestsHasPlayer(pQuest, UnitGetId(pqParam->hPlayer)) == 1)
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
		return;
	}
	if (dwBit0 == 1)
		return;
	if (pQuest->bState >= 5 && !dwBit13)
		return;
	if (!pQuest->bActive)
		return;
	nTable = sgnA5Q3NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 10)
		return;
	QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, nTable);
}

static void __fastcall A5Q3PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;

	QuestsPlayersRemove(&pQuest->tPlayers, UnitGetId(pqParam->hPlayer));
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	QuestsPlayersRemove(&pQuestRecord->tPlayers, UnitGetId(pqParam->hPlayer));
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_ICE))
		pQuestRecord->nIceItems--;
}

static void __fastcall A5Q3ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;
	void *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;
	int nLevelOld;
	int nLevelNew;
	BYTE fChanged;

	nLevelOld = pqParam->dwLevelOld;
	nLevelNew = pqParam->dwLevelNew;
	if (nLevelNew == 112)
	{
		if (pQuest->bActive && !pQuest->bState)
		{
			pQuest->bState = 1;
			A5Q3RemoveNpcs(pQuest);
		}
	}
	else if (nLevelNew == 113 || nLevelNew == 114)
	{
		if (pQuest->bActive)
		{
			fChanged = FALSE;
			if (pQuest->bState <= 2)
			{
#line 1103
				QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
				fChanged = TRUE;
			}
			if (!pQuest->bStatus)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 1, NULL, A5Q3SendStatus, TRUE);
				fChanged = TRUE;
			}
			if (fChanged)
				SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q3FlagPlayer);
			A5Q3RemoveNpcs(pQuest);
		}
	}
	if (nLevelOld == 109)
	{
		QuestsPlayerLeft(pQuest, pqParam);
		if (pQuest->bState == 2)
		{
			hPlayer = pqParam->hPlayer;
			ptGame = pqParam->ptGame;
			pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
			if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
				return;
			if (StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
				return;
#line 1132
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
			if (!pQuest->bStatus)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 1, NULL, A5Q3SendStatus, TRUE);
			}
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, NULL, A5Q3FlagPlayer);
		}
	}
	if (nLevelNew >= 121 && nLevelNew <= 124 && pQuest->bActive && pQuest->bState < 5)
	{
		SUnitIterate(pqParam->ptGame, UNIT_PLAYER, pqParam->hEventUnit, A5Q3FlagSeen);
		pQuest->bState = 6;
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		pQuestRecord->nNpcState = 2;
		if (!pQuestRecord->nNpcBState)
			pQuestRecord->nNpcBState = 1;
	}
}

void __fastcall A5Q3Init(QUEST *pQuest)
{
	A5Q3RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[10] = A5Q3PlayerLeft;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A5Q3ChangedLevel;
	pQuest->pCallback[0] = A5Q3Talk;
	pQuest->pCallback[2] = A5Q3Activate;
	pQuest->pCallback[11] = A5Q3NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A5Q3PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A5Q3PlayerJoined;
	pQuest->ptNpcTables = sgtA5Q3Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 1480
	pQuestRecord = (A5Q3RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A5Q3RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	pQuest->eFilter = 37;
	pQuest->pStatusFilter = A5Q3StatusFilter;
	pQuest->bDoneStateMin = 5;
	pQuest->pActiveFilter = A5Q3Active;
	pQuest->pSequence = A5Q3Sequence;
	pQuest->dwNextQuestId = 34;
	memset(pQuestRecord, 0, sizeof(A5Q3RECORD));
	QuestsPlayersClear(&pQuestRecord->tPlayers);
	pQuestRecord->nNpcState = 0;
	pQuestRecord->nNpcBState = 0;
}

BOOL __fastcall A5Q3FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (StepTestGridBit(pRecord, 37, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 37, 1) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 37, 13) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 37, 14);
	QuestsSendFlagInAct(hUnit, 33, 0);
	return FALSE;
}

void __fastcall A5Q3PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;
	void *pRecord;
	GAME *ptGame;
	UNIT *hPlayer;

	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (ITEMSFindByType(pQuest->ptGame, pqParam->hPlayer, A5Q3_CODE_ICE))
		pQuestRecord->nIceItems = 1;
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (!StepTestGridBit(pRecord, pQuest->eFilter, 0) && !StepTestGridBit(pRecord, pQuest->eFilter, 15))
	{
		if (!pQuest->bActive)
			return;
		if (StepTestGridBit(pRecord, pQuest->eFilter, 3))
		{
			pQuest->bState = 3;
			pQuest->bStatus = 1;
		}
		else if (StepTestGridBit(pRecord, pQuest->eFilter, 2))
		{
			pQuest->bState = 2;
			pQuest->bStatus = 1;
		}
		if (pQuestRecord->nIceItems)
		{
			pQuest->bState = 3;
			pQuest->bStatus = 4;
		}
		return;
	}
	pQuestRecord->nNpcState = 2;
	pQuestRecord->nNpcBState = 1;
}

void __fastcall A5Q3PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUEST *pNextQuest;
	void *pRecord;
	GAME *ptGame;
	UNIT *hPlayer;

	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_ICE))
		((A5Q3RECORD *)pQuest->pQuestRecord)->nIceItems++;
	if (!pQuest->bActive || pQuest->bState >= 5)
	{
		pNextQuest = QuestsFind(pQuest->ptGame, 34);
		if (pNextQuest && pNextQuest->bActive)
		{
			hPlayer = pqParam->hPlayer;
			ptGame = pqParam->ptGame;
			pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
			if (!StepTestGridBit(pRecord, 37, 1) && !StepTestGridBit(pRecord, 37, 6) && !StepTestGridBit(pRecord, 37, 0))
				QuestRecordSetBit(pRecord, 38, 14);
		}
	}
}

BYTE __fastcall A5Q3StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	A5Q3RECORD *pQuestRecord;
	WORD wParty;
	BOOL fCarried;

	*pbStatus = 0;
	if (StepTestGridBit(pPlayerRecord, 37, 0))
		return TRUE;
	if (!StepTestGridBit(pPlayerRecord, 37, 1) && !StepTestGridBit(pPlayerRecord, 37, 13))
	{
		if (!pQuest->bActive)
			return TRUE;
		fCarried = FALSE;
		if (ITEMSFindByType(pQuest->ptGame, hPlayer, A5Q3_CODE_ICE))
			fCarried = TRUE;
		else
		{
			pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
			wParty = SUnitGetParty(hPlayer);
			if (wParty != 65535)
			{
				pQuestRecord->bPartyHasItem = 0;
				PartyForEach(pQuest->ptGame, wParty, A5Q3PartyHasItem, NULL);
				if (pQuestRecord->bPartyHasItem)
					fCarried = TRUE;
			}
		}
		if (fCarried)
		{
			*pbStatus = 4;
			return TRUE;
		}
		if (StepTestGridBit(pPlayerRecord, 37, 14))
		{
			*pbStatus = 12;
			return TRUE;
		}
		if (pQuest->bState >= 5)
			return TRUE;
		*pbStatus = pQuest->bStatus;
		return TRUE;
	}
	if (StepTestGridBit(pPlayerRecord, pQuest->eFilter, 8) && !StepTestGridBit(pPlayerRecord, pQuest->eFilter, 9))
	{
		*pbStatus = 6;
		return TRUE;
	}
	if (!StepTestGridBit(pPlayerRecord, pQuest->eFilter, 8))
	{
		*pbStatus = 5;
		return TRUE;
	}
	*pbStatus = 13;
	return TRUE;
}

void __fastcall A5Q3ObjInitTownSpot(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptInit->ptGame, 33);
	if (pQuest)
	{
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		pQuestRecord->dwTownSpotId = UnitGetId(ptInit->hObject);
		pQuestRecord->bTownSpotSet = 1;
		pQuestRecord->nTownSpotX = ptInit->nX;
		pQuestRecord->nTownSpotY = ptInit->nY;
		switch (pQuestRecord->nNpcState)
		{
		case 2:
			A5Q3Sequence(pQuest);
			if (!pQuestRecord->bTownNpcSpawned)
			{
				hNpc = QuestsSpawnNear(ptInit->ptGame, ptInit->nX, ptInit->nY, ptInit->hRoom, TRUE, A5Q3_TOWNNPC);
				if (hNpc)
				{
					pQuestRecord->dwTownNpcId = UnitGetId(hNpc);
					pQuestRecord->bTownNpcSpawned = 1;
					A5Q3GivePath(&pQuestRecord->pTownPathInfo, &pQuestRecord->bTownPathGiven, AiGetCell(hNpc));
				}
			}
			break;
		}
	}
	A5Q4AddPortalEvent(ptInit->ptGame, ptInit->hObject);
}

void __fastcall A5Q3MakeEntrance(GAME *ptGame, UNIT *hObject)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hEntrance;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL)
		return;
	if (!pQuest->bActive)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bEntranceMade)
		return;
	hEntrance = SUnitCreate(UNIT_OBJECT, 558, UnitReadX(hObject), UnitReadY(hObject), ptGame, UnitGetPathRoom(hObject), 1, 0, 0);
	if (hEntrance)
	{
		hEntrance->dwFlags0 |= 50331648;
		pQuestRecord->bEntranceMade = 1;
		pQuestRecord->dwEntranceId = UnitGetId(hEntrance);
		return;
	}
	EventAdd(pQuest->ptGame, hObject, 7, pQuest->ptGame->nFrame + 25, 0, 0);
}

void __fastcall A5Q3ObjInitEntrance(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 33);
	if (pQuest == NULL)
		return;
	if (!pQuest->bActive)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	pQuestRecord->dwEntranceSpotId = UnitGetId(ptInit->hObject);
	if (!pQuestRecord->bEntranceMade)
		EventAdd(pQuest->ptGame, ptInit->hObject, 7, pQuest->ptGame->nFrame + 25, 0, 0);
}

void __fastcall A5Q3ObjInitNpc(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptInit->ptGame, 33);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	pQuestRecord->dwNpcBObjectId = UnitGetId(ptInit->hObject);
	if (pQuestRecord->nNpcBState)
		return;
	if (pQuestRecord->bNpcBSpawned)
		return;
	hNpc = QuestsSpawnNear(ptInit->ptGame, ptInit->nX, ptInit->nY, ptInit->hRoom, TRUE, A5Q3_NPCB);
	if (hNpc)
	{
		pQuestRecord->dwNpcBId = UnitGetId(hNpc);
		pQuestRecord->bNpcBSpawned = 1;
		A5Q3GivePath(&pQuestRecord->pNpcBPathInfo, &pQuestRecord->bNpcBPathGiven, AiGetCell(hNpc));
	}
}

void __fastcall A5Q3ObjInitMonster(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hMonster;
	int nClass;

	pQuest = QuestsFind(ptInit->ptGame, 33);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->nNpcBState != 1)
		return;
	if (pQuestRecord->bMonsterSpawned)
		return;
	nClass = sgptDataTables->pwSuperUniqueLookup[60];
	nClass = MonsterTblsGetPresetId(2, nClass);
	hMonster = MonsterSpawnClass(ptInit->ptGame, ptInit->hRoom, nClass, ptInit->nX, ptInit->nY, 1);
	if (hMonster)
	{
		pQuestRecord->dwMonsterId = UnitGetId(hMonster);
		pQuestRecord->bMonsterSpawned = 1;
	}
}

void __fastcall A5Q3PortalStep(QUEST *pQuest, UNIT *hPortal)
{
	A5Q3RECORD *pQuestRecord;

	switch (UnitGetMode(hPortal))
	{
	case OBJMODE_OPERATING:
		UnitSetMode(hPortal, 2);
		break;
	case OBJMODE_OPENED:
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		if (DungeonRoomGetLevelId(UnitGetPathRoom(hPortal)) == 109)
		{
			if (++pQuestRecord->nTownPortalTicks > 5)
				pQuestRecord->bTownPortalClosing = 1;
			if (pQuestRecord->bTownPortalClosing)
				UnitSetMode(hPortal, 3);
		}
		else if (pQuestRecord->bPortalClosing)
			UnitSetMode(hPortal, 3);
		break;
	case OBJMODE_SPECIAL1:
		UnitSetMode(hPortal, 4);
		break;
	}
	EventAdd(pQuest->ptGame, hPortal, 7, pQuest->ptGame->nFrame + 25, 0, 0);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0058a7d0), and the line numbers of the file are 1.10's */
BOOL __fastcall A5Q3GetPortalSpot(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest && pQuest->bActive)
	{
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		if (pQuestRecord->bTownPortalMade && !pQuestRecord->bTownPortalClosing)
		{
			ptCoord->dwX = pQuestRecord->tTownPortalSpot.dwX;
			ptCoord->dwY = pQuestRecord->tTownPortalSpot.dwY;
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall A5Q3CreateObject(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	UNIT *hPortal;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest)
	{
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		if (pQuestRecord->bPortalMade)
			return TRUE;
		if (pQuestRecord->nNpcState)
		{
			hRoom = RoomFindAt(UnitGetPathRoom(hUnit), pQuestRecord->tPortalSpot.dwX, pQuestRecord->tPortalSpot.dwY);
			if (hRoom == NULL)
			{
				pQuestRecord->tPortalSpot.dwX += 3;
				pQuestRecord->tPortalSpot.dwY += 3;
				return FALSE;
			}
			hPortal = SUnitCreate(UNIT_OBJECT, 189, pQuestRecord->tPortalSpot.dwX, pQuestRecord->tPortalSpot.dwY, ptGame, hRoom, 1, 1, 0);
			if (hPortal)
			{
				pQuestRecord->bPortalMade = 1;
				pQuestRecord->dwPortalId = UnitGetId(hPortal);
				return TRUE;
			}
		}
	}
	return FALSE;
}

BOOL __fastcall A5Q3GetObjectSpot(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL)
		return FALSE;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->nNpcState)
		return FALSE;
	if (!pQuestRecord->bPortalMade)
	{
		UnitGetPosition(hUnit, ptCoord);
		return TRUE;
	}
	*ptCoord = pQuestRecord->tPortalSpot;
	return TRUE;
}

BOOL __fastcall A5Q3SetSpot(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL)
		return FALSE;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	UnitGetPosition(hUnit, &pQuestRecord->tPortalSpot);
	pQuestRecord->bPortalSpotSet = 1;
	return TRUE;
}

void __fastcall A5Q3UnitArrived(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest)
	{
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		pQuestRecord->bPortalClosing = 1;
		pQuestRecord->nNpcState = 2;
		A5Q3SpawnTownNpc(pQuest, pQuestRecord);
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0058a9b0), and the line numbers of the file are 1.10's */
void __fastcall A5Q3CloseTownPortal(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL)
		return;
	((A5Q3RECORD *)pQuest->pQuestRecord)->bTownPortalClosing = 1;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0058a9d0) */
BOOL __fastcall A5Q3IsNpcInTown(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL)
		return FALSE;
	return ((A5Q3RECORD *)pQuest->pQuestRecord)->bNpcInTown != 0;
}

BOOL __fastcall A5Q3TestWaiting(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL)
		return FALSE;
	return ((A5Q3RECORD *)pQuest->pQuestRecord)->nNpcState == 0;
}

void __fastcall A5Q3NpcSeen(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL)
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bStatus >= 2)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A5Q3SendStatus, TRUE);
}

void __fastcall A5Q3ObjInitFrozenNpc(OBJINIT *ptInit)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 33);
	if (pQuest == NULL)
		return;
	((A5Q3RECORD *)pQuest->pQuestRecord)->dwFrozenNpcId = UnitGetId(ptInit->hObject);
	if (!pQuest->bActive)
		return;
	if (pQuest->bStatus >= 2)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A5Q3SendStatus, TRUE);
}

BOOL __fastcall A5Q3OperateFrozenNpc(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	void *pRecord;
	GAME *ptGame;

	pQuest = QuestsFind(pObjectParam->ptGame, 33);
	if (pQuest == NULL)
		return FALSE;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (!ITEMSFindByType(pObjectParam->ptGame, pObjectParam->hPlayer, A5Q3_CODE_ICE))
	{
		QuestsSendUnitMessage(pObjectParam->hPlayer, pObjectParam->hObject, 20131);
		if (pQuest->bStatus == 1)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 3, NULL, A5Q3SendStatus, TRUE);
		}
	}
	else
	{
		ptGame = pObjectParam->ptGame;
		pRecord = PlayerReadQuestRecord(ptGame, pObjectParam->hPlayer);
		if (!StepTestGridBit(pRecord, pQuest->eFilter, 0) && !StepTestGridBit(pRecord, pQuest->eFilter, 1) && ITEMSFindByType(pObjectParam->ptGame, pObjectParam->hPlayer, A5Q3_CODE_ICE))
		{
			pQuestRecord->nIceItems--;
			QuestsRemoveItem(pObjectParam->ptGame, pObjectParam->hPlayer, A5Q3_CODE_ICE);
#line 1999
			QuestsSetState(pQuest, 5, D2_THIS_FILE, __LINE__);
			pQuestRecord->nNpcState = 1;
			QuestRecordSetBit(pRecord, 37, 13);
			QuestRecordSetBit(pRecord, 37, 1);
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 5, NULL, A5Q3SendStatus, TRUE);
			QuestsSetAll(pQuest->ptGame, 16);
			SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hPlayer, A5Q3FlagParty);
			SUnitIterate(pObjectParam->ptGame, UNIT_PLAYER, pObjectParam->hPlayer, A5Q3FlagSeen);
			if (!pQuestRecord->bTimerPending)
			{
				pQuestRecord->bTimerPending = 1;
				pQuestRecord->nThawX = UnitReadX(pObjectParam->hObject);
				pQuestRecord->nThawY = UnitReadY(pObjectParam->hObject);
				QuestsAddTimer(pQuest, A5Q3Timer, 1);
				DungeonRoomSetHold(UnitGetPathRoom(pObjectParam->hObject), FALSE);
			}
		}
	}
	return FALSE;
}

BOOL __fastcall A5Q3FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	void *pRecord;
	WORD wParty;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecord, 37, 13))
		return FALSE;
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A5Q3CreditPartyMember, NULL);
	return FALSE;
}

BYTE __fastcall A5Q3Timer(GAME *ptGame, QUEST *pQuest)
{
	A5Q3RECORD *pQuestRecord;
	UNIT *hFrozen;
	UNIT *hNpc;

	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->bFreedNpcSpawned)
	{
		hFrozen = SUnitFind(ptGame, UNIT_OBJECT, pQuestRecord->dwFrozenNpcId);
		if (pQuestRecord->nThawStep == 0)
		{
			if (hFrozen)
			{
				UnitSetMode(hFrozen, 2);
				UnitClearCollision(hFrozen);
			}
			pQuestRecord->nThawStep = 1;
		}
		else if (pQuestRecord->nThawStep == 1)
		{
			pQuestRecord->nThawStep = 2;
			if (hFrozen)
			{
				hNpc = QuestsSpawnNear(ptGame, pQuestRecord->nThawX, pQuestRecord->nThawY, UnitGetPathRoom(hFrozen), TRUE, A5Q3_FREEDNPC);
				if (hNpc)
				{
					DungeonRoomAddNode(UnitGetPathRoom(hFrozen), UnitGetType(hFrozen), UnitGetId(hFrozen));
					UnitRoomRemoveUnit(hFrozen);
					A5Q3GivePath(&pQuestRecord->pTownPathInfo, &pQuestRecord->bTownPathGiven, AiGetCell(hNpc));
					pQuestRecord->dwFreedNpcId = UnitGetId(hNpc);
					pQuestRecord->bFreedNpcSpawned = 1;
					A5Q3Sequence(pQuest);
					pQuestRecord->bTimerPending = 0;
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

void __fastcall A5Q3ObjectPreset(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pSource)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (pSource == NULL)
		return;
	pQuestRecord->pTownPathInfo = PresetFileListClone(pQuest->ptGame->pMemPool, pSource);
	if (!pQuestRecord->bTownNpcSpawned)
		return;
	hNpc = SUnitFind(pQuest->ptGame, UNIT_MONSTER, pQuestRecord->dwTownNpcId);
	if (hNpc && pQuestRecord->pTownPathInfo && pQuestRecord->pTownPathInfo->pArray && !pQuestRecord->bTownPathGiven)
	{
		PresetInfoDetachFirstDword(&pQuestRecord->pTownPathInfo, AiGetCell(hNpc));
		pQuestRecord->bTownPathGiven = 1;
	}
}

void __fastcall A5Q3ObjectPresetB(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pSource)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest == NULL || pSource == NULL)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	pQuestRecord->pNpcBPathInfo = PresetFileListClone(pQuest->ptGame->pMemPool, pSource);
	if (!pQuestRecord->bNpcBSpawned)
		return;
	hNpc = SUnitFind(pQuest->ptGame, UNIT_MONSTER, pQuestRecord->dwNpcBId);
	if (hNpc && pQuestRecord->pNpcBPathInfo && pQuestRecord->pNpcBPathInfo->pArray && !pQuestRecord->bNpcBPathGiven)
	{
		PresetInfoDetachFirstDword(&pQuestRecord->pNpcBPathInfo, AiGetCell(hNpc));
		pQuestRecord->bNpcBPathGiven = 1;
	}
}
