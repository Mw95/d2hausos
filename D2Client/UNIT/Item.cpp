#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\Item.cpp"
#define D2RE_NO_PROGRAM_NEW
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

static WORD sgwRArmClass;
static WORD sgwLArmClass;

static void __fastcall ItemSetLightColor(UNIT *ptUnit);
static void __fastcall ItemOnGridCursorForPutInGrid(SCMD_ITEM *ptCmd);
void __fastcall ItemDestroyStatList(UNIT *hItem);
static void __fastcall ItemOnStatListCallback(DWORD dwUnit, DWORD dwState);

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

#define ITEM_VERSION		87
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
static UNIT *__fastcall ItemCreateFromMessage(DWORD dwItemId, WORD wClass, WORD wX, WORD wY, DWORD dwMode, SCMD_ITEM *ptCmd, BOOL fOwn);
static UNIT *__fastcall ItemCreateFromMessageEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn);
static void __fastcall ItemRollQualityMods(UNIT *hItem, SCMD_ITEM *ptCmd);
static void __fastcall ItemRecountWornItems(UNIT *hUnit, BOOL fClampToMax);
static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce);
static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem);
static void __fastcall ItemValidateWornItems(UNIT *hUnit, DWORD dwArg);

static struct
{
	ITEMSOUND sgatItemSound[43];
	WORD sgawNumItemSounds[4];
	ITEMSTATFN sgatStatFn[2];
	int sgnStatFns[1];
	DWORD sgadwQualities[6];
	DWORD sgnQualities[1];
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
		7,
		6,
		5,
		4,
		3,
		2,
	},
	{
		6,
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
	DLightMapSetRadiusNow((LIGHT *)dwLight, nRadius);
}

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

void __fastcall ItemSetListStatLights(UNIT *ptUnit, DWORD dwItem, DWORD dwClearList)
{
	DWORD hList;
	DWORD hOwnList;
	int nValue, nOld;
	int i, j;

	for (i = 0; i < sgtItemData.sgnStatFns[0]; i++)
	{
#line 269
		if (dwItem)
			nValue = D2CommonStatsGetTotalValue(dwItem, sgtItemData.sgatStatFn[i].nStat);
		else
		{
			hList = D2CommonStatsFindListByMask(ptUnit, 4096);
#line 235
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
	UNIT *hWeapon;
	DWORD eUnitType;

	if (hUnit)
	{
		eUnitType = hUnit->eType;
		if (eUnitType == UNIT_PLAYER)
		{
			hInventory = hUnit->ptInventory;
			hWeapon = (UNIT *)D2CommonINVENTORYFindEquippedMatch(hInventory);
		}
#line 369
		if (!D2CommonITEMSDataTestFlags(hItem, 256) || dwArg3)
			D2CommonStatsUnitRemoveDye(hUnit, hItem);
		if (dwClampToMax)
			D2CommonStatsUnitClampToMax(hUnit);
		ItemSetListStatLights(hUnit, (DWORD)hItem, 0);
		D2CommonSkillsUpdateItemSkills(hUnit, hItem, TRUE);
	}
}

void __fastcall ItemChangeMode(UNIT *ptUnit, DWORD hRoom, int nX, int nY, int nMode, BOOL fNewItem)
{
	ITEMSTXT *ptItemStats;
	DWORD dwArg;
	DWORD dwInst;

#line 1125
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
#line 1161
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

void __fastcall ItemUpdate(UNIT *ptUnit)
{
#line 1209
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
#line 1235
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

void __fastcall ItemOnSpawn(SCMD_ITEM *ptCmd)
{
	UNIT *hNewItem;

#line 1261
	D2ASSERT(ptCmd);
	hNewItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, ptCmd->bMode, ptCmd, FALSE);
#line 1264
	D2ASSERT(hNewItem);
	ItemDestroyStatList(hNewItem);
}

static inline void ItemRollEthereal(UNIT *hItem)
{
	D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100);
#line 432
	if (D2CommonITEMSDataTestFlags(hItem, 4194304))
		D2CommonITEMSModsCalcEtherealMods(hItem);
}

static inline void ItemInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 448
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEM_RANDOM(&hItem->tSeed, nMaxAC - nMinAC) + nMinAC;
#line 453
	D2ASSERT(nACValue <= nMaxAC);
	D2CommonStatsUnitSetValue(hItem, 31, nACValue);
}

static inline void ItemInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD hList;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 466
	D2ASSERT(ptItemStats);
	if (ptItemStats->maxdam)
		D2CommonStatsUnitSetValue(hItem, 22, ptItemStats->maxdam);
	if (ptItemStats->mindam)
		D2CommonStatsUnitSetValue(hItem, 21, ptItemStats->mindam);
	if (ptItemStats->bTwoHandMinDam)
		D2CommonStatsUnitSetValue(hItem, 23, ptItemStats->bTwoHandMinDam);
	if (ptItemStats->bTwoHandMaxDam)
		D2CommonStatsUnitSetValue(hItem, 24, ptItemStats->bTwoHandMaxDam);
	if (ptItemStats->maxmisdam)
	{
		hList = D2CommonStatsFindListByMask(hItem, 64);
		D2CommonStatsListSetValueA(hList, 159, ptItemStats->minmisdam);
		D2CommonStatsListSetValueA(hList, 160, ptItemStats->maxmisdam);
	}
}

static void __fastcall ItemChangeModeAndPage(UNIT *ptItem, WORD wX, WORD wY, int nMode, BOOL fRoom, BYTE bPage)
{
	DWORD hRoom;

#line 858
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

static UNIT *__fastcall ItemCreateFromMessage(DWORD dwItemId, WORD wClass, WORD wX, WORD wY, DWORD dwMode, SCMD_ITEM *ptCmd, BOOL fOwn)
{
	UNIT *hItem;
	ITEMSTXT *ptItemStats;

	hItem = UnitCreateById(dwItemId, wClass, wX, wY, UNIT_ITEM, dwMode);
	if (!hItem)
	{
		hItem = ItemOnRemake(ptCmd);
#line 881
		D2ASSERTMSG(hItem, "Item already exists on the client AND it could not be recreated!");
		return hItem;
	}
	D2CommonITEMSDataSetVersion(hItem, ptCmd->wVersion);
	hItem->dwInitSeed = ptCmd->dwInitSeed;
	D2CommonSeedSet(&hItem->tSeed, hItem->dwInitSeed);
	D2CommonITEMSDataSetFlags(hItem, 4096, D2CommonITEMSMaskFlags(ptCmd->dwFlags, 4096));
	D2CommonITEMSDataSetFlags(hItem, 256, D2CommonITEMSMaskFlags(ptCmd->dwFlags, 256));
	D2CommonITEMSDataSetFlags(hItem, 16384, D2CommonITEMSMaskFlags(ptCmd->dwFlags, 16384));
	D2CommonITEMSDataSetFlags(hItem, 131072, D2CommonITEMSMaskFlags(ptCmd->dwFlags, 131072));
	if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 16))
		D2CommonITEMSDataSetFlags(hItem, 16, 0);
	else
	{
		D2CommonITEMSDataSetFlags(hItem, 16, 1);
		D2CommonITEMSSetItemSeedValue(hItem, ptCmd->dwSeedValue);
		D2CommonSeedSet(D2CommonITEMSGetItemSeed(hItem), D2CommonITEMSGetItemSeedValue(hItem));
		D2CommonITEMSDataSetFlags(hItem, 2048, D2CommonITEMSMaskFlags(ptCmd->dwFlags, 2048));
		D2CommonITEMSDataSetFlags(hItem, 4194304, D2CommonITEMSMaskFlags(ptCmd->dwFlags, 4194304));
		D2CommonITEMSDataSetFlags(hItem, 16777216, D2CommonITEMSMaskFlags(ptCmd->dwFlags, 16777216));
#line 913
		D2ASSERT(ptCmd->wLevelId != 0);
		D2CommonITEMSSetLevelId(hItem, ptCmd->wLevelId);
	}
#line 917
	if (D2CommonITEMSGetType(hItem) == 7)
#line 1072
	{
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, ptCmd->wUniqueOrSetRow);
		D2CommonITEMSSetNameBuffer(hItem, ptCmd->field_32);
		D2CommonITEMSDataSetEarLevel(hItem, ptCmd->field_07);
		D2CommonITEMSDataSetFlags(hItem, 32768, D2CommonITEMSMaskFlags(ptCmd->dwFlags, 32768));
	}
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 16777216))
		D2CommonITEMSSetNameBuffer(hItem, ptCmd->field_32);
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 2))
	{
		D2CommonITEMSDataSetFlags(hItem, 2, 0);
#line 935
		if (fOwn && !D2CommonITEMSDataTestFlags(hItem, 16))
#line 1082
			MsgSendCommandDword(55, dwItemId);
	}
	D2CommonITEMSDataSetMagicPrefix(hItem, ptCmd->wMagicPrefix);
	D2CommonITEMSDataSetMagicSuffix(hItem, ptCmd->wMagicSuffix);
#line 788
	if (D2CommonITEMSGetType(hItem) == 4)
	{
		D2CommonSeedRand(&hItem->tSeed, 100);
		D2CommonStatsUnitSetValue(hItem, 14, ptCmd->dwQuantity);
	}
	else if (D2CommonITEMSGetQuiver(hItem))
	{
		D2CommonSeedRand(&hItem->tSeed, 100);
		D2CommonStatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
	}
	else
	{
		ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
		if (D2CommonITEMSIsA(hItem, 50))
		{
			D2CommonStatsUnitSetValue(hItem, 20, ptItemStats->block);
			D2CommonStatsUnitSetValue(hItem, 67, -ptItemStats->speed);
			D2CommonSeedRand(&hItem->tSeed, 100);
			D2CommonStatsUnitSetValue(hItem, 72, ptCmd->wDurability);
			D2CommonStatsUnitSetValue(hItem, 73, ptCmd->wMaxDurability);
			ItemInitArmorClass(hItem);
		}
		else if (D2CommonITEMSIsA(hItem, 45))
		{
			if (D2CommonITEMSGetTypeStackable(hItem))
			{
				D2CommonSeedRand(&hItem->tSeed, 100);
				D2CommonStatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
			}
			D2CommonSeedRand(&hItem->tSeed, 100);
			D2CommonStatsUnitSetValue(hItem, 72, ptCmd->wDurability);
			D2CommonStatsUnitSetValue(hItem, 73, ptCmd->wMaxDurability);
			ItemInitWeaponDamage(hItem);
			D2CommonStatsUnitSetValue(hItem, 68, -ptItemStats->speed);
		}
		else
		{
			if (D2CommonITEMSGetTypeStackable(hItem))
			{
				D2CommonSeedRand(&hItem->tSeed, 100);
				D2CommonStatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
			}
			else
				D2CommonStatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
#line 835
			if (D2CommonITEMSGetType(hItem) == 11)
#line 1131
				D2CommonITEMSRollElixirKind(hItem);
		}
	}
	D2CommonITEMSDataSetPage(hItem, ptCmd->bPage);
	D2CommonITEMSDataSetModType(hItem, ptCmd->bModType);
	if (D2CommonITEMSGetVarInvGfx(hItem))
	{
		int nVarInvGfx = D2CommonITEMSGetVarInvGfx(hItem);
		D2CommonITEMSDataSetGfxIndex(hItem, ITEM_RANDOM(&hItem->tSeed, nVarInvGfx));
	}
	ItemRollQualityMods(hItem, ptCmd);
	return hItem;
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
#line 974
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
#line 1006
		if (fOwn && !D2CommonITEMSDataTestFlags(hItem, 16))
			MsgSendCommandDword(55, ptCmd->dwId);
	}
	return hItem;
}

static inline void ItemRollQuality(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	ITEMRATIOTXT *ptRatio;
	DWORD hSeed;
	int nChance;
	DWORD i;

	ptRatio = (ITEMRATIOTXT *)D2CommonItemTblsGetItemRatio(hItem->dwClassId, GameGetDifficulty(), D2CommonITEMSDataGetVersion(hItem));
#line 629
	D2ASSERT(ptRatio);
	nChance = 0;
	for (i = 0; i < sgtItemData.sgnQualities[0]; i++)
	{
		switch (sgtItemData.sgadwQualities[i])
		{
		case 7:
			nChance = ptRatio->Unique - ptCmd->wLevelId;
			break;
		case 6:
			nChance = ptRatio->Rare - ptCmd->wLevelId;
			break;
		case 5:
			nChance = ptRatio->Set - ptCmd->wLevelId;
			break;
		case 4:
			nChance = ptRatio->Magic - ptCmd->wLevelId / ptRatio->MagicDivisor;
			break;
		case 3:
			nChance = ptRatio->HiQuality - ptCmd->wLevelId / ptRatio->HiQualityDivisor;
			break;
		case 2:
			nChance = ptRatio->Normal - ptCmd->wLevelId / ptRatio->NormalDivisor;
			break;
		}
		if (nChance <= 0)
			nChance = 1;
		hSeed = (DWORD)D2CommonITEMSGetItemSeed(hItem);
		if (!ITEM_RANDOM(hSeed, nChance))
			break;
	}
}

static inline void ItemMakeUnique(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	DWORD dwUnique;

	D2CommonITEMSDataSetUniqueOrSetRow(hItem, -1);
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, ptCmd->wUniqueOrSetRow);
	dwUnique = D2CommonItemTblsGetUniqueItem(D2CommonITEMSDataGetUniqueOrSetRow(hItem));
	if (dwUnique)
		D2CommonITEMSModsApply(3, 0, hItem, dwUnique, 0, 0);
	else
#line 528
		D2FATAL("This is bad! Very bad! Server determines modtype!");
}

static void __fastcall ItemClearMagicAffixes(UNIT *hItem, DWORD i)
{
	D2CommonITEMSDataSetMagicPrefixAt(hItem, -1, i);
	D2CommonITEMSDataSetMagicSuffixAt(hItem, -1, i);
}

static __inline void __fastcall ItemSetBookSpell(UNIT *hItem, BOOL fScroll)
{
	D2CommonITEMSDataSetMagicSuffixAt(hItem, D2CommonITEMSFindBook(hItem, fScroll), 0);
}

static __inline void __fastcall ItemClearRareAffixes(UNIT *hItem)
{
	D2CommonITEMSDataSetRarePrefix(hItem, -1);
	D2CommonITEMSDataSetRareSuffix(hItem, -1);
}

static __inline void __fastcall ItemClearUniqueOrSetRow(UNIT *hItem)
{
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, -1);
}

static void __fastcall ItemRollMagicMods(UNIT *hItem, int nLevel)
{
	BOOL fNeedSuffix;

	fNeedSuffix = FALSE;
	if (D2CommonITEMSDataGetMagicPrefix(hItem) != (DWORD)-1)
		D2CommonITEMSDataSetMagicPrefixAt(hItem, D2CommonITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE), 0);
	else if (D2CommonITEMSDataGetMagicSuffix(hItem) == (DWORD)-1)
	{
		D2CommonITEMSDataSetMagicPrefixAt(hItem, D2CommonITEMSChooseNormalMagicAffix(hItem, TRUE, FALSE, TRUE, TRUE), 0);
		if (D2CommonITEMSDataGetMagicPrefixAt(hItem, 0) == (DWORD)-1)
			fNeedSuffix = TRUE;
	}
	if (D2CommonITEMSDataGetMagicSuffix(hItem) != (DWORD)-1)
		D2CommonITEMSDataSetMagicSuffixAt(hItem, D2CommonITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE), 0);
	else if (D2CommonITEMSDataGetMagicPrefix(hItem) == (DWORD)-1)
		D2CommonITEMSDataSetMagicSuffixAt(hItem, D2CommonITEMSChooseNormalMagicAffix(hItem, TRUE, fNeedSuffix, TRUE, FALSE), 0);
	if (D2CommonITEMSDataGetMagicSuffixAt(hItem, 0) == (DWORD)-1 && D2CommonITEMSDataGetMagicPrefixAt(hItem, 0) == (DWORD)-1)
#line 510
		D2FATAL("This is bad! Very bad! Could not create magic item on client!");
	D2CommonITEMSAddRandomSkillStatsByType(hItem, nLevel);
}

static inline void __fastcall ItemStepSocketSeed(UNIT *hItem)
{
	if (D2CommonITEMSGetTypeHasInv(hItem) && !D2CommonITEMSGetTypeStackable(hItem) && D2CommonITEMSGetTypeGemSockets(hItem))
	{
		void *ptSeed = D2CommonITEMSGetItemSeed(hItem);
		D2CommonSeedRand(ptSeed, 100);
	}
}

static void __fastcall ItemRollCharmMods(UNIT *hItem, int nLevel)
{
	int nPrefix, nSuffix;

	if (D2CommonITEMSDataGetMagicPrefix(hItem) != (DWORD)-1)
	{
		nPrefix = D2CommonITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE);
#line 539
		D2ASSERT(nPrefix != -1);
		D2CommonITEMSDataSetMagicPrefixAt(hItem, nPrefix, 0);
	}
	else if (D2CommonITEMSDataGetMagicSuffix(hItem) != (DWORD)-1)
	{
		nSuffix = D2CommonITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE);
#line 544
		D2ASSERT(nSuffix != -1);
		D2CommonITEMSDataSetMagicSuffixAt(hItem, nSuffix, 0);
	}
	else if (!D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 2))
	{
		nPrefix = D2CommonITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE);
		if (nPrefix == -1)
		{
			nSuffix = D2CommonITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE);
#line 553
			D2ASSERT(nSuffix != -1);
			D2CommonITEMSDataSetMagicSuffixAt(hItem, nSuffix, 0);
		}
		else
			D2CommonITEMSDataSetMagicPrefixAt(hItem, nPrefix, 0);
	}
	else
	{
		nSuffix = D2CommonITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE);
		if (nSuffix == -1)
		{
			nPrefix = D2CommonITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE);
#line 562
			D2ASSERT(nPrefix != -1);
			D2CommonITEMSDataSetMagicPrefixAt(hItem, nPrefix, 0);
		}
		else
			D2CommonITEMSDataSetMagicSuffixAt(hItem, nSuffix, 0);
	}
}

static inline void __fastcall ItemMakeNormal(UNIT *hItem, int nLevel)
{
	switch (D2CommonITEMSGetType(hItem))
	{
	case 13:
		ItemRollCharmMods(hItem, nLevel);
		break;
	case 18:
		ItemSetBookSpell(hItem, FALSE);
		break;
	case 22:
		ItemSetBookSpell(hItem, TRUE);
		break;
	default:
		D2CommonITEMSAddRandomSkillStatsByType(hItem, nLevel);
		if (D2CommonITEMSDataGetVersion(hItem) < 1)
			ItemStepSocketSeed(hItem);
	}
}

static void __fastcall ItemRollQualityMods(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	DWORD eModType;
	DWORD i;

	for (i = 0; i < 3; i++)
		ItemClearMagicAffixes(hItem, i);
	ItemClearRareAffixes(hItem);
#line 685
	D2ASSERT(ITEMSDataGetModType(hItem) != ITEMMODTYPE_ANY);
	ItemRollQuality(hItem, ptCmd);
	eModType = ITEMSDataGetModType(hItem);
#line 692
	if (!D2CommonITEMSDataTestFlags(hItem, 16))
		return;
	switch (eModType)
	{
	case 1:
		D2CommonITEMSMakeLowQuality(hItem);
		break;
	case 2:
#line 702
		if (D2CommonITEMSGetType(hItem) == 40)
			D2CommonITEMSDataSetUniqueOrSetRow(hItem, ptCmd->wUniqueOrSetRow);
		ItemMakeNormal(hItem, ptCmd->wLevelId);
		break;
	case 3:
		ItemClearUniqueOrSetRow(hItem);
		D2CommonITEMSMakeHiQuality(hItem, ptCmd->wLevelId);
		break;
	case 6:
		ItemClearRareAffixes(hItem);
		D2CommonITEMSMakeRare(hItem, ptCmd->wLevelId);
		break;
	case 4:
		ItemRollMagicMods(hItem, ptCmd->wLevelId);
		break;
	case 7:
		ItemMakeUnique(hItem, ptCmd);
		break;
	case 5:
		ItemClearUniqueOrSetRow(hItem);
		D2CommonITEMSMakeSet(hItem, 0);
		break;
	default:
#line 736
		D2ASSERT(0);
	}
	if (D2CommonITEMSDataGetVersion(hItem) >= 1)
	{
		if ((D2CommonITEMSIsA(hItem, 45) || D2CommonITEMSIsA(hItem, 50)) && D2CommonITEMSTestTypeHasDurability(hItem) && (int)ITEMSDataGetModType(hItem) >= 2)
			ItemRollEthereal(hItem);
		if (eModType > 0 && eModType <= 3)
			ItemStepSocketSeed(hItem);
	}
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
#line 1284
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
#line 1288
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

void __fastcall ItemOnSpawnOnCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hGroundItem;
	DWORD hInventory;

#line 1301
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
	D2_OPAQUE(hInventory);
	if (hOwner != UnitGetPlayer() || ptCmd->bMode != 4)
		return;
#line 1307
	D2ASSERT(!UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM));
	hGroundItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 4, ptCmd, FALSE);
#line 1310
	D2ASSERT(hGroundItem);
	D2CommonINVENTORYSetCursorItem(hInventory, hGroundItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hGroundItem);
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
#line 1337
	D2ASSERT(!UnitGetFromId(ptCmd->dwId, UNIT_ITEM));
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1339
	D2ASSERT(hItem);
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnDrop(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hCursorItem;
	DWORD hInventory;
	DWORD hRoom;
	WORD wX, wY;
	BYTE bArg;

#line 1352
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		hInventory = hOwner->ptInventory;
		hCursorItem = (UNIT *)D2CommonINVENTORYGetCursorItem(hInventory);
		if (hCursorItem && hCursorItem == hItem)
		{
			D2CommonINVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		}
		if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 5, ptCmd, FALSE);
#line 1372
			D2ASSERT(hItem);
		}
		else
		{
			bArg = ptCmd->bPage;
			wY = ptCmd->wY;
			wX = ptCmd->wX;
			hRoom = 0;
			if (wX || wY)
				hRoom = UnitFindRoom(wX, wY);
			ItemChangeMode(hItem, hRoom, wX, wY, 5, FALSE);
			D2CommonITEMSDataSetPage(hItem, bArg);
		}
	}
	else
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 5, ptCmd, FALSE);
	if (hItem)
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
#line 1428
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
	ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, 5, TRUE, tInfo.bPage);
}

void __fastcall ItemOnGround(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;
	UNIT *hPlayer;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwLoc;

#line 1440
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		switch (hItem->dwMode)
		{
		case 0:
#line 1469
			D2FATAL("[UnitItemPlaceItemGround] This should never happen!\n");
			break;
		case 1:
			hPlayer = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 1447
			D2ASSERT(hPlayer);
#line 1448
			D2ASSERT(UnitGetType(hPlayer) == UNIT_PLAYER);
			hInventory = hPlayer->ptInventory;
			GfxPlayerRevive(hPlayer);
			D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
			GfxUnitSetTypeModesNotLoaded(hPlayer, D2CommonUnitTestEquipSlotConflict(hPlayer, hItem));
			dwLoc = D2CommonITEMSGetCategory(hItem);
			D2CommonINVENTORYGetEquipField(hPlayer, hInventory, &hItem, dwLoc);
			hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
			if (hRemove)
			{
#line 1458
				D2ASSERT(hRemove == hItem);
				D2CommonINVENTORYClearLocSlot(hInventory, dwLoc);
				ItemRemoveStatsFromUnit(hRemove, hPlayer, FALSE, TRUE);
			}
			ItemRecountWornItems(hPlayer, TRUE);
			GfxUnitLoadSet(hPlayer, 0);
		}
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	}
	hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 3, ptCmd, FALSE);
	if (hItem)
		ItemDestroyStatList(hItem);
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
#line 1058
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
#line 1076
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

#line 257
	D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 259
	D2ASSERT(ptItemStats);
	ptGemMods = D2CommonItemTblsGetGem(ptItemStats->gemoffset);
#line 261
	D2ASSERT(ptGemMods);
	D2CommonITEMSModsApply(2, 0, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
}

static inline void ItemApplyRuneMods(UNIT *hItem, UNIT *hUnit)
{
	ITEMSTXT *ptItemStats;
	DWORD ptGemMods;

#line 269
	D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 271
	D2ASSERT(ptItemStats);
	ptGemMods = D2CommonItemTblsGetGem(ptItemStats->gemoffset);
#line 273
	D2ASSERT(ptGemMods);
	D2CommonITEMSModsApply(5, hUnit, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
	D2CommonITEMSCalculateRuneItemMods(hUnit, hItem, 0);
}

static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce)
{
	UNIT *hWeapon;
	BOOL fJoin;
	DWORD eUnitType;
	DWORD hInventory;

	if (!hUnit)
		return;
	if (D2CommonITEMSGetType(hItem) == 20)
		ItemApplyGemMods(hItem, hUnit);
	else if (D2CommonITEMSIsA(hItem, 74))
		ItemApplyRuneMods(hItem, hUnit);
	else
		D2CommonITEMSUpdateSet(hUnit, hItem, 0);
#line 284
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
#line 312
		if (!D2CommonITEMSDataTestFlags(hItem, 256) || fForce)
			D2CommonStatsUnitApplyDye(hUnit, hItem, fJoin);
	}
#line 324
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
#line 1526
			D2FATAL("[UnitItemPlaceItemGroundEx] This should never happen!\n");
			break;
		case 1:
			hPlayer = UnitGetPlayer();
#line 1505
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
#line 1515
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
#line 1534
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnToGrid(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hHandItem;
	BOOL fOwn;
	BYTE bArg;

#line 1595
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 1605
			D2ASSERT(hHandItem);
		}
		else
		{
			bArg = ptCmd->bPage;
			ItemChangeModeAndPage(hHandItem, ptCmd->wX, ptCmd->wY, ptCmd->bMode, FALSE, bArg);
		}
	}
	else
	{
		fOwn = FALSE;
		if (hOwner == UnitGetPlayer())
			fOwn = TRUE;
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, fOwn);
	}
	if (ptCmd->bPage == 255)
	{
#line 1621
		FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hOwner, hHandItem);
	if (D2CommonITEMSTestCharmActive(hHandItem, hOwner))
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
	UISendMouseMove();
	if (hHandItem)
	{
		ItemDestroyStatList(hHandItem);
		UINPCMenuOnGridItemPut(ptCmd->dwItemId);
	}
}

static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem)
{
	DWORD hInventory;
	DWORD dwGrid, dwY, dwX;
	ITEMSTXT *ptRow;

	D2CommonUnitSetX(hItem, wX);
	D2CommonUnitSetY(hItem, wY);
	hInventory = hOwner->ptInventory;
#line 1548
	D2ASSERT(hInventory);
	if (!D2CommonINVENTORYAddItem(hInventory, hItem, 1))
		return;

	if (!D2CommonINVENTORYPlaceItemAt(hInventory, hItem, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), D2CommonUnitGetInvRecordIndex(hOwner, bPage), 1, bPage))
	{
#line 1551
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

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hPlayer = UnitGetPlayer();
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
	{
		if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1666
			D2ASSERT(hItem);
		}
		else
			ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, TRUE);
	if (tInfo.bPage == 255)
	{
#line 1680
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

void __fastcall ItemOnGridToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hGridItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	BYTE bPage, bArg;

#line 1707
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hGridItem)
	{
		if (ptCmd->bPage == 1)
			UnitGetPlayer();
#line 1732
		FogErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hInventory = hOwner->ptInventory;
#line 1736
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
	if (!hRemove)
	{
		if (ptCmd->bPage == 2 && hOwner == UnitGetPlayer())
			return;
#line 1750
		FogErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s for item %s\n", __LINE__, D2_THIS_FILE, ((ITEMSTXT *)D2CommonItemTblsGetItemStats(hGridItem->dwClassId))->name);
		return;
	}
#line 1753
	D2ASSERT(hRemove == hGridItem);
	bPage = D2CommonITEMSDataGetPage(hGridItem);
	dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, bPage);
	D2CommonINVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (D2CommonITEMSTestCharmActive(hGridItem, hOwner))
		ItemRemoveStatsFromUnit(hGridItem, hOwner, FALSE, TRUE);
	if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 32))
	{
		if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 1770
			D2ASSERT(hGridItem);
		}
		else
		{
			bArg = ptCmd->bPage;
			ItemChangeModeAndPage(hGridItem, ptCmd->wX, ptCmd->wY, ptCmd->bMode, FALSE, bArg);
		}
		D2CommonITEMSDataSetPage(hGridItem, 255);
		D2CommonINVENTORYSetCursorItem(hInventory, hGridItem);
		CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		ItemDestroyStatList(hGridItem);
	}
	else
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		if (hOwner == UnitGetPlayer())
		{
			if (ptCmd->bPage == 1)
				SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
			else
				CursorSetHeldItem(NULL);
		}
	}
	if (hOwner == UnitGetPlayer())
		UINPCMenuOnGridItemLeft(ptCmd->dwItemId);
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
#line 1836
		FogErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hInventory = hOwner->ptInventory;
#line 1841
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
	if (!hRemove)
	{
		if (tInfo.bPage == 2 && hOwner == UnitGetPlayer())
			return;
#line 1855
		FogErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s for item %s\n", __LINE__, D2_THIS_FILE, ((ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId))->name);
		return;
	}
#line 1858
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
#line 1877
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
	if (hUnit->eType != UNIT_PLAYER)
		return;
	if (hUnit != UnitGetPlayer())
		return;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	nLife = D2CommonStatsUnitGetValue(hUnit, 6);
	nMana = D2CommonStatsUnitGetValue(hUnit, 8);
	nStamina = D2CommonStatsUnitGetValue(hUnit, 10);
	nLeftItem = -1;
	nRightItem = -1;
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
	for (i = 0; i < 11; i++)
	{
		afRemoved[i] = 0;
		hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, i);
#line 2047
		if (hItem && !D2CommonITEMSDataTestFlags(hItem, 256)
#line 2049
			&& !D2CommonITEMSDataTestFlags(hItem, 16384))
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
#line 2072
			if (hItem && !D2CommonITEMSDataTestFlags(hItem, 256)
#line 2074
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
#line 2121
		if (hItem && ITEMSDataGetModType(hItem) == 5 && !D2CommonITEMSDataTestFlags(hItem, 256)
			&& !D2CommonITEMSDataTestFlags(hItem, 16384))
			D2CommonITEMSUpdateSet(hUnit, hItem, 0);
	}
	hNext = (DWORD)D2CommonINVENTORYGetCategoryListHead(hInventory);
	while (hNext)
	{
		hNode = hNext;
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		dwCategory = D2CommonINVENTORYNodeGetCategory(hNode);
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
#line 2139
		if (dwCategory == 4 || D2CommonITEMSDataTestFlags(hItem, 256))
			continue;
		if (D2CommonITEMSTestFitsInventorySpace2(hItem, hUnit, dwArg, 0, 0, 0) && ItemTestQuiverWeapon(hInventory, hItem))
		{
#line 2157
			if (D2CommonITEMSDataTestFlags(hItem, 16384))
			{
				ItemEnableWorn(hUnit, hItem);
			}
		}
#line 2166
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
		GfxPlayerRevive(hUnit);
		GfxUnitLoadSet(hUnit, 0);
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

void __fastcall ItemOnToBodyLoc(SCMD_ITEM *ptCmd)
{
	int nCategory;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hHandItem;
	DWORD hInventory;
	BOOL fOwn;
	BYTE bPage;

#line 2316
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2328
			D2ASSERT(hHandItem);
		}
		else
		{
			bPage = ptCmd->bPage;
			ItemChangeModeAndPage(hHandItem, 0, 0, ptCmd->bMode, FALSE, bPage);
		}
	}
	else
	{
		fOwn = FALSE;
		if (hOwner == hPlayer)
			fOwn = TRUE;
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, fOwn);
	}
	D2CommonITEMSSetCategory(hHandItem, ptCmd->bBodyLoc);
	hInventory = hOwner->ptInventory;
#line 2346
	D2ASSERT(hInventory);
	nCategory = 3;
	if (ptCmd->bBodyLoc == 11 || ptCmd->bBodyLoc == 12)
		nCategory = 4;
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, ptCmd->bBodyLoc))
		return;
	GfxPlayerRevive(hOwner);
	D2CommonINVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
		GfxUnitLoadSet(hOwner, 0);
		if (hOwner == hPlayer)
		{
			ItemSetWeaponClass(hHandItem, ptCmd->bBodyLoc);
			if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 8))
			{
				D2CommonINVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
			}
		}
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner, TRUE);
		ItemValidateWornItems(hOwner, 0);
		UISendMouseMove();
	}
	else
	{
#line 2389
		D2ASSERT(0);
	}
	if (hHandItem)
	{
		ItemDestroyStatList(hHandItem);
		UINPCMenuOnBodyItemPut(ptCmd->dwItemId);
	}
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
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 2422
			D2ASSERT(hHandItem);
		}
		else
			ItemChangeModeAndPage(hHandItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, hOwner == hPlayer);
	D2CommonITEMSSetCategory(hHandItem, tInfo.bCategory);
	hInventory = hOwner->ptInventory;
#line 2437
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
#line 2484
		D2ASSERT(0);
	}
	ItemDestroyStatList(hHandItem);
	UINPCMenuOnBodyItemPut(hHandItem->dwId);
}

void __fastcall ItemOnSwapHands(SCMD_ITEM *ptCmd)
{
	int nCategory;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hHandItem;
	DWORD hInventory;
	BYTE bOpposite;
	BYTE bPage;

#line 2498
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	bOpposite = ptCmd->bBodyLoc == 5 ? 4 : 5;
	hInventory = hOwner->ptInventory;
	hOpposite = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, bOpposite);
#line 2512
	D2ASSERT(hOpposite);
	GfxPlayerRevive(hOwner);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hOpposite);
	GfxUnitSetTypeModesNotLoaded(hOwner, D2CommonUnitTestEquipSlotConflict(hOwner, hOpposite));
	D2CommonINVENTORYGetEquipField(hOwner, hInventory, &hOpposite, bOpposite);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hOpposite);
#line 2519
	D2ASSERT(hRemove);
#line 2520
	D2ASSERT(hRemove == hOpposite);
	D2CommonITEMSUpdateSet(hOwner, hRemove, 1);
	ItemRemoveStatsFromUnit(hRemove, hOwner, 0, 1);
	D2CommonINVENTORYClearLocSlot(hInventory, bOpposite);
	GfxUnitLoadSet(hOwner, 0);
	if (hOwner == hPlayer)
	{
		UIInvClearDescAndSelection();
		if (ptCmd->bBodyLoc == 4)
			sgwRArmClass = 0;
		else if (ptCmd->bBodyLoc == 5)
			sgwLArmClass = 0;
		bPage = ptCmd->bPage;
		ItemChangeModeAndPage(hOpposite, 0, 0, 4, FALSE, bPage);
		D2CommonITEMSSetCategory(hOpposite, 0);
		D2CommonINVENTORYSetCursorItem(hInventory, hOpposite);
		CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	}
	if (hOpposite)
		ItemDestroyStatList(hOpposite);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2556
			D2ASSERT(hHandItem);
		}
		else
		{
			BYTE bArg;

			bArg = ptCmd->bPage;
			ItemChangeModeAndPage(hHandItem, 0, 0, ptCmd->bMode, FALSE, bArg);
		}
	}
	else
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
	D2CommonITEMSSetCategory(hHandItem, ptCmd->bBodyLoc);
	nCategory = 3;
	if (ptCmd->bBodyLoc == 11 || ptCmd->bBodyLoc == 12)
		nCategory = 4;
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, ptCmd->bBodyLoc))
		return;
	GfxPlayerRevive(hOwner);
	D2CommonINVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
		GfxUnitLoadSet(hOwner, 0);
		ItemSetWeaponClass(hHandItem, ptCmd->bBodyLoc);
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner, TRUE);
		ItemValidateWornItems(hOwner, 1);
		UISendMouseMove();
	}
	else
	{
#line 2600
		D2ASSERT(0);
	}
	if (hHandItem)
		ItemDestroyStatList(hHandItem);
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
	nOpposite = tInfo.bCategory == 5 ? 4 : 5;
	hInventory = hOwner->ptInventory;
	hOpposite = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, nOpposite);
#line 2629
	D2ASSERT(hOpposite);
	GfxPlayerRevive(hOwner);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hOpposite);
	GfxUnitSetTypeModesNotLoaded(hOwner, D2CommonUnitTestEquipSlotConflict(hOwner, hOpposite));
	D2CommonINVENTORYGetEquipField(hOwner, hInventory, &hOpposite, nOpposite);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hOpposite);
#line 2636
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
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hHandItem)
	{
		if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 2672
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
#line 2711
		D2ASSERT(0);
	}
	ItemDestroyStatList(hHandItem);
}

static inline void ItemTakeOffBodyLoc(UNIT *hUnit, DWORD hInventory, UNIT **phItem, SCMD_ITEM *ptCmd)
{
	GfxPlayerRevive(hUnit);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, *phItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->field_01);
	D2CommonINVENTORYGetEquipField(hUnit, hInventory, phItem, ptCmd->bBodyLoc);
}

void __fastcall ItemOnBodyLocToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hPlayer;
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	UNIT *hVerify;
	DWORD hInventory;
	int nMode;
	BYTE bPage;
	BOOL fCursor;

#line 2724
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2728
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 2730
	D2ASSERT(hInventory);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	if (!hItem)
		return;
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2745
	D2ASSERT(hRemove);
#line 2746
	D2ASSERT(hRemove == hItem);
	D2CommonINVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
	D2CommonITEMSUpdateSet(hUnit, hRemove, 1);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemRecountWornItems(hUnit, TRUE);
	GfxUnitLoadSet(hUnit, 0);
	fCursor = FALSE;
	if (hUnit == hPlayer)
	{
		UINPCMenuOnBodyItemLeft(ptCmd->dwItemId);
		UIInvClearDescAndSelection();
		if (ptCmd->bBodyLoc == 4)
			sgwRArmClass = 0;
		else if (ptCmd->bBodyLoc == 5)
			sgwLArmClass = 0;
		if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 32))
		{
			if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
			{
				UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
				hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2771
				D2ASSERT(hItem);
			}
			else
			{
				bPage = ptCmd->bPage;
				nMode = ptCmd->bMode;
				ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
			}
			D2CommonITEMSSetCategory(hItem, 0);
			D2CommonINVENTORYSetCursorItem(hInventory, hItem);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
			ItemValidateWornItems(hUnit, 1);
			fCursor = TRUE;
		}
	}
	else
	{
		hVerify = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2787
		D2ASSERT(hVerify == hRemove);
	}
	if (!fCursor)
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	else if (hItem)
		ItemDestroyStatList(hItem);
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
#line 2815
	D2ASSERT(hInventory);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, tInfo.bCategory);
	if (!hItem)
		return;
	GfxPlayerRevive(hUnit);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hItem, tInfo.bCategory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2826
	D2ASSERT(hRemove);
#line 2827
	D2ASSERT(hRemove == hItem);
	D2CommonINVENTORYClearLocSlot(hInventory, tInfo.bCategory);
	D2CommonITEMSUpdateSet(hUnit, hRemove, 1);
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
#line 2852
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
#line 2871
		D2ASSERT(hVerify == hRemove);
	}
	if (!fCursor)
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	else if (hItem)
		ItemDestroyStatList(hItem);
}

extern void ItemCmdBodyLocPutOn(SCMD_ITEM *ptCmd);   __inline void ItemCmdBodyLocPutOn(SCMD_ITEM *ptCmd)
{
	int nCategory;
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

#line 2804
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2891
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2898
		D2ASSERT(hHandItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	}
	D2CommonITEMSSetCategory(hHandItem, ptCmd->bBodyLoc);
	hInventory = hUnit->ptInventory;
#line 2905
	D2ASSERT(hInventory);
	nCategory = 3;
	if (ptCmd->bBodyLoc == 11 || ptCmd->bBodyLoc == 12)
		nCategory = 4;
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, ptCmd->bBodyLoc))
		return;
	ItemRecountWornItems(hUnit, TRUE);
	ItemValidateWornItems(hUnit, 0);
	GfxPlayerRevive(hUnit);
	if (ptCmd->bBodyLoc == 4 || ptCmd->bBodyLoc == 5)
	{
		D2CommonINVENTORYOfferAddDelta(hInventory, hHandItem);
		GfxUnitSetAllModesLoaded(hUnit, 0);
		ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
		ItemSetWeaponClass(hHandItem, ptCmd->bBodyLoc);
		GfxUnitLoadSet(hUnit, 0);
	}
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

static inline void ItemCmdBodyLocToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;

#line 3004
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3007
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 3009
	D2ASSERT(hInventory);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 3016
	D2ASSERT(hRemove);
#line 3017
	D2ASSERT(hRemove == hItem);
	D2CommonITEMSUpdateSet(hUnit, hRemove, 1);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	D2CommonINVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3029
			D2ASSERT(hItem);
		}
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, ptCmd->bMode, FALSE, ptCmd->bPage);
	if (hUnit != UnitGetPlayer())
		return;
	UIInvClearDescAndSelection();
	D2CommonITEMSSetCategory(hItem, 0);
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBodyLocCursor(SCMD_ITEM *ptCmd)
{
#line 3102
	D2ASSERT(ptCmd);
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 64))
		ItemCmdBodyLocPutOn(ptCmd);
	else if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 128))
		ItemCmdBodyLocToCursor(ptCmd);
}

static inline void ItemCmdBodyLocPutOnEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nCategory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 2951
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (D2CommonITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 2958
		D2ASSERT(hHandItem);
	}
	else
		ItemChangeModeAndPage(hHandItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	D2CommonITEMSSetCategory(hHandItem, ptInfo->bCategory);
	hInventory = hUnit->ptInventory;
#line 2965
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
#line 3054
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 3056
	D2ASSERT(hInventory);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptInfo->bCategory);
	GfxPlayerRevive(hUnit);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hItem, ptInfo->bCategory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 3064
	D2ASSERT(hRemove);
#line 3065
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	D2CommonINVENTORYClearLocSlot(hInventory, ptInfo->bCategory);
	if (D2CommonITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 3079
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
#line 3158
	D2ASSERT(hRemove);
#line 3159
	D2ASSERT(hRemove == hItem);
	if (nLoc == 4 || nLoc == 5)
		ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	D2CommonINVENTORYClearLocSlot(hInventory, nLoc);
	UnitDestroyById(hItem->dwId, hItem->eType);
}

static inline void ItemCmdBodyLocReplaceEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	int nCategory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 3177
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 3180
	D2ASSERT(hInventory);
#line 3182
	D2ASSERT(ITEMSTestFlags(ptInfo->dwFlags, ITEM_FLAG_RECREATE));
	GfxPlayerRevive(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
		ItemDestroyWornItem(hUnit, hItem);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptInfo->bCategory);
	if (hItem)
		ItemDestroyWornItem(hUnit, hItem);
	hItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 3198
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

void __fastcall ItemOnStatEmptyCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;
	UNIT *hUnit;
	UNIT *hCursor;
	DWORD hInventory;

#line 3259
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3262
	D2ASSERT(hItem);
	D2CommonStatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3267
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
	if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 8))
	{
		D2CommonINVENTORYSetCursorItem(hInventory, 0);
		CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	}
	hCursor = (UNIT *)D2CommonINVENTORYGetCursorItem(hInventory);
	if (hCursor)
		ItemDestroyStatList(hCursor);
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
#line 3298
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 3301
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

void __fastcall ItemOnTradeUnitItem(SCMD_TRADEITEM *ptCmd)
{
	SCMD_ITEM tItem;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	DWORD dwOld;
	DWORD dwNpc;
	DWORD dwGrid;
	DWORD dwOut1, dwOut2;

#line 3322
	D2ASSERT(ptCmd);
	if (ptCmd->bPage == 255)
	{
		FogErrorManagerLog("Invalid bpage in file %s\n", D2_THIS_FILE);
		return;
	}
	if (!UINPCMenuGetActiveId(&dwNpc))
		return;
	hUnit = UnitGetFromId(dwNpc, UNIT_MONSTER);
	if (!hUnit)
		return;
	*(SCMD_TRADEITEM *)&tItem = *ptCmd;
	tItem.bMode = 0;
	tItem.dwOwnerId = dwNpc;
	tItem.field_07 = 0;
	memset(tItem.field_32, 0, sizeof(tItem.field_32));
	hInventory = hUnit->ptInventory;
	if (!hInventory)
	{
#line 3356
		FogErrorManagerLog("NULL inventory Error at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (ptCmd->bCmd == 57)
	{
		if (!hItem)
			return;
		if (UINPCMenuTestStateSet())
			UIInvClearDescAndSelection();
		else
		{
#line 3373
			FogErrorManagerLog("got delete while no menu active at line %d of file %s\n", __LINE__,
				D2_THIS_FILE);
		}
		if (!D2CommonINVENTORYRemoveItem(hInventory, hItem))
		{
#line 3390
			FogErrorManagerLog("NULL hRemove Error of item %x at line %d of file %s\n", hItem, __LINE__,
				D2_THIS_FILE);
			return;
		}
		BYTE bPage = D2CommonITEMSDataGetPage(hItem);
		if (bPage == 255)
		{
#line 3397
			FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
			return;
		}
		dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, bPage);
		D2CommonINVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
		UISendMouseMove();
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		UINPCMenuOnNpcItemRemoved(ptCmd->dwItemId);
		return;
	}
	if (ptCmd->bPage == 255)
	{
#line 3411
		FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
	}
	else
	{
		if (!hItem)
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 0, &tItem, FALSE);
			D2CommonITEMSDataSetPage(hItem, ptCmd->bPage);
		}
		else
		{
			dwOld = D2CommonINVENTORYTestHasItem(hInventory, hItem);
			if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
			{
				UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
				hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 0, &tItem, FALSE);
				if (!hItem)
				{
#line 3431
					FogErrorManagerLog("NULL Error %d at line %d of file %s\n", dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
				if (ptCmd->bPage != D2CommonITEMSDataGetPage(hItem))
				{
#line 3436
					FogErrorManagerLog(" Add Error page conflict %d:%d  %dat line %d of file %s\n", ptCmd->bPage, D2CommonITEMSDataGetPage(hItem), dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
			}
			else
			{
				BYTE bPage = ptCmd->bPage;
				ItemChangeModeAndPage(hItem, 0, 0, 0, FALSE, bPage);
			}
		}
		D2CommonITEMSDataSetPage(hItem, ptCmd->bPage);

		if (!D2CommonINVENTORYTestPlaceAt(hInventory, hItem, ptCmd->wX, ptCmd->wY, D2CommonUnitGetInvRecordIndex(hUnit, ptCmd->bPage), &dwOut1, &dwOut2, ptCmd->bPage))
			return;
		ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hUnit, hItem);
		UINPCMenuSetTradePageRefresh(hUnit);
		ItemDestroyStatList(hItem);
	}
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
#line 3500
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
#line 3516
			FogErrorManagerLog("got delete while no menu active at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		}
		if (!D2CommonINVENTORYRemoveItem(hInventory, hItem))
		{
#line 3533
			FogErrorManagerLog("NULL hRemove Error of item %x at line %d of file %s\n", hItem, __LINE__, D2_THIS_FILE);
			return;
		}
		BYTE bPage = D2CommonITEMSDataGetPage(hItem);
		if (bPage == 255)
		{
#line 3540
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
#line 3553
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
#line 3575
					FogErrorManagerLog("NULL Error %d at line %d of file %s\n", dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
				if (tInfo.bPage != D2CommonITEMSDataGetPage(hItem))
				{
#line 3580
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

static inline void ItemCmdGridToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	int nMode;
	BYTE bPage;

	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	bPage = D2CommonITEMSDataGetPage(hItem);
	hInventory = hOwner->ptInventory;
#line 3731
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 3733
	D2ASSERT(hRemove);
#line 3734
	D2ASSERT(hRemove == hItem);

	dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, bPage); D2CommonINVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (D2CommonITEMSTestCharmActive(hItem, hOwner))
		ItemRemoveStatsFromUnit(hItem, hOwner, FALSE, TRUE);
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3749
		D2ASSERT(hItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	}
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnGridCursor(SCMD_ITEM *ptCmd)
{
	DWORD dwMode;

#line 3811
	D2ASSERT(ptCmd);
	dwMode = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM)->dwMode;
	if (dwMode == 0)
		ItemCmdGridToCursor(ptCmd);
	else if (dwMode == 4)
		ItemOnGridCursorForPutInGrid(ptCmd);
}

static void __fastcall ItemOnGridCursorForPutInGrid(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hHandItem;
	DWORD hInventory;
	DWORD dwGrid, dwY, dwX;
	int nMode;
	BYTE bPage;

#line 3616
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3626
		D2ASSERT(hHandItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	}
	hInventory = hOwner->ptInventory;
#line 3632
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hHandItem, ptCmd->wX);
	D2CommonUnitSetY(hHandItem, ptCmd->wY);
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, 1))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	bPage = D2CommonITEMSDataGetPage(hHandItem);
	if (ptCmd->bPage == 255)
	{
#line 3645
		FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}

	if (!D2CommonINVENTORYPlaceItemAt(hInventory, hHandItem, D2CommonUnitGetX(hHandItem), D2CommonUnitGetY(hHandItem), D2CommonUnitGetInvRecordIndex(hOwner, bPage), 1, bPage))
	{
#line 3649
		D2ASSERT(0);
	}
	if (D2CommonITEMSTestCharmActive(hHandItem, hOwner))
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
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
#line 3769
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	bPage = D2CommonITEMSDataGetPage(hItem);
	hInventory = hUnit->ptInventory;
#line 3774
	D2ASSERT(hInventory);
	if (D2CommonITEMSTestCharmActive(hItem, hUnit))
		ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, TRUE);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 3782
	D2ASSERT(hRemove);
#line 3783
	D2ASSERT(hRemove == hItem);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, bPage);
	D2CommonINVENTORYRemoveItemAt(hInventory, ptInfo->wX, ptInfo->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (D2CommonITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hItem = ItemCreateFromMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 3793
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
#line 3672
	D2ASSERT(hUnit);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (D2CommonITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 3680
		D2ASSERT(hHandItem);
	}
	else
		ItemChangeModeAndPage(hHandItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	hInventory = hUnit->ptInventory;
#line 3688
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
#line 3701
		FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	if (!D2CommonINVENTORYPlaceItemAt(hInventory, hHandItem, D2CommonUnitGetX(hHandItem), D2CommonUnitGetY(hHandItem), D2CommonUnitGetInvRecordIndex(hUnit, bPage), 1, bPage))
	{
#line 3706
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
#line 3834
	D2ASSERT(hItem);
	if (hItem->dwMode == 0)
		ItemCmdGridToCursorEx(ptCmd, &tInfo);
	else if (hItem->dwMode == 4)
		ItemCmdCursorToGridEx(ptCmd, &tInfo);
}

void __fastcall ItemOnToBelt(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	DWORD hInventory;
	BOOL fOwn;
	int nMode;
	BYTE bPage;

#line 3850
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	}
	else
	{
		fOwn = FALSE;
		if (hOwner == UnitGetPlayer())
			fOwn = TRUE;
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, fOwn);
	}
	if (hOwner != UnitGetPlayer())
		return;
	D2CommonUnitSetX(hItem, ptCmd->wX);
	D2CommonUnitSetY(hItem, ptCmd->wY);
	hInventory = hOwner->ptInventory;
#line 3871
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
	{
		D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem));
		if (D2CommonITEMSTestCharmActive(hItem, hOwner))
			ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
		D2CommonINVENTORYSetCursorItem(hInventory, 0);
		CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
	}
	UISendMouseMove();
	ItemDestroyStatList(hItem);
	UINPCMenuOnBeltItemPut(ptCmd->dwItemId);
}

void __fastcall ItemOnToBeltEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 3912
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
		ItemChangeModeAndPage(hItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, TRUE);
	D2CommonUnitSetX(hItem, tInfo.wX);
	D2CommonUnitSetY(hItem, tInfo.wY);
	hInventory = hUnit->ptInventory;
#line 3928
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

void __fastcall ItemOnBeltToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hBeltItem;
	UNIT *hRemove;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

#line 3966
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hBeltItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	hInventory = hOwner->ptInventory;
#line 3972
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBeltItem);
	if (!hRemove)
		return;
#line 3980
	D2ASSERT(hRemove == hBeltItem);
	D2CommonINVENTORYClearBeltSlot(hInventory, ptCmd->wX);
	UIPanelResetBeltHover();
	UIPanelSetBeltBoxHasItem(ptCmd->wX, 0);
	if (D2CommonITEMSTestCharmActive(hBeltItem, hOwner))
		ItemRemoveStatsFromUnit(hBeltItem, hOwner, FALSE, TRUE);
	if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 32))
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hBeltItem, 0, 0, nMode, FALSE, bPage);
		D2CommonINVENTORYSetCursorItem(hInventory, hBeltItem);
		CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		ItemDestroyStatList(hBeltItem);
		return;
	}
	UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	CursorSetHeldItem(NULL);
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
#line 4019
	D2ASSERT(hUnit);
	hBeltItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	hInventory = hUnit->ptInventory;
#line 4024
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBeltItem);
	if (!hRemove)
		return;
#line 4033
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

static inline void ItemCmdCursorToBelt(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	bPage = ptCmd->bPage;
	nMode = ptCmd->bMode;
	ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	hInventory = hOwner->ptInventory;
#line 4072
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hItem, ptCmd->wX);
	D2CommonUnitSetY(hItem, ptCmd->wY);
	if (D2CommonITEMSTestCharmActive(hItem, hOwner))
		ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
	{
		if (!D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem)))
		{
#line 4083
			D2ASSERT(0);
		}
	}
	UISendMouseMove();
	ItemDestroyStatList(hItem);
}

static inline void ItemCmdBeltToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	hInventory = hOwner->ptInventory;
#line 4141
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 4143
	D2ASSERT(hRemove);
#line 4144
	D2ASSERT(hRemove == hItem);
	if (D2CommonITEMSTestCharmActive(hItem, hOwner))
		ItemRemoveStatsFromUnit(hItem, hOwner, FALSE, TRUE);
	D2CommonINVENTORYClearBeltSlot(hInventory, ptCmd->wX);
	bPage = ptCmd->bPage;
	nMode = ptCmd->bMode;
	ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBeltCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;

#line 4199
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 4202
	D2ASSERT(hItem);
	if (hItem->dwMode == 2)
		ItemCmdBeltToCursor(ptCmd);
	else if (hItem->dwMode == 4)
		ItemCmdCursorToBelt(ptCmd);
}

static inline void ItemCmdCursorToBeltEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 4101
	D2ASSERT(hUnit);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 4104
	D2ASSERT(hHandItem);
	bPage = ptInfo->bPage;
	nMode = ptInfo->bMode;
	ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	hInventory = hUnit->ptInventory;
#line 4109
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hHandItem, ptInfo->wX);
	D2CommonUnitSetY(hHandItem, ptInfo->wY);
	if (D2CommonITEMSIsA(hHandItem, 13))
		ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	if (D2CommonINVENTORYAddItem(hInventory, hHandItem, 2))
	{
		if (!D2CommonINVENTORYPlaceBeltItem(hInventory, hHandItem, D2CommonUnitGetX(hHandItem)))
		{
#line 4122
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
#line 4169
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 4172
	D2ASSERT(hItem);
	hInventory = hUnit->ptInventory;
#line 4175
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 4177
	D2ASSERT(hRemove);
#line 4178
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
#line 4239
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
#line 4253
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

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hItem)
		return;
	if (ptCmd->bStat >= 204 && ptCmd->bStat <= 213)
	{
		hList = D2CommonStatsGetListWithStateOrFlag(hItem, 0, 64);
		if (hList)
		{
			D2CommonStatsListSetValueB(hList, ptCmd->bStat, ptCmd->dwValue);
			if (UnitGetPlayer() && hItem->dwMode == 1)
				D2CommonSkillsUpdateItemSkills(UnitGetPlayer(), hItem, FALSE);
		}
	}
	else
	{
		if (ptCmd->bGate == 1)
			D2CommonStatsUnitSetValue(hItem, ptCmd->bStat, ptCmd->dwValue);
		if (UnitGetPlayer())
			ItemValidateWornItems(UnitGetPlayer(), 0);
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
#line 4483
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
#line 4503
	D2ASSERT(hItem);
	D2CommonITEMSDataSetFlags(hItem, 4, 1);
	CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
}

void __fastcall ItemOnFlag(SCMD_39 *ptCmd)
{
	UNIT *hItem;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 4516
	D2ASSERT(hItem);
	D2CommonITEMSDataSetFlags(hItem, ptCmd->dwMask, ptCmd->dwSet);
}

void __fastcall ItemOnBodyLocToGrid(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	int nMode;
	BYTE bPage;

	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 4526
	D2ASSERT(hUnit);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, 0);
	hInventory = hUnit->ptInventory;
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 4537
	D2ASSERT(hRemove);
#line 4538
	D2ASSERT(hRemove == hItem);
	D2CommonITEMSUpdateSet(hUnit, hRemove, 1);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemDestroyStatList(hRemove);
	D2CommonINVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
	GfxUnitLoadSet(hUnit, 0);
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 4553
			D2ASSERT(hItem);
		}
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	}
	if (hUnit != UnitGetPlayer())
		return;
	UIInvClearDescAndSelection();
	if (ptCmd->bBodyLoc == 4)
		sgwRArmClass = 0;
	else if (ptCmd->bBodyLoc == 5)
		sgwLArmClass = 0;
	if (D2CommonINVENTORYPlaceItemAt(hInventory, hItem, ptCmd->wX, ptCmd->wY, dwGrid, 1, 0))
	{
		if (D2CommonINVENTORYAddItem(hInventory, hItem, 1))
		{
			D2CommonITEMSSetCategory(hItem, 0);
			D2CommonINVENTORYSetCursorItem(hInventory, 0);
			DWORD hCursorItem;
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
			ItemValidateWornItems(hUnit, 0);
		}
		else
		{
			FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
			return;
		}
	}
	else
	{
#line 4578
		D2ASSERT(0);
	}
	ItemDestroyStatList(hItem);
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
#line 4601
	D2ASSERT(hUnit);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, 0);
	hInventory = hUnit->ptInventory;
#line 4606
	D2ASSERT(hInventory);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, tInfo.bCategory);
#line 4608
	D2ASSERT(hItem);
	GfxPlayerRevive(hUnit);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	D2CommonINVENTORYGetEquipField(hUnit, hInventory, &hItem, tInfo.bCategory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 4614
	D2ASSERT(hRemove);
#line 4615
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemDestroyStatList(hRemove);
	D2CommonINVENTORYClearLocSlot(hInventory, tInfo.bCategory);
	GfxUnitLoadSet(hUnit, 0);
	if (D2CommonITEMSMaskFlags(tInfo.dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 4630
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
#line 4662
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
#line 4678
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

void __fastcall ItemOnToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 4698
	D2ASSERT(hUnit);
	if (UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM))
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
	hInventory = hUnit->ptInventory;
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemOnToCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 4724
	D2ASSERT(hUnit);
	if (UnitGetFromId(ptCmd->dwId, UNIT_ITEM))
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	hInventory = hUnit->ptInventory;
#line 4731
	D2ASSERT(hInventory);
	D2CommonINVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemOnToSocket(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	DWORD hCtrlInventory;
	WORD wX, wY;
	BYTE bPage;

	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	if (!hUnit)
		return;
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		bPage = ptCmd->bPage;
		wX = ptCmd->wX;
		wY = ptCmd->wY;
		ItemChangeModeAndPage(hItem, ptCmd->wX, wY, ptCmd->bMode, FALSE, bPage);
	}
	else
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
	hInventory = hUnit->ptInventory;
#line 4762
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 1))
	{
		if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 8))
		{
			hCtrlInventory = UnitGetPlayer()->ptInventory;
#line 4768
			D2ASSERT(hCtrlInventory);
			D2CommonINVENTORYSetCursorItem(hCtrlInventory, 0);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hCtrlInventory));
		}
		ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
		D2CommonStatsUnitRebuildExport(hItem, hUnit);
	}
	if (hItem)
		ItemDestroyStatList(hItem);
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
#line 4810
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 1))
	{
		if (!D2CommonITEMSMaskFlags(tInfo.dwFlags, 8))
		{
			hCtrlInventory = UnitGetPlayer()->ptInventory;
#line 4816
			D2ASSERT(hCtrlInventory);
			D2CommonINVENTORYSetCursorItem(hCtrlInventory, 0);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hCtrlInventory));
		}
		ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
		D2CommonStatsUnitRebuildExport(hItem, hUnit);
	}
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnGridToBodyLoc(SCMD_ITEM *ptCmd)
{
	int nCategory;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hGridItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	int nMode;
	BYTE bPage;

	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
#line 4865
	D2ASSERT(hInventory);
	hGridItem = NULL;
	if (hOwner == hPlayer)
	{
		hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 4869
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
#line 4871
		D2ASSERT(hRemove);
#line 4872
		D2ASSERT(hGridItem == hRemove);
		dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, 0);
		D2CommonINVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, 0);
		UIInvClearDescAndSelection();
		UISendMouseMove();
	}
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 4883
		D2ASSERT(hGridItem);
	}
	else if (!hGridItem)
	{
		hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 4886
		D2ASSERT(hGridItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hGridItem, 0, 0, nMode, FALSE, bPage);
	}
	D2CommonITEMSSetCategory(hGridItem, ptCmd->bBodyLoc);
	nCategory = 3;
	if (ptCmd->bBodyLoc == 11 || ptCmd->bBodyLoc == 12)
		nCategory = 4;
	if (!D2CommonINVENTORYAddItem(hInventory, hGridItem, nCategory))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hGridItem, ptCmd->bBodyLoc))
		return;
	GfxPlayerRevive(hOwner);
	D2CommonINVENTORYOfferAddDelta(hInventory, hGridItem);
	GfxUnitLoadSet(hOwner, 0);
	ItemAddStatsToUnit(hGridItem, hOwner, 0, FALSE);
	ItemRecountWornItems(hOwner, TRUE);
	ItemValidateWornItems(hOwner, 1);
	ItemDestroyStatList(hGridItem);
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
#line 4938
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 4941
	D2ASSERT(hInventory);
	hGridItem = NULL;
	if (hUnit == hPlayer)
	{
		hGridItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 4947
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
#line 4949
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
#line 4959
		D2ASSERT(hGridItem);
	}
	else if (!hGridItem)
	{
		hGridItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 4965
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

DWORD __fastcall ItemCalcFourIfListed(DWORD dwValue)
{
	DWORD i;

	for (i = 0; i < sgtItemData.sgn1010e880[0]; i++)
		if (dwValue == sgtItemData.sgadw1010e86c[i])
			return 4;
	return 3;
}

UNIT *__fastcall ItemOnRemake(SCMD_ITEM *ptCmd)
{
	int nCategory;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hGridItem;
	UNIT *hBeltItem;
	UNIT *hHandItem;
	DWORD hInventory;
	DWORD dwGrid;

	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
#line 5031
	D2ASSERT(hInventory);
	hItem = NULL;
	if (hOwner->eType == UNIT_PLAYER)
	{
		if (ptCmd->bMode == 0 && hOwner == hPlayer)
		{
			UNIT *hRemove;

			hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 5039
			D2ASSERT(hGridItem);
			hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
#line 5041
			D2ASSERT(hRemove);
			if (D2CommonITEMSTestCharmActive(hRemove, hOwner))
				ItemRemoveStatsFromUnit(hRemove, hOwner, FALSE, TRUE);
			dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, ptCmd->bPage);
			D2CommonINVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, ptCmd->bPage);
			UIInvClearDescAndSelection();
			UnitDestroyById(hGridItem->dwId, hGridItem->eType);
			if (ptCmd->bPage == 255)
			{
#line 5055
				FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
				return NULL;
			}
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
			ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hOwner, hItem);
			if (D2CommonITEMSTestCharmActive(hRemove, hOwner))
				ItemAddStatsToUnit(hRemove, hOwner, 0, FALSE);
			UISendMouseMove();
		}
		else if (ptCmd->bMode == 1)
		{
			UNIT *hRemove;
			UNIT *hWorn;

			hWorn = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
			if (!hWorn)
			{
				GfxPlayerRevive(hOwner);
				return NULL;
			}
			ItemTakeOffBodyLoc(hOwner, hInventory, &hWorn, ptCmd);
			hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hWorn);
#line 5085
			D2ASSERT(hRemove);
			D2CommonITEMSUpdateSet(hOwner, hRemove, 1);
			ItemRemoveStatsFromUnit(hRemove, hOwner, 0, 1);
			D2CommonINVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
			GfxUnitLoadSet(hOwner, 0);
			UnitDestroyById(hWorn->dwId, hWorn->eType);
			hWorn = NULL;
			if (hOwner == hPlayer)
			{
				UIInvClearDescAndSelection();
				if (ptCmd->bBodyLoc == 4)
					sgwRArmClass = 0;
				else if (ptCmd->bBodyLoc == 5)
					sgwLArmClass = 0;
			}
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
			D2CommonITEMSSetCategory(hItem, ptCmd->bBodyLoc);
			nCategory = 3;
			if (ptCmd->bBodyLoc == 11 || ptCmd->bBodyLoc == 12)
				nCategory = 4;
			if (!D2CommonINVENTORYAddItem(hInventory, hItem, nCategory))
			{
				FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
				return NULL;
			}
			if (!ItemForceToBodyLoc(hInventory, hItem, ptCmd->bBodyLoc))
				return NULL;
			GfxPlayerRevive(hOwner);
			D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
			GfxUnitSetAllModesLoaded(hOwner, 0);
			if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
				GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
			GfxUnitLoadSet(hOwner, 0);
			if (hOwner == UnitGetPlayer())
			{
				ItemSetWeaponClass(hItem, ptCmd->bBodyLoc);
				if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 8))
				{
					D2CommonINVENTORYSetCursorItem(hInventory, 0);
					CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
				}
			}
			ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
			ItemRecountWornItems(hOwner, TRUE);
			UISendMouseMove();
		}
		else if (ptCmd->bMode == ITEM_MODE_INVBELT && hOwner == hPlayer)
		{
			UNIT *hRemove;

			hBeltItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 5144
			D2ASSERT(hBeltItem);
			hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBeltItem);
#line 5146
			D2ASSERT(hRemove);
#line 5147
			D2ASSERT(hRemove == hBeltItem);
			D2CommonINVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hBeltItem));
			UIPanelResetBeltHover();
			UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hBeltItem), 0);
			if (D2CommonITEMSTestCharmActive(hBeltItem, hOwner))
				ItemRemoveStatsFromUnit(hBeltItem, hOwner, FALSE, TRUE);
			UnitDestroyById(hBeltItem->dwId, hBeltItem->eType);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 5161
			D2ASSERT(ptCmd->bMode == ITEM_MODE_INVBELT);
			D2CommonUnitSetX(hItem, ptCmd->wX);
#line 5163
			D2ASSERT(ptCmd->wX < 16);
			D2CommonUnitSetY(hItem, ptCmd->wY);
			if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
			{
#line 5169
				if (!D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem)))
				{
#line 5169
					D2ASSERT(0);
				}
				if (D2CommonITEMSTestCharmActive(hItem, hOwner))
					ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
				D2CommonINVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
				UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
				UISendMouseMove();
				if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1024))
					GfxUnitAddOverlay(hItem, 70, 2, 0, 0, 0, 0, 0);
			}
			else
			{
#line 5183
				D2FATAL("[RECREATE ITEM BELT] Could not add to inventory!");
			}
		}
		else if (ptCmd->bMode == 4 && hOwner == hPlayer)
		{
			hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 5194
			D2ASSERT(hHandItem);
			UIPanelResetBeltHover();
			UnitDestroyById(hHandItem->dwId, hHandItem->eType);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
			D2CommonUnitSetX(hItem, ptCmd->wX);
			D2CommonUnitSetY(hItem, ptCmd->wY);
			D2CommonINVENTORYSetCursorItem(hInventory, hItem);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
			UISendMouseMove();
		}
	}
	if (hItem)
		ItemDestroyStatList(hItem);
	return hItem;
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
	DWORD hInventory;
	DWORD dwGrid;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 5231
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 5233
	D2ASSERT(hInventory);
	hItem = NULL;
	if (hUnit->eType != UNIT_PLAYER)
		return NULL;
	if (hUnit == hPlayer && tInfo.bMode == 0)
	{
		UNIT *hRemove;

		hGridItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 5242
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
#line 5244
		D2ASSERT(hRemove == hGridItem);
		if (D2CommonITEMSTestCharmActive(hRemove, hUnit))
			ItemRemoveStatsFromUnit(hRemove, hUnit, FALSE, TRUE);
		dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, tInfo.bPage);
		D2CommonINVENTORYRemoveItemAt(hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, tInfo.bPage);
		UIInvClearDescAndSelection();
		UnitDestroyById(hGridItem->dwId, hGridItem->eType);
		if (tInfo.bPage == 255)
		{
#line 5258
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
#line 5286
		D2ASSERT(hRemove == hBodyItem);
		ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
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
#line 5346
		D2ASSERT(hBeltItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBeltItem);
#line 5348
		D2ASSERT(hRemove == hBeltItem);
		D2CommonINVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hBeltItem));
		UIPanelResetBeltHover();
		UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hBeltItem), 0);
		if (D2CommonITEMSTestCharmActive(hBeltItem, hUnit))
			ItemRemoveStatsFromUnit(hBeltItem, hUnit, FALSE, TRUE);
		UnitDestroyById(hBeltItem->dwId, hBeltItem->eType);
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 5362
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
#line 5372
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
#line 5392
			D2FATAL("[RECREATE ITEM BELT] Could not add to inventory!");
		}
	}
	else if (hUnit == hPlayer && tInfo.bMode == 4)
	{
		hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 5405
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

#line 5440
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

static void __fastcall ItemOnStatListCallback(DWORD dwUnit, DWORD dwState)
{
	D2CommonStatsUnitSetActiveStateBit(dwUnit, dwState, 0);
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
#line 5503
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
		D2CommonITEMSUpdateSet(hUnit, hItem, 1);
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
		D2CommonITEMSUpdateSet(hUnit, hItem, 0);
		ItemValidateWornItems(hUnit, 1);
	}
}

void __fastcall ItemOnRemakeOnCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hNewItem;
	DWORD hInventory;

#line 5531
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 5534
	D2ASSERT(hUnit);
	UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	hNewItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 4, ptCmd, FALSE);
#line 5537
	D2ASSERT(hNewItem);
	D2CommonStatsUnitSetValue(hNewItem, 70, 1);
	hInventory = hUnit->ptInventory;
	D2CommonINVENTORYSetCursorItem(hInventory, hNewItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemOnRemakeOnCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hNewItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 5557
	D2ASSERT(hUnit);
	UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	hNewItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 5560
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
#line 5586
		D2ASSERT(hInvItem);
		if (D2CommonINVENTORYNodeGetCategory(hNode) != 3 && (D2CommonINVENTORYNodeGetCategory(hNode) != 1 || !D2CommonITEMSTestCharmActive(hInvItem, ptUnit)))
			continue;
		GfxPlayerRevive(ptUnit);
		D2CommonINVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hInvItem);
#line 5597
		D2ASSERT(hRemove);
#line 5598
		D2ASSERT(hRemove == hInvItem);
		if (D2CommonINVENTORYNodeGetCategory(hNode) == 3)
			D2CommonINVENTORYClearLocSlot(hInventory, D2CommonINVENTORYFindSlotIndex(hInventory, hInvItem));
		D2CommonITEMSUpdateSet(ptUnit, hRemove, 1);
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

static void __fastcall sDeadReferences(void)
{
	ItemRollQualityMods(0, 0);
}
