#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\ITEMS\\ItemMode.cpp"	/* The statement logic of ITEMSModeStatChanged, the book and weapon skill functions, the carry-one test, the function that gives a corpse's items back, the replenish functions, ITEMSModeStackScroll, ITEMSModeTestCodePair, ITEMSModeGetOtherBodyItem and ITEMSModeClearMarkedItems, ITEMSModeFillCreate, ITEMSModePickupGold, ITEMSModeSwapBodyItem, ITEMSModeScrollToTome, ITEMSModeSameAffixes, ITEMSModeOfferAddEffects, ITEMSModeTestRequired and the functions without a caller follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "ItemMode.h"
#include "Items.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a5q3.h"
#include "../GAME/Event.h"
#include "../AI/AiGeneral.h"
#include "../SKILLS/SkillItem.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitEvent.h"
#include "../UNIT/SUnitMsg.h"
#include "../SKILLS/Skills.h"
#include "UnitStat.h"
void __fastcall ITEMSModeUpdateCharms(GAME *ptGame, UNIT *hUnit, BOOL fChanged);
void __fastcall ITEMSModeIdentifyItem(GAME *ptGame, UNIT *hItem, UNIT *hUnit);

static void __fastcall ITEMSModeUseBookCharge(UNIT *hUnit, int nSkill);

static BOOL __fastcall ITEMSModePlaceInGrid(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fFromGround, DWORD dwPage, const char *szFile, int nLine);
static void __fastcall ITEMSModeAddBookCharges(UNIT *hUnit, UNIT *hItem, int nCharges);

static BOOL __fastcall ITEMSModeStackItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
static BOOL __fastcall ITEMSModeCanHoldTogether(ITEMHANDINFO *ptA, ITEMHANDINFO *ptB);

static void __fastcall ITEMSModeGetHandInfo(UNIT *hUnit, UNIT *hItem, ITEMHANDINFO *ptInfo);
#define INVENTORYGetBodyItemByLocation(hInventory, nLoc)	INVENTORYGetLocSlot(hInventory, nLoc)
#define NUM_EVENTS			15

typedef struct BELTSTXT BELTSTXT;

struct ITEMQUEST
{
 	int			nQuest;
 	BYTE		bItemQuest;
 	BYTE		unobserved_05[3];
};
static ITEMQUEST sgatItemQuests[4] =
{
	{ 3, 4 }, { 18, 17 }, { 19, 18 }, { 27, 25 },
};

struct ITEMMODESTATE;
void __fastcall ITEMSModeRecheckEquipment(GAME *ptGame, UNIT *hUnit, BOOL fSend);
static void __fastcall ITEMSModeSaveState(UNIT *hUnit, ITEMMODESTATE *ptState);
static void __fastcall ITEMSModeRestoreSkills(UNIT *hUnit, ITEMMODESTATE *ptState);
static BOOL __fastcall ITEMSModeListHasQuestItem(UNIT *hItem, ITEMSTXT *ptItemStats, void *ptNode);

struct ITEMHANDINFO
{
 	BOOL		fBow;
 	BOOL		fCrossbow;
 	BOOL		fBowQuiver;
 	BOOL		fXbowQuiver;
 	BOOL		fShield;
 	BOOL		fWeapon;
 	BOOL		fTwoHanded;
 	BOOL		fDualWield;
 	BOOL		fThrowable;
 	BOOL		fRing;
};

static void *ITEMSModeGetItemInventory(UNIT *hItem)
{
	return hItem->ptInventory;
}





void __fastcall ITEMSModeStatChanged(void *pContext, UNIT *hUnit, UNIT *hItem, int nKey, int nOld, int nNew)
{
	GAME *ptGame;
	ITEMSTATCOSTTXT *ptStat;
	int nStat;
	int nItemId;
	int nValue;
	float flScaled;
	float flValue;
	float flOld;
	float flNew;
	int nScaled;
	MONSTERDATA *ptMonster;
	MONSTATS *ptMonStats;

	ptGame = (GAME *)pContext;
	if (ptGame == NULL)
		return;
	if (hUnit == NULL)
		return;
	nStat = (DWORD)nKey >> 16;
	ptStat = ItemStatCostGetRec(nStat);
	if (ptStat == NULL)
		return;
	nItemId = 0;
	if (hItem)
		nItemId = UnitGetId(hItem);
	if (ptStat->itemevent[0] > 0)
	{
		if (nNew)
		{
			if (!SUnitEventFind(ptGame, hUnit, 2, nKey, nKey))
			{
				SkillsAddEvent(ptGame, hUnit, ptStat->itemevent[0], nKey, 0, ptStat->itemeventfunc[0], 2, nKey);
				if (ptStat->itemevent[1] > 0)
					SkillsAddEvent(ptGame, hUnit, ptStat->itemevent[1], nKey, 0, ptStat->itemeventfunc[1], 2, nKey);
			}
		}
		else
			SUnitEventRemove(ptGame, hUnit, 2, nKey);
	}
	switch (nStat)
	{
	case 7:
		if (nNew == nOld || nOld <= 0)
			return;
		nValue = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
		if (nValue <= 0)
			return;
		if (nOld <= 256)
			nOld = 256;
		flValue = (float)nValue;
		flOld = (float)nOld;
		flScaled = flValue / flOld;
		flNew = (float)nNew;
		flScaled *= flNew;
		nScaled = (int)flScaled;
		if (nScaled <= 1)
			nScaled = 1;
		if (nScaled >= nNew)
			nScaled = nNew;
		StatsUnitSetValue(hUnit, STATS_HITPOINTS, nScaled, 0);
		if (UnitGetType(hUnit) != UNIT_MONSTER)
			return;
		ptMonster = UnitReadMonsterData(hUnit);
		if (ptMonster == NULL)
			return;
		ptMonStats = ptMonster->ptMonStats;
		if (ptMonStats == NULL || !ptMonStats->nDamageRegen)
			return;
		StatsUnitSetValue(hUnit, STATS_HPREGEN, ((nNew >> 8) * ptMonStats->nDamageRegen) >> 4, 0);
		return;
	case 9:
		if (nNew == nOld || nOld <= 0)
			return;
		nValue = StatsUnitGetValue(hUnit, STATS_MANA, 0);
		if (nValue <= 0)
			return;
		if (nOld <= 256)
			nOld = 256;
		flValue = (float)nValue;
		flOld = (float)nOld;
		flScaled = flValue / flOld;
		flNew = (float)nNew;
		flScaled *= flNew;
		nScaled = (int)flScaled;
		if (nScaled <= 1)
			nScaled = 1;
		if (nScaled >= nNew)
			nScaled = nNew;
		StatsUnitSetValue(hUnit, STATS_MANA, nScaled, 0);
		return;
	case 11:
		if (nNew == nOld || nOld <= 0)
			return;
		nValue = StatsUnitGetValue(hUnit, STATS_STAMINA, 0);
		if (nValue <= 0)
			return;
		if (nOld <= 256)
			nOld = 256;
		flValue = (float)nValue;
		flOld = (float)nOld;
		flScaled = flValue / flOld;
		flNew = (float)nNew;
		flScaled *= flNew;
		nScaled = (int)flScaled;
		if (nScaled <= 1)
			nScaled = 1;
		if (nScaled >= nNew)
			nScaled = nNew;
		StatsUnitSetValue(hUnit, STATS_STAMINA, nScaled, 0);
		return;
	case 97:
	case 107:
	{
		int nSkill;
		SKILLSTXT *ptSkill;
		void *hSkill;

		nSkill = (WORD)nKey;
		ptSkill = SkillsGetRec(nSkill);
		if (!nSkill)
			return;
		if (nStat == 107 && (UnitGetType(hUnit) != UNIT_PLAYER || UnitGetClass(hUnit) != ptSkill->charclass))
			return;
		hSkill = SkillsFindByKey(hUnit, nSkill, -1);
		if (hSkill == NULL)
		{
			hSkill = SkillsAddSkill(hUnit, nSkill);
#line 247
			SkillsSetSkillLevel(hUnit, nSkill, 0, 0, D2_THIS_FILE, __LINE__);
#line 249
			SCmdSendSkill(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit, (WORD)nSkill, 0, 0);
		}
		SkillsUpdatePassive(hUnit, nSkill);
		SkillsUpdatePetMax(ptGame, hUnit, nSkill);
		if (nNew > 0)
			return;
		if (!SkillsCalcNodeLevel(hUnit, hSkill, FALSE))
#line 259
			SkillsSetSkillLevel(hUnit, nSkill, 0, 1, D2_THIS_FILE, __LINE__);
		if (SkillsCalcNodeLevel(hUnit, hSkill, TRUE))
			return;
		if (UnitGetLeftSkill(hUnit) == hSkill)
			SkillsSetCurrent(hUnit, TRUE, 0, -1);
		if (UnitGetRightSkill(hUnit) == hSkill)
			SkillsSetCurrent(hUnit, FALSE, 0, -1);
		return;
	}
	case 83:
	{
		DWORD eType;
		DWORD dwClass;
		DWORD dwMode;

		if (UnitGetType(hUnit) == UNIT_PLAYER && UnitGetClass(hUnit) == (WORD)nKey)
		{
			SkillsRestorePassives(hUnit);
			return;
		}
		if (MonsterGetHirelingKind(hUnit))
		{
			SkillsRestorePassives(hUnit);
			return;
		}
		eType = UnitGetType(hUnit);
		dwClass = UnitGetClass(hUnit);
		dwMode = UnitGetMode(hUnit);
#line 296
		SkillsClearFlagIfMatched(hUnit, &eType, (int *)&dwClass, (int *)&dwMode, D2_THIS_FILE, __LINE__);
		if (eType == UNIT_PLAYER && dwClass == (WORD)nKey)
			SkillsRestorePassives(hUnit);
		return;
	}
	case 188:
	{
		DWORD eType;
		DWORD dwClass;
		DWORD dwMode;

		if (UnitGetType(hUnit) == UNIT_PLAYER && UnitGetClass(hUnit) == (WORD)nKey >> 3)
		{
			SkillsRestorePassives(hUnit);
			return;
		}
		if (MonsterGetHirelingKind(hUnit))
		{
			SkillsRestorePassives(hUnit);
			break;
		}
		eType = UnitGetType(hUnit);
		dwClass = UnitGetClass(hUnit);
		dwMode = UnitGetMode(hUnit);
#line 317
		SkillsClearFlagIfMatched(hUnit, &eType, (int *)&dwClass, (int *)&dwMode, D2_THIS_FILE, __LINE__);
		if (eType == UNIT_PLAYER && (int)dwClass == (WORD)nKey >> 3)
			SkillsRestorePassives(hUnit);
		return;
	}
	case 126:
	case 127:
		SkillsRestorePassives(hUnit);
		return;
	case 151:
		if (nNew)
			SkillsItemStartAura(ptGame, hUnit, nItemId, (WORD)nKey, nNew);
		else
			SkillsItemEndAura(ptGame, hUnit, nItemId, (WORD)nKey);
		return;
	case 204:
	{
		int nLayer;
		int nSkill;
		int nLevel;
		int nCharges;

		if (hItem == NULL)
			return;
		nLayer = (WORD)nKey;
		nSkill = nLayer >> sgptDataTables->nStuffBits;
		nLevel = nLayer & sgptDataTables->nStuffMask;
		nCharges = StatsUnitGetValue(hItem, nStat, nLayer) & 255;
		if (nCharges > 0 && (UNIT *)(BOOL)StatsTestModifying(hItem, NULL) == hUnit)
		{
			SkillsUpdateItemSkills(hUnit, nItemId, nSkill, nLevel, nCharges, 0);
			return;
		}
		SkillsUpdateItemSkills(hUnit, nItemId, nSkill, nLevel, 0, 1);
		SkillsUpdatePetMax(ptGame, hUnit, nSkill);
		return;
	}
	case 98:
	{
		int nState;

		nState = (WORD)nKey;
		if (nState < 0 || nState >= sgptDataTables->nNumStates)
			return;
		if (nNew)
		{
			if (StatsGetState(hUnit, nState))
				return;
			SkillsEndStateGroup(hUnit, nState, FALSE);
			StatsUnitSetActiveStateBit(hUnit, nState, 1);
		}
		else
		{
			if (!StatsGetState(hUnit, nState))
				return;
			SkillsEndStateGroup(hUnit, nState, TRUE);
			StatsUnitSetActiveStateBit(hUnit, nState, 0);
		}
		StatsUnitSetActiveStateValue(hUnit, nState, 1);
		return;
	}
	}
}

void __fastcall INVENTORYModeSendGroundItem(UNIT *hItem, CLIENT *ptClient)
{
	UNIT *hPlayer;

	if (hItem == NULL || UnitReadFlag0(hItem, UNITFLAG0_SENT) || UnitGetMode(hItem) != ITEMMODE_ONGROUND)
		return;
	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	if (UnitReadFlag0(hItem, UNITFLAG0_OWNED))
		SCmdSendItemDropped(ptClient, hPlayer, hItem, 0);
	else
		SCmdSendItemOnGround(ptClient, hPlayer, hItem, 0);
}

void __fastcall INVENTORYModeSendChangedItem(UNIT *hItem, CLIENT *ptClient)
{
	UNIT *hPlayer;

	if (!UnitReadFlag0(hItem, 1) || UnitReadFlag0(hItem, UNITFLAG0_SENT) || UnitGetMode(hItem) != ITEMMODE_ONGROUND)
		return;
	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	if (UnitReadFlag0(hItem, UNITFLAG0_OWNED))
		SCmdSendItemDropped(ptClient, hPlayer, hItem, 0);
	else
		SCmdSendItemOnGround(ptClient, hPlayer, hItem, 0);
}



void ITEMSModeClearMarkedItems(UNIT *hUnit, const char *pszFile, int nLine)
{
	void *ptNode;
	UNIT *hItem;

	if (hUnit == NULL || hUnit->ptInventory == NULL)
		return;
	for (ptNode = INVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
#line 462
		if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_INUSE, __LINE__, D2_THIS_FILE))
			continue;
		ITEMSDataSetFlags(hItem, ITEMFLAG_INUSE, 0);
		if (UnitGetType(hUnit) != UNIT_PLAYER)
			continue;
#line 466
		SCmdSendSpellIcon(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 255, 1, 0, 65535);
	}
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0055bfe0, line 485; 1.10's lines are 8 lower before and behind it) */
void __fastcall ITEMSModeClearMarked(UNIT *hUnit)
{
#line 477
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
}

__inline int __fastcall ITEMSModeGetBookSkill(UNIT *hItem)
{
	BOOKSTXT *pSuffix;

#line 484
	D2ASSERT(hItem);


	if (ITEMSIsA(hItem, ITEMTYPE_SCROLL) || ITEMSIsA(hItem, ITEMTYPE_TOME))
	{
		pSuffix = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
		if (pSuffix)
		{
			if (ITEMSIsA(hItem, ITEMTYPE_SCROLL))
				return pSuffix->scrollskill;
			if (ITEMSIsA(hItem, ITEMTYPE_TOME))
				return pSuffix->bookskill;
		}
	}
	return -1;
}


static BOOL __fastcall ITEMSModeUpdateBookSkill(UNIT *hUnit, UNIT *hItem, BOOL fAdd)
{
	int nSkill;
	int nQuantity;
	int nCount;
	void *hSkill;

	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill != -1)
	{
		nQuantity = StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
		if (nQuantity || !ITEMSIsA(hItem, ITEMTYPE_TOME))
		{
			if (!nQuantity)
				nQuantity = 1;
			hSkill = SkillsFindByKey(hUnit, nSkill, -1);
			if (fAdd)
			{
				if (hSkill == NULL)
				{
					nCount = nQuantity;
					StatsUnitAddValue(hUnit, STATS_NEWSKILLS, nQuantity, 0);
					SkillsAdd(hUnit, nSkill);
					hSkill = SkillsFindByKey(hUnit, nSkill, -1);
#line 541
					D2ASSERT(hSkill);
				}
				else
					nCount = SkillsGetNodeCount(hSkill) + nQuantity;
			}
			else if (hSkill)
			{
				nCount = SkillsGetNodeCount(hSkill) - nQuantity;
				if (nCount < 0)
					nCount = 0;
			}
			else
			{
#line 552
				D2ASSERT(0);
			}
			SkillsSetNodeCount(hSkill, nCount);
#line 556
			SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), (WORD)nSkill, (BYTE)nCount);
			if (!nCount)
			{

				if (UnitGetLeftSkill(hUnit) == hSkill)
					SkillsSetCurrent(hUnit, TRUE, 0, -1);
				if (UnitGetRightSkill(hUnit) == hSkill)
					SkillsSetCurrent(hUnit, FALSE, 0, -1);
			}
			return TRUE;
		}
	}
	return FALSE;
}

void ITEMSModeAddItemSkill(UNIT *hUnit, UNIT *hItem)
{
#line 581
	D2ASSERT(hUnit);
#line 582
	D2ASSERT(hItem);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
}

void __fastcall ITEMSModeApplyEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce)
{
	ITEMSTXT *ptItemStats;
	void *ptGemMods;
	UNIT *hOther;
	BOOL fDyeMode;
	BOOL fApply;

	if (hUnit == NULL || hItem == NULL)
		return;
	if (UnitGetType(hItem) != UNIT_ITEM)
	{
		ErrorManagerLogTo("", "[sITEMSAddStatsList] tried to add stats for deleted/non item");
		return;
	}
	if (UnitGetType(hUnit) == UNIT_PLAYER && StatsGetState(hUnit, STATE_PLAYERBODY))
		return;

	if (ITEMSIsA(hItem, ITEMTYPE_GEM))
	{
		if (UnitGetType(hUnit) != UNIT_ITEM)
			return;
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats == NULL)
			return;
		ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
		if (ptGemMods == NULL)
			return;
		ITEMSModsApply(2, 0, hItem, ptGemMods, ITEMSGemApplyType(hUnit), 0);
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_RUNE))
	{
		if (UnitGetType(hUnit) != UNIT_ITEM)
			return;
		ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
		if (ptItemStats == NULL)
			return;
		ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
		if (ptGemMods == NULL)
			return;
		ITEMSModsApply(5, hUnit, hItem, ptGemMods, ITEMSGemApplyType(hUnit), 0);
	}
	else if (ITEMSDataGetModType(hItem) == 5)
		ITEMSUpdateSet(hUnit, hItem, 0, 0);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
	hOther = NULL;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		hOther = INVENTORYFindEquippedMatch(ITEMSModeGetItemInventory(hUnit));
	fDyeMode = TRUE;
	fApply = TRUE;
	if (UnitIsBarbarian(hUnit))
	{
		if (hItem != hOther && ITEMSIsA(hItem, ITEMTYPE_WEAPON))
			fDyeMode = FALSE;
#line 686
		if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE) && !fForce)
			fApply = FALSE;
	}
#line 695
	else if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE) && !fForce)
		fApply = FALSE;
	if (fApply)
		StatsUnitApplyDye(hUnit, hItem, fDyeMode);
	if (hUnit->ptPath)
#line 709
		UnitUpdateAnimRate(hUnit, D2_THIS_FILE, __LINE__);
}


void __fastcall ITEMSModeApplyHirelingEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce)
{
	ITEMSModeApplyEffects(ptGame, hItem, hUnit, fForce);
}


void ITEMSModeRemoveItemSkill(UNIT *hUnit, UNIT *hItem)
{
#line 899
	D2ASSERT(hUnit);
#line 900
	D2ASSERT(hItem);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
}

void __fastcall ITEMSModeRemoveEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce, BOOL fClamp)
{
	UNIT *hOther;

	if (hUnit == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return;
	if (UnitGetType(hUnit) == UNIT_PLAYER && StatsGetState(hUnit, STATE_PLAYERBODY))
		return;
	if (hUnit != (UNIT *)(BOOL)StatsTestModifying(hItem, NULL))
		return;
	if (ITEMSDataGetModType(hItem) == 5)
		ITEMSUpdateSet(hUnit, hItem, 1, 0);
	hOther = NULL;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		hOther = INVENTORYFindEquippedMatch(ITEMSModeGetItemInventory(hUnit));
#line 967
	if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE) || fForce)
		StatsUnitRemoveDye(hUnit, hItem);
	if (UnitIsBarbarian(hUnit) && hOther && ITEMSIsA(hItem, ITEMTYPE_WEAPON) && hOther != hItem)
	{
#line 981
		if ((!ITEMSDataTestFlagsDebug(hOther, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE) || fForce) && (BOOL)StatsTestModifying(hOther, NULL))
			StatsUnitApplyDye(hUnit, hOther, 1);
	}
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
	if (fClamp)
		StatsUnitClampToMax(hUnit);
}

static BOOL __fastcall ITEMSModeListHasQuestItem(UNIT *hItem, ITEMSTXT *ptItemStats, void *ptNode);


BOOL __fastcall ITEMSModeTestCodePair(ITEMSTXT *ptStatsA, ITEMSTXT *ptStatsB, int nCodeA, int nCodeB)
{
	if (ptStatsA->code == nCodeA && ptStatsB->code == nCodeB)
		return TRUE;
	if (ptStatsA->code == nCodeB && ptStatsB->code == nCodeA)
		return TRUE;
	return FALSE;
}

BOOL __fastcall ITEMSModeCanTakeQuestItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	void *ptNode;
	void *ptHead;
	void *ptOtherHead;
	UNIT *hPlayer;
	DWORD dwCode;
	int nQuest;
	void *ptInventory;
	int i;

	ptInventory = hUnit->ptInventory;
	ptHead = INVENTORYGetCategoryListHead(ptInventory);
	if (ptInventory == NULL)
		return FALSE;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats == NULL)
		return FALSE;

	if (ITEMSModeGetCarryOne(hItem) && ITEMSModeListHasQuestItem(hItem, ptItemStats, ptHead))
		return FALSE;
	if (!ptItemStats->quest)
		return TRUE;
	dwCode = ptItemStats->code;
	if (dwCode == 544437089)
	{
		if (!StepTestGridBit(PlayerReadQuestRecord(ptGame, hUnit), 9, 5))
			return FALSE;
	}
	else if (dwCode == 540291946)
	{
		if (StepTestGridBit(PlayerReadQuestRecord(ptGame, hUnit), 20, 0))
			return FALSE;
	}
	else if (dwCode == 544897400)
	{
		if (!StepTestGridBit(PlayerReadQuestRecord(ptGame, hUnit), 20, 5))
			return FALSE;
	}
	else if (dwCode == 540226407)
	{
		if (StepTestGridBit(PlayerReadQuestRecord(ptGame, hUnit), 19, 7) || StepTestGridBit(PlayerReadQuestRecord(ptGame, hUnit), 19, 8))
			return FALSE;
	}
	else if (dwCode == 540177012)
	{
		if (!StepTestGridBit(PlayerReadQuestRecord(ptGame, hUnit), 37, 8) || StepTestGridBit(PlayerReadQuestRecord(ptGame, hUnit), 37, 7))
			return FALSE;
	}
	nQuest = ptItemStats->quest - 1;
	if (nQuest == 9)
	{
		if (StepTestGridBit(PlayerReadQuestRecord(ptGame, hUnit), 10, 0) && ptItemStats->code != 544763746)
			return FALSE;
	}
	else if (nQuest == 4)
	{
		if (StepTestGridBit(PlayerReadQuestRecord(ptGame, hUnit), 4, 0) && ptItemStats->code != 543647084)
			return FALSE;
	}
	else
	{
		for (i = 0; i < arrsize(sgatItemQuests); i++)
			if (ptItemStats->quest == sgatItemQuests[i].bItemQuest && StepTestGridBit(PlayerReadQuestRecord(ptGame, hUnit), sgatItemQuests[i].nQuest, 0))
				return FALSE;
	}
	if (ITEMSModeListHasQuestItem(hItem, ptItemStats, ptHead))
		return FALSE;
	for (ptNode = INVENTORYGetTrackedListHead(hUnit->ptInventory); ptNode; ptNode = INVENTORYNodeGetTrackedNext(ptNode))
	{
		hPlayer = SUnitFind(ptGame, UNIT_PLAYER, (DWORD)(INVENTORYNodeGetTrackedKey(ptNode)));
		if (hPlayer && hPlayer->ptInventory && (ptOtherHead = INVENTORYGetCategoryListHead(hPlayer->ptInventory)) && ITEMSModeListHasQuestItem(hItem, ptItemStats, ptOtherHead))
			return FALSE;
	}
	return TRUE;
}


static BOOL __fastcall ITEMSModeListHasQuestItem(UNIT *hItem, ITEMSTXT *ptItemStats, void *ptNode)
{
	void *ptNext;
	UNIT *hInvItem;
	ITEMSTXT *ptInvStats;
	UNIQUEITEMSTXT *ptUnique;
	int nUnique;

	nUnique = -1;
	ptUnique = ITEMSModeGetCarryOne(hItem);
	if (ptUnique)
		nUnique = ptUnique->nIndex;
	while (ptNode)
	{
		hInvItem = INVENTORYNodeGetKeyA(ptNode);
		ptNext = INVENTORYNodeGetNext(ptNode);
		if (hInvItem == hItem)
			break;
		if (UnitGetType(hInvItem) == UNIT_ITEM)
		{
			if (nUnique >= 0 && ITEMSDataGetPage(hInvItem) != 1 && ITEMSDataGetModType(hInvItem) == 7 && (int)ITEMSDataGetUniqueOrSetRow(hInvItem) == nUnique)
				return TRUE;
			ptInvStats = ItemTblsGetItemStats(UnitGetClass(hInvItem));
			if (ptInvStats->quest && ITEMSDataGetPage(hInvItem) != 1 && ptInvStats->quest == ptItemStats->quest
				&& (ptItemStats->code == ptInvStats->code
				|| (ptItemStats->code == 540291946 && ptInvStats->code == 540291943)
				|| (ptItemStats->code == 540291943 && ptInvStats->code == 540291946)
				|| (ptItemStats->code == 544435042 && ptInvStats->code == 543452002)
				|| (ptItemStats->code == 543452002 && ptInvStats->code == 544435042)
				|| (ptItemStats->code == 540226404 && ptInvStats->code == 540226407)
				|| (ptItemStats->code == 540226407 && ptInvStats->code == 540226404)
				|| (ptItemStats->code == 544502632 && ptInvStats->code == 543585133)
				|| (ptItemStats->code == 543585133 && ptInvStats->code == 544502632)
				|| (ptItemStats->code == 544502632 && ptInvStats->code == 544237942)
				|| (ptItemStats->code == 544237942 && ptInvStats->code == 544502632)
				|| (ptItemStats->code == 540173937 && ptInvStats->code == 540108401)
				|| (ptItemStats->code == 540108401 && ptInvStats->code == 540173937)
				|| (ptItemStats->code == 540173937 && ptInvStats->code == 544368753)
				|| (ptItemStats->code == 544368753 && ptInvStats->code == 540173937)
				|| (ptItemStats->code == 540173937 && ptInvStats->code == 544826737)
				|| (ptItemStats->code == 544826737 && ptInvStats->code == 540173937)
				|| (ptItemStats->code == 540173937 && ptInvStats->code == 544367217)
				|| (ptItemStats->code == 544367217 && ptInvStats->code == 540173937)))
				return TRUE;
		}
		ptNode = ptNext;
	}
	return FALSE;
}


static __inline void ITEMSModeDropBack(UNIT *hUnit, UNIT *hItem, int nEvent)
{
	DungeonRoomAddNode(UnitGetPathRoom(hItem), UnitGetType(hItem), UnitGetId(hItem));
	ITEMSDataSetPage(hItem, 255);
	UnitSetFlag0(hItem, UNITFLAG0_OWNED);
	UnitSetMode(hItem, ITEMMODE_ONGROUND);
	SUnitSetEvent(hUnit, nEvent, hUnit);
}

void __fastcall ITEMSModePickupToCursor(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	void *hInventory;
	UNIT *hItem;

#line 1351
	D2ASSERT(ptGame);
#line 1352
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 1357
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return;
	if (PlayerIsBusy(hUnit))
		return;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (UnitGetType(hItem) != UNIT_ITEM)
		return;
	if (UnitGetMode(hItem) != ITEMMODE_ONGROUND)
	{
		*pnResult = 1;
		return;
	}
	if (!ITEMSModeCanTakeQuestItem(ptGame, hUnit, hItem))
	{
		ITEMSModeDropBack(hUnit, hItem, 19);
		return;
	}
	DungeonRoomAddNode(UnitGetPathRoom(hItem), UnitGetType(hItem), UnitGetId(hItem));
	if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
		ITEMSModePickupGold(ptGame, hUnit, hItem);
	else
	{
		UnitClearCollision(hItem);
		UnitRoomRemoveUnit(hItem);
		UnitClearFlag0(hItem, 2);
		INVENTORYSetCursorItem(hInventory, hItem);
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		ITEMSDataSetCmdFlags(hItem, 64, 1);
		ITEMSDataSetPage(hItem, 255);
		UnitSetChanged(hUnit, 1);
		UnitClearFlag0(hItem, UNITFLAG0_KEEP);
		(void)INVENTORYAddDeltaNode(hInventory, hItem);
		QuestsItemAcquired(ptGame, hUnit, hItem);
	}
	SUnitSetEvent(hUnit, 1, hUnit);
}

void __fastcall ITEMSModePickupGold(GAME *ptGame, UNIT *hUnit, UNIT *hGold)
{
	int nMaxGold;
	int nGold;
	int nAmount;
	int nTake;
	int nLeft;
	UNIT *hOwner;

	nMaxGold = UnitCalcGoldLimit(hUnit);
	nGold = StatsUnitGetValue(hUnit, STATS_GOLD, 0);
	nAmount = StatsUnitGetValue(hGold, STATS_GOLD, 0);
	nLeft = 0;
	nTake = nAmount;
	if (nAmount + nGold > nMaxGold)
	{
		nTake = nMaxGold - nGold;
		nLeft = nAmount - nTake;
	}
	hOwner = SUnitGetOwner(ptGame, hGold);
	if (UnitGetType(hOwner) == UNIT_PLAYER)
		UnitStatAdd(hUnit, STATS_GOLD, nTake);
	else if (SUnitGetParty(hUnit) != 65535)
		nLeft = PartyShareGold(ptGame, hUnit, nAmount);
	else
		UnitStatAdd(hUnit, STATS_GOLD, nTake);
	DungeonRoomAddNode(UnitGetPathRoom(hGold), UnitGetType(hGold), UnitGetId(hGold));
	UnitClearCollision(hGold);
	UnitRoomRemoveUnit(hGold);
	UnitClearFlag0(hGold, 2);
	ITEMSFree(ptGame, hGold);
	if (nLeft > 0)
	{
		ITEMSDropGoldPiles(ptGame, hUnit, nLeft);
		SUnitSetEvent(hUnit, 23, hUnit);
	}
}


static void __fastcall ITEMSModeGetHandInfo(UNIT *hUnit, UNIT *hItem, ITEMHANDINFO *ptInfo)
{

#line 1636
	D2ASSERT(hItem);
#line 1637
	D2ASSERT(hUnit);
	memset(ptInfo, 0, sizeof(ITEMHANDINFO));

	if (UnitGetType(hUnit) == UNIT_PLAYER && UnitGetClass(hUnit) == 4)
		ptInfo->fDualWield = TRUE;
	if (UnitGetType(hUnit) == UNIT_PLAYER && UnitGetClass(hUnit) == 6 && ITEMSIsA(hItem, ITEMTYPE_HANDTOHAND))
		ptInfo->fDualWield = TRUE;
	if (ITEMSIsA(hItem, ITEMTYPE_BOW))
		ptInfo->fBow = TRUE;
	if (ITEMSIsA(hItem, ITEMTYPE_CROSSBOW))
		ptInfo->fCrossbow = TRUE;
	if (ITEMSIsA(hItem, ITEMTYPE_BOWQUIVER))
		ptInfo->fBowQuiver = TRUE;
	if (ITEMSIsA(hItem, ITEMTYPE_XBOWQUIVER))
		ptInfo->fXbowQuiver = TRUE;
	if (ITEMSIsA(hItem, ITEMTYPE_ANYSHIELD))
		ptInfo->fShield = TRUE;
	if (ITEMSGetTypeTwoHanded(hItem))
		ptInfo->fTwoHanded = TRUE;
	if (ITEMSIsA(hItem, ITEMTYPE_WEAPON))
		ptInfo->fWeapon = TRUE;
	if (ITEMSGetTypeThrowable(hItem) || StatsGetTotalValue(hItem, STATS_ITEM_THROWABLE, 0))
		ptInfo->fThrowable = TRUE;
	if (ITEMSIsA(hItem, ITEMTYPE_RING))
		ptInfo->fRing = TRUE;
}

static BOOL __fastcall ITEMSModeCanHoldTogether(ITEMHANDINFO *ptA, ITEMHANDINFO *ptB)
{
	if ((ptA->fBow && ptB->fBowQuiver) || (ptA->fBowQuiver && ptB->fBow))
		return TRUE;
	if ((ptA->fCrossbow && ptB->fXbowQuiver) || (ptA->fXbowQuiver && ptB->fCrossbow))
		return TRUE;
	if ((ptA->fWeapon && !ptA->fTwoHanded && ptB->fShield) || (ptB->fWeapon && !ptB->fTwoHanded && ptA->fShield))
		return TRUE;
	if (ptA->fWeapon && !ptA->fTwoHanded && ptB->fWeapon && !ptB->fTwoHanded && ptA->fDualWield && ptB->fDualWield)
		return TRUE;
	if (ptA->fRing && ptB->fRing)
		return TRUE;
	return FALSE;
}

BOOL __fastcall ITEMSModeFindBodyLoc(UNIT *hUnit, UNIT *hItem, int *pnLoc, BOOL fNoFit)
{
	void *hInventory;
	UNIT *hRight;
	UNIT *hLeft;
	UNIT *hFirst;
	UNIT *hSecond;
	BYTE bLoc1;
	BYTE bLoc2;
	ITEMHANDINFO tOther;
	ITEMHANDINFO tItem;

#line 1739
	D2ASSERT(hUnit);
#line 1740
	D2ASSERT(hItem);
	{

		if (fNoFit)
		{
			if (!ITEMSTestHasBodyLoc(hItem))
				return FALSE;
#line 1745
			if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
				return FALSE;
			if (!ITEMSTestEffectsActive(hItem))
				return FALSE;
			if (ITEMSGetType(hItem) == ITEMTYPE_THROWNPOTION)
				return FALSE;
		}
#line 1754
		else if (!ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0) || !ITEMSTestHasBodyLoc(hItem) || !ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE) || !ITEMSTestEffectsActive(hItem))
			return FALSE;
		else if (ITEMSGetType(hItem) == ITEMTYPE_THROWNPOTION)
			return FALSE;
		hInventory = hUnit->ptInventory;
		hRight = INVENTORYGetLocSlot(hInventory, BODYLOC_RARM);
		hLeft = INVENTORYGetLocSlot(hInventory, BODYLOC_LARM);
		if (ITEMSGetQuiverByIndex(ITEMSGetType(hItem)))
		{
			if (!(hRight && ITEMSIsA(hItem, ITEMSGetShoots(hRight))) && !(hLeft && ITEMSIsA(hItem, ITEMSGetShoots(hLeft))))
				return FALSE;
		}
		ITEMSGetTypeBodyLocs(hItem, &bLoc1, &bLoc2);
		if (bLoc1 == bLoc2)
		{
			if (INVENTORYGetLocSlot(hInventory, bLoc1))
				return FALSE;
			*pnLoc = bLoc1;
			return TRUE;
		}
		ITEMSModeGetHandInfo(hUnit, hItem, &tItem);
		hFirst = INVENTORYGetLocSlot(hInventory, bLoc1);
		hSecond = INVENTORYGetLocSlot(hInventory, bLoc2);
		if (hFirst && hSecond)
			return FALSE;
		if (hFirst == NULL && hSecond == NULL)
		{
			*pnLoc = bLoc1;
			return TRUE;
		}
		if (hFirst)
		{
			ITEMSModeGetHandInfo(hUnit, hFirst, &tOther);
			if (!ITEMSModeCanHoldTogether(&tItem, &tOther))
				return FALSE;
			*pnLoc = bLoc2;
			return TRUE;
		}
		ITEMSModeGetHandInfo(hUnit, hSecond, &tOther);
		if (!ITEMSModeCanHoldTogether(&tItem, &tOther))
			return FALSE;
		*pnLoc = bLoc1;
		return TRUE; }
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; 1.14d still has it here (0055d920) */
void __fastcall ITEMSModeNothing(GAME *ptGame, UNIT *hUnit)
{
}

static __inline BOOL ITEMSModeStackOntoInventory(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult);




static __inline void ITEMSModeLeaveRoom(UNIT *hItem)
{
	GAMEROOM *hRoom;

	hRoom = UnitGetPathRoom(hItem);
	if (hRoom)
	{
		DungeonRoomAddNode(hRoom, UnitGetType(hItem), UnitGetId(hItem));
		UnitClearCollision(hItem);
		UnitRoomRemoveUnit(hItem);
	}
}

static BOOL __fastcall ITEMSModeStackItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	UNIT *hDest;
	int nTries;
	int nSrcValue;
	int nDstValue;
	int nMaxStack;
	int nQuantity;
	int nDurability;
	GAMEROOM *hRoom;

	hInventory = hUnit->ptInventory;
	nTries = 0;
	hDest = NULL;
	while (StatsUnitGetValue(hItem, STATS_QUANTITY, 0) > 0)
	{
		nTries++;
		if (ITEMSAutoStacks(hItem))
		{
			if (ITEMSGetQuiver(hItem))
			{
				hDest = INVENTORYFindEquippedStack(hInventory, hItem, hDest);
				if (hDest == NULL)
					hDest = INVENTORYFindGridStack(hInventory, hItem, hDest);
			}
			else
				hDest = INVENTORYFindGridStack(hInventory, hItem, hDest);
		}
		if (hDest == NULL)
			return FALSE;
		if (!ITEMSTestCanStack(hItem, hDest))
			continue;
		nSrcValue = StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
		nDstValue = StatsUnitGetValue(hDest, STATS_QUANTITY, 0);
		if (nDstValue + nSrcValue > (int)ITEMSGetTypeMaxStack(hDest))
		{
			nMaxStack = ITEMSGetTypeMaxStack(hDest);
#line 1462
			D2ASSERT(nMaxStack >= 0);
			StatsUnitSetValue(hDest, STATS_QUANTITY, nMaxStack, 0);
#line 1465
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STATS_QUANTITY, nMaxStack, 0);
			nQuantity = nDstValue - nMaxStack + nSrcValue;
#line 1467
			D2ASSERT(nQuantity >= 0);
			StatsUnitSetValue(hItem, STATS_QUANTITY, nQuantity, 0);
			if (ITEMSGetType(hItem) == ITEMTYPE_TOME)
				if (ITEMSGetType(hDest) == ITEMTYPE_TOME)
				{
					nMaxStack = ITEMSGetTypeMaxStack(hDest);
					ITEMSModeAddBookCharges(hUnit, hDest, nMaxStack - nDstValue);
				}
			continue;
		}
		nQuantity = nDstValue + nSrcValue;
#line 1478
		D2ASSERT(nQuantity >= 0);
		if (ITEMSTestTypeHasDurability(hItem))
		{

			nDurability = StatsUnitGetValue(hItem, STATS_DURABILITY, 0);
			if (nDurability < StatsUnitGetValue(hDest, STATS_DURABILITY, 0))
			{
				StatsUnitSetValue(hDest, STATS_DURABILITY, nDurability, 0);
#line 1491
				SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STATS_DURABILITY, nDurability, 0);
			}
		}
		StatsUnitSetValue(hDest, STATS_QUANTITY, nQuantity, 0);
		StatsUnitSetValue(hItem, STATS_QUANTITY, 0, 0);
#line 1500
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STATS_QUANTITY, nQuantity, 0);
		if (ITEMSGetType(hItem) == ITEMTYPE_TOME)
			if (ITEMSGetType(hDest) == ITEMTYPE_TOME)
				ITEMSModeAddBookCharges(hUnit, hDest, nSrcValue);
		hRoom = UnitGetPathRoom(hItem);
		if (hRoom)
		{
			DungeonRoomAddNode(hRoom, UnitGetType(hItem), UnitGetId(hItem));
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
		UnitClearFlag0(hItem, 2);
		ITEMSFree(ptGame, hItem);
		INVENTORYSetCursorItem(hInventory, 0);
		return TRUE;
	}
	if (!nTries)
		return FALSE;
#line 1525
	D2ASSERT(0);
	return FALSE;
}

static void __fastcall ITEMSModeAddBookCharges(UNIT *hUnit, UNIT *hItem, int nCharges)
{
	int nSkill;
	void *hSkill;
	int nCount;

#line 506
	D2ASSERT(hUnit);
#line 507
	D2ASSERT(hItem);
	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill == -1)
		return;
	hSkill = SkillsFindByKey(hUnit, nSkill, -1);
	if (hSkill == NULL)
		return;
	nCount = SkillsGetNodeCount(hSkill);
	nCount += nCharges;
	SkillsSetNodeCount(hSkill, nCount);
#line 515
	SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), (WORD)nSkill, (BYTE)nCount);
}

static BOOL __fastcall ITEMSModeStackTome(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	UNIT *hDest;
	int nSrcValue;
	int nDstValue;
	int nDstMaxValue;
	int nQuantity;
	GAMEROOM *hRoom;

#line 1553
	D2ASSERT(ptGame);
	hInventory = hUnit->ptInventory;
	hDest = INVENTORYFindGridBook(hInventory, hItem, 0);
	if (hDest == NULL)
		return FALSE;
	nSrcValue = StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
#line 1565
	D2ASSERT(nSrcValue >= 0);
	nDstValue = StatsUnitGetValue(hDest, STATS_QUANTITY, 0);
#line 1567
	D2ASSERT(nDstValue >= 0);
	nDstMaxValue = ITEMSGetTypeMaxStack(hDest);
#line 1569
	D2ASSERT(nDstMaxValue >= 0);
	if (nDstValue + nSrcValue > nDstMaxValue)
	{
		StatsUnitSetValue(hDest, STATS_QUANTITY, nDstMaxValue, 0);
#line 1575
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STATS_QUANTITY, nDstMaxValue, 0);
		nQuantity = nDstValue - nDstMaxValue + nSrcValue;
#line 1577
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(hItem, STATS_QUANTITY, nQuantity, 0);
#line 1580
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_QUANTITY, nQuantity, 0);
		ITEMSModeAddBookCharges(hUnit, hDest, nDstMaxValue - nDstValue);
	}
	else
	{
		nQuantity = nDstValue + nSrcValue;
#line 1588
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(hDest, STATS_QUANTITY, nQuantity, 0);
#line 1591
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hDest, 1, STATS_QUANTITY, nQuantity, 0);
		ITEMSModeAddBookCharges(hUnit, hDest, nSrcValue);
		hRoom = UnitGetPathRoom(hItem);
		if (hRoom)
		{
			DungeonRoomAddNode(hRoom, UnitGetType(hItem), UnitGetId(hItem));
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
		UnitClearFlag0(hItem, 2);
		ITEMSFree(ptGame, hItem);
		INVENTORYSetCursorItem(hInventory, 0);
	}
	return TRUE;
}

static __inline BOOL ITEMSModeScrollOntoTome(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult)
{
	void *hInventory;
	UNIT *hDest;

	hInventory = hUnit->ptInventory;
	hDest = INVENTORYFindGridBook(hInventory, hItem, 0);
	if (hDest)
		return ITEMSModeScrollToTome(ptGame, hUnit, UnitGetId(hItem), UnitGetId(hDest), pnResult);
	return FALSE;
}

static __inline BOOL ITEMSModeStackOntoInventory(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult)
{
	if (ITEMSIsA(hItem, ITEMTYPE_SCROLL))
		return ITEMSModeScrollOntoTome(ptGame, hUnit, hItem, pnResult);
	if (ITEMSIsA(hItem, ITEMTYPE_TOME))
		return ITEMSModeStackTome(ptGame, hUnit, hItem);
	if (ITEMSGetTypeStackable(hItem) && ITEMSAutoStacks(hItem))
		return ITEMSModeStackItem(ptGame, hUnit, hItem);
	return FALSE;
}

static BOOL __fastcall ITEMSModePlaceInGrid(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fFromGround, DWORD dwPage, const char *szFile, int nLine)
{
	void *hInventory;
	GAMEROOM *hRoom;

#line 1845
	D2ASSERT(ptGame);
	hInventory = hUnit->ptInventory;
#line 1848
	D2ASSERT(hInventory);
	if (INVENTORYPlaceItem(hInventory, hItem, UnitGetInvRecordIndex(hUnit, dwPage, ptGame->fExpansion), 0, 0, szFile, nLine))
	{
	if (fFromGround)
	{
		hRoom = UnitGetPathRoom(hItem);
		if (hRoom)
		{
			DungeonRoomAddNode(hRoom, UnitGetType(hItem), UnitGetId(hItem));
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
	}
	if (INVENTORYAddItem(hInventory, hItem, 1))
	{
		INVENTORYSetCursorItem(hInventory, 0);
		ITEMSModeAddItemSkill(hUnit, hItem);
		if (ITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		UnitClearFlag0(hItem, 2);
		UnitSetMode(hItem, ITEMMODE_STORED);
		ITEMSDataSetCmdFlags(hItem, 128, 1);
		(void)INVENTORYAddDeltaNode(hInventory, hItem);
		UnitSetChanged(hUnit, 1);
		UnitClearFlag0(hItem, UNITFLAG0_KEEP);
		ITEMSDataSetPage(hItem, dwPage);
		QuestsItemAcquired(ptGame, hUnit, hItem);
		if (ITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
		return TRUE;
	}
#line 1886
	D2ASSERT(0);
	}
	return FALSE;
}

BOOL __fastcall ITEMSModePickupToInventory(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	void *hInventory;
	UNIT *hItem;

#line 1897
	D2ASSERT(ptGame);
#line 1898
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 1903
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	if (PlayerIsBusy(hUnit))
		return FALSE;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_ONGROUND)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	if (!ITEMSModeCanTakeQuestItem(ptGame, hUnit, hItem))
	{
		ITEMSModeDropBack(hUnit, hItem, 19);
		return FALSE;
	}
	SUnitSetEvent(hUnit, 1, hUnit);
	if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
	{
		ITEMSModePickupGold(ptGame, hUnit, hItem);
		return TRUE;
	}
	if (ITEMSModeStackOntoInventory(ptGame, hUnit, hItem, (int *)&dwItemId))
		return FALSE;
	if (ITEMSModeFindBodyLoc(hUnit, hItem, (int *)&dwItemId, FALSE))
	{
		if (INVENTORYTestBodyLocPlace(hUnit, dwItemId, hItem, 0) != 1)
		{
			*pnResult = 1;
			return FALSE;
		}
		ITEMSModeLeaveRoom(hItem);
		if (!ITEMSModeEquipFromGround(ptGame, hUnit, hItem, FALSE))
			return FALSE;
		QuestsItemAcquired(ptGame, hUnit, hItem);
		return TRUE;
	}
	if (ITEMSGetTypeBelt(hItem) && ITEMSTestAutobeltOrFits(hInventory, hItem) && INVENTORYAddBeltItem(hInventory, hItem))
	{
		if (UnitGetPathRoom(hItem))
		{
			DungeonRoomAddNode(UnitGetPathRoom(hItem), UnitGetType(hItem), UnitGetId(hItem));
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
		if (INVENTORYAddItem(hInventory, hItem, 2))
		{
			INVENTORYSetCursorItem(hInventory, 0);
			ITEMSModeAddItemSkill(hUnit, hItem);
			if (ITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			UnitClearFlag0(hItem, 2);
			UnitSetMode(hItem, ITEMMODE_BELT);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetCmdFlags(hItem, 8192, 1);
			UnitClearFlag0(hItem, UNITFLAG0_KEEP);
			(void)INVENTORYAddDeltaNode(hInventory, hItem);
			UnitSetChanged(hUnit, 1);
			if (ITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
			return TRUE;
		}
#line 2012
		D2ASSERT(0);
	}
#line 2014
	if (ITEMSModePlaceInGrid(ptGame, hUnit, hItem, TRUE, 0, D2_THIS_FILE, __LINE__))
		return TRUE;
	ITEMSModeDropBack(hUnit, hItem, 23);
	return FALSE;
}

static inline void ITEMSModeDropCubeContents(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	void *hInventory;
	void *ptNode;
	void *ptNext;
	UNIT *hInvItem;
	UNIT *hRemove;
	DWORD dwFlags;
	BYTE bPage;
	DWORD dwRecord;
	GAMEROOM *hRoom;
	COLPOINT tFrom;
	COLPOINT tTo;

	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 2030
	D2ASSERT(ptItemStats);
	if (ptItemStats->code != 544763746)
		return;
	hInventory = hUnit->ptInventory;
	ptNode = INVENTORYGetCategoryListHead(hInventory);
	while (ptNode)
	{
		hInvItem = INVENTORYNodeGetKeyA(ptNode);
		ptNext = INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hInvItem) == 3)
		{
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, 1);
			ITEMSDataSetPreviousPage(hItem, 3);
#line 2044
			SCmdSendItemFromGrid(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit, hInvItem, dwFlags);
			hRemove = INVENTORYRemoveItem(hInventory, hInvItem);
#line 2046
			D2ASSERT(hRemove);
#line 2047
			D2ASSERT(hInvItem == hRemove);
			bPage = ITEMSDataGetPage(hInvItem);
			dwRecord = UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);
#line 2050
			INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitReadX(hInvItem), UnitReadY(hInvItem), dwRecord, 0, bPage);
			UnitSetMode(hRemove, ITEMMODE_CURSOR);
			ITEMSDataSetPage(hInvItem, 0);
#line 2054
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hInvItem), 0, 0, TRUE, TRUE, NULL))
			{
				ITEMSDataSetPage(hInvItem, 255);
				UnitGetPosition(hUnit, &tFrom);
				hRoom = ITEMSFindDropSpot(UnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
				if (hRoom == NULL)
					continue;
				ITEMSPlaceInRoom(ptGame, hUnit, hInvItem, hRoom, tTo.nX, tTo.nY);
			}
		}
		ptNode = ptNext;
	}
}

void __fastcall ITEMSModeDropCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId)
{
	UNIT *hItem;
	GAMEROOM *hRoom;
	COLPOINT tFrom;
	COLPOINT tTo;

#line 2082
	D2ASSERT(ptGame);
#line 2083
	D2ASSERT(hUnit);
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (UnitGetType(hItem) != UNIT_ITEM || UnitGetMode(hItem) != ITEMMODE_CURSOR)
		return;
	UnitGetPosition(hUnit, &tFrom);
	hRoom = ITEMSFindDropSpot(UnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
	if (hRoom == NULL)
		return;
	ITEMSPlaceInRoom(ptGame, hUnit, hItem, hRoom, tTo.nX, tTo.nY);
	INVENTORYSetCursorItem(hUnit->ptInventory, 0);
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		ITEMSDataSetFlags(hItem, 1, 1);
#line 2125
	if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hItem, 16384, 0);
	ITEMSModeDropCubeContents(ptGame, hUnit, hItem);
}

BOOL __fastcall ITEMSModePlaceCursorItem(const char *szFile, int nLine, GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int nX, int nY, BOOL fAnywhere, BOOL fSend, void *hOtherInventory)
{
	UNIT *hItem;
	BYTE bPage;
	void *hInventory;
	DWORD dwRecord;
	BOOL fClearCursor;
	BOOL fPlaced;
	BOOL fTrade;

	if (ptGame == NULL || hUnit == NULL)
		return FALSE;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (UnitGetType(hItem) != UNIT_ITEM || UnitGetMode(hItem) != ITEMMODE_CURSOR)
		return FALSE;
	bPage = ITEMSDataGetPage(hItem);
	if (hOtherInventory == NULL)
	{
		hOtherInventory = hUnit->ptInventory;
		if (hOtherInventory == NULL)
			return FALSE;
	}
	hInventory = hOtherInventory;
	fTrade = FALSE;
	fClearCursor = TRUE;
	dwRecord = UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		switch (bPage)
		{
		case 1:
			fClearCursor = FALSE;
			break;
		case 2:
			fTrade = TRUE;
			break;
		}
	}
	if (fAnywhere)
		fPlaced = INVENTORYPlaceItem(hInventory, hItem, dwRecord, 0, bPage, szFile, nLine);
	else
	{
		if (nX < 0)
			nX = 0;
		if (nY < 0)
			nY = 0;
		fPlaced = INVENTORYPlaceItemAt(hInventory, hItem, nX, nY, dwRecord, 0, bPage);
	}
	if (!fPlaced || !INVENTORYAddItem(hInventory, hItem, 1))
		return FALSE;
	if (ITEMSDataGetPage(hItem) != 4 && UnitGetType(hUnit) == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
	UnitClearFlag0(hItem, 2);
	if (ITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
	if (fClearCursor)
		INVENTORYSetCursorItem(hInventory, 0);
	UnitSetMode(hItem, ITEMMODE_STORED);
	if (fSend)
	{
		ITEMSDataSetCmdFlags(hItem, 2, 1);
		if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
			ITEMSDataSetFlags(hItem, 1, 1);
#line 2269
		if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
			ITEMSDataSetFlags(hItem, 16384, 0);
		UnitSetChanged(hUnit, 1);
		(void)INVENTORYAddDeltaNode(hInventory, hItem);
	}
	if (fTrade == TRUE)
		PlrTradeAddItem(ptGame, hUnit, hItem);
	if (ITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	return TRUE;
}

BOOL __fastcall ITEMSModeTakeToCursor(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult, int nSend, BOOL fFlag20, void *hOtherInventory, BOOL fForce)
{
	void *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	BYTE bPage;
	DWORD dwRecord;
	BOOL fClearCursor;
	BOOL fTrade;

#line 2293
	D2ASSERT(ptGame);
#line 2294
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
	if (hOtherInventory)
		hInventory = hOtherInventory;
#line 2303
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory) && !fForce)
		return FALSE;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetType(hUnit) == UNIT_PLAYER && !PlayerIsBusy(hUnit) && ITEMSDataGetPage(hItem))
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetMode(hItem) != ITEMMODE_STORED)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	UnitClearFlag0(hItem, 2);
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 2358
	D2ASSERT(hRemove);
#line 2359
	D2ASSERT(hItem == hRemove);
	ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
	if (ITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
	bPage = ITEMSDataGetPage(hItem);
	dwRecord = UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);
	fTrade = FALSE;
	fClearCursor = TRUE;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		switch (bPage)
		{
		case 1:
			fClearCursor = FALSE;
			break;
		case 2:
			fTrade = TRUE;
			break;
		}
	}
	else
		fClearCursor = FALSE;

#line 2388
	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitReadX(hItem), UnitReadY(hItem), dwRecord, 0, bPage);
	ITEMSDataSetPreviousPage(hItem, bPage);
	ITEMSDataSetPage(hItem, 255);
	if (fClearCursor)
		INVENTORYSetCursorItem(hInventory, hItem);
	UnitSetMode(hItem, ITEMMODE_CURSOR);
	if (nSend == 1)
	{
		if (fFlag20)
			ITEMSDataSetFlags(hItem, 32, 1);
		if (fTrade == TRUE)
			PlrTradeRemoveItem(ptGame, hUnit, hItem);
		ITEMSDataSetCmdFlags(hItem, 4, 1);
		if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
			ITEMSDataSetFlags(hItem, 1, 1);
#line 2407
		if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
			ITEMSDataSetFlags(hItem, 16384, 0);
		(void)INVENTORYAddDeltaNode(hInventory, hItem);
		UnitSetChanged(hUnit, 1);
	}
	return TRUE;
}







static __inline void ITEMSModeOfferAddEffects(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	BYTE bCategory;

	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	bCategory = ITEMSGetCategory(hItem);
	if (bCategory == 11 || bCategory == 12)
		return;
	INVENTORYOfferAddDelta(hInventory, hItem);
	if (UnitGetAnimMode(hItem) == 1)
	{
		ITEMSModeApplyEffects(ptGame, hItem, hUnit, TRUE);
		return;
	}
	if (UnitGetAnimMode(hItem) == 0 && ITEMSTestCharmActive(hItem, hUnit))
		ITEMSModeApplyEffects(ptGame, hItem, hUnit, TRUE);
}


BOOL __fastcall ITEMSModeTestRequired(UNIT *hUnit, UNIT *hItem)
{
	BOOL fFits;
	void *hInventory;
	UNIT *hHand;

	fFits = ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0);
	if (fFits && ITEMSGetQuiver(hItem))
	{
		hInventory = hUnit->ptInventory;
		hHand = INVENTORYGetLocSlot(hInventory, BODYLOC_RARM);
		if (hHand == hItem)
			hHand = INVENTORYGetLocSlot(hInventory, BODYLOC_LARM);
		if (hHand == NULL || !ITEMSIsA(hHand, ITEMSGetQuiver(hItem)))
			fFits = FALSE;
	}
	return fFits;
}


struct ITEMMODESTATE
{
	int nLife;
	int nMana;
	int nStamina;
	int nRightSkill;
	int nLeftSkill;
	int nRightItemId;
	int nLeftItemId;
};


CLIENT *__fastcall ITEMSModeGetOwnerClient(UNIT *hUnit)
{
	UNIT *hOwner;

	if (UnitGetType(hUnit) == UNIT_PLAYER)
#line 2611
		return SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	hOwner = AiGetOwner(hUnit);
	if (UnitGetType(hOwner) == UNIT_PLAYER)
#line 2616
		return SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__);
	return NULL;
}



void __fastcall ITEMSModeRecheckEquipment(GAME *ptGame, UNIT *hUnit, BOOL fSend)
{
	void *hInventory;
	void *ptNode;
	UNIT *hItem;
	CLIENT *ptClient;
	BOOL fAdded;
	int i, j;
	ITEMMODESTATE tState;

	if (hUnit == NULL)
		return;
	if (UnitGetType(hUnit) != UNIT_PLAYER && !UnitReadFlag0(hUnit, UNITFLAG0_200))
		return;
	ITEMSModeSaveState(hUnit, &tState);
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (hItem == NULL || INVENTORYNodeGetCategory(ptNode) != 1 || !ITEMSTestCharmActive(hItem, hUnit) || (BOOL)StatsTestModifying(hItem, NULL))
			continue;
		if (!ITEMSModeTestRequired(hUnit, hItem))
			continue;
		ITEMSDataSetFlags(hItem, 16384, 0);
		ITEMSModeOfferAddEffects(ptGame, hUnit, hItem);
	}
	for (i = 1; i < 11; i++)
	{
		hItem = INVENTORYGetLocSlot(hInventory, i);
		if (hItem == NULL)
			continue;
#line 2676
		if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE) && !(BOOL)StatsTestModifying(hItem, NULL))
			continue;
#line 2681
		if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE) && !(BOOL)StatsTestModifying(hItem, NULL))
			continue;
		if (ITEMSModeTestRequired(hUnit, hItem))
			continue;
		ITEMSDataSetFlags(hItem, 16384, 1);
		INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
		if (UnitGetAnimMode(hItem) == 1)
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, TRUE, TRUE);
	}
	do
	{
		fAdded = FALSE;
		for (j = 1; j < 11; j++)
		{
			hItem = INVENTORYGetLocSlot(hInventory, j);
#line 2707
			if (hItem == NULL || ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
				continue;
#line 2711
			if (!ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE) && (BOOL)StatsTestModifying(hItem, NULL))
				continue;
			if (!ITEMSModeTestRequired(hUnit, hItem))
				continue;
			ITEMSDataSetFlags(hItem, 16384, 0);
			ITEMSModeOfferAddEffects(ptGame, hUnit, hItem);
			fAdded = TRUE;
		}
	} while (fAdded);
	for (i = 1; i < 11; i++)
	{
		hItem = INVENTORYGetLocSlot(hInventory, i);
#line 2737
		if (hItem && ITEMSDataGetModType(hItem) == 5 && !ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE)
#line 2738
			&& !ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
		{
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, TRUE, TRUE);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, TRUE);
		}
	}
	ITEMSModeRestoreSkills(hUnit, &tState);
	UnitSetChanged(hUnit, 1);
	if (!fSend)
		return;
	ptClient = ITEMSModeGetOwnerClient(hUnit);
	if (ptClient)
		SCmdSendEquipmentChecked(ptClient, hUnit, FALSE);
}

static void __fastcall ITEMSModeSaveState(UNIT *hUnit, ITEMMODESTATE *ptState)
{
	void *hSkill;

	ptState->nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS, 0);
	ptState->nMana = StatsUnitGetValue(hUnit, STATS_MANA, 0);
	ptState->nStamina = StatsUnitGetValue(hUnit, STATS_STAMINA, 0);
	hSkill = UnitGetLeftSkill(hUnit);
	if (hSkill)
	{
		ptState->nLeftItemId = SkillsGetNodeItemId(hSkill);
#line 2510
		ptState->nLeftSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	}
	else
	{
		ptState->nLeftItemId = -1;
		ptState->nLeftSkill = 0;
	}
	hSkill = UnitGetRightSkill(hUnit);
	if (hSkill)
	{
		ptState->nRightItemId = SkillsGetNodeItemId(hSkill);
#line 2522
		ptState->nRightSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	}
	else
	{
		ptState->nRightItemId = -1;
		ptState->nRightSkill = 0;
	}
}

static void __fastcall ITEMSModeRestoreSkills(UNIT *hUnit, ITEMMODESTATE *ptState)
{
	void *hSkill;

	if (ptState->nLeftSkill)
	{
		hSkill = SkillsFindByKey(hUnit, ptState->nLeftSkill, ptState->nLeftItemId);
		if (hSkill && hSkill != UnitGetLeftSkill(hUnit))
		{
			switch (SkillsTestUsable(hUnit, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsSetCurrent(hUnit, TRUE, ptState->nLeftSkill, ptState->nLeftItemId);
				break;
			}
		}
	}
	if (ptState->nRightSkill)
	{
		hSkill = SkillsFindByKey(hUnit, ptState->nRightSkill, ptState->nRightItemId);
		if (hSkill && hSkill != UnitGetRightSkill(hUnit))
		{
			switch (SkillsTestUsable(hUnit, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsSetCurrent(hUnit, FALSE, ptState->nRightSkill, ptState->nRightItemId);
				break;
			}
		}
	}
}


void __fastcall ITEMSModeCheckEquipment(GAME *ptGame, UNIT *hUnit, BOOL fRecheck, BOOL fSend)
{
	ITEMSModeRecheckEquipment(ptGame, hUnit, fSend);
}

BOOL __fastcall ITEMSModeEquipCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult)
{
	UNIT *hItem;
	int nPlace;
	void *hInventory;
	UNIT *hOther;
	BOOL fSwitch;
	int nPage;


	fSwitch = FALSE;
	if (bLoc == BODYLOC_RARM_SWITCH || bLoc == BODYLOC_LARM_SWITCH)
		fSwitch = TRUE;
#line 2781
	D2ASSERT(ptGame);
#line 2782
	D2ASSERT(hUnit);
	if (pnResult)
		*pnResult = 0;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		if (pnResult)
			*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_CURSOR)
	{
		if (pnResult)
			*pnResult = 1;
		return FALSE;
	}
	nPlace = INVENTORYTestBodyLocPlace(hUnit, bLoc, hItem, fNoFitTest);
	if (nPlace != 1)
	{
		if (pnResult)
			*pnResult = 0;
		return FALSE;
	}
	if (!fNoFitTest && !ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		if (pnResult)
			*pnResult = 1;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	if (!fSwitch)
	{
		hOther = INVENTORYFindEquippedMatch(hInventory);
		if (hOther)
			UnitSetPlayerWeaponId(hUnit, hOther);
	}
	if (INVENTORYSetLocSlot(hInventory, hItem, bLoc))
	{
		nPage = 3;
		if (fSwitch)
			nPage = 4;
		if (INVENTORYAddItem(hInventory, hItem, nPage))
		{
			ITEMSSetCategory(hItem, bLoc);
			if (!fSwitch)
			{
				INVENTORYOfferAddDelta(hInventory, hItem);
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			}
			INVENTORYSetCursorItem(hInventory, 0);
			UnitClearFlag0(hItem, 2);
			UnitSetMode(hItem, ITEMMODE_EQUIPPED);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetCmdFlags(hItem, 8, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
#line 2877
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			(void)INVENTORYAddDeltaNode(hInventory, hItem);
			UnitSetChanged(hUnit, 1);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
			return TRUE;
		}
		if (pnResult)
			*pnResult = 1;
		return FALSE;
	}
	return TRUE;
}


void __fastcall ITEMSModeRemoveSetBonus(UNIT *hUnit, UNIT *hItem, BOOL fForce)
{
}


static BOOL ITEMSModeSkillUsable(UNIT *hUnit, void *hSkill)
{
	switch (SkillsTestUsable(hUnit, hSkill))
	{
	case 2:
	case 7:
		return FALSE;
	}
	return TRUE;
}


static __inline BOOL ITEMSModeIsThrownOnly(UNIT *hWeapon)
{
	return hWeapon && ITEMSIsA(hWeapon, ITEMTYPE_THROWNWEAPON) && !ITEMSIsA(hWeapon, ITEMTYPE_MELEE);
}


static __inline BOOL ITEMSModeSkillThrows(UNIT *hUnit, void *hSkill)
{
	SKILLSTXT *ptSkill;

	if (hSkill == NULL)
		return FALSE;
	ptSkill = SkillsGetNodeTypeRecord(hSkill);
	if (ptSkill == NULL || ptSkill->itypea[0] <= 0)
		return FALSE;
	if (!ITEMSTypeIsA(ptSkill->itypea[0], 48) || ptSkill->range != 2)
		return FALSE;
	return ITEMSModeSkillUsable(hUnit, hSkill);
}


static __inline void ITEMSModeRestoreHandSkill(UNIT *hUnit, void *hSkillCurr, BOOL fLeft)
{
	DWORD dwSkill;
	int nItemId;
	void *hSkill;

	if (hSkillCurr == NULL)
		return;
	if (fLeft)
		UnitGetPlayerLeftSkill(hUnit, &dwSkill, &nItemId);
	else
		UnitGetPlayerRightSkill(hUnit, &dwSkill, &nItemId);
	hSkill = SkillsFindByKey(hUnit, dwSkill, nItemId);
	if (hSkill && hSkill != hSkillCurr && ITEMSModeSkillUsable(hUnit, hSkill))
		SkillsSetCurrent(hUnit, fLeft, dwSkill, nItemId);
}


void __fastcall ITEMSModeUpdateWeaponSkills(UNIT *hUnit)
{
	void *hInventory;
	UNIT *hWeapon;
	UNIT *hOther;
	UNIT *hRightHand;
	UNIT *hLeftHand;
	void *hSkill;
	BOOL fThrown;

	if (UnitGetType(hUnit) != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	hWeapon = INVENTORYFindEquippedMatch(hInventory);
	hRightHand = INVENTORYGetLocSlot(hInventory, BODYLOC_RARM);
	hOther = hRightHand;
	hLeftHand = INVENTORYGetLocSlot(hInventory, BODYLOC_LARM);
	if (hWeapon == hRightHand)
		hOther = hLeftHand;
	if (hOther && !ITEMSIsA(hOther, ITEMTYPE_WEAPON))
		hOther = NULL;
	if (hWeapon == NULL)
		return;
	fThrown = ITEMSModeIsThrownOnly(hWeapon);
	hSkill = UnitGetLeftSkill(hUnit);
	if (fThrown && !ITEMSModeSkillThrows(hUnit, hSkill))
	{
		UnitSyncPlayerLeftSkill(hUnit);
		SkillsSetCurrent(hUnit, TRUE, SKILL_THROW, -1);
		hSkill = UnitGetLeftSkill(hUnit);
	}
	if (!ITEMSModeSkillUsable(hUnit, hSkill))
		ITEMSModeRestoreHandSkill(hUnit, hSkill, TRUE);
	fThrown = ITEMSModeIsThrownOnly(hOther);
	hSkill = UnitGetRightSkill(hUnit);
	if (fThrown && !ITEMSModeSkillThrows(hUnit, hSkill))
	{
		UnitSyncPlayerRightSkill(hUnit);
		SkillsSetCurrent(hUnit, FALSE, SKILL_LEFT_HAND_THROW, -1);
		hSkill = UnitGetRightSkill(hUnit);
	}
	if (!ITEMSModeSkillUsable(hUnit, hSkill))
		ITEMSModeRestoreHandSkill(hUnit, hSkill, FALSE);
}

BOOL __fastcall ITEMSModeSwapHands(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult)
{
	UNIT *hItem;
	BYTE bOther;
	void *hInventory;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hWeapon;
	DWORD dwLocIndex;

#line 2922
	D2ASSERT(ptGame);
#line 2923
	D2ASSERT(hUnit);
	*pnResult = 0;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_CURSOR)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (bLoc != BODYLOC_LARM && bLoc != BODYLOC_RARM)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (bLoc == BODYLOC_LARM)
		bOther = 4;
	else
		bOther = 5;
	hInventory = hUnit->ptInventory;
	hOpposite = INVENTORYGetLocSlot(hInventory, bOther);
	if (hOpposite == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	INVENTORYGetEquipField(hUnit, hInventory, &hOpposite, bOther);
	if (hOpposite == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	dwLocIndex = bLoc;
	if (INVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, fNoFitTest) != 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hOpposite, hUnit, FALSE, TRUE);
	if (!fNoFitTest && !ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hOpposite, hUnit, FALSE);
		SUnitSetEvent(hUnit, 20, NULL);
		return FALSE;
	}
	hWeapon = INVENTORYFindEquippedMatch(hInventory);
	if (hWeapon)
		UnitSetPlayerWeaponId(hUnit, hWeapon);
	ITEMSTestSetComplete(hUnit, hOpposite);
	INVENTORYOfferRemoveDelta(hInventory, hOpposite);
	hRemove = INVENTORYRemoveItem(hInventory, hOpposite);
#line 2999
	D2ASSERT(hRemove);
#line 3000
	D2ASSERT(hOpposite == hRemove);
	INVENTORYClearLocSlot(hInventory, bOther);
	if (ITEMSGetType(hRemove) == ITEMTYPE_BELT)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, NULL);
	INVENTORYSetCursorItem(hInventory, hOpposite);
	UnitClearFlag0(hOpposite, 2);
	UnitSetMode(hOpposite, 4);
	if (INVENTORYSetLocSlot(hInventory, hItem, bLoc))
	{
		if (INVENTORYAddItem(hInventory, hItem, 3))
		{
			ITEMSSetCategory(hItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			UnitClearFlag0(hItem, 2);
			UnitSetMode(hItem, ITEMMODE_EQUIPPED);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetCmdFlags(hItem, 65536, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
#line 3029
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			(void)INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
	}
	UnitSetChanged(hUnit, 1);
	return TRUE;
}

void __fastcall ITEMSModeDropBeltOverflow(GAME *ptGame, UNIT *hUnit, UNIT *hBelt)
{
	void *hInventory;
	int i;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD dwFlags;
	GAMEROOM *hRoom;
	COLPOINT tTo;
	COLPOINT tFrom;
	BELTSTXT tBelt;

	hInventory = hUnit->ptInventory;
#line 3067
	D2ASSERT(hInventory);
	if (hBelt)
		BeltTblsGetBelt(UnitGetItemCodeValue(hBelt), 0, &tBelt);
	else
		BeltTblsGetBelt(2, 0, &tBelt);
	for (i = 0; i < 16; i++)
	{
		hItem = INVENTORYGetBeltSlot(hInventory, i);
		if (i < tBelt.numboxes || hItem == NULL)
			continue;
		dwFlags = 0;
		ITEMSSetOrClearFlags(&dwFlags, 32, 1);
#line 3086
		SCmdSendItemFromBelt(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit, hItem, dwFlags);
		hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 3089
		D2ASSERT(hRemove);
#line 3090
		D2ASSERT(hItem == hRemove);
		INVENTORYClearBeltSlot(hInventory, UnitReadX(hItem));
		UnitSetMode(hRemove, ITEMMODE_CURSOR);
		ITEMSModeRemoveItemSkill(hUnit, hItem);
		ITEMSDataSetPage(hItem, 0);
#line 3096
		if (ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hItem), 0, 0, TRUE, TRUE, NULL))
			continue;
		UnitGetPosition(hUnit, &tFrom);
		hRoom = ITEMSFindDropSpot(UnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
		if (hRoom == NULL)
			continue;
		ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
		ITEMSPlaceInRoom(ptGame, hUnit, hItem, hRoom, tTo.nX, tTo.nY);
	}
}

BOOL __fastcall ITEMSModeUnequipToCursor(GAME *ptGame, UNIT *hUnit, BYTE bLoc, BOOL fFlag20, int *pnResult)
{
	void *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	int nPlace;

#line 3123
	D2ASSERT(ptGame);
#line 3124
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 3129
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	hItem = INVENTORYGetLocSlot(hInventory, bLoc);
	if (hItem == NULL)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	nPlace = INVENTORYTestBodyLocPlace(hUnit, bLoc, 0, 0);
	if (nPlace != 3 && nPlace != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	INVENTORYGetEquipField(hUnit, hInventory, &hItem, bLoc);
	if (hItem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSTestSetComplete(hUnit, hItem);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 3173
	D2ASSERT(hRemove);
#line 3174
	D2ASSERT(hItem == hRemove);
	INVENTORYClearLocSlot(hInventory, bLoc);
	if (ITEMSGetType(hRemove) == ITEMTYPE_BELT)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, NULL);
	if (fFlag20)
		ITEMSDataSetFlags(hItem, 32, 1);
	else
		INVENTORYSetCursorItem(hInventory, hItem);
	ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
	UnitClearFlag0(hItem, 2);
	UnitSetMode(hItem, ITEMMODE_CURSOR);
	ITEMSDataSetCmdFlags(hItem, 16, 1);
	if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
		ITEMSDataSetFlags(hItem, 1, 1);
#line 3197
	if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hItem, 16384, 0);
	(void)INVENTORYAddDeltaNode(hInventory, hItem);
	UnitSetChanged(hUnit, 1);
	ITEMSModeUpdateWeaponSkills(hUnit);
	ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
	return TRUE;
}

BOOL __fastcall ITEMSModeSwapBodyItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult)
{
	UNIT *hItem;
	BYTE dwLocIndex;
	void *hInventory;
	UNIT *hWeapon;
	UNIT *hBodyItem;
	UNIT *hRemove;

#line 3222
	D2ASSERT(ptGame);
#line 3223
	D2ASSERT(hUnit);
	if (bLoc >= 11)
		return FALSE;
	*pnResult = 0;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_CURSOR)
	{
		*pnResult = 0;
		return FALSE;
	}
	dwLocIndex = bLoc;
	if (INVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, fNoFitTest) != 5)
	{
		*pnResult = 0;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	hWeapon = INVENTORYFindEquippedMatch(hInventory);
	if (hWeapon)
		UnitSetPlayerWeaponId(hUnit, hWeapon);
	hBodyItem = INVENTORYGetLocSlot(hInventory, dwLocIndex);
	INVENTORYGetEquipField(hUnit, hInventory, &hBodyItem, dwLocIndex);
	if (UnitGetMode(hBodyItem) != 1)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hBodyItem, hUnit, FALSE, TRUE);
	if (!fNoFitTest && !ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hBodyItem, hUnit, FALSE);
		SUnitSetEvent(hUnit, 20, NULL);
		return FALSE;
	}
	if (ITEMSGetType(hItem) == ITEMTYPE_BELT)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, hItem);
	ITEMSTestSetComplete(hUnit, hBodyItem);
	INVENTORYOfferRemoveDelta(hInventory, hBodyItem);
	hRemove = INVENTORYRemoveItem(hInventory, hBodyItem);
#line 3293
	D2ASSERT(hRemove);
#line 3294
	D2ASSERT(hBodyItem == hRemove);
	INVENTORYClearLocSlot(hInventory, dwLocIndex);
	INVENTORYSetCursorItem(hInventory, hBodyItem);
	UnitClearFlag0(hBodyItem, 2);
	UnitSetMode(hBodyItem, 4);
	ITEMSDataSetFlags(hBodyItem, 128, 1);
	ITEMSDataSetCmdFlags(hBodyItem, 32, 1);
	ITEMSDataSetFlags(hBodyItem, 1, 1);
#line 3302
	if (ITEMSDataTestFlagsDebug(hBodyItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hBodyItem, 16384, 0);
	(void)INVENTORYAddDeltaNode(hInventory, hBodyItem);
	if (INVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (INVENTORYAddItem(hInventory, hItem, 3))
		{
			ITEMSSetCategory(hItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			UnitClearFlag0(hItem, 2);
			UnitSetMode(hItem, ITEMMODE_EQUIPPED);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetFlags(hItem, 64, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
			ITEMSDataSetCmdFlags(hItem, 32, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
#line 3329
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			(void)INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
			return TRUE;
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
	}
	else
	{
		*pnResult = 1;
		return FALSE;
	}
}

BOOL __fastcall ITEMSModeEquipTwoHands(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, int *pnResult)
{
	UNIT *hItem;
	DWORD dwLocIndex;
	DWORD dwRecord;
	void *hInventory;
	UNIT *hOpposite;
	DWORD dwOther;
	UNIT *hRemove;
	UNIT *hSelected;

#line 3367
	D2ASSERT(ptGame);
#line 3368
	D2ASSERT(hUnit);
	*pnResult = 0;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
		return FALSE;
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_CURSOR)
		return FALSE;
	dwLocIndex = bLoc;
	if (INVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, 0) != 7)
		return FALSE;
	if (!ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
		return FALSE;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	dwRecord = UnitGetInvRecordIndex(hUnit, 0, ptGame->fExpansion);
	hInventory = hUnit->ptInventory;
	if (bLoc == BODYLOC_LARM)
	{
		hOpposite = INVENTORYGetLocSlot(hInventory, BODYLOC_RARM);
		dwOther = 4;
	}
	else
	{
		hOpposite = INVENTORYGetLocSlot(hInventory, BODYLOC_LARM);
		dwOther = 5;
	}
	if (!INVENTORYTestSlotFits(hInventory, hItem, dwOther, dwRecord))
	{
		*pnResult = 1;
		return FALSE;
	}
#line 3426
	D2ASSERT(hOpposite);
	if (UnitGetMode(hOpposite) != 1)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSTestSetComplete(hUnit, hOpposite);
	INVENTORYOfferRemoveDelta(hInventory, hOpposite);
	hRemove = INVENTORYRemoveItem(hInventory, hOpposite);
#line 3436
	D2ASSERT(hRemove);
#line 3437
	D2ASSERT(hOpposite == hRemove);
	INVENTORYClearLocSlot(hInventory, dwOther);
	ITEMSModeRemoveEffects(ptGame, hRemove, hUnit, FALSE, TRUE);
#line 3445
	if (INVENTORYPlaceItem(hInventory, hRemove, dwRecord, 0, 0, D2_THIS_FILE, __LINE__))
	{
		if (INVENTORYAddItem(hInventory, hRemove, 1))
		{
			ITEMSDataSetPage(hRemove, 0);
			UnitClearFlag0(hRemove, 2);
			INVENTORYSetCursorItem(hInventory, 0);
			UnitSetMode(hRemove, ITEMMODE_STORED);
			if (ITEMSModeHasContents(hRemove, D2_THIS_FILE, __LINE__))
				ITEMSDataSetFlags(hRemove, 1, 1);
#line 3455
			if (ITEMSDataTestFlagsDebug(hRemove, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hRemove, 16384, 0);
			ITEMSDataSetCmdFlags(hRemove, 16384, 1);
			ITEMSDataSetFlags(hRemove, 1, 1);
			(void)INVENTORYAddDeltaNode(hInventory, hRemove);
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
	}
	hSelected = INVENTORYGetLocSlot(hInventory, dwLocIndex);
#line 3470
	D2ASSERT(hSelected);
	if (UnitGetMode(hSelected) != 1)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hSelected, hUnit, FALSE, TRUE);
	if (!ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hSelected, hUnit, FALSE);
		INVENTORYSetCursorItem(hInventory, hItem);
		UnitSetMode(hItem, ITEMMODE_CURSOR);
		ITEMSDataSetCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM, 1);
		(void)INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
		UnitSetChanged(hUnit, 1);
		SUnitSetEvent(hUnit, 20, NULL);
		UnitSetChanged(hUnit, 1);
		return FALSE;
	}
	ITEMSTestSetComplete(hUnit, hSelected);
	INVENTORYOfferRemoveDelta(hInventory, hSelected);
	hRemove = INVENTORYRemoveItem(hInventory, hSelected);
#line 3493
	D2ASSERT(hRemove);
#line 3494
	D2ASSERT(hSelected == hRemove);
	INVENTORYClearLocSlot(hInventory, dwLocIndex);
	INVENTORYSetCursorItem(hInventory, hSelected);
	UnitClearFlag0(hSelected, 2);
	UnitSetMode(hSelected, 4);
	ITEMSDataSetCmdFlags(hSelected, 16, 1);
	ITEMSDataSetFlags(hSelected, 1, 1);
#line 3501
	if (ITEMSDataTestFlagsDebug(hSelected, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hSelected, 16384, 0);
	(void)INVENTORYAddDeltaNode(hInventory, hSelected);
	if (INVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (INVENTORYAddItem(hInventory, hItem, 3))
		{
			ITEMSSetCategory(hItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			UnitClearFlag0(hItem, 2);
			UnitSetMode(hItem, ITEMMODE_EQUIPPED);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetFlags(hItem, 8, 1);
			ITEMSDataSetCmdFlags(hItem, 8, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
			if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
				ITEMSDataSetFlags(hItem, 1, 1);
#line 3527
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			(void)INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
			return TRUE;
		}
		*pnResult = 1;
		return FALSE;
	}
	*pnResult = 1;
	return FALSE;
}

static BYTE sgfCubeClassFound;
static int sgnCubeClass;



struct ITEMSWITCHSLOT
{
	int nLoc;
	UNIT *hItem;
	int nNewLoc;
	int nPage;
};

BOOL __fastcall ITEMSModeSwitchWeapons(GAME *ptGame, UNIT *hUnit, int *pnResult)
{
	ITEMSWITCHSLOT atSlot[4] = { { 4, NULL, 11, 4 }, { 5, NULL, 12, 4 }, { 11, NULL, 4, 3 }, { 12, NULL, 5, 3 } };
	void *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	void *hSkill;
	void *hLeftSkill;
	void *hRightSkill;
	CLIENT *hClient;
	DWORD dwLeftSkill;
	int nLeftItemId;
	DWORD dwRightSkill;
	int nRightItemId;
	int nSkill;
	int nItemId;
	int i;

#line 3597
	D2ASSERT(ptGame);
#line 3598
	D2ASSERT(hUnit);
	*pnResult = 0;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hInventory = hUnit->ptInventory;
	UnitTakePlayerSwapLeftSkill(hUnit, &dwLeftSkill, &nLeftItemId);
	UnitTakePlayerSwapRightSkill(hUnit, &dwRightSkill, &nRightItemId);
	UnitSyncPlayerSwapRightSkill(hUnit);
	UnitSyncPlayerSwapLeftSkill(hUnit);
	for (i = 0; i < 4; i++)
	{
		atSlot[i].hItem = INVENTORYGetLocSlot(hInventory, atSlot[i].nLoc);
		if (atSlot[i].hItem)
		{
			INVENTORYGetEquipField(hUnit, hInventory, &atSlot[i].hItem, atSlot[i].nLoc);
			if (!atSlot[i].hItem || atSlot[i].hItem->dwMode != 1)
			{
				*pnResult = 1;
				return FALSE;
			}
		}
	}
	if (atSlot[0].hItem)
		ITEMSModeRemoveEffects(ptGame, atSlot[0].hItem, hUnit, FALSE, TRUE);
	if (atSlot[1].hItem)
		ITEMSModeRemoveEffects(ptGame, atSlot[1].hItem, hUnit, FALSE, TRUE);
	for (i = 0; i < 4; i++)
	{
		if (!atSlot[i].hItem)
			continue;
		if (i < 2)
			INVENTORYOfferRemoveDelta(hInventory, atSlot[i].hItem);
		hRemove = INVENTORYRemoveItem(hInventory, atSlot[i].hItem);
		if (hRemove == NULL || hRemove != atSlot[i].hItem)
		{
			*pnResult = 1;
			return FALSE;
		}
		INVENTORYClearLocSlot(hInventory, atSlot[i].nLoc);
		ITEMSDataSetPage(hRemove, 255);
		ITEMSDataSetCmdFlags(hRemove, 2097152, 1);
		ITEMSDataSetFlags(hRemove, 1, 1);
#line 3658
		if (ITEMSDataTestFlagsDebug(hRemove, 16384, __LINE__, D2_THIS_FILE))
			ITEMSDataSetFlags(hRemove, 16384, 0);
		(void)INVENTORYAddDeltaNode(hInventory, hRemove);
	}
	for (i = 0; i < 4; i++)
	{
		hItem = atSlot[i].hItem;
		if (hItem == NULL)
			continue;
		if (!INVENTORYSetLocSlot(hInventory, hItem, atSlot[i].nNewLoc))
		{
			*pnResult = 1;
			return FALSE;
		}
		if (!INVENTORYAddItem(hInventory, hItem, atSlot[i].nPage))
		{
			*pnResult = 1;
			return FALSE;
		}
		ITEMSSetCategory(hItem, atSlot[i].nNewLoc);
		if (atSlot[i].nNewLoc == 4 || atSlot[i].nNewLoc == 5)
		{
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSDataSetFlags(hItem, 64, 1);
		}
		else
			ITEMSDataSetFlags(hItem, 128, 1);
		UnitClearFlag0(hItem, 2);
		UnitSetMode(hItem, ITEMMODE_EQUIPPED);
		ITEMSDataSetFlags(hItem, 1, 1);
		ITEMSDataSetCmdFlags(hItem, 2097152, 1);
		ITEMSDataSetFlags(hItem, 1, 1);
		if (i < 2)
			ITEMSModeUpdateWeaponSkills(hUnit);
	}
	ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
	hLeftSkill = SkillsFindByKey(hUnit, dwLeftSkill, nLeftItemId);
	hRightSkill = SkillsFindByKey(hUnit, dwRightSkill, nRightItemId);
#line 3714
	hClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
#line 3715
	D2ASSERT(hClient);
	ClientsSetWeaponSwitch(hClient, !ClientsGetWeaponSwitch(hClient));
#line 3719
	SCmdSendWeaponSwitch(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__));
	if (hLeftSkill && ITEMSModeSkillUsable(hUnit, hLeftSkill))
	{
		SkillsSetCurrent(hUnit, TRUE, dwLeftSkill, nLeftItemId);
		SUnitMsgCurrentSkill(hUnit, TRUE, dwLeftSkill, nLeftItemId);
	}
	else
	{
		hSkill = UnitGetLeftSkill(hUnit);
		if (hSkill)
		{
#line 3729
			nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
			nItemId = SkillsGetNodeItemId(hSkill);
		}
		else
		{
			nSkill = 0;
			nItemId = -1;
		}
		SUnitMsgCurrentSkill(hUnit, TRUE, nSkill, nItemId);
	}
	if (hRightSkill && ITEMSModeSkillUsable(hUnit, hRightSkill))
	{
		SkillsSetCurrent(hUnit, FALSE, dwRightSkill, nRightItemId);
		SUnitMsgCurrentSkill(hUnit, FALSE, dwRightSkill, nRightItemId);
	}
	else
	{
		hSkill = UnitGetRightSkill(hUnit);
		if (hSkill)
		{
#line 3743
			nSkill = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
			nItemId = SkillsGetNodeItemId(hSkill);
		}
		else
		{
			nSkill = 0;
			nItemId = -1;
		}
		SUnitMsgCurrentSkill(hUnit, FALSE, nSkill, nItemId);
	}
	return TRUE;
}

BOOL __fastcall ITEMSModeSwapGridItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwGridItemId, int nX, int nY, int *pnResult)
{
	UNIT *hItem;
	UNIT *hGridItem;
	UNIT *hRemove;
	BYTE bPage;
	void *hInventory;


#line 3759
	D2ASSERT(ptGame);
#line 3760
	D2ASSERT(hUnit);
	*pnResult = 0;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (UnitGetType(hItem) != UNIT_ITEM || UnitGetMode(hItem) != ITEMMODE_CURSOR)
		return FALSE;
	hGridItem = SUnitFind(ptGame, UNIT_ITEM, dwGridItemId);
	if (UnitGetType(hGridItem) != UNIT_ITEM)
		return FALSE;
	bPage = ITEMSDataGetPage(hGridItem);
	if (bPage == 3)
	{
		if (!sgfCubeClassFound)
		{
			if (!ItemTblsFindItemByCode(544763746, &sgnCubeClass))
				return FALSE;
			sgfCubeClassFound = TRUE;
		}
		if (UnitGetClass(hItem) == sgnCubeClass)
			return FALSE;
	}
	else if (bPage == 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetMode(hGridItem) != 0)
		return FALSE;
	hInventory = hUnit->ptInventory;
	hRemove = INVENTORYRemoveItem(hInventory, hGridItem);
#line 3841
	D2ASSERT(hRemove);
#line 3842
	D2ASSERT(hGridItem == hRemove);
	ITEMSModeRemoveEffects(ptGame, hGridItem, hUnit, FALSE, TRUE);

#line 3844
	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitReadX(hGridItem), UnitReadY(hGridItem), UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion), 0, bPage);
	ITEMSDataSetPage(hGridItem, 255);
	INVENTORYSetCursorItem(hInventory, hGridItem);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hGridItem, FALSE);
	ITEMSDataSetSwapPage(hGridItem, bPage);
	UnitClearFlag0(hGridItem, 2);
	UnitSetMode(hGridItem, 4);
	ITEMSDataSetCmdFlags(hGridItem, 262144, 1);
	if (ITEMSModeHasContents(hGridItem, D2_THIS_FILE, __LINE__))
		ITEMSDataSetFlags(hGridItem, 1, 1);
#line 3857
	if (ITEMSDataTestFlagsDebug(hGridItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hGridItem, 16384, 0);
	(void)INVENTORYAddDeltaNode(hInventory, hGridItem);
	if (INVENTORYPlaceItemAt(hInventory, hItem, nX, nY, UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion), 0, bPage))
	{
		ITEMSDataSetSwapPage(hItem, 0);
		ITEMSDataSetPage(hItem, bPage);
		UnitSetX(hItem, nX);
		UnitSetY(hItem, nY);
		if (INVENTORYAddItem(hInventory, hItem, 1))
		{
			UnitClearFlag0(hItem, 2);
			if (UnitGetType(hUnit) == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			if (ITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			UnitSetMode(hItem, ITEMMODE_STORED);
			if (ITEMSModeHasContents(hItem, D2_THIS_FILE, __LINE__))
				ITEMSDataSetFlags(hItem, 1, 1);
#line 3898
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			ITEMSDataSetCmdFlags(hItem, 262144, 1);
			(void)INVENTORYAddDeltaNode(hInventory, hItem);
			if (bPage == 2)
				PlrTradeAddItem(ptGame, hUnit, hItem);
			UnitSetChanged(hUnit, 1);
			if (ITEMSTestCharmActive(hGridItem, hUnit))
				ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
			return TRUE;
		}
		*pnResult = 1;
		return FALSE;
	}
	*pnResult = 1;
	return FALSE;
}

void __fastcall ITEMSModeRemoveGridItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fSend)
{
	void *hInventory;
	UNIT *hRemove;
	BYTE bPage;
	DWORD dwRecord;

#line 3934
	D2ASSERT(ptGame);
#line 3935
	D2ASSERT(hUnit);
	UnitClearFlag0(hItem, 2);
	hInventory = hUnit->ptInventory;
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 3941
	D2ASSERT(hRemove);
#line 3942
	D2ASSERT(hItem == hRemove);
	bPage = ITEMSDataGetPage(hItem);
	dwRecord = UnitGetInvRecordIndex(hUnit, bPage, ptGame->fExpansion);

#line 3946
	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitReadX(hItem), UnitReadY(hItem), dwRecord, 0, bPage);
	ITEMSDataSetPage(hItem, 255);
	if (fSend)
#line 3949
		SUnitMsgSendRemove(hItem, SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__));
	ITEMSFree(ptGame, hItem);
}

void __fastcall ITEMSModeUseUpBeltItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	CLIENT *ptClient;
	DWORD dwFlags;

#line 3971
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendItemFromBelt(ptClient, hUnit, hItem, dwFlags);
	ITEMSModeFreeBeltItem(ptGame, hUnit, hItem);
}

static int __fastcall ITEMSModeGetTomeSkill(UNIT *hItem)
{
	BOOKSTXT *pSuffix;
	int nSkill;

	nSkill = -1;
	if (ITEMSIsA(hItem, ITEMTYPE_TOME))
	{
		pSuffix = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 3987
		D2ASSERT(pSuffix);
		nSkill = pSuffix->bookskill;
	}
	else if (ITEMSIsA(hItem, ITEMTYPE_SCROLL))
	{
		pSuffix = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 3994
		D2ASSERT(pSuffix);
		nSkill = pSuffix->scrollskill;
	}
	return nSkill;
}


#define ITEMSModeIsEmptyTome(hItem) \
	(ITEMSGetType(hItem) == ITEMTYPE_TOME && StatsUnitGetValue(hItem, STATS_QUANTITY, 0) <= 0)


#define ITEMSModeSendUseFailed(hUnit, hTarget) \
	SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)UnitGetType(hTarget), UnitGetId(hTarget))


static __inline void ITEMSModeUseItemRemove(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	CLIENT *ptClient;
	DWORD dwFlags;

#line 3959
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
	ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
}

static void __fastcall ITEMSModeUseBookCharge(UNIT *hUnit, int nSkill)
{
	void *hSkill;
	int nCount;
	void *hRightSkill;
	hSkill = SkillsFindByKey(hUnit, nSkill, -1);
	if (hSkill)
	{
	nCount = SkillsGetNodeCount(hSkill);
	nCount--;
	if (nCount <= 0)
	{
		hRightSkill = UnitGetRightSkill(hUnit);
		if (hRightSkill == hSkill)
			SkillsSetCurrent(hUnit, FALSE, SKILL_ATTACK, -1);
		nCount = 0;
	}
	SkillsSetNodeCount(hSkill, nCount);
#line 4017
	SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), (WORD)nSkill, (BYTE)nCount); }
	else
#line 4019
		D2ASSERT(0);
}

BOOL __fastcall ITEMSModeUseItemOnItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwTargetId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hTarget;
	DWORD dwTargetMode;
	int nQuantity;
	int nSkill;
	void *hInventory;

#line 4030
	D2ASSERT(ptGame);
#line 4031
	D2ASSERT(hUnit);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	hTarget = SUnitFind(ptGame, UNIT_ITEM, dwTargetId);
	*pnResult = 0;
	if (hTarget == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem == NULL || hItem == hTarget)
	{
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (hTarget->eType != UNIT_ITEM)
		return FALSE;
	if (UnitGetType(hItem) != UnitGetType(hTarget))
	{
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	dwTargetMode = UnitGetMode(hTarget);
	if (UnitGetMode(hItem) != ITEMMODE_STORED && UnitGetMode(hItem) != ITEMMODE_EQUIPPED)
	{
		if (dwTargetMode == ITEMMODE_BELT)
		{
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
			ITEMSModeUseUpBeltItem(ptGame, hUnit, hTarget);
		}
		else if (dwTargetMode == 0)
		{
			if (ITEMSGetType(hTarget) == ITEMTYPE_TOME)
			{
				nQuantity = StatsUnitGetValue(hTarget, STATS_QUANTITY, 0) - 1;
				if (nQuantity < 0)
					nQuantity = 0;
#line 4089
				StatsUnitSetValue(hTarget, STATS_QUANTITY, nQuantity, 0);
				SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STATS_QUANTITY, nQuantity, 0);
			}
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
		return FALSE;
	}
	if (ITEMSModeIsEmptyTome(hTarget))
	{
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
#line 4101
		ITEMSModeSendUseFailed(hUnit, hTarget);
		return FALSE;
	}
	if (SkillsItemUseSpell(ptGame, hUnit, hTarget, hItem, 0, 0))
	{
		if (dwTargetMode == ITEMMODE_BELT)
		{
			nSkill = ITEMSModeGetTomeSkill(hTarget);
			if (nSkill != -1)
			{
				ITEMSModeUseBookCharge(hUnit, nSkill);
				ITEMSModeUseUpBeltItem(ptGame, hUnit, hTarget);
			}
			else
#line 4115
				ITEMSModeSendUseFailed(hUnit, hTarget);
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		}
		else if (dwTargetMode == 0)
		{
			BOOL fUsedUp;

			fUsedUp = TRUE;
			if (ITEMSGetType(hTarget) == ITEMTYPE_TOME)
			{
				nSkill = ITEMSModeGetTomeSkill(hTarget);
				if (nSkill != -1 && StatsUnitGetValue(hTarget, STATS_QUANTITY, 0) > 0)
				{
					StatsUnitAddValue(hTarget, STATS_QUANTITY, -1, 0);
#line 4125
					SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STATS_QUANTITY, StatsUnitGetValue(hTarget, STATS_QUANTITY, 0), 0);
					ITEMSModeUseBookCharge(hUnit, nSkill);
					fUsedUp = FALSE;
				}
			}
			else
			{
				nSkill = ITEMSModeGetTomeSkill(hTarget);
				if (nSkill != -1)
					ITEMSModeUseBookCharge(hUnit, nSkill);
			}
			if (fUsedUp)
				ITEMSModeUseItemRemove(ptGame, hUnit, hTarget);
			else
#line 4139
				ITEMSModeSendUseFailed(hUnit, hTarget);
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
	}
	return TRUE;
}


#define ITEMSModeSpendSkillCharge(hUnit, nSkill) \
	{ \
		void *hSkill; \
		int nCount; \
		hSkill = SkillsFindByKey(hUnit, nSkill, -1); \
		if (hSkill) \
		{ \
			nCount = SkillsGetNodeCount(hSkill) - 1; \
			if (nCount <= 0) \
			{ \
				if (UnitGetRightSkill(hUnit) == hSkill) \
					SkillsSetCurrent(hUnit, FALSE, SKILL_ATTACK, -1); \
				nCount = 0; \
			} \
			SkillsSetNodeCount(hSkill, nCount); \
			SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), (WORD)nSkill, (BYTE)nCount); \
		} \
	}



BOOL __fastcall ITEMSModeUseItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwX, DWORD dwY, int *pnResult)
{
	void *pInventory;
	UNIT *hItem;
	int nSkill;
	ITEMSTXT *ptItemStats;
	void *ptQuest;

#line 4155
	D2ASSERT(ptGame);
#line 4156
	D2ASSERT(hUnit);
	*pnResult = 0;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	pInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(pInventory))
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_STORED || !ITEMSGetTypeUseable(hItem))
	{
		*pnResult = 1;
		return FALSE;
	}
	if (ITEMSModeIsEmptyTome(hItem))
		return FALSE;
	if (PlrTradeIsTrading(ptGame, hUnit))
		return FALSE;
	if (SkillsItemUseSpell(ptGame, hUnit, hItem, hItem, dwX, dwY))
	{
		if (ITEMSGetType(hItem) == ITEMTYPE_TOME)
		{
			nSkill = ITEMSModeGetTomeSkill(hItem);
			if (nSkill != -1 && StatsUnitGetValue(hItem, STATS_QUANTITY, 0) > 0)
			{
				StatsUnitAddValue(hItem, STATS_QUANTITY, -1, 0);
#line 4243
				SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_QUANTITY, StatsUnitGetValue(hItem, STATS_QUANTITY, 0), 0);
				SCmdSendUnitTypeId(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), 124, (BYTE)UnitGetType(hItem), UnitGetId(hItem));
				ITEMSModeUseBookCharge(hUnit, nSkill);
				return TRUE;
			}
		}
		else
		{
			nSkill = ITEMSModeGetTomeSkill(hItem);
			if (nSkill != -1)
#line 4263
				ITEMSModeSpendSkillCharge(hUnit, nSkill);
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		return TRUE;
	}
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	ptQuest = PlayerReadQuestRecord(ptGame, hUnit);
	if (ptItemStats->code == 544437089)
	{
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		if (StepTestGridBit(ptQuest, 9, 5))
		{
			QuestRecordClearBit(ptQuest, 9, 5);
			StatsUnitAddValue(hUnit, STATS_NEWSKILLS, 1, 0);
			QuestsSendFlag(hUnit, 8);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		else
			SUnitSetEvent(hUnit, 19, hUnit);
		return TRUE;
	}
	if (ptItemStats->code == 544897400)
	{
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		if (StepTestGridBit(ptQuest, 20, 5))
		{
			QuestRecordClearBit(ptQuest, 20, 5);
			StatsUnitAddValue(hUnit, STATS_MAXHP, 5120, 0);
			QuestsSendFlag(hUnit, 18);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		else
			SUnitSetEvent(hUnit, 19, hUnit);
		return TRUE;
	}
	if (ptItemStats->code == 540177012)
	{

		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		if (StepTestGridBit(ptQuest, 37, 8) && !StepTestGridBit(ptQuest, 37, 7))
		{
			QuestRecordSetBit(ptQuest, 37, 7);
			A5Q3AddResistBonus(ptGame, hUnit);
			QuestsSendFlag(hUnit, 33);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		else
			SUnitSetEvent(hUnit, 19, hUnit);
		return TRUE;
	}
	return FALSE;
}

static __inline BOOL ITEMSModeStackOnto(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget)
{
	void *hInventory;
	int nSrcValue;
	int nDstValue;
	int nMaxStack;
	int nQuantity;
	int nDurability;

	hInventory = hUnit->ptInventory;
	nSrcValue = StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
#line 4385
	D2ASSERT(nSrcValue >= 0);
	nDstValue = StatsUnitGetValue(hTarget, STATS_QUANTITY, 0);
#line 4387
	D2ASSERT(nDstValue >= 0);
	nMaxStack = ITEMSGetTypeMaxStack(hTarget);
#line 4389
	D2ASSERT(nMaxStack >= 0);
	if (nDstValue + nSrcValue > nMaxStack)
	{
		StatsUnitSetValue(hTarget, STATS_QUANTITY, nMaxStack, 0);
#line 4395
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STATS_QUANTITY, nMaxStack, 0);
		nQuantity = nDstValue - nMaxStack + nSrcValue;
#line 4398
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(hItem, STATS_QUANTITY, nQuantity, 0);
#line 4401
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_QUANTITY, nQuantity, 0);
		if (ITEMSGetType(hItem) == ITEMTYPE_TOME)
			if (ITEMSGetType(hTarget) == ITEMTYPE_TOME)
				ITEMSModeAddBookCharges(hUnit, hTarget, ITEMSGetTypeMaxStack(hTarget) - nDstValue);
		return TRUE;
	}
	nQuantity = nDstValue + nSrcValue;
	if (ITEMSTestTypeHasDurability(hItem))
	{

		nDurability = StatsUnitGetValue(hItem, STATS_DURABILITY, 0);
		if (nDurability < StatsUnitGetValue(hTarget, STATS_DURABILITY, 0))
		{
			StatsUnitSetValue(hTarget, STATS_DURABILITY, nDurability, 0);
#line 4422
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STATS_DURABILITY, nDurability, 0);
		}
	}
#line 4428
	D2ASSERT(nQuantity >= 0);
	StatsUnitSetValue(hTarget, STATS_QUANTITY, nQuantity, 0);
#line 4431
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTarget, 1, STATS_QUANTITY, nQuantity, 0);
	if (ITEMSGetType(hItem) == ITEMTYPE_TOME)
		if (ITEMSGetType(hTarget) == ITEMTYPE_TOME)
			ITEMSModeAddBookCharges(hUnit, hTarget, nSrcValue);
	INVENTORYSetCursorItem(hInventory, 0);
#line 4442
	SCmdSendCursorCleared(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hUnit);
	ITEMSFree(ptGame, hItem);
	return FALSE;
}

BOOL __fastcall ITEMSModeStackCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwTargetId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hTarget;

#line 4456
	D2ASSERT(ptGame);
#line 4457
	D2ASSERT(hUnit);
	*pnResult = 0;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	if (dwItemId == dwTargetId)
	{
		*pnResult = 1;
		return FALSE;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	hTarget = SUnitFind(ptGame, UNIT_ITEM, dwTargetId);
	if (hTarget == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hTarget) != UNIT_ITEM)
		return FALSE;
	if (ITEMSDataGetPage(hTarget) == 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (!ITEMSTestCanStack(hItem, hTarget))
		return FALSE;
	if (UnitGetClass(hItem) == UnitGetClass(hTarget))
	{
		if (ITEMSTestCanStack(hItem, hTarget) && ITEMSModeStackOnto(ptGame, hUnit, hItem, hTarget))
			ITEMSDataSetFlags(hTarget, 8, 1);
		ITEMSDataSetCmdFlags(hTarget, 256, 1);
		(void)INVENTORYAddDeltaNode(hUnit->ptInventory, hTarget);
		UnitSetChanged(hUnit, 1);
	}
	return TRUE;
}

BOOL __fastcall ITEMSModeNone(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwResult)
{
	return FALSE;
}

BOOL __fastcall ITEMSModePutInBelt(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwSlot, BOOL fAnywhere, int *pnResult)
{
	UNIT *hItem;
	void *hInventory;

#line 4561
	D2ASSERT(ptGame);
#line 4562
	D2ASSERT(hUnit);
	*pnResult = 0;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_CURSOR)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (!ITEMSGetTypeBelt(hItem))
		goto fail;
	hInventory = hUnit->ptInventory;
	if (fAnywhere)
	{
		if (!INVENTORYAddBeltItem(hInventory, hItem))
			goto fail;
	}
	else
	{
		BYTE bInvWidth;
		BYTE bInvHeight;
#line 4600
		ITEMSGetTypeInvWidthHeight(hItem, &bInvWidth, &bInvHeight, D2_THIS_FILE, __LINE__);
		if (!INVENTORYPlaceBeltItem(hInventory, hItem, dwSlot))
			goto fail;
		ITEMSDataSetPage(hItem, 255);
	}
	if (INVENTORYAddItem(hInventory, hItem, 2))
	{
		INVENTORYSetCursorItem(hInventory, 0);
		if (UnitGetType(hUnit) == UNIT_PLAYER)
			ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
		hItem->dwFlags0 &= ~2;
		if (ITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		UnitSetMode(hItem, ITEMMODE_BELT);
		ITEMSDataSetPage(hItem, 255);
		ITEMSDataSetCmdFlags(hItem, 1024, 1);
		UnitSetChanged(hUnit, 1);
		(void)INVENTORYAddDeltaNode(hInventory, hItem);
		return TRUE;
	}
	*pnResult = 1;
fail:
	return FALSE;
}

BOOL __fastcall ITEMSModeTakeFromBelt(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	void *hInventory;
	UNIT *hItem;
	DWORD nSlot;

#line 4639
	D2ASSERT(ptGame);
#line 4640
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 4645
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_BELT)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	nSlot = UnitReadX(hItem);
	INVENTORYRemoveItem(hInventory, hItem);
	INVENTORYClearBeltSlot(hInventory, nSlot);
	INVENTORYSetCursorItem(hInventory, hItem);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
	UnitClearFlag0(hItem, 2);
	ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
	UnitSetMode(hItem, ITEMMODE_CURSOR);
	ITEMSDataSetCmdFlags(hItem, 2048, 1);
	UnitSetChanged(hUnit, 1);
	(void)INVENTORYAddDeltaNode(hInventory, hItem);

	ITEMSModeBeltShiftDown(ptGame, hUnit, nSlot);
	return TRUE;
}

BOOL __fastcall ITEMSModeSwapBeltItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwBeltItemId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hBeltItem;
	UNIT *hRemove;
	void *hInventory;

#line 4704
	D2ASSERT(ptGame);
#line 4705
	D2ASSERT(hUnit);
	*pnResult = 0;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (UnitGetType(hItem) != UNIT_ITEM || UnitGetMode(hItem) != ITEMMODE_CURSOR || !ITEMSGetTypeBelt(hItem))
		return FALSE;
	hBeltItem = SUnitFind(ptGame, UNIT_ITEM, dwBeltItemId);
	if (UnitGetType(hBeltItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hBeltItem) != ITEMMODE_BELT)
	{
		*pnResult = 1;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	hRemove = INVENTORYRemoveItem(hInventory, hBeltItem);
#line 4750
	D2ASSERT(hRemove);
#line 4751
	D2ASSERT(hBeltItem == hRemove);
	INVENTORYClearBeltSlot(hInventory, UnitReadX(hBeltItem));
	INVENTORYSetCursorItem(hInventory, hBeltItem);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hBeltItem, FALSE);
	UnitClearFlag0(hBeltItem, 2);
	ITEMSModeRemoveEffects(ptGame, hBeltItem, hUnit, FALSE, TRUE);
	UnitSetMode(hBeltItem, ITEMMODE_CURSOR);
	ITEMSDataSetCmdFlags(hBeltItem, 4096, 1);
	(void)INVENTORYAddDeltaNode(hInventory, hBeltItem);
	if (INVENTORYPlaceBeltItem(hInventory, hItem, UnitReadX(hBeltItem)))
	{
		UnitSetX(hItem, UnitReadX(hBeltItem));
		UnitSetY(hItem, 0);
		if (INVENTORYAddItem(hInventory, hItem, 2))
		{
			if (UnitGetType(hUnit) == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			UnitClearFlag0(hItem, 2);
			if (ITEMSTestCharmActive(hItem, hUnit))
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			UnitSetMode(hItem, ITEMMODE_BELT);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetCmdFlags(hItem, 4096, 1);
			(void)INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
			return TRUE;
		}
#line 4778
		D2ASSERT(0);
	}
#line 4782
	D2ASSERT(0);
	return FALSE;
}

void __fastcall ITEMSModeFreeBeltItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	UNIT *hRemove;

	UnitClearFlag0(hItem, 2);
	hInventory = hUnit->ptInventory;
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 4799
	D2ASSERT(hRemove);
#line 4800
	D2ASSERT(hItem == hRemove);
	INVENTORYClearBeltSlot(hInventory, UnitReadX(hItem));
	ITEMSFree(ptGame, hItem);
}

void __fastcall ITEMSModeBeltShiftDown(GAME *ptGame, UNIT *hUnit, int dwSlot)
{
	void *hInventory;
	int nColumn;
	int nRow;
	int nIndex;
	int nToIndex;
	UNIT *hItem;


	hInventory = hUnit->ptInventory;
	nColumn = dwSlot & 3;
	dwSlot = 0;
	if (nColumn <= 0)
		nColumn = 0;
	else if (nColumn >= 3)
		nColumn = 3;
	nRow = 0;
	nIndex = nColumn;
	nToIndex = nColumn;
	while (nRow < 4)
	{
		hItem = INVENTORYGetBeltSlot(hInventory, nIndex);
		if (hItem)
		{
			if (dwSlot != nRow)
			{
				INVENTORYPlaceBeltItem(hInventory, hItem, nToIndex);
				ITEMSDataSetFlags(hItem, 1024, 1);
				ITEMSDataSetFlags(hItem, 1, 1);
#line 4841
				if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
					ITEMSDataSetFlags(hItem, 16384, 0);
				UnitSetChanged(hUnit, 1);
				(void)INVENTORYAddDeltaNode(hInventory, hItem);
				INVENTORYClearBeltSlot(hInventory, nIndex);
			}
			dwSlot++;
			nToIndex += 4;
		}
		nIndex += 4;
		nRow++;
	}
}

BOOL __fastcall ITEMSModeUseBeltItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwX, DWORD dwY, int *pnResult, BOOL fToMerc)
{
	void *pInventory;
	UNIT *hItem;
	UNIT *hTarget;
	UNIT *hPet;
	int nSkill;
	DWORD dwSlot;

#line 4859
	D2ASSERT(ptGame);
#line 4860
	D2ASSERT(hUnit);
	*pnResult = 0;
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	pInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(pInventory))
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_BELT || !ITEMSGetTypeUseable(hItem))
	{
		*pnResult = 1;
		return FALSE;
	}
	if (PlrTradeIsTrading(ptGame, hUnit))
		return FALSE;

	hTarget = hUnit;
	if (fToMerc && UnitGetType(hUnit) == UNIT_PLAYER && ptGame->fExpansion && (ITEMSIsA(hItem, ITEMTYPE_HEALINGPOTION) || ITEMSIsA(hItem, ITEMTYPE_THAWINGPOTION) || ITEMSIsA(hItem, ITEMTYPE_ANTIDOTEPOTION)))
	{
		hPet = PlayerPetsFind(ptGame, hUnit, 7, FALSE);
		if (hPet)
			hTarget = hPet;
	}
	if (!SkillsItemUseSpell(ptGame, hTarget, hItem, hItem, dwX, dwY))
		return FALSE;
	dwSlot = UnitReadX(hItem);
	nSkill = ITEMSModeGetTomeSkill(hItem);
	if (nSkill != -1)
#line 4928
		ITEMSModeSpendSkillCharge(hUnit, nSkill);
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	ITEMSModeUseUpBeltItem(ptGame, hUnit, hItem);
	ITEMSModeBeltShiftDown(ptGame, hUnit, dwSlot);
	return TRUE;
}

void __fastcall ITEMSModeMarkHandItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;

	hInventory = hUnit->ptInventory;
#line 4947
	if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE) || hInventory == NULL)
		return;
#line 4950
	D2ASSERT(!ITEMSDataTestCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM));
	ITEMSModeIdentifyItem(ptGame, hItem, hUnit);
	ITEMSDataSetFlags(hItem, 1, 1);
#line 4956
	if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hItem, 16384, 0);
	(void)INVENTORYAddDeltaNode(hInventory, hItem);
	UnitSetChanged(hUnit, 1);
	SUnitSetEvent(hUnit, 6, hUnit);
}

BOOL __fastcall ITEMSModeFreeCursorItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	CLIENT *ptClient;
	DWORD dwFlags;

	hInventory = hUnit->ptInventory;
	if (hItem == NULL || INVENTORYGetCursorItem(hInventory) != hItem)
		return FALSE;
#line 4973
	ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendCursorCleared(ptClient, hUnit);
	INVENTORYSetCursorItem(hInventory, 0);
	ITEMSFree(ptGame, hItem);
	return TRUE;
}


struct RUNESTXT109L
{
	char name[64];
	char rune_name[64];
	BYTE complete;
	BYTE server;
	BYTE unobserved_82[150];
};
struct RUNEWORDSTBLDESC
{
	int nSize;
	RUNESTXT109L *ptRunes;
};

BOOL __fastcall ITEMSModeSocketGem(GAME *ptGame, UNIT *hUnit, DWORD dwGemId, DWORD dwItemId, int *pnResult, BOOL fSend, BOOL fClearCursor, BOOL fCheckMode)
{
	UNIT *hGem;
	UNIT *hItem;
	void *hInventory;

#line 4988
	D2ASSERT(ptGame);
	*pnResult = 0;
	if (hUnit)
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hGem = SUnitFind(ptGame, UNIT_ITEM, dwGemId);
	if (hGem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hGem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hGem) != ITEMMODE_CURSOR)
	{
		*pnResult = 1;
		return FALSE;
	}
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		if (hItem == NULL)
		{
			*pnResult = 1;
			return FALSE;
		}
		if (UnitGetType(hItem) != UNIT_ITEM)
			return FALSE;
#line 5038
		if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
			return FALSE;
		if (fCheckMode && UnitGetMode(hItem) != ITEMMODE_STORED && UnitGetMode(hItem) != ITEMMODE_EQUIPPED)
			return FALSE;
		if (UnitGetType(hGem) != UNIT_ITEM || UnitGetType(hItem) != UNIT_ITEM)
			return FALSE;

		if (!ITEMSIsGem(hGem))
			return FALSE;
#line 5053
		if (!ITEMSDataTestFlagsDebug(hGem, ITEMFLAG_IDENTIFIED, __LINE__, D2_THIS_FILE))
			return FALSE;
#line 5054
		if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_SOCKETED, __LINE__, D2_THIS_FILE))
			return FALSE;
		if (!ITEMSGetTypeHasInv(hItem))
			return FALSE;
		hInventory = hItem->ptInventory;
		if (hInventory == NULL)
		{
			hInventory = INVENTORYCreate(NULL, hItem);
			if (hInventory == NULL)
				return FALSE;
		}
		if (INVENTORYGetCategoryListCount(hInventory) >= ITEMSCurGemSockets(hItem))
			return FALSE;
		if (INVENTORYAddItem(hInventory, hGem, 1))
		{
			UnitClearFlag0(hGem, 2);
			if (fClearCursor && hUnit)
				INVENTORYSetCursorItem(hUnit->ptInventory, 0);
			ITEMSModeApplyEffects(ptGame, hGem, hItem, FALSE);
			StatsUnitRebuildExport(hGem, hItem);
			UnitSetMode(hGem, ITEMMODE_SOCKETED);

			if (ITEMSGetRuneWord(hItem))
			{
				ITEMSCalculateRuneItemMods(hItem, hGem, 0);
				ITEMSStartRepair(ptGame, hItem);
				ITEMSStartReplenish(ptGame, hItem);
				fSend = TRUE;
			}
			if (fSend)
			{
				ITEMSDataSetFlags(hItem, 1, 1);
#line 5115
				if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
					ITEMSDataSetFlags(hItem, 16384, 0);
				if (hUnit)
				{
					UnitSetChanged(hUnit, 1);
					(void)INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
				}
			}
			return TRUE;
		}
#line 5125
		D2ASSERT(0);
	}
	return FALSE;
}

BOOL __fastcall ITEMSModeScrollToTome(GAME *ptGame, UNIT *hUnit, DWORD dwScrollId, DWORD dwTomeId, int *pnResult)
{
	UNIT *hScroll;
	UNIT *hTome;
	void *hInventory;
	void *hCursorInventory;
	CLIENT *ptClient;

	GAMEROOM *hRoom;

#line 5135
	D2ASSERT(ptGame);
#line 5136
	D2ASSERT(hUnit);
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	*pnResult = 0;
	hScroll = SUnitFind(ptGame, UNIT_ITEM, dwScrollId);
	if (hScroll == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hScroll) != UNIT_ITEM)
		return FALSE;
	if ((UnitGetMode(hScroll) != ITEMMODE_ONGROUND && UnitGetMode(hScroll) != ITEMMODE_CURSOR) || !ITEMSIsA(hScroll, ITEMTYPE_SCROLL))
	{
		*pnResult = 1;
		return FALSE;
	}
	hTome = SUnitFind(ptGame, UNIT_ITEM, dwTomeId);
	if (hTome == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hTome) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hTome) != ITEMMODE_STORED || ITEMSGetType(hTome) != ITEMTYPE_TOME)
	{
		*pnResult = 1;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
#line 5186
	D2ASSERT(hInventory);

	if (ITEMSDataGetMagicSuffixAt(hScroll, 0) == ITEMSDataGetMagicSuffixAt(hTome, 0))
	{
		if (StatsUnitGetValue(hTome, STATS_QUANTITY, 0) >= (int)ITEMSGetTypeMaxStack(hTome))
			return FALSE;
		hCursorInventory = hUnit->ptInventory;
		if (INVENTORYGetCursorItem(hCursorInventory) == hScroll)
		{ DWORD dwFlags;
#line 4973
			ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, 1);
			SCmdSendCursorCleared(ptClient, hUnit);
			INVENTORYSetCursorItem(hCursorInventory, 0);
			ITEMSFree(ptGame, hScroll);
		}
		else
		{
			hRoom = UnitGetPathRoom(hScroll);
			if (hRoom)
			{
				DungeonRoomAddNode(hRoom, UnitGetType(hScroll), UnitGetId(hScroll));
				UnitClearCollision(hScroll);
				UnitRoomRemoveUnit(hScroll);
			}
			hScroll->dwFlags0 &= ~2;
			ITEMSFree(ptGame, hScroll);
			INVENTORYSetCursorItem(hInventory, 0);
		}
		StatsUnitAddValue(hTome, STATS_QUANTITY, 1, 0);

#line 5205
		SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTome, 1, STATS_QUANTITY, StatsUnitGetValue(hTome, STATS_QUANTITY, 0), 0);
		ITEMSModeAddBookCharges(hUnit, hTome, 1);
		return TRUE;
	}
#line 5209
	D2ASSERT(0);
	*pnResult = 1;
	return FALSE;
}

BOOL __fastcall ITEMSModePutInCube(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwCubeId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hCube;

#line 5219
	D2ASSERT(ptGame);
#line 5220
	D2ASSERT(hUnit);
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	*pnResult = 0;

	hCube = SUnitFind(ptGame, UNIT_ITEM, dwCubeId);
	if (hCube == NULL || UnitGetMode(hCube) != 0 || ITEMSGetTypeCode(hCube) != 544763746)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (PlrTradeIsTrading(ptGame, hUnit) && ITEMSDataGetPage(hCube))
	{
		SUnitSetEvent(hUnit, 19, hUnit);
		return FALSE;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem == NULL)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hItem) != ITEMMODE_ONGROUND && UnitGetMode(hItem) != ITEMMODE_CURSOR)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (UnitGetType(hCube) != UNIT_ITEM)
		return FALSE;
	if (UnitGetMode(hCube) != 0)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSDataSetPage(hItem, 3);
#line 5288
	ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hItem), 0, 0, TRUE, TRUE, NULL);
	return TRUE;
}

BOOL __fastcall ITEMSModeEquipFromGrid(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc)
{
	UNIT *hGridItem;
	UNIT *hRemove;
	void *hInventory;
	DWORD dwRecord;

#line 5298
	D2ASSERT(ptGame);
#line 5299
	D2ASSERT(hUnit);
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hGridItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (UnitGetType(hGridItem) != UNIT_ITEM || UnitGetMode(hGridItem) != 0)
		return FALSE;
	if (!ITEMSTestFitsInventorySpace(hGridItem, hUnit, 0, 0, 0, 0))
		return FALSE;
	hInventory = hUnit->ptInventory;
	hRemove = INVENTORYRemoveItem(hInventory, hGridItem);
#line 5326
	D2ASSERT(hRemove);
#line 5327
	D2ASSERT(hGridItem == hRemove);
	dwRecord = UnitGetInvRecordIndex(hUnit, 0, ptGame->fExpansion);

#line 5329
	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, UnitReadX(hGridItem), UnitReadY(hGridItem), dwRecord, 0, 0);
	ITEMSDataSetPage(hGridItem, 255);
	if (INVENTORYSetLocSlot(hInventory, hGridItem, bLoc))
	{
		if (INVENTORYAddItem(hInventory, hGridItem, 3))
		{
			ITEMSSetCategory(hGridItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hGridItem);
			INVENTORYSetCursorItem(hInventory, 0);
#line 5337
			D2WARN(!ITEMSIsA(hGridItem,ITEMTYPE_CHARM));
			ITEMSModeApplyEffects(ptGame, hGridItem, hUnit, FALSE);
			UnitClearFlag0(hGridItem, 2);
			UnitSetMode(hGridItem, 1);
			ITEMSDataSetPage(hGridItem, 255);
			ITEMSDataSetCmdFlags(hGridItem, 32768, 1);
			if (ITEMSModeHasContents(hGridItem, D2_THIS_FILE, __LINE__))
				ITEMSDataSetFlags(hGridItem, 1, 1);
#line 5350
			if (ITEMSDataTestFlagsDebug(hGridItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hGridItem, 16384, 0);
			(void)INVENTORYAddDeltaNode(hInventory, hGridItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			UnitSetChanged(hUnit, 1);
			ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
			return TRUE;
		}
		INVENTORYClearLocSlot(hInventory, bLoc);
#line 5360
		D2ASSERT(0);
	}
#line 5363
	D2ASSERT(0);
	return FALSE;
}




static BOOL __fastcall ITEMSModeReplenishStat(GAME *ptGame, UNIT *hItem, int eStat, int nStat, int nMax)
{
	int nRate;
	int nValue;
	int nOwnerId;
	int nDelay;
	UNIT *hOwner;
	CLIENT *ptClient;

	nRate = StatsUnitGetValue(hItem, eStat, 0);
	if (!nRate)
		return FALSE;
	nValue = StatsUnitGetValue(hItem, nStat, 0) + 1;
	if (nValue <= nMax)
	{
		StatsUnitSetValue(hItem, nStat, nValue, 0);
		nOwnerId = ITEMSDataGetOwnerId(hItem);
		if (nOwnerId != -1)
		{
			hOwner = SUnitFind(ptGame, UNIT_PLAYER, nOwnerId);
			if (hOwner)
			{
#line 5436
				ptClient = SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__);
				if (ptClient)
				{
					SCmdSendItemStat(ptClient, hItem, 1, nStat, nValue, 0);

#line 5442
					if (nValue >= 1 && ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
						ITEMSModeRepairItem(ptGame, hOwner, hItem);
				}
			}
		}
		nDelay = 2500 / nRate + 1;
		if (nDelay < 125)
			nDelay = 125;
		EventAdd(ptGame, hItem, EVENT_REGENERATE, ptGame->nFrame + nDelay, 0, 0);
	}
	return TRUE;
}

void __fastcall ITEMSModeEventReplenish(GAME *ptGame, UNIT *hItem)
{
#line 5474
	if (!ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE) && ITEMSTestTypeHasDurability(hItem) && ITEMSModeReplenishStat(ptGame, hItem, STATS_ITEM_REPLENISH_DURABILITY, STATS_DURABILITY, StatsUnitCalcMaxDurability(hItem)))
		return;
	if (ITEMSGetTypeStackable(hItem))
		ITEMSModeReplenishStat(ptGame, hItem, STATS_ITEM_REPLENISH_QUANTITY, STATS_QUANTITY, ITEMSGetTypeMaxStack(hItem));
}


static void __fastcall ITEMSModeEventNone(GAME *ptGame, UNIT *hItem)
{
}

typedef void (__fastcall *PFNITEMEVENT)(GAME *ptGame, UNIT *hUnit); extern const DWORD PLACEHOLDER_UnreferencedData_6fd2ae24 = 543388464; /* STAND-IN: dead data: the item code '0sc ' in front of this file's event table in .rdata (0x6fd27dd8; 1.07: 0x6fd2ae24); nothing refers to it and no function names the code */
static const PFNITEMEVENT scpfnEventFunctions[NUM_EVENTS] =
{
	NULL, NULL, NULL, ITEMSModeEventReplenish, ITEMSModeEventNone, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
	ITEMSModeEventExpire,
};

void __fastcall ITEMSModeEventExpire(GAME *ptGame, UNIT *hUnit)
{
	StatsUnitExpireLists(hUnit, ptGame->nFrame);
}

void __fastcall ITEMSModeRunEvent(GAME *ptGame, UNIT *hUnit, int eEventType)
{
#line 5542
	D2ASSERTCODE(scpfnEventFunctions[eEventType]);
	scpfnEventFunctions[eEventType](ptGame, hUnit);
}

BOOL __fastcall ITEMSModeUseKey(GAME *ptGame, UNIT *hUnit)
{
	void *ptNode;
	UNIT *hItem;

#line 5551
	D2ASSERT(ptGame);
#line 5552
	D2ASSERT(hUnit);
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	for (ptNode = INVENTORYGetCategoryListHead(ITEMSModeGetItemInventory(hUnit)); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (ITEMSIsA(hItem, ITEMTYPE_KEY))
		{
			if (!ITEMSDataGetPage(hItem))
			{
				if (StatsUnitGetValue(hItem, STATS_QUANTITY, 0) - 1 > 0)
				{
					StatsUnitAddValue(hItem, STATS_QUANTITY, -1, 0);
#line 5569
					SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_QUANTITY, StatsUnitGetValue(hItem, STATS_QUANTITY, 0), 0);
					return TRUE;
				}
				ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
				return TRUE;
			}
		}
	}
	return FALSE;
}


struct ITEMMODEDIFFICULTY
{
 	BYTE		unobserved_00[8];
 	int			UberCodeOddsNormal;
 	int			UberCodeOddsGood;
 	BYTE		unobserved_10[32 - 16];
};


static __inline void ITEMSModeFillCreate(GAME *ptGame, UNIT *hItem, int nClassId, ITEMCREATE *ptCreate)
{

	memset(ptCreate, 0, sizeof(ITEMCREATE));
	ptCreate->ptGame = ptGame;
	ptCreate->nLevel = ITEMSGetLevelId(hItem);
	ptCreate->wVersion = ptGame->wField50New;
	ptCreate->dwClassId = nClassId;
	ptCreate->dwMode = 4;
	ptCreate->nX = UnitReadX(hItem);
	ptCreate->nY = UnitReadY(hItem);
	ptCreate->ptSeed = &hItem->tSeed;
	ptCreate->wCreateFlags = 1;
	ptCreate->dwQuality = 2;
	ptCreate->dwSeed = hItem->dwInitSeed;
	ptCreate->dwItemSeed = ITEMSGetItemSeedValue(hItem);
	ptCreate->dwFileIndex = 2;
}

BOOL __fastcall ITEMSModeTransmogrify(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	ITEMSTXT *ptOldItemStats;
	ITEMSTXT *ptNewItemStats;
	int nNewClass;
	ITEMCREATE tCreate;
	UNIT *hNewItem;
	DWORD dwRange;
	DWORD dwRand;

#line 5589
	D2ASSERT(ptGame);
#line 5590
	D2ASSERT(hUnit);
#line 5591
	D2ASSERT(hItem);
#line 5592
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptOldItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 5598
	D2ASSERT(ptOldItemStats);
	if (ptOldItemStats->Transmogrify)
	{
		ptNewItemStats = ItemTblsFindItemByCode(ptOldItemStats->TMogType, &nNewClass);
#line 5603
		D2ASSERT(ptNewItemStats);
		if (UnitGetMode(hItem) == ITEMMODE_STORED)
		{
			ITEMSModeFillCreate(ptGame, hItem, nNewClass, &tCreate);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
			hNewItem = ITEMSCreateFromRecord(ptGame, &tCreate, 0);
#line 5609
			D2ASSERT(hNewItem);
			if (ptOldItemStats->TMogMin > 0 && ptOldItemStats->TMogMax > 0)
			{
				dwRange = ptOldItemStats->TMogMax - ptOldItemStats->TMogMin;
				dwRand = SeedRoll(&hUnit->tSeed, dwRange);
				StatsUnitSetValue(hNewItem, STATS_QUANTITY, ptOldItemStats->TMogMin + dwRand, 0);
			}
			else
				StatsUnitSetValue(hNewItem, STATS_QUANTITY, 0, 0);
			ITEMSDataSetPage(hNewItem, 0);
#line 5623
			if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hNewItem), tCreate.nX, tCreate.nY, FALSE, TRUE, NULL))
			{
#line 5625
				if (!ITEMSModePlaceCursorItem(D2_THIS_FILE, __LINE__, ptGame, hUnit, UnitGetId(hNewItem), 0, 0, TRUE, TRUE, NULL))
					ITEMSModeDropCursorItem(ptGame, hUnit, UnitGetId(hNewItem));
			}
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall ITEMSModeEquipFromGround(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fNoFit)
{
	void *hInventory;
	int eWeaponPlace;

	hInventory = hUnit->ptInventory;
	if (!(!ITEMSModeFindBodyLoc(hUnit, hItem, &eWeaponPlace, fNoFit)))
	{
		if (INVENTORYSetLocSlot(hInventory, hItem, eWeaponPlace))
		{

#line 5650
			D2ASSERT(eWeaponPlace != INVBODYLOC_RARM2 && eWeaponPlace != INVBODYLOC_LARM2);
			if (INVENTORYAddItem(hInventory, hItem, 3))
			{
				ITEMSSetCategory(hItem, eWeaponPlace);
				INVENTORYOfferAddDelta(hInventory, hItem);
				INVENTORYSetCursorItem(hInventory, 0);
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
				UnitClearFlag0(hItem, 2);
				UnitSetMode(hItem, ITEMMODE_EQUIPPED);
				ITEMSDataSetCmdFlags(hItem, 512, 1);
				UnitClearFlag0(hItem, UNITFLAG0_KEEP);
				(void)INVENTORYAddDeltaNode(hInventory, hItem);
				UnitSetChanged(hUnit, 1);
				ITEMSDataSetPage(hItem, 255);
				ITEMSModeUpdateWeaponSkills(hUnit);
				return TRUE;
			}
			INVENTORYClearLocSlot(hInventory, eWeaponPlace);
#line 5677
			D2ASSERT(0);
		}
#line 5680
		D2ASSERT(0);
		return FALSE;
	}
	return FALSE;
}





int ITEMSModeGetOtherBodyLoc(int eLoc)
{
	switch (eLoc)
	{
	case 4:
		return 5;
	case 5:
		return 4;
	case 6:
		return 7;
	case 7:
		return 6;
	case 11:
		return 12;
	case 12:
		return 11;
	}
	return 0;
}


__inline UNIT *ITEMSModeGetOtherBodyItem(void *hInventory, UNIT *hEquipped, int eLoc)
{
	int eOther;

	eOther = ITEMSModeGetOtherBodyLoc(eLoc);
	if (!eOther)
		return hEquipped;
	return INVENTORYGetLocSlot(hInventory, eOther);
}

BOOL __fastcall ITEMSModeCanEquipBodyItem(UNIT *hUnit, UNIT *hItem, UNIT **phEquipped, UNIT **phOther, int *peLoc)
{
	int eOther;
	UNIT *hSwap;
	BOOL fWeapon;
	BOOL fOtherWeapon;

	if (hUnit == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	if (*phEquipped)
	{
		if (*phOther)
			return FALSE;
	}
	else if (!*phOther)
		return TRUE;
	eOther = ITEMSModeGetOtherBodyLoc(*peLoc);
	if (*phEquipped)
	{
		hSwap = *phEquipped;
		*phEquipped = *phOther;
		*phOther = hSwap;
		*peLoc = eOther;
	}
	switch (*peLoc)
	{
	case 4:
	case 5:
	case 11:
	case 12:
		if (ITEMSGetShoots(hItem) > 0)
		{
			if (!*phOther)
				return TRUE;
			return ITEMSIsA(*phOther, ITEMSGetShoots(hItem)) != 0;
		}
		if (ITEMSGetQuiver(hItem))
		{
			if (!*phOther)
				return TRUE;
			if (ITEMSGetShoots(*phOther) <= 0)
				return FALSE;
			return ITEMSIsA(hItem, ITEMSGetShoots(*phOther)) != 0;
		}
		if (ITEMSGetShoots(*phOther) > 0)
			return ITEMSIsA(hItem, ITEMSGetShoots(*phOther)) != 0;
		if (ITEMSGetQuiver(*phOther) > 0)
			return ITEMSIsA(hItem, ITEMSGetQuiver(*phOther)) != 0;
		if (ITEMSGetTypeTwoHanded(hItem) && !ITEMSTestOneOrTwoHanded(hUnit, hItem))
			return FALSE;
		if (ITEMSGetTypeTwoHanded(*phOther) && !ITEMSTestOneOrTwoHanded(hUnit, *phOther))
			return FALSE;
		fWeapon = ITEMSIsA(hItem, ITEMTYPE_WEAPON);
		fOtherWeapon = ITEMSIsA(*phOther, ITEMTYPE_WEAPON);
		if (fWeapon && fOtherWeapon)
		{
			if (UnitGetType(hUnit) == UNIT_MONSTER)
				return TRUE;
			switch (UnitGetClass(hUnit))
			{
			case 4:
				return TRUE;
			case 6:
				if (ITEMSIsA(hItem, ITEMTYPE_HANDTOHAND) && ITEMSIsA(*phOther, ITEMTYPE_HANDTOHAND))
					return TRUE;
				return FALSE;
			}
			return FALSE;
		}
		if (!fWeapon && !fOtherWeapon)
			return FALSE;
		return *phEquipped == NULL;
	default:
		return *phEquipped == NULL;
	}
}

BOOL __fastcall ITEMSTransferDeadBodyItemsToPlayer(GAME *ptGame, UNIT *hPlayer, UNIT *hDeadBody)
{
	void *hBodyInventory;
	void *hPlayerInventory;
	BOOL fAll;
	BOOL fGrid;
	BOOL fMoved;
	BOOL fChanged;
	int nMoved;
	int nCount;
	int i;
	void *ptNode;
	void *ptNext;
	UNIT *hItem;

	if (hPlayer == NULL || hDeadBody == NULL)
		return FALSE;
	hPlayerInventory = hPlayer->ptInventory;
	hBodyInventory = hDeadBody->ptInventory;
	if (hPlayerInventory == NULL || hBodyInventory == NULL)
		return FALSE;

	do
	{
		fChanged = FALSE;
		nCount = 0;
		for (i = 1; i < 13; i++)
		{
			UNIT *hDeadBodyItem;
			UNIT *hEquipped;
			UNIT *hOther;
			int nPage;
			int eLoc;

			eLoc = i;
			hDeadBodyItem = INVENTORYGetLocSlot(hBodyInventory, i);
			if (hDeadBodyItem == NULL)
				continue;
			nCount++;
			if (!ITEMSTestFitsInventorySpace(hDeadBodyItem, hPlayer, 0, 0, 0, 0))
				continue;
			hEquipped = INVENTORYGetLocSlot(hPlayerInventory, i);
			hOther = ITEMSModeGetOtherBodyItem(hPlayerInventory, hEquipped, i);
			fMoved = FALSE;
			if (!ITEMSModeCanEquipBodyItem(hPlayer, hDeadBodyItem, &hEquipped, &hOther, &eLoc))
			{
#line 5927
				if (ITEMSModePlaceInGrid(ptGame, hPlayer, hDeadBodyItem, FALSE, 0, D2_THIS_FILE, __LINE__))
				{
					ITEMSStartRepair(ptGame, hDeadBodyItem);
					ITEMSStartReplenish(ptGame, hDeadBodyItem);
					fMoved = TRUE;
				}
			}
			else
			{
#line 5937
				D2ASSERT(INVENTORYGetBodyItemByLocation( hPlayerInventory, eLoc ) == NULL);
				if (INVENTORYSetLocSlot(hPlayerInventory, hDeadBodyItem, eLoc))
				{
					nPage = 3;
					if (eLoc == BODYLOC_RARM_SWITCH || eLoc == BODYLOC_LARM_SWITCH)
						nPage = 4;
					if (INVENTORYAddItem(hPlayerInventory, hDeadBodyItem, nPage))
					{
						INVENTORYSetCursorItem(hPlayerInventory, 0);
						ITEMSSetCategory(hDeadBodyItem, eLoc);
						UnitClearFlag0(hDeadBodyItem, 2);
						UnitSetMode(hDeadBodyItem, ITEMMODE_EQUIPPED);
						ITEMSDataSetCmdFlags(hDeadBodyItem, 8, 1);
						(void)INVENTORYAddDeltaNode(hPlayerInventory, hDeadBodyItem);
						UnitSetChanged(hPlayer, 1);
						UnitClearFlag0(hDeadBodyItem, UNITFLAG0_KEEP);
						ITEMSDataSetPage(hDeadBodyItem, 255);
						if (nPage == 3)
						{
							INVENTORYOfferAddDelta(hPlayerInventory, hDeadBodyItem);
							ITEMSModeApplyEffects(ptGame, hDeadBodyItem, hPlayer, FALSE);
							ITEMSModeAddItemSkill(hPlayer, hDeadBodyItem);
							ITEMSModeUpdateWeaponSkills(hPlayer);
						}
						QuestsItemAcquired(ptGame, hPlayer, hDeadBodyItem);
						ITEMSStartRepair(ptGame, hDeadBodyItem);
						ITEMSStartReplenish(ptGame, hDeadBodyItem);
						fMoved = TRUE;
					}
					else
						INVENTORYClearLocSlot(hPlayerInventory, eLoc);
				}
			}
			if (fMoved)
			{
				ITEMSDataSetFlags(hDeadBodyItem, 1, 1);
				INVENTORYRemoveItem(hBodyInventory, hDeadBodyItem);
				INVENTORYClearLocSlot(hBodyInventory, i);
				fChanged = TRUE;
				nCount--;
			}
		}
	} while (nCount && fChanged);

	fGrid = FALSE;
	while (1)
	{
		nMoved = 0;
		fAll = TRUE;
		ptNode = INVENTORYGetCategoryListHead(hBodyInventory);
		if (ptNode == NULL)
			break;
		for (; ptNode; ptNode = ptNext)
		{
			ptNext = INVENTORYNodeGetNext(ptNode);
			hItem = INVENTORYNodeGetKeyA(ptNode);
			if (!ITEMSModeCanTakeQuestItem(ptGame, hPlayer, hItem))
			{
				fAll = FALSE;
				continue;
			}
			if (!ITEMSModeEquipFromGround(ptGame, hPlayer, hItem, FALSE))
			{
				if (ITEMSGetTypeBelt(hItem) && INVENTORYAddBeltItem(hPlayerInventory, hItem))
				{
					if (!INVENTORYAddItem(hPlayerInventory, hItem, 2))
						continue;
					INVENTORYSetCursorItem(hPlayerInventory, 0);
					ITEMSModeAddItemSkill(hPlayer, hItem);
					UnitClearFlag0(hItem, 2);
					if (ITEMSTestCharmActive(hItem, hPlayer))
						ITEMSModeApplyEffects(ptGame, hItem, hPlayer, FALSE);
					UnitSetMode(hItem, ITEMMODE_BELT);
					UnitClearFlag0(hItem, UNITFLAG0_KEEP);
					ITEMSDataSetCmdFlags(hItem, 8192, 1);
					ITEMSDataSetPage(hItem, 255);
					(void)INVENTORYAddDeltaNode(hPlayerInventory, hItem);
					UnitSetChanged(hPlayer, 1);
				}
				else
				{
					if (!fGrid)
						continue;
#line 6061
					if (!ITEMSModePlaceInGrid(ptGame, hPlayer, hItem, FALSE, 0, D2_THIS_FILE, __LINE__))
					{
						fAll = FALSE;
						continue;
					}
				}
			}
			nMoved++;
			ITEMSDataSetFlags(hItem, 1, 1);
		}
		if (!nMoved)
		{
			if (fGrid)
				break;
			fGrid = TRUE;
		}
	}
	ITEMSModeRecheckEquipment(ptGame, hPlayer, FALSE);
	return fAll;
}


void __fastcall ITEMSModeRefreshItems(GAME *ptGame, UNIT *hUnit, BOOL fSend)
{
}


void __fastcall ITEMSModeReapplyStats(GAME *ptGame, UNIT *hUnit)
{
	void *hInventory;
	void *ptNode;
	void *ptNext;
	UNIT *hItem;
	BOOL fActive;
	ITEMMODESTATE tState;

	if (hUnit == NULL)
		return;
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	ITEMSModeSaveState(hUnit, &tState);
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = INVENTORYNodeGetNext(ptNode);
		hItem = INVENTORYNodeGetKeyA(ptNode);
		fActive = FALSE;
		if (UnitGetType(hItem) == UNIT_ITEM && (BOOL)StatsTestModifying(hItem, &fActive))
		{
			StatsUnitRemoveDye(hUnit, hItem);
			StatsUnitApplyDye(hUnit, hItem, fActive);
		}
	}
	ITEMSModeRestoreSkills(hUnit, &tState);
}

BOOL __fastcall ITEMSModeHasContents(UNIT *hItem, const char *szFile, int nLine)
{
	void *hItemInventory;

	if (UnitGetType(hItem) == UNIT_ITEM)
		if (ITEMSGetTypeHasInv(hItem))
		{
			hItemInventory = hItem->ptInventory;
			if (hItemInventory)
				if (INVENTORYGetCategoryListCount(hItemInventory) > 0)
					return TRUE;
		}
	return FALSE;
}

/* FIT: written for the fold order of the link: no caller and no witness; how many things of an item type (-1: of any) are in an item */
int __fastcall ITEMSModeCountContents(UNIT *hItem, int eItemType)
{
	void *ptNode;
	UNIT *hContent;
	int nCount;

	nCount = 0;
	if (UnitGetType(hItem) != UNIT_ITEM || !ITEMSGetTypeHasInv(hItem) || hItem->ptInventory == NULL)
		return nCount;
	for (ptNode = INVENTORYGetCategoryListHead(hItem->ptInventory); ptNode; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		hContent = INVENTORYNodeGetKeyA(ptNode);
		if (hContent == NULL)
			continue;
		if (eItemType == -1 || ITEMSGetType(hContent) == eItemType)
			nCount++;
	}
	return nCount;
}


BOOL __fastcall ITEMSModeCopySockets(GAME *ptGame, UNIT *hUnit, UNIT *hSource, UNIT *hDest, BOOL fSend)
{
	void *pInventory;
	void *ptNode;
	UNIT *hGem;
	UNIT *hNewItem;
	int nResult;

	if (ITEMSGetTypeHasInv(hSource))
	{
		pInventory = hSource->ptInventory;
		if (pInventory == NULL)
			return FALSE;
		for (ptNode = INVENTORYGetCategoryListHead(pInventory); ptNode; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			hGem = INVENTORYNodeGetKeyA(ptNode);
			hNewItem = ITEMSDuplicate(ptGame, hGem, NULL, TRUE);
			UnitSetMode(hNewItem, ITEMMODE_CURSOR);
			int nX = UnitReadX(hGem);
			UnitSetX(hNewItem, nX);
			int nY = UnitReadY(hGem);
			UnitSetY(hNewItem, nY);
			if (!ITEMSModeSocketGem(ptGame, hUnit, UnitGetId(hNewItem), UnitGetId(hDest), &nResult, fSend, FALSE, TRUE))
				return FALSE;
		}
	}
	return TRUE;
}


UNIT * __fastcall ITEMSModeFindTomeFor(GAME *ptGame, UNIT *hUnit, UNIT *hScroll, int *pnFree)
{
	void *hInventory;
	void *ptNode;
	UNIT *hTome;
	int i;
	int nCharges;
	int nMax;

	if (!ITEMSIsA(hScroll, ITEMTYPE_SCROLL))
		return NULL;
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return NULL;
	ptNode = INVENTORYGetCategoryListHead(hInventory);
	while (1)
	{
		if (ptNode == NULL)
			break;
		hTome = INVENTORYNodeGetKeyA(ptNode);
		ptNode = INVENTORYNodeGetNext(ptNode);
		if (hTome == NULL || ITEMSGetType(hTome) != ITEMTYPE_TOME || ITEMSDataGetPage(hTome))
			continue;
		for (i = 0; i < 3; i++)
		{
			if (ITEMSDataGetMagicPrefixAt(hTome, i) != ITEMSDataGetMagicPrefixAt(hScroll, i))
				goto lNext;
			if (ITEMSDataGetMagicSuffixAt(hTome, i) != ITEMSDataGetMagicSuffixAt(hScroll, i))
				goto lNext;
		}
		if (ITEMSDataGetAutoAffix(hTome) != ITEMSDataGetAutoAffix(hScroll))
			continue;
		nCharges = StatsUnitGetValue(hTome, STATS_QUANTITY, 0);
		if (nCharges < 0)
			nCharges = 0;
		nMax = ITEMSGetTypeMaxStack(hTome);
		if (nCharges < nMax)
		{
			*pnFree = nMax - nCharges;
			return hTome;
		}
lNext:
		;
	}
	return NULL;
}


void __fastcall ITEMSModeFillTome(GAME *ptGame, UNIT *hUnit, UNIT *hTome, int nCount)
{
	StatsUnitAddValue(hTome, STATS_QUANTITY, nCount, 0);
#line 6301
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTome, 1, STATS_QUANTITY, StatsUnitGetValue(hTome, STATS_QUANTITY, 0), 0);
	ITEMSModeAddBookCharges(hUnit, hTome, nCount);
}


static __inline BOOL ITEMSModeSameAffixes(UNIT *hItem1, UNIT *hItem2)
{
	int i;

	for (i = 0; i < 3; i++)
	{
		if (ITEMSDataGetMagicPrefixAt(hItem1, i) != ITEMSDataGetMagicPrefixAt(hItem2, i))
			return FALSE;
		if (ITEMSDataGetMagicSuffixAt(hItem1, i) != ITEMSDataGetMagicSuffixAt(hItem2, i))
			return FALSE;
	}
	return ITEMSDataGetAutoAffix(hItem1) == ITEMSDataGetAutoAffix(hItem2);
}

/* STAND-IN: dead function: no caller in 1.10, dropped by the link; the line gap of 1.10 between its neighbours is the one of 1.14d, which still has it (its assert was line 6338) */
UNIT * __fastcall ITEMSModeStackScroll(GAME *ptGame, UNIT *hUnit, UNIT *hScroll, BOOL fTest)
{
	void *ptNode;
	void *ptNext;
	UNIT *hTome;
	int nScrolls;
	int nCharges;

	if (!ITEMSIsA(hScroll, ITEMTYPE_SCROLL))
		return NULL;
	for (ptNode = INVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = ptNext)
	{
		ptNext = INVENTORYNodeGetNext(ptNode);
		hTome = INVENTORYNodeGetKeyA(ptNode);
		if (ITEMSGetType(hTome) != ITEMTYPE_TOME || ITEMSDataGetPage(hTome) || !ITEMSModeSameAffixes(hTome, hScroll))
			continue;
		nScrolls = max(1, StatsUnitGetValue(hScroll, STATS_QUANTITY, 0));
		nCharges = StatsUnitGetValue(hTome, STATS_QUANTITY, 0);
		if (nCharges + nScrolls > ITEMSGetTypeMaxStack(hTome))
			continue;
		if (!fTest)
		{
			nCharges += nScrolls;
			StatsUnitSetValue(hTome, STATS_QUANTITY, nCharges, 0);
#line 6338
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hTome, 1, STATS_QUANTITY, nCharges, 0);
			ITEMSModeAddBookCharges(hUnit, hTome, nScrolls);
		}
		return hTome;
	}
	return NULL;
}

void __fastcall ITEMSModeBreakItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;

	hInventory = hUnit->ptInventory;
	ITEMSDataSetFlags(hItem, ITEMFLAG_BROKEN, 1);
	INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
	if (UnitGetAnimMode(hItem) == 1)
		ITEMSModeRemoveEffects(ptGame, hItem, hUnit, TRUE, TRUE);
	ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
	(void)INVENTORYAddDeltaNode(hInventory, hItem);
	UnitSetChanged(hUnit, 1);
	StatsUnitSetValue(hItem, STATS_DURABILITY, 0, 0);
#line 6363
	SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_DURABILITY, 0, 0);
	ITEMSUpdateSet(hUnit, hItem, 1, 1);
	SUnitSetEvent(hUnit, 9, hUnit);
}

void __fastcall ITEMSModeRepairItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	int nDurability;

	hInventory = NULL;
	if (hUnit)
		hInventory = hUnit->ptInventory;
	ITEMSDataSetFlags(hItem, 512, 1);
	ITEMSDataSetFlags(hItem, ITEMFLAG_BROKEN, 0);
	if (hInventory)
	{
		ITEMSModeOfferAddEffects(ptGame, hUnit, hItem);
		ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
		(void)INVENTORYAddDeltaNode(hInventory, hItem);
		UnitSetChanged(hUnit, 1);
	}
	nDurability = StatsUnitCalcMaxDurability(hItem);
	if (nDurability > 0)
	{
		StatsUnitSetValue(hItem, STATS_DURABILITY, nDurability, 0);
		if (hUnit)
#line 6393
			SCmdSendItemStat(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), hItem, 1, STATS_DURABILITY, nDurability, 0);
	}
	ITEMSUpdateSet(hUnit, hItem, 0, 0);
	if (hUnit)
		ITEMSModeUpdateWeaponSkills(hUnit);
}



void __fastcall ITEMSModeResetScrollSkill(UNIT *hUnit, UNIT *hItem)
{
	int nSkill;
	void *hSkill;

	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill == -1)
		return;
	StatsUnitGetValue(hItem, STATS_QUANTITY, 0);
	hSkill = SkillsFindByKey(hUnit, nSkill, -1);
	if (hSkill)
		SkillsGetNodeCount(hSkill);
	SkillsSetNodeCount(hSkill, 0);
#line 6431
	SCmdSendSkillState(SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__), (BYTE)UnitGetType(hUnit), UnitGetId(hUnit), (WORD)nSkill, 0);
}

void __fastcall ITEMSModeResetBookSkills(GAME *ptGame, UNIT *hUnit)
{
	int nBooks;
	void *ptNode;
	void *ptNext;
	UNIT *hItem;
	void *hInventory;

	hInventory = hUnit->ptInventory;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory), nBooks = 0; ptNode; ptNode = ptNext)
	{
		ptNext = INVENTORYNodeGetNext(ptNode);
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (UnitGetMode(hItem) != ITEMMODE_STORED)
			continue;
		ITEMSModeResetScrollSkill(hUnit, hItem);
		if (!ITEMSDataGetPage(hItem))
			nBooks++;
	}
	if (!nBooks)
		return;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = INVENTORYNodeGetNext(ptNode);
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (UnitGetMode(hItem) != ITEMMODE_STORED || ITEMSDataGetPage(hItem))
			continue;
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
		if (!--nBooks)
			return;
	}
}

BOOL __fastcall ITEMSModeSetHandItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
#line 6493
	D2ASSERT(hUnit);
#line 6494
	D2ASSERT(hItem);
	UnitSetMode(hItem, ITEMMODE_CURSOR);
	ITEMSDataSetCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM, 1);
	(void)INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
	UnitSetChanged(hUnit, 1);
	return TRUE;
}

/* STAND-IN: dead function: 1.06's ITEMSModeDrawCode, body unchanged. 1.07 has no caller and no copy
   (ItemMode.cpp is /Gy: the link drops it), but its ItemMode.obj still references D2Common 10655 (DataTblsGetDifficultyLevel)
   between ITEMSModeFindTomeFor's and ITEMSModeUnequipAll's imports, and the line gap SetHandItem -> UnequipAll is 46 in 1.07
   (5921 -> 5967) as in 1.06 (5196 -> 5242) with this function between them; its assert text is not in 1.07's .data (dropped). */
struct ITEMCODELIST
{
 	BYTE		bCount;
 	BYTE		unobserved_01[3];
 	DWORD		adwCode[30];
};

/* FIT: the text is 1.14d's (0055fb80: two lists, the step to the ultra code); 1.09d's has one list; 1.10 dropped the function, so nothing in 1.10 decides */
DWORD __fastcall ITEMSModeDrawCode(GAME *ptGame, ITEMCODELIST *ptList, UNIT *hUnit, BOOL fGood)
{
	DWORD dwIndex;
	DWORD dwCode;
	int nClass;
	ITEMSTXT *ptItemStats;
	DIFFICULTYLEVELSTXT *ptDifficulty;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	dwIndex = SeedRoll(ptSeed, ptList[0].bCount + ptList[1].bCount);
	if ((int)dwIndex < ptList[0].bCount)
		dwCode = ptList[0].adwCode[dwIndex];
	else
		dwCode = ptList[1].adwCode[dwIndex - ptList[0].bCount];
	ptItemStats = ItemTblsFindItemByCode(dwCode, &nClass);
	if (ptItemStats == NULL)
		return dwCode;
#line 6530
	D2ASSERTMSG(ptItemStats->version <= ptGame->wField50New, "A treasure class contains items which don't match the game's item version");
	if (ptItemStats->ubercode == 538976304 || !ptItemStats->ubercode)
		return dwCode;
	ptDifficulty = DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (SeedRoll(ptSeed, 100) < (fGood ? ptDifficulty->UberCodeOddsGood : ptDifficulty->UberCodeOddsNormal))
	{
		dwCode = ptItemStats->ubercode;
		if (SeedRoll(ptSeed, 100) < (fGood ? ptDifficulty->UltraCodeOddsGood : ptDifficulty->UltraCodeOddsNormal))
			dwCode = ptItemStats->ultracode;
	}
	return dwCode;
}

void __fastcall ITEMSModeUnequipAll(GAME *ptGame, UNIT *hUnit)
{
	void *hInventory;
	void *ptNode;
	void *ptNext;
	UNIT *hInvItem;
	UNIT *hRemove;

	if (hUnit == NULL)
		return;
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = INVENTORYNodeGetNext(ptNode);
		hInvItem = INVENTORYNodeGetKeyA(ptNode);
#line 6586
		D2ASSERT(hInvItem);

		if (INVENTORYNodeGetCategory(ptNode) != 3 && (INVENTORYNodeGetCategory(ptNode) != 1 || !ITEMSTestCharmActive(hInvItem, hUnit)))
			continue;
		ITEMSTestSetComplete(hUnit, hInvItem);
		INVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = INVENTORYRemoveItem(hInventory, hInvItem);
#line 6604
		D2ASSERT(hRemove);
#line 6605
		D2ASSERT(hInvItem == hRemove);
		if (INVENTORYNodeGetCategory(ptNode) == 3)
			INVENTORYClearLocSlot(hInventory, INVENTORYFindSlotIndex(hInventory, hInvItem));
		ITEMSModeRemoveEffects(ptGame, hInvItem, hUnit, FALSE, TRUE);
		ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
	}
	INVENTORYSoftReset(hInventory);
}


void __fastcall ITEMSModeUpdateCharms(GAME *ptGame, UNIT *hUnit, BOOL fChanged)
{
	ITEMSModeRecheckEquipment(ptGame, hUnit, FALSE);
	if (fChanged)
		UnitSetChanged(hUnit, 1);
}



void __fastcall ITEMSModeIdentifyItem(GAME *ptGame, UNIT *hItem, UNIT *hUnit)
{
	ITEMSDataSetFlags(hItem, ITEMFLAG_IDENTIFIED, 1);
	if (UnitGetMode(hItem) == ITEMMODE_STORED && ITEMSTestCharmActive(hItem, hUnit))
	{
		ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
		ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
	}
}


void __fastcall ITEMSModeApplySocketEffects(GAME *ptGame, UNIT *hItem, UNIT *hParent)
{
	ITEMSModeApplyEffects(ptGame, hItem, hParent, FALSE);
}



void __fastcall ITEMSModeDeleteItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	CLIENT *ptClient;

	if (ptGame == NULL || hUnit == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return;
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	switch (UnitGetMode(hItem))
	{
	case 0:
		ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
		if (UnitGetType(hUnit) == UNIT_PLAYER)
		{
#line 6703
			ptClient = SUnitGetClient(hUnit, D2_THIS_FILE, __LINE__);
			if (ptClient)
			{
				DWORD dwFlags;

				dwFlags = 0;
				ITEMSSetOrClearFlags(&dwFlags, 32, 1);
				SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
			}
		}
		ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
		break;
	case 1:
	{
		int nResult;

		int nLoc = INVENTORYGetSlotIndex(hInventory, hItem);
		ITEMSModeUnequipToCursor(ptGame, hUnit, nLoc, TRUE, &nResult);
		break;
	}
	case 4:
		ITEMSModeFreeCursorItem(ptGame, hUnit, hItem);
		break;
	}
}

BOOL __fastcall ITEMSModeRestoreCharges(GAME *ptGame, UNIT *hOwner, UNIT *hItem)
{
	struct CHARGEENTRY
	{
		WORD wLayer;
		WORD wStat;
		int nValue;
	} atEntries[64];
	CLIENT *ptClient;
	BOOL bChanged;
	int nEntries;
	int nLayer;
	int nSkill;
	int nLevel;
	int nMaxCharges;
	int i;

	if (ptGame == NULL || UnitGetType(hItem) != UNIT_ITEM)
		return FALSE;
	ptClient = NULL;
	if (UnitGetType(hOwner) == UNIT_PLAYER)
#line 6739
		ptClient = SUnitGetClient(hOwner, D2_THIS_FILE, __LINE__);
	nEntries = StatsUnitGetStatEntries(hItem, STATS_CHARGEDSKILL_FIRST, atEntries, 64);
	bChanged = FALSE;
	for (i = 0; i < nEntries; i++)
	{
		nLayer = atEntries[i].wLayer;
		nSkill = nLayer >> sgptDataTables->nStuffBits;
		nLevel = nLayer & sgptDataTables->nStuffMask;
		nMaxCharges = atEntries[i].nValue >> 8;
		if ((atEntries[i].nValue & 255) < nMaxCharges)
		{
			ITEMSSetCharges(hItem, nSkill, nLevel, nMaxCharges);
			bChanged = TRUE;
			if (ptClient != NULL)
				SCmdSendItemStat(ptClient, hItem, 1, STATS_CHARGEDSKILL_FIRST, (nMaxCharges & 255) + (nMaxCharges << 8), (WORD)((nSkill << sgptDataTables->nStuffBits) + (nLevel & sgptDataTables->nStuffMask)));
		}
	}
	return bChanged;
}
