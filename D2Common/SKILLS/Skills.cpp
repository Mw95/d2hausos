#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\SKILLS\\Skills.cpp"
#include "../D2Common.h"
#include "../D2CommonImports.h"
#include "D2Macros.h"
#include "SkillsLocal.h"
#include <stddef.h>
#include <string.h>

DWORD __stdcall SkillsCalcNodeLevel(HUNIT hUnit, HSKILL hSkill, DWORD fCombine);
int __stdcall SkillsCalcParamOneByLevel(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcCurveParamOne(int nLevel, DWORD nSkillId);
PTSKILL __stdcall SkillsAddSkill(HUNIT hUnit, DWORD nSkillId);
void __stdcall SkillsSetSkillLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fRemove);
static void __fastcall SkillsRemoveSkill(HUNIT hUnit, DWORD nSkillId, BOOL fDecrement);
void __stdcall SkillsUpdatePassive(HUNIT hUnit, DWORD nSkillId);
PTSKILL __fastcall SkillsFindByKey(HUNIT hUnit, DWORD dwKey, int nItemId);
PTSKILL __fastcall SkillsFindByKeyAnyItem(HUNIT hUnit, DWORD dwKey);
static PTSKILL __fastcall SkillsFindBestNode(HUNIT hUnit, DWORD nSkillId);
void __stdcall SkillsCacheLeftSkill(HUNIT hUnit, DWORD nSkillId, int nItemId);
void __stdcall SkillsCacheRightSkill(HUNIT hUnit, DWORD nSkillId, int nItemId);
struct SKILLSTHIS
{
	void SkillsResetNode(PTSKILL ptSkill);
};
DWORD __stdcall SkillsGetTypeParamThree(DWORD nSkillId);
BOOL __stdcall SkillsAddFieldA(DWORD dwUnitX, DWORD dwUnitY, DWORD dwTargetX, DWORD dwTargetY, DWORD dwRoom, DWORD dwPattern);

static __inline PTSKILL __fastcall SkillsFindNode(HUNIT hUnit, int nSkillId, DWORD dwItemId)
{
	PTSKILLHEAD ptInfo;
	PTSKILL ptNode;

	ptInfo = hUnit->field_c8;
#line 369
	D2ASSERT(ptInfo);
	for (ptNode = ptInfo->ptFirst; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->ptType->id == nSkillId && ptNode->nItemId == dwItemId)
			return ptNode;
	}
	return NULL;
}

static __inline PTSKILL __fastcall SkillsFindNodeAnyItem(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLHEAD ptInfo;
	PTSKILL ptNode;
	PTSKILL ptBest;

	ptInfo = hUnit->field_c8;
#line 387
	D2ASSERT(ptInfo);
	for (ptNode = ptInfo->ptFirst, ptBest = NULL; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->ptType->id == nSkillId)
		{
			if (!ptBest)
				ptBest = ptNode;
			else if (ptNode->nItemId == -1)
				ptBest = ptNode;
			else if (ptBest->nItemId != -1 && (int)(ptNode->dwSkillLevel + ptNode->dwSkillBonus) > (int)(ptBest->dwSkillLevel + ptBest->dwSkillBonus))
				ptBest = ptNode;
		}
	}
	return ptBest;
}

void __stdcall SkillsNothing(DWORD dwUnused1)
{
}

static void __fastcall SkillsApplyPierce(HUNIT hUnit, DWORD nState)
{
	PTSKILL ptSkill;
	int nLevel;
	PTSTATLIST ptList;

	ptSkill = SkillsFindNodeAnyItem(hUnit, 33);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, ptSkill, TRUE);
	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, nState);
	if (nLevel != 0)
	{
		if (ptList == NULL)
		{
			ptList = (PTSTATLIST)D2CommonStatsAllocList(hUnit->dwMemPool, 0, 0, hUnit->eType, hUnit->dwId);
			D2CommonStatsSetListState(ptList, nState);
			D2CommonStatsUnitLinkList(hUnit, ptList);
		}
	}
	else if (ptList != NULL)
	{
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
		ptList = NULL;
	}
	if (ptList != NULL)
		D2CommonStatsListSetValueB(ptList, 166, nLevel);
}

static void __fastcall SkillsApplyIncreasedStamina(HUNIT hUnit, DWORD nState)
{
	PTSKILL ptSkill;
	int nLevel;
	PTSTATLIST ptList;

	ptSkill = SkillsFindNodeAnyItem(hUnit, 141);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, ptSkill, TRUE);
	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, nState);
	if (nLevel != 0)
	{
		if (ptList == NULL)
		{
			ptList = (PTSTATLIST)D2CommonStatsAllocList(hUnit->dwMemPool, 0, 0, hUnit->eType, hUnit->dwId);
			D2CommonStatsSetListState(ptList, nState);
			D2CommonStatsUnitLinkList(hUnit, ptList);
		}
	}
	else if (ptList != NULL)
	{
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
		ptList = NULL;
	}
	if (ptList != NULL)
		D2CommonStatsListSetValueB(ptList, 163, SkillsCalcParamOneByLevel(SKILL_INCREASED_STAMINA, nLevel));
}

static void __fastcall SkillsApplyIronSkin(HUNIT hUnit, DWORD nState)
{
	PTSKILL ptSkill;
	int nLevel;
	PTSTATLIST ptList;

	ptSkill = SkillsFindNodeAnyItem(hUnit, 145);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, ptSkill, TRUE);
	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, nState);
	if (nLevel != 0)
	{
		if (ptList == NULL)
		{
			ptList = (PTSTATLIST)D2CommonStatsAllocList(hUnit->dwMemPool, 0, 0, hUnit->eType, hUnit->dwId);
			D2CommonStatsSetListState(ptList, nState);
			D2CommonStatsUnitLinkList(hUnit, ptList);
		}
	}
	else if (ptList != NULL)
	{
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
		ptList = NULL;
	}
	if (ptList != NULL)
		D2CommonStatsListSetValueB(ptList, 171, SkillsCalcParamOneByLevel(SKILL_IRON_SKIN, nLevel));
}

static void __fastcall SkillsApplyIncreasedSpeed(HUNIT hUnit, DWORD nState)
{
	PTSKILL ptSkill;
	int nLevel;
	PTSTATLIST ptList;

	ptSkill = SkillsFindNodeAnyItem(hUnit, 148);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, ptSkill, TRUE);
	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, nState);
	if (nLevel != 0)
	{
		if (ptList == NULL)
		{
			ptList = (PTSTATLIST)D2CommonStatsAllocList(hUnit->dwMemPool, 0, 0, hUnit->eType, hUnit->dwId);
			D2CommonStatsSetListState(ptList, nState);
			D2CommonStatsUnitLinkList(hUnit, ptList);
		}
	}
	else if (ptList != NULL)
	{
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
		ptList = NULL;
	}
	if (ptList != NULL)
		D2CommonStatsListSetValueB(ptList, 67, SkillsCalcCurveParamOne(nLevel, SKILL_INCREASED_SPEED));
}

static void __fastcall SkillsApplyNaturalResistance(HUNIT hUnit, DWORD nState)
{
	PTSKILL ptSkill;
	int nLevel;
	PTSTATLIST ptList;
	int nValue;

	ptSkill = SkillsFindNodeAnyItem(hUnit, 153);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, ptSkill, TRUE);
	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, nState);
	if (nLevel != 0)
	{
		if (ptList == NULL)
		{
			ptList = (PTSTATLIST)D2CommonStatsAllocList(hUnit->dwMemPool, 0, 0, hUnit->eType, hUnit->dwId);
			D2CommonStatsSetListState(ptList, nState);
			D2CommonStatsUnitLinkList(hUnit, ptList);
		}
	}
	else if (ptList != NULL)
	{
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
		ptList = NULL;
	}
	if (ptList != NULL)
	{
		nValue = SkillsCalcCurveParamOne(nLevel, SKILL_NATURAL_RESISTANCE);
		D2CommonStatsListSetValueB(ptList, 39, nValue);
		D2CommonStatsListSetValueB(ptList, 41, nValue);
		D2CommonStatsListSetValueB(ptList, 43, nValue);
		D2CommonStatsListSetValueB(ptList, 45, nValue);
	}
}

static void __fastcall SkillsApplyPenetrate(HUNIT hUnit, DWORD nState)
{
	PTSKILL ptSkill;
	int nLevel;
	PTSTATLIST ptList;

	ptSkill = SkillsFindNodeAnyItem(hUnit, 23);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, ptSkill, TRUE);
	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, nState);
	if (nLevel != 0)
	{
		if (ptList == NULL)
		{
			ptList = (PTSTATLIST)D2CommonStatsAllocList(hUnit->dwMemPool, 0, 0, hUnit->eType, hUnit->dwId);
			D2CommonStatsSetListState(ptList, nState);
			D2CommonStatsUnitLinkList(hUnit, ptList);
		}
	}
	else if (ptList != NULL)
	{
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
		ptList = NULL;
	}
	if (ptList != NULL)
		D2CommonStatsListSetValueB(ptList, 119, SkillsCalcParamOneByLevel(SKILL_PENETRATE, nLevel));
}

typedef void (__fastcall *PFNAPPLYPASSIVE)(HUNIT hUnit, DWORD nState);

struct PASSIVESKILL
{
 	DWORD		dwState;
 	DWORD		dwSkillId;
 	PFNAPPLYPASSIVE	pfnApplyPassive;
};
typedef struct PASSIVESKILL PASSIVESKILL;

static PASSIVESKILL sgtPassiveSkills[22] =
{
	{ 64, 9, NULL },
	{ 65, 13, NULL },
	{ 66, 18, NULL },
	{ 67, 23, SkillsApplyPenetrate },
	{ 68, 29, NULL },
	{ 69, 33, SkillsApplyPierce },
	{ 70, 37, NULL },
	{ 71, 61, NULL },
	{ 72, 63, NULL },
	{ 73, 65, NULL },
	{ 74, 127, NULL },
	{ 75, 128, NULL },
	{ 76, 129, NULL },
	{ 77, 134, NULL },
	{ 78, 135, NULL },
	{ 79, 136, NULL },
	{ 80, 141, SkillsApplyIncreasedStamina },
	{ 81, 145, SkillsApplyIronSkin },
	{ 82, 148, SkillsApplyIncreasedSpeed },
	{ 83, 153, SkillsApplyNaturalResistance },
	{ 152, 252, NULL },
	{ 155, 263, NULL },
};

DWORD __stdcall SkillsLookupKeyAFromKeyB(DWORD dwKeyB)
{
	int i;

	for (i = 0; i < (int)arrsize(sgtPassiveSkills); i++)
		if (sgtPassiveSkills[i].dwSkillId == dwKeyB)
			return sgtPassiveSkills[i].dwState;
	return 0;
}

DWORD __stdcall SkillsLookupKeyBFromKeyA(DWORD dwKeyA)
{
	int i;

	for (i = 0; i < (int)arrsize(sgtPassiveSkills); i++)
		if (sgtPassiveSkills[i].dwState == dwKeyA)
			return sgtPassiveSkills[i].dwSkillId;
	return 0;
}

void __stdcall SkillsUpdatePassive(HUNIT hUnit, DWORD nSkillId)
{
	int i;

	for (i = 0; i < (int)arrsize(sgtPassiveSkills); i++)
	{
		if (sgtPassiveSkills[i].dwSkillId == nSkillId)
		{
			if (sgtPassiveSkills[i].pfnApplyPassive == NULL)
				return;
#line 328
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtPassiveSkills[i].pfnApplyPassive), "sgtPassiveSkills[i].pfnApplyPassive");

			sgtPassiveSkills[i].pfnApplyPassive(hUnit, sgtPassiveSkills[i].dwState);
			D2CommonStatsUnitSetActiveStateValue(hUnit, sgtPassiveSkills[i].dwState, TRUE);
			return;
		}
	}
}

void __stdcall SkillsRefreshPassives(HUNIT hUnit)
{
	int i;

	for (i = 0; i < (int)arrsize(sgtPassiveSkills); i++)
	{
		if (sgtPassiveSkills[i].pfnApplyPassive == NULL)
			continue;
		if (SkillsFindNodeAnyItem(hUnit, sgtPassiveSkills[i].dwSkillId) == NULL)
			continue;
		if (!D2CommonStatsGetState(hUnit, sgtPassiveSkills[i].dwState))
			continue;
#line 353
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtPassiveSkills[i].pfnApplyPassive),
			"sgtPassiveSkills[i].pfnApplyPassive");
		sgtPassiveSkills[i].pfnApplyPassive(hUnit, sgtPassiveSkills[i].dwState);
		D2CommonStatsUnitSetActiveStateValue(hUnit, sgtPassiveSkills[i].dwState, TRUE);
	}
}

DWORD __stdcall SkillsGetNodeModeIfAny(DWORD dwUnit, PTSKILL ptSkill)
{
	if (ptSkill)
		return ptSkill->dwAnimMode;
	return 0;
}

DWORD __stdcall SkillsGetNodeShiver(HSKILL hSkill)
{
	if (hSkill)
		return hSkill->ptType->Shiver;
	return 0;
}

DWORD __stdcall SkillsGetNodeRange(HSKILL hSkill)
{
	if (hSkill)
		return hSkill->ptType->dwRangeType;
	return 0;
}

PTSKILLHEAD __stdcall SkillsAllocNode(void *pPool)
{
	PTSKILLHEAD ptInfo;
	unsigned i;

#line 453
	ptInfo = (PTSKILLHEAD)D2ALLOCPOOL(pPool, 24);
	for (i = 0; i < 24 / sizeof(DWORD); i++)
		((DWORD *)ptInfo)[i] = 0;
	ptInfo->pPool = (struct D2POOLSYSTEM *)pPool;
	return ptInfo;
}

void __stdcall SkillsRebuildCaches(HUNIT hUnit)
{
	if (SkillsFindByKey(hUnit, SKILL_ATTACK, -1) == NULL)
	{
		SkillsAddSkill(hUnit, SKILL_ATTACK);
		SkillsAddSkill(hUnit, SKILL_KICK);
		SkillsAddSkill(hUnit, SKILL_THROW);
		SkillsAddSkill(hUnit, SKILL_ITEM_START);
		SkillsAddSkill(hUnit, SKILL_BOOK_OF_IDENTIFY);
		SkillsAddSkill(hUnit, SKILL_SCROLL_OF_TOWNPORTAL);
		SkillsAddSkill(hUnit, SKILL_BOOK_OF_TOWNPORTAL);
		switch (hUnit->dwClassId)
		{
		case 2:
		case 5:
			SkillsAddSkill(hUnit, SKILL_UNSUMMON);
			break;
		case 4:
			SkillsAddSkill(hUnit, SKILL_LEFT_HAND_THROW);
			SkillsAddSkill(hUnit, SKILL_LEFT_HAND_SWING);
			break;
		case 6:
			SkillsAddSkill(hUnit, SKILL_LEFT_HAND_SWING);
			SkillsAddSkill(hUnit, SKILL_UNSUMMON);
			break;
		}
	}
	if (D2CommonUnitGetLeftSkill(hUnit) == NULL)
		SkillsCacheLeftSkill(hUnit, SKILL_ATTACK, -1);
	if (D2CommonUnitGetRightSkill(hUnit) == NULL)
		SkillsCacheRightSkill(hUnit, SKILL_ATTACK, -1);
}

PTSKILL __stdcall SkillsNodeGetNext(PTSKILL ptSkill)
{
#line 512
	D2ASSERT(ptSkill);
	return ptSkill->ptNext;
}

PTSKILL __stdcall SkillsHeadGetFirst(PTSKILLHEAD ptInfo)
{
#line 521
	D2ASSERT(ptInfo);
	return ptInfo->ptFirst;
}

PTSKILL __fastcall SkillsHeadGetLeftSkill(PTSKILLHEAD ptInfo)
{
#line 530
	D2ASSERT(ptInfo);
	return ptInfo->ptLeftSkill;
}

PTSKILL __fastcall SkillsHeadGetRightSkill(PTSKILLHEAD ptInfo)
{
#line 539
	D2ASSERT(ptInfo);
	return ptInfo->ptRightSkill;
}

void __fastcall SkillsHeadSetThirdCached(PTSKILLHEAD ptInfo, PTSKILL ptSkill)
{
#line 548
	D2ASSERT(ptInfo);
	ptInfo->ptUsedSkill = ptSkill;
}

PTSKILL __fastcall SkillsHeadGetThirdCached(PTSKILLHEAD ptInfo)
{
	if (ptInfo != NULL)
		return ptInfo->ptUsedSkill;
	return NULL;
}

PTSKILL __fastcall SkillsFindByKey(HUNIT hUnit, DWORD dwKey, int nItemId)
{
	return SkillsFindNode(hUnit, dwKey, nItemId);
}

PTSKILL __fastcall SkillsFindByKeyAnyItem(HUNIT hUnit, DWORD dwKey)
{
	return SkillsFindNodeAnyItem(hUnit, dwKey);
}

void __stdcall SkillsDecrementSkill(HUNIT hUnit, DWORD nSkillId)
{
	SkillsRemoveSkill(hUnit, nSkillId, TRUE);
}

static void __fastcall SkillsRemoveSkill(HUNIT hUnit, DWORD nSkillId, BOOL fDecrement)
{
	PTSKILLHEAD ptInfo;
	PTSKILL ptSkill;
	PTSKILL ptPrev;
	PTSKILL ptLeft;
	PTSKILL ptRight;
	DWORD dwId08;
	DWORD dwId0c;
	DWORD nState;

	ptInfo = hUnit->field_c8;
	ptPrev = NULL;
	ptSkill = ptInfo->ptFirst;
	ptLeft = ptInfo->ptLeftSkill;
	ptRight = ptInfo->ptRightSkill;
	dwId08 = ptLeft != NULL ? ptLeft->ptType->id : 0;
	dwId0c = ptRight != NULL ? ptRight->ptType->id : 0;

	nState = SkillsLookupKeyAFromKeyB(nSkillId);
	if (nState != 0)
		D2CommonStatsUnitSetActiveStateBit(hUnit, nState, FALSE);

	if (ptLeft != NULL && nSkillId == dwId08)
		SkillsCacheLeftSkill(hUnit, SKILL_ATTACK, -1);
	if (ptRight != NULL && nSkillId == dwId0c)
		SkillsCacheRightSkill(hUnit, SKILL_ATTACK, -1);
#line 572
	if (ptInfo->ptUsedSkill != NULL && nSkillId == SkillsGetNodeType(ptInfo->ptUsedSkill))
		ptInfo->ptUsedSkill = NULL;

	while (ptSkill != NULL && ptSkill->ptType->id != nSkillId)
	{
		ptPrev = ptSkill;
		ptSkill = ptSkill->ptNext;
	}
	if (ptSkill != NULL && (!fDecrement || (int)--ptSkill->dwSkillLevel <= 0))
	{
		if (ptPrev != NULL)
			ptPrev->ptNext = ptSkill->ptNext;
		else
			ptInfo->ptFirst = ptSkill->ptNext;
#line 632
		D2FREEPOOL(hUnit->dwMemPool, ptSkill);
	}
	SkillsUpdatePassive(hUnit, nSkillId);
}

PTSKILL __stdcall SkillsExchangeSelected(HUNIT hUnit, PTSKILL ptNewSelected)
{
	PTSKILLHEAD ptHead;
	PTSKILL ptOld = NULL;

	ptHead = hUnit->field_c8;
	if (ptHead != NULL)
	{
		ptOld = ptHead->ptSelected;
		ptHead->ptSelected = ptNewSelected;
	}
	return ptOld;
}

PTSKILL __stdcall SkillsGetSelectedUnsafe(HUNIT hUnit)
{
	return hUnit->field_c8->ptSelected;
}

void __stdcall SkillsFreeList(HUNIT hUnit)
{
	PTSKILLHEAD ptHead;
	PTSKILL ptNode;
	PTSKILL ptNext;

	ptHead = hUnit->field_c8;
	if (ptHead == NULL)
		return;
	ptNode = ptHead->ptFirst;
	while (ptNode != NULL)
	{
		ptNext = ptNode->ptNext;
#line 685
		D2FREEPOOL(hUnit->dwMemPool, ptNode);
		ptNode = ptNext;
	}
#line 688
	D2FREEPOOL(hUnit->dwMemPool, ptHead);
	hUnit->field_c8 = NULL;
}

PTSKILL __stdcall SkillsAddSkill(HUNIT hUnit, DWORD nSkillId)
{
	DWORD nState;
	PTSKILLTYPEINFO ptType;
	PTSKILL ptSkill;
	PTSKILLHEAD ptInfo;
	PTSKILL ptLast;
	BOOL fFound = FALSE;
	unsigned i;

	nState = SkillsLookupKeyAFromKeyB(nSkillId);
	if (nState != 0)
		D2CommonStatsUnitSetActiveStateBit(hUnit, nState, TRUE);
	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
#line 709
	D2ASSERTMSG(ptType, "Attempt to add a skill that doesn't exist!");
	ptSkill = (PTSKILL)D2CommonUnitGetFirstSkill(hUnit);
	while (ptSkill != NULL && !fFound)
	{
		if (ptSkill->ptType == ptType && ptSkill->nItemId == -1)
			fFound = TRUE;
		else
			ptSkill = ptSkill->ptNext;
	}
	if (!fFound)
	{
		ptInfo = hUnit->field_c8;
#line 726
		ptSkill = (PTSKILL)D2ALLOCPOOL(ptInfo->pPool, sizeof(SKILL));
		for (i = 0; i < sizeof(SKILL) / sizeof(DWORD); i++)
			((DWORD *)ptSkill)[i] = 0;
		ptSkill->ptType = ptType;
		if (hUnit->eType == UNIT_MONSTER)
		{
			switch (D2CommonMonsterUnitGetTypeLocalIndex(hUnit))
			{
			case 360:
			case 558:
				ptSkill->dwAnimMode = 8;
				break;
			default:
				ptSkill->dwAnimMode = ptType->dwMonAnimMode;
				break;
			}
		}
		else if (hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == 6 && nSkillId == SKILL_LEFT_HAND_SWING)
			ptSkill->dwAnimMode = 16;
		else
			ptSkill->dwAnimMode = ptType->dwAnimMode;
		ptSkill->dwSkillLevel = 1;
		ptSkill->nItemId = -1;
		ptSkill->ptNext = NULL;
		if (ptInfo->ptFirst != NULL)
		{
			ptLast = ptInfo->ptFirst;
			while (ptLast->ptNext != NULL)
				ptLast = ptLast->ptNext;
			ptLast->ptNext = ptSkill;
		}
		else
		{
			ptInfo->ptFirst = ptSkill;
		}
		SkillsUpdatePassive(hUnit, nSkillId);
		return ptSkill;
	}

	if ((int)ptSkill->dwSkillLevel < 20 && hUnit->eType != UNIT_MONSTER)
	{
		ptSkill->dwSkillLevel++;
#line 783
		D2ASSERTMSG((int)ptSkill->dwSkillLevel <= 20 || hUnit->eType == UNIT_MONSTER, "Skill set beyond max level!");
		SkillsUpdatePassive(hUnit, nSkillId);
		return ptSkill;
	}
	SkillsUpdatePassive(hUnit, nSkillId);
	return ptSkill;
}

void __stdcall SkillsSetSkillLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fRemove)
{
	PTSKILL ptSkill;

	if (nLevel == 0)
	{
		if (fRemove)
		{
			SkillsRemoveSkill(hUnit, nSkillId, FALSE);
		}
		else
		{
			ptSkill = SkillsFindByKey(hUnit, nSkillId, -1);
			if (!ptSkill)
				return;
			ptSkill->dwSkillLevel = 0;
		}
	}
	else
	{
		ptSkill = SkillsFindByKey(hUnit, nSkillId, -1);
		if (ptSkill == NULL)
		{
			ptSkill = SkillsAddSkill(hUnit, nSkillId);
#line 828
			D2ASSERTMSG(ptSkill, "Unable to add skill!");
		}
		ptSkill->dwSkillLevel = nLevel;
#line 834
		D2ASSERTMSG(hUnit->eType == UNIT_MONSTER || nLevel <= 20, "Skill set beyond max level!");

	}
	SkillsUpdatePassive(hUnit, nSkillId);
}

static void SkillsSetItemSkill(HUNIT hUnit, int nItemId, DWORD nSkillId, int nLevel, int nCharges, BOOL fRemove)
{
	PTSKILLTYPEINFO ptType;
	PTSKILLHEAD ptInfo;
	PTSKILL ptSkill;
	PTSKILL ptPrev;
	DWORD dwLeft;
	DWORD dwRight;
	unsigned i;

	if (hUnit->eType != UNIT_PLAYER || nLevel == 0)
		return;
	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
#line 859
	D2ASSERTMSG(ptType, "Attempt to add a skill that doesn't exist!");
	ptInfo = hUnit->field_c8;
	if (fRemove)
	{
		dwLeft = ptInfo->ptLeftSkill->ptType->id;
		dwRight = ptInfo->ptRightSkill->ptType->id;
		if (nSkillId == dwLeft)
			SkillsCacheLeftSkill(hUnit, SKILL_ATTACK, -1);
		if (nSkillId == dwRight)
			SkillsCacheRightSkill(hUnit, SKILL_ATTACK, -1);
		if (ptInfo->ptUsedSkill != NULL && nSkillId == ptInfo->ptUsedSkill->ptType->id)
			ptInfo->ptUsedSkill = NULL;
		ptPrev = NULL;
		for (ptSkill = ptInfo->ptFirst; ptSkill != NULL; ptSkill = ptSkill->ptNext)
		{
			if (ptSkill->nItemId == nItemId && ptSkill->ptType == ptType)
			{
				if (ptPrev != NULL)
					ptPrev->ptNext = ptSkill->ptNext;
				else
					ptInfo->ptFirst = ptSkill->ptNext;
#line 891
				D2FREEPOOL(hUnit->dwMemPool, ptSkill);
				return;
			}
			ptPrev = ptSkill;
		}
	}
	else
	{
		ptPrev = NULL;
		for (ptSkill = ptInfo->ptFirst; ptSkill != NULL; ptSkill = ptSkill->ptNext)
		{
			if (ptSkill->nItemId == nItemId && ptSkill->ptType == ptType)
			{
				ptSkill->dwSkillLevel = nLevel;
				ptSkill->nCharges = nCharges;
				return;
			}
			ptPrev = ptSkill;
		}
#line 913
		ptSkill = (PTSKILL)D2ALLOCPOOL(ptInfo->pPool, sizeof(SKILL));
		for (i = 0; i < sizeof(SKILL) / sizeof(DWORD); i++)
			((DWORD *)ptSkill)[i] = 0;
		ptSkill->ptType = ptType;
		switch (ptType->dwAnimMode)
		{
		case 7:
		case 8:
		case 10:
		case 11:
		case 18:
			ptSkill->dwAnimMode = ptType->dwAnimMode;
			break;
		default:
			ptSkill->dwAnimMode = 10;
			break;
		}
		ptSkill->dwSkillLevel = nLevel;
		ptSkill->nCharges = nCharges;
		ptSkill->nItemId = nItemId;
		ptSkill->ptNext = NULL;
		if (ptPrev != NULL)
			ptPrev->ptNext = ptSkill;
		else
			ptInfo->ptFirst = ptSkill;
	}
}

void __stdcall ITEMSUnpackCharges(int nValue, int *pnSkillId, int *pnLevel, int *pnCharges, int *pnMaxCharges);

void __stdcall SkillsUpdateItemSkills(HUNIT hUnit, HUNIT hItem, BOOL fRemove)
{
	int nStat;
	int nValue;
	int nSkillId;
	int nLevel;
	int nCharges;
	int nMaxCharges;

	for (nStat = 204; nStat <= 213; nStat++)
	{
		nValue = D2CommonStatsUnitGetValue(hItem, nStat);
		if (nValue == 0)
			break;
		ITEMSUnpackCharges(nValue, &nSkillId, &nLevel, &nCharges, &nMaxCharges);
		SkillsSetItemSkill(hUnit, hItem->dwId, nSkillId, nLevel, nCharges, fRemove);
	}
}

int __stdcall SkillsGetNodeItemId(HSKILL hSkill)
{
#line 971
	D2ASSERT(hSkill);
	return hSkill->nItemId;
}

BOOL __stdcall SkillsGetNodeItemData(HSKILL hSkill, int *pnItemId, DWORD *pnSkillId, DWORD *pnLevel, int *pnCharges)
{
#line 981
	D2ASSERT(hSkill);
	if (hSkill->nItemId == -1)
		return FALSE;
	if (pnItemId != NULL)
		*pnItemId = hSkill->nItemId;
	if (pnSkillId != NULL)
		*pnSkillId = hSkill->ptType->id;
	if (pnLevel != NULL)
		*pnLevel = hSkill->dwSkillLevel;
	if (pnCharges != NULL)
		*pnCharges = hSkill->nCharges;
	return TRUE;
}

BOOL __stdcall SkillsSetNodeCharges(HSKILL hSkill, int nCharges)
{
#line 1003
	D2ASSERT(hSkill);
	if (hSkill->nItemId == -1)
		return FALSE;
	hSkill->nCharges = nCharges;
	return TRUE;
}

void __stdcall SkillsCacheLeftSkill(HUNIT hUnit, DWORD nSkillId, int nItemId)
{
	BOOL fFound;
	PTSKILLTYPEINFO ptTable;
	PTSKILL ptNode;

	ptTable = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
#line 1019
	D2ASSERT(ptTable);
	ptNode = (PTSKILL)D2CommonUnitGetFirstSkill(hUnit);
	fFound = FALSE;
	while (ptNode != NULL && !fFound)
	{
		if (ptNode->ptType == ptTable && ptNode->nItemId == nItemId)
			fFound = TRUE;
		else
			ptNode = ptNode->ptNext;
	}
	if (fFound)
		hUnit->field_c8->ptLeftSkill = ptNode;
}

void __stdcall SkillsCacheRightSkill(HUNIT hUnit, DWORD nSkillId, int nItemId)
{
	BOOL fFound;
	PTSKILLTYPEINFO ptTable;
	PTSKILL ptNode;

	ptTable = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
#line 1042
	D2ASSERT(ptTable);
	ptNode = (PTSKILL)D2CommonUnitGetFirstSkill(hUnit);
	fFound = FALSE;
	while (ptNode != NULL && !fFound)
	{
		if (ptNode->ptType == ptTable && ptNode->nItemId == nItemId)
			fFound = TRUE;
		else
			ptNode = ptNode->ptNext;
	}
	if (fFound)
		hUnit->field_c8->ptRightSkill = ptNode;
}

DWORD __stdcall SkillsGetNodeType(HSKILL hSkill)
{
#line 1065
	D2ASSERT(hSkill);
	return hSkill->ptType->id;
}

#define NUM_SKILLS_PER_MONSTER	5

DWORD __fastcall SkillsGetNodeSlot(HUNIT hUnit, PTSKILL ptSkill)
{
	DWORD dwKey;
	DWORD dwClassId;
	BYTE *pbMonStats;
	int nI;

#line 1074
	D2ASSERT(ptSkill);
	if (UnitGetType (hUnit) == 0)
		return ptSkill->ptType->seqnum;
#line 1082
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	dwClassId = hUnit->dwClassId;
	dwKey = ptSkill->ptType->id;
	if (dwKey == 199)
		return 0;
	pbMonStats = (BYTE *)D2CommonMonsterTblsGetStats(dwClassId);
	for (nI = 0; nI < NUM_SKILLS_PER_MONSTER; nI++)
		if (*(DWORD *)(pbMonStats + offsetof(MONSTATS, Skill1) + nI * 4) == dwKey)
			return pbMonStats[offsetof(MONSTATS, Skill1Seq) + nI];
	return 0;
}

static __inline int SkillsGetTypeCost(HUNIT hUnit, PTSKILL ptSkill, PTSKILLTYPEINFO ptData)
{
	int n;

	n = (int)SkillsCalcNodeLevel(hUnit, ptSkill, TRUE) - 1;
#line 1134
	D2ASSERT(ptData);
	if (n < 0)
		n = 0;
	return (int)((ptData->mana + ptData->lvlmana * n) << ptData->manashift);
}

int __stdcall ITEMSGetQuiver(HUNIT hItem);
BOOL __stdcall UnitIsBarbarian(HUNIT hUnit);

static __inline BOOL SkillsTestThrowPair(HUNIT *phItem, HUNIT hOther)
{
	if (!D2CommonITEMSGetTypeThrowable(*phItem) || !D2CommonITEMSGetTypeThrowable(hOther) || !D2CommonITEMSValidateQuantity(*phItem) || !D2CommonITEMSValidateQuantity(hOther))
		return FALSE;
	return TRUE;
}

static int __fastcall SkillsTestWeapon(HUNIT hUnit, HSKILL hSkill)
{
	DWORD nSkillId;
	DWORD dwClass;
	PTINVENTORY ptInventory;
	DWORD eType;
	HUNIT hItem;
	HUNIT hOther;
	DWORD nLoc;
	BOOL fPrimaryWeapon;
	int nResult;

#line 1266
	nSkillId = SkillsGetNodeType(hSkill);
	dwClass = hUnit->dwClassId;
	eType = hUnit->eType;
	ptInventory = (PTINVENTORY)hUnit->ptInventory;
	switch (nSkillId)
	{
	case 0:
	case 7:
	case 11:
	case 12:
	case 16:
	case 21:
	case 22:
	case 26:
	case 27:
	case 31:
		if (!D2CommonINVENTORYGetWeapon(ptInventory, &hItem, &nLoc, &fPrimaryWeapon))
			break;
		if (nLoc == 5)
			hOther = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 4);
		else
			hOther = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 5);
		if (hOther)
			break;
		if (ITEMSIsA(hItem, 27) || ITEMSIsA(hItem, 35))
		{
			nResult = (int)D2CommonStatsGetTotalValue(hItem, 157);
			if (nResult == 0)
				return nResult;
			if (nSkillId == 0 || nSkillId == 12 || nSkillId == 26)
				return TRUE;
			return FALSE;
		}
		if (ITEMSGetQuiver(hItem))
			return FALSE;
		break;

	case 2:
		nResult = 0;
		if (UnitIsBarbarian(hUnit))
		{
			if (D2CommonINVENTORYGetWeapon(ptInventory, &hItem, &nLoc, &fPrimaryWeapon))
			{
				if (!fPrimaryWeapon)
				{
					if (nLoc == 5)
						hItem = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 4);
					else
						hItem = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 5);
				}
				if (hItem != NULL)
				{
					nResult = (int)D2CommonITEMSGetTypeThrowable(hItem);
					if (!nResult)
						nResult = (int)D2CommonStatsGetTotalValue(hItem, 125);
				}
			}
		}
		else if (D2CommonINVENTORYGetWeapon(ptInventory, &hItem, &nLoc, &fPrimaryWeapon) && fPrimaryWeapon)
		{
			nResult = (int)D2CommonITEMSGetTypeThrowable(hItem);
			if (!nResult)
				nResult = (int)D2CommonStatsGetTotalValue(hItem, 125);
		}
		return nResult;

	case 4:
		nResult = 0;
		if (eType != UNIT_PLAYER || dwClass != 4)
			return FALSE;
		if (D2CommonINVENTORYGetWeapon(ptInventory, &hItem, &nLoc, &fPrimaryWeapon))
		{
			if (fPrimaryWeapon)
			{
				if (nLoc == 5)
					hOther = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 4);
				else
					hOther = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 5);
				if (hOther != NULL)
				{
					nResult = (int)D2CommonITEMSGetTypeThrowable(hOther);
					if (!nResult)
						nResult = (int)D2CommonStatsGetTotalValue(hOther, 125);
				}
			}
			else
			{
				nResult = (int)D2CommonITEMSGetTypeThrowable(hItem);
				if (!nResult)
					nResult = (int)D2CommonStatsGetTotalValue(hItem, 125);
			}
		}
		return nResult;

	case 5:
		nResult = 0;
		if (UnitIsBarbarian(hUnit))
		{
			if (D2CommonINVENTORYGetWeapon(ptInventory, &hItem, &nLoc, &fPrimaryWeapon))
			{
				if (fPrimaryWeapon)
				{
					if (nLoc == 5)
						hOther = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 4);
					else
						hOther = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 5);
					if (hOther != NULL)
						nResult = (int)ITEMSIsA(hOther, 45);
				}
				else
					nResult = (int)ITEMSIsA(hItem, 45);
			}
			return nResult;
		}
		return FALSE;

	case 73:
		nResult = FALSE;
		if (eType == UNIT_PLAYER && D2CommonINVENTORYGetWeapon(ptInventory, &hItem, &nLoc, &fPrimaryWeapon) && ITEMSIsA(hItem, 32))
			nResult = TRUE;
		return nResult;

	case 217:
	case 218:
	case 219:
	case 220:
		if ((int)hSkill->dwCount > 0)
			break;
		return FALSE;

	case 10:
	case 14:
	case 19:
	case 24:
	case 30:
	case 34:
		hItem = (HUNIT)D2CommonINVENTORYFindEquippedMatch(ptInventory);
		if (hItem == NULL)
			return FALSE;
		if (ITEMSIsA(hItem, 33) || ITEMSIsA(hItem, 44))
			break;
		return FALSE;

	case 15:
	case 20:
	case 25:
	case 35:
		hItem = (HUNIT)D2CommonINVENTORYFindEquippedMatch(ptInventory);
		if (hItem == NULL)
			return FALSE;
		if (!ITEMSIsA(hItem, 44))
			return FALSE;
		if (D2CommonITEMSGetTypeThrowable(hItem))
			break;
		return FALSE;

	case 140:
		if (eType != UNIT_PLAYER || dwClass != 4)
			return FALSE;
		if (!D2CommonINVENTORYGetWeapon(ptInventory, &hItem, &nLoc, &fPrimaryWeapon))
			return FALSE;
		if (hItem == NULL)
			return FALSE;
		if (nLoc == 5)
			hOther = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 4);
		else
			hOther = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 5);
		if (hOther == NULL)
			return FALSE;
		return SkillsTestThrowPair(&hItem, hOther);

	default:
		break;
	}
	return TRUE;
}

static BOOL __fastcall SkillsTestItemCharges(HUNIT hUnit, HSKILL hSkill)
{
	DWORD nSkillId;
	DWORD ptInventory;
	void *ptNode;
	HUNIT hItem;
	int nStat;
	int nValue;
	int nItemSkillId;
	int nLevel;
	int nCharges;
	int nMaxCharges;

	nSkillId = SkillsGetNodeType(hSkill);
	ptInventory = hUnit->ptInventory;
	if (hSkill->nItemId != -1 && ptInventory != NULL)
	{
		for (ptNode = D2CommonINVENTORYGetCategoryListHead(ptInventory); ptNode != NULL; ptNode = (void *)D2CommonINVENTORYNodeGetNext(ptNode))
		{
			if (D2CommonINVENTORYNodeGetCategory(ptNode) != 3)
				continue;
			hItem = (HUNIT)D2CommonINVENTORYNodeGetKeyA(ptNode);
			if (hItem == NULL || hItem->dwId != hSkill->nItemId)
				continue;
			for (nStat = 204; nStat <= 213; nStat++)
			{
				nValue = D2CommonStatsUnitGetValue(hItem, nStat);
				if (nValue == 0)
					return TRUE;
				ITEMSUnpackCharges(nValue, &nItemSkillId, &nLevel, &nCharges, &nMaxCharges);
				if (nItemSkillId == nSkillId)
				{
#line 1426
					if (nCharges <= 0 && !D2CommonITEMSDataTestFlags(hItem, 256))
						return FALSE;
					return TRUE;
				}
			}
			return TRUE;
		}
	}
	return TRUE;
}

#define SKILLS_CODE_CHAR(szCode, i)	((szCode)[i] ? (szCode)[i] : ' ')

static BOOL __fastcall SkillsTestCodeNotBow(DWORD dwCode)
{
	union { char sz[4]; DWORD dw; } tBow, tXbw;

	tBow.sz[0] = SKILLS_CODE_CHAR("bow", 0);
	tBow.sz[1] = SKILLS_CODE_CHAR("bow", 1);
	tBow.sz[2] = SKILLS_CODE_CHAR("bow", 2);
	tBow.sz[3] = SKILLS_CODE_CHAR("bow", 3);
	tXbw.sz[0] = SKILLS_CODE_CHAR("xbw", 0);
	tXbw.sz[1] = SKILLS_CODE_CHAR("xbw", 1);
	tXbw.sz[2] = SKILLS_CODE_CHAR("xbw", 2);
	tXbw.sz[3] = SKILLS_CODE_CHAR("xbw", 3);
	if (dwCode == tBow.dw || dwCode == tXbw.dw)
		return FALSE;
	return TRUE;
}

static __inline BOOL SkillsTestHands(HUNIT hUnit, PTSKILL ptSkill)
{
	PTSKILLTYPEINFO ptType;
	DWORD dwCode;
	BOOL fRestricted = FALSE;
	int i;

	ptType = ptSkill->ptType;
	if (ptType->dwNeedsShield != 0)
		return D2CommonINVENTORYFindShieldInHands(hUnit->ptInventory, 0);
	else
	{ DWORD dwOut;
		dwCode = D2CommonCOMPOSITGetUnitWeaponClass(hUnit, hUnit->ptInventory, &dwOut, (DWORD)-1, 1);
		if (ptSkill->ptType->dwNotBow != 0)
			return SkillsTestCodeNotBow(dwCode);
		for (i = 0; i < 6; i++)
		{
			if (ptType->itemclass[i] == dwCode)
				return TRUE;
			if (ptType->itemclass[i] != 544766072)
				fRestricted = TRUE;
		}
	}
	if (fRestricted)
		return FALSE;
	return TRUE;
}

static __inline BOOL SkillsTestMana(HUNIT hUnit, PTSKILL ptSkill)
{
	int nCost;
	int nLife;
	int nMana;

	if (ptSkill->nItemId != -1)
	{
		if (ptSkill->nCharges <= 0)
			return FALSE;
		return TRUE;
	}
	nCost = SkillsGetTypeCost(hUnit, ptSkill, ptSkill->ptType);
	if (D2CommonStatsGetState(hUnit, 114))
	{
		nLife = D2CommonStatsUnitGetValue(hUnit, 6);
		if (nLife >= nCost)
			return TRUE;
		return FALSE;
	}
	switch (SkillsGetNodeType(ptSkill))
	{
	case 223:
	case 228:
		if (D2CommonStatsGetState(hUnit, 139) || D2CommonStatsGetState(hUnit, 140))
			return TRUE;
		break;
	}
	nMana = D2CommonStatsUnitGetValue(hUnit, 8);
	if (nMana < nCost)
		return FALSE;
	return TRUE;
}

static BOOL __fastcall SkillsTestThrowPotion(HUNIT hUnit, PTSKILL ptSkill)
{
	PTINVENTORY ptInventory;
	HUNIT hItem;
	HUNIT hOther;
	DWORD dwRange;

	ptInventory = (PTINVENTORY)hUnit->ptInventory;
	if (ptInventory == NULL)
		return FALSE;
	switch (SkillsGetNodeType(ptSkill))
	{
	case 97:
	case 255:
	case 270:
	case 275:
		break;
	case 133:
	case 147:
		ptInventory = (PTINVENTORY)hUnit->ptInventory;
		if (ptInventory == NULL)
			break;
		hItem = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 4);
		hOther = (HUNIT)D2CommonINVENTORYGetLocSlot(ptInventory, 5);
		if ((hItem != NULL && D2CommonITEMSGetType(hItem) == 38) || (hOther != NULL && D2CommonITEMSGetType(hOther) == 38))
			return FALSE;
		break;
	default:
		dwRange = SkillsGetNodeRange(ptSkill);
		if (dwRange == 1 || dwRange == 3)
		{
			hItem = (HUNIT)D2CommonINVENTORYFindEquippedMatch(ptInventory);
			if (hItem != NULL && D2CommonITEMSGetType(hItem) == 38)
			{
				if (((PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(SkillsGetNodeType(ptSkill)))->SelectDead == 0)
					return FALSE;
			}
		}
		break;
	}
	return TRUE;
}

static DWORD sgadwFormStates[2] = { 139, 140 };
static int sgnFormStates = 2;

static __inline BOOL SkillsTypeHasState(PTSKILLTYPEINFO ptType, DWORD dwState)
{
	int i;

	for (i = 0; i < 3; i++)
	{
		if (ptType->state[i] == dwState)
			return TRUE;
	}
	return FALSE;
}

static __inline BOOL SkillsTestStates(HUNIT hUnit, PTSKILLTYPEINFO ptType)
{
	int i;

	if (StatsUnitTestFormState(hUnit))
	{
		for (i = 0; i < sgnFormStates; i++)
		{
			if (D2CommonStatsGetState(hUnit, sgadwFormStates[i]))
			{
				if (SkillsTypeHasState(ptType, sgadwFormStates[i]))
					return TRUE;
				return FALSE;
			}
		}
	}
	else
	{
		if (ptType->state[0])
			return FALSE;
		return TRUE;
	}
	return TRUE;
}

static BOOL __fastcall SkillsTestInfernoMana(HUNIT hUnit, HSKILL hSkill)
{
	int nCost;
	int nMana;

	switch (SkillsGetNodeType(hSkill))
	{
	case 41:
		if (!D2CommonStatsGetState(hUnit, 12))
		{
			nCost = (int)SkillsGetTypeParamThree(SKILL_INFERNO);
			nMana = D2CommonStatsUnitGetValue(hUnit, 8);
			nCost <<= 8;
			if (nMana < nCost)
				return FALSE;
		}
		break;
	case 230:
		if (!D2CommonStatsGetState(hUnit, 12))
		{
			nCost = (int)SkillsGetTypeParamThree(230);
			nMana = D2CommonStatsUnitGetValue(hUnit, 8);
			nCost <<= 8;
			if (nMana < nCost)
				return FALSE;
		}
		break;
	case 266:
		if (!D2CommonStatsGetState(hUnit, 12))
		{
			nCost = (int)SkillsGetTypeParamThree(266);
			nMana = D2CommonStatsUnitGetValue(hUnit, 8);
			nCost <<= 8;
			if (nMana < nCost)
				return FALSE;
		}
		break;
	}
	return TRUE;
}

int __stdcall SkillsTestUsable(HUNIT hUnit, PTSKILL ptSkill)
{
	PTSKILLTYPEINFO ptType;

#line 1676
	D2ASSERT(ptSkill);
	if (ptSkill->ptType != NULL && ptSkill->ptType->InGame)
	{
		if (SkillsCalcNodeLevel(hUnit, ptSkill, TRUE) == 0)
			return 7;
		if (ptSkill->ptType->Periodic)
			return 6;
		if (ptSkill->ptType->Passive)
			return 5;
		if (!SkillsTestWeapon(hUnit, ptSkill))
			return 2;
		if (!SkillsTestHands(hUnit, ptSkill))
			return 2;
		if (!SkillsTestMana(hUnit, ptSkill))
			return 1;
		if (!SkillsTestStates(hUnit, ptSkill->ptType))
			return 4;
		if (!SkillsTestThrowPotion(hUnit, ptSkill))
			return 2;
		if (!SkillsTestInfernoMana(hUnit, ptSkill))
			return 1;
		if (!SkillsTestItemCharges(hUnit, ptSkill))
			return 2;
		if (hUnit->eType == UNIT_PLAYER && D2CommonStatsGetState(hUnit, 121))
		{
			ptType = ptSkill->ptType;
			if (ptType != NULL && ptType->Delay)
				return 8;
		}
		return 0;
	}
	return 3;
}

DWORD __fastcall SkillsGetNodeTypeRecord(PTSKILL ptSkill)
{
#line 1724
	D2ASSERT(ptSkill);
	return (DWORD)ptSkill->ptType;
}

DWORD __stdcall SkillsGetComboFlags(HUNIT hUnit)
{
	DWORD dwCombo = 0;

	if (D2CommonStatsGetState(hUnit, 51))
		dwCombo = 1;
	if (D2CommonStatsGetState(hUnit, 134))
		dwCombo += 2;
	return dwCombo;
}

DWORD __stdcall SkillsCalcNodeLevel(HUNIT hUnit, HSKILL hSkill, DWORD fCombine)
{
	DWORD dwLevel = 0;

	if (hSkill != NULL)
	{
		dwLevel = hSkill->dwSkillLevel;
		if (fCombine && hSkill->nItemId == -1)
			dwLevel += hSkill->dwSkillBonus + SkillsGetComboFlags(hUnit);
	}
	return dwLevel;
}

void __stdcall SkillsSetNodeMode(PTSKILL ptSkill, DWORD dwValue)
{
#line 1768
	D2ASSERT(ptSkill);
	ptSkill->dwAnimMode = dwValue;
}

DWORD __stdcall SkillsGetNodeMode(PTSKILL ptSkill)
{
#line 1778
	D2ASSERT(ptSkill);
	return ptSkill->dwAnimMode;
}

DWORD __stdcall SkillsGetNodeScratchA(PTSKILL ptSkill)
{
#line 1787
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchA;
}

void __stdcall SkillsSetNodeScratchA(PTSKILL ptSkill, DWORD dwValue)
{
#line 1796
	D2ASSERT(ptSkill);
	ptSkill->dwScratchA = dwValue;
}

DWORD __stdcall SkillsGetNodeScratchB(PTSKILL ptSkill)
{
#line 1805
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchB;
}

void __stdcall SkillsSetNodeScratchB(PTSKILL ptSkill, DWORD dwValue)
{
#line 1814
	D2ASSERT(ptSkill);
	ptSkill->dwScratchB = dwValue;
}

void SKILLSTHIS::SkillsResetNode(PTSKILL ptSkill)
{
#line 1823
	D2ASSERT(ptSkill);
	ptSkill->dwScratchA = 0;
	ptSkill->dwScratchB = 0;
	ptSkill->dwFlags &= 0xFFFFFFDF;
}

DWORD __stdcall SkillsGetNodeScratchC(PTSKILL ptSkill)
{
#line 1835
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchC;
}

DWORD __stdcall SkillsGetNodeScratchD(PTSKILL ptSkill)
{
#line 1844
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchD;
}

DWORD __stdcall SkillsGetNodeScratchE(PTSKILL ptSkill)
{
#line 1853
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchE;
}

DWORD __stdcall SkillsGetNodeScratchF(PTSKILL ptSkill)
{
#line 1862
	D2ASSERT(ptSkill);
	return ptSkill->dwScratchF;
}

void __stdcall SkillsSetNodeScratchC(PTSKILL ptSkill, DWORD dwValue)
{
#line 1871
	D2ASSERT(ptSkill);
	ptSkill->dwScratchC = dwValue;
}

void __stdcall SkillsSetNodeScratchD(PTSKILL ptSkill, DWORD dwValue)
{
#line 1880
	D2ASSERT(ptSkill);
	ptSkill->dwScratchD = dwValue;
}

void __stdcall SkillsSetNodeScratchE(PTSKILL ptSkill, DWORD dwValue)
{
#line 1889
	D2ASSERT(ptSkill);
	ptSkill->dwScratchE = dwValue;
}

void __stdcall SkillsSetNodeScratchF(PTSKILL ptSkill, DWORD dwValue)
{
#line 1898
	D2ASSERT(ptSkill);
	ptSkill->dwScratchF = dwValue;
}

void __stdcall SkillsSetNodeFlags(PTSKILL ptSkill, DWORD dwValue)
{
#line 1907
	D2ASSERT(ptSkill);
	ptSkill->dwFlags = dwValue;
}

DWORD __stdcall SkillsGetNodeFlags(HSKILL hSkill)
{
	if (hSkill)
		return hSkill->dwFlags;
	return 0;
}

DWORD __stdcall SkillsGetTypeReqLevel(DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	return ptType->reqlevel;
}

DWORD __stdcall SkillsCalcReqLevel(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;
	DWORD dwResult;
	PTSKILL ptNode;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	dwResult = 0;
	if (ptType != NULL)
	{
		dwResult = ptType->reqlevel;
		ptNode = SkillsFindByKey(hUnit, nSkillId, -1);
		if (ptNode != NULL)
			dwResult += ptNode->dwSkillLevel;
	}
	return dwResult;
}

static __inline BOOL SkillsTestHasSkill(HUNIT hUnit, PTSKILLTYPEINFO ptRequired)
{
	PTSKILL ptSkills;

	ptSkills = (PTSKILL)D2CommonUnitGetFirstSkill(hUnit);
#line 1927
	D2ASSERT(ptSkills);
	while (ptSkills != NULL)
	{
		if (ptSkills->ptType == ptRequired)
			return TRUE;
		ptSkills = ptSkills->ptNext;
	}
	return FALSE;
}

static __inline DWORD __fastcall SkillsGetLevelByKey(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILL ptNode;

	ptNode = SkillsFindByKey(hUnit, nSkillId, -1);
	if (ptNode)
		return ptNode->dwSkillLevel;
	return 0;
}

BOOL __stdcall SkillsTestPrerequisites(HUNIT hUnit, PTSKILLTYPEINFO ptType, DWORD nSkillId)
{
	int nLevel;

	nLevel = D2CommonStatsUnitGetValue(hUnit, 12);
	if ((int)SkillsCalcReqLevel(hUnit, nSkillId) > nLevel)
		return FALSE;
	if (ptType->ptReqSkill1 == NULL && (int)SkillsCalcReqLevel(hUnit, nSkillId) > nLevel)
		return FALSE;
	if (ptType->ptReqSkill1 != NULL && (!SkillsTestHasSkill(hUnit, ptType->ptReqSkill1) || SkillsGetLevelByKey(hUnit, ptType->ptReqSkill1->id) == 0))
		return FALSE;
	if (ptType->ptReqSkill2 != NULL && (!SkillsTestHasSkill(hUnit, ptType->ptReqSkill2) || SkillsGetLevelByKey(hUnit, ptType->ptReqSkill2->id) == 0))
		return FALSE;
	if (ptType->ptReqSkill3 != NULL && (!SkillsTestHasSkill(hUnit, ptType->ptReqSkill3) || SkillsGetLevelByKey(hUnit, ptType->ptReqSkill3->id) == 0))
		return FALSE;
	return TRUE;
}

BOOL __stdcall SkillsTestStatRequirements(HUNIT hUnit, PTSKILLTYPEINFO ptType, DWORD nSkillId)
{
	int nLevel, nStat0, nStat2, nStat1, nStat3;

	nLevel = D2CommonStatsUnitGetValue(hUnit, 12);
	nStat0 = D2CommonStatsUnitGetValue(hUnit, 0);
	nStat2 = D2CommonStatsUnitGetValue(hUnit, 2);
	nStat1 = D2CommonStatsUnitGetValue(hUnit, 1);
	nStat3 = D2CommonStatsUnitGetValue(hUnit, 3);
	if ((int)SkillsCalcReqLevel(hUnit, nSkillId) > nLevel)
		return FALSE;
	if (ptType->reqstr > nStat0)
		return FALSE;
	if (ptType->reqdex > nStat2)
		return FALSE;
	if (ptType->reqint > nStat1)
		return FALSE;
	if (ptType->reqvit > nStat3)
		return FALSE;
	return ptType->InGame != 0;
}

DWORD __stdcall SkillsGetTypeParamOne(DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptType)
		return ptType->Param1;
	return 0;
}

DWORD __stdcall SkillsGetTypeParamTwo(DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptType)
		return ptType->Param2;
	return 0;
}

DWORD __stdcall SkillsGetTypeParamThree(DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptType)
		return ptType->Param3;
	return 0;
}

DWORD __stdcall SkillsGetTypeParamFour(DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptType)
		return ptType->Param4;
	return 0;
}

DWORD __stdcall SkillsGetTypeParamFive(DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptType)
		return ptType->Param5;
	return 0;
}

DWORD __stdcall SkillsGetTypeParamSix(DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptType)
		return ptType->Param6;
	return 0;
}

int __stdcall SkillsCalcParamOneByLevel(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptType)
		return ptType->Param1 + ptType->Param2 * (nLevel - 1);
	return 0;
}

int __stdcall SkillsCalcParamThreeByLevel(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptType)
		return ptType->Param3 + ptType->Param4 * (nLevel - 1);
	return 0;
}

int __stdcall SkillsCalcParamFiveByLevel(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptType)
		return ptType->Param5 + ptType->Param6 * (nLevel - 1);
	return 0;
}

int __stdcall SkillsCalcToHitByLevel(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptType)
		return ptType->ToHit + ptType->LevToHit * (nLevel - 1);
	return 0;
}

#line 539
DWORD __stdcall SkillsSumNodeBonus(HUNIT hUnit, DWORD dwKey)
{
	PTSKILL ptNode;
	DWORD dwCombo;
	DWORD dwBonus;

	if (hUnit != NULL)
	{
		ptNode = SkillsFindNodeAnyItem(hUnit, dwKey);
		dwBonus = 0;
		if (ptNode != NULL)
		{
			dwBonus = ptNode->dwSkillLevel;
			if (ptNode->nItemId == -1)
			{
				dwCombo = 0;
				if (D2CommonStatsGetState(hUnit, 51))
					dwCombo = 1;
				if (D2CommonStatsGetState(hUnit, 134))
					dwCombo += 2;
				dwBonus += ptNode->dwSkillBonus + dwCombo;
			}
		}
		return dwBonus;
	}
	return 0;
}

int __stdcall SkillsCalcManaCost(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptType;
	int n;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (!(ptType == NULL)) {
		n = ptType->mana + ptType->lvlmana * (nLevel - 1);
		return n << ptType->manashift; }
	return 0;
}

int __fastcall SkillsCalcLevelBonus(int nLevel, int nLev1, int nLev2, int nLev3)
{
	if ((nLev1 != 0 || nLev2 != 0 || nLev3 != 0) && nLevel != 0)
	{
		if (nLevel > 16)
			return (nLevel - 16) * nLev3 + nLev1 * 7 + nLev2 * 8;
		if (nLevel > 8)
			return (nLevel - 8) * nLev2 + nLev1 * 7;
		return (nLevel - 1) * nLev1;
	}
	return 0;
}

int __stdcall SkillsCalcLevDamage(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptSkill;

	ptSkill = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptSkill != NULL)
		return SkillsCalcLevelBonus(nLevel, ptSkill->LevDam[0], ptSkill->LevDam[1], ptSkill->LevDam[2]);
	return 0;
}

int __stdcall SkillsCalcELevDamage(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptSkill;

	ptSkill = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptSkill != NULL)
		return SkillsCalcLevelBonus(nLevel, ptSkill->ELev[0], ptSkill->ELev[1], ptSkill->ELev[2]);
	return 0;
}

int __stdcall SkillsGetELevLen(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptSkill;

	ptSkill = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (ptSkill != NULL)
	{
		if (nLevel >= 16)
			return ptSkill->ELevLen[2];
		if (nLevel >= 8)
			return ptSkill->ELevLen[1];
		return ptSkill->ELevLen[0];
	}
	return 0;
}

HUNIT __stdcall UnitGetActiveWeapon(HUNIT hUnit, BOOL fOther);
int __stdcall StatsUnitCalcMinDamage(HUNIT hUnit, int nOther);

static __inline int SkillsCalcKickStats(HUNIT hUnit)
{
	int nStatsSum;

	if (hUnit->eType == UNIT_PLAYER)
		nStatsSum = D2CommonStatsUnitGetValue(hUnit, 2) + D2CommonStatsUnitGetValue(hUnit, 0) - 20;
	else
		nStatsSum = D2CommonStatsUnitGetValue(hUnit, 12) * 3;
#line 2340
	D2ASSERT(nStatsSum > 0);
	return nStatsSum;
}

int __stdcall SkillsCalcValueA(DWORD nSkillId, HUNIT hUnit, int nLevel)
{
	PTSKILLTYPEINFO ptType;
	HUNIT hItem;
	int nBonus;
	int nDamage;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	nBonus = 0;
	switch (nSkillId)
	{
	case 255:
	case 270:
	case 275:
		return SkillsCalcKickStats(hUnit) / 4;
	}
	if (ptType->SrcDam)
	{
		hItem = UnitGetActiveWeapon(hUnit, FALSE);
		if (hItem == NULL)
			nDamage = D2CommonStatsUnitGetValue(hUnit, 21);
		else if (D2CommonINVENTORYTestCanEquipSlot(hUnit, hUnit->ptInventory) == 2)
			nDamage = StatsUnitCalcMinDamage(hItem, 1);
		else
			nDamage = D2CommonStatsUnitGetValue(hUnit, 21);
		nBonus = (int)ptType->SrcDam * nDamage / 8;
	}
	return ptType->MinDam + SkillsCalcLevDamage(nSkillId, nLevel) + nBonus;
}

int __stdcall SkillsCalcValueB(DWORD nSkillId, HUNIT hUnit, int nLevel)
{
	PTSKILLTYPEINFO ptType;
	HUNIT hItem;
	int nBonus;
	int nDamage;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	nBonus = 0;
	switch (nSkillId)
	{
	case 255:
	case 270:
	case 275:
		return SkillsCalcKickStats(hUnit) / 3;
	}
	if (ptType->SrcDam)
	{
		hItem = UnitGetActiveWeapon(hUnit, FALSE);
		if (hItem == NULL)
			nDamage = D2CommonStatsUnitGetValue(hUnit, 22);
		else if (D2CommonINVENTORYTestCanEquipSlot(hUnit, hUnit->ptInventory) == 2)
			nDamage = StatsUnitCalcMinDamage(hItem, 24);
		else
			nDamage = D2CommonStatsUnitGetValue(hUnit, 22);
		nBonus = (int)ptType->SrcDam * nDamage / 8;
	}
	return ptType->MaxDam + SkillsCalcLevDamage(nSkillId, nLevel) + nBonus;
}

int __stdcall SkillsCalcEMinByLevel(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	return ptType->EMin + SkillsCalcELevDamage(nSkillId, nLevel);
}

int __stdcall SkillsCalcEMaxByLevel(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	return ptType->EMax + SkillsCalcELevDamage(nSkillId, nLevel);
}

int __stdcall SkillsCalcELenByLevel(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	return ptType->ELen + SkillsGetELevLen(nSkillId, nLevel) * (nLevel - 1);
}

DWORD __stdcall SkillsGetTypeHitShift(DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	return ptType->HitShift;
}

DWORD __stdcall SkillsNothingZero(DWORD dwUnused)
{
	return 0;
}

int __stdcall SkillsGetTypeCharClass(DWORD nSkillId)
{
	PTSKILLTYPEINFO ptSkill;

	ptSkill = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
#line 2508
	D2ASSERT(ptSkill);
	if (ptSkill->charclass != 255)
		return ptSkill->charclass;
	return NUM_PLAYERCLASS;
}

BOOL __stdcall SkillsGetPlayerClass(DWORD nSkillId, int *pnPlayerClass)
{
#line 2520
	D2ASSERT(pnPlayerClass);
	*pnPlayerClass = SkillsGetTypeCharClass(nSkillId);
	return *pnPlayerClass != NUM_PLAYERCLASS;
}

DWORD __stdcall SkillsGetNodeCount(PTSKILL ptSkill)
{
#line 2563
	D2ASSERT(ptSkill);
	return ptSkill->dwCount;
}

void __stdcall SkillsSetNodeCount(PTSKILL ptSkill, DWORD dwValue)
{
#line 2572
	D2ASSERT(ptSkill);
	ptSkill->dwCount = dwValue;
}

static const DWORD scadwIndexTable[16] =
{
	0, 1, 2, 4, 7, 8, 9, 10, 13, 14, 15, 16, 17, 19, 18, 3,
};
static const DWORD scadwModeTable[20] =
{
	0, 1, 2, 15, 3, 1, 2, 4, 5, 6, 7, 4, 11, 8, 9, 10, 11, 12, 14, 13,
};
struct FORMSTATE
{
	DWORD dwState;
	DWORD dwClassId;
};
static const FORMSTATE scatMonsterForms[2] =
{
	{ 139, 430 },
	{ 140, 431 },
};
static const FORMSTATE scatPlayerForms[3] =
{
	{ 63, 0 },
	{ 93, 0 },
	{ 119, 6 },
};
static DWORD sgnMonsterForms = 2;
static DWORD sgnPlayerForms = 3;

DWORD __stdcall SkillsGetModeOfPlayerMode(DWORD dwMode)
{
	return scadwModeTable[dwMode];
}

static __inline DWORD SkillsGetPlayerModeOfMode(int nClassId, DWORD dwMode)
{
	if (nClassId >= 417 && nClassId <= 418 && dwMode == 4)
		return 12;
	return scadwIndexTable[dwMode];
}

void __stdcall SkillsClearFlagIfMatched(HUNIT hUnit, DWORD *pdwFlag, DWORD *pdwOut, DWORD *pdwIndex)
{
	unsigned i;

	if (!D2CommonStatsUnitTestMatchState(hUnit))
		return;
	switch (*pdwFlag)
	{
	case 0:
		for (i = 0; i < sgnMonsterForms; i++)
		{
			if (D2CommonStatsGetState(hUnit, scatMonsterForms[i].dwState))
			{
				*pdwIndex = scadwModeTable[*pdwIndex];
				*pdwFlag = 1;
				*pdwOut = scatMonsterForms[i].dwClassId;
				return;
			}
		}
		break;
	case 1:
		for (i = 0; i < sgnPlayerForms; i++)
		{
			if (D2CommonStatsGetState(hUnit, scatPlayerForms[i].dwState))
			{
				*pdwIndex = SkillsGetPlayerModeOfMode(hUnit->dwClassId, *pdwIndex);
				*pdwFlag = 0;
				*pdwOut = scatPlayerForms[i].dwClassId;
				return;
			}
		}
		break;
	}
}

void __stdcall SkillsUpdateNodeSeed(HUNIT hUnit, DWORD dwMode, DWORD dwKey)
{
	PTSKILL ptSkill;
	DWORD dwValue;
	DWORD nT1;
	DWORD nT2;

	ptSkill = SkillsFindByKey(hUnit, dwKey, -1);

	if (dwMode != 0)
	{
		dwValue = (hUnit->eType << 16) + hUnit->dwId;
	}
	else
	{
		nT1 = D2CommonPathGetTargetXRaw((DWORD)hUnit->ptPath);
		nT2 = D2CommonPathGetTargetYRaw((DWORD)hUnit->ptPath);
		dwValue = nT1 + 3 * nT2;
	}

#line 1835
	D2ASSERT(ptSkill);
	if (ptSkill->dwScratchC == dwValue)
	{
		ptSkill->dwScratchD += 7;
		ptSkill->dwScratchC = dwValue;
	}
	else
	{
		ptSkill->dwScratchD = dwValue;
		ptSkill->dwScratchC = dwValue;
	}
	D2CommonSeedSet(&hUnit->tSeed, ptSkill->dwScratchD);
}

DWORD __stdcall SkillsGetNodeRangeForUnit(HUNIT hUnit, HSKILL hSkill)
{
	DWORD dwField;
	DWORD dwRange;

	dwField = SkillsGetNodeRange(hSkill);
	if (dwField == 3)
	{
		dwRange = D2CommonCOMPOSITIsRangedAttack(hUnit) ? 2 : 1;
		if (hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == 5 && (D2CommonStatsGetState(hUnit, 139) || D2CommonStatsGetState(hUnit, 140)))
			return 1;
		return dwRange;
	}
	return dwField;
}

BOOL __stdcall SkillsUnitTestGuardF(HUNIT hUnit, DWORD dwGate)
{
	DWORD dwRecord;
	BYTE bGuard;

	bGuard = 0;
	if (hUnit && hUnit->eType == 1 && (hUnit->dwMode == 12 || (dwGate && hUnit->dwMode == 0)) && !D2CommonStatsUnitTestStateGroupC(hUnit))
	{
		dwRecord = D2CommonMonsterTblsGetStats(hUnit->dwClassId);
		bGuard = *(BYTE *)(dwRecord + 682);
	}
	if (!bGuard)
		return FALSE;
	dwRecord = D2CommonMonsterTblsGetStats(hUnit->dwClassId);
	return *(DWORD *)(dwRecord + 412) != 0;
}

BOOL __stdcall SkillsUnitTestGuardA(HUNIT hUnit)
{
	DWORD dwRecord;
	BYTE bGuard;

	bGuard = 0;
	if (hUnit && hUnit->eType == 1 && hUnit->dwMode == 12 && !D2CommonStatsUnitTestStateGroupC(hUnit))
	{
		dwRecord = D2CommonMonsterTblsGetStats(hUnit->dwClassId);
		bGuard = *(BYTE *)(dwRecord + 682);
	}
	if (!bGuard)
		return FALSE;
	return TRUE;
}

BOOL __stdcall SkillsUnitTestGuardD(HUNIT hUnit)
{
	DWORD dwRecord;
	BYTE bGuard;

	bGuard = 0;
	if (hUnit && hUnit->eType == 1 && hUnit->dwMode == 12 && !D2CommonStatsUnitTestStateGroupC(hUnit))
	{
		dwRecord = D2CommonMonsterTblsGetStats(hUnit->dwClassId);
		bGuard = *(BYTE *)(dwRecord + 682);
	}
	if (!bGuard)
		return FALSE;
	return D2CommonUnitTestMonsterSoft(hUnit) != 0;
}

BOOL __stdcall SkillsUnitTestGuardE(HUNIT hUnit)
{
	DWORD dwRecord;
	BYTE bGuard;

	bGuard = 0;
	if (hUnit && hUnit->eType == 1 && hUnit->dwMode == 12 && !D2CommonStatsUnitTestStateGroupC(hUnit))
	{
		dwRecord = D2CommonMonsterTblsGetStats(hUnit->dwClassId);
		bGuard = *(BYTE *)(dwRecord + 682);
	}
	if (!bGuard)
		return FALSE;
	return D2CommonUnitTestMonsterSoft(hUnit) != 0;
}

BOOL __stdcall SkillsUnitTestGuardB(HUNIT hUnit)
{
	DWORD dwRecord;
	BYTE bGuard;

	bGuard = 0;
	if (hUnit && hUnit->eType == 1 && hUnit->dwMode == 12 && !D2CommonStatsUnitTestStateGroupC(hUnit))
	{
		dwRecord = D2CommonMonsterTblsGetStats(hUnit->dwClassId);
		bGuard = *(BYTE *)(dwRecord + 682);
	}
	if (!bGuard)
		return FALSE;
	return TRUE;
}

BOOL __stdcall SkillsUnitTestGuardC(HUNIT hUnit)
{
	DWORD dwRecord;
	BYTE bGuard;

	bGuard = 0;
	if (hUnit && hUnit->eType == 1 && hUnit->dwMode == 12 && !D2CommonStatsUnitTestStateGroupC(hUnit))
	{
		dwRecord = D2CommonMonsterTblsGetStats(hUnit->dwClassId);
		bGuard = *(BYTE *)(dwRecord + 682);
	}
	if (!bGuard)
		return FALSE;
	return TRUE;
}

static struct
{
	DWORD	field_00;
	DWORD	dwKeyA;
	DWORD	field_04;
	DWORD	nGroup;
} sgatDifficultyTable[7] =
{
	{ 74, 127, 30, 0 },
	{ 75, 128, 28, 0 },
	{ 76, 129, 57, 0 },
	{ 77, 134, 34, 1 },
	{ 79, 136, 33, 1 },
	{ 152, 252, 67, 1 },
	{ 152, 252, 88, 1 },
};

static int sgnDifficultyCount = 7;

int __stdcall SkillsGetItemSkillValue(HUNIT hUnit, int nBonus, HUNIT hItem, int *pnLevel, HSKILL hSkill, DWORD dwToHitColumn)
{
	PTSKILL ptNode;
	DWORD nId;
	int nLevel;
	ptNode = SkillsFindNodeAnyItem(hUnit, 135);
	if (ptNode == NULL)
		return 0;
	if (hSkill == NULL)
		hSkill = (HSKILL)D2CommonUnitGetSkillThirdCached(hUnit);
	if (!D2CommonITEMSGetTypeThrowable(hItem))
		return 0;
#line 2804
	nId = SkillsGetNodeType(hSkill);
	switch (nId)
	{
	case 2:
	case 4:
	case 140:
		break;
	default:
		return 0;
	}
	nLevel = nBonus + SkillsCalcNodeLevel(hUnit, ptNode, TRUE);
	if (pnLevel != NULL)
		*pnLevel = nLevel;
	return D2CommonSkillsGetDifficultyTableEntry(nLevel, 135, dwToHitColumn);
}

int __stdcall SkillsGetClawMasteryValue(int nLevel, BOOL fDamage)
{
	if (nLevel != 0)
	{
		if (fDamage)
			return SkillsCalcParamOneByLevel(SKILL_CLAW_MASTERY, nLevel);
		return SkillsCalcParamThreeByLevel(SKILL_CLAW_MASTERY, nLevel);
	}
	return 0;
}

int __stdcall SkillsGetItemSkillValueAny(HUNIT hUnit, int nBonus, HUNIT hItem, int *pnOut, HSKILL hSkill, DWORD dwToHitColumn)
{
	PTSKILL ptNode;
	int nValue;
	int nLevel;
	int i;

	if (hItem == NULL)
		return 0;
	if (hSkill == NULL)
		hSkill = (HSKILL)D2CommonUnitGetSkillThirdCached(hUnit);
	nValue = SkillsGetItemSkillValue(hUnit, nBonus, hItem, pnOut, hSkill, dwToHitColumn);
	if (nValue)
		return nValue;
	if (ITEMSIsA(hItem, 67))
		return SkillsGetClawMasteryValue(SkillsCalcNodeLevel(hUnit, SkillsFindBestNode(hUnit, SKILL_CLAW_MASTERY), TRUE) + nBonus, TRUE);
	for (i = 0; i < sgnDifficultyCount; i++)
	{
		ptNode = SkillsFindNodeAnyItem(hUnit, sgatDifficultyTable[i].dwKeyA);
		if (ptNode == NULL)
			continue;
		if (ITEMSIsA(hItem, sgatDifficultyTable[i].field_04))
		{
			nLevel = SkillsCalcNodeLevel(hUnit, ptNode, TRUE) + nBonus;
			if (pnOut != NULL)
				*pnOut = nLevel;
			return D2CommonSkillsGetDifficultyTableEntry(nLevel, sgatDifficultyTable[i].dwKeyA, dwToHitColumn);
		}
	}
	return 0;
}

static PTSKILL __fastcall SkillsFindBestNode(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLHEAD ptInfo;
	PTSKILL ptNode;
	PTSKILL ptBest;

	ptInfo = hUnit->field_c8;
#line 387
	D2ASSERT(ptInfo);
	for (ptNode = ptInfo->ptFirst, ptBest = NULL; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->ptType->id == nSkillId)
		{
			if (!ptBest)
				ptBest = ptNode;
			else if (ptNode->nItemId == -1)
				ptBest = ptNode;
			else if (ptBest->nItemId != -1 && (int)(ptNode->dwSkillLevel + ptNode->dwSkillBonus) > (int)(ptBest->dwSkillLevel + ptBest->dwSkillBonus))
				ptBest = ptNode;
		}
	}
	return ptBest;
}

BOOL __stdcall SkillsAddFieldA(DWORD dwUnitX, DWORD dwUnitY, DWORD dwTargetX, DWORD dwTargetY, DWORD dwRoom, DWORD dwPattern)
{
	DWORD hField;
	int nT;
	DWORD dwResult;

	nT = dwTargetX - dwUnitX;
	if ((nT < 0 ? -nT : nT) >= D2CommonFieldTblsGetWidth())
		return FALSE;

	nT = dwTargetY - dwUnitY;
	if ((nT < 0 ? -nT : nT) >= D2CommonFieldTblsGetHeight())
		return FALSE;
	hField = D2CommonFieldTblsAllocPairRaw();
#line 3056
	D2ASSERT(hField);
	D2CommonFieldTblsSetPairRaw(hField, dwUnitX, dwUnitY);
	dwResult = !D2CommonFieldTblsFindCandidateRaw(hField, dwRoom, dwTargetX, dwTargetY, dwPattern);
	D2CommonFieldTblsFreePairRaw(hField);
	return dwResult;
}

BOOL __stdcall SkillsAddFieldB(DWORD dwUnitX, DWORD dwUnitY, DWORD dwTarget, DWORD dwPattern)
{
	void *hField;
	DWORD dwResult1, dwResult2, dwResult3;
	int nDx, nDy, nT;
	DWORD dwResult;

	dwResult1 = D2CommonUnitGetPathRoom(dwTarget);
	dwResult2 = D2CommonUnitGetY(dwTarget);
	dwResult3 = D2CommonUnitGetX(dwTarget);
	nT = (int)(dwResult3 - dwUnitX);
	nDx = nT < 0 ? -nT : nT;
	if (nDx >= D2CommonFieldTblsGetWidth())
		return FALSE;
	nT = (int)(dwResult2 - dwUnitY);
	nDy = nT < 0 ? -nT : nT;
	if (nDy >= D2CommonFieldTblsGetHeight())
		return FALSE;
	hField = (void *)D2CommonFieldTblsAllocPair();
#line 3056
	D2ASSERT(hField);
	D2CommonFieldTblsSetPair(hField, dwUnitX, dwUnitY);
	dwResult = D2CommonFieldTblsFindCandidate(hField, dwResult1, dwResult3, dwResult2, dwPattern) == 0;
	D2CommonFieldTblsFreePair(hField);
	return dwResult;
}

int __stdcall SkillsCalcManaPoints(DWORD nSkillId, int nLevel)
{
	PTSKILLTYPEINFO ptSkill;
	int n;

	ptSkill = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
#line 3091
	D2ASSERT(ptSkill);
	n = ptSkill->mana + ptSkill->lvlmana * (nLevel - 1);
	n = (n << ptSkill->manashift) >> 8;
	if (n < 0)
		n = 0;
	return n;
}

int __stdcall SkillsCalcCountPercent(int nCount)
{
	return (100 * (nCount + 1)) / (nCount + 8);
}

DWORD __stdcall SkillsGetBonusByKey(HUNIT hUnit, DWORD dwKey)
{
	PTSKILL ptNode;

	ptNode = SkillsFindByKey(hUnit, dwKey, -1);
	if (ptNode != NULL && ptNode->nItemId == -1)
		return ptNode->dwSkillBonus;
	return 0;
}

void __stdcall SkillsSetSkillBonus(HUNIT hUnit, DWORD nSkillId, int nBonus)
{
	PTSKILL ptSkill;

	ptSkill = SkillsFindByKey(hUnit, nSkillId, -1);
	if (ptSkill == NULL)
	{
		if (nBonus <= 0)
			return;
		ptSkill = SkillsAddSkill(hUnit, nSkillId);
#line 3143
		D2ASSERTMSG(ptSkill, "Attempt to set skill level for a skill you can't have!");
		SkillsSetSkillLevel(hUnit, nSkillId, 0, FALSE);
	}
	if (ptSkill->nItemId != -1)
		return;
	ptSkill->dwSkillBonus = nBonus;
	SkillsUpdatePassive(hUnit, nSkillId);
}

void __stdcall SkillsAdjustBonusByKey(HUNIT hUnit, DWORD dwKey, int nDelta)
{
	PTSKILL ptNode;
	int n;

	ptNode = SkillsFindByKey(hUnit, dwKey, -1);
	if (ptNode == NULL)
	{
		if (nDelta <= 0)
			return;
		ptNode = SkillsAddSkill(hUnit, dwKey);
#line 3174
		D2ASSERTMSG(ptNode, "Attempt to change skill level for a skill you can't have!");
		SkillsSetSkillLevel(hUnit, dwKey, 0, FALSE);
	}
	if (ptNode->nItemId != -1)
		return;
	n = ptNode->dwSkillBonus + nDelta;
	ptNode->dwSkillBonus = n;
	if (n < 0)
		ptNode->dwSkillBonus = 0;
}

static const int scanFixedTable4[4] =
{
	0, 0, 28, 30,
};

int __stdcall SkillsGetDifficultyTableEntry(int nLevel, DWORD dwKey, int nToHitColumn)
{
	int i;
	int nGroup;
	int n;

	for (i = 0; i < sgnDifficultyCount; i++)
	{
		if (dwKey == sgatDifficultyTable[i].dwKeyA)
			break;
	}
	if (i >= (int)sgnDifficultyCount)
		nGroup = 0;
	else
	{
		nGroup = sgatDifficultyTable[i].nGroup;
#line 3223
		D2ASSERT(nGroup < 2);
	}
	if (nLevel < 2)
		return scanFixedTable4[nGroup + nLevel * 2];
	n = (nToHitColumn != 0) ? 8 : 5;
	return scanFixedTable4[nGroup + 2] + n * (nLevel - 1);
}

int __stdcall SkillsCalcCurveValue(int nLevel, int nMin, int nMax)
{
	int nQ;
	int nResult;

	nQ = (110 * nLevel) / (nLevel + 6);
	nResult = nMin + (nQ * (nMax - nMin)) / 100;
	if (nResult > nMax) return nMax; return nResult;
}

int __stdcall SkillsCalcCurveParamOne(int nLevel, DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (!(ptType == NULL)) {
		return SkillsCalcCurveValue(nLevel, ptType->Param1, ptType->Param2); }
	return 0;
}

int __stdcall SkillsCalcCurveParamThree(int nLevel, DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (!(ptType == NULL)) {
		return SkillsCalcCurveValue(nLevel, ptType->Param3, ptType->Param4); }
	return 0;
}

int __stdcall SkillsCalcCurveParamFive(int nLevel, DWORD nSkillId)
{
	PTSKILLTYPEINFO ptType;

	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId);
	if (!(ptType == NULL)) {
		return SkillsCalcCurveValue(nLevel, ptType->Param5, ptType->Param6); }
	return 0;
}

struct SKILLCOORD
{
 	int			nX;
 	int			nY;
};
typedef struct SKILLCOORD SKILLCOORD;

static __inline BOOL SkillsTestSpotOutside(HUNIT hUnit, int nX, int nY)
{
	void *hRoom;

	hRoom = (void *)D2CommonUnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return FALSE;
	hRoom = D2CommonDungeonFindRoomGame(hRoom, nX, nY);
	if (hRoom == NULL || D2CommonDungeonRoomIsTown(hRoom))
		return FALSE;
	return TRUE;
}

BOOL __stdcall SkillsGetFieldPastTarget(HUNIT hUnit, HUNIT hTarget, int *pnX, int *pnY)
{
	int nX;
	int nY;
	int nTargetX;
	int nTargetY;
	int nDist;
	int nSpotX;
	int nSpotY;
	int nUnitX;
	int nUnitY;
	DWORD dwPattern;
	void *hRoom;

	if (hTarget != NULL && D2CommonUnitTestPositionClear(hUnit, hTarget, 0))
		return FALSE;
	nX = (int)D2CommonUnitGetX(hUnit);
	nY = (int)D2CommonUnitGetY(hUnit);
	if (hTarget != NULL)
	{
		nTargetX = (int)D2CommonUnitGetX(hTarget);
		nTargetY = (int)D2CommonUnitGetY(hTarget);
	}
	else
	{
		nTargetX = (int)D2CommonPathGetTargetXRaw((DWORD)hUnit->ptPath);
		nTargetY = (int)D2CommonPathGetTargetYRaw((DWORD)hUnit->ptPath);
	}
	nDist = D2CommonUnitUtilGetDistance(hUnit, nTargetX, nTargetY);
	if (nDist == 0)
		return FALSE;
	nSpotX = nTargetX + 2 * (nTargetX - nX) / nDist;
	nSpotY = nTargetY + 2 * (nTargetY - nY) / nDist;
	hRoom = (void *)D2CommonUnitGetPathRoom(hUnit);
#line 3384
	D2ASSERT(hRoom);
	dwPattern = D2CommonPathGetCollisionPatternByUnit(hUnit);
	if (D2CommonCollisnTestPatternAnyRaw((DWORD)hRoom, nSpotX, nSpotY, dwPattern, 7177))
	{ SKILLCOORD tCoord;
		tCoord.nX = nTargetX;
		tCoord.nY = nTargetY;
		hRoom = D2CommonCollisnFindSpawnPointNear(hRoom, &tCoord, D2CommonUnitGetSizeX(hUnit), 7177, 0);
		if (hRoom == NULL)
			return FALSE;
		nSpotX = tCoord.nX;
		nSpotY = tCoord.nY;
	}
	nUnitY = (int)D2CommonUnitGetY(hUnit);
	nUnitX = (int)D2CommonUnitGetX(hUnit);
	if (!SkillsAddFieldA(nUnitX, nUnitY, nSpotX, nSpotY, (DWORD)hRoom, 2052))
		return FALSE;
	*pnX = nSpotX;
	*pnY = nSpotY;
	if (!SkillsTestSpotOutside(hUnit, nSpotX, nSpotY))
		return FALSE;
	return TRUE;
}

BOOL __stdcall SkillsAddListRange(HUNIT hUnit, int *pnMin, int *pnMax, BOOL fThird)
{
	PTSTATLIST ptList;
	PTSKILLTYPEINFO ptType;
	int nLevel;
	int nMin;
	int nMax;
	int nPercent;
	int nBonus;

	if (hUnit == NULL)
		return FALSE;
	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, 16);
	if (ptList == NULL)
		return FALSE;
	ptType = (PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(SKILL_ENCHANT);
	nLevel = (int)D2CommonStatsListGetValueB(ptList, 165);
	nBonus = SkillsCalcELevDamage(SKILL_ENCHANT, nLevel);
	nMin = ptType->EMin + nBonus;
	nMax = ptType->EMax + nBonus;
	if (fThird)
	{
		nMin /= 3;
		nMax /= 3;
	}
	if (hUnit->dwClassId == 1 && D2CommonStatsGetState(hUnit, 71))
	{
		nPercent = SkillsCalcParamOneByLevel(SKILL_FIRE_MASTERY, SkillsCalcNodeLevel(hUnit, SkillsFindNodeAnyItem(hUnit, SKILL_FIRE_MASTERY), TRUE));
		nMin += nPercent * nMin / 100;
		nMax += nPercent * nMax / 100;
	}
	*pnMin += nMin;
	*pnMax += nMax;
	return TRUE;
}

DWORD __stdcall SkillsGetRangedAttackCost(HUNIT hUnit)
{
	DWORD dwClass;

	dwClass = D2CommonUnitGetItemFlagsWord(hUnit);
#line 3473
	D2ASSERTMSG(D2CommonCOMPOSITIsRangedAttack(hUnit), "COMPOSITIsRangedAttack (hUnit)");
	if (dwClass == 1)
	{
		if (D2CommonStatsGetTotalValue(hUnit, 157))
			return 27;
		if (D2CommonStatsGetTotalValue(hUnit, 158))
			return 41;
		return 0;
	}
	if (dwClass == 7)
	{
		if (D2CommonStatsGetTotalValue(hUnit, 157))
			return 27;
		if (D2CommonStatsGetTotalValue(hUnit, 158))
			return 41;
		return 31;
	}
	return 65535;
}

BOOL __stdcall SkillsTestIdFlag(DWORD nSkillId)
{
	return ((PTSKILLTYPEINFO)D2CommonDataTblsGetSkill(nSkillId))->enhanceable;
}

int __stdcall SkillsGetFormLength(HUNIT hUnit)
{
	PTSKILL ptNode;
	DWORD nLength;
	int nLevel;

	nLength = SkillsGetTypeParamOne(SKILL_FORM_MASTERY);
	ptNode = SkillsFindNodeAnyItem(hUnit, SKILL_FORM_MASTERY);
	if (ptNode != NULL)
	{
		nLevel = SkillsCalcNodeLevel(hUnit, ptNode, TRUE);
		if (nLevel != 0)
			nLength += SkillsCalcParamOneByLevel(SKILL_FORM_MASTERY, nLevel);
	}
	return nLength;
}

int __stdcall SkillsGetFormLifePercent(HUNIT hUnit)
{
	PTSKILL ptNode;
	int nLevel;

	ptNode = SkillsFindByKeyAnyItem(hUnit, SKILL_FORM_MASTERY);
	if (ptNode != NULL)
	{
		nLevel = SkillsCalcNodeLevel(hUnit, ptNode, TRUE);
		if (nLevel != 0)
			return SkillsCalcParamThreeByLevel(SKILL_FORM_MASTERY, nLevel);
	}
	return 0;
}

void __stdcall SkillsSetWolfForm(HUNIT hUnit, PTSTATLIST ptList, int nLevel)
{
	HSKILL hSkill;
	int nHp;
	int nMaxHp;
	int nStamina;
	int nMaxStamina;
	DWORD nParamOne;
	DWORD nParamTwo;
	int nAttackRate;
	int nToHit;
	int nMastery;
	int nLife;
	int nNewHp;
	int nNewStamina;

	hSkill = SkillsFindByKeyAnyItem(hUnit, SKILL_WOLF_FORM);
	D2CommonStatsUnitSetActiveStateBit(hUnit, 139, TRUE);
	nHp = D2CommonStatsUnitGetValue(hUnit, 6) >> 8;
	nMaxHp = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
	nStamina = D2CommonStatsUnitGetValue(hUnit, 10) >> 8;
	nMaxStamina = D2CommonStatsUnitCalcMaxStamina(hUnit) >> 8;
	nParamOne = SkillsGetTypeParamOne(SKILL_WOLF_FORM);
	nParamTwo = SkillsGetTypeParamTwo(SKILL_WOLF_FORM);
	nAttackRate = SkillsCalcCurveParamThree(nLevel, SKILL_WOLF_FORM);
	nToHit = SkillsCalcToHitByLevel(SKILL_WOLF_FORM, nLevel);
	nMastery = SkillsGetFormLifePercent(hUnit);
	nLife = nMastery + nParamTwo;
	D2CommonStatsSetListState(ptList, 139);
	D2CommonStatsUnitLinkList(hUnit, ptList);
	D2CommonStatsListSetValueB(ptList, 162, nParamOne);
	D2CommonStatsListSetValueB(ptList, 68, nAttackRate);
	D2CommonStatsListSetValueB(ptList, 119, nToHit);
	D2CommonStatsListSetValueB(ptList, 76, nLife);
	if (nMaxHp != 0)
	{
		nNewHp = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
		D2CommonStatsUnitSetValue(hUnit, 6, nNewHp * nHp / nMaxHp << 8);
		if (hSkill)
			SkillsSetNodeScratchC(hSkill, nNewHp);
	}
	if (nMaxStamina != 0)
	{
		nNewStamina = D2CommonStatsUnitCalcMaxStamina(hUnit) >> 8;
		D2CommonStatsUnitSetValue(hUnit, 10, nNewStamina * nStamina / nMaxStamina << 8);
		if (hSkill)
			SkillsSetNodeScratchD(hSkill, nNewStamina);
	}
	if (hSkill)
		SkillsSetNodeMode(hSkill, 18);
}

void __stdcall SkillsEndWolfForm(HUNIT hUnit)
{
	PTSTATLIST ptList;
	HSKILL hSkill;
	int nHp;
	int nMaxHp;
	int nStamina;
	int nMaxStamina;
	int nValue;
	int nNew;
	BOOL fSaved;

	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, 139);
	hSkill = SkillsFindBestNode(hUnit, SKILL_WOLF_FORM);
	D2CommonStatsUnitSetActiveStateBit(hUnit, 139, FALSE);
	nHp = D2CommonStatsUnitGetValue(hUnit, 6) >> 8;
	nStamina = D2CommonStatsUnitGetValue(hUnit, 10) >> 8;
	fSaved = FALSE;
	if (hSkill)
	{
		nMaxHp = hSkill->dwScratchC;
		nMaxStamina = hSkill->dwScratchD;
		hSkill->dwScratchC = 0;
		hSkill->dwScratchD = 0;
		if (nMaxHp == 0 || nMaxStamina == 0)
		{
			nMaxHp = nHp;
			nMaxStamina = nStamina;
		}
		else
			fSaved = TRUE;
	}
	else
	{
		nMaxHp = nHp;
		nMaxStamina = nStamina;
	}
	if (fSaved)
	{
		if (nHp > nMaxHp)
			nHp = nMaxHp;
		if (nStamina > nMaxStamina)
			nStamina = nMaxStamina;
	}
	if (ptList != NULL)
	{
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
	}
	if (nMaxHp != 0)
	{
		nNew = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
		nValue = nNew * nHp / nMaxHp << 8;
		if (nValue < 256)
			nValue = 256;
		if (nValue > nNew << 8)
			nValue = nNew << 8;
		D2CommonStatsUnitSetValue(hUnit, 6, nValue);
	}
	if (nMaxStamina != 0)
	{
		nNew = D2CommonStatsUnitCalcMaxStamina(hUnit) >> 8;
		nValue = nNew * nStamina / nMaxStamina << 8;
		if (nValue > nNew << 8)
			nValue = nNew << 8;
		D2CommonStatsUnitSetValue(hUnit, 10, nValue);
	}
	if (hSkill)
		SkillsSetNodeMode(hSkill, 10);
}

void __stdcall SkillsSetBearForm(HUNIT hUnit, PTSTATLIST ptList, int nLevel)
{
	HSKILL hSkill;
	int nHp;
	int nMaxHp;
	int nDamage;
	int nArmor;
	int nBase;
	int nLife;

	D2CommonStatsUnitSetActiveStateBit(hUnit, 140, TRUE);
	nHp = D2CommonStatsUnitGetValue(hUnit, 6) >> 8;
	nMaxHp = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
	nDamage = SkillsCalcParamOneByLevel(SKILL_BEAR_FORM, nLevel);
	nArmor = SkillsCalcParamThreeByLevel(SKILL_BEAR_FORM, nLevel);
	nBase = SkillsGetTypeParamFive(SKILL_BEAR_FORM);
	nLife = SkillsGetFormLifePercent(hUnit) + nBase;
	D2CommonStatsSetListState(ptList, 140);
	D2CommonStatsUnitLinkList(hUnit, ptList);
	D2CommonStatsListSetValueB(ptList, 25, nDamage);
	D2CommonStatsListSetValueB(ptList, 171, nArmor);
	D2CommonStatsListSetValueB(ptList, 76, nLife);
	if (nMaxHp != 0)
		D2CommonStatsUnitSetValue(hUnit, 6, (D2CommonStatsUnitCalcMaxHp(hUnit) >> 8) * nHp / nMaxHp << 8);
	hSkill = SkillsFindByKey(hUnit, SKILL_BEAR_FORM, -1);
	if (hSkill != NULL)
		SkillsSetNodeMode(hSkill, 18);
}

void __stdcall SkillsEndBearForm(HUNIT hUnit)
{
	PTSTATLIST ptList;
	HSKILL hSkill;
	int nHp;
	int nMaxHp;
	int nValue;
	int nNewMax;

	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, 140);
	D2CommonStatsUnitSetActiveStateBit(hUnit, 140, FALSE);
	nMaxHp = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
	nHp = D2CommonStatsUnitGetValue(hUnit, 6) >> 8;
	if (nHp > nMaxHp)
		nHp = nMaxHp;
	if (ptList != NULL)
	{
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
	}
	if (nMaxHp != 0)
	{
		nNewMax = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
		nValue = nNewMax * nHp / nMaxHp << 8;
		if (nValue < 256)
			nValue = 256;
		if (nValue > nNewMax << 8)
			nValue = nNewMax << 8;
		D2CommonStatsUnitSetValue(hUnit, 6, nValue);
	}
	hSkill = SkillsFindByKey(hUnit, SKILL_BEAR_FORM, -1);
	if (hSkill != NULL)
		SkillsSetNodeMode(hSkill, 10);
}

void __stdcall SkillsSetLifeState(HUNIT hUnit, PTSTATLIST ptList, int nPercent)
{
	int nHp;
	int nMaxHp;

	D2CommonStatsUnitSetActiveStateBit(hUnit, 149, TRUE);
	nHp = D2CommonStatsUnitGetValue(hUnit, 6) >> 8;
	nMaxHp = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
	D2CommonStatsSetListState(ptList, 149);
	D2CommonStatsUnitLinkList(hUnit, ptList);
	D2CommonStatsListSetValueB(ptList, 76, nPercent);
	if (nMaxHp != 0)
		D2CommonStatsUnitSetValue(hUnit, 6, (D2CommonStatsUnitCalcMaxHp(hUnit) >> 8) * nHp / nMaxHp << 8);
}

void __stdcall SkillsEndLifeState(HUNIT hUnit)
{
	PTSTATLIST ptList;
	int nHp;
	int nMaxHp;
	int nValue;
	int nNew;

	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, 149);
	D2CommonStatsUnitSetActiveStateBit(hUnit, 149, FALSE);
	nMaxHp = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
	nHp = D2CommonStatsUnitGetValue(hUnit, 6) >> 8;
	if (ptList != NULL)
	{
		D2CommonStatsUnitUnlinkList(hUnit, ptList);
		D2CommonStatsListFree(ptList);
	}
	if (nMaxHp != 0)
	{
		nNew = D2CommonStatsUnitCalcMaxHp(hUnit) >> 8;
		nValue = nNew * nHp / nMaxHp << 8;
		if (nValue < 256)
			nValue = 256;
		if (nValue > nNew << 8)
			nValue = nNew << 8;
		D2CommonStatsUnitSetValue(hUnit, 6, nValue);
	}
}

static const int sganFirstSkillByClass[NUM_PLAYERCLASS] = { 6, 36, 66, 96, 126, 221, 251 };
static const int sganSkillCountByClass[NUM_PLAYERCLASS] = { 30, 30, 30, 30, 30, 30, 30 };

int __stdcall SkillsGetFirstByClass(int eClass)
{
#line 3905
	D2ASSERT(eClass < NUM_PLAYERCLASS);
	return sganFirstSkillByClass[eClass];
}

int __stdcall SkillsGetCountByClass(int eClass)
{
#line 3928
	D2ASSERT(eClass < NUM_PLAYERCLASS);
	return sganSkillCountByClass[eClass];
}

int __stdcall ITEMSGetAttackFrames(HUNIT hControlUnit, HUNIT hItem);

int __stdcall SkillsAdjustAttackRateToForm(HUNIT hPlayer)
{
	HUNIT hItem;
	int nAttackFrames;
	int nLength;

#line 3943
	D2ASSERTMSG(D2CommonStatsUnitTestMatchState(hPlayer), "StatsUnitIsDisguised (hPlayer)");
	nAttackFrames = 19;
	if (hPlayer == NULL)
		return 0;
	hItem = UnitGetActiveWeapon(hPlayer, FALSE);
	if (hItem != NULL)
		nAttackFrames = ITEMSGetAttackFrames(hPlayer, hItem);
	nLength = hPlayer->nAnimLength >> 8;
#line 3963
	D2ASSERT(nAttackFrames);
	return (nLength << 8) / nAttackFrames;
}

int __stdcall SkillsCalcStateDamage(HUNIT hUnit)
{
	PTSTATLIST ptList;
	int nPercent;

	if (!D2CommonStatsGetState(hUnit, 42))
		return 0;
	ptList = (PTSTATLIST)D2CommonStatsFindListByState(hUnit, 42);
	if (ptList == NULL)
		return 0;
	nPercent = (int)D2CommonStatsListGetValueB(ptList, 25);
	return (int)SkillsGetTypeParamOne(112) * nPercent / 8;
}

int __stdcall SkillsGetMaulBase(DWORD dwUnused)
{
	return SkillsGetTypeParamTwo(SKILL_MAUL);
}

int __stdcall SkillsCalcMaulValue(int nValue)
{
#line 3997
	D2ASSERTMSG(SkillsGetTypeParamOne(SKILL_MAUL), "SkillGetSkillParam1 (SKILL_MAUL)");
	return nValue / (int)SkillsGetTypeParamOne(SKILL_MAUL) + (int)SkillsGetTypeParamTwo(SKILL_MAUL);
}
