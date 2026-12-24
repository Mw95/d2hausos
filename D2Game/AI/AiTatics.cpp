/* The statement logic of AiUseSkillInMode, AiThinkSay, AiMove (its end), AiUseSkillNearby and AiWalkFrom follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\Ai\\AiTatics.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterRead.h"
#include "../QUESTS/QUESTS.h"
#include "AiTatics.h"
#include <stdio.h>
#include "../GAME/SCmd.h"
#include "../UNIT/SUnit.h"
#include "AiUtil.h"

#define AIMOVE_EVENTDELETE		4
#define AIMOVE_MARK				1
#define AIMOVE_STAND			2
#define MONMODE_COUNT			16
#define AIMSG_SAY				39

static __inline int AiIdleDelayI(int nParam)
{
	if (nParam >= 35)
		nParam = 25;
	else if (nParam < 25)
		nParam = 10;
	else
		nParam -= 10;
	return nParam;
}

UNIT *__fastcall AiIdleByParam(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, int *pnParam, DWORD *pdwDir)
{
	MONMODECHANGE tReq;
	UNIT *hResult;
	int nDelay;
	DWORD dwSize;

	hResult = AiFindTarget(ptGame, hUnit, ptAi, pnParam, pdwDir);
	if (hResult)
		return hResult;
	if (MonsterTestPrevModeGetHit(hUnit) && MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mWL))
	{
		AiStepAside(ptGame, hUnit, 5);
		return NULL;
	}
	dwSize = PathGetCollisionPatternByUnit(hUnit);
	if (CollisnTestPatternAny(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), dwSize, 64) && MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mWL))
	{
		AiStepAside(ptGame, hUnit, 5);
		return NULL;
	}
	nDelay = AiIdleDelayI(*pnParam);
	if (!nDelay)
		nDelay = 1;
	if (UnitGetMode(hUnit) != MONMODE_NEUTRAL)
	{
		MonsterModeInit(hUnit, MONMODE_NEUTRAL, &tReq);
		tReq.hTarget = hUnit;
		MonsterModeSet(ptGame, &tReq, TRUE);
	}
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + nDelay, 0, 0);
	return NULL;
}

UNIT *__fastcall AiIdle(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, int *pnParam, DWORD *pdwDir)
{
	UNIT *hResult;
	DWORD dwSize;

	hResult = AiFindTarget(ptGame, hUnit, ptAi, pnParam, pdwDir);
	if (hResult)
		return hResult;
	dwSize = PathGetCollisionPatternByUnit(hUnit);
	if (CollisnTestPatternAny(UnitGetPathRoom(hUnit), UnitReadX(hUnit), UnitReadY(hUnit), dwSize, 64) && MonStats2ReadMode(UnitGetClass(hUnit), MONSTATS2TXT_FLAG_mWL))
	{
		AiStepAside(ptGame, hUnit, 5);
		return NULL;
	}
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 20, 0, 0);
	return NULL;
}

UNIT *__fastcall AiTryWithin(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, int *pnParam, DWORD *pdwDir, int nMax)
{
	UNIT *hResult;

	hResult = AiFindTarget(ptGame, hUnit, ptAi, pnParam, pdwDir);
	if (hResult == NULL || *pnParam > nMax)
		return NULL;
	return hResult;
}

UNIT *__fastcall AiFindNearPlayer(GAME *ptGame, UNIT *hUnit, BOOL *pbClose)
{
	AIFINDRECORD tFind;

	if (!UnitGetPathRoom(hUnit))
		return NULL;
	tFind.tUnit.hUnit = NULL;
	tFind.tUnit.nDist = 2147483647;
	AiFind(ptGame, hUnit, &tFind, AiFindNearPlayerFn, 2);
	if (tFind.tUnit.hUnit == NULL)
		return hUnit;
	if (tFind.tUnit.nDist < 4)
		*pbClose = TRUE;
	return tFind.tUnit.hUnit;
}

UNIT *__fastcall AiFindNearPlayerFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;

	if (UnitGetType(hCandidate) != UNIT_PLAYER)
		return NULL;
	nDist = AiThinkDistance(hUnit, hCandidate);
	if (nDist > 15)
		return NULL;
	if (!MonStatsReadFlag(UnitGetClass(hUnit), MONSTATS_FLAG_interact))
	{
		ptFind->tUnit.hUnit = hCandidate;
		ptFind->tUnit.nDist = nDist;
		return hCandidate;
	}
	if (!QuestsNpcActive(ptGame, hCandidate, hUnit) || nDist >= ptFind->tUnit.nDist)
		return NULL;
	ptFind->tUnit.hUnit = hCandidate;
	ptFind->tUnit.nDist = nDist;
	return hCandidate;
}

BOOL __fastcall AiSetModeOnTarget(GAME *ptGame, UNIT *hUnit, int eMode, UNIT *hTarget)
{
	MONMODECHANGE tReq;

	MonsterModeInit(hUnit, eMode, &tReq);
	tReq.hTarget = hTarget;
	return MonsterModeSet(ptGame, &tReq, TRUE);
}

BOOL __fastcall AiSetModeAtPoint(GAME *ptGame, UNIT *hUnit, int eMode, int nX, int nY)
{
	MONMODECHANGE tReq;

	MonsterModeInit(hUnit, eMode, &tReq);
	tReq.nX = nX;
	tReq.nY = nY;
	return MonsterModeSet(ptGame, &tReq, TRUE);
}

BOOL __fastcall AiUseSkill(GAME *ptGame, UNIT *hUnit, int nSkill, UNIT *hTarget, int nX, int nY)
{
	MONMODECHANGE tReq;

	if (nSkill < 0 || nSkill >= sgptDataTables->nNumSkills)
		return FALSE;
	MonsterModeInit(hUnit, MONMODE_SEQUENCE, &tReq);
	UnitSetSkillThirdCached(hUnit, SkillsFindByKey(hUnit, nSkill, -1));
	PathSetStopDistance(hUnit->ptPath, 1);
	tReq.hTarget = hTarget;
	tReq.nX = nX;
	tReq.nY = nY;
	return MonsterModeSet(ptGame, &tReq, FALSE);
}

__inline BOOL __fastcall AiUseSkillInMode(GAME *ptGame, UNIT *hUnit, BYTE eMode, int nSkill, UNIT *hTarget, int nX, int nY)
{
	MONMODECHANGE tReq;

	if (eMode >= MONMODE_COUNT)
		return FALSE;
	MonsterModeInit(hUnit, eMode, &tReq);
	UnitSetSkillThirdCached(hUnit, SkillsFindByKey(hUnit, nSkill, -1));
	SkillsSetDone(hUnit);
	PathSetStopDistance(hUnit->ptPath, 1);
	tReq.hTarget = hTarget;
	tReq.nX = nX;
	tReq.nY = nY;
	if (MonsterModeSet(ptGame, &tReq, FALSE))
		return TRUE;
	AiStand(ptGame, hUnit, 10);
	return FALSE;
}

__inline void __fastcall AiStand(GAME *ptGame, UNIT *hUnit, int nDelay)
{
	MONMODECHANGE tReq;

	if (!nDelay)
		nDelay = 1;
	if (UnitGetMode(hUnit) != MONMODE_NEUTRAL)
	{
		MonsterModeInit(hUnit, MONMODE_NEUTRAL, &tReq);
		tReq.hTarget = hUnit;
		MonsterModeSet(ptGame, &tReq, TRUE);
	}
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + nDelay, 0, 0);
}

void __fastcall AiThinkIn(GAME *ptGame, UNIT *hUnit, int nDelay)
{
	if (!nDelay)
		nDelay = 1;
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + nDelay, 0, 0);
}

void __fastcall AiThinkWithin(GAME *ptGame, UNIT *hUnit, int nDelay)
{
	int nFrame;

	if (!nDelay)
		nDelay = 1;
	nFrame = EventGetFirstFrame(ptGame, hUnit, EVENT_RUN_AI);
	if (nFrame && nFrame != ptGame->nFrame && nFrame < (DWORD)(ptGame->nFrame + nDelay))
		return;
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + nDelay, 0, 0);
}

__inline void __fastcall AiSetVelocity(UNIT *hUnit, int nMode, int nVel  , BYTE bArg)
{
	MONMODEDATA *ptModeData;

#line 272
	D2ASSERT((nVel >= -126) && (nVel <= 126));
	if (nMode == 1)
		nMode = 7;
	ptModeData = MonsterReadModeData(hUnit);
	MonsterModeSetOverride(ptModeData, nMode, nVel, bArg);
}

BOOL __fastcall AiWalkToTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD fFlags  )
{
	return AiMove(ptGame, hUnit, hTarget, MONMODE_WALK, 0, 0, 1, fFlags);
}

BOOL __fastcall AiMove(GAME *ptGame  , UNIT *hUnit, UNIT *hTarget, int eMode, int nX, int nY, BYTE bDwStep, WORD fFlags  )
{
	MONMODECHANGE tReq;
	AIGENERAL *ptAi;
	BOOL bResult;

	if (eMode == MONMODE_RUN && StatsGetState(hUnit, STATE_DECREPIFY))
	{
		MonsterModeClearOverride(hUnit);
		eMode = MONMODE_WALK;
	}
	PathSetStopDistance(hUnit->ptPath, bDwStep);
	MonsterModeInit(hUnit, eMode, &tReq);
	if (hTarget)
		tReq.hTarget = hTarget;
	else
	{
		tReq.nX = nX;
		tReq.nY = nY;
	}
	bResult = MonsterModeSet(ptGame, &tReq, TRUE);
	if (!bResult)
	{
		if (fFlags & AIMOVE_EVENTDELETE)
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI, 0);
		if (fFlags & AIMOVE_MARK)
		{
			ptAi = MonsterReadAi(hUnit);
			if (ptAi)
				AiRecordSetFlags(ptAi, AIFLAG_40, TRUE);
		}
		if (fFlags & AIMOVE_STAND)
		{
			bResult = TRUE;
			if (SeedRoll(&hUnit->tSeed, 100) < 70)
				AiStepAside(ptGame, hUnit, 4);
			else
				AiStand(ptGame, hUnit, 10);
		}
	}
	return bResult;
}

BOOL __fastcall AiWalkToTargetPlain(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	return AiMove(ptGame, hUnit, hTarget, MONMODE_WALK, 0, 0, 1, 0);
}

BOOL __fastcall AiRunToTargetFlags(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD fFlags)
{
	return AiMove(ptGame, hUnit, hTarget, MONMODE_RUN, 0, 0, 1, fFlags);
}

BOOL __fastcall AiRunToTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	return AiMove(ptGame, hUnit, hTarget, MONMODE_RUN, 0, 0, 1, 0);
}

BOOL __fastcall AiChargeTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD fFlags  )
{
	AiSetVelocity(hUnit, 13, 0, 0);
	return AiMove(ptGame, hUnit, hTarget, MONMODE_WALK, 0, 0, 1, fFlags);
}

BOOL __fastcall AiWalkToPoint(GAME *ptGame, UNIT *hUnit, int nX, int nY)
{
	return AiMove(ptGame, hUnit, NULL, MONMODE_WALK, nX, nY, 1, 0);
}

BOOL __fastcall AiRunToPoint(GAME *ptGame, UNIT *hUnit, int nX, int nY)
{
	return AiMove(ptGame, hUnit, NULL, MONMODE_RUN, nX, nY, 1, 0);
}

BOOL __fastcall AiWalkToPointDelete(GAME *ptGame, UNIT *hUnit, int nX, int nY)
{
	return AiMove(ptGame, hUnit, NULL, MONMODE_WALK, nX, nY, 1, AIMOVE_EVENTDELETE);
}

BOOL __fastcall AiRunToPointDelete(GAME *ptGame, UNIT *hUnit, int nX, int nY)
{
	return AiMove(ptGame, hUnit, NULL, MONMODE_RUN, nX, nY, 1, AIMOVE_EVENTDELETE);
}

BOOL __fastcall AiWalkToPointZeroStop(GAME *ptGame, UNIT *hUnit, int nX, int nY)
{
	return AiMove(ptGame, hUnit, NULL, MONMODE_WALK, nX, nY, 0, 0);
}

BOOL __fastcall AiWalkToTargetStep(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, BYTE bStep)
{
	if (!bStep)
		bStep = 1;
	return AiMove(ptGame, hUnit, hTarget, MONMODE_WALK, 0, 0, bStep, 0);
}

BOOL __fastcall AiRunToTargetStep(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, BYTE bStep)
{
	if (!bStep)
		bStep = 1;
	return AiMove(ptGame, hUnit, hTarget, MONMODE_RUN, 0, 0, bStep, 0);
}

static __inline DWORD AiMoveFlags(BOOL bDelete) { if (bDelete) return AIMOVE_EVENTDELETE; return 0; }
BOOL __fastcall AiWalkAway(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, BYTE dwDist, BOOL bDelete)
{
	int nX;
	int nY;
	int nTargetX;
	int nTargetY;
	int nDX;
	int nDY;
	int nDist;
	int nToX;
	int nToY;

	if (hUnit == NULL || hTarget == NULL)
		return FALSE;
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	nTargetX = UnitReadX(hTarget);
	nTargetY = UnitReadY(hTarget);
	nDX = 0;
	nDY = 0;
	if (nTargetX > nX)
		nDX = -1;
	else if (nTargetX < nX)
		nDX = 1;
	if (nTargetY > nY)
		nDY = -1;
	else if (nTargetY < nY)
		nDY = 1;
	nDist = dwDist;
	nToX = nX + nDist * nDX;
	nToY = nY + nDist * nDY;
	if (dwDist > 5)
		AiSetVelocity(hUnit, 0, 0, dwDist);
	return AiMove(ptGame, hUnit, NULL, MONMODE_WALK, nToX, nToY, 1, AiMoveFlags(bDelete));
}

BOOL __fastcall AiRunAway(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, BYTE dwDist, BOOL bDelete)
{
	int nX;
	int nY;
	DWORD dwTargetX;
	DWORD dwTargetY;
	int nDX;
	int nDY;
	int nDist;

	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	dwTargetX = UnitReadX(hTarget);
	dwTargetY = UnitReadY(hTarget);
	nDY = 0;
	nDX = 0;
	if (dwTargetX > nX)
		nDX = -1;
	if (dwTargetX < nX)
		nDX = 1;
	if (dwTargetY > nY)
		nDY = -1;
	if (dwTargetY < nY)
		nDY = 1;
	nDist = dwDist;
	nX += nDist * nDX;
	nY += nDist * nDY;
	if (dwDist > 5)
		AiSetVelocity(hUnit, 0, 0, dwDist);
	return AiMove(ptGame, hUnit, NULL, MONMODE_RUN, nX, nY, 1, AiMoveFlags(bDelete));
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it (it reads the facing of the target and does not use it, as here); 1.10's import order needs D2Common's PathGetTargetFacing in this file */
void __fastcall AiWalkFrom(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, BYTE bDist)
{
	int nX;
	int nY;
	DWORD nTargetX;
	DWORD nTargetY;
	int nDirX;
	int nDirY;

	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	nTargetX = UnitReadX(hTarget);
	nTargetY = UnitReadY(hTarget);
	PathGetTargetFacing(hTarget->ptPath);
	nDirY = 0;
	nDirX = 0;
	if (nTargetX > nX)
		nDirX = -1;
	if (nTargetX < nX)
		nDirX = 1;
	if (nTargetY > nY)
		nDirY = -1;
	if (nTargetY < nY)
		nDirY = 1;
	nX += bDist * nDirX;
	nY += bDist * nDirY;
	AiMove(ptGame, hUnit, NULL, MONMODE_WALK, nX, nY, 1, 0);
}

static __inline void AiRollOffset(D2SEED *ptSeed, BYTE bRange, int *pnDX, int *pnDY)
{
	if (SeedStep(ptSeed) & 1)
	{
		*pnDX = bRange;
		*pnDY = GameRoll(ptSeed, bRange);
	}
	else
	{
		*pnDX = GameRoll(ptSeed, bRange);
		*pnDY = bRange;
	}
	if (SeedStep(ptSeed) & 1)
		*pnDX = -*pnDX;
	if (SeedStep(ptSeed) & 1)
		*pnDY = -*pnDY;
}

BOOL __fastcall AiStepAside(GAME *ptGame, UNIT *hUnit, BYTE bRange)
{
	int nX;
	int nY;
	int nDX;
	int nDY;

	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	AiRollOffset(&hUnit->tSeed, bRange, &nDX, &nDY);
	return AiMove(ptGame, hUnit, NULL, MONMODE_WALK, nX + nDX, nY + nDY, 1, 0);
}

BOOL __fastcall AiStepAsideOther(GAME *ptGame, UNIT *hUnit, UNIT *hOther, BYTE bRange)
{
	int nX;
	int nY;
	int nDX;
	int nDY;

	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	AiRollOffset(&hUnit->tSeed, bRange, &nDX, &nDY);
	return AiMove(ptGame, hUnit, NULL, MONMODE_WALK, nX + nDX, nY + nDY, 1, 0);
}

BOOL __fastcall AiWalkAround(GAME *ptGame, UNIT *hUnit, UNIT *hOther, BYTE bRange)
{
	int nX;
	int nY;
	int nDX;
	int nDY;

	if (hOther == NULL)
		return AiStepAside(ptGame, hUnit, 2);
	nX = UnitReadX(hOther);
	nY = UnitReadY(hOther);
	AiRollOffset(&hUnit->tSeed, bRange, &nDX, &nDY);
	return AiMove(ptGame, hUnit, NULL, MONMODE_WALK, nX + nDX, nY + nDY, 1, 0);
}

BOOL __fastcall AiRunAround(GAME *ptGame, UNIT *hUnit, UNIT *hOther, BYTE bRange)
{
	int nX;
	int nY;
	int nDX;
	int nDY;

	nX = UnitReadX(hOther);
	nY = UnitReadY(hOther);
	AiRollOffset(&hUnit->tSeed, bRange, &nDX, &nDY);
	return AiMove(ptGame, hUnit, NULL, MONMODE_RUN, nX + nDX, nY + nDY, 1, 0);
}

BOOL __fastcall AiWalkToTargetFast(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, BYTE bArg, BOOL bDelete)
{
	int nMode;

	nMode = 6;
	if ((SeedStep(&hUnit->tSeed) & 255) < 128)
		nMode = 5;
	AiSetVelocity(hUnit, nMode, 0, bArg);
	return AiMove(ptGame, hUnit, hTarget, MONMODE_WALK, 0, 0, 1, AiMoveFlags(bDelete));
}

void __fastcall AiSetEvent(UNIT *hUnit, WORD wEvent)
{
	SUnitSetEvent(hUnit, wEvent, NULL);
}

void __fastcall AiThinkSay(GAME *ptGame, UNIT *hUnit, UNIT *hPlayer, WORD wString, BOOL bToClient)
{
	char szText[12];
	SCMDNPCTEXT tMsg;
	CLIENT *ptClient;
	void *ptNode;

	if (wString <= 0 || wString > 65535)
		return;
	if (bToClient)
	{
		ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, 715);
		tMsg.bCmd = AIMSG_SAY;
		tMsg.dwUnitId = UnitGetId(hUnit);
		tMsg.bUnitType = UNIT_MONSTER;
		tMsg.tText.bCount = 1;
		tMsg.tText.aEntry[0].bTag = 3;
		tMsg.tText.aEntry[0].wId = wString;
		SCmdSendUnitMessage(ptClient, &tMsg);
		return;
	}
	sprintf(szText, "%d", wString);
	if (hUnit && hUnit->ptChatNode)
		ChatNodeFree(ptGame->pMemPool, hUnit->ptChatNode);
	ptNode = ChatNodeNew(ptGame->pMemPool, szText, ptGame->nFrame);
	if (ptNode == NULL)
		return;
	if (hUnit)
		hUnit->ptChatNode = ptNode;
	UnitRoomAddToChangedList(hUnit);
	UnitSetFlag0(hUnit, 256);
	EventAdd(ptGame, hUnit, EVENT_CHAT, ChatNodeGetEndFrame(ptNode), 0, 0);
}

BOOL __fastcall AiSetModeToPoint(GAME *ptGame, UNIT *hUnit, int nX, int nY, int eMode)
{
	MONMODECHANGE tReq;

	MonsterModeInit(hUnit, eMode, &tReq);
	PathSetStopDistance(hUnit->ptPath, 1);
	tReq.nX = nX;
	tReq.nY = nY;
	return MonsterModeSet(ptGame, &tReq, TRUE);
}
BOOL __fastcall AiSetModeToPointPathZero(GAME *ptGame, UNIT *hUnit, int nX, int nY, int eMode)
{
	MONMODECHANGE tReq;

	MonsterModeInit(hUnit, eMode, &tReq);
	PathSetStopDistance(hUnit->ptPath, 0);
	tReq.nX = nX;
	tReq.nY = nY;
	return MonsterModeSet(ptGame, &tReq, TRUE);
}

BOOL __fastcall AiMoveToDistance(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int eMode, int nMax, int nDist)
{
	MONMODECHANGE tReq;
	int nSign;
	int nStep;
	int nTargetX;
	int nTargetY;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nSum;
	int nStepX;
	int nStepY;
	int nSignX;
	int nSignY;

	nSign = 1;
	nStep = AiThinkDistance(hUnit, hTarget);
	if (nStep < nDist)
		nSign = -1;
	nStep = AiMoveAbs(nStep - nDist);
	if (nStep > nMax)
		nStep = nMax;
	nTargetX = UnitReadX(hTarget);
	nTargetY = UnitReadY(hTarget);
	nX = UnitReadX(hUnit);
	nY = UnitReadY(hUnit);
	nStepX = 0;
	nStepY = 0;
	nDX = AiMoveAbs(nTargetX - nX);
	nDY = AiMoveAbs(nTargetY - nY);
	nSum = nDX + nDY;
	if (nSum < nStep)
		nSum = nStep;
	if (nSum > 0)
	{
		nStepX = nDX * nStep / nSum;
		nStepY = nDY * nStep / nSum;
		while (nStepX + nStepY < nStep)
		{
			nStepX++;
			nStepY++;
		}
	}
	nSignX = 0;
	nSignY = 0;
	if (nTargetX > nX)
		nSignX = 1;
	if (nTargetX < nX)
		nSignX = -1;
	if (nTargetY > nY)
		nSignY = 1;
	if (nTargetY < nY)
		nSignY = -1;
	MonsterModeInit(hUnit, eMode, &tReq);
	PathSetStopDistance(hUnit->ptPath, 1);
	tReq.nX = nSignX * nStepX * nSign + nX;
	tReq.nY = nSignY * nStepY * nSign + nY;
	return MonsterModeSet(ptGame, &tReq, TRUE);
}

BOOL __fastcall AiWalkToDistance(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nMax, int nDist)
{
	return AiMoveToDistance(ptGame, hUnit, hTarget, 2, nMax, nDist);
}

BOOL __fastcall AiWalkToTargetPart(GAME *ptGame, UNIT *hUnit, void *hArg, UNIT *hTarget, int nDist)
{
	MONMODECHANGE tReq;
	int nLength;
	DWORD nTargetX;
	DWORD nTargetY;
	int nDX;
	int nDY;

	nLength = UnitGetProximityMetric(hUnit, hTarget);
	nTargetX = UnitReadX(hTarget);
	nTargetY = UnitReadY(hTarget);
	if (nLength)
	{
		nDX = (UnitReadX(hUnit) - (int)nTargetX) * nDist / nLength;
		nDY = (UnitReadY(hUnit) - (int)nTargetY) * nDist / nLength;
		MonsterModeInit(hUnit, MONMODE_WALK, &tReq);
		tReq.nX = nTargetX + nDX;
		tReq.nY = nTargetY + nDY;
		return MonsterModeSet(ptGame, &tReq, TRUE);
	}
	return FALSE;
}

UNIT *__fastcall AiGetHostileAttacker(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hAttacker;

	hAttacker = SUnitGetLastAttacker(ptGame, hUnit);
	if (hAttacker == NULL)
		return NULL;
	switch (UnitGetType(hAttacker))
	{
	case UNIT_PLAYER:
		if (!UnitGetMode(hAttacker) || UnitGetMode(hAttacker) == 17)
			return NULL;
		return hAttacker;
	case UNIT_MONSTER:
		if (!UnitGetMode(hAttacker) || UnitGetMode(hAttacker) == MONMODE_DEAD)
			return NULL;
		return SUnitIsHostile(ptGame, hUnit, hAttacker) ? hAttacker : NULL;
	}
	return NULL;
}

void __fastcall AiUseSkillNearby(UNIT *hUnit, int nRange, int nSkill, int eMode)
{
	int nX;
	int nY;

	nX = UnitReadX(hUnit) + (SeedRoll(&hUnit->tSeed, nRange * 2) - nRange);
	nY = UnitReadY(hUnit) + (SeedRoll(&hUnit->tSeed, nRange * 2) - nRange);
	AiUseSkillInMode(SUnitGetGame(hUnit), hUnit, (BYTE)eMode, nSkill, NULL, nX, nY);
}
