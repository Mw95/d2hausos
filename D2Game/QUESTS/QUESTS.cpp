/* The statement logic of QuestsOfferFigurineMonster, QuestsUnitKilled (its lookup), QuestsRemoveTimer, QuestsIsAndarielKilled and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\QUESTS\\QUESTS.CPP"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/Items.h"
#include "../ITEMS/ItemMode.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterRead.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlrIntro.h"
#include "../PLAYER/PlrMsg.h"
#include "QUESTS.h"
#include "a1q1.h"
#include "a1q2.h"
#include "a1q3.h"
#include "a1q4.h"
#include "a1q5.h"
#include "a1q6.h"
#include "a2q0.h"
#include "a2q1.h"
#include "a2q2.h"
#include "a2q3.h"
#include "a2q4.h"
#include "a2q5.h"
#include "a2q6.h"
#include "a2q7.h"
#include "a2q8.h"
#include "a3q0.h"
#include "a3q1.h"
#include "a3q2.h"
#include "a3q3.h"
#include "a3q4.h"
#include "a3q5.h"
#include "a3q6.h"
#include "a3q7.h"
#include "a4q1.h"
#include "a4q2.h"
#include "a4q3.h"
#include "../UNIT/SUnit.h"
#include "../AI/AiGeneral.h"
#include "a5q1.h"
#include "a5q2.h"
#include "a5q3.h"
#include "a5q4.h"
#include "a5q5.h"
#include "a5q6.h"
#include "../MONSTER/MonsterSpawn.h"

static void __fastcall QuestsUnitCallback(QUESTPARAM *pqParam  , BYTE fForce);

static void __fastcall QuestsCallback(QUESTPARAM *pqParam  , BYTE fForce, BYTE fSameAct);

struct QUESTINITROW
{
 	PFNQUESTINIT	pQuestInit;
 	BYTE		bAct;
 	BYTE		unobserved_05[3];
 	DWORD		field_08;
 	BYTE		bNoReset;
 	BYTE		unobserved_0d[3];
 	int			nQuestId;
 	int			nRecordWord;
};
typedef struct QUESTINITROW QUESTINITROW;

struct QUESTINTROROW
{
 	PFNQUESTINIT	pQuestInit;
 	BYTE		bAct;
 	BYTE		unobserved_05[3];
};
typedef struct QUESTINTROROW QUESTINTROROW;

#pragma pack(push, 1)
struct QUESTSTATUSMSG
{
	BYTE		bCmd;
	BYTE		abStatus[MAX_QUEST_STATUS];
};
struct QUESTLISTMSG
{
	BYTE		bCmd;
	BYTE		abQuests[37];
};
struct QUESTRECORDMSG
{
	BYTE		bCmd;
	BYTE		abRecord[96];
};
struct QUESTFLAGMSG
{
	BYTE		bCmd;
	BYTE		bValue;
};
#pragma pack(pop)
typedef struct QUESTSTATUSMSG QUESTSTATUSMSG;
typedef struct QUESTLISTMSG QUESTLISTMSG;
typedef struct QUESTRECORDMSG QUESTRECORDMSG;
typedef struct QUESTFLAGMSG QUESTFLAGMSG;

#define QUEST_CODE_SHAFT		543585133
#define QUEST_CODE_AMULET		544237942
#define QUEST_CODE_BOX		544763746
#define QUEST_CODE_EYE		544826737
#define QUEST_CODE_HEART		544368753
#define QUEST_CODE_BRAIN		544367217
#define QUEST_CODE_FLAIL1		540108401
#define QUEST_CODE_FLAIL2		540173937
#define QUEST_CODE_RING			544106866
#define QUEST_CODE_BKD			543452002
#define QUEST_CODE_TRS			544436852

static BYTE sgbQuestGate = 1;

static QUESTINITROW sgQuestInit[36] =
{
	{ QuestsInitWarriv,      0, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 0, 0 },
	{ A1Q1Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 1, 1 },
	{ A1Q2Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 2, 2 },
	{ A1Q3Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 3, 3 },
	{ A1Q4Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 4, 4 },
	{ A1Q5Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 5, 5 },
	{ A1Q6Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 6, 6 },
	{ A2Q0Init,         1, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 7, 8 },
	{ A2Q1Init,         1, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 8, 9 },
	{ A2Q2Init,         1, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 9, 10 },
	{ A2Q3Init,         1, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 10, 11 },
	{ A2Q4Init,         1, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 11, 12 },
	{ A2Q5Init,         1, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 12, 13 },
	{ A2Q6Init,         1, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 13, 14 },
	{ A2Q7Init,         1, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 26, 30 },
	{ A2Q8Init,         1, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 27, 31 },
	{ A3Q0Init,         2, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 14, 16 },
	{ A3Q1Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 15, 17 },
	{ A3Q2Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 16, 18 },
	{ A3Q3Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 17, 19 },
	{ A3Q4Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 18, 20 },
	{ A3Q5Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 19, 21 },
	{ A3Q6Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 20, 22 },
	{ A3Q7Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 28, 32 },
	{ A4Q0Init,         3, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 21, 24 },
	{ A4Q1Init,         3, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 22, 25 },
	{ A4Q2Init,         3, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 23, 26 },
	{ A4Q3Init,         3, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 24, 27 },
	{ A1Q6NaviInit,   0, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 25, 29 },
	{ QuestsFXInit,     3, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 29, 33 },
	{ A5Q1Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 31, 35 },
	{ A5Q2Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 32, 36 },
	{ A5Q3Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 33, 37 },
	{ A5Q4Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 34, 38 },
	{ A5Q5Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 35, 39 },
	{ A5Q6Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 36, 40 },
};
static int sgnQuestInit = 36;
static QUESTINTROROW sgQuestIntro[4] =
{
	{ QuestsIntroInit,  0, { 0, 0, 0 } },
	{ A1Q6IntroInit,    1, { 0, 0, 0 } },
	{ A2Q8IntroInit,    2, { 0, 0, 0 } },
	{ A5Q0Init,         4, { 0, 0, 0 } },
};
static int sgnQuestIntro = 4;
static int sgnQuestNpcsAct2[6] = { 148, 154, 150, 147, 155, 265 };
static int sgnQuestNpcsAct3[11] =
	{ 175, 176, 177, 178, 202, 200, 210, 201, 198, 199, 244 };
static int sgnQuestNpcsAct4[7] = { 245, 252, 253, 254, 255, 264, 297 };
static int sgnQuestNpcsAct5[7] = { 520, 521, 511, 512, 513, 514, 515 };
static DWORD sgdwQuestDebug;

#define UnitGetPlayerInfo(hUnit)	UnitGetPlrInfo(hUnit)

void __fastcall QuestsFreeUnitLinks(GAME *ptGame  , QUESTLINK *pHead)
{
	QUESTLINK *pNext;

	while (pHead)
	{
		pNext = pHead->pNext;
#line 71
		D2FREEPOOL(ptGame->pMemPool, pHead);
		pHead = pNext;
	}
}

static __inline BOOL QuestsLinkUnit(GAME *ptGame, UNIT *hUnit  , QUEST *pQuest)
{
	QUESTLINK *pHead;

	pHead = hUnit->pQuestLinks;
#line 83
	D2ASSERT(hUnit);
	for (; pHead && pHead->pQuest; pHead = pHead->pNext)
	{
		if (pHead->pQuest == pQuest)
			return FALSE;
	}
#line 95
	pHead = (QUESTLINK *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(QUESTLINK));
	pHead->pQuest = pQuest;
	pHead->pNext = hUnit->pQuestLinks;
	hUnit->pQuestLinks = pHead;
	return TRUE;
}

QUEST * __fastcall QuestsFind(GAME *ptGame  , int nId  )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;

	pQuestHead = ptGame->pQuestHead;
#line 110
	D2ASSERT(nId >= 0);
	if (pQuestHead == NULL)
		return NULL;
	pQuest = pQuestHead->pQuestList;
	if (pQuest == NULL)
		return NULL;
	do
	{
		if (pQuest->Id == nId)
			return pQuest;
		pQuest = pQuest->pNext;
	} while (pQuest != NULL);
	return NULL;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00543690) */
QUEST * __fastcall QuestsFindOfUnit(UNIT *hUnit, int nId)
{
	QUESTLINK *pLink;

	for (pLink = hUnit->pQuestLinks; pLink && pLink->pQuest; pLink = pLink->pNext)
	{
		if (pLink->pQuest->Id == nId)
			return pLink->pQuest;
	}
	return NULL;
}

void __fastcall QuestsAttachLevelQuest(GAME *ptGame  , UNIT *hUnit , GAMEROOM *hRoom, BOOL fAttach)
{
	int nLevelId;
	LEVELDATAREC *ptLevel;
	BYTE bQuest;

	nLevelId = DungeonRoomGetLevelId(hRoom);
	if (!nLevelId)
		return;
	ptLevel = LvlTblsGetLevelData(nLevelId);
	bQuest = ptLevel->Quest;
	if (!bQuest)
		return;
	if (fAttach)
	{
		if (!QuestsAttachUnit(ptGame, hUnit, ptLevel->Quest) && sgdwQuestDebug)
			PlrMsgSendChatAll(ptGame, "Error attaching to unit", 4);
	}
	else
	{
		if (QuestsAttachUnit(ptGame, hUnit, ptLevel->Quest) == TRUE && sgdwQuestDebug)
			PlrMsgSendChatAll(ptGame, "Error attaching to unit", 4);
	}
}

BOOL __fastcall QuestsAttachUnit(GAME *ptGame  , UNIT *hUnit , int nQuest  )
{
	QUEST *pQuest;
	DWORD dwType;

#line 215
	D2ASSERT(nQuest >= 0);
	pQuest = QuestsFind(ptGame, nQuest);
	if (pQuest)
	{
		dwType = UnitGetType(hUnit);
		if (nQuest == 4)
		{
			if (dwType == 2 && UnitGetClass(hUnit) == 61)
				A1Q4UnitAttached(ptGame, pQuest, hUnit);
		}
		else if (nQuest == 8)
		{
			void __fastcall A2Q1UnitAttached(GAME *ptGame, QUEST *pQuest, UNIT *hUnit);

			if (dwType == UNIT_MONSTER && UnitGetClass(hUnit) == 229)
				A2Q1UnitAttached(ptGame, pQuest, hUnit);
		}
		else if (nQuest == 12)
		{
			void __fastcall A2Q5UnitAttached(GAME *ptGame, QUEST *pQuest, UNIT *hUnit);

			if (dwType == UNIT_MONSTER && UnitGetClass(hUnit) == 250)
				A2Q5UnitAttached(ptGame, pQuest, hUnit);
		}
		return QuestsLinkUnit(ptGame, hUnit, pQuest);
	}
	ErrorManagerLog("Invalid questinfo for item\n");
	return FALSE;
}

void __fastcall QuestsNpcTable(QUEST *pQuest  , void *pArg, int nNpcClass, int nIndex)
{
	const QUESTNPCTABLE *ptTable;
	const struct QUESTNPCENTRY *ptEntry;
	DWORD dwFlag;
	int i;

	ptTable = pQuest->ptNpcTables;
	for (i = 0; i < ptTable[nIndex].nCount; i++)
	{
		ptEntry = &ptTable[nIndex].tEntry[i];
		if (ptEntry->nNpcClass == nNpcClass)
		{
			dwFlag = ptEntry->dwFlag;
			if (dwFlag == 1)
				dwFlag = 0;
			TextListInsert(pArg, ptEntry->wArg, dwFlag);
		}
	}
}

void __fastcall QuestsInit(GAME *ptGame  )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;
	QUEST *pList;
	DWORD dwSeed;
	int Index;
	int nId;
	BYTE bAct;

	pList = NULL;
	pQuest = NULL;
	for (Index = 0; Index < sgnQuestInit; Index++)
	{
#line 392
		pQuest = (QUEST *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(QUEST));
		bAct = sgQuestInit[Index].bAct;
		nId = sgQuestInit[Index].nQuestId;
		memset(pQuest, 0, sizeof(QUEST));
		pQuest->Id = nId;
		pQuest->ptGame = ptGame;
		pQuest->bCallbacksEnabled = 0;
		pQuest->bStatus = 0;
		pQuest->bActive = 1;
		pQuest->bAct = bAct;
		pQuest->tPlayers.wCount = 0;
		pQuest->pNext = pList;
		pList = pQuest;
		if (sgQuestInit[Index].pQuestInit)
		{
#line 398
			D2ASSERTCODE(sgQuestInit[Index].pQuestInit);
			sgQuestInit[Index].pQuestInit(pQuest);
		}
	}
	for (Index = 0; Index < sgnQuestIntro; Index++)
	{
#line 404
		pQuest = (QUEST *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(QUEST));
		memset(pQuest, 0, sizeof(QUEST));
		pQuest->Id = Index + 37;
		pQuest->ptGame = ptGame;
		pQuest->bCallbacksEnabled = 1;
		pQuest->bStatus = 0;
		pQuest->bActive = 0;
		pQuest->bAct = sgQuestIntro[Index].bAct;
		pQuest->pNext = pList;
		pList = pQuest;
		if (sgQuestIntro[Index].pQuestInit)
		{
#line 416
			D2ASSERTCODE(sgQuestIntro[Index].pQuestInit);
			sgQuestIntro[Index].pQuestInit(pQuest);
		}
	}
#line 421
	pQuestHead = (QUESTHEAD *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(QUESTHEAD));
	pQuestHead->pQuestList = pQuest;
	pQuestHead->bPickedSet = FALSE;
	pQuestHead->pTimers = NULL;
	pQuestHead->dwTick = 0;
	SeedInit(&pQuestHead->tSeed);
	dwSeed = SeedStep(&ptGame->tSeed);
	SeedSet(&pQuestHead->tSeed, dwSeed);
	pQuestHead->bExecuting = FALSE;
	pQuestHead->pQuestRecord = QuestRecordNew(ptGame->pMemPool);
	ptGame->pQuestHead = pQuestHead;
}

void __fastcall QuestsFree(GAME *ptGame  )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;
	QUEST *pNext;
	QUESTTIMER *pTimer;
	QUESTTIMER *pTimerNext;

	pQuestHead = ptGame->pQuestHead;
	if (pQuestHead == NULL)
		return;
	pQuest = pQuestHead->pQuestList;
	while (pQuest)
	{
		pNext = pQuest->pNext;
		if (pQuest->pQuestRecord)
		{
#line 466
			D2FREEPOOL(ptGame->pMemPool, pQuest->pQuestRecord);
		}
#line 468
		D2FREEPOOL(ptGame->pMemPool, pQuest);
		pQuest = pNext;
	}
	pTimer = pQuestHead->pTimers;
	while (pTimer)
	{
		pTimerNext = pTimer->pNext;
#line 475
		D2FREEPOOL(ptGame->pMemPool, pTimer);
		pTimer = pTimerNext;
	}
	QuestRecordFree(ptGame->pMemPool, pQuestHead->pQuestRecord);
#line 479
	D2FREEPOOL(ptGame->pMemPool, pQuestHead);
}

D2SEED * __fastcall QuestsGetSeed(GAME *ptGame  )
{
	QUESTHEAD *pQuestHead;

	pQuestHead = ptGame->pQuestHead;
	if (pQuestHead)
		return &pQuestHead->tSeed;
#line 494
	D2ASSERT(pQuestHead != NULL);
	return &pQuestHead->tSeed;
}

__inline int SuperUniqueGetNumber(int nRow)
{
	if (nRow < 0 || nRow >= sgptDataTables->nNumSuperUniques)
		return -1;
	return sgptDataTables->ptSuperUniquesTxt[nRow].hcIdx;
}

void __fastcall QuestsUnitKilled(GAME *ptGame  , UNIT *hUnit , UNIT *hKiller)
{
	QUESTPARAM tParam;
	CLIENT *ptClient;
	DWORD dwOwnerId;
	DWORD dwOwnerType;
	BYTE fForce;

	if (hUnit->pQuestLinks == NULL)
		return;
	if (ptGame->bGameType == 3 && hKiller == NULL)
	{
		ptClient = ClientsGetFirst(ptGame);
		if (ptClient)
			hKiller = ClientGetPlayerUnit(ptClient, FALSE);
	}
	tParam.ptGame = ptGame;
	tParam.eCallback = 8;
	tParam.hEventUnit = hUnit;
	if (UnitGetType(hKiller) == UNIT_PLAYER)
		tParam.hPlayer = hKiller;
	else
	{
		tParam.hPlayer = NULL;
		if (UnitGetType(hKiller) == UNIT_MONSTER)
		{
			AiGetOwnerId(hKiller, &dwOwnerId, &dwOwnerType);
			if (dwOwnerType == UNIT_PLAYER)
				tParam.hPlayer = SUnitFind(ptGame, UNIT_PLAYER, dwOwnerId);
		}
	}
	fForce = FALSE;
	if (MonsterUniqueTestFlags(hUnit, MONUNIQUE_SUPER))
	{
		switch (SuperUniqueGetNumber(MonsterUnitGetSuperUnique(hUnit)))
		{
		case 26:
		case 27:
		case 29:
		case 36:
		case 37:
		case 38:
		case 39:
		case 42:
		case 43:
		case 44:
		case 45:
		case 60:
			fForce = TRUE;
			break;
		}
	}
	switch ((DWORD)UnitGetClass(hUnit))
	{
	case 242:
	case 243:
	case 391:
	case 544:
		fForce = TRUE;
		break;
	}
	QuestsUnitCallback(&tParam, fForce);
}

static void __fastcall QuestsUnitCallback(QUESTPARAM *pqParam  , BYTE fForce)
{
	UNIT *hUnit = pqParam->hEventUnit;

	for (QUESTLINK *pHead = hUnit->pQuestLinks; pHead; pHead = pHead->pNext)
	{
		if (pHead->pQuest->pCallback[pqParam->eCallback])
		{
			if (pHead->pQuest->bCallbacksEnabled == 1 || fForce)
			{
#line 561
				D2ASSERTCODE(pHead->pQuest->pCallback[pqParam->eCallback]);
				pHead->pQuest->pCallback[pqParam->eCallback](pHead->pQuest, pqParam);
			}
		}
	}
}

void __fastcall QuestsLevelChange(GAME *ptGame  , DWORD dwLevelOld, DWORD dwLevelNew, UNIT *hUnit  )
{
	QUESTPARAM tParam;

	tParam.ptGame = ptGame;
	tParam.eCallback = 3;
	tParam.dwLevelNew = dwLevelNew;
	tParam.dwLevelOld = dwLevelOld;
	tParam.hPlayer = hUnit;
	QuestsCallback(&tParam, TRUE, FALSE);
}

static void __fastcall QuestsCallback(QUESTPARAM *pqParam  , BYTE fForce, BYTE fSameAct)
{
	QUEST *pQuest;
	GAMEROOM *hRoom;
	BYTE bAct;

	if (pqParam->ptGame->pQuestHead == NULL)
		return;
	pQuest = pqParam->ptGame->pQuestHead->pQuestList;
	bAct = 255;
	if (fSameAct == TRUE)
	{
		hRoom = UnitGetPathRoom(pqParam->hPlayer);
		if (hRoom)
			bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	}
	for (; pQuest; pQuest = pQuest->pNext)
	{
		if (pQuest->pCallback[pqParam->eCallback] && (fForce || pQuest->bCallbacksEnabled == 1) && (bAct == 255 || bAct == pQuest->bAct))
		{
#line 537
			D2ASSERTCODE(pQuest->pCallback[pqParam->eCallback]);
			pQuest->pCallback[pqParam->eCallback](pQuest, pqParam);
		}
	}
}

void __fastcall QuestsPlayerDropped(GAME *ptGame  , UNIT *hUnit )
{
	void *pInventory;
	QUESTPARAM tParam;
	QUEST *pQuestInfo;
	ITEMSTXT *ptItemStats;
	UNIT *hItem;
	void *pNode;
	void *pNext;

	tParam.hPlayer = hUnit;
	tParam.ptGame = ptGame;
	tParam.eCallback = QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM;
	pInventory = hUnit->ptInventory;
	pNode = INVENTORYGetCategoryListHead(pInventory);
	if (pNode)
	do
	{
		pNext = INVENTORYNodeGetNext(pNode);
		hItem = INVENTORYNodeGetKeyA(pNode);
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats && ptItemStats->quest)
		{
			pQuestInfo = QuestsFind(ptGame, ptItemStats->quest - 1);
			tParam.hEventUnit = hItem;
			if (pQuestInfo && pQuestInfo->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM])
			{
#line 721
				D2ASSERTCODE(pQuestInfo->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM]);
				pQuestInfo->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM](pQuestInfo, &tParam);
			}
		}
		pNode = pNext;
	} while (pNode);
	tParam.eCallback = 10;
	QuestsCallback(&tParam, TRUE, FALSE);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00543ce0) */
void __fastcall QuestsUnitMessage(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit)
{
	QUESTPARAM tParam;

	tParam.ptGame = ptGame;
	tParam.eCallback = 0;
	tParam.hEventUnit = hUnit;
	tParam.hPlayer = hPlayer;
	QuestsUnitCallback(&tParam, FALSE);
}

void __fastcall QuestsNpcMessage(CLIENT *ptClient  , UNIT *hUnit , UNIT *hNpc, void *pTextList)
{
	QUESTPARAM tParam;

	tParam.ptGame = ClientGetGame(ptClient);
	tParam.eCallback = 0;
	tParam.hEventUnit = hNpc;
	tParam.pTextList = pTextList;
	tParam.hPlayer = hUnit;
	QuestsCallback(&tParam, TRUE, TRUE);
}

void __fastcall QuestsNpcActivate(GAME *ptGame  , UNIT *hUnit , UNIT *hNpc)
{
	QUESTPARAM tParam;

	tParam.ptGame = ptGame;
	tParam.hPlayer = hUnit;
	tParam.hEventUnit = hNpc;
	tParam.eCallback = 2;
	QuestsCallback(&tParam, TRUE, TRUE);
}

void __fastcall QuestsItemAcquired(GAME *ptGame  , UNIT *hUnit , UNIT *hItem  )
{
	QUESTPARAM tParam;

	tParam.ptGame = ptGame;
	tParam.hPlayer = hUnit;
	tParam.eCallback = 4;
	tParam.hEventUnit = hItem;
	QuestsUnitCallback(&tParam, FALSE);
}

void __fastcall QuestsItemDropped(GAME *ptGame  , UNIT *hUnit , UNIT *hItem  )
{
	QUESTPARAM tParam;

	tParam.ptGame = ptGame;
	tParam.hPlayer = hUnit;
	tParam.eCallback = 5;
	tParam.hEventUnit = hItem;
	QuestsUnitCallback(&tParam, FALSE);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00543de0) */
void __fastcall QuestsUnitGone(GAME *ptGame, UNIT *hUnit)
{
	QUESTPARAM tParam;

	tParam.ptGame = ptGame;
	tParam.eCallback = 6;
	tParam.hEventUnit = hUnit;
	tParam.hPlayer = NULL;
	QuestsUnitCallback(&tParam, FALSE);
}

void __fastcall QuestsUpdateTimers(GAME *ptGame  )
{
	QUESTHEAD *pQuestHead;
	QUESTTIMER *pTimer;
	QUESTTIMER *pPrev;
	QUESTTIMER *pNext;

	pQuestHead = ptGame->pQuestHead;
	if (pQuestHead == NULL)
		return;
	if (++pQuestHead->dwTick == 0xFFFFFFFF)
	{
		for (pTimer = pQuestHead->pTimers; pTimer; pTimer = pTimer->pNext)
			pTimer->dwDue = 0xFFFFFFFF - pTimer->dwDue;
	}
	pQuestHead->bExecuting = TRUE;
	pPrev = NULL;
	for (pTimer = pQuestHead->pTimers; pTimer; pTimer = pNext)
	{
		pNext = pTimer->pNext;
		if (pTimer->dwDue < pQuestHead->dwTick)
		{
#line 995
			D2ASSERTCODE(pTimer->pCallback);
			if (pTimer->pCallback(ptGame, pTimer->pQuest) == 1)
			{
				if (pPrev == NULL)
				{
					pQuestHead->pTimers = pTimer->pNext;
#line 1002
					D2FREEPOOL(ptGame->pMemPool, pTimer);
					pTimer = NULL;
				}
				else
				{
					pPrev->pNext = pTimer->pNext;
#line 1009
					D2FREEPOOL(ptGame->pMemPool, pTimer);
					pTimer = pPrev;
				}
			}
			else
				pTimer->dwDue = pTimer->dwInterval + pQuestHead->dwTick;
		}
		pPrev = pTimer;
	}
	pQuestHead->bExecuting = FALSE;
}

void __fastcall QuestsAddTimer(QUEST *pQuest  , PFNQUESTTIMER pfnTimer, DWORD dwInterval)
{
	QUESTHEAD *pQuestHead;
	QUESTTIMER *pTimer;
	QUESTTIMER *pNext;

	pQuestHead = pQuest->ptGame->pQuestHead;
	if (pQuestHead == NULL)
		return;
#line 1034
	D2ASSERT(!pQuestHead->bExecuting);
	pNext = pQuestHead->pTimers;
#line 1037
	pTimer = (QUESTTIMER *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(QUESTTIMER));
	pTimer->pNext = pNext;
	pTimer->pQuest = pQuest;
	pTimer->pCallback = pfnTimer;
	pTimer->dwDue = pQuestHead->dwTick + dwInterval;
	pTimer->dwInterval = dwInterval;
	pQuestHead->pTimers = pTimer;
}

void __fastcall QuestsGetStatus(QUEST *pQuest  , BYTE *pbStatus, void *pRecord)
{
	DWORD dwBit14;

	dwBit14 = StepTestGridBit(pRecord, pQuest->eFilter, 14);
	if (pQuest->bState >= pQuest->bDoneStateMin)
	{
		if (StepTestGridBit(pRecord, pQuest->eFilter, 13) == 1)
		{
#line 1096
			D2ASSERT(pQuest->eFilter < MAX_QUEST_STATUS);
			*pbStatus = pQuest->bStatus;
			return;
		}
		if (pQuest->Id == 4 && dwBit14)
		{
			if (pQuest->bState == 6)
				*pbStatus = 12;
			else
				*pbStatus = pQuest->bStatus;
			return;
		}
		if (pQuest->Id == 10)
		{
			if (pQuest->bStatus == 4)
				*pbStatus = 4;
			else
				*pbStatus = 12;
			return;
		}
		goto set12;
	}
	if (dwBit14)
	{
set12:
		*pbStatus = 12;
		return;
	}
	if (pQuest->Id == 4 && pQuest->bStatus == 6 && !StepTestGridBit(pRecord, pQuest->eFilter, 13))
	{
		*pbStatus = 12;
		return;
	}
	*pbStatus = pQuest->bStatus;
}

void __fastcall QuestsSendAllStatus(GAME *ptGame  , UNIT *hPlayer )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;
	CLIENT *ptClient;
	void *pRecord;
	QUESTSTATUSMSG tStatus;
	SCMDQUESTINFO tInfo;
	BYTE fSend;
	BYTE bStatus;

	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
#line 3162
	SCmdSendQuests(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), S2C_NPC_DIALOG, 6, 0, pRecord, 0);
#line 1165
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	tStatus.bCmd = 82;
	memset(tStatus.abStatus, 0, sizeof(tStatus.abStatus));
	pQuestHead = ptGame->pQuestHead;
	if (pQuestHead == NULL)
		return;
	pQuest = pQuestHead->pQuestList;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	for (; pQuest != NULL; pQuest = pQuest->pNext)
	{
#line 1190
		D2ASSERT(pQuest->Id < MAX_QUEST_STATUS);
		if (pQuest->bStatus)
		{
			if (pQuest->pStatusFilter == NULL)
				QuestsGetStatus(pQuest, &tStatus.abStatus[pQuest->eFilter], pRecord);
			else
			{
#line 1214
				D2ASSERTCODE(pQuest->pStatusFilter);
				if (pQuest->pStatusFilter(pQuest, hPlayer, pQuestHead->pQuestRecord, pRecord, &bStatus) == 1)
					tStatus.abStatus[pQuest->eFilter] = bStatus;
			}
		}
	}
	memset(&tInfo, 0, sizeof(tInfo));
	fSend = FALSE;
	if (tStatus.abStatus[1])
	{
		pQuest = QuestsFind(ptGame, 1);
		if (pQuest)
		{
			fSend = TRUE;
			tInfo.wOrder[0] = (WORD)A1Q1GetRemaining(pQuest);
		}
	}
	if (tStatus.abStatus[36])
	{
		pQuest = QuestsFind(ptGame, 32);
		if (pQuest)
		{
			fSend = TRUE;
			tInfo.wOrder[2] = (WORD)A5Q2GetPrisonersLeft(pQuest);
		}
	}
	if ((StepTestGridBit(pRecord, 12, 0) || StepTestGridBit(pRecord, 12, 13)) && ptGame->ptAct[1])
	{
		tInfo.wOrder[1] = (WORD)(DungeonActGetDrawnLevel(ptGame->ptAct[1]) - 66);
		fSend = TRUE;
	}
	if (fSend)
	{
		tInfo.bCmd = 80;
		tInfo.wQuest = 1;
		SCmdSendQuestCommand(ptClient, &tInfo);
	}
	SCmdSendQuestLog(ptClient, &tStatus);
}

void __fastcall QuestsDebugMessage(GAME *ptGame  , const char *szText, const char *szFile, int nLine)
{
	if (sgdwQuestDebug)
		PlrMsgSendChatAll(ptGame, szText, 4);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00544090) */
void __fastcall QuestsSetDebug(DWORD dwDebug)
{
	sgdwQuestDebug = dwDebug;
}

static __inline void __fastcall QuestsRemoveHeldItem(GAME *ptGame, UNIT *hUnit, void *ptInventory, UNIT *hItem)
{
	CLIENT *ptClient;
	DWORD dwFlags;

#line 1319
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	switch (UnitGetMode(hItem))
	{
	case 0:
		ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
		SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
		ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
		break;
	case 1:
	{
		int nResult;
		DWORD dwSlot;

		dwSlot = INVENTORYGetSlotIndex(ptInventory, hItem);
		ITEMSModeUnequipToCursor(ptGame, hUnit, dwSlot, TRUE, &nResult);
		break;
	}
	case 4:
		ITEMSModeFreeCursorItem(ptGame, hUnit, hItem);
		INVENTORYSetCursorItem(ptInventory, 0);
		break;
	}
}

void __fastcall QuestsRemoveItem(GAME *ptGame  , UNIT *hUnit , DWORD dwType)
{
	UNIT *hItem;
	void *ptInventory;

	hItem = ITEMSFindByType(ptGame, hUnit, dwType);
	if (hItem)
	{
		ptInventory = hUnit->ptInventory;
		QuestsRemoveHeldItem(ptGame, hUnit, ptInventory, hItem);
	}
}

void __fastcall QuestsSendStatus(GAME *ptGame  , UNIT *hPlayer , BYTE bQuest)
{
	QUEST *pQuestInfo;
	CLIENT *ptClient;
	GAMEROOM *hRoom;
	void *pRecord;
	int nLevelId;

	pQuestInfo = QuestsFind(ptGame, bQuest);
	if (pQuestInfo == NULL)
		return;
#line 1393
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	hRoom = UnitGetPathRoom(hPlayer);
	if (hRoom == NULL)
		return;
	nLevelId = DungeonRoomGetLevelId(hRoom);
	if (!nLevelId)
		return;
	if (pQuestInfo->bAct != DrlgGetActNum(nLevelId))
		return;
	{ SCMDQUESTSTATUS tMsg;
		memset(&tMsg, 0, sizeof(tMsg));
		tMsg.bCmd = 93;
		tMsg.bStatusFlags = pQuestInfo->bStatusFlags;
		tMsg.bQuest = bQuest;
		tMsg.bStatus = 0;
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (pQuestInfo->pStatusFilter == NULL)
			QuestsGetStatus(pQuestInfo, &tMsg.bStatus, pRecord);
		else
		{ BYTE bStatus;
			bStatus = 0;
#line 1416
			D2ASSERTCODE(pQuestInfo->pStatusFilter);
			if (pQuestInfo->pStatusFilter(pQuestInfo, hPlayer, ptGame->pQuestHead->pQuestRecord, pRecord, &bStatus) == 1)
				tMsg.bStatus = bStatus;
		}
		if (pQuestInfo->eFilter == 1)
			tMsg.wValue = (WORD)A1Q1GetRemaining(pQuestInfo);
		else if (pQuestInfo->eFilter == 36)
			tMsg.wValue = (WORD)A5Q2GetPrisonersLeft(pQuestInfo);
		SCmdSendQuestStatus(ptClient, &tMsg);
	}
}

void __fastcall QuestsSetStatus(QUEST *pQuest  , DWORD bStatus, void *pArg, PFNSUNITITERATE pfnIterate  , BYTE fIterate)
{
	pQuest->bStatus = bStatus;
	if (fIterate == 1)
	{
		if (pfnIterate)
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, pArg, pfnIterate);
		else
		{
#line 1451
			D2ASSERT(pfnIterate != NULL);
		}
	}
}

void __fastcall QuestsSetState(QUEST *pQuest  , int nState, const char *szFile, int nLine)
{
	char szText[128];

	pQuest->bState = (BYTE)nState;
	wsprintfA(szText, "changing state to %d\n", nState);
	if (sgdwQuestDebug)
		PlrMsgSendChatAll(pQuest->ptGame, szText, 4);
}

void __fastcall QuestsMonsterMessage(GAME *ptGame  , UNIT *hUnit , DWORD dwMonsterId, WORD wMessage)
{
	QUESTPARAM tParam;
	UNIT *hMonster;

	tParam.ptGame = ptGame;
	tParam.eCallback = 11;
	tParam.hPlayer = hUnit;
	tParam.dwNpcClass = 0;
	if (dwMonsterId == 0xFFFFFFFF)
		tParam.hEventUnit = NULL;
	else
	{
		hMonster = SUnitFind(ptGame, UNIT_MONSTER, dwMonsterId);
		tParam.hEventUnit = hMonster;
		if (hMonster)
			tParam.dwNpcClass = UnitGetClass(hMonster);
	}
	tParam.dwMessage = wMessage;
	QuestsCallback(&tParam, TRUE, TRUE);
}

static __inline void QuestsResetQuest(GAME *ptGame, int nId)
{
	QUEST *pQuestInfo;

	pQuestInfo = QuestsFind(ptGame, nId);
#line 1510
	D2ASSERT(pQuestInfo != NULL);
	pQuestInfo->bActive = 0;
	pQuestInfo->bCallbacksEnabled = 0;
	pQuestInfo->bStatus = 0;
}

void __fastcall QuestsPlayerStarted(GAME *ptGame  , UNIT *hUnit , BOOL fNoReset)
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;
	QUEST *pQuestInfo;
	QUESTLISTMSG tList;

	CLIENT *ptClient;
	void *pRecord;
	int anActs[NUM_ACTS];
	int Index;

	pQuestHead = ptGame->pQuestHead;
	if (!pQuestHead->bPickedSet)
	{
		pRecord = PlayerReadQuestRecord(ptGame, hUnit);
		memset(anActs, 0, sizeof(anActs));
		pQuestHead->bPickedSet = TRUE;
		if (!fNoReset)
		{
			if (sgbQuestGate)
			{
				for (Index = 0; Index < sgnQuestInit; Index++)
				{
					QUESTINITROW *pInit = &sgQuestInit[Index];
					if (pInit->bAct < NUM_ACTS)
					{
						if (pInit->bNoReset)
							continue;
						if (!StepTestGridBit(pRecord, pInit->nRecordWord, 0) && !StepTestGridBit(pRecord, pInit->nRecordWord, 15))
							continue;
						QuestsResetQuest(ptGame, pInit->nQuestId);
						anActs[pInit->bAct]++;
						QuestRecordSetBit(pQuestHead->pQuestRecord, pInit->nRecordWord, 15);
						continue;
					}
#line 1578
					D2ASSERT(sgQuestInit[Index].bAct < NUM_ACTS);
				}
			}
			for (pQuest = pQuestHead->pQuestList; pQuest; pQuest = pQuest->pNext)
			{
				QUESTPARAM tParam;

				if (pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] == NULL)
					continue;
#line 1587
				D2ASSERTCODE(pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME]);
				tParam.ptGame = ptGame;
				tParam.hPlayer = hUnit;
				tParam.eCallback = QUESTCALLBACK_PLAYERSTARTEDGAME;
				pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME](pQuest, &tParam);
			}
		}
		pQuestInfo = QuestsFind(ptGame, 1);
#line 1600
		D2ASSERTCODE(pQuestInfo->pSequence);
		pQuestInfo->pSequence(pQuestInfo);
		pQuestInfo = QuestsFind(ptGame, 8);
#line 1603
		D2ASSERTCODE(pQuestInfo->pSequence);
		pQuestInfo->pSequence(pQuestInfo);
		pQuestInfo = QuestsFind(ptGame, 18);
#line 1606
		D2ASSERTCODE(pQuestInfo->pSequence);
		pQuestInfo->pSequence(pQuestInfo);
		pQuestInfo = QuestsFind(ptGame, 22);
#line 1609
		D2ASSERTCODE(pQuestInfo->pSequence);
		pQuestInfo->pSequence(pQuestInfo);
		pQuestInfo = QuestsFind(ptGame, 31);
#line 1613
		D2ASSERTCODE(pQuestInfo->pSequence);
		pQuestInfo->pSequence(pQuestInfo);
	}
	else
	{
		for (pQuest = pQuestHead->pQuestList; pQuest; pQuest = pQuest->pNext)
		{
			QUESTPARAM tParam;

			if (pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] == NULL)
				continue;
#line 1625
			D2ASSERTCODE(pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME]);
			tParam.hPlayer = hUnit;
			tParam.ptGame = ptGame;
			tParam.eCallback = QUESTCALLBACK_PLAYERJOINEDGAME;
			pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME](pQuest, &tParam);
		}
	}
	tList.bCmd = S2C_QUEST_BLOCK;
	for (Index = 0; Index < sgnQuestInit; Index++)
	{
		pQuestInfo = QuestsFind(ptGame, sgQuestInit[Index].nQuestId);
#line 1647
		D2ASSERT(pQuestInfo != NULL);
		tList.abQuests[Index] = pQuestInfo->bActive;
	}
#line 1652
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	SCmdSendQuestList(ptClient, &tList);
	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
#line 3162
	SCmdSendQuests(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), S2C_NPC_DIALOG, 6, 0, pRecord, 0);
	QuestsSendRecord(ptGame, ptClient);
	pQuestInfo = QuestsFind(ptGame, 1);
	if (pQuestInfo == NULL)
		return;
	if (A1Q1IsDone(pQuestInfo))
	{ QUESTFLAGMSG tFlag;
		tFlag.bCmd = 137;
		tFlag.bValue = 0;
		SCmdSendQuestTrigger(ptClient, &tFlag);
	}
}

DWORD __stdcall QuestsGetPickedSet(GAME *ptGame  )
{
	QUESTHEAD *pQuestHead;

#line 1948
	D2ASSERT(ptGame != NULL);
	pQuestHead = ptGame->pQuestHead;
	if (pQuestHead == NULL)
		return 0;
	return pQuestHead->bPickedSet;
}

BOOL __stdcall QuestsTestQuest(GAME *ptGame  , int nQuest  )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;

#line 1964
	D2ASSERT(ptGame != NULL);
	pQuestHead = ptGame->pQuestHead;
#line 1966
	D2ASSERT(pQuestHead->bPickedSet);
	for (pQuest = pQuestHead->pQuestList; pQuest; pQuest = pQuest->pNext)
	{
		if (pQuest->Id == nQuest)
			return pQuest->bActive == 1;
	}
	return TRUE;
}

void __fastcall QuestsSendRecord(GAME *ptGame  , CLIENT *ptClient )
{
	QUESTHEAD *pQuestHead;
	QUESTRECORDMSG tMsg;

	pQuestHead = ptGame->pQuestHead;
#line 1990
	D2ASSERT(pQuestHead->bPickedSet);
	tMsg.bCmd = S2C_NPCMENU_BLOB;
	QuestRecordCopyOut(pQuestHead->pQuestRecord, tMsg.abRecord, 96, 0);
	SCmdSendQuestRecord(ptClient, &tMsg);
}

BOOL __fastcall QuestsNpcActive(GAME *ptGame  , UNIT *hPlayer , UNIT *hNPC  )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;
	void *hQuestRecord;
	int nNpcClass;
	BYTE bAct;

#line 2005
	D2ASSERT(UnitGetType(hPlayer) == (WORD)UNIT_PLAYER);
#line 2006
	D2ASSERT(UnitGetType(hNPC) == (WORD)UNIT_MONSTER);
	nNpcClass = UnitGetClass(hNPC);
	if (!MonStatsReadFlag(nNpcClass, MONSTATS_FLAG_interact))
		return FALSE;
	pQuestHead = ptGame->pQuestHead;
#line 2013
	D2ASSERT(pQuestHead->bPickedSet);
#line 2015
	bAct = ClientGetAct(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__));
	for (pQuest = pQuestHead->pQuestList; pQuest; pQuest = pQuest->pNext)
	{
		if (bAct != pQuest->bAct)
			continue;
		if (pQuest->pActiveFilter)
		{
#line 2027
			D2ASSERTCODE(pQuest->pActiveFilter);
#line 2028
			D2ASSERT(UnitGetPlayerInfo(hPlayer) != NULL);
			hQuestRecord = PlayerReadQuestRecord(ptGame, hPlayer);
#line 2030
			D2ASSERT(hQuestRecord != NULL);
			if (pQuest->pActiveFilter(pQuest, nNpcClass, hPlayer, hQuestRecord, (DWORD)hNPC))
			{
				SCMDNPCACTIVE tMsg;

				tMsg.bCmd = S2C_UNIT_PING;
				tMsg.bActive = 1;
				tMsg.dwUnitId = UnitGetId(hNPC);
#line 2038
				SCmdSendNpcActive(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), &tMsg);
				return TRUE;
			}
		}
		else
		{
#line 2044
			D2ASSERT(pQuest->pActiveFilter != NULL);
		}
	}
	return FALSE;
}

void __fastcall QuestsSetRecordBit(GAME *ptGame  , int nQuest, int nBit)
{
	QUESTHEAD *pQuestHead;

	pQuestHead = ptGame->pQuestHead;
#line 2057
	D2ASSERT(pQuestHead->bPickedSet);
	QuestRecordSetBit(pQuestHead->pQuestRecord, nQuest, nBit);
}

DWORD __fastcall QuestsGetRecordBit(GAME *ptGame  , int nQuest, int nBit)
{
	QUESTHEAD *pQuestHead;

	pQuestHead = ptGame->pQuestHead;
#line 2069
	D2ASSERT(pQuestHead->bPickedSet);
	return StepTestGridBit(pQuestHead->pQuestRecord, nQuest, nBit);
}

void __fastcall QuestsObjectSpawned(GAME *ptGame  , GAMEROOM *hRoom, int nX, int nY, int nClass)
{
	void __fastcall A2Q4ObjectSpawned(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY);
	void __fastcall A2Q4BlockerSpawned(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY);

	switch (MonStatsCheckClass(nClass))
	{
	case 331:
		A2Q4BlockerSpawned(ptGame, hRoom, nX, nY);
		break;
	case 201:
		A2Q4ObjectSpawned(ptGame, hRoom, nX, nY);
		break;
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
DWORD __fastcall QuestsIsAndarielKilled(GAME *ptGame)
{
	DWORD __fastcall A1Q6IsBossKilled(QUEST *pQuest);
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;

	pQuestHead = ptGame->pQuestHead;
	if (pQuestHead)
	{
		for (pQuest = pQuestHead->pQuestList; pQuest; pQuest = pQuest->pNext)
		{
			if (pQuest->Id == 6)
				return A1Q6IsBossKilled(pQuest);
		}
	}
#line 2117
	D2WARN(0);
	return FALSE;
}

void __fastcall QuestsUseItem(GAME *ptGame  , UNIT *hUnit  , DWORD dwItemId)
{
	UNIT *hItem;
	ITEMSTXT *ptItemStats;

	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
		return;
	if (!ITEMSIsInInventory(hUnit, hItem, NULL))
		return;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats == NULL)
		return;
	if (ptItemStats->code == QUEST_CODE_BKD)
		A1Q4SendOrder(ptGame, hUnit);
	else if (ptItemStats->code == QUEST_CODE_TRS)
		A2Q6SendLevel(ptGame, hUnit);
}

void __fastcall QuestsInitJerhynMonster(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 11);
	if (pQuest)
		A2Q4ObjInitMonster(pQuest, ptInit);
}

void __fastcall QuestsInitJerhynNpc(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 11);
	if (pQuest)
		A2Q4ObjInitNpc(pQuest, ptInit);
}

void __fastcall QuestsInitTaintedSunAltar(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 10);
	if (pQuest)
	{
		A2Q3ObjInit(pQuest, ptInit);
		return;
	}
	if (UnitGetMode(ptInit->hObject) != OBJMODE_OPENED)
		UnitSetMode(ptInit->hObject, 2);
}

void __fastcall QuestsInitMalus(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 3);
	if (pQuest)
	{
		A1Q3ObjInit(pQuest, ptInit);
		return;
	}
	if (UnitGetMode(ptInit->hObject) != OBJMODE_OPENED)
		UnitSetMode(ptInit->hObject, 2);
}

void __fastcall QuestsInitGibbet(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 4);
	if (pQuest)
	{
		A1Q4CairnObjInit(pQuest, ptInit);
		return;
	}
	if (UnitGetMode(ptInit->hObject) != OBJMODE_OPENED)
		UnitSetMode(ptInit->hObject, 2);
}

void __cdecl QuestsClearGate(void)
{
	sgbQuestGate = 0;
}

void __fastcall QuestsObjectOperate(GAME *ptGame  , UNIT *hObject )
{
	QUEST *pQuest;
	GAMEROOM *hRoom;
	int nClass;
	int nLevelId;

	nClass = UnitGetClass(hObject);
	hRoom = UnitGetPathRoom(hObject);
	switch (nClass)
	{
	case 131:
		if (hRoom == NULL)
			break;
		if (UnitGetMode(hObject) == OBJMODE_OPERATING)
			UnitSetMode(hObject, 2);
		nLevelId = DungeonRoomGetLevelId(hRoom);
		switch (nLevelId)
		{
		case 76:
			MonsterSpawnNear(ptGame, hObject, 301, 1, -1, 0);
			break;
		case 108:
			A4Q3ObjectEvent(ptGame, hObject);
			break;
		}
		break;
	case 122:
		if (pQuest = QuestsFind(ptGame, 11))
			A2Q4OperateObject(pQuest, hObject);
		break;
	case 26:
		A1Q4ObjectEvent(ptGame, hObject);
		break;
	case 189:
		nLevelId = DungeonRoomGetLevelId(hRoom);
		if (!DrlgGetActNum(nLevelId))
		{
			if (pQuest = QuestsFind(ptGame, 4))
				A1Q4OperateEvent(pQuest, hObject);
		}
		else if (nLevelId != 109 && nLevelId < 113)
		{
			if (pQuest = QuestsFind(ptGame, 32))
				A5Q2PortalStep(pQuest, hObject);
		}
		else
		{
			if (pQuest = QuestsFind(ptGame, 33))
				A5Q3PortalStep(pQuest, hObject);
		}
		break;
	case 341:
		if (pQuest = QuestsFind(ptGame, 20))
			A3Q6ObjectOperated(pQuest, hObject);
		break;
	case 268:
		if (pQuest = QuestsFind(ptGame, 4))
			A1Q4OperateDrop(pQuest, hObject);
		break;
	case 367:
		if (pQuest = QuestsFind(ptGame, 16))
			A3Q2ObjectOperated(pQuest, hObject);
		break;
	case 376:
		if (pQuest = QuestsFind(ptGame, 24))
			QuestsFXDropGems(pQuest, hObject);
		break;
	case 474:
	case 475:
	case 476:
		if (pQuest = QuestsFind(ptGame, 35))
			A5Q5SpawnAncient(pQuest, hObject);
		break;
	case 461:
		A5Q3KillNpcB(ptGame, hObject);
		break;
	case 459:
		A5Q4PortalEvent(ptGame, hObject);
		break;
	case 460:
		A5Q3MakeEntrance(ptGame, hObject);
		break;
	case 371:
		if (pQuest = QuestsFind(ptGame, 5))
			A1Q5ObjectEvent(pQuest, hObject);
		break;
	}
}

void __fastcall QuestsInitLamTome(OBJINIT *ptInit  )
{
	QUEST *pQuestInfo;

	pQuestInfo = QuestsFind(ptInit->ptGame, 15);
	if (pQuestInfo)
	{
		A3Q1ObjectMode(pQuestInfo, ptInit);
		return;
	}
#line 2412
	D2ASSERT(pQuestInfo);
	A3Q1ObjectMode(pQuestInfo, ptInit);
}

void __fastcall QuestsOfferFigurineMonster(GAME *ptGame  , UNIT *hMonster)
{
	QUEST *pQuest;
	MONSTATS *ptStats;

	if (DrlgGetActNum(DungeonRoomGetLevelId(UnitGetPathRoom(hMonster))) != 2)
		return;
	pQuest = QuestsFind(ptGame, 18);
	if (hMonster == NULL)
		return;
	ptStats = MonStatsGetRec(UnitGetClass(hMonster));
	if (ptStats != NULL && pQuest != NULL && pQuest->bActive == 1 && UnitGetClass(hMonster) != MONSTER_RATMAN_407 && !(ptStats->abFlags[MONSTATS_FLAG_flying >> 3] & gdwBitMasks[MONSTATS_FLAG_flying & 7]))
		A3Q4MonsterAct(pQuest, hMonster);
}

void __fastcall QuestsReleasePickedMonster(GAME *ptGame  , UNIT *hUnit  )
{
	QUESTLINK *pHead;
	QUEST *pQuest;

	pHead = hUnit->pQuestLinks;
	if (pHead == NULL)
		return;
	if (DrlgGetActNum(DungeonRoomGetLevelId(UnitGetPathRoom(hUnit))) != 2)
		return;
	pQuest = pHead->pQuest;
	if (pQuest->eFilter != 20)
		return;
	if (pQuest->bCallbacksEnabled != 1)
		return;
	A3Q4UnitAct(pQuest, hUnit);
}

UNIT * __fastcall QuestsCreateItem(GAME *ptGame, UNIT *hUnit, DWORD dwCode, int nLevel, DWORD dwQuality, BOOL fDrop)
{
	UNIT *hItem;
	int nClassId;
	int nUnitLevel;
	int nDurability;

	if (!ItemTblsFindItemByCode(dwCode, &nClassId))
		return NULL;
	else
	{
		nUnitLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
		if (nLevel)
			nUnitLevel = nLevel;
		hItem = ITEMSCreate(hUnit, nClassId, ptGame, 4, dwQuality, 0, 1, nUnitLevel, FALSE, 0, 0);
		if (hItem)
		{
			nDurability = StatsUnitCalcMaxDurability(hItem);
			if (nDurability > 0)
				StatsUnitSetValue(hItem, STATS_DURABILITY, nDurability, 0);
			ITEMSDataSetPage(hItem, 0);
#line 2488
			if (ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hItem), 0, 0, TRUE, TRUE, NULL))
			{
#line 2491
				if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
					ITEMSModeMarkHandItem(ptGame, hUnit, hItem);
				return hItem;
			}
			if (fDrop)
			{
				GAMEROOM *hRoom;
				GAMECOORD tCoord;

				UnitGetPosition(hUnit, &tCoord);
				QuestsFindSpot(UnitGetPathRoom(hUnit), &tCoord, 1, 15873, &hRoom, 5);
				ITEMSPlaceInRoom(ptGame, NULL, hItem, hRoom, tCoord.dwX, tCoord.dwY);
				return hItem;
			}
			ITEMSFree(ptGame, hItem);
		}
		return NULL;
	}
}

static __inline BOOL QuestsListMetI(PLRINTRO *ptIntro, SCMDNPCINTROS *ptMsg, const int *pnNpcs, int nCount)
{
	WORD *pwNpc;
	BOOL fAny;
	int i;

	fAny = FALSE;
	memset(ptMsg->awNpcs, 255, sizeof(ptMsg->awNpcs));
	pwNpc = ptMsg->awNpcs;
	for (i = 0; i < nCount; i++)
	{
		if (PlrIntroTestIntroduced(ptIntro, pnNpcs[i]))
		{
			fAny = TRUE;
			*pwNpc++ = (WORD)pnNpcs[i];
		}
	}
	return fAny;
}

void __fastcall QuestsSendIntroduced(GAME *ptGame  , UNIT *hUnit , BYTE bAct)
{
	PLRINTRO *ptIntro;
	SCMDNPCINTROS tMsg;
	BOOL fAny;

	ptIntro = (UnitGetPlayerInfo(hUnit))->ptIntro[ptGame->bDifficultyLevel];
	switch (bAct)
	{
	case 0:
		fAny = QuestsListMetI(ptIntro, &tMsg, sgnQuestNpcsAct2, arrsize(sgnQuestNpcsAct2));
		break;
	case 1:
		fAny = QuestsListMetI(ptIntro, &tMsg, sgnQuestNpcsAct3, arrsize(sgnQuestNpcsAct3));
		break;
	case 2:
		fAny = QuestsListMetI(ptIntro, &tMsg, sgnQuestNpcsAct4, arrsize(sgnQuestNpcsAct4));
		break;
	case 4:
		fAny = QuestsListMetI(ptIntro, &tMsg, sgnQuestNpcsAct5, arrsize(sgnQuestNpcsAct5));
		break;
	default:
		return;
	}
	if (fAny)
	{
		tMsg.bCmd = 145;
		tMsg.bAct = bAct;
#line 2667
		SCmdSendNpcIntroduced(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tMsg);
	}
}

static void __fastcall QuestsSetIntroduced(GAME *ptGame, UNIT *hUnit, BYTE bAct);
static void __fastcall QuestsSetIntroducedList(GAME *ptGame, UNIT *hUnit, const int *pnNpcs, int nCount);

void __fastcall QuestsChangedLevel(GAME *ptGame  , UNIT *hUnit , UNIT *hNpc, DWORD dwLevelNew, DWORD dwLevelOld)
{

	QUEST *pQuestInfo;
	PLRINFO *ptInfo;
	CLIENT *ptClient;
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (UnitGetType(hNpc) != UNIT_MONSTER)
		return;
	ptInfo = UnitGetPlayerInfo(hUnit);
	switch (UnitGetClass(hNpc))
	{
	case MONSTER_MESHIF:
		if (!StepTestGridBit(pRecord, 15, 0))
		{
			if (!StepTestGridBit(pRecord, 10, 0))
			{
				QuestRecordSetBit(pRecord, 10, 0);
				QuestRecordSetBit(pRecord, 10, 13);
				QuestsRemoveItem(ptGame, hUnit, QUEST_CODE_SHAFT);
				QuestsRemoveItem(ptGame, hUnit, QUEST_CODE_AMULET);
			}
			QuestRecordSetBit(pRecord, 15, 0);
			QuestRecordSetBit(pRecord, 15, 13);
			QuestsSetIntroduced(ptGame, hUnit, 1);
			QuestsSendPlayerRecord(ptGame, hUnit);
#line 2755
			ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
			if (ptInfo->bBusy != 1)
			{
				ptInfo->bBusy = 1;
				SCmdSendVideo(ptClient, 3);
			}
		}
		break;
	case MONSTER_TYRAEL_367:
		if (!StepTestGridBit(pRecord, 28, 0) && ptGame->fExpansion)
		{
			QuestRecordSetBit(pRecord, 28, 0);
			QuestRecordSetBit(pRecord, 28, 13);
			QuestsSetIntroduced(ptGame, hUnit, 1);
			QuestsSendPlayerRecord(ptGame, hUnit);
#line 2771
			ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
			if (ptInfo->bBusy != 1)
			{
				SCMDQUESTSTATUS tMsg;

				ptInfo->bBusy = 1;
				memset(&tMsg, 0, sizeof(tMsg));
				tMsg.bCmd = 93;
				tMsg.bQuest = 23;
				tMsg.bStatusFlags = 2;
				SCmdSendQuestStatus(ptClient, &tMsg);
				SCmdSendVideo(ptClient, 5);
			}
		}
		break;
	case MONSTER_WARRIV:
		if (!StepTestGridBit(pRecord, 7, 0))
		{
			QuestRecordSetBit(pRecord, 7, 0);
			QuestRecordSetBit(pRecord, 7, 13);
			QuestsSendPlayerRecord(ptGame, hUnit);
#line 2695
			ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
			if (ptInfo->bBusy != 1)
			{
				ptInfo->bBusy = 1;
				SCmdSendVideo(ptClient, 2);
			}
			QuestsSetIntroduced(ptGame, hUnit, 0);
		}
		if (StepTestGridBit(pRecord, 6, 13) == 1 && StepTestGridBit(pRecord, 6, 0) == 1)
		{
			pQuestInfo = QuestsFind(ptGame, 6);
			if (pQuestInfo && pQuestInfo->bActive)
			{ QUESTPARAM tParam;
				tParam.ptGame = ptGame;
				tParam.eCallback = QUESTCALLBACK_CHANGEDLEVEL;
				tParam.dwLevelOld = 1;
				tParam.dwLevelNew = 40;
				tParam.hPlayer = hUnit;
				if (pQuestInfo->pCallback[QUESTCALLBACK_CHANGEDLEVEL])
				{
#line 2722
					D2ASSERTCODE(pQuestInfo->pCallback[QUESTCALLBACK_CHANGEDLEVEL]);
					pQuestInfo->pCallback[QUESTCALLBACK_CHANGEDLEVEL](pQuestInfo, &tParam);
				}
			}
		}
		A1Q4EnteredLevel(ptGame, hUnit);
		break;
	}
}

void __fastcall QuestsObjectLevel(GAME *ptGame  , UNIT *hPlayer , DWORD dwLevelId, UNIT *hObject  )
{
	PLRINFO *ptInfo;
	CLIENT *ptClient;
	void *pRecord;

	ptInfo = UnitGetPlayerInfo(hPlayer);
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (dwLevelId == 102)
	{
		if (StepTestGridBit(pRecord, 23, 0))
			return;
		if (!StepTestGridBit(pRecord, 18, 0))
		{
			QuestRecordSetBit(pRecord, 18, 0);
			QuestRecordSetBit(pRecord, 18, 13);
			QuestsRemoveItem(ptGame, hPlayer, QUEST_CODE_EYE);
			QuestsRemoveItem(ptGame, hPlayer, QUEST_CODE_HEART);
			QuestsRemoveItem(ptGame, hPlayer, QUEST_CODE_BRAIN);
			QuestsRemoveItem(ptGame, hPlayer, QUEST_CODE_FLAIL1);
			QuestsRemoveItem(ptGame, hPlayer, QUEST_CODE_FLAIL2);
		}
		QuestRecordSetBit(pRecord, 23, 0);
		QuestRecordSetBit(pRecord, 23, 13);
		QuestsSetIntroduced(ptGame, hPlayer, 2);
		QuestsSendPlayerRecord(ptGame, hPlayer);
#line 2826
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
		if (ptInfo->bBusy != 1)
		{
			ptInfo->bBusy = 1;
			SCmdSendVideo(ptClient, 4);
		}
	}
	else
		A3Q7ObjectsDone(ptGame, hObject);
}

static void __fastcall QuestsSetIntroducedList(GAME *ptGame, UNIT *hUnit, const int *pnNpcs, int nCount)
{
	PLRINTRO *ptIntro;
	int i;

	ptIntro = (UnitGetPlayerInfo(hUnit))->ptIntro[ptGame->bDifficultyLevel];
	for (i = 0; i < nCount; i++)
		PlrIntroSetIntroduced(ptIntro, pnNpcs[i]);
}

static void __fastcall QuestsSetIntroduced(GAME *ptGame, UNIT *hUnit, BYTE bAct)
{
	switch (bAct)
	{
	case 0:
		QuestsSetIntroducedList(ptGame, hUnit, sgnQuestNpcsAct2, arrsize(sgnQuestNpcsAct2));
		break;
	case 1:
		QuestsSetIntroducedList(ptGame, hUnit, sgnQuestNpcsAct3, arrsize(sgnQuestNpcsAct3));
		break;
	case 2:
		QuestsSetIntroducedList(ptGame, hUnit, sgnQuestNpcsAct4, arrsize(sgnQuestNpcsAct4));
		break;
	case 4:
		QuestsSetIntroducedList(ptGame, hUnit, sgnQuestNpcsAct5, arrsize(sgnQuestNpcsAct5));
		break;
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005451b0) */
BOOL __fastcall QuestsHasQuestItem(UNIT *hUnit)
{
	void *ptNode;

	for (ptNode = INVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		if ((ItemTblsGetItemStats(UnitGetClass(INVENTORYNodeGetKeyA(ptNode))))->bitfield1 & 2)
			return TRUE;
	}
	return FALSE;
}

int __fastcall QuestsPlayersGetCount(QUESTPLAYERS *pPlayers);

void __fastcall QuestsPlayersAdd(QUESTPLAYERS *pPlayers, DWORD dwUnitId)
{
	WORD nCount;
	int i;

	nCount = QuestsPlayersGetCount(pPlayers);
	if (nCount >= 32)
		return;
	for (i = 0; i < nCount; i++)
	{
		if (pPlayers->adwUnitIds[i] == dwUnitId)
			return;
	}
	pPlayers->adwUnitIds[nCount] = dwUnitId;
	pPlayers->wCount++;
}

BOOL __fastcall QuestsPlayersRemove(QUESTPLAYERS *pPlayers, DWORD dwUnitId)
{
	int nCount;
	int i;

	nCount = QuestsPlayersGetCount(pPlayers);
	for (i = 0; i < nCount; i++)
	{
		if (pPlayers->adwUnitIds[i] == dwUnitId)
		{
			if (i != nCount - 1)
				pPlayers->adwUnitIds[i] = pPlayers->adwUnitIds[nCount - 1];
			pPlayers->wCount--;
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall QuestsPlayersFind(QUESTPLAYERS *pPlayers, DWORD dwUnitId)
{
	int nCount;
	int i;

	nCount = QuestsPlayersGetCount(pPlayers);
	for (i = 0; i < nCount; i++)
	{
		if (pPlayers->adwUnitIds[i] == dwUnitId)
			return TRUE;
	}
	return FALSE;
}

BOOL __fastcall QuestsHasPlayer(QUEST *pQuest  , DWORD dwUnitId)
{
	int nCount;
	int i;

	nCount = pQuest->tPlayers.wCount;
	for (i = 0; i < nCount; i++)
	{
		if (pQuest->tPlayers.adwUnitIds[i] == dwUnitId)
			return TRUE;
	}
	return FALSE;
}

int __fastcall QuestsPlayersGetCount(QUESTPLAYERS *pPlayers)
{
	return pPlayers->wCount;
}

void __fastcall QuestsPlayersClear(QUESTPLAYERS *pPlayers)
{
	pPlayers->wCount = 0;
}

void __fastcall QuestsPlayerLeft(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	if (pQuest->tPlayers.wCount > 0)
		QuestsPlayersRemove(&pQuest->tPlayers, UnitGetId(pqParam->hPlayer));
}

void __fastcall QuestsFindSpot(GAMEROOM *hRoom, GAMECOORD *ptCoord, int nSize, DWORD dwFlags, GAMEROOM **phRoom, int nCallSite)
{
	GAMEROOM *hRow;
	GAMEROOM *hCell;
	GAMERECT atRect[2];
	GAMECOORD tStart;
	GAMECOORD tCoord;
	int nMax;
	int nRow;
	int nCol;

	tStart.dwX = ptCoord->dwX - (DWORD)nSize / 2;
	tStart.dwY = ptCoord->dwY - (DWORD)nSize / 2;
	tCoord.dwX = tStart.dwX;
	DungeonRoomCopyRects(hRoom, atRect);
	for (nMax = 1; nMax < 100; nMax++)
	{
		for (nRow = nMax; nRow > -nMax; nRow -= 2)
		{
			tCoord.dwY = tStart.dwY + nRow;
			hRow = hRoom;
			if ((int)tCoord.dwY < atRect[0].nY || (int)tCoord.dwY >= atRect[0].nY + atRect[0].nHeight)
				hRow = RoomFindAt(hRoom, tCoord.dwX, tCoord.dwY);
			if (hRow == NULL)
				continue;
			for (nCol = -nMax; nCol < nMax; nCol += 2)
			{
				hCell = hRow;
				DungeonRoomCopyRects(hRow, atRect);
				tCoord.dwX = tStart.dwX + nCol;
				if ((int)tCoord.dwX < atRect[0].nX || (int)tCoord.dwY >= atRect[0].nX + atRect[0].nWidth)
					hCell = RoomFindAt(hRow, tCoord.dwX, tCoord.dwY);
				if (hCell == NULL)
					continue;
				if (CollisnTestArea(hCell, tCoord.dwX, tCoord.dwY, nSize * 2 + 1, nSize * 2 + 1, dwFlags))
					continue;
				if (tCoord.dwX >= (DWORD)atRect[0].nX && tCoord.dwX < (DWORD)(atRect[0].nX + atRect[0].nWidth) && tCoord.dwY >= (DWORD)atRect[0].nY && tCoord.dwY < (DWORD)(atRect[0].nY + atRect[0].nHeight))
				{
					ptCoord->dwX = tCoord.dwX + (DWORD)nSize / 2;
					ptCoord->dwY = tCoord.dwY + (DWORD)nSize / 2;
					*phRoom = RoomFindAt(hRoom, ptCoord->dwX, ptCoord->dwY);
					return;
				}
			}
		}
	}
	*phRoom = NULL;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005454e0) */
void __fastcall QuestsRemoveItem(GAME *ptGame, UNIT *hItem)
{
	DungeonRoomAddNode(UnitGetPathRoom(hItem), UnitGetType(hItem), UnitGetId(hItem));
	UnitClearCollision(hItem);
	UnitRoomRemoveUnit(hItem);
	UnitClearFlag0(hItem, 2);
	ITEMSFree(ptGame, hItem);
}

void __fastcall QuestsPlayerDone(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	void *pRecord;

	ptGame = pQuest->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, pqParam->hPlayer);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1) != 1)
		return;
	if (!StepTestGridBit(pRecord, pQuest->eFilter, 0))
		return;
	if (pQuest->tPlayers.wCount > 0)
		QuestsPlayersRemove(&pQuest->tPlayers, UnitGetId(pqParam->hPlayer));
}

void __fastcall QuestsSendPlayerRecord(GAME *ptGame  , UNIT *hUnit )
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
#line 3162
	SCmdSendQuests(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), S2C_NPC_DIALOG, 6, 0, pRecord, 0);
}

void __fastcall QuestsPlayersSetStatus(GAME *ptGame  , QUESTPLAYERS *pPlayers , int nQuest, DWORD dwEvent)
{
	UNIT *hPlayer;
	void *pRecord;
	int i;

	for (i = 0; i < pPlayers->wCount; i++)
	{
		hPlayer = SUnitFind(ptGame, UNIT_PLAYER, pPlayers->adwUnitIds[i]);
		if (hPlayer == NULL)
			continue;
		pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
		if (StepTestGridBit(pRecord, nQuest, 0) == 1)
			continue;
		if (StepTestGridBit(pRecord, nQuest, 1) == 1)
			continue;
		QuestRecordSetBit(pRecord, nQuest, 13);
		QuestRecordSetBit(pRecord, nQuest, 1);
		if (dwEvent)
			SUnitSetEvent(hPlayer, dwEvent, hPlayer);
	}
}

void __fastcall QuestsSendUnitMessage(UNIT *hPlayer  , UNIT *hUnit , WORD wMessage)
{
	CLIENT *ptClient;
	SCMDNPCTEXT tMsg;

#line 3197
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	tMsg.bCmd = 39;
	tMsg.dwUnitId = UnitGetId(hUnit);
	tMsg.tText.aEntry[0].wId = wMessage;
	tMsg.bUnitType = 2;
	tMsg.tText.aEntry[0].bTag = 0;
	tMsg.tText.bCount = 1;
	SCmdSendUnitMessage(ptClient, &tMsg);
}

void __fastcall QuestsSetAll(GAME *ptGame  , BYTE bValue)
{
	ptGame->pQuestHead->bTrigger = bValue;
	SUnitIterate(ptGame, UNIT_PLAYER, NULL, QuestsSendAllCb);
}

BOOL __fastcall QuestsSendAllCb(GAME *ptGame  , UNIT *hUnit  , void *pArg)
{
	QUESTFLAGMSG tFlag;

	tFlag.bCmd = 137;
	tFlag.bValue = ptGame->pQuestHead->bTrigger;
	QuestsSendPlayerRecord(ptGame, hUnit);
#line 3265
	SCmdSendQuestTrigger(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tFlag);
	return FALSE;
}

void __fastcall QuestsTextMessage(GAME *ptGame  , UNIT *hUnit , UNIT *hNpc)
{
	QUESTPARAM tParam;
	SCMDNPCTEXT tMsg;
	CLIENT *ptClient;
	void *pText;

	pText = TextListNew(ptGame->pMemPool);
#line 3285
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	tParam.ptGame = ClientGetGame(ptClient);
	tParam.eCallback = 0;
	tParam.hEventUnit = hNpc;
	tParam.hPlayer = hUnit;
	tParam.pTextList = pText;
	QuestsCallback(&tParam, TRUE, TRUE);
	tMsg.bCmd = 39;
	tMsg.dwUnitId = UnitGetId(hNpc);
	tMsg.bUnitType = (BYTE)UnitGetType(hNpc);
	TextListPack(pText, &tMsg.tText);
	SCmdSendUnitMessage(ptClient, &tMsg);
	TextListFree(pText);
	QuestsSendRecord(ptGame, ptClient);
}

BOOL __fastcall QuestsPortalSpot(GAME *ptGame  , GAMECOORD *ptCoord, int nType, GAMEROOM **phRoom)
{
	if (nType == 73)
		return A2Q6PortalSpot(ptGame, ptCoord, phRoom);
	return FALSE;
}

BOOL __fastcall QuestsOperateObject(OBJOPERATE *pObjectParam  )
{
	OBJECTSTXT *ptObjectTxt;
	GAMECOORD tCoord;

	if (!UnitGetMode(pObjectParam->hObject))
	{
		UnitGetPosition(pObjectParam->hObject, &tCoord);
		ptObjectTxt = ObjTblsGetObject(pObjectParam->dwClassId);
		if (ptObjectTxt->Mode[1])
		{
			UnitSetMode(pObjectParam->hObject, 1);
			EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, ((DWORD)ptObjectTxt->FrameCnt[1] >> 8) + pObjectParam->ptGame->nFrame, 0, 0);
		}
		else
			UnitSetMode(pObjectParam->hObject, 2);
		UnitClearFlag0(pObjectParam->hObject, 2u);
		return TRUE;
	}
	return FALSE;
}

void __fastcall QuestsSendFlag(UNIT *hUnit  , DWORD bQuest)
{
	SCMDQUESTSTATUS tMsg;

	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.bCmd = 93;
	tMsg.bStatusFlags = 2;
	tMsg.bQuest = bQuest;
#line 3356
	SCmdSendQuestStatus(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tMsg);
}

void __fastcall QuestsSendFlagInAct(UNIT *hUnit  , DWORD bQuest, DWORD bAct)
{
	SCMDQUESTSTATUS tMsg;
	GAMEROOM *hRoom;
	int nLevelId;

	hRoom = UnitGetPathRoom(hUnit);
	if (hRoom)
	{
		nLevelId = DungeonRoomGetLevelId(hRoom);
		if (!nLevelId)
			return;
		if (DrlgGetActNum(nLevelId) < (BYTE)bAct)
			return;
	}
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.bCmd = 93;
	tMsg.bStatusFlags = 0;
	tMsg.bQuest = bQuest;
	tMsg.bStatus = 12;
#line 3381
	SCmdSendQuestStatus(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), &tMsg);
}

void __fastcall QuestsDropItem(QUEST *pQuest  , QUESTPARAM *pqParam , int nTreasureClass)
{
}

UNIT *__fastcall QuestsSpawnNear(GAME *ptGame, int nX, int nY, GAMEROOM *hRoom, BOOL fFlags, int nClass)
{
	GAMEROOM *hSpot;
	GAMERECT atRect[2];
	GAMECOORD tCoord;
	UNIT *hMonster;
	int nTries;

	hSpot = hRoom;
	DungeonRoomCopyRects(hRoom, atRect);
	tCoord.dwX = nX;
	tCoord.dwY = nY;
	nTries = 0;
	while ((int)tCoord.dwX < atRect[0].nX || (int)tCoord.dwY < atRect[0].nY || (int)tCoord.dwX >= atRect[0].nX + atRect[0].nWidth - 1 || (int)tCoord.dwY >= atRect[0].nY + atRect[0].nHeight - 1)
	{
		tCoord.dwX++;
		tCoord.dwY++;
		nTries++;
		if (nTries > 20)
		{
			tCoord.dwX = nY;
			break;
		}
	}
	QuestsFindSpot(hRoom, &tCoord, 2, 256, &hSpot, 6);
	if (hSpot == NULL)
	{
		hSpot = hRoom;
		tCoord.dwX = nX;
		tCoord.dwY = nY;
	}
	hMonster = MonsterSpawn(ptGame, hSpot, tCoord.dwX, tCoord.dwY, nClass, 1, -1, 0);
	if (hMonster == NULL)
		hMonster = MonsterSpawn(ptGame, hSpot, tCoord.dwX, tCoord.dwY, nClass, 1, 5, 0);
	if (hMonster == NULL)
	{
		nTries = 0;
		do
		{
			tCoord.dwX++;
			tCoord.dwY++;
			hSpot = RoomFindAt(hSpot, tCoord.dwX, tCoord.dwY);
			if (hSpot == NULL)
			{
				hSpot = hRoom;
				tCoord.dwX = nX;
				tCoord.dwY = nY;
			}
			QuestsFindSpot(hSpot, &tCoord, 2, 256, &hSpot, 7);
			if (hSpot == NULL)
			{
				hSpot = hRoom;
				tCoord.dwX = nX;
				tCoord.dwY = nY;
			}
			nTries++;
			hMonster = MonsterSpawn(ptGame, hSpot, tCoord.dwX, tCoord.dwY, nClass, 1, 10, 0);
		} while (hMonster == NULL && nTries < 20);
		if (hMonster == NULL)
			hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, 15, 0);
	}
	if (hMonster && fFlags)
		hMonster->dwFlags0 |= 50331648;
	return hMonster;
}

void __fastcall QuestsMonsterSpawned(GAME *ptGame, UNIT *hUnit)
{
	int nLevelId;

	nLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(hUnit));
	if (nLevelId < 108)
	{
		A3Q5AddMonster(ptGame, hUnit);
		return;
	}
	A5Q5MonsterSpawned(ptGame, hUnit);
}

BOOL __fastcall QuestsWarpBlocked(GAME *ptGame, UNIT *hPlayer, DWORD dwFromLevel, DWORD dwToLevel)
{
	switch (dwToLevel)
	{
	case 73:
		return A2Q6TestLevel(ptGame, hPlayer);
	case 100:
		return A3Q5TestLevel(ptGame, hPlayer);
	case 118:
	case 128:
		if (dwFromLevel != 120)
			return FALSE;
		return A5Q5SummitClosed(ptGame, hPlayer, dwToLevel);
	case 132:
		return A5Q6ChamberClosed(ptGame, hPlayer);
	}
	return FALSE;
}

UNIT *__fastcall QuestsSpawnPreset(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord, int nType, int nIndex)
{
	GAMEROOM *hRoom;

	nIndex = MonsterTblsGetPresetId(nType, nIndex);
	hRoom = RoomFindAt(UnitGetPathRoom(hUnit), ptCoord->dwX, ptCoord->dwY);
	if (hRoom)
		return MonsterSpawnClass(ptGame, hRoom, nIndex, ptCoord->dwX, ptCoord->dwY, 1);
	return NULL;
}

void __fastcall QuestsObjectPreset(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pArg)
{
	if (UnitGetType(hObject) != UNIT_OBJECT)
		return;
	switch (UnitGetClass(hObject))
	{
	case OBJECT_DREHYA_START_IN_TOWN:
		A5Q3ObjectPreset(ptGame, hObject, pArg);
		break;
	case OBJECT_NIHLATHAK_START_IN_TOWN:
		A5Q3ObjectPresetB(ptGame, hObject, pArg);
		break;
	case OBJECT_LARZUK_STANDARD:
		A5Q1ObjectPreset(ptGame, hObject, pArg);
		break;
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it */
void __fastcall QuestsRemoveTimer(QUEST *pQuest, PFNQUESTTIMER pfnTimer)
{
	QUESTHEAD *pQuestHead;
	QUESTTIMER *pTimer;
	QUESTTIMER *pPrev;

	pQuestHead = pQuest->ptGame->pQuestHead;
	if (pQuestHead == NULL)
		return;
#line 1055
	D2ASSERT(!pQuestHead->bExecuting);
	pPrev = NULL;
	for (pTimer = pQuestHead->pTimers; pTimer; pTimer = pTimer->pNext)
	{
		if (pTimer->pCallback == pfnTimer && pTimer->pQuest == pQuest)
		{
			if (pPrev == NULL)
				pQuestHead->pTimers = pTimer->pNext;
			else
				pPrev->pNext = pTimer->pNext;
#line 1073
			D2FREEPOOL(pQuest->ptGame->pMemPool, pTimer);
			return;
		}
		pPrev = pTimer;
	}
	if (sgdwQuestDebug)
		PlrMsgSendChatAll(pQuest->ptGame, "Error in timer usage", 4);
}
