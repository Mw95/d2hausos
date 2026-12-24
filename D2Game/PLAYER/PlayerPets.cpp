/* The statement logic of the functions that add, remove, count, move and warp pets, and the one that sends their life, PlayerPetsUpdateMax and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\PLAYER\\PlayerPets.cpp"
#include "D2Macros.h"
#include "../GAME/SCmd.h"
#include "../MONSTER/MonsterMode.h"
#include "PlayerPets.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterRead.h"

#define PETFLAG_NODEATH 256
#define PETFLAG0_KILLED 67108864
#define PETFLAG0_31 0x80000000
#define PETFLAG_TELEPORTED 65536
#define PETNODE_HELD 1

struct PETMSG
{
	DWORD dwPetId;
	DWORD dwOwnerId;
	WORD wClass;
	BYTE unobserved_0a[2];
	int eType;
	PETDATA tData;
};
typedef struct PETMSG PETMSG;

static void __fastcall PlayerPetsSendRemoveEach(GAME *ptGame, UNIT *hUnit, void *pArg);
void PlayerPetsSetBaseMax(GAME *ptGame, UNIT *hPlayer);
static void __fastcall PlayerPetsClearSet(GAME *ptGame, UNIT *hPlayer, PETSET *ptSet, BOOL bRemove, BOOL bKeep);
static void __fastcall PlayerPetsKillUnit(GAME *ptGame, DWORD dwUnitId);
static void __fastcall PlayerPetsSetRemove(GAME *ptGame, PETSET *ptSet, DWORD dwUnitId, BOOL bKill);
static BOOL __fastcall PlayerPetsSetAdd(GAME *ptGame, UNIT *hPlayer, PETSET *ptSet, UNIT *hPet, PETDATA *ptData);
void __fastcall PlayerPetsSendAddEach(GAME *ptGame, UNIT *hUnit, void *pArg);

__inline PETSET *PlayerPetsGetSet(PLAYERPETS *ptPets, int eType)
{
	if (eType >= 0 && eType < sgptDataTables->nNumPetTypes)
		return ptPets->ptSets + eType;
	return NULL;
}

void __fastcall PlayerPetsNew(GAME *ptGame, UNIT *hPlayer)
{
	PLAYERPETS *ptPets;
	PLRINFO *ptInfo;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 154
	D2ASSERT(ptInfo);
	if (ptInfo->ptPets)
		PlayerPetsFree(ptGame, hPlayer);
#line 162
	ptPets = (PLAYERPETS *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PLAYERPETS));
	ptPets->ptSets = NULL;
	ptInfo->ptPets = ptPets;
#line 166
	ptPets->ptSets = (PETSET *)D2ALLOCPOOL(ptGame->pMemPool, sgptDataTables->nNumPetTypes * sizeof(PETSET));
	memset(ptPets->ptSets, 0, sgptDataTables->nNumPetTypes * sizeof(PETSET));
	PlayerPetsSetBaseMax(ptGame, hPlayer);
}

void __fastcall PlayerPetsClearAll(GAME *ptGame, UNIT *hPlayer)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	int eType;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 303
	D2ASSERT(ptInfo);
	ptPets = ptInfo->ptPets;
	if (ptPets == NULL)
		return;
	for (eType = 1; eType < sgptDataTables->nNumPetTypes; eType++)
		PlayerPetsClearSet(ptGame, hPlayer, PlayerPetsGetSet(ptPets, eType), eType == PETTYPE_HIREABLE, eType == PETTYPE_HIREABLE);
	PlayerPetsUpdateMax(ptGame, hPlayer);
}

static void __fastcall PlayerPetsSendRemoveEach(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	PETMSG *ptMsg = (PETMSG *)pArg;

#line 67
	SCmdSendPet(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 0, ptMsg->eType, ptMsg->dwPetId, ptMsg->dwOwnerId, ptMsg->wClass);
}

static void __fastcall PlayerPetsClearSet(GAME *ptGame, UNIT *hPlayer, PETSET *ptSet, BOOL bRemove, BOOL bKeep)
{
	PETNODE *ptNode;
	PETNODE *ptNext;
	UNIT *hPet;
	PETMSG tMsg;
	MONMODECHANGE tChange;

	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
		if (bRemove)
		{
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (hPet)
			{
				memset(&tMsg, 0, sizeof(tMsg));
				tMsg.dwPetId = ptNode->dwUnitId;
				SUnitForEachPlayer(ptGame, PlayerPetsSendRemoveEach, &tMsg);
				DungeonRoomAddNode(UnitGetPathRoom(hPet), 1, UnitGetId(hPet));
				if (!bKeep)
					SUnitFree(ptGame, hPet);
				else if (!(ptNode->dwField00New & PETNODE_HELD))
				{
					ptNode->dwField00New |= PETNODE_HELD;
					ptSet->ptHead = ptNode;
					if (UnitGetPathRoom(hPet))
					{
						MonsterModeInit(hPet, MONMODE_DEATH, &tChange);
						tChange.hTarget = SUnitGetOwner(ptGame, hPet);
						MonsterModeSet(ptGame, &tChange, TRUE);
					}
#line 219
					SCmdSendHirelingHeld(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), (WORD)ptNode->tData.dwHireId, MonsterKillsLogCalcReviveCost(hPet));
				}
			}
		}
		else
			PlayerPetsKillUnit(ptGame, ptNode->dwUnitId);
		if (!bRemove || !bKeep)
		{
			ptSet->nCurrent--;
			ptSet->nMax--;
#line 232
			D2FREEPOOL(ptGame->pMemPool, ptNode);
		}
	}
	if (!ptSet->nCurrent)
		ptSet->ptHead = NULL;
}

static void __fastcall PlayerPetsKillUnit(GAME *ptGame, DWORD dwUnitId)
{
	UNIT *hPet;
	PETMSG tMsg;
	MONMODECHANGE tChange;

	hPet = SUnitFind(ptGame, UNIT_MONSTER, dwUnitId);
	if (hPet == NULL)
		return;
	if (UnitReadFlag(hPet, PETFLAG_NODEATH))
	{
#line 90
		D2WARN(!hPet);
		SUnitFree(ptGame, hPet);
	}
	else
	{
		hPet->dwFlags0 |= PETFLAG0_KILLED;
		if (MonStatsReadFlag(UnitGetClass(hPet), MONSTATS_FLAG_killable))
			SUnitDmgKill(ptGame, hPet, NULL, 0);
		else
		{
			MonsterModeInit(hPet, MONMODE_DEATH, &tChange);
			tChange.hTarget = SUnitGetOwner(ptGame, hPet);
			MonsterModeSet(ptGame, &tChange, TRUE);
		}
	}
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.dwPetId = dwUnitId;
	SUnitForEachPlayer(ptGame, PlayerPetsSendRemoveEach, &tMsg);
}

void __fastcall PlayerPetsFree(GAME *ptGame, UNIT *hPlayer)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	int eType;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 335
	D2ASSERT(ptInfo);
	ptPets = ptInfo->ptPets;
	if (ptPets == NULL)
		return;
	for (eType = 1; eType < sgptDataTables->nNumPetTypes; eType++)
		PlayerPetsClearSet(ptGame, hPlayer, PlayerPetsGetSet(ptPets, eType), eType == PETTYPE_HIREABLE, FALSE);
#line 353
	D2FREEPOOL(ptGame->pMemPool, ptPets->ptSets);
	D2FREEPOOL(ptGame->pMemPool, ptPets);
	ptInfo->ptPets = NULL;
}

__inline DWORD PlayerPetsGetFirstId(UNIT *hPlayer, int eType)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 369
	D2ASSERT(ptInfo);
	if (ptInfo->ptPets == NULL)
		return -1;
	ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
	if (ptSet == NULL)
		return -1;
	if (ptSet->ptHead == NULL)
		return -1;
	return ptSet->ptHead->dwUnitId;
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; live until 1.09d, and 1.14d still has it at this place, uncalled */
int __fastcall PlayerPetsGetMax(UNIT *hPlayer, int eType)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	int nMax;

	nMax = 0;
	ptInfo = UnitGetPlrInfo(hPlayer);
	if (ptInfo && ptInfo->ptPets)
	{
		ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
		if (ptSet)
			nMax = ptSet->nMax;
	}
	return nMax;
}

void __fastcall PlayerPetsSetMax(GAME *ptGame, UNIT *hPlayer, int eType, int nMax)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 512
	D2ASSERT(ptInfo);
	if ((eType == UNIT_MONSTER && nMax != 1) || ptInfo->ptPets == NULL)
		return;
	ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
	if (ptSet == NULL)
		return;
	ptSet->nMax = nMax;
	while (ptSet->nCurrent > nMax && ptSet->nCurrent > 0 && eType != PETTYPE_HIREABLE)
		PlayerPetsRemove(ptGame, hPlayer, PlayerPetsGetFirstId(hPlayer, eType), TRUE);
}

void __fastcall PlayerPetsRemove(GAME *ptGame, UNIT *hPlayer, DWORD dwUnitId, BOOL bKill)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	int eType;
	PETMSG tMsg;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 630
	D2ASSERT(ptInfo);
	ptPets = ptInfo->ptPets;
	if (ptPets == NULL)
		return;
	eType = PlayerPetsGetType(hPlayer, dwUnitId);
	if (eType == PETTYPE_NONE && bKill)
		PlayerPetsKillUnit(ptGame, dwUnitId);
	ptSet = PlayerPetsGetSet(ptPets, eType);
	if (ptSet == NULL)
		return;
	PlayerPetsSetRemove(ptGame, ptSet, dwUnitId, bKill);
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.dwPetId = dwUnitId;
	SUnitForEachPlayer(ptGame, PlayerPetsSendRemoveEach, &tMsg);
}

static void __fastcall PlayerPetsSetRemove(GAME *ptGame, PETSET *ptSet, DWORD dwUnitId, BOOL bKill)
{
	PETNODE *ptNode;
	PETNODE *ptPrev = NULL;
	UNIT *hPet;
	PETMSG tMsg;

	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwUnitId == dwUnitId)
		{
			if (ptPrev)
				ptPrev->ptNext = ptNode->ptNext;
			else
				ptSet->ptHead = ptNode->ptNext;
			memset(&tMsg, 0, sizeof(tMsg));
			tMsg.dwPetId = dwUnitId;
			SUnitForEachPlayer(ptGame, PlayerPetsSendRemoveEach, &tMsg);
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (hPet)
			{
				if (bKill)
					PlayerPetsKillUnit(ptGame, ptNode->dwUnitId);
				else
					hPet->dwFlags0 &= ~PETFLAG0_31;
			}
#line 604
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			ptSet->nCurrent--;
#line 608
			D2ASSERTMSG(ptSet->nCurrent >= 0, "Too many pets removed from list!");
			return;
		}
		ptPrev = ptNode;
	}
}

void __fastcall PlayerPetsRemoveUnit(GAME *ptGame, UNIT *hPlayer, UNIT *hPet)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	PETNODE *ptNode;
	DWORD dwUnitId;
	int eType;
	PETMSG tMsg;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 672
	D2ASSERT(ptInfo);
	dwUnitId = UnitGetId(hPet);
	ptPets = ptInfo->ptPets;
	if (ptPets == NULL)
		return;
	eType = PlayerPetsGetType(hPlayer, dwUnitId);
	if (eType != PETTYPE_HIREABLE)
		PlayerPetsRemove(ptGame, hPlayer, dwUnitId, FALSE);
	ptSet = PlayerPetsGetSet(ptPets, eType);
	if (ptSet == NULL)
		return;
	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwUnitId == dwUnitId)
		{
			ptNode->dwField00New |= PETNODE_HELD;
#line 698
			SCmdSendHirelingHeld(SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__), (WORD)ptNode->tData.dwHireId, MonsterKillsLogCalcReviveCost(hPet));
			break;
		}
	}
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.dwPetId = dwUnitId;
	SUnitForEachPlayer(ptGame, PlayerPetsSendRemoveEach, &tMsg);
}

BOOL __fastcall PlayerPetsInactivate(GAME *ptGame, UNIT *hPlayer, UNIT *hPet)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	PETNODE *ptNode;
	DWORD dwUnitId;
	int eType;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 723
	D2ASSERT(ptInfo);
	dwUnitId = UnitGetId(hPet);
	ptPets = ptInfo->ptPets;
	if (ptPets == NULL)
		return FALSE;
	eType = PlayerPetsGetType(hPlayer, dwUnitId);
	if (eType != PETTYPE_HIREABLE)
		PlayerPetsRemove(ptGame, hPlayer, dwUnitId, FALSE);
	ptSet = PlayerPetsGetSet(ptPets, eType);
	if (ptSet == NULL)
		return FALSE;
	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwUnitId == dwUnitId)
			return TRUE;
	}
	return FALSE;
}

void __fastcall PlayerPetsSendAddEach(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	PETMSG *ptMsg = (PETMSG *)pArg;

	if (!ptMsg->tData.dwSeed && !ptMsg->tData.dwHireId)
#line 830
		SCmdSendPet(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 1, ptMsg->eType, ptMsg->dwPetId, ptMsg->dwOwnerId, ptMsg->wClass);
	else
#line 837
		SCmdSendHireling(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 1, ptMsg->eType, ptMsg->dwPetId, ptMsg->dwOwnerId, ptMsg->wClass, ptMsg->tData.dwSeed, ptMsg->tData.dwHireId);
}

__inline void PlayerPetsRemoveGroup(GAME *ptGame, UNIT *hPlayer, int eType)
{
	PETTYPETXT *ptType;
	UNIT *hPet;
	int nGroup;
	int i;

	if (UnitGetType(hPlayer) != UNIT_PLAYER)
		return;
	ptType = PetTypesGetRec(eType);
	if (ptType == NULL)
		return;
	nGroup = ptType->group;
	if (nGroup <= 0)
		return;
	for (i = 0; i < sgptDataTables->nNumPetTypes; i++)
	{
		if (i == eType)
			continue;
		ptType = PetTypesGetRec(i);
		if (ptType && ptType->group == nGroup)
			for (hPet = PlayerPetsFind(ptGame, hPlayer, i, TRUE); hPet; hPet = PlayerPetsFind(ptGame, hPlayer, i, TRUE))
				PlayerPetsRemove(ptGame, hPlayer, UnitGetId(hPet), TRUE);
	}
}

void __fastcall PlayerPetsAdd(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, int eType, int nMax)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETDATA tData;
	PETMSG tMsg;

	if (UnitGetType(hPlayer) != UNIT_PLAYER)
		return;
	if (eType <= 0 || eType >= sgptDataTables->nNumPetTypes)
		return;
	PlayerPetsRemoveGroup(ptGame, hPlayer, eType);
	PlayerPetsSetMax(ptGame, hPlayer, eType, nMax);
	ptInfo = UnitGetPlrInfo(hPlayer);
	if (ptInfo == NULL || ptInfo->ptPets == NULL)
		return;
	ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
	if (ptSet == NULL)
		return;
	tData.dwSeed = 0;
	tData.dwHireId = 0;
	tData.dwField08New = 0;
	if (!PlayerPetsSetAdd(ptGame, hPlayer, ptSet, hPet, &tData))
		return;
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.eType = eType;
	tMsg.dwPetId = UnitGetId(hPet);
	tMsg.wClass = (WORD)UnitGetClass(hPet);
	tMsg.dwOwnerId = UnitGetId(hPlayer);
	SUnitForEachPlayer(ptGame, PlayerPetsSendAddEach, &tMsg);
}

static BOOL __fastcall PlayerPetsSetAdd(GAME *ptGame, UNIT *hPlayer, PETSET *ptSet, UNIT *hPet, PETDATA *ptData)
{
	PETNODE *ptPet;
	PETNODE *ptLast;
	PETNODE *ptNode;

	if (!ptSet->nMax)
	{
		PlayerPetsUpdateMax(ptGame, hPlayer);
		if (!ptSet->nMax)
		{
			PlayerPetsKillUnit(ptGame, UnitGetId(hPet));
			return FALSE;
		}
	}
	if (ptSet->nCurrent == ptSet->nMax)
	{
		ptPet = ptSet->ptHead;
#line 786
		D2ASSERT(ptPet);
		PlayerPetsSetRemove(ptGame, ptSet, ptPet->dwUnitId, TRUE);
#line 790
		D2ASSERT(ptSet->nCurrent != ptSet->nMax);
	}
	ptLast = ptSet->ptHead;
	if (ptLast)
		while (ptLast->ptNext)
			ptLast = ptLast->ptNext;
#line 802
	ptNode = (PETNODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PETNODE));
	memset(ptNode, 0, sizeof(PETNODE));
	ptNode->dwUnitId = UnitGetId(hPet);
	ptNode->tData.dwSeed = ptData->dwSeed;
	ptNode->tData.dwHireId = ptData->dwHireId;
	ptNode->tData.dwField08New = ptData->dwField08New;
	if (ptLast)
		ptLast->ptNext = ptNode;
	else
		ptSet->ptHead = ptNode;
	ptSet->nCurrent++;
#line 816
	D2ASSERT(ptSet->nCurrent <= ptSet->nMax);
	return TRUE;
}

void __fastcall PlayerPetsSetData(UNIT *hPlayer, int eType, DWORD dwUnitId, PETDATA *ptData)
{
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	PETNODE *ptNode;

	ptPets = (UnitGetPlrInfo(hPlayer))->ptPets;
	if (ptPets == NULL)
		return;
	ptSet = PlayerPetsGetSet(ptPets, eType);
	if (ptSet == NULL)
		return;
	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwUnitId == dwUnitId)
		{
			ptNode->tData.dwSeed = ptData->dwSeed;
			ptNode->tData.dwHireId = ptData->dwHireId;
			ptNode->tData.dwField08New = ptData->dwField08New;
		}
	}
}

void __fastcall PlayerPetsAddData(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, int eType, PETDATA *ptData)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETDATA tData;
	PETMSG tMsg;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 949
	D2ASSERT(ptInfo);
	if (ptInfo->ptPets == NULL)
		return;
	ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
	if (ptSet == NULL)
		return;
	tData.dwSeed = ptData->dwSeed;
	tData.dwHireId = ptData->dwHireId;
	tData.dwField08New = ptData->dwField08New;
	if (!PlayerPetsSetAdd(ptGame, hPlayer, ptSet, hPet, &tData))
		return;
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.eType = eType;
	tMsg.dwPetId = UnitGetId(hPet);
	tMsg.dwOwnerId = UnitGetId(hPlayer);
	tMsg.wClass = (WORD)UnitGetClass(hPet);
	tMsg.tData.dwSeed = ptData->dwSeed;
	tMsg.tData.dwHireId = ptData->dwHireId;
	SUnitForEachPlayer(ptGame, PlayerPetsSendAddEach, &tMsg);
}

int __fastcall PlayerPetsGetType(UNIT *hPlayer, DWORD dwUnitId)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETNODE *ptNode;
	int eType;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 988
	D2ASSERT(ptInfo);
	if (ptInfo->ptPets == NULL)
		return PETTYPE_NONE;
	for (eType = 1; eType < sgptDataTables->nNumPetTypes; eType++)
	{
		ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
		if (ptSet == NULL)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
			if (ptNode->dwUnitId == dwUnitId)
				return eType;
	}
	return PETTYPE_NONE;
}

BOOL __fastcall PlayerPetsReleaseHeld(GAME *ptGame, UNIT *hPlayer, UNIT *hPet)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETNODE *ptNode;
	int eType;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 1026
	D2ASSERT(ptInfo);
	if (ptInfo->ptPets == NULL)
		return FALSE;
	for (eType = 1; eType < sgptDataTables->nNumPetTypes; eType++)
	{
		ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
		if (ptSet == NULL)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
		{
			if (ptNode->dwUnitId == UnitGetId(hPet))
			{
				PETMSG tMsg;

				ptNode->dwField00New &= ~PETNODE_HELD;
				memset(&tMsg, 0, sizeof(tMsg));
				tMsg.dwPetId = ptNode->dwUnitId;
				tMsg.eType = eType;
				tMsg.wClass = (WORD)UnitGetClass(hPet);
				tMsg.dwOwnerId = UnitGetId(hPlayer);
				tMsg.tData.dwSeed = ptNode->tData.dwSeed;
				tMsg.tData.dwHireId = ptNode->tData.dwHireId;
				SUnitForEachPlayer(ptGame, PlayerPetsSendAddEach, &tMsg);
				return TRUE;
			}
		}
	}
	return FALSE;
}

PETDATA *__fastcall PlayerPetsGetData(UNIT *hPlayer, DWORD dwUnitId)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETNODE *ptNode;
	int eType;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 1077
	D2ASSERT(ptInfo);
	if (ptInfo->ptPets == NULL)
		return NULL;
	for (eType = 1; eType < sgptDataTables->nNumPetTypes; eType++)
	{
		ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
		if (ptSet == NULL)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
			if (ptNode->dwUnitId == dwUnitId)
				return &ptNode->tData;
	}
	return NULL;
}

static __inline int PetTypesGetCount(void)
{
	return sgptDataTables->nNumPetTypes;
}

void __fastcall PlayerPetsUpdateMax(GAME *ptGame, UNIT *hPlayer)
{
	PETTYPETXT *ptType;
	SKILLSTXT *ptSkill;
	PLRINFO *ptInfo;
	void *hSkill;
	void *hNext;
	int anMax[256];
	int nSkill;
	int nLevel;
	int nMax;
	int i;

	if (UnitGetType(hPlayer) != UNIT_PLAYER)
		return;
	ptInfo = UnitGetPlrInfo(hPlayer);
	if (ptInfo == NULL || ptInfo->ptPets == NULL)
		return;
	if (hPlayer->ptSkills == NULL)
		return;
	memset(anMax, 0, sizeof(anMax));
	hSkill = SkillsHeadGetFirst(hPlayer->ptSkills);
	while (hSkill)
	{
		hNext = SkillsNodeGetNext(hSkill);
#line 1139
		nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
		nLevel = SkillsCalcNodeLevel(hPlayer, hSkill, 1);
		hSkill = hNext;
		ptSkill = SkillsGetRec(nSkill);
		if (ptSkill && ptSkill->pettype > 0 && ptSkill->pettype < PetTypesGetCount())
		{
			nMax = SkillsCalcSkillsFormula(hPlayer, ptSkill->petmax, nSkill, nLevel);
			if (nMax < 1)
				nMax = 1;
			if (nMax > anMax[ptSkill->pettype])
			{
				anMax[ptSkill->pettype] = nMax;
				PlayerPetsSetMax(ptGame, hPlayer, ptSkill->pettype, nMax);
			}
		}
	}
	for (i = 0; i < PetTypesGetCount(); i++)
	{
		if (anMax[i] <= 0)
		{
			ptType = PetTypesGetRec(i);
			if (ptType)
				PlayerPetsSetMax(ptGame, hPlayer, i, ptType->basemax);
		}
	}
}

void __fastcall PlayerPetsMoveNear(GAME *ptGame, UNIT *hPet, PETNODE *ptNode, GAMEROOM *hRoom, int nX, int nY);

static __inline void PlayerPetsWarpSet(GAME *ptGame, PETSET *ptSet, GAMEROOM *hRoom, int nX, int nY)
{
	PETNODE *ptNode;
	UNIT *hPet;

	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwField00New & PETNODE_HELD)
			continue;
		hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
		if (hPet)
			PlayerPetsMoveNear(ptGame, hPet, ptNode, hRoom, nX, nY);
	}
}

static __inline int PlayerPetsDistance(UNIT *hPlayer, UNIT *hPet)
{
	return PathDistanceSquared(UnitReadX(hPlayer), UnitReadY(hPlayer), UnitReadX(hPet), UnitReadY(hPet));
}

static __inline void PlayerPetsRemoveFar(GAME *ptGame, UNIT *hPlayer, PETSET *ptSet, int nMaxDist)
{
	PETNODE *ptNode;
	PETNODE *ptNext;
	UNIT *hPet;

	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
		if (ptNode->dwField00New & PETNODE_HELD)
			continue;
		hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
		if (hPet == NULL)
			continue;
		if (PlayerPetsDistance(hPlayer, hPet) > nMaxDist)
			PlayerPetsRemove(ptGame, hPlayer, ptNode->dwUnitId, TRUE);
	}
}

static __inline void PlayerPetsKillSet(GAME *ptGame, PETSET *ptSet)
{
	PETNODE *ptNode;
	PETNODE *ptNext;

	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
		PlayerPetsKillUnit(ptGame, ptNode->dwUnitId);
#line 1189
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
	ptSet->ptHead = NULL;
	ptSet->nCurrent = 0;
}

void __fastcall PlayerPetsWarp(GAME *ptGame, UNIT *hPlayer, int nX, int nY)
{
	PETTYPETXT *ptType;
	PLAYERPETS *ptPets;
	GAMEROOM *hRoom;
	PETSET *ptSet;
	int eType;

	ptPets = (UnitGetPlrInfo(hPlayer))->ptPets;
	if (ptPets == NULL)
		return;
	hRoom = UnitGetPathRoom(hPlayer);
	for (eType = 1; eType < sgptDataTables->nNumPetTypes; eType++)
	{
		ptSet = PlayerPetsGetSet(ptPets, eType);
		if (ptSet == NULL)
			continue;
		ptType = PetTypesGetRec(eType);
		if (ptType == NULL)
			continue;
		if (ptType->abFlags[0] & gdwBitMasks[PETTYPETXT_FLAG_warp])
			PlayerPetsWarpSet(ptGame, ptSet, hRoom, nX, nY);
		else if (ptType->abFlags[0] & gdwBitMasks[PETTYPETXT_FLAG_range])
			PlayerPetsRemoveFar(ptGame, hPlayer, ptSet, 1600);
		else
			PlayerPetsKillSet(ptGame, ptSet);
	}
}

void __fastcall PlayerPetsMoveNear(GAME *ptGame, UNIT *hPet, PETNODE *ptNode, GAMEROOM *hRoom, int nX, int nY)
{
	GAMEROOM *hOldRoom;
	BYTE bAct;

	hOldRoom = UnitGetPathRoom(hPet);
	if (hRoom && hPet->bAct != DrlgGetActNum(DungeonRoomGetLevelId(hRoom)))
		StepTeleportUnit(hPet->ptPath, hPet, 0, 0, 0);
	StepTeleportUnit(hPet->ptPath, hPet, hRoom, nX, nY);
	if (hRoom != hOldRoom)
	{
		UnitSetRoomChanged(hPet, 1);
		SUnitUpdateClients(ptGame, hPet, hOldRoom);
	}
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(UnitGetPathRoom(hPet)));
	hPet->bAct = bAct;
	hPet->ptAct = ptGame->ptAct[bAct];
	UnitRoomAddToChangedList(hPet);
	hPet->dwFlags |= PETFLAG_TELEPORTED;
	UnitRoomAddToChangedList(hPet);
	MonsterRestartAi(ptGame, hPet);
	if (!MonsterUnitTestFieldC(hPet) && hPet->ptPath)
		PathSetCollisionMask(hPet->ptPath, 256);
}

static __inline void PlayerPetsRemoveDead(GAME *ptGame, UNIT *hPlayer, PLAYERPETS *ptPets)
{
	PETSET *ptSet;
	PETNODE *ptNode;
	PETNODE *ptNext;
	UNIT *hPet;
	int eType;

	for (eType = 1; eType < sgptDataTables->nNumPetTypes; eType++)
	{
		ptSet = PlayerPetsGetSet(ptPets, eType);
		if (ptSet == NULL || eType == PETTYPE_HIREABLE)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNext)
		{
			ptNext = ptNode->ptNext;
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (hPet == NULL || SUnitIsDead(hPet))
				PlayerPetsRemove(ptGame, hPlayer, ptNode->dwUnitId, FALSE);
		}
	}
}

void __fastcall PlayerPetsSendLife(GAME *ptGame, UNIT *hPlayer)
{
	PETTYPETXT *ptType;
	PLAYERPETS *ptPets;
	CLIENT *ptClient;
	PETSET *ptSet;
	PETNODE *ptNode;
	UNIT *hPet;
	int eType;

	ptPets = (UnitGetPlrInfo(hPlayer))->ptPets;
	if (ptPets == NULL)
		return;
	PlayerPetsRemoveDead(ptGame, hPlayer, ptPets);
#line 1411
	ptClient = SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	for (eType = 1; eType < sgptDataTables->nNumPetTypes; eType++)
	{
		ptSet = PlayerPetsGetSet(ptPets, eType);
		if (ptSet == NULL)
			continue;
		ptType = PetTypesGetRec(eType);
		if (ptType == NULL || !(ptType->abFlags[0] & gdwBitMasks[PETTYPETXT_FLAG_partysend]))
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
		{
			if (ptNode->dwField00New & PETNODE_HELD)
				continue;
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (hPet)
				SCmdSendLife(ptClient, hPet);
		}
	}
}

void __fastcall PlayerPetsForEach(GAME *ptGame, UNIT *hPlayer, PFNPETCALLBACK pfnCallBack, void *pArg)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	PETNODE *ptNode;
	UNIT *hPet;
	int eType;

	ptInfo = UnitGetPlrInfo(hPlayer);
#line 1461
	D2ASSERTCODE(pfnCallBack);
	ptPets = ptInfo->ptPets;
	if (ptPets == NULL)
		return;
	for (eType = 1; eType < sgptDataTables->nNumPetTypes; eType++)
	{
		ptSet = PlayerPetsGetSet(ptPets, eType);
		if (ptSet == NULL)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
		{
			if (ptNode->dwField00New & PETNODE_HELD)
				continue;
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (hPet)
				pfnCallBack(ptGame, hPlayer, hPet, pArg);
		}
	}
}

UNIT *__fastcall PlayerPetsFind(GAME *ptGame, UNIT *hPlayer, int ePetType, BOOL bHeld)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETNODE *ptNode;

	ptInfo = UnitGetPlrInfo(hPlayer);
	if (ptInfo == NULL || ePetType < 0 || ePetType >= sgptDataTables->nNumPetTypes || ptInfo->ptPets == NULL)
		return NULL;
	ptSet = &ptInfo->ptPets->ptSets[ePetType];
	if (ptSet == NULL)
		return NULL;
	ptNode = ptSet->ptHead;
	while (ptNode && !bHeld && (ptNode->dwField00New & PETNODE_HELD))
		ptNode = ptNode->ptNext;
	if (ptNode == NULL)
		return NULL;
	return SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
}

int __fastcall PlayerPetsCount(UNIT *hPlayer)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	int nCount;
	int i;

	ptInfo = UnitGetPlrInfo(hPlayer);
	nCount = 0;
	if (ptInfo == NULL)
		return nCount;
	ptPets = ptInfo->ptPets;
	if (ptPets == NULL)
		return nCount;
	for (i = 0; i < sgptDataTables->nNumPetTypes; i++)
		nCount += ptPets->ptSets[i].nCurrent;
	return nCount;
}

void __fastcall PlayerPetsSendAll(CLIENT *ptClient, UNIT *hPlayer)
{
	PLRINFO *ptInfo;
	GAME *ptGame;
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	PETNODE *ptNode;
	UNIT *hPet;
	DWORD dwOwnerId;
	int eType;

	ptInfo = UnitGetPlrInfo(hPlayer);
	ptGame = SUnitGetGame(hPlayer);
	dwOwnerId = UnitGetId(hPlayer);
	if (ptInfo == NULL || ptGame == NULL)
		return;
	ptPets = ptInfo->ptPets;
	if (ptPets == NULL)
		return;
	for (eType = 0; eType < sgptDataTables->nNumPetTypes; eType++)
	{
		ptSet = &ptPets->ptSets[eType];
		if (ptSet == NULL)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
		{
			if (ptNode->dwField00New & PETNODE_HELD)
				continue;
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (hPet == NULL)
				continue;
			if (eType != PETTYPE_HIREABLE)
				SCmdSendPet(ptClient, 1, eType, ptNode->dwUnitId, dwOwnerId, (WORD)UnitGetClass(hPet));
			else
				SCmdSendHireling(ptClient, 1, PETTYPE_HIREABLE, ptNode->dwUnitId, dwOwnerId, (WORD)UnitGetClass(hPet), ptNode->tData.dwSeed, ptNode->tData.dwHireId);
		}
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (00575070), line 1646; the file has kept its numbers since 1.10 */
BOOL __fastcall PlayerPetsHasHireling(GAME *ptGame, UNIT *hPlayer)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	PETNODE *ptNode;

	ptInfo = UnitGetPlrInfo(hPlayer);
	ptPets = ptInfo->ptPets;
	if (ptPets == NULL)
		return FALSE;
#line 1646
	SUnitGetClient(hPlayer, D2_THIS_FILE, __LINE__);
	for (ptNode = PlayerPetsGetSet(ptPets, PETTYPE_HIREABLE)->ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId))
			return TRUE;
	}
	return FALSE;
}

void PlayerPetsSetBaseMax(GAME *ptGame, UNIT *hPlayer)
{
	PETTYPETXT *ptType;
	int eType;

	for (eType = 0; eType < sgptDataTables->nNumPetTypes; eType++)
	{
		ptType = PetTypesGetRec(eType);
		if (ptType)
			PlayerPetsSetMax(ptGame, hPlayer, eType, ptType->basemax);
	}
}
