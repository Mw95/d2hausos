/* The statement logic of AiStepCommand and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\Ai\\AiGeneral.cpp"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterRead.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "AiTatics.h"
#include "AiGeneral.h"
#include "AiUtil.h"

AIGENERAL *__fastcall AiGeneralNew(GAME *ptGame)
{
	AIGENERAL *ptAi;

#line 27
	ptAi = (AIGENERAL *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(AIGENERAL));
	memset(ptAi, 0, sizeof(AIGENERAL));
	ptAi->dwOwnerId = -1;
	ptAi->dwOwnerType = UNIT_MONSTER;
	ptAi->dwRefUnitType = 1;
	ptAi->dwRefUnitId = -1;
	return ptAi;
}

void __fastcall AiSetParam(UNIT *hUnit, int nIndex, DWORD dwValue)
{
	AIGENERAL *ptAi;

	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL)
		return;
	switch (nIndex)
	{
	case 1:
		ptAi->anParam[0] = dwValue;
		break;
	case 2:
		ptAi->anParam[1] = dwValue;
		break;
	case 3:
		ptAi->anParam[2] = dwValue;
		break;
	}
}

DWORD __fastcall AiGetParam(UNIT *hUnit, int nIndex)
{
	AIGENERAL *ptAi;

	ptAi = MonsterReadAi(hUnit);
	if (ptAi)
	{
		switch (nIndex)
		{
		case 1:
			return ptAi->anParam[0];
		case 2:
			return ptAi->anParam[1];
		case 3:
			return ptAi->anParam[2];
		}
	}
	return 0;
}

extern void AiFreeCommands(GAME *ptGame, AIGENERAL *ptAi);

AICOMMAND *__fastcall AiAddCommand(GAME *ptGame, UNIT *hUnit)
{
	AICOMMAND *ptNode;
	AIGENERAL *ptAi;

	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL)
		return NULL;
#line 101
	ptNode = (AICOMMAND *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(AICOMMAND));
	memset(ptNode, 0, sizeof(AICOMMAND));
	if (ptAi->ptCommandLast == NULL)
	{
		ptAi->ptCommandLast = ptNode;
		ptAi->ptCommand = ptNode;
		ptNode->ptNext = ptNode;
		ptNode->ptPrev = ptNode;
		return ptNode;
	}
	if (ptAi->ptCommandLast == ptAi->ptCommand)
		ptAi->ptCommandLast = ptNode;
	ptNode->ptNext = ptAi->ptCommand;
	ptNode->ptPrev = ptAi->ptCommand->ptPrev;
	ptAi->ptCommand->ptPrev = ptNode;
	ptNode->ptPrev->ptNext = ptNode;
	return ptNode;
}

/* FIT: written for the fold order of the link: no caller and no witness; takes a command out of its ring and frees it */
void __fastcall AiFreeCommand(GAME *ptGame, AICOMMAND *ptNode)
{
	if (ptNode == NULL)
		return;
	ptNode->ptPrev->ptNext = ptNode->ptNext;
	ptNode->ptNext->ptPrev = ptNode->ptPrev;
#line 130
	D2FREEPOOL(ptGame->pMemPool, ptNode);
}

void __fastcall AiPopCommand(GAME *ptGame, UNIT *hUnit)
{
	AIGENERAL *ptAi;
	AICOMMAND *ptNode;

	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL)
		return;
	ptNode = ptAi->ptCommand;
	if (ptNode == NULL)
		return;
	if (ptNode != ptNode->ptNext)
	{
		if (ptAi->ptCommandLast == ptNode)
			ptAi->ptCommandLast = ptNode->ptNext;
		ptAi->ptCommand = ptNode->ptNext;
		ptNode->ptPrev->ptNext = ptNode->ptNext;
		ptNode->ptNext->ptPrev = ptNode->ptPrev;
	}
	else
	{
		ptAi->ptCommandLast = NULL;
		ptAi->ptCommand = NULL;
	}
#line 161
	D2FREEPOOL(ptGame->pMemPool, ptNode);
}

void __fastcall AiClearCommands(GAME *ptGame, UNIT *hUnit)
{
	AIGENERAL *ptAi;

	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL)
		return;
	while (ptAi->ptCommandLast)
		AiPopCommand(ptGame, hUnit);
}

AICOMMAND *__fastcall AiGetCommand(UNIT *hUnit)
{
	AIGENERAL *ptAi;

	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL)
		return NULL;
	return ptAi->ptCommand;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0058eea0) */
void __fastcall AiStepCommand(UNIT *hUnit, int nSteps, AICOMMAND *ptCommand)
{
	AIGENERAL *ptAi;

	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL)
		return;
	if (ptCommand == NULL)
	{
		ptCommand = ptAi->ptCommand;
		if (ptCommand == NULL)
			return;
		if (nSteps < 0)
		{
			nSteps = -nSteps;
			do
			{
				nSteps--;
				ptCommand = ptCommand->ptPrev;
			}
			while (nSteps);
		}
		else
		{
			for (; nSteps; nSteps--)
				ptCommand = ptCommand->ptNext;
		}
	}
	ptAi->ptCommand = ptCommand;
}

__inline AICOMMAND *__fastcall AiFindCommand(UNIT *hUnit, int nCommand, BOOL bMakeCurrent)
{
	AIGENERAL *ptAi;
	AICOMMAND *ptNode;

	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL)
		return NULL;
	if (ptAi->ptCommand == NULL)
		return NULL;
	for (ptNode = ptAi->ptCommand->ptNext; ptNode->nCommand != nCommand && ptNode != ptAi->ptCommand; ptNode = ptNode->ptNext)
		;
	if (ptNode->nCommand != nCommand)
		return NULL;
	if (bMakeCurrent)
		ptAi->ptCommand = ptNode;
	return ptNode;
}

static __inline void AiSetCurrentCommand(UNIT *hUnit, AICOMMAND *ptCommand)
{
	AIGENERAL *ptAi;

	ptAi = MonsterReadAi(hUnit);
	if (ptAi)
		ptAi->ptCommand = ptCommand;
}

void __fastcall AiCommandMinions(GAME *ptGame, UNIT *hUnit, AICOMMAND *ptCommand)
{
	AIGENERAL *ptAi;
	AIMINION *ptMinion;
	AICOMMAND *ptNode;
	UNIT *hOwner;
	UNIT *hMinion;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL || ptAi->ptGame == NULL)
		return;
	hOwner = SUnitFind(ptAi->ptGame, ptAi->dwOwnerType, ptAi->dwOwnerId);
	if (UnitGetType(hOwner) != UNIT_MONSTER)
		return;
	ptAi = MonsterReadAi(hOwner);
	if (ptAi == NULL)
		return;
	for (ptMinion = ptAi->ptMinions; ptMinion; ptMinion = ptMinion->ptNext)
	{
		hMinion = SUnitFind(ptAi->ptGame, UNIT_MONSTER, ptMinion->dwUnitId);
		if (hMinion)
		{
			ptNode = AiAddCommand(ptGame, hMinion);
			if (ptNode)
			{
				memcpy(&ptNode->nCommand, &ptCommand->nCommand, 20);
				AiSetCurrentCommand(hMinion, ptNode);
			}
		}
	}
}

static __inline void AiFreeCommands(GAME *ptGame, AIGENERAL *ptAi)
{
	AICOMMAND *ptNode;

	while (ptAi->ptCommandLast)
	{
		ptNode = ptAi->ptCommand;
		if (ptNode == NULL)
			break;
		if (ptNode != ptNode->ptNext)
		{
			if (ptAi->ptCommandLast == ptNode)
				ptAi->ptCommandLast = ptNode->ptNext;
			ptAi->ptCommand = ptNode->ptNext;
			ptNode->ptPrev->ptNext = ptNode->ptNext;
			ptNode->ptNext->ptPrev = ptNode->ptPrev;
		}
		else
		{
			ptAi->ptCommandLast = NULL;
			ptAi->ptCommand = NULL;
		}
#line 196
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
}

__inline void __fastcall AiPushCommand(GAME *ptGame, UNIT *hUnit, AICOMMAND *ptCommand)
{
	AICOMMAND *ptNode;

	ptNode = AiAddCommand(ptGame, hUnit);
	memcpy(&ptNode->nCommand, &ptCommand->nCommand, 20);
	AiSetCurrentCommand(hUnit, ptNode);
}

AICOMMAND *__fastcall AiFindOrAddCommand(GAME *ptGame, UNIT *hUnit, int nCommand, BOOL bMakeCurrent)
{
	AICOMMAND tCommand;

	if (!AiFindCommand(hUnit, nCommand, bMakeCurrent))
	{
		tCommand.nCommand = nCommand;
		tCommand.nArg1 = 0;
		tCommand.nArg2 = 0;
		tCommand.nArg3 = 0;
		tCommand.nArg4 = 0;
		AiPushCommand(ptGame, hUnit, &tCommand);
	}
	return AiFindCommand(hUnit, nCommand, bMakeCurrent);
}

void __fastcall AiGeneralFree(GAME *ptGame, AIGENERAL *ptAi)
{
	if (ptAi == NULL)
		return;
	if (ptAi->pCell)
		PresetFileListFree(ptGame->pMemPool, ptAi->pCell);
	AiFreeMinionList(ptGame, ptAi->ptMinions);
	AiFreeCommands(ptGame, ptAi);
#line 413
	D2FREEPOOL(ptGame->pMemPool, ptAi);
}

PRESETFILELIST **__stdcall AiGetCell(UNIT *hUnit)
{
	return &MonsterReadAi(hUnit)->pCell;
}

__inline void __fastcall AiSetOwner(GAME *ptGame, UNIT *hUnit, DWORD dwOwnerId, DWORD dwOwnerType, BOOL bFlag01, BOOL bFlag02)
{
	AIGENERAL *ptAi;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptAi = MonsterReadAi(hUnit);
	if (bFlag02)
		AiRecordSetFlags(ptAi, AIFLAG_02, TRUE);
	if (bFlag01)
		AiRecordSetFlags(ptAi, AIFLAG_01, TRUE);
	ptAi->dwOwnerId = dwOwnerId;
	ptAi->dwOwnerType = dwOwnerType;
	ptAi->ptGame = ptGame;
}

void __fastcall AiGetOwnerId(UNIT *hUnit, DWORD *pdwOwnerId, DWORD *pdwOwnerType)
{
	AIGENERAL *ptAi;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
	{
		*pdwOwnerId = -1;
		return;
	}
	ptAi = MonsterReadAi(hUnit);
	if (ptAi->ptGame == NULL)
	{
		*pdwOwnerId = -1;
		return;
	}
	*pdwOwnerId = ptAi->dwOwnerId;
	*pdwOwnerType = ptAi->dwOwnerType;
}

UNIT *__fastcall AiGetOwner(UNIT *hUnit)
{
	AIGENERAL *ptAi;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return NULL;
	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL)
		return NULL;
	if (ptAi->ptGame == NULL)
		return NULL;
	return SUnitFind(ptAi->ptGame, ptAi->dwOwnerType, ptAi->dwOwnerId);
}

__inline void __fastcall AiAddMinion(GAME *ptGame, UNIT *hUnit, UNIT *hMinion)
{
	AIGENERAL *ptAi;
	AIMINION *ptNode;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptAi = MonsterReadAi(hUnit);
#line 499
	ptNode = (AIMINION *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(AIMINION));
	memset(ptNode, 0, sizeof(AIMINION));
	ptNode->dwUnitId = UnitGetId(hMinion);
	if (ptAi->ptMinions)
		ptNode->ptNext = ptAi->ptMinions;
	ptAi->ptMinions = ptNode;
}

void __fastcall AiRemoveFromOwner(UNIT *hUnit)
{
	AIGENERAL *ptAi;
	AIGENERAL *ptOwnerAi;
	AIMINION *ptNode;
	AIMINION *ptPrev;
	GAME *ptGame;
	UNIT *hOwner;
	UNIT *hMinion;
	DWORD dwUnitId;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL || ptAi->ptGame == NULL)
		return;
	hOwner = SUnitFind(ptAi->ptGame, ptAi->dwOwnerType, ptAi->dwOwnerId);
	if (UnitGetType(hOwner) != UNIT_MONSTER)
		return;
	ptOwnerAi = MonsterReadAi(hOwner);
	ptPrev = NULL;
	ptNode = ptOwnerAi->ptMinions;
	dwUnitId = UnitGetId(hUnit);
	ptGame = ptOwnerAi->ptGame;
	for (; ptNode; ptPrev = ptNode, ptNode = ptNode->ptNext)
	{
		if (ptNode->dwUnitId == dwUnitId)
		{
			hMinion = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (hMinion)
				AiSetOwner(ptGame, hMinion, -1, UNIT_MONSTER, FALSE, FALSE);
			if (ptPrev)
				ptPrev->ptNext = ptNode->ptNext;
			else
				ptOwnerAi->ptMinions = ptNode->ptNext;
#line 535
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			return;
		}
	}
}

void __fastcall AiFreeMinions(UNIT *hUnit)
{
	AIGENERAL *ptAi;
	AIGENERAL *ptOwnerAi;
	AIMINION *ptNode;
	AIMINION *ptNext;
	GAME *ptGame;
	UNIT *hOwner;
	UNIT *hMinion;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL || ptAi->ptGame == NULL)
		return;
	hOwner = SUnitFind(ptAi->ptGame, ptAi->dwOwnerType, ptAi->dwOwnerId);
	if (hOwner == NULL || hOwner != hUnit || UnitGetType(hOwner) != UNIT_MONSTER)
		return;
	ptOwnerAi = MonsterReadAi(hOwner);
	ptNode = ptOwnerAi->ptMinions;
	ptGame = ptOwnerAi->ptGame;
	while (ptNode)
	{
		ptNext = ptNode->ptNext;
		hMinion = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
		if (hMinion)
			AiSetOwner(ptGame, hMinion, -1, UNIT_MONSTER, FALSE, FALSE);
#line 567
		D2FREEPOOL(ptGame->pMemPool, ptNode);
		ptNode = ptNext;
	}
	ptOwnerAi->ptMinions = NULL;
}

__inline void __fastcall AiFreeMinionList(GAME *ptGame, AIMINION *ptMinion)
{
	AIMINION *ptNext;

	while (ptMinion)
	{
		ptNext = ptMinion->ptNext;
#line 582
		D2FREEPOOL(ptGame->pMemPool, ptMinion);
		ptMinion = ptNext;
	}
}

void __fastcall AiForEachMinion(UNIT *hUnit, DWORD dwArg1, DWORD dwArg2, PFNAIMINIONFN pfnParty)
{
	AIGENERAL *ptAi;
	AIMINION *ptNode;
	AIMINION *ptNext;
	GAME *ptGame;
	UNIT *hOwner;
	UNIT *hMinion;

#line 590
	D2ASSERTCODE(pfnParty);
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptAi = MonsterReadAi(hUnit);
	if (ptAi == NULL || ptAi->ptGame == NULL)
		return;
	hOwner = SUnitFind(ptAi->ptGame, ptAi->dwOwnerType, ptAi->dwOwnerId);
	if (UnitGetType(hOwner) != UNIT_MONSTER)
		return;
	ptAi = MonsterReadAi(hOwner);
	ptGame = ptAi->ptGame;
	for (ptNode = ptAi->ptMinions; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
		hMinion = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
		if (hMinion)
			pfnParty(hMinion, dwArg1, dwArg2);
	}
}

void __fastcall AiTakeOwner(UNIT *hUnit, DWORD *pdwOwnerId, DWORD *pdwOwnerType, BOOL *pbFlag01, BOOL *pbFlag02, AIMINION **pptMinions)
{
	AIGENERAL *ptAi;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
	{
		*pdwOwnerId = -1;
		return;
	}
	ptAi = MonsterReadAi(hUnit);
	if (ptAi->dwOwnerType != UNIT_MONSTER)
	{
		*pdwOwnerId = -1;
		return;
	}
	*pdwOwnerId = ptAi->dwOwnerId;
	*pdwOwnerType = ptAi->dwOwnerType;
	*pbFlag01 = AiRecordTestFlags(ptAi, AIFLAG_01);
	*pbFlag02 = AiRecordTestFlags(ptAi, AIFLAG_02);
	*pptMinions = ptAi->ptMinions;
	ptAi->dwOwnerId = -1;
	ptAi->ptMinions = NULL;
}

void __fastcall AiRestoreOwner(GAME *ptGame, UNIT *hUnit, DWORD dwOwnerId, DWORD dwOwnerType, BOOL bFlag01, BOOL bFlag02, AIMINION *ptMinions)
{
	AIGENERAL *ptAi;

	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return;
	ptAi = MonsterReadAi(hUnit);
	AiFreeMinionList(ptGame, ptAi->ptMinions);
	AiSetOwner(ptGame, hUnit, dwOwnerId, dwOwnerType, bFlag01, bFlag02);
	ptAi->ptMinions = ptMinions;
}

static __inline void AiPromoteFirstMinion(UNIT *hUnit, AIGENERAL *ptAi)
{
	AIMINION *ptFirst;
	AIMINION *ptNode;
	GAME *ptGame;
	UNIT *hLeader;
	UNIT *hMinion;

	ptFirst = ptAi->ptMinions;
	if (ptFirst == NULL)
		return;
	ptGame = ptAi->ptGame;
	for (ptNode = ptFirst; ptNode; ptNode = ptNode->ptNext)
	{
		hLeader = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
		if (hLeader)
			break;
	}
	if (ptNode == NULL)
		return;
	AiSetOwner(ptGame, hLeader, ptNode->dwUnitId, UNIT_MONSTER, TRUE, TRUE);
	AiSetOwner(ptGame, hUnit, ptNode->dwUnitId, UNIT_MONSTER, FALSE, FALSE);
	AiAddMinion(ptGame, hLeader, hUnit);
	do
	{
		hMinion = SUnitFind(ptGame, UNIT_MONSTER, ptFirst->dwUnitId);
		if (hMinion && hMinion != hLeader)
		{
			AiSetOwner(ptGame, hMinion, ptNode->dwUnitId, UNIT_MONSTER, FALSE, FALSE);
			AiAddMinion(ptGame, hLeader, hMinion);
		}
		ptFirst = ptFirst->ptNext;
	} while (ptFirst);
}

void __fastcall AiPassLeadership(UNIT *hUnit)
{
	AIGENERAL *ptAi;
	AIMINION *ptNode;
	GAME *ptGame;
	UNIT *hMinion;

	ptAi = MonsterReadAi(hUnit);
	if (!AiRecordTestFlags(ptAi, AIFLAG_01))
		return;
	if (AiRecordTestFlags(ptAi, AIFLAG_02))
	{
		AiPromoteFirstMinion(hUnit, ptAi);
		return;
	}
	ptNode = ptAi->ptMinions;
	ptGame = ptAi->ptGame;
	for (; ptNode; ptNode = ptNode->ptNext)
	{
		hMinion = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
		if (hMinion)
			AiSetOwner(ptGame, hMinion, -1, UNIT_MONSTER, FALSE, FALSE);
	}
}

int __fastcall AiGetSpawnClass(UNIT *hMonster)
{
	return MonsterReadAi(hMonster)->nSpawnClass;
}
