/* The statement logic of ItemOnStat, ItemSetCharges, ItemOnUsable, ItemTestSkillUsable, the drop sound functions and the functions that put on, take off and recount worn items and ItemOnToBodyLocEx follows redivivus (https://github.com/jaenster/redivivus), MIT License, Copyright (c) 2026 the Redivivus contributors; licence text: LICENSE-redivivus. */
#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Client\\UNIT\\Item.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include "TblInlines.h"
#include "UNIT/UnitRead.h"
static int __fastcall ItemGetDropSound(UNIT *hItem, int *pnDelay);
static void __fastcall ItemChangeModeAndPage(UNIT *ptItem, WORD wX, WORD wY, int nMode, BOOL fRoom, BYTE bPage);
#include "MonInlines.h"

static WORD sgwRArmClass;
static WORD sgwLArmClass;

void __fastcall ItemDestroyStatList(UNIT *hItem);
static void __fastcall ItemOnStatListCallback(UNIT *ptUnit, DWORD dwState, STATLIST *hList);

#define NUM_ITEMMODES		7
#define MAX_CHOOSE_LIST		512
#define NUM_ITEMSETS		18
#define ITEM_MODE_INVBELT	2
#define ITEMMODTYPE_ANY		0

#define ITEM_RANDOM(ptSeed, dwMax)	((dwMax) ? ClientSeedRand(ptSeed, dwMax) : 0)

struct RAREITEMMODSDATATBLDESC
{
 	int			nSize;
 	RAREAFFIXTXT	*ptItemMods;
 	RAREAFFIXTXT	*ptSuffixes;
 	RAREAFFIXTXT	*ptPrefixes;
};
struct COUNTEDDATATBLDESC
{
 	DWORD		dwSize;
 	void		*ptItemMods;
};

struct ITEMBRIEF
{
 	DWORD		dwClassId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bMode;
 	DWORD		dwFlags;
 	BYTE		bPage;
 	BYTE		bCategory;
 	int			nSocketed;
};

#pragma pack(push, 1)
struct SCMD_ITEMEX
{
 	BYTE		bCmd;
 	BYTE		bAction;
 	BYTE		bSize;
 	BYTE		bLook;
 	DWORD		dwId;
 	BYTE		abItem[244];
};

struct SCMD_ITEMUNITEX
{
 	BYTE		bCmd;
 	BYTE		bAction;
 	BYTE		bSize;
 	BYTE		bLook;
 	DWORD		dwId;
 	BYTE		bUnitType;
 	DWORD		dwUnitId;
 	BYTE		abItem[244];
};
#pragma pack(pop)

#define ITEM_VERSION		96
#define ITEM_FLAG_RECREATE	1
#define ITEMSTestFlags(dwFlags, dwMask)	ITEMSMaskFlags(dwFlags, dwMask)
#define ITEM_UNPACK_BRIEF(ptCmd, ptInfo, nHead)	ITEMSUnpackBrief((ptCmd)->abItem, (ptCmd)->bSize - (nHead), FALSE, ptInfo)

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};

static UNIT *__fastcall ItemCreateFromMessageEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn);
static void __fastcall ItemRecountWornItems(UNIT *hUnit);
static void __fastcall ItemValidateWornItems(UNIT *hUnit);
static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce);
static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem);

static struct
{
	DWORD sgadw1010e860[2];
	DWORD sgn1010e868[1];
	DWORD sgadw1010e86c[5];
	DWORD sgn1010e880[1];
} sgtItemData =
{
	{
		0,
		2,
	},
	{
		2,
	},
	{
		0,
		1,
		4,
		2,
		6,
	},
	{
		5,
	},
};

void __fastcall ItemRemoveStatsFromUnit(UNIT *hItem, UNIT *hUnit, DWORD fForce, DWORD fClampToMax)
{
	BOOL fBroken;
	INVENTORY *hInventory;

	if (hUnit == NULL)
		return;
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		hInventory = hUnit->ptInventory;
		INVENTORYFindEquippedMatch(hInventory);
	}
#line 150
	fBroken = ITEMSDataTestFlags(hItem, 256);
	if (fBroken == FALSE || fForce != FALSE)
		StatsUnitRemoveDye(hUnit, hItem);
	if (fClampToMax != FALSE)
		StatsUnitClampToMax(hUnit);
}

__inline BOOL __fastcall ItemTestSkillUsable(UNIT *hUnit, SKILL *hSkill)	/* FIT: `__inline`, so that no copy is left; the word is chosen for the fold order, external fits as well */
{
	switch (PlrSkillsTestUsable(hUnit, hSkill))
	{
	case 2:
	case 7:
		return FALSE;
	default:
		return TRUE;
	}
}

BOOL ItemTestWearable(UNIT *hUnit, UNIT *hItem)	/* FIT: the word (external): inline fits as well, in 1.10 and in 1.14d */
{
	INVENTORY *hInventory;
	UNIT *hWeapon;
	BOOL fWearable;

	fWearable = ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0);
	if (fWearable != FALSE && ITEMSGetQuiver(hItem) != 0)
	{
		hInventory = hUnit->ptInventory;
		hWeapon = INVENTORYGetLocSlot(hInventory, 4);
		if (hWeapon == hItem)
			hWeapon = INVENTORYGetLocSlot(hInventory, 5);
		if (hWeapon == NULL || ITEMSIsA(hWeapon, ITEMSGetQuiver(hItem)) == FALSE)
			fWearable = FALSE;
	}
	return fWearable;
}

static __inline void ItemPlayDropSound(UNIT *hItem)
{
	int nDelay;
	int nSound;
	DWORD dwInst;

	nDelay = 12;
	nSound = ItemGetDropSound(hItem, &nDelay);
	SoundInstCreateOrReuse(216, hItem, 0, 0, 0);
	if (nSound > 0)
	{
		dwInst = SoundInstCreateOrReuse(nSound, hItem, nDelay, 0, 0);
		if (dwInst != 0)
			SoundInstSetVolume(dwInst, 180);
	}
}

void __fastcall ItemChangeMode(UNIT *ptUnit, GAMEROOM *hRoom, int nX, int nY, int nMode, BOOL fNewItem)
{
	STATLIST *hList;

	if (nMode >= NUM_ITEMMODES)
		return;
	if ((ptUnit->dwMode == 5 || ptUnit->dwMode == 3) && nMode != 5 && nMode != 3)
		UnitClearCollision(ptUnit);
	ptUnit->dwMode = nMode;
	UnitRoomLeave(ptUnit);
	switch (ptUnit->dwMode)
	{
	case 5:
		UnitInitPosition(ptUnit, hRoom, nX, nY);
		UnitSetCollision(ptUnit, hRoom, nX, nY);
		AddUnitToRoom(ptUnit, hRoom);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		UnitInitModeAnim(ptUnit);
		ItemPlayDropSound(ptUnit);
		break;
	case 3:
		UnitInitPosition(ptUnit, hRoom, nX, nY);
		UnitSetCollision(ptUnit, hRoom, nX, nY);
		AddUnitToRoom(ptUnit, hRoom);
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		UnitInitModeAnim(ptUnit);
		break;
	case 4:
		SoundInstCreateOrReuse(235, NULL, 0, 0, 0);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		break;
	case 0:
	case 1:
	case 2:
	case 6:
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		break;
	default:
		return;
	}
	ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~12) | CUNITFLAG_20;
	if (fNewItem != FALSE)
	{
		ITEMSDataSetFlags(ptUnit, 16, 1);
		StatsUnitAllocStats(ptUnit, 0, NULL, NULL);
		hList = StatsAllocList(0, 64, 0, 4, UnitGetId(ptUnit));
		StatsUnitLinkList(ptUnit, hList, TRUE);
		if (ITEMSGetTypeHasInv(ptUnit) != 0 && ptUnit->ptInventory == NULL)
			INVENTORYCreate(NULL, ptUnit);
	}
}

static int __fastcall ItemGetDropSound(UNIT *hItem, int *pnDelay)
{
	ITEMSTXT *ptItemStats;
	PTUNIQUEITEMSTXT ptUnique;
	PTSETITEMSTXT ptSetItem;
	int nSound;

	nSound = 0;
	if (pnDelay != NULL)
		*pnDelay = 12;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats != NULL && ptItemStats->dropsound > 0)
	{
		if (pnDelay != NULL && ptItemStats->dropsfxframe > 0)
			*pnDelay = ptItemStats->dropsfxframe;
		nSound = ptItemStats->dropsound;
	}
	if (ITEMSDataGetModType(hItem) == 7)
	{
		if ((int)ITEMSDataGetUniqueOrSetRow(hItem) >= 0)
		{
			ptUnique = DataTblsGetUniqueItems(ITEMSDataGetUniqueOrSetRow(hItem));
			if (ptUnique != NULL && ptUnique->dropsound > 0)
			{
				if (pnDelay != NULL && ptUnique->dropsfxframe > 0)
					*pnDelay = ptUnique->dropsfxframe;
				nSound = ptUnique->dropsound;
			}
		}
	}
	else if (ITEMSDataGetModType(hItem) == 5)
	{
		ptSetItem = DataTblsGetSetItems(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptSetItem != NULL && ptSetItem->dropsound > 0)
		{
			if (pnDelay != NULL && ptSetItem->dropsfxframe > 0)
				*pnDelay = ptSetItem->dropsfxframe;
			nSound = ptSetItem->dropsound;
		}
	}
	return nSound;
}

void __fastcall ItemDestroy(UNIT *ptUnit)
{
	GAMEROOM *hRoom;

	GfxDestroyUnitInfo(ptUnit);
	if (ITEMSGetTypeHasInv(ptUnit) != 0)
	{
		UnitDestroyInventoryItems(ptUnit, FALSE);
		INVENTORYDestroy(ptUnit->ptInventory);
		ptUnit->ptInventory = 0;
	}
	if (ghAct != NULL)
	{
		UnitClearCollision(ptUnit);
		hRoom = UnitGetPathRoom(ptUnit);
		if (UnitRoomTestUnitInRoom(hRoom, ptUnit) != FALSE)
			UnitRoomRemoveUnit(ptUnit);
	}
}

void __fastcall ItemUpdate(UNIT *ptUnit)
{
#line 840
	D2ASSERT(ptUnit);
	switch (ptUnit->dwMode)
	{
	case 5:
		if (UnitTestAnimComplete(ptUnit) != FALSE)
		{
			ptUnit->dwMode = 3;
			GfxUnitAddOverlay(ptUnit, 70, 6, 8, 0, 0, 8, 0);
		}
		else
			UnitStepAnimPos(ptUnit);
		break;
	case 3:
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		if (GfxUnitHasOverlay(ptUnit, 70) == FALSE)
			GfxUnitAddOverlay(ptUnit, 70, 6, 8, 0, 0, 8, 0);
		break;
	case 0:
	case 1:
	case 2:
	case 4:
	case 6:
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		break;
	default:
#line 866
		D2ASSERT(0);
	}
}

void __fastcall ItemOnMode(DWORD dwMode, UNIT *ptUnit, DWORD dwArg3, DWORD dwNewMode)
{
	switch (dwMode)
	{
	case 2:
		UnitSetMode(ptUnit, dwNewMode);
		if (ptUnit != NULL)
		{
			if (dwArg3 != 0)
				ptUnit->dwFlags0 |= CUNITFLAG_02;
			else
				ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		}
	}
}

static UNIT *__fastcall ItemCreateFromMessageEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	int nSize;
	BOOL fError;

	nSize = ptCmd->bSize - 8;
	if (ptInfo == NULL)
	{
		ITEMSUnpackBrief(ptCmd->abItem, nSize, FALSE, &tInfo);
		ptInfo = &tInfo;
	}
	hItem = UnitCreateById(ptCmd->dwId, ptInfo->dwClassId, wX, wY, UNIT_ITEM, ptInfo->bMode);
	ITEMSUnpackItem(hItem, ptCmd->abItem, nSize, FALSE, 0, ITEM_VERSION, &fError);
	if (fError != FALSE)
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		return NULL;
	}
	if (ITEMSMaskFlags(ptInfo->dwFlags, 2) != 0)
	{
		ITEMSDataSetFlags(hItem, 2, 0);
#line 216
		if (fOwn != FALSE && ITEMSDataTestFlags(hItem, 16) == 0)
			MsgSendCommandDword(55, ptCmd->dwId);
	}
	return hItem;
}

static UNIT *__fastcall ItemCreateFromUnitMessageEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	int nSize;
	BOOL fError;

	nSize = ptCmd->bSize - 13;
	if (ptInfo == NULL)
	{
		ITEMSUnpackBrief(ptCmd->abItem, nSize, FALSE, &tInfo);
		ptInfo = &tInfo;
	}
	hItem = UnitCreateById(ptCmd->dwId, ptInfo->dwClassId, wX, wY, UNIT_ITEM, ptInfo->bMode);
	ITEMSUnpackItem(hItem, ptCmd->abItem, nSize, FALSE, 0, ITEM_VERSION, &fError);
	if (fError != FALSE)
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		return NULL;
	}
	if (ITEMSMaskFlags(ptInfo->dwFlags, 2) != 0)
	{
		ITEMSDataSetFlags(hItem, 2, 0);
#line 254
		if (fOwn != FALSE && ITEMSDataTestFlags(hItem, 16) == 0)
			MsgSendCommandDword(55, ptCmd->dwId);
	}
	return hItem;
}

void __fastcall ItemOnSpawnEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
#line 900
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
#line 904
	if (hItem->dwMode == 3 && ITEMSDataTestFlags(hItem, 8192) != 0)
	{
		UnitSetMode(hItem, 5);
		ItemPlayDropSound(hItem);
	}
}

void __fastcall ItemOnSpawnOnCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	INVENTORY *hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hInventory = UnitGetPlayer()->ptInventory;
	if (tInfo.bMode != 4)
		return;
#line 928
	D2ASSERT(!UnitGetFromId(ptCmd->dwId, UNIT_ITEM));
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 930
	D2ASSERT(hItem);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnDropEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hItem;
	UNIT *hCursorItem;
	INVENTORY *hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hPlayer = UnitGetPlayer();
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem != NULL)
	{
		hInventory = hPlayer->ptInventory;
		hCursorItem = INVENTORYGetCursorItem(hInventory);
		if (hCursorItem != NULL && hCursorItem == hItem)
		{
			INVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
		}
		if (ITEMSMaskFlags(tInfo.dwFlags, 1) != 0)
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
		}
	}
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
#line 975
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
	ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, 5, TRUE, tInfo.bPage);
}

struct ITEMKEPTSKILLS
{
 	int			nLife;
 	int			nMana;
 	int			nStamina;
 	int			nRight;
 	int			nLeft;
 	int			nRightItem;
 	int			nLeftItem;
};

static __inline void ItemKeepSkills(UNIT *hUnit, ITEMKEPTSKILLS *ptKept)
{
	SKILL *hSkill;

	ptKept->nLife = StatsUnitGetValue(hUnit, 6, 0);
	ptKept->nMana = StatsUnitGetValue(hUnit, 8, 0);
	ptKept->nStamina = StatsUnitGetValue(hUnit, 10, 0);
	hSkill = UnitGetLeftSkill(hUnit);
	if (hSkill != NULL)
	{
		ptKept->nLeftItem = SkillsGetNodeItemId(hSkill);
#line 341
		ptKept->nLeft = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	}
	else
	{
		ptKept->nLeftItem = -1;
		ptKept->nLeft = 0;
	}
	hSkill = UnitGetRightSkill(hUnit);
	if (hSkill != NULL)
	{
		ptKept->nRightItem = SkillsGetNodeItemId(hSkill);
#line 353
		ptKept->nRight = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
	}
	else
	{
		ptKept->nRightItem = -1;
		ptKept->nRight = 0;
	}
}

static __inline void ItemRestoreSkills(UNIT *hUnit, ITEMKEPTSKILLS *ptKept)
{
	SKILL *hSkill;

	if (ptKept->nLeft != 0)
	{
		hSkill = SkillsFindByKey(hUnit, ptKept->nLeft, ptKept->nLeftItem);
		if (hSkill != NULL && hSkill != UnitGetLeftSkill(hUnit))
		{
			if (ItemTestSkillUsable(hUnit, hSkill) != FALSE)
				SkillsCacheLeftSkill(hUnit, ptKept->nLeft, ptKept->nLeftItem);
		}
	}
	if (ptKept->nRight != 0)
	{
		hSkill = SkillsFindByKey(hUnit, ptKept->nRight, ptKept->nRightItem);
		if (hSkill != NULL && hSkill != UnitGetRightSkill(hUnit))
		{
			if (ItemTestSkillUsable(hUnit, hSkill) != FALSE)
				SkillsCacheRightSkill(hUnit, ptKept->nRight, ptKept->nRightItem);
		}
	}
}

static __inline void ItemTakeOff(UNIT *hUnit, UNIT *hItem, int nLook)
{
	if (hUnit != NULL && hItem != NULL && hUnit->ptInventory != NULL)
	{
		INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
		ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, FALSE);
		GfxUnitSetTypeModesNotLoaded(hUnit, nLook);
	}
}

static __inline void ItemPutOnAgain(UNIT *hUnit, int nMode, int nLook, UNIT *hItem)
{
	INVENTORY *hInventory;
	BYTE bLoc;

	if (hUnit == NULL || hItem == NULL)
		return;
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	bLoc = ITEMSGetCategory(hItem);
	if (bLoc != 11 && bLoc != 12)
	{
		INVENTORYOfferRemoveDelta(hInventory, hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, nLook);
		if (nMode == 1 && StatsTestModifying(hItem, NULL) == NULL)
			ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
		INVENTORYOfferAddDelta(hInventory, hItem);
	}
}

static void __fastcall ItemCheckWornItems(UNIT *hUnit)
{
	ITEMKEPTSKILLS tKept;
	INVENTORY *hInventory;
	UNIT *hNode;
	UNIT *hItem;
	int nLook;
	int nTries;
	BOOL fChanged;
	BOOL fMore;
	int i;
	int j;
	int k;

	if (hUnit == NULL)
		return;
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitHasLifeBarOnly(hUnit) == 0)
		return;
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	fChanged = FALSE;
	ItemKeepSkills(hUnit, &tKept);
	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode != NULL; hNode = INVENTORYNodeGetNext(hNode))
	{
		hItem = INVENTORYNodeGetKeyA(hNode);
		if (hItem != NULL && INVENTORYNodeGetCategory(hNode) == 1 && ITEMSTestCharmActive(hItem, hUnit) != FALSE && StatsTestModifying(hItem, NULL) == NULL && ItemTestWearable(hUnit, hItem) != FALSE)
		{
			ITEMSDataSetFlags(hItem, 16384, 0);
			ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
		}
	}
	for (i = 0; i < 11; i++)
	{
		hItem = INVENTORYGetLocSlot(hInventory, i);
		if (hItem == NULL)
			continue;
#line 515
		if (ITEMSDataTestFlags(hItem, 256) != 0 && StatsTestModifying(hItem, NULL) == NULL)
			continue;
#line 520
		if (ITEMSDataTestFlags(hItem, 16384) != 0 && StatsTestModifying(hItem, NULL) == NULL)
			continue;
		if (ItemTestWearable(hUnit, hItem) != FALSE)
			continue;
		ITEMSDataSetFlags(hItem, 16384, 1);
		nLook = UnitTestEquipSlotConflict(hUnit, hItem);
		ItemTakeOff(hUnit, hItem, nLook);
		fChanged = TRUE;
	}
	nTries = 100;
	do
	{
		fMore = FALSE;
		for (j = 0; j < 11; j++)
		{
			hItem = INVENTORYGetLocSlot(hInventory, j);
			if (hItem == NULL)
				continue;
#line 550
			if (ITEMSDataTestFlags(hItem, 256) != 0)
				continue;
#line 554
			if (ITEMSDataTestFlags(hItem, 16384) == 0 && StatsTestModifying(hItem, NULL) != NULL)
				continue;
			if (ItemTestWearable(hUnit, hItem) == FALSE)
				continue;
			ITEMSDataSetFlags(hItem, 16384, 0);
			ItemPutOnAgain(hUnit, hItem->dwMode, UnitTestEquipSlotConflict(hUnit, hItem), hItem);
			fMore = TRUE;
			fChanged = TRUE;
		}
	}
	while (fMore != FALSE && nTries--);
	for (k = 0; k < 11; k++)
	{
		hItem = INVENTORYGetLocSlot(hInventory, k);
#line 583
		if (hItem != NULL && ITEMSDataGetModType(hItem) == 5 && ITEMSDataTestFlags(hItem, 256) == 0
			&& ITEMSDataTestFlags(hItem, 16384) == 0)
		{
			ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, FALSE);
			ItemAddStatsToUnit(hItem, hUnit, TRUE, FALSE);
		}
	}
	ItemRestoreSkills(hUnit, &tKept);
	if (fChanged != FALSE)
	{
		if (UnitGetType(hUnit) == UNIT_PLAYER)
		{
			GfxPlayerRevive(hUnit);
			GfxUnitLoadSet(hUnit, 0);
		}
		else
			MonsterOnMode(7, hUnit, NULL);
	}
}

static void __fastcall ItemRecountWornItems(UNIT *hUnit)
{
	ItemCheckWornItems(hUnit);
}

static inline void ItemApplyGemMods(UNIT *hItem, UNIT *hUnit)
{
	ITEMSTXT *ptItemStats;
	GEMSTXT *ptGemMods;

#line 48
	D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 50
	D2ASSERT(ptItemStats);
	ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
#line 52
	D2ASSERT(ptGemMods);
	ITEMSModsApply(2, 0, hItem, ptGemMods, ITEMSGemApplyType(hUnit), 0);
}

static inline void ItemApplyRuneMods(UNIT *hItem, UNIT *hUnit)
{
	ITEMSTXT *ptItemStats;
	GEMSTXT *ptGemMods;

#line 58
	D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
#line 60
	D2ASSERT(ptItemStats);
	ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
#line 62
	D2ASSERT(ptGemMods);
	ITEMSModsApply(5, hUnit, hItem, ptGemMods, ITEMSGemApplyType(hUnit), 0);
}

static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce)
{
	INVENTORY *hInventory;
	UNIT *hWeapon;
	BOOL fJoin;

	if (hUnit == NULL)
		return;
	if (ITEMSIsA(hItem, 20) != FALSE)
		ItemApplyGemMods(hItem, hUnit);
	else if (ITEMSIsA(hItem, 74) != FALSE)
		ItemApplyRuneMods(hItem, hUnit);
	else
		ITEMSUpdateSet(hUnit, hItem, 0, 0);
#line 72
	if (ITEMSDataTestFlags(hItem, 16384) != 0)
		return;
	if (hUnit->eType == UNIT_PLAYER)
	{
		hInventory = hUnit->ptInventory;
		hWeapon = INVENTORYFindEquippedMatch(hInventory);
		if (UnitIsBarbarian(hUnit) != FALSE)
		{
			fJoin = TRUE;
			if (hWeapon != NULL && hItem != hWeapon && ITEMSIsA(hItem, 45) != FALSE)
				fJoin = FALSE;
#line 100
			if (ITEMSDataTestFlags(hItem, 256) != 0 && fForce == FALSE)
				return;
			StatsUnitApplyDye(hUnit, hItem, fJoin);
			return;
		}
	}
#line 112
	if (ITEMSDataTestFlags(hItem, 256) != 0 && fForce == FALSE)
		return;
	StatsUnitApplyDye(hUnit, hItem, 1);
}

void __fastcall ItemOnGroundEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	UNIT *hPlayer;
	UNIT *hRemove;
	INVENTORY *hInventory;
	DWORD dwLoc;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem != NULL)
	{
		switch (hItem->dwMode)
		{
		case 0:
#line 1021
			D2FATAL("[UnitItemPlaceItemGroundEx] This should never happen!\n");
			break;
		case 1:
			hPlayer = UnitGetPlayer();
#line 1001
			D2ASSERT(hPlayer);
			hInventory = hPlayer->ptInventory;
			GfxPlayerRevive(hPlayer);
			INVENTORYOfferRemoveDelta(hInventory, hItem);
			GfxUnitSetTypeModesNotLoaded(hPlayer, UnitTestEquipSlotConflict(hPlayer, hItem));
			dwLoc = ITEMSGetCategory(hItem);
			INVENTORYGetEquipField(hPlayer, hInventory, &hItem, dwLoc);
			hRemove = INVENTORYRemoveItem(hInventory, hItem);
			if (hRemove != NULL)
			{
				INVENTORYClearLocSlot(hInventory, dwLoc);
				ItemRemoveStatsFromUnit(hRemove, hPlayer, FALSE, FALSE);
			}
			ItemRecountWornItems(hPlayer);
			GfxUnitLoadSet(hPlayer, 0);
		}
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	}
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
#line 1029
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
}

static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem)
{
	INVENTORY *hInventory;
	DWORD dwClassId;
	ITEMSTXT *ptRow;

	UnitSetX(hItem, wX);
	UnitSetY(hItem, wY);
	hInventory = hOwner->ptInventory;
#line 1043
	D2ASSERT(hInventory);
	if (INVENTORYAddItem(hInventory, hItem, 1) == FALSE)
		return;

	if (INVENTORYPlaceItemAt(hInventory, hItem, ClientUnitGetX(hItem), ClientUnitGetY(hItem), UnitGetInvRecordIndex(hOwner, bPage, GameIsExpansion()), 1, bPage) == FALSE)
	{
#line 1046
		ErrorManagerLog("sUnitItemInsertItemInvGridBase failed at %d in %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	if (hOwner == UnitGetPlayer())
	{
		if (bPage == 1)
			SoundInstCreateOrReuse(ItemGetSound(hItem), NULL, 0, 0, 0);
		else
		{
			INVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
		}
	}
	if (hOwner == UnitGetPlayer() && bPage == 3)
	{
		dwClassId = hItem->dwClassId;
		ptRow = ItemTblsGetItemStats(dwClassId);
		if (ptRow->code == 544502632 || ptRow->code == 540173937)
			UIInvStartCubeAnimation(ptRow->code);
	}
}

void __fastcall ItemOnToGridEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hItem;
	BYTE bPage;
	int nGrid;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hPlayer = UnitGetPlayer();
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem != NULL)
	{
		if (ITEMSMaskFlags(tInfo.dwFlags, 1) != 0)
		{
			if (INVENTORYRemoveItem(hPlayer->ptInventory, hItem) != NULL)
			{
				bPage = ITEMSDataGetPage(hItem);
				nGrid = UnitGetInvRecordIndex(hPlayer, bPage, GameIsExpansion());
#line 1108
				INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hPlayer->ptInventory, ClientUnitGetX(hItem), ClientUnitGetY(hItem), nGrid, 1, bPage);
				UIInvClearDescAndSelection();
				ItemRemoveStatsFromUnit(hItem, hPlayer, FALSE, FALSE);
			}
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
			if (hItem == NULL)
				return;
		}
		else
		{
			ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, tInfo.bMode, FALSE, tInfo.bPage);
			ITEMSDataSetFlags(hItem, -1, FALSE);
			ITEMSDataSetFlags(hItem, tInfo.dwFlags, TRUE);
		}
	}
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, TRUE);
	if (tInfo.bPage == 255)
	{
#line 1137
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	ItemAddToInventoryGrid(tInfo.wX, tInfo.wY, tInfo.bPage, hPlayer, hItem);
	if (ITEMSTestCharmActive(hItem, hPlayer) != FALSE)
		ItemAddStatsToUnit(hItem, hPlayer, 0, FALSE);
	UISendMouseMove();
	ItemDestroyStatList(hItem);
	UINPCMenuOnGridItemPut(hItem->dwId);
}

void __fastcall ItemOnGridToCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hRemove;
	INVENTORY *hInventory;
	DWORD dwGrid;
	BYTE bPage;
	char szName[512];

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hOwner = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hOwner == NULL)
		return;
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem == NULL)
	{
		if (tInfo.bPage == 1)
			UnitGetPlayer();
#line 1196
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hInventory = hOwner->ptInventory;
#line 1201
	D2ASSERT(hInventory);
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
	if (hRemove == NULL)
	{
		if (tInfo.bPage == 2 && hOwner == UnitGetPlayer())
			return;
#line 1215
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s for item %s\n", __LINE__, D2_THIS_FILE, DataTblsGetUnitName(hItem, szName));
		return;
	}
#line 1218
	D2ASSERT(hRemove == hItem);
	bPage = ITEMSDataGetPage(hItem);
	dwGrid = UnitGetInvRecordIndex(hOwner, bPage, GameIsExpansion());

	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	ItemRemoveStatsFromUnit(hItem, hOwner, FALSE, FALSE);
	if (ITEMSMaskFlags(tInfo.dwFlags, 32) == 0)
	{
		if (ITEMSMaskFlags(tInfo.dwFlags, 1) != 0)
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1236
			D2ASSERT(hItem);
		}
		else
			ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wX, tInfo.bMode, FALSE, tInfo.bPage);
		ITEMSDataSetPage(hItem, 255);
		INVENTORYSetCursorItem(hInventory, hItem);
		CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
		ItemDestroyStatList(hItem);
	}
	else
	{
		UnitDestroyById(hItem->dwId, UNIT_ITEM);
		if (hOwner == UnitGetPlayer())
		{
			if (tInfo.bPage == 1)
				SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
			else
				CursorSetHeldItem(NULL);
		}
	}
	if (hOwner == UnitGetPlayer())
		UINPCMenuOnGridItemLeft(hItem->dwId);
}

void __fastcall ItemOnWornItemsRecount(SCMD_40 *ptCmd, BOOL fClampToMax)
{
	UNIT *hUnit;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hUnit != NULL)
		ItemRecountWornItems(hUnit);
}

static void __fastcall ItemValidateWornItems(UNIT *hUnit)
{
	ItemCheckWornItems(hUnit);
}

void __fastcall ItemOnWornItemsRetest(SCMD_40 *ptCmd)
{
	UNIT *hUnit;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hUnit != NULL)
		ItemValidateWornItems(hUnit);
}

void __fastcall ItemRetestWornItems(UNIT *hUnit)
{
	ItemValidateWornItems(hUnit);
}

static inline void __fastcall ItemSetWeaponClass(UNIT *hItem, BYTE bPlace)
{
	WORD wClass;

	wClass = ITEMSGetWClassIndex(hItem);
	if (bPlace == 4)
		sgwRArmClass = wClass;
	else if (bPlace == 5)
		sgwLArmClass = wClass;
}

BOOL ItemForceToBodyLoc(INVENTORY *hInventory, UNIT *hItem, int nLoc)
{
	if (hItem == NULL)
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to insert null item into unit's body location!");
		return FALSE;
	}
	if (INVENTORYGetLocSlot(hInventory, nLoc) != NULL)
	{
		INVENTORYClearLocSlot(hInventory, nLoc);
		ErrorManagerLog("[INVENTORY ERROR] Forced an item into unit's body location!");
	}
	if (INVENTORYSetLocSlot(hInventory, hItem, nLoc) == FALSE)
	{
		ErrorManagerLog("[INVENTORY ERROR] Unable to insert item into unit's body location!");
		return FALSE;
	}
	return TRUE;
}

static __inline void __fastcall ItemDestroyWornItem(UNIT *hUnit, UNIT *hItem)
{
	UNIT *hRemove;
	INVENTORY *hInventory;
	int nLoc;

	hInventory = hUnit->ptInventory;
	nLoc = ITEMSGetCategory(hItem);
	if (nLoc == 4 || nLoc == 5)
	{
		INVENTORYOfferRemoveDelta(hInventory, hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, UnitTestEquipSlotConflict(hUnit, hItem));
		INVENTORYGetEquipField(hUnit, hInventory, &hItem, nLoc);
	}
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
	if (hRemove != NULL)
	{
		ItemRemoveStatsFromUnit(hRemove, hUnit, FALSE, FALSE);
		INVENTORYClearLocSlot(hInventory, nLoc);
	}
	UnitDestroyById(UnitGetId(hItem), UnitGetType(hItem));
}

void __fastcall ItemOnToBodyLocEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hHandItem;
	INVENTORY *hInventory;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	if (hPlayer == NULL)
		return;
	hOwner = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hOwner == NULL)
	{
		ErrorManagerLog("UnitItemInsertItemBodyEx() invalid unit type:%d  id:%d", ptCmd->bUnitType, ptCmd->dwUnitId);
		return;
	}
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hHandItem != NULL)
	{
		if (ITEMSMaskFlags(tInfo.dwFlags, 1) != 0)
		{
			ItemDestroyWornItem(hOwner, hHandItem);
			hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
		}
		else
			ItemChangeModeAndPage(hHandItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, hOwner == hPlayer);
	if (hHandItem != NULL)
		ITEMSSetCategory(hHandItem, tInfo.bCategory);
	hInventory = hOwner->ptInventory;
	if (hInventory == NULL)
		return;
	nCategory = 3;
	if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
		nCategory = 4;
	if (INVENTORYAddItem(hInventory, hHandItem, nCategory) == FALSE)
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (ItemForceToBodyLoc(hInventory, hHandItem, tInfo.bCategory) == FALSE)
		return;
	GfxPlayerRevive(hOwner);
	if (nCategory == 3)
		INVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)UnitGetType(hOwner) < UNIT_PLAYER || (int)UnitGetType(hOwner) > UNIT_MONSTER)
		return;
	if (ptCmd->bLook == 0 || ptCmd->bLook == 1)
		GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->bLook);
	GfxUnitLoadSet(hOwner, 0);
	if (hOwner == hPlayer)
	{
		ItemSetWeaponClass(hHandItem, tInfo.bCategory);
		if (ITEMSMaskFlags(tInfo.dwFlags, 8) == 0)
		{
			INVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
		}
	}
	if (tInfo.bCategory < 11)
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
	ItemRecountWornItems(hOwner);
	ItemValidateWornItems(hOwner);
	UISendMouseMove();

	ItemDestroyStatList(hHandItem);
	UINPCMenuOnBodyItemPut(UnitGetId(hHandItem));
}

void __fastcall ItemOnSwapHandsEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hHandItem;
	INVENTORY *hInventory;
	int nOpposite;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hOwner == NULL)
		return;
	GfxPlayerRevive(hOwner);
	switch (tInfo.bCategory)
	{
	case 5:
		nOpposite = 4;
		break;
	case 12:
		nOpposite = 4;
		break;
	case 4:
		nOpposite = 5;
		break;
	case 11:
		nOpposite = 5;
		break;
	default:
		nOpposite = 0;
		break;
	}
	hRemove = NULL;
	if (nOpposite != 0)
	{
		hInventory = hOwner->ptInventory;
		hOpposite = INVENTORYGetLocSlot(hInventory, nOpposite);
#line 1500
		D2ASSERT(hOpposite);
		INVENTORYOfferRemoveDelta(hInventory, hOpposite);
		GfxUnitSetTypeModesNotLoaded(hOwner, UnitTestEquipSlotConflict(hOwner, hOpposite));
		INVENTORYGetEquipField(hOwner, hInventory, &hOpposite, nOpposite);
		hRemove = INVENTORYRemoveItem(hInventory, hOpposite);
#line 1508
		D2ASSERT(hRemove && hRemove == hOpposite);
		ItemRemoveStatsFromUnit(hRemove, hOwner, FALSE, FALSE);
		INVENTORYClearLocSlot(hInventory, nOpposite);
		GfxUnitLoadSet(hOwner, 0);
		if (hOwner == hPlayer)
		{
			UIInvClearDescAndSelection();
			if (tInfo.bCategory == 4)
				sgwRArmClass = 0;
			else if (tInfo.bCategory == 5)
				sgwLArmClass = 0;
			ItemChangeModeAndPage(hOpposite, 0, 0, 4, FALSE, tInfo.bPage);
			ITEMSSetCategory(hOpposite, 0);
			INVENTORYSetCursorItem(hInventory, hOpposite);
			CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
		}
		ItemDestroyStatList(hOpposite);
	}
	if (hRemove == NULL)
		return;
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hHandItem != NULL)
	{
		if (ITEMSMaskFlags(tInfo.dwFlags, 1) != 0)
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1541
			D2ASSERT(hHandItem);
		}
		else
			ItemChangeModeAndPage(hHandItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	ITEMSSetCategory(hHandItem, tInfo.bCategory);
	nCategory = 3;
	if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
		nCategory = 4;
	if (INVENTORYAddItem(hInventory, hHandItem, nCategory) == FALSE)
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (ItemForceToBodyLoc(hInventory, hHandItem, tInfo.bCategory) == FALSE)
		return;
	INVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->bLook == 0 || ptCmd->bLook == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->bLook);
		GfxUnitLoadSet(hOwner, 0);
		ItemSetWeaponClass(hHandItem, tInfo.bCategory);
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner);
		ItemValidateWornItems(hOwner);
		UISendMouseMove();
	}
	else
	{
#line 1580
		D2ASSERT(0);
	}
	ItemDestroyStatList(hHandItem);
}

void __fastcall ItemOnBodyLocToCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	INVENTORY *hInventory;
	BOOL fCursor;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hUnit == NULL)
		return;
	hInventory = hUnit->ptInventory;
#line 1607
	D2ASSERT(hInventory);
	hItem = INVENTORYGetLocSlot(hInventory, tInfo.bCategory);
	if (hItem == NULL)
		return;
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	INVENTORYGetEquipField(hUnit, hInventory, &hItem, tInfo.bCategory);
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
	INVENTORYClearLocSlot(hInventory, tInfo.bCategory);
	ITEMSUpdateSet(hUnit, hRemove, 1, 1);
	ItemRemoveStatsFromUnit(hRemove, hUnit, FALSE, FALSE);
	ItemRecountWornItems(hUnit);
	GfxUnitLoadSet(hUnit, 0);
	fCursor = FALSE;
	if (hUnit == hPlayer)
	{
		UINPCMenuOnBodyItemLeft(UnitGetId(hItem));
		UIInvClearDescAndSelection();
		if (tInfo.bCategory == 4)
			sgwRArmClass = 0;
		else if (tInfo.bCategory == 5)
			sgwLArmClass = 0;
		if (ITEMSMaskFlags(tInfo.dwFlags, 32) == 0)
		{
			if (ITEMSMaskFlags(tInfo.dwFlags, 1) != 0)
			{
				UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
				hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1641
				D2ASSERT(hItem);
			}
			else
				ItemChangeModeAndPage(hItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
			ITEMSSetCategory(hItem, 0);
			INVENTORYSetCursorItem(hInventory, hItem);
			CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
			ItemRecountWornItems(hUnit);
			ItemValidateWornItems(hUnit);
			fCursor = TRUE;
		}
	}
	else if (UnitGetFromId(ptCmd->dwId, UNIT_ITEM) == NULL)
		return;
	if (fCursor == FALSE)
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	else if (hItem != NULL)
	{
			ItemDestroyStatList(hItem);
#line 1671
			if (ITEMSDataTestFlags(hItem, 16384) != 0)
				ITEMSDataSetFlags(hItem, 16384, FALSE);
	}
}

static inline void ItemCmdBodyLocPutOnEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	INVENTORY *hInventory;
	int nCategory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hUnit == NULL)
		return;
#line 1691
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1) != 0)
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 1698
		D2ASSERT(hHandItem);
	}
	else
		ItemChangeModeAndPage(hHandItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	ITEMSSetCategory(hHandItem, ptInfo->bCategory);
	hInventory = hUnit->ptInventory;
#line 1705
	D2ASSERT(hInventory);
	nCategory = 3;
	if (ptInfo->bCategory == 11 || ptInfo->bCategory == 12)
		nCategory = 4;
	if (INVENTORYAddItem(hInventory, hHandItem, nCategory) == FALSE)
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (ItemForceToBodyLoc(hInventory, hHandItem, ptInfo->bCategory) == FALSE)
		return;
	GfxPlayerRevive(hUnit);
	INVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hUnit, 0);
	ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	ItemRecountWornItems(hUnit);
	ItemValidateWornItems(hUnit);
	ItemSetWeaponClass(hHandItem, ptInfo->bCategory);
	GfxUnitLoadSet(hUnit, 0);
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

static inline void __fastcall ItemCmdBodyLocToCursorEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	INVENTORY *hInventory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hUnit == NULL)
		return;
#line 1750
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 1752
	D2ASSERT(hInventory);
	hItem = INVENTORYGetLocSlot(hInventory, ptInfo->bCategory);
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	INVENTORYGetEquipField(hUnit, hInventory, &hItem, ptInfo->bCategory);
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 1760
	D2ASSERT(hRemove);
#line 1761
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, FALSE, FALSE);
	ITEMSUpdateSet(hUnit, hRemove, 1, 1);
	INVENTORYClearLocSlot(hInventory, ptInfo->bCategory);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1) != 0)
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 1772
			D2ASSERT(hItem);
		}
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	if (hUnit != UnitGetPlayer())
		return;
	UIInvClearDescAndSelection();
	ITEMSSetCategory(hItem, 0);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBodyLocCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	if (ITEMSMaskFlags(tInfo.dwFlags, 64) != 0)
		ItemCmdBodyLocPutOnEx(ptCmd, &tInfo);
	else if (ITEMSMaskFlags(tInfo.dwFlags, 128) != 0)
		ItemCmdBodyLocToCursorEx(ptCmd, &tInfo);
}

static inline void ItemCmdBodyLocReplaceEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hItem;
	INVENTORY *hInventory;
	int nCategory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hUnit == NULL)
		return;
#line 1849
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 1852
	D2ASSERT(hInventory);
#line 1854
	D2ASSERT(ITEMSTestFlags(ptInfo->dwFlags, ITEM_FLAG_RECREATE));
	GfxPlayerRevive(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem != NULL)
		ItemDestroyWornItem(hUnit, hItem);
	hItem = INVENTORYGetLocSlot(hInventory, ptInfo->bCategory);
	if (hItem != NULL)
		ItemDestroyWornItem(hUnit, hItem);
	hItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 1870
	D2ASSERT(hItem);
	ITEMSSetCategory(hItem, ptInfo->bCategory);
	nCategory = 3;
	if (ptInfo->bCategory == 11 || ptInfo->bCategory == 12)
		nCategory = 4;
	if (INVENTORYAddItem(hInventory, hItem, nCategory) == FALSE)
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (INVENTORYSetLocSlot(hInventory, hItem, ptInfo->bCategory) == FALSE)
		return;
	if (ptInfo->bCategory != 4 && ptInfo->bCategory != 5)
	{
		ItemRecountWornItems(hUnit);
		ItemValidateWornItems(hUnit);
	}
	else
	{
		INVENTORYOfferAddDelta(hInventory, hItem);
		GfxUnitSetAllModesLoaded(hUnit, 0);
		ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
		ItemRecountWornItems(hUnit);
		ItemValidateWornItems(hUnit);
		ItemSetWeaponClass(hItem, ptInfo->bCategory);
		GfxUnitLoadSet(hUnit, 0);
	}
	UISendMouseMove();
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBodyLocReplaceEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	ItemCmdBodyLocReplaceEx(ptCmd, &tInfo);
}

void __fastcall ItemOnStatEmptyCursorEx(SCMD_ITEMEX *ptCmd)
{
	UNIT *hItem;
	UNIT *hUnit;
	UNIT *hCursor;
	INVENTORY *hInventory;
	int nSize;
	BOOL fError;

	nSize = ptCmd->bSize - 8;
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	ITEMSUnpackItem(hItem, ptCmd->abItem, nSize, FALSE, 0, ITEM_VERSION, &fError);
	if (fError != FALSE)
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		return;
	}
	hUnit = UnitGetPlayer();
#line 1946
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 1949
	D2ASSERT(hInventory);
	if (ITEMSMaskFlags(ITEMSDataGetFlags(hItem), 8) == 0)
	{
		INVENTORYSetCursorItem(hInventory, 0);
		CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
	}
	hCursor = INVENTORYGetCursorItem(hInventory);
	if (hCursor != NULL)
		ItemDestroyStatList(hCursor);
}

void __fastcall ItemOnTradeUnitItemEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	INVENTORY *hInventory;
	DWORD dwOld;
	DWORD dwNpc;
	DWORD dwGrid;
	UNIT *hOut;
	int nCount;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	if (tInfo.bPage == 255)
	{
		ErrorManagerLog("Invalid bpage in file %s\n", D2_THIS_FILE);
		return;
	}
	if (UINPCMenuGetActiveId(&dwNpc) == 0)
		return;
	hUnit = UnitGetFromId(dwNpc, UNIT_MONSTER);
	if (hUnit == NULL)
		return;
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
	{
#line 1998
		ErrorManagerLog("NULL inventory Error at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (ptCmd->bAction == 12)
	{
		if (hItem == NULL)
			return;
		if (UINPCMenuTestStateSet() != FALSE)
			UIInvClearDescAndSelection();
		else
		{
#line 2014
			ErrorManagerLog("got delete while no menu active at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		}
		if (INVENTORYRemoveItem(hInventory, hItem) == NULL)
		{
#line 2031
			ErrorManagerLog("NULL hRemove Error of item %x at line %d of file %s\n", hItem, __LINE__, D2_THIS_FILE);
			return;
		}
		BYTE bPage = ITEMSDataGetPage(hItem);
		if (bPage == 255)
		{
#line 2038
			ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
			return;
		}
		dwGrid = UnitGetInvRecordIndex(hUnit, bPage, GameIsExpansion());
		INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, bPage);
		UISendMouseMove();
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		UINPCMenuOnNpcItemRemoved(ptCmd->dwId);
		return;
	}
	if (tInfo.bPage == 255)
	{
#line 2051
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
	}
	else
	{
		if (hItem == NULL)
		{
			hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
			ITEMSDataSetPage(hItem, tInfo.bPage);
		}
		else
		{
			dwOld = INVENTORYTestHasItem(hInventory, hItem);
			if (ITEMSMaskFlags(tInfo.dwFlags, 1) != 0)
			{
				UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
				hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
				if (hItem == NULL)
				{
#line 2073
					ErrorManagerLog("NULL Error %d at line %d of file %s\n", dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
				if (tInfo.bPage != ITEMSDataGetPage(hItem))
				{
#line 2078
					ErrorManagerLog(" Add Error page conflict %d:%d  %dat line %d of file %s\n", tInfo.bPage, ITEMSDataGetPage(hItem), dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
			}
			else
				ItemChangeModeAndPage(hItem, 0, 0, 0, FALSE, tInfo.bPage);
		}
		ITEMSDataSetPage(hItem, tInfo.bPage);
		if (INVENTORYTestPlaceAt(hInventory, hItem, tInfo.wX, tInfo.wY, UnitGetInvRecordIndex(hUnit, tInfo.bPage, GameIsExpansion()), &hOut, &nCount, tInfo.bPage) == FALSE)
			return;
		ItemAddToInventoryGrid(tInfo.wX, tInfo.wY, tInfo.bPage, hUnit, hItem);
		UINPCMenuSetTradePageRefresh(hUnit);
		ItemDestroyStatList(hItem);
	}
}

static inline void ItemCmdGridToCursorEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	INVENTORY *hInventory;
	DWORD dwGrid;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2170
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	bPage = ITEMSDataGetPage(hItem);
	hInventory = hUnit->ptInventory;
#line 2175
	D2ASSERT(hInventory);
	ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, FALSE);
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 2180
	D2ASSERT(hRemove);
#line 2181
	D2ASSERT(hRemove == hItem);
	dwGrid = UnitGetInvRecordIndex(hUnit, bPage, GameIsExpansion());
#line 2184
	INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, ptInfo->wX, ptInfo->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1) != 0)
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hItem = ItemCreateFromMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 2191
		D2ASSERT(hItem);
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

static inline void ItemCmdCursorToGridEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	INVENTORY *hInventory;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2116
	D2ASSERT(hUnit);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1) != 0)
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 2124
		D2ASSERT(hHandItem);
	}
	else
		ItemChangeModeAndPage(hHandItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	hInventory = hUnit->ptInventory;
#line 2132
	D2ASSERT(hInventory);
	UnitSetX(hHandItem, ptInfo->wX);
	UnitSetY(hHandItem, ptInfo->wY);
	if (INVENTORYAddItem(hInventory, hHandItem, 1) == FALSE)
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	bPage = ITEMSDataGetPage(hHandItem);
	if (ptInfo->bPage == 255)
	{
#line 2145
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	if (INVENTORYPlaceItemAt(hInventory, hHandItem, ClientUnitGetX(hHandItem), ClientUnitGetY(hHandItem), UnitGetInvRecordIndex(hUnit, bPage, GameIsExpansion()), 1, bPage) == FALSE)
	{
#line 2150
		D2ASSERT(0);
	}
	if (ITEMSTestCharmActive(hHandItem, hUnit) != FALSE)
		ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

void __fastcall ItemOnGridCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem == NULL)
		return;
	if (UnitGetMode(hItem) == 0)
		ItemCmdGridToCursorEx(ptCmd, &tInfo);
	else if (UnitGetMode(hItem) == 4)
		ItemCmdCursorToGridEx(ptCmd, &tInfo);
}

static void __fastcall ItemChangeModeAndPage(UNIT *ptItem, WORD wX, WORD wY, int nMode, BOOL fRoom, BYTE bPage)
{
	GAMEROOM *hRoom;

#line 172
	D2ASSERT(ptItem);
	hRoom = NULL;
	if (fRoom != FALSE)
	{
		if (wX != 0 || wY != 0)
			hRoom = UnitFindRoom(wX, wY);
	}
	ItemChangeMode(ptItem, hRoom, wX, wY, nMode, FALSE);
	ITEMSDataSetPage(ptItem, bPage);
}

void __fastcall ItemOnToBeltEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	INVENTORY *hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 2243
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem != NULL)
		ItemChangeModeAndPage(hItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, TRUE);
	UnitSetX(hItem, tInfo.wX);
	UnitSetY(hItem, tInfo.wY);
	hInventory = hUnit->ptInventory;
#line 2259
	D2ASSERT(hInventory);
	if (INVENTORYAddItem(hInventory, hItem, 2) != FALSE)
		INVENTORYPlaceBeltItem(hInventory, hItem, ClientUnitGetX(hItem));
	if (ITEMSTestCharmActive(hItem, hUnit) != FALSE)
		ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
	if (tInfo.dwFlags & 1024)
		ITEMSDataSetFlags(hItem, 1024, 1);
	INVENTORYSetCursorItem(hInventory, 0);
	CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
	UIPanelSetBeltBoxHasItem(ClientUnitGetX(hItem), 1);
	UISendMouseMove();
	ItemDestroyStatList(hItem);
	UINPCMenuOnBeltItemPut(hItem->dwId);
}

void __fastcall ItemOnBeltToCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hBeltItem;
	UNIT *hRemove;
	INVENTORY *hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 2304
	D2ASSERT(hUnit);
	hBeltItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	hInventory = hUnit->ptInventory;
#line 2309
	D2ASSERT(hInventory);
	hRemove = INVENTORYRemoveItem(hInventory, hBeltItem);
	if (hRemove == NULL)
		return;
#line 2318
	D2ASSERT(hRemove == hBeltItem);
	INVENTORYClearBeltSlot(hInventory, tInfo.wX);
	UIPanelResetBeltHover();
	UIPanelSetBeltBoxHasItem(tInfo.wX, 0);
	ItemRemoveStatsFromUnit(hBeltItem, hUnit, FALSE, FALSE);
	if (ITEMSMaskFlags(tInfo.dwFlags, 32) == 0)
	{
		ItemChangeModeAndPage(hBeltItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
		INVENTORYSetCursorItem(hInventory, hBeltItem);
		CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
		ItemDestroyStatList(hBeltItem);
		return;
	}
	UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	CursorSetHeldItem(NULL);
}

static __inline void ItemCmdCursorToBeltEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	INVENTORY *hInventory;
	int nMode;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2347
	D2ASSERT(hUnit);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hHandItem == NULL)
		return;
	bPage = ptInfo->bPage;
	nMode = ptInfo->bMode;
	ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	hInventory = hUnit->ptInventory;
#line 2359
	D2ASSERT(hInventory);
	UnitSetX(hHandItem, ptInfo->wX);
	UnitSetY(hHandItem, ptInfo->wY);
	if (ITEMSIsA(hHandItem, 13) != FALSE)
		ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	if (INVENTORYAddItem(hInventory, hHandItem, 2) != FALSE)
	{
		if (INVENTORYPlaceBeltItem(hInventory, hHandItem, ClientUnitGetX(hHandItem)) == FALSE)
		{
#line 2372
			D2ASSERT(0);
		}
	}
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

static inline void ItemCmdBeltToCursorEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	INVENTORY *hInventory;
	int nMode;
	BYTE bPage;

	hUnit = UnitGetPlayer();
	if (hUnit == NULL)
		return;
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem == NULL)
		return;
	hInventory = hUnit->ptInventory;
#line 2401
	D2ASSERT(hInventory);
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 2403
	D2ASSERT(hRemove);
#line 2404
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, FALSE);
	INVENTORYClearBeltSlot(hInventory, ptInfo->wX);
	bPage = ptInfo->bPage;
	nMode = ptInfo->bMode;
	ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBeltCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem == NULL)
		return;
	if (UnitGetMode(hItem) == 2)
		ItemCmdBeltToCursorEx(ptCmd, &tInfo);
	else if (UnitGetMode(hItem) == 4)
		ItemCmdCursorToBeltEx(ptCmd, &tInfo);
}

DWORD __fastcall ItemGetSound(UNIT *hItem)
{
	return ItemGetDropSound(hItem, NULL);
}

DWORD __fastcall ItemGetSoundRemapped(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	PTUNIQUEITEMSTXT ptUnique;
	PTSETITEMSTXT ptSetItem;
	int nSound;

	nSound = 0;
	ptItemStats = ItemTblsGetItemStats(UnitGetClass(hItem));
	if (ptItemStats != NULL && ptItemStats->dropsound > 0)
		nSound = ptItemStats->usesound;
	if (ITEMSDataGetModType(hItem) == 7)
	{
		ptUnique = DataTblsGetUniqueItems(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptUnique != NULL && ptUnique->dropsound > 0)
			nSound = ptUnique->usesound;
	}
	else if (ITEMSDataGetModType(hItem) == 5)
	{
		ptSetItem = DataTblsGetSetItems(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptSetItem != NULL && ptSetItem->dropsound > 0)
			nSound = ptSetItem->usesound;
	}
	return nSound;
}

DWORD __fastcall ItemSetWeaponClassesNone(void)
{
	sgwRArmClass = 0;
	sgwLArmClass = 0;
	return 0;
}

BOOL __fastcall ItemSetCharges(UNIT *hItem, int nSkill, int nLevel, int nCharges)
{
	STATLIST *hList;
	UNIT *hNode;
	int nLayer;
	int nValue;

	nLayer = (nSkill << sgptDataTables->nStuffBits) + (sgptDataTables->nStuffMask & nLevel);
	for (hList = StatsFindListByMask(hItem, 64); hList != NULL; hList = (STATLIST *)StatsGetNextListWithFlag(hList, 64))
	{
		nValue = StatsListGetValueA(hList, 204, nLayer);
		if (nValue != 0)
		{
			nValue >>= 8;
			if (nValue <= 0 || nValue > 255)
				return FALSE;
			nCharges = min(max(nCharges, 0), nValue);
			StatsListSetValueForUnitB(hList, 204, (nValue << 8) + (nCharges & 255), nLayer, hItem);
			return TRUE;
		}
	}
	if (hItem->ptInventory == NULL)
		return FALSE;
	for (hNode = INVENTORYGetCategoryListHead(hItem->ptInventory); hNode != NULL; hNode = INVENTORYNodeGetNext(hNode))
	{
		UNIT *hChild = INVENTORYNodeGetKeyA(hNode);
		if (ItemSetCharges(hChild, nSkill, nLevel, nCharges) != FALSE)
			return TRUE;
	}
	return FALSE;
}

void __fastcall ItemOnStat(DWORD dwItemId, BYTE bSet, int nStat, int nValue, WORD wLayer)
{
	UNIT *hItem;

	hItem = UnitGetFromId(dwItemId, UNIT_ITEM);
	if (hItem == NULL)
		return;
	if (nStat == 204)
	{
		if (UnitGetPlayer() != NULL)
			ItemSetCharges(hItem, wLayer >> sgptDataTables->nStuffBits, sgptDataTables->nStuffMask & wLayer, nValue & 255);
	}
	else
	{
		if (bSet == 1)
			StatsUnitSetValue(hItem, nStat, nValue, 0);
		if (UnitGetPlayer() != NULL)
		{
			if (nStat != 70)
				ItemValidateWornItems(UnitGetPlayer());
			else if (nValue > 0)
			{
#line 2572
				if (ITEMSDataTestFlags(hItem, 4) != 0)
					ITEMSDataSetFlags(hItem, 4, FALSE);
#line 2576
				if (ITEMSDataTestFlags(hItem, 16384) != 0)
					ITEMSDataSetFlags(hItem, 16384, FALSE);
			}
		}
	}
}

void __fastcall ItemOnCursorFlag(SCMD_38 *ptCmd)
{
	UNIT *hItem;
	DWORD i;

	if (ptCmd->wSkillId != 65535)
	{
		for (i = 0; i < sgtItemData.sgn1010e868[0]; i++)
		{
			if (ptCmd->bSpellIcon == sgtItemData.sgadw1010e860[i] && UIGetStateUnchecked(1) == FALSE)
			{
				UIChangeState(1, 0, 0);
				break;
			}
		}
		hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
		if (hItem != NULL)
			CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
		return;
	}
	if (ptCmd->bSpellIcon == 255)
	{
		hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
		if (hItem != NULL)
		{
			ITEMSDataSetFlags(hItem, 4, 0);
			ItemDestroyStatList(hItem);
		}
		CursorSetHeldItem(NULL);
		return;
	}
	for (i = 0; i < sgtItemData.sgn1010e868[0]; i++)
	{
		if (ptCmd->bSpellIcon == sgtItemData.sgadw1010e860[i] && UIGetStateUnchecked(1) == FALSE)
			UIChangeState(1, 0, 0);
	}
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem != NULL)
	{
		ITEMSDataSetFlags(hItem, 4, 1);
		CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
	}
}

void __fastcall ItemOnFlag(SCMD_39 *ptCmd)
{
	UNIT *hItem;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem != NULL)
		ITEMSDataSetFlags(hItem, ptCmd->dwMask, ptCmd->dwSet);
}

void __fastcall ItemOnBodyLocToGridEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	INVENTORY *hInventory;
	DWORD dwGrid;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hUnit == NULL)
		return;
	dwGrid = UnitGetInvRecordIndex(hUnit, 0, GameIsExpansion());
	hInventory = hUnit->ptInventory;
#line 2683
	D2ASSERT(hInventory);
	hItem = INVENTORYGetLocSlot(hInventory, tInfo.bCategory);
#line 2685
	D2ASSERT(hItem);
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	INVENTORYGetEquipField(hUnit, hInventory, &hItem, tInfo.bCategory);
	hRemove = INVENTORYRemoveItem(hInventory, hItem);
#line 2691
	D2ASSERT(hRemove);
#line 2692
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, FALSE, FALSE);
	ITEMSUpdateSet(hUnit, hRemove, 1, 1);
	ItemDestroyStatList(hRemove);
	INVENTORYClearLocSlot(hInventory, tInfo.bCategory);
	GfxUnitLoadSet(hUnit, 0);
	if (ITEMSMaskFlags(tInfo.dwFlags, 1) != 0)
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 2705
			D2ASSERT(hItem);
		}
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	if (hUnit != UnitGetPlayer())
		return;
	UIInvClearDescAndSelection();
	if (tInfo.bCategory == 4)
		sgwRArmClass = 0;
	else if (tInfo.bCategory == 5)
		sgwLArmClass = 0;
	if (INVENTORYPlaceItemAt(hInventory, hItem, tInfo.wX, tInfo.wY, dwGrid, 1, 0) != FALSE)
	{
		if (INVENTORYAddItem(hInventory, hItem, 1) != FALSE)
		{
			ITEMSSetCategory(hItem, 0);
			INVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
		}
		else
		{
			ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
			return;
		}
	}
	else
	{
#line 2737
		D2WARNMSG("Unable to insert item in grid");
	}
	ItemRecountWornItems(hUnit);
	ItemValidateWornItems(hUnit);
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnCursorItemFree(SCMD_3B *ptCmd)
{
	UNIT *hUnit;
	UNIT *hCursor;
	INVENTORY *hInventory;
	DWORD dwId;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hUnit == NULL || hUnit != UnitGetPlayer())
		return;
	hInventory = hUnit->ptInventory;
	hCursor = INVENTORYGetCursorItem(hInventory);
	if (hCursor == NULL)
		return;
	dwId = hCursor->dwId;
	INVENTORYSetCursorItem(hInventory, 0);
	CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
	UnitDestroyById(dwId, hCursor->eType);
	UINPCMenuOnCursorItemFreed(dwId);
}

void __fastcall ItemOnToCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	INVENTORY *hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 2782
	D2ASSERT(hUnit);
	if (UnitGetFromId(ptCmd->dwId, UNIT_ITEM) != NULL)
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	hInventory = hUnit->ptInventory;
#line 2789
	D2ASSERT(hInventory);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemOnToSocketEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	INVENTORY *hInventory;
	INVENTORY *hCtrlInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hUnit == NULL)
		return;
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem != NULL)
		ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, tInfo.bMode, FALSE, tInfo.bPage);
	else
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	hInventory = hUnit->ptInventory;
#line 2822
	D2ASSERT(hInventory);
	if (INVENTORYAddItem(hInventory, hItem, 1) != FALSE)
	{
		if (ITEMSMaskFlags(tInfo.dwFlags, 8) == 0)
		{
			hCtrlInventory = UnitGetPlayer()->ptInventory;
#line 2828
			D2ASSERT(hCtrlInventory);
			INVENTORYSetCursorItem(hCtrlInventory, 0);
			CursorSetHeldItem(INVENTORYGetCursorItem(hCtrlInventory));
		}
		ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
	}
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnGridToBodyLocEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hUnit;
	UNIT *hGridItem;
	UNIT *hRemove;
	INVENTORY *hInventory;
	DWORD dwGrid;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hUnit == NULL)
		return;
	hInventory = hUnit->ptInventory;
#line 2889
	D2ASSERT(hInventory);
	hGridItem = NULL;
	if (hUnit == hPlayer)
	{
		hGridItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
		if (hGridItem == NULL)
			return;
		hRemove = INVENTORYRemoveItem(hInventory, hGridItem);
#line 2901
		D2ASSERT(hGridItem == hRemove);
		dwGrid = UnitGetInvRecordIndex(hUnit, 0, GameIsExpansion());
#line 2903
		INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, 0);
		UIInvClearDescAndSelection();
		UISendMouseMove();
	}
	if (ITEMSMaskFlags(tInfo.dwFlags, 1) != 0)
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hGridItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 2911
		D2ASSERT(hGridItem);
	}
	else if (hGridItem == NULL)
	{
		hGridItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 2917
		D2ASSERT(hGridItem);
	}
	else
		ItemChangeModeAndPage(hGridItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	ITEMSSetCategory(hGridItem, tInfo.bCategory);
	nCategory = 3;
	if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
		nCategory = 4;
	if (INVENTORYAddItem(hInventory, hGridItem, nCategory) == FALSE)
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (ItemForceToBodyLoc(hInventory, hGridItem, tInfo.bCategory) == FALSE)
		return;
	GfxPlayerRevive(hUnit);
	INVENTORYOfferAddDelta(hInventory, hGridItem);
	GfxUnitLoadSet(hUnit, 0);
	ItemAddStatsToUnit(hGridItem, hUnit, 0, FALSE);
	ItemRecountWornItems(hUnit);
	ItemValidateWornItems(hUnit);
	ItemDestroyStatList(hGridItem);
}

/* STAND-IN: dead function (1.14d has it without a caller, 004c2150; in the image until 1.06b): the only user of the list */
DWORD __fastcall ItemCalcFourIfListed(DWORD dwValue)
{
	DWORD i;

	for (i = 0; i < sgtItemData.sgn1010e880[0]; i++)
		if (dwValue == sgtItemData.sgadw1010e86c[i])
			return 4;
	return 3;
}

UNIT *__fastcall ItemOnRemakeEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hGridItem;
	UNIT *hBeltItem;
	UNIT *hHandItem;
	INVENTORY *hInventory;
	DWORD dwGrid;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hUnit == NULL)
		return NULL;
	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return NULL;
	hItem = NULL;
	if (hUnit->eType != UNIT_PLAYER)
		return NULL;
	if (hUnit == hPlayer && tInfo.bMode == 0)
	{
		UNIT *hRemove;

		hGridItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
		if (hGridItem != NULL)
		{
			hRemove = INVENTORYRemoveItem(hInventory, hGridItem);
#line 3013
			D2ASSERT(hRemove == hGridItem);
			ItemRemoveStatsFromUnit(hRemove, hUnit, FALSE, FALSE);
			UnitDestroyById(UnitGetId(hGridItem), UnitGetType(hGridItem));
		}
		UIInvClearDescAndSelection();
		dwGrid = UnitGetInvRecordIndex(hUnit, tInfo.bPage, GameIsExpansion());
#line 3020
		INVENTORYRemoveItemAt((DWORD)D2_THIS_FILE, __LINE__, hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, tInfo.bPage);
		if (tInfo.bPage == 255)
		{
#line 3024
			ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
			return NULL;
		}
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
		ItemAddToInventoryGrid(tInfo.wX, tInfo.wY, tInfo.bPage, hUnit, hItem);
		if (ITEMSTestCharmActive(hItem, hUnit) != FALSE)
			ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
		UISendMouseMove();
	}
	else if (tInfo.bMode == 1)
	{
		UNIT *hRemove;
		UNIT *hBodyItem;

		hBodyItem = INVENTORYGetLocSlot(hInventory, tInfo.bCategory);
		GfxPlayerRevive(hUnit);
		if (hBodyItem == NULL)
			return NULL;
		INVENTORYOfferRemoveDelta(hInventory, hBodyItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
		INVENTORYGetEquipField(hUnit, hInventory, &hBodyItem, tInfo.bCategory);
		hRemove = INVENTORYRemoveItem(hInventory, hBodyItem);
#line 3052
		D2ASSERT(hRemove == hBodyItem);
		ItemRemoveStatsFromUnit(hRemove, hUnit, FALSE, FALSE);
		ITEMSUpdateSet(hUnit, hRemove, 1, 1);
		INVENTORYClearLocSlot(hInventory, tInfo.bCategory);
		GfxUnitLoadSet(hUnit, 0);
		UnitDestroyById(UnitGetId(hBodyItem), UnitGetType(hBodyItem));
		hBodyItem = NULL;
		if (hUnit == hPlayer)
		{
			UIInvClearDescAndSelection();
			if (tInfo.bCategory == 4)
				sgwRArmClass = 0;
			else if (tInfo.bCategory == 5)
				sgwLArmClass = 0;
		}
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
		ITEMSSetCategory(hItem, tInfo.bCategory);
		nCategory = 3;
		if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
			nCategory = 4;
		if (INVENTORYAddItem(hInventory, hItem, nCategory) == FALSE)
		{
			ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
			return NULL;
		}
		if (ItemForceToBodyLoc(hInventory, hItem, tInfo.bCategory) == FALSE)
			return NULL;
		INVENTORYOfferAddDelta(hInventory, hItem);
		GfxUnitSetAllModesLoaded(hUnit, 0);
		if (ptCmd->bLook == 0 || ptCmd->bLook == 1)
			GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
		GfxUnitLoadSet(hUnit, 0);
		if (hUnit == hPlayer)
		{
			ItemSetWeaponClass(hItem, tInfo.bCategory);
			if (ITEMSMaskFlags(tInfo.dwFlags, 8) == 0)
			{
				INVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
			}
		}
		ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
		ItemRecountWornItems(hUnit);
		ItemValidateWornItems(hUnit);
		UISendMouseMove();
	}
	else if (hUnit == hPlayer && tInfo.bMode == ITEM_MODE_INVBELT)
	{
		UNIT *hRemove;

		hBeltItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
		if (hBeltItem != NULL)
		{
			hRemove = INVENTORYRemoveItem(hInventory, hBeltItem);
#line 3114
			D2ASSERT(hRemove == hBeltItem);
			INVENTORYClearBeltSlot(hInventory, ClientUnitGetX(hBeltItem));
			UIPanelSetBeltBoxHasItem(ClientUnitGetX(hBeltItem), 0);
			ItemRemoveStatsFromUnit(hBeltItem, hUnit, FALSE, FALSE);
			UnitDestroyById(UnitGetId(hBeltItem), UnitGetType(hBeltItem));
		}
		UIPanelResetBeltHover();
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 3125
		D2ASSERT(tInfo.bMode == ITEM_MODE_INVBELT);
		UnitSetX(hItem, tInfo.wX);
		UnitSetY(hItem, tInfo.wY);
		if (INVENTORYAddItem(hInventory, hItem, 2) != FALSE)
		{
			if (INVENTORYPlaceBeltItem(hInventory, hItem, ClientUnitGetX(hItem)) == FALSE)
			{
				MsgSendEndGameAndLeave();
				ClientSetExitOnReturn(FALSE);
				GameSetLeaveSent(TRUE);
				GameSetLeave();
#line 3135
				ErrorManagerLog("Unable to insert item in belt at %d in %s.  Quitting game", __LINE__, D2_THIS_FILE);
			}
			if (ITEMSTestCharmActive(hItem, hUnit) != FALSE)
				ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
			UIPanelSetBeltBoxHasItem(ClientUnitGetX(hItem), 1);
			UISendMouseMove();
			if (ITEMSMaskFlags(tInfo.dwFlags, 1024) != 0)
				GfxUnitAddOverlay(hItem, 70, 2, 0, 0, 0, 0, 0);
		}
		else
		{
#line 3155
			D2FATAL("[RECREATE ITEM BELT] Could not add to inventory!");
		}
	}
	else if (hUnit == hPlayer && tInfo.bMode == 4)
	{
		UIPanelResetBeltHover();
		hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
		if (hHandItem != NULL)
			UnitDestroyById(UnitGetId(hHandItem), UnitGetType(hHandItem));
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
		UnitSetX(hItem, tInfo.wX);
		UnitSetY(hItem, tInfo.wY);
		INVENTORYSetCursorItem(hInventory, hItem);
		CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
		UISendMouseMove();
	}
	if (hItem != NULL)
		ItemDestroyStatList(hItem);
	return hItem;
}

void __fastcall ItemOnStatListFree(SCMD_6F *ptCmd)
{
	UNIT *hItem;

	hItem = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hItem != NULL)
		ItemDestroyStatList(hItem);
}

void __fastcall ItemDestroyStatList(UNIT *hItem)
{
	STATLIST *hList;

#line 3212
	D2ASSERT(hItem);

	hList = StatsFindListByState(hItem, 54);
	if (hList != NULL)
	{
		StatsUnitSetActiveStateBit(hItem, 54, 0);
		StatsUnitUnlinkList(hItem, hList);
		StatsListFree(hList);
		UnitUpdateAnimRate(hItem, D2_THIS_FILE, __LINE__);
	}
}

void __fastcall ItemCreateStatList(UNIT *hItem)
{
	STATLIST *hList;

	hList = StatsFindListByState(hItem, 54);
	if (hList == NULL)
	{
		hList = StatsAllocList(0, 2, 12, UnitGetType(hItem), UnitGetId(hItem));
		StatsSetListState(hList, 54);
		StatsSetListRemoveCallback(hList, ItemOnStatListCallback);
		return;
	}
	StatsSetListState(hList, 54);
}

static void __fastcall ItemOnStatListCallback(UNIT *ptUnit, DWORD dwState, STATLIST *hList)
{
	StatsUnitSetActiveStateBit(ptUnit, dwState, 0);
}

BOOL __fastcall ItemTestStatListOrPlayerState(UNIT *hUnit)
{
	UNIT *hPlayer;

	if (StatsFindListByMask(hUnit, 2) != NULL)
		return TRUE;
	hPlayer = UnitGetPlayer();
	if (hPlayer != NULL && StatsGetState(hPlayer, 54) != 0)
		return TRUE;
	return FALSE;
}

void __fastcall ItemOnUsable(SCMD_70 *ptCmd)
{
	UNIT *hItem;
	UNIT *hUnit;
	int nLook;
	int nMode;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem == NULL)
		return;
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	if (hUnit == NULL)
		return;
	nLook = UnitTestEquipSlotConflict(hUnit, hItem);
	nMode = hItem->dwMode;
	if (ptCmd->dwAction == 256)
	{
		ITEMSDataSetFlags(hItem, 256, ptCmd->dwFlagValue);
		GfxPlayerRevive(hUnit);
		ItemTakeOff(hUnit, hItem, nLook);
		GfxUnitLoadSet(hUnit, 0);
		ITEMSUpdateSet(hUnit, hItem, 1, 1);
		ItemValidateWornItems(hUnit);
	}
	else if (ptCmd->dwAction == 512)
	{
		ITEMSDataSetFlags(hItem, 256, 0);
		ItemPutOnAgain(hUnit, nMode, nLook, hItem);
		ITEMSUpdateSet(hUnit, hItem, 0, 0);
		ItemValidateWornItems(hUnit);
	}
}

void __fastcall ItemOnRemakeOnCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hNewItem;
	INVENTORY *hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (hUnit == NULL)
		return;
	UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	hNewItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 3327
	D2ASSERT(hNewItem);
	StatsUnitSetValue(hNewItem, 70, 1, 0);
	hInventory = hUnit->ptInventory;
	INVENTORYSetCursorItem(hInventory, hNewItem);
	CursorSetHeldItem(INVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemRemoveWornItems(UNIT *ptUnit)
{
	UNIT *hInvItem;
	UNIT *hRemove;
	INVENTORY *hInventory;
	UNIT *hNode;
	UNIT *hNext;

	if (ptUnit == NULL)
		return;
	hInventory = ptUnit->ptInventory;
	if (hInventory == NULL)
		return;
	for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode != NULL; hNode = hNext)
	{
		hNext = INVENTORYNodeGetNext(hNode);
		hInvItem = INVENTORYNodeGetKeyA(hNode);
#line 3353
		D2ASSERT(hInvItem);
		if (INVENTORYNodeGetCategory(hNode) != 3 && (INVENTORYNodeGetCategory(hNode) != 1 || ITEMSTestCharmActive(hInvItem, ptUnit) == FALSE))
			continue;
		GfxPlayerRevive(ptUnit);
		INVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = INVENTORYRemoveItem(hInventory, hInvItem);
#line 3364
		D2ASSERT(hRemove);
#line 3365
		D2ASSERT(hRemove == hInvItem);
		if (INVENTORYNodeGetCategory(hNode) == 3)
			INVENTORYClearLocSlot(hInventory, INVENTORYFindSlotIndex(hInventory, hInvItem));
		ITEMSUpdateSet(ptUnit, hRemove, 1, 1);
		ItemRemoveStatsFromUnit(hRemove, ptUnit, FALSE, FALSE);
		ItemRecountWornItems(ptUnit);
	}
	INVENTORYSoftReset(hInventory);
}
