#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\Item.cpp"
#define D2RE_NO_PROGRAM_NEW
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

static WORD sgwRArmClass;
static WORD sgwLArmClass;

static void __fastcall ItemSetLightColor(UNIT *ptUnit);
void __fastcall ItemDestroyStatList(UNIT *hItem);
void __fastcall ItemOnStatListCallback(UNIT *ptUnit, DWORD dwState);

#define NUM_ITEMMODES		7
#define MAX_CHOOSE_LIST		512
#define NUM_ITEMSETS		18
#define ITEM_MODE_INVBELT	2
#define ITEMMODTYPE_ANY		0

#define ITEMSDataGetModType(hItem)   \
	D2CommonITEMSDataGetModTypeRaw((DWORD)(hItem))
#define ITEMSIsWeapon(hItem)	D2CommonITEMSIsWeapon(hItem)
#define UnitGetType(hUnit)	((hUnit)->eType)

#define ITEM_RANDOM(ptSeed, dwMax)	((dwMax) ? D2CommonSeedRand(ptSeed, dwMax) : 0)

struct MAGICITEMMODSDATATBLDESC
{
 	int			nSize;
 	MAGICAFFIXTXT	*ptItemMods;
 	MAGICAFFIXTXT	*ptSuffixes;
 	MAGICAFFIXTXT	*ptPrefixes;
};
struct RAREITEMMODSDATATBLDESC
{
 	int			nSize;
 	RAREAFFIXTXT	*ptItemMods;
 	RAREAFFIXTXT	*ptSuffixes;
 	RAREAFFIXTXT	*ptPrefixes;
};
struct SETITEMMODSDATATBLDESC
{
 	DWORD		nSize;
 	SETITEMSTXT	*ptItemMods;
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

#define ITEM_VERSION		92
#define ITEM_FLAG_RECREATE	1
#define ITEMSTestFlags(dwFlags, dwMask)	D2CommonITEMSMaskFlags(dwFlags, dwMask)
#define ITEM_UNPACK_BRIEF(ptCmd, ptInfo, nHead)	D2CommonITEMSUnpackBrief((ptCmd)->abItem, (ptCmd)->bSize - (nHead), FALSE, ptInfo)

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};

static void __fastcall ItemSetLightColor(UNIT *ptUnit);
static void __fastcall ItemSetLightRadius(UNIT *ptUnit);
void __fastcall ItemSetListStatLights(UNIT *ptUnit, DWORD dwItem, DWORD dwClearList);
static UNIT *__fastcall ItemCreateFromMessageEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn);
static void __fastcall ItemRecountWornItems(UNIT *hUnit, BOOL fClampToMax);
static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce);
static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem);
static void __fastcall ItemDestroyWornItem(UNIT *hUnit, UNIT *hItem);
static void __fastcall ItemValidateWornItems(UNIT *hUnit, DWORD dwArg);

static struct
{
	ITEMSOUND sgatItemSound[43];
	WORD sgawNumItemSounds[4];
	ITEMSTATFN sgatStatFn[2];
	int sgnStatFns[1];
	DWORD sgadw1010e860[2];
	DWORD sgn1010e868[1];
	DWORD sgadw1010e86c[5];
	DWORD sgn1010e880[1];
} sgtItemData =
{
	{
		{ 0, 0 },
		{ 205, 12 },
		{ 206, 12 },
		{ 207, 12 },
		{ 208, 12 },
		{ 211, 12 },
		{ 212, 12 },
		{ 213, 12 },
		{ 215, 12 },
		{ 217, 12 },
		{ 218, 12 },
		{ 221, 12 },
		{ 223, 12 },
		{ 224, 12 },
		{ 225, 12 },
		{ 227, 12 },
		{ 229, 12 },
		{ 230, 12 },
		{ 231, 12 },
		{ 232, 12 },
		{ 233, 14 },
		{ 236, 12 },
		{ 237, 14 },
		{ 239, 12 },
		{ 240, 12 },
		{ 241, 12 },
		{ 243, 10 },
		{ 244, 12 },
		{ 245, 12 },
		{ 246, 12 },
		{ 247, 12 },
		{ 248, 12 },
		{ 249, 12 },
		{ 209, 12 },
		{ 210, 12 },
		{ 219, 12 },
		{ 220, 12 },
		{ 214, 12 },
		{ 226, 12 },
		{ 242, 12 },
		{ 250, 12 },
		{ 222, 12 },
		{ 234, 12 },
	},
	{
		43, 0,
		0, 0,
	},
	{
		{ 89, ItemSetLightRadius, ItemSetLightRadius },
		{ 90, ItemSetLightColor, ItemSetLightColor },
	},
	{
		2,
	},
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

static void __fastcall ItemSetLightColor(UNIT *ptUnit)
{
	DWORD dwLight = ptUnit->field_84;
	int nColor;
	BYTE bRed, bGreen, bBlue;

	if (!dwLight)
		return;
	nColor = D2CommonStatsGetTotalValue(ptUnit, 90);
	if (nColor)
	{
		bRed = (BYTE)(nColor >> 16);
		bGreen = (BYTE)(nColor >> 8);
		bBlue = (BYTE)nColor;
	}
	else
	{
		bRed = 255;
		bGreen = 255;
		bBlue = 255;
	}
	DLightMapSetColor((LIGHT *)dwLight, bRed, bGreen, bBlue);
}

static void __fastcall ItemSetLightRadius(UNIT *ptUnit)
{
	DWORD dwLight = ptUnit->field_84;
	MONSTATS *ptMonStats;
	int nRadius, nBase;

	if (!dwLight)
		return;
	if (ptUnit->eType == UNIT_PLAYER)
		nBase = 13;
	else
	{
		ptMonStats = (MONSTATS *)D2CommonMonsterTblsGetStats(ptUnit->dwClassId);
		nBase = D2CommonMonsterUnitGetBestSlotRank(ptUnit);
		if (nBase < ptMonStats->Light)
			nBase = ptMonStats->Light;
	}
	nRadius = D2CommonStatsGetTotalValue(ptUnit, 89) + nBase;
	if (nRadius < 0)
		nRadius = 0;
	DLightMapSetRadiusNow((LIGHT *)dwLight, nRadius);
}

#line 261
void __fastcall ItemSetListStatLights(UNIT *ptUnit, DWORD dwItem, DWORD dwClearList)
{
	DWORD hList;
	DWORD hOwnList;
	int nValue, nOld;
	int i, j;

	for (i = 0; i < sgtItemData.sgnStatFns[0]; i++)
	{
#line 261
		if (dwItem)
			nValue = D2CommonStatsGetTotalValue(dwItem, sgtItemData.sgatStatFn[i].nStat);
		else
		{
			hList = D2CommonStatsFindListByMask(ptUnit, 4096);
#line 227
			D2ASSERT(hList);
			nValue = D2CommonStatsListGetValueA(hList, sgtItemData.sgatStatFn[i].nStat);
		}
		if (nValue && sgtItemData.sgatStatFn[i].pfn08)
		{
			if (dwClearList)
			{
				hOwnList = D2CommonStatsFindListByMask(ptUnit, 4096);
				if (hOwnList)
				{
					for (j = 0; j < sgtItemData.sgnStatFns[0]; j++)
					{
						nOld = D2CommonStatsListGetValueA(hOwnList, sgtItemData.sgatStatFn[j].nStat);
						if (nOld)
							D2CommonStatsListAddValue(hOwnList, sgtItemData.sgatStatFn[j].nStat, -nOld);
					}
				}
			}
			sgtItemData.sgatStatFn[i].pfn08(ptUnit);
		}
	}
}

void __fastcall ItemRemoveStatsFromUnit(UNIT *hItem, UNIT *hUnit, DWORD dwArg3, DWORD dwClampToMax)
{
	DWORD hInventory;
	DWORD eUnitType;

	if (hUnit)
	{
		eUnitType = hUnit->eType;
		if (eUnitType == UNIT_PLAYER)
		{
			hInventory = hUnit->ptInventory;
			D2CommonINVENTORYFindEquippedMatch(hInventory);
		}
#line 361
		if (!D2CommonITEMSDataTestFlags(hItem, 256) || dwArg3)
			D2CommonStatsUnitRemoveDye(hUnit, hItem);
		if (dwClampToMax)
		{
			D2CommonStatsUnitClampToMax(hUnit);
			ItemSetListStatLights(hUnit, (DWORD)hItem, 0);
		}
		else
		{
			ItemSetListStatLights(hUnit, (DWORD)hItem, 0);
		}
		D2CommonSkillsUpdateItemSkills(hUnit, hItem, TRUE);
	}
}

void __fastcall ItemChangeMode(UNIT *ptUnit, DWORD hRoom, int nX, int nY, int nMode, BOOL fNewItem)
{
	ITEMSTXT *ptItemStats;
	DWORD dwArg;
	DWORD dwInst;

#line 578
	D2ASSERT(nMode < NUM_ITEMMODES);
	ptUnit->dwMode = nMode;
	D2CommonUnitRoomLeave(ptUnit);
	switch (ptUnit->dwMode)
	{
	case 5:
		D2CommonUnitInitPosition(0, ptUnit, hRoom, nX, nY);
		D2CommonUnitSetCollision(ptUnit, hRoom, nX, nY);
		D2CommonAddUnitToRoom(ptUnit, hRoom);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		D2CommonUnitInitModeAnim(ptUnit);
		ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(ptUnit->dwClassId);
		if (ptItemStats)
		{
			dwArg = sgtItemData.sgatItemSound[ptItemStats->sound].dwDelay;
			SoundInstCreateOrReuse(216, ptUnit, 0, 0, 0);
			dwInst = SoundInstCreateOrReuse(sgtItemData.sgatItemSound[ptItemStats->sound].dwSound, ptUnit, dwArg, 0, 0);
			SoundInstSetVolume(dwInst, 180);
		}
		break;
	case 3:
		D2CommonUnitInitPosition(0, ptUnit, hRoom, nX, nY);
		D2CommonUnitSetCollision(ptUnit, hRoom, nX, nY);
		D2CommonAddUnitToRoom(ptUnit, hRoom);
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		D2CommonUnitInitModeAnim(ptUnit);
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
#line 614
		D2ASSERT(0);
	}
	ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~12) | CUNITFLAG_20;
	if (fNewItem)
	{
		D2CommonITEMSDataSetFlags(ptUnit, 16, 1);
		D2CommonStatsUnitAllocStats(ptUnit, 0);
		D2CommonStatsUnitLinkList(ptUnit, D2CommonStatsAllocList(0, 64, 0, 4, ptUnit->dwId));
		if (D2CommonITEMSGetTypeHasInv(ptUnit) && !ptUnit->ptInventory)
			ptUnit->ptInventory = D2CommonINVENTORYCreate(0, ptUnit->dwId, ptUnit->eType, ptUnit->dwClassId, 1);
	}
}

void __fastcall ItemDestroy(UNIT *ptUnit)
{
	DWORD hRoom;

	GfxDestroyUnitInfo(ptUnit);
	if (D2CommonITEMSGetTypeHasInv(ptUnit))
	{
		UnitDestroyInventoryItems(ptUnit, FALSE);
		D2CommonINVENTORYDestroy(ptUnit->ptInventory);
		ptUnit->ptInventory = 0;
	}
	D2CommonStatsUnitFreeStats(ptUnit);
	if (ghAct)
	{
		D2CommonUnitClearCollision(ptUnit);
		hRoom = D2CommonUnitGetPathRoom(ptUnit);
		if (D2CommonUnitRoomTestUnitInRoom(hRoom, ptUnit))
			D2CommonUnitRoomRemoveUnit(ptUnit);
	}
}

#line 244
DWORD __fastcall ItemSetStatLights(UNIT *ptUnit, DWORD dwItem)
{
	int nValue;
	int i;

	for (i = 0; i < sgtItemData.sgnStatFns[0]; i++)
	{
		if (dwItem)
			nValue = D2CommonStatsGetTotalValue(dwItem, sgtItemData.sgatStatFn[i].nStat);
		else
			nValue = D2CommonStatsGetTotalValue(ptUnit, sgtItemData.sgatStatFn[i].nStat);
		if (nValue && sgtItemData.sgatStatFn[i].pfn04)
			sgtItemData.sgatStatFn[i].pfn04(ptUnit);
	}
	return sgtItemData.sgnStatFns[0];
}

#line 648
void __fastcall ItemUpdate(UNIT *ptUnit)
{
#line 662
	D2ASSERT(ptUnit);
	switch (ptUnit->dwMode)
	{
	case 5:
		if (D2CommonUnitTestAnimComplete(ptUnit))
		{
			ptUnit->dwMode = 3;
			GfxUnitAddOverlay(ptUnit, 70, 6, 8, 0, 0, 8, 0);
		}
		else
			D2CommonUnitStepAnimPos(ptUnit);
		break;
	case 3:
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		if (!GfxUnitHasOverlay(ptUnit, 70))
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
#line 688
		D2ASSERT(0);
	}
}

void __fastcall ItemOnMode(DWORD dwMode, UNIT *ptUnit, DWORD dwArg3, DWORD dwNewMode)
{
	switch (dwMode)
	{
	case 2:
		D2CommonUnitSetMode(ptUnit, dwNewMode);
		if (dwArg3)
			ptUnit->dwFlags0 |= CUNITFLAG_02;
		else
			ptUnit->dwFlags0 &= ~CUNITFLAG_02;
	}
}

static void __fastcall ItemChangeModeAndPage(UNIT *ptItem, WORD wX, WORD wY, int nMode, BOOL fRoom, BYTE bPage)
{
	DWORD hRoom;

#line 394
	D2ASSERT(ptItem);
	hRoom = 0;
	if (fRoom != FALSE)
	{
		if (wX != 0 || wY != 0)
			hRoom = UnitFindRoom(wX, wY);
	}
	ItemChangeMode(ptItem, hRoom, wX, wY, nMode, FALSE);
	D2CommonITEMSDataSetPage(ptItem, bPage);
}

static UNIT *__fastcall ItemCreateFromMessageEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	int nSize;

	nSize = ptCmd->bSize - 8;
	if (!ptInfo)
	{
		D2CommonITEMSUnpackBrief(ptCmd->abItem, nSize, FALSE, &tInfo);
		ptInfo = &tInfo;
	}
	hItem = UnitCreateById(ptCmd->dwId, ptInfo->dwClassId, wX, wY, UNIT_ITEM, ptInfo->bMode);
	D2CommonITEMSUnpackItem(hItem, ptCmd->abItem, nSize, FALSE, 0, ITEM_VERSION);
	if (D2CommonITEMSMaskFlags(ptInfo->dwFlags, 2))
	{
		D2CommonITEMSDataSetFlags(hItem, 2, 0);
#line 432
		if (fOwn && !D2CommonITEMSDataTestFlags(hItem, 16))
			MsgSendCommandDword(55, ptCmd->dwId);
	}
	return hItem;
}

static UNIT *__fastcall ItemCreateFromUnitMessageEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	int nSize;

	nSize = ptCmd->bSize - 13;
	if (!ptInfo)
	{
		D2CommonITEMSUnpackBrief(ptCmd->abItem, nSize, FALSE, &tInfo);
		ptInfo = &tInfo;
	}
	hItem = UnitCreateById(ptCmd->dwId, ptInfo->dwClassId, wX, wY, UNIT_ITEM, ptInfo->bMode);
	D2CommonITEMSUnpackItem(hItem, ptCmd->abItem, nSize, FALSE, 0, ITEM_VERSION);
	if (D2CommonITEMSMaskFlags(ptInfo->dwFlags, 2))
	{
		D2CommonITEMSDataSetFlags(hItem, 2, 0);
#line 464
		if (fOwn && !D2CommonITEMSDataTestFlags(hItem, 16))
			MsgSendCommandDword(55, ptCmd->dwId);
	}
	return hItem;
}

void __fastcall ItemOnSpawnEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	ITEMSTXT *ptItemStats;
	DWORD dwArg;
	DWORD dwInst;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
#line 722
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
#line 726
	if (hItem->dwMode == 3 && D2CommonITEMSDataTestFlags(hItem, 8192))
	{
		D2CommonUnitSetMode(hItem, 5);
		ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats)
		{
			dwArg = sgtItemData.sgatItemSound[ptItemStats->sound].dwDelay;
			SoundInstCreateOrReuse(216, hItem, 0, 0, 0);
			dwInst = SoundInstCreateOrReuse(sgtItemData.sgatItemSound[ptItemStats->sound].dwSound, hItem, dwArg, 0, 0);
			SoundInstSetVolume(dwInst, 180);
		}
	}
}

void __fastcall ItemOnSpawnOnCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hInventory = UnitGetPlayer()->ptInventory;
	if (tInfo.bMode != 4)
		return;
#line 750
	D2ASSERT(!UnitGetFromId(ptCmd->dwId, UNIT_ITEM));
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 752
	D2ASSERT(hItem);
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnDropEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hItem;
	UNIT *hCursorItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hPlayer = UnitGetPlayer();
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
	{
		hInventory = hPlayer->ptInventory;
		hCursorItem = (UNIT *)D2CommonINVENTORYGetCursorItem(hInventory);
		if (hCursorItem && hCursorItem == hItem)
		{
			D2CommonINVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		}
		if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
		}
	}
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
#line 797
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
	ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, 5, TRUE, tInfo.bPage);
}

static void __fastcall ItemRecountWornItems(UNIT *hUnit, BOOL fClampToMax)
{
	DWORD hInventory;
	DWORD hNode, hNext;
	UNIT *hItem;
	DWORD hSkill;
	int nLeft, nRight;
	int nLeftItem, nRightItem;

	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	nLeft = -1;
	nRight = -1;
	nLeftItem = -1;
	nRightItem = -1;
	if (hUnit->eType == UNIT_PLAYER)
	{
		hSkill = D2CommonUnitGetLeftSkill(hUnit);
		if (hSkill)
		{
			D2CommonSkillsGetNodeItemData(hSkill, &nLeftItem, 0, 0, 0);
			nLeft = D2CommonSkillsGetNodeType(hSkill);
		}
		hSkill = D2CommonUnitGetRightSkill(hUnit);
		if (hSkill)
		{
			D2CommonSkillsGetNodeItemData(hSkill, &nRightItem, 0, 0, 0);
			nRight = D2CommonSkillsGetNodeType(hSkill);
		}
	}
	for (hNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		if (D2CommonINVENTORYNodeGetCategory(hNode) == 3 && D2CommonITEMSTestEffectsActive(hItem) || D2CommonINVENTORYNodeGetCategory(hNode) == 1 && D2CommonITEMSTestCharmActive(hItem, hUnit))
		{
#line 516
			D2ASSERT(hItem);
			ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, FALSE);
		}
	}
	for (hNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		if (D2CommonINVENTORYNodeGetCategory(hNode) == 3 && D2CommonITEMSTestEffectsActive(hItem) || D2CommonINVENTORYNodeGetCategory(hNode) == 1 && D2CommonITEMSTestCharmActive(hItem, hUnit))
		{
#line 534
			D2ASSERT(hItem);
			ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
			ItemDestroyStatList(hItem);
		}
	}
	if (fClampToMax)
		D2CommonStatsUnitClampToMax(hUnit);
	if (hUnit->eType == UNIT_PLAYER)
	{
		if (nLeft != -1)
			D2CommonSkillsCacheLeftSkillRaw((DWORD)hUnit, nLeft, nLeftItem);
		if (nRight != -1)
			D2CommonSkillsCacheRightSkillRaw((DWORD)hUnit, nRight, nRightItem);
	}
}

static inline void ItemApplyGemMods(UNIT *hItem, UNIT *hUnit)
{
	ITEMSTXT *ptItemStats;
	DWORD ptGemMods;

#line 249
	D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 251
	D2ASSERT(ptItemStats);
	ptGemMods = D2CommonItemTblsGetGem(ptItemStats->gemoffset);
#line 253
	D2ASSERT(ptGemMods);
	D2CommonITEMSModsApply(2, 0, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
}

static inline void ItemApplyRuneMods(UNIT *hItem, UNIT *hUnit)
{
	ITEMSTXT *ptItemStats;
	DWORD ptGemMods;

#line 261
	D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 263
	D2ASSERT(ptItemStats);
	ptGemMods = D2CommonItemTblsGetGem(ptItemStats->gemoffset);
#line 265
	D2ASSERT(ptGemMods);
	D2CommonITEMSModsApply(5, hUnit, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
}

static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce)
{
	UNIT *hWeapon;
	BOOL fJoin;
	DWORD eUnitType;
	DWORD hInventory;

	if (!hUnit)
		return;
	if (D2CommonITEMSIsA(hItem, 20))
		ItemApplyGemMods(hItem, hUnit);
	else if (D2CommonITEMSIsA(hItem, 74))
		ItemApplyRuneMods(hItem, hUnit);
	else
		D2CommonITEMSUpdateSet(hUnit, hItem, 0, 0);
#line 276
	if (D2CommonITEMSDataTestFlags(hItem, 16384))
		return;
	eUnitType = hUnit->eType;
	if (eUnitType == UNIT_PLAYER)
	{
		hInventory = hUnit->ptInventory;
		hWeapon = (UNIT *)D2CommonINVENTORYFindEquippedMatch(hInventory);
	}
	if (eUnitType == UNIT_PLAYER && D2CommonUnitCanDualWield(hUnit))
	{
		fJoin = TRUE;
		if (hWeapon && hItem != hWeapon && D2CommonITEMSIsA(hItem, 45))
			fJoin = FALSE;
#line 304
		if (!D2CommonITEMSDataTestFlags(hItem, 256) || fForce)
			D2CommonStatsUnitApplyDye(hUnit, hItem, fJoin);
	}
#line 316
	else if (!D2CommonITEMSDataTestFlags(hItem, 256) || fForce)
		D2CommonStatsUnitApplyDye(hUnit, hItem, 1);
	ItemSetStatLights(hUnit, (DWORD)hItem);
	D2CommonSkillsUpdateItemSkills(hUnit, hItem, FALSE);
}

void __fastcall ItemOnGroundEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	UNIT *hPlayer;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwLoc;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
	{
		switch (hItem->dwMode)
		{
		case 0:
#line 844
			D2FATAL("[UnitItemPlaceItemGroundEx] This should never happen!\n");
			break;
		case 1:
			hPlayer = UnitGetPlayer();
#line 823
			D2ASSERT(hPlayer);
			hInventory = hPlayer->ptInventory;
			GfxPlayerRevive(hPlayer);
			D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
			GfxUnitSetTypeModesNotLoaded(hPlayer, D2CommonUnitTestEquipSlotConflict(hPlayer, hItem));
			dwLoc = D2CommonITEMSGetCategory(hItem);
			D2CommonINVENTORYGetEquipField(hPlayer, hInventory, &hItem, dwLoc);
			hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
			if (hRemove)
			{
#line 833
				D2ASSERT(hRemove == hItem);
				D2CommonINVENTORYClearLocSlot(hInventory, dwLoc);
				ItemRemoveStatsFromUnit(hRemove, hPlayer, FALSE, TRUE);
			}
			ItemRecountWornItems(hPlayer, TRUE);
			GfxUnitLoadSet(hPlayer, 0);
		}
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	}
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
#line 852
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
}

static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem)
{
	DWORD hInventory;
	DWORD dwGrid, dwY, dwX;
	ITEMSTXT *ptRow;

	D2CommonUnitSetX(hItem, wX);
	D2CommonUnitSetY(hItem, wY);
	hInventory = hOwner->ptInventory;
#line 866
	D2ASSERT(hInventory);
	if (!D2CommonINVENTORYAddItem(hInventory, hItem, 1))
		return;

	if (!D2CommonINVENTORYPlaceItemAt(hInventory, hItem, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), D2CommonUnitGetInvRecordIndex(hOwner, bPage), 1, bPage))
	{
#line 869
		FogErrorManagerLog("sUnitItemInsertItemInvGridBase failed at %d in %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	if (hOwner == UnitGetPlayer())
	{
		if (bPage == 1)
			SoundInstCreateOrReuse(ItemGetSound(hItem), NULL, 0, 0, 0);
		else
		{
			D2CommonINVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		}
	}
	if (hOwner == UnitGetPlayer() && bPage == 3)
	{
		ptRow = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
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
	if (hItem)
	{
		if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			if (D2CommonINVENTORYRemoveItem(hPlayer->ptInventory, hItem))
			{
				bPage = D2CommonITEMSDataGetPage(hItem);
				nGrid = D2CommonUnitGetInvRecordIndex(hPlayer, bPage);
#line 931
				D2CommonINVENTORYRemoveItemAt(hPlayer->ptInventory, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), nGrid, 1, bPage);
				UIInvClearDescAndSelection();
				if (D2CommonITEMSTestCharmActive(hItem, hPlayer))
					ItemRemoveStatsFromUnit(hItem, hPlayer, FALSE, TRUE);
			}
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
#line 939
			D2ASSERTMSG(!D2CommonINVENTORYTestHasItem(hPlayer->ptInventory, hItem), "!INVENTORYHasItemTest(UnitGetInventory(hUnit), hItem)");
			hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 942
			D2ASSERT(hItem);
		}
		else
			ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, TRUE);
	if (tInfo.bPage == 255)
	{
#line 956
		FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	ItemAddToInventoryGrid(tInfo.wX, tInfo.wY, tInfo.bPage, hPlayer, hItem);
	if (D2CommonITEMSTestCharmActive(hItem, hPlayer))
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
	DWORD hInventory;
	DWORD dwGrid;
	BYTE bPage;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hOwner = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (!hItem)
	{
		if (tInfo.bPage == 1)
			UnitGetPlayer();
#line 1009
		FogErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hInventory = hOwner->ptInventory;
#line 1014
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
	if (!hRemove)
	{
		if (tInfo.bPage == 2 && hOwner == UnitGetPlayer())
			return;
#line 1028
		FogErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s for item %s\n", __LINE__, D2_THIS_FILE, ((ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId))->name);
		return;
	}
#line 1031
	D2ASSERT(hRemove == hItem);
	bPage = D2CommonITEMSDataGetPage(hItem);
	dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, bPage);

	D2CommonINVENTORYRemoveItemAt(hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (D2CommonITEMSTestCharmActive(hItem, hOwner))
		ItemRemoveStatsFromUnit(hItem, hOwner, FALSE, TRUE);
	if (!D2CommonITEMSMaskFlags(tInfo.dwFlags, 32))
	{
		if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1052
			D2ASSERT(hItem);
		}
		else
			ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wX, tInfo.bMode, FALSE, tInfo.bPage);
		D2CommonITEMSDataSetPage(hItem, 255);
		D2CommonINVENTORYSetCursorItem(hInventory, hItem);
		CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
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
	if (hUnit)
		ItemRecountWornItems(hUnit, fClampToMax);
}

void __fastcall ItemOnWornItemsRetest(SCMD_40 *ptCmd)
{
	UNIT *hUnit;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hUnit)
		ItemValidateWornItems(hUnit, ptCmd->bField02New);
}

static inline BOOL ItemTestQuiverWeapon(DWORD hInventory, UNIT *hItem)
{
	UNIT *hWeapon;

	if (!D2CommonITEMSGetQuiver(hItem))
		return TRUE;
	hWeapon = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 4);
	if (hWeapon == hItem)
		hWeapon = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, 5);
	if (!hWeapon)
		return FALSE;
	return D2CommonITEMSIsA(hWeapon, D2CommonITEMSGetQuiver(hItem));
}

static inline void ItemDisableWorn(UNIT *hUnit, UNIT *hItem)
{
	DWORD dwLoc, dwMode;

	D2CommonITEMSDataSetFlags(hItem, 16384, 1);
	dwLoc = D2CommonUnitTestEquipSlotConflict(hUnit, hItem);
	dwMode = hItem->dwMode;
	D2CommonINVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
	if (dwMode == 1)
		ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
	GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
}

static inline void ItemEnableWorn(UNIT *hUnit, UNIT *hItem)
{
	DWORD hInv;
	DWORD dwLoc, dwMode;
	BYTE bLoc;

	D2CommonITEMSDataSetFlags(hItem, 16384, 0);
	dwLoc = D2CommonUnitTestEquipSlotConflict(hUnit, hItem);
	dwMode = hItem->dwMode;
	hInv = hUnit->ptInventory;
	bLoc = D2CommonITEMSGetCategory(hItem);
	if (bLoc != 11 && bLoc != 12)
	{
		D2CommonINVENTORYOfferRemoveDelta(hInv, hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
		if (dwMode == 1 && !D2CommonStatsTestModifying(hItem))
			ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
		D2CommonINVENTORYOfferAddDelta(hInv, hItem);
	}
}

static void __fastcall ItemValidateWornItems(UNIT *hUnit, DWORD dwArg)
{
	DWORD afRemoved[11];
	DWORD hInventory, hInv;
	DWORD hNode, hNext;
	DWORD hSkill;
	UNIT *hItem;
	DWORD dwLoc, dwMode, dwCategory;
	DWORD dwLeft, dwRight;
	int nLeftItem, nRightItem;
	int nUsed;
	BOOL fChanged;
	int nChanged;
	int nLife, nMana, nStamina;
	int nMax;
	int i;
	BYTE bLoc;

	fChanged = FALSE;
	nUsed = 0;
	if (!(hUnit->eType == UNIT_PLAYER && hUnit == UnitGetPlayer()) && !(hUnit->eType == UNIT_MONSTER && D2CommonMonsterGetDexDamageKind(hUnit)))
		return;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	nLife = D2CommonStatsUnitGetValue(hUnit, 6);
	nMana = D2CommonStatsUnitGetValue(hUnit, 8);
	nStamina = D2CommonStatsUnitGetValue(hUnit, 10);
	nLeftItem = -1;
	nRightItem = -1;
	dwLeft = 0;
	dwRight = 0;
	if (hUnit->eType == UNIT_PLAYER)
	{
		hSkill = D2CommonUnitGetLeftSkill(hUnit);
		if (hSkill)
		{
			nLeftItem = D2CommonSkillsGetNodeItemId(hSkill);
			dwLeft = D2CommonSkillsGetNodeType(hSkill);
			if (hSkill == D2CommonUnitGetSkillThirdCached(hUnit))
				nUsed = 1;
		}
		else
			dwLeft = 0;
		hSkill = D2CommonUnitGetRightSkill(hUnit);
		if (hSkill)
		{
			nRightItem = D2CommonSkillsGetNodeItemId(hSkill);
			dwRight = D2CommonSkillsGetNodeType(hSkill);
			if (hSkill == D2CommonUnitGetSkillThirdCached(hUnit))
				nUsed = 2;
		}
		else
			dwRight = 0;
	}
	for (i = 0; i < 11; i++)
	{
		afRemoved[i] = 0;
		hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, i);
#line 1221
		if (hItem && !D2CommonITEMSDataTestFlags(hItem, 256)
#line 1224
			&& (!D2CommonITEMSDataTestFlags(hItem, 16384) || D2CommonStatsTestModifying(hItem)))
		{
			afRemoved[i] = 1;
			ItemDisableWorn(hUnit, hItem);
		}
	}
	do
	{
		nChanged = 0;
		for (i = 0; i < 11; i++)
		{
			hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, i);
#line 1249
			if (hItem && !D2CommonITEMSDataTestFlags(hItem, 256)
#line 1251
				&& D2CommonITEMSDataTestFlags(hItem, 16384) && D2CommonITEMSTestFitsInventorySpace2(hItem, hUnit, dwArg, 0, 0, 0) && ItemTestQuiverWeapon(hInventory, hItem))
			{
				if (!afRemoved[i])
					fChanged = TRUE;
				else
					afRemoved[i] = 0;
				ItemEnableWorn(hUnit, hItem);
				nChanged++;
			}
		}
	}
	while (nChanged);
	for (i = 0; i < 11; i++)
	{
		hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, i);
#line 1298
		if (hItem && ITEMSDataGetModType(hItem) == 5 && !D2CommonITEMSDataTestFlags(hItem, 256)
			&& !D2CommonITEMSDataTestFlags(hItem, 16384))
		{
			ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
			ItemAddStatsToUnit(hItem, hUnit, TRUE, FALSE);
		}
	}
	hNext = (DWORD)D2CommonINVENTORYGetCategoryListHead(hInventory);
	while (hNext)
	{
		hNode = hNext;
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		dwCategory = D2CommonINVENTORYNodeGetCategory(hNode);
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
#line 1317
		if (dwCategory == 4 || D2CommonITEMSDataTestFlags(hItem, 256))
			continue;
		if (D2CommonITEMSTestFitsInventorySpace2(hItem, hUnit, dwArg, 0, 0, 0) && ItemTestQuiverWeapon(hInventory, hItem))
		{
#line 1335
			if (D2CommonITEMSDataTestFlags(hItem, 16384))
			{
				ItemEnableWorn(hUnit, hItem);
			}
		}
#line 1344
		else if (!D2CommonITEMSDataTestFlags(hItem, 16384))
		{
			ItemDisableWorn(hUnit, hItem);
		}
	}
	nMax = D2CommonStatsUnitCalcMaxHp(hUnit);
	if (nLife >= nMax)
		nLife = nMax;
	nMax = D2CommonStatsUnitCalcMaxMana(hUnit);
	if (nMana >= nMax)
		nMana = nMax;
	nMax = D2CommonStatsUnitCalcMaxStamina(hUnit);
	if (nStamina >= nMax)
		nStamina = nMax;
	D2CommonStatsUnitSetValue(hUnit, 6, nLife);
	D2CommonStatsUnitSetValue(hUnit, 8, nMana);
	D2CommonStatsUnitSetValue(hUnit, 10, nStamina);
	if (hUnit->eType == UNIT_PLAYER)
	{
		if (dwLeft)
		{
			hSkill = D2CommonSkillsFindByKeyRaw((DWORD)hUnit, dwLeft, nLeftItem);
			if (hSkill && hSkill != D2CommonUnitGetLeftSkill(hUnit))
			{
				switch (D2CommonSkillsTestUsable(hUnit, hSkill))
				{
				case 2:
				case 7:
					break;
				default:
					D2CommonSkillsCacheLeftSkillRaw((DWORD)hUnit, dwLeft, nLeftItem);
					if (nUsed == 1)
						D2CommonUnitSetSkillThirdCached(hUnit, hSkill);
				}
			}
		}
		if (dwRight)
		{
			hSkill = D2CommonSkillsFindByKeyRaw((DWORD)hUnit, dwRight, nRightItem);
			if (hSkill && hSkill != D2CommonUnitGetRightSkill(hUnit))
			{
				switch (D2CommonSkillsTestUsable(hUnit, hSkill))
				{
				case 2:
				case 7:
					break;
				default:
					D2CommonSkillsCacheRightSkillRaw((DWORD)hUnit, dwRight, nRightItem);
					if (nUsed == 2)
						D2CommonUnitSetSkillThirdCached(hUnit, hSkill);
				}
			}
		}
	}
	for (i = 0; i < 11; i++)
	{
		if (afRemoved[i])
		{
			fChanged = TRUE;
			break;
		}
	}
	if (fChanged)
	{
		if (hUnit->eType == UNIT_PLAYER)
		{
			GfxPlayerRevive(hUnit);
			GfxUnitLoadSet(hUnit, 0);
		}
		else
			MonsterOnMode(7, hUnit, NULL);
	}
}

void __fastcall ItemRetestWornItems(UNIT *hUnit)
{
	ItemValidateWornItems(hUnit, 0);
}

static inline void __fastcall ItemSetWeaponClass(UNIT *hItem, BYTE bPlace)
{
	WORD wClass;

	wClass = D2CommonITEMSGetWClassIndex(hItem);
	if (bPlace == 4)
		sgwRArmClass = wClass;
	else if (bPlace == 5)
		sgwLArmClass = wClass;
}

BOOL ItemForceToBodyLoc(DWORD hInventory, UNIT *hItem, int nLoc)
{
	if (!hItem)
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to insert null item into unit's body location!");
		return FALSE;
	}
	if (D2CommonINVENTORYGetLocSlot(hInventory, nLoc))
	{
		D2CommonINVENTORYClearLocSlot(hInventory, nLoc);
		FogErrorManagerLog("[INVENTORY ERROR] Forced an item into unit's body location!");
	}
	if (!D2CommonINVENTORYSetLocSlot(hInventory, hItem, nLoc))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Unable to insert item into unit's body location!");
		return FALSE;
	}
	return TRUE;
}

void __fastcall ItemOnToBodyLocEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hHandItem;
	DWORD hInventory;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hHandItem)
	{
		if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			ItemDestroyWornItem(hOwner, hHandItem);
			hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1503
			D2ASSERT(hHandItem);
		}
		else
			ItemChangeModeAndPage(hHandItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, hOwner == hPlayer);
	D2CommonITEMSSetCategory(hHandItem, tInfo.bCategory);
	hInventory = hOwner->ptInventory;
#line 1518
	D2ASSERT(hInventory);
	nCategory = 3;
	if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
		nCategory = 4;
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, tInfo.bCategory))
		return;
	GfxPlayerRevive(hOwner);
	if (nCategory == 3)
		D2CommonINVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->bLook == 0 || ptCmd->bLook == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->bLook);
		GfxUnitLoadSet(hOwner, 0);
		if (hOwner == hPlayer)
		{
			ItemSetWeaponClass(hHandItem, tInfo.bCategory);
			if (!D2CommonITEMSMaskFlags(tInfo.dwFlags, 8))
			{
				D2CommonINVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
			}
		}
		if (tInfo.bCategory < 11)
			ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner, TRUE);
		ItemValidateWornItems(hOwner, 0);
		UISendMouseMove();
	}
	else
	{
#line 1565
		D2ASSERT(0);
	}
	ItemDestroyStatList(hHandItem);
	UINPCMenuOnBodyItemPut(hHandItem->dwId);
}

void __fastcall ItemOnSwapHandsEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hHandItem;
	DWORD hInventory;
	int nOpposite;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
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
	if (nOpposite)
	{
		hInventory = hOwner->ptInventory;
		hOpposite = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, nOpposite);
#line 1605
		D2ASSERT(hOpposite);
		D2CommonINVENTORYOfferRemoveDelta(hInventory, hOpposite);
		GfxUnitSetTypeModesNotLoaded(hOwner, D2CommonUnitTestEquipSlotConflict(hOwner, hOpposite));
		D2CommonINVENTORYGetEquipField(hOwner, hInventory, &hOpposite, nOpposite);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hOpposite);
#line 1613
		D2ASSERT(hRemove && hRemove == hOpposite);
		ItemRemoveStatsFromUnit(hRemove, hOwner, 0, 1);
		D2CommonINVENTORYClearLocSlot(hInventory, nOpposite);
		GfxUnitLoadSet(hOwner, 0);
		if (hOwner == hPlayer)
		{
			UIInvClearDescAndSelection();
			if (tInfo.bCategory == 4)
				sgwRArmClass = 0;
			else if (tInfo.bCategory == 5)
				sgwLArmClass = 0;
			ItemChangeModeAndPage(hOpposite, 0, 0, 4, FALSE, tInfo.bPage);
			D2CommonITEMSSetCategory(hOpposite, 0);
			D2CommonINVENTORYSetCursorItem(hInventory, hOpposite);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		}
		ItemDestroyStatList(hOpposite);
	}
	if (!hRemove)
		return;
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hHandItem)
	{
		if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1646
			D2ASSERT(hHandItem);
		}
		else
			ItemChangeModeAndPage(hHandItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	D2CommonITEMSSetCategory(hHandItem, tInfo.bCategory);
	nCategory = 3;
	if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
		nCategory = 4;
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, tInfo.bCategory))
		return;
	D2CommonINVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->bLook == 0 || ptCmd->bLook == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->bLook);
		GfxUnitLoadSet(hOwner, 0);
		ItemSetWeaponClass(hHandItem, tInfo.bCategory);
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner, TRUE);
		ItemValidateWornItems(hOwner, 1);
		UISendMouseMove();
	}
	else
	{
#line 1685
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
	UNIT *hVerify;
	DWORD hInventory;
	BOOL fCursor;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	hInventory = hUnit->ptInventory;
#line 1708
	D2ASSERT(hInventory);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, tInfo.bCategory);
	if (!hItem)
		return;
	GfxPlayerRevive(hUnit);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hItem, tInfo.bCategory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 1719
	D2ASSERT(hRemove);
#line 1720
	D2ASSERT(hRemove == hItem);
	D2CommonINVENTORYClearLocSlot(hInventory, tInfo.bCategory);
	D2CommonITEMSUpdateSet(hUnit, hRemove, 1, 1);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemRecountWornItems(hUnit, TRUE);
	GfxUnitLoadSet(hUnit, 0);
	fCursor = FALSE;
	if (hUnit == hPlayer)
	{
		UINPCMenuOnBodyItemLeft(hItem->dwId);
		UIInvClearDescAndSelection();
		if (tInfo.bCategory == 4)
			sgwRArmClass = 0;
		else if (tInfo.bCategory == 5)
			sgwLArmClass = 0;
		if (!D2CommonITEMSMaskFlags(tInfo.dwFlags, 32))
		{
			if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
			{
				UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
				hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1745
				D2ASSERT(hItem);
			}
			else
				ItemChangeModeAndPage(hItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
			D2CommonITEMSSetCategory(hItem, 0);
			D2CommonINVENTORYSetCursorItem(hInventory, hItem);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
			ItemRecountWornItems(hUnit, TRUE);
			ItemValidateWornItems(hUnit, 1);
			fCursor = TRUE;
		}
	}
	else
	{
		hVerify = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 1764
		D2ASSERT(hVerify == hRemove);
	}
	if (!fCursor)
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	else if (hItem)
		ItemDestroyStatList(hItem);
}

static inline void ItemCmdBodyLocPutOnEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nCategory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 1782
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (D2CommonITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 1789
		D2ASSERT(hHandItem);
	}
	else
		ItemChangeModeAndPage(hHandItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	D2CommonITEMSSetCategory(hHandItem, ptInfo->bCategory);
	hInventory = hUnit->ptInventory;
#line 1796
	D2ASSERT(hInventory);
	nCategory = 3;
	if (ptInfo->bCategory == 11 || ptInfo->bCategory == 12)
		nCategory = 4;
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, ptInfo->bCategory))
		return;
	GfxPlayerRevive(hUnit);
	D2CommonINVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hUnit, 0);
	ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	ItemRecountWornItems(hUnit, TRUE);
	ItemValidateWornItems(hUnit, 0);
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
	DWORD hInventory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 1836
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 1838
	D2ASSERT(hInventory);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptInfo->bCategory);
	GfxPlayerRevive(hUnit);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hItem, ptInfo->bCategory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 1846
	D2ASSERT(hRemove);
#line 1847
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	D2CommonITEMSUpdateSet(hUnit, hRemove, 1, 1);
	D2CommonINVENTORYClearLocSlot(hInventory, ptInfo->bCategory);
	if (D2CommonITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 1858
			D2ASSERT(hItem);
		}
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	if (hUnit != UnitGetPlayer())
		return;
	UIInvClearDescAndSelection();
	D2CommonITEMSSetCategory(hItem, 0);
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBodyLocCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 64))
		ItemCmdBodyLocPutOnEx(ptCmd, &tInfo);
	else if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 128))
		ItemCmdBodyLocToCursorEx(ptCmd, &tInfo);
}

static void __fastcall ItemDestroyWornItem(UNIT *hUnit, UNIT *hItem)
{
	UNIT *hRemove;
	DWORD hInventory;
	int nLoc;

	hInventory = hUnit->ptInventory;
	nLoc = D2CommonITEMSGetCategory(hItem);
	if (nLoc == 4 || nLoc == 5)
	{
		D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, D2CommonUnitTestEquipSlotConflict(hUnit, hItem));
		D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hItem, nLoc);
	}
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
	if (hRemove)
	{
		if (nLoc == 4 || nLoc == 5)
			ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
		D2CommonINVENTORYClearLocSlot(hInventory, nLoc);
	}
	UnitDestroyById(hItem->dwId, hItem->eType);
}

static inline void ItemCmdBodyLocReplaceEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	int nCategory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 1933
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 1936
	D2ASSERT(hInventory);
#line 1938
	D2ASSERT(ITEMSTestFlags(ptInfo->dwFlags, ITEM_FLAG_RECREATE));
	GfxPlayerRevive(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
		ItemDestroyWornItem(hUnit, hItem);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptInfo->bCategory);
	if (hItem)
		ItemDestroyWornItem(hUnit, hItem);
	hItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 1954
	D2ASSERT(hItem);
	D2CommonITEMSSetCategory(hItem, ptInfo->bCategory);
	nCategory = 3;
	if (ptInfo->bCategory == 11 || ptInfo->bCategory == 12)
		nCategory = 4;
	if (!D2CommonINVENTORYAddItem(hInventory, hItem, nCategory))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!D2CommonINVENTORYSetLocSlot(hInventory, hItem, ptInfo->bCategory))
		return;
	if (ptInfo->bCategory != 4 && ptInfo->bCategory != 5)
	{
		ItemRecountWornItems(hUnit, TRUE);
		ItemValidateWornItems(hUnit, 0);
	}
	else
	{
		D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
		GfxUnitSetAllModesLoaded(hUnit, 0);
		ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
		ItemRecountWornItems(hUnit, TRUE);
		ItemValidateWornItems(hUnit, 0);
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
	DWORD hInventory;
	int nSize;

	nSize = ptCmd->bSize - 8;
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	D2CommonITEMSUnpackItem(hItem, ptCmd->abItem, nSize, FALSE, 0, ITEM_VERSION);
	hUnit = UnitGetPlayer();
#line 2026
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 2029
	D2ASSERT(hInventory);
	if (!D2CommonITEMSMaskFlags(D2CommonITEMSDataGetFlags(hItem), 8))
	{
		D2CommonINVENTORYSetCursorItem(hInventory, 0);
		CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	}
	hCursor = (UNIT *)D2CommonINVENTORYGetCursorItem(hInventory);
	if (hCursor)
		ItemDestroyStatList(hCursor);
}

void __fastcall ItemOnTradeUnitItemEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	DWORD dwOld;
	DWORD dwNpc;
	DWORD dwGrid;
	DWORD dwOut1, dwOut2;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	if (tInfo.bPage == 255)
	{
		FogErrorManagerLog("Invalid bpage in file %s\n", D2_THIS_FILE);
		return;
	}
	if (!UINPCMenuGetActiveId(&dwNpc))
		return;
	hUnit = UnitGetFromId(dwNpc, UNIT_MONSTER);
	if (!hUnit)
		return;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
	{
#line 2078
		FogErrorManagerLog("NULL inventory Error at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (ptCmd->bAction == 12)
	{
		if (!hItem)
			return;
		if (UINPCMenuTestStateSet())
			UIInvClearDescAndSelection();
		else
		{
#line 2094
			FogErrorManagerLog("got delete while no menu active at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		}
		if (!D2CommonINVENTORYRemoveItem(hInventory, hItem))
		{
#line 2111
			FogErrorManagerLog("NULL hRemove Error of item %x at line %d of file %s\n", hItem, __LINE__, D2_THIS_FILE);
			return;
		}
		BYTE bPage = D2CommonITEMSDataGetPage(hItem);
		if (bPage == 255)
		{
#line 2118
			FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
			return;
		}
		dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, bPage);
		D2CommonINVENTORYRemoveItemAt(hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, bPage);
		UISendMouseMove();
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		UINPCMenuOnNpcItemRemoved(ptCmd->dwId);
		return;
	}
	if (tInfo.bPage == 255)
	{
#line 2131
		FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
	}
	else
	{
		if (!hItem)
		{
			hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
			D2CommonITEMSDataSetPage(hItem, tInfo.bPage);
		}
		else
		{
			dwOld = D2CommonINVENTORYTestHasItem(hInventory, hItem);
			if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
			{
				UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
				hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
				if (!hItem)
				{
#line 2153
					FogErrorManagerLog("NULL Error %d at line %d of file %s\n", dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
				if (tInfo.bPage != D2CommonITEMSDataGetPage(hItem))
				{
#line 2158
					FogErrorManagerLog(" Add Error page conflict %d:%d  %dat line %d of file %s\n", tInfo.bPage, D2CommonITEMSDataGetPage(hItem), dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
			}
			else
				ItemChangeModeAndPage(hItem, 0, 0, 0, FALSE, tInfo.bPage);
		}
		D2CommonITEMSDataSetPage(hItem, tInfo.bPage);
		if (!D2CommonINVENTORYTestPlaceAt(hInventory, hItem, tInfo.wX, tInfo.wY, D2CommonUnitGetInvRecordIndex(hUnit, tInfo.bPage), &dwOut1, &dwOut2, tInfo.bPage))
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
	DWORD hInventory;
	DWORD dwGrid;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2250
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	bPage = D2CommonITEMSDataGetPage(hItem);
	hInventory = hUnit->ptInventory;
#line 2255
	D2ASSERT(hInventory);
	if (D2CommonITEMSTestCharmActive(hItem, hUnit))
		ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, TRUE);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2263
	D2ASSERT(hRemove);
#line 2264
	D2ASSERT(hRemove == hItem);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, bPage);
#line 2267
	D2CommonINVENTORYRemoveItemAt(hInventory, ptInfo->wX, ptInfo->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (D2CommonITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hItem = ItemCreateFromMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 2274
		D2ASSERT(hItem);
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

static void __fastcall ItemCmdCursorToGridEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2196
	D2ASSERT(hUnit);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (D2CommonITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 2204
		D2ASSERT(hHandItem);
	}
	else
		ItemChangeModeAndPage(hHandItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	hInventory = hUnit->ptInventory;
#line 2212
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hHandItem, ptInfo->wX);
	D2CommonUnitSetY(hHandItem, ptInfo->wY);
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, 1))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	bPage = D2CommonITEMSDataGetPage(hHandItem);
	if (ptInfo->bPage == 255)
	{
#line 2225
		FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	if (!D2CommonINVENTORYPlaceItemAt(hInventory, hHandItem, D2CommonUnitGetX(hHandItem), D2CommonUnitGetY(hHandItem), D2CommonUnitGetInvRecordIndex(hUnit, bPage), 1, bPage))
	{
#line 2230
		D2ASSERT(0);
	}
	if (D2CommonITEMSTestCharmActive(hHandItem, hUnit))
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
#line 2299
	D2ASSERT(hItem);
	if (hItem->dwMode == 0)
		ItemCmdGridToCursorEx(ptCmd, &tInfo);
	else if (hItem->dwMode == 4)
		ItemCmdCursorToGridEx(ptCmd, &tInfo);
}

void __fastcall ItemOnToBeltEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 2322
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
		ItemChangeModeAndPage(hItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, TRUE);
	D2CommonUnitSetX(hItem, tInfo.wX);
	D2CommonUnitSetY(hItem, tInfo.wY);
	hInventory = hUnit->ptInventory;
#line 2338
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
		D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem));
	if (D2CommonITEMSTestCharmActive(hItem, hUnit))
		ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
	if (tInfo.dwFlags & 1024)
		D2CommonITEMSDataSetFlags(hItem, 1024, 1);
	D2CommonINVENTORYSetCursorItem(hInventory, 0);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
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
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 2383
	D2ASSERT(hUnit);
	hBeltItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	hInventory = hUnit->ptInventory;
#line 2388
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBeltItem);
	if (!hRemove)
		return;
#line 2397
	D2ASSERT(hRemove == hBeltItem);
	D2CommonINVENTORYClearBeltSlot(hInventory, tInfo.wX);
	UIPanelResetBeltHover();
	UIPanelSetBeltBoxHasItem(tInfo.wX, 0);
	if (D2CommonITEMSTestCharmActive(hBeltItem, hUnit))
		ItemRemoveStatsFromUnit(hBeltItem, hUnit, FALSE, TRUE);
	if (!D2CommonITEMSMaskFlags(tInfo.dwFlags, 32))
	{
		ItemChangeModeAndPage(hBeltItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
		D2CommonINVENTORYSetCursorItem(hInventory, hBeltItem);
		CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		ItemDestroyStatList(hBeltItem);
		return;
	}
	UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	CursorSetHeldItem(NULL);
}

extern void ItemCmdCursorToBeltEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo);   __inline void ItemCmdCursorToBeltEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2429
	D2ASSERT(hUnit);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 2432
	D2ASSERT(hHandItem);
	bPage = ptInfo->bPage;
	nMode = ptInfo->bMode;
	ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	hInventory = hUnit->ptInventory;
#line 2437
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hHandItem, ptInfo->wX);
	D2CommonUnitSetY(hHandItem, ptInfo->wY);
	if (D2CommonITEMSIsA(hHandItem, 13))
		ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	if (D2CommonINVENTORYAddItem(hInventory, hHandItem, 2))
	{
		if (!D2CommonINVENTORYPlaceBeltItem(hInventory, hHandItem, D2CommonUnitGetX(hHandItem)))
		{
#line 2450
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
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2465
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 2468
	D2ASSERT(hItem);
	hInventory = hUnit->ptInventory;
#line 2471
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2473
	D2ASSERT(hRemove);
#line 2474
	D2ASSERT(hRemove == hItem);
	if (D2CommonITEMSTestCharmActive(hItem, hUnit))
		ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, TRUE);
	D2CommonINVENTORYClearBeltSlot(hInventory, ptInfo->wX);
	bPage = ptInfo->bPage;
	nMode = ptInfo->bMode;
	ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBeltCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	DWORD dwMode;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	dwMode = UnitGetFromId(ptCmd->dwId, UNIT_ITEM)->dwMode;
	if (dwMode == 2)
		ItemCmdBeltToCursorEx(ptCmd, &tInfo);
	else if (dwMode == 4)
		ItemCmdCursorToBeltEx(ptCmd, &tInfo);
}

DWORD __fastcall ItemGetSound(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 2518
	D2ASSERT(ptItemStats);
	if (!((WORD)ptItemStats->sound >= sgtItemData.sgawNumItemSounds[0])) {
		return sgtItemData.sgatItemSound[ptItemStats->sound].dwSound; }
	return 0;
}

DWORD __fastcall ItemGetSoundRemapped(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD dwSound;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 2532
	D2ASSERT(ptItemStats);
	if (!((WORD)ptItemStats->sound >= sgtItemData.sgawNumItemSounds[0])) {
		dwSound = sgtItemData.sgatItemSound[ptItemStats->sound].dwSound;
		if (dwSound == 237)
			return 238;
		return dwSound != 240 ? dwSound : 0; }
	return 0;
}

DWORD __fastcall ItemSetWeaponClassesNone(void)
{
	sgwRArmClass = 0;
	sgwLArmClass = 0;
	return 0;
}

void __fastcall ItemOnStat(SCMD_37 *ptCmd)
{
	UNIT *hItem;
	DWORD hList;
	UNIT *hPlayer;
	DWORD hNode;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hItem)
		return;
	if (ptCmd->bStat >= 204 && ptCmd->bStat <= 213)
	{
		hList = D2CommonStatsGetListWithStateOrFlag(hItem, 0, 64);
		if (hList)
		{
			D2CommonStatsListSetValueB(hList, ptCmd->bStat, ptCmd->dwValue);
			hPlayer = UnitGetPlayer();
			if (hPlayer && hItem->dwMode == 1 && hPlayer->ptInventory)
			{
				hNode = D2CommonINVENTORYListFindNode(hPlayer->ptInventory, hItem);
				if (hNode && D2CommonINVENTORYNodeGetCategory(hNode) == 3)
					D2CommonSkillsUpdateItemSkills(UnitGetPlayer(), hItem, FALSE);
			}
		}
	}
	else
	{
		if (ptCmd->bGate == 1)
			D2CommonStatsUnitSetValue(hItem, ptCmd->bStat, ptCmd->dwValue);
		if (UnitGetPlayer())
		{
			if (ptCmd->bStat != 70)
				ItemValidateWornItems(UnitGetPlayer(), 0);
			else if (ptCmd->dwValue > 0)
			{
#line 2613
				if (D2CommonITEMSDataTestFlags(hItem, 4))
					D2CommonITEMSDataSetFlags(hItem, 4, FALSE);
#line 2615
				if (D2CommonITEMSDataTestFlags(hItem, 16384))
					D2CommonITEMSDataSetFlags(hItem, 16384, FALSE);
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
			if (ptCmd->bSpellIcon == sgtItemData.sgadw1010e860[i] && !UIGetStateUnchecked(1))
			{
				UIChangeState(1, 0, 0);
				break;
			}
		}
		hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2650
		D2ASSERT(hItem);
		CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
		return;
	}
	if (ptCmd->bSpellIcon == 255)
	{
		hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
		if (hItem)
		{
			D2CommonITEMSDataSetFlags(hItem, 4, 0);
			ItemDestroyStatList(hItem);
		}
		CursorSetHeldItem(NULL);
		return;
	}
	for (i = 0; i < sgtItemData.sgn1010e868[0]; i++)
	{
		if (ptCmd->bSpellIcon == sgtItemData.sgadw1010e860[i] && !UIGetStateUnchecked(1))
			UIChangeState(1, 0, 0);
	}
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2670
	D2ASSERT(hItem);
	D2CommonITEMSDataSetFlags(hItem, 4, 1);
	CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
}

void __fastcall ItemOnFlag(SCMD_39 *ptCmd)
{
	UNIT *hItem;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2683
	D2ASSERT(hItem);
	D2CommonITEMSDataSetFlags(hItem, ptCmd->dwMask, ptCmd->dwSet);
}

void __fastcall ItemOnBodyLocToGridEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 2699
	D2ASSERT(hUnit);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, 0);
	hInventory = hUnit->ptInventory;
#line 2704
	D2ASSERT(hInventory);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, tInfo.bCategory);
#line 2706
	D2ASSERT(hItem);
	GfxPlayerRevive(hUnit);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hItem, tInfo.bCategory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2712
	D2ASSERT(hRemove);
#line 2713
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	D2CommonITEMSUpdateSet(hUnit, hRemove, 1, 1);
	ItemDestroyStatList(hRemove);
	D2CommonINVENTORYClearLocSlot(hInventory, tInfo.bCategory);
	GfxUnitLoadSet(hUnit, 0);
	if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 2726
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
	if (D2CommonINVENTORYPlaceItemAt(hInventory, hItem, tInfo.wX, tInfo.wY, dwGrid, 1, 0))
	{
		if (D2CommonINVENTORYAddItem(hInventory, hItem, 1))
		{
			D2CommonITEMSSetCategory(hItem, 0);
			D2CommonINVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		}
		else
		{
			FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
			return;
		}
	}
	else
	{
#line 2758
		D2WARNMSG("Unable to insert item in grid");
	}
	ItemRecountWornItems(hUnit, TRUE);
	ItemValidateWornItems(hUnit, 0);
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnCursorItemFree(SCMD_3B *ptCmd)
{
	UNIT *hUnit;
	UNIT *hCursor;
	DWORD hInventory;
	DWORD dwId;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
#line 2773
	D2ASSERT(hUnit);
	if (hUnit != UnitGetPlayer())
		return;
	hInventory = hUnit->ptInventory;
	hCursor = (UNIT *)D2CommonINVENTORYGetCursorItem(hInventory);
	if (!hCursor)
		return;
	dwId = hCursor->dwId;
	D2CommonINVENTORYSetCursorItem(hInventory, 0);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	UnitDestroyById(dwId, hCursor->eType);
	UINPCMenuOnCursorItemFreed(dwId);
}

void __fastcall ItemOnToCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 2799
	D2ASSERT(hUnit);
	if (UnitGetFromId(ptCmd->dwId, UNIT_ITEM))
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	hInventory = hUnit->ptInventory;
#line 2806
	D2ASSERT(hInventory);
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemOnToSocketEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	DWORD hCtrlInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (!hUnit)
		return;
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
		ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, tInfo.bMode, FALSE, tInfo.bPage);
	else
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	hInventory = hUnit->ptInventory;
#line 2839
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 1))
	{
		if (!D2CommonITEMSMaskFlags(tInfo.dwFlags, 8))
		{
			hCtrlInventory = UnitGetPlayer()->ptInventory;
#line 2845
			D2ASSERT(hCtrlInventory);
			D2CommonINVENTORYSetCursorItem(hCtrlInventory, 0);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hCtrlInventory));
		}
		ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
		D2CommonStatsUnitRebuildExport(hItem, hUnit);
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
	DWORD hInventory;
	DWORD dwGrid;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 2900
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 2903
	D2ASSERT(hInventory);
	hGridItem = NULL;
	if (hUnit == hPlayer)
	{
		hGridItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 2909
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
#line 2911
		D2ASSERT(hGridItem == hRemove);
		dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, 0);
		D2CommonINVENTORYRemoveItemAt(hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, 0);
		UIInvClearDescAndSelection();
		UISendMouseMove();
	}
	if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hGridItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 2921
		D2ASSERT(hGridItem);
	}
	else if (!hGridItem)
	{
		hGridItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 2927
		D2ASSERT(hGridItem);
	}
	else
		ItemChangeModeAndPage(hGridItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	D2CommonITEMSSetCategory(hGridItem, tInfo.bCategory);
	nCategory = 3;
	if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
		nCategory = 4;
	if (!D2CommonINVENTORYAddItem(hInventory, hGridItem, nCategory))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hGridItem, tInfo.bCategory))
		return;
	GfxPlayerRevive(hUnit);
	D2CommonINVENTORYOfferAddDelta(hInventory, hGridItem);
	GfxUnitLoadSet(hUnit, 0);
	ItemAddStatsToUnit(hGridItem, hUnit, 0, FALSE);
	ItemRecountWornItems(hUnit, TRUE);
	ItemValidateWornItems(hUnit, 1);
	ItemDestroyStatList(hGridItem);
}

#line 2961
UNIT *__fastcall ItemOnRemakeEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hGridItem;
	UNIT *hBeltItem;
	UNIT *hHandItem;
	DWORD hInventory;
	DWORD dwGrid;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 2998
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 3000
	D2ASSERT(hInventory);
	hItem = NULL;
	if (hUnit->eType != UNIT_PLAYER)
		return NULL;
	if (hUnit == hPlayer && tInfo.bMode == 0)
	{
		UNIT *hRemove;

		hGridItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 3009
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
#line 3011
		D2ASSERT(hRemove == hGridItem);
		if (D2CommonITEMSTestCharmActive(hRemove, hUnit))
			ItemRemoveStatsFromUnit(hRemove, hUnit, FALSE, TRUE);
		dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, tInfo.bPage);
#line 3019
		D2CommonINVENTORYRemoveItemAt(hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, tInfo.bPage);
		UIInvClearDescAndSelection();
		UnitDestroyById(hGridItem->dwId, hGridItem->eType);
		if (tInfo.bPage == 255)
		{
#line 3025
			FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
			return NULL;
		}
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
		ItemAddToInventoryGrid(tInfo.wX, tInfo.wY, tInfo.bPage, hUnit, hItem);
		if (D2CommonITEMSTestCharmActive(hItem, hUnit))
			ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
		UISendMouseMove();
	}
	else if (tInfo.bMode == 1)
	{
		UNIT *hRemove;
		UNIT *hBodyItem;

		hBodyItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, tInfo.bCategory);
		GfxPlayerRevive(hUnit);
		if (!hBodyItem)
			return NULL;
		D2CommonINVENTORYOfferRemoveDelta(hInventory, hBodyItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
		D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hBodyItem, tInfo.bCategory);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBodyItem);
#line 3053
		D2ASSERT(hRemove == hBodyItem);
		ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
		D2CommonITEMSUpdateSet(hUnit, hRemove, 1, 1);
		D2CommonINVENTORYClearLocSlot(hInventory, tInfo.bCategory);
		GfxUnitLoadSet(hUnit, 0);
		UnitDestroyById(hBodyItem->dwId, hBodyItem->eType);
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
		D2CommonITEMSSetCategory(hItem, tInfo.bCategory);
		nCategory = 3;
		if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
			nCategory = 4;
		if (!D2CommonINVENTORYAddItem(hInventory, hItem, nCategory))
		{
			FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
			return NULL;
		}
		if (!ItemForceToBodyLoc(hInventory, hItem, tInfo.bCategory))
			return NULL;
		D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
		GfxUnitSetAllModesLoaded(hUnit, 0);
		if (ptCmd->bLook == 0 || ptCmd->bLook == 1)
			GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
		GfxUnitLoadSet(hUnit, 0);
		if (hUnit == hPlayer)
		{
			ItemSetWeaponClass(hItem, tInfo.bCategory);
			if (!D2CommonITEMSMaskFlags(tInfo.dwFlags, 8))
			{
				D2CommonINVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
			}
		}
		ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
		ItemRecountWornItems(hUnit, TRUE);
		ItemValidateWornItems(hUnit, 1);
		UISendMouseMove();
	}
	else if (hUnit == hPlayer && tInfo.bMode == ITEM_MODE_INVBELT)
	{
		UNIT *hRemove;

		hBeltItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 3111
		D2ASSERT(hBeltItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBeltItem);
#line 3113
		D2ASSERT(hRemove == hBeltItem);
		D2CommonINVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hBeltItem));
		UIPanelResetBeltHover();
		UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hBeltItem), 0);
		if (D2CommonITEMSTestCharmActive(hBeltItem, hUnit))
			ItemRemoveStatsFromUnit(hBeltItem, hUnit, FALSE, TRUE);
		UnitDestroyById(hBeltItem->dwId, hBeltItem->eType);
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 3127
		D2ASSERT(tInfo.bMode == ITEM_MODE_INVBELT);
		D2CommonUnitSetX(hItem, tInfo.wX);
		D2CommonUnitSetY(hItem, tInfo.wY);
		if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
		{
			if (!D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem)))
			{
				MsgSendEndGameAndLeave();
				ClientSetExitOnReturn(FALSE);
				GameSetLeaveSent(TRUE);
				GameSetLeave();
#line 3137
				FogErrorManagerLog("Unable to insert item in belt at %d in %s.  Quitting game", __LINE__, D2_THIS_FILE);
			}
			if (D2CommonITEMSTestCharmActive(hItem, hUnit))
				ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
			UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
			UISendMouseMove();
			if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1024))
				GfxUnitAddOverlay(hItem, 70, 2, 0, 0, 0, 0, 0);
		}
		else
		{
#line 3157
			D2FATAL("[RECREATE ITEM BELT] Could not add to inventory!");
		}
	}
	else if (hUnit == hPlayer && tInfo.bMode == 4)
	{
		hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 3170
		D2ASSERT(hHandItem);
		UIPanelResetBeltHover();
		UnitDestroyById(hHandItem->dwId, hHandItem->eType);
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
		D2CommonUnitSetX(hItem, tInfo.wX);
		D2CommonUnitSetY(hItem, tInfo.wY);
		D2CommonINVENTORYSetCursorItem(hInventory, hItem);
		CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		UISendMouseMove();
	}
	if (hItem)
		ItemDestroyStatList(hItem);
	return hItem;
}

void __fastcall ItemOnStatListFree(SCMD_6F *ptCmd)
{
	ItemDestroyStatList(UnitGetFromId(ptCmd->dwId, ptCmd->bType));
}

void __fastcall ItemDestroyStatList(UNIT *hItem)
{
	DWORD hList;

#line 3205
	D2ASSERT(hItem);
	hList = D2CommonStatsFindListByState(hItem, 54);
	if (hList)
	{
		D2CommonStatsUnitSetActiveStateBit(hItem, 54, 0);
		D2CommonStatsUnitUnlinkList(hItem, hList);
		D2CommonStatsListFree(hList);
		D2CommonUnitUpdateAnimRate(hItem);
	}
}

#line 2951
DWORD __fastcall ItemCalcFourIfListed(DWORD dwValue)
{
	DWORD i;

	for (i = 0; i < sgtItemData.sgn1010e880[0]; i++)
		if (dwValue == sgtItemData.sgadw1010e86c[i])
			return 4;
	return 3;
}

#line 3216
void __fastcall ItemCreateStatList(UNIT *hItem)
{
	DWORD hList;

	hList = D2CommonStatsFindListByState(hItem, 54);
	if (!hList)
	{
		hList = D2CommonStatsAllocList(0, 2, 25, hItem->eType, hItem->dwId);
		D2CommonStatsSetListState(hList, 54);
		D2CommonStatsSetListRemoveCallback(hList, ItemOnStatListCallback);
		D2CommonStatsUnitLinkList(hItem, hList);
		return;
	}
	D2CommonStatsSetListState(hList, 54);
}

void __fastcall ItemOnStatListCallback(UNIT *ptUnit, DWORD dwState)
{
	D2CommonStatsUnitSetActiveStateBit(ptUnit, dwState, 0);
}

BOOL __fastcall ItemTestStatListOrPlayerState(UNIT *hUnit)
{
	UNIT *hPlayer;

	if (D2CommonStatsFindListByMask(hUnit, 2))
		return TRUE;
	hPlayer = UnitGetPlayer();
	if (hPlayer && D2CommonStatsGetState(hPlayer, 54))
		return TRUE;
	return FALSE;
}

void __fastcall ItemOnUsable(SCMD_70 *ptCmd)
{
	UNIT *hItem;
	UNIT *hUnit;
	DWORD hInventory;
	DWORD dwLook;
	DWORD dwMode;
	BYTE bLoc;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hItem)
		return;
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3268
	D2ASSERT(hUnit);
	dwLook = D2CommonUnitTestEquipSlotConflictRaw((DWORD)hUnit, (DWORD)hItem) & 255;
	dwMode = hItem->dwMode;
	if (ptCmd->dwAction == 256)
	{
		D2CommonITEMSDataSetFlags(hItem, 256, ptCmd->dwFlagValue);
		GfxPlayerRevive(hUnit);
		D2CommonINVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
		if (dwMode == 1)
			ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLook);
		GfxUnitLoadSet(hUnit, 0);
		D2CommonITEMSUpdateSet(hUnit, hItem, 1, 1);
		ItemValidateWornItems(hUnit, 0);
	}
	else if (ptCmd->dwAction == 512)
	{
		D2CommonITEMSDataSetFlags(hItem, 256, 0);
		hInventory = hUnit->ptInventory;
		bLoc = D2CommonITEMSGetCategory(hItem);
		if (bLoc != 11 && bLoc != 12)
		{
			D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
			GfxUnitSetTypeModesNotLoaded(hUnit, dwLook);
			if (dwMode == 1 && !D2CommonStatsTestModifying(hItem))
				ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
			D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
		}
		D2CommonITEMSUpdateSet(hUnit, hItem, 0, 0);
		ItemValidateWornItems(hUnit, 1);
	}
}

void __fastcall ItemOnRemakeOnCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hNewItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 3304
	D2ASSERT(hUnit);
	UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	hNewItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 3307
	D2ASSERT(hNewItem);
	D2CommonStatsUnitSetValue(hNewItem, 70, 1);
	hInventory = hUnit->ptInventory;
	D2CommonINVENTORYSetCursorItem(hInventory, hNewItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemRemoveWornItems(UNIT *ptUnit)
{
	UNIT *hInvItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD hNode;
	DWORD hNext;

	if (!ptUnit)
		return;
	hInventory = ptUnit->ptInventory;
	if (!hInventory)
		return;
	for (hNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		hInvItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
#line 3333
		D2ASSERT(hInvItem);
		if (D2CommonINVENTORYNodeGetCategory(hNode) != 3 && (D2CommonINVENTORYNodeGetCategory(hNode) != 1 || !D2CommonITEMSTestCharmActive(hInvItem, ptUnit)))
			continue;
		GfxPlayerRevive(ptUnit);
		D2CommonINVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hInvItem);
#line 3344
		D2ASSERT(hRemove);
#line 3345
		D2ASSERT(hRemove == hInvItem);
		if (D2CommonINVENTORYNodeGetCategory(hNode) == 3)
			D2CommonINVENTORYClearLocSlot(hInventory, D2CommonINVENTORYFindSlotIndex(hInventory, hInvItem));
		D2CommonITEMSUpdateSet(ptUnit, hRemove, 1, 1);
		ItemRemoveStatsFromUnit(hRemove, ptUnit, 0, 1);
		ItemRecountWornItems(ptUnit, TRUE);
	}
	D2CommonINVENTORYSoftReset(hInventory);
}

DWORD __fastcall ItemGetSoundByIndex(BYTE bSound)
{
	if (!((WORD)bSound >= sgtItemData.sgawNumItemSounds[0])) {
		return sgtItemData.sgatItemSound[bSound].dwSound; }
	return 0;
}
