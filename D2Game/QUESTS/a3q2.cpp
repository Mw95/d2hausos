/* The statement logic of A3Q2StatusFilter and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "..\\D2Game/Quests/a3q2.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/Items.h"
#include "QUESTS.h"
#include "a2q6.h"
#include "a3q1.h"
#include "a3q2.h"
#include "a3q5.h"
#include "../UNIT/SUnit.h"

#define A3Q2_CODE_FLAIL1	540108401
#define A3Q2_CODE_FLAIL2	540173937
#define A3Q2_CODE_EYE		544826737
#define A3Q2_CODE_HEART		544368753
#define A3Q2_CODE_BRAIN		544367217

static QUESTNPCTABLE sgtA3Q2Npcs[13] =
{
	{ { { 245, 543, { 0, 0 }, 1 } }, 1 },
	{ { { 245, 545, { 0, 0 }, 1 } }, 1 },
	{ { { 245, 544, { 0, 0 }, 1 } }, 1 },
	{ { { 245, 546, { 0, 0 }, 1 } }, 1 },
	{ { { 245, 547, { 0, 0 }, 1 } }, 1 },
	{ { { 245, 548, { 0, 0 }, 1 } }, 1 },
	{ { { 245, 543, { 0, 0 }, 2 } }, 1 },
	{ { { 245, 545, { 0, 0 }, 2 } }, 1 },
	{ { { 245, 544, { 0, 0 }, 2 } }, 1 },
	{ { { 245, 546, { 0, 0 }, 2 } }, 1 },
	{ { { 245, 547, { 0, 0 }, 2 } }, 1 },
	{ { { 245, 548, { 0, 0 }, 2 } }, 1 },
	{ { { -1, 0, { 0, 0 }, 2 } }, 0 },
};

static void __fastcall A3Q2Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q2ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A3Q2StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
static void __fastcall A3Q2NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q2Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A3Q2SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static BYTE __fastcall A3Q2Sequence(QUEST *pQuestInfo);
void __fastcall A3Q2ItemAcquired(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A3Q2PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A3Q2PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);

static void __fastcall A3Q2Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	int nNpcClass;
	int nHeld;
	BOOL fFlail1;
	BOOL fFlail2;
	BOOL fEye;
	BOOL fHeart;
	BOOL fBrain;
	GAME *ptGame = pqParam->ptGame;
	PLRINFO *ptInfo = UnitGetPlrInfo(pqParam->hPlayer);

	pRecord = ptInfo->apQuestRecords[ptGame->bDifficultyLevel];
	nNpcClass = UnitGetClass(pqParam->hEventUnit);
	if (nNpcClass != MONSTER_DECKARDCAIN_245)
		return;
	if (pQuest->bState >= 1 && !StepTestGridBit(pRecord, 18, 2))
	{
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 0);
		return;
	}
	nHeld = 0;
	fFlail2 = FALSE;
	fFlail1 = FALSE;
	fEye = FALSE;
	fHeart = FALSE;
	fBrain = FALSE;
	if (ITEMSFindByType(pQuest->ptGame, pqParam->hPlayer, A3Q2_CODE_FLAIL2))
	{
		fFlail2 = TRUE;
		if (!StepTestGridBit(pRecord, 18, 7))
		{
			if (A3Q5IsFlailFree(pQuest->ptGame))
			{
				QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 5);
				return;
			}
		}
	}
	if (ITEMSFindByType(pQuest->ptGame, pqParam->hPlayer, A3Q2_CODE_FLAIL1))
	{
		nHeld = 1;
		fFlail1 = TRUE;
		if (!StepTestGridBit(pRecord, 18, 5))
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 4);
			return;
		}
	}
	if (ITEMSFindByType(pQuest->ptGame, pqParam->hPlayer, A3Q2_CODE_EYE))
	{
		nHeld++;
		fEye = TRUE;
		if (!StepTestGridBit(pRecord, 18, 3))
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 1);
			return;
		}
	}
	if (ITEMSFindByType(pQuest->ptGame, pqParam->hPlayer, A3Q2_CODE_HEART))
	{
		nHeld++;
		fHeart = TRUE;
		if (!StepTestGridBit(pRecord, 18, 6))
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 2);
			return;
		}
	}
	if (ITEMSFindByType(pQuest->ptGame, pqParam->hPlayer, A3Q2_CODE_BRAIN))
	{
		nHeld++;
		fBrain = TRUE;
		if (!StepTestGridBit(pRecord, 18, 4))
		{
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 3);
			return;
		}
	}
	if (nHeld > 0)
	{
		if (fFlail1)
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 10);
		else if (fHeart)
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 8);
		else if (fEye)
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 7);
		else if (fBrain)
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 9);
		else
			QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
	}
	else if (fFlail2)
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 11);
	else if (StepTestGridBit(pRecord, 18, 2))
		QuestsNpcTable(pQuest, pqParam->pTextList, nNpcClass, 6);
}

static void __fastcall A3Q2ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	if (pqParam->dwLevelNew != 77)
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bState >= 3)
		return;
#line 335
	QuestsSetState(pQuest, 1, D2_THIS_FILE, __LINE__);
}

static BYTE __fastcall A3Q2StatusFilter(QUEST *pQuest  , UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	DWORD dwBit2;
	int nHeld;
	BOOL fFlail1;
	BOOL fEye;
	BOOL fHeart;
	BOOL fBrain;

	*pbStatus = 0;
	if (!StepTestGridBit(pPlayerRecord, 15, 0))
		return TRUE;
	dwBit2 = StepTestGridBit(pPlayerRecord, 18, 2);
	if (dwBit2 || (pQuest->bActive && pQuest->bState >= 2))
		*pbStatus = 1;
	nHeld = 0;
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q2_CODE_FLAIL2))
	{
		if (A3Q5IsFlailFree(pQuest->ptGame))
			*pbStatus = 6;
		else
			*pbStatus = 12;
		return TRUE;
	}
	fFlail1 = FALSE;
	fEye = FALSE;
	fHeart = FALSE;
	fBrain = FALSE;
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q2_CODE_FLAIL1))
	{
		nHeld = 1;
		fFlail1 = TRUE;
	}
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q2_CODE_EYE))
	{
		nHeld++;
		fEye = TRUE;
	}
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q2_CODE_HEART))
	{
		nHeld++;
		fHeart = TRUE;
	}
	if (ITEMSFindByType(pQuest->ptGame, hPlayer, A3Q2_CODE_BRAIN))
	{
		nHeld++;
		fBrain = TRUE;
	}
	if (nHeld == 4)
	{
		*pbStatus = StepTestGridBit(pPlayerRecord, 18, 5) ? 5 : 7;
		return TRUE;
	}
	if (nHeld)
	{
		if (!fEye)
		{
			*pbStatus = 1;
			return TRUE;
		}
		if (!fBrain)
		{
			*pbStatus = 2;
			return TRUE;
		}
		if (!fHeart)
		{
			*pbStatus = 4;
			return TRUE;
		}
		*pbStatus = fFlail1 ? 7 : 3;
		return TRUE;
	}
	if (dwBit2)
	{
		*pbStatus = 1;
		return TRUE;
	}
	*pbStatus = pQuest->bState > 1;
	return TRUE;
}

static void __fastcall A3Q2NpcMessage(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	UNIT *hPlayer;

	hPlayer = pqParam->hPlayer;
	wNpcClass = (WORD)pqParam->dwNpcClass;
	wMessage = (WORD)pqParam->dwMessage;
	ptGame = pqParam->ptGame;
	pRecord = PlayerReadQuestRecord(ptGame, hPlayer);
	if (wNpcClass != MONSTER_DECKARDCAIN_245)
		return;
	switch (wMessage)
	{
	case 543:
#line 504
		QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
		QuestRecordSetBit(pRecord, 18, 2);
		((A3Q2RECORD *)pQuest->pQuestRecord)->bStatus1Pending = 1;
		pQuest->pCallback[2] = A3Q2Activate;
		break;
	case 545:
		QuestRecordSetBit(pRecord, 18, 3);
		break;
	case 544:
		QuestRecordSetBit(pRecord, 18, 6);
		break;
	case 546:
		QuestRecordSetBit(pRecord, 18, 4);
		break;
	case 547:
		QuestRecordSetBit(pRecord, 18, 5);
		break;
	case 548:
		QuestRecordSetBit(pRecord, 18, 7);
		break;
	}
}

static void __fastcall A3Q2Activate(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	if ((WORD)UnitGetClass(pqParam->hEventUnit) != MONSTER_DECKARDCAIN_245)
		return;
	if (((A3Q2RECORD *)pQuest->pQuestRecord)->bStatus1Pending != 1)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 1, NULL, A3Q2SendStatus, TRUE);
	pQuest->pCallback[2] = NULL;
}

static BOOL __fastcall A3Q2SendStatus(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	void *pRecord;

	pRecord = PlayerReadQuestRecord(ptGame, hUnit);
	if (!StepTestGridBit(pRecord, 18, 0) && !StepTestGridBit(pRecord, 18, 15))
		QuestsSendStatus(ptGame, hUnit, 16);
	return FALSE;
}

static BYTE __fastcall A3Q2Sequence(QUEST *pQuestInfo  )
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState != 5 && pQuestInfo->bActive)
	{
		if (!pQuestInfo->bState)
			pQuestInfo->bState = 1;
		return TRUE;
	}
	pNextQuest = QuestsFind(pQuestInfo->ptGame, pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 539
		D2ASSERTCODE(pQuestInfo->pSequence);
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

void __fastcall A3Q2Init(QUEST *pQuest  )
{
	A3Q2RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->ptNpcTables = sgtA3Q2Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bStatus = 1;
	pQuest->bState = 0;
	pQuest->eFilter = 18;
	pQuest->bDoneStateMin = 0;
	pQuest->pStatusFilter = A3Q2StatusFilter;
	pQuest->pActiveFilter = A3Q2Active;
	pQuest->pSequence = A3Q2Sequence;
	pQuest->dwNextQuestId = 15;
	pQuest->pCallback[0] = A3Q2Talk;
	pQuest->pCallback[11] = A3Q2NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A3Q2ChangedLevel;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A3Q2PlayerStarted;
	pQuest->pCallback[10] = A3Q2PlayerLeft;
	pQuest->pCallback[4] = A3Q2ItemAcquired;
#line 923
	pQuestRecord = (A3Q2RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A3Q2RECORD));
	pQuest->pQuestRecord = pQuestRecord;
	memset(pQuestRecord, 0, sizeof(A3Q2RECORD));
	pQuestRecord->dwStairsMode = 0;
	QuestsPlayersClear(&pQuestRecord->tPlayers);
}

static __inline void A3Q2SendPart(QUEST *pQuest, QUESTPARAM *pqParam, BYTE bStatus)
{
	SCMDQUESTSTATUS tCmd;

	memset(&tCmd, 0, sizeof(tCmd));
	tCmd.bCmd = 93;
	tCmd.bStatusFlags = pQuest->bStatusFlags;
	tCmd.bQuest = 16;
	tCmd.bStatus = bStatus;
#line 568
	SCmdSendQuestStatus(SUnitGetClient(pqParam->hPlayer, D2_THIS_FILE, __LINE__), &tCmd);
}

void __fastcall A3Q2ItemAcquired(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	void *pRecord;
	DWORD dwCode;
	BYTE fNoBit5;
	BYTE fNoBit7;
	BYTE fFlail1;
	BYTE fEye;
	BYTE fBrain;
	BYTE fHeart;

	pRecord = PlayerReadQuestRecord(pqParam->ptGame, pqParam->hPlayer);
	if (!StepTestGridBit(pRecord, 15, 0))
		return;
	if (StepTestGridBit(pRecord, 18, 0))
		return;
	dwCode = ITEMSGetTypeCode(pqParam->hEventUnit);
	fNoBit5 = FALSE;
	fNoBit7 = FALSE;
	StepTestGridBit(pRecord, 18, 2);
	StepTestGridBit(pRecord, 18, 3);
	StepTestGridBit(pRecord, 18, 4);
	if (!StepTestGridBit(pRecord, 18, 5))
		fNoBit5 = TRUE;
	StepTestGridBit(pRecord, 18, 6);
	if (!StepTestGridBit(pRecord, 18, 7))
		fNoBit7 = TRUE;
	fEye = FALSE;
	fHeart = FALSE;
	fBrain = FALSE;
	fFlail1 = FALSE;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q2_CODE_FLAIL1))
		fFlail1 = TRUE;
	ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q2_CODE_FLAIL2);
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q2_CODE_EYE))
		fEye = TRUE;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q2_CODE_BRAIN))
		fBrain = TRUE;
	if (ITEMSFindByType(pqParam->ptGame, pqParam->hPlayer, A3Q2_CODE_HEART))
		fHeart = TRUE;
	if (dwCode == A3Q2_CODE_FLAIL2)
	{
		if (pQuest->bStatus)
			pQuest->bStatus = 7;
		if (StepTestGridBit(pRecord, 15, 0))
			return;
		if (fNoBit7)
			A3Q2SendPart(pQuest, pqParam, 5);
		else
			A3Q2SendPart(pQuest, pqParam, 6);
		return;
	}
	if (dwCode == A3Q2_CODE_FLAIL1)
	{
		if (!fEye)
		{
			A3Q2SendPart(pQuest, pqParam, 1);
			return;
		}
		if (!fBrain)
		{
			A3Q2SendPart(pQuest, pqParam, 2);
			return;
		}
		if (!fHeart)
		{
			A3Q2SendPart(pQuest, pqParam, 4);
			return;
		}
		if (!fNoBit5)
			A3Q2SendPart(pQuest, pqParam, 7);
		else
			A3Q2SendPart(pQuest, pqParam, 5);
		return;
	}
	if (dwCode == A3Q2_CODE_EYE)
	{
		if (!fBrain)
		{
			A3Q2SendPart(pQuest, pqParam, 2);
			return;
		}
		if (!fFlail1)
		{
			A3Q2SendPart(pQuest, pqParam, 3);
			return;
		}
		if (!fHeart)
		{
			A3Q2SendPart(pQuest, pqParam, 4);
			return;
		}
		A3Q2SendPart(pQuest, pqParam, 7);
		return;
	}
	if (dwCode == A3Q2_CODE_HEART)
	{
		if (!fBrain)
		{
			A3Q2SendPart(pQuest, pqParam, 2);
			return;
		}
		if (!fFlail1)
		{
			A3Q2SendPart(pQuest, pqParam, 3);
			return;
		}
		if (!fEye)
		{
			A3Q2SendPart(pQuest, pqParam, 1);
			return;
		}
		A3Q2SendPart(pQuest, pqParam, 7);
		return;
	}
	if (dwCode == A3Q2_CODE_BRAIN)
	{
		if (!fHeart)
		{
			A3Q2SendPart(pQuest, pqParam, 4);
			return;
		}
		if (!fFlail1)
		{
			A3Q2SendPart(pQuest, pqParam, 3);
			return;
		}
		if (!fEye)
		{
			A3Q2SendPart(pQuest, pqParam, 1);
			return;
		}
		A3Q2SendPart(pQuest, pqParam, 7);
	}
}

void __fastcall A3Q2PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	UNIT *hPlayer;
	A3Q2RECORD *pQuestRecord;
	void *pRecord;

	hPlayer = pqParam->hPlayer;
	pRecord = PlayerReadQuestRecord(pqParam->ptGame, hPlayer);
	if (StepTestGridBit(pRecord, 18, 0))
		return;
	if (StepTestGridBit(pRecord, 18, 7))
	{
		pQuest->bState = 2;
		pQuest->bStatus = 7;
		return;
	}
	if (StepTestGridBit(pRecord, 18, 2))
	{
		pQuest->bState = 2;
		pQuest->bStatus = 7;
	}
	pQuestRecord = (A3Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->nFlail1Count + pQuestRecord->nHeartCount + pQuestRecord->nBrainCount + pQuestRecord->nEyeCount)
	{
		pQuest->bState = 2;
		pQuest->bStatus = 7;
	}
}

int __fastcall A3Q2OperateTiles(OBJOPERATE *pObjectParam  )
{
	if (UnitGetMode(pObjectParam->hObject) == OBJMODE_OPENED)
		A2Q6OperateTiles(pObjectParam);
	return 0;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (005b8500), and the line numbers of the file are 1.10's */
BOOL __fastcall A3Q2StairsClosed(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 16);
	if (pQuest && pQuest->bActive)
		return ((A3Q2RECORD *)pQuest->pQuestRecord)->dwStairsMode != 2;
	return FALSE;
}

int __fastcall A3Q2OperateObject(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A3Q2RECORD *pQuestRecord;
	OBJECTSTXT *ptObjectTxt;

	if (UnitGetMode(pObjectParam->hObject))
		return 0;
	pQuest = QuestsFind(pObjectParam->ptGame, 16);
	if (pQuest == NULL)
		return 0;
	pQuestRecord = (A3Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bStairsPresent != 1)
		return 0;
	if (!SUnitFind(pObjectParam->ptGame, UNIT_OBJECT, pQuestRecord->dwStairsId))
		return 0;
	UnitSetMode(pObjectParam->hObject, 1);
	ptObjectTxt = ObjTblsGetObject(pObjectParam->dwClassId);
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, EVENT_MODEEND, pObjectParam->ptGame->nFrame + ((DWORD)ptObjectTxt->FrameCnt[1] >> 8), 0, 0);
	pQuestRecord->dwStairsMode = 2;
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 7, pObjectParam->ptGame->nFrame + 30, 0, 0);
	QuestsSetAll(pQuest->ptGame, 9);
	return 0;
}

static void __fastcall A3Q2PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
}
