#define D2_THIS_FILE "C:\\projects\\D2\\head\\Diablo2\\Source\\D2Game\\INVENTORY\\InvMode.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "InvMode.h"
#include "../ITEMS/Items.h"
#include "../ITEMS/ItemMode.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUNITNPC.h"

static DWORD sgadwItemCmdFlags[21] =
{
	2, 4, 8, 16, 32, 64, 128, 256, 262144, 1024,
	2048, 4096, 8192, 512, 16384, 32768, 65536, 131072, 524288, 1048576, 2097152,
};
static DWORD sgnItemCmdFlags = 21;
static DWORD sgadwItemFlags[8] =
{
	32, 2, 8, 128, 64, 1, 512, 262144,
};
static DWORD sgnItemFlags = 8;

void __fastcall INVENTORYModeSendItems(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, void *hOtherInventory)
{
	void *hInventory;
	void *hItemInventory;
	void *ptNode;
	void *ptItemNode;
	UNIT *hItem;
	UNIT *hSubItem;

	hInventory = hUnit->ptInventory;
#line 244
	D2ASSERT(hInventory);
	if (hOtherInventory)
		hInventory = hOtherInventory;
	ptNode = INVENTORYGetDeltaListHead(hInventory);
	if (ptNode == NULL)
		return;
	for (; ptNode; ptNode = INVENTORYNodeGetKeyB(ptNode))
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, INVENTORYNodeGetDeltaItemId(ptNode));
		if (hItem == NULL)
			continue;
		INVENTORYModeSendItem(hUnit, hItem, NULL, ptClient);
		if (!UnitReadFlag(hItem, 1))
			continue;
		hItemInventory = hItem->ptInventory;
#line 264
		D2ASSERT(hItemInventory);
		for (ptItemNode = INVENTORYGetDeltaListHead(hItemInventory); ptItemNode; ptItemNode = INVENTORYNodeGetKeyB(ptItemNode))
		{
			hSubItem = SUnitFind(ptGame, UNIT_ITEM, INVENTORYNodeGetDeltaItemId(ptItemNode));
			if (hSubItem)
				INVENTORYModeSendItem(hUnit, hItem, hSubItem, ptClient);
		}
	}
	if (MonsterGetHirelingKind(hUnit))
	{
		ITEMSModeCheckEquipment(ptGame, hUnit, FALSE, TRUE);
		ITEMSModeRefreshItems(ptGame, hUnit, TRUE);
	}
}

BOOL __fastcall INVENTORYModeSendItem(UNIT *hUnit, UNIT *hItem, UNIT *hUnused, CLIENT *ptClient)
{
	UNIT *hPlayer;
	GAME *ptGame;
	UNIT *hTrade;
	DWORD dwMode;

	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	ptGame = ClientGetGame(ptClient);
	hTrade = SUnitGetInteractUnit(ptGame, hPlayer);
	if (UnitReadFlag(hItem, 4))
	{
		if (hTrade == hUnit && SUnitNpcCanTakeItem(ptGame, hPlayer, hTrade, hItem, 0))
			SCmdSendItemCmd(ptClient, hUnit, hItem, 56);
		return TRUE;
	}
	if (UnitReadFlag(hItem, 16))
	{
		if (hTrade == hUnit && SUnitNpcCanTakeItem(ptGame, hPlayer, hTrade, hItem, 1))
			SCmdSendItemCmd(ptClient, hUnit, hItem, 57);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 64) && hUnit == hPlayer)
	{
		SCmdSendItemToCursor(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 524288) && hUnit == hPlayer)
	{
		SCmdSendItemNoPlace(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if ((ITEMSDataTestCmdFlags(hItem, 2) || ITEMSDataTestCmdFlags(hItem, 128)) && hUnit == hPlayer)
	{
		SCmdSendItemToGrid(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 4) && hUnit == hPlayer)
	{
		SCmdSendItemFromGrid(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 8) || ITEMSDataTestCmdFlags(hItem, 512))
	{
		SCmdSendItemEquip(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 65536))
	{
		SCmdSendItemSwapHands(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 16))
	{
		SCmdSendItemUnequip(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 32))
	{
		SCmdSendItemSwapBodyLoc(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 256) && hUnit == hPlayer)
	{
		SCmdSendItemStack(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 262144) && hUnit == hPlayer)
	{
		SCmdSendItemSwapGrid(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if ((ITEMSDataTestCmdFlags(hItem, 1024) || ITEMSDataTestCmdFlags(hItem, 8192)) && hUnit == hPlayer)
	{
		SCmdSendItemToBelt(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 2048) && hUnit == hPlayer)
	{
		SCmdSendItemFromBelt(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 4096) && hUnit == hPlayer)
	{
		SCmdSendItemSwapBelt(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM) && hUnit == hPlayer)
	{
		SCmdSendSetHandItem(ptClient, hUnit, hItem);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 2097152))
	{
		SCmdSendItemSwapWeapons(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 16384))
	{
		SCmdSendItemHandToGrid(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	if (ITEMSDataTestCmdFlags(hItem, 32768))
	{
		SCmdSendItemEquipFromGrid(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
#line 183
	if (ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE))
	{
		if (hUnit != hPlayer && UnitGetMode(hItem) != ITEMMODE_EQUIPPED)
			return FALSE;
#line 193
		SCmdSendItemFlag(ptClient, hUnit, hItem, ITEMFLAG_BROKEN, ITEMSDataTestFlagsDebug(hItem, ITEMFLAG_BROKEN, __LINE__, D2_THIS_FILE));
		return TRUE;
	}
#line 197
	if (ITEMSDataTestFlagsDebug(hItem, 512, __LINE__, D2_THIS_FILE))
	{
		if (hUnit != hPlayer && UnitGetMode(hItem) != ITEMMODE_EQUIPPED)
			return FALSE;
#line 207
		SCmdSendItemFlag(ptClient, hUnit, hItem, 512, ITEMSDataTestFlagsDebug(hItem, 512, __LINE__, D2_THIS_FILE));
		return TRUE;
	}
#line 211
	if (!(!ITEMSDataTestFlagsDebug(hItem, 1, __LINE__, D2_THIS_FILE)))
	{
		dwMode = UnitGetMode(hItem);
		if (hUnit != hPlayer && (dwMode == 0 || dwMode == 2))
			return FALSE;
		if (dwMode != 0 && dwMode != 1 && dwMode != 2)
			return FALSE;
#line 227
		if (hUnit == hPlayer && ITEMSDataTestFlagsDebug(hItem, 262144, __LINE__, D2_THIS_FILE))
			return FALSE;
		SCmdSendItemHeld(ptClient, hUnit, hItem, 0);
		return TRUE;
	}
	return FALSE;
}

void __fastcall INVENTORYModeClearItemFlags(GAME *ptGame, UNIT *hItem)
{
	DWORD i;

	if (hItem)
		hItem->dwFlags &= ~20;
	for (i = 0; i < sgnItemCmdFlags; i++)
		ITEMSDataSetCmdFlags(hItem, sgadwItemCmdFlags[i], 0);
	for (i = 0; i < sgnItemFlags; i++)
		ITEMSDataSetFlags(hItem, sgadwItemFlags[i], 0);
}

BOOL __fastcall INVENTORYModeHasItems(GAME *ptGame, UNIT *hUnit)
{
	void *ptNode;
	void *ptNext;
	UNIT *hItem;

	if (UnitReadFlag(hUnit, 4194304) || UnitReadFlag(hUnit, 8388608))
		return TRUE;
	for (ptNode = INVENTORYGetDeltaListHead(hUnit->ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, INVENTORYNodeGetDeltaItemId(ptNode));
		ptNext = INVENTORYNodeGetKeyB(ptNode);
		if (hItem)
			return TRUE;
	}
	return FALSE;
}

void __fastcall INVENTORYModeResetItems(GAME *ptGame, UNIT *hUnit)
{
	void *hInventory;
	void *hItemInventory;
	void *ptNode;
	void *ptItemNode;
	UNIT *hItem;
	UNIT *hSubItem;

	hInventory = hUnit->ptInventory;
	if (hInventory == NULL)
		return;
	UnitSetChanged(hUnit, 0);
	for (ptNode = INVENTORYGetDeltaListHead(hInventory); ptNode; ptNode = INVENTORYNodeGetKeyB(ptNode))
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, INVENTORYNodeGetDeltaItemId(ptNode));
		if (hItem == NULL)
			continue;
		if (ITEMSDataTestCmdFlags(hItem, 16) || ITEMSDataTestCmdFlags(hItem, 16384))
			ITEMSSetCategory(hItem, 0);
#line 384
		if (ITEMSDataTestCmdFlags(hItem, 32) && ITEMSDataTestFlagsDebug(hItem, 128, __LINE__, D2_THIS_FILE))
			ITEMSSetCategory(hItem, 0);
		INVENTORYModeClearItemFlags(ptGame, hItem);
		if (UnitReadFlag(hItem, 1))
		{
			UnitSetChanged(hItem, 0);
			hItemInventory = hItem->ptInventory;
#line 420
			D2ASSERT(hItemInventory);
			for (ptItemNode = INVENTORYGetDeltaListHead(hItemInventory); ptItemNode; ptItemNode = INVENTORYNodeGetKeyB(ptItemNode))
			{
				hSubItem = SUnitFind(ptGame, UNIT_ITEM, INVENTORYNodeGetDeltaItemId(ptItemNode));
				if (hSubItem)
					INVENTORYModeClearItemFlags(ptGame, hSubItem);
			}
			INVENTORYClearDeltaList(hItemInventory);
		}
		if (ITEMSDataTestCmdFlags(hItem, 1))
			ITEMSFree(ptGame, hItem);
	}
	INVENTORYClearDeltaList(hInventory);
}

BOOL __fastcall INVENTORYModeCanSaveItem(UNIT *hItem)
{
	return TRUE;
}

void __fastcall INVENTORYModeOnItemLoaded(UNIT *hItem)
{
}
