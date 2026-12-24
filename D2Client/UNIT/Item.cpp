#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UNIT\\Item.cpp"
#define D2RE_NO_PROGRAM_NEW
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

static WORD sgwRArmClass;
static WORD sgwLArmClass;

static void __fastcall ItemSetLightColor(UNIT *ptUnit);
static void __fastcall ItemChangeModeAndPage(UNIT *ptItem, WORD wX, WORD wY, int nMode, BOOL fRoom, BYTE bPage);
static void __fastcall ItemOnBodyLocCursorForPutOn(SCMD_ITEM *ptCmd);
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
#define ITEMSIsWeapon(hItem)	D2CommonITEMSIsWeaponRaw((DWORD)(hItem))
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

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};

static void __fastcall ItemSetLightColor(UNIT *ptUnit);
static void __fastcall ItemSetLightRadius(UNIT *ptUnit);
void __fastcall ItemSetListStatLights(UNIT *ptUnit, DWORD dwItem, DWORD dwClearList);
static UNIT *__fastcall ItemCreateFromMessage(DWORD dwItemId, WORD wClass, WORD wX, WORD wY, DWORD dwMode, SCMD_ITEM *ptCmd, BOOL fOwn);
static void __fastcall ItemRollQualityMods(UNIT *hItem, SCMD_ITEM *ptCmd);
static int __fastcall ItemFindBookRow(UNIT *hItem, BOOL fScroll);
static void __fastcall ItemRollRareMods(UNIT *hItem, int nLevel);
static int __fastcall ItemRollMagicSuffix(UNIT *hItem, BOOL fForce, BOOL fApply);
static int __fastcall ItemRollMagicPrefix(UNIT *hItem, BOOL fForce, BOOL fApply);
static void __fastcall ItemRollMagicMods(UNIT *hItem, int nLevel);
static void __fastcall ItemRollSetMods(UNIT *hItem);
static void __fastcall ItemRollHighQualityMods(UNIT *hItem, int nLevel);
static int __fastcall ItemCalcPercentMin(int nValue, int nPercent, int nMin);
static void __fastcall ItemRecountWornItems(UNIT *hUnit);
static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce);
static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem);
static void __fastcall ItemValidateWornItems(UNIT *hUnit);

static struct
{
	ITEMSOUND sgatItemSound[37];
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
		{ 198, 12 },
		{ 199, 12 },
		{ 200, 12 },
		{ 201, 12 },
		{ 204, 12 },
		{ 205, 12 },
		{ 206, 12 },
		{ 207, 12 },
		{ 209, 12 },
		{ 210, 12 },
		{ 213, 12 },
		{ 214, 12 },
		{ 215, 12 },
		{ 216, 12 },
		{ 217, 12 },
		{ 219, 12 },
		{ 220, 12 },
		{ 221, 12 },
		{ 222, 12 },
		{ 223, 14 },
		{ 225, 12 },
		{ 226, 14 },
		{ 228, 12 },
		{ 229, 12 },
		{ 230, 12 },
		{ 231, 10 },
		{ 232, 12 },
		{ 233, 12 },
		{ 234, 12 },
		{ 235, 12 },
		{ 236, 12 },
		{ 237, 12 },
		{ 202, 12 },
		{ 203, 12 },
		{ 211, 12 },
		{ 212, 12 },
	},
	{
		37, 0,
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
	int nRadius;

	nRadius = D2CommonStatsGetTotalValue(ptUnit, 89) + 13;
	if (dwLight)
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
		if (dwItem)
			nValue = D2CommonStatsGetTotalValue(dwItem, sgtItemData.sgatStatFn[i].nStat);
		else
		{
			hList = D2CommonStatsFindListByMask(ptUnit, 4096);
#line 211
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
	if (!hUnit)
		return;
	if (hUnit->eType != UNIT_MONSTER)
	{
		if (hUnit->eType == UNIT_PLAYER)
			D2CommonINVENTORYFindEquippedMatch(hUnit->ptInventory);
		if (!D2CommonITEMSDataTestFlags(hItem, 256) || dwArg3)
			D2CommonStatsUnitRemoveDye(hUnit, hItem);
	}
	if (dwClampToMax)
		D2CommonStatsUnitClampToMax(hUnit);
	ItemSetListStatLights(hUnit, (DWORD)hItem, 0);
}

void __fastcall ItemChangeMode(UNIT *ptUnit, DWORD hRoom, int nX, int nY, int nMode, BOOL fNewItem)
{
	ITEMSTXT *ptItemStats;
	DWORD dwArg;
	DWORD dwInst;

#line 1497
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
			SoundInstCreateOrReuse(208, ptUnit, 0, 0, 0);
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
		SoundInstCreateOrReuse(224, NULL, 0, 0, 0);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		break;
	case 0:
	case 1:
	case 2:
	case 6:
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		break;
	default:
#line 1541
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
#line 1589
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
#line 1615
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

#line 1641
	D2ASSERT(ptCmd);
	hNewItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, ptCmd->bMode, ptCmd, FALSE);
#line 1644
	D2ASSERT(hNewItem);
	ItemDestroyStatList(hNewItem);
}

static inline void ItemInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 363
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEM_RANDOM(&hItem->tSeed, nMaxAC - nMinAC) + nMinAC;
#line 368
	D2ASSERT(nACValue <= nMaxAC);
	D2CommonStatsUnitSetValue(hItem, 31, nACValue);
}

static inline void ItemInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD hList;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 381
	D2ASSERT(ptItemStats);
	D2CommonStatsUnitSetValue(hItem, 22, ptItemStats->maxdam);
	D2CommonStatsUnitSetValue(hItem, 21, ptItemStats->mindam);
	if (ptItemStats->maxmisdam)
	{
		hList = D2CommonStatsFindListByMask(hItem, 64);
		D2CommonStatsListSetValueA(hList, 159, ptItemStats->minmisdam);
		D2CommonStatsListSetValueA(hList, 160, ptItemStats->maxmisdam);
	}
}

static inline void ItemInitStats(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	ITEMSTXT *ptItemStats;

	if (D2CommonITEMSGetType(hItem) == 4)
	{
		D2CommonSeedRand(&hItem->tSeed, 100);
		D2CommonStatsUnitSetValue(hItem, 14, ptCmd->dwQuantity);
	}
	else if (D2CommonITEMSGetType(hItem) == 5 || D2CommonITEMSGetType(hItem) == 6)
	{
		D2CommonSeedRand(&hItem->tSeed, 100);
		D2CommonStatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
	}
	else
	{
		ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
		if (D2CommonITEMSIsArmor(hItem))
		{
			D2CommonStatsUnitSetValue(hItem, 20, ptItemStats->block);
			D2CommonStatsUnitSetValue(hItem, 67, -ptItemStats->speed);
			D2CommonSeedRand(&hItem->tSeed, 100);
			D2CommonStatsUnitSetValue(hItem, 72, ptCmd->wDurability);
			D2CommonStatsUnitSetValue(hItem, 73, ptCmd->wMaxDurability);
			ItemInitArmorClass(hItem);
		}
		else if (D2CommonITEMSIsWeapon(hItem))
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
			if (D2CommonITEMSGetType(hItem) == 11)
				D2CommonITEMSRollElixirKind(hItem);
		}
	}
	D2CommonITEMSDataSetPage(hItem, ptCmd->bPage);
	D2CommonITEMSDataSetModType(hItem, ptCmd->bModType);
	if (D2CommonITEMSGetType(hItem) == 10)
		D2CommonITEMSDataSetGfxIndex(hItem, D2CommonSeedRand(&hItem->tSeed, 5));
	if (D2CommonITEMSGetType(hItem) == 12)
		D2CommonITEMSDataSetGfxIndex(hItem, D2CommonSeedRand(&hItem->tSeed, 3));
	ItemRollQualityMods(hItem, ptCmd);
}

static UNIT *__fastcall ItemCreateFromMessage(DWORD dwItemId, WORD wClass, WORD wX, WORD wY, DWORD dwMode, SCMD_ITEM *ptCmd, BOOL fOwn)
{
	UNIT *hItem;
	DWORD dwSeed;

	hItem = UnitCreateById(dwItemId, wClass, wX, wY, UNIT_ITEM, dwMode);
	if (!hItem)
	{
		hItem = ItemOnRemake(ptCmd);
#line 1353
		D2ASSERTMSG(hItem, "Item already exists on the client AND it could not be recreated!");
		return hItem;
	}
	dwSeed = ptCmd->dwInitSeed;
	hItem->dwInitSeed = dwSeed;
	D2CommonSeedSet(&hItem->tSeed, dwSeed);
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
		dwSeed = D2CommonITEMSGetItemSeedValue(hItem);
		D2CommonSeedSet(D2CommonITEMSGetItemSeed(hItem), dwSeed);
		D2CommonITEMSDataSetFlags(hItem, 2048, D2CommonITEMSMaskFlags(ptCmd->dwFlags, 2048));
#line 1375
		D2ASSERT(ptCmd->wLevelId != 0);
		D2CommonITEMSSetLevelId(hItem, ptCmd->wLevelId);
	}
	if (D2CommonITEMSGetType(hItem) == 7)
	{
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, ptCmd->wUniqueOrSetRow);
		D2CommonITEMSSetNameBuffer(hItem, ptCmd->field_32);
		D2CommonITEMSDataSetEarLevel(hItem, ptCmd->field_07);
		D2CommonITEMSDataSetFlags(hItem, 32768, D2CommonITEMSMaskFlags(ptCmd->dwFlags, 32768));
	}
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 2))
	{
		D2CommonITEMSDataSetFlags(hItem, 2, 0);
		if (fOwn && !D2CommonITEMSDataTestFlags(hItem, 16))
			MsgSendCommandDword(55, dwItemId);
	}
	D2CommonITEMSDataSetMagicPrefix(hItem, ptCmd->wMagicPrefix);
	D2CommonITEMSDataSetMagicSuffix(hItem, ptCmd->wMagicSuffix);
	ItemInitStats(hItem, ptCmd);
	return hItem;
}

static inline void ItemChooseListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
#line 399
	D2ASSERT(*pnCount < MAX_CHOOSE_LIST);
	ITEMCHOOSENODE *ptNode = &ptChooseList[*pnCount];
	int nNext = *pnCount + 1;
	ptNode->ptStat = ptStat;
	ptNode->nIndex = nIndex;
	*pnCount = nNext;
}

static inline ITEMCHOOSENODE *ItemChooseListPick(UNIT *hItem, ITEMCHOOSENODE *ptChooseList, int nCount)
{
	int nFindIndex;

	void *t07 = D2CommonITEMSGetItemSeed(hItem);
	nFindIndex = D2CommonSeedRand(t07, nCount);
#line 415
	D2ASSERT(nFindIndex < nCount);
	return &ptChooseList[nFindIndex];
}

static inline void ItemRollQuality(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	ITEMRATIOTXT *ptRatio;
	DWORD hSeed;
	int nChance;
	DWORD i;

	ptRatio = (ITEMRATIOTXT *)D2CommonItemTblsGetItemRatio(hItem->dwClassId, GameGetDifficulty());
#line 1118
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

static int ItemLowQualityDefense(int nDefense)
{
	nDefense = nDefense * 75 / 100;
	if (nDefense <= 0)
		return 1;
	return nDefense;
}

static inline void ItemMakeLowQuality(UNIT *hItem)
{
	COUNTEDDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	DWORD dwCount;
	DWORD hSeed, hList;

	ptDataTblDesc = (COUNTEDDATATBLDESC *)D2CommonItemTblsGetLowQualityItemDesc();
#line 977
	D2ASSERT(ptDataTblDesc);
	dwCount = ptDataTblDesc->dwSize;
	hSeed = (DWORD)D2CommonITEMSGetItemSeed(hItem);
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, ITEM_RANDOM(hSeed, dwCount));
	if (D2CommonITEMSTestTypeHasDurability(hItem))
		D2CommonSeedRand(&hItem->tSeed, 100);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 987
	D2ASSERT(ptItemStats);
	hList = D2CommonStatsFindListByMask(hItem, 64);
	if (D2CommonITEMSIsWeapon(hItem))
	{
		D2CommonStatsUnitSetValue(hItem, 22, ItemCalcPercentMin(D2CommonStatsUnitGetBaseValue(hItem, 22), 75, 1));
		D2CommonStatsUnitSetValue(hItem, 21, ItemCalcPercentMin(D2CommonStatsUnitGetBaseValue(hItem, 21), 75, 0));
		if (D2CommonITEMSGetTypeThrowable(hItem))
		{
			D2CommonStatsListSetValueB(hList, 159, ItemCalcPercentMin(D2CommonStatsGetTotalValue(hItem, 159), 75, 0));
			D2CommonStatsListSetValueB(hList, 160, ItemCalcPercentMin(D2CommonStatsGetTotalValue(hItem, 160), 75, 0));
		}
	}
	else if (D2CommonITEMSIsArmor(hItem))
		D2CommonStatsUnitSetValue(hItem, 31, ItemLowQualityDefense(D2CommonStatsUnitGetBaseValue(hItem, 31)));
}

static inline void ItemMakeUnique(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	DWORD dwUnique;

	D2CommonITEMSDataSetUniqueOrSetRow(hItem, -1);
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, ptCmd->wUniqueOrSetRow);
	dwUnique = D2CommonItemTblsGetUniqueItem(D2CommonITEMSDataGetUniqueOrSetRow(hItem));
	if (dwUnique)
		D2CommonITEMSModsApply(3, hItem, dwUnique, 0, 0);
	else
#line 842
		D2FATAL("This is bad! Very bad! Server determines modtype!");
}

static void __fastcall ItemClearMagicAffixes(UNIT *hItem, DWORD i)
{
	D2CommonITEMSDataSetMagicPrefixAt(hItem, -1, i);
	D2CommonITEMSDataSetMagicSuffixAt(hItem, -1, i);
}

static __inline void __fastcall ItemSetBookSpell(UNIT *hItem, BOOL fScroll)
{
	D2CommonITEMSDataSetMagicSuffixAt(hItem, ItemFindBookRow(hItem, fScroll), 0);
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

static inline void __fastcall ItemMakeNormal(UNIT *hItem, int nLevel)
{
	switch (D2CommonITEMSGetType(hItem))
	{
	case 18:
		ItemSetBookSpell(hItem, FALSE);
		break;
	case 22:
		ItemSetBookSpell(hItem, TRUE);
		break;
	default:
		D2CommonITEMSAddRandomSkillStatsByType(hItem, nLevel);
		if (!D2CommonITEMSGetTypeHasInv(hItem))
			break;
		if (D2CommonITEMSGetTypeStackable(hItem))
			break;
		if (D2CommonITEMSIsWeapon(hItem) || D2CommonITEMSGetType(hItem) == 2 || D2CommonITEMSGetType(hItem) == 37)
			D2CommonSeedRand(D2CommonITEMSGetItemSeed(hItem), 100);
	}
}

static void __fastcall ItemRollQualityMods(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	DWORD eModType;
	DWORD i;

	for (i = 0; i < 3; i++)
		ItemClearMagicAffixes(hItem, i);
	ItemClearRareAffixes(hItem);
#line 1174
	D2ASSERT(ITEMSDataGetModType(hItem) != ITEMMODTYPE_ANY);
	ItemRollQuality(hItem, ptCmd);
	eModType = ITEMSDataGetModType(hItem);
	if (!D2CommonITEMSDataTestFlags(hItem, 16))
		return;
	switch (eModType)
	{
	case 1:
		ItemMakeLowQuality(hItem);
		break;
	case 2:
		if (D2CommonITEMSGetType(hItem) == 40)
			D2CommonITEMSDataSetUniqueOrSetRow(hItem, ptCmd->wUniqueOrSetRow);
		ItemMakeNormal(hItem, ptCmd->wLevelId);
		break;
	case 3:
		ItemClearUniqueOrSetRow(hItem);
		ItemRollHighQualityMods(hItem, ptCmd->wLevelId);
		break;
	case 6:
		ItemClearRareAffixes(hItem);
		ItemRollRareMods(hItem, ptCmd->wLevelId);
		break;
	case 4:
		ItemRollMagicMods(hItem, ptCmd->wLevelId);
		break;
	case 7:
		ItemMakeUnique(hItem, ptCmd);
		break;
	case 5:
		ItemClearUniqueOrSetRow(hItem);
		ItemRollSetMods(hItem);
		break;
	default:
#line 1225
		D2ASSERT(0);
	}
}

static int __fastcall ItemFindBookRow(UNIT *hItem, BOOL fScroll)
{
	ITEMSTXT *ptItemStats;
	COUNTEDDATATBLDESC *ptBookModsDataTblDesc;
	BOOKSTXT *ptBookMods;
	BOOKSTXT *ptMod;
	int nIndex;
	DWORD i;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 639
	D2ASSERT(ptItemStats);
	ptBookModsDataTblDesc = (COUNTEDDATATBLDESC *)D2CommonItemTblsGetBookDesc();
#line 641
	D2ASSERT(ptBookModsDataTblDesc);
	ptBookMods = (BOOKSTXT *)ptBookModsDataTblDesc->ptItemMods;
	nIndex = -1;
#line 644
	D2ASSERT(ptBookMods);
	for (i = 0, ptMod = ptBookMods; i < ptBookModsDataTblDesc->dwSize; i++, ptMod++)
	{
		D2_OPAQUE(ptMod);
#line 647
		D2ASSERT(ptMod);
		if (fScroll)
		{
			if (ptItemStats->code == ptMod->scrollspellcode)
			{
				nIndex = i;
				break;
			}
		}
		else
		{
			if (ptItemStats->code == ptMod->bookspellcode)
			{
				nIndex = i;
				break;
			}
		}
	}
	return nIndex;
}

static inline int ItemChooseRareSuffix(UNIT *hItem)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptDesc;
	RAREAFFIXTXT *ptSuffixMods;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptDesc = (RAREITEMMODSDATATBLDESC *)D2CommonItemTblsGetRareAffixDesc();
	ptSuffixMods = ptDesc->ptSuffixes;
	nBase = ptSuffixMods - ptDesc->ptItemMods;
	nNum = ptDesc->ptPrefixes - ptSuffixMods;
	nCount = 0;
#line 574
	D2ASSERT(ptSuffixMods);
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptSuffixMods[i];
		D2_OPAQUE(ptMod);
#line 577
		D2ASSERT(ptMod);
		if (D2CommonITEMSModsTestRareFits(hItem, ptMod))
			ItemChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
#line 585
	D2ASSERT(nCount);
	ptChooseNode = ItemChooseListPick(hItem, atChooseList, nCount);
	D2_OPAQUE(ptChooseNode);
#line 588
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

static inline int ItemChooseRarePrefix(UNIT *hItem)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptDesc;
	RAREAFFIXTXT *ptPrefixMods;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptDesc = (RAREITEMMODSDATATBLDESC *)D2CommonItemTblsGetRareAffixDesc();
	ptPrefixMods = ptDesc->ptPrefixes;
	nBase = ptPrefixMods - ptDesc->ptItemMods;
	nNum = &ptDesc->ptItemMods[ptDesc->nSize] - ptPrefixMods;
	nCount = 0;
#line 610
	D2ASSERT(ptPrefixMods);
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptPrefixMods[i];
		D2_OPAQUE(ptMod);
#line 613
		D2ASSERT(ptMod);
		if (D2CommonITEMSModsTestRareFits(hItem, ptMod))
			ItemChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
#line 621
	D2ASSERT(nCount);
	ptChooseNode = ItemChooseListPick(hItem, atChooseList, nCount);
	D2_OPAQUE(ptChooseNode);
#line 624
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

static void __fastcall ItemRollRareMods(UNIT *hItem, int nLevel)
{
	DWORD hSeed;
	DWORD dwSide;
	int nPrefix, nSuffix, nPrefixes, nSuffixes, nMods, nMod, nOld, j;

	nPrefix = ItemChooseRarePrefix(hItem);
	nSuffix = ItemChooseRareSuffix(hItem);
	if (nPrefix == -1 || nSuffix == -1)
		return;
	D2CommonITEMSDataSetRarePrefix(hItem, nPrefix);
	D2CommonITEMSDataSetRareSuffix(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	hSeed = (DWORD)D2CommonITEMSGetItemSeed(hItem);
	for (nMods = D2CommonSeedRand(hSeed, 3) + 4; nMods; nMods--)
	{
		dwSide = D2CommonSeedNext(hSeed) & 1;
		if (nPrefixes != 3 && (nSuffixes == 3 || !dwSide))
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ItemRollMagicPrefix(hItem, TRUE, FALSE);
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = D2CommonITEMSDataGetMagicPrefixAt(hItem, j);
					if (nOld != -1)
					{
						MAGICAFFIXTXT *ptOld, *ptNew;

						ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(nOld);
						ptNew = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						D2CommonITEMSDataSetMagicPrefixAt(hItem, -1, nPrefixes);
						break;
					}
				}
				else
				{
					D2CommonITEMSDataSetMagicPrefixAt(hItem, nMod, nPrefixes);
					nPrefixes++;
					break;
				}
			}
		}
		else
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ItemRollMagicSuffix(hItem, TRUE, FALSE);
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = D2CommonITEMSDataGetMagicSuffixAt(hItem, j);
					if (nOld != -1)
					{
						MAGICAFFIXTXT *ptOld, *ptNew;

						ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(nOld);
						ptNew = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						D2CommonITEMSDataSetMagicSuffixAt(hItem, -1, nSuffixes);
						break;
					}
				}
				else
				{
					D2CommonITEMSDataSetMagicSuffixAt(hItem, nMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	for (j = 0; j < 3; j++)
	{
		nOld = D2CommonITEMSDataGetMagicPrefixAt(hItem, j);
		if (nOld != -1)
		{
			MAGICAFFIXTXT *ptOld;

			ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(nOld);
			D2CommonITEMSModsApply(0, hItem, ptOld, 0, 0);
		}
		nOld = D2CommonITEMSDataGetMagicSuffixAt(hItem, j);
		if (nOld != -1)
		{
			MAGICAFFIXTXT *ptOld;

			ptOld = (MAGICAFFIXTXT *)D2CommonItemTblsGetMagicAffix(nOld);
			D2CommonITEMSModsApply(0, hItem, ptOld, 0, 0);
		}
	}
	D2CommonITEMSAddRandomSkillStatsByType(hItem, nLevel);
}

static int __fastcall ItemRollMagicSuffix(UNIT *hItem, BOOL fForce, BOOL fApply)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	MAGICITEMMODSDATATBLDESC *ptDesc;
	MAGICAFFIXTXT *ptSuffixMods;
	MAGICAFFIXTXT *ptMod;
	int nBase, nNum, nCount, nLevel, nIndex, nForced, i;
	BOOL fFound;
	D2SEED *ptSeed;

	ptDesc = (MAGICITEMMODSDATATBLDESC *)D2CommonItemTblsGetMagicAffixDesc();
	nBase = ptDesc->ptSuffixes - ptDesc->ptItemMods;
	nCount = 0;
	nNum = ptDesc->ptPrefixes - ptDesc->ptSuffixes;
	nIndex = -1;
	ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
	if (D2CommonSeedRand(ptSeed, 2) || fForce)
	{
	nLevel = D2CommonITEMSGetLevelId(hItem);
	ptSuffixMods = ptDesc->ptSuffixes;
#line 439
	D2ASSERT(ptSuffixMods);
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptSuffixMods[i];
		D2_OPAQUE(ptMod);
#line 442
		D2ASSERT(ptMod);
		if (ptMod->level <= nLevel + 2 && ptMod->spawnable && D2CommonITEMSModsTestMagicFits(hItem, ptMod))
			ItemChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (nCount <= 0)
		return -1;
	{
		ptChooseNode = ItemChooseListPick(hItem, atChooseList, nCount);
		D2_OPAQUE(ptChooseNode);
#line 459
		D2ASSERT(ptChooseNode);
		nIndex = ptChooseNode->nIndex;
		nForced = D2CommonITEMSDataGetMagicSuffix(hItem);
		if (nForced != -1)
		{
			ITEMCHOOSENODE *ptNode;

			fFound = FALSE;
			for (i = 0; i < nCount; i++)
			{
				ptNode = &atChooseList[i];
				if (ptNode->nIndex == nForced)
				{
					fFound = TRUE;
					break;
				}
			}
#line 478
			D2ASSERT(fFound);
			ptChooseNode = ptNode;
			nIndex = ptChooseNode->nIndex;
			D2CommonITEMSDataSetMagicSuffix(hItem, nIndex); }
		if (fApply)
			D2CommonITEMSModsApply(0, hItem, ptChooseNode->ptStat, 0, 0);
	}
	}
	return nIndex;
}

static int __fastcall ItemRollMagicPrefix(UNIT *hItem, BOOL fForce, BOOL fApply)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	MAGICITEMMODSDATATBLDESC *ptDesc;
	MAGICAFFIXTXT *ptPrefixMods;
	MAGICAFFIXTXT *ptMod;
	int nBase, nNum, nIndex, nCount, nLevel, nForced, i;
	BOOL fFound;
	D2SEED *ptSeed;

	ptDesc = (MAGICITEMMODSDATATBLDESC *)D2CommonItemTblsGetMagicAffixDesc();
	nBase = ptDesc->ptPrefixes - ptDesc->ptItemMods;
	nNum = &ptDesc->ptItemMods[ptDesc->nSize] - ptDesc->ptPrefixes;
	nIndex = -1;
	nCount = 0;
	ptSeed = (D2SEED *)D2CommonITEMSGetItemSeed(hItem);
	if (D2CommonSeedRand(ptSeed, 2) || fForce)
	{
		nLevel = D2CommonITEMSGetLevelId(hItem);
		ptPrefixMods = ptDesc->ptPrefixes;
#line 508
		D2ASSERT(ptPrefixMods);
		for (i = 0, ptMod = ptPrefixMods; i < nNum; i++, ptMod++)
		{
			D2_OPAQUE(ptMod);
#line 511
			D2ASSERT(ptMod);
			if (ptMod->level <= nLevel + 2 && ptMod->spawnable && D2CommonITEMSModsTestMagicFits(hItem, ptMod))
				ItemChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
		}
		if (nCount <= 0)
			return nIndex;
		ptChooseNode = ItemChooseListPick(hItem, atChooseList, nCount);
		D2_OPAQUE(ptChooseNode);
#line 528
		D2ASSERT(ptChooseNode);
		nIndex = ptChooseNode->nIndex;
		nForced = D2CommonITEMSDataGetMagicPrefix(hItem);
		if (nForced != -1)
		{
			ITEMCHOOSENODE *ptNode;

			fFound = FALSE;
			for (i = 0; i < nCount; i++)
			{
				ptNode = &atChooseList[i];
				if (ptNode->nIndex == nForced)
				{
					fFound = TRUE;
					break;
				}
			}
#line 547
			D2ASSERT(fFound);
			ptChooseNode = ptNode;
			nIndex = ptChooseNode->nIndex;
			D2CommonITEMSDataSetMagicPrefix(hItem, nIndex);
		}
		if (fApply)
			D2CommonITEMSModsApply(0, hItem, ptChooseNode->ptStat, 0, 0);
	}
	return nIndex;
}

static void __fastcall ItemRollMagicMods(UNIT *hItem, int nLevel)
{
	BOOL fNeedSuffix;

	fNeedSuffix = FALSE;
	if (D2CommonITEMSDataGetMagicPrefix(hItem) != (DWORD)-1)
		D2CommonITEMSDataSetMagicPrefixAt(hItem, ItemRollMagicPrefix(hItem, TRUE, TRUE), 0);
	else if (D2CommonITEMSDataGetMagicSuffix(hItem) == (DWORD)-1)
	{
		D2CommonITEMSDataSetMagicPrefixAt(hItem, ItemRollMagicPrefix(hItem, FALSE, TRUE), 0);
		if (D2CommonITEMSDataGetMagicPrefixAt(hItem, 0) == (DWORD)-1)
			fNeedSuffix = TRUE;
	}
	if (D2CommonITEMSDataGetMagicSuffix(hItem) != (DWORD)-1)
		D2CommonITEMSDataSetMagicSuffixAt(hItem, ItemRollMagicSuffix(hItem, TRUE, TRUE), 0);
	else if (D2CommonITEMSDataGetMagicPrefix(hItem) == (DWORD)-1)
		D2CommonITEMSDataSetMagicSuffixAt(hItem, ItemRollMagicSuffix(hItem, fNeedSuffix, TRUE), 0);
	if (D2CommonITEMSDataGetMagicSuffixAt(hItem, 0) == (DWORD)-1 && D2CommonITEMSDataGetMagicPrefixAt(hItem, 0) == (DWORD)-1)
#line 824
		D2FATAL("This is bad! Very bad! Could not create magic item on client!");
	D2CommonITEMSAddRandomSkillStatsByType(hItem, nLevel);
}

static void __fastcall ItemRollSetMods(UNIT *hItem)
{
	SETITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	SETITEMSTXT *ptSetMods;
	SETITEMINFO *ptSetInfo;
	DWORD hSeed;
	DWORD dwStart, dwSize, i, j;
	int nSet, nItem, nIndex;

	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)D2CommonItemTblsGetSetItemDesc();
#line 854
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 857
	D2ASSERT(ptItemStats);
#line 859
	D2ASSERT(ptDataTblDesc->nSize <= NUM_ITEMSETS);
	dwSize = ptDataTblDesc->nSize;
	hSeed = (DWORD)D2CommonITEMSGetItemSeed(hItem);
	dwStart = ITEM_RANDOM(hSeed, dwSize);
	nItem = -1;
	nSet = -1;
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		nIndex = (i + dwStart) % ptDataTblDesc->nSize;
		ptSetMods = (SETITEMSTXT *)D2CommonItemTblsGetSetItem(nIndex);
#line 874
		D2ASSERT(ptSetMods);
		for (j = 0, ptSetInfo = (SETITEMINFO *)&ptSetMods->item1; j < 6; j++, ptSetInfo++)
		{
			D2_OPAQUE(ptSetInfo);
#line 878
			D2ASSERT(ptSetInfo);
			if (ptItemStats->code == ptSetInfo->item)
			{
				nItem = j;
				nSet = nIndex;
				break;
			}
		}
	}
	if (nItem != -1)
	{
		D2CommonITEMSDataSetUniqueOrSetRow(hItem, nSet);
		DWORD hSetItem = D2CommonItemTblsGetSetItem(nSet);
		D2CommonITEMSModsApply(4, hItem, hSetItem, nItem, 0);
		return;
	}
#line 897
	D2FATAL("This is bad! Very bad! Server determines modtype!");
}

static BOOL ItemAnyUntried(const BYTE *pbTried, int nCount)
{
	int j;

	for (j = 0; j < nCount; j++)
	{
		if (!pbTried[j])
			return TRUE;
	}
	return FALSE;
}

static void __fastcall ItemRollHighQualityMods(UNIT *hItem, int nLevel)
{
	int nCount, nIndex;
	BYTE *pbTried;
	COUNTEDDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	QUALITYITEMSTXT *ptHiqualityMods;
	BYTE abTried[10];
	DWORD hSeed;

	ptDataTblDesc = (COUNTEDDATATBLDESC *)D2CommonItemTblsGetQualityItemDesc();
#line 909
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 912
	D2ASSERT(ptItemStats);
	nCount = ptDataTblDesc->dwSize;
	memset(abTried, 0, sizeof(abTried));
	if (D2CommonITEMSGetTypeThrowable(hItem) || ptItemStats->nodurability)
		nCount = 4;
	for (;;)
	{
		hSeed = (DWORD)D2CommonITEMSGetItemSeed(hItem);
		nIndex = ITEM_RANDOM(hSeed, nCount);
		pbTried = &abTried[nIndex];
		if (*pbTried)
			continue;
		ptHiqualityMods = (QUALITYITEMSTXT *)D2CommonItemTblsGetQualityItem(nIndex);
#line 930
		D2ASSERT(ptHiqualityMods);
		if (D2CommonITEMSModsTestQualityFits(hItem, ptHiqualityMods))
			break;
		*pbTried = 1;
		if (!ItemAnyUntried(abTried, nCount))
#line 955
			D2FATAL("This is bad! Very bad! Server determines modtype!");
	}
	D2CommonITEMSDataSetUniqueOrSetRow(hItem, nIndex);
	D2CommonITEMSModsApply(1, hItem, ptHiqualityMods, 0, 0);
	D2CommonITEMSAddRandomSkillStatsByType(hItem, nLevel);
}

static int __fastcall ItemCalcPercentMin(int nValue, int nPercent, int nMin)
{
	int nResult = nValue * nPercent / 100;

	if (nResult < nMin)
		return nMin;
	return nResult;
}

void __fastcall ItemOnSpawnOnCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hGroundItem;
	DWORD hInventory;

#line 1656
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
	D2_OPAQUE(hInventory);
	if (hOwner != UnitGetPlayer() || ptCmd->bMode != 4)
		return;
#line 1662
	D2ASSERT(!UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM));
	hGroundItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 4, ptCmd, FALSE);
#line 1665
	D2ASSERT(hGroundItem);
	D2CommonINVENTORYSetCursorItem(hInventory, hGroundItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hGroundItem);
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

#line 1679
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
#line 1699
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

void __fastcall ItemOnGround(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;
	UNIT *hPlayer;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwLoc;

#line 1723
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		switch (hItem->dwMode)
		{
		case 0:
#line 1751
			D2FATAL("[UnitItemPlaceItemGround] Please tell Jon Morin!\n");
			break;
		case 1:
			hPlayer = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 1730
			D2ASSERT(hPlayer);
#line 1731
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
#line 1741
				D2ASSERT(hRemove == hItem);
				D2CommonINVENTORYClearLocSlot(hInventory, dwLoc);
				ItemRemoveStatsFromUnit(hRemove, hPlayer, FALSE, TRUE);
			}
			ItemRecountWornItems(hPlayer);
			GfxUnitLoadSet(hPlayer, 0);
		}
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	}
	hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 3, ptCmd, FALSE);
	if (hItem)
		ItemDestroyStatList(hItem);
}

static void __fastcall ItemRecountWornItems(UNIT *hUnit)
{
	DWORD hInventory;
	DWORD hNode, hNext;
	UNIT *hItem;
	DWORD hSkill;
	int nLeft, nRight;

	hInventory = hUnit->ptInventory;
#line 1412
	D2ASSERT(hInventory);
	nLeft = -1;
	nRight = -1;
	if (hUnit->eType == UNIT_PLAYER)
	{
		hSkill = D2CommonUnitGetLeftSkill(hUnit);
		if (hSkill)
			nLeft = D2CommonSkillsGetNodeType(hSkill);
		hSkill = D2CommonUnitGetRightSkill(hUnit);
		if (hSkill)
			nRight = D2CommonSkillsGetNodeType(hSkill);
	}
	for (hNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		if (D2CommonINVENTORYNodeGetCategory(hNode) == 3 && D2CommonITEMSTestEffectsActive(hItem))
		{
#line 1445
			D2ASSERT(hItem);
			ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, FALSE);
		}
	}
	for (hNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		if (D2CommonINVENTORYNodeGetCategory(hNode) == 3 && D2CommonITEMSTestEffectsActive(hItem))
		{
#line 1464
			D2ASSERT(hItem);
			ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
			ItemDestroyStatList(hItem);
		}
	}
	D2CommonStatsUnitClampToMax(hUnit);
	if (hUnit->eType == UNIT_PLAYER)
	{
		if (nLeft != -1)
			D2CommonSkillsCacheLeftSkillRaw((DWORD)hUnit, nLeft);
		if (nRight != -1)
			D2CommonSkillsCacheRightSkillRaw((DWORD)hUnit, nRight);
	}
}

static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce)
{
	ITEMSTXT *ptItemStats;
	DWORD ptGemMods;
	UNIT *hWeapon;
	DWORD dwType;
	DWORD dwKind;
	BOOL fJoin;
	DWORD eUnitType;
	DWORD hInventory;

	if (!hUnit)
		return;
	if (D2CommonITEMSGetType(hItem) == 20)
	{
#line 233
		D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
		ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 235
		D2ASSERT(ptItemStats);
		ptGemMods = D2CommonItemTblsGetGem(ptItemStats->gemoffset);
#line 237
		D2ASSERT(ptGemMods);
		dwType = D2CommonITEMSGetType(hUnit);
		if (D2CommonITEMSIsWeapon(hUnit))
			dwKind = 0;
		else if (dwType == 37)
			dwKind = 1;
		else if (dwType == 2)
			dwKind = 2;
		else
		{
#line 248
			D2ASSERT(0);
		}
		D2CommonITEMSModsApply(2, hItem, ptGemMods, dwKind, 0);
	}
	eUnitType = hUnit->eType;
	if (eUnitType == UNIT_PLAYER)
	{
		hInventory = hUnit->ptInventory;
		hWeapon = (UNIT *)D2CommonINVENTORYFindEquippedMatch(hInventory);
	}
	if (eUnitType != UNIT_MONSTER)
	{
		if (eUnitType == UNIT_PLAYER && hUnit->dwClassId == 4)
		{
			fJoin = TRUE;
			if (hItem != hWeapon && D2CommonITEMSIsWeapon(hItem))
				fJoin = FALSE;
			if (!D2CommonITEMSDataTestFlags(hItem, 256) || fForce)
				D2CommonStatsUnitApplyDye(hUnit, hItem, fJoin);
		}
		else if (!D2CommonITEMSDataTestFlags(hItem, 256) || fForce)
			D2CommonStatsUnitApplyDye(hUnit, hItem, 1);
	}
	ItemSetStatLights(hUnit, (DWORD)hItem);
}

void __fastcall ItemOnToGrid(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hHandItem;
	BOOL fOwn;
	BYTE bArg;

#line 1821
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 1831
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
#line 1847
		FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hOwner, hHandItem);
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
#line 1775
	D2ASSERT(hInventory);
	if (!D2CommonINVENTORYAddItem(hInventory, hItem, 1))
		return;

	if (!D2CommonINVENTORYPlaceItemAt(hInventory, hItem, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), D2CommonUnitGetInvRecordIndex(hOwner, bPage), 1, bPage))
	{
#line 1778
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

void __fastcall ItemOnGridToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hGridItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	BYTE bPage, bArg;

#line 1875
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hGridItem)
	{
		if (ptCmd->bPage == 1)
			UnitGetPlayer();
#line 1902
		FogErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s\n", __LINE__,
			D2_THIS_FILE);
		return;
	}
	hInventory = hOwner->ptInventory;
#line 1906
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
	if (!hRemove)
	{
		if (ptCmd->bPage == 2 && hOwner == UnitGetPlayer())
			return;
#line 1922
		FogErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s for item %s\n", __LINE__,
			D2_THIS_FILE, ((ITEMSTXT *)D2CommonItemTblsGetItemStats(hGridItem->dwClassId))->name);
		return;
	}
#line 1925
	D2ASSERT(hRemove == hGridItem);
	bPage = D2CommonITEMSDataGetPage(hGridItem);
	dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, bPage);
	D2CommonINVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 32))
	{
		if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 1942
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

void __fastcall ItemOnWornItemsRecount(SCMD_40 *ptCmd)
{
	UNIT *hUnit;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hUnit)
		ItemRecountWornItems(hUnit);
}

void __fastcall ItemOnWornItemsRetest(SCMD_40 *ptCmd)
{
	UNIT *hUnit;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hUnit)
		ItemValidateWornItems(hUnit);
}

static void __fastcall ItemValidateWornItems(UNIT *hUnit)
{
	DWORD hInventory, hInv;
	DWORD hNode;
	UNIT *hItem;
	DWORD dwLoc, dwMode;
	BOOL fOk;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	if (hUnit != UnitGetPlayer())
		return;
	hInventory = hUnit->ptInventory;
	while (1)
	{
		hNode = (DWORD)D2CommonINVENTORYGetCategoryListHead(hInventory);
		if (!hNode)
			return;
		for (;;)
		{
			if (D2CommonINVENTORYNodeGetCategory(hNode) == 3)
			{
				hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
				dwLoc = D2CommonUnitTestEquipSlotConflict(hUnit, hItem);
				dwMode = hItem->dwMode;
				fOk = D2CommonITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0);
				if (!D2CommonITEMSDataTestFlags(hItem, 16384) && !D2CommonITEMSDataTestFlags(hItem, 256))
				{
					if (!fOk)
						break;
				}
				else if (D2CommonITEMSDataTestFlags(hItem, 16384) && fOk)
				{
					D2CommonITEMSDataSetFlags(hItem, 16384, 0);
					hInv = hUnit->ptInventory;
					GfxPlayerRevive(hUnit);
					D2CommonINVENTORYOfferRemoveDelta(hInv, hItem);
					GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
					if (dwMode == 1 && !D2CommonStatsTestModifying(hItem))
						ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
					D2CommonINVENTORYOfferAddDelta(hInv, hItem);
					GfxUnitLoadSet(hUnit, 0);
				}
			}

			hNode = D2CommonINVENTORYNodeGetNext(hNode);
			if (!hNode)
				return;
		}
		D2CommonITEMSDataSetFlags(hItem, 16384, 1);
		hInv = hUnit->ptInventory;
		GfxPlayerRevive(hUnit);
		D2CommonINVENTORYOfferRemoveDelta(hInv, hItem);
		if (dwMode == 1)
			ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
		GfxUnitLoadSet(hUnit, 0);
	}
}

void __fastcall ItemOnToBodyLoc(SCMD_ITEM *ptCmd)
{
	char szText[256];
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hHandItem;
	DWORD hInventory;
	BOOL fOwn;
	WORD wClass;
	BYTE bPlace; 	BYTE bPage;

#line 2101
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
#line 2113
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
#line 2131
	D2ASSERT(hInventory);
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, 3))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!D2CommonINVENTORYSetLocSlot(hInventory, hHandItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", hHandItem ? "There's an item already on units body location" : "Trying to add a NULL item to body");
		FogErrorManagerLog(szText);
		return;
	}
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
			bPlace = ptCmd->bBodyLoc;
			wClass = D2CommonITEMSGetWClassIndex(hHandItem);
			if (bPlace == 4)
				sgwRArmClass = wClass;
			else if (bPlace == 5)
				sgwLArmClass = wClass;
			if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 8))
			{
				D2CommonINVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
			}
		}
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner);
		ItemValidateWornItems(hOwner);
		UISendMouseMove();
	}
	else
	{
#line 2171
		D2ASSERT(0);
	}
	if (hHandItem)
	{
		ItemDestroyStatList(hHandItem);
		UINPCMenuOnBodyItemPut(ptCmd->dwItemId);
	}
}

void __fastcall ItemOnSwapHands(SCMD_ITEM *ptCmd)
{
	char szText[256];
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hHandItem;
	DWORD hInventory;
	WORD wClass;
	BYTE bOpposite, bPlace; 	BYTE bPage;

#line 2188
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	bOpposite = ptCmd->bBodyLoc == 5 ? 4 : 5;
	hInventory = hOwner->ptInventory;
	hOpposite = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, bOpposite);
#line 2202
	D2ASSERT(hOpposite);
	GfxPlayerRevive(hOwner);
	D2CommonINVENTORYOfferRemoveDelta(hInventory, hOpposite);
	GfxUnitSetTypeModesNotLoaded(hOwner, D2CommonUnitTestEquipSlotConflict(hOwner, hOpposite));
	D2CommonINVENTORYGetEquipField(hOwner, hInventory, &hOpposite, bOpposite);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hOpposite);
#line 2209
	D2ASSERT(hRemove);
#line 2210
	D2ASSERT(hRemove == hOpposite);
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
#line 2243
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
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, 3))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!D2CommonINVENTORYSetLocSlot(hInventory, hHandItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", hHandItem ? "There's an item already on units body location" : "Trying to add a NULL item to body");
		FogErrorManagerLog(szText);
		return;
	}
	GfxPlayerRevive(hOwner);
	D2CommonINVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
		GfxUnitLoadSet(hOwner, 0);
		bPlace = ptCmd->bBodyLoc;
		wClass = D2CommonITEMSGetWClassIndex(hHandItem);
		if (bPlace == 4)
			sgwRArmClass = wClass;
		else if (bPlace == 5)
			sgwLArmClass = wClass;
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner);
		ItemValidateWornItems(hOwner);
		UISendMouseMove();
	}
	else
	{
#line 2285
		D2ASSERT(0);
	}
	if (hHandItem)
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

#line 2301
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2305
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 2307
	D2ASSERT(hInventory);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	if (!hItem)
		return;
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2322
	D2ASSERT(hRemove);
#line 2323
	D2ASSERT(hRemove == hItem);
	D2CommonINVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemRecountWornItems(hUnit);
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
#line 2345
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
			ItemValidateWornItems(hUnit);
			fCursor = TRUE;
		}
	}
	else
	{
		hVerify = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2361
		D2ASSERT(hVerify == hRemove);
	}
	if (!fCursor)
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	else if (hItem)
		ItemDestroyStatList(hItem);
}

static inline void ItemCmdBodyLocToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;

	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2435
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 2437
	D2ASSERT(hInventory);
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2444
	D2ASSERT(hRemove);
#line 2445
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	D2CommonINVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2454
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
#line 2477
	D2ASSERT(ptCmd);
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 128))
	{
		ItemCmdBodyLocToCursor(ptCmd);
		return;
	}
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 64))
		ItemOnBodyLocCursorForPutOn(ptCmd);
}

static void __fastcall ItemChangeModeAndPage(UNIT *ptItem, WORD wX, WORD wY, int nMode, BOOL fRoom, BYTE bPage)
{
	DWORD hRoom;

#line 1330
	D2ASSERT(ptItem);
	hRoom = 0;
	if (fRoom && (wX || wY))
		hRoom = UnitFindRoom(wX, wY);
	ItemChangeMode(ptItem, hRoom, wX, wY, nMode, FALSE);
	D2CommonITEMSDataSetPage(ptItem, bPage);
}

static void __fastcall ItemOnBodyLocCursorForPutOn(SCMD_ITEM *ptCmd)
{
	char szText[256];
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nMode;
	WORD wClass;
	BYTE bPlace; 	BYTE bPage;

#line 2378
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2381
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2388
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
#line 2395
	D2ASSERT(hInventory);
	if (!D2CommonINVENTORYAddItem(hInventory, hHandItem, 3))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!D2CommonINVENTORYSetLocSlot(hInventory, hHandItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", "There's an item already on units body location");
		FogErrorManagerLog(szText);
		return;
	}
	GfxPlayerRevive(hUnit);
	D2CommonINVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hUnit, 0);
	ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	ItemRecountWornItems(hUnit);
	ItemValidateWornItems(hUnit);
	bPlace = ptCmd->bBodyLoc;
	wClass = D2CommonITEMSGetWClassIndex(hHandItem);
	if (bPlace == 4)
		sgwRArmClass = wClass;
	else if (bPlace == 5)
		sgwLArmClass = wClass;
	GfxUnitLoadSet(hUnit, 0);
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

void __fastcall ItemOnStatEmptyCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;
	UNIT *hUnit;
	UNIT *hCursor;
	DWORD hInventory;

#line 2491
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2494
	D2ASSERT(hItem);
	D2CommonStatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2499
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

#line 2518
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
#line 2552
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
#line 2569
			FogErrorManagerLog("got delete while no menu active at line %d of file %s\n", __LINE__,
				D2_THIS_FILE);
		}
		if (!D2CommonINVENTORYRemoveItem(hInventory, hItem))
		{
#line 2586
			FogErrorManagerLog("NULL hRemove Error of item %x at line %d of file %s\n", hItem, __LINE__,
				D2_THIS_FILE);
			return;
		}
		BYTE bPage = D2CommonITEMSDataGetPage(hItem);
		if (bPage == 255)
		{
#line 2593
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
#line 2607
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
#line 2627
					FogErrorManagerLog("NULL Error %d at line %d of file %s\n", dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
				if (ptCmd->bPage != D2CommonITEMSDataGetPage(hItem))
				{
#line 2632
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

static inline void ItemCmdGridToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	int nMode;
	BYTE bPage;

	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	bPage = D2CommonITEMSDataGetPage(hItem);
	hInventory = hOwner->ptInventory;
#line 2726
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2728
	D2ASSERT(hRemove);
#line 2729
	D2ASSERT(hRemove == hItem);

	dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, bPage); D2CommonINVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2744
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

#line 2762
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

#line 2668
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2678
		D2ASSERT(hHandItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	}
	hInventory = hOwner->ptInventory;
#line 2684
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
#line 2701
		FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}

	if (!D2CommonINVENTORYPlaceItemAt(hInventory, hHandItem, D2CommonUnitGetX(hHandItem), D2CommonUnitGetY(hHandItem), D2CommonUnitGetInvRecordIndex(hOwner, bPage), 1, bPage))
	{
#line 2705
		D2ASSERT(0);
	}
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

void __fastcall ItemOnToBelt(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	DWORD hInventory;
	BOOL fOwn;
	int nMode;
	BYTE bPage;

#line 2777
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
#line 2798
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
	{
		D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem));
		D2CommonINVENTORYSetCursorItem(hInventory, 0);
		CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
		UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
	}
	UISendMouseMove();
	ItemDestroyStatList(hItem);
	UINPCMenuOnBeltItemPut(ptCmd->dwItemId);
}

void __fastcall ItemOnBeltToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hBeltItem;
	UNIT *hRemove;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

#line 2831
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hBeltItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	hInventory = hOwner->ptInventory;
#line 2837
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBeltItem);
	if (!hRemove)
		return;
#line 2845
	D2ASSERT(hRemove == hBeltItem);
	D2CommonINVENTORYClearBeltSlot(hInventory, ptCmd->wX);
	UIPanelResetBeltHover();
	UIPanelSetBeltBoxHasItem(ptCmd->wX, 0);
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

static inline void ItemCmdCursorToBelt(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	bPage = ptCmd->bPage;
	nMode = ptCmd->bMode;
	ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	hInventory = hOwner->ptInventory;
#line 2884
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hItem, ptCmd->wX);
	D2CommonUnitSetY(hItem, ptCmd->wY);
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
	{
		if (!D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem)))
		{
#line 2895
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

	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	hInventory = hOwner->ptInventory;
#line 2916
	D2ASSERT(hInventory);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 2918
	D2ASSERT(hRemove);
#line 2919
	D2ASSERT(hRemove == hItem);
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

#line 2942
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2945
	D2ASSERT(hItem);
	if (hItem->dwMode == 2)
		ItemCmdBeltToCursor(ptCmd);
	else if (hItem->dwMode == 4)
		ItemCmdCursorToBelt(ptCmd);
}

DWORD __fastcall ItemGetSound(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;

	ptItemStats = (ITEMSTXT *)D2CommonItemTblsGetItemStats(hItem->dwClassId);
#line 2960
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
#line 2974
	D2ASSERT(ptItemStats);
	if (!((WORD)ptItemStats->sound >= sgtItemData.sgawNumItemSounds[0])) {
		dwSound = sgtItemData.sgatItemSound[ptItemStats->sound].dwSound;
		if (dwSound == 226)
			return 227;
		return dwSound != 229 ? dwSound : 0; }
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

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem && ptCmd->bGate == 1)
		D2CommonStatsUnitSetValue(hItem, ptCmd->bStat, ptCmd->dwValue);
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
#line 3177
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
#line 3197
	D2ASSERT(hItem);
	D2CommonITEMSDataSetFlags(hItem, 4, 1);
	CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
}

void __fastcall ItemOnFlag(SCMD_39 *ptCmd)
{
	UNIT *hItem;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3210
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
#line 3220
	D2ASSERT(hUnit);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, 0);
	hInventory = hUnit->ptInventory;
	hItem = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hItem);
#line 3231
	D2ASSERT(hRemove);
#line 3232
	D2ASSERT(hRemove == hItem);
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
#line 3244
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
			ItemValidateWornItems(hUnit);
		}
		else
		{
			FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
			return;
		}
	}
	else
	{
#line 3269
		D2ASSERT(0);
	}
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnCursorItemFree(SCMD_3B *ptCmd)
{
	UNIT *hUnit;
	UNIT *hCursor;
	DWORD hInventory;
	DWORD dwId;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
#line 3285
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
#line 3305
	D2ASSERT(hUnit);
	if (UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM))
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
	hInventory = hUnit->ptInventory;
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
#line 3341
	D2ASSERT(hInventory);
	if (D2CommonINVENTORYAddItem(hInventory, hItem, 1))
	{
		if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 8))
		{
			hCtrlInventory = UnitGetPlayer()->ptInventory;
#line 3347
			D2ASSERT(hCtrlInventory);
			D2CommonINVENTORYSetCursorItem(hCtrlInventory, 0);
			CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hCtrlInventory));
		}
		ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
		D2CommonStatsUnitRebuildExport(hUnit);
	}
	if (hItem)
		ItemDestroyStatList(hItem);
}

void __fastcall ItemOnGridToBodyLoc(SCMD_ITEM *ptCmd)
{
	char szText[256];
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
#line 3400
	D2ASSERT(hInventory);
	hGridItem = NULL;
	if (hOwner == hPlayer)
	{
		hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3404
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
#line 3406
		D2ASSERT(hRemove);
#line 3407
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
#line 3418
		D2ASSERT(hGridItem);
	}
	else if (!hGridItem)
	{
		hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3421
		D2ASSERT(hGridItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hGridItem, 0, 0, nMode, FALSE, bPage);
	}
	D2CommonITEMSSetCategory(hGridItem, ptCmd->bBodyLoc);
	if (!D2CommonINVENTORYAddItem(hInventory, hGridItem, 3))
	{
		FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!D2CommonINVENTORYSetLocSlot(hInventory, hGridItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", "There's an item already on units body location");
		FogErrorManagerLog(szText);
		return;
	}
	GfxPlayerRevive(hOwner);
	D2CommonINVENTORYOfferAddDelta(hInventory, hGridItem);
	GfxUnitLoadSet(hOwner, 0);
	ItemAddStatsToUnit(hGridItem, hOwner, 0, FALSE);
	ItemRecountWornItems(hOwner);
	ItemValidateWornItems(hOwner);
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
	char szText[256];
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hGridItem;
	UNIT *hBeltItem;
	UNIT *hHandItem;
	UNIT *hRemove;
	UNIT *hWorn;
	DWORD hInventory;
	DWORD dwGrid;
	WORD wClass;
	BYTE bPlace;

	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
#line 3488
	D2ASSERT(hInventory);
	hItem = NULL;
	if (hOwner->eType == UNIT_PLAYER)
	{
		if (ptCmd->bMode == 0 && hOwner == hPlayer)
		{
			hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3496
			D2ASSERT(hGridItem);
			hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hGridItem);
#line 3498
			D2ASSERT(hRemove);
			dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, ptCmd->bPage);
			D2CommonINVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, ptCmd->bPage);
			UIInvClearDescAndSelection();
			UnitDestroyById(hGridItem->dwId, hGridItem->eType);
			if (ptCmd->bPage == 255)
			{
#line 3512
				FogErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
				return NULL;
			}
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
			ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hOwner, hItem);
			UISendMouseMove();
		}
		else if (ptCmd->bMode == 1)
		{
			hWorn = (UNIT *)D2CommonINVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
			if (!hWorn)
			{
				GfxPlayerRevive(hOwner);
				return NULL;
			}
			ItemTakeOffBodyLoc(hOwner, hInventory, &hWorn, ptCmd);
			hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hWorn);
#line 3542
			D2ASSERT(hRemove);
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
			if (!D2CommonINVENTORYAddItem(hInventory, hItem, 3))
			{
				FogErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
				return NULL;
			}
			if (!D2CommonINVENTORYSetLocSlot(hInventory, hItem, ptCmd->bBodyLoc))
			{
				wsprintfA(szText, "[INVENTORY ERROR] %s!\n", hItem ? "There's an item already on units body location" : "Trying to add a NULL item to body");
				FogErrorManagerLog(szText);
				return NULL;
			}
			GfxPlayerRevive(hOwner);
			D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
			GfxUnitSetAllModesLoaded(hOwner, 0);
			if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
				GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
			GfxUnitLoadSet(hOwner, 0);
			if (hOwner == UnitGetPlayer())
			{
				bPlace = ptCmd->bBodyLoc;
				wClass = D2CommonITEMSGetWClassIndex(hItem);
				if (bPlace == 4)
					sgwRArmClass = wClass;
				else if (bPlace == 5)
					sgwLArmClass = wClass;
				if (!D2CommonITEMSMaskFlags(ptCmd->dwFlags, 8))
				{
					D2CommonINVENTORYSetCursorItem(hInventory, 0);
					CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
				}
			}
			ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
			ItemRecountWornItems(hOwner);
			UISendMouseMove();
		}
		else if (ptCmd->bMode == ITEM_MODE_INVBELT && hOwner == hPlayer)
		{
			hBeltItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3596
			D2ASSERT(hBeltItem);
			hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hBeltItem);
#line 3598
			D2ASSERT(hRemove);
#line 3599
			D2ASSERT(hRemove == hBeltItem);
			D2CommonINVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hBeltItem));
			UIPanelResetBeltHover();
			UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hBeltItem), 0);
			UnitDestroyById(hBeltItem->dwId, hBeltItem->eType);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3612
			D2ASSERT(ptCmd->bMode == ITEM_MODE_INVBELT);
			D2CommonUnitSetX(hItem, ptCmd->wX);
#line 3614
			D2ASSERT(ptCmd->wX < 16);
			D2CommonUnitSetY(hItem, ptCmd->wY);
			if (D2CommonINVENTORYAddItem(hInventory, hItem, 2))
			{
				if (!D2CommonINVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem)))
				{
#line 3618
					D2ASSERT(0);
				}
				D2CommonINVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
				UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
				UISendMouseMove();
				if (D2CommonITEMSMaskFlags(ptCmd->dwFlags, 1024))
					GfxUnitAddOverlay(hItem, 70, 2, 0, 0, 0, 0, 0);
			}
			else
			{
#line 3630
				D2FATAL("[RECREATE ITEM BELT] Could not add to inventory!");
			}
		}
		else if (ptCmd->bMode == 4 && hOwner == hPlayer)
		{
			hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3641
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

void __fastcall ItemOnStatListFree(SCMD_6F *ptCmd)
{
	ItemDestroyStatList(UnitGetFromId(ptCmd->dwId, ptCmd->bType));
}

void __fastcall ItemDestroyStatList(UNIT *hItem)
{
	DWORD hList;

#line 3678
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

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hItem)
		return;
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3741
	D2ASSERT(hUnit);
	dwLook = D2CommonUnitTestEquipSlotConflictRaw((DWORD)hUnit, (DWORD)hItem) & 255;
	dwMode = hItem->dwMode;
	if (ptCmd->dwAction == 256)
	{
		D2CommonITEMSDataSetFlags(hItem, 256, ptCmd->dwFlagValue);
		hInventory = hUnit->ptInventory;
		GfxPlayerRevive(hUnit);
		D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
		if (dwMode == 1)
			ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLook);
	}
	else if (ptCmd->dwAction == 512)
	{
		D2CommonITEMSDataSetFlags(hItem, 256, 0);
		hInventory = hUnit->ptInventory;
		GfxPlayerRevive(hUnit);
		D2CommonINVENTORYOfferRemoveDelta(hInventory, hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLook);
		if (dwMode == 1 && !D2CommonStatsTestModifying(hItem))
			ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
		D2CommonINVENTORYOfferAddDelta(hInventory, hItem);
	}
	else
		return;
	GfxUnitLoadSet(hUnit, 0);
	ItemValidateWornItems(hUnit);
}

void __fastcall ItemOnRemakeOnCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hNewItem;
	DWORD hInventory;

#line 3765
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3768
	D2ASSERT(hUnit);
	UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	hNewItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 4, ptCmd, FALSE);
#line 3771
	D2ASSERT(hNewItem);
	D2CommonStatsUnitSetValue(hNewItem, 70, 1);
	hInventory = hUnit->ptInventory;
	D2CommonINVENTORYSetCursorItem(hInventory, hNewItem);
	CursorSetHeldItem((UNIT *)D2CommonINVENTORYGetCursorItem(hInventory));
}

int __fastcall ItemCalcWeaponAttackRate(UNIT *hItem)
{
	char szName[8];
	UNIT *hControl;
	DWORD dwWeaponClass;
	DWORD dwFirst;
	int nLength;
	int nSpeed;
	int nRate;

#line 3785
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
#line 3786
	D2ASSERT(ITEMSIsWeapon (hItem));
	nLength = 0;
	nSpeed = 0;
	dwFirst = 0;
	dwWeaponClass = D2CommonITEMSGetTypeWClass(hItem);
	hControl = UnitGetControlUnit();
	D2CommonCOMPOSITGetCofName(hControl, hControl->dwClassId, 7, hControl->eType, hControl->ptInventory, szName, &dwWeaponClass, 0, 0);
	D2CommonAnimTblsGetAnimInfo(szName, &nLength, &nSpeed, &dwFirst);
#line 3807
	D2ASSERT(nLength);
	nRate = (int)D2CommonStatsGetTotalValue(hItem, 92) + 100;
	nRate += (int)D2CommonStatsGetTotalValue(hItem, 93);
	nRate += (int)D2CommonStatsGetTotalValue(hItem, 94);
	nRate += D2CommonStatsUnitGetValue(hItem, 68);
	nSpeed = nRate * nSpeed / 100;
	return (nLength << 8) / nSpeed;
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
		if (D2CommonINVENTORYNodeGetCategory(hNode) != 3)
			continue;
		hInvItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
#line 3846
		D2ASSERT(hInvItem);
		GfxPlayerRevive(ptUnit);
		D2CommonINVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = (UNIT *)D2CommonINVENTORYRemoveItem(hInventory, hInvItem);
#line 3850
		D2ASSERT(hRemove);
#line 3851
		D2ASSERT(hRemove == hInvItem);
		DWORD dwSlot = D2CommonINVENTORYFindSlotIndex(hInventory, hInvItem);
		D2CommonINVENTORYClearLocSlot(hInventory, dwSlot);
		ItemRemoveStatsFromUnit(hRemove, ptUnit, 0, 1);
		ItemRecountWornItems(ptUnit);
	}
	D2CommonINVENTORYSoftReset(hInventory);
}

